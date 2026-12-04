# ASS SDK - manage.py per-project hooks
import shutil
from pathlib import Path

from manage_lib.build_helpers import (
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
    }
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
    lib_src = find_built_artifact(context, proj_dir, "ass-sdk", kind="static_lib")
    if lib_src.is_file():
        copy_file_to(lib_src, inst_dir / "lib")
