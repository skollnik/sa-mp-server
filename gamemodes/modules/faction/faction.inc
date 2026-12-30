enum E_FAC_ROW
{
    FAC_ROW_INFO,
    FAC_ROW_MEMBERS,
    FAC_ROW_LEAVE
}

enum E_FAC_PRESET_VEHICLE
{
    E_FAC_TYPE:fpvType,
    fpvModel,
    Float:fpvX,
    Float:fpvY,
    Float:fpvZ,
    Float:fpvA,
    fpvColor1,
    fpvColor2
}

// Spots and models from the reference mod the police interior came from: the LSPD underground garage and roof,
// and the ambulances in front of All Saints. Colours are the GTA ones for these models. The taxis stand at Unity Station
// as in another reference mod, without its Cabbie that would stand among our rental cars. The SAJ base is the reference mod's
// whose headquarters we use, the news agency stands at its building as in another reference mod, and the army is the Ocean Docks
// base of the police reference mod, with the Patriot where it used two vehicle models the game does not have.
static const g_FacPresetVehicles[][E_FAC_PRESET_VEHICLE] =
{
    { FAC_TYPE_POLICE, 596, 1558.8245, -1711.8616, 5.6113, 359.8501, 0, 1 },
    { FAC_TYPE_POLICE, 596, 1570.3036, -1711.8875, 5.6115, 1.1503, 0, 1 },
    { FAC_TYPE_POLICE, 596, 1574.4835, -1711.9104, 5.6111, 0.4519, 0, 1 },
    { FAC_TYPE_POLICE, 599, 1587.4600, -1711.9200, 5.6100, 0.7700, 0, 1 },
    { FAC_TYPE_POLICE, 599, 1564.5400, -1711.8300, 6.0800, 358.5900, 0, 1 },
    { FAC_TYPE_POLICE, 523, 1545.7500, -1684.3700, 5.4600, 90.7400, 0, 1 },
    { FAC_TYPE_POLICE, 523, 1545.8600, -1680.2700, 5.4600, 88.0300, 0, 1 },
    { FAC_TYPE_POLICE, 427, 1545.5300, -1663.1700, 6.0200, 89.1500, 0, 1 },
    { FAC_TYPE_POLICE, 427, 1545.5500, -1659.0900, 6.0200, 90.0400, 0, 1 },
    { FAC_TYPE_POLICE, 528, 1528.7600, -1688.2700, 5.9300, 269.6200, 0, 1 },
    { FAC_TYPE_POLICE, 528, 1528.7200, -1683.8800, 5.9300, 270.4300, 0, 1 },
    { FAC_TYPE_POLICE, 497, 1566.1100, -1657.1300, 28.5000, 90.0000, 0, 1 },
    { FAC_TYPE_POLICE, 497, 1566.1200, -1642.1300, 28.5000, 90.0000, 0, 1 },
    { FAC_TYPE_MEDIC, 416, 1177.8500, -1308.7700, 14.0000, 269.5700, 1, 3 },
    { FAC_TYPE_MEDIC, 416, 1177.9800, -1338.7200, 14.0400, 273.3200, 1, 3 },
    { FAC_TYPE_MEDIC, 416, 1186.9000, -1302.2800, 13.7000, 178.2900, 1, 3 },
    { FAC_TYPE_MEDIC, 416, 1187.0400, -1344.9600, 13.7200, 0.7300, 1, 3 },
    { FAC_TYPE_TAXI, 420, 1804.1433, -1858.8315, 13.1935, 270.1688, 6, 1 },
    { FAC_TYPE_TAXI, 420, 1795.1808, -1858.9021, 13.1972, 270.7393, 6, 1 },
    { FAC_TYPE_TAXI, 420, 1785.7401, -1858.9448, 13.1982, 269.1334, 6, 1 },
    { FAC_TYPE_TAXI, 420, 1775.2887, -1859.0066, 13.1961, 268.7748, 6, 1 },
    { FAC_TYPE_TAXI, 420, 1765.0328, -1858.8394, 13.1933, 269.7712, 6, 1 },
    { FAC_TYPE_TAXI, 420, 1777.2991, -1907.8423, 13.1676, 268.9652, 6, 1 },
    { FAC_TYPE_TAXI, 438, 1805.0975, -1914.9824, 13.3948, 179.8107, 6, 76 },
    { FAC_TYPE_SAJ, 490, 1525.4077, -1460.8560, 9.6298, 181.9984, 0, 0 },
    { FAC_TYPE_SAJ, 490, 1513.0734, -1460.4327, 9.6282, 178.9747, 0, 0 },
    { FAC_TYPE_SAJ, 490, 1519.3411, -1460.2828, 9.6289, 180.4818, 0, 0 },
    { FAC_TYPE_SAJ, 579, 1541.9528, -1487.4800, 13.6992, 89.9466, 0, 0 },
    { FAC_TYPE_SAJ, 579, 1541.9541, -1494.4430, 13.6988, 89.6866, 0, 0 },
    { FAC_TYPE_SAJ, 541, 1535.5037, -1503.9263, 13.2749, 357.5307, 0, 0 },
    { FAC_TYPE_SAJ, 541, 1531.7379, -1503.8346, 13.2751, 359.2502, 0, 0 },
    { FAC_TYPE_SAJ, 560, 1528.0179, -1503.7708, 13.2750, 358.8257, 0, 0 },
    { FAC_TYPE_SAJ, 560, 1524.2797, -1503.7529, 13.2752, 359.8503, 0, 0 },
    { FAC_TYPE_SAJ, 560, 1520.5040, -1503.8784, 13.2751, 0.6657, 0, 0 },
    { FAC_TYPE_SAJ, 528, 1514.5786, -1501.2070, 13.6137, 357.8248, 0, 0 },
    { FAC_TYPE_SAJ, 528, 1510.8104, -1501.2827, 13.6132, 357.6607, 0, 0 },
    { FAC_TYPE_SAJ, 497, 1483.9724, -1478.2981, 40.7001, 84.7799, 0, 0 },
    { FAC_TYPE_SAJ, 497, 1485.1407, -1463.6039, 40.7058, 90.5689, 0, 0 },
    { FAC_TYPE_SAJ, 427, 1523.4999, -1485.9080, 13.6829, 90.2464, 0, 0 },
    { FAC_TYPE_SAJ, 427, 1511.9197, -1485.9379, 13.6828, 90.2881, 0, 0 },
    { FAC_TYPE_SAJ, 490, 1503.8151, -1488.1561, 13.6800, 181.1492, 0, 0 },
    { FAC_TYPE_SAJ, 490, 1498.4058, -1488.3319, 13.6837, 181.5571, 0, 0 },
    { FAC_TYPE_NEWS, 586, 281.6036, -1531.7219, 24.1139, 233.8957, 2, 1 },
    { FAC_TYPE_NEWS, 586, 285.0352, -1526.8572, 24.1139, 236.4371, 2, 1 },
    { FAC_TYPE_NEWS, 586, 288.1447, -1522.3856, 24.1136, 234.4148, 2, 1 },
    { FAC_TYPE_NEWS, 586, 291.3245, -1517.8201, 24.1140, 234.0597, 2, 1 },
    { FAC_TYPE_NEWS, 586, 294.3503, -1513.4539, 24.1140, 234.8579, 2, 1 },
    { FAC_TYPE_NEWS, 488, 344.1000, -1484.3000, 78.7000, 233.7450, 2, 1 },
    { FAC_TYPE_NEWS, 582, 292.3000, -1544.8000, 24.6000, 55.7660, 2, 1 },
    { FAC_TYPE_NEWS, 582, 307.6904, -1482.2733, 24.6542, 236.6999, 2, 1 },
    { FAC_TYPE_NEWS, 582, 304.4000, -1486.8000, 24.6000, 233.7451, 2, 1 },
    { FAC_TYPE_NEWS, 582, 301.1000, -1491.4000, 24.6000, 233.7500, 2, 1 },
    { FAC_TYPE_NEWS, 582, 295.0000, -1540.4000, 24.6000, 55.4919, 2, 1 },
    { FAC_TYPE_NEWS, 582, 298.0000, -1536.0000, 24.6000, 57.0000, 2, 1 },
    { FAC_TYPE_ARMY, 548, 2796.4312, -2352.4541, 18.2317, 180.0000, 61, 61 },
    { FAC_TYPE_ARMY, 548, 2772.1479, -2352.4541, 18.2317, 180.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2729.6877, -2421.6099, 13.4136, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2729.6877, -2430.8127, 13.4136, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2729.6877, -2448.7468, 13.4136, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2729.6877, -2459.2229, 13.4136, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2729.6877, -2467.9338, 13.4136, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 431, 2730.4248, -2476.7371, 13.6841, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 431, 2730.4248, -2486.0408, 13.6841, 270.0000, 61, 61 },
    { FAC_TYPE_ARMY, 433, 2773.7788, -2542.4858, 14.1210, 0.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2794.5703, -2472.8774, 13.5726, 90.0000, 61, 61 },
    { FAC_TYPE_ARMY, 470, 2794.5703, -2482.0837, 13.5726, 90.0000, 61, 61 }
};

enum E_FAC_GATE
{
    E_FAC_TYPE:fgType,
    fgModel,
    // 0 outside; otherwise the map interior, where the gate is in every virtual world.
    fgInterior,
    Float:fgRange,
    Float:fgClosed[6],
    Float:fgOpen[6],
    Float:fgSpeed
}

// The LSPD garage gate and the barrier of the yard, where most reference mods put them; the barrier opens by turning.
// The three leaves of the police interior turnstiles stood low enough to jump over; they now drop into the floor for the police.
static const g_FacGates[][E_FAC_GATE] =
{
    { FAC_TYPE_POLICE, 971, 0, 15.0, { 1589.053344, -1638.123168, 14.122960, 0.0, 0.0, 180.0 }, { 1599.053344, -1638.123168, 14.122960, 0.0, 0.0, 180.0 }, 2.0 },
    { FAC_TYPE_POLICE, 968, 0, 15.0, { 1544.700317, -1630.735717, 13.096980, -1.0, -91.0, 269.972869 }, { 1544.700317, -1630.735717, 12.924660, 0.0, 0.0, 270.972869 }, 0.1 },
    { FAC_TYPE_POLICE, 2412, MAP_INTERIOR_ID, 2.5, { 1795.321899, -15.746219, 999.549377, 0.0, 0.0, 0.0 }, { 1795.321899, -15.746219, 998.049377, 0.0, 0.0, 0.0 }, 2.0 },
    { FAC_TYPE_POLICE, 2412, MAP_INTERIOR_ID, 2.5, { 1790.687134, -29.302055, 999.549377, 0.0, 0.0, 90.0 }, { 1790.687134, -29.302055, 998.049377, 0.0, 0.0, 90.0 }, 2.0 },
    { FAC_TYPE_POLICE, 2412, MAP_INTERIOR_ID, 2.5, { 1793.962280, -16.175106, 999.549377, 0.0, 0.0, 180.0 }, { 1793.962280, -16.175106, 998.049377, 0.0, 0.0, 180.0 }, 2.0 },
    // The two gates of the army base, as the police reference mod has them.
    { FAC_TYPE_ARMY, 19912, 0, 20.0, { 2720.16040, -2399.64966, 15.26770, 0.0, 0.0, 90.0 }, { 2720.16040, -2389.71362, 15.26770, 0.0, 0.0, 90.0 }, 3.0 },
    { FAC_TYPE_ARMY, 19912, 0, 20.0, { 2720.20361, -2498.23486, 15.26770, 0.0, 0.0, 90.0 }, { 2720.20361, -2488.14697, 15.26770, 0.0, 0.0, 90.0 }, 3.0 },
    // The SAJ yard gates and the door inside its headquarters slide open, as in the reference mod the base is from.
    { FAC_TYPE_SAJ, 980, 0, 12.0, { 1534.64673, -1451.22241, 14.61310, 0.0, 0.0, 0.0 }, { 1545.44670, -1451.22241, 14.61310, 0.0, 0.0, 0.0 }, 2.0 },
    { FAC_TYPE_SAJ, 980, 0, 12.0, { 1465.96643, -1497.17493, 15.29460, 0.0, 0.0, 90.0 }, { 1465.96643, -1508.65490, 15.29460, 0.0, 0.0, 90.0 }, 2.0 },
    { FAC_TYPE_SAJ, 1495, MAP_INTERIOR_ID, 2.5, { 1443.41492, -1517.94666, -92.56380, 0.0, 0.0, 90.0 }, { 1443.41492, -1519.36670, -92.56380, 0.0, 0.0, 90.0 }, 2.0 },
    // The two gates of the news agency's yard sink into the ground, as in its reference mod.
    { FAC_TYPE_NEWS, 971, 0, 15.0, { 283.70001, -1542.90002, 27.10000, 0.0, 0.0, 325.0 }, { 283.70001, -1542.90002, 19.10000, 0.0, 0.0, 325.0 }, 2.0 },
    { FAC_TYPE_NEWS, 971, 0, 15.0, { 321.60001, -1488.80005, 27.00000, 0.0, 0.0, 325.0 }, { 321.60001, -1488.80005, 19.00000, 0.0, 0.0, 325.0 }, 2.0 }
};

#define FAC_LIFT_PICKUP         (1239)
#define FAC_LIFT_RADIUS         (1.5)
#define FAC_LIFT_NAME           (16)
// How far from an interior stop the building's door may be for the lift to use its world.
#define FAC_LIFT_DOOR_RANGE     (150.0)

enum E_FAC_LIFT_STOP
{
    E_FAC_TYPE:flType,
    flGroup,
    flName[FAC_LIFT_NAME],
    Float:flX,
    Float:flY,
    Float:flZ,
    Float:flA,
    // 0 outside; otherwise the interior, entered in flWorld or, when that is 0, in the world of the building's door.
    flInterior,
    flWorld,
    // Anyone may ride between public stops; the others are for the faction.
    bool:flPublic
}

// The news agency's game interior is reached only by its lift, so it has a world of its own below the door worlds.
#define FAC_NEWS_WORLD          (900)

// The lifts of the reference mods: the SAJ one between its roof, headquarters and garage, the news agency's between its roof,
// studio and parking, and the army's stairs to the helicopter deck. Stops are listed in the order the menu shows them.
// The news studio and parking are open to everyone, as its door was in the reference mod; its roof is for the agency.
static const g_FacLiftStops[][E_FAC_LIFT_STOP] =
{
    { FAC_TYPE_SAJ, 0, "Krov", 1495.4066, -1474.2238, 40.5234, 90.0, 0, 0, false },
    { FAC_TYPE_SAJ, 0, "Sediste SAJ", 1452.1956, -1514.7823, -91.5477, 90.0, MAP_INTERIOR_ID, 0, false },
    { FAC_TYPE_SAJ, 0, "Garaza", 1510.1560, -1480.5168, 9.5000, 270.0, 0, 0, false },
    { FAC_TYPE_NEWS, 1, "Krov", 322.6048, -1488.3707, 76.5391, 181.0, 0, 0, false },
    { FAC_TYPE_NEWS, 1, "Agencija", 390.4000, 173.7700, 1008.3800, 89.4, 3, FAC_NEWS_WORLD, true },
    { FAC_TYPE_NEWS, 1, "Parking", 312.8000, -1518.0400, 24.9219, 60.0, 0, 0, true },
    { FAC_TYPE_ARMY, 2, "Heliodrom", 2744.0020, -2381.2986, 17.3403, 87.4, 0, 0, false },
    { FAC_TYPE_ARMY, 2, "Baza", 2768.0564, -2376.6433, 13.6700, 3.0, 0, 0, false }
};

// What each lift is called by group: the army only climbs a few metres to its deck.
static const g_FacLiftKind[][] = { "Lift", "Lift", "Stepenice" };

#define FAC_LIFT_DOOR_LEFT      (18757)
#define FAC_LIFT_DOOR_RIGHT     (18756)
// How far from a stop a wall may be to take its lift doors, how far in front of the wall they stand,
// and how high above the stop, as in the elevator of the reference mod.
#define FAC_LIFT_WALL_RANGE     (3.0)
#define FAC_LIFT_DOOR_GAP       (0.15)
#define FAC_LIFT_DOOR_HEIGHT    (0.95)

enum E_FAC_LIFT_DOOR
{
    Float:fldX,
    Float:fldY,
    Float:fldZ,
    fldInterior,
    // Below 0 the doors go on the nearest wall; the SAJ headquarters is a map the server's collision does not know.
    Float:fldAngle
}

// Closed lift doors at the stops: the reference mods have only an icon there.
// The news stop stood a few metres out on the parking deck in the mod; it is moved to the wall of the building.
// The army climbs stairs to its deck, so it has none.
static const g_FacLiftDoors[][E_FAC_LIFT_DOOR] =
{
    { 1495.4066, -1474.2238, 40.5234, 0, -1.0 },
    { 1510.1560, -1480.5168, 9.5000, 0, -1.0 },
    { 1452.8000, -1514.7823, -91.5477, MAP_INTERIOR_ID, 180.0 },
    { 322.6048, -1488.3707, 76.5391, 0, -1.0 },
    { 312.8000, -1518.0400, 24.9219, 0, -1.0 }
};

// The stop a player opened the lift menu at, so the answer is checked against where they still stand.
static g_FacLiftFrom[MAX_PLAYERS] = { -1, ... };

static STREAMER_TAG_OBJECT:g_FacGateObject[sizeof(g_FacGates)];
static g_FacGateTimer[sizeof(g_FacGates)];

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
new g_FacMemberAction[MAX_PLAYERS];
new bool:g_FacSafeDeposit[MAX_PLAYERS];
// The faction slot whose safe the admin is moving with the mouse, -1 when none.
new g_FacSafeEdit[MAX_PLAYERS] = { -1, ... };

static stock bool:Fac_IsLegal(slot)
{
    return g_Factions[slot][fcType] <= FAC_TYPE_ARMY || g_Factions[slot][fcType] == FAC_TYPE_SAJ;
}

// The special unit works with the police: their gates open for it too.
static stock bool:Fac_TypeMatches(E_FAC_TYPE:wanted, E_FAC_TYPE:type)
{
    return type == wanted || (wanted == FAC_TYPE_POLICE && type == FAC_TYPE_SAJ);
}

// The legal factions and the taxi have a locker, duty and a uniform; the taxi gets no salary or radio.
static stock bool:Fac_HasDuty(slot)
{
    return Fac_IsLegal(slot) || g_Factions[slot][fcType] == FAC_TYPE_TAXI;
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
        "`color` INT NOT NULL, `budget` INT NOT NULL DEFAULT 0, `preset_done` TINYINT(1) NOT NULL DEFAULT 0" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    Fac_AddPointColumns();
    mysql_tquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `faction_vehicles` (" \
        "`id` INT UNSIGNED NOT NULL PRIMARY KEY, `faction_id` INT UNSIGNED NOT NULL, `model` SMALLINT UNSIGNED NOT NULL," \
        "`x` FLOAT NOT NULL, `y` FLOAT NOT NULL, `z` FLOAT NOT NULL, `a` FLOAT NOT NULL," \
        "`color1` SMALLINT NOT NULL DEFAULT 0, `color2` SMALLINT NOT NULL DEFAULT 0" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    // Colours are RGBA, which Pawn holds as signed; the first table kept them unsigned and lost every one above 0x7FFFFFFF.
    mysql_tquery(g_SQL, "ALTER TABLE `factions` MODIFY `color` INT NOT NULL");
    // Uniforms and rank names are fixed by the faction type; leaders no longer change them.
    mysql_tquery(g_SQL, "ALTER TABLE `factions` DROP COLUMN IF EXISTS `skins`");
    mysql_tquery(g_SQL, "ALTER TABLE `factions` DROP COLUMN IF EXISTS `ranks`");
    mysql_tquery(g_SQL, "ALTER TABLE `factions` ADD COLUMN IF NOT EXISTS `preset_done` TINYINT(1) NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `faction` INT UNSIGNED NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` ADD COLUMN IF NOT EXISTS `faction_rank` TINYINT UNSIGNED NOT NULL DEFAULT 0");
    mysql_tquery(g_SQL, "SELECT * FROM `factions` ORDER BY `id`", "OnFactionsLoaded");
    Fac_CreateGates();
    Fac_CreateLifts();
}

static stock Fac_AddPointColumns()
{
    new query[512], column[12];
    for (new E_FAC_POINT_KIND:kind; kind < E_FAC_POINT_KIND; kind++)
    {
        strcopy(column, g_FacPointColumn[kind]);
        mysql_format(g_SQL, query, sizeof(query),
            "ALTER TABLE `factions` ADD COLUMN IF NOT EXISTS `%s_set` TINYINT(1) NOT NULL DEFAULT 0, ADD COLUMN IF NOT EXISTS `%s_x` FLOAT NOT NULL DEFAULT 0," \
            "ADD COLUMN IF NOT EXISTS `%s_y` FLOAT NOT NULL DEFAULT 0, ADD COLUMN IF NOT EXISTS `%s_z` FLOAT NOT NULL DEFAULT 0," \
            "ADD COLUMN IF NOT EXISTS `%s_interior` INT NOT NULL DEFAULT 0, ADD COLUMN IF NOT EXISTS `%s_world` INT NOT NULL DEFAULT 0," \
            "ADD COLUMN IF NOT EXISTS `%s_a` FLOAT NOT NULL DEFAULT 0",
            column, column, column, column, column, column, column);
        mysql_tquery(g_SQL, query);
    }
}

static stock Fac_ResetPoints(slot)
{
    static const empty[E_FAC_POINT];
    for (new E_FAC_POINT_KIND:kind; kind < E_FAC_POINT_KIND; kind++)
    {
        g_FacPoint[slot][kind] = empty;
        g_FacPoint[slot][kind][fpPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
        g_FacPoint[slot][kind][fpLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
        g_FacPoint[slot][kind][fpObject] = STREAMER_TAG_OBJECT:INVALID_STREAMER_ID;
    }
}

static stock Fac_LoadPoints(row)
{
    new column[24];
    for (new E_FAC_POINT_KIND:kind; kind < E_FAC_POINT_KIND; kind++)
    {
        new set;
        format(column, sizeof(column), "%s_set", g_FacPointColumn[kind]);
        cache_get_value_name_int(row, column, set);
        g_FacPoint[row][kind][fpSet] = set != 0;
        format(column, sizeof(column), "%s_x", g_FacPointColumn[kind]);
        cache_get_value_name_float(row, column, g_FacPoint[row][kind][fpX]);
        format(column, sizeof(column), "%s_y", g_FacPointColumn[kind]);
        cache_get_value_name_float(row, column, g_FacPoint[row][kind][fpY]);
        format(column, sizeof(column), "%s_z", g_FacPointColumn[kind]);
        cache_get_value_name_float(row, column, g_FacPoint[row][kind][fpZ]);
        format(column, sizeof(column), "%s_a", g_FacPointColumn[kind]);
        cache_get_value_name_float(row, column, g_FacPoint[row][kind][fpA]);
        format(column, sizeof(column), "%s_interior", g_FacPointColumn[kind]);
        cache_get_value_name_int(row, column, g_FacPoint[row][kind][fpInterior]);
        format(column, sizeof(column), "%s_world", g_FacPointColumn[kind]);
        cache_get_value_name_int(row, column, g_FacPoint[row][kind][fpWorld]);
    }
}

forward OnFactionsLoaded();
public OnFactionsLoaded()
{
    new rows = cache_num_rows(), type, preset;
    if (rows == 0)
    {
        Fac_CreateDefaults();
    }
    for (new row = 0; row < rows && row < MAX_FACTIONS; row++)
    {
        g_Factions[row][fcUsed] = true;
        Fac_ResetPoints(row);
        cache_get_value_name_int(row, "id", g_Factions[row][fcDbId]);
        cache_get_value_name(row, "name", g_Factions[row][fcName], FAC_NAME_LENGTH + 1);
        cache_get_value_name_int(row, "type", type);
        g_Factions[row][fcType] = (type >= 0 && type < _:E_FAC_TYPE) ? (E_FAC_TYPE:type) : FAC_TYPE_GANG;
        cache_get_value_name_int(row, "color", g_Factions[row][fcColor]);
        cache_get_value_name_int(row, "budget", g_Factions[row][fcBudget]);
        cache_get_value_name_int(row, "preset_done", preset);
        g_Factions[row][fcPresetDone] = preset != 0;
        Fac_LoadPoints(row);
        if (g_Factions[row][fcColor] == 0)
        {
            g_Factions[row][fcColor] = g_FacDefaultColors[g_Factions[row][fcType]];
            Fac_Save(row);
        }
        Fac_RefreshPoints(row);
    }
    if (rows > 0)
    {
        printf("[FACTIONS] %d factions loaded.", min(rows, MAX_FACTIONS));
    }
    mysql_tquery(g_SQL, "SELECT `name` FROM `server_vars` WHERE `name` LIKE '%%_faction_v1'", "OnLaterFactionsChecked");
    mysql_tquery(g_SQL, "SELECT * FROM `faction_vehicles`", "OnFactionVehiclesLoaded");
    return 1;
}

enum E_FAC_LATER
{
    flVar[24],
    E_FAC_TYPE:flType,
    flName[FAC_NAME_LENGTH + 1]
}

// Factions added after the first ones were made: every server gets each once, the new ones too, with its preset vehicles.
// The names are the ones the reference mods use.
static const g_FacAddedLater[][E_FAC_LATER] =
{
    { "taxi_faction_v1", FAC_TYPE_TAXI, "Taxi" },
    { "saj_faction_v1", FAC_TYPE_SAJ, "SAJ" },
    { "news_faction_v1", FAC_TYPE_NEWS, "Novinarska agencija" },
    { "army_faction_v1", FAC_TYPE_ARMY, "Armija" }
};

// Answered before the vehicles are read, so the new factions get their preset vehicles with the others.
forward OnLaterFactionsChecked();
public OnLaterFactionsChecked()
{
    new name[32], query[128];
    for (new i = 0; i < sizeof(g_FacAddedLater); i++)
    {
        new bool:done;
        for (new row = 0; row < cache_num_rows(); row++)
        {
            cache_get_value_name(row, "name", name);
            if (!strcmp(name, g_FacAddedLater[i][flVar]))
            {
                done = true;
                break;
            }
        }
        if (done || Fac_Create(g_FacAddedLater[i][flType], g_FacAddedLater[i][flName], true) == -1)
        {
            continue;
        }
        mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `server_vars` (`name`, `value`) VALUES ('%e', 1)", g_FacAddedLater[i][flVar]);
        mysql_tquery(g_SQL, query);
        printf("[FACTIONS] Faction %s created.", g_FacAddedLater[i][flName]);
    }
    return 1;
}

stock Fac_RankTitle(slot, rank)
{
    new name[FAC_RANK_LENGTH + 1];
    strcopy(name, g_FacRankNames[g_Factions[slot][fcType]][clamp(rank, 1, FAC_RANKS) - 1]);
    return name;
}

static stock Fac_Save(slot)
{
    new query[512];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `factions` (`id`, `name`, `type`, `color`, `budget`, `preset_done`) VALUES (%d, '%e', %d, %d, %d, %d) ON DUPLICATE KEY UPDATE " \
        "`name` = VALUES(`name`), `type` = VALUES(`type`), `color` = VALUES(`color`), `budget` = VALUES(`budget`), `preset_done` = VALUES(`preset_done`)",
        g_Factions[slot][fcDbId], g_Factions[slot][fcName], _:g_Factions[slot][fcType], g_Factions[slot][fcColor], g_Factions[slot][fcBudget],
        g_Factions[slot][fcPresetDone] ? 1 : 0);
    mysql_tquery(g_SQL, query);
    new column[12];
    for (new E_FAC_POINT_KIND:kind; kind < E_FAC_POINT_KIND; kind++)
    {
        strcopy(column, g_FacPointColumn[kind]);
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `factions` SET `%s_set` = %d, `%s_x` = %f, `%s_y` = %f, `%s_z` = %f, `%s_a` = %f, `%s_interior` = %d, `%s_world` = %d WHERE `id` = %d",
            column, g_FacPoint[slot][kind][fpSet] ? 1 : 0, column, g_FacPoint[slot][kind][fpX], column, g_FacPoint[slot][kind][fpY],
            column, g_FacPoint[slot][kind][fpZ], column, g_FacPoint[slot][kind][fpA], column, g_FacPoint[slot][kind][fpInterior], column, g_FacPoint[slot][kind][fpWorld],
            g_Factions[slot][fcDbId]);
        mysql_tquery(g_SQL, query);
    }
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

// A new faction with its type's colour; -1 when the list is full. Only the default ones get the preset vehicles.
static stock Fac_Create(E_FAC_TYPE:type, const name[], bool:presets = false)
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
    g_Factions[slot][fcPresetDone] = !presets;
    Fac_ResetPoints(slot);
    Fac_Save(slot);
    return slot;
}

// The legal factions that already have their maps (police, hospital, city hall); admins add the rest in the game.
static stock Fac_CreateDefaults()
{
    Fac_Create(FAC_TYPE_POLICE, "LSPD", true);
    Fac_Create(FAC_TYPE_MEDIC, "Hitna pomoc", true);
    Fac_Create(FAC_TYPE_GOV, "Vlada", true);
    print("[FACTIONS] Default factions created: LSPD, Hitna pomoc, Vlada.");
}

static stock Fac_RefreshPoint(slot, E_FAC_POINT_KIND:kind)
{
    if (IsValidDynamicPickup(g_FacPoint[slot][kind][fpPickup])) DestroyDynamicPickup(g_FacPoint[slot][kind][fpPickup]);
    if (IsValidDynamic3DTextLabel(g_FacPoint[slot][kind][fpLabel])) DestroyDynamic3DTextLabel(g_FacPoint[slot][kind][fpLabel]);
    if (IsValidDynamicObject(g_FacPoint[slot][kind][fpObject])) DestroyDynamicObject(g_FacPoint[slot][kind][fpObject]);
    g_FacPoint[slot][kind][fpPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
    g_FacPoint[slot][kind][fpLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
    g_FacPoint[slot][kind][fpObject] = STREAMER_TAG_OBJECT:INVALID_STREAMER_ID;
    if (!g_Factions[slot][fcUsed] || !g_FacPoint[slot][kind][fpSet])
    {
        return;
    }
    new text[96], Float:x = g_FacPoint[slot][kind][fpX], Float:y = g_FacPoint[slot][kind][fpY], Float:z = g_FacPoint[slot][kind][fpZ],
        world = g_FacPoint[slot][kind][fpWorld], interior = g_FacPoint[slot][kind][fpInterior];
    if (kind == FAC_POINT_LOCKER)
    {
        new E_FAC_TYPE:type = g_Factions[slot][fcType];
        format(text, sizeof(text), "Ormaric - %s\n" C_WHITE "%s", g_Factions[slot][fcName],
            type == FAC_TYPE_POLICE || type == FAC_TYPE_SAJ || type == FAC_TYPE_ARMY ? ("/duty    /pdoprema") : (Fac_HasDuty(slot) ? ("/duty") : ("/frakcija")));
        g_FacPoint[slot][kind][fpPickup] = CreateDynamicPickup(FAC_LOCKER_PICKUP, 1, x, y, z, world, interior);
        z += 0.6;
    }
    else
    {
        // The safe is the object itself standing on the floor, as in houses; its spot is the object's origin.
        format(text, sizeof(text), "Sef - %s\n" C_WHITE "/fsef ili F", g_Factions[slot][fcName]);
        g_FacPoint[slot][kind][fpObject] = CreateDynamicObject(FAC_SAFE_MODEL, x, y, z, 0.0, 0.0, g_FacPoint[slot][kind][fpA], world, interior);
        z += 1.4;
    }
    g_FacPoint[slot][kind][fpLabel] = CreateDynamic3DTextLabel(text, g_Factions[slot][fcColor], x, y, z, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, world, interior);
}

static stock Fac_RefreshPoints(slot)
{
    for (new E_FAC_POINT_KIND:kind; kind < E_FAC_POINT_KIND; kind++)
    {
        Fac_RefreshPoint(slot, kind);
    }
}

static stock bool:Fac_IsNearPoint(playerid, slot, E_FAC_POINT_KIND:kind, Float:radius)
{
    return g_FacPoint[slot][kind][fpSet] && GetPlayerInterior(playerid) == g_FacPoint[slot][kind][fpInterior]
        && GetPlayerVirtualWorld(playerid) == g_FacPoint[slot][kind][fpWorld]
        && IsPlayerInRangeOfPoint(playerid, radius, g_FacPoint[slot][kind][fpX], g_FacPoint[slot][kind][fpY], g_FacPoint[slot][kind][fpZ]);
}

static stock bool:Fac_IsAtPoint(playerid, slot, E_FAC_POINT_KIND:kind)
{
    return Fac_IsNearPoint(playerid, slot, kind, FAC_POINT_RADIUS);
}

stock bool:Fac_IsAtLocker(playerid)
{
    new slot = Fac_Of(playerid);
    return slot != -1 && Fac_IsAtPoint(playerid, slot, FAC_POINT_LOCKER);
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
    Fac_AddPresetVehicles();
    return 1;
}

// Runs after the saved vehicles are spawned, so the new DB ids do not clash with theirs.
static stock Fac_AddPresetVehicles()
{
    new added;
    for (new slot = 0; slot < MAX_FACTIONS; slot++)
    {
        if (!g_Factions[slot][fcUsed] || g_Factions[slot][fcPresetDone])
        {
            continue;
        }
        for (new i = 0; i < sizeof(g_FacPresetVehicles); i++)
        {
            if (g_FacPresetVehicles[i][fpvType] == g_Factions[slot][fcType]
                && Fac_AddVehicle(slot, g_FacPresetVehicles[i][fpvModel], g_FacPresetVehicles[i][fpvX], g_FacPresetVehicles[i][fpvY], g_FacPresetVehicles[i][fpvZ],
                g_FacPresetVehicles[i][fpvA], g_FacPresetVehicles[i][fpvColor1], g_FacPresetVehicles[i][fpvColor2]) != INVALID_VEHICLE_ID)
            {
                added++;
            }
        }
        g_Factions[slot][fcPresetDone] = true;
        Fac_Save(slot);
    }
    if (added > 0)
    {
        printf("[FACTIONS] %d preset faction vehicles added.", added);
    }
}

// A new faction vehicle, spawned and saved; INVALID_VEHICLE_ID when the server has no room.
static stock Fac_AddVehicle(slot, model, Float:x, Float:y, Float:z, Float:a, color1, color2)
{
    new vdbid = Utils_FreeDbId("Fac_FindVehicleByDbId"), vehicleid = Fac_SpawnVehicle(vdbid, slot, model, x, y, z, a, color1, color2);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        return INVALID_VEHICLE_ID;
    }
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `faction_vehicles` (`id`, `faction_id`, `model`, `x`, `y`, `z`, `a`, `color1`, `color2`) VALUES (%d, %d, %d, %f, %f, %f, %f, %d, %d)",
        vdbid, g_Factions[slot][fcDbId], model, x, y, z, a, color1, color2);
    mysql_tquery(g_SQL, query);
    return vehicleid;
}

// The vehicle's current spot and colours become the ones it respawns with, after a restart too.
static stock Fac_SaveVehicleSpawn(vehicleid, color1, color2)
{
    new Float:x, Float:y, Float:z, Float:a, query[200];
    GetVehiclePos(vehicleid, x, y, z);
    GetVehicleZAngle(vehicleid, a);
    SetVehicleSpawnInfo(vehicleid, GetVehicleModel(vehicleid), x, y, z, a, color1, color2);
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `faction_vehicles` SET `x` = %f, `y` = %f, `z` = %f, `a` = %f, `color1` = %d, `color2` = %d WHERE `id` = %d",
        x, y, z, a, color1, color2, g_FacVehicleDbId[vehicleid]);
    mysql_tquery(g_SQL, query);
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

stock Fac_LabelVehicle(vehicleid)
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
    g_FacSafeEdit[playerid] = -1;
    Taxi_OnPlayerConnect(playerid);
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
    Taxi_EndShift(playerid);
    Taxi_EndRide(playerid);
}

stock Fac_OnPlayerDeath(playerid)
{
    Fac_EndDuty(playerid);
    Taxi_EndShift(playerid);
    Taxi_EndRide(playerid);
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
    new skin = g_FacDefaultSkins[g_Factions[slot][fcType]][g_Player[playerid][pGender] == GENDER_FEMALE ? FAC_RANKS : g_PlayerFacRank[playerid] - 1];
    return skin > 0 ? skin : -1;
}

// The name colour, also in the TAB list: the faction's on duty, white otherwise.
stock Fac_NameColor(playerid)
{
    new slot = Fac_Of(playerid);
    return g_FacDuty[playerid] && slot != -1 ? g_Factions[slot][fcColor] : COLOR_PLAYER_NAME;
}

stock bool:Fac_IsVehicle(vehicleid)
{
    return vehicleid > 0 && vehicleid < MAX_VEHICLES && g_FacVehicle[vehicleid] != -1;
}

// Members drive their faction's vehicles on duty or off; admins on duty move them.
stock bool:Fac_HasVehicleKey(playerid, vehicleid)
{
    new slot = g_FacVehicle[vehicleid];
    return slot != -1 && (g_PlayerFac[playerid] == g_Factions[slot][fcDbId] || Staff_IsAdminOnDuty(playerid));
}

static stock Fac_RankName(playerid)
{
    new slot = Fac_Of(playerid), name[FAC_RANK_LENGTH + 1];
    if (slot != -1)
    {
        strcopy(name, Fac_RankTitle(slot, g_PlayerFacRank[playerid]));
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
    Police_OnDutyEnd(playerid);
    g_FacDutySeconds[playerid] += gettime() - g_FacDutySince[playerid];
    g_FacDuty[playerid] = false;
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
        Taxi_EndShift(playerid);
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
    if (!City_Spend(pay))
    {
        SendClientMessage(playerid, COLOR_WHITE, "Plata frakcije ($%d): " C_RED "gradska kasa nema dovoljno novca" C_WHITE " ($%d), plata nije isplacena.", pay, City_Budget());
        return;
    }
    format(reason, sizeof(reason), "plata frakcije %s", g_Factions[slot][fcName]);
    Money_PayToBank(playerid, pay, reason);
    SendClientMessage(playerid, COLOR_WHITE, "Plata frakcije (%s, %s): " C_GREEN "$%d" C_WHITE " (na duznosti %d min).", g_Factions[slot][fcName], Fac_RankName(playerid), pay, seconds / 60);
}

stock Fac_OnPlayerStateChange(playerid, PLAYER_STATE:newstate)
{
    Taxi_OnPlayerStateChange(playerid, newstate);
    new vehicleid = GetPlayerVehicleID(playerid);
    if (newstate != PLAYER_STATE_DRIVER || !Fac_IsVehicle(vehicleid) || Fac_HasVehicleKey(playerid, vehicleid))
    {
        return;
    }
    RemovePlayerFromVehicle(playerid);
    Msg_Error(playerid, "Ovo vozilo voze samo clanovi frakcije %s.", g_Factions[g_FacVehicle[vehicleid]][fcName]);
}

// F at a faction vehicle with someone at the wheel pulls them out: a taxi driver lost the shift that way to the passenger
// who called him. The attempt is stopped where the player stands; passengers get in with G.
stock Fac_OnPlayerEnterVehicle(playerid, vehicleid, bool:ispassenger)
{
    if (ispassenger || !Fac_IsVehicle(vehicleid))
    {
        return;
    }
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (i != playerid && IsPlayerConnected(i) && GetPlayerVehicleID(i) == vehicleid && GetPlayerState(i) == PLAYER_STATE_DRIVER)
        {
            new Float:x, Float:y, Float:z;
            GetPlayerPos(playerid, x, y, z);
            AC_SetPlayerPos(playerid, x, y, z);
            Msg_Info(playerid, "Za volanom vec neko sedi; kao putnik ulazite sa G.");
            return;
        }
    }
}

// Service vehicles come back with a full tank; gangs and mafias fill theirs at the pump, as in the reference mods.
stock Fac_OnVehicleSpawn(vehicleid)
{
    if (g_FacVehicle[vehicleid] != -1 && Fac_HasDuty(g_FacVehicle[vehicleid]))
    {
        Fuel_Set(vehicleid, float(Fuel_TankSize(GetVehicleModel(vehicleid))));
    }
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

static stock Fac_ShowMenu(playerid)
{
    new slot = Fac_Of(playerid), body[128], count;
    if (slot == -1)
    {
        Msg_Error(playerid, "Niste u frakciji.");
        return;
    }
    strcat(body, "Informacije\n");
    g_FacMenuRows[playerid][E_FAC_ROW:count++] = FAC_ROW_INFO;
    strcat(body, "Clanovi\n");
    g_FacMenuRows[playerid][E_FAC_ROW:count++] = FAC_ROW_MEMBERS;
    if (!Fac_IsLeader(playerid))
    {
        strcat(body, C_RED "Napusti frakciju\n");
        g_FacMenuRows[playerid][E_FAC_ROW:count] = FAC_ROW_LEAVE;
    }
    ShowPlayerDialog(playerid, DIALOG_FAC_MENU, DIALOG_STYLE_LIST, g_Factions[slot][fcName], body, "Izaberi", "Zatvori");
}

static stock Fac_PointStatus(slot, E_FAC_POINT_KIND:kind)
{
    new text[32];
    strcopy(text, g_FacPoint[slot][kind][fpSet] ? ("postavljen") : ("nije postavljen (admin)"));
    return text;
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
    format(text, sizeof(text), "Frakcija: %s (%s)\nRank: %d - %s\nPlata: %s\nNa duznosti: %s, %d min od poslednje plate\nOrmaric: %s\nSef: %s, u njemu $%d",
        g_Factions[slot][fcName], g_FacTypeNames[g_Factions[slot][fcType]], g_PlayerFacRank[playerid], Fac_RankName(playerid), pay,
        g_FacDuty[playerid] ? ("da") : ("ne"), Fac_DutySeconds(playerid) / 60, Fac_PointStatus(slot, FAC_POINT_LOCKER),
        Fac_PointStatus(slot, FAC_POINT_SAFE), g_Factions[slot][fcBudget]);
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
        format(line, sizeof(line), "%s\t%d - %s\t%s\n", name, rank, Fac_RankTitle(slot, rank),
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

// Every member sees the money and leaves some; only the leader takes it, as in the reference mods.
static stock Fac_ShowSafe(playerid, slot)
{
    new title[48];
    format(title, sizeof(title), "Sef - %s: $%d", g_Factions[slot][fcName], g_Factions[slot][fcBudget]);
    ShowPlayerDialog(playerid, DIALOG_FAC_SAFE, DIALOG_STYLE_LIST, title, Fac_IsLeader(playerid) ? ("Ostavi novac\nUzmi novac") : ("Ostavi novac"), "Izaberi", "Zatvori");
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
        Msg_Info(targetid, "Lider %s vam je dao rank %d: %s.", Account_Name(playerid), rank, Fac_RankTitle(slot, rank));
    }
    Msg_Success(playerid, "%s je sada rank %d: %s.", name, rank, Fac_RankTitle(slot, rank));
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
            g_FacMemberAction[playerid] = listitem;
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
        case DIALOG_FAC_LIFT:
        {
            new from = g_FacLiftFrom[playerid];
            g_FacLiftFrom[playerid] = -1;
            if (!response || from == -1 || Fac_FindLiftStop(playerid) != from)
            {
                return true;
            }
            new stop = Fac_LiftStopAt(playerid, from, listitem);
            if (stop != -1)
            {
                Fac_RideLift(playerid, stop);
            }
        }
        case DIALOG_FAC_SAFE:
        {
            if (!response || slot == -1 || !Fac_IsAtPoint(playerid, slot, FAC_POINT_SAFE))
            {
                return true;
            }
            if (listitem == 1 && !Fac_IsLeader(playerid))
            {
                return true;
            }
            g_FacSafeDeposit[playerid] = listitem == 0;
            ShowPlayerDialog(playerid, DIALOG_FAC_SAFE_INPUT, DIALOG_STYLE_INPUT, "Sef", listitem == 0 ? ("Koliko ostavljate (gotovina):") : ("Koliko uzimate:"),
                "U redu", "Nazad");
        }
        case DIALOG_FAC_SAFE_INPUT:
        {
            if (slot == -1 || !Fac_IsAtPoint(playerid, slot, FAC_POINT_SAFE))
            {
                return true;
            }
            if (response)
            {
                Fac_MoveSafeMoney(playerid, slot, strval(inputtext));
            }
            Fac_ShowSafe(playerid, slot);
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
    if (g_FacMemberAction[playerid] == 0)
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

// A new type or colour shows at once on the members who are on duty (uniform and name colour).
static stock Fac_RefreshLooks(slot)
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i) && g_FacDuty[i] && g_PlayerFac[i] == g_Factions[slot][fcDbId])
        {
            Staff_UpdateLook(i);
        }
    }
}

// Every move is told to the whole faction, so the members see what the leader takes.
static stock Fac_MoveSafeMoney(playerid, slot, amount)
{
    if (amount < 1)
    {
        Msg_Error(playerid, "Unesite iznos veci od 0.");
        return;
    }
    new reason[48], message[144];
    format(reason, sizeof(reason), "sef frakcije %s", g_Factions[slot][fcName]);
    if (g_FacSafeDeposit[playerid])
    {
        if (g_Factions[slot][fcBudget] + amount > FAC_BUDGET_MAX)
        {
            Msg_Error(playerid, "U sefu moze biti najvise $%d.", FAC_BUDGET_MAX);
            return;
        }
        if (!Money_Take(playerid, amount, reason))
        {
            return;
        }
        g_Factions[slot][fcBudget] += amount;
        format(message, sizeof(message), "[Sef] %s je ostavio $%d. U sefu: $%d", Account_Name(playerid), amount, g_Factions[slot][fcBudget]);
    }
    else
    {
        if (!Fac_IsLeader(playerid))
        {
            return;
        }
        if (amount > g_Factions[slot][fcBudget])
        {
            Msg_Error(playerid, "U sefu ima samo $%d.", g_Factions[slot][fcBudget]);
            return;
        }
        g_Factions[slot][fcBudget] -= amount;
        Money_GiveCash(playerid, amount, reason);
        format(message, sizeof(message), "[Sef] Lider %s je uzeo $%d. U sefu: $%d", Account_Name(playerid), amount, g_Factions[slot][fcBudget]);
    }
    Fac_Save(slot);
    Account_Save(playerid);
    Fac_SendToMembers(slot, g_Factions[slot][fcColor], message);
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
    format(message, sizeof(message), "[%s] %s je novi clan (rank 1: %s).", g_Factions[slot][fcName], Account_Name(playerid), Fac_RankTitle(slot, 1));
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
    if (slot == -1 || !Fac_HasDuty(slot))
    {
        Msg_Error(playerid, "Duznost imaju clanovi legalnih frakcija i taksija.");
        return 1;
    }
    if (!Fac_IsAtPoint(playerid, slot, FAC_POINT_LOCKER))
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

cmd:fsef(playerid, params[])
{
    new slot = Fac_Of(playerid);
    if (slot == -1)
    {
        Msg_Error(playerid, "Niste u frakciji.");
        return 1;
    }
    if (!Fac_IsAtPoint(playerid, slot, FAC_POINT_SAFE))
    {
        Msg_Error(playerid, "Sef vase frakcije je u sedistu (postavlja ga admin).");
        return 1;
    }
    Fac_ShowSafe(playerid, slot);
    return 1;
}

static stock Fac_CreateGates()
{
    for (new i = 0; i < sizeof(g_FacGates); i++)
    {
        g_FacGateObject[i] = CreateDynamicObject(g_FacGates[i][fgModel], g_FacGates[i][fgClosed][0], g_FacGates[i][fgClosed][1], g_FacGates[i][fgClosed][2],
            g_FacGates[i][fgClosed][3], g_FacGates[i][fgClosed][4], g_FacGates[i][fgClosed][5],
            g_FacGates[i][fgInterior] == 0 ? 0 : -1, g_FacGates[i][fgInterior], -1, 300.0, 300.0);
        // The interior leaves keep the texture they had in the map.
        if (g_FacGates[i][fgModel] == 2412)
        {
            SetDynamicObjectMaterial(g_FacGateObject[i], 0, 4829, "airport_las", "liftdoorsac256", -1);
        }
    }
}

static stock bool:Fac_CanOpenGate(playerid, gate)
{
    new slot = Fac_Of(playerid), interior = g_FacGates[gate][fgInterior];
    if (!Staff_IsAdminOnDuty(playerid) && (slot == -1 || !Fac_TypeMatches(g_FacGates[gate][fgType], g_Factions[slot][fcType])))
    {
        return false;
    }
    return GetPlayerInterior(playerid) == interior && (interior != 0 || GetPlayerVirtualWorld(playerid) == 0)
        && IsPlayerInRangeOfPoint(playerid, g_FacGates[gate][fgRange], g_FacGates[gate][fgClosed][0], g_FacGates[gate][fgClosed][1], g_FacGates[gate][fgClosed][2]);
}

static stock Fac_MoveGate(gate, bool:open)
{
    new Float:pos[6];
    for (new i = 0; i < 6; i++)
    {
        pos[i] = open ? g_FacGates[gate][fgOpen][i] : g_FacGates[gate][fgClosed][i];
    }
    MoveDynamicObject(g_FacGateObject[gate], pos[0], pos[1], pos[2], g_FacGates[gate][fgSpeed], pos[3], pos[4], pos[5]);
}

// A gate opened again while open just stays open longer.
static stock bool:Fac_OpenGate(gate)
{
    new bool:was_open = g_FacGateTimer[gate] != 0;
    if (was_open)
    {
        KillTimer(g_FacGateTimer[gate]);
    }
    else
    {
        Fac_MoveGate(gate, true);
    }
    g_FacGateTimer[gate] = SetTimerEx("Fac_CloseGate", FAC_GATE_OPEN_MS, false, "d", gate);
    return !was_open;
}

forward Fac_CloseGate(gate);
public Fac_CloseGate(gate)
{
    g_FacGateTimer[gate] = 0;
    Fac_MoveGate(gate, false);
    return 1;
}

static stock Fac_CreateLifts()
{
    new text[64];
    for (new i = 0; i < sizeof(g_FacLiftStops); i++)
    {
        // Inside, the map stands in every world, and so does the lift.
        new interior = g_FacLiftStops[i][flInterior], world = interior == 0 ? 0 : (g_FacLiftStops[i][flWorld] != 0 ? g_FacLiftStops[i][flWorld] : -1);
        CreateDynamicPickup(FAC_LIFT_PICKUP, 1, g_FacLiftStops[i][flX], g_FacLiftStops[i][flY], g_FacLiftStops[i][flZ], world, interior);
        format(text, sizeof(text), "%s - %s\n" C_GREY "F ili /lift", g_FacLiftKind[g_FacLiftStops[i][flGroup]], g_FacLiftStops[i][flName]);
        CreateDynamic3DTextLabel(text, COLOR_WHITE, g_FacLiftStops[i][flX], g_FacLiftStops[i][flY], g_FacLiftStops[i][flZ] + 0.6,
            DOOR_LABEL_DISTANCE, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, world, interior);
    }
    for (new i = 0; i < sizeof(g_FacLiftDoors); i++)
    {
        new Float:x = g_FacLiftDoors[i][fldX], Float:y = g_FacLiftDoors[i][fldY], Float:z = g_FacLiftDoors[i][fldZ], Float:angle = g_FacLiftDoors[i][fldAngle];
        if (angle < 0.0)
        {
            new Float:wx, Float:wy, Float:heading;
            if (!Collision_NearestWall(x, y, z, FAC_LIFT_WALL_RANGE, wx, wy, heading))
            {
                printf("[FACTIONS] No wall near lift door %d (%.1f, %.1f), left without doors.", i, x, y);
                continue;
            }
            // Back off the wall towards the stop, with the doors across the way to it.
            x = wx + FAC_LIFT_DOOR_GAP * floatsin(heading, degrees);
            y = wy - FAC_LIFT_DOOR_GAP * floatcos(heading, degrees);
            angle = heading - 90.0;
        }
        new interior = g_FacLiftDoors[i][fldInterior], world = interior == 0 ? 0 : -1;
        CreateDynamicObject(FAC_LIFT_DOOR_LEFT, x, y, z + FAC_LIFT_DOOR_HEIGHT, 0.0, 0.0, angle, world, interior);
        CreateDynamicObject(FAC_LIFT_DOOR_RIGHT, x, y, z + FAC_LIFT_DOOR_HEIGHT, 0.0, 0.0, angle, world, interior);
    }
}

static stock Fac_FindLiftStop(playerid)
{
    new interior = GetPlayerInterior(playerid), world = GetPlayerVirtualWorld(playerid);
    for (new i = 0; i < sizeof(g_FacLiftStops); i++)
    {
        if (g_FacLiftStops[i][flInterior] == interior && (interior == 0 ? world == 0 : (g_FacLiftStops[i][flWorld] == 0 || g_FacLiftStops[i][flWorld] == world))
            && IsPlayerInRangeOfPoint(playerid, FAC_LIFT_RADIUS, g_FacLiftStops[i][flX], g_FacLiftStops[i][flY], g_FacLiftStops[i][flZ]))
        {
            return i;
        }
    }
    return -1;
}

// The lowest stop outside, where anyone left on a roof may still go down to.
static stock Fac_LiftGround(group)
{
    new ground = -1;
    for (new i = 0; i < sizeof(g_FacLiftStops); i++)
    {
        if (g_FacLiftStops[i][flGroup] == group && g_FacLiftStops[i][flInterior] == 0 && (ground == -1 || g_FacLiftStops[i][flZ] < g_FacLiftStops[ground][flZ]))
        {
            ground = i;
        }
    }
    return ground;
}

static stock bool:Fac_IsLiftMember(playerid, stop)
{
    new slot = Fac_Of(playerid);
    return Staff_IsAdminOnDuty(playerid) || (slot != -1 && g_Factions[slot][fcType] == g_FacLiftStops[stop][flType]);
}

// Members ride anywhere; others between the public stops, and down to the ground from a roof they were left on.
static stock bool:Fac_CanRideTo(playerid, from, to)
{
    if (Fac_IsLiftMember(playerid, from) || g_FacLiftStops[to][flPublic])
    {
        return true;
    }
    return g_FacLiftStops[from][flInterior] == 0 && to == Fac_LiftGround(g_FacLiftStops[from][flGroup]);
}

// The n-th stop the player may ride to from this one, in the order of the menu; -1 past the end.
static stock Fac_LiftStopAt(playerid, from, index)
{
    for (new i = 0; i < sizeof(g_FacLiftStops); i++)
    {
        if (i != from && g_FacLiftStops[i][flGroup] == g_FacLiftStops[from][flGroup] && Fac_CanRideTo(playerid, from, i) && index-- == 0)
        {
            return i;
        }
    }
    return -1;
}

static stock Fac_RideLift(playerid, stop)
{
    new interior = g_FacLiftStops[stop][flInterior], world = g_FacLiftStops[stop][flWorld];
    if (interior != 0 && world == 0)
    {
        world = Door_WorldNearInside(interior, g_FacLiftStops[stop][flX], g_FacLiftStops[stop][flY], g_FacLiftStops[stop][flZ], FAC_LIFT_DOOR_RANGE);
        if (world == -1)
        {
            Msg_Error(playerid, "Zgrada jos nema ulaz, pa lift ne ide unutra (vrata postavlja admin).");
            return;
        }
    }
    if (!Door_CanUse(playerid))
    {
        return;
    }
    g_DoorLastUse[playerid] = GetTickCount();
    Utils_MoveInto(playerid, g_FacLiftStops[stop][flX], g_FacLiftStops[stop][flY], g_FacLiftStops[stop][flZ], g_FacLiftStops[stop][flA], interior, world);
    Msg_Info(playerid, "%s: %s.", g_FacLiftKind[g_FacLiftStops[stop][flGroup]], g_FacLiftStops[stop][flName]);
}

// True when the player stands at a lift, whether or not they may ride it.
static stock bool:Fac_UseLift(playerid)
{
    new from = Fac_FindLiftStop(playerid);
    if (from == -1)
    {
        return false;
    }
    new first = Fac_LiftStopAt(playerid, from, 0);
    if (first == -1)
    {
        Msg_Error(playerid, "Lift koriste samo clanovi frakcije.");
        return true;
    }
    if (Fac_LiftStopAt(playerid, from, 1) == -1)
    {
        Fac_RideLift(playerid, first);
        return true;
    }
    new list[64];
    for (new index = 0, stop; (stop = Fac_LiftStopAt(playerid, from, index)) != -1; index++)
    {
        strcat(list, g_FacLiftStops[stop][flName]);
        strcat(list, "\n");
    }
    g_FacLiftFrom[playerid] = from;
    ShowPlayerDialog(playerid, DIALOG_FAC_LIFT, DIALOG_STYLE_LIST, g_FacLiftKind[g_FacLiftStops[from][flGroup]], list, "Idi", "Zatvori");
    return true;
}

// Every gate in reach opens, so both turnstile leaves side by side go down together.
static stock bool:Fac_UseGate(playerid)
{
    new bool:found, bool:opened;
    for (new i = 0; i < sizeof(g_FacGates); i++)
    {
        if (Fac_CanOpenGate(playerid, i))
        {
            found = true;
            if (Fac_OpenGate(i))
            {
                opened = true;
            }
        }
    }
    if (opened)
    {
        Chat_Action(playerid, "pritiska daljinski i kapija se otvara.");
    }
    return found;
}

// F at a lift, next to the faction's safe or a gate, when no door, house or business took it.
stock bool:Fac_TryUse(playerid)
{
    if (Fac_UseLift(playerid))
    {
        return true;
    }
    new slot = Fac_Of(playerid);
    if (slot != -1 && Fac_IsAtPoint(playerid, slot, FAC_POINT_SAFE))
    {
        Fac_ShowSafe(playerid, slot);
        return true;
    }
    return Fac_UseGate(playerid);
}

// The horn opens the gate from the driver's seat, as in the reference mods.
stock Fac_OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if ((newkeys & KEY_CROUCH) && !(oldkeys & KEY_CROUCH) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {
        Fac_UseGate(playerid);
    }
}

cmd:kapija(playerid, params[])
{
    if (!Fac_UseGate(playerid))
    {
        Msg_Error(playerid, "U blizini nema kapije vase frakcije.");
    }
    return 1;
}

cmd:lift(playerid, params[])
{
    if (!Fac_UseLift(playerid))
    {
        Msg_Error(playerid, "Niste kod lifta.");
    }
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
    { ADMIN_LEVEL_HEAD, "Tip", "izmenifrakciju %s tip", "Tip 1-9 (spisak tipova: /napravifrakciju bez imena)" },
    { ADMIN_LEVEL_HEAD, "Boja", "izmenifrakciju %s boja", "Boja u obliku RRGGBB (npr. 2641FE):" },
    { ADMIN_LEVEL_HEAD, "Ormaric ovde (gde stojite)", "izmenifrakciju %s ormaric", "" },
    { ADMIN_LEVEL_HEAD, "Idi do ormarica", "izmenifrakciju %s idi", "" },
    { ADMIN_LEVEL_HEAD, "Sef ispred vas (postavi ili pomeri)", "izmenifrakciju %s sef", "" },
    { ADMIN_LEVEL_HEAD, "Idi do sefa", "izmenifrakciju %s idisef", "" },
    { ADMIN_LEVEL_HEAD, "Novac u sefu (postavi iznos)", "izmenifrakciju %s budzet", "Novi iznos u sefu:" },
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
        Msg_Usage(playerid, "/napravifrakciju [tip 1-9] [ime] (1 policija, 2 hitna, 3 vlada, 4 novinari, 5 vojska, 6 banda, 7 mafija, 8 taksi, 9 SAJ)");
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
            Taxi_EndShift(i);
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
    Fac_RefreshPoints(slot);
}

static stock Fac_SetPointHere(playerid, slot, E_FAC_POINT_KIND:kind)
{
    if (kind == FAC_POINT_SAFE)
    {
        Place_InFront(playerid, FAC_SAFE_MODEL, g_FacPoint[slot][kind][fpX], g_FacPoint[slot][kind][fpY], g_FacPoint[slot][kind][fpZ], g_FacPoint[slot][kind][fpA]);
        g_FacPoint[slot][kind][fpZ] = Fac_SafeFloorZ(playerid, g_FacPoint[slot][kind][fpX], g_FacPoint[slot][kind][fpY], g_FacPoint[slot][kind][fpZ]);
    }
    else
    {
        GetPlayerPos(playerid, g_FacPoint[slot][kind][fpX], g_FacPoint[slot][kind][fpY], g_FacPoint[slot][kind][fpZ]);
    }
    g_FacPoint[slot][kind][fpInterior] = GetPlayerInterior(playerid);
    g_FacPoint[slot][kind][fpWorld] = GetPlayerVirtualWorld(playerid);
    g_FacPoint[slot][kind][fpSet] = true;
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
    new details[96], number = strval(value), bool:edit_safe;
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
            if (Account_IsLoggedIn(i) && g_PlayerFac[i] == dbid && !Fac_HasDuty(slot))
            {
                Fac_EndDuty(i);
            }
            if (Account_IsLoggedIn(i) && g_PlayerFac[i] == dbid && g_Factions[slot][fcType] != FAC_TYPE_TAXI)
            {
                Taxi_EndShift(i);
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
        Fac_SetPointHere(playerid, slot, FAC_POINT_LOCKER);
        format(details, sizeof(details), "frakcija %d: ormaric postavljen", dbid);
    }
    else if (!strcmp(option, "sef", true))
    {
        // A safe nearby is moved with the mouse; one far away or not yet placed first comes in front of the admin.
        if (Fac_StartSafeEdit(playerid, slot))
        {
            return 1;
        }
        Fac_SetPointHere(playerid, slot, FAC_POINT_SAFE);
        edit_safe = true;
        format(details, sizeof(details), "frakcija %d: sef postavljen", dbid);
    }
    else if (!strcmp(option, "idi", true) || !strcmp(option, "idisef", true))
    {
        new E_FAC_POINT_KIND:kind = strlen(option) > 3 ? FAC_POINT_SAFE : FAC_POINT_LOCKER;
        if (!g_FacPoint[slot][kind][fpSet])
        {
            Msg_Error(playerid, "%s nije postavljen.", kind == FAC_POINT_SAFE ? ("Sef") : ("Ormaric"));
            return 1;
        }
        Staff_TeleportTo(playerid, g_FacPoint[slot][kind][fpX], g_FacPoint[slot][kind][fpY], g_FacPoint[slot][kind][fpZ], g_FacPoint[slot][kind][fpInterior],
            g_FacPoint[slot][kind][fpWorld]);
        return 1;
    }
    else if (!strcmp(option, "budzet", true))
    {
        if (isnull(value) || number < 0 || number > FAC_BUDGET_MAX)
        {
            Msg_Error(playerid, "U sefu moze biti od 0 do $%d.", FAC_BUDGET_MAX);
            return 1;
        }
        g_Factions[slot][fcBudget] = number;
        format(details, sizeof(details), "frakcija %d: u sefu $%d", dbid, number);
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
    Fac_RefreshPoints(slot);
    Fac_RefreshLooks(slot);
    for (new v = 1; v < MAX_VEHICLES; v++)
    {
        if (g_FacVehicle[v] == slot)
        {
            Fac_LabelVehicle(v);
        }
    }
    Staff_Log(playerid, "faction", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Izmenjena je %s.", details);
    if (edit_safe)
    {
        Fac_StartSafeEdit(playerid, slot);
    }
    return 1;
}

stock bool:Fac_StartSafeEdit(playerid, slot)
{
    new STREAMER_TAG_OBJECT:object = g_FacPoint[slot][FAC_POINT_SAFE][fpObject];
    if (!IsValidDynamicObject(object) || !Fac_IsNearPoint(playerid, slot, FAC_POINT_SAFE, 15.0))
    {
        return false;
    }
    Place_Stop(playerid);
    g_FacSafeEdit[playerid] = slot;
    // A just-made object reaches the client only on the next streamer pass, and the arrows need it there.
    Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
    EditDynamicObject(playerid, object);
    Msg_Info(playerid, "Pomerajte sef strelicama (mis); sam legne na pod. Disketa cuva, ESC ga ostavlja gde je bio.");
    return true;
}

// The map's own objects are not in the collision data, so a floor found far from the admin's feet is the GTA world
// under the map; then the safe stands at the admin's feet. The model's origin is in its middle, so the height is
// raised by the part below it; without that the safe sank halfway into the floor.
stock Float:Fac_SafeFloorZ(playerid, Float:x, Float:y, Float:z)
{
    new Float:px, Float:py, Float:pz, Float:originz, Float:box[6], Float:feet;
    GetPlayerPos(playerid, px, py, pz);
    feet = pz - 1.0;
    if (Collision_ModelBox(FAC_SAFE_MODEL, box))
    {
        feet -= box[2];
    }
    if (Place_FloorZ(FAC_SAFE_MODEL, x, y, z + 1.0, originz) && floatabs(originz - feet) < 0.6)
    {
        return originz;
    }
    return feet;
}

// The safe stays upright and turns only around itself, like a house safe.
stock Fac_OnEditObject(playerid, STREAMER_TAG_OBJECT:objectid, response, Float:x, Float:y, Float:z, Float:rz)
{
    new slot = g_FacSafeEdit[playerid];
    if (slot == -1 || EDIT_RESPONSE:response == EDIT_RESPONSE_UPDATE)
    {
        return;
    }
    g_FacSafeEdit[playerid] = -1;
    if (!g_Factions[slot][fcUsed] || objectid != g_FacPoint[slot][FAC_POINT_SAFE][fpObject])
    {
        return;
    }
    if (EDIT_RESPONSE:response != EDIT_RESPONSE_FINAL || !Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD) || GetPlayerDistanceFromPoint(playerid, x, y, z) > 15.0)
    {
        Fac_RefreshPoint(slot, FAC_POINT_SAFE);
        Msg_Info(playerid, "Sef je ostao gde je bio.");
        return;
    }
    g_FacPoint[slot][FAC_POINT_SAFE][fpX] = x;
    g_FacPoint[slot][FAC_POINT_SAFE][fpY] = y;
    g_FacPoint[slot][FAC_POINT_SAFE][fpZ] = Fac_SafeFloorZ(playerid, x, y, z);
    g_FacPoint[slot][FAC_POINT_SAFE][fpA] = rz;
    Fac_Save(slot);
    Fac_RefreshPoint(slot, FAC_POINT_SAFE);
    new details[64];
    format(details, sizeof(details), "frakcija %d: sef pomeren", g_Factions[slot][fcDbId]);
    Staff_Log(playerid, "faction", INVALID_PLAYER_ID, details);
    Msg_Success(playerid, "Sef je pomeren i stoji na podu.");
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
        format(details, sizeof(details), "frakcija %s, rank %d (%s)", g_Factions[slot][fcName], rank, Fac_RankTitle(slot, rank));
        Msg_Info(targetid, "Admin %s vas je postavio u frakciju %s, rank %d: %s.", Account_Name(playerid), g_Factions[slot][fcName], rank, Fac_RankTitle(slot, rank));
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
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    new vehicleid = Fac_AddVehicle(slot, model, x, y, z + 1.0, a, color1, color2);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        Msg_Error(playerid, "Vozilo nije moguce napraviti.");
        return 1;
    }
    new details[80];
    format(details, sizeof(details), "vozilo frakcije %d: model %d, %s", g_FacVehicleDbId[vehicleid], model, g_Factions[slot][fcName]);
    Staff_Log(playerid, "faction_vehicle", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Napravljeno je %s (ID %d). Drugo mesto ili brisanje: /izmenivozilo %d", details, vehicleid, vehicleid);
    return 1;
}

stock Fac_DeleteVehicle(playerid, vehicleid)
{
    new query[96], details[80], vdbid = g_FacVehicleDbId[vehicleid];
    format(details, sizeof(details), "vozilo frakcije %d obrisano (%s)", vdbid, g_Factions[g_FacVehicle[vehicleid]][fcName]);
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `faction_vehicles` WHERE `id` = %d", vdbid);
    mysql_tquery(g_SQL, query);
    Fac_DestroyVehicle(vehicleid);
    Staff_Log(playerid, "faction_vehicle", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Obrisano je %s.", details);
}

cmd:obrisifvozilo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new vehicleid = GetPlayerVehicleID(playerid);
    if (!Fac_IsVehicle(vehicleid))
    {
        Msg_Error(playerid, "Sedite u vozilo frakcije koje brisete (ili /izmenivozilo [id] obrisi).");
        return 1;
    }
    Fac_DeleteVehicle(playerid, vehicleid);
    return 1;
}

static const g_FacVehEditMenu[][E_MENU_ITEM] =
{
    { ADMIN_LEVEL_HEAD, "Parking: tamo gde vozilo sada stoji", "izmenivozilo %s parking", "" },
    { ADMIN_LEVEL_HEAD, "Boja", "izmenivozilo %s boja", "Dve boje (0-255), npr: 0 1" },
    { ADMIN_LEVEL_TRIAL, "Teleport do vozila", "gotoveh %s", "" },
    { ADMIN_LEVEL_ADMIN, "Dovedi vozilo", "getveh %s", "" },
    { ADMIN_LEVEL_ADMIN, "Vrati na parking", "respawnveh %s", "" },
    { ADMIN_LEVEL_HEAD, "Obrisi zauvek", "izmenivozilo %s obrisi", "Upisite DA za potvrdu:" }
};

// /izmenivozilo for a faction vehicle: its spot, colours and deletion.
stock Fac_EditVehicle(playerid, vehicleid, const option[], const value[])
{
    new slot = g_FacVehicle[vehicleid];
    if (isnull(option))
    {
        new title[64], subject[8];
        format(title, sizeof(title), "%s, vozilo frakcije %s", Veh_ModelName(GetVehicleModel(vehicleid)), g_Factions[slot][fcName]);
        valstr(subject, vehicleid);
        Menu_Show(playerid, title, g_FacVehEditMenu, sizeof(g_FacVehEditMenu), subject);
        return;
    }
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return;
    }
    new color1, color2, details[80];
    GetVehicleColours(vehicleid, color1, color2);
    if (!strcmp(option, "parking", true))
    {
        Fac_SaveVehicleSpawn(vehicleid, color1, color2);
        strcopy(details, "parking tamo gde sada stoji");
    }
    else if (!strcmp(option, "boja", true))
    {
        if (sscanf(value, "dd", color1, color2) || color1 < 0 || color1 > 255 || color2 < 0 || color2 > 255)
        {
            Msg_Error(playerid, "Upisite dve boje od 0 do 255.");
            return;
        }
        new Float:x, Float:y, Float:z, Float:a, query[128];
        ChangeVehicleColours(vehicleid, color1, color2);
        GetVehicleSpawnInfo(vehicleid, x, y, z, a);
        SetVehicleSpawnInfo(vehicleid, GetVehicleModel(vehicleid), x, y, z, a, color1, color2);
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `faction_vehicles` SET `color1` = %d, `color2` = %d WHERE `id` = %d", color1, color2, g_FacVehicleDbId[vehicleid]);
        mysql_tquery(g_SQL, query);
        format(details, sizeof(details), "boja %d %d", color1, color2);
    }
    else if (!strcmp(option, "obrisi", true))
    {
        if (isnull(value) || strcmp(value, "DA", true))
        {
            Msg_Error(playerid, "Nije potvrdjeno (upisite DA).");
            return;
        }
        Fac_DeleteVehicle(playerid, vehicleid);
        return;
    }
    else
    {
        Msg_Error(playerid, "Opcije za vozilo frakcije: parking, boja, obrisi.");
        return;
    }
    new log[120];
    format(log, sizeof(log), "vozilo frakcije %d (%s): %s", g_FacVehicleDbId[vehicleid], g_Factions[slot][fcName], details);
    Staff_Log(playerid, "faction_vehicle", INVALID_PLAYER_ID, log);
    Msg_Admin(playerid, "Vozilo %d: %s.", vehicleid, details);
}
