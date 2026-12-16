// After death the player lies in a hospital bed for a while, longer when wanted, then gets up hurt and pays the bill,
// as in the reference mod. Without the hospital's door the player wakes up in front of it instead.
#define RESPAWN_HEALTH          (50.0)
#define RESPAWN_BED_S           (30)
#define RESPAWN_BED_WANTED_S    (60)
#define RESPAWN_BED_MODEL       (1796)
#define RESPAWN_BED_DOOR_RANGE  (150.0)
// Paid even without the money, so the cash goes below zero; it goes to the city budget like other state fees.
#define HOSPITAL_BILL           (100)
#define RESPAWN_LIE_DELAY_MS    (1000)

// The beds of the hospital map, in its two wards.
static const Float:g_RespawnBeds[][4] =
{
    { -1792.355, -2010.342, 1499.785, 90.0 }, { -1792.355, -2012.572, 1499.785, 90.0 }, { -1792.355, -2014.781, 1499.785, 90.0 },
    { -1792.355, -2017.001, 1499.785, 90.0 }, { -1792.355, -2019.232, 1499.785, 90.0 }, { -1790.431, -2013.532, 1499.785, -90.0 },
    { -1790.431, -2015.762, 1499.785, -90.0 }, { -1790.431, -2017.982, 1499.785, -90.0 }, { -1754.246, -2013.783, 1499.785, 90.0 },
    { -1754.246, -2016.003, 1499.785, 90.0 }, { -1754.246, -2018.233, 1499.785, 90.0 }, { -1753.094, -2009.111, 1499.785, -90.0 },
    { -1753.094, -2011.342, 1499.785, -90.0 }, { -1753.094, -2013.562, 1499.785, -90.0 }, { -1753.094, -2015.771, 1499.785, -90.0 },
    { -1753.094, -2018.001, 1499.785, -90.0 }
};

new bool:g_RespawnAfterDeath[MAX_PLAYERS];
static bool:g_RespawnInBed[MAX_PLAYERS];

stock Respawn_OnPlayerConnect(playerid)
{
    g_RespawnAfterDeath[playerid] = false;
    g_RespawnInBed[playerid] = false;
}

stock Respawn_OnPlayerDeath(playerid)
{
    g_RespawnAfterDeath[playerid] = true;
    SetSpawnInfo(playerid, NO_TEAM, g_Player[playerid][pSkin], HOSPITAL_SPAWN_X, HOSPITAL_SPAWN_Y, HOSPITAL_SPAWN_Z, HOSPITAL_SPAWN_A);
}

stock bool:Respawn_IsInBed(playerid)
{
    return g_RespawnInBed[playerid];
}

// The middle of a bed and its top, from the model's size, so the player lies on it whatever the model's origin.
static stock Respawn_BedSpot(bed, &Float:x, &Float:y, &Float:z)
{
    x = g_RespawnBeds[bed][0];
    y = g_RespawnBeds[bed][1];
    z = g_RespawnBeds[bed][2] + 0.6;
    new Float:box[6];
    if (Collision_ModelBox(RESPAWN_BED_MODEL, box))
    {
        Collision_LocalToWorld(g_RespawnBeds[bed][0], g_RespawnBeds[bed][1], g_RespawnBeds[bed][3], (box[0] + box[3]) / 2.0, (box[1] + box[4]) / 2.0, x, y);
        z = g_RespawnBeds[bed][2] + box[5];
    }
}

static stock bool:Respawn_PutInBed(playerid)
{
    new bed = random(sizeof(g_RespawnBeds)), Float:x, Float:y, Float:z;
    Respawn_BedSpot(bed, x, y, z);
    new world = Door_WorldNearInside(MAP_INTERIOR_ID, x, y, z, RESPAWN_BED_DOOR_RANGE);
    if (world == -1)
    {
        return false;
    }
    // Held still at once, so the ward has time to load under the bed.
    Utils_MoveInto(playerid, x, y, z + 0.5, g_RespawnBeds[bed][3], MAP_INTERIOR_ID, world, false);
    TogglePlayerControllable(playerid, false);
    g_RespawnInBed[playerid] = true;
    SetTimerEx("Respawn_LieDown", RESPAWN_LIE_DELAY_MS, false, "dd", playerid, g_AccountRace[playerid]);
    new seconds = Police_Wanted(playerid) > 0 ? RESPAWN_BED_WANTED_S : RESPAWN_BED_S;
    SetTimerEx("Respawn_LeaveBed", seconds * 1000, false, "dd", playerid, g_AccountRace[playerid]);
    Msg_Info(playerid, "Lezite u bolnici. Lekari vas pustaju za %d sekundi.", seconds);
    return true;
}

// Lying down waits for the rest of the spawn: loading the animations and putting the clothes on both cancel an animation.
forward Respawn_LieDown(playerid, race);
public Respawn_LieDown(playerid, race)
{
    if (race == g_AccountRace[playerid] && g_RespawnInBed[playerid])
    {
        TogglePlayerControllable(playerid, false);
        ApplyAnimation(playerid, "CRACK", "crckidle2", 4.1, true, false, false, true, 0, SYNC_ALL);
    }
    return 1;
}

forward Respawn_LeaveBed(playerid, race);
public Respawn_LeaveBed(playerid, race)
{
    if (race != g_AccountRace[playerid] || !g_RespawnInBed[playerid])
    {
        return 1;
    }
    g_RespawnInBed[playerid] = false;
    if (!g_Staff[playerid][sFrozen])
    {
        TogglePlayerControllable(playerid, true);
    }
    ClearAnimations(playerid, SYNC_ALL);
    SetPlayerHealth(playerid, RESPAWN_HEALTH);
    Money_GiveCash(playerid, -HOSPITAL_BILL, "bolnicki racun");
    City_AddIncome(HOSPITAL_BILL);
    Msg_Info(playerid, "Doktor: pusteni ste na kucno lecenje. Bolnicki racun je $%d.", HOSPITAL_BILL);
    return 1;
}

// The fight that killed the player is over, so doors and houses open again right away.
stock Respawn_OnPlayerSpawn(playerid)
{
    if (!g_RespawnAfterDeath[playerid])
    {
        return;
    }
    g_RespawnAfterDeath[playerid] = false;
    g_Player[playerid][pLastDamage] = 0;
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerHealth(playerid, RESPAWN_HEALTH);
    if (g_Player[playerid][pJailSeconds] > 0 || Police_InPrison(playerid))
    {
        return;
    }
    if (!Respawn_PutInBed(playerid))
    {
        Msg_Info(playerid, "Probudili ste se ispred bolnice, povredjeni.");
    }
}
