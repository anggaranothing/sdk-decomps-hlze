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
// hlze_barnaclegun.h
//
// Zombie Edition: weapon_barnaclegun, a torn-off barnacle that spits.
//

#ifndef HLZE_BARNACLEGUN_H
#define HLZE_BARNACLEGUN_H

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

#endif // HLZE_BARNACLEGUN_H
