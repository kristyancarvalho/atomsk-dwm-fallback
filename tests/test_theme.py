import json
import os
import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class ThemeTest(unittest.TestCase):
    def run_theme(self, cache, *arguments, **environment):
        variables = dict(os.environ, ATOMSK_DWM_CACHE=str(cache), ATOMSK_DWM_SHARE=str(ROOT / "share"), **environment)
        subprocess.run([str(ROOT / "lib/theme"), *arguments], check=True, env=variables, capture_output=True)
        return json.loads((cache / "theme.json").read_text(encoding="utf-8"))

    def test_static_palette_without_atomsk(self):
        with tempfile.TemporaryDirectory() as directory:
            cache = pathlib.Path(directory)
            theme = self.run_theme(cache, "/nonexistent.png", ATOMSK_ROOT="/nonexistent")
            self.assertEqual(theme["accent"], "#3ba7d9")
            resources = (cache / "colors.Xresources").read_text(encoding="utf-8").splitlines()
            self.assertEqual(len(resources), 12)
            for line in resources:
                self.assertRegex(line, r"^dwm\.[a-z]+: #[0-9a-f]{6}$")
            self.assertNotIn("$", (cache / "dunstrc").read_text(encoding="utf-8"))
            self.assertIn("accent: #3ba7d9;", (cache / "rofi.rasi").read_text(encoding="utf-8"))

    def test_palette_follows_the_wallpaper(self):
        if not (pathlib.Path.home() / ".local/share/atomsk/scripts/theme/generate-theme.py").is_file():
            self.skipTest("Atomsk Shell is not installed")
        with tempfile.TemporaryDirectory() as directory:
            base = pathlib.Path(directory)
            accents = []
            for name, color in (("green", "#1e9e4a"), ("purple", "#7a2fc0")):
                image = base / f"{name}.png"
                subprocess.run(["magick", "-size", "320x180", f"xc:{color}", str(image)], check=True)
                accents.append(self.run_theme(base / name, str(image))["accent"])
            self.assertNotEqual(*accents)


if __name__ == "__main__":
    unittest.main()
