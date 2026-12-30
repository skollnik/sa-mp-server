// The police and the special unit on duty: wanted levels, the tazer, cuffs, dragging, arrests with the prison cells,
// tickets, frisking, the megaphone, the MDC, backup calls and roadblocks. Command names are the ones most reference mods use.
#define POL_MAX_WANTED          (6)
#define POL_CRIME_LENGTH        (64)
#define POL_NEAR                (5.0)
#define POL_HAND_RANGE          (3.0)
#define POL_TAZER_WEAPON        (WEAPON_SILENCED)
#define POL_TAZER_AMMO          (100)
#define POL_TAZER_RANGE         (20.0)
#define POL_WEAPON_SLOTS        (13)
#define POL_TAZE_MS             (20000)
#define POL_TAZE_DAMAGE         (5.0)
#define POL_CUFF_SLOT           (5)
#define POL_CUFF_MODEL          (19418)
#define POL_TICK_MS             (500)
// Behind the officer they drag, and how far apart the two may get before the drag lets go.
#define POL_DRAG_GAP            (1.0)
#define POL_DRAG_LOSE           (30.0)
#define POL_ARREST_MAX_MINUTES  (30)
#define POL_ARREST_MIN_FINE     (50)
#define POL_ARREST_MAX_FINE     (2000)
#define POL_ARREST_MAX_BAIL     (5000)
#define POL_TICKET_MAX          (300)
#define POL_TICKET_REASON       (48)
#define POL_TICKET_S            (60)
#define POL_CLEAR_RANK          (4)
#define POL_BARRIER_RANK        (3)
#define POL_BARRIER_KINDS       (4)
#define POL_SPIKE_RADIUS        (3.0)
#define POL_MEGAFON_RADIUS      (60.0)
#define POL_MEGAFON_LENGTH      (90)
#define POL_BACKUP_ICON_BASE    (50)
#define POL_BACKUP_ICONS        (40)
#define POL_BACKUP_COLOR        (0xFF3030FF)
#define POL_COLOR               (0x8D8DFFFF)
#define POL_RECORDS_SHOWN       (8)
// A star of the wanted level goes every five minutes spent outside, as in the reference mods.
#define POL_WANTED_DECAY_S      (300)
// The prison map stands in every world of its interior; its cells get a world of their own.
#define POL_PRISON_WORLD        (901)
#define POL_PRISON_ESCAPE       (25.0)
#define POL_RELEASE_X           (1553.0)
#define POL_RELEASE_Y           (-1675.6)
#define POL_RELEASE_Z           (16.2)
#define POL_RELEASE_A           (90.0)

// The ground floor cells of the prison map, on both sides of its hall.
static const Float:g_PolCells[][4] =
{
    { 1827.7, -1732.6, 5202.6, 180.0 }, { 1830.9, -1732.6, 5202.6, 180.0 }, { 1834.1, -1732.6, 5202.6, 180.0 },
    { 1837.3, -1732.6, 5202.6, 180.0 }, { 1840.5, -1732.6, 5202.6, 180.0 }, { 1843.7, -1732.6, 5202.6, 180.0 },
    { 1827.7, -1710.9, 5202.6, 0.0 }, { 1830.9, -1710.9, 5202.6, 0.0 }, { 1834.1, -1710.9, 5202.6, 0.0 },
    { 1837.3, -1710.9, 5202.6, 0.0 }, { 1840.5, -1710.9, 5202.6, 0.0 }, { 1843.7, -1710.9, 5202.6, 0.0 }
};

// Where an arrest is made: the police station's garage and front door; the special unit brings its arrests there too.
static const Float:g_PolArrestPoints[][4] =
{
    { 1568.65, -1689.97, 6.22, 8.0 },
    { 1555.07, -1675.61, 16.20, 6.0 }
};

static const g_PolBarrierModel[POL_BARRIER_KINDS] = { 2899, 2892, 981, 1228 };
static const Float:g_PolBarrierDrop[POL_BARRIER_KINDS] = { 0.9, 1.0, 0.5, 0.5 };
static const g_PolBarrierName[POL_BARRIER_KINDS][] = { "Ekseri (mali)", "Ekseri (veliki)", "Velika blokada", "Obicna prepreka" };

new g_PolWanted[MAX_PLAYERS];
new g_PolCrime[MAX_PLAYERS][POL_CRIME_LENGTH];
new g_PolPrison[MAX_PLAYERS];
new g_PolBail[MAX_PLAYERS];
static g_PolCell[MAX_PLAYERS];
static bool:g_PolCuffed[MAX_PLAYERS];
static g_PolTazedUntil[MAX_PLAYERS];
static bool:g_PolTazer[MAX_PLAYERS];
// The pistol the tazer took the place of, given back when it is put away.
static WEAPON:g_PolTazerPrev[MAX_PLAYERS];
static g_PolTazerPrevAmmo[MAX_PLAYERS];
static g_PolDragging[MAX_PLAYERS];
static g_PolDraggedBy[MAX_PLAYERS];
static bool:g_PolEquipped[MAX_PLAYERS];
static bool:g_PolBackup[MAX_PLAYERS];
static g_PolTicketFrom[MAX_PLAYERS];
static g_PolTicketAmount[MAX_PLAYERS];
static g_PolTicketReason[MAX_PLAYERS][POL_TICKET_REASON];
static g_PolTicketUntil[MAX_PLAYERS];
static STREAMER_TAG_OBJECT:g_PolBarrier[MAX_PLAYERS][POL_BARRIER_KINDS];
static STREAMER_TAG_AREA:g_PolSpikeArea[MAX_PLAYERS][POL_BARRIER_KINDS];
static g_PolMdcText[MAX_PLAYERS][1024];
// The vehicle and seat a cuffed player was put in, and whether the officer is taking them out.
static g_PolSeatVehicle[MAX_PLAYERS];
static g_PolSeat[MAX_PLAYERS];
static bool:g_PolLetOut[MAX_PLAYERS];
static g_PolWantedSeconds[MAX_PLAYERS];
static PlayerText:g_PolPrisonText[MAX_PLAYERS] = { INVALID_PLAYER_TEXT_DRAW, ... };
static g_PolTimer;
static bool:g_PolSecondTick;

stock Police_Init()
{
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `wanted` TINYINT UNSIGNED NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `wanted_crime` VARCHAR(64) NOT NULL DEFAULT ''");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `prison_seconds` INT NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `prison_bail` INT NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `police_records` (" \
        "`id` INT UNSIGNED NOT NULL AUTO_INCREMENT PRIMARY KEY, `account_id` INT UNSIGNED NOT NULL," \
        "`officer` VARCHAR(24) NOT NULL, `kind` VARCHAR(16) NOT NULL, `text` VARCHAR(96) NOT NULL," \
        "`created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP, INDEX (`account_id`)" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    for (new i = 0; i < sizeof(g_PolArrestPoints); i++)
    {
        CreateDynamic3DTextLabel("Mesto za hapsenje\n" C_GREY "/arrest", POL_COLOR, g_PolArrestPoints[i][0], g_PolArrestPoints[i][1], g_PolArrestPoints[i][2] + 0.5,
            15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0);
    }
    g_PolTimer = SetTimer("Police_Tick", POL_TICK_MS, true);
}

stock Police_Exit()
{
    KillTimer(g_PolTimer);
}

stock Police_OnPlayerConnect(playerid)
{
    g_PolWanted[playerid] = 0;
    g_PolCrime[playerid][0] = '\0';
    g_PolPrison[playerid] = 0;
    g_PolBail[playerid] = 0;
    g_PolCell[playerid] = 0;
    g_PolCuffed[playerid] = false;
    g_PolTazedUntil[playerid] = 0;
    g_PolTazer[playerid] = false;
    g_PolTazerPrev[playerid] = WEAPON_FIST;
    g_PolTazerPrevAmmo[playerid] = 0;
    g_PolDragging[playerid] = INVALID_PLAYER_ID;
    g_PolDraggedBy[playerid] = INVALID_PLAYER_ID;
    g_PolEquipped[playerid] = false;
    g_PolBackup[playerid] = false;
    g_PolTicketFrom[playerid] = INVALID_PLAYER_ID;
    g_PolSeatVehicle[playerid] = 0;
    g_PolLetOut[playerid] = false;
    g_PolWantedSeconds[playerid] = 0;
    g_PolPrisonText[playerid] = INVALID_PLAYER_TEXT_DRAW;
    for (new kind = 0; kind < POL_BARRIER_KINDS; kind++)
    {
        g_PolBarrier[playerid][kind] = INVALID_STREAMER_ID;
        g_PolSpikeArea[playerid][kind] = INVALID_STREAMER_ID;
    }
}

stock Police_OnLoadAccount(playerid)
{
    cache_get_value_name_int(0, "wanted", g_PolWanted[playerid]);
    cache_get_value_name(0, "wanted_crime", g_PolCrime[playerid], POL_CRIME_LENGTH);
    cache_get_value_name_int(0, "prison_seconds", g_PolPrison[playerid]);
    cache_get_value_name_int(0, "prison_bail", g_PolBail[playerid]);
    g_PolWanted[playerid] = clamp(g_PolWanted[playerid], 0, POL_MAX_WANTED);
    g_PolCell[playerid] = random(sizeof(g_PolCells));
    SetPlayerWantedLevel(playerid, g_PolWanted[playerid]);
}

stock bool:Police_IsCuffed(playerid)
{
    return g_PolCuffed[playerid];
}

stock bool:Police_InPrison(playerid)
{
    return g_PolPrison[playerid] > 0;
}

stock Police_Wanted(playerid)
{
    return g_PolWanted[playerid];
}

// Members of the police or the special unit, on duty or not: they cannot be cuffed or reported.
static stock bool:Police_IsLawMember(playerid)
{
    new slot = Fac_Of(playerid);
    return slot != -1 && (g_Factions[slot][fcType] == FAC_TYPE_POLICE || g_Factions[slot][fcType] == FAC_TYPE_SAJ);
}

stock bool:Police_IsOfficer(playerid)
{
    return Police_IsLawMember(playerid) && Fac_IsOnDuty(playerid);
}

static stock bool:Police_RequireOfficer(playerid)
{
    if (!Police_IsOfficer(playerid))
    {
        Msg_Error(playerid, "Ovo koriste policija i SAJ na duznosti.");
        return false;
    }
    return true;
}

static stock bool:Police_RequireRank(playerid, rank)
{
    if (g_PlayerFacRank[playerid] < rank)
    {
        Msg_Error(playerid, "Za ovo je potreban rank %d ili visi.", rank);
        return false;
    }
    return true;
}

// The target by ID or name, logged in and not the officer; prints why not.
static stock bool:Police_CheckTarget(playerid, targetid)
{
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid))
    {
        Msg_Error(playerid, "Taj igrac nije pronadjen.");
        return false;
    }
    if (targetid == playerid)
    {
        Msg_Error(playerid, "Ne mozete to uraditi sebi.");
        return false;
    }
    return true;
}

static stock Police_SendToOfficers(color, const message[])
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && Police_IsOfficer(i))
        {
            Chat_Send(i, color, message, true);
        }
    }
}

static stock Police_AddRecord(account_id, officerid, const kind[], const text[])
{
    new query[320];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `police_records` (`account_id`, `officer`, `kind`, `text`) VALUES (%d, '%e', '%e', '%e')",
        account_id, Account_Name(officerid), kind, text);
    mysql_tquery(g_SQL, query);
}

static stock Police_SaveWanted(playerid)
{
    new query[200];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `wanted` = %d, `wanted_crime` = '%e' WHERE `id` = %d",
        g_PolWanted[playerid], g_PolCrime[playerid], g_Player[playerid][pDbId]);
    mysql_tquery(g_SQL, query);
}

static stock Police_SavePrison(playerid)
{
    new query[128];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `prison_seconds` = %d, `prison_bail` = %d WHERE `id` = %d",
        g_PolPrison[playerid], g_PolBail[playerid], g_Player[playerid][pDbId]);
    mysql_tquery(g_SQL, query);
}

static stock Police_SetWanted(playerid, level, const crime[])
{
    g_PolWanted[playerid] = clamp(level, 0, POL_MAX_WANTED);
    strcopy(g_PolCrime[playerid], crime, POL_CRIME_LENGTH);
    SetPlayerWantedLevel(playerid, g_PolWanted[playerid]);
    Police_SaveWanted(playerid);
}

static stock Police_Unfreeze(playerid)
{
    if (!g_Staff[playerid][sFrozen])
    {
        TogglePlayerControllable(playerid, true);
    }
}

static stock Police_StopDrag(officerid)
{
    new targetid = g_PolDragging[officerid];
    if (targetid != INVALID_PLAYER_ID)
    {
        g_PolDraggedBy[targetid] = INVALID_PLAYER_ID;
        g_PolDragging[officerid] = INVALID_PLAYER_ID;
    }
}

// Lets go of the player from either side: the one dragging, or the one dragged.
static stock Police_ReleaseDrag(playerid)
{
    Police_StopDrag(playerid);
    if (g_PolDraggedBy[playerid] != INVALID_PLAYER_ID)
    {
        Police_StopDrag(g_PolDraggedBy[playerid]);
    }
}

static stock Police_SetCuffed(playerid, bool:cuffed)
{
    g_PolCuffed[playerid] = cuffed;
    if (cuffed)
    {
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CUFFED);
        SetPlayerAttachedObject(playerid, POL_CUFF_SLOT, POL_CUFF_MODEL, 6, -0.011, 0.028, -0.022, -15.6, -33.7, -81.7, 0.892, 1.0, 1.168);
        return;
    }
    Police_ReleaseDrag(playerid);
    g_PolSeatVehicle[playerid] = 0;
    g_PolLetOut[playerid] = false;
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    RemovePlayerAttachedObject(playerid, POL_CUFF_SLOT);
}

static stock Police_ShowPrisonTime(playerid)
{
    if (g_PolPrisonText[playerid] == INVALID_PLAYER_TEXT_DRAW)
    {
        g_PolPrisonText[playerid] = CreatePlayerTextDraw(playerid, 632.0, 303.0, "_");
        PlayerTextDrawFont(playerid, g_PolPrisonText[playerid], TEXT_DRAW_FONT_1);
        PlayerTextDrawLetterSize(playerid, g_PolPrisonText[playerid], 0.3, 1.2);
        PlayerTextDrawAlignment(playerid, g_PolPrisonText[playerid], TEXT_DRAW_ALIGN_RIGHT);
        PlayerTextDrawSetOutline(playerid, g_PolPrisonText[playerid], 1);
        PlayerTextDrawShow(playerid, g_PolPrisonText[playerid]);
    }
    new text[48];
    format(text, sizeof(text), "~r~ZATVOR~n~~w~%02d:%02d", g_PolPrison[playerid] / 60, g_PolPrison[playerid] % 60);
    PlayerTextDrawSetString(playerid, g_PolPrisonText[playerid], text);
}

static stock Police_HidePrisonTime(playerid)
{
    if (g_PolPrisonText[playerid] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, g_PolPrisonText[playerid]);
        g_PolPrisonText[playerid] = INVALID_PLAYER_TEXT_DRAW;
    }
}

static stock Police_EndTaze(playerid)
{
    g_PolTazedUntil[playerid] = 0;
    Police_Unfreeze(playerid);
    ClearAnimations(playerid, SYNC_ALL);
    if (g_PolCuffed[playerid])
    {
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CUFFED);
    }
}

static stock Police_PutInCell(playerid)
{
    new cell = g_PolCell[playerid];
    AC_ResetPlayerWeapons(playerid);
    Utils_MoveInto(playerid, g_PolCells[cell][0], g_PolCells[cell][1], g_PolCells[cell][2], g_PolCells[cell][3], MAP_INTERIOR_ID, POL_PRISON_WORLD,
        !g_Staff[playerid][sFrozen]);
}

static stock Police_Release(playerid)
{
    g_PolPrison[playerid] = 0;
    g_PolBail[playerid] = 0;
    Police_SavePrison(playerid);
    Police_HidePrisonTime(playerid);
    Utils_MoveInto(playerid, POL_RELEASE_X, POL_RELEASE_Y, POL_RELEASE_Z, POL_RELEASE_A, 0, 0, !g_Staff[playerid][sFrozen]);
    Msg_Success(playerid, "Pusteni ste iz zatvora.");
}

stock Police_OnPlayerSpawn(playerid)
{
    if (g_PolCuffed[playerid])
    {
        Police_SetCuffed(playerid, false);
    }
    if (g_PolPrison[playerid] > 0 && g_Player[playerid][pJailSeconds] == 0)
    {
        Police_PutInCell(playerid);
        Police_ShowPrisonTime(playerid);
        Msg_Info(playerid, "U zatvoru ste jos %d min.%s", (g_PolPrison[playerid] + 59) / 60, g_PolBail[playerid] > 0 ? (" Kaucija: /platikauciju") : (""));
    }
}

static stock Police_RemoveBarrier(playerid, kind)
{
    if (g_PolBarrier[playerid][kind] != INVALID_STREAMER_ID)
    {
        DestroyDynamicObject(g_PolBarrier[playerid][kind]);
        g_PolBarrier[playerid][kind] = INVALID_STREAMER_ID;
    }
    if (g_PolSpikeArea[playerid][kind] != INVALID_STREAMER_ID)
    {
        DestroyDynamicArea(g_PolSpikeArea[playerid][kind]);
        g_PolSpikeArea[playerid][kind] = INVALID_STREAMER_ID;
    }
}

static stock Police_RemoveBarriers(playerid)
{
    for (new kind = 0; kind < POL_BARRIER_KINDS; kind++)
    {
        Police_RemoveBarrier(playerid, kind);
    }
}

static stock Police_ClearBackup(playerid)
{
    if (!g_PolBackup[playerid])
    {
        return;
    }
    g_PolBackup[playerid] = false;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i))
        {
            RemovePlayerMapIcon(i, POL_BACKUP_ICON_BASE + playerid % POL_BACKUP_ICONS);
        }
    }
}

// The equipment stays in the locker: weapons and armour go back when the duty ends.
stock Police_OnDutyEnd(playerid)
{
    Police_HolsterTazer(playerid);
    Police_ClearBackup(playerid);
    Police_StopDrag(playerid);
    if (g_PolEquipped[playerid])
    {
        g_PolEquipped[playerid] = false;
        AC_ResetPlayerWeapons(playerid);
        AC_SetPlayerArmour(playerid, 0.0);
    }
}

stock Police_OnPlayerDisconnect(playerid)
{
    if (g_PolPrison[playerid] > 0)
    {
        Police_SavePrison(playerid);
    }
    Police_ReleaseDrag(playerid);
    Police_ClearBackup(playerid);
    Police_RemoveBarriers(playerid);
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (g_PolTicketFrom[i] == playerid)
        {
            g_PolTicketFrom[i] = INVALID_PLAYER_ID;
        }
    }
}

stock Police_OnPlayerDeath(playerid)
{
    g_PolTazedUntil[playerid] = 0;
    g_PolTazer[playerid] = false;
    g_PolCuffed[playerid] = false;
    RemovePlayerAttachedObject(playerid, POL_CUFF_SLOT);
    Police_ReleaseDrag(playerid);
}

// A cuffed player rides only as a passenger, and does not get out alone.
stock Police_OnPlayerStateChange(playerid, PLAYER_STATE:newstate)
{
    if (newstate == PLAYER_STATE_ONFOOT && g_PolSeatVehicle[playerid] != 0)
    {
        new vehicleid = g_PolSeatVehicle[playerid];
        if (g_PolCuffed[playerid] && !g_PolLetOut[playerid] && IsValidVehicle(vehicleid))
        {
            // With the hands cuffed behind the back the door does not open from inside; the officer takes them out with /drag.
            new Float:x, Float:y, Float:z;
            GetVehiclePos(vehicleid, x, y, z);
            AC_ExpectTeleport(playerid, x, y, z);
            PutPlayerInVehicle(playerid, vehicleid, g_PolSeat[playerid]);
            Msg_Info(playerid, "Sa lisicama ne mozete sami izaci iz vozila.");
            return;
        }
        g_PolSeatVehicle[playerid] = 0;
        g_PolLetOut[playerid] = false;
    }
    if (newstate == PLAYER_STATE_DRIVER && g_PolCuffed[playerid])
    {
        RemovePlayerFromVehicle(playerid);
        Msg_Error(playerid, "Sa lisicama ne mozete voziti.");
    }
    if (newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
    {
        Police_StopDrag(playerid);
        if (g_PolDraggedBy[playerid] != INVALID_PLAYER_ID)
        {
            Police_StopDrag(g_PolDraggedBy[playerid]);
        }
    }
}

static stock Police_Taze(officerid, targetid)
{
    new Float:health;
    GetPlayerHealth(targetid, health);
    if (health > POL_TAZE_DAMAGE + 1.0)
    {
        SetPlayerHealth(targetid, health - POL_TAZE_DAMAGE);
    }
    g_PolTazedUntil[targetid] = GetTickCount() + POL_TAZE_MS;
    TogglePlayerControllable(targetid, false);
    ApplyAnimation(targetid, "CRACK", "crckdeth2", 4.1, true, false, false, true, 0, SYNC_ALL);
    Msg_Info(targetid, "%s vas je osamutio tazerom na %d sekundi.", Account_Name(officerid), POL_TAZE_MS / 1000);
    Msg_Info(officerid, "Osamutili ste %s na %d sekundi. Sada mozete /cuff.", Account_Name(targetid), POL_TAZE_MS / 1000);
    new action[96];
    format(action, sizeof(action), "pogadja %s tazerom.", Account_Name(targetid));
    Chat_Action(officerid, action);
}

// Puts a weapon in the pistol slot, or empties it, and keeps every other weapon the player carries.
static stock Police_SetPistol(playerid, WEAPON:weapon, ammo)
{
    new WEAPON:weapons[POL_WEAPON_SLOTS], ammos[POL_WEAPON_SLOTS];
    for (new slot = 0; slot < POL_WEAPON_SLOTS; slot++)
    {
        GetPlayerWeaponData(playerid, WEAPON_SLOT:slot, weapons[slot], ammos[slot]);
    }
    AC_ResetPlayerWeapons(playerid);
    for (new slot = 0; slot < POL_WEAPON_SLOTS; slot++)
    {
        if (slot != _:WEAPON_SLOT_PISTOL && weapons[slot] != WEAPON_FIST && ammos[slot] > 0)
        {
            AC_GivePlayerWeapon(playerid, weapons[slot], ammos[slot]);
        }
    }
    if (weapon != WEAPON_FIST && ammo > 0)
    {
        AC_GivePlayerWeapon(playerid, weapon, ammo);
        SetPlayerArmedWeapon(playerid, weapon);
    }
}

// Puts the tazer away and gives back the pistol it replaced.
static stock Police_HolsterTazer(playerid)
{
    if (!g_PolTazer[playerid])
    {
        return;
    }
    g_PolTazer[playerid] = false;
    Police_SetPistol(playerid, g_PolTazerPrev[playerid], g_PolTazerPrevAmmo[playerid]);
}

// The tazer is a silenced pistol, as in the reference mods: its hit does no harm and stuns the player on foot.
stock Police_OnPlayerTakeDamage(playerid, issuerid, WEAPON:weaponid)
{
    if (issuerid == INVALID_PLAYER_ID || weaponid != POL_TAZER_WEAPON || !g_PolTazer[issuerid])
    {
        return;
    }
    new Float:health, Float:armour;
    GetPlayerHealth(playerid, health);
    GetPlayerArmour(playerid, armour);
    SetPlayerHealth(playerid, health);
    AC_SetPlayerArmour(playerid, armour);
    if (!Police_IsOfficer(issuerid) || Police_IsOfficer(playerid) || g_PolTazedUntil[playerid] != 0 || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT
        || !Chat_IsInRange(issuerid, playerid, POL_TAZER_RANGE))
    {
        return;
    }
    Police_Taze(issuerid, playerid);
}

stock Police_OnPlayerEnterArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
    {
        return;
    }
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        for (new kind = 0; kind < 2; kind++)
        {
            if (g_PolSpikeArea[i][kind] == areaid)
            {
                new vehicleid = GetPlayerVehicleID(playerid), VEHICLE_PANEL_STATUS:panels, VEHICLE_DOOR_STATUS:doors, VEHICLE_LIGHT_STATUS:lights, VEHICLE_TYRE_STATUS:tyres;
                GetVehicleDamageStatus(vehicleid, panels, doors, lights, tyres);
                UpdateVehicleDamageStatus(vehicleid, panels, doors, lights, VEHICLE_TYRE_STATUS:15);
                Msg_Info(playerid, "Presli ste preko eksera i gume su probusene.");
                return;
            }
        }
    }
}

// Every half second: the tazer wearing off, cuffs held on, the dragged player kept behind the officer;
// every second the prison clock and the backup markers.
forward Police_Tick();
public Police_Tick()
{
    g_PolSecondTick = !g_PolSecondTick;
    new tick = GetTickCount();
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!Account_IsLoggedIn(i))
        {
            continue;
        }
        if (g_PolTazedUntil[i] != 0 && tick - g_PolTazedUntil[i] >= 0)
        {
            Police_EndTaze(i);
        }
        if (g_PolCuffed[i] && GetPlayerState(i) == PLAYER_STATE_ONFOOT && GetPlayerSpecialAction(i) != SPECIAL_ACTION_CUFFED && g_PolTazedUntil[i] == 0)
        {
            SetPlayerSpecialAction(i, SPECIAL_ACTION_CUFFED);
        }
        Police_KeepDragged(i);
        if (g_PolSecondTick)
        {
            Police_PrisonSecond(i);
            Police_WantedSecond(i);
            Police_TicketSecond(i);
            Police_ShowBackup(i);
        }
    }
    return 1;
}

static stock Police_KeepDragged(officerid)
{
    new targetid = g_PolDragging[officerid];
    if (targetid == INVALID_PLAYER_ID)
    {
        return;
    }
    if (!Account_IsLoggedIn(targetid) || !g_PolCuffed[targetid] || GetPlayerState(officerid) != PLAYER_STATE_ONFOOT)
    {
        Police_StopDrag(officerid);
        return;
    }
    if (GetPlayerState(targetid) != PLAYER_STATE_ONFOOT)
    {
        // Still climbing out of the vehicle the officer is taking them from.
        if (!g_PolLetOut[targetid])
        {
            Police_StopDrag(officerid);
        }
        return;
    }
    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(officerid, x, y, z);
    GetPlayerFacingAngle(officerid, angle);
    x -= POL_DRAG_GAP * floatsin(-angle, degrees);
    y -= POL_DRAG_GAP * floatcos(-angle, degrees);
    new interior = GetPlayerInterior(officerid), world = GetPlayerVirtualWorld(officerid);
    // Through a door the officer goes first, and the dragged player is brought in after them.
    if (GetPlayerInterior(targetid) != interior || GetPlayerVirtualWorld(targetid) != world)
    {
        Utils_MoveInto(targetid, x, y, z, angle, interior, world, !g_Staff[targetid][sFrozen]);
        return;
    }
    new Float:distance = GetPlayerDistanceFromPoint(targetid, x, y, z);
    if (distance > POL_DRAG_LOSE)
    {
        Police_StopDrag(officerid);
        Msg_Info(officerid, "Pustili ste %s.", Account_Name(targetid));
        return;
    }
    if (distance > POL_DRAG_GAP)
    {
        AC_SetPlayerPos(targetid, x, y, z);
        SetPlayerFacingAngle(targetid, angle);
    }
}

// The time runs only while the prisoner is in the game; one who got out of the cell is put back.
static stock Police_PrisonSecond(playerid)
{
    if (g_PolPrison[playerid] <= 0 || g_Player[playerid][pJailSeconds] > 0)
    {
        return;
    }
    new PLAYER_STATE:player_state = GetPlayerState(playerid);
    if (player_state == PLAYER_STATE_NONE || player_state == PLAYER_STATE_SPECTATING || player_state == PLAYER_STATE_WASTED)
    {
        return;
    }
    if (--g_PolPrison[playerid] <= 0)
    {
        Police_Release(playerid);
        return;
    }
    new cell = g_PolCell[playerid];
    if (GetPlayerVirtualWorld(playerid) != POL_PRISON_WORLD || GetPlayerInterior(playerid) != MAP_INTERIOR_ID
        || GetPlayerDistanceFromPoint(playerid, g_PolCells[cell][0], g_PolCells[cell][1], g_PolCells[cell][2]) > POL_PRISON_ESCAPE)
    {
        Police_PutInCell(playerid);
    }
    Police_ShowPrisonTime(playerid);
    if (g_PolPrison[playerid] % 60 == 0)
    {
        Police_SavePrison(playerid);
    }
}

static stock Police_WantedSecond(playerid)
{
    if (g_PolWanted[playerid] == 0 || g_PolPrison[playerid] > 0 || GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0 || Payday_IsAfk(playerid))
    {
        return;
    }
    if (++g_PolWantedSeconds[playerid] < POL_WANTED_DECAY_S)
    {
        return;
    }
    g_PolWantedSeconds[playerid] = 0;
    if (g_PolWanted[playerid] > 1)
    {
        Police_SetWanted(playerid, g_PolWanted[playerid] - 1, g_PolCrime[playerid]);
        Msg_Info(playerid, "Potraga je opala na %d.", g_PolWanted[playerid]);
    }
    else
    {
        Police_SetWanted(playerid, 0, "");
        Msg_Info(playerid, "Vise niste trazeni.");
    }
}

// A ticket not paid in time lapses, and the officer is told so they can act on it.
static stock Police_TicketSecond(playerid)
{
    new officerid = g_PolTicketFrom[playerid];
    if (officerid == INVALID_PLAYER_ID || gettime() <= g_PolTicketUntil[playerid])
    {
        return;
    }
    g_PolTicketFrom[playerid] = INVALID_PLAYER_ID;
    Msg_Info(playerid, "Kazna od $%d je istekla neplacena; policajac je obavesten.", g_PolTicketAmount[playerid]);
    Msg_Info(officerid, "%s nije platio kaznu od $%d u roku (moze /su).", Account_Name(playerid), g_PolTicketAmount[playerid]);
}

static stock Police_ShowBackup(requester)
{
    if (!g_PolBackup[requester])
    {
        return;
    }
    if (!Police_IsOfficer(requester))
    {
        Police_ClearBackup(requester);
        return;
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(requester, x, y, z);
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (i != requester && Account_IsLoggedIn(i) && Police_IsOfficer(i))
        {
            SetPlayerMapIcon(i, POL_BACKUP_ICON_BASE + requester % POL_BACKUP_ICONS, x, y, z, 0, POL_BACKUP_COLOR, MAPICON_GLOBAL);
        }
    }
}

static stock bool:Police_InFactionVehicle(playerid)
{
    new vehicleid = GetPlayerVehicleID(playerid);
    if (!Fac_IsVehicle(vehicleid))
    {
        return false;
    }
    new E_FAC_TYPE:type = g_Factions[g_FacVehicle[vehicleid]][fcType];
    return type == FAC_TYPE_POLICE || type == FAC_TYPE_SAJ;
}

static stock bool:Police_AtArrestPoint(playerid)
{
    if (GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0)
    {
        return false;
    }
    for (new i = 0; i < sizeof(g_PolArrestPoints); i++)
    {
        if (IsPlayerInRangeOfPoint(playerid, g_PolArrestPoints[i][3], g_PolArrestPoints[i][0], g_PolArrestPoints[i][1], g_PolArrestPoints[i][2]))
        {
            return true;
        }
    }
    return false;
}

cmd:pdoprema(playerid, params[])
{
    new slot = Fac_Of(playerid);
    // The army takes the same equipment at its own locker, as in the reference mods.
    if (slot == -1 || !Fac_IsOnDuty(playerid) || !(Police_IsLawMember(playerid) || g_Factions[slot][fcType] == FAC_TYPE_ARMY))
    {
        Msg_Error(playerid, "Opremu uzimaju policija, SAJ i vojska na duznosti.");
        return 1;
    }
    if (!Fac_IsAtLocker(playerid))
    {
        Msg_Error(playerid, "Opremu uzimate kod ormarica svoje frakcije.");
        return 1;
    }
    // The special unit gets the heavier weapons two ranks earlier.
    g_PolTazer[playerid] = false;
    new tier = g_PlayerFacRank[playerid] + (g_Factions[slot][fcType] == FAC_TYPE_SAJ ? 2 : 0);
    AC_ResetPlayerWeapons(playerid);
    AC_GivePlayerWeapon(playerid, WEAPON_NITESTICK, 1);
    AC_GivePlayerWeapon(playerid, WEAPON_DEAGLE, 70);
    if (tier >= 2)
    {
        AC_GivePlayerWeapon(playerid, WEAPON_SHOTGUN, 50);
    }
    if (tier >= 3)
    {
        AC_GivePlayerWeapon(playerid, WEAPON_MP5, 200);
    }
    if (tier >= 4)
    {
        AC_GivePlayerWeapon(playerid, WEAPON_M4, 250);
    }
    if (tier >= 6)
    {
        AC_GivePlayerWeapon(playerid, WEAPON_SNIPER, 20);
    }
    AC_SetPlayerArmour(playerid, 100.0);
    g_PolEquipped[playerid] = true;
    Chat_Action(playerid, "uzima opremu iz ormarica.");
    Msg_Success(playerid, "Uzeli ste opremu i pancir. Vraca se u ormaric kad skinete duznost.");
    return 1;
}
alias:pdoprema("equip")

cmd:tazer(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
    {
        Msg_Error(playerid, "Tazer se koristi peske.");
        return 1;
    }
    if (g_PolTazer[playerid])
    {
        Police_HolsterTazer(playerid);
        Chat_Action(playerid, "vraca tazer u futrolu.");
        Msg_Info(playerid, "Tazer je vracen, a pistolj je ponovo u ruci.");
        return 1;
    }
    GetPlayerWeaponData(playerid, WEAPON_SLOT_PISTOL, g_PolTazerPrev[playerid], g_PolTazerPrevAmmo[playerid]);
    g_PolTazer[playerid] = true;
    Police_SetPistol(playerid, POL_TAZER_WEAPON, POL_TAZER_AMMO);
    Chat_Action(playerid, "vadi tazer iz futrole.");
    Msg_Info(playerid, "Tazer je u ruci (pistolj sa prigusivacem): pogodak ne ranjava, a obara igraca na %d s. Ponovo /tazer ga vraca.", POL_TAZE_MS / 1000);
    return 1;
}

cmd:cuff(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/cuff [id ili ime] (igrac mora prvo biti osamucen tazerom)");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid))
    {
        return 1;
    }
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || GetPlayerState(targetid) != PLAYER_STATE_ONFOOT)
    {
        Msg_Error(playerid, "Lisice se stavljaju peske, van vozila.");
        return 1;
    }
    if (!Chat_CheckBeside(playerid, targetid, POL_NEAR))
    {
        return 1;
    }
    if (Police_IsLawMember(targetid))
    {
        Msg_Error(playerid, "Ne mozete staviti lisice kolegi iz policije ili SAJ-a.");
        return 1;
    }
    if (g_PolCuffed[targetid])
    {
        Msg_Error(playerid, "Taj igrac vec ima lisice.");
        return 1;
    }
    if (g_PolTazedUntil[targetid] == 0)
    {
        Msg_Error(playerid, "Igrac mora prvo biti osamucen tazerom (/tazer).");
        return 1;
    }
    Police_EndTaze(targetid);
    Police_SetCuffed(targetid, true);
    new action[96];
    format(action, sizeof(action), "vadi lisice i stavlja ih %s.", Account_Name(targetid));
    Chat_Action(playerid, action);
    Msg_Info(targetid, "%s vam je stavio lisice.", Account_Name(playerid));
    return 1;
}

cmd:uncuff(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/uncuff [id ili ime]");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid) || !Chat_CheckBeside(playerid, targetid, POL_NEAR))
    {
        return 1;
    }
    if (!g_PolCuffed[targetid])
    {
        Msg_Error(playerid, "Taj igrac nema lisice.");
        return 1;
    }
    Police_SetCuffed(targetid, false);
    new action[96];
    format(action, sizeof(action), "skida lisice %s.", Account_Name(targetid));
    Chat_Action(playerid, action);
    Msg_Info(targetid, "%s vam je skinuo lisice.", Account_Name(playerid));
    return 1;
}

cmd:drag(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    if (g_PolDragging[playerid] != INVALID_PLAYER_ID)
    {
        new dragged = g_PolDragging[playerid];
        Police_StopDrag(playerid);
        Msg_Info(playerid, "Pustili ste %s.", Account_Name(dragged));
        return 1;
    }
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/drag [id ili ime] (vodi igraca sa lisicama, i izvlaci ga iz vozila; ponovo /drag pusta)");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid) || !Chat_CheckBeside(playerid, targetid, POL_NEAR))
    {
        return 1;
    }
    if (!g_PolCuffed[targetid])
    {
        Msg_Error(playerid, "Vodi se samo igrac sa lisicama (/cuff).");
        return 1;
    }
    new bool:from_vehicle = GetPlayerState(targetid) == PLAYER_STATE_PASSENGER && g_PolSeatVehicle[targetid] != 0;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || (GetPlayerState(targetid) != PLAYER_STATE_ONFOOT && !from_vehicle))
    {
        Msg_Error(playerid, "Igraca vodite peske.");
        return 1;
    }
    if (from_vehicle)
    {
        g_PolLetOut[targetid] = true;
        RemovePlayerFromVehicle(targetid);
    }
    if (g_PolDraggedBy[targetid] != INVALID_PLAYER_ID)
    {
        Msg_Error(playerid, "Tog igraca vec neko vodi.");
        return 1;
    }
    g_PolDragging[playerid] = targetid;
    g_PolDraggedBy[targetid] = playerid;
    new action[96];
    format(action, sizeof(action), "hvata %s za ruku i vodi ga.", Account_Name(targetid));
    Chat_Action(playerid, action);
    return 1;
}

cmd:pu(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid, seat;
    if (sscanf(params, "ud", targetid, seat) || seat < 1 || seat > 3)
    {
        Msg_Usage(playerid, "/pu [id ili ime] [sediste 1-3] (iz policijskog vozila, igrac sa lisicama)");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid))
    {
        return 1;
    }
    if (!Police_InFactionVehicle(playerid))
    {
        Msg_Error(playerid, "Morate biti u vozilu policije ili SAJ-a.");
        return 1;
    }
    if (!Chat_IsInRange(playerid, targetid, POL_NEAR + 1.0))
    {
        Msg_Error(playerid, "Taj igrac nije pored vozila.");
        return 1;
    }
    if (GetPlayerState(targetid) != PLAYER_STATE_ONFOOT || !g_PolCuffed[targetid])
    {
        Msg_Error(playerid, "U vozilo se stavlja igrac sa lisicama, peske.");
        return 1;
    }
    new vehicleid = GetPlayerVehicleID(playerid);
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && GetPlayerVehicleID(i) == vehicleid && GetPlayerVehicleSeat(i) == seat)
        {
            Msg_Error(playerid, "To sediste je zauzeto.");
            return 1;
        }
    }
    Police_ReleaseDrag(targetid);
    new Float:x, Float:y, Float:z;
    GetVehiclePos(vehicleid, x, y, z);
    AC_ExpectTeleport(targetid, x, y, z);
    PutPlayerInVehicle(targetid, vehicleid, seat);
    g_PolSeatVehicle[targetid] = vehicleid;
    g_PolSeat[targetid] = seat;
    g_PolLetOut[targetid] = false;
    new action[96];
    format(action, sizeof(action), "stavlja %s u vozilo.", Account_Name(targetid));
    Chat_Action(playerid, action);
    return 1;
}

cmd:su(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid, level, crime[POL_CRIME_LENGTH];
    if (sscanf(params, "uds[64]", targetid, level, crime) || level < 1 || level > POL_MAX_WANTED)
    {
        Msg_Usage(playerid, "/su [id ili ime] [nivo 1-6] [zlocin] (dodaje zvezdice potrage)");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid))
    {
        return 1;
    }
    if (Police_IsLawMember(targetid))
    {
        Msg_Error(playerid, "Kolegi iz policije ili SAJ-a ne mozete dati potragu.");
        return 1;
    }
    if (g_PolWanted[targetid] >= POL_MAX_WANTED)
    {
        Msg_Error(playerid, "Taj igrac vec ima najvisu potragu (%d).", POL_MAX_WANTED);
        return 1;
    }
    new text[POL_CRIME_LENGTH];
    strcopy(text, Chat_CleanText(crime));
    Police_SetWanted(targetid, g_PolWanted[targetid] + level, text);
    Police_AddRecord(g_Player[targetid][pDbId], playerid, "potraga", text);
    new message[144];
    format(message, sizeof(message), "[Potraga] %s je prijavio %s: %s (potraga %d).", Account_Name(playerid), Account_Name(targetid), text, g_PolWanted[targetid]);
    Police_SendToOfficers(POL_COLOR, message);
    Msg_Info(targetid, "Trazeni ste (potraga %d). Zlocin: %s", g_PolWanted[targetid], text);
    return 1;
}

cmd:trazeni(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new body[1536], line[128], count;
    strcopy(body, "Igrac\tPotraga\tZlocin\n");
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_PolWanted[i] > 0)
        {
            format(line, sizeof(line), "%s (%d)\t%d\t%s\n", Account_Name(i), i, g_PolWanted[i], g_PolCrime[i]);
            if (strlen(body) + strlen(line) >= sizeof(body))
            {
                break;
            }
            strcat(body, line);
            count++;
        }
    }
    if (count == 0)
    {
        Msg_Info(playerid, "Trenutno nema trazenih igraca.");
        return 1;
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO_PLAIN, DIALOG_STYLE_TABLIST_HEADERS, "Trazeni", body, "Zatvori", "");
    return 1;
}
alias:trazeni("wanted")

cmd:ocistidosije(playerid, params[])
{
    if (!Police_RequireOfficer(playerid) || !Police_RequireRank(playerid, POL_CLEAR_RANK))
    {
        return 1;
    }
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/ocistidosije [id ili ime] (brise potragu)");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid))
    {
        return 1;
    }
    if (g_PolWanted[targetid] == 0)
    {
        Msg_Error(playerid, "Taj igrac nema potragu.");
        return 1;
    }
    Police_SetWanted(targetid, 0, "");
    Police_AddRecord(g_Player[targetid][pDbId], playerid, "ociscen", "Potraga obrisana");
    new message[144];
    format(message, sizeof(message), "[Potraga] %s je obrisao potragu za %s.", Account_Name(playerid), Account_Name(targetid));
    Police_SendToOfficers(POL_COLOR, message);
    Msg_Info(targetid, "Vasa potraga je obrisana.");
    return 1;
}
alias:ocistidosije("clear")

cmd:arrest(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid, minutes, fine, bail;
    if (sscanf(params, "uddd", targetid, minutes, fine, bail))
    {
        Msg_Usage(playerid, "/arrest [id ili ime] [minuti 1-%d] [kazna $%d-%d] [kaucija $0-%d, 0 bez kaucije]", POL_ARREST_MAX_MINUTES, POL_ARREST_MIN_FINE, POL_ARREST_MAX_FINE, POL_ARREST_MAX_BAIL);
        return 1;
    }
    if (minutes < 1 || minutes > POL_ARREST_MAX_MINUTES || fine < POL_ARREST_MIN_FINE || fine > POL_ARREST_MAX_FINE || bail < 0 || bail > POL_ARREST_MAX_BAIL)
    {
        Msg_Error(playerid, "Minuti 1-%d, kazna $%d-%d, kaucija $0-%d.", POL_ARREST_MAX_MINUTES, POL_ARREST_MIN_FINE, POL_ARREST_MAX_FINE, POL_ARREST_MAX_BAIL);
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid))
    {
        return 1;
    }
    if (!Police_AtArrestPoint(playerid))
    {
        Msg_Error(playerid, "Hapsi se na mestu za hapsenje: garaza i ulaz stanice LSPD.");
        return 1;
    }
    if (!Chat_CheckBeside(playerid, targetid, POL_NEAR + 3.0))
    {
        return 1;
    }
    if (Police_IsLawMember(targetid))
    {
        Msg_Error(playerid, "Ne mozete uhapsiti kolegu iz policije ili SAJ-a.");
        return 1;
    }
    if (g_PolWanted[targetid] == 0)
    {
        Msg_Error(playerid, "Taj igrac nema potragu (/su).");
        return 1;
    }
    if (g_PolPrison[targetid] > 0)
    {
        Msg_Error(playerid, "Taj igrac je vec u zatvoru.");
        return 1;
    }
    // A prisoner pays what they carry, up to the fine; it goes into the city budget.
    new paid = fine < g_Player[targetid][pCash] ? fine : g_Player[targetid][pCash];
    if (paid > 0)
    {
        Money_GiveCash(targetid, -paid, "kazna pri hapsenju");
        City_AddIncome(paid);
    }
    new crime[POL_CRIME_LENGTH];
    strcopy(crime, g_PolCrime[targetid]);
    if (g_PolCuffed[targetid])
    {
        Police_SetCuffed(targetid, false);
    }
    if (GetPlayerState(targetid) == PLAYER_STATE_PASSENGER || GetPlayerState(targetid) == PLAYER_STATE_DRIVER)
    {
        RemovePlayerFromVehicle(targetid);
    }
    Police_SetWanted(targetid, 0, "");
    g_PolPrison[targetid] = minutes * 60;
    g_PolBail[targetid] = bail;
    g_PolCell[targetid] = random(sizeof(g_PolCells));
    Police_SavePrison(targetid);
    Police_PutInCell(targetid);
    Police_ShowPrisonTime(targetid);
    new text[96];
    format(text, sizeof(text), "%d min, kazna $%d, kaucija $%d (%s)", minutes, fine, bail, crime);
    Police_AddRecord(g_Player[targetid][pDbId], playerid, "hapsenje", text);
    new message[144];
    format(message, sizeof(message), "[ZATVOR] %s %s je uhapsio %s na %d min.", Fac_RankTitle(Fac_Of(playerid), g_PlayerFacRank[playerid]), Account_Name(playerid), Account_Name(targetid), minutes);
    Chat_SendToAll(POL_COLOR, message);
    if (bail > 0)
    {
        Msg_Info(targetid, "Uhapseni ste na %d min. Naplaceno je $%d. Kaucija: $%d (/platikauciju).", minutes, paid, bail);
    }
    else
    {
        Msg_Info(targetid, "Uhapseni ste na %d min. Naplaceno je $%d. Kaucije nema.", minutes, paid);
    }
    return 1;
}
alias:arrest("uhapsi")

cmd:platikauciju(playerid, params[])
{
    if (g_PolPrison[playerid] <= 0)
    {
        Msg_Error(playerid, "Niste u zatvoru.");
        return 1;
    }
    if (g_PolBail[playerid] <= 0)
    {
        Msg_Error(playerid, "Za vas kaucija nije odredjena.");
        return 1;
    }
    if (!Money_Take(playerid, g_PolBail[playerid], "kaucija"))
    {
        return 1;
    }
    City_AddIncome(g_PolBail[playerid]);
    Msg_Info(playerid, "Platili ste kauciju od $%d.", g_PolBail[playerid]);
    Police_Release(playerid);
    return 1;
}
alias:platikauciju("bail")

cmd:kazna(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid, amount, reason[POL_TICKET_REASON];
    if (sscanf(params, "uds[48]", targetid, amount, reason) || amount < 1 || amount > POL_TICKET_MAX)
    {
        Msg_Usage(playerid, "/kazna [id ili ime] [iznos 1-%d] [razlog]", POL_TICKET_MAX);
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid) || !Chat_CheckBeside(playerid, targetid, POL_NEAR))
    {
        return 1;
    }
    g_PolTicketFrom[targetid] = playerid;
    g_PolTicketAmount[targetid] = amount;
    strcopy(g_PolTicketReason[targetid], Chat_CleanText(reason), POL_TICKET_REASON);
    g_PolTicketUntil[targetid] = gettime() + POL_TICKET_S;
    Msg_Info(targetid, "%s vam pise kaznu od $%d: %s. Prihvatate sa /prihvati kaznu (%d s).", Account_Name(playerid), amount, g_PolTicketReason[targetid], POL_TICKET_S);
    Msg_Info(playerid, "Napisali ste kaznu od $%d za %s.", amount, Account_Name(targetid));
    return 1;
}
alias:kazna("ticket")

cmd:prihvati(playerid, params[])
{
    if (strcmp(params, "kaznu", true) != 0)
    {
        Msg_Usage(playerid, "/prihvati kaznu");
        return 1;
    }
    new officerid = g_PolTicketFrom[playerid];
    if (officerid == INVALID_PLAYER_ID || gettime() > g_PolTicketUntil[playerid] || !Account_IsLoggedIn(officerid))
    {
        g_PolTicketFrom[playerid] = INVALID_PLAYER_ID;
        Msg_Error(playerid, "Nemate kaznu koja ceka.");
        return 1;
    }
    if (!Money_Take(playerid, g_PolTicketAmount[playerid], "kazna policije"))
    {
        return 1;
    }
    g_PolTicketFrom[playerid] = INVALID_PLAYER_ID;
    City_AddIncome(g_PolTicketAmount[playerid]);
    new text[96];
    format(text, sizeof(text), "$%d: %s", g_PolTicketAmount[playerid], g_PolTicketReason[playerid]);
    Police_AddRecord(g_Player[playerid][pDbId], officerid, "kazna", text);
    Msg_Success(playerid, "Platili ste kaznu od $%d.", g_PolTicketAmount[playerid]);
    Msg_Info(officerid, "%s je platio kaznu od $%d.", Account_Name(playerid), g_PolTicketAmount[playerid]);
    return 1;
}

cmd:pretresi(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/pretresi [id ili ime]");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid) || !Chat_CheckBeside(playerid, targetid, POL_HAND_RANGE))
    {
        return 1;
    }
    new body[1024], line[64];
    strcopy(body, "Predmeti:\n");
    for (new slot = 0; slot < INV_MAX_SLOTS; slot++)
    {
        new E_ITEM:item = g_Inv[targetid][slot][isItem];
        if (item != ITEM_NONE)
        {
            format(line, sizeof(line), "- %s (%d)\n", g_ItemInfo[item][itName], Item_ShownAmount(item, g_Inv[targetid][slot][isAmount]));
            strcat(body, line);
        }
    }
    strcat(body, "\nOruzje:\n");
    for (new slot = 0; slot <= 12; slot++)
    {
        new WEAPON:weapon, ammo;
        GetPlayerWeaponData(targetid, WEAPON_SLOT:slot, weapon, ammo);
        if (weapon != WEAPON_FIST && ammo > 0)
        {
            new name[32];
            GetWeaponName(weapon, name);
            format(line, sizeof(line), "- %s (%d metaka)\n", name, ammo);
            strcat(body, line);
        }
    }
    new licenses[128];
    Lic_Summary(targetid, licenses);
    format(line, sizeof(line), "\nDozvole: ");
    strcat(body, line);
    strcat(body, licenses);
    new title[64];
    format(title, sizeof(title), "Pretres: %s", Account_Name(targetid));
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO_PLAIN, DIALOG_STYLE_MSGBOX, title, body, "Zatvori", "");
    new action[96];
    format(action, sizeof(action), "pretresa %s.", Account_Name(targetid));
    Chat_Action(playerid, action);
    return 1;
}
alias:pretresi("frisk")

cmd:oduzmi(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new targetid, what[24];
    if (sscanf(params, "us[24]", targetid, what))
    {
        Msg_Usage(playerid, "/oduzmi [id ili ime] [oruzje | dozvola: auto, motor, kamion, brod, letenje, ribolov | ime predmeta]");
        return 1;
    }
    if (!Police_CheckTarget(playerid, targetid) || !Chat_CheckBeside(playerid, targetid, POL_HAND_RANGE))
    {
        return 1;
    }
    new taken[48];
    if (!strcmp(what, "oruzje", true))
    {
        AC_ResetPlayerWeapons(targetid);
        strcopy(taken, "oruzje");
    }
    else if (Lic_FromKey(what) != LIC_NONE)
    {
        new E_LICENSE:license = Lic_FromKey(what);
        if (!Lic_Has(targetid, license))
        {
            Msg_Error(playerid, "Taj igrac nema tu dozvolu.");
            return 1;
        }
        Lic_Set(targetid, license, false);
        format(taken, sizeof(taken), "dozvola %s", g_LicInfo[license][liName]);
        Police_AddRecord(g_Player[targetid][pDbId], playerid, "oduzeto", taken);
    }
    else
    {
        new found = -1;
        for (new slot = 0; slot < INV_MAX_SLOTS; slot++)
        {
            new E_ITEM:item = g_Inv[targetid][slot][isItem];
            if (item != ITEM_NONE && strfind(g_ItemInfo[item][itName], what, true) == 0)
            {
                found = slot;
                break;
            }
        }
        if (found == -1)
        {
            Msg_Error(playerid, "Taj igrac nema to (oruzje, dozvola ili ime predmeta iz /pretresi).");
            return 1;
        }
        strcopy(taken, g_ItemInfo[g_Inv[targetid][found][isItem]][itName]);
        Inv_TakeFromSlot(targetid, found, g_Inv[targetid][found][isAmount]);
    }
    new action[96];
    format(action, sizeof(action), "oduzima %s: %s.", Account_Name(targetid), taken);
    Chat_Action(playerid, action);
    Msg_Info(targetid, "%s vam je oduzeo: %s.", Account_Name(playerid), taken);
    return 1;
}
alias:oduzmi("take")

cmd:megafon(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    if (isnull(params) || strlen(params) > POL_MEGAFON_LENGTH)
    {
        Msg_Usage(playerid, "/megafon [tekst, do %d slova]", POL_MEGAFON_LENGTH);
        return 1;
    }
    new message[144];
    format(message, sizeof(message), "[Megafon] %s: %s", Account_Name(playerid), Chat_CleanText(params));
    Chat_SendNearby(playerid, POL_MEGAFON_RADIUS, COLOR_YELLOW, message);
    return 1;
}
alias:megafon("m")

cmd:bk(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    if (g_PolBackup[playerid])
    {
        Msg_Error(playerid, "Pojacanje je vec pozvano; ukidate ga sa /backupclear.");
        return 1;
    }
    g_PolBackup[playerid] = true;
    new place[32], message[144];
    Hud_PlayerPlace(playerid, place);
    format(message, sizeof(message), "[Pojacanje] %s trazi pojacanje: %s. Oznacen je crvenim kvadratom na mapi.", Account_Name(playerid), place);
    Police_SendToOfficers(POL_BACKUP_COLOR, message);
    return 1;
}
alias:bk("backup")

cmd:backupclear(playerid, params[])
{
    if (!g_PolBackup[playerid])
    {
        Msg_Error(playerid, "Niste pozvali pojacanje.");
        return 1;
    }
    Police_ClearBackup(playerid);
    new message[96];
    format(message, sizeof(message), "[Pojacanje] %s vise ne treba pojacanje.", Account_Name(playerid));
    Police_SendToOfficers(POL_BACKUP_COLOR, message);
    return 1;
}

cmd:prepreka(playerid, params[])
{
    if (!Police_RequireOfficer(playerid) || !Police_RequireRank(playerid, POL_BARRIER_RANK))
    {
        return 1;
    }
    new kind;
    if (sscanf(params, "d", kind) || kind < 1 || kind > POL_BARRIER_KINDS)
    {
        Msg_Usage(playerid, "/prepreka [1-4] (1 %s, 2 %s, 3 %s, 4 %s)", g_PolBarrierName[0], g_PolBarrierName[1], g_PolBarrierName[2], g_PolBarrierName[3]);
        return 1;
    }
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
    {
        Msg_Error(playerid, "Prepreke se postavljaju peske.");
        return 1;
    }
    kind--;
    if (g_PolBarrier[playerid][kind] != INVALID_STREAMER_ID)
    {
        Msg_Error(playerid, "Ta prepreka je vec postavljena; uklonite je sa /unistiprepreku %d.", kind + 1);
        return 1;
    }
    new Float:x, Float:y, Float:z, Float:angle, interior = GetPlayerInterior(playerid), world = GetPlayerVirtualWorld(playerid);
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    x += 2.5 * floatsin(-angle, degrees);
    y += 2.5 * floatcos(-angle, degrees);
    g_PolBarrier[playerid][kind] = CreateDynamicObject(g_PolBarrierModel[kind], x, y, z - g_PolBarrierDrop[kind], 0.0, 0.0, kind < 2 ? angle + 90.0 : angle, world, interior);
    if (kind < 2)
    {
        g_PolSpikeArea[playerid][kind] = CreateDynamicCircle(x, y, POL_SPIKE_RADIUS, world, interior);
    }
    new action[64];
    format(action, sizeof(action), "postavlja prepreku (%s).", g_PolBarrierName[kind]);
    Chat_Action(playerid, action);
    return 1;
}

cmd:unistiprepreku(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    new kind;
    if (sscanf(params, "d", kind) || kind < 1 || kind > POL_BARRIER_KINDS)
    {
        Msg_Usage(playerid, "/unistiprepreku [1-4] (uklanja vasu prepreku)");
        return 1;
    }
    if (g_PolBarrier[playerid][kind - 1] == INVALID_STREAMER_ID)
    {
        Msg_Error(playerid, "Tu prepreku niste postavili.");
        return 1;
    }
    Police_RemoveBarrier(playerid, kind - 1);
    Msg_Info(playerid, "Prepreka je uklonjena.");
    return 1;
}

cmd:unistisveprepreke(playerid, params[])
{
    if (!Police_RequireOfficer(playerid) || !Police_RequireRank(playerid, POL_CLEAR_RANK))
    {
        return 1;
    }
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        Police_RemoveBarriers(i);
    }
    new message[96];
    format(message, sizeof(message), "[Policija] %s je uklonio sve prepreke.", Account_Name(playerid));
    Police_SendToOfficers(POL_COLOR, message);
    return 1;
}

cmd:mdc(playerid, params[])
{
    if (!Police_RequireOfficer(playerid))
    {
        return 1;
    }
    if (!Police_InFactionVehicle(playerid))
    {
        Msg_Error(playerid, "MDC je racunar u vozilu policije ili SAJ-a.");
        return 1;
    }
    ShowPlayerDialog(playerid, DIALOG_POL_MDC, DIALOG_STYLE_LIST, "MDC", "Provera osobe\nProvera tablice", "Izaberi", "Zatvori");
    return 1;
}

stock bool:Police_OnDialogResponse(playerid, dialogid, response, listitem, const inputtext[])
{
    switch (dialogid)
    {
        case DIALOG_POL_MDC:
        {
            if (response)
            {
                SetPVarInt(playerid, "PolMdcKind", listitem);
                ShowPlayerDialog(playerid, DIALOG_POL_MDC_INPUT, DIALOG_STYLE_INPUT, "MDC", listitem == 0 ? ("Ime igraca (Ime_Prezime) ili ID:") : ("Tablica vozila:"), "Trazi", "Nazad");
            }
        }
        case DIALOG_POL_MDC_INPUT:
        {
            if (!response || isnull(inputtext))
            {
                return true;
            }
            if (!Police_IsOfficer(playerid) || !Police_InFactionVehicle(playerid))
            {
                return true;
            }
            Police_MdcSearch(playerid, GetPVarInt(playerid, "PolMdcKind"), inputtext);
        }
        default:
        {
            return false;
        }
    }
    return true;
}

static stock Police_MdcSearch(playerid, kind, const input[])
{
    new query[320];
    if (kind == 0)
    {
        new name[MAX_PLAYER_NAME + 1], targetid;
        if (!sscanf(input, "u", targetid) && targetid != INVALID_PLAYER_ID && Account_IsLoggedIn(targetid))
        {
            strcopy(name, Account_Name(targetid));
        }
        else
        {
            strcopy(name, input);
        }
        mysql_format(g_SQL, query, sizeof(query),
            "SELECT `id`, `name`, `wanted`, `wanted_crime`, `prison_seconds`, `licenses` FROM `accounts` WHERE `name` = '%e' LIMIT 1", name);
        mysql_tquery(g_SQL, query, "OnPoliceMdcPerson", "dd", playerid, g_AccountRace[playerid]);
        return;
    }
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT v.`model`, v.`plate`, v.`registered_until`, a.`name`, a.`wanted` FROM `vehicles` v JOIN `accounts` a ON a.`id` = v.`owner_id` WHERE v.`plate` = '%e' LIMIT 1",
        input);
    mysql_tquery(g_SQL, query, "OnPoliceMdcPlate", "dd", playerid, g_AccountRace[playerid]);
}

forward OnPoliceMdcPerson(playerid, race);
public OnPoliceMdcPerson(playerid, race)
{
    if (race != g_AccountRace[playerid])
    {
        return 1;
    }
    if (cache_num_rows() == 0)
    {
        Msg_Error(playerid, "MDC: ta osoba ne postoji.");
        return 1;
    }
    new account_id, name[MAX_PLAYER_NAME + 1], wanted, crime[POL_CRIME_LENGTH], prison, licenses;
    cache_get_value_name_int(0, "id", account_id);
    cache_get_value_name(0, "name", name);
    cache_get_value_name_int(0, "wanted", wanted);
    cache_get_value_name(0, "wanted_crime", crime);
    cache_get_value_name_int(0, "prison_seconds", prison);
    cache_get_value_name_int(0, "licenses", licenses);
    new line[160];
    format(g_PolMdcText[playerid], sizeof(g_PolMdcText[]), "Ime: %s\nPotraga: %d%s%s\nU zatvoru: %s\nDozvole:", name, wanted, wanted > 0 ? (" - ") : (""), crime, prison > 0 ? ("da") : ("ne"));
    new bool:any;
    for (new E_LICENSE:license; license < E_LICENSE; license++)
    {
        if (licenses & (1 << _:license))
        {
            format(line, sizeof(line), "%s %s", any ? (",") : (""), g_LicInfo[license][liName]);
            strcat(g_PolMdcText[playerid], line);
            any = true;
        }
    }
    strcat(g_PolMdcText[playerid], any ? ("\n\nDosije:\n") : (" nema\n\nDosije:\n"));
    new query[200];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `officer`, `kind`, `text`, DATE_FORMAT(`created_at`, '%%d.%%m.%%Y.') AS `day` FROM `police_records` WHERE `account_id` = %d ORDER BY `id` DESC LIMIT %d",
        account_id, POL_RECORDS_SHOWN);
    mysql_tquery(g_SQL, query, "OnPoliceMdcRecords", "dd", playerid, race);
    return 1;
}

forward OnPoliceMdcRecords(playerid, race);
public OnPoliceMdcRecords(playerid, race)
{
    if (race != g_AccountRace[playerid])
    {
        return 1;
    }
    new rows = cache_num_rows(), officer[MAX_PLAYER_NAME + 1], kind[16], text[96], day[16], line[192];
    for (new row = 0; row < rows; row++)
    {
        cache_get_value_name(row, "officer", officer);
        cache_get_value_name(row, "kind", kind);
        cache_get_value_name(row, "text", text);
        cache_get_value_name(row, "day", day);
        format(line, sizeof(line), "%s %s: %s (%s)\n", day, kind, text, officer);
        strcat(g_PolMdcText[playerid], line);
    }
    if (rows == 0)
    {
        strcat(g_PolMdcText[playerid], "cist\n");
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO_PLAIN, DIALOG_STYLE_MSGBOX, "MDC: osoba", g_PolMdcText[playerid], "Zatvori", "");
    return 1;
}

forward OnPoliceMdcPlate(playerid, race);
public OnPoliceMdcPlate(playerid, race)
{
    if (race != g_AccountRace[playerid])
    {
        return 1;
    }
    if (cache_num_rows() == 0)
    {
        Msg_Error(playerid, "MDC: ta tablica nije ni na jednom vozilu.");
        return 1;
    }
    new model, plate[16], registered, owner[MAX_PLAYER_NAME + 1], wanted, body[256];
    cache_get_value_name_int(0, "model", model);
    cache_get_value_name(0, "plate", plate);
    cache_get_value_name_int(0, "registered_until", registered);
    cache_get_value_name(0, "name", owner);
    cache_get_value_name_int(0, "wanted", wanted);
    format(body, sizeof(body), "Tablica: %s\nVozilo: %s\nVlasnik: %s (potraga %d)\nRegistracija: %s", plate, Veh_ModelName(model), owner, wanted,
        registered > gettime() ? ("vazeca") : ("istekla"));
    ShowPlayerDialog(playerid, DIALOG_FAC_INFO_PLAIN, DIALOG_STYLE_MSGBOX, "MDC: tablica", body, "Zatvori", "");
    return 1;
}
