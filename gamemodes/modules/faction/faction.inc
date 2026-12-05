enum E_FAC_ROW
{
    FAC_ROW_INFO,
    FAC_ROW_MEMBERS,
    FAC_ROW_RANKS,
    FAC_ROW_BUDGET,
    FAC_ROW_LEAVE
}

// The faction's DB id and rank (1-6, 6 is the leader) of each player; 0 when in none.
new g_PlayerFac[MAX_PLAYERS];
new g_PlayerFacRank[MAX_PLAYERS];
new bool:g_FacDuty[MAX_PLAYERS];
new g_FacDutySince[MAX_PLAYERS];
new g_FacDutySeconds[MAX_PLAYERS];
new g_FacInviteFrom[MAX_PLAYERS];
new g_FacInviteFaction[MAX_PLAYERS];
new g_FacInviteUntil[MAX_PLAYERS];
new E_FAC_ROW:g_FacMenuRows[MAX_PLAYERS][E_FAC_ROW];
new g_FacListed[MAX_PLAYERS][MAX_FAC_LISTED];
new g_FacListedRank[MAX_PLAYERS][MAX_FAC_LISTED];
new g_FacPicked[MAX_PLAYERS];
new g_FacPickedName[MAX_PLAYERS][MAX_PLAYER_NAME + 1];
new g_FacRankPicked[MAX_PLAYERS];
new g_FacRankField[MAX_PLAYERS];
new bool:g_FacBudgetIn[MAX_PLAYERS];
new g_FacVehicle[MAX_VEHICLES] = { -1, ... };
new g_FacVehicleDbId[MAX_VEHICLES];

static stock bool:Fac_IsLegal(slot)
{
    return g_Factions[slot][fcType] <= FAC_TYPE_ARMY;
}

stock Fac_Of(playerid)
{
    return g_PlayerFac[playerid] != 0 ? Fac_FindSlotByDbId(g_PlayerFac[playerid]) : -1;
}

static stock bool:Fac_IsLeader(playerid)
{
    return Fac_Of(playerid) != -1 && g_PlayerFacRank[playerid] == FAC_RANKS;
}

stock Fac_Init()
{
    mysql_tquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `factions` (" \
        "`id` INT UNSIGNED NOT NULL PRIMARY KEY, `name` VARCHAR(32) NOT NULL, `type` TINYINT UNSIGNED NOT NULL," \
        "`color` INT NOT NULL, `ranks` VARCHAR(160) NOT NULL, `skins` VARCHAR(48) NOT NULL, `budget` INT NOT NULL DEFAULT 0," \
        "`locker_set` TINYINT(1) NOT NULL DEFAULT 0, `locker_x` FLOAT NOT NULL DEFAULT 0, `locker_y` FLOAT NOT NULL DEFAULT 0," \
        "`locker_z` FLOAT NOT NULL DEFAULT 0, `locker_interior` INT NOT NULL DEFAULT 0, `locker_world` INT NOT NULL DEFAULT 0" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    mysql_tquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `faction_vehicles` (" \
        "`id` INT UNSIGNED NOT NULL PRIMARY KEY, `faction_id` INT UNSIGNED NOT NULL, `model` SMALLINT UNSIGNED NOT NULL," \
        "`x` FLOAT NOT NULL, `y` FLOAT NOT NULL, `z` FLOAT NOT NULL, `a` FLOAT NOT NULL," \
        "`color1` SMALLINT NOT NULL DEFAULT 0, `color2` SMALLINT NOT NULL DEFAULT 0" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    // Colours are RGBA, which Pawn holds as signed; the first table kept them unsigned and lost every one above 0x7FFFFFFF.
    mysql_tquery(g_SQL, "ALTER TABLE `factions` MODIFY `color` INT NOT NULL");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `faction` INT UNSIGNED NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `faction_rank` TINYINT UNSIGNED NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "SELECT * FROM `factions` ORDER BY `id`", "OnFactionsLoaded");
}

forward OnFactionsLoaded();
public OnFactionsLoaded()
{
    new rows = cache_num_rows(), type, locker, ranks[(FAC_RANK_LENGTH + 1) * FAC_RANKS + 8], skins[64];
    if (rows == 0)
    {
        Fac_CreateDefaults();
    }
    for (new row = 0; row < rows && row < MAX_FACTIONS; row++)
    {
        g_Factions[row][fcUsed] = true;
        g_Factions[row][fcLockerPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
        g_Factions[row][fcLockerLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
        cache_get_value_name_int(row, "id", g_Factions[row][fcDbId]);
        cache_get_value_name(row, "name", g_Factions[row][fcName], FAC_NAME_LENGTH + 1);
        cache_get_value_name_int(row, "type", type);
        g_Factions[row][fcType] = (type >= 0 && type < _:E_FAC_TYPE) ? (E_FAC_TYPE:type) : FAC_TYPE_GANG;
        cache_get_value_name_int(row, "color", g_Factions[row][fcColor]);
        cache_get_value_name(row, "ranks", ranks);
        cache_get_value_name(row, "skins", skins);
        cache_get_value_name_int(row, "budget", g_Factions[row][fcBudget]);
        cache_get_value_name_int(row, "locker_set", locker);
        g_Factions[row][fcHasLocker] = locker != 0;
        cache_get_value_name_float(row, "locker_x", g_Factions[row][fcLockerX]);
        cache_get_value_name_float(row, "locker_y", g_Factions[row][fcLockerY]);
        cache_get_value_name_float(row, "locker_z", g_Factions[row][fcLockerZ]);
        cache_get_value_name_int(row, "locker_interior", g_Factions[row][fcLockerInterior]);
        cache_get_value_name_int(row, "locker_world", g_Factions[row][fcLockerWorld]);
        Fac_ParseRanks(row, ranks);
        Fac_ParseSkins(row, skins);
        if (g_Factions[row][fcColor] == 0)
        {
            g_Factions[row][fcColor] = g_FacDefaultColors[g_Factions[row][fcType]];
            Fac_Save(row);
        }
        Fac_RefreshLocker(row);
    }
    if (rows > 0)
    {
        printf("[FACTIONS] %d factions loaded.", min(rows, MAX_FACTIONS));
    }
    mysql_tquery(g_SQL, "SELECT * FROM `faction_vehicles`", "OnFactionVehiclesLoaded");
    return 1;
}

static stock Fac_ParseRanks(slot, const ranks[])
{
    new E_FAC_TYPE:type = g_Factions[slot][fcType];
    for (new r = 0; r < FAC_RANKS; r++)
    {
        strcopy(g_FacRankName[slot][r], g_FacDefaultRanks[type][r], FAC_RANK_LENGTH + 1);
    }
    new start, r;
    for (new i = 0; r < FAC_RANKS; i++)
    {
        if (ranks[i] == '|' || ranks[i] == EOS)
        {
            if (i > start)
            {
                strmid(g_FacRankName[slot][r], ranks, start, i, FAC_RANK_LENGTH + 1);
            }
            r++;
            start = i + 1;
            if (ranks[i] == EOS)
            {
                break;
            }
        }
    }
}

static stock Fac_ParseSkins(slot, const skins[])
{
    new values[FAC_RANKS + 1];
    if (sscanf(skins, "p<,>a<i>[7]", values))
    {
        for (new r = 0; r < FAC_RANKS; r++)
        {
            g_FacSkinMale[slot][r] = g_FacDefaultSkins[g_Factions[slot][fcType]][r];
        }
        g_Factions[slot][fcSkinFemale] = g_FacDefaultSkins[g_Factions[slot][fcType]][FAC_RANKS];
        return;
    }
    for (new r = 0; r < FAC_RANKS; r++)
    {
        g_FacSkinMale[slot][r] = values[r];
    }
    g_Factions[slot][fcSkinFemale] = values[FAC_RANKS];
}

static stock Fac_RanksText(slot, dest[], size = sizeof(dest))
{
    dest[0] = EOS;
    for (new r = 0; r < FAC_RANKS; r++)
    {
        if (r > 0)
        {
            strcat(dest, "|", size);
        }
        strcat(dest, g_FacRankName[slot][r], size);
    }
}

static stock Fac_SkinsText(slot, dest[], size = sizeof(dest))
{
    format(dest, size, "%d,%d,%d,%d,%d,%d,%d", g_FacSkinMale[slot][0], g_FacSkinMale[slot][1], g_FacSkinMale[slot][2], g_FacSkinMale[slot][3],
        g_FacSkinMale[slot][4], g_FacSkinMale[slot][5], g_Factions[slot][fcSkinFemale]);
}

static stock Fac_Save(slot)
{
    new query[768], ranks[(FAC_RANK_LENGTH + 1) * FAC_RANKS + 8], skins[64];
    Fac_RanksText(slot, ranks);
    Fac_SkinsText(slot, skins);
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `factions` (`id`, `name`, `type`, `color`, `ranks`, `skins`, `budget`, `locker_set`, `locker_x`, `locker_y`, `locker_z`, " \
        "`locker_interior`, `locker_world`) VALUES (%d, '%e', %d, %d, '%e', '%e', %d, %d, %f, %f, %f, %d, %d) ON DUPLICATE KEY UPDATE " \
        "`name` = VALUES(`name`), `type` = VALUES(`type`), `color` = VALUES(`color`), `ranks` = VALUES(`ranks`), `skins` = VALUES(`skins`), " \
        "`budget` = VALUES(`budget`), `locker_set` = VALUES(`locker_set`), `locker_x` = VALUES(`locker_x`), `locker_y` = VALUES(`locker_y`), " \
        "`locker_z` = VALUES(`locker_z`), `locker_interior` = VALUES(`locker_interior`), `locker_world` = VALUES(`locker_world`)",
        g_Factions[slot][fcDbId], g_Factions[slot][fcName], _:g_Factions[slot][fcType], g_Factions[slot][fcColor], ranks, skins, g_Factions[slot][fcBudget],
        g_Factions[slot][fcHasLocker] ? 1 : 0, g_Factions[slot][fcLockerX], g_Factions[slot][fcLockerY], g_Factions[slot][fcLockerZ],
        g_Factions[slot][fcLockerInterior], g_Factions[slot][fcLockerWorld]);
    mysql_tquery(g_SQL, query);
}

forward Fac_FindSlotByDbId(dbid);
public Fac_FindSlotByDbId(dbid)
{
    for (new i = 0; i < MAX_FACTIONS; i++)
    {
        if (g_Factions[i][fcUsed] && g_Factions[i][fcDbId] == dbid)
        {
            return i;
        }
    }
    return -1;
}

// A new faction with its type's ranks, uniforms and colour; -1 when the list is full.
static stock Fac_Create(E_FAC_TYPE:type, const name[])
{
    new slot = -1;
    for (new i = 0; i < MAX_FACTIONS; i++)
    {
        if (!g_Factions[i][fcUsed])
        {
            slot = i;
            break;
        }
    }
    if (slot == -1)
    {
        return -1;
    }
    static const empty[E_FACTION];
    new dbid = Utils_FreeDbId("Fac_FindSlotByDbId");
    g_Factions[slot] = empty;
    g_Factions[slot][fcUsed] = true;
    g_Factions[slot][fcDbId] = dbid;
    strcopy(g_Factions[slot][fcName], name, FAC_NAME_LENGTH + 1);
    g_Factions[slot][fcType] = type;
    g_Factions[slot][fcColor] = g_FacDefaultColors[type];
    g_Factions[slot][fcLockerPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
    g_Factions[slot][fcLockerLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
    for (new r = 0; r < FAC_RANKS; r++)
    {
        strcopy(g_FacRankName[slot][r], g_FacDefaultRanks[type][r], FAC_RANK_LENGTH + 1);
        g_FacSkinMale[slot][r] = g_FacDefaultSkins[type][r];
    }
    g_Factions[slot][fcSkinFemale] = g_FacDefaultSkins[type][FAC_RANKS];
    Fac_Save(slot);
    return slot;
}

// The legal factions that already have their maps (police, hospital, city hall); admins add the rest in the game.
static stock Fac_CreateDefaults()
{
    Fac_Create(FAC_TYPE_POLICE, "LSPD");
    Fac_Create(FAC_TYPE_MEDIC, "Bolnica Los Santos");
    Fac_Create(FAC_TYPE_GOV, "Vlada");
    print("[FACTIONS] Default factions created: LSPD, Bolnica Los Santos, Vlada.");
}

static stock Fac_RefreshLocker(slot)
{
    if (IsValidDynamicPickup(g_Factions[slot][fcLockerPickup])) DestroyDynamicPickup(g_Factions[slot][fcLockerPickup]);
    if (IsValidDynamic3DTextLabel(g_Factions[slot][fcLockerLabel])) DestroyDynamic3DTextLabel(g_Factions[slot][fcLockerLabel]);
    g_Factions[slot][fcLockerPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
    g_Factions[slot][fcLockerLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
    if (!g_Factions[slot][fcUsed] || !g_Factions[slot][fcHasLocker])
    {
        return;
    }
    new text[96], Float:x = g_Factions[slot][fcLockerX], Float:y = g_Factions[slot][fcLockerY], Float:z = g_Factions[slot][fcLockerZ];
    format(text, sizeof(text), "Ormaric - %s\n" C_WHITE "%s", g_Factions[slot][fcName], Fac_IsLegal(slot) ? ("/duty") : ("/frakcija"));
    g_Factions[slot][fcLockerPickup] = CreateDynamicPickup(FAC_LOCKER_PICKUP, 1, x, y, z, g_Factions[slot][fcLockerWorld], g_Factions[slot][fcLockerInterior]);
    g_Factions[slot][fcLockerLabel] = CreateDynamic3DTextLabel(text, g_Factions[slot][fcColor], x, y, z + 0.6, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1,
        g_Factions[slot][fcLockerWorld], g_Factions[slot][fcLockerInterior]);
}

forward OnFactionVehiclesLoaded();
public OnFactionVehiclesLoaded()
{
    new rows = cache_num_rows(), dbid, faction, model, color1, color2, Float:x, Float:y, Float:z, Float:a, count;
    for (new row = 0; row < rows && count < MAX_FAC_VEHICLES; row++)
    {
        cache_get_value_name_int(row, "id", dbid);
        cache_get_value_name_int(row, "faction_id", faction);
        cache_get_value_name_int(row, "model", model);
        cache_get_value_name_float(row, "x", x);
        cache_get_value_name_float(row, "y", y);
        cache_get_value_name_float(row, "z", z);
        cache_get_value_name_float(row, "a", a);
        cache_get_value_name_int(row, "color1", color1);
        cache_get_value_name_int(row, "color2", color2);
        if (Fac_SpawnVehicle(dbid, Fac_FindSlotByDbId(faction), model, x, y, z, a, color1, color2) != INVALID_VEHICLE_ID)
        {
            count++;
        }
    }
    printf("[FACTIONS] %d faction vehicles loaded.", count);
    return 1;
}

static stock Fac_SpawnVehicle(dbid, slot, model, Float:x, Float:y, Float:z, Float:a, color1, color2)
{
    if (slot == -1)
    {
        return INVALID_VEHICLE_ID;
    }
    new vehicleid = AC_CreateVehicle(model, x, y, z, a, color1, color2, FAC_VEHICLE_RESPAWN_S);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return INVALID_VEHICLE_ID;
    }
    g_FacVehicle[vehicleid] = slot;
    g_FacVehicleDbId[vehicleid] = dbid;
    Fuel_Set(vehicleid, float(Fuel_TankSize(model)));
    Fac_LabelVehicle(vehicleid);
    return vehicleid;
}

static stock Fac_LabelVehicle(vehicleid)
{
    new slot = g_FacVehicle[vehicleid], text[FAC_NAME_LENGTH + 3];
    format(text, sizeof(text), "[%s]", g_Factions[slot][fcName]);
    Veh_SetLabel(vehicleid, text, g_Factions[slot][fcColor]);
}

static stock Fac_DestroyVehicle(vehicleid)
{
    Veh_ClearLabel(vehicleid);
    DestroyVehicle(vehicleid);
    g_FacVehicle[vehicleid] = -1;
    g_FacVehicleDbId[vehicleid] = 0;
}

forward Fac_FindVehicleByDbId(dbid);
public Fac_FindVehicleByDbId(dbid)
{
    for (new v = 1; v < MAX_VEHICLES; v++)
    {
        if (g_FacVehicle[v] != -1 && g_FacVehicleDbId[v] == dbid)
        {
            return v;
        }
    }
    return -1;
}

stock Fac_OnPlayerConnect(playerid)
{
    g_PlayerFac[playerid] = 0;
    g_PlayerFacRank[playerid] = 0;
    g_FacDuty[playerid] = false;
    g_FacDutySeconds[playerid] = 0;
    g_FacInviteFrom[playerid] = INVALID_PLAYER_ID;
}

stock Fac_OnLoadAccount(playerid)
{
    cache_get_value_name_int(0, "faction", g_PlayerFac[playerid]);
    cache_get_value_name_int(0, "faction_rank", g_PlayerFacRank[playerid]);
    if (g_PlayerFac[playerid] != 0 && Fac_FindSlotByDbId(g_PlayerFac[playerid]) == -1)
    {
        g_PlayerFac[playerid] = 0;
    }
    if (g_PlayerFac[playerid] == 0)
    {
        g_PlayerFacRank[playerid] = 0;
    }
    else
    {
        g_PlayerFacRank[playerid] = clamp(g_PlayerFacRank[playerid], 1, FAC_RANKS);
    }
}

stock Fac_OnPlayerDisconnect(playerid)
{
    Fac_EndDuty(playerid);
}

stock Fac_OnPlayerDeath(playerid)
{
    Fac_EndDuty(playerid);
}

stock bool:Fac_IsOnDuty(playerid)
{
    return g_FacDuty[playerid];
}

// The uniform on duty, or -1 for the player's own clothes; Staff_UpdateLook puts it on.
stock Fac_Skin(playerid)
{
    new slot = Fac_Of(playerid);
    if (!g_FacDuty[playerid] || slot == -1)
    {
        return -1;
    }
    new skin = g_Player[playerid][pGender] == GENDER_FEMALE ? g_Factions[slot][fcSkinFemale] : g_FacSkinMale[slot][g_PlayerFacRank[playerid] - 1];
    return skin > 0 ? skin : -1;
}

static stock Fac_RankName(playerid)
{
    new slot = Fac_Of(playerid), name[FAC_RANK_LENGTH + 1];
    if (slot != -1)
    {
        strcopy(name, g_FacRankName[slot][g_PlayerFacRank[playerid] - 1]);
    }
    return name;
}

static stock Fac_DutySeconds(playerid)
{
    return g_FacDutySeconds[playerid] + (g_FacDuty[playerid] ? gettime() - g_FacDutySince[playerid] : 0);
}

static stock Fac_StartDuty(playerid)
{
    g_FacDuty[playerid] = true;
    g_FacDutySince[playerid] = gettime();
    Staff_UpdateLook(playerid);
}

stock Fac_EndDuty(playerid)
{
    if (!g_FacDuty[playerid])
    {
        return;
    }
    g_FacDutySeconds[playerid] += gettime() - g_FacDutySince[playerid];
    g_FacDuty[playerid] = false;
    // Off duty a legal faction's vehicle is no longer theirs to drive.
    new vehicleid = GetPlayerVehicleID(playerid);
    if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_FacVehicle[vehicleid] != -1)
    {
        RemovePlayerFromVehicle(playerid);
    }
    Staff_UpdateLook(playerid);
}

static stock Fac_SaveMember(account_id, faction_dbid, rank)
{
    new query[128];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `faction` = %d, `faction_rank` = %d WHERE `id` = %d", faction_dbid, rank, account_id);
    mysql_tquery(g_SQL, query);
}

// Every change of membership goes through here; 0 as the faction takes the player out.
static stock Fac_SetMember(playerid, faction_dbid, rank)
{
    if (faction_dbid != g_PlayerFac[playerid])
    {
        Fac_EndDuty(playerid);
    }
    g_PlayerFac[playerid] = faction_dbid;
    g_PlayerFacRank[playerid] = faction_dbid == 0 ? 0 : rank;
    Fac_SaveMember(g_Player[playerid][pDbId], faction_dbid, g_PlayerFacRank[playerid]);
    Staff_UpdateLook(playerid);
}

// For a member picked in /frakcija, who may be offline.
static stock Fac_SetMemberById(account_id, faction_dbid, rank)
{
    new playerid = Account_FindOnlineByDbId(account_id);
    if (playerid != INVALID_PLAYER_ID)
    {
        Fac_SetMember(playerid, faction_dbid, rank);
        return;
    }
    Fac_SaveMember(account_id, faction_dbid, faction_dbid == 0 ? 0 : rank);
}

static stock Fac_SendToMembers(slot, color, const message[], bool:duty_only = false)
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_PlayerFac[i] == g_Factions[slot][fcDbId] && (!duty_only || g_FacDuty[i]))
        {
            Chat_Send(i, color, message, true);
        }
    }
}

stock Fac_OnPayday(playerid)
{
    new slot = Fac_Of(playerid);
    if (slot == -1 || !Fac_IsLegal(slot))
    {
        return;
    }
    new seconds = Fac_DutySeconds(playerid);
    g_FacDutySeconds[playerid] = 0;
    if (g_FacDuty[playerid])
    {
        g_FacDutySince[playerid] = gettime();
    }
    if (seconds < FAC_PAY_MIN_DUTY_S)
    {
        SendClientMessage(playerid, COLOR_WHITE, "Plata frakcije: nema (na duznosti %d min, treba bar %d).", seconds / 60, FAC_PAY_MIN_DUTY_S / 60);
        return;
    }
    new pay = g_FacPay[g_PlayerFacRank[playerid] - 1], reason[48];
    format(reason, sizeof(reason), "plata frakcije %s", g_Factions[slot][fcName]);
    Money_PayToBank(playerid, pay, reason);
    SendClientMessage(playerid, COLOR_WHITE, "Plata frakcije (%s, %s): " C_GREEN "$%d" C_WHITE " (na duznosti %d min).", g_Factions[slot][fcName], Fac_RankName(playerid), pay, seconds / 60);
}

// Members drive their faction's vehicles, a legal faction's only on duty; admins on duty move them.
stock Fac_OnPlayerStateChange(playerid, PLAYER_STATE:newstate)
{
    if (newstate != PLAYER_STATE_DRIVER)
    {
        return;
    }
    new slot = g_FacVehicle[GetPlayerVehicleID(playerid)];
    if (slot == -1 || Staff_IsAdminOnDuty(playerid))
    {
        return;
    }
    if (g_PlayerFac[playerid] != g_Factions[slot][fcDbId])
    {
        RemovePlayerFromVehicle(playerid);
        Msg_Error(playerid, "Ovo vozilo voze samo clanovi frakcije %s.", g_Factions[slot][fcName]);
    }
    else if (Fac_IsLegal(slot) && !g_FacDuty[playerid])
    {
        RemovePlayerFromVehicle(playerid);
        Msg_Error(playerid, "Vozila frakcije vozite samo na duznosti (/duty kod ormarica).");
    }
}

stock Fac_OnVehicleSpawn(vehicleid)
{
    if (g_FacVehicle[vehicleid] != -1)
    {
        Fuel_Set(vehicleid, float(Fuel_TankSize(GetVehicleModel(vehicleid))));
    }
}

static stock bool:Fac_IsAtLocker(playerid, slot)
{
    return g_Factions[slot][fcHasLocker] && GetPlayerInterior(playerid) == g_Factions[slot][fcLockerInterior]
        && GetPlayerVirtualWorld(playerid) == g_Factions[slot][fcLockerWorld]
        && IsPlayerInRangeOfPoint(playerid, FAC_LOCKER_RADIUS, g_Factions[slot][fcLockerX], g_Factions[slot][fcLockerY], g_Factions[slot][fcLockerZ]);
}

// The player's faction for a leader's command; told what is missing otherwise.
static stock Fac_RequireLeader(playerid)
{
    new slot = Fac_Of(playerid);
    if (slot == -1 || !Fac_IsLeader(playerid))
    {
        Msg_Error(playerid, "Ovo moze samo lider frakcije.");
        return -1;
    }
    return slot;
}

// Another online player in the leader's faction, below the leader.
static stock bool:Fac_CheckSubordinate(playerid, targetid, slot)
{
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid) || g_PlayerFac[targetid] != g_Factions[slot][fcDbId])
    {
        Msg_Error(playerid, "Taj igrac nije u vasoj frakciji.");
        return false;
    }
    if (targetid == playerid || g_PlayerFacRank[targetid] >= FAC_RANKS)
    {
        Msg_Error(playerid, "Lidera menja samo admin.");
        return false;
    }
    return true;
}

static stock bool:Fac_IsValidText(const text[], min_length, max_length)
{
    new length = strlen(text);
    if (length < min_length || length > max_length)
    {
        return false;
    }
    for (new i = 0; i < length; i++)
    {
        if (text[i] == '{' || text[i] == '}' || text[i] == '%' || text[i] == '~' || text[i] == '|' || text[i] == '\t')
        {
            return false;
        }
    }
    return true;
}

static stock bool:Fac_IsValidSkin(skin)
{
    return skin == 0 || (skin > 0 && skin <= 311 && skin != 74);
}

static stock Fac_ShowMenu(playerid)
{
    new slot = Fac_Of(playerid), body[256], line[64], count;
    if (slot == -1)
    {
        Msg_Error(playerid, "Niste u frakciji.");
        return;
    }
    strcat(body, "Informacije\n");
    g_FacMenuRows[playerid][E_FAC_ROW:count++] = FAC_ROW_INFO;
    strcat(body, "Clanovi\n");
    g_FacMenuRows[playerid][E_FAC_ROW:count++] = FAC_ROW_MEMBERS;
    if (Fac_IsLeader(playerid))
    {
        strcat(body, "Rankovi i uniforme\n");
        g_FacMenuRows[playerid][E_FAC_ROW:count++] = FAC_ROW_RANKS;
        format(line, sizeof(line), "Budzet: $%d\n", g_Factions[slot][fcBudget]);
        strcat(body, line);
        g_FacMenuRows[playerid][E_FAC_ROW:count] = FAC_ROW_BUDGET;
    }
    else
    {
        strcat(body, C_RED "Napusti frakciju\n");
        g_FacMenuRows[playerid][E_FAC_ROW:count] = FAC_ROW_LEAVE;
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_MENU, DIALOG_STYLE_LIST, g_Factions[slot][fcName], body, "Izaberi", "Zatvori");
}

static stock Fac_ShowInfo(playerid, slot)
{
    new text[512], pay[64];
    if (Fac_IsLegal(slot))
    {
        format(pay, sizeof(pay), "$%d po plati (uz bar %d min na duznosti)", g_FacPay[g_PlayerFacRank[playerid] - 1], FAC_PAY_MIN_DUTY_S / 60);
    }
    else
    {
        strcopy(pay, "nema (plata je samo u legalnim frakcijama)");
    }
    format(text, sizeof(text), "Frakcija: %s (%s)\nRank: %d - %s\nPlata: %s\nNa duznosti: %s, %d min od poslednje plate\nBudzet: $%d\nOrmaric: %s",
        g_Factions[slot][fcName], g_FacTypeNames[g_Factions[slot][fcType]], g_PlayerFacRank[playerid], Fac_RankName(playerid), pay,
        g_FacDuty[playerid] ? ("da") : ("ne"), Fac_DutySeconds(playerid) / 60, g_Factions[slot][fcBudget],
        g_Factions[slot][fcHasLocker] ? ("postavljen") : ("nije postavljen (admin)"));
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO, DIALOG_STYLE_MSGBOX, g_Factions[slot][fcName], text, "Nazad", "");
}

static stock Fac_ShowMembers(playerid, slot)
{
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "SELECT `id`, `name`, `faction_rank` FROM `accounts` WHERE `faction` = %d ORDER BY `faction_rank` DESC, `name` LIMIT %d",
        g_Factions[slot][fcDbId], MAX_FAC_LISTED);
    mysql_tquery(g_SQL, query, "OnFactionMembers", "ddd", playerid, g_AccountRace[playerid], g_Factions[slot][fcDbId]);
}

forward OnFactionMembers(playerid, race, faction_dbid);
public OnFactionMembers(playerid, race, faction_dbid)
{
    new slot = Fac_FindSlotByDbId(faction_dbid);
    if (race != g_AccountRace[playerid] || slot == -1 || g_PlayerFac[playerid] != faction_dbid)
    {
        return 1;
    }
    new body[MAX_FAC_LISTED * 72 + 32], line[72], name[MAX_PLAYER_NAME + 1], id, rank, rows = cache_num_rows();
    strcopy(body, "Ime\tRank\tStatus\n");
    for (new row = 0; row < rows && row < MAX_FAC_LISTED; row++)
    {
        cache_get_value_name_int(row, "id", id);
        cache_get_value_name(row, "name", name);
        cache_get_value_name_int(row, "faction_rank", rank);
        rank = clamp(rank, 1, FAC_RANKS);
        format(line, sizeof(line), "%s\t%d - %s\t%s\n", name, rank, g_FacRankName[slot][rank - 1],
            Account_FindOnlineByDbId(id) != INVALID_PLAYER_ID ? (C_GREEN "na serveru") : (C_GREY "nije na serveru"));
        strcat(body, line);
        g_FacListed[playerid][row] = id;
        g_FacListedRank[playerid][row] = rank;
    }
    for (new row = rows; row < MAX_FAC_LISTED; row++)
    {
        g_FacListed[playerid][row] = 0;
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_MEMBERS, DIALOG_STYLE_TABLIST_HEADERS, "Clanovi frakcije", body, Fac_IsLeader(playerid) ? ("Izaberi") : ("Nazad"), "Zatvori");
    return 1;
}

static stock Fac_ShowRanks(playerid, slot)
{
    new body[512], line[80];
    strcopy(body, "Rank\tIme\tUniforma (m/z)\n");
    for (new r = 0; r < FAC_RANKS; r++)
    {
        format(line, sizeof(line), "%d\t%s\t%d / %d\n", r + 1, g_FacRankName[slot][r], g_FacSkinMale[slot][r], g_Factions[slot][fcSkinFemale]);
        strcat(body, line);
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_RANKS, DIALOG_STYLE_TABLIST_HEADERS, "Rankovi i uniforme", body, "Izmeni", "Nazad");
}

static stock Fac_ShowBudget(playerid, slot)
{
    new title[48];
    format(title, sizeof(title), "Budzet: $%d", g_Factions[slot][fcBudget]);
    ShowPlayerDialog(playerid, DIALOG_FAC_BUDGET, DIALOG_STYLE_LIST, title, "Ostavi novac u budzet\nPodigni novac iz budzeta", "Izaberi", "Nazad");
}

static stock Fac_Remove(playerid, slot, account_id, const name[])
{
    Fac_SetMemberById(account_id, 0, 0);
    new targetid = Account_FindOnlineByDbId(account_id), message[144];
    if (targetid != INVALID_PLAYER_ID && targetid != playerid)
    {
        Msg_Info(targetid, "Lider %s vas je izbacio iz frakcije %s.", Account_Name(playerid), g_Factions[slot][fcName]);
    }
    format(message, sizeof(message), "[%s] %s je izbacio %s iz frakcije.", g_Factions[slot][fcName], Account_Name(playerid), name);
    Fac_SendToMembers(slot, g_Factions[slot][fcColor], message);
    Msg_Success(playerid, "%s vise nije u frakciji.", name);
}

static stock Fac_SetRank(playerid, slot, account_id, const name[], rank)
{
    Fac_SetMemberById(account_id, g_Factions[slot][fcDbId], rank);
    new targetid = Account_FindOnlineByDbId(account_id);
    if (targetid != INVALID_PLAYER_ID && targetid != playerid)
    {
        Msg_Info(targetid, "Lider %s vam je dao rank %d: %s.", Account_Name(playerid), rank, g_FacRankName[slot][rank - 1]);
    }
    Msg_Success(playerid, "%s je sada rank %d: %s.", name, rank, g_FacRankName[slot][rank - 1]);
}

// The name in the first column of a tab list row.
static stock Fac_FirstColumn(const row[])
{
    new name[MAX_PLAYER_NAME + 1], end = strfind(row, "\t");
    strmid(name, row, 0, end == -1 ? strlen(row) : end);
    return name;
}

stock bool:Fac_OnDialogResponse(playerid, dialogid, response, listitem, const inputtext[])
{
    new slot = Fac_Of(playerid);
    switch (dialogid)
    {
        case DIALOG_FAC_MENU:
        {
            if (!response || slot == -1 || listitem < 0 || listitem >= _:E_FAC_ROW)
            {
                return true;
            }
            switch (g_FacMenuRows[playerid][E_FAC_ROW:listitem])
            {
                case FAC_ROW_INFO: Fac_ShowInfo(playerid, slot);
                case FAC_ROW_MEMBERS: Fac_ShowMembers(playerid, slot);
                case FAC_ROW_RANKS: if (Fac_IsLeader(playerid)) Fac_ShowRanks(playerid, slot);
                case FAC_ROW_BUDGET: if (Fac_IsLeader(playerid)) Fac_ShowBudget(playerid, slot);
                case FAC_ROW_LEAVE:
                {
                    ShowPlayerDialog(playerid, DIALOG_FAC_LEAVE, DIALOG_STYLE_MSGBOX, "Napusti frakciju", "Da li sigurno napustate frakciju?", "Napusti", "Odustani");
                }
            }
        }
        case DIALOG_FAC_INFO:
        {
            Fac_ShowMenu(playerid);
        }
        case DIALOG_FAC_LEAVE:
        {
            if (response && slot != -1 && !Fac_IsLeader(playerid))
            {
                new message[144];
                format(message, sizeof(message), "[%s] %s je napustio frakciju.", g_Factions[slot][fcName], Account_Name(playerid));
                Fac_SendToMembers(slot, g_Factions[slot][fcColor], message);
                Fac_SetMember(playerid, 0, 0);
            }
        }
        case DIALOG_FAC_MEMBERS:
        {
            if (!response)
            {
                return true;
            }
            if (slot == -1 || !Fac_IsLeader(playerid) || listitem < 0 || listitem >= MAX_FAC_LISTED || g_FacListed[playerid][listitem] == 0)
            {
                Fac_ShowMenu(playerid);
                return true;
            }
            if (g_FacListedRank[playerid][listitem] >= FAC_RANKS)
            {
                Msg_Error(playerid, "Lidera menja samo admin.");
                Fac_ShowMembers(playerid, slot);
                return true;
            }
            g_FacPicked[playerid] = listitem;
            strcopy(g_FacPickedName[playerid], Fac_FirstColumn(inputtext));
            new title[48];
            format(title, sizeof(title), "Clan: %s", g_FacPickedName[playerid]);
            ShowPlayerDialog(playerid, DIALOG_FAC_MEMBER, DIALOG_STYLE_LIST, title, "Promeni rank\n" C_RED "Izbaci iz frakcije", "Izaberi", "Nazad");
        }
        case DIALOG_FAC_MEMBER:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response)
            {
                Fac_ShowMembers(playerid, slot);
                return true;
            }
            g_FacRankField[playerid] = listitem;
            if (listitem == 0)
            {
                ShowPlayerDialog(playerid, DIALOG_FAC_MEMBER_INPUT, DIALOG_STYLE_INPUT, "Promeni rank", "Novi rank (1-5; rank 6 je lider i daje ga admin):", "Postavi", "Nazad");
            }
            else
            {
                ShowPlayerDialog(playerid, DIALOG_FAC_MEMBER_INPUT, DIALOG_STYLE_MSGBOX, "Izbaci iz frakcije", "Da li sigurno izbacujete ovog clana?", "Izbaci", "Nazad");
            }
        }
        case DIALOG_FAC_MEMBER_INPUT:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response)
            {
                Fac_ShowMembers(playerid, slot);
                return true;
            }
            new picked = g_FacPicked[playerid], account_id = g_FacListed[playerid][picked];
            if (account_id == 0)
            {
                return true;
            }
            Fac_ShowMembersAfter(playerid, slot, account_id, inputtext);
        }
        case DIALOG_FAC_INFO_PLAIN:
        {
        }
        case DIALOG_FAC_RANKS:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response || listitem < 0 || listitem >= FAC_RANKS)
            {
                Fac_ShowMenu(playerid);
                return true;
            }
            g_FacRankPicked[playerid] = listitem;
            new title[48];
            format(title, sizeof(title), "Rank %d: %s", listitem + 1, g_FacRankName[slot][listitem]);
            ShowPlayerDialog(playerid, DIALOG_FAC_RANK, DIALOG_STYLE_LIST, title, "Ime ranka\nMuska uniforma (skin za ovaj rank)\nZenska uniforma (isti za sve rankove)", "Izaberi", "Nazad");
        }
        case DIALOG_FAC_RANK:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response || listitem < 0 || listitem > 2)
            {
                Fac_ShowRanks(playerid, slot);
                return true;
            }
            g_FacRankField[playerid] = listitem;
            ShowPlayerDialog(playerid, DIALOG_FAC_RANK_INPUT, DIALOG_STYLE_INPUT, "Rank",
                listitem == 0 ? ("Novo ime ranka (2-24 znaka):") : ("ID skina (1-311; 0 = svoja odeca):"), "Postavi", "Nazad");
        }
        case DIALOG_FAC_RANK_INPUT:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response)
            {
                Fac_ShowRanks(playerid, slot);
                return true;
            }
            new rank = g_FacRankPicked[playerid];
            if (g_FacRankField[playerid] == 0)
            {
                if (!Fac_IsValidText(inputtext, 2, FAC_RANK_LENGTH))
                {
                    Msg_Error(playerid, "Ime ranka ima 2-%d znakova, bez { } %% ~ i |.", FAC_RANK_LENGTH);
                    Fac_ShowRanks(playerid, slot);
                    return true;
                }
                strcopy(g_FacRankName[slot][rank], inputtext, FAC_RANK_LENGTH + 1);
            }
            else
            {
                new skin = strval(inputtext);
                if (isnull(inputtext) || !Fac_IsValidSkin(skin))
                {
                    Msg_Error(playerid, "Skin je od 1 do 311 (bez 74), ili 0 za svoju odecu.");
                    Fac_ShowRanks(playerid, slot);
                    return true;
                }
                if (g_FacRankField[playerid] == 1)
                {
                    g_FacSkinMale[slot][rank] = skin;
                }
                else
                {
                    g_Factions[slot][fcSkinFemale] = skin;
                }
                Fac_UpdateUniforms(slot);
            }
            Fac_Save(slot);
            Msg_Success(playerid, "Rank %d je izmenjen.", rank + 1);
            Fac_ShowRanks(playerid, slot);
        }
        case DIALOG_FAC_BUDGET:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response)
            {
                Fac_ShowMenu(playerid);
                return true;
            }
            g_FacBudgetIn[playerid] = listitem == 0;
            ShowPlayerDialog(playerid, DIALOG_FAC_BUDGET_INPUT, DIALOG_STYLE_INPUT, "Budzet", listitem == 0 ? ("Koliko ostavljate (gotovina):") : ("Koliko podizete:"),
                "U redu", "Nazad");
        }
        case DIALOG_FAC_BUDGET_INPUT:
        {
            if (slot == -1 || !Fac_IsLeader(playerid))
            {
                return true;
            }
            if (!response)
            {
                Fac_ShowBudget(playerid, slot);
                return true;
            }
            Fac_MoveBudget(playerid, slot, strval(inputtext));
            Fac_ShowBudget(playerid, slot);
        }
        case DIALOG_FAC_INVITE:
        {
            Fac_AnswerInvite(playerid, bool:response);
        }
        case DIALOG_FAC_ADMIN_LIST:
        {
            if (!response || !Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
            {
                return true;
            }
            new subject[8];
            strmid(subject, inputtext, 0, strfind(inputtext, "\t") == -1 ? strlen(inputtext) : strfind(inputtext, "\t"));
            Fac_ShowEditMenu(playerid, strval(subject));
        }
        default:
        {
            return false;
        }
    }
    return true;
}

// The rank change or the removal picked for a member in /frakcija.
static stock Fac_ShowMembersAfter(playerid, slot, account_id, const inputtext[])
{
    new name[MAX_PLAYER_NAME + 1];
    strcopy(name, g_FacPickedName[playerid]);
    if (g_FacRankField[playerid] == 0)
    {
        new rank = strval(inputtext);
        if (rank < 1 || rank > FAC_RANKS - 1)
        {
            Msg_Error(playerid, "Rank je od 1 do %d; lidera postavlja admin.", FAC_RANKS - 1);
        }
        else
        {
            Fac_SetRank(playerid, slot, account_id, name, rank);
        }
    }
    else
    {
        Fac_Remove(playerid, slot, account_id, name);
    }
    Fac_ShowMembers(playerid, slot);
}

// New uniforms show at once on the members who are on duty.
static stock Fac_UpdateUniforms(slot)
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_FacDuty[i] && g_PlayerFac[i] == g_Factions[slot][fcDbId])
        {
            Staff_UpdateLook(i);
        }
    }
}

static stock Fac_MoveBudget(playerid, slot, amount)
{
    if (amount < 1)
    {
        Msg_Error(playerid, "Unesite iznos veci od 0.");
        return;
    }
    new reason[48];
    format(reason, sizeof(reason), "budzet frakcije %s", g_Factions[slot][fcName]);
    if (g_FacBudgetIn[playerid])
    {
        if (g_Factions[slot][fcBudget] + amount > FAC_BUDGET_MAX)
        {
            Msg_Error(playerid, "Budzet moze imati najvise $%d.", FAC_BUDGET_MAX);
            return;
        }
        if (!Money_Take(playerid, amount, reason))
        {
            return;
        }
        g_Factions[slot][fcBudget] += amount;
        Msg_Success(playerid, "Ostavili ste $%d u budzet. Budzet: $%d", amount, g_Factions[slot][fcBudget]);
    }
    else
    {
        if (amount > g_Factions[slot][fcBudget])
        {
            Msg_Error(playerid, "U budzetu ima samo $%d.", g_Factions[slot][fcBudget]);
            return;
        }
        g_Factions[slot][fcBudget] -= amount;
        Money_GiveCash(playerid, amount, reason);
        Msg_Success(playerid, "Podigli ste $%d iz budzeta. Budzet: $%d", amount, g_Factions[slot][fcBudget]);
    }
    Fac_Save(slot);
    Account_Save(playerid);
}

static stock Fac_AnswerInvite(playerid, bool:accept)
{
    new inviter = g_FacInviteFrom[playerid], faction_dbid = g_FacInviteFaction[playerid], slot = Fac_FindSlotByDbId(faction_dbid);
    g_FacInviteFrom[playerid] = INVALID_PLAYER_ID;
    if (!accept)
    {
        if (inviter != INVALID_PLAYER_ID && IsPlayerConnected(inviter))
        {
            Msg_Info(inviter, "%s je odbio poziv u frakciju.", Account_Name(playerid));
        }
        return;
    }
    if (slot == -1 || gettime() > g_FacInviteUntil[playerid] || g_PlayerFac[playerid] != 0)
    {
        Msg_Error(playerid, "Poziv vise ne vazi.");
        return;
    }
    Fac_SetMember(playerid, faction_dbid, 1);
    new message[144];
    format(message, sizeof(message), "[%s] %s je novi clan (rank 1: %s).", g_Factions[slot][fcName], Account_Name(playerid), g_FacRankName[slot][0]);
    Fac_SendToMembers(slot, g_Factions[slot][fcColor], message);
    Msg_Success(playerid, "Postali ste clan frakcije %s. Meni: /frakcija", g_Factions[slot][fcName]);
}

cmd:frakcija(playerid, params[])
{
    Fac_ShowMenu(playerid);
    return 1;
}

cmd:fpozovi(playerid, params[])
{
    new slot = Fac_RequireLeader(playerid), targetid;
    if (slot == -1)
    {
        return 1;
    }
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/fpozovi [id ili ime] (poziv u frakciju)");
        return 1;
    }
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid) || targetid == playerid)
    {
        Msg_Error(playerid, "Igrac nije na serveru.");
        return 1;
    }
    if (g_PlayerFac[targetid] != 0)
    {
        Msg_Error(playerid, "Taj igrac je vec u frakciji.");
        return 1;
    }
    g_FacInviteFrom[targetid] = playerid;
    g_FacInviteFaction[targetid] = g_Factions[slot][fcDbId];
    g_FacInviteUntil[targetid] = gettime() + FAC_INVITE_SECONDS;
    new text[160];
    format(text, sizeof(text), "%s vas poziva u frakciju %s (%s).\n\nPoziv vazi %d sekundi.", Account_Name(playerid), g_Factions[slot][fcName],
        g_FacTypeNames[g_Factions[slot][fcType]], FAC_INVITE_SECONDS);
    ShowPlayerDialog(targetid, DIALOG_FAC_INVITE, DIALOG_STYLE_MSGBOX, "Poziv u frakciju", text, "Prihvati", "Odbij");
    Msg_Success(playerid, "Poslali ste poziv igracu %s.", Account_Name(targetid));
    return 1;
}

cmd:izbaciclana(playerid, params[])
{
    new slot = Fac_RequireLeader(playerid), targetid;
    if (slot == -1)
    {
        return 1;
    }
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/izbaciclana [id ili ime] (clanove van servera izbacujete u /frakcija)");
        return 1;
    }
    if (Fac_CheckSubordinate(playerid, targetid, slot))
    {
        Fac_Remove(playerid, slot, g_Player[targetid][pDbId], Account_Name(targetid));
    }
    return 1;
}

cmd:giverank(playerid, params[])
{
    new slot = Fac_RequireLeader(playerid), targetid, rank;
    if (slot == -1)
    {
        return 1;
    }
    if (sscanf(params, "ud", targetid, rank) || rank < 1 || rank > FAC_RANKS - 1)
    {
        Msg_Usage(playerid, "/giverank [id ili ime] [1-%d] (lidera postavlja admin)", FAC_RANKS - 1);
        return 1;
    }
    if (Fac_CheckSubordinate(playerid, targetid, slot))
    {
        Fac_SetRank(playerid, slot, g_Player[targetid][pDbId], Account_Name(targetid), rank);
    }
    return 1;
}

cmd:napustifrakciju(playerid, params[])
{
    if (Fac_Of(playerid) == -1)
    {
        Msg_Error(playerid, "Niste u frakciji.");
        return 1;
    }
    if (Fac_IsLeader(playerid))
    {
        Msg_Error(playerid, "Lider ne moze sam da napusti frakciju; javite se adminu.");
        return 1;
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_LEAVE, DIALOG_STYLE_MSGBOX, "Napusti frakciju", "Da li sigurno napustate frakciju?", "Napusti", "Odustani");
    return 1;
}

cmd:clanovi(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Niste u frakciji.");
        return 1;
    }
    new body[2048], line[96], count;
    strcopy(body, "Ime\tRank\tDuznost\n");
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_PlayerFac[i] == g_Factions[slot][fcDbId])
        {
            format(line, sizeof(line), "%s (%d)\t%d - %s\t%s\n", Account_Name(i), i, g_PlayerFacRank[i], Fac_RankName(i), g_FacDuty[i] ? (C_GREEN "da") : ("ne"));
            strcat(body, line);
            count++;
        }
    }
    new title[64];
    format(title, sizeof(title), "%s - na serveru: %d", g_Factions[slot][fcName], count);
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO_PLAIN, DIALOG_STYLE_TABLIST_HEADERS, title, body, "Zatvori", "");
    return 1;
}

cmd:lideri(playerid, params[])
{
    new body[1024], line[96], count;
    strcopy(body, "Frakcija\tLider\n");
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        new slot = Fac_Of(i);
        if (Account_IsLoggedIn(i) && slot != -1 && g_PlayerFacRank[i] == FAC_RANKS)
        {
            format(line, sizeof(line), "%s\t%s (%d)\n", g_Factions[slot][fcName], Account_Name(i), i);
            strcat(body, line);
            count++;
        }
    }
    if (count == 0)
    {
        Msg_Info(playerid, "Nijedan lider frakcije nije na serveru.");
        return 1;
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO_PLAIN, DIALOG_STYLE_TABLIST_HEADERS, "Lideri na serveru", body, "Zatvori", "");
    return 1;
}

cmd:duty(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1 || !Fac_IsLegal(slot))
    {
        Msg_Error(playerid, "Duznost imaju samo clanovi legalnih frakcija.");
        return 1;
    }
    if (!Fac_IsAtLocker(playerid, slot))
    {
        Msg_Error(playerid, "Na duznost idete kod ormarica svoje frakcije.");
        return 1;
    }
    if (g_FacDuty[playerid])
    {
        Fac_EndDuty(playerid);
        Chat_Action(playerid, "ostavlja uniformu u ormaric.");
        Msg_Info(playerid, "Niste vise na duznosti.");
        return 1;
    }
    if (g_JobDuty[playerid])
    {
        Msg_Error(playerid, "Prvo zavrsite smenu na poslu (/oprema).");
        return 1;
    }
    Fac_StartDuty(playerid);
    Chat_Action(playerid, "oblaci uniformu.");
    Msg_Success(playerid, "Na duznosti ste (%s, %s). Kraj: /duty kod ormarica.", g_Factions[slot][fcName], Fac_RankName(playerid));
    return 1;
}

cmd:f(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Niste u frakciji.");
        return 1;
    }
    if (isnull(params))
    {
        Msg_Usage(playerid, "/f [tekst] (OOC chat frakcije)");
        return 1;
    }
    new message[192];
    format(message, sizeof(message), "(( [F] %s %s: %s ))", Fac_RankName(playerid), Account_Name(playerid), Chat_CleanText(params));
    Fac_SendToMembers(slot, g_Factions[slot][fcColor], message);
    return 1;
}

cmd:r(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1 || !Fac_IsLegal(slot) || !g_FacDuty[playerid])
    {
        Msg_Error(playerid, "Radio imaju clanovi legalnih frakcija na duznosti.");
        return 1;
    }
    if (isnull(params))
    {
        Msg_Usage(playerid, "/r [tekst] (radio frakcije)");
        return 1;
    }
    new message[192];
    format(message, sizeof(message), "** [Radio] %s %s: %s **", Fac_RankName(playerid), Account_Name(playerid), Chat_CleanText(params));
    Fac_SendToMembers(slot, g_Factions[slot][fcColor], message, true);
    format(message, sizeof(message), "%s kaze (radio): %s", Account_Name(playerid), Chat_CleanText(params));
    Chat_SendNearby(playerid, CHAT_RADIUS_LOW, COLOR_WHITE, message, true);
    return 1;
}

cmd:d(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1 || !Fac_IsLegal(slot) || g_Factions[slot][fcType] == FAC_TYPE_NEWS || !g_FacDuty[playerid])
    {
        Msg_Error(playerid, "Kanal sluzbi imaju policija, hitna, vlada i vojska na duznosti.");
        return 1;
    }
    if (isnull(params))
    {
        Msg_Usage(playerid, "/d [tekst] (kanal svih sluzbi)");
        return 1;
    }
    new message[192];
    format(message, sizeof(message), "** [D] [%s] %s %s: %s **", g_Factions[slot][fcName], Fac_RankName(playerid), Account_Name(playerid), Chat_CleanText(params));
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        new other = Fac_Of(i);
        if (Account_IsLoggedIn(i) && other != -1 && g_FacDuty[i] && Fac_IsLegal(other) && g_Factions[other][fcType] != FAC_TYPE_NEWS)
        {
            Chat_Send(i, 0xFF8282FF, message, true);
        }
    }
    return 1;
}

flags:f(CMD_FLAG_CHAT)
flags:r(CMD_FLAG_CHAT)
flags:d(CMD_FLAG_CHAT)

static const g_FacEditMenu[][E_MENU_ITEM] =
{
    { ADMIN_LEVEL_HEAD, "Ime", "izmenifrakciju %s ime", "Novo ime (3-32 znaka):" },
    { ADMIN_LEVEL_HEAD, "Tip", "izmenifrakciju %s tip", "Tip 1-7 (policija, hitna, vlada, novinari, vojska, banda, mafija):" },
    { ADMIN_LEVEL_HEAD, "Boja", "izmenifrakciju %s boja", "Boja u obliku RRGGBB (npr. 2641FE):" },
    { ADMIN_LEVEL_HEAD, "Ormaric ovde (gde stojite)", "izmenifrakciju %s ormaric", "" },
    { ADMIN_LEVEL_HEAD, "Idi do ormarica", "izmenifrakciju %s idi", "" },
    { ADMIN_LEVEL_HEAD, "Budzet (postavi iznos)", "izmenifrakciju %s budzet", "Novi iznos budzeta:" },
    { ADMIN_LEVEL_HEAD, "Obrisi frakciju", "izmenifrakciju %s obrisi", "" }
};

static stock Fac_ShowEditMenu(playerid, dbid)
{
    new slot = Fac_FindSlotByDbId(dbid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Frakcija sa tim ID-jem ne postoji. Spisak: /frakcije");
        return;
    }
    new title[64], subject[8];
    format(title, sizeof(title), "Frakcija %d - %s", dbid, g_Factions[slot][fcName]);
    valstr(subject, dbid);
    Menu_Show(playerid, title, g_FacEditMenu, sizeof(g_FacEditMenu), subject);
}

static stock Fac_CountOnline(slot)
{
    new count;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_PlayerFac[i] == g_Factions[slot][fcDbId])
        {
            count++;
        }
    }
    return count;
}

cmd:frakcije(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new body[MAX_FACTIONS * 80 + 48], line[80];
    strcopy(body, "ID\tIme\tTip\tNa serveru\n");
    for (new i = 0; i < MAX_FACTIONS; i++)
    {
        if (g_Factions[i][fcUsed])
        {
            format(line, sizeof(line), "%d\t%s\t%s\t%d\n", g_Factions[i][fcDbId], g_Factions[i][fcName], g_FacTypeNames[g_Factions[i][fcType]], Fac_CountOnline(i));
            strcat(body, line);
        }
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_ADMIN_LIST, DIALOG_STYLE_TABLIST_HEADERS, "Frakcije", body, "Izmeni", "Zatvori");
    return 1;
}

cmd:napravifrakciju(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new type, name[FAC_NAME_LENGTH + 1];
    if (sscanf(params, "ds[33]", type, name) || type < 1 || type > _:E_FAC_TYPE)
    {
        Msg_Usage(playerid, "/napravifrakciju [tip 1-7] [ime] (1 policija, 2 hitna, 3 vlada, 4 novinari, 5 vojska, 6 banda, 7 mafija)");
        return 1;
    }
    if (!Fac_IsValidText(name, 3, FAC_NAME_LENGTH))
    {
        Msg_Error(playerid, "Ime ima 3-%d znakova, bez { } %% ~ i |.", FAC_NAME_LENGTH);
        return 1;
    }
    new slot = Fac_Create(E_FAC_TYPE:(type - 1), name);
    if (slot == -1)
    {
        Msg_Error(playerid, "Dostignut je najveci broj frakcija (%d).", MAX_FACTIONS);
        return 1;
    }
    new details[80];
    format(details, sizeof(details), "frakcija %d: %s (%s)", g_Factions[slot][fcDbId], name, g_FacTypeNames[g_Factions[slot][fcType]]);
    Staff_Log(playerid, "faction", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Napravljena je %s. Ormaric i ostalo: /izmenifrakciju %d", details, g_Factions[slot][fcDbId]);
    return 1;
}

static stock Fac_Delete(slot)
{
    new dbid = g_Factions[slot][fcDbId], query[128];
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_PlayerFac[i] == dbid)
        {
            Fac_EndDuty(i);
            g_PlayerFac[i] = 0;
            g_PlayerFacRank[i] = 0;
            Msg_Info(i, "Frakcija %s je ugasena.", g_Factions[slot][fcName]);
        }
    }
    for (new v = 1; v < MAX_VEHICLES; v++)
    {
        if (g_FacVehicle[v] == slot)
        {
            Fac_DestroyVehicle(v);
        }
    }
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `faction` = 0, `faction_rank` = 0 WHERE `faction` = %d", dbid);
    mysql_tquery(g_SQL, query);
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `faction_vehicles` WHERE `faction_id` = %d", dbid);
    mysql_tquery(g_SQL, query);
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `factions` WHERE `id` = %d", dbid);
    mysql_tquery(g_SQL, query);
    g_Factions[slot][fcUsed] = false;
    Fac_RefreshLocker(slot);
}

cmd:izmenifrakciju(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new dbid, option[12], value[FAC_NAME_LENGTH + 1];
    if (sscanf(params, "dS()[12]S()[33]", dbid, option, value))
    {
        Msg_Usage(playerid, "/izmenifrakciju [id] (otvara meni; spisak: /frakcije)");
        return 1;
    }
    new slot = Fac_FindSlotByDbId(dbid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Frakcija sa tim ID-jem ne postoji. Spisak: /frakcije");
        return 1;
    }
    if (isnull(option))
    {
        Fac_ShowEditMenu(playerid, dbid);
        return 1;
    }
    new details[96], number = strval(value);
    if (!strcmp(option, "ime", true))
    {
        if (!Fac_IsValidText(value, 3, FAC_NAME_LENGTH))
        {
            Msg_Error(playerid, "Ime ima 3-%d znakova, bez { } %% ~ i |.", FAC_NAME_LENGTH);
            return 1;
        }
        strcopy(g_Factions[slot][fcName], value, FAC_NAME_LENGTH + 1);
        format(details, sizeof(details), "frakcija %d: ime %s", dbid, value);
    }
    else if (!strcmp(option, "tip", true))
    {
        if (number < 1 || number > _:E_FAC_TYPE)
        {
            Msg_Error(playerid, "Tip je od 1 do %d.", _:E_FAC_TYPE);
            return 1;
        }
        g_Factions[slot][fcType] = E_FAC_TYPE:(number - 1);
        for (new i = 0; i < MAX_PLAYERS; i++)
        {
            if (Account_IsLoggedIn(i) && g_PlayerFac[i] == dbid && !Fac_IsLegal(slot))
            {
                Fac_EndDuty(i);
            }
        }
        format(details, sizeof(details), "frakcija %d: tip %s", dbid, g_FacTypeNames[g_Factions[slot][fcType]]);
    }
    else if (!strcmp(option, "boja", true))
    {
        new color;
        if (sscanf(value, "x", color) || strlen(value) != 6)
        {
            Msg_Error(playerid, "Boja se pise kao RRGGBB, npr. 2641FE.");
            return 1;
        }
        g_Factions[slot][fcColor] = (color << 8) | 0xFF;
        format(details, sizeof(details), "frakcija %d: boja %s", dbid, value);
    }
    else if (!strcmp(option, "ormaric", true))
    {
        GetPlayerPos(playerid, g_Factions[slot][fcLockerX], g_Factions[slot][fcLockerY], g_Factions[slot][fcLockerZ]);
        g_Factions[slot][fcLockerInterior] = GetPlayerInterior(playerid);
        g_Factions[slot][fcLockerWorld] = GetPlayerVirtualWorld(playerid);
        g_Factions[slot][fcHasLocker] = true;
        format(details, sizeof(details), "frakcija %d: ormaric postavljen", dbid);
    }
    else if (!strcmp(option, "idi", true))
    {
        if (!g_Factions[slot][fcHasLocker])
        {
            Msg_Error(playerid, "Ormaric nije postavljen.");
            return 1;
        }
        Staff_TeleportTo(playerid, g_Factions[slot][fcLockerX], g_Factions[slot][fcLockerY], g_Factions[slot][fcLockerZ], g_Factions[slot][fcLockerInterior],
            g_Factions[slot][fcLockerWorld]);
        return 1;
    }
    else if (!strcmp(option, "budzet", true))
    {
        if (isnull(value) || number < 0 || number > FAC_BUDGET_MAX)
        {
            Msg_Error(playerid, "Budzet je od 0 do $%d.", FAC_BUDGET_MAX);
            return 1;
        }
        g_Factions[slot][fcBudget] = number;
        format(details, sizeof(details), "frakcija %d: budzet $%d", dbid, number);
    }
    else if (!strcmp(option, "obrisi", true))
    {
        format(details, sizeof(details), "frakcija %d obrisana (%s)", dbid, g_Factions[slot][fcName]);
        Fac_Delete(slot);
        Staff_Log(playerid, "faction", INVALID_PLAYER_ID, details);
        Msg_Admin(playerid, "Obrisana je %s.", details);
        return 1;
    }
    else
    {
        Msg_Error(playerid, "Nepoznata opcija. Sve opcije otvara /izmenifrakciju %d", dbid);
        return 1;
    }
    Fac_Save(slot);
    Fac_RefreshLocker(slot);
    for (new v = 1; v < MAX_VEHICLES; v++)
    {
        if (g_FacVehicle[v] == slot)
        {
            Fac_LabelVehicle(v);
        }
    }
    Staff_Log(playerid, "faction", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Izmenjena je %s.", details);
    return 1;
}

// Admins put players in a faction at any rank, the leader (rank 6) included; 0 as the faction takes them out.
static stock Fac_AdminSet(playerid, targetid, faction_dbid, rank)
{
    new slot = Fac_FindSlotByDbId(faction_dbid), details[96];
    Fac_SetMember(targetid, faction_dbid, rank);
    if (faction_dbid == 0)
    {
        format(details, sizeof(details), "izbacen iz frakcije");
        Msg_Info(targetid, "Admin %s vas je izbacio iz frakcije.", Account_Name(playerid));
    }
    else
    {
        format(details, sizeof(details), "frakcija %s, rank %d (%s)", g_Factions[slot][fcName], rank, g_FacRankName[slot][rank - 1]);
        Msg_Info(targetid, "Admin %s vas je postavio u frakciju %s, rank %d: %s.", Account_Name(playerid), g_Factions[slot][fcName], rank, g_FacRankName[slot][rank - 1]);
    }
    Staff_Log(playerid, "setfaction", targetid, details);
    Msg_Admin(playerid, "%s: %s.", Account_Name(targetid), details);
}

cmd:makeleader(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new targetid, dbid;
    if (sscanf(params, "ud", targetid, dbid))
    {
        Msg_Usage(playerid, "/makeleader [id ili ime] [id frakcije] (spisak: /frakcije; 0 skida iz frakcije)");
        return 1;
    }
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid))
    {
        Msg_Error(playerid, "Igrac nije na serveru.");
        return 1;
    }
    if (dbid != 0 && Fac_FindSlotByDbId(dbid) == -1)
    {
        Msg_Error(playerid, "Frakcija sa tim ID-jem ne postoji. Spisak: /frakcije");
        return 1;
    }
    Fac_AdminSet(playerid, targetid, dbid, FAC_RANKS);
    return 1;
}

cmd:setfrakcija(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new targetid, dbid, rank = 1;
    if (sscanf(params, "udD(1)", targetid, dbid, rank) || rank < 1 || rank > FAC_RANKS)
    {
        Msg_Usage(playerid, "/setfrakcija [id ili ime] [id frakcije, 0 = nijedna] [rank 1-6]");
        return 1;
    }
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid))
    {
        Msg_Error(playerid, "Igrac nije na serveru.");
        return 1;
    }
    if (dbid != 0 && Fac_FindSlotByDbId(dbid) == -1)
    {
        Msg_Error(playerid, "Frakcija sa tim ID-jem ne postoji. Spisak: /frakcije");
        return 1;
    }
    Fac_AdminSet(playerid, targetid, dbid, rank);
    return 1;
}

cmd:fvozilo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new dbid, model, color1, color2;
    if (sscanf(params, "dddd", dbid, model, color1, color2) || model < 400 || model > 611 || color1 < 0 || color1 > 255 || color2 < 0 || color2 > 255)
    {
        Msg_Usage(playerid, "/fvozilo [id frakcije] [model 400-611] [boja1] [boja2] (vozilo stoji tu gde ste vi)");
        return 1;
    }
    new slot = Fac_FindSlotByDbId(dbid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Frakcija sa tim ID-jem ne postoji. Spisak: /frakcije");
        return 1;
    }
    if (GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0)
    {
        Msg_Error(playerid, "Vozilo frakcije mora biti napolju.");
        return 1;
    }
    new Float:x, Float:y, Float:z, Float:a, vdbid = Utils_FreeDbId("Fac_FindVehicleByDbId");
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    new vehicleid = Fac_SpawnVehicle(vdbid, slot, model, x, y, z + 1.0, a, color1, color2);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        Msg_Error(playerid, "Vozilo nije moguce napraviti.");
        return 1;
    }
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `faction_vehicles` (`id`, `faction_id`, `model`, `x`, `y`, `z`, `a`, `color1`, `color2`) VALUES (%d, %d, %d, %f, %f, %f, %f, %d, %d)",
        vdbid, dbid, model, x, y, z + 1.0, a, color1, color2);
    mysql_tquery(g_SQL, query);
    new details[80];
    format(details, sizeof(details), "vozilo frakcije %d: model %d, %s", vdbid, model, g_Factions[slot][fcName]);
    Staff_Log(playerid, "faction_vehicle", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Napravljeno je %s. Brisanje: /obrisifvozilo u njemu.", details);
    return 1;
}

cmd:obrisifvozilo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid == 0 || g_FacVehicle[vehicleid] == -1)
    {
        Msg_Error(playerid, "Sedite u vozilo frakcije koje brisete.");
        return 1;
    }
    new query[96], details[80], vdbid = g_FacVehicleDbId[vehicleid];
    format(details, sizeof(details), "vozilo frakcije %d obrisano (%s)", vdbid, g_Factions[g_FacVehicle[vehicleid]][fcName]);
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `faction_vehicles` WHERE `id` = %d", vdbid);
    mysql_tquery(g_SQL, query);
    Fac_DestroyVehicle(vehicleid);
    Staff_Log(playerid, "faction_vehicle", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Obrisano je %s.", details);
    return 1;
}
