"""Embed the red-black C11 demo and build the event-to-source map."""
import argparse
import base64
import json
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def redblack_views():
    lines = (ROOT / "red-black-tree.c").read_text().splitlines()
    code, events = {}, {}
    for name in ("rotate", "insert", "find", "fix", "delete"):
        start = lines.index("// @core " + name) + 1
        body = []
        for i in range(start, lines.index("// @end", start)):
            event = re.match(r"\s*TRACE\((\w+),", lines[i])
            if event:
                tag = event[1]
                offset = int(tag in ("insertDone", "deleteDone", "miss", "found", "duplicate")
                             or (name == "find" and tag == "compare"))
                line = len(body) + offset
                if tag == "successor":
                    # The successor is final when the leftward loop condition fails.
                    line = next(n for n, row in enumerate(body, 1) if "while (y->child[0]" in row)
                events[str(i + 1)] = [name, tag, line]
            else:
                body.append(lines[i])
        code[name] = "\n".join(body)
    return {"code": code, "events": events}


def build(linker):
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "redblack.o"
        wasm = Path(tmp) / "redblack.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", ROOT / "red-black-tree.c",
                        "-o", obj], check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=reset", "--export=run", obj, "-o", wasm], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("rbSource", redblack_views()), ("rbBinary", binary)):
        line = f"const {key}=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn(f"^const {key}=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    build(parser.parse_args().linker)
