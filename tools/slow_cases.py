#!/usr/bin/env python3
"""A few cases of the slow tests, side by side - CI's stand-in for them.

    python tools/slow_cases.py [build/Release/sim] [--jobs 4]

The tests sim/CMakeLists.txt labels slow take many minutes each, more than
CI has (docs/map.md, step 4; .github/workflows/ci.yml).  CI runs the rest
and these cases of them: about a minute or less each on a workstation, one
or more of each slow test.  A case is the test's executable with doctest's
--test-case; a pattern that matches no case fails (doctest itself passes
it), so a renamed case cannot drop out unseen.
"""
import argparse
import concurrent.futures
import os
import re
import subprocess
import sys
import time

REPO = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
SIM = os.path.join(REPO, "build", "Release", "sim")

SLOW = ["test_machine", "test_mc5305", "test_parts", "test_board", "test_ms7004", "test_exdisk"]

# (test, doctest --test-case pattern): plain ASCII, no commas
CASES = [
    ("test_board", "power-on: 53.3 us lines*"),
    ("test_board", "power-on with ROM-A*"),
    ("test_machine", "*another ROM loaded*"),
    ("test_machine", "*request stands two ticks*"),
    ("test_mc5305", "*no disk in*"),
    ("test_mc5305", "*head stepped in and out*"),
    ("test_mc5305", "*sector written where its data field is*"),
    ("test_parts", "*five bytes through a loop-back*"),
    ("test_parts", "*dispatcher's banks*"),
    ("test_ms7004", "*answered 001 000*"),
    ("test_exdisk", "*module taken out answers nothing*"),
]

SUMMARY = re.compile(r"\[doctest\] test cases:\s*(\d+)\s*\|\s*(\d+) passed\s*\|\s*(\d+) failed")


def verdict(code, output):
    """None when the case ran and passed, else why not."""
    m = SUMMARY.search(output)
    if code != 0:
        return f"exit {code}"
    if not m:
        return "no doctest summary"
    if int(m.group(1)) == 0:
        return "no case matches"
    if int(m.group(3)) != 0:
        return f"{m.group(3)} failed"
    return None


def run(sim, test, pattern):
    exe = os.path.join(sim, test + (".exe" if os.name == "nt" else ""))
    start = time.monotonic()
    p = subprocess.run([exe, f"--test-case={pattern}"], capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    output = p.stdout + p.stderr
    return test, pattern, time.monotonic() - start, verdict(p.returncode, output), output


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("sim", nargs="?", default=SIM)
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        for test, pattern, seconds, why, output in pool.map(lambda c: run(a.sim, *c), CASES):
            print(f"{seconds:7.1f} s  {test}  {pattern}  {why or 'passed'}", flush=True)
            if why:
                failed += 1
                print(output)
    print(f"{len(CASES) - failed} of {len(CASES)} passed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
