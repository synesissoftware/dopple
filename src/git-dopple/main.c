/* /////////////////////////////////////////////////////////////////////////
 * File:    src/git-dopple/main.c
 *
 * Purpose: Entry point for the git-dopple program (Pantheios.Extras.Main).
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


/** @file src/git-dopple/main.c
 *
 * @brief [C] Entry point for git-dopple (Pantheios.Extras.Main).
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>

#include <clasp/clasp.h>
#include <clasp/main.h>

#include <sistools/common/usage.h>

#include <pantheios/extras/main.h>
#include <pantheios/pantheios.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * macros
 */

#define SIS_DOTSTAR(slice)      (int)(slice).len, (slice).ptr


/* /////////////////////////////////////////////////////////////////////////
 * constants
 */

#define TOOLNAME                "git-dopple"
#define PROGRAM_VER_MAJOR       DOPPLE_VER_MAJOR
#define PROGRAM_VER_MINOR       DOPPLE_VER_MINOR
#define PROGRAM_VER_PATCH       DOPPLE_VER_PATCH
#define PROGRAM_VER_ALPHABETA   DOPPLE_VER_ALPHABETA
#define SUMMARY                 "Synesis System Tools"
#define COPYRIGHT               "Copyright (c) 2026 Synesis Information Systems"
#define DESCRIPTION             "A more capable git clone, invoked as git dopple"
#define USAGE                   TOOLNAME " [ ... flags/options ... ] [ <repository> ]"


static const clasp_alias_t Aliases[] = {

    CLASP_GAP_SECTION("standard flags:"),

    CLASP_FLAG(NULL, "--help", "displays this help and terminates"),
    CLASP_FLAG(NULL, "--version", "displays version information and terminates"),

    CLASP_GAP_SECTION("owner-translations:"),

    CLASP_OPTION("-t", "--translate", "override an owner-translation as owner=remote (repeatable)", NULL),

    CLASP_ALIAS_ARRAY_TERMINATOR
};


/* /////////////////////////////////////////////////////////////////////////
 * functions
 */

/** Release every heap object owned by a `run()` invocation. */
static
void
destroy_run_state_(
    dopple_config_t*    cfg
,   cstring_t*          cfgpath
,   cstring_t*          name
,   cstring_t*          remote
,   cstring_t*          uri
,   cstring_t*          spec
)
{
    dopple_config_destroy(cfg);
    cstring_destroy(cfgpath);
    cstring_destroy(name);
    cstring_destroy(remote);
    cstring_destroy(uri);
    cstring_destroy(spec);
}

/** Print one compiler-style `file:line[:offset]: detail` line.
 *
 * Line is omitted when unknown (0); offset is omitted unless both line
 * and offset are known. There is no second `DOPPLE_RC_CONFIG_ERROR`
 * envelope.
 */
static
void
report_config_error_(
    clasp_slice_t           programName
,   const dopple_config_t*  cfg
,   const char*             path
)
{
    const char* source  =   path;
    const char* detail  =   dopple_rc_toString(DOPPLE_RC_CONFIG_ERROR);

    if (NULL != cfg->error.source.ptr && '\0' != cfg->error.source.ptr[0])
    {
        source = cfg->error.source.ptr;
    }

    if (NULL == source || '\0' == source[0])
    {
        source = "<string>";
    }

    if (NULL != cfg->error.detail.ptr && '\0' != cfg->error.detail.ptr[0])
    {
        detail = cfg->error.detail.ptr;
    }

    if (0 != cfg->error.line && 0 != cfg->error.offset)
    {
        fprintf(
            stderr
        ,   "%.*s: %s:%d:%d: %s\n"
        ,   SIS_DOTSTAR(programName)
        ,   source
        ,   cfg->error.line
        ,   cfg->error.offset
        ,   detail
        );
    }
    else if (0 != cfg->error.line)
    {
        fprintf(
            stderr
        ,   "%.*s: %s:%d: %s\n"
        ,   SIS_DOTSTAR(programName)
        ,   source
        ,   cfg->error.line
        ,   detail
        );
    }
    else
    {
        fprintf(
            stderr
        ,   "%.*s: %s: %s\n"
        ,   SIS_DOTSTAR(programName)
        ,   source
        ,   detail
        );
    }
}

/** True when @a arg resolved to `--translate` (`-t` included). */
static
int
is_translate_option_(
    const clasp_argument_t* arg
)
{
    static const char       name[]  =   "--translate";
    size_t const            n       =   sizeof(name) - 1;

    return n == arg->resolvedName.len && 0 == strncmp(arg->resolvedName.ptr, name, n);
}

/** Apply each `--translate` / `-t` `owner=remote` over loaded config.
 *
 * Walks `args->flagsAndOptions` in order. Does not call
 * `clasp_useArgument` (that is done once in `main_clasp` before unused-
 * flag reporting). Empty parts or a missing `=` are invalid.
 */
static
int
apply_cli_translations_(
    const clasp_arguments_t*    args
,   dopple_config_t*            cfg
)
{
    size_t i;

    for (i = 0; i < args->numFlagsAndOptions; ++i)
    {
        const clasp_argument_t* const opt = &args->flagsAndOptions[i];

        if (!is_translate_option_(opt))
        {
            continue;
        }

        if (0 == opt->value.len)
        {
            fprintf(
                stderr
            ,   "%.*s: missing value for --translate; expected owner=remote\n"
            ,   SIS_DOTSTAR(args->programName)
            );

            return EXIT_FAILURE;
        }

        {
            cstring_t   spec    =   cstring_t_DEFAULT;
            dopple_rc_t rc;

            if (CSTRING_RC_SUCCESS != cstring_createLen(&spec, opt->value.ptr, opt->value.len))
            {
                fprintf(
                    stderr
                ,   "%.*s: out of memory\n"
                ,   SIS_DOTSTAR(args->programName)
                );

                return EXIT_FAILURE;
            }

            rc = dopple_config_add_translation_spec(cfg, spec.ptr);
            cstring_destroy(&spec);

            if (DOPPLE_RC_INVALID_ARGUMENT == rc)
            {
                fprintf(
                    stderr
                ,   "%.*s: invalid --translate value '%.*s'; expected owner=remote\n"
                ,   SIS_DOTSTAR(args->programName)
                ,   SIS_DOTSTAR(opt->value)
                );

                return EXIT_FAILURE;
            }

            if (DOPPLE_RC_SUCCESS != rc)
            {
                fprintf(
                    stderr
                ,   "%.*s: out of memory\n"
                ,   SIS_DOTSTAR(args->programName)
                );

                return EXIT_FAILURE;
            }
        }
    }

    return EXIT_SUCCESS;
}

/** Infer URI and remote, apply translations, print them; clone is not done.
 */
static
int
run(const clasp_arguments_t* args)
{
    /* handle values */

    {
        const clasp_slice_t spec_slice = args->values[0].value;
        cstring_t           spec       = cstring_t_DEFAULT;
        cstring_t           uri        = cstring_t_DEFAULT;
        cstring_t           remote     = cstring_t_DEFAULT;
        cstring_t           name       = cstring_t_DEFAULT;
        cstring_t           cfgpath    = cstring_t_DEFAULT;
        dopple_config_t     cfg        = dopple_config_t_DEFAULT;
        dopple_rc_t         rc;
        dopple_rc_t         path_rc;

        path_rc = dopple_config_default_path(&cfgpath);

        if (DOPPLE_RC_SUCCESS == path_rc)
        {
            rc = dopple_config_load_from_file(&cfg, cfgpath.ptr);
        }
        else if (DOPPLE_RC_INVALID_ARGUMENT == path_rc)
        {
            rc = DOPPLE_RC_SUCCESS;
        }
        else
        {
            rc = path_rc;
        }

        if (DOPPLE_RC_CONFIG_ERROR == rc)
        {
            report_config_error_(args->programName, &cfg, cfgpath.ptr);

            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        if (DOPPLE_RC_SUCCESS != rc)
        {
            fprintf(
                stderr
            ,   "%.*s: out of memory\n"
            ,   SIS_DOTSTAR(args->programName)
            );

            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        if (EXIT_SUCCESS != apply_cli_translations_(args, &cfg))
        {
            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        if (CSTRING_RC_SUCCESS != cstring_createLen(&spec, spec_slice.ptr, spec_slice.len))
        {
            fprintf(
                stderr
            ,   "%.*s: out of memory\n"
            ,   SIS_DOTSTAR(args->programName)
            );

            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        rc = dopple_infer_clone_uri(spec.ptr, &uri);

        if (DOPPLE_RC_SUCCESS != rc)
        {
            fprintf(
                stderr
            ,   "%.*s: failed to infer clone URI from '%s': %s\n"
            ,   SIS_DOTSTAR(args->programName)
            ,   spec.ptr
            ,   dopple_rc_toString(rc)
            );

            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        rc = dopple_infer_remote_name(spec.ptr, &remote);

        if (DOPPLE_RC_SUCCESS != rc)
        {
            fprintf(
                stderr
            ,   "%.*s: failed to infer remote name from '%s': %s\n"
            ,   SIS_DOTSTAR(args->programName)
            ,   spec.ptr
            ,   dopple_rc_toString(rc)
            );

            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        rc = dopple_translate_owner(&cfg, remote.ptr, &name);

        if (DOPPLE_RC_SUCCESS != rc)
        {
            fprintf(
                stderr
            ,   "%.*s: failed to apply owner-translations to '%s': %s\n"
            ,   SIS_DOTSTAR(args->programName)
            ,   remote.ptr
            ,   dopple_rc_toString(rc)
            );

            destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);

            return EXIT_FAILURE;
        }

        fprintf(stdout, "%s\n", uri.ptr);
        fprintf(stdout, "remote: %s\n", name.ptr);
        fflush(stdout);

        destroy_run_state_(&cfg, &cfgpath, &name, &remote, &uri, &spec);
    }

    fprintf(
        stderr
    ,   "%.*s: clone is not implemented yet\n"
    ,   SIS_DOTSTAR(args->programName)
    );

    return EXIT_FAILURE;
}


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

/** Standard flags, mark `--translate` used, require one repository value.
 */
static
int
main_clasp(clasp_arguments_t const* args)
{
    const clasp_argument_t* firstUnusedFlagOrOption;
    int                     flags = 0;


    /* handle standard flags first */

    if (clasp_flagIsSpecified(args, "--help"))
    {
        stcc_show_help(
            args
        ,   Aliases
        ,   stdout
        ,   TOOLNAME
        ,   SUMMARY
        ,   COPYRIGHT
        ,   DESCRIPTION
        ,   USAGE
        ,   PROGRAM_VER_MAJOR, PROGRAM_VER_MINOR, PROGRAM_VER_PATCH, PROGRAM_VER_ALPHABETA
        );

        return EXIT_SUCCESS;
    }

    if (clasp_flagIsSpecified(args, "--version"))
    {
        stcc_show_version(
            stdout
        ,   TOOLNAME
        ,   PROGRAM_VER_MAJOR, PROGRAM_VER_MINOR, PROGRAM_VER_PATCH, PROGRAM_VER_ALPHABETA
        );

        return EXIT_SUCCESS;
    }


    /* handle application-specific flags/options */

    /* Mark `--translate` used here so `clasp_reportUnusedFlagsAndOptions`
     * does not treat it as unknown. Do not call `clasp_useArgument`
     * again in `apply_cli_translations_` (CLASP: "argument already used").
     */

    {
        size_t i;

        for (i = 0; i < args->numFlagsAndOptions; ++i)
        {
            const clasp_argument_t* const opt = &args->flagsAndOptions[i];

            if (is_translate_option_(opt) && !clasp_argumentIsUsed(args, opt))
            {
                clasp_useArgument(args, opt);
            }
        }
    }


    /* handle values */

    switch (args->numValues)
    {
    case 0:

        fprintf(
            stderr
        ,   "%.*s: missing repository; use --help for usage\n"
        ,   SIS_DOTSTAR(args->programName)
        );

        return EXIT_FAILURE;
    case 1:

        break;
    default:

        fprintf(
            stderr
        ,   "%.*s: unexpected extra argument: '%.*s'\n"
        ,   SIS_DOTSTAR(args->programName)
        ,   SIS_DOTSTAR(args->values[1].value)
        );

        return EXIT_FAILURE;
    }


    /* check for unrecognised flags/options */

    clasp_checkAllFlags(args, Aliases, &flags);

    if (0 != clasp_reportUnusedFlagsAndOptions(args, &firstUnusedFlagOrOption, 0))
    {
        fprintf(
            stderr
        ,   "%.*s: unrecognised flag/option: '%.*s'\n"
        ,   SIS_DOTSTAR(args->programName)
        ,   SIS_DOTSTAR(firstUnusedFlagOrOption->resolvedName)
        );

        return EXIT_FAILURE;
    }


    return run(args);
}

/** Parse argv with **CLASP** and invoke `main_clasp`. */
static
int
main_pantheios(int argc, char* argv[])
{
    int const clflags   =   0
                        |   CLASP_F_TREAT_SINGLEHYPHEN_AS_VALUE
                        ;

    return clasp_main_invoke(argc, argv, main_clasp, TOOLNAME, Aliases, clflags, NULL);
}

/** Process identity and **Pantheios.Extras.Main** around the CLASP entry.
 */
int main(int argc, char* argv[])
{
    return pantheios_extras_main_invoke(argc, argv, main_pantheios, TOOLNAME, NULL);
}


/* ///////////////////////////// end of file //////////////////////////// */
