"""Atomic file writing helper for the p521 generator scripts."""

import os
import tempfile


def write_atomic(path, text):
    """Write text to path via a sibling temp file, fsync, then os.replace.

    The destination is either left untouched or fully replaced; a failure
    part-way through never leaves a truncated file behind.
    """
    path = os.path.abspath(path)
    directory = os.path.dirname(path)
    try:
        mode = os.stat(path).st_mode & 0o777
    except OSError:
        mode = 0o644
    fd, tmp = tempfile.mkstemp(dir=directory, prefix="." + os.path.basename(path) + ".", suffix=".tmp")
    try:
        with os.fdopen(fd, "w") as f:
            f.write(text)
            f.flush()
            os.fsync(f.fileno())
        os.chmod(tmp, mode)
        os.replace(tmp, path)
    except BaseException:
        try:
            os.unlink(tmp)
        except OSError:
            pass
        raise
