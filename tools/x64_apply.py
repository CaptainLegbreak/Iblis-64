#!/usr/bin/env python3
"""Build the 64-bit source tree: Source/ (Iblis Codex's reconstruction, untouched) plus the patch layer.

    python3 tools/x64_apply.py [--out x64/tree]          copy Source/ to OUT/Source and apply x64/patches/*.patch
    python3 tools/x64_apply.py --refresh NAME [--out ..]  rewrite x64/patches/NAME from OUT, against the tree the
                                                         patches before it give (to keep an edit made in OUT)

Iblis Codex stays strictly the 1.14d source reconstruction (the owner's ruling). Everything the 64-bit port needs
in the game source (pointer width, the layout checks, the inline assembly, size_t, ...) lives here as ordered
patches, applied after each sync. A patch that no longer applies after a sync is fixed here, never in Source/.
The tree OUT is build output: it is never committed (.gitignore).
"""
import os, sys, shutil, subprocess, glob, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATCHES = os.path.join(ROOT, "x64", "patches")


def series():
    return sorted(glob.glob(os.path.join(PATCHES, "*.patch")))


def apply(out, upto=None):
    if os.path.exists(out):
        shutil.rmtree(out)
    os.makedirs(out)
    shutil.copytree(os.path.join(ROOT, "Source"), os.path.join(out, "Source"))
    for p in series():
        if upto and os.path.basename(p) == upto:
            break
        r = subprocess.run(["patch", "-p1", "--forward", "--no-backup-if-mismatch", "-s", "-i", p], cwd=out,
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit("%s does not apply:\n%s%s" % (os.path.basename(p), r.stdout, r.stderr))
        print("applied", os.path.basename(p))


def main():
    a = sys.argv[1:]
    out = os.path.abspath(a[a.index("--out") + 1]) if "--out" in a else os.path.join(ROOT, "x64", "tree")
    if "--refresh" in a:
        name = a[a.index("--refresh") + 1]
        work = tempfile.mkdtemp()
        apply(os.path.join(work, "a"), upto=name)                 # the tree the patches before NAME give
        os.makedirs(os.path.join(work, "b"))
        os.symlink(os.path.join(out, "Source"), os.path.join(work, "b", "Source"))
        d = subprocess.run(["diff", "-ruN", "a/Source", "b/Source"], cwd=work, capture_output=True, text=True,
                           encoding="latin-1").stdout
        open(os.path.join(PATCHES, name), "w", encoding="latin-1", newline="").write(d)
        shutil.rmtree(work)
        print("refreshed", name, "(the patches after it may need refreshing too)")
        return
    apply(out)


if __name__ == "__main__":
    main()
