"""Embed the C++17 teaching functions. Each pair uses the same step line numbers."""
import json
from pathlib import Path
import re

from build_graph import graph_views
from build_redblack import redblack_views
from build_storage import storage_views

ROOT = Path(__file__).resolve().parents[1]


def cpp_views(page):
    source = (ROOT / "tree-graph-algorithms.cpp").read_text()
    views = dict(re.findall(r"^// @core (\w+)\n(.*?)\n// @end$", source, re.M | re.S))

    def read(key):
        return json.loads(re.search(rf"^const {key}=(.+);$", page, re.M)[1])

    c = read("treeCodes")
    c.update({"build_" + k: v for k, v in read("rebuildCodes").items()})
    c.update({"rb_" + k: v for k, v in redblack_views()["code"].items()})
    for group in (graph_views(), storage_views()):
        c.update({k: v["code"] for k, v in group.items()})
    if c.keys() != views.keys():
        raise ValueError(f"unpaired functions: {c.keys() ^ views.keys()}")
    for key, code in views.items():
        if len(c[key].splitlines()) != len(code.splitlines()):
            raise ValueError(f"review step alignment for {key}")
        if "#include" in code or "main(" in code or "TRACE" in code or c[key] == code:
            raise ValueError(f"expected distinct core C++ code for {key}")
    return views


if __name__ == "__main__":
    path = ROOT / "index.html"
    page = path.read_text()
    line = "const treeCpp=" + json.dumps(cpp_views(page), separators=(",", ":")) + ";"
    page, count = re.subn(r"^const treeCpp=.+;$", lambda _: line, page, flags=re.M)
    if count != 1:
        raise ValueError("missing treeCpp")
    path.write_text(page)
