// The taxi faction as in the reference mods: the meter (/fare) in a faction taxi, the fare paid to the driver when a
// passenger gets in and again every 15 seconds of the ride, and calls to 444 for the drivers on shift.
static g_TaxiFare[MAX_PLAYERS];
static g_TaxiVehicle[MAX_PLAYERS];
static g_TaxiEarned[MAX_PLAYERS];
static g_TaxiCallAt[MAX_PLAYERS];
static g_TaxiCallLast[MAX_PLAYERS];
// A passenger's ride: the driver, what was paid so far and the timer that takes the fare again.
static g_TaxiRideDriver[MAX_PLAYERS];
static g_TaxiRidePaid[MAX_PLAYERS];
static g_TaxiRideTimer[MAX_PLAYERS];
// The meter on screen: the driver's price and earnings, or the passenger's ride so far.
static PlayerText:g_TaxiMeter[MAX_PLAYERS] = { INVALID_PLAYER_TEXT_DRAW, ... };

stock Taxi_OnPlayerConnect(playerid)
{
    g_TaxiFare[playerid] = 0;
    g_TaxiVehicle[playerid] = INVALID_VEHICLE_ID;
    g_TaxiEarned[playerid] = 0;
    g_TaxiCallAt[playerid] = 0;
    g_TaxiCallLast[playerid] = 0;
    g_TaxiRideDriver[playerid] = INVALID_PLAYER_ID;
    g_TaxiRidePaid[playerid] = 0;
    g_TaxiRideTimer[playerid] = 0;
    g_TaxiMeter[playerid] = INVALID_PLAYER_TEXT_DRAW;
}

static stock Taxi_ShowMeter(playerid, const text[])
{
    if (g_TaxiMeter[playerid] == INVALID_PLAYER_TEXT_DRAW)
    {
        // Right above the speedometer, aligned with it, so the two never cover each other.
        g_TaxiMeter[playerid] = CreatePlayerTextDraw(playerid, 632.0, 303.0, "_");
        PlayerTextDrawFont(playerid, g_TaxiMeter[playerid], TEXT_DRAW_FONT_1);
        PlayerTextDrawLetterSize(playerid, g_TaxiMeter[playerid], 0.25, 1.0);
        PlayerTextDrawAlignment(playerid, g_TaxiMeter[playerid], TEXT_DRAW_ALIGN_RIGHT);
        PlayerTextDrawSetOutline(playerid, g_TaxiMeter[playerid], 1);
    }
    PlayerTextDrawSetString(playerid, g_TaxiMeter[playerid], text);
    PlayerTextDrawShow(playerid, g_TaxiMeter[playerid]);
}

static stock Taxi_HideMeter(playerid)
{
    if (g_TaxiMeter[playerid] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, g_TaxiMeter[playerid]);
        g_TaxiMeter[playerid] = INVALID_PLAYER_TEXT_DRAW;
    }
}

static stock Taxi_ShowDriverMeter(playerid)
{
    new text[64];
    format(text, sizeof(text), "~y~TAXIMETAR~n~~w~$%d / 15 s~n~Zarada: ~g~$%d", g_TaxiFare[playerid], g_TaxiEarned[playerid]);
    Taxi_ShowMeter(playerid, text);
}

static stock bool:Taxi_IsMember(playerid)
{
    new slot = Fac_Of(playerid);
    return slot != -1 && g_Factions[slot][fcType] == FAC_TYPE_TAXI;
}

static stock Taxi_DriversOnShift()
{
    new count;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && g_TaxiFare[i] > 0)
        {
            count++;
        }
    }
    return count;
}

// The driver of this taxi with the meter on, or INVALID_PLAYER_ID.
static stock Taxi_DriverOf(vehicleid)
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && g_TaxiFare[i] > 0 && g_TaxiVehicle[i] == vehicleid && GetPlayerState(i) == PLAYER_STATE_DRIVER)
        {
            return i;
        }
    }
    return INVALID_PLAYER_ID;
}

// The meter goes off with the driver's seat, so no taxi stands with a price and nobody in it.
stock Taxi_EndShift(playerid)
{
    if (g_TaxiFare[playerid] == 0)
    {
        return;
    }
    new vehicleid = g_TaxiVehicle[playerid];
    g_TaxiFare[playerid] = 0;
    g_TaxiVehicle[playerid] = INVALID_VEHICLE_ID;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (g_TaxiRideDriver[i] == playerid)
        {
            Taxi_EndRide(i);
        }
    }
    if (Fac_IsVehicle(vehicleid))
    {
        Fac_LabelVehicle(vehicleid);
    }
    Taxi_HideMeter(playerid);
    Msg_Info(playerid, "Taksimetar je ugasen. Zarada u ovoj smeni: $%d.", g_TaxiEarned[playerid]);
    g_TaxiEarned[playerid] = 0;
}

// What was paid stays paid; the ride just stops.
stock Taxi_EndRide(passenger)
{
    if (g_TaxiRideDriver[passenger] == INVALID_PLAYER_ID)
    {
        return;
    }
    KillTimer(g_TaxiRideTimer[passenger]);
    g_TaxiRideTimer[passenger] = 0;
    g_TaxiRideDriver[passenger] = INVALID_PLAYER_ID;
    Taxi_HideMeter(passenger);
    Msg_Info(passenger, "Voznja taksijem je zavrsena. Ukupno ste platili $%d.", g_TaxiRidePaid[passenger]);
    g_TaxiRidePaid[passenger] = 0;
}

// One fare from the passenger to the driver; false when the passenger has not got it, and then nothing moves.
static stock bool:Taxi_Charge(passenger, driver)
{
    new fare = g_TaxiFare[driver];
    if (g_Player[passenger][pCash] < fare)
    {
        return false;
    }
    // Taken from the passenger before the driver gets it, and both saved, so a crash in between cannot copy money.
    Money_GiveCash(passenger, -fare, "voznja taksijem");
    Money_GiveCash(driver, fare, "voznja taksijem");
    Account_Save(passenger);
    Account_Save(driver);
    g_TaxiEarned[driver] += fare;
    g_TaxiRidePaid[passenger] += fare;
    new text[64];
    format(text, sizeof(text), "~y~TAXIMETAR~n~~w~Voznja: ~g~$%d", g_TaxiRidePaid[passenger]);
    Taxi_ShowMeter(passenger, text);
    Taxi_ShowDriverMeter(driver);
    return true;
}

forward Taxi_RideTick(passenger);
public Taxi_RideTick(passenger)
{
    new driver = g_TaxiRideDriver[passenger];
    if (driver == INVALID_PLAYER_ID)
    {
        return 1;
    }
    if (GetPlayerState(passenger) != PLAYER_STATE_PASSENGER || GetPlayerVehicleID(passenger) != g_TaxiVehicle[driver])
    {
        Taxi_EndRide(passenger);
        return 1;
    }
    if (Taxi_Charge(passenger, driver))
    {
        return 1;
    }
    RemovePlayerFromVehicle(passenger);
    Msg_Error(passenger, "Nemate vise novca za voznju; izlazite iz taksija.");
    Msg_Info(driver, "Putnik %s je ostao bez novca i izlazi.", Account_Name(passenger));
    Taxi_EndRide(passenger);
    return 1;
}

stock Taxi_OnPlayerStateChange(playerid, PLAYER_STATE:newstate)
{
    if (g_TaxiFare[playerid] > 0 && newstate != PLAYER_STATE_DRIVER)
    {
        Taxi_EndShift(playerid);
    }
    if (g_TaxiRideDriver[playerid] != INVALID_PLAYER_ID && newstate != PLAYER_STATE_PASSENGER)
    {
        Taxi_EndRide(playerid);
    }
    if (newstate != PLAYER_STATE_PASSENGER)
    {
        return;
    }
    new vehicleid = GetPlayerVehicleID(playerid), driver = Taxi_DriverOf(vehicleid);
    if (driver == INVALID_PLAYER_ID || driver == playerid)
    {
        return;
    }
    g_TaxiRideDriver[playerid] = driver;
    g_TaxiRidePaid[playerid] = 0;
    if (!Taxi_Charge(playerid, driver))
    {
        g_TaxiRideDriver[playerid] = INVALID_PLAYER_ID;
        RemovePlayerFromVehicle(playerid);
        Msg_Error(playerid, "Voznja ovim taksijem kosta $%d na svakih 15 s, a toliko nemate u dzepu.", g_TaxiFare[driver]);
        return;
    }
    g_TaxiRideTimer[playerid] = SetTimerEx("Taxi_RideTick", TAXI_TICK_MS, true, "d", playerid);
    Msg_Info(playerid, "Taksimetar radi: $%d sada i jos toliko na svakih 15 s voznje. Izlaskom se voznja zavrsava.", g_TaxiFare[driver]);
    Msg_Info(driver, "Putnik %s je usao i platio $%d; taksimetar mu radi dok ne izadje.", Account_Name(playerid), g_TaxiFare[driver]);
}

cmd:fare(playerid, params[])
{
    if (!Taxi_IsMember(playerid))
    {
        Msg_Error(playerid, "Taksimetar imaju samo clanovi taksi frakcije.");
        return 1;
    }
    if (g_TaxiFare[playerid] > 0)
    {
        Taxi_EndShift(playerid);
        return 1;
    }
    new vehicleid = GetPlayerVehicleID(playerid), fare;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !Fac_IsVehicle(vehicleid) || g_Factions[g_FacVehicle[vehicleid]][fcDbId] != g_PlayerFac[playerid])
    {
        Msg_Error(playerid, "Sedite za volan taksija svoje frakcije.");
        return 1;
    }
    if (sscanf(params, "d", fare) || fare < 1 || fare > TAXI_FARE_MAX)
    {
        Msg_Usage(playerid, "/fare [cena $1-%d na svakih 15 s voznje] (ponovo /fare gasi taksimetar)", TAXI_FARE_MAX);
        return 1;
    }
    new slot = g_FacVehicle[vehicleid], label[64], message[144];
    g_TaxiFare[playerid] = fare;
    g_TaxiVehicle[playerid] = vehicleid;
    g_TaxiEarned[playerid] = 0;
    format(label, sizeof(label), "[%s]\nVoznja: $%d / 15 s", g_Factions[slot][fcName], fare);
    Veh_SetLabel(vehicleid, label, g_Factions[slot][fcColor]);
    Taxi_ShowDriverMeter(playerid);
    format(message, sizeof(message), "[Taxi] Taksista %s je na duznosti, voznja $%d na 15 s. Poziv: /pozovi 444 [gde ste]", Account_Name(playerid), fare);
    Chat_SendToAll(g_Factions[slot][fcColor], message);
    return 1;
}
alias:fare("taksimetar")

stock Taxi_Call(playerid, const text[])
{
    new now = gettime();
    if (now - g_TaxiCallLast[playerid] < TAXI_CALL_COOLDOWN_S)
    {
        Msg_Error(playerid, "Taksi ste vec zvali; sacekajte malo pre novog poziva.");
        return;
    }
    new count = Taxi_DriversOnShift();
    if (count == 0)
    {
        Msg_Info(playerid, "Dispecer: nijedan taksista sada ne vozi. Pokusajte kasnije.");
        return;
    }
    g_TaxiCallAt[playerid] = now;
    g_TaxiCallLast[playerid] = now;
    new place[ZONE_NAME_LENGTH];
    Hud_PlayerPlace(playerid, place);
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && g_TaxiFare[i] > 0)
        {
            SendClientMessage(i, COLOR_YELLOW, "[444] %s [%d] (%s): %s", Account_Name(playerid), playerid, place, text);
            Msg_Info(i, "Prihvatanje poziva: /prihvatitaksi %d", playerid);
        }
    }
    Msg_Info(playerid, "Dispecer: poziv je prosledjen taksistima (voze: %d). Sacekajte da ga neko prihvati.", count);
}

cmd:prihvatitaksi(playerid, params[])
{
    if (g_TaxiFare[playerid] == 0)
    {
        Msg_Error(playerid, "Pozive primaju taksisti sa ukljucenim taksimetrom (/fare).");
        return 1;
    }
    new caller = Staff_ParseTarget(playerid, params, "/prihvatitaksi [id pozivaoca]", "Ne mozete prihvatiti svoj poziv.");
    if (caller == INVALID_PLAYER_ID)
    {
        return 1;
    }
    if (g_TaxiCallAt[caller] == 0 || gettime() - g_TaxiCallAt[caller] > TAXI_CALL_S)
    {
        Msg_Error(playerid, "Taj igrac nema otvoren poziv (ili ga je vec preuzeo drugi taksista).");
        return 1;
    }
    g_TaxiCallAt[caller] = 0;
    new Float:x, Float:y, Float:z, name[32];
    GetPlayerPos(caller, x, y, z);
    format(name, sizeof(name), "Poziv: %s", Account_Name(caller));
    Gps_StartAt(playerid, -1, name, x, y, z);
    Msg_Success(caller, "Taksista %s je prihvatio vas poziv i dolazi (voznja $%d).", Account_Name(playerid), g_TaxiFare[playerid]);
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (i != playerid && IsPlayerConnected(i) && g_TaxiFare[i] > 0)
        {
            Msg_Info(i, "Poziv igraca %s je preuzeo %s.", Account_Name(caller), Account_Name(playerid));
        }
    }
    return 1;
}
