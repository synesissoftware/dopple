/* /////////////////////////////////////////////////////////////////////////
 * File:    src/lib/remote.c
 *
 * Purpose: Remote-name inference from the repository owner.
 *
 * Created: 16th August 2026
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


/** @file src/lib/remote.c
 *
 * @brief [C] Remote-name inference from the repository owner.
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

static
dopple_rc_t
assign_origin_(
    cstring_t* dest
)
{
    return dopple_map_cstring_rc_(cstring_assign(dest, DOPPLE_DEFAULT_REMOTE_NAME));
}

static
int
has_uri_scheme_(
    const char* spec
)
{
    return NULL != strstr(spec, "://");
}

static
int
is_file_scheme_(
    const char* spec
)
{
    return 0 == strncmp(spec, "file:", 5);
}

static
int
is_ascii_alpha_(
    char ch
)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static
int
is_local_path_(
    const char* spec
)
{
    if ('/' == spec[0] || '~' == spec[0] || '.' == spec[0] || '\\' == spec[0])
    {
        return 1;
    }

    return is_ascii_alpha_(spec[0]) && ':' == spec[1];
}

static
dopple_rc_t
assign_owner_from_path_(
    cstring_t*  dest
,   const char* path
)
{
    const char* slash;
    const char* rest;

    if (NULL == path || '\0' == path[0])
    {
        return assign_origin_(dest);
    }

    while ('/' == path[0])
    {
        ++path;
    }

    slash = strchr(path, '/');

    if (NULL == slash || slash == path)
    {
        return assign_origin_(dest);
    }

    rest = slash + 1;

    while ('/' == rest[0])
    {
        ++rest;
    }

    if ('\0' == rest[0] || '?' == rest[0] || '#' == rest[0])
    {
        return assign_origin_(dest);
    }

    return dopple_map_cstring_rc_(cstring_assignLen(dest, path, (size_t)(slash - path)));
}

static
const char*
path_after_authority_(
    const char* spec
)
{
    const char* p     = strstr(spec, "://");
    const char* slash;
    const char* at;

    if (NULL == p)
    {
        return NULL;
    }

    p += 3;
    slash = strchr(p, '/');
    at    = strchr(p, '@');

    if (NULL != at && (NULL == slash || at < slash))
    {
        p     = at + 1;
        slash = strchr(p, '/');
    }

    if (NULL == slash)
    {
        return NULL;
    }

    return slash + 1;
}

static
const char*
path_after_scp_colon_(
    const char* spec
)
{
    const char* const colon = strchr(spec, ':');
    const char* const slash = strchr(spec, '/');

    if (NULL == colon)
    {
        return NULL;
    }

    if (is_ascii_alpha_(spec[0]) && ':' == spec[1])
    {
        return NULL;
    }

    if (NULL != slash && slash < colon)
    {
        return NULL;
    }

    return colon + 1;
}


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

dopple_rc_t
dopple_infer_remote_name(
    const char* spec
,   cstring_t*  dest
)
{
    cstring_t   uri = cstring_t_DEFAULT;
    dopple_rc_t rc;
    const char* path;

    if (NULL == spec || '\0' == spec[0] || NULL == dest)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    rc = dopple_infer_clone_uri(spec, &uri);

    if (DOPPLE_RC_SUCCESS != rc)
    {
        cstring_destroy(&uri);

        return rc;
    }

    if (is_file_scheme_(uri.ptr) || is_local_path_(uri.ptr))
    {
        rc = assign_origin_(dest);
        cstring_destroy(&uri);

        return rc;
    }

    if (has_uri_scheme_(uri.ptr))
    {
        path = path_after_authority_(uri.ptr);
    }
    else
    {
        path = path_after_scp_colon_(uri.ptr);
    }

    rc = assign_owner_from_path_(dest, path);
    cstring_destroy(&uri);

    return rc;
}


/* ///////////////////////////// end of file //////////////////////////// */
