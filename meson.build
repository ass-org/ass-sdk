# ASS SDK - Meson Linux build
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
