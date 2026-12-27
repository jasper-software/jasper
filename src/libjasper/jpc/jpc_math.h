/*
 * Copyright (c) 2001-2002 Michael David Adams.
 * All rights reserved.
 */

/* __START_OF_JASPER_LICENSE__
 * 
 * JasPer License Version 2.0
 * 
 * Copyright (c) 2001-2006 Michael David Adams
 * Copyright (c) 1999-2000 Image Power, Inc.
 * Copyright (c) 1999-2000 The University of British Columbia
 * 
 * All rights reserved.
 * 
 * Permission is hereby granted, free of charge, to any person (the
 * "User") obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without restriction,
 * including without limitation the rights to use, copy, modify, merge,
 * publish, distribute, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 * 
 * 1.  The above copyright notices and this permission notice (which
 * includes the disclaimer below) shall be included in all copies or
 * substantial portions of the Software.
 * 
 * 2.  The name of a copyright holder shall not be used to endorse or
 * promote products derived from the Software without specific prior
 * written permission.
 * 
 * THIS DISCLAIMER OF WARRANTY CONSTITUTES AN ESSENTIAL PART OF THIS
 * LICENSE.  NO USE OF THE SOFTWARE IS AUTHORIZED HEREUNDER EXCEPT UNDER
 * THIS DISCLAIMER.  THE SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS
 * "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
 * BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
 * PARTICULAR PURPOSE AND NONINFRINGEMENT OF THIRD PARTY RIGHTS.  IN NO
 * EVENT SHALL THE COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL
 * INDIRECT OR CONSEQUENTIAL DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING
 * FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
 * NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION
 * WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.  NO ASSURANCES ARE
 * PROVIDED BY THE COPYRIGHT HOLDERS THAT THE SOFTWARE DOES NOT INFRINGE
 * THE PATENT OR OTHER INTELLECTUAL PROPERTY RIGHTS OF ANY OTHER ENTITY.
 * EACH COPYRIGHT HOLDER DISCLAIMS ANY LIABILITY TO THE USER FOR CLAIMS
 * BROUGHT BY ANY OTHER ENTITY BASED ON INFRINGEMENT OF INTELLECTUAL
 * PROPERTY RIGHTS OR OTHERWISE.  AS A CONDITION TO EXERCISING THE RIGHTS
 * GRANTED HEREUNDER, EACH USER HEREBY ASSUMES SOLE RESPONSIBILITY TO SECURE
 * ANY OTHER INTELLECTUAL PROPERTY RIGHTS NEEDED, IF ANY.  THE SOFTWARE
 * IS NOT FAULT-TOLERANT AND IS NOT INTENDED FOR USE IN MISSION-CRITICAL
 * SYSTEMS, SUCH AS THOSE USED IN THE OPERATION OF NUCLEAR FACILITIES,
 * AIRCRAFT NAVIGATION OR COMMUNICATION SYSTEMS, AIR TRAFFIC CONTROL
 * SYSTEMS, DIRECT LIFE SUPPORT MACHINES, OR WEAPONS SYSTEMS, IN WHICH
 * THE FAILURE OF THE SOFTWARE OR SYSTEM COULD LEAD DIRECTLY TO DEATH,
 * PERSONAL INJURY, OR SEVERE PHYSICAL OR ENVIRONMENTAL DAMAGE ("HIGH
 * RISK ACTIVITIES").  THE COPYRIGHT HOLDERS SPECIFICALLY DISCLAIM ANY
 * EXPRESS OR IMPLIED WARRANTY OF FITNESS FOR HIGH RISK ACTIVITIES.
 * 
 * __END_OF_JASPER_LICENSE__
 */

#ifndef	JPC_MATH_H
#define	JPC_MATH_H

/******************************************************************************\
* Includes
\******************************************************************************/

#include "jasper/jas_config.h"
#include "jasper/jas_types.h"

#include "jpc_fix.h"

#include <assert.h>

/******************************************************************************\
* Integer division and rounding.
\******************************************************************************/

/*
Each function below is provided in a version for uint_fast32_t (with the
prefix jpc_ui32_) and a version for uint_fast64_t (with the prefix
jpc_ui64_).  A shift by n bits is performed as two shifts (by n / 2 and
n - n / 2 bits), so that a shift by 32 (or 64) bits is well defined even if
uint_fast32_t (or uint_fast64_t) has exactly 32 (or 64) bits.
*/

/*
Compute floor(x / 2^n).
Precondition: n <= 32.
This function cannot overflow.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast32_t jpc_ui32_floordivpow2(uint_fast32_t x, unsigned n)
{
	assert(n <= 32);
	return (x >> (n / 2)) >> (n - n / 2);
}

/*
Compute floor(x / 2^n).
Precondition: n <= 64.
This function cannot overflow.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast64_t jpc_ui64_floordivpow2(uint_fast64_t x, unsigned n)
{
	assert(n <= 64);
	return (x >> (n / 2)) >> (n - n / 2);
}

/*
Compute ceil(x / 2^n).
Precondition: n <= 32.
This function cannot overflow.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast32_t jpc_ui32_ceildivpow2(uint_fast32_t x, unsigned n)
{
	assert(n <= 32);
	const uint_fast32_t q = jpc_ui32_floordivpow2(x, n);
	/* Add one if the remainder is nonzero (i.e., if q * 2^n != x). */
	return q + (((q << (n / 2)) << (n - n / 2)) != x);
}

/*
Compute ceil(x / 2^n).
Precondition: n <= 64.
This function cannot overflow.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast64_t jpc_ui64_ceildivpow2(uint_fast64_t x, unsigned n)
{
	assert(n <= 64);
	const uint_fast64_t q = jpc_ui64_floordivpow2(x, n);
	/* Add one if the remainder is nonzero (i.e., if q * 2^n != x). */
	return q + (((q << (n / 2)) << (n - n / 2)) != x);
}

/*
Compute floor(x / 2^n) * 2^n (i.e., x rounded down to a multiple of 2^n).
Precondition: n <= 32.
This function cannot overflow (since the result is at most x).
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast32_t jpc_ui32_floortomultpow2(uint_fast32_t x,
  unsigned n)
{
	assert(n <= 32);
	const uint_fast32_t q = jpc_ui32_floordivpow2(x, n);
	return (q << (n / 2)) << (n - n / 2);
}

/*
Compute ceil(x / 2^n) * 2^n (i.e., x rounded up to a multiple of 2^n).
Preconditions: n <= 64 and ceil(x / 2^n) * 2^n <= UINT_FAST64_MAX.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast64_t jpc_ui64_ceiltomultpow2(uint_fast64_t x,
  unsigned n)
{
	assert(n <= 64);
	const uint_fast64_t q = jpc_ui64_ceildivpow2(x, n);
	assert(q <= ((UINT_FAST64_MAX >> (n / 2)) >> (n - n / 2)));
	return (q << (n / 2)) << (n - n / 2);
}

#if 0
/*
The following two functions are provided for symmetry, but they are not
currently used.
*/

/*
Compute floor(x / 2^n) * 2^n (i.e., x rounded down to a multiple of 2^n).
Precondition: n <= 64.
This function cannot overflow (since the result is at most x).
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast64_t jpc_ui64_floortomultpow2(uint_fast64_t x,
  unsigned n)
{
	assert(n <= 64);
	const uint_fast64_t q = jpc_ui64_floordivpow2(x, n);
	return (q << (n / 2)) << (n - n / 2);
}

/*
Compute ceil(x / 2^n) * 2^n (i.e., x rounded up to a multiple of 2^n).
Preconditions: n <= 32 and ceil(x / 2^n) * 2^n <= UINT_FAST32_MAX.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast32_t jpc_ui32_ceiltomultpow2(uint_fast32_t x,
  unsigned n)
{
	assert(n <= 32);
	const uint_fast32_t q = jpc_ui32_ceildivpow2(x, n);
	assert(q <= ((UINT_FAST32_MAX >> (n / 2)) >> (n - n / 2)));
	return (q << (n / 2)) << (n - n / 2);
}
#endif

/*
Compute ceil(x / y).
Precondition: y > 0.
This function cannot overflow.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast32_t jpc_ui32_ceildiv(uint_fast32_t x, uint_fast32_t y)
{
	assert(y > 0);
	return x / y + (x % y != 0);
}

/*
Compute ceil(x / y).
Precondition: y > 0.
This function cannot overflow.
*/
JAS_ATTRIBUTE_CONST
static inline uint_fast64_t jpc_ui64_ceildiv(uint_fast64_t x, uint_fast64_t y)
{
	assert(y > 0);
	return x / y + (x % y != 0);
}

/******************************************************************************\
* Functions.
\******************************************************************************/

/* Calculate the bit position of the first leading one in a nonnegative
  integer. */
JAS_ATTRIBUTE_CONST
int jpc_int_firstone(int x);

JAS_ATTRIBUTE_CONST
int jpc_fix_firstone(jpc_fix_t x);

/* Calculate the integer quantity floor(log2(x)), where x is a positive
  integer. */
JAS_ATTRIBUTE_CONST
unsigned jpc_floorlog2(uint_fast32_t x);

#endif
