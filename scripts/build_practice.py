"""Build the offline practice module and line-aligned C / C++ lesson views."""
import argparse
import base64
import json
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def cpp_source(source):
    # Keep both teaching views on the same lines and test each natively.
    source = source.replace("typedef int Row[256];", "#include <array>\nusing Row = std::array<int, 256>;").replace(
        "typedef Row Table[16];", "using Table = std::array<Row, 16>;").replace(
        "Row r[16];", "Table r;").replace("return &r[0][0];", "return r[0].data();")

    return re.sub(r"\b(Row|Table) ([a-zA-Z]+)(?=[,)])", r"\1& \2", source)


def views(source):
    result = {}
    lines = source.splitlines()
    for i, line in enumerate(lines):
        if not line.startswith("// @core "):
            continue
        key = line.split()[-1]
        code, events = [], {}
        for j in range(i + 1, lines.index("// @end", i)):
            text = lines[j]
            if text.strip().startswith(("STEP(", "LINK(", "VIEW(", "SNAP(")):
                tag = text.strip()[5:].split(",")[0]
                offset = 1 if tag in {"uclimb", "usame", "uop", "udone", "tvisit", "tleft", "tdown", "tchild", "tfollow", "tright", "tup", "tother", "tbegin", "tstart", "tdone", "result", "hdone", "miss", "cycle", "sorted", "finished"} else 0
                if tag in {"rfill", "linit", "ldone", "odone", "pinit", "pcarry", "pmin", "pdone"}:
                    offset = 1
                if tag in {"bempty", "bwrong", "bend", "psyntax", "pnoOpen",
                           "pmissing", "pnoClose", "pexit"}:
                    offset = 1
                if tag in {"eshort", "ezero", "eoverflow", "eend"}:
                    offset = 1
                if tag in {"qbegin", "qend", "ssBegin", "ssDone"}:
                    offset = 1
                if tag in {"nreverse", "nmiss", "nend"}:
                    offset = 1
                if tag in {"aend","cend","uend","areversed","creversed","ureversed","cfind","ufind"}:
                    offset = 1
                if tag in {"ainsert","cprepare","csplit"}:
                    offset = -1
                if tag in {"moutside", "mfinish", "mtransposed"}:
                    offset = 1
                if tag in {"lsBegin", "lqBegin", "lsEnd", "lqEnd", "dEnd", "soAim",
                           "soFail", "soPass", "soMatch"}:
                    offset = 1
                if tag in {"lsPush", "lsPop", "lqLink", "lqDrop"}:
                    offset = -1
                if tag in {"iLoop", "iLeft", "iRight", "iEnd", "fRoot", "fEnd",
                           "bReadL", "bReadR", "bEnd"}:
                    offset = 1
                if tag in {"gsEnd", "bpTest", "bpEnd", "ccTest", "ccExit", "ccEnd",
                           "scTest", "scCheck", "scEnd", "cyTest", "cyFound", "cyEnd", "ctEnd"}:
                    offset = 1
                if tag in {"tsDone", "tcRead", "tcFail", "tcDone", "caInit", "caCompare",
                           "caDone", "simRead", "simFail", "simDone", "rvEnd", "mgCompare", "mgRest", "mgEnd", "mdEnd",
                           "lcEntry", "lcNone", "stDone", "stCheck", "saTest",
                           "saDone", "smTest", "smDone"}:
                    offset = 1
                if tag in {"muInit","muTest","muForest","muSwap","muDone","bfTry","bfStop","bfDone",
                           "euDiff","euFail","euSplit","euDone","wPass","wDone","pxDone","exRoot","xReturn",
                           "tlast","tbackRight","tbackLink","tbackLeft","tbackUp","tbackOther"}:
                    offset = 1
                if tag in {"lsFull4","lsEmpty4","lsEnd4","sqFull","sqEmpty","sqDone",
                           "qsFull","qsEmpty","qsDone","epShort","epZero","epOverflow","epEnd",
                           "eiSyntax","eiZero","eiOverflow","eiNoLeft","eiNoRight","eiEnd",
                           "hnCall","hnReturn","rcCall","rcBase","itDone"}:
                    offset = 1
                if tag == "lkeep":
                    offset = -4
                if tag in {"ready", "earlyInit", "ninsert", "ndelete"}:
                    offset = -1
                if tag in {"pick", "uroot"}:
                    offset = -2
                events[str(j + 1)] = len(code) + offset
            else:
                code.append(text)
        result[key] = dict(code="\n".join(code), lines=events)
    return result


def sources():
    source = (ROOT / "practice.c").read_text()
    cpp = cpp_source(source)
    data = views(source)
    for key, view in views(cpp).items():
        data[key]["cpp"] = view["code"]
    return cpp, data


def build(linker):
    cpp, data = sources()
    (ROOT / "practice.cpp").write_text(cpp)
    with tempfile.TemporaryDirectory() as folder:
        wasm = Path(folder) / "practice.wasm"
        obj = Path(folder) / "practice.o"
        subprocess.run(["clang", "--target=wasm32-unknown-unknown", "-std=c11", "-O2",
                        "-Wall", "-Wextra", "-Werror", "-fno-builtin", "-fno-stack-protector",
                        "-c", "practice.c", "-o", obj], cwd=ROOT, check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--strip-all",
                        "--export=address", "--export=run", obj, "-o", wasm], check=True)
        binary = base64.b64encode(wasm.read_bytes()).decode()
    path = ROOT / "index.html"
    page = path.read_text()
    for key, value in (("practiceCodes", data), ("practiceBinary", binary)):
        page, count = re.subn(r"^const " + key + r"=.+;$",
                              lambda _: "const " + key + "=" + json.dumps(value) + ";",
                              page, flags=re.M)
        assert count == 1
    path.write_text(page)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--linker", default="wasm-ld")
    build(parser.parse_args().linker)
