// The city budget kept by the government: taxes and state fees come in, the salaries of the legal factions go out,
// and the mayor (the government's leader) sets the tax rate within the limits an admin sets.
#define CITY_START_BUDGET       (100000)
#define CITY_BUDGET_MAX         (2000000000)
#define CITY_TAX_LIMIT_LOW      (25)
#define CITY_TAX_LIMIT_HIGH     (300)
#define GOV_TEXT_LENGTH         (90)

static g_CityBudget;
// The tax as a percent of the base rate of houses and businesses.
static g_CityTax = 100;
static g_CityTaxMin = 50;
static g_CityTaxMax = 150;

stock City_Init()
{
    mysql_tquery(g_SQL, "SELECT `name`, `value` FROM `server_vars` WHERE `name` IN ('city_budget', 'city_tax', 'city_tax_min', 'city_tax_max')", "OnCityLoaded");
}

static stock City_SaveVar(const name[], value)
{
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `server_vars` (`name`, `value`) VALUES ('%e', %d) ON DUPLICATE KEY UPDATE `value` = %d", name, value, value);
    mysql_tquery(g_SQL, query);
}

// A server without a budget yet starts with one, so the services are paid before the first taxes come in.
forward OnCityLoaded();
public OnCityLoaded()
{
    new name[32], value, bool:has_budget;
    for (new row = 0; row < cache_num_rows(); row++)
    {
        cache_get_value_name(row, "name", name);
        cache_get_value_name_int(row, "value", value);
        if (!strcmp(name, "city_budget"))
        {
            g_CityBudget = value;
            has_budget = true;
        }
        else if (!strcmp(name, "city_tax"))
        {
            g_CityTax = value;
        }
        else if (!strcmp(name, "city_tax_min"))
        {
            g_CityTaxMin = value;
        }
        else if (!strcmp(name, "city_tax_max"))
        {
            g_CityTaxMax = value;
        }
    }
    if (!has_budget)
    {
        g_CityBudget = CITY_START_BUDGET;
        City_SaveVar("city_budget", g_CityBudget);
    }
    printf("[CITY] Budget $%d, tax %d%% (limits %d-%d%%).", g_CityBudget, g_CityTax, g_CityTaxMin, g_CityTaxMax);
    return 1;
}

stock City_Budget()
{
    return g_CityBudget;
}

stock City_TaxPercent()
{
    return g_CityTax;
}

stock City_AddIncome(amount)
{
    if (amount <= 0)
    {
        return;
    }
    g_CityBudget = g_CityBudget > CITY_BUDGET_MAX - amount ? CITY_BUDGET_MAX : g_CityBudget + amount;
    City_SaveVar("city_budget", g_CityBudget);
}

// False when the budget does not have the whole amount; then nothing is taken.
stock bool:City_Spend(amount)
{
    if (amount > g_CityBudget)
    {
        return false;
    }
    g_CityBudget -= amount;
    City_SaveVar("city_budget", g_CityBudget);
    return true;
}

static stock bool:City_IsMayor(playerid)
{
    new slot = Fac_Of(playerid);
    return slot != -1 && g_Factions[slot][fcType] == FAC_TYPE_GOV && g_PlayerFacRank[playerid] == FAC_RANKS;
}

cmd:budzet(playerid, params[])
{
    Msg_Info(playerid, "Gradska kasa: $%d. Porez na kuce i firme: %d%% osnovice (dozvoljeno %d-%d%%).", g_CityBudget, g_CityTax, g_CityTaxMin, g_CityTaxMax);
    return 1;
}
alias:budzet("gradskakasa")

cmd:porez(playerid, params[])
{
    if (!City_IsMayor(playerid))
    {
        Msg_Error(playerid, "Porez menja gradonacelnik (lider vlade).");
        return 1;
    }
    new percent;
    if (sscanf(params, "d", percent) || percent < g_CityTaxMin || percent > g_CityTaxMax)
    {
        Msg_Usage(playerid, "/porez [%d-%d] (procenat osnovnog poreza na kuce i firme; sada %d%%)", g_CityTaxMin, g_CityTaxMax, g_CityTax);
        return 1;
    }
    g_CityTax = percent;
    City_SaveVar("city_tax", percent);
    new message[144];
    format(message, sizeof(message), "[Vlada] Gradonacelnik %s je postavio porez na kuce i firme na %d%% osnovice (od sledeceg payday-a).", Account_Name(playerid), percent);
    Chat_SendToAll(g_FacDefaultColors[FAC_TYPE_GOV], message);
    return 1;
}

cmd:porezgranice(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new low, high;
    if (sscanf(params, "dd", low, high) || low < CITY_TAX_LIMIT_LOW || high > CITY_TAX_LIMIT_HIGH || low > high)
    {
        Msg_Usage(playerid, "/porezgranice [najmanje] [najvise] (%d-%d%%; sada %d-%d%%)", CITY_TAX_LIMIT_LOW, CITY_TAX_LIMIT_HIGH, g_CityTaxMin, g_CityTaxMax);
        return 1;
    }
    g_CityTaxMin = low;
    g_CityTaxMax = high;
    g_CityTax = clamp(g_CityTax, low, high);
    City_SaveVar("city_tax_min", low);
    City_SaveVar("city_tax_max", high);
    City_SaveVar("city_tax", g_CityTax);
    new details[64];
    format(details, sizeof(details), "granice poreza %d-%d%%, porez %d%%", low, high, g_CityTax);
    Staff_Log(playerid, "city", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Postavljene su %s.", details);
    return 1;
}

cmd:setbudzet(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new amount;
    if (sscanf(params, "d", amount) || amount < 0 || amount > CITY_BUDGET_MAX)
    {
        Msg_Usage(playerid, "/setbudzet [iznos] (gradska kasa; sada $%d)", g_CityBudget);
        return 1;
    }
    g_CityBudget = amount;
    City_SaveVar("city_budget", amount);
    new details[48];
    format(details, sizeof(details), "gradska kasa $%d", amount);
    Staff_Log(playerid, "city", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Postavljena je %s.", details);
    return 1;
}

// Announcements to the whole city: the government on duty, and the heads (rank 5-6) of the police, the SAJ and the hospital on duty.
cmd:gov(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1 || !Fac_IsOnDuty(playerid)
        || !(g_Factions[slot][fcType] == FAC_TYPE_GOV || (g_PlayerFacRank[playerid] >= FAC_RANKS - 1 && (g_Factions[slot][fcType] == FAC_TYPE_POLICE || g_Factions[slot][fcType] == FAC_TYPE_SAJ || g_Factions[slot][fcType] == FAC_TYPE_MEDIC))))
    {
        Msg_Error(playerid, "Objave imaju vlada na duznosti i rukovodstvo policije, SAJ-a i hitne (rank 5-6) na duznosti.");
        return 1;
    }
    if (isnull(params) || strlen(params) > GOV_TEXT_LENGTH)
    {
        Msg_Usage(playerid, "/gov [tekst objave, do %d slova]", GOV_TEXT_LENGTH);
        return 1;
    }
    new message[192];
    format(message, sizeof(message), "[Objava] %s, %s %s: %s", g_Factions[slot][fcName], Fac_RankTitle(slot, g_PlayerFacRank[playerid]), Account_Name(playerid), Chat_CleanText(params));
    Chat_SendToAll(g_Factions[slot][fcColor], message);
    return 1;
}
flags:gov(CMD_FLAG_CHAT)
