# [Alien pure view (python) | 66 fns, 0 structs | 38 effectful]
# effects: sys-exec=23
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Options vec (16 slots):
# 0:manifest 1:out-elf 2:compiler 3:cache-dir 4:workers 5:bss-size 6:json 7:self-test 8:target 9:tc-mode 10:verify-ir
# 11:fp-contract ("", "off" or "fast") 12:o2 (bool) 13:acr-mode ("", "acr" or "acr-coop")
# 14:a64-lse ("", "on" or "off") 15:a64-dotprod ("", "on" or "off")
# Encode raw string bytes as lowercase hex for collision-free embedding in build-mode cache keys.
# local
def xal_hex_encode_loop(s: str, i: int, n: int, acc: XalStrlist) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        b = al_at(s, i)
        return xal_hex_encode_loop(s, al_wrap((i + 1)), n, cons(xalj_hex_nibble((b & 15)), cons(xalj_hex_nibble(((b >> 4) & 15)), acc)))

# True when `s` contains any ASCII control byte (< 32 or DEL) unsafe in `--debug-prefix-map`.
# local
def xal_dbg_ctrl_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif ((al_at(s, i) < 32) or al_num_eq(al_at(s, i), 127)):
        return True
    else:
        return xal_dbg_ctrl_p(s, al_wrap((i + 1)), n)

# Replace or set the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
# local
def xal_tc_set_prefix(cur: str, pfx: str) -> str:
    p = string_find(cur, "+", 0)
    if (p < 0):
        return pfx
    else:
        return (pfx + al_sub(cur, p, al_len(cur)))

# Return the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
# local
def xal_tc_get_prefix(cur: str) -> str:
    p = string_find(cur, "+", 0)
    if (p < 0):
        return cur
    else:
        return al_sub(cur, 0, p)

# Construct the default CLI options vector expected by xal-parse-cli (slot 4 = 0 selects auto-scaled workers).
# local
def xal_default_cli_opts() -> list[Any]:
    return ["", "", "", "", 0, 180224, None, None, "x86_64-linux", "", None, "", None, "", "", ""]

# Parse alien-link CLI flags, validating target, worker count (0..64), BSS size, optimization, ACR, debug, and typecheck mode.
def xal_parse_cli(args: XalStrlist, opts: list[Any]):
    if (al_len(opts) < 11):
        return (None, "Internal error: xal-parse-cli requires an 11-slot options vector")
    elif (args is None):
        tcm = al_at(opts, 9)
        tgt = al_at(opts, 8)
        if ((string_find(tcm, "+dmap:", 0) >= 0) and (string_find(tcm, "+dbg", 0) < 0)):
            return (None, "CLI error: --debug-prefix-map requires -g")
        elif ((not al_equal(al_vec_get_or(opts, 13, ""), "")) and
            (not (al_equal(tgt, "x86_64-linux") or al_equal(tgt, "aarch64-linux")))):
            return (None, ("CLI error: --acr / --acr-coop is not supported on --target " + tgt + " in alien-link"))
        else:
            return (opts, None)
    else:
        flag = head(args)
        rem = tail(args)
        if (al_equal(flag, "--help") or al_equal(flag, "-h")):
            return (sym("help"), None)
        elif al_equal(flag, "--self-test"):
            return xal_parse_cli(rem, map_put(opts, 7, True))
        elif al_equal(flag, "--json"):
            return xal_parse_cli(rem, map_put(opts, 6, True))
        elif al_equal(flag, "--verify-ir"):
            return xal_parse_cli(rem, map_put(opts, 10, True))
        elif (al_equal(flag, "-O2") or al_equal(flag, "--O2")):
            if (al_len(opts) < 14):
                return (None, "Internal error: -O2 requires a 14-slot options vector")
            elif al_equal(al_at(opts, 13), "acr-coop"):
                return (None, "CLI error: --acr-coop cannot be combined with -O2")
            else:
                return xal_parse_cli(rem, map_put(opts, 12, True))
        elif al_equal(flag, "--acr"):
            if (al_len(opts) < 14):
                return (None, "Internal error: --acr requires a 14-slot options vector")
            elif al_equal(al_at(opts, 13), "acr-coop"):
                return (None, "CLI error: --acr cannot be combined with --acr-coop")
            else:
                return xal_parse_cli(rem, map_put(opts, 13, "acr"))
        elif al_equal(flag, "--acr-coop"):
            if (al_len(opts) < 14):
                return (None, "Internal error: --acr-coop requires a 14-slot options vector")
            elif al_equal(al_at(opts, 13), "acr"):
                return (None, "CLI error: --acr-coop cannot be combined with --acr")
            elif al_truthy(al_at(opts, 12)):
                return (None, "CLI error: --acr-coop cannot be combined with -O2")
            else:
                return xal_parse_cli(rem, map_put(opts, 13, "acr-coop"))
        elif (al_equal(flag, "--fp-contract=fast") or al_equal(flag, "--fp-contract=off")):
            if (al_len(opts) < 12):
                return (None, "Internal error: --fp-contract requires a 12-slot options vector")
            else:
                return xal_parse_cli(rem, map_put(opts, 11, al_sub(flag, 14, al_len(flag))))
        elif (al_equal(flag, "--a64-lse") or al_equal(flag, "--no-a64-lse")):
            if (al_len(opts) < 15):
                return (None, "Internal error: --a64-lse requires a 15-slot options vector")
            else:
                return xal_parse_cli(rem, map_put(opts, 14, ("on" if al_equal(flag, "--a64-lse") else "off")))
        elif (al_equal(flag, "--a64-dotprod") or al_equal(flag, "--no-a64-dotprod")):
            if (al_len(opts) < 16):
                return (None, "Internal error: --a64-dotprod requires a 16-slot options vector")
            else:
                return xal_parse_cli(rem, map_put(opts, 15, ("on" if al_equal(flag, "--a64-dotprod") else "off")))
        elif al_equal(flag, "--strict-types"):
            if al_equal(xal_tc_get_prefix(al_at(opts, 9)), "notc"):
                return (None, "CLI error: --strict-types cannot be combined with --no-typecheck")
            else:
                return xal_parse_cli(rem, map_put(opts, 9, xal_tc_set_prefix(al_at(opts, 9), "strict")))
        elif al_equal(flag, "--no-typecheck"):
            if al_equal(xal_tc_get_prefix(al_at(opts, 9)), "strict"):
                return (None, "CLI error: --strict-types cannot be combined with --no-typecheck")
            else:
                return xal_parse_cli(rem, map_put(opts, 9, xal_tc_set_prefix(al_at(opts, 9), "notc")))
        elif (al_equal(flag, "-g") or al_equal(flag, "--debug-info")):
            cur = al_at(opts, 9)
            return xal_parse_cli(rem, map_put(opts, 9, (cur if (string_find(cur, "+dbg", 0) >= 0) else (cur + "+dbg"))))
        elif al_equal(flag, "--debug-prefix-map"):
            if (rem is None):
                return (None, "Missing value for --debug-prefix-map")
            else:
                v = head(rem)
                if (string_find(v, "=", 0) <= 0):
                    return (None, ("Invalid --debug-prefix-map (expected OLD=NEW with non-empty OLD): " + v))
                elif al_truthy(xal_dbg_ctrl_p(v, 0, al_len(v))):
                    return (None, "Invalid --debug-prefix-map (control characters are not allowed)")
                else:
                    return xal_parse_cli(tail(rem), map_put(opts, 9, (al_at(opts, 9) + "+dmap:" + xal_hex_encode_loop(v, 0, al_len(v), None))))
        elif al_equal(flag, "--manifest"):
            if (rem is None):
                return (None, "Missing value for --manifest")
            else:
                return xal_parse_cli(tail(rem), map_put(opts, 0, head(rem)))
        elif (al_equal(flag, "--out-elf") or al_equal(flag, "--out")):
            if (rem is None):
                return (None, ("Missing value for " + flag))
            else:
                return xal_parse_cli(tail(rem), map_put(opts, 1, head(rem)))
        elif al_equal(flag, "--compiler"):
            if (rem is None):
                return (None, "Missing value for --compiler")
            else:
                return xal_parse_cli(tail(rem), map_put(opts, 2, head(rem)))
        elif al_equal(flag, "--cache-dir"):
            if (rem is None):
                return (None, "Missing value for --cache-dir")
            else:
                return xal_parse_cli(tail(rem), map_put(opts, 3, head(rem)))
        elif al_equal(flag, "--target"):
            if (rem is None):
                return (None, "Missing value for --target")
            else:
                ntgt = xal_norm_target(head(rem))
                if al_truthy(ntgt):
                    return xal_parse_cli(tail(rem), map_put(opts, 8, ntgt))
                else:
                    return (None, ("Invalid --target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " + head(rem)))
        elif al_equal(flag, "--workers"):
            if (rem is None):
                return (None, "Missing value for --workers")
            else:
                w, ok = xal_parse_uint_slice(head(rem), 0, al_len(head(rem)))
                if (al_truthy(ok) and (w >= 0) and (w <= 64)):
                    return xal_parse_cli(tail(rem), map_put(opts, 4, w))
                else:
                    return (None, ("Invalid --workers (must be 0..64): " + head(rem)))
        elif al_equal(flag, "--bss-size"):
            if (rem is None):
                return (None, "Missing value for --bss-size")
            else:
                b, ok = xal_parse_uint_slice(head(rem), 0, al_len(head(rem)))
                if (al_truthy(ok) and (b >= 0) and (b <= 268435456)):
                    return xal_parse_cli(tail(rem), map_put(opts, 5, b))
                else:
                    return (None, ("Invalid --bss-size (must be 0..268435456): " + head(rem)))
        else:
            return (None, ("Unknown argument: " + flag))

# Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte for JSON escaping.
def xalj_hex_nibble(v: int) -> str:
    if (v < 10):
        return bytes_byte(al_wrap((48 + v)))
    else:
        return bytes_byte(al_wrap((87 + v)))

# Escape a special or invalid byte into its JSON string escape sequence.
def xalj_json_esc_char(cc: int) -> str:
    if al_num_eq(cc, 92):
        return "\\\\"
    elif al_num_eq(cc, 34):
        return "\\\""
    elif al_num_eq(cc, 10):
        return "\\n"
    elif al_num_eq(cc, 13):
        return "\\r"
    elif al_num_eq(cc, 9):
        return "\\t"
    else:
        return ("\\u00" + xalj_hex_nibble(((cc >> 4) & 15)) + xalj_hex_nibble((cc & 15)))

# Check whether byte i is in bounds and within the UTF-8 continuation range [lo, hi].
def xalj_cont_at_p(s: str, i: int, n: int, lo: int, hi: int) -> bool:
    return (al_bool((i < n)) and (al_bool((al_at(s, i) >= lo)) and al_bool((al_at(s, i) <= hi))))

# Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
# byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
# surrogate, > U+10FFFF, truncated, lone continuation).
def xalj_utf8_len(s: str, i: int, n: int) -> int:
    c = al_at(s, i)
    if ((c >= 194) and (c <= 223)):
        if al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 191)):
            return 2
        else:
            return 0
    elif al_num_eq(c, 224):
        if (al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 160, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif al_num_eq(c, 237):
        if (al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 159)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif ((c >= 225) and (c <= 239)):
        if (al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif al_num_eq(c, 240):
        if (al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 144, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    elif al_num_eq(c, 244):
        if (al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 143)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    elif ((c >= 241) and (c <= 243)):
        if (al_truthy(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xalj_cont_at_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    else:
        return 0

# Valid UTF-8 passes through unchanged; every byte of an invalid sequence
# becomes \u00XX; quote, backslash and controls are escaped.
def xalj_json_esc_loop(s: str, i: int, n: int, seg: int, acc: XalStrlist) -> str:
    if (i >= n):
        acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return bytes_concat(reverse(acc2))
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32)):
                acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
                return xalj_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xalj_json_esc_char(cc), acc2))
            else:
                return xalj_json_esc_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            ul = xalj_utf8_len(s, i, n)
            if (ul > 0):
                return xalj_json_esc_loop(s, al_wrap((i + ul)), n, seg, acc)
            else:
                acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
                return xalj_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xalj_json_esc_char(cc), acc2))

# Wrapper delegating JSON string escaping to the UTF-8-aware xalj-json-esc-loop.
def xal_json_esc_loop(s: str, i: int, n: int, acc: XalStrlist) -> str:
    return xalj_json_esc_loop(s, i, n, i, acc)

# Format a string as a double-quoted JSON string literal.
def xal_json_str(s: str) -> str:
    return bytes_concat(["\"", xal_json_esc_loop(s, 0, al_len(s), None), "\""])

# Format a Lisp boolean as JSON 'true' or 'false'.
def xal_json_bool(b: bool) -> str:
    if al_truthy(b):
        return "true"
    else:
        return "false"

# True when `tgt` uses the archive/object-cache build summary schema (Darwin, iOS, iOS-Sim, Win64).
# local
def xal_ext_summary_target_p(tgt: str) -> bool:
    return (
        al_equal(tgt, "aarch64-apple-darwin") or
        (
            al_equal(tgt, "aarch64-apple-ios") or
            (al_equal(tgt, "aarch64-apple-ios-sim") or al_equal(tgt, "x86_64-pc-windows-msvc"))
        )
    )

# Print pretty-printed JSON build statistics (object/archive for Apple/Win64, whole-program -g ELF, or XAO ELF for Linux).
# !caps: !io
def xal_print_build_json(st: list[Any]):
    tgt = al_vec_get_or(st, 25, "")
    if al_equal(tgt, "linux-dbg-elf"):
        return print(
            bytes_concat(
                [
                    "{\n",
                    "  \"target\": ",
                    xal_json_str(al_vec_get_or(st, 26, "")),
                    ",\n",
                    "  \"cache_mode\": \"whole_program_dbg_elf\",\n",
                    "  \"out_elf\": ",
                    xal_json_str(al_at(st, 0)),
                    ",\n",
                    "  \"manifest\": ",
                    xal_json_str(al_at(st, 1)),
                    ",\n",
                    "  \"compiler\": ",
                    xal_json_str(al_at(st, 2)),
                    ",\n",
                    "  \"cache_dir\": ",
                    xal_json_str(al_at(st, 3)),
                    ",\n",
                    "  \"total_modules\": ",
                    str(al_at(st, 4)),
                    ",\n",
                    "  \"elf_hit\": ",
                    xal_json_bool(al_at(st, 11)),
                    ",\n",
                    "  \"hits\": ",
                    str(al_at(st, 7)),
                    ",\n",
                    "  \"misses\": ",
                    str(al_at(st, 8)),
                    ",\n",
                    "  \"scan_ms\": ",
                    xal_fmt_ms10(al_at(st, 13)),
                    ",\n",
                    "  \"compile_ms\": ",
                    xal_fmt_ms10(al_at(st, 14)),
                    ",\n",
                    "  \"link_ms\": ",
                    xal_fmt_ms10(al_at(st, 16)),
                    ",\n",
                    "  \"total_ms\": ",
                    xal_fmt_ms10(al_at(st, 17)),
                    ",\n",
                    "  \"elf_bytes\": ",
                    str(al_at(st, 18)),
                    "\n",
                    "}"
                ]
            )
        )
    elif al_truthy(xal_ext_summary_target_p(tgt)):
        return print(
            bytes_concat(
                [
                    "{\n",
                    "  \"target\": ",
                    xal_json_str(tgt),
                    ",\n",
                    "  \"out_path\": ",
                    xal_json_str(al_at(st, 0)),
                    ",\n",
                    "  \"manifest\": ",
                    xal_json_str(al_at(st, 1)),
                    ",\n",
                    "  \"compiler\": ",
                    xal_json_str(al_at(st, 2)),
                    ",\n",
                    "  \"cache_dir\": ",
                    xal_json_str(al_at(st, 3)),
                    ",\n",
                    "  \"total_modules\": ",
                    str(al_at(st, 4)),
                    ",\n",
                    "  \"mod_parse_hits\": ",
                    str(al_at(st, 7)),
                    ",\n",
                    "  \"mod_parse_misses\": ",
                    str(al_at(st, 8)),
                    ",\n",
                    "  \"obj_hit\": ",
                    xal_json_bool(al_at(st, 11)),
                    ",\n",
                    "  \"scan_ms\": ",
                    xal_fmt_ms10(al_at(st, 13)),
                    ",\n",
                    "  \"compile_ms\": ",
                    xal_fmt_ms10(al_at(st, 14)),
                    ",\n",
                    "  \"link_ms\": ",
                    xal_fmt_ms10(al_at(st, 16)),
                    ",\n",
                    "  \"total_ms\": ",
                    xal_fmt_ms10(al_at(st, 17)),
                    ",\n",
                    "  \"out_bytes\": ",
                    str(al_at(st, 18)),
                    ",\n",
                    "  \"obj_bytes\": ",
                    str(al_at(st, 19)),
                    ",\n",
                    "  \"link_plan\": ",
                    xal_json_str(al_vec_get_or(st, 26, "")),
                    "\n",
                    "}"
                ]
            )
        )
    else:
        return print(
            bytes_concat(
                [
                    "{\n",
                    "  \"out_elf\": ",
                    xal_json_str(al_at(st, 0)),
                    ",\n",
                    "  \"manifest\": ",
                    xal_json_str(al_at(st, 1)),
                    ",\n",
                    "  \"compiler\": ",
                    xal_json_str(al_at(st, 2)),
                    ",\n",
                    "  \"cache_dir\": ",
                    xal_json_str(al_at(st, 3)),
                    ",\n",
                    "  \"total_objects\": ",
                    str(al_at(st, 4)),
                    ",\n",
                    "  \"user_objects\": ",
                    str(al_at(st, 5)),
                    ",\n",
                    "  \"include_stdlib\": ",
                    xal_json_bool(al_at(st, 6)),
                    ",\n",
                    "  \"hits\": ",
                    str(al_at(st, 7)),
                    ",\n",
                    "  \"misses\": ",
                    str(al_at(st, 8)),
                    ",\n",
                    "  \"user_hits\": ",
                    str(al_at(st, 9)),
                    ",\n",
                    "  \"user_misses\": ",
                    str(al_at(st, 10)),
                    ",\n",
                    "  \"rt_hit\": ",
                    xal_json_bool(al_at(st, 11)),
                    ",\n",
                    "  \"stdlib_hit\": ",
                    xal_json_bool(al_at(st, 12)),
                    ",\n",
                    "  \"scan_ms\": ",
                    xal_fmt_ms10(al_at(st, 13)),
                    ",\n",
                    "  \"compile_ms\": ",
                    xal_fmt_ms10(al_at(st, 14)),
                    ",\n",
                    "  \"load_ms\": ",
                    xal_fmt_ms10(al_at(st, 15)),
                    ",\n",
                    "  \"link_ms\": ",
                    xal_fmt_ms10(al_at(st, 16)),
                    ",\n",
                    "  \"total_ms\": ",
                    xal_fmt_ms10(al_at(st, 17)),
                    ",\n",
                    "  \"elf_bytes\": ",
                    str(al_at(st, 18)),
                    ",\n",
                    "  \"code_bytes\": ",
                    str(al_at(st, 19)),
                    ",\n",
                    "  \"data_bytes\": ",
                    str(al_at(st, 20)),
                    ",\n",
                    "  \"symbols\": ",
                    str(al_at(st, 21)),
                    ",\n",
                    "  \"exports\": ",
                    str(al_at(st, 22)),
                    ",\n",
                    "  \"rel32\": ",
                    str(al_at(st, 23)),
                    ",\n",
                    "  \"rel64\": ",
                    str(al_at(st, 24)),
                    "\n",
                    "}"
                ]
            )
        )

# Print a concise single-line human-readable build summary with size, cache hits, and stage timings.
# !caps: !io
def xal_print_build_text(st: list[Any]):
    tgt = al_vec_get_or(st, 25, "")
    if al_equal(tgt, "linux-dbg-elf"):
        return print(
            bytes_concat(
                [
                    "Built ",
                    al_at(st, 0),
                    " (",
                    str(al_at(st, 18)),
                    " B, ",
                    str(al_at(st, 4)),
                    " modules, whole-program -g ELF cache ",
                    ("hit" if al_truthy(al_at(st, 11)) else "miss"),
                    ") in ",
                    xal_fmt_ms10(al_at(st, 17)),
                    " ms (scan=",
                    xal_fmt_ms10(al_at(st, 13)),
                    ", compile=",
                    xal_fmt_ms10(al_at(st, 14)),
                    ", link=",
                    xal_fmt_ms10(al_at(st, 16)),
                    ")"
                ]
            )
        )
    elif al_truthy(xal_ext_summary_target_p(tgt)):
        return print(
            bytes_concat(
                [
                    "Built ",
                    al_at(st, 0),
                    " (",
                    str(al_at(st, 18)),
                    " B, ",
                    str(al_at(st, 4)),
                    " modules, parse cache ",
                    str(al_at(st, 7)),
                    "/",
                    str(al_at(st, 4)),
                    " hits, obj=",
                    ("hit" if al_truthy(al_at(st, 11)) else "miss"),
                    ") in ",
                    xal_fmt_ms10(al_at(st, 17)),
                    " ms (scan=",
                    xal_fmt_ms10(al_at(st, 13)),
                    ", compile=",
                    xal_fmt_ms10(al_at(st, 14)),
                    ", link=",
                    xal_fmt_ms10(al_at(st, 16)),
                    ")"
                ]
            )
        )
    else:
        return print(
            bytes_concat(
                [
                    "Built ",
                    al_at(st, 0),
                    " (",
                    str(al_at(st, 18)),
                    " B, ",
                    str(al_at(st, 5)),
                    " engines, cache ",
                    str(al_at(st, 7)),
                    "/",
                    str(al_at(st, 4)),
                    " hits) in ",
                    xal_fmt_ms10(al_at(st, 17)),
                    " ms (scan=",
                    xal_fmt_ms10(al_at(st, 13)),
                    ", compile=",
                    xal_fmt_ms10(al_at(st, 14)),
                    ", load=",
                    xal_fmt_ms10(al_at(st, 15)),
                    ", link=",
                    xal_fmt_ms10(al_at(st, 16)),
                    ")"
                ]
            )
        )

# Self-test verifying XAO1 symbol escaping/unescaping (including empty \e and special bytes) across XAO7 round-trips.
def xal_st_name_escape():
    txt = ("XAO1 o_esc_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e;\"|#:,é% 0\n" + "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT a\\sb xclo:a\\sb @cdata+0 1\nEXPORT \\e xclo: @cdata+0 1\nEND\n")
    o1, e1 = xal_parse_xao1(txt)
    if al_truthy(e1):
        return ("name-escape parse: " + e1)
    else:
        defs = al_at(o1, 7)
        q1, d1 = xal_decode_xao2(xal_encode_xao2(o1))
        if al_truthy(d1):
            return ("name-escape XAO7 round trip: " + d1)
        else:
            s1 = xal_serialize_xao1(q1)
            if (string_find(s1, "TEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e", 0) < 0):
                return "name-escape: serializer did not re-escape names"
            elif (string_find(s1, "EXPORT \\e xclo: ", 0) < 0):
                return "name-escape: empty name not re-escaped"
            else:
                o2, e2 = xal_parse_xao1(s1)
                if (al_truthy(e2) or (not al_equal(al_at(o2, 7), defs))):
                    return "name-escape: serialize/parse round trip differs"
                else:
                    _o3, e3 = xal_parse_xao1("XAO1 o_bad_\nTEXT_DEF xfn:a\\q 0\nEND\n")
                    if (e3 is None):
                        return "name-escape: malformed escape accepted"
                    else:
                        return None

# Cache identity self-tests: SHA-256 keys, key sensitivity, old-format caches ignored, stale temp reaping
# Check that a string is a 64-character lowercase hexadecimal SHA-256 digest.
def xal_st_hex_ok_p(h: str) -> bool:
    return (al_bool(al_num_eq(al_len(h), 64)) and al_equal(h, string_downcase(h)))

# Self-test verifying SHA-256 content keys, manifest key sensitivity, length-prefixed multi-hashing, scanner-version sig invalidation, and bumped cache filenames.
def xal_st_cache_checks_1():
    src_a = "(def f () 1)"
    ha = xal_hash16(src_a)
    fa = [[0, "m/a.aln", 12, 7, ha]]
    fb = [[0, "m/a.aln", 12, 7, xal_hash16("(def f () 2)")]]
    k1 = xal_manifest_key("ck", fa)
    k2 = xal_manifest_key("ck", fb)
    k3 = xal_manifest_key("ck2", fa)
    eh = xal_sig_entry_hash(ha)
    sum_cur = xal_scan_summary(src_a, 12, 7, ha)
    sum_stale = [
        12,
        7,
        ha,
        al_at(sum_cur, 3),
        al_at(sum_cur, 4),
        al_at(sum_cur, 5),
        al_at(sum_cur, 6),
        al_at(sum_cur, 7),
        al_at(sum_cur, 8),
        al_at(sum_cur, 9),
        al_at(sum_cur, 10)
    ]
    b_stale = xal_enc_sig_entries(["m/a.aln"], map_put({}, "m/a.aln", sum_stale), [bytes_u32(1), "XSG8"])
    m_stale = xal_dec_sig_entries(b_stale, 8, al_len(b_stale), 1, {})
    b_cur = xal_enc_sig_entries(["m/a.aln"], map_put({}, "m/a.aln", sum_cur), [bytes_u32(1), "XSG8"])
    m_cur = xal_dec_sig_entries(b_cur, 8, al_len(b_cur), 1, {})
    p_stale = xal_prep_sources(["m/a.aln"], fa, m_stale, None, None, {}, None)
    p_cur = xal_prep_sources(["m/a.aln"], fa, m_cur, None, None, {}, None)
    if (not (al_equal(xal_hash16("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") and
        al_equal(xal_sha256_hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") and
        al_equal(xal_hash8("abc"), "ba7816bf"))):
        return "cache self-test: unexpected SHA-256 hex encoding"
    elif (not (al_truthy(xal_valid_plan_path_p("/cache/object.xao2", "/cache")) and
        al_truthy(xal_valid_plan_path_p("/cache/.object", "/cache/")) and
        al_truthy(xal_valid_plan_path_p("nested/object.xao2", ".")) and
        (not al_truthy(xal_valid_plan_path_p("/cache2/object.xao2", "/cache"))) and
        (not al_truthy(xal_valid_plan_path_p("/cache/nested/object.xao2", "/cache"))) and
        (not al_truthy(xal_valid_plan_path_p("/cache/..", "/cache/"))) and
        (not al_truthy(xal_valid_plan_path_p("/cache/", "/cache"))) and
        (not al_truthy(xal_valid_plan_path_p("/object.xao2", "."))) and
        (not al_truthy(xal_valid_plan_path_p("nested//object.xao2", "."))) and
        (not al_truthy(xal_valid_plan_path_p("nested/", "."))) and
        (not al_truthy(xal_valid_plan_path_p(("object" + bytes_byte(0)), "."))))):
        return "cache self-test: plan path validation mismatch"
    elif (not al_truthy(xal_st_hex_ok_p(k1))):
        return "cache self-test: manifest key is not a 256-bit hex digest"
    elif al_equal(k1, k2):
        return "cache self-test: manifest key unchanged after a one-byte source change"
    elif al_equal(k1, k3):
        return "cache self-test: manifest key ignores the compiler key"
    elif al_equal(xal_hash16("(def f () 1)"), xal_hash16("(def f () 2)")):
        return "cache self-test: source hash ignores a one-byte change"
    elif al_equal(xal_hash16_multi(["ab", "c"]), xal_hash16_multi(["a", "bc"])):
        return "cache self-test: multi-key encoding is ambiguous"
    elif ((not al_truthy(xal_st_hex_ok_p(eh))) or al_equal(eh, ha)):
        return "cache self-test: sig entry hash did not mix scanner version"
    elif ((not al_num_eq(al_len(al_at(p_stale, 2)), 0)) or
        (not al_num_eq(xal_list_len(al_at(p_stale, 3)), 1))):
        return "cache self-test: stale pre-versioning XSG8 entry was not invalidated"
    elif ((not al_num_eq(al_len(al_at(p_cur, 2)), 1)) or (not (al_at(p_cur, 3) is None))):
        return "cache self-test: current-version XSG8 entry did not hit"
    elif al_equal(xal_plan_file_name(), "_plan_v1.bin"):
        return "cache self-test: plan cache format not bumped"
    elif al_equal(xal_sig_file_name(), "_sigs_v5.bin"):
        return "cache self-test: sig cache format not bumped"
    else:
        return None

# Self-test verifying private cache dir validation, stale .tmp_ reaping, legacy-format cleanup, and preservation of user files.
# !caps: (!fs !exec !try)
def xal_st_cache_dir_checks(td: str):
    old_t = xal_path_join(td, ".tmp_mall_123.aln")
    new_t = xal_path_join(td, ".tmp_mall_456.aln")
    keep = xal_path_join(td, "keep_x.xao2")
    oldp = xal_path_join(td, "_plan_v1.bin")
    olds = xal_path_join(td, "_sigs_v5.bin")
    oldo = xal_path_join(td, "mod_0123456789abcdef.xao2")
    newo = xal_path_join(td, ("mod_" + xal_hash16("k") + ".xao2"))
    w6 = xa_try((lambda : bytes_write_file("x", oldo, 384)))
    look = xal_path_join(td, "notes_0123456789abcdef.xao2")
    look2 = xal_path_join(td, "_sigs_v3.bin")
    orph = xal_path_join(td, "xif_0123456789abcdef.xif.mac")
    wl = xa_try((lambda : bytes_write_file("user", look, 384)))
    wl2 = xa_try((lambda : bytes_write_file("user", look2, 384)))
    wm = xa_try((lambda : bytes_write_file("m", orph, 384)))
    wm1 = xa_try((lambda : bytes_write_file("m", (oldp + ".mac"), 384)))
    wm2 = xa_try((lambda : bytes_write_file("m", (olds + ".mac"), 384)))
    wm3 = xa_try((lambda : bytes_write_file("m", (oldo + ".mac"), 384)))
    w7 = xa_try((lambda : bytes_write_file("x", newo, 384)))
    mk = xal_path_join(td, ".alien-cache-marker")
    w8 = xa_try((lambda : bytes_write_file("marker", mk, 384)))
    w1 = xa_try((lambda : bytes_write_file("x", old_t, 384)))
    w2 = xa_try((lambda : bytes_write_file("x", new_t, 384)))
    w3 = xa_try((lambda : bytes_write_file("x", keep, 384)))
    w4 = xa_try((lambda : bytes_write_file("XPL1garbage-garbage-garbage-garbage", oldp, 384)))
    w5 = xa_try((lambda : bytes_write_file("XSG6garbage", olds, 384)))
    _t = sys_exec(["/usr/bin/touch", "-d", "3 hours ago", old_t, keep], "")
    if (not (al_eq(al_at(w1, 0), sym("ok")) and
        al_eq(al_at(w2, 0), sym("ok")) and
        al_eq(al_at(w3, 0), sym("ok")) and
        al_eq(al_at(w4, 0), sym("ok")) and
        al_eq(al_at(w5, 0), sym("ok")) and
        al_eq(al_at(w6, 0), sym("ok")) and
        al_eq(al_at(w7, 0), sym("ok")) and
        al_eq(al_at(w8, 0), sym("ok")) and
        al_eq(al_at(wl, 0), sym("ok")) and
        al_eq(al_at(wl2, 0), sym("ok")) and
        al_eq(al_at(wm, 0), sym("ok")) and
        al_eq(al_at(wm1, 0), sym("ok")) and
        al_eq(al_at(wm2, 0), sym("ok")) and
        al_eq(al_at(wm3, 0), sym("ok")))):
        return "cache self-test: cannot create fixtures"
    elif (xal_prepare_cache_dir(td) is None):
        return "cache self-test: private cache dir rejected"
    elif al_truthy(sys_stat(old_t)):
        return "cache self-test: stale .tmp_ file was not reaped"
    elif (sys_stat(new_t) is None):
        return "cache self-test: fresh .tmp_ file was reaped"
    elif (sys_stat(keep) is None):
        return "cache self-test: non-temp cache file was reaped"
    elif al_truthy(sys_stat(oldp)):
        return "cache self-test: old-format plan file was not removed"
    elif al_truthy(sys_stat(olds)):
        return "cache self-test: old-format sig file was not removed"
    elif al_truthy(sys_stat(oldo)):
        return "cache self-test: old-format 16-hex object was not removed"
    elif al_truthy(sys_stat((oldp + ".mac"))):
        return "cache self-test: old-format plan sidecar was left behind"
    elif al_truthy(sys_stat((olds + ".mac"))):
        return "cache self-test: old-format sig sidecar was left behind"
    elif al_truthy(sys_stat((oldo + ".mac"))):
        return "cache self-test: old-format object sidecar was left behind"
    elif al_truthy(sys_stat(orph)):
        return "cache self-test: orphan old-format sidecar was not removed"
    elif (sys_stat(look) is None):
        return "cache self-test: look-alike user .xao2 without sidecar was deleted"
    elif (sys_stat(look2) is None):
        return "cache self-test: look-alike user _sigs_v3.bin without sidecar was deleted"
    elif (sys_stat(newo) is None):
        return "cache self-test: current-format 64-hex object was removed"
    elif (sys_stat(mk) is None):
        return "cache self-test: Makefile .alien-cache-marker was removed"
    else:
        key = "0123456789abcdef0123456789abcdef0123456789abcdef"
        sg = xa_try((lambda : xal_load_sig_cache(key, xal_path_join(td, xal_sig_file_name()))))
        pl = xa_try((lambda : xal_try_load_plan(key, xal_path_join(td, xal_plan_file_name()), xal_hash16("m"), td)))
        if (not (al_eq(al_at(sg, 0), sym("ok")) and al_num_eq(xal_list_len(map_keys(al_at(sg, 1))), 0))):
            return "cache self-test: old-format sig cache was not ignored"
        elif (not al_eq(al_at(pl, 0), sym("ok"))):
            return "cache self-test: old-format plan cache was not ignored"
        else:
            return None

# A refused (group-writable or symlinked/traversal) cache dir must be left untouched: no reaping or subdir creation.
# !caps: (!io !fs !exec !try)
def xal_st_refused_dir_check(td: str):
    bad = xal_path_join(td, "refused")
    t1 = xal_path_join(bad, ".tmp_old_1.aln")
    o1 = xal_path_join(bad, "_plan_v1.bin")
    victim = xal_path_join(td, "refused_sym_victim")
    exsub = xal_path_join(victim, "existing_sub")
    reald = xal_path_join(td, "refused_real_dir")
    symc = xal_path_join(td, "refused_sym_cache")
    dang = xal_path_join(td, "refused_dang_sym")
    _m = sys_exec(["/bin/mkdir", "-m", "770", bad], "")
    _mv = sys_exec(["/bin/mkdir", "-m", "700", victim], "")
    _me = sys_exec(["/bin/mkdir", "-m", "700", exsub], "")
    _mr = sys_exec(["/bin/mkdir", "-m", "700", reald], "")
    _ln = sys_exec(["/bin/ln", "-s", "--", victim, symc], "")
    _lnd = sys_exec(["/bin/ln", "-s", "--", xal_path_join(victim, "nonexistent"), dang], "")
    w1 = xa_try((lambda : bytes_write_file("x", t1, 384)))
    w2 = xa_try((lambda : bytes_write_file("x", o1, 384)))
    _t = sys_exec(["/usr/bin/touch", "-d", "3 hours ago", t1], "")
    _c = sys_exec(["/bin/chmod", "770", bad], "")
    exe = head(sys_argv())
    comp = xal_path_join(td, "refused_sym_fake_comp")
    src = xal_path_join(td, "refused_sym_u.aln")
    man = xal_path_join(td, "refused_sym_m.manifest")
    wc = xa_try((lambda : bytes_write_file("fake", comp, 448)))
    ws = xa_try((lambda : bytes_write_file("(def main () 0)\n", src, 384)))
    wm = xa_try((lambda : bytes_write_file((src + "\n"), man, 384)))
    out_ex = xal_path_join(td, "refused_sym_out.elf")
    r_cwd = sys_exec(
        [
            "/bin/sh",
            "-c",
            "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
            "_",
            symc,
            exe,
            "--manifest",
            man,
            "--out-elf",
            out_ex,
            "--compiler",
            comp,
            "--cache-dir",
            "rel_sub"
        ],
        ""
    )
    r_cwd_ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
            "_",
            symc,
            exe,
            "--manifest",
            man,
            "--out-elf",
            out_ex,
            "--compiler",
            comp,
            "--cache-dir",
            "existing_sub"
        ],
        ""
    )
    pf_sym = (
        lambda st, _d, _k, _s, _si:
            st
    )(*(xal_preflight_build(xal_path_join(symc, "existing_sub"), out_ex)))
    pf_dot = (
        lambda st, _d, _k, _s, _si:
            st
    )(*(xal_preflight_build(xal_path_join(td, "refused_real_dir/../refused_sym_cache/existing_sub"), out_ex)))
    if (not (al_eq(al_at(w1, 0), sym("ok")) and
        al_eq(al_at(w2, 0), sym("ok")) and
        al_eq(al_at(wc, 0), sym("ok")) and
        al_eq(al_at(ws, 0), sym("ok")) and
        al_eq(al_at(wm, 0), sym("ok")))):
        return "refused-dir self-test: cannot create fixtures"
    elif al_truthy(xal_prepare_cache_dir(bad)):
        return "refused-dir self-test: group-writable cache dir was accepted"
    elif (sys_stat(t1) is None):
        return "refused-dir self-test: stale .tmp_ file deleted in a refused dir"
    elif (sys_stat(o1) is None):
        return "refused-dir self-test: old-format file deleted in a refused dir"
    elif al_truthy(xal_prepare_cache_dir(symc)):
        return "refused-dir self-test: direct symlink cache dir was accepted"
    elif al_truthy(xal_prepare_cache_dir(xal_path_join(symc, "sub"))):
        return "refused-dir self-test: child of symlink cache dir was accepted"
    elif al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_sym_cache/sub"))):
        return "refused-dir self-test: ghost/../sym_cache/sub traversal was accepted"
    elif al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_sym_cache/.."))):
        return "refused-dir self-test: ghost/../sym_cache/.. traversal was accepted"
    elif al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_dang_sym/.."))):
        return "refused-dir self-test: ghost/../dang_sym/.. dangling symlink traversal was accepted"
    elif al_truthy(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_dang_sym/../sub"))):
        return "refused-dir self-test: ghost/../dang_sym/../sub dangling symlink traversal was accepted"
    elif (not al_eq(pf_sym, sym("bad-cache"))):
        return "refused-dir self-test: xal-preflight-build accepted existing 0700 dir under symlink parent"
    elif (not al_eq(pf_dot, sym("bad-cache"))):
        return "refused-dir self-test: xal-preflight-build accepted real_dir/../sym_cache/existing_sub"
    elif al_num_eq(head(r_cwd), 0):
        return "refused-dir self-test: relative --cache-dir in symlinked CWD was accepted"
    elif al_num_eq(head(r_cwd_ex), 0):
        return "refused-dir self-test: relative existing --cache-dir in symlinked CWD was accepted"
    elif al_truthy(sys_stat(xal_path_join(victim, "sub"))):
        return "refused-dir self-test: sub dir created inside symlink target"
    elif al_truthy(sys_stat(xal_path_join(victim, "rel_sub"))):
        return "refused-dir self-test: rel_sub created inside symlink target via CWD"
    else:
        return None

# Self-test assertion requiring xal-output-cache-alias to reject an aliased output path with the expected diagnostic.
# !caps: (!fs-ro !exec !try)
def xal_st_alias_expect_hit(label: str, out: str, cdir, kfile, pfile, sdir, want_sub: str):
    hit, err = xal_output_cache_alias(out, cdir, kfile, pfile, sdir)
    if al_truthy(err):
        return ("cache-alias self-test (" + label + "): unexpected check error: " + err)
    elif (hit is None):
        return ("cache-alias self-test (" + label + "): aliased output was accepted: " + out)
    elif (string_find(hit, want_sub, 0) < 0):
        return ("cache-alias self-test (" + label + "): expected '" + want_sub + "' in: " + hit)
    else:
        return None

# Self-test assertion requiring xal-output-cache-alias to accept a valid non-aliasing output path.
# !caps: (!fs-ro !exec !try)
def xal_st_alias_expect_ok(label: str, out: str, cdir, kfile, pfile, sdir):
    hit, err = xal_output_cache_alias(out, cdir, kfile, pfile, sdir)
    if al_truthy(err):
        return ("cache-alias self-test (" + label + "): unexpected check error: " + err)
    elif al_truthy(hit):
        return ("cache-alias self-test (" + label + "): valid output rejected: " + hit)
    else:
        return None

# End-to-end CLI self-test asserting that alien-link rejects an aliased --out-elf before writing or staging.
# !caps: !exec
def xal_st_cli_alias_reject(label: str, exe: str, kf, man: str, comp: str, cdir: str, out: str, want_sub: str):
    cmd = (
        [
            "/usr/bin/env",
            ("ALIEN_XAO_KEY_FILE=" + kf),
            exe,
            "--manifest",
            man,
            "--out-elf",
            out,
            "--compiler",
            comp,
            "--cache-dir",
            cdir
        ]
        if al_truthy(kf)
        else [exe, "--manifest", man, "--out-elf", out, "--compiler", comp, "--cache-dir", cdir]
    )
    r = sys_exec(cmd, "")
    comb = (head(tail(r)) + nth(2, r))
    if al_num_eq(head(r), 0):
        return ("cache-alias CLI (" + label + "): accepted aliased --out-elf " + out)
    elif (string_find(comb, want_sub, 0) < 0):
        return ("cache-alias CLI (" + label + "): expected '" + want_sub + "', got: " + xal_tail_str(comb, 200))
    else:
        return None

# Comprehensive self-test covering cache-dir, key-file, plan-file, staging-dir, symlink, and input aliasing guards.
# !caps: (!io !fs !exec !actors !try)
def xal_st_cache_alias_checks(td: str):
    exe = head(sys_argv())
    cdir = xal_path_join(td, "acache")
    cdir2 = xal_path_join(td, "acache2")
    cdir_sym = xal_path_join(td, "acache_sym")
    kdir = xal_path_join(td, "akeys")
    kfile = xal_path_join(kdir, "cache.key")
    sdir = xal_path_join(td, ".alien-xao.fake")
    fhome = xal_path_join(td, "fhome")
    defkey = xal_path_join(fhome, ".config/alien/xao-cache.key")
    comp = xal_path_join(td, "fake_comp")
    src = xal_path_join(td, "u.aln")
    man = xal_path_join(td, "m.manifest")
    plan = xal_path_join(cdir, xal_plan_file_name())
    sym_cdir = xal_path_join(td, "sym_cache")
    sym_plan = xal_path_join(td, "sym_plan")
    sym_new = xal_path_join(td, "sym_new")
    sym_key = xal_path_join(td, "sym_key")
    sym_in = xal_path_join(td, "sym_in")
    sym_dang_in = xal_path_join(td, "sym_dang_in")
    sym_dir = xal_path_join(td, "sym_dir")
    out_in_cache = xal_path_join(cdir_sym, "out_link")
    setup = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("set -eu; umask 077; " + "mkdir -m 700 -- \"$1\" \"$2\" \"$3\" \"$4\" \"$5\" \"$6\"; " + "printf '0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef' > \"$7\"; chmod 600 -- \"$7\"; " + "ln -s -- \"$1\" \"$8\"; " + "ln -s -- \"$1/_plan_v2.bin\" \"$9\"; " + "ln -s -- \"$1/nonexistent.xao2\" \"${10}\"; " + "ln -s -- \"$7\" \"${11}\"; " + "ln -s -- \"${12}\" \"${13}\"; " + "ln -s -- \"${14}/not_yet.aln\" \"${15}\"; " + "ln -s -- \"${14}\" \"${16}\"; " + "ln -s -- \"${14}/safe_out\" \"${17}\""),
            "_",
            cdir,
            cdir2,
            cdir_sym,
            kdir,
            sdir,
            fhome,
            kfile,
            sym_cdir,
            sym_plan,
            sym_new,
            sym_key,
            src,
            sym_in,
            td,
            sym_dang_in,
            sym_dir,
            out_in_cache
        ],
        ""
    )
    wc = xa_try((lambda : bytes_write_file("fake-compiler-bytes", comp, 448)))
    ws = xa_try((lambda : bytes_write_file("(def xa-cli-main () 0)\n", src, 384)))
    wm = xa_try((lambda : bytes_write_file((src + "\n"), man, 384)))
    if (not (al_num_eq(head(setup), 0) and
        al_eq(al_at(wc, 0), sym("ok")) and
        al_eq(al_at(ws, 0), sym("ok")) and
        al_eq(al_at(wm, 0), sym("ok")))):
        return "cache-alias self-test: cannot create fixtures"
    else:
        return al_or(
            xal_st_alias_expect_hit("cache-dir", cdir, cdir, kfile, plan, sdir, "cache directory"),
            lambda: al_or(
                xal_st_alias_expect_hit("cache-dir-slash", (cdir + "/"), cdir, kfile, plan, sdir, "cache directory"),
                lambda: al_or(
                    xal_st_alias_expect_hit("cache-dir-dot", xal_path_join(cdir, "."), cdir, kfile, plan, sdir, "cache directory"),
                    lambda: al_or(
                        xal_st_alias_expect_hit("cache-dir-dotdot", xal_path_join(cdir, ".."), cdir, kfile, plan, sdir, "cache directory"),
                        lambda: al_or(
                            xal_st_alias_expect_hit("cache-dir-sub-dotdot2", xal_path_join(cdir, "sub/../.."), cdir, kfile, plan, sdir, "cache directory"),
                            lambda: al_or(
                                xal_st_alias_expect_hit("cache-dir-sym", sym_cdir, cdir, kfile, plan, sdir, "cache directory"),
                                lambda: al_or(
                                    xal_st_alias_expect_hit("key-file", kfile, cdir, kfile, plan, sdir, "cache key file"),
                                    lambda: al_or(
                                        xal_st_alias_expect_hit("key-sym", sym_key, cdir, kfile, plan, sdir, "cache key file"),
                                        lambda: al_or(
                                            xal_st_alias_expect_hit("plan-missing", plan, cdir, kfile, plan, sdir, "plan file"),
                                            lambda: al_or(
                                                xal_st_alias_expect_hit("plan-dangling-sym", sym_plan, cdir, kfile, plan, sdir, "plan file"),
                                                lambda: al_or(
                                                    xal_st_alias_expect_hit("cache-new-file", xal_path_join(cdir, "new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                                                    lambda: al_or(
                                                        xal_st_alias_expect_hit("cache-new-sub", xal_path_join(cdir, "sub/new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                                                        lambda: al_or(
                                                            xal_st_alias_expect_hit("cache-sym-new", xal_path_join(sym_cdir, "new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                                                            lambda: al_or(
                                                                xal_st_alias_expect_hit("cache-dangling-sym", sym_new, cdir, kfile, plan, sdir, "cache directory"),
                                                                lambda: al_or(
                                                                    xal_st_alias_expect_hit("cache-sym-pointing-out", out_in_cache, cdir_sym, kfile, "", sdir, "cache directory"),
                                                                    lambda: al_or(
                                                                        xal_st_alias_expect_hit("cache-sym-pointing-out-slash", (out_in_cache + "/"), cdir_sym, kfile, "", sdir, "cache directory"),
                                                                        lambda: al_or(
                                                                            xal_st_alias_expect_hit("stage-dir", sdir, cdir, kfile, plan, sdir, "staging directory"),
                                                                            lambda: al_or(
                                                                                xal_st_alias_expect_hit("stage-file", xal_path_join(sdir, "compiler"), cdir, kfile, plan, sdir, "staging directory"),
                                                                                lambda: al_or(
                                                                                    xal_st_alias_expect_hit("stage-new", xal_path_join(sdir, "new.elf"), cdir, kfile, plan, sdir, "staging directory"),
                                                                                    lambda: al_or(
                                                                                        xal_st_alias_expect_ok("normal-new", xal_path_join(td, "normal.elf"), cdir, kfile, plan, sdir),
                                                                                        lambda: al_or(
                                                                                            xal_st_alias_expect_ok("sibling-prefix", xal_path_join(cdir2, "sibling.elf"), cdir, kfile, plan, sdir),
                                                                                            lambda: al_or(
                                                                                                xal_st_alias_expect_ok("new-parent-dir", xal_path_join(td, "fresh_out/normal.elf"), cdir, kfile, plan, sdir),
                                                                                                lambda: al_or(
                                                                                                    xal_binds(
                                                                                                        (a1(e1)(xal_output_input_alias(sym_in, [comp, man, src])))(
                                                                                                            a2(e2)(xal_output_input_alias(sym_dang_in, [xal_path_join(td, "not_yet.aln")])),
                                                                                                            a3(e3)(xal_output_input_alias(xal_path_join(sym_dir, "u.aln"), [comp, man, src])),
                                                                                                            a4(e4)(xal_output_input_alias(xal_path_join(td, "brand_new.elf"), [comp, man, src]))
                                                                                                        ),
                                                                                                        ("cache-alias self-test: symlink to input was not caught" if (al_truthy(e1) or (not al_equal(a1, src))) else ("cache-alias self-test: dangling symlink to non-existent input was not caught" if (al_truthy(e2) or (a2 is None)) else ("cache-alias self-test: symlinked-dir path to input was not caught" if (al_truthy(e3) or (not al_equal(a3, src))) else ("cache-alias self-test: non-existent non-aliasing output falsely flagged" if (al_truthy(e4) or al_truthy(a4)) else None))))
                                                                                                    ),
                                                                                                    lambda: al_or(
                                                                                                        (
                                                                                                            lambda lf_path:
                                                                                                                (
                                                                                                                    lambda alias, err:
                                                                                                                        (
                                                                                                                            "cache-alias self-test: input with a newline was not caught"
                                                                                                                            if (al_truthy(err) or (not al_equal(alias, lf_path)))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                )(*(xal_output_input_alias(lf_path, [comp, lf_path, src])))
                                                                                                        )(xal_path_join(td, "line\nbreak.aln")),
                                                                                                        lambda: al_or(
                                                                                                            (
                                                                                                                lambda fake_comp:
                                                                                                                    ("cache-alias private: plan file not rejected" if al_truthy(xal_st_lacks_p(
                                                                                                                        xal_err_of(xal_build_manifest_private(man, plan, fake_comp, cdir, cons(1, 65536))),
                                                                                                                        "plan file"
                                                                                                                    )) else ("cache-alias private: dangling plan symlink not rejected" if al_truthy(xal_st_lacks_p(
                                                                                                                        xal_err_of(xal_build_manifest_private(man, sym_plan, fake_comp, cdir, cons(1, 65536))),
                                                                                                                        "plan file"
                                                                                                                    )) else ("cache-alias private: key file not rejected" if al_truthy(xal_st_lacks_p(
                                                                                                                        xal_err_of(xal_build_manifest_private(man, kfile, fake_comp, cdir, cons(1, 65536))),
                                                                                                                        "key file"
                                                                                                                    )) else ("cache-alias private: staging path not rejected" if al_truthy(xal_st_lacks_p(
                                                                                                                        xal_err_of(xal_build_manifest_private(man, xal_path_join(sdir, "new.elf"), fake_comp, cdir, cons(1, 65536))),
                                                                                                                        "staging directory"
                                                                                                                    )) else None))))
                                                                                                            )([comp, "ck", comp, "0123456789abcdef0123456789abcdef", "x86_64-linux", kfile, sdir]),
                                                                                                            lambda: al_or(
                                                                                                                xal_st_cli_alias_reject("cli-cdir", exe, kfile, man, comp, cdir, cdir, "XAO output aliases"),
                                                                                                                lambda: al_or(
                                                                                                                    xal_st_cli_alias_reject("cli-key", exe, kfile, man, comp, cdir, kfile, "cache key file"),
                                                                                                                    lambda: al_or(
                                                                                                                        xal_st_cli_alias_reject("cli-sym-key", exe, kfile, man, comp, cdir, sym_key, "cache key file"),
                                                                                                                        lambda: al_or(
                                                                                                                            xal_st_cli_alias_reject("cli-plan", exe, kfile, man, comp, cdir, plan, "plan file"),
                                                                                                                            lambda: al_or(
                                                                                                                                xal_st_cli_alias_reject("cli-sym-plan", exe, kfile, man, comp, cdir, sym_plan, "plan file"),
                                                                                                                                lambda: al_or(
                                                                                                                                    xal_st_cli_alias_reject("cli-sym-new", exe, kfile, man, comp, cdir, sym_new, "cache directory"),
                                                                                                                                    lambda: al_or(
                                                                                                                                        xal_st_cli_alias_reject("cli-sub-in-cache", exe, kfile, man, comp, cdir, xal_path_join(cdir, "sub/evil"), "cache directory"),
                                                                                                                                        lambda: al_or(
                                                                                                                                            (
                                                                                                                                                "cache-alias CLI: staging created subdirectory inside cache-dir before rejecting --out-elf"
                                                                                                                                                if al_truthy(sys_stat(xal_path_join(cdir, "sub")))
                                                                                                                                                else None
                                                                                                                                            ),
                                                                                                                                            lambda: (
                                                                                                                                                lambda rd:
                                                                                                                                                    (
                                                                                                                                                        lambda comb:
                                                                                                                                                            ("cache-alias CLI (default-key): accepted default key file as --out-elf" if al_num_eq(head(rd), 0) else (("cache-alias CLI (default-key): expected 'cache key file', got: " + xal_tail_str(comb, 200)) if (string_find(comb, "cache key file", 0) < 0) else ("cache-alias CLI: key file content was modified" if (not al_equal(read_file(kfile), "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef")) else None)))
                                                                                                                                                    )((head(tail(rd)) + nth(2, rd)))
                                                                                                                                            )(sys_exec(
                                                                                                                                                    [
                                                                                                                                                        "/usr/bin/env",
                                                                                                                                                        "-u",
                                                                                                                                                        "ALIEN_XAO_KEY_FILE",
                                                                                                                                                        "-u",
                                                                                                                                                        "XDG_CONFIG_HOME",
                                                                                                                                                        ("HOME=" + fhome),
                                                                                                                                                        exe,
                                                                                                                                                        "--manifest",
                                                                                                                                                        man,
                                                                                                                                                        "--out-elf",
                                                                                                                                                        defkey,
                                                                                                                                                        "--compiler",
                                                                                                                                                        comp,
                                                                                                                                                        "--cache-dir",
                                                                                                                                                        cdir
                                                                                                                                                    ],
                                                                                                                                                    ""
                                                                                                                                                ))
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

# Create n regular cache-entry fixtures `e<k>.bin` (mode 0600) in dir.
# !caps: (!fs !try)
def xal_st_mk_entries(dir: str, k: int, n: int):
    if (k > n):
        return True
    else:
        w = xa_try((lambda : bytes_write_file("x", xal_path_join(dir, ("e" + str(k) + ".bin")), 384)))
        if al_eq(al_at(w, 0), sym("ok")):
            return xal_st_mk_entries(dir, al_wrap((k + 1)), n)
        else:
            return None

# The single-pass cache-entry check (stat lines split once instead of popped one by one) must still vet every entry:
# a private dir of 150 files passes, and one group-writable or hard-linked entry near the end fails it.
# !caps: (!fs !exec !try)
def xal_st_cache_entry_checks(td: str):
    dir = xal_path_join(td, "entries")
    _mk = sys_mkdir(dir)
    _ch = sys_exec(["/bin/chmod", "700", dir], "")
    ok = xal_st_mk_entries(dir, 1, 150)
    e149 = xal_path_join(dir, "e149.bin")
    if (not al_truthy(ok)):
        return "cache entry self-test: cannot create fixtures"
    elif (xal_prepare_cache_dir(dir) is None):
        return "cache entry self-test: 150 private entries rejected"
    else:
        _g = sys_exec(["/bin/chmod", "660", e149], "")
        r_gw = xal_prepare_cache_dir(dir)
        _r = sys_exec(["/bin/chmod", "600", e149], "")
        _l = sys_exec(["/bin/ln", "--", e149, xal_path_join(dir, "zz-hard.bin")], "")
        r_hl = xal_prepare_cache_dir(dir)
        if (not (r_gw is None)):
            return "cache entry self-test: group-writable entry accepted"
        elif (not (r_hl is None)):
            return "cache entry self-test: hard-linked entry accepted"
        else:
            return None

# Verify an authenticated _plan_v2.bin saved under another cache directory (e.g. after moving a cache dir) misses cleanly
# instead of raising an uncaught LispError, while keeping its foreign path untouched.
# !caps: (!io !fs !try)
def xal_st_moved_plan_check(td: str):
    d1 = xal_path_join(td, "plan_src")
    d2 = xal_path_join(td, "plan_dst")
    key = "0123456789abcdef0123456789abcdef0123456789abcdef"
    mkey = xal_hash16("moved-plan-manifest")
    obj1 = xal_path_join(d1, ("u_" + xal_hash16("u") + ".xao2"))
    pl2 = xal_path_join(d2, xal_plan_file_name())
    sys_mkdir(d1)
    sys_mkdir(d2)
    xal_atomic_write_auth(key, "stub", obj1, 384, "obj")
    xal_save_plan(key, pl2, mkey, True, [obj1])
    r = xa_try((lambda : xal_try_load_plan(key, pl2, mkey, d2)))
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return ("moved-plan self-test: raised error instead of cache miss: " + str(al_at(r, 1)))
    elif (not (al_at(r, 1) is None)):
        return "moved-plan self-test: accepted plan referencing a foreign cache directory"
    else:
        return None

# Return a fake compiler script that exits 0 after writing malformed XAO7, XIF1, macro-expansion, or prelude output to --out.
def xal_st_bad_comp_script() -> str:
    return ("#!/bin/sh\nout=; prev=\nfor a in \"$@\"; do [ \"$prev\" = --out ] && out=$a; prev=$a; done\n" + "case \" $* \" in\n" + "  *\" xa-xao-iface \"*) printf 'XIF1\\nZ bogus\\n' > \"$out\";;\n" + "  *\" xa-xao-expand-unit\"*) printf '(def main () (* 2' > \"$out\";;\n" + "  *\" xa-xao-macro-prelude-srcs \"*) printf '(defmacro m (x)' > \"$out\";;\n" + "  *) printf XAO7 > \"$out\" && head -c 88 /dev/zero >> \"$out\";;\n" + "esac\nexit 0\n")

# Test that path p and its HMAC sidecar are both absent (nothing was signed into the cache).
# !caps: !fs-ro
def xal_st_unsigned_p(p: str) -> bool:
    return (al_bool((sys_stat(p) is None)) and al_bool((sys_stat(xal_mac_path(p)) is None)))

# A compiler that exits 0 but emits malformed XAO7, XIF1, macro-expansion, or prelude output must fail the job
# without HMAC-signing it into the cache, where every later build would load it as a hit and fail.
# !caps: (!io !fs !exec !try)
def xal_st_compiler_output_check(td: str):
    comp = xal_path_join(td, "bad_out_comp.sh")
    wc = xa_try((lambda : bytes_write_file(xal_st_bad_comp_script(), comp, 448)))
    key = "st-key"
    src = xal_path_join(td, "bad_out_u.aln")
    src_txt = "(def main () 0)\n"
    ws = xa_try((lambda : bytes_write_file(src_txt, src, 384)))
    obj = xal_path_join(td, ("u_" + xal_hash16("bad-xao7") + ".xao2"))
    rx = xa_try(
        (lambda : xal_compile_one_xao_nt(
            [comp, "--call", "xa-compile-xao-air-x64"],
            obj,
            "bad (bad.aln)",
            td,
            "u0",
            key,
            "1"
        ))
    )
    xif = xal_path_join(td, "xif_bad.xif")
    ri = xa_try(
        (lambda : xal_exec_iface_job_nt(
            [sym("iface"), comp, src, None, [td, 0, xal_hash16(src_txt), src], xif, 0, key],
            "2"
        ))
    )
    pre = xal_path_join(td, "xmp_bad.xmp")
    pre_txt = "(defmacro twice (x) (list (quote *) 2 x))\n"
    wp = xal_atomic_write_auth(key, pre_txt, pre, 384, "xmp")
    ck = "st-comp-key"
    xme = xal_path_join(td, "xme_bad.xme")
    rm = xa_try(
        (lambda : xal_exec_mexp_job_nt(
            [
                sym("mexp"),
                comp,
                src,
                pre,
                [
                    td,
                    0,
                    xal_hash16(src_txt),
                    xal_sha256_hex(src_txt),
                    xal_sha256_multi_hex([ck, "xmac2", pre_txt]),
                    ck
                ],
                xme,
                0,
                key
            ],
            "3"
        ))
    )
    rp = (lambda ptxt, perr: [ptxt, perr])(*(xal_extract_macro_prelude([src_txt], comp, td, "4")))
    if (not (al_eq(al_at(wc, 0), sym("ok")) and al_eq(al_at(ws, 0), sym("ok")) and al_truthy(wp))):
        return "compiler-output self-test: cannot create fixtures"
    elif (al_eq(al_at(rx, 0), sym("ok")) and (al_at(rx, 1) is None)):
        return "compiler-output self-test: malformed compiler XAO7 was accepted into the cache"
    elif (al_eq(al_at(rx, 0), sym("err")) and (string_find(str(al_at(rx, 1)), "Malformed XAO7", 0) < 0)):
        return ("compiler-output self-test: unexpected XAO7 error: " + str(al_at(rx, 1)))
    elif (not (al_eq(al_at(ri, 0), sym("ok")) and
        stringp(al_at(ri, 1)) and
        (string_find(al_at(ri, 1), "malformed interface", 0) >= 0))):
        return ("compiler-output self-test: malformed XIF1 interface was not rejected: " + str(al_at(ri, 1)))
    elif (not (al_eq(al_at(rm, 0), sym("ok")) and
        stringp(al_at(rm, 1)) and
        (string_find(al_at(rm, 1), "malformed macro expansion", 0) >= 0))):
        return ("compiler-output self-test: truncated macro expansion was not rejected: " + str(al_at(rm, 1)))
    elif (not ((al_at(rp, 0) is None) and
        stringp(al_at(rp, 1)) and
        (string_find(al_at(rp, 1), "malformed manifest macro prelude", 0) >= 0))):
        return "compiler-output self-test: truncated macro prelude was not rejected"
    elif (not (al_truthy(xal_st_unsigned_p(obj)) and
        al_truthy(xal_st_unsigned_p(xif)) and
        al_truthy(xal_st_unsigned_p(xme)))):
        return "compiler-output self-test: malformed compiler output left a signed cache artifact"
    else:
        return None

# Orchestrate all cache identity, directory reaping, refused-dir, and output-aliasing self-tests in a temp directory.
# !caps: (!io !fs !exec !actors !try)
def xal_st_cache_checks():
    return al_or(
        xal_st_cache_checks_1(),
        lambda: (
            lambda td, td_err:
                (
                    td_err
                    if al_truthy(td_err)
                    else (
                        lambda e2:
                            (xal_rm_temp_dir(td), e2)[-1]
                    )(al_or(
                            xal_st_cache_dir_checks(td),
                            lambda: al_or(
                                xal_st_cache_entry_checks(td),
                                lambda: al_or(
                                    xal_st_moved_plan_check(td),
                                    lambda: al_or(
                                        xal_st_compiler_output_check(td),
                                        lambda: al_or(xal_st_refused_dir_check(td), lambda: xal_st_cache_alias_checks(td))
                                    )
                                )
                            )
                        ))
                )
        )(*(xal_mktemp_dir("xa_xao_cachetest")))
    )

# Self-test verifying AArch64 XAO1/XAO7 round-trips, arch flag bit 4, and rejection of malformed/duplicate ARCH and OOB defs.
def xal_st_a64_xao6_and_parse():
    rt_txt = bytes_concat(
        [
            "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
            "TEXT_LEN 24\n",
            "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
            "TEXT_DEF _start 0\n",
            "TEXT_REL_A64_CALL26 0 xa_init_program\n",
            "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
            "TEXT_REL_A64_ADR21 8 rt_cval\n",
            "TEXT_REL_A64_ABS64 16 obj2_cval\n",
            "GDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
            "CDATA_DEF rt_cval 0\nEND\n"
        ]
    )
    o1, e1 = xal_parse_xao1(rt_txt)
    if al_truthy(e1):
        return ("a64 XAO1 parse failed: " + e1)
    else:
        enc = xal_encode_xao2(o1)
        o2, e2 = xal_decode_xao2(enc)
        if al_truthy(e2):
            return ("a64 XAO7 decode failed: " + e2)
        elif al_num_eq((xal_read_u32_at(enc, 4) & 16), 0):
            return "a64 XAO7 flags bit 4 (16) not set"
        elif (not (al_num_eq(al_len(o2), 27) and al_truthy(al_at(o2, 22)))):
            return "a64 XAO7 decode did not set slot 22 = t"
        else:
            ser = xal_serialize_xao1(o2)
            if (string_find(ser, "ARCH aarch64\n", 0) < 0):
                return "a64 XAO1 serializer missing ARCH aarch64"
            elif ((string_find(ser, "TEXT_REL_A64_CALL26 0 ", 0) < 0) or
                (string_find(ser, "TEXT_REL_A64_JUMP26 4 ", 0) < 0) or
                (string_find(ser, "TEXT_REL_A64_ADR21 8 ", 0) < 0) or
                (string_find(ser, "TEXT_REL_A64_ABS64 16 ", 0) < 0)):
                return "a64 XAO1 serializer missing TEXT_REL_A64_* lines"
            elif (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH sparc64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")) is None):
                return "unknown ARCH was not rejected"
            elif (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nTEXT_REL_A64_CALL26 2 foo\nEND\n")) is None):
                return "unaligned TEXT_REL_A64_CALL26 was not rejected"
            elif (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 3\nTEXT_HEX 010203\nEND\n")) is None):
                return "non-4B-aligned AArch64 .text was not rejected"
            elif al_truthy(xal_st_lacks_p(
                xal_err_of(xal_parse_xao1("XAO1 o_dup_\nARCH aarch64\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
                "Duplicate ARCH directive in XAO1"
            )):
                return "duplicate ARCH directive was not rejected"
            elif al_truthy(xal_st_lacks_p(
                xal_err_of(xal_parse_xao1("XAO1 o_dup2_\nARCH aarch64\nARCH x86_64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
                "Duplicate ARCH directive in XAO1"
            )):
                return "conflicting ARCH directive was not rejected"
            elif (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3909090\nTEXT_DEF o_bad_fn 10000\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n")) is None):
                return "out-of-bounds private TEXT_DEF was not rejected"
            elif (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 4096\nCDATA_LEN 0\nCDATA_HEX \nEND\n")) is None):
                return "out-of-bounds private GDATA_DEF was not rejected"
            elif (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 0\nCDATA_LEN 0\nCDATA_HEX \nEND\n")) is None):
                return "zero-length section GDATA_DEF was not rejected"
            else:
                return None

# Self-test linking synthetic AArch64 objects and asserting EM_AARCH64 headers, 64 KiB alignment, and exact CALL26/JUMP26/ADR21/ABS64 encodings.
# !caps: (!fs !exec !actors !try)
def xal_st_a64_link_and_relocs():
    rt_txt = bytes_concat(
        [
            "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
            "TEXT_LEN 24\n",
            "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
            "TEXT_DEF _start 0\n",
            "TEXT_REL_A64_CALL26 0 xa_init_program\n",
            "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
            "TEXT_REL_A64_ADR21 8 rt_cval\n",
            "TEXT_REL_A64_ABS64 16 obj2_cval\n",
            "GDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
            "CDATA_DEF rt_cval 0\nEND\n"
        ]
    )
    o2_txt = bytes_concat(
        [
            "XAO1 o_a64_\nARCH aarch64\nINIT init_a64\n",
            "TEXT_LEN 20\n",
            "TEXT_HEX c0035fd60200009042000091c0035fd61f2003d5\n",
            "TEXT_DEF init_a64 0\n",
            "TEXT_DEF obj2_fn 4\n",
            "TEXT_REL_A64_ADR21 4 o_a64_local_c\n",
            "GDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 16\nCDATA_HEX 4d000000000000000000000000000000\n",
            "CDATA_DEF obj2_cval 0\n",
            "CDATA_DEF o_a64_local_c 8\n",
            "CDATA_REL64 8 obj2_fn\nEND\n"
        ]
    )
    p1, e1 = xal_parse_xao1(rt_txt)
    p2, e2 = xal_parse_xao1(o2_txt)
    if (al_truthy(e1) or al_truthy(e2)):
        return ("a64 link parse failed: " + (e1 if al_truthy(e1) else e2))
    else:
        q1, d1 = xal_decode_xao2(xal_encode_xao2(p1))
        q2, d2 = xal_decode_xao2(xal_encode_xao2(p2))
        if (al_truthy(d1) or al_truthy(d2)):
            return ("a64 link XAO7 failed: " + (d1 if al_truthy(d1) else d2))
        else:
            td, td_err = xal_mktemp_dir("xa_a64_linktest")
            if al_truthy(td_err):
                return td_err
            else:
                elf_path = xal_path_join(td, "a64_test.elf")
                _stats, lerr = xal_link_xao_objects([q1, q2], elf_path, 65536, 2)
                if al_truthy(lerr):
                    xal_rm_temp_dir(td)
                    return ("a64 link failed: " + lerr)
                else:
                    elf = read_file(elf_path)
                    xal_rm_temp_dir(td)
                    emach = ((xal_read_u32_at(elf, 16) >> 16) & 65535)
                    p1_align = xal_read_u64_at(elf, al_wrap((64 + 48)))
                    p2_off = xal_read_u64_at(elf, al_wrap((120 + 8)))
                    p2_va = xal_read_u64_at(elf, al_wrap((120 + 16)))
                    p2_align = xal_read_u64_at(elf, al_wrap((120 + 48)))
                    w_bl = xal_read_u32_at(elf, 192)
                    w_b = xal_read_u32_at(elf, 196)
                    w_adrp = xal_read_u32_at(elf, 200)
                    w_add = xal_read_u32_at(elf, 204)
                    v_abs64 = xal_read_u64_at(elf, 208)
                    w_pad1 = xal_read_u32_at(elf, 216)
                    w_loc_adrp = xal_read_u32_at(elf, 228)
                    w_loc_add = xal_read_u32_at(elf, 232)
                    w_pad2 = xal_read_u32_at(elf, 244)
                    w_init0 = xal_read_u32_at(elf, 256)
                    w_init1 = xal_read_u32_at(elf, 260)
                    w_init2 = xal_read_u32_at(elf, 264)
                    w_init3 = xal_read_u32_at(elf, 268)
                    w_init_bl = xal_read_u32_at(elf, 272)
                    w_init4 = xal_read_u32_at(elf, 276)
                    w_init5 = xal_read_u32_at(elf, 280)
                    w_init6 = xal_read_u32_at(elf, 284)
                    v_crel64 = xal_read_u64_at(elf, 65552)
                    if (not al_num_eq(emach, 183)):
                        return ("a64 ELF64 e_machine expected 183, got " + str(emach))
                    elif (not (al_num_eq(p1_align, 65536) and
                        al_num_eq(p2_align, 65536) and
                        al_num_eq(p2_off, 65536) and
                        al_num_eq(p2_va, 4259840))):
                        return "a64 ELF64 64KiB p_align/dataoff mismatch"
                    elif (not (al_num_eq(w_pad1, 3573751839) and al_num_eq(w_pad2, 3573751839))):
                        return "a64 inter-object NOP padding mismatch"
                    elif (not al_num_eq(w_bl, 2483027984)):
                        return ("a64 CALL26 mismatch: " + str(w_bl))
                    elif (not al_num_eq(w_b, 335544328)):
                        return ("a64 JUMP26 mismatch: " + str(w_b))
                    elif (not (al_num_eq(w_adrp, 2415919233) and al_num_eq(w_add, 2432696353))):
                        return "a64 external ADR21 mismatch"
                    elif (not al_num_eq(v_abs64, 4259848)):
                        return ("a64 ABS64 mismatch: " + str(v_abs64))
                    elif (not (al_num_eq(w_loc_adrp, 2415919234) and al_num_eq(w_loc_add, 2432712770))):
                        return "a64 local ADR21 mismatch"
                    elif (not (al_num_eq(w_init0, 2847898621) and
                        al_num_eq(w_init1, 2432697341) and
                        al_num_eq(w_init2, 3506455551) and
                        al_num_eq(w_init3, 2835382271) and
                        al_num_eq(w_init_bl, 2550136820) and
                        al_num_eq(w_init4, 2432697279) and
                        al_num_eq(w_init5, 2831252477) and
                        al_num_eq(w_init6, 3596551104))):
                        return "a64 xa_init_program stub mismatch"
                    elif (not al_num_eq(v_crel64, 4194532)):
                        return "a64 CDATA_REL64 mismatch"
                    else:
                        return None

# Self-test verifying mixed-arch link rejection, AArch64 x16 veneer deduplication/encoding, and x86-64/aarch64 cache isolation.
# !caps: (!fs !exec !actors !try)
def xal_st_a64_veneer_and_guards():
    rt_b = bytes_concat([bytes_u32(2483027968), bytes_u32(335544320), bytes_u32(2483027968), bytes_u32(3596551104)])
    q_rt = xal_build_obj_arch(
        "_runtime",
        None,
        True,
        rt_b,
        [cons("_start", 0)],
        [cons(0, "target_far"), cons((al_wrap((1 << 29)) | 4), "target_far"), cons(8, "target_near")],
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    o2_b = xal_repeat_chunk(bytes_u32(3596551104), 20, None)
    q_o2 = xal_build_obj_arch(
        "o_ven_",
        None,
        None,
        o2_b,
        [cons("target_near", 0), cons("target_far", 64)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    q_x64 = xal_build_obj(
        "_runtime",
        None,
        True,
        xal_bytes_of([195]),
        [cons("_start", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    )
    _ms, merr = xal_link_xao_objects([q_x64, q_o2], "/dev/null", 0, 1)
    if (not al_equal(merr, "Cannot link mixed x86-64 and aarch64 objects")):
        return ("a64 mixed-arch guard mismatch: " + (merr if al_truthy(merr) else "nil"))
    else:
        td, td_err = xal_mktemp_dir("xa_a64_veneer")
        if al_truthy(td_err):
            return td_err
        else:
            elf_path = xal_path_join(td, "a64_ven.elf")
            _st, verr = xal_link_xao_objects_with_thresh([q_rt, q_o2], elf_path, 65536, 1, 64)
            if al_truthy(verr):
                xal_rm_temp_dir(td)
                return ("a64 veneer link failed: " + verr)
            else:
                elf = read_file(elf_path)
                xal_rm_temp_dir(td)
                tva = 4194592
                w_far_bl = xal_read_u32_at(elf, 192)
                w_far_b = xal_read_u32_at(elf, 196)
                w_near_bl = xal_read_u32_at(elf, 200)
                v0 = xal_read_u32_at(elf, 208)
                v1 = xal_read_u32_at(elf, 212)
                v2 = xal_read_u32_at(elf, 216)
                v3 = xal_read_u32_at(elf, 220)
                exp_v0 = (3531603984 | al_wrap(((tva & 65535) << 5)))
                exp_v1 = (4070572048 | al_wrap((((tva >> 16) & 65535) << 5)))
                exp_v2 = (4072669200 | al_wrap((((tva >> 32) & 65535) << 5)))
                exp_v3 = 3592356352
                k_x64 = xal_compiler_cache_key("x86_64-linux", "same")
                k_a64 = xal_compiler_cache_key("aarch64-linux", "same")
                fake_fs = [[0, "a.aln", 1, 0, xal_hash16("x")]]
                cli_a64, cli_err1 = xal_parse_cli(["--target", "arm64-linux"], xal_default_cli_opts())
                cli_a64b, cli_err1b = xal_parse_cli(["--target", "aarch64"], xal_default_cli_opts())
                if (not al_num_eq(w_far_bl, 2483027972)):
                    return ("a64 veneer bl mismatch: " + str(w_far_bl))
                elif (not al_num_eq(w_far_b, 335544323)):
                    return ("a64 veneer b mismatch: " + str(w_far_b))
                elif (not al_num_eq(w_near_bl, 2483027974)):
                    return ("a64 near direct bl mismatch: " + str(w_near_bl))
                elif (not (al_num_eq(v0, exp_v0) and
                    al_num_eq(v1, exp_v1) and
                    al_num_eq(v2, exp_v2) and
                    al_num_eq(v3, exp_v3))):
                    return "a64 x16 veneer instruction words mismatch"
                elif (not al_num_eq(xal_read_u64_at(elf, al_wrap((64 + 32))), 348)):
                    return "a64 veneer island codeend / deduplication mismatch"
                elif al_equal(k_x64, k_a64):
                    return "cache key collided between x86_64-linux and aarch64-linux"
                elif al_equal(xal_plan_file_name_for("x86_64-linux"), xal_plan_file_name_for("aarch64-linux")):
                    return "plan file name collided across targets"
                elif al_equal(xal_sig_file_name_for("x86_64-linux"), xal_sig_file_name_for("aarch64-linux")):
                    return "sig file name collided across targets"
                elif al_equal(xal_manifest_key(k_x64, fake_fs), xal_manifest_key(k_a64, fake_fs)):
                    return "manifest key collided across targets"
                elif (al_truthy(cli_err1) or (not al_equal(al_at(cli_a64, 8), "aarch64-linux"))):
                    return "alien-link --target arm64-linux normalization failed"
                elif (al_truthy(cli_err1b) or (not al_equal(al_at(cli_a64b, 8), "aarch64-linux"))):
                    return "alien-link --target aarch64 normalization failed"
                elif (xal_err_of(xal_parse_cli(["--target", "riscv64-linux"], xal_default_cli_opts())) is None):
                    return "alien-link invalid --target was not rejected"
                elif (xal_err_of(xal_parse_cli(["--backend", "elf"], xal_default_cli_opts())) is None):
                    return "alien-link --backend was not rejected"
                elif (xal_err_of(xal_parse_cli(["--target", "x86_64-linux-air"], xal_default_cli_opts())) is None):
                    return "alien-link --target x86_64-linux-air was not rejected"
                else:
                    return None

# Self-test verifying forward AArch64 veneer island placement and rejection of invalid ADR21 templates or rd=31.
# !caps: (!fs !exec !actors !try)
def xal_st_a64_fwd_veneer_and_guards():
    thresh = 128
    f0_b = bytes_concat([bytes_u32(2483027968), bytes_u32(3596551104), bytes_u32(3573751839), bytes_u32(3573751839)])
    q_f0 = xal_build_obj_arch(
        "_runtime",
        None,
        True,
        f0_b,
        [cons("_start", 0)],
        [cons(0, "target_in_obj2")],
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    f1_b = xal_repeat_chunk(bytes_u32(3596551104), 40, None)
    q_f1 = xal_build_obj_arch(
        "o_mid_",
        None,
        None,
        f1_b,
        None,
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    f2_b = xal_repeat_chunk(bytes_u32(3596551104), 4, None)
    q_f2 = xal_build_obj_arch(
        "o_end_",
        None,
        None,
        f2_b,
        [cons("target_in_obj2", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    td, td_err = xal_mktemp_dir("xa_a64_fwdven")
    if al_truthy(td_err):
        return td_err
    else:
        elf_path = xal_path_join(td, "a64_fwd.elf")
        _st, ferr = xal_link_xao_objects_with_thresh([q_f0, q_f1, q_f2], elf_path, 65536, 1, thresh)
        if al_truthy(ferr):
            xal_rm_temp_dir(td)
            return ("a64 forward veneer link failed: " + ferr)
        else:
            elf = read_file(elf_path)
            xal_rm_temp_dir(td)
            pc = 4194496
            veneer_va = 4194512
            obj1_va = 4194528
            tva = 4194688
            init_end_va = 4194748
            w_bl = xal_read_u32_at(elf, 192)
            v0 = xal_read_u32_at(elf, 208)
            v1 = xal_read_u32_at(elf, 212)
            v2 = xal_read_u32_at(elf, 216)
            v3 = xal_read_u32_at(elf, 220)
            exp_v0 = (3531603984 | al_wrap(((tva & 65535) << 5)))
            exp_v1 = (4070572048 | al_wrap((((tva >> 16) & 65535) << 5)))
            exp_v2 = (4072669200 | al_wrap((((tva >> 32) & 65535) << 5)))
            exp_v3 = 3592356352
            bad_nop_txt = bytes_concat(
                [
                    "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
                    "TEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\n",
                    "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
                    "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
                    "CDATA_DEF rt_c 0\nEND\n"
                ]
            )
            bad_xzr_txt = bytes_concat(
                [
                    "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
                    "TEXT_LEN 8\nTEXT_HEX 1f000090ff030091\n",
                    "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
                    "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
                    "CDATA_DEF rt_c 0\nEND\n"
                ]
            )
            rtag_bad = xa_try((lambda : xal_a64_rel_tag(4)))
            onop, _e1 = xal_parse_xao1(bad_nop_txt)
            oxzr, _e2 = xal_parse_xao1(bad_xzr_txt)
            if ((al_wrap((tva - pc)) < thresh) or (al_wrap((init_end_va - pc)) <= thresh)):
                return "a64 forward veneer test geometry invalid"
            elif ((veneer_va >= obj1_va) or (al_wrap((veneer_va - pc)) >= thresh)):
                return "a64 forward veneer placement invalid"
            elif (not al_num_eq(w_bl, 2483027972)):
                return ("a64 forward veneer bl mismatch: " + str(w_bl))
            elif (not (al_num_eq(v0, exp_v0) and
                al_num_eq(v1, exp_v1) and
                al_num_eq(v2, exp_v2) and
                al_num_eq(v3, exp_v3))):
                return "a64 forward veneer x16 words mismatch"
            elif al_truthy(xal_st_lacks_p(
                xal_err_of(xal_link_xao_objects([onop], "/dev/null", 65536, 1)),
                "invalid AArch64 ADR21 template or rd=31"
            )):
                return "a64 ADR21 NOP;NOP template was not rejected"
            elif al_truthy(xal_st_lacks_p(
                xal_err_of(xal_link_xao_objects([oxzr], "/dev/null", 65536, 1)),
                "invalid AArch64 ADR21 template or rd=31"
            )):
                return "a64 ADR21 rd=31 (XZR/SP) was not rejected"
            elif (not (al_equal(xal_norm_target("arm64-linux"), "aarch64-linux") and
                al_equal(xal_norm_target("aarch64"), "aarch64-linux") and
                al_equal(xal_norm_target("arm64"), "aarch64-linux") and
                al_equal(xal_norm_target("x86-64-linux"), "x86_64-linux") and
                al_equal(xal_norm_target("aarch64-apple-darwin"), "aarch64-apple-darwin") and
                al_equal(xal_norm_target("arm64-darwin"), "aarch64-apple-darwin") and
                al_equal(xal_norm_target("macos-arm64"), "aarch64-apple-darwin") and
                (not al_equal(xal_compiler_cache_key("aarch64-apple-darwin", "same"), xal_compiler_cache_key("aarch64-linux", "same"))) and
                (not al_equal(xal_compiler_cache_key("aarch64-apple-darwin", "same"), xal_compiler_cache_key("x86_64-linux", "same"))) and
                (xal_norm_target("riscv64-linux") is None))):
                return "xal-norm-target failed"
            elif (not al_eq(al_at(rtag_bad, 0), sym("err"))):
                return "xal-a64-rel-tag accepted invalid kind 4"
            else:
                return None

# Self-test verifying xa_init_* -> rt_freeze_const_globals -> xa_top_* startup ordering on x86-64 and AArch64.
def xal_st_init_freeze_top_order():
    x_rt = xal_build_obj(
        "_runtime",
        None,
        True,
        xal_bytes_of([195, 195]),
        [cons("_start", 0), cons("rt_freeze_const_globals", 1)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    )
    x_u1 = xal_build_obj(
        "u1",
        "xa_init_u1",
        None,
        xal_bytes_of([195]),
        [cons("xa_init_u1", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    )
    x_u2 = xal_build_obj(
        "u2",
        "xa_init_u2",
        None,
        xal_bytes_of([195, 195]),
        [cons("xa_init_u2", 0), cons("xa_top_u2", 1)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    )
    x_u3 = xal_build_obj(
        "u3",
        "xa_init_u3",
        None,
        xal_bytes_of([195, 195]),
        [cons("xa_init_u3", 0), cons("xa_top_u3", 1)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    )
    a_ret = bytes_u32(3596551104)
    a_ret2 = bytes_concat([a_ret, a_ret])
    a_rt = xal_build_obj_arch(
        "_runtime",
        None,
        True,
        a_ret2,
        [cons("_start", 0), cons("rt_freeze_const_globals", 4)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    a_u1 = xal_build_obj_arch(
        "u1",
        "xa_init_u1",
        None,
        a_ret,
        [cons("xa_init_u1", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    a_u2 = xal_build_obj_arch(
        "u2",
        "xa_init_u2",
        None,
        a_ret2,
        [cons("xa_init_u2", 0), cons("xa_top_u2", 4)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    a_u3 = xal_build_obj_arch(
        "u3",
        "xa_init_u3",
        None,
        a_ret2,
        [cons("xa_init_u3", 0), cons("xa_top_u3", 4)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        True
    )
    exp_full = ["xa_init_u1", "xa_init_u2", "xa_init_u3", "rt_freeze_const_globals", "xa_top_u2", "xa_top_u3"]
    exp_notop = ["xa_init_u1"]
    exp_nofreeze = ["xa_init_u2", "xa_top_u2"]
    tx1 = xal_p1_layout_text(xal_idx_list([x_rt, x_u1, x_u2, x_u3], 0, None), None, 134217728)
    tx2 = xal_p1_layout_text(xal_idx_list([x_rt, x_u1], 0, None), None, 134217728)
    tx3 = xal_p1_layout_text(xal_idx_list([x_u2], 0, None), None, 134217728)
    ta1 = xal_p1_layout_text(xal_idx_list([a_rt, a_u1, a_u2, a_u3], 0, None), True, 134217728)
    ta2 = xal_p1_layout_text(xal_idx_list([a_rt, a_u1], 0, None), True, 134217728)
    ta3 = xal_p1_layout_text(xal_idx_list([a_u2], 0, None), True, 134217728)
    if (al_truthy(al_at(tx1, 12)) or (not al_equal(al_at(tx1, 1), exp_full))):
        return "x64 init/freeze/top ordering mismatch"
    elif (al_truthy(al_at(tx2, 12)) or (not al_equal(al_at(tx2, 1), exp_notop))):
        return "x64 no-top init list mismatch"
    elif (al_truthy(al_at(tx3, 12)) or (not al_equal(al_at(tx3, 1), exp_nofreeze))):
        return "x64 no-freeze init/top list mismatch"
    elif (al_truthy(al_at(ta1, 12)) or (not al_equal(al_at(ta1, 1), exp_full))):
        return "a64 init/freeze/top ordering mismatch"
    elif (al_truthy(al_at(ta2, 12)) or (not al_equal(al_at(ta2, 1), exp_notop))):
        return "a64 no-top init list mismatch"
    elif (al_truthy(al_at(ta3, 12)) or (not al_equal(al_at(ta3, 1), exp_nofreeze))):
        return "a64 no-freeze init/top list mismatch"
    else:
        return None

# Verify a linked ELF64's xa_exports_table + BTBL + barrier layout at file offset exp-off for one architecture.
def xal_st_check_btbl_elf(elf: str, exp_off: int, cva: int, rt_va: int, obj_bar_va: int, tag: str):
    e0_cstr = xal_read_u64_at(elf, exp_off)
    e0_clo = xal_read_u64_at(elf, al_wrap((exp_off + 8)))
    e0_ar = xal_read_u64_at(elf, al_wrap((exp_off + 16)))
    t0_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 24)))
    t0_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 32)))
    t0_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 40)))
    b0_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 48)))
    b0_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 56)))
    b0_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 64)))
    b1_cstr = xal_read_u64_at(elf, al_wrap((exp_off + 72)))
    b1_clo = xal_read_u64_at(elf, al_wrap((exp_off + 80)))
    b2_cstr = xal_read_u64_at(elf, al_wrap((exp_off + 96)))
    b2_clo = xal_read_u64_at(elf, al_wrap((exp_off + 104)))
    b3_cstr = xal_read_u64_at(elf, al_wrap((exp_off + 120)))
    b3_clo = xal_read_u64_at(elf, al_wrap((exp_off + 128)))
    b4_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 144)))
    b4_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 152)))
    b4_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 160)))
    end_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 168)))
    end_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 176)))
    end_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 184)))
    if (not (al_num_eq(e0_cstr, al_wrap((cva + 72))) and al_num_eq(e0_clo, cva) and al_num_eq(e0_ar, 1))):
        return (tag + ": public export entry mismatch")
    elif (not (al_num_eq(t0_q0, 0) and al_num_eq(t0_q1, 1112817986) and al_num_eq(t0_q2, 0))):
        return (tag + ": BTBL sentinel terminator mismatch")
    elif (not (al_num_eq(b0_q0, 1) and al_num_eq(b0_q1, 0) and al_num_eq(b0_q2, rt_va))):
        return (tag + ": runtime barrier entry mismatch")
    elif (not (al_num_eq(b1_cstr, al_wrap((cva + 72))) and al_num_eq(b1_clo, cva))):
        return (tag + ": BTBL public entry mismatch")
    elif (not (al_num_eq(b2_cstr, al_wrap((cva + 80))) and al_num_eq(b2_clo, al_wrap((cva + 24))))):
        return (tag + ": BTBL private def- entry mismatch")
    elif (not (al_num_eq(b3_cstr, al_wrap((cva + 80))) and al_num_eq(b3_clo, al_wrap((cva + 48))))):
        return (tag + ": BTBL lifted-lambda entry mismatch")
    elif (not (al_num_eq(b4_q0, 1) and al_num_eq(b4_q1, 0) and al_num_eq(b4_q2, obj_bar_va))):
        return (tag + ": object non-user barrier entry mismatch")
    elif (not (al_num_eq(end_q0, 0) and al_num_eq(end_q1, 0) and al_num_eq(end_q2, 0))):
        return (tag + ": BTBL trailing zero terminator mismatch")
    else:
        return None

# Verify M1/M2 short-closure (< 16B) guards across XAO1 parse, lazy xclo:* link, binary XAO7 EXPORT, and valid slow BTBL.
# !caps: (!fs !exec !actors !try)
def xal_st_btbl_short_clo_guards(rx1: list[Any]):
    _s1, es1 = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nEXPORT f xclo:f o_l_xen_1 0\nEND\n")
    _s2, es2 = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nBTBL xclo:f o_l_xen_1\nEND\n")
    _s3, es3 = xal_parse_xao1("XAO1 o_g_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:g 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6700000000000000\nCDATA_DEF glob_clo 0\nCDATA_DEF glob_str 0\nBTBL glob_clo glob_str\nEND\n")
    oa_short, eoa_s = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_DEF xclo:short_f 0\nEND\n")
    ob_short, eob_s = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:short_f o_b_xen_1\nEND\n")
    oa_ok, eoa_ok = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 24\nCDATA_HEX 000000000000000000000000000000000000000000000000\nCDATA_DEF xclo:ext_f 0\nEND\n")
    ob_ok, eob_ok = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:ext_f o_b_xen_1\nEND\n")
    if (es1 is None):
        return "short local EXPORT closure (< 16B) was not rejected at parse time"
    elif (es2 is None):
        return "short local BTBL xclo closure (< 16B) was not rejected at parse time"
    elif (es3 is None):
        return "short local BTBL global closure (< 16B) was not rejected at parse time"
    elif (al_truthy(eoa_s) or al_truthy(eob_s) or al_truthy(eoa_ok) or al_truthy(eob_ok)):
        return ("cross-object BTBL fixture parse failed: " + (
            eoa_s
            if al_truthy(eoa_s)
            else (eob_s if al_truthy(eob_s) else (eoa_ok if al_truthy(eoa_ok) else eob_ok))
        ))
    else:
        xshort_res = xa_try((lambda : xal_link_xao_objects([rx1, oa_short, ob_short], "/dev/null", 65536, 1)))
        bad_exp_bin = bytes_concat([bytes_u32(1), "f", bytes_u32(16), bytes_u32(0), bytes_u32(0)])
        ok_bt_bin = bytes_concat([bytes_u32(0), bytes_u32(0)])
        ob_bin_base = map_put(map_put(map_put(xal_build_obj_full(
            "o_x_",
            None,
            None,
            xal_bytes_of([195]),
            None,
            None,
            "",
            None,
            "",
            None,
            xal_zeros(24),
            None,
            None,
            None,
            None,
            None,
            None
        ), 14, bad_exp_bin), 23, ok_bt_bin), 24, 1)
        bin_exp_res = xa_try((lambda : xal_link_xao_objects([rx1, ob_bin_base], "/dev/null", 65536, 1)))
        if (not al_eq(al_at(xshort_res, 0), sym("err"))):
            return "cross-object 8B lazy xclo:* BTBL target was not rejected at link time"
        elif (not al_eq(al_at(bin_exp_res, 0), sym("err"))):
            return "binary XAO7 8B local EXPORT closure alongside BTBL was not rejected at link time"
        else:
            td, td_err = xal_mktemp_dir("xa_btbl_slow")
            if al_truthy(td_err):
                return td_err
            else:
                elf_p = xal_path_join(td, "slow_bt.elf")
                _st, sl_err = xal_link_xao_objects([rx1, oa_ok, ob_ok], elf_p, 65536, 1)
                xal_rm_temp_dir(td)
                if al_truthy(sl_err):
                    return ("valid cross-object lazy xclo:* BTBL slow link failed: " + sl_err)
                else:
                    return None

# Self-test verifying XAO7 BTBL + USER_TEXT_END round-trips, stale XAO6 rejection, and x86-64/AArch64 ELF64 BTBL layouts.
# !caps: (!fs !exec !actors !try)
def xal_st_btbl_and_xao7():
    cdata_hex = xal_hex_encode(bytes_concat([xal_zeros(72), "pub", xal_zeros(5), "prv", xal_zeros(5)]))
    rt_x64_txt = "XAO1 _runtime\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n"
    o_x64_txt = bytes_concat(
        [
            "XAO1 o_bt_\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3\n",
            "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xlam_0 8\nTEXT_DEF init_bt 12\n",
            "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
            cdata_hex,
            "\n",
            "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
            "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
            "EXPORT pub xclo:pub o_bt_xen_1 1\n",
            "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
            "USER_TEXT_END 12\nEND\n"
        ]
    )
    rt_a64_txt = "XAO1 _runtime\nARCH aarch64\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n"
    o_a64_txt = bytes_concat(
        [
            "XAO1 o_bt_\nARCH aarch64\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c0035fd6c0035fd6c0035fd6c0035fd6\n",
            "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xfn_lam_0 8\nTEXT_DEF init_bt 12\n",
            "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
            cdata_hex,
            "\n",
            "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
            "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
            "EXPORT pub xclo:pub o_bt_xen_1 1\n",
            "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
            "USER_TEXT_END 12\nEND\n"
        ]
    )
    stale_xao6 = bytes_concat(["XAO6", xal_zeros(88)])
    dec_stale = xa_try((lambda : xal_decode_xao2(stale_xao6)))
    trunc_bt = bytes_concat(["XAO7", xal_zeros(80), bytes_u32(4), bytes_u32(4294967295), bytes_u32(0)])
    dec_trunc_bt = xa_try((lambda : xal_decode_xao2(trunc_bt)))
    if (not al_eq(al_at(dec_stale, 0), sym("err"))):
        return "stale XAO6 magic was not rejected by XAO7 decoder"
    elif (not al_eq(al_at(dec_trunc_bt, 0), sym("err"))):
        return "truncated XAO7 btbl section was not rejected by decoder"
    elif (xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 1\nUSER_TEXT_END 2\nEND\n")) is None):
        return "duplicate USER_TEXT_END was not rejected"
    elif (xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 8\nEND\n")) is None):
        return "out-of-bounds USER_TEXT_END was not rejected"
    elif (xal_err_of(xal_parse_xao1("XAO1 o_b_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nUSER_TEXT_END 2\nEND\n")) is None):
        return "unaligned AArch64 USER_TEXT_END was not rejected"
    elif (xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nBTBL @cdata+999 @cdata+0\nEND\n")) is None):
        return "out-of-bounds BTBL @cdata offset was not rejected"
    elif al_truthy(xal_st_lacks_p(
        xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT f @cdata+4 @cdata+0 0\nEND\n")),
        "EXPORT @cdata offset out of range"
    )):
        return "out-of-bounds EXPORT @cdata offset was not rejected"
    else:
        return xal_binds(
            rx1(er1)(xal_parse_xao1(rt_x64_txt))(
                ox1(eo1)(xal_parse_xao1(o_x64_txt)),
                ra1(era1)(xal_parse_xao1(rt_a64_txt)),
                oa1(eoa1)(xal_parse_xao1(o_a64_txt))
            ),
            (
                ("btbl XAO1 parse failed: " + (er1 if al_truthy(er1) else (eo1 if al_truthy(eo1) else (era1 if al_truthy(era1) else eoa1))))
                if (al_truthy(er1) or al_truthy(eo1) or al_truthy(era1) or al_truthy(eoa1))
                else (
                    lambda gerr:
                        (
                            gerr
                            if al_truthy(gerr)
                            else (
                                lambda ex1:
                                    (
                                        lambda ea1:
                                            (
                                                lambda dx1, edx1:
                                                    (
                                                        lambda da1, eda1:
                                                            (("btbl XAO7 decode failed: " + (edx1 if al_truthy(edx1) else eda1)) if (al_truthy(edx1) or al_truthy(eda1)) else ("XAO7 magic missing from encoded object" if ((not al_truthy(string_eq_at(ex1, 0, "XAO7"))) or (not al_truthy(string_eq_at(ea1, 0, "XAO7")))) else ("x86-64 XAO7 BTBL/USER_TEXT_END decode mismatch" if ((not al_num_eq(al_len(dx1), 27)) or
                                                                (not al_num_eq(al_at(dx1, 24), 12)) or
                                                                al_num_eq(al_len(al_at(dx1, 23)), 0)) else ("a64 XAO7 BTBL/USER_TEXT_END decode mismatch" if ((not al_num_eq(al_len(da1), 27)) or
                                                                (not al_num_eq(al_at(da1, 24), 12)) or
                                                                al_num_eq(al_len(al_at(da1, 23)), 0)) else (
                                                                lambda sx1, sa1:
                                                                    (
                                                                        "XAO1 serializer missing BTBL or USER_TEXT_END lines"
                                                                        if ((string_find(sx1, "BTBL @cdata+24 @cdata+80\n", 0) < 0) or
                                                                            (string_find(sx1, "USER_TEXT_END 12\n", 0) < 0) or
                                                                            (string_find(sa1, "BTBL @cdata+48 @cdata+80\n", 0) < 0) or
                                                                            (string_find(sa1, "USER_TEXT_END 12\n", 0) < 0))
                                                                        else xal_binds(
                                                                            rx2(_er2)(xal_parse_xao1(xal_serialize_xao1(rx1)))(
                                                                                ox2(eo2)(xal_parse_xao1(sx1)),
                                                                                ra2(_era2)(xal_parse_xao1(xal_serialize_xao1(ra1))),
                                                                                oa2(eoa2)(xal_parse_xao1(sa1))
                                                                            ),
                                                                            (
                                                                                ("btbl XAO1 round-trip parse failed: " + (eo2 if al_truthy(eo2) else eoa2))
                                                                                if (al_truthy(eo2) or al_truthy(eoa2))
                                                                                else (
                                                                                    lambda td, td_err:
                                                                                        (
                                                                                            td_err
                                                                                            if al_truthy(td_err)
                                                                                            else (
                                                                                                lambda elf_x64, elf_a64:
                                                                                                    (
                                                                                                        lambda _s1, l1:
                                                                                                            (
                                                                                                                lambda _s2, l2:
                                                                                                                    (
                                                                                                                        (xal_rm_temp_dir(td), ("btbl link failed: " + (l1 if al_truthy(l1) else l2)))[-1]
                                                                                                                        if (al_truthy(l1) or al_truthy(l2))
                                                                                                                        else (
                                                                                                                            lambda bx, ba:
                                                                                                                                (xal_rm_temp_dir(td), (
                                                                                                                                    lambda cx:
                                                                                                                                        (
                                                                                                                                            cx
                                                                                                                                            if al_truthy(cx)
                                                                                                                                            else xal_st_check_btbl_elf(ba, 65624, 4259840, 4194496, 4194540, "a64 btbl")
                                                                                                                                        )
                                                                                                                                )(xal_st_check_btbl_elf(bx, 4184, 4198400, 4194496, 4194572, "x86-64 btbl")))[-1]
                                                                                                                        )(read_file(elf_x64), read_file(elf_a64))
                                                                                                                    )
                                                                                                            )(*(xal_link_xao_objects([ra2, oa2], elf_a64, 65536, 1)))
                                                                                                    )(*(xal_link_xao_objects([rx2, ox2], elf_x64, 65536, 1)))
                                                                                            )(xal_path_join(td, "bt_x64.elf"), xal_path_join(td, "bt_a64.elf"))
                                                                                        )
                                                                                )(*(xal_mktemp_dir("xa_btbl_test")))
                                                                            )
                                                                        )
                                                                    )
                                                            )(xal_serialize_xao1(dx1), xal_serialize_xao1(da1))))))
                                                    )(*(xal_decode_xao2(ea1)))
                                            )(*(xal_decode_xao2(ex1)))
                                    )(xal_encode_xao2(oa1))
                            )(xal_encode_xao2(ox1))
                        )
                )(xal_st_btbl_short_clo_guards(rx1))
            )
        )

# A nonzero .text slice bias must not change branch PCs or local target bases on either architecture.
def xal_st_reloc_slice_bias():
    tb = xal_zeros(16)
    base = 4194304
    bvas = [base, 0, 0, 0]
    vas = bytes_u64(al_wrap((base + 32)))
    tr = bytes_concat([bytes_u32(0), bytes_u32(0), bytes_u32(8), bytes_u32(2147483648)])
    x64 = xal_patch_job_text(tb, tr, 0, 16, 0, bvas, vas, None, "bias")
    a64_cfg = [None, 134217728]
    a64 = xal_patch_job_text(tb, tr, 0, 16, 0, bvas, vas, a64_cfg, "bias")
    xb = xal_patch_job_text(al_sub(tb, 8, 16), al_sub(tr, 8, 16), 0, 8, 8, bvas, vas, None, "bias")
    ab = xal_patch_job_text(al_sub(tb, 8, 16), al_sub(tr, 8, 16), 0, 8, 8, bvas, vas, a64_cfg, "bias")
    xo = xal_patch_job_text(al_sub(tb, 8, 16), al_sub(tr, 0, 8), 0, 8, 8, bvas, vas, None, "bias")
    ao = xal_patch_job_text(al_sub(tb, 8, 16), al_sub(tr, 0, 8), 0, 8, 8, bvas, vas, a64_cfg, "bias")
    if (al_truthy(al_at(x64, 1)) or
        al_truthy(al_at(a64, 1)) or
        al_truthy(al_at(xb, 1)) or
        al_truthy(al_at(ab, 1))):
        return "Relocation slice patch failed"
    elif (not al_equal(al_at(xb, 0), al_sub((al_at(x64, 0)), 8, 16))):
        return "x86-64 relocation slice changed PC displacement"
    elif (not al_equal(al_at(ab, 0), al_sub((al_at(a64, 0)), 8, 16))):
        return "AArch64 relocation slice changed PC displacement"
    elif (not (al_truthy(al_at(xo, 1)) and al_truthy(al_at(ao, 1)))):
        return "Relocation before the slice was not rejected"
    else:
        return None

# Check local BTBL boundary offsets and both orders of mixed local/external fields.
def xal_st_btbl_framing():
    clo = bytes_u32(0)
    name = bytes_u32(15)
    ext = (bytes_u32(4294967295) + bytes_u32(1) + "n")
    local = (clo + name)
    ext_first = (ext + name + local)
    ext_last = (local + clo + ext)
    if (not al_truthy(xal_validate_btbl_bin(local, 0, 8, 16))):
        return "Local BTBL boundary offsets were rejected"
    elif (al_truthy(xal_validate_btbl_bin(local, 0, 8, 15)) or
        al_truthy(xal_validate_btbl_bin((clo + bytes_u32(16)), 0, 8, 16)) or
        al_truthy(xal_validate_btbl_bin(local, 0, 7, 16))):
        return "Invalid local BTBL framing or offset was accepted"
    elif (not (al_truthy(xal_validate_btbl_bin(ext_first, 0, al_len(ext_first), 16)) and
        al_truthy(xal_validate_btbl_bin(ext_last, 0, al_len(ext_last), 16)))):
        return "Mixed local/external BTBL framing was rejected"
    elif al_truthy(xal_validate_btbl_bin(ext_last, 0, al_wrap((al_len(ext_last) - 1)), 16)):
        return "Truncated external BTBL field was accepted"
    else:
        return None

# Build a synthetic Mach-O 64-bit object with `n` external symbols in reverse name order plus one trailing duplicate.
# local
def xal_st_make_macho_syms(k: int, n: int, st_off: int, nlist_acc: XalStrlist, str_acc: XalStrlist) -> list[Any]:
    if (k >= n):
        dup = bytes_concat([bytes_u32(1), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)])
        nlists = bytes_concat(reverse(cons(dup, nlist_acc)))
        strtab = bytes_concat(cons(bytes_byte(0), reverse(str_acc)))
        return [nlists, strtab]
    else:
        nm = ("_s" + str(al_wrap((n - k))))
        rec = bytes_concat([bytes_u32(st_off), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)])
        return xal_st_make_macho_syms(al_wrap((k + 1)), n, al_wrap((st_off + al_wrap((al_len(nm) + 1)))), cons(rec, nlist_acc), cons((nm + bytes_byte(0)), str_acc))

# Verify XAO7 decode rejects hostile exports/relocs, Mach-O symtab sorts O(N log N) within strsize, and COFF rejects offset < 4.
# !caps: !try
def xal_st_xao7_hostile_decode() -> Any:
    base = xal_build_obj_full(
        "o_h_",
        None,
        None,
        xal_bytes_of([195, 195, 195, 195]),
        None,
        None,
        "",
        None,
        "",
        None,
        xal_zeros(16),
        None,
        None,
        None,
        None,
        None,
        None
    )
    bad_exp_trunc = xal_encode_xao2(map_put(base, 14, "abc"))
    bad_exp_clo = xal_encode_xao2(map_put(base, 14, bytes_concat([bytes_u32(1), "f", bytes_u32(8), bytes_u32(0), bytes_u32(0)])))
    bad_exp_cstr = xal_encode_xao2(map_put(base, 14, bytes_concat([bytes_u32(1), "f", bytes_u32(0), bytes_u32(12), bytes_u32(0)])))
    bad_rel_loc = xal_encode_xao2(map_put(base, 11, (bytes_u32(0) + bytes_u32(2684354559))))
    bad_rel_ext = xal_encode_xao2(map_put(base, 11, (bytes_u32(0) + bytes_u32(9))))
    bad_crel_off = xal_encode_xao2(map_put(base, 12, (bytes_u32(12) + bytes_u32(2147483648))))
    ms = xal_st_make_macho_syms(0, 512, 1, None, None)
    nlists = al_at(ms, 0)
    strtab = al_at(ms, 1)
    symoff = 56
    stroff = al_wrap((symoff + al_len(nlists)))
    lc = bytes_concat(
        [
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(symoff),
            bytes_u32(513),
            bytes_u32(stroff),
            bytes_u32(al_len(strtab))
        ]
    )
    mh = bytes_concat(
        [
            bytes_u32(4277009103),
            bytes_u32(16777228),
            bytes_u32(0),
            bytes_u32(1),
            bytes_u32(1),
            bytes_u32(24),
            bytes_u32(0),
            bytes_u32(0)
        ]
    )
    mobj = bytes_concat([mh, lc, nlists, strtab, "TRAILING_GARBAGE"])
    msyms = xal_macho_ext_syms(mobj)
    cstr = (bytes_u32(16) + "_ok_long_sym")
    csym_bad = bytes_concat([bytes_u32(0), bytes_u32(2), bytes_u32(0), xal_bytes_of([1, 0, 0, 0, 2, 0])])
    csym_ok = bytes_concat([bytes_u32(0), bytes_u32(4), bytes_u32(0), xal_bytes_of([1, 0, 0, 0, 2, 0])])
    cobj = bytes_concat(
        [
            xal_bytes_of([100, 134, 1, 0]),
            xal_zeros(4),
            bytes_u32(20),
            bytes_u32(2),
            xal_zeros(4),
            csym_bad,
            csym_ok,
            cstr,
            "JUNK"
        ]
    )
    csyms = xal_coff_ext_syms_loop(cobj, 20, 2, 56, 72, 0, None)
    bad_xao7_oob = bytes_concat(
        [
            "XAO7",
            xal_zeros(4),
            bytes_u32(1),
            xal_zeros(44),
            bytes_u32(16),
            xal_zeros(28),
            bytes_u32(4294967295)
        ]
    )
    bad_xao8_oob = bytes_concat(
        [
            "XAO8",
            xal_zeros(4),
            bytes_u32(1),
            xal_zeros(44),
            bytes_u32(16),
            xal_zeros(36),
            bytes_u32(4294967295)
        ]
    )
    x7_err = (lambda _o, e: e)(*(xal_decode_xao2_safe(bad_xao7_oob)))
    x8_err = (lambda _o, e: e)(*(xal_decode_xao2_safe(bad_xao8_oob)))
    mb_rec = bytes_concat([bytes_u32(1), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)])
    mb_nlists = xal_repeat_chunk(mb_rec, 512, None)
    mb_str = (bytes_byte(0) + xal_repeat_chunk("AAAAAAAA", 256, None))
    mb_lc = bytes_concat(
        [
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(56),
            bytes_u32(512),
            bytes_u32(al_wrap((56 + al_len(mb_nlists)))),
            bytes_u32(al_len(mb_str))
        ]
    )
    mb_syms = xal_macho_ext_syms(bytes_concat([mh, mb_lc, mb_nlists, mb_str]))
    cb_rec = bytes_concat([bytes_u32(0), bytes_u32(4), bytes_u32(0), xal_bytes_of([1, 0, 0, 0, 2, 0])])
    cb_syms_bin = xal_repeat_chunk(cb_rec, 512, None)
    cb_str = (bytes_u32(2052) + xal_repeat_chunk("BBBBBBBB", 256, None))
    cb_obj = bytes_concat(
        [
            xal_bytes_of([100, 134, 1, 0]),
            xal_zeros(4),
            bytes_u32(20),
            bytes_u32(512),
            xal_zeros(4),
            cb_syms_bin,
            cb_str
        ]
    )
    cb_syms = xal_coff_ext_syms_loop(
        cb_obj,
        20,
        512,
        al_wrap((20 + al_len(cb_syms_bin))),
        al_len(cb_obj),
        0,
        None
    )
    mo_nlists = xal_st_make_macho_overlap_nlists(1, 257, None)
    mo_lc = bytes_concat(
        [
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(56),
            bytes_u32(256),
            bytes_u32(al_wrap((56 + al_len(mo_nlists)))),
            bytes_u32(al_len(mb_str))
        ]
    )
    mo_syms = xal_macho_ext_syms(bytes_concat([mh, mo_lc, mo_nlists, mb_str]))
    if ((lambda _o, e: e)(*(xal_decode_xao2_safe(bad_exp_trunc))) is None):
        return "Hostile truncated XAO7 exports accepted"
    elif ((lambda _o, e: e)(*(xal_decode_xao2_safe(bad_exp_clo))) is None):
        return "Hostile OOB XAO7 export closure accepted"
    elif ((lambda _o, e: e)(*(xal_decode_xao2_safe(bad_exp_cstr))) is None):
        return "Hostile OOB XAO7 export cstring accepted"
    elif ((lambda _o, e: e)(*(xal_decode_xao2_safe(bad_rel_loc))) is None):
        return "Hostile OOB XAO7 local reloc target accepted"
    elif ((lambda _o, e: e)(*(xal_decode_xao2_safe(bad_rel_ext))) is None):
        return "Hostile OOB XAO7 ext reloc index accepted"
    elif ((lambda _o, e: e)(*(xal_decode_xao2_safe(bad_crel_off))) is None):
        return "Hostile OOB XAO7 crel patch site accepted"
    elif (not (stringp(x7_err) and (string_find(x7_err, "payload length mismatch", 0) >= 0))):
        return ("Hostile XAO7 OOB rel_syms gave wrong error: " + str(x7_err))
    elif (not (stringp(x8_err) and (string_find(x8_err, "payload length mismatch", 0) >= 0))):
        return ("Hostile XAO8 OOB rel_syms gave wrong error: " + str(x8_err))
    elif (not (al_num_eq(xal_list_len(mb_syms), 1) and al_num_eq(al_len(head(mb_syms)), 2048))):
        return "Mach-O duplicate strx symtab bomb did not deduplicate to 1 symbol"
    elif (not (al_num_eq(xal_list_len(cb_syms), 1) and al_num_eq(al_len(head(cb_syms)), 2048))):
        return "COFF duplicate strtab-offset symtab bomb did not deduplicate to 1 symbol"
    elif (xal_list_len(mo_syms) > 48):
        return "Mach-O overlapping-suffix symtab bomb exceeded O(N) byte cap"
    elif (not al_num_eq(xal_list_len(msyms), 512)):
        return "Mach-O ext sym sort/dedup count mismatch"
    elif (not al_equal(head(msyms), "_s1")):
        return "Mach-O ext sym sort order mismatch"
    elif (not al_equal(csyms, ["_ok_long_sym"])):
        return "COFF ext-syms failed strtab boundary/header-offset check"
    else:
        return None

# Build Mach-O nlist_64 records with distinct strx offsets k..lim-1 for overlapping-suffix OOM-cap testing.
# local
def xal_st_make_macho_overlap_nlists(k: int, lim: int, acc: XalStrlist) -> str:
    if (k >= lim):
        return bytes_concat(reverse(acc))
    else:
        rec = bytes_concat([bytes_u32(k), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)])
        return xal_st_make_macho_overlap_nlists(al_wrap((k + 1)), lim, cons(rec, acc))

# Run all AArch64, init-freeze-top, and XAO7/BTBL linker self-test suites in sequence.
# !caps: (!fs !exec !actors !try)
def xal_st_a64_tests():
    return al_or(
        xal_st_reloc_slice_bias(),
        lambda: al_or(
            xal_st_btbl_framing(),
            lambda: al_or(
                xal_st_xao7_hostile_decode(),
                lambda: al_or(
                    xal_st_init_freeze_top_order(),
                    lambda: al_or(
                        xal_st_a64_xao6_and_parse(),
                        lambda: al_or(
                            xal_st_a64_link_and_relocs(),
                            lambda: al_or(
                                xal_st_a64_veneer_and_guards(),
                                lambda: al_or(xal_st_a64_fwd_veneer_and_guards(), lambda: xal_st_btbl_and_xao7())
                            )
                        )
                    )
                )
            )
        )
    )

# Write fixture units and return a manifest in source order.
# !caps: (!io !fs)
def xal_st_xif_write_units(td: str, sources: XalStrlist, i: int, paths: XalStrlist) -> XalStrlist:
    if (sources is None):
        return reverse(paths)
    else:
        path = xal_path_join(td, ("unit-" + str(i) + ".aln"))
        _w = bytes_write_file(head(sources), path, 384)
        return xal_st_xif_write_units(td, tail(sources), al_wrap((i + 1)), cons((path + "\n"), paths))

# Run one manifest through each target and check the value `main` prints or the specific build error. An
# aarch64-linux binary runs under `qemu`; with `qemu` "" it is only built (the caller reports the run as [SKIP]).
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_backends(td: str, comp: str, man: str, targets: XalStrlist, want: str, bad: bool, qemu: str):
    if (targets is None):
        return None
    else:
        target = head(targets)
        a64 = al_equal(target, "aarch64-linux")
        out = xal_path_join(td, (target + ".elf"))
        cache = xal_path_join(td, ("cache-" + target))
        _stats, err = xal_build_manifest_target(man, out, comp, cache, cons(0, 180224), target)
        problem = ((
            None
            if (al_truthy(err) and (string_find(err, want, 0) >= 0))
            else ("expected " + want + ", got " + (err if al_truthy(err) else "success"))
        ) if al_truthy(bad) else (err if al_truthy(err) else (None if (al_truthy(a64) and al_equal(qemu, "")) else (
            lambda r:
                (
                    None
                    if (al_num_eq(head(r), 0) and al_equal(head(tail(r)), (want + "\n")))
                    else ("expected " + want + ", got " + head(tail(r)) + nth(2, r))
                )
        )(sys_exec(([qemu, out, "--call", "main"] if al_truthy(a64) else [out, "--call", "main"]), "")))))
        if al_truthy(problem):
            return (target + ": " + problem)
        else:
            return xal_st_xif_backends(td, comp, man, tail(targets), want, bad, qemu)

# Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on `targets` (AArch64 runs under `qemu`).
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_build_on(comp: str, label: str, sources: XalStrlist, want: str, bad: bool, targets: XalStrlist, qemu: str):
    td, temp_err = xal_mktemp_dir("xa_xif_test")
    if al_truthy(temp_err):
        return temp_err
    else:
        man = xal_path_join(td, "test.manifest")
        paths = xal_st_xif_write_units(td, sources, 0, None)
        _w = bytes_write_file(bytes_concat(paths), man, 384)
        problem = xal_st_xif_backends(td, comp, man, targets, want, bad, qemu)
        xal_rm_temp_dir(td)
        if al_truthy(problem):
            return (label + ": " + problem)
        else:
            return None

# Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on x86-64 AIR.
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_build(comp: str, label: str, sources: XalStrlist, want: str, bad: bool):
    return xal_st_xif_build_on(comp, label, sources, want, bad, ["x86_64-linux"], "")

# First executable regular file `nm` in `dirs` (the system bin dirs `sys-exec` resolves bare names in), or "".
# !caps: (!fs-ro !try)
def xal_st_which_in(nm: str, dirs: XalStrlist) -> str:
    if (dirs is None):
        return ""
    else:
        p = (head(dirs) + "/" + nm)
        st = xal_stat_quiet(p)
        if (al_truthy(xal_reg_stat_p(st)) and (not al_num_eq((nth(2, st) & 73), 0))):
            return p
        else:
            return xal_st_which_in(nm, tail(dirs))

# Probe `$HOME/.local/bin/<nm>` for an optional tool only when it and that directory are owned by the user and not
# group- (unless the user's own group) or world-writable; "" otherwise.
# !caps: !exec
def xal_st_which_local(nm: str) -> str:
    sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", nm], "")
    if al_num_eq(head(ex), 0):
        return head(tail(ex))
    else:
        return ""

# Absolute path of optional tool `nm` in the system bin dirs, else a safe `$HOME/.local/bin` entry; "" when absent.
# !caps: (!fs-ro !exec !try)
def xal_st_which(nm: str) -> str:
    p = xal_st_which_in(nm, ["/usr/bin", "/bin", "/usr/local/bin"])
    if al_equal(p, ""):
        return xal_st_which_local(nm)
    else:
        return p

# Locate qemu-aarch64 (else qemu-aarch64-static) to run the AArch64 XIF self-test binaries; "" when absent.
# !caps: (!fs-ro !exec !try)
def xal_st_find_qemu() -> str:
    q = xal_st_which("qemu-aarch64")
    if al_equal(q, ""):
        return xal_st_which("qemu-aarch64-static")
    else:
        return q

# Cover provisional fields, late Wave-2 activation, reserved twin defs/structs/ADTs/macros, and module flattening.
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_resolution(comp: str):
    return al_or(
        xal_st_xif_build(comp, "cross-unit fields", [
            "(type (Id a) a) (struct (Box a) (val a)) (data (Opt a) None (Some (val a)))",
            "(struct Pt (x (Id f64))) (struct Hold (b (Box i64))) (data Wrap (W (x (Opt i64))) Empty)\n         (def mk () (list (pt-x (make-pt 1.5)) (box-val (hold-b (make-hold (make-box 42))))))\n         (def wrap () -> Wrap (W (Some 24)))",
            "(def main () (list (mk) (match (wrap) ((W (Some n)) n) (_ 0))))"
        ], "((1.5 42) 24)", None),
        lambda: al_or(
            xal_st_xif_build(comp, "undefined generic field", ["(struct Hold (b (Missing i64)))", "(def main () 42)"], "unknown parameterized type missing", True),
            lambda: al_or(
                xal_st_xif_build(comp, "wrong sibling type arity", ["(struct (Box a) (val a))", "(struct Hold (b (Box i64 str))) (def main () 42)"], "Type box expects 1 type argument, got 2", True),
                lambda: al_or(
                    xal_st_xif_build(comp, "caller-owned Wave-2 alias", [
                        "(def get-k ((m MyMap)) -> i64 (map-get-or m \"k\" 0))",
                        "(type MyMap (map str i64)) (def dyn-list () -> any (list 42))\n         (def take-str ((s str)) -> i64 (string-length s))\n         (def main () -> i64\n           (let ((xs (dyn-list)) (n (get-k (map \"k\" 7))))\n             (+ n (if (and (pairp xs) (stringp (car xs))) (take-str (car xs)) 0))))"
                    ], "7", None),
                    lambda: al_or(
                        xal_st_xif_build(comp, "reserved parser twin", ["(def xa-std-parse-lisp-try (s) nil)", "(def main () 42)"], "Reserved internal name: xa-std-parse-lisp-try", True),
                        lambda: al_or(
                            xal_st_xif_build(comp, "reserved parser twin via data", [
                                "(data Fake (xa-std-parse-lisp-try (x any)))",
                                "(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))"
                            ], "Reserved internal name: xa-std-parse-lisp-try", True),
                            lambda: al_or(
                                xal_st_xif_build(comp, "reserved pvec len via data", ["(data Fake (xa-pvec-len (x any)))", "(def main () (xa-pvec-len (pvec-empty)))"], "Reserved internal name: xa-pvec-len", True),
                                lambda: al_or(
                                    xal_st_xif_build(comp, "reserved pvec pred via struct", ["(struct xa-pvec-ok (v i64))", "(def main () (xa-pvec-ok-p (pvec-empty)))"], "Reserved internal name: xa-pvec-ok-p", True),
                                    lambda: al_or(
                                        xal_st_xif_build(comp, "reserved pvec acc via struct", ["(struct xa-pvec (len i64) (ref i64))", "(def main () (xa-pvec-len (pvec-empty)))"], "Reserved internal name: xa-pvec-len", True),
                                        lambda: al_or(
                                            xal_st_xif_build(comp, "reserved parser acc via struct", ["(struct xa-std-parse-lisp (try i64))", "(def main () (xa-std-parse-lisp-try \"(+ 1 2)\"))"], "Reserved internal name: xa-std-parse-lisp-try", True),
                                            lambda: al_or(
                                                xal_st_xif_build(comp, "reserved pvec len via defmacro", ["(defmacro xa-pvec-len (x) 999)", "(def main () (xa-pvec-len (pvec-empty)))"], "reserved name", True),
                                                lambda: al_or(
                                                    xal_st_xif_build(comp, "cross-unit macro with mixed-case head", ["(DeFmAcRo inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"], "42", None),
                                                    lambda: al_or(
                                                        xal_st_xif_build(comp, "cross-unit macro with escaped head", ["(|def\\macro| inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"], "42", None),
                                                        lambda: al_or(
                                                            xal_st_xif_build(comp, "module field and macro prelude", [
                                                                "(type Real f64)",
                                                                "(module gm (export Wrap make-wrap wrap-x) (struct Wrap (x Real)))",
                                                                "(defmacro real-value () 3.5) (def main () (gm/wrap-x (gm/make-wrap (real-value))))"
                                                            ], "3.5", None),
                                                            lambda: al_or(
                                                                xal_st_xif_build(comp, "module field with outer type and sibling import", [
                                                                    "(type Real f64)",
                                                                    "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x Real)) (def call-a () (wrap-real)))",
                                                                    "(def main () (list (b/wrap-x (b/make-wrap 2.5)) (b/call-a)))"
                                                                ], "(2.5 99)", None),
                                                                lambda: al_or(
                                                                    xal_st_xif_build(comp, "genuine 2-field module import collision still rejected", [
                                                                        "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x real)) (def call-a () (wrap-real)))",
                                                                        "(def main () (list (b/wrap-x (b/make-wrap 2.5 1)) (b/call-a)))"
                                                                    ], "conflicts with local definition in b", True),
                                                                    lambda: al_or(
                                                                        xal_st_xif_build(comp, "cross-unit effect-poly direct effectful fn arg", [
                                                                            "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                            "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                            "(def main () -> i64 !io (mh/apply1 mio/bump-io 41))"
                                                                        ], "42", None),
                                                                        lambda: al_or(
                                                                            xal_st_xif_build(comp, "cross-unit effect-poly missing caller cap rejected", [
                                                                                "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                                "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                                "(def main () -> i64 (mh/apply1 mio/bump-io 41))"
                                                                            ], "requires !io", True),
                                                                            lambda: al_or(
                                                                                xal_st_xif_build(comp, "untyped cross-unit multiple values", [
                                                                                    "(def two () (values 1 2)) (def three (x) (if (> x 0) (values x (+ x 1) (+ x 2)) (values 0 0 0)))\n         (def spin-a (n) (if (= n 0) 'done (spin-b (- n 1))))",
                                                                                    "(def fwd () (two)) (def spin-b (n) (spin-a n))",
                                                                                    "(def main () (list (bind (x y) (two) (list x y)) (bind (x y) (fwd) (list x y)) (bind (a b c) (three 5) (list a b c))\n           (spin-a 1000000)))"
                                                                                ], "((1 2) (1 2) (5 6 7) done)", None),
                                                                                lambda: al_or(
                                                                                    xal_st_xif_build(comp, "cross-unit &rest packing (bare and typed, direct and apply)", [
                                                                                        "(def g (a &rest xs) (list a xs))\n         (def u1-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))",
                                                                                        "(def fwd (q) (g q 20 30))",
                                                                                        "(def main () (list (g 10 20) (u1-sum 10 1 2 3) (fwd 10) (apply g 10 (list 1 2)) (g 10)))"
                                                                                    ], "((10 (20)) 13 (10 (20 30)) (10 (1 2)) (10 nil))", None),
                                                                                    lambda: al_or(
                                                                                        xal_st_xif_build(comp, "private defmacro with cross-unit module import", [
                                                                                            "(module m1 (export f) (def f () -> i64 42))",
                                                                                            "(module m2 (export g) (import m1 :as m1) (defmacro id (x) x) (def g () -> i64 (id (m1/f))))",
                                                                                            "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                        ], "42", None),
                                                                                        lambda: al_or(
                                                                                            xal_st_xif_build(comp, "private defmacro with unqualified cross-unit import", [
                                                                                                "(module m1 (export f) (def f () -> i64 40))",
                                                                                                "(module m2 (export g) (import m1) (defmacro add2 (x) `(+ ,x 2)) (def g () -> i64 (add2 (f))))",
                                                                                                "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                            ], "42", None),
                                                                                            lambda: al_or(
                                                                                                xal_st_xif_build(comp, "private defmacro calling imported sibling pure helper", [
                                                                                                    "(module mh (export mk) (def- bump ((n i64)) -> i64 (+ n 2)) (def mk ((n i64)) -> i64 (bump n)))",
                                                                                                    "(module m2 (export g) (import mh :as h) (def- w ((n i64)) -> i64 (h/mk n)) (defmacro gen () (w 40)) (def g () -> i64 (gen)))",
                                                                                                    "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                                ], "42", None),
                                                                                                lambda: xal_st_xif_build(comp, "chained private-macro helper called by needed sibling private macro", [
                                                                                                    "(module ma (export mk) (defmacro twice (x) `(* 2 ,x)) (def mk ((n i64)) -> i64 (twice n)))",
                                                                                                    "(module mb (export g em) (import ma :as a) (defmacro gen () (a/mk 21)) (defmacro em () 0) (def g () -> i64 (gen)))",
                                                                                                    "(import mb :as b) (def main () -> i64 (+ (b/em) (b/g)))"
                                                                                                ], "42", None)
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

# Wave-T9C across real units: a unit declaring `(trait ...)` and `(impl ...)` publishes `__xa_trait_meta` and
# `__xa_impl_meta` in its XIF1 interface, so a sibling that declares neither resolves trait-method calls and
# constrained generics against it and links and runs; whole-program impl coherence rejects one `(trait, type)` or
# one `(trait, constructor)` blanket impl provided by two units, while two types stay legal.
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_t9c_cross_unit(comp: str):
    trait_u = "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n"
    impl_i64 = "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n"
    bimpl_l = "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (- (len x) (len y))))\n"
    impl_str = "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n"
    return al_or(
        xal_st_xif_build(comp, "cross-unit trait call and constrained generic", [
            (trait_u + impl_i64),
            ("(def (mx (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n" + "(def main () -> (list i64) (list (cmp 9 2) (mx 3 8)))\n")
        ], "(7 8)", None),
        lambda: al_or(
            xal_st_xif_build(comp, "cross-unit effect-polymorphic constrained generic", [
                (trait_u + impl_i64),
                ("(def (mx (a Ord) !e) ((x a) (y a)) -> a !e (if (> (cmp x y) 0) x y))\n" + "(def main () -> i64 (mx 7 3))\n")
            ], "7", None),
            lambda: al_or(
                xal_st_xif_build(comp, "one trait implemented for two types across units", [trait_u, impl_i64, impl_str, "(def main () -> (list i64) (list (cmp 9 2) (cmp \"abc\" \"d\")))\n"], "(7 2)", None),
                lambda: al_or(
                    xal_st_xif_build(comp, "duplicate cross-unit impl rejected", [
                        trait_u,
                        "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 111))\n",
                        "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 999))\n",
                        "(def main () -> i64 (cmp 1 2))\n"
                    ], "duplicate impl of trait", True),
                    lambda: xal_st_xif_build(comp, "duplicate cross-unit blanket impl rejected", [
                        (trait_u + impl_i64 + bimpl_l + "(def h1 () -> i64 (cmp (list 1) (list 2)))\n"),
                        (bimpl_l + "(def main () -> i64 (+ (h1) (cmp (list 3) (list 4))))\n")
                    ], "duplicate impl of trait", True)
                )
            )
        )
    )

# Whole-program ADT tag bases across units on x86-64 AIR and aarch64-linux (run under `qemu`, built only when ""):
# taa/tguh share hash slot 23117, tab/tgui slot 23118 and tac slot 23119, so later units' isolated bases are pinned to
# the whole-program ones and sibling metas must carry the pinned bases when a pinned unit is refined or compiled.
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_adt_bases(comp: str, qemu: str):
    tgts = ["x86_64-linux", "aarch64-linux"]
    return al_or(
        xal_st_xif_build_on(comp, "whole-program ADT tag bases across colliding units", [
            "(data Taa (A1) (A2 (x i64)))",
            "(data Tguh (G1) (G2 (y i64))) (def mk-g2 (n) (G2 n)) (def tg (v) (match v ((G1) 'g1) ((G2 y) (list 'g2 y)) (_ 'other)))",
            "(def ta (v) (match v ((A1) 'a1) ((A2 x) (list 'a2 x)) (_ 'other))) (data Tab (B1) (B2 (z i64)))",
            "(def main () (list (A2 1) (mk-g2 2) (B2 3) (ta (mk-g2 4)) (tg (A2 5)) (tg (B2 6)) (taa-p (mk-g2 7)) (tab-p (B2 8))))"
        ], "(#(1480489 1) #(1480553 2) #(1480617 3) other other other nil t)", None, tgts, qemu),
        lambda: al_or(
            xal_st_xif_build_on(comp, "pinned ADT field naming a sibling isolated at its pinned base", [
                "(data Taa (A1) (A2 (x i64)))",
                "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
                "(data Tab (B1) (B2 (z i64)))",
                "(def main () (list (A2 1) (G2 (B2 2)) (B2 3) (tg (G2 (B1))) (tg (B2 4)) (taa-p (G1)) (tguh-p (B1)) (tab-p (G2 (B1)))\n             (match (G2 (B2 5)) ((G2 (B2 z)) z) (_ 0))))"
            ], "(#(1480489 1) #(1480553 #(1480617 2)) #(1480617 3) (g2 t) other nil nil nil 5)", None, tgts, qemu),
            lambda: al_or(
                xal_st_xif_build_on(comp, "pinned ADT field naming a generic sibling", [
                    "(data Taa (A1) (A2 (x i64)))",
                    "(data Tguh (G1) (G2 (b (Tab i64)))) (def tg ((v Tguh)) (match v ((G1) 'g1) ((G2 (B2 z)) (list 'g2 z)) ((G2 b) (list 'g2b (tab-p b)))))",
                    "(data (Tab a) (B1) (B2 (z a)))",
                    "(def main () (list (G2 (B2 2)) (B2 3) (tg (G2 (B2 4))) (tg (G2 (B1))) (tg (G1)) (tab-p (G1)) (tguh-p (B1)) (taa-p (G1))))"
                ], "(#(1480553 #(1480617 2)) #(1480617 3) (g2 4) (g2b t) g1 nil nil nil)", None, tgts, qemu),
                lambda: al_or(
                    xal_st_xif_build_on(comp, "pinned ADT fields naming two siblings isolated at one base", [
                        "(data Taa (A1) (A2 (x i64)))",
                        "(data Tguh (G1) (G2 (y i64)))",
                        "(data Tab (B1 (a Taa) (g Tguh)) (B2)) (def tb (v) (match v ((B1 a g) (list (taa-p a) (tguh-p g) (tguh-p a))) ((B2) 'b2) (_ 'other)))",
                        "(def main () (list (A2 1) (G2 2) (B1 (A1) (G2 3)) (tb (B1 (A2 4) (G1))) (tb (G2 5)) (tb (B2)) (taa-p (G1)) (tguh-p (A1))\n             (match (B1 (A2 6) (G2 7)) ((B1 (A2 x) (G2 y)) (list x y)) (_ 0))))"
                    ], "(#(1480489 1) #(1480553 2) #(1480616 #(1480488) #(1480553 3)) (t t nil) other b2 nil nil (6 7))", None, tgts, qemu),
                    lambda: xal_st_xif_build_on(comp, "mutual and chained colliding ADTs across units", [
                        "(data Taa (A1) (A2 (i Tgui)))",
                        "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
                        "(data Tab (B1) (B2 (g Tguh)) (B3 (c Tac)))\n           (def tb (v) (match v ((B1) 'b1) ((B2 g) (list 'b2 (tguh-p g))) ((B3 c) (list 'b3 (tac-p c))) (_ 'other)))",
                        "(data Tac (C1 (a Taa)) (C2))",
                        "(data Tgui (I1) (I2 (c Tac))) (def ti (v) (match v ((I1) 'i1) ((I2 c) (list 'i2 (tac-p c))) (_ 'other)))",
                        "(def main () (list (A2 (I2 (C2))) (G2 (B2 (G1))) (B3 (C1 (A1))) (I1) (tg (B1)) (tg (G2 (B3 (C2)))) (tb (G2 (B1)))\n             (tb (B2 (G1))) (tb (B3 (C2))) (ti (C2)) (ti (I2 (C1 (A1)))) (taa-p (I1)) (tab-p (G1)) (tac-p (I1)) (tgui-p (B1))\n             (match (A2 (I2 (C1 (A2 (I1))))) ((A2 (I2 (C1 (A2 (I1))))) 'deep) (_ 'flat))))"
                    ], "(#(1480489 #(1480745 #(1480681))) #(1480553 #(1480617 #(1480552))) #(1480618 #(1480680 #(1480488))) #(1480744) other (g2 t) other (b2 t) (b3 t) other (i2 t) nil nil nil nil deep)", None, tgts, qemu)
                )
            )
        )
    )

# Reject -0 on unsigned CLI flags (--workers, --bss-size) and fail closed without blocking on FIFO/ELOOP/dir manifests and sources.
# local
# !caps: (!fs !exec !try)
def xal_st_hostile_cli_io() -> str | None:
    ew0 = xal_err_of(xal_parse_cli(["--workers", "-0"], xal_default_cli_opts()))
    eb0 = xal_err_of(xal_parse_cli(["--bss-size", "-0"], xal_default_cli_opts()))
    if ((ew0 is None) or (eb0 is None)):
        return "CLI accepted -0 for --workers or --bss-size"
    else:
        td, terr = xal_mktemp_dir("xa_hostile_io")
        if al_truthy(terr):
            return terr
        else:
            fifo = xal_path_join(td, "p.fifo")
            eloop = xal_path_join(td, "loop")
            subd = xal_path_join(td, "subd")
            man_f = xal_path_join(td, "fifo_entry.manifest")
            man_d = xal_path_join(td, "dir_entry.manifest")
            _mk = sys_exec(["mkfifo", fifo], "")
            _ln = sys_exec(["ln", "-s", eloop, eloop], "")
            _md = sys_mkdir(subd)
            _wf = bytes_write_file((fifo + "\n"), man_f, 384)
            _wd = bytes_write_file((subd + "\n"), man_d, 384)
            r_fifo_in = xal_read_input(fifo)
            r_fifo_reg = xal_read_regular(fifo)
            r_eloop_in = xal_read_input(eloop)
            e_mf = xal_err_of(xal_read_manifest(fifo))
            e_me = xal_err_of(xal_read_manifest(eloop))
            e_md = xal_err_of(xal_read_manifest(subd))
            e_ef = xal_err_of(xal_read_manifest(man_f))
            e_ed = xal_err_of(xal_read_manifest(man_d))
            xal_rm_temp_dir(td)
            if ((r_fifo_in is None) and
                (r_fifo_reg is None) and
                (r_eloop_in is None) and
                al_truthy(e_mf) and
                al_truthy(e_me) and
                al_truthy(e_md) and
                al_truthy(e_ef) and
                al_truthy(e_ed)):
                return None
            else:
                return "FIFO/ELOOP/dir hostile manifest or source read unexpectedly succeeded"

# Reject malformed/wraparound XAO1 directives, invalid XAO7 headers, malformed XIF1 meta/sig/trigger lines, and non-converging refinement.
# !caps: (!io !fs !exec !actors !try)
def xal_st_r16_malformed():
    e1 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -1 foo\nEND\n"))
    e2 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 4294967296 foo\nEND\n"))
    e3 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -4294967296 foo\nEND\n"))
    e4 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 2 foo\nEND\n"))
    e5 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_REL64 4294967296 foo\nEND\n"))
    e6 = xal_err_of(xal_parse_xao1("XAO1 o1_\nXAO1 o2_\nEND\n"))
    e7 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\nTEXT_REL_A64_ABS64 1 foo\nEND\n"))
    e8 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 32\nCDATA_HEX 0000000000000000000000000000000000000000000000000000000000000000\nEXPORT f @cdata+0 @cdata+16 -1\nEND\n"))
    e9 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 0100009021000091\nTEXT_REL_A64_ADR21 4 foo\nEND\n"))
    ex1 = xal_err_of(xal_decode_xao2_safe(("XAO7" + xal_zeros(88))))
    ex2 = xal_err_of(xal_decode_xao2_safe(bytes_concat(["XAO7", bytes_u32(32), bytes_u32(3), xal_zeros(80), "o1_"])))
    ex3 = xal_err_of(xal_decode_xao2_safe(bytes_concat(["XAO7", bytes_u32(16), bytes_u32(3), bytes_u32(0), bytes_u32(5), xal_zeros(72), "o1_12345"])))
    ei1 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_struct_meta)\n"))
    ei2 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_meta)\n"))
    ei3 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_mod_meta \"m\" (123) () () ())\n"))
    ei4 = xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x . y) nil)\n"))
    ei5 = xal_err_of(xal_xif_parse("XIF1\nS f 99 (def f (x) nil)\n"))
    ei6 = xal_err_of(xal_xif_parse("XIF1\nT a\nT b\n"))
    ei7 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\")\n"))
    ei8 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\" 1001)\n"))
    ei9 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"\" 1000)\n"))
    efp = xal_err_of(xal_xif_refine_fp(4, 4, {}, {}, [], None, None, None, None, None, "", "", "", "", None, {}, 1))
    if (al_truthy(e1) and
        al_truthy(e2) and
        al_truthy(e3) and
        al_truthy(e4) and
        al_truthy(e5) and
        al_truthy(e6) and
        al_truthy(e7) and
        al_truthy(e8) and
        al_truthy(e9) and
        al_truthy(ex1) and
        al_truthy(ex2) and
        al_truthy(ex3) and
        al_truthy(ei1) and
        al_truthy(ei2) and
        al_truthy(ei3) and
        al_truthy(ei4) and
        al_truthy(ei5) and
        al_truthy(ei6) and
        al_truthy(ei7) and
        al_truthy(ei8) and
        al_truthy(ei9) and
        al_truthy(efp) and
        (string_find(efp, "did not converge", 0) >= 0)):
        return xal_st_hostile_cli_io()
    else:
        return "malformed XAO1/XAO7/XIF1/refine-cap check unexpectedly succeeded"

# Build the `m0..m<hops-1>` module-alias chain units followed by `mw` (`(struct W (x T<hops-1>))`) and `main-src`.
def xal_st_r18_alias_chain_loop(i: int, hops: int, main_src: str, acc: XalStrlist) -> XalStrlist:
    if (i >= hops):
        last_i = str(al_wrap((hops - 1)))
        mw = bytes_concat(["(module mw (export W make-w w-x w-p) (import m", last_i, ") (struct W (x T", last_i, ")))"])
        return reverse(cons(main_src, cons(mw, acc)))
    else:
        si = str(i)
        u = (
            "(module m0 (export T0) (type T0 f64))"
            if al_num_eq(i, 0)
            else (
                lambda sp:
                    bytes_concat(["(module m", si, " (export T", si, ") (import m", sp, ") (type T", si, " T", sp, "))"])
            )(str(al_wrap((i - 1))))
        )
        return xal_st_r18_alias_chain_loop(al_wrap((i + 1)), hops, main_src, cons(u, acc))

# Construct a multi-unit manifest with a `hops`-long cross-unit module alias chain feeding `(struct W (x T<hops-1>))`.
def xal_st_r18_alias_chain(hops: int, main_src: str) -> XalStrlist:
    return xal_st_r18_alias_chain_loop(0, hops, main_src, None)

# Round-16/18 cross-unit XAO/XIF1 self-tests on x86-64 AIR and aarch64-linux: cross-unit module imports (diamond, cyclic,
# 3/9/12-hop alias chains, ADT match, defmacro), duplicate module rejection, module privacy + opaque types + colliding
# private ADT tag-base allocation, and concrete effect-annotated fn params + funcall/apply eta-wrapping.
# !caps: (!io !fs !exec !actors !try)
def xal_st_r16_xao_checks(comp: str, qemu: str):
    tgts = ["x86_64-linux", "aarch64-linux"]
    priv_u0 = "(module m0 (export leak leak2) (data Secret S1 S2) (def leak () -> any (S2)) (def leak2 () -> any (S1))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))"
    priv_u0_ar = "(module m0 (export leak leak2) (data Secret (S1 (a i64) (b i64)) (S2 (c i64))) (def leak () -> any (S2 99)) (def leak2 () -> any (S1 1 2))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))"
    nire_u1 = "(data Nire Red Green)"
    cls_u2 = "(def classify (c) (match c (Red 'red) (Green 'green) (_ 'other))) (def main () (list (classify (get-leak)) (classify (get-leak2)) (green-p (get-leak)) (nire-p (get-leak))))"
    return al_or(
        xal_st_r16_malformed(),
        lambda: al_or(
            xal_st_xif_build_on(comp, "r16 diamond cross-unit module import + raw-f64 struct", [
                "(module base (export Real Pt make-pt pt-x pt-y pt-p) (type Real f64) (struct Pt (x Real) (y Real)))",
                "(module left (export add-x) (import base) (def add-x ((p Pt) (dx Real)) -> Real (f64+ (pt-x p) dx)))",
                "(module right (export add-y) (import base) (def add-y ((p Pt) (dy Real)) -> Real (f64+ (pt-y p) dy)))",
                "(import base) (import left) (import right)\n           (def main () (let ((p (make-pt 1.5 2.5)) (fake (vec '__struct_base/pt 1.5 2.5)))\n             (list (pt-p p) (pt-p fake) (add-x p 10.0) (add-y p 20.0) (match p ((Pt a b) (f64+ a b)) (_ -1.0)))))"
            ], "(t nil 11.5 22.5 4.0)", None, tgts, qemu),
            lambda: al_or(
                xal_st_xif_build_on(comp, "r16 cyclic cross-unit module imports", [
                    "(module m0 (export even-p) (import m1) (def even-p ((n i64)) -> bool (if (= n 0) t (odd-p (- n 1)))))",
                    "(module m1 (export odd-p) (import m0) (def odd-p ((n i64)) -> bool (if (= n 0) nil (even-p (- n 1)))))",
                    "(import m0) (def main () (list (even-p 10) (even-p 11)))"
                ], "(t nil)", None, tgts, qemu),
                lambda: al_or(
                    xal_st_xif_build_on(comp, "r16 3-hop module alias chain + 1-field raw-f64 struct", [
                        "(module u0 (export Real) (type Real f64))",
                        "(module m1 (export MyR) (import u0) (type MyR Real))",
                        "(module m2 (export Wrap make-wrap wrap-x wrap-p) (import m1) (struct Wrap (x MyR)))",
                        "(import m2) (def main () (let ((w (make-wrap 3.5)) (fake (vec '__struct_m2/wrap 3.5))) (list (wrap-p w) (wrap-p fake) (wrap-x w))))"
                    ], "(t nil 3.5)", None, tgts, qemu),
                    lambda: al_or(
                        xal_st_xif_build_on(comp, "r18 9-hop module alias chain + 1-field raw-f64 struct", xal_st_r18_alias_chain(9, "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"), "(t nil 3.5)", None, tgts, qemu),
                        lambda: al_or(
                            xal_st_xif_build_on(comp, "r18 9-hop module alias chain rejects wrong 2-arg ctor call", xal_st_r18_alias_chain(9, "(import mw) (def main () (make-w 3.5 9.25))"), "expects 1", True, tgts, qemu),
                            lambda: al_or(
                                xal_st_xif_build_on(comp, "r18 9-hop module alias chain rejects wrong 2-field struct pattern", xal_st_r18_alias_chain(9, "(import mw) (def main () (match (make-w 3.5) ((W a b) (list a b)) (_ nil)))"), "match: wrong arity for struct", True, tgts, qemu),
                                lambda: al_or(
                                    xal_st_xif_build_on(comp, "r18 12-hop module alias chain + 1-field raw-f64 struct", xal_st_r18_alias_chain(12, "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"), "(t nil 3.5)", None, tgts, qemu),
                                    lambda: al_or(
                                        xal_st_xif_build_on(comp, "r16 cross-unit imported ADT + defmacro", [
                                            "(module m0 (export Color Red Green Blue add2) (data Color Red Green Blue) (defmacro add2 (x) `(+ ,x 2)))",
                                            "(import m0 :as c) (def main () (list (c/add2 40) (match (c/Red) (c/Red 1) (c/Green 2) (c/Blue 3))))"
                                        ], "(42 1)", None, tgts, qemu),
                                        lambda: al_or(
                                            xal_st_xif_build_on(comp, "r16 duplicate module across units rejected", [
                                                "(module m (export f) (def f () 1))",
                                                "(module m (export g) (def g () 2))",
                                                "(def main () (+ (m/f) (m/g)))"
                                            ], "duplicate module m", True, tgts, qemu),
                                            lambda: al_or(
                                                xal_st_xif_build_on(comp, "r16 module private struct ctor/accessor blocked", [
                                                    "(module m0 (export pub-fn) (struct Secret (x i64)) (def pub-fn () (secret-x (make-secret 42))))",
                                                    "(def main () (m0/secret-x (m0/make-secret 99)))"
                                                ], "Unbound variable", True, tgts, qemu),
                                                lambda: al_or(
                                                    xal_st_xif_build_on(comp, "r16 module private opaque struct pass-through ok", [
                                                        "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                        "(import m0) (def main () (read-op (mk-op 42)))"
                                                    ], "42", None, tgts, qemu),
                                                    lambda: al_or(
                                                        xal_st_xif_build_on(comp, "r16 module private opaque struct external match blocked", [
                                                            "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                            "(def main () (match (m0/mk-op 42) ((m0/Secret x) x) (_ -1)))"
                                                        ], "unknown pattern head", True, tgts, qemu),
                                                        lambda: al_or(
                                                            xal_st_xif_build_on(comp, "r18 colliding private module ADT vs public ADT (private first, hash 46197)", [priv_u0, nire_u1, cls_u2], "(other other nil nil)", None, tgts, qemu),
                                                            lambda: al_or(
                                                                xal_st_xif_build_on(comp, "r18 colliding private module ADT vs public ADT (public first, private pinned)", [nire_u1, priv_u0, cls_u2], "(other other nil nil)", None, tgts, qemu),
                                                                lambda: al_or(
                                                                    xal_st_xif_build_on(comp, "r18 colliding private module ADT vs public ADT (differing variant arities)", [priv_u0_ar, nire_u1, cls_u2], "(other other nil nil)", None, tgts, qemu),
                                                                    lambda: xal_st_xif_build_on(comp, "r16 concrete effect fn param + alias + funcall/apply", [
                                                                        "(type IoFn (fn (i64) i64 !io))",
                                                                        "(def run-io ((f IoFn) (x i64)) -> i64 !io (funcall f x))\n           (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x))",
                                                                        "(def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1))",
                                                                        "(def main () -> (list i64) !io (list (run-io bump-io 41) (funcall apply1 bump-io 41) (apply apply1 bump-io (list 41)) (funcall run-io bump-io 41)))"
                                                                    ], "(42 42 42 42)", None, tgts, qemu)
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

# Exercise real linker argv and require a fresh compile or cache hit in exactly the requested verification mode.
# local
# !caps: !exec
def xal_st_verify_ir_modes(argv: XalStrlist, modes: list[bool], misses: list[int]) -> str | None:
    if (modes is None):
        return None
    else:
        verified = head(modes)
        r = sys_exec((append(argv, ["--verify-ir"]) if al_truthy(verified) else argv), "")
        want = ("\"user_misses\": " + str(head(misses)) + ",")
        if (al_num_eq(head(r), 0) and (string_find(head(tail(r)), want, 0) >= 0)):
            return xal_st_verify_ir_modes(argv, tail(modes), tail(misses))
        else:
            return ("XAO --verify-ir cache mode=" + str(verified) + ": expected " + want + "\n" + head(tail(r)) + nth(2, r))

# Check cold and warm cache isolation, including a first-class function from another unit, on both ISAs.
# local
# !caps: (!io !fs !exec !try)
def xal_st_verify_ir(comp: str) -> str | None:
    td, err = xal_mktemp_dir("xa_verify_ir")
    if al_truthy(err):
        return err
    else:
        man = xal_path_join(td, "test.manifest")
        paths = xal_st_xif_write_units(td, [
            ("(def bump ((x i64)) -> i64 (+ x 1)) (def through (f) f)" + "(def read-len ((v (&vec i64))) -> i64 !io (print (len v)) (len v))"),
            ("(def main () (let ((f (through bump))) (funcall f 41)))" + "(def borrow-demo () -> i64 !io (let (((v (!vec i64)) (vec 1 2 3))) (read-len v)))")
        ], 0, None)
        _w = bytes_write_file(bytes_concat(paths), man, 384)
        argv = [
            head(sys_argv()),
            "--manifest",
            man,
            "--compiler",
            comp,
            "--json",
            "--out-elf",
            xal_path_join(td, "out.elf"),
            "--cache-dir",
            xal_path_join(td, "cache")
        ]
        modes = [None, True, True, None]
        misses = [2, 2, 0, 0]
        problem = al_or(
            xal_st_verify_ir_modes(argv, modes, misses),
            lambda: xal_st_verify_ir_modes(append(argv, ["--target", "aarch64-linux"]), modes, misses)
        )
        xal_rm_temp_dir(td)
        return problem

# Run reader parity, XAO1 escaping, cache/alias security, AArch64, and end-to-end ELF64 linker self-tests.
# !caps: (!io !fs !exec !actors !try)
def xal_run_self_test_all(comp: str):
    rerr = al_or(
        xal_st_reader_parity(),
        lambda: al_or(
            xal_st_name_escape(),
            lambda: al_or(
                xal_st_cache_checks(),
                lambda: al_or(
                    xal_st_a64_tests(),
                    lambda: al_or(
                        xal_st_dbg_parity(),
                        lambda: al_or(
                            xal_st_cgroup_workers(),
                            lambda: al_or(xal_st_comp_err_order(), lambda: xal_st_cli_hardening())
                        )
                    )
                )
            )
        )
    )
    if (xal_rc_corpus_path() is None):
        print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)")
    print((("[PASS] " if (rerr is None) else "[FAIL] ") + "linker reader parity (|...| strings comments vs compiler reader) + XAO1 name escaping + cache identity/reaping + AArch64 XAO7/BTBL/relocs/veneers" + ("" if (rerr is None) else (": " + rerr))))
    ierr = (rerr if al_truthy(rerr) else (("Compiler not found: " + comp) if ((not al_equal(comp, "")) and (xal_stat_quiet(comp) is None)) else ((
        lambda c:
            (
                lambda err:
                    (
                        err
                        if al_truthy(err)
                        else (
                            lambda _p_2:
                                (
                                    lambda qemu:
                                        (
                                            lambda aerr:
                                                (
                                                    aerr
                                                    if al_truthy(aerr)
                                                    else (
                                                        lambda _p2:
                                                            (
                                                                lambda r16err:
                                                                    (r16err if al_truthy(r16err) else ((print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR run, aarch64-linux built)"), print("[SKIP] XIF/XAO cross-unit imports/privacy/effects/T14 templates (aarch64-linux run): qemu-aarch64 not found"), None)[-1] if al_equal(qemu, "") else (print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR + aarch64-linux)"), None)[-1]))
                                                            )(al_or(
                                                                    xal_st_r16_xao_checks(c, qemu),
                                                                    lambda: al_or(xal_st_xif_t14_cross_unit(c, qemu), lambda: xal_st_t18c_xif(c))
                                                                ))
                                                    )((
                                                            (print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR run, aarch64-linux built)"), print("[SKIP] XIF whole-program ADT tag bases (aarch64-linux run): qemu-aarch64 not found"))[-1]
                                                            if al_equal(qemu, "")
                                                            else print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR + aarch64-linux)")
                                                        ))
                                                )
                                        )(xal_st_xif_adt_bases(c, qemu))
                                )(xal_st_find_qemu())
                        )(print("[PASS] Verified XAO cache isolation (both targets); XIF field resolution, aliases, names, cross-unit values and traits (x86-64 AIR)"))
                    )
            )(al_or(
                    xal_st_verify_ir(c),
                    lambda: al_or(xal_st_xif_resolution(c), lambda: xal_st_xif_t9c_cross_unit(c))
                ))
    )(("build/alien-compiler" if al_equal(comp, "") else comp)) if ((not al_equal(comp, "")) or al_truthy(xal_stat_quiet("build/alien-compiler"))) else (print("[SKIP] XIF integration: build/alien-compiler not found; pass --compiler"), None)[-1])))
    if al_truthy(ierr):
        return (None, ierr)
    else:
        return xal_run_self_test()

