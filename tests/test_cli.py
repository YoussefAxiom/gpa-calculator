import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(tempfile.mkdtemp()) / "program"


def build():
    """Compile main.cpp once with the warnings the project claims to keep clean."""
    return subprocess.run(
        ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2", "-o", str(BINARY), str(ROOT / "main.cpp")],
        capture_output=True, text=True,
    )


def run(stdin_text: str):
    return subprocess.run([str(BINARY)], input=stdin_text, capture_output=True, text=True, cwd=ROOT, timeout=30)


class ProgramTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        result = build()
        if result.returncode != 0:
            raise AssertionError(f"build failed:\n{result.stderr}")

    def test_it_builds_without_warnings(self):
        self.assertTrue(BINARY.exists())

    def test_two_courses_produce_a_weighted_average(self):
        result = run("2\nMath\n3\n90\nPhysics\n3\n80\n")
        self.assertEqual(result.returncode, 0)
        self.assertIn("Average grade: 85.00%", result.stdout)
        self.assertIn("Total credits: 6", result.stdout)
        self.assertIn("GPA (4.0 scale)", result.stdout)

    def test_a_grade_above_100_is_refused(self):
        result = run("1\nMath\n3\n150\n85\n")
        self.assertIn("Invalid input", result.stdout)

    def test_unequal_credit_hours_are_weighted(self):
        result = run("2\nMath\n3\n90\nArt\n1\n70\n")
        self.assertIn("Average grade: 85.00%", result.stdout)


if __name__ == "__main__":
    unittest.main()
