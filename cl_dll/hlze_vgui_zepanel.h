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
extern Label *g_pZELabel;

// Zombie Edition: the mod's buy panel, owned by the viewport
class CZEPanel : public Panel, public ActionSignal
{
public:
	CZEPanel();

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
		gEngfuncs.Con_Printf( "Crasher menu\n" );
		HideClassButtons();
		ShowCrasherButtons();
		HideRusherButtons();
		HideBreederButtons();
	}

	void ShowRusherMenu()
	{
		gEngfuncs.Con_Printf( "Rusher menu\n" );
		m_pClass[0]->setVisible( false );
		m_pClass[1]->setVisible( false );
		m_pClass[2]->setVisible( false );
		HideCrasherButtons();
		ShowRusherButtons();
		HideBreederButtons();
	}

	void ShowBreederMenu()
	{
		gEngfuncs.Con_Printf( "Breeder menu\n" );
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
		g_pZELabel->getPos( x, y );

		drawSetColor( 255, 255, 255, 200 );
		drawFilledRect( 0, y, getWide(), g_pZELabel->getTall() + y );
	}

	virtual void internalCursorEntered()
	{
		g_pZELabel->setText( "" );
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
