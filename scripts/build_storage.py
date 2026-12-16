"""Rebuild the offline tree storage module and its C11 teaching views with Clang and wasm-ld."""
import argparse
import base64
import json
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def storage_views():
    source = (ROOT / "tree-storage.c").read_text().splitlines()
    views = {}
    for name in ("parent", "child", "sibling"):
        types = source.index("// @types " + name) + 1
        start = source.index("// @core " + name) + 1
        end = source.index("// @end", start)
        code, lines = [], {}
        for i in range(start, end):
            if source[i].strip().startswith("TRACE"):
                lines[str(i + 1)] = len(code)
            else:
                code.append(source[i])
        declarations = [s for s in source if s.startswith(("#define MaxSize", "typedef char"))]
        views[name] = {"code": "\n".join(code), "lines": lines,
                       "types": "\n".join(declarations + source[types:start - 1]).strip()}
    return views


def build(linker):
    with tempfile.TemporaryDirectory() as folder:
        obj = str(Path(folder) / "storage.o")
        wasm = Path(folder) / "storage.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", "tree-storage.c",
                        "-o", obj], cwd=ROOT, check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=reset", "--export=append", "--export=field", obj,
                        "-o", str(wasm)], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("storageCodes", storage_views()), ("storageBinary", binary)):
        line = f"const {key}=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn(f"^const {key}=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    build(parser.parse_args().linker)
