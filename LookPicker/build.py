"""Build the Plus203 LookPickerNext adaptation from the exact public Patch6 base."""
import argparse
import hashlib
import shutil
import sys
import tempfile
import zipfile
from pathlib import Path

import look_style
import smod
import version

HERE = Path(__file__).resolve().parent
KEY = "mods/LookPicker.mod"
BASE = "5d17408ef273dacd4a5352ac8a7e17b1b8974351484b44c2fd21b25308b400bd"
RELEASE = "9df37d58fb238eb067dc23024249a7bc442a1ba1b1c8ba758262b3bba668d4c4"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", type=Path, help="Patch6 full ZIP or original LookPicker.mod")
    parser.add_argument("--verify", action="store_true", help="require identical standalone release binary")
    args = parser.parse_args()
    if not __debug__:
        sys.exit("Use Python without -O to retain layout checks")
    if zipfile.is_zipfile(args.base):
        with zipfile.ZipFile(args.base) as src:
            data = src.read("SD卡根目录/" + KEY)
    else:
        data = args.base.read_bytes()
    if hashlib.sha256(data).hexdigest() != BASE:
        sys.exit("Base mismatch. Expected Plus203 V1.1 26122306-Patch6 LookPicker.mod")
    out = HERE / "out"
    out.mkdir(exist_ok=True)
    target = out / "LookPickerNext.mod"
    if args.base.resolve() == target.resolve():
        sys.exit("Keep the original module outside out/")
    with tempfile.TemporaryDirectory(dir=out) as tmp:
        work = Path(tmp)
        for name in ["picker.c", "picker.s", "picker.ld", "build_picker.sh"]:
            shutil.copyfile(HERE / name, work / name)
        for src in HERE.glob("*.inc"):
            shutil.copyfile(src, work / src.name)
        with (work / "picker.c").open("a") as source:
            marker = version.PREFIX.decode("ascii") + version.VERSION
            source.write(f'\n__attribute__((used,section(".lpversion"))) const char lp_version[] = "{marker}";\n')
        built = look_style.restyle(data, smod, work)
        assert version.identify(built) == version.VERSION
        digest = hashlib.sha256(built).hexdigest()
        if args.verify and digest != RELEASE:
            sys.exit("Output differs from release: " + digest)
        (work / target.name).write_bytes(built)
        (work / target.name).replace(target)
        for name in ("picker.sym", "picker.raw"):
            (work / name).replace(out / name)
    print(digest, target)


if __name__ == "__main__":
    main()
