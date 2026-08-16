/* /////////////////////////////////////////////////////////////////////////
 * File:    src/lib/config.c
 *
 * Purpose: User configuration and owner-translations for dopple.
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


/** @file src/lib/config.c
 *
 * @brief [C] User configuration and owner-translations for dopple.
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>

#include "internal.h"

#include <tomlc17.h>

#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

/** Release @a cfg->error strings and zero line/offset. */
static
void
clear_config_error_(
    dopple_config_t* cfg
)
{
    cstring_destroy(&cfg->error.source);
    cstring_destroy(&cfg->error.detail);
    cfg->error.line   =   0;
    cfg->error.offset =   0;
}

/** Destroy every owner-translation pair and free the array. */
static
void
reset_translations_(
    dopple_config_t* cfg
)
{
    size_t i;

    for (i = 0; i < cfg->n_translations; ++i)
    {
        cstring_destroy(&cfg->translations[i].from);
        cstring_destroy(&cfg->translations[i].to);
    }

    free(cfg->translations);

    cfg->translations   =   NULL;
    cfg->n_translations =   0;
}

/** Empty translations and the last config error. */
static
void
reset_config_(
    dopple_config_t* cfg
)
{
    reset_translations_(cfg);
    clear_config_error_(cfg);
}

/** Record a configuration failure and return @c DOPPLE_RC_CONFIG_ERROR.
 *
 * @a line and @a offset are stored as given (0 means unknown). Empty
 * @a source or @a detail is left as an empty string.
 */
static
dopple_rc_t
set_config_error_(
    dopple_config_t*    cfg
,   const char*         source
,   int                 line
,   int                 offset
,   const char*         detail
)
{
    CSTRING_RC rc;

    clear_config_error_(cfg);

    cfg->error.line   =   line;
    cfg->error.offset =   offset;

    if (NULL != source && '\0' != source[0])
    {
        rc = cstring_assign(&cfg->error.source, source);

        if (CSTRING_RC_SUCCESS != rc)
        {
            return dopple_map_cstring_rc_(rc);
        }
    }

    if (NULL != detail && '\0' != detail[0])
    {
        rc = cstring_assign(&cfg->error.detail, detail);

        if (CSTRING_RC_SUCCESS != rc)
        {
            return dopple_map_cstring_rc_(rc);
        }
    }

    return DOPPLE_RC_CONFIG_ERROR;
}

/** Map a **tomlc17** `errmsg` into @c cfg->error.
 *
 * Recognised location prefixes are `(line N)`, `near line N`, and
 * `on line N`. Column offset is always 0: **tomlc17** syntax errors
 * typically report a line without a useful column.
 */
static
dopple_rc_t
set_config_error_from_toml_(
    dopple_config_t*    cfg
,   const char*         source
,   const char*         errmsg
)
{
    int         line    =   0;
    const char* detail  =   errmsg;

    if (NULL == errmsg || '\0' == errmsg[0])
    {
        return set_config_error_(cfg, source, 0, 0, "invalid configuration");
    }

    if (0 == strncmp(errmsg, "(line ", 6))
    {
        char* end = NULL;
        long const n = strtol(errmsg + 6, &end, 10);

        if (n > 0 && n <= (long)INT_MAX && NULL != end && ')' == *end)
        {
            line = (int)n;
            detail = end + 1;

            while (' ' == *detail || '\t' == *detail)
            {
                ++detail;
            }
        }
    }
    else
    {
        const char* const near = strstr(errmsg, "near line ");

        if (NULL != near)
        {
            line = (int)strtol(near + 10, NULL, 10);
        }
        else
        {
            const char* const on_line = strstr(errmsg, "on line ");

            if (NULL != on_line)
            {
                line = (int)strtol(on_line + 8, NULL, 10);
            }
        }
    }

    if (NULL == detail || '\0' == detail[0])
    {
        detail = errmsg;
    }

    return set_config_error_(cfg, source, line, 0, detail);
}

/** Copy `[owner-translations]` string pairs out of a parsed table.
 *
 * Values must be non-empty strings. On a validation or allocation
 * failure the caller resets any pairs already stored. Pairs are
 * zeroed with `memset` before `cstring_createLen` (do not assign
 * @c cstring_t_DEFAULT into a field).
 */
static
dopple_rc_t
ingest_owner_translations_(
    dopple_config_t*    cfg
,   toml_datum_t        tab
,   const char*         source
)
{
    int32_t i;
    int32_t const n = tab.u.tab.size;

    if (0 == n)
    {
        return DOPPLE_RC_SUCCESS;
    }

    cfg->translations = (dopple_owner_translation_t*)malloc((size_t)n * sizeof(dopple_owner_translation_t));

    if (NULL == cfg->translations)
    {
        return DOPPLE_RC_OUT_OF_MEMORY;
    }

    cfg->n_translations = 0;

    for (i = 0; i < n; ++i)
    {
        const char* const           key     =   tab.u.tab.key[i];
        int const                   key_len =   tab.u.tab.len[i];
        toml_datum_t const          val     =   tab.u.tab.value[i];
        dopple_owner_translation_t* pair;

        if (
            NULL == key ||
            0 == key_len ||
            TOML_STRING != val.type ||
            NULL == val.u.s ||
            0 == val.u.str.len
        )
        {
            return set_config_error_(
                cfg
            ,   source
            ,   val.lineno
            ,   val.colno
            ,   "owner-translation values must be non-empty strings"
            );
        }

        pair = &cfg->translations[cfg->n_translations];
        memset(pair, 0, sizeof(*pair));

        {
            CSTRING_RC const rc_from = cstring_createLen(&pair->from, key, (size_t)key_len);

            if (CSTRING_RC_SUCCESS != rc_from)
            {
                return dopple_map_cstring_rc_(rc_from);
            }
        }

        {
            CSTRING_RC const rc_to = cstring_createLen(&pair->to, val.u.s, (size_t)val.u.str.len);

            if (CSTRING_RC_SUCCESS != rc_to)
            {
                cstring_destroy(&pair->from);

                return dopple_map_cstring_rc_(rc_to);
            }
        }

        ++cfg->n_translations;
    }

    return DOPPLE_RC_SUCCESS;
}

/** Ingest owner-translations from a **tomlc17** parse result.
 *
 * A missing `owner-translations` key is success with an empty table.
 * Other top-level keys are ignored. @a result is always freed.
 */
static
dopple_rc_t
load_from_parsed_(
    dopple_config_t*    cfg
,   toml_result_t       result
,   const char*         source
)
{
    dopple_rc_t rc = DOPPLE_RC_SUCCESS;

    if (!result.ok)
    {
        rc = set_config_error_from_toml_(cfg, source, result.errmsg);
        toml_free(result);

        return rc;
    }

    {
        toml_datum_t const tab = toml_get(result.toptab, "owner-translations");

        if (TOML_UNKNOWN == tab.type)
        {
            toml_free(result);

            return DOPPLE_RC_SUCCESS;
        }

        if (TOML_TABLE != tab.type)
        {
            rc = set_config_error_(
                cfg
            ,   source
            ,   tab.lineno
            ,   tab.colno
            ,   "'owner-translations' must be a table of strings"
            );
            toml_free(result);

            return rc;
        }

        rc = ingest_owner_translations_(cfg, tab, source);

        toml_free(result);
    }

    if (DOPPLE_RC_SUCCESS != rc)
    {
        reset_translations_(cfg);
    }

    return rc;
}


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

/** Write `$HOME/.sis_dopple` (`USERPROFILE` on Windows if `HOME` is unset).
 */
dopple_rc_t
dopple_config_default_path(
    cstring_t* dest
)
{
    const char* home;

    if (NULL == dest)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    home = getenv("HOME");

#ifdef _WIN32

    if (NULL == home || '\0' == home[0])
    {
        home = getenv("USERPROFILE");
    }
#endif

    if (NULL == home || '\0' == home[0])
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    {
        CSTRING_RC rc = cstring_assign(dest, home);

        if (CSTRING_RC_SUCCESS != rc)
        {
            return dopple_map_cstring_rc_(rc);
        }

        rc = cstring_append(dest, "/");

        if (CSTRING_RC_SUCCESS != rc)
        {
            return dopple_map_cstring_rc_(rc);
        }

        rc = cstring_append(dest, DOPPLE_DEFAULT_CONFIG_BASENAME);

        return dopple_map_cstring_rc_(rc);
    }
}

/** Release heap storage owned by @a cfg and reset it to empty. */
void
dopple_config_destroy(
    dopple_config_t* cfg
)
{
    if (NULL == cfg)
    {
        return;
    }

    reset_config_(cfg);
}

/** Initialise @a cfg to empty (no translations, no error). */
void
dopple_config_init(
    dopple_config_t* cfg
)
{
    if (NULL != cfg)
    {
        memset(cfg, 0, sizeof(*cfg));
    }
}

/** Load `$HOME/.sis_dopple`; missing home or file yields an empty table. */
dopple_rc_t
dopple_config_load_default(
    dopple_config_t* cfg
)
{
    cstring_t   path = cstring_t_DEFAULT;
    dopple_rc_t rc;

    if (NULL == cfg)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    rc = dopple_config_default_path(&path);

    if (DOPPLE_RC_INVALID_ARGUMENT == rc)
    {
        reset_config_(cfg);
        cstring_destroy(&path);

        return DOPPLE_RC_SUCCESS;
    }

    if (DOPPLE_RC_SUCCESS != rc)
    {
        cstring_destroy(&path);

        return rc;
    }

    rc = dopple_config_load_from_file(cfg, path.ptr);

    cstring_destroy(&path);

    return rc;
}

/** Parse owner-translations from @a path; `ENOENT` is an empty table. */
dopple_rc_t
dopple_config_load_from_file(
    dopple_config_t*    cfg
,   const char*         path
)
{
    FILE*           fp;
    toml_result_t   result;

    if (NULL == cfg || NULL == path || '\0' == path[0])
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    reset_config_(cfg);

    fp = fopen(path, "rb");

    if (NULL == fp)
    {
        if (ENOENT == errno)
        {
            return DOPPLE_RC_SUCCESS;
        }

        return set_config_error_(cfg, path, 0, 0, strerror(errno));
    }

    result = toml_parse_file_named(fp, path);

    fclose(fp);

    return load_from_parsed_(cfg, result, path);
}

/** Parse owner-translations from an in-memory TOML document. */
dopple_rc_t
dopple_config_load_from_string(
    dopple_config_t*    cfg
,   const char*         toml
)
{
    size_t          len;
    toml_result_t   result;

    if (NULL == cfg || NULL == toml)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    reset_config_(cfg);

    len = strlen(toml);

    if (len > (size_t)INT_MAX)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    result = toml_parse(toml, (int)len);

    return load_from_parsed_(cfg, result, NULL);
}

/** Store @a from → @a to; a later @a from replaces the existing remote. */
dopple_rc_t
dopple_config_add_translation(
    dopple_config_t*    cfg
,   const char*         from
,   const char*         to
)
{
    size_t i;

    if (NULL == cfg || NULL == from || '\0' == from[0] || NULL == to || '\0' == to[0])
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    for (i = 0; i < cfg->n_translations; ++i)
    {
        const char* const existing = cfg->translations[i].from.ptr;

        if (NULL != existing && 0 == strcmp(existing, from))
        {
            return dopple_map_cstring_rc_(cstring_assign(&cfg->translations[i].to, to));
        }
    }

    {
        dopple_owner_translation_t*     next;
        dopple_owner_translation_t*     grown    =   (dopple_owner_translation_t*)realloc(
            cfg->translations
        ,   (cfg->n_translations + 1) * sizeof(dopple_owner_translation_t)
        );
        CSTRING_RC                      rc;

        if (NULL == grown)
        {
            return DOPPLE_RC_OUT_OF_MEMORY;
        }

        cfg->translations = grown;
        next = &cfg->translations[cfg->n_translations];
        memset(next, 0, sizeof(*next));

        rc = cstring_assign(&next->from, from);

        if (CSTRING_RC_SUCCESS != rc)
        {
            return dopple_map_cstring_rc_(rc);
        }

        rc = cstring_assign(&next->to, to);

        if (CSTRING_RC_SUCCESS != rc)
        {
            cstring_destroy(&next->from);

            return dopple_map_cstring_rc_(rc);
        }

        ++cfg->n_translations;
    }

    return DOPPLE_RC_SUCCESS;
}

/** Split @a spec on the first `=`; empty owner or remote is invalid. */
dopple_rc_t
dopple_config_add_translation_spec(
    dopple_config_t*    cfg
,   const char*         spec
)
{
    const char* eq;
    size_t      from_len;

    if (NULL == cfg || NULL == spec)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    eq = strchr(spec, '=');

    if (NULL == eq || eq == spec || '\0' == eq[1])
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    from_len = (size_t)(eq - spec);

    {
        cstring_t   from    =   cstring_t_DEFAULT;
        dopple_rc_t rc;

        if (CSTRING_RC_SUCCESS != cstring_createLen(&from, spec, from_len))
        {
            return DOPPLE_RC_OUT_OF_MEMORY;
        }

        rc = dopple_config_add_translation(cfg, from.ptr, eq + 1);
        cstring_destroy(&from);

        return rc;
    }
}

/** Exact, case-sensitive match of @a owner against loaded `from` keys. */
dopple_rc_t
dopple_translate_owner(
    const dopple_config_t*  cfg
,   const char*             owner
,   cstring_t*              dest
)
{
    size_t i;

    if (NULL == cfg || NULL == owner || '\0' == owner[0] || NULL == dest)
    {
        return DOPPLE_RC_INVALID_ARGUMENT;
    }

    for (i = 0; i < cfg->n_translations; ++i)
    {
        const char* const from = cfg->translations[i].from.ptr;

        if (NULL != from && 0 == strcmp(from, owner))
        {
            return dopple_map_cstring_rc_(cstring_assign(dest, cfg->translations[i].to.ptr));
        }
    }

    return dopple_map_cstring_rc_(cstring_assign(dest, owner));
}


/* ///////////////////////////// end of file //////////////////////////// */
