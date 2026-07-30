/*
 * PlayerBar
 *
 * Developed by João Paulo (@joaopauloarj).
 *
 * Inspired by Southclaws' Progress2:
 * https://github.com/Southclaws/progress2
 *
 * While the public API is inspired by Progress2, the rendering system,
 * mathematical calculations, implementation and support for all four fill
 * directions were independently designed and developed for this project.
 *
 * Designed for open.mp, with compatibility for legacy SA-MP.
 */

#if defined __PLAYERBAR_INCLUDED
	#endinput
#endif
#define __PLAYERBAR_INCLUDED



// SUPPORT FOR THE LEGACY SA-MP
#if !defined _INC_open_mp
	#define PlayerTextDrawSetBoxColour 		PlayerTextDrawBoxColor
	#define INVALID_PLAYER_TEXT_DRAW 		(PlayerText:0xFFFF)
#else
	#define PlayerTextDrawSetBoxColour 		PlayerTextDrawBoxColour
#endif



// CONSTANTS
#define MAX_PLAYER_BARS 				(_:MAX_PLAYER_TEXT_DRAWS / 3)

#define INVALID_PLAYER_BAR_ID			(PlayerBar:-1)
#define INVALID_PLAYER_BAR_VALUE 		(Float:0xFFFFFFFF)
#define INVALID_PLAYER_BAR_COLOUR 		(-1)
#define INVALID_PLAYER_BAR_DIRECTION	(E_DIRECTION:-1)

enum E_DIRECTION {
	DIRECTION_UP,
	DIRECTION_DOWN,
	DIRECTION_RIGHT,
	DIRECTION_LEFT
};



// INTERNAL DATA
enum E_BAR_DATA {
	Float:bar_x,
	Float:bar_y,
	Float:bar_width,
	Float:bar_height,
	E_DIRECTION:bar_direction,
	bar_colour,
	back_colour,
	Float:bar_value,
	Float:bar_max,
	bool:bar_visible
};
static _BarData[MAX_PLAYERS][MAX_PLAYER_BARS][E_BAR_DATA];

enum E_TEXTDRAWS {
	PlayerText:border,
	PlayerText:background,
	PlayerText:fill,
};
static _TextDraw[MAX_PLAYERS][MAX_PLAYER_BARS][E_TEXTDRAWS];



// INTERNAL API
static bool:_BarUsed[MAX_PLAYERS][MAX_PLAYER_BARS];
forward PlayerBar:_AddBar(playerid);
forward _RemoveBar(playerid, PlayerBar:barid);

forward _RenderBar(playerid, PlayerBar:barid);
forward Float:_CalcHeight(Float:height);
forward Float:_CalcFillSize(Float:size, Float:max, Float:value, E_DIRECTION:direction, Float:x=0.0);
forward Float:_GetPercent(Float:value, Float:max);



// PUBLIC API
forward PlayerBar:PlayerBar_Create(playerid, Float:x, Float:y, Float:width=50.0, Float:height=1.25, E_DIRECTION:direction=DIRECTION_RIGHT, colour=0xFF0000FF, Float:maxvalue=100.0);
forward PlayerBar_Destroy(playerid, PlayerBar:barid);
forward PlayerBar_DestroyAll(playerid);

forward PlayerBar_Show(playerid, PlayerBar:barid);
forward PlayerBar_Hide(playerid, PlayerBar:barid);

forward PlayerBar_SetPos(playerid, PlayerBar:barid, Float:x, Float:y);
forward PlayerBar_GetPos(playerid, PlayerBar:barid, &Float:x, &Float:y);

forward PlayerBar_SetSize(playerid, PlayerBar:barid, Float:width, Float:height);
forward PlayerBar_GetSize(playerid, PlayerBar:barid, &Float:width, &Float:height);

forward PlayerBar_SetDirection(playerid, PlayerBar:barid, E_DIRECTION:direction);
forward E_DIRECTION:PlayerBar_GetDirection(playerid, PlayerBar:barid);

forward PlayerBar_SetValue(playerid, PlayerBar:barid, Float:value);
forward Float:PlayerBar_GetValue(playerid, PlayerBar:barid);

forward PlayerBar_SetMaxValue(playerid, PlayerBar:barid, Float:maxvalue);
forward Float:PlayerBar_GetMaxValue(playerid, PlayerBar:barid);

forward PlayerBar_SetColour(playerid, PlayerBar:barid, newcolour);
forward PlayerBar_GetColour(playerid, PlayerBar:barid);

forward PlayerBar_SetBackgroundColour(playerid, PlayerBar:barid, newcolour);
forward PlayerBar_GetBackgroundColour(playerid, PlayerBar:barid);

forward bool:PlayerBar_IsVisible(playerid, PlayerBar:barid);
forward bool:PlayerBar_IsValid(playerid, PlayerBar:barid);



// IMPLEMENTATION OF THE PUBLIC API
stock PlayerBar:PlayerBar_Create(playerid, Float:x, Float:y, Float:width=50.0, Float:height=1.25, E_DIRECTION:direction=DIRECTION_RIGHT, colour=0xFF0000FF, Float:maxvalue=100.0) {
	if(!IsPlayerConnected(playerid)) return INVALID_PLAYER_BAR_ID;
	if(maxvalue <= 0.0) maxvalue = 100.0;

	new PlayerBar:barid = _AddBar(playerid);

	if(barid == INVALID_PLAYER_BAR_ID) return INVALID_PLAYER_BAR_ID;

	_TextDraw[playerid][_:barid][border] 		= PlayerText:INVALID_PLAYER_TEXT_DRAW;
	_TextDraw[playerid][_:barid][background] 	= PlayerText:INVALID_PLAYER_TEXT_DRAW;
	_TextDraw[playerid][_:barid][fill] 			= PlayerText:INVALID_PLAYER_TEXT_DRAW;
	_BarData[playerid][_:barid][bar_x] 			= x;
	_BarData[playerid][_:barid][bar_y] 			= y;
	_BarData[playerid][_:barid][bar_width] 		= width;
	_BarData[playerid][_:barid][bar_height] 	= height;
	_BarData[playerid][_:barid][bar_direction] 	= direction;
	_BarData[playerid][_:barid][bar_colour] 	= colour;
	_BarData[playerid][_:barid][back_colour] 	= INVALID_PLAYER_BAR_COLOUR;
	_BarData[playerid][_:barid][bar_value] 		= 0.0;
	_BarData[playerid][_:barid][bar_max] 		= maxvalue;
	_BarData[playerid][_:barid][bar_visible] 	= true;

	_TextDraw[playerid][_:barid][border] = CreatePlayerTextDraw(playerid, (x), (y), "_");
	PlayerTextDrawUseBox(playerid, _TextDraw[playerid][_:barid][border], true);
	PlayerTextDrawSetBoxColour(playerid, _TextDraw[playerid][_:barid][border], 0x000000FF);

	_TextDraw[playerid][_:barid][background] = CreatePlayerTextDraw(playerid, (x), (y), "_");
	PlayerTextDrawUseBox(playerid, _TextDraw[playerid][_:barid][background], true);
	PlayerTextDrawSetBoxColour(playerid, _TextDraw[playerid][_:barid][background], _BarData[playerid][_:barid][back_colour]);

	_TextDraw[playerid][_:barid][fill] = CreatePlayerTextDraw(playerid, (x), (y), "_");
	PlayerTextDrawUseBox(playerid, _TextDraw[playerid][_:barid][fill], true);
	PlayerTextDrawSetBoxColour(playerid, _TextDraw[playerid][_:barid][fill], colour);

	_RenderBar(playerid, barid);
	return PlayerBar:barid;
}

stock PlayerBar_Destroy(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	PlayerTextDrawDestroy(playerid, _TextDraw[playerid][_:barid][border]);
	PlayerTextDrawDestroy(playerid, _TextDraw[playerid][_:barid][background]);
	PlayerTextDrawDestroy(playerid, _TextDraw[playerid][_:barid][fill]);

	_TextDraw[playerid][_:barid][border] 		= PlayerText:INVALID_PLAYER_TEXT_DRAW;
	_TextDraw[playerid][_:barid][background] 	= PlayerText:INVALID_PLAYER_TEXT_DRAW;
	_TextDraw[playerid][_:barid][fill] 			= PlayerText:INVALID_PLAYER_TEXT_DRAW;

	_RemoveBar(playerid, barid);
	return 1;
}

stock PlayerBar_DestroyAll(playerid) {
	if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;
	if(!IsPlayerConnected(playerid)) return 0;

	for(new PlayerBar:i; _:i < MAX_PLAYER_BARS; i++) {
		if(_BarUsed[playerid][_:i]) PlayerBar_Destroy(playerid, i);
	}
	return 1;
}

stock PlayerBar_Show(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	PlayerTextDrawShow(playerid, _TextDraw[playerid][_:barid][border]);
	PlayerTextDrawShow(playerid, _TextDraw[playerid][_:barid][background]);
	PlayerTextDrawShow(playerid, _TextDraw[playerid][_:barid][fill]);
	_BarData[playerid][_:barid][bar_visible] = true;
	return 1;
}

stock PlayerBar_Hide(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	PlayerTextDrawHide(playerid, _TextDraw[playerid][_:barid][border]);
	PlayerTextDrawHide(playerid, _TextDraw[playerid][_:barid][background]);
	PlayerTextDrawHide(playerid, _TextDraw[playerid][_:barid][fill]);
	_BarData[playerid][_:barid][bar_visible] = false;
	return 1;
}

stock PlayerBar_SetPos(playerid, PlayerBar:barid, Float:x, Float:y) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	_BarData[playerid][_:barid][bar_x] = x;
	_BarData[playerid][_:barid][bar_y] = y;

	_RenderBar(playerid, barid);
	return 1;
}

stock PlayerBar_GetPos(playerid, PlayerBar:barid, &Float:x, &Float:y) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	x = _BarData[playerid][_:barid][bar_x];
	y = _BarData[playerid][_:barid][bar_y];
	return 1;
}

stock PlayerBar_SetSize(playerid, PlayerBar:barid, Float:width, Float:height) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	_BarData[playerid][_:barid][bar_width] 	= width;
	_BarData[playerid][_:barid][bar_height] = height;

	_RenderBar(playerid, barid);
	return 1;
}

stock PlayerBar_GetSize(playerid, PlayerBar:barid, &Float:width, &Float:height) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	width 	= _BarData[playerid][_:barid][bar_width];
	height 	= _BarData[playerid][_:barid][bar_height];
	return 1;
}

stock PlayerBar_SetDirection(playerid, PlayerBar:barid, E_DIRECTION:direction) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	switch(direction) {
		case DIRECTION_UP, DIRECTION_RIGHT, DIRECTION_DOWN, DIRECTION_LEFT: {}
		default: return 0;
	}
	
	_BarData[playerid][_:barid][bar_direction] = direction;

	_RenderBar(playerid, barid);
	return 1;
}

stock E_DIRECTION:PlayerBar_GetDirection(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return INVALID_PLAYER_BAR_DIRECTION;

	return _BarData[playerid][_:barid][bar_direction];
}

stock PlayerBar_SetValue(playerid, PlayerBar:barid, Float:value) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	new Float:maxval = _BarData[playerid][_:barid][bar_max];

	if(value < 0.0) value = 0.0;
	else if(value > maxval) value = maxval;
	
	_BarData[playerid][_:barid][bar_value] = value;

	_RenderBar(playerid, barid);
	return 1;
}

stock Float:PlayerBar_GetValue(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return INVALID_PLAYER_BAR_VALUE;

	return _BarData[playerid][_:barid][bar_value];
}

stock PlayerBar_SetMaxValue(playerid, PlayerBar:barid, Float:maxvalue) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;
	if(maxvalue <= 0.0) maxvalue = 100.0;

	_BarData[playerid][_:barid][bar_max] = maxvalue;

	if(_BarData[playerid][_:barid][bar_value] > maxvalue) _BarData[playerid][_:barid][bar_value] = maxvalue;
	_RenderBar(playerid, barid);
	return 1;
}

stock Float:PlayerBar_GetMaxValue(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return INVALID_PLAYER_BAR_VALUE;

	return _BarData[playerid][_:barid][bar_max];
}

stock PlayerBar_SetColour(playerid, PlayerBar:barid, newcolour) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	_BarData[playerid][_:barid][bar_colour] = newcolour;

	_RenderBar(playerid, barid);
	return 1;
}

stock PlayerBar_GetColour(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return INVALID_PLAYER_BAR_COLOUR;

	return _BarData[playerid][_:barid][bar_colour];
}

stock PlayerBar_SetBackgroundColour(playerid, PlayerBar:barid, newcolour) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	_BarData[playerid][_:barid][back_colour] = (newcolour & 0xFFFFFF00) | 0x80;

	_RenderBar(playerid, barid);
	return 1;
}

stock PlayerBar_GetBackgroundColour(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return INVALID_PLAYER_BAR_COLOUR;

	return _BarData[playerid][_:barid][back_colour];
}

stock bool:PlayerBar_IsVisible(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return false;

	return _BarData[playerid][_:barid][bar_visible];
}

stock bool:PlayerBar_IsValid(playerid, PlayerBar:barid) {
	if(playerid < 0 || playerid >= MAX_PLAYERS) return false;
	if(!IsPlayerConnected(playerid)) return false;
	if(_:barid < 0 || _:barid >= MAX_PLAYER_BARS) return false;

	return _BarUsed[playerid][_:barid];
}



// IMPLEMENTATION OF THE INTERNAL API
stock _RenderBar(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;

	new PlayerText:Border 		= _TextDraw[playerid][_:barid][border];
	new PlayerText:Background 	= _TextDraw[playerid][_:barid][background];
	new PlayerText:Fill 		= _TextDraw[playerid][_:barid][fill];
	
	new Float:x 				= _BarData[playerid][_:barid][bar_x];
	new Float:y 				= _BarData[playerid][_:barid][bar_y];
	new Float:width 			= _BarData[playerid][_:barid][bar_width];
	new Float:height 			= _BarData[playerid][_:barid][bar_height];
	new Float:maxval 			= _BarData[playerid][_:barid][bar_max];
	new Float:value 			= _BarData[playerid][_:barid][bar_value];
	new E_DIRECTION:direction 	= _BarData[playerid][_:barid][bar_direction];
	new backColour 				= _BarData[playerid][_:barid][back_colour];
	new barColour 				= _BarData[playerid][_:barid][bar_colour];

	new backgroundColour = (backColour == INVALID_PLAYER_BAR_COLOUR) ? ((barColour & 0xFFFFFF00) | 0x80) : ((backColour & 0xFFFFFF00) | 0x80);
	PlayerTextDrawSetBoxColour(playerid, _TextDraw[playerid][_:barid][fill], barColour);
	PlayerTextDrawSetBoxColour(playerid, _TextDraw[playerid][_:barid][background], backgroundColour);

	switch(direction) {
		case DIRECTION_RIGHT: {
			PlayerTextDrawSetPosition(playerid, Border, (x - 1.0), (y - 1.0));
			PlayerTextDrawTextSize(playerid, Border, ((x + width) - 2.0), 0.0);
			PlayerTextDrawLetterSize(playerid, Border, 0.0, _CalcHeight(height + 1.5));
			
			PlayerTextDrawTextSize(playerid, Background, ((x + width) - 2.8), 0.0);
			PlayerTextDrawLetterSize(playerid, Background, 0.0, _CalcHeight(height));

			PlayerTextDrawTextSize(playerid, Fill, _CalcFillSize(width, maxval, value, DIRECTION_RIGHT, x), 0.0);
			PlayerTextDrawLetterSize(playerid, Fill, 0.0, _CalcHeight(height));
		}
		case DIRECTION_LEFT: {
			PlayerTextDrawSetPosition(playerid, Border, (x + 0.8), (y - 1.0));
			PlayerTextDrawTextSize(playerid, Border, ((x - width) - 3.9), 0.0);
			PlayerTextDrawLetterSize(playerid, Border, 0.0, _CalcHeight(height + 1.5));
			
			PlayerTextDrawTextSize(playerid, Background, ((x - width) - 2.9), 0.0);
			PlayerTextDrawLetterSize(playerid, Background, 0.0, _CalcHeight(height));

			PlayerTextDrawTextSize(playerid, Fill, _CalcFillSize(width, maxval, value, DIRECTION_LEFT, x), 0.0);
			PlayerTextDrawLetterSize(playerid, Fill, 0.0, _CalcHeight(height));
		}
		case DIRECTION_UP: {
			PlayerTextDrawSetPosition(playerid, Border, (x - 1.0), (y + 1.0));
			PlayerTextDrawTextSize(playerid, Border, ((x + height) + 0.8), 0.0);
			PlayerTextDrawLetterSize(playerid, Border, 0.0, _CalcHeight(-(width) - 4.5));
			
			PlayerTextDrawTextSize(playerid, Background, ((x + height)), 0.0);
			PlayerTextDrawLetterSize(playerid, Background, 0.0, _CalcHeight(-(width) - 3.0));

			PlayerTextDrawTextSize(playerid, Fill, ((x + height)), 0.0);
			PlayerTextDrawLetterSize(playerid, Fill, 0.0, _CalcFillSize(width, maxval, value, DIRECTION_UP));
		}
		case DIRECTION_DOWN: {
			PlayerTextDrawSetPosition(playerid, Border, (x - 1.0), (y - 1.0));
			PlayerTextDrawTextSize(playerid, Border, ((x + height) + 0.8), 0.0);
			PlayerTextDrawLetterSize(playerid, Border, 0.0, _CalcHeight((width - 1.0)));
			
			PlayerTextDrawTextSize(playerid, Background, ((x + height)), 0.0);
			PlayerTextDrawLetterSize(playerid, Background, 0.0, _CalcHeight((width - 2.5)));

			PlayerTextDrawTextSize(playerid, Fill, ((x + height)), 0.0);
			PlayerTextDrawLetterSize(playerid, Fill, 0.0, _CalcFillSize(width, maxval, value, DIRECTION_DOWN));
		}
	}

	#if !defined _INC_open_mp
		PlayerTextDrawUseBox(playerid, Border, true);
		PlayerTextDrawSetBoxColour(playerid, Border, 0x000000FF);
	#endif

	if(PlayerBar_IsVisible(playerid, barid)) PlayerBar_Show(playerid, barid);
	return 1;
}

stock Float:_CalcFillSize(Float:size, Float:max, Float:value, E_DIRECTION:direction, Float:x=0.0) {
	new Float:percent = _GetPercent(value, max);

	switch(direction) {
		case DIRECTION_RIGHT: {
			return (x + (size * percent)) - 2.5;
		}
		case DIRECTION_LEFT: {
			return (x - (size * percent)) - 2.9;
		}
		case DIRECTION_UP: {
			return _CalcHeight(-((size * percent) + 3.0));
		}
		case DIRECTION_DOWN: {
			return _CalcHeight((size * percent) - 2.5);
		}
	}
	return 0.0;
}

stock PlayerBar:_AddBar(playerid) {
	for(new PlayerBar:i; _:i < MAX_PLAYER_BARS; i++) {
		if(_BarUsed[playerid][_:i]) continue;
		_BarUsed[playerid][_:i] = true;
		return i;
	}
	return INVALID_PLAYER_BAR_ID;
}

stock _RemoveBar(playerid, PlayerBar:barid) {
	if(!PlayerBar_IsValid(playerid, barid)) return 0;
	_BarUsed[playerid][_:barid] = false;
	return 1;
}

stock Float:_GetPercent(Float:value, Float:max) {
	if(max <= 0.0) return 0.0;
	if(value < 0.0) value = 0.0;
	if(value > max) value = max;
	return (value / max);
}

stock Float:_CalcHeight(Float:height) {
	/*
		* Conversion factor between TextSize and LetterSize using:
		*  - Font: 1
		*  - Character: "_"
		*  - Resolution: 1920×1080x32 (widescreen)
		*
		* Do not modify unless using a different font.
	*/
	return height * 0.137903;
}

// SUPPORT FOR THE LEGACY SA-MP
stock PlayerTextDrawSetPosition(playerid, &PlayerText:textid, Float:x, Float:y) {
#if !defined _INC_open_mp
	PlayerTextDrawDestroy(playerid, textid);
	textid = CreatePlayerTextDraw(playerid, x, y, "_");
	return 1;
#else
	return PlayerTextDrawSetPos(playerid, textid, x, y);
#endif
}