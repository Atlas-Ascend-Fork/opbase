# Copyright (c) 2026 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.

"""Interrupted transfers should fail one archive without aborting the batch."""

from http.client import IncompleteRead
from pathlib import Path
import runpy
import tempfile
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[2] / "scripts/tools/third_lib_download.py"


class ThirdLibDownloadTest(unittest.TestCase):
    def test_incomplete_read_preserves_existing_archive_and_continues(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            script = root / SCRIPT.name
            script.write_bytes(SCRIPT.read_bytes())
            download = runpy.run_path(str(script))["down_files_native"]
            cached = root / "cached.tar"
            cached.write_bytes(b"previous")

            def retrieve(url, path):
                if url.endswith("/complete"):
                    Path(path).write_bytes(b"complete")
                    return
                Path(path).write_bytes(b"partial")
                raise IncompleteRead(b"partial")

            interrupted = "https://example.invalid/interrupted"
            requests = [(interrupted, cached.name), ("https://example.invalid/complete", "new.tar")]
            with patch("urllib.request.urlretrieve", side_effect=retrieve):
                failed = download(requests)

            self.assertEqual(failed, [interrupted])
            self.assertEqual(cached.read_bytes(), b"previous")
            self.assertEqual((root / "new.tar").read_bytes(), b"complete")
            self.assertEqual(set(root.iterdir()), {script, cached, root / "new.tar"})


if __name__ == "__main__":
    unittest.main()
