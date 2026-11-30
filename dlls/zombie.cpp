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
// Zombie
//
// Zombie Edition: the zombie is a talking monster that can
// follow the player, loses its head and legs to damage,
// and may carry grenades.
//=========================================================

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"animation.h"
#include	"talkmonster.h"
#include	"schedule.h"
#include	"defaultai.h"
#include	"soundent.h"
#include	"weapons.h"

//=========================================================
// Monster's Anim Events Go Here
//=========================================================
#define	ZOMBIE_AE_ATTACK_RIGHT		0x01
#define	ZOMBIE_AE_ATTACK_LEFT		0x02
#define	ZOMBIE_AE_ATTACK_BOTH		0x03
#define	ZOMBIE_AE_FEED_guess		0x05
#define	ZOMBIE_AE_NADE_ARM_guess	0x0A
#define	ZOMBIE_AE_GETUP_DONE_guess	0x0B

#define ZOMBIE_FLINCH_DELAY			2		// at most one flinch every n secs

#define	TASK_ZOMBIE_GET_PATH_TO_ENEMY_CORPSE_guess	0

// Zombie Edition: zombie.mdl's bodygroups (the body group's submodel is also pev->body)
#define	ZOMBIE_BODY_GROUP			0
#define	ZOMBIE_BODY_SCIENTIST		0
#define	ZOMBIE_BODY_BARNEY			1
#define	ZOMBIE_BODY_GRUNT			2
#define	ZOMBIE_BODY_GRUNT2			3	// the grunt with grenades
#define	ZOMBIE_BODY_MASSN			4	// black ops

#define	ZOMBIE_HEAD_GROUP			1
#define	ZOMBIE_HEAD_SCIENTIST		0
#define	ZOMBIE_HEAD_BARNEY			1
#define	ZOMBIE_HEAD_GRUNT			2
#define	ZOMBIE_HEAD_GRUNT2			3
#define	ZOMBIE_HEAD_HUMAN			4	// the headcrab is gone

#define	ZOMBIE_NADE_GROUP			2
#define	ZOMBIE_NADE_NONE			0
#define	ZOMBIE_NADE_GRENADE			1

// m_flNadeState_guess
#define	ZOMBIE_NADE_READY_guess		-1
#define	ZOMBIE_NADE_ARMED_guess		1
#define	ZOMBIE_NADE_DROPPED_guess	-2

class CZombie : public CTalkMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed( void );
	int  Classify ( void );
	void HandleAnimEvent( MonsterEvent_t *pEvent );
	int IgnoreConditions ( void );
	int ISoundMask( void );
	void SetActivity( Activity NewActivity );
	void TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType );
	void StartTask( Task_t *pTask );
	void RunTask( Task_t *pTask );
	Schedule_t *GetSchedule( void );
	Schedule_t *GetScheduleOfType( int Type );
	MONSTERSTATE GetIdealState( void );
	void DeclineFollowing( void );
	int ObjectCaps( void ) { return CTalkMonster::ObjectCaps() | FCAP_IMPULSE_USE; }
	int Unknown0a4_guess( void ) { return 1; }

	float m_flPlayerDamage;
	float m_flNextFlinch;
	float m_flNextWander_guess;
	float m_flWanderStart_guess;
	int m_fHeadGone_guess;
	int m_fRightLegGone_guess;
	int m_fLeftLegGone_guess;
	int m_fHasNades_guess;
	int m_fWandering_guess;
	float m_flNadeState_guess;
	int m_iSpawnSequence_guess;

	void PainSound( void );
	void AlertSound( void );
	void IdleSound( void );
	void AttackSound( void );
	void NadeArmSound_guess( void );

	void RiseThink_guess( void );
	void SetupThink_guess( void );
	void WanderStop_guess( void );
	void WanderStart_guess( void );
	void Wander_guess( void );
	void WanderDone_guess( void );
	void DropNade_guess( void );
	void SpawnHeadCrab_guess( void );
	void TalkInit( void );

	static const char *pAttackHitSounds[];
	static const char *pAttackMissSounds[];
	static const char *pAttackSounds[];
	static const char *pIdleSounds[];
	static const char *pAlertSounds[];
	static const char *pPainSounds[];
	static const char *pNadeAttackSounds_guess[];
	static const char *pNadeIdleSounds_guess[];
	static const char *pNadeAlertSounds_guess[];
	static const char *pNadePainSounds_guess[];
	static const char *pNadeArmSounds_guess[];

	// No range attacks
	BOOL CheckRangeAttack1 ( float flDot, float flDist ) { return FALSE; }
	BOOL CheckRangeAttack2 ( float flDot, float flDist ) { return FALSE; }
	int TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType );

	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	CUSTOM_SCHEDULES;
};

LINK_ENTITY_TO_CLASS( monster_zombie, CZombie );

TYPEDESCRIPTION	CZombie::m_SaveData[] =
{
	DEFINE_FIELD( CZombie, m_flPlayerDamage, FIELD_FLOAT ),
};

IMPLEMENT_SAVERESTORE( CZombie, CTalkMonster );

const char *CZombie::pAttackHitSounds[] =
{
	"zombie/claw_strike1.wav",
	"zombie/claw_strike2.wav",
	"zombie/claw_strike3.wav",
};

const char *CZombie::pAttackMissSounds[] = 
{
	"zombie/claw_miss1.wav",
	"zombie/claw_miss2.wav",
};

const char *CZombie::pAttackSounds[] = 
{
	"zombie/zo_attack1.wav",
	"zombie/zo_attack2.wav",
};

const char *CZombie::pIdleSounds[] = 
{
	"zombie/zo_idle1.wav",
	"zombie/zo_idle2.wav",
	"zombie/zo_idle3.wav",
	"zombie/zo_idle4.wav",
};

const char *CZombie::pAlertSounds[] = 
{
	"zombie/zo_alert10.wav",
	"zombie/zo_alert20.wav",
	"zombie/zo_alert30.wav",
};

const char *CZombie::pPainSounds[] = 
{
	"zombie/zo_pain1.wav",
	"zombie/zo_pain2.wav",
};

const char *CZombie::pNadeAttackSounds_guess[] =
{
	"zombie/zo_nade_attack1.wav",
	"zombie/zo_nade_attack2.wav",
};

const char *CZombie::pNadeIdleSounds_guess[] =
{
	"zombie/zo_nade_idle1.wav",
	"zombie/zo_nade_idle2.wav",
	"zombie/zo_nade_idle3.wav",
	"zombie/zo_nade_idle4.wav",
};

const char *CZombie::pNadeAlertSounds_guess[] =
{
	"zombie/zo_nade_alert10.wav",
	"zombie/zo_nade_alert20.wav",
	"zombie/zo_nade_alert30.wav",
};

const char *CZombie::pNadePainSounds_guess[] =
{
	"zombie/zo_nade_pain1.wav",
	"zombie/zo_nade_pain2.wav",
};

const char *CZombie::pNadeArmSounds_guess[] =
{
	"zombie/zombie_nade_arm1.wav",
	"zombie/zombie_nade_arm2.wav",
	"zombie/zombie_nade_arm3.wav",
};

//=========================================================
// AI Schedules Specific to this monster
//=========================================================
Task_t	tlRiseAndFall[] =
{
	{ TASK_STOP_MOVING,			(float)0				},
	{ TASK_PLAY_SEQUENCE,		(float)ACT_DIEFORWARD	},
	{ TASK_WAIT,				(float)2				},
	{ TASK_SOUND_DEATH,			(float)1				},
	{ TASK_PLAY_SEQUENCE,		(float)ACT_DIEFORWARD	},
};

Schedule_t	slRiseAndFall[] =
{
	{
		tlRiseAndFall,
		ARRAYSIZE ( tlRiseAndFall ),
		0,
		0,
		"RiseAndFall"
	},
};

Task_t	tlZoFollow[] =
{
	{ TASK_MOVE_TO_TARGET_RANGE,(float)128		},	// Move within 128 of target ent (client)
	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_FACE },
};

Schedule_t	slZoFollow[] =
{
	{
		tlZoFollow,
		ARRAYSIZE ( tlZoFollow ),
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND |
		bits_COND_PROVOKED,
		bits_SOUND_DANGER,
		"Follow"
	},
};

Task_t	tlZoFaceTarget[] =
{
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_FACE_TARGET,			(float)0		},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_SET_SCHEDULE,		(float)SCHED_TARGET_CHASE },
};

Schedule_t	slZoFaceTarget[] =
{
	{
		tlZoFaceTarget,
		ARRAYSIZE ( tlZoFaceTarget ),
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

Task_t	tlIdleZoStand[] =
{
	{ TASK_STOP_MOVING,			0				},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE },
	{ TASK_WAIT,				(float)2		}, // repick IDLESTAND every two seconds.
};

Schedule_t	slIdleZoStand[] =
{
	{
		tlIdleZoStand,
		ARRAYSIZE ( tlIdleZoStand ),
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE	|
		bits_COND_HEAR_SOUND	|
		bits_COND_SMELL			|
		bits_COND_PROVOKED,
		bits_SOUND_COMBAT		|
		bits_SOUND_DANGER		|
		bits_SOUND_MEAT			|
		bits_SOUND_CARCASS		|
		bits_SOUND_GARBAGE,
		"ZoIdleStand"
	},
};

Task_t	tlZombieVictoryDance[] =
{
	{ TASK_STOP_MOVING,						(float)0					},
	{ TASK_SET_FAIL_SCHEDULE,				(float)SCHED_NONE			},
	{ TASK_WAIT,							(float)0.2					},
	{ TASK_ZOMBIE_GET_PATH_TO_ENEMY_CORPSE_guess,	(float)0			},
	{ TASK_WALK_PATH,						(float)0					},
	{ TASK_WAIT_FOR_MOVEMENT,				(float)0					},
	{ TASK_FACE_ENEMY,						(float)0					},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_CROUCH			},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_VICTORY_DANCE	},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_VICTORY_DANCE	},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_VICTORY_DANCE	},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_VICTORY_DANCE	},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_VICTORY_DANCE	},
	{ TASK_PLAY_SEQUENCE,					(float)ACT_STAND			},
};

Schedule_t	slZombieVictoryDance[] =
{
	{
		tlZombieVictoryDance,
		ARRAYSIZE ( tlZombieVictoryDance ),
		bits_COND_NEW_ENEMY		|
		bits_COND_LIGHT_DAMAGE	|
		bits_COND_HEAVY_DAMAGE,
		0,
		"ZombieVictoryDance"
	},
};

DEFINE_CUSTOM_SCHEDULES( CZombie )
{
	slRiseAndFall,
	slZoFollow,
	slZoFaceTarget,
	slIdleZoStand,
	slZombieVictoryDance,
};

//=========================================================
// Classify - indicates this monster's place in the
// relationship table.
//=========================================================
int	CZombie :: Classify ( void )
{
	return	CLASS_ALIEN_MONSTER;
}

//=========================================================
// RiseThink - Zombie Edition: back up after a fall, with the
// health it had
//=========================================================
void CZombie :: RiseThink_guess ( void )
{
	int iHealth = pev->health;
	MonsterInit();
	pev->health = iHealth;
}

void CZombie :: WanderStop_guess ( void )
{
	m_fWandering_guess = 0;
}

//=========================================================
// DropNade - Zombie Edition: drops the armed grenade
//=========================================================
void CZombie :: DropNade_guess ( void )
{
	if ( m_flNadeState_guess != ZOMBIE_NADE_READY_guess && m_flNadeState_guess != ZOMBIE_NADE_DROPPED_guess )
	{
		if ( GetBodygroup( ZOMBIE_NADE_GROUP ) && GetBodygroup( ZOMBIE_HEAD_GROUP ) == ZOMBIE_HEAD_GRUNT2 )
		{
			UTIL_MakeVectors( pev->angles );
			CGrenade::ShootTimed( pev, pev->origin + gpGlobals->v_forward * 17 - gpGlobals->v_right * 27 + gpGlobals->v_up * 6, g_vecZero, 3 );
			SetBodygroup( ZOMBIE_NADE_GROUP, ZOMBIE_NADE_NONE );
			m_flNadeState_guess = ZOMBIE_NADE_DROPPED_guess;
		}
	}
}

//=========================================================
// TraceAttack - Zombie Edition: head and leg hits
//=========================================================
void CZombie :: TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType )
{
	if ( !pev->deadflag )
	{
		if ( ptr->iHitgroup == HITGROUP_HEAD )
		{
			m_fHeadGone_guess = 1;
			ptr->iHitgroup = HITGROUP_HEAD;
			ALERT( at_console, "HEADSHOT!\n" );
		}
		else if ( ptr->iHitgroup == HITGROUP_LEFTLEG )
		{
			m_fLeftLegGone_guess = 1;
			SetThink( &CZombie::RiseThink_guess );
			ptr->iHitgroup = HITGROUP_LEFTLEG;
			if ( m_fRightLegGone_guess )
			{
				UTIL_SetSize( pev, Vector( -16, -32, 0 ), Vector( 16, 32, 36 ) );
				pev->view_ofs = Vector( 0, 0, 8 );
			}
		}
		else if ( ptr->iHitgroup == HITGROUP_RIGHTLEG )
		{
			m_fRightLegGone_guess = 1;
			SetThink( &CZombie::RiseThink_guess );
			pev->view_ofs = Vector( 0, 0, 8 );
			ptr->iHitgroup = HITGROUP_RIGHTLEG;
			if ( m_fLeftLegGone_guess )
			{
				UTIL_SetSize( pev, Vector( -16, -32, 0 ), Vector( 16, 32, 36 ) );
				pev->view_ofs = Vector( 0, 0, 8 );
			}
		}
		else if ( ptr->iHitgroup == HITGROUP_STOMACH )
		{
			ptr->iHitgroup = HITGROUP_STOMACH;
		}
		else if ( ptr->iHitgroup == HITGROUP_CHEST )
		{
			ptr->iHitgroup = HITGROUP_CHEST;
			if ( !RANDOM_LONG( 0, 2 ) )
			{
				if ( !pev->deadflag && m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
				{
					SetSequenceByName( "riseandfall" );
					pev->nextthink = gpGlobals->time + 3.1;
					SetThink( &CZombie::RiseThink_guess );
				}
			}
		}

		CTalkMonster::TraceAttack( pevAttacker, flDamage, vecDir, ptr, bitsDamageType );
	}
}

//=========================================================
// SetActivity - Zombie Edition: limping and grenade
// sequences
//=========================================================
void CZombie :: SetActivity ( Activity NewActivity )
{
	int	iSequence = ACTIVITY_NOT_AVAILABLE;
	void *pmodel = GET_MODEL_PTR( ENT(pev) );

	switch ( NewActivity )
	{
	case ACT_RUN:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			iSequence = LookupSequence( "limp_leg_run" );
		}
		else if ( m_flNadeState_guess != ZOMBIE_NADE_READY_guess && m_flNadeState_guess != ZOMBIE_NADE_DROPPED_guess && m_fHasNades_guess )
		{
			iSequence = LookupSequence( "run_grenade" );
		}
		else if ( m_fRightLegGone_guess == 1 )
		{
			iSequence = LookupSequence( "run_limp_right" );
		}
		else if ( m_fLeftLegGone_guess == 1 )
		{
			iSequence = LookupSequence( "run_limp_left" );
		}
		else
		{
			if ( m_fHasNades_guess )
				ALERT( at_console, "Can Use Nades and..." );

			if ( m_hEnemy != NULL && m_flNadeState_guess == ZOMBIE_NADE_READY_guess && m_fHasNades_guess )
			{
				ALERT( at_console, "FIRE IN THE HOLE!\n" );
				iSequence = LookupActivity( ACT_SPECIAL_ATTACK1 );
			}
			else
			{
				ALERT( at_console, "Nothing.\n" );
				iSequence = LookupActivity( NewActivity );
			}
		}
		break;
	case ACT_WALK:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			iSequence = LookupSequence( "limp_leg_walk" );
		}
		else
		{
			iSequence = LookupActivity( NewActivity );
		}
		break;
	case ACT_IDLE:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			DropNade_guess();
			iSequence = LookupActivity( ACT_COMBAT_IDLE );
		}
		else if ( m_flNadeState_guess != ZOMBIE_NADE_READY_guess && m_flNadeState_guess != ZOMBIE_NADE_DROPPED_guess && m_fHasNades_guess )
		{
			iSequence = LookupSequence( "idle_grenade" );
		}
		else
		{
			iSequence = LookupActivity( NewActivity );
		}
		break;
	case ACT_MELEE_ATTACK1:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			iSequence = LookupActivity( ACT_MELEE_ATTACK2 );
		}
		else
		{
			DropNade_guess();
			iSequence = LookupActivity( NewActivity );
		}
		break;
	case ACT_MELEE_ATTACK2:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			DropNade_guess();
			iSequence = LookupActivity( NewActivity );
		}
		else
		{
			iSequence = LookupActivity( ACT_MELEE_ATTACK1 );
		}
		break;
	case ACT_DIESIMPLE:
	case ACT_DIEBACKWARD:
	case ACT_DIEFORWARD:
	case ACT_DIEVIOLENT:
	case ACT_DIE_HEADSHOT:
	case ACT_DIE_CHESTSHOT:
	case ACT_DIE_GUTSHOT:
	case ACT_DIE_BACKSHOT:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			iSequence = LookupSequence( "limp_leg_die" );
		}
		else
		{
			iSequence = LookupActivity( NewActivity );
		}
		break;
	case ACT_TWITCH:
		ALERT( at_console, "Sequnce twitch checking... (number is %i) ", m_iSpawnSequence_guess );
		switch ( m_iSpawnSequence_guess )
		{
		case 29:
		case 30:
		case 32:
			iSequence = LookupSequence( "getup_headshot" );
			ALERT( at_console, "headshot\n" );
			break;
		case 31:
			iSequence = LookupSequence( "getup" );
			ALERT( at_console, "getup\n" );
			break;
		case 33:
			iSequence = LookupSequence( "getup_forward" );
			ALERT( at_console, "forward\n" );
			break;
		default:
			iSequence = LookupActivity( NewActivity );
			ALERT( at_console, "default\n" );
			break;
		}
		// no break in the retail code
	default:
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		{
			m_iUnknown2c0_guess = 0;
			iSequence = LookupActivity( ACT_COMBAT_IDLE );
		}
		else
		{
			iSequence = LookupActivity( NewActivity );
		}
		break;
	}

	if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 && NewActivity == ACT_IDLE )
		m_Activity = ACT_COMBAT_IDLE;
	else
		m_Activity = NewActivity; // Go ahead and set this so it doesn't keep trying when the anim is not present

	// Set to the desired anim, or default anim if the desired is not present
	if ( iSequence > ACTIVITY_NOT_AVAILABLE )
	{
		if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 && NewActivity == ACT_IDLE )
		{
			SetYawSpeed();
		}
		else
		{
			if ( pev->sequence != iSequence || !m_fSequenceLoops )
			{
				pev->frame = 0;
			}

			pev->sequence		= iSequence;	// Set to the reset anim (if it's there)
			ResetSequenceInfo( );
			SetYawSpeed();
		}
	}
	else
	{
		// Not available try to get default anim
		pev->sequence		= 0;	// Set to the reset anim (if it's there)
	}
}

//=========================================================
// StartTask
//=========================================================
void CZombie :: StartTask( Task_t *pTask )
{
	CTalkMonster::StartTask( pTask );

	switch ( pTask->iTask )
	{
	case TASK_DIE:
		if ( !m_fHeadGone_guess )
		{
			SetBodygroup( ZOMBIE_HEAD_GROUP, ZOMBIE_HEAD_HUMAN );
			ALERT( at_console, "Bodygroup head set to human\n" );
			ALERT( at_console, "Head before %d\n", GetBodygroup( ZOMBIE_NADE_GROUP ) );
		}
		DropNade_guess();
		SpawnHeadCrab_guess();
		CBaseMonster::StartTask( pTask );
		break;

	case TASK_ZOMBIE_GET_PATH_TO_ENEMY_CORPSE_guess:
		UTIL_MakeVectors( pev->angles );
		if ( BuildRoute( m_vecEnemyLKP - gpGlobals->v_forward * 50, bits_MF_TO_LOCATION, NULL ) )
		{
			TaskComplete();
			ALERT( at_console, "ZombieGetPathToEnemyCorpse!!\n" );
		}
		else
		{
			ALERT( at_console, "ZombieGetPathToEnemyCorpse failed!!\n" );
			TaskFail();
		}
		TaskComplete();
		break;

	default:
		CTalkMonster::StartTask( pTask );
		break;
	}
}

//=========================================================
// RunTask
//=========================================================
void CZombie :: RunTask( Task_t *pTask )
{
	switch ( pTask->iTask )
	{
	case TASK_MELEE_ATTACK1:
		CTalkMonster::RunTask( pTask );
		break;
	default:
		CTalkMonster::RunTask( pTask );
		break;
	}
}

//=========================================================
// ISoundMask
//=========================================================
int CZombie :: ISoundMask ( void)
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
// Wander - Zombie Edition: an idle zombie picks a random
// spot and walks to it
//=========================================================
void CZombie :: Wander_guess ( void )
{
	if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		return;

	if ( m_flNextWander_guess > gpGlobals->time )
		return;

	Vector vecDest = pev->angles;
	Vector vecForward;
	vecDest.y = RANDOM_FLOAT( -180, 180 ) + pev->ideal_yaw;
	g_engfuncs.pfnAngleVectors( vecDest, vecForward, NULL, NULL );
	vecDest = pev->origin + vecForward * 100;

	if ( BuildRoute( vecDest, bits_MF_TO_LOCATION, NULL ) )
	{
		m_fWandering_guess = 1;
		if ( !MoveToLocation( ACT_WALK, 3, vecDest ) )
		{
			RouteClear();
			Stop();
			SetActivity( ACT_MELEE_ATTACK1 );
		}
		m_flNextWander_guess = gpGlobals->time + RANDOM_LONG( 5, 20 );
		m_flWanderStart_guess = gpGlobals->time;
		WanderDone_guess();
	}
	else
	{
		m_flNextWander_guess = gpGlobals->time + 0.5;
	}
}

void CZombie :: WanderDone_guess ( void )
{
}

//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CZombie :: SetYawSpeed ( void )
{
	int ys;

	if ( m_fRightLegGone_guess == 1 && m_fLeftLegGone_guess == 1 )
		ys = 40;
	else
		ys = 120;

	pev->yaw_speed = ys;
}

int CZombie :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType )
{
	// Take 30% damage from bullets
	if ( bitsDamageType == DMG_BULLET )
	{
		Vector vecDir = pev->origin - (pevInflictor->absmin + pevInflictor->absmax) * 0.5;
		vecDir = vecDir.Normalize();
		float flForce = DamageForce( flDamage );
		pev->velocity = pev->velocity + vecDir * flForce;
		flDamage *= 0.3;
	}

	GetScheduleOfType( SCHED_COMBAT_FACE );

	// HACK HACK -- until we fix this.
	if ( IsAlive() )
		PainSound();
	return CTalkMonster::TakeDamage( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

void CZombie :: PainSound( void )
{
	int pitch = 95 + RANDOM_LONG(0,9);

	if (RANDOM_LONG(0,5) < 2)
	{
		if ( m_fHasNades_guess )
			EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pNadePainSounds_guess[ RANDOM_LONG(0,ARRAYSIZE(pNadePainSounds_guess)-1) ], 1.0, ATTN_NORM, 0, pitch );
		else
			EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pPainSounds[ RANDOM_LONG(0,ARRAYSIZE(pPainSounds)-1) ], 1.0, ATTN_NORM, 0, pitch );
	}
}

void CZombie :: AlertSound( void )
{
	int pitch = 95 + RANDOM_LONG(0,9);

	if ( m_fHasNades_guess )
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pNadeAlertSounds_guess[ RANDOM_LONG(0,ARRAYSIZE(pNadeAlertSounds_guess)-1) ], 1.0, ATTN_NORM, 0, pitch );
	else
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pAlertSounds[ RANDOM_LONG(0,ARRAYSIZE(pAlertSounds)-1) ], 1.0, ATTN_NORM, 0, pitch );
}

void CZombie :: IdleSound( void )
{
	int pitch = 95 + RANDOM_LONG(0,9);

	// Play a random idle sound
	if ( m_fHasNades_guess )
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pNadeIdleSounds_guess[ RANDOM_LONG(0,ARRAYSIZE(pNadeIdleSounds_guess)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
	else
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pIdleSounds[ RANDOM_LONG(0,ARRAYSIZE(pIdleSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
}

void CZombie :: AttackSound( void )
{
	// Play a random attack sound
	if ( m_fHasNades_guess )
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pNadeAttackSounds_guess[ RANDOM_LONG(0,ARRAYSIZE(pNadeAttackSounds_guess)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
	else
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pAttackSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
}

void CZombie :: NadeArmSound_guess( void )
{
	if ( m_fHasNades_guess )
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pNadeArmSounds_guess[ RANDOM_LONG(0,ARRAYSIZE(pNadeArmSounds_guess)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
	else
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pNadeArmSounds_guess[ RANDOM_LONG(0,ARRAYSIZE(pNadeArmSounds_guess)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
}

//=========================================================
// HandleAnimEvent - catches the monster-specific messages
// that occur when tagged animation frames are played.
//=========================================================
void CZombie :: HandleAnimEvent( MonsterEvent_t *pEvent )
{
	switch( pEvent->event )
	{
		case ZOMBIE_AE_ATTACK_RIGHT:
		{
			// do stuff for this event.
	//		ALERT( at_console, "Slash right!\n" );
			CBaseEntity *pHurt = CheckTraceHullAttack( 70, gSkillData.zombieDmgOneSlash, DMG_SLASH );
			if ( pHurt )
			{
				if ( pHurt->pev->flags & (FL_MONSTER|FL_CLIENT) )
				{
					pHurt->pev->punchangle.z = -18;
					pHurt->pev->punchangle.x = 5;
					pHurt->pev->velocity = pHurt->pev->velocity - gpGlobals->v_right * 100;
				}
				// Play a random attack hit sound
				EMIT_SOUND_DYN ( ENT(pev), CHAN_WEAPON, pAttackHitSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackHitSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
			}
			else // Play a random attack miss sound
				EMIT_SOUND_DYN ( ENT(pev), CHAN_WEAPON, pAttackMissSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackMissSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );

			if (RANDOM_LONG(0,1))
				AttackSound();
		}
		break;

		case ZOMBIE_AE_ATTACK_LEFT:
		{
			// do stuff for this event.
	//		ALERT( at_console, "Slash left!\n" );
			CBaseEntity *pHurt = CheckTraceHullAttack( 70, gSkillData.zombieDmgOneSlash, DMG_SLASH );
			if ( pHurt )
			{
				if ( pHurt->pev->flags & (FL_MONSTER|FL_CLIENT) )
				{
					pHurt->pev->punchangle.z = 18;
					pHurt->pev->punchangle.x = 5;
					pHurt->pev->velocity = pHurt->pev->velocity + gpGlobals->v_right * 100;
				}
				EMIT_SOUND_DYN ( ENT(pev), CHAN_WEAPON, pAttackHitSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackHitSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
			}
			else
				EMIT_SOUND_DYN ( ENT(pev), CHAN_WEAPON, pAttackMissSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackMissSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );

			if (RANDOM_LONG(0,1))
				AttackSound();
		}
		break;

		case ZOMBIE_AE_ATTACK_BOTH:
		{
			// do stuff for this event.
			CBaseEntity *pHurt = CheckTraceHullAttack( 70, gSkillData.zombieDmgBothSlash, DMG_SLASH );
			if ( pHurt )
			{
				if ( pHurt->pev->flags & (FL_MONSTER|FL_CLIENT) )
				{
					pHurt->pev->punchangle.x = 5;
					pHurt->pev->velocity = pHurt->pev->velocity + gpGlobals->v_forward * -100;
				}
				EMIT_SOUND_DYN ( ENT(pev), CHAN_WEAPON, pAttackHitSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackHitSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
			}
			else
				EMIT_SOUND_DYN ( ENT(pev), CHAN_WEAPON, pAttackMissSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackMissSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );

			if (RANDOM_LONG(0,1))
				AttackSound();
		}
		break;

		case ZOMBIE_AE_NADE_ARM_guess:
			SetBodygroup( ZOMBIE_NADE_GROUP, ZOMBIE_NADE_GRENADE );
			m_flNadeState_guess = ZOMBIE_NADE_ARMED_guess;
			NadeArmSound_guess();
			break;

		case ZOMBIE_AE_GETUP_DONE_guess:
			SetActivity( ACT_IDLE );
			break;

		case ZOMBIE_AE_FEED_guess:
			if ( pev->health < pev->max_health )
				pev->health += 2;
			{
				Vector vecSpot;
				vecSpot.x = pev->origin.x;
				vecSpot.y = pev->origin.y - 6;
				vecSpot.z = pev->origin.z + 12;
				SpawnBlood( vecSpot, BLOOD_COLOR_RED, 20 );
			}
			break;

		default:
			CTalkMonster::HandleAnimEvent( pEvent );
			break;
	}
}

//=========================================================
// Spawn
//=========================================================
void CZombie :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/zombie.mdl");
	UTIL_SetSize( pev, VEC_HUMAN_HULL_MIN, VEC_HUMAN_HULL_MAX );

	if ( pev->sequence )
	{
		m_iSpawnSequence_guess = pev->sequence;
		ALERT( at_console, "Sequence num = %i\n", m_iSpawnSequence_guess );
	}
	else
		ALERT( at_console, "Sequence num is 0\n" );

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_bloodColor		= BLOOD_COLOR_GREEN;
	pev->health			= gSkillData.zombieHealth;
	pev->view_ofs		= VEC_VIEW;// position of the eyes relative to monster's origin.
	m_flFieldOfView		= 0.5;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;
	m_afCapability		= bits_CAP_DOORS_GROUP;

	MonsterInit();
	m_IdealActivity		= (Activity)78;
	SetUse( &CTalkMonster::FollowerUse );

	m_fHeadGone_guess = 0;
	m_flNextWander_guess = gpGlobals->time;
	m_fHasNades_guess = 0;
	m_fWandering_guess = 0;
	m_flNadeState_guess = ZOMBIE_NADE_READY_guess;
	m_iUnknown2c0_guess = 1;
	SetThink( &CZombie::SetupThink_guess );
}

//=========================================================
// SetupThink - Zombie Edition: body parts by pev->body
//=========================================================
void CZombie :: SetupThink_guess ( void )
{
	pev->nextthink = gpGlobals->time + 0.1;

	if ( pev->body == ZOMBIE_BODY_BARNEY )
	{
		SetBodygroup( ZOMBIE_BODY_GROUP, pev->body );
		SetBodygroup( ZOMBIE_HEAD_GROUP, ZOMBIE_HEAD_BARNEY );
	}
	else if ( pev->body == ZOMBIE_BODY_GRUNT )
	{
		SetBodygroup( ZOMBIE_BODY_GROUP, pev->body );
		SetBodygroup( ZOMBIE_HEAD_GROUP, ZOMBIE_HEAD_GRUNT );
	}
	else if ( pev->body == ZOMBIE_BODY_GRUNT2 )
	{
		SetBodygroup( ZOMBIE_BODY_GROUP, pev->body );
		SetBodygroup( ZOMBIE_HEAD_GROUP, ZOMBIE_HEAD_GRUNT2 );
		ALERT( at_console, "Grunt2 Zombie!\n" );
		m_fHasNades_guess = 1;
	}
	else if ( pev->body == ZOMBIE_BODY_MASSN )
	{
		SetBodygroup( ZOMBIE_HEAD_GROUP, ZOMBIE_HEAD_BARNEY );
		SetBodygroup( ZOMBIE_BODY_GROUP, ZOMBIE_BODY_MASSN );
	}
	else
	{
		SetBodygroup( ZOMBIE_BODY_GROUP, ZOMBIE_BODY_SCIENTIST );
		SetBodygroup( ZOMBIE_HEAD_GROUP, ZOMBIE_HEAD_SCIENTIST );
		ALERT( at_console, "Scientist Zombie!\n" );
	}

	SetActivity( ACT_TWITCH );
	pev->nextthink = gpGlobals->time + 1;
	TalkInit();
	SetThink( &CBaseMonster::MonsterInitThink );
}

void CZombie :: WanderStart_guess ( void )
{
	SetThink( &CBaseMonster::MonsterInitThink );
	Wander_guess();
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CZombie :: Precache()
{
	int i;

	PRECACHE_MODEL("models/zombie.mdl");

	for ( i = 0; i < ARRAYSIZE( pAttackHitSounds ); i++ )
		PRECACHE_SOUND((char *)pAttackHitSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pAttackMissSounds ); i++ )
		PRECACHE_SOUND((char *)pAttackMissSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pAttackSounds ); i++ )
		PRECACHE_SOUND((char *)pAttackSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pIdleSounds ); i++ )
		PRECACHE_SOUND((char *)pIdleSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pAlertSounds ); i++ )
		PRECACHE_SOUND((char *)pAlertSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pPainSounds ); i++ )
		PRECACHE_SOUND((char *)pPainSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pNadeAttackSounds_guess ); i++ )
		PRECACHE_SOUND((char *)pNadeAttackSounds_guess[i]);

	for ( i = 0; i < ARRAYSIZE( pNadeIdleSounds_guess ); i++ )
		PRECACHE_SOUND((char *)pNadeIdleSounds_guess[i]);

	for ( i = 0; i < ARRAYSIZE( pNadeAlertSounds_guess ); i++ )
		PRECACHE_SOUND((char *)pNadeAlertSounds_guess[i]);

	for ( i = 0; i < ARRAYSIZE( pNadePainSounds_guess ); i++ )
		PRECACHE_SOUND((char *)pNadePainSounds_guess[i]);

	for ( i = 0; i < ARRAYSIZE( pNadeArmSounds_guess ); i++ )
		PRECACHE_SOUND((char *)pNadeArmSounds_guess[i]);

	// every new zombie must call this, otherwise
	// when a level is loaded, nobody will talk (time is reset to 0)
	TalkInit();
	CTalkMonster::Precache();
}

IMPLEMENT_CUSTOM_SCHEDULES( CZombie, CTalkMonster );

// Init talk data
void CZombie :: TalkInit()
{
	CTalkMonster::TalkInit();

	if ( !m_fHasNades_guess )
	{
		m_szGrp[TLK_ANSWER]  =	"ZOM_ANSWER";
		m_szGrp[TLK_QUESTION] =	"ZOM_QUESTION";
		m_szGrp[TLK_IDLE] =		"ZOM_IDLE";
		m_szGrp[TLK_STARE] =		"ZOM_STARE";
		m_szGrp[TLK_USE] =		"ZOM_OK";
		m_szGrp[TLK_UNUSE] =	"ZOM_WAIT";
		m_szGrp[TLK_STOP] =		"ZOM_STOP";
		m_szGrp[TLK_NOSHOOT] =	"ZOM_SCARED";
		m_szGrp[TLK_HELLO] =	"ZOM_HELLO";
		m_szGrp[TLK_PLHURT1] =	"!ZOM_CUREA";
		m_szGrp[TLK_PLHURT2] =	"!ZOM_CUREB";
		m_szGrp[TLK_PLHURT3] =	"!ZOM_CUREC";
		m_szGrp[TLK_PHELLO] =	NULL;
		m_szGrp[TLK_PIDLE] =	NULL;
		m_szGrp[TLK_PQUESTION] = "ZOM_PQUEST";
		m_szGrp[TLK_SMELL] =	"ZOM_SMELL";
		m_szGrp[TLK_WOUND] =	"ZOM_WOUND";
		m_szGrp[TLK_MORTAL] =	"ZOM_MORTAL";
	}

	m_voicePitch = 100;
}

//=========================================================
// IgnoreConditions
//=========================================================
int CZombie::IgnoreConditions ( void )
{
	int iIgnore = CBaseMonster::IgnoreConditions();

	if ((m_Activity == ACT_MELEE_ATTACK1) || (m_Activity == ACT_MELEE_ATTACK1))
	{
#if 0
		if (pev->health < 20)
			iIgnore |= (bits_COND_LIGHT_DAMAGE|bits_COND_HEAVY_DAMAGE);
		else
#endif			
		if (m_flNextFlinch >= gpGlobals->time)
			iIgnore |= (bits_COND_LIGHT_DAMAGE|bits_COND_HEAVY_DAMAGE);
	}

	if ((m_Activity == ACT_SMALL_FLINCH) || (m_Activity == ACT_BIG_FLINCH))
	{
		if (m_flNextFlinch < gpGlobals->time)
			m_flNextFlinch = gpGlobals->time + ZOMBIE_FLINCH_DELAY;
	}

	return iIgnore;
	
}

Schedule_t* CZombie :: GetScheduleOfType ( int Type )
{
	Schedule_t *psched;

	switch( Type )
	{
	case SCHED_IDLE_STAND:
	case SCHED_TARGET_FACE:
		// call base class default so that talking works
		psched = CTalkMonster::GetScheduleOfType(Type);
		return slZoFaceTarget;

	case SCHED_TARGET_CHASE:
		return slZoFollow;

	case SCHED_UNKNOWN_B_guess:
		psched = CTalkMonster::GetScheduleOfType(Type);
		if (psched == slIdleZoStand)
			return slIdleZoStand;
		else
			return psched;

	case SCHED_VICTORY_DANCE:
		return slZombieVictoryDance;
	}

	return CTalkMonster::GetScheduleOfType( Type );
}

//=========================================================
// IsFacing - is the entity looking at the reference point
//=========================================================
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

//=========================================================
// GetSchedule
//=========================================================
Schedule_t *CZombie :: GetSchedule ( void )
{
	if ( HasConditions( bits_COND_ENEMY_DEAD ) && FOkToSpeak() )
	{
		PlaySentence( "ZOM_KILL", 4, VOL_NORM, ATTN_NORM );
	}

	switch( m_MonsterState )
	{
	case MONSTERSTATE_COMBAT:
		if ( !HasConditions( bits_COND_ENEMY_DEAD ) && HasConditions( bits_COND_NEW_ENEMY ) && HasConditions( bits_COND_LIGHT_DAMAGE ) )
		{
			return GetScheduleOfType( SCHED_SMALL_FLINCH );
		}
		break;

	case MONSTERSTATE_ALERT:
	case MONSTERSTATE_IDLE:
		if ( m_hEnemy != NULL && !IsFacing( m_hEnemy->pev, pev->origin ) )
		{
			return GetScheduleOfType( SCHED_COMBAT_FACE );
		}

		if ( m_hEnemy == NULL && IsFollowing() )
		{
			if ( !m_hTargetEnt->IsAlive() )
			{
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

		// try to say something about smells
		TrySmellTalk();

		if ( m_MonsterState == MONSTERSTATE_IDLE && !HasConditions( bits_COND_HEAR_SOUND | bits_COND_SEE_CLIENT ) &&
			pev->velocity == Vector( 0, 0, 0 ) )
		{
			Wander_guess();
		}
		break;
	}

	return CTalkMonster::GetSchedule();
}

MONSTERSTATE CZombie :: GetIdealState ( void )
{
	return CTalkMonster::GetIdealState();
}

void CZombie::DeclineFollowing( void )
{
	PlaySentence( "ZOM_POK", 2, VOL_NORM, ATTN_NORM );
}

//=========================================================
// SpawnHeadCrab - Zombie Edition: the crab leaves a dying
// zombie that still has its head
//=========================================================
void CZombie :: SpawnHeadCrab_guess ( void )
{
	if ( !m_fHeadGone_guess )
	{
		m_fHeadGone_guess = 1;
		m_iUnknown2c0_guess = 0;

		CBaseEntity *pCrab = CBaseEntity::Create( "monster_headcrab", pev->origin + Vector( 0, 0, 65 ), pev->angles, ENT(pev) );
		pCrab->pev->velocity = Vector( RANDOM_FLOAT( -100, 100 ), RANDOM_FLOAT( -100, 100 ), RANDOM_FLOAT( 200, 300 ) );
	}
}

//=========================================================
// DEAD ZOMBIE PROP
//=========================================================
class CDeadZombie : public CZombie
{
public:
	void Spawn( void );
	void Precache( void ) { return; }
	int	Classify ( void ) { return	CLASS_ALIEN_MONSTER; }
};

LINK_ENTITY_TO_CLASS( monster_zombie_dead, CDeadZombie );

//=========================================================
// ********** DeadZombie SPAWN **********
//=========================================================
void CDeadZombie :: Spawn( void )
{
	Precache();
	SET_MODEL(ENT(pev), "models/zombie_body.mdl");
	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	pev->effects		= 0;
	pev->sequence		= 0;
	pev->health			= 8;
	m_bloodColor		= BLOOD_COLOR_GREEN;
	ALERT( at_console, "Setting Sequence..." );
	SetSequenceByName( "dieheadshot" );

	ALERT( at_console, "Sequence setted" );
}
