"""Compile the graph algorithms and extract the core C views and event line numbers."""
import argparse
import base64
import json
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def graph_views():
    source = (ROOT / "graph-traversal.c").read_text().splitlines()
    views = {}
    for name in ("bfs", "dfs"):
        start = source.index("// @core " + name) + 1
        end = source.index("// @end", start)
        code, lines = [], {}
        for i in range(start, end):
            line = source[i].strip()
            if line.startswith("TRACE("):
                before = line.startswith(("TRACE(visited", "TRACE(BACK", "TRACE(END"))
                lines[str(i + 1)] = len(code) + int(before)
            elif not line.endswith("// @trace"):
                code.append(source[i])
        views[name] = {"code": "\n".join(code), "lines": lines}
    return views


def build(linker):
    with tempfile.TemporaryDirectory() as folder:
        obj = str(Path(folder) / "graph.o")
        wasm = Path(folder) / "graph.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", "graph-traversal.c",
                        "-o", obj], cwd=ROOT, check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=reset", "--export=addEdge", "--export=run", obj,
                        "-o", str(wasm)], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("graphCodes", graph_views()), ("graphBinary", binary)):
        line = f"const {key}=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn(f"^const {key}=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    build(parser.parse_args().linker)
