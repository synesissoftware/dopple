/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/test.unit.skeleton/entry.c
 *
 * Purpose: Skeleton unit test for dopple.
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


/** \file test/unit/test.unit.skeleton/entry.c
 *
 * \brief [C] Skeleton unit test for dopple.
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

static void TEST_dopple_version_MATCHES_DOPPLE_VER(void);
static void TEST_dopple_version_IS_0_0_0(void);


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity;

    XTESTS_COMMANDLINE_PARSE_VERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("dopple.unit.skeleton", verbosity))
    {
        XTESTS_RUN_CASE(TEST_dopple_version_MATCHES_DOPPLE_VER);
        XTESTS_RUN_CASE(TEST_dopple_version_IS_0_0_0);

        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_dopple_version_MATCHES_DOPPLE_VER(void)
{
    TEST_INT_EQ((unsigned)DOPPLE_VER, dopple_version());
}

static void TEST_dopple_version_IS_0_0_0(void)
{
    const unsigned ver = dopple_version();

    TEST_INT_EQ(0u, (ver >> 24) & 0xFFu);
    TEST_INT_EQ(0u, (ver >> 16) & 0xFFu);
    TEST_INT_EQ(0u, (ver >>  8) & 0xFFu);
    TEST_INT_EQ((unsigned)DOPPLE_VER_MAJOR, (ver >> 24) & 0xFFu);
    TEST_INT_EQ((unsigned)DOPPLE_VER_MINOR, (ver >> 16) & 0xFFu);
    TEST_INT_EQ((unsigned)DOPPLE_VER_PATCH, (ver >>  8) & 0xFFu);
}


/* ///////////////////////////// end of file //////////////////////////// */

