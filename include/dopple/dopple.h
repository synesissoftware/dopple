/* /////////////////////////////////////////////////////////////////////////
 * File:    dopple/dopple.h
 *
 * Purpose: Primary header for the dopple library API.
 *
 * Created: 15th August 2026
 * Updated: 16th August 2026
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


/** @file dopple/dopple.h
 *
 * @brief [C, C++] Primary header for the dopple library API.
 */

#ifndef DOPPLE_INCL_DOPPLE_H_DOPPLE
#define DOPPLE_INCL_DOPPLE_H_DOPPLE

#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
# define DOPPLE_VER_DOPPLE_H_DOPPLE_MAJOR       0
# define DOPPLE_VER_DOPPLE_H_DOPPLE_MINOR       0
# define DOPPLE_VER_DOPPLE_H_DOPPLE_REVISION    5
# define DOPPLE_VER_DOPPLE_H_DOPPLE_EDIT        5
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * version
 */

/**
 * @def DOPPLE_VER_MAJOR
 *
 * The major version number of dopple
 *
 * @def DOPPLE_VER_MINOR
 *
 * The minor version number of dopple
 *
 * @def DOPPLE_VER_PATCH
 *
 * The patch version number of dopple
 *
 * @def DOPPLE_VER_ALPHABETA
 *
 * The alphabeta / prerelease discriminator of dopple
 *
 * @def DOPPLE_VER
 *
 * The composite version of dopple
 *
 * @def SISTOOL_DOPPLE_VER
 *
 * Alias of @c DOPPLE_VER
 *
 * @def DOPPLE_VER_REVISION
 *
 * Alias of @c DOPPLE_VER_PATCH (for CMake scrapers and older
 * consumers)
 */

#define DOPPLE_VER_MAJOR        0
#define DOPPLE_VER_MINOR        0
#define DOPPLE_VER_PATCH        4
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

/** Default Git remote name used when no repository owner can be inferred.
 */
#define DOPPLE_DEFAULT_REMOTE_NAME      "origin"


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <cstring/cstring.h>


/* /////////////////////////////////////////////////////////////////////////
 * language
 */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * types
 */

/** Result codes for dopple operations.
 */
enum dopple_rc
{
    DOPPLE_RC_SUCCESS           =   0   /*!< Operation completed successfully */
,   DOPPLE_RC_INVALID_ARGUMENT          /*!< A required argument was NULL or empty */
,   DOPPLE_RC_OUT_OF_MEMORY             /*!< Insufficient memory to complete the operation */
};
#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
typedef enum dopple_rc                                      dopple_rc_t;
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

/** Returns the composite dopple version (see @c DOPPLE_VER).
 */
unsigned
dopple_version(void);

/** Infer a clone URI from a succinct repository specification.
 *
 * If @a spec already has a URI scheme (`://`), an scp-like SSH form
 * (`[user@]host:path`), or is a local path, @a dest is set to @a spec
 * unchanged. Otherwise, if @a spec looks like `host/path` (the first
 * segment contains a `.`, or is `localhost`), prefix `https://`.
 *
 * @param spec Repository specification. Must not be NULL or empty;
 * @param dest Destination string. Must not be NULL; must be initialised
 *   (e.g. from @c cstring_t_DEFAULT). On success, previous contents are
 *   replaced;
 *
 * @retval DOPPLE_RC_SUCCESS @a dest holds the inferred (or unchanged) URI;
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a spec or @a dest is invalid;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 */
dopple_rc_t
dopple_infer_clone_uri(
    const char* spec
,   cstring_t*  dest
);

/** Infer the primary remote name from the repository owner.
 *
 * The owner is the first path segment after the host in a forge-style
 * `host/owner/repo` form (after scheme inference). scp-like SSH forms
 * (`[user@]host:owner/repo`) are treated the same. Local paths and
 * `file:` URIs yield @c DOPPLE_DEFAULT_REMOTE_NAME (`origin`). Owner-
 * translations from configuration and CLI overrides land in later cuts.
 *
 * @param spec Repository specification. Must not be NULL or empty;
 * @param dest Destination string. Must not be NULL; must be initialised
 *   (e.g. from @c cstring_t_DEFAULT). On success, previous contents are
 *   replaced;
 *
 * @retval DOPPLE_RC_SUCCESS @a dest holds the inferred remote name;
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a spec or @a dest is invalid;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 */
dopple_rc_t
dopple_infer_remote_name(
    const char* spec
,   cstring_t*  dest
);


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

