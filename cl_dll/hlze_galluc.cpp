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
void Tri_DrawQuad_guess( int x1, int y1, int x2, int y2 )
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
void Tri_DrawOrthoSprite_guess( HSPRITE hSprite, int iRenderMode, float r, float g, float b, float a )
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
			Tri_DrawQuad_guess( 0, 0, ScreenWidth, ScreenHeight );
		break;

	case 2:
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad_guess( 0, 0, ScreenWidth / 2, ScreenHeight );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 1 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad_guess( ScreenWidth / 2, 0, ScreenWidth, ScreenHeight );
		break;

	case 4:
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 0 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad_guess( 0, 0, ScreenWidth / 2, ScreenHeight / 2 );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 1 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad_guess( ScreenWidth / 2, 0, ScreenWidth, ScreenHeight / 2 );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 2 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad_guess( 0, ScreenHeight / 2, ScreenWidth / 2, ScreenHeight );
			gEngfuncs.pTriAPI->SpriteTexture( pModel, 3 );
			gEngfuncs.pTriAPI->CullFace( TRI_NONE );
			gEngfuncs.pTriAPI->Color4f( r, g, b, a );
			Tri_DrawQuad_guess( ScreenWidth / 2, ScreenHeight / 2, ScreenWidth, ScreenHeight );
		break;

	default:
		gEngfuncs.Con_Printf( "ERROR: illegal number of frames in ortho sprite (%i)\n", iFrames );
		break;
	}
}

// Zombie Edition: the hallucination overlay, fading with the time since it
// started.
void HUD_DrawGalluc_guess( int iUnused, float flStart, float flAmount, int iMode, int iFrame )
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

	Tri_DrawOrthoSprite_guess( hSprite, kRenderTransAdd, flColor, flColor, flColor, 1.0 );
}
