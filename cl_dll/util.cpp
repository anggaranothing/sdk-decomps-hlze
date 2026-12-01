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
// util.cpp
//
// implementation of class-less helper functions
//

#include "STDIO.H"
#include "STDLIB.H"
#include "MATH.H"

#include "hud.h"
#include "cl_util.h"
#include <string.h>

#ifndef M_PI
#define M_PI		3.14159265358979323846	// matches value in gcc v2 math.h
#endif

vec3_t vec3_origin( 0, 0, 0 );

double sqrt(double x);

float Length(const float *v)
{
	int		i;
	float	length;
	
	length = 0;
	for (i=0 ; i< 3 ; i++)
		length += v[i]*v[i];
	length = sqrt (length);		// FIXME

	return length;
}

void VectorAngles( const float *forward, float *angles )
{
	float	tmp, yaw, pitch;
	
	if (forward[1] == 0 && forward[0] == 0)
	{
		yaw = 0;
		if (forward[2] > 0)
			pitch = 90;
		else
			pitch = 270;
	}
	else
	{
		yaw = (atan2(forward[1], forward[0]) * 180 / M_PI);
		if (yaw < 0)
			yaw += 360;

		tmp = sqrt (forward[0]*forward[0] + forward[1]*forward[1]);
		pitch = (atan2(forward[2], tmp) * 180 / M_PI);
		if (pitch < 0)
			pitch += 360;
	}
	
	angles[0] = pitch;
	angles[1] = yaw;
	angles[2] = 0;
}

float VectorNormalize (float *v)
{
	float	length, ilength;

	length = v[0]*v[0] + v[1]*v[1] + v[2]*v[2];
	length = sqrt (length);		// FIXME

	if (length)
	{
		ilength = 1/length;
		v[0] *= ilength;
		v[1] *= ilength;
		v[2] *= ilength;
	}
		
	return length;

}

void VectorInverse ( float *v )
{
	v[0] = -v[0];
	v[1] = -v[1];
	v[2] = -v[2];
}

void VectorScale (const float *in, float scale, float *out)
{
	out[0] = in[0]*scale;
	out[1] = in[1]*scale;
	out[2] = in[2]*scale;
}

void VectorMA (const float *veca, float scale, const float *vecb, float *vecc)
{
	vecc[0] = veca[0] + scale*vecb[0];
	vecc[1] = veca[1] + scale*vecb[1];
	vecc[2] = veca[2] + scale*vecb[2];
}

HSPRITE LoadSprite(const char *pszName)
{
	int i;
	char sz[256]; 

	if (ScreenWidth < 640)
		i = 320;
	else
		i = 640;

	sprintf(sz, pszName, i);

	return SPR_Load(sz);
}

#ifndef HLZE_NO_SIC
// sic: a stand-in that nothing calls (name and body ours). Retail's client
// had dead code here that the image does not show, but two of its numbers do:
// the .reloc section's virtual size, which LINK sets before dropping dead
// functions, says retail's dead code had 35 more absolute fixups than ours;
// and the copies LINK kept of identical functions say that a dead function
// of 304 bytes with 15 to 60 relocations sat at the end of util.obj (one
// such function gives retail's copy in 51 of the 52 folded groups). This
// one is 304 bytes with 35 absolute fixups and no data of its own.
void HLZE_UtilStandIn( int *p )
{
	int *q = (int *)&gHUD;

	q[40] = q[80];
	q[41] = q[81];
	q[42] = q[82];
	p[0] = q[0];
	p[1] = q[1];
	p[2] = q[2];
	p[3] = q[3];
	p[4] = q[4];
	p[5] = q[5];
	p[6] = q[6];
	p[7] = q[7];
	p[8] = q[8];
	p[9] = q[9];
	p[10] = q[10];
	p[11] = q[11];
	p[12] = q[12];
	p[13] = q[13];
	p[14] = q[14];
	p[15] = q[15];
	p[16] = q[16];
	p[17] = q[17];
	p[18] = q[18];
	p[19] = q[19];
	p[20] = q[20];
	p[21] = q[21];
	p[22] = q[22];
	p[23] = q[23];
	p[24] = q[24];
	p[25] = q[25];
	p[26] = q[26];
	p[27] = q[27];
	p[28] = q[28];
}
#endif
