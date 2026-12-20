/*
 * ASS (Advanced Streaming Software) - Link-only stub for libass-engine (mod SDK)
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

#define ASS_ENGINE_BUILD 1
#include "ass/ass_export.h"

/* Matches SDL_LogPriority (C enum -> int) without requiring SDL3 headers in ass-sdk */
ASS_ENGINE_API int g_ass_log_priority = 3;
