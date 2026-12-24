"""Read the Plus203 LookPicker module version without loading camera code."""
import hashlib
from pathlib import Path
import re
import sys
import smod

VERSION = "V1.0.0-release"
PREFIX = b"Plus203 LookPicker "
PATCH15 = "4eaf3421ed38f8995bdafb0f1e4265cf7c3ac13871f73eae9710117a5f87bbe6"


def identify(data):
    smod.validate_payload("mods/LookPicker.mod", data)
    if hashlib.sha256(data).hexdigest() == PATCH15:
        return "Patch15 (unversioned, same features as V1.0.0-release)"
    matches = re.findall(PREFIX + rb"(V[0-9]+\.[0-9]+\.[0-9]+-(?:debug|release))\x00", data)
    if len(matches) != 1:
        raise ValueError("Unknown or ambiguous module version")
    return matches[0].decode("ascii")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("Usage: python3 version.py /path/to/LookPicker.mod")
    try:
        print("LookPicker", identify(Path(sys.argv[1]).read_bytes()))
    except (ValueError, OSError) as exc:
        sys.exit(str(exc))
