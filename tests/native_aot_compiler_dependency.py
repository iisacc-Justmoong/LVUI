"""Changing the installed compiler library must rebuild a generated view."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import time

from workspace_support import checked_workspace, provider


def run(*args):
    result = subprocess.run(args, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if result.returncode:
        raise RuntimeError(result.stdout)
    return result.stdout


def main():
    parser = argparse.ArgumentParser()
    for name in ("workspace", "cmake", "compiler", "library"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    workspace = checked_workspace(args.workspace)
    module = Path(__file__).resolve().parents[1] / "cmake/LVUIAot.cmake"
    with provider.TemporaryDirectory(prefix="native-aot-dependency-", dir=workspace) as temporary:
        root = Path(temporary)
        library = root / args.library.name
        shutil.copy2(args.library, library)
        (root / "View.lvui").write_text('Window { Label(text: "rebuild") }\n', encoding="utf-8")
        (root / "CMakeLists.txt").write_text(
            "cmake_minimum_required(VERSION 3.31)\nproject(AotDependency LANGUAGES NONE)\n"
            "add_executable(LVUI::lvui-compile IMPORTED)\n"
            f"set_target_properties(LVUI::lvui-compile PROPERTIES IMPORTED_LOCATION [==[{args.compiler.as_posix()}]==])\n"
            "add_library(LVUI::LVUI UNKNOWN IMPORTED)\n"
            f"set_target_properties(LVUI::LVUI PROPERTIES IMPORTED_LOCATION [==[{library.as_posix()}]==])\n"
            f"include([==[{module.as_posix()}]==])\n"
            "lvui_generate(NAME Rebuilt SOURCE View.lvui OUTPUT_VARIABLE view)\n"
            "add_custom_target(generated ALL DEPENDS \"${view}\")\n", encoding="utf-8")
        build = root / "build"
        run(str(args.cmake), "-S", str(root), "-B", str(build), "-G", "Ninja")
        run(str(args.cmake), "--build", str(build))
        if "AOT compiling" in run(str(args.cmake), "--build", str(build)):
            raise RuntimeError("An unchanged compiler unexpectedly rebuilt the view")
        time.sleep(1.1)
        os.utime(library, None)
        if "AOT compiling" not in run(str(args.cmake), "--build", str(build)):
            raise RuntimeError("A changed compiler library did not rebuild the generated view")


if __name__ == "__main__":
    main()
