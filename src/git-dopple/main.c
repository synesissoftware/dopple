/* /////////////////////////////////////////////////////////////////////////
 * File:    src/git-dopple/main.c
 *
 * Purpose: Entry point for the git-dopple program (Pantheios.Extras.Main).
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


/** \file src/git-dopple/main.c
 *
 * \brief [C] Entry point for the git-dopple program (Pantheios.Extras.Main).
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>

#include <clasp/clasp.h>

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


static clasp_alias_t const Aliases[] = {

    CLASP_GAP_SECTION("standard flags:"),

    CLASP_FLAG(NULL, "--help", "displays this help and terminates"),
    CLASP_FLAG(NULL, "--version", "displays version information and terminates"),

    CLASP_ALIAS_ARRAY_TERMINATOR
};


/* /////////////////////////////////////////////////////////////////////////
 * functions
 */

static
int
run(
    const clasp_arguments_t*    args,
    const clasp_alias_t*        aliases
)
{
    const clasp_argument_t* firstUnusedFlagOrOption;
    int                     flags = 0;


    /* handle standard flags first */

    if (clasp_flagIsSpecified(args, "--help")) {

        stcc_show_help(
            args
        ,   aliases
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

    if (clasp_flagIsSpecified(args, "--version")) {

        stcc_show_version(
            stdout
        ,   TOOLNAME
        ,   PROGRAM_VER_MAJOR, PROGRAM_VER_MINOR, PROGRAM_VER_PATCH, PROGRAM_VER_ALPHABETA
        );

        return EXIT_SUCCESS;
    }


    /* handle application-specific flags/options/values */

    /* ** TODO: handle the repository ** */


    /* check for unrecognised flags/options */

    clasp_checkAllFlags(args, aliases, &flags);

    if (0 != clasp_reportUnusedFlagsAndOptions(args, &firstUnusedFlagOrOption, 0)) {

        fprintf(
            stderr
        ,   "%.*s: unrecognised flag/option: '%.*s'\n"
        ,   SIS_DOTSTAR(args->programName)
        ,   SIS_DOTSTAR(firstUnusedFlagOrOption->resolvedName)
        );

        return EXIT_FAILURE;
    }

    fprintf(
        stderr
    ,   "%.*s: clone is not implemented yet; use --help for usage\n"
    ,   SIS_DOTSTAR(args->programName)
    );


    (void)dopple_version();

    return EXIT_FAILURE;
}


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

static
int
main0(int argc, char* argv[])
{
    unsigned                            flags   = 0;
    const clasp_alias_t*                aliases = Aliases;
    const clasp_diagnostic_context_t*   ctxt    = NULL;
    const clasp_arguments_t*            args    = NULL;
    int                                 xc;

    {
        int const r = clasp_parseArguments(
            flags
        ,   argc
        ,   argv
        ,   aliases
        ,   ctxt
        ,   &args
        );

        if (0 != r) {

            fprintf(stderr, "%s: failed to initialise the command-line parsing libraries: %s\n", TOOLNAME, strerror(r));

            return EXIT_FAILURE;
        }
    }

    xc = run(args, aliases);

    clasp_releaseArguments(args);

    return xc;
}

int main(int argc, char* argv[])
{
    return pantheios_extras_main_invoke(argc, argv, main0, TOOLNAME, NULL);
}


/* ///////////////////////////// end of file //////////////////////////// */
