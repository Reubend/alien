// [Alien pure view (rust) | 152 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Build 2-space indentation strings in 8-space chunks for C++20 nesting depths beyond the fast-path cache.
pub fn xar_cpp_spaces_loop(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        bytes_concat(acc)
    } else if (n >= 4) {
        xar_cpp_spaces_loop(al_wrap((n - 4)), cons("        ", acc))
    } else {
        xar_cpp_spaces_loop(al_wrap((n - 1)), cons("  ", acc))
    }
}

/// Return 2-space indentation for a C++20 nesting level, fast-pathing depths 0..8 and capping at 256 levels.
pub fn xar_cpp_indent(lvl: Val) -> Val {
    let clvl = (if (lvl > 256) { 256 } else { lvl });
    match clvl {
        0 => {
            ""
        }
        1 => {
            "  "
        }
        2 => {
            "    "
        }
        3 => {
            "      "
        }
        4 => {
            "        "
        }
        5 => {
            "          "
        }
        6 => {
            "            "
        }
        7 => {
            "              "
        }
        8 => {
            "                "
        }
        _ => {
            xar_cpp_spaces_loop(clvl, None)
        }
    }
}

/// Format a byte as a 3-digit C++ octal escape `\NNN` (immune to greedy hex-escape continuation).
pub fn xar_cpp_oct_byte(cc: Val) -> Val {
    concat("\\", bytes_byte(al_wrap((48 + ((cc >> 6) & 7)))), bytes_byte(al_wrap((48 + ((cc >> 3) & 7)))), bytes_byte(al_wrap((48 + (cc & 7)))))
}

/// Check whether byte sequence at `i` in `s` is a UTF-8 bidirectional control character (`-Wbidi-chars`).
pub fn xar_cpp_bidi_len(s: Val, i: Val, n: Val) -> Val {
    let c0 = al_at(s, i);
    if ((c0 == 216) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 156)) {
        2
    } else if ((c0 == 226) && (al_wrap((i + 2)) < n)) {
        let c1 = al_at(s, al_wrap((i + 1)));
        let c2 = al_at(s, al_wrap((i + 2)));
        if ((c1 == 128) && ((c2 == 142) || (c2 == 143) || ((c2 >= 170) && (c2 <= 174)))) {
            3
        } else if ((c1 == 129) && (c2 >= 166) && (c2 <= 169)) {
            3
        } else {
            0
        }
    } else {
        0
    }
}

/// Format `k` consecutive raw bytes starting at `i` as 3-digit C++ octal escapes (used for UTF-8 bidi chars).
pub fn xar_cpp_oct_span(s: Val, i: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        bytes_concat(reverse(acc))
    } else {
        xar_cpp_oct_span(s, al_wrap((i + 1)), al_wrap((k - 1)), cons(xar_cpp_oct_byte(al_at(s, i)), acc))
    }
}

/// Tail-recursively escape a byte string into a lossless C++20 double-quoted literal, escaping `??` and bidi chars and tracking embedded NUL bytes.
pub fn xar_cpp_escape_str_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val, has_nul: Val) -> Val {
    if (i >= n) {
        let acc2 = xar_cge_flush(s, seg, i, acc);
        let lit = bytes_concat(cons("\"", reverse(cons("\"", acc2))));
        if al_truthy(&(has_nul)) {
            concat("std::string(", lit, ", ", n.to_string(), ")")
        } else {
            lit
        }
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
                xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_cpp_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)), (if al_truthy(&(has_nul)) { has_nul } else { (cc == 0) }))
            } else if ((cc == 63) && (i > 0) && (al_at(s, al_wrap((i - 1))) == 63)) {
                xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("\\?", xar_cge_flush(s, seg, i, acc)), has_nul)
            } else {
                xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc, has_nul)
            }
        } else {
            let bk = xar_cpp_bidi_len(s, i, n);
            if (bk > 0) {
                xar_cpp_escape_str_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons(xar_cpp_oct_span(s, i, bk, None), xar_cge_flush(s, seg, i, acc)), has_nul)
            } else {
                let k = xar_utf8_seq_len(s, i, n);
                if (k > 0) {
                    xar_cpp_escape_str_loop(s, al_wrap((i + k)), n, seg, acc, has_nul)
                } else {
                    xar_cpp_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_cpp_oct_byte(cc), xar_cge_flush(s, seg, i, acc)), has_nul)
                }
            }
        }
    }
}

/// Wrap a byte string in a lossless C++20 string literal (`std::string("...", len)` when NUL is present).
pub fn xar_cpp_escape_str(s: Val) -> Val {
    xar_cpp_escape_str_loop(s, 0, s.len(), 0, None, None)
}

/// Test whether `s` ends with `\` optionally followed by horizontal spaces/tabs (C++20 Phase-2 line splice trigger).
pub fn xar_cpp_ends_with_bs_p(s: Val, i: Val) -> Val {
    if (i < 0) {
        None
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c == 32) || ((c == 9) || ((c == 11) || (c == 12))))
    })) {
        xar_cpp_ends_with_bs_p(s, al_wrap((i - 1)))
    } else {
        (al_at(s, i) == 92)
    }
}

/// Sanitize C++20 comment text: strip line breaks/NUL/bad UTF-8/bidi chars, break `??` trigraphs and block delimiters.
pub fn xar_cpp_sanitize_comment_loop(s: Val, i: Val, n: Val, seg: Val, is_block: Val, acc: Val) -> Val {
    if (i >= n) {
        let out = if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(reverse(xar_cge_flush(s, seg, i, acc)))
        };
        if ((!al_truthy(&(is_block))) &&
            al_truthy(&(xar_cpp_ends_with_bs_p(out, al_wrap((out.len() - 1)))))) {
            concat(out, " //")
        } else {
            out
        }
    } else {
        let cc = al_at(s, i);
        if (cc == 0) {
            xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", xar_cge_flush(s, seg, i, acc)))
        } else if ((cc == 10) || (cc == 13)) {
            xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", xar_cge_flush(s, seg, i, acc)))
        } else if ((cc == 63) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 63)) {
            xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("? ", xar_cge_flush(s, seg, i, acc)))
        } else if (al_truthy(&(is_block)) &&
            (al_wrap((i + 1)) < n) &&
            al_truthy(&({
                let d = al_at(s, al_wrap((i + 1)));
                (((cc == 42) && (d == 47)) || ((cc == 47) && (d == 42)))
            }))) {
            xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", xar_cge_flush(s, seg, al_wrap((i + 1)), acc)))
        } else if ((cc == 226) &&
            (al_wrap((i + 2)) < n) &&
            (al_at(s, al_wrap((i + 1))) == 128) &&
            ((al_at(s, al_wrap((i + 2))) == 168) || (al_at(s, al_wrap((i + 2))) == 169))) {
            xar_cpp_sanitize_comment_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), is_block, cons(" ", xar_cge_flush(s, seg, i, acc)))
        } else if (cc >= 128) {
            let bk = xar_cpp_bidi_len(s, i, n);
            if (bk > 0) {
                xar_cpp_sanitize_comment_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), is_block, cons("?", xar_cge_flush(s, seg, i, acc)))
            } else {
                let k = xar_utf8_seq_len(s, i, n);
                if (k > 0) {
                    xar_cpp_sanitize_comment_loop(s, al_wrap((i + k)), n, seg, is_block, acc)
                } else {
                    xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", xar_cge_flush(s, seg, i, acc)))
                }
            }
        } else {
            xar_cpp_sanitize_comment_loop(s, al_wrap((i + 1)), n, seg, is_block, acc)
        }
    }
}

/// Make arbitrary text safe inside a C++20 single-line or block comment, preventing Phase-2 `\` line splicing and `-Werror` warnings.
pub fn xar_cpp_sanitize_comment(s: Val, is_block: Val) -> Val {
    xar_cpp_sanitize_comment_loop(s, 0, s.len(), 0, is_block, None)
}

/// Format sanitized docblock lines with `/// ` prefixes for C++20 while neutralizing trailing `\` splices, trigraphs, and bidi chars.
pub fn xar_cpp_render_doc_prefix_loop(lines: Val, acc: Val) -> Val {
    if lines.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let clean = xar_cpp_sanitize_comment(head(lines), None);
        let ln = (if al_truthy(&(xar_doc_blank_line_p(clean))) { "///\n" } else { concat("/// ", clean, "\n") });
        xar_cpp_render_doc_prefix_loop(tail(lines), cons(ln, acc))
    }
}

/// Look up and render the scanned C++20 `///` docblock for an indexed declaration when present.
pub fn xar_cpp_render_docblock_for(f: Val, docmap: Val, doc_pfx: Val, idx: Val) -> Val {
    if (docmap.is_none() || (doc_pfx.len() == 0) || (!al_truthy(&(xar_docblock_form_p(f))))) {
        ""
    } else {
        let lines = docmap.get(concat(doc_pfx, idx.to_string()));
        if lines.is_none() {
            ""
        } else {
            xar_cpp_render_doc_prefix_loop(lines, None)
        }
    }
}

/// Format a C++20 `--annotate` line comment safely neutralized against Phase-2 `\` line splicing and `-Werror` warnings.
pub fn xar_cpp_annotate_line(form: Val) -> Val {
    if al_truthy(&(xar_t11_synth_def_p(form))) {
        ""
    } else {
        let raw = format_sexp(xar_t11_src_view(form));
        let cmp = xar_compact_str_loop(raw, 0, raw.len(), 0, None, None);
        concat("// Alien: ", xar_cpp_sanitize_comment(cmp, None), "\n")
    }
}

/// Replace raw NUL and invalid UTF-8 bytes outside string literals with `?` so g++ accepts all comments cleanly.
pub fn xar_cpp_fix_utf8(s: Val) -> Val {
    xar_go_fix_utf8(s)
}

/// Return the set of C++20 reserved keywords, alternative operator tokens, prelude/std names, and standard C macros that identifiers must avoid.
pub fn xar_cpp_kw_map() -> HashMap<Val, Val> {
    xar_list_to_set(
        vec![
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
}

/// List all `al_*` and `sexp` C++20 runtime helper functions emitted selectively on demand.
pub fn xar_cpp_helper_names() -> XarStrlist {
    vec![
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
}

/// Return C++20 standard types, prelude types, and runtime helper names that user definitions must not shadow.
pub fn xar_cpp_internal_names() -> XarStrset {
    xar_list_to_set(
        xar_append_fast(
            vec![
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
}

/// Eliminate reserved `__` double-underscore sequences inside a C++20 identifier candidate (`[lex.name]`).
pub fn xar_cpp_no_dunder_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(reverse(xar_cge_flush(s, seg, i, acc)))
        }
    } else if ((al_at(s, i) == 95) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 95)) {
        xar_cpp_no_dunder_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("_x", xar_cge_flush(s, seg, i, acc)))
    } else {
        xar_cpp_no_dunder_loop(s, al_wrap((i + 1)), n, seg, acc)
    }
}

/// Ensure a C++ identifier is non-empty, avoids reserved `__` / `_[A-Z]` / leading digits, and avoids C++ keywords and C macros.
pub fn xar_cpp_fix_head(s: Val, kw: Val) -> Val {
    let s0 = (if ((s.len() == 0) || al_truthy(&(xar_cpp_all_under_p(s, 0, s.len())))) { "v_" } else { s });
    let s1 = if (string_find(s0, "__", 0) >= 0) {
        xar_cpp_no_dunder_loop(s0, 0, s0.len(), 0, None)
    } else {
        s0
    };
    let c0 = al_at(s1, 0);
    let s2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("v_", s1) } else { (if ((c0 == 95) &&
        (s1.len() > 1) &&
        al_truthy(&({
            let c1 = al_at(s1, 1);
            ((c1 >= 65) && (c1 <= 90))
        }))) { concat("v", s1) } else { s1 }) });
    if kw.contains_key(s2) {
        concat(s2, "_")
    } else {
        s2
    }
}

/// Compute the base snake_case C++ identifier for a raw symbol, preserving qualified `mod/member` as `mod::member`.
pub fn xar_cpp_sanitize_ident_base(raw: Val, kw: Val) -> Val {
    if (raw == "_") {
        "_"
    } else {
        let n = raw.len();
        let sl = if ((raw == "/") ||
                (raw == "fx/") ||
                (raw == "f64/") ||
                (raw == "/=") ||
                (bytes_find_byte(raw, 0, 47) < 0)) {
            -1
        } else {
            xar_last_slash_loop(raw, 0, n, -1)
        };
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < n) &&
            al_truthy(&(xar_qual_prefix_ok(
                raw,
                (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                kw
            )))) {
            let pfx = (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            concat(xar_cpp_fmt_mod_path(pfx, kw), "::", xar_cpp_sanitize_ident(mem, kw))
        } else {
            xar_cpp_fix_head(xar_san_loop(raw, 0, n, 0, None, None, None), kw)
        }
    }
}

/// Look up the scanned original PascalCase declaration name for `raw` in `curmod` (preserving `IntList`, `GirKernel`, etc.).
pub fn xar_cpp_decl_pascal(raw: Val, curmod: Val, stbl: Val, kw: Val) -> Val {
    let low = string_downcase(raw);
    let qkey = (if curmod.is_none() { low } else { concat(curmod, "/", low) });
    let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", qkey)) });
    let hit2 = (if (hit.is_none() && (!stbl.is_none())) { stbl.get(concat("__pascal_", low)) } else { hit });
    let base = (if stringp(hit2) { hit2 } else { xar_pascal_loop(raw, 0, raw.len(), true, None) });
    xar_cpp_fix_head(base, kw)
}

/// Collect user-defined function, macro, and `defvar` names across top-level and module forms to guard C++ prelude names.
pub fn xar_cpp_user_defs_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let f = head(stk);
        let rest = tail(stk);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_cpp_user_defs_loop(rest, acc)
        } else if ((al_eq(head(f), sym("def")) ||
                al_eq(head(f), sym("defun")) ||
                al_eq(head(f), sym("def-")) ||
                al_eq(head(f), sym("defun-local"))) &&
            pairp(tail(f)) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_cpp_user_defs_loop(rest, map_put(acc, fraw, true))
        } else if ((al_eq(head(f), sym("defmacro")) || al_eq(head(f), sym("defvar"))) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xar_cpp_user_defs_loop(rest, map_put(acc, head(tail(f)).to_string(), true))
        } else if (al_eq(head(f), sym("module")) && pairp(tail(f))) {
            xar_cpp_user_defs_loop(xar_append_fast(tail(tail(f)), rest), acc)
        } else {
            xar_cpp_user_defs_loop(rest, acc)
        }
    }
}

/// Mark slash-bearing top-level `def`/`defmacro`/`defvar` declarations with `tl:` so they never split as `mod::member`.
pub fn xar_cpp_top_slash_defs_loop(forms: Val, stbl: Val, kw: Val) -> Val {
    if forms.is_none() {
        kw
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
            xar_cpp_top_slash_defs_loop(rem, stbl, kw)
        } else if ((al_eq(head(f), sym("def")) ||
                al_eq(head(f), sym("defun")) ||
                al_eq(head(f), sym("def-")) ||
                al_eq(head(f), sym("defun-local"))) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_cpp_top_slash_defs_loop(rem, stbl, (if (bytes_find_byte(fraw, 0, 47) >= 0) { xar_top_slash_mark_one(fraw, stbl, kw) } else { kw }))
        } else if ((al_eq(head(f), sym("defmacro")) || al_eq(head(f), sym("defvar"))) && symbolp(head(tail(f)))) {
            let raw = head(tail(f)).to_string();
            xar_cpp_top_slash_defs_loop(rem, stbl, (if (bytes_find_byte(raw, 0, 47) >= 0) { xar_top_slash_mark_one(raw, stbl, kw) } else { kw }))
        } else {
            xar_cpp_top_slash_defs_loop(rem, stbl, kw)
        }
    }
}

/// Build the per-program C++20 keyword, `tl:` slash-def, `scache`, and injective mangling table.
pub fn xar_cpp_build_mangle(forms: Val, stbl: Val) -> Val {
    let kw00 = map_put(xar_cpp_kw_map(), "qm-on", true);
    let kw01 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, HashMap::new())));
    let kw0 = xar_cpp_top_slash_defs_loop(forms, stbl, kw01);
    let names0 = xar_collect_syms(forms, None, HashMap::new(), None);
    let names = xar_append_fast(names0, xar_synth_ctor_names(forms, xar_name_set(names0, HashMap::new()), None));
    let udefs = xar_cpp_user_defs_loop(forms, HashMap::new());
    let inames = xar_cpp_internal_names();
    let res0 = map_put(xar_list_to_set(xar_cpp_helper_names()), "_", true);
    let taken0 = xar_mark_internal(map_keys(inames), res0);
    let kw1 = xar_mangle_marks_pfx(map_keys(inames), "int: ", kw0);
    let (bases, bmap) = xar_cpp_mangle_bases_and_map(names, kw0, HashMap::new(), HashMap::new());
    let (taken, ov, scache) = xar_cpp_mangle_assign2(names, kw0, bases, bmap, taken0, HashMap::new(), HashMap::new(), udefs);
    map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw1, ov)), sym("scache"), scache)
}

/// Format a top-level function name for C++20 (`main` is already reserved to `main_` via `xar-cpp-kw-map`).
pub fn xar_cpp_fn_name_for(raw: Val, _curmod: Val, kw: Val) -> Val {
    xar_cpp_sanitize_ident(raw, kw)
}

/// Resolve a type or ADT variant name to its C++20 PascalCase identifier, qualifying cross-namespace inline modules with `::`.
pub fn xar_cpp_lookup_pascal(raw: Val, env: Val, stbl: Val, kw: Val) -> Val {
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
    if (!tmod.is_none()) {
        let qlow = concat(tmod, "/", string_downcase(mem));
        let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", qlow)) });
        let mbase = xar_cpp_fix_head((if hit.is_none() { xar_pascal_loop(mem, 0, mem.len(), true, None) } else { hit }), kw);
        if ((cm == tmod) && (!al_truthy(&(stbl.get("__cpp_erasure"))))) {
            mbase
        } else {
            concat(xar_cpp_fmt_mod_path(tmod, kw), "::", mbase)
        }
    } else {
        let n = raw.len();
        let sl = if ((raw == "/") ||
                (raw == "fx/") ||
                (raw == "f64/") ||
                (raw == "/=") ||
                (bytes_find_byte(raw, 0, 47) < 0)) {
            -1
        } else {
            xar_last_slash_loop(raw, 0, n, -1)
        };
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < n) &&
            al_truthy(&(xar_qual_prefix_ok(
                raw,
                (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                kw
            )))) {
            let pfx = (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem_2 = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let low = string_downcase(raw);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", low)) });
            let mbase = (if hit.is_none() { xar_pascal_loop(mem_2, 0, mem_2.len(), true, None) } else { hit });
            concat(xar_cpp_fmt_mod_path(pfx, kw), "::", xar_cpp_fix_head(mbase, kw))
        } else {
            let low = string_downcase(raw);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", low)) });
            let base = (if hit.is_none() { xar_pascal_loop(raw, 0, raw.len(), true, None) } else { hit });
            xar_cpp_fix_head(base, kw)
        }
    }
}

/// Resolve a symbol reference in C++20 by checking local bindings, inline namespaces (`mod::fn`), and injective mangling.
pub fn xar_cpp_env_lookup(raw: Val, env: Val, stbl: Val) -> Val {
    let hit = xar_env_rmap(env).get(raw);
    if al_truthy(&(hit)) {
        hit
    } else {
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        if ((bytes_find_byte(raw, 0, 47) < 0) &&
            al_truthy(&({
                let uq = xar_env_unqual(env);
                (uq.is_none() || (!uq.contains_key(string_downcase(raw))))
            }))) {
            xar_cpp_sanitize_ident(raw, kw)
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(raw, None, env, stbl);
            if (!tmod.is_none()) {
                let mfn = xar_cpp_sanitize_ident(mem, kw);
                if ((!cm.is_none()) && (cm == tmod)) {
                    mfn
                } else {
                    concat(xar_cpp_fmt_mod_path(tmod, kw), "::", mfn)
                }
            } else {
                xar_cpp_sanitize_ident(raw, kw)
            }
        }
    }
}

/// Pre-register top-level or module function names in the C++20 used-identifier set before rendering bodies.
pub fn xar_cpp_collect_top_defs(forms: Val, kw: Val, curmod: Val, used: Val) -> Val {
    if forms.is_none() {
        used
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xar_proper_list_len(f) >= 3) &&
            (((al_eq(head(f), sym("defun")) ||
                        al_eq(head(f), sym("defun-local")) ||
                        al_eq(head(f), sym("def")) ||
                        al_eq(head(f), sym("def-"))) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f)))))) {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_cpp_collect_top_defs(rem, kw, curmod, map_put(used, xar_cpp_fn_name_for(fraw, curmod, kw), true))
        } else {
            xar_cpp_collect_top_defs(rem, kw, curmod, used)
        }
    }
}

/// Populate the C++20 lexical rename map with top-level/module function and macro bindings.
pub fn xar_cpp_seed_def_names(forms: Val, rmap: Val, kw: Val, curmod: Val) -> Val {
    if forms.is_none() {
        rmap
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xar_proper_list_len(f) >= 3) &&
            (((al_eq(head(f), sym("def")) ||
                        al_eq(head(f), sym("defun")) ||
                        al_eq(head(f), sym("def-")) ||
                        al_eq(head(f), sym("defun-local"))) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f)))))) {
            let (_fsym, raw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_cpp_seed_def_names(tail(forms), map_put(rmap, raw, xar_cpp_fn_name_for(raw, curmod, kw)), kw, curmod)
        } else {
            xar_cpp_seed_def_names(tail(forms), rmap, kw, curmod)
        }
    }
}

/// Seed a C++20 scope environment with top-level or namespace definition names and used-identifier reservations.
pub fn xar_cpp_env_seed_top_defs(forms: Val, env: Val) -> Val {
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let u1 = xar_cpp_collect_top_defs(forms, kw, cm, xar_env_used(env));
    let rm = xar_cpp_seed_def_names(forms, xar_env_rmap(env), kw, cm);
    vec![rm, u1, kw, cm, xar_env_aliases(env), xar_env_unqual(env)]
}

/// Pick a collision-free C++20 template parameter name, preferring `<Base>T` (e.g. `OkT`, `ErrT`) before numeric suffixes.
pub fn xar_cpp_tparam_fresh(base: Val, taken: Val) -> Val {
    let cand_t = concat(base, "T");
    if (!taken.contains_key(cand_t)) {
        cand_t
    } else {
        xar_tparam_fresh(base, 2, taken)
    }
}

/// Insert a list of string names into a `taken` set map.
pub fn xar_cpp_add_str_set(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xar_cpp_add_str_set(tail(xs), map_put(m, head(xs), true))
    }
}

/// Disambiguate C++20 template type parameters against prelude types, scope type declarations, and declaring struct/variant names.
pub fn xar_cpp_disambig_tparams_loop(tps: Val, kw: Val, taken: Val, acc_vs: Val, tpmap: Val) -> Val {
    if tps.is_none() {
        (reverse(acc_vs), tpmap)
    } else {
        let tp = head(tps);
        let base = xar_cpp_pascal_ident(tp, kw);
        let chosen = (if taken.contains_key(base) { xar_cpp_tparam_fresh(base, taken) } else { base });
        let ntaken = map_put(taken, chosen, true);
        let ntpmap = (if tpmap.contains_key(tp) { tpmap } else { map_put(tpmap, tp, chosen) });
        xar_cpp_disambig_tparams_loop(tail(tps), kw, ntaken, cons(chosen, acc_vs), ntpmap)
    }
}

/// Convert C++20 generic header parameters into distinct `typename` names that never shadow declared structs, ADTs, or variants.
pub fn xar_cpp_disambig_tparams(tps: Val, kw: Val, env: Val, stbl: Val, extra_names: Val) -> Val {
    let (vtps, _evs) = xar_partition_tparams(tps);
    if vtps.is_none() {
        (None, None)
    } else {
        let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
        let top_ts = (if stbl.is_none() { None } else { stbl.get("__cpp_decl_types_top") });
        let mod_ts = if (stbl.is_none() || cm.is_none()) {
            None
        } else {
            stbl.get(concat("__cpp_decl_types_", cm))
        };
        let t0 = (if top_ts.is_none() { HashMap::new() } else { top_ts });
        let t1 = (if mod_ts.is_none() { t0 } else { xar_merge_map(t0, mod_ts) });
        let t2 = xar_cpp_add_str_set(vec!["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox", "Std"], t1);
        let taken = xar_cpp_add_str_set(extra_names, t2);
        xar_cpp_disambig_tparams_loop(vtps, kw, taken, None, HashMap::new())
    }
}

/// Resolve explicitly qualified projection owners through module import aliases.
// local
fn xar_cpp_projection_owner(ty: Val, env: Val, stbl: Val) -> Val {
    if (al_truthy(&(stbl)) && pairp(ty) && symbolp(head(ty))) {
        let raw = string_downcase(head(ty).to_string());
        let home = xar_key_mod(raw);
        if al_truthy(&(home)) {
            let aliases = (if al_truthy(&(env)) { xar_env_aliases(env) } else { None });
            stbl.get(concat("__t15_assoc_", (if al_truthy(&(aliases)) { al_map_get_or(aliases, home, home) } else { home }), "/", xar_key_base(raw)))
        } else {
            xar_t15_projection_trait(ty, stbl)
        }
    } else {
        None
    }
}

/// Spell a projection as a member of its owning trait specialization.
// local
fn xar_cpp_render_projection(ty: Val, owner: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let tname = xar_cpp_trait_name_in(owner.to_string(), env, stbl, kw);
    let aname = xar_cpp_pascal_ident(xar_key_base(head(ty).to_string()), kw);
    let targs = xar_strip_blk_cmts_list(xar_cpp_render_type_list(tail(ty), kw, env, stbl, tpset, None), None);
    concat("typename ", tname, "<", string_join(targs, ", "), ">::", aname)
}

/// Compare specialization arguments after resolving source aliases in the impl's scope.
pub fn xar_cpp_erased_t15_impl_key(rec: Val, owner: String, st: Val) -> String {
    let f = xar_impl_rec_form(rec);
    let kw = xar_cpp_kw_map();
    let env = xar_impl_rec_env(rec, vec![HashMap::new(), HashMap::new(), kw]);
    let inner = map_put(map_put(map_put(st, "scope", al_or(xar_impl_rec_mod(rec), || "")), "imports", xar_env_to_mod_ctx(env)), "match-impl", true);
    let stbl = map_put(map_put(st.get("renderer-stbl"), "__cpp_erasure", true), "__t11_int_name", "int64_t");
    let vars = xar_t15_binding_set(xar_impl_cons(f));
    let types = xar_map_list(
        xar_t15_impl_types(f),
        (|ty| {
            xar_t15_resolve_type(ty, inner, 0)
        })
    );
    concat(owner, "/", string_join(
        xar_strip_blk_cmts_list(xar_cpp_render_type_list(types, kw, env, stbl, vars, None), None),
        ","
    ))
}

/// Compare unjoined constructor names to distinguish a label clash from shared generic heads.
// local
fn xar_cpp_t15_label_heads(types: Val) -> Val {
    xar_map_list(
        types,
        (|ty| {
            string_downcase((if pairp(ty) { head(ty) } else { ty }).to_string())
        })
    )
}

/// Reject different impl labels that collapse to the same shared witness name.
pub fn xar_cpp_check_t15_labels(f: Val, owner: String, st: Val, seen: Val) -> Val {
    let types = xar_t15_impl_types(f);
    let key = concat("witness/", owner, "/", xar_t15_witness_raw(owner, types));
    let old = seen.get(key);
    if (al_truthy(&(old)) &&
        (!(xar_cpp_t15_label_heads(types) == xar_cpp_t15_label_heads(xar_t15_impl_types(old))))) {
        xar_t15_erasure_error(f, old, owner, st)
    } else {
        map_put(seen, key, f)
    }
}

/// Translate an Alien gradual type into idiomatic C++20 type syntax (`int64_t`, `double`, `std::vector`, `std::optional`, `AlBox`, etc.).
pub fn xar_cpp_render_type_tp(ty0: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    let ty = xar_canon_or_nil_ty(ty0);
    let owner = xar_cpp_projection_owner(ty, env, stbl);
    let eff_tp = xar_eff_tpset(tpset, stbl);
    let box_set = (if stbl.is_none() { None } else { stbl.get("__cpp_box_types") });
    if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        xar_t12_sym_union_alsym(vec![xar_t12_sym_lit_name(ty)])
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
        xar_t12_refine_decorate(
            xar_cpp_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset),
            xar_t12_refine_note(ty),
            "cpp"
        )
    } else if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_render_record(ty, "cpp", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        xar_t18b_render_dyn_type(ty, "cpp", kw, env, stbl, eff_tp)
    } else if al_truthy(&(owner)) {
        xar_cpp_render_projection(ty, owner, kw, env, stbl, eff_tp)
    } else if symbolp(ty) {
        let (isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        let raw_sym = if al_truthy(&(isb)) {
            (&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ty.to_string()
        };
        if ((!eff_tp.is_none()) && eff_tp.contains_key(nm)) {
            let hit = eff_tp.get(nm);
            if stringp(hit) {
                hit
            } else {
                xar_cpp_pascal_ident(nm, kw)
            }
        } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            "int64_t"
        } else if (nm == "int") {
            xar_t11_int_name(stbl, "cpp")
        } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
            "AlVal"
        } else if (nm == "i32") {
            "int32_t"
        } else if (nm == "u32") {
            "uint32_t"
        } else if (nm == "u64") {
            "uint64_t"
        } else if (nm == "u8") {
            "uint8_t"
        } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
            "double"
        } else if (nm == "f32") {
            "float"
        } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
            "bool"
        } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
            "std::string"
        } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            "AlSym"
        } else if (nm == "f64-vec") {
            "std::vector<double>"
        } else if (nm == "i64-vec") {
            "std::vector<int64_t>"
        } else if (nm == "f32-vec") {
            "std::vector<float>"
        } else if (nm == "i32-vec") {
            "std::vector<int32_t>"
        } else if (nm == "u8-vec") {
            "std::vector<uint8_t>"
        } else if (nm == "pid") {
            "AlPid<>"
        } else if ((nm == "any") || (nm == "val") || (nm == "t")) {
            "AlVal"
        } else if ((nm == "list") || (nm == "vec") || (nm == "vector") || (nm == "pvec")) {
            "std::vector<AlVal>"
        } else if (nm == "map") {
            "AlMap"
        } else if (nm == "pair") {
            "AlPair"
        } else if (nm == "tuple") {
            "std::vector<AlVal>"
        } else if (nm == "future") {
            "AlVal"
        } else {
            let res = xar_cpp_lookup_pascal(raw_sym, env, stbl, kw);
            if ((!box_set.is_none()) && box_set.contains_key(nm)) {
                concat("AlBox<", res, ">")
            } else {
                res
            }
        }
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
        let stbl_nobox = (if box_set.is_none() { stbl } else { map_put(stbl, "__cpp_box_types", None) });
        if (hn == "?") {
            let inner = (if pairp(args) { xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset) } else { "AlVal" });
            concat("std::optional<", inner, ">")
        } else if (hn == "tuple") {
            let ts = xar_cpp_render_type_list(args, kw, env, stbl, tpset, None);
            if ts.is_none() {
                "std::vector<AlVal>"
            } else {
                concat("std::tuple<", string_join(ts, ", "), ">")
            }
        } else if (hn == "future") {
            "AlVal"
        } else if ((hn == "list") || (hn == "vec") || (hn == "pvec")) {
            let elem = if pairp(args) {
                xar_cpp_render_type_tp(head(args), kw, env, stbl_nobox, tpset)
            } else {
                "AlVal"
            };
            let vlen = (if (hn == "list") { -1 } else { xar_vec_tail_len(args) });
            let slen = xar_t12_len_ident(
                (if (hn == "list") { "" } else { xar_t12_vec_tail_len_sym(args, stbl, eff_tp) }),
                kw
            );
            if (slen.len() > 0) {
                concat("std::vector<", elem, ">", xar_t12_len_cmt_s(slen))
            } else if (vlen < 0) {
                concat("std::vector<", elem, ">")
            } else {
                concat("std::vector<", elem, ">", xar_len_cmt(vlen))
            }
        } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
            let vlen = xar_prim_vec_len(args);
            let slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
            if (slen.len() > 0) {
                concat("std::vector<", xar_cpp_prim_vec_elem(hn), ">", xar_t12_len_cmt_s(slen))
            } else if (vlen < 0) {
                xar_cpp_render_type_tp(head(ty), kw, env, stbl, tpset)
            } else {
                concat("std::vector<", xar_cpp_prim_vec_elem(hn), ">", xar_len_cmt(vlen))
            }
        } else if (hn == "map") {
            let kt = if pairp(args) {
                xar_cpp_render_type_tp(head(args), kw, env, stbl_nobox, tpset)
            } else {
                "AlVal"
            };
            let vt = if (pairp(args) && pairp(tail(args))) {
                xar_cpp_render_type_tp(head(tail(args)), kw, env, stbl_nobox, tpset)
            } else {
                "AlVal"
            };
            concat("std::unordered_map<", kt, ", ", vt, ">")
        } else if (hn == "pair") {
            let at = (if pairp(args) { xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset) } else { "AlVal" });
            let bt = if (pairp(args) && pairp(tail(args))) {
                xar_cpp_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            } else {
                "AlVal"
            };
            concat("std::pair<", at, ", ", bt, ">")
        } else if (hn == "values") {
            let ts = xar_cpp_render_type_list(args, kw, env, stbl, tpset, None);
            if ts.is_none() {
                "AlVal"
            } else if tail(ts).is_none() {
                head(ts)
            } else {
                concat("std::tuple<", string_join(ts, ", "), ">")
            }
        } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            let ps = if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
                xar_cpp_render_type_list(head(args), kw, env, stbl_nobox, tpset, None)
            } else {
                None
            };
            let rt = if (pairp(args) && pairp(tail(args))) {
                xar_cpp_render_ret_type_tp(head(tail(args)), kw, env, stbl_nobox, tpset)
            } else {
                "AlVal"
            };
            concat("std::function<", rt, "(", string_join(ps, ", "), ")>")
        } else if (hn == "struct") {
            if (pairp(args) && tail(args).is_none()) {
                xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset)
            } else {
                "AlVal"
            }
        } else if (hn == "or") {
            let sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
            if (!sn.is_none()) {
                xar_t12_sym_union_alsym(sn)
            } else {
                let ts = xar_dedup_strs(
                    xar_strip_blk_cmts_list(
                        xar_cpp_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                        None
                    )
                );
                if ts.is_none() {
                    "AlVal"
                } else if tail(ts).is_none() {
                    head(ts)
                } else {
                    concat("AlVal /* ", string_join(ts, " | "), " */")
                }
            }
        } else if (hn == "pid") {
            if pairp(args) {
                concat("AlPid<", xar_cpp_render_type_tp(head(args), kw, env, stbl, tpset), ">")
            } else {
                "AlPid<>"
            }
        } else {
            let cname = xar_cpp_lookup_pascal(head(ty).to_string(), env, stbl, kw);
            let ts = xar_cpp_render_type_list(args, kw, env, stbl_nobox, eff_tp, None);
            let res = (if ts.is_none() { cname } else { concat(cname, "<", string_join(ts, ", "), ">") });
            if ((!box_set.is_none()) && box_set.contains_key(hn)) {
                concat("AlBox<", res, ">")
            } else {
                res
            }
        }
    } else {
        "AlVal"
    }
}

/// Format a C++20 function return type, mapping `(values ...)` annotations to `std::tuple<...>`.
pub fn xar_cpp_render_ret_type_tp(ty: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    xar_cpp_render_type_tp(ty, kw, env, stbl, tpset)
}

/// Build a concrete `std::tuple<AlVal, ...>` return type of arity `n` so inferred multi-return functions never emit deduced `auto` prototypes.
pub fn xar_cpp_tuple_alval_loop(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        concat("std::tuple<", string_join(acc, ", "), ">")
    } else {
        xar_cpp_tuple_alval_loop(al_wrap((n - 1)), cons("AlVal", acc))
    }
}

/// C++ name of a trait concept resolved in `env`, qualifying cross-namespace traits as `m::Ord`.
pub fn xar_cpp_trait_name_in(traw: String, env: Val, stbl: Val, kw: Val) -> String {
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tmod = xar_trait_key_mod(tkey, stbl);
    let tbase = xar_trait_key_base(tkey, stbl);
    let pbase = xar_pascal_ident(al_map_get_or(stbl, concat("__trait_pascal_", tkey), tbase), kw);
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    if ((!tmod.is_none()) && (!(cm == tmod))) {
        concat(xar_cpp_fmt_mod_path(tmod, kw), "::", pbase)
    } else {
        pbase
    }
}

/// C++ name of a trait concept without module scope.
pub fn xar_cpp_trait_name(traw: String, stbl: Val, kw: Val) -> String {
    xar_cpp_trait_name_in(traw, None, stbl, kw)
}

/// Per-method parameter name of a concept requirement (`m2_y`), so two methods declaring the same
/// parameter name with different types never collapse into one unsatisfiable requirement.
pub fn xar_cpp_concept_pname(mraw: String, pname: String, kw: Val) -> String {
    xar_cpp_sanitize_ident(concat(string_downcase(mraw), "-", pname), kw)
}

/// Collect the `Type name` parameters one trait method contributes to a concept's `requires` clause.
pub fn xar_cpp_concept_params_one(params: Val, mraw: String, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        acc
    } else {
        let (psym, has_ty, ty) = xar_split_typed_item(head(params));
        xar_cpp_concept_params_one(tail(params), mraw, env, stbl, kw, tpset, cons(
            concat((if al_truthy(&(has_ty)) { xar_cpp_render_type_tp(ty, kw, env, stbl, tpset) } else { "AlVal" }), " ", xar_cpp_concept_pname(mraw, psym.to_string(), kw)),
            acc
        ))
    }
}

/// Walk every trait method, gathering the `requires` parameter list of the generated concept.
pub fn xar_cpp_concept_params(ms: Val, env: Val, stbl: Val, kw: Val, tpset: Val, seen: Val, acc: Val) -> Val {
    if ms.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let (mraw, params, _hr, _rt) = xar_trait_method_parts(head(ms));
        xar_cpp_concept_params(tail(ms), env, stbl, kw, tpset, seen, xar_cpp_concept_params_one(params, mraw, env, stbl, kw, tpset, acc))
    }
}

/// Alien name a C++ impl method is rendered under: its own name, which the overload set keys on, or
/// a trait-qualified name when an ordinary function in that module already owns that name.
pub fn xar_cpp_method_raw(tkey: String, mraw: String, stbl: Val) -> String {
    let mlow = string_downcase(mraw);
    if al_truthy(&(xar_trait_owns_method_p(tkey, mlow, stbl))) {
        mraw
    } else {
        concat(xar_slash_to_dash(tkey), "-", mlow)
    }
}

/// Render one C++20 impl member's comment-stripped parameter-type list so overloads whose C++ types
/// collapse (zero-arg methods, different-length `std::vector<T>` impls, or `int` beside `i64`, both
/// `int64_t`) can be detected.
pub fn xar_cpp_member_ptys_loop(params: Val, kw: Val, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if (!pairp(params)) {
        string_join(reverse(acc), ",")
    } else {
        let (_ps, has_ty, ty) = xar_split_typed_item(head(params));
        let ts0 = if al_truthy(&(has_ty)) {
            xar_strip_blk_cmts(xar_cpp_render_type(ty, kw, env, stbl))
        } else {
            "auto"
        };
        let ts = (if (ts0 == xar_t11_int_name(stbl, "cpp")) { "int64_t" } else { ts0 });
        xar_cpp_member_ptys_loop(tail(params), kw, env, stbl, cons(ts, acc))
    }
}

/// Canonical C++ overload signature key of an impl member (`name(T1,T2)` with `/* len=N */` stripped).
pub fn xar_cpp_member_sig_key(d: Val, tkey: String, env: Val, stbl: Val) -> String {
    let base = xar_cpp_method_raw(tkey, xar_impl_member_name(d), stbl);
    let kw = xar_env_kw(env);
    let (params, _hr, _rt) = xar_def_sig_parts(d);
    concat(string_downcase(base), "(", xar_cpp_member_ptys_loop(params, kw, env, stbl, None), ")")
}

/// Check whether any member of one impl shares the given C++ overload signature key.
pub fn xar_cpp_impl_has_sig_p(ds: Val, sig: String, tkey: String, env: Val, stbl: Val) -> bool {
    if ds.is_none() {
        None
    } else if (xar_cpp_member_sig_key(head(ds), tkey, env, stbl) == sig) {
        true
    } else {
        xar_cpp_impl_has_sig_p(tail(ds), sig, tkey, env, stbl)
    }
}

/// Effective C++ namespace module for an impl written in `imod` for trait `tkey`: top-level caller
/// impls reopen the trait's module namespace so they share overload resolution with its own impls.
pub fn xar_cpp_eff_impl_mod(imod: Val, tkey: String, stbl: Val) -> Val {
    let tmod = xar_trait_key_mod(tkey, stbl);
    if (imod.is_none() && (!tmod.is_none())) {
        tmod
    } else {
        imod
    }
}

/// True when an earlier impl record of trait `tkey` in the same effective C++ namespace (before
/// `(target, target-mod)`) already defines an overload with the same C++ parameter signature `sig`.
pub fn xar_cpp_earlier_has_sig_p(recs: Val, target: Val, target_mod: Val, sig: String, tkey: String, env: Val, stbl: Val) -> bool {
    if recs.is_none() {
        None
    } else {
        let rec = head(recs);
        let rf = xar_impl_rec_form(rec);
        let rm = xar_impl_rec_mod(rec);
        let renv = xar_impl_rec_env(rec, env);
        let same_ns = (xar_cpp_eff_impl_mod(rm, tkey, stbl) == xar_cpp_eff_impl_mod(target_mod, tkey, stbl));
        if ((rf == target) && (rm == target_mod)) {
            None
        } else if (al_truthy(&(same_ns)) &&
            al_truthy(&(xar_cpp_impl_has_sig_p(xar_impl_members(rf), sig, tkey, renv, stbl)))) {
            true
        } else {
            xar_cpp_earlier_has_sig_p(tail(recs), target, target_mod, sig, tkey, env, stbl)
        }
    }
}

/// Test whether a C++20 parameter-type list contains at least one plain `bool` parameter.
pub fn xar_cpp_has_bool_pty_p(ptypes: Val) -> bool {
    if (!pairp(ptypes)) {
        None
    } else if (xar_strip_blk_cmts(head(ptypes)) == "bool") {
        true
    } else {
        xar_cpp_has_bool_pty_p(tail(ptypes))
    }
}

/// True when a `bool` impl member should render its body under a per-impl helper and expose a
/// C++20 `std::same_as<bool> || std::same_as<std::nullptr_t>` forwarding template on the trait
/// method name, so string literals (`const char*`) bind to `std::string` instead of `bool` and
/// `nullptr` (`nil`) binds to `bool` instead of `std::string(nullptr)`.
pub fn xar_cpp_bool_wrap_p(f: Val, d: Val, tkey: String, env: Val, stbl: Val) -> bool {
    let (_traw, ty) = xar_impl_hdr(f);
    if (!(xar_ty_head_label(ty) == "bool")) {
        None
    } else {
        let cm = xar_env_curmod(env);
        let sig = xar_cpp_member_sig_key(d, tkey, env, stbl);
        let collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(tkey, stbl), f, cm, sig, tkey, env, stbl);
        if al_truthy(&(collides)) {
            None
        } else {
            let params = head(tail(tail(d)));
            if (!(params.is_none() || pairp(params))) {
                None
            } else {
                let (_pns, ptypes, has_rest, _pr, _up, _e1) = xar_cpp_bind_params(params, None, env, stbl);
                (if (!al_truthy(&(has_rest))) { xar_cpp_has_bool_pty_p(ptypes) } else { None })
            }
        }
    }
}

/// Assemble template parameters, `requires` clauses, wrapper parameters, and forwarding arguments
/// for a C++20 constrained `bool` trait overload.
pub fn xar_cpp_bool_wrap_parts(pnames: Val, ptypes: Val, idx: i64, acc_tp: Val, acc_req: Val, acc_p: Val, acc_arg: Val) -> Val {
    if ((!pairp(pnames)) || (!pairp(ptypes))) {
        (reverse(acc_tp), reverse(acc_req), reverse(acc_p), reverse(acc_arg))
    } else {
        let pn = head(pnames);
        let pt = head(ptypes);
        let is_bool = (xar_strip_blk_cmts(pt) == "bool");
        if al_truthy(&(is_bool)) {
            let tv = concat("XarB", idx.to_string());
            xar_cpp_bool_wrap_parts(tail(pnames), tail(ptypes), al_wrap((idx + 1)), cons(concat("typename ", tv), acc_tp), cons(
                concat("(std::same_as<std::decay_t<", tv, ">, bool> || std::same_as<std::decay_t<", tv, ">, std::nullptr_t>)"),
                acc_req
            ), cons(concat(tv, " ", pn), acc_p), cons(concat("static_cast<bool>(", pn, ")"), acc_arg))
        } else {
            xar_cpp_bool_wrap_parts(tail(pnames), tail(ptypes), al_wrap((idx + 1)), acc_tp, acc_req, cons(concat(pt, " ", pn), acc_p), cons(concat("std::move(", pn, ")"), acc_arg))
        }
    }
}

/// Emit the constrained inline forwarding template overload of one `bool` impl member so `const char*`
/// never beats `std::string` via pointer-to-bool conversion and `nullptr` dispatches to `bool`.
pub fn xar_cpp_bool_wrap_decl(f: Val, d: Val, tkey: String, env: Val, stbl: Val) -> String {
    let (_traw, ty) = xar_impl_hdr(f);
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let mraw = xar_impl_member_name(d);
    let ov_name = xar_cpp_fn_name_for(xar_cpp_method_raw(tkey, mraw, stbl), cm, kw);
    let helper_name = xar_cpp_fn_name_for(concat(xar_impl_base_raw_in(tkey, cm, ty), "-", string_downcase(mraw)), cm, kw);
    let params = head(tail(tail(d)));
    let rest = tail(tail(tail(d)));
    let mod_ctx = xar_env_to_mod_ctx(env);
    let (has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body) = xar_split_defun_parts_ev(rest, None);
    let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, None, mod_ctx)
} else {
    (None, None, None)
};
    let (pnames, ptypes, _has_rest, _pr, _up, env1) = xar_cpp_bind_params(params, None, env, stbl);
    let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_cpp_body_values_arity(body) });
    let ret_ann = (if al_truthy(&(has_ret)) { xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl, None) } else { (if (inferred_mv >= 2) { xar_cpp_tuple_alval_loop(inferred_mv, None) } else { "AlVal" }) });
    let (tps, reqs, wps, wargs) = xar_cpp_bool_wrap_parts(pnames, ptypes, 0, None, None, None, None);
    concat("template <", string_join(tps, ", "), ">\n", "requires (", string_join(reqs, " && "), ")\n", "[[nodiscard]] inline ", ret_ann, " ", ov_name, "(", string_join(wps, ", "), ") {\n", "  return ", helper_name, "(", string_join(wargs, ", "), ");\n", "}\n")
}

/// Rename one C++20 impl member when its trait does not own the bare method name, when an earlier
/// impl in the same namespace claims the same overload signature, when a cross-namespace impl lives
/// in another module's namespace, or when a `bool` impl member is fronted by a forwarding template;
/// a parameterized impl's own type variables ride along on every shape.
pub fn xar_cpp_impl_member_for(f: Val, d: Val, tkey: String, env: Val, stbl: Val) -> Val {
    let cm = xar_env_curmod(env);
    let tmod = xar_trait_key_mod(tkey, stbl);
    let cross_ns = ((!cm.is_none()) && ((!tmod.is_none()) && (!(cm == tmod))));
    let mraw = xar_impl_member_name(d);
    let cs = xar_map_list(
        xar_impl_cons(f),
        (|c| {
            head(c)
        })
    );
    let sig = xar_cpp_member_sig_key(d, tkey, env, stbl);
    let collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(tkey, stbl), f, cm, sig, tkey, env, stbl);
    if (al_truthy(&(cross_ns)) ||
        al_truthy(&(collides)) ||
        al_truthy(&(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl)))) {
        let (_traw, ty) = xar_impl_hdr(f);
        xar_impl_member_rename(xar_impl_base_raw_in(tkey, cm, ty), d, cs)
    } else if al_truthy(&(xar_trait_owns_method_p(tkey, string_downcase(mraw), stbl))) {
        xar_impl_member_generic(d, cs)
    } else {
        xar_impl_member_generic(
            cons(head(d), cons(string_to_symbol(xar_cpp_method_raw(tkey, mraw, stbl)), tail(tail(d)))),
            cs
        )
    }
}

/// Rename every member of an impl that needs a trait-qualified or collision-disambiguated C++ name.
pub fn xar_cpp_impl_members_named(f: Val, tkey: String, env: Val, stbl: Val) -> Val {
    xar_map_list(
        xar_impl_members(f),
        (|d| {
            xar_cpp_impl_member_for(f, d, tkey, env, stbl)
        })
    )
}

/// Emit one `{ m(x, y) } -> std::convertible_to<R>;` requirement per trait method.
pub fn xar_cpp_concept_reqs(ms: Val, tkey: String, env: Val, stbl: Val, kw: Val, tpset: Val, acc: XarStrlist) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let call = concat(xar_cpp_fn_name_for(xar_cpp_method_raw(tkey, mraw, stbl), xar_env_curmod(env), kw), "(", xar_cpp_concept_args(params, mraw, kw, None), ")");
        xar_cpp_concept_reqs(tail(ms), tkey, env, stbl, kw, tpset, cons(
            if al_truthy(&(has_ret)) {
                concat("  { ", call, " } -> std::convertible_to<", xar_cpp_render_ret_type_tp(ret, kw, env, stbl, tpset), ">;\n")
            } else {
                concat("  { ", call, " };\n")
            },
            acc
        ))
    }
}

/// Argument names of one trait method, as the concept's requirement spells them.
pub fn xar_cpp_concept_args(params: Val, mraw: String, kw: Val, acc: XarStrlist) -> String {
    if (!pairp(params)) {
        string_join(reverse(acc), ", ")
    } else {
        let (psym, _ht, _ty) = xar_split_typed_item(head(params));
        xar_cpp_concept_args(tail(params), mraw, kw, cons(xar_cpp_concept_pname(mraw, psym.to_string(), kw), acc))
    }
}

/// Emit prototypes (and constrained `bool` forwarding templates) for every member of one impl.
pub fn xar_cpp_impl_protos_for(f: Val, ds: Val, tkey: String, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ds);
        let named = xar_cpp_impl_member_for(f, d, tkey, env, stbl);
        let proto = xar_cpp_render_defun_proto(named, "pub", env, stbl);
        let wrap = if al_truthy(&(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl))) {
            xar_cpp_bool_wrap_decl(f, d, tkey, env, stbl)
        } else {
            ""
        };
        xar_cpp_impl_protos_for(f, tail(ds), tkey, env, stbl, cons(concat(proto, wrap), acc))
    }
}

/// Emit constrained `bool` forwarding templates for an orphan impl whose trait was not declared here.
pub fn xar_cpp_impl_bool_wraps(f: Val, ds: Val, tkey: String, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ds);
        let wrap = if al_truthy(&(xar_cpp_bool_wrap_p(f, d, tkey, env, stbl))) {
            concat(xar_cpp_bool_wrap_decl(f, d, tkey, env, stbl), "\n")
        } else {
            ""
        };
        xar_cpp_impl_bool_wraps(f, tail(ds), tkey, env, stbl, (if (wrap.len() == 0) { acc } else { cons(wrap, acc) }))
    }
}

/// Hoist prototypes of every impl record of a trait that lives in `want-mod` (including top-level
/// caller-side impls that reopen `namespace want-mod`) above its concept so constrained generics
/// inside the module see caller-side overloads during phase-1 lookup.
pub fn xar_cpp_trait_impl_protos(recs: Val, tkey: String, want_mod: Val, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if recs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let rec = head(recs);
        let rf = xar_impl_rec_form(rec);
        let rm = xar_impl_rec_mod(rec);
        let renv = xar_impl_rec_env(rec, env);
        xar_cpp_trait_impl_protos(tail(recs), tkey, want_mod, env, stbl, if ((rm == want_mod) || (rm.is_none() && (!want_mod.is_none()))) {
            cons(xar_cpp_impl_protos_for(rf, xar_impl_members(rf), tkey, renv, stbl, None), acc)
        } else {
            acc
        })
    }
}

/// Prototypes of one impl's members.
pub fn xar_cpp_impl_protos(ds: Val, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_cpp_impl_protos(tail(ds), env, stbl, cons(xar_cpp_render_defun_proto(head(ds), "pub", env, stbl), acc))
    }
}

/// Render a Wave-T9C trait as a C++20 concept conjoined with its `:super` concepts: the impls provide
/// plain overloads, so the concept states exactly the call expressions a conforming type must support.
pub fn xar_cpp_render_trait_env(f: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_t15_trait_p(f))) {
        concat(xar_t18b_trait_eff_comment(f, "// "), xar_t15_cpp_render_trait(f, env, stbl), xar_t18b_cpp_dyn_companion(f, env, stbl))
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
        let tvlow = (if (tyvar == "") { "a" } else { tyvar });
        let tv = xar_pascal_ident(tvlow, kw);
        let tpset = map_put(HashMap::new(), tvlow, tv);
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        let ms = xar_trait_methods(f);
        let protos = xar_cpp_trait_impl_protos(xar_trait_impl_recs(tkey, stbl), tkey, cm, env, stbl, None);
        let ps = xar_cpp_concept_params(ms, env, stbl_tp, kw, tpset, HashMap::new(), None);
        let reqs = xar_cpp_concept_reqs(ms, tkey, env, stbl_tp, kw, tpset, None);
        let sups = xar_map_list(
            xar_trait_super_raws(f),
            (|r| {
                concat(xar_cpp_trait_name_in(r, env, stbl, kw), "<", tv, ">")
            })
        );
        let sup_pfx = if sups.is_none() {
            ""
        } else {
            concat(string_join(sups, " && "), (if (reqs.len() == 0) { "" } else { " && " }))
        };
        concat((if (protos.len() == 0) { "" } else { concat(protos, "\n") }), "// ", xar_cpp_sanitize_comment(xar_trait_note(cname), None), "\n", xar_t18b_trait_eff_comment(f, "// "), if sups.is_none() {
            ""
        } else {
            concat("// Supertraits: every ", cname, " type also satisfies ", string_join(sups, ", "), ".\n")
        }, "template <typename ", tv, ">\n", (if ((reqs.len() == 0) && sups.is_none()) { concat("concept ", cname, " = true;\n\n") } else { (if (reqs.len() == 0) { concat("concept ", cname, " = ", sup_pfx, ";\n\n") } else { concat("concept ", cname, " = ", sup_pfx, "requires", (if (ps.len() == 0) { "" } else { concat("(", ps, ")") }), " {\n", reqs, "};\n\n") }) }), if xar_trait_defaults(f).is_none() {
            ""
        } else {
            concat("// Default methods ", string_join(xar_trait_default_lows(f), ", "), ": an impl omitting one forwards to its shared constrained template.\n\n")
        }, xar_t18b_cpp_dyn_companion(f, env, stbl))
    }
}

/// Spell a parameterized impl's constraints as `Eq<A> && Show<B>` for its requires note.
pub fn xar_cpp_cons_note(cs: Val, stbl: Val, kw: Val) -> String {
    string_join(
        xar_filter(
            xar_map_list(
                cs,
                (|c| {
                    let tv = xar_pascal_ident(string_downcase(head(c).to_string()), kw);
                    string_join(
                        xar_map_list(
                            tail(c),
                            (|b| {
                                concat(xar_cpp_trait_name(b.to_string(), stbl, kw), "<", tv, ">")
                            })
                        ),
                        " && "
                    )
                })
            ),
            (|x| {
                (x.len() > 0)
            })
        ),
        " && "
    )
}

/// Render a Wave-T9C impl in C++20: each member becomes a plain overload of the trait method; a
/// top-level impl for an inline module's trait reopens that namespace so `m::cmp` finds the overload.
pub fn xar_cpp_render_impl_env(f: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_t15_impl_p(f, env, stbl))) {
        xar_t15_cpp_render_impl(f, env, stbl)
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tmod = xar_trait_key_mod(tkey, stbl);
        let cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
        let wraps = if (xar_trait_form_of(tkey, stbl)).is_none() {
            xar_cpp_impl_bool_wraps(f, xar_impl_members(f), tkey, env, stbl, None)
        } else {
            ""
        };
        let defs = xar_cpp_render_impl_defs(xar_cpp_impl_members_named(f, tkey, env, stbl), env, stbl, None);
        let body = concat("// ", xar_cpp_sanitize_comment(concat("Alien impl (", cname, " ", xar_ty_expr_label(ty), ")"), None), "\n", if al_truthy(&(xar_impl_param_p(f))) {
            concat("// requires: ", xar_cpp_sanitize_comment(xar_cpp_cons_note(xar_impl_cons(f), stbl, kw), None), " (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)\n")
        } else {
            ""
        }, defs, wraps);
        if (cm.is_none() && (!tmod.is_none())) {
            let ns = xar_cpp_fmt_mod_path(tmod, kw);
            concat("namespace ", ns, " {\n\n", body, "}  // namespace ", ns, "\n\n")
        } else {
            body
        }
    }
}

/// Render the member definitions of a C++20 impl as overloads of the trait method name.
pub fn xar_cpp_render_impl_defs(ds: Val, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_cpp_render_impl_defs(tail(ds), env, stbl, cons(xar_cpp_render_defun_env(head(ds), "pub", env, stbl), acc))
    }
}

/// Format C++20 template header `template <typename A, typename B>\n` (or with `= AlVal` defaults on class/alias templates).
pub fn xar_cpp_fmt_tparams_decl_opts(tvars: Val, with_defaults: Val, acc: Val) -> Val {
    if tvars.is_none() {
        if acc.is_none() {
            ""
        } else {
            concat("template <", string_join(reverse(acc), ", "), ">\n")
        }
    } else {
        let entry = if al_truthy(&(with_defaults)) {
            concat("typename ", head(tvars), " = AlVal")
        } else {
            concat("typename ", head(tvars))
        };
        xar_cpp_fmt_tparams_decl_opts(tail(tvars), with_defaults, cons(entry, acc))
    }
}

/// Format C++20 template header `template <typename A, typename B>\n` without default template arguments.
pub fn xar_cpp_fmt_tparams_decl(tvars: Val, acc: Val) -> Val {
    xar_cpp_fmt_tparams_decl_opts(tvars, None, acc)
}

/// Format one constrained C++20 template parameter: the terse `Ord A` form for a single constraint,
/// plain `typename A` when several constraints move to the trailing `requires` clause.
pub fn xar_cpp_tparam_entry(tv: Val, cs: Val, env: Val, stbl: Val, kw: Val, with_defaults: Val, multi: Val) -> String {
    let head_2 = if (al_truthy(&(multi)) || cs.is_none()) {
        concat("typename ", tv)
    } else {
        concat(xar_cpp_trait_name_in(head(cs), env, stbl, kw), " ", tv)
    };
    if al_truthy(&(with_defaults)) {
        concat(head_2, " = AlVal")
    } else {
        head_2
    }
}

/// Build the trailing `requires (Ord<A> && Eq<A>)` clause for parameters carrying several constraints.
pub fn xar_cpp_requires_terms(tvars: Val, bounds: Val, env: Val, stbl: Val, kw: Val, acc: XarStrlist) -> XarStrlist {
    if tvars.is_none() {
        reverse(acc)
    } else {
        let cs = (if bounds.is_none() { None } else { head(bounds) });
        xar_cpp_requires_terms(tail(tvars), (if bounds.is_none() { None } else { tail(bounds) }), env, stbl, kw, xar_rev_append(
            xar_map_list(
                cs,
                (|c| {
                    concat(xar_cpp_trait_name_in(c, env, stbl, kw), "<", head(tvars), ">")
                })
            ),
            acc
        ))
    }
}

/// True when some bound names a trait declared outside the namespace this declaration is emitted in.
/// A concept is checked by unqualified lookup at its own definition context, which cannot see a
/// namespace's impl overloads (and a fundamental type such as `int64_t` brings no ADL), so such a
/// bound is kept as a comment instead of a constraint that can never be satisfied.
pub fn xar_cpp_bound_out_of_ns_p(bounds: Val, env: Val, stbl: Val) -> bool {
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    (if (!cm.is_none()) { xar_cpp_bounds_outside_p(bounds, cm, env, stbl) } else { None })
}

/// True when any parameter's constraint list names a trait homed outside `cm`.
// local
fn xar_cpp_bounds_outside_p(bounds: Val, cm: String, env: Val, stbl: Val) -> bool {
    if bounds.is_none() {
        None
    } else if al_truthy(&(xar_cpp_cs_outside_p(head(bounds), cm, env, stbl))) {
        true
    } else {
        xar_cpp_bounds_outside_p(tail(bounds), cm, env, stbl)
    }
}

/// True when any trait of one constraint list is homed outside `cm`.
// local
fn xar_cpp_cs_outside_p(cs: Val, cm: String, env: Val, stbl: Val) -> bool {
    if cs.is_none() {
        None
    } else if (!(xar_trait_key_mod(xar_resolve_trait_key_env(head(cs), env, stbl), stbl) == cm)) {
        true
    } else {
        xar_cpp_cs_outside_p(tail(cs), cm, env, stbl)
    }
}

/// Format the C++20 template header of a Wave-T9C constrained declaration, keeping declaration and
/// definition textually identical so the two agree on their constraints.
pub fn xar_cpp_tparams_decl_b(tvars: Val, bounds: Val, env: Val, stbl: Val, kw: Val, with_defaults: Val, acc: XarStrlist) -> String {
    let multi = xar_multi_bound_p(bounds);
    if tvars.is_none() {
        ""
    } else if al_truthy(&(xar_cpp_bound_out_of_ns_p(bounds, env, stbl))) {
        concat("// requires: ", string_join(xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, None), " && "), " (checked by Alien; a concept declared outside this namespace cannot see its impl overloads)\n", xar_cpp_fmt_tparams_decl_opts(tvars, with_defaults, None))
    } else {
        concat("template <", string_join(xar_cpp_tparam_entries(tvars, bounds, env, stbl, kw, with_defaults, multi, None), ", "), ">\n", if al_truthy(&(multi)) {
            concat("requires (", string_join(xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, None), " && "), ")\n")
        } else {
            ""
        })
    }
}

/// Format every constrained template parameter of a declaration in order.
pub fn xar_cpp_tparam_entries(tvars: Val, bounds: Val, env: Val, stbl: Val, kw: Val, with_defaults: Val, multi: Val, acc: XarStrlist) -> XarStrlist {
    if tvars.is_none() {
        reverse(acc)
    } else {
        xar_cpp_tparam_entries(tail(tvars), (if bounds.is_none() { None } else { tail(bounds) }), env, stbl, kw, with_defaults, multi, cons(
            xar_cpp_tparam_entry(head(tvars), (if bounds.is_none() { None } else { head(bounds) }), env, stbl, kw, with_defaults, multi),
            acc
        ))
    }
}

/// Format C++20 template argument list `<A, B>` when type params are non-empty.
pub fn xar_cpp_fmt_tparams_use(tvars: Val) -> Val {
    if tvars.is_none() {
        ""
    } else {
        concat("<", string_join(tvars, ", "), ">")
    }
}

/// Follow prescanned C++20 `type` alias expansions up to 8 hops so `OptScore`/`StrList`/`ScoreCard` resolve to `std::optional`/`std::vector`/`std::tuple`.
pub fn xar_cpp_resolve_alias_loop(ty: Val, cm: Val, aliases: Val, depth: Val) -> Val {
    if ((!stringp(ty)) || aliases.is_none() || (depth <= 0)) {
        ty
    } else {
        let q = (if cm.is_none() { None } else { aliases.get(concat(cm, "::", ty)) });
        let hit = (if stringp(q) { q } else { aliases.get(ty) });
        if (stringp(hit) && (!(hit == ty))) {
            xar_cpp_resolve_alias_loop(hit, cm, aliases, al_wrap((depth - 1)))
        } else {
            ty
        }
    }
}

/// Resolve a rendered C++20 type string through any prescanned `type` aliases in scope.
pub fn xar_cpp_resolve_alias(ty: Val, env: Val, stbl: Val) -> Val {
    if ((!stringp(ty)) || stbl.is_none()) {
        ty
    } else {
        let aliases = stbl.get("__cpp_aliases");
        let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
        if aliases.is_none() {
            ty
        } else {
            xar_cpp_resolve_alias_loop(ty, cm, aliases, 8)
        }
    }
}

/// Split top-level comma-separated template arguments inside `<...>` respecting nested angle brackets.
pub fn xar_cpp_split_targs_loop(s: Val, i: Val, n: Val, start: Val, depth: Val, acc: Val) -> Val {
    if (i >= n) {
        let part = xar_cpp_trim_spaces((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        reverse((if (part.len() > 0) { cons(part, acc) } else { acc }))
    } else {
        let c = al_at(s, i);
        if (c == 60) {
            xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, start, al_wrap((depth + 1)), acc)
        } else if (c == 62) {
            xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, start, (if (depth > 0) { al_wrap((depth - 1)) } else { 0 }), acc)
        } else if ((c == 44) && (depth == 0)) {
            let part = xar_cpp_trim_spaces((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), 0, cons(part, acc))
        } else {
            xar_cpp_split_targs_loop(s, al_wrap((i + 1)), n, start, depth, acc)
        }
    }
}

/// Strip leading and trailing ASCII spaces from a template argument slice.
pub fn xar_cpp_trim_spaces_l(s: Val, i: Val, n: Val) -> Val {
    if ((i < n) && (al_at(s, i) == 32)) {
        xar_cpp_trim_spaces_l(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Strip trailing ASCII spaces from a template argument slice.
pub fn xar_cpp_trim_spaces_r(s: Val, i: Val, lo: Val) -> Val {
    if ((i > lo) && (al_at(s, al_wrap((i - 1))) == 32)) {
        xar_cpp_trim_spaces_r(s, al_wrap((i - 1)), lo)
    } else {
        i
    }
}

/// Trim ASCII spaces around a C++20 type argument string.
pub fn xar_cpp_trim_spaces(s: Val) -> Val {
    let n = s.len();
    let lo = xar_cpp_trim_spaces_l(s, 0, n);
    let hi = xar_cpp_trim_spaces_r(s, n, lo);
    if ((lo == 0) && (hi == n)) {
        s
    } else {
        (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Extract the list of top-level template argument strings from `"<T1, T2>"`.
pub fn xar_cpp_split_targs(targs_str: Val) -> Val {
    let n = targs_str.len();
    if ((n >= 2) && (al_at(targs_str, 0) == 60) && (al_at(targs_str, al_wrap((n - 1))) == 62)) {
        xar_cpp_split_targs_loop(targs_str, 1, al_wrap((n - 1)), 1, 0, None)
    } else {
        None
    }
}

/// Extract element type strings from a `std::tuple<T1, T2, ...>` string, or `nil` if not a tuple.
pub fn xar_cpp_tuple_elem_tys(ty_res: Val) -> Val {
    if (stringp(ty_res) && (ty_res.len() > 12) && al_truthy(&(string_eq_at(ty_res, 0, "std::tuple<")))) {
        xar_cpp_split_targs((&ty_res[10..ty_res.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

/// Return true when `stbl` indicates we are currently emitting inside a function or lambda body (so local captures are legal).
pub fn xar_cpp_in_fn_p(stbl: Val) -> Val {
    ((!stbl.is_none()) && (!stbl.get("__cpp_in_fn").is_none()))
}

/// Return `"[&]"` inside a function/lambda body and `"[]"` at namespace scope (C++20 forbids capture-defaults on non-local lambdas).
pub fn xar_cpp_cap_ref(stbl: Val) -> Val {
    if al_truthy(&(xar_cpp_in_fn_p(stbl))) {
        "[&]"
    } else {
        "[]"
    }
}

/// Return `"[=]"` inside a function/lambda body and `"[]"` at namespace scope for escaping closures and futures.
pub fn xar_cpp_cap_val(stbl: Val) -> Val {
    if al_truthy(&(xar_cpp_in_fn_p(stbl))) {
        "[=]"
    } else {
        "[]"
    }
}

/// Return `stbl` marked with `__cpp_in_fn = t` for rendering inside a function or lambda body.
pub fn xar_cpp_stbl_in_fn(stbl: Val) -> Val {
    map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__cpp_in_fn", true)
}

/// Test whether raw symbol string `s` is a self-evaluating Alien keyword symbol (`:code`, `:ok`, etc.).
pub fn xar_cpp_keyword_sym_p(s: Val) -> Val {
    (stringp(s) && ((s.len() >= 2) && (al_at(s, 0) == 58)))
}

/// Render an integer literal for C++20 as exact `int64_t{...}` (never 32-bit `int`), wrapping values outside 64-bit range in `al_big_int("...")`.
pub fn xar_cpp_int_lit(q: Val) -> Val {
    if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
        concat("al_big_int(\"", q.to_string(), "\")")
    } else if (q == -9223372036854775808) {
        "int64_t{-9223372036854775807LL-1}"
    } else if ((q > 2147483647) || (q < -2147483648)) {
        concat("int64_t{", q.to_string(), "LL}")
    } else {
        concat("int64_t{", q.to_string(), "}")
    }
}

/// Render a quoted list as a readable C++20 `sexp(...)` AST builder expression, or `al_cons` for dotted tails.
pub fn xar_cpp_render_quote_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xar_fmt_delim("sexp(", ")", reverse(acc), "  ", None, 88)
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_cpp_render_quote_list(tail(xs), cons(xar_cpp_render_quote(head(xs)), acc))
    } else {
        xar_cpp_fold_cons(acc, xar_cpp_render_quote(xs))
    }
}

/// Render a quasiquoted list via `sexp(...)` or `al_cons` chains while threading quasiquote nesting depth.
pub fn xar_cpp_render_qq_list(xs: Val, env: Val, stbl: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        xar_fmt_delim("sexp(", ")", reverse(acc), "  ", None, 88)
    } else if pairp(xs) {
        xar_cpp_render_qq_list(tail(xs), env, stbl, depth, cons(xar_cpp_render_qq(head(xs), env, stbl, depth), acc))
    } else {
        xar_cpp_fold_cons(acc, xar_cpp_render_qq(xs, env, stbl, depth))
    }
}

/// Parenthesize a C++20 subexpression when needed so unary operators, member access, or calls bind safely.
pub fn xar_cpp_wrap_recv(s: Val) -> Val {
    let n = s.len();
    if (n == 0) {
        "nullptr"
    } else {
        let c0 = al_at(s, 0);
        if ((c0 == 45) ||
            (c0 == 33) ||
            (c0 == 126) ||
            (al_truthy(&(xar_str_contains_p(s, " "))) &&
                (!(al_truthy(&(xar_balanced_wrap_p(s, 40, 41))))) &&
                (!(al_truthy(&(xar_balanced_wrap_p(s, 91, 93))))))) {
            concat("(", s, ")")
        } else {
            s
        }
    }
}

/// Check whether an expression statically yields C++20 `bool` (including `string-eq-at`, `mapp`, `futurep`, and prescanned `-> bool` calls).
pub fn xar_cpp_static_bool_p(expr: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_static_bool_p(expr, env))) {
        (!(pairp(expr) && symbolp(head(expr)) && (head(expr).to_string() == "or") && tail(expr).is_none()))
    } else if (!(pairp(expr) && symbolp(head(expr)))) {
        None
    } else {
        let hn = head(expr).to_string();
        let local = (!xar_env_rmap(env).get(hn).is_none());
        if ((!al_truthy(&(local))) &&
            ((hn == "string-eq-at") ||
                (hn == "mapp") ||
                (hn == "listp") ||
                (hn == "futurep") ||
                (hn == "pidp") ||
                (hn == "fnp") ||
                (hn == "!=") ||
                (hn == "fx!=") ||
                (hn == "f64!=") ||
                (hn == "/="))) {
            true
        } else if ((!stbl.is_none()) && (!stbl.get("__cpp_fn_bool").is_none())) {
            let bfns = stbl.get("__cpp_fn_bool");
            let cm = xar_env_curmod(env);
            let low = string_downcase(hn);
            (((!cm.is_none()) && bfns.contains_key(concat(cm, "/", low))) || bfns.contains_key(low))
        } else {
            None
        }
    }
}

/// Check whether every expression in a list statically yields C++20 `bool`.
pub fn xar_cpp_all_static_bool_p(xs: Val, env: Val, stbl: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if al_truthy(&(xar_cpp_static_bool_p(head(xs), env, stbl))) {
        xar_cpp_all_static_bool_p(tail(xs), env, stbl)
    } else {
        None
    }
}

/// Return true iff an Alien type expression resolves through aliases and optional `?` to a `list` type.
pub fn xar_cpp_alien_ty_is_list_p(ty: Val, env: Val, stbl: Val) -> Val {
    let t1 = xar_canon_or_nil_ty(xar_expand_ty_alias(ty, env, stbl, 8));
    if symbolp(t1) {
        let (_b, nm) = xar_strip_bang(string_downcase(t1.to_string()));
        (nm == "list")
    } else if (pairp(t1) && symbolp(head(t1))) {
        let (_b, hn) = xar_strip_bang(string_downcase(head(t1).to_string()));
        if (hn == "list") {
            true
        } else if ((hn == "?") && pairp(tail(t1))) {
            xar_cpp_alien_ty_is_list_p(head(tail(t1)), env, stbl)
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true iff an Alien expression statically yields a `list`-typed value (distinct from `vec`/`pvec`).
pub fn xar_cpp_expr_is_list_p(expr: Val, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else if expr.is_none() {
        None
    } else if symbolp(expr) {
        let nm = xar_cpp_env_lookup(expr.to_string(), env, stbl);
        (!((stbl.get(concat("__cpp_is_list_", nm))).is_none()))
    } else if (pairp(expr) && symbolp(head(expr))) {
        let hn = head(expr).to_string();
        let args = tail(expr);
        let n = xar_proper_list_len(args);
        let local = (!xar_env_rmap(env).get(hn).is_none());
        if ((!al_truthy(&(local))) && (hn == "list")) {
            true
        } else if ((!al_truthy(&(local))) && ((hn == "map-keys") || (hn == "map-vals")) && (n == 1)) {
            true
        } else if ((!al_truthy(&(local))) &&
            ((hn == "cdr") || (hn == "cddr") || (hn == "cdar") || (hn == "reverse")) &&
            (n == 1)) {
            xar_cpp_expr_is_list_p(head(args), env, stbl)
        } else if ((!al_truthy(&(local))) && (hn == "cons") && (n == 2)) {
            xar_cpp_expr_is_list_p(head(tail(args)), env, stbl)
        } else if ((!al_truthy(&(local))) && (hn == "append") && (n >= 2)) {
            xar_cpp_expr_is_list_p(head(args), env, stbl)
        } else if ((!al_truthy(&(local))) && (hn == "if") && (n >= 2)) {
            let th = head(tail(args));
            let el = (if (n >= 3) { head(tail(tail(args))) } else { None });
            al_or(
                if al_truthy(&(xar_cpp_expr_is_list_p(th, env, stbl))) {
                    (if el.is_none() { true } else { xar_cpp_expr_is_list_p(el, env, stbl) })
                } else {
                    None
                },
                || (if th.is_none() { xar_cpp_expr_is_list_p(el, env, stbl) } else { None })
            )
        } else {
            let lfns = stbl.get("__cpp_fn_list");
            if lfns.is_none() {
                None
            } else {
                let cm = xar_env_curmod(env);
                let low = string_downcase(hn);
                (((!cm.is_none()) && lfns.contains_key(concat(cm, "/", low))) || lfns.contains_key(low))
            }
        }
    } else {
        None
    }
}

/// Render an expression in C++20 boolean context using native `!`/`&&`/`||` and `al_truthy(...)` when non-boolean.
pub fn xar_cpp_render_cond(expr: Val, env: Val, stbl: Val) -> Val {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if al_truthy(&(xar_t18_predicate_p(expr))) {
        xar_t18_expr(expr, env, stbl, "cpp")
    } else if expr.is_none() {
        "false"
    } else if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        concat("(!", xar_cpp_wrap_recv(xar_cpp_render_cond(head(args), env, stbl)), ")")
    } else if ((!al_truthy(&(local))) && (hn == "and") && (n == 0)) {
        "true"
    } else if ((!al_truthy(&(local))) && (hn == "or") && (n == 0)) {
        "false"
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n == 1)) {
        xar_cpp_render_cond(head(args), env, stbl)
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        xar_fmt_bin_chain(
            xar_cpp_render_cond_list(args, env, stbl, None),
            (if (hn == "and") { "&&" } else { "||" }),
            "  ",
            92
        )
    } else {
        let s = xar_cpp_render_expr(expr, env, stbl);
        if (al_truthy(&(xar_cpp_static_bool_p(expr, env, stbl))) ||
            (symbolp(expr) && (!stbl.is_none()) && (stbl.get(concat("__cpp_ltype_", s)) == "bool"))) {
            s
        } else if al_truthy(&(xar_cpp_expr_is_list_p(expr, env, stbl))) {
            concat("(!al_list_empty(", s, "))")
        } else {
            concat("al_truthy(", s, ")")
        }
    }
}

/// Return capped C++20 2-space indentation (<= 200 levels) for chained `al_and`/`al_or` assembly.
// local
fn xar_cpp_andor_pad(depth: i64) -> String {
    xar_cpp_indent((if (depth > 200) { 200 } else { depth }))
}

/// Find the index right after the last non-static-bool operand for C++20 `and`/`or` (O(N), tail-recursive).
// local
fn xar_cpp_andor_bt_start(xs: Val, env: Val, stbl: Val, idx: i64, last_nb: i64) -> i64 {
    if (!pairp(xs)) {
        al_wrap((last_nb + 1))
    } else {
        let nxt = (if al_truthy(&(xar_cpp_static_bool_p(head(xs), env, stbl))) { last_nb } else { idx });
        xar_cpp_andor_bt_start(tail(xs), env, stbl, al_wrap((idx + 1)), nxt)
    }
}

/// Assemble outer multiline C++20 `al_and`/`al_or` frames in O(N) with a single `bytes-concat`.
// local
fn xar_cpp_andor_ml(fn_: String, frames: Val, acc: String, depth: i64, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> String {
    if frames.is_none() {
        let mid = xar_indent_cont(acc, xar_cpp_andor_pad(depth));
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    } else {
        let fr = head(frames);
        let first_s = fr[0];
        let cap = fr[1];
        let p0 = xar_cpp_andor_pad(depth);
        let p1 = xar_cpp_andor_pad(al_wrap((depth + 1)));
        let p2 = xar_cpp_andor_pad(al_wrap((depth + 2)));
        let pfx = concat(fn_, "(\n", p1, xar_indent_cont(first_s, p1), ",\n", p1, cap, "() -> AlVal {\n", p2, "return ");
        let sfx = concat(";\n", p1, "}\n", p0, ")");
        xar_cpp_andor_ml(fn_, tail(frames), acc, al_wrap((depth + 2)), cons(pfx, rev_pfxs), cons(sfx, sfxs))
    }
}

/// Fold inner C++20 `al_and`/`al_or` frames inline while <= 92 chars with no newline, then assemble in O(N).
// local
fn xar_cpp_andor_fold(fn_: String, frames: Val, acc: String) -> String {
    if frames.is_none() {
        acc
    } else {
        let fr = head(frames);
        let first_s = fr[0];
        let cap = fr[1];
        let can_in = ((acc.len() <= 92) && (string_find(acc, "\n", 0) < 0));
        let inline = if al_truthy(&(can_in)) {
            concat(fn_, "(", first_s, ", ", cap, "() -> AlVal { return ", acc, "; })")
        } else {
            ""
        };
        if (al_truthy(&(can_in)) && (inline.len() <= 92) && (string_find(inline, "\n", 0) < 0)) {
            xar_cpp_andor_fold(fn_, tail(frames), inline)
        } else {
            xar_cpp_andor_ml(fn_, reverse(frames), acc, 0, None, None)
        }
    }
}

/// Tail-recursively collect C++20 `al_and`/`al_or` operand frames left-to-right up to any static-bool suffix.
// local
fn xar_cpp_andor_collect(hn: Val, fn_: String, args: Val, env: Val, stbl: Val, idx: i64, bt_start: i64, frames: Val) -> String {
    if (!pairp(tail(args))) {
        xar_cpp_andor_fold(fn_, frames, xar_cpp_render_expr(head(args), env, stbl))
    } else if (idx >= bt_start) {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        let tail_s = xar_fmt_bin_chain(vals, (if (hn == "and") { "&&" } else { "||" }), "  ", 92);
        xar_cpp_andor_fold(fn_, frames, tail_s)
    } else {
        let cap = xar_cpp_cap_ref(stbl);
        let stbl_in = xar_cpp_stbl_in_fn(stbl);
        let first_s = xar_cpp_render_expr(head(args), env, stbl);
        xar_cpp_andor_collect(hn, fn_, tail(args), env, stbl_in, al_wrap((idx + 1)), bt_start, cons(vec![first_s, cap], frames))
    }
}

/// Render value-producing `and`/`or` in C++20, using native `&&`/`||` when statically boolean and lazy `al_and`/`al_or` otherwise.
pub fn xar_cpp_render_andor(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(args)) {
        if (hn == "and") {
            "true"
        } else {
            "nullptr"
        }
    } else if (!pairp(tail(args))) {
        xar_cpp_render_expr(head(args), env, stbl)
    } else {
        let stbl_in = xar_cpp_stbl_in_fn(stbl);
        let bt_in = xar_cpp_andor_bt_start(tail(args), env, stbl_in, 1, 0);
        let bt_start = if ((bt_in == 1) && al_truthy(&(xar_cpp_static_bool_p(head(args), env, stbl)))) {
            0
        } else {
            bt_in
        };
        xar_cpp_andor_collect(hn, (if (hn == "and") { "al_and" } else { "al_or" }), args, env, stbl, 0, bt_start, None)
    }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to their corresponding C++20 infix operator tokens.
pub fn xar_cpp_infix_op(hn: Val) -> Val {
    if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
        "+"
    } else if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
        "-"
    } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
        "*"
    } else if ((hn == "/") || (hn == "fx/") || (hn == "f64/")) {
        "/"
    } else if ((hn == "mod") || (hn == "fxmod") || (hn == "rem") || (hn == "%")) {
        "%"
    } else if ((hn == "fxand") || (hn == "bit-and")) {
        "&"
    } else if ((hn == "fxor") || (hn == "bit-or")) {
        "|"
    } else if ((hn == "fxxor") || (hn == "bit-xor")) {
        "^"
    } else if ((hn == "fxshl") || (hn == "shl") || (hn == "bit-shl")) {
        "<<"
    } else if ((hn == "fxshr") || (hn == "shr") || (hn == "bit-shr")) {
        ">>"
    } else if ((hn == "<") || (hn == "fx<") || (hn == "f64<")) {
        "<"
    } else if ((hn == "<=") || (hn == "fx<=") || (hn == "f64<=")) {
        "<="
    } else if ((hn == ">") || (hn == "fx>") || (hn == "f64>")) {
        ">"
    } else if ((hn == ">=") || (hn == "fx>=") || (hn == "f64>=")) {
        ">="
    } else if ((hn == "=") || (hn == "fx=") || (hn == "f64=")) {
        "=="
    } else if ((hn == "!=") || (hn == "fx!=") || (hn == "f64!=") || (hn == "/=")) {
        "!="
    } else {
        None
    }
}

/// Check whether a C++20 infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
pub fn xar_cpp_cmp_op_p(op: Val) -> Val {
    (
        (op == "<") ||
        ((op == "<=") || ((op == ">") || ((op == ">=") || ((op == "==") || (op == "!=")))))
    )
}

/// Check whether every AST argument in a list is a side-effect-free atom (literal or symbol).
pub fn xar_cpp_all_atoms_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if al_truthy(&({
        let a = head(xs);
        (a.is_none() || (al_eq(a, true) || (numberp(a) || (f64p(a) || (stringp(a) || symbolp(a))))))
    })) {
        xar_cpp_all_atoms_p(tail(xs))
    } else {
        None
    }
}

/// Bind each operand of a 3+ arg comparison once into `xar_cN` temporaries so non-trivial operands are never evaluated twice.
pub fn xar_cpp_cmp_bind_loop(vals: Val, idx: Val, env: Val, acc_decls: Val, acc_nms: Val) -> Val {
    if vals.is_none() {
        (bytes_concat(reverse(acc_decls)), reverse(acc_nms))
    } else {
        let (nm, env2) = xar_cpp_env_alloc(string_to_symbol(concat("xar_c", idx.to_string())), env);
        xar_cpp_cmp_bind_loop(tail(vals), al_wrap((idx + 1)), env2, cons(concat("const auto ", nm, " = ", head(vals), "; "), acc_decls), cons(nm, acc_nms))
    }
}

/// Render a 3+ operand comparison, evaluating non-trivial operands once inside a single-eval IIFE.
pub fn xar_cpp_render_cmp_chain_safe(op: Val, args: Val, vals: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_cpp_all_atoms_p(args))) {
        xar_cpp_render_cmp_chain(op, vals, None)
    } else {
        let (decls, nms) = xar_cpp_cmp_bind_loop(vals, 0, env, None, None);
        concat(xar_cpp_cap_ref(stbl), "() -> bool { ", decls, "return ", xar_cpp_render_cmp_chain(op, nms, None), "; }()")
    }
}

/// Render an Alien infix call in C++20 with UB-free floored `al_div`/`al_mod`, masked `al_shl`/`al_shr`, unsigned-wrapping `fx*`, and single-eval comparisons.
pub fn xar_cpp_render_infix(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    let op = xar_cpp_infix_op(hn);
    let n = xar_proper_list_len(args);
    if (n == 0) {
        if ((hn == "+") || (hn == "fx+")) {
            "int64_t{0}"
        } else if (hn == "f64+") {
            "0.0"
        } else if ((hn == "*") || (hn == "fx*")) {
            "int64_t{1}"
        } else if (hn == "f64*") {
            "1.0"
        } else {
            concat(xar_cpp_sanitize_ident(hn, xar_env_kw(env)), "()")
        }
    } else if (n == 1) {
        let a0 = xar_cpp_render_expr(head(args), env, stbl);
        if (hn == "f64-") {
            concat("(-", xar_cpp_wrap_recv(a0), ")")
        } else if (hn == "fx-") {
            concat("al_fx_neg(", a0, ")")
        } else if (hn == "-") {
            concat("al_neg(", a0, ")")
        } else if ((hn == "+") ||
            (hn == "fx+") ||
            (hn == "f64+") ||
            (hn == "*") ||
            (hn == "fx*") ||
            (hn == "f64*")) {
            a0
        } else {
            concat(xar_cpp_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")")
        }
    } else if (hn == "/") {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_div", tail(vals), head(vals))
    } else if (hn == "fx/") {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_fx_div", tail(vals), head(vals))
    } else if ((hn == "mod") || (hn == "fxmod") || (hn == "%")) {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_mod", tail(vals), head(vals))
    } else if ((hn == "fxshl") || (hn == "shl") || (hn == "bit-shl")) {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_shl", tail(vals), head(vals))
    } else if ((hn == "fxshr") || (hn == "shr") || (hn == "bit-shr")) {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_shr", tail(vals), head(vals))
    } else if (hn == "fx+") {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_fx_add", tail(vals), head(vals))
    } else if (hn == "fx-") {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_fx_sub", tail(vals), head(vals))
    } else if (hn == "fx*") {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        xar_render_helper_fold("al_fx_mul", tail(vals), head(vals))
    } else if (al_truthy(&(xar_cpp_cmp_op_p(op))) && (n >= 3)) {
        xar_cpp_render_cmp_chain_safe(op, args, xar_cpp_render_expr_list(args, env, stbl, None), env, stbl)
    } else {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        concat("(", string_join(vals, concat(" ", op, " ")), ")")
    }
}

/// Pair alternating key/value C++20 expressions into `{k, v}` entries for a map initializer list.
pub fn xar_cpp_render_map_pairs(vals: XarStrlist, acc: XarStrlist) -> XarStrlist {
    if vals.is_none() {
        reverse(acc)
    } else {
        let k = head(vals);
        let v = al_list_head_or(tail(vals), "nullptr");
        let rem = (if pairp(tail(vals)) { tail(tail(vals)) } else { None });
        xar_cpp_render_map_pairs(rem, cons(concat("{", k, ", ", v, "}"), acc))
    }
}

/// Render `(map k1 v1 ...)` as a C++20 `AlMap{{k1, v1}, ...}` initializer expression.
pub fn xar_cpp_render_map_expr(args: Val, env: Val, stbl: Val) -> Val {
    if args.is_none() {
        "AlMap{}"
    } else {
        let vals = xar_cpp_render_expr_list(args, env, stbl, None);
        let pairs = xar_cpp_render_map_pairs(vals, None);
        xar_fmt_delim("AlMap{", "}", pairs, "  ", true, 88)
    }
}

/// Return the unqualified trailing identifier after the last `::` in a C++20 qualified name.
pub fn xar_cpp_short_type_name(s: Val) -> Val {
    if (!stringp(s)) {
        ""
    } else {
        let pos = xar_cpp_last_colons(s, 0, s.len(), -1);
        if (pos < 0) {
            s
        } else {
            (&s[al_wrap((pos + 2))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Find the last `::` offset in string `s`, or -1 if absent.
pub fn xar_cpp_last_colons(s: Val, i: Val, n: Val, last: Val) -> Val {
    if (al_wrap((i + 1)) >= n) {
        last
    } else if ((al_at(s, i) == 58) && (al_at(s, al_wrap((i + 1))) == 58)) {
        xar_cpp_last_colons(s, al_wrap((i + 2)), n, i)
    } else {
        xar_cpp_last_colons(s, al_wrap((i + 1)), n, last)
    }
}

/// Test whether C++20 type string `lt` matches `tname` (qualified or unqualified, optionally instantiated with `<...>`).
pub fn xar_cpp_type_matches_p(lt: Val, tname: Val) -> Val {
    if (!(stringp(lt) && stringp(tname))) {
        None
    } else {
        let short = xar_cpp_short_type_name(tname);
        if (lt == tname) {
            true
        } else {
            al_or(
                (if (lt.len() > tname.len()) { string_eq_at(lt, 0, concat(tname, "<")) } else { None }),
                || if (lt == short) {
                    true
                } else {
                    (if (lt.len() > short.len()) { string_eq_at(lt, 0, concat(short, "<")) } else { None })
                }
            )
        }
    }
}

/// Extract `<T1, ...>` from `lt` against either qualified `tname` or its unqualified short name.
pub fn xar_cpp_extract_targs_any(lt: Val, tname: Val) -> Val {
    let t1 = xar_cpp_extract_targs(lt, tname);
    if (t1.len() > 0) {
        t1
    } else {
        xar_cpp_extract_targs(lt, xar_cpp_short_type_name(tname))
    }
}

/// Build a default `<AlVal, ...>` template argument list of arity `n` for uninstantiated zero-field generic variants.
pub fn xar_cpp_default_targs_loop(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        concat("<", string_join(acc, ", "), ">")
    } else {
        xar_cpp_default_targs_loop(al_wrap((n - 1)), cons("AlVal", acc))
    }
}

/// Map generic ADT type parameter names (`tps`) to concrete C++20 type argument strings (`targs`).
pub fn xar_cpp_zip_tmap(tps: Val, targs: Val, acc: Val) -> Val {
    if (tps.is_none() || targs.is_none()) {
        acc
    } else {
        xar_cpp_zip_tmap(tail(tps), tail(targs), map_put(acc, head(tps), head(targs)))
    }
}

/// Render ADT constructor field expressions while propagating substituted concrete field types into nested constructors and `if`s, preventing move-ctor hijacking on 1-field self-nested variants.
pub fn xar_cpp_render_adt_fields(ctor_hn: Val, is_unary: Val, args: Val, ftys: Val, tmap: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else if pairp(args) {
        let a = head(args);
        let ft = (if pairp(ftys) { head(ftys) } else { None });
        let rem_ft = (if pairp(ftys) { tail(ftys) } else { None });
        let exp_f = (if ft.is_none() { None } else { (if (symbolp(ft) && (!tmap.is_none()) && tmap.contains_key(string_downcase(ft.to_string()))) { tmap.get(string_downcase(ft.to_string())) } else { (if (!tmap.is_none()) { xar_cpp_render_type_tp(ft, xar_env_kw(env), env, stbl, tmap) } else { xar_cpp_render_type(ft, xar_env_kw(env), env, stbl) }) }) });
        let s0 = if (stringp(exp_f) && (exp_f.len() > 0)) {
            xar_cpp_render_typed_expr(a, exp_f, env, stbl)
        } else {
            xar_cpp_render_expr(a, env, stbl)
        };
        let s = if (al_truthy(&(is_unary)) &&
                stringp(exp_f) &&
                (exp_f.len() > 0) &&
                pairp(a) &&
                symbolp(head(a)) &&
                (head(a).to_string() == ctor_hn)) {
            concat(exp_f, "(", s0, ")")
        } else {
            s0
        };
        xar_cpp_render_adt_fields(ctor_hn, None, tail(args), rem_ft, tmap, env, stbl, cons(s, acc))
    } else {
        reverse(cons(xar_cpp_render_expr(args, env, stbl), acc))
    }
}

/// Render an ADT variant constructor call as a C++20 aggregate brace initialization `Variant<T>{args...}`.
pub fn xar_cpp_render_adt_lit_ty(hn: Val, args: Val, env: Val, stbl: Val, exp_ty: Val) -> Val {
    let (ak, _bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
    let kw = xar_env_kw(env);
    let vname0 = xar_cpp_adt_vname(hn, env, stbl, kw);
    let adt_tname = if ((!ak.is_none()) && (!stbl.is_none())) {
        stbl.get(concat("__cpp_vgeneric_", ak))
    } else {
        None
    };
    let tarity = if ((!ak.is_none()) && (!stbl.is_none())) {
        stbl.get(concat("__cpp_vtarity_", ak))
    } else {
        None
    };
    let targs0 = if (!adt_tname.is_none()) {
        xar_cpp_extract_targs_any(exp_ty, adt_tname)
    } else {
        xar_cpp_extract_targs_any(exp_ty, vname0)
    };
    let vinfo = if ((!ak.is_none()) && (!stbl.is_none())) {
        stbl.get(concat("__cpp_vinfo_", ak))
    } else {
        None
    };
    let tmap = if ((!vinfo.is_none()) && (targs0.len() > 0)) {
        xar_cpp_zip_tmap(head(vinfo), xar_cpp_split_targs(targs0), HashMap::new())
    } else {
        None
    };
    let ftys = (if vinfo.is_none() { None } else { tail(vinfo) });
    let is_u = (pairp(args) && tail(args).is_none());
    let vals = if ((!ftys.is_none()) && (!args.is_none())) {
        xar_cpp_render_adt_fields(hn, is_u, args, ftys, tmap, env, stbl, None)
    } else {
        xar_cpp_render_expr_list(args, env, stbl, None)
    };
    let targs = if ((targs0.len() == 0) && vals.is_none() && numberp(tarity) && (tarity > 0)) {
        xar_cpp_default_targs_loop(tarity, None)
    } else {
        targs0
    };
    let vname = concat(vname0, targs);
    if vals.is_none() {
        concat(vname, "{}")
    } else {
        concat(vname, "{", string_join(vals, ", "), "}")
    }
}

/// Overlay a callee module's declared names into `env`'s unqualified import map so cross-module parameter types qualify properly.
pub fn xar_cpp_env_for_callee_mod(env: Val, callee_mod: Val, stbl: Val) -> Val {
    if (callee_mod.is_none() || stbl.is_none() || (callee_mod == xar_env_curmod(env))) {
        env
    } else {
        let mdefs = stbl.get(concat("__mod_defs_", callee_mod));
        if mdefs.is_none() {
            env
        } else {
            let uq0 = {
                let m = xar_env_unqual(env);
                if m.is_none() {
                    HashMap::new()
                } else {
                    m
                }
            };
            let uq1 = xar_env_add_keys(uq0, callee_mod, map_keys(mdefs));
            xar_env_with_mod(env, xar_env_curmod(env), xar_env_aliases(env), uq1)
        }
    }
}

/// Test whether a type AST expression mentions any generic type parameter in `tpset` (so call sites never emit unbound callee type params).
pub fn xar_cpp_ty_mentions_tpset_p(ty: Val, tpset: Val) -> Val {
    if tpset.is_none() {
        None
    } else if symbolp(ty) {
        let (_b, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        tpset.contains_key(nm)
    } else if pairp(ty) {
        al_or(
            xar_cpp_ty_mentions_tpset_p(head(ty), tpset),
            || xar_cpp_ty_mentions_tpset_p(tail(ty), tpset)
        )
    } else {
        None
    }
}

/// Render function call arguments in C++20 while propagating expected parameter types into `nil`, tuples, lists, and generic ADT constructors.
pub fn xar_cpp_render_call_args(xs: Val, ptys: Val, callee_tpset: Val, env: Val, ty_env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        let a = head(xs);
        let et0 = (if pairp(ptys) { head(ptys) } else { None });
        let rem_pt = (if pairp(ptys) { tail(ptys) } else { None });
        let et_head = (if (pairp(et0) && symbolp(head(et0))) { string_downcase(head(et0).to_string()) } else { "" });
        let et_is_tup = (et_head == "tuple");
        let nil_generic = if a.is_none() {
            if (!et0.is_none()) {
                if al_truthy(&(xar_cpp_ty_mentions_tpset_p(et0, callee_tpset))) {
                    (if ((et_head == "list") || (et_head == "vec") || (et_head == "pvec") || (et_head == "map")) { "{}" } else { (if (et_head == "?") { "std::nullopt" } else { None }) })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let str_to_tparam = if stringp(a) {
            (if (!et0.is_none()) { xar_cpp_ty_mentions_tpset_p(et0, callee_tpset) } else { None })
        } else {
            None
        };
        let et = if ((!et0.is_none()) &&
                (!al_truthy(&(et_is_tup))) &&
                al_truthy(&(xar_cpp_ty_mentions_tpset_p(et0, callee_tpset)))) {
            None
        } else {
            et0
        };
        let et_str = (if et.is_none() { None } else { xar_cpp_render_type(et, xar_env_kw(env), ty_env, stbl) });
        let s = (if stringp(nil_generic) { nil_generic } else { (if al_truthy(&(str_to_tparam)) { concat("std::string(", xar_cpp_escape_str(a), ")") } else { (if (stringp(et_str) && (et_str.len() > 0)) { xar_cpp_render_typed_expr(a, et_str, env, stbl) } else { xar_cpp_render_expr(a, env, stbl) }) }) });
        xar_cpp_render_call_args(tail(xs), rem_pt, callee_tpset, env, ty_env, stbl, cons(s, acc))
    } else {
        reverse(cons(xar_cpp_render_expr(xs, env, stbl), acc))
    }
}

/// Check whether an expression produces a boxed `AlBox<T>` value (either a boxed struct accessor call or a local var with `AlBox<` type).
pub fn xar_cpp_expr_is_boxed_p(arg: Val, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else if symbolp(arg) {
        let s = xar_cpp_env_lookup(arg.to_string(), env, stbl);
        let lt = stbl.get(concat("__cpp_ltype_", s));
        if stringp(lt) {
            al_or(string_eq_at(lt, 0, "AlBox<"), || string_eq_at(lt, 0, "std::shared_ptr<"))
        } else {
            None
        }
    } else if (pairp(arg) && symbolp(head(arg)) && (xar_proper_list_len(tail(arg)) == 1)) {
        let bx = stbl.get("__cpp_acc_boxed");
        let hn = head(arg).to_string();
        if (bx.is_none() || (!xar_env_rmap(env).get(hn).is_none())) {
            None
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(hn, None, env, stbl);
            let low = if (!tmod.is_none()) {
                concat(tmod, "/", string_downcase(mem))
            } else {
                {
                    let cm = xar_env_curmod(env);
                    let l0 = string_downcase(hn);
                    if ((!cm.is_none()) && bx.contains_key(concat(cm, "/", l0))) {
                        concat(cm, "/", l0)
                    } else {
                        l0
                    }
                }
            };
            bx.contains_key(low)
        }
    } else {
        None
    }
}

/// Try to resolve a 1-arg `(struct-field x)` call into idiomatic C++20 member access `x.field` (or `x->field` for `AlBox<T>`).
pub fn xar_cpp_try_struct_acc(hn: Val, arg: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!xar_env_rmap(env).get(hn).is_none())) {
        None
    } else {
        let accs = stbl.get("__cpp_accs");
        if accs.is_none() {
            None
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(hn, None, env, stbl);
            let low = if (!tmod.is_none()) {
                concat(tmod, "/", string_downcase(mem))
            } else {
                {
                    let cm = xar_env_curmod(env);
                    let l0 = string_downcase(hn);
                    if ((!cm.is_none()) && accs.contains_key(concat(cm, "/", l0))) {
                        concat(cm, "/", l0)
                    } else {
                        l0
                    }
                }
            };
            let fld = accs.get(low);
            if stringp(fld) {
                let op = (if al_truthy(&(xar_cpp_expr_is_boxed_p(arg, env, stbl))) { "->" } else { "." });
                concat(xar_cpp_wrap_recv(xar_cpp_render_expr(arg, env, stbl)), op, fld)
            } else {
                None
            }
        }
    }
}

/// Try to resolve a 1-arg `(struct-p x)` or `(variant-p x)` predicate call into `al_is<Type>(x)` with proper namespace qualification.
pub fn xar_cpp_try_type_pred(hn: Val, arg: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!xar_env_rmap(env).get(hn).is_none())) {
        None
    } else {
        let preds = stbl.get("__cpp_preds");
        if preds.is_none() {
            None
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(hn, None, env, stbl);
            let cm = xar_env_curmod(env);
            let low = if (!tmod.is_none()) {
                concat(tmod, "/", string_downcase(mem))
            } else {
                {
                    let l0 = string_downcase(hn);
                    if ((!cm.is_none()) && preds.contains_key(concat(cm, "/", l0))) {
                        concat(cm, "/", l0)
                    } else {
                        l0
                    }
                }
            };
            let entry = preds.get(low);
            if pairp(entry) {
                let pm = head(entry);
                let pshort = tail(entry);
                let tname = if (pm.is_none() || ((!cm.is_none()) && (cm == pm))) {
                    pshort
                } else {
                    concat(xar_cpp_fmt_mod_path(pm, xar_env_kw(env)), "::", pshort)
                };
                concat("al_is<", tname, ">(", xar_cpp_render_expr(arg, env, stbl), ")")
            } else {
                None
            }
        }
    }
}

/// Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda returning `ret-ty` (`AlVal` or `std::tuple<AlVal, ...>`).
pub fn xar_cpp_render_iife_ret(expr: Val, ret_ty: Val, multi_ret: Val, env: Val, stbl: Val) -> Val {
    let cap = xar_cpp_cap_ref(stbl);
    let rmode = (if al_truthy(&(multi_ret)) { "ret-typed" } else { "ret" });
    let stbl_any = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", (if al_truthy(&(multi_ret)) { ret_ty } else { None }));
    let bstr = xar_cpp_render_stmts(vec![expr], rmode, 1, env, stbl_any, multi_ret, None);
    concat(cap, "() -> ", ret_ty, " {\n", bstr, "}()")
}

/// Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda (`[&]` locally, `[]` at namespace scope).
pub fn xar_cpp_render_iife(expr: Val, env: Val, stbl: Val) -> Val {
    xar_cpp_render_iife_ret(expr, "AlVal", None, env, stbl)
}

/// Check whether any `setq` inside `forms` mutates a symbol in `outer-rmap` that is not shadowed by `local-set`.
pub fn xar_cpp_mutates_outer_p(forms: Val, outer_rmap: Val, local_set: Val) -> Val {
    if (!pairp(forms)) {
        None
    } else if (symbolp(head(forms)) &&
        (al_eq(head(forms), sym("quote")) || al_eq(head(forms), sym("quasiquote")))) {
        None
    } else if (symbolp(head(forms)) &&
        al_eq(head(forms), sym("setq")) &&
        pairp(tail(forms)) &&
        symbolp(head(tail(forms)))) {
        let nm = head(tail(forms)).to_string();
        if (outer_rmap.contains_key(nm) && (!local_set.contains_key(nm))) {
            true
        } else {
            xar_cpp_mutates_outer_p(tail(tail(forms)), outer_rmap, local_set)
        }
    } else {
        al_or(
            xar_cpp_mutates_outer_p(head(forms), outer_rmap, local_set),
            || xar_cpp_mutates_outer_p(tail(forms), outer_rmap, local_set)
        )
    }
}

/// Extract raw parameter name strings into a set for checking whether a lambda mutates outer captured variables.
pub fn xar_cpp_param_raw_set(ps: Val, is_macro: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if (pairp(ps) && symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        if pairp(tail(ps)) {
            let (sym_2, _ht, _ty, _hp, _pr) = xar_split_typed_param(head(tail(ps)));
            if symbolp(sym_2) {
                map_put(acc, sym_2.to_string(), true)
            } else {
                acc
            }
        } else {
            acc
        }
    } else if pairp(ps) {
        let (sym_2, _ht, _ty, _hp, _pr) = xar_split_typed_param(head(ps));
        xar_cpp_param_raw_set(tail(ps), is_macro, (if symbolp(sym_2) { map_put(acc, sym_2.to_string(), true) } else { acc }))
    } else if symbolp(ps) {
        map_put(acc, ps.to_string(), true)
    } else {
        acc
    }
}

/// Render a `(lambda ((x T) y) [-> RetType] body...)` form as a C++20 `[=](...)` lambda (`[]` at namespace scope, `[&]` only when mutating outer vars via `setq`).
pub fn xar_cpp_render_lambda_expr(params: Val, rest: Val, env: Val, stbl: Val) -> Val {
    let (has_ret, raw_ret, body) = xar_split_defun_body(rest);
    let (pnames, ptypes, has_rest, _preqs, _uniqs, env2) = xar_cpp_bind_params(params, None, env, stbl);
    let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, xar_eff_tpset(None, stbl), xar_env_to_mod_ctx(env))
} else {
    (None, None, None)
};
    let kw = xar_env_kw(env);
    let b1 = (if body.is_none() { vec![None] } else { body });
    let muts0 = (if stbl.is_none() { None } else { stbl.get("__cpp_muts") });
    let lam_muts = (if muts0.is_none() { xar_cpp_collect_muts(b1, HashMap::new()) } else { muts0 });
    let pm_set = (if params.is_none() { None } else { xar_cpp_param_raw_set(params, None, HashMap::new()) });
    let need_ref = if al_truthy(&(xar_cpp_in_fn_p(stbl))) {
        if (!lam_muts.is_none()) {
            if (map_keys(lam_muts).len() > 0) {
                xar_cpp_mutates_outer_p(b1, xar_env_rmap(env), (if pm_set.is_none() { HashMap::new() } else { pm_set }))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let cap = (if (!al_truthy(&(xar_cpp_in_fn_p(stbl)))) { "[]" } else { (if al_truthy(&(need_ref)) { "[&]" } else { "[=]" }) });
    let used_syms = if pm_set.is_none() {
        HashMap::new()
    } else {
        xar_cpp_collect_form_refs_in(b1, pm_set, HashMap::new())
    };
    let pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, None);
    let multi_ret = (if al_truthy(&(has_ret)) { xar_cpp_multi_ret_ty_p(ret_ty_expr) } else { None });
    let ret_ann = if al_truthy(&(has_ret)) {
        xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env2, stbl, None)
    } else {
        "AlVal"
    };
    let ret_mode = (if ((ret_ann == "AlVal") || (ret_ann.len() == 0)) { "ret" } else { "ret-typed" });
    let stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, xar_cpp_stbl_in_fn(stbl));
    let stbl_fn = xar_cpp_record_param_lists(pnames, params, None, env2, stbl_fn0);
    let stbl_m = map_put(stbl_fn, "__cpp_muts", (if (map_keys(lam_muts).len() == 0) { None } else { lam_muts }));
    let stbl_body = if ((ret_mode == "ret-typed") && (!al_truthy(&(multi_ret)))) {
        map_put(stbl_m, "__cpp_cur_ret_ty", ret_ann)
    } else {
        map_put(stbl_m, "__cpp_cur_ret_ty", None)
    };
    let bstr = xar_cpp_render_stmts(b1, ret_mode, 1, env2, stbl_body, multi_ret, None);
    concat(cap, "(", pstr, ") -> ", ret_ann, " {\n", bstr, "}")
}

/// Check whether an expression unconditionally yields `int64_t` regardless of operand types so matching `if` branches can emit bare `?:`.
pub fn xar_cpp_static_int_expr_p(e: Val, env: Val) -> Val {
    if numberp(e) {
        ((e <= 9223372036854775807) && (e >= -9223372036854775808))
    } else if (pairp(e) && symbolp(head(e))) {
        let hn = head(e).to_string();
        (
            xar_env_rmap(env).get(hn).is_none() &&
            (
                (hn == "len") ||
                (
                    (hn == "string-length") ||
                    (
                        (hn == "vec-len") ||
                        (
                            (hn == "i64-vec-len") ||
                            (
                                (hn == "i32-vec-len") ||
                                (
                                    (hn == "u8-vec-len") ||
                                    (
                                        (hn == "string-find") ||
                                        (
                                            (hn == "bytes-find-byte") ||
                                            ((hn == "bytes-skip-ws") || ((hn == "bytes-u32-at") || ((hn == "int") || (hn == "f64->int"))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Infer a statically known non-`AlVal` C++20 type for `e` when guaranteed identical across branches (preventing `AlVal` ternary ambiguity).
pub fn xar_cpp_static_ty(e: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_cpp_static_int_expr_p(e, env))) {
        "int64_t"
    } else if al_truthy(&(xar_cpp_static_bool_p(e, env, stbl))) {
        "bool"
    } else if f64p(e) {
        "double"
    } else if (pairp(e) && al_eq(head(e), sym("quote")) && symbolp(head(tail(e)))) {
        "AlSym"
    } else if (symbolp(e) && (!e.is_none()) && (!(al_eq(e, true))) && (!stbl.is_none())) {
        let lt = xar_cpp_resolve_alias(stbl.get(concat("__cpp_ltype_", xar_cpp_env_lookup(e.to_string(), env, stbl))), env, stbl);
        if (stringp(lt) &&
            (!(lt == "AlVal")) &&
            (!(lt == "auto")) &&
            (!(al_truthy(&(string_eq_at(lt, 0, "AlBox<")))))) {
            lt
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether two simple inline `if` branches have guaranteed-identical non-`AlVal` C++20 types safe for bare `?:`.
pub fn xar_cpp_ternary_same_kind_p(a: Val, b: Val, env: Val, stbl: Val) -> Val {
    if (stringp(a) && stringp(b)) {
        true
    } else {
        {
            let ta = xar_cpp_static_ty(a, env, stbl);
            let tb = xar_cpp_static_ty(b, env, stbl);
            (stringp(ta) && (stringp(tb) && (ta == tb)))
        }
    }
}

/// Render each element of a `(vec ...)` expression using matching tuple element types when known.
pub fn xar_cpp_render_tuple_args(xs: Val, etys: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        let et = (if pairp(etys) { head(etys) } else { None });
        let rem_et = (if pairp(etys) { tail(etys) } else { None });
        let s = if (stringp(et) && (et.len() > 0)) {
            xar_cpp_render_typed_expr(head(xs), et, env, stbl)
        } else {
            xar_cpp_render_expr(head(xs), env, stbl)
        };
        xar_cpp_render_tuple_args(tail(xs), rem_et, env, stbl, cons(s, acc))
    } else {
        reverse(cons(xar_cpp_render_expr(xs, env, stbl), acc))
    }
}

/// Render a C++20 expression in typed value/return position, adapting `nil`, `bool`, strings, lists, tuples, pairs, optional narrowing, and generic ADT constructors.
pub fn xar_cpp_render_typed_expr(expr: Val, rty: Val, env: Val, stbl: Val) -> Val {
    let rty_res = xar_cpp_resolve_alias(rty, env, stbl);
    let is_opt = (if stringp(rty_res) { string_eq_at(rty_res, 0, "std::optional<") } else { None });
    let is_vec = (if stringp(rty_res) { string_eq_at(rty_res, 0, "std::vector<") } else { None });
    let is_map = if stringp(rty_res) {
        (if (rty_res == "AlMap") { true } else { string_eq_at(rty_res, 0, "std::unordered_map<") })
    } else {
        None
    };
    let is_pair = (if stringp(rty_res) { string_eq_at(rty_res, 0, "std::pair<") } else { None });
    let tup_ets = xar_cpp_tuple_elem_tys(rty_res);
    if (expr.is_none() && al_truthy(&(is_opt))) {
        "std::nullopt"
    } else if (expr.is_none() && (rty_res == "bool")) {
        "false"
    } else if (expr.is_none() && (al_truthy(&(is_vec)) || al_truthy(&(is_map)))) {
        "{}"
    } else if (al_truthy(&(is_map)) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (((head(expr).to_string() == "make-map") && tail(expr).is_none()) ||
            ((head(expr).to_string() == "map") && tail(expr).is_none()))) {
        "{}"
    } else if ((rty_res == "bool") &&
        (!(pairp(expr) && symbolp(head(expr)) && al_truthy(&(xar_cpp_compound_form_p(expr)))))) {
        xar_cpp_render_cond(expr, env, stbl)
    } else if ((!tup_ets.is_none()) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        al_truthy(&(xar_str_eq2(head(expr).to_string(), "vec", "__xa_vec_lit")))) {
        let vals = xar_cpp_render_tuple_args(tail(expr), tup_ets, env, stbl, None);
        xar_fmt_delim("std::make_tuple(", ")", vals, "  ", None, 88)
    } else if (al_truthy(&(is_pair)) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (head(expr).to_string() == "cons") &&
        (xar_proper_list_len(tail(expr)) == 2)) {
        concat(rty, "{", xar_cpp_render_expr(head(tail(expr)), env, stbl), ", ", xar_cpp_render_expr(head(tail(tail(expr))), env, stbl), "}")
    } else if (al_truthy(&(is_vec)) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        ((head(expr).to_string() == "list") ||
            (head(expr).to_string() == "vec") ||
            (head(expr).to_string() == "__xa_vec_lit"))) {
        let vals = xar_cpp_render_expr_list(tail(expr), env, stbl, None);
        if vals.is_none() {
            concat(rty, "{}")
        } else {
            xar_fmt_delim(concat(rty, "{"), "}", vals, "  ", true, 88)
        }
    } else if ((rty_res == "std::string") &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (head(expr).to_string() == "if") &&
        (xar_proper_list_len(tail(expr)) >= 2)) {
        let args = tail(expr);
        let a_th = head(tail(args));
        let a_el = (if pairp(tail(tail(args))) { head(tail(tail(args))) } else { None });
        let c = xar_cpp_render_cond(head(args), env, stbl);
        let th = xar_cpp_render_expr(a_th, env, stbl);
        let el = (if pairp(tail(tail(args))) { xar_cpp_render_expr(a_el, env, stbl) } else { "\"\"" });
        if (al_truthy(&(xar_str_contains_p(c, "\n"))) ||
            al_truthy(&(xar_str_contains_p(th, "\n"))) ||
            al_truthy(&(xar_str_contains_p(el, "\n"))) ||
            al_truthy(&(xar_cpp_compound_form_p(a_th))) ||
            al_truthy(&(xar_cpp_compound_form_p(a_el)))) {
            xar_cpp_render_expr(expr, env, stbl)
        } else {
            concat("(", c, " ? al_str(", th, ") : al_str(", el, "))")
        }
    } else if (stringp(rty_res) &&
        (rty_res.len() > 0) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        al_truthy(&(xar_adt_ctor_head_p(head(expr).to_string(), env, stbl)))) {
        xar_cpp_render_adt_lit_ty(head(expr).to_string(), tail(expr), env, stbl, rty_res)
    } else if (stringp(rty_res) &&
        (rty_res.len() > 0) &&
        symbolp(expr) &&
        xar_env_rmap(env).get(expr.to_string()).is_none() &&
        al_truthy(&(xar_adt_zero_field_in_p(expr, env, stbl)))) {
        xar_cpp_render_adt_lit_ty(expr.to_string(), None, env, stbl, rty_res)
    } else if (stringp(rty_res) &&
        (rty_res.len() > 0) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (!((xar_t15_cpp_generic_targs(head(expr).to_string(), rty_res, env, stbl)).is_none()))) {
        let hn = head(expr).to_string();
        let targs = xar_t15_cpp_generic_targs(hn, rty_res, env, stbl);
        let fn_ = xar_cpp_env_lookup(hn, env, stbl);
        let vals = xar_cpp_render_expr_list(tail(expr), env, stbl, None);
        xar_fmt_delim(concat(fn_, targs, "("), ")", vals, "  ", None, 88)
    } else if (stringp(rty_res) &&
        (rty_res.len() > 0) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        al_truthy(&({
            let hn = head(expr).to_string();
            let rc = xar_strip_blk_cmts(rty_res);
            if al_truthy(&(al_or(xar_str_eq2(hn, "get", "map-get"), || xar_str_eq2(hn, "get-or", "map-get-or")))) {
                ((!(rc == "AlVal")) && ((!(rc == "auto")) && (!(rc == "void"))))
            } else {
                None
            }
        }))) {
        concat("al_narrow<", xar_strip_blk_cmts(rty_res), ">(", xar_cpp_render_expr(expr, env, stbl), ")")
    } else if (symbolp(expr) && stringp(rty_res) && (rty_res.len() > 0) && (!stbl.is_none())) {
        let v = xar_cpp_render_expr(expr, env, stbl);
        let lt0 = xar_cpp_binding_ty(v, stbl);
        let lt = xar_cpp_resolve_alias(lt0, env, stbl);
        let rty_c = xar_strip_blk_cmts(rty_res);
        let lt_c = (if stringp(lt) { xar_strip_blk_cmts(lt) } else { None });
        if ((!al_truthy(&(is_opt))) &&
            (!(rty_c == "AlVal")) &&
            stringp(lt_c) &&
            al_truthy(&(string_eq_at(lt_c, 0, "std::optional<")))) {
            if ((lt_c == "std::optional<>") || (lt_c == concat("std::optional<", rty_c, ">"))) {
                concat("(*", v, ")")
            } else {
                concat("al_narrow<", rty, ">(", v, ")")
            }
        } else if (al_truthy(&(is_vec)) &&
            stringp(lt_c) &&
            al_truthy(&(string_eq_at(lt_c, 0, "std::vector<"))) &&
            (!(lt_c == rty_c))) {
            concat("al_narrow<", rty, ">(", v, ")")
        } else if (al_truthy(&(is_opt)) &&
            stringp(lt_c) &&
            ((al_truthy(&(string_eq_at(lt_c, 0, "std::optional<"))) &&
                    (!(lt_c == "std::optional<>")) &&
                    (!(lt_c == rty_c))) ||
                (lt_c == "AlVal") ||
                (lt_c == "auto"))) {
            concat("al_narrow<", rty, ">(", v, ")")
        } else if ((lt_c == "auto") && (!(rty_c == "auto")) && (!(rty_c == "void")) && (!(rty_c == "AlVal"))) {
            concat("al_narrow<", rty, ">(", v, ")")
        } else {
            v
        }
    } else {
        xar_cpp_render_expr(expr, env, stbl)
    }
}

/// Render a C++20 expression in tail return position, propagating the enclosing function's concrete return type.
pub fn xar_cpp_render_ret_expr(expr: Val, env: Val, stbl: Val) -> Val {
    let rty = (if stbl.is_none() { None } else { stbl.get("__cpp_cur_ret_ty") });
    let s = xar_cpp_render_typed_expr(expr, rty, env, stbl);
    if al_truthy(&(xar_cpp_ret_needs_narrow_p(expr, rty, s, env, stbl))) {
        concat("al_narrow<", rty, ">(", s, ")")
    } else {
        s
    }
}

/// Declared C++20 type of a bound name, preferring the `match`-visible local type and falling back to
/// the parameter type recorded for the dynamic `AlVal` bindings `match` deliberately skips.
pub fn xar_cpp_binding_ty(nm: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!stringp(nm))) {
        None
    } else {
        let lt = stbl.get(concat("__cpp_ltype_", nm));
        if stringp(lt) {
            lt
        } else {
            stbl.get(concat("__cpp_vty_", nm))
        }
    }
}

/// True when a rendered C++20 type name is a declared alias of a closed union, so its spelling is an
/// `AlVal` whose scalar conversions are `explicit` even though the alias name hides that.
pub fn xar_cpp_dyn_alias_p(lt: Val, stbl: Val) -> Val {
    if stringp(lt) {
        if (!stbl.is_none()) {
            {
                let tgt = stbl.get(concat("__type_target_", string_downcase(lt)));
                if (!tgt.is_none()) {
                    {
                        let c = xar_canon_or_nil_ty(tgt);
                        al_or(
                            xar_ty_opt_p(c),
                            || (
                                pairp(c) &&
                                (symbolp(head(c)) && ((!head(c).is_none()) && (string_downcase(head(c).to_string()) == "or")))
                            )
                        )
                    }
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a tail `return <name>;` needs an explicit `al_narrow<R>` conversion: C++20 declares the
/// `AlVal` scalar conversions `explicit` and `std::optional<T>` never converts to `T` at all, so a
/// union or nullable binding that a preceding predicate test narrowed would not compile bare.
pub fn xar_cpp_ret_needs_narrow_p(expr: Val, rty: Val, s: Val, env: Val, stbl: Val) -> Val {
    if stringp(rty) {
        if (rty.len() > 0) {
            if (!(rty == "auto")) {
                if (!(rty == "void")) {
                    if (!(al_truthy(&(string_eq_at(rty, 0, "AlVal"))))) {
                        if (!expr.is_none()) {
                            if symbolp(expr) {
                                if (s == xar_cpp_env_lookup(expr.to_string(), env, stbl)) {
                                    {
                                        let lt = xar_cpp_binding_ty(s, stbl);
                                        if stringp(lt) {
                                            if (!(lt == rty)) {
                                                if (lt == "auto") {
                                                    true
                                                } else {
                                                    al_or(
                                                        string_eq_at(lt, 0, "AlVal"),
                                                        || al_or(string_eq_at(lt, 0, "std::optional<"), || xar_cpp_dyn_alias_p(lt, stbl))
                                                    )
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Split rendered C++20 call arguments into `k` fixed leading arguments plus one braced
/// `{...}` tail, so a call to a variadic `&rest` function matches the single
/// `const std::vector<T>&` parameter its rendered signature declares.
pub fn xar_cpp_pack_args_loop(vals: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(cons(concat("{", string_join(vals, ", "), "}"), acc))
    } else {
        xar_cpp_pack_args_loop(tail(vals), al_wrap((k - 1)), cons(head(vals), acc))
    }
}

/// Pack a C++20 call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
/// calls that supply fewer arguments than the callee's fixed parameters.
pub fn xar_cpp_pack_args(vals: Val, k: Val) -> Val {
    if ((k < 0) || (xar_proper_list_len(vals) < k)) {
        vals
    } else {
        xar_cpp_pack_args_loop(vals, k, None)
    }
}

/// Render a call to a user-defined function, resolving the callee's prescanned parameter types (in
/// callee module scope) so bare ADT variant arguments and variadic `&rest` tails render against the
/// signature they target.
pub fn xar_cpp_render_user_call(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    let fn_ = xar_cpp_env_lookup(hn, env, stbl);
    let ptmap = (if stbl.is_none() { None } else { stbl.get("__cpp_fn_ptys") });
    let entry = if ptmap.is_none() {
        None
    } else {
        {
            let cm = xar_env_curmod(env);
            if ((bytes_find_byte(hn, 0, 47) < 0) &&
                al_truthy(&({
                    let uq = xar_env_unqual(env);
                    (uq.is_none() || (!uq.contains_key(string_downcase(hn))))
                }))) {
                let low = string_downcase(hn);
                let h1 = (if cm.is_none() { None } else { ptmap.get(concat(cm, "/", low)) });
                if (!h1.is_none()) {
                    h1
                } else {
                    ptmap.get(low)
                }
            } else {
                let (tmod, mem) = xar_resolve_mod_sym(hn, None, env, stbl);
                if (!tmod.is_none()) {
                    ptmap.get(concat(tmod, "/", string_downcase(mem)))
                } else {
                    let low = string_downcase(hn);
                    let h1 = (if cm.is_none() { None } else { ptmap.get(concat(cm, "/", low)) });
                    if (!h1.is_none()) {
                        h1
                    } else {
                        ptmap.get(low)
                    }
                }
            }
        }
    };
    let vals0 = if entry.is_none() {
        xar_cpp_render_expr_list(args, env, stbl, None)
    } else {
        {
            let ty_env = xar_cpp_env_for_callee_mod(env, al_at(entry, 0), stbl);
            xar_cpp_render_call_args(args, al_at(entry, 2), al_at(entry, 1), env, ty_env, stbl, None)
        }
    };
    let vals = xar_cpp_pack_args(vals0, xar_varfn_call_k(hn, env, stbl, "cpp"));
    xar_fmt_delim(concat(fn_, "("), ")", vals, "  ", None, 88)
}

/// Render an indexed lookup (`at`/`vec-ref`/`nth`), emitting compile-time `al_at_c<K>(c)` for non-negative integer literals (supporting `std::tuple`).
pub fn xar_cpp_render_index_call(fn_dyn: Val, c_ast: Val, i_ast: Val, env: Val, stbl: Val) -> Val {
    let cs = xar_cpp_render_expr(c_ast, env, stbl);
    if (numberp(i_ast) && (i_ast >= 0) && (i_ast <= 64)) {
        concat("al_at_c<", i_ast.to_string(), ">(", cs, ")")
    } else {
        concat(fn_dyn, "(", cs, ", ", xar_cpp_render_expr(i_ast, env, stbl), ")")
    }
}

/// Render indexed access and primitive runtime calls before compound expressions.
// local
fn xar_cpp_render_primitive_call(expr: Val, hn: String, args: Val, n: i64, env: Val, stbl: Val) -> String {
    xar_cge_m_cond(
        hn,
        n,
        xar_cpp_m_call(args, env, stbl),
        (((hn == "at") || ((hn == "char-code-at") || ((hn == "byte") || (hn == "elt")))) && (n == 2))(xar_cpp_render_index_call("al_at", head(args), head(tail(args)), env, stbl)),
        "al_at_c<0>"(1, "char-code"),
        "al_string_ref"(2, "string-ref"),
        ((hn == "nth") && (n == 2))(xar_cpp_render_index_call("al_nth", head(args), head(tail(args)), env, stbl)),
        (
            (
                (hn == "vec-ref") ||
                (
                    (hn == "pvec-ref") ||
                    (
                        (hn == "xa-pvec-ref") ||
                        (
                            (hn == "i64-vec-ref") ||
                            (
                                (hn == "f64-vec-ref") ||
                                ((hn == "f32-vec-ref") || ((hn == "i32-vec-ref") || (hn == "u8-vec-ref")))
                            )
                        )
                    )
                )
            ) &&
            (n == 2)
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
            {
                let vals = xar_cpp_render_expr_list(args, env, stbl, None);
                if vals.is_none() {
                    "std::string{}"
                } else if tail(vals).is_none() {
                    head(vals)
                } else {
                    concat("al_cat(", string_join(vals, ", "), ")")
                }
            }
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
        ((hn == "append") && (n >= 2))(
            {
                let vals = xar_cpp_render_expr_list(args, env, stbl, None);
                xar_render_helper_fold("al_append", tail(vals), head(vals))
            }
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
}

/// Render constructors and compound expressions, falling back to scoped user calls.
// local
fn xar_cpp_render_compound_call(expr: Val, hn: String, args: Val, n: i64, env: Val, stbl: Val) -> String {
    xar_cge_m_cond(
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
        ((hn == "list") && (n == 0))("nullptr"),
        (hn == "list")(
            {
                let de = xar_t18b_cpp_dyn_list_elem(args, env, stbl);
                if (!de.is_none()) {
                    xar_fmt_delim(
                        concat("std::vector<", de, ">{"),
                        "}",
                        xar_cpp_render_expr_list(args, env, stbl, None),
                        "  ",
                        true,
                        88
                    )
                } else {
                    xar_fmt_delim("al_list(", ")", xar_cpp_render_expr_list(args, env, stbl, None), "  ", None, 88)
                }
            }
        ),
        ((hn == "vec") || (hn == "pvec"))(
            {
                let de = xar_t18b_cpp_dyn_list_elem(args, env, stbl);
                xar_fmt_delim(
                    concat("std::vector<", (if de.is_none() { "AlVal" } else { de }), ">{"),
                    "}",
                    xar_cpp_render_expr_list(args, env, stbl, None),
                    "  ",
                    true,
                    88
                )
            }
        ),
        ((hn == "make-map") && (n == 0))("AlMap{}"),
        (hn == "map")(xar_cpp_render_map_expr(args, env, stbl)),
        ((hn == "funcall") && (n >= 1))(
            {
                let f = xar_cpp_wrap_recv(xar_cpp_render_expr(head(args), env, stbl));
                let vals0 = xar_cpp_render_expr_list(tail(args), env, stbl, None);
                let rest_vals = xar_cpp_pack_args(vals0, xar_lamvar_call_k(head(args), stbl));
                concat(f, "(", string_join(rest_vals, ", "), ")")
            }
        ),
        ((hn == "apply") && (n == 2))(
            if (symbolp(head(args)) &&
                    (head(args).to_string() == "vec") &&
                    xar_env_rmap(env).get("vec").is_none()) {
                concat("al_vec_from_list(", xar_cpp_render_expr(head(tail(args)), env, stbl), ")")
            } else {
                concat("al_apply(", xar_cpp_render_expr(head(args), env, stbl), ", ", xar_cpp_render_expr(head(tail(args)), env, stbl), ")")
            }
        ),
        ((hn == "future") && (n >= 1))(
            {
                let cap = xar_cpp_cap_val(stbl);
                let stbl_in = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", None);
                let bstr = xar_cpp_render_stmts(args, "ret", 1, env, stbl_in, None, None);
                concat("al_future(", cap, "() -> AlVal {\n", bstr, "})")
            }
        ),
        "al_force"(1, "force"),
        (hn == "values")(
            {
                let vals = xar_cpp_render_expr_list(args, env, stbl, None);
                if vals.is_none() {
                    "nullptr"
                } else if tail(vals).is_none() {
                    head(vals)
                } else {
                    concat("al_values(", string_join(vals, ", "), ")")
                }
            }
        ),
        (hn == "lambda")(
            if pairp(args) {
                xar_cpp_render_lambda_expr(head(args), tail(args), env, stbl)
            } else {
                xar_cpp_render_lambda_expr(None, None, env, stbl)
            }
        ),
        (hn == "catch-return")(
            {
                let cap = xar_cpp_cap_ref(stbl);
                let stbl_in = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", None);
                let bstr = xar_cpp_render_stmts(
                    (if args.is_none() { vec![None] } else { args }),
                    "ret",
                    1,
                    env,
                    stbl_in,
                    None,
                    None
                );
                concat("al_catch_return(", cap, "() -> AlVal {\n", bstr, "})")
            }
        ),
        (hn == "return-val")(concat("al_return_val(", (if args.is_none() { "nullptr" } else { xar_cpp_render_expr(head(args), env, stbl) }), ")")),
        (hn == "error")(
            {
                let vals = xar_cpp_render_expr_list(args, env, stbl, None);
                concat("al_error(", al_list_head_or(vals, "\"error\""), ")")
            }
        ),
        (
            (hn == "let") ||
            (
                (hn == "par-let") ||
                (
                    (hn == "let*") ||
                    (
                        (hn == "mv-let") ||
                        (
                            (hn == "bind") ||
                            (
                                (hn == "progn") ||
                                (
                                    (hn == "with-arena") ||
                                    (
                                        (hn == "cond") ||
                                        (
                                            (hn == "case") ||
                                            ((hn == "match") || ((hn == "recv-match") || ((hn == "setq") || (hn == "while"))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )(
            (if ((hn == "setq") && (!((xar_proper_list_len(args) == 2) && symbolp(head(args))))) { "nullptr" } else { (if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) && (!(pairp(args) && pairp(tail(args))))) { "nullptr" } else { (if (((hn == "let") ||
                    (hn == "par-let") ||
                    (hn == "let*") ||
                    (hn == "case") ||
                    (hn == "match") ||
                    (hn == "recv-match") ||
                    (hn == "while")) &&
                (!pairp(args))) { "nullptr" } else { xar_cpp_render_iife(expr, env, stbl) }) }) })
        ),
        (xar_t21a_call_p(hn, env, stbl))(xar_t21a_cpp_call(hn, args, env, stbl)),
        (xar_adt_ctor_head_p(hn, env, stbl))(xar_cpp_render_adt_lit(hn, args, env, stbl)),
        t(
            {
                let acc_hit = (if (n == 1) { xar_cpp_try_struct_acc(hn, head(args), env, stbl) } else { None });
                if (!acc_hit.is_none()) {
                    acc_hit
                } else {
                    let pred_hit = (if (n == 1) { xar_cpp_try_type_pred(hn, head(args), env, stbl) } else { None });
                    if (!pred_hit.is_none()) {
                        pred_hit
                    } else {
                        xar_cpp_render_user_call(hn, args, env, stbl)
                    }
                }
            }
        )
    )
}

/// Resolve shadowed calls, quotation, and operators before dispatching other C++20 calls.
pub fn xar_cpp_render_builtin_expr(expr: Val, env: Val, stbl: Val) -> Val {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    let n = xar_proper_list_len(args);
    xar_cge_m_cond(
        hn,
        n,
        xar_cpp_m_call(args, env, stbl),
        (hn == "__xar_t15_call")(xar_t15_cpp_render_call(args, env, stbl)),
        (hn == "__xar_t18b_dyn_pack")(xar_t18b_cpp_dyn_pack(args, env, stbl)),
        (hn == "__xar_t18b_dyn_call")(xar_t18b_cpp_dyn_call(args, env, stbl)),
        (hn == "__xar_t21_vecop")(xar_t21_render_cpp(args, env, stbl)),
        ((!al_truthy(&(xar_cpp_special_head_p(hn)))) && (!xar_env_rmap(env).get(hn).is_none()))(xar_cpp_render_user_call(hn, args, env, stbl)),
        xar_fpx_builtin_p(hn)(xar_cpp_m_call(concat(xar_fpx_helper(hn, n, "cpp"), "("), ")", args, env, stbl)),
        (hn == "quote")((if pairp(args) { xar_cpp_render_quote(head(args)) } else { "nullptr" })),
        (hn == "quasiquote")(
            if pairp(args) {
                concat("al_quasiquote(", xar_cpp_render_qq(head(args), env, stbl, 1), ")")
            } else {
                "nullptr"
            }
        ),
        "al_unquote"(1, "unquote"),
        "al_unquote_splice"(1, "unquote-splicing"),
        (hn == "->>")(xar_cpp_render_expr(xar_desugar_thread(args, env), env, stbl)),
        (hn == "__xa_vec_lit")(
            xar_fmt_delim(
                "std::vector<AlVal>{",
                "}",
                xar_cpp_render_expr_list(args, env, stbl, None),
                "  ",
                true,
                88
            )
        ),
        (xar_str_eq2(hn, "and", "or"))(xar_cpp_render_andor(hn, args, env, stbl)),
        "al_eq"(2, "eq"),
        "al_equal"(2, "equal"),
        (if al_truthy(&(xar_str_eq2(hn, "fxnot", "bit-not"))) { (n == 1) } else { None })(concat("(~", xar_cpp_wrap_recv(xar_cpp_render_expr(head(args), env, stbl)), ")")),
        xar_cpp_infix_op(hn)(xar_cpp_render_infix(hn, args, env, stbl)),
        ((hn == "not") && (n == 1))(xar_cpp_render_cond(expr, env, stbl)),
        ((hn == "null") && (n == 1))(
            {
                let arg = head(args);
                concat(if al_truthy(&(xar_cpp_expr_is_list_p(arg, env, stbl))) {
                    "al_list_empty("
                } else {
                    "al_is_null("
                }, xar_cpp_render_expr(arg, env, stbl), ")")
            }
        ),
        ((hn == "if") && (n >= 2))(
            {
                let a_th = head(tail(args));
                let a_el = (if (n >= 3) { head(tail(tail(args))) } else { None });
                let c = xar_cpp_render_cond(head(args), env, stbl);
                let th = xar_cpp_render_expr(a_th, env, stbl);
                let el = (if (n >= 3) { xar_cpp_render_expr(a_el, env, stbl) } else { "nullptr" });
                if (al_truthy(&(xar_str_contains_p(c, "\n"))) ||
                    al_truthy(&(xar_str_contains_p(th, "\n"))) ||
                    al_truthy(&(xar_str_contains_p(el, "\n"))) ||
                    al_truthy(&(xar_cpp_compound_form_p(a_th))) ||
                    al_truthy(&(xar_cpp_compound_form_p(a_el)))) {
                    xar_cpp_render_iife(expr, env, stbl)
                } else if ((n >= 3) && al_truthy(&(xar_cpp_ternary_same_kind_p(a_th, a_el, env, stbl)))) {
                    concat("(", c, " ? ", th, " : ", el, ")")
                } else {
                    let cap = xar_cpp_cap_ref(stbl);
                    concat("al_if(", c, ", ", cap, "() { return ", th, "; }, ", cap, "() { return ", el, "; })")
                }
            }
        ),
        t(xar_cpp_render_primitive_call(expr, hn, args, n, env, stbl))
    )
}

/// Render any Alien expression in value position to a C++20 expression string.
pub fn xar_cpp_render_expr(expr: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_t18_marker_p(expr))) {
        xar_t18_expr(expr, env, stbl, "cpp")
    } else if expr.is_none() {
        "nullptr"
    } else if (al_eq(expr, true) && xar_env_rmap(env).get("t").is_none()) {
        "true"
    } else if numberp(expr) {
        xar_cpp_int_lit(expr)
    } else if f64p(expr) {
        xar_cpp_f64_lit(expr)
    } else if stringp(expr) {
        xar_cpp_escape_str(expr)
    } else if symbolp(expr) {
        let raw = expr.to_string();
        if (al_truthy(&(xar_cpp_keyword_sym_p(raw))) && xar_env_rmap(env).get(raw).is_none()) {
            concat("al_sym(", xar_cpp_escape_str(raw), ")")
        } else if (xar_env_rmap(env).get(raw).is_none() && al_truthy(&(xar_adt_zero_field_in_p(expr, env, stbl)))) {
            xar_cpp_render_adt_lit(raw, None, env, stbl)
        } else {
            xar_cpp_env_lookup(raw, env, stbl)
        }
    } else if vecp(expr) {
        xar_fmt_delim(
            "std::vector<AlVal>{",
            "}",
            xar_cpp_render_expr_list(xar_vec_to_list(expr), env, stbl, None),
            "  ",
            true,
            88
        )
    } else if pairp(expr) {
        let hd = head(expr);
        if symbolp(hd) {
            xar_cpp_render_builtin_expr(expr, env, stbl)
        } else {
            let f = xar_cpp_wrap_recv(xar_cpp_render_expr(hd, env, stbl));
            let vals = xar_cpp_render_expr_list(tail(expr), env, stbl, None);
            concat(f, "(", string_join(vals, ", "), ")")
        }
    } else {
        xar_cpp_escape_str(format_sexp(expr))
    }
}

/// Compile a fixed-length `(list ...)` match pattern into nested C++20 `al_is_pair`/`al_head`/`al_tail` checks.
pub fn xar_cpp_pat_list(pats: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(pats)) {
        concat("al_is_null(", scrut, ")")
    } else {
        let c0 = xar_cpp_pat_cond(head(pats), concat("al_head(", scrut, ")"), env, stbl);
        let c1 = xar_cpp_pat_list(tail(pats), concat("al_tail(", scrut, ")"), env, stbl);
        let parts = if (c0 == "true") {
            vec![concat("al_is_pair(", scrut, ")"), c1]
        } else {
            vec![concat("al_is_pair(", scrut, ")"), c0, c1]
        };
        xar_fmt_bin_chain(parts, "&&", "  ", 92)
    }
}

