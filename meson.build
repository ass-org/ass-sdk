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

# NOTE: Meson is used for Linux builds; meta/targets.toml is the single source of truth across all OSes.
project(
  'ass-sdk',
  ['c'],
  version: files('VERSION'),
  default_options: ['c_std=gnu11', 'warning_level=2'],
)

if host_machine.system() != 'linux'
  error('Meson build is supported exclusively on Linux.')
endif

fs = import('fs')
_manage_py = '../ass/manage.py'
ass_engine_sources = files(run_command('python3', _manage_py, 'targets', 'meta/targets.toml', 'ass-engine', 'linux', check: true).stdout().strip().split('\n'))
ass_ui_sources = files(run_command('python3', _manage_py, 'targets', 'meta/targets.toml', 'ass-ui', 'linux', check: true).stdout().strip().split('\n'))

sdk_inc = include_directories('include', 'meta')
sdk_lib_dir = get_option('libdir') / 'ass' / 'sdk'

install_headers(
  'include/ass/ass_sdk.h',
  'include/ass/ass_metadata.h',
  'include/ass/ass_export.h',
  'include/ass/ass_log.h',
  'include/ass/ass_i18n.h',
  'include/ass/ass_version.h',
  subdir: 'ass',
)

shared_library(
  'ass-engine',
  ass_engine_sources,
  include_directories: sdk_inc,
  gnu_symbol_visibility: 'hidden',
  install: true,
  install_dir: sdk_lib_dir,
)

shared_library(
  'ass-ui',
  ass_ui_sources,
  include_directories: sdk_inc,
  gnu_symbol_visibility: 'hidden',
  install: true,
  install_dir: sdk_lib_dir,
)
