# [Alien pure view (python) | 195 fns, 0 structs | 8 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return true when `av` names a freestanding target (`--target x86-64-none` / `aarch64-none` or alias).
def xa_fs_argv_freestanding_p(av):
    if (av is None):
        return None
    elif (al_equal(head(av), "--target") and pairp(tail(av))):
        td = xa_tgt_lookup(head(tail(av)))
        if (pairp(td) and al_truthy(xa_tgt_freestanding_p(td))):
            return True
        else:
            return xa_fs_argv_freestanding_p(tail(tail(av)))
    else:
        return xa_fs_argv_freestanding_p(tail(av))

# True when string `s` starts with prefix `pfx`.
# local
def xa_fs_pfx_p(s, pfx):
    n = al_len(pfx)
    return (al_bool((al_len(s) >= n)) and al_equal(al_sub(s, 0, n), pfx))

# True when string `s` ends with suffix `sfx`.
# local
def xa_fs_sfx_p(s, sfx):
    n = al_len(s)
    m = al_len(sfx)
    return (al_bool((n >= m)) and al_equal(al_sub(s, al_wrap((n - m)), n), sfx))

# Split non-empty string `s` by ASCII byte `sep`, rejecting empty segments unless `allow-empty` is true.
# local
def xa_fs_split_byte_loop(s, i, start, n, sep, allow_empty, acc):
    if (i >= n):
        part = al_sub(s, start, n)
        if ((not al_truthy(allow_empty)) and al_num_eq(al_len(part), 0)):
            return None
        else:
            return reverse(cons(part, acc))
    elif al_num_eq(al_at(s, i), sep):
        part = al_sub(s, start, i)
        if ((not al_truthy(allow_empty)) and al_num_eq(al_len(part), 0)):
            return None
        else:
            return xa_fs_split_byte_loop(s, al_wrap((i + 1)), al_wrap((i + 1)), n, sep, allow_empty, cons(part, acc))
    else:
        return xa_fs_split_byte_loop(s, al_wrap((i + 1)), start, n, sep, allow_empty, acc)

# Split string `s` on byte `sep`, returning a list of segments or `nil` on invalid empty segment.
# local
def xa_fs_split_byte(s, sep, allow_empty):
    if al_num_eq(al_len(s), 0):
        if al_truthy(allow_empty):
            return None
        else:
            return None
    else:
        return xa_fs_split_byte_loop(s, 0, 0, al_len(s), sep, allow_empty, None)

# Join list of strings `xs` with separator `sep` using tail-recursive accumulation.
# local
def xa_fs_join(xs, sep, acc):
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        return xa_fs_join(tail(xs), sep, (cons(head(xs), acc) if (acc is None) else cons(head(xs), cons(sep, acc))))

# Parse unsigned arbitrary-precision decimal integer from `s[i..n)`, returning nil on bad byte.
# local
def xa_fs_parse_dec(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xa_fs_parse_dec(s, al_wrap((i + 1)), n, ((acc * 10) + al_wrap((c - 48))))
        else:
            return None

# Parse unsigned arbitrary-precision hex integer from `s[i..n)`, returning nil on bad byte.
# local
def xa_fs_parse_hex(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        d = (al_wrap((c - 48)) if ((c >= 48) and (c <= 57)) else (al_wrap((c - 55)) if ((c >= 65) and (c <= 70)) else (al_wrap((c - 87)) if ((c >= 97) and (c <= 102)) else -1)))
        if (d < 0):
            return None
        else:
            return xa_fs_parse_hex(s, al_wrap((i + 1)), n, ((acc * 16) + d))

# Parse decimal or `0x`/`0X` hex unsigned 64-bit integer from `raw`, failing closed with `flag` context.
# local
def xa_fs_parse_u64(raw, flag):
    n = (al_len(raw) if stringp(raw) else 0)
    v = (None if al_num_eq(n, 0) else (xa_fs_parse_hex(raw, 2, n, 0) if ((n > 2) and
        al_num_eq(al_at(raw, 0), 48) and
        (al_num_eq(al_at(raw, 1), 120) or al_num_eq(al_at(raw, 1), 88))) else xa_fs_parse_dec(raw, 0, n, 0)))
    if ((v is None) or (v < 0) or (v > 18446744073709551615)):
        raise RuntimeError(("freestanding: invalid u64 value for " + (flag + (": " + str(raw)))))
    else:
        return v

# True when every byte of `s` satisfies ASCII class `kind`: `'sym` `[A-Za-z0-9_.-]`, `'cident` `[A-Za-z0-9_]`, `'sec` `[.A-Za-z0-9_-]`.
# local
def xa_fs_chars_ok_loop(s, i, n, kind):
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        alnum = (
            (al_bool((c >= 48)) and al_bool((c <= 57))) or
            ((al_bool((c >= 65)) and al_bool((c <= 90))) or (al_bool((c >= 97)) and al_bool((c <= 122))))
        )
        ok = ((alnum if al_truthy(alnum) else al_bool(al_num_eq(c, 95))) if al_eq(kind, sym("cident")) else ((
            alnum
            if al_truthy(alnum)
            else (al_bool(al_num_eq(c, 95)) or (al_bool(al_num_eq(c, 46)) or al_bool(al_num_eq(c, 45))))
        ) if al_eq(kind, sym("sym")) else (
            alnum
            if al_truthy(alnum)
            else (al_bool(al_num_eq(c, 95)) or (al_bool(al_num_eq(c, 46)) or al_bool(al_num_eq(c, 45))))
        )))
        if al_truthy(ok):
            return xa_fs_chars_ok_loop(s, al_wrap((i + 1)), n, kind)
        else:
            return None

# True when byte `c` is an ASCII letter `[A-Za-z]`.
# local
def xa_fs_alpha_p(c):
    return ((al_bool((c >= 65)) and al_bool((c <= 90))) or (al_bool((c >= 97)) and al_bool((c <= 122))))

# Store a single-valued CLI option in `opts`, rejecting missing values or duplicate specifications.
# local
def xa_fs_put_once(opts, key, rest, flag):
    if (rest is None):
        raise RuntimeError(("freestanding: missing value for " + flag))
    elif (key in opts):
        raise RuntimeError(("freestanding: duplicate option " + flag))
    else:
        return map_put(opts, key, head(rest))

# Parse freestanding CLI argv against the strict Section 2.2 positive option allowlist.
# local
def xa_fs_parse_cli(av, opts):
    if (av is None):
        return opts
    else:
        a = head(av)
        rest = tail(av)
        if al_equal(a, "--target"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "target", rest, a))
        elif al_equal(a, "--alien-s"):
            return xa_fs_parse_cli(rest, map_put(opts, "alien-s", True))
        elif al_equal(a, "--file"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "file", rest, a))
        elif al_equal(a, "--quoted-def"):
            if (rest is None):
                raise RuntimeError("freestanding: missing value for --quoted-def")
            else:
                parts = xa_fs_split_byte(head(rest), 44, None)
                if (parts is None):
                    raise RuntimeError(("freestanding: invalid --quoted-def value: " + head(rest)))
                else:
                    return xa_fs_parse_cli(tail(rest), map_put(opts, "quoted-defs", xa_append_fast((opts.get("quoted-defs") if ("quoted-defs" in opts) else None), parts)))
        elif al_equal(a, "-O1"):
            return xa_fs_parse_cli(rest, map_put(opts, "o2", None))
        elif al_equal(a, "-O2"):
            return xa_fs_parse_cli(rest, map_put(opts, "o2", True))
        elif al_equal(a, "--caps"):
            if ((rest is None) or (not al_equal(head(rest), "none"))):
                raise RuntimeError(("freestanding: only --caps none is permitted, got: " + ("<missing>" if (rest is None) else head(rest))))
            else:
                return xa_fs_parse_cli(tail(rest), map_put(opts, "caps", "none"))
        elif al_equal(a, "--out-obj"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "out-obj", rest, a))
        elif al_equal(a, "--out-elf"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "out-elf", rest, a))
        elif al_equal(a, "--out-bin"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "out-bin", rest, a))
        elif al_equal(a, "--emit-header"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "emit-header", rest, a))
        elif al_equal(a, "--emit-symmap"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "emit-symmap", rest, a))
        elif al_equal(a, "--emit-mir"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "emit-mir", rest, a))
        elif al_equal(a, "--base-addr"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "base-addr", rest, a))
        elif al_equal(a, "--phys-addr"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "phys-addr", rest, a))
        elif al_equal(a, "--entry"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "entry", rest, a))
        elif al_equal(a, "--section"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "section", rest, a))
        elif al_equal(a, "--sym-prefix"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "sym-prefix", rest, a))
        elif al_equal(a, "--leaf-align"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "leaf-align", rest, a))
        elif al_equal(a, "--trap-mode"):
            return xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "trap-mode", rest, a))
        elif al_equal(a, "--allow-priv-isa"):
            return xa_fs_parse_cli(rest, map_put(opts, "allow-priv-isa", True))
        elif al_equal(a, "--allow-fp-simd"):
            return xa_fs_parse_cli(rest, map_put(opts, "allow-fp-simd", True))
        elif al_equal(a, "--verify-ir"):
            return xa_fs_parse_cli(rest, map_put(opts, "verify-ir", True))
        else:
            raise RuntimeError(("freestanding: unsupported option or argument: " + a))

# Validate `--section <name>` against ELF section naming and reserved-section rules.
# local
def xa_fs_validate_section(sec):
    if ((not stringp(sec)) or
        (al_len(sec) < 2) or
        (al_len(sec) > 64) or
        (not al_num_eq(al_at(sec, 0), 46)) or
        (not al_truthy(xa_fs_chars_ok_loop(sec, 0, al_len(sec), sym("sec"))))):
        raise RuntimeError(("freestanding: invalid --section name: " + str(sec)))
    elif (al_equal(sec, ".data") or
        al_equal(sec, ".bss") or
        al_equal(sec, ".symtab") or
        al_equal(sec, ".strtab") or
        al_equal(sec, ".shstrtab") or
        al_equal(sec, ".note.GNU-stack") or
        al_truthy(xa_fs_pfx_p(sec, ".rela"))):
        raise RuntimeError(("freestanding: --section collides with reserved ELF section: " + sec))
    else:
        return sec

# Validate optional `--sym-prefix <pfx>` against identifier syntax and reserved runtime/internal prefixes.
# local
def xa_fs_validate_sym_pfx(pfx):
    if ((pfx is None) or al_num_eq(al_len(pfx), 0)):
        return ""
    elif ((not al_truthy(xa_fs_alpha_p(al_at(pfx, 0)))) or
        (not al_truthy(xa_fs_chars_ok_loop(pfx, 0, al_len(pfx), sym("cident"))))):
        raise RuntimeError(("freestanding: invalid --sym-prefix: " + pfx))
    elif (al_truthy(xa_fs_pfx_p(pfx, "_")) or
        al_truthy(xa_fs_pfx_p(pfx, "rt_")) or
        al_truthy(xa_fs_pfx_p(pfx, "xa_")) or
        al_truthy(xa_fs_pfx_p(pfx, "m4b_")) or
        al_truthy(xa_fs_pfx_p(pfx, "acr_")) or
        al_truthy(xa_fs_pfx_p(pfx, "alien_"))):
        raise RuntimeError(("freestanding: --sym-prefix uses reserved prefix: " + pfx))
    else:
        return pfx

# Validate `--trap-mode <inline|extern|sym:NAME>` and return `(cons mode-kind target-sym)`.
# local
def xa_fs_validate_trap_mode(raw, has_obj, has_elf, has_bin):
    tm = ("inline" if (raw is None) else raw)
    if al_equal(tm, "inline"):
        return cons(sym("inline"), "rt_prim_oob")
    elif al_equal(tm, "extern"):
        if ((not al_truthy(has_obj)) or al_truthy(has_elf) or al_truthy(has_bin)):
            raise RuntimeError("freestanding: --trap-mode extern is valid only with --out-obj (not --out-elf or --out-bin)")
        else:
            return cons(sym("extern"), "rt_prim_oob")
    elif al_truthy(xa_fs_pfx_p(tm, "sym:")):
        nm = al_sub(tm, 4, al_len(tm))
        if ((not al_truthy(has_obj)) or al_truthy(has_elf) or al_truthy(has_bin)):
            raise RuntimeError("freestanding: --trap-mode sym:NAME is valid only with --out-obj (not --out-elf or --out-bin)")
        elif (al_num_eq(al_len(nm), 0) or
            (not (al_truthy(xa_fs_alpha_p(al_at(nm, 0))) or al_num_eq(al_at(nm, 0), 95))) or
            (not al_truthy(xa_fs_chars_ok_loop(nm, 0, al_len(nm), sym("cident"))))):
            raise RuntimeError(("freestanding: invalid --trap-mode symbol name: " + nm))
        elif (al_truthy(xa_fs_pfx_p(nm, "_")) or
            (al_truthy(xa_fs_pfx_p(nm, "rt_")) and (not al_equal(nm, "rt_prim_oob"))) or
            al_truthy(xa_fs_pfx_p(nm, "xa_")) or
            al_truthy(xa_fs_pfx_p(nm, "xfn_")) or
            al_truthy(xa_fs_pfx_p(nm, "xfn:")) or
            al_truthy(xa_fs_pfx_p(nm, "m4b_")) or
            al_truthy(xa_fs_pfx_p(nm, "acr_")) or
            al_truthy(xa_fs_pfx_p(nm, "alien_"))):
            raise RuntimeError(("freestanding: --trap-mode symbol uses reserved prefix: " + nm))
        else:
            return cons(sym("sym"), nm)
    else:
        raise RuntimeError(("freestanding: invalid --trap-mode (expected inline, extern, or sym:NAME): " + tm))

# Validate `--leaf-align` (1|4|16|32|64; min 4 on AArch64) and return integer alignment.
# local
def xa_fs_validate_leaf_align(raw, is_a64):
    n = (32 if (raw is None) else xa_fs_parse_u64(raw, "--leaf-align"))
    if (not (al_num_eq(n, 1) or al_num_eq(n, 4) or al_num_eq(n, 16) or al_num_eq(n, 32) or al_num_eq(n, 64))):
        raise RuntimeError(("freestanding: --leaf-align must be 1, 4, 16, 32, or 64, got: " + str(raw)))
    elif (al_truthy(is_a64) and al_num_eq(n, 1)):
        raise RuntimeError("freestanding: --leaf-align 1 is invalid on aarch64-none (minimum 4)")
    else:
        return n

# Collapse `.`, `..`, and empty segments in a slash-split absolute path list.
# local
def xa_fs_norm_segs(segs, acc):
    if (segs is None):
        if (acc is None):
            return "/"
        else:
            return ("/" + xa_fs_join(reverse(acc), "/", None))
    else:
        s = head(segs)
        if (al_num_eq(al_len(s), 0) or al_equal(s, ".")):
            return xa_fs_norm_segs(tail(segs), acc)
        elif al_equal(s, ".."):
            return xa_fs_norm_segs(tail(segs), (None if (acc is None) else tail(acc)))
        else:
            return xa_fs_norm_segs(tail(segs), cons(s, acc))

# Find the last `/` index in `s`, or `-1` if absent.
# local
def xa_fs_last_slash(s, i, last):
    if (i >= al_len(s)):
        return last
    else:
        return xa_fs_last_slash(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Try to resolve symlink target of `p` via `sys-readlink` up to `fuel` hops, returning normalized path.
# local
# !caps: (!fs-ro !try)
def xa_fs_resolve_link(p, fuel):
    if (fuel <= 0):
        return p
    else:
        r = xa_try((lambda : sys_readlink(p)))
        if ((not vecp(r)) or
            (not al_eq(r[0], sym("ok"))) or
            (not stringp(r[1])) or
            al_num_eq(al_len(r[1]), 0)):
            return p
        else:
            tgt = r[1]
            abs_2 = (
                tgt
                if al_num_eq(al_at(tgt, 0), 47)
                else (
                    lambda sl:
                        (("/" if (sl <= 0) else al_sub(p, 0, sl)) + ("/" + tgt))
                )(xa_fs_last_slash(p, 0, -1))
            )
            norm = xa_fs_norm_segs(xa_fs_split_byte(abs_2, 47, True), None)
            return xa_fs_resolve_link(norm, al_wrap((fuel - 1)))

# Normalize a filesystem path against `cwd`, resolving existing file or parent-directory symlinks.
# local
# !caps: (!fs-ro !try)
def xa_fs_canon_path(p, cwd):
    abs_2 = (p if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 47)) else (cwd + ("/" + p)))
    norm = xa_fs_norm_segs(xa_fs_split_byte(abs_2, 47, True), None)
    sl = xa_fs_last_slash(norm, 0, -1)
    dir = ("/" if (sl <= 0) else al_sub(norm, 0, sl))
    base = (norm if (sl < 0) else al_sub(norm, al_wrap((sl + 1)), al_len(norm)))
    rdir = xa_fs_resolve_link(dir, 8)
    joined = (("/" + base) if al_equal(rdir, "/") else (rdir + ("/" + base)))
    return xa_fs_resolve_link(joined, 8)

# Reject any pairwise raw or canonical path collision across input and all output paths.
# local
# !caps: (!fs-ro !try)
def xa_fs_check_path_aliases(pairs, raw_m, can_m, cwd):
    if (pairs is None):
        return True
    else:
        ent = head(pairs)
        flag = head(ent)
        p = tail(ent)
        if ((p is None) or al_num_eq(al_len(p), 0)):
            return xa_fs_check_path_aliases(tail(pairs), raw_m, can_m, cwd)
        else:
            cp = xa_fs_canon_path(p, cwd)
            if (p in raw_m):
                raise RuntimeError(("freestanding: path alias collision between " + (raw_m.get(p) + (" and " + flag))))
            elif (cp in can_m):
                raise RuntimeError(("freestanding: canonical path collision between " + (can_m.get(cp) + (" and " + flag))))
            else:
                return xa_fs_check_path_aliases(tail(pairs), map_put(raw_m, p, flag), map_put(can_m, cp, flag), cwd)

# Index top-level `(def|def-|defun|defun-local <name> ...)` forms in `forms` into `(cons def-map dup-map)`.
# local
def xa_fs_index_defs(forms, dm, dups):
    if (forms is None):
        return cons(dm, dups)
    else:
        f = head(forms)
        if (pairp(f) and
            (al_eq(head(f), sym("def")) or
                al_eq(head(f), sym("def-")) or
                al_eq(head(f), sym("defun")) or
                al_eq(head(f), sym("defun-local"))) and
            pairp(tail(f)) and
            symbolp(nth(1, f))):
            nm = symbol_to_string(nth(1, f))
            if (nm in dm):
                return xa_fs_index_defs(tail(forms), dm, map_put(dups, nm, True))
            else:
                return xa_fs_index_defs(tail(forms), map_put(dm, nm, f), dups)
        else:
            return xa_fs_index_defs(tail(forms), dm, dups)

# Extract callee names from `(append (<d1>) (<d2>) ...)`, failing closed on any non-0-arg call shape.
# local
def xa_fs_qdef_append_args(args, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        if (pairp(a) and symbolp(head(a)) and (tail(a) is None)):
            return xa_fs_qdef_append_args(tail(args), cons(symbol_to_string(head(a)), acc))
        else:
            raise RuntimeError(("freestanding: --quoted-def append arg must be (<def-name>), got: " + str(a)))

# Push `(name . (depth . vis))` worklist entries in reverse so they pop in exact argument order.
# local
def xa_fs_qdef_push_work(names, depth, vis, stk):
    if (names is None):
        return stk
    else:
        return xa_fs_qdef_push_work(tail(names), depth, vis, cons([head(names), depth, vis], stk))

# Resolve `--quoted-def` names via closed 2-shape syntactic extraction (depth <= 16, expanded forms <= 4096).
# local
def xa_fs_extract_qdefs_loop(stk, dm, dups, cnt, acc):
    if (stk is None):
        return reverse(acc)
    else:
        it = head(stk)
        nm = nth(0, it)
        depth = nth(1, it)
        vis = nth(2, it)
        rest = tail(stk)
        if (depth > 16):
            raise RuntimeError(("freestanding: --quoted-def nesting exceeds depth 16 at " + nm))
        elif (cnt > 4096):
            raise RuntimeError("freestanding: --quoted-def expanded form count exceeds limit (4096)")
        elif (nm in vis):
            raise RuntimeError(("freestanding: --quoted-def cycle detected at " + nm))
        elif (nm in dups):
            raise RuntimeError(("freestanding: duplicate top-level def for --quoted-def " + nm))
        elif (not (nm in dm)):
            raise RuntimeError(("freestanding: --quoted-def not found: " + nm))
        else:
            f = dm.get(nm)
            ok_hdr = (
                (al_bool(al_num_eq(xa_list_len(f), 4)) and al_bool((nth(2, f) is None)))
                if al_truthy(xa_air_proper_list_p(f))
                else None
            )
            body = (nth(3, f) if al_truthy(ok_hdr) else None)
            if (not al_truthy(ok_hdr)):
                raise RuntimeError(("freestanding: --quoted-def " + (nm + " must have shape (def name () body)")))
            elif (pairp(body) and
                al_eq(head(body), sym("quote")) and
                pairp(tail(body)) and
                (tail(tail(body)) is None) and
                al_truthy(xa_air_proper_list_p(nth(1, body)))):
                qs = nth(1, body)
                ncnt = al_wrap((cnt + xa_list_len(qs)))
                if (ncnt > 4096):
                    raise RuntimeError("freestanding: --quoted-def expanded form count exceeds limit (4096)")
                else:
                    return xa_fs_extract_qdefs_loop(rest, dm, dups, ncnt, xa_rev_prepend(qs, acc))
            elif (pairp(body) and
                al_eq(head(body), sym("append")) and
                al_truthy(xa_air_proper_list_p(body)) and
                pairp(tail(body))):
                subs = xa_fs_qdef_append_args(tail(body), None)
                ncnt = al_wrap((cnt + xa_list_len(subs)))
                if (ncnt > 4096):
                    raise RuntimeError("freestanding: --quoted-def expansion budget exceeded (4096)")
                else:
                    return xa_fs_extract_qdefs_loop(xa_fs_qdef_push_work(reverse(subs), al_wrap((depth + 1)), map_put(vis, nm, True), rest), dm, dups, ncnt, acc)
            else:
                raise RuntimeError(("freestanding: --quoted-def " + (nm + " uses disallowed non-syntactic body")))

# Extract Typed Alien-S module forms from parsed `all-forms` in exact `--quoted-def` CLI order.
# local
def xa_fs_extract_qdefs(all_forms, qnames):
    ix = xa_fs_index_defs(all_forms, {}, {})
    stk = xa_fs_qdef_push_work(reverse(qnames), 0, {}, None)
    return xa_fs_extract_qdefs_loop(stk, head(ix), tail(ix), 0, None)

# Iterative worklist scan rejecting `(popcnt ...)` unless `allow-fp-simd` is true and leaf is non-ISR.
# local
def xa_fs_check_popcnt_stk(stk, leaf_nm, isr_p, allow_fp_simd):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rest = tail(stk)
        if (not pairp(x)):
            return xa_fs_check_popcnt_stk(rest, leaf_nm, isr_p, allow_fp_simd)
        elif al_eq(head(x), sym("popcnt")):
            if al_truthy(isr_p):
                raise RuntimeError(("freestanding: (popcnt ...) is forbidden in (attrs isr) leaf " + leaf_nm))
            elif (not al_truthy(allow_fp_simd)):
                raise RuntimeError(("freestanding: (popcnt ...) requires --allow-fp-simd in leaf " + leaf_nm))
            else:
                return xa_fs_check_popcnt_stk(cons(tail(x), rest), leaf_nm, isr_p, allow_fp_simd)
        else:
            return xa_fs_check_popcnt_stk(cons(head(x), cons(tail(x), rest)), leaf_nm, isr_p, allow_fp_simd)

# Parse one `(struct-layout [:packed] Name (field ty) ...)` into `(list name sizeof fields)` where each field is `(fname off w)`.
# local
def xa_fs_parse_struct_meta_fields(fs, packed_p, off, maxa, acc):
    if (fs is None):
        tot = (off if al_truthy(packed_p) else xa_air_rt_s_align_up(off, maxa))
        return cons(tot, reverse(acc))
    else:
        f = head(fs)
        fnm = xa_air_rt_s_name(head(f))
        w = xa_air_rt_s_field_width(nth(1, f))
        fa = (1 if al_truthy(packed_p) else w)
        aoff = xa_air_rt_s_align_up(off, fa)
        nmaxa = (fa if (fa > maxa) else maxa)
        return xa_fs_parse_struct_meta_fields(tail(fs), packed_p, (aoff + w), nmaxa, cons([fnm, aoff, w], acc))

# Parse `(def name (params...) -> i64 ...)` parameter list into `(cons param-specs abi-words)`.
# local
def xa_fs_parse_params_meta(ps, acc, words):
    if (ps is None):
        return cons(reverse(acc), words)
    else:
        p = head(ps)
        pnm = xa_air_rt_s_name(head(p))
        ty = nth(1, p)
        if al_eq(ty, sym("i64")):
            return xa_fs_parse_params_meta(tail(ps), cons([pnm, sym("i64")], acc), al_wrap((words + 1)))
        elif (pairp(ty) and
            al_eq(head(ty), sym("slice")) and
            pairp(tail(ty)) and
            al_eq(nth(1, ty), sym("u8"))):
            mut_p = (pairp(tail(tail(ty))) and al_eq(nth(2, ty), sym("mut")))
            return xa_fs_parse_params_meta(tail(ps), cons([pnm, (sym("slice-mut") if al_truthy(mut_p) else sym("slice-ro"))], acc), al_wrap((words + 2)))
        else:
            raise RuntimeError(("freestanding: unsupported parameter type in " + pnm))

# Scan Typed Alien-S module forms for popcnt policy, struct metadata, and leaf metadata (`(structs . leaves)`).
# local
def xa_fs_scan_src_meta(forms, sym_pfx, allow_fp_simd, structs_acc, leaves_acc):
    if (forms is None):
        return cons(reverse(structs_acc), reverse(leaves_acc))
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("struct-layout"))):
            rest = tail(f)
            packed_p = (pairp(rest) and (symbolp(head(rest)) and al_equal(symbol_to_string(head(rest)), ":packed")))
            after = (tail(rest) if al_truthy(packed_p) else rest)
            snm = xa_air_rt_s_name(head(after))
            fm = xa_fs_parse_struct_meta_fields(tail(after), packed_p, 0, 1, None)
            return xa_fs_scan_src_meta(tail(forms), sym_pfx, allow_fp_simd, cons([snm, head(fm), tail(fm)], structs_acc), leaves_acc)
        elif (pairp(f) and al_eq(head(f), sym("def")) and (xa_list_len(f) >= 6)):
            raw_nm = xa_air_rt_s_name(nth(1, f))
            emit_nm = (sym_pfx + raw_nm)
            pm = xa_fs_parse_params_meta(nth(2, f), None, 0)
            ap = xa_air_rt_s_parse_def_attrs(tail(tail(tail(tail(tail(f))))))
            isr_p = head(ap)
            _pc = xa_fs_check_popcnt_stk(tail(ap), raw_nm, isr_p, allow_fp_simd)
            return xa_fs_scan_src_meta(tail(forms), sym_pfx, allow_fp_simd, structs_acc, cons([raw_nm, emit_nm, head(pm), tail(pm), isr_p], leaves_acc))
        else:
            return xa_fs_scan_src_meta(tail(forms), sym_pfx, allow_fp_simd, structs_acc, leaves_acc)

# True when `s` is non-empty NUL-free printable ASCII matching `[A-Za-z0-9_.-]+`.
# local
def xa_fs_elf_sym_ok_p(s):
    return (
        (xa_fs_chars_ok_loop(s, 0, al_len(s), sym("sym")) if (al_len(s) > 0) else None)
        if stringp(s)
        else None
    )

# Unconditionally validate ELF symbol representability and pairwise uniqueness before label assignment.
# local
def xa_fs_validate_leaf_syms(leaves, trap_mode, trap_sym, seen):
    if (leaves is None):
        return True
    else:
        lf = head(leaves)
        raw = nth(0, lf)
        emit = nth(1, lf)
        if (not al_truthy(xa_fs_elf_sym_ok_p(raw))):
            raise RuntimeError(("freestanding: leaf name is not a valid ELF symbol ([A-Za-z0-9_.-]+): " + raw))
        elif (not al_truthy(xa_fs_elf_sym_ok_p(emit))):
            raise RuntimeError(("freestanding: emitted leaf name is not a valid ELF symbol: " + emit))
        elif al_equal(emit, "rt_prim_oob"):
            raise RuntimeError("freestanding: emitted leaf name collides with reserved rt_prim_oob")
        elif ((not al_eq(trap_mode, sym("inline"))) and al_equal(emit, trap_sym)):
            raise RuntimeError(("freestanding: emitted leaf name collides with --trap-mode target: " + trap_sym))
        elif (emit in seen):
            raise RuntimeError(("freestanding: duplicate emitted ELF symbol: " + emit))
        else:
            return xa_fs_validate_leaf_syms(tail(leaves), trap_mode, trap_sym, map_put(seen, emit, True))

# True when AIR type `ty` is one of the 6 freestanding scalar/pointer/bool types (`i64/i32/i16/i8/ptr/b1`).
# local
def xa_fs_air_ty_ok_p(ty):
    s = (ty if stringp(ty) else str(ty))
    return (
        al_equal(s, "i64") or
        (
            al_equal(s, "i32") or
            (al_equal(s, "i16") or (al_equal(s, "i8") or (al_equal(s, "ptr") or al_equal(s, "b1"))))
        )
    )

# Verify every `(name type ...)` entry in `ps` has an allowed freestanding AIR-L type.
# local
def xa_fs_check_air_tys(ps, fn_nm, ctx):
    if (ps is None):
        return True
    else:
        p = head(ps)
        ty = (nth(1, p) if pairp(p) else p)
        if al_truthy(xa_fs_air_ty_ok_p(ty)):
            return xa_fs_check_air_tys(tail(ps), fn_nm, ctx)
        else:
            raise RuntimeError(("freestanding AIR-L audit: disallowed type " + (str(ty) + (" in " + (fn_nm + (" (" + (ctx + ")")))))))

# True when `op` is in the strict positive freestanding AIR-L ALU/bit/cmp/ptr/mem/atomic/fence allowlist.
# local
def xa_fs_air_op_base_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.mul") or
                (
                    al_equal(op, "l.umulh") or
                    (
                        al_equal(op, "l.mulh") or
                        (
                            al_equal(op, "l.neg") or
                            (
                                al_equal(op, "l.and") or
                                (
                                    al_equal(op, "l.or") or
                                    (
                                        al_equal(op, "l.xor") or
                                        (
                                            al_equal(op, "l.not") or
                                            (
                                                al_equal(op, "l.shl") or
                                                (
                                                    al_equal(op, "l.shr") or
                                                    (
                                                        al_equal(op, "l.sar") or
                                                        (
                                                            al_equal(op, "l.ctz") or
                                                            (
                                                                al_equal(op, "l.clz") or
                                                                (
                                                                    al_equal(op, "l.bswap") or
                                                                    (
                                                                        al_equal(op, "l.zext") or
                                                                        (
                                                                            al_equal(op, "l.sext") or
                                                                            (
                                                                                al_equal(op, "l.trunc") or
                                                                                (
                                                                                    al_equal(op, "l.eq") or
                                                                                    (
                                                                                        al_equal(op, "l.ne") or
                                                                                        (
                                                                                            al_equal(op, "l.lt") or
                                                                                            (
                                                                                                al_equal(op, "l.le") or
                                                                                                (
                                                                                                    al_equal(op, "l.gt") or
                                                                                                    (
                                                                                                        al_equal(op, "l.ge") or
                                                                                                        (
                                                                                                            al_equal(op, "l.ult") or
                                                                                                            (
                                                                                                                al_equal(op, "l.ule") or
                                                                                                                (
                                                                                                                    al_equal(op, "l.ugt") or
                                                                                                                    (
                                                                                                                        al_equal(op, "l.uge") or
                                                                                                                        (
                                                                                                                            al_equal(op, "l.select") or
                                                                                                                            (
                                                                                                                                al_equal(op, "l.i64.to.ptr") or
                                                                                                                                (
                                                                                                                                    al_equal(op, "l.ptr.to.i64") or
                                                                                                                                    (
                                                                                                                                        al_equal(op, "l.ptr.add") or
                                                                                                                                        (
                                                                                                                                            al_equal(op, "l.load") or
                                                                                                                                            (
                                                                                                                                                al_equal(op, "l.load.imm") or
                                                                                                                                                (
                                                                                                                                                    al_equal(op, "l.loadx") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(op, "l.store") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(op, "l.storex") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(op, "l.load.vol") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(op, "l.store.vol") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(op, "l.load.acq") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(op, "l.store.rel") or
                                                                                                                                                                            (al_equal(op, "l.cas") or (al_equal(op, "l.xadd") or al_equal(op, "l.fence")))
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Audit one `l.isa` instruction against `--allow-priv-isa`, target ISA, and AArch64 sysreg allowlist + direction.
# local
def xa_fs_audit_lisa(ins, fn_nm, isa, allow_priv_p):
    if (not al_truthy(allow_priv_p)):
        raise RuntimeError(("freestanding AIR-L audit: privileged l.isa requires --allow-priv-isa in " + fn_nm))
    else:
        attrs = xa_air_inst_attrs(ins)
        ka = xa_air_v_get_attr(attrs, "isa")
        kind = (tail(ka) if (pairp(ka) and stringp(tail(ka))) else "")
        info = xa_air_isa_info(kind)
        want_arch = ("x64" if al_equal(isa, "x86-64") else "a64")
        if ((info is None) or (not al_equal(nth(0, info), want_arch))):
            raise RuntimeError(("freestanding AIR-L audit: wrong-target or unknown l.isa " + (kind + (" in " + fn_nm))))
        elif (not (nth(3, info) is None)):
            sa = xa_air_v_get_attr(attrs, "sysreg")
            sn = (tail(sa) if (pairp(sa) and stringp(tail(sa))) else "")
            si = xa_air_a64_sysreg_info(sn)
            need = nth(3, info)
            if (si is None):
                raise RuntimeError(("freestanding AIR-L audit: disallowed sysreg " + (sn + (" in " + fn_nm))))
            elif (al_equal(need, "r") and al_equal(nth(1, si), "wo")):
                raise RuntimeError(("freestanding AIR-L audit: read of write-only sysreg " + (sn + (" in " + fn_nm))))
            elif (al_equal(need, "w") and al_equal(nth(1, si), "ro")):
                raise RuntimeError(("freestanding AIR-L audit: write to read-only sysreg " + (sn + (" in " + fn_nm))))
            else:
                return True
        else:
            return True

# Audit all instructions `i..n-1` of one AIR-L block, returning `t` if any `l.isa` was seen (else `has-priv`).
# local
def xa_fs_audit_blk_insts(insts, i, n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv):
    if (i >= n):
        return has_priv
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        attrs = xa_air_inst_attrs(ins)
        _ty = xa_fs_check_air_tys(xa_air_inst_dsts(ins), fn_nm, op)
        _sp = (
            raise_err(("freestanding AIR-L audit: safepoint instruction forbidden in " + fn_nm))
            if al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))
            else True
        )
        if al_truthy(xa_fs_air_op_base_p(op)):
            return xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
        elif al_equal(op, "l.popcnt"):
            if (al_truthy(allow_fp_simd) and (not al_truthy(isr_p))):
                return xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
            else:
                raise RuntimeError(("freestanding AIR-L audit: l.popcnt forbidden without --allow-fp-simd (or in isr) in " + fn_nm))
        elif al_equal(op, "call.rt"):
            callee = xa_air_v_callee_name(xa_air_inst_args(ins))
            if (stringp(callee) and (callee in leaf_set)):
                return xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
            else:
                raise RuntimeError(("freestanding AIR-L audit: external or runtime call.rt forbidden: " + (str(callee) + (" in " + fn_nm))))
        elif al_equal(op, "l.isa"):
            _ok = xa_fs_audit_lisa(ins, fn_nm, isa, allow_priv_p)
            return xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, True)
        else:
            raise RuntimeError(("freestanding AIR-L audit: disallowed AIR-L op " + (op + (" in " + fn_nm))))

# Audit all blocks `i..n-1` of one AIR-L function, enforcing strict terminator allowlist and returning `has-priv`.
# local
def xa_fs_audit_fn_blks(blks, i, n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv):
    if (i >= n):
        return has_priv
    else:
        blk = xa_air_v_blk_at(blks, i)
        _bp = xa_fs_check_air_tys(xa_air_blk_params(blk), fn_nm, "block-param")
        insts = xa_air_blk_insts(blk)
        hp1 = xa_fs_audit_blk_insts(insts, 0, xa_air_v_ninsts(insts), fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        _tok = (True if (al_equal(top, "ret") or al_equal(top, "jump") or al_equal(top, "br")) else (True if (al_equal(top, "trap") and
            pairp(targs) and
            al_equal(str(xa_air_v_op_arg1(head(targs))), "bounds")) else raise_err(("freestanding AIR-L audit: disallowed terminator " + (top + (" in " + fn_nm))))))
        return xa_fs_audit_fn_blks(blks, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, hp1)

# Audit every function in `funcs` and return map `fn-name -> priv-p`.
# local
def xa_fs_audit_lmod_fns(funcs, isa, leaf_set, allow_priv_p, allow_fp_simd, priv_m):
    if (funcs is None):
        return priv_m
    else:
        fn = head(funcs)
        fn_nm = xa_air_fn_name(fn)
        fattrs = xa_air_fn_attrs(fn)
        isr_p = xa_air_v_has_attr_p(fattrs, "isr")
        _a = (
            True
            if (al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")) and
                al_truthy(xa_air_v_has_attr_p(fattrs, "no-tc")) and
                al_num_eq(xa_air_fn_caps(fn), 0))
            else raise_err(("freestanding AIR-L audit: function must be noguard, no-tc, caps=0: " + fn_nm))
        )
        _pt = xa_fs_check_air_tys(xa_air_fn_params(fn), fn_nm, "param")
        _rt = xa_fs_check_air_tys(xa_air_fn_rets(fn), fn_nm, "ret")
        blks = xa_air_fn_blocks(fn)
        hp = xa_fs_audit_fn_blks(blks, 0, xa_air_v_nblks(blks), fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, None)
        return xa_fs_audit_lmod_fns(tail(funcs), isa, leaf_set, allow_priv_p, allow_fp_simd, map_put(priv_m, fn_nm, hp))

# Mandatory strict positive freestanding AIR-L audit (Section 2.3); returns map `fn-name -> priv-p`.
def xa_fs_audit_lmod(lmod, isa, leaf_set, allow_priv_p, allow_fp_simd):
    if (not (xa_air_mod_data(lmod) is None)):
        raise RuntimeError("freestanding AIR-L audit: AIR module data entries are forbidden on freestanding targets")
    else:
        return xa_fs_audit_lmod_fns(xa_air_mod_funcs(lmod), isa, leaf_set, allow_priv_p, allow_fp_simd, {})

# True when x86-64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
# local
def xa_fs_x64_op_base_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 145) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 263):
        return True
    else:
        return None

# True when x86-64 opcode `op` is in the opt-in `--allow-priv-isa` lowering matrix (`68`, `103`, `227..237`).
# local
def xa_fs_x64_op_priv_p(op):
    return (
        al_bool(al_num_eq(op, 68)) or
        (al_bool(al_num_eq(op, 103)) or (al_bool((op >= 227)) and al_bool((op <= 237))))
    )

# Collect local label definitions `(0 lbl)` inside one x86-64 leaf IR list.
# local
def xa_fs_x64_local_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_fs_x64_local_lbls(tail(xs), (map_put(m, nth(1, ins), True) if (pairp(ins) and al_num_eq(head(ins), 0)) else m))

# Compute 16-bit GPR write mask of an allowed freestanding x86-64 MIR instruction.
# local
def xa_fs_x64_def_mask(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return al_wrap((1 << (nth(3, ins) & 63)))
    elif al_equal(__xar_case_k, 74):
        return 1
    elif al_equal(__xar_case_k, 52):
        return 4
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 238):
        return 5
    elif al_equal(__xar_case_k, 103):
        return 15
    elif al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229):
        return 1
    else:
        return 0

# Detect x86-64 memory access `(base . disp)` (including indexed ops; indexed `rsp` fails closed) or `nil`.
# local
def xa_fs_x64_mem_bd(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return cons(nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144):
        return cons(nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        b = nth(2, ins)
        d = xa_idx_disp(ins)
        if al_num_eq(b, 4):
            return cons(4, -1)
        else:
            return cons(b, d)
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 248):
        b = nth(1, ins)
        d = xa_idx_disp(ins)
        if al_num_eq(b, 4):
            return cons(4, -1)
        else:
            return cons(b, d)
    elif al_equal(__xar_case_k, 190):
        b = nth(1, ins)
        d = nth(4, ins)
        if al_num_eq(b, 4):
            return cons(4, -1)
        else:
            return cons(b, d)
    else:
        return None

# Scan x86-64 ISR prologue `(0 lbl) (18 5) (1 5 4) (20 0) [(12 4 N)] [(3 5 off reg)...]`; return `(list max-depth saved-m rest)`.
# local
def xa_fs_x64_isr_pro(xs, depth, saved_m, phase):
    if (xs is None):
        return [depth, saved_m, None]
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(phase, 0) and al_num_eq(op, 0)):
            return xa_fs_x64_isr_pro(tail(xs), depth, saved_m, 0)
        elif (al_num_eq(phase, 0) and al_equal(ins, [18, 5])):
            return xa_fs_x64_isr_pro(tail(xs), depth, saved_m, 1)
        elif (al_num_eq(phase, 1) and al_equal(ins, [1, 5, 4])):
            return xa_fs_x64_isr_pro(tail(xs), 0, saved_m, 2)
        elif (al_num_eq(phase, 2) and al_num_eq(op, 20)):
            return xa_fs_x64_isr_pro(tail(xs), al_wrap((depth + 8)), saved_m, 2)
        elif (al_num_eq(phase, 2) and al_num_eq(op, 18)):
            return xa_fs_x64_isr_pro(tail(xs), al_wrap((depth + 8)), saved_m, 2)
        elif (al_num_eq(phase, 2) and al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4)):
            return xa_fs_x64_isr_pro(tail(xs), al_wrap((depth + nth(2, ins))), saved_m, 2)
        elif (al_num_eq(phase, 2) and al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
            return xa_fs_x64_isr_pro(tail(xs), depth, map_put(saved_m, nth(3, ins), nth(2, ins)), 2)
        else:
            return [depth, saved_m, xs]

# Check that every register bit set in `mask` (excluding rax/rsp/rbp) appears in `restored-m` with exact matching `saved-m` slot.
# local
def xa_fs_x64_isr_mask_ok(mask, r, saved_m, restored_m):
    if (r >= 16):
        return True
    elif ((not al_num_eq(r, 0)) and
        (not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5)) and
        (not al_num_eq((mask & al_wrap((1 << (r & 63)))), 0))):
        if ((r in saved_m) and (r in restored_m) and al_equal(saved_m.get(r), restored_m.get(r))):
            return xa_fs_x64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)
        else:
            return None
    else:
        return xa_fs_x64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)

# Walk backward from a `(21)` `ret` collecting contiguous epilogue restores `(19 5)`, `(1 4 5)`, `(2 r 5 off)`.
# local
def xa_fs_x64_isr_epi_restores(rev_prev, seen_pop, seen_mov, rm):
    if (rev_prev is None):
        if (al_truthy(seen_pop) and al_truthy(seen_mov)):
            return rm
        else:
            return None
    else:
        ins = head(rev_prev)
        if ((not al_truthy(seen_pop)) and al_equal(ins, [19, 5])):
            return xa_fs_x64_isr_epi_restores(tail(rev_prev), True, None, rm)
        elif (al_truthy(seen_pop) and (not al_truthy(seen_mov)) and al_equal(ins, [1, 4, 5])):
            return xa_fs_x64_isr_epi_restores(tail(rev_prev), True, True, rm)
        elif (al_truthy(seen_pop) and
            al_truthy(seen_mov) and
            al_num_eq(head(ins), 2) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) < 0)):
            return xa_fs_x64_isr_epi_restores(tail(rev_prev), True, True, map_put(rm, nth(1, ins), nth(3, ins)))
        else:
            if (al_truthy(seen_pop) and al_truthy(seen_mov)):
                return rm
            else:
                return None

# Build set of saved byte offsets from `saved-m` (`reg -> off`) for ISR body save-slot write protection.
# local
def xa_fs_saved_off_set(ks, saved_m, acc):
    if (ks is None):
        return acc
    else:
        return xa_fs_saved_off_set(tail(ks), saved_m, map_put(acc, saved_m.get(head(ks)), True))

# True when x86-64 instruction `ins` writes memory through `rbp` (reg 5) at offset `off` in `soff-m` (or indexed `rbp`).
# local
def xa_fs_x64_clobbers_slot_p(ins, soff_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144):
        return (al_bool(al_num_eq(nth(1, ins), 5)) and al_bool((nth(2, ins) in soff_m)))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        return al_bool(al_num_eq(nth(1, ins), 5))
    else:
        return None

# Audit one x86-64 leaf's MIR against positive opcode allowlist, call/jump targets, red-zone, trap ABI, and ISR discipline.
# local
def xa_fs_audit_x64_fn_loop(xs, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, framed, depth, max_depth, sp_off, fp_off, pro_sp, prev_term, clob, rev_prev, soff_m, body_xs):
    if (xs is None):
        return cons(clob, rev_prev)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        in_body = (al_bool((not al_truthy(isr_p))) or (al_bool((body_xs is None)) or al_eq(xs, body_xs)))
        next_body = (None if (al_truthy(isr_p) and pairp(body_xs) and al_eq(xs, body_xs)) else body_xs)
        cur_sp = (pro_sp if (al_num_eq(op, 0) and al_truthy(prev_term)) else sp_off)
        _op_ok = ((
            raise_err(("freestanding MIR audit: invalid x86-64 fence kind in " + fn_nm))
            if (al_num_eq(op, 186) and
                (not (numberp(nth(1, ins)) and (nth(1, ins) >= 0) and (nth(1, ins) <= 2))))
            else True
        ) if al_truthy(xa_fs_x64_op_base_p(op)) else ((
            True
            if (al_truthy(allow_fp) and (not al_truthy(isr_p)))
            else raise_err(("freestanding MIR audit: popcnt forbidden in " + fn_nm))
        ) if al_num_eq(op, 69) else ((
            True
            if al_truthy(allow_priv)
            else raise_err(("freestanding MIR audit: privileged x86-64 op " + (str(op) + (" requires --allow-priv-isa in " + fn_nm))))
        ) if al_truthy(xa_fs_x64_op_priv_p(op)) else raise_err(("freestanding MIR audit: disallowed x86-64 opcode " + (str(op) + (" in " + fn_nm)))))))
        _tgt_ok = ((
            lambda t0:
                (
                    True
                    if ((t0 in loc_m) or ((not al_truthy(ext_trap_p)) and al_equal(t0, "rt_prim_oob")))
                    else raise_err(("freestanding MIR audit: disallowed x86-64 jcc target " + (str(t0) + (" in " + fn_nm))))
                )
        )(nth(2, ins)) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else ((
            lambda t0:
                (
                    True
                    if ((t0 in loc_m) or
                        ((not al_truthy(ext_trap_p)) and al_equal(t0, "rt_prim_oob")) or
                        (al_num_eq(op, 7) and
                            (not al_truthy(isr_p)) and
                            (t0 in call_m) and
                            (not al_equal(t0, "rt_prim_oob")) and
                            (not al_equal(t0, fn_nm)) and
                            al_num_eq(cur_sp, 0)))
                    else raise_err(("freestanding MIR audit: disallowed x86-64 jmp target " + (str(t0) + (" in " + fn_nm))))
                )
        )(nth(1, ins)) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else ((
            lambda t0:
                (raise_err(("freestanding MIR audit: disallowed x86-64 call target " + (str(t0) + (" in " + fn_nm)))) if (not (t0 in call_m)) else ((
                    True
                    if (pairp(r1) and al_equal(head(r1), [75]))
                    else raise_err(("freestanding MIR audit: external call rt_prim_oob missing trailing (75) trap tail in " + fn_nm))
                ) if (al_truthy(ext_trap_p) and al_equal(t0, "rt_prim_oob")) else True))
        )(nth(1, ins)) if al_num_eq(op, 9) else True)))
        is_fp_set = (al_equal(ins, [1, 5, 4]) and (pairp(rev_prev) and al_equal(head(rev_prev), [18, 5])))
        framed1 = (framed if al_truthy(framed) else is_fp_set)
        fp_off1 = (cur_sp if al_truthy(is_fp_set) else fp_off)
        sp_off1 = (al_wrap((cur_sp + 8)) if (al_num_eq(op, 18) or al_num_eq(op, 20)) else (al_wrap((cur_sp - 8)) if al_num_eq(op, 19) else (al_wrap((cur_sp + nth(2, ins))) if (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4) and numberp(nth(2, ins))) else (al_wrap((cur_sp - nth(2, ins))) if (al_num_eq(op, 11) and al_num_eq(nth(1, ins), 4) and numberp(nth(2, ins))) else (fp_off1 if (al_equal(ins, [1, 4, 5]) and (fp_off1 >= 0)) else cur_sp)))))
        pro_sp1 = (
            cur_sp
            if (al_num_eq(pro_sp, -1) and
                (not (al_num_eq(op, 0) or
                    al_num_eq(op, 18) or
                    al_num_eq(op, 20) or
                    al_equal(ins, [1, 5, 4]) or
                    (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4)))))
            else pro_sp
        )
        term1 = (
            al_bool(al_num_eq(op, 7)) or
            (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 21)) or al_bool(al_num_eq(op, 75))))
        )
        depth1 = (0 if al_truthy(is_fp_set) else (al_wrap((depth + 8)) if (al_num_eq(op, 18) or al_num_eq(op, 20)) else ((al_wrap((depth - 8)) if (depth >= 8) else 0) if al_num_eq(op, 19) else (al_wrap((depth + nth(2, ins))) if (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4) and numberp(nth(2, ins))) else ((al_wrap((depth - nth(2, ins))) if (depth >= nth(2, ins)) else 0) if (al_num_eq(op, 11) and al_num_eq(nth(1, ins), 4) and numberp(nth(2, ins))) else (0 if al_equal(ins, [1, 4, 5]) else depth))))))
        md1 = (depth1 if (depth1 > max_depth) else max_depth)
        mbd = xa_fs_x64_mem_bd(ins)
        _rz = (
            True
            if (mbd is None)
            else (
                lambda b, d:
                    (raise_err(("freestanding MIR audit: x86-64 red-zone [rsp" + (str(d) + ("] forbidden in " + fn_nm)))) if (al_num_eq(b, 4) and (d < 0)) else (raise_err(("freestanding MIR audit: x86-64 out-of-frame [rbp" + (str(d) + ("] in " + fn_nm)))) if (al_num_eq(b, 5) and (d < 0) and ((not al_truthy(framed1)) or (d < al_wrap((0 - md1))))) else True))
            )(head(mbd), tail(mbd))
        )
        _isrw = (
            raise_err(("freestanding MIR audit: x86-64 ISR body overwrites saved GPR slot in " + fn_nm))
            if (al_truthy(isr_p) and al_truthy(in_body) and al_truthy(xa_fs_x64_clobbers_slot_p(ins, soff_m)))
            else True
        )
        clob1 = (clob | xa_fs_x64_def_mask(ins))
        return xa_fs_audit_x64_fn_loop(r1, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, framed1, depth1, md1, sp_off1, fp_off1, pro_sp1, term1, clob1, cons(ins, rev_prev), soff_m, next_body)

# Verify all `(21)` `ret` sites in an x86-64 ISR leaf restore every clobbered non-rax GPR.
# local
def xa_fs_audit_x64_isr_rets(xs, fn_nm, clob, saved_m, rev_prev):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        if al_num_eq(head(ins), 21):
            rm = xa_fs_x64_isr_epi_restores(rev_prev, None, None, {})
            if ((not (rm is None)) and al_truthy(xa_fs_x64_isr_mask_ok(clob, 0, saved_m, rm))):
                return xa_fs_audit_x64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))
            else:
                raise RuntimeError(("freestanding MIR audit: x86-64 ISR leaf fails to restore clobbered GPRs before ret in " + fn_nm))
        else:
            return xa_fs_audit_x64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))

# Audit all x86-64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
# local
def xa_fs_audit_x64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p):
    if ((irs is None) and (leaves is None)):
        return True
    elif ((irs is None) or (leaves is None)):
        raise RuntimeError("freestanding MIR audit: x86-64 compiled leaf count does not match source leaf metadata")
    else:
        ir = head(irs)
        lf = head(leaves)
        fn_nm = nth(0, lf)
        isr_p = nth(4, lf)
        _pair = (
            True
            if (pairp(ir) and al_num_eq(head(head(ir)), 0) and al_equal(nth(1, head(ir)), fn_nm))
            else raise_err(("freestanding MIR audit: x86-64 leaf entry label mismatch for " + fn_nm))
        )
        loc_m = xa_fs_x64_local_lbls(ir, {})
        pro = (xa_fs_x64_isr_pro(ir, 0, {}, 0) if al_truthy(isr_p) else None)
        saved_m = (nth(1, pro) if al_truthy(isr_p) else {})
        soff_m = (xa_fs_saved_off_set(map_keys(saved_m), saved_m, {}) if al_truthy(isr_p) else {})
        body_xs = (nth(2, pro) if al_truthy(isr_p) else None)
        ar = xa_fs_audit_x64_fn_loop(ir, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, None, 0, 0, 0, -1, -1, None, 0, None, soff_m, body_xs)
        _isr = (
            True
            if (not al_truthy(isr_p))
            else xa_fs_audit_x64_isr_rets(ir, fn_nm, head(ar), saved_m, None)
        )
        return xa_fs_audit_x64_mir(tail(irs), tail(leaves), call_m, allow_priv, allow_fp, ext_trap_p)

# True when AArch64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
# local
def xa_fs_a64_op_base_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("adcs")) or al_equal(__xar_case_k, sym("adc")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("ret")):
        return True
    else:
        return None

# True when `enc15` is one of the 21 readable (`ro`/`rw`) `xa-air-a64-sysreg-info` encodings.
# local
def xa_fs_a64_sysreg_read_ok_p(enc):
    return (
        (lambda __xar_k: (True if al_equal(__xar_k, 24322) or al_equal(__xar_k, 24320) or al_equal(__xar_k, 24345) or al_equal(__xar_k, 24346) or al_equal(__xar_k, 24344) or al_equal(__xar_k, 16389) or al_equal(__xar_k, 16432) or al_equal(__xar_k, 22816) or al_equal(__xar_k, 22817) or al_equal(__xar_k, 16944) or al_equal(__xar_k, 17984) or al_equal(__xar_k, 17986) or al_equal(__xar_k, 17987) or al_equal(__xar_k, 18011) or al_equal(__xar_k, 18016) or al_equal(__xar_k, 18018) or al_equal(__xar_k, 18019) or al_equal(__xar_k, 18020) or al_equal(__xar_k, 18021) or al_equal(__xar_k, 18022) or al_equal(__xar_k, 18023) else None))(enc)
        if numberp(enc)
        else None
    )

# True when `enc15` is one of the 16 writable (`wo`/`rw`) `xa-air-a64-sysreg-info` encodings.
# local
def xa_fs_a64_sysreg_write_ok_p(enc):
    return (
        (lambda __xar_k: (True if al_equal(__xar_k, 24345) or al_equal(__xar_k, 24346) or al_equal(__xar_k, 24344) or al_equal(__xar_k, 16944) or al_equal(__xar_k, 17985) or al_equal(__xar_k, 17987) or al_equal(__xar_k, 18009) or al_equal(__xar_k, 18013) or al_equal(__xar_k, 18014) or al_equal(__xar_k, 18015) or al_equal(__xar_k, 18017) or al_equal(__xar_k, 18019) or al_equal(__xar_k, 18020) or al_equal(__xar_k, 18021) or al_equal(__xar_k, 18022) or al_equal(__xar_k, 18023) else None))(enc)
        if numberp(enc)
        else None
    )

# True when AArch64 opcode `op` is in the opt-in `--allow-fp-simd` popcnt sequence.
# local
def xa_fs_a64_op_fp_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("fmov-xd")):
        return True
    else:
        return None

# True when AArch64 instruction `ins` is in the opt-in `--allow-priv-isa` lowering matrix (enforcing sysreg direction).
# local
def xa_fs_a64_priv_ok_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mrs-sysreg")):
        return (xa_fs_a64_sysreg_read_ok_p(nth(2, ins)) if al_num_eq(xa_list_len(ins), 3) else None)
    elif al_equal(__xar_case_k, sym("msr-sysreg")):
        return (xa_fs_a64_sysreg_write_ok_p(nth(2, ins)) if al_num_eq(xa_list_len(ins), 3) else None)
    elif al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")):
        return (al_bool(al_num_eq(xa_list_len(ins), 2)) and al_equal(nth(1, ins), 0))
    elif al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("isb")):
        return True
    else:
        return None

# Collect local label definitions `(lbl L)` inside one AArch64 leaf IR list.
# local
def xa_fs_a64_local_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_fs_a64_local_lbls(tail(xs), (map_put(m, nth(1, ins), True) if (pairp(ins) and al_eq(head(ins), sym("lbl"))) else m))

# Return list of GPR register numbers touched by AArch64 instruction `ins` (excluding immediates/labels/FP regs).
# local
def xa_fs_a64_gpr_ops(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")):
        return None
    elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("fmov-xd")):
        return [nth(1, ins)]
    elif al_equal(__xar_case_k, sym("fmov-dx")):
        return [nth(2, ins)]
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return [nth(1, ins), nth(2, ins)]
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("adcs")) or al_equal(__xar_case_k, sym("adc")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return [nth(1, ins), nth(2, ins), nth(3, ins)]
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return [nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins)]
    else:
        return None

# Return list of destination GPRs written by AArch64 instruction `ins` (excluding stores/compares/branches).
# local
def xa_fs_a64_def_gprs(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")):
        return None
    elif al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")):
        return [0, 1, 2, 3]
    elif al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldp-off")):
        return [nth(1, ins), nth(2, ins)]
    elif al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
        return [nth(1, ins)]
    elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return [nth(2, ins)]
    else:
        return [nth(1, ins)]

# True when any integer in `rs` equals `target-r`.
# local
def xa_fs_int_in_p(rs, target_r):
    if (rs is None):
        return None
    elif al_equal(head(rs), target_r):
        return True
    else:
        return xa_fs_int_in_p(tail(rs), target_r)

# Add register numbers `rs` (0..30) into 31-bit bitmask `acc`.
# local
def xa_fs_add_reg_bits(rs, acc):
    if (rs is None):
        return acc
    else:
        r = head(rs)
        return xa_fs_add_reg_bits(tail(rs), ((acc | al_wrap((1 << (r & 63)))) if (numberp(r) and (r >= 0) and (r < 31)) else acc))

# Scan AArch64 ISR prologue saves (`stp-off r1 r2 29 k`, `stur-x r 29 off`) into `(cons saved-m body-xs)`.
# local
def xa_fs_a64_isr_pro(xs, saved_m, phase):
    if (xs is None):
        return cons(saved_m, None)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(phase, 0) and al_eq(op, sym("lbl"))):
            return xa_fs_a64_isr_pro(tail(xs), saved_m, 0)
        elif (al_num_eq(phase, 0) and
            al_eq(op, sym("stp-pre")) and
            al_num_eq(nth(1, ins), 29) and
            al_num_eq(nth(2, ins), 30) and
            al_num_eq(nth(3, ins), 31)):
            return xa_fs_a64_isr_pro(tail(xs), saved_m, 1)
        elif (al_num_eq(phase, 1) and al_equal(ins, [sym("mov-rr"), 29, 31])):
            return xa_fs_a64_isr_pro(tail(xs), saved_m, 2)
        elif (al_num_eq(phase, 2) and
            al_eq(op, sym("sub-i")) and
            al_num_eq(nth(1, ins), 31) and
            al_num_eq(nth(2, ins), 31)):
            return xa_fs_a64_isr_pro(tail(xs), saved_m, 2)
        elif (al_num_eq(phase, 2) and al_eq(op, sym("stp-off")) and al_num_eq(nth(3, ins), 29)):
            r1 = nth(1, ins)
            r2 = nth(2, ins)
            boff = al_wrap((nth(4, ins) * 8))
            m1 = (map_put(saved_m, r1, boff) if (r1 < 31) else saved_m)
            m2 = (map_put(m1, r2, al_wrap((boff + 8))) if (r2 < 31) else m1)
            return xa_fs_a64_isr_pro(tail(xs), m2, 2)
        elif (al_num_eq(phase, 2) and al_eq(op, sym("stur-x")) and al_num_eq(nth(2, ins), 29)):
            return xa_fs_a64_isr_pro(tail(xs), map_put(saved_m, nth(1, ins), nth(3, ins)), 2)
        else:
            return cons(saved_m, xs)

# Walk backward from an AArch64 `(ret)` collecting epilogue restores (`ldp-post`, `mov-rr 31 29`, `ldp-off`, `ldur-x`).
# local
def xa_fs_a64_isr_epi_restores(rev_prev, seen_ldp, seen_mov, rm):
    if (rev_prev is None):
        if (al_truthy(seen_ldp) and al_truthy(seen_mov)):
            return rm
        else:
            return None
    else:
        ins = head(rev_prev)
        op = head(ins)
        if ((not al_truthy(seen_ldp)) and
            al_eq(op, sym("ldp-post")) and
            al_num_eq(nth(1, ins), 29) and
            al_num_eq(nth(2, ins), 30) and
            al_num_eq(nth(3, ins), 31)):
            return xa_fs_a64_isr_epi_restores(tail(rev_prev), True, None, rm)
        elif (al_truthy(seen_ldp) and (not al_truthy(seen_mov)) and al_equal(ins, [sym("mov-rr"), 31, 29])):
            return xa_fs_a64_isr_epi_restores(tail(rev_prev), True, True, rm)
        elif (al_truthy(seen_ldp) and
            al_truthy(seen_mov) and
            al_eq(op, sym("ldp-off")) and
            al_num_eq(nth(3, ins), 29)):
            r1 = nth(1, ins)
            r2 = nth(2, ins)
            boff = al_wrap((nth(4, ins) * 8))
            m1 = (map_put(rm, r1, boff) if (r1 < 31) else rm)
            m2 = (map_put(m1, r2, al_wrap((boff + 8))) if (r2 < 31) else m1)
            return xa_fs_a64_isr_epi_restores(tail(rev_prev), True, True, m2)
        elif (al_truthy(seen_ldp) and
            al_truthy(seen_mov) and
            al_eq(op, sym("ldur-x")) and
            al_num_eq(nth(2, ins), 29)):
            return xa_fs_a64_isr_epi_restores(tail(rev_prev), True, True, map_put(rm, nth(1, ins), nth(3, ins)))
        else:
            if (al_truthy(seen_ldp) and al_truthy(seen_mov)):
                return rm
            else:
                return None

# Verify every bit in `mask` (excluding x0, x29, x30) is saved and restored at identical byte offset.
# local
def xa_fs_a64_isr_mask_ok(mask, r, saved_m, restored_m):
    if (r >= 29):
        return True
    elif ((not al_num_eq(r, 0)) and (not al_num_eq((mask & al_wrap((1 << (r & 63)))), 0))):
        if ((r in saved_m) and (r in restored_m) and al_equal(saved_m.get(r), restored_m.get(r))):
            return xa_fs_a64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)
        else:
            return None
    else:
        return xa_fs_a64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)

# Audit all `(ret)` sites of one AArch64 ISR leaf against its prologue `saved-m` and body `clob` mask.
# local
def xa_fs_audit_a64_isr_rets(xs, fn_nm, clob, saved_m, rev_prev):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        if al_eq(head(ins), sym("ret")):
            rm = xa_fs_a64_isr_epi_restores(rev_prev, None, None, {})
            if ((not (rm is None)) and al_truthy(xa_fs_a64_isr_mask_ok(clob, 0, saved_m, rm))):
                return xa_fs_audit_a64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))
            else:
                raise RuntimeError(("freestanding MIR audit: AArch64 ISR leaf fails to restore clobbered GPRs before ret in " + fn_nm))
        else:
            return xa_fs_audit_a64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))

# True when AArch64 instruction `ins` writes memory through `x29` at a byte offset in ISR `soff-m` (or indexed `x29`).
# local
def xa_fs_a64_clobbers_slot_p(ins, soff_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")):
        return (al_bool(al_num_eq(nth(2, ins), 29)) and al_bool((nth(3, ins) in soff_m)))
    elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")):
        return (al_bool(al_num_eq(nth(2, ins), 29)) and al_bool((al_wrap((nth(3, ins) * 8)) in soff_m)))
    elif al_equal(__xar_case_k, sym("stp-off")):
        return (
            (
                lambda boff:
                    (al_bool((boff in soff_m)) or al_bool((al_wrap((boff + 8)) in soff_m)))
            )(al_wrap((nth(4, ins) * 8)))
            if al_num_eq(nth(3, ins), 29)
            else None
        )
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        return al_bool(al_num_eq(nth(2, ins), 29))
    else:
        return None

# Check AArch64 `sp` (31) and `x29` (29) frame/red-zone bounds for one memory instruction `ins`.
# local
def xa_fs_a64_check_rz(ins, framed, depth, fn_nm):
    op = head(ins)
    if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("ldursw-x")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("ldursh-x")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("ldursb-x")) else None))(op)):
        b = nth(2, ins)
        off = nth(3, ins)
        if (al_num_eq(b, 31) and (off < 0)):
            raise RuntimeError(("freestanding MIR audit: AArch64 red-zone access below sp in " + fn_nm))
        elif (al_num_eq(b, 29) and ((not al_truthy(framed)) or (off < al_wrap((0 - depth))))):
            raise RuntimeError(("freestanding MIR audit: AArch64 out-of-frame x29 access in " + fn_nm))
        else:
            return True
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("ldp-off")) else None))(op)):
        b = nth(3, ins)
        boff = al_wrap((nth(4, ins) * 8))
        if (al_num_eq(b, 31) and (boff < 0)):
            raise RuntimeError(("freestanding MIR audit: AArch64 negative stp-off/ldp-off on sp in " + fn_nm))
        elif (al_num_eq(b, 29) and ((not al_truthy(framed)) or (boff < al_wrap((0 - depth))))):
            raise RuntimeError(("freestanding MIR audit: AArch64 out-of-frame x29 stp-off/ldp-off in " + fn_nm))
        else:
            return True
    elif (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("str-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) else None))(op)) and
        (al_num_eq(nth(2, ins), 31) or al_num_eq(nth(2, ins), 29))):
        raise RuntimeError(("freestanding MIR audit: AArch64 indexed access on sp/x29 forbidden in " + fn_nm))
    else:
        return True

# Audit one AArch64 leaf's MIR against positive opcode allowlist, x28/x18 bans, sp/x29 red-zone, ISR slots, trap ABI, and targets.
# local
def xa_fs_audit_a64_fn_loop(xs, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, framed, depth, max_depth, clob, soff_m, body_xs):
    if (xs is None):
        return clob
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        in_body = (al_bool((not al_truthy(isr_p))) or (al_bool((body_xs is None)) or al_eq(xs, body_xs)))
        next_body = (None if (al_truthy(isr_p) and pairp(body_xs) and al_eq(xs, body_xs)) else body_xs)
        _op_ok = (True if al_truthy(xa_fs_a64_op_base_p(op)) else ((
            True
            if (al_truthy(allow_fp) and (not al_truthy(isr_p)))
            else raise_err(("freestanding MIR audit: AArch64 FP/SIMD op forbidden in " + fn_nm))
        ) if al_truthy(xa_fs_a64_op_fp_p(op)) else ((
            True
            if al_truthy(allow_priv)
            else raise_err(("freestanding MIR audit: privileged AArch64 op " + (str(op) + (" requires --allow-priv-isa in " + fn_nm))))
        ) if al_truthy(xa_fs_a64_priv_ok_p(ins)) else raise_err(("freestanding MIR audit: disallowed AArch64 opcode " + (str(op) + (" in " + fn_nm)))))))
        gops = xa_fs_a64_gpr_ops(ins)
        _x28 = (
            raise_err(("freestanding MIR audit: TC register x28 forbidden in " + fn_nm))
            if al_truthy(xa_fs_int_in_p(gops, 28))
            else True
        )
        _x18 = (
            raise_err(("freestanding MIR audit: x18 forbidden in (attrs isr) leaf " + fn_nm))
            if (al_truthy(isr_p) and al_truthy(xa_fs_int_in_p(gops, 18)))
            else True
        )
        framed1 = (framed if al_truthy(framed) else al_equal(ins, [sym("mov-rr"), 29, 31]))
        depth1 = (0 if al_equal(ins, [sym("mov-rr"), 29, 31]) else (al_wrap((depth + (al_wrap((nth(3, ins) << 12)) if al_eq(op, sym("sub-i12")) else nth(3, ins)))) if ((al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12"))) and
            al_num_eq(nth(1, ins), 31) and
            al_num_eq(nth(2, ins), 31)) else ((
            lambda d:
                (al_wrap((depth - d)) if (depth >= d) else 0)
        )((al_wrap((nth(3, ins) << 12)) if al_eq(op, sym("add-i12")) else nth(3, ins))) if ((al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) and
            al_num_eq(nth(1, ins), 31) and
            al_num_eq(nth(2, ins), 31)) else (0 if al_equal(ins, [sym("mov-rr"), 31, 29]) else depth))))
        md1 = (depth1 if (depth1 > max_depth) else max_depth)
        _rz = xa_fs_a64_check_rz(ins, framed1, md1, fn_nm)
        _isrw = (
            raise_err(("freestanding MIR audit: AArch64 ISR body overwrites saved GPR slot in " + fn_nm))
            if (al_truthy(isr_p) and al_truthy(in_body) and al_truthy(xa_fs_a64_clobbers_slot_p(ins, soff_m)))
            else True
        )
        _tgt = (lambda __xar_k: ((
            True
            if ((nth(1, ins) in loc_m) or
                ((not al_truthy(ext_trap_p)) and al_equal(nth(1, ins), "rt_prim_oob")))
            else raise_err(("freestanding MIR audit: disallowed AArch64 branch target " + (str(nth(1, ins)) + (" in " + fn_nm))))
        ) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) else ((
            True
            if ((nth(2, ins) in loc_m) or
                ((not al_truthy(ext_trap_p)) and al_equal(nth(2, ins), "rt_prim_oob")))
            else raise_err(("freestanding MIR audit: disallowed AArch64 cond-branch target " + (str(nth(2, ins)) + (" in " + fn_nm))))
        ) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) else ((
            True
            if ((nth(3, ins) in loc_m) or
                ((not al_truthy(ext_trap_p)) and al_equal(nth(3, ins), "rt_prim_oob")))
            else raise_err(("freestanding MIR audit: disallowed AArch64 tbz/tbnz target " + (str(nth(3, ins)) + (" in " + fn_nm))))
        ) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) else ((
            lambda t0:
                (raise_err(("freestanding MIR audit: disallowed AArch64 bl target " + (str(t0) + (" in " + fn_nm)))) if (not (t0 in call_m)) else ((
                    True
                    if (pairp(r1) and al_equal(head(r1), [sym("brk"), 0]))
                    else raise_err(("freestanding MIR audit: external bl rt_prim_oob missing trailing (brk 0) in " + fn_nm))
                ) if (al_truthy(ext_trap_p) and al_equal(t0, "rt_prim_oob")) else True))
        )(nth(1, ins)) if al_equal(__xar_k, sym("bl")) else True)))))(op)
        clob1 = xa_fs_add_reg_bits(xa_fs_a64_def_gprs(ins), clob)
        return xa_fs_audit_a64_fn_loop(r1, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, framed1, depth1, md1, clob1, soff_m, next_body)

# Audit all AArch64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
# local
def xa_fs_audit_a64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p):
    if ((irs is None) and (leaves is None)):
        return True
    elif ((irs is None) or (leaves is None)):
        raise RuntimeError("freestanding MIR audit: AArch64 compiled leaf count does not match source leaf metadata")
    else:
        ir = head(irs)
        lf = head(leaves)
        fn_nm = nth(0, lf)
        isr_p = nth(4, lf)
        _pair = (
            True
            if (pairp(ir) and al_eq(head(head(ir)), sym("lbl")) and al_equal(nth(1, head(ir)), fn_nm))
            else raise_err(("freestanding MIR audit: AArch64 leaf entry label mismatch for " + fn_nm))
        )
        loc_m = xa_fs_a64_local_lbls(ir, {})
        pro = (xa_fs_a64_isr_pro(ir, {}, 0) if al_truthy(isr_p) else None)
        saved_m = (head(pro) if al_truthy(isr_p) else {})
        soff_m = (xa_fs_saved_off_set(map_keys(saved_m), saved_m, {}) if al_truthy(isr_p) else {})
        body_xs = (tail(pro) if al_truthy(isr_p) else None)
        clob = xa_fs_audit_a64_fn_loop(ir, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, None, 0, 0, 0, soff_m, body_xs)
        _isr = (True if (not al_truthy(isr_p)) else xa_fs_audit_a64_isr_rets(ir, fn_nm, clob, saved_m, None))
        return xa_fs_audit_a64_mir(tail(irs), tail(leaves), call_m, allow_priv, allow_fp, ext_trap_p)

# Mandatory strict positive final-MIR audit for both x86-64 and AArch64 freestanding targets.
def xa_fs_audit_mir(irs, leaves, isa, call_m, allow_priv, allow_fp, ext_trap_p):
    if al_equal(isa, "x86-64"):
        return xa_fs_audit_x64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p)
    else:
        return xa_fs_audit_a64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p)

# Strip backend alignment directives from an x86-64 leaf IR list, keeping only the FIRST internal `(51)` (`align16`,
# downgrading `(191)` to `(51)`) after the leaf entry label when `keep-a16` is true (`-O2` with `--leaf-align >= 16`).
# local
def xa_fs_x64_strip_align(xs, keep_a16, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 50):
            return xa_fs_x64_strip_align(tail(xs), keep_a16, acc)
        elif (al_num_eq(op, 51) or al_num_eq(op, 191)):
            if (al_truthy(keep_a16) and pairp(acc)):
                return xa_fs_x64_strip_align(tail(xs), None, cons([51], acc))
            else:
                return xa_fs_x64_strip_align(tail(xs), keep_a16, acc)
        else:
            return xa_fs_x64_strip_align(tail(xs), keep_a16, cons(ins, acc))

# Return the first x86-64 MIR instruction in `xs` that is not a flag-non-reading label/move/load/lea/pop/shift, or `nil`.
# local
def xa_fs_x64_next_real(xs):
    if (xs is None):
        return None
    else:
        op = head(head(xs))
        if (al_num_eq(op, 0) or
            al_num_eq(op, 1) or
            al_num_eq(op, 2) or
            al_num_eq(op, 4) or
            al_num_eq(op, 14) or
            al_num_eq(op, 19) or
            al_num_eq(op, 34) or
            al_num_eq(op, 35) or
            al_num_eq(op, 36) or
            al_num_eq(op, 57) or
            al_num_eq(op, 58) or
            al_num_eq(op, 67) or
            al_num_eq(op, 141) or
            al_num_eq(op, 148)):
            return xa_fs_x64_next_real(tail(xs))
        else:
            return head(xs)

# True when x86-64 MIR instruction `ins` unconditionally overwrites arithmetic flags or returns (`21`).
# Shifts are excluded because a 0-count shift leaves EFLAGS unchanged.
# local
def xa_fs_x64_flags_dead_p(ins):
    if (ins is None):
        return None
    else:
        op = head(ins)
        return (
            al_bool(al_num_eq(op, 10)) or
            (
                al_bool(al_num_eq(op, 11)) or
                (
                    al_bool(al_num_eq(op, 12)) or
                    (
                        al_bool(al_num_eq(op, 13)) or
                        (
                            al_bool(al_num_eq(op, 21)) or
                            (
                                al_bool(al_num_eq(op, 22)) or
                                (
                                    al_bool(al_num_eq(op, 23)) or
                                    (
                                        al_bool(al_num_eq(op, 24)) or
                                        (
                                            al_bool(al_num_eq(op, 26)) or
                                            (
                                                al_bool(al_num_eq(op, 27)) or
                                                (al_bool(al_num_eq(op, 28)) or (al_bool(al_num_eq(op, 31)) or al_bool(al_num_eq(op, 77))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )

# Strength-reduce `(77 d s 10) (23 d r)` -> two 1-cycle `lea-sib`s, fold `(14 t r disp) (187 d1 b1 t) (187 t b2 t)` ->
# direct displaced SIB loads (when folded disp fits signed imm32), fold `(35 r 3) (34 r 3)` -> `(31 r -8)`,
# `(34 r 1) (12 r 1)` -> `(148 r r r 0 -1)`, shrink `(31 r 255)` -> `(141 r)`, and `(33 r -1)` -> `(62 r)` when flags dead.
# local
def xa_fs_x64_peep_mul10(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        al_truthy((
            lambda i0, i1, i2:
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    lambda dp:
                                                                        (
                                                                            xa_air_opt_kb_imm32_p((xa_idx_disp(i2) + dp))
                                                                            if al_truthy(xa_air_opt_kb_imm32_p((xa_idx_disp(i1) + dp)))
                                                                            else None
                                                                        )
                                                                )(nth(3, i0))
                                                                if (not al_num_eq(nth(2, i0), 4))
                                                                else None
                                                            )
                                                            if (not al_num_eq(nth(2, i0), nth(1, i0)))
                                                            else None
                                                        )
                                                        if (not al_num_eq(nth(1, i1), nth(2, i0)))
                                                        else None
                                                    )
                                                    if (not al_num_eq(nth(1, i1), nth(1, i0)))
                                                    else None
                                                )
                                                if (not al_num_eq(nth(2, i2), nth(1, i0)))
                                                else None
                                            )
                                            if (not al_num_eq(nth(2, i1), nth(1, i0)))
                                            else None
                                        )
                                        if al_num_eq(nth(1, i2), nth(1, i0))
                                        else None
                                    )
                                    if al_num_eq(nth(3, i2), nth(1, i0))
                                    else None
                                )
                                if al_num_eq(nth(3, i1), nth(1, i0))
                                else None
                            )
                            if al_num_eq(head(i2), 187)
                            else None
                        )
                        if al_num_eq(head(i1), 187)
                        else None
                    )
                    if al_num_eq(head(i0), 14)
                    else None
                )
        )(head(xs), nth(1, xs), nth(2, xs)))):
        i0 = head(xs)
        i1 = nth(1, xs)
        i2 = nth(2, xs)
        treg = nth(1, i0)
        r = nth(2, i0)
        dp = nth(3, i0)
        d1 = (xa_idx_disp(i1) + dp)
        d2 = (xa_idx_disp(i2) + dp)
        return xa_fs_x64_peep_mul10(tail(tail(tail(xs))), cons([187, treg, nth(2, i2), r, d2], cons([187, nth(1, i1), nth(2, i1), r, d1], acc)))
    elif (pairp(tail(xs)) and
        al_truthy((
            lambda i0, i1:
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail(xs))))
                                            if (not al_num_eq(nth(2, i1), nth(1, i0)))
                                            else None
                                        )
                                        if (not al_num_eq(nth(2, i0), 4))
                                        else None
                                    )
                                    if (not al_num_eq(nth(1, i0), 4))
                                    else None
                                )
                                if al_num_eq(nth(1, i1), nth(1, i0))
                                else None
                            )
                            if al_num_eq(head(i1), 23)
                            else None
                        )
                        if al_num_eq(nth(3, i0), 10)
                        else None
                    )
                    if al_num_eq(head(i0), 77)
                    else None
                )
        )(head(xs), nth(1, xs)))):
        i0 = head(xs)
        i1 = nth(1, xs)
        d = nth(1, i0)
        s = nth(2, i0)
        r = nth(2, i1)
        return xa_fs_x64_peep_mul10(tail(tail(xs)), cons([148, d, r, d, 1, 0], cons([148, d, s, s, 2, 0], acc)))
    elif (pairp(tail(xs)) and
        al_truthy((
            lambda i0, i1:
                (
                    (
                        (
                            (
                                (
                                    xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail(xs))))
                                    if al_num_eq(nth(2, i1), 3)
                                    else None
                                )
                                if al_num_eq(nth(2, i0), 3)
                                else None
                            )
                            if al_num_eq(nth(1, i0), nth(1, i1))
                            else None
                        )
                        if al_num_eq(head(i1), 34)
                        else None
                    )
                    if al_num_eq(head(i0), 35)
                    else None
                )
        )(head(xs), nth(1, xs)))):
        return xa_fs_x64_peep_mul10(tail(tail(xs)), cons([31, nth(1, head(xs)), -8], acc))
    elif (pairp(tail(xs)) and
        al_truthy((
            lambda i0, i1:
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail(xs))))
                                        if (not al_num_eq(nth(1, i0), 4))
                                        else None
                                    )
                                    if al_num_eq(nth(2, i1), 1)
                                    else None
                                )
                                if al_num_eq(nth(2, i0), 1)
                                else None
                            )
                            if al_num_eq(nth(1, i0), nth(1, i1))
                            else None
                        )
                        if al_num_eq(head(i1), 12)
                        else None
                    )
                    if al_num_eq(head(i0), 34)
                    else None
                )
        )(head(xs), nth(1, xs)))):
        r = nth(1, head(xs))
        return xa_fs_x64_peep_mul10(tail(tail(xs)), cons([148, r, r, r, 0, -1], acc))
    elif (((al_num_eq(head(head(xs)), 28) and al_num_eq(nth(1, head(xs)), nth(2, head(xs)))) or
            (al_num_eq(head(head(xs)), 10) and al_num_eq(nth(2, head(xs)), 0))) and
        (xa_list_len(xs) >= 8) and
        al_truthy((
            lambda r:
                (
                    lambda i1:
                        (
                            lambda i2:
                                (
                                    lambda i3:
                                        (
                                            lambda i4:
                                                (
                                                    lambda i5:
                                                        (
                                                            lambda i6:
                                                                (
                                                                    lambda tail7:
                                                                        (
                                                                            lambda i7:
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            (
                                                                                                                                (
                                                                                                                                    (
                                                                                                                                        (
                                                                                                                                            (
                                                                                                                                                (
                                                                                                                                                    xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail7)))
                                                                                                                                                    if (al_equal(nth(1, i7), "e") or
                                                                                                                                                        al_equal(nth(1, i7), "ne") or
                                                                                                                                                        al_equal(nth(1, i7), "z") or
                                                                                                                                                        al_equal(nth(1, i7), "nz"))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_num_eq(head(i7), 76)
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if pairp(i7)
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if (not al_num_eq(nth(2, i6), r))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_num_eq(nth(1, i6), r)
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_num_eq(head(i6), 1)
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if ((al_num_eq(head(i5), 28) and al_num_eq(nth(1, i5), r) and al_num_eq(nth(2, i5), r)) or
                                                                                                                                (al_num_eq(head(i5), 10) and al_num_eq(nth(1, i5), r) and al_num_eq(nth(2, i5), 0)))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_num_eq(nth(1, i4), nth(1, i3))
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_num_eq(head(i4), 61)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if (not al_num_eq(nth(2, i3), r))
                                                                                                                else None
                                                                                                            )
                                                                                                            if (not al_num_eq(nth(1, i3), r))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_num_eq(head(i3), 1)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(nth(1, i2), r)
                                                                                                    else None
                                                                                                )
                                                                                                if al_num_eq(head(i2), 141)
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(nth(2, i1), r)
                                                                                            else None
                                                                                        )
                                                                                        if (al_equal(nth(1, i1), "ne") or al_equal(nth(1, i1), "nz"))
                                                                                        else None
                                                                                    )
                                                                                    if al_num_eq(head(i1), 140)
                                                                                    else None
                                                                                )
                                                                        )(head(tail7))
                                                                )(tail(tail(tail(tail(tail(tail(tail(xs))))))))
                                                        )(nth(6, xs))
                                                )(nth(5, xs))
                                        )(nth(4, xs))
                                )(nth(3, xs))
                        )(nth(2, xs))
                )(nth(1, xs))
        )(nth(1, head(xs))))):
        return xa_fs_x64_peep_mul10(tail(tail(tail(xs))), acc)
    elif (al_num_eq(head(head(xs)), 31) and
        al_num_eq(nth(2, head(xs)), 255) and
        al_truthy(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(xs))))):
        return xa_fs_x64_peep_mul10(tail(xs), cons([141, nth(1, head(xs))], acc))
    elif (al_num_eq(head(head(xs)), 33) and
        al_num_eq(nth(2, head(xs)), -1) and
        al_truthy(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(xs))))):
        return xa_fs_x64_peep_mul10(tail(xs), cons([62, nth(1, head(xs))], acc))
    else:
        return xa_fs_x64_peep_mul10(tail(xs), cons(head(xs), acc))

# True when instruction list `xs` begins with a cold inline OOB trap stub `[(18 5)(1 5 4)|(12 4 8)] (9 "rt_prim_oob") (75)`.
# Returns the tail after `(75)`, or `'no` when `xs` is not a pure trap stub.
# local
def xa_fs_x64_oob_stub_tail(xs):
    if (pairp(xs) and
        pairp(tail(xs)) and
        al_equal(head(xs), [9, "rt_prim_oob"]) and
        al_equal(nth(1, xs), [75])):
        return tail(tail(xs))
    elif (pairp(xs) and
        pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        al_equal(head(xs), [12, 4, 8]) and
        al_equal(nth(1, xs), [9, "rt_prim_oob"]) and
        al_equal(nth(2, xs), [75])):
        return tail(tail(tail(xs)))
    elif (pairp(xs) and
        pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        pairp(tail(tail(tail(xs)))) and
        al_equal(head(xs), [18, 5]) and
        al_equal(nth(1, xs), [1, 5, 4]) and
        al_equal(nth(2, xs), [9, "rt_prim_oob"]) and
        al_equal(nth(3, xs), [75])):
        return tail(tail(tail(tail(xs))))
    else:
        return sym("no")

# Collect local label -> `'oob` for every cold OOB trap stub block (only valid when inline trap mode is active).
# local
def xa_fs_x64_find_oob_lbls(xs, prev_term, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_truthy(prev_term) and
            al_num_eq(op, 0) and
            numberp(nth(1, ins)) and
            (not al_eq(xa_fs_x64_oob_stub_tail(r1), sym("no")))):
            return xa_fs_x64_find_oob_lbls(xa_fs_x64_oob_stub_tail(r1), True, map_put(m, nth(1, ins), True))
        else:
            return xa_fs_x64_find_oob_lbls(r1, (
                al_bool(al_num_eq(op, 7)) or
                (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 21)) or al_bool(al_num_eq(op, 75))))
            ), m)

# Retarget branches to OOB stub labels in `oob-m` directly to `"rt_prim_oob"` (using rel32 opcodes 5/7) and drop stubs.
# local
def xa_fs_x64_fold_inline_oob(xs, oob_m, prev_term, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_truthy(prev_term) and al_num_eq(op, 0) and numberp(nth(1, ins)) and (nth(1, ins) in oob_m)):
            return xa_fs_x64_fold_inline_oob(xa_fs_x64_oob_stub_tail(r1), oob_m, True, acc)
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in oob_m)):
            return xa_fs_x64_fold_inline_oob(r1, oob_m, None, cons([5, nth(1, ins), "rt_prim_oob"], acc))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in oob_m)):
            return xa_fs_x64_fold_inline_oob(r1, oob_m, True, cons([7, "rt_prim_oob"], acc))
        else:
            return xa_fs_x64_fold_inline_oob(r1, oob_m, (
                al_bool(al_num_eq(op, 7)) or
                (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 21)) or al_bool(al_num_eq(op, 75))))
            ), cons(ins, acc))

# Extract a 1..10-instruction return stub ending in `(21)` (`ret`) as `(stub-list . tail)`, or `nil` if not a short stub.
# local
def xa_fs_x64_ret_stub(xs, k, acc):
    if ((xs is None) or (k > 10)):
        return None
    elif al_equal(head(xs), [21]):
        return cons(reverse(cons([21], acc)), tail(xs))
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 0)) or
                (
                    al_bool(al_num_eq(op, 5)) or
                    (
                        al_bool(al_num_eq(op, 6)) or
                        (
                            al_bool(al_num_eq(op, 7)) or
                            (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 9)) or al_bool(al_num_eq(op, 75))))
                        )
                    )
                )
            )
    )(head(head(xs)))):
        return None
    else:
        return xa_fs_x64_ret_stub(tail(xs), al_wrap((k + 1)), cons(head(xs), acc))

# Collect duplicate short return-stub labels into `dup-m` (`dup-lbl -> first-lbl`) for tail-merging.
# Fallthrough stubs may serve as canonical targets (`seen-m`); only unreachable-predecessor duplicates are dropped.
# local
def xa_fs_x64_find_dup_rets(xs, prev_term, seen_m, dup_m):
    if (xs is None):
        return dup_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 0) and numberp(nth(1, ins))):
            st = xa_fs_x64_ret_stub(r1, 0, None)
            if (st is None):
                return xa_fs_x64_find_dup_rets(r1, None, seen_m, dup_m)
            else:
                key = format_sexp(head(st))
                lbl = nth(1, ins)
                if (al_truthy(prev_term) and (key in seen_m)):
                    return xa_fs_x64_find_dup_rets(tail(st), True, seen_m, map_put(dup_m, lbl, seen_m.get(key)))
                elif (not (key in seen_m)):
                    return xa_fs_x64_find_dup_rets(tail(st), True, map_put(seen_m, key, lbl), dup_m)
                else:
                    return xa_fs_x64_find_dup_rets(tail(st), True, seen_m, dup_m)
        else:
            return xa_fs_x64_find_dup_rets(r1, (
                al_bool(al_num_eq(op, 7)) or
                (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 21)) or al_bool(al_num_eq(op, 75))))
            ), seen_m, dup_m)

# Rewrite jumps/jccs targeting duplicate return stubs in `dup-m` to their canonical label and drop the duplicate stubs.
# local
def xa_fs_x64_merge_dup_rets(xs, dup_m, prev_term, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_truthy(prev_term) and al_num_eq(op, 0) and numberp(nth(1, ins)) and (nth(1, ins) in dup_m)):
            st = xa_fs_x64_ret_stub(r1, 0, None)
            return xa_fs_x64_merge_dup_rets((r1 if (st is None) else tail(st)), dup_m, True, acc)
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in dup_m)):
            return xa_fs_x64_merge_dup_rets(r1, dup_m, None, cons([5, nth(1, ins), dup_m.get(nth(2, ins))], acc))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in dup_m)):
            tgt = dup_m.get(nth(1, ins))
            if (pairp(r1) and al_num_eq(head(head(r1)), 0) and al_equal(nth(1, head(r1)), tgt)):
                return xa_fs_x64_merge_dup_rets(r1, dup_m, None, acc)
            else:
                return xa_fs_x64_merge_dup_rets(r1, dup_m, True, cons([7, tgt], acc))
        else:
            return xa_fs_x64_merge_dup_rets(r1, dup_m, (
                al_bool(al_num_eq(op, 7)) or
                (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 21)) or al_bool(al_num_eq(op, 75))))
            ), cons(ins, acc))

# Find the maximum integer local label in `xs` (so synthetic labels for fallthrough return-stub merging never collide).
# local
def xa_fs_x64_max_lbl(xs, mx):
    if (xs is None):
        return mx
    else:
        ins = head(xs)
        return xa_fs_x64_max_lbl(tail(xs), (
            nth(1, ins)
            if (al_num_eq(head(ins), 0) and numberp(nth(1, ins)) and (nth(1, ins) > mx))
            else mx
        ))

# Find the maximum integer local label across all x86-64 leaf IR lists in `irs`.
# local
def xa_fs_x64_max_lbl_all(irs, mx):
    if (irs is None):
        return mx
    else:
        return xa_fs_x64_max_lbl_all(tail(irs), xa_fs_x64_max_lbl(head(irs), mx))

# Insert synthetic labels before unlabeled 1..3-instruction fallthrough return stubs after conditional branches
# so duplicate labeled return stubs can tail-merge into them; returns `(cons rewritten-ir next-lbl)`.
# local
def xa_fs_x64_label_fallthrough_rets(xs, next_lbl, acc):
    if (xs is None):
        return cons(reverse(acc), next_lbl)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            pairp(r1) and
            (not al_num_eq(head(head(r1)), 0)) and
            (not (xa_fs_x64_ret_stub(r1, 0, None) is None))):
            return xa_fs_x64_label_fallthrough_rets(r1, al_wrap((next_lbl + 1)), cons([0, next_lbl], cons(ins, acc)))
        else:
            return xa_fs_x64_label_fallthrough_rets(r1, next_lbl, cons(ins, acc))

# True when x86-64 MIR opcode `op` is a pure register/ALU op safe to inline across a 1..2-insn jmp trampoline.
# local
def xa_fs_x64_tramp_op_p(op):
    return (
        al_bool(al_num_eq(op, 1)) or
        (
            al_bool(al_num_eq(op, 4)) or
            (
                al_bool(al_num_eq(op, 11)) or
                (
                    al_bool(al_num_eq(op, 12)) or
                    (
                        al_bool(al_num_eq(op, 14)) or
                        (
                            al_bool(al_num_eq(op, 23)) or
                            (
                                al_bool(al_num_eq(op, 24)) or
                                (
                                    al_bool(al_num_eq(op, 25)) or
                                    (
                                        al_bool(al_num_eq(op, 26)) or
                                        (
                                            al_bool(al_num_eq(op, 27)) or
                                            (
                                                al_bool(al_num_eq(op, 31)) or
                                                (al_bool(al_num_eq(op, 32)) or (al_bool(al_num_eq(op, 33)) or al_bool(al_num_eq(op, 163))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when `l` is a local intra-leaf MIR label (integer or non-entry/non-trap string).
# local
def xa_fs_x64_loc_lbl_p(l, entry):
    return (
        numberp(l) or
        (
            stringp(l) and
            (al_bool((not al_equal(l, entry))) and al_bool((not al_equal(l, "rt_prim_oob"))))
        )
    )

# Match 1..2 pure ops followed by `(7|8 L2)` after label `lbl`, returning `(ops-list . L2)` or `nil`.
# local
def xa_fs_x64_tramp_body(xs, lbl, entry, n, acc):
    if ((xs is None) or (n > 2)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((n > 0) and
            (al_num_eq(op, 7) or al_num_eq(op, 8)) and
            al_truthy(xa_fs_x64_loc_lbl_p(nth(1, ins), entry)) and
            (not al_equal(nth(1, ins), lbl))):
            return cons(reverse(acc), nth(1, ins))
        elif al_truthy(xa_fs_x64_tramp_op_p(op)):
            return xa_fs_x64_tramp_body(tail(xs), lbl, entry, al_wrap((n + 1)), cons(ins, acc))
        else:
            return None

# Collect local labels `L -> (ops . L2)` that are 1..2-instruction unconditional-jump trampolines.
# local
def xa_fs_x64_find_tramps(xs, entry, tm):
    if (xs is None):
        return tm
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_num_eq(head(ins), 0) and al_truthy(xa_fs_x64_loc_lbl_p(nth(1, ins), entry))):
            tb = xa_fs_x64_tramp_body(r1, nth(1, ins), entry, 0, None)
            return xa_fs_x64_find_tramps(r1, entry, (tm if (tb is None) else map_put(tm, nth(1, ins), tb)))
        else:
            return xa_fs_x64_find_tramps(r1, entry, tm)

# Inline 1..2-instruction jmp trampolines at `(7|8 L)` sites so double-jump chains collapse to one jump.
# local
def xa_fs_x64_thread_jmps(xs, tm, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in tm)):
            tb = tm.get(nth(1, ins))
            ops = head(tb)
            tgt = tail(tb)
            return xa_fs_x64_thread_jmps(r1, tm, cons([7, tgt], xa_rev_prepend(ops, acc)))
        else:
            return xa_fs_x64_thread_jmps(r1, tm, cons(ins, acc))

# Collect loop-latch labels `L_lat -> (cmp-ins cc L_body L_exit)` where `(0 L_lat)` is `(cmp/test); (jcc L_body); (0 L_exit)`.
# local
def xa_fs_x64_find_latches(xs, entry, lm):
    if (xs is None):
        return lm
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_num_eq(head(ins), 0) and
            al_truthy(xa_fs_x64_loc_lbl_p(nth(1, ins), entry)) and
            pairp(r1) and
            pairp(tail(r1)) and
            pairp(tail(tail(r1)))):
            cins = head(r1)
            cop = head(cins)
            jins = head(tail(r1))
            jop = head(jins)
            eins = head(tail(tail(r1)))
            if ((al_num_eq(cop, 10) or al_num_eq(cop, 22) or al_num_eq(cop, 28)) and
                (al_num_eq(jop, 5) or al_num_eq(jop, 6)) and
                al_truthy(xa_be_x64_invertible_cc_p(nth(1, jins))) and
                al_truthy(xa_fs_x64_loc_lbl_p(nth(2, jins), entry)) and
                al_num_eq(head(eins), 0) and
                al_truthy(xa_fs_x64_loc_lbl_p(nth(1, eins), entry))):
                return xa_fs_x64_find_latches(r1, entry, map_put(lm, nth(1, ins), [cins, nth(1, jins), nth(2, jins), nth(1, eins)]))
            else:
                return xa_fs_x64_find_latches(r1, entry, lm)
        else:
            return xa_fs_x64_find_latches(r1, entry, lm)

# Return the local label of the first non-alignment instruction in `xs` if it is `(0 L)`, else `nil`.
# local
def xa_fs_x64_next_lbl(xs, entry):
    if (xs is None):
        return None
    else:
        op = head(head(xs))
        if (al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_fs_x64_next_lbl(tail(xs), entry)
        elif (al_num_eq(op, 0) and al_truthy(xa_fs_x64_loc_lbl_p(nth(1, head(xs)), entry))):
            return nth(1, head(xs))
        else:
            return None

# Invert top-tested loop entry `(7|8 L_lat)` immediately before `[align] (0 L_body)` into `cmp; (5 inv-cc L_exit)` fallthrough.
# local
def xa_fs_x64_invert_prehead(xs, entry, lm, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in lm)):
            lat = lm.get(nth(1, ins))
            nl = xa_fs_x64_next_lbl(r1, entry)
            if ((not (nl is None)) and al_equal(nl, nth(2, lat))):
                return xa_fs_x64_invert_prehead(r1, entry, lm, cons([5, xa_be_x64_invert_cc(nth(1, lat)), nth(3, lat)], cons(nth(0, lat), acc)))
            else:
                return xa_fs_x64_invert_prehead(r1, entry, lm, cons(ins, acc))
        else:
            return xa_fs_x64_invert_prehead(r1, entry, lm, cons(ins, acc))

# Apply freestanding `-O2` x86-64 MIR cleanup using module-unique `next-lbl`; returns `(cons cleaned-ir next-lbl')`.
# local
def xa_fs_x64_o2_clean(ir, ext_trap_p, next_lbl):
    a = xa_fs_x64_peep_mul10(ir, None)
    b = (
        a
        if al_truthy(ext_trap_p)
        else (
            lambda om:
                (a if al_num_eq(al_len(om), 0) else xa_fs_x64_fold_inline_oob(a, om, None, None))
        )(xa_fs_x64_find_oob_lbls(a, None, {}))
    )
    lr = xa_fs_x64_label_fallthrough_rets(b, next_lbl, None)
    b1 = head(lr)
    nl1 = tail(lr)
    dm = xa_fs_x64_find_dup_rets(b1, None, {}, {})
    if al_num_eq(al_len(dm), 0):
        return cons(b, next_lbl)
    else:
        return cons(xa_fs_x64_merge_dup_rets(b1, dm, None, None), nl1)

# Run post-strip `-O2` jump-trampoline threading and top-tested loop-preheader inversion on normalized x86-64 MIR.
# local
def xa_fs_x64_o2_post_norm(ir):
    entry = (nth(1, head(ir)) if (pairp(ir) and al_num_eq(head(head(ir)), 0)) else "")
    tm = xa_fs_x64_find_tramps(ir, entry, {})
    a = (ir if al_num_eq(al_len(tm), 0) else xa_fs_x64_thread_jmps(ir, tm, None))
    lm = xa_fs_x64_find_latches(a, entry, {})
    if al_num_eq(al_len(lm), 0):
        return a
    else:
        return xa_fs_x64_invert_prehead(a, entry, lm, None)

# Peephole, preserve call-traps under `ext-trap-p`, strip disallowed internal alignments, and relax each x86-64 leaf
# independently using module-unique synthetic labels (never colliding across leaves in `--emit-mir`).
# local
def xa_fs_x64_prep_leaves(irs, cmod, o2_p, ext_trap_p, leaf_align, next_lbl, acc):
    if (irs is None):
        return reverse(acc)
    else:
        ir0 = head(irs)
        cr = (
            xa_fs_x64_o2_clean(xa_peephole_o2(ir0), ext_trap_p, next_lbl)
            if al_truthy(o2_p)
            else cons(xa_peephole_for_mod(ir0, cmod), next_lbl)
        )
        ir1 = head(cr)
        nl1 = tail(cr)
        keep_a16 = (al_bool((leaf_align >= 16)) if al_truthy(o2_p) else None)
        ir2a = xa_be_x64_peep_keep_call_trap(xa_fs_x64_strip_align(xa_norm_insts(ir1), keep_a16, None), ext_trap_p)
        ir2 = (xa_fs_x64_o2_post_norm(ir2a) if al_truthy(o2_p) else ir2a)
        rel = xa_relax_code_chunk(ir2, 0, 0, None)
        return xa_fs_x64_prep_leaves(tail(irs), cmod, o2_p, ext_trap_p, leaf_align, nl1, cons(cons(nth(0, rel), nth(2, rel)), acc))

# Strip all backend alignment directives (`align8`/`align16`/`align32`) from an AArch64 leaf IR list.
# local
def xa_fs_a64_strip_align(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        op = head(head(xs))
        if (al_eq(op, sym("align8")) or al_eq(op, sym("align16")) or al_eq(op, sym("align32"))):
            return xa_fs_a64_strip_align(tail(xs), acc)
        else:
            return xa_fs_a64_strip_align(tail(xs), cons(head(xs), acc))

# Return actual encoded byte length of one AArch64 MIR instruction (`0` for `lbl`, `8` for `*-far` branches, `4` otherwise).
# local
def xa_fs_a64_inst_size(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("lbl")):
        return 0
    elif al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return 8
    else:
        return 4

# Sum exact byte lengths of all instructions in an AArch64 leaf IR list.
# local
def xa_fs_a64_inst_bytes(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_fs_a64_inst_bytes(tail(xs), al_wrap((acc + xa_fs_a64_inst_size(head(xs)))))

# Prepare AArch64 leaves by stripping internal alignment directives and recording exact non-padded byte sizes.
# local
def xa_fs_a64_prep_leaves(irs, acc):
    if (irs is None):
        return reverse(acc)
    else:
        ir1 = xa_fs_a64_strip_align(head(irs), None)
        return xa_fs_a64_prep_leaves(tail(irs), cons(cons(xa_fs_a64_inst_bytes(ir1, 0), ir1), acc))

# True when any instruction in `irs` (list of leaf IR lists) references `"rt_prim_oob"`.
# local
def xa_fs_ir_uses_oob_p(xs, is_x64):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        hit = (
            (
                (
                    (al_bool(al_num_eq(op, 5)) or al_bool(al_num_eq(op, 6))) and
                    al_equal(nth(2, ins), "rt_prim_oob")
                ) or
                (
                    (al_bool(al_num_eq(op, 7)) or (al_bool(al_num_eq(op, 8)) or al_bool(al_num_eq(op, 9)))) and
                    al_equal(nth(1, ins), "rt_prim_oob")
                )
            )
            if al_truthy(is_x64)
            else (lambda __xar_k: (al_equal(nth(1, ins), "rt_prim_oob") if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bl")) else (al_equal(nth(2, ins), "rt_prim_oob") if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) else (al_equal(nth(3, ins), "rt_prim_oob") if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) else None))))(op)
        )
        if al_truthy(hit):
            return True
        else:
            return xa_fs_ir_uses_oob_p(tail(xs), is_x64)

# Scan all leaf IR lists for any `"rt_prim_oob"` reference.
# local
def xa_fs_any_oob_p(prepped, is_x64):
    if (prepped is None):
        return None
    elif al_truthy(xa_fs_ir_uses_oob_p(tail(head(prepped)), is_x64)):
        return True
    else:
        return xa_fs_any_oob_p(tail(prepped), is_x64)

# Build `k` consecutive AArch64 `(nop)` instructions onto `acc`.
# local
def xa_fs_a64_nops(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_fs_a64_nops(al_wrap((k - 1)), cons([sym("nop")], acc))

# Shift integer local labels in an x86-64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
# local
def xa_fs_x64_shift_lbls(xs, base, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        ins1 = ([op, al_wrap((nth(1, ins) + base))] if ((al_num_eq(op, 0) or al_num_eq(op, 7) or al_num_eq(op, 8)) and numberp(nth(1, ins))) else ([op, nth(1, ins), al_wrap((nth(2, ins) + base))] if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and numberp(nth(2, ins))) else ins))
        return xa_fs_x64_shift_lbls(tail(xs), base, cons(ins1, acc))

# Shift integer local labels in an AArch64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
# local
def xa_fs_a64_shift_lbls(xs, base, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        ins1 = (lambda __xar_k: (([op, al_wrap((nth(1, ins) + base))] if numberp(nth(1, ins)) else ins) if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) else (([op, nth(1, ins), al_wrap((nth(2, ins) + base))] if numberp(nth(2, ins)) else ins) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) else (([op, nth(1, ins), nth(2, ins), al_wrap((nth(3, ins) + base))] if numberp(nth(3, ins)) else ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) else ins))))(op)
        return xa_fs_a64_shift_lbls(tail(xs), base, cons(ins1, acc))

# Concatenate prepped leaves with exact inter-leaf NOP padding for `leaf-align`; returns `(list flat-ir layout-list total-sz)`.
# Each layout entry is `(list raw-nm mir-nm emit-nm start-off exact-sz abi-words isr-p priv-p)`.
# local
def xa_fs_layout_leaves(prepped, leaves, isa, leaf_align, priv_m, idx, cur_off, flat_rev, lay_rev):
    if ((prepped is None) and (leaves is None)):
        return [reverse(flat_rev), reverse(lay_rev), cur_off]
    elif ((prepped is None) or (leaves is None)):
        raise RuntimeError("freestanding: leaf count mismatch between compiled IR and source metadata")
    else:
        is_x64 = al_equal(isa, "x86-64")
        p = head(prepped)
        exact_sz = head(p)
        lbase = al_wrap((idx * 100000))
        ir = (tail(p) if al_num_eq(lbase, 0) else (xa_fs_x64_shift_lbls(tail(p), lbase, None) if al_truthy(is_x64) else xa_fs_a64_shift_lbls(tail(p), lbase, None)))
        lf = head(leaves)
        raw = nth(0, lf)
        emit = nth(1, lf)
        mir_nm = (("xfn:" + raw) if al_truthy(is_x64) else raw)
        rem = (0 if al_num_eq(cur_off, 0) else (cur_off % leaf_align))
        pad = (0 if al_num_eq(rem, 0) else al_wrap((leaf_align - rem)))
        start_off = al_wrap((cur_off + pad))
        flat1 = (flat_rev if al_num_eq(pad, 0) else (cons([48, xa_obj_chunks_str(xa_push_nops_raw(pad, None))], flat_rev) if al_truthy(is_x64) else xa_fs_a64_nops((pad >> 2), flat_rev)))
        flat2 = xa_rev_prepend(ir, flat1)
        ent = [raw, mir_nm, emit, start_off, exact_sz, nth(3, lf), nth(4, lf), priv_m.get(raw)]
        return xa_fs_layout_leaves(tail(prepped), tail(leaves), isa, leaf_align, priv_m, al_wrap((idx + 1)), al_wrap((start_off + exact_sz)), flat2, cons(ent, lay_rev))

# Encode x86-64 flattened stream for external trap mode: emits `(e8 00 00 00 00)` + relocation + `0f 0b` (`ud2`)
# for `(9 "rt_prim_oob") (75)` while keeping canonical `(75)` in MIR.
# local
def xa_fs_x64_enc_ext_loop(xs, pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc):
    if (xs is None):
        return [xa_obj_chunks_str(chunks_acc), reverse(trels_acc), reverse(r4_acc)]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 0):
            return xa_fs_x64_enc_ext_loop(r1, pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc)
        elif al_num_eq(op, 48):
            s = nth(1, ins)
            return xa_fs_x64_enc_ext_loop(r1, al_wrap((pos + al_len(s))), lbls, trap_sym, cons(s, chunks_acc), trels_acc, r4_acc)
        elif (al_num_eq(op, 9) and al_equal(nth(1, ins), "rt_prim_oob")):
            if (not (pairp(r1) and al_equal(head(r1), [75]))):
                raise RuntimeError("freestanding: external call rt_prim_oob missing trailing (75) trap tail at encode")
            else:
                off = al_wrap((pos + 1))
                call_ud2 = bytes_concat([bytes_byte(232), bytes_u32(0), bytes_byte(15), bytes_byte(11)])
                tr = xa_obj_mk_treloc(off, sym("x64-plt32"), sym("ext"), trap_sym, 0, al_wrap((pos + 5)))
                r4 = [off, 4, trap_sym, -4]
                return xa_fs_x64_enc_ext_loop(tail(r1), al_wrap((pos + 7)), lbls, trap_sym, cons(call_ud2, chunks_acc), cons(tr, trels_acc), cons(r4, r4_acc))
        else:
            sz = xa_inst_size(ins, pos)
            return xa_fs_x64_enc_ext_loop(r1, al_wrap((pos + sz)), lbls, trap_sym, xa_pass2_raw_loop([ins], pos, 0, lbls, chunks_acc), trels_acc, r4_acc)

# Verify 1-to-1 site-opcode and 4-tuple relocation binding on x86-64 external trap bytes.
# local
def xa_fs_x64_verify_ext_relocs(r4s, code, trap_sym):
    if (r4s is None):
        return True
    else:
        r = head(r4s)
        off = nth(0, r)
        rt = nth(1, r)
        sym_2 = nth(2, r)
        add = nth(3, r)
        if (al_num_eq(rt, 4) and
            al_equal(sym_2, trap_sym) and
            al_num_eq(add, -4) and
            (off >= 1) and
            (al_wrap((off + 6)) <= al_len(code)) and
            al_num_eq(al_at(code, al_wrap((off - 1))), 232) and
            al_num_eq(al_at(code, off), 0) and
            al_num_eq(al_at(code, al_wrap((off + 1))), 0) and
            al_num_eq(al_at(code, al_wrap((off + 2))), 0) and
            al_num_eq(al_at(code, al_wrap((off + 3))), 0) and
            al_num_eq(al_at(code, al_wrap((off + 4))), 15) and
            al_num_eq(al_at(code, al_wrap((off + 5))), 11)):
            return xa_fs_x64_verify_ext_relocs(tail(r4s), code, trap_sym)
        else:
            raise RuntimeError("freestanding: x86-64 external trap relocation site-opcode binding check failed")

# Encode AArch64 flattened stream for external trap mode, emitting `bl #0` + `R_AARCH64_CALL26` for `(bl "rt_prim_oob")`.
# local
def xa_fs_a64_enc_ext_loop(xs, pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc):
    if (xs is None):
        return [xa_obj_chunks_str(chunks_acc), reverse(trels_acc), reverse(r4_acc)]
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return xa_fs_a64_enc_ext_loop(tail(xs), pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc)
        elif (al_eq(op, sym("bl")) and al_equal(nth(1, ins), "rt_prim_oob")):
            tr = xa_obj_mk_treloc(pos, sym("a64-call26"), sym("ext"), trap_sym, 0, al_wrap((pos + 4)))
            r4 = [pos, 283, trap_sym, 0]
            return xa_fs_a64_enc_ext_loop(tail(xs), al_wrap((pos + 4)), lbls, trap_sym, cons(bytes_u32(2483027968), chunks_acc), cons(tr, trels_acc), cons(r4, r4_acc))
        else:
            isz = xa_fs_a64_inst_size(ins)
            return xa_fs_a64_enc_ext_loop(tail(xs), al_wrap((pos + isz)), lbls, trap_sym, xa_be_a64_encode_loop([ins], pos, 0, lbls, chunks_acc), trels_acc, r4_acc)

# Verify 1-to-1 site-opcode (`bl #0` + `brk #0`) and 4-tuple relocation binding on AArch64 external trap bytes.
# local
def xa_fs_a64_verify_ext_relocs(r4s, code, trap_sym):
    if (r4s is None):
        return True
    else:
        r = head(r4s)
        off = nth(0, r)
        rt = nth(1, r)
        sym_2 = nth(2, r)
        add = nth(3, r)
        if (al_num_eq(rt, 283) and
            al_equal(sym_2, trap_sym) and
            al_num_eq(add, 0) and
            (off >= 0) and
            (al_wrap((off + 8)) <= al_len(code)) and
            al_equal(al_sub(code, off, al_wrap((off + 4))), bytes_u32(2483027968)) and
            al_equal(al_sub(code, al_wrap((off + 4)), al_wrap((off + 8))), bytes_u32(3558866944))):
            return xa_fs_a64_verify_ext_relocs(tail(r4s), code, trap_sym)
        else:
            raise RuntimeError("freestanding: AArch64 external trap relocation site-opcode binding check failed")

# Encode the authoritative flattened stream, enforcing two-base parity (B1=0x02000000, B2=0x42000000+leaf_align)
# on closed builds and 1-to-1 relocation/site-opcode binding on external trap builds.
# Returns `(list code-bytes trelocs r4-relocs oob-off-or-nil)`.
# local
def xa_fs_encode_authoritative(flat_ir, total_sz, isa, leaf_align, has_oob, trap_mode, trap_sym):
    is_x64 = al_equal(isa, "x86-64")
    ext_p = (al_bool((not al_eq(trap_mode, sym("inline")))) if al_truthy(has_oob) else None)
    oob_off = (total_sz if (al_truthy(has_oob) and al_eq(trap_mode, sym("inline"))) else None)
    full_ir = (
        xa_append_fast(
            flat_ir,
            (
                [[0, "rt_prim_oob"], [48, (bytes_byte(15) + bytes_byte(11))]]
                if al_truthy(is_x64)
                else [[sym("lbl"), "rt_prim_oob"], [sym("brk"), 1]]
            )
        )
        if (al_truthy(has_oob) and al_eq(trap_mode, sym("inline")))
        else flat_ir
    )
    exp_sz = (total_sz if (oob_off is None) else al_wrap((total_sz + (2 if al_truthy(is_x64) else 4))))
    b1 = 33554432
    b2 = al_wrap((1107296256 + leaf_align))
    if (al_truthy(is_x64) and (not al_truthy(ext_p))):
        p1 = xa_pass1_loop(full_ir, 0, b1, {})
        p2 = xa_pass1_loop(full_ir, 0, b2, {})
        c1 = xa_obj_chunks_str(xa_pass2_raw_loop(full_ir, 0, b1, tail(p1), None))
        c2 = xa_obj_chunks_str(xa_pass2_raw_loop(full_ir, 0, b2, tail(p2), None))
        if (not al_equal(c1, c2)):
            raise RuntimeError("freestanding: x86-64 two-base position-independence parity mismatch")
        elif (not al_num_eq(al_len(c1), exp_sz)):
            raise RuntimeError("freestanding: x86-64 encoded code length diverged from layout")
        else:
            return [c1, None, None, oob_off]
    elif (al_truthy(is_x64) and al_truthy(ext_p)):
        p0 = xa_pass1_loop(full_ir, 0, 0, {})
        er = xa_fs_x64_enc_ext_loop(full_ir, 0, tail(p0), trap_sym, None, None, None)
        c1 = nth(0, er)
        if (not al_num_eq(al_len(c1), exp_sz)):
            raise RuntimeError("freestanding: x86-64 external-trap code length diverged from layout")
        else:
            _v = xa_fs_x64_verify_ext_relocs(nth(2, er), c1, trap_sym)
            return [c1, nth(1, er), nth(2, er), None]
    elif ((not al_truthy(is_x64)) and (not al_truthy(ext_p))):
        l1 = xa_be_a64_layout_code_fixpoint(full_ir, 0, b1)
        l2 = xa_be_a64_layout_code_fixpoint(full_ir, 0, b2)
        _nd = (
            True
            if (al_equal(full_ir, nth(2, l1)) and al_equal(full_ir, nth(2, l2)))
            else raise_err("freestanding: AArch64 branch relaxation drifted from verified MIR")
        )
        c1 = xa_obj_chunks_str(xa_be_a64_encode_loop(full_ir, 0, b1, nth(1, l1), None))
        c2 = xa_obj_chunks_str(xa_be_a64_encode_loop(full_ir, 0, b2, nth(1, l2), None))
        if (not al_equal(c1, c2)):
            raise RuntimeError("freestanding: AArch64 two-base position-independence parity mismatch")
        elif (not al_num_eq(al_len(c1), exp_sz)):
            raise RuntimeError("freestanding: AArch64 encoded code length diverged from layout")
        else:
            return [c1, None, None, oob_off]
    else:
        l0 = xa_be_a64_layout_code_fixpoint(full_ir, 0, 0)
        _nd = (
            True
            if al_equal(full_ir, nth(2, l0))
            else raise_err("freestanding: AArch64 external-trap branch relaxation drifted from verified MIR")
        )
        er = xa_fs_a64_enc_ext_loop(full_ir, 0, nth(1, l0), trap_sym, None, None, None)
        c1 = nth(0, er)
        if (not al_num_eq(al_len(c1), exp_sz)):
            raise RuntimeError("freestanding: AArch64 external-trap code length diverged from layout")
        else:
            _v = xa_fs_a64_verify_ext_relocs(nth(2, er), c1, trap_sym)
            return [c1, nth(1, er), nth(2, er), None]

# Encode an arbitrary-precision unsigned 64-bit integer as 8 little-endian bytes.
# local
def xa_fs_u64_le_loop(v, k, acc):
    if (k <= 0):
        return bytes_concat(reverse(acc))
    else:
        return xa_fs_u64_le_loop(al_div(v, 256), al_wrap((k - 1)), cons(bytes_byte((v % 256)), acc))

# Return the 8-byte little-endian binary string encoding of unsigned 64-bit integer `v`.
# local
def xa_fs_u64_le(v):
    return xa_fs_u64_le_loop(v, 8, None)

# Return the 2-byte little-endian binary string encoding of unsigned 16-bit integer `v`.
# local
def xa_fs_u16_le(v):
    return (bytes_byte((v & 255)) + bytes_byte(((v >> 8) & 255)))

# Return a string of `n` zero bytes.
# local
def xa_fs_zeros(n):
    return xa_obj_elf_zeros_str(n)

# Read little-endian unsigned 16-bit integer from binary string `s` at byte offset `off`.
# local
def xa_fs_rd_u16_le(s, off):
    return (al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1))) << 8)))

# Read little-endian unsigned 32-bit integer from binary string `s` at byte offset `off`.
# local
def xa_fs_rd_u32_le(s, off):
    return (xa_fs_rd_u16_le(s, off) | al_wrap((xa_fs_rd_u16_le(s, al_wrap((off + 2))) << 16)))

# Read little-endian unsigned 64-bit integer from `s[off..off+8)` as arbitrary-precision int.
# local
def xa_fs_rd_u64_le(s, off):
    return (xa_fs_rd_u32_le(s, off) + (xa_fs_rd_u32_le(s, al_wrap((off + 4))) * 4294967296))

# Read little-endian signed 64-bit integer from `s[off..off+8)`.
# local
def xa_fs_rd_i64_le(s, off):
    u = xa_fs_rd_u64_le(s, off)
    if (u >= 9223372036854775808):
        return (u - 18446744073709551616)
    else:
        return u

# Read NUL-terminated ASCII C string from `s` starting at byte offset `off`.
# local
def xa_fs_rd_cstr_loop(s, i, n):
    if ((i >= n) or al_num_eq(al_at(s, i), 0)):
        return i
    else:
        return xa_fs_rd_cstr_loop(s, al_wrap((i + 1)), n)

# Return NUL-terminated string in `s` starting at `off`.
# local
def xa_fs_rd_cstr(s, off):
    return al_sub(s, off, xa_fs_rd_cstr_loop(s, off, al_len(s)))

# Index ELF64 section headers into map `sec-name -> (cons sh-off sh-size)`.
# local
def xa_fs_elf_index_shdrs(bs, shoff, shent, i, n, shstr_off, m):
    if (i >= n):
        return m
    else:
        p = al_wrap((shoff + al_wrap((i * shent))))
        nm = xa_fs_rd_cstr(bs, al_wrap((shstr_off + xa_fs_rd_u32_le(bs, p))))
        off = xa_fs_rd_u64_le(bs, al_wrap((p + 24)))
        sz = xa_fs_rd_u64_le(bs, al_wrap((p + 32)))
        return xa_fs_elf_index_shdrs(bs, shoff, shent, al_wrap((i + 1)), n, shstr_off, map_put(m, nm, cons(off, sz)))

# Parse every 24-byte `Elf64_Rela` entry from emitted `.rela<sec>` bytes into 4-tuples `(r_offset r_type target_sym r_addend)`.
# local
def xa_fs_parse_obj_relas(bs, off, end, sym_off, str_off, acc):
    if (off >= end):
        return reverse(acc)
    else:
        roff = xa_fs_rd_u64_le(bs, off)
        rtype = xa_fs_rd_u32_le(bs, al_wrap((off + 8)))
        rsym = xa_fs_rd_u32_le(bs, al_wrap((off + 12)))
        radd = xa_fs_rd_i64_le(bs, al_wrap((off + 16)))
        st_name = xa_fs_rd_u32_le(bs, al_wrap((sym_off + al_wrap((rsym * 24)))))
        tnm = xa_fs_rd_cstr(bs, al_wrap((str_off + st_name)))
        return xa_fs_parse_obj_relas(bs, al_wrap((off + 24)), end, sym_off, str_off, cons([roff, rtype, tnm, radd], acc))

# Parse ACTUAL emitted ELF64 `.o` bytes and verify `.rela<sec-name>` 4-tuples and `.text` site opcodes 1-to-1.
# local
def xa_fs_verify_emitted_obj_relas(obj_bytes, expected_r4s, sec_name, is_x64, trap_sym):
    shoff = xa_fs_rd_u64_le(obj_bytes, 40)
    shent = xa_fs_rd_u16_le(obj_bytes, 58)
    shnum = xa_fs_rd_u16_le(obj_bytes, 60)
    shstrndx = xa_fs_rd_u16_le(obj_bytes, 62)
    shstr_off = xa_fs_rd_u64_le(obj_bytes, al_wrap((al_wrap((shoff + al_wrap((shstrndx * shent)))) + 24)))
    smap = xa_fs_elf_index_shdrs(obj_bytes, shoff, shent, 0, shnum, shstr_off, {})
    tsec = smap.get(sec_name)
    rsec = smap.get((".rela" + sec_name))
    symsec = smap.get(".symtab")
    strsec = smap.get(".strtab")
    _chk = (
        True
        if (pairp(tsec) and pairp(rsec) and pairp(symsec) and pairp(strsec))
        else raise_err("freestanding: emitted .o missing required section headers for relocation verification")
    )
    emitted_text = al_sub(obj_bytes, head(tsec), al_wrap((head(tsec) + tail(tsec))))
    parsed_r4s = xa_fs_parse_obj_relas(obj_bytes, head(rsec), al_wrap((head(rsec) + tail(rsec))), head(symsec), head(strsec), None)
    if (not al_equal(parsed_r4s, expected_r4s)):
        raise RuntimeError("freestanding: emitted .rela section entries diverged from verified MIR trap relocations")
    elif (parsed_r4s is None):
        return obj_bytes
    else:
        if al_truthy(is_x64):
            xa_fs_x64_verify_ext_relocs(parsed_r4s, emitted_text, trap_sym)
        else:
            xa_fs_a64_verify_ext_relocs(parsed_r4s, emitted_text, trap_sym)
        return obj_bytes

# Build `ET_REL` `.o` bytes via `xa-obj-elf-emit` and verify emitted `.rela<sec-name>` bytes 1-to-1 against `r4s`.
# local
def xa_fs_build_obj(isa, code_bytes, trelocs, r4s, oob_off, has_oob, trap_mode, trap_sym, layout, sec_name, leaf_align):
    is_x64 = al_equal(isa, "x86-64")
    gdefs = xa_fs_layout_to_gdefs(layout, None)
    ex_m = xa_fs_layout_to_szmap(layout, {})
    oob_sz = (2 if al_truthy(is_x64) else 4)
    ldefs = (
        None
        if (oob_off is None)
        else [xa_obj_mk_sym("rt_prim_oob", sym("text"), oob_off, oob_sz, sym("func"))]
    )
    ex_m1 = (ex_m if (oob_off is None) else map_put(ex_m, "rt_prim_oob", oob_sz))
    exts = ([trap_sym] if (al_truthy(has_oob) and (not al_eq(trap_mode, sym("inline")))) else None)
    bundle = xa_append_fast(
        xa_obj_mk_bundle(
            isa,
            "none",
            "elf64",
            None,
            "",
            0,
            0,
            code_bytes,
            "",
            0,
            trelocs,
            None,
            ldefs,
            gdefs,
            exts
        ),
        [[sec_name, leaf_align, ex_m1]]
    )
    obj_bytes = xa_obj_elf_emit(bundle)
    return xa_fs_verify_emitted_obj_relas(obj_bytes, r4s, sec_name, is_x64, trap_sym)

# Convert freestanding layout list into `xa-obj-mk-sym` global definitions.
# local
def xa_fs_layout_to_gdefs(lay, acc):
    if (lay is None):
        return reverse(acc)
    else:
        e = head(lay)
        return xa_fs_layout_to_gdefs(tail(lay), cons(xa_obj_mk_sym(nth(2, e), sym("text"), nth(3, e), nth(4, e), sym("func")), acc))

# Convert freestanding layout list into `emitted-sym -> exact-size` map.
# local
def xa_fs_layout_to_szmap(lay, m):
    if (lay is None):
        return m
    else:
        e = head(lay)
        return xa_fs_layout_to_szmap(tail(lay), map_put(m, nth(2, e), nth(4, e)))

# Lookup `--entry` leaf's byte offset in `layout`, defaulting to the first leaf; fails closed if missing.
# local
def xa_fs_find_entry_off(entry_opt, lay):
    if (entry_opt is None):
        return nth(3, head(lay))
    else:
        return xa_fs_find_entry_loop(entry_opt, lay)

# Linear search for leaf raw name `nm` in `layout`, returning its byte offset or raising an error.
# local
def xa_fs_find_entry_loop(nm, lay):
    if (lay is None):
        raise RuntimeError(("freestanding: --entry leaf not found: " + nm))
    elif al_equal(nth(0, head(lay)), nm):
        return nth(3, head(lay))
    else:
        return xa_fs_find_entry_loop(nm, tail(lay))

# Validate full mapped-span 48-bit canonical VA (`--base-addr`) and PA (`--phys-addr`) for `--out-elf`; returns `(base . phys)`.
# local
def xa_fs_validate_elf_addrs(base_opt, phys_opt, code_len, is_x64):
    if (code_len <= 0):
        raise RuntimeError("freestanding: --out-elf requires non-empty code")
    else:
        base = (
            (33554432 if al_truthy(is_x64) else 1107296256)
            if (base_opt is None)
            else xa_fs_parse_u64(base_opt, "--base-addr")
        )
        map_len = (al_div((code_len + 4095), 4096) * 4096)
        u64_max = 18446744073709551615
        low_max = (140737488355327 if al_truthy(is_x64) else 281474976710655)
        hi_min = (18446603336221196288 if al_truthy(is_x64) else 18446462598732840960)
        _b0 = (
            True
            if ((base >= 4096) and al_num_eq((base % 4096), 0))
            else raise_err("freestanding: --base-addr must be >= 4096 and page-aligned (4096)")
        )
        end_incl = (base + (map_len - 1))
        _ov = (
            True
            if (end_incl <= u64_max)
            else raise_err("freestanding: --base-addr + mapped span overflows u64")
        )
        in_low = (al_bool((base >= 4096)) and al_bool((end_incl <= low_max)))
        in_hi = (al_bool((base >= hi_min)) and al_bool((end_incl <= u64_max)))
        _can = (
            True
            if (al_truthy(in_low) or al_truthy(in_hi))
            else raise_err("freestanding: --base-addr mapped span crosses noncanonical 48-bit VA hole")
        )
        _preq = (
            raise_err("freestanding: --phys-addr is required when --base-addr is in the high VA half")
            if (al_truthy(in_hi) and (phys_opt is None))
            else True
        )
        phys = (base if (phys_opt is None) else xa_fs_parse_u64(phys_opt, "--phys-addr"))
        pend = (phys + (map_len - 1))
        _pok = (
            True
            if ((phys >= 4096) and al_num_eq((phys % 4096), 0) and (pend <= low_max))
            else raise_err("freestanding: --phys-addr must be page-aligned within low canonical physical range")
        )
        return cons(base, phys)

# Build one 24-byte Elf64_Sym entry as a binary string.
# local
def xa_fs_elf_sym24(name_off, info, shndx, val, sz):
    return bytes_concat(
        [
            bytes_u32(name_off),
            bytes_byte(info),
            bytes_byte(0),
            xa_fs_u16_le(shndx),
            xa_fs_u64_le(val),
            xa_fs_u64_le(sz)
        ]
    )

# Build one 64-byte Elf64_Shdr entry as a binary string.
# local
def xa_fs_elf_shdr64(sh_name, sh_type, sh_flags, sh_addr, sh_off, sh_sz, sh_link, sh_info, sh_align, sh_entsz):
    return bytes_concat(
        [
            bytes_u32(sh_name),
            bytes_u32(sh_type),
            xa_fs_u64_le(sh_flags),
            xa_fs_u64_le(sh_addr),
            xa_fs_u64_le(sh_off),
            xa_fs_u64_le(sh_sz),
            bytes_u32(sh_link),
            bytes_u32(sh_info),
            xa_fs_u64_le(sh_align),
            xa_fs_u64_le(sh_entsz)
        ]
    )

# Append global leaf symbols into `sym-acc` and `str-acc` for `--out-elf`.
# local
def xa_fs_elf_exec_globs(lay, base, str_off, sym_acc, str_acc):
    if (lay is None):
        return cons(bytes_concat(reverse(sym_acc)), bytes_concat(reverse(str_acc)))
    else:
        e = head(lay)
        nm = nth(2, e)
        va = (base + nth(3, e))
        sz = nth(4, e)
        return xa_fs_elf_exec_globs(tail(lay), base, al_wrap((str_off + al_wrap((al_len(nm) + 1)))), cons(xa_fs_elf_sym24(str_off, 18, 1, va, sz), sym_acc), cons((nm + bytes_byte(0)), str_acc))

# Emit standalone zero-libc strict-W^X 5-section `ET_EXEC` callable leaf container (`--out-elf`).
# local
def xa_fs_build_elf(is_x64, code_bytes, layout, oob_off, leaf_align, base, phys, entry_off):
    code_len = al_len(code_bytes)
    e_machine = (62 if al_truthy(is_x64) else 183)
    entry_va = (base + entry_off)
    oob_sz = (2 if al_truthy(is_x64) else 4)
    s0 = [xa_fs_elf_sym24(0, 0, 0, 0, 0), xa_fs_elf_sym24(0, 3, 1, base, 0)]
    has_lo = al_bool((not (oob_off is None)))
    first_glob = (3 if al_truthy(has_lo) else 2)
    str0 = ([("rt_prim_oob" + bytes_byte(0)), bytes_byte(0)] if al_truthy(has_lo) else [bytes_byte(0)])
    s1 = (
        cons(xa_fs_elf_sym24(1, 2, 1, (base + oob_off), oob_sz), reverse(s0))
        if al_truthy(has_lo)
        else reverse(s0)
    )
    str_off0 = (13 if al_truthy(has_lo) else 1)
    gs = xa_fs_elf_exec_globs(layout, base, str_off0, s1, str0)
    sym_str = head(gs)
    str_str = tail(gs)
    shstr = bytes_concat(
        [
            bytes_byte(0),
            ".text",
            bytes_byte(0),
            ".symtab",
            bytes_byte(0),
            ".strtab",
            bytes_byte(0),
            ".shstrtab",
            bytes_byte(0)
        ]
    )
    text_off = 4096
    sym_off = xa_obj_elf_align(al_wrap((text_off + code_len)), 8)
    pad_sym = al_wrap((sym_off - al_wrap((text_off + code_len))))
    str_off = al_wrap((sym_off + al_len(sym_str)))
    shstr_off = al_wrap((str_off + al_len(str_str)))
    shdr_off = xa_obj_elf_align(al_wrap((shstr_off + al_len(shstr))), 8)
    pad_shdr = al_wrap((shdr_off - al_wrap((shstr_off + al_len(shstr)))))
    ehdr = bytes_concat(
        [
            bytes_byte(127),
            "ELF",
            bytes_byte(2),
            bytes_byte(1),
            bytes_byte(1),
            bytes_byte(0),
            xa_fs_u64_le(0),
            xa_fs_u16_le(2),
            xa_fs_u16_le(e_machine),
            bytes_u32(1),
            xa_fs_u64_le(entry_va),
            xa_fs_u64_le(64),
            xa_fs_u64_le(shdr_off),
            bytes_u32(0),
            xa_fs_u16_le(64),
            xa_fs_u16_le(56),
            xa_fs_u16_le(1),
            xa_fs_u16_le(64),
            xa_fs_u16_le(5),
            xa_fs_u16_le(4)
        ]
    )
    phdr = bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(5),
            xa_fs_u64_le(text_off),
            xa_fs_u64_le(base),
            xa_fs_u64_le(phys),
            xa_fs_u64_le(code_len),
            xa_fs_u64_le(code_len),
            xa_fs_u64_le(4096)
        ]
    )
    shdrs = bytes_concat(
        [
            xa_fs_elf_shdr64(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
            xa_fs_elf_shdr64(1, 1, 6, base, text_off, code_len, 0, 0, leaf_align, 0),
            xa_fs_elf_shdr64(7, 2, 0, 0, sym_off, al_len(sym_str), 3, first_glob, 8, 24),
            xa_fs_elf_shdr64(15, 3, 0, 0, str_off, al_len(str_str), 0, 0, 1, 0),
            xa_fs_elf_shdr64(23, 3, 0, 0, shstr_off, al_len(shstr), 0, 0, 1, 0)
        ]
    )
    return bytes_concat(
        [
            ehdr,
            phdr,
            xa_fs_zeros(al_wrap((text_off - 120))),
            code_bytes,
            xa_fs_zeros(pad_sym),
            sym_str,
            str_str,
            shstr,
            xa_fs_zeros(pad_shdr),
            shdrs
        ]
    )

# True when string `s` appears in string list `xs`.
# local
def xa_fs_str_in_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xa_fs_str_in_p(s, tail(xs))

# True when `s` is a C99 or C++20 reserved keyword.
# local
def xa_fs_c_keyword_p(s):
    return xa_fs_str_in_p(s, [
        "alignas",
        "alignof",
        "and",
        "and_eq",
        "asm",
        "auto",
        "bitand",
        "bitor",
        "bool",
        "break",
        "case",
        "catch",
        "char",
        "char8_t",
        "char16_t",
        "char32_t",
        "class",
        "compl",
        "concept",
        "const",
        "consteval",
        "constexpr",
        "constinit",
        "const_cast",
        "continue",
        "co_await",
        "co_return",
        "co_yield",
        "decltype",
        "default",
        "delete",
        "do",
        "double",
        "dynamic_cast",
        "else",
        "enum",
        "explicit",
        "export",
        "extern",
        "false",
        "float",
        "for",
        "friend",
        "goto",
        "if",
        "inline",
        "int",
        "long",
        "mutable",
        "namespace",
        "new",
        "noexcept",
        "not",
        "not_eq",
        "nullptr",
        "operator",
        "or",
        "or_eq",
        "private",
        "protected",
        "public",
        "register",
        "reinterpret_cast",
        "requires",
        "restrict",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "static_assert",
        "static_cast",
        "struct",
        "switch",
        "template",
        "this",
        "thread_local",
        "throw",
        "true",
        "try",
        "typedef",
        "typeid",
        "typename",
        "union",
        "unsigned",
        "using",
        "virtual",
        "void",
        "volatile",
        "wchar_t",
        "while",
        "xor",
        "xor_eq",
        "typeof",
        "typeof_unqual",
        "_Bool",
        "_Complex",
        "_Imaginary"
    ])

# True when `s` collides with a standard `<stdint.h>` typedef or macro name.
# local
def xa_fs_stdint_ident_p(s):
    return xa_fs_str_in_p(s, [
        "int8_t",
        "int16_t",
        "int32_t",
        "int64_t",
        "uint8_t",
        "uint16_t",
        "uint32_t",
        "uint64_t",
        "intptr_t",
        "uintptr_t",
        "intmax_t",
        "uintmax_t",
        "int_least8_t",
        "int_least16_t",
        "int_least32_t",
        "int_least64_t",
        "uint_least8_t",
        "uint_least16_t",
        "uint_least32_t",
        "uint_least64_t",
        "int_fast8_t",
        "int_fast16_t",
        "int_fast32_t",
        "int_fast64_t",
        "uint_fast8_t",
        "uint_fast16_t",
        "uint_fast32_t",
        "uint_fast64_t",
        "INT8_MIN",
        "INT16_MIN",
        "INT32_MIN",
        "INT64_MIN",
        "INT8_MAX",
        "INT16_MAX",
        "INT32_MAX",
        "INT64_MAX",
        "UINT8_MAX",
        "UINT16_MAX",
        "UINT32_MAX",
        "UINT64_MAX",
        "INT_LEAST8_MIN",
        "INT_LEAST16_MIN",
        "INT_LEAST32_MIN",
        "INT_LEAST64_MIN",
        "INT_LEAST8_MAX",
        "INT_LEAST16_MAX",
        "INT_LEAST32_MAX",
        "INT_LEAST64_MAX",
        "UINT_LEAST8_MAX",
        "UINT_LEAST16_MAX",
        "UINT_LEAST32_MAX",
        "UINT_LEAST64_MAX",
        "INT_FAST8_MIN",
        "INT_FAST16_MIN",
        "INT_FAST32_MIN",
        "INT_FAST64_MIN",
        "INT_FAST8_MAX",
        "INT_FAST16_MAX",
        "INT_FAST32_MAX",
        "INT_FAST64_MAX",
        "UINT_FAST8_MAX",
        "UINT_FAST16_MAX",
        "UINT_FAST32_MAX",
        "UINT_FAST64_MAX",
        "INTPTR_MIN",
        "INTPTR_MAX",
        "UINTPTR_MAX",
        "INTMAX_MIN",
        "INTMAX_MAX",
        "UINTMAX_MAX",
        "PTRDIFF_MIN",
        "PTRDIFF_MAX",
        "SIZE_MAX",
        "WCHAR_MIN",
        "WCHAR_MAX",
        "WINT_MIN",
        "WINT_MAX",
        "SIG_ATOMIC_MIN",
        "SIG_ATOMIC_MAX",
        "INT8_C",
        "INT16_C",
        "INT32_C",
        "INT64_C",
        "UINT8_C",
        "UINT16_C",
        "UINT32_C",
        "UINT64_C",
        "INTMAX_C",
        "UINTMAX_C"
    ])

# Convert ASCII lowercase letters in `s` to uppercase for case-insensitive macro/header collision checks.
# local
def xa_fs_upcase_loop(s, i, n, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        return xa_fs_upcase_loop(s, al_wrap((i + 1)), n, cons(bytes_byte((al_wrap((c - 32)) if ((c >= 97) and (c <= 122)) else c)), acc))

# Return ASCII-uppercased copy of string `s`.
# local
def xa_fs_upcase(s):
    return xa_fs_upcase_loop(s, 0, al_len(s), None)

# Validate a C99+C++20 freestanding header identifier: `[A-Za-z][A-Za-z0-9_]*`, no leading `_`, no `__`, no keyword/`stdint.h`.
# local
def xa_fs_check_c_ident(s, ctx):
    if ((not stringp(s)) or
        al_num_eq(al_len(s), 0) or
        (not al_truthy(xa_fs_alpha_p(al_at(s, 0)))) or
        (not al_truthy(xa_fs_chars_ok_loop(s, 0, al_len(s), sym("cident"))))):
        raise RuntimeError(("freestanding --emit-header: invalid C/C++ identifier for " + (ctx + (": " + str(s)))))
    elif (string_find(s, "__", 0) >= 0):
        raise RuntimeError(("freestanding --emit-header: reserved '__' identifier forbidden for " + (ctx + (": " + s))))
    elif al_truthy(xa_fs_c_keyword_p(s)):
        raise RuntimeError(("freestanding --emit-header: C99/C++20 keyword forbidden for " + (ctx + (": " + s))))
    elif (al_truthy(xa_fs_stdint_ident_p(s)) or al_truthy(xa_fs_stdint_ident_p(xa_fs_upcase(s)))):
        raise RuntimeError(("freestanding --emit-header: <stdint.h> identifier collision for " + (ctx + (": " + s))))
    else:
        return s

# Sanitize header basename into an uppercase single-underscore guard token (never containing `__`).
# local
def xa_fs_guard_tok_loop(s, i, n, prev_us, acc):
    if (i >= n):
        r = bytes_concat(reverse(acc))
        if al_num_eq(al_len(r), 0):
            return "HEADER"
        else:
            return r
    else:
        c = al_at(s, i)
        u = (al_wrap((c - 32)) if ((c >= 97) and (c <= 122)) else (c if (((c >= 65) and (c <= 90)) or ((c >= 48) and (c <= 57))) else 95))
        if al_num_eq(u, 95):
            if (al_truthy(prev_us) or (acc is None)):
                return xa_fs_guard_tok_loop(s, al_wrap((i + 1)), n, True, acc)
            else:
                return xa_fs_guard_tok_loop(s, al_wrap((i + 1)), n, True, cons("_", acc))
        else:
            return xa_fs_guard_tok_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(u), acc))

# Derive header include guard `ALIEN_S_<GUARD>_H` from header output path `hdr-path`.
# local
def xa_fs_header_guard(hdr_path):
    sl = xa_fs_last_slash(hdr_path, 0, -1)
    base = (hdr_path if (sl < 0) else al_sub(hdr_path, al_wrap((sl + 1)), al_len(hdr_path)))
    raw = xa_fs_guard_tok_loop(base, 0, al_len(base), None, None)
    trim = (
        al_sub(raw, 0, al_wrap((al_len(raw) - 1)))
        if ((al_len(raw) > 0) and al_num_eq(al_at(raw, al_wrap((al_len(raw) - 1))), 95))
        else raw
    )
    return ("ALIEN_S_" + (("MOD" if al_num_eq(al_len(trim), 0) else trim) + "_H"))

# Emit `#define <STRUCT>_OFF_<FIELD> <O>` lines for one struct's fields, registering every macro in `macro-m`.
# local
def xa_fs_hdr_fields(snm, fields, macro_m, lines_acc):
    if (fields is None):
        return cons(macro_m, lines_acc)
    else:
        fd = head(fields)
        fnm = nth(0, fd)
        off = nth(1, fd)
        mnm = (snm + ("_OFF_" + fnm))
        uk = xa_fs_upcase(mnm)
        _ok = xa_fs_check_c_ident(mnm, "struct field macro")
        _dup = (
            raise_err(("freestanding --emit-header: duplicate macro identifier " + mnm))
            if (uk in macro_m)
            else True
        )
        return xa_fs_hdr_fields(snm, tail(fields), map_put(macro_m, uk, True), cons(bytes_concat(["#define ", mnm, " ", str(off), "\n"]), lines_acc))

# Emit all struct `#define` blocks, returning `(cons macro-m lines-rev)`.
# local
def xa_fs_hdr_structs(structs, macro_m, lines_acc):
    if (structs is None):
        return cons(macro_m, lines_acc)
    else:
        st = head(structs)
        snm = nth(0, st)
        sz = nth(1, st)
        fields = nth(2, st)
        szm = (snm + "_SIZEOF")
        uk = xa_fs_upcase(szm)
        _ok = xa_fs_check_c_ident(szm, "struct sizeof macro")
        _dup = (
            raise_err(("freestanding --emit-header: duplicate macro identifier " + szm))
            if (uk in macro_m)
            else True
        )
        fr = xa_fs_hdr_fields(snm, fields, map_put(macro_m, uk, True), cons(bytes_concat(["#define ", szm, " ", str(sz), "\n"]), lines_acc))
        return xa_fs_hdr_structs(tail(structs), head(fr), cons("\n", tail(fr)))

# Build flattened C parameter list for one leaf, rejecting invalid/reserved/duplicate/macro-colliding parameter names.
# local
def xa_fs_hdr_params(ps, fn_nm, macro_m, seen_p, acc):
    if (ps is None):
        if (acc is None):
            return "void"
        else:
            return xa_fs_join(reverse(acc), ", ", None)
    else:
        p = head(ps)
        pnm = nth(0, p)
        pk = nth(1, p)
        if al_eq(pk, sym("i64")):
            _ok = xa_fs_check_c_ident(pnm, ("parameter of " + fn_nm))
            uk = xa_fs_upcase(pnm)
            _dup = (
                raise_err(("freestanding --emit-header: parameter name collision: " + pnm))
                if ((uk in seen_p) or (uk in macro_m))
                else True
            )
            return xa_fs_hdr_params(tail(ps), fn_nm, macro_m, map_put(seen_p, uk, True), cons(("int64_t " + pnm), acc))
        else:
            bnm = (pnm + "_base")
            lnm = (pnm + "_len")
            ub = xa_fs_upcase(bnm)
            ul = xa_fs_upcase(lnm)
            _ok1 = xa_fs_check_c_ident(bnm, ("slice base param of " + fn_nm))
            _ok2 = xa_fs_check_c_ident(lnm, ("slice len param of " + fn_nm))
            _d1 = (
                raise_err(("freestanding --emit-header: slice parameter collision for " + pnm))
                if ((ub in seen_p) or (ub in macro_m) or (ul in seen_p) or (ul in macro_m) or al_equal(ub, ul))
                else True
            )
            ptyp = ("uint8_t *" if al_eq(pk, sym("slice-mut")) else "const uint8_t *")
            return xa_fs_hdr_params(tail(ps), fn_nm, macro_m, map_put(map_put(seen_p, ub, True), ul, True), cons(("int64_t " + lnm), cons((ptyp + bnm), acc)))

# Collect uppercased exported leaf function names into `m` for pairwise parameter-vs-function header collision checks.
# local
def xa_fs_hdr_fn_set(leaves, m):
    if (leaves is None):
        return m
    else:
        return xa_fs_hdr_fn_set(tail(leaves), map_put(m, xa_fs_upcase(nth(1, head(leaves))), True))

# Emit C prototypes for all exported leaves, enforcing pairwise collision rejection across macros, functions, and params.
# local
def xa_fs_hdr_protos(leaves, macro_m, all_fn_m, glob_m, lines_acc):
    if (leaves is None):
        return reverse(lines_acc)
    else:
        lf = head(leaves)
        emit = nth(1, lf)
        ps = nth(2, lf)
        _ok = xa_fs_check_c_ident(emit, "exported leaf function")
        uk = xa_fs_upcase(emit)
        _dup = (
            raise_err(("freestanding --emit-header: identifier collision with " + emit))
            if ((uk in macro_m) or (uk in glob_m))
            else True
        )
        pstr = xa_fs_hdr_params(ps, emit, all_fn_m, {}, None)
        return xa_fs_hdr_protos(tail(leaves), macro_m, all_fn_m, map_put(glob_m, uk, True), cons(bytes_concat(["int64_t ", emit, "(", pstr, ");\n"]), lines_acc))

# Build complete freestanding C99+C++20 `extern "C"` header text (`#include <stdint.h>` only).
# local
def xa_fs_build_header(hdr_path, structs, leaves):
    guard = xa_fs_check_c_ident(xa_fs_header_guard(hdr_path), "header guard")
    sr = xa_fs_hdr_structs(structs, map_put({}, xa_fs_upcase(guard), True), None)
    macro_m = head(sr)
    struct_lines = reverse(tail(sr))
    all_fn_m = xa_fs_hdr_fn_set(leaves, macro_m)
    proto_lines = xa_fs_hdr_protos(leaves, macro_m, all_fn_m, macro_m, None)
    return bytes_concat(
        xa_append_fast(
            [
                "#ifndef ",
                guard,
                "\n#define ",
                guard,
                "\n\n#include <stdint.h>\n\n",
                "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"
            ],
            xa_append_fast(
                struct_lines,
                xa_append_fast(proto_lines, ["\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", guard, " */\n"])
            )
        )
    )

# Format leaf entries for S-expression `--emit-symmap`.
# local
def xa_fs_symmap_leaves_sexp(lay, code_bytes, acc):
    if (lay is None):
        return bytes_concat(reverse(acc))
    else:
        e = head(lay)
        raw = nth(0, e)
        mir = nth(1, e)
        emit = nth(2, e)
        off = nth(3, e)
        sz = nth(4, e)
        aw = nth(5, e)
        isr = nth(6, e)
        priv = nth(7, e)
        h = xa_xif_sha256_hex(al_sub(code_bytes, off, al_wrap((off + sz))))
        line = ("    (leaf (name " + (xa_ir_sexp_esc(raw) + (") (mir " + (xa_ir_sexp_esc(mir) + (") (symbol " + (xa_ir_sexp_esc(emit) + (") (offset " + (str(off) + (") (size " + (str(sz) + (") (abi-words " + (str(aw) + (") (isr " + (("t" if al_truthy(isr) else "nil") + (") (priv " + (("t" if al_truthy(priv) else "nil") + (") (sha256 " + (xa_ir_sexp_esc(h) + "))\n"))))))))))))))))))
        return xa_fs_symmap_leaves_sexp(tail(lay), code_bytes, cons(line, acc))

# Format 4-tuple relocation entries for S-expression `--emit-symmap`.
# local
def xa_fs_symmap_relocs_sexp(r4s, acc):
    if (r4s is None):
        return bytes_concat(reverse(acc))
    else:
        r = head(r4s)
        return xa_fs_symmap_relocs_sexp(tail(r4s), cons(
            ("    (" + (str(nth(0, r)) + (" " + (str(nth(1, r)) + (" " + (xa_ir_sexp_esc(nth(2, r)) + (" " + (str(nth(3, r)) + ")\n")))))))),
            acc
        ))

# Format leaf entries for JSON `--emit-symmap`.
# local
def xa_fs_symmap_leaves_json(lay, code_bytes, acc):
    if (lay is None):
        return xa_fs_join(reverse(acc), ",\n", None)
    else:
        e = head(lay)
        raw = nth(0, e)
        mir = nth(1, e)
        emit = nth(2, e)
        off = nth(3, e)
        sz = nth(4, e)
        aw = nth(5, e)
        isr = nth(6, e)
        priv = nth(7, e)
        h = xa_xif_sha256_hex(al_sub(code_bytes, off, al_wrap((off + sz))))
        obj = bytes_concat(
            [
                "    {\"name\": ",
                xa_ir_sexp_esc(raw),
                ", \"mir\": ",
                xa_ir_sexp_esc(mir),
                ", \"symbol\": ",
                xa_ir_sexp_esc(emit),
                ", \"offset\": ",
                str(off),
                ", \"size\": ",
                str(sz),
                ", \"abi_words\": ",
                str(aw),
                ", \"isr\": ",
                ("true" if al_truthy(isr) else "false"),
                ", \"priv\": ",
                ("true" if al_truthy(priv) else "false"),
                ", \"sha256\": ",
                xa_ir_sexp_esc(h),
                "}"
            ]
        )
        return xa_fs_symmap_leaves_json(tail(lay), code_bytes, cons(obj, acc))

# Format 4-tuple relocation entries for JSON `--emit-symmap`.
# local
def xa_fs_symmap_relocs_json(r4s, acc):
    if (r4s is None):
        return xa_fs_join(reverse(acc), ",\n", None)
    else:
        r = head(r4s)
        return xa_fs_symmap_relocs_json(tail(r4s), cons(
            ("    {\"r_offset\": " + (str(nth(0, r)) + (", \"r_type\": " + (str(nth(1, r)) + (", \"target_sym\": " + (xa_ir_sexp_esc(nth(2, r)) + (", \"r_addend\": " + (str(nth(3, r)) + "}")))))))),
            acc
        ))

# Emit deterministic symbol/layout/relocation/SHA-256 manifest in S-expression or JSON (`.json`).
# local
def xa_fs_build_symmap(path, tgt_name, isa, sec_name, leaf_align, code_bytes, has_oob, trap_mode, trap_sym, oob_off, lay, r4s):
    code_sha = xa_xif_sha256_hex(code_bytes)
    tm_str = ("inline" if al_eq(trap_mode, sym("inline")) else ("extern" if al_eq(trap_mode, sym("extern")) else "sym"))
    tsym = (trap_sym if al_truthy(has_oob) else None)
    if al_truthy(xa_fs_sfx_p(path, ".json")):
        return bytes_concat(
            [
                "{\n  \"target\": ",
                xa_ir_sexp_esc(tgt_name),
                ",\n",
                "  \"isa\": ",
                xa_ir_sexp_esc(isa),
                ",\n",
                "  \"section\": ",
                xa_ir_sexp_esc(sec_name),
                ",\n",
                "  \"leaf_align\": ",
                str(leaf_align),
                ",\n",
                "  \"code_size\": ",
                str(al_len(code_bytes)),
                ",\n",
                "  \"code_sha256\": ",
                xa_ir_sexp_esc(code_sha),
                ",\n",
                "  \"trap_mode\": ",
                xa_ir_sexp_esc(tm_str),
                ",\n",
                "  \"trap_symbol\": ",
                ("null" if (tsym is None) else xa_ir_sexp_esc(tsym)),
                ",\n",
                "  \"trap_offset\": ",
                ("null" if (oob_off is None) else str(oob_off)),
                ",\n",
                "  \"leaves\": [\n",
                xa_fs_symmap_leaves_json(lay, code_bytes, None),
                "\n  ],\n",
                "  \"relocations\": [\n",
                xa_fs_symmap_relocs_json(r4s, None),
                "\n  ]\n}\n"
            ]
        )
    else:
        return bytes_concat(
            [
                "(alien-s-symmap\n",
                "  (target ",
                xa_ir_sexp_esc(tgt_name),
                ")\n",
                "  (isa ",
                xa_ir_sexp_esc(isa),
                ")\n",
                "  (section ",
                xa_ir_sexp_esc(sec_name),
                ")\n",
                "  (leaf-align ",
                str(leaf_align),
                ")\n",
                "  (code-size ",
                str(al_len(code_bytes)),
                ")\n",
                "  (code-sha256 ",
                xa_ir_sexp_esc(code_sha),
                ")\n",
                "  (trap-mode ",
                xa_ir_sexp_esc(tm_str),
                ")\n",
                "  (trap-symbol ",
                ("nil" if (tsym is None) else xa_ir_sexp_esc(tsym)),
                ")\n",
                "  (trap-offset ",
                ("nil" if (oob_off is None) else str(oob_off)),
                ")\n",
                "  (leaves\n",
                xa_fs_symmap_leaves_sexp(lay, code_bytes, None),
                "  )\n",
                "  (relocations\n",
                xa_fs_symmap_relocs_sexp(r4s, None),
                "  ))\n"
            ]
        )

# Relabel x86-64 leaf entry `(0 nm)`, tail-call `(7 nm)`, and intra-module call `(9 nm)` to `xfn:<nm>` for canonical `--emit-mir`.
# local
def xa_fs_mir_x64_relabel(ir, leaf_set, acc):
    if (ir is None):
        return reverse(acc)
    else:
        ins = head(ir)
        op = head(ins)
        ins1 = (
            cons(op, cons(("xfn:" + nth(1, ins)), tail(tail(ins))))
            if ((al_num_eq(op, 0) or al_num_eq(op, 7) or al_num_eq(op, 9)) and
                stringp(nth(1, ins)) and
                (nth(1, ins) in leaf_set))
            else ins
        )
        return xa_fs_mir_x64_relabel(tail(ir), leaf_set, cons(ins1, acc))

# Compute AArch64 stack frame size in bytes from prologue `stp-pre` and `sub-i sp, sp, imm`.
# local
def xa_fs_a64_frame_bytes(ir, acc):
    if (ir is None):
        return acc
    else:
        ins = head(ir)
        op = head(ins)
        if (al_eq(op, sym("lbl")) or al_eq(op, sym("mov-rr"))):
            return xa_fs_a64_frame_bytes(tail(ir), acc)
        elif (al_eq(op, sym("stp-pre")) and al_num_eq(nth(3, ins), 31) and (nth(4, ins) < 0)):
            return xa_fs_a64_frame_bytes(tail(ir), al_wrap((acc + al_wrap((al_wrap((0 - nth(4, ins))) * 8)))))
        elif (al_eq(op, sym("sub-i")) and al_num_eq(nth(1, ins), 31) and al_num_eq(nth(2, ins), 31)):
            return xa_fs_a64_frame_bytes(tail(ir), al_wrap((acc + nth(3, ins))))
        else:
            return acc

# Serialize x86-64 per-leaf canonical MIR entries for `(xa-air-mir-dump "x64-alien-s" nil nil (...))`.
# local
def xa_fs_mir_x64_entries(prepped, leaves, leaf_set, acc):
    if (prepped is None):
        return bytes_concat(reverse(acc))
    else:
        ir = xa_fs_mir_x64_relabel(tail(head(prepped)), leaf_set, None)
        mir_nm = ("xfn:" + nth(0, head(leaves)))
        ent = bytes_concat(["(", xa_ir_sexp_esc(mir_nm), " 0 0 t\n", xa_ir_sexp_list(ir), " nil)\n"])
        return xa_fs_mir_x64_entries(tail(prepped), tail(leaves), leaf_set, cons(ent, acc))

# Serialize AArch64 per-leaf canonical MIR entries for `(xa-air-a64-mir-dump-v2 "a64-alien-s" nil nil (...))`.
# local
def xa_fs_mir_a64_entries(prepped, lfuncs, acc):
    if (prepped is None):
        return bytes_concat(reverse(acc))
    else:
        ir = tail(head(prepped))
        afn = head(lfuncs)
        nm = xa_air_fn_name(afn)
        fb = xa_fs_a64_frame_bytes(ir, 0)
        ent = bytes_concat(
            [
                "(",
                xa_ir_sexp_esc(nm),
                " 0 ",
                str(fb),
                " t\n",
                xa_dump_air_a64_insts(ir),
                " nil",
                xa_be_a64_mir_dump_ev_data(afn, ir, None),
                ")\n"
            ]
        )
        return xa_fs_mir_a64_entries(tail(prepped), tail(lfuncs), cons(ent, acc))

# Emit canonical post-relaxation MIR dump keeping `"rt_prim_oob"` and unprefixed canonical labels.
# local
def xa_fs_build_mir(isa, prepped, leaves, lfuncs):
    if al_equal(isa, "x86-64"):
        return bytes_concat(
            [
                "(xa-air-mir-dump \"x64-alien-s\" nil nil\n(\n",
                xa_fs_mir_x64_entries(prepped, leaves, xa_fs_build_leaf_set(leaves, {}), None),
                "))\n"
            ]
        )
    else:
        return bytes_concat(
            [
                xa_be_a64_mir_dump_head("a64-alien-s", None, None),
                "(\n",
                xa_fs_mir_a64_entries(prepped, lfuncs, None),
                "))\n"
            ]
        )

# Best-effort unlink of all staged temp file paths in `tmps`.
# local
# !caps: (!fs-rw !try)
def xa_fs_cleanup_tmps(tmps):
    if (tmps is None):
        return None
    else:
        _u = xa_try((lambda : sys_unlink(head(tmps))))
        return xa_fs_cleanup_tmps(tail(tmps))

# Write each `(dst . content)` into a private sibling temp file, returning `((tmp . dst) ...)` in order.
# local
# !caps: (!fs-rw !try)
def xa_fs_stage_files(outputs, ts, idx, staged):
    if (outputs is None):
        return reverse(staged)
    else:
        it = head(outputs)
        dst = head(it)
        content = tail(it)
        tmp = (dst + (".xa-fs-tmp." + (ts + ("." + str(idx)))))
        r = xa_try((lambda : write_file(tmp, content)))
        if (vecp(r) and al_eq(r[0], sym("ok"))):
            return xa_fs_stage_files(tail(outputs), ts, al_wrap((idx + 1)), cons(cons(tmp, dst), staged))
        else:
            xa_fs_cleanup_tmps(cons(tmp, xa_fs_fst_list(staged, None)))
            raise RuntimeError(("freestanding: failed staging output " + (dst + (": " + str((r[1] if vecp(r) else r))))))

# Extract list of `car`s from a list of pairs.
# local
def xa_fs_fst_list(ps, acc):
    if (ps is None):
        return acc
    else:
        return xa_fs_fst_list(tail(ps), cons(head(head(ps)), acc))

# Atomically publish all staged `(tmp . dst)` files via `sys-rename`, cleaning up remaining temps on error.
# local
# !caps: (!fs-rw !try)
def xa_fs_publish_staged(staged):
    if (staged is None):
        return True
    else:
        it = head(staged)
        tmp = head(it)
        dst = tail(it)
        r = xa_try((lambda : sys_rename(tmp, dst)))
        if (vecp(r) and al_eq(r[0], sym("ok"))):
            return xa_fs_publish_staged(tail(staged))
        else:
            xa_fs_cleanup_tmps(xa_fs_fst_list(staged, None))
            raise RuntimeError(("freestanding: failed publishing output " + (dst + (": " + str((r[1] if vecp(r) else r))))))

# Build direct `fn-lbl-map` mapping each leaf raw name to `(list raw nil abi-words)` for both x86-64 and AArch64.
# local
def xa_fs_build_lmap(leaves, is_x64, m):
    if (leaves is None):
        return m
    else:
        lf = head(leaves)
        raw = nth(0, lf)
        aw = nth(3, lf)
        return xa_fs_build_lmap(tail(leaves), is_x64, map_put(m, raw, [raw, None, aw]))

# Build allowed direct-call target set `{raw-leaf-names...} U {"rt_prim_oob"}`.
# local
def xa_fs_build_call_set(leaves, is_x64, m):
    if (leaves is None):
        return map_put(m, "rt_prim_oob", True)
    else:
        return xa_fs_build_call_set(tail(leaves), is_x64, map_put(m, nth(0, head(leaves)), True))

# Build set of raw leaf names in the module.
# local
def xa_fs_build_leaf_set(leaves, m):
    if (leaves is None):
        return m
    else:
        return xa_fs_build_leaf_set(tail(leaves), map_put(m, nth(0, head(leaves)), True))

# Validate all parsed freestanding options and return normalized configuration vector.
# local
# !caps: (!fs-ro !try)
def xa_fs_validate_opts(opts):
    td = xa_tgt_lookup(opts.get("target"))
    _tchk = (
        True
        if (pairp(td) and al_truthy(xa_tgt_freestanding_p(td)))
        else raise_err(("freestanding: expected freestanding target, got: " + str(opts.get("target"))))
    )
    isa = xa_tgt_isa(td)
    is_x64 = al_equal(isa, "x86-64")
    fpath = opts.get("file")
    _fchk = (
        True
        if (stringp(fpath) and (al_len(fpath) > 0))
        else raise_err("freestanding: missing required --file <path.aln>")
    )
    out_obj = opts.get("out-obj")
    out_elf = opts.get("out-elf")
    out_bin = opts.get("out-bin")
    has_obj = (stringp(out_obj) and al_bool((al_len(out_obj) > 0)))
    has_elf = (stringp(out_elf) and al_bool((al_len(out_elf) > 0)))
    has_bin = (stringp(out_bin) and al_bool((al_len(out_bin) > 0)))
    _pchk = (
        True
        if (al_truthy(has_obj) or al_truthy(has_elf) or al_truthy(has_bin))
        else raise_err("freestanding: at least one primary output (--out-obj, --out-elf, or --out-bin) is required")
    )
    _echk = (
        raise_err("freestanding: --base-addr, --phys-addr, and --entry require --out-elf")
        if ((not al_truthy(has_elf)) and
            (("base-addr" in opts) or ("phys-addr" in opts) or ("entry" in opts)))
        else True
    )
    _schk = (
        raise_err("freestanding: --section requires --out-obj")
        if ((not al_truthy(has_obj)) and ("section" in opts))
        else True
    )
    sec_name = (xa_fs_validate_section(opts.get("section")) if ("section" in opts) else ".text")
    sym_pfx = xa_fs_validate_sym_pfx(opts.get("sym-prefix"))
    leaf_align = xa_fs_validate_leaf_align(opts.get("leaf-align"), al_bool((not al_truthy(is_x64))))
    tm = xa_fs_validate_trap_mode(opts.get("trap-mode"), has_obj, has_elf, has_bin)
    cwd = sys_getcwd()
    _alias = xa_fs_check_path_aliases([
        cons("--file", fpath),
        cons("--out-obj", out_obj),
        cons("--out-elf", out_elf),
        cons("--out-bin", out_bin),
        cons("--emit-header", opts.get("emit-header")),
        cons("--emit-symmap", opts.get("emit-symmap")),
        cons("--emit-mir", opts.get("emit-mir"))
    ], {}, {}, cwd)
    return [
        td,
        isa,
        is_x64,
        fpath,
        out_obj,
        out_elf,
        out_bin,
        opts.get("emit-header"),
        opts.get("emit-symmap"),
        opts.get("emit-mir"),
        sec_name,
        sym_pfx,
        leaf_align,
        head(tm),
        tail(tm),
        al_bool((not (opts.get("o2") is None))),
        al_bool((not (opts.get("allow-priv-isa") is None))),
        al_bool((not (opts.get("allow-fp-simd") is None))),
        opts.get("quoted-defs"),
        opts.get("base-addr"),
        opts.get("phys-addr"),
        opts.get("entry")
    ]

# Compile AArch64 AIR-L functions sequentially without IPRA so every `call-leaf` preserves strict AAPCS64 call-clobbers.
# local
def xa_fs_a64_compile_fns(funcs, lmap, cmod, target, acc):
    if (funcs is None):
        return xa_air_ok([reverse(acc), cmod])
    else:
        r = xa_be_a64_compile_fn_with_tgt(head(funcs), lmap, {}, cmod, None, True, target)
        if al_truthy(xa_air_err_p(r)):
            return r
        else:
            pl = tail(r)
            return xa_fs_a64_compile_fns(tail(funcs), lmap, nth(1, pl), target, cons(nth(0, pl), acc))

# Compile AIR-L module `lmod` through the x86-64 or AArch64 backend, audit final MIR, layout, and encode.
# local
def xa_fs_compile_backend(lmod, leaves, priv_m, cfg):
    isa = cfg[1]
    is_x64 = cfg[2]
    leaf_align = cfg[12]
    trap_mode = cfg[13]
    trap_sym = cfg[14]
    o2_p = cfg[15]
    allow_priv = cfg[16]
    allow_fp = cfg[17]
    ext_trap_p = al_bool((not al_eq(trap_mode, sym("inline"))))
    lmap = xa_fs_build_lmap(leaves, is_x64, {})
    call_m = xa_fs_build_call_set(leaves, is_x64, {})
    cmod0 = (
        xa_cmod_set_o2(xa_cmod_new(), True)
        if (al_truthy(is_x64) and al_truthy(o2_p))
        else xa_cmod_new()
    )
    cres = (
        xa_be_x64_compile_mod_full_opts_ex(lmod, lmap, cmod0, None, True, None, True, ext_trap_p)
        if al_truthy(is_x64)
        else xa_fs_a64_compile_fns(xa_air_mod_funcs(lmod), lmap, cmod0, xa_air_ra_target_a64(), None)
    )
    _cerr = (
        raise_err(("freestanding backend failed: " + str(tail(cres))))
        if al_truthy(xa_air_err_p(cres))
        else True
    )
    raw_irs = nth(0, tail(cres))
    cmod1 = nth(1, tail(cres))
    _nd = (
        True
        if (xa_cmod_xcmdata(cmod1) is None)
        else raise_err("freestanding: generated constant/data pool is forbidden on freestanding targets")
    )
    prepped = (
        xa_fs_x64_prep_leaves(raw_irs, cmod1, o2_p, ext_trap_p, leaf_align, al_wrap((xa_fs_x64_max_lbl_all(raw_irs, 1000) + 1)), None)
        if al_truthy(is_x64)
        else xa_fs_a64_prep_leaves(raw_irs, None)
    )
    audit_irs = xa_fs_cdr_list(prepped, None)
    _ma = xa_fs_audit_mir(audit_irs, leaves, isa, call_m, allow_priv, allow_fp, ext_trap_p)
    has_oob = xa_fs_any_oob_p(prepped, is_x64)
    lay_res = xa_fs_layout_leaves(prepped, leaves, isa, leaf_align, priv_m, 0, 0, None, None)
    enc = xa_fs_encode_authoritative(nth(0, lay_res), nth(2, lay_res), isa, leaf_align, has_oob, trap_mode, trap_sym)
    return [prepped, has_oob, nth(1, lay_res), enc]

# Extract list of `cdr`s from a list of pairs in order.
# local
def xa_fs_cdr_list(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_fs_cdr_list(tail(ps), cons(tail(head(ps)), acc))

# Assemble all requested output `(path . bytes)` pairs before any file is written.
# local
def xa_fs_build_outputs(cfg, structs, leaves, lfuncs, prepped, has_oob, lay, enc):
    td = cfg[0]
    isa = cfg[1]
    is_x64 = cfg[2]
    out_obj = cfg[4]
    out_elf = cfg[5]
    out_bin = cfg[6]
    emit_hdr = cfg[7]
    emit_sym = cfg[8]
    emit_mir = cfg[9]
    sec_name = cfg[10]
    leaf_align = cfg[12]
    trap_mode = cfg[13]
    trap_sym = cfg[14]
    code_bytes = nth(0, enc)
    trelocs = nth(1, enc)
    r4s = nth(2, enc)
    oob_off = nth(3, enc)
    outs = None
    outs_2 = (
        cons(cons(emit_hdr, xa_fs_build_header(emit_hdr, structs, leaves)), outs)
        if stringp(emit_hdr)
        else outs
    )
    outs_3 = (
        cons(cons(emit_mir, xa_fs_build_mir(isa, prepped, leaves, lfuncs)), outs_2)
        if stringp(emit_mir)
        else outs_2
    )
    outs_4 = (
        cons(
            cons(
                emit_sym,
                xa_fs_build_symmap(emit_sym, xa_tgt_name(td), isa, sec_name, leaf_align, code_bytes, has_oob, trap_mode, trap_sym, oob_off, lay, r4s)
            ),
            outs_3
        )
        if stringp(emit_sym)
        else outs_3
    )
    outs_5 = (cons(cons(out_bin, code_bytes), outs_4) if stringp(out_bin) else outs_4)
    outs_6 = (
        cons(
            cons(
                out_obj,
                xa_fs_build_obj(isa, code_bytes, trelocs, r4s, oob_off, has_oob, trap_mode, trap_sym, lay, sec_name, leaf_align)
            ),
            outs_5
        )
        if stringp(out_obj)
        else outs_5
    )
    outs_7 = (
        (
            lambda eoff:
                (
                    lambda ap:
                        cons(
                            cons(
                                out_elf,
                                xa_fs_build_elf(is_x64, code_bytes, lay, oob_off, leaf_align, head(ap), tail(ap), eoff)
                            ),
                            outs_6
                        )
                )(xa_fs_validate_elf_addrs(cfg[19], cfg[20], al_len(code_bytes), is_x64))
        )(xa_fs_find_entry_off(cfg[21], lay))
        if stringp(out_elf)
        else outs_6
    )
    return reverse(outs_7)

# Return `t` when AIR-L op `op` accepts a non-imm32 `i64` immediate suitable for freestanding loop hoisting on `is-x64`.
# local
def xa_fs_hl_op_p(op, is_x64):
    return (
        True
        if al_equal(op, "l.mul")
        else (
            True
            if al_equal(op, "l.mulh")
            else (
                True
                if al_equal(op, "l.umulh")
                else (
                    True
                    if al_equal(op, "l.add")
                    else (
                        True
                        if al_equal(op, "l.sub")
                        else (
                            True
                            if al_equal(op, "l.eq")
                            else (
                                True
                                if al_equal(op, "l.ne")
                                else (
                                    True
                                    if al_equal(op, "l.lt")
                                    else (
                                        True
                                        if al_equal(op, "l.le")
                                        else (
                                            True
                                            if al_equal(op, "l.gt")
                                            else (
                                                True
                                                if al_equal(op, "l.ge")
                                                else (
                                                    True
                                                    if al_equal(op, "l.ult")
                                                    else (
                                                        True
                                                        if al_equal(op, "l.ule")
                                                        else (
                                                            True
                                                            if al_equal(op, "l.ugt")
                                                            else (
                                                                True
                                                                if al_equal(op, "l.uge")
                                                                else (
                                                                    (al_equal(op, "l.and") or (al_equal(op, "l.or") or al_equal(op, "l.xor")))
                                                                    if al_truthy(is_x64)
                                                                    else None
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Return `c` when operand `arg` is a non-imm32 `i64` immediate (excluding `l.add` with `0`), else `nil`.
# local
def xa_fs_hl_big_imm(op, arg):
    if (al_eq(xa_air_v_op_tag(arg), sym("imm-i")) and
        (not (al_equal(op, "l.add") and al_equal(arg, [sym("imm-i"), 0])))):
        c = xa_air_v_op_arg1(arg)
        if (numberp(c) and (not f64p(c)) and (not al_truthy(xa_air_opt_kb_imm32_p(c)))):
            return c
        else:
            return None
    else:
        return None

# Tally non-imm32 `i64` immediate operand occurrences in `insts[i..n)` into `(cnt-m . keys)`.
# local
def xa_fs_hl_count_insts(insts, i, n, is_x64, cnt_m, ks):
    if (i >= n):
        return cons(cnt_m, ks)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_fs_hl_op_p(op, is_x64)) and pairp(args) and pairp(tail(args))):
            c0 = xa_fs_hl_big_imm(op, nth(0, args))
            c1 = xa_fs_hl_big_imm(op, nth(1, args))
            r0 = (
                cons(cnt_m, ks)
                if (c0 is None)
                else (
                    lambda p:
                        cons(map_put(cnt_m, c0, al_wrap((p + 1))), (cons(c0, ks) if al_num_eq(p, 0) else ks))
                )((cnt_m.get(c0) if (c0 in cnt_m) else 0))
            )
            cm1 = head(r0)
            ks1 = tail(r0)
            r1 = (
                r0
                if (c1 is None)
                else (
                    lambda p:
                        cons(map_put(cm1, c1, al_wrap((p + 1))), (cons(c1, ks1) if al_num_eq(p, 0) else ks1))
                )((cm1.get(c1) if (c1 in cm1) else 0))
            )
            return xa_fs_hl_count_insts(insts, al_wrap((i + 1)), n, is_x64, head(r1), tail(r1))
        else:
            return xa_fs_hl_count_insts(insts, al_wrap((i + 1)), n, is_x64, cnt_m, ks)

# Tally non-imm32 `i64` immediate occurrences across all loop blocks `bids`.
# local
def xa_fs_hl_count_blks(bids, bm, is_x64, cnt_m, ks):
    if (bids is None):
        return cons(cnt_m, ks)
    else:
        iv = bm.get(head(bids))
        r = xa_fs_hl_count_insts(iv, 0, al_len(iv), is_x64, cnt_m, ks)
        return xa_fs_hl_count_blks(tail(bids), bm, is_x64, head(r), tail(r))

# Scan preheader instructions `iv[i..n)` for existing non-imm32 `(= (v i64) (l.add (imm-i k) (imm-i 0)))` defs into `k -> v`.
# local
def xa_fs_hl_pre_defs(iv, i, n, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        k = (
            xa_air_v_op_arg1(nth(0, args))
            if (al_equal(op, "l.add") and
                pairp(dsts) and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                pairp(args) and
                pairp(tail(args)) and
                al_equal(nth(1, args), [sym("imm-i"), 0]) and
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")))
            else None
        )
        m1 = (
            map_put(m, k, nth(0, head(dsts)))
            if ((not (k is None)) and
                numberp(k) and
                (not f64p(k)) and
                (not al_truthy(xa_air_opt_kb_imm32_p(k))))
            else m
        )
        return xa_fs_hl_pre_defs(iv, al_wrap((i + 1)), n, m1)

# Pick the highest-frequency unchosen constant from `ks` in `cnt-m`.
# local
def xa_fs_hl_pick_best(ks, cnt_m, taken, best_k, best_w):
    if (ks is None):
        return best_k
    else:
        k = head(ks)
        w = cnt_m.get(k)
        if ((not (k in taken)) and (w > best_w)):
            return xa_fs_hl_pick_best(tail(ks), cnt_m, taken, k, w)
        else:
            return xa_fs_hl_pick_best(tail(ks), cnt_m, taken, best_k, best_w)

# Select up to `rem` constants to hoist into preheader, reusing preheader defs in `pre-m` when present.
# Returns `(list km pins-km pins id)` where `pins-km` holds only newly prepended constants (dominating all of `pre`).
# local
def xa_fs_hl_pick_n(ks, cnt_m, pre_m, valtbl, rem, id, km, pkm, ins_acc):
    if (rem <= 0):
        return [km, pkm, reverse(ins_acc), id]
    else:
        bk = xa_fs_hl_pick_best(ks, cnt_m, km, None, 0)
        if (bk is None):
            return [km, pkm, reverse(ins_acc), id]
        elif (bk in pre_m):
            return xa_fs_hl_pick_n(ks, cnt_m, pre_m, valtbl, al_wrap((rem - 1)), id, map_put(km, bk, pre_m.get(bk)), pkm, ins_acc)
        else:
            fr = xa_air_opt_fresh_var("_fshk_", id, valtbl)
            vn = head(fr)
            mi = xa_air_mk_inst([[vn, "i64"]], "l.add", [[sym("imm-i"), bk], [sym("imm-i"), 0]], None, None, None)
            return xa_fs_hl_pick_n(ks, cnt_m, pre_m, valtbl, al_wrap((rem - 1)), tail(fr), map_put(km, bk, vn), map_put(pkm, bk, vn), cons(mi, ins_acc))

# Rewrite hoisted immediate operands in `insts[i..n)` to `(var vn)` according to `km`; returns new vec or `nil`.
# local
def xa_fs_hl_rw_insts(insts, i, n, is_x64, km, acc, chg):
    if (i >= n):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_fs_hl_op_p(op, is_x64)) and pairp(args) and pairp(tail(args))):
            a0 = nth(0, args)
            a1 = nth(1, args)
            c0 = xa_fs_hl_big_imm(op, a0)
            c1 = xa_fs_hl_big_imm(op, a1)
            h0 = (al_bool((not (c0 is None))) and al_bool((c0 in km)))
            h1 = (al_bool((not (c1 is None))) and al_bool((c1 in km)))
            if (al_truthy(h0) or al_truthy(h1)):
                na0 = ([sym("var"), km.get(c0)] if al_truthy(h0) else a0)
                na1 = ([sym("var"), km.get(c1)] if al_truthy(h1) else a1)
                nins = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    cons(na0, cons(na1, tail(tail(args)))),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_fs_hl_rw_insts(insts, al_wrap((i + 1)), n, is_x64, km, cons(nins, acc), True)
            else:
                return xa_fs_hl_rw_insts(insts, al_wrap((i + 1)), n, is_x64, km, cons(ins, acc), chg)
        else:
            return xa_fs_hl_rw_insts(insts, al_wrap((i + 1)), n, is_x64, km, cons(ins, acc), chg)

# Rewrite hoisted immediate operands across every block in `bids`.
# local
def xa_fs_hl_rw_blks(bids, bm, is_x64, km):
    if (bids is None):
        return bm
    else:
        b = head(bids)
        iv = bm.get(b)
        nv = xa_fs_hl_rw_insts(iv, 0, al_len(iv), is_x64, km, None, None)
        return xa_fs_hl_rw_blks(tail(bids), (bm if (nv is None) else map_put(bm, b, nv)), is_x64, km)

# Prepend `pins` at the start of `pv` (before existing instructions so `br` compare-branch fusion stays intact).
# local
def xa_fs_hl_vec_prepend(pins, pv, i, n, acc):
    if pairp(pins):
        return xa_fs_hl_vec_prepend(tail(pins), pv, i, n, cons(head(pins), acc))
    elif (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_fs_hl_vec_prepend(None, pv, al_wrap((i + 1)), n, cons(al_vec_ref(pv, i), acc))

# Hoist non-imm32 loop-invariant constants across all natural loops `hdrs` into their preheaders.
# local
def xa_fs_hl_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, is_x64, chg):
    if (hdrs is None):
        return [bm, entry_ins, id, chg]
    else:
        h = head(hdrs)
        li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl)
        bids = nth(1, li)
        pre = nth(2, li)
        if ((pre is None) or
            (numberp(pre) and (pre in hm)) or
            (not al_truthy(xa_air_opt_lh_loop_safe_p(bids, bm)))):
            return xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, is_x64, chg)
        else:
            cr = xa_fs_hl_count_blks(bids, bm, is_x64, {}, None)
            pre_m = (
                {}
                if al_eq(pre, sym("entry"))
                else (
                    lambda e0:
                        (
                            lambda pm0:
                                (
                                    (lambda pv0: xa_fs_hl_pre_defs(pv0, 0, al_len(pv0), pm0))(bm.get(pre))
                                    if (numberp(pre) and (not al_num_eq(pre, 0)))
                                    else pm0
                                )
                        )(xa_fs_hl_pre_defs(e0, 0, al_len(e0), {}))
                )(bm.get(0))
            )
            pr = xa_fs_hl_pick_n(tail(cr), head(cr), pre_m, valtbl, 4, id, {}, {}, None)
            km = nth(0, pr)
            pkm = nth(1, pr)
            pins = nth(2, pr)
            nid = nth(3, pr)
            if al_num_eq(al_len(km), 0):
                return xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, nid, is_x64, chg)
            else:
                bm1 = xa_fs_hl_rw_blks(bids, bm, is_x64, km)
                if (pins is None):
                    return xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, entry_ins, nid, is_x64, True)
                elif al_eq(pre, sym("entry")):
                    return xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, xa_append_fast(entry_ins, pins), nid, is_x64, True)
                else:
                    pv = bm1.get(pre)
                    pv_rw = xa_fs_hl_rw_insts(pv, 0, al_len(pv), is_x64, pkm, None, None)
                    pv2 = (pv if (pv_rw is None) else pv_rw)
                    npv = xa_fs_hl_vec_prepend(pins, pv2, 0, al_len(pv2), None)
                    return xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, map_put(bm1, pre, npv), entry_ins, nid, is_x64, True)

# Compute nearest common dominator of block ids `a` and `b` using immediate-dominator map `idom` and RPO numbering `rn`.
# local
def xa_fs_hl_lca(a, b, idom, rn):
    if al_num_eq(a, b):
        return a
    elif (rn.get(a) > rn.get(b)):
        pa = idom.get(a)
        if ((pa is None) or al_num_eq(pa, a)):
            return 0
        else:
            return xa_fs_hl_lca(pa, b, idom, rn)
    else:
        pb = idom.get(b)
        if ((pb is None) or al_num_eq(pb, b)):
            return 0
        else:
            return xa_fs_hl_lca(a, pb, idom, rn)

# Collect per-constant `(lca-blk . use-count)` across reachable blocks `b..nb-1` for both `l.add (imm-i k) 0` and big `imm-i k`.
# local
def xa_fs_hl_scan_const_blks(bm, b, nb, is_x64, idom, rn, lca_m, cnt_m, ks):
    if (b >= nb):
        return [lca_m, cnt_m, ks]
    elif (not (b in rn)):
        return xa_fs_hl_scan_const_blks(bm, al_wrap((b + 1)), nb, is_x64, idom, rn, lca_m, cnt_m, ks)
    else:
        iv = bm.get(b)
        cm = head(xa_fs_hl_count_insts(iv, 0, al_len(iv), is_x64, {}, None))
        pm = xa_fs_hl_pre_defs(iv, 0, al_len(iv), {})
        r = xa_fs_hl_upd_blks(xa_append_fast(map_keys(cm), map_keys(pm)), b, idom, rn, lca_m, cnt_m, ks)
        return xa_fs_hl_scan_const_blks(bm, al_wrap((b + 1)), nb, is_x64, idom, rn, nth(0, r), nth(1, r), nth(2, r))

# Update `(lca-m cnt-m ks)` with every constant in `ck` seen in block `b`.
# local
def xa_fs_hl_upd_blks(ck, b, idom, rn, lca_m, cnt_m, ks):
    if (ck is None):
        return [lca_m, cnt_m, ks]
    else:
        k = head(ck)
        if (k in lca_m):
            return xa_fs_hl_upd_blks(tail(ck), b, idom, rn, map_put(lca_m, k, xa_fs_hl_lca(lca_m.get(k), b, idom, rn)), map_put(cnt_m, k, al_wrap((cnt_m.get(k) + 1))), ks)
        else:
            return xa_fs_hl_upd_blks(tail(ck), b, idom, rn, map_put(lca_m, k, b), map_put(cnt_m, k, 1), cons(k, ks))

# Filter constants appearing in `>= 2` blocks whose LCA is `lca` (never promoting across calls).
# local
def xa_fs_hl_pick_multi(ks, lca_m, cnt_m, valtbl, id, target_m, km, pins_m):
    if (ks is None):
        return [km, pins_m]
    else:
        k = head(ks)
        if (cnt_m.get(k) < 2):
            return xa_fs_hl_pick_multi(tail(ks), lca_m, cnt_m, valtbl, id, target_m, km, pins_m)
        else:
            lca = lca_m.get(k)
            fr = xa_air_opt_fresh_var("_fslca_", id, valtbl)
            vn = head(fr)
            mi = xa_air_mk_inst([[vn, "i64"]], "l.add", [[sym("imm-i"), k], [sym("imm-i"), 0]], None, None, None)
            prev = (pins_m.get(lca) if (lca in pins_m) else None)
            return xa_fs_hl_pick_multi(tail(ks), lca_m, cnt_m, valtbl, tail(fr), map_put(target_m, k, lca), map_put(km, k, vn), map_put(pins_m, lca, cons(mi, prev)))

# Replace `(= (old i64) (l.add (imm-i k) (imm-i 0)))` for `k` in `km` by recording `old -> (var new)` in `subst`, dropping old def.
# local
def xa_fs_hl_drop_dups(iv, i, n, km, acc, subst):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), subst)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        k = (
            xa_air_v_op_arg1(nth(0, args))
            if (al_equal(op, "l.add") and
                pairp(dsts) and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                pairp(args) and
                pairp(tail(args)) and
                al_equal(nth(1, args), [sym("imm-i"), 0]) and
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")))
            else None
        )
        if ((not (k is None)) and (k in km)):
            return xa_fs_hl_drop_dups(iv, al_wrap((i + 1)), n, km, acc, map_put(subst, nth(0, head(dsts)), [sym("var"), km.get(k)]))
        else:
            return xa_fs_hl_drop_dups(iv, al_wrap((i + 1)), n, km, cons(ins, acc), subst)

# Apply LCA constant deduplication across all blocks `b..nb-1` (only for call-free functions).
# local
def xa_fs_hl_dedup_lca_pass1(bm, b, nb, is_x64, km, pins_m, subst):
    if (b >= nb):
        return cons(bm, subst)
    else:
        iv0 = bm.get(b)
        dr = xa_fs_hl_drop_dups(iv0, 0, al_len(iv0), km, None, subst)
        iv1 = head(dr)
        rw = xa_fs_hl_rw_insts(iv1, 0, al_len(iv1), is_x64, km, None, None)
        iv2 = (iv1 if (rw is None) else rw)
        iv3 = (xa_fs_hl_vec_prepend(pins_m.get(b), iv2, 0, al_len(iv2), None) if (b in pins_m) else iv2)
        return xa_fs_hl_dedup_lca_pass1(map_put(bm, b, iv3), al_wrap((b + 1)), nb, is_x64, km, pins_m, tail(dr))

# Substitute dropped duplicate `l.add (imm-i k) 0` variable names across every instruction and terminator of `blocks`.
# local
def xa_fs_hl_subst_blks(blks, subst, acc):
    if (blks is None):
        return reverse(acc)
    else:
        blk = head(blks)
        iv = xa_air_blk_insts(blk)
        niv = xa_air_opt_subst_insts_if_changed(iv, 0, al_len(iv), subst)
        ntm = (None if (xa_air_blk_term(blk) is None) else xa_air_opt_subst_term(xa_air_blk_term(blk), subst))
        nblk = xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            niv,
            ntm,
            xa_air_blk_attrs(blk)
        )
        return xa_fs_hl_subst_blks(tail(blks), subst, cons(nblk, acc))

# True when every block `b..nb-1` is free of calls/barriers (`xa-air-opt-lh-loop-safe-p`).
# local
def xa_fs_hl_all_safe_p(bm, b, nb):
    if (b >= nb):
        return True
    elif (not al_truthy(xa_air_opt_lh_loop_safe_p([b], bm))):
        return None
    else:
        return xa_fs_hl_all_safe_p(bm, al_wrap((b + 1)), nb)

# Hoist non-imm32 `i64` constants out of call-free natural loops and share cross-block duplicates at their dominator LCA.
# local
def xa_fs_hoist_imm64_fn(fn, is_x64):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb <= 1) or
        (blkidx is None) or
        (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))):
        return fn
    else:
        valtbl = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, {})
        if al_num_eq(al_len(hm), 0):
            return fn
        else:
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            bm0 = xa_air_opt_licm_bm_init(blocks, 0, nb, {})
            hdrs = xa_air_opt_licm_headers(rpo, hm, None)
            res = xa_fs_hl_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm0, None, 0, is_x64, None)
            bm1 = nth(0, res)
            do_lca = (xa_fs_hl_all_safe_p(bm1, 0, nb) if (nth(1, res) is None) else None)
            sc = (
                xa_fs_hl_scan_const_blks(bm1, 0, nb, is_x64, idom, rn, {}, {}, None)
                if al_truthy(do_lca)
                else None
            )
            pm = (
                None
                if (sc is None)
                else xa_fs_hl_pick_multi(nth(2, sc), nth(0, sc), nth(1, sc), valtbl, 0, {}, {}, {})
            )
            has_lca = (al_bool((not (pm is None))) and al_bool((al_len(nth(0, pm)) > 0)))
            lp = (
                xa_fs_hl_dedup_lca_pass1(bm1, 0, nb, is_x64, nth(0, pm), nth(1, pm), {})
                if al_truthy(has_lca)
                else None
            )
            bm2 = (head(lp) if al_truthy(has_lca) else bm1)
            subst = (tail(lp) if al_truthy(has_lca) else None)
            chg = al_or(nth(3, res), lambda: has_lca)
            if (not al_truthy(chg)):
                return fn
            else:
                blks0 = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, bm2, None)
                blks1 = (
                    xa_fs_hl_subst_blks(blks0, subst, None)
                    if (al_truthy(has_lca) and (al_len(subst) > 0))
                    else blks0
                )
                blks2 = (
                    blks1
                    if (nth(1, res) is None)
                    else xa_air_opt_licm_entry_pre(blks1, nth(1, res), blkidx, valtbl)
                )
                return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(blks2))

# Attach `"loop-opt"` and `"no-loop-vec"` to each freestanding `-O2` AIR-L function so full scalar AIR-L `-O2` runs.
# local
def xa_fs_tag_o2_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        as0 = xa_air_fn_attrs(fn)
        as1 = (as0 if al_truthy(xa_air_v_has_attr_p(as0, "loop-opt")) else cons("loop-opt", as0))
        as2 = (as1 if al_truthy(xa_air_v_has_attr_p(as1, "no-loop-vec")) else cons("no-loop-vec", as1))
        nfn = xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            as2
        )
        return xa_fs_tag_o2_fns(tail(fns), cons(nfn, acc))

# Apply `xa-fs-hoist-imm64-fn` to every function in a freestanding `-O2` AIR-L module.
# local
def xa_fs_hoist_imm64_fns(fns, is_x64, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_fs_hoist_imm64_fns(tail(fns), is_x64, cons(xa_fs_hoist_imm64_fn(head(fns), is_x64), acc))

# Run freestanding AIR-L optimization (`-O2` attaches `loop-opt` + `no-loop-vec` and hoists non-imm32 loop constants).
# local
def xa_fs_opt_lmod(m0, o2_p, is_x64):
    m1 = (
        xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_fs_tag_o2_fns(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        )
        if al_truthy(o2_p)
        else m0
    )
    opt = xa_air_opt_l_mod(m1)
    lmod0 = (
        raise_err(("freestanding AIR-L opt failed: " + str(tail(opt))))
        if al_truthy(xa_air_err_p(opt))
        else tail(opt)
    )
    if al_truthy(o2_p):
        return xa_air_mk_mod(
            xa_air_mod_name(lmod0),
            xa_air_mod_data(lmod0),
            xa_fs_hoist_imm64_fns(xa_air_mod_funcs(lmod0), is_x64, None),
            xa_air_mod_attrs(lmod0)
        )
    else:
        return lmod0

# Main freestanding compiler CLI entrypoint (`x86-64-none`, `aarch64-none`); returns `0` on success.
# !caps: (!io !fs !try)
def xa_fs_compile_cli(av):
    opts = xa_fs_parse_cli(av, {})
    cfg = xa_fs_validate_opts(opts)
    isa = cfg[1]
    is_x64 = cfg[2]
    fpath = cfg[3]
    sym_pfx = cfg[11]
    trap_mode = cfg[13]
    trap_sym = cfg[14]
    o2_p = cfg[15]
    allow_priv = cfg[16]
    allow_fp = cfg[17]
    qdefs = cfg[18]
    raw_forms = xa_std_parse_lisp(read_file(fpath))
    forms = (raw_forms if (qdefs is None) else xa_fs_extract_qdefs(raw_forms, qdefs))
    meta = xa_fs_scan_src_meta(forms, sym_pfx, allow_fp, None, None)
    structs = head(meta)
    leaves = tail(meta)
    _nonempty = (True if pairp(leaves) else raise_err("freestanding: module contains zero leaf definitions"))
    _sval = xa_fs_validate_leaf_syms(leaves, trap_mode, trap_sym, {})
    routines = xa_air_rt_s_expand_mod(forms)
    m0 = xa_air_rt_lower_mod("freestanding", routines, isa)
    lmod = xa_fs_opt_lmod(m0, o2_p, is_x64)
    vr = xa_air_verify_mod_opts(lmod, True)
    _vchk = (
        True
        if al_truthy(head(vr))
        else raise_err(("freestanding AIR verify failed: " + xa_air_drv_join_errs(nth(1, vr), "")))
    )
    priv_m = xa_fs_audit_lmod(lmod, isa, xa_fs_build_leaf_set(leaves, {}), allow_priv, allow_fp)
    be = xa_fs_compile_backend(lmod, leaves, priv_m, cfg)
    outs = xa_fs_build_outputs(cfg, structs, leaves, xa_air_mod_funcs(lmod), nth(0, be), nth(1, be), nth(2, be), nth(3, be))
    staged = xa_fs_stage_files(outs, al_sub(xa_xif_sha256_hex(sys_random_bytes(16)), 0, 16), 0, None)
    _pub = xa_fs_publish_staged(staged)
    return 0

