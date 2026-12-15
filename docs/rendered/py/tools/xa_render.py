# [Alien pure view (python) | 14 fns, 0 structs | 6 effectful]
# effects: sys-exec=1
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Print CLI usage and flag documentation for `alien-render --help` and return exit code 0.
# !caps: !io
def xar_print_help():
    print("Alien -> Python / JS / TS / Rust / Go / Erlang / C++20 / Swift / Kotlin / Compact Alien Pure Code-Review Renderer")
    print("")
    print("Usage: alien-render [options] [<in.aln>]")
    print("  --file <in.aln>     Input Alien source file (or pass positional <in.aln>)")
    print("  --lang <L>           Target: py|python|js|javascript|ts|typescript|rust|rs|go|golang|erl|erlang|cpp|c++|cxx|swift|kotlin|kt|compact|alien (default: py)")
    print("  --out <out-file>     Output file path (default: stdout)")
    print("  --annotate           Emit # Alien: / // Alien: / % Alien: / ; Alien: comments above top-level defs")
    print("  --stats              Emit RENDER stats line (stderr if stdout, stdout if --out)")
    print("  --self-test          Run built-in Python ast.parse, Node --check, gofmt -e, Erlang, C++20 g++, Swift, Kotlin & compact self-test suite")
    print("  --help, -h           Show this help message")
    return 0

# Normalize CLI `--lang` target aliases (`python`->`py`, `javascript`->`js`, `typescript`->`ts`,
# `rs`->`rust`, `c++`/`cxx`->`cpp`, `kt`->`kotlin`, `alien`->`compact`).
def xar_norm_lang(raw):
    low = string_downcase(raw)
    if al_truthy(xar_str_eq2(low, "py", "python")):
        return "py"
    elif al_truthy(xar_str_eq2(low, "js", "javascript")):
        return "js"
    elif al_truthy(xar_str_eq2(low, "ts", "typescript")):
        return "ts"
    elif al_truthy(xar_str_eq2(low, "rust", "rs")):
        return "rust"
    elif al_truthy(xar_str_eq2(low, "go", "golang")):
        return "go"
    elif al_truthy(xar_str_eq2(low, "erl", "erlang")):
        return "erl"
    elif (al_equal(low, "cpp") or al_equal(low, "c++") or al_equal(low, "cxx")):
        return "cpp"
    elif al_equal(low, "swift"):
        return "swift"
    elif al_truthy(xar_str_eq2(low, "kotlin", "kt")):
        return "kotlin"
    elif al_truthy(xar_str_eq2(low, "compact", "alien")):
        return "compact"
    else:
        return None

# Return the default CLI options map (`--lang py`).
def xar_default_opts():
    return map_put({}, "lang", "py")

# Consume a required string argument following a CLI flag or return a missing-value error.
def xar_take_str(flag: str, rest: XarStrlist, opts: dict[Any, Any], key: str) -> XarParseres:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        return xar_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))

# Tail-recursive CLI argument parser supporting flags, `--` end-of-options, and a single positional
# input path.
def xar_parse_args_loop(args: XarStrlist, opts: dict[Any, Any]) -> XarParseres:
    if (args is None):
        return cons(True, opts)
    else:
        a = head(args)
        rest = tail(args)
        if al_truthy(xar_str_eq2(a, "--help", "-h")):
            return xar_parse_args_loop(rest, map_put(opts, "help", True))
        elif al_equal(a, "--file"):
            if (not (opts.get("file") is None)):
                return cons(None, "duplicate --file / input file argument")
            else:
                return xar_take_str(a, rest, opts, "file")
        elif al_equal(a, "--lang"):
            if (rest is None):
                return cons(None, "missing value for --lang")
            else:
                nl = xar_norm_lang(head(rest))
                if (nl is None):
                    return cons(None, ("unsupported --lang: " + head(rest)))
                else:
                    return xar_parse_args_loop(tail(rest), map_put(map_put(opts, "lang", nl), "lang-set", True))
        elif al_equal(a, "--out"):
            if (not (opts.get("out") is None)):
                return cons(None, "duplicate --out option")
            else:
                return xar_take_str(a, rest, opts, "out")
        elif al_equal(a, "--annotate"):
            return xar_parse_args_loop(rest, map_put(opts, "annotate", True))
        elif al_equal(a, "--stats"):
            return xar_parse_args_loop(rest, map_put(opts, "stats", True))
        elif al_equal(a, "--self-test"):
            return xar_parse_args_loop(rest, map_put(opts, "self-test", True))
        elif al_equal(a, "--"):
            if (rest is None):
                return cons(True, opts)
            elif ((tail(rest) is None) and (opts.get("file") is None)):
                return cons(True, map_put(opts, "file", head(rest)))
            else:
                return cons(None, "unexpected extra positional arguments after --")
        elif ((al_len(a) > 0) and al_num_eq(al_at(a, 0), 45)):
            return cons(None, ("unknown option: " + a))
        else:
            if (opts.get("file") is None):
                return xar_parse_args_loop(rest, map_put(opts, "file", a))
            else:
                return cons(None, ("unexpected positional argument: " + a))

# Format the single-line `RENDER lang=... defuns=... structs=... effectful=... lines=... ms=...`
# summary for `--stats`.
def xar_format_stats(lang: str, df: int, st: int, ef: int, lines: int, ms: int) -> str:
    return ("RENDER lang=" + lang + " defuns=" + str(df) + " structs=" + str(st) + " effectful=" + str(ef) + " lines=" + str(lines) + " ms=" + str(ms))

# Return true when `p` contains ASCII control bytes (NUL, LF, CR, etc.) unsafe in file paths.
# local
def xar_path_bad_ctrl_p(p: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((lambda c: (al_bool((c < 32)) or al_bool(al_num_eq(c, 127))))(al_at(p, i))):
        return True
    else:
        return xar_path_bad_ctrl_p(p, al_wrap((i + 1)), n)

# Strip trailing slashes from a path while preserving `"/"`.
# local
def xar_strip_slashes(p: str, n: int) -> str:
    if ((n > 1) and al_num_eq(al_at(p, al_wrap((n - 1))), 47)):
        return xar_strip_slashes(p, al_wrap((n - 1)))
    else:
        return al_sub(p, 0, n)

# Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
# local
# !caps: (!fs-ro !try)
def xar_out_symlink_hit_loop(p: str, i: int, n: int):
    if (i > n):
        return None
    elif ((i < n) and (not al_num_eq(al_at(p, i), 47))):
        return xar_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
    else:
        pfx = al_sub(p, 0, i)
        if (al_num_eq(al_len(pfx), 0) or al_equal(pfx, ".") or al_equal(pfx, "..")):
            return xar_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
        else:
            lr = xa_try((lambda : sys_lstat(pfx)))
            st = (al_at(lr, 1) if (vecp(lr) and al_eq(al_at(lr, 0), sym("ok"))) else None)
            if ((not (st is None)) and al_num_eq((nth(2, st) & 61440), 40960)):
                return pfx
            else:
                return xar_out_symlink_hit_loop(p, al_wrap((i + 1)), n)

# Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
# local
# !caps: (!fs-ro !exec !try)
def xar_same_file_p(a: str, b: str) -> bool:
    ra = xa_try((lambda : sys_stat(a)))
    rb = xa_try((lambda : sys_stat(b)))
    sa = (al_at(ra, 1) if (vecp(ra) and al_eq(al_at(ra, 0), sym("ok"))) else None)
    sb = (al_at(rb, 1) if (vecp(rb) and al_eq(al_at(rb, 0), sym("ok"))) else None)
    if ((sa is None) or (sb is None)):
        return None
    elif ((not al_equal(nth(0, sa), nth(0, sb))) or
        (not al_equal(nth(1, sa), nth(1, sb))) or
        (not al_num_eq(nth(2, sa), nth(2, sb)))):
        return None
    elif al_equal(a, b):
        return True
    else:
        return al_bool(al_num_eq(head(sys_exec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b], "")), 0))

# Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
# local
# !caps: (!fs-ro !exec !try)
def xar_validate_out_path(out_path, in_path: str):
    if (out_path is None):
        return None
    elif (al_num_eq(al_len(out_path), 0) or
        al_truthy(xar_path_bad_ctrl_p(out_path, 0, al_len(out_path)))):
        return ("invalid --out path: " + out_path)
    else:
        p = xar_strip_slashes(out_path, al_len(out_path))
        shit = xar_out_symlink_hit_loop(p, (1 if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 47)) else 0), al_len(p))
        if (not (shit is None)):
            return ("Security error: refusing symlinked --out path: " + shit)
        elif al_truthy(xar_same_file_p(out_path, in_path)):
            return ("refusing to overwrite input file: " + out_path)
        else:
            sr = xa_try((lambda : sys_stat(out_path)))
            st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
            if (st is None):
                return None
            elif al_truthy(nth(3, st)):
                return ("--out path is a directory: " + out_path)
            elif ((not al_num_eq((nth(2, st) & 61440), 32768)) and (not al_equal(out_path, "/dev/null"))):
                return ("--out path is not a regular file: " + out_path)
            else:
                return None

# Read, parse, and render the input `.aln` file to stdout or `--out`, emitting optional `--stats`,
# catching render errors cleanly as `alien-render: error:`, and returning CLI exit code 0 or 1.
# !caps: (!io !fs !exec !try)
def xar_run_render_file(opts: dict[Any, Any]) -> int:
    in_path = opts.get("file")
    out_path = opts.get("out")
    oerr = (None if (in_path is None) else xar_validate_out_path(out_path, in_path))
    if (in_path is None):
        return xar_err("missing --file <in.aln> or <in.aln> (use --help for usage)")
    elif (not al_truthy(xar_try_regular_file_p(in_path))):
        return xar_err(("input file not found: " + in_path))
    elif (not (oerr is None)):
        return xar_err(oerr)
    else:
        t0 = sys_time_ns()
        rd = xa_try((lambda : read_file(in_path)))
        if (not (vecp(rd) and al_eq(al_at(rd, 0), sym("ok")))):
            return xar_err(("cannot read input file: " + in_path))
        else:
            src = al_at(rd, 1)
            pres = xar_parse_lisp(src)
            if (head(pres) is None):
                return xar_err(("parse error in " + in_path + ": " + tail(pres)))
            else:
                lang = al_map_get_or(opts, "lang", "py")
                out_path_2 = opts.get("out")
                want_ann = opts.get("annotate")
                want_stats = opts.get("stats")
                tr = xa_try(
                    (lambda : (
                        lambda out, df, st, ef, lines:
                            [out, df, st, ef, lines]
                    )(*((
                            xar_render_compact_src(src, tail(pres), opts)
                            if al_equal(lang, "compact")
                            else xar_render_program_src(src, tail(pres), lang, want_ann)
                        ))))
                )
                if (not (vecp(tr) and al_eq(al_at(tr, 0), sym("ok")))):
                    return xar_err(("render error in " + in_path + ": " + str((al_at(tr, 1) if vecp(tr) else tr))))
                else:
                    res = al_at(tr, 1)
                    out = al_at(res, 0)
                    df = al_at(res, 1)
                    st = al_at(res, 2)
                    ef = al_at(res, 3)
                    lines = al_at(res, 4)
                    ms = xar_ms_since(t0)
                    st_line = xar_format_stats(lang, df, st, ef, lines, ms)
                    if (not (out_path_2 is None)):
                        wr = xa_try((lambda : write_file(out_path_2, out)))
                        if (not (vecp(wr) and al_eq(al_at(wr, 0), sym("ok")))):
                            return xar_err(("cannot write output file: " + out_path_2))
                        else:
                            if al_truthy(want_stats):
                                print(st_line)
                            return 0
                    else:
                        xar_write_stdout(out)
                        if al_truthy(want_stats):
                            xar_write_stderr((st_line + "\n"))
                        return 0

# Check that a non-empty CLI argument contains only ASCII digits before converting it as a `--st-case` index.
def xar_digits_only_p(s: str, i: int, n: int) -> bool:
    if al_num_eq(n, 0):
        return None
    elif (i >= n):
        return True
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xar_digits_only_p(s, al_wrap((i + 1)), n)
    else:
        return None

# Exported CLI entrypoint for `alien-render`: parse `sys-argv` and dispatch to `--help`,
# `--self-test`, or single-file rendering.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main():
    argv = sys_argv()
    args = (None if (argv is None) else tail(argv))
    if (args is None):
        return xar_err("no arguments given (use --help for usage)")
    elif (al_equal(head(args), "--st-case") and pairp(tail(args)) and pairp(tail(tail(args)))):
        sidx = head(tail(args))
        if ((al_len(sidx) > 9) or (not al_truthy(xar_digits_only_p(sidx, 0, al_len(sidx))))):
            return xar_err(("invalid --st-case index: " + sidx))
        else:
            idx = al_int(sidx)
            if ((idx < 1) or (idx > 52)):
                return xar_err(("invalid --st-case index (expected 1..52): " + sidx))
            elif al_truthy(xar_st_run_one(idx, nth(2, args))):
                return 0
            else:
                return 1
    else:
        pres = xar_parse_args_loop(args, xar_default_opts())
        if (head(pres) is None):
            return xar_err(tail(pres))
        else:
            opts = tail(pres)
            if al_truthy(opts.get("help")):
                return xar_print_help()
            elif al_truthy(opts.get("self-test")):
                if (al_truthy(opts.get("file")) or
                    al_truthy(opts.get("out")) or
                    al_truthy(opts.get("lang-set")) or
                    al_truthy(opts.get("annotate")) or
                    al_truthy(opts.get("stats"))):
                    return xar_err("--self-test cannot be combined with other options or input files")
                else:
                    return xar_run_self_test()
            else:
                return xar_run_render_file(opts)

