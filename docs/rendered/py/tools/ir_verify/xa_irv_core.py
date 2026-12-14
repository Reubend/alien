# [Alien pure view (python) | 116 fns, 0 structs | 13 effectful]
# effects: sys-exec=4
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Homogeneous container & callback type aliases shared across IR, AIR, and MIR verification.
type XaiStrList = list[str]

type XaiIntList = list[int]

type XaiStrSet = dict[str, bool]

type XaiIntSet = dict[int, bool]

type XaiStrIntMap = dict[str, int]

type XaiBlkMetaMap = dict[str, tuple[bool, bool]]

type XaiIntIntMap = dict[int, int]

type XaiIntListMap = dict[int, XaiIntList]

type XaiJtblMap = dict[str, XaiIntList]

type XaiFpMap = dict[int, Any]

type XaiDomMap = dict[int, XaiIntSet]

type XaiStrStrMap = dict[str, str]

type XaiStrPair = tuple[str, str]

type XaiStrPairList = list[XaiStrPair]

type XaiIntPair = tuple[int, int]

type XaiIntPairList = list[XaiIntPair]

type XaiRslotsMap = Any

type XaiRslotsOv = dict[int, Any]

type XaiBlkVec = list[XaiIntPair]

type XaiInstMap = dict[int, list[Any]]

type XaiInstVec = list[Any]

type XaiAmirSt = list[Any]

type XaiStateMap = dict[int, XaiAmirSt]

type XaiCfgMap = dict[str, Any]

type XaiSymCache = dict[str, str]

type XaiP1State = list[XaiStrSet]

type XaiP1StateMap = dict[int, XaiP1State]

type XaiRpoFrame = tuple[int, XaiIntList]

type XaiEdge = tuple[int, XaiAmirSt]

type XaiEdgeList = list[XaiEdge]

type XaiPred[A] = Callable[[A], bool]

type XaiNegChecker = Callable[[Any], tuple[bool, str]]

type XaiNegCaseList = list[tuple[str, Any]]

# Inline operand extractors for short IR instruction lists (avoid out-of-line rt_b_nth calls on hot paths).
# macro
def xav_i1(x):
    return [sym("car"), [sym("cdr"), x]]

# Extract 3rd element (index 2) of a proper instruction list via inline car/cdr loads.
# macro
def xav_i2(x):
    return [sym("car"), [sym("cdr"), [sym("cdr"), x]]]

# Extract 4th element (index 3) of a proper instruction list via inline car/cdr loads.
# macro
def xav_i3(x):
    return [sym("car"), [sym("cdr"), [sym("cdr"), [sym("cdr"), x]]]]

# Extract 5th element (index 4) of a proper instruction list via inline car/cdr loads.
# macro
def xav_i4(x):
    return [sym("car"), [sym("cdr"), [sym("cdr"), [sym("cdr"), [sym("cdr"), x]]]]]

# Extract 6th element (index 5) of a proper instruction list via inline car/cdr loads.
# macro
def xav_i5(x):
    return [sym("car"), [sym("cdr"), [sym("cdr"), [sym("cdr"), [sym("cdr"), [sym("cdr"), x]]]]]]

# Inline single-bit register mask (1 << r) for hot MIR dataflow loops.
# macro
def xav_bitm(r):
    return [sym("fxshl"), 1, r]

# Inline bit-test predicate on an abstract-state flags word.
# macro
def xav_flag_pm(flags, bit):
    return [sym("not"), [sym("fx="), [sym("fxand"), flags, bit], 0]]

# Hygienic multi-value error-chain binder.
# Each step is:
#   ((ok-var ... err-var) expr [custom-err-expr])
#   (let ((var expr) ...))
#   (guard pred-expr err-expr)
# macro
def xav_bind_ok(fail_fn, steps, *body):
    if (steps is None):
        if (body is None):
            return None
        elif (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        st = head(steps)
        if al_eq(head(st), sym("let")):
            return [sym("let*"), head(tail(st)), [sym("xav-bind-ok"), fail_fn, tail(steps), *body]]
        elif al_eq(head(st), sym("guard")):
            return [sym("if"), [sym("not"), head(tail(st))], [fail_fn, nth(2, st)], [sym("xav-bind-ok"), fail_fn, tail(steps), *body]]
        else:
            vars = head(st)
            expr = head(tail(st))
            okv = head(vars)
            err_expr = (nth(2, st) if pairp(tail(tail(st))) else head(reverse(vars)))
            return [sym("bind"), vars, expr, [sym("if"), [sym("null"), okv], [fail_fn, err_expr], [sym("xav-bind-ok"), fail_fn, tail(steps), *body]]]

# Prepend multiple (list ...) instruction specs onto acc in order.
# macro
def xav_push_insts(acc, *specs):
    if (specs is None):
        return acc
    else:
        return [sym("cons"), [sym("list"), *head(specs)], [sym("xav-push-insts"), acc, *tail(specs)]]

# Negative fault-injection test builders (unframed / framed with canonical prologue & epilogue).
# macro
def xav_neg_case(name, noalloc, *insts):
    return [sym("cons"), name, [sym("list"), [sym("list"), [sym("quote"), sym("xa-ir-dump")], noalloc, None, [sym("list"), *insts]]]]

# Build a negative IR fault-injection test wrapped in canonical framed prologue/epilogue.
# macro
def xav_neg_framed(name, noalloc, fn_name, nslots, *body):
    return [sym("xav-neg-case"), name, noalloc, [sym("list"), 0, fn_name], [sym("list"), 18, 5], [sym("list"), 1, 5, 4], [sym("list"), 20, nslots], [sym("list"), 18, 3], [sym("list"), 18, 14], [sym("list"), 18, 15], *body, [sym("list"), 2, 15, 5, -32], [sym("list"), 2, 14, 5, -24], [sym("list"), 2, 3, 5, -16], [sym("list"), 1, 4, 5], [sym("list"), 19, 5], [sym("list"), 21]]

# Return a 3-value failure tuple for xav-bind-ok error-chaining.
def xav_fail3(msg: str) -> tuple[bool, Any, str]:
    return (None, None, msg)

# Write text to stdout without duplicating a trailing newline.
# !caps: !io
def xav_write_stdout(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(s, al_wrap((n - 1))), 10):
        return print(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print(s)

# Write text to stderr (falling back to stdout when /dev/stderr is absent).
# !caps: (!io !fs-ro)
def xav_write_stderr(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (not (sys_stat("/dev/stderr") is None)):
        if al_num_eq(al_at(s, -1), 10):
            return print_err(al_sub(s, 0, al_wrap((n - 1))))
        else:
            return print_err(s)
    else:
        return xav_write_stdout(s)

# Print a formatted CLI error to stderr and return failure exit code 1.
# !caps: (!io !fs-ro)
def xav_err(msg: str) -> int:
    xav_write_stderr(("alien-ir-verify: error: " + msg + "\n"))
    return 1

# Tail-recursively prepend reversed list elements onto a tail without stack growth.
def xav_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xav_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Concatenate two lists in O(n) via tail-recursive reverse-append for large IR streams.
def xav_append_fast[A](xs: list[A], ys: list[A]) -> list[A]:
    return xav_rev_append(reverse(xs), ys)

# Return true if every element of a list satisfies an effect-polymorphic predicate.
# !caps: !e
def xav_list_all_p[A](pred: Callable[[A], bool], xs: list[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xav_list_all_p(pred, tail(xs))
    else:
        return None

# Return true if any element of a list satisfies an effect-polymorphic predicate.
# !caps: !e
def xav_list_any_p[A](pred: Callable[[A], bool], xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_truthy(pred(head(xs))):
        return True
    else:
        return xav_list_any_p(pred, tail(xs))

# Left-fold a list using an effect-polymorphic accumulator step function.
# !caps: !e
def xav_list_fold[A, B](f: Callable[[B, A], B], acc: B, xs: list[A]) -> B:
    if (xs is None):
        return acc
    else:
        return xav_list_fold(f, f(acc, head(xs)), tail(xs))

# Tail-recursive proper-list length counter returning -1 on improper/dotted lists (4x unrolled).
def xav_list_len_loop(xs, acc: int) -> int:
    if (xs is None):
        return acc
    elif (not pairp(xs)):
        return -1
    else:
        t1 = tail(xs)
        if (t1 is None):
            return al_wrap((acc + 1))
        elif (not pairp(t1)):
            return -1
        else:
            t2 = tail(t1)
            if (t2 is None):
                return al_wrap((acc + 2))
            elif (not pairp(t2)):
                return -1
            else:
                t3 = tail(t2)
                if (t3 is None):
                    return al_wrap((acc + 3))
                elif (not pairp(t3)):
                    return -1
                else:
                    return xav_list_len_loop(tail(t3), al_wrap((acc + 4)))

# Return proper list length or -1 for dotted lists during strict instruction arity checks.
# Unrolls lengths 0..6 inline to avoid recursive calls on 1..6-element IR instructions.
def xav_list_len(xs) -> int:
    if (xs is None):
        return 0
    elif (not pairp(xs)):
        return -1
    else:
        t1 = tail(xs)
        if (t1 is None):
            return 1
        elif (not pairp(t1)):
            return -1
        else:
            t2 = tail(t1)
            if (t2 is None):
                return 2
            elif (not pairp(t2)):
                return -1
            else:
                t3 = tail(t2)
                if (t3 is None):
                    return 3
                elif (not pairp(t3)):
                    return -1
                else:
                    t4 = tail(t3)
                    if (t4 is None):
                        return 4
                    elif (not pairp(t4)):
                        return -1
                    else:
                        t5 = tail(t4)
                        if (t5 is None):
                            return 5
                        elif (not pairp(t5)):
                            return -1
                        else:
                            t6 = tail(t5)
                            if (t6 is None):
                                return 6
                            elif (not pairp(t6)):
                                return -1
                            else:
                                return xav_list_len_loop(t6, 6)

# Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
# !caps: !io
def xav_ms_since(t0) -> int:
    dt = (sys_time_ns() - t0)
    if (dt < 0):
        return 0
    else:
        return al_div(dt, 1000000)

# Return true if a byte is ASCII space, tab, LF, or CR.
def xav_is_ws(cc: int) -> bool:
    return (
        al_bool(al_num_eq(cc, 32)) or
        (al_bool(al_num_eq(cc, 9)) or (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13))))
    )

# Scan forward past leading ASCII whitespace and return the first non-whitespace index.
def xav_trim_left(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    elif al_truthy(xav_is_ws(al_at(s, i))):
        return xav_trim_left(s, al_wrap((i + 1)), n)
    else:
        return i

# Scan backward past trailing ASCII whitespace and return the trimmed end index.
def xav_trim_right(s: str, end: int, lo: int) -> int:
    if (end <= lo):
        return lo
    elif al_truthy(xav_is_ws(al_at(s, al_wrap((end - 1))))):
        return xav_trim_right(s, al_wrap((end - 1)), lo)
    else:
        return end

# Strip leading and trailing ASCII whitespace from a string.
def xav_trim(s: str) -> str:
    n = al_len(s)
    lo = xav_trim_left(s, 0, n)
    hi = xav_trim_right(s, n, lo)
    if (lo >= hi):
        return ""
    else:
        return al_sub(s, lo, hi)

# Tail-recursively trim trailing CR/LF bytes from command output.
def xav_rstrip_nl_loop(s: str, end: int) -> str:
    if (end <= 0):
        return ""
    else:
        cc = al_at(s, al_wrap((end - 1)))
        if (al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            return xav_rstrip_nl_loop(s, al_wrap((end - 1)))
        else:
            return al_sub(s, 0, end)

# Strip trailing CR/LF characters from a string.
def xav_rstrip_nl(s: str) -> str:
    return xav_rstrip_nl_loop(s, al_len(s))

# Cap diagnostic stdout/stderr snippets to a maximum byte length.
def xav_trunc(s: str, maxn: int) -> str:
    if (al_len(s) <= maxn):
        return s
    else:
        return al_sub(s, 0, maxn)

# Match a literal prefix without an interpreted per-byte loop.
def xav_str_starts_with_p(s: str, pfx: str) -> bool:
    return string_eq_at(s, 0, pfx)

# Match a literal suffix, rejecting shorter strings before computing the offset.
def xav_str_ends_with_p(s: str, sfx: str) -> bool:
    start = al_wrap((al_len(s) - al_len(sfx)))
    return (string_eq_at(s, start, sfx) if (start >= 0) else None)

# Return true if haystack contains the literal substring.
def xav_str_contains_p(hay: str, needle: str) -> bool:
    return al_bool((string_find(hay, needle, 0) >= 0))

# Verify that every byte in a string slice is an ASCII decimal digit (0-9).
def xav_all_digits_p(s: str, i: int, end: int) -> bool:
    if (i >= end):
        return True
    else:
        cc = al_at(s, i)
        if ((cc >= 48) and (cc <= 57)):
            return xav_all_digits_p(s, al_wrap((i + 1)), end)
        else:
            return None

# Return true if a byte is an ASCII hexadecimal digit.
def xav_is_hex_char_p(cc: int) -> bool:
    return (
        (al_bool((cc >= 48)) and al_bool((cc <= 57))) or
        (
            (al_bool((cc >= 97)) and al_bool((cc <= 102))) or
            (al_bool((cc >= 65)) and al_bool((cc <= 70)))
        )
    )

# Tail-recursive hex-character check over a string range.
def xav_all_hex_loop(s: str, i: int, end: int) -> bool:
    if (i >= end):
        return True
    elif al_truthy(xav_is_hex_char_p(al_at(s, i))):
        return xav_all_hex_loop(s, al_wrap((i + 1)), end)
    else:
        return None

# Return true if a non-empty string consists solely of hexadecimal digits.
def xav_all_hex_p(s: str) -> bool:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        return xav_all_hex_loop(s, 0, n)

# Decode a single ASCII hex digit byte to 0..15, or -1 if invalid.
def xav_hex_val(cc: int) -> int:
    if ((cc >= 48) and (cc <= 57)):
        return al_wrap((cc - 48))
    elif ((cc >= 97) and (cc <= 102)):
        return al_wrap((cc - 87))
    elif ((cc >= 65) and (cc <= 70)):
        return al_wrap((cc - 55))
    else:
        return -1

# Accumulate an unsigned hexadecimal integer from ASCII bytes, returning nil on invalid bytes.
def xav_parse_hex_loop(s: str, i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        d = xav_hex_val(al_at(s, i))
        if (d < 0):
            return None
        else:
            return xav_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))

# Parse an optional-0x hexadecimal string (used for objdump addresses and immediates).
def xav_parse_hex(s: str):
    s1 = (al_sub(s, 2, al_len(s)) if al_truthy(xav_str_starts_with_p(s, "0x")) else s)
    n = al_len(s1)
    if al_num_eq(n, 0):
        return None
    else:
        return xav_parse_hex_loop(s1, 0, n, 0)

# Join a directory path and filename with a single slash separator.
def xav_path_join(dir: str, name: str) -> str:
    n = al_len(dir)
    if al_num_eq(n, 0):
        return name
    elif al_num_eq(al_at(dir, al_wrap((n - 1))), 47):
        return (dir + name)
    else:
        return (dir + "/" + name)

# Return true if path exists and is a regular file (S_IFREG) under guarded sys-stat (failing closed on EACCES/ELOOP/FIFO).
# !caps: (!fs-ro !try)
def xav_file_exists_p(path: str) -> bool:
    sr = xa_try((lambda : sys_stat(path)))
    st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
    return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))

# Return true if path is an existing regular file (S_IFREG) with any execute bit set, failing closed on stat errors.
# !caps: (!fs-ro !try)
def xav_executable_p(path: str) -> bool:
    sr = xa_try((lambda : sys_stat(path)))
    st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
    return (
        al_bool((not (st is None))) and
        (
            al_bool(al_num_eq((nth(2, st) & 61440), 32768)) and
            al_bool((not al_num_eq((nth(2, st) & 73), 0)))
        )
    )

# Locate an optional host binary (objdump, as) in standard bin dirs, safe ~/.local/bin, or PATH.
# !caps: (!fs-ro !exec !try)
def xav_resolve_tool(name: str) -> str | None:
    if al_truthy(xav_executable_p(("/usr/bin/" + name))):
        return ("/usr/bin/" + name)
    elif al_truthy(xav_executable_p(("/bin/" + name))):
        return ("/bin/" + name)
    elif al_truthy(xav_executable_p(("/usr/local/bin/" + name))):
        return ("/usr/local/bin/" + name)
    else:
        sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac; p=$(command -v \"$1\" 2>/dev/null); case \"$p\" in /*) printf '%s' \"$p\" ;; esac"
        ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", name], "")
        found = (xav_trim(nth(1, ex)) if al_num_eq(nth(0, ex), 0) else "")
        if ((al_len(found) > 0) and al_truthy(xav_executable_p(found))):
            return found
        else:
            return None

# Create a umask-077 private scratch directory for temporary IR, ELF, and GAS artifacts.
# !caps: !exec
def xav_mktemp_dir() -> tuple[bool, str]:
    ex = sys_exec(
        ["/bin/sh", "-c", "PATH=/usr/bin:/bin; umask 077; mktemp -d \"${TMPDIR:-/tmp}/xa_irv.XXXXXXXX\""],
        ""
    )
    rc = nth(0, ex)
    td = xav_rstrip_nl(nth(1, ex))
    if (al_num_eq(rc, 0) and (al_len(td) > 0) and al_num_eq(al_at(td, 0), 47)):
        return cons(True, td)
    else:
        return cons(None, "failed to create private temporary directory")

# Recursively delete an absolute scratch directory after verification completes.
# !caps: !exec
def xav_rm_rf(td: str | None):
    if ((not (td is None)) and (al_len(td) > 0) and al_num_eq(al_at(td, 0), 47)):
        return sys_exec(["/bin/rm", "-rf", "--", td], "")
    else:
        return None

# Run a subprocess via sys-exec and flag signal crashes or non-zero exits with truncated diagnostics.
# !caps: !exec
def xav_run_cmd(argv: XaiStrList, label: str) -> tuple[bool, str]:
    res = sys_exec(argv, "")
    rc = nth(0, res)
    out = nth(1, res)
    err = nth(2, res)
    if ((rc < 0) or (rc >= 128)):
        return (None, (label + " SIGNAL CRASH rc=" + str(rc) + " out=" + xav_trunc(out, 180) + " err=" + xav_trunc(err, 180)))
    elif (not al_num_eq(rc, 0)):
        return (None, (label + " failed rc=" + str(rc) + " out=" + xav_trunc(out, 180) + " err=" + xav_trunc(err, 180)))
    else:
        return (True, out)

# Tail-recursively split a buffer on LF bytes using bytes-find-byte.
def xav_split_lines_loop(s: str, i: int, n: int, acc: XaiStrList) -> XaiStrList:
    if (i >= n):
        return reverse(acc)
    else:
        nl = bytes_find_byte(s, i, 10)
        if (nl < 0):
            return reverse(cons(al_sub(s, i, n), acc))
        else:
            return xav_split_lines_loop(s, al_wrap((nl + 1)), n, cons(al_sub(s, i, nl), acc))

# Split subprocess output into a list of newline-delimited lines.
def xav_split_lines(s: str) -> XaiStrList:
    return xav_split_lines_loop(s, 0, al_len(s), None)

# Insert the entries of set `src` missing from set `dst` into `dst` (an unordered zero-allocation map-fold: the
# union does not depend on the visiting order, so no sorted key list is built).
# local
def xav_map_union_into(src: XaiStrSet, dst: XaiStrSet) -> XaiStrSet:
    return al_map_fold((lambda acc, k, v: (acc if (k in acc) else map_put(acc, k, v))), dst, src)

# Union the P1 sets, retaining either input unchanged when they already agree.
def xav_map_union(a: XaiStrSet, b: XaiStrSet) -> XaiStrSet:
    if al_eq(a, b):
        return a
    elif al_num_eq(al_len(a), 0):
        return b
    elif al_num_eq(al_len(b), 0):
        return a
    elif (al_len(a) < al_len(b)):
        return xav_map_union_into(a, b)
    else:
        return xav_map_union_into(b, a)

# Compare boolean sets without materializing and sorting their keys.
def xav_set_eq_p[K](a: dict[K, bool], b: dict[K, bool]) -> bool:
    return al_equal(a, b)

# Encode a live rslots tag (`nil`, `'fx`, `'nfx`, `'nfx-nil`, `'uninit`, `t`, `'clob`, `'adr`) into a 3-bit code
# `0..7`, or `-1` for any other tag (such as legacy `'alloc`, which routes to the overflow HAMT map losslessly).
# `'clob` (code 6) marks a frame spill of a call-clobbered dead register (top of the join lattice); `'adr` (code 7)
# marks an R2-03 address spill right below `'clob`.
# local
def xav_rs_enc(v) -> int:
    if (v is None):
        return 0
    elif al_eq(v, sym("fx")):
        return 1
    elif al_eq(v, sym("nfx")):
        return 2
    elif al_eq(v, sym("nfx-nil")):
        return 3
    elif al_eq(v, sym("uninit")):
        return 4
    elif al_eq(v, True):
        return 5
    elif al_eq(v, sym("clob")):
        return 6
    elif al_eq(v, sym("adr")):
        return 7
    else:
        return -1

# Decode a 3-bit rslots code `0..7` back to its symbolic/boolean tag.
# local
def xav_rs_dec(c: int):
    __xar_case_k = c
    if al_equal(__xar_case_k, 0):
        return None
    elif al_equal(__xar_case_k, 1):
        return sym("fx")
    elif al_equal(__xar_case_k, 2):
        return sym("nfx")
    elif al_equal(__xar_case_k, 3):
        return sym("nfx-nil")
    elif al_equal(__xar_case_k, 4):
        return sym("uninit")
    elif al_equal(__xar_case_k, 6):
        return sym("clob")
    elif al_equal(__xar_case_k, 7):
        return sym("adr")
    else:
        return True

# Replace 3-bit lane `slot` (`0..18`, bits `0..56`, leaving bits `57..60` always zero) in word `w` with code `c` (`0..7`).
# local
def xav_rs_set_lane(w: int, slot: int, c: int) -> int:
    sh = al_wrap((slot * 3))
    return ((w & (al_wrap((7 << (sh & 63))) ^ -1)) | al_wrap((c << (sh & 63))))

# Read slot tag at rbp-relative offset `off` from compact bit-packed `rs` (`i64` for slots 0..18, or `(w0 w1 . ov)`).
def xav_rs_get(rs: XaiRslotsMap, off: int):
    if al_eq(rs, 0):
        return None
    elif (al_num_eq((off & 7), 0) and (off <= -16)):
        slot = (al_wrap((-16 - off)) >> 3)
        if (slot < 19):
            w0 = (rs if numberp(rs) else head(rs))
            c = ((w0 >> (al_wrap((slot * 3)) & 63)) & 7)
            if (not al_num_eq(c, 0)):
                return xav_rs_dec(c)
            elif numberp(rs):
                return None
            else:
                ov = tail(tail(rs))
                if al_num_eq(al_len(ov), 0):
                    return None
                else:
                    return ov.get(off)
        elif numberp(rs):
            return None
        elif (slot < 38):
            c = ((head(tail(rs)) >> (al_wrap((al_wrap((slot - 19)) * 3)) & 63)) & 7)
            if (not al_num_eq(c, 0)):
                return xav_rs_dec(c)
            else:
                ov = tail(tail(rs))
                if al_num_eq(al_len(ov), 0):
                    return None
                else:
                    return ov.get(off)
        else:
            ov = tail(tail(rs))
            if al_num_eq(al_len(ov), 0):
                return None
            else:
                return ov.get(off)
    elif numberp(rs):
        return None
    else:
        ov = tail(tail(rs))
        if al_num_eq(al_len(ov), 0):
            return None
        else:
            return ov.get(off)

# Update slot tag at rbp-relative offset `off` in compact bit-packed `rs`, preserving eq when unchanged,
# keeping slots `0..18` (`-16..-160`) as an unboxed 57-bit fixnum, slots `19..37` (`-168..-312`) in `w1`,
# and routing deeper slots or unknown tags to the overflow HAMT map `ov`.
def xav_rs_put(rs: XaiRslotsMap, off: int, val) -> XaiRslotsMap:
    c = xav_rs_enc(val)
    if ((c >= 0) and al_num_eq((off & 7), 0) and (off <= -16) and (off >= -160)):
        slot = (al_wrap((-16 - off)) >> 3)
        w0 = (rs if numberp(rs) else head(rs))
        nw0 = xav_rs_set_lane(w0, slot, c)
        if numberp(rs):
            if al_num_eq(nw0, w0):
                return rs
            else:
                return nw0
        else:
            w1 = head(tail(rs))
            ov = tail(tail(rs))
            nov = (map_del(ov, off) if ((al_len(ov) > 0) and (off in ov)) else ov)
            if (al_num_eq(nw0, w0) and al_eq(nov, ov)):
                return rs
            elif (al_num_eq(w1, 0) and al_num_eq(al_len(nov), 0)):
                return nw0
            else:
                return cons(nw0, cons(w1, nov))
    elif ((c >= 0) and al_num_eq((off & 7), 0) and (off <= -168) and (off >= -312)):
        slot = al_wrap(((al_wrap((-16 - off)) >> 3) - 19))
        w0 = (rs if numberp(rs) else head(rs))
        w1 = (0 if numberp(rs) else head(tail(rs)))
        ov = ({} if numberp(rs) else tail(tail(rs)))
        nw1 = xav_rs_set_lane(w1, slot, c)
        nov = (map_del(ov, off) if ((al_len(ov) > 0) and (off in ov)) else ov)
        if (al_num_eq(nw1, w1) and al_eq(nov, ov)):
            return rs
        elif (al_num_eq(nw1, 0) and al_num_eq(al_len(nov), 0)):
            return w0
        else:
            return cons(w0, cons(nw1, nov))
    else:
        w0a = (rs if numberp(rs) else head(rs))
        w1a = (0 if numberp(rs) else head(tail(rs)))
        ov = ({} if numberp(rs) else tail(tail(rs)))
        w0 = (
            xav_rs_set_lane(w0a, (al_wrap((-16 - off)) >> 3), 0)
            if (al_num_eq((off & 7), 0) and (off <= -16) and (off >= -160))
            else w0a
        )
        w1 = (
            xav_rs_set_lane(w1a, al_wrap(((al_wrap((-16 - off)) >> 3) - 19)), 0)
            if (al_num_eq((off & 7), 0) and (off <= -168) and (off >= -312))
            else w1a
        )
        oldv = (None if al_num_eq(al_len(ov), 0) else ov.get(off))
        if (al_num_eq(w0, w0a) and al_num_eq(w1, w1a) and al_eq(oldv, val)):
            return rs
        else:
            nov = (map_del(ov, off) if (val is None) else map_put(ov, off, val))
            if (al_num_eq(w1, 0) and al_num_eq(al_len(nov), 0)):
                return w0
            else:
                return cons(w0, cons(w1, nov))

# Delete slot tag at rbp-relative offset `off` from compact bit-packed `rs`.
def xav_rs_del(rs: XaiRslotsMap, off: int) -> XaiRslotsMap:
    if al_eq(rs, 0):
        return rs
    else:
        return xav_rs_put(rs, off, None)

# Join two 3-bit slot codes `ca`, `cb` using the exact `xav-rslots-merge-val` lattice.
# local
def xav_rs_merge_code(ca: int, cb: int) -> int:
    if (al_num_eq(ca, 6) or al_num_eq(cb, 6)):
        return 6
    elif (al_num_eq(ca, 7) or al_num_eq(cb, 7)):
        return 7
    elif (al_num_eq(ca, 5) or al_num_eq(cb, 5)):
        return 5
    elif (al_num_eq(ca, 4) or al_num_eq(cb, 4)):
        return 4
    elif (al_num_eq(ca, 2) or al_num_eq(cb, 2)):
        return 2
    elif (al_num_eq(ca, 3) or al_num_eq(cb, 3)):
        return 3
    elif (al_num_eq(ca, 1) and al_num_eq(cb, 1)):
        return 1
    else:
        return 0

# Merge differing 3-bit lanes of two 57-bit fixnum slot words `wa`, `wb` (19 lanes, bounded by `sh < 57`).
# local
def xav_rs_merge_word(wa: int, wb: int, diff: int, sh: int) -> int:
    if (al_num_eq(diff, 0) or (sh >= 57)):
        return wa
    elif al_num_eq((diff & 7), 0):
        return xav_rs_merge_word(wa, wb, (diff >> 3), al_wrap((sh + 3)))
    else:
        ca = ((wa >> (sh & 63)) & 7)
        cb = ((wb >> (sh & 63)) & 7)
        cm = xav_rs_merge_code(ca, cb)
        wa1 = (
            wa
            if al_num_eq(cm, ca)
            else ((wa & (al_wrap((7 << (sh & 63))) ^ -1)) | al_wrap((cm << (sh & 63))))
        )
        return xav_rs_merge_word(wa1, wb, (diff >> 3), al_wrap((sh + 3)))

# Join stack-slot taints. A call-clobbered dead spill (`'clob`) dominates `'adr`, which dominates plain raw taint;
# an allocation pointer survives only when both paths agree.
def xav_rslots_merge_val(va, vb):
    if (al_eq(va, sym("clob")) or al_eq(vb, sym("clob"))):
        return sym("clob")
    elif (al_eq(va, sym("adr")) or al_eq(vb, sym("adr"))):
        return sym("adr")
    elif (al_eq(va, True) or al_eq(vb, True)):
        return True
    elif (al_eq(va, sym("alloc")) and al_eq(vb, sym("alloc"))):
        return sym("alloc")
    elif (al_eq(va, sym("alloc")) or al_eq(vb, sym("alloc"))):
        return True
    elif (al_eq(va, sym("uninit")) or al_eq(vb, sym("uninit"))):
        return sym("uninit")
    elif (al_eq(va, sym("nfx")) or al_eq(vb, sym("nfx"))):
        return sym("nfx")
    elif (al_eq(va, sym("nfx-nil")) or al_eq(vb, sym("nfx-nil"))):
        return sym("nfx-nil")
    elif (al_eq(va, sym("fx")) and al_eq(vb, sym("fx"))):
        return sym("fx")
    else:
        return None

# Update only left-hand overflow slots whose taint changes in the join.
def xav_rslots_merge_left(ks: XaiIntList, a: XaiRslotsOv, b: XaiRslotsOv) -> XaiRslotsOv:
    if (ks is None):
        return a
    else:
        k = head(ks)
        old = a.get(k)
        v = xav_rslots_merge_val(old, b.get(k))
        return xav_rslots_merge_left(tail(ks), (a if al_eq(v, old) else (map_del(a, k) if (v is None) else map_put(a, k, v))), b)

# Add right-only overflow slots not in `orig-a`, demoting allocation pointers that lack left-hand proof.
def xav_rslots_merge_right(ks: XaiIntList, orig_a: XaiRslotsOv, acc: XaiRslotsOv, b: XaiRslotsOv) -> XaiRslotsOv:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        v = (None if (k in orig_a) else xav_rslots_merge_val(None, b.get(k)))
        return xav_rslots_merge_right(tail(ks), orig_a, (acc if (v is None) else map_put(acc, k, v)), b)

# Compare two overflow HAMT rslots maps by key/value eq without invoking generic equal.
# local
def xav_rslots_ov_eq_loop(ks: XaiIntList, a: XaiRslotsOv, b: XaiRslotsOv) -> bool:
    if (ks is None):
        return True
    elif al_truthy((lambda k: (al_bool((k in b)) and al_eq(a.get(k), b.get(k))))(head(ks))):
        return xav_rslots_ov_eq_loop(tail(ks), a, b)
    else:
        return None

# Fast pointer-first equality for overflow HAMT rslots maps.
# local
def xav_rslots_ov_eq_p(a: XaiRslotsOv, b: XaiRslotsOv) -> bool:
    if al_eq(a, b):
        return True
    elif (not al_num_eq(al_len(a), al_len(b))):
        return None
    elif al_num_eq(al_len(a), 0):
        return True
    else:
        return xav_rslots_ov_eq_loop(map_keys(a), a, b)

# Merge two overflow HAMT rslots maps keeping `a` pointer-identical when unchanged.
# local
def xav_rslots_ov_merge(a: XaiRslotsOv, b: XaiRslotsOv) -> XaiRslotsOv:
    if al_eq(a, b):
        return a
    elif al_num_eq(al_len(a), 0):
        return xav_rslots_merge_right(map_keys(b), a, a, b)
    elif al_num_eq(al_len(b), 0):
        return xav_rslots_merge_left(map_keys(a), a, b)
    else:
        return xav_rslots_merge_right(map_keys(b), a, xav_rslots_merge_left(map_keys(a), a, b), b)

# Fast O(1) equality for compact bit-packed `rslots` (1 instruction for <= 19-slot frames).
def xav_rslots_eq_p(a: XaiRslotsMap, b: XaiRslotsMap) -> bool:
    if al_eq(a, b):
        return True
    elif (numberp(a) or numberp(b)):
        return None
    else:
        return (
            (
                xav_rslots_ov_eq_p(tail(tail(a)), tail(tail(b)))
                if al_num_eq(head(tail(a)), head(tail(b)))
                else None
            )
            if al_num_eq(head(a), head(b))
            else None
        )

# Fold overflow keys `ks` into `acc` using full `(xav-rs-get a k)` / `(xav-rs-get b k)` so mixed packed+overflow slots stay canonical.
# local
def xav_rslots_merge_ov_keys(ks: XaiIntList, a: XaiRslotsMap, b: XaiRslotsMap, acc: XaiRslotsMap) -> XaiRslotsMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        v = xav_rslots_merge_val(xav_rs_get(a, k), xav_rs_get(b, k))
        return xav_rslots_merge_ov_keys(tail(ks), a, b, xav_rs_put(acc, k, v))

# True when any overflow key in `ks` falls in the 38-slot packed range (`-312..-16`, 8-aligned; only synthetic legacy `'alloc` slots).
# local
def xav_rs_ov_has_packed_p(ks: XaiIntList) -> bool:
    if (ks is None):
        return None
    elif al_truthy((
        lambda k:
            (al_bool((k <= -16)) and (al_bool((k >= -312)) and al_bool(al_num_eq((k & 7), 0))))
    )(head(ks))):
        return True
    else:
        return xav_rs_ov_has_packed_p(tail(ks))

# Merge two compact bit-packed `rslots` values with zero allocation for <= 19-slot frames and shared-HAMT fast paths.
def xav_rslots_merge(a: XaiRslotsMap, b: XaiRslotsMap) -> XaiRslotsMap:
    if al_eq(a, b):
        return a
    elif (numberp(a) and numberp(b)):
        return xav_rs_merge_word(a, b, (a ^ b), 0)
    else:
        w0a = (a if numberp(a) else head(a))
        w1a = (0 if numberp(a) else head(tail(a)))
        ova = ({} if numberp(a) else tail(tail(a)))
        w0b = (b if numberp(b) else head(b))
        w1b = (0 if numberp(b) else head(tail(b)))
        ovb = ({} if numberp(b) else tail(tail(b)))
        nw0 = (w0a if al_num_eq(w0a, w0b) else xav_rs_merge_word(w0a, w0b, (w0a ^ w0b), 0))
        nw1 = (w1a if al_num_eq(w1a, w1b) else xav_rs_merge_word(w1a, w1b, (w1a ^ w1b), 0))
        if (al_eq(ova, ovb) or (al_num_eq(al_len(ova), 0) and al_num_eq(al_len(ovb), 0))):
            if (al_num_eq(nw1, 0) and al_num_eq(al_len(ova), 0)):
                return nw0
            elif ((not numberp(a)) and al_num_eq(nw0, w0a) and al_num_eq(nw1, w1a)):
                return a
            else:
                return cons(nw0, cons(nw1, ova))
        else:
            ka = (None if al_num_eq(al_len(ova), 0) else map_keys(ova))
            kb = (None if al_num_eq(al_len(ovb), 0) else map_keys(ovb))
            if (al_truthy(xav_rs_ov_has_packed_p(ka)) or al_truthy(xav_rs_ov_has_packed_p(kb))):
                base = (nw0 if al_num_eq(nw1, 0) else cons(nw0, cons(nw1, {})))
                r1 = (base if (ka is None) else xav_rslots_merge_ov_keys(ka, a, b, base))
                r2 = (r1 if (kb is None) else xav_rslots_merge_ov_keys(kb, a, b, r1))
                if al_truthy(xav_rslots_eq_p(a, r2)):
                    return a
                else:
                    return r2
            else:
                nov0 = (ova if (ka is None) else xav_rslots_merge_left(ka, ova, ovb))
                nov = (nov0 if (kb is None) else xav_rslots_merge_right(kb, ova, nov0, ovb))
                if (al_num_eq(nw1, 0) and al_num_eq(al_len(nov), 0)):
                    return nw0
                elif ((not numberp(a)) and al_num_eq(nw0, w0a) and al_num_eq(nw1, w1a) and al_eq(nov, ova)):
                    return a
                else:
                    return cons(nw0, cons(nw1, nov))

# True when any slot in 57-bit word `w` (starting at `slot`, bounded to `rem` lanes) is raw (`5/6/7`) below `hi` or `'uninit` (`4`) below `lo`.
def xav_rs_word_bad_p(w: int, slot: int, rem: int, lo: int, hi: int) -> bool:
    if (al_num_eq(w, 0) or (rem <= 0) or (slot >= hi)):
        return None
    else:
        c = (w & 7)
        if ((c >= 5) or (al_num_eq(c, 4) and (slot < lo))):
            return True
        else:
            return xav_rs_word_bad_p((w >> 3), al_wrap((slot + 1)), al_wrap((rem - 1)), lo, hi)

# Clear every `'fx` (code 1) 3-bit lane in 57-bit word `w` to `0` (`nil`), bounded by `sh < 57`.
def xav_rs_word_drop_fx(w: int, cur: int, sh: int) -> int:
    if (al_num_eq(cur, 0) or (sh >= 57)):
        return w
    elif al_num_eq((cur & 7), 1):
        return xav_rs_word_drop_fx((w & (al_wrap((7 << (sh & 63))) ^ -1)), (cur >> 3), al_wrap((sh + 3)))
    else:
        return xav_rs_word_drop_fx(w, (cur >> 3), al_wrap((sh + 3)))

# Test whether GPR `r` is marked non-fixnum-tagged in the 16-bit `nfx` mask.
def xav_nfx_p(nfx: int, r: int) -> bool:
    return al_bool((not al_num_eq((nfx & xav_bit(r)), 0)))

# Set GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
def xav_nfx_set(nfx: int, r: int) -> int:
    return (nfx | xav_bit(r))

# Clear GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
def xav_nfx_clr(nfx: int, r: int) -> int:
    return (nfx & ((xav_bit(r) ^ 65535) & 65535))

# Set or clear GPR `r`'s non-fixnum bit in `nfx` according to `flag`.
def xav_nfx_put(nfx: int, r: int, flag) -> int:
    if al_truthy(flag):
        return xav_nfx_set(nfx, r)
    else:
        return xav_nfx_clr(nfx, r)

# Format an x86-64 GPR index (0..15) as its canonical register name for diagnostics.
def xav_reg_name(r: int) -> str:
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "rax"
    elif al_equal(__xar_case_k, 1):
        return "rcx"
    elif al_equal(__xar_case_k, 2):
        return "rdx"
    elif al_equal(__xar_case_k, 3):
        return "rbx"
    elif al_equal(__xar_case_k, 4):
        return "rsp"
    elif al_equal(__xar_case_k, 5):
        return "rbp"
    elif al_equal(__xar_case_k, 6):
        return "rsi"
    elif al_equal(__xar_case_k, 7):
        return "rdi"
    elif al_equal(__xar_case_k, 8):
        return "r8"
    elif al_equal(__xar_case_k, 9):
        return "r9"
    elif al_equal(__xar_case_k, 10):
        return "r10"
    elif al_equal(__xar_case_k, 11):
        return "r11"
    elif al_equal(__xar_case_k, 12):
        return "r12"
    elif al_equal(__xar_case_k, 13):
        return "r13"
    elif al_equal(__xar_case_k, 14):
        return "r14"
    elif al_equal(__xar_case_k, 15):
        return "r15"
    else:
        return ("r?" + str(r))

# Normalize numeric or string IR labels into a unified map key.
def xav_lbl_key(lbl):
    if numberp(lbl):
        return (".L#" + str(lbl))
    else:
        return lbl

# Validate that a conditional jump/cmov mnemonic suffix is one of the 14 supported x86-64 codes.
def xav_valid_cc_p(cc) -> bool:
    if (not stringp(cc)):
        return None
    else:
        return (
            al_equal(cc, "e") or
            (
                al_equal(cc, "ne") or
                (
                    al_equal(cc, "l") or
                    (
                        al_equal(cc, "le") or
                        (
                            al_equal(cc, "g") or
                            (
                                al_equal(cc, "ge") or
                                (
                                    al_equal(cc, "b") or
                                    (
                                        al_equal(cc, "be") or
                                        (
                                            al_equal(cc, "a") or
                                            (
                                                al_equal(cc, "ae") or
                                                (al_equal(cc, "o") or (al_equal(cc, "no") or (al_equal(cc, "s") or al_equal(cc, "ns"))))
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

# Non-returning trap/error/unwind labels in Alien runtime (audited against src/xa_rt_*.aln;
# NEVER wildcard rt_sb_ or rt_sandbox_ because rt_sandbox_tick & rt_sb_chk_cap return normally!).
# Dispatches on byte 3 after confirming the "rt_" prefix for O(1) rejection of non-trap symbols.
def xav_trap_label_p(lbl) -> bool:
    if (not (stringp(lbl) and (al_len(lbl) >= 6) and al_truthy(string_eq_at(lbl, 0, "rt_")))):
        return None
    else:
        __xar_case_k = al_at(lbl, 3)
        if al_equal(__xar_case_k, 98):
            return (
                al_equal(lbl, "rt_b_error") or
                (
                    al_equal(lbl, "rt_b_error_sb") or
                    (al_equal(lbl, "rt_bytes_notstr") or al_equal(lbl, "rt_bad_ret"))
                )
            )
        elif al_equal(__xar_case_k, 99):
            return (al_equal(lbl, "rt_cap_err") or al_equal(lbl, "rt_contract_err"))
        elif al_equal(__xar_case_k, 100):
            return al_equal(lbl, "rt_div_zero")
        elif al_equal(__xar_case_k, 101):
            return string_eq_at(lbl, 0, "rt_err_")
        elif al_equal(__xar_case_k, 102):
            return (al_equal(lbl, "rt_fatal") or al_equal(lbl, "rt_fx_ovf"))
        elif al_equal(__xar_case_k, 103):
            return al_equal(lbl, "rt_gc_oom")
        elif al_equal(__xar_case_k, 105):
            return al_equal(lbl, "rt_io_err")
        elif al_equal(__xar_case_k, 111):
            return (al_equal(lbl, "rt_oom") or al_equal(lbl, "rt_oob_err"))
        elif al_equal(__xar_case_k, 112):
            return al_equal(lbl, "rt_prim_oob")
        elif al_equal(__xar_case_k, 115):
            return al_or(
                string_eq_at(lbl, 0, "rt_sb_unwind"),
                lambda: (
                    al_equal(lbl, "rt_sandbox_fuel_err") or
                    (
                        al_equal(lbl, "rt_sandbox_mem_err") or
                        (
                            al_equal(lbl, "rt_sandbox_stack_err") or
                            (
                                al_equal(lbl, "rt_sb_stack_err") or
                                (
                                    al_equal(lbl, "rt_sb_cap_err") or
                                    (
                                        al_equal(lbl, "rt_sb_bad_lim") or
                                        (
                                            al_equal(lbl, "rt_sb_bad_arity") or
                                            (
                                                al_equal(lbl, "rt_sb_fn_notstr") or
                                                (
                                                    al_equal(lbl, "rt_sb_nested_err") or
                                                    (
                                                        al_equal(lbl, "rt_sb_nested_sb_err") or
                                                        (al_equal(lbl, "rt_sb_nested_try_err") or al_equal(lbl, "rt_sb_do_longjmp"))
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
        elif al_equal(__xar_case_k, 116):
            return al_equal(lbl, "rt_type_err")
        elif al_equal(__xar_case_k, 117):
            return al_equal(lbl, "rt_unwind_return")
        else:
            return None

# O(1) byte-dispatched check for variadic `(rdi=argc, rsi=argv)` runtime helpers matching `xa-be-x64-rt-variadic-p`.
def xav_rt_variadic_name_p(lbl: str) -> bool:
    if (not ((al_len(lbl) >= 8) and al_truthy(string_eq_at(lbl, 0, "rt_b_")))):
        return None
    else:
        __xar_case_k = al_at(lbl, 5)
        if al_equal(__xar_case_k, 97):
            return (al_equal(lbl, "rt_b_append") or (al_equal(lbl, "rt_b_apply") or al_equal(lbl, "rt_b_add")))
        elif al_equal(__xar_case_k, 101):
            return al_equal(lbl, "rt_b_error")
        elif al_equal(__xar_case_k, 102):
            return (al_equal(lbl, "rt_b_funcall") or al_equal(lbl, "rt_b_fx_sub_v"))
        elif al_equal(__xar_case_k, 108):
            return al_equal(lbl, "rt_b_list")
        elif al_equal(__xar_case_k, 109):
            return (al_equal(lbl, "rt_b_mul") or al_equal(lbl, "rt_b_map_new"))
        elif al_equal(__xar_case_k, 112):
            return (al_equal(lbl, "rt_b_print") or al_equal(lbl, "rt_b_print_err"))
        elif al_equal(__xar_case_k, 115):
            return (al_equal(lbl, "rt_b_string_append") or al_equal(lbl, "rt_b_sub"))
        elif al_equal(__xar_case_k, 118):
            return al_equal(lbl, "rt_b_vec")
        elif al_equal(__xar_case_k, 120):
            return (
                al_equal(lbl, "rt_b_xa_jit_sandbox") or
                (al_equal(lbl, "rt_b_xa_jit_sandbox_stats") or al_equal(lbl, "rt_b_xa_jit_sandbox_isolated"))
            )
        else:
            return None

# Populate a HAMT membership set from a list of keys via checked higher-order fold.
def xav_build_set_loop[K](xs: list[K], m: dict[K, bool]) -> dict[K, bool]:
    return xav_list_fold((lambda acc, x: map_put(acc, x, True)), m, xs)

# Map a list of keys to a shared value via checked higher-order fold.
def xav_build_mask_map_loop[K, V](xs: list[K], mask: V, m: dict[K, V]) -> dict[K, V]:
    return xav_list_fold((lambda acc, x: map_put(acc, x, mask)), m, xs)

# Identifies runtime calls whose result in `rax` is raw/unboxed or undefined/clobbered (never a valid GC-traced
# Alien `val`): integer/u64/bool unboxers and probes, float/vector-scratch helpers returning in `xmm0` or frame
# scratch, void helpers, and raw/void-returning `rt_ffi_*` helpers.
def xav_rt_i64_unbox_p(tgt):
    return (
        True
        if al_equal(tgt, "rt_val_to_i64")
        else (
            True
            if al_equal(tgt, "rt_val_to_raw_i64")
            else (
                True
                if al_equal(tgt, "rt_w1d_val_to_low_u64")
                else (
                    True
                    if al_equal(tgt, "rt_w1d_in_nursery")
                    else (
                        True
                        if al_equal(tgt, "rt_w1d_strbuf_writable")
                        else (
                            True
                            if al_equal(tgt, "rt_w1d_vec_writable")
                            else (
                                True
                                if al_equal(tgt, "rt_w1d_hash_seed")
                                else (
                                    True
                                    if al_equal(tgt, "rt_b_i64_bit_raw")
                                    else (
                                        True
                                        if al_equal(tgt, "rt_cmp")
                                        else (
                                            True
                                            if al_equal(tgt, "rt_cmp_i")
                                            else (
                                                True
                                                if al_equal(tgt, "rt_equal_bool")
                                                else (
                                                    True
                                                    if al_equal(tgt, "rt_f32_to_f16")
                                                    else (
                                                        True
                                                        if al_equal(tgt, "rt_f64_unbox")
                                                        else (
                                                            True
                                                            if al_equal(tgt, "rt_f64_from_i64_u")
                                                            else (
                                                                True
                                                                if al_equal(tgt, "rt_f64_both")
                                                                else (
                                                                    True
                                                                    if al_equal(tgt, "rt_f16_to_f32")
                                                                    else (
                                                                        True
                                                                        if al_equal(tgt, "rt_b_f64_vec_sum_u")
                                                                        else (
                                                                            True
                                                                            if al_equal(tgt, "rt_b_f64_vec_dot_u")
                                                                            else (
                                                                                True
                                                                                if al_equal(tgt, "rt_ext_bytes_f32_dot_at_u")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(tgt, "rt_ext_bytes_f32_l2_at_u")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(tgt, "rt_fma_soft_f64")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(tgt, "rt_fma_soft_f32")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(tgt, "rt_fmsub_soft_f64")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(tgt, "rt_fmsub_soft_f32")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(tgt, "rt_soft_f64_floor")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(tgt, "rt_soft_f64_ceil")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(tgt, "rt_soft_f64_trunc")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(tgt, "rt_soft_f64_round")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(tgt, "rt_rem_slot")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(tgt, "rt_arena_enter")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(tgt, "rt_arena_unwind_to")
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if al_equal(tgt, "rt_arena_unwind_to_depth")
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if al_equal(tgt, "rt_arena_exit_mv")
                                                                                                                                        else (
                                                                                                                                            True
                                                                                                                                            if al_equal(tgt, "rt_sandbox_tick")
                                                                                                                                            else (
                                                                                                                                                True
                                                                                                                                                if al_equal(tgt, "rt_ffi_f64_dot_ptr_u")
                                                                                                                                                else (
                                                                                                                                                    True
                                                                                                                                                    if al_equal(tgt, "rt_ffi_cleanup_pop_one")
                                                                                                                                                    else (
                                                                                                                                                        True
                                                                                                                                                        if al_equal(tgt, "rt_ffi_cleanup_unwind")
                                                                                                                                                        else (
                                                                                                                                                            True
                                                                                                                                                            if al_equal(tgt, "rt_ffi_set_last_err")
                                                                                                                                                            else (
                                                                                                                                                                True
                                                                                                                                                                if al_equal(tgt, "rt_ffi_clear_last_err")
                                                                                                                                                                else (
                                                                                                                                                                    True
                                                                                                                                                                    if al_equal(tgt, "rt_ffi_set_last_err_val")
                                                                                                                                                                    else al_or(
                                                                                                                                                                        (string_eq_at(tgt, 0, "rt_ffi_val_to_") if stringp(tgt) else None),
                                                                                                                                                                        lambda: al_bool((xav_amir_vec_scratch_size(tgt) > 0))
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

# Strictly non-allocating rt_* helpers (verified via CFG fixed-point over src/xa_rt_*.aln)
def xav_rt_strict_noalloc_set() -> XaiStrSet:
    return xav_build_set_loop([
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_cadr",
        "rt_b_cddr",
        "rt_b_caar",
        "rt_b_cdar",
        "rt_b_null",
        "rt_b_not",
        "rt_b_pairp",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_numberp",
        "rt_b_vecp",
        "rt_b_mapp",
        "rt_b_slicep",
        "rt_b_pidp",
        "rt_b_f64p",
        "rt_b_i64_vecp",
        "rt_b_f64_vecp",
        "rt_b_f32_vecp",
        "rt_b_i32_vecp",
        "rt_b_u8_vecp",
        "rt_b_functionp",
        "rt_b_futurep",
        "rt_b_string_length",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_b_slice_len",
        "rt_b_i64_vec_len",
        "rt_b_f64_vec_len",
        "rt_b_f32_vec_len",
        "rt_b_i32_vec_len",
        "rt_b_u8_vec_len",
        "rt_b_len",
        "rt_b_length",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_string_ref",
        "rt_b_eq",
        "rt_b_equal",
        "rt_equal_bool",
        "rt_cmp",
        "rt_cmp_i",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_sub_v",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_lt",
        "rt_b_le",
        "rt_b_gt",
        "rt_b_ge",
        "rt_b_num_eq",
        "rt_b_fxand",
        "rt_b_fxor",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_bytes_skip_ws",
        "rt_b_bytes_scan_atom",
        "rt_b_bytes_find_byte",
        "rt_b_bytes_u32_at",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_fxmulhi",
        "rt_w1d_val_to_low_u64",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_b_i64_bit_raw",
        "rt_b_i64_popcnt",
        "rt_b_i64_ctz",
        "rt_b_i64_clz",
        "rt_b_bytes_byte",
        "rt_b_bytes_find_non_ascii",
        "rt_b_bytes_find_byte_in",
        "rt_b_crc32_ieee_str",
        "rt_b_crc32_ieee_u8_vec",
        "rt_b_adler32_update",
        "rt_b_adler32_combine",
        "rt_ext_bytes_len",
        "rt_ext_bytes_u8_at",
        "rt_ext_bytes_u16_at",
        "rt_ext_bytes_u32_at",
        "rt_ext_bytes_eq",
        "rt_ext_bytes_eq_str_at",
        "rt_ext_bytes_cmp_str_range",
        "rt_ext_bytes_crc32c",
        "rt_ext_bytes_f32_dot_at_u",
        "rt_ext_bytes_f32_l2_at_u",
        "rt_mut_bytes_len",
        "rt_mut_bytes_u8_at",
        "rt_mut_bytes_u16_at",
        "rt_mut_bytes_u32_at",
        "rt_mut_bytes_set_u8",
        "rt_mut_bytes_set_u16",
        "rt_mut_bytes_set_u32",
        "rt_mut_bytes_set_i64",
        "rt_mut_bytes_fill",
        "rt_mut_bytes_copy_from",
        "rt_mut_bytes_swizzle4",
        "rt_mut_bytes_color_conv",
        "rt_mut_bytes_png_unfilter",
        "rt_mut_bytes_yuv420_to_rgba",
        "rt_b_bytes_find_json_special",
        "rt_b_bytes_skip_json_ws",
        "rt_b_bytes_find_html_special",
        "rt_fma_soft_f64",
        "rt_fma_soft_f32",
        "rt_fmsub_soft_f64",
        "rt_fmsub_soft_f32",
        "rt_w1d_strbuf_writable",
        "rt_w1d_in_nursery",
        "rt_w1d_vec_writable",
        "rt_w1d_hash_seed",
        "rt_x64_wr_slow",
        "rt_b_i32_vec_ref",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_u8_vec_find",
        "rt_b_u8_vec_sum",
        "rt_b_nth",
        "rt_b_assoc",
        "rt_b_member",
        "rt_b_f64_vec_sum_u",
        "rt_b_f64_vec_dot_u",
        "rt_b_map_get",
        "rt_b_map_has",
        "rt_b_map_get_raw",
        "rt_b_map_has_raw",
        "rt_b_map_get_sym_raw",
        "rt_b_map_has_sym_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_map_get_str_range",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_b_slice_ref",
        "rt_b_slice_eq",
        "rt_str_range_eq",
        "rt_b_f64_eq",
        "rt_b_f64_lt",
        "rt_b_f64_gt",
        "rt_f64_unbox",
        "rt_f64_from_i64_u",
        "rt_f64_both",
        "rt_big_cmp_abs",
        "rt_crc32c_hw",
        "rt_el_core",
        "rt_ryu_ent_mv",
        "rt_slice_chk",
        "rt_sha256_blocks_shani",
        "rt_sha1_blocks_shani",
        "rt_ffi_find_json_special",
        "rt_ffi_skip_json_ws",
        "rt_ffi_span_eq",
        "rt_ffi_memeq",
        "rt_ffi_copy_at",
        "rt_ffi_memcpy",
        "rt_ffi_read_u8",
        "rt_ffi_write_u8",
        "rt_ffi_read_i64_fx",
        "rt_ffi_read_i32",
        "rt_ffi_read_u32",
        "rt_ffi_write_i32",
        "rt_ffi_write_i64",
        "rt_ffi_write_f64",
        "rt_ffi_write_f32",
        "rt_ffi_read_u32_be",
        "rt_ffi_write_u32_be",
        "rt_ffi_write_u64_be",
        "rt_ffi_f64_dot_ptr_u",
        "rt_ffi_scan_copy_json_str",
        "rt_ffi_parse_i64_to",
        "rt_ffi_parse_f64_to",
        "rt_ffi_read_leb128_to",
        "rt_ffi_read_zigzag_to",
        "rt_ffi_read_zigzag_array",
        "rt_ffi_write_i64_dec",
        "rt_ffi_write_leb128",
        "rt_ffi_write_zigzag",
        "rt_ffi_write_zigzag_from",
        "rt_ffi_write_zigzag_array",
        "rt_val_to_i64",
        "rt_val_to_raw_i64",
        "rt_rem_slot",
        "rt_cell_set",
        "rt_sandbox_tick",
        "rt_sb_chk_cap",
        "rt_tail_guard_chk",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_fma_soft_f64",
        "rt_fma_soft_f32",
        "rt_fmsub_soft_f64",
        "rt_fmsub_soft_f32",
        "rt_fma_soft_v2f64",
        "rt_fma_soft_v4f32",
        "rt_f16_to_f32",
        "rt_f32_to_f16",
        "rt_f16_widen_v",
        "rt_f16_narrow_v",
        "rt_soft_f64_floor",
        "rt_soft_f64_ceil",
        "rt_soft_f64_trunc",
        "rt_soft_f64_round"
    ], {})

# Decode an uncounted no-heap-regs `[rbp - 8]` tag `0x5A5A5A00 | (q12 << 4) | q13` into its 8-bit `(q12<<4)|q13`
# payload (with `q12`/`q13` in `{0, 2..6}`, at least one non-zero and distinct), or `0` for any other immediate.
def xav_amir_nhr_hdr_meta(imm: int) -> int:
    if (not al_num_eq((imm >> 8), 5921370)):
        return 0
    else:
        q12 = ((imm >> 4) & 15)
        q13 = (imm & 15)
        ok12 = (al_bool(al_num_eq(q12, 0)) or (al_bool((q12 >= 2)) and al_bool((q12 <= 6))))
        ok13 = (al_bool(al_num_eq(q13, 0)) or (al_bool((q13 >= 2)) and al_bool((q13 <= 6))))
        if (al_truthy(ok12) and
            al_truthy(ok13) and
            ((q12 > 0) or (q13 > 0)) and
            (al_num_eq(q12, 0) or al_num_eq(q13, 0) or (not al_num_eq(q12, q13)))):
            return (imm & 255)
        else:
            return 0

# Leaf rt_* helpers proven to ONLY write rax(0) (preserve all other GPRs and all XMM0..15)
def xav_rt_rax_only_set() -> XaiStrSet:
    return xav_build_set_loop([
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_b_slice_len",
        "rt_b_string_length",
        "rt_b_i64_vec_len",
        "rt_b_f64_vec_len",
        "rt_b_char_code",
        "rt_sandbox_tick",
        "rt_sb_chk_cap"
    ], {})

# rt_* helpers proven to clobber only (rax, rcx, rdx, rsi) and preserve r8..r11 + XMM0..15
# (rt_cmp / rt_cmp_i: the O1 branch codegen keeps chained-compare operands in r8..r11 across the call; the integer,
# BigInt and dynamic boxed-f64 slow paths touch only rax/rcx/rdx and the f64 wrappers save and restore the rest.)
def xav_rt_cca_preserve_set() -> XaiStrSet:
    return xav_build_set_loop(["rt_b_char_code_at", "rt_b_string_ref", "rt_cmp", "rt_cmp_i"], {})

# Audited allowlist of rt_* helpers proven XMM-preserving (xmm_clob == 0 across all returning
# paths in src/xa_rt_*.aln). Any rt_* helper NOT listed here or in xav-rt-xmm-partial-map
# fails closed and clobbers ALL xmm0..15 (65535)!
def xav_rt_xmm_preserve_set() -> XaiStrSet:
    return xav_build_set_loop([
        "rt_alloc",
        "rt_gc",
        "rt_alloc_cell",
        "rt_alloc_clo",
        "rt_cons_slow",
        "rt_f64_box_slow",
        "rt_f64_xmm0_to_int",
        "rt_rem_slot",
        "rt_cell_set",
        "rt_val_to_i64",
        "rt_val_to_raw_i64",
        "rt_i64_to_val",
        "rt_intern_buf",
        "rt_cstr_to_num",
        "rt_slice_chk",
        "rt_sandbox_tick",
        "rt_sb_chk_cap",
        "rt_add2",
        "rt_sub2",
        "rt_mul2",
        "rt_div2",
        "rt_mod2",
        "rt_neg",
        "rt_cmp",
        "rt_cmp_i",
        "rt_b_add",
        "rt_b_sub",
        "rt_b_mul",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_sub_v",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_fxand",
        "rt_b_fxor",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_eq",
        "rt_b_lt",
        "rt_b_gt",
        "rt_b_le",
        "rt_b_ge",
        "rt_b_num_eq",
        "rt_b_cons",
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_cadr",
        "rt_b_cddr",
        "rt_b_caar",
        "rt_b_cdar",
        "rt_b_list",
        "rt_b_append",
        "rt_b_reverse",
        "rt_fbip_reverse",
        "rt_b_nth",
        "rt_b_null",
        "rt_b_not",
        "rt_b_pairp",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_numberp",
        "rt_b_vecp",
        "rt_b_mapp",
        "rt_b_slicep",
        "rt_b_pidp",
        "rt_b_f64p",
        "rt_b_i64_vecp",
        "rt_b_f64_vecp",
        "rt_b_f32_vecp",
        "rt_b_i32_vecp",
        "rt_b_u8_vecp",
        "rt_b_functionp",
        "rt_b_futurep",
        "rt_b_len",
        "rt_b_length",
        "rt_b_elt",
        "rt_b_string_length",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_b_slice_len",
        "rt_b_i64_vec_len",
        "rt_b_f64_vec_len",
        "rt_b_f32_vec_len",
        "rt_b_i32_vec_len",
        "rt_b_u8_vec_len",
        "rt_b_vec",
        "rt_b_vec_ref",
        "rt_b_vec_set",
        "rt_fbip_vec_set",
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_from_list",
        "rt_b_i64_vec_ref",
        "rt_b_i64_vec_set",
        "rt_fbip_i64_vec_set",
        "rt_b_i64_vec_sum",
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_from_list",
        "rt_b_i32_vec_ref",
        "rt_b_i32_vec_set",
        "rt_fbip_i32_vec_set",
        "rt_b_i32_vec_sum",
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_from_list",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_u8_vec_set",
        "rt_fbip_u8_vec_set",
        "rt_b_u8_vec_sum",
        "rt_b_f64_vec_ref",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_string_ref",
        "rt_b_string_append",
        "rt_str_append2",
        "rt_b_string_downcase",
        "rt_b_string_join",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_str_range_eq",
        "rt_b_substring",
        "rt_b_sub",
        "rt_b_slice",
        "rt_b_slice_eq",
        "rt_b_slice_ref",
        "rt_b_slice_to_string",
        "rt_b_slice_to_symbol",
        "rt_str_range_to_str",
        "rt_str_range_to_sym",
        "rt_b_string_to_number",
        "rt_b_number_to_string",
        "rt_b_string_to_symbol",
        "rt_b_symbol_to_string",
        "rt_b_sym",
        "rt_b_bytes_byte",
        "rt_b_bytes_concat",
        "rt_b_bytes_scan_atom",
        "rt_b_bytes_u32",
        "rt_b_bytes_u32_at",
        "rt_b_bytes_u64",
        "rt_b_bytes_u64_at",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_fxmulhi",
        "rt_w1d_val_to_low_u64",
        "rt_w1d_u64_to_val",
        "rt_w1d_i64_to_val",
        "rt_b_u64",
        "rt_b_u64_to_i64",
        "rt_b_u64_not",
        "rt_b_u64_bswap",
        "rt_b_u64_add",
        "rt_b_u64_sub",
        "rt_b_u64_mul",
        "rt_b_u64_mulhi",
        "rt_b_u64_div",
        "rt_b_u64_rem",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_and",
        "rt_b_u64_or",
        "rt_b_u64_xor",
        "rt_b_u64_shl",
        "rt_b_u64_shr",
        "rt_b_u64_sar",
        "rt_b_u64_rotl",
        "rt_b_u64_rotr",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_b_i64_bit_raw",
        "rt_b_i64_popcnt",
        "rt_b_i64_ctz",
        "rt_b_i64_clz",
        "rt_w1d_strbuf_writable",
        "rt_b_bytes_i64_at",
        "rt_b_bytes_patch_u32",
        "rt_b_bytes_write_file",
        "rt_b_make_map",
        "rt_b_map_get_sym_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_has_sym_raw",
        "rt_map_get_str_range",
        "rt_b_read_file",
        "rt_b_read_line",
        "rt_b_write_file",
        "rt_b_write_stdout",
        "rt_b_print_str",
        "rt_b_print_err_str",
        "rt_b_append_file",
        "rt_b_write_elf_raw",
        "rt_b_mmap_file",
        "rt_b_sys_argv",
        "rt_b_cli_args",
        "rt_b_sys_mkdir",
        "rt_b_sys_readdir",
        "rt_b_sys_rename",
        "rt_b_sys_stat",
        "rt_b_sys_lstat",
        "rt_b_sys_readlink",
        "rt_b_sys_getcwd",
        "rt_b_sys_time_ns",
        "rt_b_sys_wall_seconds",
        "rt_b_sys_unlink",
        "rt_b_self",
        "rt_b_send",
        "rt_b_make_pid",
        "rt_b_monitor",
        "rt_b_node_listen",
        "rt_b_unix_accept",
        "rt_b_unix_close",
        "rt_b_unix_connect",
        "rt_b_unix_listen",
        "rt_b_unix_read_line",
        "rt_b_unix_read_line_bounded",
        "rt_b_unix_write",
        "rt_b_unix_write_bounded",
        "rt_b_proc_spawn",
        "rt_b_proc_write",
        "rt_b_proc_read_line",
        "rt_b_proc_wait"
    ], {})

# Audited partial XMM clobber masks for rt_* helpers that touch a bounded subset of XMM/YMMs
# (verified via fixed-point CFG audit of src/xa_rt_*.aln; axpy clobbers xmm0..8 = 511!)
def xav_rt_xmm_partial_map() -> XaiStrIntMap:
    m0 = {}
    m1 = xav_build_mask_map_loop([
        "rt_equal_bool",
        "rt_b_equal",
        "rt_b_assoc",
        "rt_b_member",
        "rt_b_bytes_find_byte",
        "rt_b_u8_vec_find",
        "rt_b_map_get",
        "rt_b_map_get_raw",
        "rt_b_map_get_str_sub",
        "rt_b_map_has",
        "rt_b_map_has_raw",
        "rt_b_map_put",
        "rt_b_map_del",
        "rt_b_map_merge",
        "rt_b_map_from_pairs",
        "rt_fbip_map_put",
        "rt_b_recv",
        "rt_b_recv_timeout"
    ], 3, m0)
    m2 = xav_build_mask_map_loop([
        "rt_b_f64",
        "rt_b_f64_i64",
        "rt_b_f64_add",
        "rt_b_f64_sub",
        "rt_b_f64_mul",
        "rt_b_f64_div",
        "rt_b_f64_sqrt",
        "rt_b_f64_floor",
        "rt_b_f64_ceil",
        "rt_b_f64_trunc",
        "rt_b_f64_eq",
        "rt_b_f64_lt",
        "rt_b_f64_gt",
        "rt_b_f64_to_int",
        "rt_b_f64_to_str",
        "rt_b_int",
        "rt_b_f64_vec_add",
        "rt_b_f64_vec_mul",
        "rt_b_f64_vec_set",
        "rt_fbip_f64_vec_set",
        "rt_b_f64_vec_scale",
        "rt_b_f64_vec_from_list",
        "rt_b_print",
        "rt_b_print_err",
        "rt_b_at",
        "rt_b_put",
        "rt_b_str",
        "rt_b_format_sexp"
    ], 15, m1)
    m3 = map_put(map_put(m2, "rt_b_f64_vec_sum", 31), "rt_b_f64_vec_sum_u", 31)
    m4 = map_put(map_put(m3, "rt_b_f64_vec_dot", 63), "rt_b_f64_vec_dot_u", 63)
    m5 = map_put(m4, "rt_b_bytes_skip_ws", 255)
    m6 = map_put(m5, "rt_b_f64_vec_axpy", 511)
    m7 = map_put(m6, "rt_fbip_f64_vec_axpy", 511)
    return xav_build_mask_map_loop(["rt_b_sha256", "rt_b_hmac_sha256", "rt_b_node_connect"], 2047, m7)

# Tables record passed around: (list strict-noalloc-set rax-only-set cca-set xmm-preserve-set xmm-partial-map)
def xav_make_rt_tables() -> list[Any]:
    return [
        xav_rt_strict_noalloc_set(),
        xav_rt_rax_only_set(),
        xav_rt_cca_preserve_set(),
        xav_rt_xmm_preserve_set(),
        xav_rt_xmm_partial_map()
    ]

# Fallback k-step walk for legacy list-shaped runtime tables.
# local
def xav_rt_tbl_list(rt_tbls, k: int, dflt):
    if (not pairp(rt_tbls)):
        return dflt
    elif (k <= 0):
        return head(rt_tbls)
    else:
        return xav_rt_tbl_list(tail(rt_tbls), al_wrap((k - 1)), dflt)

# Slot `k` of the runtime tables record (O(1) on vec `tbls`, k-step walk on legacy list `rt-tbls`), or `dflt`.
def xav_rt_tbl(rt_tbls, k: int, dflt):
    if vecp(rt_tbls):
        if ((k >= 0) and (k < al_len(rt_tbls))):
            return al_at(rt_tbls, k)
        else:
            return dflt
    else:
        return xav_rt_tbl_list(rt_tbls, k, dflt)

# Return true if `fn-name` is in `mir-nhr` (O(1) cached slot 18 on per-fn vec `rt-tbls`, else map lookup).
def xav_rt_in_nhr_p(rt_tbls, fn_name: str) -> bool:
    if (vecp(rt_tbls) and (al_len(rt_tbls) >= 22)):
        return al_at(rt_tbls, 18)
    else:
        mnhr = xav_rt_tbl(rt_tbls, 5, None)
        return (al_bool((not (mnhr is None))) and al_bool((fn_name in mnhr)))

# Return true if `fn-name` is a bound AIR-L `raw-mv` function (O(1) cached slot 19 on per-fn vec `rt-tbls`).
def xav_rt_in_raw_mv_p(rt_tbls, fn_name: str) -> bool:
    if (vecp(rt_tbls) and (al_len(rt_tbls) >= 22)):
        return al_at(rt_tbls, 19)
    else:
        rm = xav_rt_tbl(rt_tbls, 16, None)
        return (al_bool((not (rm is None))) and al_bool((fn_name in rm)))

# Return true if `fn-name` is in `mir-ipra` (O(1) cached slot 21 on per-fn vec `rt-tbls`).
def xav_rt_in_ipra_p(rt_tbls, fn_name: str) -> bool:
    if (vecp(rt_tbls) and (al_len(rt_tbls) >= 22)):
        return al_at(rt_tbls, 21)
    else:
        mp = xav_rt_tbl(rt_tbls, 13, None)
        return (al_bool((not (mp is None))) and al_bool((fn_name in mp)))

# Convert a register index 0..15 into its single-bit 16-bit mask.
def xav_bit(r: int) -> int:
    return al_wrap((1 << (r & 63)))

# Normalize a callee label: strip "$u" suffix so xfn_12$u resolves to xfn_12
def xav_norm_callee_fn(lbl):
    if (stringp(lbl) and al_truthy(xav_str_ends_with_p(lbl, "$u"))):
        return al_sub(lbl, 0, al_wrap((al_len(lbl) - 2)))
    else:
        return lbl

# True for an indirect call, a direct user-function call, or a closure dispatcher that runs the callee and
# forwards its multi-value return registers (rt_b_funcall tail-jumps into rt_call_clo; rt_b_apply into its apply loop).
def xav_mv_user_call_p(lbl) -> bool:
    return (
        al_bool((lbl is None)) or
        (
            al_equal(lbl, "rt_call_clo") or
            (
                al_equal(lbl, "rt_b_apply") or
                (al_equal(lbl, "rt_b_funcall") or al_bool((not al_truthy(xav_str_starts_with_p(lbl, "rt_")))))
            )
        )
    )

# Returns (values gpr-set-clob gpr-clear-clob xmm-set-clob xmm-clear-clob) for a call target
def xav_call_clobber_masks(lbl, rt_tbls, fn_mv_min: XaiStrIntMap) -> tuple[int, int, int, int]:
    rax_only = (al_at(rt_tbls, 1) if vecp(rt_tbls) else nth(1, rt_tbls))
    cca_set = (al_at(rt_tbls, 2) if vecp(rt_tbls) else nth(2, rt_tbls))
    xmm_pres = (al_at(rt_tbls, 3) if vecp(rt_tbls) else nth(3, rt_tbls))
    xmm_part = (al_at(rt_tbls, 4) if vecp(rt_tbls) else nth(4, rt_tbls))
    if al_truthy(xav_mv_user_call_p(lbl)):
        is_f64abi = (xav_str_ends_with_p(lbl, "$f64") if stringp(lbl) else None)
        mvn0 = (
            al_map_get_or(fn_mv_min, xav_norm_callee_fn(lbl), 1)
            if ((not (lbl is None)) and (not al_truthy(xav_str_starts_with_p(lbl, "rt_"))))
            else 1
        )
        mvn = (1 if (mvn0 > 4) else mvn0)
        gclr = (263 if (mvn >= 4) else (7 if al_num_eq(mvn, 3) else (5 if al_num_eq(mvn, 2) else 1)))
        gset = (4038 & (gclr ^ 65535))
        if al_truthy(is_f64abi):
            return (4039, 0, 65534, 1)
        else:
            return (gset, gclr, 65535, 0)
    elif al_equal(lbl, "rt_apply_tp"):
        return (3014, 1025, 65535, 0)
    elif al_equal(lbl, "rt_x64_wr_slow"):
        return (2048, 1024, 0, 0)
    elif (lbl in rax_only):
        return (0, 1, 0, 0)
    elif (lbl in cca_set):
        return (70, 1, 0, 0)
    elif (lbl in xmm_pres):
        return (4038, 1, 0, 0)
    elif (lbl in xmm_part):
        return (4038, 1, xmm_part.get(lbl), 0)
    elif (xav_amir_vec_scratch_size(lbl) > 0):
        return (4038, 65537, 65535, 0)
    else:
        return (4038, 1, 65535, 0)

# Check that an operand is a valid x86-64 GPR/XMM/YMM register index in 0..15 (an exact fixnum, never an f64).
def xav_reg_ok_p(x) -> bool:
    return ((al_bool((x >= 0)) and al_bool((x <= 15))) if al_truthy(fixnump(x)) else None)

# Check that a displacement or immediate is an exact integer (never an f64) fitting in a signed 32-bit integer.
def xav_i32_ok_p(x) -> bool:
    return (
        (al_bool((x >= -2147483648)) and al_bool((x <= 2147483647)))
        if al_truthy(fixnump(x))
        else None
    )

# Check that a 64-bit immediate is an exact integer (never an f64) within signed/unsigned 64-bit bounds.
def xav_i64_ok_p(x) -> bool:
    return (
        numberp(x) and
        (
            al_bool((not f64p(x))) and
            (al_bool((x >= -9223372036854775808)) and al_bool((x <= 18446744073709551615)))
        )
    )

# Check exact arity and register/immediate classes for the W13-D numeric MIR forms.
def xav_check_fpx_inst(ins, fn_name: str, idx: int, op: int, alen: int) -> str | None:
    s = xav_i2(ins)
    u = xav_i3(ins)
    ok = (
        (lambda __xar_k: (((xav_reg_ok_p(u) if al_truthy(xav_reg_ok_p(s)) else None) if al_num_eq(alen, 4) else None) if al_equal(__xar_k, 215) or al_equal(__xar_k, 216) else ((
            ((al_bool((s >= 0)) and al_bool((s <= 255))) if al_truthy(fixnump(s)) else None)
            if al_num_eq(alen, 3)
            else None
        ) if al_equal(__xar_k, 220) else ((
            (
                ((al_bool((u >= 0)) and al_bool((u <= 255))) if al_truthy(fixnump(u)) else None)
                if al_truthy(xav_reg_ok_p(s))
                else None
            )
            if al_num_eq(alen, 4)
            else None
        ) if al_equal(__xar_k, 221) or al_equal(__xar_k, 223) else ((
            (
                (al_bool(al_num_eq(u, 0)) if al_truthy(fixnump(u)) else None)
                if al_truthy(xav_reg_ok_p(s))
                else None
            )
            if al_num_eq(alen, 4)
            else None
        ) if al_equal(__xar_k, 226) else (xav_reg_ok_p(s) if al_num_eq(alen, 3) else None))))))(op)
        if al_truthy(xav_reg_ok_p(xav_i1(ins)))
        else None
    )
    if al_truthy(ok):
        return None
    else:
        return (fn_name + "@" + str(idx) + ": invalid numeric SIMD operand in op " + str(op))

# Check that a branch, call, or RIP-relative label operand is a non-empty string or numeric ID.
def xav_lbl_operand_ok_p(x) -> bool:
    return ((stringp(x) and al_bool((al_len(x) > 0))) or numberp(x))

# Analysis 1: validate opcode range 0..139, arity, register/immediate bounds, SIB rsp-index ban, and label targets.
def xav_check_inst_bounds[V](ins, fn_name: str, idx: int, local_lbls: dict[str, V], fn_entries: XaiStrSet):
    if (not pairp(ins)):
        return (fn_name + "@" + str(idx) + ": instruction is not a list")
    else:
        op = head(ins)
        alen = xav_list_len(ins)
        if ((not numberp(op)) or (op < 0) or ((op > 139) and (not al_num_eq(op, 142)))):
            return (fn_name + "@" + str(idx) + ": opcode out of range 0..139 (or 142): " + str(op))
        else:
            __xar_case_k = op
            if al_equal(__xar_case_k, 0):
                if (not (al_num_eq(alen, 2) and al_truthy(xav_lbl_operand_ok_p(nth(1, ins))))):
                    return (fn_name + "@" + str(idx) + ": malformed label inst")
                else:
                    lbl = nth(1, ins)
                    if (stringp(lbl) and al_truthy(xav_str_starts_with_p(lbl, "rt_"))):
                        return (fn_name + "@" + str(idx) + ": forbidden rt_* label definition in user/std IR: " + lbl)
                    elif (stringp(lbl) and
                        (al_truthy(xav_str_ends_with_p(lbl, "$u")) or
                            al_truthy(xav_str_ends_with_p(lbl, "_body")) or
                            al_truthy(xav_str_ends_with_p(lbl, "_ret")) or
                            al_truthy(xav_is_tg_sublabel_p(lbl))) and
                        (not (al_equal(lbl, fn_name) or
                            al_equal(lbl, (fn_name + "$u")) or
                            al_equal(lbl, (fn_name + "_body")) or
                            al_equal(lbl, (fn_name + "_ret")) or
                            al_truthy(xav_str_starts_with_p(lbl, (fn_name + "_tg")))))):
                        return (fn_name + "@" + str(idx) + ": foreign sublabel inside " + fn_name + ": " + lbl)
                    else:
                        return None
            elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 139):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid reg-reg operand in op " + str(op))
            elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 261):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid reg-mem operand/disp in op " + str(op))
            elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 136):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid mem-reg operand/disp in op " + str(op))
            elif al_equal(__xar_case_k, 4):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i64_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid mov-ri operand/imm64")
            elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
                if (not (al_num_eq(alen, 3) and
                    al_truthy(xav_valid_cc_p(xav_i1(ins))) and
                    al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))))):
                    return (fn_name + "@" + str(idx) + ": invalid jcc condition/label in op " + str(op))
                else:
                    tgt = xav_i2(ins)
                    k = xav_lbl_key(tgt)
                    if ((k in local_lbls) or al_truthy(xav_trap_label_p(tgt))):
                        return None
                    else:
                        return (fn_name + "@" + str(idx) + ": jcc target neither local nor known trap: " + str(tgt))
            elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
                if (not (al_num_eq(alen, 2) and al_truthy(xav_lbl_operand_ok_p(xav_i1(ins))))):
                    return (fn_name + "@" + str(idx) + ": invalid jmp label in op " + str(op))
                else:
                    tgt = xav_i1(ins)
                    k = xav_lbl_key(tgt)
                    if ((k in local_lbls) or
                        (k in fn_entries) or
                        (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "rt_")))):
                        return None
                    else:
                        return (fn_name + "@" + str(idx) + ": jmp target neither local nor valid fn entry/rt_*: " + str(tgt))
            elif al_equal(__xar_case_k, 9):
                if (not (al_num_eq(alen, 2) and al_truthy(xav_lbl_operand_ok_p(xav_i1(ins))))):
                    return (fn_name + "@" + str(idx) + ": invalid call label")
                else:
                    tgt = xav_i1(ins)
                    k = xav_lbl_key(tgt)
                    if ((k in fn_entries) or (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "rt_")))):
                        return None
                    else:
                        return (fn_name + "@" + str(idx) + ": call target not a valid fn entry or rt_* helper: " + str(tgt))
            else:
                return xav_check_inst_operands(ins, fn_name, idx, op, alen)

# Analysis 1 operand checks for immediate ALU, rip-relative, push/pop, shift/rotate and SIB opcodes.
# local
def xav_check_inst_operands(ins, fn_name: str, idx: int, op, alen: int):
    __xar_case_k = op
    if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 70):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            al_truthy(xav_i32_ok_p(xav_i2(ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid alu/gs imm32 operand in op " + str(op))
    elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            al_truthy(xav_lbl_operand_ok_p(xav_i2(ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid rip-load operand in op " + str(op))
    elif al_equal(__xar_case_k, 17):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_lbl_operand_ok_p(xav_i1(ins))) and
            al_truthy(xav_reg_ok_p(xav_i2(ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid mov-ripr operand")
    elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236) or al_equal(__xar_case_k, 238):
        if (al_num_eq(alen, 2) and al_truthy(xav_reg_ok_p(xav_i1(ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid unary reg operand in op " + str(op))
    elif al_equal(__xar_case_k, 20):
        if (al_num_eq(alen, 2) and al_truthy(xav_i32_ok_p(xav_i1(ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid push-i imm32")
    elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 103) or al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 237) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        if al_num_eq(alen, 1):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": unexpected operands on 0-arg op " + str(op))
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            numberp(xav_i2(ins)) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 63)):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": shift immediate out of 0..63 in op " + str(op))
    elif al_equal(__xar_case_k, 137):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            numberp(xav_i2(ins)) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 31)):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": rotate immediate out of 0..31 in op 137")
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120):
        if (not (al_num_eq(alen, 4) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins))))):
            return (fn_name + "@" + str(idx) + ": invalid SIB load regs in op " + str(op))
        elif al_num_eq(nth(3, ins), 4):
            return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + str(op))
        else:
            return None
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45):
        if (not (al_num_eq(alen, 4) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins))))):
            return (fn_name + "@" + str(idx) + ": invalid SIB store regs in op " + str(op))
        elif al_num_eq(nth(2, ins), 4):
            return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + str(op))
        else:
            return None
    else:
        return xav_check_inst_operands_b(ins, fn_name, idx, op, alen)

# Analysis 1 operand checks for mov-mi64, data pseudo-ops, gs:/cmov/imul-rri and VEX opcodes; others are unhandled.
# local
def xav_check_inst_operands_b(ins, fn_name: str, idx: int, op, alen: int):
    __xar_case_k = op
    if al_equal(__xar_case_k, 142):
        if (al_num_eq(alen, 4) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_i32_ok_p(nth(2, ins))) and
            al_truthy(xav_i32_ok_p(nth(3, ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid mov-mi64 operand")
    elif al_equal(__xar_case_k, 46):
        if (al_num_eq(alen, 2) and numberp(nth(1, ins))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid quad-data")
    elif al_equal(__xar_case_k, 47):
        if (al_num_eq(alen, 2) and al_truthy(xav_lbl_operand_ok_p(nth(1, ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid quad-label")
    elif al_equal(__xar_case_k, 48):
        if (al_num_eq(alen, 2) and (stringp(nth(1, ins)) or (numberp(nth(1, ins)) and (nth(1, ins) >= 0)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid ascii pseudo")
    elif al_equal(__xar_case_k, 49):
        if (al_num_eq(alen, 2) and numberp(nth(1, ins)) and (nth(1, ins) >= 0)):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid zero-bytes pseudo")
    elif al_equal(__xar_case_k, 71):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_i32_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid mov-gsr operand")
    elif al_equal(__xar_case_k, 76):
        if (al_num_eq(alen, 4) and
            al_truthy(xav_valid_cc_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid cmovcc operand")
    elif al_equal(__xar_case_k, 77):
        if (al_num_eq(alen, 4) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_i32_ok_p(nth(3, ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid imul-rri operand")
    elif al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131):
        if ((al_num_eq(alen, 4) or
                (al_num_eq(alen, 5) and (al_num_eq(op, 110) or al_num_eq(op, 125)) and al_equal(nth(4, ins), 0))) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid VEX yyy operand in op " + str(op))
    elif al_equal(__xar_case_k, 112):
        if (al_num_eq(alen, 4) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            numberp(nth(3, ins)) and
            (nth(3, ins) >= 0) and
            (nth(3, ins) <= 255)):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid vextractf128 operand/imm8")
    else:
        return (fn_name + "@" + str(idx) + ": unhandled opcode " + str(op))

# Recognize param-type-guard sublabel "<fn>_tg<digits>"
def xav_is_tg_sublabel_p(lbl: str) -> bool:
    pos = string_find(lbl, "_tg", 0)
    if (pos < 0):
        return None
    else:
        after = al_wrap((pos + 3))
        n = al_len(lbl)
        return (xav_all_digits_p(lbl, after, n) if (after < n) else None)

# Index function instructions into map (idx -> ins), lbl-to-idx map, local-lbls list, block-starts set
# Return true if an instruction terminates a basic block (branch, jump, ret, jmp-r, or trap call).
def xav_is_term_inst_p(ins: list[Any]) -> bool:
    op = head(ins)
    return (
        True
        if al_num_eq(op, 5)
        else (
            True
            if al_num_eq(op, 6)
            else (
                True
                if al_num_eq(op, 7)
                else (
                    True
                    if al_num_eq(op, 8)
                    else (
                        True
                        if al_num_eq(op, 21)
                        else (
                            True
                            if al_num_eq(op, 60)
                            else ((xav_trap_label_p(xav_i1(ins)) if pairp(tail(ins)) else None) if al_num_eq(op, 9) else None)
                        )
                    )
                )
            )
        )
    )

# True when MIR instruction `ins` (opcode `op`) can consume unsigned upper bounds: a jump-table dispatch or table
# address (`lea-rip` of an `xjtbl_*` label, whose loads are bounded), a staged-array call, or a multi-value count store.
# local
def xav_inst_needs_ubnd_p(ins: list[Any], op: int) -> bool:
    if al_num_eq(op, 60):
        return True
    elif al_num_eq(op, 15):
        l = xav_i2(ins)
        return (xav_str_contains_p(l, "xjtbl_") if stringp(l) else None)
    elif al_num_eq(op, 71):
        return al_equal(xav_i1(ins), 216)
    elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and pairp(tail(ins)) and pairp(tail(tail(ins)))):
        tgt = xav_i2(ins)
        return (
            (
                True
                if al_equal(tgt, "rt_call_clo")
                else (True if al_equal(tgt, "rt_f16_widen_v") else xav_rt_variadic_name_p(tgt))
            )
            if stringp(tgt)
            else None
        )
    elif ((al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) and pairp(tail(ins))):
        tgt = xav_i1(ins)
        return (
            (
                True
                if al_equal(tgt, "rt_call_clo")
                else (True if al_equal(tgt, "rt_f16_widen_v") else xav_rt_variadic_name_p(tgt))
            )
            if stringp(tgt)
            else None
        )
    else:
        return None

# True when MIR instruction `ins` (opcode `op`) can read `cd.ptr60` or distinguish `'nfx` from `'nfx-nil`
# (`cmp-ri`, whose `r != 7` edge clears a nil-only `nfx` (xav-nonnil-guard-edge), `and-rr`, non-tag `and-ri`, lock RMW,
# GPR->XMM, XMM/YMM loads, `mov-ripr`, writable-TC `mov-gsr`, or `'tcb` base load `gs:[0]`).
# local
def xav_inst_needs_ptr60_p(ins: list[Any], op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 259):
        return True
    elif al_equal(__xar_case_k, 31):
        return (
            (
                (
                    (lambda imm: al_bool((not (numberp(imm) and (imm >= 0) and (imm <= 7)))))(xav_i2(ins))
                    if pairp(tail(tail(ins)))
                    else None
                )
                if (not al_equal(xav_i1(ins), 4))
                else None
            )
            if pairp(tail(ins))
            else None
        )
    elif al_equal(__xar_case_k, 70):
        return (pairp(tail(ins)) and (pairp(tail(tail(ins))) and al_equal(xav_i2(ins), 0)))
    elif al_equal(__xar_case_k, 71):
        return (
            (
                lambda off:
                    (
                        numberp(off) and
                        (
                            (al_bool((off < 232)) and al_bool((al_wrap((off + 8)) > 216))) or
                            (al_bool((off < 336)) and al_bool((al_wrap((off + 8)) > 328)))
                        )
                    )
            )(xav_i1(ins))
            if pairp(tail(ins))
            else None
        )
    else:
        return None

# True when MIR instruction `ins` (opcode `op`) reads the closure CFI or fuel state of Section 9d (a static CFI sink):
# an indirect call or jump, a sandbox fuel store, or a direct transfer to a closure-taking runtime routine
# (xav-amir-cfi-rt-kind). A function with no such sink and no direct transfer into an r10-reading closure body is
# verified with fail-closed constant CFI slots (xav-amir-verify-fn), so no CFI word is computed for it.
# local
def xav_inst_needs_cfi_p(ins: list[Any], op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
        return True
    elif al_equal(__xar_case_k, 71):
        return (pairp(tail(ins)) and al_equal(xav_i1(ins), 328))
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
        return (
            pairp(tail(ins)) and
            (pairp(tail(tail(ins))) and al_bool((xav_amir_cfi_rt_kind(xav_i2(ins)) > 0)))
        )
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9):
        return (pairp(tail(ins)) and al_bool((xav_amir_cfi_rt_kind(xav_i1(ins)) > 0)))
    else:
        return None

# Single-pass CFG builder: builds flat block-range vector `(cons start end)`, block count, `l2b`, label list, packed
# need bits (bit 0 = `need-ubnd`, bit 1 = `need-ptr60`, bit 2 = the static CFI sink flag `need-cfi`,
# xav-inst-needs-cfi-p), the user function entries whose exact address a lea-rip takes (`erefs`) and the
# `(idx . lbl)` static closure records it takes (`crefs`, xav-sclo-roots), without intermediate
# `bstarts`/`l2i`/`i2b` sorting.
def xav_index_fn_loop(insts: list[Any], idx: int, cur_start: int, nb: int, prev_term: bool, bacc: list[Any], l2b: XaiStrIntMap, llist: list[Any], nf_bits: int, erefs: list[Any], crefs: list[Any]) -> list[Any]:
    if (insts is None):
        has_tail = al_bool((cur_start < idx))
        bacc2 = (cons(cons(cur_start, idx), bacc) if al_truthy(has_tail) else bacc)
        nb2 = (al_wrap((nb + 1)) if al_truthy(has_tail) else nb)
        return [
            idx,
            vec(*reverse(bacc2)),
            nb2,
            l2b,
            reverse(llist),
            al_bool((not al_num_eq((nf_bits & 1), 0))),
            al_bool((not al_num_eq((nf_bits & 2), 0))),
            al_bool((not al_num_eq((nf_bits & 4), 0))),
            erefs,
            crefs
        ]
    else:
        ins = head(insts)
        op = head(ins)
        is_lbl = (al_bool(al_num_eq(op, 0)) and pairp(tail(ins)))
        new_blk = ((is_lbl if al_truthy(is_lbl) else prev_term) if (idx > cur_start) else None)
        bacc1 = (cons(cons(cur_start, idx), bacc) if al_truthy(new_blk) else bacc)
        nb1 = (al_wrap((nb + 1)) if al_truthy(new_blk) else nb)
        cs1 = (idx if al_truthy(new_blk) else cur_start)
        l2b1 = (map_put(l2b, xav_lbl_key(xav_i1(ins)), nb1) if al_truthy(is_lbl) else l2b)
        llist1 = (cons(xav_i1(ins), llist) if al_truthy(is_lbl) else llist)
        term_p = xav_is_term_inst_p(ins)
        nf1 = (
            (nf_bits | 1)
            if (al_num_eq((nf_bits & 1), 0) and al_truthy(xav_inst_needs_ubnd_p(ins, op)))
            else nf_bits
        )
        nf2 = ((nf1 | 2) if (al_num_eq((nf1 & 2), 0) and al_truthy(xav_inst_needs_ptr60_p(ins, op))) else nf1)
        nf3 = ((nf2 | 4) if (al_num_eq((nf2 & 4), 0) and al_truthy(xav_inst_needs_cfi_p(ins, op))) else nf2)
        lrip = (
            al_bool(al_num_eq(op, 15)) and
            (pairp(tail(ins)) and (pairp(tail(tail(ins))) and stringp(xav_i2(ins))))
        )
        er1 = (
            cons(xav_i2(ins), erefs)
            if (al_truthy(lrip) and
                (string_find(xav_i2(ins), "xfn", 0) >= 0) and
                (al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xfn_")) or
                    al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xfn:"))))
            else erefs
        )
        cr1 = (
            cons(cons(idx, xav_i2(ins)), crefs)
            if (al_truthy(lrip) and
                (string_find(xav_i2(ins), "xclo", 0) >= 0) and
                al_truthy(xav_sclo_lbl_p(xav_i2(ins))))
            else crefs
        )
        return xav_index_fn_loop(tail(insts), al_wrap((idx + 1)), cs1, nb1, term_p, bacc1, l2b1, llist1, nf3, er1, cr1)

# Build O(1) instruction vector, flat block vector, block count, `l2b` map, label list, `need-ubnd`, `need-ptr60`, the
# static CFI sink flag, the lea-rip user entry references and the lea-rip static closure records (xav-index-fn-loop)
# in one pass: (n imap bvec nb l2b llist need-ubnd need-ptr60 need-cfi erefs crefs).
def xav_index_fn(insts: list[Any]) -> list[Any]:
    res = xav_index_fn_loop(insts, 0, 0, 0, None, None, {}, None, 0, None, None)
    return [
        nth(0, res),
        vec(*insts),
        nth(1, res),
        nth(2, res),
        nth(3, res),
        nth(4, res),
        nth(5, res),
        nth(6, res),
        nth(7, res),
        nth(8, res),
        nth(9, res)
    ]

# Check if jmp-r at last-idx is a case jump-table dispatch:
# Pattern: (15 base "...Lctbl_<tid>") followed by (44 dst base idx) followed by (60 dst)
# Returns jump-table label string or nil
def xav_jtbl_label_at(imap: XaiInstVec, start_idx: int, last_idx: int, dst_reg: int):
    if (al_wrap((last_idx - start_idx)) < 2):
        return None
    else:
        i1 = al_at(imap, al_wrap((last_idx - 1)))
        i2 = al_at(imap, al_wrap((last_idx - 2)))
        if (al_num_eq(head(i1), 44) and
            al_num_eq(xav_i1(i1), dst_reg) and
            al_num_eq(head(i2), 15) and
            al_num_eq(xav_i1(i2), xav_i2(i1)) and
            stringp(xav_i2(i2)) and
            al_truthy(xav_str_contains_p(xav_i2(i2), ".Lctbl_"))):
            return xav_i2(i2)
        else:
            return None

# Given tlbl = "<pfx>.Lctbl_<tid>", collect all local block IDs matching "<pfx>.Lcta_<tid>_" or "<pfx>.Lctd_<tid>"
def xav_collect_jtbl_succs_loop(llist: list[Any], arm_pfx: str, def_lbl: str, l2b: XaiStrIntMap, acc: XaiIntList) -> XaiIntList:
    if (llist is None):
        return acc
    else:
        lbl = head(llist)
        if (stringp(lbl) and (al_truthy(xav_str_starts_with_p(lbl, arm_pfx)) or al_equal(lbl, def_lbl))):
            b = l2b.get(xav_lbl_key(lbl))
            return xav_collect_jtbl_succs_loop(tail(llist), arm_pfx, def_lbl, l2b, cons(b, acc))
        else:
            return xav_collect_jtbl_succs_loop(tail(llist), arm_pfx, def_lbl, l2b, acc)

# Resolve a case jump-table label (.Lctbl_<tid>) to all matching local arm (.Lcta_) and default (.Lctd_) blocks.
def xav_jtbl_succs(tlbl: str, llist: list[Any], l2b: XaiStrIntMap) -> XaiIntList:
    pos = string_find(tlbl, ".Lctbl_", 0)
    pfx = al_sub(tlbl, 0, pos)
    tid = al_sub(tlbl, al_wrap((pos + 7)), al_len(tlbl))
    arm_pfx = (pfx + ".Lcta_" + tid + "_")
    def_lbl = (pfx + ".Lctd_" + tid)
    return xav_collect_jtbl_succs_loop(llist, arm_pfx, def_lbl, l2b, None)

# Compute successors of block b: (values succs is-jtbl-p fall-err)
# Rejects any reachable fallthrough off the end of a function (b == nb - 1)!
def xav_block_succs(b: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str):
    br = al_at(bmap, b)
    s = head(br)
    e = tail(br)
    last_idx = al_wrap((e - 1))
    ins = al_at(imap, last_idx)
    op = head(ins)
    has_fall = al_bool((al_wrap((b + 1)) < nb))
    fall = ([al_wrap((b + 1))] if al_truthy(has_fall) else None)
    if (al_num_eq(op, 7) or al_num_eq(op, 8)):
        k = xav_lbl_key(xav_i1(ins))
        if (k in l2b):
            return ([l2b.get(k)], None, None)
        else:
            return (None, None, None)
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        if (not al_truthy(has_fall)):
            return (None, None, (fn_name + "@" + str(last_idx) + ": conditional branch falls off end of function without ret/jmp/trap"))
        else:
            k = xav_lbl_key(xav_i2(ins))
            if (k in l2b):
                return (cons(l2b.get(k), fall), None, None)
            else:
                return (fall, None, None)
    elif al_num_eq(op, 21):
        return (None, None, None)
    elif al_num_eq(op, 60):
        tlbl = xav_jtbl_label_at(imap, s, last_idx, xav_i1(ins))
        if (tlbl is None):
            return (None, None, None)
        else:
            js = xav_jtbl_succs(tlbl, llist, l2b)
            if (js is None):
                return (None, None, None)
            else:
                return (js, True, None)
    elif (al_num_eq(op, 9) and al_truthy(xav_trap_label_p(xav_i1(ins)))):
        return (None, None, None)
    else:
        if (not al_truthy(has_fall)):
            return (None, None, (fn_name + "@" + str(last_idx) + ": control falls off end of function without ret/jmp/trap"))
        else:
            return (fall, None, None)

# Rows `(KEY PRED (add EDGE ...) (remove EDGE ...))`: KEY an AIR-L op or terminator, or `(fn KIND)` for a
# function-level emission owned by no occurrence; PRED names the backend predicate under which the row applies.
def xav_x64_lower_edges() -> list[Any]:
    return [
        ["l.sdiv", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
        ["l.udiv", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
        ["l.srem", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
        ["l.urem", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
        ["l.alloc", sym("always"), [sym("add"), [sym("call"), "rt_alloc"]], [sym("remove")]],
        [
            "l.alloc.fill",
            sym("always"),
            [sym("add"), [sym("call"), "rt_alloc"], [sym("call"), "rt_rem_slot"]],
            [sym("remove")]
        ],
        ["l.store.wb", sym("always"), [sym("add"), [sym("call"), "rt_rem_slot"]], [sym("remove")]],
        [
            "h.clo.new",
            sym("always"),
            [sym("add"), [sym("call"), "rt_alloc_clo"], [sym("call"), "rt_rem_slot"]],
            [sym("remove")]
        ],
        ["call.clo", sym("always"), [sym("add"), [sym("call"), "rt_call_clo"]], [sym("remove")]],
        ["h.mv.call", sym("always"), [sym("add"), [sym("call"), "rt_call_clo"]], [sym("remove")]],
        ["h.arena.enter", sym("always"), [sym("add"), [sym("call"), "rt_arena_enter"]], [sym("remove")]],
        ["h.arena.exit", sym("one-value"), [sym("add"), [sym("call"), "rt_arena_exit"]], [sym("remove")]],
        [
            "h.arena.exit",
            sym("multi-value"),
            [sym("add"), [sym("call"), "rt_arena_exit_mv"]],
            [sym("remove")]
        ],
        ["h.catch.enter", sym("always"), [sym("add"), [sym("call"), "rt_err_catch_depth"]], [sym("remove")]],
        [
            "call.rt",
            sym("rt-in-nursery-1x1"),
            [sym("add")],
            [sym("remove"), [sym("call"), "rt_w1d_in_nursery"]]
        ],
        [
            "call.rt",
            sym("rt-vec-writable-1x1"),
            [sym("add"), [sym("call"), "rt_x64_wr_slow"]],
            [sym("remove"), [sym("call"), "rt_w1d_vec_writable"]]
        ],
        [
            "call.rt",
            sym("rt-hash-seed-0x1"),
            [sym("add")],
            [sym("remove"), [sym("call"), "rt_w1d_hash_seed"]]
        ],
        [
            "br",
            sym("fused-writable-probe"),
            [sym("add"), [sym("call"), "rt_x64_wr_slow"]],
            [sym("remove"), [sym("call"), "rt_w1d_in_nursery"], [sym("call"), "rt_w1d_vec_writable"]]
        ],
        ["tailcall.clo", sym("unguarded"), [sym("add"), [sym("call"), "rt_call_clo"]], [sym("remove")]],
        [
            "tailcall.clo",
            sym("guarded"),
            [
                sym("add"),
                [sym("call"), "rt_call_clo"],
                [sym("tail"), "rt_tail_guard"],
                [sym("call"), "rt_tail_guard_chk"]
            ],
            [sym("remove")]
        ],
        ["tailcall", sym("self-unguarded"), [sym("add")], [sym("remove"), [sym("tail"), "F"]]],
        [
            "tailcall",
            sym("guarded"),
            [sym("add"), [sym("addr"), "F"], [sym("tail"), "rt_tail_guard"]],
            [sym("remove"), [sym("tail"), "F"]]
        ],
        ["tailcall.u", sym("self-unguarded"), [sym("add")], [sym("remove"), [sym("tail"), "F"]]],
        [
            "tailcall.u",
            sym("guarded"),
            [sym("add"), [sym("addr"), "F"], [sym("tail"), "rt_tail_guard"]],
            [sym("remove"), [sym("tail"), "F"]]
        ],
        ["tailcall.rt", sym("self-unguarded"), [sym("add")], [sym("remove"), [sym("tail"), "F"]]],
        [
            "tailcall.rt",
            sym("guarded"),
            [sym("add"), [sym("addr"), "F"], [sym("tail"), "rt_tail_guard"]],
            [sym("remove"), [sym("tail"), "F"]]
        ],
        [
            "tailcall.rt",
            sym("variadic"),
            [sym("add"), [sym("call"), "F"], [sym("call"), "rt_tail_guard_chk"]],
            [sym("remove"), [sym("tail"), "F"]]
        ],
        ["trap", sym("type"), [sym("add"), [sym("call"), "rt_err_type"]], [sym("remove")]],
        ["trap", sym("pair"), [sym("add"), [sym("call"), "rt_err_pair"]], [sym("remove")]],
        ["trap", sym("int"), [sym("add"), [sym("call"), "rt_err_not_num"]], [sym("remove")]],
        ["trap", sym("i64"), [sym("add"), [sym("call"), "rt_err_i64_val"]], [sym("remove")]],
        ["trap", sym("bounds"), [sym("add"), [sym("call"), "rt_prim_oob"]], [sym("remove")]],
        ["trap", sym("arity"), [sym("add"), [sym("call"), "rt_err_arity"]], [sym("remove")]],
        ["trap", sym("overflow"), [sym("add"), [sym("call"), "rt_err_i64raw_ovf"]], [sym("remove")]],
        ["trap", sym("cap"), [sym("add"), [sym("call"), "rt_sb_cap_err"]], [sym("remove")]],
        ["trap", sym("stack"), [sym("add"), [sym("call"), "rt_sb_stack_err"]], [sym("remove")]],
        ["trap", sym("fuel"), [sym("add"), [sym("call"), "rt_sandbox_fuel_err"]], [sym("remove")]],
        ["trap", sym("oom"), [sym("add"), [sym("call"), "rt_gc_oom"]], [sym("remove")]],
        ["trap", sym("user"), [sym("add"), [sym("call"), "rt_b_error"]], [sym("remove")]],
        ["unreachable", sym("always"), [sym("add"), [sym("call"), "rt_err_type"]], [sym("remove")]],
        ["h.catch-ret", sym("values-0-1"), [sym("add"), [sym("tail"), "rt_unwind_return"]], [sym("remove")]],
        [
            "h.catch-ret",
            sym("values-n"),
            [sym("add"), [sym("cjmp"), "rt_unwind_return"], [sym("call"), "rt_arena_unwind_to"]],
            [sym("remove")]
        ],
        [
            [sym("fn"), sym("prologue")],
            sym("stack-guard"),
            [sym("add"), [sym("cjmp"), "rt_sb_stack_err"]],
            [sym("remove")]
        ],
        [
            [sym("fn"), sym("prologue")],
            sym("frame-above-i32"),
            [sym("add"), [sym("tail"), "rt_sb_stack_err"]],
            [sym("remove")]
        ],
        [
            [sym("fn"), sym("prologue")],
            sym("sandbox-fuel"),
            [sym("add"), [sym("cjmp"), "rt_sandbox_fuel_err"]],
            [sym("remove")]
        ],
        [
            [sym("fn"), sym("loop-header")],
            sym("sandbox-fuel-frameless"),
            [sym("add"), [sym("cjmp"), "rt_sandbox_fuel_err"]],
            [sym("remove")]
        ],
        [
            [sym("fn"), sym("loop-header")],
            sym("sandbox-fuel-framed"),
            [sym("add"), [sym("call"), "rt_sandbox_fuel_err"]],
            [sym("remove")]
        ]
    ]

# Runtime names the x86-64 selectors only compare and never emit as an edge: the syscall name table, the `nogc` /
# `nhr` / `tco-rt-ok` whitelists, the noreturn-label predicate, the stack-guard matcher, name-prefix tests and the JIT-only init.
def xav_x64_lower_edge_non_edges() -> list[Any]:
    return [
        "rt_sigaction",
        "rt_",
        "rt_err_",
        "rt_arena_",
        "rt_fatal_str",
        "rt_prim_oob_val",
        "rt_map_get_str_range",
        "rt_ffi_memset",
        "rt_equal_bool",
        "rt_b_recv_stash_put",
        "rt_b_map_has_sym_raw",
        "rt_b_map_has_raw",
        "rt_b_map_has",
        "rt_b_map_get_sym_raw",
        "rt_b_map_get_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_b_map_get",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_mod",
        "rt_b_fx_div",
        "rt_b_fx_add",
        "rt_b_equal",
        "rt_w1d_strbuf_writable",
        "rt_w2s_jit_init_freeze",
        "rt_sha1_blocks_shani",
        "rt_alloc_slow",
        "rt_b_cons"
    ]

# RW data words the lowering reads RIP-relative (CPU feature flags): data references, never code-item edges.
def xav_x64_lower_edge_data_syms() -> list[Any]:
    return [
        "rt_has_fsgsbase",
        "rt_has_avx2_fma",
        "rt_has_f16c",
        "rt_has_sse41",
        "rt_has_avx512vl_dq",
        "rt_hash_seed"
    ]

# True for a well-formed edge `(KIND CALLEE)` of the lowering edge table.
# local
def xav_x64_edge_ok_p(e) -> bool:
    return (
        pairp(e) and
        (
            al_bool(al_num_eq(xav_list_len(e), 2)) and
            (
                stringp(nth(1, e)) and
                (
                    al_eq(head(e), sym("call")) or
                    (al_eq(head(e), sym("tail")) or (al_eq(head(e), sym("cjmp")) or al_eq(head(e), sym("addr"))))
                )
            )
        )
    )

# True when every element of `es` is a well-formed edge.
# local
def xav_x64_edges_ok_p(es) -> bool:
    if (es is None):
        return True
    elif al_truthy(xav_x64_edge_ok_p(head(es))):
        return xav_x64_edges_ok_p(tail(es))
    else:
        return None

# First malformed row of the lowering edge table as a diagnostic, or "" when every row is well formed.
def xav_x64_lower_edges_err(rows: list[Any]) -> str:
    if (rows is None):
        return ""
    else:
        r = head(rows)
        if (pairp(r) and
            al_num_eq(xav_list_len(r), 4) and
            (stringp(nth(0, r)) or pairp(nth(0, r))) and
            symbolp(nth(1, r)) and
            pairp(nth(2, r)) and
            al_eq(head(nth(2, r)), sym("add")) and
            al_truthy(xav_x64_edges_ok_p(tail(nth(2, r)))) and
            pairp(nth(3, r)) and
            al_eq(head(nth(3, r)), sym("remove")) and
            al_truthy(xav_x64_edges_ok_p(tail(nth(3, r)))) and
            (pairp(tail(nth(2, r))) or pairp(tail(nth(3, r))))):
            return xav_x64_lower_edges_err(tail(rows))
        else:
            return ("malformed x86-64 lowering edge row: " + str(r))

# Callee names of every edge in `es` onto `acc`.
# local
def xav_x64_edge_names(es, acc):
    if (es is None):
        return acc
    else:
        return xav_x64_edge_names(tail(es), cons(nth(1, head(es)), acc))

# Every runtime name the table accounts for (row add / remove callees, non-edges, data symbols), for the static scan.
def xav_x64_lower_edge_names(rows: list[Any], acc) -> list[Any]:
    if (rows is None):
        return append(acc, xav_x64_lower_edge_non_edges(), xav_x64_lower_edge_data_syms())
    else:
        return xav_x64_lower_edge_names(tail(rows), xav_x64_edge_names(tail(nth(2, head(rows))), xav_x64_edge_names(tail(nth(3, head(rows))), acc)))

