"""slow_cases: a few cases of the slow tests, a case matching nothing a failure."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import slow_cases  # noqa: E402

PASSED = ("[doctest] test cases: 1 | 1 passed | 0 failed | 0 skipped\n"
          "[doctest] Status: SUCCESS!\n")
NONE = ("[doctest] test cases: 0 | 0 passed | 0 failed | 0 skipped\n"
        "[doctest] Status: SUCCESS!\n")


class Verdict(unittest.TestCase):
    def test_a_case_run_and_passed_is_good(self):
        self.assertIsNone(slow_cases.verdict(0, PASSED))

    def test_a_pattern_matching_no_case_fails_though_doctest_exits_0(self):
        self.assertIn("no case", slow_cases.verdict(0, NONE))

    def test_a_failing_case_fails(self):
        self.assertIn("exit 1", slow_cases.verdict(1, PASSED.replace("1 passed | 0 failed", "0 passed | 1 failed")))

    def test_output_without_doctest_summary_fails(self):
        self.assertIsNotNone(slow_cases.verdict(0, "Segmentation fault\n"))


class Cases(unittest.TestCase):
    def test_each_slow_test_has_a_case_and_the_patterns_are_plain(self):
        tests = {t for t, _ in slow_cases.CASES}
        self.assertEqual(tests, set(slow_cases.SLOW))
        for _, pattern in slow_cases.CASES:
            self.assertTrue(pattern.isascii(), pattern)
            self.assertNotIn(",", pattern)                 # doctest splits its filters at commas

    def test_the_slow_tests_are_the_ones_cmake_labels_slow(self):
        cmake = open(os.path.join(slow_cases.REPO, "sim", "CMakeLists.txt"), encoding="utf-8").read()
        start = cmake.index("set_tests_properties(") + len("set_tests_properties(")
        label = cmake[start:cmake.index("PROPERTIES LABELS slow", start)]
        self.assertEqual(set(label.split()), set(slow_cases.SLOW))


if __name__ == "__main__":
    unittest.main()
