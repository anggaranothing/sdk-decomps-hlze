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
// hlze_hud_zemenu.cpp
//
// Zombie Edition: the menu opened by the "menuopen" message.
//

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"

#include <string.h>
#include <stdio.h>

zemenuitem_guess_t g_ZETestMenu_guess[] =
{
	{ "T e s t M e n u", 1, 0, -1 },
	{ "", 0, 0, -1 },
	{ "Please Choose a Team", 1, 0, -1 },
	{ "Red Team", 0, 1, 1 },
	{ "Blue Team", 0, 1, 2 },
	{ "Green Team", 0, 1, 3 },
	{ "Yellow Team", 0, 1, 4 },
	{ "", 0, 0, -1 },
	{ "Use '[' and ']'", 0, 0, -1 },
	{ "To Move The Selection", 0, 0, -1 },
};

DECLARE_MESSAGE(m_ZEMenu_guess, menuopen )

int CHudZEMenu_guess::Init(void)
{
	HOOK_MESSAGE(menuopen);

	gHUD.AddHudElem(this);
	InitHUDData();
	return 1;
}

void CHudZEMenu_guess::InitHUDData(void)
{
	UnpackRGB(m_iSelR_guess, m_iSelG_guess, m_iSelB_guess, 0x00FFFFFF);
	UnpackRGB(m_iR_guess, m_iG_guess, m_iB_guess, RGB_CRABSUIT_guess);
	m_pItems_guess = NULL;
	m_fDisplayed_guess = 0;
	m_fClosable_guess = 0;
	m_iItemCount_guess = 0;
	m_iSelected_guess = 0;
}

int CHudZEMenu_guess::Draw(float flTime)
{
	int iLeft = ScreenWidth / 4;
	int y = (ScreenHeight - m_iItemCount_guess * 12) / 2;

	for (int i = 0; i < m_iItemCount_guess; i++)
	{
		int x = iLeft;

		if (m_pItems_guess[i].iCentered == 1)
		{
			int len = 0;
			while (m_pItems_guess[i].szText[len])
				len++;

			x = (ScreenWidth - len * 15) / 2;
		}

		if (i == m_iSelected_guess)
			gHUD.DrawHudString(x, y, ScreenWidth, m_pItems_guess[i].szText, m_iSelR_guess, m_iSelG_guess, m_iSelB_guess);
		else
			gHUD.DrawHudString(x, y, ScreenWidth, m_pItems_guess[i].szText, m_iR_guess, m_iG_guess, m_iB_guess);

		y += 12;
	}

	return 1;
}

int CHudZEMenu_guess:: MsgFunc_menuopen(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	gEngfuncs.pfnConsolePrint( "Msg hooked!\n" );

	READ_BYTE();
	m_fClosable_guess = READ_BYTE() != 0;
	m_pItems_guess = g_ZETestMenu_guess;
	m_iItemCount_guess = 10;
	m_iSelected_guess = 0;

	if (!g_ZETestMenu_guess[0].iSelectable)
		SelectNext_guess();

	m_fDisplayed_guess = 1;
	m_iMenuFlags_guess |= HUD_ACTIVE;
	return 1;
}

void CHudZEMenu_guess::Select_guess(void)
{
	if (m_pItems_guess && m_fDisplayed_guess && m_pItems_guess[m_iSelected_guess].iSelectable)
	{
		char szbuf[32];
		sprintf(szbuf, "menuselect %d\n", m_pItems_guess[m_iSelected_guess].iCommand);
		ClientCmd(szbuf);

		m_pItems_guess = NULL;
		m_iItemCount_guess = 0;
		m_iSelected_guess = 0;
		m_fDisplayed_guess = 0;
		m_fClosable_guess = 0;
		m_iMenuFlags_guess &= ~HUD_ACTIVE;
		gHUD.m_iKeyBits &= ~IN_ATTACK;
	}
}

void CHudZEMenu_guess::SelectNext_guess(void)
{
	if (m_iSelected_guess == m_iItemCount_guess - 1)
		m_iSelected_guess = 0;
	else
		m_iSelected_guess++;

	while (m_pItems_guess[m_iSelected_guess].iSelectable != 1)
	{
		if (m_iSelected_guess == m_iItemCount_guess - 1)
			m_iSelected_guess = 0;
		else
			m_iSelected_guess++;
	}
}

void CHudZEMenu_guess::SelectPrev_guess(void)
{
	if (m_iSelected_guess == 0)
		m_iSelected_guess = m_iItemCount_guess - 1;
	else
		m_iSelected_guess--;

	while (m_pItems_guess[m_iSelected_guess].iSelectable != 1)
	{
		if (m_iSelected_guess == 0)
			m_iSelected_guess = m_iItemCount_guess - 1;
		else
			m_iSelected_guess--;
	}
}
