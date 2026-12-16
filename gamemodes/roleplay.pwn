#include <open.mp>

#undef MAX_PLAYERS
#define MAX_PLAYERS (50)

// Dialog bodies are built in local arrays; the default stack (4096 cells) gets tight as systems grow.
#pragma dynamic 16384

#include <a_mysql>
#include <sscanf2>
#include <streamer>
#include <samp_bcrypt>
#include <Pawn.CMD>
// Only the raw collision queries are used, not the include's own object list.
#define MAX_CA_OBJECTS (1)
#include <colandreas>

#include "core/config.inc"
#include "core/economy.inc"
#include "core/colors.inc"
#include "core/messages.inc"
#include "core/dialogs.inc"
#include "core/utils.inc"
#include "core/database.inc"

#include "modules/account/account_data.inc"
#include "modules/staff/staff_data.inc"
#include "modules/anticheat/ac_data.inc"
#include "modules/vip/vip_data.inc"
#include "modules/channel/channel_data.inc"
#include "modules/settings/settings_data.inc"
#include "modules/preview/preview_data.inc"
#include "modules/door/door_data.inc"
#include "modules/point/point_data.inc"
#include "modules/money/money_data.inc"
#include "modules/inventory/inventory_data.inc"
#include "modules/inventory/accessories_data.inc"
#include "modules/vehicle/vehicle_data.inc"
#include "modules/license/license_data.inc"
#include "modules/job/job_data.inc"
#include "modules/faction/faction_data.inc"
#include "modules/house/house_data.inc"
#include "modules/business/business_data.inc"
#include "modules/vehicle/vehicle_names.inc"
#include "modules/health/hunger_data.inc"
#include "modules/help/cmd_menu.inc"
#include "modules/world/checkpoint.inc"
#include "modules/world/zones.inc"
#include "modules/world/gps.inc"
#include "modules/world/collision.inc"

#include "modules/account/account_impl.inc"
#include "modules/account/account_cmds.inc"

#include "modules/chat/chat_impl.inc"
#include "modules/chat/chat_cmds.inc"

#include "modules/staff/staff_impl.inc"
#include "modules/staff/staff_cmds_player.inc"
#include "modules/staff/staff_cmds_helper.inc"
#include "modules/staff/staff_cmds_admin.inc"
#include "modules/staff/staff_punish.inc"
#include "modules/staff/staff_menu.inc"

#include "modules/anticheat/ac_impl.inc"
#include "modules/anticheat/ac_vehicle.inc"
#include "modules/anticheat/ac_cmds.inc"

#include "modules/vip/vip_impl.inc"
#include "modules/vip/vip_cmds.inc"

#include "modules/channel/channel_impl.inc"
#include "modules/channel/channel_cmds.inc"

#include "modules/preview/preview_impl.inc"

#include "modules/door/door_impl.inc"
#include "modules/door/door_cmds.inc"

#include "modules/point/point_impl.inc"

#include "modules/money/money_impl.inc"
#include "modules/money/bank_account.inc"
#include "modules/money/begging.inc"
#include "modules/gamble/bets.inc"
#include "modules/gamble/lottery.inc"
#include "modules/money/money_cmds.inc"
#include "modules/money/payday.inc"

#include "modules/world/time.inc"
#include "modules/world/hud.inc"
#include "modules/health/hunger.inc"
#include "modules/health/respawn.inc"

#include "modules/cityhall/cityhall.inc"

#include "modules/inventory/inventory_impl.inc"
#include "modules/inventory/accessories.inc"
#include "modules/inventory/inventory_admin.inc"
#include "modules/phone/phone.inc"
#include "modules/settings/settings.inc"

#include "modules/vehicle/vehicle_impl.inc"
#include "modules/vehicle/fuel.inc"
#include "modules/vehicle/safety.inc"
#include "modules/vehicle/garages.inc"
#include "modules/vehicle/trunk.inc"
#include "modules/vehicle/registration.inc"
#include "modules/vehicle/tuning.inc"
#include "modules/vehicle/plates.inc"
#include "modules/vehicle/fines.inc"
#include "modules/vehicle/cameras.inc"
#include "modules/vehicle/market.inc"
#include "modules/vehicle/offers.inc"
#include "modules/vehicle/vehicle_cmds.inc"
#include "modules/vehicle/speedometer.inc"
#include "modules/vehicle/rent.inc"
#include "modules/license/license.inc"
#include "modules/job/job.inc"
#include "modules/job/job_skill.inc"
#include "modules/job/mechanic.inc"
#include "modules/job/trucker.inc"
#include "modules/faction/faction.inc"
#include "modules/faction/taxi.inc"
#include "modules/faction/government.inc"
#include "modules/faction/police.inc"
#include "modules/house/house.inc"
#include "modules/house/house_safe.inc"
#include "modules/house/house_room.inc"
#include "modules/house/house_view.inc"
#include "modules/house/wardrobe.inc"
#include "modules/house/stash.inc"
#include "modules/house/placement.inc"
#include "modules/house/furniture.inc"
#include "modules/business/business.inc"
#include "modules/account/slots.inc"
#include "modules/inventory/clothes.inc"
#include "modules/inventory/storage.inc"

#include "modules/help/help_cmds.inc"

#include "maps/maps.inc"

main() {}

public OnGameModeInit()
{
    SendRconCommand("name " SERVER_HOSTNAME);
    SetGameModeText(SERVER_MODE_TEXT);

    if (!Database_Connect())
    {
        print("[SERVER] Shutting down: no database connection.");
        SendRconCommand("exit");
        return 1;
    }

    DisableInteriorEnterExits();
    EnableStuntBonusForAll(false);
    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    ManualVehicleEngineAndLights();

    Collision_Init();
    Account_Init();
    Staff_Init();
    Punish_Init();
    AC_Init();
    Vip_Init();
    Door_Init();
    Point_Init();
    Money_Init();
    Beg_Init();
    Lottery_Init();
    Payday_Init();
    Gps_Init();
    Time_Init();
    Hud_Init();
    Hunger_Init();
    Inv_Init();
    Phone_Init();
    Veh_Init();
    Fine_Init();
    Cam_Init();
    Garage_Init();
    Trunk_Init();
    Plate_Init();
    Market_Init();
    Offer_Init();
    Lic_Init();
    Job_Init();
    JobSkill_Init();
    Mech_Init();
    Truck_Init();
    Fac_Init();
    City_Init();
    Police_Init();
    House_Init();
    Biz_Init();
    Rent_Init();
    Speedo_Init();
    Safety_Init();
    Maps_Init();

    printf("[SERVER] %s gamemode loaded.", SERVER_NAME);
    return 1;
}

public OnGameModeExit()
{
    Speedo_Exit();
    Safety_Exit();
    Veh_Exit();
    Phone_Exit();
    Inv_Exit();
    Hunger_Exit();
    Hud_Exit();
    Time_Exit();
    Lottery_Exit();
    Beg_Exit();
    Payday_Exit();
    Vip_Exit();
    Lic_Exit();
    AC_Exit();
    Police_Exit();
    Punish_Exit();
    Account_Exit();
    Database_Disconnect();
    return 1;
}

public OnPlayerConnect(playerid)
{
    Utils_OnPlayerConnect(playerid);
    AC_OnPlayerConnect(playerid);
    Vip_OnPlayerConnect(playerid);
    Preview_OnPlayerConnect(playerid);
    Door_OnPlayerConnect(playerid);
    Checkpoint_OnPlayerConnect(playerid);
    Gps_OnPlayerConnect(playerid);
    Hud_OnPlayerConnect(playerid);
    Hunger_OnPlayerConnect(playerid);
    Inv_OnPlayerConnect(playerid);
    Acc_OnPlayerConnect(playerid);
    Phone_OnPlayerConnect(playerid);
    Speedo_OnPlayerConnect(playerid);
    Safety_OnPlayerConnect(playerid);
    Veh_OnPlayerConnect(playerid);
    Fine_OnPlayerConnect(playerid);
    Plate_OnPlayerConnect(playerid);
    Fuel_OnPlayerConnect(playerid);
    Lic_OnPlayerConnect(playerid);
    Job_OnPlayerConnect(playerid);
    JobSkill_OnPlayerConnect(playerid);
    House_OnPlayerConnect(playerid);
    Biz_OnPlayerConnect(playerid);
    Store_OnPlayerConnect(playerid);
    Place_OnPlayerConnect(playerid);
    Respawn_OnPlayerConnect(playerid);
    Mech_OnPlayerConnect(playerid);
    Truck_OnPlayerConnect(playerid);
    Fac_OnPlayerConnect(playerid);
    Police_OnPlayerConnect(playerid);
    Rent_OnPlayerConnect(playerid);
    Offer_OnPlayerConnect(playerid);
    Bet_OnPlayerConnect(playerid);
    Beg_OnPlayerConnect(playerid);
    Lottery_OnPlayerConnect(playerid);
    Staff_OnPlayerConnect(playerid);
    Maps_OnPlayerConnect(playerid);
    Account_OnPlayerConnect(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    Lic_OnPlayerDisconnect(playerid);
    Mech_OnPlayerDisconnect(playerid);
    Truck_OnPlayerDisconnect(playerid);
    Police_OnPlayerDisconnect(playerid);
    Fac_OnPlayerDisconnect(playerid);
    House_OnPlayerDisconnect(playerid);
    Place_Stop(playerid);
    Rent_OnPlayerDisconnect(playerid);
    Fuel_CancelCanister(playerid);
    Tune_Close(playerid);
    Gps_OnPlayerDisconnect(playerid);
    Phone_OnPlayerDisconnect(playerid);
    Beg_OnPlayerDisconnect(playerid);
    Staff_OnPlayerDisconnect(playerid);
    Veh_OnPlayerDisconnect(playerid);
    Account_OnPlayerDisconnect(playerid);
    return 1;
}

public OnPlayerRequestClass(playerid, classid)
{
    Account_OnPlayerRequestClass(playerid);
    return 1;
}

public OnPlayerRequestSpawn(playerid)
{
    return Account_IsLoggedIn(playerid) ? 1 : 0;
}

public OnPlayerSpawn(playerid)
{
    AC_OnPlayerSpawn(playerid);
    Account_OnPlayerSpawn(playerid);
    House_OnPlayerSpawn(playerid);
    Respawn_OnPlayerSpawn(playerid);
    Staff_OnPlayerSpawn(playerid);
    Punish_OnPlayerSpawn(playerid);
    Police_OnPlayerSpawn(playerid);
    Utils_PreloadAnimations(playerid);
    Acc_OnPlayerSpawn(playerid);
    Time_Apply(playerid);
    Hud_Refresh(playerid);
    return 1;
}

public OnPlayerUpdate(playerid)
{
    Payday_OnPlayerUpdate(playerid);
    return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{
    Checkpoint_OnPlayerEnter(playerid);
    return 1;
}

public OnPlayerEnterRaceCheckpoint(playerid)
{
    Lic_OnPlayerEnterRaceCP(playerid);
    return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
    Account_OnPlayerTakeDamage(playerid, issuerid, weaponid);
    return 1;
}

public OnPlayerEnterDynamicArea(playerid, STREAMER_TAG_AREA:areaid)
{
    Cam_OnPlayerEnterArea(playerid, areaid);
    Police_OnPlayerEnterArea(playerid, areaid);
    return 1;
}

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
    Fac_OnPlayerEnterVehicle(playerid, vehicleid, bool:ispassenger);
    return 1;
}

public OnPlayerExitVehicle(playerid, vehicleid)
{
    Veh_OnPlayerExitVehicle(playerid, vehicleid);
    return 1;
}

public OnPlayerSelectedMenuRow(playerid, row)
{
    Tune_OnPlayerSelectedMenuRow(playerid, row);
    return 1;
}

public OnPlayerExitedMenu(playerid)
{
    Tune_OnPlayerExitedMenu(playerid);
    return 1;
}

public OnEnterExitModShop(playerid, enterexit, interiorid)
{
    if (enterexit == 0)
    {
        Veh_OnExitModShop(playerid);
    }
    return 1;
}

public OnVehicleMod(playerid, vehicleid, componentid)
{
    return Veh_OnShopChange(vehicleid) ? 1 : 0;
}

public OnVehiclePaintjob(playerid, vehicleid, paintjobid)
{
    Veh_OnShopChange(vehicleid);
    return 1;
}

public OnVehicleRespray(playerid, vehicleid, color1, color2)
{
    return Veh_OnRespray(playerid, vehicleid) ? 1 : 0;
}

public OnVehicleSpawn(vehicleid)
{
    AC_OnVehicleSpawn(vehicleid);
    Job_OnVehicleSpawn(vehicleid);
    Fac_OnVehicleSpawn(vehicleid);
    Rent_OnVehicleSpawn(vehicleid);
    return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
    Veh_OnVehicleDeath(vehicleid);
    Rent_OnVehicleDeath(vehicleid);
    Market_OnVehicleDeath(vehicleid);
    Truck_OnVehicleDeath(vehicleid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    AC_OnPlayerDeath(playerid);
    Phone_OnPlayerDeath(playerid);
    Hunger_OnPlayerDeath(playerid);
    Beg_OnPlayerDeath(playerid);
    Fuel_CancelCanister(playerid);
    Tune_Close(playerid);
    Lic_OnPlayerDeath(playerid);
    Job_OnPlayerDeath(playerid);
    Fac_OnPlayerDeath(playerid);
    Police_OnPlayerDeath(playerid);
    Respawn_OnPlayerDeath(playerid);
    return 1;
}

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
    Staff_OnPlayerStateChange(playerid, newstate);
    Beg_OnPlayerStateChange(playerid, newstate);
    Veh_OnPlayerStateChange(playerid, newstate);
    Speedo_OnPlayerStateChange(playerid, newstate);
    Safety_OnPlayerStateChange(playerid);
    Market_OnPlayerStateChange(playerid, newstate);
    Tune_OnPlayerStateChange(playerid, newstate);
    Lic_OnPlayerStateChange(playerid, newstate);
    Job_OnPlayerStateChange(playerid, newstate);
    Fac_OnPlayerStateChange(playerid, newstate);
    Police_OnPlayerStateChange(playerid, newstate);
    Rent_OnPlayerStateChange(playerid, newstate);
    return 1;
}

public OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
    Staff_OnPlayerInteriorChange(playerid, newinteriorid);
    return 1;
}

public OnPlayerEditDynamicObject(playerid, STREAMER_TAG_OBJECT:objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
    Place_OnEditObject(playerid, objectid, response, x, y, z, rx, ry, rz);
    Fac_OnEditObject(playerid, objectid, response, x, y, z, rz);
    return 1;
}

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (Account_IsLoggedIn(playerid))
    {
        Fuel_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
        Staff_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
        Fac_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
        Police_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
        if (!Veh_OnPlayerKeyStateChange(playerid, newkeys, oldkeys) && !Inv_OnPlayerKeyStateChange(playerid, newkeys, oldkeys))
        {
            Door_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
        }
    }
    return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    Preview_OnClickTextDraw(playerid, clickedid);
    return 0;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    return Preview_OnClickPlayerTextDraw(playerid, playertextid) ? 1 : 0;
}

public OnPlayerText(playerid, text[])
{
    if (!Account_IsLoggedIn(playerid))
    {
        return 0;
    }
    if (!Punish_CanSpeak(playerid, text))
    {
        return 0;
    }

    Payday_MarkActive(playerid);
    if (!Phone_OnPlayerText(playerid, text))
    {
        Chat_OnPlayerText(playerid, text);
    }
    return 0;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if (Account_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Staff_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Channel_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Money_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (BankPin_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Bet_OnDialogResponse(playerid, dialogid, response))
    {
        return 1;
    }
    if (Gps_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (CityHall_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Inv_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Shop_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Acc_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Phone_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Settings_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Veh_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Tune_OnDialogResponse(playerid, dialogid, response, inputtext))
    {
        return 1;
    }
    if (Point_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Plate_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Fine_OnDialogResponse(playerid, dialogid, response))
    {
        return 1;
    }
    if (Market_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Offer_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Store_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Lic_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Job_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Help_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (House_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Safe_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Room_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Clothes_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Wardrobe_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Stash_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Furn_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Biz_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Mech_OnDialogResponse(playerid, dialogid, response, listitem))
    {
        return 1;
    }
    if (Truck_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (JobSkill_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Fac_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Police_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    if (Menu_OnDialogResponse(playerid, dialogid, response, listitem, inputtext))
    {
        return 1;
    }
    return 0;
}

public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
    if (!Account_IsLoggedIn(playerid))
    {
        return 0;
    }
    if (!AC_CheckCommand(playerid))
    {
        return 0;
    }
    if (g_Player[playerid][pJailSeconds] > 0 && !(flags & (CMD_FLAG_CHAT | CMD_FLAG_JAIL_OK)))
    {
        Msg_Error(playerid, "Ova komanda se ne moze koristiti u admin zatvoru.");
        return 0;
    }
    if ((flags & CMD_FLAG_CHAT) && !Punish_CanSpeak(playerid, params))
    {
        return 0;
    }
    return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
    Payday_MarkActive(playerid);
    if (result == -1)
    {
        Msg_Error(playerid, "Nepoznata komanda. Spisak komandi: /pomoc");
        return 0;
    }
    return 1;
}
