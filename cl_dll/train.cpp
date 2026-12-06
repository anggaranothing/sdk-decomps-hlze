/***
*
*	Copyright (c) 1999, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   Use, distribution, and modification of this source code and/or resulting
*   object code is restricted to non-commercial enhancements to products from
*   Valve LLC.  All other use, distribution, or modification is prohibited
*   without written permission from Valve LLC.
*
****/
//
// Train.cpp
//
// implementation of CHudAmmo class
//

#include "hud.h"
#include "cl_util.h"
#include <string.h>
#include <stdio.h>
#include "parsemsg.h"

DECLARE_MESSAGE(m_Train, Train )


int CHudTrain::Init(void)
{
	HOOK_MESSAGE( Train );

	m_iPos = 0;
	m_iFlags = 0;
	gHUD.AddHudElem(this);

	return 1;
};

int CHudTrain::VidInit(void)
{
	m_hSprite = 0;

	return 1;
};

int CHudTrain::Draw(float fTime)
{
	if ( !m_hSprite )
		m_hSprite = LoadSprite("sprites/%d_train.spr");

	if (m_iPos)
	{
		int r, g, b, x, y;

		if ( !(gHUD.m_iWeaponBits & (1<<(WEAPON_CRABSUIT))) )
			UnpackRGB(r,g,b, RGB_YELLOWISH);
		else
			UnpackRGB(r,g,b, RGB_CRABSUIT);
		SPR_Set(m_hSprite, r, g, b );

		// This should show up to the right and part way up the armor number
		y = ScreenHeight - SPR_Height(m_hSprite,0) - gHUD.m_iFontHeight;
		x = ScreenWidth/3 + SPR_Width(m_hSprite,0)/4;

		SPR_DrawAdditive( m_iPos - 1,  x, y, NULL);

	}

	return 1;
}


int CHudTrain::MsgFunc_Train(const char *pszName,  int iSize, void *pbuf)
{
	BEGIN_READ( pbuf, iSize );

	// update Train data
	m_iPos = READ_BYTE();

	if (m_iPos)
		m_iFlags |= HUD_ACTIVE;
	else
		m_iFlags &= ~HUD_ACTIVE;

	return 1;
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (304 bytes, 34 relocations, 7 absolute).
void HLZE_DeadStandIn02( int *p )
{
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	HLZE_DeadStandIn02( p + 1 );
	HLZE_DeadStandIn02( p + 2 );
	HLZE_DeadStandIn02( p + 3 );
	HLZE_DeadStandIn02( p + 4 );
	HLZE_DeadStandIn02( p + 5 );
	HLZE_DeadStandIn02( p + 6 );
	HLZE_DeadStandIn02( p + 7 );
	HLZE_DeadStandIn02( p + 8 );
	HLZE_DeadStandIn02( p + 9 );
	HLZE_DeadStandIn02( p + 10 );
	HLZE_DeadStandIn02( p + 11 );
	HLZE_DeadStandIn02( p + 12 );
	HLZE_DeadStandIn02( p + 13 );
	HLZE_DeadStandIn02( p + 14 );
	HLZE_DeadStandIn02( p + 15 );
	HLZE_DeadStandIn02( p + 16 );
	HLZE_DeadStandIn02( p + 17 );
	HLZE_DeadStandIn02( p + 18 );
	HLZE_DeadStandIn02( p + 19 );
	HLZE_DeadStandIn02( p + 20 );
	HLZE_DeadStandIn02( p + 21 );
	HLZE_DeadStandIn02( p + 22 );
	HLZE_DeadStandIn02( p + 23 );
	HLZE_DeadStandIn02( p + 24 );
	HLZE_DeadStandIn02( p + 25 );
	HLZE_DeadStandIn02( p + 26 );
	HLZE_DeadStandIn02( p + 27 );
	p[0] = 0;
}
#endif
