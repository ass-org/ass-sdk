# ASS SDK - manage.py per-project hooks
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

import shutil
from pathlib import Path

from manage_lib.build_helpers import (
    build_output_dir,
    configure_native_project,
    copy_file_to,
    doctor_native_project,
    find_built_artifact,
    get_project_install_dir,
    install_distro_project,
    make_native_project,
)

TARGETS = [
    {
        "name": "ass-sdk",
        "kind": "static_lib",
        "sources": ["src/sdk_version.c"],
        "include_dirs": ["include", "meta"],
    },
    {
        "name": "ass-engine",
        "kind": "shared_lib",
        "sources": ["src/ass_engine_stub.c"],
        "include_dirs": ["include", "meta"],
        "defines": ["ASS_ENGINE_BUILD=1"],
        "visibility_hidden": True,
    },
    {
        "name": "ass-ui",
        "kind": "shared_lib",
        "sources": ["src/ass_ui_stub.c"],
        "include_dirs": ["include", "meta"],
        "defines": ["ASS_UI_BUILD=1"],
        "visibility_hidden": True,
    },
]


def do_doctor(context, proj, proj_dir: Path) -> None:
    doctor_native_project(context, proj)


def do_configure(context, proj, proj_dir: Path) -> None:
    configure_native_project(context, proj, proj_dir, TARGETS)


def do_make(context, proj, proj_dir: Path) -> None:
    make_native_project(context, proj, proj_dir)


def do_install(context, proj, proj_dir: Path) -> None:
    if install_distro_project(context, proj, proj_dir):
        return
    inst_dir = get_project_install_dir(context, proj.name)
    inc_dst = inst_dir / "include"
    if inc_dst.exists():
        shutil.rmtree(inc_dst)
    shutil.copytree(proj_dir / "include", inc_dst)

    lib_dst = inst_dir / "lib"
    lib_src = find_built_artifact(context, proj_dir, "ass-sdk", kind="static_lib")
    if lib_src.is_file():
        copy_file_to(lib_src, lib_dst)

    out_dir = build_output_dir(context, proj_dir)
    for stub_name in ("ass-engine", "ass-ui"):
        if context.host.sys_platform == "win32":
            imp_lib = out_dir / f"{stub_name}.lib"
            if imp_lib.is_file():
                copy_file_to(imp_lib, lib_dst)
        else:
            stub_lib = find_built_artifact(context, proj_dir, stub_name, kind="shared_lib")
            if stub_lib.is_file():
                copy_file_to(stub_lib, lib_dst)
