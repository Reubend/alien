# [Alien pure view (python) | 152 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Build 2-space indentation strings in 8-space chunks for C++20 nesting depths beyond the fast-path cache.
def xar_cpp_spaces_loop(n, acc):
    if (n <= 0):
        return bytes_concat(acc)
    elif (n >= 4):
        return xar_cpp_spaces_loop(al_wrap((n - 4)), cons("        ", acc))
    else:
        return xar_cpp_spaces_loop(al_wrap((n - 1)), cons("  ", acc))

# Return 2-space indentation for a C++20 nesting level, fast-pathing depths 0..8 and capping at 256 levels.
def xar_cpp_indent(lvl):
    clvl = (256 if (lvl > 256) else lvl)
    __xar_case_k = clvl
    if al_equal(__xar_case_k, 0):
        return ""
    elif al_equal(__xar_case_k, 1):
        return "  "
    elif al_equal(__xar_case_k, 2):
        return "    "
    elif al_equal(__xar_case_k, 3):
        return "      "
    elif al_equal(__xar_case_k, 4):
        return "        "
    elif al_equal(__xar_case_k, 5):
        return "          "
    elif al_equal(__xar_case_k, 6):
        return "            "
    elif al_equal(__xar_case_k, 7):
        return "              "
    elif al_equal(__xar_case_k, 8):
        return "                "
    else:
        return xar_cpp_spaces_loop(clvl, None)

# Format a byte as a 3-digit C++ octal escape `\NNN` (immune to greedy hex-escape continuation).
def xar_cpp_oct_byte(cc):
    return ("\\" + bytes_byte(al_wrap((48 + ((cc >> 6) & 7)))) + bytes_byte(al_wrap((48 + ((cc >> 3) & 7)))) + bytes_byte(al_wrap((48 + (cc & 7)))))

# Check whether byte sequence at `i` in `s` is a UTF-8 bidirectional control character (`-Wbidi-chars`).
def xar_cpp_bidi_len(s, i, n):
    c0 = al_at(s, i)
    if (al_num_eq(c0, 216) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 156)):
        return 2
    elif (al_num_eq(c0, 226) and (al_wrap((i + 2)) < n)):
        c1 = al_at(s, al_wrap((i + 1)))
        c2 = al_at(s, al_wrap((i + 2)))
        if (al_num_eq(c1, 128) and
            (al_num_eq(c2, 142) or al_num_eq(c2, 143) or ((c2 >= 170) and (c2 <= 174)))):
            return 3
        elif (al_num_eq(c1, 129) and (c2 >= 166) and (c2 <= 169)):
            return 3
        else:
            return 0
    else:
        return 0

# Format `k` consecutive raw bytes starting at `i` as 3-digit C++ octal escapes (used for UTF-8 bidi chars).
def xar_cpp_oct_span(s, i, k, acc):
    if (k <= 0):
        return bytes_concat(reverse(acc))
    else:
        return xar_cpp_oct_span(s, al_wrap((i + 1)), al_wrap((k - 1)), cons(xar_cpp_oct_byte(al_at(s, i)), acc))

# Tail-recursively escape a byte string into a lossless C++20 double-quoted literal, escaping `??` and bidi chars and tracking embedded NUL bytes.
def xar_cpp_escape_str_loop(s, i, n, seg, acc, has_nul):
    if (i >= n):
        acc2 = xar_cge_flush(s, seg, i, acc)
        lit = bytes_concat(cons("\"", reverse(cons("\"", acc2))))
        if al_truthy(has_nul):
            return ("std::string(" + lit + ", " + str(n) + ")")
        else:
            return lit
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
                return xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_cpp_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)), (has_nul if al_truthy(has_nul) else al_bool(al_num_eq(cc, 0))))
            elif (al_num_eq(cc, 63) and (i > 0) and al_num_eq(al_at(s, al_wrap((i - 1))), 63)):
                return xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("\\?", xar_cge_flush(s, seg, i, acc)), has_nul)
            else:
                return xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc, has_nul)
        else:
            bk = xar_cpp_bidi_len(s, i, n)
            if (bk > 0):
                return xar_cpp_escape_str_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons(xar_cpp_oct_span(s, i, bk, None), xar_cge_flush(s, seg, i, acc)), has_nul)
            else:
                k = xar_utf8_seq_len(s, i, n)
                if (k > 0):
                    return xar_cpp_escape_str_loop(s, al_wrap((i + k)), n, seg, acc, has_nul)
                else:
                    return xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_cpp_oct_byte(cc), xar_cge_flush(s, seg, i, acc)), has_nul)

# Wrap a byte string in a lossless C++20 string literal (`std::string("...", len)` when NUL is present).
def xar_cpp_escape_str(s):
    return xar_cpp_escape_str_loop(s, 0, al_len(s), 0, None, None)

# Test whether `s` ends with `\` optionally followed by horizontal spaces/tabs (C++20 Phase-2 line splice trigger).
def xar_cpp_ends_with_bs_p(s, i):
    if (i < 0):
        return None
    elif al_truthy((
        lambda c:
            (
                al_bool(al_num_eq(c, 32)) or
                (al_bool(al_num_eq(c, 9)) or (al_bool(al_num_eq(c, 11)) or al_bool(al_num_eq(c, 12))))
            )
    )(al_at(s, i))):
        return xar_cpp_ends_with_bs_p(s, al_wrap((i - 1)))
    else:
        return al_bool(al_num_eq(al_at(s, i), 92))

# Sanitize C++20 comment text: strip line breaks/NUL/bad UTF-8/bidi chars, break `??` trigraphs and block delimiters.
def xar_cpp_sanitize_comment_loop(s, i, n, seg, is_block, acc):
    if (i >= n):
        out = (
            s
            if ((acc is None) and al_num_eq(seg, 0))
            else bytes_concat(reverse(xar_cge_flush(s, seg, i, acc)))
        )
        if ((not al_truthy(is_block)) and
            al_truthy(xar_cpp_ends_with_bs_p(out, al_wrap((al_len(out) - 1))))):
            return (out + " //")
        else:
            return out
    else:
        cc = al_at(s, i)
        if al_num_eq(cc, 0):
            return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", xar_cge_flush(s, seg, i, acc)))
        elif (al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", xar_cge_flush(s, seg, i, acc)))
        elif (al_num_eq(cc, 63) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 63)):
            return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("? ", xar_cge_flush(s, seg, i, acc)))
        elif (al_truthy(is_block) and
            (al_wrap((i + 1)) < n) and
            al_truthy((
                lambda d:
                    (
                        (al_bool(al_num_eq(cc, 42)) and al_bool(al_num_eq(d, 47))) or
                        (al_bool(al_num_eq(cc, 47)) and al_bool(al_num_eq(d, 42)))
                    )
            )(al_at(s, al_wrap((i + 1)))))):
            return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", xar_cge_flush(s, seg, al_wrap((i + 1)), acc)))
        elif (al_num_eq(cc, 226) and
            (al_wrap((i + 2)) < n) and
            al_num_eq(al_at(s, al_wrap((i + 1))), 128) and
            (al_num_eq(al_at(s, al_wrap((i + 2))), 168) or al_num_eq(al_at(s, al_wrap((i + 2))), 169))):
            return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), is_block, cons(" ", xar_cge_flush(s, seg, i, acc)))
        elif (cc >= 128):
            bk = xar_cpp_bidi_len(s, i, n)
            if (bk > 0):
                return xar_cpp_sanitize_comment_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), is_block, cons("?", xar_cge_flush(s, seg, i, acc)))
            else:
                k = xar_utf8_seq_len(s, i, n)
                if (k > 0):
                    return xar_cpp_sanitize_comment_loop(s, al_wrap((i + k)), n, seg, is_block, acc)
                else:
                    return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", xar_cge_flush(s, seg, i, acc)))
        else:
            return xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, seg, is_block, acc)

# Make arbitrary text safe inside a C++20 single-line or block comment, preventing Phase-2 `\` line splicing and `-Werror` warnings.
def xar_cpp_sanitize_comment(s, is_block):
    return xar_cpp_sanitize_comment_loop(s, 0, al_len(s), 0, is_block, None)

# Format sanitized docblock lines with `/// ` prefixes for C++20 while neutralizing trailing `\` splices, trigraphs, and bidi chars.
def xar_cpp_render_doc_prefix_loop(lines, acc):
    if (lines is None):
        return bytes_concat(reverse(acc))
    else:
        clean = xar_cpp_sanitize_comment(head(lines), None)
        ln = ("///\n" if al_truthy(xar_doc_blank_line_p(clean)) else ("/// " + clean + "\n"))
        return xar_cpp_render_doc_prefix_loop(tail(lines), cons(ln, acc))

# Look up and render the scanned C++20 `///` docblock for an indexed declaration when present.
def xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx):
    if ((docmap is None) or al_num_eq(al_len(doc_pfx), 0) or (not al_truthy(xar_docblock_form_p(f)))):
        return ""
    else:
        lines = docmap.get((doc_pfx + str(idx)))
        if (lines is None):
            return ""
        else:
            return xar_cpp_render_doc_prefix_loop(lines, None)

# Format a C++20 `--annotate` line comment safely neutralized against Phase-2 `\` line splicing and `-Werror` warnings.
def xar_cpp_annotate_line(form):
    if al_truthy(xar_t11_synth_def_p(form)):
        return ""
    else:
        raw = format_sexp(xar_t11_src_view(form))
        cmp = xar_compact_str_loop(raw, 0, al_len(raw), 0, None, None)
        return ("// Alien: " + xar_cpp_sanitize_comment(cmp, None) + "\n")

# Replace raw NUL and invalid UTF-8 bytes outside string literals with `?` so g++ accepts all comments cleanly.
def xar_cpp_fix_utf8(s):
    return xar_go_fix_utf8(s)

# Return the set of C++20 reserved keywords, alternative operator tokens, prelude/std names, and standard C macros that identifiers must avoid.
def xar_cpp_kw_map() -> dict[Any, Any]:
    return xar_list_to_set(
        [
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
            "final",
            "float",
            "for",
            "friend",
            "goto",
            "if",
            "import",
            "inline",
            "int",
            "long",
            "module",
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
            "override",
            "private",
            "protected",
            "public",
            "register",
            "reinterpret_cast",
            "requires",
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
            "main",
            "std",
            "AlVal",
            "AlSym",
            "AlPid",
            "AlPair",
            "AlMap",
            "AlBox",
            "errno",
            "NULL",
            "EOF",
            "stdin",
            "stdout",
            "stderr",
            "INT8_MIN",
            "INT8_MAX",
            "UINT8_MAX",
            "INT16_MIN",
            "INT16_MAX",
            "UINT16_MAX",
            "INT32_MIN",
            "INT32_MAX",
            "UINT32_MAX",
            "INT64_MIN",
            "INT64_MAX",
            "UINT64_MAX",
            "INT64_C",
            "UINT64_C",
            "SIZE_MAX",
            "PTRDIFF_MIN",
            "PTRDIFF_MAX",
            "INTPTR_MIN",
            "INTPTR_MAX",
            "UINTPTR_MAX",
            "NAN",
            "INFINITY",
            "HUGE_VAL",
            "linux",
            "unix",
            "major",
            "minor",
            "assert",
            "offsetof",
            "exp"
        ]
    )

# List all `al_*` and `sexp` C++20 runtime helper functions emitted selectively on demand.
def xar_cpp_helper_names() -> XarStrlist:
    return [
        "sexp",
        "al_sym",
        "al_list",
        "al_is_null",
        "al_list_empty",
        "al_truthy",
        "al_and",
        "al_or",
        "al_if",
        "al_first_val",
        "al_unbox",
        "al_div",
        "al_mod",
        "al_shl",
        "al_shr",
        "al_f64_fma",
        "al_f32_fma",
        "al_f64_floor",
        "al_f64_ceil",
        "al_f64_trunc",
        "al_f16_widen",
        "al_f16_narrow",
        "al_fx_add",
        "al_fx_sub",
        "al_fx_mul",
        "al_fx_div",
        "al_fx_neg",
        "al_neg",
        "al_eq",
        "al_equal",
        "al_cons",
        "al_head",
        "al_tail",
        "al_list_head_or",
        "al_is_pair",
        "al_is_vec",
        "al_is_sym",
        "al_is_str",
        "al_is_int",
        "al_is_f64",
        "al_is_map",
        "al_is_list",
        "al_is_future",
        "al_is_pid",
        "al_is_fn",
        "al_at",
        "al_at_c",
        "al_nth",
        "al_vec_ref",
        "al_vec_get_or",
        "al_vec_from_list",
        "al_vec_sum",
        "al_i64_vec_from_list",
        "al_f64_vec_from_list",
        "al_f32_vec_from_list",
        "al_i32_vec_from_list",
        "al_u8_vec_from_list",
        "al_vec_set",
        "al_vec_push",
        "al_vec_dot",
        "al_vec_make",
        "al_i32_vec_make",
        "al_i64_vec_make",
        "al_f64_vec_make",
        "al_f32_vec_make",
        "al_u8_vec_make",
        "al_u8_vec_find",
        "al_append",
        "al_member",
        "al_assoc",
        "al_len",
        "al_sub",
        "al_int",
        "al_f64",
        "al_str",
        "al_cat",
        "al_get",
        "al_map_get_or",
        "al_map_fold",
        "al_put",
        "al_has",
        "al_del",
        "al_map_keys",
        "al_map_vals",
        "al_apply",
        "al_assert",
        "al_error",
        "al_big_int",
        "al_nan",
        "al_inf",
        "al_catch_return",
        "al_return_val",
        "al_future",
        "al_force",
        "al_recv",
        "al_recv_timeout",
        "al_quasiquote",
        "al_unquote",
        "al_unquote_splice",
        "al_values",
        "al_reverse",
        "al_format_sexp",
        "al_string_join",
        "al_string_downcase",
        "al_string_find",
        "al_string_eq_at",
        "al_string_ref",
        "al_print",
        "al_get_if",
        "al_is",
        "al_narrow",
        "al_sha256",
        "al_hmac_sha256",
        "al_bytes_concat",
        "al_bytes_byte",
        "al_bytes_find_byte",
        "al_bytes_skip_ws",
        "al_bytes_scan_atom",
        "al_bytes_u32_at",
        "al_bytes_u32",
        "al_bytes_u64",
        "al_bytes_u16",
        "al_bytes_i64",
        "al_bytes_write_file",
        "al_bytes_read_file",
        "al_try",
        "al_parse_lisp",
        "al_try_parse_lisp",
        "al_read_file",
        "al_write_file",
        "al_write_stdout",
        "al_write_stderr",
        "al_print_err",
        "al_sys_exec",
        "al_sys_time_ns",
        "al_sys_wall_seconds",
        "al_sys_stat",
        "al_sys_argv",
        "al_sys_env",
        "al_sys_mkdir",
        "al_sys_unlink",
        "al_sys_rmdir",
        "al_sys_exit",
        "al_sys_getpid",
        "al_sys_sleep_ms",
        "al_self",
        "al_make_pid",
        "al_spawn",
        "al_send",
        "al_monitor",
        "al_node_listen",
        "al_node_connect",
        "al_node_send",
        "al_pmap",
        "al_pfold",
        "al_abs",
        "al_min",
        "al_max",
        "al_sqrt",
        "al_floor",
        "al_ceil",
        "al_round",
        "al_jit_call"
    ]

# Return C++20 standard types, prelude types, and runtime helper names that user definitions must not shadow.
def xar_cpp_internal_names() -> XarStrset:
    return xar_list_to_set(
        xar_append_fast(
            [
                "AlVal",
                "AlSym",
                "AlPid",
                "AlPair",
                "AlMap",
                "AlBox",
                "std",
                "main",
                "int8_t",
                "int16_t",
                "int32_t",
                "int64_t",
                "uint8_t",
                "uint16_t",
                "uint32_t",
                "uint64_t",
                "size_t",
                "ptrdiff_t",
                "nullptr_t"
            ],
            xar_cpp_helper_names()
        )
    )

# Eliminate reserved `__` double-underscore sequences inside a C++20 identifier candidate (`[lex.name]`).
def xar_cpp_no_dunder_loop(s, i, n, seg, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse(xar_cge_flush(s, seg, i, acc)))
    elif (al_num_eq(al_at(s, i), 95) and
        (al_wrap((i + 1)) < n) and
        al_num_eq(al_at(s, al_wrap((i + 1))), 95)):
        return xar_cpp_no_dunder_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("_x", xar_cge_flush(s, seg, i, acc)))
    else:
        return xar_cpp_no_dunder_loop(s, al_wrap((i + 1)), n, seg, acc)

# Ensure a C++ identifier is non-empty, avoids reserved `__` / `_[A-Z]` / leading digits, and avoids C++ keywords and C macros.
def xar_cpp_fix_head(s, kw):
    s0 = ("v_" if (al_num_eq(al_len(s), 0) or al_truthy(xar_cpp_all_under_p(s, 0, al_len(s)))) else s)
    s1 = (xar_cpp_no_dunder_loop(s0, 0, al_len(s0), 0, None) if (string_find(s0, "__", 0) >= 0) else s0)
    c0 = al_at(s1, 0)
    s2 = (("v_" + s1) if ((c0 >= 48) and (c0 <= 57)) else (("v" + s1) if (al_num_eq(c0, 95) and
        (al_len(s1) > 1) and
        al_truthy((lambda c1: (al_bool((c1 >= 65)) and al_bool((c1 <= 90))))(al_at(s1, 1)))) else s1))
    if (s2 in kw):
        return (s2 + "_")
    else:
        return s2

# Compute the base snake_case C++ identifier for a raw symbol, preserving qualified `mod/member` as `mod::member`.
def xar_cpp_sanitize_ident_base(raw, kw):
    if al_equal(raw, "_"):
        return "_"
    else:
        n = al_len(raw)
        sl = (
            -1
            if (al_equal(raw, "/") or
                al_equal(raw, "fx/") or
                al_equal(raw, "f64/") or
                al_equal(raw, "/=") or
                (bytes_find_byte(raw, 0, 47) < 0))
            else xar_last_slash_loop(raw, 0, n, -1)
        )
        if ((sl > 0) and
            (al_wrap((sl + 1)) < n) and
            al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
            pfx = al_sub(raw, 0, sl)
            mem = al_sub(raw, al_wrap((sl + 1)), n)
            return (xar_cpp_fmt_mod_path(pfx, kw) + "::" + xar_cpp_sanitize_ident(mem, kw))
        else:
            return xar_cpp_fix_head(xar_san_loop(raw, 0, n, 0, None, None, None), kw)

# Look up the scanned original PascalCase declaration name for `raw` in `curmod` (preserving `IntList`, `GirKernel`, etc.).
def xar_cpp_decl_pascal(raw, curmod, stbl, kw):
    low = string_downcase(raw)
    qkey = (low if (curmod is None) else (curmod + "/" + low))
    hit = (None if (stbl is None) else stbl.get(("__pascal_" + qkey)))
    hit2 = (stbl.get(("__pascal_" + low)) if ((hit is None) and (not (stbl is None))) else hit)
    base = (hit2 if stringp(hit2) else xar_pascal_loop(raw, 0, al_len(raw), True, None))
    return xar_cpp_fix_head(base, kw)

# Collect user-defined function, macro, and `defvar` names across top-level and module forms to guard C++ prelude names.
def xar_cpp_user_defs_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        f = head(stk)
        rest = tail(stk)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_cpp_user_defs_loop(rest, acc)
        elif ((al_eq(head(f), sym("def")) or
                al_eq(head(f), sym("defun")) or
                al_eq(head(f), sym("def-")) or
                al_eq(head(f), sym("defun-local"))) and
            pairp(tail(f)) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))):
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            return xar_cpp_user_defs_loop(rest, map_put(acc, fraw, True))
        elif ((al_eq(head(f), sym("defmacro")) or al_eq(head(f), sym("defvar"))) and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xar_cpp_user_defs_loop(rest, map_put(acc, str(head(tail(f))), True))
        elif (al_eq(head(f), sym("module")) and pairp(tail(f))):
            return xar_cpp_user_defs_loop(xar_append_fast(tail(tail(f)), rest), acc)
        else:
            return xar_cpp_user_defs_loop(rest, acc)

# Mark slash-bearing top-level `def`/`defmacro`/`defvar` declarations with `tl:` so they never split as `mod::member`.
def xar_cpp_top_slash_defs_loop(forms, stbl, kw):
    if (forms is None):
        return kw
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)) and pairp(tail(f)))):
            return xar_cpp_top_slash_defs_loop(rem, stbl, kw)
        elif ((al_eq(head(f), sym("def")) or
                al_eq(head(f), sym("defun")) or
                al_eq(head(f), sym("def-")) or
                al_eq(head(f), sym("defun-local"))) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))):
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            return xar_cpp_top_slash_defs_loop(rem, stbl, (xar_top_slash_mark_one(fraw, stbl, kw) if (bytes_find_byte(fraw, 0, 47) >= 0) else kw))
        elif ((al_eq(head(f), sym("defmacro")) or al_eq(head(f), sym("defvar"))) and symbolp(head(tail(f)))):
            raw = str(head(tail(f)))
            return xar_cpp_top_slash_defs_loop(rem, stbl, (xar_top_slash_mark_one(raw, stbl, kw) if (bytes_find_byte(raw, 0, 47) >= 0) else kw))
        else:
            return xar_cpp_top_slash_defs_loop(rem, stbl, kw)

# Build the per-program C++20 keyword, `tl:` slash-def, `scache`, and injective mangling table.
def xar_cpp_build_mangle(forms, stbl):
    kw00 = map_put(xar_cpp_kw_map(), "qm-on", True)
    kw01 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, {})))
    kw0 = xar_cpp_top_slash_defs_loop(forms, stbl, kw01)
    names0 = xar_collect_syms(forms, None, {}, None)
    names = xar_append_fast(names0, xar_synth_ctor_names(forms, xar_name_set(names0, {}), None))
    udefs = xar_cpp_user_defs_loop(forms, {})
    inames = xar_cpp_internal_names()
    res0 = map_put(xar_list_to_set(xar_cpp_helper_names()), "_", True)
    taken0 = xar_mark_internal(map_keys(inames), res0)
    kw1 = xar_mangle_marks_pfx(map_keys(inames), "int: ", kw0)
    bases, bmap = xar_cpp_mangle_bases_and_map(names, kw0, {}, {})
    taken, ov, scache = xar_cpp_mangle_assign2(names, kw0, bases, bmap, taken0, {}, {}, udefs)
    return map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw1, ov)), sym("scache"), scache)

# Format a top-level function name for C++20 (`main` is already reserved to `main_` via `xar-cpp-kw-map`).
def xar_cpp_fn_name_for(raw, _curmod, kw):
    return xar_cpp_sanitize_ident(raw, kw)

# Resolve a type or ADT variant name to its C++20 PascalCase identifier, qualifying cross-namespace inline modules with `::`.
def xar_cpp_lookup_pascal(raw, env, stbl, kw):
    cm = (None if (env is None) else xar_env_curmod(env))
    tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
    if (not (tmod is None)):
        qlow = (tmod + "/" + string_downcase(mem))
        hit = (None if (stbl is None) else stbl.get(("__pascal_" + qlow)))
        mbase = xar_cpp_fix_head((xar_pascal_loop(mem, 0, al_len(mem), True, None) if (hit is None) else hit), kw)
        if (al_equal(cm, tmod) and (not al_truthy(stbl.get("__cpp_erasure")))):
            return mbase
        else:
            return (xar_cpp_fmt_mod_path(tmod, kw) + "::" + mbase)
    else:
        n = al_len(raw)
        sl = (
            -1
            if (al_equal(raw, "/") or
                al_equal(raw, "fx/") or
                al_equal(raw, "f64/") or
                al_equal(raw, "/=") or
                (bytes_find_byte(raw, 0, 47) < 0))
            else xar_last_slash_loop(raw, 0, n, -1)
        )
        if ((sl > 0) and
            (al_wrap((sl + 1)) < n) and
            al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
            pfx = al_sub(raw, 0, sl)
            mem_2 = al_sub(raw, al_wrap((sl + 1)), n)
            low = string_downcase(raw)
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + low)))
            mbase = (xar_pascal_loop(mem_2, 0, al_len(mem_2), True, None) if (hit is None) else hit)
            return (xar_cpp_fmt_mod_path(pfx, kw) + "::" + xar_cpp_fix_head(mbase, kw))
        else:
            low = string_downcase(raw)
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + low)))
            base = (xar_pascal_loop(raw, 0, al_len(raw), True, None) if (hit is None) else hit)
            return xar_cpp_fix_head(base, kw)

# Resolve a symbol reference in C++20 by checking local bindings, inline namespaces (`mod::fn`), and injective mangling.
def xar_cpp_env_lookup(raw, env, stbl):
    hit = xar_env_rmap(env).get(raw)
    if al_truthy(hit):
        return hit
    else:
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        if ((bytes_find_byte(raw, 0, 47) < 0) and
            al_truthy((
                lambda uq:
                    (al_bool((uq is None)) or al_bool((not (string_downcase(raw) in uq))))
            )(xar_env_unqual(env)))):
            return xar_cpp_sanitize_ident(raw, kw)
        else:
            tmod, mem = xar_resolve_mod_sym(raw, None, env, stbl)
            if (not (tmod is None)):
                mfn = xar_cpp_sanitize_ident(mem, kw)
                if ((not (cm is None)) and al_equal(cm, tmod)):
                    return mfn
                else:
                    return (xar_cpp_fmt_mod_path(tmod, kw) + "::" + mfn)
            else:
                return xar_cpp_sanitize_ident(raw, kw)

# Pre-register top-level or module function names in the C++20 used-identifier set before rendering bodies.
def xar_cpp_collect_top_defs(forms, kw, curmod, used):
    if (forms is None):
        return used
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (xar_proper_list_len(f) >= 3) and
            (((al_eq(head(f), sym("defun")) or
                        al_eq(head(f), sym("defun-local")) or
                        al_eq(head(f), sym("def")) or
                        al_eq(head(f), sym("def-"))) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_eq(head(f), sym("defmacro")) and symbolp(head(tail(f)))))):
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            return xar_cpp_collect_top_defs(rem, kw, curmod, map_put(used, xar_cpp_fn_name_for(fraw, curmod, kw), True))
        else:
            return xar_cpp_collect_top_defs(rem, kw, curmod, used)

# Populate the C++20 lexical rename map with top-level/module function and macro bindings.
def xar_cpp_seed_def_names(forms, rmap, kw, curmod):
    if (forms is None):
        return rmap
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (xar_proper_list_len(f) >= 3) and
            (((al_eq(head(f), sym("def")) or
                        al_eq(head(f), sym("defun")) or
                        al_eq(head(f), sym("def-")) or
                        al_eq(head(f), sym("defun-local"))) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_eq(head(f), sym("defmacro")) and symbolp(head(tail(f)))))):
            _fsym, raw, _tps = xar_split_fn_hdr(head(tail(f)))
            return xar_cpp_seed_def_names(tail(forms), map_put(rmap, raw, xar_cpp_fn_name_for(raw, curmod, kw)), kw, curmod)
        else:
            return xar_cpp_seed_def_names(tail(forms), rmap, kw, curmod)

# Seed a C++20 scope environment with top-level or namespace definition names and used-identifier reservations.
def xar_cpp_env_seed_top_defs(forms, env):
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    u1 = xar_cpp_collect_top_defs(forms, kw, cm, xar_env_used(env))
    rm = xar_cpp_seed_def_names(forms, xar_env_rmap(env), kw, cm)
    return [rm, u1, kw, cm, xar_env_aliases(env), xar_env_unqual(env)]

# Pick a collision-free C++20 template parameter name, preferring `<Base>T` (e.g. `OkT`, `ErrT`) before numeric suffixes.
def xar_cpp_tparam_fresh(base, taken):
    cand_t = (base + "T")
    if (not (cand_t in taken)):
        return cand_t
    else:
        return xar_tparam_fresh(base, 2, taken)

# Insert a list of string names into a `taken` set map.
def xar_cpp_add_str_set(xs, m):
    if (xs is None):
        return m
    else:
        return xar_cpp_add_str_set(tail(xs), map_put(m, head(xs), True))

# Disambiguate C++20 template type parameters against prelude types, scope type declarations, and declaring struct/variant names.
def xar_cpp_disambig_tparams_loop(tps, kw, taken, acc_vs, tpmap):
    if (tps is None):
        return (reverse(acc_vs), tpmap)
    else:
        tp = head(tps)
        base = xar_cpp_pascal_ident(tp, kw)
        chosen = (xar_cpp_tparam_fresh(base, taken) if (base in taken) else base)
        ntaken = map_put(taken, chosen, True)
        ntpmap = (tpmap if (tp in tpmap) else map_put(tpmap, tp, chosen))
        return xar_cpp_disambig_tparams_loop(tail(tps), kw, ntaken, cons(chosen, acc_vs), ntpmap)

# Convert C++20 generic header parameters into distinct `typename` names that never shadow declared structs, ADTs, or variants.
def xar_cpp_disambig_tparams(tps, kw, env, stbl, extra_names):
    vtps, _evs = xar_partition_tparams(tps)
    if (vtps is None):
        return (None, None)
    else:
        cm = (None if (env is None) else xar_env_curmod(env))
        top_ts = (None if (stbl is None) else stbl.get("__cpp_decl_types_top"))
        mod_ts = (None if ((stbl is None) or (cm is None)) else stbl.get(("__cpp_decl_types_" + cm)))
        t0 = ({} if (top_ts is None) else top_ts)
        t1 = (t0 if (mod_ts is None) else xar_merge_map(t0, mod_ts))
        t2 = xar_cpp_add_str_set(["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox", "Std"], t1)
        taken = xar_cpp_add_str_set(extra_names, t2)
        return xar_cpp_disambig_tparams_loop(vtps, kw, taken, None, {})

# Resolve explicitly qualified projection owners through module import aliases.
# local
def xar_cpp_projection_owner(ty, env, stbl):
    if (al_truthy(stbl) and pairp(ty) and symbolp(head(ty))):
        raw = string_downcase(str(head(ty)))
        home = xar_key_mod(raw)
        if al_truthy(home):
            aliases = (xar_env_aliases(env) if al_truthy(env) else None)
            return stbl.get(("__t15_assoc_" + (al_map_get_or(aliases, home, home) if al_truthy(aliases) else home) + "/" + xar_key_base(raw)))
        else:
            return xar_t15_projection_trait(ty, stbl)
    else:
        return None

# Spell a projection as a member of its owning trait specialization.
# local
def xar_cpp_render_projection(ty, owner, kw, env, stbl, tpset) -> str:
    tname = xar_cpp_trait_name_in(str(owner), env, stbl, kw)
    aname = xar_cpp_pascal_ident(xar_key_base(str(head(ty))), kw)
    targs = xar_strip_blk_cmts_list(xar_cpp_render_type_list(tail(ty), kw, env, stbl, tpset, None), None)
    return ("typename " + tname + "<" + string_join(targs, ", ") + ">::" + aname)

# Compare specialization arguments after resolving source aliases in the impl's scope.
def xar_cpp_erased_t15_impl_key(rec, owner: str, st) -> str:
    f = xar_impl_rec_form(rec)
    kw = xar_cpp_kw_map()
    env = xar_impl_rec_env(rec, [{}, {}, kw])
    inner = map_put(map_put(map_put(st, "scope", al_or(xar_impl_rec_mod(rec), lambda: "")), "imports", xar_env_to_mod_ctx(env)), "match-impl", True)
    stbl = map_put(map_put(st.get("renderer-stbl"), "__cpp_erasure", True), "__t11_int_name", "int64_t")
    vars = xar_t15_binding_set(xar_impl_cons(f))
    types = xar_map_list(xar_t15_impl_types(f), (lambda ty: xar_t15_resolve_type(ty, inner, 0)))
    return (owner + "/" + string_join(
        xar_strip_blk_cmts_list(xar_cpp_render_type_list(types, kw, env, stbl, vars, None), None),
        ","
    ))

# Compare unjoined constructor names to distinguish a label clash from shared generic heads.
# local
def xar_cpp_t15_label_heads(types):
    return xar_map_list(types, (lambda ty: string_downcase(str((head(ty) if pairp(ty) else ty)))))

# Reject different impl labels that collapse to the same shared witness name.
def xar_cpp_check_t15_labels(f, owner: str, st, seen):
    types = xar_t15_impl_types(f)
    key = ("witness/" + owner + "/" + xar_t15_witness_raw(owner, types))
    old = seen.get(key)
    if (al_truthy(old) and
        (not al_equal(xar_cpp_t15_label_heads(types), xar_cpp_t15_label_heads(xar_t15_impl_types(old))))):
        return xar_t15_erasure_error(f, old, owner, st)
    else:
        return map_put(seen, key, f)

# Translate an Alien gradual type into idiomatic C++20 type syntax (`int64_t`, `double`, `std::vector`, `std::optional`, `AlBox`, etc.).
def xar_cpp_render_type_tp(ty0, kw, env, stbl, tpset):
    ty = xar_canon_or_nil_ty(ty0)
    owner = xar_cpp_projection_owner(ty, env, stbl)
    eff_tp = xar_eff_tpset(tpset, stbl)
    box_set = (None if (stbl is None) else stbl.get("__cpp_box_types"))
    if al_truthy(xar_t12_sym_lit_p(ty)):
        return xar_t12_sym_union_alsym([xar_t12_sym_lit_name(ty)])
    elif al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env))):
        return xar_t12_refine_decorate(
            xar_cpp_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset),
            xar_t12_refine_note(ty),
            "cpp"
        )
    elif al_truthy(xar_t15_record_p(ty)):
        return xar_t15_render_record(ty, "cpp", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return xar_t18b_render_dyn_type(ty, "cpp", kw, env, stbl, eff_tp)
    elif al_truthy(owner):
        return xar_cpp_render_projection(ty, owner, kw, env, stbl, eff_tp)
    elif symbolp(ty):
        isb, nm = xar_strip_bang(string_downcase(str(ty)))
        raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
        if ((not (eff_tp is None)) and (nm in eff_tp)):
            hit = eff_tp.get(nm)
            if stringp(hit):
                return hit
            else:
                return xar_cpp_pascal_ident(nm, kw)
        elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return "int64_t"
        elif al_equal(nm, "int"):
            return xar_t11_int_name(stbl, "cpp")
        elif al_truthy(xar_str_eq2(nm, "num", "number")):
            return "AlVal"
        elif al_equal(nm, "i32"):
            return "int32_t"
        elif al_equal(nm, "u32"):
            return "uint32_t"
        elif al_equal(nm, "u64"):
            return "uint64_t"
        elif al_equal(nm, "u8"):
            return "uint8_t"
        elif al_truthy(xar_str_eq2(nm, "f64", "float")):
            return "double"
        elif al_equal(nm, "f32"):
            return "float"
        elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
            return "bool"
        elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
            return "std::string"
        elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return "AlSym"
        elif al_equal(nm, "f64-vec"):
            return "std::vector<double>"
        elif al_equal(nm, "i64-vec"):
            return "std::vector<int64_t>"
        elif al_equal(nm, "f32-vec"):
            return "std::vector<float>"
        elif al_equal(nm, "i32-vec"):
            return "std::vector<int32_t>"
        elif al_equal(nm, "u8-vec"):
            return "std::vector<uint8_t>"
        elif al_equal(nm, "pid"):
            return "AlPid<>"
        elif (al_equal(nm, "any") or al_equal(nm, "val") or al_equal(nm, "t")):
            return "AlVal"
        elif (al_equal(nm, "list") or al_equal(nm, "vec") or al_equal(nm, "vector") or al_equal(nm, "pvec")):
            return "std::vector<AlVal>"
        elif al_equal(nm, "map"):
            return "AlMap"
        elif al_equal(nm, "pair"):
            return "AlPair"
        elif al_equal(nm, "tuple"):
            return "std::vector<AlVal>"
        elif al_equal(nm, "future"):
            return "AlVal"
        else:
            res = xar_cpp_lookup_pascal(raw_sym, env, stbl, kw)
            if ((not (box_set is None)) and (nm in box_set)):
                return ("AlBox<" + res + ">")
            else:
                return res
    elif (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env))
        stbl_nobox = (stbl if (box_set is None) else map_put(stbl, "__cpp_box_types", None))
        if al_equal(hn, "?"):
            inner = (xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "AlVal")
            return ("std::optional<" + inner + ">")
        elif al_equal(hn, "tuple"):
            ts = xar_cpp_render_type_list(args, kw, env, stbl, tpset, None)
            if (ts is None):
                return "std::vector<AlVal>"
            else:
                return ("std::tuple<" + string_join(ts, ", ") + ">")
        elif al_equal(hn, "future"):
            return "AlVal"
        elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec")):
            elem = (xar_cpp_render_type_tp(head(args), kw, env, stbl_nobox, tpset) if pairp(args) else "AlVal")
            vlen = (-1 if al_equal(hn, "list") else xar_vec_tail_len(args))
            slen = xar_t12_len_ident(
                ("" if al_equal(hn, "list") else xar_t12_vec_tail_len_sym(args, stbl, eff_tp)),
                kw
            )
            if (al_len(slen) > 0):
                return ("std::vector<" + elem + ">" + xar_t12_len_cmt_s(slen))
            elif (vlen < 0):
                return ("std::vector<" + elem + ">")
            else:
                return ("std::vector<" + elem + ">" + xar_len_cmt(vlen))
        elif al_truthy(xar_prim_vec_head_p(hn)):
            vlen = xar_prim_vec_len(args)
            slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw)
            if (al_len(slen) > 0):
                return ("std::vector<" + xar_cpp_prim_vec_elem(hn) + ">" + xar_t12_len_cmt_s(slen))
            elif (vlen < 0):
                return xar_cpp_render_type_tp(head(ty), kw, env, stbl, tpset)
            else:
                return ("std::vector<" + xar_cpp_prim_vec_elem(hn) + ">" + xar_len_cmt(vlen))
        elif al_equal(hn, "map"):
            kt = (xar_cpp_render_type_tp(head(args), kw, env, stbl_nobox, tpset) if pairp(args) else "AlVal")
            vt = (
                xar_cpp_render_type_tp(head(tail(args)), kw, env, stbl_nobox, tpset)
                if (pairp(args) and pairp(tail(args)))
                else "AlVal"
            )
            return ("std::unordered_map<" + kt + ", " + vt + ">")
        elif al_equal(hn, "pair"):
            at = (xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "AlVal")
            bt = (
                xar_cpp_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
                if (pairp(args) and pairp(tail(args)))
                else "AlVal"
            )
            return ("std::pair<" + at + ", " + bt + ">")
        elif al_equal(hn, "values"):
            ts = xar_cpp_render_type_list(args, kw, env, stbl, tpset, None)
            if (ts is None):
                return "AlVal"
            elif (tail(ts) is None):
                return head(ts)
            else:
                return ("std::tuple<" + string_join(ts, ", ") + ">")
        elif al_truthy(xar_str_eq2(hn, "fn", "function")):
            ps = (
                xar_cpp_render_type_list(head(args), kw, env, stbl_nobox, tpset, None)
                if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
                else None
            )
            rt = (
                xar_cpp_render_ret_type_tp(head(tail(args)), kw, env, stbl_nobox, tpset)
                if (pairp(args) and pairp(tail(args)))
                else "AlVal"
            )
            return ("std::function<" + rt + "(" + string_join(ps, ", ") + ")>")
        elif al_equal(hn, "struct"):
            if (pairp(args) and (tail(args) is None)):
                return xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset)
            else:
                return "AlVal"
        elif al_equal(hn, "or"):
            sn = xar_t12_sym_union_names(xar_flatten_or_args(args))
            if (not (sn is None)):
                return xar_t12_sym_union_alsym(sn)
            else:
                ts = xar_dedup_strs(
                    xar_strip_blk_cmts_list(
                        xar_cpp_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                        None
                    )
                )
                if (ts is None):
                    return "AlVal"
                elif (tail(ts) is None):
                    return head(ts)
                else:
                    return ("AlVal /* " + string_join(ts, " | ") + " */")
        elif al_equal(hn, "pid"):
            if pairp(args):
                return ("AlPid<" + xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset) + ">")
            else:
                return "AlPid<>"
        else:
            cname = xar_cpp_lookup_pascal(str(head(ty)), env, stbl, kw)
            ts = xar_cpp_render_type_list(args, kw, env, stbl_nobox, eff_tp, None)
            res = (cname if (ts is None) else (cname + "<" + string_join(ts, ", ") + ">"))
            if ((not (box_set is None)) and (hn in box_set)):
                return ("AlBox<" + res + ">")
            else:
                return res
    else:
        return "AlVal"

# Format a C++20 function return type, mapping `(values ...)` annotations to `std::tuple<...>`.
def xar_cpp_render_ret_type_tp(ty, kw, env, stbl, tpset):
    return xar_cpp_render_type_tp(ty, kw, env, stbl, tpset)

# Build a concrete `std::tuple<AlVal, ...>` return type of arity `n` so inferred multi-return functions never emit deduced `auto` prototypes.
def xar_cpp_tuple_alval_loop(n, acc):
    if (n <= 0):
        return ("std::tuple<" + string_join(acc, ", ") + ">")
    else:
        return xar_cpp_tuple_alval_loop(al_wrap((n - 1)), cons("AlVal", acc))

# C++ name of a trait concept resolved in `env`, qualifying cross-namespace traits as `m::Ord`.
def xar_cpp_trait_name_in(traw: str, env, stbl, kw) -> str:
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tmod = xar_trait_key_mod(tkey, stbl)
    tbase = xar_trait_key_base(tkey, stbl)
    pbase = xar_pascal_ident(al_map_get_or(stbl, ("__trait_pascal_" + tkey), tbase), kw)
    cm = (None if (env is None) else xar_env_curmod(env))
    if ((not (tmod is None)) and (not al_equal(cm, tmod))):
        return (xar_cpp_fmt_mod_path(tmod, kw) + "::" + pbase)
    else:
        return pbase

# C++ name of a trait concept without module scope.
def xar_cpp_trait_name(traw: str, stbl, kw) -> str:
    return xar_cpp_trait_name_in(traw, None, stbl, kw)

# Per-method parameter name of a concept requirement (`m2_y`), so two methods declaring the same
# parameter name with different types never collapse into one unsatisfiable requirement.
def xar_cpp_concept_pname(mraw: str, pname: str, kw) -> str:
    return xar_cpp_sanitize_ident((string_downcase(mraw) + "-" + pname), kw)

# Collect the `Type name` parameters one trait method contributes to a concept's `requires` clause.
def xar_cpp_concept_params_one(params, mraw: str, env, stbl, kw, tpset, acc):
    if (not pairp(params)):
        return acc
    else:
        psym, has_ty, ty = xar_split_typed_item(head(params))
        return xar_cpp_concept_params_one(tail(params), mraw, env, stbl, kw, tpset, cons(
            ((xar_cpp_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(has_ty) else "AlVal") + " " + xar_cpp_concept_pname(mraw, str(psym), kw)),
            acc
        ))

# Walk every trait method, gathering the `requires` parameter list of the generated concept.
def xar_cpp_concept_params(ms, env, stbl, kw, tpset, seen, acc):
    if (ms is None):
        return string_join(reverse(acc), ", ")
    else:
        mraw, params, _hr, _rt = xar_trait_method_parts(head(ms))
        return xar_cpp_concept_params(tail(ms), env, stbl, kw, tpset, seen, xar_cpp_concept_params_one(params, mraw, env, stbl, kw, tpset, acc))

# Alien name a C++ impl method is rendered under: its own name, which the overload set keys on, or
# a trait-qualified name when an ordinary function in that module already owns that name.
def xar_cpp_method_raw(tkey: str, mraw: str, stbl) -> str:
    mlow = string_downcase(mraw)
    if al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl)):
        return mraw
    else:
        return (xar_slash_to_dash(tkey) + "-" + mlow)

# Render one C++20 impl member's comment-stripped parameter-type list so overloads whose C++ types
# collapse (zero-arg methods, different-length `std::vector<T>` impls, or `int` beside `i64`, both
# `int64_t`) can be detected.
def xar_cpp_member_ptys_loop(params, kw, env, stbl, acc: XarStrlist) -> str:
    if (not pairp(params)):
        return string_join(reverse(acc), ",")
    else:
        _ps, has_ty, ty = xar_split_typed_item(head(params))
        ts0 = (xar_strip_blk_cmts(xar_cpp_render_type(ty, kw, env, stbl)) if al_truthy(has_ty) else "auto")
        ts = ("int64_t" if al_equal(ts0, xar_t11_int_name(stbl, "cpp")) else ts0)
        return xar_cpp_member_ptys_loop(tail(params), kw, env, stbl, cons(ts, acc))

# Canonical C++ overload signature key of an impl member (`name(T1,T2)` with `/* len=N */` stripped).
def xar_cpp_member_sig_key(d, tkey: str, env, stbl) -> str:
    base = xar_cpp_method_raw(tkey, xar_impl_member_name(d), stbl)
    kw = xar_env_kw(env)
    params, _hr, _rt = xar_def_sig_parts(d)
    return (string_downcase(base) + "(" + xar_cpp_member_ptys_loop(params, kw, env, stbl, None) + ")")

# Check whether any member of one impl shares the given C++ overload signature key.
def xar_cpp_impl_has_sig_p(ds, sig: str, tkey: str, env, stbl) -> bool:
    if (ds is None):
        return None
    elif al_equal(xar_cpp_member_sig_key(head(ds), tkey, env, stbl), sig):
        return True
    else:
        return xar_cpp_impl_has_sig_p(tail(ds), sig, tkey, env, stbl)

# Effective C++ namespace module for an impl written in `imod` for trait `tkey`: top-level caller
# impls reopen the trait's module namespace so they share overload resolution with its own impls.
def xar_cpp_eff_impl_mod(imod, tkey: str, stbl):
    tmod = xar_trait_key_mod(tkey, stbl)
    if ((imod is None) and (not (tmod is None))):
        return tmod
    else:
        return imod

# True when an earlier impl record of trait `tkey` in the same effective C++ namespace (before
# `(target, target-mod)`) already defines an overload with the same C++ parameter signature `sig`.
def xar_cpp_earlier_has_sig_p(recs, target, target_mod, sig: str, tkey: str, env, stbl) -> bool:
    if (recs is None):
        return None
    else:
        rec = head(recs)
        rf = xar_impl_rec_form(rec)
        rm = xar_impl_rec_mod(rec)
        renv = xar_impl_rec_env(rec, env)
        same_ns = al_equal(xar_cpp_eff_impl_mod(rm, tkey, stbl), xar_cpp_eff_impl_mod(target_mod, tkey, stbl))
        if (al_equal(rf, target) and al_equal(rm, target_mod)):
            return None
        elif (al_truthy(same_ns) and
            al_truthy(xar_cpp_impl_has_sig_p(xar_impl_members(rf), sig, tkey, renv, stbl))):
            return True
        else:
            return xar_cpp_earlier_has_sig_p(tail(recs), target, target_mod, sig, tkey, env, stbl)

# Test whether a C++20 parameter-type list contains at least one plain `bool` parameter.
def xar_cpp_has_bool_pty_p(ptypes) -> bool:
    if (not pairp(ptypes)):
        return None
    elif al_equal(xar_strip_blk_cmts(head(ptypes)), "bool"):
        return True
    else:
        return xar_cpp_has_bool_pty_p(tail(ptypes))

# True when a `bool` impl member should render its body under a per-impl helper and expose a
# C++20 `std::same_as<bool> || std::same_as<std::nullptr_t>` forwarding template on the trait
# method name, so string literals (`const char*`) bind to `std::string` instead of `bool` and
# `nullptr` (`nil`) binds to `bool` instead of `std::string(nullptr)`.
def xar_cpp_bool_wrap_p(f, d, tkey: str, env, stbl) -> bool:
    _traw, ty = xar_impl_hdr(f)
    if (not al_equal(xar_ty_head_label(ty), "bool")):
        return None
    else:
        cm = xar_env_curmod(env)
        sig = xar_cpp_member_sig_key(d, tkey, env, stbl)
        collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(tkey, stbl), f, cm, sig, tkey, env, stbl)
        if al_truthy(collides):
            return None
        else:
            params = head(tail(tail(d)))
            if (not ((params is None) or pairp(params))):
                return None
            else:
                _pns, ptypes, has_rest, _pr, _up, _e1 = xar_cpp_bind_params(params, None, env, stbl)
                return (xar_cpp_has_bool_pty_p(ptypes) if (not al_truthy(has_rest)) else None)

# Assemble template parameters, `requires` clauses, wrapper parameters, and forwarding arguments
# for a C++20 constrained `bool` trait overload.
def xar_cpp_bool_wrap_parts(pnames, ptypes, idx: int, acc_tp, acc_req, acc_p, acc_arg):
    if ((not pairp(pnames)) or (not pairp(ptypes))):
        return (reverse(acc_tp), reverse(acc_req), reverse(acc_p), reverse(acc_arg))
    else:
        pn = head(pnames)
        pt = head(ptypes)
        is_bool = al_equal(xar_strip_blk_cmts(pt), "bool")
        if al_truthy(is_bool):
            tv = ("XarB" + str(idx))
            return xar_cpp_bool_wrap_parts(tail(pnames), tail(ptypes), al_wrap((idx + 1)), cons(("typename " + tv), acc_tp), cons(
                ("(std::same_as<std::decay_t<" + tv + ">, bool> || std::same_as<std::decay_t<" + tv + ">, std::nullptr_t>)"),
                acc_req
            ), cons((tv + " " + pn), acc_p), cons(("static_cast<bool>(" + pn + ")"), acc_arg))
        else:
            return xar_cpp_bool_wrap_parts(tail(pnames), tail(ptypes), al_wrap((idx + 1)), acc_tp, acc_req, cons((pt + " " + pn), acc_p), cons(("std::move(" + pn + ")"), acc_arg))

# Emit the constrained inline forwarding template overload of one `bool` impl member so `const char*`
# never beats `std::string` via pointer-to-bool conversion and `nullptr` dispatches to `bool`.
def xar_cpp_bool_wrap_decl(f, d, tkey: str, env, stbl) -> str:
    _traw, ty = xar_impl_hdr(f)
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    mraw = xar_impl_member_name(d)
    ov_name = xar_cpp_fn_name_for(xar_cpp_method_raw(tkey, mraw, stbl), cm, kw)
    helper_name = xar_cpp_fn_name_for((xar_impl_base_raw_in(tkey, cm, ty) + "-" + string_downcase(mraw)), cm, kw)
    params = head(tail(tail(d)))
    rest = tail(tail(tail(d)))
    mod_ctx = xar_env_to_mod_ctx(env)
    has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body = xar_split_defun_parts_ev(rest, None)
    ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, None, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
    pnames, ptypes, _has_rest, _pr, _up, env1 = xar_cpp_bind_params(params, None, env, stbl)
    inferred_mv = (0 if al_truthy(has_ret) else xar_cpp_body_values_arity(body))
    ret_ann = (xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl, None) if al_truthy(has_ret) else (xar_cpp_tuple_alval_loop(inferred_mv, None) if (inferred_mv >= 2) else "AlVal"))
    tps, reqs, wps, wargs = xar_cpp_bool_wrap_parts(pnames, ptypes, 0, None, None, None, None)
    return ("template <" + string_join(tps, ", ") + ">\n" + "requires (" + string_join(reqs, " && ") + ")\n" + "[[nodiscard]] inline " + ret_ann + " " + ov_name + "(" + string_join(wps, ", ") + ") {\n" + "  return " + helper_name + "(" + string_join(wargs, ", ") + ");\n" + "}\n")

# Rename one C++20 impl member when its trait does not own the bare method name, when an earlier
# impl in the same namespace claims the same overload signature, when a cross-namespace impl lives
# in another module's namespace, or when a `bool` impl member is fronted by a forwarding template;
# a parameterized impl's own type variables ride along on every shape.
def xar_cpp_impl_member_for(f, d, tkey: str, env, stbl):
    cm = xar_env_curmod(env)
    tmod = xar_trait_key_mod(tkey, stbl)
    cross_ns = (
        al_bool((not (cm is None))) and
        (al_bool((not (tmod is None))) and al_bool((not al_equal(cm, tmod))))
    )
    mraw = xar_impl_member_name(d)
    cs = xar_map_list(xar_impl_cons(f), (lambda c: head(c)))
    sig = xar_cpp_member_sig_key(d, tkey, env, stbl)
    collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(tkey, stbl), f, cm, sig, tkey, env, stbl)
    if (al_truthy(cross_ns) or
        al_truthy(collides) or
        al_truthy(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl))):
        _traw, ty = xar_impl_hdr(f)
        return xar_impl_member_rename(xar_impl_base_raw_in(tkey, cm, ty), d, cs)
    elif al_truthy(xar_trait_owns_method_p(tkey, string_downcase(mraw), stbl)):
        return xar_impl_member_generic(d, cs)
    else:
        return xar_impl_member_generic(
            cons(head(d), cons(string_to_symbol(xar_cpp_method_raw(tkey, mraw, stbl)), tail(tail(d)))),
            cs
        )

# Rename every member of an impl that needs a trait-qualified or collision-disambiguated C++ name.
def xar_cpp_impl_members_named(f, tkey: str, env, stbl):
    return xar_map_list(xar_impl_members(f), (lambda d: xar_cpp_impl_member_for(f, d, tkey, env, stbl)))

# Emit one `{ m(x, y) } -> std::convertible_to<R>;` requirement per trait method.
def xar_cpp_concept_reqs(ms, tkey: str, env, stbl, kw, tpset, acc: XarStrlist) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        call = (xar_cpp_fn_name_for(xar_cpp_method_raw(tkey, mraw, stbl), xar_env_curmod(env), kw) + "(" + xar_cpp_concept_args(params, mraw, kw, None) + ")")
        return xar_cpp_concept_reqs(tail(ms), tkey, env, stbl, kw, tpset, cons(
            (
                ("  { " + call + " } -> std::convertible_to<" + xar_cpp_render_ret_type_tp(ret, kw, env, stbl, tpset) + ">;\n")
                if al_truthy(has_ret)
                else ("  { " + call + " };\n")
            ),
            acc
        ))

# Argument names of one trait method, as the concept's requirement spells them.
def xar_cpp_concept_args(params, mraw: str, kw, acc: XarStrlist) -> str:
    if (not pairp(params)):
        return string_join(reverse(acc), ", ")
    else:
        psym, _ht, _ty = xar_split_typed_item(head(params))
        return xar_cpp_concept_args(tail(params), mraw, kw, cons(xar_cpp_concept_pname(mraw, str(psym), kw), acc))

# Emit prototypes (and constrained `bool` forwarding templates) for every member of one impl.
def xar_cpp_impl_protos_for(f, ds, tkey: str, env, stbl, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ds)
        named = xar_cpp_impl_member_for(f, d, tkey, env, stbl)
        proto = xar_cpp_render_defun_proto(named, "pub", env, stbl)
        wrap = (
            xar_cpp_bool_wrap_decl(f, d, tkey, env, stbl)
            if al_truthy(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl))
            else ""
        )
        return xar_cpp_impl_protos_for(f, tail(ds), tkey, env, stbl, cons((proto + wrap), acc))

# Emit constrained `bool` forwarding templates for an orphan impl whose trait was not declared here.
def xar_cpp_impl_bool_wraps(f, ds, tkey: str, env, stbl, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ds)
        wrap = (
            (xar_cpp_bool_wrap_decl(f, d, tkey, env, stbl) + "\n")
            if al_truthy(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl))
            else ""
        )
        return xar_cpp_impl_bool_wraps(f, tail(ds), tkey, env, stbl, (acc if al_num_eq(al_len(wrap), 0) else cons(wrap, acc)))

# Hoist prototypes of every impl record of a trait that lives in `want-mod` (including top-level
# caller-side impls that reopen `namespace want-mod`) above its concept so constrained generics
# inside the module see caller-side overloads during phase-1 lookup.
def xar_cpp_trait_impl_protos(recs, tkey: str, want_mod, env, stbl, acc: XarStrlist) -> str:
    if (recs is None):
        return bytes_concat(reverse(acc))
    else:
        rec = head(recs)
        rf = xar_impl_rec_form(rec)
        rm = xar_impl_rec_mod(rec)
        renv = xar_impl_rec_env(rec, env)
        return xar_cpp_trait_impl_protos(tail(recs), tkey, want_mod, env, stbl, (
            cons(xar_cpp_impl_protos_for(rf, xar_impl_members(rf), tkey, renv, stbl, None), acc)
            if (al_equal(rm, want_mod) or ((rm is None) and (not (want_mod is None))))
            else acc
        ))

# Prototypes of one impl's members.
def xar_cpp_impl_protos(ds, env, stbl, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_cpp_impl_protos(tail(ds), env, stbl, cons(xar_cpp_render_defun_proto(head(ds), "pub", env, stbl), acc))

# Render a Wave-T9C trait as a C++20 concept conjoined with its `:super` concepts: the impls provide
# plain overloads, so the concept states exactly the call expressions a conforming type must support.
def xar_cpp_render_trait_env(f, env, stbl):
    if al_truthy(xar_t15_trait_p(f)):
        return (xar_t18b_trait_eff_comment(f, "// ") + xar_t15_cpp_render_trait(f, env, stbl) + xar_t18b_cpp_dyn_companion(f, env, stbl))
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        cname = xar_cpp_trait_name_in(traw, env, stbl, kw)
        tvlow = ("a" if al_equal(tyvar, "") else tyvar)
        tv = xar_pascal_ident(tvlow, kw)
        tpset = map_put({}, tvlow, tv)
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        ms = xar_trait_methods(f)
        protos = xar_cpp_trait_impl_protos(xar_trait_impl_recs(tkey, stbl), tkey, cm, env, stbl, None)
        ps = xar_cpp_concept_params(ms, env, stbl_tp, kw, tpset, {}, None)
        reqs = xar_cpp_concept_reqs(ms, tkey, env, stbl_tp, kw, tpset, None)
        sups = xar_map_list(
            xar_trait_super_raws(f),
            (lambda r: (xar_cpp_trait_name_in(r, env, stbl, kw) + "<" + tv + ">"))
        )
        sup_pfx = (
            ""
            if (sups is None)
            else (string_join(sups, " && ") + ("" if al_num_eq(al_len(reqs), 0) else " && "))
        )
        return (("" if al_num_eq(al_len(protos), 0) else (protos + "\n")) + "// " + xar_cpp_sanitize_comment(xar_trait_note(cname), None) + "\n" + xar_t18b_trait_eff_comment(f, "// ") + (
            ""
            if (sups is None)
            else ("// Supertraits: every " + cname + " type also satisfies " + string_join(sups, ", ") + ".\n")
        ) + "template <typename " + tv + ">\n" + (("concept " + cname + " = true;\n\n") if (al_num_eq(al_len(reqs), 0) and (sups is None)) else (("concept " + cname + " = " + sup_pfx + ";\n\n") if al_num_eq(al_len(reqs), 0) else ("concept " + cname + " = " + sup_pfx + "requires" + ("" if al_num_eq(al_len(ps), 0) else ("(" + ps + ")")) + " {\n" + reqs + "};\n\n"))) + (
            ""
            if (xar_trait_defaults(f) is None)
            else ("// Default methods " + string_join(xar_trait_default_lows(f), ", ") + ": an impl omitting one forwards to its shared constrained template.\n\n")
        ) + xar_t18b_cpp_dyn_companion(f, env, stbl))

# Spell a parameterized impl's constraints as `Eq<A> && Show<B>` for its requires note.
def xar_cpp_cons_note(cs, stbl, kw) -> str:
    return string_join(
        xar_filter(
            xar_map_list(
                cs,
                (lambda c: (
                    lambda tv:
                        string_join(
                            xar_map_list(tail(c), (lambda b: (xar_cpp_trait_name(str(b), stbl, kw) + "<" + tv + ">"))),
                            " && "
                        )
                )(xar_pascal_ident(string_downcase(str(head(c))), kw)))
            ),
            (lambda x: al_bool((al_len(x) > 0)))
        ),
        " && "
    )

# Render a Wave-T9C impl in C++20: each member becomes a plain overload of the trait method; a
# top-level impl for an inline module's trait reopens that namespace so `m::cmp` finds the overload.
def xar_cpp_render_impl_env(f, env, stbl):
    if al_truthy(xar_t15_impl_p(f, env, stbl)):
        return xar_t15_cpp_render_impl(f, env, stbl)
    else:
        traw, ty = xar_impl_hdr(f)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tmod = xar_trait_key_mod(tkey, stbl)
        cname = xar_cpp_trait_name_in(traw, env, stbl, kw)
        wraps = (
            xar_cpp_impl_bool_wraps(f, xar_impl_members(f), tkey, env, stbl, None)
            if (xar_trait_form_of(tkey, stbl) is None)
            else ""
        )
        defs = xar_cpp_render_impl_defs(xar_cpp_impl_members_named(f, tkey, env, stbl), env, stbl, None)
        body = ("// " + xar_cpp_sanitize_comment(("Alien impl (" + cname + " " + xar_ty_expr_label(ty) + ")"), None) + "\n" + (
            ("// requires: " + xar_cpp_sanitize_comment(xar_cpp_cons_note(xar_impl_cons(f), stbl, kw), None) + " (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)\n")
            if al_truthy(xar_impl_param_p(f))
            else ""
        ) + defs + wraps)
        if ((cm is None) and (not (tmod is None))):
            ns = xar_cpp_fmt_mod_path(tmod, kw)
            return ("namespace " + ns + " {\n\n" + body + "}  // namespace " + ns + "\n\n")
        else:
            return body

# Render the member definitions of a C++20 impl as overloads of the trait method name.
def xar_cpp_render_impl_defs(ds, env, stbl, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_cpp_render_impl_defs(tail(ds), env, stbl, cons(xar_cpp_render_defun_env(head(ds), "pub", env, stbl), acc))

# Format C++20 template header `template <typename A, typename B>\n` (or with `= AlVal` defaults on class/alias templates).
def xar_cpp_fmt_tparams_decl_opts(tvars, with_defaults, acc):
    if (tvars is None):
        if (acc is None):
            return ""
        else:
            return ("template <" + string_join(reverse(acc), ", ") + ">\n")
    else:
        entry = (
            ("typename " + head(tvars) + " = AlVal")
            if al_truthy(with_defaults)
            else ("typename " + head(tvars))
        )
        return xar_cpp_fmt_tparams_decl_opts(tail(tvars), with_defaults, cons(entry, acc))

# Format C++20 template header `template <typename A, typename B>\n` without default template arguments.
def xar_cpp_fmt_tparams_decl(tvars, acc):
    return xar_cpp_fmt_tparams_decl_opts(tvars, None, acc)

# Format one constrained C++20 template parameter: the terse `Ord A` form for a single constraint,
# plain `typename A` when several constraints move to the trailing `requires` clause.
def xar_cpp_tparam_entry(tv, cs, env, stbl, kw, with_defaults, multi) -> str:
    head_2 = (
        ("typename " + tv)
        if (al_truthy(multi) or (cs is None))
        else (xar_cpp_trait_name_in(head(cs), env, stbl, kw) + " " + tv)
    )
    if al_truthy(with_defaults):
        return (head_2 + " = AlVal")
    else:
        return head_2

# Build the trailing `requires (Ord<A> && Eq<A>)` clause for parameters carrying several constraints.
def xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, acc: XarStrlist) -> XarStrlist:
    if (tvars is None):
        return reverse(acc)
    else:
        cs = (None if (bounds is None) else head(bounds))
        return xar_cpp_requires_terms(tail(tvars), (None if (bounds is None) else tail(bounds)), env, stbl, kw, xar_rev_append(
            xar_map_list(cs, (lambda c: (xar_cpp_trait_name_in(c, env, stbl, kw) + "<" + head(tvars) + ">"))),
            acc
        ))

# True when some bound names a trait declared outside the namespace this declaration is emitted in.
# A concept is checked by unqualified lookup at its own definition context, which cannot see a
# namespace's impl overloads (and a fundamental type such as `int64_t` brings no ADL), so such a
# bound is kept as a comment instead of a constraint that can never be satisfied.
def xar_cpp_bound_out_of_ns_p(bounds, env, stbl) -> bool:
    cm = (None if (env is None) else xar_env_curmod(env))
    return (xar_cpp_bounds_outside_p(bounds, cm, env, stbl) if (not (cm is None)) else None)

# True when any parameter's constraint list names a trait homed outside `cm`.
# local
def xar_cpp_bounds_outside_p(bounds, cm: str, env, stbl) -> bool:
    if (bounds is None):
        return None
    elif al_truthy(xar_cpp_cs_outside_p(head(bounds), cm, env, stbl)):
        return True
    else:
        return xar_cpp_bounds_outside_p(tail(bounds), cm, env, stbl)

# True when any trait of one constraint list is homed outside `cm`.
# local
def xar_cpp_cs_outside_p(cs, cm: str, env, stbl) -> bool:
    if (cs is None):
        return None
    elif (not al_equal(xar_trait_key_mod(xar_resolve_trait_key_env(head(cs), env, stbl), stbl), cm)):
        return True
    else:
        return xar_cpp_cs_outside_p(tail(cs), cm, env, stbl)

# Format the C++20 template header of a Wave-T9C constrained declaration, keeping declaration and
# definition textually identical so the two agree on their constraints.
def xar_cpp_tparams_decl_b(tvars, bounds, env, stbl, kw, with_defaults, acc: XarStrlist) -> str:
    multi = xar_multi_bound_p(bounds)
    if (tvars is None):
        return ""
    elif al_truthy(xar_cpp_bound_out_of_ns_p(bounds, env, stbl)):
        return ("// requires: " + string_join(xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, None), " && ") + " (checked by Alien; a concept declared outside this namespace cannot see its impl overloads)\n" + xar_cpp_fmt_tparams_decl_opts(tvars, with_defaults, None))
    else:
        return ("template <" + string_join(xar_cpp_tparam_entries(tvars, bounds, env, stbl, kw, with_defaults, multi, None), ", ") + ">\n" + (
            ("requires (" + string_join(xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, None), " && ") + ")\n")
            if al_truthy(multi)
            else ""
        ))

# Format every constrained template parameter of a declaration in order.
def xar_cpp_tparam_entries(tvars, bounds, env, stbl, kw, with_defaults, multi, acc: XarStrlist) -> XarStrlist:
    if (tvars is None):
        return reverse(acc)
    else:
        return xar_cpp_tparam_entries(tail(tvars), (None if (bounds is None) else tail(bounds)), env, stbl, kw, with_defaults, multi, cons(
            xar_cpp_tparam_entry(head(tvars), (None if (bounds is None) else head(bounds)), env, stbl, kw, with_defaults, multi),
            acc
        ))

# Format C++20 template argument list `<A, B>` when type params are non-empty.
def xar_cpp_fmt_tparams_use(tvars):
    if (tvars is None):
        return ""
    else:
        return ("<" + string_join(tvars, ", ") + ">")

# Follow prescanned C++20 `type` alias expansions up to 8 hops so `OptScore`/`StrList`/`ScoreCard` resolve to `std::optional`/`std::vector`/`std::tuple`.
def xar_cpp_resolve_alias_loop(ty, cm, aliases, depth):
    if ((not stringp(ty)) or (aliases is None) or (depth <= 0)):
        return ty
    else:
        q = (None if (cm is None) else aliases.get((cm + "::" + ty)))
        hit = (q if stringp(q) else aliases.get(ty))
        if (stringp(hit) and (not al_equal(hit, ty))):
            return xar_cpp_resolve_alias_loop(hit, cm, aliases, al_wrap((depth - 1)))
        else:
            return ty

# Resolve a rendered C++20 type string through any prescanned `type` aliases in scope.
def xar_cpp_resolve_alias(ty, env, stbl):
    if ((not stringp(ty)) or (stbl is None)):
        return ty
    else:
        aliases = stbl.get("__cpp_aliases")
        cm = (None if (env is None) else xar_env_curmod(env))
        if (aliases is None):
            return ty
        else:
            return xar_cpp_resolve_alias_loop(ty, cm, aliases, 8)

# Split top-level comma-separated template arguments inside `<...>` respecting nested angle brackets.
def xar_cpp_split_targs_loop(s, i, n, start, depth, acc):
    if (i >= n):
        part = xar_cpp_trim_spaces(al_sub(s, start, n))
        return reverse((cons(part, acc) if (al_len(part) > 0) else acc))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 60):
            return xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, start, al_wrap((depth + 1)), acc)
        elif al_num_eq(c, 62):
            return xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, start, (al_wrap((depth - 1)) if (depth > 0) else 0), acc)
        elif (al_num_eq(c, 44) and al_num_eq(depth, 0)):
            part = xar_cpp_trim_spaces(al_sub(s, start, i))
            return xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), 0, cons(part, acc))
        else:
            return xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, start, depth, acc)

# Strip leading and trailing ASCII spaces from a template argument slice.
def xar_cpp_trim_spaces_l(s, i, n):
    if ((i < n) and al_num_eq(al_at(s, i), 32)):
        return xar_cpp_trim_spaces_l(s, al_wrap((i + 1)), n)
    else:
        return i

# Strip trailing ASCII spaces from a template argument slice.
def xar_cpp_trim_spaces_r(s, i, lo):
    if ((i > lo) and al_num_eq(al_at(s, al_wrap((i - 1))), 32)):
        return xar_cpp_trim_spaces_r(s, al_wrap((i - 1)), lo)
    else:
        return i

# Trim ASCII spaces around a C++20 type argument string.
def xar_cpp_trim_spaces(s):
    n = al_len(s)
    lo = xar_cpp_trim_spaces_l(s, 0, n)
    hi = xar_cpp_trim_spaces_r(s, n, lo)
    if (al_num_eq(lo, 0) and al_num_eq(hi, n)):
        return s
    else:
        return al_sub(s, lo, hi)

# Extract the list of top-level template argument strings from `"<T1, T2>"`.
def xar_cpp_split_targs(targs_str):
    n = al_len(targs_str)
    if ((n >= 2) and
        al_num_eq(al_at(targs_str, 0), 60) and
        al_num_eq(al_at(targs_str, al_wrap((n - 1))), 62)):
        return xar_cpp_split_targs_loop(targs_str, 1, al_wrap((n - 1)), 1, 0, None)
    else:
        return None

# Extract element type strings from a `std::tuple<T1, T2, ...>` string, or `nil` if not a tuple.
def xar_cpp_tuple_elem_tys(ty_res):
    if (stringp(ty_res) and
        (al_len(ty_res) > 12) and
        al_truthy(string_eq_at(ty_res, 0, "std::tuple<"))):
        return xar_cpp_split_targs(al_sub(ty_res, 10, al_len(ty_res)))
    else:
        return None

# Return true when `stbl` indicates we are currently emitting inside a function or lambda body (so local captures are legal).
def xar_cpp_in_fn_p(stbl):
    return (al_bool((not (stbl is None))) and al_bool((not (stbl.get("__cpp_in_fn") is None))))

# Return `"[&]"` inside a function/lambda body and `"[]"` at namespace scope (C++20 forbids capture-defaults on non-local lambdas).
def xar_cpp_cap_ref(stbl):
    if al_truthy(xar_cpp_in_fn_p(stbl)):
        return "[&]"
    else:
        return "[]"

# Return `"[=]"` inside a function/lambda body and `"[]"` at namespace scope for escaping closures and futures.
def xar_cpp_cap_val(stbl):
    if al_truthy(xar_cpp_in_fn_p(stbl)):
        return "[=]"
    else:
        return "[]"

# Return `stbl` marked with `__cpp_in_fn = t` for rendering inside a function or lambda body.
def xar_cpp_stbl_in_fn(stbl):
    return map_put(({} if (stbl is None) else stbl), "__cpp_in_fn", True)

# Test whether raw symbol string `s` is a self-evaluating Alien keyword symbol (`:code`, `:ok`, etc.).
def xar_cpp_keyword_sym_p(s):
    return (stringp(s) and (al_bool((al_len(s) >= 2)) and al_bool(al_num_eq(al_at(s, 0), 58))))

# Render an integer literal for C++20 as exact `int64_t{...}` (never 32-bit `int`), wrapping values outside 64-bit range in `al_big_int("...")`.
def xar_cpp_int_lit(q):
    if ((q > 9223372036854775807) or (q < -9223372036854775808)):
        return ("al_big_int(\"" + str(q) + "\")")
    elif al_num_eq(q, -9223372036854775808):
        return "int64_t{-9223372036854775807LL-1}"
    elif ((q > 2147483647) or (q < -2147483648)):
        return ("int64_t{" + str(q) + "LL}")
    else:
        return ("int64_t{" + str(q) + "}")

# Render a quoted list as a readable C++20 `sexp(...)` AST builder expression, or `al_cons` for dotted tails.
def xar_cpp_render_quote_list(xs, acc):
    if (xs is None):
        return xar_fmt_delim("sexp(", ")", reverse(acc), "  ", None, 88)
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_cpp_render_quote_list(tail(xs), cons(xar_cpp_render_quote(head(xs)), acc))
    else:
        return xar_cpp_fold_cons(acc, xar_cpp_render_quote(xs))

# Render a quasiquoted list via `sexp(...)` or `al_cons` chains while threading quasiquote nesting depth.
def xar_cpp_render_qq_list(xs, env, stbl, depth, acc):
    if (xs is None):
        return xar_fmt_delim("sexp(", ")", reverse(acc), "  ", None, 88)
    elif pairp(xs):
        return xar_cpp_render_qq_list(tail(xs), env, stbl, depth, cons(xar_cpp_render_qq(head(xs), env, stbl, depth), acc))
    else:
        return xar_cpp_fold_cons(acc, xar_cpp_render_qq(xs, env, stbl, depth))

# Parenthesize a C++20 subexpression when needed so unary operators, member access, or calls bind safely.
def xar_cpp_wrap_recv(s):
    n = al_len(s)
    if al_num_eq(n, 0):
        return "nullptr"
    else:
        c0 = al_at(s, 0)
        if (al_num_eq(c0, 45) or
            al_num_eq(c0, 33) or
            al_num_eq(c0, 126) or
            (al_truthy(xar_str_contains_p(s, " ")) and
                (not al_truthy(xar_balanced_wrap_p(s, 40, 41))) and
                (not al_truthy(xar_balanced_wrap_p(s, 91, 93))))):
            return ("(" + s + ")")
        else:
            return s

# Check whether an expression statically yields C++20 `bool` (including `string-eq-at`, `mapp`, `futurep`, and prescanned `-> bool` calls).
def xar_cpp_static_bool_p(expr, env, stbl):
    if al_truthy(xar_static_bool_p(expr, env)):
        return al_bool((not (pairp(expr) and
            symbolp(head(expr)) and
            al_equal(str(head(expr)), "or") and
            (tail(expr) is None))))
    elif (not (pairp(expr) and symbolp(head(expr)))):
        return None
    else:
        hn = str(head(expr))
        local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
        if ((not al_truthy(local)) and
            (al_equal(hn, "string-eq-at") or
                al_equal(hn, "mapp") or
                al_equal(hn, "listp") or
                al_equal(hn, "futurep") or
                al_equal(hn, "pidp") or
                al_equal(hn, "fnp") or
                al_equal(hn, "!=") or
                al_equal(hn, "fx!=") or
                al_equal(hn, "f64!=") or
                al_equal(hn, "/="))):
            return True
        elif ((not (stbl is None)) and (not (stbl.get("__cpp_fn_bool") is None))):
            bfns = stbl.get("__cpp_fn_bool")
            cm = xar_env_curmod(env)
            low = string_downcase(hn)
            return (
                (al_bool((not (cm is None))) and al_bool(((cm + "/" + low) in bfns))) or
                al_bool((low in bfns))
            )
        else:
            return None

# Check whether every expression in a list statically yields C++20 `bool`.
def xar_cpp_all_static_bool_p(xs, env, stbl):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif al_truthy(xar_cpp_static_bool_p(head(xs), env, stbl)):
        return xar_cpp_all_static_bool_p(tail(xs), env, stbl)
    else:
        return None

# Return true iff an Alien type expression resolves through aliases and optional `?` to a `list` type.
def xar_cpp_alien_ty_is_list_p(ty, env, stbl):
    t1 = xar_canon_or_nil_ty(xar_expand_ty_alias(ty, env, stbl, 8))
    if symbolp(t1):
        _b, nm = xar_strip_bang(string_downcase(str(t1)))
        return al_equal(nm, "list")
    elif (pairp(t1) and symbolp(head(t1))):
        _b, hn = xar_strip_bang(string_downcase(str(head(t1))))
        if al_equal(hn, "list"):
            return True
        elif (al_equal(hn, "?") and pairp(tail(t1))):
            return xar_cpp_alien_ty_is_list_p(head(tail(t1)), env, stbl)
        else:
            return None
    else:
        return None

# Return true iff an Alien expression statically yields a `list`-typed value (distinct from `vec`/`pvec`).
def xar_cpp_expr_is_list_p(expr, env, stbl):
    if (stbl is None):
        return None
    elif (expr is None):
        return None
    elif symbolp(expr):
        nm = xar_cpp_env_lookup(str(expr), env, stbl)
        return al_bool((not (stbl.get(("__cpp_is_list_" + nm)) is None)))
    elif (pairp(expr) and symbolp(head(expr))):
        hn = str(head(expr))
        args = tail(expr)
        n = xar_proper_list_len(args)
        local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
        if ((not al_truthy(local)) and al_equal(hn, "list")):
            return True
        elif ((not al_truthy(local)) and
            (al_equal(hn, "map-keys") or al_equal(hn, "map-vals")) and
            al_num_eq(n, 1)):
            return True
        elif ((not al_truthy(local)) and
            (al_equal(hn, "cdr") or al_equal(hn, "cddr") or al_equal(hn, "cdar") or al_equal(hn, "reverse")) and
            al_num_eq(n, 1)):
            return xar_cpp_expr_is_list_p(head(args), env, stbl)
        elif ((not al_truthy(local)) and al_equal(hn, "cons") and al_num_eq(n, 2)):
            return xar_cpp_expr_is_list_p(head(tail(args)), env, stbl)
        elif ((not al_truthy(local)) and al_equal(hn, "append") and (n >= 2)):
            return xar_cpp_expr_is_list_p(head(args), env, stbl)
        elif ((not al_truthy(local)) and al_equal(hn, "if") and (n >= 2)):
            th = head(tail(args))
            el = (head(tail(tail(args))) if (n >= 3) else None)
            return al_or(
                (
                    (True if (el is None) else xar_cpp_expr_is_list_p(el, env, stbl))
                    if al_truthy(xar_cpp_expr_is_list_p(th, env, stbl))
                    else None
                ),
                lambda: (xar_cpp_expr_is_list_p(el, env, stbl) if (th is None) else None)
            )
        else:
            lfns = stbl.get("__cpp_fn_list")
            if (lfns is None):
                return None
            else:
                cm = xar_env_curmod(env)
                low = string_downcase(hn)
                return (
                    (al_bool((not (cm is None))) and al_bool(((cm + "/" + low) in lfns))) or
                    al_bool((low in lfns))
                )
    else:
        return None

# Render an expression in C++20 boolean context using native `!`/`&&`/`||` and `al_truthy(...)` when non-boolean.
def xar_cpp_render_cond(expr, env, stbl):
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if al_truthy(xar_t18_predicate_p(expr)):
        return xar_t18_expr(expr, env, stbl, "cpp")
    elif (expr is None):
        return "false"
    elif ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        return ("(!" + xar_cpp_wrap_recv(xar_cpp_render_cond(head(args), env, stbl)) + ")")
    elif ((not al_truthy(local)) and al_equal(hn, "and") and al_num_eq(n, 0)):
        return "true"
    elif ((not al_truthy(local)) and al_equal(hn, "or") and al_num_eq(n, 0)):
        return "false"
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and al_num_eq(n, 1)):
        return xar_cpp_render_cond(head(args), env, stbl)
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        return xar_fmt_bin_chain(
            xar_cpp_render_cond_list(args, env, stbl, None),
            ("&&" if al_equal(hn, "and") else "||"),
            "  ",
            92
        )
    else:
        s = xar_cpp_render_expr(expr, env, stbl)
        if (al_truthy(xar_cpp_static_bool_p(expr, env, stbl)) or
            (symbolp(expr) and (not (stbl is None)) and al_equal(stbl.get(("__cpp_ltype_" + s)), "bool"))):
            return s
        elif al_truthy(xar_cpp_expr_is_list_p(expr, env, stbl)):
            return ("(!al_list_empty(" + s + "))")
        else:
            return ("al_truthy(" + s + ")")

# Return capped C++20 2-space indentation (<= 200 levels) for chained `al_and`/`al_or` assembly.
# local
def xar_cpp_andor_pad(depth: int) -> str:
    return xar_cpp_indent((200 if (depth > 200) else depth))

# Find the index right after the last non-static-bool operand for C++20 `and`/`or` (O(N), tail-recursive).
# local
def xar_cpp_andor_bt_start(xs, env, stbl, idx: int, last_nb: int) -> int:
    if (not pairp(xs)):
        return al_wrap((last_nb + 1))
    else:
        nxt = (last_nb if al_truthy(xar_cpp_static_bool_p(head(xs), env, stbl)) else idx)
        return xar_cpp_andor_bt_start(tail(xs), env, stbl, al_wrap((idx + 1)), nxt)

# Assemble outer multiline C++20 `al_and`/`al_or` frames in O(N) with a single `bytes-concat`.
# local
def xar_cpp_andor_ml(fn: str, frames, acc: str, depth: int, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> str:
    if (frames is None):
        mid = xar_indent_cont(acc, xar_cpp_andor_pad(depth))
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    else:
        fr = head(frames)
        first_s = fr[0]
        cap = fr[1]
        p0 = xar_cpp_andor_pad(depth)
        p1 = xar_cpp_andor_pad(al_wrap((depth + 1)))
        p2 = xar_cpp_andor_pad(al_wrap((depth + 2)))
        pfx = (fn + "(\n" + p1 + xar_indent_cont(first_s, p1) + ",\n" + p1 + cap + "() -> AlVal {\n" + p2 + "return ")
        sfx = (";\n" + p1 + "}\n" + p0 + ")")
        return xar_cpp_andor_ml(fn, tail(frames), acc, al_wrap((depth + 2)), cons(pfx, rev_pfxs), cons(sfx, sfxs))

# Fold inner C++20 `al_and`/`al_or` frames inline while <= 92 chars with no newline, then assemble in O(N).
# local
def xar_cpp_andor_fold(fn: str, frames, acc: str) -> str:
    if (frames is None):
        return acc
    else:
        fr = head(frames)
        first_s = fr[0]
        cap = fr[1]
        can_in = (al_bool((al_len(acc) <= 92)) and al_bool((string_find(acc, "\n", 0) < 0)))
        inline = (
            (fn + "(" + first_s + ", " + cap + "() -> AlVal { return " + acc + "; })")
            if al_truthy(can_in)
            else ""
        )
        if (al_truthy(can_in) and (al_len(inline) <= 92) and (string_find(inline, "\n", 0) < 0)):
            return xar_cpp_andor_fold(fn, tail(frames), inline)
        else:
            return xar_cpp_andor_ml(fn, reverse(frames), acc, 0, None, None)

# Tail-recursively collect C++20 `al_and`/`al_or` operand frames left-to-right up to any static-bool suffix.
# local
def xar_cpp_andor_collect(hn, fn: str, args, env, stbl, idx: int, bt_start: int, frames) -> str:
    if (not pairp(tail(args))):
        return xar_cpp_andor_fold(fn, frames, xar_cpp_render_expr(head(args), env, stbl))
    elif (idx >= bt_start):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        tail_s = xar_fmt_bin_chain(vals, ("&&" if al_equal(hn, "and") else "||"), "  ", 92)
        return xar_cpp_andor_fold(fn, frames, tail_s)
    else:
        cap = xar_cpp_cap_ref(stbl)
        stbl_in = xar_cpp_stbl_in_fn(stbl)
        first_s = xar_cpp_render_expr(head(args), env, stbl)
        return xar_cpp_andor_collect(hn, fn, tail(args), env, stbl_in, al_wrap((idx + 1)), bt_start, cons([first_s, cap], frames))

# Render value-producing `and`/`or` in C++20, using native `&&`/`||` when statically boolean and lazy `al_and`/`al_or` otherwise.
def xar_cpp_render_andor(hn, args, env, stbl):
    if (not pairp(args)):
        if al_equal(hn, "and"):
            return "true"
        else:
            return "nullptr"
    elif (not pairp(tail(args))):
        return xar_cpp_render_expr(head(args), env, stbl)
    else:
        stbl_in = xar_cpp_stbl_in_fn(stbl)
        bt_in = xar_cpp_andor_bt_start(tail(args), env, stbl_in, 1, 0)
        bt_start = (
            0
            if (al_num_eq(bt_in, 1) and al_truthy(xar_cpp_static_bool_p(head(args), env, stbl)))
            else bt_in
        )
        return xar_cpp_andor_collect(hn, ("al_and" if al_equal(hn, "and") else "al_or"), args, env, stbl, 0, bt_start, None)

# Map Alien arithmetic, bitwise, and comparison primitives to their corresponding C++20 infix operator tokens.
def xar_cpp_infix_op(hn):
    if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
        return "+"
    elif (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
        return "-"
    elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
        return "*"
    elif (al_equal(hn, "/") or al_equal(hn, "fx/") or al_equal(hn, "f64/")):
        return "/"
    elif (al_equal(hn, "mod") or al_equal(hn, "fxmod") or al_equal(hn, "rem") or al_equal(hn, "%")):
        return "%"
    elif (al_equal(hn, "fxand") or al_equal(hn, "bit-and")):
        return "&"
    elif (al_equal(hn, "fxor") or al_equal(hn, "bit-or")):
        return "|"
    elif (al_equal(hn, "fxxor") or al_equal(hn, "bit-xor")):
        return "^"
    elif (al_equal(hn, "fxshl") or al_equal(hn, "shl") or al_equal(hn, "bit-shl")):
        return "<<"
    elif (al_equal(hn, "fxshr") or al_equal(hn, "shr") or al_equal(hn, "bit-shr")):
        return ">>"
    elif (al_equal(hn, "<") or al_equal(hn, "fx<") or al_equal(hn, "f64<")):
        return "<"
    elif (al_equal(hn, "<=") or al_equal(hn, "fx<=") or al_equal(hn, "f64<=")):
        return "<="
    elif (al_equal(hn, ">") or al_equal(hn, "fx>") or al_equal(hn, "f64>")):
        return ">"
    elif (al_equal(hn, ">=") or al_equal(hn, "fx>=") or al_equal(hn, "f64>=")):
        return ">="
    elif (al_equal(hn, "=") or al_equal(hn, "fx=") or al_equal(hn, "f64=")):
        return "=="
    elif (al_equal(hn, "!=") or al_equal(hn, "fx!=") or al_equal(hn, "f64!=") or al_equal(hn, "/=")):
        return "!="
    else:
        return None

# Check whether a C++20 infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
def xar_cpp_cmp_op_p(op):
    return (
        al_equal(op, "<") or
        (
            al_equal(op, "<=") or
            (al_equal(op, ">") or (al_equal(op, ">=") or (al_equal(op, "==") or al_equal(op, "!="))))
        )
    )

# Check whether every AST argument in a list is a side-effect-free atom (literal or symbol).
def xar_cpp_all_atoms_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif al_truthy((
        lambda a:
            (
                al_bool((a is None)) or
                (al_eq(a, True) or (numberp(a) or (f64p(a) or (stringp(a) or symbolp(a)))))
            )
    )(head(xs))):
        return xar_cpp_all_atoms_p(tail(xs))
    else:
        return None

# Bind each operand of a 3+ arg comparison once into `xar_cN` temporaries so non-trivial operands are never evaluated twice.
def xar_cpp_cmp_bind_loop(vals, idx, env, acc_decls, acc_nms):
    if (vals is None):
        return (bytes_concat(reverse(acc_decls)), reverse(acc_nms))
    else:
        nm, env2 = xar_cpp_env_alloc(string_to_symbol(("xar_c" + str(idx))), env)
        return xar_cpp_cmp_bind_loop(tail(vals), al_wrap((idx + 1)), env2, cons(("const auto " + nm + " = " + head(vals) + "; "), acc_decls), cons(nm, acc_nms))

# Render a 3+ operand comparison, evaluating non-trivial operands once inside a single-eval IIFE.
def xar_cpp_render_cmp_chain_safe(op, args, vals, env, stbl):
    if al_truthy(xar_cpp_all_atoms_p(args)):
        return xar_cpp_render_cmp_chain(op, vals, None)
    else:
        decls, nms = xar_cpp_cmp_bind_loop(vals, 0, env, None, None)
        return (xar_cpp_cap_ref(stbl) + "() -> bool { " + decls + "return " + xar_cpp_render_cmp_chain(op, nms, None) + "; }()")

# Render an Alien infix call in C++20 with UB-free floored `al_div`/`al_mod`, masked `al_shl`/`al_shr`, unsigned-wrapping `fx*`, and single-eval comparisons.
def xar_cpp_render_infix(hn, args, env, stbl):
    op = xar_cpp_infix_op(hn)
    n = xar_proper_list_len(args)
    if al_num_eq(n, 0):
        if (al_equal(hn, "+") or al_equal(hn, "fx+")):
            return "int64_t{0}"
        elif al_equal(hn, "f64+"):
            return "0.0"
        elif (al_equal(hn, "*") or al_equal(hn, "fx*")):
            return "int64_t{1}"
        elif al_equal(hn, "f64*"):
            return "1.0"
        else:
            return (xar_cpp_sanitize_ident(hn, xar_env_kw(env)) + "()")
    elif al_num_eq(n, 1):
        a0 = xar_cpp_render_expr(head(args), env, stbl)
        if al_equal(hn, "f64-"):
            return ("(-" + xar_cpp_wrap_recv(a0) + ")")
        elif al_equal(hn, "fx-"):
            return ("al_fx_neg(" + a0 + ")")
        elif al_equal(hn, "-"):
            return ("al_neg(" + a0 + ")")
        elif (al_equal(hn, "+") or
            al_equal(hn, "fx+") or
            al_equal(hn, "f64+") or
            al_equal(hn, "*") or
            al_equal(hn, "fx*") or
            al_equal(hn, "f64*")):
            return a0
        else:
            return (xar_cpp_sanitize_ident(hn, xar_env_kw(env)) + "(" + a0 + ")")
    elif al_equal(hn, "/"):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_div", tail(vals), head(vals))
    elif al_equal(hn, "fx/"):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_fx_div", tail(vals), head(vals))
    elif (al_equal(hn, "mod") or al_equal(hn, "fxmod") or al_equal(hn, "%")):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_mod", tail(vals), head(vals))
    elif (al_equal(hn, "fxshl") or al_equal(hn, "shl") or al_equal(hn, "bit-shl")):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_shl", tail(vals), head(vals))
    elif (al_equal(hn, "fxshr") or al_equal(hn, "shr") or al_equal(hn, "bit-shr")):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_shr", tail(vals), head(vals))
    elif al_equal(hn, "fx+"):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_fx_add", tail(vals), head(vals))
    elif al_equal(hn, "fx-"):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_fx_sub", tail(vals), head(vals))
    elif al_equal(hn, "fx*"):
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return xar_render_helper_fold("al_fx_mul", tail(vals), head(vals))
    elif (al_truthy(xar_cpp_cmp_op_p(op)) and (n >= 3)):
        return xar_cpp_render_cmp_chain_safe(op, args, xar_cpp_render_expr_list(args, env, stbl, None), env, stbl)
    else:
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        return ("(" + string_join(vals, (" " + op + " ")) + ")")

# Pair alternating key/value C++20 expressions into `{k, v}` entries for a map initializer list.
def xar_cpp_render_map_pairs(vals: XarStrlist, acc: XarStrlist) -> XarStrlist:
    if (vals is None):
        return reverse(acc)
    else:
        k = head(vals)
        v = al_list_head_or(tail(vals), "nullptr")
        rem = (tail(tail(vals)) if pairp(tail(vals)) else None)
        return xar_cpp_render_map_pairs(rem, cons(("{" + k + ", " + v + "}"), acc))

# Render `(map k1 v1 ...)` as a C++20 `AlMap{{k1, v1}, ...}` initializer expression.
def xar_cpp_render_map_expr(args, env, stbl):
    if (args is None):
        return "AlMap{}"
    else:
        vals = xar_cpp_render_expr_list(args, env, stbl, None)
        pairs = xar_cpp_render_map_pairs(vals, None)
        return xar_fmt_delim("AlMap{", "}", pairs, "  ", True, 88)

# Return the unqualified trailing identifier after the last `::` in a C++20 qualified name.
def xar_cpp_short_type_name(s):
    if (not stringp(s)):
        return ""
    else:
        pos = xar_cpp_last_colons(s, 0, al_len(s), -1)
        if (pos < 0):
            return s
        else:
            return al_sub(s, al_wrap((pos + 2)), al_len(s))

# Find the last `::` offset in string `s`, or -1 if absent.
def xar_cpp_last_colons(s, i, n, last):
    if (al_wrap((i + 1)) >= n):
        return last
    elif (al_num_eq(al_at(s, i), 58) and al_num_eq(al_at(s, al_wrap((i + 1))), 58)):
        return xar_cpp_last_colons(s, al_wrap((i + 2)), n, i)
    else:
        return xar_cpp_last_colons(s, al_wrap((i + 1)), n, last)

# Test whether C++20 type string `lt` matches `tname` (qualified or unqualified, optionally instantiated with `<...>`).
def xar_cpp_type_matches_p(lt, tname):
    if (not (stringp(lt) and stringp(tname))):
        return None
    else:
        short = xar_cpp_short_type_name(tname)
        return (
            True
            if al_equal(lt, tname)
            else al_or(
                (string_eq_at(lt, 0, (tname + "<")) if (al_len(lt) > al_len(tname)) else None),
                lambda: (
                    True
                    if al_equal(lt, short)
                    else (string_eq_at(lt, 0, (short + "<")) if (al_len(lt) > al_len(short)) else None)
                )
            )
        )

# Extract `<T1, ...>` from `lt` against either qualified `tname` or its unqualified short name.
def xar_cpp_extract_targs_any(lt, tname):
    t1 = xar_cpp_extract_targs(lt, tname)
    if (al_len(t1) > 0):
        return t1
    else:
        return xar_cpp_extract_targs(lt, xar_cpp_short_type_name(tname))

# Build a default `<AlVal, ...>` template argument list of arity `n` for uninstantiated zero-field generic variants.
def xar_cpp_default_targs_loop(n, acc):
    if (n <= 0):
        return ("<" + string_join(acc, ", ") + ">")
    else:
        return xar_cpp_default_targs_loop(al_wrap((n - 1)), cons("AlVal", acc))

# Map generic ADT type parameter names (`tps`) to concrete C++20 type argument strings (`targs`).
def xar_cpp_zip_tmap(tps, targs, acc):
    if ((tps is None) or (targs is None)):
        return acc
    else:
        return xar_cpp_zip_tmap(tail(tps), tail(targs), map_put(acc, head(tps), head(targs)))

# Render ADT constructor field expressions while propagating substituted concrete field types into nested constructors and `if`s, preventing move-ctor hijacking on 1-field self-nested variants.
def xar_cpp_render_adt_fields(ctor_hn, is_unary, args, ftys, tmap, env, stbl, acc):
    if (args is None):
        return reverse(acc)
    elif pairp(args):
        a = head(args)
        ft = (head(ftys) if pairp(ftys) else None)
        rem_ft = (tail(ftys) if pairp(ftys) else None)
        exp_f = (None if (ft is None) else (tmap.get(string_downcase(str(ft))) if (symbolp(ft) and (not (tmap is None)) and (string_downcase(str(ft)) in tmap)) else (xar_cpp_render_type_tp(ft, xar_env_kw(env), env, stbl, tmap) if (not (tmap is None)) else xar_cpp_render_type(ft, xar_env_kw(env), env, stbl))))
        s0 = (
            xar_cpp_render_typed_expr(a, exp_f, env, stbl)
            if (stringp(exp_f) and (al_len(exp_f) > 0))
            else xar_cpp_render_expr(a, env, stbl)
        )
        s = (
            (exp_f + "(" + s0 + ")")
            if (al_truthy(is_unary) and
                stringp(exp_f) and
                (al_len(exp_f) > 0) and
                pairp(a) and
                symbolp(head(a)) and
                al_equal(str(head(a)), ctor_hn))
            else s0
        )
        return xar_cpp_render_adt_fields(ctor_hn, None, tail(args), rem_ft, tmap, env, stbl, cons(s, acc))
    else:
        return reverse(cons(xar_cpp_render_expr(args, env, stbl), acc))

# Render an ADT variant constructor call as a C++20 aggregate brace initialization `Variant<T>{args...}`.
def xar_cpp_render_adt_lit_ty(hn, args, env, stbl, exp_ty):
    ak, _bk, _m, _tm = xar_resolve_adt_var(hn, env, stbl)
    kw = xar_env_kw(env)
    vname0 = xar_cpp_adt_vname(hn, env, stbl, kw)
    adt_tname = (stbl.get(("__cpp_vgeneric_" + ak)) if ((not (ak is None)) and (not (stbl is None))) else None)
    tarity = (stbl.get(("__cpp_vtarity_" + ak)) if ((not (ak is None)) and (not (stbl is None))) else None)
    targs0 = (
        xar_cpp_extract_targs_any(exp_ty, adt_tname)
        if (not (adt_tname is None))
        else xar_cpp_extract_targs_any(exp_ty, vname0)
    )
    vinfo = (stbl.get(("__cpp_vinfo_" + ak)) if ((not (ak is None)) and (not (stbl is None))) else None)
    tmap = (
        xar_cpp_zip_tmap(head(vinfo), xar_cpp_split_targs(targs0), {})
        if ((not (vinfo is None)) and (al_len(targs0) > 0))
        else None
    )
    ftys = (None if (vinfo is None) else tail(vinfo))
    is_u = (pairp(args) and al_bool((tail(args) is None)))
    vals = (
        xar_cpp_render_adt_fields(hn, is_u, args, ftys, tmap, env, stbl, None)
        if ((not (ftys is None)) and (not (args is None)))
        else xar_cpp_render_expr_list(args, env, stbl, None)
    )
    targs = (
        xar_cpp_default_targs_loop(tarity, None)
        if (al_num_eq(al_len(targs0), 0) and (vals is None) and numberp(tarity) and (tarity > 0))
        else targs0
    )
    vname = (vname0 + targs)
    if (vals is None):
        return (vname + "{}")
    else:
        return (vname + "{" + string_join(vals, ", ") + "}")

# Overlay a callee module's declared names into `env`'s unqualified import map so cross-module parameter types qualify properly.
def xar_cpp_env_for_callee_mod(env, callee_mod, stbl):
    if ((callee_mod is None) or (stbl is None) or al_equal(callee_mod, xar_env_curmod(env))):
        return env
    else:
        mdefs = stbl.get(("__mod_defs_" + callee_mod))
        if (mdefs is None):
            return env
        else:
            uq0 = (lambda m: ({} if (m is None) else m))(xar_env_unqual(env))
            uq1 = xar_env_add_keys(uq0, callee_mod, map_keys(mdefs))
            return xar_env_with_mod(env, xar_env_curmod(env), xar_env_aliases(env), uq1)

# Test whether a type AST expression mentions any generic type parameter in `tpset` (so call sites never emit unbound callee type params).
def xar_cpp_ty_mentions_tpset_p(ty, tpset):
    if (tpset is None):
        return None
    elif symbolp(ty):
        _b, nm = xar_strip_bang(string_downcase(str(ty)))
        return al_bool((nm in tpset))
    elif pairp(ty):
        return al_or(
            xar_cpp_ty_mentions_tpset_p(head(ty), tpset),
            lambda: xar_cpp_ty_mentions_tpset_p(tail(ty), tpset)
        )
    else:
        return None

# Render function call arguments in C++20 while propagating expected parameter types into `nil`, tuples, lists, and generic ADT constructors.
def xar_cpp_render_call_args(xs, ptys, callee_tpset, env, ty_env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        a = head(xs)
        et0 = (head(ptys) if pairp(ptys) else None)
        rem_pt = (tail(ptys) if pairp(ptys) else None)
        et_head = (string_downcase(str(head(et0))) if (pairp(et0) and symbolp(head(et0))) else "")
        et_is_tup = al_equal(et_head, "tuple")
        nil_generic = (
            (
                (
                    ("{}" if (al_equal(et_head, "list") or
                        al_equal(et_head, "vec") or
                        al_equal(et_head, "pvec") or
                        al_equal(et_head, "map")) else ("std::nullopt" if al_equal(et_head, "?") else None))
                    if al_truthy(xar_cpp_ty_mentions_tpset_p(et0, callee_tpset))
                    else None
                )
                if (not (et0 is None))
                else None
            )
            if (a is None)
            else None
        )
        str_to_tparam = (
            (xar_cpp_ty_mentions_tpset_p(et0, callee_tpset) if (not (et0 is None)) else None)
            if stringp(a)
            else None
        )
        et = (
            None
            if ((not (et0 is None)) and
                (not al_truthy(et_is_tup)) and
                al_truthy(xar_cpp_ty_mentions_tpset_p(et0, callee_tpset)))
            else et0
        )
        et_str = (None if (et is None) else xar_cpp_render_type(et, xar_env_kw(env), ty_env, stbl))
        s = (nil_generic if stringp(nil_generic) else (("std::string(" + xar_cpp_escape_str(a) + ")") if al_truthy(str_to_tparam) else (xar_cpp_render_typed_expr(a, et_str, env, stbl) if (stringp(et_str) and (al_len(et_str) > 0)) else xar_cpp_render_expr(a, env, stbl))))
        return xar_cpp_render_call_args(tail(xs), rem_pt, callee_tpset, env, ty_env, stbl, cons(s, acc))
    else:
        return reverse(cons(xar_cpp_render_expr(xs, env, stbl), acc))

# Check whether an expression produces a boxed `AlBox<T>` value (either a boxed struct accessor call or a local var with `AlBox<` type).
def xar_cpp_expr_is_boxed_p(arg, env, stbl):
    if (stbl is None):
        return None
    elif symbolp(arg):
        s = xar_cpp_env_lookup(str(arg), env, stbl)
        lt = stbl.get(("__cpp_ltype_" + s))
        return (
            al_or(string_eq_at(lt, 0, "AlBox<"), lambda: string_eq_at(lt, 0, "std::shared_ptr<"))
            if stringp(lt)
            else None
        )
    elif (pairp(arg) and symbolp(head(arg)) and al_num_eq(xar_proper_list_len(tail(arg)), 1)):
        bx = stbl.get("__cpp_acc_boxed")
        hn = str(head(arg))
        if ((bx is None) or (not (xar_env_rmap(env).get(hn) is None))):
            return None
        else:
            tmod, mem = xar_resolve_mod_sym(hn, None, env, stbl)
            low = (
                (tmod + "/" + string_downcase(mem))
                if (not (tmod is None))
                else (
                    lambda cm, l0:
                        ((cm + "/" + l0) if ((not (cm is None)) and ((cm + "/" + l0) in bx)) else l0)
                )(xar_env_curmod(env), string_downcase(hn))
            )
            return al_bool((low in bx))
    else:
        return None

# Try to resolve a 1-arg `(struct-field x)` call into idiomatic C++20 member access `x.field` (or `x->field` for `AlBox<T>`).
def xar_cpp_try_struct_acc(hn, arg, env, stbl):
    if ((stbl is None) or (not (xar_env_rmap(env).get(hn) is None))):
        return None
    else:
        accs = stbl.get("__cpp_accs")
        if (accs is None):
            return None
        else:
            tmod, mem = xar_resolve_mod_sym(hn, None, env, stbl)
            low = (
                (tmod + "/" + string_downcase(mem))
                if (not (tmod is None))
                else (
                    lambda cm, l0:
                        ((cm + "/" + l0) if ((not (cm is None)) and ((cm + "/" + l0) in accs)) else l0)
                )(xar_env_curmod(env), string_downcase(hn))
            )
            fld = accs.get(low)
            if stringp(fld):
                op = ("->" if al_truthy(xar_cpp_expr_is_boxed_p(arg, env, stbl)) else ".")
                return (xar_cpp_wrap_recv(xar_cpp_render_expr(arg, env, stbl)) + op + fld)
            else:
                return None

# Try to resolve a 1-arg `(struct-p x)` or `(variant-p x)` predicate call into `al_is<Type>(x)` with proper namespace qualification.
def xar_cpp_try_type_pred(hn, arg, env, stbl):
    if ((stbl is None) or (not (xar_env_rmap(env).get(hn) is None))):
        return None
    else:
        preds = stbl.get("__cpp_preds")
        if (preds is None):
            return None
        else:
            tmod, mem = xar_resolve_mod_sym(hn, None, env, stbl)
            cm = xar_env_curmod(env)
            low = (
                (tmod + "/" + string_downcase(mem))
                if (not (tmod is None))
                else (
                    lambda l0:
                        ((cm + "/" + l0) if ((not (cm is None)) and ((cm + "/" + l0) in preds)) else l0)
                )(string_downcase(hn))
            )
            entry = preds.get(low)
            if pairp(entry):
                pm = head(entry)
                pshort = tail(entry)
                tname = (
                    pshort
                    if ((pm is None) or ((not (cm is None)) and al_equal(cm, pm)))
                    else (xar_cpp_fmt_mod_path(pm, xar_env_kw(env)) + "::" + pshort)
                )
                return ("al_is<" + tname + ">(" + xar_cpp_render_expr(arg, env, stbl) + ")")
            else:
                return None

# Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda returning `ret-ty` (`AlVal` or `std::tuple<AlVal, ...>`).
def xar_cpp_render_iife_ret(expr, ret_ty, multi_ret, env, stbl):
    cap = xar_cpp_cap_ref(stbl)
    rmode = ("ret-typed" if al_truthy(multi_ret) else "ret")
    stbl_any = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", (ret_ty if al_truthy(multi_ret) else None))
    bstr = xar_cpp_render_stmts([expr], rmode, 1, env, stbl_any, multi_ret, None)
    return (cap + "() -> " + ret_ty + " {\n" + bstr + "}()")

# Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda (`[&]` locally, `[]` at namespace scope).
def xar_cpp_render_iife(expr, env, stbl):
    return xar_cpp_render_iife_ret(expr, "AlVal", None, env, stbl)

# Check whether any `setq` inside `forms` mutates a symbol in `outer-rmap` that is not shadowed by `local-set`.
def xar_cpp_mutates_outer_p(forms, outer_rmap, local_set):
    if (not pairp(forms)):
        return None
    elif (symbolp(head(forms)) and
        (al_eq(head(forms), sym("quote")) or al_eq(head(forms), sym("quasiquote")))):
        return None
    elif (symbolp(head(forms)) and
        al_eq(head(forms), sym("setq")) and
        pairp(tail(forms)) and
        symbolp(head(tail(forms)))):
        nm = str(head(tail(forms)))
        if ((nm in outer_rmap) and (not (nm in local_set))):
            return True
        else:
            return xar_cpp_mutates_outer_p(tail(tail(forms)), outer_rmap, local_set)
    else:
        return al_or(
            xar_cpp_mutates_outer_p(head(forms), outer_rmap, local_set),
            lambda: xar_cpp_mutates_outer_p(tail(forms), outer_rmap, local_set)
        )

# Extract raw parameter name strings into a set for checking whether a lambda mutates outer captured variables.
def xar_cpp_param_raw_set(ps, is_macro, acc):
    if (ps is None):
        return acc
    elif (pairp(ps) and symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        if pairp(tail(ps)):
            sym_2, _ht, _ty, _hp, _pr = xar_split_typed_param(head(tail(ps)))
            if symbolp(sym_2):
                return map_put(acc, str(sym_2), True)
            else:
                return acc
        else:
            return acc
    elif pairp(ps):
        sym_2, _ht, _ty, _hp, _pr = xar_split_typed_param(head(ps))
        return xar_cpp_param_raw_set(tail(ps), is_macro, (map_put(acc, str(sym_2), True) if symbolp(sym_2) else acc))
    elif symbolp(ps):
        return map_put(acc, str(ps), True)
    else:
        return acc

# Render a `(lambda ((x T) y) [-> RetType] body...)` form as a C++20 `[=](...)` lambda (`[]` at namespace scope, `[&]` only when mutating outer vars via `setq`).
def xar_cpp_render_lambda_expr(params, rest, env, stbl):
    has_ret, raw_ret, body = xar_split_defun_body(rest)
    pnames, ptypes, has_rest, _preqs, _uniqs, env2 = xar_cpp_bind_params(params, None, env, stbl)
    ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, xar_eff_tpset(None, stbl), xar_env_to_mod_ctx(env))
    if al_truthy(has_ret)
    else (None, None, None)
)
    kw = xar_env_kw(env)
    b1 = ([None] if (body is None) else body)
    muts0 = (None if (stbl is None) else stbl.get("__cpp_muts"))
    lam_muts = (xar_cpp_collect_muts(b1, {}) if (muts0 is None) else muts0)
    pm_set = (None if (params is None) else xar_cpp_param_raw_set(params, None, {}))
    need_ref = (
        (
            (
                xar_cpp_mutates_outer_p(b1, xar_env_rmap(env), ({} if (pm_set is None) else pm_set))
                if (al_len(map_keys(lam_muts)) > 0)
                else None
            )
            if (not (lam_muts is None))
            else None
        )
        if al_truthy(xar_cpp_in_fn_p(stbl))
        else None
    )
    cap = ("[]" if (not al_truthy(xar_cpp_in_fn_p(stbl))) else ("[&]" if al_truthy(need_ref) else "[=]"))
    used_syms = ({} if (pm_set is None) else xar_cpp_collect_form_refs_in(b1, pm_set, {}))
    pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, None)
    multi_ret = (xar_cpp_multi_ret_ty_p(ret_ty_expr) if al_truthy(has_ret) else None)
    ret_ann = (
        xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env2, stbl, None)
        if al_truthy(has_ret)
        else "AlVal"
    )
    ret_mode = ("ret" if (al_equal(ret_ann, "AlVal") or al_num_eq(al_len(ret_ann), 0)) else "ret-typed")
    stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, xar_cpp_stbl_in_fn(stbl))
    stbl_fn = xar_cpp_record_param_lists(pnames, params, None, env2, stbl_fn0)
    stbl_m = map_put(stbl_fn, "__cpp_muts", (None if al_num_eq(al_len(map_keys(lam_muts)), 0) else lam_muts))
    stbl_body = (
        map_put(stbl_m, "__cpp_cur_ret_ty", ret_ann)
        if (al_equal(ret_mode, "ret-typed") and (not al_truthy(multi_ret)))
        else map_put(stbl_m, "__cpp_cur_ret_ty", None)
    )
    bstr = xar_cpp_render_stmts(b1, ret_mode, 1, env2, stbl_body, multi_ret, None)
    return (cap + "(" + pstr + ") -> " + ret_ann + " {\n" + bstr + "}")

# Check whether an expression unconditionally yields `int64_t` regardless of operand types so matching `if` branches can emit bare `?:`.
def xar_cpp_static_int_expr_p(e, env):
    if numberp(e):
        return (al_bool((e <= 9223372036854775807)) and al_bool((e >= -9223372036854775808)))
    elif (pairp(e) and symbolp(head(e))):
        hn = str(head(e))
        return (
            al_bool((xar_env_rmap(env).get(hn) is None)) and
            (
                al_equal(hn, "len") or
                (
                    al_equal(hn, "string-length") or
                    (
                        al_equal(hn, "vec-len") or
                        (
                            al_equal(hn, "i64-vec-len") or
                            (
                                al_equal(hn, "i32-vec-len") or
                                (
                                    al_equal(hn, "u8-vec-len") or
                                    (
                                        al_equal(hn, "string-find") or
                                        (
                                            al_equal(hn, "bytes-find-byte") or
                                            (
                                                al_equal(hn, "bytes-skip-ws") or
                                                (al_equal(hn, "bytes-u32-at") or (al_equal(hn, "int") or al_equal(hn, "f64->int")))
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

# Infer a statically known non-`AlVal` C++20 type for `e` when guaranteed identical across branches (preventing `AlVal` ternary ambiguity).
def xar_cpp_static_ty(e, env, stbl):
    if al_truthy(xar_cpp_static_int_expr_p(e, env)):
        return "int64_t"
    elif al_truthy(xar_cpp_static_bool_p(e, env, stbl)):
        return "bool"
    elif f64p(e):
        return "double"
    elif (pairp(e) and al_eq(head(e), sym("quote")) and symbolp(head(tail(e)))):
        return "AlSym"
    elif (symbolp(e) and (not (e is None)) and (not al_eq(e, True)) and (not (stbl is None))):
        lt = xar_cpp_resolve_alias(stbl.get(("__cpp_ltype_" + xar_cpp_env_lookup(str(e), env, stbl))), env, stbl)
        if (stringp(lt) and
            (not al_equal(lt, "AlVal")) and
            (not al_equal(lt, "auto")) and
            (not al_truthy(string_eq_at(lt, 0, "AlBox<")))):
            return lt
        else:
            return None
    else:
        return None

# Check whether two simple inline `if` branches have guaranteed-identical non-`AlVal` C++20 types safe for bare `?:`.
def xar_cpp_ternary_same_kind_p(a, b, env, stbl):
    return (
        True
        if (stringp(a) and stringp(b))
        else (
            lambda ta, tb:
                (stringp(ta) and (stringp(tb) and al_equal(ta, tb)))
        )(xar_cpp_static_ty(a, env, stbl), xar_cpp_static_ty(b, env, stbl))
    )

# Render each element of a `(vec ...)` expression using matching tuple element types when known.
def xar_cpp_render_tuple_args(xs, etys, env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        et = (head(etys) if pairp(etys) else None)
        rem_et = (tail(etys) if pairp(etys) else None)
        s = (
            xar_cpp_render_typed_expr(head(xs), et, env, stbl)
            if (stringp(et) and (al_len(et) > 0))
            else xar_cpp_render_expr(head(xs), env, stbl)
        )
        return xar_cpp_render_tuple_args(tail(xs), rem_et, env, stbl, cons(s, acc))
    else:
        return reverse(cons(xar_cpp_render_expr(xs, env, stbl), acc))

# Render a C++20 expression in typed value/return position, adapting `nil`, `bool`, strings, lists, tuples, pairs, optional narrowing, and generic ADT constructors.
def xar_cpp_render_typed_expr(expr, rty, env, stbl):
    rty_res = xar_cpp_resolve_alias(rty, env, stbl)
    is_opt = (string_eq_at(rty_res, 0, "std::optional<") if stringp(rty_res) else None)
    is_vec = (string_eq_at(rty_res, 0, "std::vector<") if stringp(rty_res) else None)
    is_map = (
        (True if al_equal(rty_res, "AlMap") else string_eq_at(rty_res, 0, "std::unordered_map<"))
        if stringp(rty_res)
        else None
    )
    is_pair = (string_eq_at(rty_res, 0, "std::pair<") if stringp(rty_res) else None)
    tup_ets = xar_cpp_tuple_elem_tys(rty_res)
    if ((expr is None) and al_truthy(is_opt)):
        return "std::nullopt"
    elif ((expr is None) and al_equal(rty_res, "bool")):
        return "false"
    elif ((expr is None) and (al_truthy(is_vec) or al_truthy(is_map))):
        return "{}"
    elif (al_truthy(is_map) and
        pairp(expr) and
        symbolp(head(expr)) and
        ((al_equal(str(head(expr)), "make-map") and (tail(expr) is None)) or
            (al_equal(str(head(expr)), "map") and (tail(expr) is None)))):
        return "{}"
    elif (al_equal(rty_res, "bool") and
        (not (pairp(expr) and symbolp(head(expr)) and al_truthy(xar_cpp_compound_form_p(expr))))):
        return xar_cpp_render_cond(expr, env, stbl)
    elif ((not (tup_ets is None)) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_truthy(xar_str_eq2(str(head(expr)), "vec", "__xa_vec_lit"))):
        vals = xar_cpp_render_tuple_args(tail(expr), tup_ets, env, stbl, None)
        return xar_fmt_delim("std::make_tuple(", ")", vals, "  ", None, 88)
    elif (al_truthy(is_pair) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_equal(str(head(expr)), "cons") and
        al_num_eq(xar_proper_list_len(tail(expr)), 2)):
        return (rty + "{" + xar_cpp_render_expr(head(tail(expr)), env, stbl) + ", " + xar_cpp_render_expr(head(tail(tail(expr))), env, stbl) + "}")
    elif (al_truthy(is_vec) and
        pairp(expr) and
        symbolp(head(expr)) and
        (al_equal(str(head(expr)), "list") or
            al_equal(str(head(expr)), "vec") or
            al_equal(str(head(expr)), "__xa_vec_lit"))):
        vals = xar_cpp_render_expr_list(tail(expr), env, stbl, None)
        if (vals is None):
            return (rty + "{}")
        else:
            return xar_fmt_delim((rty + "{"), "}", vals, "  ", True, 88)
    elif (al_equal(rty_res, "std::string") and
        pairp(expr) and
        symbolp(head(expr)) and
        al_equal(str(head(expr)), "if") and
        (xar_proper_list_len(tail(expr)) >= 2)):
        args = tail(expr)
        a_th = head(tail(args))
        a_el = (head(tail(tail(args))) if pairp(tail(tail(args))) else None)
        c = xar_cpp_render_cond(head(args), env, stbl)
        th = xar_cpp_render_expr(a_th, env, stbl)
        el = (xar_cpp_render_expr(a_el, env, stbl) if pairp(tail(tail(args))) else "\"\"")
        if (al_truthy(xar_str_contains_p(c, "\n")) or
            al_truthy(xar_str_contains_p(th, "\n")) or
            al_truthy(xar_str_contains_p(el, "\n")) or
            al_truthy(xar_cpp_compound_form_p(a_th)) or
            al_truthy(xar_cpp_compound_form_p(a_el))):
            return xar_cpp_render_expr(expr, env, stbl)
        else:
            return ("(" + c + " ? al_str(" + th + ") : al_str(" + el + "))")
    elif (stringp(rty_res) and
        (al_len(rty_res) > 0) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_truthy(xar_adt_ctor_head_p(str(head(expr)), env, stbl))):
        return xar_cpp_render_adt_lit_ty(str(head(expr)), tail(expr), env, stbl, rty_res)
    elif (stringp(rty_res) and
        (al_len(rty_res) > 0) and
        symbolp(expr) and
        (xar_env_rmap(env).get(str(expr)) is None) and
        al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))):
        return xar_cpp_render_adt_lit_ty(str(expr), None, env, stbl, rty_res)
    elif (stringp(rty_res) and
        (al_len(rty_res) > 0) and
        pairp(expr) and
        symbolp(head(expr)) and
        (not (xar_t15_cpp_generic_targs(str(head(expr)), rty_res, env, stbl) is None))):
        hn = str(head(expr))
        targs = xar_t15_cpp_generic_targs(hn, rty_res, env, stbl)
        fn = xar_cpp_env_lookup(hn, env, stbl)
        vals = xar_cpp_render_expr_list(tail(expr), env, stbl, None)
        return xar_fmt_delim((fn + targs + "("), ")", vals, "  ", None, 88)
    elif (stringp(rty_res) and
        (al_len(rty_res) > 0) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_truthy((
            lambda hn, rc:
                (
                    (
                        al_bool((not al_equal(rc, "AlVal"))) and
                        (al_bool((not al_equal(rc, "auto"))) and al_bool((not al_equal(rc, "void"))))
                    )
                    if al_truthy(al_or(xar_str_eq2(hn, "get", "map-get"), lambda: xar_str_eq2(hn, "get-or", "map-get-or")))
                    else None
                )
        )(str(head(expr)), xar_strip_blk_cmts(rty_res)))):
        return ("al_narrow<" + xar_strip_blk_cmts(rty_res) + ">(" + xar_cpp_render_expr(expr, env, stbl) + ")")
    elif (symbolp(expr) and stringp(rty_res) and (al_len(rty_res) > 0) and (not (stbl is None))):
        v = xar_cpp_render_expr(expr, env, stbl)
        lt0 = xar_cpp_binding_ty(v, stbl)
        lt = xar_cpp_resolve_alias(lt0, env, stbl)
        rty_c = xar_strip_blk_cmts(rty_res)
        lt_c = (xar_strip_blk_cmts(lt) if stringp(lt) else None)
        if ((not al_truthy(is_opt)) and
            (not al_equal(rty_c, "AlVal")) and
            stringp(lt_c) and
            al_truthy(string_eq_at(lt_c, 0, "std::optional<"))):
            if (al_equal(lt_c, "std::optional<>") or al_equal(lt_c, ("std::optional<" + rty_c + ">"))):
                return ("(*" + v + ")")
            else:
                return ("al_narrow<" + rty + ">(" + v + ")")
        elif (al_truthy(is_vec) and
            stringp(lt_c) and
            al_truthy(string_eq_at(lt_c, 0, "std::vector<")) and
            (not al_equal(lt_c, rty_c))):
            return ("al_narrow<" + rty + ">(" + v + ")")
        elif (al_truthy(is_opt) and
            stringp(lt_c) and
            ((al_truthy(string_eq_at(lt_c, 0, "std::optional<")) and
                    (not al_equal(lt_c, "std::optional<>")) and
                    (not al_equal(lt_c, rty_c))) or
                al_equal(lt_c, "AlVal") or
                al_equal(lt_c, "auto"))):
            return ("al_narrow<" + rty + ">(" + v + ")")
        elif (al_equal(lt_c, "auto") and
            (not al_equal(rty_c, "auto")) and
            (not al_equal(rty_c, "void")) and
            (not al_equal(rty_c, "AlVal"))):
            return ("al_narrow<" + rty + ">(" + v + ")")
        else:
            return v
    else:
        return xar_cpp_render_expr(expr, env, stbl)

# Render a C++20 expression in tail return position, propagating the enclosing function's concrete return type.
def xar_cpp_render_ret_expr(expr, env, stbl):
    rty = (None if (stbl is None) else stbl.get("__cpp_cur_ret_ty"))
    s = xar_cpp_render_typed_expr(expr, rty, env, stbl)
    if al_truthy(xar_cpp_ret_needs_narrow_p(expr, rty, s, env, stbl)):
        return ("al_narrow<" + rty + ">(" + s + ")")
    else:
        return s

# Declared C++20 type of a bound name, preferring the `match`-visible local type and falling back to
# the parameter type recorded for the dynamic `AlVal` bindings `match` deliberately skips.
def xar_cpp_binding_ty(nm, stbl):
    if ((stbl is None) or (not stringp(nm))):
        return None
    else:
        lt = stbl.get(("__cpp_ltype_" + nm))
        if stringp(lt):
            return lt
        else:
            return stbl.get(("__cpp_vty_" + nm))

# True when a rendered C++20 type name is a declared alias of a closed union, so its spelling is an
# `AlVal` whose scalar conversions are `explicit` even though the alias name hides that.
def xar_cpp_dyn_alias_p(lt, stbl):
    return (
        (
            (
                lambda tgt:
                    (
                        (
                            lambda c:
                                al_or(
                                    xar_ty_opt_p(c),
                                    lambda: (
                                        pairp(c) and
                                        (
                                            symbolp(head(c)) and
                                            (al_bool((not (head(c) is None))) and al_equal(string_downcase(str(head(c))), "or"))
                                        )
                                    )
                                )
                        )(xar_canon_or_nil_ty(tgt))
                        if (not (tgt is None))
                        else None
                    )
            )(stbl.get(("__type_target_" + string_downcase(lt))))
            if (not (stbl is None))
            else None
        )
        if stringp(lt)
        else None
    )

# True when a tail `return <name>;` needs an explicit `al_narrow<R>` conversion: C++20 declares the
# `AlVal` scalar conversions `explicit` and `std::optional<T>` never converts to `T` at all, so a
# union or nullable binding that a preceding predicate test narrowed would not compile bare.
def xar_cpp_ret_needs_narrow_p(expr, rty, s, env, stbl):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        lambda lt:
                                            (
                                                (
                                                    (
                                                        True
                                                        if al_equal(lt, "auto")
                                                        else al_or(
                                                            string_eq_at(lt, 0, "AlVal"),
                                                            lambda: al_or(string_eq_at(lt, 0, "std::optional<"), lambda: xar_cpp_dyn_alias_p(lt, stbl))
                                                        )
                                                    )
                                                    if (not al_equal(lt, rty))
                                                    else None
                                                )
                                                if stringp(lt)
                                                else None
                                            )
                                    )(xar_cpp_binding_ty(s, stbl))
                                    if al_equal(s, xar_cpp_env_lookup(str(expr), env, stbl))
                                    else None
                                )
                                if symbolp(expr)
                                else None
                            )
                            if (not (expr is None))
                            else None
                        )
                        if (not al_truthy(string_eq_at(rty, 0, "AlVal")))
                        else None
                    )
                    if (not al_equal(rty, "void"))
                    else None
                )
                if (not al_equal(rty, "auto"))
                else None
            )
            if (al_len(rty) > 0)
            else None
        )
        if stringp(rty)
        else None
    )

# Split rendered C++20 call arguments into `k` fixed leading arguments plus one braced
# `{...}` tail, so a call to a variadic `&rest` function matches the single
# `const std::vector<T>&` parameter its rendered signature declares.
def xar_cpp_pack_args_loop(vals, k, acc):
    if (k <= 0):
        return reverse(cons(("{" + string_join(vals, ", ") + "}"), acc))
    else:
        return xar_cpp_pack_args_loop(tail(vals), al_wrap((k - 1)), cons(head(vals), acc))

# Pack a C++20 call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
# calls that supply fewer arguments than the callee's fixed parameters.
def xar_cpp_pack_args(vals, k):
    if ((k < 0) or (xar_proper_list_len(vals) < k)):
        return vals
    else:
        return xar_cpp_pack_args_loop(vals, k, None)

# Render a call to a user-defined function, resolving the callee's prescanned parameter types (in
# callee module scope) so bare ADT variant arguments and variadic `&rest` tails render against the
# signature they target.
def xar_cpp_render_user_call(hn, args, env, stbl):
    fn = xar_cpp_env_lookup(hn, env, stbl)
    ptmap = (None if (stbl is None) else stbl.get("__cpp_fn_ptys"))
    entry = (
        None
        if (ptmap is None)
        else (
            lambda cm:
                (
                    (
                        lambda low:
                            (
                                lambda h1:
                                    (h1 if (not (h1 is None)) else ptmap.get(low))
                            )((None if (cm is None) else ptmap.get((cm + "/" + low))))
                    )(string_downcase(hn))
                    if ((bytes_find_byte(hn, 0, 47) < 0) and
                        al_truthy((
                            lambda uq:
                                (al_bool((uq is None)) or al_bool((not (string_downcase(hn) in uq))))
                        )(xar_env_unqual(env))))
                    else (
                        lambda tmod, mem:
                            (
                                ptmap.get((tmod + "/" + string_downcase(mem)))
                                if (not (tmod is None))
                                else (
                                    lambda low:
                                        (
                                            lambda h1:
                                                (h1 if (not (h1 is None)) else ptmap.get(low))
                                        )((None if (cm is None) else ptmap.get((cm + "/" + low))))
                                )(string_downcase(hn))
                            )
                    )(*(xar_resolve_mod_sym(hn, None, env, stbl)))
                )
        )(xar_env_curmod(env))
    )
    vals0 = (
        xar_cpp_render_expr_list(args, env, stbl, None)
        if (entry is None)
        else (
            lambda ty_env:
                xar_cpp_render_call_args(args, al_at(entry, 2), al_at(entry, 1), env, ty_env, stbl, None)
        )(xar_cpp_env_for_callee_mod(env, al_at(entry, 0), stbl))
    )
    vals = xar_cpp_pack_args(vals0, xar_varfn_call_k(hn, env, stbl, "cpp"))
    return xar_fmt_delim((fn + "("), ")", vals, "  ", None, 88)

# Render an indexed lookup (`at`/`vec-ref`/`nth`), emitting compile-time `al_at_c<K>(c)` for non-negative integer literals (supporting `std::tuple`).
def xar_cpp_render_index_call(fn_dyn, c_ast, i_ast, env, stbl):
    cs = xar_cpp_render_expr(c_ast, env, stbl)
    if (numberp(i_ast) and (i_ast >= 0) and (i_ast <= 64)):
        return ("al_at_c<" + str(i_ast) + ">(" + cs + ")")
    else:
        return (fn_dyn + "(" + cs + ", " + xar_cpp_render_expr(i_ast, env, stbl) + ")")

# Render indexed access and primitive runtime calls before compound expressions.
# local
def xar_cpp_render_primitive_call(expr, hn: str, args, n: int, env, stbl) -> str:
    return xar_cge_m_cond(
        hn,
        n,
        xar_cpp_m_call(args, env, stbl),
        (
            (
                al_equal(hn, "at") or
                (al_equal(hn, "char-code-at") or (al_equal(hn, "byte") or al_equal(hn, "elt")))
            ) and
            al_bool(al_num_eq(n, 2))
        )(xar_cpp_render_index_call("al_at", head(args), head(tail(args)), env, stbl)),
        "al_at_c<0>"(1, "char-code"),
        "al_string_ref"(2, "string-ref"),
        (al_equal(hn, "nth") and al_bool(al_num_eq(n, 2)))(xar_cpp_render_index_call("al_nth", head(args), head(tail(args)), env, stbl)),
        (
            (
                al_equal(hn, "vec-ref") or
                (
                    al_equal(hn, "pvec-ref") or
                    (
                        al_equal(hn, "xa-pvec-ref") or
                        (
                            al_equal(hn, "i64-vec-ref") or
                            (
                                al_equal(hn, "f64-vec-ref") or
                                (al_equal(hn, "f32-vec-ref") or (al_equal(hn, "i32-vec-ref") or al_equal(hn, "u8-vec-ref")))
                            )
                        )
                    )
                )
            ) and
            al_bool(al_num_eq(n, 2))
        )(xar_cpp_render_index_call("al_vec_ref", head(args), head(tail(args)), env, stbl)),
        "al_i64_vec_from_list"(1, "i64-vec-from-list"),
        "al_f64_vec_from_list"(1, "f64-vec-from-list"),
        "al_f32_vec_from_list"(1, "f32-vec-from-list"),
        "al_i32_vec_from_list"(1, "i32-vec-from-list"),
        "al_u8_vec_from_list"(1, "u8-vec-from-list"),
        "al_vec_sum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
        "al_i32_vec_make"(2, "i32-vec-make"),
        "al_i64_vec_make"(2, "i64-vec-make"),
        "al_f64_vec_make"(2, "f64-vec-make"),
        "al_f32_vec_make"(2, "f32-vec-make"),
        "al_u8_vec_make"(2, "u8-vec-make"),
        "al_vec_make"(2, "vec-make"),
        "al_vec_set"(
            3,
            "vec-set",
            "pvec-set",
            "i32-vec-set",
            "i64-vec-set",
            "f64-vec-set",
            "f32-vec-set",
            "u8-vec-set"
        ),
        "al_vec_push"(2, "vec-push", "pvec-push"),
        "al_vec_dot"(2, "i32-vec-dot", "i64-vec-dot", "f64-vec-dot", "f32-vec-dot"),
        "al_u8_vec_find"(3, "u8-vec-find"),
        "al_get"(2, "map-get", "get"),
        "al_map_get_or"(3, "map-get-or", "get-or"),
        "al_map_fold"(3, "map-fold"),
        "al_vec_get_or"(3, "vec-get-or", "pvec-get-or"),
        "al_list_head_or"(2, "list-head-or"),
        "al_has"(2, "map-has", "has"),
        "al_put"(3, "map-put", "put"),
        "al_del"(2, "map-del", "del"),
        "al_map_keys"(1, "map-keys"),
        "al_map_vals"(1, "map-vals"),
        "al_sub"(3, "slice", "substring", "sub", "vec-slice"),
        "al_len"(
            1,
            "string-length",
            "vec-len",
            "pvec-len",
            "xa-pvec-len",
            "map-len",
            "length",
            "slice-len",
            "bytes-len",
            "i64-vec-len",
            "f64-vec-len",
            "f32-vec-len",
            "i32-vec-len",
            "u8-vec-len",
            "len"
        ),
        (xar_str_eq2(hn, "string-append", "cat"))(
            (
                lambda vals:
                    ("std::string{}" if (vals is None) else (head(vals) if (tail(vals) is None) else ("al_cat(" + string_join(vals, ", ") + ")")))
            )(xar_cpp_render_expr_list(args, env, stbl, None))
        ),
        "al_str"(1, "str", "number-to-string", "symbol-to-string", "f64->str", "f64-to-str"),
        "al_sym"(1, "string-to-symbol", "sym"),
        "al_int"(1, "int", "string-to-number", "f64->int", "f64-to-int"),
        "al_f64"(1, "f64", "int->f64", "int-to-f64"),
        "al_is_pair"(1, "pairp"),
        "al_is_vec"(1, "vecp", "pvecp", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
        "al_is_sym"(1, "symbolp"),
        "al_is_str"(1, "stringp"),
        "al_is_int"(1, "numberp"),
        "al_is_f64"(1, "f64p"),
        "al_is_map"(1, "mapp"),
        "al_is_list"(1, "listp"),
        "al_is_future"(1, "futurep"),
        "al_is_pid"(1, "pidp"),
        "al_is_fn"(1, "fnp"),
        "al_reverse"(1, "reverse"),
        (al_equal(hn, "append") and al_bool((n >= 2)))(
            (
                lambda vals:
                    xar_render_helper_fold("al_append", tail(vals), head(vals))
            )(xar_cpp_render_expr_list(args, env, stbl, None))
        ),
        "al_sha256"(1, "sha256"),
        "al_hmac_sha256"(2, "hmac-sha256"),
        "al_member"(2, "member"),
        "al_assoc"(2, "assoc"),
        "al_format_sexp"(1, "format-sexp"),
        "al_string_join"(2, "string-join"),
        "al_string_downcase"(1, "string-downcase"),
        "al_string_find"(3, "string-find"),
        "al_string_eq_at"(3, "string-eq-at"),
        "al_bytes_concat"(1, "bytes-concat"),
        "al_bytes_byte"(1, "bytes-byte"),
        "al_bytes_find_byte"(3, "bytes-find-byte"),
        "al_bytes_skip_ws"(2, "bytes-skip-ws"),
        "al_bytes_scan_atom"(2, "bytes-scan-atom"),
        "al_bytes_u32_at"(2, "bytes-u32-at"),
        "al_bytes_u32"(1, "bytes-u32"),
        "al_bytes_u64"(1, "bytes-u64"),
        "al_bytes_u16"(1, "bytes-u16"),
        "al_bytes_i64"(1, "bytes-i64"),
        "al_bytes_write_file"(2, "bytes-write-file"),
        "al_bytes_read_file"(1, "bytes-read-file"),
        "al_try"(1, "xa-try"),
        "al_parse_lisp"(1, "parse-lisp"),
        "al_try_parse_lisp"(1, "try-parse-lisp", "xa-std-parse-lisp-try"),
        "al_read_file"(1, "read-file", "mmap-file"),
        "al_jit_call"(_gt__eq_(2), "xa-jit-call"),
        "al_write_file"(2, "write-file"),
        "al_write_stdout"(1, "write-stdout"),
        "al_write_stderr"(1, "write-stderr"),
        "al_print_err"(1, "print-err"),
        "al_sys_exec"(2, "sys-exec"),
        "al_sys_time_ns"(0, "sys-time-ns"),
        "al_sys_wall_seconds"(0, "sys-wall-seconds"),
        "al_sys_stat"(1, "sys-stat"),
        "al_sys_argv"(0, "sys-argv"),
        "al_sys_env"(1, "sys-env"),
        "al_sys_mkdir"(1, "sys-mkdir"),
        "al_sys_unlink"(1, "sys-unlink"),
        "al_sys_rmdir"(1, "sys-rmdir"),
        "al_sys_exit"(1, "sys-exit"),
        "al_sys_getpid"(0, "sys-getpid"),
        "al_sys_sleep_ms"(1, "sys-sleep-ms"),
        "al_self"(0, "self"),
        "al_make_pid"(2, "make-pid"),
        "al_spawn"(_gt__eq_(1), "spawn"),
        "al_send"(2, "send"),
        "al_recv"(0, "recv"),
        "al_monitor"(1, "monitor"),
        "al_node_listen"(_gt__eq_(1), "node-listen"),
        "al_node_connect"(_gt__eq_(1), "node-connect"),
        "al_node_send"(_gt__eq_(2), "node-send"),
        "al_pmap"(2, "pmap", "pmap-vec"),
        "al_pfold"(3, "pfold"),
        "al_abs"(1, "abs"),
        "al_min"(2, "min"),
        "al_max"(2, "max"),
        "al_sqrt"(1, "sqrt"),
        "al_floor"(1, "floor"),
        "al_ceil"(1, "ceil"),
        "al_round"(1, "round"),
        "al_print"(1, "print"),
        t(xar_cpp_render_compound_call(expr, hn, args, n, env, stbl))
    )

# Render constructors and compound expressions, falling back to scoped user calls.
# local
def xar_cpp_render_compound_call(expr, hn: str, args, n: int, env, stbl) -> str:
    return xar_cge_m_cond(
        hn,
        n,
        xar_cpp_m_call(args, env, stbl),
        "al_cons"(2, "cons"),
        "al_head"(1, "car"),
        "al_tail"(1, "cdr"),
        "al_head(al_tail("("))")(1, "cadr"),
        "al_tail(al_tail("("))")(1, "cddr"),
        "al_head(al_head("("))")(1, "caar"),
        "al_tail(al_head("("))")(1, "cdar"),
        "al_head(al_tail(al_tail("(")))")(1, "caddr"),
        (al_equal(hn, "list") and al_bool(al_num_eq(n, 0)))("nullptr"),
        (al_equal(hn, "list"))(
            (
                lambda de:
                    (
                        xar_fmt_delim(
                            ("std::vector<" + de + ">{"),
                            "}",
                            xar_cpp_render_expr_list(args, env, stbl, None),
                            "  ",
                            True,
                            88
                        )
                        if (not (de is None))
                        else xar_fmt_delim("al_list(", ")", xar_cpp_render_expr_list(args, env, stbl, None), "  ", None, 88)
                    )
            )(xar_t18b_cpp_dyn_list_elem(args, env, stbl))
        ),
        (al_equal(hn, "vec") or al_equal(hn, "pvec"))(
            (
                lambda de:
                    xar_fmt_delim(
                        ("std::vector<" + ("AlVal" if (de is None) else de) + ">{"),
                        "}",
                        xar_cpp_render_expr_list(args, env, stbl, None),
                        "  ",
                        True,
                        88
                    )
            )(xar_t18b_cpp_dyn_list_elem(args, env, stbl))
        ),
        (al_equal(hn, "make-map") and al_bool(al_num_eq(n, 0)))("AlMap{}"),
        (al_equal(hn, "map"))(xar_cpp_render_map_expr(args, env, stbl)),
        (al_equal(hn, "funcall") and al_bool((n >= 1)))(
            (
                lambda f:
                    (
                        lambda vals0:
                            (
                                lambda rest_vals:
                                    (f + "(" + string_join(rest_vals, ", ") + ")")
                            )(xar_cpp_pack_args(vals0, xar_lamvar_call_k(head(args), stbl)))
                    )(xar_cpp_render_expr_list(tail(args), env, stbl, None))
            )(xar_cpp_wrap_recv(xar_cpp_render_expr(head(args), env, stbl)))
        ),
        (al_equal(hn, "apply") and al_bool(al_num_eq(n, 2)))(
            (
                ("al_vec_from_list(" + xar_cpp_render_expr(head(tail(args)), env, stbl) + ")")
                if (symbolp(head(args)) and
                    al_equal(str(head(args)), "vec") and
                    (xar_env_rmap(env).get("vec") is None))
                else ("al_apply(" + xar_cpp_render_expr(head(args), env, stbl) + ", " + xar_cpp_render_expr(head(tail(args)), env, stbl) + ")")
            )
        ),
        (al_equal(hn, "future") and al_bool((n >= 1)))(
            (
                lambda cap:
                    (
                        lambda stbl_in:
                            (
                                lambda bstr:
                                    ("al_future(" + cap + "() -> AlVal {\n" + bstr + "})")
                            )(xar_cpp_render_stmts(args, "ret", 1, env, stbl_in, None, None))
                    )(map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", None))
            )(xar_cpp_cap_val(stbl))
        ),
        "al_force"(1, "force"),
        (al_equal(hn, "values"))(
            (
                lambda vals:
                    ("nullptr" if (vals is None) else (head(vals) if (tail(vals) is None) else ("al_values(" + string_join(vals, ", ") + ")")))
            )(xar_cpp_render_expr_list(args, env, stbl, None))
        ),
        (al_equal(hn, "lambda"))(
            (
                xar_cpp_render_lambda_expr(head(args), tail(args), env, stbl)
                if pairp(args)
                else xar_cpp_render_lambda_expr(None, None, env, stbl)
            )
        ),
        (al_equal(hn, "catch-return"))(
            (
                lambda cap:
                    (
                        lambda stbl_in:
                            (
                                lambda bstr:
                                    ("al_catch_return(" + cap + "() -> AlVal {\n" + bstr + "})")
                            )(xar_cpp_render_stmts(([None] if (args is None) else args), "ret", 1, env, stbl_in, None, None))
                    )(map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", None))
            )(xar_cpp_cap_ref(stbl))
        ),
        (al_equal(hn, "return-val"))(("al_return_val(" + ("nullptr" if (args is None) else xar_cpp_render_expr(head(args), env, stbl)) + ")")),
        (al_equal(hn, "error"))(
            (
                lambda vals:
                    ("al_error(" + al_list_head_or(vals, "\"error\"") + ")")
            )(xar_cpp_render_expr_list(args, env, stbl, None))
        ),
        (
            al_equal(hn, "let") or
            (
                al_equal(hn, "par-let") or
                (
                    al_equal(hn, "let*") or
                    (
                        al_equal(hn, "mv-let") or
                        (
                            al_equal(hn, "bind") or
                            (
                                al_equal(hn, "progn") or
                                (
                                    al_equal(hn, "with-arena") or
                                    (
                                        al_equal(hn, "cond") or
                                        (
                                            al_equal(hn, "case") or
                                            (
                                                al_equal(hn, "match") or
                                                (al_equal(hn, "recv-match") or (al_equal(hn, "setq") or al_equal(hn, "while")))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )(
            ("nullptr" if (al_equal(hn, "setq") and
                (not (al_num_eq(xar_proper_list_len(args), 2) and symbolp(head(args))))) else ("nullptr" if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and (not (pairp(args) and pairp(tail(args))))) else ("nullptr" if ((al_equal(hn, "let") or
                    al_equal(hn, "par-let") or
                    al_equal(hn, "let*") or
                    al_equal(hn, "case") or
                    al_equal(hn, "match") or
                    al_equal(hn, "recv-match") or
                    al_equal(hn, "while")) and
                (not pairp(args))) else xar_cpp_render_iife(expr, env, stbl))))
        ),
        (xar_t21a_call_p(hn, env, stbl))(xar_t21a_cpp_call(hn, args, env, stbl)),
        (xar_adt_ctor_head_p(hn, env, stbl))(xar_cpp_render_adt_lit(hn, args, env, stbl)),
        t(
            (
                lambda acc_hit:
                    (
                        acc_hit
                        if (not (acc_hit is None))
                        else (
                            lambda pred_hit:
                                (pred_hit if (not (pred_hit is None)) else xar_cpp_render_user_call(hn, args, env, stbl))
                        )((xar_cpp_try_type_pred(hn, head(args), env, stbl) if al_num_eq(n, 1) else None))
                    )
            )((xar_cpp_try_struct_acc(hn, head(args), env, stbl) if al_num_eq(n, 1) else None))
        )
    )

# Resolve shadowed calls, quotation, and operators before dispatching other C++20 calls.
def xar_cpp_render_builtin_expr(expr, env, stbl):
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    n = xar_proper_list_len(args)
    return xar_cge_m_cond(
        hn,
        n,
        xar_cpp_m_call(args, env, stbl),
        (al_equal(hn, "__xar_t15_call"))(xar_t15_cpp_render_call(args, env, stbl)),
        (al_equal(hn, "__xar_t18b_dyn_pack"))(xar_t18b_cpp_dyn_pack(args, env, stbl)),
        (al_equal(hn, "__xar_t18b_dyn_call"))(xar_t18b_cpp_dyn_call(args, env, stbl)),
        (al_equal(hn, "__xar_t21_vecop"))(xar_t21_render_cpp(args, env, stbl)),
        (
            al_bool((not al_truthy(xar_cpp_special_head_p(hn)))) and
            al_bool((not (xar_env_rmap(env).get(hn) is None)))
        )(xar_cpp_render_user_call(hn, args, env, stbl)),
        xar_fpx_builtin_p(hn)(xar_cpp_m_call((xar_fpx_helper(hn, n, "cpp") + "("), ")", args, env, stbl)),
        (al_equal(hn, "quote"))((xar_cpp_render_quote(head(args)) if pairp(args) else "nullptr")),
        (al_equal(hn, "quasiquote"))(
            (
                ("al_quasiquote(" + xar_cpp_render_qq(head(args), env, stbl, 1) + ")")
                if pairp(args)
                else "nullptr"
            )
        ),
        "al_unquote"(1, "unquote"),
        "al_unquote_splice"(1, "unquote-splicing"),
        (al_equal(hn, "->>"))(xar_cpp_render_expr(xar_desugar_thread(args, env), env, stbl)),
        (al_equal(hn, "__xa_vec_lit"))(
            xar_fmt_delim(
                "std::vector<AlVal>{",
                "}",
                xar_cpp_render_expr_list(args, env, stbl, None),
                "  ",
                True,
                88
            )
        ),
        (xar_str_eq2(hn, "and", "or"))(xar_cpp_render_andor(hn, args, env, stbl)),
        "al_eq"(2, "eq"),
        "al_equal"(2, "equal"),
        (al_bool(al_num_eq(n, 1)) if al_truthy(xar_str_eq2(hn, "fxnot", "bit-not")) else None)(("(~" + xar_cpp_wrap_recv(xar_cpp_render_expr(head(args), env, stbl)) + ")")),
        xar_cpp_infix_op(hn)(xar_cpp_render_infix(hn, args, env, stbl)),
        (al_equal(hn, "not") and al_bool(al_num_eq(n, 1)))(xar_cpp_render_cond(expr, env, stbl)),
        (al_equal(hn, "null") and al_bool(al_num_eq(n, 1)))(
            (
                lambda arg:
                    (("al_list_empty(" if al_truthy(xar_cpp_expr_is_list_p(arg, env, stbl)) else "al_is_null(") + xar_cpp_render_expr(arg, env, stbl) + ")")
            )(head(args))
        ),
        (al_equal(hn, "if") and al_bool((n >= 2)))(
            (
                lambda a_th:
                    (
                        lambda a_el:
                            (
                                lambda c:
                                    (
                                        lambda th:
                                            (
                                                lambda el:
                                                    (xar_cpp_render_iife(expr, env, stbl) if (al_truthy(xar_str_contains_p(c, "\n")) or
                                                        al_truthy(xar_str_contains_p(th, "\n")) or
                                                        al_truthy(xar_str_contains_p(el, "\n")) or
                                                        al_truthy(xar_cpp_compound_form_p(a_th)) or
                                                        al_truthy(xar_cpp_compound_form_p(a_el))) else (("(" + c + " ? " + th + " : " + el + ")") if ((n >= 3) and al_truthy(xar_cpp_ternary_same_kind_p(a_th, a_el, env, stbl))) else (
                                                        lambda cap:
                                                            ("al_if(" + c + ", " + cap + "() { return " + th + "; }, " + cap + "() { return " + el + "; })")
                                                    )(xar_cpp_cap_ref(stbl))))
                                            )((xar_cpp_render_expr(a_el, env, stbl) if (n >= 3) else "nullptr"))
                                    )(xar_cpp_render_expr(a_th, env, stbl))
                            )(xar_cpp_render_cond(head(args), env, stbl))
                    )((head(tail(tail(args))) if (n >= 3) else None))
            )(head(tail(args)))
        ),
        t(xar_cpp_render_primitive_call(expr, hn, args, n, env, stbl))
    )

# Render any Alien expression in value position to a C++20 expression string.
def xar_cpp_render_expr(expr, env, stbl):
    if al_truthy(xar_t18_marker_p(expr)):
        return xar_t18_expr(expr, env, stbl, "cpp")
    elif (expr is None):
        return "nullptr"
    elif (al_eq(expr, True) and (xar_env_rmap(env).get("t") is None)):
        return "true"
    elif numberp(expr):
        return xar_cpp_int_lit(expr)
    elif f64p(expr):
        return xar_cpp_f64_lit(expr)
    elif stringp(expr):
        return xar_cpp_escape_str(expr)
    elif symbolp(expr):
        raw = str(expr)
        if (al_truthy(xar_cpp_keyword_sym_p(raw)) and (xar_env_rmap(env).get(raw) is None)):
            return ("al_sym(" + xar_cpp_escape_str(raw) + ")")
        elif ((xar_env_rmap(env).get(raw) is None) and al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))):
            return xar_cpp_render_adt_lit(raw, None, env, stbl)
        else:
            return xar_cpp_env_lookup(raw, env, stbl)
    elif vecp(expr):
        return xar_fmt_delim(
            "std::vector<AlVal>{",
            "}",
            xar_cpp_render_expr_list(xar_vec_to_list(expr), env, stbl, None),
            "  ",
            True,
            88
        )
    elif pairp(expr):
        hd = head(expr)
        if symbolp(hd):
            return xar_cpp_render_builtin_expr(expr, env, stbl)
        else:
            f = xar_cpp_wrap_recv(xar_cpp_render_expr(hd, env, stbl))
            vals = xar_cpp_render_expr_list(tail(expr), env, stbl, None)
            return (f + "(" + string_join(vals, ", ") + ")")
    else:
        return xar_cpp_escape_str(format_sexp(expr))

# Compile a fixed-length `(list ...)` match pattern into nested C++20 `al_is_pair`/`al_head`/`al_tail` checks.
def xar_cpp_pat_list(pats, scrut, env, stbl):
    if (not pairp(pats)):
        return ("al_is_null(" + scrut + ")")
    else:
        c0 = xar_cpp_pat_cond(head(pats), ("al_head(" + scrut + ")"), env, stbl)
        c1 = xar_cpp_pat_list(tail(pats), ("al_tail(" + scrut + ")"), env, stbl)
        parts = (
            [("al_is_pair(" + scrut + ")"), c1]
            if al_equal(c0, "true")
            else [("al_is_pair(" + scrut + ")"), c0, c1]
        )
        return xar_fmt_bin_chain(parts, "&&", "  ", 92)

