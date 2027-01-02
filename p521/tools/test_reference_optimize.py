#!/usr/bin/env python3
"""Check that reference.py does not report success when asserts are stripped."""

import os
import subprocess
import sys
import unittest

REFERENCE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "reference.py")


class OptimizeModeTest(unittest.TestCase):
    def test_check_all_fails_under_optimize(self):
        proc = subprocess.run(
            [sys.executable, "-O", REFERENCE],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            universal_newlines=True,
        )
        self.assertNotEqual(proc.returncode, 0)
        self.assertNotIn("MATCH", proc.stdout)
        self.assertIn("-O", proc.stderr)


if __name__ == "__main__":
    unittest.main()
