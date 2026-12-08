cmd:v(playerid, params[])
{
    new action[16], rest[32];
    if (sscanf(params, "s[16]S()[32]", action, rest))
    {
        Veh_ShowList(playerid);
        return 1;
    }

    if (!strcmp(action, "motor", true))
    {
        Veh_ToggleEngine(playerid);
    }
    else if (!strcmp(action, "zakljucaj", true))
    {
        Veh_ToggleLock(playerid);
    }
    else if (!strcmp(action, "svetla", true))
    {
        Veh_ToggleLights(playerid);
    }
    else if (!strcmp(action, "hauba", true))
    {
        Veh_TogglePart(playerid, VEH_PARAM_BONNET, "otvara haubu.", "zatvara haubu.");
    }
    else if (!strcmp(action, "gepek", true))
    {
        Veh_TogglePart(playerid, VEH_PARAM_BOOT, "otvara gepek.", "zatvara gepek.");
    }
    else if (!strcmp(action, "neon", true))
    {
        Veh_ToggleNeon(playerid);
    }
    else if (!strcmp(action, "parkiraj", true))
    {
        Veh_Park(playerid);
    }
    else if (!strcmp(action, "kljuc", true))
    {
        Veh_GiveKey(playerid, rest);
    }
    else if (!strcmp(action, "tablice", true))
    {
        Plate_MountPending(playerid);
    }
    else
    {
        Msg_Usage(playerid, "/v (lista, GPS i kljucevi) ili /v [motor / zakljucaj / svetla / hauba / gepek / neon / parkiraj / kljuc / tablice]");
    }
    return 1;
}
alias:v("vozilo")

cmd:dajvozilo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new targetid, model;
    if (sscanf(params, "ud", targetid, model))
    {
        Msg_Usage(playerid, "/dajvozilo [id ili ime] [model 400-611] (vozilo se pojavi pored igraca)");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }
    if (!Veh_IsOwnableModel(model))
    {
        Msg_Error(playerid, "Taj model ne moze biti licno vozilo (prikolice, vozovi i RC igracke ne mogu).");
        return 1;
    }
    if (GetPlayerInterior(targetid) != 0 || GetPlayerVirtualWorld(targetid) != 0)
    {
        Msg_Error(playerid, "Igrac mora biti napolju, jer se vozilo pojavljuje pored njega.");
        return 1;
    }
    if (!Veh_HasFreeSlot(targetid))
    {
        Msg_Error(playerid, "Igrac vec ima najvise vozila (%d).", Veh_MaxFor(targetid));
        return 1;
    }

    Veh_CreateFor(playerid, targetid, model);
    return 1;
}

static stock Veh_DeleteForever(playerid, slot)
{
    new query[64], details[64];
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `vehicles` WHERE `id` = %d", g_Veh[slot][vDbId]);
    mysql_tquery(g_SQL, query);

    format(details, sizeof(details), "vozilo %d: %s", g_Veh[slot][vDbId], Veh_Name(slot));
    Staff_Log(playerid, "deleteveh", INVALID_PLAYER_ID, details);
    Msg_Admin(playerid, "Obrisano je %s.", details);

    new ownerid = g_Veh[slot][vOwnerId];
    if (ownerid != INVALID_PLAYER_ID && ownerid != playerid)
    {
        Msg_Admin(ownerid, "Admin %s je obrisao vase vozilo %s.", Account_Name(playerid), Veh_Name(slot));
    }
    Trunk_Empty(slot);
    Veh_Despawn(slot, false);
}

cmd:obrisivozilo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new vehicleid = GetPlayerVehicleID(playerid), slot = g_VehSlotOf[vehicleid];
    if (Fac_IsVehicle(vehicleid))
    {
        Fac_DeleteVehicle(playerid, vehicleid);
        return 1;
    }
    if (vehicleid == 0 || slot == -1)
    {
        Msg_Usage(playerid, "/obrisivozilo (dok sedite u licnom vozilu ili vozilu frakcije; brise ga zauvek) ili /izmenivozilo [id] obrisi");
        return 1;
    }
    Veh_DeleteForever(playerid, slot);
    return 1;
}

// strcmp treats an empty string as equal, so a missing value would count as a confirmation.
static stock bool:Veh_IsConfirmed(playerid, const value[])
{
    if (!isnull(value) && !strcmp(value, "DA", true))
    {
        return true;
    }
    Msg_Error(playerid, "Nije potvrdjeno (upisite DA).");
    return false;
}

static const g_VehEditMenu[][E_MENU_ITEM] =
{
    { ADMIN_LEVEL_HEAD, "Novi vlasnik (igrac online)", "izmenivozilo %s vlasnik", "ID ili ime novog vlasnika:" },
    { ADMIN_LEVEL_HEAD, "Parking: tamo gde vozilo sada stoji", "izmenivozilo %s parking", "" },
    { ADMIN_LEVEL_HEAD, "Boja", "izmenivozilo %s boja", "Dve boje (0-255), npr: 1 0" },
    { ADMIN_LEVEL_HEAD, "Popravi", "izmenivozilo %s popravi", "" },
    { ADMIN_LEVEL_SENIOR, "Gorivo", "setgorivo %s", "Litara:" },
    { ADMIN_LEVEL_HEAD, "Registracija", "izmenivozilo %s registracija", "Dana od danas (0 ponistava):" },
    { ADMIN_LEVEL_HEAD, "Ukloni kopiju kljuca", "izmenivozilo %s kljuc", "" },
    { ADMIN_LEVEL_HEAD, "Zakljucaj / otkljucaj", "izmenivozilo %s zakljucaj", "" },
    { ADMIN_LEVEL_ADMIN, "Proveri gepek", "proverigepek %s", "" },
    { ADMIN_LEVEL_HEAD, "Isprazni gepek", "izmenivozilo %s gepek", "Upisite DA za potvrdu:" },
    { ADMIN_LEVEL_ADMIN, "Nove nasumicne tablice", "resettablice %s", "" },
    { ADMIN_LEVEL_ADMIN, "Sopstvene tablice", "resettablice %s", "Tablica (2-8 znakova, A-Z, 0-9, razmak, crtica):" },
    { ADMIN_LEVEL_TRIAL, "Teleport do vozila", "gotoveh %s", "" },
    { ADMIN_LEVEL_ADMIN, "Dovedi vozilo", "getveh %s", "" },
    { ADMIN_LEVEL_ADMIN, "Vrati na parking", "respawnveh %s", "" },
    { ADMIN_LEVEL_HEAD, "Obrisi zauvek", "izmenivozilo %s obrisi", "Upisite DA za potvrdu:" }
};

cmd:izmenivozilo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }
    new vehicleid, option[16], value[32];
    if (sscanf(params, "dS()[16]S()[32]", vehicleid, option, value) || vehicleid < 1 || vehicleid >= MAX_VEHICLES)
    {
        Msg_Usage(playerid, "/izmenivozilo [id vozila] (meni za licno vozilo ili vozilo frakcije; ID se vidi sa /vinfo)");
        return 1;
    }
    if (Fac_IsVehicle(vehicleid))
    {
        Fac_EditVehicle(playerid, vehicleid, option, value);
        return 1;
    }
    if (g_VehSlotOf[vehicleid] == -1)
    {
        Msg_Error(playerid, "Vozilo %d nije licno ni vozilo frakcije (vrsta: /vinfo %d).", vehicleid, vehicleid);
        return 1;
    }
    new slot = g_VehSlotOf[vehicleid];
    if (isnull(option))
    {
        new title[64], subject[8];
        format(title, sizeof(title), "%s, vlasnik %s", Veh_Name(slot), g_Veh[slot][vOwnerName]);
        valstr(subject, vehicleid);
        Menu_Show(playerid, title, g_VehEditMenu, sizeof(g_VehEditMenu), subject);
        return 1;
    }
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new details[64];
    format(details, sizeof(details), "%s %s", option, value);
    if (!strcmp(option, "vlasnik", true))
    {
        new targetid;
        if (sscanf(value, "u", targetid) || !Staff_CheckTarget(playerid, targetid))
        {
            return 1;
        }
        if (!Veh_HasFreeSlot(targetid))
        {
            Msg_Error(playerid, "Igrac vec ima najvise vozila (%d).", Veh_MaxFor(targetid));
            return 1;
        }
        Veh_TransferTo(slot, targetid);
        Msg_Info(targetid, "Admin %s vam je dodelio vozilo %s.", Account_Name(playerid), Veh_Name(slot));
    }
    else if (!strcmp(option, "parking", true))
    {
        Veh_SetParkingHere(slot);
    }
    else if (!strcmp(option, "boja", true))
    {
        new colour1, colour2;
        if (sscanf(value, "dd", colour1, colour2) || colour1 < 0 || colour1 > 255 || colour2 < 0 || colour2 > 255)
        {
            Msg_Error(playerid, "Upisite dve boje od 0 do 255.");
            return 1;
        }
        ChangeVehicleColours(vehicleid, colour1, colour2);
        Veh_OnColoursChanged(vehicleid, colour1, colour2);
    }
    else if (!strcmp(option, "popravi", true))
    {
        AC_RepairVehicle(vehicleid);
        Veh_SaveState(slot);
    }
    else if (!strcmp(option, "registracija", true))
    {
        new days = strval(value);
        if (isnull(value) || days < 0 || days > 365)
        {
            Msg_Error(playerid, "Upisite broj dana od 0 do 365 (0 ponistava registraciju).");
            return 1;
        }
        g_Veh[slot][vRegisteredUntil] = days == 0 ? 0 : gettime() + days * 86400;
        Veh_SaveState(slot);
    }
    else if (!strcmp(option, "kljuc", true))
    {
        g_Veh[slot][vKeyDbId] = 0;
        g_Veh[slot][vKeyName][0] = '\0';
        Veh_SaveState(slot);
    }
    else if (!strcmp(option, "zakljucaj", true))
    {
        g_Veh[slot][vLocked] = !g_Veh[slot][vLocked];
        Veh_ApplyLock(slot);
        Veh_SaveState(slot);
    }
    else if (!strcmp(option, "gepek", true))
    {
        if (!Veh_IsConfirmed(playerid, value))
        {
            return 1;
        }
        Trunk_Empty(slot);
    }
    else if (!strcmp(option, "obrisi", true))
    {
        if (!Veh_IsConfirmed(playerid, value))
        {
            return 1;
        }
        Veh_DeleteForever(playerid, slot);
        return 1;
    }
    else
    {
        Msg_Error(playerid, "Opcije: vlasnik, parking, boja, popravi, registracija, kljuc, zakljucaj, gepek, obrisi.");
        return 1;
    }

    new log[80];
    format(log, sizeof(log), "vozilo %d (%s): %s", g_Veh[slot][vDbId], Veh_Name(slot), details);
    Staff_Log(playerid, "editveh", INVALID_PLAYER_ID, log);
    Msg_Admin(playerid, "Vozilo %d: %s.", vehicleid, details);
    return 1;
}

cmd:resetvozila(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new seconds;
    if (sscanf(params, "D(15)", seconds) || seconds < 5 || seconds > 60)
    {
        Msg_Usage(playerid, "/resetvozila [sekunde 5-60] (bez broja 15 s; vraca prazna vozila na parking)");
        return 1;
    }
    if (!Veh_StartReset(playerid, seconds))
    {
        Msg_Error(playerid, "Reset vozila je vec pokrenut.");
        return 1;
    }
    new message[160];
    format(message, sizeof(message), "[ADMIN] %s vraca sva prazna vozila na parking za %d sekundi. Sedite u svoje vozilo ako zelite da ostane gde je.", Account_Name(playerid), seconds);
    Chat_SendToAll(COLOR_ADMIN, message);
    return 1;
}

// The vehicle in the admin's own seat, or the nearest one within range, for commands that work on any vehicle.
static stock Veh_FindNearestAny(playerid, Float:range)
{
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid != 0)
    {
        return vehicleid;
    }
    new best = 0, Float:best_distance = range, world = GetPlayerVirtualWorld(playerid), Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    for (new v = 1; v < MAX_VEHICLES; v++)
    {
        if (!IsValidVehicle(v) || GetVehicleVirtualWorld(v) != world)
        {
            continue;
        }
        new Float:distance = GetVehicleDistanceFromPoint(v, x, y, z);
        if (distance < best_distance)
        {
            best_distance = distance;
            best = v;
        }
    }
    return best;
}

// Returns the vehicle ID typed after the command, or 0 with the usage or error already shown.
// A vehicle in a garage has no ID in the world: by default the admin is told where it is; with garage_slot the caller
// gets its slot instead (0 is returned either way).
static stock Veh_ParseAdminTarget(playerid, const params[], const usage[], &garage_slot = -1, bool:want_garage = false)
{
    new vehicleid;
    if (sscanf(params, "d", vehicleid))
    {
        Msg_Usage(playerid, "%s", usage);
        return 0;
    }
    if (vehicleid < 1 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid))
    {
        new slot = (vehicleid < 1 || vehicleid >= MAX_VEHICLES) ? -1 : Veh_FindInGarageById(vehicleid);
        if (slot == -1)
        {
            Msg_Error(playerid, "Vozilo sa tim ID-jem ne postoji (ID vozila se vidi sa /vinfo).");
        }
        else if (want_garage)
        {
            garage_slot = slot;
        }
        else
        {
            Msg_Error(playerid, "Vozilo %d (%s, vlasnik %s) je u garazi kuce %d. Sa /getveh %d ga vadite i dovodite do sebe.", vehicleid, Veh_Name(slot), g_Veh[slot][vOwnerName], g_Veh[slot][vGarage], vehicleid);
        }
        return 0;
    }
    return vehicleid;
}

static stock Veh_LogAdmin(playerid, vehicleid, const action[], const extra[] = "")
{
    new slot = g_VehSlotOf[vehicleid], details[80], ownerid = INVALID_PLAYER_ID;
    if (slot != -1)
    {
        ownerid = Account_FindOnlineByDbId(g_Veh[slot][vOwnerDbId]);
        format(details, sizeof(details), "vozilo %d (%s) %s", vehicleid, Veh_Name(slot), extra);
    }
    else
    {
        format(details, sizeof(details), "vozilo %d %s", vehicleid, extra);
    }
    Staff_Log(playerid, action, ownerid, details);
}

cmd:vinfo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }
    new vehicleid = isnull(params) ? Veh_FindNearestAny(playerid, VEH_KEY_RANGE) : Veh_ParseAdminTarget(playerid, params, "/vinfo [id vozila] (bez ID-ja: vozilo u kome sedite ili najblize)");
    if (vehicleid == 0)
    {
        if (isnull(params))
        {
            Msg_Error(playerid, "U blizini (5 m) nema vozila.");
        }
        return 1;
    }

    new Float:health, model = GetVehicleModel(vehicleid), slot = g_VehSlotOf[vehicleid], body[1024], value[96];
    GetVehicleHealth(vehicleid, health);
    Staff_InfoBegin(body, sizeof(body));
    valstr(value, vehicleid);
    Staff_InfoRow(body, sizeof(body), "ID vozila", value);
    Staff_InfoRow(body, sizeof(body), "Model", Veh_ModelName(model));
    format(value, sizeof(value), "%.0f (stanje %d%%)", health, Veh_Condition(vehicleid));
    Staff_InfoRow(body, sizeof(body), "HP", value);
    format(value, sizeof(value), "%.0f l", g_VehFuel[vehicleid]);
    Staff_InfoRow(body, sizeof(body), "Gorivo", value);
    Staff_InfoRow(body, sizeof(body), "Motor", Veh_IsEngineOn(vehicleid) ? ("radi") : ("ugasen"));
    if (slot != -1)
    {
        new registration[24];
        Veh_RegistrationText(slot, registration);
        format(value, sizeof(value), "licno (broj u bazi %d)", g_Veh[slot][vDbId]);
        Staff_InfoRow(body, sizeof(body), "Vrsta", value);
        Staff_InfoRow(body, sizeof(body), "Vlasnik", g_Veh[slot][vOwnerName]);
        Staff_InfoRow(body, sizeof(body), "Naziv", Veh_Name(slot));
        Staff_InfoRow(body, sizeof(body), "Registracija", registration);
        new key[MAX_PLAYER_NAME + 1] = "nema";
        if (g_Veh[slot][vKeyDbId] != 0)
        {
            strcopy(key, g_Veh[slot][vKeyName]);
        }
        Staff_InfoRow(body, sizeof(body), "Kopija kljuca", key);
    }
    else if (g_IsAdminVehicle[vehicleid])
    {
        Staff_InfoRow(body, sizeof(body), "Vrsta", "admin vozilo (/veh)");
    }
    else if (Rent_IsRentVehicle(vehicleid))
    {
        Staff_InfoRow(body, sizeof(body), "Vrsta", Rent_IsTaken(vehicleid) ? ("rent (iznajmljeno)") : ("rent (slobodno)"));
    }
    else if (g_JobVehicle[vehicleid] != JOB_NONE)
    {
        Staff_InfoRow(body, sizeof(body), "Vrsta", "vozilo posla");
    }
    else if (Fac_IsVehicle(vehicleid))
    {
        format(value, sizeof(value), "vozilo frakcije %s (broj u bazi %d; meni: /izmenivozilo %d)", g_Factions[g_FacVehicle[vehicleid]][fcName], g_FacVehicleDbId[vehicleid], vehicleid);
        Staff_InfoRow(body, sizeof(body), "Vrsta", value);
    }
    new title[48];
    format(title, sizeof(title), "Vozilo %d - podaci", vehicleid);
    Staff_InfoShow(playerid, title, body);
    return 1;
}

cmd:gotoveh(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }
    new vehicleid = Veh_ParseAdminTarget(playerid, params, "/gotoveh [id vozila]");
    if (vehicleid == 0)
    {
        return 1;
    }
    new Float:x, Float:y, Float:z;
    GetVehiclePos(vehicleid, x, y, z);
    Staff_TeleportTo(playerid, x + 2.0, y, z + 1.0, GetVehicleInterior(vehicleid), GetVehicleVirtualWorld(vehicleid));
    Msg_Admin(playerid, "Teleportovani ste do vozila %d.", vehicleid);
    return 1;
}

static stock Veh_BringFromGarage(playerid, slot)
{
    if (GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0)
    {
        Msg_Error(playerid, "Vozilo iz garaze se dovodi samo napolju.");
        return;
    }
    new Float:x, Float:y, Float:z, Float:angle, old_id = g_Veh[slot][vLastVehicleId], house = g_Veh[slot][vGarage];
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    if (!Veh_TakeFromGarage(slot, x + 3.0, y, z, angle))
    {
        Msg_Error(playerid, "Vozilo nije moglo da se napravi (limit vozila na serveru).");
        return;
    }
    new vehicleid = g_Veh[slot][vVehicleId], extra[24];
    g_VehAdminMoved[vehicleid] = true;
    format(extra, sizeof(extra), "iz garaze kuce %d", house);
    Veh_LogAdmin(playerid, vehicleid, "getveh", extra);
    Msg_Admin(playerid, "Vozilo %s je izvadjeno iz garaze kuce %d i dovedeno do vas (bilo je ID %d, sada je ID %d).", Veh_Name(slot), house, old_id, vehicleid);
}

cmd:getveh(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }
    new garage_slot = -1, vehicleid = Veh_ParseAdminTarget(playerid, params, "/getveh [id vozila] (dovodi prazno vozilo do vas, i iz garaze)", garage_slot, true);
    if (garage_slot != -1)
    {
        Veh_BringFromGarage(playerid, garage_slot);
        return 1;
    }
    if (vehicleid == 0)
    {
        return 1;
    }
    if (IsVehicleOccupied(vehicleid))
    {
        Msg_Error(playerid, "U vozilu neko sedi.");
        return 1;
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    SetVehicleVelocity(vehicleid, 0.0, 0.0, 0.0);
    SetVehiclePos(vehicleid, x + 3.0, y, z);
    g_VehAdminMoved[vehicleid] = true;
    LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
    Veh_LogAdmin(playerid, vehicleid, "getveh");
    Msg_Admin(playerid, "Vozilo %d je dovedeno do vas.", vehicleid);
    return 1;
}

cmd:respawnveh(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }
    new vehicleid = Veh_ParseAdminTarget(playerid, params, "/respawnveh [id vozila] (licno ide na parking, admin vozilo se brise)");
    if (vehicleid == 0)
    {
        return 1;
    }
    if (IsVehicleOccupied(vehicleid))
    {
        Msg_Error(playerid, "U vozilu neko sedi.");
        return 1;
    }
    Veh_LogAdmin(playerid, vehicleid, "respawnveh");
    new slot = g_VehSlotOf[vehicleid];
    if (slot != -1)
    {
        if (!Veh_ReturnToParking(slot))
        {
            Msg_Error(playerid, "Vozilo se sada ne moze vratiti (unisteno je i vraca se samo).");
            return 1;
        }
        Msg_Admin(playerid, "Vozilo %d je vraceno na parking (bez popravke).", vehicleid);
    }
    else if (g_IsAdminVehicle[vehicleid])
    {
        Staff_DestroyAdminVehicle(vehicleid);
        Msg_Admin(playerid, "Admin vozilo %d je obrisano.", vehicleid);
    }
    else
    {
        SetVehicleToRespawn(vehicleid);
        Msg_Admin(playerid, "Vozilo %d je vraceno na svoje mesto.", vehicleid);
    }
    return 1;
}

cmd:setgorivo(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }
    new vehicleid, litres;
    if (sscanf(params, "dd", vehicleid, litres))
    {
        Msg_Usage(playerid, "/setgorivo [id vozila] [litara]");
        return 1;
    }
    if (vehicleid < 1 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid) || !Fuel_IsUsed(vehicleid))
    {
        Msg_Error(playerid, "To vozilo ne postoji ili ne koristi gorivo.");
        return 1;
    }
    new tank = Fuel_TankSize(GetVehicleModel(vehicleid));
    litres = clamp(litres, 0, tank);
    Fuel_Set(vehicleid, float(litres));
    Veh_SaveIfPersonal(vehicleid);
    new extra[16];
    format(extra, sizeof(extra), "%d l", litres);
    Veh_LogAdmin(playerid, vehicleid, "setfuel", extra);
    Msg_Admin(playerid, "Vozilo %d sada ima %d/%d l goriva.", vehicleid, litres, tank);
    return 1;
}

