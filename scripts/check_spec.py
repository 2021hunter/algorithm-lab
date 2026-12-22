#!/usr/bin/env python3
"""Check local documentation, page contracts and standalone sorting examples."""
import argparse
import base64
import json
from html.parser import HTMLParser
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from build_cpp_views import cpp_views
from build_hash_table import hash_table_views
from build_insertions import sources as insertion_sources
from build_distribution import sources as distribution_sources
from build_heap_sort import sources as heap_sources
from build_selection import sources as selection_sources
from build_graph import graph_views
from build_practice import sources as practice_sources
from build_mst import mst_views, path_views
from build_multiway import multiway_views
from build_search import search_views
from check_paths import check_paths
from check_mst import check_forests
from build_storage import storage_views
from build_redblack import redblack_views

ROOT = Path(__file__).resolve().parents[1]
DOCS = ("README.md", "interface.md", "implementation.md", "verification.md", "tree.md")
VARIANTS = (
    "bubbleSort", "bubbleBack", "quickSort", "selectionSort",
    "insertionSort", "mergeSort", "heapSort", "binaryInsertionSort", "shellSort", "minHeapSort", "selectionMax",
    "radixSort", "countingSort", "radixMSD",
)
SAMPLE = [42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60]
INTEGER_CUSTOM = [0, -7, 41, 0, -12, 12, -7, 101, -1, 0, -100, 98]
CUSTOM = [3.5, -1, 0, 18, 5, -1, 2, 7, 8, 4, 0, 0.000001, -999999]


def require(ok, message):
    if not ok:
        raise SystemExit("FAIL: " + message)


def check_docs():
    docs = ROOT / "docs"
    images = docs / "images"
    for name in DOCS:
        require((docs / name).is_file(), f"missing docs/{name}")
    files = [ROOT / name for name in ("AGENTS.md", "Agent.md", "README.md")]
    for file in files:
        require(file.is_file(), f"missing {file.name}")
    require("(Agent.md)" in files[0].read_text(), "AGENTS.md must link to Agent.md")
    index = docs / "README.md"
    contents = index.read_text()
    for file in sorted(docs.rglob("*.md")):
        if file != index:
            require(f"({file.relative_to(docs).as_posix()})" in contents,
                    f"unindexed document {file.relative_to(ROOT)}")
        files.append(file)

    links = 0
    referenced = set()
    for file in files:
        for target in re.findall(r"\]\(([^)\n]+)\)", file.read_text()):
            if target.startswith(("https://", "http://", "#")):
                continue
            path = (file.parent / target.split("#")[0]).resolve()
            require(not Path(target).is_absolute() and ROOT in path.parents and path.is_file(),
                    f"{file.relative_to(ROOT)} has a broken or nonportable link to {target}")
            referenced.add(path)
            links += 1

    misplaced = sorted(path.name for path in ROOT.glob("*preview.png"))
    require(not misplaced, f"move root previews to docs/images/<topic>/: {misplaced}")
    previews = list(images.rglob("*.png"))
    for path in previews:
        require(len(path.relative_to(images).parts) == 2,
                f"expected docs/images/<topic>/{path.name}")
        require(path.resolve() in referenced, f"unreferenced preview {path.relative_to(ROOT)}")
    print(f"OK: {len(files)} documents, {links} local links, {len(previews)} previews")


class Markup(HTMLParser):
    """Ignore source strings inside inline scripts when inspecting controls."""

    def __init__(self):
        super().__init__()
        self.ids = []
        self.languages = set()
        self.selects = {}
        self.inputs = {}
        self.nav_groups = {}
        self.star = {}

    def handle_starttag(self, tag, attrs):
        fields = dict(attrs)
        if tag in {"script", "img", "link", "iframe"}:
            require(not fields.get("src") and not fields.get("href"),
                    f"review {tag} dependency; the page must work as one file")
        if "id" in fields:
            self.ids.append(fields["id"])
        if "data-lang" in fields:
            self.languages.add(fields["data-lang"])
        if tag == "a" and fields.get("id") == "githubStar":
            self.star = fields
        if tag == "input" and "id" in fields:
            self.inputs[fields["id"]] = fields
        if tag == "button" and "group-title" in fields.get("class", "").split():
            self.nav_groups[fields.get("aria-controls")] = fields.get("aria-expanded")
        if tag == "select":
            self.selects[fields.get("id")] = fields.get("aria-label")


def check_sort_module(lang, engine, name, sources, script):
    programs, events, _ = sources(lang, engine)
    module = engine[name]
    require(module["ids"] == list(programs) and module["events"] == events,
            f"{lang} {name} events out of date, run scripts/{script}")
    require(base64.b64decode(module["binary"], validate=True).startswith(b"\0asm\1\0\0\0"),
            f"{lang} missing offline {name} module")
    for key, (program, view) in programs.items():
        require(engine["code"][key] == program and engine["view"][key] == view,
                f"{lang} {key} out of date, run scripts/{script}")


def check_sort_cases(folder, lang, engine, run):
    cases = [[1, 4, 3, 2], [3, 1, 2], [2, 2, 1], [-0.5, -1.25, 0, 9, -0.5]]
    for size in (2, 12, 13, 14, 64):
        cases.extend([list(range(size)), list(range(size, 0, -1)), [5] * size])
    # Reuse each standalone program's I/O while exercising different input sizes and distributions.
    general = cases
    for key in ("bubbleSort", "bubbleBack", *engine["selections"]["ids"],
                *engine["insertions"]["ids"], *engine["heaps"]["ids"], *engine["distribution"]["ids"]):
        cases = general
        if key in engine["distribution"]["ids"]:
            cases = [xs for xs in general if all(isinstance(x, int) for x in xs)]
            cases += [INTEGER_CUSTOM, [0, 0], [-1, -1], [-20, -50, -1], [0, 255, 0], [999999, 999744], [-999999, -999800]]
            if key in {"radixSort", "radixMSD"}:
                cases += [[999999, 0, -999999, -1, 100, 10, 11], [70, 701, 7, 700, 0, 7],
                              [999999] * 64, [-999999, 999999] * 32, list(range(123463, 123399, -1))]
        if key == "radixMSD":
            cases += [[212, 111, 202, 112, 211, 101, 102, 201], [329, 457, 657, 839, 436, 720, 355, 12, 87, 503, 46, 241]]
        template = engine["code"][key]
        prefix, body = template.split("int main(", 1)
        body = body.split("{", 1)[1].rsplit("return 0;", 1)[0]
        blocks = ["{" + body.replace("INPUT", ", ".join(map(str, xs))) + "}" for xs in cases]
        example = Path(folder) / f"inputs-{key}.{lang}"
        example.write_text(prefix + "int main(void) {\n" + "\n".join(blocks) + "\nreturn 0;\n}\n")
        rows = run(example)
        require(len(rows) == len(cases), f"{lang}/{key} missing test results")
        for xs, row in zip(cases, rows):
            require(list(map(float, row.split())) == sorted(xs, reverse=key == "minHeapSort"), f"{lang}/{key} failed {xs}")
        print(f"OK: {lang}/{key} on {len(cases)} inputs")


def check_page():
    page = (ROOT / "index.html").read_text(encoding="utf-8")
    markup = Markup()
    markup.feed(page)
    markup.close()
    require(markup.ids.count("githubStar") == 1
            and markup.star.get("href") == "https://github.com/2021hunter/algorithm-lab"
            and markup.star.get("target") == "_blank"
            and "noopener" in markup.star.get("rel", "").split(), "check GitHub Star link")
    require(markup.ids.count("siteVisits") == markup.ids.count("visitCount") == 1
            and 'id="siteVisits"' in page.partition('<dialog id="modal">')[2].partition('</dialog>')[0]
            and page.count("https://hits.sh/2021hunter.github.io/algorithm-lab.svg?") == 1
            and "location.origin==='https://2021hunter.github.io'" in page
            and "badge.referrerPolicy='no-referrer'" in page, "check optional Pages visit counter")
    cpp, views = practice_sources()
    require(cpp == (ROOT / "practice.cpp").read_text(), "rebuild practice.cpp")
    embedded = json.loads(re.search(r"^const practiceCodes=(.+);$", page, re.M)[1])
    binary = json.loads(re.search(r"^const practiceBinary=(.+);$", page, re.M)[1])
    require(base64.b64decode(binary, validate=True).startswith(b"\0asm\1\0\0\0"), "practice module header")
    require(embedded == views and set(views) == {"huffman", "bf", "kmp", "topo", "topoDFS", "critical", "threaded", "unionFind", "replacement", "loserTree", "optimalMerge", "multiPass", "evaluate", "queue", "sharedStack", "linkedList", "brackets", "postfix", "seqList", "chainList", "cursorList",
            "array2D", "packedMatrix", "triples", "crossList", "fastTranspose",
            "linkedStack", "linkedQueue", "deque", "stackOrder",
            "iterPre", "iterIn", "iterPost", "toBinary", "toForest",
            "adjMatrix", "adjList", "orthogonal", "multiList", "weightedMatrix", "weightedList",
            "bfsPath", "components", "scc", "cycle", "cuts",
            "reverseList", "mergeLists", "listMiddle", "listCycle", "substring", "concat", "replace", "sparseAdd", "sparseMul",
            "treeStats", "isComplete", "commonAncestor", "treeSimilar", "prefix", "mstUnique", "bellmanFord", "euler", "closure",
            "seqStack", "stackQueue", "queueStack", "prefixEval", "infixEval", "hanoi", "factorialCompare", "fibCompare", "exprBuild", "exprWalk"},
            "rebuild using scripts/build_practice.py")
    for key, view in views.items():
        for lang in ("code", "cpp"):
            source = view[lang].splitlines()
            require(not any(t in view[lang] for t in ("STEP(", "LINK(", "VIEW(", "SNAP(", "#include", "main(")), key)
            require(all(0 < v <= len(source) and source[v-1].strip() not in ("", "}", "{")
                        for v in view["lines"].values()), f"{key}/{lang} invalid line mapping")
    for key in ("huffman", "kmp", "topo", "critical", "threaded", "unionFind",
                "external", "loserTree", "optimalMerge", "multiPass", "evaluate", "queue", "sharedStack", "linkedList", "brackets", "postfix",
                "seqList", "doubleList", "circleList", "doubleCircle", "cursorList",
                "array2D", "symmetric", "triangle", "tridiagonal", "triples", "crossList", "fastTranspose",
                "linkedStack", "linkedQueue", "deque", "stackOrder",
                "iterativeTree", "forest", "forestWalk", "graphStorage", "weightedStorage",
                "bfsPath", "components", "cycle", "cuts", "listLab", "strings", "sparseOps",
                "treeApps", "sortCompare", "complexity", "prefix", "mstUnique", "bellmanFord", "euler", "closure",
                "seqStack", "stackQueue", "queueStack", "prefixEval", "infixEval", "hanoi", "recursion"):
        require(markup.ids.count(key + "Link") == 1, f"check {key} link")
    print(f"OK: practice WebAssembly header and {len(views)} paired tutorial views")
    require("function loserValue(" in page and ".extGraph path.infinity" in page
            and "i===n?'+∞':i===n+1?'−∞'" in page, "check signed loser tree sentinels")
    require('class="loserValue"' in page and "g.hot .loserValue" in page and "g.hot rect'" not in page,
            "loser tree animation must leave node backgrounds opaque")
    for marker in ("function showLoserContest(", "contestToken", "败者留位", "胜者上移",
                   "token(s.focus,'won'", "token(s.other,'warm'", "token(s.top,'won'"):
        require(marker in page, f"missing loser tree animation marker {marker}")
    for marker in ("function moveForest(", "function forestPositions(", ".planForest .pick rect",
                   "累计 WPL", "function optimalForest(", "if(replayMerge)", "strokeDashoffset",
                   "function planSource(", "function bindPlanSource(", "段长（权值）", "planReplacement"):
        require(marker in page, f"missing optimal merge animation marker {marker}")
    for marker in ("function expressionNodes(", "function drawExpression(", ".exprNode.current", "后序遍历 · 左 → 右 → 根"):
        require(marker in page, f"missing expression tree marker {marker}")
    groups = ("algoNav", "externalNav", "searchNav", "treeNav", "stackNav", "matrixNav", "stringNav", "examNav")
    require(markup.nav_groups == dict.fromkeys(groups, "true"), "check sidebar disclosure controls")
    for control in (*groups, "iterativeControls", "iterativeOrders", "iterativeVisits", "iterativeStackStats",
                    "sharedStackSide", "linearTools", "linearValue", "linearIndex", "linearButtons", "pickModes", "pickMax", "pickMin", "candidateLegend", "insertionSentinel", "sentinelValue",
                    "heapRoundMetric", "heapRoundCmp", "heapRoundTotal", "quickPanel", "quickDiagram", "quickStatus", "insertionGuide", "insertionRanges", "adjustedBounds", "pendingBounds", "editor", "plot", "narration", "play", "prev", "next",
                    "radixModes", "radixLSD", "radixMSD", "distInLabel", "distAuxLabel", "distOutLabel", "externalDownload", "mergeFan", "distPanel", "distMeta", "distIn", "distAux", "distOut", "cmpLabel",
                    "mergeTree", "mergeMeta", "mergePhase", "mergeBounds", "mergeRead",
                    "records", "source", "watch", "copy", "download", "gamePage", "slots"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    for control in ("sortPreset", "roundSelect", "speed", "treeSpeed", "mode", "compareLeft", "compareRight", "costCategory"):
        require(markup.selects.get(control), f"check accessible select #{control}")
    for token in (".col.shellGroup small", ".col.inGroup small", "querySelector('small').style.setProperty('--groupHue'"):
        require(token in page, f"check Shell sort group colors: {token}")
    for token in ("--blue:#3478f6", "--orange:#ef9841", "--green:#26ac82",
                  "--mint:#59f5ce", "--pink:#ff859c"):
        require(token in re.sub(r"\s+", "", page).lower(), f"review color {token}")
    for width in (980, 750, 760, 520):
        require(re.search(fr"max-width:\s*{width}px", page), f"review breakpoint {width}px")
    require(markup.languages == {"c", "cpp"}, "expected C and C++ language buttons")
    block = re.search(r"^const engines=(.+);$", page, re.M)
    require(block, "missing embedded engines")
    engines = json.loads(block[1])
    require(set(engines) == {"c", "cpp"}, "unexpected language set")
    for lang, engine in engines.items():
        wasm = base64.b64decode(engine["binary"], validate=True)
        require(wasm.startswith(b"\x00asm\x01\x00\x00\x00"), f"{lang} WebAssembly header")
        check_sort_module(lang, engine, "distribution", distribution_sources, "build_distribution.py")
        check_sort_module(lang, engine, "insertions", insertion_sources, "build_insertions.py")
        check_sort_module(lang, engine, "selections", selection_sources, "build_selection.py")
        check_sort_module(lang, engine, "heaps", heap_sources, "build_heap_sort.py")
        require(tuple(engine["code"]) == VARIANTS, f"{lang} variant order")
        bundle = (ROOT / f"sort-algorithms.{lang}").read_text()
        for key, src in engine["code"].items():
            name = f"{lang}/{key}"
            require(src.count("INPUT") == 1 and "int main(" in src, f"{name} template")
            start, end = engine["view"][key]
            require(0 <= start < end <= len(src.splitlines()), f"{name} core range")
            core = "\n".join(src.splitlines()[start:end])
            require(not re.search(r"#include|\bmain\s*\(|\bvoid Swap\s*\(", core)
                    and core.endswith("}"), f"{name} extra code in view")
            if key == "bubbleBack":
                core = core.replace("BubbleSort(", "BubbleSortRightToLeft(")
            require(core in bundle, f"{name} displayed function differs from bundle")
    require("treeSpeed2" not in markup.ids and "treeRoundLabel" not in markup.ids,
            "tree playback must use one speed control and one step counter")
    check_tree_page(page, markup)
    check_cpp_views(page)
    check_graph(page, markup)
    check_mst(page, markup)
    check_hash(page, markup)
    check_multiway(page, markup)
    check_search(page, markup)
    check_path_views(page, markup)
    check_redblack(page, markup)
    print(f"OK: page structure, select labels, theme markers, module headers, {2 * len(VARIANTS)} source views")
    return engines


def check_cpp_views(page):
    panel = page.split('<main id="treeLab"', 1)[1].split('</main>', 1)[0]
    require(re.findall(r'data-lang="(.*?)"', panel) == ["c", "cpp"],
            "expected C and C++ controls in the tree and graph panel")
    views = cpp_views(page)
    embedded = re.search(r"^const treeCpp=(.+);$", page, re.M)
    require(embedded and json.loads(embedded[1]) == views,
            "stale C++ views, run scripts/build_cpp_views.py")
    for name, view in {**graph_views(), **storage_views()}.items():
        lines = views[name].splitlines()
        for i in view["lines"].values():
            require(1 <= i <= len(lines) and lines[i-1].strip(), f"invalid C++ line in {name}")
    for fn, tag, line in redblack_views()["events"].values():
        require(views["rb_" + fn].splitlines()[line-1].strip(), f"empty C++ line for {tag}")
    print(f"OK: {len(views)} paired C and C++ tree and graph views")


def check_hash(page, markup):
    for control in ("hashLink", "hashMethod", "hashStrategy", "hashProbeBox", "hashProbe", "hashSize", "hashDivisor",
                    "hashDigits", "hashSeed", "hashGrid", "hashRoute", "hashLoad",
                    "hashSuccess", "hashFailure", "hashDetail"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    choices = {
        "hashStrategy": ["开放定址法", "拉链法"],
        "hashProbe": ["线性探测法", "平方探测法", "双散列法", "伪随机序列法"],
    }
    for control, labels in choices.items():
        select = re.search(fr'<select id="{control}"[^>]*>(.*?)</select>', page, re.S)
        require(select and re.findall(r"<option[^>]*>([^<]*)</option>", select[1]) == labels,
                f"wrong hash classification in #{control}")
    for control in ("hashMethod", "hashStrategy", "hashProbe"):
        require(markup.selects.get(control), f"check accessible select #{control}")
    binary = re.search(r'^const hashBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\0asm\1\0\0\0"),
            "missing offline hash module")
    embedded = re.search(r"^const hashCodes=(.+);$", page, re.M)
    views = hash_table_views()
    require(embedded and json.loads(embedded[1]) == views, "run scripts/build_hash_table.py")
    methods = {"direct", "remainder", "analysis", "middle"}
    require(set(views) == methods | {"linear", "square", "double", "random", "chain",
                                     "open", "asl", "rehash"}, "incomplete hash functions")
    markers = dict(RANGE="return -1", PROBE="T.head[a]", EMPTY="return -1",
                   WRITE="T.head[vacant] = turn", HIT="keys[j] == key", TOMB="vacant < 0",
                   MARK="T.head[a] = Deleted", UNLINK="prev == -1", OLD="T.cost[i]",
                   NEW="prepare()", MIGRATED="accessKey(", EXHAUST="return -1",
                   COMPARE="keys[j] == key", END="return -1", LINK="T.head[h] = turn")
    found = set()
    for name, view in views.items():
        for lang in ("code", "cpp"):
            code = view[lang]
            require(not re.search(r"TRACE|#include|main\(", code), f"non-core code in {name}")
            if name in methods:
                require("return " in code.splitlines()[-2], f"{name} hash return line")
            for tag, line in view["events"].values():
                found.add(tag)
                require(markers[tag] in code.splitlines()[line-1], f"{name} {lang} {tag}")
    require(found == set(markers), "incomplete hash events")
    print("OK: hash methods, collision policies, ASL and paired code views")


def check_multiway(page, markup):
    for control in ("btreeLink", "bplusLink", "multiOrder", "multiSvg",
                    "rbBuild", "rbLookup", "rbDelete", "rbDeletePhase"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    require(markup.selects.get("multiOrder"), "check accessible tree order select")
    binary = re.search(r'^const multiBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\0asm\1\0\0\0"),
            "missing offline B / B+ module")
    embedded = re.search(r"^const multiCodes=(.+);$", page, re.M)
    views = multiway_views()
    require(embedded and json.loads(embedded[1]) == views, "run scripts/build_multiway.py")
    expected = dict(ENTER="i = 0", LOWER=">= low", UPPER="> high", BEYOND="return 0",
                    STOP="return n", ACCEPT="matches[n++]", FOLLOW="p = p->next",
                    ARRIVE="p = p->next", FINISH="return n", VISIT="int i", CMP="if (key <=", HIT="return p", DOWN="p = p->child",
                    MISS="return ", DUP="return;", ADD="Put(", FULL="int ", SPLIT="Put(",
                    NEXT="while (!r->leaf)", REMOVE="Erase(p", SHORT="r = j",
                    LEFT="--l->n", RIGHT="Erase(r", MERGE="Erase(a",
                    SHRINK="root->parent", INDEX="p->key[i] = max")
    seen = set()
    for name, view in views.items():
        for lang in ("code", "cpp"):
            code = view[lang]
            require(not re.search(r"TRACE|#include|main\(", code), f"non-core code in {name}")
            for tag, line in view["events"].values():
                seen.add(tag)
                marker = expected[tag]
                if tag == "LEFT" and name == "plusDelete":
                    marker = "Erase(l, k)"
                require(marker in code.splitlines()[line-1], f"{name} {lang} {tag}")
    require(seen == set(expected), "incomplete B / B+ events")
    print("OK: B / B+ offline WebAssembly and paired code views")


def check_search(page, markup):
    for control in ("linearLink", "blockLink", "binaryLink", "bstLink", "avlLink",
                    "searchValues", "searchKey", "searchApply", "searchAmount", "searchSize",
                    "searchRandom", "searchArrange", "searchCells", "searchSvg",
                    "searchBuild", "searchLookup", "searchSummary", "searchDeletion", "searchDelete",
                    "searchDeleteSample", "undoDelete", "clearDelete", "decisionTree", "aslDetail",
                    "aslHit", "aslMiss"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    binary = re.search(r'^const searchBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\0asm\1\0\0\0"),
            "missing offline search module")
    embedded = re.search(r"^const searchCodes=(.+);$", page, re.M)
    views = search_views()
    require(embedded and json.loads(embedded[1]) == views, "run scripts/build_search.py")
    expected = dict(SENTINEL="A[0]", SCAN="A[i] !=", RESULT="return i",
                    INDEX="B[j].maxKey", PROBE="A[i] ==", HIT="return i", MISS="return 0",
                    RANGE="low = 1", MID="A[mid] ==", FOUND="return mid", LOWER="high = mid",
                    UPPER="low = mid", EMPTY="return 0", INSERT="NewNode", BUILD="key <",
                    DUP="return;", LEFT="T = q", RIGHT="T = q", BALANCE="bf = Height",
                    GAP="gapOf[high]", SPLIT="parentOf[mid]", RECHECK="bf = Height",
                    NEXTKEY="if (p->left)", SUCCESSOR="target->key =", REPLACE="T = p->right",
                    LOCATE="key <", TWO="DeleteMin(", CHILD="T = p->left", UNLINK="T = p->left",
                    NOTFOUND="return 0", VISIT="key == T->key", MATCH="return T", ABSENT="return ")
    seen = set()
    for name, view in views.items():
        for lang in ("code", "cpp"):
            code = view[lang]
            require(not re.search(r"TRACE|#include|main\(", code), f"non-core code in {name}")
            for tag, line in view["events"].values():
                seen.add(tag)
                require(expected[tag] in code.splitlines()[line-1], f"{name} {lang} {tag}")
    require(seen == set(expected), "incomplete search events")
    print("OK: five search algorithms, offline WebAssembly and nine paired code views")


def check_path_views(page, markup):
    for control in ("pathLink", "pathDijkstra", "pathFloyd", "pathStart", "pathValues",
                    "pathAmount", "pathApply", "pathRandom", "pathDirected", "pathUndirected",
                    "pathTable", "pathSvg", "pathRoute", "pathRounds", "pathDist"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    binary = re.search(r'^const pathBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\x00asm\x01\0\0\0"),
            "missing offline shortest path module")
    embedded = re.search(r"^const pathCodes=(.+);$", page, re.M)
    views = path_views()
    require(embedded and json.loads(embedded[1]) == views, "run scripts/build_mst.py")
    for name, view in views.items():
        expected = {"TEST": "int alt", "RELAX": "path["}
        if name == "floyd":
            expected.update(INIT="path[i][j]", ROUND="int k", END="return true", NEG="return false")
        else:
            expected.update(INIT="d[s] = 0", SETTLE="done[u] = true", END="}")
        require({tag for tag, _ in view["events"].values()} == set(expected), f"{name} events")
        for lang in ("code", "cpp"):
            code = view[lang]
            require(not re.search(r"TRACE|#include|main\(", code), f"non-core code in {name}")
            for tag, line in view["events"].values():
                require(expected[tag] in code.splitlines()[line-1], f"{name} {lang} {tag}")
    print("OK: Dijkstra and Floyd controls, WebAssembly and C/C++ step lines")


def check_mst(page, markup):
    for control in ("mstLink", "mstPrim", "mstKruskal", "mstStart", "mstAmount",
                    "mstValues", "mstApply", "mstRandom", "mstSvg", "mstResult",
                    "mstChosen", "mstState", "mstTotal", "mstCount"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    binary = re.search(r'^const mstBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\x00asm\x01\0\0\0"),
            "missing offline minimum spanning tree module")
    embedded = re.search(r"^const mstCodes=(.+);$", page, re.M)
    views = mst_views()
    require(embedded and json.loads(embedded[1]) == views, "run scripts/build_mst.py")
    expected = {"ROOT": "low[u] = 0", "PICK": "u = v", "ADD": "total += low",
                "UPDATE": "from[v] = u", "END": "return total", "CHECK": "Find(",
                "SKIP": "continue", "MERGE": "++k", "SORT": "sort"}
    tags = set()
    for view in views.values():
        for lang in ("code", "cpp"):
            code = view[lang]
            require(not re.search(r"TRACE|#include|main\(", code), "non-core MST code")
            for event, line in view["events"].values():
                tags.add(event)
                require(expected[event].lower() in code.splitlines()[line-1].lower(),
                        f"invalid {event} line for {lang}")
    require(tags == set(expected), "missing spanning tree event")
    print("OK: offline Prim and Kruskal controls, C and C++ event lines")


def check_graph(page, markup):
    for control in ("graphLink", "graphBFS", "graphDFS", "graphEditor", "graphStart",
                    "graphKinds", "graphUndirected", "graphDirected",
                    "graphRootCount", "graphRoots", "graphRootLinks",
                    "graphAmount", "graphValues", "graphRandom", "graphSvg", "graphTreeSvg",
                    "graphOrder", "graphBuffer", "graphTreeTitle", "graphEdgeCount"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    for control in ("graphStart", "graphRootCount"):
        require(markup.selects.get(control), f"check accessible select #{control}")
    binary = re.search(r'^const graphBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\x00asm\x01\0\0\0"),
            "expected an offline graph module")
    embedded = re.search(r"^const graphCodes=(.+);$", page, re.M)
    views = graph_views()
    require(embedded and json.loads(embedded[1]) == views,
            "stale graph views, run scripts/build_graph.py")
    for name, view in views.items():
        lines = view["code"].splitlines()
        require("TRACE" not in view["code"] and "@trace" not in view["code"],
                f"instrumentation in {name}")
        require(any("parent[" in lines[i-1] for i in view["lines"].values()),
                f"missing tree-edge event in {name}")
        for i in view["lines"].values():
            require(1 <= i <= len(lines) and lines[i-1].strip(), f"invalid line in {name}")
    print("OK: graph module, BFS/DFS controls, tree edges and C11 trace mappings")


def check_redblack(page, markup):
    for control in ("rbLink", "rbPanel", "rbEditor", "rbValues", "rbRandom", "rbAmount",
                    "rbApply", "rbOps", "rbSvg", "rbHeight", "rbNil",
                    "rbSamples", "rbInsertSample", "rbDeleteSample", "rbKey", "rbPhase",
                    "rbBuild", "rbLookup", "rbDelete", "rbDeletePhase", "rbRoute", "rbComparisons"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    nav = page.split('<nav id="searchNav"', 1)[1].split('</nav>', 1)[0]
    require('id="rbLink"' in nav, "red-black tree belongs in search navigation")
    binary = re.search(r'^const rbBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\x00asm\x01\0\0\0"),
            "expected an offline red-black module")
    embedded = re.search(r"^const rbSource=(.+);$", page, re.M)
    views = redblack_views()
    require(embedded and json.loads(embedded[1]) == views,
            "stale red-black views, run scripts/build_redblack.py")
    for fn, tag, line in views["events"].values():
        require(1 <= line <= len(views["code"][fn].splitlines()),
                f"invalid red-black source line for {tag}")
    expected = dict(locate="= root", compare="key == x->key", found="return x", miss="return NIL")
    lookup = {tag: line for fn, tag, line in views["events"].values() if fn == "find"}
    require(set(lookup) == set(expected), "missing red-black lookup steps")
    cpp = cpp_views(page)
    for code in (views["code"]["find"], cpp["rb_find"]):
        for tag, line in lookup.items():
            require(expected[tag] in code.splitlines()[line-1], f"red-black lookup line for {tag}")
    deletion = dict(right="y = z->child[1]", minimum="y = y->child[0]",
                    successor="while (y->child[0]", remove="= x;", deficit="p->child[!d]",
                    turnSibling="Rotate(p, d)", turnNear="Rotate(w, !d)", turnFar="Rotate(p, d)")
    seen = set()
    for fn, tag, line in views["events"].values():
        if tag in deletion:
            seen.add(tag)
            for code in (views["code"][fn], cpp["rb_" + fn]):
                require(deletion[tag] in code.splitlines()[line-1], f"red-black deletion line for {tag}")
    require(seen == set(deletion), "missing red-black deletion steps")
    for source in views["code"].values():
        require(not re.search(r"include|TRACE|main\(", source), "expected only core C11")
    print("OK: red-black module, controls and C11 trace mappings")


def check_tree_page(page, markup):
    """树实验：内嵌模块、四段教学源码与三序互推入口。"""
    for control in ("treeLab", "treeValues", "treeSvg", "treeRecords", "treeSource",
                    "treeBuildSvg", "treeNav", "treeLink", "treeSpeed", "treeSeek",
                    "treeZoom", "treeProgress", "treeQueue", "useRebuilt", "treeWarning",
                    "treeAmount", "treeInc", "treeDec", "treeRandom", "rebuildAmount",
                    "rebuildInc", "rebuildDec", "rebuildRandom", "rebuildAnswer",
                    "givenParts", "inParts", "rebuildEnd", "treeLesson", "treeWidthBar",
                    "treeWidth", "treeNarrow", "treeWiden", "treeFit", "treeWidthText"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    for control in ("storageLink", "storagePanel", "storageModes", "storageValues",
                    "storageSvg", "storageTable", "storageAmount", "storageRandom", "storageLegend"):
        require(markup.ids.count(control) == 1, f"missing or duplicate #{control}")
    require("storageEnd" not in markup.ids, "storage uses the final step to show results")
    for prefix in ("tree", "rebuild", "storage"):
        max_height = "62" if prefix == "storage" else "6"
        for suffix in ("MaxLevels", "ClearLevels", "DepthHint"):
            require(markup.ids.count(prefix + suffix) == 1, f"missing {prefix}{suffix}")
        limit = markup.inputs[prefix + "MaxLevels"]
        require((limit.get("type"), limit.get("min"), limit.get("max"), limit.get("step"))
                == ("number", "1", max_height, "1") and not limit.get("value")
                and "required" not in limit and limit.get("aria-describedby") == prefix + "DepthHint",
                f"{prefix} needs an optional, initially empty 1–{max_height} level limit")
    width = markup.inputs["treeWidth"]
    require(width.get("type") == "range" and width.get("value") == "100"
            and int(width["min"]) < 100 < int(width["max"]),
            "expected a tree width slider with 100% default")
    amount = markup.inputs["treeAmount"]
    require((amount.get("type"), amount.get("min"), amount.get("max")) == ("number", "1", "62"),
            "expected 1–62 distinct labels")
    require(markup.inputs["treeValues"].get("value") == "A, B, C, #, D, #, E",
            "expected comma-separated tree sample")
    block = re.search(r"^const treeBinary=\"([A-Za-z0-9+/=]+)\";$", page, re.M)
    require(block, "missing embedded tree module")
    wasm = base64.b64decode(block[1], validate=True)
    require(wasm.startswith(b"\x00asm\x01\x00\x00\x00"), "tree WebAssembly header")
    require(len(wasm) < 8192, "tree module unexpectedly large")
    sources = re.search(r"^const treeCodes=(.+);$", page, re.M)
    require(sources, "missing tree code views")
    views = json.loads(sources[1])
    for key, name in (("pre", "PreOrder"), ("in", "InOrder"), ("post", "PostOrder"),
                      ("level", "LevelOrder")):
        core = views.get(key, "")
        require(core.startswith(f"void {name}(") and core.endswith("}")
                and "#include" not in core and "main(" not in core,
                f"expected only the {name} core function")
    require("rebuildFrom" in page and "renderRebuild" in page, "missing rebuild helpers")
    for mode, code in rebuild_sources(page).items():
        require(code.startswith("BiTree Build(") and "main(" not in code and "#include" not in code,
                f"expected only the {mode} reconstruction function")
    print("OK: tree module, four traversal sources, rebuild entry")
    binary = re.search(r'^const storageBinary="([A-Za-z0-9+/=]+)";$', page, re.M)
    require(binary and base64.b64decode(binary[1], validate=True).startswith(b"\x00asm\x01\0\0\0"),
            "expected an offline storage module")
    sources = re.search(r"^const storageCodes=(.+);$", page, re.M)
    require(sources and json.loads(sources[1]) == storage_views(),
            "storage code or trace lines stale, run scripts/build_storage.py")
    for key, view in storage_views().items():
        require(f'data-storage="{key}"' in page and view["lines"], f"missing {key} mode")
        require(not re.search(r'include|TRACE|main\(', view["code"]), "expected only core C")
        require(all("=" in view["code"].splitlines()[line - 1] for line in view["lines"].values()),
                f"trace should highlight an assignment in {key}")
    print("OK: storage module, three C11 views and trace line mappings")


def rebuild_sources(page):
    block = re.search(r"^const rebuildCodes=(.+);$", page, re.M)
    require(block, "missing reconstruction samples")
    sources = json.loads(block[1])
    require(set(sources) == {"pre", "post"}, "expected both reconstruction directions")
    return sources


def check_native(engines):
    with tempfile.TemporaryDirectory() as folder:
        for lang, tool, standard in (("c", "clang", "c11"), ("cpp", "clang++", "c++17")):
            require(shutil.which(tool), f"{tool} is required by --native")
            out = Path(folder) / "demo"

            def run(program):
                subprocess.run([tool, "-std=" + standard, "-Wall", "-Wextra", "-Werror",
                                "-pedantic", str(program), "-o", str(out)], check=True)
                return subprocess.check_output([str(out)], text=True, timeout=5).splitlines()

            for row in run(ROOT / f"practice.{lang}"):
                print(standard, row)
            for row in run(ROOT / f"hash_table.{lang}"):
                print(standard, row)
            for row in run(ROOT / f"multiway.{lang}"):
                print(standard, row)
            for row in run(ROOT / f"search.{lang}"):
                print(standard, row)
            check_sort_cases(folder, lang, engines[lang], run)
            rows = run(ROOT / f"sort-algorithms.{lang}")
            require(len(rows) == len(VARIANTS), f"{lang} bundle output")
            textbook = [49, 38, 65, 97, 76, 13, 27, 49]
            examples = dict.fromkeys(("BubbleSort", "BubbleSortRightToLeft", "QuickSort",
                                      "SelectSort", "SelectSortMax", "InsertSort", "BinaryInsertSort"), textbook)
            examples["MergeSort"] = textbook[:-1]
            examples["RadixSort"] = examples["RadixSortMSD"] = [278, 109, 63, 930, 589, 184, 505, 269, 8, 83]
            examples["CountingSort"] = [2, 4, 3, 0, 2, 3]
            examples["ShellSort"] = textbook + [55, 4]
            examples["HeapSort"] = [53, 17, 78, 9, 45, 65, 87, 32]
            for row in rows:
                name, *values = row.split()
                expected = sorted(examples.get(name, SAMPLE), reverse=name == "MinHeapSort")
                require(list(map(float, values)) == expected, f"{lang}/{name} incorrect sample output")
            for key, template in engines[lang]["code"].items():
                file = Path(folder) / f"{key}.{lang}"
                values = INTEGER_CUSTOM if key in engines[lang]["distribution"]["ids"] else CUSTOM
                file.write_text(template.replace("INPUT", ", ".join(map(str, values))))
                result = run(file)
                require(len(result) == 1 and list(map(float, result[0].split())) == sorted(values, reverse=key == "minHeapSort"),
                        f"{lang}/{key} incorrect custom output")
            print(f"OK: {standard} bundle and {len(VARIANTS)} standalone programs")
        tree = subprocess.run(["clang", "-std=c11", "-Wall", "-Wextra", "-Werror",
                               "-pedantic", str(ROOT / "tree-algorithms.c"), "-o",
                               str(Path(folder) / "tree")], check=True)
        output = subprocess.check_output([str(Path(folder) / "tree")], text=True, timeout=5)
        for line in ("PreOrder   ABDCE", "InOrder    BDACE", "PostOrder  DBECA",
                     "LevelOrder ABCDE", "PreOrder   ABDECFG", "InOrder    DBEAFCG",
                     "PostOrder  DEBFGCA", "LevelOrder ABCDEFG"):
            require(line in output, f"tree sample output missing {line!r}")
        print("OK: c11 tree traversal samples")
        storage = Path(folder) / "storage"
        compiler = ["clang", "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic"]
        subprocess.run(compiler + [str(ROOT / "tree-storage.c"), "-o", str(storage)], check=True)
        subprocess.run([str(storage)], check=True, timeout=5)
        for view in storage_views().values():
            source = "#include <stddef.h>\n" + view["types"] + "\n" + view["code"] + "\n"
            subprocess.run(compiler + ["-x", "c", "-fsyntax-only", "-"], input=source,
                           text=True, check=True)
        print("OK: three storage functions with their displayed types")
        check_forests(folder)
        check_paths(folder)
        graph = Path(folder) / "graph"
        subprocess.run(compiler + [str(ROOT / "graph-traversal.c"), "-o", str(graph)], check=True)
        subprocess.run([str(graph)], check=True, timeout=10)
        cpp = Path(folder) / "tree-graph-cpp"
        subprocess.run(["clang++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-pedantic",
                        str(ROOT / "tree-graph-algorithms.cpp"), "-o", str(cpp)], check=True)
        subprocess.run([str(cpp)], check=True, timeout=10)
        rb = Path(folder) / "red-black"
        subprocess.run(compiler + [str(ROOT / "red-black-tree.c"), "-o", str(rb)], check=True)
        subprocess.run([str(rb)], check=True, timeout=10)
        page = (ROOT / "index.html").read_text()
        views = json.loads(re.search(r"^const treeCodes=(.+);$", page, re.M)[1])
        # Supply the helpers deliberately omitted from the core-function view.
        helpers = """#include <stdio.h>
typedef struct Node { char data; struct Node *lchild, *rchild; } Node, *BiTree;
static Node nodes[64];
static int used;
static BiTree NewNode(char value) {
    nodes[used].data = value;
    return &nodes[used++];
}
static void visit(BiTree t) { putchar(t->data); }
"""
        for mode, code in rebuild_sources(page).items():
            target, name = ("post", "PostOrder") if mode == "pre" else ("pre", "PreOrder")
            examples = [("ABDCE", "BDACE", "DBECA"), ("ABC", "ABC", "CBA"),
                        ("X", "X", "X"), ("ABDECFG", "DBEAFCG", "DEBFGCA")]
            calls, results = [], []
            for pre, mid, post in examples:
                given, answer = (pre, post) if mode == "pre" else (post, pre)
                calls.append(f'    {name}(Build("{given}", "{mid}", {len(mid)})); puts("");')
                results.append(answer)
            program = Path(folder) / f"rebuild_{mode}.c"
            program.write_text("\n".join([helpers, code, views[target], "int main(void) {",
                                          *calls, "    return 0;", "}", ""]))
            subprocess.run(["clang", "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic",
                            str(program), "-o", str(out)], check=True)
            actual = subprocess.check_output([str(out)], text=True, timeout=5).splitlines()
            require(actual == results, f"wrong reconstruction output for {mode}")
        print("OK: both C11 reconstruction functions and target traversals")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--native", action="store_true", help="compile and run local C/C++ sources")
    args = parser.parse_args()
    check_docs()
    programs = check_page()
    if args.native:
        check_native(programs)
