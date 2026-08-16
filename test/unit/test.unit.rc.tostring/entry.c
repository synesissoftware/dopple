/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/test.unit.rc.tostring/entry.c
 *
 * Purpose: Unit tests for dopple_rc_toString().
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


/** @file test/unit/test.unit.rc.tostring/entry.c
 *
 * @brief [C] Unit tests for dopple_rc_toString().
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>

#include <xtests/terse-api.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_dopple_rc_toString_SUCCESS(void);
static void TEST_dopple_rc_toString_INVALID_ARGUMENT(void);
static void TEST_dopple_rc_toString_OUT_OF_MEMORY(void);
static void TEST_dopple_rc_toString_CONFIG_ERROR(void);
static void TEST_dopple_rc_toString_UNRECOGNISED(void);


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity;

    XTESTS_COMMANDLINE_PARSE_VERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("dopple.unit.rc.tostring", verbosity))
    {
        XTESTS_RUN_CASE(TEST_dopple_rc_toString_SUCCESS);
        XTESTS_RUN_CASE(TEST_dopple_rc_toString_INVALID_ARGUMENT);
        XTESTS_RUN_CASE(TEST_dopple_rc_toString_OUT_OF_MEMORY);
        XTESTS_RUN_CASE(TEST_dopple_rc_toString_CONFIG_ERROR);
        XTESTS_RUN_CASE(TEST_dopple_rc_toString_UNRECOGNISED);

        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_dopple_rc_toString_SUCCESS(void)
{
    TEST_MS_EQ("DOPPLE_RC_SUCCESS", dopple_rc_toString(DOPPLE_RC_SUCCESS));
}

static void TEST_dopple_rc_toString_INVALID_ARGUMENT(void)
{
    TEST_MS_EQ("DOPPLE_RC_INVALID_ARGUMENT", dopple_rc_toString(DOPPLE_RC_INVALID_ARGUMENT));
}

static void TEST_dopple_rc_toString_OUT_OF_MEMORY(void)
{
    TEST_MS_EQ("DOPPLE_RC_OUT_OF_MEMORY", dopple_rc_toString(DOPPLE_RC_OUT_OF_MEMORY));
}

static void TEST_dopple_rc_toString_CONFIG_ERROR(void)
{
    TEST_MS_EQ("DOPPLE_RC_CONFIG_ERROR", dopple_rc_toString(DOPPLE_RC_CONFIG_ERROR));
}

static void TEST_dopple_rc_toString_UNRECOGNISED(void)
{
    TEST_MS_EQ("(unrecognised)", dopple_rc_toString((dopple_rc_t)-1));
}


/* ///////////////////////////// end of file //////////////////////////// */
