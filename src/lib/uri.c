/* /////////////////////////////////////////////////////////////////////////
 * File:    src/lib/uri.c
 *
 * Purpose: Clone URI scheme inference for dopple.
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


/** @file src/lib/uri.c
 *
 * @brief [C] Clone URI scheme inference for dopple.
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>

#include "internal.h"

#include <stddef.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

/** True for `A`–`Z` or `a`–`z` (drive-letter and localhost folding). */
static
int
is_ascii_alpha_(
    char ch
)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

/** True when @a spec already contains a URI scheme separator. */
static
int
has_uri_scheme_(
    const char* spec
)
{
    return NULL != strstr(spec, "://");
}

/** True for a Windows drive path (`C:...`), not scp-like `host:path`. */
static
int
is_windows_drive_path_(
    const char* spec
)
{
    return is_ascii_alpha_(spec[0]) && ':' == spec[1];
}

/** True for absolute, home, relative, UNC-ish, or Windows-drive paths. */
static
int
is_local_path_(
    const char* spec
)
{
    if ('/' == spec[0] || '~' == spec[0] || '.' == spec[0])
    {
        return 1;
    }

    if ('\\' == spec[0])
    {
        return 1;
    }

    return is_windows_drive_path_(spec);
}

/** True for scp-like `[user@]host:path` (colon before any `/`). */
static
int
is_scp_like_(
    const char* spec
)
{
    const char* const colon = strchr(spec, ':');
    const char* const slash = strchr(spec, '/');

    if (NULL == colon)
    {
        return 0;
    }

    if (is_windows_drive_path_(spec))
    {
        return 0;
    }

    if (NULL == slash)
    {
        return 1;
    }

    return colon < slash;
}

/** Case-insensitive match of a first path segment against `localhost`. */
static
int
is_localhost_prefix_(
    const char* spec
,   size_t      n
)
{
    static char const   needle[] = "localhost";
    size_t              i;

    if (9 != n)
    {

        return 0;
    }

    for (i = 0; i != n; ++i)
    {
        char ch = spec[i];

        if (ch >= 'A' && ch <= 'Z')
        {
            ch = (char)(ch - 'A' + 'a');
        }

        if (ch != needle[i])
        {
            return 0;
        }
    }

    return 1;
}

/** True when the first `/`-separated segment looks like a DNS host. */
static
int
first_segment_is_host_(
    const char* spec
)
{
    const char* const   slash = strchr(spec, '/');
    size_t              n;
    size_t              i;
    int                 saw_dot = 0;

    if (NULL == slash || slash == spec)
    {
        return 0;
    }

    n = (size_t)(slash - spec);

    if (is_localhost_prefix_(spec, n))
    {
        return 1;
    }

    for (i = 0; i != n; ++i)
    {
        if ('.' == spec[i])
        {
            saw_dot = 1;
            break;
        }
    }

    return saw_dot;
}

/** Copy @a spec unchanged into @a dest. */
static
dopple_rc_t
assign_spec_(
    cstring_t*  dest
,   const char* spec
)
{
    return dopple_map_cstring_rc_(cstring_assign(dest, spec));
}

/** Prefix `https://` onto a succinct `host/path` specification. */
static
dopple_rc_t
assign_https_(
    cstring_t*  dest
,   const char* spec
)
{
    dopple_rc_t const rc = dopple_map_cstring_rc_(cstring_assign(dest, "https://"));

    if (DOPPLE_RC_SUCCESS != rc)
    {
        return rc;
    }

    return dopple_map_cstring_rc_(cstring_append(dest, spec));
}


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

/** Infer a clone URI: leave schemes, scp, and local paths; else `https://`.
 */
dopple_rc_t
dopple_infer_clone_uri(
    const char* spec
,   cstring_t*  dest
)
{
    if (NULL == spec || '\0' == spec[0] || NULL == dest)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    if (has_uri_scheme_(spec) ||
        is_local_path_(spec) ||
        is_scp_like_(spec) ||
        !first_segment_is_host_(spec)
    )
    {
        return assign_spec_(dest, spec);
    }

    return assign_https_(dest, spec);
}


/* ///////////////////////////// end of file //////////////////////////// */
