# [Alien pure view (python) | 171 fns, 0 structs | 38 effectful]
# effects: sys-exec=9, io=2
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Discovered pure test-assertion macros (via alien-fmt --discover-macros)
# Invoke a compiled binary's `--call` entrypoint and assert exact trimmed stdout.
# macro
def xat_call_ok(bin, fn, exp, msg):
    return [sym("xat-expect-ok-exact"), [sym("list"), bin, "--call", fn], exp, msg]

# Invoke a command with two leading flags plus `--call` and assert exact trimmed stdout.
# macro
def xat_cmd_call_ok(bin, arg1, arg2, fn, exp, msg):
    return [sym("xat-expect-ok-exact"), [sym("list"), bin, arg1, arg2, "--call", fn], exp, msg]

# Expand a table of subprocess assertions into one eager `xat-first-err` chain: `(:ok argv toks label)`, `(:fail ...)`,
# `(:fail-out ...)` and `(:exact argv exp label)` rows splice into `(list ...)`, `(:lean ref row)` skips row without
# lean (logged under the row label), and any other form passes through unchanged.
# macro
def xat_checks(*rows):
    call = (lambda fn, r, toks: [fn, cons(sym("list"), nth(1, r)), toks, nth(3, r)])
    toks = (lambda r: (None if (nth(2, r) is None) else cons(sym("list"), nth(2, r))))
    conv = (lambda r: (
        lambda k:
            (call(sym("xat-expect-ok-tokens"), r, toks(r)) if al_eq(k, sym(":ok")) else (call(sym("xat-expect-fail-tokens"), r, toks(r)) if al_eq(k, sym(":fail")) else (call(sym("xat-expect-fail-stdout-tokens"), r, toks(r)) if al_eq(k, sym(":fail-out")) else (call(sym("xat-expect-ok-exact"), r, nth(2, r)) if al_eq(k, sym(":exact")) else r))))
    )((head(r) if pairp(r) else None)))
    lean = (lambda r: (
        [sym("if"), [sym("xat-lean-skip"), nth(3, nth(2, r)), nth(1, r)], None, conv(nth(2, r))]
        if (pairp(r) and al_eq(head(r), sym(":lean")))
        else conv(r)
    ))
    go = (lambda self, xs, acc: (reverse(acc) if (xs is None) else self(self, tail(xs), cons(lean(head(xs)), acc))))
    return [sym("xat-first-err"), cons(sym("list"), go(go, rows, None))]

# Bind a `(values ok out ...)` check result and short-circuit to the `out` diagnostic unless `ok`, else evaluate body.
# macro
def xat_bind_ok(vars, call, body):
    return [sym("bind"), vars, call, [sym("if"), [sym("null"), head(vars)], head(tail(vars)), body]]

# Bind a `(values err ...)` result and short-circuit to `err` when it is non-nil, else evaluate body.
# macro
def xat_bind_err(vars, call, body):
    return [sym("bind"), vars, call, [sym("if"), [sym("not"), [sym("null"), head(vars)]], head(vars), body]]

# Print a phase `[PASS]` banner with the milliseconds elapsed since `t0` and return nil to end an error chain.
# !caps: !io
def xat_pass(t0, name, msg):
    print(("  [PASS] " + name + " (" + str(xat_ms_since(t0)) + " ms): " + msg))
    return None

# Write fixture text to a file under a scratch directory and return its path, so one binding names and populates it.
# !caps: !fs
def xat_put_file(dir, name, text):
    p = xat_path_join(dir, name)
    write_file(p, text)
    return p

# Test whether a substring appears anywhere inside a target string.
def xat_contains(hay, needle):
    return al_bool((string_find(hay, needle, 0) >= 0))

# Test whether a string begins with a given prefix.
def xat_startswith(s, pfx):
    return string_eq_at(s, 0, pfx)

# Test whether a string ends with a given suffix.
def xat_endswith(s, sfx):
    ls = al_len(s)
    lf = al_len(sfx)
    if (ls < lf):
        return None
    else:
        return string_eq_at(s, al_wrap((ls - lf)), sfx)

# Classify ASCII whitespace byte codes (space, tab, LF, CR).
def xat_is_ws_cc(cc):
    return (
        al_bool(al_num_eq(cc, 32)) or
        (al_bool(al_num_eq(cc, 9)) or (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13))))
    )

# Scan backward past trailing LF/CR bytes to normalize subprocess output.
def xat_rstrip_nl_loop(s, end):
    if (end <= 0):
        return ""
    else:
        cc = al_at(s, al_wrap((end - 1)))
        if (al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            return xat_rstrip_nl_loop(s, al_wrap((end - 1)))
        else:
            return al_sub(s, 0, end)

# Strip trailing newline and carriage-return characters from command output.
def xat_rstrip_nl(s):
    return xat_rstrip_nl_loop(s, al_len(s))

# Advance past leading ASCII whitespace to find the first non-blank byte offset.
def xat_trim_left(s, idx, n):
    if (idx >= n):
        return n
    elif al_truthy(xat_is_ws_cc(al_at(s, idx))):
        return xat_trim_left(s, al_wrap((idx + 1)), n)
    else:
        return idx

# Retreat past trailing ASCII whitespace to find the end of trimmed text.
def xat_trim_right(s, end, lo):
    if (end <= lo):
        return lo
    elif al_truthy(xat_is_ws_cc(al_at(s, al_wrap((end - 1))))):
        return xat_trim_right(s, al_wrap((end - 1)), lo)
    else:
        return end

# Remove leading and trailing ASCII whitespace for exact output comparisons.
def xat_trim(s):
    n = al_len(s)
    lo = xat_trim_left(s, 0, n)
    hi = xat_trim_right(s, n, lo)
    if (lo >= hi):
        return ""
    else:
        return al_sub(s, lo, hi)

# Scan backward for the final `/` separator in a filesystem path.
def xat_last_slash_loop(s, idx):
    if (idx < 0):
        return -1
    elif al_num_eq(al_at(s, idx), 47):
        return idx
    else:
        return xat_last_slash_loop(s, al_wrap((idx - 1)))

# Drop redundant trailing `/` characters from a non-root directory path.
def xat_strip_trailing_slash(s, end):
    if ((end > 1) and al_num_eq(al_at(s, al_wrap((end - 1))), 47)):
        return xat_strip_trailing_slash(s, al_wrap((end - 1)))
    else:
        return end

# Compute a path's parent directory (returning `..` when relative without a slash).
def xat_dirname(path):
    end = xat_strip_trailing_slash(path, al_len(path))
    idx = xat_last_slash_loop(path, al_wrap((end - 1)))
    if (idx < 0):
        return ".."
    elif al_num_eq(idx, 0):
        return "/"
    else:
        return al_sub(path, 0, idx)

# Join a directory prefix and child name with a single `/` separator.
def xat_path_join(dir, name):
    n = al_len(dir)
    if al_num_eq(n, 0):
        return name
    elif al_num_eq(al_at(dir, al_wrap((n - 1))), 47):
        return (dir + name)
    else:
        return (dir + "/" + name)

# Advance past contiguous ASCII decimal digits when parsing telemetry counters.
def xat_scan_digits_end(s, idx, n):
    if (idx >= n):
        return idx
    else:
        cc = al_at(s, idx)
        if ((cc >= 48) and (cc <= 57)):
            return xat_scan_digits_end(s, al_wrap((idx + 1)), n)
        else:
            return idx

# Extract the non-negative decimal integer immediately following a marker (e.g., `GC_COLLECTIONS=`), or -1.
def xat_extract_int_after(s, marker):
    pos = string_find(s, marker, 0)
    if (pos < 0):
        return -1
    else:
        st = al_wrap((pos + al_len(marker)))
        en = xat_scan_digits_end(s, st, al_len(s))
        if (en <= st):
            return -1
        else:
            return al_int(al_sub(s, st, en))

# Scan backward from the end of trimmed text to locate the start of its last line.
def xat_last_line_loop(s, idx):
    if (idx < 0):
        return 0
    elif al_num_eq(al_at(s, idx), 10):
        return al_wrap((idx + 1))
    else:
        return xat_last_line_loop(s, al_wrap((idx - 1)))

# Extract the final non-empty trimmed line of CLI stdout for result assertions.
def xat_last_nonempty_line(s):
    tr = xat_trim(s)
    n = al_len(tr)
    if al_num_eq(n, 0):
        return ""
    else:
        st = xat_last_line_loop(tr, al_wrap((n - 1)))
        return xat_trim(al_sub(tr, st, n))

# Tail-recursive list length counter avoiding stack overflow and improper-list crashes on large form lists.
def xat_list_len_loop(xs, acc):
    if pairp(xs):
        return xat_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return acc

# Compute proper list length for arity and count checks.
def xat_list_len(xs):
    return xat_list_len_loop(xs, 0)

# Prepend reversed elements onto a tail list in O(n) time.
def xat_rev_prepend(xs, tail_2):
    if (xs is None):
        return tail_2
    else:
        return xat_rev_prepend(tail(xs), cons(head(xs), tail_2))

# Concatenate two lists tail-recursively without deep call stacks.
def xat_append_list(a, b):
    return xat_rev_prepend(reverse(a), b)

# Compute non-negative elapsed milliseconds since a `sys-time-ns` timestamp.
# !caps: !io
def xat_ms_since(t0):
    dt = (sys_time_ns() - t0)
    if (dt < 0):
        return 0
    else:
        return al_div(dt, 1000000)

# Truncate long diagnostic strings so failure messages stay concise.
def xat_trunc(s, maxn):
    if (al_len(s) <= maxn):
        return s
    else:
        return al_sub(s, 0, maxn)

# Generate space-separated `pfx0 pfx1 ...` parameter names for stress tests (e.g., 130-arg calls).
def xat_gen_prefixed_loop(pfx, cur, lim, acc):
    if (cur >= lim):
        return string_join(reverse(acc), " ")
    else:
        return xat_gen_prefixed_loop(pfx, al_wrap((cur + 1)), lim, cons((pfx + str(cur)), acc))

# Generate space-separated integer literals `cur..lim` for generated call sites.
def xat_gen_range_loop(cur, lim, acc):
    if (cur > lim):
        return string_join(reverse(acc), " ")
    else:
        return xat_gen_range_loop(al_wrap((cur + 1)), lim, cons(str(cur), acc))

# Verify every required substring appears in output, returning a diagnostic for the first missing token.
def xat_check_all_tokens(s, toks):
    if (toks is None):
        return None
    elif al_truthy(xat_contains(s, head(toks))):
        return xat_check_all_tokens(s, tail(toks))
    else:
        return ("missing token: " + head(toks))

# Insert a list of string keys into a HAMT map as a membership set.
def xat_map_put_list(m, xs):
    if (xs is None):
        return m
    else:
        return xat_map_put_list(map_put(m, head(xs), True), tail(xs))

# Check whether a filesystem path exists via `sys-stat`.
# !caps: !fs-ro
def xat_stat_exists(path):
    return al_bool((not (sys_stat(path) is None)))

# Probe standard system directories for an executable regular file matching a bare tool name.
# !caps: !fs-ro
def xat_which_loop(name, dirs):
    if (dirs is None):
        return ""
    else:
        p = (head(dirs) + "/" + name)
        st = sys_stat(p)
        if ((not (st is None)) and (not al_truthy(nth(3, st))) and (not al_num_eq((nth(2, st) & 73), 0))):
            return p
        else:
            return xat_which_loop(name, tail(dirs))

# Safely probe `$HOME/.local/bin` for an optional tool only when owned by uid and not group/world-writable.
# !caps: !exec
def xat_which_local(name):
    sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", name], "")
    if al_num_eq(head(ex), 0):
        return head(tail(ex))
    else:
        return ""

# Resolve an optional host tool's absolute path in system dirs or safe `$HOME/.local/bin`, else `""`.
# !caps: (!fs-ro !exec)
def xat_which(name):
    p = xat_which_loop(name, ["/usr/bin", "/bin", "/usr/local/bin"])
    if al_equal(p, ""):
        return xat_which_local(name)
    else:
        return p

# Recover the active `xa_self_test.*` scratch root from any temporary file path for skip logging.
def xat_td_of(path):
    pos = string_find(path, "xa_self_test.", 0)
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

# Print a `[SKIP]` notice for a missing optional tool and record it in `skips.log` so it is never counted as PASS.
# !caps: (!io !fs)
def xat_skip(tool, label, ref_path):
    td = xat_td_of(ref_path)
    print(("  [SKIP] " + label + ("" if al_equal(tool, "=") else (": " + tool + " not found"))))
    if al_equal(td, ""):
        None
    else:
        lp = (td + "/skips.log")
        old = (read_file(lp) if al_truthy(xat_stat_exists(lp)) else "")
        write_file(lp, (old + tool + "|" + label + "\n"))
    return None

# Read the accumulated `skips.log` entries from a phase's temp directory.
# !caps: !fs
def xat_read_skips(td):
    lp = (td + "/skips.log")
    if al_truthy(xat_stat_exists(lp)):
        return read_file(lp)
    else:
        return ""

# Count newline-delimited entries in a string (used to tally logged skips).
def xat_count_lines_loop(s, idx, n, acc):
    if (idx >= n):
        return acc
    else:
        return xat_count_lines_loop(s, al_wrap((idx + 1)), n, (al_wrap((acc + 1)) if al_num_eq(al_at(s, idx), 10) else acc))

# Locate an executable `lean` binary in safe user install directories or PATH for `--verify` checks.
# !caps: !exec
def xat_lean_path():
    sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac"
    ex = sys_exec(["/bin/sh", "-c", sh_cmd], "")
    return xat_trim(head(tail(ex)))

# Returns t (after printing/logging a [SKIP]) when lean is missing, nil when present.
# !caps: (!io !fs !exec)
def xat_lean_skip(label, ref_path):
    if al_truthy(xat_has_lean_p()):
        return None
    else:
        xat_skip("lean", label, ref_path)
        return True

# Print the resolved path or `MISSING` status for one optional host dependency.
# !caps: (!io !fs-ro !exec)
def xat_preflight_line(name):
    p = xat_which(name)
    return print(("  " + name + ": " + ("MISSING (dependent checks will [SKIP])" if al_equal(p, "") else p)))

# Iterate over the optional host toolchain list and print each preflight line.
# !caps: (!io !fs-ro !exec)
def xat_preflight_loop(names):
    if (names is None):
        return None
    else:
        xat_preflight_line(head(names))
        return xat_preflight_loop(tail(names))

# Run the startup dependency preflight banner reporting which optional host tools are present.
# !caps: (!io !fs-ro !exec)
def xat_preflight():
    print("--- dependency preflight (kernel-only core; these tools are optional) ---")
    xat_preflight_loop(["as", "ld", "objdump", "ldd", "python3", "node", "gcc"])
    lp = xat_lean_path()
    print(("  lean: " + ("MISSING (dependent checks will [SKIP])" if al_equal(lp, "") else lp)))
    return print("--- end preflight ---")

# Execute a subprocess and return `(t stdout stderr)` on rc=0 or `(nil diagnostic stdout)` on failure.
# !caps: !exec
def xat_exec_check(argv, stdin_str, label):
    res = sys_exec(argv, stdin_str)
    rc = head(res)
    out = head(tail(res))
    err = nth(2, res)
    if al_num_eq(rc, 0):
        return (True, out, err)
    else:
        return (None, (label + " exited rc=" + str(rc) + " stdout=" + xat_trunc(out, 200) + " stderr=" + xat_trunc(err, 200)), out)

# Assert via `ldd` (or `[SKIP]` if absent) that an emitted ELF binary is fully static with zero libc links.
# !caps: (!io !fs !exec)
def xat_check_ldd_static(bin, label):
    ldd = xat_which("ldd")
    if al_equal(ldd, ""):
        return xat_skip("ldd", (label + " ldd static check"), bin)
    else:
        res = sys_exec([ldd, bin], "")
        comb = string_downcase((head(tail(res)) + nth(2, res)))
        if al_truthy(xat_contains(comb, "not a dynamic executable")):
            return None
        else:
            return (label + " ldd not static: " + xat_trunc(comb, 200))

# objdump output sanity: a present-but-silent/garbage objdump is a FAILURE, never a pass.
# Instruction lines look like "  401000:\t48 89 e5 \tmov ..."; require >= xat-min-objdump-insns of them.
# Minimum disassembled instruction lines required to reject silent or broken `objdump` stubs.
def xat_min_objdump_insns():
    return 4

# Count `objdump` instruction lines (marked by `:\t`) to confirm real disassembly occurred.
def xat_count_insn_lines_loop(s, pos, acc):
    i = string_find(s, ":\t", pos)
    if (i < 0):
        return acc
    else:
        return xat_count_insn_lines_loop(s, al_wrap((i + 2)), al_wrap((acc + 1)))

# "" when the disassembly looks sane, else the failure reason.
def xat_objdump_verdict(out, label):
    if al_truthy(xat_contains(out, "(bad)")):
        return (label + " objdump found (bad) opcode")
    elif (xat_count_insn_lines_loop(out, 0, 0) < xat_min_objdump_insns()):
        return (label + " objdump produced no usable disassembly (" + str(xat_count_insn_lines_loop(out, 0, 0)) + " instruction lines, expected >= " + str(xat_min_objdump_insns()) + "); tool present but unusable")
    else:
        return ""

# Phase 0 self-check of the verdict logic (stands in for a silent/garbage stub objdump).
def xat_objdump_selfcheck():
    good = "x:\n  401000:\t48 89 e5\tmov %rsp,%rbp\n  401003:\t90\tnop\n  401004:\t90\tnop\n  401005:\tc3\tret\n"
    if al_equal(xat_objdump_verdict("", "stub"), ""):
        return "objdump verdict accepted EMPTY output"
    elif al_equal(xat_objdump_verdict("Disassembly of section .text:\n", "stub"), ""):
        return "objdump verdict accepted header-only output"
    elif al_equal(xat_objdump_verdict((good + "  401006:\t(bad)\n"), "stub"), ""):
        return "objdump verdict accepted (bad) opcode"
    elif (not al_equal(xat_objdump_verdict(good, "stub"), "")):
        return "objdump verdict rejected plausible disassembly"
    else:
        return None

# Honest PASS-line text: "objdump=0 bad" only when objdump actually ran.
# !caps: (!fs-ro !exec)
def xat_objdump_note():
    if al_equal(xat_which("objdump"), ""):
        return "objdump=SKIPPED"
    else:
        return "objdump=0 bad"

# Disassemble a GAS-built binary with `objdump -d` and verify zero `(bad)` opcodes (or `[SKIP]` if missing).
# !caps: (!io !fs !exec)
def xat_check_objdump_gas(bin, label):
    od = xat_which("objdump")
    if al_equal(od, ""):
        return xat_skip("objdump", (label + " objdump -d"), bin)
    else:
        ok, out, err = xat_exec_check([od, "-d", bin], "", (label + " objdump -d"))
        v = xat_objdump_verdict(out, (label + " -d"))
        if (ok is None):
            return out
        elif al_equal(v, ""):
            return None
        else:
            return v

# Disassemble a direct-emitted ELF binary via `objdump` if installed, else log `[SKIP]`.
# !caps: (!io !fs !exec)
def xat_check_objdump_elf(bin, label):
    od = xat_which("objdump")
    if al_equal(od, ""):
        return xat_skip("objdump", (label + " objdump ELF disassembly"), bin)
    else:
        return xat_check_objdump_elf_run(od, bin, label)

# Read `p_filesz` from the ELF header and disassemble its `.text` slice as raw x86-64 Intel code.
# !caps: (!fs-ro !exec)
def xat_check_objdump_elf_run(od, bin, label):
    raw = read_file(bin)
    n = al_len(raw)
    if (n < 176):
        return (label + " ELF too small: " + str(n))
    else:
        p_filesz = bytes_u64_at(raw, 96)
        stop_arg = ("--stop-address=" + str(p_filesz))
        ok, out, err = xat_exec_check([od, "-D", "-b", "binary", "-m", "i386:x86-64", "-M", "intel", "--start-address=176", stop_arg, bin], "", (label + " objdump binary"))
        v = xat_objdump_verdict(out, label)
        if (ok is None):
            return out
        elif al_equal(v, ""):
            return None
        else:
            return v

# Invoke the native Alien compiler to compile a `.aln` source file into a standalone ELF64 binary.
# !caps: !exec
def xat_compile_elf(comp, entry, src_path, out_bin, label):
    ok, out, err = xat_exec_check([comp, "--call", entry, "--aln-file-arg", src_path, "--out-elf", out_bin], "", label)
    if al_truthy(ok):
        return None
    else:
        return out

# Verify every byte of a daemon socket path is >= 0x20 so control characters cannot corrupt shell or RPC framing.
def xat_dm_path_safe_loop(s, i, n):
    if (i >= n):
        return True
    elif (al_at(s, i) < 32):
        return None
    else:
        return xat_dm_path_safe_loop(s, al_wrap((i + 1)), n)

# Check that a socket path is a non-empty string free of ASCII control bytes before launching a compiler daemon.
def xat_dm_path_safe_p(s):
    return ((xat_dm_path_safe_loop(s, 0, al_len(s)) if (al_len(s) > 0) else None) if stringp(s) else None)

# Escape `"` and `\` bytes in a string in linear slices for S-expression daemon RPC requests.
def xat_dm_escape_loop(s, i, n, seg, acc):
    if (i >= n):
        acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return bytes_concat(reverse(acc2))
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 34) or al_num_eq(c, 92)):
            acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
            return xat_dm_escape_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(("\\\"" if al_num_eq(c, 34) else "\\\\"), acc2))
        else:
            return xat_dm_escape_loop(s, al_wrap((i + 1)), n, seg, acc)

# Escape quotes and backslashes in a path or argument for transmission over the compiler daemon line protocol.
def xat_dm_escape(s):
    return xat_dm_escape_loop(s, 0, al_len(s), 0, None)

# Resolve a potentially relative path against the daemon's recorded working directory `cwd`.
def xat_dm_abs(p, cwd):
    if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 47)):
        return p
    else:
        return xat_path_join(cwd, p)

# Send one bounded RPC request over a Unix domain socket and read back a single response line within `timeout-ms`.
# !caps: !net
def xat_dm_rpc(sock, req, timeout_ms):
    fd = unix_connect(sock)
    if (fd is None):
        return None
    else:
        wok = unix_write_bounded(fd, req, 5000)
        line = (unix_read_line_bounded(fd, 65535, timeout_ms) if al_truthy(wok) else None)
        _cl = unix_close(fd)
        return line

# Gracefully terminate a compiler daemon process (`SIGTERM`, wait up to 500ms, then `SIGKILL`) and unlink its socket and PID files.
# !caps: (!fs !exec)
def xat_dm_kill_pid(pid, sock, pidf):
    if (stringp(pid) and (al_len(pid) > 0)):
        sys_exec(
            [
                "/bin/sh",
                "-c",
                "kill -TERM \"$1\" 2>/dev/null || true; i=0; while kill -0 \"$1\" 2>/dev/null && [ \"$i\" -lt 25 ]; do sleep 0.02; i=$((i+1)); done; kill -0 \"$1\" 2>/dev/null && kill -KILL \"$1\" 2>/dev/null || true",
                "_",
                pid
            ],
            ""
        )
    if (stringp(sock) and (al_len(sock) > 0) and al_truthy(xat_stat_exists(sock))):
        sys_unlink(sock)
    if (stringp(pidf) and (al_len(pidf) > 0) and al_truthy(xat_stat_exists(pidf))):
        sys_unlink(pidf)
    return None

# Spawn a persistent `xa-unix-daemon-serve-air` compiler daemon in `td`, wait for its Unix socket, verify `(ping)` -> `PONG`, and return its handle vector.
# !caps: (!fs !net !exec)
def xat_dm_start(comp, td, tag):
    sock = xat_path_join(td, ("dm_" + tag + ".sock"))
    pidf = xat_path_join(td, ("dm_" + tag + ".pid"))
    if ((al_len(sock) > 100) or (not al_truthy(xat_dm_path_safe_p(sock)))):
        return None
    else:
        sh_cmd = "set -eu; c=$(readlink -f -- \"$1\" 2>/dev/null || printf '%s' \"$1\"); fp=$(stat -Lc '%d:%i:%s:%Y' -- \"$c\" 2>/dev/null); cwd=$(pwd -P); \"$c\" --call xa-unix-daemon-serve-air --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; printf '%s\\n' \"$pid\" > \"$3\"; i=0; while [ ! -S \"$2\" ] && [ \"$i\" -lt 200 ]; do kill -0 \"$pid\" 2>/dev/null || { rm -f -- \"$3\"; exit 1; }; sleep 0.01; i=$((i+1)); done; if [ ! -S \"$2\" ]; then kill -TERM \"$pid\" 2>/dev/null || true; sleep 0.05; kill -KILL \"$pid\" 2>/dev/null || true; rm -f -- \"$2\" \"$3\"; exit 1; fi; printf '%s\\n%s\\n%s\\n' \"$pid\" \"$fp\" \"$cwd\""
        ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", comp, sock, pidf], "")
        if (not al_num_eq(head(ex), 0)):
            return None
        else:
            lines = xat_split_lines_loop(head(tail(ex)), 0, al_len(head(tail(ex))), None)
            pid = (xat_trim(nth(0, lines)) if pairp(lines) else "")
            fp = (xat_trim(nth(1, lines)) if (pairp(lines) and pairp(tail(lines))) else "")
            cwd = (
                xat_trim(nth(2, lines))
                if (pairp(lines) and pairp(tail(lines)) and pairp(tail(tail(lines))))
                else ""
            )
            if (al_equal(pid, "") or al_equal(fp, "") or al_equal(cwd, "")):
                xat_dm_kill_pid(pid, sock, pidf)
                return None
            else:
                pong = xat_dm_rpc(sock, "(ping)\n", 5000)
                if (stringp(pong) and al_equal(xat_trim(pong), "PONG")):
                    return [sock, pid, fp, cwd, pidf]
                else:
                    xat_dm_kill_pid(pid, sock, pidf)
                    return None

# Shut down a compiler daemon cleanly via `(quit)` and remove its socket/PID files, falling back to `xat-dm-kill-pid` on failure.
# !caps: (!fs !net !exec)
def xat_dm_stop(dm):
    if (dm is None):
        return None
    else:
        sock = al_at(dm, 0)
        pid = al_at(dm, 1)
        pidf = al_at(dm, 4)
        bye = xat_dm_rpc(sock, "(quit)\n", 2000)
        if (stringp(bye) and al_equal(xat_trim(bye), "BYE")):
            if al_truthy(xat_stat_exists(sock)):
                sys_unlink(sock)
            if al_truthy(xat_stat_exists(pidf)):
                sys_unlink(pidf)
            return None
        else:
            return xat_dm_kill_pid(pid, sock, pidf)

# Sweep and kill any orphaned compiler daemon PIDs recorded in `dm_*.pid` files under `td` during suite teardown.
# !caps: !exec
def xat_dm_kill_leftovers(td):
    sys_exec(
        [
            "/bin/sh",
            "-c",
            "pids=''; for f in \"$1\"/dm_*.pid \"$1\"/c_*/dm_*.pid; do [ -f \"$f\" ] || continue; p=$(cat -- \"$f\" 2>/dev/null || true); case \"$p\" in ''|*[!0-9]*) ;; *) kill -TERM \"$p\" 2>/dev/null || true; pids=\"$pids $p\" ;; esac; rm -f -- \"$f\"; done; if [ -n \"$pids\" ]; then i=0; while [ \"$i\" -lt 25 ]; do alive=0; for p in $pids; do kill -0 \"$p\" 2>/dev/null && alive=1; done; [ \"$alive\" = 0 ] && break; sleep 0.02; i=$((i+1)); done; for p in $pids; do kill -0 \"$p\" 2>/dev/null && kill -KILL \"$p\" 2>/dev/null || true; done; fi",
            "_",
            td
        ],
        ""
    )
    return None

# Invoke a standalone cold compiler subprocess (`-O1` packed or `-O2`) to compile `lp` to ELF `bp`, returning `(values ok combined-output)`.
# !caps: !exec
def xat_dm_cold_compile(comp, lp, bp, o2):
    entry = ("xa-compile-air-m4b-elf-o2" if al_truthy(o2) else "xa-compile-air-m4b-elf-packed")
    r = sys_exec([comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp], "")
    return (al_bool(al_num_eq(head(r), 0)), (head(tail(r)) + nth(2, r)))

# Compile via warm daemon if live; returns (values ok msg dm-still-healthy).
# On transport failure / 60s timeout, immediately stops the wedged daemon and returns dm-healthy=nil
# so callers drop it and avoid cascading 60s stalls.
# !caps: (!fs !net !exec)
def xat_dm_compile_ex(dm, comp, lp, bp, o2):
    if (dm is None):
        ok, msg = xat_dm_cold_compile(comp, lp, bp, o2)
        return (ok, msg, None)
    else:
        sock = al_at(dm, 0)
        fp = al_at(dm, 2)
        cwd = al_at(dm, 3)
        alp = xat_dm_abs(lp, cwd)
        abp = xat_dm_abs(bp, cwd)
        if (not (al_truthy(xat_dm_path_safe_p(alp)) and
            al_truthy(xat_dm_path_safe_p(abp)) and
            al_truthy(xat_dm_path_safe_p(cwd)))):
            ok, msg = xat_dm_cold_compile(comp, lp, bp, o2)
            return (ok, msg, True)
        else:
            req = ("(compile-v2 \"" + xat_dm_escape(alp) + "\" \"" + xat_dm_escape(abp) + "\" nil t t " + ("t" if al_truthy(o2) else "nil") + " nil nil nil nil \"" + fp + "\" \"" + xat_dm_escape(cwd) + "\")\n")
            reply = xat_dm_rpc(sock, req, 60000)
            if (stringp(reply) and al_truthy(xat_startswith(reply, "OK "))):
                return (True, al_sub(reply, 3, al_len(reply)), True)
            elif (stringp(reply) and al_truthy(xat_startswith(reply, "ERR "))):
                return (None, al_sub(reply, 4, al_len(reply)), True)
            else:
                xat_dm_stop(dm)
                ok, msg = xat_dm_cold_compile(comp, lp, bp, o2)
                return (ok, msg, None)

# Compile `lp` to ELF `bp` through the daemon when available (falling back to cold compile) and return `(values ok message)`.
# !caps: (!fs !net !exec)
def xat_dm_compile(dm, comp, lp, bp, o2):
    ok, msg, _h = xat_dm_compile_ex(dm, comp, lp, bp, o2)
    return (ok, msg)

# Compile `lp` to ELF `bp` and return `nil` on success or a labeled truncated error string on failure.
# !caps: (!fs !net !exec)
def xat_dm_compile_elf(dm, comp, lp, bp, o2, label):
    ok, out = xat_dm_compile(dm, comp, lp, bp, o2)
    if al_truthy(ok):
        return None
    else:
        return (label + " failed: " + xat_trunc(out, 240))

# Assert that compiling `lp` fails with all expected error substrings, re-verifying against a cold compile if daemon error formatting stripped a prefix.
# !caps: (!fs !net !exec)
def xat_dm_expect_fail_tokens(dm, comp, lp, bp, o2, toks, label):
    ok, comb, _h = xat_dm_compile_ex(dm, comp, lp, bp, o2)
    if al_truthy(ok):
        return (label + " expected non-zero rc, got 0 (out=" + xat_trunc(comb, 180) + ")")
    else:
        miss = xat_check_all_tokens(comb, toks)
        if (miss is None):
            return None
        elif (dm is None):
            return (label + " " + miss + " in: " + xat_trunc(comb, 200))
        else:
            ok2, comb2 = xat_dm_cold_compile(comp, lp, bp, o2)
            if al_truthy(ok2):
                return (label + " expected non-zero rc, got 0 (out=" + xat_trunc(comb2, 180) + ")")
            else:
                miss2 = xat_check_all_tokens(comb2, toks)
                if (miss2 is None):
                    return None
                else:
                    return (label + " " + miss2 + " in: " + xat_trunc(comb2, 200))

# Unlink a non-empty file path only if it currently exists on disk.
# !caps: !fs
def xat_safe_unlink(path):
    if (stringp(path) and (al_len(path) > 0) and al_truthy(xat_stat_exists(path))):
        return sys_unlink(path)
    else:
        return None

# Check whether both optional GNU `as` and `ld` tools are installed for GAS-backend parity checks.
# !caps: (!fs-ro !exec)
def xat_gas_available():
    return (al_bool((not al_equal(xat_which("as"), ""))) and al_bool((not al_equal(xat_which("ld"), ""))))

# Cross-check compiled output against the reference `alien-eval` interpreter when present.
# !caps: (!fs-ro !exec)
def xat_oracle_check(eval_bin, src_path, fn, args_str, got, label):
    if (al_equal(eval_bin, "") or (xat_stat_exists(eval_bin) is None)):
        return None
    else:
        argv = (
            [eval_bin, "--eval-file", src_path, "--call", fn]
            if al_equal(args_str, "")
            else [eval_bin, "--eval-file", src_path, "--call", fn, "--args", args_str]
        )
        res = sys_exec(argv, "")
        rc = head(res)
        out = xat_rstrip_nl(head(tail(res)))
        err = nth(2, res)
        if (not al_num_eq(rc, 0)):
            return (label + " eval-oracle rc=" + str(rc) + " err=" + xat_trunc(err, 200))
        elif al_equal(out, got):
            return None
        else:
            return (label + " eval-oracle mismatch got=" + xat_trunc(got, 160) + " oracle=" + xat_trunc(out, 160))

# Return the first non-nil error string from a list of check outcomes, or nil if all passed.
def xat_first_err(errs):
    if (errs is None):
        return None
    elif (head(errs) is None):
        return xat_first_err(tail(errs))
    else:
        return head(errs)

# Return the canonical compiler module concatenation order for assembling `src/xa_compiler_all.aln`.
def xat_compiler_modules():
    return [
        "xa_ir_asm",
        "xa_ir_asm_enc",
        "xa_obj_elf",
        "xa_obj_macho",
        "xa_obj_coff",
        "xa_obj_wasm",
        "xa_stdlib",
        "xa_stdlib_embed",
        "xa_air",
        "xa_air_fmt",
        "xa_air_verify",
        "xa_air_verify_term",
        "xa_air_selftest",
        "xa_air_lower",
        "xa_air_lower_plan",
        "xa_air_lower_expr",
        "xa_air_lower_mod",
        "xa_air_lower_dual",
        "xa_air_lower_h2l",
        "xa_air_lower_h2l_ops",
        "xa_air_lower_h2l_flow",
        "xa_air_lower_tvec",
        "xa_ffi_abi",
        "xa_air_rt",
        "xa_air_rt_expand",
        "xa_air_rt_core",
        "xa_air_rt_core_str",
        "xa_air_rt_link",
        "xa_air_rt_link_b",
        "xa_air_rt_pal",
        "xa_air_rt_pal_ffi",
        "xa_air_rt_pal_lib",
        "xa_air_rt_pal_win",
        "xa_air_rt_w1_num",
        "xa_air_rt_w1_num_big",
        "xa_air_rt_w1_data",
        "xa_air_rt_w1_data_hamt_a",
        "xa_air_rt_w1_data_hamt_b",
        "xa_air_rt_w1_data_str",
        "xa_air_rt_w1_data_pvec",
        "xa_air_rt_w1_data_bytes",
        "xa_air_rt_w1_data_poly",
        "xa_air_rt_w1_data_aead",
        "xa_air_rt_w1_data_blake2b",
        "xa_air_rt_w1_data_sha1",
        "xa_air_rt_w1_data_hmac",
        "xa_air_rt_w1_data_modexp",
        "xa_air_rt_w1_data_siv",
        "xa_air_rt_w1_sys",
        "xa_air_rt_w1_sys_gc",
        "xa_air_rt_w1_sys_gc_b",
        "xa_air_rt_w1_sys_io",
        "xa_air_rt_w1_fd",
        "xa_air_rt_w1_r5",
        "xa_air_rt_w1_uring",
        "xa_air_rt_w2_sb",
        "xa_air_rt_w2_sb_iso",
        "xa_air_rt_w2_par",
        "xa_air_rt_w2_par_lock",
        "xa_air_rt_w2_par_pool",
        "xa_air_rt_w2_par_tcp",
        "xa_air_rt_x64_tmpl",
        "xa_air_rt_x64_tmpl_core",
        "xa_air_rt_x64_tmpl_num",
        "xa_air_rt_x64_tmpl_data",
        "xa_air_rt_x64_tmpl_sys",
        "xa_air_rt_x64_tmpl_sb",
        "xa_air_rt_x64_tmpl_par",
        "xa_air_rt_x64_tmpl_pal",
        "xa_air_opt",
        "xa_air_opt_b",
        "xa_air_opt_airh",
        "xa_air_opt_sroa",
        "xa_air_opt_ipa",
        "xa_air_opt_ipa_ret",
        "xa_air_opt_airl_a",
        "xa_air_opt_airl_a2",
        "xa_air_opt_licm",
        "xa_air_opt_loop",
        "xa_air_opt_loop_vec",
        "xa_air_opt_loop_vec_u8",
        "xa_air_opt_loop_slp",
        "xa_air_opt_loop_bw",
        "xa_air_opt_kb",
        "xa_air_opt_airl_c",
        "xa_air_opt_airl_b",
        "xa_air_opt_pwf",
        "xa_air_opt_selftest",
        "xa_air_ra",
        "xa_air_ra_live",
        "xa_air_ra_alloc",
        "xa_air_ra_emit",
        "xa_be_x64",
        "xa_be_x64_isel_a",
        "xa_be_x64_isel_a2",
        "xa_be_x64_isel_b",
        "xa_be_x64_isel_c",
        "xa_be_x64_term",
        "xa_be_x64_peep",
        "xa_be_x64_peep_b",
        "xa_be_x64_opts_a",
        "xa_be_x64_opts_a2",
        "xa_be_x64_opts_b",
        "xa_be_x64_api",
        "xa_be_x64_api_b",
        "xa_be_x64_selftest_a",
        "xa_be_x64_selftest_b",
        "xa_be_x64_leaf",
        "xa_be_leaf_iv",
        "xa_be_leaf_rw",
        "xa_be_leaf_rw2",
        "xa_be_leaf_rw3",
        "xa_be_leaf_unify",
        "xa_be_leaf_splice",
        "xa_be_leaf_fixtures",
        "xa_be_leaf_tests",
        "xa_be_leaf_frame",
        "xa_be_leaf_mir",
        "xa_be_leaf_a64",
        "xa_be_leaf_unwind",
        "xa_be_leaf_meta",
        "xa_be_leaf_tests_b",
        "xa_be_leaf_tests_c",
        "xa_be_x64_media_leaf",
        "xa_be_x64_r5_leaf",
        "xa_be_a64",
        "xa_be_a64_asm_a",
        "xa_be_a64_asm_b",
        "xa_be_a64_elf",
        "xa_be_a64_abi",
        "xa_be_a64_isel_a",
        "xa_be_a64_isel_b",
        "xa_be_a64_term",
        "xa_be_a64_api_a",
        "xa_be_a64_api_b",
        "xa_be_a64_peep",
        "xa_be_a64_prog_a",
        "xa_be_a64_prog_b",
        "xa_be_a64_media_leaf",
        "xa_be_a64_r5_leaf",
        "xa_be_a64_selftest_a",
        "xa_be_a64_selftest_b",
        "xa_be_wasm",
        "xa_be_wasm_isel",
        "xa_be_wasm_isel_b",
        "xa_be_wasm_vec",
        "xa_be_wasm_vec_b",
        "xa_be_wasm_diet",
        "xa_be_wasm_cfg",
        "xa_be_wasm_media_leaf",
        "xa_be_wasm_r5_leaf",
        "xa_comp_mac",
        "xa_comp_mac_struct",
        "xa_comp_newtype",
        "xa_comp_mac_match",
        "xa_comp_mpat",
        "xa_comp_mac_expand",
        "xa_comp_mac_expand_b",
        "xa_comp_mac_hygiene",
        "xa_comp_mac_module",
        "xa_comp_traits",
        "xa_comp_traits_mono",
        "xa_comp_traits_prepass",
        "xa_comp_traits_mp",
        "xa_comp_traits_at",
        "xa_comp_traits_xu",
        "xa_comp_tref",
        "xa_comp_trdyn",
        "xa_comp_types",
        "xa_comp_types_unify",
        "xa_comp_types_join",
        "xa_comp_types_bipoly",
        "xa_comp_types_apply",
        "xa_comp_types_chk",
        "xa_comp_types_strict",
        "xa_comp_nt_erase",
        "xa_comp_o2",
        "xa_comp_o2_rewrite",
        "xa_comp_o2_fbip",
        "xa_air_opt_r2",
        "xa_air_opt_r3",
        "xa_air_opt_r4",
        "xa_air_opt_lsr",
        "xa_air_opt_r5",
        "xa_air_opt_r6",
        "xa_air_opt_r7",
        "xa_air_opt_r8",
        "xa_comp_o2_noalloc",
        "xa_comp_caps",
        "xa_comp_caps_check",
        "xa_comp_borrow",
        "xa_comp_effclaim",
        "xa_comp_sym",
        "xa_comp_vecn",
        "xa_comp_vecn_lin",
        "xa_comp_vecn_unify",
        "xa_comp_refine",
        "xa_comp_refine_ctr",
        "xa_comp_rec",
        "xa_comp_rec_ty",
        "xa_comp_mty",
        "xa_comp_mod",
        "xa_comp_mod_b",
        "xa_comp_mod_xao",
        "xa_comp_mod_iface",
        "xa_comp_mod_macro",
        "xa_comp_mod_mprelude",
        "xa_comp_mod_mir",
        "xa_comp_mod_tramp",
        "xa_comp_mod_m4b",
        "xa_comp_mod_m4b_b",
        "xa_comp_mod_obj",
        "xa_comp_mod_freestanding",
        "xa_comp_modscope",
        "xa_comp_word",
        "xa_comp_aead_x64",
        "xa_comp_aead_simd_x64",
        "xa_comp_aead_a64",
        "xa_dwarf_cfi",
        "xa_dwarf",
        "xa_dwarf_obj",
        "xa_dwarf_stmt",
        "xa_dwarf_a64",
        "xa_dwarf_loc",
        "xa_acr_driver",
        "xa_acr_x64_switch",
        "xa_acr_a64_switch",
        "xa_acr_links",
        "xa_acr_runtime",
        "xa_acr_runtime_core",
        "xa_acr_runtime_sched",
        "xa_acr_dirty_io",
        "xa_acr_dirty_io_pool",
        "xa_acr_reactor",
        "xa_acr_reactor_uring",
        "xa_acr_reactor_core",
        "xa_acr_reactor_net",
        "xa_acr_reactor_node",
        "xa_acr_reactor_tcp",
        "xa_acr_uring_pbuf",
        "xa_acr_par",
        "xa_acr_pass",
        "xa_acr_compile",
        "xa_acr_compile_a64"
    ]

# Concatenate all compiler module `.aln` sources in order to verify parity with `xa_compiler_all.aln`.
# !caps: !fs-ro
def xat_read_mods_loop(dir, mods, acc):
    if (mods is None):
        joined = string_join(reverse(acc), "\n")
        n = al_len(joined)
        if ((n > 0) and al_num_eq(al_at(joined, al_wrap((n - 1))), 10)):
            return joined
        else:
            return (joined + "\n")
    else:
        p = xat_path_join(dir, (head(mods) + ".aln"))
        return xat_read_mods_loop(dir, tail(mods), cons(read_file(p), acc))

# Names the compiler source may call that tools/bootstrap/stage0_vm.c MUST provide: the cold Stage-0 VM evaluates
# the compiler source, so a name missing from the VM only fails ~minutes into `make bootstrap`.
# build/alien-runner (stage0-map-vs-vm) checks every name in this list is a key of the VM primitives table.
def xat_stage0_vm_names():
    return [
        "cons",
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "list",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "functionp",
        "eq",
        "equal",
        "append",
        "reverse",
        "length",
        "nth",
        "elt",
        "assoc",
        "member",
        "+",
        "-",
        "*",
        "/",
        "mod",
        "<",
        ">",
        "<=",
        ">=",
        "=",
        "string-length",
        "string-ref",
        "substring",
        "string-append",
        "string-downcase",
        "char-code",
        "string-to-symbol",
        "symbol-to-string",
        "string-to-number",
        "number-to-string",
        "funcall",
        "apply",
        "read-file",
        "write-file",
        "read-line",
        "cli-args",
        "format-sexp",
        "format-program",
        "print",
        "print-err",
        "error",
        "vec",
        "vec-ref",
        "vec-set",
        "vec-len",
        "vecp",
        "make-map",
        "map-get",
        "map-put",
        "map-has",
        "map-del",
        "map-len",
        "map-keys",
        "map-merge",
        "map-fold",
        "mapp",
        "fx+",
        "fx-",
        "fx*",
        "fx/",
        "fxmod",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "fx=",
        "fxand",
        "fxor",
        "fxxor",
        "fxshl",
        "fxshr",
        "char-code-at",
        "string-eq-at",
        "string-find",
        "string-join",
        "bytes-byte",
        "bytes-u32",
        "bytes-u64",
        "bytes-concat",
        "len",
        "at",
        "put",
        "str",
        "sym",
        "int",
        "cat",
        "sub",
        "byte",
        "get",
        "has",
        "del",
        "map",
        "i64-vec-make",
        "i64-vec-from-list",
        "i64-vec-len",
        "i64-vec-ref",
        "i64-vec-set",
        "i64-vec-sum",
        "i64-vecp",
        "f64-vec-len",
        "f64-vec-ref",
        "f64-vec-add",
        "f64-vec-mul",
        "f64-vec-scale",
        "f64-vec-sum",
        "f64-vec-axpy",
        "f64-vec-set",
        "f64",
        "f64->int",
        "f64->str",
        "f64p",
        "f64+",
        "f64-",
        "f64*",
        "f64/",
        "f64sqrt",
        "f64<",
        "f64>",
        "f64=",
        "mmap-file",
        "xa-try",
        "xa-jit-sandbox",
        "xa-jit-sandbox-stats",
        "bytes-byte",
        "bytes-u32",
        "bytes-u64",
        "bytes-concat",
        "pmap",
        "pmap-vec",
        "pfold",
        "force",
        "futurep"
    ]

# Natively provided, never evaluated by the Stage-0 VM (daemon / JIT / sockets / fs / binary XAO7); must NOT be in the VM list.
def xat_stage0_native_only_names():
    return [
        "xa-jit-sandbox-isolated",
        "xa-write-elf-raw",
        "unix-listen",
        "unix-accept",
        "unix-connect",
        "unix-read-line",
        "unix-read-line-bounded",
        "unix-write",
        "unix-write-bounded",
        "unix-close",
        "sys-argv",
        "sys-stat",
        "sys-lstat",
        "sys-readlink",
        "sys-getcwd",
        "sys-rename",
        "sys-unlink",
        "sys-exec",
        "sys-random-bytes",
        "proc-spawn",
        "proc-write",
        "proc-read-line",
        "proc-wait",
        "append-file",
        "write-stdout"
    ]

# Build the combined lookup set of Stage-0 VM primitives and native-only compiler builtins.
def xat_stage0_builtins_map():
    return xat_map_put_list(xat_map_put_list({}, xat_stage0_vm_names()), xat_stage0_native_only_names())

# Build the lookup set of special forms recognized by the Phase 0 static auditor.
def xat_specials_map():
    return xat_map_put_list({}, [
        "quote",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "if",
        "let",
        "let*",
        "and",
        "or",
        "cond",
        "case",
        "lambda",
        "progn",
        "catch-return",
        "return-val",
        "values",
        "mv-let",
        "bind",
        "par-let",
        "future",
        "->>"
    ])

# Match top-level function definition heads (`defun`, `defun-local`, `def`, `def-`).
def xat_is_defun_head(hd):
    return (
        al_eq(hd, sym("defun")) or
        (al_eq(hd, sym("defun-local")) or (al_eq(hd, sym("def")) or al_eq(hd, sym("def-"))))
    )

# Match the two definition heads a `(trait ...)` body may use for a default method. The private `def-` and
# `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in `src/xa_comp_traits.aln` is the
# compiler's own answer), so a trait entry written with one is never audited here as a default method.
def xat_is_trait_def_head(hd):
    return (al_eq(hd, sym("defun")) or al_eq(hd, sym("def")))

# Match `struct` / `defstruct` definition heads during arity collection.
def xat_is_struct_head(hd):
    return (al_eq(hd, sym("defstruct")) or al_eq(hd, sym("struct")))

# Match top-level `type` alias declaration heads.
def xat_is_type_head(hd):
    return al_eq(hd, sym("type"))

# Validate that a `!`-prefixed effect parameter has a non-empty suffix not colliding with builtin caps or unique bases.
def xat_eff_param_valid_p(nm):
    if ((al_len(nm) <= 1) or (not al_num_eq(al_at(nm, 0), 33))):
        return None
    else:
        suf = al_sub(nm, 1, al_len(nm))
        return al_bool((not (al_equal(suf, "io") or
            al_equal(suf, "fs") or
            al_equal(suf, "fs-ro") or
            al_equal(suf, "fs-rw") or
            al_equal(suf, "net") or
            al_equal(suf, "exec") or
            al_equal(suf, "actors") or
            al_equal(suf, "jit") or
            al_equal(suf, "try") or
            al_equal(suf, "dyn") or
            al_equal(suf, "pure") or
            al_equal(suf, "vec") or
            al_equal(suf, "map") or
            al_equal(suf, "i64-vec") or
            al_equal(suf, "f64-vec") or
            al_equal(suf, "f32-vec") or
            al_equal(suf, "i32-vec") or
            al_equal(suf, "u8-vec"))))

# Validate that a generic header tail is a proper list of distinct non-reserved type (and optionally effect) parameters.
# Validate a generic header's type-parameter list: plain names, `!eff` variables when enabled, and Wave-T9C
# `(a Trait ...)` trait-constraint entries when `allow-con` is set (never on struct/data/type headers).
def xat_tparams_valid_p(tps, seen, allow_eff, allow_con):
    if (tps is None):
        return True
    elif (pairp(tps) and pairp(head(tps)) and al_truthy(allow_con)):
        ent = head(tps)
        if ((xat_proper_list_p(ent) is None) or
            (pairp(tail(ent)) is None) or
            (xat_syms_nonempty_p(ent) is None)):
            return None
        else:
            nm = string_downcase(str(head(ent)))
            if (al_equal(nm, "t") or (nm in seen) or al_num_eq(al_at(nm, 0), 33)):
                return None
            else:
                return xat_tparams_valid_p(tail(tps), map_put(seen, nm, True), allow_eff, allow_con)
    elif (pairp(tps) and (not (head(tps) is None)) and symbolp(head(tps))):
        nm = string_downcase(str(head(tps)))
        if (al_equal(nm, "t") or (nm in seen)):
            return None
        elif ((al_len(nm) > 0) and al_num_eq(al_at(nm, 0), 33)):
            if (al_truthy(allow_eff) and al_truthy(xat_eff_param_valid_p(nm))):
                return xat_tparams_valid_p(tail(tps), map_put(seen, nm, True), allow_eff, allow_con)
            else:
                return None
        else:
            return xat_tparams_valid_p(tail(tps), map_put(seen, nm, True), allow_eff, allow_con)
    else:
        return None

# Check that every element of a list is a non-nil symbol (a trait-constraint entry carries only names).
def xat_syms_nonempty_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and (not (head(xs) is None)) and symbolp(head(xs))):
        return xat_syms_nonempty_p(tail(xs))
    else:
        return None

# Extract the defined symbol from a plain `name` or generic `(name tp1 ...)` header, allowing `!eff` vars and
# trait constraints when enabled.
def xat_hdr_sym(hdr, allow_eff, allow_con):
    if ((not (hdr is None)) and symbolp(hdr) and (not al_equal(string_downcase(str(hdr)), "t"))):
        return hdr
    elif (pairp(hdr) and
        (not (head(hdr) is None)) and
        symbolp(head(hdr)) and
        (not al_equal(string_downcase(str(head(hdr))), "t")) and
        pairp(tail(hdr)) and
        al_truthy(xat_tparams_valid_p(tail(hdr), {}, allow_eff, allow_con))):
        return head(hdr)
    else:
        return None

# Extract the defined symbol from a `def`/`defun` header, allowing valid `!`-prefixed effect parameters and
# Wave-T9C `(a Trait ...)` constrained type parameters.
def xat_def_hdr_sym(hdr):
    return xat_hdr_sym(hdr, True, True)

# Extract the defined symbol from a `type`/`struct`/`data`/`trait` header, allowing Wave-T9B `!e` effect parameters
# (concrete capability and uniqueness sigils stay rejected by xat-eff-param-valid-p; constraints are def-only).
def xat_type_hdr_sym(hdr):
    return xat_hdr_sym(hdr, True, None)

# Collect type-parameter names from a generic `(name tp1 ...)` header into a lookup map for struct-field disambiguation.
def xat_hdr_tparams_map_loop(tps, acc):
    if (pairp(tps) is None):
        return acc
    else:
        return xat_hdr_tparams_map_loop(tail(tps), (map_put(acc, string_downcase(str(head(tps))), True) if ((not (head(tps) is None)) and symbolp(head(tps))) else (map_put(acc, string_downcase(str(head(head(tps)))), True) if (pairp(head(tps)) and (not (head(head(tps)) is None)) and symbolp(head(head(tps)))) else acc)))

# Build a lookup map of generic type parameters declared on a struct header, or an empty map for plain headers.
def xat_hdr_tparams_map(hdr):
    if pairp(hdr):
        return xat_hdr_tparams_map_loop(tail(hdr), {})
    else:
        return {}

# Recognize type annotations (builtins, generic params, declared aliases/structs, or compound forms) in struct field specs.
def xat_is_type_spec(t0, tpset, tdecls):
    if pairp(t0):
        return True
    elif symbolp(t0):
        s = string_downcase(str(t0))
        return (
            al_equal(s, "i64") or
            (
                al_equal(s, "int") or
                (
                    al_equal(s, "integer") or
                    (
                        al_equal(s, "fixnum") or
                        (
                            al_equal(s, "num") or
                            (
                                al_equal(s, "number") or
                                (
                                    al_equal(s, "f64") or
                                    (
                                        al_equal(s, "float") or
                                        (
                                            al_equal(s, "str") or
                                            (
                                                al_equal(s, "string") or
                                                (
                                                    al_equal(s, "sym") or
                                                    (
                                                        al_equal(s, "symbol") or
                                                        (
                                                            al_equal(s, "bool") or
                                                            (
                                                                al_equal(s, "boolean") or
                                                                (
                                                                    al_equal(s, "any") or
                                                                    (
                                                                        al_equal(s, "list") or
                                                                        (
                                                                            al_equal(s, "pair") or
                                                                            (
                                                                                al_equal(s, "vec") or
                                                                                (
                                                                                    al_equal(s, "vector") or
                                                                                    (
                                                                                        al_equal(s, "pvec") or
                                                                                        (
                                                                                            al_equal(s, "!vec") or
                                                                                            (
                                                                                                al_equal(s, "map") or
                                                                                                (
                                                                                                    al_equal(s, "!map") or
                                                                                                    (
                                                                                                        al_equal(s, "slice") or
                                                                                                        (
                                                                                                            al_equal(s, "f64-vec") or
                                                                                                            (
                                                                                                                al_equal(s, "i64-vec") or
                                                                                                                (
                                                                                                                    al_equal(s, "f32-vec") or
                                                                                                                    (
                                                                                                                        al_equal(s, "i32-vec") or
                                                                                                                        (
                                                                                                                            al_equal(s, "u8-vec") or
                                                                                                                            (
                                                                                                                                al_equal(s, "pid") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "bytes") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "fn") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "function") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "?") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "tuple") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "future") or
                                                                                                                                                        (al_equal(s, "values") or (al_bool((s in tpset)) or al_bool((s in tdecls))))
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
    else:
        return None

# Normalize both parenthesized and flat `struct`/`defstruct` field declarations into a field list.
def xat_struct_fields(f, tpset, tdecls):
    r2 = tail(tail(f))
    if (r2 is None):
        return None
    elif (tail(r2) is None):
        f0 = head(r2)
        if (f0 is None):
            return None
        elif pairp(f0):
            if (symbolp(head(f0)) and
                pairp(tail(f0)) and
                (tail(tail(f0)) is None) and
                al_truthy(xat_is_type_spec(nth(1, f0), tpset, tdecls))):
                return r2
            else:
                return f0
        else:
            return r2
    else:
        return r2

# Register generated `struct-field` (arity 1) and `struct-with-field` (arity 2) helpers in the arity table.
def xat_add_struct_field_arities(nstr, fields, arities, names):
    if (fields is None):
        return (arities, names)
    else:
        sp = head(fields)
        fsym = (head(sp) if pairp(sp) else sp)
        if symbolp(fsym):
            fnm = string_downcase(str(fsym))
            acc_nm = (nstr + "-" + fnm)
            upd_nm = (nstr + "-with-" + fnm)
            a1 = map_put(map_put(arities, acc_nm, 1), upd_nm, 2)
            return xat_add_struct_field_arities(nstr, tail(fields), a1, cons(upd_nm, cons(acc_nm, names)))
        else:
            return xat_add_struct_field_arities(nstr, tail(fields), arities, names)

# Recognize the `&rest` marker introducing a function's rest parameter (never a bound variable, never counted in arity).
def xat_rest_marker_p(p):
    return (al_bool((not (p is None))) and (symbolp(p) and al_equal(string_downcase(str(p)), "&rest")))

# Count a parameter list's declared arity, skipping the `&rest` marker so `(a &rest (xs (list T)))` stays arity 2.
def xat_params_arity(ps, acc):
    if (pairp(ps) is None):
        return acc
    else:
        return xat_params_arity(tail(ps), (acc if al_truthy(xat_rest_marker_p(head(ps))) else al_wrap((acc + 1))))

# Count only the fixed leading parameters, stopping at `&rest`, and report whether the list declares
# a variadic tail, so `(a &rest (xs (list T)))` is 1 fixed parameter plus any number of rest arguments.
def xat_params_fixed_arity(ps, acc):
    if (pairp(ps) is None):
        return (acc, None)
    elif al_truthy(xat_rest_marker_p(head(ps))):
        return (acc, True)
    else:
        return xat_params_fixed_arity(tail(ps), al_wrap((acc + 1)))

# Symbol-table key marking a collected function as variadic, kept out of the function namespace by
# the embedded space (every auditable definition is a single `xa-` prefixed token).
def xat_varfn_key(nm):
    return ("&rest " + nm)

# Check a call's argument count against the collected arity table: a variadic `&rest` callee accepts
# its fixed leading parameters plus any number of rest arguments, a fixed callee an exact match.
def xat_arity_call_ok_p(nm, got, arities):
    exp = arities.get(nm)
    if (xat_varfn_key(nm) in arities):
        return al_bool((got >= exp))
    else:
        return al_bool(al_num_eq(got, exp))

# Extract the parameter symbol from either a bare parameter or typed `(name Type [pred])` form, or nil if invalid.
def xat_param_sym(p):
    if ((not (p is None)) and symbolp(p)):
        return p
    elif (pairp(p) and
        (not (head(p) is None)) and
        symbolp(head(p)) and
        pairp(tail(p)) and
        ((tail(tail(p)) is None) or (pairp(tail(tail(p))) and (tail(tail(tail(p))) is None)))):
        return head(p)
    else:
        return None

# Extract the bound variable symbol from a bare `x` or typed `(x Type)` let/let* binding LHS, or nil if invalid.
def xat_let_bind_sym(lhs):
    if ((not (lhs is None)) and symbolp(lhs)):
        return lhs
    elif (pairp(lhs) and
        (not (head(lhs) is None)) and
        symbolp(head(lhs)) and
        pairp(tail(lhs)) and
        (tail(tail(lhs)) is None)):
        return head(lhs)
    else:
        return None

# Check whether a type annotation carries a `!` uniqueness prefix (symbol, string, or parameterized `(!vec T)`).
def xat_type_is_unique_p(typ):
    if symbolp(typ):
        s = str(typ)
        return (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33)))
    elif stringp(typ):
        return (al_bool((al_len(typ) > 0)) and al_bool(al_num_eq(al_at(typ, 0), 33)))
    elif pairp(typ):
        hd = head(typ)
        if symbolp(hd):
            s = str(hd)
            return (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33)))
        elif stringp(hd):
            return (al_bool((al_len(hd) > 0)) and al_bool(al_num_eq(al_at(hd, 0), 33)))
        else:
            return None
    else:
        return None

# Extract the bound variable symbol from a bare `x` or typed `(x Type)` lambda/bind spec, rejecting `!` unique types.
def xat_lam_bind_sym(spec):
    if ((not (spec is None)) and symbolp(spec)):
        return spec
    elif (pairp(spec) and
        (not (head(spec) is None)) and
        symbolp(head(spec)) and
        pairp(tail(spec)) and
        (tail(tail(spec)) is None) and
        (not al_truthy(xat_type_is_unique_p(head(tail(spec)))))):
        return head(spec)
    else:
        return None

# Strip an optional `-> ReturnType` annotation from a `lambda` body form list.
def xat_lambda_body(rest):
    if (pairp(rest) and
        symbolp(head(rest)) and
        al_equal(str(head(rest)), "->") and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        return tail(tail(rest))
    else:
        return rest

# Strip leading `requires`/`ensures`/`decreases` clauses before auditing a function body.
def xat_strip_contracts(rest):
    if (pairp(rest) and pairp(tail(rest))):
        f0 = head(rest)
        if (pairp(f0) and
            symbolp(head(f0)) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "requires") or (al_equal(hn, "ensures") or al_equal(hn, "decreases")))
            )(string_downcase(str(head(f0)))))):
            return xat_strip_contracts(tail(rest))
        else:
            return rest
    else:
        return rest

# Verify every element of a parenthesized capability clause is a `!`-prefixed symbol in a proper list.
def xat_eff_list_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and
        symbolp(head(xs)) and
        al_truthy((lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(head(xs))))):
        return xat_eff_list_p(tail(xs))
    else:
        return None

# Strip an optional `!cap` or `(!cap ...)` annotation before auditing a function body.
def xat_strip_cap(rest):
    if (pairp(rest) and pairp(tail(rest))):
        c0 = head(rest)
        if (symbolp(c0) and
            al_truthy((lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(c0)))):
            return tail(rest)
        elif (pairp(c0) and al_truthy(xat_eff_list_p(c0))):
            return tail(rest)
        else:
            return rest
    else:
        return rest

# Extract the executable body forms of a `def`/`defun` after optional `-> Type`, capabilities, and contracts.
def xat_defun_body(f):
    rest = tail(tail(tail(f)))
    body0 = (
        tail(tail(rest))
        if (pairp(rest) and
            symbolp(head(rest)) and
            al_equal(str(head(rest)), "->") and
            pairp(tail(rest)) and
            pairp(tail(tail(rest))))
        else rest
    )
    return xat_strip_contracts(xat_strip_cap(body0))

# Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
def xat_super_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":super")))

# Trait body entries with every `:super <spec>` pair dropped, so method collection and shape checks never read
# a supertrait specification as a method signature.
def xat_trait_members(ms, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    elif al_truthy(xat_super_kw_p(head(ms))):
        return xat_trait_members((tail(tail(ms)) if pairp(tail(ms)) else None), acc)
    else:
        return xat_trait_members(tail(ms), cons(head(ms), acc))

# The `(Trait Type)` header of an `(impl ...)` form, skipping a Wave-T11 leading constraint list
# `((a Ord))` whose first entry is itself a pair, or nil when the form carries no header.
def xat_impl_hdr(f):
    if ((pairp(f) and (pairp(tail(f)) and pairp(head(tail(f))))) is None):
        return None
    elif pairp(head(head(tail(f)))):
        if pairp(tail(tail(f))):
            return nth(2, f)
        else:
            return None
    else:
        return head(tail(f))

# The method clauses of an `(impl ...)` form, skipping its header and any Wave-T11 leading constraint list.
def xat_impl_clauses_of(f):
    if ((pairp(f) and (pairp(tail(f)) and pairp(head(tail(f))))) is None):
        return None
    elif pairp(head(head(tail(f)))):
        if pairp(tail(tail(f))):
            return tail(tail(tail(f)))
        else:
            return None
    else:
        return tail(tail(f))

# Register each Wave-T9C trait method signature `(m ((x a) ...) -> T)` as a callable name with its arity, so
# calls that dispatch through the trait are neither unbound nor mis-arity in the static audit. A Wave-T11
# default method `(def lt ((x a) ...) -> T body)` registers under its own name, never under `def`.
def xat_add_trait_methods(sigs, arities, names):
    return xat_add_trait_methods_loop(xat_trait_members(sigs, None), arities, names)

# Fold trait body entries (already `:super`-filtered) into the arity and name tables.
def xat_add_trait_methods_loop(sigs, arities, names):
    if (pairp(sigs) is None):
        return (arities, names)
    else:
        sg0 = head(sigs)
        defp = (
            (
                (
                    (pairp(tail(sg0)) if al_truthy(xat_is_defun_head(head(sg0))) else None)
                    if (not (head(sg0) is None))
                    else None
                )
                if symbolp(head(sg0))
                else None
            )
            if pairp(sg0)
            else None
        )
        nm = (xat_def_hdr_sym(head(tail(sg0))) if al_truthy(defp) else (head(sg0) if pairp(sg0) else None))
        ps = ((nth(2, sg0) if pairp(tail(tail(sg0))) else None) if al_truthy(defp) else (head(tail(sg0)) if pairp(tail(sg0)) else None))
        if ((not (nm is None)) and symbolp(nm) and (not (ps is None))):
            ar, _var = xat_params_fixed_arity(ps, 0)
            return xat_add_trait_methods_loop(tail(sigs), map_put(arities, str(nm), ar), cons(str(nm), names))
        else:
            return xat_add_trait_methods_loop(tail(sigs), arities, names)

# Collect declared arities and symbol names for all top-level functions and structs in the compiler source.
def xat_collect_arities_loop(forms, arities, names, tdecls):
    if (pairp(forms) is None):
        return (arities, reverse(names))
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            if (al_truthy(xat_is_defun_head(head(f))) and pairp(tail(f)) and pairp(tail(tail(f)))):
                hsym = xat_def_hdr_sym(head(tail(f)))
                if (not (hsym is None)):
                    ar, is_var = xat_params_fixed_arity(nth(2, f), 0)
                    nm = str(hsym)
                    a1 = map_put(arities, nm, ar)
                    a2 = (map_put(a1, xat_varfn_key(nm), True) if al_truthy(is_var) else a1)
                    return xat_collect_arities_loop(tail(forms), a2, cons(nm, names), tdecls)
                else:
                    return xat_collect_arities_loop(tail(forms), arities, names, tdecls)
            elif (al_eq(head(f), sym("trait")) and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                (not (xat_type_hdr_sym(head(tail(f))) is None))):
                a1, n1 = xat_add_trait_methods(tail(tail(f)), arities, names)
                return xat_collect_arities_loop(tail(forms), a1, n1, tdecls)
            elif (al_truthy(xat_is_struct_head(head(f))) and pairp(tail(f))):
                hsym = xat_type_hdr_sym(head(tail(f)))
                if (not (hsym is None)):
                    nstr = string_downcase(str(hsym))
                    tpset = xat_hdr_tparams_map(head(tail(f)))
                    fields = xat_struct_fields(f, tpset, tdecls)
                    mk_nm = ("make-" + nstr)
                    pr_nm = (nstr + "-p")
                    a0 = map_put(map_put(arities, mk_nm, xat_list_len(fields)), pr_nm, 1)
                    n0 = cons(pr_nm, cons(mk_nm, names))
                    a1, n1 = xat_add_struct_field_arities(nstr, fields, a0, n0)
                    return xat_collect_arities_loop(tail(forms), a1, n1, tdecls)
                else:
                    return xat_collect_arities_loop(tail(forms), arities, names, tdecls)
            else:
                return xat_collect_arities_loop(tail(forms), arities, names, tdecls)
        else:
            return xat_collect_arities_loop(tail(forms), arities, names, tdecls)

# Collect top-level `type` and `struct`/`defstruct` declared type names for namespace, uniqueness, and field-type checks.
def xat_collect_type_names_loop(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            if (al_truthy(xat_is_type_head(head(f))) and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                (tail(tail(tail(f))) is None)):
                hsym = xat_type_hdr_sym(head(tail(f)))
                if (not (hsym is None)):
                    return xat_collect_type_names_loop(tail(forms), cons(string_downcase(str(hsym)), acc))
                else:
                    return xat_collect_type_names_loop(tail(forms), acc)
            elif (al_truthy(xat_is_struct_head(head(f))) and pairp(tail(f))):
                hsym = xat_type_hdr_sym(head(tail(f)))
                if (not (hsym is None)):
                    return xat_collect_type_names_loop(tail(forms), cons(string_downcase(str(hsym)), acc))
                else:
                    return xat_collect_type_names_loop(tail(forms), acc)
            elif (al_eq(head(f), sym("trait")) and pairp(tail(f))):
                hsym = xat_type_hdr_sym(head(tail(f)))
                if (not (hsym is None)):
                    return xat_collect_type_names_loop(tail(forms), cons(string_downcase(str(hsym)), acc))
                else:
                    return xat_collect_type_names_loop(tail(forms), acc)
            else:
                return xat_collect_type_names_loop(tail(forms), acc)
        else:
            return xat_collect_type_names_loop(tail(forms), acc)

# Collect duplicate names within a top-level definition list so Phase 0 catches accidental redefinitions.
def xat_find_dup_names_loop(names, seen, bad):
    if (pairp(names) is None):
        return reverse(bad)
    else:
        nm = head(names)
        if (nm in seen):
            return xat_find_dup_names_loop(tail(names), seen, cons(nm, bad))
        else:
            return xat_find_dup_names_loop(tail(names), map_put(seen, nm, True), bad)

# Validate bare or typed parameter specs and bind their runtime variable names in the lexical scope map.
def xat_audit_params(params, bmap, fn, issues):
    if (params is None):
        return (bmap, issues)
    elif (pairp(params) is None):
        return (bmap, cons((fn + ":bad_params"), issues))
    elif al_truthy(xat_rest_marker_p(head(params))):
        return xat_audit_params(tail(params), bmap, fn, issues)
    else:
        ps = xat_param_sym(head(params))
        if (ps is None):
            return xat_audit_params(tail(params), bmap, fn, cons((fn + ":bad_param"), issues))
        else:
            return xat_audit_params(tail(params), map_put(bmap, str(ps), True), fn, issues)

# Push multiple sub-expressions paired with the same lexical bound map onto the static-audit work stack.
def xat_push_same_bound(exprs, bmap, stk):
    if (pairp(exprs) is None):
        return stk
    else:
        return xat_push_same_bound(tail(exprs), bmap, cons(cons(head(exprs), bmap), stk))

# Validate parallel `let` binding pairs (bare or typed), scheduling RHSs under the outer scope while building the body scope.
def xat_audit_let_binds(bnds, oldb, newb, fn, stk, issues):
    if (bnds is None):
        return (newb, stk, issues)
    elif (pairp(bnds) is None):
        return (newb, stk, cons((fn + ":bad_let"), issues))
    else:
        b = head(bnds)
        vsym = (
            xat_let_bind_sym(head(b))
            if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))
            else None
        )
        if (vsym is None):
            return xat_audit_let_binds(tail(bnds), oldb, newb, fn, stk, cons((fn + ":bad_let"), issues))
        else:
            vnm = str(vsym)
            rhs = head(tail(b))
            return xat_audit_let_binds(tail(bnds), oldb, map_put(newb, vnm, True), fn, cons(cons(rhs, oldb), stk), issues)

# Validate sequential `let*` binding pairs (bare or typed), extending scope incrementally for each subsequent RHS.
def xat_audit_letstar_binds(bnds, curb, fn, stk, issues):
    if (bnds is None):
        return (curb, stk, issues)
    elif (pairp(bnds) is None):
        return (curb, stk, cons((fn + ":bad_let*"), issues))
    else:
        b = head(bnds)
        vsym = (
            xat_let_bind_sym(head(b))
            if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))
            else None
        )
        if (vsym is None):
            return xat_audit_letstar_binds(tail(bnds), curb, fn, stk, cons((fn + ":bad_let*"), issues))
        else:
            vnm = str(vsym)
            rhs = head(tail(b))
            return xat_audit_letstar_binds(tail(bnds), map_put(curb, vnm, True), fn, cons(cons(rhs, curb), stk), issues)

# Push all test and body forms from `cond` clauses onto the static-audit stack.
def xat_audit_cond_push(cls, bmap, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xat_audit_cond_push(tail(cls), bmap, xat_push_same_bound(cl, bmap, stk))
        else:
            return xat_audit_cond_push(tail(cls), bmap, stk)

# Push only the body expressions of `case` clauses (skipping literal keys) onto the static-audit stack.
def xat_audit_case_push(cls, bmap, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xat_audit_case_push(tail(cls), bmap, xat_push_same_bound(tail(cl), bmap, stk))
        else:
            return xat_audit_case_push(tail(cls), bmap, stk)

# Validate bare or typed `(x Type)` lambda parameter specs (rejecting duplicates and `!` unique types) into scope,
# passing over the `&rest` marker so only its trailing binder enters the lambda's lexical scope.
def xat_audit_lam_params(params, bmap, seen, fn, issues):
    if (params is None):
        return (bmap, issues)
    elif (pairp(params) is None):
        return (bmap, cons((fn + ":bad_lambda"), issues))
    elif al_truthy(xat_rest_marker_p(head(params))):
        return xat_audit_lam_params(tail(params), bmap, seen, fn, issues)
    else:
        ps = xat_lam_bind_sym(head(params))
        if (ps is None):
            return xat_audit_lam_params(tail(params), bmap, seen, fn, cons((fn + ":bad_lambda"), issues))
        else:
            pnm = str(ps)
            if (pnm in seen):
                return xat_audit_lam_params(tail(params), bmap, seen, fn, cons((fn + ":bad_lambda"), issues))
            else:
                return xat_audit_lam_params(tail(params), map_put(bmap, pnm, True), map_put(seen, pnm, True), fn, issues)

# Validate and bind bare or typed `(var Type)` target variable names of a `mv-let`/`bind` form.
def xat_audit_mv_vars(vars, bmap, seen, fn, issues):
    if (vars is None):
        return (bmap, issues)
    elif (pairp(vars) is None):
        return (bmap, cons((fn + ":bad_mv_let"), issues))
    else:
        vs = xat_lam_bind_sym(head(vars))
        if (vs is None):
            return xat_audit_mv_vars(tail(vars), bmap, seen, fn, cons((fn + ":bad_mv_let"), issues))
        else:
            vnm = str(vs)
            if (vnm in seen):
                return xat_audit_mv_vars(tail(vars), bmap, seen, fn, cons((fn + ":bad_mv_let"), issues))
            else:
                return xat_audit_mv_vars(tail(vars), map_put(bmap, vnm, True), map_put(seen, vnm, True), fn, issues)

# Reject special forms that cannot legally appear as `->>` thread steps during static auditing.
def xat_thread_bad_head_p(h):
    return (
        al_equal(h, "quote") or
        (
            al_equal(h, "__xa_vec_lit") or
            (
                al_equal(h, "if") or
                (
                    al_equal(h, "cond") or
                    (
                        al_equal(h, "case") or
                        (
                            al_equal(h, "match") or
                            (
                                al_equal(h, "recv-match") or
                                (
                                    al_equal(h, "if-some") or
                                    (
                                        al_equal(h, "when-some") or
                                        (
                                            al_equal(h, "if-match") or
                                            (
                                                al_equal(h, "when-match") or
                                                (
                                                    al_equal(h, "pack-dyn") or
                                                    (
                                                        al_equal(h, "let") or
                                                        (
                                                            al_equal(h, "let*") or
                                                            (
                                                                al_equal(h, "par-let") or
                                                                (
                                                                    al_equal(h, "mv-let") or
                                                                    (
                                                                        al_equal(h, "bind") or
                                                                        (
                                                                            al_equal(h, "lambda") or
                                                                            (
                                                                                al_equal(h, "progn") or
                                                                                (
                                                                                    al_equal(h, "and") or
                                                                                    (
                                                                                        al_equal(h, "or") or
                                                                                        (
                                                                                            al_equal(h, "def") or
                                                                                            (
                                                                                                al_equal(h, "defun") or
                                                                                                (
                                                                                                    al_equal(h, "def-") or
                                                                                                    (
                                                                                                        al_equal(h, "defun-local") or
                                                                                                        (
                                                                                                            al_equal(h, "struct") or
                                                                                                            (
                                                                                                                al_equal(h, "defstruct") or
                                                                                                                (
                                                                                                                    al_equal(h, "data") or
                                                                                                                    (
                                                                                                                        al_equal(h, "module") or
                                                                                                                        (
                                                                                                                            al_equal(h, "import") or
                                                                                                                            (
                                                                                                                                al_equal(h, "export") or
                                                                                                                                (
                                                                                                                                    al_equal(h, "setq") or
                                                                                                                                    (
                                                                                                                                        al_equal(h, "defvar") or
                                                                                                                                        (
                                                                                                                                            al_equal(h, "while") or
                                                                                                                                            (
                                                                                                                                                al_equal(h, "with-arena") or
                                                                                                                                                (
                                                                                                                                                    al_equal(h, "catch-return") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(h, "return-val") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(h, "values") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(h, "future") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(h, "map") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(h, "->>") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(h, "quasiquote") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(h, "unquote") or
                                                                                                                                                                                (al_equal(h, "unquote-splicing") or (al_equal(h, "defmacro") or al_equal(h, "newtype")))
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
    )

# Check that a list is nil-terminated rather than dotted.
def xat_proper_list_p(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        return xat_proper_list_p(tail(xs))
    else:
        return None

# Audit each `->>` pipeline step for valid heads, no local shadowing, and exact arity (+1 threaded arg).
def xat_audit_thread_steps(fn, steps, bound, arities, builtins, stk, issues):
    if (steps is None):
        return (stk, issues)
    elif (not pairp(steps)):
        return (stk, cons((fn + ":bad_thread"), issues))
    else:
        st = head(steps)
        if symbolp(st):
            sh = str(st)
            iss1 = (cons((fn + ":bad_thread:" + sh), issues) if ((st is None) or al_truthy(xat_thread_bad_head_p(sh))) else (cons((fn + ":call_local:" + sh), issues) if (sh in bound) else ((
                issues
                if al_truthy(xat_arity_call_ok_p(sh, 1, arities))
                else cons((fn + ":arity:" + sh), issues)
            ) if (sh in arities) else (issues if (sh in builtins) else cons((fn + ":unknown:" + sh), issues)))))
            return xat_audit_thread_steps(fn, tail(steps), bound, arities, builtins, stk, iss1)
        elif (pairp(st) and al_truthy(xat_proper_list_p(st))):
            shd = head(st)
            sargs = tail(st)
            if (symbolp(shd) is None):
                return xat_audit_thread_steps(fn, tail(steps), bound, arities, builtins, xat_push_same_bound(sargs, bound, stk), cons((fn + ":non_sym_head"), issues))
            else:
                sh = str(shd)
                iss1 = (cons((fn + ":bad_thread:" + sh), issues) if ((shd is None) or al_truthy(xat_thread_bad_head_p(sh))) else (cons((fn + ":call_local:" + sh), issues) if (sh in bound) else ((
                    issues
                    if al_truthy(xat_arity_call_ok_p(sh, al_wrap((xat_list_len(sargs) + 1)), arities))
                    else cons((fn + ":arity:" + sh), issues)
                ) if (sh in arities) else (issues if (sh in builtins) else cons((fn + ":unknown:" + sh), issues)))))
                return xat_audit_thread_steps(fn, tail(steps), bound, arities, builtins, xat_push_same_bound(sargs, bound, stk), iss1)
        else:
            return xat_audit_thread_steps(fn, tail(steps), bound, arities, builtins, stk, cons((fn + ":bad_thread"), issues))

# Walk a quasiquoted template and push only depth-0 `unquote`/`unquote-splicing` expressions for auditing.
def xat_push_qq_unq(qstk, bound, out):
    if (qstk is None):
        return out
    else:
        it = head(qstk)
        rem = tail(qstk)
        e = head(it)
        d = tail(it)
        if (pairp(e) is None):
            return xat_push_qq_unq(rem, bound, out)
        else:
            hd = head(e)
            tl = tail(e)
            if (symbolp(hd) and
                (al_equal(str(hd), "unquote") or al_equal(str(hd), "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_num_eq(d, 0):
                    return xat_push_qq_unq(rem, bound, cons(cons(head(tl), bound), out))
                else:
                    return xat_push_qq_unq(cons(cons(head(tl), al_wrap((d - 1))), rem), bound, out)
            elif (symbolp(hd) and al_equal(str(hd), "quasiquote") and pairp(tl) and (tail(tl) is None)):
                return xat_push_qq_unq(cons(cons(head(tl), al_wrap((d + 1))), rem), bound, out)
            else:
                return xat_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), bound, out)

# Explicit-stack static auditor checking unbound vars, unknown calls, arity mismatches, and form syntax.
def xat_audit_walk(fn, stk, arities, builtins, specials, issues):
    if (stk is None):
        return issues
    else:
        job = head(stk)
        rem = tail(stk)
        expr = head(job)
        bound = tail(job)
        if ((expr is None) or al_eq(expr, True) or numberp(expr) or stringp(expr)):
            return xat_audit_walk(fn, rem, arities, builtins, specials, issues)
        elif symbolp(expr):
            nm = str(expr)
            if ((nm in bound) or
                (nm in arities) or
                (nm in builtins) or
                al_equal(nm, "t") or
                al_equal(nm, "nil")):
                return xat_audit_walk(fn, rem, arities, builtins, specials, issues)
            else:
                return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":unbound:" + nm), issues))
        elif (pairp(expr) is None):
            return xat_audit_walk(fn, rem, arities, builtins, specials, issues)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":non_sym_head"), issues))
            else:
                h = str(hd)
                if al_equal(h, "quote"):
                    return xat_audit_walk(fn, rem, arities, builtins, specials, issues)
                elif al_equal(h, "quasiquote"):
                    s1 = (xat_push_qq_unq([cons(head(args), 0)], bound, rem) if pairp(args) else rem)
                    return xat_audit_walk(fn, s1, arities, builtins, specials, issues)
                elif (al_equal(h, "let") or al_equal(h, "par-let")):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (not al_truthy(xat_proper_list_p(tail(args))))):
                        return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_" + h), issues))
                    else:
                        nb, stk1, iss1 = xat_audit_let_binds(head(args), bound, bound, fn, rem, issues)
                        return xat_audit_walk(fn, xat_push_same_bound(tail(args), nb, stk1), arities, builtins, specials, iss1)
                elif al_equal(h, "let*"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (not al_truthy(xat_proper_list_p(tail(args))))):
                        return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_let*"), issues))
                    else:
                        nb, stk1, iss1 = xat_audit_letstar_binds(head(args), bound, fn, rem, issues)
                        return xat_audit_walk(fn, xat_push_same_bound(tail(args), nb, stk1), arities, builtins, specials, iss1)
                elif (al_equal(h, "mv-let") or al_equal(h, "bind")):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (pairp(tail(tail(args))) is None) or
                        (not al_truthy(xat_proper_list_p(tail(tail(args)))))):
                        return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_mv_let"), issues))
                    else:
                        nb, iss1 = xat_audit_mv_vars(head(args), bound, {}, fn, issues)
                        return xat_audit_walk(fn, cons(cons(head(tail(args)), bound), xat_push_same_bound(tail(tail(args)), nb, rem)), arities, builtins, specials, iss1)
                elif al_equal(h, "lambda"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (not al_truthy(xat_proper_list_p(tail(args))))):
                        return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_lambda"), issues))
                    else:
                        nb, iss1 = xat_audit_lam_params(head(args), bound, {}, fn, issues)
                        rest = tail(args)
                        has_arrow = (
                            pairp(rest) and
                            (symbolp(head(rest)) and (al_equal(str(head(rest)), "->") and pairp(tail(rest))))
                        )
                        if (al_truthy(has_arrow) and
                            ((pairp(tail(tail(rest))) is None) or al_truthy(xat_type_is_unique_p(head(tail(rest)))))):
                            return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_lambda"), iss1))
                        else:
                            return xat_audit_walk(fn, xat_push_same_bound(xat_lambda_body(rest), nb, rem), arities, builtins, specials, iss1)
                elif al_equal(h, "cond"):
                    return xat_audit_walk(fn, xat_audit_cond_push(args, bound, rem), arities, builtins, specials, issues)
                elif al_equal(h, "case"):
                    if (pairp(args) is None):
                        return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_case"), issues))
                    else:
                        return xat_audit_walk(fn, cons(cons(head(args), bound), xat_audit_case_push(tail(args), bound, rem)), arities, builtins, specials, issues)
                elif al_equal(h, "->>"):
                    if ((pairp(args) is None) or (not al_truthy(xat_proper_list_p(args)))):
                        return xat_audit_walk(fn, rem, arities, builtins, specials, cons((fn + ":bad_thread"), issues))
                    else:
                        stk1, iss1 = xat_audit_thread_steps(fn, tail(args), bound, arities, builtins, cons(cons(head(args), bound), rem), issues)
                        return xat_audit_walk(fn, stk1, arities, builtins, specials, iss1)
                elif (h in specials):
                    return xat_audit_walk(fn, xat_push_same_bound(args, bound, rem), arities, builtins, specials, issues)
                else:
                    arity = arities.get(h)
                    iss1 = (cons((fn + ":call_local:" + h), issues) if (h in bound) else ((
                        issues
                        if al_truthy(xat_arity_call_ok_p(h, xat_list_len(args), arities))
                        else cons((fn + ":arity:" + h), issues)
                    ) if (not (arity is None)) else (issues if (h in builtins) else cons((fn + ":unknown:" + h), issues))))
                    return xat_audit_walk(fn, xat_push_same_bound(args, bound, rem), arities, builtins, specials, iss1)

# Run `xat-audit-walk` across every top-level function body in the assembled compiler source and validate `type` declarations.
def xat_static_audit_loop(forms, arities, builtins, specials, issues):
    if (forms is None):
        return reverse(issues)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            if al_truthy(xat_is_defun_head(head(f))):
                hsym = (
                    xat_def_hdr_sym(head(tail(f)))
                    if (pairp(tail(f)) and pairp(tail(tail(f))) and pairp(tail(tail(tail(f)))))
                    else None
                )
                if (hsym is None):
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("def:bad_hdr", issues))
                else:
                    fn = str(hsym)
                    b0, iss0 = xat_audit_params(nth(2, f), {}, fn, issues)
                    body = xat_defun_body(f)
                    iss0b = (iss0 if al_truthy(xat_proper_list_p(body)) else cons((fn + ":bad_body"), iss0))
                    stk = xat_push_same_bound(body, b0, None)
                    iss1 = xat_audit_walk(fn, stk, arities, builtins, specials, iss0b)
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, iss1)
            elif al_truthy(xat_is_type_head(head(f))):
                if (pairp(tail(f)) and
                    pairp(tail(tail(f))) and
                    (tail(tail(tail(f))) is None) and
                    (not (xat_type_hdr_sym(head(tail(f))) is None))):
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
                else:
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("type:bad_decl", issues))
            elif al_truthy(xat_is_struct_head(head(f))):
                if (pairp(tail(f)) and (not (xat_type_hdr_sym(head(tail(f))) is None))):
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
                else:
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("struct:bad_hdr", issues))
            elif al_eq(head(f), sym("data")):
                if (pairp(tail(f)) and (not (xat_type_hdr_sym(head(tail(f))) is None))):
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
                else:
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("data:bad_hdr", issues))
            elif al_eq(head(f), sym("trait")):
                if (pairp(tail(f)) and
                    pairp(head(tail(f))) and
                    (not (xat_type_hdr_sym(head(tail(f))) is None)) and
                    pairp(tail(tail(f))) and
                    al_truthy(xat_trait_sigs_ok_p(tail(tail(f))))):
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, xat_audit_trait_defaults(xat_trait_members(tail(tail(f)), None), arities, builtins, specials, issues))
                else:
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("trait:bad_hdr", issues))
            elif al_eq(head(f), sym("impl")):
                ih = xat_impl_hdr(f)
                if (pairp(ih) and
                    al_num_eq(xat_list_len(ih), 2) and
                    (not (head(ih) is None)) and
                    symbolp(head(ih)) and
                    (not (head(tail(ih)) is None)) and
                    (symbolp(head(tail(ih))) or
                        (pairp(head(tail(ih))) and
                            symbolp(head(head(tail(ih)))) and
                            (not (head(head(tail(ih))) is None)))) and
                    pairp(xat_impl_clauses_of(f))):
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, xat_audit_impl_clauses(xat_impl_clauses_of(f), arities, builtins, specials, issues))
                else:
                    return xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("impl:bad_hdr", issues))
            else:
                return xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
        else:
            return xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)

# Audit the Wave-T11 default method bodies of a trait declaration exactly like impl methods, skipping the bare
# method signatures beside them (a signature declares no body to audit).
def xat_audit_trait_defaults(ms, arities, builtins, specials, issues):
    if (pairp(ms) is None):
        return issues
    elif (pairp(head(ms)) and
        symbolp(head(head(ms))) and
        al_truthy(xat_is_trait_def_head(head(head(ms))))):
        return xat_audit_trait_defaults(tail(ms), arities, builtins, specials, xat_audit_impl_clauses([head(ms)], arities, builtins, specials, issues))
    else:
        return xat_audit_trait_defaults(tail(ms), arities, builtins, specials, issues)

# Audit the method clauses of a Wave-T9C impl declaration exactly like top-level defs: typed parameters bind the
# body scope, bodies must be proper lists, and every callee must be a known definition or builtin.
def xat_audit_impl_clauses(cls, arities, builtins, specials, issues):
    if (pairp(cls) is None):
        return issues
    else:
        f = head(cls)
        if (pairp(f) and
            symbolp(head(f)) and
            al_truthy(xat_is_defun_head(head(f))) and
            pairp(tail(f)) and
            pairp(tail(tail(f))) and
            pairp(tail(tail(tail(f)))) and
            (not (xat_def_hdr_sym(head(tail(f))) is None))):
            fn = str(xat_def_hdr_sym(head(tail(f))))
            b0, iss0 = xat_audit_params(nth(2, f), {}, fn, issues)
            body = xat_defun_body(f)
            iss0b = (iss0 if al_truthy(xat_proper_list_p(body)) else cons((fn + ":bad_body"), iss0))
            stk = xat_push_same_bound(body, b0, None)
            return xat_audit_impl_clauses(tail(cls), arities, builtins, specials, xat_audit_walk(fn, stk, arities, builtins, specials, iss0b))
        else:
            return xat_audit_impl_clauses(tail(cls), arities, builtins, specials, cons("impl:bad_method", issues))

# Validate the `(m ((x a) ...) -> T [!eff])` shape of every trait method signature, accepting the Wave-T11
# `:super <spec>` entries and default `(def m ((x a) ...) -> T body)` methods a trait body may carry.
def xat_trait_sigs_ok_p(sigs):
    return xat_trait_sigs_ok_loop(xat_trait_members(sigs, None))

# Check the shape of every `:super`-filtered trait body entry.
def xat_trait_sigs_ok_loop(sigs):
    if (sigs is None):
        return True
    elif (not pairp(sigs)):
        return None
    else:
        sg = head(sigs)
        return (
            (
                (
                    (
                        (
                            (
                                xat_trait_sigs_ok_loop(tail(sigs))
                                if al_truthy((
                                    (
                                        (
                                            (al_bool((xat_list_len(sg) >= 4)) if al_truthy(xat_proper_list_p(nth(2, sg))) else None)
                                            if pairp(tail(tail(sg)))
                                            else None
                                        )
                                        if (not (xat_def_hdr_sym(head(tail(sg))) is None))
                                        else None
                                    )
                                    if al_truthy(xat_is_defun_head(head(sg)))
                                    else (
                                        (pairp(head(tail(sg))) and al_bool((xat_list_len(sg) >= 4)))
                                        if al_truthy(xat_proper_list_p(head(tail(sg))))
                                        else None
                                    )
                                ))
                                else None
                            )
                            if pairp(tail(sg))
                            else None
                        )
                        if symbolp(head(sg))
                        else None
                    )
                    if (not (head(sg) is None))
                    else None
                )
                if al_truthy(xat_proper_list_p(sg))
                else None
            )
            if pairp(sg)
            else None
        )

# Entry point for the Phase 0 static-analysis audit over all parsed compiler forms.
def xat_static_audit(forms, arities):
    return xat_static_audit_loop(forms, arities, xat_stage0_builtins_map(), xat_specials_map(), None)

# Push only compound expressions: the tail auditor cannot find a direct call in an atom.
def xat_tr_push_all(xs, flag, stk):
    if (pairp(xs) is None):
        return stk
    else:
        expr = head(xs)
        return xat_tr_push_all(tail(xs), flag, (cons(cons(expr, flag), stk) if pairp(expr) else stk))

# Push a sequential body onto the tail-recursion stack with only the final form inheriting tail position.
def xat_tr_push_seq(xs, tail_flag, stk):
    if (pairp(xs) is None):
        return stk
    elif (pairp(tail(xs)) is None):
        return cons(cons(head(xs), tail_flag), stk)
    else:
        return xat_tr_push_seq(tail(xs), tail_flag, cons(cons(head(xs), None), stk))

# Push `let`/`let*` binding RHSs onto the tail-recursion stack marked non-tail.
def xat_tr_push_let_rhss(bnds, stk):
    if (pairp(bnds) is None):
        return stk
    else:
        b = head(bnds)
        return xat_tr_push_let_rhss(tail(bnds), (cons(cons(head(tail(b)), None), stk) if (pairp(b) and pairp(tail(b))) else stk))

# Push `cond` tests (non-tail) and clause bodies (inheriting tail status) onto the tail-recursion stack.
def xat_tr_push_cond(cls, tail_flag, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xat_tr_push_cond(tail(cls), tail_flag, stk)
        else:
            __th_1 = stk
            __th_2 = cons(cons(head(cl), None), __th_1)
            __th_3 = xat_tr_push_seq(tail(cl), tail_flag, __th_2)
            return xat_tr_push_cond(tail(cls), tail_flag, __th_3)

# Push `case` clause bodies onto the tail-recursion stack preserving tail status.
def xat_tr_push_case(cls, tail_flag, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xat_tr_push_case(tail(cls), tail_flag, stk)
        else:
            return xat_tr_push_case(tail(cls), tail_flag, xat_tr_push_seq(tail(cl), tail_flag, stk))

# Push `->>` steps onto the tail-recursion stack with only the final step inheriting tail position.
def xat_tr_push_thread_steps(steps, tail_flag, stk):
    if (pairp(steps) is None):
        return stk
    else:
        st = head(steps)
        form = ([st] if symbolp(st) else st)
        tf = (tail_flag if (pairp(tail(steps)) is None) else None)
        return xat_tr_push_thread_steps(tail(steps), tail_flag, cons(cons(form, tf), stk))

# Push the initial expression and steps of a `->>` pipeline onto the tail-recursion audit stack.
def xat_tr_push_thread(args, tail_flag, stk):
    if (pairp(args) is None):
        return stk
    elif (pairp(tail(args)) is None):
        return cons(cons(head(args), tail_flag), stk)
    else:
        return xat_tr_push_thread_steps(tail(args), tail_flag, cons(cons(head(args), None), stk))

# Explicit-stack check returning true if a function contains any direct self-call outside tail position.
def xat_tr_walk(fn, stk):
    if (stk is None):
        return None
    else:
        job = head(stk)
        rem = tail(stk)
        expr = head(job)
        in_tail = tail(job)
        if (pairp(expr) is None):
            return xat_tr_walk(fn, rem)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xat_tr_walk(fn, xat_tr_push_all(expr, None, rem))
            else:
                h = str(hd)
                if al_equal(h, "quote"):
                    return xat_tr_walk(fn, rem)
                elif al_equal(h, "quasiquote"):
                    s1 = (xat_push_qq_unq([cons(head(args), 0)], None, rem) if pairp(args) else rem)
                    return xat_tr_walk(fn, s1)
                elif al_equal(h, "if"):
                    s1 = cons(cons(head(args), None), rem)
                    s2 = (cons(cons(head(tail(args)), in_tail), s1) if pairp(tail(args)) else s1)
                    s3 = (cons(cons(nth(2, args), in_tail), s2) if pairp(tail(tail(args))) else s2)
                    return xat_tr_walk(fn, s3)
                elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
                    __th_1 = rem
                    __th_2 = xat_tr_push_let_rhss(head(args), __th_1)
                    __th_3 = xat_tr_push_seq(tail(args), in_tail, __th_2)
                    return xat_tr_walk(fn, __th_3)
                elif (al_equal(h, "mv-let") or al_equal(h, "bind")):
                    s1 = (cons(cons(head(tail(args)), None), rem) if pairp(tail(args)) else rem)
                    s2 = (xat_tr_push_seq(tail(tail(args)), in_tail, s1) if pairp(tail(args)) else s1)
                    return xat_tr_walk(fn, s2)
                elif (al_equal(h, "progn") or al_equal(h, "and") or al_equal(h, "or")):
                    return xat_tr_walk(fn, xat_tr_push_seq(args, in_tail, rem))
                elif al_equal(h, "cond"):
                    return xat_tr_walk(fn, xat_tr_push_cond(args, in_tail, rem))
                elif al_equal(h, "case"):
                    s1 = (cons(cons(head(args), None), rem) if pairp(args) else rem)
                    s2 = (xat_tr_push_case(tail(args), in_tail, s1) if pairp(args) else s1)
                    return xat_tr_walk(fn, s2)
                elif al_equal(h, "lambda"):
                    return xat_tr_walk(fn, xat_tr_push_all(xat_lambda_body(tail(args)), None, rem))
                elif al_equal(h, "->>"):
                    return xat_tr_walk(fn, xat_tr_push_thread(args, in_tail, rem))
                elif (al_equal(h, fn) and (in_tail is None)):
                    return True
                else:
                    return xat_tr_walk(fn, xat_tr_push_all(args, None, rem))

# Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant.
# Audit the method clauses of an impl declaration for direct non-tail self-recursion, like any top-level def.
def xat_tr_impl_clauses(cls, bad):
    if (pairp(cls) is None):
        return bad
    else:
        f = head(cls)
        if (pairp(f) and
            symbolp(head(f)) and
            al_truthy(xat_is_defun_head(head(f))) and
            pairp(tail(f)) and
            (not (xat_def_hdr_sym(head(tail(f))) is None))):
            fn = str(xat_def_hdr_sym(head(tail(f))))
            body = xat_defun_body(f)
            return xat_tr_impl_clauses(tail(cls), (cons(fn, bad) if al_truthy(xat_tr_walk(fn, xat_tr_push_seq(body, True, None))) else bad))
        else:
            return xat_tr_impl_clauses(tail(cls), bad)

# Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant, impl methods included.
def xat_audit_tail_rec_loop(forms, bad):
    if (forms is None):
        return reverse(bad)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_eq(head(f), sym("impl")) and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            return xat_audit_tail_rec_loop(tail(forms), xat_tr_impl_clauses(xat_impl_clauses_of(f), bad))
        elif (pairp(f) and
            symbolp(head(f)) and
            al_eq(head(f), sym("trait")) and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            return xat_audit_tail_rec_loop(tail(forms), xat_tr_impl_clauses(xat_trait_members(tail(tail(f)), None), bad))
        elif (pairp(f) and symbolp(head(f)) and al_truthy(xat_is_defun_head(head(f))) and pairp(tail(f))):
            hsym = xat_def_hdr_sym(head(tail(f)))
            if (hsym is None):
                return xat_audit_tail_rec_loop(tail(forms), bad)
            else:
                fn = str(hsym)
                body = xat_defun_body(f)
                stk = xat_tr_push_seq(body, True, None)
                if al_truthy(xat_tr_walk(fn, stk)):
                    return xat_audit_tail_rec_loop(tail(forms), cons(fn, bad))
                else:
                    return xat_audit_tail_rec_loop(tail(forms), bad)
        else:
            return xat_audit_tail_rec_loop(tail(forms), bad)

# Entry point verifying zero non-tail direct self-recursion across the compiler source.
def xat_audit_tail_rec(forms):
    return xat_audit_tail_rec_loop(forms, None)

# Collect any compiler definition violating the strict `xa-` / `make-xa-` namespace prefix invariant.
def xat_check_ns_loop(names, bad):
    if (pairp(names) is None):
        return reverse(bad)
    else:
        d = head(names)
        if (al_truthy(xat_startswith(d, "xa-")) or al_truthy(xat_startswith(d, "make-xa-"))):
            return xat_check_ns_loop(tail(names), bad)
        else:
            return xat_check_ns_loop(tail(names), cons(d, bad))

# Collect any `type`/`struct` declaration name violating the strict `xa-` namespace prefix (disallowing `make-xa-`).
def xat_check_type_ns_loop(tnames, bad):
    if (pairp(tnames) is None):
        return reverse(bad)
    else:
        d = head(tnames)
        if al_truthy(xat_startswith(d, "xa-")):
            return xat_check_type_ns_loop(tail(tnames), bad)
        else:
            return xat_check_type_ns_loop(tail(tnames), cons(d, bad))

# Advance past ASCII spaces and tabs when scanning sibling tool files for top-level definitions.
def xat_skip_sp(s, idx, n):
    if (idx >= n):
        return idx
    else:
        cc = al_at(s, idx)
        if (al_num_eq(cc, 32) or al_num_eq(cc, 9)):
            return xat_skip_sp(s, al_wrap((idx + 1)), n)
        else:
            return idx

# Scan to the end of a symbol token in raw source text for fast tool-defun harvesting.
def xat_scan_sym_end(s, idx, n):
    if (idx >= n):
        return idx
    else:
        cc = al_at(s, idx)
        if (al_num_eq(cc, 32) or
            al_num_eq(cc, 9) or
            al_num_eq(cc, 10) or
            al_num_eq(cc, 13) or
            al_num_eq(cc, 40) or
            al_num_eq(cc, 41)):
            return idx
        else:
            return xat_scan_sym_end(s, al_wrap((idx + 1)), n)

# Advance past whitespace and an optional `(` so generic `(def (name a) ...)` tool headers scan `name`.
def xat_scan_def_name_start(s, idx, n):
    i0 = xat_skip_sp(s, idx, n)
    if ((i0 < n) and al_num_eq(al_at(s, i0), 40)):
        return xat_skip_sp(s, al_wrap((i0 + 1)), n)
    else:
        return i0

# Record a definition at `(`, recognizing the same four literal heads in one scan.
def xat_scan_def_at(txt, pos, n, fname, sib_map):
    kw_len = (5 if al_truthy(string_eq_at(txt, pos, "(def ")) else (7 if al_truthy(string_eq_at(txt, pos, "(defun ")) else (13 if al_truthy(string_eq_at(txt, pos, "(defun-local ")) else (6 if al_truthy(string_eq_at(txt, pos, "(def- ")) else 0))))
    if al_num_eq(kw_len, 0):
        return sib_map
    else:
        st = xat_scan_def_name_start(txt, al_wrap((pos + kw_len)), n)
        en = xat_scan_sym_end(txt, st, n)
        if (en > st):
            nm = string_downcase(al_sub(txt, st, en))
            if (nm in sib_map):
                return sib_map
            else:
                return map_put(sib_map, nm, fname)
        else:
            return sib_map

# Walk all newline-anchored definition candidates, preserving the first file for each name.
def xat_scan_def_lines(txt, pos, n, fname, sib_map):
    hit = string_find(txt, "\n(def", pos)
    if (hit < 0):
        return sib_map
    else:
        start = al_wrap((hit + 1))
        return xat_scan_def_lines(txt, start, n, fname, xat_scan_def_at(txt, start, n, fname, sib_map))

# Harvest definition names at byte zero and after newlines without rescanning for each head.
def xat_scan_file_defuns(txt, fname, sib_map):
    n = al_len(txt)
    return xat_scan_def_lines(txt, 0, n, fname, xat_scan_def_at(txt, 0, n, fname, sib_map))

# Scan every `.aln` file of one tools directory into a map of tool defun names to detect collisions with `src/`.
# !caps: !fs-ro
def xat_scan_siblings_loop(parent_dir, files, sib_map, fcnt):
    if (files is None):
        return (sib_map, fcnt)
    else:
        fn = head(files)
        if al_truthy(xat_endswith(fn, ".aln")):
            p = xat_path_join(parent_dir, fn)
            st = sys_stat(p)
            if ((not (st is None)) and (nth(3, st) is None)):
                m2 = xat_scan_file_defuns(read_file(p), fn, sib_map)
                return xat_scan_siblings_loop(parent_dir, tail(files), m2, al_wrap((fcnt + 1)))
            else:
                return xat_scan_siblings_loop(parent_dir, tail(files), sib_map, fcnt)
        else:
            return xat_scan_siblings_loop(parent_dir, tail(files), sib_map, fcnt)

# Fold xat-scan-siblings-loop over every `tools/<subdir>` shard directory (tools/cli holds the macOS compiler
# entrypoint and tools/scripts holds standalone scripts, so both are skipped), so future tool shards are collision-checked.
# !caps: !fs-ro
def xat_scan_tool_subdirs_loop(tools_dir, entries, sib_map, fcnt):
    if (entries is None):
        return (sib_map, fcnt)
    else:
        e = head(entries)
        p = xat_path_join(tools_dir, e)
        st = (
            None
            if (al_equal(e, "cli") or al_equal(e, "scripts") or al_truthy(xat_startswith(e, ".")))
            else sys_stat(p)
        )
        if ((not (st is None)) and al_truthy(nth(3, st))):
            m2, c2 = xat_scan_siblings_loop(p, sys_readdir(p), sib_map, fcnt)
            return xat_scan_tool_subdirs_loop(tools_dir, tail(entries), m2, c2)
        else:
            return xat_scan_tool_subdirs_loop(tools_dir, tail(entries), sib_map, fcnt)

# Report any compiler `src/` definition name that collides with a `tools/*.aln` definition.
def xat_find_collisions_loop(names, sib_map, acc):
    if (names is None):
        return reverse(acc)
    else:
        d = head(names)
        if (d in sib_map):
            return xat_find_collisions_loop(tail(names), sib_map, cons((d + "@" + sib_map.get(d)), acc))
        else:
            return xat_find_collisions_loop(tail(names), sib_map, acc)

# Embedded-stdlib parity: the xa-std-* names defined by src/xa_stdlib.aln must equal
# those of the backtick-encoded chunks in src/xa_stdlib_embed.aln (xa-prep-embed-std
# rejects the compiler's own source otherwise).
# Recursively collect all string literals inside a parsed `xa-std-*-chunks` definition form.
def xat_collect_strs(f, acc):
    if stringp(f):
        return cons(f, acc)
    elif pairp(f):
        return xat_collect_strs(tail(f), xat_collect_strs(head(f), acc))
    else:
        return acc

# Collect, in source order, every top-level def form whose name starts with the given prefix (e.g. `xa-std-embedded-chunks`).
# Lets `xa_stdlib_embed.aln` split its embedded chunks across multiple helper defs (`xa-std-embedded-chunks`,
# `xa-std-embedded-chunks-a`, `xa-std-embedded-chunks-b`, etc.) without losing byte-parity in Phase 0.
def xat_find_def_forms_by_prefix(forms, prefix, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        f = head(forms)
        hsym = (
            xat_def_hdr_sym(nth(1, f))
            if (pairp(f) and pairp(tail(f)) and symbolp(head(f)) and al_truthy(xat_is_defun_head(head(f))))
            else None
        )
        hit = (xat_startswith(str(hsym), prefix) if (not (hsym is None)) else None)
        return xat_find_def_forms_by_prefix(tail(forms), prefix, (cons(f, acc) if al_truthy(hit) else acc))

# Fold `xat-collect-strs` over a list of def forms, preserving source order of the collected string literals.
def xat_collect_strs_forms(forms, acc):
    if (forms is None):
        return acc
    else:
        return xat_collect_strs_forms(tail(forms), xat_collect_strs(head(forms), acc))

# Decode escaped parens in runs, allocating one substring per run rather than one per byte.
def xat_decode_emb(s, i, n, tick, dollar, acc):
    hit = (dollar if (tick < 0) else (tick if ((dollar < 0) or (tick < dollar)) else dollar))
    if (hit < 0):
        return bytes_concat(reverse(cons(al_sub(s, i, n), acc)))
    else:
        next = al_wrap((hit + 1))
        tick_p = al_bool(al_num_eq(hit, tick))
        acc2 = cons(("(" if al_truthy(tick_p) else ")"), cons(al_sub(s, i, hit), acc))
        return xat_decode_emb(s, next, n, (bytes_find_byte(s, next, 96) if al_truthy(tick_p) else tick), (dollar if al_truthy(tick_p) else bytes_find_byte(s, next, 36)), acc2)

# Extract all `xa-std-*` definition names from parsed stdlib forms.
def xat_std_def_names(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and pairp(tail(f)) and symbolp(head(f)) and al_truthy(xat_is_defun_head(head(f)))):
            hsym = xat_def_hdr_sym(nth(1, f))
            if ((not (hsym is None)) and al_truthy(xat_startswith(str(hsym), "xa-std-"))):
                return xat_std_def_names(tail(forms), cons(str(hsym), acc))
            else:
                return xat_std_def_names(tail(forms), acc)
        else:
            return xat_std_def_names(tail(forms), acc)

# Find the first name absent from the indexed side of the embedded-stdlib parity check.
# local
def xat_first_missing(xs: list[str], ys: dict[str, bool]) -> str | None:
    if (xs is None):
        return None
    elif (not (head(xs) in ys)):
        return head(xs)
    else:
        return xat_first_missing(tail(xs), ys)

# Verify `src/xa_stdlib.aln` and the decoded chunks in `src/xa_stdlib_embed.aln` define the exact same `xa-std-*` set.
# Accepts a single-def layout (`xa-std-embedded-chunks` / `xa-std-pvec-chunks`) or a multi-def split where
# the chunk strings are spread across any set of defs whose names start with those prefixes.
# !caps: !fs-ro
def xat_check_std_embed_parity(dir):
    src_forms = xa_std_parse_lisp(read_file(xat_path_join(dir, "xa_stdlib.aln")))
    emb_forms = xa_std_parse_lisp(read_file(xat_path_join(dir, "xa_stdlib_embed.aln")))
    c1s = xat_find_def_forms_by_prefix(emb_forms, "xa-std-embedded-chunks", None)
    c2s = xat_find_def_forms_by_prefix(emb_forms, "xa-std-pvec-chunks", None)
    if ((c1s is None) or (c2s is None)):
        return "Phase 0 embedded-stdlib parity: chunk defs not found"
    else:
        raw = string_join(reverse(xat_collect_strs_forms(c2s, xat_collect_strs_forms(c1s, None))), "")
        dec = xat_decode_emb(raw, 0, al_len(raw), bytes_find_byte(raw, 0, 96), bytes_find_byte(raw, 0, 36), None)
        en = xat_std_def_names(xa_std_parse_lisp(dec), None)
        sn = xat_std_def_names(src_forms, None)
        m1 = xat_first_missing(en, xat_map_put_list({}, sn))
        m2 = (xat_first_missing(sn, xat_map_put_list({}, en)) if (m1 is None) else None)
        if al_truthy(m1):
            return ("Phase 0 embedded-stdlib parity: " + m1 + " is in xa_stdlib_embed.aln but missing from xa_stdlib.aln")
        elif al_truthy(m2):
            return ("Phase 0 embedded-stdlib parity: " + m2 + " is in xa_stdlib.aln but missing from xa_stdlib_embed.aln")
        else:
            return None

# Check whether assembled compiler forms contain any `defmacro` requiring pre-expansion before auditing.
def xat_forms_has_defmacro(forms):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(string_downcase(str(head(head(forms)))), "defmacro")):
        return True
    else:
        return xat_forms_has_defmacro(tail(forms))

# Verify every `defmacro` in the compiler source obeys the `xa-` namespace prefix.
def xat_check_defmacro_ns(forms):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(string_downcase(str(head(head(forms)))), "defmacro") and
        pairp(tail(head(forms))) and
        symbolp(head(tail(head(forms))))):
        nm = string_downcase(str(head(tail(head(forms)))))
        if al_truthy(xat_startswith(nm, "xa-")):
            return xat_check_defmacro_ns(tail(forms))
        else:
            return nm
    else:
        return xat_check_defmacro_ns(tail(forms))

# Report whether any expected audit finding is absent from an issue list, so a selfcheck can demand several at once.
# local
def xat_missing_any(xs, names):
    if (names is None):
        return None
    elif (member(head(names), xs) is None):
        return True
    else:
        return xat_missing_any(xs, tail(names))

# Collect a selfcheck fixture's def names (arity table discarded) for namespace and duplicate-name audits.
# local
def xat_sc_names(forms):
    _ar, names = xat_collect_arities_loop(forms, {}, None, {})
    return names

# Statically audit a selfcheck fixture against its own arity table and return the issue list.
# local
def xat_sc_audit(forms):
    ar, _names = xat_collect_arities_loop(forms, {}, None, {})
    return xat_static_audit(forms, ar)

# Parse a known-good auditor fixture and return `(values err arities names tnames)`, where err tags the first
# false static, non-tail, or namespace finding (nil when the fixture audits clean).
# local
def xat_sc_positive(tag, src):
    forms = xa_std_parse_lisp(src)
    tnames = xat_collect_type_names_loop(forms, None)
    tdecls = xat_map_put_list({}, tnames)
    ar, names = xat_collect_arities_loop(forms, {}, None, tdecls)
    iss = xat_static_audit(forms, ar)
    tr = xat_audit_tail_rec(forms)
    ns = xat_append_list(xat_check_ns_loop(names, None), xat_check_type_ns_loop(tnames, None))
    return (((tag + " static issues: " + string_join(iss, ", ")) if (not (iss is None)) else ((tag + " false non-tail: " + head(tr)) if (not (tr is None)) else ((tag + " false ns: " + head(ns)) if (not (ns is None)) else None))), ar, names, tnames)

# Verify Phase 0 auditor handles Wave 1+2 syntax (generic defs, type aliases, generic structs, typed let/let*/lambda) while still catching real bugs.
def xat_phase0_wave12_selfcheck():
    ok_src = ("(type xa-Score i64)\n" + "(type (xa-Tbl v) (map str v))\n" + "(struct (xa-box a) (val a))\n" + "(struct xa-sbox (val xa-Score))\n" + "(struct xa-ubox (v !vec))\n" + "(def (xa-w2-id a) ((x a)) -> a x)\n" + "(def- (xa-w2-swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n" + "(def (xa-w2-mk a) ((x a)) -> (xa-box a) (make-xa-box x))\n" + "(def xa-w2-use ((xs (vec i64)) (u !vec)) -> i64\n" + "  (let (((v (!vec i64)) xs)\n" + "        ((sb xa-sbox) (make-xa-sbox 1))\n" + "        ((ub xa-ubox) (make-xa-ubox u))\n" + "        ((f (fn (i64) i64)) (lambda ((k i64)) -> i64 (+ k 1))))\n" + "    (let* (((n i64) (vec-len v))\n" + "           ((m (!map str i64)) (put (map) \"n\" (funcall f n))))\n" + "      (xa-w2-id (+ (xa-sbox-val sb) (+ (vec-len (xa-ubox-v ub)) (get m \"n\")))))))\n")
    bad_ns_forms = xa_std_parse_lisp("(type BadAlias i64)\n(type (BadGen v) (map str v))\n(type make-xa-bad i64)\n(def (bad-fn a) ((x a)) -> a x)\n")
    bad_imp_forms = xa_std_parse_lisp("(def xa-imp-p (x . y) x)\n(def xa-imp-l (x) (let ((a 1) . b) a))\n(def xa-imp-b (x) 1 . 2)\n")
    btr = xat_audit_tail_rec(xa_std_parse_lisp("(def (xa-bad-rec a) ((x a)) -> a (+ 1 (xa-bad-rec x)))\n"))
    bns = xat_append_list(xat_check_ns_loop(xat_sc_names(bad_ns_forms), None), xat_check_type_ns_loop(xat_collect_type_names_loop(bad_ns_forms, None), None))
    bvar = xat_sc_audit(xa_std_parse_lisp("(type xa-Env (map str i64))\n(def (xa-bad-var a) ((x a)) -> a (xa-Env y))\n"))
    blet = xat_sc_audit(xa_std_parse_lisp("(def xa-bad-let () (let (((123 i64) 1)) 1))\n(def xa-empty-let () (let))\n(def xa-nob-let () (let ((a 1))))\n"))
    btp = xat_static_audit(xa_std_parse_lisp("(type (xa-dup-tp a a) (pair a a))\n(def (xa-bad-tp t) ((x i64)) x)\n"), {})
    bimp = xat_sc_audit(bad_imp_forms)
    bimp_tr = xat_audit_tail_rec(bad_imp_forms)
    bdup = xat_find_dup_names_loop(xat_sc_names(xa_std_parse_lisp("(def (xa-dup a) ((x a)) -> a x)\n(def xa-dup (x) x)\n")), {}, None)
    bdupts = xat_find_dup_names_loop(xat_collect_type_names_loop(xa_std_parse_lisp("(type xa-ts i64)\n(struct xa-ts (a i64))\n"), None), {}, None)
    tool_scan = xat_scan_file_defuns("(def (xa-coll a) ((x a)) -> a x)\n", "t.aln", {})
    ok_err, _ar, ok_names, ok_tnames = xat_sc_positive("positive", ok_src)
    ok_dup = xat_find_dup_names_loop(ok_names, {}, None)
    ok_tdup = xat_find_dup_names_loop(ok_tnames, {}, None)
    if al_truthy(ok_err):
        return ok_err
    elif (not (ok_dup is None)):
        return ("positive false dup: " + head(ok_dup))
    elif (not (ok_tdup is None)):
        return ("positive false type dup: " + head(ok_tdup))
    elif (member("xa-bad-rec", btr) is None):
        return "missed non-tail self-rec in generic def"
    elif al_truthy(xat_missing_any(bns, ["bad-fn", "badalias", "badgen", "make-xa-bad"])):
        return "missed namespace violation on generic def or type alias"
    elif al_truthy(xat_missing_any(bvar, ["xa-bad-var:unknown:xa-env", "xa-bad-var:unbound:y"])):
        return "missed unknown type-alias call or unbound runtime var"
    elif al_truthy(xat_missing_any(blet, ["xa-bad-let:bad_let", "xa-empty-let:bad_let", "xa-nob-let:bad_let"])):
        return "missed malformed/empty let binding"
    elif al_truthy(xat_missing_any(btp, ["type:bad_decl", "def:bad_hdr"])):
        return "missed duplicate/reserved type parameter"
    elif (al_truthy(xat_missing_any(bimp, ["xa-imp-p:bad_params", "xa-imp-l:bad_let", "xa-imp-b:bad_body"])) or
        (not (bimp_tr is None))):
        return "improper list audit mismatch"
    elif (member("xa-dup", bdup) is None):
        return "missed duplicate def across generic/plain headers"
    elif (member("xa-ts", bdupts) is None):
        return "missed type vs struct name collision"
    elif (al_bool(("xa-coll" in tool_scan)) is None):
        return "missed generic def in tools collision scanner"
    else:
        return None

