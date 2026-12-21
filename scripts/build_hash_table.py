"""Build the hash table offline module and corresponding teaching functions."""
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
    text = re.sub(r"#ifdef __wasm__.*?#endif", "", text, flags=re.S)
    text = re.sub(r"^ *(?:TRACE|RESIZE)\(.*?;\n", "", text, flags=re.M)
    text = text.replace("#define TRACE(...) ((void)0)\n", "").replace("#include <stdbool.h>\n", "")
    text = text.replace("#define RESIZE(...) ((void)0)\n", "")
    text = text.replace("int j = T.head[a];", "const auto j = T.head[a];")
    text = text.replace("int pos = positions", "const int pos = positions")
    text = text.replace("int delta = offsets", "const int delta = offsets")
    text = text.replace("int a = mod(", "const int a = mod(")
    text = text.replace("int key)", "const int key)").replace("int key, int turn)", "const int key, int turn)")
    text = text.replace("int j = (i + 1)", "const int j = (i + 1)")
    text = text.replace("(unsigned)i", "static_cast<unsigned>(i)")
    text = text.replace("(int)((state >> 8)", "static_cast<int>((state >> 8)")
    return "// 由 scripts/build_hash_table.py 从 hash_table.c 生成。\n" + text.rstrip() + "\n"


def hash_table_views():
    source = (ROOT / "hash_table.c").read_text()
    cpp = (ROOT / "hash_table.cpp").read_text()
    if cpp != cpp_source(source):
        raise ValueError("regenerate hash_table.cpp")
    views = {}
    lines = source.splitlines()
    for name in re.findall(r"^// @core (\w+)", source, re.M):
        start = lines.index("// @core " + name) + 1
        core, events = [], {}
        for i in range(start, lines.index("// @end", start)):
            event = re.match(r"\s*(?:TRACE|RESIZE)\((\w+)", lines[i])
            if not event:
                if lines[i].strip() != "Measure();":
                    core.append(lines[i])
                continue
            tag = event[1]
            line = len(core) + (tag in {"RANGE", "EMPTY", "HIT", "EXHAUST", "END", "COMPARE"})
            if tag in ("WRITE", "LINK", "PROBE"):
                line -= 1
            targets = {"MARK": "T.head[a] = Deleted", "UNLINK": "if (prev == -1)",
                       "HIT": "if (keys[j] == key)", "OLD": "if (T.cost[i])",
                       "NEW": "prepare();", "MIGRATED": "if (accessKey("}
            if tag in targets:
                line = next(k + 1 for k, text in enumerate(core) if targets[tag] in text)
            events[str(i + 1)] = [tag, line]
        paired = cpp.split("// @core " + name + "\n")[1].split("\n// @end")[0]
        paired = re.sub(r"^ *Measure\(\);\n", "", paired, flags=re.M)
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
        obj = str(Path(temp) / "hash_table.o")
        wasm = Path(temp) / "hash_table.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", "hash_table.c", "-o", obj],
                       cwd=ROOT, check=True)
        subprocess.run([args.linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=values", "--export=start", "--export=digits",
                        "--export=capacity", "--export=sequence", "--export=buckets",
                        "--export=build", "--export=appendKey", "--export=removeKey",
                        "--export=query", "--export=Rehash", "--export=divisor",
                        "--export=sizeNow", "--export=run", obj, "-o", str(wasm)], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    (ROOT / "hash_table.cpp").write_text(cpp_source((ROOT / "hash_table.c").read_text()))
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("hashCodes", hash_table_views()), ("hashBinary", binary)):
        line = "const " + key + "=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn("^const " + key + "=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)
