#!/usr/bin/env python3

import csv
import hashlib
from pathlib import Path
import subprocess
import sys
import tarfile
import tempfile
import unittest


COLLECTOR = Path(__file__).resolve().parents[1] / "tools/collect-image-licenses.py"


class ImageLicenseInventoryTest(unittest.TestCase):
    def test_exports_notices_and_rejects_links_outside_the_image(self):
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            root = base / "image"
            report = base / "report"
            licenses = root / "usr/share/common-licenses"
            notices = root / "usr/share/doc"
            report.mkdir()
            licenses.mkdir(parents=True)
            for package in ("demo", "duplicate", "legacy", "outside"):
                (notices / package).mkdir(parents=True)

            structured = (
                b"Format: http://www.debian.org/doc/packaging-manuals/copyright-format/1.0/\r\n"
                b"\r\nFiles: *\r\nLicense: GPL-2+ or MIT\r\n License: continued text\r\n"
                b"\r\nLicense: MIT\r\n Text follows.\r\n"
            )
            legacy = b"Plain notice, not DEP-5.\nLicense: included as ordinary text.\n"
            (notices / "demo/copyright").write_bytes(structured)
            (notices / "duplicate/copyright").symlink_to("../demo/copyright")
            (notices / "legacy/copyright").write_bytes(legacy)
            (licenses / "GPL-2").write_bytes(b"Shared license text\n")
            external = base / "external-file"
            external.write_bytes(b"This file is outside the image.\n")
            (notices / "outside/copyright").symlink_to(external)
            (licenses / "outside").symlink_to(external)

            with (report / "packages.tsv").open("w", encoding="utf-8", newline="") as packages:
                writer = csv.writer(packages, delimiter="\t", lineterminator="\n")
                writer.writerow(["package", "architecture", "version", "copyright_path"])
                for name in ("demo", "duplicate", "legacy", "outside", "missing"):
                    writer.writerow([name, "amd64", "1", f"/usr/share/doc/{name}/copyright"])
            subprocess.run([sys.executable, str(COLLECTOR), str(root), str(report)], check=True)

            with (report / "licenses.tsv").open(encoding="utf-8", newline="") as index:
                indexed = {row["package"]: row for row in csv.DictReader(index, delimiter="\t")}
            self.assertEqual(indexed["demo"]["format"], "DEP-5")
            self.assertEqual(indexed["demo"]["declared_licenses"], "GPL-2+ or MIT | MIT")
            self.assertEqual(indexed["legacy"]["format"], "free-form")
            self.assertEqual(indexed["legacy"]["declared_licenses"], "")
            for name in ("outside", "missing"):
                self.assertEqual(indexed[name]["format"], "unavailable")
                self.assertEqual(indexed[name]["notice_sha256"], "")

            digest = hashlib.sha256(structured).hexdigest()
            self.assertEqual(indexed["demo"]["notice_sha256"], digest)
            self.assertEqual(indexed["duplicate"]["notice_sha256"], digest)
            legacy_digest = hashlib.sha256(legacy).hexdigest()
            with tarfile.open(report / "license-notices.tar.gz") as archive:
                self.assertCountEqual(archive.getnames(), [
                    f"copyright/{digest}", f"copyright/{legacy_digest}", "common-licenses/GPL-2",
                ])
                self.assertEqual(archive.extractfile(f"copyright/{digest}").read(), structured)
                self.assertEqual(archive.extractfile(f"copyright/{legacy_digest}").read(), legacy)


if __name__ == "__main__":
    unittest.main()
