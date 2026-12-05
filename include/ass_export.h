#pragma once
/*
 * ASS (Advanced Streaming Software) - Shared Library Export Macros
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

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef ASS_ENGINE_BUILD
    #define ASS_ENGINE_API __declspec(dllexport)
  #else
    #define ASS_ENGINE_API __declspec(dllimport)
  #endif
  #ifdef ASS_UI_BUILD
    #define ASS_UI_API __declspec(dllexport)
  #else
    #define ASS_UI_API __declspec(dllimport)
  #endif
  #define ASS_MOD_API __declspec(dllexport)
#else
  #define ASS_ENGINE_API __attribute__((visibility("default")))
  #define ASS_UI_API     __attribute__((visibility("default")))
  #define ASS_MOD_API    __attribute__((visibility("default")))
#endif
