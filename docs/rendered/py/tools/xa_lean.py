# [Alien pure view (python) | 38 fns, 0 structs | 19 effectful]
# effects: sys-exec=6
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

# Count CPUs visible to this process, not the caller's OpenMP thread request. Fall back to serial if unknown.
# local
# !caps: (!fs-ro !exec !try)
def xal_st_cpus() -> int:
    if (not al_truthy(xal_executable_p("/usr/bin/nproc"))):
        return 1
    else:
        ex = sys_exec(["/bin/sh", "-c", "unset OMP_NUM_THREADS OMP_THREAD_LIMIT; exec /usr/bin/nproc"], "")
        raw = xal_trim_right(nth(1, ex))
        nbytes = al_len(raw)
        if (al_num_eq(head(ex), 0) and
            (nbytes > 0) and
            (nbytes <= 9) and
            al_truthy(xal_all_digits(raw, 0, nbytes))):
            n = al_int(raw)
            if (n > 0):
                return n
            else:
                return 1
        else:
            return 1

# Resolves Lean, selects serial or parallel self-test execution, and prints the summary banner with elapsed time.
# !caps: (!io !fs !exec !actors !try)
def xal_run_self_test_in(opts: dict[str, Any], tmp_dir: str) -> int:
    t0 = sys_time_ns()
    explicit = al_map_get_or(opts, "lean", None)
    lean_bin = xal_resolve_lean(explicit)
    if ((not (explicit is None)) and (lean_bin is None)):
        return xal_err(("explicit --lean binary not found or not executable: " + str(explicit)))
    else:
        cpus = (1 if (lean_bin is None) else xal_st_cpus())
        cap = (16 if (cpus >= 48) else 8)
        njobs = xal_min2(cpus, xal_min2(cap, al_map_get_or(opts, "jobs", 12)))
        threads = xal_min2(3, al_wrap((xal_min2(24, cpus) // njobs)))
        pre_ok = (
            (xal_st_mv_boxing() if al_truthy(xal_st_t18c_lean_erasure()) else None)
            if al_truthy(xal_st_prelude_opaque())
            else None
        )
        res = (
            xal_run_self_test_suites(lean_bin, tmp_dir, njobs, threads)
            if al_truthy(pre_ok)
            else cons(None, 0)
        )
        as_res = (xal_st_run_alien_s(lean_bin, tmp_dir) if al_truthy(pre_ok) else cons(None, 0))
        all_ok = (head(as_res) if al_truthy(head(res)) else None)
        skips = al_wrap((tail(res) + tail(as_res)))
        ms = xal_format_ms((sys_time_ns() - t0))
        print(("SELF-TEST " + ("FAILED" if (not al_truthy(all_ok)) else (("PASSED WITH " + str(skips) + " SKIPPED CHECKS (suite-level; lean not found; not counted as PASS)") if (skips > 0) else "ALL PASSED")) + " in " + ms + " ms"))
        if al_truthy(all_ok):
            return 0
        else:
            return 1

# Creates a private `0700` temp directory via `mktemp -d`, runs the self-test under `xa-try`, and cleans up unconditionally.
# !caps: (!io !fs !exec !actors !try)
def xal_run_self_test(opts):
    ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
            "_",
            "/tmp/alien-lean-test.XXXXXXXX"
        ],
        ""
    )
    tmp_dir = xal_trim_right(nth(1, ex))
    if ((not al_num_eq(head(ex), 0)) or al_num_eq(al_len(tmp_dir), 0)):
        return xal_err("could not create private Lean self-test directory")
    else:
        result = xa_try((lambda : xal_run_self_test_in(opts, tmp_dir)))
        cleanup = sys_exec(["/usr/bin/rm", "-rf", "--", tmp_dir], "")
        if (not al_num_eq(head(cleanup), 0)):
            return xal_err("could not remove private Lean self-test directory")
        elif al_eq(al_at(result, 0), sym("ok")):
            return al_at(result, 1)
        else:
            return xal_err(("Lean self-test failed: " + format_sexp(al_at(result, 1))))

# Prints the `alien-lean` CLI usage summary and flags to stdout and returns exit code 0.
# !caps: !io
def xal_print_help():
    print("Alien -> Lean 4 Mechanized Pure AST & Typed Alien-S Extractor")
    print("")
    print("Usage: alien-lean [options]")
    print("  --file <in.aln>                  Input source file to translate")
    print("  --out <out.lean>                 Output Lean 4 file path (default: stdout)")
    print("  --module <Name>                  Lean 4 namespace name (default: AlienExtracted / AlienSExtracted)")
    print("  --roots <a,b,...>                Extract only these definitions and their callees")
    print("  --emit-prelude                   Emit standalone shared prelude module")
    print("  --import-prelude                 Import shared prelude instead of inlining it")
    print("  --alien-s                        Extract Typed Alien-S (freestanding / runtime leaves)")
    print("  --source <path[:defs]>           Repeatable Typed Alien-S source file or quoted-def spec")
    print("  --quoted-def <d1,d2,...>         Repeatable quoted-def list for --alien-s --file")
    print("  --standalone-leaves              Runtime-leaf mode (no struct-layout/call-leaf, >6 ABI words)")
    print("  --prelude-module <Mod>           Custom prelude module name (requires --alien-s --import-prelude)")
    print("  --mmio-model <trace|ram>         MMIO model for --alien-s (default: trace)")
    print("  --isa-oracle <x86-64|aarch64>    Enable privileged ISA oracle for --alien-s")
    print("  --model-unchecked-as-checked     Opt-in modeling of at-unchecked as checked Slice.load 1")
    print("  --check                          Compare generated output byte-for-byte with existing --out")
    print("  --verify-lean                    Verify emitted Lean 4 with lean -DwarningAsError=true")
    print("  --lean <path>                    Explicit lean4 binary path for --self-test / --verify-lean")
    print("  --jobs <N>                       Requested Lean workers for --self-test (1..16)")
    print("  --stats                          Print stats line")
    print("  --self-test                      Extract suite & verify live with Lean 4 kernel (0 sorry)")
    print("  --help, -h                       Show this help message")
    return 0

# Default to a wide-host worker request; execution applies the affinity and thread caps.
def xal_default_opts() -> dict[str, Any]:
    return map_put(map_put({}, "module", "AlienExtracted"), "jobs", 12)

# Consumes a required string argument following a CLI flag and resumes argument parsing.
def xal_take_str(flag: str, rest: XalStrlist, opts: dict[str, Any], key: str) -> XalRespair:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        return xal_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))

# Consumes a repeatable string argument and appends it to list `key` in `opts`.
# local
def xal_take_list(flag: str, rest: XalStrlist, opts: dict[str, Any], key: str) -> XalRespair:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        cur = al_map_get_or(opts, key, None)
        return xal_parse_args_loop(tail(rest), map_put(opts, key, xal_append_fast(cur, [head(rest)])))

# Tail-recursively parses an integer in 1..16 without BigInt allocation (fails closed as soon as acc > 16).
# local
def xal_parse_jobs_loop(s: str, i: int, n: int, acc: int) -> int | None:
    if (acc > 16):
        return None
    elif (i >= n):
        if (acc >= 1):
            return acc
        else:
            return None
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xal_parse_jobs_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        else:
            return None

# Parses and bounds-checks the `--jobs` worker count string as an integer in `1..16`.
def xal_parse_jobs_str(s: str) -> int | None:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        return xal_parse_jobs_loop(s, 0, n, 0)

# Consumes and validates the `--jobs` flag value, returning exit code 2 on missing or out-of-range values.
def xal_take_jobs(rest: XalStrlist, opts: dict[str, Any]) -> XalRespair:
    if (rest is None):
        return cons(None, cons("missing value for --jobs", 2))
    else:
        v = xal_parse_jobs_str(head(rest))
        if (v is None):
            return cons(None, cons(("invalid --jobs value (expected integer 1..16): " + head(rest)), 2))
        else:
            return xal_parse_args_loop(tail(rest), map_put(opts, "jobs", v))

# Tail-recursively parses `alien-lean` CLI flags into an options map or an error diagnostic.
def xal_parse_args_loop(args: XalStrlist, opts: dict[str, Any]) -> XalRespair:
    if (args is None):
        return cons(True, opts)
    else:
        a = head(args)
        rest = tail(args)
        if (al_equal(a, "--help") or al_equal(a, "-h")):
            return xal_parse_args_loop(rest, map_put(opts, "help", True))
        elif al_equal(a, "--file"):
            return xal_take_str(a, rest, opts, "file")
        elif al_equal(a, "--out"):
            return xal_take_str(a, rest, opts, "out")
        elif al_equal(a, "--module"):
            if (rest is None):
                return cons(None, "missing value for --module")
            else:
                return xal_parse_args_loop(tail(rest), map_put(map_put(opts, "module", head(rest)), "module-set", True))
        elif al_equal(a, "--roots"):
            return xal_take_str(a, rest, opts, "roots")
        elif al_equal(a, "--emit-prelude"):
            return xal_parse_args_loop(rest, map_put(opts, "emit-prelude", True))
        elif al_equal(a, "--import-prelude"):
            return xal_parse_args_loop(rest, map_put(opts, "import-prelude", True))
        elif al_equal(a, "--alien-s"):
            return xal_parse_args_loop(rest, map_put(opts, "alien-s", True))
        elif al_equal(a, "--source"):
            return xal_take_list(a, rest, opts, "sources")
        elif al_equal(a, "--quoted-def"):
            return xal_take_list(a, rest, opts, "quoted-defs")
        elif al_equal(a, "--standalone-leaves"):
            return xal_parse_args_loop(rest, map_put(opts, "standalone-leaves", True))
        elif al_equal(a, "--prelude-module"):
            return xal_take_str(a, rest, opts, "prelude-module")
        elif al_equal(a, "--mmio-model"):
            return xal_take_str(a, rest, opts, "mmio-model")
        elif al_equal(a, "--isa-oracle"):
            return xal_take_str(a, rest, opts, "isa-oracle")
        elif al_equal(a, "--model-unchecked-as-checked"):
            return xal_parse_args_loop(rest, map_put(opts, "model-unchecked", True))
        elif al_equal(a, "--check"):
            return xal_parse_args_loop(rest, map_put(opts, "check", True))
        elif al_equal(a, "--verify-lean"):
            return xal_parse_args_loop(rest, map_put(opts, "verify-lean", True))
        elif al_equal(a, "--lean"):
            return xal_take_str(a, rest, opts, "lean")
        elif al_equal(a, "--jobs"):
            return xal_take_jobs(rest, opts)
        elif al_equal(a, "--stats"):
            return xal_parse_args_loop(rest, map_put(opts, "stats", True))
        elif al_equal(a, "--self-test"):
            return xal_parse_args_loop(rest, map_put(opts, "self-test", True))
        elif al_equal(a, "--"):
            if (rest is None):
                return cons(True, opts)
            else:
                return cons(None, ("unexpected argument after --: " + head(rest)))
        else:
            return cons(None, ("unknown argument: " + a))

# Formats the single-line `LEAN defuns=... pure_ok=... lean_lines=... ms=...` metrics output for `--stats`.
def xal_format_stats(dcnt, pure_ok, lcnt, ms):
    return ("LEAN defuns=" + str(dcnt) + " pure_ok=" + ("t" if al_truthy(pure_ok) else "nil") + " lean_lines=" + str(lcnt) + " ms=" + str(ms))

# Splits a comma-separated CLI value into non-empty tokens.
# local
def xal_split_commas(s: str, i: int, start: int, acc: list[str]) -> list[str]:
    if al_num_eq(i, al_len(s)):
        return reverse((cons(al_sub(s, start, i), acc) if (i > start) else acc))
    elif al_num_eq(al_at(s, i), 44):
        return xal_split_commas(s, al_wrap((i + 1)), al_wrap((i + 1)), (cons(al_sub(s, start, i), acc) if (i > start) else acc))
    else:
        return xal_split_commas(s, al_wrap((i + 1)), start, acc)

# Flattens repeatable `--quoted-def <d1,d2,...>` entries into an ordered list of names, failing on empty entries.
# local
def xal_as_flatten_qdefs(raws: list[str], acc: list[str]) -> XalRespair:
    if (raws is None):
        return cons(True, acc)
    else:
        parts = xal_split_commas(head(raws), 0, 0, None)
        if (parts is None):
            return cons(None, "--quoted-def requires at least one definition name")
        else:
            return xal_as_flatten_qdefs(tail(raws), xal_append_fast(acc, parts))

# Finds the last occurrence of byte `b` in string `s`, or `-1` if absent.
# local
def xal_as_rfind_byte(s: str, i: int, b: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), b):
        return i
    else:
        return xal_as_rfind_byte(s, al_wrap((i - 1)), b)

# Parses one `--source <path>` or `--source <path>:<d1,d2,...>` spec into `(cons path qdef-list)`.
# Colons inside directory components (before the last `/`) are preserved as part of the path.
# local
def xal_as_parse_source_spec(spec: str) -> XalRespair:
    n = al_len(spec)
    col = xal_as_rfind_byte(spec, al_wrap((n - 1)), 58)
    sl = xal_as_rfind_byte(spec, al_wrap((n - 1)), 47)
    if ((col < 0) or (col < sl)):
        if al_num_eq(n, 0):
            return cons(None, "empty --source path")
        else:
            return cons(True, cons(spec, None))
    else:
        p = al_sub(spec, 0, col)
        ds = xal_split_commas(al_sub(spec, al_wrap((col + 1)), n), 0, 0, None)
        if al_num_eq(al_len(p), 0):
            return cons(None, ("empty path in --source " + spec))
        elif (ds is None):
            return cons(None, ("empty quoted-def list in --source " + spec))
        else:
            return cons(True, cons(p, ds))

# Returns directory prefix of `path` (`"."` when `path` has no `/`).
# local
def xal_as_dirname(path: str) -> str:
    sl = xal_as_rfind_byte(path, al_wrap((al_len(path) - 1)), 47)
    if (sl < 0):
        return "."
    elif al_num_eq(sl, 0):
        return "/"
    else:
        return al_sub(path, 0, sl)

# Loads and parses Typed Alien-S forms from one `(path . qdefs)` entry.
# local
# !caps: (!fs-ro !try)
def xal_as_load_one_source(path: str, qdefs: list[str], standalone_p: bool) -> XalRespair:
    if (not al_truthy(xal_regular_file_p(path))):
        return cons(None, ("input file not found: " + path))
    else:
        rd = xal_safe_read_file(path)
        if (head(rd) is None):
            return rd
        else:
            pr = try_parse_lisp(tail(rd))
            if (not al_eq(al_at(pr, 0), sym("ok"))):
                return cons(None, ("parse error in " + path + ": " + str(al_at(pr, 1))))
            elif al_truthy(xal_ast_depth_exceeds_p([cons(al_at(pr, 1), 0)], 2048)):
                return cons(None, ("parse error in " + path + ": AST nesting depth exceeds maximum (2048)"))
            elif (qdefs is None):
                return cons(True, al_at(pr, 1))
            else:
                return xal_as_extract_quoted_defs(al_at(pr, 1), qdefs, standalone_p)

# Loads all `--source` specs in CLI order and concatenates their extracted Typed Alien-S forms.
# When a raw spec itself names an existing regular file (including a basename containing `:`), loads it whole.
# local
# !caps: (!fs-ro !try)
def xal_as_load_sources(specs: list[str], standalone_p: bool, acc: list[Any]) -> XalRespair:
    if (specs is None):
        return cons(True, acc)
    else:
        raw = head(specs)
        return xal_let_ok(
            (sp(
                (
                    cons(True, cons(raw, None))
                    if ((al_len(raw) > 0) and al_truthy(xal_regular_file_p(raw)))
                    else xal_as_parse_source_spec(raw)
                )
            ))(fs(xal_as_load_one_source(head(sp), tail(sp), standalone_p))),
            xal_as_load_sources(tail(specs), standalone_p, xal_append_fast(acc, fs))
        )

# Verifies emitted Alien-S Lean source with `lean -DwarningAsError=true` in an isolated private `0700` tmpdir.
# local
# !caps: (!fs !exec !try)
def xal_as_verify_in_tmp(lean_bin: str, tmp_dir: str, mod_name: str, src: str, import_pre: bool, pre_mod: str, out_path: str | None) -> XalRespair:
    pre_ok = (
        cons(True, True)
        if (not al_truthy(import_pre))
        else (
            lambda pre_lean:
                (
                    lambda pre_olean:
                        (
                            lambda pre_src:
                                (
                                    pre_src
                                    if (head(pre_src) is None)
                                    else (
                                        lambda _w:
                                            (
                                                lambda ex:
                                                    (
                                                        cons(True, True)
                                                        if (al_num_eq(nth(0, ex), 0) and al_truthy(xal_regular_file_p(pre_olean)))
                                                        else cons(None, ("prelude verification failed (rc=" + str(nth(0, ex)) + "): " + nth(1, ex) + nth(2, ex)))
                                                    )
                                            )(xal_as_run_lean_strict(lean_bin, tmp_dir, pre_lean, None, pre_olean))
                                    )(write_file(pre_lean, tail(pre_src)))
                                )
                        )((
                                cons(True, xal_as_emit_prelude_standalone("AlienSModel"))
                                if al_equal(pre_mod, "AlienSModel")
                                else (
                                    lambda dir:
                                        (
                                            lambda cand:
                                                (
                                                    xal_safe_read_file(cand)
                                                    if al_truthy(xal_regular_file_p(cand))
                                                    else cons(None, ("--verify-lean: custom prelude not found at " + cand))
                                                )
                                        )((dir + "/" + pre_mod + ".lean"))
                                )(("." if (out_path is None) else xal_as_dirname(out_path)))
                            ))
                )((tmp_dir + "/" + pre_mod + ".olean"))
        )((tmp_dir + "/" + pre_mod + ".lean"))
    )
    if (head(pre_ok) is None):
        return pre_ok
    else:
        target = (tmp_dir + "/" + mod_name + ".lean")
        _wt = write_file(target, src)
        ex = xal_as_run_lean_strict(lean_bin, tmp_dir, target, import_pre, None)
        rc = nth(0, ex)
        out = nth(1, ex)
        err = nth(2, ex)
        if (not al_num_eq(rc, 0)):
            return cons(None, ("Lean verification failed (rc=" + str(rc) + "):\n" + out + err))
        elif (not al_truthy(xal_st_no_sorry_ax_p(out, err))):
            return cons(None, "Lean verification failed: sorryAx detected")
        else:
            return cons(True, True)

# Allocates a private `0700` temp directory, runs strict Lean 4 verification, and removes the temp directory unconditionally.
# !caps: (!fs !exec !try)
def xal_as_verify_lean(opts: dict[str, Any], mod_name: str, src: str, import_pre: bool, pre_mod: str) -> XalRespair:
    explicit = al_map_get_or(opts, "lean", None)
    lean_bin = xal_resolve_lean(explicit)
    if (lean_bin is None):
        if (not (explicit is None)):
            return cons(None, ("explicit --lean binary not found or not executable: " + str(explicit)))
        else:
            return cons(None, "--verify-lean requires a lean binary (pass --lean <path> or install ~/.local/bin/lean)")
    else:
        ex = sys_exec(
            [
                "/bin/sh",
                "-c",
                "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
                "_",
                "/tmp/alien-s-verify.XXXXXXXX"
            ],
            ""
        )
        tmp_dir = xal_trim_right(nth(1, ex))
        if ((not al_num_eq(head(ex), 0)) or al_num_eq(al_len(tmp_dir), 0)):
            return cons(None, "could not create private --verify-lean temp directory")
        else:
            res = xa_try((lambda : xal_as_verify_in_tmp(lean_bin, tmp_dir, mod_name, src, import_pre, pre_mod, al_map_get_or(opts, "out", None))))
            clean = sys_exec(["/usr/bin/rm", "-rf", "--", tmp_dir], "")
            if (not al_num_eq(head(clean), 0)):
                return cons(None, "could not remove private --verify-lean temp directory")
            elif al_eq(al_at(res, 0), sym("ok")):
                return al_at(res, 1)
            else:
                return cons(None, ("--verify-lean failed: " + format_sexp(al_at(res, 1))))

# Finalizes `--alien-s` output: runs `--verify-lean` and `--check` or writes `--out`/stdout and optional `--stats`.
# local
# !caps: (!io !fs !exec !try)
def xal_as_finish_output(opts: dict[str, Any], mod_name: str, res: str, import_pre: bool, pre_mod: str, stats: list[Any] | None, t0: int) -> int:
    out_path = al_map_get_or(opts, "out", None)
    check_p = al_map_get_or(opts, "check", None)
    verify_p = al_map_get_or(opts, "verify-lean", None)
    want_stats = al_map_get_or(opts, "stats", None)
    vres = (
        xal_as_verify_lean(opts, mod_name, res, import_pre, pre_mod)
        if al_truthy(verify_p)
        else cons(True, True)
    )
    if (head(vres) is None):
        return xal_err(tail(vres))
    elif al_truthy(check_p):
        if (out_path is None):
            return xal_err("--check requires --out <existing.lean>")
        elif (not al_truthy(xal_regular_file_p(out_path))):
            return xal_err(("--check target not found: " + out_path))
        else:
            rd = xal_safe_read_file(out_path)
            if (head(rd) is None):
                return xal_err(tail(rd))
            elif (not al_equal(tail(rd), res)):
                return xal_err(("--check drift detected: " + out_path + " differs from freshly extracted Lean 4"))
            else:
                return 0
    else:
        st_line = (
            ("ALIEN-S prelude=1 lines=" + str(xal_count_lines(res)) + " ms=" + str(xal_ms_since(t0)))
            if (stats is None)
            else ("ALIEN-S structs=" + str(al_at(stats, 0)) + " leaves=" + str(al_at(stats, 1)) + " isr_leaves=" + str(al_at(stats, 2)) + " priv_leaves=" + str(al_at(stats, 3)) + " lines=" + str(al_at(stats, 4)) + " ms=" + str(xal_ms_since(t0)))
        )
        inputs = (
            lambda f, srcs:
                (srcs if (f is None) else cons(f, srcs))
        )(al_map_get_or(opts, "file", None), xal_source_paths(al_map_get_or(opts, "sources", None), None))
        if (not (out_path is None)):
            werr = xal_safe_write_out(out_path, res, inputs)
            if (not (werr is None)):
                return xal_err(werr)
            else:
                if al_truthy(want_stats):
                    print(st_line)
                return 0
        else:
            xal_write_stdout(res)
            if al_truthy(want_stats):
                xal_write_stderr((st_line + "\n"))
            return 0

# Validates `--alien-s` CLI options and dispatches prelude emission or Typed Alien-S module extraction.
# local
# !caps: (!io !fs !exec !try)
def xal_run_alien_s(opts: dict[str, Any]) -> int:
    t0 = sys_time_ns()
    emit_pre = al_map_get_or(opts, "emit-prelude", None)
    import_pre = al_map_get_or(opts, "import-prelude", None)
    pre_mod_raw = al_map_get_or(opts, "prelude-module", None)
    pre_mod = ("AlienSModel" if (pre_mod_raw is None) else pre_mod_raw)
    mod_name = (al_map_get_or(opts, "module", "AlienSExtracted") if al_truthy(al_map_get_or(opts, "module-set", None)) else ("AlienSModel" if al_truthy(emit_pre) else "AlienSExtracted"))
    mmio_model = al_map_get_or(opts, "mmio-model", "trace")
    isa_oracle = al_map_get_or(opts, "isa-oracle", None)
    in_file = al_map_get_or(opts, "file", None)
    sources = al_map_get_or(opts, "sources", None)
    qdefs_raw = al_map_get_or(opts, "quoted-defs", None)
    standalone_p = al_map_get_or(opts, "standalone-leaves", None)
    explicit_lean = al_map_get_or(opts, "lean", None)
    if ((not (explicit_lean is None)) and (xal_resolve_lean(explicit_lean) is None)):
        return xal_err(("explicit --lean binary not found or not executable: " + str(explicit_lean)))
    elif (not al_truthy(xal_as_valid_lean_mod_p(mod_name))):
        return xal_err(("invalid Lean --module name: " + mod_name))
    elif ((not (pre_mod_raw is None)) and (not al_truthy(import_pre))):
        return xal_err("--prelude-module requires --import-prelude")
    elif (not al_truthy(xal_as_valid_lean_seg_p(pre_mod))):
        return xal_err(("invalid --prelude-module name (single non-keyword identifier required): " + pre_mod))
    elif (not (al_equal(mmio_model, "trace") or al_equal(mmio_model, "ram"))):
        return xal_err(("invalid --mmio-model (expected trace or ram): " + mmio_model))
    elif ((not (isa_oracle is None)) and
        (not (al_equal(isa_oracle, "x86-64") or al_equal(isa_oracle, "aarch64")))):
        return xal_err(("invalid --isa-oracle (expected x86-64 or aarch64): " + isa_oracle))
    elif al_truthy(emit_pre):
        if ((not (in_file is None)) or (not (sources is None)) or al_truthy(import_pre)):
            return xal_err("--emit-prelude cannot be combined with --file, --source, or --import-prelude")
        else:
            return xal_as_finish_output(opts, mod_name, xal_as_emit_prelude_standalone(mod_name), None, pre_mod, None, t0)
    elif ((not (in_file is None)) and (not (sources is None))):
        return xal_err("--file and --source are mutually exclusive")
    elif ((not (sources is None)) and (not (qdefs_raw is None))):
        return xal_err("--quoted-def cannot be combined with --source (use --source <path>:<d1,d2>)")
    elif ((in_file is None) and (sources is None)):
        return xal_err("--alien-s requires --file <in.aln>, --source <path[:defs]>, or --emit-prelude")
    else:
        roots_s = al_map_get_or(opts, "roots", None)
        roots = (None if (roots_s is None) else xal_split_commas(roots_s, 0, 0, None))
        if ((not (roots_s is None)) and (roots is None)):
            return xal_err("--roots needs at least one name")
        else:
            forms_res = (xal_as_load_sources(sources, standalone_p, None) if (not (sources is None)) else (xal_as_load_one_source(in_file, None, standalone_p) if (qdefs_raw is None) else (
                lambda qf:
                    (qf if (head(qf) is None) else xal_as_load_one_source(in_file, tail(qf), standalone_p))
            )(xal_as_flatten_qdefs(qdefs_raw, None))))
            if (head(forms_res) is None):
                return xal_err(tail(forms_res))
            else:
                cfg = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put({}, "module", mod_name), "import-prelude", import_pre), "prelude-module", pre_mod), "mmio-model", mmio_model), "isa-oracle", isa_oracle), "standalone-leaves", standalone_p), "model-unchecked", al_map_get_or(opts, "model-unchecked", None)), "roots", roots)
                ares = xal_as_analyze_module(tail(forms_res), cfg)
                if (head(ares) is None):
                    return xal_err(tail(ares))
                else:
                    em = xal_as_emit_module(tail(ares), cfg)
                    return xal_as_finish_output(opts, mod_name, al_at(em, 0), import_pre, pre_mod, al_at(em, 1), t0)

# Parses for `--roots` slicing: depth and f64 checks run now, the non-UTF-8 check after pruning (xal-roots-prune).
# local
def xal_parse_lisp_for_roots(src: str) -> XalRespair:
    r = try_parse_lisp(src)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return cons(None, ("parse error: " + str(al_at(r, 1))))
    elif al_truthy(xal_ast_depth_exceeds_p([cons(al_at(r, 1), 0)], 2048)):
        return cons(None, "AST nesting depth exceeds maximum (2048)")
    elif al_truthy(xal_has_f64_p([al_at(r, 1)])):
        return cons(
            None,
            "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
        )
    else:
        return cons(True, al_at(r, 1))

# Returns an error message when `--self-test` is combined with extraction or `--alien-s` options (only `--lean` and `--jobs` are allowed).
# local
def xal_check_self_test_conflicts(opts: dict[str, Any]) -> str | None:
    if (al_truthy(al_map_get_or(opts, "file", None)) or
        al_truthy(al_map_get_or(opts, "out", None)) or
        al_truthy(al_map_get_or(opts, "module-set", None)) or
        al_truthy(al_map_get_or(opts, "roots", None)) or
        al_truthy(al_map_get_or(opts, "emit-prelude", None)) or
        al_truthy(al_map_get_or(opts, "import-prelude", None)) or
        al_truthy(al_map_get_or(opts, "alien-s", None)) or
        al_truthy(al_map_get_or(opts, "stats", None)) or
        al_truthy(xal_check_no_alien_s_flags(opts))):
        return "--self-test cannot be combined with extraction options (only --lean and --jobs are allowed)"
    else:
        return None

# Returns an error message if any `--alien-s`-only option was passed without `--alien-s`.
# local
def xal_check_no_alien_s_flags(opts: dict[str, Any]) -> str | None:
    if (not (al_map_get_or(opts, "sources", None) is None)):
        return "--source requires --alien-s"
    elif (not (al_map_get_or(opts, "quoted-defs", None) is None)):
        return "--quoted-def requires --alien-s"
    elif al_truthy(al_map_get_or(opts, "standalone-leaves", None)):
        return "--standalone-leaves requires --alien-s"
    elif (not (al_map_get_or(opts, "prelude-module", None) is None)):
        return "--prelude-module requires --alien-s"
    elif (not (al_map_get_or(opts, "mmio-model", None) is None)):
        return "--mmio-model requires --alien-s"
    elif (not (al_map_get_or(opts, "isa-oracle", None) is None)):
        return "--isa-oracle requires --alien-s"
    elif al_truthy(al_map_get_or(opts, "model-unchecked", None)):
        return "--model-unchecked-as-checked requires --alien-s"
    elif al_truthy(al_map_get_or(opts, "check", None)):
        return "--check requires --alien-s"
    elif al_truthy(al_map_get_or(opts, "verify-lean", None)):
        return "--verify-lean requires --alien-s"
    else:
        return None

# Return true when `p` contains ASCII control bytes unsafe in file paths.
# local
def xal_path_bad_ctrl_p(p: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((lambda c: (al_bool((c < 32)) or al_bool(al_num_eq(c, 127))))(al_at(p, i))):
        return True
    else:
        return xal_path_bad_ctrl_p(p, al_wrap((i + 1)), n)

# Strip trailing slashes from a path while preserving `"/"`.
# local
def xal_strip_slashes(p: str, n: int) -> str:
    if ((n > 1) and al_num_eq(al_at(p, al_wrap((n - 1))), 47)):
        return xal_strip_slashes(p, al_wrap((n - 1)))
    else:
        return al_sub(p, 0, n)

# Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
# local
# !caps: (!fs-ro !try)
def xal_out_symlink_hit_loop(p: str, i: int, n: int):
    if (i > n):
        return None
    elif ((i < n) and (not al_num_eq(al_at(p, i), 47))):
        return xal_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
    else:
        pfx = al_sub(p, 0, i)
        if (al_num_eq(al_len(pfx), 0) or al_equal(pfx, ".") or al_equal(pfx, "..")):
            return xal_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
        else:
            lr = xa_try((lambda : sys_lstat(pfx)))
            st = (al_at(lr, 1) if (vecp(lr) and al_eq(al_at(lr, 0), sym("ok"))) else None)
            if ((not (st is None)) and al_num_eq((nth(2, st) & 61440), 40960)):
                return pfx
            else:
                return xal_out_symlink_hit_loop(p, al_wrap((i + 1)), n)

# Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
# local
# !caps: (!fs-ro !exec !try)
def xal_same_file_p(a: str, b: str) -> bool:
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

# Check whether `out-path` aliases any input path in `inputs`.
# local
# !caps: (!fs-ro !exec !try)
def xal_aliases_any_p(out_path: str, inputs) -> bool:
    if (inputs is None):
        return None
    elif (stringp(head(inputs)) and al_truthy(xal_same_file_p(out_path, head(inputs)))):
        return True
    else:
        return xal_aliases_any_p(out_path, tail(inputs))

# Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
# local
# !caps: (!fs-ro !exec !try)
def xal_validate_out_path(out_path, inputs):
    if (out_path is None):
        return None
    elif (al_num_eq(al_len(out_path), 0) or
        al_truthy(xal_path_bad_ctrl_p(out_path, 0, al_len(out_path)))):
        return ("invalid --out path: " + out_path)
    else:
        p = xal_strip_slashes(out_path, al_len(out_path))
        shit = xal_out_symlink_hit_loop(p, (1 if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 47)) else 0), al_len(p))
        if (not (shit is None)):
            return ("Security error: refusing symlinked --out path: " + shit)
        elif al_truthy(xal_aliases_any_p(out_path, inputs)):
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

# Extract path portion from `--source <path[:defs]>` entries for output alias checking (matching `xal-as-parse-source-spec`).
# local
def xal_source_paths(srcs, acc):
    if (srcs is None):
        return reverse(acc)
    else:
        s = head(srcs)
        n = al_len(s)
        c = xal_as_rfind_byte(s, al_wrap((n - 1)), 58)
        sl = xal_as_rfind_byte(s, al_wrap((n - 1)), 47)
        p = (al_sub(s, 0, c) if ((c > 0) and (c > sl)) else s)
        return xal_source_paths(tail(srcs), cons(p, cons(s, acc)))

# Write `text` to `out-path` after validating safety, returning nil on success or an error message string.
# local
# !caps: (!fs !fs-ro !exec !try)
def xal_safe_write_out(out_path: str, text: str, inputs):
    oerr = xal_validate_out_path(out_path, inputs)
    if (not (oerr is None)):
        return oerr
    else:
        wr = xa_try((lambda : write_file(out_path, text)))
        if (vecp(wr) and al_eq(al_at(wr, 0), sym("ok"))):
            return None
        else:
            return ("cannot write output file: " + out_path)

# Read `path` under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
# local
# !caps: (!fs-ro !try)
def xal_safe_read_file(path: str):
    rd = xa_try((lambda : read_file(path)))
    if (vecp(rd) and al_eq(al_at(rd, 0), sym("ok"))):
        return cons(True, al_at(rd, 1))
    else:
        return cons(None, ("cannot read file: " + path))

# Reads an Alien source file, extracts it to Lean 4, writes to `--out` or stdout, and optionally prints stats.
# !caps: (!io !fs !exec !try)
def xal_run_extract_file(opts: dict[str, Any]) -> int:
    in_path = al_map_get_or(opts, "file", None)
    out_path = al_map_get_or(opts, "out", None)
    oerr = (None if (in_path is None) else xal_validate_out_path(out_path, [in_path]))
    if (in_path is None):
        return xal_err("missing --file <in.aln> (or pass --self-test / --help)")
    elif (not al_truthy(xal_regular_file_p(in_path))):
        return xal_err(("input file not found: " + in_path))
    elif (not (oerr is None)):
        return xal_err(oerr)
    else:
        t0 = sys_time_ns()
        roots_s = al_map_get_or(opts, "roots", None)
        roots = (None if (roots_s is None) else xal_split_commas(roots_s, 0, 0, None))
        rd = xal_safe_read_file(in_path)
        if (head(rd) is None):
            return xal_err(tail(rd))
        else:
            src = tail(rd)
            pres = (cons(None, "--roots needs at least one name") if ((not (roots_s is None)) and (roots is None)) else (xal_parse_lisp_guarded(src) if (roots is None) else xal_parse_lisp_for_roots(src)))
            if (head(pres) is None):
                return xal_err(("parse error in " + in_path + ": " + tail(pres)))
            else:
                mod_name = al_map_get_or(opts, "module", "AlienExtracted")
                want_stats = al_map_get_or(opts, "stats", None)
                if (not al_truthy(xal_as_valid_lean_mod_p(mod_name))):
                    return xal_err(("invalid Lean --module name: " + mod_name))
                else:
                    ok, res, dcnt, lcnt = xal_translate_program_roots(
    xal_t18c_lean_erase_forms(tail(pres), None),
    mod_name,
    (sym("open") if al_truthy(opts.get("import-prelude")) else None),
    roots
)
                    if (ok is None):
                        return xal_err(res)
                    else:
                        ms = xal_ms_since(t0)
                        st_line = xal_format_stats(dcnt, True, lcnt, ms)
                        if (not (out_path is None)):
                            werr = xal_safe_write_out(out_path, res, [in_path])
                            if (not (werr is None)):
                                return xal_err(werr)
                            else:
                                if al_truthy(want_stats):
                                    print(st_line)
                                return 0
                        else:
                            xal_write_stdout(res)
                            if al_truthy(want_stats):
                                xal_write_stderr((st_line + "\n"))
                            return 0

# Emits the standalone shared AlienPrelude.lean module to `--out` or stdout.
# local
# !caps: (!io !fs !exec !try)
def xal_run_emit_prelude(opts: dict[str, Any]) -> int:
    out_path = al_map_get_or(opts, "out", None)
    res = xal_emit_prelude_standalone()
    if (not (out_path is None)):
        werr = xal_safe_write_out(out_path, res, None)
        if (not (werr is None)):
            return xal_err(werr)
        else:
            return 0
    else:
        xal_write_stdout(res)
        return 0

# Exported `alien-lean` CLI entrypoint dispatching `--help`, `--self-test`, `--alien-s`, `--emit-prelude`, and file extraction.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main():
    argv = sys_argv()
    args = (None if (argv is None) else tail(argv))
    if (args is None):
        return xal_err("no arguments given (use --help for usage)")
    else:
        pres = xal_parse_args_loop(args, xal_default_opts())
        if (head(pres) is None):
            if pairp(tail(pres)):
                return xal_err_code(head(tail(pres)), tail(tail(pres)))
            else:
                return xal_err(tail(pres))
        else:
            opts = tail(pres)
            if al_truthy(opts.get("help")):
                return xal_print_help()
            elif al_truthy(opts.get("self-test")):
                serr = xal_check_self_test_conflicts(opts)
                if (not (serr is None)):
                    return xal_err(serr)
                else:
                    return xal_run_self_test(opts)
            elif al_truthy(opts.get("alien-s")):
                return xal_run_alien_s(opts)
            else:
                bad = xal_check_no_alien_s_flags(opts)
                if (not (bad is None)):
                    return xal_err(bad)
                elif al_truthy(opts.get("emit-prelude")):
                    return xal_run_emit_prelude(opts)
                else:
                    return xal_run_extract_file(opts)

