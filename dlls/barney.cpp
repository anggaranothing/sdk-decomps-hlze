/***
*
*	Copyright (c) 1999, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   This source code contains proprietary and confidential information of
*   Valve LLC and its suppliers.  Access to this code is restricted to
*   persons who have executed a written SDK license with Valve.  Any access,
*   use or distribution of this code by or to any unlicensed person is illegal.
*
****/
//=========================================================
// monster template
//=========================================================
// UNDONE: Holster weapon?

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"animation.h"
#include	"talkmonster.h"
#include	"schedule.h"
#include	"defaultai.h"
#include	"scripted.h"
#include	"weapons.h"
#include	"soundent.h"
#include	"player.h"

//=========================================================
// Monster's Anim Events Go Here
//=========================================================
// first flag is barney dying for scripted sequences?
#define		BARNEY_AE_DRAW		( 2 )
#define		BARNEY_AE_SHOOT		( 3 )
#define		BARNEY_AE_HOLSTER	( 4 )
#define		BARNEY_AE_RELOAD	( 5 )	// Zombie Edition
#define		BARNEY_AE_KICK		( 6 )	// Zombie Edition
#define		BARNEY_AE_EJECT		( 1313 )	// TODO: unconfirmed name

// Zombie Edition: barney.mdl's bodygroups
#define	BARNEY_GUN_GROUP			1
#define	BARNEY_BODY_GUNHOLSTERED	0
#define	BARNEY_BODY_GUNDRAWN		1
#define BARNEY_BODY_GUNGONE			2
#define	BARNEY_BODY_M16				3
#define	BARNEY_BODY_SPAS12			4

#define	BARNEY_HEAD_GROUP			2
#define	BARNEY_HEAD_WHITE			0
#define	BARNEY_HEAD_BLACK			1
#define	BARNEY_HEAD_CRAB			2

// Zombie Edition: schedules
enum
{
	SCHED_BARNEY_COVER_AND_RELOAD = LAST_COMMON_SCHEDULE + 1,
};

// Zombie Edition: pev->weapons
#define	BARNEY_WEAPON_BERETTA		1
#define	BARNEY_WEAPON_M16			2
#define	BARNEY_WEAPON_SPAS12		3

class CBarney : public CTalkMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed( void );
	int  ISoundMask( void );
	void BarneyFirePistol( void );
	// Zombie Edition: weapons picked up from the ground
	// TODO: unconfirmed names: DropGun, FindWeapon, MoveToWeapon, PickupWeapon,
	// PickupAmmo, CheckShot
	void SetActivity ( Activity NewActivity );
	void CheckAmmo ( void );
	void DropGun( void );
	BOOL CheckMeleeAttack1 ( float flDot, float flDist );
	void Reload( void );
	CBaseEntity *Kick( void );
	void FindWeapon( void );
	void MoveToWeapon( Vector vecWeapon );
	void PickupWeapon( void );
	void PickupAmmo( void );
	BOOL CheckShot( void );
	void Shoot( void );
	void Shotgun( void );
	void EjectShells( void );		// TODO: unconfirmed name
	void AlertSound( void );
	int  Classify ( void );
	void HandleAnimEvent( MonsterEvent_t *pEvent );
	
	void RunTask( Task_t *pTask );
	void StartTask( Task_t *pTask );
	virtual int	IsBarney( void ) { return 1; }
	virtual int	ObjectCaps( void ) { return CTalkMonster :: ObjectCaps() | FCAP_CONTINUOUS_USE; }
	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	int TakeDamage( entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage, int bitsDamageType);
	BOOL CheckRangeAttack1 ( float flDot, float flDist );
	
	void DeclineFollowing( void );

	// Override these to set behavior
	Schedule_t *GetScheduleOfType ( int Type );
	Schedule_t *GetSchedule ( void );
	MONSTERSTATE GetIdealState ( void );

	void DeathSound( void );
	void PainSound( void );
	
	void TalkInit( void );

	void TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType);
	void Killed( entvars_t *pevAttacker, int iGib );
	
	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	BOOL	m_fGunDrawn;
	float	m_painTime;
	float	m_checkAttackTime;
	BOOL	m_lastAttackCheck;

	// UNDONE: What is this for?  It isn't used?
	// Zombie Edition: feeding on the body
	int		m_iFood;
	float	m_flNextCharge;
	float	m_flSoundTime;
	float	m_flAnimTime;
	float	m_flPlayerDamage;// how much pain has the player inflicted on me?
	int		m_cClipSize;
	int		ClipNum;
	// TODO: unknown name
	int		m_iUnknown364;			// set while walking to a weapon
	int		m_iBrassShell;
	int		m_iShotgunShell;
	// TODO: unknown purpose
	int		m_iUnknown370;			// Zombie Edition: unknown, gives retail's class size

	CUSTOM_SCHEDULES;
};

LINK_ENTITY_TO_CLASS( monster_barney, CBarney );

TYPEDESCRIPTION	CBarney::m_SaveData[] = 
{
	DEFINE_FIELD( CBarney, m_fGunDrawn, FIELD_BOOLEAN ),
	DEFINE_FIELD( CBarney, m_painTime, FIELD_TIME ),
	DEFINE_FIELD( CBarney, m_checkAttackTime, FIELD_TIME ),
	DEFINE_FIELD( CBarney, m_lastAttackCheck, FIELD_BOOLEAN ),
	DEFINE_FIELD( CBarney, m_flPlayerDamage, FIELD_FLOAT ),
	DEFINE_FIELD( CBarney, m_flNextCharge, FIELD_TIME ),
	DEFINE_FIELD( CBarney, m_iFood, FIELD_INTEGER ),
	DEFINE_FIELD( CBarney, m_flSoundTime, FIELD_TIME ),
	DEFINE_FIELD( CBarney, m_flAnimTime, FIELD_TIME ),
	DEFINE_FIELD( CBarney, m_cClipSize, FIELD_INTEGER ),
	DEFINE_FIELD( CBarney, ClipNum, FIELD_INTEGER ),
};

IMPLEMENT_SAVERESTORE( CBarney, CTalkMonster );

//=========================================================
// AI Schedules Specific to this monster
//=========================================================
Task_t	tlBaFollow[] =
{
	{ TASK_MOVE_TO_TARGET_RANGE,(float)128		},	// Move within 128 of target ent (client)
	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_FACE },
};

Schedule_t	slBaFollow[] =
{
	{
		tlBaFollow,
		ARRAYSIZE ( tlBaFollow ),
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND |
		bits_COND_PROVOKED,
		bits_SOUND_DANGER,
		"Follow"
	},
};

//=========================================================
// BarneyDraw- much better looking draw schedule for when
// barney knows who he's gonna attack.
//=========================================================
Task_t	tlBarneyEnemyDraw[] =
{
	{ TASK_STOP_MOVING,					0				},
	{ TASK_FACE_ENEMY,					0				},
	{ TASK_PLAY_SEQUENCE_FACE_ENEMY,	(float) ACT_ARM },
};

Schedule_t slBarneyEnemyDraw[] = 
{
	{
		tlBarneyEnemyDraw,
		ARRAYSIZE ( tlBarneyEnemyDraw ),
		0,
		0,
		"Barney Enemy Draw"
	}
};

Task_t	tlBaFaceTarget[] =
{
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_FACE_TARGET,			(float)0		},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_CHASE },
};

Schedule_t	slBaFaceTarget[] =
{
	{
		tlBaFaceTarget,
		ARRAYSIZE ( tlBaFaceTarget ),
		bits_COND_CLIENT_PUSH	|
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND |
		bits_COND_PROVOKED,
		bits_SOUND_DANGER,
		"FaceTarget"
	},
};


Task_t	tlIdleBaStand[] =
{
	{ TASK_STOP_MOVING,			0				},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_WAIT,				(float)2		}, // repick IDLESTAND every two seconds.
	{ TASK_TLK_HEADRESET,		(float)0		}, // reset head position
};

Schedule_t	slIdleBaStand[] =
{
	{ 
		tlIdleBaStand,
		ARRAYSIZE ( tlIdleBaStand ), 
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND	|
		bits_COND_SMELL			|
		bits_COND_PROVOKED,

		bits_SOUND_COMBAT		|// sound flags - change these, and you'll break the talking code.
		//bits_SOUND_PLAYER		|
		//bits_SOUND_WORLD		|
		
		bits_SOUND_DANGER		|
		bits_SOUND_MEAT			|// scents
		bits_SOUND_CARCASS		|
		bits_SOUND_GARBAGE,
		"IdleStand"
	},
};

//=========================================================
// Zombie Edition: take cover and reload
//=========================================================
Task_t	tlBarneyHideReload[] =
{
	{ TASK_STOP_MOVING,				(float)0					},
	{ TASK_SET_FAIL_SCHEDULE,		(float)SCHED_RELOAD			},
	{ TASK_FIND_COVER_FROM_ENEMY,	(float)0					},
	{ TASK_RUN_PATH,				(float)0					},
	{ TASK_WAIT_FOR_MOVEMENT,		(float)0					},
	{ TASK_REMEMBER,				(float)bits_MEMORY_INCOVER	},
	{ TASK_FACE_ENEMY,				(float)0					},
	{ TASK_PLAY_SEQUENCE,			(float)ACT_RELOAD			},
};

Schedule_t slBarneyHideReload[] =
{
	{
		tlBarneyHideReload,
		ARRAYSIZE ( tlBarneyHideReload ),
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND,

		bits_SOUND_DANGER,
		"BarneyHideReload"
	}
};

DEFINE_CUSTOM_SCHEDULES( CBarney )
{
	slBaFollow,
	slBarneyEnemyDraw,
	slBaFaceTarget,
	slIdleBaStand,
	slBarneyHideReload,
};


IMPLEMENT_CUSTOM_SCHEDULES( CBarney, CTalkMonster );

//=========================================================
// Zombie Edition: SetActivity - picks the sequence for the
// weapon in hand
//=========================================================
void CBarney :: SetActivity ( Activity NewActivity )
{
	int	iSequence = ACTIVITY_NOT_AVAILABLE;
	void *pmodel = GET_MODEL_PTR( ENT(pev) );

	switch ( NewActivity)
	{
	case ACT_RANGE_ATTACK1:
		if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_shoot" );
		}
		else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_shoot" );
		}
		else
		{
			iSequence = LookupActivity( NewActivity );
		}
		break;
	case ACT_MELEE_ATTACK1:
		if ( (m_hEnemy != NULL && m_hEnemy->IsPlayer() && m_hEnemy->pev->view_ofs[2] == 1) ||
			(!m_hEnemy->IsPlayer() && m_hEnemy->pev->view_ofs[2] <= 40) )
		{
			iSequence = LookupSequence( "headcrab_facepunch" );
		}
		else if ( GetBodygroup( BARNEY_GUN_GROUP ) == BARNEY_BODY_GUNGONE )
		{
			iSequence = LookupSequence( "fist_melee" );
		}
		else if ( pev->weapons != BARNEY_WEAPON_M16 && pev->weapons != BARNEY_WEAPON_SPAS12 )
		{
			if ( pev->weapons == BARNEY_WEAPON_BERETTA )
				iSequence = LookupSequence( "beretta_melee" );
		}
		else
		{
			iSequence = LookupSequence( "m16_shotgun_melee" );
		}
		break;
	case ACT_IDLE:
		if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_idle" );
		}
		else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_idle" );
		}
		else if ( m_MonsterState == MONSTERSTATE_COMBAT && pev->weapons == BARNEY_WEAPON_BERETTA )
		{
			iSequence = LookupSequence( "beretta_idle" );
		}
		else
		{
			iSequence = LookupActivity( ACT_IDLE );
		}

		if ( m_iUnknown364 )
		{
			// arrived at the weapon
			m_iUnknown364 = 0;
			PickupWeapon();
		}
		break;
	case ACT_RELOAD:
		if ( ClipNum == 0 )
		{
			Reload();
		}
		else if ( pev->weapons == BARNEY_WEAPON_BERETTA )
		{
			iSequence = LookupActivity( NewActivity );
		}
		else if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_reload" );
		}
		else
		{
			iSequence = LookupSequence( "spas12_reload" );
		}
		break;
	case ACT_SIGNAL3:
		iSequence = LookupActivity( ACT_IDLE );
		break;
	case ACT_WALK:
		if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_walk" );
		}
		else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_walk" );
		}
		else if ( m_MonsterState == MONSTERSTATE_COMBAT && pev->weapons == BARNEY_WEAPON_BERETTA )
		{
			iSequence = LookupSequence( "beretta_walk" );
		}
		else
		{
			iSequence = LookupActivity( ACT_IDLE );
		}
		// no break in the retail code
	case ACT_RUN:
		if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_run" );
		}
		else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_run" );
		}
		else if ( m_MonsterState == MONSTERSTATE_COMBAT && pev->weapons == BARNEY_WEAPON_BERETTA )
		{
			iSequence = LookupSequence( "beretta_run" );
		}
		else
		{
			iSequence = LookupActivity( ACT_IDLE );
		}
		// no break in the retail code
	default:
		iSequence = LookupActivity( NewActivity );
		break;
	}

	m_Activity = NewActivity; // Go ahead and set this so it doesn't keep trying when the anim is not present

	// Set to the desired anim, or default anim if the desired is not present
	if ( iSequence > ACTIVITY_NOT_AVAILABLE )
	{
		if ( pev->sequence != iSequence || !m_fSequenceLoops )
		{
			pev->frame = 0;
		}

		pev->sequence		= iSequence;	// Set to the reset anim (if it's there)
		ResetSequenceInfo( );
		SetYawSpeed();
	}
	else
	{
		// Not available try to get default anim
		pev->sequence		= 0;	// Set to the reset anim (if it's there)
	}
}

//=========================================================
// Zombie Edition: weapon handling
//=========================================================
void CBarney :: Reload( void )
{
	m_cAmmoLoaded = m_cClipSize;
	if ( !FBitSet( pev->spawnflags, SF_MONSTER_GAG ) )
		ClipNum--;
	ClearConditions( bits_COND_NO_AMMO_LOADED );
}

CBaseEntity *CBarney :: Kick( void )
{
	TraceResult tr;

	UTIL_MakeVectors( pev->angles );
	Vector vecStart = pev->origin;
	vecStart.z += pev->size.z * 0.5;
	Vector vecEnd = vecStart + (gpGlobals->v_forward * 64);

	UTIL_TraceHull( vecStart, vecEnd, dont_ignore_monsters, head_hull, ENT(pev), &tr );

	if ( tr.pHit )
	{
		CBaseEntity *pEntity = CBaseEntity::Instance( tr.pHit );

		if ( pEntity->IsPlayer() || pEntity->Unknown0b4() )
		{
			if ( pEntity->IsPlayer() && !pEntity->IsHeadCrabNow )
				return pEntity;

			UTIL_MakeVectors( pev->angles );
			pEntity->pev->punchangle.x = 15;
			pEntity->pev->velocity = pEntity->pev->velocity + gpGlobals->v_forward * 400 + gpGlobals->v_up * 200;
		}
		return pEntity;
	}

	return NULL;
}

void CBarney :: CheckAmmo ( void )
{
	if ( m_cAmmoLoaded <= 0 )
	{
		SetConditions(bits_COND_NO_AMMO_LOADED);
	}
}

void CBarney :: DropGun( void )
{
	if ( ClipNum == -1 )
	{
		Vector	vecGunPos;
		Vector	vecGunAngles;

		GetAttachment( 0, vecGunPos, vecGunAngles );
		SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_GUNGONE );

		if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			DropItem( "misc_shotgun_empty", vecGunPos, vecGunAngles );
		}
		else if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			DropItem( "misc_mp5_empty", vecGunPos, vecGunAngles );
		}
		else
		{
			DropItem( "misc_9mmhandgun_empty", vecGunPos, vecGunAngles );
		}

		pev->weapons = 0;
		GetAttachment( 0, vecGunPos, vecGunAngles );
		FindWeapon();
		ClipNum = -2;
	}
}

void CBarney :: FindWeapon( void )
{
	Vector vecWeapon;
	CBaseEntity *pList[100];
	Vector delta( 1024, 1024, 1024 );

	vecWeapon = Vector( 0, 0, 0 );

	int count = UTIL_EntitiesInBox( pList, 100, pev->origin - delta, pev->origin + delta, FL_ONGROUND );

	for ( int i = 0; i < count; i++ )
	{
		CBaseEntity *pEntity = pList[i];

		if ( pEntity )
		{
			if ( FClassnameIs( pEntity->pev, "weapon_9mmAR" ) || FClassnameIs( pEntity->pev, "weapon_shotgun" ) || FClassnameIs( pEntity->pev, "weapon_9mmhandgun" ) )
			{
				Vector vecDir = pEntity->pev->origin - pev->origin;
				vecDir = vecDir.Normalize();
				Vector vecDest = pEntity->pev->origin - vecDir * 72;

				if ( pev->origin.z - vecDest.z < pev->size.z - 10 )
				{
					vecDest.z = pev->origin.z;

					if ( BuildRoute( vecDest, bits_MF_TO_LOCATION, NULL ) )
					{
						vecWeapon = vecDest;
						m_hWeapon = pEntity;
						MoveToWeapon( vecWeapon );
						return;
					}
				}
				else
					return;
			}
		}
	}

	GetScheduleOfType( 21 );
}

void CBarney :: MoveToWeapon( Vector vecWeapon )
{

	if ( vecWeapon )
	{
		MoveToLocation( ACT_RUN, 0, vecWeapon );
		m_iUnknown364 = 1;
	}
	else
	{
	}
}

void CBarney :: PickupWeapon( void )
{
	if ( m_hWeapon != NULL )
	{
		Vector vecTarget = m_hWeapon->pev->origin;
#ifndef HLZE_NO_SIC
		Vector vecSrc = ( pev ? pev : pev )->origin;	// sic: a stand-in; through ?: the address of pev->origin is not
																// kept in a register, and VC6 reads the components at pev + 8 as retail does
#else
		Vector vecSrc = pev->origin;
#endif

		if ( (vecTarget - vecSrc).Length() <= 6 )
		{
			CBaseEntity *pWeapon = m_hWeapon;

			if ( FClassnameIs( pWeapon->pev, "weapon_9mmAR" ) )
			{
				pev->weapons = BARNEY_WEAPON_M16;
				SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_M16 );
				m_cClipSize = 30;
			}
			else if ( FClassnameIs( pWeapon->pev, "weapon_9mmhandgun" ) )
			{
				pev->weapons = BARNEY_WEAPON_BERETTA;
				SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_GUNDRAWN );
				m_cClipSize = 17;
			}
			else if ( FClassnameIs( pWeapon->pev, "weapon_shotgun" ) )
			{
				pev->weapons = BARNEY_WEAPON_SPAS12;
				SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_SPAS12 );
				m_cClipSize = 8;
			}

			m_cAmmoLoaded = m_cClipSize;
			ClipNum = 0;
			UTIL_Remove( pWeapon );
			PickupAmmo();
			GetScheduleOfType( 15 );
		}
	}
}

void CBarney :: PickupAmmo( void )
{
	CBaseEntity *pList[100];
	Vector delta( 64, 64, 64 );

	int count = UTIL_EntitiesInBox( pList, 100, pev->origin - delta, pev->origin + delta, FL_ONGROUND );

	for ( int i = 0; i < count; i++ )
	{
		CBaseEntity *pEntity = pList[i];

		if ( pEntity )
		{
			if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
			{
				if ( !FClassnameIs( pEntity->pev, "ammo_buckshot" ) )
					continue;
			}
			else if ( pev->weapons == BARNEY_WEAPON_M16 )
			{
				if ( !FClassnameIs( pEntity->pev, "ammo_9mmbox" ) || !FClassnameIs( pEntity->pev, "ammo_mp5clip" ) )
					continue;
			}
			else if ( pev->weapons == BARNEY_WEAPON_BERETTA )
			{
				if ( !FClassnameIs( pEntity->pev, "ammo_9mmbox" ) || !FClassnameIs( pEntity->pev, "ammo_9mmclip" ) )
					continue;
			}

			ClipNum++;
			UTIL_Remove( pEntity );
		}
	}
}

BOOL CBarney :: CheckMeleeAttack1 ( float flDot, float flDist )
{
	CBaseMonster *pEnemy;

	if ( m_hEnemy != NULL )
	{
		pEnemy = m_hEnemy->MyMonsterPointer();

		if ( !pEnemy )
		{
			return FALSE;
		}
	}

	if ( flDist <= 64 && flDot >= 0.7	&&
		 pEnemy->Classify() != CLASS_ALIEN_BIOWEAPON &&
		 pEnemy->Classify() != CLASS_PLAYER_BIOWEAPON )
	{
		return TRUE;
	}
	return FALSE;
}

// not called anywhere in the retail DLL
BOOL CBarney :: CheckShot( void )
{
	TraceResult tr;

	Vector shootOrigin = pev->origin + Vector( 0, 0, 55 );
	CBaseEntity *pEnemy = m_hEnemy;
	Vector shootTarget = ( (pEnemy->BodyTarget( shootOrigin ) - pEnemy->pev->origin) + m_vecEnemyLKP );
	UTIL_TraceLine( shootOrigin, shootTarget, dont_ignore_monsters, ENT(pev), &tr );
	m_checkAttackTime = gpGlobals->time + 1;
	if ( tr.flFraction != 1.0 && (tr.pHit == NULL || CBaseEntity::Instance(tr.pHit) == m_hEnemy) )
		return TRUE;
	return FALSE;
}

void CBarney :: Shoot ( void )
{
	if (m_hEnemy == NULL)
	{
		return;
	}

	Vector vecShootOrigin, vecShootAngles;
	GetAttachment( 2, vecShootOrigin, vecShootAngles );
	Vector vecShootDir = ShootAtEnemy( vecShootOrigin );

	UTIL_MakeVectors ( pev->angles );

	// sic: 1.00 works out a shell velocity here, but fires nothing
	Vector	vecShellVelocity = gpGlobals->v_right * RANDOM_FLOAT(40,90) + gpGlobals->v_up * RANDOM_FLOAT(75,200) + gpGlobals->v_forward * RANDOM_FLOAT(-40, 40);

	pev->effects |= EF_MUZZLEFLASH;

	m_cAmmoLoaded--;// take away a bullet!

	Vector angDir = UTIL_VecToAngles( ShootAtEnemy( vecShootOrigin ) );
	SetBlending( 0, -angDir.x );
}

//=========================================================
// Use - Zombie Edition: a player with claws feeds on the body
//=========================================================
void CBarney :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{
	if ( !pActivator )
	{
		return;
	}

	if ( !pActivator->IsPlayer() )
	{
		return;
	}

	if ( m_MonsterState != MONSTERSTATE_DEAD )
	{
		return;
	}

	CBasePlayer *pPlayer = (CBasePlayer *)pActivator;

	if ( (pActivator->pev->weapons & (1<<30)) && !pActivator->IsHeadCrabNow && pPlayer->GetClaws() )
	{
		if ( m_iFood <= 0 )
		{
			CGib::SpawnRandomGibs( pev, RANDOM_LONG( 1, 5 ), 1 );
			UTIL_Remove( this );
			return;
		}

		if ( m_flAnimTime <= gpGlobals->time )
		{
			MESSAGE_BEGIN( MSG_ONE, SVC_WEAPONANIM, NULL, pActivator->pev );
				WRITE_BYTE( 11 );
				WRITE_BYTE( pPlayer->GetZombieClass() );
			MESSAGE_END();

			m_flAnimTime = gpGlobals->time + 2;
			m_flNextCharge = gpGlobals->time + 0.54;
			m_flSoundTime = gpGlobals->time + 0.54;
		}

		if ( m_flSoundTime <= gpGlobals->time )
		{
			int iSound = RANDOM_LONG( 0, 2 );

			if ( iSound == 0 )
				EMIT_SOUND( ENT(pev), CHAN_STATIC, "bullchicken/bc_bite1.wav", 1, ATTN_NORM );
			else if ( iSound == 1 )
				EMIT_SOUND( ENT(pev), CHAN_STATIC, "bullchicken/bc_bite2.wav", 1, ATTN_NORM );
			else
				EMIT_SOUND( ENT(pev), CHAN_STATIC, "bullchicken/bc_bite3.wav", 1, ATTN_NORM );


			m_flSoundTime = gpGlobals->time + 1;
		}

		if ( m_flNextCharge < gpGlobals->time )
		{
			if ( pPlayer->GetUpgrade( 1 ) )
				pActivator->pev->armorvalue += 1;

			pActivator->pev->armorvalue += 2;
			pActivator->TakeHealth( 2, DMG_GENERIC );

			if ( RANDOM_LONG( 0, 1 ) == 1 )
				pPlayer->SetExperience( pPlayer->GetExperience() + 1 );

			m_iFood -= 2;
			m_flNextCharge = gpGlobals->time + 0.333;
		}
	}
}

void CBarney :: StartTask( Task_t *pTask )
{
	CTalkMonster::StartTask( pTask );	
}

void CBarney :: RunTask( Task_t *pTask )
{
	switch ( pTask->iTask )
	{
	case TASK_RANGE_ATTACK1:
		if (m_hEnemy != NULL && (m_hEnemy->IsPlayer()))
		{
			pev->framerate = 1.5;
		}
		CTalkMonster::RunTask( pTask );
		break;
	default:
		CTalkMonster::RunTask( pTask );
		break;
	}
}




//=========================================================
// ISoundMask - returns a bit mask indicating which types
// of sounds this monster regards. 
//=========================================================
int CBarney :: ISoundMask ( void) 
{
	return	bits_SOUND_WORLD	|
			bits_SOUND_COMBAT	|
			bits_SOUND_CARCASS	|
			bits_SOUND_MEAT		|
			bits_SOUND_GARBAGE	|
			bits_SOUND_DANGER	|
			bits_SOUND_PLAYER;
}

//=========================================================
// Classify - indicates this monster's place in the 
// relationship table.
//=========================================================
int	CBarney :: Classify ( void )
{
	return	CLASS_PLAYER_ALLY;
}

//=========================================================
// ALertSound - barney says "Freeze!"
//=========================================================
void CBarney :: AlertSound( void )
{
	if ( m_hEnemy != NULL )
	{
		if ( FOkToSpeak() )
		{
			PlaySentence( "BA_ATTACK", RANDOM_FLOAT(2.8, 3.2), VOL_NORM, ATTN_IDLE );
		}
	}

}
//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CBarney :: SetYawSpeed ( void )
{
	int ys;

	ys = 0;

	switch ( m_Activity )
	{
	case ACT_IDLE:		
		ys = 70;
		break;
	case ACT_WALK:
		ys = 70;
		break;
	case ACT_RUN:
		ys = 90;
		break;
	default:
		ys = 70;
		break;
	}

	pev->yaw_speed = ys;
}


//=========================================================
// CheckRangeAttack1
//=========================================================
BOOL CBarney :: CheckRangeAttack1 ( float flDot, float flDist )
{
	if ( ClipNum >= 0 && flDist <= 1024 && flDot >= 0.5 && flDist >= 64 )
	{
		if ( gpGlobals->time > m_checkAttackTime )
		{
			TraceResult tr;
			
			Vector shootOrigin = pev->origin + Vector( 0, 0, 55 );
			CBaseEntity *pEnemy = m_hEnemy;
			Vector shootTarget = ( (pEnemy->BodyTarget( shootOrigin ) - pEnemy->pev->origin) + m_vecEnemyLKP );
			UTIL_TraceLine( shootOrigin, shootTarget, dont_ignore_monsters, ENT(pev), &tr );
			m_checkAttackTime = gpGlobals->time + 1;
			if ( tr.flFraction == 1.0 || (tr.pHit != NULL && CBaseEntity::Instance(tr.pHit) == pEnemy) )
				m_lastAttackCheck = TRUE;
			else
				m_lastAttackCheck = FALSE;
			m_checkAttackTime = gpGlobals->time + 1.5;
		}
		return m_lastAttackCheck;
	}
	return FALSE;
}


//=========================================================
// BarneyFirePistol - shoots one round from the pistol at
// the enemy barney is facing.
//=========================================================
void CBarney :: BarneyFirePistol ( void )
{
	Vector vecShootOrigin;

	UTIL_MakeVectors(pev->angles);
	vecShootOrigin = pev->origin + Vector( 0, 0, 55 );
	Vector vecShootDir = ShootAtEnemy( vecShootOrigin );

	Vector angDir = UTIL_VecToAngles( vecShootDir );
	SetBlending( 0, angDir.x );
	pev->effects = EF_MUZZLEFLASH;

	FireBullets(1, vecShootOrigin, vecShootDir, VECTOR_CONE_9DEGREES, 1024, BULLET_MONSTER_9MM );
	
	int pitchShift = RANDOM_LONG( 0, 20 );
	
	// Only shift about half the time
	if ( pitchShift > 10 )
		pitchShift = 0;
	else
		pitchShift -= 5;
	EMIT_SOUND_DYN( ENT(pev), CHAN_WEAPON, "barney/ba_attack2.wav", 1, ATTN_NORM, 0, 100 + pitchShift );

	CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 384, 0.3 );

	// UNDONE: Reload?
	m_cAmmoLoaded--;// take away a bullet!
}
		
void CBarney :: Shotgun ( void )
{
	if (m_hEnemy == NULL)
	{
		return;
	}

	Vector vecShootOrigin;	// sic: never set
	Vector vecShootDir = ShootAtEnemy( vecShootOrigin );

	UTIL_MakeVectors ( pev->angles );

	FireBullets(gSkillData.hgruntShotgunPellets, vecShootOrigin, vecShootDir, VECTOR_CONE_15DEGREES, 2048, BULLET_PLAYER_BUCKSHOT, 0 );

	pev->effects |= EF_MUZZLEFLASH;

	m_cAmmoLoaded--;// take away a bullet!

	Vector angDir = UTIL_VecToAngles( vecShootDir );
	SetBlending( 0, -angDir.x );
}


// the shell flies out later, at its own animation event
void CBarney :: EjectShells( void )
{
	Vector vecShootOrigin, vecShootAngles;
	Vector	vecShellVelocity = gpGlobals->v_right * RANDOM_FLOAT(40,90) + gpGlobals->v_up * RANDOM_FLOAT(75,200) + gpGlobals->v_forward * RANDOM_FLOAT(-40, 40);

	if ( pev->weapons == BARNEY_WEAPON_BERETTA )
	{
		GetAttachment( 1, vecShootOrigin, vecShootAngles );
		EjectBrass ( vecShootOrigin, vecShellVelocity, pev->angles.y, m_iBrassShell, TE_BOUNCE_SHELL);
	}
	else if ( pev->weapons == BARNEY_WEAPON_M16 )
	{
		GetAttachment( 3, vecShootOrigin, vecShootAngles );
		EjectBrass ( vecShootOrigin, vecShellVelocity, pev->angles.y, m_iBrassShell, TE_BOUNCE_SHELL);
	}
	else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
	{
		GetAttachment( 3, vecShootOrigin, vecShootAngles );
		EjectBrass ( vecShootOrigin, vecShellVelocity, pev->angles.y, m_iShotgunShell, TE_BOUNCE_SHELL);
	}
}

//=========================================================
// HandleAnimEvent - catches the monster-specific messages
// that occur when tagged animation frames are played.
//
// Returns number of events handled, 0 if none.
//=========================================================
void CBarney :: HandleAnimEvent( MonsterEvent_t *pEvent )
{
	switch( pEvent->event )
	{
	case BARNEY_AE_SHOOT:
		if ( pev->weapons == BARNEY_WEAPON_BERETTA )
		{
			BarneyFirePistol();
		}
		else if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			Shoot();

			if ( RANDOM_LONG(0,1) )
			{
				EMIT_SOUND( ENT(pev), CHAN_WEAPON, "hgrunt/gr_mgun1.wav", 1, ATTN_NORM );
			}
			else
			{
				EMIT_SOUND( ENT(pev), CHAN_WEAPON, "hgrunt/gr_mgun2.wav", 1, ATTN_NORM );
			}
		}
		else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			Shotgun();
			EMIT_SOUND( ENT(pev), CHAN_WEAPON, "weapons/sbarrel1.wav", 1, ATTN_NORM );
		}
		else
		{
			ALERT( at_console, "ERROR: ...wtf? No weapon and firing! (barney)\n" );
		}
		break;

	case BARNEY_AE_EJECT:
		EjectShells();
		break;

	case BARNEY_AE_DRAW:
		// barney's bodygroup switches here so he can pull gun from holster
		SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_GUNDRAWN );
		m_fGunDrawn = TRUE;
		break;

	case BARNEY_AE_HOLSTER:
		// change bodygroup to replace gun in holster
		SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_GUNHOLSTERED );
		m_fGunDrawn = FALSE;
		break;

	case BARNEY_AE_RELOAD:
		EMIT_SOUND( ENT(pev), CHAN_WEAPON, "hgrunt/gr_reload1.wav", 1, ATTN_NORM );
		Reload();
		break;

	case BARNEY_AE_KICK:
	{
		CBaseEntity *pHurt = Kick();

		if ( pHurt )
		{
			pHurt->TakeDamage( pev, pev, gSkillData.hgruntDmgKick - 1, DMG_CLUB );
		}
	}
	break;

	default:
		CTalkMonster::HandleAnimEvent( pEvent );
	}
}

//=========================================================
// Spawn
//=========================================================
void CBarney :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/barney.mdl");
	UTIL_SetSize(pev, VEC_HUMAN_HULL_MIN, VEC_HUMAN_HULL_MAX);

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_bloodColor		= BLOOD_COLOR_RED;
	pev->health			= gSkillData.barneyHealth;
	pev->view_ofs		= Vector ( 0, 0, 50 );// position of the eyes relative to monster's origin.
	// Zombie Edition
	m_flFieldOfView		= VIEW_FIELD_WIDE; // NOTE: we need a wide field of view so npc will notice player and say hello
	m_MonsterState		= MONSTERSTATE_NONE;

	pev->body			= 0; // gun in holster
	m_fGunDrawn			= FALSE;

	m_afCapability		= bits_CAP_HEAR | bits_CAP_TURN_HEAD | bits_CAP_DOORS_GROUP;

	m_flNextCharge = gpGlobals->time;
	m_iFood = 24;

	// head: white or black (the FGD calls this key "Skin")
	if ( pev->skin == -1 )
	{
		SetBodygroup( BARNEY_HEAD_GROUP, BARNEY_HEAD_WHITE );

		if ( RANDOM_LONG( 0, 2 ) == 2 )
			SetBodygroup( BARNEY_HEAD_GROUP, BARNEY_HEAD_BLACK );
	}
	else if ( pev->skin == 1 )
	{
		SetBodygroup( BARNEY_HEAD_GROUP, BARNEY_HEAD_BLACK );
	}
	else
	{
		SetBodygroup( BARNEY_HEAD_GROUP, BARNEY_HEAD_WHITE );
	}

	if ( pev->weapons == -1 )
	{
		pev->weapons = BARNEY_WEAPON_BERETTA;
		m_cClipSize = 17;
	}
	else if ( pev->weapons == BARNEY_WEAPON_M16 )
	{
		SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_M16 );
		m_cClipSize = 30;
	}
	else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
	{
		SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_SPAS12 );
		m_cClipSize = 8;
	}

	ClipNum = RANDOM_LONG( 1, 3 );
	m_cAmmoLoaded = m_cClipSize;
	m_iUnknown370 = 1;

	MonsterInit();
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CBarney :: Precache()
{
	PRECACHE_SOUND( "bullchicken/bc_bite1.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite2.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite3.wav" );

	PRECACHE_MODEL("models/barney.mdl");
	PRECACHE_MODEL("models/barney_helmet.mdl");

	PRECACHE_SOUND("barney/ba_attack1.wav" );
	PRECACHE_SOUND("barney/ba_attack2.wav" );

	PRECACHE_SOUND("barney/ba_pain1.wav");
	PRECACHE_SOUND("barney/ba_pain2.wav");
	PRECACHE_SOUND("barney/ba_pain3.wav");

	PRECACHE_SOUND("barney/ba_die1.wav");
	PRECACHE_SOUND("barney/ba_die2.wav");
	PRECACHE_SOUND("barney/ba_die3.wav");

	PRECACHE_SOUND("hgrunt/gr_reload1.wav");
	PRECACHE_SOUND("hgrunt/gr_mgun1.wav");
	PRECACHE_SOUND("hgrunt/gr_mgun2.wav");
	PRECACHE_SOUND("weapons/sbarrel1.wav");

	m_iBrassShell = PRECACHE_MODEL("models/shell.mdl");
	m_iShotgunShell = PRECACHE_MODEL("models/shotgunshell.mdl");
	
	// every new barney must call this, otherwise
	// when a level is loaded, nobody will talk (time is reset to 0)
	TalkInit();
	CTalkMonster::Precache();
}	

// Init talk data
void CBarney :: TalkInit()
{
	
	CTalkMonster::TalkInit();

	// scientists speach group names (group names are in sentences.txt)

	m_szGrp[TLK_ANSWER]  =	"BA_ANSWER";
	m_szGrp[TLK_QUESTION] =	"BA_QUESTION";
	m_szGrp[TLK_IDLE] =		"BA_IDLE";
	m_szGrp[TLK_STARE] =		"BA_STARE";
	m_szGrp[TLK_USE] =		"BA_OK";
	m_szGrp[TLK_UNUSE] =	"BA_WAIT";
	m_szGrp[TLK_STOP] =		"BA_STOP";

	m_szGrp[TLK_NOSHOOT] =	"BA_SCARED";
	m_szGrp[TLK_HELLO] =	"BA_HELLO";

	m_szGrp[TLK_PLHURT1] =	"!BA_CUREA";
	m_szGrp[TLK_PLHURT2] =	"!BA_CUREB"; 
	m_szGrp[TLK_PLHURT3] =	"!BA_CUREC";

	m_szGrp[TLK_PHELLO] =	NULL;	//"BA_PHELLO";		// UNDONE
	m_szGrp[TLK_PIDLE] =	NULL;	//"BA_PIDLE";			// UNDONE
	m_szGrp[TLK_PQUESTION] = "BA_PQUEST";		// UNDONE

	m_szGrp[TLK_SMELL] =	"BA_SMELL";
	
	m_szGrp[TLK_WOUND] =	"BA_WOUND";
	m_szGrp[TLK_MORTAL] =	"BA_MORTAL";

	// get voice for head - just one barney voice for now
	m_voicePitch = 100;
}


static BOOL IsFacing( entvars_t *pevTest, const Vector &reference )
{
	Vector vecDir = (reference - pevTest->origin);
	vecDir.z = 0;
	vecDir = vecDir.Normalize();
	Vector forward, angle;
	angle = pevTest->v_angle;
	angle.x = 0;
	UTIL_MakeVectorsPrivate( angle, forward, NULL, NULL );
	// He's facing me, he meant it
	if ( DotProduct( forward, vecDir ) > 0.96 )	// +/- 15 degrees or so
	{
		return TRUE;
	}
	return FALSE;
}


#ifndef HLZE_NO_SIC
// sic: a stand-in for text retail's barney.cpp had before TakeDamage (name and
// body ours; nothing uses it). The unused inline compiles to nothing; its IL
// moves the cursor past CTalkMonster::FriendNumber, which retail emits between
// TalkInit and TakeDamage when barney.cpp builds its own .pch (400 or more
// blocks; fewer leave it after IsFacing, DeathSound or TraceAttack).
inline void HLZE_BarneyStandIn( void ){ { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } { } }
#endif

int CBarney :: TakeDamage( entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage, int bitsDamageType)
{
	// make sure friends talk about it if player hurts talkmonsters...
	int ret = CTalkMonster::TakeDamage(pevInflictor, pevAttacker, flDamage, bitsDamageType);
	if ( !IsAlive() || pev->deadflag == DEAD_DYING )
		return ret;

	if ( m_MonsterState != MONSTERSTATE_PRONE && (pevAttacker->flags & FL_CLIENT) )
	{
		m_flPlayerDamage += flDamage;

		// This is a heurstic to determine if the player intended to harm me
		// If I have an enemy, we can't establish intent (may just be crossfire)
		if ( m_hEnemy == NULL )
		{
			// If the player was facing directly at me, or I'm already suspicious, get mad
			if ( (m_afMemory & bits_MEMORY_SUSPICIOUS) || IsFacing( pevAttacker, pev->origin ) )
			{
				// Alright, now I'm pissed!
				PlaySentence( "BA_MAD", 4, VOL_NORM, ATTN_NORM );

				Remember( bits_MEMORY_PROVOKED );
				StopFollowing( TRUE );
			}
			else
			{
				// Hey, be careful with that
				PlaySentence( "BA_SHOT", 4, VOL_NORM, ATTN_NORM );
				Remember( bits_MEMORY_SUSPICIOUS );
			}
		}
		else if ( !(m_hEnemy->IsPlayer()) && pev->deadflag == DEAD_NO )
		{
			PlaySentence( "BA_SHOT", 4, VOL_NORM, ATTN_NORM );
		}
	}

	return ret;
}

	
//=========================================================
// PainSound
//=========================================================
void CBarney :: PainSound ( void )
{
	if (gpGlobals->time < m_painTime)
		return;
	
	m_painTime = gpGlobals->time + RANDOM_FLOAT(0.5, 0.75);

	switch (RANDOM_LONG(0,2))
	{
	case 0: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barney/ba_pain1.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 1: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barney/ba_pain2.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 2: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barney/ba_pain3.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	}
}

//=========================================================
// DeathSound 
//=========================================================
void CBarney :: DeathSound ( void )
{
	switch (RANDOM_LONG(0,2))
	{
	case 0: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barney/ba_die1.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 1: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barney/ba_die2.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 2: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "barney/ba_die3.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	}
}


void CBarney::TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType)
{
	switch( ptr->iHitgroup)
	{
	case 10:
		if (bitsDamageType & (DMG_BULLET | DMG_SLASH | DMG_CLUB))
		{
			// Zombie Edition: upgrade 5 gets through the armor
			if ( !(pevAttacker->flags & FL_CLIENT) || !((CBasePlayer *)CBaseEntity::Instance( pevAttacker ))->GetUpgrade( 5 ) )
				flDamage -= 20;
		}
		if (flDamage <= 0)
		{
			UTIL_Ricochet( ptr->vecEndPos, 1.0 );
			flDamage = 0.01;
		}
		// always a head shot
		ptr->iHitgroup = HITGROUP_HEAD;
		break;
	case HITGROUP_CHEST:
	case HITGROUP_STOMACH:
		if (bitsDamageType & (DMG_BULLET | DMG_SLASH | DMG_CLUB | DMG_BLAST))
		{
			if ( !(pevAttacker->flags & FL_CLIENT) || !((CBasePlayer *)CBaseEntity::Instance( pevAttacker ))->GetUpgrade( 5 ) )
				flDamage = flDamage / 2;
		}
		ptr->iHitgroup = HITGROUP_CHEST;
		break;
	}

	CTalkMonster::TraceAttack( pevAttacker, flDamage, vecDir, ptr, bitsDamageType );
}


void CBarney::Killed( entvars_t *pevAttacker, int iGib )
{
	if ( GetBodygroup( BARNEY_GUN_GROUP ) != BARNEY_BODY_GUNGONE )
	{// drop the gun!
		Vector vecGunPos;
		Vector vecGunAngles;

		SetBodygroup( BARNEY_GUN_GROUP, BARNEY_BODY_GUNGONE );

		GetAttachment( 0, vecGunPos, vecGunAngles );

		if ( pev->weapons == BARNEY_WEAPON_BERETTA )
		{
			DropItem( "weapon_9mmhandgun", vecGunPos, vecGunAngles );
		}
		else if ( pev->weapons == BARNEY_WEAPON_M16 )
		{
			DropItem( "weapon_9mmAR", vecGunPos, vecGunAngles );
		}
		else if ( pev->weapons == BARNEY_WEAPON_SPAS12 )
		{
			DropItem( "weapon_shotgun", vecGunPos, vecGunAngles );
		}
	}

	CTalkMonster::Killed( pevAttacker, iGib );
}

//=========================================================
// AI Schedules Specific to this monster
//=========================================================

Schedule_t* CBarney :: GetScheduleOfType ( int Type )
{
	Schedule_t *psched;

	switch( Type )
	{
	case SCHED_ARM_WEAPON:
		if ( m_hEnemy != NULL )
		{
			// face enemy, then draw.
			return slBarneyEnemyDraw;
		}
		break;

	// Hook these to make a looping schedule
	case SCHED_TARGET_FACE:
		// call base class default so that barney will talk
		// when 'used' 
		psched = CTalkMonster::GetScheduleOfType(Type);

		if (psched == slIdleStand)
			return slBaFaceTarget;	// override this for different target face behavior
		else
			return psched;

	case SCHED_TARGET_CHASE:
		return slBaFollow;

	case SCHED_BARNEY_COVER_AND_RELOAD:
		return slBarneyHideReload;

	case SCHED_IDLE_STAND:
		// call base class default so that scientist will talk
		// when standing during idle
		psched = CTalkMonster::GetScheduleOfType(Type);

		if (psched == slIdleStand)
		{
			// just look straight ahead.
			return slIdleBaStand;
		}
		else
			return psched;	
	}

	return CTalkMonster::GetScheduleOfType( Type );
}

//=========================================================
// GetSchedule - Decides which type of schedule best suits
// the monster's current state and conditions. Then calls
// monster's member function to get a pointer to a schedule
// of the proper type.
//=========================================================
Schedule_t *CBarney :: GetSchedule ( void )
{
	if ( HasConditions( bits_COND_HEAR_SOUND ) )
	{
		CSound *pSound;
		pSound = PBestSound();

		ASSERT( pSound != NULL );
		if ( pSound && (pSound->m_iType & bits_SOUND_DANGER) )
			return GetScheduleOfType( SCHED_TAKE_COVER_FROM_BEST_SOUND );
	}
	if ( HasConditions( bits_COND_ENEMY_DEAD ) && FOkToSpeak() )
	{
		PlaySentence( "BA_KILL", 4, VOL_NORM, ATTN_NORM );
	}

	switch( m_MonsterState )
	{
	case MONSTERSTATE_COMBAT:
		{
			// Zombie Edition
			if ( ClipNum == -2 )
				FindWeapon();

// dead enemy
			if ( HasConditions( bits_COND_ENEMY_DEAD ) )
			{
				// call base class, all code to handle dead enemies is centralized there.
				return CBaseMonster :: GetSchedule();
			}

			if ( HasConditions( bits_COND_NO_AMMO_LOADED ) && pev->weapons )
				return GetScheduleOfType( SCHED_BARNEY_COVER_AND_RELOAD );

			// always act surprized with a new enemy
			if ( HasConditions( bits_COND_NEW_ENEMY ) && HasConditions( bits_COND_LIGHT_DAMAGE) )
				return GetScheduleOfType( SCHED_SMALL_FLINCH );
				
			// wait for one schedule to draw gun
			if (!m_fGunDrawn && pev->weapons == BARNEY_WEAPON_BERETTA )
				return GetScheduleOfType( SCHED_ARM_WEAPON );

			if ( HasConditions( bits_COND_HEAVY_DAMAGE ) )
				return GetScheduleOfType( SCHED_TAKE_COVER_FROM_ENEMY );
		}
		break;

	case MONSTERSTATE_ALERT:	
	case MONSTERSTATE_IDLE:
		if ( HasConditions(bits_COND_LIGHT_DAMAGE | bits_COND_HEAVY_DAMAGE))
		{
			// flinch if hurt
			return GetScheduleOfType( SCHED_SMALL_FLINCH );
		}

		if ( m_hEnemy == NULL && IsFollowing() )
		{
			if ( !m_hTargetEnt->IsAlive() )
			{
				// UNDONE: Comment about the recently dead player here?
				StopFollowing( FALSE );
				break;
			}
			else
			{
				if ( HasConditions( bits_COND_CLIENT_PUSH ) )
				{
					return GetScheduleOfType( SCHED_MOVE_AWAY_FOLLOW );
				}
				return GetScheduleOfType( SCHED_TARGET_FACE );
			}
		}

		if ( HasConditions( bits_COND_CLIENT_PUSH ) )
		{
			return GetScheduleOfType( SCHED_MOVE_AWAY );
		}

		// Zombie Edition: first think after spawning
		if ( m_iUnknown370 )
		{
			m_iUnknown370 = 0;
			SetActivity( ACT_IDLE );
		}

		// try to say something about smells
		TrySmellTalk();
		break;
	}
	
	return CTalkMonster::GetSchedule();
}

MONSTERSTATE CBarney :: GetIdealState ( void )
{
	return CTalkMonster::GetIdealState();
}



void CBarney::DeclineFollowing( void )
{
	PlaySentence( "BA_POK", 2, VOL_NORM, ATTN_NORM );
}





//=========================================================
// DEAD BARNEY PROP
//
// Designer selects a pose in worldcraft, 0 through num_poses-1
// this value is added to what is selected as the 'first dead pose'
// among the monster's normal animations. All dead poses must
// appear sequentially in the model file. Be sure and set
// the m_iFirstPose properly!
//
//=========================================================
class CDeadBarney : public CBarney
{
public:
	void Spawn( void );
	void Precache( void );
	int	ObjectCaps( void ) { return FCAP_CONTINUOUS_USE; }
	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	int	Save( CSave &save );
	int	Restore( CRestore &restore );
	static TYPEDESCRIPTION m_SaveData[];
	int	Classify ( void ) { return	CLASS_PLAYER_ALLY; }

	void KeyValue( KeyValueData *pkvd );

	// Zombie Edition: feeding on the body
	int		m_iFood;
	float	m_flNextCharge;
	float	m_flSoundTime;
	float	m_flAnimTime;

	int	m_iPose;// which sequence to display	-- temporary, don't need to save
	static char *m_szPoses[3];
};

TYPEDESCRIPTION	CDeadBarney::m_SaveData[] = 
{
	DEFINE_FIELD( CDeadBarney, m_flNextCharge, FIELD_TIME ),
	DEFINE_FIELD( CDeadBarney, m_iFood, FIELD_INTEGER ),
	DEFINE_FIELD( CDeadBarney, m_flSoundTime, FIELD_TIME ),
	DEFINE_FIELD( CDeadBarney, m_flAnimTime, FIELD_TIME ),
};

char *CDeadBarney::m_szPoses[] = { "lying_on_back", "lying_on_side", "lying_on_stomach" };

IMPLEMENT_SAVERESTORE( CDeadBarney, CBaseEntity );

void CDeadBarney :: Precache( void )
{
	PRECACHE_SOUND( "bullchicken/bc_bite1.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite2.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite3.wav" );
}

void CDeadBarney::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "pose"))
	{
		m_iPose = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else 
		CBaseMonster::KeyValue( pkvd );
}

LINK_ENTITY_TO_CLASS( monster_barney_dead, CDeadBarney );

//=========================================================
// ********** DeadBarney SPAWN **********
//=========================================================
void CDeadBarney :: Spawn( )
{
	Precache();
	PRECACHE_MODEL("models/barney.mdl");
	SET_MODEL(ENT(pev), "models/barney.mdl");

	pev->effects		= 0;
	pev->yaw_speed		= 8;
	pev->sequence		= 0;
	m_bloodColor		= BLOOD_COLOR_RED;

	pev->sequence = LookupSequence( m_szPoses[m_iPose] );
	if (pev->sequence == -1)
	{
		ALERT ( at_console, "Dead barney with bad pose\n" );
	}
	// Corpses have less health
	pev->health			= 8;//gSkillData.barneyHealth;

	m_flNextCharge = gpGlobals->time;
	m_iFood = 18;
	MonsterInitDead();
}

//=========================================================
// Use - Zombie Edition: feeding on a placed corpse
//=========================================================
void CDeadBarney :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{
	if ( !pActivator )
	{
		return;
	}

	if ( !pActivator->IsPlayer() )
	{
		return;
	}

	CBasePlayer *pPlayer = (CBasePlayer *)pActivator;

	if ( (pActivator->pev->weapons & (1<<30)) && !pActivator->IsHeadCrabNow && pPlayer->GetClaws() )
	{
		if ( m_iFood <= 0 )
		{
			CGib::SpawnRandomGibs( pev, RANDOM_LONG( 1, 5 ), 1 );
			UTIL_Remove( this );
			return;
		}

		if ( m_flAnimTime <= gpGlobals->time )
		{
			MESSAGE_BEGIN( MSG_ONE, SVC_WEAPONANIM, NULL, pActivator->pev );
				WRITE_BYTE( 11 );
				WRITE_BYTE( pPlayer->GetZombieClass() );
			MESSAGE_END();

			m_flAnimTime = gpGlobals->time + 2;
			m_flNextCharge = gpGlobals->time + 0.54;
			m_flSoundTime = gpGlobals->time + 0.54;
		}

		if ( m_flSoundTime <= gpGlobals->time )
		{
			int iSound = RANDOM_LONG( 0, 2 );

			if ( iSound == 0 )
				EMIT_SOUND( ENT(pev), CHAN_STATIC, "bullchicken/bc_bite1.wav", 1, ATTN_NORM );
			else if ( iSound == 1 )
				EMIT_SOUND( ENT(pev), CHAN_STATIC, "bullchicken/bc_bite2.wav", 1, ATTN_NORM );
			else
				EMIT_SOUND( ENT(pev), CHAN_STATIC, "bullchicken/bc_bite3.wav", 1, ATTN_NORM );


			m_flSoundTime = gpGlobals->time + 1;
		}

		if ( m_flNextCharge < gpGlobals->time )
		{
			if ( pPlayer->GetUpgrade( 1 ) )
				pActivator->pev->armorvalue += 1;

			pActivator->pev->armorvalue += 2;
			pActivator->TakeHealth( 2, DMG_GENERIC );

			if ( RANDOM_LONG( 0, 1 ) == 1 )
			{
				int iExp = pPlayer->GetExperience();
				pPlayer->SetExperience( iExp + 1 );
			}

			m_iFood -= 2;
			m_flNextCharge = gpGlobals->time + 0.333;
		}
	}
}

//=========================================================
// Zombie Edition: a dead barney which rises as a zombie
//=========================================================
class CZombieBarney : public CBaseMonster
{
public:
	void Spawn( void );
	int	Classify( void ) { return CLASS_HUMAN_PASSIVE; }
	void EXPORT Mutate( void );
	void EXPORT CreateBZombie( void );
};

LINK_ENTITY_TO_CLASS( monster_zombie_barney, CZombieBarney );

extern void SpawnHelmetGibs( entvars_t *pevVictim, int cGibs, int human );			// combat.cpp

void CZombieBarney :: Spawn( void )
{
	PRECACHE_MODEL("models/barney.mdl");
	PRECACHE_MODEL("models/barney_helmet.mdl");

	SET_MODEL(ENT(pev), "models/barney.mdl");
	UTIL_SetSize(pev, VEC_HUMAN_HULL_MIN, VEC_HUMAN_HULL_MAX);

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_MonsterState		= MONSTERSTATE_NONE;
	pev->effects		= 0;
	pev->sequence		= 0;
	pev->health			= 8;
	m_bloodColor		= BLOOD_COLOR_RED;
	pev->max_health		= pev->health;
	pev->deadflag		= DEAD_DYING;

	SetBodygroup( BARNEY_HEAD_GROUP, BARNEY_HEAD_CRAB );
	pev->skin = 1;
	SpawnHelmetGibs( pev, 1, 1 );

	SetSequenceByName( "zombify_begin" );

	pev->nextthink = gpGlobals->time + 5;
	SetThink( &CZombieBarney::Mutate );
}

void CZombieBarney :: Mutate( void )
{
	UTIL_SetSize( pev, Vector(-16, -16, 0), Vector(16, 16, 36) );
	SetSequenceByName( "zombify_continues" );

	pev->deadflag		= DEAD_DEAD;
	pev->movetype		= MOVETYPE_NONE;
	m_MonsterState		= MONSTERSTATE_DEAD;

	pev->nextthink = gpGlobals->time + 30;
	SetThink( &CZombieBarney::CreateBZombie );
}

void CZombieBarney :: CreateBZombie( void )
{
	CBaseEntity *pZombie = CBaseEntity::Create( "monster_zombie", pev->origin, pev->angles, edict() );

	pZombie->pev->body = 1;
	pZombie->m_iUnknown018 = 6;
	pZombie->pev->sequence = 19;

	UTIL_Remove( this );
}
