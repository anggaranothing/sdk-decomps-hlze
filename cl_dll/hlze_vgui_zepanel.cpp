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

CZEPanel::CZEPanel() : Panel( XRES(100), YRES(100), XRES(300), YRES(150) )
{
	g_pZELabel = new Label( "", 0, 0 );
	g_pZELabel->setParent( this );
	g_pZELabel->setPaintBackgroundEnabled( false );
	g_pZELabel->setFgColor( 255, 255, 255, 0 );
	g_pZELabel->setPos( XRES(10), getTall() - YRES(10) - g_pZELabel->getTall() );

	int iY = YRES(10);

	CZEButton *pCrasher = new CZEButton( "Crasher", XRES(10), iY );
	pCrasher->setParent( this );
	pCrasher->addInputSignal( new CZEHandler_Info( "Strong, solid, powerful and... slow", g_pZELabel ) );
	pCrasher->setBgColor( 60, 20, 20, 100 );
	pCrasher->setFgColor( 255, 255, 255, 0 );
	iY += pCrasher->getTall() + YRES(5);
	pCrasher->addActionSignal( new CZEHandler_Buy( 0, pCrasher ) );

	CZEButton *pRusher = new CZEButton( "Rusher", XRES(10), iY );
	pRusher->setParent( this );
	pRusher->addInputSignal( new CZEHandler_Info( "Fastest and deadliest", g_pZELabel ) );
	pRusher->setBgColor( 20, 20, 60, 100 );
	pRusher->setFgColor( 255, 255, 255, 0 );
	iY += pRusher->getTall() + YRES(5);
	pRusher->addActionSignal( new CZEHandler_Buy( 1, pRusher ) );

	CZEButton *pBreeder = new CZEButton( "Breeder", XRES(10), iY );
	pBreeder->setParent( this );
	pBreeder->addInputSignal( new CZEHandler_Info( "Incubator for parasites", g_pZELabel ) );
	pBreeder->setBgColor( 20, 60, 20, 100 );
	pBreeder->setFgColor( 255, 255, 255, 0 );
	pBreeder->addActionSignal( new CZEHandler_Buy( 2, pBreeder ) );
	iY += pBreeder->getTall() + YRES(15);

	m_pClass[0] = pCrasher;
	m_pClass[1] = pRusher;
	m_pClass[2] = pBreeder;

	CZEButton *pClose = new CZEButton( "Close", XRES(10), iY );
	pClose->setParent( this );
	pClose->addInputSignal( new CZEHandler_Info( "Close this menu", g_pZELabel ) );
	pClose->setBgColor( 100, 100, 40, 0 );
	pClose->setFgColor( 255, 255, 255, 0 );
	iY += pClose->getTall() + YRES(5);
	pClose->addActionSignal( this );

	iY = YRES(10);
	int iX = pCrasher->getWide() + XRES(10) * 2;

	CZEButton *pHealth = new CZEButton( "Health Upgrade", iX, iY );
	pHealth->setParent( this );
	pHealth->addInputSignal( new CZEHandler_Info( "+5 healthpoint constantly", g_pZELabel ) );
	pHealth->setBgColor( 100, 40, 40, 100 );
	pHealth->setFgColor( 255, 255, 255, 0 );
	iY += pHealth->getTall() + YRES(5);
	pHealth->addActionSignal( new CZEHandler_Buy( 10, pHealth ) );
	pHealth->setVisible( false );

	CZEButton *pCrasherName = new CZEButton( "Crasher", XRES(10), iY );
	pCrasherName->setParent( this );
	pCrasherName->addInputSignal( new CZEHandler_Info( "That is your class", g_pZELabel ) );
	pCrasherName->setBgColor( 200, 80, 80, 100 );
	pCrasherName->setFgColor( 40, 10, 10, 0 );
	pCrasherName->setVisible( false );

	CZEButton *pArmor = new CZEButton( "Armor Upgrade ", iX, iY );
	pArmor->setParent( this );
	pArmor->addInputSignal( new CZEHandler_Info( "+1 to every 2 gained armor points", g_pZELabel ) );
	pArmor->setBgColor( 80, 30, 30, 100 );
	pArmor->setFgColor( 255, 255, 255, 0 );
	iY += pArmor->getTall() + YRES(5);
	pArmor->addActionSignal( new CZEHandler_Buy( 11, pArmor ) );
	pArmor->setVisible( false );

	CZEButton *pAcid = new CZEButton( "  Acid Throw  ", iX, iY );
	pAcid->setParent( this );
	pAcid->addInputSignal( new CZEHandler_Info( "Ability to throw acid with you claws", g_pZELabel ) );
	pAcid->setBgColor( 60, 20, 20, 100 );
	pAcid->setFgColor( 255, 255, 255, 0 );
	pAcid->addActionSignal( new CZEHandler_Buy( 12, pAcid ) );
	pAcid->setVisible( false );

	m_pCrasher[0] = pCrasherName;
	m_pCrasher[1] = pHealth;
	m_pCrasher[2] = pArmor;
	m_pCrasher[3] = pAcid;

	iY = YRES(10);

	CZEButton *pLongJump = new CZEButton( " Long Jump  ", iX, iY );
	pLongJump->setParent( this );
	pLongJump->addInputSignal( new CZEHandler_Info( "Ability to jump faster and longer", g_pZELabel ) );
	pLongJump->setBgColor( 40, 40, 100, 100 );
	pLongJump->setFgColor( 255, 255, 255, 0 );
	iY += pLongJump->getTall() + YRES(5);
	pLongJump->addActionSignal( new CZEHandler_Buy( 20, pLongJump ) );
	pLongJump->setVisible( false );

	CZEButton *pRusherName = new CZEButton( "Rusher", XRES(10), iY );
	pRusherName->setParent( this );
	pRusherName->addInputSignal( new CZEHandler_Info( "That is your class", g_pZELabel ) );
	pRusherName->setBgColor( 80, 80, 200, 100 );
	pRusherName->setFgColor( 10, 10, 40, 0 );
	pRusherName->setVisible( false );

	CZEButton *pSilent = new CZEButton( "Silent Walk ", iX, iY );
	pSilent->setParent( this );
	pSilent->addInputSignal( new CZEHandler_Info( "Now your steps won't be heard", g_pZELabel ) );
	pSilent->setBgColor( 30, 30, 80, 100 );
	pSilent->setFgColor( 255, 255, 255, 0 );
	iY += pSilent->getTall() + YRES(5);
	pSilent->addActionSignal( new CZEHandler_Buy( 21, pSilent ) );
	pSilent->setVisible( false );

	CZEButton *pIgnore = new CZEButton( "Ignore Armor", iX, iY );
	pIgnore->setParent( this );
	pIgnore->addInputSignal( new CZEHandler_Info( "Ability to pierce any armor", g_pZELabel ) );
	pIgnore->setBgColor( 20, 20, 60, 100 );
	pIgnore->setFgColor( 255, 255, 255, 0 );
	pIgnore->addActionSignal( new CZEHandler_Buy( 22, pIgnore ) );
	pIgnore->setVisible( false );

	m_pRusher[0] = pRusherName;
	m_pRusher[1] = pLongJump;
	m_pRusher[2] = pSilent;
	m_pRusher[3] = pIgnore;

	iY = YRES(10);

	CZEButton *pAmmo = new CZEButton( "Ammo Upgrade ", iX, iY );
	pAmmo->setParent( this );
	pAmmo->addInputSignal( new CZEHandler_Info( "You can carry more ammo", g_pZELabel ) );
	pAmmo->setBgColor( 40, 100, 40, 100 );
	pAmmo->setFgColor( 255, 255, 255, 0 );
	iY += pAmmo->getTall() + YRES(5);
	pAmmo->addActionSignal( new CZEHandler_Buy( 30, pAmmo ) );
	pAmmo->setVisible( false );

	CZEButton *pBreederName = new CZEButton( "Breeder", XRES(10), iY );
	pBreederName->setParent( this );
	pBreederName->addInputSignal( new CZEHandler_Info( "That is your class", g_pZELabel ) );
	pBreederName->setBgColor( 80, 200, 80, 100 );
	pBreederName->setFgColor( 10, 40, 10, 0 );
	pBreederName->setVisible( false );

	CZEButton *pBarnacle = new CZEButton( " Barnacles  ", iX, iY );
	pBarnacle->setParent( this );
	pBarnacle->addInputSignal( new CZEHandler_Info( "Ability to use barnacles as weapon", g_pZELabel ) );
	pBarnacle->setBgColor( 30, 80, 30, 100 );
	pBarnacle->setFgColor( 255, 255, 255, 0 );
	iY += pBarnacle->getTall() + YRES(5);
	pBarnacle->addActionSignal( new CZEHandler_Buy( 31, pBarnacle ) );
	pBarnacle->setVisible( false );

	CZEButton *pOrders = new CZEButton( "Zombie Orders", iX, iY );
	pOrders->setParent( this );
	pOrders->addInputSignal( new CZEHandler_Info( "Ability to command other zombies", g_pZELabel ) );
	pOrders->setBgColor( 20, 60, 20, 100 );
	pOrders->setFgColor( 255, 255, 255, 0 );
	pOrders->addActionSignal( new CZEHandler_Buy( 32, pOrders ) );
	pOrders->setVisible( false );

	m_pBreeder[0] = pBreederName;
	m_pBreeder[1] = pAmmo;
	m_pBreeder[2] = pBarnacle;
	m_pBreeder[3] = pOrders;

	iY = YRES(10);
	iX = pCrasher->getWide() + (float)pHealth->getWide() + XRES(10) * 4;

	CZEButton *pRegen = new CZEButton( " Regeneration  ", iX, iY );
	pRegen->setParent( this );
	pRegen->addInputSignal( new CZEHandler_Info( "Slowly regenerates headcrab hp", g_pZELabel ) );
	pRegen->setBgColor( 120, 50, 50, 100 );
	pRegen->setFgColor( 255, 255, 255, 0 );
	iY += pRegen->getTall() + YRES(5);
	pRegen->addActionSignal( new CZEHandler_Buy( 40, pRegen ) );
	pRegen->setVisible( false );

	CZEButton *pBulletDmg = new CZEButton( "30% bullet dmg", iX, iY );
	pBulletDmg->setParent( this );
	pBulletDmg->addInputSignal( new CZEHandler_Info( "Bullets does only 30% damage to you", g_pZELabel ) );
	pBulletDmg->setBgColor( 100, 40, 40, 100 );
	pBulletDmg->setFgColor( 255, 255, 255, 0 );
	iY += pBulletDmg->getTall() + YRES(5);
	pBulletDmg->addActionSignal( new CZEHandler_Buy( 41, pBulletDmg ) );
	pBulletDmg->setVisible( false );

	CZEButton *pShield = new CZEButton( "    Shield      ", iX, iY );
	pShield->setParent( this );
	pShield->addInputSignal( new CZEHandler_Info( "Ability to protect headcrab with your claws", g_pZELabel ) );
	pShield->setBgColor( 80, 30, 30, 100 );
	pShield->setFgColor( 255, 255, 255, 0 );
	pShield->addActionSignal( new CZEHandler_Buy( 42, pShield ) );
	pShield->setVisible( false );

	m_pTier3[0] = pRegen;
	m_pTier3[1] = pBulletDmg;
	m_pTier3[2] = pShield;

	iY = YRES(10);
	iX = pLongJump->getWide() + (float)pRusher->getWide() + XRES(10) * 4;

	CZEButton *pFrenzy = new CZEButton( "    Frenzy     ", iX, iY );
	pFrenzy->setParent( this );
	pFrenzy->addInputSignal( new CZEHandler_Info( "Drains your ap, but increases the attack speed", g_pZELabel ) );
	pFrenzy->setBgColor( 50, 50, 120, 100 );
	pFrenzy->setFgColor( 255, 255, 255, 0 );
	iY += pFrenzy->getTall() + YRES(5);
	pFrenzy->addActionSignal( new CZEHandler_Buy( 50, pFrenzy ) );
	pFrenzy->setVisible( false );

	CZEButton *pStealth = new CZEButton( "    Stealth    ", iX, iY );
	pStealth->setParent( this );
	pStealth->addInputSignal( new CZEHandler_Info( "Now your steps won't be heard", g_pZELabel ) );
	pStealth->setBgColor( 40, 40, 100, 100 );
	pStealth->setFgColor( 255, 255, 255, 0 );
	iY += pStealth->getTall() + YRES(5);
	pStealth->addActionSignal( new CZEHandler_Buy( 51, pStealth ) );
	pStealth->setVisible( false );

	CZEButton *pCritical = new CZEButton( "Critical Strike", iX, iY );
	pCritical->setParent( this );
	pCritical->addInputSignal( new CZEHandler_Info( "Instantly kills not awared enemy", g_pZELabel ) );
	pCritical->setBgColor( 30, 30, 80, 100 );
	pCritical->setFgColor( 255, 255, 255, 0 );
	pCritical->addActionSignal( new CZEHandler_Buy( 52, pCritical ) );
	pCritical->setVisible( false );

	m_pTier3[3] = pFrenzy;
	m_pTier3[4] = pStealth;
	m_pTier3[5] = pCritical;

	iY = YRES(10);
	iX = pBreeder->getWide() + (float)pAmmo->getWide() + XRES(10) * 4;

	CZEButton *pBabyCrabs = new CZEButton( " BabyCrabs ", iX, iY );
	pBabyCrabs->setParent( this );
	pBabyCrabs->addInputSignal( new CZEHandler_Info( "Creates an babycrab eggsack on you", g_pZELabel ) );
	pBabyCrabs->setBgColor( 50, 120, 50, 100 );
	pBabyCrabs->setFgColor( 255, 255, 255, 0 );
	iY += pBabyCrabs->getTall() + YRES(5);
	pBabyCrabs->addActionSignal( new CZEHandler_Buy( 60, pBabyCrabs ) );
	pBabyCrabs->setVisible( false );

	CZEButton *pResurrect = new CZEButton( "Mass Ressurect", iX, iY );
	pResurrect->setParent( this );
	pResurrect->addInputSignal( new CZEHandler_Info( "Allows you to ressurect dead zombies", g_pZELabel ) );
	pResurrect->setBgColor( 40, 100, 40, 100 );
	pResurrect->setFgColor( 255, 255, 255, 0 );
	iY += pResurrect->getTall() + YRES(5);
	pResurrect->addActionSignal( new CZEHandler_Buy( 61, pResurrect ) );
	pResurrect->setVisible( false );

	CZEButton *pMove = new CZEButton( " Move Command ", iX, iY );
	pMove->setParent( this );
	pMove->addInputSignal( new CZEHandler_Info( "Allows you to order zombies and headcrabs to move somewhere", g_pZELabel ) );
	pMove->setBgColor( 30, 80, 30, 100 );
	pMove->setFgColor( 255, 255, 255, 0 );
	pMove->addActionSignal( new CZEHandler_Buy( 62, pMove ) );
	pMove->setVisible( false );

	m_pTier3[6] = pBabyCrabs;
	m_pTier3[7] = pResurrect;
	m_pTier3[8] = pMove;

	setBgColor( 0, 0, 0, 120 );
	setBorder( new LineBorder );
}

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
				break;
			case 2:
				g_pZEPanel->m_pRusher[1]->Highlight();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				break;
			}
			break;
		case 2:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->ShowTier3( 1 );
				g_pZEPanel->m_pCrasher[2]->Highlight();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->m_pRusher[2]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pBreeder[2]->Highlight();
				break;
			}
			break;
		case 3:
			switch ( g_iZEClass )
			{
			case 1:
				g_pZEPanel->m_pCrasher[3]->Highlight();
				break;
			case 2:
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[3]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pBreeder[3]->Highlight();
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
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pRusher[2]->Highlight();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pBreeder[2]->Highlight();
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
				break;
			case 2:
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pRusher[3]->Highlight();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pBreeder[3]->Highlight();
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
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[2]->Highlight();
				g_pZEPanel->m_pRusher[3]->Highlight();
				break;
			case 3:
				g_pZEPanel->m_pBreeder[2]->Highlight();
				g_pZEPanel->m_pBreeder[3]->Highlight();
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
				break;
			case 2:
				g_pZEPanel->ShowTier3( 4 );
				g_pZEPanel->ShowTier3( 5 );
				g_pZEPanel->m_pRusher[1]->Highlight();
				g_pZEPanel->m_pRusher[2]->Highlight();
				g_pZEPanel->m_pRusher[3]->Highlight();
				break;
			case 3:
				g_pZEPanel->ShowTier3( 6 );
				g_pZEPanel->ShowTier3( 7 );
				g_pZEPanel->m_pBreeder[1]->Highlight();
				g_pZEPanel->m_pBreeder[2]->Highlight();
				g_pZEPanel->m_pBreeder[3]->Highlight();
				break;
			}
			break;
		default:
			gEngfuncs.Con_Printf( "Z_Ed ERROR: wrong upgrade number on t2!\n" );
			break;
		}

		switch ( iTier3 )
		{
		case 0:
			g_pZEPanel->m_pTier3[0]->Dim();
			g_pZEPanel->m_pTier3[1]->Dim();
			g_pZEPanel->m_pTier3[2]->Dim();
			g_pZEPanel->m_pTier3[3]->Dim();
			g_pZEPanel->m_pTier3[4]->Dim();
			g_pZEPanel->m_pTier3[5]->Dim();
			g_pZEPanel->m_pTier3[6]->Dim();
			g_pZEPanel->m_pTier3[7]->Dim();
			g_pZEPanel->m_pTier3[8]->Dim();
			break;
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
	// sic: three free inline sites (no code): retail's inliner shares inline only the first
	// button group of each menu
	Vector vUnused; vUnused[0]; vUnused[1];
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
