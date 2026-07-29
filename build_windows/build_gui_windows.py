#!/usr/bin/env python3
import argparse
import os
import subprocess
import sys
from pathlib import Path


def run(cmd, **kwargs):
    print(f"Running: {cmd}", file=sys.stderr)
    result = subprocess.run(cmd, check=True, **kwargs)
    return result


def main():
    parser = argparse.ArgumentParser(description="Build cppcheck GUI for Windows")
    parser.add_argument("-qt-dir", required=True,
                        help="Qt bin directory (contains qmake.exe)")
    parser.add_argument("-make-tool", required=True,
                        help="Path to mingw32-make.exe")
    parser.add_argument("-pro-file", default=r"..\gui\gui.pro",
                        help="Path to gui.pro")
    args = parser.parse_args()

    qt_dir = Path(args.qt_dir)
    make_dir = Path(args.make_tool).parent
    pro_file = Path(args.pro_file)

    os.environ["PATH"] = f"{qt_dir};{make_dir};{os.environ.get('PATH', '')}"

    qmake = qt_dir / "qmake.exe"
    run([str(qmake), str(pro_file)])
    run([args.make_tool])


if __name__ == "__main__":
    main()
