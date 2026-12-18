"""Generate C++ reference functions, aligned source locations and offline search Wasm."""
import argparse
import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
NAMES = ("linear", "block", "binary", "bst", "avl", "lookup", "decision", "erase", "restore")


def cpp_source(source):
    # Keep every core line aligned. C++ passes the subtree pointer by reference.
    text = re.sub(r"#ifdef __wasm__.*?#else\n(.*?)#endif", r"\1", source, flags=re.S)
    text = re.sub(r"^\s*TRACE\(.*?;\n", "", text, flags=re.M)
    text = text.replace("#define TRACE(...) ((void)0)\n", "").replace("NULL", "nullptr")
    text = text.replace("Node **T", "Node *&T").replace("if (!*T)", "if (!T)")
    text = text.replace("= *T", "= T").replace("  *T =", "  T =")
    text = re.sub(r"(Insert|RotateLeft|RotateRight|DeleteMin|Delete|Restore)\(&", r"\1(", text)
    return "// 由 scripts/build_search.py 从 search.c 生成。\n" + text.rstrip() + "\n"


def search_views():
    source = (ROOT / "search.c").read_text()
    cpp = (ROOT / "search.cpp").read_text()
    if cpp_source(source) != cpp:
        raise ValueError("regenerate search.cpp")
    views = {}
    lines = source.splitlines()
    for name in NAMES:
        start = lines.index("// @core " + name) + 1
        core, events = [], {}
        for i in range(start, lines.index("// @end", start)):
            event = re.match(r"\s*TRACE\((\w+),", lines[i])
            if not event:
                core.append(lines[i])
                continue
            tag = event[1]
            after = {"SENTINEL", "INSERT", "LEFT", "RIGHT", "RANGE", "LOWER", "UPPER", "BALANCE",
                     "GAP", "SPLIT", "RECHECK", "REPLACE", "UNLINK"}
            line = len(core) + (tag not in after)
            if tag in ("INDEX", "SCAN") and tag in [e[0] for e in events.values()]:
                line = next(e[1] for e in events.values() if e[0] == tag)
            events[str(i + 1)] = [tag, line]
        paired = cpp.split("// @core " + name + "\n")[1].split("\n// @end")[0]
        if len(core) != len(paired.splitlines()):
            raise ValueError("misaligned " + name)
        for tag, line in events.values():
            if not core[line - 1].strip() or not paired.splitlines()[line - 1].strip():
                raise ValueError(tag)
        views[name] = dict(code="\n".join(core), cpp=paired, events=events)
    # 删除时显示平衡修复和旋转，不带入插入函数。
    base, restore = views["avl"], views["restore"]
    for lang in ("code", "cpp"):
        prefix = base[lang].split("void AVL_Insert")[0]
        restore[lang] = prefix + restore[lang]
    for event in restore["events"].values():
        event[1] += prefix.count("\n")
    for loc, event in base["events"].items():
        if event[0] in ("LEFT", "RIGHT"):
            restore["events"][loc] = event
    return views


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        obj = str(Path(temp) / "search.o")
        wasm = Path(temp) / "search.wasm"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-fno-builtin", "-fno-stack-protector", "-c", "search.c", "-o", obj],
                       cwd=ROOT, check=True)
        subprocess.run([args.linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=values", "--export=indexTable", "--export=arrange",
                        "--export=deletions", "--export=samples", "--export=sampleCount",
                        "--export=run", obj, "-o", str(wasm)], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    (ROOT / "search.cpp").write_text(cpp_source((ROOT / "search.c").read_text()))
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("searchCodes", search_views()), ("searchBinary", binary)):
        line = "const " + key + "=" + json.dumps(value, separators=(",", ":")) + ";"
        page, count = re.subn("^const " + key + "=.*;$", lambda _: line, page, flags=re.M)
        if count != 1:
            raise ValueError(key)
    path.write_text(page)
