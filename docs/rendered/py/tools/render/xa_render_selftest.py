# [Alien pure view (python) | 93 fns, 0 structs | 70 effectful]
# effects: sys-exec=20
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits
def al_f64_floor(x):
    import math
    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))
def al_f64_ceil(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.ceil(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r
def al_f64_trunc(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.trunc(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r

# Assert that none of `needles` appear in pre-bound haystack `h`.
# macro
def xar_st_m_has_none_in(h, *needles):
    if (needles is None):
        return [sym("not"), None]
    elif (tail(needles) is None):
        return [sym("not"), [sym("xar-str-contains-p"), h, head(needles)]]
    else:
        return [sym("and"), [sym("not"), [sym("xar-str-contains-p"), h, head(needles)]], [sym("xar-st-m-has-none-in"), h, *tail(needles)]]

# Evaluate `hay` once and assert that none of the listed substrings appear in it.
# macro
def xar_st_m_has_none(hay, *needles):
    if (needles is None):
        return [sym("progn"), hay, [sym("not"), None]]
    else:
        return [sym("let"), [[sym("h#"), hay]], [sym("xar-st-m-has-none-in"), sym("h#"), *needles]]

# Evaluate `hay` once and check `(:has s1 ...)` and `(:no s1 ...)` substring assertions.
# macro
def xar_st_m_chk(hay, *clauses):
    go = (lambda self, h, cls, acc: (
        reverse(acc)
        if (cls is None)
        else (
            lambda cl:
                (
                    lambda chk:
                        self(self, h, tail(cls), cons(chk, acc))
                )((
                        [sym("xar-st-m-has-none-in"), h, *tail(cl)]
                        if al_eq(head(cl), sym(":no"))
                        else [sym("xar-has-all-in"), h, *tail(cl)]
                    ))
        )(head(cls))
    ))
    if (clauses is None):
        return [sym("progn"), hay, [sym("not"), None]]
    else:
        return [sym("let"), [[sym("h#"), hay]], [sym("and"), *(go(go, sym("h#"), clauses, None))]]

# Render `forms` to one or more targets `(var lang [ann])`, binding each output string in a flat `let`.
# macro
def xar_st_m_render(forms, specs, *body):
    bforms = ([None] if (body is None) else body)
    go = (lambda self, f, sp, acc: (
        reverse(acc)
        if (sp is None)
        else (
            lambda it:
                (
                    lambda v:
                        (
                            lambda lg:
                                (
                                    lambda an:
                                        self(self, f, tail(sp), cons([v, [sym("xar-st-m-r"), f, lg, an]], acc))
                                )((None if (tail(tail(it)) is None) else head(tail(tail(it)))))
                        )(head(tail(it)))
                )(head(it))
        )(head(sp))
    ))
    return [sym("let"), [[sym("fs#"), forms]], [sym("let"), go(go, sym("fs#"), specs, None), *bforms]]

# Render `forms` with original `src` to one or more targets, binding each output string in a flat `let`.
# macro
def xar_st_m_render_src(src, forms, specs, *body):
    bforms = ([None] if (body is None) else body)
    go = (lambda self, s, f, sp, acc: (
        reverse(acc)
        if (sp is None)
        else (
            lambda it:
                (
                    lambda v:
                        (
                            lambda lg:
                                (
                                    lambda an:
                                        (
                                            lambda rhs:
                                                self(self, s, f, tail(sp), cons([v, rhs], acc))
                                        )(([sym("xar-st-m-rgo"), s, f, an] if al_eq(lg, sym(":go")) else ([sym("xar-st-m-rcmp-src"), s, f, ([sym("map")] if (an is None) else an)] if al_eq(lg, sym(":cmp-src")) else ([sym("xar-st-m-rcmp"), f, ("" if (an is None) else an), [sym("map")]] if al_eq(lg, sym(":cmp")) else [sym("xar-st-m-rs"), s, f, lg, an]))))
                                )((None if (tail(tail(it)) is None) else head(tail(tail(it)))))
                        )(head(tail(it)))
                )(head(it))
        )(head(sp))
    ))
    return [sym("let"), [[sym("src#"), src], [sym("fs#"), forms]], [sym("let"), go(go, sym("src#"), sym("fs#"), specs, None), *bforms]]

# Validate one or more `(ok-var err-var fname content kind)` specs in `td` with automatic unlink.
# macro
def xar_st_m_with_val(td, specs, *body):
    bforms = ([None] if (body is None) else body)
    go = (lambda self, tdv, sp: (
        [sym("progn"), *bforms]
        if (sp is None)
        else (
            lambda it:
                (
                    lambda okv:
                        (
                            lambda errv:
                                (
                                    lambda fn:
                                        (
                                            lambda cnt:
                                                (
                                                    lambda knd:
                                                        [sym("bind"), [okv, errv], [sym("xar-st-m-val"), tdv, fn, cnt, knd], self(self, tdv, tail(sp))]
                                                )(head(tail(tail(tail(tail(it))))))
                                        )(head(tail(tail(tail(it)))))
                                )(head(tail(tail(it))))
                        )(head(tail(it)))
                )(head(it))
        )(head(sp))
    ))
    return [sym("let"), [[sym("td#"), td]], go(go, sym("td#"), specs)]

# Format boolean diagnostic flags `((label expr) ...)` into `" k1=<t|nil> k2=<t|nil>..."`.
# macro
def xar_st_m_flags(*pairs):
    go = (lambda self, ps, acc: (
        reverse(acc)
        if (ps is None)
        else (
            lambda p:
                self(self, tail(ps), cons([sym("xar-st-m-tf"), head(tail(p))], cons((" " + head(p) + "="), acc)))
        )(head(ps))
    ))
    return [sym("cat"), *(go(go, pairs, None))]

# Format validator result triples `((label ok err) ...)` using `xar-okstr`.
# macro
def xar_st_m_okstrs(*triples):
    go = (lambda self, ts, first, acc: (
        reverse(acc)
        if (ts is None)
        else (
            lambda it:
                (
                    lambda lbl:
                        self(self, tail(ts), None, cons([sym("xar-okstr"), head(tail(it)), head(tail(tail(it)))], cons(lbl, acc)))
                )(((head(it) + "=") if al_truthy(first) else (" " + head(it) + "=")))
        )(head(ts))
    ))
    return [sym("cat"), *(go(go, triples, True, None))]

# Return `"t"` for truthy and `"nil"` for nil in self-test diagnostic strings.
# local
def xar_st_m_tf(b):
    if al_truthy(b):
        return "t"
    else:
        return "nil"

# Render `forms` to `lang` and return only the rendered output string.
# local
def xar_st_m_r(forms, lang, ann):
    out, _d, _s, _i, _l = xar_render_program(forms, lang, ann)
    return out

# Render `forms` with original `src` to `lang` and return only the rendered output string.
# local
def xar_st_m_rs(src, forms, lang, ann):
    out, _d, _s, _i, _l = xar_render_program_src(src, forms, lang, ann)
    return out

# Render `forms` with original `src` to Go and return only the rendered output string.
# local
def xar_st_m_rgo(src, forms, ann):
    out, _d, _s, _i, _l = xar_render_go_program_src(src, forms, ann)
    return out

# Render `forms` with original `src` to Compact Alien and return only the rendered output string.
# local
def xar_st_m_rcmp_src(src, forms, docmap):
    out, _d, _s, _i, _l = xar_render_compact_src(src, forms, docmap)
    return out

# Render `forms` from AST to Compact Alien and return only the rendered output string.
# local
def xar_st_m_rcmp(forms, pfx, docmap):
    out, _d, _s, _i, _l = xar_render_compact(forms, pfx, docmap)
    return out

# Write `content` to `td/fname`, validate with `kind`, unlink temp files, and return `(values ok err)`.
# local
# !caps: (!io !fs !exec)
def xar_st_m_val(td, fname, content, kind):
    p = xar_path_join(td, fname)
    write_file(p, content)
    ok, err = (xar_validate_py(p) if al_equal(kind, "py") else (xar_validate_js(p) if al_equal(kind, "js") else (xar_validate_ts(p) if al_equal(kind, "ts") else (xar_validate_rust(p, td) if al_equal(kind, "rust") else (xar_validate_go(p) if al_equal(kind, "go") else (xar_validate_erl(p, td) if al_equal(kind, "erl") else xar_validate_cpp(p)))))))
    xar_safe_unlink(p)
    if (al_equal(kind, "erl") and (al_len(fname) > 4)):
        xar_safe_unlink(xar_path_join(td, (al_sub(fname, 0, al_wrap((al_len(fname) - 4))) + ".beam")))
    return (ok, err)

# Print a `[PASS]` or `[FAIL]` self-test status line with optional detail text and return the boolean
# outcome.
# !caps: !io
def xar_st_report(name, ok, detail):
    print((("[PASS] " if al_truthy(ok) else "[FAIL] ") + name + ("" if al_num_eq(al_len(detail), 0) else (" -- " + detail))))
    return ok

# ---- Optional-tool preflight (python3/node are OPTIONAL; missing => explicit [SKIP]) ----
# sys-exec resolves bare names only in /usr/bin:/bin:/usr/local/bin: probe those dirs in that
# exact order (preferring Python >= 3.10 for PEP 634 match/case checks) plus validated
# $HOME/.local/bin and exec by absolute path. Skips are appended to <td>/skips.log.
# !caps: !fs-ro
def xar_exec_file_p(p):
    st = sys_stat(p)
    return (
        al_bool((not (st is None))) and
        (al_bool((not al_truthy(nth(3, st)))) and al_bool((not al_num_eq((nth(2, st) & 73), 0))))
    )

# Check that a system directory/binary (e.g. /usr/local/bin/python3) is not world-writable and
# (if group-writable) is owned by root or current user's group.
# !caps: !exec
def xar_trusted_sys_path_p(p):
    sh_cmd = "chk() { m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; [ \"$4\" = root ] || [ -O \"$1\" ] || return 1;; esac; return 0; }; d=$(dirname -- \"$1\"); [ -f \"$1\" ] && [ -x \"$1\" ] && chk \"$d\" && chk \"$1\""
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", p], "")
    return al_bool(al_num_eq(head(ex), 0))

# Probe a list of standard binary directories for an executable regular file matching the requested
# tool name.
# !caps: !fs-ro
def xar_which_loop(name, dirs):
    if (dirs is None):
        return ""
    else:
        p = (head(dirs) + "/" + name)
        if al_truthy(xar_exec_file_p(p)):
            return p
        else:
            return xar_which_loop(name, tail(dirs))

# Safely locate an executable in `$HOME/.local/bin` only if both directory and binary pass ownership
# and non-world-writable checks.
# !caps: !exec
def xar_which_local(name):
    sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", name], "")
    if al_num_eq(head(ex), 0):
        return head(tail(ex))
    else:
        return ""

# Probe a candidate Python binary to ensure its version is >= 3.10 as required by rendered Python code.
# !caps: !exec
def xar_py310_ok_p(p):
    ex = sys_exec([p, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 10) else 1)"], "")
    return al_bool(al_num_eq(head(ex), 0))

# Scan candidate Python paths with executable and optional `/usr/local/` trust checks, preferring the first >= 3.10 interpreter while keeping an older fallback.
# !caps: (!fs-ro !exec)
def xar_which_py_loop(cands, first_any, check_trust):
    if (cands is None):
        return (None, first_any)
    else:
        p = head(cands)
        if ((al_len(p) > 0) and
            al_truthy(xar_exec_file_p(p)) and
            ((not al_truthy(check_trust)) or
                (not al_truthy(string_eq_at(p, 0, "/usr/local/"))) or
                al_truthy(xar_trusted_sys_path_p(p)))):
            if al_truthy(xar_py310_ok_p(p)):
                return (True, p)
            else:
                return xar_which_py_loop(tail(cands), (p if al_equal(first_any, "") else first_any), check_trust)
        else:
            return xar_which_py_loop(tail(cands), first_any, check_trust)

# Resolve the best available `python3` binary across trusted system paths first, then user-owned `~/.local/bin` versioned candidates.
# !caps: (!fs-ro !exec)
def xar_which_py():
    ok0, p0 = xar_which_py_loop(["/usr/bin/python3", "/bin/python3", "/usr/local/bin/python3"], "", True)
    if al_truthy(ok0):
        return p0
    else:
        loc_cands = [
            xar_which_local("python3"),
            xar_which_local("python3.12"),
            xar_which_local("python3.11"),
            xar_which_local("python3.10")
        ]
        _ok1, p1 = xar_which_py_loop(loc_cands, p0, None)
        return p1

# Resolve an optional host tool (`python3`/`node`) to its absolute path across standard bin dirs and
# validated `$HOME/.local/bin`.
# !caps: (!fs-ro !exec)
def xar_which(name):
    if al_equal(name, "python3"):
        return xar_which_py()
    else:
        p = xar_which_loop(name, ["/usr/bin", "/bin", "/usr/local/bin"])
        if al_equal(p, ""):
            return xar_which_local(name)
        else:
            return p

# Verify that a cached tool path from the self-test temp directory still points to a trusted system or owned `~/.local/bin` executable.
# !caps: (!fs-ro !exec)
def xar_trusted_cached_tool_p(name, p):
    if al_equal(p, ""):
        return True
    elif (al_equal(p, ("/usr/bin/" + name)) or al_equal(p, ("/bin/" + name))):
        return xar_exec_file_p(p)
    elif al_equal(p, ("/usr/local/bin/" + name)):
        return (xar_trusted_sys_path_p(p) if al_truthy(xar_exec_file_p(p)) else None)
    elif al_equal(name, "python3"):
        return (
            al_equal(p, xar_which_local("python3")) or
            (
                al_equal(p, xar_which_local("python3.12")) or
                (al_equal(p, xar_which_local("python3.11")) or al_equal(p, xar_which_local("python3.10")))
            )
        )
    else:
        return al_equal(p, xar_which_local(name))

# Confirm that a self-test cache directory is a non-symlink, user-owned `0700` directory before trusting cached tool paths inside it.
# !caps: !exec
def xar_cache_dir_safe_p(td):
    sh_cmd = "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -O \"$1\" ] && [ \"$(stat -c '%a' -- \"$1\" 2>/dev/null)\" = 700 ]"
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", td], "")
    return al_bool(al_num_eq(head(ex), 0))

# Atomically write a resolved tool path (`chmod 600` + rename) into `td` so parallel self-test workers skip redundant tool discovery.
# !caps: !exec
def xar_write_tool_cache(td, name, p):
    sh_cmd = "t=$(mktemp \"$1/.tmp.tool.XXXXXX\") || exit 1; printf '%s' \"$3\" > \"$t\" && chmod 600 -- \"$t\" && mv -f -- \"$t\" \"$1/tool_$2.path\" || { rm -f -- \"$t\"; exit 1; }"
    return sys_exec(["/bin/sh", "-c", sh_cmd, "_", td, name, p], "")

# Read-only cached lookup inside self-test temp dir (written atomically by xar-preflight-td before
# spawning workers). Strictly validates both td ownership/mode and the cached executable against
# the trusted system/$HOME/.local/bin allowlist; refuses any untrusted path.
# !caps: (!fs !exec)
def xar_which_cached(name, ref_path):
    td = xar_td_of(ref_path)
    cf = ("" if al_equal(td, "") else (td + "/tool_" + name + ".path"))
    if ((al_len(cf) > 0) and (not (sys_stat(cf) is None)) and al_truthy(xar_cache_dir_safe_p(td))):
        p = read_file(cf)
        if al_truthy(xar_trusted_cached_tool_p(name, p)):
            return p
        else:
            return xar_which(name)
    else:
        return xar_which(name)

# Extract the `xa_render_st_*` self-test temporary directory prefix from a test file path for skip
# logging.
def xar_td_of(path):
    pos = string_find(path, "xa_render_st_", 0)
    if (pos < 0):
        return ""
    else:
        sl = string_find(path, "/", pos)
        if (sl < 0):
            return path
        else:
            return al_sub(path, 0, sl)

# Extract the enclosing self-test temp directory (including per-case `c_<idx>` subdirectories) from a path so `[SKIP]` notices log to the right `skips.log`.
def xar_skip_td_of(path):
    pos = string_find(path, "xa_render_st_", 0)
    if (pos < 0):
        return ""
    else:
        sl = string_find(path, "/", pos)
        if (sl < 0):
            return path
        else:
            nxt = al_wrap((sl + 1))
            if al_truthy(string_eq_at(path, nxt, "c_")):
                sl2 = string_find(path, "/", nxt)
                if (sl2 < 0):
                    return path
                else:
                    return al_sub(path, 0, sl2)
            else:
                return al_sub(path, 0, sl)

# Emit an explicit `[SKIP]` line for a missing optional tool and record it in the self-test
# `skips.log`.
# !caps: (!io !fs)
def xar_skip(tool, label, ref_path):
    td = xar_skip_td_of(ref_path)
    print(("[SKIP] " + label + ": " + tool + " not found"))
    if al_equal(td, ""):
        None
    else:
        lp = (td + "/skips.log")
        old = ("" if (sys_stat(lp) is None) else read_file(lp))
        write_file(lp, (old + tool + "|" + label + "\n"))
    return None

# Count newline characters in a string (used to tally recorded `[SKIP]` entries in `skips.log`).
def xar_count_nl(s, idx, acc):
    if (idx >= al_len(s)):
        return acc
    else:
        return xar_count_nl(s, al_wrap((idx + 1)), (al_wrap((acc + 1)) if al_num_eq(al_at(s, idx), 10) else acc))

# Read `skips.log` from the self-test temp directory and return the total number of skipped
# optional-tool checks.
# !caps: !fs
def xar_skip_count(td):
    lp = (td + "/skips.log")
    if (sys_stat(lp) is None):
        return 0
    else:
        return xar_count_nl(read_file(lp), 0, 0)

# "t" / "nil" / "skip" for report details
def xar_okstr(ok, err):
    if al_equal(err, "SKIPPED"):
        return "skip"
    elif al_truthy(ok):
        return "t"
    else:
        return "nil"

# Run an optional tool and compare trimmed stdout against `want`, returning (values ok-p detail-str).
# When `tool-path` is empty, logs `[SKIP]` and returns `(values t "SKIPPED")` without substituting expected stdout.
# !caps: (!io !fs !exec)
def xar_exec_expect(tool_name, tool_path, argv, stdin_s, want, label, ref_path):
    if al_equal(tool_path, ""):
        xar_skip(tool_name, label, ref_path)
        return (True, "SKIPPED")
    else:
        res = sys_exec(argv, stdin_s)
        rc = head(res)
        got = xar_trim(head(tail(res)))
        err = xar_trim(nth(2, res))
        if (al_num_eq(rc, 0) and al_equal(got, want)):
            return (True, got)
        else:
            return (None, ("rc=" + str(rc) + " got=" + got + " err=" + err))

# Boolean form of `xar-exec-expect` for `let*` bindings: true when the live run matched `want` or the
# optional tool is absent (an explicit `[SKIP]` is logged; expected stdout is never substituted).
# !caps: (!io !fs !exec)
def xar_exec_expect_ok(tool_name, tool_path, argv, stdin_s, want, label, ref_path):
    ok, _det = xar_exec_expect(tool_name, tool_path, argv, stdin_s, want, label, ref_path)
    return ok

# Return a parenthetical note when either optional live-execution detail is "SKIPPED", or "" when both ran.
def xar_live_skip_note(d1, d2):
    if (al_equal(d1, "SKIPPED") or al_equal(d2, "SKIPPED")):
        return " (optional live exec SKIPPED)"
    else:
        return ""

# Run dependency preflight for optional external validator tools, print availability, and cache resolved paths in `td` for parallel workers.
# !caps: (!io !fs !exec)
def xar_preflight_td(td):
    print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/rustc/g++/go/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---")
    py = xar_which("python3")
    nd = xar_which("node")
    tsc = xar_which("tsc")
    gf = xar_which("gofmt")
    el = xar_which("erlc")
    erl = xar_which("erl")
    rs = xar_which("rustc")
    gp = xar_which("g++")
    go = xar_which("go")
    sw = xar_which("swiftc")
    kt = xar_which("kotlinc")
    xar_write_tool_cache(td, "go", go)
    xar_write_tool_cache(td, "python3", py)
    xar_write_tool_cache(td, "node", nd)
    xar_write_tool_cache(td, "tsc", tsc)
    xar_write_tool_cache(td, "gofmt", gf)
    xar_write_tool_cache(td, "erlc", el)
    xar_write_tool_cache(td, "erl", erl)
    xar_write_tool_cache(td, "rustc", rs)
    xar_write_tool_cache(td, "g++", gp)
    xar_write_tool_cache(td, "swiftc", sw)
    xar_write_tool_cache(td, "kotlinc", kt)
    print(("  python3: " + ("MISSING" if al_equal(py, "") else py)))
    print(("  node: " + ("MISSING" if al_equal(nd, "") else nd)))
    print(("  tsc: " + ("MISSING" if al_equal(tsc, "") else tsc)))
    print(("  gofmt: " + ("MISSING" if al_equal(gf, "") else gf)))
    print(("  erlc: " + ("MISSING" if al_equal(el, "") else el)))
    print(("  erl: " + ("MISSING" if al_equal(erl, "") else erl)))
    print(("  rustc: " + ("MISSING" if al_equal(rs, "") else rs)))
    print(("  g++: " + ("MISSING" if al_equal(gp, "") else gp)))
    print(("  go: " + ("MISSING" if al_equal(go, "") else go)))
    print(("  swiftc: " + ("MISSING" if al_equal(sw, "") else sw)))
    print(("  kotlinc: " + ("MISSING" if al_equal(kt, "") else kt)))
    return print("--- end preflight ---")

# Print the startup dependency preflight banner reporting whether optional host validator tools
# were found.
# !caps: (!io !fs-ro !exec)
def xar_preflight():
    print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/g++/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---")
    py = xar_which("python3")
    nd = xar_which("node")
    tsc = xar_which("tsc")
    gf = xar_which("gofmt")
    el = xar_which("erlc")
    erl = xar_which("erl")
    gp = xar_which("g++")
    sw = xar_which("swiftc")
    kt = xar_which("kotlinc")
    print(("  python3: " + ("MISSING" if al_equal(py, "") else py)))
    print(("  node: " + ("MISSING" if al_equal(nd, "") else nd)))
    print(("  tsc: " + ("MISSING" if al_equal(tsc, "") else tsc)))
    print(("  gofmt: " + ("MISSING" if al_equal(gf, "") else gf)))
    print(("  erlc: " + ("MISSING" if al_equal(el, "") else el)))
    print(("  erl: " + ("MISSING" if al_equal(erl, "") else erl)))
    print(("  g++: " + ("MISSING" if al_equal(gp, "") else gp)))
    print(("  swiftc: " + ("MISSING" if al_equal(sw, "") else sw)))
    print(("  kotlinc: " + ("MISSING" if al_equal(kt, "") else kt)))
    return print("--- end preflight ---")

# Syntax-check a rendered Python file via `python3 -c 'import ast...'`, returning `(values t
# "SKIPPED")` if `python3` is absent.
# !caps: (!io !fs !exec)
def xar_validate_py(path):
    py = xar_which_cached("python3", path)
    if al_equal(py, ""):
        xar_skip("python3", ("python syntax check " + path), path)
        return (True, "SKIPPED")
    else:
        res = sys_exec([py, "-c", "import ast, sys; ast.parse(open(sys.argv[1]).read())", path], "")
        return (al_bool(al_num_eq(head(res), 0)), nth(2, res))

# Syntax-check a rendered JS file via `node --check`, returning `(values t "SKIPPED")` if `node` is
# absent.
# !caps: (!io !fs !exec)
def xar_validate_js(path):
    node = xar_which_cached("node", path)
    if al_equal(node, ""):
        xar_skip("node", ("javascript syntax check " + path), path)
        return (True, "SKIPPED")
    else:
        res = sys_exec([node, "--check", path], "")
        return (al_bool(al_num_eq(head(res), 0)), nth(2, res))

# Validate rendered TypeScript via Node `stripTypeScriptTypes` plus ESM `--check`, returning
# `(values t "SKIPPED")` if `node` or `stripTypeScriptTypes` is unavailable.
# !caps: (!io !fs !exec)
def xar_validate_ts(path):
    node = xar_which_cached("node", path)
    if al_equal(node, ""):
        xar_skip("node", ("typescript syntax check " + path), path)
        return (True, "SKIPPED")
    else:
        js_cmd = ("const fs=require('fs'), m=require('module'), cp=require('child_process');" + "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}" + "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});" + "const r=cp.spawnSync(process.execPath,['--input-type=module','--check'],{input:out,encoding:'utf8'});" + "if(r.status!==0){process.stderr.write(r.stderr||'esm check failed');process.exit(r.status||1);}")
        res = sys_exec([node, "-e", js_cmd, path], "")
        if (al_num_eq(head(res), 0) and al_equal(nth(1, res), "NO_STRIP_TS")):
            xar_skip("node(stripTypeScriptTypes)", ("typescript syntax check " + path), path)
            return (True, "SKIPPED")
        else:
            return (al_bool(al_num_eq(head(res), 0)), nth(2, res))

# Validate self-contained rendered Rust via `rustc --edition=2021 --crate-type=lib --emit=metadata`,
# returning `(values t "SKIPPED")` if `rustc` is absent.
# !caps: (!io !fs !exec)
def xar_validate_rust(path, td):
    rs = xar_which_cached("rustc", path)
    if al_equal(rs, ""):
        xar_skip("rustc", ("rust syntax check " + path), path)
        return (True, "SKIPPED")
    else:
        rmeta = xar_path_join(td, "check.rmeta")
        res = sys_exec([rs, "--edition=2021", "--crate-type=lib", "--emit=metadata", "-o", rmeta, path], "")
        xar_safe_unlink(rmeta)
        return (al_bool(al_num_eq(head(res), 0)), nth(2, res))

# Validate rendered Go output syntax via `gofmt -e`, reporting an explicit `[SKIP]` when `gofmt` is absent.
# !caps: (!io !fs !exec)
def xar_validate_go(path):
    gf = xar_which_cached("gofmt", path)
    if al_equal(gf, ""):
        xar_skip("gofmt", "go syntax check", path)
        return (True, "SKIPPED")
    else:
        res = sys_exec([gf, "-e", path], "")
        return (al_bool(al_num_eq(head(res), 0)), nth(2, res))

# Validate rendered Erlang output by compiling with `erlc` into a temp directory, reporting an explicit `[SKIP]` when `erlc` is absent.
# !caps: (!io !fs !exec)
def xar_validate_erl(path, td):
    erlc = xar_which_cached("erlc", path)
    if al_equal(erlc, ""):
        xar_skip("erlc", "erlang erlc check", path)
        return (True, "SKIPPED")
    else:
        res = sys_exec([erlc, "-o", td, path], "")
        return (al_bool(al_num_eq(head(res), 0)), (nth(1, res) + nth(2, res)))

# Validate rendered C++20 output via `g++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only`, reporting an explicit `[SKIP]` when `g++` is absent.
# !caps: (!io !fs !exec)
def xar_validate_cpp(path):
    gpp = xar_which_cached("g++", path)
    if al_equal(gpp, ""):
        xar_skip("g++", "c++20 syntax check", path)
        return (True, "SKIPPED")
    else:
        res = sys_exec([gpp, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", path], "")
        return (al_bool(al_num_eq(head(res), 0)), nth(2, res))

# Compile a rendered C++20 program with `tool` (`g++` or `clang++`) under `-std=c++20 -Wall -Wextra -Werror` and execute it, expecting exit 0 and `want-out`.
# !caps: (!io !fs !exec)
def xar_compile_run_cpp(tool, path, td, want_out):
    bin = xar_which_cached(tool, path)
    if al_equal(bin, ""):
        xar_skip(tool, ("c++20 compile+run (" + tool + ")"), path)
        return (True, "SKIPPED")
    else:
        exe = xar_path_join(td, ("run_" + tool))
        cres = sys_exec([bin, "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", exe], "")
        if (not al_num_eq(head(cres), 0)):
            xar_safe_unlink(exe)
            return (None, (tool + " compile: " + nth(2, cres)))
        else:
            rres = sys_exec([exe], "")
            xar_safe_unlink(exe)
            if (al_num_eq(head(rres), 0) and al_equal(nth(1, rres), want_out)):
                return (True, "")
            else:
                return (None, (tool + " run rc=" + str(head(rres)) + " out=" + nth(1, rres) + " err=" + nth(2, rres)))

# Synthetic Alien program exercising exports, structs, shadowing `let*`, `mv-let`, `case`, `cond`,
# `match`, f64, vectors, and quotes.
def xar_st_synthetic_src():
    return ("(export calc-pt)\n" + "(defstruct pt x y)\n" + "(defstruct box tag inner)\n" + "(defun-local helper-inc (x)\n" + "  (let* ((x (fx+ x 1))\n" + "         (y (fx* x 2))\n" + "         (x (fx+ y 3)))\n" + "    x))\n" + "(defun match-stmt-demo (bx)\n" + "  (match bx\n" + "    ((box 'ok (pt px py)) (fx+ px py))\n" + "    (_ 0)))\n" + "(defun calc-pt (a b s m v)\n" + "  (let ((pt1 (make-pt a b))\n" + "        (a (fx+ a 10)))\n" + "    (mv-let (q r) (values (fx+ a b) (mod a 3))\n" + "      (let* ((fn (lambda (k) (fx+ k q)))\n" + "             (sub (slice s 0 2))\n" + "             (ch (char-code-at sub 0))\n" + "             (mv1 (map-put (make-map) 'k r))\n" + "             (has (map-has mv1 'k))\n" + "             (got (map-get mv1 'k))\n" + "             (v0 (vec-ref v 0))\n" + "             (fv (f64+ (f64 1) (f64 \"2.5\")))\n" + "             (c1 (case got ((0 1) 'low) (2 'two) (else 'other)))\n" + "             (c2 (cond ((null has) (error \"missing\")) ((fx> ch 0) (funcall fn r)) (t 0)))\n" + "             (m1 (match (make-box 'ok pt1)\n" + "                   ((box 'ok (pt px py)) (fx+ px py))\n" + "                   (_ (error \"bad box\")))))\n" + "        (let ((e1 (+ 1 (let ((z 2)) (if (fx= z 2) (fx+ m1 c2) (error \"never\"))))))\n" + "          (values e1 v0 fv c1 (helper-inc 4) #(1 2 3) '(a 1 \"x\")))))))\n")

# Strip trailing ASCII whitespace and newlines from a string.
def xar_trim_ws_end(s, i):
    if (i <= 0):
        return ""
    else:
        cc = al_at(s, al_wrap((i - 1)))
        if (al_num_eq(cc, 10) or al_num_eq(cc, 13) or al_num_eq(cc, 32) or al_num_eq(cc, 9)):
            return xar_trim_ws_end(s, al_wrap((i - 1)))
        else:
            return al_sub(s, 0, i)

# Convenience wrapper trimming trailing whitespace from a string (e.g. `sys-exec` stdout).
def xar_trim(s):
    return xar_trim_ws_end(s, al_len(s))

# Create a scratch `/tmp/xa_render_st_XXXXXX` directory via `mktemp -d` for self-test syntax and
# execution checks.
# !caps: !exec
def xar_make_temp_dir():
    res = sys_exec(["mktemp", "-d", "/tmp/xa_render_st_XXXXXX"], "")
    if al_num_eq(head(res), 0):
        raw = nth(1, res)
        td = xar_trim_ws_end(raw, al_len(raw))
        if (al_len(td) > 0):
            return td
        else:
            return None
    else:
        return None

# Remove `skips.log` and the self-test temporary directory once all checks complete.
# !caps: (!fs-rw !exec)
def xar_rm_temp_dir(td):
    if (not (td is None)):
        return sys_exec(["/bin/rm", "-rf", "--", td], "")
    else:
        return None

# Self-test rendering the synthetic all-features program to py/js/ts/rust and validating Python/JS
# syntax and idioms.
# !caps: (!io !fs !exec)
def xar_st_synthetic(td):
    return xar_with_parsed(
        "synthetic-all-features",
        forms,
        xar_st_synthetic_src(),
        xar_st_m_render(forms, (py_out("py", True))(js_out("js", True), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "syn",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda has_pure:
                    (
                        lambda has_idioms:
                            (
                                lambda ok:
                                    xar_st_report("synthetic-all-features", ok, (
                                        "py ast.parse=0, js node--check=0, ts/rust idioms ok"
                                        if al_truthy(ok)
                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("pure"(has_pure), "idioms"(has_idioms)) + " py_err=" + py_err + " js_err=" + js_err)
                                    ))
                            )((
                                    ((has_idioms if al_truthy(has_pure) else None) if al_truthy(js_ok) else None)
                                    if al_truthy(py_ok)
                                    else None
                                ))
                    )((
                            (
                                (
                                    xar_str_contains_p(rs_out, "pub struct ")
                                    if al_truthy(xar_str_contains_p(ts_out, "export interface "))
                                    else None
                                )
                                if al_truthy(xar_str_contains_p(js_out, "function "))
                                else None
                            )
                            if al_truthy(xar_has_all(py_out, "@dataclass(frozen=True)", "match "))
                            else None
                        ))
            )((
                    xar_has_all(js_out, "pure view (js)", "0 effectful")
                    if al_truthy(xar_has_all(py_out, "pure view (python)", "0 effectful"))
                    else None
                ))
        ))
    )

# Self-test verifying pure-by-default banners, static capability comments/tags (`!io`, `!fs-ro`,
# `!dyn`, `!exec`), and absence of legacy `!pure`/`!IMPURE` markers.
# !caps: (!io !fs !exec)
def xar_st_effects_pure_by_default(td):
    src = ("(def pure-add ((x i64) (y i64)) -> i64 (+ x y))\n" + "(def log-msg ((s str)) -> i64 !io (print s) 0)\n" + "(def read-and-log ((p str)) -> i64 (!io !fs-ro) (print (read-file p)) 0)\n" + "(def apply-dyn ((f (fn (i64) i64)) (x i64)) -> i64 !dyn (funcall f x))\n" + "(def run-cmd ((cmd str)) -> i64 !exec (car (sys-exec (list cmd) \"\")))\n")
    return xar_with_parsed(
        "effects-pure-by-default",
        forms,
        src,
        (
            lambda py_out, _d1, _s1, ef1, _l1:
                xar_st_m_render(forms, js_out("js")(ts_out("ts"), rs_out("rust")), (
                    lambda cmp_out, _d5, _s5, ef5, _l5:
                        xar_with_py_js_check(
                            td,
                            "eff",
                            py_out,
                            js_out,
                            py_ok,
                            py_err,
                            js_ok,
                            js_err,
                            (
                                lambda re_cmp:
                                    (
                                        lambda no_legacy:
                                            (
                                                lambda has_banner:
                                                    (
                                                        lambda has_caps:
                                                            (
                                                                lambda ok:
                                                                    xar_st_report("effects-pure-by-default", ok, (
                                                                        "py ast.parse=0, js node--check=0, pure-by-default & !io/!fs-ro/!dyn/!exec ok"
                                                                        if al_truthy(ok)
                                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("leg"(no_legacy), "bnr"(has_banner), "caps"(has_caps)) + " py_err=" + py_err + " js_err=" + js_err)
                                                                    ))
                                                            )((
                                                                    (
                                                                        ((has_caps if al_truthy(has_banner) else None) if al_truthy(no_legacy) else None)
                                                                        if al_truthy(js_ok)
                                                                        else None
                                                                    )
                                                                    if al_truthy(py_ok)
                                                                    else None
                                                                ))
                                                    )((
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            xar_has_all(cmp_out, "-> i64 !io", "-> i64 (!io !fs-ro)", "-> i64 !dyn")
                                                                            if (not (head(re_cmp) is None))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xar_has_all(rs_out, "// !caps: !dyn\n", "// !caps: (!io !fs-ro)\n"))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xar_str_contains_p(ts_out, "@caps !dyn"))
                                                                    else None
                                                                )
                                                                if al_truthy(xar_has_all(js_out, "@caps !io", "@caps (!io !fs-ro)", "@caps !dyn"))
                                                                else None
                                                            )
                                                            if al_truthy(xar_has_all(
                                                                py_out,
                                                                "# !caps: !io\n",
                                                                "# !caps: (!io !fs-ro)\n",
                                                                "# !caps: !dyn\n",
                                                                "# !caps: !exec\n"
                                                            ))
                                                            else None
                                                        ))
                                            )((
                                                    (
                                                        (
                                                            xar_str_contains_p(js_out, "[Alien pure view (js) | 5 fns, 0 structs | 4 effectful]")
                                                            if al_truthy(xar_has_all(
                                                                py_out,
                                                                "[Alien pure view (python) | 5 fns, 0 structs | 4 effectful]",
                                                                "effects: sys-exec=1"
                                                            ))
                                                            else None
                                                        )
                                                        if al_num_eq(ef5, 4)
                                                        else None
                                                    )
                                                    if al_num_eq(ef1, 4)
                                                    else None
                                                ))
                                    )((
                                            al_bool((not al_truthy(xar_str_contains_p(py_out, "!IMPURE")))) and
                                            (
                                                al_bool((not al_truthy(xar_str_contains_p(js_out, "!IMPURE")))) and
                                                (
                                                    al_bool((not al_truthy(xar_str_contains_p(py_out, "!pure")))) and
                                                    al_bool((not al_truthy(xar_str_contains_p(js_out, "@pure"))))
                                                )
                                            )
                                        ))
                            )(xar_parse_lisp(cmp_out))
                        )
                )(*(xar_render_program(forms, "compact", None))))
        )(*(xar_render_program(forms, "py", None)))
    )

# Stress self-test rendering `bench/mini_alien.aln` (when present) to Python and JS and
# syntax-checking both.
# !caps: (!io !fs !exec)
def xar_st_mini_alien(td):
    if (not al_truthy(xar_regular_file_p("bench/mini_alien.aln"))):
        xar_skip("bench/mini_alien.aln", "stress-mini-alien", (td + "/x"))
        return True
    else:
        t0 = sys_time_ns()
        return xar_with_parsed(
            "stress-mini-alien",
            forms,
            read_file("bench/mini_alien.aln"),
            (
                lambda py_out, df, _st, _imp, pyl:
                    (
                        lambda js_out, _df2, _st2, _imp2, jsl:
                            (
                                lambda dt_ms:
                                    xar_with_py_js_check(
                                        td,
                                        "mini",
                                        py_out,
                                        js_out,
                                        py_ok,
                                        py_err,
                                        js_ok,
                                        js_err,
                                        (
                                            lambda ok:
                                                xar_st_report("stress-mini-alien", ok, (
                                                    ("defuns=" + str(df) + " py_lines=" + str(pyl) + " js_lines=" + str(jsl) + " render_ms=" + dt_ms)
                                                    if al_truthy(ok)
                                                    else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + " py_err=" + py_err + " js_err=" + js_err)
                                                ))
                                        )((js_ok if al_truthy(py_ok) else None))
                                    )
                            )(xar_format_ms((sys_time_ns() - t0)))
                    )(*(xar_render_program(forms, "js", None)))
            )(*(xar_render_program(forms, "py", None)))
        )

# Self-test checking gradual type hints, PEP 484 / JSDoc / TS / Rust signatures, typed containers,
# and short alias ops across all 4 target languages.
# !caps: (!io !fs !exec)
def xar_st_typed_hints(td):
    src = ("(defstruct point (x i64) (y i64))\n" + "(defstruct box (val f64))\n" + "(defstruct legacy-pt (x y))\n" + "(defstruct node (tag sym) val (next any))\n" + "(struct pair-box (a i64) (b str))\n" + "(defun add-pts ((a point) (b point)) -> point\n" + "  (let (((x i64) (fx+ (point-x a) (point-x b)))\n" + "        ((y i64) (fx+ (point-y a) (point-y b))))\n" + "    (make-point x y)))\n" + "(defun-local stats-fn ((xs (list i64)) (m (map str i64)) (fv f64-vec) n (f (fn (i64) i64))) -> (values i64 str)\n" + "  (let* (((k i64) (funcall f (vec-ref xs 0)))\n" + "         (v (f64-vec-ref fv 0)))\n" + "    (values (fx+ k (map-get m \"a\")) (number-to-string n))))\n" + "(def short-ops ((s str) (xs (list i64)) (v f64)) -> (values i64 str)\n" + "  (bind (k c) (values (len xs) (byte s 0))\n" + "    (let* ((m0 (map))\n" + "           (m1 (map \"a\" k \"b\" c))\n" + "           (m2 (put m1 \"c\" (int v)))\n" + "           (m3 (del m2 \"b\"))\n" + "           (ok (has m3 \"a\"))\n" + "           (g (get m3 \"a\"))\n" + "           (s1 (cat (sub s 0 1) (str g)))\n" + "           (x0 (at xs 0))\n" + "           (sy (sym s1)))\n" + "      (values (if ok (+ x0 g) 0) (str sy)))))\n" + "(def- local-inc ((x i64)) -> i64 (+ x 1))\n")
    return xar_with_parsed(
        "typed-hints-all-langs",
        forms,
        src,
        xar_st_m_render(forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "ty",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda py_chk:
                    (
                        lambda js_chk:
                            (
                                lambda ts_chk:
                                    (
                                        lambda rs_chk:
                                            (
                                                lambda ok:
                                                    xar_st_report("typed-hints-all-langs", ok, (
                                                        "py ast.parse=0 + PEP484, js node--check=0 + JSDoc, ts/rust typed ok"
                                                        if al_truthy(ok)
                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                    ))
                                            )((
                                                    (
                                                        (
                                                            ((rs_chk if al_truthy(ts_chk) else None) if al_truthy(js_chk) else None)
                                                            if al_truthy(py_chk)
                                                            else None
                                                        )
                                                        if al_truthy(js_ok)
                                                        else None
                                                    )
                                                    if al_truthy(py_ok)
                                                    else None
                                                ))
                                    )(xar_has_all(
                                            rs_out,
                                            "pub fn add_pts(a: Point, b: Point) -> Point",
                                            "pub x: i64,",
                                            "pub val: f64,",
                                            "HashMap<String, i64>",
                                            "Vec<f64>",
                                            "pub struct PairBox",
                                            "pub fn short_ops(s: String, xs: Vec<i64>, v: f64) -> (i64, String)",
                                            "HashMap::new()",
                                            "HashMap::from([(\"a\", k), (\"b\", c)])",
                                            "al_at(s, 0)",
                                            "(v as i64)",
                                            "g.to_string()"
                                        ))
                            )(xar_has_all(
                                    ts_out,
                                    "export function addPts(a: Point, b: Point): Point",
                                    "readonly x: bigint;",
                                    "readonly val: number;",
                                    "ReadonlyMap<string, bigint>",
                                    "Float64Array",
                                    "export interface PairBox",
                                    "export function shortOps(s: string, xs: readonly bigint[], v: number): [bigint, string]",
                                    "new Map()",
                                    "al_len(xs)"
                                ))
                    )(xar_has_all(
                            js_out,
                            "@param {Point}",
                            "@returns {Point}",
                            "new Map([[\"a\", k], [\"b\", c]])",
                            "al_at(s, 0n)",
                            "al_int(v)"
                        ))
            )(xar_has_all(
                    py_out,
                    "def add_pts(a: Point, b: Point) -> Point:",
                    "x: int",
                    "val: float",
                    "list[int]",
                    "dict[str, int]",
                    "list[float]",
                    "tuple[int, str]",
                    "y: object",
                    "class PairBox:",
                    "def short_ops(s: str, xs: list[int], v: float) -> tuple[int, str]:",
                    "al_at(s, 0)",
                    "al_int(v)",
                    "map_del(m2, \"b\")",
                    "def local_inc(x: int) -> int:"
                ))
        ))
    )

# Self-test verifying source-preserving compact rewriting: canonical renames, preserved
# comments/quotes, shadowing safety, size shrink, and re-parse parity.
# !caps: !io
def xar_st_compact():
    src = ("; keep-this-comment!\n" + "(defstruct pt (x i64) (y i64))\n" + "(defun-local helper ((n i64)) -> i64 (fx+ n 1))\n" + "(defun process ((s str) (i i64) (v vec) (fv f64-vec)) -> i64\n" + "  (mv-let (a b) (values (string-length s) (vec-ref v 0))\n" + "    (let* ((m0 (make-map))\n" + "           (m1 (map-put m0 \"k\" (number-to-string a)))\n" + "           (g (map-get m1 \"k\"))\n" + "           (c (char-code-at s i))\n" + "           (msg (string-append g \"\\n\\\"ok\\\"\"))\n" + "           (q '(defun string-append map-get))\n" + "           (fv-ok (fx+ (f64-vec-len fv) (f64->int (f64-vec-ref fv 0))))\n" + "           (sh1 (let ((str \"x\")) (number-to-string 5)))\n" + "           (sh2 (let ((sub (lambda (x) x))) (sub 1)))\n" + "           (sh3 (let ((string-length (lambda (x) x)) (sub 1))\n" + "                  (fx+ (string-length sub) (len msg)))))\n" + "      (fx+ (helper b) (fx+ c (fx+ (string-length (car q)) (fx+ fv-ok (fx+ (string-length sh1) (fx+ sh2 sh3)))))))))\n")
    return xar_with_parsed(
        "compact-rerender-roundtrip",
        forms,
        src,
        (
            lambda cmp_out:
                (
                    lambda has_renames:
                        (
                            lambda has_comment:
                                (
                                    lambda has_quote:
                                        (
                                            lambda has_f64vec:
                                                (
                                                    lambda has_shadow:
                                                        (
                                                            lambda has_types:
                                                                (
                                                                    lambda shrank_ok:
                                                                        (
                                                                            lambda reparsed_std:
                                                                                (
                                                                                    lambda reparsed_fast:
                                                                                        (
                                                                                            lambda parse_ok:
                                                                                                (
                                                                                                    lambda ok:
                                                                                                        xar_st_report("compact-rerender-roundtrip", ok, (
                                                                                                            "renames, comments, f64-vec, quote-safety, shadowing, shrink, and parse-lisp ok"
                                                                                                            if al_truthy(ok)
                                                                                                            else ("renames=" + xar_st_m_tf(has_renames) + xar_st_m_flags("comment"(has_comment), "quote"(has_quote), "f64vec"(has_f64vec), "shadow"(has_shadow), "types"(has_types), "shrink"(shrank_ok), "parse"(parse_ok)))
                                                                                                        ))
                                                                                                )((
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        ((parse_ok if al_truthy(shrank_ok) else None) if al_truthy(has_types) else None)
                                                                                                                        if al_truthy(has_shadow)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy(has_f64vec)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_truthy(has_quote)
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_truthy(has_comment)
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(has_renames)
                                                                                                        else None
                                                                                                    ))
                                                                                        )((
                                                                                                al_bool((not (head(reparsed_fast) is None))) and
                                                                                                (
                                                                                                    al_bool(al_num_eq(xar_proper_list_len(reparsed_std), 3)) and
                                                                                                    al_bool(al_num_eq(xar_proper_list_len(tail(reparsed_fast)), 3))
                                                                                                )
                                                                                            ))
                                                                                )(xar_parse_lisp(cmp_out))
                                                                        )(xa_std_parse_lisp(cmp_out))
                                                                )((
                                                                        al_bool((al_len(cmp_out) < al_len(src))) and
                                                                        al_bool(al_num_eq(xar_count_lines(cmp_out), xar_count_lines(src)))
                                                                    ))
                                                        )(xar_str_contains_p(cmp_out, "((s str) (i i64) (v vec) (fv f64-vec)) -> i64"))
                                                )(xar_has_all(cmp_out, "(number-to-string 5)", "(sub 1)", "(string-length sub)"))
                                        )(xar_has_all(cmp_out, "(f64-vec-len fv)", "(f64-vec-ref fv 0)"))
                                )(xar_str_contains_p(cmp_out, "'(defun string-append map-get)"))
                        )(xar_str_contains_p(cmp_out, "; keep-this-comment!"))
                )(xar_has_all(
                        cmp_out,
                        "(def ",
                        "(def- ",
                        "(struct ",
                        "(bind ",
                        "(map)",
                        "(cat ",
                        "(get ",
                        "(number-to-string a)",
                        "(vec-ref v 0)",
                        "(char-code-at s i)"
                    ))
        )(xar_st_m_rcmp_src(src, forms, {}))
    )

# Self-test checking `(requires ...)` / `(ensures ...)` contract emission plus `i64-vec`, `f64-vec`,
# and `xa-jit-sandbox` rendering across all 5 targets.
# !caps: (!io !fs !exec)
def xar_st_contracts(td):
    src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" + "  (requires (<= lo hi))\n" + "  (ensures (and (>= result lo) (<= result hi)))\n" + "  (if (< x lo) lo (if (> x hi) hi x)))\n" + "(def vec-op-demo ((xs i64-vec) (fv f64-vec) (g f64-vec)) -> i64\n" + "  (requires (> (vec-len xs) 0))\n" + "  (ensures (>= result 0))\n" + "  (let* ((v1 (i64-vec-make 3 1))\n" + "         (v2 (i64-vec-from-list '(1 2 3)))\n" + "         (v3 (i64-vec-set v1 0 9))\n" + "         (s1 (i64-vec-sum v3))\n" + "         (fv2 (f64-vec-set fv 0 (f64 1)))\n" + "         (fsum (f64-vec-sum (f64-vec-scale (f64-vec-mul (f64-vec-add fv2 g) fv) (f64 2))))\n" + "         (jb (xa-jit-sandbox '((def id (z) z)) \"id\" '(1))))\n" + "    (if (and (i64-vecp v2) (f64-vecp fv)) (+ (i64-vec-len xs) (+ (i64-vec-ref v2 0) (+ s1 (int fsum)))) jb)))\n")
    return xar_with_parsed(
        "contracts-and-wave1",
        forms,
        src,
        xar_st_m_render(forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), (
            lambda cmp_out:
                xar_with_py_js_check(
                    td,
                    "ctr",
                    py_out,
                    js_out,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    (
                        lambda py_chk:
                            (
                                lambda js_chk:
                                    (
                                        lambda ts_chk:
                                            (
                                                lambda rs_chk:
                                                    (
                                                        lambda cmp_chk:
                                                            (
                                                                lambda ok:
                                                                    xar_st_report("contracts-and-wave1", ok, (
                                                                        "py/js/ts/rust/compact contracts + i64-vec/f64-vec/sandbox ok"
                                                                        if al_truthy(ok)
                                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "cmp_chk"(cmp_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                                    ))
                                                            )((
                                                                    (
                                                                        (
                                                                            (
                                                                                ((cmp_chk if al_truthy(rs_chk) else None) if al_truthy(ts_chk) else None)
                                                                                if al_truthy(js_chk)
                                                                                else None
                                                                            )
                                                                            if al_truthy(py_chk)
                                                                            else None
                                                                        )
                                                                        if al_truthy(js_ok)
                                                                        else None
                                                                    )
                                                                    if al_truthy(py_ok)
                                                                    else None
                                                                ))
                                                    )(xar_has_all(
                                                            cmp_out,
                                                            "(requires (<= lo hi))",
                                                            "(requires (> (vec-len xs) 0))",
                                                            "(f64-vec-set ",
                                                            "(f64-vecp fv)",
                                                            "(ensures (>= result 0))"
                                                        ))
                                            )(xar_has_all(
                                                    rs_out,
                                                    "debug_assert!((lo <= hi));",
                                                    "debug_assert!(((result >= lo) && (result <= hi)));",
                                                    "xs: Vec<i64>",
                                                    "f64_vec_set(",
                                                    "let result ="
                                                ))
                                    )(xar_has_all(
                                            ts_out,
                                            "@requires (lo <= hi)",
                                            "@ensures ((result >= lo) && (result <= hi))",
                                            "f64VecSet(",
                                            "xs: bigint[]"
                                        ))
                            )(xar_has_all(
                                    js_out,
                                    "@requires (lo <= hi)",
                                    "@ensures ((result >= lo) && (result <= hi))",
                                    "f64VecSet(",
                                    "(fv instanceof Float64Array)",
                                    "@param {bigint[]} xs"
                                ))
                    )(xar_has_all(
                            py_out,
                            "assert (lo <= hi), \"requires\"",
                            "assert ((result >= lo) and (result <= hi)), \"ensures\"",
                            "return result",
                            "xs: list[int]",
                            "f64_vec_set(",
                            "isinstance(fv, list)",
                            "sum("
                        ))
                )
        )(xar_st_m_rcmp_src(src, forms, {})))
    )

# Self-test checking `(data ...)` ADTs, recursive Rust `Box<T>`, `t`/`else` match defaults,
# `(decreases ...)` comments, and mmap/Unix-socket I/O accounting.
# !caps: (!io !fs !exec)
def xar_st_adt_and_decreases(td):
    src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" + "(def eval-expr ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Lit n) n)\n" + "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n" + "(def sample-expr () -> Expr\n" + "  (Add (Lit 2) (Lit 3)))\n" + "(def is-lit ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Lit _) 1)\n" + "    (t 0)))\n" + "(def is-lit-expr ((e Expr)) -> i64\n" + "  (+ 0 (match e\n" + "         ((Lit _) 1)\n" + "         (t 0))))\n" + "(def is-add ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Add _ _) 1)\n" + "    (else 0)))\n" + "(def bool-t ((b bool)) -> i64\n" + "  (match b\n" + "    (t 1)\n" + "    (else 0)))\n" + "(def sum-to ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (ensures (>= result 0))\n" + "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" + "(def wave1-demo ((p str) (a f64) (x f64-vec) (y f64-vec)) -> i64\n" + "  (let* ((raw (mmap-file p))\n" + "         (ax (f64-vec-axpy a x y))\n" + "         (st (xa-jit-sandbox-stats))\n" + "         (srv (unix-listen \"/tmp/s\"))\n" + "         (cli (unix-connect \"/tmp/s\"))\n" + "         (acc (unix-accept srv))\n" + "         (ln (unix-read-line acc))\n" + "         (wr (unix-write cli \"ok\")))\n" + "    (unix-close acc)\n" + "    (unix-close cli)\n" + "    (unix-close srv)\n" + "    (+ (len raw) (+ (f64-vec-len ax) (+ (len st) (+ (len ln) wr))))))\n")
    return xar_with_parsed(
        "adt-and-decreases",
        forms,
        src,
        xar_st_m_render(forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), (
            lambda cmp_out:
                xar_with_py_js_check(
                    td,
                    "adt",
                    py_out,
                    js_out,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    (
                        lambda py_chk:
                            (
                                lambda js_chk:
                                    (
                                        lambda ts_chk:
                                            (
                                                lambda rs_chk:
                                                    (
                                                        lambda cmp_fast:
                                                            (
                                                                lambda cmp_chk:
                                                                    (
                                                                        lambda ok:
                                                                            xar_st_report("adt-and-decreases", ok, (
                                                                                "py ast.parse=0, js node--check=0, ts/rust/compact data + decreases + wave1 ok"
                                                                                if al_truthy(ok)
                                                                                else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "cmp_chk"(cmp_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                                            ))
                                                                    )((
                                                                            (
                                                                                (
                                                                                    (
                                                                                        ((cmp_chk if al_truthy(rs_chk) else None) if al_truthy(ts_chk) else None)
                                                                                        if al_truthy(js_chk)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(py_chk)
                                                                                    else None
                                                                                )
                                                                                if al_truthy(js_ok)
                                                                                else None
                                                                            )
                                                                            if al_truthy(py_ok)
                                                                            else None
                                                                        ))
                                                            )((
                                                                    xar_has_all(cmp_out, "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))", "(decreases n)")
                                                                    if (not (head(cmp_fast) is None))
                                                                    else None
                                                                ))
                                                    )(xar_parse_lisp(cmp_out))
                                            )(xar_has_all(
                                                    rs_out,
                                                    "#[derive(Debug, Clone, PartialEq)]",
                                                    "pub enum Expr",
                                                    "Lit(i64),",
                                                    "Add(Box<Expr>, Box<Expr>),",
                                                    "Expr::Add(Box::new(Expr::Lit(2)), Box::new(Expr::Lit(3)))",
                                                    "_ => {",
                                                    "true => {",
                                                    "// decreases: n"
                                                ))
                                    )(xar_has_all(
                                            ts_out,
                                            "export type Expr = ",
                                            "export function Lit(",
                                            "export function Add(",
                                            "} else {",
                                            "(__xar_m === true)",
                                            "// decreases: n"
                                        ))
                            )(xar_has_all(
                                    js_out,
                                    "@typedef",
                                    "function Lit(n)",
                                    "function Add(a, b)",
                                    "} else {",
                                    "(__xar_m === true)",
                                    "// decreases: n",
                                    "mmapFile(",
                                    "f64VecAxpy("
                                ))
                    )(xar_has_all(
                            py_out,
                            "@dataclass(frozen=True)",
                            "class Lit:",
                            "class Add:",
                            "Expr = Lit | Add",
                            "case _:",
                            "case True:",
                            "(1 if isinstance(",
                            "# decreases: n",
                            "assert (n >= 0), \"requires\"",
                            "assert (result >= 0), \"ensures\"",
                            "mmap_file(",
                            "f64_vec_axpy(",
                            "xa_jit_sandbox_stats(",
                            "unix_listen(",
                            "effects: xa-jit-call=1, io=9"
                        ))
                )
        )(xar_st_m_rcmp_src(src, forms, {})))
    )

# Self-test checking 0-field ADT constructors, original-case PascalCase preservation, collision-free
# JS/TS `_tag`, comment `*/`/newline sanitization, and `_xa_m0` hygiene.
# !caps: (!io !fs !exec)
def xar_st_security_fixes(td):
    src = ("(data Opt (None) (Some (val i64)))\n" + "(data TagNode (Leaf (tag sym)) (EmptyVal))\n" + "(def opt-or ((o Opt) (d i64)) -> i64\n" + "  (match o (None d) ((Some v) v)))\n" + "(def mk-none () -> Opt None)\n" + "(def mk-empty-tag () -> TagNode EmptyVal)\n" + "(def match-tag ((n TagNode)) -> sym\n" + "  (match n (EmptyVal 'empty) ((Leaf v) v)))\n" + "(def cmt-safe ((s str) (n i64)) -> i64\n" + "  (requires (equal s \"*/ alert(1) /*\"))\n" + "  (decreases \"a\\nb\")\n" + "  n)\n" + "(def py-sym-match ((_g0 i64) (x any)) -> i64\n" + "  (match x ('ok _g0) (_ 0)))\n")
    return xar_with_parsed(
        "security-fixes",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "sec",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda san_nl:
                    (
                        lambda py_chk:
                            (
                                lambda js_chk:
                                    (
                                        lambda ts_chk:
                                            (
                                                lambda rs_chk:
                                                    (
                                                        lambda ok:
                                                            xar_st_report("security-fixes", ok, (
                                                                "0-field ADT, CamelCase TagNode/EmptyVal, JS/TS _tag, comment sanitize, py _xa_m0 ok"
                                                                if al_truthy(ok)
                                                                else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                            ))
                                                    )((
                                                            (
                                                                (
                                                                    ((rs_chk if al_truthy(ts_chk) else None) if al_truthy(js_chk) else None)
                                                                    if al_truthy(py_chk)
                                                                    else None
                                                                )
                                                                if al_truthy(js_ok)
                                                                else None
                                                            )
                                                            if al_truthy(py_ok)
                                                            else None
                                                        ))
                                            )(xar_has_all(
                                                    rs_out,
                                                    "Opt::None",
                                                    "pub enum TagNode",
                                                    "TagNode::EmptyVal =>",
                                                    "// decreases: \"a\\nb\""
                                                ))
                                    )(xar_st_m_chk(ts_out, _has(
                                            "return None();",
                                            "export type TagNode =",
                                            "return EmptyVal();",
                                            "{ _tag: \"Leaf\"; tag:",
                                            "_tag === \"EmptyVal\"",
                                            "// decreases: \"a\\nb\"",
                                            "* / alert(1)"
                                        ), _no("*/ alert(1)")))
                            )(xar_st_m_chk(js_out, _has(
                                    "return None();",
                                    "=== \"None\"",
                                    "_tag: \"Leaf\", tag",
                                    "return EmptyVal();",
                                    "_tag === \"EmptyVal\"",
                                    "// decreases: \"a\\nb\"",
                                    "* / alert(1)"
                                ), _no("*/ alert(1)")))
                    )((
                            xar_has_all(
                                py_out,
                                "return None_()",
                                "case None_():",
                                "class EmptyVal:",
                                "TagNode = Leaf | EmptyVal",
                                "return EmptyVal()",
                                "case EmptyVal():",
                                "_xa_m0",
                                "# decreases: \"a\\nb\""
                            )
                            if al_truthy(san_nl)
                            else None
                        ))
            )(al_equal(xar_sanitize_comment("a\nb*/c", True), "a b* /c"))
        ))
    )

# Self-test covering generic ADTs/structs, parameter/return refinements, `:when` guards,
# `with-arena`, `par-let`, `recv-match`, typed arrays, and `(module ...)`.
# !caps: (!io !fs !exec)
def xar_st_sprint234(td):
    src = ("(data (Option a) (None) (Some (val a)))\n" + "(data (Result a e) (Ok (val a)) (Err (err e)))\n" + "(struct (Box a) (val a))\n" + "(data Msg (Ping (n i64)))\n" + "(def mk-opt ((x i64 (> x 0))) -> (Option i64)\n" + "  (Some x))\n" + "(def unwrap-pos ((o (Option i64))) -> (i64 (>= result 0)) (!io !fs-ro)\n" + "  (match o\n" + "    ((Some v) :when (> v 0) v)\n" + "    ((Some v) 0)\n" + "    (None 0)))\n" + "(def dyn-apply ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n" + "  (funcall f x))\n" + "(def vec-work ((a !f32-vec) (b i32-vec) (c u8-vec)) -> f64\n" + "  (with-arena\n" + "    (let (((tmp !f32-vec) (f32-vec-make 4 (f64 \"1.0\"))))\n" + "      (let ((d (f32-vec-dot a tmp))\n" + "            (s1 (i32-vec-sum b))\n" + "            (idx (u8-vec-find c 65 0)))\n" + "        (if (>= idx 0) (+ d (f64 s1)) d)))))\n" + "(def check-res ((r (Result i64 str))) -> i64\n" + "  (match r\n" + "    ((Ok v) :when (> v 10) v)\n" + "    ((Ok v) (unwrap-pos (Some v)))\n" + "    ((Err _) -1)))\n" + "(def guard-fall ((x i64)) -> i64\n" + "  (match x\n" + "    (n :when (> n 5) n)\n" + "    (_ 0)))\n" + "(def wait-msg () -> i64\n" + "  (recv-match\n" + "    ((Ping v) :when (> v 0) v)\n" + "    ((:after 50) 0)))\n" + "(def par-demo ((xs (list i64)) (f (fn (i64) i64))) -> i64\n" + "  (par-let (((a i64) (force (future 10)))\n" + "            (b (if (futurep (future 1)) 1 0)))\n" + "    (let ((ys (pmap-vec f xs)))\n" + "      (+ (+ a b) (pfold (lambda (x) x) (lambda (acc v) (+ acc v)) 0 ys)))))\n" + "(module Geo\n" + "  (export norm2)\n" + "  (import Extra :only (helper) :as ex)\n" + "  (def norm2 ((x i64)) -> i64\n" + "    (+ (ex/helper x) 1)))\n")
    return xar_with_parsed(
        "sprint234",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust"), cmp_src(_cmp_src, None)), (
            lambda cmp_ast:
                xar_with_py_js_check(
                    td,
                    "sp234",
                    py_out,
                    js_out,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    (
                        lambda re_src:
                            (
                                lambda re_ast:
                                    (
                                        lambda py_chk:
                                            (
                                                lambda js_chk:
                                                    (
                                                        lambda ts_chk:
                                                            (
                                                                lambda rs_chk:
                                                                    (
                                                                        lambda cmp_chk:
                                                                            (
                                                                                lambda ok:
                                                                                    xar_st_report("sprint234", ok, (
                                                                                        "py ast.parse=0, js node--check=0, generics/caps/refinements/vecs/when/arena/recv/module ok"
                                                                                        if al_truthy(ok)
                                                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "cmp_chk"(cmp_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                                                    ))
                                                                            )((
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                ((cmp_chk if al_truthy(rs_chk) else None) if al_truthy(ts_chk) else None)
                                                                                                if al_truthy(js_chk)
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(py_chk)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(js_ok)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(py_ok)
                                                                                    else None
                                                                                ))
                                                                    )((
                                                                            (
                                                                                (
                                                                                    xar_has_all(
                                                                                        cmp_ast,
                                                                                        "!f32-vec",
                                                                                        "(!io !fs-ro)",
                                                                                        "-> i64 !dyn",
                                                                                        ":when",
                                                                                        "(with-arena",
                                                                                        "(par-let",
                                                                                        "(pmap-vec",
                                                                                        "(pfold",
                                                                                        "(recv-match",
                                                                                        "(module geo"
                                                                                    )
                                                                                    if al_truthy(xar_has_all(
                                                                                        cmp_src,
                                                                                        "(Option a)",
                                                                                        "!f32-vec",
                                                                                        "(!io !fs-ro)",
                                                                                        "-> i64 !dyn",
                                                                                        "(x i64 (> x 0))",
                                                                                        "-> (i64 (>= result 0))",
                                                                                        ":when",
                                                                                        "(with-arena",
                                                                                        "(par-let",
                                                                                        "(recv-match",
                                                                                        "(module Geo"
                                                                                    ))
                                                                                    else None
                                                                                )
                                                                                if (not (head(re_ast) is None))
                                                                                else None
                                                                            )
                                                                            if (not (head(re_src) is None))
                                                                            else None
                                                                        ))
                                                            )(xar_has_all(
                                                                    rs_out,
                                                                    "pub enum Option<A>",
                                                                    "pub struct Box<A>",
                                                                    "Option<i64>",
                                                                    "Result<i64, String>",
                                                                    "// !caps: !dyn",
                                                                    "if (v > 0) =>",
                                                                    "pub mod geo",
                                                                    "ex::helper",
                                                                    "// par-let",
                                                                    "pmap_vec",
                                                                    "Vec<f32>"
                                                                ))
                                                    )(xar_has_all(
                                                            ts_out,
                                                            "type Option<A> =",
                                                            "type Result<A, E> =",
                                                            "interface Box<A>",
                                                            "Option<bigint>",
                                                            "Result<bigint, string>",
                                                            "@caps !dyn",
                                                            "namespace geo",
                                                            "ex.helper",
                                                            "// par-let",
                                                            "pmapVec",
                                                            "Float32Array"
                                                        ))
                                            )(xar_st_m_chk(js_out, _has(
                                                    "f32VecDot",
                                                    "@caps (!io !fs-ro)",
                                                    "@caps !dyn",
                                                    "with-arena",
                                                    "// par-let",
                                                    "pmapVec",
                                                    "pfold",
                                                    "recv-match",
                                                    "ex.helper",
                                                    "&&"
                                                ), _no("@pure")))
                                    )(xar_st_m_chk(py_out, _has(
                                            "Generic[A]",
                                            "Option[int]",
                                            "Result[int, str]",
                                            "f32_vec_dot",
                                            "if (v > 0):",
                                            "if (n > 5):",
                                            "# with-arena",
                                            "# par-let",
                                            "pmap_vec",
                                            "pfold",
                                            "futurep",
                                            "force(future(10))",
                                            "# recv-match",
                                            "pure view (python)",
                                            "2 effectful",
                                            "# !caps: (!io !fs-ro)",
                                            "# !caps: !dyn",
                                            "ex.helper",
                                            "!unique"
                                        ), _no("!pure")))
                            )(xar_parse_lisp(cmp_ast))
                    )(xar_parse_lisp(cmp_src))
                )
        )(xar_st_m_r(forms, "compact", None)))
    )

# Alien fixture program exercising injective mangling, floored `/`/`mod`, parallel `let`, Alien
# truthiness, `eq`/`equal`, negative `at`, `fx` wrap, and BigInt literals.
def xar_st_fid_src():
    return ("(def foo-bar (x) (+ x 1))\n" + "(def foo_bar (x) (+ x 1000))\n" + "(def a? (x) x)\n" + "(def a-p (x) x)\n" + "(def class (x) x)\n" + "(def class_ (x) x)\n" + "(def calls () (list (foo-bar 1) (foo_bar 1) (a? 1) (a-p 1) (class 1) (class_ 1)))\n" + "(def divs (a b) (list (/ a b) (mod a b) (fx/ a b) (fxmod a b)))\n" + "(def lets () (let ((x 1) (y 2)) (let ((x y) (y x)) (list x y))))\n" + "(def lets2 () (let ((x 1)) (let* ((f (lambda () x)) (x 2)) (list (f) x))))\n" + "(def truthy (x) (if x 'yes 'no))\n" + "(def andor (a b) (list (and a b) (or a b) (not a) (or (f a) 0) (and (= a 1) 42) (if (and (< a 1) (g b)) 1 2)))\n" + "(def idx (v) (list (at v -1) (at v 0) (vec-ref v -2) (vec-ref v 1)))\n" + "(def fxs (a) (list (fx+ a 1) (fx* a a) (fxshl a 3) (fx- a)))\n" + "(def eqs (a b) (list (equal a b) (eq a b) (= a b)))\n" + "(def big () 100000000000000000000)\n")

# Self-test verifying semantics-preserving rendering of injective mangling, floored division/modulo,
# parallel `let`, truthiness, equality, indexing, 61-bit wrap, and BigInts.
# !caps: (!io !fs !exec)
def xar_st_fidelity(td):
    return xar_with_parsed(
        "render-fidelity",
        forms,
        xar_st_fid_src(),
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), xar_with_py_js_check(
            td,
            "fid",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda m_py:
                    (
                        lambda m_js:
                            (
                                lambda m_rs:
                                    (
                                        lambda d_py:
                                            (
                                                lambda d_js:
                                                    (
                                                        lambda d_ts:
                                                            (
                                                                lambda d_rs:
                                                                    (
                                                                        lambda l_rs:
                                                                            (
                                                                                lambda l_py:
                                                                                    (
                                                                                        lambda t_py:
                                                                                            (
                                                                                                lambda t_js:
                                                                                                    (
                                                                                                        lambda t_ts:
                                                                                                            (
                                                                                                                lambda e_js:
                                                                                                                    (
                                                                                                                        lambda e_py:
                                                                                                                            (
                                                                                                                                lambda i_all:
                                                                                                                                    (
                                                                                                                                        lambda w_all:
                                                                                                                                            (
                                                                                                                                                lambda b_all:
                                                                                                                                                    (
                                                                                                                                                        lambda ok:
                                                                                                                                                            xar_st_report("render-fidelity", ok, (
                                                                                                                                                                "injective names, floored div/mod, parallel let, truthiness, equality, negative at, fx wrap, bigint ok"
                                                                                                                                                                if al_truthy(ok)
                                                                                                                                                                else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + " mangle=" + xar_st_m_tf(m_py) + xar_st_m_tf(m_js) + xar_st_m_tf(m_rs) + " div=" + xar_st_m_tf(d_py) + xar_st_m_tf(d_js) + xar_st_m_tf(d_ts) + xar_st_m_tf(d_rs) + " let=" + xar_st_m_tf(l_rs) + xar_st_m_tf(l_py) + " truthy=" + xar_st_m_tf(t_py) + xar_st_m_tf(t_js) + xar_st_m_tf(t_ts) + " eq=" + xar_st_m_tf(e_js) + xar_st_m_tf(e_py) + xar_st_m_flags("at"(i_all), "wrap"(w_all), "big"(b_all)) + " py_err=" + py_err + " js_err=" + js_err)
                                                                                                                                                            ))
                                                                                                                                                    )((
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
                                                                                                                                                                                                                        ((b_all if al_truthy(w_all) else None) if al_truthy(i_all) else None)
                                                                                                                                                                                                                        if al_truthy(e_py)
                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                    if al_truthy(e_js)
                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                )
                                                                                                                                                                                                                if al_truthy(t_ts)
                                                                                                                                                                                                                else None
                                                                                                                                                                                                            )
                                                                                                                                                                                                            if al_truthy(t_js)
                                                                                                                                                                                                            else None
                                                                                                                                                                                                        )
                                                                                                                                                                                                        if al_truthy(t_py)
                                                                                                                                                                                                        else None
                                                                                                                                                                                                    )
                                                                                                                                                                                                    if al_truthy(l_py)
                                                                                                                                                                                                    else None
                                                                                                                                                                                                )
                                                                                                                                                                                                if al_truthy(l_rs)
                                                                                                                                                                                                else None
                                                                                                                                                                                            )
                                                                                                                                                                                            if al_truthy(d_rs)
                                                                                                                                                                                            else None
                                                                                                                                                                                        )
                                                                                                                                                                                        if al_truthy(d_ts)
                                                                                                                                                                                        else None
                                                                                                                                                                                    )
                                                                                                                                                                                    if al_truthy(d_js)
                                                                                                                                                                                    else None
                                                                                                                                                                                )
                                                                                                                                                                                if al_truthy(d_py)
                                                                                                                                                                                else None
                                                                                                                                                                            )
                                                                                                                                                                            if al_truthy(m_rs)
                                                                                                                                                                            else None
                                                                                                                                                                        )
                                                                                                                                                                        if al_truthy(m_js)
                                                                                                                                                                        else None
                                                                                                                                                                    )
                                                                                                                                                                    if al_truthy(m_py)
                                                                                                                                                                    else None
                                                                                                                                                                )
                                                                                                                                                                if al_truthy(js_ok)
                                                                                                                                                                else None
                                                                                                                                                            )
                                                                                                                                                            if al_truthy(py_ok)
                                                                                                                                                            else None
                                                                                                                                                        ))
                                                                                                                                            )((
                                                                                                                                                    (
                                                                                                                                                        xar_str_contains_p(rs, "100000000000000000000i128")
                                                                                                                                                        if al_truthy(xar_str_contains_p(py, "return 100000000000000000000"))
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_truthy(xar_str_contains_p(js, "100000000000000000000n"))
                                                                                                                                                    else None
                                                                                                                                                ))
                                                                                                                                    )((
                                                                                                                                            (
                                                                                                                                                (
                                                                                                                                                    xar_str_contains_p(ts, "al_wrap((-a))")
                                                                                                                                                    if al_truthy(xar_str_contains_p(rs, "al_wrap((a << 3))"))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_truthy(xar_str_contains_p(js, "al_wrap((a * a))"))
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_truthy(xar_has_all(py, "al_wrap((a + 1))", "def al_wrap(x)"))
                                                                                                                                            else None
                                                                                                                                        ))
                                                                                                                            )((
                                                                                                                                    (
                                                                                                                                        (
                                                                                                                                            (
                                                                                                                                                xar_str_contains_p(py, "v[1]")
                                                                                                                                                if al_truthy(xar_str_contains_p(js, "al_vec_ref(v, 1n)"))
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_truthy(xar_str_contains_p(rs, "al_vec_ref(v, -2)"))
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if al_truthy(xar_str_contains_p(js, "al_at(v, -1n)"))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_truthy(xar_str_contains_p(py, "al_at(v, -1)"))
                                                                                                                                    else None
                                                                                                                                ))
                                                                                                                    )(xar_has_all(py, "al_eq(a, b)", "def al_eq(a, b)"))
                                                                                                            )(xar_has_all(js, "al_equal(a, b)", "al_eq(a, b)", "function al_equal(a, b)"))
                                                                                                    )(xar_str_contains_p(ts, "al_truthy(x)"))
                                                                                            )(xar_st_m_chk(js, _has("if (al_truthy(x))", "const al_truthy ="), _no("if (x)")))
                                                                                    )(xar_st_m_chk(py, _has(
                                                                                            "if al_truthy(x):",
                                                                                            "def al_truthy(x)",
                                                                                            "al_truthy(a)",
                                                                                            "al_or(",
                                                                                            "((a < 1) and al_truthy(g(b)))"
                                                                                        ), _no("if x:")))
                                                                            )(xar_has_all(py, "x_2 = y", "y_2 = x", "x_2 = 2"))
                                                                    )(xar_has_all(rs, "let x_2 = y;", "let y_2 = x;"))
                                                            )(xar_st_m_chk(rs, _has(
                                                                    "al_div(a, b)",
                                                                    "al_mod(a, b)",
                                                                    "fn al_div(a: i64, b: i64)",
                                                                    "(if (a == 1) { 42 } else { None })"
                                                                ), _no("(a / b)")))
                                                    )(xar_has_all(ts, "al_div(a, b)", "function al_mod(a: any, b: any)"))
                                            )(xar_st_m_chk(js, _has("al_div(a, b)", "al_mod(a, b)", "function al_div(a, b)", "function al_mod(a, b)"), _no("(a / b)", "(a % b)")))
                                    )(xar_has_all(py, "al_div(a, b)", "def al_div(a, b):", "(a % b)", "al_wrap((a // b))"))
                            )(xar_has_all(rs, "fn foo_bar(x", "fn foo_bar_2(x", "fn a_p_2(x"))
                    )(xar_has_all(js, "function fooBar(x)", "function foo_bar(x)", "function aP(x)", "function aP_2(x)"))
            )(xar_has_all(
                    py,
                    "def foo_bar(x)",
                    "def foo_bar_2(x)",
                    "foo_bar_2(1)",
                    "def a_p_2(x)",
                    "def class__2(x)"
                ))
        ))
    )

# Assert that typed builtins (`string-length`, `vec-ref`, `number-to-string`, etc.) are never
# rewritten to non-equivalent polymorphic aliases.
def xar_st_cf_kept(o):
    return xar_has_all(
        o,
        "(number-to-string a)",
        "(symbol-to-string a)",
        "(string-length s)",
        "(vec-ref a 0)",
        "(char-code-at s 0)",
        "(map-put a b 1)",
        "(vec-set a 0 1)",
        "(string-to-number s)",
        "(f64->str a)",
        "(f64->int a)",
        "(string-to-symbol s)",
        "(map-len a)",
        "(vec-len a)"
    )

# Assert that provably identical aliases (`string-append`->`cat`, `substring`->`sub`,
# `map-get`/`has`/`del`) still canonicalize.
def xar_st_cf_safe(o):
    return xar_has_all(o, "(cat s s)", "(sub s 0 1)", "(get a b)", "(has a b)", "(del a b)")

# Self-test confirming both source and AST compact rewriters preserve typed builtins, canonicalize
# exact aliases, and respect pattern-bound shadowing.
# !caps: !io
def xar_st_compact_fidelity():
    src = ("(def f (a b s)\n" + "  (list (number-to-string a) (symbol-to-string a) (string-length s) (vec-ref a 0)\n" + "        (char-code-at s 0) (map-put a b 1) (vec-set a 0 1) (string-to-number s)\n" + "        (f64->str a) (f64->int a) (string-to-symbol s) (map-len a) (vec-len a)\n" + "        (string-append s s) (substring s 0 1) (map-get a b) (map-has a b) (map-del a b)))\n" + "(def g (e) (match e ((or (Some sub) (Other sub)) (substring \"ab\" 0 1))))\n")
    return xar_with_parsed(
        "compact-fidelity",
        forms,
        src,
        xar_st_m_render_src(src, forms, out(_cmp_src)(out2(_cmp)), (
            lambda ok:
                xar_st_report("compact-fidelity", ok, (
                    "typed builtins are never rewritten to polymorphic ops; provably identical aliases still canonicalize"
                    if al_truthy(ok)
                    else ("src-rewriter=" + out + " ast-rewriter=" + out2)
                ))
        )((
                (
                    (
                        (
                            (
                                xar_str_contains_p(out2, "(substring \"ab\" 0 1)")
                                if al_truthy(xar_str_contains_p(out, "(substring \"ab\" 0 1)"))
                                else None
                            )
                            if al_truthy(xar_st_cf_safe(out2))
                            else None
                        )
                        if al_truthy(xar_st_cf_safe(out))
                        else None
                    )
                    if al_truthy(xar_st_cf_kept(out2))
                    else None
                )
                if al_truthy(xar_st_cf_kept(out))
                else None
            )))
    )

# Self-test verifying inline module flattening/scoping in Py/JS, TS namespaces, Rust `pub mod`, and
# generic-arity vs refinement return-type disambiguation.
# !caps: (!io !fs !exec)
def xar_st_mod_scope_and_refinements(td):
    src = ("(struct Point (x i64) (y i64))\n" + "(struct (Box a) (val a))\n" + "(data (Option a) (None) (Some (val a)))\n" + "(def use-list-ref ((xs (list i64))) -> (list (not (null result))) xs)\n" + "(def use-point-ref ((x i64)) -> (Point (> (point-x result) 0)) (make-point x 1))\n" + "(def use-box-opt ((x i64)) -> (Box (Option i64)) (make-box (Some x)))\n" + "(def use-box-ref ((x i64)) -> ((Box i64) (> (box-val result) 0)) (make-box x))\n" + "(module Alpha\n" + "  (export helper Tag MakeTag EmptyTag)\n" + "  (struct Tag (v i64))\n" + "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n" + "  (def helper ((x i64)) -> i64 (+ x 1))\n" + "  (def use-tag ((tv TagAdt)) -> (Tag (> (tag-v result) 0))\n" + "    (match tv ((MakeTag n) (make-tag n)) (EmptyTag (make-tag 1)))))\n" + "(module Beta\n" + "  (export helper Tag MakeTag EmptyTag)\n" + "  (struct Tag (v i64))\n" + "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n" + "  (def helper ((x i64)) -> i64 (+ x 10))\n" + "  (def use-beta ((x i64)) -> i64 (helper x)))\n" + "(module foo-bar (export k) (def k () -> i64 1))\n" + "(module foo_bar (export k) (def k () -> i64 2))\n" + "(import Alpha :as al)\n" + "(import Beta :only (helper))\n" + "(import ExtMod :only (extfn))\n" + "(def test-mods () -> i64 (+ (+ (al/helper 5) (helper 5)) (extfn 1)))\n")
    return xar_with_parsed(
        "mod-scope-and-refinements",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), (
            lambda cmp_ast:
                xar_with_py_js_check(
                    td,
                    "r3m2h1",
                    py_out,
                    js_out,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    (
                        lambda py_chk:
                            (
                                lambda js_chk:
                                    (
                                        lambda ts_rs_cmp_chk:
                                            (
                                                lambda ok:
                                                    xar_st_report("mod-scope-and-refinements", ok, (
                                                        "inline module scoping (py/js) & generic-arity refinements ok"
                                                        if al_truthy(ok)
                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "trc"(ts_rs_cmp_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                    ))
                                            )((
                                                    (
                                                        ((ts_rs_cmp_chk if al_truthy(js_chk) else None) if al_truthy(py_chk) else None)
                                                        if al_truthy(js_ok)
                                                        else None
                                                    )
                                                    if al_truthy(py_ok)
                                                    else None
                                                ))
                                    )((
                                            (
                                                xar_has_all(
                                                    cmp_ast,
                                                    "-> (box (option i64))",
                                                    "-> (point (> (point-x result) 0))",
                                                    "-> (list (not (null result)))"
                                                )
                                                if al_truthy(xar_has_all(
                                                    rs_out,
                                                    "Box<Option<i64>>",
                                                    "pub mod foo_bar",
                                                    "pub mod foo_bar_2",
                                                    "use crate::alpha as al;",
                                                    "debug_assert!((point_x(result) > 0));"
                                                ))
                                                else None
                                            )
                                            if al_truthy(xar_has_all(ts_out, "Box<Option<bigint>>", "@ensures (pointX(result) > 0n)", "import al = alpha;"))
                                            else None
                                        ))
                            )(xar_st_m_chk(js_out, _has(
                                    "@returns {Box<Option<bigint>>}",
                                    "@ensures (pointX(result) > 0n)",
                                    "@ensures (!(result === null))",
                                    "function alpha__helper(",
                                    "function beta__helper(",
                                    "class Alpha__Tag",
                                    "class Beta__Tag",
                                    "alpha__helper(5n)",
                                    "beta__helper(5n)",
                                    "// import extmod (extfn)"
                                ), _no("// import alpha", "// import beta")))
                    )(xar_st_m_chk(py_out, _has(
                            "def use_box_opt(x: int) -> Box[Option[int]]:",
                            "def use_box_ref(x: int) -> Box[int]:",
                            "def use_point_ref(x: int) -> Point:",
                            "assert (point_x(result) > 0), \"ensures\"",
                            "assert (not (result is None)), \"ensures\"",
                            "assert (box_val(result) > 0), \"ensures\"",
                            "def alpha__helper(",
                            "def beta__helper(",
                            "class Alpha__Tag:",
                            "class Beta__Tag:",
                            "class Alpha__MakeTag:",
                            "class Beta__MakeTag:",
                            "alpha__helper(5)",
                            "beta__helper(5)",
                            "return beta__helper(x)",
                            "from extmod import extfn"
                        ), _no("import alpha", "from beta import")))
                )
        )(xar_st_m_r(forms, "compact", None)))
    )

# Review fix: byte-string semantics for len/at/byte/sub and `case` with a nil key.
# Alien fixture program exercising finite/subnormal/signed-zero f64 literals, quoted floats, float
# match patterns, and non-literal symbol tokens.
def xar_st_float_src():
    return ("(def area ((r f64)) -> f64 (f64* 3.14159 (f64* r r)))\n" + "(def lits () (list 1.5 -0.0 1e22 5e-324 0.1 100000.0 '(2.5 a) #(1.5 2)))\n" + "(def odd () (list 'a.b '1e 'e5 '1. '.5 '1.2.3 '1/2 '0x1f))\n" + "(def pick ((x f64)) (match x (1.5 'half) (_ 'other)))\n" + "(def plain () (list 1.5 1e22 5e-324 0.1 100000.0 0.25))\n")

# f64 literals render as host float literals in every language, quoted floats stay floats, tokens that are not
# literals (a.b 1e e5 1. .5 1.2.3 1/2 0x1f) stay symbols; python3 / node execution checks SKIP when the tool is missing.
# !caps: (!io !fs !exec)
def xar_st_float_literals(td):
    return xar_with_parsed(
        "float-literals",
        forms,
        xar_st_float_src(),
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), (
            lambda lits_ok, builtins_ok:
                (builtins_ok if al_truthy(lits_ok) else None)
        )(xar_st_float_check(td, py, js, ts, rs), xar_st_fpx_check(td)))
    )

# Syntax-check and optionally execute rendered Python and JS float-literal output, asserting exact
# literal rendering and non-literal symbol preservation.
# !caps: (!io !fs !exec)
def xar_st_float_check(td, py, js, ts, rs):
    pyp = xar_path_join(td, "fl.py")
    jsp = xar_path_join(td, "fl.js")
    write_file(pyp, py)
    write_file(jsp, js)
    py_ok, py_err = xar_validate_py(pyp)
    js_ok, js_err = xar_validate_js(jsp)
    pyb = xar_which_cached("python3", td)
    nodeb = xar_which_cached("node", td)
    py_run, py_det = xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(plain())\n"), "[1.5, 1e+22, 5e-324, 0.1, 100000.0, 0.25]", "float-literals python execution", pyp)
    js_run, js_det = xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(plain().join(\",\"));\n"), "1.5,1e+22,5e-324,0.1,100000,0.25", "float-literals node execution", jsp)
    txt_ok = (
        (
            (
                xar_has_all(
                    rs,
                    "(3.14159 * (r * r))",
                    "vec![1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                    "1.5 =>"
                )
                if al_truthy(xar_has_all(ts, "(3.14159 * (r * r))", "-0.0"))
                else None
            )
            if al_truthy(xar_has_all(
                js,
                "(3.14159 * (r * r))",
                "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                "(__xar_m === 1.5)"
            ))
            else None
        )
        if al_truthy(xar_has_all(
            py,
            "(3.14159 * (r * r))",
            "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0, [2.5, sym(\"a\")], [1.5, 2]]",
            "al_equal(__xar_m, 1.5)",
            "sym(\"a.b\"), sym(\"1e\"), sym(\"e5\"), sym(\"1.\"), sym(\".5\"), sym(\"1.2.3\"), sym(\"1/2\"), sym(\"0x1f\")"
        ))
        else None
    )
    run_ok = (js_run if al_truthy(py_run) else None)
    ok = (
        ((run_ok if al_truthy(txt_ok) else None) if al_truthy(js_ok) else None)
        if al_truthy(py_ok)
        else None
    )
    xar_safe_unlink(pyp)
    xar_safe_unlink(jsp)
    return xar_st_report("float-literals", ok, (
        ("f64 literals render as py/js/ts/rust float literals (quoted + match patterns too); non-literal tokens stay symbols" + xar_live_skip_note(py_det, js_det))
        if al_truthy(ok)
        else ("txt=" + xar_st_m_tf(txt_ok) + " run=" + xar_st_m_tf(run_ok) + " py_err=" + py_err + " js_err=" + js_err + " py=" + py_det + " js=" + js_det + "\n" + py)
    ))

# Exercise each float builtin in every supported renderer, and run the double-rounding traps on Node and Python.
# local
# !caps: (!io !fs !exec)
def xar_st_fpx_check(td):
    return xar_with_parsed(
        "float-builtins",
        forms,
        ("(def dfma ((a f64) (b f64) (c f64)) -> f64 (f64-fma a b c))\n" + "(def sfma ((a f64) (b f64) (c f64)) -> f64 (f32-fma a b c))\n" + "(def rfl ((x f64)) -> f64 (f64-floor x))\n" + "(def rcl ((x f64)) -> f64 (f64-ceil x))\n" + "(def rtr ((x f64)) -> f64 (f64-trunc x))\n" + "(def widen-half ((h i64)) -> f64 (f16-bits->f32 h))\n" + "(def narrow-half ((x f64)) -> i64 (f32->f16-bits x))\n" + "(def negative-zero-bits () -> i64 (f32->f16-bits -0.0))\n"),
        xar_st_m_render(forms, py("py")(
            ts("ts"),
            js("js"),
            rs("rust"),
            cpp("cpp"),
            go("go"),
            sw("swift"),
            kt("kotlin"),
            erl("erl")
        ), (
            lambda txt_ok:
                (
                    lambda nodeb:
                        (
                            lambda pyb:
                                (
                                    lambda js_ok, js_det:
                                        (
                                            lambda py_ok, py_det:
                                                (
                                                    lambda py_fma:
                                                        (
                                                            lambda dfma_ok:
                                                                xar_st_report("float-builtins", (
                                                                    ((dfma_ok if al_truthy(py_ok) else None) if al_truthy(js_ok) else None)
                                                                    if al_truthy(txt_ok)
                                                                    else None
                                                                ), ("mappings=" + xar_st_m_tf(txt_ok) + "; Python=" + py_det + "; Node=" + js_det))
                                                        )(xar_exec_expect_ok("Python 3.13+ with math.fma", py_fma, [py_fma, "-"], (py + "\nassert dfma(1 + 2**-27, 1 - 2**-27, -1) == -2**-54\nprint('ok')\n"), "ok", "float-builtins Python f64-fma execution", xar_path_join(td, "fpx-f64.py")))
                                                )((
                                                        ""
                                                        if al_equal(pyb, "")
                                                        else (
                                                            lambda probe:
                                                                (pyb if al_num_eq(head(probe), 0) else "")
                                                        )(sys_exec([pyb, "-c", "from math import fma"], ""))
                                                    ))
                                        )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nimport math\nassert sfma(1 + 2**-12, 1 + 2**-12, 2**-80) == 1 + 2**-11 + 2**-23\n" + "assert math.copysign(1, widen_half(0x18000)) == -1\n" + "assert narrow_half(math.nan) == 0x7e00 and narrow_half(1 + 2**-11 + 2**-30) == 0x3c00\n" + "print('ok')\n"), "ok", "float-builtins python execution", xar_path_join(td, "fpx.py"))))
                                )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(dfma(1 + 2**-27, 1 - 2**-27, -1) === -(2**-54)\n" + "  && sfma(1 + 2**-12, 1 + 2**-12, 2**-80) === 1 + 2**-11 + 2**-23\n" + "  && Object.is(widenHalf(0x18000n), -0) && narrowHalf(NaN) === 0x7e00n\n" + "  && narrowHalf(1 + 2**-11 + 2**-30) === 0x3c00n);\n"), "true", "float-builtins node execution", xar_path_join(td, "fpx.js"))))
                        )(xar_which_cached("python3", td))
                )(xar_which_cached("node", td))
        )((
                (
                    (
                        (
                            (
                                (
                                    (
                                        xar_has_all(erl, "math:floor(X)", "math:ceil(X)", "al_f64_trunc(X)")
                                        if al_truthy(xar_has_all(kt, "kotlin.math.floor(x)", "kotlin.math.ceil(x)", "kotlin.math.truncate(x)"))
                                        else None
                                    )
                                    if al_truthy(xar_has_all(sw, "x.rounded(.down)", "x.rounded(.up)", "x.rounded(.towardZero)"))
                                    else None
                                )
                                if al_truthy(xar_has_all(
                                    go,
                                    "import alMath \"math\"",
                                    "alMath.FMA",
                                    "alMath.Nextafter",
                                    "alMath.Float32bits",
                                    "alF16Narrow(alNegZero())",
                                    "alMath.Floor(x)",
                                    "alMath.Ceil(x)",
                                    "alMath.Trunc(x)"
                                ))
                                else None
                            )
                            if al_truthy(xar_has_all(
                                cpp,
                                "#include <bit>",
                                "#include <cmath>",
                                "std::fma(static_cast<float>(a)",
                                "std::floor(x)",
                                "std::ceil(x)",
                                "std::trunc(x)"
                            ))
                            else None
                        )
                        if al_truthy(xar_has_all(
                            rs,
                            "f64::mul_add",
                            "f32::mul_add",
                            "f64::from_bits",
                            "(x as f32).to_bits()",
                            "f64::floor(x)",
                            "f64::ceil(x)",
                            "f64::trunc(x)"
                        ))
                        else None
                    )
                    if al_truthy(xar_has_all(
                        ts,
                        "function al_soft_fma(a: number",
                        "Math.fround",
                        "h: bigint",
                        "return 0x7e00n",
                        "Math.floor(x)",
                        "Math.ceil(x)",
                        "Math.trunc(x)"
                    ))
                    else None
                )
                if al_truthy(xar_has_all(
                    py,
                    "from math import fma",
                    "return al_round_f32(s)",
                    "struct.pack('>e', x)",
                    "def al_f64_floor(x):",
                    "def al_f64_ceil(x):",
                    "def al_f64_trunc(x):"
                ))
                else None
            )))
    )

# JS/TS integers are BigInt: exact beyond 2^53, floored `/` and `mod` on negatives, 61-bit fx wrap,
# and mixing an integer with an f64 is an error as in Alien.  Executes the rendered JS with node (SKIP when absent).
# !caps: (!io !fs !exec)
def xar_st_js_ints(td):
    src = ("(def fact (n) (if (<= n 1) 1 (* n (fact (- n 1)))))\n" + "(def main () (list (fact 25) (+ 9007199254740993 1) (/ -7 2) (mod -7 2) (/ 7 -2) (mod 7 -2)" + " (vec-ref #(10 20 30) (- 3 2)) (at \"abc\" (+ 1 0)) (len \"héllo\") (+ 9007199254740993 1 -5)" + " (int \"12abc\") (int 3.7) (fx+ 1152921504606846975 1) (fxshl 1 62)" + " (if (= 9007199254740993 (+ 9007199254740992 1)) 1 0) (str (* 99999999999 99999999999))" + " (int \" 5\") (int \"\\t5\") (int \"\\n5\") (int \" +5x\") (int \"- 5\") (int \"1e3\")" + " (case 7 (1 \"one\") (2 \"two\") (t \"other\")) (case 2 (1 \"one\") (2 \"two\") (t \"other\"))))\n" + "(def bad () (+ 1 1.5))\n" + "(def idx ((i i64)) (vec-ref #(10 20 30) i))\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("js-integers", None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render(forms, js("js")(ts("ts")), (
            lambda nodeb, want:
                (
                    lambda js_run, js_det:
                        (
                            lambda ok:
                                xar_st_report("js-integers", ok, (
                                    ("js/ts integers are exact BigInt (fact 25, 2^53+1, floored negative div/mod, index use, fx wrap); int+f64 throws" + xar_live_skip_note(js_det, ""))
                                    if al_truthy(ok)
                                    else ("js=" + js_det)
                                ))
                        )((
                                (
                                    xar_str_contains_p(ts, "bigint")
                                    if al_truthy(xar_has_all(js, "9007199254740993n", "integer model: every Alien integer is a BigInt"))
                                    else None
                                )
                                if al_truthy(js_run)
                                else None
                            ))
                )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nlet e = \"none\"; try { bad(); } catch (x) { e = x.constructor.name; }\n" + "console.log(main().map(String).join(\",\"), e, String(idx(2n)));\n"), want, "js-integers execution", (td + "/x"))))
        )(xar_which_cached("node", td), "15511210043330985984000000,9007199254740994,-4,1,-4,-1,20,98,6,9007199254740989,12,3,-1152921504606846976,0,1,9999999999800000000001,5,5,5,5,0,1,other,two TypeError 30"))

# Self-test verifying UTF-8 byte-string semantics for `len`/`at`/`byte`/`sub` under Python/Node and
# confirming a `nil` `case` key never matches.
# !caps: (!io !fs !exec)
def xar_st_bytes_case(td):
    src = ("(def main () (let ((s \"héllo\")) (list (len s) (at s 1) (byte s 1) (len (sub s 0 3)))))\n" + "(def cs (x) (case x ((1 2) 1) (nil 0) (else 9)))\n" + "(def cm (x) (case x (nil 0) (else 3)))\n")
    return xar_with_parsed(
        "bytes-and-nil-case",
        forms,
        src,
        xar_st_m_render(forms, py("py")(js("js"), rs("rust")), (
            lambda pyb, nodeb:
                (
                    lambda py_run, py_det:
                        (
                            lambda js_run, js_det:
                                (
                                    lambda ok:
                                        xar_st_report("bytes-and-nil-case", ok, (
                                            ("py/js len/at/byte/sub use UTF-8 byte semantics; rust marks sub approximate; nil case key never matches" + xar_live_skip_note(py_det, js_det))
                                            if al_truthy(ok)
                                            else ("py=" + py_det + " js=" + js_det)
                                        ))
                                )((
                                        (
                                            (
                                                (
                                                    xar_st_m_chk(rs, _has("approximate: byte-string sub"), _no("None =>"))
                                                    if (not al_truthy(xar_str_contains_p(js, "case null")))
                                                    else None
                                                )
                                                if (not al_truthy(xar_str_contains_p(py, "case None")))
                                                else None
                                            )
                                            if al_truthy(js_run)
                                            else None
                                        )
                                        if al_truthy(py_run)
                                        else None
                                    ))
                        )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(main().join(\",\"), String(cs(null)), String(cm(null)), String(cs(1n)), String(cs(2n)), String(cs(5n)));\n"), "6,195,195,3 9 3 1 1 9", "bytes-and-nil-case javascript execution", (td + "/x"))))
                )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(main(), cs(None), cm(None), cs(1), cs(2), cs(5))\n"), "[6, 195, 195, 3] 9 3 1 1 9", "bytes-and-nil-case python execution", (td + "/x"))))
        )(xar_which_cached("python3", td), xar_which_cached("node", td)))
    )

# Self-test verifying that `let`/`par-let` bindings never capture outer top-level or imported module
# defs and deduplicate across all 4 targets.
# !caps: (!io !fs !exec)
def xar_st_shadowing(td):
    src = ("(def g () 10)\n" + "(def- h () 5)\n" + "(def f () (par-let ((g 20) (y (+ (g) 1))) (+ g y)))\n" + "(def f1 () (let ((x (h))) (let ((h 20)) (+ x h))))\n" + "(def f2 (x) (let ((x 20) (y (+ x 1))) y))\n" + "(def f3 (g) (+ g 1))\n" + "(def f4 (par-let) (+ 1 (par-let ((x 2)) x)))\n" + "(module ShMod\n" + "  (export mg mf)\n" + "  (def mg () 10)\n" + "  (def mf () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y))))\n" + "(import ShMod)\n" + "(def mf-imp () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y)))\n")
    return xar_with_parsed(
        "shadowing-dedup",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "shad",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda py_chk:
                    (
                        lambda js_chk:
                            (
                                lambda ts_chk:
                                    (
                                        lambda rs_chk:
                                            (
                                                lambda ok:
                                                    xar_st_report("shadowing-dedup", ok, (
                                                        "top-level/module def shadowing & Rust let dedup ok"
                                                        if al_truthy(ok)
                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                    ))
                                            )((
                                                    (
                                                        (
                                                            ((rs_chk if al_truthy(ts_chk) else None) if al_truthy(js_chk) else None)
                                                            if al_truthy(py_chk)
                                                            else None
                                                        )
                                                        if al_truthy(js_ok)
                                                        else None
                                                    )
                                                    if al_truthy(py_ok)
                                                    else None
                                                ))
                                    )(xar_st_m_chk(rs_out, _has(
                                            "let g_2 = 20;",
                                            "let y = (g() + 1);",
                                            "(g_2 + y)",
                                            "let h_2 = 20;",
                                            "let x_2 = 20;",
                                            "let y = (x + 1);",
                                            "pub fn f3(g: Val)",
                                            "let mg_2 = 20;"
                                        ), _no("par_let(x(", "let mg = 20;")))
                            )(xar_st_m_chk(ts_out, _has(
                                    "const g_2 = 20n;",
                                    "const y = (g() + 1n);",
                                    "const h_2 = 20n;",
                                    "const x_2 = 20n;",
                                    "function f3(g: unknown)",
                                    "const mg_2 = 20n;"
                                ), _no("parLet(x(", "const mg = 20n;")))
                    )(xar_st_m_chk(js_out, _has(
                            "const g_2 = 20n;",
                            "const y = (g() + 1n);",
                            "return (g_2 + y);",
                            "const h_2 = 20n;",
                            "const x_2 = 20n;",
                            "function f3(g)",
                            "const mg_2 = 20n;"
                        ), _no("parLet(x(")))
            )(xar_st_m_chk(py_out, _has(
                    "g_2 = 20",
                    "y = (g() + 1)",
                    "return (g_2 + y)",
                    "h_2 = 20",
                    "x_2 = 20",
                    "def f3(g):",
                    "def mf_imp():",
                    "mg_2 = 20"
                ), _no("par_let(x(")))
        ))
    )

# Self-test checking `->>` thread-last desugaring order in Python execution, hygienic `__th_1` temps
# in JS/Rust, compact preservation, and bad-step rejection.
# !caps: (!io !fs !exec)
def xar_st_thread_last(td):
    src = ("(def inc (x) (+ x 1))\n" + "(def g (a b) (+ a b))\n" + "(def h (a b) (- a b))\n" + "(def demo () (->> 5 inc (- 20) inc))\n" + "(def ord () !io (->> (progn (print 1) 10) (g (progn (print 2) 5)) (h (progn (print 3) 100))))\n" + "(print (demo))\n" + "(print (ord))\n")
    return xar_with_parsed(
        "thread-last-render",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), rs_out("rust")), (
            lambda cmp_out:
                (
                    lambda py_p:
                        (
                            lambda _w:
                                (
                                    lambda pyb:
                                        (
                                            lambda py_ok, py_det:
                                                (
                                                    lambda _u:
                                                        (
                                                            lambda js_chk:
                                                                (
                                                                    lambda rs_chk:
                                                                        (
                                                                            lambda cmp_chk:
                                                                                (
                                                                                    lambda bad_chk:
                                                                                        (
                                                                                            lambda ok:
                                                                                                xar_st_report("thread-last-render", ok, (
                                                                                                    ("py=15,1,2,3,85 js/rs/compact/bad-step ok" + xar_live_skip_note(py_det, ""))
                                                                                                    if al_truthy(ok)
                                                                                                    else ("py=" + py_det + xar_st_m_flags("js"(js_chk), "rs"(rs_chk), "cmp"(cmp_chk), "bad"(bad_chk)))
                                                                                                ))
                                                                                        )((
                                                                                                (
                                                                                                    ((bad_chk if al_truthy(cmp_chk) else None) if al_truthy(rs_chk) else None)
                                                                                                    if al_truthy(js_chk)
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(py_ok)
                                                                                                else None
                                                                                            ))
                                                                                )((
                                                                                        al_bool((not al_truthy(xar_thread_step_ok_p(42)))) and
                                                                                        (
                                                                                            al_bool((not al_truthy(xar_thread_step_ok_p(True)))) and
                                                                                            (
                                                                                                al_bool((not al_truthy(xar_thread_step_ok_p([True, 1])))) and
                                                                                                (
                                                                                                    al_bool((not al_truthy(xar_thread_step_ok_p([None, 2])))) and
                                                                                                    (
                                                                                                        al_bool((not al_truthy(xar_thread_step_ok_p([42, 2])))) and
                                                                                                        al_bool((not al_truthy(xar_thread_step_ok_p([sym("let"), [[sym("x"), 1]], sym("x")]))))
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    ))
                                                                        )(xar_str_contains_p(cmp_out, "(->> 5 inc (- 20) inc)"))
                                                                )(xar_has_all(rs_out, "__th_1", "inc("))
                                                        )(xar_has_all(js_out, "__th_1", "inc("))
                                                )(xar_safe_unlink(py_p))
                                        )(*(xar_exec_expect("python3", pyb, [pyb, py_p], "", "15\n1\n2\n3\n85", "thread-last-render python execution", (td + "/x"))))
                                )(xar_which_cached("python3", td))
                        )(write_file(py_p, py_out))
                )(xar_path_join(td, "th.py"))
        )(xar_compact_src_rewrite(src, forms)))
    )

# ---- Reader parity: the renderer reads source with the compiler's own reader (vector literals only re-shaped to the
# renderer's (__xa_vec_lit ...) convention) and keeps its raw-text scanners (decl-case scan, compact rewrite) in step
# with |...| tokens. tests/reader_corpus.aln is rendered to every target and syntax-checked where python3/node exist.
# Corpus of tricky reader edge cases (`|...|` escaped symbols, dotted pairs, floats, strings,
# comments, and malformed inputs) for reader-parity testing.
def xar_rc_snippets():
    return [
        "(def f (x) (+ x 1) '|;| (+ x 1000))",
        "(def zz () '|nil)|) (def y () 1)",
        "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
        "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|"
    ]

# Check that two parsed ASTs are structurally equal and format identically via `format-program`.
def xar_rc_same(a, b):
    return (al_equal(a, b) and al_equal(format_program(a), format_program(b)))

# Verify that `xar-parse-lisp` accepts/rejects an input identically to builtin `parse-lisp` and
# yields the exact adapted AST.
# !caps: !try
def xar_rc_check(txt):
    b = xa_try((lambda : parse_lisp(txt)))
    m = xar_parse_lisp(txt)
    if al_eq(al_at(b, 0), sym("ok")):
        if (head(m) is None):
            return "tool rejects input the compiler accepts"
        elif al_truthy(xar_rc_same(xar_vl(al_at(b, 1)), tail(m))):
            return None
        else:
            return "AST differs from the compiler's reader"
    elif al_truthy(head(m)):
        return "tool accepts input the compiler rejects"
    else:
        return None

# Run `xar-rc-check` across every snippet in the reader-parity test list, returning the first
# mismatch or nil.
# !caps: !try
def xar_rc_check_all(items, i):
    if (items is None):
        return None
    else:
        e = xar_rc_check(head(items))
        if (e is None):
            return xar_rc_check_all(tail(items), al_wrap((i + 1)))
        else:
            return ("snippet " + str(i) + ": " + e)

# Locate `tests/reader_corpus.aln` relative to either the repo root or a subdirectory.
# !caps: !fs-ro
def xar_rc_corpus_path():
    if (not (sys_stat("tests/reader_corpus.aln") is None)):
        return "tests/reader_corpus.aln"
    elif (not (sys_stat("../tests/reader_corpus.aln") is None)):
        return "../tests/reader_corpus.aln"
    else:
        return None

# names defined by "def NAME(" lines of a python rendering
def xar_rc_py_def_names(py: str, i: int, n: int, acc: XarStrlist) -> XarStrlist:
    p = string_find(py, "\ndef ", i)
    if (p < 0):
        return reverse(acc)
    else:
        q = string_find(py, "(", al_wrap((p + 5)))
        if (q < 0):
            return reverse(acc)
        else:
            return xar_rc_py_def_names(py, q, n, cons(al_sub(py, al_wrap((p + 5)), q), acc))

# Return true when all rendered Python `def` names in a list are pairwise distinct.
def xar_rc_distinct_p(names: XarStrlist, seen: XarStrset) -> bool:
    if (names is None):
        return True
    elif (head(names) in seen):
        return None
    else:
        return xar_rc_distinct_p(tail(names), map_put(seen, head(names), True))

# Self-test checking reader parity on snippets and `tests/reader_corpus.aln`, distinct mangling of
# `|a b|`/`a_b`/`|a-b|`/`|a;b|`, and compact AST roundtrip.
# !caps: (!io !fs !exec !try)
def xar_st_reader_parity(td):
    e1 = xar_rc_check_all(xar_rc_snippets(), 0)
    cp = xar_rc_corpus_path()
    src = (None if (cp is None) else read_file(cp))
    e2 = (None if (src is None) else xar_rc_check(src))
    pres = (cons(True, None) if (src is None) else xar_parse_lisp(src))
    forms = tail(pres)
    clash_src = "(def |a b| (x) x)\n(def a_b (x) (|a b| x))\n(def |a-b| (x) (a_b x))\n(def |a;b| (x) x)\n(def main () (list (|a b| 1) (a_b 2) (|a-b| 3) (|a;b| 4)))\n"
    cres = xar_parse_lisp(clash_src)
    if (cp is None):
        xar_skip("tests/reader_corpus.aln", "reader-corpus", (td + "/x"))
    else:
        print((("[PASS] " if (e2 is None) else "[FAIL] ") + "reader-corpus " + cp + ("" if (e2 is None) else (": " + e2))))
    ok1 = al_bool((e1 is None))
    ok2 = al_bool((e2 is None))
    print((("[PASS] " if al_truthy(ok1) else "[FAIL] ") + "reader-snippets" + ("" if al_truthy(ok1) else (": " + e1))))
    cpy = xar_st_m_r(tail(cres), "py", None)
    names = xar_rc_py_def_names(("\n" + cpy), 0, al_len(cpy), None)
    ok3 = (xar_rc_distinct_p(names, {}) if al_num_eq(al_len(names), 5) else None)
    print((("[PASS] " if al_truthy(ok3) else "[FAIL] ") + "mangled-names-distinct (|a b| a_b |a-b| |a;b|): " + format_sexp(names)))
    if (src is None):
        return (ok3 if al_truthy(ok1) else None)
    else:
        return xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), (
            lambda cmp:
                (
                    lambda cmp_ast:
                        (
                            lambda ok4:
                                (
                                    lambda pyp:
                                        (
                                            lambda jsp:
                                                (write_file(pyp, py), write_file(jsp, js), (
                                                    lambda py_ok, py_err:
                                                        (
                                                            lambda js_ok, js_err:
                                                                (
                                                                    lambda all:
                                                                        (xar_safe_unlink(pyp), xar_safe_unlink(jsp), xar_st_report("reader-render-corpus", all, (
                                                                            "corpus rendered to py/js/ts/rust, compact rewrite re-reads to the same AST, code after |;| |\"| kept"
                                                                            if al_truthy(all)
                                                                            else ("compact=" + xar_st_m_tf(ok4) + " py_err=" + py_err + " js_err=" + js_err + "\n" + py)
                                                                        )))[-1]
                                                                )((
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        xar_str_contains_p(ts, "(x + 1000n)")
                                                                                                        if al_truthy(xar_str_contains_p(rs, "(x + 1000)"))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(xar_str_contains_p(js, "(x + 1000n)"))
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xar_has_all(py, "sym(\";\")", "sym(\"a b\")", "(x + 1000)"))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(js_ok)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(py_ok)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(ok4)
                                                                                    else None
                                                                                )
                                                                                if al_truthy(ok3)
                                                                                else None
                                                                            )
                                                                            if al_truthy(ok2)
                                                                            else None
                                                                        )
                                                                        if al_truthy(ok1)
                                                                        else None
                                                                    ))
                                                        )(*(xar_validate_js(jsp)))
                                                )(*(xar_validate_py(pyp))))[-1]
                                        )(xar_path_join(td, "rc.js"))
                                )(xar_path_join(td, "rc.py"))
                        )((xar_rc_same(tail(cmp_ast), forms) if al_truthy(head(cmp_ast)) else None))
                )(xar_parse_lisp(cmp))
        )(xar_compact_src_rewrite(src, forms)))

# Fix round 3: `/` in binder names, user defs shadowing builtins/helpers, +-inf literals, non-UTF-8 string bytes.
# Helper rendering an Alien snippet to Python, JS, and Rust for the round-3 regression checks.
# !caps: !io
def xar_st_render_py(src: str):
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return cons(None, tail(pres))
    else:
        return xar_st_m_render(tail(pres), py("py")(js("js"), rs("rust")), cons(True, [py, js, rs]))

# Execute rendered Python code plus a driver tail under `python3` (skipping cleanly when absent) and
# compare stdout against expected output.
# !caps: (!io !fs !exec)
def xar_st_run_py(td, label, py, tail_2, want):
    pyb = xar_which_cached("python3", td)
    if al_equal(pyb, ""):
        xar_skip("python3", label, (td + "/x"))
        return True
    else:
        r = sys_exec([pyb, "-"], (py + "\n" + tail_2 + "\n"))
        return (al_bool(al_num_eq(head(r), 0)) and al_equal(xar_trim(head(tail(r))), want))

# Self-test verifying `/` inside binder names, user defs shadowing builtins/helpers, `+-inf`
# literals, and non-UTF-8 byte escaping across Py/JS/Rust.
# !caps: (!io !fs !exec)
def xar_st_fix3(td):
    r1 = xar_st_render_py(("(def a/b (x) (+ x 1))\n(def a_div_b (x) 100)\n" + "(def main () (let ((c/d 5)) (list (a/b c/d) ((lambda (e/f) (+ e/f 1)) 2) (a_div_b 3))))\n"))
    r2 = xar_st_render_py(("(def sym (x) 42)\n(def len (x) 7)\n(def list (x) 8)\n(def max (a b) 9)\n(def cons (a b) 10)\n" + "(def q () 'a)\n" + "(def main () (+ (sym 1) (+ (len 2) (+ (max 1 2) (+ (list 3) (let ((head 3) (tail 4)) (+ head tail)))))))\n"))
    r3 = xar_st_render_py("(def main () (+ 1e999 (+ -1e999 '(1e999)))) (def two () (list 1e999 -1e999 '(1e999 2.5))) (def minf (x) (match x (1e999 1) (-1e999 -1) (_ 0)))\n")
    r4 = xar_st_render_py(("(def main () (len \"a" + bytes_byte(255) + "b" + bytes_byte(128) + "\"))\n(def u () \"caf" + bytes_byte(195) + bytes_byte(169) + "\")\n"))
    ok1 = (
        (
            (
                (
                    (
                        xar_st_run_py(td, "slash-binders python execution", head(tail(r1)), "print(main())", "[6, 3, 100]")
                        if (not al_truthy(xar_str_contains_p(nth(3, r1), "a::b")))
                        else None
                    )
                    if (not al_truthy(xar_str_contains_p(nth(2, r1), "a.b")))
                    else None
                )
                if (not al_truthy(xar_str_contains_p(head(tail(r1)), "c.d")))
                else None
            )
            if (not al_truthy(xar_str_contains_p(head(tail(r1)), "a.b")))
            else None
        )
        if al_truthy(head(r1))
        else None
    )
    ok2 = (
        (
            (
                (
                    (
                        (
                            (
                                xar_st_run_py(td, "shadowed-builtins python execution", head(tail(r2)), "sym = lambda s: s\nprint(main())", "73")
                                if (not al_truthy(xar_str_contains_p(head(tail(r2)), "al_len")))
                                else None
                            )
                            if al_truthy(xar_str_contains_p(nth(3, r2), "len_2(2)"))
                            else None
                        )
                        if al_truthy(xar_str_contains_p(nth(2, r2), "len_2(2n)"))
                        else None
                    )
                    if al_truthy(xar_str_contains_p(head(tail(r2)), "return sym(\"a\")"))
                    else None
                )
                if (not al_truthy(xar_str_contains_p(head(tail(r2)), "string_to_symbol")))
                else None
            )
            if al_truthy(xar_str_contains_p(head(tail(r2)), "sym_2(1)"))
            else None
        )
        if al_truthy(head(r2))
        else None
    )
    ok3 = (
        (
            (
                (
                    (
                        (
                            (
                                xar_st_run_py(td, "inf-literals python execution", head(tail(r3)), "print(two(), [minf(float('inf')), minf(-float('inf')), minf(42)])", "[inf, -inf, [inf, 2.5]] [1, -1, 0]")
                                if (not al_truthy(xar_str_contains_p(nth(3, r3), "inf =>")))
                                else None
                            )
                            if (not al_truthy(xar_str_contains_p(head(tail(r3)), "case inf:")))
                            else None
                        )
                        if al_truthy(xar_str_contains_p(nth(3, r3), "f64::NEG_INFINITY"))
                        else None
                    )
                    if al_truthy(xar_str_contains_p(nth(3, r3), "f64::INFINITY"))
                    else None
                )
                if al_truthy(xar_str_contains_p(nth(2, r3), "Infinity"))
                else None
            )
            if al_truthy(xar_str_contains_p(head(tail(r3)), "float('inf')"))
            else None
        )
        if al_truthy(head(r3))
        else None
    )
    ok4 = (
        (
            (
                (
                    (
                        (
                            xar_st_run_py(td, "non-utf8-bytes python execution", head(tail(r4)), "print(main())", "4")
                            if al_truthy(xar_str_contains_p(nth(3, r4), "\\u{FFFD}"))
                            else None
                        )
                        if al_truthy(xar_str_contains_p(nth(2, r4), "\\udcff"))
                        else None
                    )
                    if al_truthy(xar_str_contains_p(head(tail(r4)), ("caf" + bytes_byte(195) + bytes_byte(169))))
                    else None
                )
                if al_truthy(xar_str_contains_p(head(tail(r4)), "\\udc80"))
                else None
            )
            if al_truthy(xar_str_contains_p(head(tail(r4)), "\\udcff"))
            else None
        )
        if al_truthy(head(r4))
        else None
    )
    ok = (((ok4 if al_truthy(ok3) else None) if al_truthy(ok2) else None) if al_truthy(ok1) else None)
    return xar_st_report("fix3-slash-shadow-inf-bytes", ok, (
        "slash binders, builtin shadowing, inf literals, non-UTF-8 bytes"
        if al_truthy(ok)
        else ("slash=" + xar_st_m_tf(ok1) + xar_st_m_flags("shadow"(ok2), "inf"(ok3), "bytes"(ok4)))
    ))

# Symbol `case` keys, a `t`/`else` default that is not the last clause, and the JS `int` helper on VT / FF / NUL.
# The rendered code is executed under python3 / node and compared with what Alien itself returns.
# !caps: (!io !fs !exec)
def xar_st_sym_case(td):
    src = ("(def c9 (x) (case x (t \"all\") (1 \"one\")))\n" + "(def c8 (x) (case x (else \"all\") (1 \"one\")))\n" + "(def c7 (x) (case x (1 \"one\") (else \"dflt\") (2 \"two\")))\n" + "(def cs (x) (case x (a 1) (b 2) (else 3)))\n" + "(def cl (x) (case x ((a b) 1) ((c) 2) (otherwise 4) (else 3)))\n" + "(def main () (list (c9 1) (c9 5) (c8 1) (c7 1) (c7 2) (cs 'b) (cs 'z) (cl 'b) (cl 'c) (cl 'otherwise) (cl 'q) (cs 'a) (cl 'a)))\n" + "(def ints () (list (int \"" + bytes_byte(11) + "12\") (int \"" + bytes_byte(12) + "12\") (int \"" + bytes_byte(0) + "12\") " + "(int \"12" + bytes_byte(0) + "5\") (int \" " + bytes_byte(11) + "-3\") (int \" \t-7x\") (int \"+5\") (int \"\")))\n")
    want = "all,all,all,one,dflt,2,3,1,2,4,3,1,1"
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("symbol-case-keys", None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), (
            lambda pyb, nodeb:
                (
                    lambda py_run, py_det:
                        (
                            lambda js_run, js_det:
                                (
                                    lambda ok:
                                        xar_st_report("symbol-case-keys", ok, (
                                            ("symbol case keys (single and list) and a non-last t/else default behave as in Alien under python3/node; js int skips only space/tab/CR/LF (VT, FF, leading NUL give 0; embedded NUL stops the number)" + xar_live_skip_note(py_det, js_det))
                                            if al_truthy(ok)
                                            else ("py=" + py_det + " js=" + js_det)
                                        ))
                                )((
                                        (
                                            (
                                                xar_st_m_chk(rs, _has("== sym(\"a\")"), _no("const sym"))
                                                if al_truthy(xar_has_all(ts, "const sym = (s: string): symbol => Symbol.for(s)", "case sym(\"a\"):"))
                                                else None
                                            )
                                            if al_truthy(js_run)
                                            else None
                                        )
                                        if al_truthy(py_run)
                                        else None
                                    ))
                        )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(main().map(String).join(\",\"), ints().map(String).join(\",\"));\n"), (want + " 0,0,0,12,0,-7,5,0"), "symbol-case-keys javascript execution", (td + "/x"))))
                )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(\",\".join(map(str, main())))\n"), want, "symbol-case-keys python execution", (td + "/x"))))
        )(xar_which_cached("python3", td), xar_which_cached("node", td)))

# Self-test verifying `;;` docblock preservation, escaping, indentation, `--annotate` interplay, and banner/header filtering across py/js/ts/rust.
# !caps: (!io !fs !exec)
def xar_st_docblocks(td):
    src = (";;; FILE-HEADER-MUST-NOT-ATTACH\n" + ";;; Second file header line\n" + "\n" + ";;; ========\n" + ";; --------\n" + ";; Core math module.\r\n" + "(module doc.math\n" + "  (export Box make-box Val ok-p add-safe)\n" + "  ;; Tagged value ADT.\n" + "  (data Val (Empty) (Num (v i64))) ;; TRAILING-MUST-NOT-ATTACH\n" + "  (struct Box (x i64))\n" + "\n" + "  ;; Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n" + "  ;;\n" + "  ;;   - preserves extra leading space\n" + "  (def add-safe ((x i64) (y i64)) -> i64\n" + "    (+ x y)))\n" + "\n" + "(import doc.math :as dm)\n" + "\n" + ";; Private helper after elided inline import.\n" + "(def- helper-double ((n i64)) -> i64\n" + "  (dm/add-safe n n))\n" + "\n" + ";;; ========\n" + ";;; SECTION-BANNER-MUST-NOT-ATTACH\n" + ";;; ========\n" + "(def no-doc-after-divider ((n i64)) -> i64 n)\n" + "\n" + ";; Pipe-escaped function docblock.\n" + "(def |pipe-fn| ((x i64)) -> i64 x)\n" + "\n" + ";; Macro docblock.\n" + "(defmacro id-mac (x) x)\n")
    return xar_with_parsed(
        "docblocks",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(
            js_out("js"),
            ts_out("ts"),
            rs_out("rust"),
            go_out("go"),
            erl_out("erl"),
            py_ann("py", True),
            js_ann("js", True),
            rs_ann("rust", True)
        ), xar_with_py_js_check(
            td,
            "doc",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            xar_with_py_js_check(
                td,
                "docann",
                py_ann,
                js_ann,
                pya_ok,
                pya_err,
                jsa_ok,
                jsa_err,
                (
                    lambda py_chk:
                        (
                            lambda js_chk:
                                (
                                    lambda ts_chk:
                                        (
                                            lambda rs_chk:
                                                (
                                                    lambda go_chk:
                                                        (
                                                            lambda erl_chk:
                                                                (
                                                                    lambda ok:
                                                                        xar_st_report("docblocks", ok, (
                                                                            "docblocks preserved in py/js/ts/rust/go/erl (nested module indent, */ escape, |pipe-fn|, --annotate, banners/dividers/trailing skipped)"
                                                                            if al_truthy(ok)
                                                                            else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err), "pya_ok"(pya_ok, pya_err), "jsa_ok"(jsa_ok, jsa_err)) + xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "go_chk"(go_chk), "erl_chk"(erl_chk)) + " py_err=" + py_err + " js_err=" + js_err)
                                                                        ))
                                                                )((
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                ((erl_chk if al_truthy(go_chk) else None) if al_truthy(rs_chk) else None)
                                                                                                if al_truthy(ts_chk)
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(js_chk)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(py_chk)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(jsa_ok)
                                                                                    else None
                                                                                )
                                                                                if al_truthy(pya_ok)
                                                                                else None
                                                                            )
                                                                            if al_truthy(js_ok)
                                                                            else None
                                                                        )
                                                                        if al_truthy(py_ok)
                                                                        else None
                                                                    ))
                                                        )(xar_st_m_chk(erl_out, _has(
                                                                "%% Core math module.\n% module doc.math",
                                                                "%% Pipe-escaped function docblock.\n% -spec pipe_fn(",
                                                                "%% Private helper after elided inline import.\n% local\n"
                                                            ), _no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH")))
                                                )(xar_st_m_chk(go_out, _has(
                                                        "// Core math module.\n// module doc.math",
                                                        "// Pipe-escaped function docblock.\nfunc pipeFn",
                                                        "// Private helper after elided inline import.\n// local\nfunc helperDouble"
                                                    ), _no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH")))
                                        )((
                                                (
                                                    xar_st_m_has_none(rs_out, "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========")
                                                    if al_truthy(xar_has_all(rs_ann, "// Alien: ", "/// Private helper after elided inline import."))
                                                    else None
                                                )
                                                if al_truthy(xar_has_all(
                                                    rs_out,
                                                    "/// Core math module.\npub mod doc {",
                                                    "        /// Tagged value ADT.\n",
                                                    "        /// Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n        ///\n        ///   - preserves extra leading space\n        pub fn add_safe",
                                                    "/// Private helper after elided inline import.\n// local\nfn helper_double",
                                                    "/// Macro docblock.\n"
                                                ))
                                                else None
                                            ))
                                )(xar_st_m_chk(ts_out, _has(
                                        "/** Core math module. */\nexport namespace doc.math",
                                        "  /** Tagged value ADT. */\n",
                                        "  /**\n   * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n   *\n   *   - preserves extra leading space\n   */\n",
                                        "/** Private helper after elided inline import. */\n"
                                    ), _no(
                                        "*/ alert(1)",
                                        "FILE-HEADER-MUST-NOT-ATTACH",
                                        "SECTION-BANNER-MUST-NOT-ATTACH",
                                        "TRAILING-MUST-NOT-ATTACH"
                                    )))
                        )((
                                (
                                    xar_st_m_has_none(js_out, "*/ alert(1)", "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========")
                                    if al_truthy(xar_has_all(js_ann, "// Alien: ", "/** Private helper after elided inline import. */"))
                                    else None
                                )
                                if al_truthy(xar_has_all(
                                    js_out,
                                    "/** Core math module. */\n// module doc.math",
                                    "/** Tagged value ADT. */\n",
                                    "/**\n * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n *\n *   - preserves extra leading space\n */\n",
                                    "/** Private helper after elided inline import. */\n// local\n",
                                    "/** Macro docblock. */\n"
                                ))
                                else None
                            ))
                )((
                        (
                            xar_st_m_has_none(py_out, "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========", "--------", "\r")
                            if al_truthy(xar_has_all(py_ann, "# Alien: ", "# Private helper after elided inline import."))
                            else None
                        )
                        if al_truthy(xar_has_all(
                            py_out,
                            "# Core math module.\n# module doc.math",
                            "# Tagged value ADT.\n",
                            "# Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n#\n#   - preserves extra leading space\n",
                            "# Private helper after elided inline import.\n# local\ndef helper_double",
                            "# Pipe-escaped function docblock.\n",
                            "# Macro docblock.\n"
                        ))
                        else None
                    ))
            )
        ))
    )

# Write one rendered Go test program to a temporary `.go` file, syntax-check it via `gofmt`, and unlink it.
# !caps: (!io !fs !exec)
def xar_st_go_check_one(td, stem, src_go):
    return xar_st_m_with_val(td, (ok(err, (stem + ".go"), src_go, "go"))(), (ok, err))

# Self-test verifying the Go renderer across `go`/`golang` aliases, ADTs, generics, injective mangling, docblocks, actors, contracts, and `gofmt`.
# !caps: (!io !fs !exec)
def xar_st_go(td):
    norm_ok = (
        al_equal(xar_norm_lang("go"), "go") and
        (al_equal(xar_norm_lang("golang"), "go") and al_equal(xar_norm_lang("GoLang"), "go"))
    )
    rich_src = (";;; ============================================================================\n" + ";;; Section 1: Should NOT attach as docblock\n" + ";;; ============================================================================\n" + "(def no-banner-doc ((x i64)) -> i64 x)\n\n" + ";; Detached comment before blank line.\n\n" + "(def detached-doc ((x i64)) -> i64 x)\n\n" + ";; Core ADT module.\n" + "(module adt.core\n" + "  ;; Generic option sum type.\n" + "  (data (Option a) (None) (Some (val a)))\n" + "  (data (Result ok err) (Ok (val ok)) (Err (msg err)))\n" + "  ;; Boxed value struct.\n" + "  (struct (Box a) (val a))\n" + "  ;; Unwraps positive option values.\n" + "  ;; Falls back when None or non-positive.\n" + "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n" + "    (decreases fb)\n" + "    (match opt\n" + "      (None fb)\n" + "      ((Some v) :when (> v 0) v)\n" + "      ((Some _) fb)))\n" + "  ;; Pure macro inside module.\n" + "  (defmacro when-ok (c &rest body)\n" + "    `(if ,c (progn ,@body) nil)))\n\n" + "(import adt.core :as adt)\n\n" + ";; Injective mangling + Go keywords + literals + actors.\n" + "(def foo-bar ((type i64) (func i64) (range i64) (select i64)) -> i64\n" + "  (+ type func range select))\n" + "(def foo_bar ((chan i64) (defer i64) (go i64) (map map)) -> any !actors\n" + "  (let* ((big 1000000000000000000000000000000)\n" + "         (inf 1e999)\n" + "         (ninf -1e999)\n" + "         (nan (f64/ (f64 0) (f64 0)))\n" + "         (raw \"a\\nb\\t\\\"" + bytes_byte(255) + bytes_byte(128) + "caf" + bytes_byte(195) + bytes_byte(169) + "\")\n" + "         (opt (adt/Some (adt/box-val (adt/make-box 42))))\n" + "         (res (adt/unwrap-pos opt 0))\n" + "         (fut (par-let ((a (force (future 10))) (b 20)) (+ a b)))\n" + "         (rm (recv-match\n" + "               ((or 'ping 'pong) 1)\n" + "               ((:after 100) 0))))\n" + "    (with-arena\n" + "      (catch-return\n" + "        (if (> res 0)\n" + "          (return-val (list big inf ninf nan raw fut rm chan defer go (get map 'k)))\n" + "          (foo-bar 1 2 3 4))))))\n" + "(def punct-arg (|-|) (+ |-| 1))\n")
    pres1 = xar_parse_lisp(xar_st_synthetic_src())
    pres2 = xar_parse_lisp(rich_src)
    if ((head(pres1) is None) or (head(pres2) is None)):
        return xar_st_report("go-renderer", None, "failed to parse go self-test sources")
    else:
        go_syn = xar_st_m_r(tail(pres1), "go", True)
        return xar_st_m_render_src(rich_src, tail(pres2), go_rich("go")(go_rich_ann("go", True)), (
            lambda ok1, err1:
                (
                    lambda ok2, err2:
                        (
                            lambda ok3, err3:
                                (
                                    lambda syn_chk:
                                        (
                                            lambda rich_chk:
                                                (
                                                    lambda doc_chk:
                                                        (
                                                            lambda ok:
                                                                xar_st_report("go-renderer", ok, (
                                                                    ("gofmt=" + xar_okstr(ok1, err1) + "/" + xar_okstr(ok2, err2) + "/" + xar_okstr(ok3, err3) + ", go/golang norm, ADT/generics, injective mangling, docblocks & --annotate ok")
                                                                    if al_truthy(ok)
                                                                    else ("norm=" + xar_st_m_tf(norm_ok) + " ok1=" + xar_okstr(ok1, err1) + " ok2=" + xar_okstr(ok2, err2) + " ok3=" + xar_okstr(ok3, err3) + xar_st_m_flags("syn"(syn_chk), "rich"(rich_chk), "doc"(doc_chk)) + " e1=" + err1 + " e2=" + err2 + " e3=" + err3)
                                                                ))
                                                        )((
                                                                (
                                                                    (
                                                                        (
                                                                            ((doc_chk if al_truthy(rich_chk) else None) if al_truthy(syn_chk) else None)
                                                                            if al_truthy(ok3)
                                                                            else None
                                                                        )
                                                                        if al_truthy(ok2)
                                                                        else None
                                                                    )
                                                                    if al_truthy(ok1)
                                                                    else None
                                                                )
                                                                if al_truthy(norm_ok)
                                                                else None
                                                            ))
                                                )((
                                                        xar_has_all(
                                                            go_rich_ann,
                                                            "// Alien: ",
                                                            "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
                                                        )
                                                        if al_truthy(xar_st_m_chk(go_rich, _has(
                                                            "// Core ADT module.\n// module adt.core\n",
                                                            "// Generic option sum type.\ntype AdtCore__Option",
                                                            "// Boxed value struct.\ntype AdtCore__Box",
                                                            "// Unwraps positive option values.\n// Falls back when None or non-positive.\nfunc adt_core__unwrapPos",
                                                            "// Pure macro inside module.\n// macro\nfunc adt_core__whenOk",
                                                            "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
                                                        ), _no("Should NOT attach", "Detached comment")))
                                                        else None
                                                    ))
                                        )(xar_st_m_chk(go_rich, _has(
                                                "type AdtCore__Option[A any] interface",
                                                "type AdtCore__None[A any] struct{}",
                                                "type AdtCore__Some[A any] struct",
                                                "type AdtCore__Result[Ok any, Err any] interface",
                                                "\tVal Ok\n",
                                                "\tMsg Err\n",
                                                "type AdtCore__Box[A any] struct",
                                                "func adt_core__whenOk(c any, body ...any)",
                                                "func fooBar(",
                                                "func foo_bar(",
                                                "type_ int64",
                                                "func_ int64",
                                                "range_ int64",
                                                "select_ int64",
                                                "alBigInt(\"1000000000000000000000000000000\")",
                                                "alInf(1)",
                                                "alInf(-1)",
                                                "\\xff\\x80",
                                                "alAssert(",
                                                "// decreases: ",
                                                "// !caps: !actors",
                                                "alFuture(",
                                                "alRecvTimeout(",
                                                "alCatchReturn(",
                                                "alQuasiquote(",
                                                "_, ok := __xar_m.(AdtCore__None[int64])",
                                                "_, ok := __xar_m.(AdtCore__Some[int64])",
                                                "if r := recover(); r != nil"
                                            ), _no("alIsStruct", "func punctArg(_ ", "import \"")))
                                )(xar_has_all(
                                        go_syn,
                                        "// [Alien pure view (go)",
                                        "package alien",
                                        "// Alien: ",
                                        "type Pt struct",
                                        "func makePt(",
                                        "switch ",
                                        "alSym(",
                                        "alWrap("
                                    ))
                        )(*(xar_st_go_check_one(td, "go_rich_ann", go_rich_ann)))
                )(*(xar_st_go_check_one(td, "go_rich", go_rich)))
        )(*(xar_st_go_check_one(td, "go_syn", go_syn))))

# Self-test verifying the Erlang renderer across `-module`/`-export`, records, ADTs, shadowing, actors, injective mangling, docblocks, and `erlc`.
# !caps: (!io !fs !exec)
def xar_st_erl(td):
    src = (";;; ============================================================================\n" + ";;; Section 1: Erlang self-test\n" + ";;; ============================================================================\n" + "\n" + ";; Detached comment followed by blank line must NOT attach.\n" + "\n" + ";; Option ADT for testing tagged tuples.\n" + "(data (Option a) (None) (Some (val a)))\n" + ";; Point record.\n" + "(defstruct pt x y)\n" + ";; Helper with shadowed let* bindings.\n" + "(def- helper-inc ((x i64))\n" + "  (let* ((x (fx+ x 1))\n" + "         (y (fx* x 2))\n" + "         (x (fx+ y 3)))\n" + "    x))\n" + ";; Actor demo with spawn, send, recv-match, and timeout.\n" + "(def actor-demo ((opt (Option i64))) !actors\n" + "  (let* ((me (self))\n" + "         (_p (spawn helper-inc (list 5)))\n" + "         (_s (send me (Some 42)))\n" + "         (v (match opt\n" + "              (None 0)\n" + "              ((Some n) :when (> n 0) n)\n" + "              ((Some _) 0)))\n" + "         (r (recv-match\n" + "              ((Some m) :when (> m 0) m)\n" + "              ((:after 100) nil))))\n" + "    (if (and r (> v 0))\n" + "      (+ r v 1000000000000000000000000000000)\n" + "      (list (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") #(1 2) (map 'k 1)))))\n" + "(def foo-bar (x) x)\n" + "(def foo_bar (x) (+ x 1))\n" + "(def case (after) (if after 1 2))\n" + "(def guard-truthy (v) (match v (x :when x 1) (x :when (and x (> x 0)) 2) (_ 0)))\n" + "(def under-arg (__) (+ __ 1))\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("erlang-renderer", None, tail(pres))
    else:
        forms = tail(pres)
        out, df, st, ef, _lines = xar_render_program_src(src, forms, "erl", None)
        out_ann = xar_st_m_rs(src, forms, "erl", True)
        out_nodoc = xar_st_m_r(forms, "erl", None)
        ep = xar_path_join(td, "alien_mod.erl")
        write_file(ep, out)
        erlc_ok, erlc_err = xar_validate_erl(ep, td)
        xar_safe_unlink(ep)
        xar_safe_unlink(xar_path_join(td, "alien_mod.beam"))
        ok_hdr = xar_has_all(
            out,
            "% [Alien pure view (erlang) | 7 fns, 2 structs | 1 effectful]",
            "-module(alien_mod).",
            "-export([actor_demo/1, foo_bar/1, foo_bar_2/1, case_/1, guard_truthy/1, under_arg/1])."
        )
        ok_no_priv = al_bool((not al_truthy(xar_str_contains_p(out, "helper_inc/1"))))
        ok_structs = xar_has_all(
            out,
            "-record(pt, {x, y}).",
            "%% -type option(A) :: {none} | {some, A}.",
            "make_pt(X, Y) -> #pt{x = X, y = Y}."
        )
        ok_shadow = xar_has_all(out, "X_1 = al_wrap((X + 1))", "X_2 = al_wrap((Y + 3))")
        ok_actors = xar_has_all(
            out,
            "self()",
            "spawn(fun() -> helper_inc(5) end)",
            "(Me ! {some, 42})",
            "receive",
            "{some, M} when (M > 0) -> M",
            "after 100 ->"
        )
        ok_exprs = xar_st_m_chk(out, _has(
            "case ",
            "true -> ",
            "false -> ",
            "1000000000000000000000000000000",
            "al_vec([1, 2])",
            "#{k => 1}",
            "al_wrap(",
            "al_truthy(",
            "case_(After) ->",
            "when ((X =/= nil) andalso (X =/= false)) -> 1",
            "when (((X_1 =/= nil) andalso (X_1 =/= false)) andalso (X_1 > 0)) -> 2",
            "under_arg(_V) ->"
        ), _no("when al_truthy(", "when (al_truthy(", "under_arg(_)"))
        ok_no_unused_helpers = al_bool((not al_truthy(xar_str_contains_p(out, "al_div("))))
        ok_docs = (
            (
                xar_st_m_chk(out_nodoc, _has("-module(alien_mod)."), _no("%% Actor demo with spawn"))
                if al_truthy(xar_has_all(out_ann, "% Alien: (def actor-demo", "%% Actor demo with spawn"))
                else None
            )
            if al_truthy(xar_st_m_chk(out, _has(
                "%% Option ADT for testing tagged tuples.\n%% -type option(A)",
                "%% Point record.\n-record(pt, {x, y}).",
                "%% Helper with shadowed let* bindings.\n% local\n",
                "%% Actor demo with spawn, send, recv-match, and timeout.\n% !caps: !actors"
            ), _no("Detached comment", "Section 1: Erlang self-test")))
            else None
        )
        ok_counts = (al_bool(al_num_eq(df, 7)) and (al_bool(al_num_eq(st, 2)) and al_bool(al_num_eq(ef, 1))))
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    ((ok_counts if al_truthy(ok_docs) else None) if al_truthy(ok_no_unused_helpers) else None)
                                    if al_truthy(ok_exprs)
                                    else None
                                )
                                if al_truthy(ok_actors)
                                else None
                            )
                            if al_truthy(ok_shadow)
                            else None
                        )
                        if al_truthy(ok_structs)
                        else None
                    )
                    if al_truthy(ok_no_priv)
                    else None
                )
                if al_truthy(ok_hdr)
                else None
            )
            if al_truthy(erlc_ok)
            else None
        )
        return xar_st_report("erlang-renderer", ok, (
            ("erlc=" + xar_okstr(erlc_ok, erlc_err) + " header/export/records/ADTs/shadowing/actors/mangling/docblocks+annotate ok")
            if al_truthy(ok)
            else ("erlc=" + xar_okstr(erlc_ok, erlc_err) + " err=" + xar_trim(erlc_err) + " hdr=" + str(ok_hdr) + " nopriv=" + str(ok_no_priv) + " structs=" + str(ok_structs) + " shadow=" + str(ok_shadow) + " actors=" + str(ok_actors) + " exprs=" + str(ok_exprs) + " unused=" + str(ok_no_unused_helpers) + " docs=" + str(ok_docs) + " counts=" + str(ok_counts))
        ))

# Verify that both AST-level and source-preserving compact renderers keep `map-get-or` un-renamed when `get-or` is shadowed.
def xar_st_compact_shadow_kept_p(src: str) -> bool:
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return None
    else:
        forms = tail(pres)
        cmp, _a, _b, _c, _d = xar_render_compact(forms, "", None)
        cs = xar_st_m_rcmp_src(src, forms, None)
        return (
            xar_str_contains_p(cs, "(map-get-or m")
            if al_truthy(xar_str_contains_p(cmp, "(map-get-or m"))
            else None
        )

# Self-test verifying parameterized containers (`pvec`/`!vec`/`!map`/`pair`), `@unique` annotations,
# container/index guards for `map-get-or`/`get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or`/`try-parse-lisp`,
# compact shadow protection across 7 targets, and the Wave-T15 renderer self-test suite.
# !caps: (!io !fs !exec !try)
def xar_st_containers_and_helpers(td):
    src = ("(struct Bag (pv (pvec i64)) (uv (!vec str)) (um (!map str i64)) (pr (pair str i64)) (nested (pvec (vec i64))))\n" + "(def lookup ((m (!map str i64)) (v (!vec i64)) (p (pvec i64)) (xs (list i64))) -> (pair str i64)\n" + "  (let* (((u (!vec i64)) v)\n" + "         (a (map-get-or m \"a\" 99))\n" + "         (b (get-or m \"nilk\" 99))\n" + "         (c (map-get-or m \"missing\" 7))\n" + "         (d (vec-get-or u -1 -1))\n" + "         (e (vec-get-or u 9 -5))\n" + "         (f (pvec-get-or p 0 -2))\n" + "         (g (pvec-get-or p -9 -3))\n" + "         (h (list-head-or xs 11))\n" + "         (k (list-head-or nil 13)))\n" + "    (list a b c d e f g h k)))\n" + "(def parse-demo ((s str)) (try-parse-lisp s))\n" + "(def run-demo ()\n" + "  (lookup (map \"a\" 1 \"nilk\" nil) #(10 20) #(30 40) '(5 6)))\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("containers-and-helpers", None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust"), go_out("go"), erl_out("erl")), (
            lambda cmp, _a7, _b7, _c7, _d7:
                xar_st_m_with_val(td, (go_fmt_ok(go_fmt_err, "ct_helpers.go", go_out, "go"))(erlc_ok(erlc_err, "alien_mod.erl", erl_out, "erl")), (
                    lambda pyb:
                        (
                            lambda nodeb:
                                (
                                    lambda py_want:
                                        (
                                            lambda js_want:
                                                (
                                                    lambda py_drv:
                                                        (
                                                            lambda js_drv:
                                                                (
                                                                    lambda py_run, py_det:
                                                                        (
                                                                            lambda js_run, js_det:
                                                                                (
                                                                                    lambda py_ok:
                                                                                        (
                                                                                            lambda js_ok:
                                                                                                (
                                                                                                    lambda ts_ok:
                                                                                                        (
                                                                                                            lambda rs_ok:
                                                                                                                (
                                                                                                                    lambda go_ok:
                                                                                                                        (
                                                                                                                            lambda erl_ok:
                                                                                                                                (
                                                                                                                                    lambda cmp_re:
                                                                                                                                        (
                                                                                                                                            lambda sh_ok:
                                                                                                                                                (
                                                                                                                                                    lambda cmp_ok:
                                                                                                                                                        (
                                                                                                                                                            lambda ok:
                                                                                                                                                                (
                                                                                                                                                                    lambda ok_orig:
                                                                                                                                                                        (
                                                                                                                                                                            lambda ok_t15:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda ok_t18b:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda ok_t21a:
                                                                                                                                                                                                (
                                                                                                                                                                                                    ((ok_t21a if al_truthy(ok_t18b) else None) if al_truthy(ok_t15) else None)
                                                                                                                                                                                                    if al_truthy(ok_orig)
                                                                                                                                                                                                    else None
                                                                                                                                                                                                )
                                                                                                                                                                                        )(xar_t21a_test_run(td))
                                                                                                                                                                                )(xar_t18b_test_run(td))
                                                                                                                                                                        )(xar_t15_test_run(td))
                                                                                                                                                                )(xar_st_report("containers-and-helpers", ok, (
                                                                                                                                                                        ("pvec/!vec/!map types, @unique comments, py/js/go/erl container+index guards, gofmt+erlc, compact shadow guards ok" + xar_live_skip_note(py_det, js_det))
                                                                                                                                                                        if al_truthy(ok)
                                                                                                                                                                        else ("py=" + str(py_ok) + ":" + py_det + " js=" + str(js_ok) + ":" + js_det + " ts=" + str(ts_ok) + " rs=" + str(rs_ok) + " go=" + str(go_ok) + ":" + go_fmt_err + " erl=" + str(erl_ok) + ":" + erlc_err + " cmp=" + str(cmp_ok) + " sh=" + str(sh_ok))
                                                                                                                                                                    )))
                                                                                                                                                        )((
                                                                                                                                                                (
                                                                                                                                                                    (
                                                                                                                                                                        (
                                                                                                                                                                            ((cmp_ok if al_truthy(erl_ok) else None) if al_truthy(go_ok) else None)
                                                                                                                                                                            if al_truthy(rs_ok)
                                                                                                                                                                            else None
                                                                                                                                                                        )
                                                                                                                                                                        if al_truthy(ts_ok)
                                                                                                                                                                        else None
                                                                                                                                                                    )
                                                                                                                                                                    if al_truthy(js_ok)
                                                                                                                                                                    else None
                                                                                                                                                                )
                                                                                                                                                                if al_truthy(py_ok)
                                                                                                                                                                else None
                                                                                                                                                            ))
                                                                                                                                                )((
                                                                                                                                                        (
                                                                                                                                                            sh_ok
                                                                                                                                                            if al_truthy(xar_has_all(
                                                                                                                                                                cmp,
                                                                                                                                                                "(pvec i64)",
                                                                                                                                                                "(!vec i64)",
                                                                                                                                                                "(!map str i64)",
                                                                                                                                                                "(get-or m",
                                                                                                                                                                "(vec-get-or u",
                                                                                                                                                                "(pvec-get-or p",
                                                                                                                                                                "(list-head-or xs",
                                                                                                                                                                "(try-parse-lisp s)"
                                                                                                                                                            ))
                                                                                                                                                            else None
                                                                                                                                                        )
                                                                                                                                                        if (not (head(cmp_re) is None))
                                                                                                                                                        else None
                                                                                                                                                    ))
                                                                                                                                        )((
                                                                                                                                                (
                                                                                                                                                    (
                                                                                                                                                        xar_st_compact_shadow_kept_p("(import ext :only (get-or))\n(def f (m) (map-get-or m \"a\" 1))\n")
                                                                                                                                                        if al_truthy(xar_st_compact_shadow_kept_p("(struct get (or i64))\n(def f (m) (map-get-or m \"a\" 1))\n"))
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_truthy(xar_st_compact_shadow_kept_p("(data D (get-or (x i64)))\n(def f (m) (map-get-or m \"a\" 1))\n"))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_truthy(xar_st_compact_shadow_kept_p("(defmacro get-or (m k d) 0)\n(def f (m) (map-get-or m \"a\" 1))\n"))
                                                                                                                                                else None
                                                                                                                                            ))
                                                                                                                                )(xar_parse_lisp(cmp))
                                                                                                                        )((
                                                                                                                                xar_has_all(
                                                                                                                                    erl_out,
                                                                                                                                    "list(integer())",
                                                                                                                                    "#{string() => integer()}",
                                                                                                                                    "al_map_get_or(",
                                                                                                                                    "al_vec_get_or(",
                                                                                                                                    "al_list_head_or(",
                                                                                                                                    "al_try_parse_lisp(S)"
                                                                                                                                )
                                                                                                                                if al_truthy(erlc_ok)
                                                                                                                                else None
                                                                                                                            ))
                                                                                                                )((
                                                                                                                        xar_has_all(
                                                                                                                            go_out,
                                                                                                                            "Pv []int64",
                                                                                                                            "Uv []string",
                                                                                                                            "Um map[string]int64",
                                                                                                                            "Nested [][]int64",
                                                                                                                            "alMapGetOr(",
                                                                                                                            "alVecGetOr(",
                                                                                                                            "alListHeadOr(",
                                                                                                                            "tryParseLisp(s)"
                                                                                                                        )
                                                                                                                        if al_truthy(go_fmt_ok)
                                                                                                                        else None
                                                                                                                    ))
                                                                                                        )(xar_has_all(
                                                                                                                rs,
                                                                                                                "pv: Vec<i64>",
                                                                                                                "uv: Vec<String>",
                                                                                                                "um: HashMap<String, i64>",
                                                                                                                "pr: (String, i64)",
                                                                                                                "let u: Vec<i64> = v; // !unique",
                                                                                                                "try_parse_lisp(s)"
                                                                                                            ))
                                                                                                )(xar_has_all(
                                                                                                        ts,
                                                                                                        "pv: readonly bigint[]",
                                                                                                        "uv: readonly string[]",
                                                                                                        "um: ReadonlyMap<string, bigint>",
                                                                                                        "pr: [string, bigint]",
                                                                                                        "nested: readonly (readonly bigint[])[]",
                                                                                                        "const u: readonly bigint[] = v; // !unique",
                                                                                                        "al_map_get_or",
                                                                                                        "al_vec_get_or",
                                                                                                        "al_list_head_or"
                                                                                                    ))
                                                                                        )((xar_str_contains_p(js, "tryParseLisp(s)") if al_truthy(js_run) else None))
                                                                                )((
                                                                                        xar_has_all(
                                                                                            py,
                                                                                            "pv: list[int]",
                                                                                            "uv: list[str]",
                                                                                            "um: dict[str, int]",
                                                                                            "pr: tuple[str, int]",
                                                                                            "u: list[int] = v  # !unique",
                                                                                            "try_parse_lisp(s)"
                                                                                        )
                                                                                        if al_truthy(py_run)
                                                                                        else None
                                                                                    ))
                                                                        )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], js_drv, js_want, "containers-and-helpers node", (td + "/x"))))
                                                                )(*(xar_exec_expect("python3", pyb, [pyb, "-"], py_drv, py_want, "containers-and-helpers python", (td + "/x"))))
                                                        )((js + "\nfunction _chk(fn) { try { fn(); return 'bad'; } catch (e) { return e instanceof TypeError ? 'ok' : 'bad:' + e; } }\n" + "console.log(runDemo().map(String).join(',')" + " + '|' + _chk(() => al_vec_get_or([10n, 20n], 5.5, -1n))" + " + '|' + _chk(() => al_vec_get_or([10n, 20n], true, -1n))" + " + '|' + _chk(() => al_vec_get_or('hello', 0n, -1n))" + " + '|' + _chk(() => al_map_get_or([0n, 20n], 0n, 99n))" + " + '|' + _chk(() => al_list_head_or('abc', -1n))" + " + '|' + _chk(() => al_list_head_or(42n, -1n)));\n"))
                                                )((py + "\ndef _chk(fn):\n" + "    try:\n" + "        fn()\n" + "        return 'bad'\n" + "    except TypeError:\n" + "        return 'ok'\n" + "print(\",\".join(map(str, run_demo()))" + " + '|' + _chk(lambda: al_vec_get_or([10,20], 5.5, -1))" + " + '|' + _chk(lambda: al_vec_get_or([10,20], True, -1))" + " + '|' + _chk(lambda: al_vec_get_or('hello', 0, -1))" + " + '|' + _chk(lambda: al_map_get_or([0, 20], 0, 99))" + " + '|' + _chk(lambda: al_list_head_or('abc', -1))" + " + '|' + _chk(lambda: al_list_head_or(42, -1)))\n"))
                                        )("1,null,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok")
                                )("1,None,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok")
                        )(xar_which_cached("node", td))
                )(xar_which_cached("python3", td)))
        )(*(xar_render_compact(forms, "", None))))

# R4-10: match or-patterns with bindings (py/js/ts/rust + expr + guarded), nested cons-patterns, Rust non-ADT fallback.
# !caps: (!io !fs !exec)
def xar_st_r4_10_match(td):
    src = ("(data E (A (x i64) (y i64)) (B (y i64) (x i64)))\n" + "(def f ((e E)) -> i64 (match e ((or (A x y) (B y x)) (- x y))))\n" + "(def fg ((e E)) -> i64 (match e ((or (A x y) (B y x)) :when (> x y) (- x y)) (_ 0)))\n" + "(def fexpr ((e E)) -> i64 (+ 1 (match e ((or (A x y) (B y x)) (- x y)))))\n" + "(def g (xs) (match xs ((cons a (cons b rest)) (list a b rest)) ((cons a nil) (list a)) (nil 'empty) (_ 'other)))\n" + "(def g2 (xs) (match xs ((cons a (list b c)) (list a b c)) (_ 'nope)))\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("r4-10-match-or-cons-rust", None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), xar_with_py_js_check(
            td,
            "r410",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda pyb, nodeb, py_want, js_want:
                    (
                        lambda py_run, py_det:
                            (
                                lambda js_run, js_det:
                                    (
                                        lambda rs_ok:
                                            (
                                                lambda ts_ok:
                                                    (
                                                        lambda py_txt:
                                                            (
                                                                lambda ok:
                                                                    xar_st_report("r4-10-match-or-cons-rust", ok, (
                                                                        ("or-pattern bindings (py/js/ts/rust + guarded + expr), flattened cons patterns, Rust non-ADT fallback ok" + xar_live_skip_note(py_det, js_det))
                                                                        if al_truthy(ok)
                                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + " py_run=" + py_det + " js_run=" + js_det + xar_st_m_flags("rs"(rs_ok), "ts"(ts_ok), "py_txt"(py_txt)))
                                                                    ))
                                                            )((
                                                                    (
                                                                        (
                                                                            (
                                                                                ((py_txt if al_truthy(ts_ok) else None) if al_truthy(rs_ok) else None)
                                                                                if al_truthy(js_run)
                                                                                else None
                                                                            )
                                                                            if al_truthy(py_run)
                                                                            else None
                                                                        )
                                                                        if al_truthy(js_ok)
                                                                        else None
                                                                    )
                                                                    if al_truthy(py_ok)
                                                                    else None
                                                                ))
                                                    )(xar_st_m_chk(py, _has("case A(x, y) | B(y, x):", "case [a, b, *rest]:"), _no("*[")))
                                            )(xar_has_all(ts, "const x = __xar_m.x;", "const y = __xar_m.y;"))
                                    )(xar_st_m_chk(rs, _has("E::A(x, y) | E::B(y, x) =>", "is_pair(__xar_m)", ".is_none()"), _no("y_2", "x_2", "===", "null")))
                            )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log([f(A(10n, 3n)), f(B(3n, 10n)), fg(A(10n, 3n)), fg(B(10n, 3n)), " + "fexpr(A(10n, 3n)), fexpr(B(3n, 10n))].map(String).join(\",\"));\n"), js_want, "r4-10 node execution", (td + "/x"))))
                    )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(f(A(10, 3)), f(B(3, 10)), fg(A(10, 3)), fg(B(10, 3)), " + "fexpr(A(10, 3)), fexpr(B(3, 10)), " + "g([1, 2, 3, 4]), g([9]), g(None), g(42), g2([10, 20, 30]), g2([10]))\n"), py_want, "r4-10 python execution", (td + "/x"))))
            )(xar_which_cached("python3", td), xar_which_cached("node", td), "7 7 7 0 8 8 [1, 2, [3, 4]] [9] empty other [10, 20, 30] nope", "7,7,7,0,8,8")
        ))

# Tests whether rendering a parsed program in `lang` fails closed (raises) instead of producing output.
# !caps: !try
def xar_st_render_raises_p(forms, lang):
    r = xa_try((lambda : (lambda out: out)(xar_st_m_r(forms, lang, None))))
    return al_bool((not al_eq(al_at(r, 0), sym("ok"))))

# Tests whether rendering fails closed for every language in a list.
# !caps: !try
def xar_st_render_raises_all_p(forms, langs):
    if (langs is None):
        return True
    elif al_truthy(xar_st_render_raises_p(forms, head(langs))):
        return xar_st_render_raises_all_p(forms, tail(langs))
    else:
        return None

# Neon-audit #5: nested `else` binds and a top-level `else` head stays the catch-all (live py/node values match the
# compiler); asymmetric or-patterns and binding ors a target cannot express faithfully fail closed.
# !caps: (!io !fs !exec !try)
def xar_st_else_or_patterns(td):
    src = ("(data Wrapper (WrapElse (item any)))\n" + "(data Pair2 (P2 (a any) (b any)))\n" + "(def f ()\n" + "  (let ((else 1))\n" + "    (list (match (WrapElse 99) ((WrapElse else) else))\n" + "          (match (P2 3 4) ((P2 _ else) else))\n" + "          (match 7 (else else))\n" + "          (match (P2 5 6) ((or (P2 else 0) (P2 else 6)) else) (_ 0))\n" + "          (match (WrapElse 8) ((WrapElse else) :when (> else 5) else) (_ 0)))))\n" + "(def g (a b) (match (P2 a b) ((or (P2 x _) (P2 _ x)) :when (>= x 1) x) (_ 0)))\n")
    nogo_src = ("(data Wrapper (WrapElse (item any)))\n" + "(def f () (let ((else 1)) (list (match (WrapElse 99) ((WrapElse else) else)) (match 7 (else else)))))\n")
    asym_src = "(data Color Red Blue)\n(def f () (let ((else 1)) (match (Blue) ((or Red else) else))))\n"
    pres = xar_parse_lisp(src)
    gres = xar_parse_lisp(nogo_src)
    ares = xar_parse_lisp(asym_src)
    if ((head(pres) is None) or (head(gres) is None) or (head(ares) is None)):
        return xar_st_report("else-or-pattern-semantics", None, "self-test source parse error")
    else:
        forms = tail(pres)
        gforms = tail(gres)
        aforms = tail(ares)
        return xar_st_m_render(forms, py("py")(js("js")), xar_st_m_render(gforms, rs("rust")(er("erl"), go("go")), xar_with_py_js_check(
            td,
            "elsepat",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda pyb, nodeb, py_want, js_want:
                    (
                        lambda py_run, py_det:
                            (
                                lambda js_run, js_det:
                                    (
                                        lambda rs_ok:
                                            (
                                                lambda er_ok:
                                                    (
                                                        lambda go_ok:
                                                            (
                                                                lambda rej_asym:
                                                                    (
                                                                        lambda rej_guard:
                                                                            (
                                                                                lambda ok:
                                                                                    xar_st_report("else-or-pattern-semantics", ok, (
                                                                                        ("nested else binds and top-level else stays the catch-all (py/js live, rust/erl/go text); asymmetric or and unfaithful guarded rust/erl binding ors fail closed" + xar_live_skip_note(py_det, js_det))
                                                                                        if al_truthy(ok)
                                                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + " py_run=" + py_det + " js_run=" + js_det + xar_st_m_flags("rs"(rs_ok), "erl"(er_ok), "go"(go_ok), "rej_asym"(rej_asym), "rej_guard"(rej_guard)))
                                                                                    ))
                                                                            )((
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        ((rej_guard if al_truthy(rej_asym) else None) if al_truthy(go_ok) else None)
                                                                                                        if al_truthy(er_ok)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(rs_ok)
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(js_run)
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(py_run)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(js_ok)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(py_ok)
                                                                                    else None
                                                                                ))
                                                                    )(xar_st_render_raises_all_p(forms, ["rust", "erl"]))
                                                            )(xar_st_render_raises_all_p(aforms, ["py", "js", "ts", "rust", "go", "erl"]))
                                                    )(xar_has_all(go, "if __xar_v, ok := __xar_m.(", "else__2 := __xar_v.Item", "return else__2"))
                                            )(al_bool((not al_truthy(xar_str_contains_p(er, "{wrapelse, _} -> Else")))))
                                    )(al_bool((not al_truthy(xar_str_contains_p(rs, "WrapElse(_)")))))
                            )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log([f().map(String).join(\",\"), g(0n, 5n), g(3n, 0n), g(0n, 0n)].map(String).join(\" \"));\n"), js_want, "else-pattern node execution", (td + "/x"))))
                    )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(f(), g(0, 5), g(3, 0), g(0, 0))\n"), py_want, "else-pattern python execution", (td + "/x"))))
            )(xar_which_cached("python3", td), xar_which_cached("node", td), "[99, 4, 1, 5, 8] 0 3 0", "99,4,1,5,8 0 3 0")
        )))

# R4-11: live py + node execution parity for nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63.
# !caps: (!io !fs !exec)
def xar_st_r4_11_sem(td):
    src = ("(def f ()\n" + "  (list (eq t 1) (equal 1 1.0)\n" + "        (null (= 1 2)) (eq (= 1 2) nil) (eq (= 1 2) 0)\n" + "        (/ 5.0 2.0) (/ -5.0 2.0) (/ -7 2)\n" + "        (fxshl 1 64) (fxshl 1 -1) (fxshr -8 64) (fxshr 8 -1)\n" + "        (+ (+) 1) (* (*) 5)\n" + "        (not t) (not nil)\n" + "        (int \"12abc\") (int \"abc\") (int -3.7)\n" + "        (equal (list 1 2) (list 1.0 2.0)) (equal (list (= 1 2)) (list nil))\n" + "        (case (= 1 2) ((nil) 1) (0 3) (else 9))\n" + "        (case (= 1 1) (1 10) (else 20))\n" + "        (case 1.0 (1 10) (else 30))))\n" + "(def cstmt (x) (case x ((nil) 1) (0 3) (1 10) (else 9)))\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("r4-11-sem-parity", None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render(forms, py("py")(js("js"), ts("ts")), xar_with_py_js_check(
            td,
            "r411",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda pyb, nodeb, py_want, js_want:
                    (
                        lambda py_run, py_det:
                            (
                                lambda js_run, js_det:
                                    (
                                        lambda ts_ok:
                                            (
                                                lambda ok:
                                                    xar_st_report("r4-11-sem-parity", ok, (
                                                        ("py/js/ts nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63 match Alien" + xar_live_skip_note(py_det, js_det))
                                                        if al_truthy(ok)
                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + " py=" + py_det + " js=" + js_det + " ts=" + xar_st_m_tf(ts_ok))
                                                    ))
                                            )((
                                                    (
                                                        ((ts_ok if al_truthy(js_run) else None) if al_truthy(py_run) else None)
                                                        if al_truthy(js_ok)
                                                        else None
                                                    )
                                                    if al_truthy(py_ok)
                                                    else None
                                                ))
                                    )(xar_has_all(ts, "0n", "1n", "al_bool", "al_eq", "al_equal", "& 63n"))
                            )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(f().map(String).join(\",\"), [cstmt(null), cstmt(0n), cstmt(true), cstmt(1.0)].map(String).join(\",\"));\n"), js_want, "r4-11 node execution", (td + "/x"))))
                    )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(f(), [cstmt(None), cstmt(0), cstmt(True), cstmt(1.0)])\n"), py_want, "r4-11 python execution", (td + "/x"))))
            )(xar_which_cached("python3", td), xar_which_cached("node", td), "[None, None, True, True, None, 2.5, -2.5, -4, 1, 0, -8, 0, 1, 5, None, True, 12, 0, -3, None, True, 1, 20, 30] [1, 3, 9, 9]", "null,null,true,true,null,2.5,-2.5,-4,1,0,-8,0,1,5,null,true,12,0,-3,null,true,1,20,30 1,3,9,9")
        ))

# Rev-FixR5R4Tools H5, M1, M3, M4, L1, L2: live Python + Node parity for numeric match patterns,
# dict-key al_equal, shadowed-builtin expr-mode :when guards, IEEE 754 f64 div-by-zero, *rest -> None, and strict `=`.
# !caps: (!io !fs !exec)
def xar_st_rev_parity(td):
    src = ("(data E (A (x any) (y any)) (B (y any) (x any)))\n" + "(def mnum (x) (match x (1 'one) (0 'zero) (1.0 'fone) ('1 'qone) (_ 'other)))\n" + "(def mcons (xs)\n" + "  (match xs\n" + "    ((cons a (cons b rest)) :when (null rest) (list 'two a b))\n" + "    ((cons a (cons b rest)) (list a b rest))\n" + "    (nil 'empty)\n" + "    (_ 'other)))\n" + "(def mcons-tail (xs) (match xs ((cons a rest) (list a (null rest) rest)) (_ 'other)))\n" + "(def mguard-shadow (e)\n" + "  (+ 10 (match e\n" + "          ((or (A not _) (B _ not)) :when (not 1) 5)\n" + "          (_ 0))))\n" + "(def sem-extra ()\n" + "  (list\n" + "    (mnum t) (mnum 1.0) (mnum 1) (mnum nil) (mnum 0)\n" + "    (equal (map 1 10) (map t 10))\n" + "    (equal (map 1 10) (map 1.0 10))\n" + "    (equal (map 1 10) (map 1 10))\n" + "    (mguard-shadow (A (lambda (z) 0) 99))\n" + "    (mguard-shadow (B 99 (lambda (z) 0)))\n" + "    (mguard-shadow (A (lambda (z) nil) 99))\n" + "    (= 1 1.0) (= t 1) (= 1 1) (= 1.5 1.5)\n" + "    (if (= 1 1.0) 1 0) (if (= t 1) 1 0)\n" + "    (/ 1.0 0.0) (/ -1.0 0.0) (/ 1.0 -0.0) (/ -1.0 -0.0) (f64= (/ 0.0 0.0) (/ 0.0 0.0))))\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return xar_st_report("rev-h5-m1-m3-m4-l1-l2", None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render(forms, py("py")(js("js")), xar_with_py_js_check(
            td,
            "revp",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            (
                lambda pyb, nodeb, py_want, js_want:
                    (
                        lambda py_run, py_det:
                            (
                                lambda js_run, js_det:
                                    (
                                        lambda py_txt:
                                            (
                                                lambda ok:
                                                    xar_st_report("rev-h5-m1-m3-m4-l1-l2", ok, (
                                                        ("H5 numeric match, M1 dict-key al_equal, M3 shadowed expr guard, M4 IEEE f64/0, L1 *rest->None, L2 strict = ok" + xar_live_skip_note(py_det, js_det))
                                                        if al_truthy(ok)
                                                        else (xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)) + " py=" + py_det + " js=" + js_det + " txt=" + xar_st_m_tf(py_txt))
                                                    ))
                                            )((
                                                    (
                                                        ((py_txt if al_truthy(js_run) else None) if al_truthy(py_run) else None)
                                                        if al_truthy(js_ok)
                                                        else None
                                                    )
                                                    if al_truthy(py_ok)
                                                    else None
                                                ))
                                    )(xar_st_m_chk(py, _has("al_num_eq(", "rest = rest or None"), _no("case 1:")))
                            )(*(xar_exec_expect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(semExtra().map(String).join(\",\"));\n"), js_want, "rev-parity node execution", (td + "/x"))))
                    )(*(xar_exec_expect("python3", pyb, [pyb, "-"], (py + "\nprint(sem_extra(), mcons([1, 2]), mcons([1, 2, 3]), mcons_tail([9]))\n"), py_want, "rev-parity python execution", (td + "/x"))))
            )(xar_which_cached("python3", td), xar_which_cached("node", td), "[other, fone, one, other, zero, None, None, True, 15, 15, 10, None, None, True, True, 0, 0, inf, -inf, -inf, inf, None] [two, 1, 2] [1, 2, [3]] [9, True, None]", "Symbol(other),Symbol(fone),Symbol(one),Symbol(other),Symbol(zero),null,null,true,15,15,10,null,null,true,true,0,0,Infinity,-Infinity,-Infinity,Infinity,null")
        ))

# Sol-5: compact mode must track quasiquote/unquote nesting depth and decode pipe-escaped binders like |cat|.
# !caps: !io
def xar_st_sol_5_compact():
    src = ("(def q () `(defun foo () (string-append \"a\" \"b\")))\n" + "(def q2 (x) `(defun foo () ,(string-append x \"b\") `(inner ,(string-append \"c\" \"d\") ,,(string-append x \"e\"))))\n" + "(def q3 () (quasiquote (defun bar () (string-append \"x\" \"y\"))))\n" + "(def s (|cat|) (string-append \"a\" \"b\"))\n" + "(def s2 () (let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n" + "(def s3 () (let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n" + "(def ok-act () (string-append \"a\" \"b\"))\n")
    return xar_with_parsed(
        "sol-5-compact-qq-bar",
        forms,
        src,
        xar_st_m_render_src(src, forms, out_src(_cmp_src)(out_ast(_cmp)), (
            lambda src_ok:
                (
                    lambda ast_ok:
                        (
                            lambda ok:
                                xar_st_report("sol-5-compact-qq-bar", ok, (
                                    "compact source & AST rewriters preserve quasiquote depth and decode |cat|/|\\c\\aT|/|CAT| binders"
                                    if al_truthy(ok)
                                    else ("src_ok=" + xar_st_m_tf(src_ok) + " ast_ok=" + xar_st_m_tf(ast_ok) + "\nSRC:\n" + out_src + "\nAST:\n" + out_ast)
                                ))
                        )((ast_ok if al_truthy(src_ok) else None))
                )(xar_st_m_chk(out_ast, _has(
                        "(quasiquote (defun foo nil (string-append \"a\" \"b\")))",
                        "(unquote (cat x \"b\"))",
                        "(unquote (string-append \"c\" \"d\"))",
                        "(unquote (cat x \"e\"))",
                        "(def s (cat) (string-append \"a\" \"b\"))",
                        "(let ((cat (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                        "(def ok-act ()\n  (cat \"a\" \"b\"))"
                    ), _no("(quasiquote (def foo")))
        )(xar_st_m_chk(out_src, _has(
                "`(defun foo () (string-append \"a\" \"b\"))",
                ",(cat x \"b\")",
                "`(inner ,(string-append \"c\" \"d\") ,,(cat x \"e\"))",
                "(quasiquote (defun bar () (string-append \"x\" \"y\")))",
                "(def s (|cat|) (string-append \"a\" \"b\"))",
                "(let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                "(let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                "(def ok-act () (cat \"a\" \"b\"))"
            ), _no("`(def foo"))))
    )

# Regression helper for Wave 2 adversarial findings (H1-H3, M4-M8): nested-module Erlang types,
# colliding type params with Python `compile()`, `_`/arity-mismatch/built-in Erlang types, `!a` unique params, multiline `(fn () R)`, and Rust `Box<dyn Fn>`.
# !caps: (!io !fs !exec)
def xar_st_wave2_edge_checks(td):
    src = ("(struct (ColBox a-b a_b) (x a-b) (y a_b))\n" + "(type (ColAlias a-b a_b) (pair a-b a_b))\n" + "(def (collide a-b a_b) ((x a-b) (y a_b)) -> (pair a-b a_b) (cons x y))\n" + "(def (take-uniq a) ((x !a)) -> !a x)\n" + "(def higher ((f (fn ((fn (i64) i64)) i64))) -> i64 (f (lambda (n) n)))\n" + "(type LongThunk (fn () (map str (map str (map str (map str (pair i64 str)))))))\n" + "(module Outer (module Inner (type DeepAlias i64)))\n" + "(type (UnderTp _) i64)\n" + "(type (UnderUse _) _)\n" + "(type (ExtraList a b) (list a b))\n" + "(type (ExtraPair a b c) (pair a b c))\n" + "(type (ExtraStruct a b) (struct a b))\n" + "(type (BadHead a) ((i64 a) i64))\n" + "(type (ImpFn a b) (fn (a . b) i64))\n" + "(module ValOnly (export foo) (def foo ((x i64)) -> i64 x))\n" + "(import ValOnly)\n" + "(type foo i64)\n" + "(type bar foo)\n" + "(type node i64)\n" + "(type (list a) a)\n")
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        return (None, tail(pres))
    else:
        forms = tail(pres)
        return xar_st_m_render_src(src, forms, py("py")(js("js"), ts("ts"), rs("rust"), go_out(_go), erl_out("erl"), cmp_ast(_cmp)), (
            lambda pyp:
                (
                    lambda jsp:
                        (
                            lambda gp:
                                (
                                    lambda ep:
                                        (write_file(pyp, py), write_file(jsp, js), write_file(gp, go_out), write_file(ep, erl_out), (
                                            lambda js_ok, js_err:
                                                (
                                                    lambda go_ok, go_err:
                                                        (
                                                            lambda erlc_ok, erlc_err:
                                                                (
                                                                    lambda pyb:
                                                                        (
                                                                            lambda pyc_res:
                                                                                (
                                                                                    lambda py_ok:
                                                                                        (
                                                                                            lambda py_err:
                                                                                                (xar_safe_unlink(pyp), xar_safe_unlink(jsp), xar_safe_unlink(gp), xar_safe_unlink(ep), xar_safe_unlink(xar_path_join(td, "alien_mod.beam")), (
                                                                                                    lambda h2_ok:
                                                                                                        (
                                                                                                            lambda m4_ok:
                                                                                                                (
                                                                                                                    lambda m6_ok:
                                                                                                                        (
                                                                                                                            lambda m8_ok:
                                                                                                                                (
                                                                                                                                    lambda erl_ok:
                                                                                                                                        (
                                                                                                                                            lambda ok:
                                                                                                                                                (ok, (
                                                                                                                                                    ""
                                                                                                                                                    if al_truthy(ok)
                                                                                                                                                    else ("edge[py=" + xar_okstr(py_ok, py_err) + " js=" + xar_okstr(js_ok, js_err) + " go=" + xar_okstr(go_ok, go_err) + " erlc=" + xar_okstr(erlc_ok, erlc_err) + xar_st_m_flags("h2"(h2_ok), "m4"(m4_ok), "m6"(m6_ok), "m8"(m8_ok), "erl"(erl_ok)) + "]")
                                                                                                                                                ))
                                                                                                                                        )((
                                                                                                                                                (
                                                                                                                                                    (
                                                                                                                                                        (
                                                                                                                                                            (
                                                                                                                                                                ((m8_ok if al_truthy(m6_ok) else None) if al_truthy(m4_ok) else None)
                                                                                                                                                                if al_truthy(h2_ok)
                                                                                                                                                                else None
                                                                                                                                                            )
                                                                                                                                                            if al_truthy(erl_ok)
                                                                                                                                                            else None
                                                                                                                                                        )
                                                                                                                                                        if al_truthy(go_ok)
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_truthy(js_ok)
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_truthy(py_ok)
                                                                                                                                                else None
                                                                                                                                            ))
                                                                                                                                )((
                                                                                                                                        (
                                                                                                                                            xar_st_m_chk(erl_out, _has(
                                                                                                                                                "inner__deepalias/0",
                                                                                                                                                "-type inner__deepalias() :: integer().",
                                                                                                                                                "-type undertp(_V) :: integer().",
                                                                                                                                                "-type underuse(_V) :: _V.",
                                                                                                                                                "-type extralist(A, _B) :: list(A).",
                                                                                                                                                "-type extrapair(A, B, _C) :: {A, B}.",
                                                                                                                                                "-type extrastruct(_A, _B) :: any().",
                                                                                                                                                "-type badhead(_A) :: any().",
                                                                                                                                                "-type impfn(_A, _B) :: fun(() -> integer()).",
                                                                                                                                                "-type foo() :: integer().",
                                                                                                                                                "-type bar() :: foo().",
                                                                                                                                                "%% -type node() :: integer().",
                                                                                                                                                "%% -type list(A) :: A."
                                                                                                                                            ), _no("valonly__foo()", "node/0", "list/1"))
                                                                                                                                            if (not al_truthy(xar_str_contains_p(erlc_err, "local redefinition of built-in type")))
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if al_truthy(erlc_ok)
                                                                                                                                        else None
                                                                                                                                    ))
                                                                                                                        )(xar_str_contains_p(rs, "pub fn higher(f: impl Fn(Box<dyn Fn(i64) -> i64>) -> i64) -> i64"))
                                                                                                                )(xar_st_m_chk(cmp_ast, _has("(fn ()"), _no("(fn nil")))
                                                                                                        )((
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            (
                                                                                                                                xar_str_contains_p(erl_out, "-spec take_uniq(A) -> A.")
                                                                                                                                if al_truthy(xar_str_contains_p(go_out, "func takeUniq[A any](x A) A"))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_truthy(xar_str_contains_p(rs, "pub fn take_uniq<A>(x: A) -> A"))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_truthy(xar_str_contains_p(ts, "export function takeUniq<A>(x: A): A"))
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy(xar_str_contains_p(js, "@template A @param {A} x @unique x: !a, -> !a @returns {A}"))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_truthy(xar_str_contains_p(py, "def take_uniq[A](x: A) -> A:"))
                                                                                                                else None
                                                                                                            ))
                                                                                                )((
                                                                                                        (
                                                                                                            (
                                                                                                                xar_has_all(
                                                                                                                    go_out,
                                                                                                                    "type ColAlias[AB any, AB2 any] = struct{ Head AB; Tail AB2 }",
                                                                                                                    "func collide[AB any, AB2 any](x AB, y AB2) struct{ Head AB; Tail AB2 }"
                                                                                                                )
                                                                                                                if al_truthy(xar_has_all(
                                                                                                                    rs,
                                                                                                                    "pub type ColAlias<AB, AB2> = (AB, AB2);",
                                                                                                                    "pub fn collide<AB, AB2>(x: AB, y: AB2) -> (AB, AB2)"
                                                                                                                ))
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_truthy(xar_has_all(
                                                                                                                ts,
                                                                                                                "export type ColAlias<AB, AB2> = [AB, AB2];",
                                                                                                                "export function collide<AB, AB2>(x: AB, y: AB2): [AB, AB2]"
                                                                                                            ))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(xar_has_all(
                                                                                                            py,
                                                                                                            "AB = TypeVar(\"AB\")",
                                                                                                            "AB2 = TypeVar(\"AB2\")",
                                                                                                            "class ColBox(Generic[AB, AB2]):",
                                                                                                            "type ColAlias[AB, AB2] = tuple[AB, AB2]",
                                                                                                            "def collide[AB, AB2](x: AB, y: AB2) -> tuple[AB, AB2]:"
                                                                                                        ))
                                                                                                        else None
                                                                                                    )))[-1]
                                                                                        )(nth(2, pyc_res))
                                                                                )(al_bool(al_num_eq(head(pyc_res), 0)))
                                                                        )((
                                                                                (xar_skip("python3", "wave2-edge python compile", (td + "/x")), [0, "", "SKIPPED"])[-1]
                                                                                if al_equal(pyb, "")
                                                                                else sys_exec([pyb, "-c", "import sys; compile(open(sys.argv[1]).read(), sys.argv[1], 'exec')", pyp], "")
                                                                            ))
                                                                )(xar_which_cached("python3", td))
                                                        )(*(xar_validate_erl(ep, td)))
                                                )(*(xar_validate_go(gp)))
                                        )(*(xar_validate_js(jsp))))[-1]
                                )(xar_path_join(td, "alien_mod.erl"))
                        )(xar_path_join(td, "w2_edge.go"))
                )(xar_path_join(td, "w2_edge.js"))
        )(xar_path_join(td, "w2_edge.py")))

