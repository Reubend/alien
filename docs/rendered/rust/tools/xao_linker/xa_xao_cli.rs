// [Alien pure view (rust) | 66 fns, 0 structs | 38 effectful]
// effects: sys-exec=23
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

/// Options vec (16 slots):
/// 0:manifest 1:out-elf 2:compiler 3:cache-dir 4:workers 5:bss-size 6:json 7:self-test 8:target 9:tc-mode 10:verify-ir
/// 11:fp-contract ("", "off" or "fast") 12:o2 (bool) 13:acr-mode ("", "acr" or "acr-coop")
/// 14:a64-lse ("", "on" or "off") 15:a64-dotprod ("", "on" or "off")
/// Encode raw string bytes as lowercase hex for collision-free embedding in build-mode cache keys.
// local
fn xal_hex_encode_loop(s: String, i: i64, n: i64, acc: XalStrlist) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let b = al_at(s, i);
        xal_hex_encode_loop(s, al_wrap((i + 1)), n, cons(xalj_hex_nibble((b & 15)), cons(xalj_hex_nibble(((b >> 4) & 15)), acc)))
    }
}

/// True when `s` contains any ASCII control byte (< 32 or DEL) unsafe in `--debug-prefix-map`.
// local
fn xal_dbg_ctrl_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if ((al_at(s, i) < 32) || (al_at(s, i) == 127)) {
        true
    } else {
        xal_dbg_ctrl_p(s, al_wrap((i + 1)), n)
    }
}

/// Replace or set the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
// local
fn xal_tc_set_prefix(cur: String, pfx: String) -> String {
    let p = string_find(cur, "+", 0);
    if (p < 0) {
        pfx
    } else {
        concat(pfx, (&cur[p..cur.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Return the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
// local
fn xal_tc_get_prefix(cur: String) -> String {
    let p = string_find(cur, "+", 0);
    if (p < 0) {
        cur
    } else {
        (&cur[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Construct the default CLI options vector expected by xal-parse-cli (slot 4 = 0 selects auto-scaled workers).
// local
fn xal_default_cli_opts() -> Vec<Val> {
    vec!["", "", "", "", 0, 180224, None, None, "x86_64-linux", "", None, "", None, "", "", ""]
}

/// Parse alien-link CLI flags, validating target, worker count (0..64), BSS size, optimization, ACR, debug, and typecheck mode.
pub fn xal_parse_cli(args: XalStrlist, opts: Vec<Val>) -> Val {
    if (opts.len() < 11) {
        (None, "Internal error: xal-parse-cli requires an 11-slot options vector")
    } else if args.is_none() {
        let tcm = al_at(opts, 9);
        let tgt = al_at(opts, 8);
        if ((string_find(tcm, "+dmap:", 0) >= 0) && (string_find(tcm, "+dbg", 0) < 0)) {
            (None, "CLI error: --debug-prefix-map requires -g")
        } else if ((!(al_vec_get_or(opts, 13, "") == "")) &&
            (!((tgt == "x86_64-linux") || (tgt == "aarch64-linux")))) {
            (None, concat("CLI error: --acr / --acr-coop is not supported on --target ", tgt, " in alien-link"))
        } else {
            (opts, None)
        }
    } else {
        let flag = head(args);
        let rem = tail(args);
        if ((flag == "--help") || (flag == "-h")) {
            (sym("help"), None)
        } else if (flag == "--self-test") {
            xal_parse_cli(rem, map_put(opts, 7, true))
        } else if (flag == "--json") {
            xal_parse_cli(rem, map_put(opts, 6, true))
        } else if (flag == "--verify-ir") {
            xal_parse_cli(rem, map_put(opts, 10, true))
        } else if ((flag == "-O2") || (flag == "--O2")) {
            if (opts.len() < 14) {
                (None, "Internal error: -O2 requires a 14-slot options vector")
            } else if (al_at(opts, 13) == "acr-coop") {
                (None, "CLI error: --acr-coop cannot be combined with -O2")
            } else {
                xal_parse_cli(rem, map_put(opts, 12, true))
            }
        } else if (flag == "--acr") {
            if (opts.len() < 14) {
                (None, "Internal error: --acr requires a 14-slot options vector")
            } else if (al_at(opts, 13) == "acr-coop") {
                (None, "CLI error: --acr cannot be combined with --acr-coop")
            } else {
                xal_parse_cli(rem, map_put(opts, 13, "acr"))
            }
        } else if (flag == "--acr-coop") {
            if (opts.len() < 14) {
                (None, "Internal error: --acr-coop requires a 14-slot options vector")
            } else if (al_at(opts, 13) == "acr") {
                (None, "CLI error: --acr-coop cannot be combined with --acr")
            } else if al_truthy(&(al_at(opts, 12))) {
                (None, "CLI error: --acr-coop cannot be combined with -O2")
            } else {
                xal_parse_cli(rem, map_put(opts, 13, "acr-coop"))
            }
        } else if ((flag == "--fp-contract=fast") || (flag == "--fp-contract=off")) {
            if (opts.len() < 12) {
                (None, "Internal error: --fp-contract requires a 12-slot options vector")
            } else {
                xal_parse_cli(rem, map_put(opts, 11, (&flag[14..flag.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            }
        } else if ((flag == "--a64-lse") || (flag == "--no-a64-lse")) {
            if (opts.len() < 15) {
                (None, "Internal error: --a64-lse requires a 15-slot options vector")
            } else {
                xal_parse_cli(rem, map_put(opts, 14, (if (flag == "--a64-lse") { "on" } else { "off" })))
            }
        } else if ((flag == "--a64-dotprod") || (flag == "--no-a64-dotprod")) {
            if (opts.len() < 16) {
                (None, "Internal error: --a64-dotprod requires a 16-slot options vector")
            } else {
                xal_parse_cli(rem, map_put(opts, 15, (if (flag == "--a64-dotprod") { "on" } else { "off" })))
            }
        } else if (flag == "--strict-types") {
            if (xal_tc_get_prefix(al_at(opts, 9)) == "notc") {
                (None, "CLI error: --strict-types cannot be combined with --no-typecheck")
            } else {
                xal_parse_cli(rem, map_put(opts, 9, xal_tc_set_prefix(al_at(opts, 9), "strict")))
            }
        } else if (flag == "--no-typecheck") {
            if (xal_tc_get_prefix(al_at(opts, 9)) == "strict") {
                (None, "CLI error: --strict-types cannot be combined with --no-typecheck")
            } else {
                xal_parse_cli(rem, map_put(opts, 9, xal_tc_set_prefix(al_at(opts, 9), "notc")))
            }
        } else if ((flag == "-g") || (flag == "--debug-info")) {
            let cur = al_at(opts, 9);
            xal_parse_cli(rem, map_put(opts, 9, (if (string_find(cur, "+dbg", 0) >= 0) { cur } else { concat(cur, "+dbg") })))
        } else if (flag == "--debug-prefix-map") {
            if rem.is_none() {
                (None, "Missing value for --debug-prefix-map")
            } else {
                let v = head(rem);
                if (string_find(v, "=", 0) <= 0) {
                    (None, concat("Invalid --debug-prefix-map (expected OLD=NEW with non-empty OLD): ", v))
                } else if al_truthy(&(xal_dbg_ctrl_p(v, 0, v.len()))) {
                    (None, "Invalid --debug-prefix-map (control characters are not allowed)")
                } else {
                    xal_parse_cli(tail(rem), map_put(opts, 9, concat(al_at(opts, 9), "+dmap:", xal_hex_encode_loop(v, 0, v.len(), None))))
                }
            }
        } else if (flag == "--manifest") {
            if rem.is_none() {
                (None, "Missing value for --manifest")
            } else {
                xal_parse_cli(tail(rem), map_put(opts, 0, head(rem)))
            }
        } else if ((flag == "--out-elf") || (flag == "--out")) {
            if rem.is_none() {
                (None, concat("Missing value for ", flag))
            } else {
                xal_parse_cli(tail(rem), map_put(opts, 1, head(rem)))
            }
        } else if (flag == "--compiler") {
            if rem.is_none() {
                (None, "Missing value for --compiler")
            } else {
                xal_parse_cli(tail(rem), map_put(opts, 2, head(rem)))
            }
        } else if (flag == "--cache-dir") {
            if rem.is_none() {
                (None, "Missing value for --cache-dir")
            } else {
                xal_parse_cli(tail(rem), map_put(opts, 3, head(rem)))
            }
        } else if (flag == "--target") {
            if rem.is_none() {
                (None, "Missing value for --target")
            } else {
                let ntgt = xal_norm_target(head(rem));
                if al_truthy(&(ntgt)) {
                    xal_parse_cli(tail(rem), map_put(opts, 8, ntgt))
                } else {
                    (None, concat("Invalid --target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", head(rem)))
                }
            }
        } else if (flag == "--workers") {
            if rem.is_none() {
                (None, "Missing value for --workers")
            } else {
                let (w, ok) = xal_parse_uint_slice(head(rem), 0, head(rem).len());
                if (al_truthy(&(ok)) && (w >= 0) && (w <= 64)) {
                    xal_parse_cli(tail(rem), map_put(opts, 4, w))
                } else {
                    (None, concat("Invalid --workers (must be 0..64): ", head(rem)))
                }
            }
        } else if (flag == "--bss-size") {
            if rem.is_none() {
                (None, "Missing value for --bss-size")
            } else {
                let (b, ok) = xal_parse_uint_slice(head(rem), 0, head(rem).len());
                if (al_truthy(&(ok)) && (b >= 0) && (b <= 268435456)) {
                    xal_parse_cli(tail(rem), map_put(opts, 5, b))
                } else {
                    (None, concat("Invalid --bss-size (must be 0..268435456): ", head(rem)))
                }
            }
        } else {
            (None, concat("Unknown argument: ", flag))
        }
    }
}

/// Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte for JSON escaping.
pub fn xalj_hex_nibble(v: i64) -> String {
    if (v < 10) {
        bytes_byte(al_wrap((48 + v)))
    } else {
        bytes_byte(al_wrap((87 + v)))
    }
}

/// Escape a special or invalid byte into its JSON string escape sequence.
pub fn xalj_json_esc_char(cc: i64) -> String {
    if (cc == 92) {
        "\\\\"
    } else if (cc == 34) {
        "\\\""
    } else if (cc == 10) {
        "\\n"
    } else if (cc == 13) {
        "\\r"
    } else if (cc == 9) {
        "\\t"
    } else {
        concat("\\u00", xalj_hex_nibble(((cc >> 4) & 15)), xalj_hex_nibble((cc & 15)))
    }
}

/// Check whether byte i is in bounds and within the UTF-8 continuation range [lo, hi].
pub fn xalj_cont_at_p(s: String, i: i64, n: i64, lo: i64, hi: i64) -> bool {
    ((i < n) && ((al_at(s, i) >= lo) && (al_at(s, i) <= hi)))
}

/// Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
/// byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
/// surrogate, > U+10FFFF, truncated, lone continuation).
pub fn xalj_utf8_len(s: String, i: i64, n: i64) -> i64 {
    let c = al_at(s, i);
    if ((c >= 194) && (c <= 223)) {
        if al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 191))) {
            2
        } else {
            0
        }
    } else if (c == 224) {
        if (al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 160, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if (c == 237) {
        if (al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 159))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if ((c >= 225) && (c <= 239)) {
        if (al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if (c == 240) {
        if (al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 144, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else if (c == 244) {
        if (al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 143))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else if ((c >= 241) && (c <= 243)) {
        if (al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 1)), n, 128, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xalj_cont_at_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else {
        0
    }
}

/// Valid UTF-8 passes through unchanged; every byte of an invalid sequence
/// becomes \u00XX; quote, backslash and controls are escaped.
pub fn xalj_json_esc_loop(s: String, i: i64, n: i64, seg: i64, acc: XalStrlist) -> String {
    if (i >= n) {
        let acc2 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if ((cc == 34) || (cc == 92) || (cc < 32)) {
                let acc2 = if (i > seg) {
                    cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                } else {
                    acc
                };
                xalj_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xalj_json_esc_char(cc), acc2))
            } else {
                xalj_json_esc_loop(s, al_wrap((i + 1)), n, seg, acc)
            }
        } else {
            let ul = xalj_utf8_len(s, i, n);
            if (ul > 0) {
                xalj_json_esc_loop(s, al_wrap((i + ul)), n, seg, acc)
            } else {
                let acc2 = if (i > seg) {
                    cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                } else {
                    acc
                };
                xalj_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xalj_json_esc_char(cc), acc2))
            }
        }
    }
}

/// Wrapper delegating JSON string escaping to the UTF-8-aware xalj-json-esc-loop.
pub fn xal_json_esc_loop(s: String, i: i64, n: i64, acc: XalStrlist) -> String {
    xalj_json_esc_loop(s, i, n, i, acc)
}

/// Format a string as a double-quoted JSON string literal.
pub fn xal_json_str(s: String) -> String {
    bytes_concat(vec!["\"", xal_json_esc_loop(s, 0, s.len(), None), "\""])
}

/// Format a Lisp boolean as JSON 'true' or 'false'.
pub fn xal_json_bool(b: bool) -> String {
    if al_truthy(&(b)) {
        "true"
    } else {
        "false"
    }
}

/// True when `tgt` uses the archive/object-cache build summary schema (Darwin, iOS, iOS-Sim, Win64).
// local
fn xal_ext_summary_target_p(tgt: String) -> bool {
    (
        (tgt == "aarch64-apple-darwin") ||
        (
            (tgt == "aarch64-apple-ios") ||
            ((tgt == "aarch64-apple-ios-sim") || (tgt == "x86_64-pc-windows-msvc"))
        )
    )
}

/// Print pretty-printed JSON build statistics (object/archive for Apple/Win64, whole-program -g ELF, or XAO ELF for Linux).
// !caps: !io
pub fn xal_print_build_json(st: Vec<Val>) -> Val {
    let tgt = al_vec_get_or(st, 25, "");
    if (tgt == "linux-dbg-elf") {
        print(
            bytes_concat(
                vec![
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
                    (al_at(st, 4)).to_string(),
                    ",\n",
                    "  \"elf_hit\": ",
                    xal_json_bool(al_at(st, 11)),
                    ",\n",
                    "  \"hits\": ",
                    (al_at(st, 7)).to_string(),
                    ",\n",
                    "  \"misses\": ",
                    (al_at(st, 8)).to_string(),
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
                    (al_at(st, 18)).to_string(),
                    "\n",
                    "}"
                ]
            )
        )
    } else if al_truthy(&(xal_ext_summary_target_p(tgt))) {
        print(
            bytes_concat(
                vec![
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
                    (al_at(st, 4)).to_string(),
                    ",\n",
                    "  \"mod_parse_hits\": ",
                    (al_at(st, 7)).to_string(),
                    ",\n",
                    "  \"mod_parse_misses\": ",
                    (al_at(st, 8)).to_string(),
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
                    (al_at(st, 18)).to_string(),
                    ",\n",
                    "  \"obj_bytes\": ",
                    (al_at(st, 19)).to_string(),
                    ",\n",
                    "  \"link_plan\": ",
                    xal_json_str(al_vec_get_or(st, 26, "")),
                    "\n",
                    "}"
                ]
            )
        )
    } else {
        print(
            bytes_concat(
                vec![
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
                    (al_at(st, 4)).to_string(),
                    ",\n",
                    "  \"user_objects\": ",
                    (al_at(st, 5)).to_string(),
                    ",\n",
                    "  \"include_stdlib\": ",
                    xal_json_bool(al_at(st, 6)),
                    ",\n",
                    "  \"hits\": ",
                    (al_at(st, 7)).to_string(),
                    ",\n",
                    "  \"misses\": ",
                    (al_at(st, 8)).to_string(),
                    ",\n",
                    "  \"user_hits\": ",
                    (al_at(st, 9)).to_string(),
                    ",\n",
                    "  \"user_misses\": ",
                    (al_at(st, 10)).to_string(),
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
                    (al_at(st, 18)).to_string(),
                    ",\n",
                    "  \"code_bytes\": ",
                    (al_at(st, 19)).to_string(),
                    ",\n",
                    "  \"data_bytes\": ",
                    (al_at(st, 20)).to_string(),
                    ",\n",
                    "  \"symbols\": ",
                    (al_at(st, 21)).to_string(),
                    ",\n",
                    "  \"exports\": ",
                    (al_at(st, 22)).to_string(),
                    ",\n",
                    "  \"rel32\": ",
                    (al_at(st, 23)).to_string(),
                    ",\n",
                    "  \"rel64\": ",
                    (al_at(st, 24)).to_string(),
                    "\n",
                    "}"
                ]
            )
        )
    }
}

/// Print a concise single-line human-readable build summary with size, cache hits, and stage timings.
// !caps: !io
pub fn xal_print_build_text(st: Vec<Val>) -> Val {
    let tgt = al_vec_get_or(st, 25, "");
    if (tgt == "linux-dbg-elf") {
        print(
            bytes_concat(
                vec![
                    "Built ",
                    al_at(st, 0),
                    " (",
                    (al_at(st, 18)).to_string(),
                    " B, ",
                    (al_at(st, 4)).to_string(),
                    " modules, whole-program -g ELF cache ",
                    (if al_truthy(&(al_at(st, 11))) { "hit" } else { "miss" }),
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
    } else if al_truthy(&(xal_ext_summary_target_p(tgt))) {
        print(
            bytes_concat(
                vec![
                    "Built ",
                    al_at(st, 0),
                    " (",
                    (al_at(st, 18)).to_string(),
                    " B, ",
                    (al_at(st, 4)).to_string(),
                    " modules, parse cache ",
                    (al_at(st, 7)).to_string(),
                    "/",
                    (al_at(st, 4)).to_string(),
                    " hits, obj=",
                    (if al_truthy(&(al_at(st, 11))) { "hit" } else { "miss" }),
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
    } else {
        print(
            bytes_concat(
                vec![
                    "Built ",
                    al_at(st, 0),
                    " (",
                    (al_at(st, 18)).to_string(),
                    " B, ",
                    (al_at(st, 5)).to_string(),
                    " engines, cache ",
                    (al_at(st, 7)).to_string(),
                    "/",
                    (al_at(st, 4)).to_string(),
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
    }
}

/// Self-test verifying XAO1 symbol escaping/unescaping (including empty \e and special bytes) across XAO7 round-trips.
pub fn xal_st_name_escape() -> Val {
    let txt = concat("XAO1 o_esc_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e;\"|#:,é% 0\n", "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT a\\sb xclo:a\\sb @cdata+0 1\nEXPORT \\e xclo: @cdata+0 1\nEND\n");
    let (o1, e1) = xal_parse_xao1(txt);
    if al_truthy(&(e1)) {
        concat("name-escape parse: ", e1)
    } else {
        let defs = al_at(o1, 7);
        let (q1, d1) = xal_decode_xao2(xal_encode_xao2(o1));
        if al_truthy(&(d1)) {
            concat("name-escape XAO7 round trip: ", d1)
        } else {
            let s1 = xal_serialize_xao1(q1);
            if (string_find(s1, "TEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e", 0) < 0) {
                "name-escape: serializer did not re-escape names"
            } else if (string_find(s1, "EXPORT \\e xclo: ", 0) < 0) {
                "name-escape: empty name not re-escaped"
            } else {
                let (o2, e2) = xal_parse_xao1(s1);
                if (al_truthy(&(e2)) || (!(al_at(o2, 7) == defs))) {
                    "name-escape: serialize/parse round trip differs"
                } else {
                    let (_o3, e3) = xal_parse_xao1("XAO1 o_bad_\nTEXT_DEF xfn:a\\q 0\nEND\n");
                    if e3.is_none() {
                        "name-escape: malformed escape accepted"
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Cache identity self-tests: SHA-256 keys, key sensitivity, old-format caches ignored, stale temp reaping
/// Check that a string is a 64-character lowercase hexadecimal SHA-256 digest.
pub fn xal_st_hex_ok_p(h: String) -> bool {
    ((h.len() == 64) && (h == string_downcase(h)))
}

/// Self-test verifying SHA-256 content keys, manifest key sensitivity, length-prefixed multi-hashing, scanner-version sig invalidation, and bumped cache filenames.
pub fn xal_st_cache_checks_1() -> Val {
    let src_a = "(def f () 1)";
    let ha = xal_hash16(src_a);
    let fa = vec![vec![0, "m/a.aln", 12, 7, ha]];
    let fb = vec![vec![0, "m/a.aln", 12, 7, xal_hash16("(def f () 2)")]];
    let k1 = xal_manifest_key("ck", fa);
    let k2 = xal_manifest_key("ck", fb);
    let k3 = xal_manifest_key("ck2", fa);
    let eh = xal_sig_entry_hash(ha);
    let sum_cur = xal_scan_summary(src_a, 12, 7, ha);
    let sum_stale = vec![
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
    ];
    let b_stale = xal_enc_sig_entries(
        vec!["m/a.aln"],
        map_put(HashMap::new(), "m/a.aln", sum_stale),
        vec![bytes_u32(1), "XSG8"]
    );
    let m_stale = xal_dec_sig_entries(b_stale, 8, b_stale.len(), 1, HashMap::new());
    let b_cur = xal_enc_sig_entries(
        vec!["m/a.aln"],
        map_put(HashMap::new(), "m/a.aln", sum_cur),
        vec![bytes_u32(1), "XSG8"]
    );
    let m_cur = xal_dec_sig_entries(b_cur, 8, b_cur.len(), 1, HashMap::new());
    let p_stale = xal_prep_sources(vec!["m/a.aln"], fa, m_stale, None, None, HashMap::new(), None);
    let p_cur = xal_prep_sources(vec!["m/a.aln"], fa, m_cur, None, None, HashMap::new(), None);
    if (!((xal_hash16("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") &&
        (xal_sha256_hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") &&
        (xal_hash8("abc") == "ba7816bf"))) {
        "cache self-test: unexpected SHA-256 hex encoding"
    } else if (!(al_truthy(&(xal_valid_plan_path_p("/cache/object.xao2", "/cache"))) &&
        al_truthy(&(xal_valid_plan_path_p("/cache/.object", "/cache/"))) &&
        al_truthy(&(xal_valid_plan_path_p("nested/object.xao2", "."))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("/cache2/object.xao2", "/cache"))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("/cache/nested/object.xao2", "/cache"))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("/cache/..", "/cache/"))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("/cache/", "/cache"))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("/object.xao2", "."))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("nested//object.xao2", "."))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p("nested/", "."))))) &&
        (!(al_truthy(&(xal_valid_plan_path_p(concat("object", bytes_byte(0)), "."))))))) {
        "cache self-test: plan path validation mismatch"
    } else if (!al_truthy(&(xal_st_hex_ok_p(k1)))) {
        "cache self-test: manifest key is not a 256-bit hex digest"
    } else if (k1 == k2) {
        "cache self-test: manifest key unchanged after a one-byte source change"
    } else if (k1 == k3) {
        "cache self-test: manifest key ignores the compiler key"
    } else if (xal_hash16("(def f () 1)") == xal_hash16("(def f () 2)")) {
        "cache self-test: source hash ignores a one-byte change"
    } else if (xal_hash16_multi(vec!["ab", "c"]) == xal_hash16_multi(vec!["a", "bc"])) {
        "cache self-test: multi-key encoding is ambiguous"
    } else if ((!al_truthy(&(xal_st_hex_ok_p(eh)))) || (eh == ha)) {
        "cache self-test: sig entry hash did not mix scanner version"
    } else if ((!((al_at(p_stale, 2)).len() == 0)) || (!(xal_list_len(al_at(p_stale, 3)) == 1))) {
        "cache self-test: stale pre-versioning XSG8 entry was not invalidated"
    } else if ((!((al_at(p_cur, 2)).len() == 1)) || (!((al_at(p_cur, 3)).is_none()))) {
        "cache self-test: current-version XSG8 entry did not hit"
    } else if (xal_plan_file_name() == "_plan_v1.bin") {
        "cache self-test: plan cache format not bumped"
    } else if (xal_sig_file_name() == "_sigs_v5.bin") {
        "cache self-test: sig cache format not bumped"
    } else {
        None
    }
}

/// Self-test verifying private cache dir validation, stale .tmp_ reaping, legacy-format cleanup, and preservation of user files.
// !caps: (!fs !exec !try)
pub fn xal_st_cache_dir_checks(td: String) -> Val {
    let old_t = xal_path_join(td, ".tmp_mall_123.aln");
    let new_t = xal_path_join(td, ".tmp_mall_456.aln");
    let keep = xal_path_join(td, "keep_x.xao2");
    let oldp = xal_path_join(td, "_plan_v1.bin");
    let olds = xal_path_join(td, "_sigs_v5.bin");
    let oldo = xal_path_join(td, "mod_0123456789abcdef.xao2");
    let newo = xal_path_join(td, concat("mod_", xal_hash16("k"), ".xao2"));
    let w6 = xa_try(
        (|| {
            bytes_write_file("x", oldo, 384)
        })
    );
    let look = xal_path_join(td, "notes_0123456789abcdef.xao2");
    let look2 = xal_path_join(td, "_sigs_v3.bin");
    let orph = xal_path_join(td, "xif_0123456789abcdef.xif.mac");
    let wl = xa_try(
        (|| {
            bytes_write_file("user", look, 384)
        })
    );
    let wl2 = xa_try(
        (|| {
            bytes_write_file("user", look2, 384)
        })
    );
    let wm = xa_try(
        (|| {
            bytes_write_file("m", orph, 384)
        })
    );
    let wm1 = xa_try(
        (|| {
            bytes_write_file("m", concat(oldp, ".mac"), 384)
        })
    );
    let wm2 = xa_try(
        (|| {
            bytes_write_file("m", concat(olds, ".mac"), 384)
        })
    );
    let wm3 = xa_try(
        (|| {
            bytes_write_file("m", concat(oldo, ".mac"), 384)
        })
    );
    let w7 = xa_try(
        (|| {
            bytes_write_file("x", newo, 384)
        })
    );
    let mk = xal_path_join(td, ".alien-cache-marker");
    let w8 = xa_try(
        (|| {
            bytes_write_file("marker", mk, 384)
        })
    );
    let w1 = xa_try(
        (|| {
            bytes_write_file("x", old_t, 384)
        })
    );
    let w2 = xa_try(
        (|| {
            bytes_write_file("x", new_t, 384)
        })
    );
    let w3 = xa_try(
        (|| {
            bytes_write_file("x", keep, 384)
        })
    );
    let w4 = xa_try(
        (|| {
            bytes_write_file("XPL1garbage-garbage-garbage-garbage", oldp, 384)
        })
    );
    let w5 = xa_try(
        (|| {
            bytes_write_file("XSG6garbage", olds, 384)
        })
    );
    let _t = sys_exec(vec!["/usr/bin/touch", "-d", "3 hours ago", old_t, keep], "");
    if (!(al_eq(al_at(w1, 0), sym("ok")) &&
        al_eq(al_at(w2, 0), sym("ok")) &&
        al_eq(al_at(w3, 0), sym("ok")) &&
        al_eq(al_at(w4, 0), sym("ok")) &&
        al_eq(al_at(w5, 0), sym("ok")) &&
        al_eq(al_at(w6, 0), sym("ok")) &&
        al_eq(al_at(w7, 0), sym("ok")) &&
        al_eq(al_at(w8, 0), sym("ok")) &&
        al_eq(al_at(wl, 0), sym("ok")) &&
        al_eq(al_at(wl2, 0), sym("ok")) &&
        al_eq(al_at(wm, 0), sym("ok")) &&
        al_eq(al_at(wm1, 0), sym("ok")) &&
        al_eq(al_at(wm2, 0), sym("ok")) &&
        al_eq(al_at(wm3, 0), sym("ok")))) {
        "cache self-test: cannot create fixtures"
    } else if xal_prepare_cache_dir(td).is_none() {
        "cache self-test: private cache dir rejected"
    } else if al_truthy(&(sys_stat(old_t))) {
        "cache self-test: stale .tmp_ file was not reaped"
    } else if sys_stat(new_t).is_none() {
        "cache self-test: fresh .tmp_ file was reaped"
    } else if sys_stat(keep).is_none() {
        "cache self-test: non-temp cache file was reaped"
    } else if al_truthy(&(sys_stat(oldp))) {
        "cache self-test: old-format plan file was not removed"
    } else if al_truthy(&(sys_stat(olds))) {
        "cache self-test: old-format sig file was not removed"
    } else if al_truthy(&(sys_stat(oldo))) {
        "cache self-test: old-format 16-hex object was not removed"
    } else if al_truthy(&(sys_stat(concat(oldp, ".mac")))) {
        "cache self-test: old-format plan sidecar was left behind"
    } else if al_truthy(&(sys_stat(concat(olds, ".mac")))) {
        "cache self-test: old-format sig sidecar was left behind"
    } else if al_truthy(&(sys_stat(concat(oldo, ".mac")))) {
        "cache self-test: old-format object sidecar was left behind"
    } else if al_truthy(&(sys_stat(orph))) {
        "cache self-test: orphan old-format sidecar was not removed"
    } else if sys_stat(look).is_none() {
        "cache self-test: look-alike user .xao2 without sidecar was deleted"
    } else if sys_stat(look2).is_none() {
        "cache self-test: look-alike user _sigs_v3.bin without sidecar was deleted"
    } else if sys_stat(newo).is_none() {
        "cache self-test: current-format 64-hex object was removed"
    } else if sys_stat(mk).is_none() {
        "cache self-test: Makefile .alien-cache-marker was removed"
    } else {
        let key = "0123456789abcdef0123456789abcdef0123456789abcdef";
        let sg = xa_try(
            (|| {
                xal_load_sig_cache(key, xal_path_join(td, xal_sig_file_name()))
            })
        );
        let pl = xa_try(
            (|| {
                xal_try_load_plan(key, xal_path_join(td, xal_plan_file_name()), xal_hash16("m"), td)
            })
        );
        if (!(al_eq(al_at(sg, 0), sym("ok")) && (xal_list_len(map_keys(al_at(sg, 1))) == 0))) {
            "cache self-test: old-format sig cache was not ignored"
        } else if (!(al_eq(al_at(pl, 0), sym("ok")))) {
            "cache self-test: old-format plan cache was not ignored"
        } else {
            None
        }
    }
}

/// A refused (group-writable or symlinked/traversal) cache dir must be left untouched: no reaping or subdir creation.
// !caps: (!io !fs !exec !try)
pub fn xal_st_refused_dir_check(td: String) -> Val {
    let bad = xal_path_join(td, "refused");
    let t1 = xal_path_join(bad, ".tmp_old_1.aln");
    let o1 = xal_path_join(bad, "_plan_v1.bin");
    let victim = xal_path_join(td, "refused_sym_victim");
    let exsub = xal_path_join(victim, "existing_sub");
    let reald = xal_path_join(td, "refused_real_dir");
    let symc = xal_path_join(td, "refused_sym_cache");
    let dang = xal_path_join(td, "refused_dang_sym");
    let _m = sys_exec(vec!["/bin/mkdir", "-m", "770", bad], "");
    let _mv = sys_exec(vec!["/bin/mkdir", "-m", "700", victim], "");
    let _me = sys_exec(vec!["/bin/mkdir", "-m", "700", exsub], "");
    let _mr = sys_exec(vec!["/bin/mkdir", "-m", "700", reald], "");
    let _ln = sys_exec(vec!["/bin/ln", "-s", "--", victim, symc], "");
    let _lnd = sys_exec(vec!["/bin/ln", "-s", "--", xal_path_join(victim, "nonexistent"), dang], "");
    let w1 = xa_try(
        (|| {
            bytes_write_file("x", t1, 384)
        })
    );
    let w2 = xa_try(
        (|| {
            bytes_write_file("x", o1, 384)
        })
    );
    let _t = sys_exec(vec!["/usr/bin/touch", "-d", "3 hours ago", t1], "");
    let _c = sys_exec(vec!["/bin/chmod", "770", bad], "");
    let exe = head(sys_argv());
    let comp = xal_path_join(td, "refused_sym_fake_comp");
    let src = xal_path_join(td, "refused_sym_u.aln");
    let man = xal_path_join(td, "refused_sym_m.manifest");
    let wc = xa_try(
        (|| {
            bytes_write_file("fake", comp, 448)
        })
    );
    let ws = xa_try(
        (|| {
            bytes_write_file("(def main () 0)\n", src, 384)
        })
    );
    let wm = xa_try(
        (|| {
            bytes_write_file(concat(src, "\n"), man, 384)
        })
    );
    let out_ex = xal_path_join(td, "refused_sym_out.elf");
    let r_cwd = sys_exec(
        vec![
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
    );
    let r_cwd_ex = sys_exec(
        vec![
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
    );
    let pf_sym = {
        let (st, _d, _k, _s, _si) = xal_preflight_build(xal_path_join(symc, "existing_sub"), out_ex);
        st
    };
    let pf_dot = {
        let (st, _d, _k, _s, _si) = xal_preflight_build(xal_path_join(td, "refused_real_dir/../refused_sym_cache/existing_sub"), out_ex);
        st
    };
    if (!(al_eq(al_at(w1, 0), sym("ok")) &&
        al_eq(al_at(w2, 0), sym("ok")) &&
        al_eq(al_at(wc, 0), sym("ok")) &&
        al_eq(al_at(ws, 0), sym("ok")) &&
        al_eq(al_at(wm, 0), sym("ok")))) {
        "refused-dir self-test: cannot create fixtures"
    } else if al_truthy(&(xal_prepare_cache_dir(bad))) {
        "refused-dir self-test: group-writable cache dir was accepted"
    } else if sys_stat(t1).is_none() {
        "refused-dir self-test: stale .tmp_ file deleted in a refused dir"
    } else if sys_stat(o1).is_none() {
        "refused-dir self-test: old-format file deleted in a refused dir"
    } else if al_truthy(&(xal_prepare_cache_dir(symc))) {
        "refused-dir self-test: direct symlink cache dir was accepted"
    } else if al_truthy(&(xal_prepare_cache_dir(xal_path_join(symc, "sub")))) {
        "refused-dir self-test: child of symlink cache dir was accepted"
    } else if al_truthy(&(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_sym_cache/sub")))) {
        "refused-dir self-test: ghost/../sym_cache/sub traversal was accepted"
    } else if al_truthy(&(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_sym_cache/..")))) {
        "refused-dir self-test: ghost/../sym_cache/.. traversal was accepted"
    } else if al_truthy(&(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_dang_sym/..")))) {
        "refused-dir self-test: ghost/../dang_sym/.. dangling symlink traversal was accepted"
    } else if al_truthy(&(xal_prepare_cache_dir(xal_path_join(td, "refused_ghost/../refused_dang_sym/../sub")))) {
        "refused-dir self-test: ghost/../dang_sym/../sub dangling symlink traversal was accepted"
    } else if (!(al_eq(pf_sym, sym("bad-cache")))) {
        "refused-dir self-test: xal-preflight-build accepted existing 0700 dir under symlink parent"
    } else if (!(al_eq(pf_dot, sym("bad-cache")))) {
        "refused-dir self-test: xal-preflight-build accepted real_dir/../sym_cache/existing_sub"
    } else if (head(r_cwd) == 0) {
        "refused-dir self-test: relative --cache-dir in symlinked CWD was accepted"
    } else if (head(r_cwd_ex) == 0) {
        "refused-dir self-test: relative existing --cache-dir in symlinked CWD was accepted"
    } else if al_truthy(&(sys_stat(xal_path_join(victim, "sub")))) {
        "refused-dir self-test: sub dir created inside symlink target"
    } else if al_truthy(&(sys_stat(xal_path_join(victim, "rel_sub")))) {
        "refused-dir self-test: rel_sub created inside symlink target via CWD"
    } else {
        None
    }
}

/// Self-test assertion requiring xal-output-cache-alias to reject an aliased output path with the expected diagnostic.
// !caps: (!fs-ro !exec !try)
pub fn xal_st_alias_expect_hit(label: String, out: String, cdir: Val, kfile: Val, pfile: Val, sdir: Val, want_sub: String) -> Val {
    let (hit, err) = xal_output_cache_alias(out, cdir, kfile, pfile, sdir);
    if al_truthy(&(err)) {
        concat("cache-alias self-test (", label, "): unexpected check error: ", err)
    } else if hit.is_none() {
        concat("cache-alias self-test (", label, "): aliased output was accepted: ", out)
    } else if (string_find(hit, want_sub, 0) < 0) {
        concat("cache-alias self-test (", label, "): expected '", want_sub, "' in: ", hit)
    } else {
        None
    }
}

/// Self-test assertion requiring xal-output-cache-alias to accept a valid non-aliasing output path.
// !caps: (!fs-ro !exec !try)
pub fn xal_st_alias_expect_ok(label: String, out: String, cdir: Val, kfile: Val, pfile: Val, sdir: Val) -> Val {
    let (hit, err) = xal_output_cache_alias(out, cdir, kfile, pfile, sdir);
    if al_truthy(&(err)) {
        concat("cache-alias self-test (", label, "): unexpected check error: ", err)
    } else if al_truthy(&(hit)) {
        concat("cache-alias self-test (", label, "): valid output rejected: ", hit)
    } else {
        None
    }
}

/// End-to-end CLI self-test asserting that alien-link rejects an aliased --out-elf before writing or staging.
// !caps: !exec
pub fn xal_st_cli_alias_reject(label: String, exe: String, kf: Val, man: String, comp: String, cdir: String, out: String, want_sub: String) -> Val {
    let cmd = if al_truthy(&(kf)) {
        vec![
            "/usr/bin/env",
            concat("ALIEN_XAO_KEY_FILE=", kf),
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
    } else {
        vec![exe, "--manifest", man, "--out-elf", out, "--compiler", comp, "--cache-dir", cdir]
    };
    let r = sys_exec(cmd, "");
    let comb = concat(head(tail(r)), nth(2, r));
    if (head(r) == 0) {
        concat("cache-alias CLI (", label, "): accepted aliased --out-elf ", out)
    } else if (string_find(comb, want_sub, 0) < 0) {
        concat("cache-alias CLI (", label, "): expected '", want_sub, "', got: ", xal_tail_str(comb, 200))
    } else {
        None
    }
}

/// Comprehensive self-test covering cache-dir, key-file, plan-file, staging-dir, symlink, and input aliasing guards.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_cache_alias_checks(td: String) -> Val {
    let exe = head(sys_argv());
    let cdir = xal_path_join(td, "acache");
    let cdir2 = xal_path_join(td, "acache2");
    let cdir_sym = xal_path_join(td, "acache_sym");
    let kdir = xal_path_join(td, "akeys");
    let kfile = xal_path_join(kdir, "cache.key");
    let sdir = xal_path_join(td, ".alien-xao.fake");
    let fhome = xal_path_join(td, "fhome");
    let defkey = xal_path_join(fhome, ".config/alien/xao-cache.key");
    let comp = xal_path_join(td, "fake_comp");
    let src = xal_path_join(td, "u.aln");
    let man = xal_path_join(td, "m.manifest");
    let plan = xal_path_join(cdir, xal_plan_file_name());
    let sym_cdir = xal_path_join(td, "sym_cache");
    let sym_plan = xal_path_join(td, "sym_plan");
    let sym_new = xal_path_join(td, "sym_new");
    let sym_key = xal_path_join(td, "sym_key");
    let sym_in = xal_path_join(td, "sym_in");
    let sym_dang_in = xal_path_join(td, "sym_dang_in");
    let sym_dir = xal_path_join(td, "sym_dir");
    let out_in_cache = xal_path_join(cdir_sym, "out_link");
    let setup = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            concat("set -eu; umask 077; ", "mkdir -m 700 -- \"$1\" \"$2\" \"$3\" \"$4\" \"$5\" \"$6\"; ", "printf '0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef' > \"$7\"; chmod 600 -- \"$7\"; ", "ln -s -- \"$1\" \"$8\"; ", "ln -s -- \"$1/_plan_v2.bin\" \"$9\"; ", "ln -s -- \"$1/nonexistent.xao2\" \"${10}\"; ", "ln -s -- \"$7\" \"${11}\"; ", "ln -s -- \"${12}\" \"${13}\"; ", "ln -s -- \"${14}/not_yet.aln\" \"${15}\"; ", "ln -s -- \"${14}\" \"${16}\"; ", "ln -s -- \"${14}/safe_out\" \"${17}\""),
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
    );
    let wc = xa_try(
        (|| {
            bytes_write_file("fake-compiler-bytes", comp, 448)
        })
    );
    let ws = xa_try(
        (|| {
            bytes_write_file("(def xa-cli-main () 0)\n", src, 384)
        })
    );
    let wm = xa_try(
        (|| {
            bytes_write_file(concat(src, "\n"), man, 384)
        })
    );
    if (!((head(setup) == 0) &&
        al_eq(al_at(wc, 0), sym("ok")) &&
        al_eq(al_at(ws, 0), sym("ok")) &&
        al_eq(al_at(wm, 0), sym("ok")))) {
        "cache-alias self-test: cannot create fixtures"
    } else {
        al_or(
            xal_st_alias_expect_hit("cache-dir", cdir, cdir, kfile, plan, sdir, "cache directory"),
            || al_or(
                xal_st_alias_expect_hit("cache-dir-slash", concat(cdir, "/"), cdir, kfile, plan, sdir, "cache directory"),
                || al_or(
                    xal_st_alias_expect_hit("cache-dir-dot", xal_path_join(cdir, "."), cdir, kfile, plan, sdir, "cache directory"),
                    || al_or(
                        xal_st_alias_expect_hit("cache-dir-dotdot", xal_path_join(cdir, ".."), cdir, kfile, plan, sdir, "cache directory"),
                        || al_or(
                            xal_st_alias_expect_hit("cache-dir-sub-dotdot2", xal_path_join(cdir, "sub/../.."), cdir, kfile, plan, sdir, "cache directory"),
                            || al_or(
                                xal_st_alias_expect_hit("cache-dir-sym", sym_cdir, cdir, kfile, plan, sdir, "cache directory"),
                                || al_or(
                                    xal_st_alias_expect_hit("key-file", kfile, cdir, kfile, plan, sdir, "cache key file"),
                                    || al_or(
                                        xal_st_alias_expect_hit("key-sym", sym_key, cdir, kfile, plan, sdir, "cache key file"),
                                        || al_or(
                                            xal_st_alias_expect_hit("plan-missing", plan, cdir, kfile, plan, sdir, "plan file"),
                                            || al_or(
                                                xal_st_alias_expect_hit("plan-dangling-sym", sym_plan, cdir, kfile, plan, sdir, "plan file"),
                                                || al_or(
                                                    xal_st_alias_expect_hit("cache-new-file", xal_path_join(cdir, "new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                                                    || al_or(
                                                        xal_st_alias_expect_hit("cache-new-sub", xal_path_join(cdir, "sub/new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                                                        || al_or(
                                                            xal_st_alias_expect_hit("cache-sym-new", xal_path_join(sym_cdir, "new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                                                            || al_or(
                                                                xal_st_alias_expect_hit("cache-dangling-sym", sym_new, cdir, kfile, plan, sdir, "cache directory"),
                                                                || al_or(
                                                                    xal_st_alias_expect_hit("cache-sym-pointing-out", out_in_cache, cdir_sym, kfile, "", sdir, "cache directory"),
                                                                    || al_or(
                                                                        xal_st_alias_expect_hit("cache-sym-pointing-out-slash", concat(out_in_cache, "/"), cdir_sym, kfile, "", sdir, "cache directory"),
                                                                        || al_or(
                                                                            xal_st_alias_expect_hit("stage-dir", sdir, cdir, kfile, plan, sdir, "staging directory"),
                                                                            || al_or(
                                                                                xal_st_alias_expect_hit("stage-file", xal_path_join(sdir, "compiler"), cdir, kfile, plan, sdir, "staging directory"),
                                                                                || al_or(
                                                                                    xal_st_alias_expect_hit("stage-new", xal_path_join(sdir, "new.elf"), cdir, kfile, plan, sdir, "staging directory"),
                                                                                    || al_or(
                                                                                        xal_st_alias_expect_ok("normal-new", xal_path_join(td, "normal.elf"), cdir, kfile, plan, sdir),
                                                                                        || al_or(
                                                                                            xal_st_alias_expect_ok("sibling-prefix", xal_path_join(cdir2, "sibling.elf"), cdir, kfile, plan, sdir),
                                                                                            || al_or(
                                                                                                xal_st_alias_expect_ok("new-parent-dir", xal_path_join(td, "fresh_out/normal.elf"), cdir, kfile, plan, sdir),
                                                                                                || al_or(
                                                                                                    xal_binds(
                                                                                                        (a1(e1)(xal_output_input_alias(sym_in, vec![comp, man, src])))(
                                                                                                            a2(e2)(xal_output_input_alias(sym_dang_in, vec![xal_path_join(td, "not_yet.aln")])),
                                                                                                            a3(e3)(xal_output_input_alias(xal_path_join(sym_dir, "u.aln"), vec![comp, man, src])),
                                                                                                            a4(e4)(xal_output_input_alias(xal_path_join(td, "brand_new.elf"), vec![comp, man, src]))
                                                                                                        ),
                                                                                                        (if (al_truthy(&(e1)) || (!(a1 == src))) { "cache-alias self-test: symlink to input was not caught" } else { (if (al_truthy(&(e2)) || a2.is_none()) { "cache-alias self-test: dangling symlink to non-existent input was not caught" } else { (if (al_truthy(&(e3)) || (!(a3 == src))) { "cache-alias self-test: symlinked-dir path to input was not caught" } else { (if (al_truthy(&(e4)) || al_truthy(&(a4))) { "cache-alias self-test: non-existent non-aliasing output falsely flagged" } else { None }) }) }) })
                                                                                                    ),
                                                                                                    || al_or(
                                                                                                        {
                                                                                                            let lf_path = xal_path_join(td, "line\nbreak.aln");
                                                                                                            let (alias, err) = xal_output_input_alias(lf_path, vec![comp, lf_path, src]);
                                                                                                            if (al_truthy(&(err)) || (!(alias == lf_path))) {
                                                                                                                "cache-alias self-test: input with a newline was not caught"
                                                                                                            } else {
                                                                                                                None
                                                                                                            }
                                                                                                        },
                                                                                                        || al_or(
                                                                                                            {
                                                                                                                let fake_comp = vec![comp, "ck", comp, "0123456789abcdef0123456789abcdef", "x86_64-linux", kfile, sdir];
                                                                                                                if al_truthy(&(xal_st_lacks_p(
                                                                                                                    xal_err_of(xal_build_manifest_private(man, plan, fake_comp, cdir, cons(1, 65536))),
                                                                                                                    "plan file"
                                                                                                                ))) {
                                                                                                                    "cache-alias private: plan file not rejected"
                                                                                                                } else if al_truthy(&(xal_st_lacks_p(
                                                                                                                    xal_err_of(xal_build_manifest_private(man, sym_plan, fake_comp, cdir, cons(1, 65536))),
                                                                                                                    "plan file"
                                                                                                                ))) {
                                                                                                                    "cache-alias private: dangling plan symlink not rejected"
                                                                                                                } else if al_truthy(&(xal_st_lacks_p(
                                                                                                                    xal_err_of(xal_build_manifest_private(man, kfile, fake_comp, cdir, cons(1, 65536))),
                                                                                                                    "key file"
                                                                                                                ))) {
                                                                                                                    "cache-alias private: key file not rejected"
                                                                                                                } else if al_truthy(&(xal_st_lacks_p(
                                                                                                                    xal_err_of(xal_build_manifest_private(man, xal_path_join(sdir, "new.elf"), fake_comp, cdir, cons(1, 65536))),
                                                                                                                    "staging directory"
                                                                                                                ))) {
                                                                                                                    "cache-alias private: staging path not rejected"
                                                                                                                } else {
                                                                                                                    None
                                                                                                                }
                                                                                                            },
                                                                                                            || al_or(
                                                                                                                xal_st_cli_alias_reject("cli-cdir", exe, kfile, man, comp, cdir, cdir, "XAO output aliases"),
                                                                                                                || al_or(
                                                                                                                    xal_st_cli_alias_reject("cli-key", exe, kfile, man, comp, cdir, kfile, "cache key file"),
                                                                                                                    || al_or(
                                                                                                                        xal_st_cli_alias_reject("cli-sym-key", exe, kfile, man, comp, cdir, sym_key, "cache key file"),
                                                                                                                        || al_or(
                                                                                                                            xal_st_cli_alias_reject("cli-plan", exe, kfile, man, comp, cdir, plan, "plan file"),
                                                                                                                            || al_or(
                                                                                                                                xal_st_cli_alias_reject("cli-sym-plan", exe, kfile, man, comp, cdir, sym_plan, "plan file"),
                                                                                                                                || al_or(
                                                                                                                                    xal_st_cli_alias_reject("cli-sym-new", exe, kfile, man, comp, cdir, sym_new, "cache directory"),
                                                                                                                                    || al_or(
                                                                                                                                        xal_st_cli_alias_reject("cli-sub-in-cache", exe, kfile, man, comp, cdir, xal_path_join(cdir, "sub/evil"), "cache directory"),
                                                                                                                                        || al_or(
                                                                                                                                            if al_truthy(&(sys_stat(xal_path_join(cdir, "sub")))) {
                                                                                                                                                "cache-alias CLI: staging created subdirectory inside cache-dir before rejecting --out-elf"
                                                                                                                                            } else {
                                                                                                                                                None
                                                                                                                                            },
                                                                                                                                            || {
                                                                                                                                                let rd = sys_exec(
                                                                                                                                                    vec![
                                                                                                                                                        "/usr/bin/env",
                                                                                                                                                        "-u",
                                                                                                                                                        "ALIEN_XAO_KEY_FILE",
                                                                                                                                                        "-u",
                                                                                                                                                        "XDG_CONFIG_HOME",
                                                                                                                                                        concat("HOME=", fhome),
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
                                                                                                                                                );
                                                                                                                                                let comb = concat(head(tail(rd)), nth(2, rd));
                                                                                                                                                if (head(rd) == 0) {
                                                                                                                                                    "cache-alias CLI (default-key): accepted default key file as --out-elf"
                                                                                                                                                } else if (string_find(comb, "cache key file", 0) < 0) {
                                                                                                                                                    concat("cache-alias CLI (default-key): expected 'cache key file', got: ", xal_tail_str(comb, 200))
                                                                                                                                                } else if (!(read_file(kfile) == "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef")) {
                                                                                                                                                    "cache-alias CLI: key file content was modified"
                                                                                                                                                } else {
                                                                                                                                                    None
                                                                                                                                                }
                                                                                                                                            }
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
    }
}

/// Create n regular cache-entry fixtures `e<k>.bin` (mode 0600) in dir.
// !caps: (!fs !try)
pub fn xal_st_mk_entries(dir: String, k: i64, n: i64) -> Val {
    if (k > n) {
        true
    } else {
        let w = xa_try(
            (|| {
                bytes_write_file("x", xal_path_join(dir, concat("e", k.to_string(), ".bin")), 384)
            })
        );
        if al_eq(al_at(w, 0), sym("ok")) {
            xal_st_mk_entries(dir, al_wrap((k + 1)), n)
        } else {
            None
        }
    }
}

/// The single-pass cache-entry check (stat lines split once instead of popped one by one) must still vet every entry:
/// a private dir of 150 files passes, and one group-writable or hard-linked entry near the end fails it.
// !caps: (!fs !exec !try)
pub fn xal_st_cache_entry_checks(td: String) -> Val {
    let dir = xal_path_join(td, "entries");
    let _mk = sys_mkdir(dir);
    let _ch = sys_exec(vec!["/bin/chmod", "700", dir], "");
    let ok = xal_st_mk_entries(dir, 1, 150);
    let e149 = xal_path_join(dir, "e149.bin");
    if (!al_truthy(&(ok))) {
        "cache entry self-test: cannot create fixtures"
    } else if xal_prepare_cache_dir(dir).is_none() {
        "cache entry self-test: 150 private entries rejected"
    } else {
        let _g = sys_exec(vec!["/bin/chmod", "660", e149], "");
        let r_gw = xal_prepare_cache_dir(dir);
        let _r = sys_exec(vec!["/bin/chmod", "600", e149], "");
        let _l = sys_exec(vec!["/bin/ln", "--", e149, xal_path_join(dir, "zz-hard.bin")], "");
        let r_hl = xal_prepare_cache_dir(dir);
        if (!r_gw.is_none()) {
            "cache entry self-test: group-writable entry accepted"
        } else if (!r_hl.is_none()) {
            "cache entry self-test: hard-linked entry accepted"
        } else {
            None
        }
    }
}

/// Verify an authenticated _plan_v2.bin saved under another cache directory (e.g. after moving a cache dir) misses cleanly
/// instead of raising an uncaught LispError, while keeping its foreign path untouched.
// !caps: (!io !fs !try)
pub fn xal_st_moved_plan_check(td: String) -> Val {
    let d1 = xal_path_join(td, "plan_src");
    let d2 = xal_path_join(td, "plan_dst");
    let key = "0123456789abcdef0123456789abcdef0123456789abcdef";
    let mkey = xal_hash16("moved-plan-manifest");
    let obj1 = xal_path_join(d1, concat("u_", xal_hash16("u"), ".xao2"));
    let pl2 = xal_path_join(d2, xal_plan_file_name());
    sys_mkdir(d1);
    sys_mkdir(d2);
    xal_atomic_write_auth(key, "stub", obj1, 384, "obj");
    xal_save_plan(key, pl2, mkey, true, vec![obj1]);
    let r = xa_try(
        (|| {
            xal_try_load_plan(key, pl2, mkey, d2)
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        concat("moved-plan self-test: raised error instead of cache miss: ", (al_at(r, 1)).to_string())
    } else if (!((al_at(r, 1)).is_none())) {
        "moved-plan self-test: accepted plan referencing a foreign cache directory"
    } else {
        None
    }
}

/// Return a fake compiler script that exits 0 after writing malformed XAO7, XIF1, macro-expansion, or prelude output to --out.
pub fn xal_st_bad_comp_script() -> String {
    concat("#!/bin/sh\nout=; prev=\nfor a in \"$@\"; do [ \"$prev\" = --out ] && out=$a; prev=$a; done\n", "case \" $* \" in\n", "  *\" xa-xao-iface \"*) printf 'XIF1\\nZ bogus\\n' > \"$out\";;\n", "  *\" xa-xao-expand-unit\"*) printf '(def main () (* 2' > \"$out\";;\n", "  *\" xa-xao-macro-prelude-srcs \"*) printf '(defmacro m (x)' > \"$out\";;\n", "  *) printf XAO7 > \"$out\" && head -c 88 /dev/zero >> \"$out\";;\n", "esac\nexit 0\n")
}

/// Test that path p and its HMAC sidecar are both absent (nothing was signed into the cache).
// !caps: !fs-ro
pub fn xal_st_unsigned_p(p: String) -> bool {
    (sys_stat(p).is_none() && sys_stat(xal_mac_path(p)).is_none())
}

/// A compiler that exits 0 but emits malformed XAO7, XIF1, macro-expansion, or prelude output must fail the job
/// without HMAC-signing it into the cache, where every later build would load it as a hit and fail.
// !caps: (!io !fs !exec !try)
pub fn xal_st_compiler_output_check(td: String) -> Val {
    let comp = xal_path_join(td, "bad_out_comp.sh");
    let wc = xa_try(
        (|| {
            bytes_write_file(xal_st_bad_comp_script(), comp, 448)
        })
    );
    let key = "st-key";
    let src = xal_path_join(td, "bad_out_u.aln");
    let src_txt = "(def main () 0)\n";
    let ws = xa_try(
        (|| {
            bytes_write_file(src_txt, src, 384)
        })
    );
    let obj = xal_path_join(td, concat("u_", xal_hash16("bad-xao7"), ".xao2"));
    let rx = xa_try(
        (|| {
            xal_compile_one_xao_nt(
                vec![comp, "--call", "xa-compile-xao-air-x64"],
                obj,
                "bad (bad.aln)",
                td,
                "u0",
                key,
                "1"
            )
        })
    );
    let xif = xal_path_join(td, "xif_bad.xif");
    let ri = xa_try(
        (|| {
            xal_exec_iface_job_nt(
                vec![sym("iface"), comp, src, None, vec![td, 0, xal_hash16(src_txt), src], xif, 0, key],
                "2"
            )
        })
    );
    let pre = xal_path_join(td, "xmp_bad.xmp");
    let pre_txt = "(defmacro twice (x) (list (quote *) 2 x))\n";
    let wp = xal_atomic_write_auth(key, pre_txt, pre, 384, "xmp");
    let ck = "st-comp-key";
    let xme = xal_path_join(td, "xme_bad.xme");
    let rm = xa_try(
        (|| {
            xal_exec_mexp_job_nt(
                vec![
                    sym("mexp"),
                    comp,
                    src,
                    pre,
                    vec![
                        td,
                        0,
                        xal_hash16(src_txt),
                        xal_sha256_hex(src_txt),
                        xal_sha256_multi_hex(vec![ck, "xmac2", pre_txt]),
                        ck
                    ],
                    xme,
                    0,
                    key
                ],
                "3"
            )
        })
    );
    let rp = {
        let (ptxt, perr) = xal_extract_macro_prelude(vec![src_txt], comp, td, "4");
        vec![ptxt, perr]
    };
    if (!(al_eq(al_at(wc, 0), sym("ok")) && al_eq(al_at(ws, 0), sym("ok")) && al_truthy(&(wp)))) {
        "compiler-output self-test: cannot create fixtures"
    } else if (al_eq(al_at(rx, 0), sym("ok")) && (al_at(rx, 1)).is_none()) {
        "compiler-output self-test: malformed compiler XAO7 was accepted into the cache"
    } else if (al_eq(al_at(rx, 0), sym("err")) &&
        (string_find((al_at(rx, 1)).to_string(), "Malformed XAO7", 0) < 0)) {
        concat("compiler-output self-test: unexpected XAO7 error: ", (al_at(rx, 1)).to_string())
    } else if (!(al_eq(al_at(ri, 0), sym("ok")) &&
        stringp(al_at(ri, 1)) &&
        (string_find(al_at(ri, 1), "malformed interface", 0) >= 0))) {
        concat("compiler-output self-test: malformed XIF1 interface was not rejected: ", (al_at(ri, 1)).to_string())
    } else if (!(al_eq(al_at(rm, 0), sym("ok")) &&
        stringp(al_at(rm, 1)) &&
        (string_find(al_at(rm, 1), "malformed macro expansion", 0) >= 0))) {
        concat("compiler-output self-test: truncated macro expansion was not rejected: ", (al_at(rm, 1)).to_string())
    } else if (!((al_at(rp, 0)).is_none() &&
        stringp(al_at(rp, 1)) &&
        (string_find(al_at(rp, 1), "malformed manifest macro prelude", 0) >= 0))) {
        "compiler-output self-test: truncated macro prelude was not rejected"
    } else if (!(al_truthy(&(xal_st_unsigned_p(obj))) &&
        al_truthy(&(xal_st_unsigned_p(xif))) &&
        al_truthy(&(xal_st_unsigned_p(xme))))) {
        "compiler-output self-test: malformed compiler output left a signed cache artifact"
    } else {
        None
    }
}

/// Orchestrate all cache identity, directory reaping, refused-dir, and output-aliasing self-tests in a temp directory.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_cache_checks() -> Val {
    al_or(
        xal_st_cache_checks_1(),
        || {
            let (td, td_err) = xal_mktemp_dir("xa_xao_cachetest");
            if al_truthy(&(td_err)) {
                td_err
            } else {
                let e2 = al_or(
                    xal_st_cache_dir_checks(td),
                    || al_or(
                        xal_st_cache_entry_checks(td),
                        || al_or(
                            xal_st_moved_plan_check(td),
                            || al_or(
                                xal_st_compiler_output_check(td),
                                || al_or(xal_st_refused_dir_check(td), || xal_st_cache_alias_checks(td))
                            )
                        )
                    )
                );
                xal_rm_temp_dir(td);
                e2
            }
        }
    )
}

/// Self-test verifying AArch64 XAO1/XAO7 round-trips, arch flag bit 4, and rejection of malformed/duplicate ARCH and OOB defs.
pub fn xal_st_a64_xao6_and_parse() -> Val {
    let rt_txt = bytes_concat(
        vec![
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
    );
    let (o1, e1) = xal_parse_xao1(rt_txt);
    if al_truthy(&(e1)) {
        concat("a64 XAO1 parse failed: ", e1)
    } else {
        let enc = xal_encode_xao2(o1);
        let (o2, e2) = xal_decode_xao2(enc);
        if al_truthy(&(e2)) {
            concat("a64 XAO7 decode failed: ", e2)
        } else if ((xal_read_u32_at(enc, 4) & 16) == 0) {
            "a64 XAO7 flags bit 4 (16) not set"
        } else if (!((o2.len() == 27) && al_truthy(&(al_at(o2, 22))))) {
            "a64 XAO7 decode did not set slot 22 = t"
        } else {
            let ser = xal_serialize_xao1(o2);
            if (string_find(ser, "ARCH aarch64\n", 0) < 0) {
                "a64 XAO1 serializer missing ARCH aarch64"
            } else if ((string_find(ser, "TEXT_REL_A64_CALL26 0 ", 0) < 0) ||
                (string_find(ser, "TEXT_REL_A64_JUMP26 4 ", 0) < 0) ||
                (string_find(ser, "TEXT_REL_A64_ADR21 8 ", 0) < 0) ||
                (string_find(ser, "TEXT_REL_A64_ABS64 16 ", 0) < 0)) {
                "a64 XAO1 serializer missing TEXT_REL_A64_* lines"
            } else if (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH sparc64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n"))).is_none() {
                "unknown ARCH was not rejected"
            } else if (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nTEXT_REL_A64_CALL26 2 foo\nEND\n"))).is_none() {
                "unaligned TEXT_REL_A64_CALL26 was not rejected"
            } else if (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 3\nTEXT_HEX 010203\nEND\n"))).is_none() {
                "non-4B-aligned AArch64 .text was not rejected"
            } else if al_truthy(&(xal_st_lacks_p(
                xal_err_of(xal_parse_xao1("XAO1 o_dup_\nARCH aarch64\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
                "Duplicate ARCH directive in XAO1"
            ))) {
                "duplicate ARCH directive was not rejected"
            } else if al_truthy(&(xal_st_lacks_p(
                xal_err_of(xal_parse_xao1("XAO1 o_dup2_\nARCH aarch64\nARCH x86_64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
                "Duplicate ARCH directive in XAO1"
            ))) {
                "conflicting ARCH directive was not rejected"
            } else if (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3909090\nTEXT_DEF o_bad_fn 10000\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"))).is_none() {
                "out-of-bounds private TEXT_DEF was not rejected"
            } else if (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 4096\nCDATA_LEN 0\nCDATA_HEX \nEND\n"))).is_none() {
                "out-of-bounds private GDATA_DEF was not rejected"
            } else if (xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 0\nCDATA_LEN 0\nCDATA_HEX \nEND\n"))).is_none() {
                "zero-length section GDATA_DEF was not rejected"
            } else {
                None
            }
        }
    }
}

/// Self-test linking synthetic AArch64 objects and asserting EM_AARCH64 headers, 64 KiB alignment, and exact CALL26/JUMP26/ADR21/ABS64 encodings.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_a64_link_and_relocs() -> Val {
    let rt_txt = bytes_concat(
        vec![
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
    );
    let o2_txt = bytes_concat(
        vec![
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
    );
    let (p1, e1) = xal_parse_xao1(rt_txt);
    let (p2, e2) = xal_parse_xao1(o2_txt);
    if (al_truthy(&(e1)) || al_truthy(&(e2))) {
        concat("a64 link parse failed: ", (if al_truthy(&(e1)) { e1 } else { e2 }))
    } else {
        let (q1, d1) = xal_decode_xao2(xal_encode_xao2(p1));
        let (q2, d2) = xal_decode_xao2(xal_encode_xao2(p2));
        if (al_truthy(&(d1)) || al_truthy(&(d2))) {
            concat("a64 link XAO7 failed: ", (if al_truthy(&(d1)) { d1 } else { d2 }))
        } else {
            let (td, td_err) = xal_mktemp_dir("xa_a64_linktest");
            if al_truthy(&(td_err)) {
                td_err
            } else {
                let elf_path = xal_path_join(td, "a64_test.elf");
                let (_stats, lerr) = xal_link_xao_objects(vec![q1, q2], elf_path, 65536, 2);
                if al_truthy(&(lerr)) {
                    xal_rm_temp_dir(td);
                    concat("a64 link failed: ", lerr)
                } else {
                    let elf = read_file(elf_path);
                    xal_rm_temp_dir(td);
                    let emach = ((xal_read_u32_at(elf, 16) >> 16) & 65535);
                    let p1_align = xal_read_u64_at(elf, al_wrap((64 + 48)));
                    let p2_off = xal_read_u64_at(elf, al_wrap((120 + 8)));
                    let p2_va = xal_read_u64_at(elf, al_wrap((120 + 16)));
                    let p2_align = xal_read_u64_at(elf, al_wrap((120 + 48)));
                    let w_bl = xal_read_u32_at(elf, 192);
                    let w_b = xal_read_u32_at(elf, 196);
                    let w_adrp = xal_read_u32_at(elf, 200);
                    let w_add = xal_read_u32_at(elf, 204);
                    let v_abs64 = xal_read_u64_at(elf, 208);
                    let w_pad1 = xal_read_u32_at(elf, 216);
                    let w_loc_adrp = xal_read_u32_at(elf, 228);
                    let w_loc_add = xal_read_u32_at(elf, 232);
                    let w_pad2 = xal_read_u32_at(elf, 244);
                    let w_init0 = xal_read_u32_at(elf, 256);
                    let w_init1 = xal_read_u32_at(elf, 260);
                    let w_init2 = xal_read_u32_at(elf, 264);
                    let w_init3 = xal_read_u32_at(elf, 268);
                    let w_init_bl = xal_read_u32_at(elf, 272);
                    let w_init4 = xal_read_u32_at(elf, 276);
                    let w_init5 = xal_read_u32_at(elf, 280);
                    let w_init6 = xal_read_u32_at(elf, 284);
                    let v_crel64 = xal_read_u64_at(elf, 65552);
                    if (!(emach == 183)) {
                        concat("a64 ELF64 e_machine expected 183, got ", emach.to_string())
                    } else if (!((p1_align == 65536) && (p2_align == 65536) && (p2_off == 65536) && (p2_va == 4259840))) {
                        "a64 ELF64 64KiB p_align/dataoff mismatch"
                    } else if (!((w_pad1 == 3573751839) && (w_pad2 == 3573751839))) {
                        "a64 inter-object NOP padding mismatch"
                    } else if (!(w_bl == 2483027984)) {
                        concat("a64 CALL26 mismatch: ", w_bl.to_string())
                    } else if (!(w_b == 335544328)) {
                        concat("a64 JUMP26 mismatch: ", w_b.to_string())
                    } else if (!((w_adrp == 2415919233) && (w_add == 2432696353))) {
                        "a64 external ADR21 mismatch"
                    } else if (!(v_abs64 == 4259848)) {
                        concat("a64 ABS64 mismatch: ", v_abs64.to_string())
                    } else if (!((w_loc_adrp == 2415919234) && (w_loc_add == 2432712770))) {
                        "a64 local ADR21 mismatch"
                    } else if (!((w_init0 == 2847898621) &&
                        (w_init1 == 2432697341) &&
                        (w_init2 == 3506455551) &&
                        (w_init3 == 2835382271) &&
                        (w_init_bl == 2550136820) &&
                        (w_init4 == 2432697279) &&
                        (w_init5 == 2831252477) &&
                        (w_init6 == 3596551104))) {
                        "a64 xa_init_program stub mismatch"
                    } else if (!(v_crel64 == 4194532)) {
                        "a64 CDATA_REL64 mismatch"
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Self-test verifying mixed-arch link rejection, AArch64 x16 veneer deduplication/encoding, and x86-64/aarch64 cache isolation.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_a64_veneer_and_guards() -> Val {
    let rt_b = bytes_concat(vec![bytes_u32(2483027968), bytes_u32(335544320), bytes_u32(2483027968), bytes_u32(3596551104)]);
    let q_rt = xal_build_obj_arch(
        "_runtime",
        None,
        true,
        rt_b,
        vec![cons("_start", 0)],
        vec![cons(0, "target_far"), cons((al_wrap((1 << 29)) | 4), "target_far"), cons(8, "target_near")],
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let o2_b = xal_repeat_chunk(bytes_u32(3596551104), 20, None);
    let q_o2 = xal_build_obj_arch(
        "o_ven_",
        None,
        None,
        o2_b,
        vec![cons("target_near", 0), cons("target_far", 64)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let q_x64 = xal_build_obj(
        "_runtime",
        None,
        true,
        xal_bytes_of(vec![195]),
        vec![cons("_start", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    );
    let (_ms, merr) = xal_link_xao_objects(vec![q_x64, q_o2], "/dev/null", 0, 1);
    if (!(merr == "Cannot link mixed x86-64 and aarch64 objects")) {
        concat("a64 mixed-arch guard mismatch: ", (if al_truthy(&(merr)) { merr } else { "nil" }))
    } else {
        let (td, td_err) = xal_mktemp_dir("xa_a64_veneer");
        if al_truthy(&(td_err)) {
            td_err
        } else {
            let elf_path = xal_path_join(td, "a64_ven.elf");
            let (_st, verr) = xal_link_xao_objects_with_thresh(vec![q_rt, q_o2], elf_path, 65536, 1, 64);
            if al_truthy(&(verr)) {
                xal_rm_temp_dir(td);
                concat("a64 veneer link failed: ", verr)
            } else {
                let elf = read_file(elf_path);
                xal_rm_temp_dir(td);
                let tva = 4194592;
                let w_far_bl = xal_read_u32_at(elf, 192);
                let w_far_b = xal_read_u32_at(elf, 196);
                let w_near_bl = xal_read_u32_at(elf, 200);
                let v0 = xal_read_u32_at(elf, 208);
                let v1 = xal_read_u32_at(elf, 212);
                let v2 = xal_read_u32_at(elf, 216);
                let v3 = xal_read_u32_at(elf, 220);
                let exp_v0 = (3531603984 | al_wrap(((tva & 65535) << 5)));
                let exp_v1 = (4070572048 | al_wrap((((tva >> 16) & 65535) << 5)));
                let exp_v2 = (4072669200 | al_wrap((((tva >> 32) & 65535) << 5)));
                let exp_v3 = 3592356352;
                let k_x64 = xal_compiler_cache_key("x86_64-linux", "same");
                let k_a64 = xal_compiler_cache_key("aarch64-linux", "same");
                let fake_fs = vec![vec![0, "a.aln", 1, 0, xal_hash16("x")]];
                let (cli_a64, cli_err1) = xal_parse_cli(vec!["--target", "arm64-linux"], xal_default_cli_opts());
                let (cli_a64b, cli_err1b) = xal_parse_cli(vec!["--target", "aarch64"], xal_default_cli_opts());
                if (!(w_far_bl == 2483027972)) {
                    concat("a64 veneer bl mismatch: ", w_far_bl.to_string())
                } else if (!(w_far_b == 335544323)) {
                    concat("a64 veneer b mismatch: ", w_far_b.to_string())
                } else if (!(w_near_bl == 2483027974)) {
                    concat("a64 near direct bl mismatch: ", w_near_bl.to_string())
                } else if (!((v0 == exp_v0) && (v1 == exp_v1) && (v2 == exp_v2) && (v3 == exp_v3))) {
                    "a64 x16 veneer instruction words mismatch"
                } else if (!(xal_read_u64_at(elf, al_wrap((64 + 32))) == 348)) {
                    "a64 veneer island codeend / deduplication mismatch"
                } else if (k_x64 == k_a64) {
                    "cache key collided between x86_64-linux and aarch64-linux"
                } else if (xal_plan_file_name_for("x86_64-linux") == xal_plan_file_name_for("aarch64-linux")) {
                    "plan file name collided across targets"
                } else if (xal_sig_file_name_for("x86_64-linux") == xal_sig_file_name_for("aarch64-linux")) {
                    "sig file name collided across targets"
                } else if (xal_manifest_key(k_x64, fake_fs) == xal_manifest_key(k_a64, fake_fs)) {
                    "manifest key collided across targets"
                } else if (al_truthy(&(cli_err1)) || (!(al_at(cli_a64, 8) == "aarch64-linux"))) {
                    "alien-link --target arm64-linux normalization failed"
                } else if (al_truthy(&(cli_err1b)) || (!(al_at(cli_a64b, 8) == "aarch64-linux"))) {
                    "alien-link --target aarch64 normalization failed"
                } else if (xal_err_of(xal_parse_cli(vec!["--target", "riscv64-linux"], xal_default_cli_opts()))).is_none() {
                    "alien-link invalid --target was not rejected"
                } else if (xal_err_of(xal_parse_cli(vec!["--backend", "elf"], xal_default_cli_opts()))).is_none() {
                    "alien-link --backend was not rejected"
                } else if (xal_err_of(xal_parse_cli(vec!["--target", "x86_64-linux-air"], xal_default_cli_opts()))).is_none() {
                    "alien-link --target x86_64-linux-air was not rejected"
                } else {
                    None
                }
            }
        }
    }
}

/// Self-test verifying forward AArch64 veneer island placement and rejection of invalid ADR21 templates or rd=31.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_a64_fwd_veneer_and_guards() -> Val {
    let thresh = 128;
    let f0_b = bytes_concat(vec![bytes_u32(2483027968), bytes_u32(3596551104), bytes_u32(3573751839), bytes_u32(3573751839)]);
    let q_f0 = xal_build_obj_arch(
        "_runtime",
        None,
        true,
        f0_b,
        vec![cons("_start", 0)],
        vec![cons(0, "target_in_obj2")],
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let f1_b = xal_repeat_chunk(bytes_u32(3596551104), 40, None);
    let q_f1 = xal_build_obj_arch(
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
        true
    );
    let f2_b = xal_repeat_chunk(bytes_u32(3596551104), 4, None);
    let q_f2 = xal_build_obj_arch(
        "o_end_",
        None,
        None,
        f2_b,
        vec![cons("target_in_obj2", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let (td, td_err) = xal_mktemp_dir("xa_a64_fwdven");
    if al_truthy(&(td_err)) {
        td_err
    } else {
        let elf_path = xal_path_join(td, "a64_fwd.elf");
        let (_st, ferr) = xal_link_xao_objects_with_thresh(vec![q_f0, q_f1, q_f2], elf_path, 65536, 1, thresh);
        if al_truthy(&(ferr)) {
            xal_rm_temp_dir(td);
            concat("a64 forward veneer link failed: ", ferr)
        } else {
            let elf = read_file(elf_path);
            xal_rm_temp_dir(td);
            let pc = 4194496;
            let veneer_va = 4194512;
            let obj1_va = 4194528;
            let tva = 4194688;
            let init_end_va = 4194748;
            let w_bl = xal_read_u32_at(elf, 192);
            let v0 = xal_read_u32_at(elf, 208);
            let v1 = xal_read_u32_at(elf, 212);
            let v2 = xal_read_u32_at(elf, 216);
            let v3 = xal_read_u32_at(elf, 220);
            let exp_v0 = (3531603984 | al_wrap(((tva & 65535) << 5)));
            let exp_v1 = (4070572048 | al_wrap((((tva >> 16) & 65535) << 5)));
            let exp_v2 = (4072669200 | al_wrap((((tva >> 32) & 65535) << 5)));
            let exp_v3 = 3592356352;
            let bad_nop_txt = bytes_concat(
                vec![
                    "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
                    "TEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\n",
                    "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
                    "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
                    "CDATA_DEF rt_c 0\nEND\n"
                ]
            );
            let bad_xzr_txt = bytes_concat(
                vec![
                    "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
                    "TEXT_LEN 8\nTEXT_HEX 1f000090ff030091\n",
                    "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
                    "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
                    "CDATA_DEF rt_c 0\nEND\n"
                ]
            );
            let rtag_bad = xa_try(
                (|| {
                    xal_a64_rel_tag(4)
                })
            );
            let (onop, _e1) = xal_parse_xao1(bad_nop_txt);
            let (oxzr, _e2) = xal_parse_xao1(bad_xzr_txt);
            if ((al_wrap((tva - pc)) < thresh) || (al_wrap((init_end_va - pc)) <= thresh)) {
                "a64 forward veneer test geometry invalid"
            } else if ((veneer_va >= obj1_va) || (al_wrap((veneer_va - pc)) >= thresh)) {
                "a64 forward veneer placement invalid"
            } else if (!(w_bl == 2483027972)) {
                concat("a64 forward veneer bl mismatch: ", w_bl.to_string())
            } else if (!((v0 == exp_v0) && (v1 == exp_v1) && (v2 == exp_v2) && (v3 == exp_v3))) {
                "a64 forward veneer x16 words mismatch"
            } else if al_truthy(&(xal_st_lacks_p(
                xal_err_of(xal_link_xao_objects(vec![onop], "/dev/null", 65536, 1)),
                "invalid AArch64 ADR21 template or rd=31"
            ))) {
                "a64 ADR21 NOP;NOP template was not rejected"
            } else if al_truthy(&(xal_st_lacks_p(
                xal_err_of(xal_link_xao_objects(vec![oxzr], "/dev/null", 65536, 1)),
                "invalid AArch64 ADR21 template or rd=31"
            ))) {
                "a64 ADR21 rd=31 (XZR/SP) was not rejected"
            } else if (!((xal_norm_target("arm64-linux") == "aarch64-linux") &&
                (xal_norm_target("aarch64") == "aarch64-linux") &&
                (xal_norm_target("arm64") == "aarch64-linux") &&
                (xal_norm_target("x86-64-linux") == "x86_64-linux") &&
                (xal_norm_target("aarch64-apple-darwin") == "aarch64-apple-darwin") &&
                (xal_norm_target("arm64-darwin") == "aarch64-apple-darwin") &&
                (xal_norm_target("macos-arm64") == "aarch64-apple-darwin") &&
                (!(xal_compiler_cache_key("aarch64-apple-darwin", "same") == xal_compiler_cache_key("aarch64-linux", "same"))) &&
                (!(xal_compiler_cache_key("aarch64-apple-darwin", "same") == xal_compiler_cache_key("x86_64-linux", "same"))) &&
                xal_norm_target("riscv64-linux").is_none())) {
                "xal-norm-target failed"
            } else if (!(al_eq(al_at(rtag_bad, 0), sym("err")))) {
                "xal-a64-rel-tag accepted invalid kind 4"
            } else {
                None
            }
        }
    }
}

/// Self-test verifying xa_init_* -> rt_freeze_const_globals -> xa_top_* startup ordering on x86-64 and AArch64.
pub fn xal_st_init_freeze_top_order() -> Val {
    let x_rt = xal_build_obj(
        "_runtime",
        None,
        true,
        xal_bytes_of(vec![195, 195]),
        vec![cons("_start", 0), cons("rt_freeze_const_globals", 1)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    );
    let x_u1 = xal_build_obj(
        "u1",
        "xa_init_u1",
        None,
        xal_bytes_of(vec![195]),
        vec![cons("xa_init_u1", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    );
    let x_u2 = xal_build_obj(
        "u2",
        "xa_init_u2",
        None,
        xal_bytes_of(vec![195, 195]),
        vec![cons("xa_init_u2", 0), cons("xa_top_u2", 1)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    );
    let x_u3 = xal_build_obj(
        "u3",
        "xa_init_u3",
        None,
        xal_bytes_of(vec![195, 195]),
        vec![cons("xa_init_u3", 0), cons("xa_top_u3", 1)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None
    );
    let a_ret = bytes_u32(3596551104);
    let a_ret2 = bytes_concat(vec![a_ret, a_ret]);
    let a_rt = xal_build_obj_arch(
        "_runtime",
        None,
        true,
        a_ret2,
        vec![cons("_start", 0), cons("rt_freeze_const_globals", 4)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let a_u1 = xal_build_obj_arch(
        "u1",
        "xa_init_u1",
        None,
        a_ret,
        vec![cons("xa_init_u1", 0)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let a_u2 = xal_build_obj_arch(
        "u2",
        "xa_init_u2",
        None,
        a_ret2,
        vec![cons("xa_init_u2", 0), cons("xa_top_u2", 4)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let a_u3 = xal_build_obj_arch(
        "u3",
        "xa_init_u3",
        None,
        a_ret2,
        vec![cons("xa_init_u3", 0), cons("xa_top_u3", 4)],
        None,
        "",
        None,
        "",
        None,
        "",
        None,
        None,
        None,
        true
    );
    let exp_full = vec!["xa_init_u1", "xa_init_u2", "xa_init_u3", "rt_freeze_const_globals", "xa_top_u2", "xa_top_u3"];
    let exp_notop = vec!["xa_init_u1"];
    let exp_nofreeze = vec!["xa_init_u2", "xa_top_u2"];
    let tx1 = xal_p1_layout_text(xal_idx_list(vec![x_rt, x_u1, x_u2, x_u3], 0, None), None, 134217728);
    let tx2 = xal_p1_layout_text(xal_idx_list(vec![x_rt, x_u1], 0, None), None, 134217728);
    let tx3 = xal_p1_layout_text(xal_idx_list(vec![x_u2], 0, None), None, 134217728);
    let ta1 = xal_p1_layout_text(xal_idx_list(vec![a_rt, a_u1, a_u2, a_u3], 0, None), true, 134217728);
    let ta2 = xal_p1_layout_text(xal_idx_list(vec![a_rt, a_u1], 0, None), true, 134217728);
    let ta3 = xal_p1_layout_text(xal_idx_list(vec![a_u2], 0, None), true, 134217728);
    if (al_truthy(&(al_at(tx1, 12))) || (!(al_at(tx1, 1) == exp_full))) {
        "x64 init/freeze/top ordering mismatch"
    } else if (al_truthy(&(al_at(tx2, 12))) || (!(al_at(tx2, 1) == exp_notop))) {
        "x64 no-top init list mismatch"
    } else if (al_truthy(&(al_at(tx3, 12))) || (!(al_at(tx3, 1) == exp_nofreeze))) {
        "x64 no-freeze init/top list mismatch"
    } else if (al_truthy(&(al_at(ta1, 12))) || (!(al_at(ta1, 1) == exp_full))) {
        "a64 init/freeze/top ordering mismatch"
    } else if (al_truthy(&(al_at(ta2, 12))) || (!(al_at(ta2, 1) == exp_notop))) {
        "a64 no-top init list mismatch"
    } else if (al_truthy(&(al_at(ta3, 12))) || (!(al_at(ta3, 1) == exp_nofreeze))) {
        "a64 no-freeze init/top list mismatch"
    } else {
        None
    }
}

/// Verify a linked ELF64's xa_exports_table + BTBL + barrier layout at file offset exp-off for one architecture.
pub fn xal_st_check_btbl_elf(elf: String, exp_off: i64, cva: i64, rt_va: i64, obj_bar_va: i64, tag: String) -> Val {
    let e0_cstr = xal_read_u64_at(elf, exp_off);
    let e0_clo = xal_read_u64_at(elf, al_wrap((exp_off + 8)));
    let e0_ar = xal_read_u64_at(elf, al_wrap((exp_off + 16)));
    let t0_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 24)));
    let t0_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 32)));
    let t0_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 40)));
    let b0_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 48)));
    let b0_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 56)));
    let b0_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 64)));
    let b1_cstr = xal_read_u64_at(elf, al_wrap((exp_off + 72)));
    let b1_clo = xal_read_u64_at(elf, al_wrap((exp_off + 80)));
    let b2_cstr = xal_read_u64_at(elf, al_wrap((exp_off + 96)));
    let b2_clo = xal_read_u64_at(elf, al_wrap((exp_off + 104)));
    let b3_cstr = xal_read_u64_at(elf, al_wrap((exp_off + 120)));
    let b3_clo = xal_read_u64_at(elf, al_wrap((exp_off + 128)));
    let b4_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 144)));
    let b4_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 152)));
    let b4_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 160)));
    let end_q0 = xal_read_u64_at(elf, al_wrap((exp_off + 168)));
    let end_q1 = xal_read_u64_at(elf, al_wrap((exp_off + 176)));
    let end_q2 = xal_read_u64_at(elf, al_wrap((exp_off + 184)));
    if (!((e0_cstr == al_wrap((cva + 72))) && (e0_clo == cva) && (e0_ar == 1))) {
        concat(tag, ": public export entry mismatch")
    } else if (!((t0_q0 == 0) && (t0_q1 == 1112817986) && (t0_q2 == 0))) {
        concat(tag, ": BTBL sentinel terminator mismatch")
    } else if (!((b0_q0 == 1) && (b0_q1 == 0) && (b0_q2 == rt_va))) {
        concat(tag, ": runtime barrier entry mismatch")
    } else if (!((b1_cstr == al_wrap((cva + 72))) && (b1_clo == cva))) {
        concat(tag, ": BTBL public entry mismatch")
    } else if (!((b2_cstr == al_wrap((cva + 80))) && (b2_clo == al_wrap((cva + 24))))) {
        concat(tag, ": BTBL private def- entry mismatch")
    } else if (!((b3_cstr == al_wrap((cva + 80))) && (b3_clo == al_wrap((cva + 48))))) {
        concat(tag, ": BTBL lifted-lambda entry mismatch")
    } else if (!((b4_q0 == 1) && (b4_q1 == 0) && (b4_q2 == obj_bar_va))) {
        concat(tag, ": object non-user barrier entry mismatch")
    } else if (!((end_q0 == 0) && (end_q1 == 0) && (end_q2 == 0))) {
        concat(tag, ": BTBL trailing zero terminator mismatch")
    } else {
        None
    }
}

/// Verify M1/M2 short-closure (< 16B) guards across XAO1 parse, lazy xclo:* link, binary XAO7 EXPORT, and valid slow BTBL.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_btbl_short_clo_guards(rx1: Vec<Val>) -> Val {
    let (_s1, es1) = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nEXPORT f xclo:f o_l_xen_1 0\nEND\n");
    let (_s2, es2) = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nBTBL xclo:f o_l_xen_1\nEND\n");
    let (_s3, es3) = xal_parse_xao1("XAO1 o_g_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:g 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6700000000000000\nCDATA_DEF glob_clo 0\nCDATA_DEF glob_str 0\nBTBL glob_clo glob_str\nEND\n");
    let (oa_short, eoa_s) = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_DEF xclo:short_f 0\nEND\n");
    let (ob_short, eob_s) = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:short_f o_b_xen_1\nEND\n");
    let (oa_ok, eoa_ok) = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 24\nCDATA_HEX 000000000000000000000000000000000000000000000000\nCDATA_DEF xclo:ext_f 0\nEND\n");
    let (ob_ok, eob_ok) = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:ext_f o_b_xen_1\nEND\n");
    if es1.is_none() {
        "short local EXPORT closure (< 16B) was not rejected at parse time"
    } else if es2.is_none() {
        "short local BTBL xclo closure (< 16B) was not rejected at parse time"
    } else if es3.is_none() {
        "short local BTBL global closure (< 16B) was not rejected at parse time"
    } else if (al_truthy(&(eoa_s)) || al_truthy(&(eob_s)) || al_truthy(&(eoa_ok)) || al_truthy(&(eob_ok))) {
        concat("cross-object BTBL fixture parse failed: ", if al_truthy(&(eoa_s)) {
            eoa_s
        } else {
            (if al_truthy(&(eob_s)) { eob_s } else { (if al_truthy(&(eoa_ok)) { eoa_ok } else { eob_ok }) })
        })
    } else {
        let xshort_res = xa_try(
            (|| {
                xal_link_xao_objects(vec![rx1, oa_short, ob_short], "/dev/null", 65536, 1)
            })
        );
        let bad_exp_bin = bytes_concat(vec![bytes_u32(1), "f", bytes_u32(16), bytes_u32(0), bytes_u32(0)]);
        let ok_bt_bin = bytes_concat(vec![bytes_u32(0), bytes_u32(0)]);
        let ob_bin_base = map_put(map_put(map_put(xal_build_obj_full(
            "o_x_",
            None,
            None,
            xal_bytes_of(vec![195]),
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
        ), 14, bad_exp_bin), 23, ok_bt_bin), 24, 1);
        let bin_exp_res = xa_try(
            (|| {
                xal_link_xao_objects(vec![rx1, ob_bin_base], "/dev/null", 65536, 1)
            })
        );
        if (!(al_eq(al_at(xshort_res, 0), sym("err")))) {
            "cross-object 8B lazy xclo:* BTBL target was not rejected at link time"
        } else if (!(al_eq(al_at(bin_exp_res, 0), sym("err")))) {
            "binary XAO7 8B local EXPORT closure alongside BTBL was not rejected at link time"
        } else {
            let (td, td_err) = xal_mktemp_dir("xa_btbl_slow");
            if al_truthy(&(td_err)) {
                td_err
            } else {
                let elf_p = xal_path_join(td, "slow_bt.elf");
                let (_st, sl_err) = xal_link_xao_objects(vec![rx1, oa_ok, ob_ok], elf_p, 65536, 1);
                xal_rm_temp_dir(td);
                if al_truthy(&(sl_err)) {
                    concat("valid cross-object lazy xclo:* BTBL slow link failed: ", sl_err)
                } else {
                    None
                }
            }
        }
    }
}

/// Self-test verifying XAO7 BTBL + USER_TEXT_END round-trips, stale XAO6 rejection, and x86-64/AArch64 ELF64 BTBL layouts.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_btbl_and_xao7() -> Val {
    let cdata_hex = xal_hex_encode(bytes_concat(vec![xal_zeros(72), "pub", xal_zeros(5), "prv", xal_zeros(5)]));
    let rt_x64_txt = "XAO1 _runtime\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n";
    let o_x64_txt = bytes_concat(
        vec![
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
    );
    let rt_a64_txt = "XAO1 _runtime\nARCH aarch64\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n";
    let o_a64_txt = bytes_concat(
        vec![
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
    );
    let stale_xao6 = bytes_concat(vec!["XAO6", xal_zeros(88)]);
    let dec_stale = xa_try(
        (|| {
            xal_decode_xao2(stale_xao6)
        })
    );
    let trunc_bt = bytes_concat(vec!["XAO7", xal_zeros(80), bytes_u32(4), bytes_u32(4294967295), bytes_u32(0)]);
    let dec_trunc_bt = xa_try(
        (|| {
            xal_decode_xao2(trunc_bt)
        })
    );
    if (!(al_eq(al_at(dec_stale, 0), sym("err")))) {
        "stale XAO6 magic was not rejected by XAO7 decoder"
    } else if (!(al_eq(al_at(dec_trunc_bt, 0), sym("err")))) {
        "truncated XAO7 btbl section was not rejected by decoder"
    } else if (xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 1\nUSER_TEXT_END 2\nEND\n"))).is_none() {
        "duplicate USER_TEXT_END was not rejected"
    } else if (xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 8\nEND\n"))).is_none() {
        "out-of-bounds USER_TEXT_END was not rejected"
    } else if (xal_err_of(xal_parse_xao1("XAO1 o_b_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nUSER_TEXT_END 2\nEND\n"))).is_none() {
        "unaligned AArch64 USER_TEXT_END was not rejected"
    } else if (xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nBTBL @cdata+999 @cdata+0\nEND\n"))).is_none() {
        "out-of-bounds BTBL @cdata offset was not rejected"
    } else if al_truthy(&(xal_st_lacks_p(
        xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT f @cdata+4 @cdata+0 0\nEND\n")),
        "EXPORT @cdata offset out of range"
    ))) {
        "out-of-bounds EXPORT @cdata offset was not rejected"
    } else {
        xal_binds(
            rx1(er1)(xal_parse_xao1(rt_x64_txt))(
                ox1(eo1)(xal_parse_xao1(o_x64_txt)),
                ra1(era1)(xal_parse_xao1(rt_a64_txt)),
                oa1(eoa1)(xal_parse_xao1(o_a64_txt))
            ),
            if (al_truthy(&(er1)) || al_truthy(&(eo1)) || al_truthy(&(era1)) || al_truthy(&(eoa1))) {
                concat("btbl XAO1 parse failed: ", if al_truthy(&(er1)) {
                    er1
                } else {
                    (if al_truthy(&(eo1)) { eo1 } else { (if al_truthy(&(era1)) { era1 } else { eoa1 }) })
                })
            } else {
                {
                    let gerr = xal_st_btbl_short_clo_guards(rx1);
                    if al_truthy(&(gerr)) {
                        gerr
                    } else {
                        let ex1 = xal_encode_xao2(ox1);
                        let ea1 = xal_encode_xao2(oa1);
                        let (dx1, edx1) = xal_decode_xao2(ex1);
                        let (da1, eda1) = xal_decode_xao2(ea1);
                        if (al_truthy(&(edx1)) || al_truthy(&(eda1))) {
                            concat("btbl XAO7 decode failed: ", (if al_truthy(&(edx1)) { edx1 } else { eda1 }))
                        } else if ((!(al_truthy(&(string_eq_at(ex1, 0, "XAO7"))))) ||
                            (!(al_truthy(&(string_eq_at(ea1, 0, "XAO7")))))) {
                            "XAO7 magic missing from encoded object"
                        } else if ((!(dx1.len() == 27)) || (!(al_at(dx1, 24) == 12)) || ((al_at(dx1, 23)).len() == 0)) {
                            "x86-64 XAO7 BTBL/USER_TEXT_END decode mismatch"
                        } else if ((!(da1.len() == 27)) || (!(al_at(da1, 24) == 12)) || ((al_at(da1, 23)).len() == 0)) {
                            "a64 XAO7 BTBL/USER_TEXT_END decode mismatch"
                        } else {
                            let sx1 = xal_serialize_xao1(dx1);
                            let sa1 = xal_serialize_xao1(da1);
                            if ((string_find(sx1, "BTBL @cdata+24 @cdata+80\n", 0) < 0) ||
                                (string_find(sx1, "USER_TEXT_END 12\n", 0) < 0) ||
                                (string_find(sa1, "BTBL @cdata+48 @cdata+80\n", 0) < 0) ||
                                (string_find(sa1, "USER_TEXT_END 12\n", 0) < 0)) {
                                "XAO1 serializer missing BTBL or USER_TEXT_END lines"
                            } else {
                                xal_binds(
                                    rx2(_er2)(xal_parse_xao1(xal_serialize_xao1(rx1)))(
                                        ox2(eo2)(xal_parse_xao1(sx1)),
                                        ra2(_era2)(xal_parse_xao1(xal_serialize_xao1(ra1))),
                                        oa2(eoa2)(xal_parse_xao1(sa1))
                                    ),
                                    if (al_truthy(&(eo2)) || al_truthy(&(eoa2))) {
                                        concat("btbl XAO1 round-trip parse failed: ", (if al_truthy(&(eo2)) { eo2 } else { eoa2 }))
                                    } else {
                                        {
                                            let (td, td_err) = xal_mktemp_dir("xa_btbl_test");
                                            if al_truthy(&(td_err)) {
                                                td_err
                                            } else {
                                                let elf_x64 = xal_path_join(td, "bt_x64.elf");
                                                let elf_a64 = xal_path_join(td, "bt_a64.elf");
                                                let (_s1, l1) = xal_link_xao_objects(vec![rx2, ox2], elf_x64, 65536, 1);
                                                let (_s2, l2) = xal_link_xao_objects(vec![ra2, oa2], elf_a64, 65536, 1);
                                                if (al_truthy(&(l1)) || al_truthy(&(l2))) {
                                                    xal_rm_temp_dir(td);
                                                    concat("btbl link failed: ", (if al_truthy(&(l1)) { l1 } else { l2 }))
                                                } else {
                                                    let bx = read_file(elf_x64);
                                                    let ba = read_file(elf_a64);
                                                    xal_rm_temp_dir(td);
                                                    let cx = xal_st_check_btbl_elf(bx, 4184, 4198400, 4194496, 4194572, "x86-64 btbl");
                                                    if al_truthy(&(cx)) {
                                                        cx
                                                    } else {
                                                        xal_st_check_btbl_elf(ba, 65624, 4259840, 4194496, 4194540, "a64 btbl")
                                                    }
                                                }
                                            }
                                        }
                                    }
                                )
                            }
                        }
                    }
                }
            }
        )
    }
}

/// A nonzero .text slice bias must not change branch PCs or local target bases on either architecture.
pub fn xal_st_reloc_slice_bias() -> Val {
    let tb = xal_zeros(16);
    let base = 4194304;
    let bvas = vec![base, 0, 0, 0];
    let vas = bytes_u64(al_wrap((base + 32)));
    let tr = bytes_concat(vec![bytes_u32(0), bytes_u32(0), bytes_u32(8), bytes_u32(2147483648)]);
    let x64 = xal_patch_job_text(tb, tr, 0, 16, 0, bvas, vas, None, "bias");
    let a64_cfg = vec![None, 134217728];
    let a64 = xal_patch_job_text(tb, tr, 0, 16, 0, bvas, vas, a64_cfg, "bias");
    let xb = xal_patch_job_text(
        (&tb[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&tr[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        0,
        8,
        8,
        bvas,
        vas,
        None,
        "bias"
    );
    let ab = xal_patch_job_text(
        (&tb[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&tr[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        0,
        8,
        8,
        bvas,
        vas,
        a64_cfg,
        "bias"
    );
    let xo = xal_patch_job_text(
        (&tb[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&tr[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        0,
        8,
        8,
        bvas,
        vas,
        None,
        "bias"
    );
    let ao = xal_patch_job_text(
        (&tb[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&tr[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        0,
        8,
        8,
        bvas,
        vas,
        a64_cfg,
        "bias"
    );
    if (al_truthy(&(al_at(x64, 1))) ||
        al_truthy(&(al_at(a64, 1))) ||
        al_truthy(&(al_at(xb, 1))) ||
        al_truthy(&(al_at(ab, 1)))) {
        "Relocation slice patch failed"
    } else if (!(al_at(xb, 0) == (&(al_at(x64, 0))[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
        "x86-64 relocation slice changed PC displacement"
    } else if (!(al_at(ab, 0) == (&(al_at(a64, 0))[8..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
        "AArch64 relocation slice changed PC displacement"
    } else if (!(al_truthy(&(al_at(xo, 1))) && al_truthy(&(al_at(ao, 1))))) {
        "Relocation before the slice was not rejected"
    } else {
        None
    }
}

/// Check local BTBL boundary offsets and both orders of mixed local/external fields.
pub fn xal_st_btbl_framing() -> Val {
    let clo = bytes_u32(0);
    let name = bytes_u32(15);
    let ext = concat(bytes_u32(4294967295), bytes_u32(1), "n");
    let local = concat(clo, name);
    let ext_first = concat(ext, name, local);
    let ext_last = concat(local, clo, ext);
    if (!(al_truthy(&(xal_validate_btbl_bin(local, 0, 8, 16))))) {
        "Local BTBL boundary offsets were rejected"
    } else if (al_truthy(&(xal_validate_btbl_bin(local, 0, 8, 15))) ||
        al_truthy(&(xal_validate_btbl_bin(concat(clo, bytes_u32(16)), 0, 8, 16))) ||
        al_truthy(&(xal_validate_btbl_bin(local, 0, 7, 16)))) {
        "Invalid local BTBL framing or offset was accepted"
    } else if (!(al_truthy(&(xal_validate_btbl_bin(ext_first, 0, ext_first.len(), 16))) &&
        al_truthy(&(xal_validate_btbl_bin(ext_last, 0, ext_last.len(), 16))))) {
        "Mixed local/external BTBL framing was rejected"
    } else if al_truthy(&(xal_validate_btbl_bin(ext_last, 0, al_wrap((ext_last.len() - 1)), 16))) {
        "Truncated external BTBL field was accepted"
    } else {
        None
    }
}

/// Build a synthetic Mach-O 64-bit object with `n` external symbols in reverse name order plus one trailing duplicate.
// local
fn xal_st_make_macho_syms(k: i64, n: i64, st_off: i64, nlist_acc: XalStrlist, str_acc: XalStrlist) -> Vec<Val> {
    if (k >= n) {
        let dup = bytes_concat(vec![bytes_u32(1), bytes_byte(15), bytes_byte(1), xal_bytes_of(vec![0, 0]), xal_zeros(8)]);
        let nlists = bytes_concat(reverse(cons(dup, nlist_acc)));
        let strtab = bytes_concat(cons(bytes_byte(0), reverse(str_acc)));
        vec![nlists, strtab]
    } else {
        let nm = concat("_s", (al_wrap((n - k))).to_string());
        let rec = bytes_concat(vec![bytes_u32(st_off), bytes_byte(15), bytes_byte(1), xal_bytes_of(vec![0, 0]), xal_zeros(8)]);
        xal_st_make_macho_syms(al_wrap((k + 1)), n, al_wrap((st_off + al_wrap((nm.len() + 1)))), cons(rec, nlist_acc), cons(concat(nm, bytes_byte(0)), str_acc))
    }
}

/// Verify XAO7 decode rejects hostile exports/relocs, Mach-O symtab sorts O(N log N) within strsize, and COFF rejects offset < 4.
// !caps: !try
pub fn xal_st_xao7_hostile_decode() -> Val {
    let base = xal_build_obj_full(
        "o_h_",
        None,
        None,
        xal_bytes_of(vec![195, 195, 195, 195]),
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
    );
    let bad_exp_trunc = xal_encode_xao2(map_put(base, 14, "abc"));
    let bad_exp_clo = xal_encode_xao2(map_put(base, 14, bytes_concat(vec![bytes_u32(1), "f", bytes_u32(8), bytes_u32(0), bytes_u32(0)])));
    let bad_exp_cstr = xal_encode_xao2(map_put(base, 14, bytes_concat(vec![bytes_u32(1), "f", bytes_u32(0), bytes_u32(12), bytes_u32(0)])));
    let bad_rel_loc = xal_encode_xao2(map_put(base, 11, concat(bytes_u32(0), bytes_u32(2684354559))));
    let bad_rel_ext = xal_encode_xao2(map_put(base, 11, concat(bytes_u32(0), bytes_u32(9))));
    let bad_crel_off = xal_encode_xao2(map_put(base, 12, concat(bytes_u32(12), bytes_u32(2147483648))));
    let ms = xal_st_make_macho_syms(0, 512, 1, None, None);
    let nlists = al_at(ms, 0);
    let strtab = al_at(ms, 1);
    let symoff = 56;
    let stroff = al_wrap((symoff + nlists.len()));
    let lc = bytes_concat(
        vec![
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(symoff),
            bytes_u32(513),
            bytes_u32(stroff),
            bytes_u32(strtab.len())
        ]
    );
    let mh = bytes_concat(
        vec![
            bytes_u32(4277009103),
            bytes_u32(16777228),
            bytes_u32(0),
            bytes_u32(1),
            bytes_u32(1),
            bytes_u32(24),
            bytes_u32(0),
            bytes_u32(0)
        ]
    );
    let mobj = bytes_concat(vec![mh, lc, nlists, strtab, "TRAILING_GARBAGE"]);
    let msyms = xal_macho_ext_syms(mobj);
    let cstr = concat(bytes_u32(16), "_ok_long_sym");
    let csym_bad = bytes_concat(vec![bytes_u32(0), bytes_u32(2), bytes_u32(0), xal_bytes_of(vec![1, 0, 0, 0, 2, 0])]);
    let csym_ok = bytes_concat(vec![bytes_u32(0), bytes_u32(4), bytes_u32(0), xal_bytes_of(vec![1, 0, 0, 0, 2, 0])]);
    let cobj = bytes_concat(
        vec![
            xal_bytes_of(vec![100, 134, 1, 0]),
            xal_zeros(4),
            bytes_u32(20),
            bytes_u32(2),
            xal_zeros(4),
            csym_bad,
            csym_ok,
            cstr,
            "JUNK"
        ]
    );
    let csyms = xal_coff_ext_syms_loop(cobj, 20, 2, 56, 72, 0, None);
    let bad_xao7_oob = bytes_concat(
        vec![
            "XAO7",
            xal_zeros(4),
            bytes_u32(1),
            xal_zeros(44),
            bytes_u32(16),
            xal_zeros(28),
            bytes_u32(4294967295)
        ]
    );
    let bad_xao8_oob = bytes_concat(
        vec![
            "XAO8",
            xal_zeros(4),
            bytes_u32(1),
            xal_zeros(44),
            bytes_u32(16),
            xal_zeros(36),
            bytes_u32(4294967295)
        ]
    );
    let x7_err = {
        let (_o, e) = xal_decode_xao2_safe(bad_xao7_oob);
        e
    };
    let x8_err = {
        let (_o, e) = xal_decode_xao2_safe(bad_xao8_oob);
        e
    };
    let mb_rec = bytes_concat(vec![bytes_u32(1), bytes_byte(15), bytes_byte(1), xal_bytes_of(vec![0, 0]), xal_zeros(8)]);
    let mb_nlists = xal_repeat_chunk(mb_rec, 512, None);
    let mb_str = concat(bytes_byte(0), xal_repeat_chunk("AAAAAAAA", 256, None));
    let mb_lc = bytes_concat(
        vec![
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(56),
            bytes_u32(512),
            bytes_u32(al_wrap((56 + mb_nlists.len()))),
            bytes_u32(mb_str.len())
        ]
    );
    let mb_syms = xal_macho_ext_syms(bytes_concat(vec![mh, mb_lc, mb_nlists, mb_str]));
    let cb_rec = bytes_concat(vec![bytes_u32(0), bytes_u32(4), bytes_u32(0), xal_bytes_of(vec![1, 0, 0, 0, 2, 0])]);
    let cb_syms_bin = xal_repeat_chunk(cb_rec, 512, None);
    let cb_str = concat(bytes_u32(2052), xal_repeat_chunk("BBBBBBBB", 256, None));
    let cb_obj = bytes_concat(
        vec![
            xal_bytes_of(vec![100, 134, 1, 0]),
            xal_zeros(4),
            bytes_u32(20),
            bytes_u32(512),
            xal_zeros(4),
            cb_syms_bin,
            cb_str
        ]
    );
    let cb_syms = xal_coff_ext_syms_loop(cb_obj, 20, 512, al_wrap((20 + cb_syms_bin.len())), cb_obj.len(), 0, None);
    let mo_nlists = xal_st_make_macho_overlap_nlists(1, 257, None);
    let mo_lc = bytes_concat(
        vec![
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(56),
            bytes_u32(256),
            bytes_u32(al_wrap((56 + mo_nlists.len()))),
            bytes_u32(mb_str.len())
        ]
    );
    let mo_syms = xal_macho_ext_syms(bytes_concat(vec![mh, mo_lc, mo_nlists, mb_str]));
    if ({
        let (_o, e) = xal_decode_xao2_safe(bad_exp_trunc);
        e
    }).is_none() {
        "Hostile truncated XAO7 exports accepted"
    } else if ({
        let (_o, e) = xal_decode_xao2_safe(bad_exp_clo);
        e
    }).is_none() {
        "Hostile OOB XAO7 export closure accepted"
    } else if ({
        let (_o, e) = xal_decode_xao2_safe(bad_exp_cstr);
        e
    }).is_none() {
        "Hostile OOB XAO7 export cstring accepted"
    } else if ({
        let (_o, e) = xal_decode_xao2_safe(bad_rel_loc);
        e
    }).is_none() {
        "Hostile OOB XAO7 local reloc target accepted"
    } else if ({
        let (_o, e) = xal_decode_xao2_safe(bad_rel_ext);
        e
    }).is_none() {
        "Hostile OOB XAO7 ext reloc index accepted"
    } else if ({
        let (_o, e) = xal_decode_xao2_safe(bad_crel_off);
        e
    }).is_none() {
        "Hostile OOB XAO7 crel patch site accepted"
    } else if (!(stringp(x7_err) && (string_find(x7_err, "payload length mismatch", 0) >= 0))) {
        concat("Hostile XAO7 OOB rel_syms gave wrong error: ", x7_err.to_string())
    } else if (!(stringp(x8_err) && (string_find(x8_err, "payload length mismatch", 0) >= 0))) {
        concat("Hostile XAO8 OOB rel_syms gave wrong error: ", x8_err.to_string())
    } else if (!((xal_list_len(mb_syms) == 1) && (head(mb_syms).len() == 2048))) {
        "Mach-O duplicate strx symtab bomb did not deduplicate to 1 symbol"
    } else if (!((xal_list_len(cb_syms) == 1) && (head(cb_syms).len() == 2048))) {
        "COFF duplicate strtab-offset symtab bomb did not deduplicate to 1 symbol"
    } else if (xal_list_len(mo_syms) > 48) {
        "Mach-O overlapping-suffix symtab bomb exceeded O(N) byte cap"
    } else if (!(xal_list_len(msyms) == 512)) {
        "Mach-O ext sym sort/dedup count mismatch"
    } else if (!(head(msyms) == "_s1")) {
        "Mach-O ext sym sort order mismatch"
    } else if (!(csyms == vec!["_ok_long_sym"])) {
        "COFF ext-syms failed strtab boundary/header-offset check"
    } else {
        None
    }
}

/// Build Mach-O nlist_64 records with distinct strx offsets k..lim-1 for overlapping-suffix OOM-cap testing.
// local
fn xal_st_make_macho_overlap_nlists(k: i64, lim: i64, acc: XalStrlist) -> String {
    if (k >= lim) {
        bytes_concat(reverse(acc))
    } else {
        let rec = bytes_concat(vec![bytes_u32(k), bytes_byte(15), bytes_byte(1), xal_bytes_of(vec![0, 0]), xal_zeros(8)]);
        xal_st_make_macho_overlap_nlists(al_wrap((k + 1)), lim, cons(rec, acc))
    }
}

/// Run all AArch64, init-freeze-top, and XAO7/BTBL linker self-test suites in sequence.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_a64_tests() -> Val {
    al_or(
        xal_st_reloc_slice_bias(),
        || al_or(
            xal_st_btbl_framing(),
            || al_or(
                xal_st_xao7_hostile_decode(),
                || al_or(
                    xal_st_init_freeze_top_order(),
                    || al_or(
                        xal_st_a64_xao6_and_parse(),
                        || al_or(
                            xal_st_a64_link_and_relocs(),
                            || al_or(
                                xal_st_a64_veneer_and_guards(),
                                || al_or(xal_st_a64_fwd_veneer_and_guards(), || xal_st_btbl_and_xao7())
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Write fixture units and return a manifest in source order.
// !caps: (!io !fs)
pub fn xal_st_xif_write_units(td: String, sources: XalStrlist, i: i64, paths: XalStrlist) -> XalStrlist {
    if sources.is_none() {
        reverse(paths)
    } else {
        let path = xal_path_join(td, concat("unit-", i.to_string(), ".aln"));
        let _w = bytes_write_file(head(sources), path, 384);
        xal_st_xif_write_units(td, tail(sources), al_wrap((i + 1)), cons(concat(path, "\n"), paths))
    }
}

/// Run one manifest through each target and check the value `main` prints or the specific build error. An
/// aarch64-linux binary runs under `qemu`; with `qemu` "" it is only built (the caller reports the run as [SKIP]).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_backends(td: String, comp: String, man: String, targets: XalStrlist, want: String, bad: bool, qemu: String) -> Val {
    if targets.is_none() {
        None
    } else {
        let target = head(targets);
        let a64 = (target == "aarch64-linux");
        let out = xal_path_join(td, concat(target, ".elf"));
        let cache = xal_path_join(td, concat("cache-", target));
        let (_stats, err) = xal_build_manifest_target(man, out, comp, cache, cons(0, 180224), target);
        let problem = (if al_truthy(&(bad)) { if (al_truthy(&(err)) && (string_find(err, want, 0) >= 0)) {
            None
        } else {
            concat("expected ", want, ", got ", (if al_truthy(&(err)) { err } else { "success" }))
        } } else { (if al_truthy(&(err)) { err } else { (if (al_truthy(&(a64)) && (qemu == "")) { None } else { {
            let r = sys_exec(
                if al_truthy(&(a64)) {
                    vec![qemu, out, "--call", "main"]
                } else {
                    vec![out, "--call", "main"]
                },
                ""
            );
            if ((head(r) == 0) && (head(tail(r)) == concat(want, "\n"))) {
                None
            } else {
                concat("expected ", want, ", got ", head(tail(r)), nth(2, r))
            }
        } }) }) });
        if al_truthy(&(problem)) {
            concat(target, ": ", problem)
        } else {
            xal_st_xif_backends(td, comp, man, tail(targets), want, bad, qemu)
        }
    }
}

/// Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on `targets` (AArch64 runs under `qemu`).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_build_on(comp: String, label: String, sources: XalStrlist, want: String, bad: bool, targets: XalStrlist, qemu: String) -> Val {
    let (td, temp_err) = xal_mktemp_dir("xa_xif_test");
    if al_truthy(&(temp_err)) {
        temp_err
    } else {
        let man = xal_path_join(td, "test.manifest");
        let paths = xal_st_xif_write_units(td, sources, 0, None);
        let _w = bytes_write_file(bytes_concat(paths), man, 384);
        let problem = xal_st_xif_backends(td, comp, man, targets, want, bad, qemu);
        xal_rm_temp_dir(td);
        if al_truthy(&(problem)) {
            concat(label, ": ", problem)
        } else {
            None
        }
    }
}

/// Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on x86-64 AIR.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_build(comp: String, label: String, sources: XalStrlist, want: String, bad: bool) -> Val {
    xal_st_xif_build_on(comp, label, sources, want, bad, vec!["x86_64-linux"], "")
}

/// First executable regular file `nm` in `dirs` (the system bin dirs `sys-exec` resolves bare names in), or "".
// !caps: (!fs-ro !try)
pub fn xal_st_which_in(nm: String, dirs: XalStrlist) -> String {
    if dirs.is_none() {
        ""
    } else {
        let p = concat(head(dirs), "/", nm);
        let st = xal_stat_quiet(p);
        if (al_truthy(&(xal_reg_stat_p(st))) && (!((nth(2, st) & 73) == 0))) {
            p
        } else {
            xal_st_which_in(nm, tail(dirs))
        }
    }
}

/// Probe `$HOME/.local/bin/<nm>` for an optional tool only when it and that directory are owned by the user and not
/// group- (unless the user's own group) or world-writable; "" otherwise.
// !caps: !exec
pub fn xal_st_which_local(nm: String) -> String {
    let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", nm], "");
    if (head(ex) == 0) {
        head(tail(ex))
    } else {
        ""
    }
}

/// Absolute path of optional tool `nm` in the system bin dirs, else a safe `$HOME/.local/bin` entry; "" when absent.
// !caps: (!fs-ro !exec !try)
pub fn xal_st_which(nm: String) -> String {
    let p = xal_st_which_in(nm, vec!["/usr/bin", "/bin", "/usr/local/bin"]);
    if (p == "") {
        xal_st_which_local(nm)
    } else {
        p
    }
}

/// Locate qemu-aarch64 (else qemu-aarch64-static) to run the AArch64 XIF self-test binaries; "" when absent.
// !caps: (!fs-ro !exec !try)
pub fn xal_st_find_qemu() -> String {
    let q = xal_st_which("qemu-aarch64");
    if (q == "") {
        xal_st_which("qemu-aarch64-static")
    } else {
        q
    }
}

/// Cover provisional fields, late Wave-2 activation, reserved twin defs/structs/ADTs/macros, and module flattening.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_resolution(comp: String) -> Val {
    al_or(
        xal_st_xif_build(comp, "cross-unit fields", vec![
            "(type (Id a) a) (struct (Box a) (val a)) (data (Opt a) None (Some (val a)))",
            "(struct Pt (x (Id f64))) (struct Hold (b (Box i64))) (data Wrap (W (x (Opt i64))) Empty)\n         (def mk () (list (pt-x (make-pt 1.5)) (box-val (hold-b (make-hold (make-box 42))))))\n         (def wrap () -> Wrap (W (Some 24)))",
            "(def main () (list (mk) (match (wrap) ((W (Some n)) n) (_ 0))))"
        ], "((1.5 42) 24)", None),
        || al_or(
            xal_st_xif_build(comp, "undefined generic field", vec!["(struct Hold (b (Missing i64)))", "(def main () 42)"], "unknown parameterized type missing", true),
            || al_or(
                xal_st_xif_build(comp, "wrong sibling type arity", vec!["(struct (Box a) (val a))", "(struct Hold (b (Box i64 str))) (def main () 42)"], "Type box expects 1 type argument, got 2", true),
                || al_or(
                    xal_st_xif_build(comp, "caller-owned Wave-2 alias", vec![
                        "(def get-k ((m MyMap)) -> i64 (map-get-or m \"k\" 0))",
                        "(type MyMap (map str i64)) (def dyn-list () -> any (list 42))\n         (def take-str ((s str)) -> i64 (string-length s))\n         (def main () -> i64\n           (let ((xs (dyn-list)) (n (get-k (map \"k\" 7))))\n             (+ n (if (and (pairp xs) (stringp (car xs))) (take-str (car xs)) 0))))"
                    ], "7", None),
                    || al_or(
                        xal_st_xif_build(comp, "reserved parser twin", vec!["(def xa-std-parse-lisp-try (s) nil)", "(def main () 42)"], "Reserved internal name: xa-std-parse-lisp-try", true),
                        || al_or(
                            xal_st_xif_build(comp, "reserved parser twin via data", vec![
                                "(data Fake (xa-std-parse-lisp-try (x any)))",
                                "(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))"
                            ], "Reserved internal name: xa-std-parse-lisp-try", true),
                            || al_or(
                                xal_st_xif_build(comp, "reserved pvec len via data", vec!["(data Fake (xa-pvec-len (x any)))", "(def main () (xa-pvec-len (pvec-empty)))"], "Reserved internal name: xa-pvec-len", true),
                                || al_or(
                                    xal_st_xif_build(comp, "reserved pvec pred via struct", vec!["(struct xa-pvec-ok (v i64))", "(def main () (xa-pvec-ok-p (pvec-empty)))"], "Reserved internal name: xa-pvec-ok-p", true),
                                    || al_or(
                                        xal_st_xif_build(comp, "reserved pvec acc via struct", vec!["(struct xa-pvec (len i64) (ref i64))", "(def main () (xa-pvec-len (pvec-empty)))"], "Reserved internal name: xa-pvec-len", true),
                                        || al_or(
                                            xal_st_xif_build(comp, "reserved parser acc via struct", vec!["(struct xa-std-parse-lisp (try i64))", "(def main () (xa-std-parse-lisp-try \"(+ 1 2)\"))"], "Reserved internal name: xa-std-parse-lisp-try", true),
                                            || al_or(
                                                xal_st_xif_build(comp, "reserved pvec len via defmacro", vec!["(defmacro xa-pvec-len (x) 999)", "(def main () (xa-pvec-len (pvec-empty)))"], "reserved name", true),
                                                || al_or(
                                                    xal_st_xif_build(comp, "cross-unit macro with mixed-case head", vec!["(DeFmAcRo inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"], "42", None),
                                                    || al_or(
                                                        xal_st_xif_build(comp, "cross-unit macro with escaped head", vec!["(|def\\macro| inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"], "42", None),
                                                        || al_or(
                                                            xal_st_xif_build(comp, "module field and macro prelude", vec![
                                                                "(type Real f64)",
                                                                "(module gm (export Wrap make-wrap wrap-x) (struct Wrap (x Real)))",
                                                                "(defmacro real-value () 3.5) (def main () (gm/wrap-x (gm/make-wrap (real-value))))"
                                                            ], "3.5", None),
                                                            || al_or(
                                                                xal_st_xif_build(comp, "module field with outer type and sibling import", vec![
                                                                    "(type Real f64)",
                                                                    "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x Real)) (def call-a () (wrap-real)))",
                                                                    "(def main () (list (b/wrap-x (b/make-wrap 2.5)) (b/call-a)))"
                                                                ], "(2.5 99)", None),
                                                                || al_or(
                                                                    xal_st_xif_build(comp, "genuine 2-field module import collision still rejected", vec![
                                                                        "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x real)) (def call-a () (wrap-real)))",
                                                                        "(def main () (list (b/wrap-x (b/make-wrap 2.5 1)) (b/call-a)))"
                                                                    ], "conflicts with local definition in b", true),
                                                                    || al_or(
                                                                        xal_st_xif_build(comp, "cross-unit effect-poly direct effectful fn arg", vec![
                                                                            "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                            "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                            "(def main () -> i64 !io (mh/apply1 mio/bump-io 41))"
                                                                        ], "42", None),
                                                                        || al_or(
                                                                            xal_st_xif_build(comp, "cross-unit effect-poly missing caller cap rejected", vec![
                                                                                "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                                "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                                "(def main () -> i64 (mh/apply1 mio/bump-io 41))"
                                                                            ], "requires !io", true),
                                                                            || al_or(
                                                                                xal_st_xif_build(comp, "untyped cross-unit multiple values", vec![
                                                                                    "(def two () (values 1 2)) (def three (x) (if (> x 0) (values x (+ x 1) (+ x 2)) (values 0 0 0)))\n         (def spin-a (n) (if (= n 0) 'done (spin-b (- n 1))))",
                                                                                    "(def fwd () (two)) (def spin-b (n) (spin-a n))",
                                                                                    "(def main () (list (bind (x y) (two) (list x y)) (bind (x y) (fwd) (list x y)) (bind (a b c) (three 5) (list a b c))\n           (spin-a 1000000)))"
                                                                                ], "((1 2) (1 2) (5 6 7) done)", None),
                                                                                || al_or(
                                                                                    xal_st_xif_build(comp, "cross-unit &rest packing (bare and typed, direct and apply)", vec![
                                                                                        "(def g (a &rest xs) (list a xs))\n         (def u1-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))",
                                                                                        "(def fwd (q) (g q 20 30))",
                                                                                        "(def main () (list (g 10 20) (u1-sum 10 1 2 3) (fwd 10) (apply g 10 (list 1 2)) (g 10)))"
                                                                                    ], "((10 (20)) 13 (10 (20 30)) (10 (1 2)) (10 nil))", None),
                                                                                    || al_or(
                                                                                        xal_st_xif_build(comp, "private defmacro with cross-unit module import", vec![
                                                                                            "(module m1 (export f) (def f () -> i64 42))",
                                                                                            "(module m2 (export g) (import m1 :as m1) (defmacro id (x) x) (def g () -> i64 (id (m1/f))))",
                                                                                            "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                        ], "42", None),
                                                                                        || al_or(
                                                                                            xal_st_xif_build(comp, "private defmacro with unqualified cross-unit import", vec![
                                                                                                "(module m1 (export f) (def f () -> i64 40))",
                                                                                                "(module m2 (export g) (import m1) (defmacro add2 (x) `(+ ,x 2)) (def g () -> i64 (add2 (f))))",
                                                                                                "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                            ], "42", None),
                                                                                            || al_or(
                                                                                                xal_st_xif_build(comp, "private defmacro calling imported sibling pure helper", vec![
                                                                                                    "(module mh (export mk) (def- bump ((n i64)) -> i64 (+ n 2)) (def mk ((n i64)) -> i64 (bump n)))",
                                                                                                    "(module m2 (export g) (import mh :as h) (def- w ((n i64)) -> i64 (h/mk n)) (defmacro gen () (w 40)) (def g () -> i64 (gen)))",
                                                                                                    "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                                ], "42", None),
                                                                                                || xal_st_xif_build(comp, "chained private-macro helper called by needed sibling private macro", vec![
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
}

/// Wave-T9C across real units: a unit declaring `(trait ...)` and `(impl ...)` publishes `__xa_trait_meta` and
/// `__xa_impl_meta` in its XIF1 interface, so a sibling that declares neither resolves trait-method calls and
/// constrained generics against it and links and runs; whole-program impl coherence rejects one `(trait, type)` or
/// one `(trait, constructor)` blanket impl provided by two units, while two types stay legal.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_t9c_cross_unit(comp: String) -> Val {
    let trait_u = "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n";
    let impl_i64 = "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n";
    let bimpl_l = "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (- (len x) (len y))))\n";
    let impl_str = "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n";
    al_or(
        xal_st_xif_build(comp, "cross-unit trait call and constrained generic", vec![
            concat(trait_u, impl_i64),
            concat("(def (mx (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n", "(def main () -> (list i64) (list (cmp 9 2) (mx 3 8)))\n")
        ], "(7 8)", None),
        || al_or(
            xal_st_xif_build(comp, "cross-unit effect-polymorphic constrained generic", vec![
                concat(trait_u, impl_i64),
                concat("(def (mx (a Ord) !e) ((x a) (y a)) -> a !e (if (> (cmp x y) 0) x y))\n", "(def main () -> i64 (mx 7 3))\n")
            ], "7", None),
            || al_or(
                xal_st_xif_build(comp, "one trait implemented for two types across units", vec![
                    trait_u,
                    impl_i64,
                    impl_str,
                    "(def main () -> (list i64) (list (cmp 9 2) (cmp \"abc\" \"d\")))\n"
                ], "(7 2)", None),
                || al_or(
                    xal_st_xif_build(comp, "duplicate cross-unit impl rejected", vec![
                        trait_u,
                        "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 111))\n",
                        "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 999))\n",
                        "(def main () -> i64 (cmp 1 2))\n"
                    ], "duplicate impl of trait", true),
                    || xal_st_xif_build(comp, "duplicate cross-unit blanket impl rejected", vec![
                        concat(trait_u, impl_i64, bimpl_l, "(def h1 () -> i64 (cmp (list 1) (list 2)))\n"),
                        concat(bimpl_l, "(def main () -> i64 (+ (h1) (cmp (list 3) (list 4))))\n")
                    ], "duplicate impl of trait", true)
                )
            )
        )
    )
}

/// Whole-program ADT tag bases across units on x86-64 AIR and aarch64-linux (run under `qemu`, built only when ""):
/// taa/tguh share hash slot 23117, tab/tgui slot 23118 and tac slot 23119, so later units' isolated bases are pinned to
/// the whole-program ones and sibling metas must carry the pinned bases when a pinned unit is refined or compiled.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_adt_bases(comp: String, qemu: String) -> Val {
    let tgts = vec!["x86_64-linux", "aarch64-linux"];
    al_or(
        xal_st_xif_build_on(comp, "whole-program ADT tag bases across colliding units", vec![
            "(data Taa (A1) (A2 (x i64)))",
            "(data Tguh (G1) (G2 (y i64))) (def mk-g2 (n) (G2 n)) (def tg (v) (match v ((G1) 'g1) ((G2 y) (list 'g2 y)) (_ 'other)))",
            "(def ta (v) (match v ((A1) 'a1) ((A2 x) (list 'a2 x)) (_ 'other))) (data Tab (B1) (B2 (z i64)))",
            "(def main () (list (A2 1) (mk-g2 2) (B2 3) (ta (mk-g2 4)) (tg (A2 5)) (tg (B2 6)) (taa-p (mk-g2 7)) (tab-p (B2 8))))"
        ], "(#(1480489 1) #(1480553 2) #(1480617 3) other other other nil t)", None, tgts, qemu),
        || al_or(
            xal_st_xif_build_on(comp, "pinned ADT field naming a sibling isolated at its pinned base", vec![
                "(data Taa (A1) (A2 (x i64)))",
                "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
                "(data Tab (B1) (B2 (z i64)))",
                "(def main () (list (A2 1) (G2 (B2 2)) (B2 3) (tg (G2 (B1))) (tg (B2 4)) (taa-p (G1)) (tguh-p (B1)) (tab-p (G2 (B1)))\n             (match (G2 (B2 5)) ((G2 (B2 z)) z) (_ 0))))"
            ], "(#(1480489 1) #(1480553 #(1480617 2)) #(1480617 3) (g2 t) other nil nil nil 5)", None, tgts, qemu),
            || al_or(
                xal_st_xif_build_on(comp, "pinned ADT field naming a generic sibling", vec![
                    "(data Taa (A1) (A2 (x i64)))",
                    "(data Tguh (G1) (G2 (b (Tab i64)))) (def tg ((v Tguh)) (match v ((G1) 'g1) ((G2 (B2 z)) (list 'g2 z)) ((G2 b) (list 'g2b (tab-p b)))))",
                    "(data (Tab a) (B1) (B2 (z a)))",
                    "(def main () (list (G2 (B2 2)) (B2 3) (tg (G2 (B2 4))) (tg (G2 (B1))) (tg (G1)) (tab-p (G1)) (tguh-p (B1)) (taa-p (G1))))"
                ], "(#(1480553 #(1480617 2)) #(1480617 3) (g2 4) (g2b t) g1 nil nil nil)", None, tgts, qemu),
                || al_or(
                    xal_st_xif_build_on(comp, "pinned ADT fields naming two siblings isolated at one base", vec![
                        "(data Taa (A1) (A2 (x i64)))",
                        "(data Tguh (G1) (G2 (y i64)))",
                        "(data Tab (B1 (a Taa) (g Tguh)) (B2)) (def tb (v) (match v ((B1 a g) (list (taa-p a) (tguh-p g) (tguh-p a))) ((B2) 'b2) (_ 'other)))",
                        "(def main () (list (A2 1) (G2 2) (B1 (A1) (G2 3)) (tb (B1 (A2 4) (G1))) (tb (G2 5)) (tb (B2)) (taa-p (G1)) (tguh-p (A1))\n             (match (B1 (A2 6) (G2 7)) ((B1 (A2 x) (G2 y)) (list x y)) (_ 0))))"
                    ], "(#(1480489 1) #(1480553 2) #(1480616 #(1480488) #(1480553 3)) (t t nil) other b2 nil nil (6 7))", None, tgts, qemu),
                    || xal_st_xif_build_on(comp, "mutual and chained colliding ADTs across units", vec![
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
}

/// Reject -0 on unsigned CLI flags (--workers, --bss-size) and fail closed without blocking on FIFO/ELOOP/dir manifests and sources.
// local
// !caps: (!fs !exec !try)
fn xal_st_hostile_cli_io() -> Option<String> {
    let ew0 = xal_err_of(xal_parse_cli(vec!["--workers", "-0"], xal_default_cli_opts()));
    let eb0 = xal_err_of(xal_parse_cli(vec!["--bss-size", "-0"], xal_default_cli_opts()));
    if (ew0.is_none() || eb0.is_none()) {
        "CLI accepted -0 for --workers or --bss-size"
    } else {
        let (td, terr) = xal_mktemp_dir("xa_hostile_io");
        if al_truthy(&(terr)) {
            terr
        } else {
            let fifo = xal_path_join(td, "p.fifo");
            let eloop = xal_path_join(td, "loop");
            let subd = xal_path_join(td, "subd");
            let man_f = xal_path_join(td, "fifo_entry.manifest");
            let man_d = xal_path_join(td, "dir_entry.manifest");
            let _mk = sys_exec(vec!["mkfifo", fifo], "");
            let _ln = sys_exec(vec!["ln", "-s", eloop, eloop], "");
            let _md = sys_mkdir(subd);
            let _wf = bytes_write_file(concat(fifo, "\n"), man_f, 384);
            let _wd = bytes_write_file(concat(subd, "\n"), man_d, 384);
            let r_fifo_in = xal_read_input(fifo);
            let r_fifo_reg = xal_read_regular(fifo);
            let r_eloop_in = xal_read_input(eloop);
            let e_mf = xal_err_of(xal_read_manifest(fifo));
            let e_me = xal_err_of(xal_read_manifest(eloop));
            let e_md = xal_err_of(xal_read_manifest(subd));
            let e_ef = xal_err_of(xal_read_manifest(man_f));
            let e_ed = xal_err_of(xal_read_manifest(man_d));
            xal_rm_temp_dir(td);
            if (r_fifo_in.is_none() &&
                r_fifo_reg.is_none() &&
                r_eloop_in.is_none() &&
                al_truthy(&(e_mf)) &&
                al_truthy(&(e_me)) &&
                al_truthy(&(e_md)) &&
                al_truthy(&(e_ef)) &&
                al_truthy(&(e_ed))) {
                None
            } else {
                "FIFO/ELOOP/dir hostile manifest or source read unexpectedly succeeded"
            }
        }
    }
}

/// Reject malformed/wraparound XAO1 directives, invalid XAO7 headers, malformed XIF1 meta/sig/trigger lines, and non-converging refinement.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_r16_malformed() -> Val {
    let e1 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -1 foo\nEND\n"));
    let e2 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 4294967296 foo\nEND\n"));
    let e3 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -4294967296 foo\nEND\n"));
    let e4 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 2 foo\nEND\n"));
    let e5 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_REL64 4294967296 foo\nEND\n"));
    let e6 = xal_err_of(xal_parse_xao1("XAO1 o1_\nXAO1 o2_\nEND\n"));
    let e7 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\nTEXT_REL_A64_ABS64 1 foo\nEND\n"));
    let e8 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 32\nCDATA_HEX 0000000000000000000000000000000000000000000000000000000000000000\nEXPORT f @cdata+0 @cdata+16 -1\nEND\n"));
    let e9 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 0100009021000091\nTEXT_REL_A64_ADR21 4 foo\nEND\n"));
    let ex1 = xal_err_of(xal_decode_xao2_safe(concat("XAO7", xal_zeros(88))));
    let ex2 = xal_err_of(xal_decode_xao2_safe(bytes_concat(vec!["XAO7", bytes_u32(32), bytes_u32(3), xal_zeros(80), "o1_"])));
    let ex3 = xal_err_of(xal_decode_xao2_safe(bytes_concat(vec!["XAO7", bytes_u32(16), bytes_u32(3), bytes_u32(0), bytes_u32(5), xal_zeros(72), "o1_12345"])));
    let ei1 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_struct_meta)\n"));
    let ei2 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_meta)\n"));
    let ei3 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_mod_meta \"m\" (123) () () ())\n"));
    let ei4 = xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x . y) nil)\n"));
    let ei5 = xal_err_of(xal_xif_parse("XIF1\nS f 99 (def f (x) nil)\n"));
    let ei6 = xal_err_of(xal_xif_parse("XIF1\nT a\nT b\n"));
    let ei7 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\")\n"));
    let ei8 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\" 1001)\n"));
    let ei9 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"\" 1000)\n"));
    let efp = xal_err_of(
        xal_xif_refine_fp(
            4,
            4,
            HashMap::new(),
            HashMap::new(),
            vec![],
            None,
            None,
            None,
            None,
            None,
            "",
            "",
            "",
            "",
            None,
            HashMap::new(),
            1
        )
    );
    if (al_truthy(&(e1)) &&
        al_truthy(&(e2)) &&
        al_truthy(&(e3)) &&
        al_truthy(&(e4)) &&
        al_truthy(&(e5)) &&
        al_truthy(&(e6)) &&
        al_truthy(&(e7)) &&
        al_truthy(&(e8)) &&
        al_truthy(&(e9)) &&
        al_truthy(&(ex1)) &&
        al_truthy(&(ex2)) &&
        al_truthy(&(ex3)) &&
        al_truthy(&(ei1)) &&
        al_truthy(&(ei2)) &&
        al_truthy(&(ei3)) &&
        al_truthy(&(ei4)) &&
        al_truthy(&(ei5)) &&
        al_truthy(&(ei6)) &&
        al_truthy(&(ei7)) &&
        al_truthy(&(ei8)) &&
        al_truthy(&(ei9)) &&
        al_truthy(&(efp)) &&
        (string_find(efp, "did not converge", 0) >= 0)) {
        xal_st_hostile_cli_io()
    } else {
        "malformed XAO1/XAO7/XIF1/refine-cap check unexpectedly succeeded"
    }
}

/// Build the `m0..m<hops-1>` module-alias chain units followed by `mw` (`(struct W (x T<hops-1>))`) and `main-src`.
pub fn xal_st_r18_alias_chain_loop(i: i64, hops: i64, main_src: String, acc: XalStrlist) -> XalStrlist {
    if (i >= hops) {
        let last_i = (al_wrap((hops - 1))).to_string();
        let mw = bytes_concat(vec!["(module mw (export W make-w w-x w-p) (import m", last_i, ") (struct W (x T", last_i, ")))"]);
        reverse(cons(main_src, cons(mw, acc)))
    } else {
        let si = i.to_string();
        let u = if (i == 0) {
            "(module m0 (export T0) (type T0 f64))"
        } else {
            {
                let sp = (al_wrap((i - 1))).to_string();
                bytes_concat(vec!["(module m", si, " (export T", si, ") (import m", sp, ") (type T", si, " T", sp, "))"])
            }
        };
        xal_st_r18_alias_chain_loop(al_wrap((i + 1)), hops, main_src, cons(u, acc))
    }
}

/// Construct a multi-unit manifest with a `hops`-long cross-unit module alias chain feeding `(struct W (x T<hops-1>))`.
pub fn xal_st_r18_alias_chain(hops: i64, main_src: String) -> XalStrlist {
    xal_st_r18_alias_chain_loop(0, hops, main_src, None)
}

/// Round-16/18 cross-unit XAO/XIF1 self-tests on x86-64 AIR and aarch64-linux: cross-unit module imports (diamond, cyclic,
/// 3/9/12-hop alias chains, ADT match, defmacro), duplicate module rejection, module privacy + opaque types + colliding
/// private ADT tag-base allocation, and concrete effect-annotated fn params + funcall/apply eta-wrapping.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_r16_xao_checks(comp: String, qemu: String) -> Val {
    let tgts = vec!["x86_64-linux", "aarch64-linux"];
    let priv_u0 = "(module m0 (export leak leak2) (data Secret S1 S2) (def leak () -> any (S2)) (def leak2 () -> any (S1))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))";
    let priv_u0_ar = "(module m0 (export leak leak2) (data Secret (S1 (a i64) (b i64)) (S2 (c i64))) (def leak () -> any (S2 99)) (def leak2 () -> any (S1 1 2))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))";
    let nire_u1 = "(data Nire Red Green)";
    let cls_u2 = "(def classify (c) (match c (Red 'red) (Green 'green) (_ 'other))) (def main () (list (classify (get-leak)) (classify (get-leak2)) (green-p (get-leak)) (nire-p (get-leak))))";
    al_or(
        xal_st_r16_malformed(),
        || al_or(
            xal_st_xif_build_on(comp, "r16 diamond cross-unit module import + raw-f64 struct", vec![
                "(module base (export Real Pt make-pt pt-x pt-y pt-p) (type Real f64) (struct Pt (x Real) (y Real)))",
                "(module left (export add-x) (import base) (def add-x ((p Pt) (dx Real)) -> Real (f64+ (pt-x p) dx)))",
                "(module right (export add-y) (import base) (def add-y ((p Pt) (dy Real)) -> Real (f64+ (pt-y p) dy)))",
                "(import base) (import left) (import right)\n           (def main () (let ((p (make-pt 1.5 2.5)) (fake (vec '__struct_base/pt 1.5 2.5)))\n             (list (pt-p p) (pt-p fake) (add-x p 10.0) (add-y p 20.0) (match p ((Pt a b) (f64+ a b)) (_ -1.0)))))"
            ], "(t nil 11.5 22.5 4.0)", None, tgts, qemu),
            || al_or(
                xal_st_xif_build_on(comp, "r16 cyclic cross-unit module imports", vec![
                    "(module m0 (export even-p) (import m1) (def even-p ((n i64)) -> bool (if (= n 0) t (odd-p (- n 1)))))",
                    "(module m1 (export odd-p) (import m0) (def odd-p ((n i64)) -> bool (if (= n 0) nil (even-p (- n 1)))))",
                    "(import m0) (def main () (list (even-p 10) (even-p 11)))"
                ], "(t nil)", None, tgts, qemu),
                || al_or(
                    xal_st_xif_build_on(comp, "r16 3-hop module alias chain + 1-field raw-f64 struct", vec![
                        "(module u0 (export Real) (type Real f64))",
                        "(module m1 (export MyR) (import u0) (type MyR Real))",
                        "(module m2 (export Wrap make-wrap wrap-x wrap-p) (import m1) (struct Wrap (x MyR)))",
                        "(import m2) (def main () (let ((w (make-wrap 3.5)) (fake (vec '__struct_m2/wrap 3.5))) (list (wrap-p w) (wrap-p fake) (wrap-x w))))"
                    ], "(t nil 3.5)", None, tgts, qemu),
                    || al_or(
                        xal_st_xif_build_on(comp, "r18 9-hop module alias chain + 1-field raw-f64 struct", xal_st_r18_alias_chain(9, "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"), "(t nil 3.5)", None, tgts, qemu),
                        || al_or(
                            xal_st_xif_build_on(comp, "r18 9-hop module alias chain rejects wrong 2-arg ctor call", xal_st_r18_alias_chain(9, "(import mw) (def main () (make-w 3.5 9.25))"), "expects 1", true, tgts, qemu),
                            || al_or(
                                xal_st_xif_build_on(comp, "r18 9-hop module alias chain rejects wrong 2-field struct pattern", xal_st_r18_alias_chain(9, "(import mw) (def main () (match (make-w 3.5) ((W a b) (list a b)) (_ nil)))"), "match: wrong arity for struct", true, tgts, qemu),
                                || al_or(
                                    xal_st_xif_build_on(comp, "r18 12-hop module alias chain + 1-field raw-f64 struct", xal_st_r18_alias_chain(12, "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"), "(t nil 3.5)", None, tgts, qemu),
                                    || al_or(
                                        xal_st_xif_build_on(comp, "r16 cross-unit imported ADT + defmacro", vec![
                                            "(module m0 (export Color Red Green Blue add2) (data Color Red Green Blue) (defmacro add2 (x) `(+ ,x 2)))",
                                            "(import m0 :as c) (def main () (list (c/add2 40) (match (c/Red) (c/Red 1) (c/Green 2) (c/Blue 3))))"
                                        ], "(42 1)", None, tgts, qemu),
                                        || al_or(
                                            xal_st_xif_build_on(comp, "r16 duplicate module across units rejected", vec![
                                                "(module m (export f) (def f () 1))",
                                                "(module m (export g) (def g () 2))",
                                                "(def main () (+ (m/f) (m/g)))"
                                            ], "duplicate module m", true, tgts, qemu),
                                            || al_or(
                                                xal_st_xif_build_on(comp, "r16 module private struct ctor/accessor blocked", vec![
                                                    "(module m0 (export pub-fn) (struct Secret (x i64)) (def pub-fn () (secret-x (make-secret 42))))",
                                                    "(def main () (m0/secret-x (m0/make-secret 99)))"
                                                ], "Unbound variable", true, tgts, qemu),
                                                || al_or(
                                                    xal_st_xif_build_on(comp, "r16 module private opaque struct pass-through ok", vec![
                                                        "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                        "(import m0) (def main () (read-op (mk-op 42)))"
                                                    ], "42", None, tgts, qemu),
                                                    || al_or(
                                                        xal_st_xif_build_on(comp, "r16 module private opaque struct external match blocked", vec![
                                                            "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                            "(def main () (match (m0/mk-op 42) ((m0/Secret x) x) (_ -1)))"
                                                        ], "unknown pattern head", true, tgts, qemu),
                                                        || al_or(
                                                            xal_st_xif_build_on(comp, "r18 colliding private module ADT vs public ADT (private first, hash 46197)", vec![priv_u0, nire_u1, cls_u2], "(other other nil nil)", None, tgts, qemu),
                                                            || al_or(
                                                                xal_st_xif_build_on(comp, "r18 colliding private module ADT vs public ADT (public first, private pinned)", vec![nire_u1, priv_u0, cls_u2], "(other other nil nil)", None, tgts, qemu),
                                                                || al_or(
                                                                    xal_st_xif_build_on(comp, "r18 colliding private module ADT vs public ADT (differing variant arities)", vec![priv_u0_ar, nire_u1, cls_u2], "(other other nil nil)", None, tgts, qemu),
                                                                    || xal_st_xif_build_on(comp, "r16 concrete effect fn param + alias + funcall/apply", vec![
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
}

/// Exercise real linker argv and require a fresh compile or cache hit in exactly the requested verification mode.
// local
// !caps: !exec
fn xal_st_verify_ir_modes(argv: XalStrlist, modes: Vec<bool>, misses: Vec<i64>) -> Option<String> {
    if modes.is_none() {
        None
    } else {
        let verified = head(modes);
        let r = sys_exec((if al_truthy(&(verified)) { append(argv, vec!["--verify-ir"]) } else { argv }), "");
        let want = concat("\"user_misses\": ", head(misses).to_string(), ",");
        if ((head(r) == 0) && (string_find(head(tail(r)), want, 0) >= 0)) {
            xal_st_verify_ir_modes(argv, tail(modes), tail(misses))
        } else {
            concat("XAO --verify-ir cache mode=", verified.to_string(), ": expected ", want, "\n", head(tail(r)), nth(2, r))
        }
    }
}

/// Check cold and warm cache isolation, including a first-class function from another unit, on both ISAs.
// local
// !caps: (!io !fs !exec !try)
fn xal_st_verify_ir(comp: String) -> Option<String> {
    let (td, err) = xal_mktemp_dir("xa_verify_ir");
    if al_truthy(&(err)) {
        err
    } else {
        let man = xal_path_join(td, "test.manifest");
        let paths = xal_st_xif_write_units(td, vec![
            concat("(def bump ((x i64)) -> i64 (+ x 1)) (def through (f) f)", "(def read-len ((v (&vec i64))) -> i64 !io (print (len v)) (len v))"),
            concat("(def main () (let ((f (through bump))) (funcall f 41)))", "(def borrow-demo () -> i64 !io (let (((v (!vec i64)) (vec 1 2 3))) (read-len v)))")
        ], 0, None);
        let _w = bytes_write_file(bytes_concat(paths), man, 384);
        let argv = vec![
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
        ];
        let modes = vec![None, true, true, None];
        let misses = vec![2, 2, 0, 0];
        let problem = al_or(
            xal_st_verify_ir_modes(argv, modes, misses),
            || xal_st_verify_ir_modes(append(argv, vec!["--target", "aarch64-linux"]), modes, misses)
        );
        xal_rm_temp_dir(td);
        problem
    }
}

/// Run reader parity, XAO1 escaping, cache/alias security, AArch64, and end-to-end ELF64 linker self-tests.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_run_self_test_all(comp: String) -> Val {
    let rerr = al_or(
        xal_st_reader_parity(),
        || al_or(
            xal_st_name_escape(),
            || al_or(
                xal_st_cache_checks(),
                || al_or(
                    xal_st_a64_tests(),
                    || al_or(
                        xal_st_dbg_parity(),
                        || al_or(xal_st_cgroup_workers(), || al_or(xal_st_comp_err_order(), || xal_st_cli_hardening()))
                    )
                )
            )
        )
    );
    if xal_rc_corpus_path().is_none() {
        print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)");
    }
    print(concat((if rerr.is_none() { "[PASS] " } else { "[FAIL] " }), "linker reader parity (|...| strings comments vs compiler reader) + XAO1 name escaping + cache identity/reaping + AArch64 XAO7/BTBL/relocs/veneers", (if rerr.is_none() { "" } else { concat(": ", rerr) })));
    let ierr = (if al_truthy(&(rerr)) { rerr } else { (if ((!(comp == "")) && xal_stat_quiet(comp).is_none()) { concat("Compiler not found: ", comp) } else { (if ((!(comp == "")) || al_truthy(&(xal_stat_quiet("build/alien-compiler")))) { {
        let c = (if (comp == "") { "build/alien-compiler" } else { comp });
        let err = al_or(xal_st_verify_ir(c), || al_or(xal_st_xif_resolution(c), || xal_st_xif_t9c_cross_unit(c)));
        if al_truthy(&(err)) {
            err
        } else {
            let _p_2 = print("[PASS] Verified XAO cache isolation (both targets); XIF field resolution, aliases, names, cross-unit values and traits (x86-64 AIR)");
            let qemu = xal_st_find_qemu();
            let aerr = xal_st_xif_adt_bases(c, qemu);
            if al_truthy(&(aerr)) {
                aerr
            } else {
                let _p2 = if (qemu == "") {
                    {
                        print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR run, aarch64-linux built)");
                        print("[SKIP] XIF whole-program ADT tag bases (aarch64-linux run): qemu-aarch64 not found")
                    }
                } else {
                    print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR + aarch64-linux)")
                };
                let r16err = al_or(
                    xal_st_r16_xao_checks(c, qemu),
                    || al_or(xal_st_xif_t14_cross_unit(c, qemu), || xal_st_t18c_xif(c))
                );
                if al_truthy(&(r16err)) {
                    r16err
                } else if (qemu == "") {
                    print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR run, aarch64-linux built)");
                    print("[SKIP] XIF/XAO cross-unit imports/privacy/effects/T14 templates (aarch64-linux run): qemu-aarch64 not found");
                    None
                } else {
                    print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR + aarch64-linux)");
                    None
                }
            }
        }
    } } else { {
        print("[SKIP] XIF integration: build/alien-compiler not found; pass --compiler");
        None
    } }) }) });
    if al_truthy(&(ierr)) {
        (None, ierr)
    } else {
        xal_run_self_test()
    }
}

