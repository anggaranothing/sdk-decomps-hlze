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
//  parsemsg.cpp
//
typedef unsigned char byte;
#define true 1

static byte *gpBuf;
static int giSize;
static int giRead;
static int giBadRead;

void BEGIN_READ( void *buf, int size )
{
	giRead = 0;
	giBadRead = 0;
	giSize = size;
	gpBuf = (byte*)buf;
}


int READ_CHAR( void )
{
	int     c;
	
	if (giRead + 1 > giSize)
	{
		giBadRead = true;
		return -1;
	}
		
	c = (signed char)gpBuf[giRead];
	giRead++;
	
	return c;
}

int READ_BYTE( void )
{
	int     c;
	
	if (giRead+1 > giSize)
	{
		giBadRead = true;
		return -1;
	}
		
	c = (unsigned char)gpBuf[giRead];
	giRead++;
	
	return c;
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (672 bytes, 30 relocations, 2 absolute).
void HLZE_DeadStandIn09( int *p )
{
	giBadRead = 1;
	giRead = 2;
	HLZE_DeadStandIn09( p + 1 );
	HLZE_DeadStandIn09( p + 2 );
	HLZE_DeadStandIn09( p + 3 );
	HLZE_DeadStandIn09( p + 4 );
	HLZE_DeadStandIn09( p + 5 );
	HLZE_DeadStandIn09( p + 6 );
	HLZE_DeadStandIn09( p + 7 );
	HLZE_DeadStandIn09( p + 8 );
	HLZE_DeadStandIn09( p + 9 );
	HLZE_DeadStandIn09( p + 10 );
	HLZE_DeadStandIn09( p + 11 );
	HLZE_DeadStandIn09( p + 12 );
	HLZE_DeadStandIn09( p + 13 );
	HLZE_DeadStandIn09( p + 14 );
	HLZE_DeadStandIn09( p + 15 );
	HLZE_DeadStandIn09( p + 16 );
	HLZE_DeadStandIn09( p + 17 );
	HLZE_DeadStandIn09( p + 18 );
	HLZE_DeadStandIn09( p + 19 );
	HLZE_DeadStandIn09( p + 20 );
	HLZE_DeadStandIn09( p + 21 );
	HLZE_DeadStandIn09( p + 22 );
	HLZE_DeadStandIn09( p + 23 );
	HLZE_DeadStandIn09( p + 24 );
	HLZE_DeadStandIn09( p + 25 );
	HLZE_DeadStandIn09( p + 26 );
	HLZE_DeadStandIn09( p + 27 );
	HLZE_DeadStandIn09( p + 28 );
	p[1] = 2;
	p[2] = 3;
	p[3] = 4;
	p[4] = 5;
	p[5] = 6;
	p[6] = 7;
	p[7] = 8;
	p[8] = 9;
	p[9] = 10;
	p[10] = 11;
	p[11] = 12;
	p[12] = 13;
	p[13] = 14;
	p[14] = 15;
	p[15] = 16;
	p[16] = 17;
	p[17] = 18;
	p[18] = 19;
	p[19] = 20;
	p[20] = 21;
	p[21] = 22;
	p[22] = 23;
	p[23] = 24;
	p[24] = 25;
	p[25] = 26;
	p[26] = 27;
	p[27] = 28;
	p[28] = 29;
	p[29] = 30;
	p[30] = 31;
	p[31] = 32;
	p[32] = 33;
	p[33] = 34;
	p[34] = 35;
	p[35] = 36;
	p[36] = 37;
	p[37] = 38;
	p[38] = 39;
	p[39] = 40;
	p[40] = 41;
	p[41] = 42;
	p[42] = 43;
	p[43] = 44;
	p[44] = 45;
	p[45] = 0;
	p[46] = 0;
	p[47] = 0;
	p[0] = 0;
}
#endif

int READ_SHORT( void )
{
	int     c;
	
	if (giRead+2 > giSize)
	{
		giBadRead = true;
		return -1;
	}
		
	c = (short)( gpBuf[giRead] + ( gpBuf[giRead+1] << 8 ) );
	
	giRead += 2;
	
	return c;
}

int READ_WORD( void )
{
	return READ_SHORT();
}


int READ_LONG( void )
{
	int     c;
	
	if (giRead+4 > giSize)
	{
		giBadRead = true;
		return -1;
	}
		
 	c = gpBuf[giRead] + (gpBuf[giRead + 1] << 8) + (gpBuf[giRead + 2] << 16) + (gpBuf[giRead + 3] << 24);
	
	giRead += 4;
	
	return c;
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (16 bytes, 0 relocations, 0 absolute).
void HLZE_DeadStandIn03( int a )
{
}
#endif

float READ_FLOAT( void )
{
	union
	{
		byte    b[4];
		float   f;
		int     l;
	} dat;
	
	dat.b[0] = gpBuf[giRead];
	dat.b[1] = gpBuf[giRead+1];
	dat.b[2] = gpBuf[giRead+2];
	dat.b[3] = gpBuf[giRead+3];
	giRead += 4;
	
//	dat.l = LittleLong (dat.l);

	return dat.f;   
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours), for LINK's sort of
// identical functions: key (256 bytes, 40 relocations, 21 absolute).
void HLZE_DeadStandIn10( void )
{
	giBadRead = 1;
	HLZE_DeadStandIn10();
	giRead = 2;
	HLZE_DeadStandIn10();
	giSize = 3;
	HLZE_DeadStandIn10();
	gpBuf = 0;
	HLZE_DeadStandIn10();
	giBadRead = 1;
	HLZE_DeadStandIn10();
	giRead = 2;
	HLZE_DeadStandIn10();
	giSize = 3;
	HLZE_DeadStandIn10();
	gpBuf = 0;
	HLZE_DeadStandIn10();
	giBadRead = 1;
	HLZE_DeadStandIn10();
	giRead = 2;
	HLZE_DeadStandIn10();
	giSize = 3;
	HLZE_DeadStandIn10();
	gpBuf = 0;
	HLZE_DeadStandIn10();
	giBadRead = 1;
	HLZE_DeadStandIn10();
	giRead = 2;
	HLZE_DeadStandIn10();
	giSize = 3;
	HLZE_DeadStandIn10();
	gpBuf = 0;
	HLZE_DeadStandIn10();
	giBadRead = 1;
	HLZE_DeadStandIn10();
	giRead = 2;
	HLZE_DeadStandIn10();
	giSize = 3;
	HLZE_DeadStandIn10();
	gpBuf = 0;
	giBadRead = 1;
}
#endif

char* READ_STRING( void )
{
	static char     string[2048];
	int             l,c;

	string[0] = 0;

	l = 0;
	do
	{
		if ( giRead+1 > giSize )
			break; // no more characters

		c = READ_CHAR();
		if (c == -1 || c == 0)
			break;
		string[l] = c;
		l++;
	} while (l < sizeof(string)-1);
	
	string[l] = 0;
	
	return string;
}

float READ_COORD( void )
{
	return (float)(READ_SHORT() * (1.0/8));
}

float READ_ANGLE( void )
{
	return (float)(READ_CHAR() * (360.0/256));
}

float READ_HIRESANGLE( void )
{
	return (float)(READ_SHORT() * (360.0/65536));
}

