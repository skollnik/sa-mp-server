#define TRUCK_MODEL             (515)
#define TRUCK_TRAILER_MODEL     (435)
#define TRUCK_VEHICLE_RESPAWN_S (600)
#define MAX_TRUCK_ROUTES        (20)
#define TRUCK_ROUTE_NAME        (32)
#define TRUCK_SKILL_MAX         (5)
// Each skill level above the first adds this share to a tour's pay.
#define TRUCK_SKILL_BONUS       (10)
// A tour starts only this close to a depot, where the trucks and trailers stand.
#define TRUCK_DEPOT_RADIUS      (150.0)
#define TRUCK_CHECKPOINT_SIZE   (6.0)
#define TRUCK_UNLOAD_MS         (5000)
#define TRUCK_AWAY_LIMIT_S      (120)
#define TRUCK_DETACHED_LIMIT_S  (60)
#define TRUCK_COOLDOWN_S        (30)
// Faster than a loaded truck can go there and back, in metres per second; a quicker tour is not paid.
#define TRUCK_MAX_SPEED         (45.0)

enum E_TRUCK_STAGE
{
    TRUCK_STAGE_NONE,
    TRUCK_STAGE_TO_DESTINATION,
    TRUCK_STAGE_UNLOADING,
    TRUCK_STAGE_RETURN
}

enum E_TRUCK_ROUTE
{
    bool:trUsed,
    trDbId,
    trName[TRUCK_ROUTE_NAME + 1],
    Float:trX,
    Float:trY,
    Float:trZ,
    trPay,
    trSkill
}

enum E_TRUCK_TOUR
{
    E_TRUCK_STAGE:ttStage,
    ttRoute,
    ttTruck,
    ttTrailer,
    Float:ttDepotX,
    Float:ttDepotY,
    Float:ttDepotZ,
    ttStartedAt,
    ttAwaySeconds,
    ttDetachedSeconds,
    ttTimer
}

// Tours a skill level needs, from level 1 up.
static const g_TruckSkillTours[TRUCK_SKILL_MAX] = { 0, 20, 50, 100, 200 };

// The trucks and trailers stand where the reference mod parks them in the Ocean Docks depot.
static const Float:g_TruckSpots[][4] =
{
    { 2395.1440, -2126.4961, 14.5714, 271.1878 },
    { 2395.3259, -2116.4395, 14.5709, 267.2976 },
    { 2394.8855, -2106.0710, 14.5696, 269.2478 },
    { 2395.1021, -2095.9446, 14.5712, 269.3221 },
    { 2393.4082, -2086.0652, 14.5572, 269.6754 },
    { 2392.4846, -2074.9167, 14.5307, 270.4398 },
    { 2393.8010, -2064.7212, 14.5348, 266.2328 }
};

static const Float:g_TruckTrailerSpots[][4] =
{
    { 2460.1003, -2114.1707, 14.5645, 0.5876 },
    { 2484.7405, -2114.8010, 14.5698, 355.7834 },
    { 2509.7327, -2115.2505, 14.5547, 357.4313 },
    { 2435.6990, -2111.2280, 14.5640, 2.7189 },
    { 2428.3379, -2075.1323, 14.0605, 179.3530 },
    { 2458.6196, -2075.4775, 14.0615, 178.3409 },
    { 2437.9050, -2075.6030, 14.0615, 179.0500 },
    { 2448.1521, -2075.6626, 14.0615, 178.3409 }
};

// The first tours when the table is empty; admins change them in the game (/ture).
static const g_TruckDefaultRoutes[][E_TRUCK_ROUTE] =
{
    { true, 0, "Hrana i pice (Blueberry)",          213.0702,  -144.4281, 1.5859,  200, 1 },
    { true, 0, "Gradjevina (Montgomery)",       1318.7751, 312.9087,  19.4096, 200, 1 },
    { true, 0, "Hrana i pice (Las Venturas)",       2630.8691, 1672.0802, 10.8203, 450, 2 },
    { true, 0, "Odeca (Las Venturas)",              2899.4810, 2457.2295, 10.8203, 450, 2 },
    { true, 0, "Tezak materijal (San Fierro)",      -2263.0950, 2387.6343, 4.9761, 550, 3 },
    { true, 0, "Lak materijal (San Fierro)",        -2494.9722, 154.6078,  7.9431, 550, 3 }
};

new g_TruckRoutes[MAX_TRUCK_ROUTES][E_TRUCK_ROUTE];
new g_TruckTour[MAX_PLAYERS][E_TRUCK_TOUR];
new g_TruckTours[MAX_PLAYERS];
new g_TruckCooldownUntil[MAX_PLAYERS];
new g_TruckListed[MAX_PLAYERS][MAX_TRUCK_ROUTES];
new bool:g_TruckTrailer[MAX_VEHICLES];

stock Truck_Init()
{
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `truck_tours` INT NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `truck_routes` (" \
        "`id` INT UNSIGNED NOT NULL PRIMARY KEY, `name` VARCHAR(32) NOT NULL," \
        "`x` FLOAT NOT NULL, `y` FLOAT NOT NULL, `z` FLOAT NOT NULL," \
        "`pay` INT NOT NULL, `skill` TINYINT UNSIGNED NOT NULL DEFAULT 1" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    mysql_tquery(g_SQL, "SELECT * FROM `truck_routes` ORDER BY `skill`, `id`", "OnTruckRoutesLoaded");
    for (new i = 0; i < sizeof(g_TruckSpots); i++)
    {
        new vehicleid = AC_CreateVehicle(TRUCK_MODEL, g_TruckSpots[i][0], g_TruckSpots[i][1], g_TruckSpots[i][2], g_TruckSpots[i][3], 11, 11,
            TRUCK_VEHICLE_RESPAWN_S);
        if (vehicleid == INVALID_VEHICLE_ID)
        {
            continue;
        }
        g_JobVehicle[vehicleid] = JOB_TRUCKER;
        Fuel_Set(vehicleid, float(Fuel_TankSize(TRUCK_MODEL)));
        Veh_SetLabel(vehicleid, "[KAMIONDZIJA]", COLOR_GREY);
    }
    for (new i = 0; i < sizeof(g_TruckTrailerSpots); i++)
    {
        new vehicleid = AC_CreateVehicle(TRUCK_TRAILER_MODEL, g_TruckTrailerSpots[i][0], g_TruckTrailerSpots[i][1], g_TruckTrailerSpots[i][2],
            g_TruckTrailerSpots[i][3], -1, -1, TRUCK_VEHICLE_RESPAWN_S);
        if (vehicleid != INVALID_VEHICLE_ID)
        {
            g_TruckTrailer[vehicleid] = true;
        }
    }
    SetTimer("Truck_Tick", 1000, true);
}

forward OnTruckRoutesLoaded();
public OnTruckRoutesLoaded()
{
    new rows = cache_num_rows();
    if (rows == 0)
    {
        Truck_AddDefaultRoutes();
        return 1;
    }
    for (new row = 0; row < rows && row < MAX_TRUCK_ROUTES; row++)
    {
        g_TruckRoutes[row][trUsed] = true;
        cache_get_value_name_int(row, "id", g_TruckRoutes[row][trDbId]);
        cache_get_value_name(row, "name", g_TruckRoutes[row][trName], TRUCK_ROUTE_NAME + 1);
        cache_get_value_name_float(row, "x", g_TruckRoutes[row][trX]);
        cache_get_value_name_float(row, "y", g_TruckRoutes[row][trY]);
        cache_get_value_name_float(row, "z", g_TruckRoutes[row][trZ]);
        cache_get_value_name_int(row, "pay", g_TruckRoutes[row][trPay]);
        cache_get_value_name_int(row, "skill", g_TruckRoutes[row][trSkill]);
    }
    printf("[TRUCKER] %d routes loaded.", min(rows, MAX_TRUCK_ROUTES));
    return 1;
}

static stock Truck_AddDefaultRoutes()
{
    for (new i = 0; i < sizeof(g_TruckDefaultRoutes) && i < MAX_TRUCK_ROUTES; i++)
    {
        g_TruckRoutes[i] = g_TruckDefaultRoutes[i];
        g_TruckRoutes[i][trDbId] = i + 1;
        Truck_InsertRoute(i);
    }
    printf("[TRUCKER] %d default routes created.", sizeof(g_TruckDefaultRoutes));
}

static stock Truck_InsertRoute(slot)
{
    new query[256];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `truck_routes` (`id`, `name`, `x`, `y`, `z`, `pay`, `skill`) VALUES (%d, '%e', %f, %f, %f, %d, %d)",
        g_TruckRoutes[slot][trDbId], g_TruckRoutes[slot][trName], g_TruckRoutes[slot][trX], g_TruckRoutes[slot][trY], g_TruckRoutes[slot][trZ],
        g_TruckRoutes[slot][trPay], g_TruckRoutes[slot][trSkill]);
    mysql_tquery(g_SQL, query);
}

static stock Truck_SaveRoute(slot)
{
    new query[256];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `truck_routes` SET `name` = '%e', `x` = %f, `y` = %f, `z` = %f, `pay` = %d, `skill` = %d WHERE `id` = %d",
        g_TruckRoutes[slot][trName], g_TruckRoutes[slot][trX], g_TruckRoutes[slot][trY], g_TruckRoutes[slot][trZ], g_TruckRoutes[slot][trPay],
        g_TruckRoutes[slot][trSkill], g_TruckRoutes[slot][trDbId]);
    mysql_tquery(g_SQL, query);
}

forward Truck_FindRouteByDbId(dbid);
public Truck_FindRouteByDbId(dbid)
{
    for (new i = 0; i < MAX_TRUCK_ROUTES; i++)
    {
        if (g_TruckRoutes[i][trUsed] && g_TruckRoutes[i][trDbId] == dbid)
        {
            return i;
        }
    }
    return -1;
}

stock Truck_OnPlayerConnect(playerid)
{
    g_TruckTour[playerid][ttStage] = TRUCK_STAGE_NONE;
    g_TruckTour[playerid][ttTimer] = 0;
    g_TruckTours[playerid] = 0;
    g_TruckCooldownUntil[playerid] = 0;
}

stock Truck_OnLoadAccount(playerid)
{
    cache_get_value_name_int(0, "truck_tours", g_TruckTours[playerid]);
}

stock Truck_OnPlayerDisconnect(playerid)
{
    Truck_End(playerid);
}

stock Truck_Skill(playerid)
{
    new level = 1;
    while (level < TRUCK_SKILL_MAX && g_TruckTours[playerid] >= g_TruckSkillTours[level])
    {
        level++;
    }
    return level;
}

static stock Truck_PayFor(playerid, slot)
{
    return g_TruckRoutes[slot][trPay] * (100 + (Truck_Skill(playerid) - 1) * TRUCK_SKILL_BONUS) / 100;
}

static stock Truck_SaveTours(playerid)
{
    new query[96];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `truck_tours` = %d WHERE `id` = %d", g_TruckTours[playerid], g_Player[playerid][pDbId]);
    mysql_tquery(g_SQL, query);
}

stock Truck_ShowSkill(playerid)
{
    new level = Truck_Skill(playerid);
    if (level >= TRUCK_SKILL_MAX)
    {
        Msg_Info(playerid, "Skill kamiondzije: %d/%d (najvisi), %d tura, +%d%% na platu.", level, TRUCK_SKILL_MAX, g_TruckTours[playerid], (level - 1) * TRUCK_SKILL_BONUS);
        return;
    }
    Msg_Info(playerid, "Skill kamiondzije: %d/%d, %d tura (sledeci nivo na %d), +%d%% na platu.", level, TRUCK_SKILL_MAX, g_TruckTours[playerid], g_TruckSkillTours[level], (level - 1) * TRUCK_SKILL_BONUS);
}

static stock bool:Truck_IsActive(playerid)
{
    return g_TruckTour[playerid][ttStage] != TRUCK_STAGE_NONE;
}

// Ends the tour without pay; the trailer goes back to the depot.
stock Truck_End(playerid)
{
    if (!Truck_IsActive(playerid))
    {
        return;
    }
    if (g_TruckTour[playerid][ttTimer] != 0)
    {
        KillTimer(g_TruckTour[playerid][ttTimer]);
        g_TruckTour[playerid][ttTimer] = 0;
        TogglePlayerControllable(playerid, true);
    }
    Checkpoint_Clear(playerid, CP_OWNER_TRUCK);
    g_TruckTour[playerid][ttStage] = TRUCK_STAGE_NONE;
}

static stock Truck_Fail(playerid, const reason[])
{
    Truck_End(playerid);
    Msg_Error(playerid, "Tura je propala: %s", reason);
}

static stock Truck_ShowRoutes(playerid)
{
    new body[MAX_TRUCK_ROUTES * 80 + 32], line[80], count, level = Truck_Skill(playerid);
    strcopy(body, "Tura\tSkill\tPlata\n");
    for (new i = 0; i < MAX_TRUCK_ROUTES; i++)
    {
        if (!g_TruckRoutes[i][trUsed])
        {
            continue;
        }
        if (g_TruckRoutes[i][trSkill] > level)
        {
            format(line, sizeof(line), C_GREY "%s\t%d (zakljucano)\t$%d\n", g_TruckRoutes[i][trName], g_TruckRoutes[i][trSkill], Truck_PayFor(playerid, i));
        }
        else
        {
            format(line, sizeof(line), "%s\t%d\t$%d\n", g_TruckRoutes[i][trName], g_TruckRoutes[i][trSkill], Truck_PayFor(playerid, i));
        }
        strcat(body, line);
        g_TruckListed[playerid][count++] = i;
    }
    if (count == 0)
    {
        Msg_Error(playerid, "Trenutno nema tura.");
        return;
    }
    for (new i = count; i < MAX_TRUCK_ROUTES; i++)
    {
        g_TruckListed[playerid][i] = -1;
    }
    ShowPlayerDialog(playerid, DIALOG_TRUCK_ROUTES, DIALOG_STYLE_TABLIST_HEADERS, "Ture kamiondzije", body, "Kreni", "Zatvori");
}

// The tour truck the player drives, with one of the depot's trailers hooked on; told what is missing otherwise.
static stock bool:Truck_CheckRig(playerid, &truck, &trailer)
{
    truck = GetPlayerVehicleID(playerid);
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER || g_JobVehicle[truck] != JOB_TRUCKER)
    {
        Msg_Error(playerid, "Morate voziti sleper kamiondzije.");
        return false;
    }
    trailer = GetVehicleTrailer(truck);
    if (trailer == 0 || !g_TruckTrailer[trailer])
    {
        Msg_Error(playerid, "Zakacite prikolicu iz depoa (vozite sleper unazad do nje).");
        return false;
    }
    return true;
}

static stock Truck_Start(playerid, slot)
{
    new truck, trailer;
    if (!g_TruckRoutes[slot][trUsed] || Truck_IsActive(playerid) || !Job_IsOnDuty(playerid, JOB_TRUCKER) || !Truck_CheckRig(playerid, truck, trailer))
    {
        return;
    }
    if (g_TruckRoutes[slot][trSkill] > Truck_Skill(playerid))
    {
        Msg_Error(playerid, "Za ovu turu treba skill %d (vas je %d). Skill: /posaoinfo", g_TruckRoutes[slot][trSkill], Truck_Skill(playerid));
        return;
    }
    new Float:x, Float:y, Float:z, depot = -1;
    GetPlayerPos(playerid, x, y, z);
    for (new i = 0; i < MAX_POINTS; i++)
    {
        if (g_Points[i][ptUsed] && g_Points[i][ptType] == POINT_TRUCK && g_Points[i][ptInterior] == 0 && g_Points[i][ptWorld] == 0
            && VectorSize(g_Points[i][ptX] - x, g_Points[i][ptY] - y, g_Points[i][ptZ] - z) <= TRUCK_DEPOT_RADIUS)
        {
            depot = i;
            break;
        }
    }
    if (depot == -1)
    {
        Msg_Error(playerid, "Turu uzimate u depou kamiondzija (/gps).");
        return;
    }
    g_TruckTour[playerid][ttStage] = TRUCK_STAGE_TO_DESTINATION;
    g_TruckTour[playerid][ttRoute] = slot;
    g_TruckTour[playerid][ttTruck] = truck;
    g_TruckTour[playerid][ttTrailer] = trailer;
    g_TruckTour[playerid][ttDepotX] = g_Points[depot][ptX];
    g_TruckTour[playerid][ttDepotY] = g_Points[depot][ptY];
    g_TruckTour[playerid][ttDepotZ] = g_Points[depot][ptZ];
    g_TruckTour[playerid][ttStartedAt] = gettime();
    g_TruckTour[playerid][ttAwaySeconds] = 0;
    g_TruckTour[playerid][ttDetachedSeconds] = 0;
    Checkpoint_Set(playerid, CP_OWNER_TRUCK, g_TruckRoutes[slot][trX], g_TruckRoutes[slot][trY], g_TruckRoutes[slot][trZ], TRUCK_CHECKPOINT_SIZE);
    Msg_Success(playerid, "Tura: %s. Odvezite robu do crvene oznake na mapi; istovar traje %d s.", g_TruckRoutes[slot][trName], TRUCK_UNLOAD_MS / 1000);
}

forward Truck_Unloaded(playerid);
public Truck_Unloaded(playerid)
{
    g_TruckTour[playerid][ttTimer] = 0;
    TogglePlayerControllable(playerid, true);
    if (g_TruckTour[playerid][ttStage] != TRUCK_STAGE_UNLOADING)
    {
        return 1;
    }
    g_TruckTour[playerid][ttStage] = TRUCK_STAGE_RETURN;
    Checkpoint_Set(playerid, CP_OWNER_TRUCK, g_TruckTour[playerid][ttDepotX], g_TruckTour[playerid][ttDepotY], g_TruckTour[playerid][ttDepotZ], TRUCK_CHECKPOINT_SIZE);
    Msg_Success(playerid, "Roba je istovarena. Vratite se sa prikolicom u depo po novac.");
    return 1;
}

static stock Truck_Finish(playerid)
{
    new slot = g_TruckTour[playerid][ttRoute], trailer = g_TruckTour[playerid][ttTrailer];
    new Float:distance = VectorSize(g_TruckRoutes[slot][trX] - g_TruckTour[playerid][ttDepotX], g_TruckRoutes[slot][trY] - g_TruckTour[playerid][ttDepotY], 0.0);
    new elapsed = gettime() - g_TruckTour[playerid][ttStartedAt], shortest = floatround(distance * 2.0 / TRUCK_MAX_SPEED);
    Truck_End(playerid);
    SetVehicleToRespawn(trailer);
    g_TruckCooldownUntil[playerid] = gettime() + TRUCK_COOLDOWN_S;
    if (elapsed < shortest)
    {
        new details[96];
        format(details, sizeof(details), "tura kamiondzije za %d s (najmanje %d s)", elapsed, shortest);
        AC_Alert(playerid, AC_TYPE_TELEPORT, details);
        Msg_Error(playerid, "Tura nije priznata: zavrsena je brze nego sto kamion moze da stigne.");
        return;
    }
    new pay = Truck_PayFor(playerid, slot), level = Truck_Skill(playerid), reason[48];
    format(reason, sizeof(reason), "tura kamiondzije: %s", g_TruckRoutes[slot][trName]);
    Money_GiveCash(playerid, pay, reason);
    g_TruckTours[playerid]++;
    Truck_SaveTours(playerid);
    Account_Save(playerid);
    Msg_Success(playerid, "Tura je zavrsena: $%d. Ukupno tura: %d. Sledeca: /tura", pay, g_TruckTours[playerid]);
    if (Truck_Skill(playerid) > level)
    {
        Msg_Success(playerid, "Skill kamiondzije je sada %d: +%d%% na platu i nove ture.", Truck_Skill(playerid), (Truck_Skill(playerid) - 1) * TRUCK_SKILL_BONUS);
    }
}

// Both on entering the checkpoint and every second inside it, so hooking the trailer back on inside it also counts.
static stock Truck_TryArrive(playerid)
{
    new E_TRUCK_STAGE:stage = g_TruckTour[playerid][ttStage];
    if ((stage != TRUCK_STAGE_TO_DESTINATION && stage != TRUCK_STAGE_RETURN) || !IsPlayerInCheckpoint(playerid))
    {
        return;
    }
    new truck = GetPlayerVehicleID(playerid);
    if (truck != g_TruckTour[playerid][ttTruck] || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || GetVehicleTrailer(truck) != g_TruckTour[playerid][ttTrailer])
    {
        return;
    }
    if (stage == TRUCK_STAGE_RETURN)
    {
        Truck_Finish(playerid);
        return;
    }
    g_TruckTour[playerid][ttStage] = TRUCK_STAGE_UNLOADING;
    Checkpoint_Clear(playerid, CP_OWNER_TRUCK);
    TogglePlayerControllable(playerid, false);
    GameTextForPlayer(playerid, "~b~Istovar robe...", TRUCK_UNLOAD_MS, 3);
    g_TruckTour[playerid][ttTimer] = SetTimerEx("Truck_Unloaded", TRUCK_UNLOAD_MS, false, "d", playerid);
}

stock Truck_OnArrive(playerid)
{
    if (!Truck_IsActive(playerid))
    {
        return;
    }
    new truck = GetPlayerVehicleID(playerid);
    if (truck != g_TruckTour[playerid][ttTruck] || GetVehicleTrailer(truck) != g_TruckTour[playerid][ttTrailer])
    {
        Msg_Error(playerid, "Dovezite ovde svoj sleper sa zakacenom prikolicom.");
        return;
    }
    Truck_TryArrive(playerid);
}

forward Truck_Tick();
public Truck_Tick()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsPlayerConnected(playerid) || !Truck_IsActive(playerid) || g_TruckTour[playerid][ttStage] == TRUCK_STAGE_UNLOADING)
        {
            continue;
        }
        new truck = g_TruckTour[playerid][ttTruck];
        if (GetPlayerVehicleID(playerid) != truck || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        {
            if (++g_TruckTour[playerid][ttAwaySeconds] == 1)
            {
                Msg_Info(playerid, "Vratite se u sleper za %d s, inace tura propada.", TRUCK_AWAY_LIMIT_S);
            }
            else if (g_TruckTour[playerid][ttAwaySeconds] > TRUCK_AWAY_LIMIT_S)
            {
                Truck_Fail(playerid, "predugo ste bili van slepera.");
            }
            continue;
        }
        g_TruckTour[playerid][ttAwaySeconds] = 0;
        if (GetVehicleTrailer(truck) != g_TruckTour[playerid][ttTrailer])
        {
            if (++g_TruckTour[playerid][ttDetachedSeconds] == 1)
            {
                Msg_Info(playerid, "Prikolica je otkacena. Zakacite je za %d s, inace tura propada.", TRUCK_DETACHED_LIMIT_S);
            }
            else if (g_TruckTour[playerid][ttDetachedSeconds] > TRUCK_DETACHED_LIMIT_S)
            {
                Truck_Fail(playerid, "prikolica je predugo bila otkacena.");
            }
            continue;
        }
        g_TruckTour[playerid][ttDetachedSeconds] = 0;
        Truck_TryArrive(playerid);
    }
    return 1;
}

stock Truck_OnVehicleDeath(vehicleid)
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (Truck_IsActive(playerid) && (g_TruckTour[playerid][ttTruck] == vehicleid || g_TruckTour[playerid][ttTrailer] == vehicleid))
        {
            Truck_Fail(playerid, "sleper ili prikolica je unisten.");
        }
    }
}

static stock Truck_ShowAdminRoutes(playerid)
{
    new body[MAX_TRUCK_ROUTES * 80 + 48], line[80];
    strcopy(body, "ID\tTura\tSkill\tPlata\n");
    for (new i = 0; i < MAX_TRUCK_ROUTES; i++)
    {
        if (g_TruckRoutes[i][trUsed])
        {
            format(line, sizeof(line), "%d\t%s\t%d\t$%d\n", g_TruckRoutes[i][trDbId], g_TruckRoutes[i][trName], g_TruckRoutes[i][trSkill], g_TruckRoutes[i][trPay]);
            strcat(body, line);
        }
    }
    ShowPlayerDialog(playerid, DIALOG_TRUCK_ADMIN, DIALOG_STYLE_TABLIST_HEADERS, "Ture kamiondzije (izmena)", body, "Izmeni", "Zatvori");
}

stock bool:Truck_OnDialogResponse(playerid, dialogid, response, listitem, const inputtext[])
{
    switch (dialogid)
    {
        case DIALOG_TRUCK_ROUTES:
        {
            if (response && listitem >= 0 && listitem < MAX_TRUCK_ROUTES && g_TruckListed[playerid][listitem] != -1)
            {
                Truck_Start(playerid, g_TruckListed[playerid][listitem]);
            }
        }
        case DIALOG_TRUCK_ADMIN:
        {
            if (!response || !Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
            {
                return true;
            }
            new subject[8];
            strmid(subject, inputtext, 0, strfind(inputtext, "\t") == -1 ? strlen(inputtext) : strfind(inputtext, "\t"));
            Truck_ShowEditMenu(playerid, strval(subject));
        }
        default:
        {
            return false;
        }
    }
    return true;
}

static const g_TruckEditMenu[][E_MENU_ITEM] =
{
    { ADMIN_LEVEL_HEAD, "Ime", "izmenituru %s ime", "Novo ime (3-32 znaka):" },
    { ADMIN_LEVEL_HEAD, "Plata", "izmenituru %s plata", "Plata za skill 1 (svaki nivo dodaje 10%):" },
    { ADMIN_LEVEL_HEAD, "Potreban skill", "izmenituru %s skill", "Skill 1-5:" },
    { ADMIN_LEVEL_HEAD, "Cilj ovde (gde stojite)", "izmenituru %s ovde", "" },
    { ADMIN_LEVEL_HEAD, "Idi do cilja", "izmenituru %s idi", "" },
    { ADMIN_LEVEL_HEAD, "Obrisi turu", "izmenituru %s obrisi", "" }
};

static stock Truck_ShowEditMenu(playerid, dbid)
{
    new slot = Truck_FindRouteByDbId(dbid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Tura sa tim ID-jem ne postoji. Spisak: /ture");
        return;
    }
    new title[64], subject[8];
    format(title, sizeof(title), "Tura %d - %s", dbid, g_TruckRoutes[slot][trName]);
    valstr(subject, dbid);
    Menu_Show(playerid, title, g_TruckEditMenu, sizeof(g_TruckEditMenu), subject);
}

static stock bool:Truck_IsValidName(const name[])
{
    new length = strlen(name);
    if (length < 3 || length > TRUCK_ROUTE_NAME)
    {
        return false;
    }
    for (new i = 0; i < length; i++)
    {
        if (name[i] == '{' || name[i] == '}' || name[i] == '%' || name[i] == '~' || name[i] == '\t')
        {
            return false;
        }
    }
    return true;
}

// A destination the admin stands at: outside, so a truck can reach it.
static stock bool:Truck_TakeAdminSpot(playerid, &Float:x, &Float:y, &Float:z)
{
    if (GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0)
    {
        Msg_Error(playerid, "Cilj ture mora biti napolju.");
        return false;
    }
    GetPlayerPos(playerid, x, y, z);
    return true;
}

cmd:tura(playerid, params[])
{
    if (Job_Of(playerid) != JOB_TRUCKER)
    {
        Msg_Error(playerid, "Niste kamiondzija. Poslovi su u opstini (/posao).");
        return 1;
    }
    if (!Job_IsOnDuty(playerid, JOB_TRUCKER))
    {
        Msg_Error(playerid, "Prvo uzmite opremu u depou (/oprema).");
        return 1;
    }
    if (Truck_IsActive(playerid))
    {
        Msg_Error(playerid, "Vec imate turu. Odustajanje: /otkazituru");
        return 1;
    }
    if (gettime() < g_TruckCooldownUntil[playerid])
    {
        Msg_Error(playerid, "Sledecu turu mozete uzeti za %d s.", g_TruckCooldownUntil[playerid] - gettime());
        return 1;
    }
    new truck, trailer;
    if (Truck_CheckRig(playerid, truck, trailer))
    {
        Truck_ShowRoutes(playerid);
    }
    return 1;
}

cmd:otkazituru(playerid, params[])
{
    if (!Truck_IsActive(playerid))
    {
        Msg_Error(playerid, "Nemate turu.");
        return 1;
    }
    Truck_End(playerid);
    Msg_Info(playerid, "Odustali ste od ture; nema plate.");
    return 1;
}

cmd:ture(playerid, params[])
{
    if (Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        Truck_ShowAdminRoutes(playerid);
    }
    return 1;
}

cmd:napravituru(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new pay, skill, name[TRUCK_ROUTE_NAME + 1];
    if (sscanf(params, "dds[33]", pay, skill, name))
    {
        Msg_Usage(playerid, "/napravituru [plata] [skill 1-5] [ime] (stanite na cilj ture)");
        return 1;
    }
    if (pay < 1 || skill < 1 || skill > TRUCK_SKILL_MAX || !Truck_IsValidName(name))
    {
        Msg_Error(playerid, "Plata je veca od 0, skill 1-%d, a ime 3-%d znakova bez { } %% i ~.", TRUCK_SKILL_MAX, TRUCK_ROUTE_NAME);
        return 1;
    }
    new slot = -1;
    for (new i = 0; i < MAX_TRUCK_ROUTES; i++)
    {
        if (!g_TruckRoutes[i][trUsed])
        {
            slot = i;
            break;
        }
    }
    if (slot == -1)
    {
        Msg_Error(playerid, "Dostignut je najveci broj tura (%d).", MAX_TRUCK_ROUTES);
        return 1;
    }
    new Float:x, Float:y, Float:z;
    if (!Truck_TakeAdminSpot(playerid, x, y, z))
    {
        return 1;
    }
    new dbid = Utils_FreeDbId("Truck_FindRouteByDbId");
    g_TruckRoutes[slot][trUsed] = true;
    g_TruckRoutes[slot][trDbId] = dbid;
    strcopy(g_TruckRoutes[slot][trName], name, TRUCK_ROUTE_NAME + 1);
    g_TruckRoutes[slot][trX] = x;
    g_TruckRoutes[slot][trY] = y;
    g_TruckRoutes[slot][trZ] = z;
    g_TruckRoutes[slot][trPay] = pay;
    g_TruckRoutes[slot][trSkill] = skill;
    Truck_InsertRoute(slot);
    new details[80];
    format(details, sizeof(details), "tura %d: %s, $%d, skill %d", dbid, name, pay, skill);
    Staff_Log(playerid, "truck_route", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Napravljena je %s. Izmene: /ture", details);
    return 1;
}

cmd:izmenituru(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new dbid, option[12], value[TRUCK_ROUTE_NAME + 1];
    if (sscanf(params, "dS()[12]S()[33]", dbid, option, value))
    {
        Msg_Usage(playerid, "/izmenituru [id] (otvara meni; spisak: /ture)");
        return 1;
    }
    new slot = Truck_FindRouteByDbId(dbid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Tura sa tim ID-jem ne postoji. Spisak: /ture");
        return 1;
    }
    if (isnull(option))
    {
        Truck_ShowEditMenu(playerid, dbid);
        return 1;
    }
    new details[80], number = strval(value);
    if (!strcmp(option, "ime", true))
    {
        if (!Truck_IsValidName(value))
        {
            Msg_Error(playerid, "Ime ima 3-%d znakova, bez { } %% i ~.", TRUCK_ROUTE_NAME);
            return 1;
        }
        strcopy(g_TruckRoutes[slot][trName], value, TRUCK_ROUTE_NAME + 1);
        format(details, sizeof(details), "tura %d: ime %s", dbid, value);
    }
    else if (!strcmp(option, "plata", true))
    {
        if (number < 1)
        {
            Msg_Error(playerid, "Plata mora biti veca od 0.");
            return 1;
        }
        g_TruckRoutes[slot][trPay] = number;
        format(details, sizeof(details), "tura %d: plata $%d", dbid, number);
    }
    else if (!strcmp(option, "skill", true))
    {
        if (number < 1 || number > TRUCK_SKILL_MAX)
        {
            Msg_Error(playerid, "Skill je od 1 do %d.", TRUCK_SKILL_MAX);
            return 1;
        }
        g_TruckRoutes[slot][trSkill] = number;
        format(details, sizeof(details), "tura %d: skill %d", dbid, number);
    }
    else if (!strcmp(option, "ovde", true))
    {
        if (!Truck_TakeAdminSpot(playerid, g_TruckRoutes[slot][trX], g_TruckRoutes[slot][trY], g_TruckRoutes[slot][trZ]))
        {
            return 1;
        }
        format(details, sizeof(details), "tura %d: cilj pomeren", dbid);
    }
    else if (!strcmp(option, "idi", true))
    {
        Staff_TeleportTo(playerid, g_TruckRoutes[slot][trX], g_TruckRoutes[slot][trY], g_TruckRoutes[slot][trZ], 0, 0);
        return 1;
    }
    else if (!strcmp(option, "obrisi", true))
    {
        for (new i = 0; i < MAX_PLAYERS; i++)
        {
            if (IsPlayerConnected(i) && Truck_IsActive(i) && g_TruckTour[i][ttRoute] == slot)
            {
                Truck_Fail(i, "admin je obrisao ovu turu.");
            }
        }
        new query[64];
        mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `truck_routes` WHERE `id` = %d", dbid);
        mysql_tquery(g_SQL, query);
        g_TruckRoutes[slot][trUsed] = false;
        format(details, sizeof(details), "tura %d obrisana (%s)", dbid, g_TruckRoutes[slot][trName]);
        Staff_Log(playerid, "truck_route", INVALID_PLAYER_ID, details);
        Msg_Admin(playerid, "Obrisana je %s.", details);
        return 1;
    }
    else
    {
        Msg_Error(playerid, "Nepoznata opcija. Sve opcije otvara /izmenituru %d", dbid);
        return 1;
    }
    Truck_SaveRoute(slot);
    Staff_Log(playerid, "truck_route", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Izmenjena je %s.", details);
    return 1;
}

cmd:setskill(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new targetid, level;
    if (sscanf(params, "ud", targetid, level) || level < 1 || level > TRUCK_SKILL_MAX)
    {
        Msg_Usage(playerid, "/setskill [id ili ime] [1-%d] (skill kamiondzije)", TRUCK_SKILL_MAX);
        return 1;
    }
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid))
    {
        Msg_Error(playerid, "Igrac nije na serveru.");
        return 1;
    }
    g_TruckTours[targetid] = g_TruckSkillTours[level - 1];
    Truck_SaveTours(targetid);
    new details[64];
    format(details, sizeof(details), "skill kamiondzije %d (%d tura)", level, g_TruckTours[targetid]);
    Staff_Log(playerid, "setskill", targetid, details);
    Msg_Admin(playerid, "%s: %s.", Account_Name(targetid), details);
    if (targetid != playerid)
    {
        Msg_Info(targetid, "Admin %s vam je postavio skill kamiondzije na %d.", Account_Name(playerid), level);
    }
    return 1;
}
