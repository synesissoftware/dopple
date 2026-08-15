/* /////////////////////////////////////////////////////////////////////////
 * File:    dopple/dopple.h
 *
 * Purpose: Primary header for the dopple library API.
 *
 * Created: 15th August 2026
 * Updated: 15th August 2026
 *
 * Home:    https://github.com/synesissoftware/dopple
 *
 * Copyright (c) 2026, Matthew Wilson and Synesis Information Systems
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * - Redistributions of source code must retain the above copyright notice,
 *   this list of conditions and the following disclaimer.
 * - Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 * - Neither the name of the copyright holder nor the names of its
 *   contributors may be used to endorse or promote products derived from
 *   this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * ////////////////////////////////////////////////////////////////////// */


/** \file dopple/dopple.h
 *
 * \brief [C, C++] Primary header for the dopple library API.
 */

#ifndef DOPPLE_INCL_DOPPLE_H_DOPPLE
#define DOPPLE_INCL_DOPPLE_H_DOPPLE

#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
# define DOPPLE_VER_DOPPLE_H_DOPPLE_MAJOR       0
# define DOPPLE_VER_DOPPLE_H_DOPPLE_MINOR       0
# define DOPPLE_VER_DOPPLE_H_DOPPLE_REVISION    1
# define DOPPLE_VER_DOPPLE_H_DOPPLE_EDIT        1
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * version
 */

/**
 * \def DOPPLE_VER_MAJOR
 *
 * The major version number of dopple
 *
 * \def DOPPLE_VER_MINOR
 *
 * The minor version number of dopple
 *
 * \def DOPPLE_VER_PATCH
 *
 * The patch version number of dopple
 *
 * \def DOPPLE_VER_ALPHABETA
 *
 * The alphabeta / prerelease discriminator of dopple
 *
 * \def DOPPLE_VER
 *
 * The composite version of dopple
 *
 * \def SISTOOL_DOPPLE_VER
 *
 * Alias of \c DOPPLE_VER
 *
 * \def DOPPLE_VER_REVISION
 *
 * Alias of \c DOPPLE_VER_PATCH (for CMake scrapers and older
 * consumers)
 */

#define DOPPLE_VER_MAJOR        0
#define DOPPLE_VER_MINOR        0
#define DOPPLE_VER_PATCH        0
#define DOPPLE_VER_ALPHABETA    0x41

#define DOPPLE_VER \
    (0\
        |   (   DOPPLE_VER_MAJOR       << 24   ) \
        |   (   DOPPLE_VER_MINOR       << 16   ) \
        |   (   DOPPLE_VER_PATCH       <<  8   ) \
        |   (   DOPPLE_VER_ALPHABETA   <<  0   ) \
    )

#define SISTOOL_DOPPLE_VER      DOPPLE_VER
#define DOPPLE_VER_REVISION     DOPPLE_VER_PATCH


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */


/* /////////////////////////////////////////////////////////////////////////
 * language
 */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

/** Returns the composite dopple version (see \c DOPPLE_VER).
 *
 * \note Skeleton stub for 0.0.0 — behaviour is implemented in later cuts.
 */
unsigned
dopple_version(void);


/* /////////////////////////////////////////////////////////////////////////
 * language
 */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_CF_PRAGMA_ONCE_SUPPORT
# pragma once
#endif /* STLSOFT_CF_PRAGMA_ONCE_SUPPORT */

#endif /* !DOPPLE_INCL_DOPPLE_H_DOPPLE */

/* ///////////////////////////// end of file //////////////////////////// */

