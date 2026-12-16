"""Build the offline minimum spanning forest module and paired teaching views."""
import argparse
import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def mst_views():
    c = (ROOT / "minimum-spanning-tree.c").read_text().splitlines()
    cpp = (ROOT / "minimum-spanning-tree.cpp").read_text().splitlines()
    views = {}
    for name in ("prim", "kruskal"):
        begin = c.index("// @core " + name) + 1
        lines, events = [], {}
        for i in range(begin, c.index("// @end", begin)):
            trace = re.match(r"\s*TRACE\((\w+),", c[i])
            if trace:
                tag = trace[1]
                # SKIP and END precede their continue and return statements.
                events[str(i + 1)] = [tag, len(lines) + int(tag in ("SKIP", "END"))]
            else:
                lines.append(c[i])
        start = cpp.index("// @core " + name) + 1
        paired = cpp[start:cpp.index("// @end", start)]
        if len(lines) != len(paired):
            raise ValueError(f"misaligned {name} functions")
        for tag, line in events.values():
            if not lines[line-1].strip() or not paired[line-1].strip():
                raise ValueError(f"missing line for {tag}")
        views[name] = dict(code="\n".join(lines), cpp="\n".join(paired), events=events)
    return views


def build(linker):
    with tempfile.TemporaryDirectory() as temp:
        obj = str(Path(temp) / "mst.o")
        wasm = Path(temp) / "mst.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", "minimum-spanning-tree.c",
                        "-o", obj], cwd=ROOT, check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=reset", "--export=addEdge", "--export=run", obj,
                        "-o", str(wasm)], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("mstCodes", mst_views()), ("mstBinary", binary)):
        line = "const " + key + "=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn("^const " + key + "=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    build(parser.parse_args().linker)
