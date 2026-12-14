import os
import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
INTERNAL = "eDP-1"
EXTERNAL = "HDMI-1"


class PreferredScreenTest(unittest.TestCase):
    def preferred_screen(self, active, connected):
        with tempfile.TemporaryDirectory() as directory:
            fake = pathlib.Path(directory) / "xrandr"
            monitors = "".join(f" {index}: +{name} 1920/344x1080/194+0+0  {name}\n" for index, name in enumerate(active))
            outputs = "".join(f"{name} {'connected' if name in connected else 'disconnected'}\n" for name in active)
            fake.write_text(
                "#!/bin/sh\n"
                f"case $1 in --current) printf '%s' '{outputs}' ;;\n"
                f"*) printf '%s' 'Monitors: {len(active)}\n{monitors}' ;; esac\n",
                encoding="utf-8",
            )
            fake.chmod(0o755)
            variables = dict(os.environ, PATH=f"{directory}:{os.environ['PATH']}")
            script = f'source "{ROOT}/lib/common.sh"; preferred_screen'
            return subprocess.run(["bash", "-c", script], check=True, env=variables, capture_output=True, text=True).stdout.strip()

    def test_external_monitor_wins(self):
        self.assertEqual(self.preferred_screen([INTERNAL, EXTERNAL], {INTERNAL, EXTERNAL}), "2")
        self.assertEqual(self.preferred_screen([EXTERNAL, INTERNAL], {INTERNAL, EXTERNAL}), "1")

    def test_built_in_monitor_without_external(self):
        self.assertEqual(self.preferred_screen([INTERNAL], {INTERNAL}), "1")

    def test_unplugged_external_is_ignored(self):
        self.assertEqual(self.preferred_screen([INTERNAL, EXTERNAL], {INTERNAL}), "1")


if __name__ == "__main__":
    unittest.main()
