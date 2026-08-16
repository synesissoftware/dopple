/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/test.unit.config.translate/entry.c
 *
 * Purpose: Unit tests for owner-translations from configuration and CLI.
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


/** @file test/unit/test.unit.config.translate/entry.c
 *
 * @brief [C] Unit tests for owner-translations from configuration.
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>

#include <xtests/terse-api.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_dopple_config_load_from_string_NULL_cfg(void);
static void TEST_dopple_config_load_from_string_NULL_toml(void);
static void TEST_dopple_config_load_from_file_NULL_cfg(void);
static void TEST_dopple_config_load_from_file_NULL_path(void);
static void TEST_dopple_config_load_from_file_EMPTY_path(void);
static void TEST_dopple_translate_owner_NULL_cfg(void);
static void TEST_dopple_translate_owner_NULL_owner(void);
static void TEST_dopple_translate_owner_EMPTY_owner(void);
static void TEST_dopple_translate_owner_NULL_dest(void);
static void TEST_dopple_config_add_translation_NULL_cfg(void);
static void TEST_dopple_config_add_translation_NULL_from(void);
static void TEST_dopple_config_add_translation_EMPTY_from(void);
static void TEST_dopple_config_add_translation_NULL_to(void);
static void TEST_dopple_config_add_translation_EMPTY_to(void);
static void TEST_dopple_config_add_translation_APPENDS(void);
static void TEST_dopple_config_add_translation_REPLACES(void);
static void TEST_dopple_config_add_translation_OVERRIDES_LOADED_MAPPING(void);
static void TEST_dopple_config_add_translation_spec_NULL_cfg(void);
static void TEST_dopple_config_add_translation_spec_NULL_spec(void);
static void TEST_dopple_config_add_translation_spec_MISSING_EQUALS(void);
static void TEST_dopple_config_add_translation_spec_EMPTY_OWNER(void);
static void TEST_dopple_config_add_translation_spec_EMPTY_REMOTE(void);
static void TEST_dopple_config_add_translation_spec_OWNER_EQ_REMOTE(void);
static void TEST_dopple_config_load_from_string_EMPTY(void);
static void TEST_dopple_config_load_from_string_MISSING_TABLE(void);
static void TEST_dopple_config_load_from_string_MATCH(void);
static void TEST_dopple_config_load_from_string_UNMATCHED_IS_IDENTITY(void);
static void TEST_dopple_config_load_from_string_CASE_SENSITIVE(void);
static void TEST_dopple_config_load_from_string_IGNORES_OTHER_TABLES(void);
static void TEST_dopple_config_load_from_string_MALFORMED(void);
static void TEST_dopple_config_load_from_string_MALFORMED_HAS_LINE(void);
static void TEST_dopple_config_load_from_string_UNQUOTED_VALUE_HAS_LINE(void);
static void TEST_dopple_config_load_from_string_TABLE_NOT_TABLE(void);
static void TEST_dopple_config_load_from_string_NON_STRING_VALUE(void);
static void TEST_dopple_config_load_from_string_NON_STRING_VALUE_HAS_LOCATION(void);
static void TEST_dopple_config_load_from_string_EMPTY_VALUE(void);
static void TEST_dopple_config_load_from_file_MISSING(void);
static void TEST_dopple_config_load_from_file_VALID(void);
static void TEST_dopple_config_load_from_file_MALFORMED_HAS_SOURCE_AND_LINE(void);
static void TEST_dopple_config_default_path_UNDER_HOME(void);


/* /////////////////////////////////////////////////////////////////////////
 * macros
 */

#define assert_translate_eq(cfg, owner, expected)                       \
                                                                        \
    do                                                                  \
    {                                                                   \
        cstring_t dest = cstring_t_DEFAULT;                             \
                                                                        \
        TEST_INT_EQ(                                                    \
            DOPPLE_RC_SUCCESS                                           \
        ,   dopple_translate_owner((cfg), (owner), &dest)               \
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

    if (XTESTS_START_RUNNER("dopple.unit.config.translate", verbosity))
    {
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_NULL_cfg);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_NULL_toml);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_file_NULL_cfg);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_file_NULL_path);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_file_EMPTY_path);
        XTESTS_RUN_CASE(TEST_dopple_translate_owner_NULL_cfg);
        XTESTS_RUN_CASE(TEST_dopple_translate_owner_NULL_owner);
        XTESTS_RUN_CASE(TEST_dopple_translate_owner_EMPTY_owner);
        XTESTS_RUN_CASE(TEST_dopple_translate_owner_NULL_dest);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_NULL_cfg);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_NULL_from);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_EMPTY_from);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_NULL_to);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_EMPTY_to);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_APPENDS);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_REPLACES);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_OVERRIDES_LOADED_MAPPING);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_spec_NULL_cfg);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_spec_NULL_spec);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_spec_MISSING_EQUALS);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_spec_EMPTY_OWNER);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_spec_EMPTY_REMOTE);
        XTESTS_RUN_CASE(TEST_dopple_config_add_translation_spec_OWNER_EQ_REMOTE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_EMPTY);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_MISSING_TABLE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_MATCH);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_UNMATCHED_IS_IDENTITY);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_CASE_SENSITIVE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_IGNORES_OTHER_TABLES);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_MALFORMED);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_MALFORMED_HAS_LINE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_UNQUOTED_VALUE_HAS_LINE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_TABLE_NOT_TABLE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_NON_STRING_VALUE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_NON_STRING_VALUE_HAS_LOCATION);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_string_EMPTY_VALUE);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_file_MISSING);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_file_VALID);
        XTESTS_RUN_CASE(TEST_dopple_config_load_from_file_MALFORMED_HAS_SOURCE_AND_LINE);
        XTESTS_RUN_CASE(TEST_dopple_config_default_path_UNDER_HOME);

        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_dopple_config_load_from_string_NULL_cfg(void)
{
    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_load_from_string(NULL, ""));
}

static void TEST_dopple_config_load_from_string_NULL_toml(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_load_from_string(&cfg, NULL));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_file_NULL_cfg(void)
{
    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_load_from_file(NULL, "/tmp/x"));
}

static void TEST_dopple_config_load_from_file_NULL_path(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_load_from_file(&cfg, NULL));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_file_EMPTY_path(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_load_from_file(&cfg, ""));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_translate_owner_NULL_cfg(void)
{
    cstring_t dest = cstring_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_translate_owner(NULL, "synesissoftware", &dest));

    cstring_destroy(&dest);
}

static void TEST_dopple_translate_owner_NULL_owner(void)
{
    dopple_config_t cfg  = dopple_config_t_DEFAULT;
    cstring_t       dest = cstring_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_translate_owner(&cfg, NULL, &dest));

    cstring_destroy(&dest);
    dopple_config_destroy(&cfg);
}

static void TEST_dopple_translate_owner_EMPTY_owner(void)
{
    dopple_config_t cfg  = dopple_config_t_DEFAULT;
    cstring_t       dest = cstring_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_translate_owner(&cfg, "", &dest));

    cstring_destroy(&dest);
    dopple_config_destroy(&cfg);
}

static void TEST_dopple_translate_owner_NULL_dest(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_translate_owner(&cfg, "synesissoftware", NULL));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_EMPTY(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_load_from_string(&cfg, ""));
    TEST_INT_EQ(0, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "synesissoftware");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_MISSING_TABLE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_string(&cfg, "answer = 42\n")
    );
    TEST_INT_EQ(0, (int)cfg.n_translations);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_MATCH(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = \"ss\"\n"
        )
    );
    TEST_INT_EQ(1, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "ss");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_UNMATCHED_IS_IDENTITY(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = \"ss\"\n"
        )
    );

    assert_translate_eq(&cfg, "octocat", "octocat");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_CASE_SENSITIVE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = \"ss\"\n"
        )
    );

    assert_translate_eq(&cfg, "SynesisSoftware", "SynesisSoftware");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_IGNORES_OTHER_TABLES(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[colour]\n"
            "enabled = true\n"
            "\n"
            "[owner-translations]\n"
            "synesissoftware = \"ss\"\n"
            "acme = \"ac\"\n"
        )
    );
    TEST_INT_EQ(2, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "ss");
    assert_translate_eq(&cfg, "acme", "ac");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_MALFORMED(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(&cfg, "[owner-translations\n")
    );
    TEST_INT_EQ(0, (int)cfg.n_translations);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_MALFORMED_HAS_LINE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(&cfg, "[owner-translations\n")
    );
    TEST_BOOLEAN_TRUE(cfg.error.line >= 1);
    TEST_BOOLEAN_TRUE(NULL != cfg.error.detail.ptr && cfg.error.detail.len > 0);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_UNQUOTED_VALUE_HAS_LINE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = ss\n"
        )
    );
    TEST_INT_EQ(2, cfg.error.line);
    TEST_BOOLEAN_TRUE(NULL != cfg.error.detail.ptr && cfg.error.detail.len > 0);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_TABLE_NOT_TABLE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(&cfg, "owner-translations = \"nope\"\n")
    );
    TEST_INT_EQ(1, cfg.error.line);
    TEST_MS_EQ("'owner-translations' must be a table of strings", cfg.error.detail.ptr);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_NON_STRING_VALUE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = 1\n"
        )
    );

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_NON_STRING_VALUE_HAS_LOCATION(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = 1\n"
        )
    );
    TEST_INT_EQ(2, cfg.error.line);
    TEST_BOOLEAN_TRUE(cfg.error.offset >= 1);
    TEST_MS_EQ("owner-translation values must be non-empty strings", cfg.error.detail.ptr);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_string_EMPTY_VALUE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_CONFIG_ERROR
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = \"\"\n"
        )
    );

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_file_MISSING(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_file(
            &cfg
        ,   "/no/such/dopple-config-9f3e2a1b.sis_dopple"
        )
    );
    TEST_INT_EQ(0, (int)cfg.n_translations);

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_load_from_file_VALID(void)
{
    char            path[]  =   "dopple-sis-XXXXXX";
    int const       fd      =   mkstemp(path);
    FILE*           fp;
    dopple_config_t cfg     =   dopple_config_t_DEFAULT;

    TEST_BOOLEAN_TRUE(fd >= 0);

    if (fd < 0)
    {
        dopple_config_destroy(&cfg);

        return;
    }

    fp = fdopen(fd, "w");

    TEST_PTR_NE(NULL, fp);

    if (NULL == fp)
    {
        close(fd);
        remove(path);
        dopple_config_destroy(&cfg);

        return;
    }

    fputs("[owner-translations]\nsynesissoftware = \"ss\"\n", fp);
    fclose(fp);

    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_load_from_file(&cfg, path));
    TEST_INT_EQ(1, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "ss");

    dopple_config_destroy(&cfg);
    remove(path);
}

static void TEST_dopple_config_load_from_file_MALFORMED_HAS_SOURCE_AND_LINE(void)
{
    char            path[]  =   "dopple-sis-XXXXXX";
    int const       fd      =   mkstemp(path);
    FILE*           fp;
    dopple_config_t cfg     =   dopple_config_t_DEFAULT;

    TEST_BOOLEAN_TRUE(fd >= 0);

    if (fd < 0)
    {
        dopple_config_destroy(&cfg);

        return;
    }

    fp = fdopen(fd, "w");

    TEST_PTR_NE(NULL, fp);

    if (NULL == fp)
    {
        close(fd);
        remove(path);
        dopple_config_destroy(&cfg);

        return;
    }

    fputs("[owner-translations]\nsynesissoftware = ss\n", fp);
    fclose(fp);

    TEST_INT_EQ(DOPPLE_RC_CONFIG_ERROR, dopple_config_load_from_file(&cfg, path));
    TEST_MS_EQ(path, cfg.error.source.ptr);
    TEST_INT_EQ(2, cfg.error.line);
    TEST_BOOLEAN_TRUE(NULL != cfg.error.detail.ptr && cfg.error.detail.len > 0);

    dopple_config_destroy(&cfg);
    remove(path);
}

static void TEST_dopple_config_default_path_UNDER_HOME(void)
{
    const char* const   home    =   getenv("HOME");
    cstring_t           dest    =   cstring_t_DEFAULT;

    if (NULL == home || '\0' == home[0])
    {
        TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_default_path(&dest));
    }
    else
    {
        size_t const home_len = strlen(home);

        TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_default_path(&dest));
        TEST_BOOLEAN_TRUE(dest.len > home_len);
        TEST_INT_EQ(0, strncmp(dest.ptr, home, home_len));
        TEST_CHAR_EQ('/', dest.ptr[home_len]);
        TEST_MS_EQ(DOPPLE_DEFAULT_CONFIG_BASENAME, dest.ptr + home_len + 1);
    }

    cstring_destroy(&dest);
}

static void TEST_dopple_config_add_translation_NULL_cfg(void)
{
    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation(NULL, "owner", "remote"));
}

static void TEST_dopple_config_add_translation_NULL_from(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation(&cfg, NULL, "remote"));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_EMPTY_from(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation(&cfg, "", "remote"));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_NULL_to(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation(&cfg, "owner", NULL));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_EMPTY_to(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation(&cfg, "owner", ""));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_APPENDS(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_add_translation(&cfg, "synesissoftware", "ss"));
    TEST_INT_EQ(1, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "ss");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_REPLACES(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_add_translation(&cfg, "synesissoftware", "ss"));
    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_add_translation(&cfg, "synesissoftware", "sis"));
    TEST_INT_EQ(1, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "sis");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_OVERRIDES_LOADED_MAPPING(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(
        DOPPLE_RC_SUCCESS
    ,   dopple_config_load_from_string(
            &cfg
        ,   "[owner-translations]\n"
            "synesissoftware = \"ss\"\n"
        )
    );
    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_add_translation(&cfg, "synesissoftware", "sis"));
    TEST_INT_EQ(1, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "sis");

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_spec_NULL_cfg(void)
{
    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation_spec(NULL, "owner=remote"));
}

static void TEST_dopple_config_add_translation_spec_NULL_spec(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation_spec(&cfg, NULL));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_spec_MISSING_EQUALS(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation_spec(&cfg, "owner"));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_spec_EMPTY_OWNER(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation_spec(&cfg, "=remote"));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_spec_EMPTY_REMOTE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_INVALID_ARGUMENT, dopple_config_add_translation_spec(&cfg, "owner="));

    dopple_config_destroy(&cfg);
}

static void TEST_dopple_config_add_translation_spec_OWNER_EQ_REMOTE(void)
{
    dopple_config_t cfg = dopple_config_t_DEFAULT;

    TEST_INT_EQ(DOPPLE_RC_SUCCESS, dopple_config_add_translation_spec(&cfg, "synesissoftware=ss"));
    TEST_INT_EQ(1, (int)cfg.n_translations);

    assert_translate_eq(&cfg, "synesissoftware", "ss");

    dopple_config_destroy(&cfg);
}


/* ///////////////////////////// end of file //////////////////////////// */

