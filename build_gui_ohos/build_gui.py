#!/usr/bin/env python3
import argparse
import glob
import os
import subprocess
import sys
import ctypes
from pathlib import Path


def get_short_path(path):
    buf = ctypes.create_unicode_buffer(260)
    ctypes.windll.kernel32.GetShortPathNameW(str(path), buf, 260)
    return buf.value


def run(cmd, **kwargs):
    print(f"Running: {cmd}", file=sys.stderr)
    result = subprocess.run(cmd, check=True, **kwargs)
    return result


def main():
    parser = argparse.ArgumentParser(description="Build cppcheck GUI for HarmonyOS (OHOS)")
    parser.add_argument("-qt-dir", required=True,
                        help="Qt OHOS bin directory (contains qmake.exe, lrelease.exe)")
    parser.add_argument("-make-tool",
                        help="Path to mingw32-make.exe")
    parser.add_argument("-pro-file", default=r"..\gui\gui.pro",
                        help="Path to gui.pro")
    parser.add_argument("-deveco-root",
                        help="DevEco Studio install directory root")
    args = parser.parse_args()

    qt_dir = Path(args.qt_dir)
    pro_file = Path(args.pro_file)
    pro_dir = pro_file.parent.resolve()

    make_tool = args.make_tool
    if not make_tool:
        make_tool = str(qt_dir.parent / "mingw" / "bin" / "mingw32-make.exe")

    if args.deveco_root:
        deveco_root = args.deveco_root
    elif "DevEco Studio" in os.environ:
        deveco_root = str(Path(os.environ["DevEco Studio"]).parent)
    else:
        print("Error: DevEco Studio not found. Provide -deveco-root or set DevEco Studio environment variable.",
              file=sys.stderr)
        sys.exit(1)

    deveco_short = get_short_path(deveco_root)
    ohos_sdk = os.path.join(deveco_short, "sdk", "default", "openharmony")
    os.environ["OHOS_SDK_PATH"] = ohos_sdk
    os.environ["NATIVE_OHOS_SDK"] = os.path.join(ohos_sdk, "native")

    lrelease = qt_dir / "lrelease.exe"
    qmake = qt_dir / "qmake.exe"

    for ts_file in sorted(glob.glob(str(pro_dir / "*.ts"))):
        run([str(lrelease), ts_file])

    run([str(qmake), str(pro_file)])
    run([make_tool])


if __name__ == "__main__":
    main()
