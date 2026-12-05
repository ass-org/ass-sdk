#pragma once
/*
 * ASS (Advanced Streaming Software) - Logging Macros for Host & Mods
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

#include <SDL3/SDL.h>
#include "ass_export.h"

#ifdef ASS_LOG_STANDALONE
  #define ASS_LOG_API
#else
  #define ASS_LOG_API ASS_ENGINE_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

ASS_LOG_API extern SDL_LogPriority g_ass_log_priority;

static inline void ass_log_set_priority(SDL_LogPriority priority)
{
    g_ass_log_priority = priority;
    SDL_SetLogPriority(SDL_LOG_CATEGORY_APPLICATION, priority);
}

#ifdef __cplusplus
}
#endif

#define app_trace(fmt, ...) \
    do { if (g_ass_log_priority <= SDL_LOG_PRIORITY_TRACE) \
        SDL_LogTrace(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__); } while (0)
#define app_verbose(fmt, ...) \
    do { if (g_ass_log_priority <= SDL_LOG_PRIORITY_VERBOSE) \
        SDL_LogVerbose(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__); } while (0)
#define app_debug(fmt, ...) \
    do { if (g_ass_log_priority <= SDL_LOG_PRIORITY_DEBUG) \
        SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__); } while (0)
#define app_info(fmt, ...) \
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__)
#define app_warn(fmt, ...) \
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__)
#define app_error(fmt, ...) \
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__)
#define app_critical(fmt, ...) \
    SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "%s " fmt, __func__, ##__VA_ARGS__)
