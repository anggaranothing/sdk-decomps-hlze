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
// human scientist (passive lab worker)
//=========================================================

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"talkmonster.h"
#include	"schedule.h"
#include	"defaultai.h"
#include	"scripted.h"
#include	"animation.h"
#include	"soundent.h"
#include	"weapons.h"
#include	"player.h"


#define		NUM_SCIENTIST_HEADS		4 // four heads available for scientist model
enum { HEAD_GLASSES = 0, HEAD_EINSTEIN = 1, HEAD_LUTHER = 2, HEAD_SLICK = 3 };

enum
{
	SCHED_HIDE = LAST_TALKMONSTER_SCHEDULE + 1,
	SCHED_FEAR,
	SCHED_PANIC,
	SCHED_STARTLE,
	SCHED_TARGET_CHASE_SCARED,
	SCHED_TARGET_FACE_SCARED,
	SCHED_SCIENTIST_COVER_AND_RELOAD,
};

enum
{
	TASK_SAY_HEAL = LAST_TALKMONSTER_TASK + 1,
	TASK_HEAL,
	TASK_SAY_FEAR,
	TASK_RUN_PATH_SCARED,
	TASK_SCREAM,
	TASK_RANDOM_SCREAM,
	TASK_MOVE_TO_TARGET_RANGE_SCARED,
};

//=========================================================
// Monster's Anim Events Go Here
//=========================================================
#define		SCIENTIST_AE_HEAL		( 1 )
#define		SCIENTIST_AE_NEEDLEON	( 2 )
#define		SCIENTIST_AE_NEEDLEOFF	( 3 )
// Zombie Edition
#define		SCIENTIST_AE_SHOOT		( 4 )
#define		SCIENTIST_AE_KICK		( 5 )
#define		SCIENTIST_AE_RELOAD		( 6 )
#define		SCIENTIST_AE_EJECT		( 1313 )	// TODO: unconfirmed name

#define		SCIENTIST_WEAPON_BERETTA	1
#define		SCIENTIST_WEAPON_M16		2
#define		SCIENTIST_WEAPON_SPAS12		3

// Zombie Edition: scientist.mdl's weapons bodygroup. Not in pev->weapons order:
// SCIENTIST_WEAPON_M16 shows the m4, SCIENTIST_WEAPON_SPAS12 the spas.
#define		SCIENTIST_GUN_GROUP			3
#define		SCIENTIST_GUN_NONE			0
#define		SCIENTIST_GUN_PISTOL		1
#define		SCIENTIST_GUN_SPAS			2
#define		SCIENTIST_GUN_M4			3

//=======================================================
// Scientist
//=======================================================

class CScientist : public CTalkMonster
{
public:
	void Spawn( void );
	void Precache( void );

	void SetYawSpeed( void );
	int  Classify ( void );
	void HandleAnimEvent( MonsterEvent_t *pEvent );
	void RunTask( Task_t *pTask );
	void StartTask( Task_t *pTask );
	int	IsScientist( void ) { return 1; }
	int	ObjectCaps( void ) { return CTalkMonster :: ObjectCaps() | FCAP_CONTINUOUS_USE; }
	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	int TakeDamage( entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage, int bitsDamageType);
	virtual int FriendNumber( int arrayNumber );
	void SetActivity ( Activity newActivity );
	Activity GetStoppedActivity( void );
	int ISoundMask( void );
	void DeclineFollowing( void );

	float	CoverRadius( void ) { return 1200; }		// Need more room for cover because scientists want to get far away!
	BOOL	DisregardEnemy( CBaseEntity *pEnemy ) { return !pEnemy->IsAlive() || (gpGlobals->time - m_fearTime) > 15; }

	BOOL	CanHeal( void );
	void	Heal( void );
	void	Scream( void );

	// Override these to set behavior
	Schedule_t *GetScheduleOfType ( int Type );
	Schedule_t *GetSchedule ( void );
	MONSTERSTATE GetIdealState ( void );

	void DeathSound( void );
	void PainSound( void );
	
	void TalkInit( void );

	void			Killed( entvars_t *pevAttacker, int iGib );
	
	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	CUSTOM_SCHEDULES;

	// Zombie Edition: armed scientists
	// TODO: unconfirmed names: DropGun, FindWeapon, MoveToWeapon, PickupWeapon,
	// PickupAmmo, FirePistol
	CBaseEntity *Kick( void );
	void CheckAmmo( void );
	void DropGun( void );
	void FindWeapon( void );
	void MoveToWeapon( Vector vecWeapon );
	void PickupWeapon( void );
	void PickupAmmo( void );
	BOOL CheckMeleeAttack1( float flDot, float flDist );
	BOOL CheckRangeAttack1( float flDot, float flDist );
	void FirePistol( void );
	void Shotgun( void );
	void Shoot( void );
	void EjectShells( void );		// TODO: unconfirmed name
	void Reload( void );

private:
	// Zombie Edition: feeding on the body
	int		m_iFood;
	float	m_flNextCharge;
	float	m_flSoundTime;
	float	m_flAnimTime;
	int		m_cClipSize;
	int		ClipNum;
	// TODO: unknown name
	int		m_iUnknown350;			// walking to a weapon
	int		m_iBrassShell;
	int		m_iShotgunShell;
	float	m_checkAttackTime;
	BOOL	m_lastAttackCheck;
	float m_painTime;
	float m_healTime;
	float m_fearTime;
};

LINK_ENTITY_TO_CLASS( monster_scientist, CScientist );

TYPEDESCRIPTION	CScientist::m_SaveData[] = 
{
	DEFINE_FIELD( CScientist, m_painTime, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_healTime, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_fearTime, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_flNextCharge, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_iFood, FIELD_INTEGER ),
	DEFINE_FIELD( CScientist, m_flSoundTime, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_flAnimTime, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_cClipSize, FIELD_INTEGER ),
	DEFINE_FIELD( CScientist, ClipNum, FIELD_INTEGER ),
	DEFINE_FIELD( CScientist, m_checkAttackTime, FIELD_TIME ),
	DEFINE_FIELD( CScientist, m_lastAttackCheck, FIELD_BOOLEAN ),
};

IMPLEMENT_SAVERESTORE( CScientist, CTalkMonster );

//=========================================================
// Zombie Edition: weapon handling
//=========================================================
CBaseEntity *CScientist :: Kick( void )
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
		return pEntity;
	}

	return NULL;
}

void CScientist :: CheckAmmo ( void )
{
	if ( m_cAmmoLoaded <= 0 )
	{
		SetConditions(bits_COND_NO_AMMO_LOADED);
	}
}

void CScientist :: DropGun( void )
{
	if ( ClipNum == -1 )
	{
		Vector	vecGunPos;
		Vector	vecGunAngles;

		GetAttachment( 0, vecGunPos, vecGunAngles );
		SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_NONE );

		if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			DropItem( "misc_shotgun_empty", vecGunPos, vecGunAngles );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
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

void CScientist :: FindWeapon( void )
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

void CScientist :: MoveToWeapon( Vector vecWeapon )
{

	if ( vecWeapon )
	{
		MoveToLocation( ACT_RUN, 0, vecWeapon );
		m_iUnknown350 = 1;
	}
	else
	{
	}
}

void CScientist :: PickupWeapon( void )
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

		if ( (vecTarget - vecSrc).Length() <= 86 )
		{
			CBaseEntity *pWeapon = m_hWeapon;

			if ( FClassnameIs( pWeapon->pev, "weapon_9mmAR" ) )
			{
				pev->weapons = SCIENTIST_WEAPON_M16;
				SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_M4 );
				m_cClipSize = 30;
			}
			else if ( FClassnameIs( pWeapon->pev, "weapon_9mmhandgun" ) )
			{
				pev->weapons = SCIENTIST_WEAPON_BERETTA;
				SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_PISTOL );
				m_cClipSize = 17;
			}
			else if ( FClassnameIs( pWeapon->pev, "weapon_shotgun" ) )
			{
				pev->weapons = SCIENTIST_WEAPON_SPAS12;
				SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_SPAS );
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

void CScientist :: PickupAmmo( void )
{
	CBaseEntity *pList[100];
	Vector delta( 64, 64, 64 );

	int count = UTIL_EntitiesInBox( pList, 100, pev->origin - delta, pev->origin + delta, FL_ONGROUND );

	for ( int i = 0; i < count; i++ )
	{
		CBaseEntity *pEntity = pList[i];

		if ( pEntity )
		{
			if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
			{
				if ( !FClassnameIs( pEntity->pev, "ammo_buckshot" ) )
					continue;
			}
			else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
			{
				if ( !FClassnameIs( pEntity->pev, "ammo_9mmbox" ) || !FClassnameIs( pEntity->pev, "ammo_mp5clip" ) )
					continue;
			}
			else if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
			{
				if ( !FClassnameIs( pEntity->pev, "ammo_9mmbox" ) || !FClassnameIs( pEntity->pev, "ammo_9mmclip" ) )
					continue;
			}

			ClipNum++;
			UTIL_Remove( pEntity );
		}
	}
}

BOOL CScientist :: CheckMeleeAttack1 ( float flDot, float flDist )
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

	// only low enemies: a player with the eye height of 1, or anything else up to 40
	if ( ( (m_hEnemy != NULL && m_hEnemy->IsPlayer() && m_hEnemy->pev->view_ofs[2] == 1) ||
		(!m_hEnemy->IsPlayer() && m_hEnemy->pev->view_ofs[2] <= 40) ) &&
		 flDist <= 64 && flDot >= 0.7 &&
		 pEnemy->Classify() != CLASS_ALIEN_BIOWEAPON &&
		 pEnemy->Classify() != CLASS_PLAYER_BIOWEAPON )
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CScientist :: CheckRangeAttack1 ( float flDot, float flDist )
{
	if ( ClipNum >= 0 && flDist <= 1024 && flDot >= 0.5 && gpGlobals->time > m_checkAttackTime )
	{
		TraceResult tr;

		Vector shootOrigin, shootAngles;

		if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
			GetAttachment( 0, shootOrigin, shootAngles );
		else
			GetAttachment( 2, shootOrigin, shootAngles );

		CBaseEntity *pEnemy = m_hEnemy;
		Vector shootTarget = ( (pEnemy->BodyTarget( shootOrigin ) - pEnemy->pev->origin) + m_vecEnemyLKP );
		UTIL_TraceLine( shootOrigin, shootTarget, dont_ignore_monsters, ENT(pev), &tr );
		m_checkAttackTime = gpGlobals->time + 1;
		if ( tr.flFraction == 1.0 || (tr.pHit != NULL && CBaseEntity::Instance(tr.pHit) == pEnemy) )
			m_lastAttackCheck = TRUE;
		else
			m_lastAttackCheck = FALSE;
		m_checkAttackTime = gpGlobals->time + 1;
		return TRUE;
	}
	return FALSE;
}

void CScientist :: FirePistol( void )
{
	Vector vecShootOrigin, vecShootAngles;

	UTIL_MakeVectors(pev->angles);
	GetAttachment( 0, vecShootOrigin, vecShootAngles );
	Vector vecShootDir = ShootAtEnemy( vecShootOrigin );

	Vector angDir = UTIL_VecToAngles( vecShootDir );
	SetBlending( 0, angDir.x );
	pev->effects = EF_MUZZLEFLASH;

	FireBullets(1, vecShootOrigin, vecShootDir, VECTOR_CONE_15DEGREES, 1024, BULLET_MONSTER_9MM );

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

#ifndef HLZE_NO_SIC
// sic: a stand-in. One inline level down the subtraction gets a small share, so VC6 calls it out of line inside EjectBrass's arguments, like retail; pOwner->pev (not pev) gives retail's registers
inline void EjectShell( const Vector &vecOrigin, const Vector &vecOff, const Vector &vecVelocity, CBaseEntity *pOwner, const int &model, const int &soundtype ) { EjectBrass( vecOrigin - vecOff, vecVelocity, pOwner->pev->angles.y, model, soundtype ); }
#endif
void CScientist :: Shotgun ( void )
{
	if (m_hEnemy == NULL)
	{
		return;
	}

	Vector vecShootOrigin, vecShootAngles, vecHandOrigin, vecHandAngles;
	GetAttachment( 2, vecShootOrigin, vecShootAngles );
	GetAttachment( 3, vecHandOrigin, vecHandAngles );
	Vector vecShootDir = ShootAtEnemy( vecShootOrigin );

	UTIL_MakeVectors ( pev->angles );

	FireBullets(gSkillData.hgruntShotgunPellets, vecShootOrigin, vecShootDir, VECTOR_CONE_15DEGREES, 2048, BULLET_PLAYER_BUCKSHOT, 0 );

	pev->effects |= EF_MUZZLEFLASH;

	m_cAmmoLoaded--;// take away a bullet!

	Vector angDir = UTIL_VecToAngles( vecShootDir );
	SetBlending( 0, -angDir.x );
}

void CScientist :: Shoot ( void )
{
	if (m_hEnemy == NULL)
	{
		return;
	}

	Vector vecShootOrigin = pev->origin + Vector( 0, 0, 55 );
	Vector vecShootDir = ShootAtEnemy( vecShootOrigin );

	UTIL_MakeVectors ( pev->angles );

	FireBullets(1, vecShootOrigin, vecShootDir, VECTOR_CONE_20DEGREES, 2048, BULLET_MONSTER_MP5 );

	pev->effects |= EF_MUZZLEFLASH;

	m_cAmmoLoaded--;// take away a bullet!

	Vector angDir = UTIL_VecToAngles( vecShootDir );
	SetBlending( 0, angDir.x );
}


// the shell flies out later, at its own animation event
void CScientist :: EjectShells( void )
{
	Vector vecShootOrigin, vecShootAngles;
	Vector	vecShellVelocity = gpGlobals->v_right * RANDOM_FLOAT(40,90) + gpGlobals->v_up * RANDOM_FLOAT(75,200) + gpGlobals->v_forward * RANDOM_FLOAT(-40, 40);

	if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
	{
		GetAttachment( 1, vecShootOrigin, vecShootAngles );
		EjectBrass ( vecShootOrigin, vecShellVelocity, pev->angles.y, m_iBrassShell, TE_BOUNCE_SHELL);
	}
	else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
	{
		GetAttachment( 3, vecShootOrigin, vecShootAngles );
		EjectBrass ( vecShootOrigin, vecShellVelocity, pev->angles.y, m_iBrassShell, TE_BOUNCE_SHELL);
	}
	else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
	{
		GetAttachment( 3, vecShootOrigin, vecShootAngles );
		EjectBrass ( vecShootOrigin, vecShellVelocity, pev->angles.y, m_iShotgunShell, TE_BOUNCE_SHELL);
	}
}

//=========================================================
// AI Schedules Specific to this monster
//=========================================================
Task_t	tlFollow[] =
{
	{ TASK_SET_FAIL_SCHEDULE,	(float)SCHED_CANT_FOLLOW },	// If you fail, bail out of follow
	{ TASK_MOVE_TO_TARGET_RANGE,(float)128		},	// Move within 128 of target ent (client)
//	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_FACE },
};

Schedule_t	slFollow[] =
{
	{
		tlFollow,
		ARRAYSIZE ( tlFollow ),
		bits_COND_NEW_ENEMY |
		bits_COND_LIGHT_DAMAGE |
		bits_COND_HEAVY_DAMAGE |
		bits_COND_HEAR_SOUND,
		bits_SOUND_COMBAT |
		bits_SOUND_DANGER,
		"Follow"
	},
};

Task_t	tlFollowScared[] =
{
	{ TASK_SET_FAIL_SCHEDULE,	(float)SCHED_TARGET_CHASE },// If you fail, follow normally
	{ TASK_MOVE_TO_TARGET_RANGE_SCARED,(float)128		},	// Move within 128 of target ent (client)
//	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_FACE_SCARED },
};

Schedule_t	slFollowScared[] =
{
	{
		tlFollowScared,
		ARRAYSIZE ( tlFollowScared ),
		bits_COND_NEW_ENEMY |
		bits_COND_HEAR_SOUND |
		bits_COND_LIGHT_DAMAGE |
		bits_COND_HEAVY_DAMAGE,
		bits_SOUND_DANGER,
		"FollowScared"
	},
};

Task_t	tlFaceTargetScared[] =
{
	{ TASK_FACE_TARGET,			(float)0		},
	{ TASK_SET_ACTIVITY,		(float)ACT_CROUCHIDLE },
	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_CHASE_SCARED },
};

Schedule_t	slFaceTargetScared[] =
{
	{
		tlFaceTargetScared,
		ARRAYSIZE ( tlFaceTargetScared ),
		bits_COND_HEAR_SOUND |
		bits_COND_NEW_ENEMY,
		bits_SOUND_DANGER,
		"FaceTargetScared"
	},
};

Task_t	tlStopFollowing[] =
{
	{ TASK_CANT_FOLLOW,		(float)0 },
};

Schedule_t	slStopFollowing[] =
{
	{
		tlStopFollowing,
		ARRAYSIZE ( tlStopFollowing ),
		0,
		0,
		"StopFollowing"
	},
};


Task_t	tlHeal[] =
{
	{ TASK_MOVE_TO_TARGET_RANGE,(float)50		},	// Move within 60 of target ent (client)
	{ TASK_SET_FAIL_SCHEDULE,	(float)SCHED_TARGET_CHASE },	// If you fail, catch up with that guy! (change this to put syringe away and then chase)
	{ TASK_FACE_IDEAL,			(float)0		},
	{ TASK_SAY_HEAL,			(float)0		},
	{ TASK_PLAY_SEQUENCE_FACE_TARGET,		(float)ACT_ARM	},			// Whip out the needle
	{ TASK_HEAL,				(float)0	},	// Put it in the player
	{ TASK_PLAY_SEQUENCE_FACE_TARGET,		(float)ACT_DISARM	},			// Put away the needle
};

Schedule_t	slHeal[] =
{
	{
		tlHeal,
		ARRAYSIZE ( tlHeal ),
		0,	// Don't interrupt or he'll end up running around with a needle all the time
		0,
		"Heal"
	},
};


Task_t	tlFaceTarget[] =
{
	{ TASK_STOP_MOVING,			(float)0		},
	{ TASK_FACE_TARGET,			(float)0		},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_CHASE },
};

Schedule_t	slFaceTarget[] =
{
	{
		tlFaceTarget,
		ARRAYSIZE ( tlFaceTarget ),
		bits_COND_CLIENT_PUSH |
		bits_COND_NEW_ENEMY |
		bits_COND_HEAR_SOUND,
		bits_SOUND_COMBAT |
		bits_SOUND_DANGER,
		"FaceTarget"
	},
};


Task_t	tlSciPanic[] =
{
	{ TASK_STOP_MOVING,			(float)0		},
	{ TASK_FACE_ENEMY,			(float)0		},
	{ TASK_SCREAM,				(float)0		},
	{ TASK_PLAY_SEQUENCE_FACE_ENEMY,		(float)ACT_EXCITED	},	// This is really fear-stricken excitement
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE	},
};

Schedule_t	slSciPanic[] =
{
	{
		tlSciPanic,
		ARRAYSIZE ( tlSciPanic ),
		0,
		0,
		"SciPanic"
	},
};


Task_t	tlIdleSciStand[] =
{
	{ TASK_STOP_MOVING,			0				},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_WAIT,				(float)2		}, // repick IDLESTAND every two seconds.
	{ TASK_TLK_HEADRESET,		(float)0		}, // reset head position
};

Schedule_t	slIdleSciStand[] =
{
	{ 
		tlIdleSciStand,
		ARRAYSIZE ( tlIdleSciStand ), 
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND	|
		bits_COND_SMELL			|
		bits_COND_CLIENT_PUSH	|
		bits_COND_PROVOKED,

		bits_SOUND_COMBAT		|// sound flags
		//bits_SOUND_PLAYER		|
		//bits_SOUND_WORLD		|
		bits_SOUND_DANGER		|
		bits_SOUND_MEAT			|// scents
		bits_SOUND_CARCASS		|
		bits_SOUND_GARBAGE,
		"IdleSciStand"

	},
};


Task_t	tlScientistCover[] =
{
	{ TASK_SET_FAIL_SCHEDULE,		(float)SCHED_PANIC },		// If you fail, just panic!
	{ TASK_STOP_MOVING,				(float)0					},
	{ TASK_FIND_COVER_FROM_ENEMY,	(float)0					},
	{ TASK_RUN_PATH_SCARED,			(float)0					},
	{ TASK_TURN_LEFT,				(float)179					},
	{ TASK_SET_SCHEDULE,			(float)SCHED_HIDE			},
};

Schedule_t	slScientistCover[] =
{
	{ 
		tlScientistCover,
		ARRAYSIZE ( tlScientistCover ), 
		bits_COND_NEW_ENEMY,
		0,
		"ScientistCover"
	},
};



Task_t	tlScientistHide[] =
{
	{ TASK_SET_FAIL_SCHEDULE,		(float)SCHED_PANIC },		// If you fail, just panic!
	{ TASK_STOP_MOVING,				(float)0					},
	{ TASK_PLAY_SEQUENCE,			(float)ACT_CROUCH			},
	{ TASK_SET_ACTIVITY,			(float)ACT_CROUCHIDLE		},	// FIXME: This looks lame
	{ TASK_WAIT_RANDOM,				(float)10.0					},
};

Schedule_t	slScientistHide[] =
{
	{ 
		tlScientistHide,
		ARRAYSIZE ( tlScientistHide ), 
		bits_COND_NEW_ENEMY |
		bits_COND_HEAR_SOUND |
		bits_COND_SEE_ENEMY |
		bits_COND_SEE_HATE |
		bits_COND_SEE_FEAR |
		bits_COND_SEE_DISLIKE,
		bits_SOUND_DANGER,
		"ScientistHide"
	},
};


Task_t	tlScientistStartle[] =
{
	{ TASK_SET_FAIL_SCHEDULE,		(float)SCHED_PANIC },		// If you fail, just panic!
	{ TASK_RANDOM_SCREAM,			(float)0.3 },				// Scream 30% of the time
	{ TASK_STOP_MOVING,				(float)0					},
	{ TASK_PLAY_SEQUENCE_FACE_ENEMY,			(float)ACT_CROUCH			},
	{ TASK_RANDOM_SCREAM,			(float)0.1 },				// Scream again 10% of the time
	{ TASK_PLAY_SEQUENCE_FACE_ENEMY,			(float)ACT_CROUCHIDLE		},
	{ TASK_WAIT_RANDOM,				(float)1.0					},
};

Schedule_t	slScientistStartle[] =
{
	{ 
		tlScientistStartle,
		ARRAYSIZE ( tlScientistStartle ), 
		bits_COND_NEW_ENEMY |
		bits_COND_SEE_ENEMY |
		bits_COND_SEE_HATE |
		bits_COND_SEE_FEAR |
		bits_COND_SEE_DISLIKE,
		0,
		"ScientistStartle"
	},
};



Task_t	tlFear[] =
{
	{ TASK_STOP_MOVING,				(float)0					},
	{ TASK_FACE_ENEMY,				(float)0					},
	{ TASK_SAY_FEAR,				(float)0					},
//	{ TASK_PLAY_SEQUENCE,			(float)ACT_FEAR_DISPLAY		},
};

Schedule_t	slFear[] =
{
	{ 
		tlFear,
		ARRAYSIZE ( tlFear ), 
		bits_COND_NEW_ENEMY,
		0,
		"Fear"
	},
};


Task_t	tlScientistHideReload[] =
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

Schedule_t slScientistHideReload[] =
{
	{
		tlScientistHideReload,
		ARRAYSIZE ( tlScientistHideReload ),
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND,

		bits_SOUND_DANGER,
		"ScientistHideReload"
	}
};

DEFINE_CUSTOM_SCHEDULES( CScientist )
{
	slFollow,
	slFaceTarget,
	slIdleSciStand,
	slFear,
	slScientistCover,
	slScientistHide,
	slScientistStartle,
	slHeal,
	slStopFollowing,
	slSciPanic,
	slFollowScared,
	slFaceTargetScared,
	slScientistHideReload,
};


IMPLEMENT_CUSTOM_SCHEDULES( CScientist, CTalkMonster );

//=========================================================
// Use - Zombie Edition: a player with claws feeds on the body
//=========================================================
void CScientist :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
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


void CScientist::DeclineFollowing( void )
{
	Talk( 10 );
	m_hTalkTarget = m_hEnemy;
	PlaySentence( "SC_POK", 2, VOL_NORM, ATTN_NORM );
}


void CScientist :: Scream( void )
{
	if ( FOkToSpeak() )
	{
		Talk( 10 );
		m_hTalkTarget = m_hEnemy;
		PlaySentence( "SC_SCREAM", RANDOM_FLOAT(3, 6), VOL_NORM, ATTN_NORM );
	}
}


Activity CScientist::GetStoppedActivity( void )
{ 
	if ( m_hEnemy != NULL && !pev->weapons )
		return ACT_EXCITED;
	return CTalkMonster::GetStoppedActivity();
}


void CScientist :: StartTask( Task_t *pTask )
{
	switch( pTask->iTask )
	{
	case TASK_SAY_HEAL:
//		if ( FOkToSpeak() )
		Talk( 2 );
		m_hTalkTarget = m_hTargetEnt;
		PlaySentence( "SC_HEAL", 2, VOL_NORM, ATTN_IDLE );

		TaskComplete();
		break;

	case TASK_SCREAM:
		Scream();
		TaskComplete();
		break;

	case TASK_RANDOM_SCREAM:
		if ( RANDOM_FLOAT( 0, 1 ) < pTask->flData )
			Scream();
		TaskComplete();
		break;

	case TASK_SAY_FEAR:
		if ( FOkToSpeak() )
		{
			Talk( 2 );
			PlaySentence( "SC_FEAR", 5, VOL_NORM, ATTN_NORM );
		}
		TaskComplete();
		break;

	case TASK_HEAL:
		m_IdealActivity = ACT_MELEE_ATTACK1;
		break;

	case TASK_RUN_PATH_SCARED:
		m_movementActivity = ACT_RUN_SCARED;
		break;

	case TASK_MOVE_TO_TARGET_RANGE_SCARED:
		{
			if ( (m_hTargetEnt->pev->origin - pev->origin).Length() < 1 )
				TaskComplete();
			else
			{
				m_vecMoveGoal = m_hTargetEnt->pev->origin;
				if ( !MoveToTarget( ACT_WALK_SCARED, 0.5 ) )
					TaskFail();
			}
		}
		break;

	default:
		CTalkMonster::StartTask( pTask );
		break;
	}
}

void CScientist :: RunTask( Task_t *pTask )
{
	switch ( pTask->iTask )
	{
	case TASK_RUN_PATH_SCARED:
		if ( MovementIsComplete() )
			TaskComplete();
		if ( RANDOM_LONG(0,31) < 8 )
			Scream();
		break;

	case TASK_MOVE_TO_TARGET_RANGE_SCARED:
		{
			if ( RANDOM_LONG(0,63)< 8 )
				Scream();

			if ( m_hEnemy == NULL )
			{
				TaskFail();
			}
			else
			{
				float distance;

				distance = ( m_vecMoveGoal - pev->origin ).Length2D();
				// Re-evaluate when you think your finished, or the target has moved too far
				if ( (distance < pTask->flData) || (m_vecMoveGoal - m_hTargetEnt->pev->origin).Length() > pTask->flData * 0.5 )
				{
					m_vecMoveGoal = m_hTargetEnt->pev->origin;
					distance = ( m_vecMoveGoal - pev->origin ).Length2D();
					FRefreshRoute();
				}

				// Set the appropriate activity based on an overlapping range
				// overlap the range to prevent oscillation
				if ( distance < pTask->flData )
				{
					TaskComplete();
					RouteClear();		// Stop moving
				}
				else if ( distance < 190 && m_movementActivity != ACT_WALK_SCARED )
					m_movementActivity = ACT_WALK_SCARED;
				else if ( distance >= 270 && m_movementActivity != ACT_RUN_SCARED )
					m_movementActivity = ACT_RUN_SCARED;
			}
		}
		break;

	case TASK_HEAL:
		if ( m_fSequenceFinished )
		{
			TaskComplete();
		}
		else
		{
			if ( TargetDistance() > 90 )
				TaskComplete();
			pev->ideal_yaw = UTIL_VecToYaw( m_hTargetEnt->pev->origin - pev->origin );
			ChangeYaw( pev->yaw_speed );
		}
		break;
	default:
		CTalkMonster::RunTask( pTask );
		break;
	}
}

//=========================================================
// Classify - indicates this monster's place in the 
// relationship table.
//=========================================================
int	CScientist :: Classify ( void )
{
	return	pev->weapons ? CLASS_PLAYER_ALLY : CLASS_HUMAN_PASSIVE;
}


//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CScientist :: SetYawSpeed ( void )
{
	int ys;

	ys = 90;

	switch ( m_Activity )
	{
	case ACT_IDLE:
		ys = 120;
		break;
	case ACT_WALK:
		ys = 180;
		break;
	case ACT_RUN:
		ys = 150;
		break;
	case ACT_TURN_LEFT:
	case ACT_TURN_RIGHT:
		ys = 120;
		break;
	}

	pev->yaw_speed = ys;
}

//=========================================================
// Zombie Edition: Reload
//=========================================================
void CScientist :: Reload( void )
{
	m_cAmmoLoaded = m_cClipSize;
	if ( !FBitSet( pev->spawnflags, SF_MONSTER_GAG ) )
		ClipNum--;
	ClearConditions( bits_COND_NO_AMMO_LOADED );
}

//=========================================================
// HandleAnimEvent - catches the monster-specific messages
// that occur when tagged animation frames are played.
//=========================================================
void CScientist :: HandleAnimEvent( MonsterEvent_t *pEvent )
{
	switch( pEvent->event )
	{		
	case SCIENTIST_AE_SHOOT:
		if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
		{
			FirePistol();
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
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
		else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			Shotgun();
			EMIT_SOUND( ENT(pev), CHAN_WEAPON, "weapons/sbarrel1.wav", 1, ATTN_NORM );
		}
		else
		{
			ALERT( at_console, "ERROR: ...wtf? No weapon and firing! How come? (scientist)\n" );
		}
		break;

	case SCIENTIST_AE_EJECT:
		EjectShells();
		break;

	case SCIENTIST_AE_RELOAD:
		EMIT_SOUND( ENT(pev), CHAN_WEAPON, "hgrunt/gr_reload1.wav", 1, ATTN_NORM );
		Reload();
		break;

	case SCIENTIST_AE_KICK:
	{
		CBaseEntity *pHurt = Kick();

		if ( pHurt )
		{
			pHurt->TakeDamage( pev, pev, gSkillData.hgruntDmgKick - 1, DMG_CLUB );
		}
	}
	break;

	case SCIENTIST_AE_HEAL:		// Heal my target (if within range)
		Heal();
		break;
	case SCIENTIST_AE_NEEDLEON:
		{
		int oldBody = pev->body;
		pev->body = (oldBody % 5) + 4;
		}
		break;
	case SCIENTIST_AE_NEEDLEOFF:
		{
		int oldBody = pev->body;
		pev->body = (oldBody % 5);
		}
		break;

	default:
		CTalkMonster::HandleAnimEvent( pEvent );
	}
}

//=========================================================
// Spawn
//=========================================================
void CScientist :: Spawn( void )
{
	Precache( );

	SET_MODEL(ENT(pev), "models/scientist.mdl");
	UTIL_SetSize(pev, VEC_HUMAN_HULL_MIN, VEC_HUMAN_HULL_MAX);

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_bloodColor		= BLOOD_COLOR_RED;
	pev->health			= gSkillData.scientistHealth;
	pev->view_ofs		= Vector ( 0, 0, 50 );// position of the eyes relative to monster's origin.
	m_flFieldOfView		= VIEW_FIELD_WIDE; // NOTE: we need a wide field of view so scientists will notice player and say hello
	m_MonsterState		= MONSTERSTATE_NONE;

//	m_flDistTooFar		= 256.0;

	m_afCapability		= bits_CAP_HEAR | bits_CAP_TURN_HEAD | bits_CAP_OPEN_DOORS | bits_CAP_AUTO_DOORS | bits_CAP_USE;

	// White hands
	pev->skin = 0;

	if ( pev->body == -1 )
	{// -1 chooses a random head
		pev->body = RANDOM_LONG(0, NUM_SCIENTIST_HEADS-1);// pick a head, any head
	}

	// Luther is black, make his hands black
	if ( pev->body == HEAD_LUTHER )
		pev->skin = 1;
	
	// Zombie Edition
	m_flNextCharge = gpGlobals->time;
	m_iFood = 16;

	if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
	{
		pev->weapons = SCIENTIST_WEAPON_BERETTA;
		SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_PISTOL );
		m_cClipSize = 17;
	}
	else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
	{
		SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_M4 );
		m_cClipSize = 30;
	}
	else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
	{
		SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_SPAS );
		m_cClipSize = 8;
	}
	else
	{
		SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_NONE );
		m_cClipSize = 0;
	}

	if ( pev->weapons )
		ClipNum = RANDOM_LONG( 1, 3 );
	else
		ClipNum = -2;

	m_cAmmoLoaded = m_cClipSize;

	MonsterInit();
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CScientist :: Precache( void )
{
	PRECACHE_MODEL("models/scientist.mdl");
	PRECACHE_SOUND( "bullchicken/bc_bite1.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite2.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite3.wav" );
	PRECACHE_SOUND("scientist/sci_pain1.wav");
	PRECACHE_SOUND("scientist/sci_pain2.wav");
	PRECACHE_SOUND("scientist/sci_pain3.wav");
	PRECACHE_SOUND("scientist/sci_pain4.wav");
	PRECACHE_SOUND("scientist/sci_pain5.wav");

	PRECACHE_SOUND("hgrunt/gr_reload1.wav");
	PRECACHE_SOUND("hgrunt/gr_mgun1.wav");
	PRECACHE_SOUND("hgrunt/gr_mgun2.wav");
	PRECACHE_SOUND("weapons/sbarrel1.wav");
	PRECACHE_SOUND("barney/ba_attack2.wav" );

	m_iBrassShell = PRECACHE_MODEL("models/shell.mdl");
	m_iShotgunShell = PRECACHE_MODEL("models/shotgunshell.mdl");

	// every new scientist must call this, otherwise
	// when a level is loaded, nobody will talk (time is reset to 0)
	TalkInit();

	CTalkMonster::Precache();
}	

// Init talk data
void CScientist :: TalkInit()
{
	
	CTalkMonster::TalkInit();

	// scientist will try to talk to friends in this order:

	m_szFriends[0] = "monster_scientist";
	m_szFriends[1] = "monster_sitting_scientist";
	m_szFriends[2] = "monster_barney";

	// scientists speach group names (group names are in sentences.txt)

	m_szGrp[TLK_ANSWER]  =	"SC_ANSWER";
	m_szGrp[TLK_QUESTION] =	"SC_QUESTION";
	m_szGrp[TLK_IDLE] =		"SC_IDLE";
	m_szGrp[TLK_STARE] =	"SC_STARE";
	m_szGrp[TLK_USE] =		"SC_OK";
	m_szGrp[TLK_UNUSE] =	"SC_WAIT";
	m_szGrp[TLK_STOP] =		"SC_STOP";
	m_szGrp[TLK_NOSHOOT] =	"SC_SCARED";
	m_szGrp[TLK_HELLO] =	"SC_HELLO";

	m_szGrp[TLK_PLHURT1] =	"!SC_CUREA";
	m_szGrp[TLK_PLHURT2] =	"!SC_CUREB"; 
	m_szGrp[TLK_PLHURT3] =	"!SC_CUREC";

	m_szGrp[TLK_PHELLO] =	"SC_PHELLO";
	m_szGrp[TLK_PIDLE] =	"SC_PIDLE";
	m_szGrp[TLK_PQUESTION] = "SC_PQUEST";
	m_szGrp[TLK_SMELL] =	"SC_SMELL";
	
	m_szGrp[TLK_WOUND] =	"SC_WOUND";
	m_szGrp[TLK_MORTAL] =	"SC_MORTAL";

	// get voice for head
	switch (pev->body % 3)
	{
	default:
	case HEAD_GLASSES:	m_voicePitch = 109; break;	//glasses
	case HEAD_EINSTEIN: m_voicePitch = 105; break;	//einstein
	case HEAD_LUTHER:	m_voicePitch = 95;  break;	//luther
	case HEAD_SLICK:	m_voicePitch = 100;  break;//slick
	}
}

int CScientist :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType)
{

	if ( pevInflictor && pevInflictor->flags & FL_CLIENT )
	{
		Remember( bits_MEMORY_PROVOKED );
		StopFollowing( TRUE );
	}

	// make sure friends talk about it if player hurts scientist...
	return CTalkMonster::TakeDamage(pevInflictor, pevAttacker, flDamage, bitsDamageType);
}


//=========================================================
// ISoundMask - returns a bit mask indicating which types
// of sounds this monster regards. In the base class implementation,
// monsters care about all sounds, but no scents.
//=========================================================
int CScientist :: ISoundMask ( void )
{
	return	bits_SOUND_WORLD	|
			bits_SOUND_COMBAT	|
			bits_SOUND_DANGER	|
			bits_SOUND_PLAYER;
}
	
//=========================================================
// PainSound
//=========================================================
void CScientist :: PainSound ( void )
{
	if (gpGlobals->time < m_painTime )
		return;
	
	m_painTime = gpGlobals->time + RANDOM_FLOAT(0.5, 0.75);

	switch (RANDOM_LONG(0,4))
	{
	case 0: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "scientist/sci_pain1.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 1: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "scientist/sci_pain2.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 2: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "scientist/sci_pain3.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 3: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "scientist/sci_pain4.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	case 4: EMIT_SOUND_DYN( ENT(pev), CHAN_VOICE, "scientist/sci_pain5.wav", 1, ATTN_NORM, 0, GetVoicePitch()); break;
	}
}

//=========================================================
// DeathSound 
//=========================================================
void CScientist :: DeathSound ( void )
{
	PainSound();
}


void CScientist::Killed( entvars_t *pevAttacker, int iGib )
{
	SetUse( NULL );	
	CTalkMonster::Killed( pevAttacker, iGib );

	// Zombie Edition: drop the weapon
	if ( GetBodygroup( SCIENTIST_GUN_GROUP ) )
	{
		Vector	vecGunPos;
		Vector	vecGunAngles;

		SetBodygroup( SCIENTIST_GUN_GROUP, SCIENTIST_GUN_NONE );
		GetAttachment( 0, vecGunPos, vecGunAngles );

		if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
		{
			DropItem( "weapon_9mmhandgun", vecGunPos, vecGunAngles );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
		{
			DropItem( "weapon_9mmAR", vecGunPos, vecGunAngles );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			DropItem( "weapon_shotgun", vecGunPos, vecGunAngles );
		}

		pev->weapons = 0;
	}
}


void CScientist :: SetActivity ( Activity newActivity )
{
	int	iSequence = ACTIVITY_NOT_AVAILABLE;
	void *pmodel = GET_MODEL_PTR( ENT(pev) );

	// Zombie Edition: the sequence follows the weapon
	switch ( newActivity )
	{
	case ACT_RANGE_ATTACK1:
		if ( pev->weapons == SCIENTIST_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_shoot" );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_shoot" );
		}
		else
		{
			iSequence = LookupSequence( "beretta_shoot" );
		}
		break;
	case ACT_IDLE:
	case ACT_CROUCH:
		if ( pev->weapons == SCIENTIST_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_idle" );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_idle" );
		}
		else if ( m_MonsterState == MONSTERSTATE_COMBAT && pev->weapons == SCIENTIST_WEAPON_BERETTA )
		{
			iSequence = LookupSequence( "beretta_idle" );
		}
		else
		{
			iSequence = LookupActivity( ACT_IDLE );
		}

		if ( m_iUnknown350 )
		{
			// arrived at the weapon
			m_iUnknown350 = 0;
			PickupWeapon();
		}
		break;
	case ACT_RELOAD:
		if ( ClipNum == 0 )
		{
			Reload();
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_BERETTA )
		{
			iSequence = LookupActivity( newActivity );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_M16 )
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
		if ( pev->weapons == SCIENTIST_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_walk" );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_walk" );
		}
		else if ( m_MonsterState == MONSTERSTATE_COMBAT && pev->weapons == SCIENTIST_WEAPON_BERETTA )
		{
			iSequence = LookupSequence( "beretta_walk" );
		}
		else
		{
			iSequence = LookupActivity( ACT_IDLE );
		}
		// no break in the retail code
	case ACT_RUN:
		if ( pev->weapons == SCIENTIST_WEAPON_M16 )
		{
			iSequence = LookupSequence( "m16_run" );
		}
		else if ( pev->weapons == SCIENTIST_WEAPON_SPAS12 )
		{
			iSequence = LookupSequence( "spas12_run" );
		}
		else if ( m_MonsterState == MONSTERSTATE_COMBAT && pev->weapons == SCIENTIST_WEAPON_BERETTA )
		{
			iSequence = LookupSequence( "beretta_run" );
		}
		else
		{
			iSequence = LookupActivity( ACT_IDLE );
		}
		// no break in the retail code
	default:
		iSequence = LookupActivity( newActivity );
		break;
	}

	m_Activity = newActivity; // Go ahead and set this so it doesn't keep trying when the anim is not present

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


Schedule_t* CScientist :: GetScheduleOfType ( int Type )
{
	Schedule_t *psched;

	switch( Type )
	{
	// Hook these to make a looping schedule
	case SCHED_TARGET_FACE:
		// call base class default so that scientist will talk
		// when 'used' 
		psched = CTalkMonster::GetScheduleOfType(Type);

		if (psched == slIdleStand)
			return slFaceTarget;	// override this for different target face behavior
		else
			return psched;

	case SCHED_TARGET_CHASE:
		return slFollow;
	
	case SCHED_CANT_FOLLOW:
		return slStopFollowing;

	case SCHED_PANIC:
		return slSciPanic;

	case SCHED_TARGET_CHASE_SCARED:
		return slFollowScared;

	case SCHED_TARGET_FACE_SCARED:
		return slFaceTargetScared;

	case SCHED_IDLE_STAND:
		// call base class default so that scientist will talk
		// when standing during idle
		psched = CTalkMonster::GetScheduleOfType(Type);

		if (psched == slIdleStand)
			return slIdleSciStand;
		else
			return psched;

	case SCHED_HIDE:
		return slScientistHide;

	case SCHED_STARTLE:
		return slScientistStartle;

	case SCHED_FEAR:
		return slFear;

	case SCHED_SCIENTIST_COVER_AND_RELOAD:
		return slScientistHideReload;
	}

	return CTalkMonster::GetScheduleOfType( Type );
}

Schedule_t *CScientist :: GetSchedule ( void )
{
	// so we don't keep calling through the EHANDLE stuff
	CBaseEntity *pEnemy = m_hEnemy;

	if ( HasConditions( bits_COND_HEAR_SOUND ) && !pev->weapons )
	{
		CSound *pSound;
		pSound = PBestSound();

		ASSERT( pSound != NULL );
		if ( pSound && (pSound->m_iType & bits_SOUND_DANGER) )
			return GetScheduleOfType( SCHED_TAKE_COVER_FROM_BEST_SOUND );
	}

	switch( m_MonsterState )
	{
	case MONSTERSTATE_ALERT:	
	case MONSTERSTATE_IDLE:
		if ( pEnemy )
		{
			if ( HasConditions( bits_COND_SEE_ENEMY ) )
				m_fearTime = gpGlobals->time;
			else if ( DisregardEnemy( pEnemy ) )		// After 15 seconds of being hidden, return to alert
			{
				m_hEnemy = NULL;
				pEnemy = NULL;
			}
		}

		if ( ClipNum == -2 )
			FindWeapon();

		if ( HasConditions(bits_COND_LIGHT_DAMAGE | bits_COND_HEAVY_DAMAGE))
		{
			// flinch if hurt
			return GetScheduleOfType( SCHED_SMALL_FLINCH );
		}

		// Cower when you hear something scary
		if ( HasConditions( bits_COND_HEAR_SOUND ) )
		{
			CSound *pSound;
			pSound = PBestSound();

			ASSERT( pSound != NULL );
			if ( pSound )
			{
				if ( pSound->m_iType & (bits_SOUND_DANGER | bits_SOUND_COMBAT) )
				{
					if ( gpGlobals->time - m_fearTime > 3 )	// Only cower every 3 seconds or so
					{
						m_fearTime = gpGlobals->time;		// Update last fear
						return GetScheduleOfType( SCHED_STARTLE );	// This will just duck for a second
					}
				}
			}
		}

		// Behavior for following the player
		if ( IsFollowing() )
		{
			if ( !m_hTargetEnt->IsAlive() )
			{
				// UNDONE: Comment about the recently dead player here?
				StopFollowing( FALSE );
				break;
			}

			int relationship = R_NO;

			// Nothing scary, just me and the player
			if ( pEnemy != NULL )
				relationship = IRelationship( pEnemy );

			// UNDONE: Model fear properly, fix R_FR and add multiple levels of fear
			if ( relationship != R_DL && relationship != R_HT )
			{
				// If I'm already close enough to my target
				if ( TargetDistance() <= 128 )
				{
					if ( CanHeal() )	// Heal opportunistically
						return slHeal;
					if ( HasConditions( bits_COND_CLIENT_PUSH ) )	// Player wants me to move
						return GetScheduleOfType( SCHED_MOVE_AWAY_FOLLOW );
				}
				return GetScheduleOfType( SCHED_TARGET_FACE );	// Just face and follow.
			}
			else	// UNDONE: When afraid, scientist won't move out of your way.  Keep This?  If not, write move away scared
			{
				if ( HasConditions( bits_COND_NEW_ENEMY ) && !pev->weapons ) // I just saw something new and scary, react
					return GetScheduleOfType( SCHED_FEAR );					// React to something scary
				return GetScheduleOfType( SCHED_TARGET_FACE_SCARED );	// face and follow, but I'm scared!
			}
		}

		if ( HasConditions( bits_COND_CLIENT_PUSH ) )	// Player wants me to move
			return GetScheduleOfType( SCHED_MOVE_AWAY );

		// try to say something about smells
		TrySmellTalk();
		break;
	case MONSTERSTATE_COMBAT:
		if ( ClipNum == -2 )
			FindWeapon();

		if ( HasConditions( bits_COND_NO_AMMO_LOADED ) && pev->weapons )
			return GetScheduleOfType( SCHED_RELOAD );

		if ( !pev->weapons )
		{
			if ( HasConditions( bits_COND_NEW_ENEMY ) )
				return slFear;					// Point and scream!
			if ( HasConditions( bits_COND_SEE_ENEMY ) )
				return slScientistCover;		// Take Cover
		}

		if ( HasConditions( bits_COND_HEAR_SOUND ) && !pev->weapons )
			return slTakeCoverFromBestSound;	// Cower and panic from the scary sound!

		if ( !pev->weapons )
			return slScientistCover;		// Run & Cower
		break;
	}
	
	return CTalkMonster::GetSchedule();
}

MONSTERSTATE CScientist :: GetIdealState ( void )
{
	switch ( m_MonsterState )
	{
	case MONSTERSTATE_ALERT:
	case MONSTERSTATE_IDLE:
		if ( HasConditions( bits_COND_NEW_ENEMY ) )
		{
			if ( IsFollowing() )
			{
				int relationship = IRelationship( m_hEnemy );
				if ( relationship != R_FR || relationship != R_HT && !HasConditions( bits_COND_LIGHT_DAMAGE | bits_COND_HEAVY_DAMAGE ) )
				{
					// Don't go to combat if you're following the player
					m_IdealMonsterState = MONSTERSTATE_ALERT;
					return m_IdealMonsterState;
				}
				StopFollowing( TRUE );
			}
		}
		else if ( HasConditions( bits_COND_LIGHT_DAMAGE | bits_COND_HEAVY_DAMAGE ) )
		{
			// Stop following if you take damage
			if ( IsFollowing() )
				StopFollowing( TRUE );
		}
		break;

	case MONSTERSTATE_COMBAT:
		{
			CBaseEntity *pEnemy = m_hEnemy;
			if ( pEnemy != NULL )
			{
				if ( DisregardEnemy( pEnemy ) )		// After 15 seconds of being hidden, return to alert
				{
					// Strip enemy when going to alert
					m_IdealMonsterState = MONSTERSTATE_ALERT;
					m_hEnemy = NULL;
					return m_IdealMonsterState;
				}
				// Follow if only scared a little
				if ( m_hTargetEnt != NULL )
				{
					m_IdealMonsterState = MONSTERSTATE_ALERT;
					return m_IdealMonsterState;
				}

				if ( HasConditions ( bits_COND_SEE_ENEMY ) )
				{
					m_fearTime = gpGlobals->time;
					m_IdealMonsterState = MONSTERSTATE_COMBAT;
					return m_IdealMonsterState;
				}

			}
		}
		break;
	}

	return CTalkMonster::GetIdealState();
}


BOOL CScientist::CanHeal( void )
{ 
	if ( (m_healTime > gpGlobals->time) || (m_hTargetEnt == NULL) || (m_hTargetEnt->pev->health > (m_hTargetEnt->pev->max_health * 0.5)) )
		return FALSE;

	return TRUE;
}

void CScientist::Heal( void )
{
	if ( !CanHeal() )
		return;

	Vector target = m_hTargetEnt->pev->origin - pev->origin;
	if ( target.Length() > 100 )
		return;

	m_hTargetEnt->TakeHealth( gSkillData.scientistHeal, DMG_GENERIC );
	// Don't heal again for 1 minute
	m_healTime = gpGlobals->time + 60;
}

int CScientist::FriendNumber( int arrayNumber )
{
	static int array[3] = { 1, 2, 0 };
	if ( arrayNumber < 3 )
		return array[ arrayNumber ];
	return arrayNumber;
}


//=========================================================
// Dead Scientist PROP
//=========================================================
class CDeadScientist : public CScientist
{
public:
	void Spawn( void );
	void Precache( void );
	int	ObjectCaps( void ) { return FCAP_CONTINUOUS_USE; }
	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	int	Save( CSave &save );
	int	Restore( CRestore &restore );
	static TYPEDESCRIPTION m_SaveData[];
	int	Classify ( void ) { return	CLASS_HUMAN_PASSIVE; }

	void KeyValue( KeyValueData *pkvd );
	int	m_iPose;// which sequence to display

	// Zombie Edition: feeding on the body
	int		m_iFood;
	float	m_flNextCharge;
	float	m_flSoundTime;
	float	m_flAnimTime;
	static char *m_szPoses[7];
};
TYPEDESCRIPTION	CDeadScientist::m_SaveData[] = 
{
	DEFINE_FIELD( CDeadScientist, m_flNextCharge, FIELD_TIME ),
	DEFINE_FIELD( CDeadScientist, m_iFood, FIELD_INTEGER ),
	DEFINE_FIELD( CDeadScientist, m_flSoundTime, FIELD_TIME ),
	DEFINE_FIELD( CDeadScientist, m_flAnimTime, FIELD_TIME ),
};

char *CDeadScientist::m_szPoses[] = { "lying_on_back", "lying_on_stomach", "dead_sitting", "dead_hang", "dead_table1", "dead_table2", "dead_table3" };

IMPLEMENT_SAVERESTORE( CDeadScientist, CBaseEntity );

void CDeadScientist :: Precache( void )
{
	PRECACHE_SOUND( "bullchicken/bc_bite1.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite2.wav" );
	PRECACHE_SOUND( "bullchicken/bc_bite3.wav" );
}

void CDeadScientist::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "pose"))
	{
		m_iPose = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else
		CBaseMonster::KeyValue( pkvd );
}

//=========================================================
// Use - Zombie Edition: feeding on a placed corpse
//=========================================================
void CDeadScientist :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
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

LINK_ENTITY_TO_CLASS( monster_scientist_dead, CDeadScientist );

//
// ********** DeadScientist SPAWN **********
//
void CDeadScientist :: Spawn( )
{
	Precache();
	PRECACHE_MODEL("models/scientist.mdl");
	SET_MODEL(ENT(pev), "models/scientist.mdl");
	
	pev->effects		= 0;
	pev->sequence		= 0;
	// Corpses have less health
	pev->health			= 8;//gSkillData.scientistHealth;
	
	m_bloodColor = BLOOD_COLOR_RED;

	if ( pev->body == -1 )
	{// -1 chooses a random head
		pev->body = RANDOM_LONG(0, NUM_SCIENTIST_HEADS-1);// pick a head, any head
	}
	// Luther is black, make his hands black
	if ( pev->body == HEAD_LUTHER )
		pev->skin = 1;
	else
		pev->skin = 0;

	pev->sequence = LookupSequence( m_szPoses[m_iPose] );
	if (pev->sequence == -1)
	{
		ALERT ( at_console, "Dead scientist with bad pose\n" );
	}

	//	pev->skin += 2; // use bloody skin -- UNDONE: Turn this back on when we have a bloody skin again!
	m_flNextCharge = gpGlobals->time;
	m_iFood = 12;
	MonsterInitDead();
}


//=========================================================
// Sitting Scientist PROP
//=========================================================

class CSittingScientist : public CScientist // kdb: changed from public CBaseMonster so he can speak
{
public:
	void Spawn( void );
	void  Precache( void );

	void EXPORT SittingThink( void );
	int	Classify ( void );
	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	virtual void SetAnswerQuestion( CTalkMonster *pSpeaker );
	int FriendNumber( int arrayNumber );

	int FIdleSpeak ( void );
	int		m_baseSequence;	
	int		m_headTurn;
	float	m_flResponseDelay;
};

LINK_ENTITY_TO_CLASS( monster_sitting_scientist, CSittingScientist );
TYPEDESCRIPTION	CSittingScientist::m_SaveData[] = 
{
	// Don't need to save/restore m_baseSequence (recalced)
	DEFINE_FIELD( CSittingScientist, m_headTurn, FIELD_INTEGER ),
	DEFINE_FIELD( CSittingScientist, m_flResponseDelay, FIELD_FLOAT ),
};

IMPLEMENT_SAVERESTORE( CSittingScientist, CScientist );

// animation sequence aliases 
typedef enum
{
SITTING_ANIM_sitlookleft,
SITTING_ANIM_sitlookright,
SITTING_ANIM_sitscared,
SITTING_ANIM_sitting2,
SITTING_ANIM_sitting3
} SITTING_ANIM;


//
// ********** Scientist SPAWN **********
//
void CSittingScientist :: Spawn( )
{
	PRECACHE_MODEL("models/scientist.mdl");
	SET_MODEL(ENT(pev), "models/scientist.mdl");
	Precache();
	InitBoneControllers();

	UTIL_SetSize(pev, Vector(-14, -14, 0), Vector(14, 14, 36));

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	pev->effects		= 0;
	pev->health			= 50;
	
	m_bloodColor = BLOOD_COLOR_RED;
	m_flFieldOfView		= VIEW_FIELD_WIDE; // indicates the width of this monster's forward view cone ( as a dotproduct result )

	m_afCapability		= bits_CAP_HEAR | bits_CAP_TURN_HEAD;

	SetBits(pev->spawnflags, SF_MONSTER_PREDISASTER); // predisaster only!

	if ( pev->body == -1 )
	{// -1 chooses a random head
		pev->body = RANDOM_LONG(0, NUM_SCIENTIST_HEADS-1);// pick a head, any head
	}
	// Luther is black, make his hands black
	if ( pev->body == HEAD_LUTHER )
		pev->skin = 1;
	
	m_baseSequence = LookupSequence( "sitlookleft" );
	pev->sequence = m_baseSequence + RANDOM_LONG(0,4);
	ResetSequenceInfo( );
	
	SetThink (SittingThink);
	pev->nextthink = gpGlobals->time + 0.1;

	DROP_TO_FLOOR ( ENT(pev) );
}

void CSittingScientist :: Precache( void )
{
	m_baseSequence = LookupSequence( "sitlookleft" );
	TalkInit();
}

//=========================================================
// ID as a passive human
//=========================================================
int	CSittingScientist :: Classify ( void )
{
	return	CLASS_HUMAN_PASSIVE;
}


int CSittingScientist::FriendNumber( int arrayNumber )
{
	static int array[3] = { 2, 1, 0 };
	if ( arrayNumber < 3 )
		return array[ arrayNumber ];
	return arrayNumber;
}



//=========================================================
// sit, do stuff
//=========================================================
void CSittingScientist :: SittingThink( void )
{
	CBaseEntity *pent;	

	StudioFrameAdvance( );

	// try to greet player
	if (FIdleHello())
	{
		pent = FindNearestFriend(TRUE);
		if (pent)
		{
			float yaw = VecToYaw(pent->pev->origin - pev->origin) - pev->angles.y;

			if (yaw > 180) yaw -= 360;
			if (yaw < -180) yaw += 360;
				
			if (yaw > 0)
				pev->sequence = m_baseSequence + SITTING_ANIM_sitlookleft;
			else
				pev->sequence = m_baseSequence + SITTING_ANIM_sitlookright;
		
		ResetSequenceInfo( );
		pev->frame = 0;
		SetBoneController( 0, 0 );
		}
	}
	else if (m_fSequenceFinished)
	{
		int i = RANDOM_LONG(0,99);
		m_headTurn = 0;
		
		if (m_flResponseDelay && gpGlobals->time > m_flResponseDelay)
		{
			// respond to question
			IdleRespond();
			pev->sequence = m_baseSequence + SITTING_ANIM_sitscared;
			m_flResponseDelay = 0;
		}
		else if (i < 30)
		{
			pev->sequence = m_baseSequence + SITTING_ANIM_sitting3;	

			// turn towards player or nearest friend and speak

			if (!FBitSet(m_bitsSaid, bit_saidHelloPlayer))
				pent = FindNearestFriend(TRUE);
			else
				pent = FindNearestFriend(FALSE);

			if (!FIdleSpeak() || !pent)
			{	
				m_headTurn = RANDOM_LONG(0,8) * 10 - 40;
				pev->sequence = m_baseSequence + SITTING_ANIM_sitting3;
			}
			else
			{
				// only turn head if we spoke
				float yaw = VecToYaw(pent->pev->origin - pev->origin) - pev->angles.y;

				if (yaw > 180) yaw -= 360;
				if (yaw < -180) yaw += 360;
				
				if (yaw > 0)
					pev->sequence = m_baseSequence + SITTING_ANIM_sitlookleft;
				else
					pev->sequence = m_baseSequence + SITTING_ANIM_sitlookright;

				//ALERT(at_console, "sitting speak\n");
			}
		}
		else if (i < 60)
		{
			pev->sequence = m_baseSequence + SITTING_ANIM_sitting3;	
			m_headTurn = RANDOM_LONG(0,8) * 10 - 40;
			if (RANDOM_LONG(0,99) < 5)
			{
				//ALERT(at_console, "sitting speak2\n");
				FIdleSpeak();
			}
		}
		else if (i < 80)
		{
			pev->sequence = m_baseSequence + SITTING_ANIM_sitting2;
		}
		else if (i < 100)
		{
			pev->sequence = m_baseSequence + SITTING_ANIM_sitscared;
		}

		ResetSequenceInfo( );
		pev->frame = 0;
		SetBoneController( 0, m_headTurn );
	}
	pev->nextthink = gpGlobals->time + 0.1;
}

// prepare sitting scientist to answer a question
void CSittingScientist :: SetAnswerQuestion( CTalkMonster *pSpeaker )
{
	m_flResponseDelay = gpGlobals->time + RANDOM_FLOAT(3, 4);
	m_hTalkTarget = (CBaseMonster *)pSpeaker;
}


//=========================================================
// FIdleSpeak
// ask question of nearby friend, or make statement
//=========================================================
int CSittingScientist :: FIdleSpeak ( void )
{ 
	// try to start a conversation, or make statement
	int pitch;
	
	if (!FOkToSpeak())
		return FALSE;

	// set global min delay for next conversation
	CTalkMonster::g_talkWaitTime = gpGlobals->time + RANDOM_FLOAT(4.8, 5.2);

	pitch = GetVoicePitch();
		
	// if there is a friend nearby to speak to, play sentence, set friend's response time, return

	// try to talk to any standing or sitting scientists nearby
	CBaseEntity *pentFriend = FindNearestFriend(FALSE);

	if (pentFriend && RANDOM_LONG(0,1))
	{
		CTalkMonster *pTalkMonster = GetClassPtr((CTalkMonster *)pentFriend->pev);
		pTalkMonster->SetAnswerQuestion( this );
		
		IdleHeadTurn(pentFriend->pev->origin);
		SENTENCEG_PlayRndSz( ENT(pev), m_szGrp[TLK_PQUESTION], 1.0, ATTN_IDLE, 0, pitch );
		// set global min delay for next conversation
		CTalkMonster::g_talkWaitTime = gpGlobals->time + RANDOM_FLOAT(4.8, 5.2);
		return TRUE;
	}

	// otherwise, play an idle statement
	if (RANDOM_LONG(0,1))
	{
		SENTENCEG_PlayRndSz( ENT(pev), m_szGrp[TLK_PIDLE], 1.0, ATTN_IDLE, 0, pitch );
		// set global min delay for next conversation
		CTalkMonster::g_talkWaitTime = gpGlobals->time + RANDOM_FLOAT(4.8, 5.2);
		return TRUE;
	}

	// never spoke
	CTalkMonster::g_talkWaitTime = 0;
	return FALSE;
}

//=========================================================
// Zombie Edition: a dead scientist which rises as a zombie
//=========================================================
class CZombieScientist : public CBaseMonster
{
public:
	void Spawn( void );
	int	Classify( void ) { return CLASS_NONE; }
	void EXPORT Mutate( void );
	void EXPORT CreateZombie( void );
};

LINK_ENTITY_TO_CLASS( monster_zombie_scientist, CZombieScientist );

void CZombieScientist :: Spawn( void )
{
	PRECACHE_MODEL("models/scientist.mdl");

	SET_MODEL(ENT(pev), "models/scientist.mdl");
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

	ClearSchedule();
	InitBoneControllers();
	m_hEnemy			= NULL;

	pev->body = 4;
	pev->skin = 2;

	SetSequenceByName( "zombify_begin" );

	pev->nextthink = gpGlobals->time + 3;
	SetThink( &CZombieScientist::Mutate );
}

void CZombieScientist :: Mutate( void )
{
	UTIL_SetSize( pev, Vector(-16, -16, 0), Vector(16, 16, 36) );
	SetSequenceByName( "zombify_continues" );

	pev->deadflag		= DEAD_DEAD;
	pev->movetype		= MOVETYPE_NONE;
	m_MonsterState		= MONSTERSTATE_DEAD;

	pev->nextthink = gpGlobals->time + 30;
	SetThink( &CZombieScientist::CreateZombie );
}

void CZombieScientist :: CreateZombie( void )
{
	CBaseEntity *pZombie = CBaseEntity::Create( "monster_zombie", pev->origin, pev->angles, edict() );

	pZombie->pev->body = 0;
	pZombie->m_iUnknown018 = 6;
	pZombie->pev->effects |= EF_NOINTERP;
	pZombie->pev->framerate = 0;
	pZombie->pev->sequence = 19;

	UTIL_Remove( this );
}
