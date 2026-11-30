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
// hlze_claws.h
//
// Zombie Edition: weapon_claws, the zombie's claws.
//

#ifndef HLZE_CLAWS_H
#define HLZE_CLAWS_H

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
	// TODO: unconfirmed name
	int Fire( int iUnused );
	BOOL Deploy( void );
	void Holster( int skiplocal = 0 );
	void Reload( void ) {}
	void WeaponIdle( void );
	int m_iSwing;
	TraceResult m_trHit;
	// TODO: unconfirmed names
	float m_flSpitSpeed;
	int m_fCanSwing;

	virtual BOOL UseDecrement( void )
	{
		return FALSE;
	}
private:
	unsigned short m_usClaws;
};

#endif // HLZE_CLAWS_H
