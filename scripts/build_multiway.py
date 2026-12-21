"""Build the B and B+ offline module and corresponding teaching functions."""
import argparse
import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def cpp_source(source):
    text = re.sub(r"#ifdef __wasm__.*?#else\n(.*?)#endif", r"\1", source, flags=re.S)
    text = re.sub(r"^ *TRACE\(.*?;\n", "", text, flags=re.M)
    text = text.replace("#define TRACE(...) ((void)0)\n", "").replace("NULL", "nullptr")
    text = text.replace("#include <stdbool.h>\n", "").replace("<stddef.h>", "<cstddef>")
    text = text.replace("int *pos)", "int &pos)").replace("*pos =", "pos =")
    text = re.sub(r"Search\(key, &(\w+)\)", r"Search(key, \1)", text)
    text = text.replace("Node *p = root;", "auto *p = root;")
    text = text.replace("Node *p = BSearch", "auto *p = BSearch")
    text = text.replace("Node *p = PlusSearch", "auto *p = PlusSearch")
    text = text.replace("int i = Slot(p), max", "const int i = Slot(p), max")
    return "// 由 scripts/build_multiway.py 从 multiway.c 生成。\n" + text.rstrip() + "\n"


def multiway_views():
    source = (ROOT / "multiway.c").read_text()
    cpp = (ROOT / "multiway.cpp").read_text()
    if cpp != cpp_source(source):
        raise ValueError("regenerate multiway.cpp")
    views = {}
    lines = source.splitlines()
    for name in re.findall(r"^// @core (\w+)", source, re.M):
        start = lines.index("// @core " + name) + 1
        core, events = [], {}
        for i in range(start, lines.index("// @end", start)):
            event = re.match(r"\s*TRACE\((\w+),", lines[i])
            if not event:
                core.append(lines[i])
                continue
            tag = event[1]
            line = len(core) + (tag in {"CMP", "DOWN", "HIT", "MISS", "DUP", "LOWER", "UPPER", "BEYOND", "STOP", "FOLLOW", "FINISH"})
            events[str(i + 1)] = [tag, line]
        paired = cpp.split("// @core " + name + "\n")[1].split("\n// @end")[0]
        if len(core) != len(paired.splitlines()):
            raise ValueError("misaligned " + name)
        for tag, line in events.values():
            if not core[line-1].strip() or not paired.splitlines()[line-1].strip():
                raise ValueError(tag)
        views[name] = dict(code="\n".join(core), cpp=paired, events=events)
    return views


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        obj = str(Path(temp) / "multiway.o")
        wasm = Path(temp) / "multiway.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", "multiway.c", "-o", obj],
                       cwd=ROOT, check=True)
        subprocess.run([args.linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=PlusRange", "--export=reset", "--export=run", obj, "-o", str(wasm)], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    (ROOT / "multiway.cpp").write_text(cpp_source((ROOT / "multiway.c").read_text()))
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("multiCodes", multiway_views()), ("multiBinary", binary)):
        line = "const " + key + "=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn("^const " + key + "=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)
