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
// Zombie Edition: weapon_hclaws, the headcrab's leap and bite, made from crowbar.cpp

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"


#define	CROWBAR_BODYHIT_VOLUME 128
#define	CROWBAR_WALLHIT_VOLUME 512

LINK_ENTITY_TO_CLASS( weapon_hclaws, CHClaws );



enum hclaws_e {
	HCLAWS_IDLE = 0,
	HCLAWS_DRAW,
	HCLAWS_HOLSTER,
	HCLAWS_ATTACK1HIT,
	HCLAWS_ATTACK1MISS,
	HCLAWS_ATTACK2MISS,
	HCLAWS_ATTACK2HIT,
	HCLAWS_ATTACK3MISS,
	HCLAWS_ATTACK3HIT
};


void CHClaws::Spawn( )
{
	Precache( );
	m_iId = WEAPON_HCLAWS;
	SET_MODEL(ENT(pev), "models/w_crowbar.mdl");
	m_iClip = -1;

	FallInit();// get ready to fall down.
}


void CHClaws::Precache( void )
{
	PRECACHE_MODEL("models/v_hclaws.mdl");
	PRECACHE_MODEL("sprites/flare3.spr");
	PRECACHE_MODEL("models/w_crowbar.mdl");
	PRECACHE_MODEL("models/p_crowbar.mdl");
	PRECACHE_SOUND("headcrab/hc_attack1.wav");
	PRECACHE_SOUND("headcrab/hc_attack2.wav");
	PRECACHE_SOUND("headcrab/hc_attack3.wav");
	PRECACHE_SOUND("headcrab/hc_headbite.wav");

	m_usCrowbar = PRECACHE_EVENT ( 1, "events/crowbar.sc" );
}

int CHClaws::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = -1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 0;
	p->iPosition = 2;
	p->iId = WEAPON_HCLAWS;
	p->iWeight = CROWBAR_WEIGHT;
	return 1;
}



BOOL CHClaws::Deploy( )
{
	return DefaultDeploy( "models/v_hclaws.mdl", "models/p_crowbar.mdl", HCLAWS_DRAW, "hclaws" );
}

void CHClaws::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 1.5;
	SendWeaponAnim( HCLAWS_HOLSTER );
}


// Zombie Edition: crowbar.cpp's helper, copied here; not static, retail emits it in definition order (name ours)
void HClawsFindHullIntersection_guess( const Vector &vecSrc, TraceResult &tr, float *mins, float *maxs, edict_t *pEntity )
{
	int			i, j, k;
	float		distance;
	float		*minmaxs[2] = {mins, maxs};
	TraceResult tmpTrace;
	Vector		vecHullEnd = tr.vecEndPos;
	Vector		vecEnd;

	distance = 1e6f;

	vecHullEnd = vecSrc + ((vecHullEnd - vecSrc)*2);
	UTIL_TraceLine( vecSrc, vecHullEnd, dont_ignore_monsters, pEntity, &tmpTrace );
	if ( tmpTrace.flFraction < 1.0 )
	{
		tr = tmpTrace;
		return;
	}

	for ( i = 0; i < 2; i++ )
	{
		for ( j = 0; j < 2; j++ )
		{
			for ( k = 0; k < 2; k++ )
			{
				vecEnd.x = vecHullEnd.x + minmaxs[i][0];
				vecEnd.y = vecHullEnd.y + minmaxs[j][1];
				vecEnd.z = vecHullEnd.z + minmaxs[k][2];

				UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, pEntity, &tmpTrace );
				if ( tmpTrace.flFraction < 1.0 )
				{
					float thisDistance = (tmpTrace.vecEndPos - vecSrc).Length();
					if ( thisDistance < distance )
					{
						tr = tmpTrace;
						distance = thisDistance;
					}
				}
			}
		}
	}
}


void CHClaws::PrimaryAttack()
{
	if ( m_pPlayer->pev->flags & FL_ONGROUND )
	{
		pev->punchangle.x = -5;

		// leap forward like a headcrab
		for ( int i = 0; i < 2; i++ )
			m_pPlayer->pev->velocity[i] = gpGlobals->v_forward[i] * 320 * 1.6;

		m_pPlayer->pev->velocity.z = sqrt( 2 * 800 * 56 );
	}

	if (! Swing( 1 ))
	{
		SetThink( SwingAgain );
		pev->nextthink = gpGlobals->time + 3;
	}

	m_pPlayer->StartHClawsTouch_guess();
}


void CHClaws::Smack( )
{
	DecalGunshot( &m_trHit, BULLET_PLAYER_CROWBAR );
}


void CHClaws::SwingAgain( void )
{
	Swing( 0 );
}


int CHClaws::Swing( int fFirst )
{
	int fDidHit = FALSE;

	TraceResult tr;

	UTIL_MakeVectors (m_pPlayer->pev->v_angle);
	Vector vecSrc	= m_pPlayer->GetGunPosition( );
	Vector vecEnd	= vecSrc + gpGlobals->v_forward * 32;

	UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, ENT( m_pPlayer->pev ), &tr );

#ifndef CLIENT_DLL
	if ( tr.flFraction >= 1.0 )
	{
		UTIL_TraceHull( vecSrc, vecEnd, dont_ignore_monsters, head_hull, ENT( m_pPlayer->pev ), &tr );
		if ( tr.flFraction < 1.0 )
		{
			// Calculate the point of intersection of the line (or hull) and the object we hit
			// This is and approximation of the "best" intersection
			CBaseEntity *pHit = CBaseEntity::Instance( tr.pHit );
			if ( !pHit || pHit->IsBSPModel() )
				HClawsFindHullIntersection_guess( vecSrc, tr, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX, m_pPlayer->edict() );
			vecEnd = tr.vecEndPos;	// This is the point on the actual surface (the hull could have hit space)
		}
	}
#endif

	PLAYBACK_EVENT_FULL( 0, m_pPlayer->edict(), m_usCrowbar, 
	0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, 0,
	0.0, 0, 0.0 );

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1;

	// player "shoot" animation
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	int pitch = RANDOM_FLOAT( 100, 110 );

	SendWeaponAnim( HCLAWS_ATTACK1HIT );

	switch ( RANDOM_LONG(0,2) )
	{
	case 0:
		EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "headcrab/hc_attack1.wav", 1, 0.8, 0, pitch );
		break;
	case 1:
		EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "headcrab/hc_attack2.wav", 1, 0.8, 0, pitch );
		break;
	case 2:
		EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "headcrab/hc_attack3.wav", 1, 0.8, 0, pitch );
		break;
	}

#ifndef CLIENT_DLL

	// hit
	fDidHit = TRUE;
	CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

	// play texture hit sound
	// UNDONE: Calculate the correct point of intersection when we hit with the hull instead of the line

	if ( !pEntity )
	{
		float fvolbar = TEXTURETYPE_PlaySound(&tr, vecSrc, vecSrc + (vecEnd-vecSrc)*2, BULLET_PLAYER_CROWBAR);

		if ( g_pGameRules->IsMultiplayer() )
		{
			fvolbar = 1;
		}

		// delay the decal a bit
		m_trHit = tr;
	}

	m_pPlayer->m_iWeaponVolume = CROWBAR_WALLHIT_VOLUME;
#endif
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.8;

	SetThink( Smack );
	pev->nextthink = UTIL_WeaponTimeBase() + 0.75;

	return fDidHit;
}
