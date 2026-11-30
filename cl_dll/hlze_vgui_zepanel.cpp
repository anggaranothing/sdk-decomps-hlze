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

Label *g_pZELabel_guess;
int g_iZEKey_guess;
int g_iZEClass_guess;
int g_iZEUpgrade_guess;

#include "hlze_vgui_zepanel.h"

CZEPanel_guess::CZEPanel_guess() : Panel( XRES(100), YRES(100), XRES(300), YRES(150) )
{
	g_pZELabel_guess = new Label( "", 0, 0 );
	g_pZELabel_guess->setParent( this );
	g_pZELabel_guess->setPaintBackgroundEnabled( false );
	g_pZELabel_guess->setFgColor( 255, 255, 255, 0 );
	g_pZELabel_guess->setPos( XRES(10), getTall() - YRES(10) - g_pZELabel_guess->getTall() );

	int iY = YRES(10);

	CZEButton_guess *pCrasher = new CZEButton_guess( "Crasher", XRES(10), iY );
	pCrasher->setParent( this );
	pCrasher->addInputSignal( new CZEHandler_Info_guess( "Strong, solid, powerful and... slow", g_pZELabel_guess ) );
	pCrasher->setBgColor( 60, 20, 20, 100 );
	pCrasher->setFgColor( 255, 255, 255, 0 );
	iY += pCrasher->getTall() + YRES(5);
	pCrasher->addActionSignal( new CZEHandler_Buy_guess( 0, pCrasher ) );

	CZEButton_guess *pRusher = new CZEButton_guess( "Rusher", XRES(10), iY );
	pRusher->setParent( this );
	pRusher->addInputSignal( new CZEHandler_Info_guess( "Fastest and deadliest", g_pZELabel_guess ) );
	pRusher->setBgColor( 20, 20, 60, 100 );
	pRusher->setFgColor( 255, 255, 255, 0 );
	iY += pRusher->getTall() + YRES(5);
	pRusher->addActionSignal( new CZEHandler_Buy_guess( 1, pRusher ) );

	CZEButton_guess *pBreeder = new CZEButton_guess( "Breeder", XRES(10), iY );
	pBreeder->setParent( this );
	pBreeder->addInputSignal( new CZEHandler_Info_guess( "Incubator for parasites", g_pZELabel_guess ) );
	pBreeder->setBgColor( 20, 60, 20, 100 );
	pBreeder->setFgColor( 255, 255, 255, 0 );
	pBreeder->addActionSignal( new CZEHandler_Buy_guess( 2, pBreeder ) );
	iY += pBreeder->getTall() + YRES(15);

	m_pClass_guess[0] = pCrasher;
	m_pClass_guess[1] = pRusher;
	m_pClass_guess[2] = pBreeder;

	CZEButton_guess *pClose = new CZEButton_guess( "Close", XRES(10), iY );
	pClose->setParent( this );
	pClose->addInputSignal( new CZEHandler_Info_guess( "Close this menu", g_pZELabel_guess ) );
	pClose->setBgColor( 100, 100, 40, 0 );
	pClose->setFgColor( 255, 255, 255, 0 );
	iY += pClose->getTall() + YRES(5);
	pClose->addActionSignal( this );

	iY = YRES(10);
	int iX = pCrasher->getWide() + XRES(10) * 2;

	CZEButton_guess *pHealth = new CZEButton_guess( "Health Upgrade", iX, iY );
	pHealth->setParent( this );
	pHealth->addInputSignal( new CZEHandler_Info_guess( "+5 healthpoint constantly", g_pZELabel_guess ) );
	pHealth->setBgColor( 100, 40, 40, 100 );
	pHealth->setFgColor( 255, 255, 255, 0 );
	iY += pHealth->getTall() + YRES(5);
	pHealth->addActionSignal( new CZEHandler_Buy_guess( 10, pHealth ) );
	pHealth->setVisible( false );

	CZEButton_guess *pCrasherName = new CZEButton_guess( "Crasher", XRES(10), iY );
	pCrasherName->setParent( this );
	pCrasherName->addInputSignal( new CZEHandler_Info_guess( "That is your class", g_pZELabel_guess ) );
	pCrasherName->setBgColor( 200, 80, 80, 100 );
	pCrasherName->setFgColor( 40, 10, 10, 0 );
	pCrasherName->setVisible( false );

	CZEButton_guess *pArmor = new CZEButton_guess( "Armor Upgrade ", iX, iY );
	pArmor->setParent( this );
	pArmor->addInputSignal( new CZEHandler_Info_guess( "+1 to every 2 gained armor points", g_pZELabel_guess ) );
	pArmor->setBgColor( 80, 30, 30, 100 );
	pArmor->setFgColor( 255, 255, 255, 0 );
	iY += pArmor->getTall() + YRES(5);
	pArmor->addActionSignal( new CZEHandler_Buy_guess( 11, pArmor ) );
	pArmor->setVisible( false );

	CZEButton_guess *pAcid = new CZEButton_guess( "  Acid Throw  ", iX, iY );
	pAcid->setParent( this );
	pAcid->addInputSignal( new CZEHandler_Info_guess( "Ability to throw acid with you claws", g_pZELabel_guess ) );
	pAcid->setBgColor( 60, 20, 20, 100 );
	pAcid->setFgColor( 255, 255, 255, 0 );
	pAcid->addActionSignal( new CZEHandler_Buy_guess( 12, pAcid ) );
	pAcid->setVisible( false );

	m_pCrasher_guess[0] = pCrasherName;
	m_pCrasher_guess[1] = pHealth;
	m_pCrasher_guess[2] = pArmor;
	m_pCrasher_guess[3] = pAcid;

	iY = YRES(10);

	CZEButton_guess *pLongJump = new CZEButton_guess( " Long Jump  ", iX, iY );
	pLongJump->setParent( this );
	pLongJump->addInputSignal( new CZEHandler_Info_guess( "Ability to jump faster and longer", g_pZELabel_guess ) );
	pLongJump->setBgColor( 40, 40, 100, 100 );
	pLongJump->setFgColor( 255, 255, 255, 0 );
	iY += pLongJump->getTall() + YRES(5);
	pLongJump->addActionSignal( new CZEHandler_Buy_guess( 20, pLongJump ) );
	pLongJump->setVisible( false );

	CZEButton_guess *pRusherName = new CZEButton_guess( "Rusher", XRES(10), iY );
	pRusherName->setParent( this );
	pRusherName->addInputSignal( new CZEHandler_Info_guess( "That is your class", g_pZELabel_guess ) );
	pRusherName->setBgColor( 80, 80, 200, 100 );
	pRusherName->setFgColor( 10, 10, 40, 0 );
	pRusherName->setVisible( false );

	CZEButton_guess *pSilent = new CZEButton_guess( "Silent Walk ", iX, iY );
	pSilent->setParent( this );
	pSilent->addInputSignal( new CZEHandler_Info_guess( "Now your steps won't be heard", g_pZELabel_guess ) );
	pSilent->setBgColor( 30, 30, 80, 100 );
	pSilent->setFgColor( 255, 255, 255, 0 );
	iY += pSilent->getTall() + YRES(5);
	pSilent->addActionSignal( new CZEHandler_Buy_guess( 21, pSilent ) );
	pSilent->setVisible( false );

	CZEButton_guess *pIgnore = new CZEButton_guess( "Ignore Armor", iX, iY );
	pIgnore->setParent( this );
	pIgnore->addInputSignal( new CZEHandler_Info_guess( "Ability to pierce any armor", g_pZELabel_guess ) );
	pIgnore->setBgColor( 20, 20, 60, 100 );
	pIgnore->setFgColor( 255, 255, 255, 0 );
	pIgnore->addActionSignal( new CZEHandler_Buy_guess( 22, pIgnore ) );
	pIgnore->setVisible( false );

	m_pRusher_guess[0] = pRusherName;
	m_pRusher_guess[1] = pLongJump;
	m_pRusher_guess[2] = pSilent;
	m_pRusher_guess[3] = pIgnore;

	iY = YRES(10);

	CZEButton_guess *pAmmo = new CZEButton_guess( "Ammo Upgrade ", iX, iY );
	pAmmo->setParent( this );
	pAmmo->addInputSignal( new CZEHandler_Info_guess( "You can carry more ammo", g_pZELabel_guess ) );
	pAmmo->setBgColor( 40, 100, 40, 100 );
	pAmmo->setFgColor( 255, 255, 255, 0 );
	iY += pAmmo->getTall() + YRES(5);
	pAmmo->addActionSignal( new CZEHandler_Buy_guess( 30, pAmmo ) );
	pAmmo->setVisible( false );

	CZEButton_guess *pBreederName = new CZEButton_guess( "Breeder", XRES(10), iY );
	pBreederName->setParent( this );
	pBreederName->addInputSignal( new CZEHandler_Info_guess( "That is your class", g_pZELabel_guess ) );
	pBreederName->setBgColor( 80, 200, 80, 100 );
	pBreederName->setFgColor( 10, 40, 10, 0 );
	pBreederName->setVisible( false );

	CZEButton_guess *pBarnacle = new CZEButton_guess( " Barnacles  ", iX, iY );
	pBarnacle->setParent( this );
	pBarnacle->addInputSignal( new CZEHandler_Info_guess( "Ability to use barnacles as weapon", g_pZELabel_guess ) );
	pBarnacle->setBgColor( 30, 80, 30, 100 );
	pBarnacle->setFgColor( 255, 255, 255, 0 );
	iY += pBarnacle->getTall() + YRES(5);
	pBarnacle->addActionSignal( new CZEHandler_Buy_guess( 31, pBarnacle ) );
	pBarnacle->setVisible( false );

	CZEButton_guess *pOrders = new CZEButton_guess( "Zombie Orders", iX, iY );
	pOrders->setParent( this );
	pOrders->addInputSignal( new CZEHandler_Info_guess( "Ability to command other zombies", g_pZELabel_guess ) );
	pOrders->setBgColor( 20, 60, 20, 100 );
	pOrders->setFgColor( 255, 255, 255, 0 );
	pOrders->addActionSignal( new CZEHandler_Buy_guess( 32, pOrders ) );
	pOrders->setVisible( false );

	m_pBreeder_guess[0] = pBreederName;
	m_pBreeder_guess[1] = pAmmo;
	m_pBreeder_guess[2] = pBarnacle;
	m_pBreeder_guess[3] = pOrders;

	iY = YRES(10);
	iX = pCrasher->getWide() + (float)pHealth->getWide() + XRES(10) * 4;

	CZEButton_guess *pRegen = new CZEButton_guess( " Regeneration  ", iX, iY );
	pRegen->setParent( this );
	pRegen->addInputSignal( new CZEHandler_Info_guess( "Slowly regenerates headcrab hp", g_pZELabel_guess ) );
	pRegen->setBgColor( 120, 50, 50, 100 );
	pRegen->setFgColor( 255, 255, 255, 0 );
	iY += pRegen->getTall() + YRES(5);
	pRegen->addActionSignal( new CZEHandler_Buy_guess( 40, pRegen ) );
	pRegen->setVisible( false );

	CZEButton_guess *pBulletDmg = new CZEButton_guess( "30% bullet dmg", iX, iY );
	pBulletDmg->setParent( this );
	pBulletDmg->addInputSignal( new CZEHandler_Info_guess( "Bullets does only 30% damage to you", g_pZELabel_guess ) );
	pBulletDmg->setBgColor( 100, 40, 40, 100 );
	pBulletDmg->setFgColor( 255, 255, 255, 0 );
	iY += pBulletDmg->getTall() + YRES(5);
	pBulletDmg->addActionSignal( new CZEHandler_Buy_guess( 41, pBulletDmg ) );
	pBulletDmg->setVisible( false );

	CZEButton_guess *pShield = new CZEButton_guess( "    Shield      ", iX, iY );
	pShield->setParent( this );
	pShield->addInputSignal( new CZEHandler_Info_guess( "Ability to protect headcrab with your claws", g_pZELabel_guess ) );
	pShield->setBgColor( 80, 30, 30, 100 );
	pShield->setFgColor( 255, 255, 255, 0 );
	pShield->addActionSignal( new CZEHandler_Buy_guess( 42, pShield ) );
	pShield->setVisible( false );

	m_pTier3_guess[0] = pRegen;
	m_pTier3_guess[1] = pBulletDmg;
	m_pTier3_guess[2] = pShield;

	iY = YRES(10);
	iX = pLongJump->getWide() + (float)pRusher->getWide() + XRES(10) * 4;

	CZEButton_guess *pFrenzy = new CZEButton_guess( "    Frenzy     ", iX, iY );
	pFrenzy->setParent( this );
	pFrenzy->addInputSignal( new CZEHandler_Info_guess( "Drains your ap, but increases the attack speed", g_pZELabel_guess ) );
	pFrenzy->setBgColor( 50, 50, 120, 100 );
	pFrenzy->setFgColor( 255, 255, 255, 0 );
	iY += pFrenzy->getTall() + YRES(5);
	pFrenzy->addActionSignal( new CZEHandler_Buy_guess( 50, pFrenzy ) );
	pFrenzy->setVisible( false );

	CZEButton_guess *pStealth = new CZEButton_guess( "    Stealth    ", iX, iY );
	pStealth->setParent( this );
	pStealth->addInputSignal( new CZEHandler_Info_guess( "Now your steps won't be heard", g_pZELabel_guess ) );
	pStealth->setBgColor( 40, 40, 100, 100 );
	pStealth->setFgColor( 255, 255, 255, 0 );
	iY += pStealth->getTall() + YRES(5);
	pStealth->addActionSignal( new CZEHandler_Buy_guess( 51, pStealth ) );
	pStealth->setVisible( false );

	CZEButton_guess *pCritical = new CZEButton_guess( "Critical Strike", iX, iY );
	pCritical->setParent( this );
	pCritical->addInputSignal( new CZEHandler_Info_guess( "Instantly kills not awared enemy", g_pZELabel_guess ) );
	pCritical->setBgColor( 30, 30, 80, 100 );
	pCritical->setFgColor( 255, 255, 255, 0 );
	pCritical->addActionSignal( new CZEHandler_Buy_guess( 52, pCritical ) );
	pCritical->setVisible( false );

	m_pTier3_guess[3] = pFrenzy;
	m_pTier3_guess[4] = pStealth;
	m_pTier3_guess[5] = pCritical;

	iY = YRES(10);
	iX = pBreeder->getWide() + (float)pAmmo->getWide() + XRES(10) * 4;

	CZEButton_guess *pBabyCrabs = new CZEButton_guess( " BabyCrabs ", iX, iY );
	pBabyCrabs->setParent( this );
	pBabyCrabs->addInputSignal( new CZEHandler_Info_guess( "Creates an babycrab eggsack on you", g_pZELabel_guess ) );
	pBabyCrabs->setBgColor( 50, 120, 50, 100 );
	pBabyCrabs->setFgColor( 255, 255, 255, 0 );
	iY += pBabyCrabs->getTall() + YRES(5);
	pBabyCrabs->addActionSignal( new CZEHandler_Buy_guess( 60, pBabyCrabs ) );
	pBabyCrabs->setVisible( false );

	CZEButton_guess *pResurrect = new CZEButton_guess( "Mass Ressurect", iX, iY );
	pResurrect->setParent( this );
	pResurrect->addInputSignal( new CZEHandler_Info_guess( "Allows you to ressurect dead zombies", g_pZELabel_guess ) );
	pResurrect->setBgColor( 40, 100, 40, 100 );
	pResurrect->setFgColor( 255, 255, 255, 0 );
	iY += pResurrect->getTall() + YRES(5);
	pResurrect->addActionSignal( new CZEHandler_Buy_guess( 61, pResurrect ) );
	pResurrect->setVisible( false );

	CZEButton_guess *pMove = new CZEButton_guess( " Move Command ", iX, iY );
	pMove->setParent( this );
	pMove->addInputSignal( new CZEHandler_Info_guess( "Allows you to order zombies and headcrabs to move somewhere", g_pZELabel_guess ) );
	pMove->setBgColor( 30, 80, 30, 100 );
	pMove->setFgColor( 255, 255, 255, 0 );
	pMove->addActionSignal( new CZEHandler_Buy_guess( 62, pMove ) );
	pMove->setVisible( false );

	m_pTier3_guess[6] = pBabyCrabs;
	m_pTier3_guess[7] = pResurrect;
	m_pTier3_guess[8] = pMove;

	setBgColor( 0, 0, 0, 120 );
	setBorder( new LineBorder );
}

int __MsgFunc_BuyKey( const char *pszName, int iSize, void *pbuf )
{
	if ( !g_pZEPanel_guess->isVisible() )
	{
		BEGIN_READ( pbuf, iSize );
		g_iZEKey_guess = READ_BYTE();
		g_iZEClass_guess = READ_BYTE();
		int iTier2 = READ_BYTE();
		int iTier3 = READ_BYTE();

		g_pZEPanel_guess->HideCrasherTier3_guess();
		g_pZEPanel_guess->HideRusherTier3_guess();
		g_pZEPanel_guess->HideBreederTier3_guess();

		switch ( iTier2 )
		{
		case 0:
			g_pZEPanel_guess->HideCrasherTier3_guess();
			g_pZEPanel_guess->HideBreederTier3_guess();
			g_pZEPanel_guess->HideRusherTier3_guess();
			g_pZEPanel_guess->m_pCrasher_guess[1]->Dim_guess();
			g_pZEPanel_guess->m_pCrasher_guess[2]->Dim_guess();
			g_pZEPanel_guess->m_pCrasher_guess[3]->Dim_guess();
			g_pZEPanel_guess->m_pRusher_guess[1]->Dim_guess();
			g_pZEPanel_guess->m_pRusher_guess[2]->Dim_guess();
			g_pZEPanel_guess->m_pRusher_guess[3]->Dim_guess();
			g_pZEPanel_guess->m_pBreeder_guess[1]->Dim_guess();
			g_pZEPanel_guess->m_pBreeder_guess[2]->Dim_guess();
			g_pZEPanel_guess->m_pBreeder_guess[3]->Dim_guess();
			break;
		case 1:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->ShowTier3_guess( 0 );
				g_pZEPanel_guess->m_pCrasher_guess[1]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pRusher_guess[1]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->ShowTier3_guess( 6 );
				g_pZEPanel_guess->ShowTier3_guess( 7 );
				g_pZEPanel_guess->m_pBreeder_guess[1]->Highlight_guess();
				break;
			}
			break;
		case 2:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->ShowTier3_guess( 1 );
				g_pZEPanel_guess->m_pCrasher_guess[2]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->ShowTier3_guess( 4 );
				g_pZEPanel_guess->m_pRusher_guess[2]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pBreeder_guess[2]->Highlight_guess();
				break;
			}
			break;
		case 3:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pCrasher_guess[3]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->ShowTier3_guess( 5 );
				g_pZEPanel_guess->m_pRusher_guess[3]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pBreeder_guess[3]->Highlight_guess();
				break;
			}
			break;
		case 4:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->ShowTier3_guess( 0 );
				g_pZEPanel_guess->ShowTier3_guess( 1 );
				g_pZEPanel_guess->m_pCrasher_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pCrasher_guess[2]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->ShowTier3_guess( 4 );
				g_pZEPanel_guess->m_pRusher_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pRusher_guess[2]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->ShowTier3_guess( 6 );
				g_pZEPanel_guess->ShowTier3_guess( 7 );
				g_pZEPanel_guess->m_pBreeder_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pBreeder_guess[2]->Highlight_guess();
				break;
			}
			break;
		case 5:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->ShowTier3_guess( 0 );
				g_pZEPanel_guess->m_pCrasher_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pCrasher_guess[3]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->ShowTier3_guess( 5 );
				g_pZEPanel_guess->m_pRusher_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pRusher_guess[3]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->ShowTier3_guess( 6 );
				g_pZEPanel_guess->ShowTier3_guess( 7 );
				g_pZEPanel_guess->m_pBreeder_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pBreeder_guess[3]->Highlight_guess();
				break;
			}
			break;
		case 6:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->ShowTier3_guess( 1 );
				g_pZEPanel_guess->m_pCrasher_guess[2]->Highlight_guess();
				g_pZEPanel_guess->m_pCrasher_guess[3]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->ShowTier3_guess( 4 );
				g_pZEPanel_guess->ShowTier3_guess( 5 );
				g_pZEPanel_guess->m_pRusher_guess[2]->Highlight_guess();
				g_pZEPanel_guess->m_pRusher_guess[3]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pBreeder_guess[2]->Highlight_guess();
				g_pZEPanel_guess->m_pBreeder_guess[3]->Highlight_guess();
				break;
			}
			break;
		case 7:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->ShowTier3_guess( 0 );
				g_pZEPanel_guess->ShowTier3_guess( 1 );
				g_pZEPanel_guess->m_pCrasher_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pCrasher_guess[2]->Highlight_guess();
				g_pZEPanel_guess->m_pCrasher_guess[3]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->ShowTier3_guess( 4 );
				g_pZEPanel_guess->ShowTier3_guess( 5 );
				g_pZEPanel_guess->m_pRusher_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pRusher_guess[2]->Highlight_guess();
				g_pZEPanel_guess->m_pRusher_guess[3]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->ShowTier3_guess( 6 );
				g_pZEPanel_guess->ShowTier3_guess( 7 );
				g_pZEPanel_guess->m_pBreeder_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pBreeder_guess[2]->Highlight_guess();
				g_pZEPanel_guess->m_pBreeder_guess[3]->Highlight_guess();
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
			g_pZEPanel_guess->m_pTier3_guess[0]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[1]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[2]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[3]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[4]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[5]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[6]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[7]->Dim_guess();
			g_pZEPanel_guess->m_pTier3_guess[8]->Dim_guess();
			break;
		case 1:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pTier3_guess[0]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pTier3_guess[3]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[6]->Highlight_guess();
				break;
			}
			break;
		case 2:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pTier3_guess[1]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pTier3_guess[4]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[7]->Highlight_guess();
				break;
			}
			break;
		case 3:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pTier3_guess[2]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pTier3_guess[5]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[8]->Highlight_guess();
				break;
			}
			break;
		case 4:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pTier3_guess[0]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[1]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pTier3_guess[3]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[4]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[6]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[7]->Highlight_guess();
				break;
			}
			break;
		case 5:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pTier3_guess[0]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[2]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pTier3_guess[3]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[5]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[6]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[8]->Highlight_guess();
				break;
			}
			break;
		case 6:
			switch ( g_iZEClass_guess )
			{
			case 1:
				g_pZEPanel_guess->m_pTier3_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[2]->Highlight_guess();
				break;
			case 2:
				g_pZEPanel_guess->m_pTier3_guess[4]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[5]->Highlight_guess();
				break;
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[7]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[8]->Highlight_guess();
				break;
			}
			break;
		case 7:
			switch ( g_iZEClass_guess )
			{
			case 1:
			case 2:
			case 3:
				g_pZEPanel_guess->m_pTier3_guess[0]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[1]->Highlight_guess();
				g_pZEPanel_guess->m_pTier3_guess[2]->Highlight_guess();
				break;
			}
			break;
		default:
			gEngfuncs.Con_Printf( "Z_Ed ERROR: wrong upgrade number t3!\n" );
			break;
		}

		switch ( g_iZEClass_guess )
		{
		case 1:
			g_pZEPanel_guess->ShowCrasherMenu_guess();
			break;
		case 2:
			g_pZEPanel_guess->ShowRusherMenu_guess();
			break;
		case 3:
			g_pZEPanel_guess->ShowBreederMenu_guess();
			break;
		default:
			g_pZEPanel_guess->ShowClassChoice_guess();
			break;
		}

		g_pZEPanel_guess->setVisible( true );
		gEngfuncs.Con_Printf( "opening menu..." );
	}

	return g_iZEKey_guess;
}

int __MsgFunc_T1Chckd( const char *pszName, int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	g_iZEClass_guess = READ_BYTE();

	g_pZEPanel_guess->setVisible( false );

	switch ( g_iZEClass_guess )
	{
	case 1:
		g_pZEPanel_guess->ShowCrasherMenu_guess();
		break;
	case 2:
		g_pZEPanel_guess->ShowRusherMenu_guess();
		break;
	case 3:
		g_pZEPanel_guess->ShowBreederMenu_guess();
		break;
	default:
		gEngfuncs.Con_Printf( "Z_Ed ERROR: class is not 1, 2 or 3!\n" );
		break;
	}

	g_pZEPanel_guess->setVisible( true );
	// three free inline sites (no code): retail's inliner shares inline only the first
	// button group of each menu
	Vector vUnused; vUnused[0]; vUnused[1];
	return g_iZEClass_guess;
}

int __MsgFunc_T2NewBut( const char *pszName, int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	g_iZEUpgrade_guess = READ_BYTE();

	g_pZEPanel_guess->setVisible( false );

	switch ( g_iZEUpgrade_guess )
	{
	case 14:
		g_pZEPanel_guess->ShowTier3_guess( 0 );
		break;
	case 12:
		g_pZEPanel_guess->ShowTier3_guess( 1 );
		break;
	case 16:
		g_pZEPanel_guess->ShowTier3_guess( 4 );
		break;
	case 17:
		g_pZEPanel_guess->ShowTier3_guess( 5 );
		break;
	case 10:
		g_pZEPanel_guess->ShowTier3_guess( 6 );
		break;
	case 18:
		g_pZEPanel_guess->ShowTier3_guess( 7 );
		break;
	default:
		gEngfuncs.Con_Printf( "Z_Ed ERROR: wrong upgrade number newbut!\n" );
		break;
	}

	g_pZEPanel_guess->setVisible( true );
	return g_iZEUpgrade_guess;
}

int __MsgFunc_T2Chckd( const char *pszName, int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	g_iZEUpgrade_guess = READ_BYTE();

	g_pZEPanel_guess->setVisible( false );
	g_pZEPanel_guess->setVisible( true );

	switch ( g_iZEUpgrade_guess )
	{
	case 10:
		g_pZEPanel_guess->m_pCrasher_guess[1]->Highlight_guess();
		break;
	case 11:
		g_pZEPanel_guess->m_pCrasher_guess[2]->Highlight_guess();
		break;
	case 12:
		g_pZEPanel_guess->m_pCrasher_guess[3]->Highlight_guess();
		break;
	case 20:
		g_pZEPanel_guess->m_pRusher_guess[1]->Highlight_guess();
		break;
	case 21:
		g_pZEPanel_guess->m_pRusher_guess[2]->Highlight_guess();
		break;
	case 22:
		g_pZEPanel_guess->m_pRusher_guess[3]->Highlight_guess();
		break;
	case 30:
		g_pZEPanel_guess->m_pBreeder_guess[1]->Highlight_guess();
		break;
	case 31:
		g_pZEPanel_guess->m_pBreeder_guess[2]->Highlight_guess();
		break;
	case 32:
		g_pZEPanel_guess->m_pBreeder_guess[3]->Highlight_guess();
		break;
	case 40:
		g_pZEPanel_guess->m_pTier3_guess[0]->Highlight_guess();
		break;
	case 41:
		g_pZEPanel_guess->m_pTier3_guess[1]->Highlight_guess();
		break;
	case 42:
		g_pZEPanel_guess->m_pTier3_guess[2]->Highlight_guess();
		break;
	case 50:
		g_pZEPanel_guess->m_pTier3_guess[3]->Highlight_guess();
		break;
	case 51:
		g_pZEPanel_guess->m_pTier3_guess[4]->Highlight_guess();
		break;
	case 52:
		g_pZEPanel_guess->m_pTier3_guess[5]->Highlight_guess();
		break;
	case 60:
		g_pZEPanel_guess->m_pTier3_guess[6]->Highlight_guess();
		break;
	case 61:
		g_pZEPanel_guess->m_pTier3_guess[7]->Highlight_guess();
		break;
	case 62:
		g_pZEPanel_guess->m_pTier3_guess[8]->Highlight_guess();
		break;
	default:
		gEngfuncs.Con_Printf( "MsgT2Chckd error\n" );
		break;
	}

	return 1;
}

// Hooks the buy menu's messages
void ZEMenu_HookMessages_guess( void )
{
	gEngfuncs.pfnHookUserMsg( "BuyKey", __MsgFunc_BuyKey );
	gEngfuncs.pfnHookUserMsg( "T1Chckd", __MsgFunc_T1Chckd );
	gEngfuncs.pfnHookUserMsg( "T2NewBut", __MsgFunc_T2NewBut );
	gEngfuncs.pfnHookUserMsg( "T2Chckd", __MsgFunc_T2Chckd );
}

// The close button
void CZEPanel_guess::actionPerformed( Panel *panel )
{
	setVisible( false );
	gViewPort->UpdateCursorState();
}
