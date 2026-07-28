#include "qawno/include/open.mp"
#include "include/playerbar.inc"
#include "qawno/include/Pawn.CMD.inc"
#include "qawno/include/sscanf2.inc"

new PlayerBar:globalBar;

main()
{
	new Float:x, Float:y;
	new Float:w, Float:h;

	PlayerBar_GetPos(0, globalBar, x, y);
    PlayerBar_GetSize(0, globalBar, w, h);
    PlayerBar_GetDirection(0, globalBar);
    PlayerBar_GetValue(0, globalBar);
    PlayerBar_GetMaxValue(0, globalBar);
    PlayerBar_GetColour(0, globalBar);

	print("PlayerBar API compiled successfully.");
}
