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

zemenuitem_t g_ZETestMenu[] =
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

DECLARE_MESSAGE(m_ZEMenu, menuopen )

int CHudZEMenu::Init(void)
{
	HOOK_MESSAGE(menuopen);

	gHUD.AddHudElem(this);
	InitHUDData();
	return 1;
}

void CHudZEMenu::InitHUDData(void)
{
	UnpackRGB(m_iSelR, m_iSelG, m_iSelB, 0x00FFFFFF);
	UnpackRGB(m_iR, m_iG, m_iB, RGB_CRABSUIT);
	m_pItems = NULL;
	m_fDisplayed = 0;
	m_fClosable = 0;
	m_iItemCount = 0;
	m_iSelected = 0;
}

void CHudZEMenu::Reset(void)
{
}

int CHudZEMenu::VidInit(void)
{
	return 1;
}

int CHudZEMenu::Draw(float flTime)
{
	int iLeft = ScreenWidth / 4;
	int y = (ScreenHeight - m_iItemCount * 12) / 2;

	for (int i = 0; i < m_iItemCount; i++)
	{
		int x = iLeft;

		if (m_pItems[i].iCentered == 1)
		{
			int len = 0;
			while (m_pItems[i].szText[len])
				len++;

			x = (ScreenWidth - len * 15) / 2;
		}

		if (i == m_iSelected)
			gHUD.DrawHudString(x, y, ScreenWidth, m_pItems[i].szText, m_iSelR, m_iSelG, m_iSelB);
		else
			gHUD.DrawHudString(x, y, ScreenWidth, m_pItems[i].szText, m_iR, m_iG, m_iB);

		y += 12;
	}

	return 1;
}

int CHudZEMenu:: MsgFunc_menuopen(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	gEngfuncs.pfnConsolePrint( "Msg hooked!\n" );

	READ_BYTE();
	m_fClosable = READ_BYTE() != 0;
	m_pItems = g_ZETestMenu;
	m_iItemCount = 10;
	m_iSelected = 0;

	if (!g_ZETestMenu[0].iSelectable)
		SelectNext();

	m_fDisplayed = 1;
	m_iMenuFlags |= HUD_ACTIVE;
	return 1;
}

void CHudZEMenu::Select(void)
{
	if (m_pItems && m_fDisplayed && m_pItems[m_iSelected].iSelectable)
	{
		char szbuf[32];
		sprintf(szbuf, "menuselect %d\n", m_pItems[m_iSelected].iCommand);
		ClientCmd(szbuf);

		m_pItems = NULL;
		m_iItemCount = 0;
		m_iSelected = 0;
		m_fDisplayed = 0;
		m_fClosable = 0;
		m_iMenuFlags &= ~HUD_ACTIVE;
		gHUD.m_iKeyBits &= ~IN_ATTACK;
	}
}

void CHudZEMenu::SelectNext(void)
{
	if (m_iSelected == m_iItemCount - 1)
		m_iSelected = 0;
	else
		m_iSelected++;

	while (m_pItems[m_iSelected].iSelectable != 1)
	{
		if (m_iSelected == m_iItemCount - 1)
			m_iSelected = 0;
		else
			m_iSelected++;
	}
}

void CHudZEMenu::SelectPrev(void)
{
	if (m_iSelected == 0)
		m_iSelected = m_iItemCount - 1;
	else
		m_iSelected--;

	while (m_pItems[m_iSelected].iSelectable != 1)
	{
		if (m_iSelected == 0)
			m_iSelected = m_iItemCount - 1;
		else
			m_iSelected--;
	}
}
