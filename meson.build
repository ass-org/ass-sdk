# ASS SDK - Meson Linux build
# This file is part of ASS.
#
# ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
# General Public License as published by the Free Software Foundation, either version 3 of the
# License, or (at your option) any later version.
#
# ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
# the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
# General Public License for more details.
#
# You should have received a copy of the Affero GNU General Public License along with ASS.
# If not, see <https://www.gnu.org/licenses/>
#
# Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.

project(
  'ass-sdk',
  ['c'],
  version: files('VERSION'),
  default_options: ['c_std=gnu11', 'warning_level=2'],
)

if host_machine.system() != 'linux'
  error('Meson build is supported exclusively on Linux.')
endif

sdk_inc = include_directories('include', 'meta')
sdk_lib_dir = get_option('libdir') / 'ass' / 'sdk'

install_headers(
  'include/ass_sdk.h',
  'include/ass_metadata.h',
  'include/ass_export.h',
  'include/ass_log.h',
  'include/ass_i18n.h',
  subdir: 'ass',
)

static_library(
  'ass-sdk',
  ['src/sdk_version.c'],
  include_directories: sdk_inc,
  install: true,
  install_dir: sdk_lib_dir,
)

shared_library(
  'ass-engine',
  ['src/ass_engine_stub.c'],
  include_directories: sdk_inc,
  gnu_symbol_visibility: 'hidden',
  install: true,
  install_dir: sdk_lib_dir,
)

shared_library(
  'ass-ui',
  ['src/ass_ui_stub.c'],
  include_directories: sdk_inc,
  gnu_symbol_visibility: 'hidden',
  install: true,
  install_dir: sdk_lib_dir,
)
