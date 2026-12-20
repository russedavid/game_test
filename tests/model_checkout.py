"""Exercise checkout ordering without touching the live models."""
import os
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from model_exports import pending, prepare, record


class ExportOrder(unittest.TestCase):
    def setUp(self):
        scratch = TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name)
        folder = self.root / "hut"
        folder.mkdir()
        self.source = folder / "hut.blend"
        self.model = folder / "hut.glb"
        self.receipt = folder / "hut.sha256"
        self.source.write_bytes(b"source")
        self.model.write_bytes(b"export")
        record(self.source, self.model, self.receipt)

    def reversed_times(self):
        os.utime(self.model, (1000000000, 1000000000))
        os.utime(self.source, (1000000100, 1000000100))

    def test_verified_checkout(self):
        self.reversed_times()
        self.assertFalse(pending(self.source, self.model))
        prepare(self.root)
        self.assertEqual(self.model.stat().st_mtime_ns, self.source.stat().st_mtime_ns)
        self.assertEqual(self.model.read_bytes(), b"export")
        self.assertEqual(self.source.read_bytes(), b"source")

    def check_unpublished(self):
        self.reversed_times()
        prepare(self.root)
        self.assertTrue(pending(self.source, self.model))
        self.assertLess(self.model.stat().st_mtime_ns, self.source.stat().st_mtime_ns)

    def test_new_blender_edit(self):
        self.source.write_bytes(b"edited")
        self.check_unpublished()

    def test_changed_glb(self):
        self.model.write_bytes(b"broken")
        self.check_unpublished()

    def test_failure_stays_visible(self):
        flag = self.model.with_suffix(".glb.failed")
        flag.write_text("failed")
        self.check_unpublished()
        self.assertEqual(flag.read_text(), "failed")

    def test_no_receipt(self):
        self.receipt.unlink()
        self.check_unpublished()

    def test_unhydrated_model(self):
        self.model.write_bytes(b"version https://git-lfs.github.com/spec/v1\n")
        self.assertTrue(pending(self.source, self.model))
        with self.assertRaisesRegex(SystemExit, "git lfs pull"):
            prepare(self.root)


if __name__ == "__main__":
    unittest.main()
