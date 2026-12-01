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
// hlze_babycrab.h
//
// Zombie Edition: weapon_babycrab, a headcrab carried as a weapon (name ours).
//

#ifndef HLZE_BABYCRAB_H
#define HLZE_BABYCRAB_H

class CBabyCrabGun : public CBasePlayerWeapon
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
	void Reload( void );

	virtual BOOL UseDecrement( void )
	{
		return FALSE;
	}

	// TODO: unconfirmed name (CHgun's recharge member has it)
	float m_flRechargeTime;

private:
	// TODO: unconfirmed name; it plays events/snarkfire.sc, CSqueak's m_usSnarkFire
	unsigned short m_usBabyCrabFire;
};

#endif // HLZE_BABYCRAB_H
