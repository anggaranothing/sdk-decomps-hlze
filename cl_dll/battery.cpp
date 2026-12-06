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
// battery.cpp
//
// implementation of CHudBattery class
//

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"

#include <string.h>
#include <stdio.h>

DECLARE_MESSAGE(m_Battery, Battery)

int CHudBattery::Init(void)
{
	m_iBat = 0;
	m_fFade = 0;
	m_iFlags = 0;

	HOOK_MESSAGE(Battery);

	gHUD.AddHudElem(this);

	return 1;
};

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (960 bytes, 31 relocations, 2 absolute).
void HLZE_DeadStandIn07( int *p )
{
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	HLZE_DeadStandIn07( p + 1 );
	HLZE_DeadStandIn07( p + 2 );
	HLZE_DeadStandIn07( p + 3 );
	HLZE_DeadStandIn07( p + 4 );
	HLZE_DeadStandIn07( p + 5 );
	HLZE_DeadStandIn07( p + 6 );
	HLZE_DeadStandIn07( p + 7 );
	HLZE_DeadStandIn07( p + 8 );
	HLZE_DeadStandIn07( p + 9 );
	HLZE_DeadStandIn07( p + 10 );
	HLZE_DeadStandIn07( p + 11 );
	HLZE_DeadStandIn07( p + 12 );
	HLZE_DeadStandIn07( p + 13 );
	HLZE_DeadStandIn07( p + 14 );
	HLZE_DeadStandIn07( p + 15 );
	HLZE_DeadStandIn07( p + 16 );
	HLZE_DeadStandIn07( p + 17 );
	HLZE_DeadStandIn07( p + 18 );
	HLZE_DeadStandIn07( p + 19 );
	HLZE_DeadStandIn07( p + 20 );
	HLZE_DeadStandIn07( p + 21 );
	HLZE_DeadStandIn07( p + 22 );
	HLZE_DeadStandIn07( p + 23 );
	HLZE_DeadStandIn07( p + 24 );
	HLZE_DeadStandIn07( p + 25 );
	HLZE_DeadStandIn07( p + 26 );
	HLZE_DeadStandIn07( p + 27 );
	HLZE_DeadStandIn07( p + 28 );
	HLZE_DeadStandIn07( p + 29 );
	p[1] = 2;
	p[2] = 3;
	p[3] = 4;
	p[4] = 5;
	p[5] = 6;
	p[6] = 7;
	p[7] = 8;
	p[8] = 9;
	p[9] = 10;
	p[10] = 11;
	p[11] = 12;
	p[12] = 13;
	p[13] = 14;
	p[14] = 15;
	p[15] = 16;
	p[16] = 17;
	p[17] = 18;
	p[18] = 19;
	p[19] = 20;
	p[20] = 21;
	p[21] = 22;
	p[22] = 23;
	p[23] = 24;
	p[24] = 25;
	p[25] = 26;
	p[26] = 27;
	p[27] = 28;
	p[28] = 29;
	p[29] = 30;
	p[30] = 31;
	p[31] = 32;
	p[32] = 33;
	p[33] = 34;
	p[34] = 35;
	p[35] = 36;
	p[36] = 37;
	p[37] = 38;
	p[38] = 39;
	p[39] = 40;
	p[40] = 41;
	p[41] = 42;
	p[42] = 43;
	p[43] = 44;
	p[44] = 45;
	p[45] = 46;
	p[46] = 47;
	p[47] = 48;
	p[48] = 49;
	p[49] = 50;
	p[50] = 51;
	p[51] = 52;
	p[52] = 53;
	p[53] = 54;
	p[54] = 55;
	p[55] = 56;
	p[56] = 57;
	p[57] = 58;
	p[58] = 59;
	p[59] = 60;
	p[60] = 61;
	p[61] = 62;
	p[62] = 63;
	p[63] = 64;
	p[64] = 65;
	p[65] = 66;
	p[66] = 67;
	p[67] = 68;
	p[68] = 69;
	p[69] = 70;
	p[70] = 71;
	p[71] = 72;
	p[72] = 73;
	p[73] = 74;
	p[74] = 0;
	p[75] = 0;
	p[76] = 0;
	p[0] = 0;
}
#endif


int CHudBattery::VidInit(void)
{
	int HUD_suit_empty = gHUD.GetSpriteIndex( "suit_empty" );
	int HUD_suit_full = gHUD.GetSpriteIndex( "suit_full" );
	int HUD_crabsuit_empty = gHUD.GetSpriteIndex( "crabsuit_empty" );
	int HUD_crabsuit_full = gHUD.GetSpriteIndex( "crabsuit_full" );

	m_hSprite1 = m_hSprite2 = 0;  // delaying get sprite handles until we know the sprites are loaded
	m_prc1 = &gHUD.GetSpriteRect( HUD_crabsuit_empty );
	m_prc2 = &gHUD.GetSpriteRect( HUD_crabsuit_full );
	m_iHeight = m_prc2->bottom - m_prc1->top;
	m_fFade = 0;

	m_hSuitEmpty = gHUD.GetSprite( gHUD.GetSpriteIndex( "suit_empty" ) );
	m_hSuitFull = gHUD.GetSprite( gHUD.GetSpriteIndex( "suit_full" ) );
	m_hCrabsuitEmpty = gHUD.GetSprite( gHUD.GetSpriteIndex( "crabsuit_empty" ) );
	m_hCrabsuitFull = gHUD.GetSprite( gHUD.GetSpriteIndex( "crabsuit_full" ) );
	return 1;
};

int CHudBattery:: MsgFunc_Battery(const char *pszName,  int iSize, void *pbuf )
{
	m_iFlags |= HUD_ACTIVE;

	
	BEGIN_READ( pbuf, iSize );
	int x = READ_SHORT();

	if (x != m_iBat)
	{
		m_fFade = FADE_TIME;
		m_iBat = x;
	}

	return 1;
}


int CHudBattery::Draw(float flTime)
{
	if ( gHUD.m_iHideHUDDisplay & HIDEHUD_HEALTH )
		return 1;

	int r, g, b, x, y, a;
	wrect_t rc;

	rc = *m_prc2;
	rc.top  += m_iHeight * ((float)(100-(min(100,m_iBat))) * 0.01);	// battery can go from 0 to 100 so * 0.01 goes from 0 to 1

	if ( gHUD.m_iWeaponBits & (1<<(WEAPON_SUIT)) )
		UnpackRGB(r,g,b, RGB_YELLOWISH);
	else if ( gHUD.m_iWeaponBits & (1<<(WEAPON_CRABSUIT)) )
		UnpackRGB(r,g,b, RGB_CRABSUIT);
	else
		return 1;

	// Has health changed? Flash the health #
	if (m_fFade)
	{
		if (m_fFade > FADE_TIME)
			m_fFade = FADE_TIME;

		m_fFade -= (gHUD.m_flTimeDelta * 20);
		if (m_fFade <= 0)
		{
			a = 128;
			m_fFade = 0;
		}

		// Fade the health number back to dim

		a = MIN_ALPHA +  (m_fFade/FADE_TIME) * 128;

	}
	else
		a = MIN_ALPHA;

	ScaleColors(r, g, b, a );
	
	int iOffset = (m_prc1->bottom - m_prc1->top)/6;

	y = ScreenHeight - gHUD.m_iFontHeight - gHUD.m_iFontHeight / 2;
	x = ScreenWidth/5;

	if ( m_iBat > 0 )
	{
		if ( gHUD.m_iWeaponBits & (1<<(WEAPON_SUIT)) )
		{
			SPR_Set( m_hSuitEmpty, r, g, b );
			SPR_DrawAdditive( 0,  x, y - iOffset, m_prc1);
		}
		else
		{
			SPR_Set( m_hCrabsuitEmpty, r, g, b );
			SPR_DrawAdditive( 0,  x, y - iOffset, m_prc1);
		}

		if (rc.bottom > rc.top)
		{
			SPR_Set(m_hSprite2, r, g, b );
			SPR_DrawAdditive( 0, x, y - iOffset + (rc.top - m_prc2->top), &rc);
		}
	}

	gHUD.DrawHudNumber(x + (m_prc1->right - m_prc1->left), y, DHN_3DIGITS, m_iBat, r, g, b);

	return 1;
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (528 bytes, 36 relocations, 0 absolute).
void HLZE_DeadStandIn05( int *p )
{
	HLZE_DeadStandIn05( p + 1 );
	HLZE_DeadStandIn05( p + 2 );
	HLZE_DeadStandIn05( p + 3 );
	HLZE_DeadStandIn05( p + 4 );
	HLZE_DeadStandIn05( p + 5 );
	HLZE_DeadStandIn05( p + 6 );
	HLZE_DeadStandIn05( p + 7 );
	HLZE_DeadStandIn05( p + 8 );
	HLZE_DeadStandIn05( p + 9 );
	HLZE_DeadStandIn05( p + 10 );
	HLZE_DeadStandIn05( p + 11 );
	HLZE_DeadStandIn05( p + 12 );
	HLZE_DeadStandIn05( p + 13 );
	HLZE_DeadStandIn05( p + 14 );
	HLZE_DeadStandIn05( p + 15 );
	HLZE_DeadStandIn05( p + 16 );
	HLZE_DeadStandIn05( p + 17 );
	HLZE_DeadStandIn05( p + 18 );
	HLZE_DeadStandIn05( p + 19 );
	HLZE_DeadStandIn05( p + 20 );
	HLZE_DeadStandIn05( p + 21 );
	HLZE_DeadStandIn05( p + 22 );
	HLZE_DeadStandIn05( p + 23 );
	HLZE_DeadStandIn05( p + 24 );
	HLZE_DeadStandIn05( p + 25 );
	HLZE_DeadStandIn05( p + 26 );
	HLZE_DeadStandIn05( p + 27 );
	HLZE_DeadStandIn05( p + 28 );
	HLZE_DeadStandIn05( p + 29 );
	HLZE_DeadStandIn05( p + 30 );
	HLZE_DeadStandIn05( p + 31 );
	HLZE_DeadStandIn05( p + 32 );
	HLZE_DeadStandIn05( p + 33 );
	HLZE_DeadStandIn05( p + 34 );
	HLZE_DeadStandIn05( p + 35 );
	HLZE_DeadStandIn05( p + 36 );
	p[1] = 2;
	p[2] = 3;
	p[3] = 4;
	p[4] = 5;
	p[5] = 6;
	p[6] = 7;
	p[7] = 8;
	p[8] = 9;
	p[9] = 10;
	p[10] = 11;
	p[11] = 12;
	p[12] = 13;
	p[13] = 14;
	p[14] = 15;
	p[15] = 16;
	p[16] = 17;
	p[17] = 18;
	p[18] = 19;
	p[19] = 20;
	p[20] = 0;
	p[21] = 0;
	p[22] = 0;
	p[0] = 0;
}
#endif