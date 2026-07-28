#include <open.mp>
#include <PlayerBar>
#include <Pawn.CMD>
#include <sscanf2>

new PlayerBar:gHealthBar[MAX_PLAYERS];

main()
{
    print("PlayerBar example loaded.");
}

public OnPlayerConnect(playerid)
{
    gHealthBar[playerid] = PlayerBar_Create(
        playerid,
        320.0,
        220.0,
        100.0,
        2.0,
        DIRECTION_RIGHT,
        0xFF0000FF
    );

    PlayerBar_SetValue(playerid, gHealthBar[playerid], 100.0);

    SendClientMessage(playerid, -1, "PlayerBar example loaded.");
    SendClientMessage(playerid, -1, "Use /barhelp for available commands.");

    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    PlayerBar_Destroy(playerid, gHealthBar[playerid]);
    return 1;
}

CMD:barhelp(playerid, params[])
{
    SendClientMessage(playerid, -1, "==== PlayerBar Example ====");
    SendClientMessage(playerid, -1, "/value [0-100]");
    SendClientMessage(playerid, -1, "/maxvalue [number]");
    SendClientMessage(playerid, -1, "/colour [RRGGBBAA]");
    SendClientMessage(playerid, -1, "/direction [up/down/left/right]");
    SendClientMessage(playerid, -1, "/show");
    SendClientMessage(playerid, -1, "/hide");
    return 1;
}

CMD:value(playerid, params[])
{
    new Float:value;

    if(sscanf(params, "f", value))
        return SendClientMessage(playerid, -1, "Usage: /value <0-100>");

    PlayerBar_SetValue(playerid, gHealthBar[playerid], value);
    return 1;
}

CMD:maxvalue(playerid, params[])
{
    new Float:maxvalue;

    if(sscanf(params, "f", maxvalue))
        return SendClientMessage(playerid, -1, "Usage: /maxvalue <value>");

    PlayerBar_SetMaxValue(playerid, gHealthBar[playerid], maxvalue);
    return 1;
}

CMD:colour(playerid, params[])
{
    new colour;

    if(sscanf(params, "h", colour))
        return SendClientMessage(playerid, -1, "Usage: /colour <RRGGBBAA>");

    PlayerBar_SetColour(playerid, gHealthBar[playerid], colour);
    return 1;
}

CMD:direction(playerid, params[])
{
    new dir[16];

    if(sscanf(params, "s[16]", dir))
        return SendClientMessage(playerid, -1, "Usage: /direction <up/down/left/right>");

    if(!strcmp(dir, "up", true))
        PlayerBar_SetDirection(playerid, gHealthBar[playerid], DIRECTION_UP);

    else if(!strcmp(dir, "down", true))
        PlayerBar_SetDirection(playerid, gHealthBar[playerid], DIRECTION_DOWN);

    else if(!strcmp(dir, "left", true))
        PlayerBar_SetDirection(playerid, gHealthBar[playerid], DIRECTION_LEFT);

    else if(!strcmp(dir, "right", true))
        PlayerBar_SetDirection(playerid, gHealthBar[playerid], DIRECTION_RIGHT);

    else
        return SendClientMessage(playerid, -1, "Directions: up, down, left or right.");

    return 1;
}

CMD:show(playerid, params[])
{
    PlayerBar_Show(playerid, gHealthBar[playerid]);
    return 1;
}

CMD:hide(playerid, params[])
{
    PlayerBar_Hide(playerid, gHealthBar[playerid]);
    return 1;
}