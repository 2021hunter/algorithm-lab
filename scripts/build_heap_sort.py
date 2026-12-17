"""Build the two heap sort variants and instrument the same functions for replay."""
import argparse
import json
from pathlib import Path
import re

from build_insertions import compile_module

ROOT = Path(__file__).resolve().parents[1]
VARIANTS = {"heapSort": ("HeapAdjust", "HeapSort"), "minHeapSort": ("MinHeapAdjust", "MinHeapSort")}


def sources(lang, engine):
    bundle = (ROOT / f"sort-algorithms.{lang}").read_text()
    template = engine["code"]["heapSort"].splitlines()
    first, last = engine["view"]["heapSort"]
    programs, events, functions = {}, [], []
    for key, (adjust, sort) in VARIANTS.items():
        start = bundle.index("void " + adjust + "(")
        end = bundle.index("\n}", bundle.index("void " + sort + "(", start)) + 2
        core = bundle[start:end].splitlines()
        main = [line.replace("HeapSort(A, n)", sort + "(A, n)") for line in template[last:]]
        programs[key] = ("\n".join(template[:first] + core + main), [first, first + len(core)])
        observed = core.copy()

        def watch(tag, statement, args, after=False, condition=""):
            index, = [i for i, line in enumerate(core) if line.strip().startswith(statement)]
            fields = args.split()
            params = ", ".join(fields + ["0"] * (6 - len(fields)))
            call = f"{condition}report({len(events)}, {index+1}, {params});"
            line = observed[index]
            observed[index] = line + "\n" + call if after else call + "\n" + line
            events.append([tag, fields, index + 1])

        build = "BuildMaxHeap(" if key == "heapSort" else "BuildMinHeap("
        swap = "Swap(" if lang == "c" else "std::swap("
        watch("beginHeap", build, "len")
        watch("heapBuilt", build, "len", after=True)
        watch("ht", "A[0] =", "k len A[0]", after=True)
        watch("hc", "if (i < len", "k i len A[0] A[i] A[i+1]", condition="if (i < len) ")
        watch("hk", "if (A[0]", "k i len A[0] A[i]")
        watch("hm", "A[k] = A[i]", "k i len A[0] A[k]", after=True)
        watch("hw", "A[k] = A[0]", "k len A[0]", after=True)
        watch("take", swap, "i A[1] A[i]")
        watch("hs", swap, "i A[1] A[i]", after=True)
        watch("shrink", "if (i > 2)", "i A[1] A[i]")
        functions.append("\n".join(observed))
    if lang == "c":
        swap_code = bundle[bundle.index("static void Swap"):bundle.index("void BubbleSort")]
    else:
        # freestanding wasm32 has no C++ standard library.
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
        binary = compile_module(lang, functions, args.linker, [sort for _, sort in VARIANTS.values()])
        engine["heaps"] = dict(ids=list(programs), events=events, binary=binary)
    path.write_text(page[:match.start(1)] + json.dumps(engines) + page[match.end(1):])
