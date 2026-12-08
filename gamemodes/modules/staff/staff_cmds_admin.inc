cmd:aduty(playerid, params[])
{
    if (!Staff_IsAdmin(playerid))
    {
        Msg_Error(playerid, "Nemate dozvolu za ovu komandu.");
        return 1;
    }

    g_Staff[playerid][sAdminDuty] = !g_Staff[playerid][sAdminDuty];
    if (!Staff_IsAdminOnDuty(playerid))
    {
        Staff_EndPowers(playerid);
    }
    Staff_UpdateLook(playerid);

    new rank[24], message[128];
    Staff_GetAdminRank(playerid, rank);
    format(message, sizeof(message), "[A] %s %s je %s admin duznosti.", rank, Account_Name(playerid), g_Staff[playerid][sAdminDuty] ? ("sada na") : ("napustio"));
    Staff_SendToAdmins(message);
    Staff_Log(playerid, g_Staff[playerid][sAdminDuty] ? ("duty_on") : ("duty_off"), INVALID_PLAYER_ID, "");
    return 1;
}

cmd:a(playerid, params[])
{
    if (!Staff_IsAdmin(playerid))
    {
        Msg_Error(playerid, "Nemate dozvolu za ovu komandu.");
        return 1;
    }
    if (!Channel_IsOn(playerid, CHANNEL_ADMIN))
    {
        Msg_Error(playerid, "Iskljucili ste admin chat. Ukljucite ga u /kanali.");
        return 1;
    }
    if (isnull(params))
    {
        Msg_Usage(playerid, "/a [tekst] (admin chat)");
        return 1;
    }

    new rank[24], message[192];
    Staff_GetAdminRank(playerid, rank);
    format(message, sizeof(message), "[A] %s %s: %s", rank, Account_Name(playerid), params);
    Staff_SendToAdmins(message);
    return 1;
}

cmd:reports(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new body[2048], line[192], count;
    for (new i = 0; i < MAX_REPORTS; i++)
    {
        if (!g_Reports[i][rUsed])
        {
            continue;
        }

        format(line, sizeof(line), C_ADMIN "#%d " C_WHITE "%s [%d] -> %s [%d]: %s " C_GREY "(pre %d min)\n",
            i + 1, Account_Name(g_Reports[i][rReporter]), g_Reports[i][rReporter], Account_Name(g_Reports[i][rTarget]), g_Reports[i][rTarget], g_Reports[i][rReason],
            (gettime() - g_Reports[i][rCreatedAt]) / 60);
        strcat(body, line);
        count++;
    }

    if (count == 0)
    {
        strcopy(body, C_WHITE "Nema otvorenih reportova.");
    }
    else
    {
        strcat(body, "\n" C_GREY "Prihvati: /ar [broj]    Odbij: /rr [broj] [razlog]");
    }
    ShowPlayerDialog(playerid, DIALOG_ADMIN_REPORTS, DIALOG_STYLE_MSGBOX, SERVER_NAME " - Otvoreni reportovi", body, "Zatvori", "");
    return 1;
}

cmd:ar(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new number;
    if (sscanf(params, "d", number))
    {
        Msg_Usage(playerid, "/ar [broj reporta]");
        return 1;
    }

    new slot = number - 1;
    if (slot < 0 || slot >= MAX_REPORTS || !g_Reports[slot][rUsed])
    {
        Msg_Error(playerid, "Report #%d ne postoji.", number);
        return 1;
    }

    new reporter = g_Reports[slot][rReporter];
    g_Reports[slot][rUsed] = false;

    new rank[24], message[160];
    Staff_GetAdminRank(playerid, rank);

    Msg_Admin(reporter, "%s %s je preuzeo vas report i resava ga.", rank, Account_Name(playerid));
    format(message, sizeof(message), "[A] %s je preuzeo report #%d.", Account_Name(playerid), number);
    Staff_SendToAdmins(message);
    Staff_Log(playerid, "report_accept", reporter, g_Reports[slot][rReason]);
    return 1;
}

cmd:rr(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new number, reason[96];
    if (sscanf(params, "dS(Bez razloga)[96]", number, reason))
    {
        Msg_Usage(playerid, "/rr [broj reporta] [razlog]");
        return 1;
    }

    new slot = number - 1;
    if (slot < 0 || slot >= MAX_REPORTS || !g_Reports[slot][rUsed])
    {
        Msg_Error(playerid, "Report #%d ne postoji.", number);
        return 1;
    }

    new reporter = g_Reports[slot][rReporter];
    g_Reports[slot][rUsed] = false;

    new message[192];

    Msg_Admin(reporter, "Vas report je odbijen. Razlog: %s", reason);
    format(message, sizeof(message), "[A] %s je odbio report #%d. Razlog: %s", Account_Name(playerid), number, reason);
    Staff_SendToAdmins(message);
    Staff_Log(playerid, "report_reject", reporter, reason);
    return 1;
}

cmd:gethere(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/gethere [id ili ime]", "Ne mozete teleportovati samog sebe.");
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    Staff_TeleportTo(targetid, x + 1.0, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));

    Msg_Admin(targetid, "Admin %s vas je teleportovao do sebe.", Account_Name(playerid));
    Msg_Admin(playerid, "Teleportovali ste igraca %s do sebe.", Account_Name(targetid));
    Staff_Log(playerid, "gethere", targetid, "");
    return 1;
}

cmd:spec(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/spec [id ili ime]    Prekid: /specoff", "Ne mozete posmatrati samog sebe.");
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }
    if (g_Staff[targetid][sSpectating])
    {
        Msg_Error(playerid, "Taj igrac trenutno i sam posmatra nekoga.");
        return 1;
    }

    Staff_StartSpectating(playerid, targetid);

    Msg_Admin(playerid, "Posmatrate igraca %s [%d]. Prekid: /specoff", Account_Name(targetid), targetid);
    return 1;
}

cmd:specoff(playerid, params[])
{
    // An admin demoted while spectating must still be able to stop, so the rank is only checked when not spectating.
    if (!g_Staff[playerid][sSpectating])
    {
        if (!Staff_IsAdmin(playerid))
        {
            Msg_Error(playerid, "Nemate dozvolu za ovu komandu.");
        }
        else
        {
            Msg_Error(playerid, "Trenutno ne posmatrate nikoga.");
        }
        return 1;
    }

    Staff_StopSpectating(playerid);
    Msg_Admin(playerid, "Prestali ste da posmatrate.");
    return 1;
}

cmd:check(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/check [id ili ime]");
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }

    new Float:health, Float:armour, ip[16];
    GetPlayerHealth(targetid, health);
    GetPlayerArmour(targetid, armour);
    GetPlayerIp(targetid, ip, sizeof(ip));

    new played = g_Player[targetid][pPlayedSeconds] + gettime() - g_Player[targetid][pSessionStart];

    new body[1024], title[64];
    format(body, sizeof(body),
        C_SERVER "Podatak\t" C_SERVER "Vrednost\n" \
        C_GREY "Ime\t" C_WHITE "%s\n" \
        C_GREY "ID na serveru / broj naloga\t" C_WHITE "%d / #%d\n" \
        C_GREY "Pol i godine\t" C_WHITE "%s, %d god.\n" \
        C_GREY "Skin\t" C_WHITE "%d\n" \
        C_GREY "Nivo / respect\t" C_WHITE "%d / %d\n" \
        C_GREY "Sati igre\t" C_WHITE "%d h\n" \
        C_GREY "Novac / banka\t" C_GREEN "$%d " C_WHITE "/ " C_GREEN "$%d\n" \
        C_GREY "HP / armor\t" C_WHITE "%.0f / %.0f\n" \
        C_GREY "Enterijer / virtuelni svet\t" C_WHITE "%d / %d\n" \
        C_GREY "Admin\t" C_ADMIN "%s\n" \
        C_GREY "Helper\t" C_HELPER "%s\n" \
        C_GREY "VIP\t" C_WHITE "%s (%d dana)\n" \
        C_GREY "IP adresa\t" C_WHITE "%s",
        g_Player[targetid][pName],
        targetid, g_Player[targetid][pDbId],
        g_Player[targetid][pGender] == GENDER_FEMALE ? ("Zensko") : ("Musko"), g_Player[targetid][pAge],
        GetPlayerSkin(targetid),
        g_Player[targetid][pLevel], g_Player[targetid][pRespect],
        played / 3600,
        g_Player[targetid][pCash], g_Player[targetid][pBank],
        health, armour,
        GetPlayerInterior(targetid), GetPlayerVirtualWorld(targetid),
        g_AdminRankNames[g_Player[targetid][pAdminLevel]],
        g_HelperRankNames[g_Player[targetid][pHelperLevel]],
        g_VipNames[Vip_GetLevel(targetid)], Vip_IsVip(targetid) ? Vip_DaysLeft(targetid) : 0,
        ip);
    format(title, sizeof(title), SERVER_NAME " - Provera: %s", g_Player[targetid][pName]);
    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_TABLIST_HEADERS, title, body, "Zatvori", "");
    return 1;
}

cmd:freeze(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/freeze [id ili ime]    Odmrzavanje: /unfreeze", "Ne mozete zamrznuti samog sebe.");
    if (targetid == INVALID_PLAYER_ID || !Staff_CheckOutranks(playerid, targetid))
    {
        return 1;
    }

    TogglePlayerControllable(targetid, false);
    g_Staff[targetid][sFrozen] = true;

    Msg_Admin(targetid, "Admin %s vas je zamrznuo.", Account_Name(playerid));
    Msg_Admin(playerid, "Zamrzli ste igraca %s.", Account_Name(targetid));
    Staff_Log(playerid, "freeze", targetid, "");
    return 1;
}

cmd:unfreeze(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/unfreeze [id ili ime]");
    if (targetid == INVALID_PLAYER_ID)
    {
        return 1;
    }

    TogglePlayerControllable(targetid, true);
    g_Staff[targetid][sFrozen] = false;

    Msg_Admin(targetid, "Admin %s vas je odmrznuo.", Account_Name(playerid));
    Msg_Admin(playerid, "Odmrzli ste igraca %s.", Account_Name(targetid));
    Staff_Log(playerid, "unfreeze", targetid, "");
    return 1;
}

cmd:slap(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_TRIAL))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/slap [id ili ime]");
    if (targetid == INVALID_PLAYER_ID || !Staff_CheckOutranks(playerid, targetid))
    {
        return 1;
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(targetid, x, y, z);
    AC_SetPlayerPos(targetid, x, y, z + 5.0);
    PlayerPlaySound(targetid, 1190, x, y, z);

    Msg_Admin(targetid, "Admin %s vas je osamario.", Account_Name(playerid));
    Msg_Admin(playerid, "Osamarili ste igraca %s.", Account_Name(targetid));
    Staff_Log(playerid, "slap", targetid, "");
    return 1;
}

cmd:sethp(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    new targetid, Float:amount;
    if (sscanf(params, "uf", targetid, amount) || amount < 0.0 || amount > 100.0)
    {
        Msg_Usage(playerid, "/sethp [id ili ime] [0-100]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    SetPlayerHealth(targetid, amount);

    new details[48];
    Msg_Admin(playerid, "Postavili ste HP igraca %s na %.0f.", Account_Name(targetid), amount);
    format(details, sizeof(details), "vam je postavio HP na %.0f.", amount);
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%.0f", amount);
    Staff_Log(playerid, "sethp", targetid, details);
    return 1;
}

cmd:setarmour(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    new targetid, Float:amount;
    if (sscanf(params, "uf", targetid, amount) || amount < 0.0 || amount > 100.0)
    {
        Msg_Usage(playerid, "/setarmour [id ili ime] [0-100]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    AC_SetPlayerArmour(targetid, amount);

    new details[48];
    Msg_Admin(playerid, "Postavili ste armor igraca %s na %.0f.", Account_Name(targetid), amount);
    format(details, sizeof(details), "vam je postavio armor na %.0f.", amount);
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%.0f", amount);
    Staff_Log(playerid, "setarmour", targetid, details);
    return 1;
}

stock Staff_ShowTeleportCategories(playerid)
{
    new list[256];
    for (new i = 0; i < sizeof(g_GpsCategories); i++)
    {
        strcat(list, g_GpsCategories[i]);
        strcat(list, "\n");
    }
    ShowPlayerDialog(playerid, DIALOG_ADMIN_TELEPORT_CAT, DIALOG_STYLE_LIST, SERVER_NAME " - Teleport", list, "Izaberi", "Zatvori");
}

cmd:tp(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    // Real places from the GPS list come first, by the same categories as /gps; the fixed list is only a fallback until locations exist.
    new gps_list[4096];
    if (Gps_BuildList(playerid, -1, gps_list) > 0)
    {
        Staff_ShowTeleportCategories(playerid);
        return 1;
    }

    new list[512];
    for (new i = 0; i < sizeof(g_AdminTeleports); i++)
    {
        strcat(list, g_AdminTeleports[i][tName]);
        strcat(list, "\n");
    }
    ShowPlayerDialog(playerid, DIALOG_ADMIN_TELEPORT, DIALOG_STYLE_LIST, SERVER_NAME " - Teleport", list, "Teleport", "Zatvori");
    return 1;
}

cmd:ooc(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    g_GlobalOocEnabled = !g_GlobalOocEnabled;

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i))
        {
            Msg_Server(i, "Admin %s je %s globalni OOC chat (/o).", Account_Name(playerid), g_GlobalOocEnabled ? ("ukljucio") : ("iskljucio"));
        }
    }
    Staff_Log(playerid, g_GlobalOocEnabled ? ("ooc_on") : ("ooc_off"), INVALID_PLAYER_ID, "");
    return 1;
}

cmd:cc(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!Account_IsLoggedIn(i))
        {
            continue;
        }
        Chat_Clear(i);
        Msg_Admin(i, "Admin %s je obrisao chat.", Account_Name(playerid));
    }
    Staff_Log(playerid, "clear_chat", INVALID_PLAYER_ID, "");
    return 1;
}

cmd:ao(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }
    if (isnull(params))
    {
        Msg_Usage(playerid, "/ao [tekst] (admin obavestenje svima u chatu)");
        return 1;
    }

    new message[192];
    format(message, sizeof(message), "[ADMIN] %s: %s", Account_Name(playerid), params);
    Chat_SendToAll(COLOR_ADMIN, message);
    Staff_Log(playerid, "announce_chat", INVALID_PLAYER_ID, params);
    return 1;
}

cmd:fixveh(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid == 0)
    {
        Msg_Error(playerid, "Morate biti u vozilu.");
        return 1;
    }

    AC_RepairVehicle(vehicleid);
    Msg_Admin(playerid, "Vozilo je popravljeno.");
    Staff_Log(playerid, "fixveh", INVALID_PLAYER_ID, "");
    return 1;
}

cmd:jetpack(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_MANAGEMENT))
    {
        return 1;
    }
    // Someone who stepped off the jetpack gets it back instead of turning the power off.
    if (g_Staff[playerid][sJetpack] && GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK)
    {
        Staff_SetJetpack(playerid, false);
        Msg_Admin(playerid, "Jetpack je skinut.");
        Staff_Log(playerid, "jetpack_off", INVALID_PLAYER_ID, "");
        return 1;
    }
    if (IsPlayerInAnyVehicle(playerid))
    {
        Msg_Error(playerid, "Jetpack se uzima van vozila.");
        return 1;
    }
    Staff_SetJetpack(playerid, true);
    Msg_Admin(playerid, "Dobili ste jetpack. Ponovo /jetpack ga skida.");
    Staff_Log(playerid, "jetpack_on", INVALID_PLAYER_ID, "");
    return 1;
}

alias:jetpack("rocketman")

cmd:god(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_MANAGEMENT))
    {
        return 1;
    }
    Staff_SetGod(playerid, !g_Staff[playerid][sGod]);
    if (g_Staff[playerid][sGod])
    {
        Msg_Admin(playerid, "God mode je ukljucen: HP vam ne pada (vozilo nije zasticeno).");
    }
    else
    {
        Msg_Admin(playerid, "God mode je iskljucen, HP je 100.");
    }
    Staff_Log(playerid, g_Staff[playerid][sGod] ? ("god_on") : ("god_off"), INVALID_PLAYER_ID, "");
    return 1;
}

cmd:flip(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid == 0)
    {
        Msg_Error(playerid, "Morate biti u vozilu.");
        return 1;
    }

    // Setting the Z angle also resets the X/Y rotation, which puts the vehicle back on its wheels.
    new Float:angle;
    GetVehicleZAngle(vehicleid, angle);
    SetVehicleZAngle(vehicleid, angle);
    Msg_Admin(playerid, "Vozilo je ispravljeno.");
    return 1;
}

cmd:disarm(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_ADMIN))
    {
        return 1;
    }

    new targetid = Staff_ParseTarget(playerid, params, "/disarm [id ili ime] (oduzima svo oruzje)");
    if (targetid == INVALID_PLAYER_ID || !Staff_CheckOutranks(playerid, targetid))
    {
        return 1;
    }

    AC_ResetPlayerWeapons(targetid);

    Msg_Admin(playerid, "Oduzeli ste svo oruzje igracu %s.", Account_Name(targetid));
    Staff_NotifyTarget(playerid, targetid, "vam je oduzeo svo oruzje.");
    Staff_Log(playerid, "disarm", targetid, "");
    return 1;
}

cmd:ann(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }
    if (isnull(params) || strlen(params) > 100)
    {
        Msg_Usage(playerid, "/ann [tekst do 100 karaktera] (veliko obavestenje na sredini ekrana)");
        return 1;
    }

    // A stray ~ is a broken game text colour code and can crash clients, so the admin's text never carries any.
    new text[101];
    strcopy(text, params);
    for (new i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '~')
        {
            text[i] = '-';
        }
    }

    GameTextForAll("~w~%s", 6000, 3, text);
    Staff_Log(playerid, "announce_screen", INVALID_PLAYER_ID, params);
    return 1;
}

cmd:settime(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new hour;
    if (sscanf(params, "d", hour) || hour < -1 || hour > 23)
    {
        Msg_Usage(playerid, "/settime [sat 0-23, ili -1 za stvarno vreme]");
        return 1;
    }

    Time_SetOverride(hour);

    new details[16];
    format(details, sizeof(details), "%d", hour);
    if (hour == -1)
    {
        Msg_Admin(playerid, "Vreme na serveru ponovo prati stvarno vreme.");
    }
    else
    {
        Msg_Admin(playerid, "Vreme na serveru je zadrzano na %02d:00. Povratak na stvarno vreme: /settime -1", hour);
    }
    Staff_Log(playerid, "settime", INVALID_PLAYER_ID, details);
    return 1;
}

cmd:setweather(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new weather;
    if (sscanf(params, "d", weather) || weather < 0 || weather > 45)
    {
        Msg_Usage(playerid, "/setweather [id 0-45] (npr. 1 suncano, 8 kisa, 9 magla, 16 oluja)");
        return 1;
    }

    SetWeather(weather);

    new details[16];
    format(details, sizeof(details), "%d", weather);
    Msg_Admin(playerid, "Vremenske prilike su postavljene na %d.", weather);
    Staff_Log(playerid, "setweather", INVALID_PLAYER_ID, details);
    return 1;
}

cmd:gotopos(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new Float:x, Float:y, Float:z, interior;
    if (sscanf(params, "fffD(0)", x, y, z, interior))
    {
        Msg_Usage(playerid, "/gotopos [x] [y] [z] [enterijer, opciono]");
        return 1;
    }

    Staff_TeleportTo(playerid, x, y, z, interior, GetPlayerVirtualWorld(playerid));
    Msg_Admin(playerid, "Teleportovani ste na %.2f, %.2f, %.2f (enterijer %d).", x, y, z, interior);
    return 1;
}

cmd:mypos(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);
    Msg_Admin(playerid, "Pozicija: %.2f, %.2f, %.2f  ugao: %.1f  enterijer: %d  svet: %d", x, y, z, angle, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
    return 1;
}

cmd:setskin(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new targetid, skin;
    if (sscanf(params, "ud", targetid, skin) || skin < 0 || skin > 311 || skin == 74)
    {
        Msg_Usage(playerid, "/setskin [id ili ime] [skin 0-311]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    g_Player[targetid][pSkin] = skin;
    SetPlayerSkin(targetid, skin);

    new details[48];
    Msg_Admin(playerid, "Postavili ste skin %d igracu %s.", skin, Account_Name(targetid));
    format(details, sizeof(details), "vam je postavio skin %d.", skin);
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%d", skin);
    Staff_Log(playerid, "setskin", targetid, details);
    return 1;
}

cmd:setint(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new targetid, interior;
    if (sscanf(params, "ud", targetid, interior) || interior < 0 || interior > 255)
    {
        Msg_Usage(playerid, "/setint [id ili ime] [enterijer 0-255]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    SetPlayerInterior(targetid, interior);

    new details[48];
    Msg_Admin(playerid, "Postavili ste enterijer %d igracu %s.", interior, Account_Name(targetid));
    format(details, sizeof(details), "vam je postavio enterijer %d.", interior);
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%d", interior);
    Staff_Log(playerid, "setint", targetid, details);
    return 1;
}

cmd:setvw(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new targetid, world;
    if (sscanf(params, "ud", targetid, world) || world < 0)
    {
        Msg_Usage(playerid, "/setvw [id ili ime] [virtuelni svet]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    SetPlayerVirtualWorld(targetid, world);

    new details[48];
    Msg_Admin(playerid, "Postavili ste virtuelni svet %d igracu %s. Vi ste u svetu %d.", world, Account_Name(targetid), GetPlayerVirtualWorld(playerid));
    format(details, sizeof(details), "vam je postavio virtuelni svet %d.", world);
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%d", world);
    Staff_Log(playerid, "setvw", targetid, details);
    return 1;
}

cmd:veh(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    new model;
    if (sscanf(params, "d", model) || model < 400 || model > 611)
    {
        Msg_Usage(playerid, "/veh [model 400-611]    Brisanje: /dveh");
        return 1;
    }

    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);

    // The colour is picked once here instead of passing -1, so it is the same for everyone and stays the same.
    new colour1, colour2;
    GetRandomVehicleColourPair(model, colour1, colour2);
    new vehicleid = AC_CreateVehicle(model, x, y, z + 0.5, angle, colour1, colour2, -1);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        Msg_Error(playerid, "Vozilo nije moguce napraviti.");
        return 1;
    }

    g_IsAdminVehicle[vehicleid] = true;
    g_AdminVehicleOwner[vehicleid] = playerid;
    Veh_SetLabel(vehicleid, "[ADMIN]", COLOR_ADMIN_TAG);
    LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
    SetVehicleParamsEx(vehicleid, 1, 1, 0, 0, 0, 0, 0);
    PutPlayerInVehicle(playerid, vehicleid, 0);

    new details[16];
    format(details, sizeof(details), "model %d", model);
    Msg_Admin(playerid, "Napravili ste admin vozilo (model %d). Brisanje: /dveh", model);
    Staff_Log(playerid, "veh", INVALID_PLAYER_ID, details);
    return 1;
}

cmd:dveh(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_SENIOR))
    {
        return 1;
    }

    if (!isnull(params) && !strcmp(params, "sva", true))
    {
        Msg_Admin(playerid, "Obrisano admin vozila: %d.", Staff_DestroyAdminVehicles(false));
        return 1;
    }

    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid == 0 || !g_IsAdminVehicle[vehicleid])
    {
        Msg_Usage(playerid, "/dveh (dok sedite u admin vozilu) ili /dveh sva");
        return 1;
    }

    Staff_DestroyAdminVehicle(vehicleid);
    Msg_Admin(playerid, "Admin vozilo je obrisano.");
    return 1;
}

// Glavni admin can set any helper level; Glavni helper runs the helper ranks below their own (levels 0-2).
cmd:makehelper(playerid, params[])
{
    new bool:as_head_helper = !Staff_IsAdmin(playerid) && g_Player[playerid][pHelperLevel] >= HELPER_LEVEL_HEAD;

    if (as_head_helper)
    {
        if (!Staff_CheckHelper(playerid, HELPER_LEVEL_HEAD))
        {
            return 1;
        }
    }
    else if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new max_level = as_head_helper ? HELPER_LEVEL_SENIOR : HELPER_LEVEL_HEAD;

    new targetid, level;
    if (sscanf(params, "ud", targetid, level) || level < 0 || level > max_level)
    {
        Msg_Usage(playerid, "/makehelper [id ili ime] [0-%d] (0 = skidanje)", max_level);
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid, as_head_helper ? ("Ne mozete menjati sopstveni helper nivo.") : ("")))
    {
        return 1;
    }
    if (as_head_helper && (Staff_IsAdmin(targetid) || g_Player[targetid][pHelperLevel] >= HELPER_LEVEL_HEAD))
    {
        Msg_Error(playerid, "Ne mozete menjati status ovom clanu tima.");
        return 1;
    }
    // A player is either an admin or a helper; admins already have every helper command.
    if (level > 0 && Staff_IsAdmin(targetid))
    {
        Msg_Error(playerid, "Taj igrac je %s i vec ima sve helper komande. Da bi bio helper, prvo mu skinite admin (/makeadmin %d 0).", g_AdminRankNames[g_Player[targetid][pAdminLevel]], targetid);
        return 1;
    }

    g_Player[targetid][pHelperLevel] = level;
    if (level == 0)
    {
        g_Staff[targetid][sHelperDuty] = false;
        Staff_UpdateLook(targetid);
    }
    Account_Save(targetid);

    new message[160], details[16];

    if (level == 0)
    {
        format(message, sizeof(message), "%s vam je oduzeo helper status.", Account_Name(playerid));
        Staff_MessageAs(playerid, targetid, message);
        format(message, sizeof(message), "[H] %s je oduzeo helper status igracu %s.", Account_Name(playerid), Account_Name(targetid));
    }
    else
    {
        format(message, sizeof(message), "%s vas je postavio za: %s. Komande: /hhelp", Account_Name(playerid), g_HelperRankNames[level]);
        Staff_MessageAs(playerid, targetid, message);
        format(message, sizeof(message), "[H] %s je postavio %s za: %s.", Account_Name(playerid), Account_Name(targetid), g_HelperRankNames[level]);
    }
    Staff_SendToHelpers(message);
    format(details, sizeof(details), "%d", level);
    Staff_Log(playerid, "makehelper", targetid, details);
    return 1;
}

cmd:setlevel(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new targetid, level;
    if (sscanf(params, "ud", targetid, level) || level < 1 || level > 100)
    {
        Msg_Usage(playerid, "/setlevel [id ili ime] [nivo 1-100]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    g_Player[targetid][pLevel] = level;
    // A lower level needs less respect, so old respect could jump several levels on the next payday.
    if (g_Player[targetid][pRespect] >= Payday_RespectNeeded(targetid))
    {
        g_Player[targetid][pRespect] = 0;
    }
    SetPlayerScore(targetid, level);
    Account_Save(targetid);

    new details[16];
    Msg_Admin(targetid, "Admin %s vam je postavio nivo na %d.", Account_Name(playerid), level);
    Msg_Admin(playerid, "Postavili ste nivo %d igracu %s.", level, Account_Name(targetid));
    format(details, sizeof(details), "%d", level);
    Staff_Log(playerid, "setlevel", targetid, details);
    return 1;
}

cmd:setrespect(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new targetid, respect;
    if (sscanf(params, "ud", targetid, respect) || respect < 0)
    {
        Msg_Usage(playerid, "/setrespect [id ili ime] [respect]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return 1;
    }

    // Respect at or above the next level's need would turn into several levels at once on the next payday.
    if (respect >= Payday_RespectNeeded(targetid))
    {
        Msg_Error(playerid, "Respect mora biti manji od %d (koliko treba za nivo %d). Za veci nivo koristite /setlevel.", Payday_RespectNeeded(targetid), g_Player[targetid][pLevel] + 1);
        return 1;
    }

    g_Player[targetid][pRespect] = respect;
    Account_Save(targetid);

    new details[48];
    Msg_Admin(playerid, "Postavili ste respect %d igracu %s.", respect, Account_Name(targetid));
    format(details, sizeof(details), "vam je postavio respect na %d.", respect);
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%d", respect);
    Staff_Log(playerid, "setrespect", targetid, details);
    return 1;
}

cmd:setname(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }

    new targetid, new_name[MAX_PLAYER_NAME + 1];
    if (sscanf(params, "us[25]", targetid, new_name))
    {
        Msg_Usage(playerid, "/setname [id ili ime] [Novo_Ime]");
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid) || !Staff_CheckOutranks(playerid, targetid))
    {
        return 1;
    }
    if (!Account_IsValidRpName(new_name) && g_Player[playerid][pAdminLevel] < ADMIN_LEVEL_OWNER)
    {
        Msg_Error(playerid, "Novo ime mora biti u formatu Ime_Prezime.");
        return 1;
    }

    new query[128];
    mysql_format(g_SQL, query, sizeof(query), "SELECT 1 FROM `accounts` WHERE `name` = '%e' LIMIT 1", new_name);
    mysql_tquery(g_SQL, query, "OnStaffSetNameCheck", "ddds", playerid, targetid, g_AccountRace[targetid], new_name);
    return 1;
}

forward OnStaffSetNameCheck(playerid, targetid, target_race, const new_name[]);
public OnStaffSetNameCheck(playerid, targetid, target_race, const new_name[])
{
    if (target_race != g_AccountRace[targetid] || !Account_IsLoggedIn(playerid))
    {
        return 1;
    }
    if (cache_num_rows() > 0)
    {
        Msg_Error(playerid, "Ime %s je vec zauzeto.", new_name);
        return 1;
    }
    if (SetPlayerName(targetid, new_name) != 1)
    {
        Msg_Error(playerid, "Ime %s nije moguce postaviti (zauzeto ili neispravno).", new_name);
        return 1;
    }

    new old_name[MAX_PLAYER_NAME + 1];
    strcopy(old_name, g_Player[targetid][pName]);
    strcopy(g_Player[targetid][pName], new_name, MAX_PLAYER_NAME + 1);

    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `name` = '%e' WHERE `id` = %d", new_name, g_Player[targetid][pDbId]);
    mysql_tquery(g_SQL, query);
    House_RenameOwner(g_Player[targetid][pDbId], new_name);
    Biz_RenameOwner(g_Player[targetid][pDbId], new_name);

    Msg_Admin(targetid, "Admin %s vam je promenio ime u %s. Od sada se prijavljujete sa tim imenom.", Account_Name(playerid), new_name);
    Msg_Admin(playerid, "Promenili ste ime %s u %s.", old_name, new_name);

    new details[64];
    format(details, sizeof(details), "%s -> %s", old_name, new_name);
    Staff_Log(playerid, "setname", targetid, details);
    return 1;
}

cmd:makeadmin(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_MANAGEMENT))
    {
        return 1;
    }

    // Management can hand out up to Glavni admin; only the owner can create Menadzment.
    new max_level = (g_Player[playerid][pAdminLevel] >= ADMIN_LEVEL_OWNER) ? ADMIN_LEVEL_MANAGEMENT : ADMIN_LEVEL_HEAD;

    new targetid, level;
    if (sscanf(params, "ud", targetid, level) || level < 0 || level > max_level)
    {
        Msg_Usage(playerid, "/makeadmin [id ili ime] [0-%d] (0 = skidanje)", max_level);
        return 1;
    }
    if (!Staff_CheckTarget(playerid, targetid, "Ne mozete menjati sopstveni admin nivo.") || !Staff_CheckOutranks(playerid, targetid))
    {
        return 1;
    }

    // Promoting a helper to admin replaces the helper rank, since admins have every helper command.
    new bool:removed_helper = (level > 0 && g_Player[targetid][pHelperLevel] > 0);
    if (removed_helper)
    {
        g_Player[targetid][pHelperLevel] = 0;
        g_Staff[targetid][sHelperDuty] = false;
    }

    g_Player[targetid][pAdminLevel] = level;
    if (level == 0)
    {
        g_Staff[targetid][sAdminDuty] = false;
    }
    if (level < ADMIN_LEVEL_MANAGEMENT || !Staff_IsAdminOnDuty(targetid))
    {
        Staff_EndPowers(targetid);
    }
    Staff_UpdateLook(targetid);
    Account_Save(targetid);

    if (removed_helper)
    {
        Msg_Info(playerid, "Helper status igraca je uklonjen, jer admin vec ima sve helper komande.");
    }

    new message[160], details[16];

    if (level == 0)
    {
        Msg_Admin(targetid, "%s vam je oduzeo admin status.", Account_Name(playerid));
        format(message, sizeof(message), "[A] %s je oduzeo admin status igracu %s.", Account_Name(playerid), Account_Name(targetid));
    }
    else
    {
        Msg_Admin(targetid, "%s vas je postavio za: %s. Komande: /ahelp", Account_Name(playerid), g_AdminRankNames[level]);
        format(message, sizeof(message), "[A] %s je postavio %s za: %s.", Account_Name(playerid), Account_Name(targetid), g_AdminRankNames[level]);
    }
    Staff_SendToAdmins(message);
    format(details, sizeof(details), "%d", level);
    Staff_Log(playerid, "makeadmin", targetid, details);
    return 1;
}

cmd:gmx(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_MANAGEMENT))
    {
        return 1;
    }

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (Account_IsLoggedIn(i))
        {
            Msg_Server(i, "Server se restartuje. Vasi podaci su sacuvani, ponovo se povezite za par sekundi.");
        }
    }
    Staff_Log(playerid, "gmx", INVALID_PLAYER_ID, "");
    SendRconCommand("gmx");
    return 1;
}

// Cash or the bank account; the owner can also take money away with a negative amount.
static stock Staff_GiveMoney(playerid, const params[], bool:bank)
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_OWNER))
    {
        return;
    }

    new targetid, amount;
    if (sscanf(params, "ud", targetid, amount) || amount == 0)
    {
        Msg_Usage(playerid, "/%s [id ili ime] [iznos] (negativan iznos oduzima)", bank ? ("givebank") : ("givemoney"));
        return;
    }
    if (!Staff_CheckTarget(playerid, targetid))
    {
        return;
    }

    if (bank)
    {
        Money_GiveBank(targetid, amount, "admin /givebank", g_Player[playerid][pDbId]);
    }
    else
    {
        Money_GiveCash(targetid, amount, "admin /givemoney", g_Player[playerid][pDbId]);
    }
    Account_Save(targetid);

    new details[64];
    Msg_Admin(playerid, "Dali ste $%d igracu %s (%s). Sada ima $%d.", amount, Account_Name(targetid), bank ? ("racun") : ("gotovina"), bank ? g_Player[targetid][pBank] : g_Player[targetid][pCash]);
    format(details, sizeof(details), "vam je %s $%d%s.", amount > 0 ? ("dao") : ("oduzeo"), amount > 0 ? amount : -amount, bank ? (" na racunu") : (""));
    Staff_NotifyTarget(playerid, targetid, details);
    format(details, sizeof(details), "%d%s", amount, bank ? (" banka") : (""));
    Staff_Log(playerid, bank ? ("givebank") : ("givemoney"), targetid, details);
}

cmd:givemoney(playerid, params[])
{
    Staff_GiveMoney(playerid, params, false);
    return 1;
}

cmd:givebank(playerid, params[])
{
    Staff_GiveMoney(playerid, params, true);
    return 1;
}

cmd:ahelp(playerid, params[])
{
    if (!Staff_IsAdmin(playerid))
    {
        Msg_Error(playerid, "Nemate dozvolu za ovu komandu.");
        return 1;
    }

    new level = g_Player[playerid][pAdminLevel], body[4096];

    strcat(body, C_ADMIN "1 - Admin pocetnik\n" C_WHITE "/aduty /a /reports /ar /rr /goto /gethere /spec /specoff /check /freeze /unfreeze /slap\n/kick /mute /unmute /ajail (do 30 min) /unjail /warns /aclog /kanali\nVozila: /vinfo /gotoveh /atune (admin vozila) /izmenivozilo [id] (meni)    Kuce: /kinfo [id] /kuce /gotokuca\nFirme: /finfo [id] /firme /gotofirma\n" C_SERVER "/aigrac [igrac]" C_WHITE " - sve opcije za igraca u jednom meniju\n\n");
    if (level >= ADMIN_LEVEL_ADMIN)
    {
        strcat(body, C_ADMIN "2 - Admin\n" C_WHITE "/sethp /setarmour /tp /gotoulaz /ooc /cc /ao /fixveh /flip /disarm\n/ban (do 7 dana) /warn /ajail (bez ogranicenja)\nVozila: /getveh /respawnveh /resettablice [id] [tablica] (nasumicne ili sopstvene)\nIgrac: /proveriinv (inventar) /proverigepek [id vozila] /kazne [igrac] /odblokirajpin\n\n");
    }
    if (level >= ADMIN_LEVEL_SENIOR)
    {
        strcat(body, C_ADMIN "3 - Visi admin\n" C_WHITE "/setskin /setint /setvw /veh /dveh /ann /settime /setweather /gotopos /mypos\n/ban (i trajno) /oban /banip /unban /unwarn\nVozila: /resetvozila [sekunde] /setgorivo /atune (i licna vozila)\n\n");
    }
    if (level >= ADMIN_LEVEL_HEAD)
    {
        strcat(body, C_ADMIN "4 - Glavni admin\n" C_WHITE "/makehelper /setlevel /setrespect /setglad /setname /pmspy\n" \
            "Ulazi: /napraviulaz /izmeniulaz (i strelica) /obrisiulaz /ulazi    Mesta: /napravimesto /obrisimesto /mesta\nGPS: /dodajgps /obrisigps    Vozila: /dajvozilo /obrisivozilo /setmesta [vozila|kuce|namestaj|firme]    Auto skola: /setdozvola /rutaskole (meni rute)\nKamere: /napravikameru /obrisikameru /kamere /izmenikameru [id]    Rent: /napravirent [cena] (u admin vozilu) /obrisirent\n" \
            "Kuce: /napravikucu [cena] [nivo] /izmenikucu [id] (meni: garaza, izlaz, enterijer, oduzmi...) /obrisikucu /kuce /gotokuca\n" \
            "Firme: /napravifirmu [cena] /izmenifirmu [id] (meni: cena, tip, enterijer, ime, roba, ulaz, izlaz, oduzmi) /obrisifirmu /firme /enterijerifirmi\n" \
            "Kamiondzija: /ture (lista i izmena) /napravituru [plata] [skill] [ime] /izmenituru [id]\nPoslovi: /setskill [igrac] (bira se posao, pa skill)\n" \
            "Frakcije: /frakcije /napravifrakciju [tip] [ime] /izmenifrakciju [id] /makeleader [igrac] [frakcija] /setfrakcija [igrac] [frakcija] [rank]\n" \
            "/fvozilo [frakcija] [model] [boja1] [boja2] /izmenivozilo [id] (parking, boja, brisanje) /obrisifvozilo\nVlada: /setbudzet [iznos] (gradska kasa) /porezgranice [min] [max] (granice poreza za gradonacelnika)\n" \
            "Izmene: /izmenivozilo (sve opcije) /izmenimesto [id] /izmenigps [id]    Auto pijaca: /pijaca (meni)\n" \
            "Igrac: /dajpredmet /uzmipredmet /setlicna /ponistikazne\n" C_GREY "/izmeniulaz [id], /dodajgps i /setvip [igrac] bez ostalih parametara otvaraju meni\n\n");
    }
    if (level >= ADMIN_LEVEL_MANAGEMENT)
    {
        strcat(body, C_ADMIN "5 - Menadzment\n" C_WHITE "/makeadmin /gmx /happyhour [broj plata] /jetpack (ili /rocketman) /god\n\n");
    }
    if (level >= ADMIN_LEVEL_OWNER)
    {
        strcat(body, C_ADMIN "6 - Vlasnik\n" C_WHITE "/givemoney (gotovina) /givebank (racun) /dozvoliime /zabraniime /setvip\n\n");
    }
    if (level < ADMIN_LEVEL_OWNER)
    {
        strcat(body, C_GREY "Prikazane su komande do vaseg nivoa. Visi nivoi dobijaju jos komandi.\n");
    }
    strcat(body, C_GREY "Komande rade samo na admin duznosti (/aduty), osim /a.");

    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_MSGBOX, SERVER_NAME " - Admin komande", body, "Zatvori", "");
    return 1;
}

cmd:hhelp(playerid, params[])
{
    if (!Staff_IsStaff(playerid))
    {
        Msg_Error(playerid, "Nemate dozvolu za ovu komandu.");
        return 1;
    }

    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_MSGBOX, SERVER_NAME " - Helper komande",
        C_HELPER "1 - Helper\n" C_WHITE "/hduty /hc /odg\n\n" \
        C_HELPER "2 - Iskusni helper\n" C_WHITE "/goto /nmute /unnmute\n\n" \
        C_HELPER "3 - Glavni helper\n" C_WHITE "/makehelper (postavlja helpere nivoa 1-2)\n\n" \
        C_GREY "Komande rade na helper duznosti (/hduty), osim /hc.\n" \
        "Helperi ne kaznjavaju: prekrsaje prijavite adminima preko /report.",
        "Zatvori", "");
    return 1;
}
