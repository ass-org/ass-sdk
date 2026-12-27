#pragma once

/*
 * ASS (Advanced Streaming Software) - Full Version & Preprocessor Macros
 * This file is part of ASS.
 *
 * ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
 * General Public License as published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
 * the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
 * General Public License for more details.
 *
 * You should have received a copy of the Affero GNU General Public License along with ASS.
 * If not, see <https://www.gnu.org/licenses/>
 *
 * Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.
 */

/*
 * Encoding convention:
 *   version_num = (major * 1000000) + (minor * 1000) + patch
 *   Valid range: 0 to 999999999 (major, minor, patch each in [0..999])
 */

#ifndef ASS_STRINGIFY
#define ASS_STRINGIFY_IMPL(x) #x
#define ASS_STRINGIFY(x) ASS_STRINGIFY_IMPL(x)
#endif

/*
 * Encodes a (major, minor, patch) triplet into a single integer in [0..999999999].
 * Defined once for use by both the host application and mods.
 * Pure arithmetic without typecasts allows usage in both #if preprocessor directives
 * and C/C++ runtime expressions.
 */
#define ASS_VERSION_NUM(major, minor, patch) (((major) * 1000000) + ((minor) * 1000) + (patch))

/* Stringifies a version triplet as "major.minor.patch" (e.g. "0.2.0") */
#define ASS_VERSION_TRIPLET_STR(major, minor, patch) ASS_STRINGIFY(major) "." ASS_STRINGIFY(minor) "." ASS_STRINGIFY(patch)

/* Decodes individual components from an encoded version number */
#define ASS_VERSION_MAJOR_OF(ver) (((ver) / 1000000) % 1000)
#define ASS_VERSION_MINOR_OF(ver) (((ver) / 1000) % 1000)
#define ASS_VERSION_PATCH_OF(ver) ((ver) % 1000)

/*
 * Compares an encoded version against a minimum required (major, minor, patch).
 * Evaluates to true if 'ver' >= required minimum.
 * Usable in both #if preprocessor checks and runtime expressions.
 */
#define ASS_VERSION_CHECK(ver, req_major, req_minor, req_patch) ((ver) >= ASS_VERSION_NUM(req_major, req_minor, req_patch))

/* Encoded engine version */
#define ASS_VERSION ASS_VERSION_NUM(ASS_VERSION_MAJOR, ASS_VERSION_MINOR, ASS_VERSION_PATCH)

/* Convenience macro to check if the current application/engine version is at least (major, minor, patch) */
#define ASS_VERSION_ATLEAST(req_major, req_minor, req_patch) ASS_VERSION_CHECK(ASS_VERSION, req_major, req_minor, req_patch)

/*
 * Explicit monotonic integer SDK ABI epoch, decoupled from SemVer patch bumps.
 * Increment only on breaking C ABI changes to ass-sdk public structs or signatures.
 */
#define ASS_SDK_ABI_VERSION 2u

/*
 * Deterministic canonical AGPLv3 Complete Corresponding Source archive URL (REQ-SEC-011, REQ-SEC-015).
 * Expands ASS_VERSION_STRING at the point of use (each binary project includes its own meta/version.h).
 */
#define ASS_AGPL_SOURCE_URL_FOR(ver_str) "https://ass-project.org/pub/dist/v" ver_str "/ass-v" ver_str "-sources.tar.xz"
#define ASS_AGPL_SOURCE_URL ASS_AGPL_SOURCE_URL_FOR(ASS_VERSION_STRING)
