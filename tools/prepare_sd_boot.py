"""Prepare the pinned FW 2.03 SD-Boot payload on the computer."""
import argparse
import hashlib
from pathlib import Path
from zipfile import BadZipFile, ZipFile

UPSTREAM = {
    "a7c_bootd.elf": "02f7135926376c3ad447ea3df67b32b4421bfdd711cbc022d63c9a50880dcc43",
    "a7c_preload.so": "86564e7ab648e5b829ceb463e9b3c445d6a0e94afabfa163a2201a72de08bf28",
    "core.bin": "049109962d9924f5d03a47ec1dabaa1f97c4fcdf6ff5f4f710e6bba9114fd312",
    "mlv2.req": "942be6ca8339e51fa26f87a360e3c1470b7495e42c358d4e4f144041ee117d5b",
    "mlv2_guard": "af4ff128466dd617882b4e304960408702d54f59f8de6467beeedcebcefb36d5",
    "zvc_fl4.ko": "fc3f551bcc72edf1d6a38dc0be80074ad302815d3f3cee5e6efe573872ba84f0",
}
G24 = "e5b502c1ec1015213eb9b4c650fd13446ce5561fb00912293893478f6a2416bc"

def verified(data, digest, name):
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"SHA-256 mismatch: {name}")
    return data

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--upstream", type=Path, required=True, help="Extracted pinned a7c-look folder")
    parser.add_argument("--sd-zip", type=Path, required=True, help="Plus203 Patch64 or Patch68 SD-20SFX ZIP")
    parser.add_argument("--output", type=Path, required=True, help="New folder on this computer")
    args = parser.parse_args()

    try:
        source = args.upstream / "build/refs/pkg_v050/payloads/boot_shell"
        payload = {name: verified((source / name).read_bytes(), digest, name)
                   for name, digest in UPSTREAM.items()}
        with ZipFile(args.sd_zip) as package:
            marker = "SD卡根目录/MANIFEST.sha256"
            prefix = "SD卡根目录/" if marker in package.namelist() else ""
            for name in ("core.bin", "mlv2.req", "mlv2_guard"):
                verified(package.read(prefix + "a7c_boot/" + name), UPSTREAM[name], name)
            payload["zvc_fl4.ko"] = verified(
                package.read(prefix + "a7c_boot/zvc_fl4.ko"), G24, "Plus203 G24")
        args.output.mkdir()
        for name, data in payload.items():
            path = args.output / name
            with path.open("xb") as output:
                output.write(data)
            verified(path.read_bytes(), hashlib.sha256(data).hexdigest(), name)
    except (OSError, KeyError, ValueError, BadZipFile) as error:
        parser.exit(1, f"{error}\n")
    print(f"Verified six files including G24: {args.output.resolve()}")

if __name__ == "__main__":
    main()
