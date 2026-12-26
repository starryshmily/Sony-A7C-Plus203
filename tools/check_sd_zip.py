"""Check Patch64/68 SD archives before distributing them."""
import hashlib
import sys
from zipfile import ZipFile

def check(path):
    with ZipFile(path) as z:
        names = z.namelist()
        if z.testzip() or len(set(names)) != len(names):
            raise ValueError("Invalid archive or duplicate path")
        base = "SD卡根目录/" if "SD卡根目录/MANIFEST.sha256" in names else ""
        records = z.read(base + "MANIFEST.sha256").decode().splitlines()
        if len(records) != 52 or len({row[66:] for row in records}) != 52:
            raise ValueError("Invalid SD manifest")
        for row in records:
            digest, name = row.split("  ", 1)
            if hashlib.sha256(z.read(base + name)).hexdigest() != digest:
                raise ValueError(name)
        for slot in range(4):
            name = base + f"a7c_boot/B58{slot}.LOG"
            data = z.read(name)
            h = 2166136261
            for b in data[:503]:
                h = ((h ^ b) * 16777619) & 0xffffffff
            if (len(data) != 512 or data[:16] != b"A7C58SD 00000000"
                    or data[503:] != f"{h:08X}\n".encode()):
                raise ValueError(name)
    print("PASS", path)

if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit("Usage: python3 check_sd_zip.py SD.zip [...]")
    for arg in sys.argv[1:]:
        check(arg)
