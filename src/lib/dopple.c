/* /////////////////////////////////////////////////////////////////////////
 * File:    src/lib/dopple.c
 *
 * Purpose: Implementation of the dopple core API.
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


/** @file src/lib/dopple.c
 *
 * @brief [C] Implementation of the dopple core API.
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <dopple/dopple.h>


/* /////////////////////////////////////////////////////////////////////////
 * API
 */

/** Composite version (see @c DOPPLE_VER in the public header). */
unsigned
dopple_version(void)
{
    return (unsigned)DOPPLE_VER;
}

/** Enumerator name for @a rc; unknown values yield `"(unrecognised)"`. */
const char*
dopple_rc_toString(
    dopple_rc_t rc
)
{
    switch (rc)
    {
    case DOPPLE_RC_SUCCESS:

        return "DOPPLE_RC_SUCCESS";
    case DOPPLE_RC_INVALID_ARGUMENT:

        return "DOPPLE_RC_INVALID_ARGUMENT";
    case DOPPLE_RC_OUT_OF_MEMORY:

        return "DOPPLE_RC_OUT_OF_MEMORY";
    case DOPPLE_RC_CONFIG_ERROR:

        return "DOPPLE_RC_CONFIG_ERROR";
    default:

        return "(unrecognised)";
    }
}


/* ///////////////////////////// end of file //////////////////////////// */

