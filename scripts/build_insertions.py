"""Compile the two gap/position insertion demonstrations from the native bundles."""
import argparse
import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
FUNCTIONS = {"binaryInsertionSort": "BinaryInsertSort", "shellSort": "ShellSort"}

# Each event targets one unique statement in the displayed function. Insert the
# observer on the same side of the statement in C and C++.
HOOKS = {
    "binaryInsertionSort": [
        ("save", "A[0] = A[i];", "after", "i A[0]"),
        ("bisect", "if (A[0] < A[mid])", "before", "i low high mid A[0] A[mid]"),
        ("position", "for (int j = i - 1;", "before", "i low high A[0]"),
        ("shift", "A[j + 1] = A[j];", "after", "i low j A[0] A[j]"),
        ("place", "A[low] = A[0];", "after", "i low A[0]"),
    ],
    "shellSort": [
        ("gap", "dk = fixed ? gaps[++k]", "after", "dk n fixed"),
        ("pair", "if (A[i] < A[i - dk])", "before", "dk i A[i] A[i-dk]"),
        ("keep", "A[0] = A[i];", "after", "dk i A[0]"),
        ("move", "A[j + dk] = A[j];", "after", "dk i j A[0] A[j]"),
        ("scan", "} while (j > 0", "positive", "dk i j A[0] A[j]"),
        ("fill", "A[j + dk] = A[0];", "after", "dk i j A[0]"),
    ],
}


def sources(lang, engine):
    bundle = (ROOT / f"sort-algorithms.{lang}").read_text()
    template = engine["code"]["insertionSort"]
    first, last = engine["view"]["insertionSort"]
    lines = template.splitlines()
    functions, events, programs = [], [], {}
    for key, name in FUNCTIONS.items():
        start = bundle.index("void " + name + "(")
        core = bundle[start:bundle.index("\n}", start) + 2].splitlines()
        main = [line.replace("InsertSort(", name + "(") for line in lines[last:]]
        if key == "shellSort":
            main = [line.replace("ShellSort(A, n);", "ShellSort(A, n, 0);") for line in main]
        programs[key] = ("\n".join(lines[:first] + core + main), [first, first + len(core)])
        observed = core.copy()
        for tag, statement, when, args in HOOKS[key]:
            index, = [i for i, line in enumerate(core) if statement in line]
            fields = args.split()
            arguments = ", ".join(fields + ["0"] * (6 - len(fields)))
            call = f"report({len(events)}, {index+1}, {arguments});"
            if when == "positive":
                call = "if (j > 0) " + call
            line = core[index]
            observed[index] = line + "\n" + call if when == "after" else call + "\n" + line
            events.append([tag, fields, index + 1])
        functions.append("\n".join(observed))
    return programs, events, "\n".join(functions)


def compile_module(lang, functions, linker, entrypoints=FUNCTIONS.values(), base=1, element_type="double"):
    compiler, standard = ("clang", "c11") if lang == "c" else ("clang++", "c++17")
    entrypoints = list(entrypoints)
    mode = ", int fixed" if "ShellSort" in entrypoints else ""
    calls = [f"  if (id == {i}) {fn}(data, n{', fixed' if fn == 'ShellSort' else ''});"
             for i, fn in enumerate(entrypoints)]
    source = f"""
typedef {element_type} ElemType;
extern void report(int, int, double, double, double, double, double, double);
static ElemType data[65];
ElemType *address(void) {{ return data + {base}; }}
""" + functions + """
void run(int id, int n""" + mode + """) {
  if (n < 2 || n > 64) return;
""" + "\n".join(calls) + """
}
"""
    if lang == "cpp":
        source = 'extern "C" {\n' + source + "\n}\n"
    with tempfile.TemporaryDirectory() as temp:
        src = Path(temp) / f"demo.{lang}"
        obj, wasm = Path(temp) / "demo.o", Path(temp) / "demo.wasm"
        src.write_text(source)
        subprocess.run([compiler, "--target=wasm32-unknown-unknown", "-std=" + standard,
                        "-Wall", "-Wextra", "-Werror", "-O2", "-fno-builtin", "-fno-stack-protector",
                        "-c", str(src), "-o", str(obj)], check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=address", "--export=run", str(obj), "-o", str(wasm)], check=True)
        return base64.b64encode(wasm.read_bytes()).decode()


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    args = parser.parse_args()
    path = ROOT / "index.html"
    page = path.read_text()
    match = re.search(r"^const engines=(.+);$", page, re.M)
    engines = json.loads(match[1])
    for lang, engine in engines.items():
        programs, events, functions = sources(lang, engine)
        for key, (program, view) in programs.items():
            engine["code"][key] = program
            engine["view"][key] = view
        engine["insertions"] = dict(ids=list(programs), events=events,
                                    binary=compile_module(lang, functions, args.linker))
    path.write_text(page[:match.start(1)] + json.dumps(engines) + page[match.end(1):])
