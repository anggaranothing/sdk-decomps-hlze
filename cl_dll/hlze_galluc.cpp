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
// Zombie Edition: the hallucination screen effect, split out of tri.cpp
//

#include "hud.h"
#include "cl_util.h"

// Triangle rendering apis are in gEngfuncs.pTriAPI

#include "const.h"
#include "entity_state.h"
#include "cl_entity.h"
#include "triangleapi.h"
#include <stdio.h>


// Zombie Edition: one textured quad in screen coordinates.
// TODO: unconfirmed name
void Tri_DrawQuad( int x1, int y1, int x2, int y2 )
{
	gEngfuncs.pTriAPI->Begin( TRI_QUADS );

	gEngfuncs.pTriAPI->TexCoord2f( 0.01f, 0.01f );
	gEngfuncs.pTriAPI->Vertex3f( x1, y1, 0 );

	gEngfuncs.pTriAPI->TexCoord2f( 0.01f, 0.99f );
	gEngfuncs.pTriAPI->Vertex3f( x1, y2, 0 );

	gEngfuncs.pTriAPI->TexCoord2f( 0.99f, 0.99f );
	gEngfuncs.pTriAPI->Vertex3f( x2, y2, 0 );

	gEngfuncs.pTriAPI->TexCoord2f( 0.99f, 0.01f );
	gEngfuncs.pTriAPI->Vertex3f( x2, y1, 0 );

	gEngfuncs.pTriAPI->End();
}

// Zombie Edition: stretches a sprite of 1, 2 or 4 frames over the screen.
void Tri_DrawOrthoSprite( HSPRITE hSprite, int iRenderMode, float r, float g, float b, float a )
{
	if ( !hSprite )
		return;

	struct model_s *pModel = (struct model_s *)gEngfuncs.GetSpritePointer( hSprite );

	gEngfuncs.pTriAPI->RenderMode( iRenderMode );

	int iFrames = SPR_Frames( hSprite );

	switch ( iFrames )
	{
	case 1:
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( 0, 0, ScreenWidth, ScreenHeight );
		break;

	case 2:
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( 0, 0, ScreenWidth / 2, ScreenHeight );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 1 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( ScreenWidth / 2, 0, ScreenWidth, ScreenHeight );
		break;

	case 4:
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( 0, 0, ScreenWidth / 2, ScreenHeight / 2 );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 1 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( ScreenWidth / 2, 0, ScreenWidth, ScreenHeight / 2 );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 2 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( 0, ScreenHeight / 2, ScreenWidth / 2, ScreenHeight );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 3 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad( ScreenWidth / 2, ScreenHeight / 2, ScreenWidth, ScreenHeight );
		break;

	default:
		gEngfuncs.Con_Printf( "ERROR: illegal number of frames in ortho sprite (%i)\n", iFrames );
		break;
	}
}

// Zombie Edition: the hallucination overlay, fading with the time since it
// started.
void HUD_DrawGalluc( int iUnused, float flStart, float flAmount, int iMode, int iFrame )
{
	char szPart[8];
	char szName[64];

	switch ( iMode )
	{
	case 0:
		sprintf( szPart, "%s", "body" );
		break;
	case 1:
		sprintf( szPart, "%s", "brain" );
		break;
	case 2:
		sprintf( szPart, "%s", "spine" );
		break;
	}

	sprintf( szName, "sprites/galluc_%s0%i.spr", szPart, iFrame );

	HSPRITE hSprite = SPR_Load( szName );

	if ( !hSprite )
	{
		gEngfuncs.Con_Printf( "ERROR: Can't load %s\n", szName );
		return;
	}

	float flFade = (flAmount - flAmount / (gEngfuncs.GetClientTime() - flStart)) / flAmount;

	if ( flFade > 1.0f )
		flFade = 1.0f;
	else if ( flFade < 0.0f )
		flFade = 0.0f;

	float flColor = (1.0f - flFade) * 255.0f;

	Tri_DrawOrthoSprite( hSprite, kRenderTransAdd, flColor, flColor, flColor, 1.0 );
}

// the dark the stealthy zombie hides in
void HUD_DrawStealth( void )
{
	HSPRITE hSprite = SPR_Load( "sprites/aura_stealth.spr" );

	if ( !hSprite )
	{
		gEngfuncs.Con_Printf( "ERROR: Can't load Stealth sprite\n" );
		return;
	}

	Tri_DrawOrthoSprite( hSprite, kRenderTransAdd, 0.1f, 0.1f, 0.12f, 1.0 );
	gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
}

// TODO: unconfirmed names from here on
void Tri_DrawCrosshair( HSPRITE hSprite, int iRenderMode, float r, float g, float b, float a )
{
	if ( !hSprite )
		return;

	struct model_s *pModel = (struct model_s *)gEngfuncs.GetSpritePointer( hSprite );

	gEngfuncs.pTriAPI->RenderMode( iRenderMode );

	int iFrames = SPR_Frames( hSprite );

	gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );
	gEngfuncs.pTriAPI->CullFace( TRI_NONE );
	gEngfuncs.pTriAPI->Color4f( r, g, b, a );
	Tri_DrawQuad( ScreenWidth / 2 - 24, ScreenHeight / 2 - 24, ScreenWidth / 2 + 24, ScreenHeight / 2 + 24 );
}

// the second frame, as strong as the acid throw's charge
void Tri_DrawCrosshairFill( HSPRITE hSprite, int iRenderMode, float r, float g, float b, float a )
{
	if ( !hSprite )
		return;

	struct model_s *pModel = (struct model_s *)gEngfuncs.GetSpritePointer( hSprite );

	gEngfuncs.pTriAPI->RenderMode( iRenderMode );

	int iFrames = SPR_Frames( hSprite );

	switch ( iFrames )
	{
	case 2:
		gEngfuncs.pTriAPI->SpriteTexture( pModel, 1 );
		gEngfuncs.pTriAPI->CullFace( TRI_NONE );
		gEngfuncs.pTriAPI->Color4f( r, g, b, a );
		Tri_DrawQuad( ScreenWidth / 2 - 24, ScreenHeight / 2 - 24, ScreenWidth / 2 + 24, ScreenHeight / 2 + 24 );
		break;

	default:
		gEngfuncs.Con_Printf( "ERROR: illegal number of frames in ortho sprite (%i)\n", iFrames );
		break;
	}
}

void HUD_DrawCrosshr( char *pszName )
{
	char szName[128];

	if ( pszName[0] )
	{
		sprintf( szName, "sprites/%s.spr", pszName );

		HSPRITE hSprite = SPR_Load( szName );

		if ( !hSprite )
		{
			gEngfuncs.Con_Printf( "ERROR: Can't load %s\n", szName );
			return;
		}

		Tri_DrawCrosshair( hSprite, kRenderTransAdd, 0.5, 0, 0, 1.0 );
		gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
	}
}

void HUD_DrawCharge( float flCharge )
{
	HSPRITE hSprite = SPR_Load( "sprites/weapon_claws_alt.spr" );

	if ( !hSprite )
	{
		gEngfuncs.Con_Printf( "ERROR: Can't load sprites/weapon_claws_alt.spr" );
		return;
	}

	Tri_DrawCrosshair( hSprite, kRenderTransAdd, 0.5, 0, 0, 1.0 );
	Tri_DrawCrosshairFill( hSprite, kRenderTransAdd, flCharge * 0.5f, 0, 0, 1.0 );
	gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (128 bytes, 20 relocations, 13 absolute).
void HLZE_DeadStandIn01( void )
{
	HLZE_DeadStandIn01();
	HLZE_DeadStandIn01();
	HLZE_DeadStandIn01();
	HLZE_DeadStandIn01();
	HLZE_DeadStandIn01();
	HLZE_DeadStandIn01();
	HLZE_DeadStandIn01();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
	gEngfuncs.Cmd_Argc();
}
#endif

void HUD_DrawSupervision( float flAlpha )
{
	HSPRITE hSprite = SPR_Load( "sprites/aura_fl.spr" );

	if ( !hSprite )
	{
		gEngfuncs.Con_Printf( "ERROR: Can't load svision sprite\n" );
		return;
	}

	Tri_DrawOrthoSprite( hSprite, kRenderTransAdd, flAlpha, 0, 0, 1.0 );
	gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
}

// a 32 pixel gauge left or right of the screen's bottom middle
void Tri_DrawAbil( HSPRITE hSprite, int iRenderMode, int iFrame, int iPos, float r, float g, float b, float a )
{
	if ( !hSprite )
		return;

	struct model_s *pModel = (struct model_s *)gEngfuncs.GetSpritePointer( hSprite );

	gEngfuncs.pTriAPI->RenderMode( iRenderMode );

	int iFrames = SPR_Frames( hSprite );
	int y = ScreenHeight - 87;
	int x = ScreenWidth / 2;

	switch ( iPos )
	{
	case 0:
		x -= 35;
		break;
	case 1:
		x += 35;
		break;
	default:
		gEngfuncs.Con_Printf( "ERROR: illegal abil pos in ortho sprite (%i)\n", iPos );
		break;
	}

	switch ( iFrames )
	{
	case 2:
		if ( iFrame )
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 1 );
		else
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );

		gEngfuncs.pTriAPI->CullFace( TRI_NONE );
		gEngfuncs.pTriAPI->Color4f( r, g, b, a );
		Tri_DrawQuad( x, y, x + 32, y + 32 );
		break;

	default:
		gEngfuncs.Con_Printf( "ERROR: illegal number of frames in ortho sprite (%i)\n", iFrames );
		break;
	}
}

// 1 regeneration, 2 baby crabs, 3 ressurection
void HUD_DrawAbil( int iAbil, float flFill )
{
	HSPRITE hSprite;
	int iPos;

	switch ( iAbil )
	{
	case 1:
		hSprite = SPR_Load( "sprites/abil_reg.spr" );
		iPos = 0;
		break;
	case 2:
		hSprite = SPR_Load( "sprites/abil_bcr.spr" );
		iPos = 0;
		break;
	case 3:
		hSprite = SPR_Load( "sprites/abil_res.spr" );
		iPos = 1;
		break;
	default:
		gEngfuncs.Con_Printf( "ERROR: Wrong ability(%i) in OrthoAbil\n", iAbil );
		return;
	}

	if ( !hSprite )
	{
		gEngfuncs.Con_Printf( "ERROR: Can't load ability(%i) sprite\n", iAbil );
		return;
	}

	Tri_DrawAbil( hSprite, kRenderTransAdd, 0, iPos, 1.0, 0, 0, 1.0 );
	float flRed = flFill;
	Tri_DrawAbil( hSprite, kRenderTransAdd, 1, iPos, flRed, 0, 0, 1.0 );
	gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
}
