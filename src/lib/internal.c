/* /////////////////////////////////////////////////////////////////////////
 * File:    src/lib/internal.c
 *
 * Purpose: Private helpers shared by dopple library sources.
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


/** @file src/lib/internal.c
 *
 * @brief [C] Private helpers shared by dopple library sources.
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include "internal.h"


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

/** Map **cstring** success / OOM / other onto the corresponding dopple
 * code.
 */
dopple_rc_t
dopple_map_cstring_rc_(
    CSTRING_RC rc
)
{
    switch (rc)
    {
    case CSTRING_RC_SUCCESS:

        return DOPPLE_RC_SUCCESS;
    case CSTRING_RC_OUTOFMEMORY:

        return DOPPLE_RC_OUT_OF_MEMORY;
    default:

        return DOPPLE_RC_INVALID_ARGUMENT;
    }
}


/* ///////////////////////////// end of file //////////////////////////// */
