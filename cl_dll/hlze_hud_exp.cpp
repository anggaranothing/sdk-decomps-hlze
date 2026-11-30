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
// hlze_hud_exp.cpp
//
// Zombie Edition: the experience counter.
//

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"

#include <string.h>
#include <stdio.h>

DECLARE_MESSAGE(m_Exp_guess, Exp )

int CHudExp_guess::Init(void)
{
	HOOK_MESSAGE(Exp);

	m_iExp_guess = 0;
	m_fFade_guess = 0;
	m_iFlags = 0;

	gHUD.AddHudElem(this);
	return 1;
}

int CHudExp_guess::VidInit(void)
{
	m_HUD_exp_sign_guess = gHUD.GetSpriteIndex( "exp_sign" );
	return 1;
}

int CHudExp_guess:: MsgFunc_Exp(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int x = READ_BYTE();

	m_iFlags |= HUD_ACTIVE;

	// Only update the fade if the experience changed
	if (x != m_iExp_guess)
	{
		m_fFade_guess = FADE_TIME;
		m_iExp_guess = x;
	}

	return 1;
}

int CHudExp_guess::Draw(float flTime)
{
	int r, g, b;
	int a = 0, x, y;

	UnpackRGB(r,g,b, 0x00FF0000);

	if ( gHUD.m_iHideHUDDisplay & HIDEHUD_HEALTH )
		return 1;

	if (m_fFade_guess)
	{
		m_fFade_guess -= (gHUD.m_flTimeDelta * 20);
		if (m_fFade_guess <= 0)
		{
			a = MIN_ALPHA;
			m_fFade_guess = 0;
		}

		a = MIN_ALPHA +  (m_fFade_guess/FADE_TIME) * 128;
	}
	else
		a = MIN_ALPHA;

	ScaleColors(r, g, b, a );

	if (gHUD.m_iWeaponBits & (1<<(WEAPON_CRABSUIT_guess)))
	{
		int NumWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).right - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).left;
		int SignWidth = gHUD.GetSpriteRect(m_HUD_exp_sign_guess).right - gHUD.GetSpriteRect(m_HUD_exp_sign_guess).left;

		y = ScreenHeight - gHUD.m_iFontHeight * 3 - gHUD.m_iFontHeight / 2;

		x = SignWidth / 2;

		SPR_Set(gHUD.GetSprite(m_HUD_exp_sign_guess), r, g, b);
		SPR_DrawAdditive(0, x, y, &gHUD.GetSpriteRect(m_HUD_exp_sign_guess));

		x = NumWidth + SignWidth;

		gHUD.DrawHudNumber(x, y, DHN_3DIGITS | DHN_DRAWZERO, m_iExp_guess, r, g, b);
	}

	return 1;
}
