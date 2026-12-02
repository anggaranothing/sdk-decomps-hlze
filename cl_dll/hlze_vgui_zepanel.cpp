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
// hlze_vgui_zepanel.cpp
//
// Zombie Edition: the mod's buy panel.
//

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include "vgui_TeamFortressViewport.h"

// TODO: unconfirmed names, except g_iZEUpgrade ("wrong upgrade number" strings).
// Retail defines these four and g_pZEPanel in the viewport's object: its .bss
// sorts them by name hash among g_iPlayerClass, g_iUser1, g_iUser2 and
// g_iTeamNumber (key, label, upgrade, panel, user1, user2, class, team number).
Label *g_pZELabel;
int g_iZEKey;
int g_iZEClass;
int g_iZEUpgrade;

#include "hlze_vgui_zepanel.h"

int __MsgFunc_BuyKey( const char *pszName, int iSize, void *pbuf )
{
	if ( !g_pZEPanel->isVisible() )
	{
		BEGIN_READ( pbuf, iSize );
		g_iZEKey = READ_BYTE();
		g_iZEClass = READ_BYTE();
		int iTier2 = READ_BYTE();
		int iTier3 = READ_BYTE();

		g_pZEPanel->HideCrasherTier3();
		g_pZEPanel->HideRusherTier3();
		g_pZEPanel->HideBreederTier3();

		switch ( iTier2 )
		{
		case 0:
			g_pZEPanel->HideCrasherTier3();
			g_pZEPanel->HideBreederTier3();
			g_pZEPanel->HideRusherTier3();
			g_pZEPanel->m_pCrasher[1]->Dim();
			g_pZEPanel->m_pCrasher[2]->Dim();
			g_pZEPanel->m_pCrasher[3]->Dim();
			g_pZEPanel->m_pRusher[1]->Dim();
			g_pZEPanel->m_pRusher[2]->Dim();
			g_pZEPanel->m_pRusher[3]->Dim();
			g_pZEPanel->m_pBreeder[1]->Dim();
			g_pZEPanel->m_pBreeder[2]->Dim();
			g_pZEPanel->m_pBreeder[3]->Dim();
			break;
		case 1:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 0 );
				g_pZEPanel->m_pCrasher[1]->Highlight();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			}
			break;
		case 2:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 1 );
				g_pZEPanel->m_pCrasher[2]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->m_pRusher[2]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->m_pBreeder[2]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			}
			break;
		case 3:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pCrasher[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->m_pBreeder[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				break;
			}
			break;
		case 4:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 0 );
				g_pZEPanel->ShowTier3( 1 );
				g_pZEPanel->m_pCrasher[1]->Highlight();
				g_pZEPanel->m_pCrasher[2]->Highlight();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pRusher[2]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pBreeder[2]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			}
			break;
		case 5:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 0 );
				g_pZEPanel->m_pCrasher[1]->Highlight();
				g_pZEPanel->m_pCrasher[3]->Highlight();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pRusher[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pBreeder[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				break;
			}
			break;
		case 6:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 1 );
				g_pZEPanel->m_pCrasher[2]->Highlight();
				g_pZEPanel->m_pCrasher[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[2]->Highlight();
				g_pZEPanel->m_pRusher[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->m_pBreeder[2]->Highlight();
				g_pZEPanel->m_pBreeder[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				break;
			}
			break;
		case 7:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 0 );
				g_pZEPanel->ShowTier3( 1 );
				g_pZEPanel->m_pCrasher[1]->Highlight();
				g_pZEPanel->m_pCrasher[2]->Highlight();
				g_pZEPanel->m_pCrasher[3]->Highlight();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pRusher[2]->Highlight();
				g_pZEPanel->m_pRusher[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pBreeder[1]->Dim();
				g_pZEPanel->m_pBreeder[2]->Dim();
				g_pZEPanel->m_pBreeder[3]->Dim();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pBreeder[2]->Highlight();
				g_pZEPanel->m_pBreeder[3]->Highlight();
				g_pZEPanel->m_pCrasher[1]->Dim();
				g_pZEPanel->m_pCrasher[2]->Dim();
				g_pZEPanel->m_pCrasher[3]->Dim();
				g_pZEPanel->m_pRusher[1]->Dim();
				g_pZEPanel->m_pRusher[2]->Dim();
				g_pZEPanel->m_pRusher[3]->Dim();
				break;
			}
			break;
		default:
			gEngfuncs.Con_Printf( "Z_Ed ERROR: wrong upgrade number on t2!\n" );
			break;
		}

		g_pZEPanel->m_pTier3[0]->Dim();
		g_pZEPanel->m_pTier3[1]->Dim();
		g_pZEPanel->m_pTier3[2]->Dim();
		g_pZEPanel->m_pTier3[3]->Dim();
		g_pZEPanel->m_pTier3[4]->Dim();
		g_pZEPanel->m_pTier3[5]->Dim();
		g_pZEPanel->m_pTier3[6]->Dim();
		g_pZEPanel->m_pTier3[7]->Dim();
		g_pZEPanel->m_pTier3[8]->Dim();

		switch ( iTier3 )
		{
		case 1:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pTier3[0]->Highlight();
				break;
			case 2:
				g_pZEPanel->m_pTier3[3]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pTier3[6]->Highlight();
				break;
			}
			break;
		case 2:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pTier3[1]->Highlight();
				break;
			case 2:
				g_pZEPanel->m_pTier3[4]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pTier3[7]->Highlight();
				break;
			}
			break;
		case 3:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pTier3[2]->Highlight();
				break;
			case 2:
				g_pZEPanel->m_pTier3[5]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pTier3[8]->Highlight();
				break;
			}
			break;
		case 4:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pTier3[0]->Highlight();
				g_pZEPanel->m_pTier3[1]->Highlight();
				break;
			case 2:
				g_pZEPanel->m_pTier3[3]->Highlight();
				g_pZEPanel->m_pTier3[4]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pTier3[6]->Highlight();
				g_pZEPanel->m_pTier3[7]->Highlight();
				break;
			}
			break;
		case 5:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pTier3[0]->Highlight();
				g_pZEPanel->m_pTier3[2]->Highlight();
				break;
			case 2:
				g_pZEPanel->m_pTier3[3]->Highlight();
				g_pZEPanel->m_pTier3[5]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pTier3[6]->Highlight();
				g_pZEPanel->m_pTier3[8]->Highlight();
				break;
			}
			break;
		case 6:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pTier3[1]->Highlight();
				g_pZEPanel->m_pTier3[2]->Highlight();
				break;
			case 2:
				g_pZEPanel->m_pTier3[4]->Highlight();
				g_pZEPanel->m_pTier3[5]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pTier3[7]->Highlight();
				g_pZEPanel->m_pTier3[8]->Highlight();
				break;
			}
			break;
		case 7:
			switch ( g_iZEClass )
			{
			case 1:
			case 2:
			case 3:
				g_pZEPanel->m_pTier3[0]->Highlight();
				g_pZEPanel->m_pTier3[1]->Highlight();
				g_pZEPanel->m_pTier3[2]->Highlight();
				break;
			}
			break;
		default:
			gEngfuncs.Con_Printf( "Z_Ed ERROR: wrong upgrade number t3!\n" );
			break;
		}

		switch ( g_iZEClass )
		{
		case 1:
			g_pZEPanel->ShowCrasherMenu();
			break;
		case 2:
			g_pZEPanel->ShowRusherMenu();
			break;
		case 3:
			g_pZEPanel->ShowBreederMenu();
			break;
		default:
			g_pZEPanel->ShowClassChoice();
			break;
		}

		g_pZEPanel->setVisible( true );
		gEngfuncs.Con_Printf( "opening menu..." );
	}
	else
	{
		g_pZEPanel->setVisible( false );
		gViewPort->UpdateCursorState();
	}

	return g_iZEKey;
}

int __MsgFunc_T1Chckd( const char *pszName, int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	g_iZEClass = READ_BYTE();

	g_pZEPanel->setVisible( false );

	switch ( g_iZEClass )
	{
	case 1:
		g_pZEPanel->ShowCrasherMenu();
		break;
	case 2:
		g_pZEPanel->ShowRusherMenu();
		break;
	case 3:
		g_pZEPanel->ShowBreederMenu();
		break;
	default:
		gEngfuncs.Con_Printf( "Z_Ed ERROR: class is not 1, 2 or 3!\n" );
		break;
	}

	g_pZEPanel->setVisible( true );
#ifndef HLZE_NO_SIC
	// sic: two free inline sites (no code): retail's inliner shares inline only the first
	// button group of each menu
	Vector vUnused; vUnused[0];
#endif
	return g_iZEClass;
}

int __MsgFunc_T2NewBut( const char *pszName, int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	g_iZEUpgrade = READ_BYTE();

	g_pZEPanel->setVisible( false );

	switch ( g_iZEUpgrade )
	{
	case 14:
		g_pZEPanel->ShowTier3( 0 );
		break;
	case 12:
		g_pZEPanel->ShowTier3( 1 );
		break;
	case 16:
		g_pZEPanel->ShowTier3( 4 );
		break;
	case 17:
		g_pZEPanel->ShowTier3( 5 );
		break;
	case 10:
		g_pZEPanel->ShowTier3( 6 );
		break;
	case 18:
		g_pZEPanel->ShowTier3( 7 );
		break;
	default:
		gEngfuncs.Con_Printf( "Z_Ed ERROR: wrong upgrade number newbut!\n" );
		break;
	}

	g_pZEPanel->setVisible( true );
	return g_iZEUpgrade;
}

int __MsgFunc_T2Chckd( const char *pszName, int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	g_iZEUpgrade = READ_BYTE();

	g_pZEPanel->setVisible( false );
	g_pZEPanel->setVisible( true );

	switch ( g_iZEUpgrade )
	{
	case 10:
		g_pZEPanel->m_pCrasher[1]->Highlight();
		break;
	case 11:
		g_pZEPanel->m_pCrasher[2]->Highlight();
		break;
	case 12:
		g_pZEPanel->m_pCrasher[3]->Highlight();
		break;
	case 20:
		g_pZEPanel->m_pRusher[1]->Highlight();
		break;
	case 21:
		g_pZEPanel->m_pRusher[2]->Highlight();
		break;
	case 22:
		g_pZEPanel->m_pRusher[3]->Highlight();
		break;
	case 30:
		g_pZEPanel->m_pBreeder[1]->Highlight();
		break;
	case 31:
		g_pZEPanel->m_pBreeder[2]->Highlight();
		break;
	case 32:
		g_pZEPanel->m_pBreeder[3]->Highlight();
		break;
	case 40:
		g_pZEPanel->m_pTier3[0]->Highlight();
		break;
	case 41:
		g_pZEPanel->m_pTier3[1]->Highlight();
		break;
	case 42:
		g_pZEPanel->m_pTier3[2]->Highlight();
		break;
	case 50:
		g_pZEPanel->m_pTier3[3]->Highlight();
		break;
	case 51:
		g_pZEPanel->m_pTier3[4]->Highlight();
		break;
	case 52:
		g_pZEPanel->m_pTier3[5]->Highlight();
		break;
	case 60:
		g_pZEPanel->m_pTier3[6]->Highlight();
		break;
	case 61:
		g_pZEPanel->m_pTier3[7]->Highlight();
		break;
	case 62:
		g_pZEPanel->m_pTier3[8]->Highlight();
		break;
	default:
		gEngfuncs.Con_Printf( "MsgT2Chckd error\n" );
		break;
	}

	return 1;
}

// Hooks the buy menu's messages
void ZEMenu_HookMessages( void )
{
	gEngfuncs.pfnHookUserMsg( "BuyKey", __MsgFunc_BuyKey );
	gEngfuncs.pfnHookUserMsg( "T1Chckd", __MsgFunc_T1Chckd );
	gEngfuncs.pfnHookUserMsg( "T2NewBut", __MsgFunc_T2NewBut );
	gEngfuncs.pfnHookUserMsg( "T2Chckd", __MsgFunc_T2Chckd );
}

// The close button
void CZEPanel::actionPerformed( Panel *panel )
{
	setVisible( false );
	gViewPort->UpdateCursorState();
}
