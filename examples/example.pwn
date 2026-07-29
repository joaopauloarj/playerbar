#include <open.mp>
#include <sscanf2>
#include <PlayerBar>
#include <Pawn.CMD>

new PlayerBar:gHealthBar[MAX_PLAYERS][4];
new timer[MAX_PLAYERS];
new Float:val[MAX_PLAYERS];

main() {
    print("PlayerBar example loaded.");
}

public OnPlayerConnect(playerid) {
    gHealthBar[playerid][0] = PlayerBar_Create(playerid, 320.0, 218.0, 30.0, 1.25, DIRECTION_UP, 0xFF0000FF);
    gHealthBar[playerid][1] = PlayerBar_Create(playerid, 326.0, 220.0, 30.0, 1.25, DIRECTION_RIGHT, 0x00FF00FF);
    gHealthBar[playerid][2] = PlayerBar_Create(playerid, 317.5, 220.0, 30.0, 1.25, DIRECTION_LEFT, 0xFFFF00FF);
    gHealthBar[playerid][3] = PlayerBar_Create(playerid, 320.0, 227.5, 30.0, 1.25, DIRECTION_DOWN, 0xFF00FFFF);

    PlayerBar_SetValue(playerid, gHealthBar[playerid][0], 100.0);
    PlayerBar_SetValue(playerid, gHealthBar[playerid][1], 100.0);
    PlayerBar_SetValue(playerid, gHealthBar[playerid][2], 100.0);
    PlayerBar_SetValue(playerid, gHealthBar[playerid][3], 100.0);

    SendClientMessage(playerid, -1, "PlayerBar example loaded.");
    SendClientMessage(playerid, -1, "Use /barhelp for available commands.");
    timer[playerid] = SetTimerEx("UpdateBar", 50, true, "i", playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason) {
    PlayerBar_Destroy(playerid, gHealthBar[playerid][0]);
    PlayerBar_Destroy(playerid, gHealthBar[playerid][1]);
    PlayerBar_Destroy(playerid, gHealthBar[playerid][2]);
    PlayerBar_Destroy(playerid, gHealthBar[playerid][3]);
    KillTimer(timer[playerid]);
    return 1;
}

forward UpdateBar(playerid);
public UpdateBar(playerid) {
    val[playerid]--;
    if(val[playerid] < 0.0) val[playerid] = 100.0;
    PlayerBar_SetValue(playerid, gHealthBar[playerid][0], val[playerid]);
    PlayerBar_SetValue(playerid, gHealthBar[playerid][1], val[playerid]);
    PlayerBar_SetValue(playerid, gHealthBar[playerid][2], val[playerid]);
    PlayerBar_SetValue(playerid, gHealthBar[playerid][3], val[playerid]);
    return 1;
}