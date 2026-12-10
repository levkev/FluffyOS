#!/usr/bin/env python3
"""Archive Debian copyright notices from a mounted image."""

import csv
import gzip
import hashlib
import io
from pathlib import Path
import re
import sys
import tarfile


DEP5_FORMAT = re.compile(
    r"^Format:[ \t]*https?://www\.debian\.org/doc/packaging-manuals/copyright-format/1\.0/?[ \t]*$",
    re.IGNORECASE | re.MULTILINE,
)
LICENSE_FIELD = re.compile(r"^License:[ \t]*(\S[^\r\n]*)", re.IGNORECASE | re.MULTILINE)


def image_file(root, path):
    try:
        resolved = (root / path.lstrip("/")).resolve(strict=True)
    except (FileNotFoundError, RuntimeError):
        return None
    if resolved.is_relative_to(root) and resolved.is_file():
        return resolved.read_bytes()
    return None


def add_file(archive, name, data):
    member = tarfile.TarInfo(name)
    member.size = len(data)
    archive.addfile(member, io.BytesIO(data))


def collect(root, report):
    seen = set()
    with (
        (report / "packages.tsv").open(encoding="utf-8", newline="") as packages,
        (report / "licenses.tsv").open("w", encoding="utf-8", newline="") as index,
        (report / "license-notices.tar.gz").open("wb") as bundle,
        gzip.GzipFile(filename="", mode="wb", fileobj=bundle, mtime=0) as compressed,
        tarfile.open(mode="w", fileobj=compressed) as archive,
    ):
        writer = csv.writer(index, delimiter="\t", lineterminator="\n")
        writer.writerow([
            "package", "architecture", "version", "copyright_path", "notice_sha256", "format", "declared_licenses",
        ])
        for package in csv.DictReader(packages, delimiter="\t"):
            path = package["copyright_path"]
            data = image_file(root, path) if path else None
            digest, notice_format, names = "", "unavailable", ""
            if data:
                digest = hashlib.sha256(data).hexdigest()
                if digest not in seen:
                    add_file(archive, f"copyright/{digest}", data)
                    seen.add(digest)
                text = data.decode("utf-8", errors="replace").replace("\r\n", "\n")
                header = text.split("\n\n", 1)[0]
                notice_format = "free-form"
                if DEP5_FORMAT.search(header):
                    notice_format = "DEP-5"
                    expressions = {" ".join(name.split()) for name in LICENSE_FIELD.findall(text)}
                    names = " | ".join(sorted(expressions))
            writer.writerow([
                package["package"], package["architecture"], package["version"], path, digest, notice_format, names,
            ])

        for license_file in sorted(root.glob("usr/share/common-licenses/*")):
            data = image_file(root, license_file.relative_to(root).as_posix())
            if data:
                add_file(archive, f"common-licenses/{license_file.name}", data)


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(f"Usage: {sys.argv[0]} IMAGE_ROOT REPORT_DIR")
    collect(Path(sys.argv[1]).resolve(strict=True), Path(sys.argv[2]))
