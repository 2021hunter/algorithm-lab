"""Build both zero-based selection sorts and their offline event tables."""
import argparse
import json
from pathlib import Path
import re

from build_insertions import compile_module

ROOT = Path(__file__).resolve().parents[1]
VARIANTS = {"selectionSort": ("SelectSort", "min"), "selectionMax": ("SelectSortMax", "max")}


def sources(lang, engine):
    bundle = (ROOT / f"sort-algorithms.{lang}").read_text()
    template = engine["code"]["selectionSort"].splitlines()
    first, last = engine["view"]["selectionSort"]
    programs, events, functions = {}, [], []
    for key, (name, candidate) in VARIANTS.items():
        start = bundle.index(f"void {name}(")
        end = bundle.index("\n}", start) + 2
        core = bundle[start:end].splitlines()
        main = [line.replace("SelectSort(A, n)", f"{name}(A, n)") for line in template[last:]]
        programs[key] = ("\n".join(template[:first] + core + main), [first, first + len(core)])
        observed = core.copy()

        def event(tag, statement, fields):
            index, = [i for i, line in enumerate(core) if line.strip().startswith(statement)]
            args = fields.split()
            params = ", ".join(args + ["0"] * (6 - len(args)))
            call = f"report({len(events)}, {index+1}, {params});"
            events.append([tag, args, index+1])
            return index, call

        pos, call = event("sp", f"int {candidate} =", f"i {candidate} A[{candidate}]")
        observed[pos] += "\n" + call
        pos, call = event("sc", "if (A[j]", f"i j {candidate} A[j] A[{candidate}]")
        observed[pos] = call + "\n" + observed[pos]
        pos, call = event("ss", "Swap(" if lang == "c" else "std::swap(", f"i {candidate} A[i]")
        observed[pos] += "\n" + call
        # The end-of-round event runs even when no swap is needed.
        _, call = event("sf", f"if ({candidate} !=", f"i {candidate} A[i]")
        observed[pos+1] += "\n" + call
        functions.append("\n".join(observed))

    if lang == "c":
        swap_code = bundle[bundle.index("static void Swap"):bundle.index("void BubbleSort")]
    else:
        swap_code = "static void swapValues(double &x, double &y) { double t = x; x = y; y = t; }\n"
    return programs, events, swap_code + "\n".join(functions).replace("std::swap(", "swapValues(")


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
        binary = compile_module(lang, functions, args.linker, [fn for fn, _ in VARIANTS.values()], base=0)
        engine["selections"] = dict(ids=list(programs), events=events, binary=binary)
    path.write_text(page[:match.start(1)] + json.dumps(engines) + page[match.end(1):])
