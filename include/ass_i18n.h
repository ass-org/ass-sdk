#pragma once
/*
 * ASS (Advanced Streaming Software) - Localization API for Host & Mods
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

#include "ass_export.h"

#ifdef __cplusplus
extern "C" {
#endif

ASS_UI_API const char* ass_i18n_gettext(const char* msgid);
ASS_UI_API const char* ass_i18n_ngettext(const char* singular, const char* plural, unsigned long count);

#ifdef __cplusplus
}
#endif

#ifndef _
#define _(msgid) ass_i18n_gettext(msgid)
#endif

#ifndef n_
#define n_(singular, plural, count) ass_i18n_ngettext((singular), (plural), (count))
#endif
