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
// Zombie Edition: monster_fast_zombie, a leaping zombie that fades from sight on hard skill

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"schedule.h"
#include	"soundent.h"

//=========================================================
// Monster's Anim Events Go Here
//=========================================================
#define	FZOMBIE_AE_ATTACK_LEFT		1
#define	FZOMBIE_AE_ATTACK_RIGHT		2
#define	FZOMBIE_AE_JUMP				3

#define	FZOMBIE_JUMP_HEIGHT			160

enum
{
	SCHED_FZOMBIE_EXPOSED = LAST_COMMON_SCHEDULE + 1,
	SCHED_FZOMBIE_JUMP,
	SCHED_FZOMBIE_JUMPATTACK,
	SCHED_FZOMBIE_JUMPLAND,
};

enum
{
	TASK_FZOMBIE_JUMPATTACK = LAST_COMMON_TASK + 1,
};

class CFZombie : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed( void );
	int  Classify ( void );
	void HandleAnimEvent( MonsterEvent_t *pEvent );
	int  IgnoreConditions ( void );
	int  ISoundMask( void );
	void DeathSound( void );
	void IdleSound( void );

	BOOL CheckRangeAttack1 ( float flDot, float flDist );
	BOOL CheckRangeAttack2 ( float flDot, float flDist );
	void RunAI( void );
	void StartTask( Task_t *pTask );
	void RunTask( Task_t *pTask );
	Schedule_t *GetSchedule( void );
	Schedule_t *GetScheduleOfType( int Type );

	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );
	static	TYPEDESCRIPTION m_SaveData[];

	CUSTOM_SCHEDULES;

	static const char *pAttackHitSounds[];
	static const char *pAttackMissSounds[];

	// TODO: unknown purpose
	int		m_iUnknown2c8;
	float	m_flDiviation;
	float	m_flNextJump;
	Vector	m_vecJumpVelocity;
	// TODO: unknown purpose
	int		m_iUnknown2e0[ 5 ];
	int		m_iTargetRanderamt;
	int		m_iFrustration;
};

LINK_ENTITY_TO_CLASS( monster_fast_zombie, CFZombie );

TYPEDESCRIPTION	CFZombie::m_SaveData[] =
{
	DEFINE_FIELD( CFZombie, m_flDiviation, FIELD_FLOAT ),
	DEFINE_FIELD( CFZombie, m_flNextJump, FIELD_TIME ),
	DEFINE_FIELD( CFZombie, m_vecJumpVelocity, FIELD_VECTOR ),
	DEFINE_FIELD( CFZombie, m_iTargetRanderamt, FIELD_INTEGER ),
	DEFINE_FIELD( CFZombie, m_iFrustration, FIELD_INTEGER ),
};

IMPLEMENT_SAVERESTORE( CFZombie, CBaseMonster );

const char *CFZombie::pAttackHitSounds[] =
{
	"zombie/claw_strike1.wav",
	"zombie/claw_strike2.wav",
	"zombie/claw_strike3.wav",
};

const char *CFZombie::pAttackMissSounds[] =
{
	"zombie/claw_miss1.wav",
	"zombie/claw_miss2.wav",
};


void CFZombie :: DeathSound( void )
{
}


void CFZombie :: IdleSound( void )
{
}


int CFZombie :: ISoundMask( void )
{
	return	bits_SOUND_COMBAT	|
			bits_SOUND_WORLD	|
			bits_SOUND_PLAYER	|
			bits_SOUND_DANGER;
}


int	CFZombie :: Classify ( void )
{
	return	CLASS_ALIEN_MONSTER;
}


void CFZombie :: SetYawSpeed ( void )
{
	int ys;

	switch ( m_Activity )
	{
	case ACT_TURN_LEFT:
	case ACT_TURN_RIGHT:
		ys = 360;
		break;
	default:
		ys = 360;
		break;
	}

	pev->yaw_speed = ys;
}


void CFZombie :: HandleAnimEvent( MonsterEvent_t *pEvent )
{
	switch( pEvent->event )
	{
		case FZOMBIE_AE_JUMP:
		{
			UTIL_MakeAimVectors( pev->angles );
			pev->movetype = MOVETYPE_TOSS;
			pev->flags &= ~FL_ONGROUND;
			pev->velocity = m_vecJumpVelocity;
			m_flNextJump = gpGlobals->time + 3.0;
		}
		break;

		case FZOMBIE_AE_ATTACK_RIGHT:
		{
			// do stuff for this event.
			ALERT( at_console, "Slash right!\n" );
			CBaseEntity *pHurt = CheckTraceHullAttack( 70, gSkillData.zombieDmgOneSlash + 10, DMG_SLASH );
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
		}
		break;

		case FZOMBIE_AE_ATTACK_LEFT:
		{
			// do stuff for this event.
			ALERT( at_console, "Slash left!\n" );
			CBaseEntity *pHurt = CheckTraceHullAttack( 70, gSkillData.zombieDmgOneSlash + 10, DMG_SLASH );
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
		}
		break;

		default:
			CBaseMonster::HandleAnimEvent( pEvent );
			break;
	}
}


void CFZombie :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/fastzombie.mdl");
	UTIL_SetSize( pev, Vector( -16, -16, 0 ), Vector( 16, 16, 72 ) );

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_bloodColor		= BLOOD_COLOR_YELLOW;
	pev->effects		= 0;
	pev->health			= 60;
	m_flFieldOfView		= -0.7;
	m_MonsterState		= MONSTERSTATE_NONE;
	m_afCapability		= bits_CAP_MELEE_ATTACK1 | bits_CAP_DOORS_GROUP;
	pev->friction		= 1.0;
	m_iTargetRanderamt	= 20;

	MonsterInit();
}


void CFZombie :: Precache()
{
	PRECACHE_MODEL("models/fastzombie.mdl");

	PRECACHE_SOUND("zombie/claw_strike1.wav");
	PRECACHE_SOUND("zombie/claw_strike2.wav");
	PRECACHE_SOUND("zombie/claw_strike3.wav");
	PRECACHE_SOUND("zombie/claw_miss1.wav");
	PRECACHE_SOUND("zombie/claw_miss2.wav");
	PRECACHE_SOUND("debris/beamstart1.wav");
}


//=========================================================
// AI Schedules Specific to this monster
//=========================================================

Task_t	tlFZombieFail[] =
{
	{ TASK_STOP_MOVING,			0				},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE	},
	{ TASK_WAIT_FACE_ENEMY,		(float)2		},
	{ TASK_SET_SCHEDULE,		(float)SCHED_CHASE_ENEMY	},
};

Schedule_t	slFZombieFail[] =
{
	{
		tlFZombieFail,
		ARRAYSIZE ( tlFZombieFail ),
		bits_COND_LIGHT_DAMAGE		|
		bits_COND_HEAVY_DAMAGE		|
		bits_COND_CAN_MELEE_ATTACK1	|
		bits_COND_PROVOKED			|
		bits_COND_HEAR_SOUND,

		bits_SOUND_PLAYER			|
		bits_SOUND_DANGER,
		"FZombieFail"
	},
};

Task_t	tlFZombieExposed[] =
{
	{ TASK_STOP_MOVING,			0							},
	{ TASK_RANGE_ATTACK1,		(float)0					},
	{ TASK_SET_FAIL_SCHEDULE,	(float)SCHED_FZOMBIE_JUMP	},
	{ TASK_SET_SCHEDULE,		(float)SCHED_TAKE_COVER_FROM_ENEMY	},
};

Schedule_t	slFZombieExposed[] =
{
	{
		tlFZombieExposed,
		ARRAYSIZE ( tlFZombieExposed ),
		bits_COND_CAN_MELEE_ATTACK1,
		0,
		"FZombieExposed"
	},
};

Task_t	tlFZombieTakeCoverFromEnemy[] =
{
	{ TASK_STOP_MOVING,				(float)0							},
	{ TASK_WAIT,					(float)0.2							},
	{ TASK_SET_FAIL_SCHEDULE,		(float)SCHED_MELEE_ATTACK1			},
	{ TASK_FIND_COVER_FROM_ENEMY,	(float)0							},
	{ TASK_RUN_PATH,				(float)0							},
	{ TASK_WAIT_FOR_MOVEMENT,		(float)0							},
	{ TASK_REMEMBER,				(float)bits_MEMORY_INCOVER			},
	{ TASK_FACE_ENEMY,				(float)0							},
};

Schedule_t	slFZombieTakeCoverFromEnemy[] =
{
	{
		tlFZombieTakeCoverFromEnemy,
		ARRAYSIZE ( tlFZombieTakeCoverFromEnemy ),
		bits_COND_CAN_MELEE_ATTACK1	|
		bits_COND_NEW_ENEMY			|
		bits_COND_HEAR_SOUND,

		bits_SOUND_DANGER,
		"FZombieTakeCoverFromEnemy"
	},
};

Task_t	tlFZombieTakeCoverFromEnemy2[] =
{
	{ TASK_STOP_MOVING,					(float)0							},
	{ TASK_WAIT,						(float)0.2							},
	{ TASK_FACE_ENEMY,					(float)0							},
	{ TASK_SET_FAIL_SCHEDULE,			(float)SCHED_MELEE_ATTACK1			},
	{ TASK_FIND_FAR_NODE_COVER_FROM_ENEMY,	(float)384						},
	{ TASK_RUN_PATH,					(float)0							},
	{ TASK_WAIT_FOR_MOVEMENT,			(float)0							},
	{ TASK_REMEMBER,					(float)bits_MEMORY_INCOVER			},
	{ TASK_FACE_ENEMY,					(float)0							},
};

Schedule_t	slFZombieTakeCoverFromEnemy2[] =
{
	{
		tlFZombieTakeCoverFromEnemy2,
		ARRAYSIZE ( tlFZombieTakeCoverFromEnemy2 ),
		bits_COND_CAN_MELEE_ATTACK2	|
		bits_COND_NEW_ENEMY			|
		bits_COND_HEAR_SOUND,

		bits_SOUND_DANGER,
		"FZombieTakeCoverFromEnemy2"
	},
};

Task_t	tlFZombieTakeCoverFromBestSound[] =
{
	{ TASK_SET_FAIL_SCHEDULE,			(float)SCHED_FZOMBIE_JUMP	},
	{ TASK_STOP_MOVING,					(float)0					},
	{ TASK_FIND_COVER_FROM_BEST_SOUND,	(float)0					},
	{ TASK_RUN_PATH,					(float)0					},
	{ TASK_WAIT_FOR_MOVEMENT,			(float)0					},
	{ TASK_REMEMBER,					(float)bits_MEMORY_INCOVER	},
	{ TASK_TURN_LEFT,					(float)179					},
};

Schedule_t	slFZombieTakeCoverFromBestSound[] =
{
	{
		tlFZombieTakeCoverFromBestSound,
		ARRAYSIZE ( tlFZombieTakeCoverFromBestSound ),
		bits_COND_NEW_ENEMY,
		0,
		"FZombieTakeCoverFromBestSound"
	},
};

Task_t	tlFZombieHide[] =
{
	{ TASK_STOP_MOVING,			0						},
	{ TASK_SET_ACTIVITY,		(float)ACT_IDLE			},
	{ TASK_WAIT,				(float)2				},
	{ TASK_SET_SCHEDULE,		(float)SCHED_CHASE_ENEMY	},
};

Schedule_t	slFZombieHide[] =
{
	{
		tlFZombieHide,
		ARRAYSIZE ( tlFZombieHide ),
		bits_COND_NEW_ENEMY			|
		bits_COND_SEE_ENEMY			|
		bits_COND_SEE_FEAR			|
		bits_COND_LIGHT_DAMAGE		|
		bits_COND_HEAVY_DAMAGE		|
		bits_COND_PROVOKED			|
		bits_COND_HEAR_SOUND,

		bits_SOUND_DANGER,
		"FZombieHide"
	},
};

Task_t	tlFZombieHunt[] =
{
	{ TASK_GET_PATH_TO_ENEMY,	(float)0	},
	{ TASK_RUN_PATH,			(float)0	},
	{ TASK_WAIT_FOR_MOVEMENT,	(float)0	},
};

Schedule_t	slFZombieHunt[] =
{
	{
		tlFZombieHunt,
		ARRAYSIZE ( tlFZombieHunt ),
		bits_COND_CAN_MELEE_ATTACK1	|
		bits_COND_NEW_ENEMY			|
		bits_COND_HEAR_SOUND,

		bits_SOUND_DANGER,
		"FZombieHunt"
	},
};

Task_t	tlFZombieJump[] =
{
	{ TASK_STOP_MOVING,			(float)0						},
	{ TASK_PLAY_SEQUENCE,		(float)ACT_HOP					},
	{ TASK_SET_SCHEDULE,		(float)SCHED_FZOMBIE_JUMPATTACK	},
};

Schedule_t	slFZombieJump[] =
{
	{
		tlFZombieJump,
		ARRAYSIZE ( tlFZombieJump ),
		0,
		0,
		"FZombieJump"
	},
};

Task_t	tlFZombieJumpAttack[] =
{
	{ TASK_SET_FAIL_SCHEDULE,	(float)SCHED_FZOMBIE_JUMPLAND	},
	{ TASK_FZOMBIE_JUMPATTACK,	(float)0						},
};

Schedule_t	slFZombieJumpAttack[] =
{
	{
		tlFZombieJumpAttack,
		ARRAYSIZE ( tlFZombieJumpAttack ),
		0,
		0,
		"FZombieJumpAttack"
	},
};

Task_t	tlFZombieJumpLand[] =
{
	{ TASK_SET_FAIL_SCHEDULE,			(float)SCHED_FZOMBIE_EXPOSED		},
	{ TASK_SET_ACTIVITY,				(float)ACT_IDLE						},
	{ TASK_REMEMBER,					(float)(int)bits_MEMORY_CUSTOM1		},
	{ TASK_FIND_NODE_COVER_FROM_ENEMY,	(float)0							},
	{ TASK_RUN_PATH,					(float)0							},
	{ TASK_FORGET,						(float)(int)bits_MEMORY_CUSTOM1		},
	{ TASK_WAIT_FOR_MOVEMENT,			(float)0							},
	{ TASK_REMEMBER,					(float)bits_MEMORY_INCOVER			},
	{ TASK_FACE_ENEMY,					(float)0							},
	{ TASK_SET_FAIL_SCHEDULE,			(float)SCHED_MELEE_ATTACK1			},
};

Schedule_t	slFZombieJumpLand[] =
{
	{
		tlFZombieJumpLand,
		ARRAYSIZE ( tlFZombieJumpLand ),
		0,
		0,
		"FZombieJumpLand"
	},
};

DEFINE_CUSTOM_SCHEDULES( CFZombie )
{
	slFZombieFail,
	slFZombieExposed,
	slFZombieTakeCoverFromEnemy,
	slFZombieTakeCoverFromEnemy2,
	slFZombieTakeCoverFromBestSound,
	slFZombieHide,
	slFZombieHunt,
	slFZombieJump,
	slFZombieJumpAttack,
	slFZombieJumpLand,
};

IMPLEMENT_CUSTOM_SCHEDULES( CFZombie, CBaseMonster );


BOOL CFZombie :: CheckRangeAttack1 ( float flDot, float flDist )
{
	if ( m_flNextJump < gpGlobals->time && ( flDist <= 128 || HasMemory( bits_MEMORY_CUSTOM1 ) ) && m_hEnemy != NULL )
	{
		TraceResult tr;
		Vector vecApex = pev->origin + Vector( RANDOM_FLOAT( -64, 64 ), RANDOM_FLOAT( -64, 64 ), FZOMBIE_JUMP_HEIGHT );

		// is there room to leap up there?
		UTIL_TraceHull( pev->origin + Vector( 0, 0, 36 ), vecApex + Vector( 0, 0, 36 ), dont_ignore_monsters, human_hull, ENT(pev), &tr );

		if ( !tr.fStartSolid && tr.flFraction >= 1.0 )
		{
			float flGravity = CVAR_GET_FLOAT( "sv_gravity" );
			float flScale = (float)sqrt( FZOMBIE_JUMP_HEIGHT / (0.5 * flGravity) ) * flGravity / FZOMBIE_JUMP_HEIGHT;

			m_vecJumpVelocity = (vecApex - pev->origin) * flScale;
			return TRUE;
		}
	}

	return FALSE;
}


BOOL CFZombie :: CheckRangeAttack2 ( float flDot, float flDist )
{
	if ( m_hEnemy->pev->flags & FL_ONGROUND )
	{
		if ( m_flNextJump < gpGlobals->time && !HasConditions( bits_COND_ENEMY_OCCLUDED ) && flDist <= 512 )
			return TRUE;

		if ( m_flNextJump < gpGlobals->time && ( flDist <= 128 || HasMemory( bits_MEMORY_CUSTOM1 ) ) && m_hEnemy != NULL )
		{
			TraceResult tr;
			Vector vecApex = pev->origin + Vector( RANDOM_FLOAT( -64, 64 ), RANDOM_FLOAT( -64, 64 ), FZOMBIE_JUMP_HEIGHT );

			// is there room to leap up there?
			UTIL_TraceHull( pev->origin + Vector( 0, 0, 36 ), vecApex + Vector( 0, 0, 36 ), dont_ignore_monsters, human_hull, ENT(pev), &tr );

			if ( !tr.fStartSolid && tr.flFraction >= 1.0 )
			{
				float flGravity = CVAR_GET_FLOAT( "sv_gravity" );
				float flScale = (float)sqrt( FZOMBIE_JUMP_HEIGHT / (0.5 * flGravity) ) * flGravity / FZOMBIE_JUMP_HEIGHT;

				m_vecJumpVelocity = (vecApex - pev->origin) * flScale;
				return TRUE;
			}
		}
	}

	return FALSE;
}


void CFZombie :: RunAI( void )
{
	CBaseMonster :: RunAI();

	// on hard skill a zombie standing its ground fades from sight
	if ( g_iSkillLevel == SKILL_HARD && m_hEnemy != NULL && !pev->deadflag && m_Activity != ACT_RUN && (pev->flags & FL_ONGROUND) )
		m_iTargetRanderamt = 20;
	else
		m_iTargetRanderamt = 255;

	if ( pev->renderamt > m_iTargetRanderamt )
	{
		if ( pev->renderamt == 255 )
			EMIT_SOUND_DYN( ENT(pev), CHAN_BODY, "debris/beamstart1.wav", 0.2, ATTN_NORM, 0, PITCH_NORM );

		pev->renderamt = max( pev->renderamt - 50, m_iTargetRanderamt );
		pev->rendermode = kRenderTransTexture;
	}
	else if ( pev->renderamt < m_iTargetRanderamt )
	{
		pev->renderamt = min( pev->renderamt + 50, m_iTargetRanderamt );
		if ( pev->renderamt == 255 )
			pev->rendermode = kRenderNormal;
	}
}


void CFZombie :: StartTask( Task_t *pTask )
{
	switch ( pTask->iTask )
	{
	case TASK_RANGE_ATTACK2:
		if ( !HasConditions( bits_COND_TASK_FAILED ) )
			m_iTaskStatus = TASKSTATUS_COMPLETE;

		GetScheduleOfType( SCHED_FZOMBIE_JUMP );
		break;

	case TASK_FZOMBIE_JUMPATTACK:
		break;

	default:
		CBaseMonster :: StartTask( pTask );
		break;
	}
}


void CFZombie :: RunTask( Task_t *pTask )
{
	if ( pTask->iTask == TASK_MELEE_ATTACK1 )
	{
		CBaseMonster :: RunTask( pTask );
	}
	else if ( pTask->iTask == TASK_FZOMBIE_JUMPATTACK )
	{
		MakeIdealYaw( m_vecEnemyLKP );
		ChangeYaw( pev->yaw_speed );

		if ( m_fSequenceFinished )
		{
			if ( pev->velocity.z > 0 )
			{
				pev->sequence = LookupSequence( "fly_up" );
			}
			else
			{
				pev->sequence = LookupSequence( "fly_down" );
				pev->frame = 0;
			}

			ResetSequenceInfo();
			SetYawSpeed();
		}

		if ( (pev->flags & FL_ONGROUND) && !HasConditions( bits_COND_TASK_FAILED ) )
			m_iTaskStatus = TASKSTATUS_COMPLETE;
	}
	else
	{
		CBaseMonster :: RunTask( pTask );
	}
}


Schedule_t *CFZombie :: GetSchedule( void )
{
	switch ( m_MonsterState )
	{
	case MONSTERSTATE_COMBAT:
		if ( !HasConditions( bits_COND_ENEMY_DEAD ) )
		{
			if ( pev->movetype == MOVETYPE_TOSS )
			{
				if ( pev->flags & FL_ONGROUND )
				{
					pev->movetype = MOVETYPE_STEP;
					return GetScheduleOfType( SCHED_FZOMBIE_JUMPLAND );
				}

				return GetScheduleOfType( SCHED_FZOMBIE_JUMP );
			}

			if ( HasConditions( bits_COND_HEAR_SOUND ) )
			{
				CSound *pSound = PBestSound();

				if ( pSound && (pSound->m_iType & bits_SOUND_DANGER) )
					return GetScheduleOfType( SCHED_TAKE_COVER_FROM_BEST_SOUND );
			}

			if ( HasConditions( bits_COND_LIGHT_DAMAGE ) )
				m_iFrustration++;
			if ( HasConditions( bits_COND_HEAVY_DAMAGE ) )
				m_iFrustration++;
			if ( HasConditions( bits_COND_CAN_MELEE_ATTACK1 ) )
				return GetScheduleOfType( SCHED_MELEE_ATTACK1 );
		}
		break;

	case MONSTERSTATE_IDLE:
	case MONSTERSTATE_ALERT:
		if ( HasConditions( bits_COND_HEAR_SOUND ) )
		{
			CSound *pSound = PBestSound();

			if ( pSound )
			{
				if ( pSound->m_iType & bits_SOUND_DANGER )
					return GetScheduleOfType( SCHED_TAKE_COVER_FROM_BEST_SOUND );
				if ( pSound->m_iType & bits_SOUND_COMBAT )
					return GetScheduleOfType( SCHED_INVESTIGATE_SOUND );
			}
		}
		break;
	}

	return CBaseMonster :: GetSchedule();
}


Schedule_t *CFZombie :: GetScheduleOfType( int Type )
{
	switch ( Type )
	{
	case SCHED_TAKE_COVER_FROM_ENEMY:
		if ( pev->health > 30 )
			return slFZombieTakeCoverFromEnemy;
		else
			return slFZombieTakeCoverFromEnemy2;

	case SCHED_TAKE_COVER_FROM_BEST_SOUND:
		return slFZombieTakeCoverFromBestSound;

	case SCHED_FZOMBIE_EXPOSED:
		return slFZombieExposed;

	case SCHED_FAIL:
		if ( m_MonsterState == MONSTERSTATE_COMBAT )
			return slFZombieFail;
		break;

	case SCHED_ALERT_STAND:
		if ( m_MonsterState == MONSTERSTATE_COMBAT )
			return slFZombieHide;
		break;

	case SCHED_CHASE_ENEMY:
		return slFZombieHunt;

	case SCHED_FZOMBIE_JUMPLAND:
		return slFZombieJumpLand;

	case SCHED_MELEE_ATTACK2:
	case SCHED_FZOMBIE_JUMP:
	case SCHED_FZOMBIE_JUMPATTACK:
		return slFZombieJumpAttack;
	}

	return CBaseMonster :: GetScheduleOfType( Type );
}


int CFZombie :: IgnoreConditions ( void )
{
	return CBaseMonster::IgnoreConditions();
}
