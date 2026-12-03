#!/usr/bin/env python3
"""Finds memory clears, copies and allocations whose size is 1.14d's 32-bit size of what they cover (docs/X86_SIZES.md).

    python3 tools/x86_sizes.py [BUILD_DIR] [-j N] [--only SUBSTRING]

Parses every x64 translation unit with libclang twice, as x86 (i686-pc-windows-msvc) and as x64
(x86_64-pc-windows-msvc), using the build's own include paths and defines from BUILD_DIR/build.ninja
(default build/). For each call to memset/memcpy/memmove and to an allocator with a constant size it reports where:

- the size is the x86 size of the pointed-to type and not its x64 size (`memset(pUnit, 0, 0xF4)`);
- the destination is a member (`&p->fSaved`) and the bytes from it cover a different set of members on x64 than on
  x86 (`memset(&pNew->fSaved, 0, 5 * sizeof(int))`: fSaved and four roots on x86, fSaved and two and a half on x64);
- an allocation's size is the x86 size of the type its result is cast to or stored as, and not its x64 size.

Needs `pip install libclang`. Exit status 1 if there are findings not listed in tools/x86_sizes_known.txt (file:line
per line, with a note: ones checked and left as they are).
"""
import os, re, sys, shlex
from multiprocessing import Pool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ALLOC = re.compile(r'(Alloc|alloc)')
COPY = {'memset', 'memcpy', 'memmove'}


def units(build):
    text = open(os.path.join(build, 'build.ninja')).read()
    out = []
    for m in re.finditer(r'^build \S+\.obj: CXX_COMPILER\S* (\S+\.(?:cpp|CPP|c))[^\n]*\n((?:  [^\n]*\n)*)', text, re.M):
        src, body = m.group(1), m.group(2)
        var = dict(re.findall(r'^  (\w+) = (.*)$', body, re.M))
        args = []
        for d in shlex.split(var.get('DEFINES', '')):
            args.append(d)
        for i in shlex.split(var.get('INCLUDES', '')):
            args.append(i)
        for f in var.get('FLAGS', '').split():
            if f.startswith('/FI'):
                args += ['-include', f[3:]]
            elif f.startswith('/D'):
                args.append('-D' + f[2:])
        out.append((src, args))
    return out


def scan(job):
    src, args = job
    import clang.cindex as ci
    res = {}
    for target in ('i686-pc-windows-msvc', 'x86_64-pc-windows-msvc'):
        idx = ci.Index.create()
        a = ['-x', 'c++', '-target', target, '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=14.00',
             '-fdelayed-template-parsing', '-w', '-std=c++17', '-Wno-everything'] + args
        if target.startswith('i686'):
            a = [x for x in a if not x.startswith(('-DD2_INTPTR', '-DD2_LONGPTR', '-DD2_SIZE_T', '-DD2_UINTPTR', '-DD2_ULONGPTR'))]
            a += ['-DD2_INTPTR=int', '-DD2_LONGPTR=long', '-DD2_SIZE_T=unsigned int', '-DD2_UINTPTR=unsigned int', '-DD2_ULONGPTR=unsigned long']
        try:
            tu = idx.parse(src, args=a, options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES * 0)
        except Exception as e:
            return src, None, str(e)
        res[target] = collect(tu, src, target.startswith('x86_64'))
    return src, res, None


def const_value(cur):
    """The value of an integer constant expression, or None."""
    import clang.cindex as ci
    k = cur.kind
    if k == ci.CursorKind.INTEGER_LITERAL:
        t = ''.join(x.spelling for x in cur.get_tokens())
        try:
            return int(t.rstrip('uUlL'), 0)
        except ValueError:
            return None
    if k in (ci.CursorKind.UNEXPOSED_EXPR, ci.CursorKind.PAREN_EXPR, ci.CursorKind.CSTYLE_CAST_EXPR, ci.CursorKind.CXX_FUNCTIONAL_CAST_EXPR, ci.CursorKind.CXX_STATIC_CAST_EXPR):
        ch = list(cur.get_children())
        return const_value(ch[-1]) if ch else None
    if k == ci.CursorKind.CXX_UNARY_EXPR:   # sizeof(T)
        toks = [x.spelling for x in cur.get_tokens()]
        if toks and toks[0] == 'sizeof':
            ch = list(cur.get_children())
            t = ch[0].type if ch else None
            # sizeof(type): no child expression; libclang gives the type through the tokens only, so skip
            return None
    if k == ci.CursorKind.BINARY_OPERATOR:
        ch = list(cur.get_children())
        if len(ch) == 2:
            l, r = const_value(ch[0]), const_value(ch[1])
            toks = [x.spelling for x in cur.get_tokens()]
            op = None
            lt = len(list(ch[0].get_tokens()))
            if lt < len(toks):
                op = toks[lt]
            if l is not None and r is not None and op in ('*', '+', '-', '<<'):
                return {'*': l * r, '+': l + r, '-': l - r, '<<': l << r}[op]
    return None


def has_literal(cur):
    import clang.cindex as ci
    if cur.kind == ci.CursorKind.INTEGER_LITERAL:
        return True
    return any(has_literal(c) for c in cur.get_children())


def strip(cur):
    import clang.cindex as ci
    while cur.kind in (ci.CursorKind.UNEXPOSED_EXPR, ci.CursorKind.PAREN_EXPR, ci.CursorKind.CSTYLE_CAST_EXPR, ci.CursorKind.CXX_STATIC_CAST_EXPR, ci.CursorKind.CXX_REINTERPRET_CAST_EXPR):
        ch = list(cur.get_children())
        if not ch:
            break
        cur = ch[-1]
    return cur


def collect(tu, src, tu_is_x64):
    import clang.cindex as ci
    found = []

    def fields_of(t):
        t = t.get_canonical()
        decl = t.get_declaration()
        out = []
        for f in decl.get_children():
            if f.kind == ci.CursorKind.FIELD_DECL:
                off = decl.type.get_offset(f.spelling) if f.spelling else -1
                out.append((f.spelling, off // 8 if off >= 0 else -1, f.type.get_size()))
        return out

    def visit(cur, parent):
        if cur.kind == ci.CursorKind.CALL_EXPR and cur.location.file and os.path.realpath(cur.location.file.name) == os.path.realpath(src):
            name = cur.spelling
            args = list(cur.get_arguments())
            if name in COPY and len(args) == 3 and has_literal(args[2]):
                size = evaluate_size(args[2])
                if size is not None:
                    dest = strip(args[0])
                    rec = {'line': cur.location.line, 'call': name, 'size': size, 'text': text_of(cur)}
                    if dest.kind == ci.CursorKind.UNARY_OPERATOR and list(dest.get_tokens())[0].spelling == '&':
                        m = strip(list(dest.get_children())[0])
                        if m.kind == ci.CursorKind.MEMBER_REF_EXPR:
                            base = list(m.get_children())
                            bt = base[0].type if base else None
                            if bt is not None:
                                if bt.kind == ci.TypeKind.POINTER:
                                    bt = bt.get_pointee()
                                fl = fields_of(bt)
                                off = None
                                for fn, fo, fs in fl:
                                    if fn == m.spelling:
                                        off = fo
                                if off is not None and off >= 0:
                                    rec['member'] = m.spelling
                                    rec['covered'] = [fn for fn, fo, fs in fl if fo >= off and fo < off + size]
                                    rec['partial'] = any(fo < off + size < fo + fs for fn, fo, fs in fl if fo >= off)
                                    rec['msize'] = m.type.get_size()
                                    found.append(rec)
                                    return
                    t = dest.type
                    if t.kind in (ci.TypeKind.POINTER,):
                        pt = t.get_pointee().get_canonical()
                        if pt.kind in (ci.TypeKind.RECORD, ci.TypeKind.ELABORATED, ci.TypeKind.CONSTANTARRAY) and pt.get_size() > 0:
                            rec['type'] = pt.spelling
                            rec['tsize'] = pt.get_size()
                            found.append(rec)
                    elif t.kind == ci.TypeKind.CONSTANTARRAY:
                        rec['type'] = t.spelling
                        rec['tsize'] = t.get_size()
                        found.append(rec)
            elif ALLOC.search(name) and args:
                for a in args:
                    v = evaluate_size(a) if has_literal(a) else None
                    if v is not None and v >= 8:
                        target = None
                        if parent is not None and parent.kind in (ci.CursorKind.CSTYLE_CAST_EXPR, ci.CursorKind.CXX_STATIC_CAST_EXPR, ci.CursorKind.CXX_REINTERPRET_CAST_EXPR, ci.CursorKind.VAR_DECL, ci.CursorKind.BINARY_OPERATOR):
                            target = parent.type if parent.kind != ci.CursorKind.BINARY_OPERATOR else list(parent.get_children())[0].type
                        if target is not None and target.kind == ci.TypeKind.POINTER:
                            pt = target.get_pointee().get_canonical()
                            if pt.get_size() > 0:
                                found.append({'line': cur.location.line, 'call': name, 'size': v, 'type': pt.spelling, 'tsize': pt.get_size(), 'text': text_of(cur), 'alloc': 1})
                        break
        nxt = cur if cur.kind in (ci.CursorKind.CSTYLE_CAST_EXPR, ci.CursorKind.CXX_STATIC_CAST_EXPR, ci.CursorKind.CXX_REINTERPRET_CAST_EXPR, ci.CursorKind.VAR_DECL, ci.CursorKind.BINARY_OPERATOR) else (parent if cur.kind in (ci.CursorKind.UNEXPOSED_EXPR, ci.CursorKind.PAREN_EXPR) else None)
        for c in cur.get_children():
            visit(c, nxt)

    def text_of(cur):
        return ' '.join(t.spelling for t in cur.get_tokens())[:160]

    def evaluate_size(cur):
        # integer constant expressions with sizeof: evaluated by the tokens with this TU's sizes
        toks = [t.spelling for t in cur.get_tokens()]
        expr = ' '.join(toks)
        if 'D2_X86_SIZE' in expr:
            return None   # already written for both builds
        def sz(m):
            name = m.group(1).strip()
            basic = {'int': 4, 'unsigned int': 4, 'unsigned': 4, 'DWORD': 4, 'long': 4, 'unsigned long': 4, 'short': 2,
                     'unsigned short': 2, 'char': 1, 'unsigned char': 1, 'BYTE': 1, 'WORD': 2, 'float': 4, 'BOOL': 4}
            if name in basic:
                return str(basic[name])
            if name.endswith('*'):
                return '8' if tu_is_x64 else '4'
            raise ValueError
        try:
            e = re.sub(r'sizeof\s*\(\s*([^()]*?)\s*\)', sz, expr)
            if not re.fullmatch(r'[0-9a-fA-FxXuUlL+\-*/() ]+', e):
                return None
            e = re.sub(r'(?<=[0-9a-fA-F])[uUlL]+', '', e)
            return int(eval(e))
        except Exception:
            return None

    visit(tu.cursor, None)
    return found


def main():
    args = sys.argv[1:]
    build = os.path.join(ROOT, 'build')
    jobs = os.cpu_count() or 4
    only = None
    i = 0
    rest = []
    while i < len(args):
        if args[i] == '-j':
            jobs = int(args[i + 1]); i += 2
        elif args[i] == '--only':
            only = args[i + 1]; i += 2
        else:
            rest.append(args[i]); i += 1
    if rest:
        build = rest[0]
    us = units(build)
    if only:
        us = [u for u in us if only in u[0]]
    known = set()
    kp = os.path.join(ROOT, 'tools/x86_sizes_known.txt')
    if os.path.exists(kp):
        for l in open(kp):
            l = l.split('#')[0].strip()
            if l:
                known.add(l.split()[0])
    findings = []
    with Pool(jobs) as p:
        for src, res, err in p.imap_unordered(scan, us):
            if err:
                print('error', src, err)
                continue
            x86 = {(r['line'], r['call']): r for r in res['i686-pc-windows-msvc']}
            for r in res['x86_64-pc-windows-msvc']:
                q = x86.get((r['line'], r['call']))
                if not q:
                    continue
                rel = os.path.relpath(src, os.path.join(ROOT, 'x64/tree/Source'))
                why = None
                if 'member' in r and 'member' in q:
                    if r['covered'] != q['covered'] or (r['partial'] and not q['partial']):
                        why = 'from %s: x86 covers %s, x64 covers %s%s' % (r['member'], q['covered'], r['covered'], ' (and part of the next)' if r['partial'] else '')
                elif 'tsize' in r and 'tsize' in q:
                    if q['size'] == q['tsize'] and r['size'] != r['tsize']:
                        why = '%s is %d bytes on x86 and %d on x64; the size is %d' % (r['type'], q['tsize'], r['tsize'], r['size'])
                if why:
                    findings.append(('%s:%d' % (rel, r['line']), r['call'], why, r['text']))
    new = 0
    for loc, call, why, text in sorted(findings):
        mark = 'known' if loc in known else 'NEW'
        new += mark == 'NEW'
        print('%s  %s  [%s]\n    %s\n    %s' % (loc, call, mark, why, text))
    print('%d findings, %d not in tools/x86_sizes_known.txt' % (len(findings), new))
    sys.exit(1 if new else 0)


if __name__ == '__main__':
    main()
