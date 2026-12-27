#pragma once
/*
 * ASS (Advanced Streaming Software) - SDK main header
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

#include <stdint.h>
#include "ass_export.h"
#include "ass_i18n.h"
#include "ass_version.h"

#ifndef ASS_SDK_NO_SDL
#include <SDL3/SDL.h>
#include "ass_log.h"
#endif

#define ASS_MOD_SUCCESS 0u
#define ASS_MOD_FAILURE 1u

#ifdef __cplusplus
extern "C" {
#endif

/* temporary fake minimal FLECS type forward declaration, third-party sources aren't landed yet */
#ifndef FLECS_H
typedef struct ecs_world_t ecs_world_t;
typedef uint64_t ecs_entity_t;
#endif

typedef uint32_t (*ass_mod_get_version_fn)(void);
typedef uint32_t (*ass_mod_get_abi_version_fn)(void);
typedef uint32_t (*ass_mod_init_fn)(ecs_world_t* world, ecs_entity_t mod_entity, const char* mod_dir);
typedef void (*ass_mod_shutdown_fn)(ecs_world_t* world);

#ifdef __cplusplus
}
#endif
