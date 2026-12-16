#define MAX_FACTIONS            (20)
#define FAC_RANKS               (6)
#define FAC_NAME_LENGTH         (32)
#define FAC_RANK_LENGTH         (24)
#define MAX_FAC_VEHICLES        (150)
#define MAX_FAC_LISTED          (60)
#define FAC_POINT_RADIUS        (2.5)
#define FAC_LOCKER_PICKUP       (1275)
// The same safe model houses use.
#define FAC_SAFE_MODEL          (2332)
#define FAC_GATE_OPEN_MS        (10000)
#define FAC_VEHICLE_RESPAWN_S   (600)
#define FAC_INVITE_SECONDS      (60)
// A legal faction pays on payday only to members who were on duty this long since the last one.
#define FAC_PAY_MIN_DUTY_S      (900)
#define FAC_BUDGET_MAX          (100000000)
#define TAXI_FARE_MAX           (50)
// The fare is taken again every this many milliseconds of the ride, as in the reference mod.
#define TAXI_TICK_MS            (15000)
#define TAXI_CALL_TEXT          (64)
#define TAXI_CALL_S             (600)
#define TAXI_CALL_COOLDOWN_S    (60)

enum E_FAC_TYPE
{
    FAC_TYPE_POLICE,
    FAC_TYPE_MEDIC,
    FAC_TYPE_GOV,
    FAC_TYPE_NEWS,
    FAC_TYPE_ARMY,
    FAC_TYPE_GANG,
    FAC_TYPE_MAFIA,
    // Added after the others so the types saved in the DB keep their numbers.
    FAC_TYPE_TAXI,
    FAC_TYPE_SAJ
}

new const g_FacTypeNames[E_FAC_TYPE][] =
{
    "Policija", "Hitna pomoc", "Vlada", "Novinari", "Vojska", "Banda", "Mafija", "Taxi", "Specijalna jedinica"
};

// Pay per rank on payday for legal factions, taken from the city budget (government.inc).
new const g_FacPay[FAC_RANKS] = { 1000, 1400, 1800, 2200, 2600, 3000 };

// Rank names are fixed by the faction type, as in the reference mods; leaders do not rename them.
new const g_FacRankNames[E_FAC_TYPE][FAC_RANKS][FAC_RANK_LENGTH + 1] =
{
    { "Kadet", "Policajac", "Narednik", "Porucnik", "Kapetan", "Nacelnik" },
    { "Pripravnik", "Bolnicar", "Med. tehnicar", "Lekar", "Specijalista", "Direktor" },
    { "Pripravnik", "Sluzbenik", "Savetnik", "Sekretar", "Ministar", "Gradonacelnik" },
    { "Pripravnik", "Reporter", "Novinar", "Urednik", "Glavni urednik", "Direktor" },
    { "Vojnik", "Desetar", "Vodnik", "Porucnik", "Kapetan", "General" },
    { "Pocetnik", "Clan", "Iskusni clan", "Desna ruka", "Zamenik", "Vodja" },
    { "Saradnik", "Vojnik", "Kapo", "Savetnik", "Zamenik", "Don" },
    { "Pripravnik", "Taksista", "Iskusni taksista", "Dispecer", "Zamenik direktora", "Direktor" },
    { "Pripravnik", "Operativac", "Stariji operativac", "Vodja tima", "Zamenik komandanta", "Komandant" }
};

// Uniforms by rank (men) and one for women, fixed by the faction type; 0 keeps the player's own clothes.
new const g_FacDefaultSkins[E_FAC_TYPE][FAC_RANKS + 1] =
{
    { 280, 280, 281, 282, 283, 288, 306 },
    { 274, 274, 275, 275, 276, 70, 308 },
    { 17, 57, 59, 147, 187, 295, 141 },
    { 188, 188, 170, 186, 59, 147, 141 },
    { 287, 287, 287, 287, 287, 287, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 255, 255, 255, 255, 255, 255, 0 },
    { 163, 164, 166, 217, 165, 286, 0 }
};

new const g_FacDefaultColors[E_FAC_TYPE] =
{
    0x2641FEFF, 0xFF8282FF, 0x8D8DFFFF, 0xFFA500FF, 0x5A6B3CFF, 0x33AA33FF, 0x9E9E9EFF, 0xFFD720FF, 0x4B4B4BFF
};

enum E_FACTION
{
    bool:fcUsed,
    fcDbId,
    fcName[FAC_NAME_LENGTH + 1],
    E_FAC_TYPE:fcType,
    fcColor,
    // The money in the faction's safe.
    fcBudget,
    // The default factions get their vehicles from the reference mods once; the flag keeps deleted ones from coming back.
    bool:fcPresetDone
}

new g_Factions[MAX_FACTIONS][E_FACTION];

// Spots an admin places in the headquarters; each has a pickup and a label.
enum E_FAC_POINT_KIND
{
    FAC_POINT_LOCKER,
    FAC_POINT_SAFE
}

enum E_FAC_POINT
{
    bool:fpSet,
    Float:fpX,
    Float:fpY,
    Float:fpZ,
    // Only the safe is an object and keeps its facing.
    Float:fpA,
    fpInterior,
    fpWorld,
    STREAMER_TAG_PICKUP:fpPickup,
    STREAMER_TAG_3D_TEXT_LABEL:fpLabel,
    STREAMER_TAG_OBJECT:fpObject
}

// The DB columns of a point are its prefix with _set, _x, _y, _z, _a, _interior and _world.
new const g_FacPointColumn[E_FAC_POINT_KIND][] = { "locker", "safe" };

new g_FacPoint[MAX_FACTIONS][E_FAC_POINT_KIND][E_FAC_POINT];

// The faction slot of each faction vehicle, -1 for other vehicles; declared here so the vehicle module sees them.
new g_FacVehicle[MAX_VEHICLES] = { -1, ... };
new g_FacVehicleDbId[MAX_VEHICLES];

forward bool:Fac_IsOnDuty(playerid);
forward bool:Fac_IsVehicle(vehicleid);
forward bool:Fac_HasVehicleKey(playerid, vehicleid);
forward bool:Fac_TryUse(playerid);
forward bool:Police_IsCuffed(playerid);
forward bool:Police_InPrison(playerid);
forward bool:Police_OnDialogResponse(playerid, dialogid, response, listitem, const inputtext[]);
forward bool:Fac_StartSafeEdit(playerid, slot);
forward Float:Fac_SafeFloorZ(playerid, Float:x, Float:y, Float:z);
forward bool:City_Spend(amount);
forward bool:Fac_OnDialogResponse(playerid, dialogid, response, listitem, const inputtext[]);
