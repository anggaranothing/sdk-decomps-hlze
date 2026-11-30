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
// Zombie Edition: weapon_barnaclegun, a torn-off barnacle that spits, and its barnaclespit

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"
#include "decals.h"

int iBarnacleSpitSprite_guess;

enum barnaclegun_e {
	BARNACLEGUN_IDLE = 0,
	BARNACLEGUN_DRAW,
	BARNACLEGUN_HOLSTER,
	BARNACLEGUN_SHOOT
};

class CBarnacleGun : public CBasePlayerWeapon
{
public:
	void Spawn( void );
	void Precache( void );
	int iItemSlot( void ) { return 1; }
	int GetItemInfo(ItemInfo *p);
	int AddToPlayer( CBasePlayer *pPlayer );

	void PrimaryAttack( void );
	BOOL Deploy( void );
	void Holster( int skiplocal = 0 );
	void Reload( void ) {}
	void WeaponIdle( void );

	void EXPORT ShootAgain( void );
	int Fire_guess( int iUnused );

	virtual BOOL UseDecrement( void )
	{
		return FALSE;
	}

	int m_iUnknown0d4_guess[14];
	int m_fSpitFired_guess;

private:
	unsigned short m_usBarnacleGunFire_guess;
};

class Cbarnaclespit : public CBaseEntity
{
public:
	void Spawn( void );
	static Cbarnaclespit *Shoot( Vector vecStart, Vector vecVelocity, CBasePlayer *pOwner );
	static void Shoot( entvars_t *pevOwner, Vector vecStart, Vector vecVelocity );
	void Touch( CBaseEntity *pOther );

	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	int  m_maxFrame;
};

LINK_ENTITY_TO_CLASS( weapon_barnaclegun, CBarnacleGun );


void CBarnacleGun::Spawn( )
{
	pev->classname = MAKE_STRING("weapon_barnaclegun");
	Precache( );
	m_iId = WEAPON_BARNACLEGUN_guess;
	SET_MODEL(ENT(pev), "models/w_barnaclegun.mdl");

	m_iDefaultAmmo = 1;

	FallInit();// get ready to fall down.
}


void CBarnacleGun::Precache( void )
{
	iBarnacleSpitSprite_guess = PRECACHE_MODEL("sprites/tinyspit.spr");
	PRECACHE_MODEL("sprites/bigspit.spr");
	PRECACHE_SOUND("barnacle/bcl_tongue1.wav");
	PRECACHE_SOUND("bullchicken/bc_spithit1.wav");

	PRECACHE_MODEL("models/v_barnaclegun.mdl");
	PRECACHE_MODEL("models/w_barnaclegun.mdl");
	PRECACHE_MODEL("models/p_crowbar.mdl");

	PRECACHE_MODEL("models/barnacle.mdl");

	PRECACHE_SOUND("barnacle/bcl_alert2.wav");
	PRECACHE_SOUND("barnacle/bcl_bite3.wav");
	PRECACHE_SOUND("barnacle/bcl_chew1.wav");
	PRECACHE_SOUND("barnacle/bcl_chew2.wav");
	PRECACHE_SOUND("barnacle/bcl_chew3.wav");
	PRECACHE_SOUND("barnacle/bcl_die1.wav");
	PRECACHE_SOUND("barnacle/bcl_die3.wav");

	m_usBarnacleGunFire_guess = PRECACHE_EVENT ( 1, "events/barnaclegun.sc" );
}


int CBarnacleGun::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Barnacles";
	p->iMaxAmmo1 = 10;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 2;
	p->iPosition = 0;
	p->iId = m_iId = WEAPON_BARNACLEGUN_guess;
	p->iWeight = 0;
	p->iFlags = ITEM_FLAG_LIMITINWORLD | ITEM_FLAG_EXHAUSTIBLE;

	return 1;
}


BOOL CBarnacleGun::Deploy( )
{
	m_fSpitFired_guess = 0;

	return DefaultDeploy( "models/v_barnaclegun.mdl", "models/p_crowbar.mdl", BARNACLEGUN_DRAW, "barnaclegun", 0.5 );
}


void CBarnacleGun::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	SendWeaponAnim( BARNACLEGUN_HOLSTER );
}


void CBarnacleGun::WeaponIdle( void )
{
	if ( m_fSpitFired_guess )
	{
		if ( m_flNextPrimaryAttack > UTIL_WeaponTimeBase() + 0.95 )
			return;

		ShootAgain();
		m_fSpitFired_guess = 0;
	}

	if ( m_flTimeWeaponIdle != 0 && m_flNextPrimaryAttack < UTIL_WeaponTimeBase() )
	{
		m_flTimeWeaponIdle = 0;
		SendWeaponAnim( BARNACLEGUN_IDLE );
	}
}


static void FindHullIntersection( const Vector &vecSrc, TraceResult &tr, float *mins, float *maxs, edict_t *pEntity )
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


void CBarnacleGun::PrimaryAttack()
{
	if ( m_pPlayer->pev->waterlevel == 3 )
	{
		PlayEmptySound();
		m_flNextPrimaryAttack = 0.3;
		return;
	}

	if ( !m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
	{
		PlayEmptySound();
		m_flNextPrimaryAttack = 0.3;
		return;
	}

	m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
	m_fSpitFired_guess = 1;
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

	// player "shoot" animation
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	if ( !m_iClip && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0 )
		// HEV suit - indicate out of ammo condition
		m_pPlayer->SetSuitUpdate( "!HEV_AMO0", FALSE, 0 );

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2;
	SendWeaponAnim( BARNACLEGUN_SHOOT );
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2;
}


void CBarnacleGun::ShootAgain( void )
{
	Fire_guess( 0 );
}


LINK_ENTITY_TO_CLASS( barnaclespit, Cbarnaclespit );

TYPEDESCRIPTION	Cbarnaclespit::m_SaveData[] =
{
	DEFINE_FIELD( Cbarnaclespit, m_maxFrame, FIELD_INTEGER ),
};

IMPLEMENT_SAVERESTORE( Cbarnaclespit, CBaseEntity );


void Cbarnaclespit::Spawn( void )
{
	pev->movetype = MOVETYPE_FLY;
	pev->classname = MAKE_STRING( "barnaclespit" );

	pev->solid = SOLID_BBOX;
	pev->rendermode = kRenderNormal;
	SET_MODEL(ENT(pev), "models/w_barnaclegun.mdl");
	pev->frame = 0;
	pev->scale = 0.5;
	pev->velocity = gpGlobals->v_forward * 800;
	UTIL_SetSize( pev, Vector( 0, 0, 0), Vector(0, 0, 0) );
	m_maxFrame = (float) MODEL_FRAMES( pev->modelindex ) - 1;
}


Cbarnaclespit *Cbarnaclespit::Shoot( Vector vecStart, Vector vecVelocity, CBasePlayer *pOwner )
{
	Cbarnaclespit *pSpit = GetClassPtr( (Cbarnaclespit *)NULL );
	UTIL_SetOrigin( pSpit->pev, vecStart );
	pSpit->pev->angles = vecVelocity;
	pSpit->pev->avelocity.x = RANDOM_FLOAT( -100, -500 );

	pSpit->Spawn();

	pSpit->SetTouch( &Cbarnaclespit::Touch );
	pSpit->pev->owner = ENT(pOwner->pev);

	return pSpit;
}


void Cbarnaclespit::Shoot( entvars_t *pevOwner, Vector vecStart, Vector vecVelocity )
{
	Cbarnaclespit *pSpit = GetClassPtr( (Cbarnaclespit *)NULL );
	pSpit->Spawn();
	UTIL_SetOrigin( pSpit->pev, vecStart );
	pSpit->pev->owner = ENT(pevOwner);
}


void Cbarnaclespit::Touch( CBaseEntity *pOther )
{
	int		iPitch;

	if ( !pOther->pev->takedamage )
	{
		TraceResult tr;

		UTIL_TraceLine( pev->origin, pev->origin + pev->velocity * 10, dont_ignore_monsters, ENT( pev ), &tr );
		UTIL_DecalTrace( &tr, DECAL_SPIT1 + RANDOM_LONG(0,1) );

		if ( tr.vecPlaneNormal.x == 0 && tr.vecPlaneNormal.y == 0 && tr.vecPlaneNormal.z == -1 )
		{
			// the ceiling: a new barnacle takes hold
			CBaseEntity::Create( "monster_barnacle", tr.vecEndPos, tr.vecPlaneNormal, ENT(pev) );
			iPitch = RANDOM_FLOAT( 90, 110 );
			EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barnacle/bcl_tongue1.wav", 1, ATTN_NORM, 0, iPitch );
		}
		else
		{
			iPitch = RANDOM_FLOAT( 90, 110 );
			EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "bullchicken/bc_spithit1.wav", 1, ATTN_NORM, 0, iPitch );

			// make some flecks
			MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, tr.vecEndPos );
				WRITE_BYTE( TE_SPRITE_SPRAY );
				WRITE_COORD( tr.vecEndPos.x);	// pos
				WRITE_COORD( tr.vecEndPos.y);
				WRITE_COORD( tr.vecEndPos.z);
				WRITE_COORD( tr.vecPlaneNormal.x);	// dir
				WRITE_COORD( tr.vecPlaneNormal.y);
				WRITE_COORD( tr.vecPlaneNormal.z);
				WRITE_SHORT( iBarnacleSpitSprite_guess );	// model
				WRITE_BYTE ( 10 );			// count
				WRITE_BYTE ( 30 );			// speed
				WRITE_BYTE ( 80 );			// noise ( client will divide by 100 )
			MESSAGE_END();

			CBaseEntity::Create( "weapon_barnaclegun", pev->origin, pev->angles, ENT(pev) );
		}
	}
	else
	{
		iPitch = RANDOM_FLOAT( 90, 110 );
		EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "bullchicken/bc_spithit1.wav", 1, ATTN_NORM, 0, iPitch );
		CBaseEntity::Create( "weapon_barnaclegun", pev->origin, pev->angles, ENT(pev) );
		pOther->TakeDamage( pev, pev, 25, DMG_BULLET );
	}

	SetThink( &CBaseEntity::SUB_Remove );
	pev->nextthink = gpGlobals->time;
}


int CBarnacleGun::Fire_guess( int iUnused )
{
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1;

	UTIL_MakeVectors( m_pPlayer->pev->v_angle );

	Vector vecSrc;
	vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 16 + gpGlobals->v_right * 8 + gpGlobals->v_up * -8;

	Cbarnaclespit *pSpit = Cbarnaclespit::Shoot( vecSrc, m_pPlayer->pev->v_angle, m_pPlayer );

	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	pSpit->pev->velocity = gpGlobals->v_forward + pSpit->pev->velocity;

	return 1;
}


int CBarnacleGun::AddToPlayer( CBasePlayer *pPlayer )
{
	if ( pPlayer && !pPlayer->IsHeadCrabNow && pPlayer->GetUpgrade_guess( 7 ) && CBasePlayerWeapon::AddToPlayer( pPlayer ) )
	{
		MESSAGE_BEGIN( MSG_ONE, gmsgWeapPickup, NULL, pPlayer->pev );
			WRITE_BYTE( m_iId );
		MESSAGE_END();
		return TRUE;
	}
	return FALSE;
}
