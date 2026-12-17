"""Run with python structural_typing_tests/run_tests.py path/to/tcc."""

import os
from pathlib import Path
import subprocess
import sys

here = Path(__file__).resolve().parent
failed = []
compile_only = ["-c", "-o", os.devnull]


def check(name, args, status, source=None, output=None):
    p = subprocess.run([sys.argv[1], *args], input=source, text=True,
                       capture_output=True)
    if (p.returncode != status or (status == 1 and "cannot convert" not in p.stderr)
            or (output is not None and p.stdout != output)):
        failed.append(name)
        print(f"{name}: exit {p.returncode}\n{p.stdout}{p.stderr}")


for i in range(1, 10):
    path = here / f"test{i}.c"
    if i in (7, 8):
        check(path.name, [*compile_only, path], 1)
    else:
        check(path.name, ["-run", path], 5 if i == 9 else 0)

native = here.parent / "tests/tests2/161_struct_value.c"
check(native.name, ["-run", native], 0, output=native.with_suffix(".expect").read_text())

for name, left, right in [
    ("name", "int x;", "int y;"),
    ("order", "int x, y;", "int y, x;"),
    ("count", "int x;", "int x, y;"),
    ("qualifier", "int x;", "const int x;"),
    ("array bound", "char x[2]; int y;", "char x[3]; int y;"),
    ("bit width", "unsigned x:2;", "unsigned x:3;"),
    ("nested tags", "struct A { int x; } p;", "struct B { int x; } p;"),
    ("pointer", "struct { int x; } *p;", "struct { int x; } *p;"),
    ("union", "union { int x; } u;", "union { int x; } u;"),
    ("packing", "char x; int y;", "char x; int y __attribute__((packed));"),
]:
    check(name, [*compile_only, "-"], 1,
          f"void f(void) {{ struct {{ {left} }} a; struct {{ {right} }} b; a = b; }}\n")

if failed:
    sys.exit(f"Failed: {', '.join(failed)}")
print("Structural typing tests passed")
