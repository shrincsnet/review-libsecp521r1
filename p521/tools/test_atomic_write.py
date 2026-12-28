#!/usr/bin/env python3
"""Tests for atomic header writing in the p521 generator scripts.

    python3 p521/tools/test_atomic_write.py
"""

import os
import sys
import tempfile
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import atomic_write  # noqa: E402
import gen_moduledata  # noqa: E402


class AtomicWriteTest(unittest.TestCase):
    def test_writes_new_content(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "out.h")
            with open(p, "w") as f:
                f.write("old")
            atomic_write.write_atomic(p, "new")
            with open(p) as f:
                self.assertEqual(f.read(), "new")
            self.assertEqual(os.listdir(d), ["out.h"])

    def test_failed_replace_keeps_old_file(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "out.h")
            with open(p, "w") as f:
                f.write("old")
            with mock.patch("os.replace", side_effect=OSError("boom")):
                with self.assertRaises(OSError):
                    atomic_write.write_atomic(p, "new")
            with open(p) as f:
                self.assertEqual(f.read(), "old")
            self.assertEqual(os.listdir(d), ["out.h"])

    def test_moduledata_bad_input_keeps_old_header(self):
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, "vectors.h")
            empty_vec_dir = os.path.join(d, "missing")
            with open(out, "w") as f:
                f.write("old")
            with mock.patch.object(gen_moduledata, "OUT_PATH", out), \
                    mock.patch.object(gen_moduledata, "VEC_DIR", empty_vec_dir):
                with self.assertRaises(OSError):
                    gen_moduledata.main()
            with open(out) as f:
                self.assertEqual(f.read(), "old")


if __name__ == "__main__":
    unittest.main()
