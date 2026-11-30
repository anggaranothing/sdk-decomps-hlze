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
// Zombie Edition: weapon_babycrab, throws baby headcrabs, made from squeakgrenade.cpp

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

enum babycrab_e {
	BABYCRAB_IDLE1 = 0,
	BABYCRAB_FIDGETFIT,
	BABYCRAB_FIDGETNIP,
	BABYCRAB_DOWN,
	BABYCRAB_HOLSTER,
	BABYCRAB_THROW
};

class CBabyCrabGun_guess : public CBasePlayerWeapon
{
public:
	void Spawn( void );
	void Precache( void );
	int iItemSlot( void ) { return 3; }
	int GetItemInfo(ItemInfo *p);
	int AddToPlayer( CBasePlayer *pPlayer );

	void PrimaryAttack( void );
	BOOL Deploy( void );
	void Holster( int skiplocal = 0 );
	void WeaponIdle( void );

	virtual BOOL UseDecrement( void )
	{
		return FALSE;
	}

	float m_flRechargeTime_guess;

private:
	unsigned short m_usBabyCrabFire_guess;
};

LINK_ENTITY_TO_CLASS( weapon_babycrab, CBabyCrabGun_guess );


void CBabyCrabGun_guess::Spawn( )
{
	Precache( );
	m_iId = WEAPON_BABYCRAB_guess;
	UTIL_SetSize( pev, Vector( -64, -64, 0 ), Vector( 64, 64, 64 ) );
	pev->solid = SOLID_SLIDEBOX;
	pev->movetype = MOVETYPE_STEP;
	SET_MODEL(ENT(pev), "models/baby_headcrab.mdl");

	FallInit();//get ready to fall down.

	m_iDefaultAmmo = 1;

	pev->sequence = 1;
	pev->animtime = gpGlobals->time;
	pev->framerate = 1.0;

	m_flRechargeTime_guess = gpGlobals->time + 8;
}


void CBabyCrabGun_guess::Precache( void )
{
	PRECACHE_MODEL("models/baby_headcrab.mdl");
	PRECACHE_MODEL("models/v_babycrab.mdl");
	PRECACHE_MODEL("models/p_crowbar.mdl");
	PRECACHE_SOUND("headcrab/hc_alert1.wav");
	PRECACHE_SOUND("headcrab/hc_alert1.wav");
	UTIL_PrecacheOther("monster_babycrab");

	m_usBabyCrabFire_guess = PRECACHE_EVENT ( 1, "events/snarkfire.sc" );
}


int CBabyCrabGun_guess::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "BabyCrabs";
	p->iMaxAmmo1 = 10;
	p->iMaxClip = WEAPON_NOCLIP;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iSlot = 3;
	p->iPosition = 4;
	p->iId = m_iId = WEAPON_BABYCRAB_guess;
	p->iWeight = SNARK_WEIGHT;
	p->iFlags = ITEM_FLAG_SELECTONEMPTY | ITEM_FLAG_NOAUTORELOAD | ITEM_FLAG_NOAUTOSWITCHEMPTY;

	return 1;
}


BOOL CBabyCrabGun_guess::Deploy( )
{
	EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "headcrab/hc_alert1.wav", 1, ATTN_NORM, 0, 125);

	m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;

	return DefaultDeploy( "models/v_babycrab.mdl", "models/p_crowbar.mdl", 3, "babycrab", 0.5 );
}


void CBabyCrabGun_guess::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 1.3;

	SendWeaponAnim( BABYCRAB_HOLSTER );
	EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, "common/null.wav", 1.0, ATTN_NORM, 0, PITCH_NORM);
}


void CBabyCrabGun_guess::PrimaryAttack()
{
	if ( m_pPlayer->pev->waterlevel == 3 )
	{
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = 0.3;
		return;
	}

	// dead initialised locals (no code): retail's function was bigger by about this much IL,
	// which sets the inliner budget that gives retail's Vector constructor decisions
	int iUnused1 = 1; int iUnused2 = 1; int iUnused3 = 1;
	if ( m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
	{
		UTIL_MakeVectors( m_pPlayer->pev->v_angle );
		TraceResult tr;
		Vector trace_origin;

		// HACK HACK:  Ugly hacks to handle change in origin based on new physics code for players
		// Move origin up if crouched and start trace a bit outside of body ( 20 units instead of 16 )
		trace_origin = m_pPlayer->pev->origin;
		if ( m_pPlayer->pev->flags & FL_DUCKING )
		{
			trace_origin = trace_origin - ( VEC_HULL_MIN - VEC_DUCK_HULL_MIN );
		}

		// find place to toss monster
		UTIL_TraceLine( trace_origin + gpGlobals->v_forward * 20, trace_origin + gpGlobals->v_forward * 64, dont_ignore_monsters, NULL, &tr );


		PLAYBACK_EVENT_FULL( 0, m_pPlayer->edict(), m_usBabyCrabFire_guess, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0.0, 0.0, 0, 0, 0, 0 );

		if ( tr.fAllSolid == 0 && tr.fStartSolid == 0 && tr.flFraction > 0.25 )
		{
			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
			pev->nextthink = gpGlobals->time + 1;

			Vector vecAngles;
			vecAngles.y = m_pPlayer->pev->angles.y;
			vecAngles.z = m_pPlayer->pev->angles.z;
			vecAngles.x = 0;

			Vector vecSrc;
			vecSrc = tr.vecEndPos - gpGlobals->v_forward * 32 + gpGlobals->v_right * 8;

			CBaseEntity *pCrab = CBaseEntity::Create( "monster_babycrab", vecSrc, vecAngles, m_pPlayer->edict() );
			pCrab->pev->velocity = gpGlobals->v_forward * 200 + m_pPlayer->pev->velocity;

			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2;

			SendWeaponAnim( BABYCRAB_THROW );

			m_flRechargeTime_guess = UTIL_WeaponTimeBase() + 8;
		}
	}
}


void CBabyCrabGun_guess::WeaponIdle( void )
{
	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = BABYCRAB_IDLE1;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 5;
	}
	else if (flRand <= 0.875)
	{
		iAnim = BABYCRAB_FIDGETFIT;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.5;
	}
	else
	{
		iAnim = BABYCRAB_FIDGETNIP;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.5;
	}
	SendWeaponAnim( iAnim );
}


int CBabyCrabGun_guess::AddToPlayer( CBasePlayer *pPlayer )
{
	if ( pPlayer && !IsHeadCrabNow )
	{
		CBasePlayerWeapon::AddToPlayer( pPlayer );
		return TRUE;
	}
	return FALSE;
}

