"""Build offline, integer-only radix and counting sort lessons from both bundles."""
import argparse
import json
from pathlib import Path
import re
from build_insertions import compile_module

ROOT = Path(__file__).resolve().parents[1]
FUNCTIONS = {"radixSort": "RadixSort", "countingSort": "CountingSort", "radixMSD": "RadixSortMSD"}
# (event, exact statement, report before statement, visible variables)
HOOKS = {
    "radixSort": [
        ("digit", "head[d] = tail[d] = -1;", False, "place base"),
        ("enqueue", "tail[d] = i;", False, "place base i B[i] d"),
        ("collect", "A[k++] = B[p];", False, "place d p B[p] k"),
    ],
    "radixMSD": [
        ("msGroup", "for (int d = 0; d < 10; ++d)", True, "lo hi place base"),
        ("msPush", "tail[d] = i;", False, "i B[i] d place"),
        ("msWrite", "A[k++] = B[p];", False, "p B[p] d k place"),
        ("msBucket", "end[first] = k;", False, "first k place d"),
        ("msSplit", "return groups;", True, "lo hi place groups"),
        ("msEnd", "groups = pending;", False, "place groups"),
    ],
    "countingSort": [
        ("histogram", "for (int d = 0; d < range; ++d) C[d] = 0;", False, "lo hi range"),
        ("frequency", "++C[d];", False, "i A[i] d C[d]"),
        ("prefix", "for (int d = 1; d < range; ++d) {", True, "range"),
        ("accumulate", "C[d] += C[d - 1];", False, "d C[d-1] C[d]"),
        ("distribute", "for (int i = n - 1; i >= 0; --i) {", True, "n"),
        ("deposit", "B[p] = A[i];", False, "i A[i] d C[d] p"),
        ("copyBack", "A[i] = B[i];", False, "i B[i]"),
    ],
}


def sources(lang, engine):
    bundle = (ROOT / f"sort-algorithms.{lang}").read_text()
    programs, events, functions = {}, [], []
    headers = "#include <stdio.h>" if lang == "c" else "#include <iostream>"
    for key, name in FUNCTIONS.items():
        entry = bundle.index(f"void {name}(")
        start = bundle.index("static int SplitMSD(") if key == "radixMSD" else entry
        core = bundle[start:bundle.index("\n}", entry) + 2].splitlines()
        main = ["", "int main(void) {", "  int A[] = {INPUT};",
                "  int n = (int)(sizeof A / sizeof A[0]);", f"  {name}(A, n);",
                "  for (int i = 0; i < n; ++i)"]
        if lang == "c":
            main += ['    printf("%d ", A[i]);', "  putchar('\\n');"]
        else:
            main += ["    std::cout << A[i] << ' ';", "  std::cout << '\\n';"]
        main += ["  return 0;", "}"]
        prefix = [headers, "", bundle[:start].splitlines()[-1]]
        programs[key] = ("\n".join(prefix + core + main), [len(prefix), len(prefix)+len(core)])
        observed = core.copy()
        for tag, statement, before, fields in HOOKS[key]:
            index, = [i for i, line in enumerate(core) if line.strip() == statement]
            args = fields.split()
            params = ", ".join(args + ["0"] * (6 - len(args)))
            call = f"report({len(events)}, {index+1}, {params});"
            events.append([tag, args, index+1])
            line = core[index]
            observed[index] = call + "\n" + line if before else line + "\n" + call
        functions.append("\n".join(observed))
    return programs, events, "\n".join(functions)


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
        binary = compile_module(lang, functions, args.linker, FUNCTIONS.values(), base=0, element_type="int")
        engine["distribution"] = dict(ids=list(programs), events=events, binary=binary)
    path.write_text(page[:match.start(1)] + json.dumps(engines) + page[match.end(1):])
