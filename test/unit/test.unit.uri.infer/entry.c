/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/test.unit.uri.infer/entry.c
 *
 * Purpose: Unit tests for dopple_infer_clone_uri().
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


/** @file test/unit/test.unit.uri.infer/entry.c
 *
 * @brief [C] Unit tests for dopple_infer_clone_uri().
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

static void TEST_dopple_infer_clone_uri_NULL_spec(void);
static void TEST_dopple_infer_clone_uri_NULL_dest(void);
static void TEST_dopple_infer_clone_uri_EMPTY_spec(void);
static void TEST_dopple_infer_clone_uri_PREFIXES_https_FOR_HOST_PATH(void);
static void TEST_dopple_infer_clone_uri_PREFIXES_https_FOR_localhost_PATH(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_https_SCHEME(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_ssh_SCHEME(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_git_SCHEME(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_scp_LIKE(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_ABSOLUTE_PATH(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_RELATIVE_PATH(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_HOME_PATH(void);
static void TEST_dopple_infer_clone_uri_PRESERVES_LOCAL_NAME_WITH_DOT(void);


/* /////////////////////////////////////////////////////////////////////////
 * macros
 */

#define assert_infer_eq(spec, expected)                                 \
                                                                        \
    do                                                                  \
    {                                                                   \
        cstring_t dest = cstring_t_DEFAULT;                             \
                                                                        \
        TEST_INT_EQ(                                                    \
            DOPPLE_RC_SUCCESS                                           \
        ,   dopple_infer_clone_uri((spec), &dest)                       \
        );                                                              \
        TEST_MS_EQ((expected), dest.ptr);                               \
                                                                        \
        cstring_destroy(&dest);                                         \
    } while (0)


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity;

    XTESTS_COMMANDLINE_PARSE_VERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("dopple.unit.uri.infer", verbosity))
    {
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_NULL_spec);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_NULL_dest);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_EMPTY_spec);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PREFIXES_https_FOR_HOST_PATH);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PREFIXES_https_FOR_localhost_PATH);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_https_SCHEME);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_ssh_SCHEME);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_git_SCHEME);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_scp_LIKE);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_ABSOLUTE_PATH);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_RELATIVE_PATH);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_HOME_PATH);
        XTESTS_RUN_CASE(TEST_dopple_infer_clone_uri_PRESERVES_LOCAL_NAME_WITH_DOT);

        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_dopple_infer_clone_uri_NULL_spec(void)
{
    cstring_t dest = cstring_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_infer_clone_uri(NULL, &dest));

    cstring_destroy(&dest);
}

static void TEST_dopple_infer_clone_uri_NULL_dest(void)
{
    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_infer_clone_uri("github.com/synesissoftware/xqsr3", NULL));
}

static void TEST_dopple_infer_clone_uri_EMPTY_spec(void)
{
    cstring_t dest = cstring_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_infer_clone_uri("", &dest));

    cstring_destroy(&dest);
}

static void TEST_dopple_infer_clone_uri_PREFIXES_https_FOR_HOST_PATH(void)
{
    assert_infer_eq(
        "github.com/synesissoftware/xqsr3"
    ,   "https://github.com/synesissoftware/xqsr3"
    );
}

static void TEST_dopple_infer_clone_uri_PREFIXES_https_FOR_localhost_PATH(void)
{
    assert_infer_eq(
        "localhost/synesissoftware/xqsr3"
    ,   "https://localhost/synesissoftware/xqsr3"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_https_SCHEME(void)
{
    assert_infer_eq(
        "https://github.com/synesissoftware/xqsr3"
    ,   "https://github.com/synesissoftware/xqsr3"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_ssh_SCHEME(void)
{
    assert_infer_eq(
        "ssh://git@github.com/synesissoftware/xqsr3.git"
    ,   "ssh://git@github.com/synesissoftware/xqsr3.git"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_git_SCHEME(void)
{
    assert_infer_eq(
        "git://github.com/synesissoftware/xqsr3.git"
    ,   "git://github.com/synesissoftware/xqsr3.git"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_scp_LIKE(void)
{
    assert_infer_eq(
        "git@github.com:synesissoftware/xqsr3.git"
    ,   "git@github.com:synesissoftware/xqsr3.git"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_ABSOLUTE_PATH(void)
{
    assert_infer_eq(
        "/tmp/synesissoftware/xqsr3.git"
    ,   "/tmp/synesissoftware/xqsr3.git"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_RELATIVE_PATH(void)
{
    assert_infer_eq(
        "./xqsr3"
    ,   "./xqsr3"
    );
    assert_infer_eq(
        "../xqsr3"
    ,   "../xqsr3"
    );
    assert_infer_eq(
        "xqsr3"
    ,   "xqsr3"
    );
    assert_infer_eq(
        "synesissoftware/xqsr3"
    ,   "synesissoftware/xqsr3"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_HOME_PATH(void)
{
    assert_infer_eq(
        "~/src/xqsr3"
    ,   "~/src/xqsr3"
    );
}

static void TEST_dopple_infer_clone_uri_PRESERVES_LOCAL_NAME_WITH_DOT(void)
{
    assert_infer_eq(
        "readme.md"
    ,   "readme.md"
    );
}


/* ///////////////////////////// end of file //////////////////////////// */
