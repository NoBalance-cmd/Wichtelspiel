import json
import os
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))

import app


class MemoryTests(unittest.TestCase):
    def test_save_and_load_memory_limits_history(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "memory.json"
            messages = [{"role": "user", "content": str(index)} for index in range(app.MAX_HISTORY + 5)]
            app.save_memory(messages, path)
            loaded = app.load_memory(path)
            self.assertEqual(len(loaded), app.MAX_HISTORY)
            self.assertEqual(loaded[-1]["content"], str(app.MAX_HISTORY + 4))

    def test_load_memory_handles_invalid_json(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "memory.json"
            path.write_text("nicht json", encoding="utf-8")
            self.assertEqual(app.load_memory(path), [])

    def test_load_memory_ignores_invalid_entries(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "memory.json"
            path.write_text(json.dumps([{"role": "user"}, "text", {"role": "assistant", "content": "Hallo"}]), encoding="utf-8")
            self.assertEqual(app.load_memory(path), [{"role": "assistant", "content": "Hallo"}])


class ConfigTests(unittest.TestCase):
    def test_chat_requires_api_key(self):
        with patch.dict(os.environ, {}, clear=True):
            with self.assertRaises(RuntimeError):
                app.chat_with_mistral([{"role": "user", "content": "Hallo"}])


if __name__ == "__main__":
    unittest.main()
