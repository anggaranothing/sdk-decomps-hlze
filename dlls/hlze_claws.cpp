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
// Zombie Edition: weapon_claws, the zombie's claws and spit, made from crowbar.cpp,
// with its zomspit and the feromone cloud

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"
#include "decals.h"

#define	CROWBAR_BODYHIT_VOLUME 128
#define	CROWBAR_WALLHIT_VOLUME 512

int iClawsSpitSprite_guess;

enum claws_e {
	CLAWS_IDLE = 0,
	CLAWS_DRAW,
	CLAWS_HOLSTER,
	CLAWS_ATTACK1HIT,
	CLAWS_ATTACK1MISS,
	CLAWS_ATTACK2MISS,
	CLAWS_ATTACK2HIT,
	CLAWS_ATTACK3MISS,
	CLAWS_ATTACK3HIT,
	CLAWS_UNKNOWN9_guess,
	CLAWS_FRENZY1HIT_guess,
	CLAWS_FRENZY1MISS_guess,
	CLAWS_FRENZY2MISS_guess,
	CLAWS_FRENZY2HIT_guess,
	CLAWS_FRENZY3MISS_guess,
	CLAWS_FRENZY3HIT_guess
};

class CFeromone : public CBaseEntity
{
public:
	void Spawn( void );
	void SetCloudOrigin_guess( Vector vecOrigin );
	static CFeromone *Create_guess( Vector vecOrigin );
	void EXPORT Animate( void );
	void Remove_guess( void );

	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	int		m_maxFrame;
	int		color;
	float	lifetime;
	Vector	m_vecCloudOrigin_guess;
	Vector	m_vecUnknown78_guess;
};

class CClaws : public CBasePlayerWeapon
{
public:
	void Spawn( void );
	void Precache( void );
	int iItemSlot( void ) { return 1; }
	void EXPORT SwingAgain( void );
	void EXPORT Smack( void );
	void EXPORT ShootAgain( void );
	int GetItemInfo(ItemInfo *p);

	void PrimaryAttack( void );
	void SecondaryAttack( void );
	int Swing( int fFirst );
	int Fire_guess( int iUnused );
	BOOL Deploy( void );
	void Holster( int skiplocal = 0 );
	void Reload( void ) {}
	void WeaponIdle( void );
	int m_iSwing;
	TraceResult m_trHit;
	float m_flSpitSpeed_guess;
	int m_fCanSwing_guess;

	virtual BOOL UseDecrement( void )
	{
		return FALSE;
	}
private:
	unsigned short m_usClaws;
};

class Czomspit : public CBaseEntity
{
public:
	void Spawn( void );
	void SetSpeed_guess( int iSpeed );
	static Czomspit *Shoot( Vector vecStart, Vector vecVelocity, CBasePlayer *pOwner );
	static void Shoot( entvars_t *pevOwner, Vector vecStart, Vector vecVelocity, float flSpeed );
	void Touch( CBaseEntity *pOther );
	void EXPORT Animate( void );

	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	float	m_flSpeed_guess;
	int		m_maxFrame;
};

LINK_ENTITY_TO_CLASS( feromone, CFeromone );

TYPEDESCRIPTION	CFeromone::m_SaveData[] =
{
	DEFINE_FIELD( CFeromone, m_maxFrame, FIELD_INTEGER ),
	DEFINE_FIELD( CFeromone, color, FIELD_INTEGER ),
	DEFINE_FIELD( CFeromone, lifetime, FIELD_TIME ),
};

IMPLEMENT_SAVERESTORE( CFeromone, CBaseEntity );


void CFeromone::Spawn( void )
{
	pev->movetype = MOVETYPE_FLY;
	pev->classname = MAKE_STRING( "feromone" );
	SET_MODEL(ENT(pev), "sprites/xsmoke1.spr");

	color = 0;
	lifetime = gpGlobals->time + 15;

	pev->solid = SOLID_BBOX;
	pev->rendermode = kRenderTransAlpha;
	pev->renderamt = 255;
	UTIL_SetSize( pev, Vector( 0, 0, 0), Vector(0, 0, 0) );
	pev->frame = 0;
	pev->scale = 5;
	m_maxFrame = (float) MODEL_FRAMES( pev->modelindex ) - 1;

	UTIL_SetOrigin( pev, m_vecCloudOrigin_guess );
	ALERT( at_console, " x = %f, ", m_vecCloudOrigin_guess.x );
	ALERT( at_console, " y = %f, ", m_vecCloudOrigin_guess.y );
	ALERT( at_console, " y = %f\n", m_vecCloudOrigin_guess.z );
}


void CFeromone::SetCloudOrigin_guess( Vector vecOrigin )
{
	m_vecCloudOrigin_guess = vecOrigin;
}


CFeromone *CFeromone::Create_guess( Vector vecOrigin )
{
	CFeromone *pCloud = GetClassPtr( (CFeromone *)NULL );
	pCloud->SetCloudOrigin_guess( vecOrigin );
	pCloud->Spawn();

	pCloud->pev->angles = Vector( 0, 0, 0 );

	pCloud->SetThink( &CFeromone::Animate );
	pCloud->pev->nextthink = gpGlobals->time + 1;

	return pCloud;
}


void CFeromone::Animate( void )
{
	if ( lifetime <= gpGlobals->time )
	{
		ALERT( at_console, "Ubili sprite\n" );
		Remove_guess();
	}

	pev->nextthink = gpGlobals->time + 0.1;
	if ( pev->frame++ )
	{
		if ( pev->frame > m_maxFrame )
		{
			pev->frame = 0;
		}
	}
}


void CFeromone::Remove_guess( void )
{
	SetThink( &CBaseEntity::SUB_Remove );
	pev->nextthink = gpGlobals->time;
}


LINK_ENTITY_TO_CLASS( weapon_claws, CClaws );


void CClaws::Spawn( )
{
	Precache( );
	m_iId = WEAPON_CLAWS_guess;
	SET_MODEL(ENT(pev), "models/w_crowbar.mdl");
	m_iClip = -1;

	FallInit();// get ready to fall down.
}


void CClaws::Precache( void )
{
	iClawsSpitSprite_guess = PRECACHE_MODEL("sprites/tinyspit.spr");
	PRECACHE_MODEL("sprites/bigspit.spr");
	PRECACHE_SOUND("bullchicken/bc_acid1.wav");
	PRECACHE_SOUND("bullchicken/bc_spithit1.wav");
	PRECACHE_SOUND("bullchicken/bc_spithit2.wav");

	PRECACHE_MODEL("models/v_zclaws.mdl");
	PRECACHE_MODEL("sprites/flare3.spr");
	PRECACHE_MODEL("models/w_crowbar.mdl");
	PRECACHE_MODEL("models/p_crowbar.mdl");

	PRECACHE_SOUND("zombie/zo_attack1.wav");
	PRECACHE_SOUND("zombie/zo_attack2.wav");
	PRECACHE_SOUND("zombie/claw_miss1.wav");
	PRECACHE_SOUND("zombie/claw_strike1.wav");
	PRECACHE_SOUND("zombie/claw_strike2.wav");
	PRECACHE_SOUND("zombie/claw_strike3.wav");

	m_usClaws = PRECACHE_EVENT ( 1, "events/crowbar.sc" );
}


int CClaws::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = -1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 0;
	p->iPosition = 1;
	p->iId = WEAPON_CLAWS_guess;
	p->iWeight = 0;
	return 1;
}


BOOL CClaws::Deploy( )
{
	if ( m_pPlayer )
		m_pPlayer->SetClaws_guess( TRUE );
	else
		ALERT( at_console, "Z_ED ERROR: Claws deploy use bad m_pPlayer!\n" );

	m_fCanSwing_guess = 1;

	return DefaultDeploy( "models/v_zclaws.mdl", "models/p_crowbar.mdl", CLAWS_DRAW, "claws", 0.5 );
}


void CClaws::Holster( int skiplocal /* = 0 */ )
{
	if ( m_pPlayer )
		m_pPlayer->SetClaws_guess( FALSE );
	else
		ALERT( at_console, "Z_ED ERROR: Claws deploy use bad m_pPlayer!\n" );

	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	SendWeaponAnim( CLAWS_HOLSTER );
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


void CClaws::PrimaryAttack()
{
	if ( m_fCanSwing_guess )
	{
		if (! Swing( 1 ))
		{
			SetThink( &CClaws::SwingAgain );
			if ( m_pPlayer->pev->weapons & (1<<WEAPON_CRABSUIT_guess) )
				pev->nextthink = gpGlobals->time + 1;
			else
				pev->nextthink = gpGlobals->time + 3;
		}
	}
}


void CClaws::Smack( )
{
	DecalGunshot( &m_trHit, BULLET_PLAYER_CROWBAR );
}


void CClaws::SwingAgain( void )
{
	Swing( 0 );
}


void CClaws::ShootAgain( void )
{
	Fire_guess( 0 );
}


int CClaws::Swing( int fFirst )
{
	int fDidHit = FALSE;

	TraceResult tr;

	UTIL_MakeVectors (m_pPlayer->pev->v_angle);
	Vector vecSrc	= m_pPlayer->GetGunPosition( );
	Vector vecEnd	= vecSrc + gpGlobals->v_forward * 32;

	UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, ENT( m_pPlayer->pev ), &tr );

	if ( tr.flFraction >= 1.0 )
	{
		UTIL_TraceHull( vecSrc, vecEnd, dont_ignore_monsters, head_hull, ENT( m_pPlayer->pev ), &tr );
		if ( tr.flFraction < 1.0 )
		{
			// Calculate the point of intersection of the line (or hull) and the object we hit
			// This is and approximation of the "best" intersection
			CBaseEntity *pHit = CBaseEntity::Instance( tr.pHit );
			if ( !pHit || pHit->IsBSPModel() )
				FindHullIntersection( vecSrc, tr, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX, m_pPlayer->edict() );
			vecEnd = tr.vecEndPos;	// This is the point on the actual surface (the hull could have hit space)
		}
	}

	PLAYBACK_EVENT_FULL( 0, m_pPlayer->edict(), m_usClaws,
	0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, pev->body,
	0, 0, 0 );

	if ( tr.flFraction >= 1.0 )
	{
		if (fFirst)
		{
			// miss
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.0f;
			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
			if ( m_pPlayer->GetFrenzy_guess() )
			{
				switch( ((m_iSwing++) % 2) + 1 )
				{
				case 0:
					SendWeaponAnim( CLAWS_FRENZY1MISS_guess ); break;
				case 1:
					SendWeaponAnim( CLAWS_FRENZY2MISS_guess ); break;
				case 2:
					SendWeaponAnim( CLAWS_FRENZY3MISS_guess ); break;
				}
			}
			else
			{
				switch( ((m_iSwing++) % 2) + 1 )
				{
				case 0:
					SendWeaponAnim( CLAWS_ATTACK1MISS ); break;
				case 1:
					SendWeaponAnim( CLAWS_ATTACK2MISS ); break;
				case 2:
					SendWeaponAnim( CLAWS_ATTACK3MISS ); break;
				}
			}
		}
	}
	else
	{
		if ( m_pPlayer->GetFrenzy_guess() )
		{
			switch( ((m_iSwing++) % 2) + 1 )
			{
			case 0:
				SendWeaponAnim( CLAWS_FRENZY1HIT_guess ); break;
			case 1:
				SendWeaponAnim( CLAWS_FRENZY2HIT_guess ); break;
			case 2:
				SendWeaponAnim( CLAWS_FRENZY3HIT_guess ); break;
			}
		}
		else
		{
			switch( ((m_iSwing++) % 2) + 1 )
			{
			case 0:
				SendWeaponAnim( CLAWS_ATTACK1HIT ); break;
			case 1:
				SendWeaponAnim( CLAWS_ATTACK2HIT ); break;
			case 2:
				SendWeaponAnim( CLAWS_ATTACK3HIT ); break;
			}
		}

		// player "shoot" animation
		m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		// play thwack, smack, or dong sound
		float flVol = 1.0;
		int fHitWorld = TRUE;
		int iDamage = gSkillData.plrDmgCrowbar;

		if (pEntity)
		{
			if (pEntity->Classify() != CLASS_NONE && pEntity->Classify() != CLASS_MACHINE)
			{
				// play thwack or smack sound
				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "zombie/claw_strike1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "zombie/claw_strike2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "zombie/claw_strike3.wav", 1, ATTN_NORM); break;
				}
				m_pPlayer->m_iWeaponVolume = CROWBAR_BODYHIT_VOLUME;
				if (!pEntity->IsAlive() )
					return TRUE;
				else
					flVol = 0.1;

				fHitWorld = FALSE;

				// a victim that has not noticed the zombie dies at once
				CBaseMonster *pMonster = (CBaseMonster *)pEntity;
				if ( !pMonster->HasConditions( bits_COND_SEE_CLIENT ) && m_pPlayer->GetUpgrade_guess( 15 ) && pMonster->IsAlive() )
				{
					if ( pMonster->m_hEnemy != m_pPlayer || (m_pPlayer->pev->flags & FL_STEALTH_guess) )
						iDamage = pMonster->pev->health;
				}
			}
		}

		if ( m_pPlayer->GetZombieClass_guess() == 1 )
			iDamage *= 2;

		// hit
		fDidHit = TRUE;
		ClearMultiDamage( );
		gMultiDamage.type = DMG_CLUB | DMG_NEVERGIB;
		pEntity->TraceAttack(m_pPlayer->pev, iDamage, gpGlobals->v_forward, &tr, DMG_CLUB );
		ApplyMultiDamage( m_pPlayer->pev, m_pPlayer->pev );

		// play texture hit sound
		// UNDONE: Calculate the correct point of intersection when we hit with the hull instead of the line

		if (fHitWorld)
		{
			float fvolbar = TEXTURETYPE_PlaySound(&tr, vecSrc, vecSrc + (vecEnd-vecSrc)*2, BULLET_PLAYER_CROWBAR);

			if ( g_pGameRules->IsMultiplayer() )
			{
				// override the volume here, cause we don't play texture sounds in multiplayer,
				// and fvolbar is going to be 0 from the above call.

				fvolbar = 1;
			}

			// only the crabsuit grunts as it claws
			if ( m_pPlayer->pev->weapons & (1<<WEAPON_CRABSUIT_guess) )
			{
				switch( RANDOM_LONG(0,1) )
				{
				case 0:
					EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "zombie/zo_attack1.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3));
					break;
				case 1:
					EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "zombie/zo_attack2.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3));
					break;
				}
			}

			// delay the decal a bit
			m_trHit = tr;
		}

		m_pPlayer->m_iWeaponVolume = flVol * CROWBAR_WALLHIT_VOLUME;

		if ( m_pPlayer->GetFrenzy_guess() )
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.4;
		else
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8;

		SetThink( &CClaws::Smack );
		pev->nextthink = UTIL_WeaponTimeBase() + 0.75;
	}
	return fDidHit;
}


LINK_ENTITY_TO_CLASS( zomspit, Czomspit );

TYPEDESCRIPTION	Czomspit::m_SaveData[] =
{
	DEFINE_FIELD( Czomspit, m_maxFrame, FIELD_INTEGER ),
};

IMPLEMENT_SAVERESTORE( Czomspit, CBaseEntity );


void Czomspit::Spawn( void )
{
	pev->movetype = MOVETYPE_FLY;
	pev->classname = MAKE_STRING( "zomspit" );

	pev->solid = SOLID_BBOX;
	pev->rendermode = kRenderTransAlpha;
	pev->renderamt = 255;
	SET_MODEL(ENT(pev), "sprites/bigspit.spr");
	pev->frame = 0;
	pev->scale = 0.5;
	UTIL_SetSize( pev, Vector( 0, 0, 0), Vector(0, 0, 0) );
	m_maxFrame = (float) MODEL_FRAMES( pev->modelindex ) - 1;
	pev->velocity = m_flSpeed_guess * gpGlobals->v_forward;
}


void Czomspit::SetSpeed_guess( int iSpeed )
{
	m_flSpeed_guess = iSpeed;
	ALERT( at_console, "in SetSpeed = %f\n", m_flSpeed_guess );
}


Czomspit *Czomspit::Shoot( Vector vecStart, Vector vecVelocity, CBasePlayer *pOwner )
{
	Czomspit *pSpit = GetClassPtr( (Czomspit *)NULL );
	UTIL_SetOrigin( pSpit->pev, vecStart );
	pSpit->pev->angles = vecVelocity;

	pSpit->Spawn();

	pSpit->SetTouch( &Czomspit::Touch );
	pSpit->pev->owner = ENT(pOwner->pev);

	return pSpit;
}


void Czomspit::Animate( void )
{
	pev->velocity.z -= 100;
	pev->nextthink = gpGlobals->time + 0.1;
	if ( pev->frame++ )
	{
		if ( pev->frame > m_maxFrame )
		{
			pev->frame = 0;
		}
	}
}


void Czomspit::Shoot( entvars_t *pevOwner, Vector vecStart, Vector vecVelocity, float flSpeed )
{
	Czomspit *pSpit = GetClassPtr( (Czomspit *)NULL );
	pSpit->SetSpeed_guess( flSpeed );
	pSpit->Spawn();

	UTIL_SetOrigin( pSpit->pev, vecStart );
	pSpit->pev->owner = ENT(pevOwner);
	pSpit->SetThink( &Czomspit::Animate );
	pSpit->pev->nextthink = gpGlobals->time + 0.1;
}


void Czomspit::Touch( CBaseEntity *pOther )
{
	int		iPitch;

	// splat sound
	iPitch = RANDOM_FLOAT( 90, 110 );

	EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "bullchicken/bc_acid1.wav", 1, ATTN_NORM, 0, iPitch );

	switch ( RANDOM_LONG( 0, 1 ) )
	{
	case 0:
		EMIT_SOUND_DYN( ENT(pev), CHAN_WEAPON, "bullchicken/bc_spithit1.wav", 1, ATTN_NORM, 0, iPitch );
		break;
	case 1:
		EMIT_SOUND_DYN( ENT(pev), CHAN_WEAPON, "bullchicken/bc_spithit2.wav", 1, ATTN_NORM, 0, iPitch );
		break;
	}

	if ( !pOther->IsPlayer() )
	{
		if ( !pOther->pev->takedamage )
		{
			TraceResult tr;

			// make a splat on the wall
			UTIL_TraceLine( pev->origin, pev->origin + pev->velocity * 10, dont_ignore_monsters, ENT( pev ), &tr );
			UTIL_DecalTrace( &tr, DECAL_SPIT1 + RANDOM_LONG(0,1) );

			// make some flecks
			MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, tr.vecEndPos );
				WRITE_BYTE( TE_SPRITE_SPRAY );
				WRITE_COORD( tr.vecEndPos.x);	// pos
				WRITE_COORD( tr.vecEndPos.y);
				WRITE_COORD( tr.vecEndPos.z);
				WRITE_COORD( tr.vecPlaneNormal.x);	// dir
				WRITE_COORD( tr.vecPlaneNormal.y);
				WRITE_COORD( tr.vecPlaneNormal.z);
				WRITE_SHORT( iClawsSpitSprite_guess );	// model
				WRITE_BYTE ( 5 );			// count
				WRITE_BYTE ( 30 );			// speed
				WRITE_BYTE ( 80 );			// noise ( client will divide by 100 )
			MESSAGE_END();
		}
		else
		{
			pOther->TakeDamage( pev, pev, gSkillData.bullsquidDmgSpit, DMG_BULLET );

			// the spit may infest a turret it hits
			if ( pOther->Unknown0b8_guess() && !RANDOM_LONG(0,15) )
			{
				CBaseEntity::Create( "monster_infested_turret", pOther->pev->origin, pOther->pev->angles, ENT(pOther->pev) );
				ALERT( at_console, "Infested Turret created" );
				UTIL_Remove( pOther );
			}
			if ( pOther->Unknown0bc_guess() && !RANDOM_LONG(0,15) )
			{
				CBaseEntity::Create( "monster_infested_miniturret", pOther->pev->origin, pOther->pev->angles, ENT(pOther->pev) );
				ALERT( at_console, "Infested MiniTurret created" );
				UTIL_Remove( pOther );
			}
			if ( pOther->Unknown0c0_guess() && !RANDOM_LONG(0,15) )
			{
				CBaseEntity::Create( "monster_infested_sentry", pOther->pev->origin, pOther->pev->angles, ENT(pOther->pev) );
				ALERT( at_console, "Infested Sentry created" );
				UTIL_Remove( pOther );
			}
		}

		SetThink( &CBaseEntity::SUB_Remove );
		pev->nextthink = gpGlobals->time;
	}
}


int CClaws::Fire_guess( int iUnused )
{
	if ( m_pPlayer->pev->weapons & (1<<WEAPON_CRABSUIT_guess) )
	{
		m_fCanSwing_guess = 1;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1;

		UTIL_MakeVectors( m_pPlayer->pev->v_angle );

		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 16 + gpGlobals->v_right * 8 + gpGlobals->v_up * -8;
		Vector vecDir = m_pPlayer->pev->v_angle;

		// two free inline sites (no code): retail's inliner shares for the vecSrc sum need them
		vecDir[0]; vecDir[1];
		m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecDir, VECTOR_CONE_3DEGREES, 8192, BULLET_PLAYER_MP5, 2, 0, m_pPlayer->pev, m_pPlayer->random_seed );

		Czomspit::Shoot( pev, vecSrc, vecDir, m_flSpitSpeed_guess );

		m_flSpitSpeed_guess = 0;
		return 1;
	}
	return 0;
}


void CClaws::SecondaryAttack( void )
{
	if ( m_pPlayer && m_pPlayer->GetUpgrade_guess( 2 ) )
	{
		if ( m_fInAttack == 0 )
		{
			m_flSpitSpeed_guess = 100;
			m_fCanSwing_guess = 0;
			m_fInAttack = 1;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.1;
			m_pPlayer->m_flStartCharge = gpGlobals->time + 0.1;
		}
		else if ( m_fInAttack == 1 )
		{
			if ( UTIL_WeaponTimeBase() > m_flTimeWeaponIdle )
				m_fInAttack = 2;
		}
		else
		{
			if ( m_flSpitSpeed_guess >= 1000 )
			{
				SendWeaponAnim( CLAWS_ATTACK1HIT );
				Fire_guess( 1 );
				m_fInAttack = 0;
				m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.0;
				m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 1;
			}
			else if ( gpGlobals->time >= m_pPlayer->m_flStartCharge )
			{
				m_flSpitSpeed_guess += 25;
			}
		}
	}
}


void CClaws::WeaponIdle( void )
{
	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	if ( m_fInAttack )
	{
		Fire_guess( 1 );
		m_fInAttack = 0;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.0;
	}
	else
	{
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	}
}
