#!/usr/bin/env python3
"""List the static definitions other files reference, for tools/comdat_any.py to export.

In 1.14d some functions and globals were file-local (static) to one object, and every function that used them was
in that object. Iblis Codex splits some objects into pieces (inv.cpp, inv_0048BC10.cpp, ...) so each compiles as
1.14d's code did, and a piece refers to its object's statics by name. The byte-exact build places the pieces into
one image by address; an ordinary link sees an undefined external (link_report.py's renamed_definition) and, where
a piece keeps its own copy of the static, a second, separate variable. Removing `static` in Codex changes the
2005 compiler's code for the home file, so the link fixes it instead: the home object's static symbol is made
external ("export"), and every other object's static copy is turned into a reference to it ("drop"), so all the
pieces share one variable or function again, as 1.14d's one object did.

The home is the copy Codex places at the address (build/units.json, by name or by the address names.csv gives),
else the piece without an address suffix in its file name. Symbols no object defines locally (inlined away, or in
no object at all) are listed as comments.

usage: static_export.py BUILD_DIR LINK_REPORT_JSON CODEX_DIR >> cmake/comdat_any.txt
"""
import collections, csv, json, os, re, subprocess, sys

build, report, codex = sys.argv[1:4]
items = json.load(open(report))["items"]
wanted = {x["symbol"] for x in items if x["category"] == "renamed_definition"}
# a reference under another name than its definition's (placeholder, different_identifier): the definition, if it
# is a static, is exported too, so tools/link_aliases.py can bind the reference to it
other_ids = {x["definition"] for x in items if x["category"] in ("placeholder", "different_identifier", "renamed_definition")
             and x.get("definition") and re.match(r"^\w+$", x["definition"])}

unit_at, placed, addrs_of = {}, {}, collections.defaultdict(set)
for u in json.load(open(os.path.join(codex, "build", "units.json")))["units"]:
    for f in u["functions"]:
        unit_at[int(f["va"], 16)] = u["file"]
        if f.get("name"):
            placed.setdefault(f["name"], u["file"])
for row in csv.DictReader(open(os.path.join(codex, "names.csv"))):
    for k in ("name", "alias"):
        if row.get(k):
            addrs_of[row[k]].add(int(row["address"], 16))

local = collections.defaultdict(list)                # symbol -> sources whose object defines it locally
for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
    objs = [os.path.join(dp, f) for f in fs if f.endswith(".obj")]
    if not objs:
        continue
    out = subprocess.run(["llvm-nm", "--defined-only"] + objs, capture_output=True, text=True, errors="replace").stdout
    cur = None
    if len(objs) == 1:                               # llvm-nm names the file only when given several
        cur = objs[0].replace(os.sep, "/")
        cur = cur.split(".dir/", 1)[1][:-4] if ".dir/" in cur else cur
        cur = cur[len("x64/tree/"):] if cur.startswith("x64/tree/") else cur
    for line in out.splitlines():
        if line.endswith(":") and line.startswith("/"):
            cur = line[:-1].replace(os.sep, "/")
            cur = cur.split(".dir/", 1)[1][:-4] if ".dir/" in cur else cur
            cur = cur[len("x64/tree/"):] if cur.startswith("x64/tree/") else cur
            continue
        w = line.split()
        if cur and len(w) == 3 and w[1] in "tdbr":
            m = re.match(r"^\?(\w+)@@[23Y]", w[2]) or re.match(r"^_?(\w+)$", w[2])
            if w[2] in wanted or (m and m.group(1) in other_ids):
                local[w[2]].append(cur)


def plain(sym):
    m = re.match(r"^\?([A-Za-z_]\w*)@", sym)
    return m.group(1) if m else sym.lstrip("_").split("@")[0]


for sym in sorted(set(local) | wanted):
    srcs = sorted(set(local.get(sym, ())))
    if not srcs:
        print("# no local definition: %s" % sym)
        continue
    home = placed.get(sym) if placed.get(sym) in srcs else None
    if home is None:
        homes = {unit_at[a] for a in addrs_of.get(plain(sym), ()) if a in unit_at} & set(srcs)
        home = homes.pop() if len(homes) == 1 else None
    if home is None:
        home = sorted(srcs, key=lambda s: (bool(re.search(r"_[0-9A-F]{8}\.\w+$", s)), s))[0]
    print("export %s %s" % (home, sym))
    for s in srcs:
        if s != home:
            print("drop %s %s" % (s, sym))
