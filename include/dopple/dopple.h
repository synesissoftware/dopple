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
# define DOPPLE_VER_DOPPLE_H_DOPPLE_REVISION    9
# define DOPPLE_VER_DOPPLE_H_DOPPLE_EDIT        9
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
#define DOPPLE_VER_PATCH        6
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

/** Basename of the user configuration file (under the home directory).
 */
#define DOPPLE_DEFAULT_CONFIG_BASENAME  ".sis_dopple"

#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
# define dopple_config_error_t_DEFAULT  { cstring_t_DEFAULT, 0, 0, cstring_t_DEFAULT }
# define dopple_config_t_DEFAULT        { NULL, 0, dopple_config_error_t_DEFAULT }
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <cstring/cstring.h>

#include <stddef.h>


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
,   DOPPLE_RC_CONFIG_ERROR              /*!< Configuration unreadable or invalid */
};
#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
typedef enum dopple_rc                                      dopple_rc_t;
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */

/** One owner → remote-name translation loaded from configuration.
 */
struct dopple_owner_translation
{
    cstring_t   from;   /*!< Repository owner as it appears in the URI */
    cstring_t   to;     /*!< Remote name to use instead */
};
#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
typedef struct dopple_owner_translation                     dopple_owner_translation_t;
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */

/** Location and detail for the most recent configuration failure.
 *
 * Populated when a load function returns @c DOPPLE_RC_CONFIG_ERROR.
 * @c line and @c offset are 1-based; either may be 0 if unknown.
 */
struct dopple_config_error
{
    cstring_t   source;     /*!< Path (empty for in-memory TOML) */
    int         line;       /*!< 1-based line; 0 if not applicable */
    int         offset;     /*!< 1-based column on that line; 0 if not applicable */
    cstring_t   detail;     /*!< Parser or validation message */
};
#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
typedef struct dopple_config_error                          dopple_config_error_t;
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */

/** Loaded user configuration (owner-translations in this cut).
 *
 * Initialise with @c dopple_config_t_DEFAULT or @c dopple_config_init()
 * before first use, and release with @c dopple_config_destroy().
 */
struct dopple_config
{
    dopple_owner_translation_t* translations;     /*!< Heap array; NULL if empty */
    size_t                      n_translations;   /*!< Number of entries in @c translations */
    dopple_config_error_t       error;            /*!< Last load failure; empty on success */
};
#ifndef DOPPLE_DOCUMENTATION_SKIP_SECTION
typedef struct dopple_config                                dopple_config_t;
#endif /* !DOPPLE_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

/** Returns the composite dopple version (see @c DOPPLE_VER).
 */
unsigned
dopple_version(void);

/** Obtain a string describing a @c dopple_rc_t value.
 *
 * @param rc Result code;
 *
 * @return A non-NULL, static, nul-terminated string naming the enumerator
 *   (e.g. `DOPPLE_RC_SUCCESS`). Unrecognised codes yield
 *   `"(unrecognised)"`;
 */
const char*
dopple_rc_toString(
    dopple_rc_t rc
);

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
 * `file:` URIs yield @c DOPPLE_DEFAULT_REMOTE_NAME (`origin`). Apply
 * owner-translations from configuration and CLI `--translate` afterwards
 * with @c dopple_translate_owner().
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

/** Write the default configuration path (`$HOME/.sis_dopple`).
 *
 * On Windows, @c USERPROFILE is used when @c HOME is unset.
 *
 * @param dest Destination string. Must not be NULL; must be initialised
 *   (e.g. from @c cstring_t_DEFAULT). On success, previous contents are
 *   replaced;
 *
 * @retval DOPPLE_RC_SUCCESS @a dest holds the path;
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a dest is NULL, or neither @c HOME
 *   nor @c USERPROFILE is set;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 */
dopple_rc_t
dopple_config_default_path(
    cstring_t* dest
);

/** Release heap storage owned by @a cfg and reset it to empty.
 *
 * @param cfg Configuration to destroy. NULL is ignored;
 */
void
dopple_config_destroy(
    dopple_config_t* cfg
);

/** Initialise @a cfg to empty (no translations).
 *
 * @param cfg Configuration to initialise. NULL is ignored;
 */
void
dopple_config_init(
    dopple_config_t* cfg
);

/** Load @c $HOME/.sis_dopple (see @c dopple_config_default_path()).
 *
 * A missing file, or an unset home directory, yields success with empty
 * translations. An unreadable or invalid file yields
 * @c DOPPLE_RC_CONFIG_ERROR and fills @a cfg->error with source, line,
 * offset, and a parser/validation message where known.
 *
 * @param cfg Configuration to fill. Must not be NULL. Previous contents
 *   are replaced;
 *
 * @retval DOPPLE_RC_SUCCESS @a cfg is populated (possibly empty);
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a cfg is NULL;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 * @retval DOPPLE_RC_CONFIG_ERROR the file exists but is unreadable or
 *   invalid; @a cfg->error holds source, line, offset, and detail when
 *   known;
 */
dopple_rc_t
dopple_config_load_default(
    dopple_config_t* cfg
);

/** Load owner-translations from a TOML file.
 *
 * A missing file yields success with empty translations. The expected
 * table is `[owner-translations]` with string values, e.g.
 * `synesissoftware = "ss"`. Other top-level keys are ignored.
 *
 * @param cfg Configuration to fill. Must not be NULL. Previous contents
 *   are replaced;
 * @param path Filesystem path. Must not be NULL or empty;
 *
 * @retval DOPPLE_RC_SUCCESS @a cfg is populated (possibly empty);
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a cfg or @a path is invalid;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 * @retval DOPPLE_RC_CONFIG_ERROR the file exists but is unreadable or
 *   invalid; @a cfg->error holds source, line, offset, and detail when
 *   known;
 */
dopple_rc_t
dopple_config_load_from_file(
    dopple_config_t*    cfg
,   const char*         path
);

/** Load owner-translations from a TOML document in memory.
 *
 * @param cfg Configuration to fill. Must not be NULL. Previous contents
 *   are replaced;
 * @param toml TOML text. Must not be NULL (empty is valid);
 *
 * @retval DOPPLE_RC_SUCCESS @a cfg is populated (possibly empty);
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a cfg or @a toml is NULL;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 * @retval DOPPLE_RC_CONFIG_ERROR the document is not valid TOML, or
 *   `[owner-translations]` is present but not a table of non-empty
 *   strings; @a cfg->error holds line, offset, and detail when known;
 */
dopple_rc_t
dopple_config_load_from_string(
    dopple_config_t*    cfg
,   const char*         toml
);

/** Add or replace an owner-translation.
 *
 * If @a from is already present, @a to replaces the previous mapping
 * (CLI overrides of configuration). Otherwise a new entry is appended.
 *
 * @param cfg Configuration to mutate. Must not be NULL;
 * @param from Repository owner. Must not be NULL or empty;
 * @param to Remote name. Must not be NULL or empty;
 *
 * @retval DOPPLE_RC_SUCCESS the mapping is stored;
 * @retval DOPPLE_RC_INVALID_ARGUMENT an argument is invalid;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 */
dopple_rc_t
dopple_config_add_translation(
    dopple_config_t*    cfg
,   const char*         from
,   const char*         to
);

/** Add or replace an owner-translation from an `owner=remote` specifier.
 *
 * @param cfg Configuration to mutate. Must not be NULL;
 * @param spec Specifier of the form `owner=remote`. Must not be NULL;
 *
 * @retval DOPPLE_RC_SUCCESS the mapping is stored;
 * @retval DOPPLE_RC_INVALID_ARGUMENT @a spec is NULL or not `owner=remote`
 *   with non-empty parts;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 */
dopple_rc_t
dopple_config_add_translation_spec(
    dopple_config_t*    cfg
,   const char*         spec
);

/** Apply owner-translations to an inferred owner / remote name.
 *
 * Exact, case-sensitive match against @c cfg->translations[].from. If
 * @a cfg is empty or has no match, @a dest is set to @a owner unchanged.
 * CLI `--translate` mappings should be added with
 * @c dopple_config_add_translation() after loading configuration so they
 * take precedence.
 *
 * @param cfg Loaded configuration. Must not be NULL;
 * @param owner Inferred owner or remote name. Must not be NULL or empty;
 * @param dest Destination string. Must not be NULL; must be initialised
 *   (e.g. from @c cstring_t_DEFAULT). On success, previous contents are
 *   replaced;
 *
 * @retval DOPPLE_RC_SUCCESS @a dest holds the translated (or unchanged)
 *   name;
 * @retval DOPPLE_RC_INVALID_ARGUMENT an argument is invalid;
 * @retval DOPPLE_RC_OUT_OF_MEMORY allocation failed;
 */
dopple_rc_t
dopple_translate_owner(
    const dopple_config_t*  cfg
,   const char*             owner
,   cstring_t*              dest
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

