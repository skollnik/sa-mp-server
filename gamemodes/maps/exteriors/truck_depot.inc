// Job workplace: the truckers' office in the Ocean Docks depot, as the reference mod has it; the trucks and trailers are in trucker.inc.
stock Map_TruckDepot()
{
    Map_Exterior(3626, 2538.2647, -2089.8779, 13.8263, 0.0000, 0.0000, -90.0000);
    Map_Exterior(1744, 2536.8398, -2091.9409, 13.2194, 0.0000, 0.0000, -90.0000);
    Map_Exterior(1536, 2536.6770, -2086.8301, 12.5357, 0.0000, 0.0000, -90.0000);
    Map_Exterior(1297, 2536.3369, -2087.5840, 11.8594, 0.0000, 0.0000, 0.0000);
    Map_Exterior(1428, 2537.3826, -2094.7959, 13.8373, 0.0000, 0.0000, 0.0000);
    Map_Exterior(1431, 2539.5183, -2094.7654, 13.0216, 0.0000, 0.0000, 0.0000);
    Map_Exterior(3565, 2539.4822, -2106.4895, 13.7280, 0.0000, 0.0000, 90.0000);
    Map_Exterior(3565, 2536.9187, -2106.4646, 13.7280, 0.0000, 0.0000, 90.0000);
}

// The two dock objects stand where the reference mod parks trailers.
stock Map_TruckDepot_Remove(playerid)
{
    RemoveBuildingForPlayer(playerid, 3567, 2446.8281, -2075.8438, 13.2578, 0.25);
    RemoveBuildingForPlayer(playerid, 3567, 2438.3594, -2075.8438, 13.2578, 0.25);
}
