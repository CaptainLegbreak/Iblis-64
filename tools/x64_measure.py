#!/usr/bin/env python3
"""Compile every game source file for x64 and count what the compiler reports, by module and by kind.

    python3 tools/x64_measure.py --cl PATH_TO_X64_CL [--jobs N] [--out report.json] [--files a.cpp,b.cpp]
                                 [--define NAME=VALUE ...]

The options are Iblis-Engine's (MSVC 2005 compatibility, /W1, the runtime2005.h forced include) without
/arch:IA32, which x64 doesn't have. Each file is compiled on its own (/c) to a scratch object; nothing is linked.
Warnings that matter for 64-bit are counted too: pointer truncation (C4311, C4302), int-to-pointer of a different
size (C4312), and the warning cl gives for inline assembly on x64 (C4235).
"""
import argparse, collections, concurrent.futures, json, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OPTIONS = ["/nologo", "/c", "/permissive", "/Zc:threadSafeInit-", "/Zc:sizedDealloc-", "/Zc:wchar_t",
           "/Zc:forScope", "/W1", "/bigobj", "/w14311", "/w14312", "/w14302",
           "/FI" + os.path.join("Source", "Runtime", "runtime2005.h"),
           "/D_CRT_SECURE_NO_WARNINGS", "/D_CRT_NONSTDC_NO_DEPRECATE"]
KINDS = {"C4235": "inline assembly", "C4311": "pointer truncated to int", "C4302": "pointer truncated to int",
         "C4312": "int widened to pointer", "C2440": "conversion refused", "C2664": "argument conversion refused",
         "C2059": "syntax (often __asm)", "C3861": "identifier not found", "C2065": "undeclared identifier"}
LINE = re.compile(r"^(?P<file>.+?)\((?P<line>\d+)\)\s*:\s*(?P<sev>error|warning|fatal error)\s+(?P<code>C\d+)\s*:\s*(?P<text>.*)$")

def compile_one(cl, src, scratch):
    module = src.split(os.sep)[1]
    inc = ["/I" + os.path.join("Source", module), "/I" + os.path.join("Source", "Include"), "/I."]
    obj = os.path.join(scratch, re.sub(r"[\\/]", "_", src) + ".obj")
    env = dict(os.environ, WINEDEBUG="-all")
    env.pop("TMPDIR", None)
    r = subprocess.run([cl] + OPTIONS + inc + ["/Fo" + obj, src], cwd=ROOT, env=env, capture_output=True,
                       text=True, errors="replace")
    diags = []
    for line in (r.stdout + r.stderr).splitlines():
        m = LINE.match(line.strip())
        if m:
            f = m.group("file").replace("\\", "/")
            f = f[2:] if f[:2].upper() == "Z:" else f
            f = os.path.relpath(f, ROOT) if f.startswith(ROOT + "/") else f
            diags.append({"file": f,
                          "line": int(m.group("line")), "sev": m.group("sev"), "code": m.group("code"),
                          "text": m.group("text")[:200]})
    return src, module, r.returncode, diags

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cl", required=True)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="x64_report.json")
    ap.add_argument("--files")
    ap.add_argument("--root", help="the tree to compile (default: this repository; tools/x64_apply.py builds x64/tree)")
    ap.add_argument("--define", action="append", default=[], help="an extra /D, e.g. D2_SIZE_T=\"unsigned __int64\"")
    a = ap.parse_args()
    global ROOT
    if a.root:
        ROOT = os.path.abspath(a.root)
    if a.files:
        files = a.files.split(",")
    else:
        files = sorted(os.path.relpath(os.path.join(d, f), ROOT) for d, _, fs in os.walk(os.path.join(ROOT, "Source"))
                       for f in fs if f.lower().endswith((".cpp", ".c")))
    OPTIONS.extend("/D" + d for d in a.define)
    scratch = tempfile.mkdtemp(prefix="x64obj")
    results = []
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for i, res in enumerate(ex.map(lambda s: compile_one(a.cl, s, scratch), files)):
            results.append(res)
            if i % 50 == 0:
                print(f"{i}/{len(files)}", file=sys.stderr, flush=True)
    per_module = collections.defaultdict(lambda: {"files": 0, "failed": 0, "codes": collections.Counter()})
    total = collections.Counter()
    failed_files = []
    for src, module, rc, diags in results:
        pm = per_module[module]
        pm["files"] += 1
        if rc != 0:
            pm["failed"] += 1
            failed_files.append(src)
        for d in diags:
            if d["sev"] != "warning" or d["code"] in KINDS:
                pm["codes"][d["code"]] += 1
                total[d["code"]] += 1
    # Diagnostics raised in a header are counted once per (file, line, code), however many sources include it.
    sites = collections.Counter()
    for src, _, _, diags in results:
        for d in diags:
            if d["sev"] != "warning" or d["code"] in KINDS:
                sites[(d["file"], d["line"], d["code"])] += 1
    by_file = collections.defaultdict(collections.Counter)
    for (f, _, code), _n in sites.items():
        by_file[f][code] += 1
    stopped = [src for src, _, _, diags in results if any(d["code"] == "C1003" for d in diags)]
    report = {"files": len(results), "stopped_at_100_errors": len(stopped),
              "distinct_sites": dict(collections.Counter(code for (_, _, code) in sites).most_common()),
              "sites_by_file": {f: dict(c.most_common()) for f, c in sorted(by_file.items(), key=lambda kv: -sum(kv[1].values()))}, "failed": len(failed_files), "total": dict(total.most_common()),
              "kinds": KINDS,
              "modules": {m: {"files": v["files"], "failed": v["failed"], "codes": dict(v["codes"].most_common())}
                          for m, v in sorted(per_module.items())},
              "failed_files": failed_files,
              "diagnostics": {src: diags for src, _, _, diags in results if diags}}
    json.dump(report, open(a.out, "w"), indent=1)
    print(f"{len(results)} files, {len(failed_files)} failed, {len(stopped)} stopped at 100 errors")
    print("distinct sites:", dict(collections.Counter(code for (_, _, code) in sites).most_common(15)))
    print("top files:", [(f, sum(c.values())) for f, c in sorted(by_file.items(), key=lambda kv: -sum(kv[1].values()))[:12]])

main()
