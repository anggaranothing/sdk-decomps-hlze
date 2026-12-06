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
// hlze_vgui_zepanel.h
//
// Zombie Edition: the mod's buy panel.
// TODO: no retail names survive for the panel's classes, members and helpers;
// they are named from behaviour. Retail strings confirm the zombie classes
// (Crasher, Rusher, Breeder), their menus, the tiers and the upgrade numbers.
//

#ifndef HLZE_VGUI_ZEPANEL_H
#define HLZE_VGUI_ZEPANEL_H

// Zombie Edition: the upgrade buttons of the mod's buy panel
class CZEButton : public Button
{
public:
	CZEButton( const char *text, int x, int y ) : Button( text, x, y ) {}

	virtual void paintBackground()
	{
		int r, g, b, a;
		getBgColor( r, g, b, a );

		drawSetColor( r, g, b, 0 );
		drawFilledRect( 0, 0, getWide(), getTall() );

		if ( isSelected() )
		{
			drawSetColor( 255, 255, 255, 70 );
			drawOutlinedRect( 0, 0, getWide() - 1, getTall() - 1 );
			drawSetColor( 0, 0, 0, 70 );
			drawOutlinedRect( 1, 1, getWide(), getTall() );
		}
		else
		{
			drawSetColor( 0, 0, 0, 70 );
			drawOutlinedRect( 0, 0, getWide() - 1, getTall() - 1 );
			drawSetColor( 255, 255, 255, 70 );
			drawOutlinedRect( 1, 1, getWide(), getTall() );
		}

		drawSetColor( r / 2, g / 2, b / 2, 0 );
		drawOutlinedRect( 0, 0, getWide(), getTall() );
	}

	virtual void internalCursorExited()
	{
		setSelected( false );
	}

	void Highlight()
	{
		int r, g, b, a;
		getBgColor( r, g, b, a );

		if ( r <= 130 && g <= 130 && b <= 130 )
		{
			if ( r > g )
			{
				r = r + 130; g = g + 60; b = b + 60;
			}
			else if ( g > b )
			{
				r += 60; g += 130; b += 60;
			}
			else
			{
				r += 60; g += 60; b += 130;
			}
			setBgColor( r, g, b, a );
			setFgColor( 0, 0, 0, 0 );
		}
	}

	void Dim()
	{
		int r, g, b, a;
		getBgColor( r, g, b, a );

		if ( r > 130 || g > 130 || b > 130 )
		{
			if ( r > g )
			{
				r = r - 130; g = g - 60; b = b - 60;
			}
			else if ( g > b )
			{
				r = r - 60; g = g - 130; b = b - 60;
			}
			else
			{
				r = r - 60; g = g - 60; b = b - 130;
			}
			setBgColor( r, g, b, a );
			setFgColor( 255, 255, 255, 0 );
		}
	}
};

// Zombie Edition: shows an upgrade's description while the cursor is over it
class CZEHandler_Info : public InputSignal
{
private:
	const char	*m_pszText;
	Label		*m_pLabel;
public:
	CZEHandler_Info( const char *pszText, Label *pLabel )
	{
		m_pszText = pszText;
		m_pLabel = pLabel;
	}

	virtual void cursorEntered( Panel *panel )
	{
		CSchemeManager *pSchemes = gViewPort->GetSchemeManager();
		SchemeHandle_t hScheme = pSchemes->getSchemeHandle( "Scoreboard Text" );

		Font *pFont = pSchemes->getFont( hScheme );

		m_pLabel->setFont( pFont );
		m_pLabel->setContentAlignment( vgui::Label::a_center );
		m_pLabel->setText( m_pszText );
	}

	virtual void cursorMoved( int x, int y, Panel *panel ) {}
	virtual void cursorExited( Panel *panel ) {}
	virtual void mousePressed( MouseCode code, Panel *panel ) {}
	virtual void mouseDoublePressed( MouseCode code, Panel *panel ) {}
	virtual void mouseReleased( MouseCode code, Panel *panel ) {}
	virtual void mouseWheeled( int delta, Panel *panel ) {}
	virtual void keyPressed( KeyCode code, Panel *panel ) {}
	virtual void keyTyped( KeyCode code, Panel *panel ) {}
	virtual void keyReleased( KeyCode code, Panel *panel ) {}
	virtual void keyFocusTicked( Panel *panel ) {}
};

// Zombie Edition: tells the server which upgrade was picked
class CZEHandler_Buy : public ActionSignal
{
private:
	int		m_iType;
	Button	*m_pButton;
public:
	CZEHandler_Buy( int iType, Button *pButton )
	{
		m_iType = iType;
		m_pButton = pButton;
	}

	virtual void actionPerformed( Panel *panel )
	{
		char szCommand[64];

		sprintf( szCommand, "zomtypechoose%d\n", m_iType );
		gEngfuncs.pfnClientCmd( szCommand );
	}
};

// Zombie Edition: the description line of the mod's buy panel
extern Label *g_pZeMenuLabel;

// Zombie Edition: the mod's buy panel, owned by the viewport
class CZEPanel : public Panel, public ActionSignal
{
public:
	CZEPanel() : Panel( XRES(100), YRES(100), XRES(300), YRES(150) )
	{
		g_pZeMenuLabel = new Label( "", 0, 0 );
		g_pZeMenuLabel->setParent( this );
		g_pZeMenuLabel->setPaintBackgroundEnabled( false );
		g_pZeMenuLabel->setFgColor( 255, 255, 255, 0 );
		g_pZeMenuLabel->setPos( XRES(10), getTall() - YRES(10) - g_pZeMenuLabel->getTall() );

		int iY = YRES(10);

		CZEButton *pCrasher = new CZEButton( "Crasher", XRES(10), iY );
		pCrasher->setParent( this );
		pCrasher->addInputSignal( new CZEHandler_Info( "Strong, solid and... slow (20 gp)", g_pZeMenuLabel ) );
		pCrasher->setBgColor( 60, 20, 20, 100 );
		pCrasher->setFgColor( 255, 255, 255, 0 );
		iY += pCrasher->getTall() + YRES(5);
		pCrasher->addActionSignal( new CZEHandler_Buy( 0, pCrasher ) );

		CZEButton *pRusher = new CZEButton( "Rusher", XRES(10), iY );
		pRusher->setParent( this );
		pRusher->addInputSignal( new CZEHandler_Info( "Fastest and deadliest (20 gp)", g_pZeMenuLabel ) );
		pRusher->setBgColor( 20, 20, 60, 100 );
		pRusher->setFgColor( 255, 255, 255, 0 );
		iY += pRusher->getTall() + YRES(5);
		pRusher->addActionSignal( new CZEHandler_Buy( 1, pRusher ) );

		CZEButton *pBreeder = new CZEButton( "Breeder", XRES(10), iY );
		pBreeder->setParent( this );
		pBreeder->addInputSignal( new CZEHandler_Info( "Incubator for parasites (20 gp)", g_pZeMenuLabel ) );
		pBreeder->setBgColor( 20, 60, 20, 100 );
		pBreeder->setFgColor( 255, 255, 255, 0 );
		pBreeder->addActionSignal( new CZEHandler_Buy( 2, pBreeder ) );
		iY += pBreeder->getTall() + YRES(15);

		m_pClass[0] = pCrasher;
		m_pClass[1] = pRusher;
		m_pClass[2] = pBreeder;

		CZEButton *pClose = new CZEButton( "Close", XRES(10), iY );
		pClose->setParent( this );
		pClose->addInputSignal( new CZEHandler_Info( "Close this menu", g_pZeMenuLabel ) );
		pClose->setBgColor( 100, 100, 40, 0 );
		pClose->setFgColor( 255, 255, 255, 0 );
		iY += pClose->getTall() + YRES(5);
		pClose->addActionSignal( this );

		iY = YRES(10);
		int iX = pCrasher->getWide() + XRES(10) * 2;

		CZEButton *pHealth = new CZEButton( "Health Upgrade", iX, iY );
		pHealth->setParent( this );
		pHealth->addInputSignal( new CZEHandler_Info( "+5 headcrab healthpoint (30 gp)", g_pZeMenuLabel ) );
		pHealth->setBgColor( 100, 40, 40, 100 );
		pHealth->setFgColor( 255, 255, 255, 0 );
		iY += pHealth->getTall() + YRES(5);
		pHealth->addActionSignal( new CZEHandler_Buy( 10, pHealth ) );
		pHealth->setVisible( false );

		CZEButton *pCrasherName = new CZEButton( "Crasher", XRES(10), iY );
		pCrasherName->setParent( this );
		pCrasherName->addInputSignal( new CZEHandler_Info( "That is your class", g_pZeMenuLabel ) );
		pCrasherName->setBgColor( 200, 80, 80, 100 );
		pCrasherName->setFgColor( 40, 10, 10, 0 );
		pCrasherName->setVisible( false );

		CZEButton *pArmor = new CZEButton( "Armor Upgrade ", iX, iY );
		pArmor->setParent( this );
		pArmor->addInputSignal( new CZEHandler_Info( "+0.5 host healthpoints from eating (30 gp)", g_pZeMenuLabel ) );
		pArmor->setBgColor( 80, 30, 30, 100 );
		pArmor->setFgColor( 255, 255, 255, 0 );
		iY += pArmor->getTall() + YRES(5);
		pArmor->addActionSignal( new CZEHandler_Buy( 11, pArmor ) );
		pArmor->setVisible( false );

		CZEButton *pAcid = new CZEButton( "  Acid Throw  ", iX, iY );
		pAcid->setParent( this );
		pAcid->addInputSignal( new CZEHandler_Info( "Ability to throw acid (30 gp)", g_pZeMenuLabel ) );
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
		pLongJump->addInputSignal( new CZEHandler_Info( "Ability to jump faster and longer (30 gp)", g_pZeMenuLabel ) );
		pLongJump->setBgColor( 40, 40, 100, 100 );
		pLongJump->setFgColor( 255, 255, 255, 0 );
		iY += pLongJump->getTall() + YRES(5);
		pLongJump->addActionSignal( new CZEHandler_Buy( 20, pLongJump ) );
		pLongJump->setVisible( false );

		CZEButton *pRusherName = new CZEButton( "Rusher", XRES(10), iY );
		pRusherName->setParent( this );
		pRusherName->addInputSignal( new CZEHandler_Info( "That is your class", g_pZeMenuLabel ) );
		pRusherName->setBgColor( 80, 80, 200, 100 );
		pRusherName->setFgColor( 10, 10, 40, 0 );
		pRusherName->setVisible( false );

		CZEButton *pSilent = new CZEButton( "Silent Walk ", iX, iY );
		pSilent->setParent( this );
		pSilent->addInputSignal( new CZEHandler_Info( "Now your steps won't be heard (30 gp)", g_pZeMenuLabel ) );
		pSilent->setBgColor( 30, 30, 80, 100 );
		pSilent->setFgColor( 255, 255, 255, 0 );
		iY += pSilent->getTall() + YRES(5);
		pSilent->addActionSignal( new CZEHandler_Buy( 21, pSilent ) );
		pSilent->setVisible( false );

		CZEButton *pIgnore = new CZEButton( "Ignore Armor", iX, iY );
		pIgnore->setParent( this );
		pIgnore->addInputSignal( new CZEHandler_Info( "Ability to pierce any armor (30 gp)", g_pZeMenuLabel ) );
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
		pAmmo->addInputSignal( new CZEHandler_Info( "You can carry more ammo (30 gp)", g_pZeMenuLabel ) );
		pAmmo->setBgColor( 40, 100, 40, 100 );
		pAmmo->setFgColor( 255, 255, 255, 0 );
		iY += pAmmo->getTall() + YRES(5);
		pAmmo->addActionSignal( new CZEHandler_Buy( 30, pAmmo ) );
		pAmmo->setVisible( false );

		CZEButton *pBreederName = new CZEButton( "Breeder", XRES(10), iY );
		pBreederName->setParent( this );
		pBreederName->addInputSignal( new CZEHandler_Info( "That is your class", g_pZeMenuLabel ) );
		pBreederName->setBgColor( 80, 200, 80, 100 );
		pBreederName->setFgColor( 10, 40, 10, 0 );
		pBreederName->setVisible( false );

		CZEButton *pBarnacle = new CZEButton( " Barnacles  ", iX, iY );
		pBarnacle->setParent( this );
		pBarnacle->addInputSignal( new CZEHandler_Info( "Ability to use barnacles as weapon (30 gp)", g_pZeMenuLabel ) );
		pBarnacle->setBgColor( 30, 80, 30, 100 );
		pBarnacle->setFgColor( 255, 255, 255, 0 );
		iY += pBarnacle->getTall() + YRES(5);
		pBarnacle->addActionSignal( new CZEHandler_Buy( 31, pBarnacle ) );
		pBarnacle->setVisible( false );

		CZEButton *pOrders = new CZEButton( "Zombie Orders", iX, iY );
		pOrders->setParent( this );
		pOrders->addInputSignal( new CZEHandler_Info( "Ability to command other zombies (30 gp)", g_pZeMenuLabel ) );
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
		pRegen->addInputSignal( new CZEHandler_Info( "Slowly regenerates headcrab hp (80 gp)", g_pZeMenuLabel ) );
		pRegen->setBgColor( 120, 50, 50, 100 );
		pRegen->setFgColor( 255, 255, 255, 0 );
		iY += pRegen->getTall() + YRES(5);
		pRegen->addActionSignal( new CZEHandler_Buy( 40, pRegen ) );
		pRegen->setVisible( false );

		CZEButton *pBulletDmg = new CZEButton( "30% bullet dmg", iX, iY );
		pBulletDmg->setParent( this );
		pBulletDmg->addInputSignal( new CZEHandler_Info( "Bullets does only 30% damage to you (80 gp)", g_pZeMenuLabel ) );
		pBulletDmg->setBgColor( 100, 40, 40, 100 );
		pBulletDmg->setFgColor( 255, 255, 255, 0 );
		iY += pBulletDmg->getTall() + YRES(5);
		pBulletDmg->addActionSignal( new CZEHandler_Buy( 41, pBulletDmg ) );
		pBulletDmg->setVisible( false );

		CZEButton *pShield = new CZEButton( "    Shield      ", iX, iY );
		pShield->setParent( this );
		pShield->addInputSignal( new CZEHandler_Info( "Ability to protect headcrab with your claws (80 gp)", g_pZeMenuLabel ) );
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
		pFrenzy->addInputSignal( new CZEHandler_Info( "Drains host health, doubles attack speed (80 gp)", g_pZeMenuLabel ) );
		pFrenzy->setBgColor( 50, 50, 120, 100 );
		pFrenzy->setFgColor( 255, 255, 255, 0 );
		iY += pFrenzy->getTall() + YRES(5);
		pFrenzy->addActionSignal( new CZEHandler_Buy( 50, pFrenzy ) );
		pFrenzy->setVisible( false );

		CZEButton *pStealth = new CZEButton( "    Stealth    ", iX, iY );
		pStealth->setParent( this );
		pStealth->addInputSignal( new CZEHandler_Info( "Now your steps won't be heard (80 gp)", g_pZeMenuLabel ) );
		pStealth->setBgColor( 40, 40, 100, 100 );
		pStealth->setFgColor( 255, 255, 255, 0 );
		iY += pStealth->getTall() + YRES(5);
		pStealth->addActionSignal( new CZEHandler_Buy( 51, pStealth ) );
		pStealth->setVisible( false );

		CZEButton *pCritical = new CZEButton( "Critical Strike", iX, iY );
		pCritical->setParent( this );
		pCritical->addInputSignal( new CZEHandler_Info( "Instantly kills not awared enemy (80 gp)", g_pZeMenuLabel ) );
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
		pBabyCrabs->addInputSignal( new CZEHandler_Info( "Creates an babycrab eggsack on you (80 gp)", g_pZeMenuLabel ) );
		pBabyCrabs->setBgColor( 50, 120, 50, 100 );
		pBabyCrabs->setFgColor( 255, 255, 255, 0 );
		iY += pBabyCrabs->getTall() + YRES(5);
		pBabyCrabs->addActionSignal( new CZEHandler_Buy( 60, pBabyCrabs ) );
		pBabyCrabs->setVisible( false );

		CZEButton *pResurrect = new CZEButton( "Mass Ressurect", iX, iY );
		pResurrect->setParent( this );
		pResurrect->addInputSignal( new CZEHandler_Info( "Allows you to ressurect dead zombies (80 gp)", g_pZeMenuLabel ) );
		pResurrect->setBgColor( 40, 100, 40, 100 );
		pResurrect->setFgColor( 255, 255, 255, 0 );
		iY += pResurrect->getTall() + YRES(5);
		pResurrect->addActionSignal( new CZEHandler_Buy( 61, pResurrect ) );
		pResurrect->setVisible( false );

		CZEButton *pMove = new CZEButton( " Move Command ", iX, iY );
		pMove->setParent( this );
		pMove->addInputSignal( new CZEHandler_Info( "Order your species to move in position (80 gp)", g_pZeMenuLabel ) );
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

	void ShowTier3( int i )
	{
		m_pTier3[i]->setVisible( true );
	}

	// One row of third tier upgrades per class
	void HideCrasherTier3()
	{
		m_pTier3[0]->setVisible( false );
		m_pTier3[1]->setVisible( false );
		m_pTier3[2]->setVisible( false );
	}

	void HideRusherTier3()
	{
		m_pTier3[3]->setVisible( false );
		m_pTier3[4]->setVisible( false );
		m_pTier3[5]->setVisible( false );
	}

	void HideBreederTier3()
	{
		m_pTier3[6]->setVisible( false );
		m_pTier3[7]->setVisible( false );
		m_pTier3[8]->setVisible( false );
	}

	void HideTier3()
	{
		HideCrasherTier3();
		HideRusherTier3();
		HideBreederTier3();
	}

	void HideClassButtons()
	{
		m_pClass[0]->setVisible( false );
		m_pClass[1]->setVisible( false );
		m_pClass[2]->setVisible( false );
	}

	void ShowCrasherButtons()
	{
		m_pCrasher[0]->setVisible( true );
		m_pCrasher[1]->setVisible( true );
		m_pCrasher[2]->setVisible( true );
		m_pCrasher[3]->setVisible( true );
		m_pTier3[2]->setVisible( true );
	}

	void HideCrasherButtons()
	{
		m_pCrasher[0]->setVisible( false );
		m_pCrasher[1]->setVisible( false );
		m_pCrasher[2]->setVisible( false );
		m_pCrasher[3]->setVisible( false );
		m_pTier3[2]->setVisible( false );
	}

	void ShowRusherButtons()
	{
		m_pRusher[0]->setVisible( true );
		m_pRusher[1]->setVisible( true );
		m_pRusher[2]->setVisible( true );
		m_pRusher[3]->setVisible( true );
		m_pTier3[3]->setVisible( true );
	}

	void HideRusherButtons()
	{
		m_pRusher[0]->setVisible( false );
		m_pRusher[1]->setVisible( false );
		m_pRusher[2]->setVisible( false );
		m_pRusher[3]->setVisible( false );
		m_pTier3[3]->setVisible( false );
	}

	void ShowBreederButtons()
	{
		m_pBreeder[0]->setVisible( true );
		m_pBreeder[1]->setVisible( true );
		m_pBreeder[2]->setVisible( true );
		m_pBreeder[3]->setVisible( true );
		m_pTier3[8]->setVisible( true );
	}

	void HideBreederButtons()
	{
		m_pBreeder[0]->setVisible( false );
		m_pBreeder[1]->setVisible( false );
		m_pBreeder[2]->setVisible( false );
		m_pBreeder[3]->setVisible( false );
		m_pTier3[8]->setVisible( false );
	}

	void ShowCrasherMenu()
	{
		gEngfuncs.pfnConsolePrint( "Crasher menu\n" );
		HideClassButtons();
		ShowCrasherButtons();
		HideRusherButtons();
		HideBreederButtons();
	}

	void ShowRusherMenu()
	{
		gEngfuncs.pfnConsolePrint( "Rusher menu\n" );
		m_pClass[0]->setVisible( false );
		m_pClass[1]->setVisible( false );
		m_pClass[2]->setVisible( false );
		HideCrasherButtons();
		ShowRusherButtons();
		HideBreederButtons();
	}

	void ShowBreederMenu()
	{
		gEngfuncs.pfnConsolePrint( "Breeder menu\n" );
		m_pClass[0]->setVisible( false );
		m_pClass[1]->setVisible( false );
		m_pClass[2]->setVisible( false );
		HideCrasherButtons();
		HideRusherButtons();
		ShowBreederButtons();
	}

	void ShowClassChoice()
	{
		m_pClass[0]->setVisible( true );
		m_pClass[1]->setVisible( true );
		m_pClass[2]->setVisible( true );
		HideTier3();
		HideCrasherButtons();
		HideRusherButtons();
		HideBreederButtons();
	}

	// The close button
	virtual void actionPerformed( Panel *panel );

	virtual void paint()
	{
		int x, y;
		g_pZeMenuLabel->getPos( x, y );

		drawSetColor( 255, 255, 255, 200 );
		drawFilledRect( 0, y, getWide(), g_pZeMenuLabel->getTall() + y );
	}

	virtual void internalCursorEntered()
	{
		g_pZeMenuLabel->setText( "" );
	}

	// TODO: unknown purpose
	int				m_iUnknown0c0;
	CZEButton		*m_pClass[3];
	CZEButton		*m_pCrasher[4];
	CZEButton		*m_pRusher[4];
	CZEButton		*m_pBreeder[4];
	CZEButton		*m_pTier3[9];
};

#endif // HLZE_VGUI_ZEPANEL_H
