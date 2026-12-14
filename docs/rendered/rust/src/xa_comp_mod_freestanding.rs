// [Alien pure view (rust) | 195 fns, 0 structs | 8 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return true when `av` names a freestanding target (`--target x86-64-none` / `aarch64-none` or alias).
pub fn xa_fs_argv_freestanding_p(av: Val) -> Val {
    if av.is_none() {
        None
    } else if ((head(av) == "--target") && pairp(tail(av))) {
        let td = xa_tgt_lookup(head(tail(av)));
        if (pairp(td) && al_truthy(&(xa_tgt_freestanding_p(td)))) {
            true
        } else {
            xa_fs_argv_freestanding_p(tail(tail(av)))
        }
    } else {
        xa_fs_argv_freestanding_p(tail(av))
    }
}

/// True when string `s` starts with prefix `pfx`.
// local
fn xa_fs_pfx_p(s: Val, pfx: Val) -> Val {
    let n = pfx.len();
    (
        (s.len() >= n) &&
        ((&s[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
    )
}

/// True when string `s` ends with suffix `sfx`.
// local
fn xa_fs_sfx_p(s: Val, sfx: Val) -> Val {
    let n = s.len();
    let m = sfx.len();
    (
        (n >= m) &&
        ((&s[al_wrap((n - m))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == sfx)
    )
}

/// Split non-empty string `s` by ASCII byte `sep`, rejecting empty segments unless `allow-empty` is true.
// local
fn xa_fs_split_byte_loop(s: Val, i: Val, start: Val, n: Val, sep: Val, allow_empty: Val, acc: Val) -> Val {
    if (i >= n) {
        let part = (&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((!al_truthy(&(allow_empty))) && (part.len() == 0)) {
            None
        } else {
            reverse(cons(part, acc))
        }
    } else if (al_at(s, i) == sep) {
        let part = (&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((!al_truthy(&(allow_empty))) && (part.len() == 0)) {
            None
        } else {
            xa_fs_split_byte_loop(s, al_wrap((i + 1)), al_wrap((i + 1)), n, sep, allow_empty, cons(part, acc))
        }
    } else {
        xa_fs_split_byte_loop(s, al_wrap((i + 1)), start, n, sep, allow_empty, acc)
    }
}

/// Split string `s` on byte `sep`, returning a list of segments or `nil` on invalid empty segment.
// local
fn xa_fs_split_byte(s: Val, sep: Val, allow_empty: Val) -> Val {
    if (s.len() == 0) {
        if al_truthy(&(allow_empty)) {
            None
        } else {
            None
        }
    } else {
        xa_fs_split_byte_loop(s, 0, 0, s.len(), sep, allow_empty, None)
    }
}

/// Join list of strings `xs` with separator `sep` using tail-recursive accumulation.
// local
fn xa_fs_join(xs: Val, sep: Val, acc: Val) -> Val {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_fs_join(tail(xs), sep, (if acc.is_none() { cons(head(xs), acc) } else { cons(head(xs), cons(sep, acc)) }))
    }
}

/// Parse unsigned arbitrary-precision decimal integer from `s[i..n)`, returning nil on bad byte.
// local
fn xa_fs_parse_dec(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xa_fs_parse_dec(s, al_wrap((i + 1)), n, ((acc * 10) + al_wrap((c - 48))))
        } else {
            None
        }
    }
}

/// Parse unsigned arbitrary-precision hex integer from `s[i..n)`, returning nil on bad byte.
// local
fn xa_fs_parse_hex(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        let d = (if ((c >= 48) && (c <= 57)) { al_wrap((c - 48)) } else { (if ((c >= 65) && (c <= 70)) { al_wrap((c - 55)) } else { (if ((c >= 97) && (c <= 102)) { al_wrap((c - 87)) } else { -1 }) }) });
        if (d < 0) {
            None
        } else {
            xa_fs_parse_hex(s, al_wrap((i + 1)), n, ((acc * 16) + d))
        }
    }
}

/// Parse decimal or `0x`/`0X` hex unsigned 64-bit integer from `raw`, failing closed with `flag` context.
// local
fn xa_fs_parse_u64(raw: Val, flag: Val) -> Val {
    let n = (if stringp(raw) { raw.len() } else { 0 });
    let v = (if (n == 0) { None } else { (if ((n > 2) && (al_at(raw, 0) == 48) && ((al_at(raw, 1) == 120) || (al_at(raw, 1) == 88))) { xa_fs_parse_hex(raw, 2, n, 0) } else { xa_fs_parse_dec(raw, 0, n, 0) }) });
    if (v.is_none() || (v < 0) || (v > 18446744073709551615i128)) {
        panic!("{}", concat("freestanding: invalid u64 value for ", concat(flag, concat(": ", raw.to_string()))));
    } else {
        v
    }
}

/// True when every byte of `s` satisfies ASCII class `kind`: `'sym` `[A-Za-z0-9_.-]`, `'cident` `[A-Za-z0-9_]`, `'sec` `[.A-Za-z0-9_-]`.
// local
fn xa_fs_chars_ok_loop(s: Val, i: Val, n: Val, kind: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        let alnum = (((c >= 48) && (c <= 57)) || (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122))));
        let ok = (if al_eq(kind, sym("cident")) { (if al_truthy(&(alnum)) { alnum } else { (c == 95) }) } else { (if al_eq(kind, sym("sym")) { (if al_truthy(&(alnum)) { alnum } else { ((c == 95) || ((c == 46) || (c == 45))) }) } else { (if al_truthy(&(alnum)) { alnum } else { ((c == 95) || ((c == 46) || (c == 45))) }) }) });
        if al_truthy(&(ok)) {
            xa_fs_chars_ok_loop(s, al_wrap((i + 1)), n, kind)
        } else {
            None
        }
    }
}

/// True when byte `c` is an ASCII letter `[A-Za-z]`.
// local
fn xa_fs_alpha_p(c: Val) -> Val {
    (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
}

/// Store a single-valued CLI option in `opts`, rejecting missing values or duplicate specifications.
// local
fn xa_fs_put_once(opts: Val, key: Val, rest: Val, flag: Val) -> Val {
    if rest.is_none() {
        panic!("{}", concat("freestanding: missing value for ", flag));
    } else if opts.contains_key(key) {
        panic!("{}", concat("freestanding: duplicate option ", flag));
    } else {
        map_put(opts, key, head(rest))
    }
}

/// Parse freestanding CLI argv against the strict Section 2.2 positive option allowlist.
// local
fn xa_fs_parse_cli(av: Val, opts: Val) -> Val {
    if av.is_none() {
        opts
    } else {
        let a = head(av);
        let rest = tail(av);
        if (a == "--target") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "target", rest, a))
        } else if (a == "--alien-s") {
            xa_fs_parse_cli(rest, map_put(opts, "alien-s", true))
        } else if (a == "--file") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "file", rest, a))
        } else if (a == "--quoted-def") {
            if rest.is_none() {
                panic!("{}", "freestanding: missing value for --quoted-def");
            } else {
                let parts = xa_fs_split_byte(head(rest), 44, None);
                if parts.is_none() {
                    panic!("{}", concat("freestanding: invalid --quoted-def value: ", head(rest)));
                } else {
                    xa_fs_parse_cli(tail(rest), map_put(opts, "quoted-defs", xa_append_fast(
                        (if opts.contains_key("quoted-defs") { opts.get("quoted-defs") } else { None }),
                        parts
                    )))
                }
            }
        } else if (a == "-O1") {
            xa_fs_parse_cli(rest, map_put(opts, "o2", None))
        } else if (a == "-O2") {
            xa_fs_parse_cli(rest, map_put(opts, "o2", true))
        } else if (a == "--caps") {
            if (rest.is_none() || (!(head(rest) == "none"))) {
                panic!("{}", concat("freestanding: only --caps none is permitted, got: ", (if rest.is_none() { "<missing>" } else { head(rest) })));
            } else {
                xa_fs_parse_cli(tail(rest), map_put(opts, "caps", "none"))
            }
        } else if (a == "--out-obj") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "out-obj", rest, a))
        } else if (a == "--out-elf") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "out-elf", rest, a))
        } else if (a == "--out-bin") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "out-bin", rest, a))
        } else if (a == "--emit-header") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "emit-header", rest, a))
        } else if (a == "--emit-symmap") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "emit-symmap", rest, a))
        } else if (a == "--emit-mir") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "emit-mir", rest, a))
        } else if (a == "--base-addr") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "base-addr", rest, a))
        } else if (a == "--phys-addr") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "phys-addr", rest, a))
        } else if (a == "--entry") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "entry", rest, a))
        } else if (a == "--section") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "section", rest, a))
        } else if (a == "--sym-prefix") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "sym-prefix", rest, a))
        } else if (a == "--leaf-align") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "leaf-align", rest, a))
        } else if (a == "--trap-mode") {
            xa_fs_parse_cli(tail(rest), xa_fs_put_once(opts, "trap-mode", rest, a))
        } else if (a == "--allow-priv-isa") {
            xa_fs_parse_cli(rest, map_put(opts, "allow-priv-isa", true))
        } else if (a == "--allow-fp-simd") {
            xa_fs_parse_cli(rest, map_put(opts, "allow-fp-simd", true))
        } else if (a == "--verify-ir") {
            xa_fs_parse_cli(rest, map_put(opts, "verify-ir", true))
        } else {
            panic!("{}", concat("freestanding: unsupported option or argument: ", a));
        }
    }
}

/// Validate `--section <name>` against ELF section naming and reserved-section rules.
// local
fn xa_fs_validate_section(sec: Val) -> Val {
    if ((!stringp(sec)) ||
        (sec.len() < 2) ||
        (sec.len() > 64) ||
        (!(al_at(sec, 0) == 46)) ||
        (!(al_truthy(&(xa_fs_chars_ok_loop(sec, 0, sec.len(), sym("sec"))))))) {
        panic!("{}", concat("freestanding: invalid --section name: ", sec.to_string()));
    } else if ((sec == ".data") ||
        (sec == ".bss") ||
        (sec == ".symtab") ||
        (sec == ".strtab") ||
        (sec == ".shstrtab") ||
        (sec == ".note.GNU-stack") ||
        al_truthy(&(xa_fs_pfx_p(sec, ".rela")))) {
        panic!("{}", concat("freestanding: --section collides with reserved ELF section: ", sec));
    } else {
        sec
    }
}

/// Validate optional `--sym-prefix <pfx>` against identifier syntax and reserved runtime/internal prefixes.
// local
fn xa_fs_validate_sym_pfx(pfx: Val) -> Val {
    if (pfx.is_none() || (pfx.len() == 0)) {
        ""
    } else if ((!(al_truthy(&(xa_fs_alpha_p(al_at(pfx, 0)))))) ||
        (!(al_truthy(&(xa_fs_chars_ok_loop(pfx, 0, pfx.len(), sym("cident"))))))) {
        panic!("{}", concat("freestanding: invalid --sym-prefix: ", pfx));
    } else if (al_truthy(&(xa_fs_pfx_p(pfx, "_"))) ||
        al_truthy(&(xa_fs_pfx_p(pfx, "rt_"))) ||
        al_truthy(&(xa_fs_pfx_p(pfx, "xa_"))) ||
        al_truthy(&(xa_fs_pfx_p(pfx, "m4b_"))) ||
        al_truthy(&(xa_fs_pfx_p(pfx, "acr_"))) ||
        al_truthy(&(xa_fs_pfx_p(pfx, "alien_")))) {
        panic!("{}", concat("freestanding: --sym-prefix uses reserved prefix: ", pfx));
    } else {
        pfx
    }
}

/// Validate `--trap-mode <inline|extern|sym:NAME>` and return `(cons mode-kind target-sym)`.
// local
fn xa_fs_validate_trap_mode(raw: Val, has_obj: Val, has_elf: Val, has_bin: Val) -> Val {
    let tm = (if raw.is_none() { "inline" } else { raw });
    if (tm == "inline") {
        cons(sym("inline"), "rt_prim_oob")
    } else if (tm == "extern") {
        if ((!al_truthy(&(has_obj))) || al_truthy(&(has_elf)) || al_truthy(&(has_bin))) {
            panic!("{}", "freestanding: --trap-mode extern is valid only with --out-obj (not --out-elf or --out-bin)");
        } else {
            cons(sym("extern"), "rt_prim_oob")
        }
    } else if al_truthy(&(xa_fs_pfx_p(tm, "sym:"))) {
        let nm = (&tm[4..tm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((!al_truthy(&(has_obj))) || al_truthy(&(has_elf)) || al_truthy(&(has_bin))) {
            panic!("{}", "freestanding: --trap-mode sym:NAME is valid only with --out-obj (not --out-elf or --out-bin)");
        } else if ((nm.len() == 0) ||
            (!(al_truthy(&(xa_fs_alpha_p(al_at(nm, 0)))) || (al_at(nm, 0) == 95))) ||
            (!(al_truthy(&(xa_fs_chars_ok_loop(nm, 0, nm.len(), sym("cident"))))))) {
            panic!("{}", concat("freestanding: invalid --trap-mode symbol name: ", nm));
        } else if (al_truthy(&(xa_fs_pfx_p(nm, "_"))) ||
            (al_truthy(&(xa_fs_pfx_p(nm, "rt_"))) && (!(nm == "rt_prim_oob"))) ||
            al_truthy(&(xa_fs_pfx_p(nm, "xa_"))) ||
            al_truthy(&(xa_fs_pfx_p(nm, "xfn_"))) ||
            al_truthy(&(xa_fs_pfx_p(nm, "xfn:"))) ||
            al_truthy(&(xa_fs_pfx_p(nm, "m4b_"))) ||
            al_truthy(&(xa_fs_pfx_p(nm, "acr_"))) ||
            al_truthy(&(xa_fs_pfx_p(nm, "alien_")))) {
            panic!("{}", concat("freestanding: --trap-mode symbol uses reserved prefix: ", nm));
        } else {
            cons(sym("sym"), nm)
        }
    } else {
        panic!("{}", concat("freestanding: invalid --trap-mode (expected inline, extern, or sym:NAME): ", tm));
    }
}

/// Validate `--leaf-align` (1|4|16|32|64; min 4 on AArch64) and return integer alignment.
// local
fn xa_fs_validate_leaf_align(raw: Val, is_a64: Val) -> Val {
    let n = (if raw.is_none() { 32 } else { xa_fs_parse_u64(raw, "--leaf-align") });
    if (!((n == 1) || (n == 4) || (n == 16) || (n == 32) || (n == 64))) {
        panic!("{}", concat("freestanding: --leaf-align must be 1, 4, 16, 32, or 64, got: ", raw.to_string()));
    } else if (al_truthy(&(is_a64)) && (n == 1)) {
        panic!("{}", "freestanding: --leaf-align 1 is invalid on aarch64-none (minimum 4)");
    } else {
        n
    }
}

/// Collapse `.`, `..`, and empty segments in a slash-split absolute path list.
// local
fn xa_fs_norm_segs(segs: Val, acc: Val) -> Val {
    if segs.is_none() {
        if acc.is_none() {
            "/"
        } else {
            concat("/", xa_fs_join(reverse(acc), "/", None))
        }
    } else {
        let s = head(segs);
        if ((s.len() == 0) || (s == ".")) {
            xa_fs_norm_segs(tail(segs), acc)
        } else if (s == "..") {
            xa_fs_norm_segs(tail(segs), (if acc.is_none() { None } else { tail(acc) }))
        } else {
            xa_fs_norm_segs(tail(segs), cons(s, acc))
        }
    }
}

/// Find the last `/` index in `s`, or `-1` if absent.
// local
fn xa_fs_last_slash(s: Val, i: Val, last: Val) -> Val {
    if (i >= s.len()) {
        last
    } else {
        xa_fs_last_slash(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Try to resolve symlink target of `p` via `sys-readlink` up to `fuel` hops, returning normalized path.
// local
// !caps: (!fs-ro !try)
fn xa_fs_resolve_link(p: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        p
    } else {
        let r = xa_try(
            (|| {
                sys_readlink(p)
            })
        );
        if ((!vecp(r)) || (!(al_eq(r[0], sym("ok")))) || (!stringp(r[1])) || (r[1].len() == 0)) {
            p
        } else {
            let tgt = r[1];
            let abs_2 = if (al_at(tgt, 0) == 47) {
                tgt
            } else {
                {
                    let sl = xa_fs_last_slash(p, 0, -1);
                    concat(if (sl <= 0) {
                        "/"
                    } else {
                        (&p[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    }, concat("/", tgt))
                }
            };
            let norm = xa_fs_norm_segs(xa_fs_split_byte(abs_2, 47, true), None);
            xa_fs_resolve_link(norm, al_wrap((fuel - 1)))
        }
    }
}

/// Normalize a filesystem path against `cwd`, resolving existing file or parent-directory symlinks.
// local
// !caps: (!fs-ro !try)
fn xa_fs_canon_path(p: Val, cwd: Val) -> Val {
    let abs_2 = (if ((p.len() > 0) && (al_at(p, 0) == 47)) { p } else { concat(cwd, concat("/", p)) });
    let norm = xa_fs_norm_segs(xa_fs_split_byte(abs_2, 47, true), None);
    let sl = xa_fs_last_slash(norm, 0, -1);
    let dir = if (sl <= 0) {
        "/"
    } else {
        (&norm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    let base = if (sl < 0) {
        norm
    } else {
        (&norm[al_wrap((sl + 1))..norm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    let rdir = xa_fs_resolve_link(dir, 8);
    let joined = (if (rdir == "/") { concat("/", base) } else { concat(rdir, concat("/", base)) });
    xa_fs_resolve_link(joined, 8)
}

/// Reject any pairwise raw or canonical path collision across input and all output paths.
// local
// !caps: (!fs-ro !try)
fn xa_fs_check_path_aliases(pairs: Val, raw_m: Val, can_m: Val, cwd: Val) -> Val {
    if pairs.is_none() {
        true
    } else {
        let ent = head(pairs);
        let flag = head(ent);
        let p = tail(ent);
        if (p.is_none() || (p.len() == 0)) {
            xa_fs_check_path_aliases(tail(pairs), raw_m, can_m, cwd)
        } else {
            let cp = xa_fs_canon_path(p, cwd);
            if raw_m.contains_key(p) {
                panic!("{}", concat("freestanding: path alias collision between ", concat(raw_m.get(p), concat(" and ", flag))));
            } else if can_m.contains_key(cp) {
                panic!("{}", concat("freestanding: canonical path collision between ", concat(can_m.get(cp), concat(" and ", flag))));
            } else {
                xa_fs_check_path_aliases(tail(pairs), map_put(raw_m, p, flag), map_put(can_m, cp, flag), cwd)
            }
        }
    }
}

/// Index top-level `(def|def-|defun|defun-local <name> ...)` forms in `forms` into `(cons def-map dup-map)`.
// local
fn xa_fs_index_defs(forms: Val, dm: Val, dups: Val) -> Val {
    if forms.is_none() {
        cons(dm, dups)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            (al_eq(head(f), sym("def")) ||
                al_eq(head(f), sym("def-")) ||
                al_eq(head(f), sym("defun")) ||
                al_eq(head(f), sym("defun-local"))) &&
            pairp(tail(f)) &&
            symbolp(nth(1, f))) {
            let nm = symbol_to_string(nth(1, f));
            if dm.contains_key(nm) {
                xa_fs_index_defs(tail(forms), dm, map_put(dups, nm, true))
            } else {
                xa_fs_index_defs(tail(forms), map_put(dm, nm, f), dups)
            }
        } else {
            xa_fs_index_defs(tail(forms), dm, dups)
        }
    }
}

/// Extract callee names from `(append (<d1>) (<d2>) ...)`, failing closed on any non-0-arg call shape.
// local
fn xa_fs_qdef_append_args(args: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        if (pairp(a) && symbolp(head(a)) && tail(a).is_none()) {
            xa_fs_qdef_append_args(tail(args), cons(symbol_to_string(head(a)), acc))
        } else {
            panic!("{}", concat("freestanding: --quoted-def append arg must be (<def-name>), got: ", a.to_string()));
        }
    }
}

/// Push `(name . (depth . vis))` worklist entries in reverse so they pop in exact argument order.
// local
fn xa_fs_qdef_push_work(names: Val, depth: Val, vis: Val, stk: Val) -> Val {
    if names.is_none() {
        stk
    } else {
        xa_fs_qdef_push_work(tail(names), depth, vis, cons(vec![head(names), depth, vis], stk))
    }
}

/// Resolve `--quoted-def` names via closed 2-shape syntactic extraction (depth <= 16, expanded forms <= 4096).
// local
fn xa_fs_extract_qdefs_loop(stk: Val, dm: Val, dups: Val, cnt: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let it = head(stk);
        let nm = nth(0, it);
        let depth = nth(1, it);
        let vis = nth(2, it);
        let rest = tail(stk);
        if (depth > 16) {
            panic!("{}", concat("freestanding: --quoted-def nesting exceeds depth 16 at ", nm));
        } else if (cnt > 4096) {
            panic!("{}", "freestanding: --quoted-def expanded form count exceeds limit (4096)");
        } else if vis.contains_key(nm) {
            panic!("{}", concat("freestanding: --quoted-def cycle detected at ", nm));
        } else if dups.contains_key(nm) {
            panic!("{}", concat("freestanding: duplicate top-level def for --quoted-def ", nm));
        } else if (!dm.contains_key(nm)) {
            panic!("{}", concat("freestanding: --quoted-def not found: ", nm));
        } else {
            let f = dm.get(nm);
            let ok_hdr = if al_truthy(&(xa_air_proper_list_p(f))) {
                ((xa_list_len(f) == 4) && (nth(2, f)).is_none())
            } else {
                None
            };
            let body = (if al_truthy(&(ok_hdr)) { nth(3, f) } else { None });
            if (!al_truthy(&(ok_hdr))) {
                panic!("{}", concat("freestanding: --quoted-def ", concat(nm, " must have shape (def name () body)")));
            } else if (pairp(body) &&
                al_eq(head(body), sym("quote")) &&
                pairp(tail(body)) &&
                tail(tail(body)).is_none() &&
                al_truthy(&(xa_air_proper_list_p(nth(1, body))))) {
                let qs = nth(1, body);
                let ncnt = al_wrap((cnt + xa_list_len(qs)));
                if (ncnt > 4096) {
                    panic!("{}", "freestanding: --quoted-def expanded form count exceeds limit (4096)");
                } else {
                    xa_fs_extract_qdefs_loop(rest, dm, dups, ncnt, xa_rev_prepend(qs, acc))
                }
            } else if (pairp(body) &&
                al_eq(head(body), sym("append")) &&
                al_truthy(&(xa_air_proper_list_p(body))) &&
                pairp(tail(body))) {
                let subs = xa_fs_qdef_append_args(tail(body), None);
                let ncnt = al_wrap((cnt + xa_list_len(subs)));
                if (ncnt > 4096) {
                    panic!("{}", "freestanding: --quoted-def expansion budget exceeded (4096)");
                } else {
                    xa_fs_extract_qdefs_loop(xa_fs_qdef_push_work(reverse(subs), al_wrap((depth + 1)), map_put(vis, nm, true), rest), dm, dups, ncnt, acc)
                }
            } else {
                panic!("{}", concat("freestanding: --quoted-def ", concat(nm, " uses disallowed non-syntactic body")));
            }
        }
    }
}

/// Extract Typed Alien-S module forms from parsed `all-forms` in exact `--quoted-def` CLI order.
// local
fn xa_fs_extract_qdefs(all_forms: Val, qnames: Val) -> Val {
    let ix = xa_fs_index_defs(all_forms, HashMap::new(), HashMap::new());
    let stk = xa_fs_qdef_push_work(reverse(qnames), 0, HashMap::new(), None);
    xa_fs_extract_qdefs_loop(stk, head(ix), tail(ix), 0, None)
}

/// Iterative worklist scan rejecting `(popcnt ...)` unless `allow-fp-simd` is true and leaf is non-ISR.
// local
fn xa_fs_check_popcnt_stk(stk: Val, leaf_nm: Val, isr_p: Val, allow_fp_simd: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if (!pairp(x)) {
            xa_fs_check_popcnt_stk(rest, leaf_nm, isr_p, allow_fp_simd)
        } else if al_eq(head(x), sym("popcnt")) {
            if al_truthy(&(isr_p)) {
                panic!("{}", concat("freestanding: (popcnt ...) is forbidden in (attrs isr) leaf ", leaf_nm));
            } else if (!al_truthy(&(allow_fp_simd))) {
                panic!("{}", concat("freestanding: (popcnt ...) requires --allow-fp-simd in leaf ", leaf_nm));
            } else {
                xa_fs_check_popcnt_stk(cons(tail(x), rest), leaf_nm, isr_p, allow_fp_simd)
            }
        } else {
            xa_fs_check_popcnt_stk(cons(head(x), cons(tail(x), rest)), leaf_nm, isr_p, allow_fp_simd)
        }
    }
}

/// Parse one `(struct-layout [:packed] Name (field ty) ...)` into `(list name sizeof fields)` where each field is `(fname off w)`.
// local
fn xa_fs_parse_struct_meta_fields(fs: Val, packed_p: Val, off: Val, maxa: Val, acc: Val) -> Val {
    if fs.is_none() {
        let tot = (if al_truthy(&(packed_p)) { off } else { xa_air_rt_s_align_up(off, maxa) });
        cons(tot, reverse(acc))
    } else {
        let f = head(fs);
        let fnm = xa_air_rt_s_name(head(f));
        let w = xa_air_rt_s_field_width(nth(1, f));
        let fa = (if al_truthy(&(packed_p)) { 1 } else { w });
        let aoff = xa_air_rt_s_align_up(off, fa);
        let nmaxa = (if (fa > maxa) { fa } else { maxa });
        xa_fs_parse_struct_meta_fields(tail(fs), packed_p, (aoff + w), nmaxa, cons(vec![fnm, aoff, w], acc))
    }
}

/// Parse `(def name (params...) -> i64 ...)` parameter list into `(cons param-specs abi-words)`.
// local
fn xa_fs_parse_params_meta(ps: Val, acc: Val, words: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), words)
    } else {
        let p = head(ps);
        let pnm = xa_air_rt_s_name(head(p));
        let ty = nth(1, p);
        if al_eq(ty, sym("i64")) {
            xa_fs_parse_params_meta(tail(ps), cons(vec![pnm, sym("i64")], acc), al_wrap((words + 1)))
        } else if (pairp(ty) && al_eq(head(ty), sym("slice")) && pairp(tail(ty)) && al_eq(nth(1, ty), sym("u8"))) {
            let mut_p = (pairp(tail(tail(ty))) && al_eq(nth(2, ty), sym("mut")));
            xa_fs_parse_params_meta(tail(ps), cons(vec![pnm, (if al_truthy(&(mut_p)) { sym("slice-mut") } else { sym("slice-ro") })], acc), al_wrap((words + 2)))
        } else {
            panic!("{}", concat("freestanding: unsupported parameter type in ", pnm));
        }
    }
}

/// Scan Typed Alien-S module forms for popcnt policy, struct metadata, and leaf metadata (`(structs . leaves)`).
// local
fn xa_fs_scan_src_meta(forms: Val, sym_pfx: Val, allow_fp_simd: Val, structs_acc: Val, leaves_acc: Val) -> Val {
    if forms.is_none() {
        cons(reverse(structs_acc), reverse(leaves_acc))
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("struct-layout"))) {
            let rest = tail(f);
            let packed_p = (pairp(rest) && (symbolp(head(rest)) && (symbol_to_string(head(rest)) == ":packed")));
            let after = (if al_truthy(&(packed_p)) { tail(rest) } else { rest });
            let snm = xa_air_rt_s_name(head(after));
            let fm = xa_fs_parse_struct_meta_fields(tail(after), packed_p, 0, 1, None);
            xa_fs_scan_src_meta(tail(forms), sym_pfx, allow_fp_simd, cons(vec![snm, head(fm), tail(fm)], structs_acc), leaves_acc)
        } else if (pairp(f) && al_eq(head(f), sym("def")) && (xa_list_len(f) >= 6)) {
            let raw_nm = xa_air_rt_s_name(nth(1, f));
            let emit_nm = concat(sym_pfx, raw_nm);
            let pm = xa_fs_parse_params_meta(nth(2, f), None, 0);
            let ap = xa_air_rt_s_parse_def_attrs(tail(tail(tail(tail(tail(f))))));
            let isr_p = head(ap);
            let _pc = xa_fs_check_popcnt_stk(tail(ap), raw_nm, isr_p, allow_fp_simd);
            xa_fs_scan_src_meta(tail(forms), sym_pfx, allow_fp_simd, structs_acc, cons(vec![raw_nm, emit_nm, head(pm), tail(pm), isr_p], leaves_acc))
        } else {
            xa_fs_scan_src_meta(tail(forms), sym_pfx, allow_fp_simd, structs_acc, leaves_acc)
        }
    }
}

/// True when `s` is non-empty NUL-free printable ASCII matching `[A-Za-z0-9_.-]+`.
// local
fn xa_fs_elf_sym_ok_p(s: Val) -> Val {
    if stringp(s) {
        (if (s.len() > 0) { xa_fs_chars_ok_loop(s, 0, s.len(), sym("sym")) } else { None })
    } else {
        None
    }
}

/// Unconditionally validate ELF symbol representability and pairwise uniqueness before label assignment.
// local
fn xa_fs_validate_leaf_syms(leaves: Val, trap_mode: Val, trap_sym: Val, seen: Val) -> Val {
    if leaves.is_none() {
        true
    } else {
        let lf = head(leaves);
        let raw = nth(0, lf);
        let emit = nth(1, lf);
        if (!al_truthy(&(xa_fs_elf_sym_ok_p(raw)))) {
            panic!("{}", concat("freestanding: leaf name is not a valid ELF symbol ([A-Za-z0-9_.-]+): ", raw));
        } else if (!al_truthy(&(xa_fs_elf_sym_ok_p(emit)))) {
            panic!("{}", concat("freestanding: emitted leaf name is not a valid ELF symbol: ", emit));
        } else if (emit == "rt_prim_oob") {
            panic!("{}", "freestanding: emitted leaf name collides with reserved rt_prim_oob");
        } else if ((!(al_eq(trap_mode, sym("inline")))) && (emit == trap_sym)) {
            panic!("{}", concat("freestanding: emitted leaf name collides with --trap-mode target: ", trap_sym));
        } else if seen.contains_key(emit) {
            panic!("{}", concat("freestanding: duplicate emitted ELF symbol: ", emit));
        } else {
            xa_fs_validate_leaf_syms(tail(leaves), trap_mode, trap_sym, map_put(seen, emit, true))
        }
    }
}

/// True when AIR type `ty` is one of the 6 freestanding scalar/pointer/bool types (`i64/i32/i16/i8/ptr/b1`).
// local
fn xa_fs_air_ty_ok_p(ty: Val) -> Val {
    let s = (if stringp(ty) { ty } else { ty.to_string() });
    (
        (s == "i64") ||
        ((s == "i32") || ((s == "i16") || ((s == "i8") || ((s == "ptr") || (s == "b1")))))
    )
}

/// Verify every `(name type ...)` entry in `ps` has an allowed freestanding AIR-L type.
// local
fn xa_fs_check_air_tys(ps: Val, fn_nm: Val, ctx: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let p = head(ps);
        let ty = (if pairp(p) { nth(1, p) } else { p });
        if al_truthy(&(xa_fs_air_ty_ok_p(ty))) {
            xa_fs_check_air_tys(tail(ps), fn_nm, ctx)
        } else {
            panic!("{}", concat("freestanding AIR-L audit: disallowed type ", concat(ty.to_string(), concat(" in ", concat(fn_nm, concat(" (", concat(ctx, ")")))))));
        }
    }
}

/// True when `op` is in the strict positive freestanding AIR-L ALU/bit/cmp/ptr/mem/atomic/fence allowlist.
// local
fn xa_fs_air_op_base_p(op: Val) -> Val {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.mul") ||
                (
                    (op == "l.umulh") ||
                    (
                        (op == "l.mulh") ||
                        (
                            (op == "l.neg") ||
                            (
                                (op == "l.and") ||
                                (
                                    (op == "l.or") ||
                                    (
                                        (op == "l.xor") ||
                                        (
                                            (op == "l.not") ||
                                            (
                                                (op == "l.shl") ||
                                                (
                                                    (op == "l.shr") ||
                                                    (
                                                        (op == "l.sar") ||
                                                        (
                                                            (op == "l.ctz") ||
                                                            (
                                                                (op == "l.clz") ||
                                                                (
                                                                    (op == "l.bswap") ||
                                                                    (
                                                                        (op == "l.zext") ||
                                                                        (
                                                                            (op == "l.sext") ||
                                                                            (
                                                                                (op == "l.trunc") ||
                                                                                (
                                                                                    (op == "l.eq") ||
                                                                                    (
                                                                                        (op == "l.ne") ||
                                                                                        (
                                                                                            (op == "l.lt") ||
                                                                                            (
                                                                                                (op == "l.le") ||
                                                                                                (
                                                                                                    (op == "l.gt") ||
                                                                                                    (
                                                                                                        (op == "l.ge") ||
                                                                                                        (
                                                                                                            (op == "l.ult") ||
                                                                                                            (
                                                                                                                (op == "l.ule") ||
                                                                                                                (
                                                                                                                    (op == "l.ugt") ||
                                                                                                                    (
                                                                                                                        (op == "l.uge") ||
                                                                                                                        (
                                                                                                                            (op == "l.select") ||
                                                                                                                            (
                                                                                                                                (op == "l.i64.to.ptr") ||
                                                                                                                                (
                                                                                                                                    (op == "l.ptr.to.i64") ||
                                                                                                                                    (
                                                                                                                                        (op == "l.ptr.add") ||
                                                                                                                                        (
                                                                                                                                            (op == "l.load") ||
                                                                                                                                            (
                                                                                                                                                (op == "l.load.imm") ||
                                                                                                                                                (
                                                                                                                                                    (op == "l.loadx") ||
                                                                                                                                                    (
                                                                                                                                                        (op == "l.store") ||
                                                                                                                                                        (
                                                                                                                                                            (op == "l.storex") ||
                                                                                                                                                            (
                                                                                                                                                                (op == "l.load.vol") ||
                                                                                                                                                                (
                                                                                                                                                                    (op == "l.store.vol") ||
                                                                                                                                                                    (
                                                                                                                                                                        (op == "l.load.acq") ||
                                                                                                                                                                        ((op == "l.store.rel") || ((op == "l.cas") || ((op == "l.xadd") || (op == "l.fence"))))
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
}

/// Audit one `l.isa` instruction against `--allow-priv-isa`, target ISA, and AArch64 sysreg allowlist + direction.
// local
fn xa_fs_audit_lisa(ins: Val, fn_nm: Val, isa: Val, allow_priv_p: Val) -> Val {
    if (!al_truthy(&(allow_priv_p))) {
        panic!("{}", concat("freestanding AIR-L audit: privileged l.isa requires --allow-priv-isa in ", fn_nm));
    } else {
        let attrs = xa_air_inst_attrs(ins);
        let ka = xa_air_v_get_attr(attrs, "isa");
        let kind = (if (pairp(ka) && stringp(tail(ka))) { tail(ka) } else { "" });
        let info = xa_air_isa_info(kind);
        let want_arch = (if (isa == "x86-64") { "x64" } else { "a64" });
        if (info.is_none() || (!(nth(0, info) == want_arch))) {
            panic!("{}", concat("freestanding AIR-L audit: wrong-target or unknown l.isa ", concat(kind, concat(" in ", fn_nm))));
        } else if (!((nth(3, info)).is_none())) {
            let sa = xa_air_v_get_attr(attrs, "sysreg");
            let sn = (if (pairp(sa) && stringp(tail(sa))) { tail(sa) } else { "" });
            let si = xa_air_a64_sysreg_info(sn);
            let need = nth(3, info);
            if si.is_none() {
                panic!("{}", concat("freestanding AIR-L audit: disallowed sysreg ", concat(sn, concat(" in ", fn_nm))));
            } else if ((need == "r") && (nth(1, si) == "wo")) {
                panic!("{}", concat("freestanding AIR-L audit: read of write-only sysreg ", concat(sn, concat(" in ", fn_nm))));
            } else if ((need == "w") && (nth(1, si) == "ro")) {
                panic!("{}", concat("freestanding AIR-L audit: write to read-only sysreg ", concat(sn, concat(" in ", fn_nm))));
            } else {
                true
            }
        } else {
            true
        }
    }
}

/// Audit all instructions `i..n-1` of one AIR-L block, returning `t` if any `l.isa` was seen (else `has-priv`).
// local
fn xa_fs_audit_blk_insts(insts: Val, i: Val, n: Val, fn_nm: Val, isa: Val, isr_p: Val, leaf_set: Val, allow_priv_p: Val, allow_fp_simd: Val, has_priv: Val) -> Val {
    if (i >= n) {
        has_priv
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let attrs = xa_air_inst_attrs(ins);
        let _ty = xa_fs_check_air_tys(xa_air_inst_dsts(ins), fn_nm, op);
        let _sp = if al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))) {
            panic!("{}", concat("freestanding AIR-L audit: safepoint instruction forbidden in ", fn_nm))
        } else {
            true
        };
        if al_truthy(&(xa_fs_air_op_base_p(op))) {
            xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
        } else if (op == "l.popcnt") {
            if (al_truthy(&(allow_fp_simd)) && (!al_truthy(&(isr_p)))) {
                xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
            } else {
                panic!("{}", concat("freestanding AIR-L audit: l.popcnt forbidden without --allow-fp-simd (or in isr) in ", fn_nm));
            }
        } else if (op == "call.rt") {
            let callee = xa_air_v_callee_name(xa_air_inst_args(ins));
            if (stringp(callee) && leaf_set.contains_key(callee)) {
                xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv)
            } else {
                panic!("{}", concat("freestanding AIR-L audit: external or runtime call.rt forbidden: ", concat(callee.to_string(), concat(" in ", fn_nm))));
            }
        } else if (op == "l.isa") {
            let _ok = xa_fs_audit_lisa(ins, fn_nm, isa, allow_priv_p);
            xa_fs_audit_blk_insts(insts, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, true)
        } else {
            panic!("{}", concat("freestanding AIR-L audit: disallowed AIR-L op ", concat(op, concat(" in ", fn_nm))));
        }
    }
}

/// Audit all blocks `i..n-1` of one AIR-L function, enforcing strict terminator allowlist and returning `has-priv`.
// local
fn xa_fs_audit_fn_blks(blks: Val, i: Val, n: Val, fn_nm: Val, isa: Val, isr_p: Val, leaf_set: Val, allow_priv_p: Val, allow_fp_simd: Val, has_priv: Val) -> Val {
    if (i >= n) {
        has_priv
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let _bp = xa_fs_check_air_tys(xa_air_blk_params(blk), fn_nm, "block-param");
        let insts = xa_air_blk_insts(blk);
        let hp1 = xa_fs_audit_blk_insts(insts, 0, xa_air_v_ninsts(insts), fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, has_priv);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let _tok = (if ((top == "ret") || (top == "jump") || (top == "br")) { true } else { (if ((top == "trap") && pairp(targs) && (xa_air_v_op_arg1(head(targs)).to_string() == "bounds")) { true } else { panic!("{}", concat("freestanding AIR-L audit: disallowed terminator ", concat(top, concat(" in ", fn_nm)))) }) });
        xa_fs_audit_fn_blks(blks, al_wrap((i + 1)), n, fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, hp1)
    }
}

/// Audit every function in `funcs` and return map `fn-name -> priv-p`.
// local
fn xa_fs_audit_lmod_fns(funcs: Val, isa: Val, leaf_set: Val, allow_priv_p: Val, allow_fp_simd: Val, priv_m: Val) -> Val {
    if funcs.is_none() {
        priv_m
    } else {
        let fn_ = head(funcs);
        let fn_nm = xa_air_fn_name(fn_);
        let fattrs = xa_air_fn_attrs(fn_);
        let isr_p = xa_air_v_has_attr_p(fattrs, "isr");
        let _a = if (al_truthy(&(xa_air_v_has_attr_p(fattrs, "noguard"))) &&
                al_truthy(&(xa_air_v_has_attr_p(fattrs, "no-tc"))) &&
                (xa_air_fn_caps(fn_) == 0)) {
            true
        } else {
            panic!("{}", concat("freestanding AIR-L audit: function must be noguard, no-tc, caps=0: ", fn_nm))
        };
        let _pt = xa_fs_check_air_tys(xa_air_fn_params(fn_), fn_nm, "param");
        let _rt = xa_fs_check_air_tys(xa_air_fn_rets(fn_), fn_nm, "ret");
        let blks = xa_air_fn_blocks(fn_);
        let hp = xa_fs_audit_fn_blks(blks, 0, xa_air_v_nblks(blks), fn_nm, isa, isr_p, leaf_set, allow_priv_p, allow_fp_simd, None);
        xa_fs_audit_lmod_fns(tail(funcs), isa, leaf_set, allow_priv_p, allow_fp_simd, map_put(priv_m, fn_nm, hp))
    }
}

/// Mandatory strict positive freestanding AIR-L audit (Section 2.3); returns map `fn-name -> priv-p`.
pub fn xa_fs_audit_lmod(lmod: Val, isa: Val, leaf_set: Val, allow_priv_p: Val, allow_fp_simd: Val) -> Val {
    if (!xa_air_mod_data(lmod).is_none()) {
        panic!("{}", "freestanding AIR-L audit: AIR module data entries are forbidden on freestanding targets");
    } else {
        xa_fs_audit_lmod_fns(xa_air_mod_funcs(lmod), isa, leaf_set, allow_priv_p, allow_fp_simd, HashMap::new())
    }
}

/// True when x86-64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
// local
fn xa_fs_x64_op_base_p(op: Val) -> Val {
    match op {
        0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 18 | 19 | 20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 39 | 40 | 41 | 42 | 43 | 44 | 45 | 51 | 52 | 56 | 57 | 58 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 72 | 73 | 74 | 75 | 76 | 77 | 78 | 120 | 135 | 136 | 137 | 138 | 139 | 140 | 141 | 142 | 143 | 144 | 145 | 148 | 163 | 183 | 186 | 187 | 188 | 189 | 190 | 191 | 207 | 238 | 245 | 246 | 247 | 248 | 261 | 263 => {
            true
        }
        _ => {
            None
        }
    }
}

/// True when x86-64 opcode `op` is in the opt-in `--allow-priv-isa` lowering matrix (`68`, `103`, `227..237`).
// local
fn xa_fs_x64_op_priv_p(op: Val) -> Val {
    ((op == 68) || ((op == 103) || ((op >= 227) && (op <= 237))))
}

/// Collect local label definitions `(0 lbl)` inside one x86-64 leaf IR list.
// local
fn xa_fs_x64_local_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_fs_x64_local_lbls(tail(xs), (if (pairp(ins) && (head(ins) == 0)) { map_put(m, nth(1, ins), true) } else { m }))
    }
}

/// Compute 16-bit GPR write mask of an allowed freestanding x86-64 MIR instruction.
// local
fn xa_fs_x64_def_mask(ins: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 2 | 4 | 11 | 12 | 14 | 19 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 77 | 78 | 120 | 135 | 137 | 138 | 139 | 141 | 143 | 148 | 163 | 183 | 187 | 189 | 207 | 235 | 236 | 245 | 246 | 247 | 261 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        76 | 140 | 145 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        72 | 73 => {
            al_wrap((1 << (nth(3, ins) & 63)))
        }
        74 => {
            1
        }
        52 => {
            4
        }
        63 | 64 | 65 | 66 | 68 | 233 | 238 => {
            5
        }
        103 => {
            15
        }
        227 | 228 | 229 => {
            1
        }
        _ => {
            0
        }
    }
}

/// Detect x86-64 memory access `(base . disp)` (including indexed ops; indexed `rsp` fails closed) or `nil`.
// local
fn xa_fs_x64_mem_bd(ins: Val) -> Val {
    let op = head(ins);
    match op {
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            cons(nth(2, ins), nth(3, ins))
        }
        3 | 39 | 72 | 73 | 74 | 136 | 142 | 144 => {
            cons(nth(1, ins), nth(2, ins))
        }
        40 | 42 | 44 | 120 | 187 | 246 | 247 => {
            let b = nth(2, ins);
            let d = xa_idx_disp(ins);
            if (b == 4) {
                cons(4, -1)
            } else {
                cons(b, d)
            }
        }
        41 | 43 | 45 | 188 | 248 => {
            let b = nth(1, ins);
            let d = xa_idx_disp(ins);
            if (b == 4) {
                cons(4, -1)
            } else {
                cons(b, d)
            }
        }
        190 => {
            let b = nth(1, ins);
            let d = nth(4, ins);
            if (b == 4) {
                cons(4, -1)
            } else {
                cons(b, d)
            }
        }
        _ => {
            None
        }
    }
}

/// Scan x86-64 ISR prologue `(0 lbl) (18 5) (1 5 4) (20 0) [(12 4 N)] [(3 5 off reg)...]`; return `(list max-depth saved-m rest)`.
// local
fn xa_fs_x64_isr_pro(xs: Val, depth: Val, saved_m: Val, phase: Val) -> Val {
    if xs.is_none() {
        vec![depth, saved_m, None]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((phase == 0) && (op == 0)) {
            xa_fs_x64_isr_pro(tail(xs), depth, saved_m, 0)
        } else if ((phase == 0) && (ins == vec![18, 5])) {
            xa_fs_x64_isr_pro(tail(xs), depth, saved_m, 1)
        } else if ((phase == 1) && (ins == vec![1, 5, 4])) {
            xa_fs_x64_isr_pro(tail(xs), 0, saved_m, 2)
        } else if ((phase == 2) && (op == 20)) {
            xa_fs_x64_isr_pro(tail(xs), al_wrap((depth + 8)), saved_m, 2)
        } else if ((phase == 2) && (op == 18)) {
            xa_fs_x64_isr_pro(tail(xs), al_wrap((depth + 8)), saved_m, 2)
        } else if ((phase == 2) && (op == 12) && (nth(1, ins) == 4)) {
            xa_fs_x64_isr_pro(tail(xs), al_wrap((depth + nth(2, ins))), saved_m, 2)
        } else if ((phase == 2) && (op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
            xa_fs_x64_isr_pro(tail(xs), depth, map_put(saved_m, nth(3, ins), nth(2, ins)), 2)
        } else {
            vec![depth, saved_m, xs]
        }
    }
}

/// Check that every register bit set in `mask` (excluding rax/rsp/rbp) appears in `restored-m` with exact matching `saved-m` slot.
// local
fn xa_fs_x64_isr_mask_ok(mask: Val, r: Val, saved_m: Val, restored_m: Val) -> Val {
    if (r >= 16) {
        true
    } else if ((!(r == 0)) && (!(r == 4)) && (!(r == 5)) && (!((mask & al_wrap((1 << (r & 63)))) == 0))) {
        if (saved_m.contains_key(r) && restored_m.contains_key(r) && (saved_m.get(r) == restored_m.get(r))) {
            xa_fs_x64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)
        } else {
            None
        }
    } else {
        xa_fs_x64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)
    }
}

/// Walk backward from a `(21)` `ret` collecting contiguous epilogue restores `(19 5)`, `(1 4 5)`, `(2 r 5 off)`.
// local
fn xa_fs_x64_isr_epi_restores(rev_prev: Val, seen_pop: Val, seen_mov: Val, rm: Val) -> Val {
    if rev_prev.is_none() {
        if (al_truthy(&(seen_pop)) && al_truthy(&(seen_mov))) {
            rm
        } else {
            None
        }
    } else {
        let ins = head(rev_prev);
        if ((!al_truthy(&(seen_pop))) && (ins == vec![19, 5])) {
            xa_fs_x64_isr_epi_restores(tail(rev_prev), true, None, rm)
        } else if (al_truthy(&(seen_pop)) && (!al_truthy(&(seen_mov))) && (ins == vec![1, 4, 5])) {
            xa_fs_x64_isr_epi_restores(tail(rev_prev), true, true, rm)
        } else if (al_truthy(&(seen_pop)) &&
            al_truthy(&(seen_mov)) &&
            (head(ins) == 2) &&
            (nth(2, ins) == 5) &&
            (nth(3, ins) < 0)) {
            xa_fs_x64_isr_epi_restores(tail(rev_prev), true, true, map_put(rm, nth(1, ins), nth(3, ins)))
        } else {
            if (al_truthy(&(seen_pop)) && al_truthy(&(seen_mov))) {
                rm
            } else {
                None
            }
        }
    }
}

/// Build set of saved byte offsets from `saved-m` (`reg -> off`) for ISR body save-slot write protection.
// local
fn xa_fs_saved_off_set(ks: Val, saved_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_fs_saved_off_set(tail(ks), saved_m, map_put(acc, saved_m.get(head(ks)), true))
    }
}

/// True when x86-64 instruction `ins` writes memory through `rbp` (reg 5) at offset `off` in `soff-m` (or indexed `rbp`).
// local
fn xa_fs_x64_clobbers_slot_p(ins: Val, soff_m: Val) -> Val {
    let op = head(ins);
    match op {
        3 | 39 | 72 | 73 | 74 | 136 | 142 | 144 => {
            ((nth(1, ins) == 5) && soff_m.contains_key(nth(2, ins)))
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            (nth(1, ins) == 5)
        }
        _ => {
            None
        }
    }
}

/// Audit one x86-64 leaf's MIR against positive opcode allowlist, call/jump targets, red-zone, trap ABI, and ISR discipline.
// local
fn xa_fs_audit_x64_fn_loop(xs: Val, fn_nm: Val, loc_m: Val, call_m: Val, isr_p: Val, allow_priv: Val, allow_fp: Val, ext_trap_p: Val, framed: Val, depth: Val, max_depth: Val, sp_off: Val, fp_off: Val, pro_sp: Val, prev_term: Val, clob: Val, rev_prev: Val, soff_m: Val, body_xs: Val) -> Val {
    if xs.is_none() {
        cons(clob, rev_prev)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        let in_body = ((!al_truthy(&(isr_p))) || (body_xs.is_none() || al_eq(xs, body_xs)));
        let next_body = (if (al_truthy(&(isr_p)) && pairp(body_xs) && al_eq(xs, body_xs)) { None } else { body_xs });
        let cur_sp = (if ((op == 0) && al_truthy(&(prev_term))) { pro_sp } else { sp_off });
        let _op_ok = (if al_truthy(&(xa_fs_x64_op_base_p(op))) { if ((op == 186) && (!(numberp(nth(1, ins)) && (nth(1, ins) >= 0) && (nth(1, ins) <= 2)))) {
            panic!("{}", concat("freestanding MIR audit: invalid x86-64 fence kind in ", fn_nm))
        } else {
            true
        } } else { (if (op == 69) { if (al_truthy(&(allow_fp)) && (!al_truthy(&(isr_p)))) {
            true
        } else {
            panic!("{}", concat("freestanding MIR audit: popcnt forbidden in ", fn_nm))
        } } else { (if al_truthy(&(xa_fs_x64_op_priv_p(op))) { if al_truthy(&(allow_priv)) {
            true
        } else {
            panic!("{}", concat("freestanding MIR audit: privileged x86-64 op ", concat(op.to_string(), concat(" requires --allow-priv-isa in ", fn_nm))))
        } } else { panic!("{}", concat("freestanding MIR audit: disallowed x86-64 opcode ", concat(op.to_string(), concat(" in ", fn_nm)))) }) }) });
        let _tgt_ok = (if ((op == 5) || (op == 6)) { {
            let t0 = nth(2, ins);
            if (loc_m.contains_key(t0) || ((!al_truthy(&(ext_trap_p))) && (t0 == "rt_prim_oob"))) {
                true
            } else {
                panic!("{}", concat("freestanding MIR audit: disallowed x86-64 jcc target ", concat(t0.to_string(), concat(" in ", fn_nm))));
            }
        } } else { (if ((op == 7) || (op == 8)) { {
            let t0 = nth(1, ins);
            if (loc_m.contains_key(t0) ||
                ((!al_truthy(&(ext_trap_p))) && (t0 == "rt_prim_oob")) ||
                ((op == 7) &&
                    (!al_truthy(&(isr_p))) &&
                    call_m.contains_key(t0) &&
                    (!(t0 == "rt_prim_oob")) &&
                    (!(t0 == fn_nm)) &&
                    (cur_sp == 0))) {
                true
            } else {
                panic!("{}", concat("freestanding MIR audit: disallowed x86-64 jmp target ", concat(t0.to_string(), concat(" in ", fn_nm))));
            }
        } } else { (if (op == 9) { {
            let t0 = nth(1, ins);
            if (!call_m.contains_key(t0)) {
                panic!("{}", concat("freestanding MIR audit: disallowed x86-64 call target ", concat(t0.to_string(), concat(" in ", fn_nm))));
            } else if (al_truthy(&(ext_trap_p)) && (t0 == "rt_prim_oob")) {
                if (pairp(r1) && (head(r1) == vec![75])) {
                    true
                } else {
                    panic!("{}", concat("freestanding MIR audit: external call rt_prim_oob missing trailing (75) trap tail in ", fn_nm));
                }
            } else {
                true
            }
        } } else { true }) }) });
        let is_fp_set = ((ins == vec![1, 5, 4]) && (pairp(rev_prev) && (head(rev_prev) == vec![18, 5])));
        let framed1 = (if al_truthy(&(framed)) { framed } else { is_fp_set });
        let fp_off1 = (if al_truthy(&(is_fp_set)) { cur_sp } else { fp_off });
        let sp_off1 = (if ((op == 18) || (op == 20)) { al_wrap((cur_sp + 8)) } else { (if (op == 19) { al_wrap((cur_sp - 8)) } else { (if ((op == 12) && (nth(1, ins) == 4) && numberp(nth(2, ins))) { al_wrap((cur_sp + nth(2, ins))) } else { (if ((op == 11) && (nth(1, ins) == 4) && numberp(nth(2, ins))) { al_wrap((cur_sp - nth(2, ins))) } else { (if ((ins == vec![1, 4, 5]) && (fp_off1 >= 0)) { fp_off1 } else { cur_sp }) }) }) }) });
        let pro_sp1 = if ((pro_sp == -1) &&
                (!((op == 0) ||
                    (op == 18) ||
                    (op == 20) ||
                    (ins == vec![1, 5, 4]) ||
                    ((op == 12) && (nth(1, ins) == 4))))) {
            cur_sp
        } else {
            pro_sp
        };
        let term1 = ((op == 7) || ((op == 8) || ((op == 21) || (op == 75))));
        let depth1 = (if al_truthy(&(is_fp_set)) { 0 } else { (if ((op == 18) || (op == 20)) { al_wrap((depth + 8)) } else { (if (op == 19) { (if (depth >= 8) { al_wrap((depth - 8)) } else { 0 }) } else { (if ((op == 12) && (nth(1, ins) == 4) && numberp(nth(2, ins))) { al_wrap((depth + nth(2, ins))) } else { (if ((op == 11) && (nth(1, ins) == 4) && numberp(nth(2, ins))) { (if (depth >= nth(2, ins)) { al_wrap((depth - nth(2, ins))) } else { 0 }) } else { (if (ins == vec![1, 4, 5]) { 0 } else { depth }) }) }) }) }) });
        let md1 = (if (depth1 > max_depth) { depth1 } else { max_depth });
        let mbd = xa_fs_x64_mem_bd(ins);
        let _rz = if mbd.is_none() {
            true
        } else {
            {
                let b = head(mbd);
                let d = tail(mbd);
                if ((b == 4) && (d < 0)) {
                    panic!("{}", concat("freestanding MIR audit: x86-64 red-zone [rsp", concat(d.to_string(), concat("] forbidden in ", fn_nm))));
                } else if ((b == 5) && (d < 0) && ((!al_truthy(&(framed1))) || (d < al_wrap((0 - md1))))) {
                    panic!("{}", concat("freestanding MIR audit: x86-64 out-of-frame [rbp", concat(d.to_string(), concat("] in ", fn_nm))));
                } else {
                    true
                }
            }
        };
        let _isrw = if (al_truthy(&(isr_p)) &&
                al_truthy(&(in_body)) &&
                al_truthy(&(xa_fs_x64_clobbers_slot_p(ins, soff_m)))) {
            panic!("{}", concat("freestanding MIR audit: x86-64 ISR body overwrites saved GPR slot in ", fn_nm))
        } else {
            true
        };
        let clob1 = (clob | xa_fs_x64_def_mask(ins));
        xa_fs_audit_x64_fn_loop(r1, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, framed1, depth1, md1, sp_off1, fp_off1, pro_sp1, term1, clob1, cons(ins, rev_prev), soff_m, next_body)
    }
}

/// Verify all `(21)` `ret` sites in an x86-64 ISR leaf restore every clobbered non-rax GPR.
// local
fn xa_fs_audit_x64_isr_rets(xs: Val, fn_nm: Val, clob: Val, saved_m: Val, rev_prev: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        if (head(ins) == 21) {
            let rm = xa_fs_x64_isr_epi_restores(rev_prev, None, None, HashMap::new());
            if ((!rm.is_none()) && al_truthy(&(xa_fs_x64_isr_mask_ok(clob, 0, saved_m, rm)))) {
                xa_fs_audit_x64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))
            } else {
                panic!("{}", concat("freestanding MIR audit: x86-64 ISR leaf fails to restore clobbered GPRs before ret in ", fn_nm));
            }
        } else {
            xa_fs_audit_x64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))
        }
    }
}

/// Audit all x86-64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
// local
fn xa_fs_audit_x64_mir(irs: Val, leaves: Val, call_m: Val, allow_priv: Val, allow_fp: Val, ext_trap_p: Val) -> Val {
    if (irs.is_none() && leaves.is_none()) {
        true
    } else if (irs.is_none() || leaves.is_none()) {
        panic!("{}", "freestanding MIR audit: x86-64 compiled leaf count does not match source leaf metadata");
    } else {
        let ir = head(irs);
        let lf = head(leaves);
        let fn_nm = nth(0, lf);
        let isr_p = nth(4, lf);
        let _pair = if (pairp(ir) && (head(head(ir)) == 0) && (nth(1, head(ir)) == fn_nm)) {
            true
        } else {
            panic!("{}", concat("freestanding MIR audit: x86-64 leaf entry label mismatch for ", fn_nm))
        };
        let loc_m = xa_fs_x64_local_lbls(ir, HashMap::new());
        let pro = (if al_truthy(&(isr_p)) { xa_fs_x64_isr_pro(ir, 0, HashMap::new(), 0) } else { None });
        let saved_m = (if al_truthy(&(isr_p)) { nth(1, pro) } else { HashMap::new() });
        let soff_m = if al_truthy(&(isr_p)) {
            xa_fs_saved_off_set(map_keys(saved_m), saved_m, HashMap::new())
        } else {
            HashMap::new()
        };
        let body_xs = (if al_truthy(&(isr_p)) { nth(2, pro) } else { None });
        let ar = xa_fs_audit_x64_fn_loop(ir, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, None, 0, 0, 0, -1, -1, None, 0, None, soff_m, body_xs);
        let _isr = if (!al_truthy(&(isr_p))) {
            true
        } else {
            xa_fs_audit_x64_isr_rets(ir, fn_nm, head(ar), saved_m, None)
        };
        xa_fs_audit_x64_mir(tail(irs), tail(leaves), call_m, allow_priv, allow_fp, ext_trap_p)
    }
}

/// True when AArch64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
// local
fn xa_fs_a64_op_base_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("nop") || __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("mul") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("adcs") || __xar_case_k == sym("adc") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("cset") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("clrex") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("brk") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("ret") {
        true
    } else {
        None
    }
}

/// True when `enc15` is one of the 21 readable (`ro`/`rw`) `xa-air-a64-sysreg-info` encodings.
// local
fn xa_fs_a64_sysreg_read_ok_p(enc: Val) -> Val {
    if numberp(enc) {
        {
            match enc {
                24322 | 24320 | 24345 | 24346 | 24344 | 16389 | 16432 | 22816 | 22817 | 16944 | 17984 | 17986 | 17987 | 18011 | 18016 | 18018 | 18019 | 18020 | 18021 | 18022 | 18023 => {
                    true
                }
                _ => {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// True when `enc15` is one of the 16 writable (`wo`/`rw`) `xa-air-a64-sysreg-info` encodings.
// local
fn xa_fs_a64_sysreg_write_ok_p(enc: Val) -> Val {
    if numberp(enc) {
        {
            match enc {
                24345 | 24346 | 24344 | 16944 | 17985 | 17987 | 18009 | 18013 | 18014 | 18015 | 18017 | 18019 | 18020 | 18021 | 18022 | 18023 => {
                    true
                }
                _ => {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// True when AArch64 opcode `op` is in the opt-in `--allow-fp-simd` popcnt sequence.
// local
fn xa_fs_a64_op_fp_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("fmov-xd") {
        true
    } else {
        None
    }
}

/// True when AArch64 instruction `ins` is in the opt-in `--allow-priv-isa` lowering matrix (enforcing sysreg direction).
// local
fn xa_fs_a64_priv_ok_p(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("mrs-sysreg") {
        (if (xa_list_len(ins) == 3) { xa_fs_a64_sysreg_read_ok_p(nth(2, ins)) } else { None })
    } else if __xar_case_k == sym("msr-sysreg") {
        (if (xa_list_len(ins) == 3) { xa_fs_a64_sysreg_write_ok_p(nth(2, ins)) } else { None })
    } else if __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") {
        ((xa_list_len(ins) == 2) && (nth(1, ins) == 0))
    } else if __xar_case_k == sym("wfi") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("isb") {
        true
    } else {
        None
    }
}

/// Collect local label definitions `(lbl L)` inside one AArch64 leaf IR list.
// local
fn xa_fs_a64_local_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_fs_a64_local_lbls(tail(xs), (if (pairp(ins) && al_eq(head(ins), sym("lbl"))) { map_put(m, nth(1, ins), true) } else { m }))
    }
}

/// Return list of GPR register numbers touched by AArch64 instruction `ins` (excluding immediates/labels/FP regs).
// local
fn xa_fs_a64_gpr_ops(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("nop") || __xar_case_k == sym("ret") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("clrex") || __xar_case_k == sym("brk") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") {
        None
    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("cset") || __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("fmov-xd") {
        vec![nth(1, ins)]
    } else if __xar_case_k == sym("fmov-dx") {
        vec![nth(2, ins)]
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        vec![nth(1, ins), nth(2, ins)]
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("adcs") || __xar_case_k == sym("adc") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        vec![nth(1, ins), nth(2, ins), nth(3, ins)]
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        vec![nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins)]
    } else {
        None
    }
}

/// Return list of destination GPRs written by AArch64 instruction `ins` (excluding stores/compares/branches).
// local
fn xa_fs_a64_def_gprs(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("nop") || __xar_case_k == sym("ret") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("clrex") || __xar_case_k == sym("brk") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") {
        None
    } else if __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") {
        vec![0, 1, 2, 3]
    } else if __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-off") {
        vec![nth(1, ins), nth(2, ins)]
    } else if __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
        vec![nth(1, ins)]
    } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        vec![nth(2, ins)]
    } else {
        vec![nth(1, ins)]
    }
}

/// True when any integer in `rs` equals `target-r`.
// local
fn xa_fs_int_in_p(rs: Val, target_r: Val) -> Val {
    if rs.is_none() {
        None
    } else if (head(rs) == target_r) {
        true
    } else {
        xa_fs_int_in_p(tail(rs), target_r)
    }
}

/// Add register numbers `rs` (0..30) into 31-bit bitmask `acc`.
// local
fn xa_fs_add_reg_bits(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        let r = head(rs);
        xa_fs_add_reg_bits(tail(rs), (if (numberp(r) && (r >= 0) && (r < 31)) { (acc | al_wrap((1 << (r & 63)))) } else { acc }))
    }
}

/// Scan AArch64 ISR prologue saves (`stp-off r1 r2 29 k`, `stur-x r 29 off`) into `(cons saved-m body-xs)`.
// local
fn xa_fs_a64_isr_pro(xs: Val, saved_m: Val, phase: Val) -> Val {
    if xs.is_none() {
        cons(saved_m, None)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((phase == 0) && al_eq(op, sym("lbl"))) {
            xa_fs_a64_isr_pro(tail(xs), saved_m, 0)
        } else if ((phase == 0) &&
            al_eq(op, sym("stp-pre")) &&
            (nth(1, ins) == 29) &&
            (nth(2, ins) == 30) &&
            (nth(3, ins) == 31)) {
            xa_fs_a64_isr_pro(tail(xs), saved_m, 1)
        } else if ((phase == 1) && (ins == vec![sym("mov-rr"), 29, 31])) {
            xa_fs_a64_isr_pro(tail(xs), saved_m, 2)
        } else if ((phase == 2) && al_eq(op, sym("sub-i")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)) {
            xa_fs_a64_isr_pro(tail(xs), saved_m, 2)
        } else if ((phase == 2) && al_eq(op, sym("stp-off")) && (nth(3, ins) == 29)) {
            let r1 = nth(1, ins);
            let r2 = nth(2, ins);
            let boff = al_wrap((nth(4, ins) * 8));
            let m1 = (if (r1 < 31) { map_put(saved_m, r1, boff) } else { saved_m });
            let m2 = (if (r2 < 31) { map_put(m1, r2, al_wrap((boff + 8))) } else { m1 });
            xa_fs_a64_isr_pro(tail(xs), m2, 2)
        } else if ((phase == 2) && al_eq(op, sym("stur-x")) && (nth(2, ins) == 29)) {
            xa_fs_a64_isr_pro(tail(xs), map_put(saved_m, nth(1, ins), nth(3, ins)), 2)
        } else {
            cons(saved_m, xs)
        }
    }
}

/// Walk backward from an AArch64 `(ret)` collecting epilogue restores (`ldp-post`, `mov-rr 31 29`, `ldp-off`, `ldur-x`).
// local
fn xa_fs_a64_isr_epi_restores(rev_prev: Val, seen_ldp: Val, seen_mov: Val, rm: Val) -> Val {
    if rev_prev.is_none() {
        if (al_truthy(&(seen_ldp)) && al_truthy(&(seen_mov))) {
            rm
        } else {
            None
        }
    } else {
        let ins = head(rev_prev);
        let op = head(ins);
        if ((!al_truthy(&(seen_ldp))) &&
            al_eq(op, sym("ldp-post")) &&
            (nth(1, ins) == 29) &&
            (nth(2, ins) == 30) &&
            (nth(3, ins) == 31)) {
            xa_fs_a64_isr_epi_restores(tail(rev_prev), true, None, rm)
        } else if (al_truthy(&(seen_ldp)) && (!al_truthy(&(seen_mov))) && (ins == vec![sym("mov-rr"), 31, 29])) {
            xa_fs_a64_isr_epi_restores(tail(rev_prev), true, true, rm)
        } else if (al_truthy(&(seen_ldp)) &&
            al_truthy(&(seen_mov)) &&
            al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 29)) {
            let r1 = nth(1, ins);
            let r2 = nth(2, ins);
            let boff = al_wrap((nth(4, ins) * 8));
            let m1 = (if (r1 < 31) { map_put(rm, r1, boff) } else { rm });
            let m2 = (if (r2 < 31) { map_put(m1, r2, al_wrap((boff + 8))) } else { m1 });
            xa_fs_a64_isr_epi_restores(tail(rev_prev), true, true, m2)
        } else if (al_truthy(&(seen_ldp)) &&
            al_truthy(&(seen_mov)) &&
            al_eq(op, sym("ldur-x")) &&
            (nth(2, ins) == 29)) {
            xa_fs_a64_isr_epi_restores(tail(rev_prev), true, true, map_put(rm, nth(1, ins), nth(3, ins)))
        } else {
            if (al_truthy(&(seen_ldp)) && al_truthy(&(seen_mov))) {
                rm
            } else {
                None
            }
        }
    }
}

/// Verify every bit in `mask` (excluding x0, x29, x30) is saved and restored at identical byte offset.
// local
fn xa_fs_a64_isr_mask_ok(mask: Val, r: Val, saved_m: Val, restored_m: Val) -> Val {
    if (r >= 29) {
        true
    } else if ((!(r == 0)) && (!((mask & al_wrap((1 << (r & 63)))) == 0))) {
        if (saved_m.contains_key(r) && restored_m.contains_key(r) && (saved_m.get(r) == restored_m.get(r))) {
            xa_fs_a64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)
        } else {
            None
        }
    } else {
        xa_fs_a64_isr_mask_ok(mask, al_wrap((r + 1)), saved_m, restored_m)
    }
}

/// Audit all `(ret)` sites of one AArch64 ISR leaf against its prologue `saved-m` and body `clob` mask.
// local
fn xa_fs_audit_a64_isr_rets(xs: Val, fn_nm: Val, clob: Val, saved_m: Val, rev_prev: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        if al_eq(head(ins), sym("ret")) {
            let rm = xa_fs_a64_isr_epi_restores(rev_prev, None, None, HashMap::new());
            if ((!rm.is_none()) && al_truthy(&(xa_fs_a64_isr_mask_ok(clob, 0, saved_m, rm)))) {
                xa_fs_audit_a64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))
            } else {
                panic!("{}", concat("freestanding MIR audit: AArch64 ISR leaf fails to restore clobbered GPRs before ret in ", fn_nm));
            }
        } else {
            xa_fs_audit_a64_isr_rets(tail(xs), fn_nm, clob, saved_m, cons(ins, rev_prev))
        }
    }
}

/// True when AArch64 instruction `ins` writes memory through `x29` at a byte offset in ISR `soff-m` (or indexed `x29`).
// local
fn xa_fs_a64_clobbers_slot_p(ins: Val, soff_m: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") {
        ((nth(2, ins) == 29) && soff_m.contains_key(nth(3, ins)))
    } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") {
        ((nth(2, ins) == 29) && soff_m.contains_key(al_wrap((nth(3, ins) * 8))))
    } else if __xar_case_k == sym("stp-off") {
        if (nth(3, ins) == 29) {
            {
                let boff = al_wrap((nth(4, ins) * 8));
                (soff_m.contains_key(boff) || soff_m.contains_key(al_wrap((boff + 8))))
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        (nth(2, ins) == 29)
    } else {
        None
    }
}

/// Check AArch64 `sp` (31) and `x29` (29) frame/red-zone bounds for one memory instruction `ins`.
// local
fn xa_fs_a64_check_rz(ins: Val, framed: Val, depth: Val, fn_nm: Val) -> Val {
    let op = head(ins);
    if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") {
            true
        } else {
            None
        }
    })) {
        let b = nth(2, ins);
        let off = nth(3, ins);
        if ((b == 31) && (off < 0)) {
            panic!("{}", concat("freestanding MIR audit: AArch64 red-zone access below sp in ", fn_nm));
        } else if ((b == 29) && ((!al_truthy(&(framed))) || (off < al_wrap((0 - depth))))) {
            panic!("{}", concat("freestanding MIR audit: AArch64 out-of-frame x29 access in ", fn_nm));
        } else {
            true
        }
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") {
            true
        } else {
            None
        }
    })) {
        let b = nth(3, ins);
        let boff = al_wrap((nth(4, ins) * 8));
        if ((b == 31) && (boff < 0)) {
            panic!("{}", concat("freestanding MIR audit: AArch64 negative stp-off/ldp-off on sp in ", fn_nm));
        } else if ((b == 29) && ((!al_truthy(&(framed))) || (boff < al_wrap((0 - depth))))) {
            panic!("{}", concat("freestanding MIR audit: AArch64 out-of-frame x29 stp-off/ldp-off in ", fn_nm));
        } else {
            true
        }
    } else if (al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") {
                true
            } else {
                None
            }
        })) &&
        ((nth(2, ins) == 31) || (nth(2, ins) == 29))) {
        panic!("{}", concat("freestanding MIR audit: AArch64 indexed access on sp/x29 forbidden in ", fn_nm));
    } else {
        true
    }
}

/// Audit one AArch64 leaf's MIR against positive opcode allowlist, x28/x18 bans, sp/x29 red-zone, ISR slots, trap ABI, and targets.
// local
fn xa_fs_audit_a64_fn_loop(xs: Val, fn_nm: Val, loc_m: Val, call_m: Val, isr_p: Val, allow_priv: Val, allow_fp: Val, ext_trap_p: Val, framed: Val, depth: Val, max_depth: Val, clob: Val, soff_m: Val, body_xs: Val) -> Val {
    if xs.is_none() {
        clob
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        let in_body = ((!al_truthy(&(isr_p))) || (body_xs.is_none() || al_eq(xs, body_xs)));
        let next_body = (if (al_truthy(&(isr_p)) && pairp(body_xs) && al_eq(xs, body_xs)) { None } else { body_xs });
        let _op_ok = (if al_truthy(&(xa_fs_a64_op_base_p(op))) { true } else { (if al_truthy(&(xa_fs_a64_op_fp_p(op))) { if (al_truthy(&(allow_fp)) && (!al_truthy(&(isr_p)))) {
            true
        } else {
            panic!("{}", concat("freestanding MIR audit: AArch64 FP/SIMD op forbidden in ", fn_nm))
        } } else { (if al_truthy(&(xa_fs_a64_priv_ok_p(ins))) { if al_truthy(&(allow_priv)) {
            true
        } else {
            panic!("{}", concat("freestanding MIR audit: privileged AArch64 op ", concat(op.to_string(), concat(" requires --allow-priv-isa in ", fn_nm))))
        } } else { panic!("{}", concat("freestanding MIR audit: disallowed AArch64 opcode ", concat(op.to_string(), concat(" in ", fn_nm)))) }) }) });
        let gops = xa_fs_a64_gpr_ops(ins);
        let _x28 = if al_truthy(&(xa_fs_int_in_p(gops, 28))) {
            panic!("{}", concat("freestanding MIR audit: TC register x28 forbidden in ", fn_nm))
        } else {
            true
        };
        let _x18 = if (al_truthy(&(isr_p)) && al_truthy(&(xa_fs_int_in_p(gops, 18)))) {
            panic!("{}", concat("freestanding MIR audit: x18 forbidden in (attrs isr) leaf ", fn_nm))
        } else {
            true
        };
        let framed1 = (if al_truthy(&(framed)) { framed } else { (ins == vec![sym("mov-rr"), 29, 31]) });
        let depth1 = (if (ins == vec![sym("mov-rr"), 29, 31]) { 0 } else { (if ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) &&
            (nth(1, ins) == 31) &&
            (nth(2, ins) == 31)) { al_wrap((depth + (if al_eq(op, sym("sub-i12")) { al_wrap((nth(3, ins) << 12)) } else { nth(3, ins) }))) } else { (if ((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
            (nth(1, ins) == 31) &&
            (nth(2, ins) == 31)) { {
            let d = (if al_eq(op, sym("add-i12")) { al_wrap((nth(3, ins) << 12)) } else { nth(3, ins) });
            if (depth >= d) {
                al_wrap((depth - d))
            } else {
                0
            }
        } } else { (if (ins == vec![sym("mov-rr"), 31, 29]) { 0 } else { depth }) }) }) });
        let md1 = (if (depth1 > max_depth) { depth1 } else { max_depth });
        let _rz = xa_fs_a64_check_rz(ins, framed1, md1, fn_nm);
        let _isrw = if (al_truthy(&(isr_p)) &&
                al_truthy(&(in_body)) &&
                al_truthy(&(xa_fs_a64_clobbers_slot_p(ins, soff_m)))) {
            panic!("{}", concat("freestanding MIR audit: AArch64 ISR body overwrites saved GPR slot in ", fn_nm))
        } else {
            true
        };
        let _tgt = {
            let __xar_case_k = op;
            if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
                if (loc_m.contains_key(nth(1, ins)) ||
                    ((!al_truthy(&(ext_trap_p))) && (nth(1, ins) == "rt_prim_oob"))) {
                    true
                } else {
                    panic!("{}", concat("freestanding MIR audit: disallowed AArch64 branch target ", concat((nth(1, ins)).to_string(), concat(" in ", fn_nm))));
                }
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
                if (loc_m.contains_key(nth(2, ins)) ||
                    ((!al_truthy(&(ext_trap_p))) && (nth(2, ins) == "rt_prim_oob"))) {
                    true
                } else {
                    panic!("{}", concat("freestanding MIR audit: disallowed AArch64 cond-branch target ", concat((nth(2, ins)).to_string(), concat(" in ", fn_nm))));
                }
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
                if (loc_m.contains_key(nth(3, ins)) ||
                    ((!al_truthy(&(ext_trap_p))) && (nth(3, ins) == "rt_prim_oob"))) {
                    true
                } else {
                    panic!("{}", concat("freestanding MIR audit: disallowed AArch64 tbz/tbnz target ", concat((nth(3, ins)).to_string(), concat(" in ", fn_nm))));
                }
            } else if __xar_case_k == sym("bl") {
                let t0 = nth(1, ins);
                if (!call_m.contains_key(t0)) {
                    panic!("{}", concat("freestanding MIR audit: disallowed AArch64 bl target ", concat(t0.to_string(), concat(" in ", fn_nm))));
                } else if (al_truthy(&(ext_trap_p)) && (t0 == "rt_prim_oob")) {
                    if (pairp(r1) && (head(r1) == vec![sym("brk"), 0])) {
                        true
                    } else {
                        panic!("{}", concat("freestanding MIR audit: external bl rt_prim_oob missing trailing (brk 0) in ", fn_nm));
                    }
                } else {
                    true
                }
            } else {
                true
            }
        };
        let clob1 = xa_fs_add_reg_bits(xa_fs_a64_def_gprs(ins), clob);
        xa_fs_audit_a64_fn_loop(r1, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, framed1, depth1, md1, clob1, soff_m, next_body)
    }
}

/// Audit all AArch64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
// local
fn xa_fs_audit_a64_mir(irs: Val, leaves: Val, call_m: Val, allow_priv: Val, allow_fp: Val, ext_trap_p: Val) -> Val {
    if (irs.is_none() && leaves.is_none()) {
        true
    } else if (irs.is_none() || leaves.is_none()) {
        panic!("{}", "freestanding MIR audit: AArch64 compiled leaf count does not match source leaf metadata");
    } else {
        let ir = head(irs);
        let lf = head(leaves);
        let fn_nm = nth(0, lf);
        let isr_p = nth(4, lf);
        let _pair = if (pairp(ir) && al_eq(head(head(ir)), sym("lbl")) && (nth(1, head(ir)) == fn_nm)) {
            true
        } else {
            panic!("{}", concat("freestanding MIR audit: AArch64 leaf entry label mismatch for ", fn_nm))
        };
        let loc_m = xa_fs_a64_local_lbls(ir, HashMap::new());
        let pro = (if al_truthy(&(isr_p)) { xa_fs_a64_isr_pro(ir, HashMap::new(), 0) } else { None });
        let saved_m = (if al_truthy(&(isr_p)) { head(pro) } else { HashMap::new() });
        let soff_m = if al_truthy(&(isr_p)) {
            xa_fs_saved_off_set(map_keys(saved_m), saved_m, HashMap::new())
        } else {
            HashMap::new()
        };
        let body_xs = (if al_truthy(&(isr_p)) { tail(pro) } else { None });
        let clob = xa_fs_audit_a64_fn_loop(ir, fn_nm, loc_m, call_m, isr_p, allow_priv, allow_fp, ext_trap_p, None, 0, 0, 0, soff_m, body_xs);
        let _isr = if (!al_truthy(&(isr_p))) {
            true
        } else {
            xa_fs_audit_a64_isr_rets(ir, fn_nm, clob, saved_m, None)
        };
        xa_fs_audit_a64_mir(tail(irs), tail(leaves), call_m, allow_priv, allow_fp, ext_trap_p)
    }
}

/// Mandatory strict positive final-MIR audit for both x86-64 and AArch64 freestanding targets.
pub fn xa_fs_audit_mir(irs: Val, leaves: Val, isa: Val, call_m: Val, allow_priv: Val, allow_fp: Val, ext_trap_p: Val) -> Val {
    if (isa == "x86-64") {
        xa_fs_audit_x64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p)
    } else {
        xa_fs_audit_a64_mir(irs, leaves, call_m, allow_priv, allow_fp, ext_trap_p)
    }
}

/// Strip backend alignment directives from an x86-64 leaf IR list, keeping only the FIRST internal `(51)` (`align16`,
/// downgrading `(191)` to `(51)`) after the leaf entry label when `keep-a16` is true (`-O2` with `--leaf-align >= 16`).
// local
fn xa_fs_x64_strip_align(xs: Val, keep_a16: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 50) {
            xa_fs_x64_strip_align(tail(xs), keep_a16, acc)
        } else if ((op == 51) || (op == 191)) {
            if (al_truthy(&(keep_a16)) && pairp(acc)) {
                xa_fs_x64_strip_align(tail(xs), None, cons(vec![51], acc))
            } else {
                xa_fs_x64_strip_align(tail(xs), keep_a16, acc)
            }
        } else {
            xa_fs_x64_strip_align(tail(xs), keep_a16, cons(ins, acc))
        }
    }
}

/// Return the first x86-64 MIR instruction in `xs` that is not a flag-non-reading label/move/load/lea/pop/shift, or `nil`.
// local
fn xa_fs_x64_next_real(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let op = head(head(xs));
        if ((op == 0) ||
            (op == 1) ||
            (op == 2) ||
            (op == 4) ||
            (op == 14) ||
            (op == 19) ||
            (op == 34) ||
            (op == 35) ||
            (op == 36) ||
            (op == 57) ||
            (op == 58) ||
            (op == 67) ||
            (op == 141) ||
            (op == 148)) {
            xa_fs_x64_next_real(tail(xs))
        } else {
            head(xs)
        }
    }
}

/// True when x86-64 MIR instruction `ins` unconditionally overwrites arithmetic flags or returns (`21`).
/// Shifts are excluded because a 0-count shift leaves EFLAGS unchanged.
// local
fn xa_fs_x64_flags_dead_p(ins: Val) -> Val {
    if ins.is_none() {
        None
    } else {
        let op = head(ins);
        (
            (op == 10) ||
            (
                (op == 11) ||
                (
                    (op == 12) ||
                    (
                        (op == 13) ||
                        (
                            (op == 21) ||
                            (
                                (op == 22) ||
                                (
                                    (op == 23) ||
                                    ((op == 24) || ((op == 26) || ((op == 27) || ((op == 28) || ((op == 31) || (op == 77))))))
                                )
                            )
                        )
                    )
                )
            )
        )
    }
}

/// Strength-reduce `(77 d s 10) (23 d r)` -> two 1-cycle `lea-sib`s, fold `(14 t r disp) (187 d1 b1 t) (187 t b2 t)` ->
/// direct displaced SIB loads (when folded disp fits signed imm32), fold `(35 r 3) (34 r 3)` -> `(31 r -8)`,
/// `(34 r 1) (12 r 1)` -> `(148 r r r 0 -1)`, shrink `(31 r 255)` -> `(141 r)`, and `(33 r -1)` -> `(62 r)` when flags dead.
// local
fn xa_fs_x64_peep_mul10(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        al_truthy(&({
            let i0 = head(xs);
            let i1 = nth(1, xs);
            let i2 = nth(2, xs);
            if (head(i0) == 14) {
                if (head(i1) == 187) {
                    if (head(i2) == 187) {
                        if (nth(3, i1) == nth(1, i0)) {
                            if (nth(3, i2) == nth(1, i0)) {
                                if (nth(1, i2) == nth(1, i0)) {
                                    if (!(nth(2, i1) == nth(1, i0))) {
                                        if (!(nth(2, i2) == nth(1, i0))) {
                                            if (!(nth(1, i1) == nth(1, i0))) {
                                                if (!(nth(1, i1) == nth(2, i0))) {
                                                    if (!(nth(2, i0) == nth(1, i0))) {
                                                        if (!(nth(2, i0) == 4)) {
                                                            {
                                                                let dp = nth(3, i0);
                                                                if al_truthy(&(xa_air_opt_kb_imm32_p((xa_idx_disp(i1) + dp)))) {
                                                                    xa_air_opt_kb_imm32_p((xa_idx_disp(i2) + dp))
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
        }))) {
        let i0 = head(xs);
        let i1 = nth(1, xs);
        let i2 = nth(2, xs);
        let treg = nth(1, i0);
        let r = nth(2, i0);
        let dp = nth(3, i0);
        let d1 = (xa_idx_disp(i1) + dp);
        let d2 = (xa_idx_disp(i2) + dp);
        xa_fs_x64_peep_mul10(tail(tail(tail(xs))), cons(vec![187, treg, nth(2, i2), r, d2], cons(vec![187, nth(1, i1), nth(2, i1), r, d1], acc)))
    } else if (pairp(tail(xs)) &&
        al_truthy(&({
            let i0 = head(xs);
            let i1 = nth(1, xs);
            if (head(i0) == 77) {
                if (nth(3, i0) == 10) {
                    if (head(i1) == 23) {
                        if (nth(1, i1) == nth(1, i0)) {
                            if (!(nth(1, i0) == 4)) {
                                if (!(nth(2, i0) == 4)) {
                                    if (!(nth(2, i1) == nth(1, i0))) {
                                        xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail(xs))))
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
        }))) {
        let i0 = head(xs);
        let i1 = nth(1, xs);
        let d = nth(1, i0);
        let s = nth(2, i0);
        let r = nth(2, i1);
        xa_fs_x64_peep_mul10(tail(tail(xs)), cons(vec![148, d, r, d, 1, 0], cons(vec![148, d, s, s, 2, 0], acc)))
    } else if (pairp(tail(xs)) &&
        al_truthy(&({
            let i0 = head(xs);
            let i1 = nth(1, xs);
            if (head(i0) == 35) {
                if (head(i1) == 34) {
                    if (nth(1, i0) == nth(1, i1)) {
                        if (nth(2, i0) == 3) {
                            if (nth(2, i1) == 3) {
                                xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail(xs))))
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
        }))) {
        xa_fs_x64_peep_mul10(tail(tail(xs)), cons(vec![31, nth(1, head(xs)), -8], acc))
    } else if (pairp(tail(xs)) &&
        al_truthy(&({
            let i0 = head(xs);
            let i1 = nth(1, xs);
            if (head(i0) == 34) {
                if (head(i1) == 12) {
                    if (nth(1, i0) == nth(1, i1)) {
                        if (nth(2, i0) == 1) {
                            if (nth(2, i1) == 1) {
                                if (!(nth(1, i0) == 4)) {
                                    xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail(xs))))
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
        }))) {
        let r = nth(1, head(xs));
        xa_fs_x64_peep_mul10(tail(tail(xs)), cons(vec![148, r, r, r, 0, -1], acc))
    } else if ((((head(head(xs)) == 28) && (nth(1, head(xs)) == nth(2, head(xs)))) ||
            ((head(head(xs)) == 10) && (nth(2, head(xs)) == 0))) &&
        (xa_list_len(xs) >= 8) &&
        al_truthy(&({
            let r = nth(1, head(xs));
            let i1 = nth(1, xs);
            let i2 = nth(2, xs);
            let i3 = nth(3, xs);
            let i4 = nth(4, xs);
            let i5 = nth(5, xs);
            let i6 = nth(6, xs);
            let tail7 = tail(tail(tail(tail(tail(tail(tail(xs)))))));
            let i7 = head(tail7);
            if (head(i1) == 140) {
                if ((nth(1, i1) == "ne") || (nth(1, i1) == "nz")) {
                    if (nth(2, i1) == r) {
                        if (head(i2) == 141) {
                            if (nth(1, i2) == r) {
                                if (head(i3) == 1) {
                                    if (!(nth(1, i3) == r)) {
                                        if (!(nth(2, i3) == r)) {
                                            if (head(i4) == 61) {
                                                if (nth(1, i4) == nth(1, i3)) {
                                                    if (((head(i5) == 28) && (nth(1, i5) == r) && (nth(2, i5) == r)) ||
                                                            ((head(i5) == 10) && (nth(1, i5) == r) && (nth(2, i5) == 0))) {
                                                        if (head(i6) == 1) {
                                                            if (nth(1, i6) == r) {
                                                                if (!(nth(2, i6) == r)) {
                                                                    if pairp(i7) {
                                                                        if (head(i7) == 76) {
                                                                            if ((nth(1, i7) == "e") || (nth(1, i7) == "ne") || (nth(1, i7) == "z") || (nth(1, i7) == "nz")) {
                                                                                xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(tail7)))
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
            } else {
                None
            }
        }))) {
        xa_fs_x64_peep_mul10(tail(tail(tail(xs))), acc)
    } else if ((head(head(xs)) == 31) &&
        (nth(2, head(xs)) == 255) &&
        al_truthy(&(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(xs)))))) {
        xa_fs_x64_peep_mul10(tail(xs), cons(vec![141, nth(1, head(xs))], acc))
    } else if ((head(head(xs)) == 33) &&
        (nth(2, head(xs)) == -1) &&
        al_truthy(&(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(tail(xs)))))) {
        xa_fs_x64_peep_mul10(tail(xs), cons(vec![62, nth(1, head(xs))], acc))
    } else {
        xa_fs_x64_peep_mul10(tail(xs), cons(head(xs), acc))
    }
}

/// True when instruction list `xs` begins with a cold inline OOB trap stub `[(18 5)(1 5 4)|(12 4 8)] (9 "rt_prim_oob") (75)`.
/// Returns the tail after `(75)`, or `'no` when `xs` is not a pure trap stub.
// local
fn xa_fs_x64_oob_stub_tail(xs: Val) -> Val {
    if (pairp(xs) &&
        pairp(tail(xs)) &&
        (head(xs) == vec![9, "rt_prim_oob"]) &&
        (nth(1, xs) == vec![75])) {
        tail(tail(xs))
    } else if (pairp(xs) &&
        pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        (head(xs) == vec![12, 4, 8]) &&
        (nth(1, xs) == vec![9, "rt_prim_oob"]) &&
        (nth(2, xs) == vec![75])) {
        tail(tail(tail(xs)))
    } else if (pairp(xs) &&
        pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        pairp(tail(tail(tail(xs)))) &&
        (head(xs) == vec![18, 5]) &&
        (nth(1, xs) == vec![1, 5, 4]) &&
        (nth(2, xs) == vec![9, "rt_prim_oob"]) &&
        (nth(3, xs) == vec![75])) {
        tail(tail(tail(tail(xs))))
    } else {
        sym("no")
    }
}

/// Collect local label -> `'oob` for every cold OOB trap stub block (only valid when inline trap mode is active).
// local
fn xa_fs_x64_find_oob_lbls(xs: Val, prev_term: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_truthy(&(prev_term)) &&
            (op == 0) &&
            numberp(nth(1, ins)) &&
            (!(al_eq(xa_fs_x64_oob_stub_tail(r1), sym("no"))))) {
            xa_fs_x64_find_oob_lbls(xa_fs_x64_oob_stub_tail(r1), true, map_put(m, nth(1, ins), true))
        } else {
            xa_fs_x64_find_oob_lbls(r1, ((op == 7) || ((op == 8) || ((op == 21) || (op == 75)))), m)
        }
    }
}

/// Retarget branches to OOB stub labels in `oob-m` directly to `"rt_prim_oob"` (using rel32 opcodes 5/7) and drop stubs.
// local
fn xa_fs_x64_fold_inline_oob(xs: Val, oob_m: Val, prev_term: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_truthy(&(prev_term)) &&
            (op == 0) &&
            numberp(nth(1, ins)) &&
            oob_m.contains_key(nth(1, ins))) {
            xa_fs_x64_fold_inline_oob(xa_fs_x64_oob_stub_tail(r1), oob_m, true, acc)
        } else if (((op == 5) || (op == 6)) && oob_m.contains_key(nth(2, ins))) {
            xa_fs_x64_fold_inline_oob(r1, oob_m, None, cons(vec![5, nth(1, ins), "rt_prim_oob"], acc))
        } else if (((op == 7) || (op == 8)) && oob_m.contains_key(nth(1, ins))) {
            xa_fs_x64_fold_inline_oob(r1, oob_m, true, cons(vec![7, "rt_prim_oob"], acc))
        } else {
            xa_fs_x64_fold_inline_oob(r1, oob_m, ((op == 7) || ((op == 8) || ((op == 21) || (op == 75)))), cons(ins, acc))
        }
    }
}

/// Extract a 1..10-instruction return stub ending in `(21)` (`ret`) as `(stub-list . tail)`, or `nil` if not a short stub.
// local
fn xa_fs_x64_ret_stub(xs: Val, k: Val, acc: Val) -> Val {
    if (xs.is_none() || (k > 10)) {
        None
    } else if (head(xs) == vec![21]) {
        cons(reverse(cons(vec![21], acc)), tail(xs))
    } else if al_truthy(&({
        let op = head(head(xs));
        (
            (op == 0) ||
            ((op == 5) || ((op == 6) || ((op == 7) || ((op == 8) || ((op == 9) || (op == 75))))))
        )
    })) {
        None
    } else {
        xa_fs_x64_ret_stub(tail(xs), al_wrap((k + 1)), cons(head(xs), acc))
    }
}

/// Collect duplicate short return-stub labels into `dup-m` (`dup-lbl -> first-lbl`) for tail-merging.
/// Fallthrough stubs may serve as canonical targets (`seen-m`); only unreachable-predecessor duplicates are dropped.
// local
fn xa_fs_x64_find_dup_rets(xs: Val, prev_term: Val, seen_m: Val, dup_m: Val) -> Val {
    if xs.is_none() {
        dup_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 0) && numberp(nth(1, ins))) {
            let st = xa_fs_x64_ret_stub(r1, 0, None);
            if st.is_none() {
                xa_fs_x64_find_dup_rets(r1, None, seen_m, dup_m)
            } else {
                let key = format_sexp(head(st));
                let lbl = nth(1, ins);
                if (al_truthy(&(prev_term)) && seen_m.contains_key(key)) {
                    xa_fs_x64_find_dup_rets(tail(st), true, seen_m, map_put(dup_m, lbl, seen_m.get(key)))
                } else if (!seen_m.contains_key(key)) {
                    xa_fs_x64_find_dup_rets(tail(st), true, map_put(seen_m, key, lbl), dup_m)
                } else {
                    xa_fs_x64_find_dup_rets(tail(st), true, seen_m, dup_m)
                }
            }
        } else {
            xa_fs_x64_find_dup_rets(r1, ((op == 7) || ((op == 8) || ((op == 21) || (op == 75)))), seen_m, dup_m)
        }
    }
}

/// Rewrite jumps/jccs targeting duplicate return stubs in `dup-m` to their canonical label and drop the duplicate stubs.
// local
fn xa_fs_x64_merge_dup_rets(xs: Val, dup_m: Val, prev_term: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_truthy(&(prev_term)) &&
            (op == 0) &&
            numberp(nth(1, ins)) &&
            dup_m.contains_key(nth(1, ins))) {
            let st = xa_fs_x64_ret_stub(r1, 0, None);
            xa_fs_x64_merge_dup_rets((if st.is_none() { r1 } else { tail(st) }), dup_m, true, acc)
        } else if (((op == 5) || (op == 6)) && dup_m.contains_key(nth(2, ins))) {
            xa_fs_x64_merge_dup_rets(r1, dup_m, None, cons(vec![5, nth(1, ins), dup_m.get(nth(2, ins))], acc))
        } else if (((op == 7) || (op == 8)) && dup_m.contains_key(nth(1, ins))) {
            let tgt = dup_m.get(nth(1, ins));
            if (pairp(r1) && (head(head(r1)) == 0) && (nth(1, head(r1)) == tgt)) {
                xa_fs_x64_merge_dup_rets(r1, dup_m, None, acc)
            } else {
                xa_fs_x64_merge_dup_rets(r1, dup_m, true, cons(vec![7, tgt], acc))
            }
        } else {
            xa_fs_x64_merge_dup_rets(r1, dup_m, ((op == 7) || ((op == 8) || ((op == 21) || (op == 75)))), cons(ins, acc))
        }
    }
}

/// Find the maximum integer local label in `xs` (so synthetic labels for fallthrough return-stub merging never collide).
// local
fn xa_fs_x64_max_lbl(xs: Val, mx: Val) -> Val {
    if xs.is_none() {
        mx
    } else {
        let ins = head(xs);
        xa_fs_x64_max_lbl(tail(xs), if ((head(ins) == 0) && numberp(nth(1, ins)) && (nth(1, ins) > mx)) {
            nth(1, ins)
        } else {
            mx
        })
    }
}

/// Find the maximum integer local label across all x86-64 leaf IR lists in `irs`.
// local
fn xa_fs_x64_max_lbl_all(irs: Val, mx: Val) -> Val {
    if irs.is_none() {
        mx
    } else {
        xa_fs_x64_max_lbl_all(tail(irs), xa_fs_x64_max_lbl(head(irs), mx))
    }
}

/// Insert synthetic labels before unlabeled 1..3-instruction fallthrough return stubs after conditional branches
/// so duplicate labeled return stubs can tail-merge into them; returns `(cons rewritten-ir next-lbl)`.
// local
fn xa_fs_x64_label_fallthrough_rets(xs: Val, next_lbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), next_lbl)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((op == 5) || (op == 6)) &&
            pairp(r1) &&
            (!(head(head(r1)) == 0)) &&
            (!((xa_fs_x64_ret_stub(r1, 0, None)).is_none()))) {
            xa_fs_x64_label_fallthrough_rets(r1, al_wrap((next_lbl + 1)), cons(vec![0, next_lbl], cons(ins, acc)))
        } else {
            xa_fs_x64_label_fallthrough_rets(r1, next_lbl, cons(ins, acc))
        }
    }
}

/// True when x86-64 MIR opcode `op` is a pure register/ALU op safe to inline across a 1..2-insn jmp trampoline.
// local
fn xa_fs_x64_tramp_op_p(op: Val) -> Val {
    (
        (op == 1) ||
        (
            (op == 4) ||
            (
                (op == 11) ||
                (
                    (op == 12) ||
                    (
                        (op == 14) ||
                        (
                            (op == 23) ||
                            (
                                (op == 24) ||
                                (
                                    (op == 25) ||
                                    ((op == 26) || ((op == 27) || ((op == 31) || ((op == 32) || ((op == 33) || (op == 163))))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when `l` is a local intra-leaf MIR label (integer or non-entry/non-trap string).
// local
fn xa_fs_x64_loc_lbl_p(l: Val, entry: Val) -> Val {
    (numberp(l) || (stringp(l) && ((!(l == entry)) && (!(l == "rt_prim_oob")))))
}

/// Match 1..2 pure ops followed by `(7|8 L2)` after label `lbl`, returning `(ops-list . L2)` or `nil`.
// local
fn xa_fs_x64_tramp_body(xs: Val, lbl: Val, entry: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n > 2)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((n > 0) &&
            ((op == 7) || (op == 8)) &&
            al_truthy(&(xa_fs_x64_loc_lbl_p(nth(1, ins), entry))) &&
            (!(nth(1, ins) == lbl))) {
            cons(reverse(acc), nth(1, ins))
        } else if al_truthy(&(xa_fs_x64_tramp_op_p(op))) {
            xa_fs_x64_tramp_body(tail(xs), lbl, entry, al_wrap((n + 1)), cons(ins, acc))
        } else {
            None
        }
    }
}

/// Collect local labels `L -> (ops . L2)` that are 1..2-instruction unconditional-jump trampolines.
// local
fn xa_fs_x64_find_tramps(xs: Val, entry: Val, tm: Val) -> Val {
    if xs.is_none() {
        tm
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((head(ins) == 0) && al_truthy(&(xa_fs_x64_loc_lbl_p(nth(1, ins), entry)))) {
            let tb = xa_fs_x64_tramp_body(r1, nth(1, ins), entry, 0, None);
            xa_fs_x64_find_tramps(r1, entry, (if tb.is_none() { tm } else { map_put(tm, nth(1, ins), tb) }))
        } else {
            xa_fs_x64_find_tramps(r1, entry, tm)
        }
    }
}

/// Inline 1..2-instruction jmp trampolines at `(7|8 L)` sites so double-jump chains collapse to one jump.
// local
fn xa_fs_x64_thread_jmps(xs: Val, tm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((op == 7) || (op == 8)) && tm.contains_key(nth(1, ins))) {
            let tb = tm.get(nth(1, ins));
            let ops = head(tb);
            let tgt = tail(tb);
            xa_fs_x64_thread_jmps(r1, tm, cons(vec![7, tgt], xa_rev_prepend(ops, acc)))
        } else {
            xa_fs_x64_thread_jmps(r1, tm, cons(ins, acc))
        }
    }
}

/// Collect loop-latch labels `L_lat -> (cmp-ins cc L_body L_exit)` where `(0 L_lat)` is `(cmp/test); (jcc L_body); (0 L_exit)`.
// local
fn xa_fs_x64_find_latches(xs: Val, entry: Val, lm: Val) -> Val {
    if xs.is_none() {
        lm
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((head(ins) == 0) &&
            al_truthy(&(xa_fs_x64_loc_lbl_p(nth(1, ins), entry))) &&
            pairp(r1) &&
            pairp(tail(r1)) &&
            pairp(tail(tail(r1)))) {
            let cins = head(r1);
            let cop = head(cins);
            let jins = head(tail(r1));
            let jop = head(jins);
            let eins = head(tail(tail(r1)));
            if (((cop == 10) || (cop == 22) || (cop == 28)) &&
                ((jop == 5) || (jop == 6)) &&
                al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, jins)))) &&
                al_truthy(&(xa_fs_x64_loc_lbl_p(nth(2, jins), entry))) &&
                (head(eins) == 0) &&
                al_truthy(&(xa_fs_x64_loc_lbl_p(nth(1, eins), entry)))) {
                xa_fs_x64_find_latches(r1, entry, map_put(lm, nth(1, ins), vec![cins, nth(1, jins), nth(2, jins), nth(1, eins)]))
            } else {
                xa_fs_x64_find_latches(r1, entry, lm)
            }
        } else {
            xa_fs_x64_find_latches(r1, entry, lm)
        }
    }
}

/// Return the local label of the first non-alignment instruction in `xs` if it is `(0 L)`, else `nil`.
// local
fn xa_fs_x64_next_lbl(xs: Val, entry: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let op = head(head(xs));
        if ((op == 50) || (op == 51) || (op == 191)) {
            xa_fs_x64_next_lbl(tail(xs), entry)
        } else if ((op == 0) && al_truthy(&(xa_fs_x64_loc_lbl_p(nth(1, head(xs)), entry)))) {
            nth(1, head(xs))
        } else {
            None
        }
    }
}

/// Invert top-tested loop entry `(7|8 L_lat)` immediately before `[align] (0 L_body)` into `cmp; (5 inv-cc L_exit)` fallthrough.
// local
fn xa_fs_x64_invert_prehead(xs: Val, entry: Val, lm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((op == 7) || (op == 8)) && lm.contains_key(nth(1, ins))) {
            let lat = lm.get(nth(1, ins));
            let nl = xa_fs_x64_next_lbl(r1, entry);
            if ((!nl.is_none()) && (nl == nth(2, lat))) {
                xa_fs_x64_invert_prehead(r1, entry, lm, cons(vec![5, xa_be_x64_invert_cc(nth(1, lat)), nth(3, lat)], cons(nth(0, lat), acc)))
            } else {
                xa_fs_x64_invert_prehead(r1, entry, lm, cons(ins, acc))
            }
        } else {
            xa_fs_x64_invert_prehead(r1, entry, lm, cons(ins, acc))
        }
    }
}

/// Apply freestanding `-O2` x86-64 MIR cleanup using module-unique `next-lbl`; returns `(cons cleaned-ir next-lbl')`.
// local
fn xa_fs_x64_o2_clean(ir: Val, ext_trap_p: Val, next_lbl: Val) -> Val {
    let a = xa_fs_x64_peep_mul10(ir, None);
    let b = if al_truthy(&(ext_trap_p)) {
        a
    } else {
        {
            let om = xa_fs_x64_find_oob_lbls(a, None, HashMap::new());
            if (om.len() == 0) {
                a
            } else {
                xa_fs_x64_fold_inline_oob(a, om, None, None)
            }
        }
    };
    let lr = xa_fs_x64_label_fallthrough_rets(b, next_lbl, None);
    let b1 = head(lr);
    let nl1 = tail(lr);
    let dm = xa_fs_x64_find_dup_rets(b1, None, HashMap::new(), HashMap::new());
    if (dm.len() == 0) {
        cons(b, next_lbl)
    } else {
        cons(xa_fs_x64_merge_dup_rets(b1, dm, None, None), nl1)
    }
}

/// Run post-strip `-O2` jump-trampoline threading and top-tested loop-preheader inversion on normalized x86-64 MIR.
// local
fn xa_fs_x64_o2_post_norm(ir: Val) -> Val {
    let entry = (if (pairp(ir) && (head(head(ir)) == 0)) { nth(1, head(ir)) } else { "" });
    let tm = xa_fs_x64_find_tramps(ir, entry, HashMap::new());
    let a = (if (tm.len() == 0) { ir } else { xa_fs_x64_thread_jmps(ir, tm, None) });
    let lm = xa_fs_x64_find_latches(a, entry, HashMap::new());
    if (lm.len() == 0) {
        a
    } else {
        xa_fs_x64_invert_prehead(a, entry, lm, None)
    }
}

/// Peephole, preserve call-traps under `ext-trap-p`, strip disallowed internal alignments, and relax each x86-64 leaf
/// independently using module-unique synthetic labels (never colliding across leaves in `--emit-mir`).
// local
fn xa_fs_x64_prep_leaves(irs: Val, cmod: Val, o2_p: Val, ext_trap_p: Val, leaf_align: Val, next_lbl: Val, acc: Val) -> Val {
    if irs.is_none() {
        reverse(acc)
    } else {
        let ir0 = head(irs);
        let cr = if al_truthy(&(o2_p)) {
            xa_fs_x64_o2_clean(xa_peephole_o2(ir0), ext_trap_p, next_lbl)
        } else {
            cons(xa_peephole_for_mod(ir0, cmod), next_lbl)
        };
        let ir1 = head(cr);
        let nl1 = tail(cr);
        let keep_a16 = (if al_truthy(&(o2_p)) { (leaf_align >= 16) } else { None });
        let ir2a = xa_be_x64_peep_keep_call_trap(xa_fs_x64_strip_align(xa_norm_insts(ir1), keep_a16, None), ext_trap_p);
        let ir2 = (if al_truthy(&(o2_p)) { xa_fs_x64_o2_post_norm(ir2a) } else { ir2a });
        let rel = xa_relax_code_chunk(ir2, 0, 0, None);
        xa_fs_x64_prep_leaves(tail(irs), cmod, o2_p, ext_trap_p, leaf_align, nl1, cons(cons(nth(0, rel), nth(2, rel)), acc))
    }
}

/// Strip all backend alignment directives (`align8`/`align16`/`align32`) from an AArch64 leaf IR list.
// local
fn xa_fs_a64_strip_align(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let op = head(head(xs));
        if (al_eq(op, sym("align8")) || al_eq(op, sym("align16")) || al_eq(op, sym("align32"))) {
            xa_fs_a64_strip_align(tail(xs), acc)
        } else {
            xa_fs_a64_strip_align(tail(xs), cons(head(xs), acc))
        }
    }
}

/// Return actual encoded byte length of one AArch64 MIR instruction (`0` for `lbl`, `8` for `*-far` branches, `4` otherwise).
// local
fn xa_fs_a64_inst_size(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("lbl") {
        0
    } else if __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        8
    } else {
        4
    }
}

/// Sum exact byte lengths of all instructions in an AArch64 leaf IR list.
// local
fn xa_fs_a64_inst_bytes(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_fs_a64_inst_bytes(tail(xs), al_wrap((acc + xa_fs_a64_inst_size(head(xs)))))
    }
}

/// Prepare AArch64 leaves by stripping internal alignment directives and recording exact non-padded byte sizes.
// local
fn xa_fs_a64_prep_leaves(irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        reverse(acc)
    } else {
        let ir1 = xa_fs_a64_strip_align(head(irs), None);
        xa_fs_a64_prep_leaves(tail(irs), cons(cons(xa_fs_a64_inst_bytes(ir1, 0), ir1), acc))
    }
}

/// True when any instruction in `irs` (list of leaf IR lists) references `"rt_prim_oob"`.
// local
fn xa_fs_ir_uses_oob_p(xs: Val, is_x64: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let hit = if al_truthy(&(is_x64)) {
            (
                (((op == 5) || (op == 6)) && (nth(2, ins) == "rt_prim_oob")) ||
                (((op == 7) || ((op == 8) || (op == 9))) && (nth(1, ins) == "rt_prim_oob"))
            )
        } else {
            {
                let __xar_case_k = op;
                if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") {
                    (nth(1, ins) == "rt_prim_oob")
                } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
                    (nth(2, ins) == "rt_prim_oob")
                } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
                    (nth(3, ins) == "rt_prim_oob")
                } else {
                    None
                }
            }
        };
        if al_truthy(&(hit)) {
            true
        } else {
            xa_fs_ir_uses_oob_p(tail(xs), is_x64)
        }
    }
}

/// Scan all leaf IR lists for any `"rt_prim_oob"` reference.
// local
fn xa_fs_any_oob_p(prepped: Val, is_x64: Val) -> Val {
    if prepped.is_none() {
        None
    } else if al_truthy(&(xa_fs_ir_uses_oob_p(tail(head(prepped)), is_x64))) {
        true
    } else {
        xa_fs_any_oob_p(tail(prepped), is_x64)
    }
}

/// Build `k` consecutive AArch64 `(nop)` instructions onto `acc`.
// local
fn xa_fs_a64_nops(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_fs_a64_nops(al_wrap((k - 1)), cons(vec![sym("nop")], acc))
    }
}

/// Shift integer local labels in an x86-64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
// local
fn xa_fs_x64_shift_lbls(xs: Val, base: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ins1 = (if (((op == 0) || (op == 7) || (op == 8)) && numberp(nth(1, ins))) { vec![op, al_wrap((nth(1, ins) + base))] } else { (if (((op == 5) || (op == 6)) && numberp(nth(2, ins))) { vec![op, nth(1, ins), al_wrap((nth(2, ins) + base))] } else { ins }) });
        xa_fs_x64_shift_lbls(tail(xs), base, cons(ins1, acc))
    }
}

/// Shift integer local labels in an AArch64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
// local
fn xa_fs_a64_shift_lbls(xs: Val, base: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ins1 = {
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
                if numberp(nth(1, ins)) {
                    vec![op, al_wrap((nth(1, ins) + base))]
                } else {
                    ins
                }
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") {
                if numberp(nth(2, ins)) {
                    vec![op, nth(1, ins), al_wrap((nth(2, ins) + base))]
                } else {
                    ins
                }
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
                if numberp(nth(3, ins)) {
                    vec![op, nth(1, ins), nth(2, ins), al_wrap((nth(3, ins) + base))]
                } else {
                    ins
                }
            } else {
                ins
            }
        };
        xa_fs_a64_shift_lbls(tail(xs), base, cons(ins1, acc))
    }
}

/// Concatenate prepped leaves with exact inter-leaf NOP padding for `leaf-align`; returns `(list flat-ir layout-list total-sz)`.
/// Each layout entry is `(list raw-nm mir-nm emit-nm start-off exact-sz abi-words isr-p priv-p)`.
// local
fn xa_fs_layout_leaves(prepped: Val, leaves: Val, isa: Val, leaf_align: Val, priv_m: Val, idx: Val, cur_off: Val, flat_rev: Val, lay_rev: Val) -> Val {
    if (prepped.is_none() && leaves.is_none()) {
        vec![reverse(flat_rev), reverse(lay_rev), cur_off]
    } else if (prepped.is_none() || leaves.is_none()) {
        panic!("{}", "freestanding: leaf count mismatch between compiled IR and source metadata");
    } else {
        let is_x64 = (isa == "x86-64");
        let p = head(prepped);
        let exact_sz = head(p);
        let lbase = al_wrap((idx * 100000));
        let ir = (if (lbase == 0) { tail(p) } else { (if al_truthy(&(is_x64)) { xa_fs_x64_shift_lbls(tail(p), lbase, None) } else { xa_fs_a64_shift_lbls(tail(p), lbase, None) }) });
        let lf = head(leaves);
        let raw = nth(0, lf);
        let emit = nth(1, lf);
        let mir_nm = (if al_truthy(&(is_x64)) { concat("xfn:", raw) } else { raw });
        let rem = (if (cur_off == 0) { 0 } else { al_mod(cur_off, leaf_align) });
        let pad = (if (rem == 0) { 0 } else { al_wrap((leaf_align - rem)) });
        let start_off = al_wrap((cur_off + pad));
        let flat1 = (if (pad == 0) { flat_rev } else { (if al_truthy(&(is_x64)) { cons(vec![48, xa_obj_chunks_str(xa_push_nops_raw(pad, None))], flat_rev) } else { xa_fs_a64_nops((pad >> 2), flat_rev) }) });
        let flat2 = xa_rev_prepend(ir, flat1);
        let ent = vec![raw, mir_nm, emit, start_off, exact_sz, nth(3, lf), nth(4, lf), priv_m.get(raw)];
        xa_fs_layout_leaves(tail(prepped), tail(leaves), isa, leaf_align, priv_m, al_wrap((idx + 1)), al_wrap((start_off + exact_sz)), flat2, cons(ent, lay_rev))
    }
}

/// Encode x86-64 flattened stream for external trap mode: emits `(e8 00 00 00 00)` + relocation + `0f 0b` (`ud2`)
/// for `(9 "rt_prim_oob") (75)` while keeping canonical `(75)` in MIR.
// local
fn xa_fs_x64_enc_ext_loop(xs: Val, pos: Val, lbls: Val, trap_sym: Val, chunks_acc: Val, trels_acc: Val, r4_acc: Val) -> Val {
    if xs.is_none() {
        vec![xa_obj_chunks_str(chunks_acc), reverse(trels_acc), reverse(r4_acc)]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (op == 0) {
            xa_fs_x64_enc_ext_loop(r1, pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc)
        } else if (op == 48) {
            let s = nth(1, ins);
            xa_fs_x64_enc_ext_loop(r1, al_wrap((pos + s.len())), lbls, trap_sym, cons(s, chunks_acc), trels_acc, r4_acc)
        } else if ((op == 9) && (nth(1, ins) == "rt_prim_oob")) {
            if (!(pairp(r1) && (head(r1) == vec![75]))) {
                panic!("{}", "freestanding: external call rt_prim_oob missing trailing (75) trap tail at encode");
            } else {
                let off = al_wrap((pos + 1));
                let call_ud2 = bytes_concat(vec![bytes_byte(232), bytes_u32(0), bytes_byte(15), bytes_byte(11)]);
                let tr = xa_obj_mk_treloc(off, sym("x64-plt32"), sym("ext"), trap_sym, 0, al_wrap((pos + 5)));
                let r4 = vec![off, 4, trap_sym, -4];
                xa_fs_x64_enc_ext_loop(tail(r1), al_wrap((pos + 7)), lbls, trap_sym, cons(call_ud2, chunks_acc), cons(tr, trels_acc), cons(r4, r4_acc))
            }
        } else {
            let sz = xa_inst_size(ins, pos);
            xa_fs_x64_enc_ext_loop(r1, al_wrap((pos + sz)), lbls, trap_sym, xa_pass2_raw_loop(vec![ins], pos, 0, lbls, chunks_acc), trels_acc, r4_acc)
        }
    }
}

/// Verify 1-to-1 site-opcode and 4-tuple relocation binding on x86-64 external trap bytes.
// local
fn xa_fs_x64_verify_ext_relocs(r4s: Val, code: Val, trap_sym: Val) -> Val {
    if r4s.is_none() {
        true
    } else {
        let r = head(r4s);
        let off = nth(0, r);
        let rt = nth(1, r);
        let sym_2 = nth(2, r);
        let add = nth(3, r);
        if ((rt == 4) &&
            (sym_2 == trap_sym) &&
            (add == -4) &&
            (off >= 1) &&
            (al_wrap((off + 6)) <= code.len()) &&
            (al_at(code, al_wrap((off - 1))) == 232) &&
            (al_at(code, off) == 0) &&
            (al_at(code, al_wrap((off + 1))) == 0) &&
            (al_at(code, al_wrap((off + 2))) == 0) &&
            (al_at(code, al_wrap((off + 3))) == 0) &&
            (al_at(code, al_wrap((off + 4))) == 15) &&
            (al_at(code, al_wrap((off + 5))) == 11)) {
            xa_fs_x64_verify_ext_relocs(tail(r4s), code, trap_sym)
        } else {
            panic!("{}", "freestanding: x86-64 external trap relocation site-opcode binding check failed");
        }
    }
}

/// Encode AArch64 flattened stream for external trap mode, emitting `bl #0` + `R_AARCH64_CALL26` for `(bl "rt_prim_oob")`.
// local
fn xa_fs_a64_enc_ext_loop(xs: Val, pos: Val, lbls: Val, trap_sym: Val, chunks_acc: Val, trels_acc: Val, r4_acc: Val) -> Val {
    if xs.is_none() {
        vec![xa_obj_chunks_str(chunks_acc), reverse(trels_acc), reverse(r4_acc)]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_fs_a64_enc_ext_loop(tail(xs), pos, lbls, trap_sym, chunks_acc, trels_acc, r4_acc)
        } else if (al_eq(op, sym("bl")) && (nth(1, ins) == "rt_prim_oob")) {
            let tr = xa_obj_mk_treloc(pos, sym("a64-call26"), sym("ext"), trap_sym, 0, al_wrap((pos + 4)));
            let r4 = vec![pos, 283, trap_sym, 0];
            xa_fs_a64_enc_ext_loop(tail(xs), al_wrap((pos + 4)), lbls, trap_sym, cons(bytes_u32(2483027968), chunks_acc), cons(tr, trels_acc), cons(r4, r4_acc))
        } else {
            let isz = xa_fs_a64_inst_size(ins);
            xa_fs_a64_enc_ext_loop(tail(xs), al_wrap((pos + isz)), lbls, trap_sym, xa_be_a64_encode_loop(vec![ins], pos, 0, lbls, chunks_acc), trels_acc, r4_acc)
        }
    }
}

/// Verify 1-to-1 site-opcode (`bl #0` + `brk #0`) and 4-tuple relocation binding on AArch64 external trap bytes.
// local
fn xa_fs_a64_verify_ext_relocs(r4s: Val, code: Val, trap_sym: Val) -> Val {
    if r4s.is_none() {
        true
    } else {
        let r = head(r4s);
        let off = nth(0, r);
        let rt = nth(1, r);
        let sym_2 = nth(2, r);
        let add = nth(3, r);
        if ((rt == 283) &&
            (sym_2 == trap_sym) &&
            (add == 0) &&
            (off >= 0) &&
            (al_wrap((off + 8)) <= code.len()) &&
            ((&code[off..al_wrap((off + 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == bytes_u32(2483027968)) &&
            ((&code[al_wrap((off + 4))..al_wrap((off + 8))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == bytes_u32(3558866944))) {
            xa_fs_a64_verify_ext_relocs(tail(r4s), code, trap_sym)
        } else {
            panic!("{}", "freestanding: AArch64 external trap relocation site-opcode binding check failed");
        }
    }
}

/// Encode the authoritative flattened stream, enforcing two-base parity (B1=0x02000000, B2=0x42000000+leaf_align)
/// on closed builds and 1-to-1 relocation/site-opcode binding on external trap builds.
/// Returns `(list code-bytes trelocs r4-relocs oob-off-or-nil)`.
// local
fn xa_fs_encode_authoritative(flat_ir: Val, total_sz: Val, isa: Val, leaf_align: Val, has_oob: Val, trap_mode: Val, trap_sym: Val) -> Val {
    let is_x64 = (isa == "x86-64");
    let ext_p = (if al_truthy(&(has_oob)) { (!(al_eq(trap_mode, sym("inline")))) } else { None });
    let oob_off = (if (al_truthy(&(has_oob)) && al_eq(trap_mode, sym("inline"))) { total_sz } else { None });
    let full_ir = if (al_truthy(&(has_oob)) && al_eq(trap_mode, sym("inline"))) {
        xa_append_fast(
            flat_ir,
            if al_truthy(&(is_x64)) {
                vec![vec![0, "rt_prim_oob"], vec![48, concat(bytes_byte(15), bytes_byte(11))]]
            } else {
                vec![vec![sym("lbl"), "rt_prim_oob"], vec![sym("brk"), 1]]
            }
        )
    } else {
        flat_ir
    };
    let exp_sz = if oob_off.is_none() {
        total_sz
    } else {
        al_wrap((total_sz + (if al_truthy(&(is_x64)) { 2 } else { 4 })))
    };
    let b1 = 33554432;
    let b2 = al_wrap((1107296256 + leaf_align));
    if (al_truthy(&(is_x64)) && (!al_truthy(&(ext_p)))) {
        let p1 = xa_pass1_loop(full_ir, 0, b1, HashMap::new());
        let p2 = xa_pass1_loop(full_ir, 0, b2, HashMap::new());
        let c1 = xa_obj_chunks_str(xa_pass2_raw_loop(full_ir, 0, b1, tail(p1), None));
        let c2 = xa_obj_chunks_str(xa_pass2_raw_loop(full_ir, 0, b2, tail(p2), None));
        if (!(c1 == c2)) {
            panic!("{}", "freestanding: x86-64 two-base position-independence parity mismatch");
        } else if (!(c1.len() == exp_sz)) {
            panic!("{}", "freestanding: x86-64 encoded code length diverged from layout");
        } else {
            vec![c1, None, None, oob_off]
        }
    } else if (al_truthy(&(is_x64)) && al_truthy(&(ext_p))) {
        let p0 = xa_pass1_loop(full_ir, 0, 0, HashMap::new());
        let er = xa_fs_x64_enc_ext_loop(full_ir, 0, tail(p0), trap_sym, None, None, None);
        let c1 = nth(0, er);
        if (!(c1.len() == exp_sz)) {
            panic!("{}", "freestanding: x86-64 external-trap code length diverged from layout");
        } else {
            let _v = xa_fs_x64_verify_ext_relocs(nth(2, er), c1, trap_sym);
            vec![c1, nth(1, er), nth(2, er), None]
        }
    } else if ((!al_truthy(&(is_x64))) && (!al_truthy(&(ext_p)))) {
        let l1 = xa_be_a64_layout_code_fixpoint(full_ir, 0, b1);
        let l2 = xa_be_a64_layout_code_fixpoint(full_ir, 0, b2);
        let _nd = if ((full_ir == nth(2, l1)) && (full_ir == nth(2, l2))) {
            true
        } else {
            panic!("{}", "freestanding: AArch64 branch relaxation drifted from verified MIR")
        };
        let c1 = xa_obj_chunks_str(xa_be_a64_encode_loop(full_ir, 0, b1, nth(1, l1), None));
        let c2 = xa_obj_chunks_str(xa_be_a64_encode_loop(full_ir, 0, b2, nth(1, l2), None));
        if (!(c1 == c2)) {
            panic!("{}", "freestanding: AArch64 two-base position-independence parity mismatch");
        } else if (!(c1.len() == exp_sz)) {
            panic!("{}", "freestanding: AArch64 encoded code length diverged from layout");
        } else {
            vec![c1, None, None, oob_off]
        }
    } else {
        let l0 = xa_be_a64_layout_code_fixpoint(full_ir, 0, 0);
        let _nd = if (full_ir == nth(2, l0)) {
            true
        } else {
            panic!("{}", "freestanding: AArch64 external-trap branch relaxation drifted from verified MIR")
        };
        let er = xa_fs_a64_enc_ext_loop(full_ir, 0, nth(1, l0), trap_sym, None, None, None);
        let c1 = nth(0, er);
        if (!(c1.len() == exp_sz)) {
            panic!("{}", "freestanding: AArch64 external-trap code length diverged from layout");
        } else {
            let _v = xa_fs_a64_verify_ext_relocs(nth(2, er), c1, trap_sym);
            vec![c1, nth(1, er), nth(2, er), None]
        }
    }
}

/// Encode an arbitrary-precision unsigned 64-bit integer as 8 little-endian bytes.
// local
fn xa_fs_u64_le_loop(v: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        bytes_concat(reverse(acc))
    } else {
        xa_fs_u64_le_loop(al_div(v, 256), al_wrap((k - 1)), cons(bytes_byte(al_mod(v, 256)), acc))
    }
}

/// Return the 8-byte little-endian binary string encoding of unsigned 64-bit integer `v`.
// local
fn xa_fs_u64_le(v: Val) -> Val {
    xa_fs_u64_le_loop(v, 8, None)
}

/// Return the 2-byte little-endian binary string encoding of unsigned 16-bit integer `v`.
// local
fn xa_fs_u16_le(v: Val) -> Val {
    concat(bytes_byte((v & 255)), bytes_byte(((v >> 8) & 255)))
}

/// Return a string of `n` zero bytes.
// local
fn xa_fs_zeros(n: Val) -> Val {
    xa_obj_elf_zeros_str(n)
}

/// Read little-endian unsigned 16-bit integer from binary string `s` at byte offset `off`.
// local
fn xa_fs_rd_u16_le(s: Val, off: Val) -> Val {
    (al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1))) << 8)))
}

/// Read little-endian unsigned 32-bit integer from binary string `s` at byte offset `off`.
// local
fn xa_fs_rd_u32_le(s: Val, off: Val) -> Val {
    (xa_fs_rd_u16_le(s, off) | al_wrap((xa_fs_rd_u16_le(s, al_wrap((off + 2))) << 16)))
}

/// Read little-endian unsigned 64-bit integer from `s[off..off+8)` as arbitrary-precision int.
// local
fn xa_fs_rd_u64_le(s: Val, off: Val) -> Val {
    (xa_fs_rd_u32_le(s, off) + (xa_fs_rd_u32_le(s, al_wrap((off + 4))) * 4294967296))
}

/// Read little-endian signed 64-bit integer from `s[off..off+8)`.
// local
fn xa_fs_rd_i64_le(s: Val, off: Val) -> Val {
    let u = xa_fs_rd_u64_le(s, off);
    if (u >= 9223372036854775808i128) {
        (u - 18446744073709551616i128)
    } else {
        u
    }
}

/// Read NUL-terminated ASCII C string from `s` starting at byte offset `off`.
// local
fn xa_fs_rd_cstr_loop(s: Val, i: Val, n: Val) -> Val {
    if ((i >= n) || (al_at(s, i) == 0)) {
        i
    } else {
        xa_fs_rd_cstr_loop(s, al_wrap((i + 1)), n)
    }
}

/// Return NUL-terminated string in `s` starting at `off`.
// local
fn xa_fs_rd_cstr(s: Val, off: Val) -> Val {
    (&s[off..xa_fs_rd_cstr_loop(s, off, s.len())] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Index ELF64 section headers into map `sec-name -> (cons sh-off sh-size)`.
// local
fn xa_fs_elf_index_shdrs(bs: Val, shoff: Val, shent: Val, i: Val, n: Val, shstr_off: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let p = al_wrap((shoff + al_wrap((i * shent))));
        let nm = xa_fs_rd_cstr(bs, al_wrap((shstr_off + xa_fs_rd_u32_le(bs, p))));
        let off = xa_fs_rd_u64_le(bs, al_wrap((p + 24)));
        let sz = xa_fs_rd_u64_le(bs, al_wrap((p + 32)));
        xa_fs_elf_index_shdrs(bs, shoff, shent, al_wrap((i + 1)), n, shstr_off, map_put(m, nm, cons(off, sz)))
    }
}

/// Parse every 24-byte `Elf64_Rela` entry from emitted `.rela<sec>` bytes into 4-tuples `(r_offset r_type target_sym r_addend)`.
// local
fn xa_fs_parse_obj_relas(bs: Val, off: Val, end: Val, sym_off: Val, str_off: Val, acc: Val) -> Val {
    if (off >= end) {
        reverse(acc)
    } else {
        let roff = xa_fs_rd_u64_le(bs, off);
        let rtype = xa_fs_rd_u32_le(bs, al_wrap((off + 8)));
        let rsym = xa_fs_rd_u32_le(bs, al_wrap((off + 12)));
        let radd = xa_fs_rd_i64_le(bs, al_wrap((off + 16)));
        let st_name = xa_fs_rd_u32_le(bs, al_wrap((sym_off + al_wrap((rsym * 24)))));
        let tnm = xa_fs_rd_cstr(bs, al_wrap((str_off + st_name)));
        xa_fs_parse_obj_relas(bs, al_wrap((off + 24)), end, sym_off, str_off, cons(vec![roff, rtype, tnm, radd], acc))
    }
}

/// Parse ACTUAL emitted ELF64 `.o` bytes and verify `.rela<sec-name>` 4-tuples and `.text` site opcodes 1-to-1.
// local
fn xa_fs_verify_emitted_obj_relas(obj_bytes: Val, expected_r4s: Val, sec_name: Val, is_x64: Val, trap_sym: Val) -> Val {
    let shoff = xa_fs_rd_u64_le(obj_bytes, 40);
    let shent = xa_fs_rd_u16_le(obj_bytes, 58);
    let shnum = xa_fs_rd_u16_le(obj_bytes, 60);
    let shstrndx = xa_fs_rd_u16_le(obj_bytes, 62);
    let shstr_off = xa_fs_rd_u64_le(obj_bytes, al_wrap((al_wrap((shoff + al_wrap((shstrndx * shent)))) + 24)));
    let smap = xa_fs_elf_index_shdrs(obj_bytes, shoff, shent, 0, shnum, shstr_off, HashMap::new());
    let tsec = smap.get(sec_name);
    let rsec = smap.get(concat(".rela", sec_name));
    let symsec = smap.get(".symtab");
    let strsec = smap.get(".strtab");
    let _chk = if (pairp(tsec) && pairp(rsec) && pairp(symsec) && pairp(strsec)) {
        true
    } else {
        panic!("{}", "freestanding: emitted .o missing required section headers for relocation verification")
    };
    let emitted_text = (&obj_bytes[head(tsec)..al_wrap((head(tsec) + tail(tsec)))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let parsed_r4s = xa_fs_parse_obj_relas(obj_bytes, head(rsec), al_wrap((head(rsec) + tail(rsec))), head(symsec), head(strsec), None);
    if (!(parsed_r4s == expected_r4s)) {
        panic!("{}", "freestanding: emitted .rela section entries diverged from verified MIR trap relocations");
    } else if parsed_r4s.is_none() {
        obj_bytes
    } else {
        if al_truthy(&(is_x64)) {
            xa_fs_x64_verify_ext_relocs(parsed_r4s, emitted_text, trap_sym);
        } else {
            xa_fs_a64_verify_ext_relocs(parsed_r4s, emitted_text, trap_sym);
        }
        obj_bytes
    }
}

/// Build `ET_REL` `.o` bytes via `xa-obj-elf-emit` and verify emitted `.rela<sec-name>` bytes 1-to-1 against `r4s`.
// local
fn xa_fs_build_obj(isa: Val, code_bytes: Val, trelocs: Val, r4s: Val, oob_off: Val, has_oob: Val, trap_mode: Val, trap_sym: Val, layout: Val, sec_name: Val, leaf_align: Val) -> Val {
    let is_x64 = (isa == "x86-64");
    let gdefs = xa_fs_layout_to_gdefs(layout, None);
    let ex_m = xa_fs_layout_to_szmap(layout, HashMap::new());
    let oob_sz = (if al_truthy(&(is_x64)) { 2 } else { 4 });
    let ldefs = if oob_off.is_none() {
        None
    } else {
        vec![xa_obj_mk_sym("rt_prim_oob", sym("text"), oob_off, oob_sz, sym("func"))]
    };
    let ex_m1 = (if oob_off.is_none() { ex_m } else { map_put(ex_m, "rt_prim_oob", oob_sz) });
    let exts = if (al_truthy(&(has_oob)) && (!(al_eq(trap_mode, sym("inline"))))) {
        vec![trap_sym]
    } else {
        None
    };
    let bundle = xa_append_fast(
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
        vec![vec![sec_name, leaf_align, ex_m1]]
    );
    let obj_bytes = xa_obj_elf_emit(bundle);
    xa_fs_verify_emitted_obj_relas(obj_bytes, r4s, sec_name, is_x64, trap_sym)
}

/// Convert freestanding layout list into `xa-obj-mk-sym` global definitions.
// local
fn xa_fs_layout_to_gdefs(lay: Val, acc: Val) -> Val {
    if lay.is_none() {
        reverse(acc)
    } else {
        let e = head(lay);
        xa_fs_layout_to_gdefs(tail(lay), cons(xa_obj_mk_sym(nth(2, e), sym("text"), nth(3, e), nth(4, e), sym("func")), acc))
    }
}

/// Convert freestanding layout list into `emitted-sym -> exact-size` map.
// local
fn xa_fs_layout_to_szmap(lay: Val, m: Val) -> Val {
    if lay.is_none() {
        m
    } else {
        let e = head(lay);
        xa_fs_layout_to_szmap(tail(lay), map_put(m, nth(2, e), nth(4, e)))
    }
}

/// Lookup `--entry` leaf's byte offset in `layout`, defaulting to the first leaf; fails closed if missing.
// local
fn xa_fs_find_entry_off(entry_opt: Val, lay: Val) -> Val {
    if entry_opt.is_none() {
        nth(3, head(lay))
    } else {
        xa_fs_find_entry_loop(entry_opt, lay)
    }
}

/// Linear search for leaf raw name `nm` in `layout`, returning its byte offset or raising an error.
// local
fn xa_fs_find_entry_loop(nm: Val, lay: Val) -> Val {
    if lay.is_none() {
        panic!("{}", concat("freestanding: --entry leaf not found: ", nm));
    } else if (nth(0, head(lay)) == nm) {
        nth(3, head(lay))
    } else {
        xa_fs_find_entry_loop(nm, tail(lay))
    }
}

/// Validate full mapped-span 48-bit canonical VA (`--base-addr`) and PA (`--phys-addr`) for `--out-elf`; returns `(base . phys)`.
// local
fn xa_fs_validate_elf_addrs(base_opt: Val, phys_opt: Val, code_len: Val, is_x64: Val) -> Val {
    if (code_len <= 0) {
        panic!("{}", "freestanding: --out-elf requires non-empty code");
    } else {
        let base = if base_opt.is_none() {
            (if al_truthy(&(is_x64)) { 33554432 } else { 1107296256 })
        } else {
            xa_fs_parse_u64(base_opt, "--base-addr")
        };
        let map_len = (al_div((code_len + 4095), 4096) * 4096);
        let u64_max = 18446744073709551615i128;
        let low_max = (if al_truthy(&(is_x64)) { 140737488355327 } else { 281474976710655 });
        let hi_min = (if al_truthy(&(is_x64)) { 18446603336221196288i128 } else { 18446462598732840960i128 });
        let _b0 = if ((base >= 4096) && (al_mod(base, 4096) == 0)) {
            true
        } else {
            panic!("{}", "freestanding: --base-addr must be >= 4096 and page-aligned (4096)")
        };
        let end_incl = (base + (map_len - 1));
        let _ov = if (end_incl <= u64_max) {
            true
        } else {
            panic!("{}", "freestanding: --base-addr + mapped span overflows u64")
        };
        let in_low = ((base >= 4096) && (end_incl <= low_max));
        let in_hi = ((base >= hi_min) && (end_incl <= u64_max));
        let _can = if (al_truthy(&(in_low)) || al_truthy(&(in_hi))) {
            true
        } else {
            panic!("{}", "freestanding: --base-addr mapped span crosses noncanonical 48-bit VA hole")
        };
        let _preq = if (al_truthy(&(in_hi)) && phys_opt.is_none()) {
            panic!("{}", "freestanding: --phys-addr is required when --base-addr is in the high VA half")
        } else {
            true
        };
        let phys = (if phys_opt.is_none() { base } else { xa_fs_parse_u64(phys_opt, "--phys-addr") });
        let pend = (phys + (map_len - 1));
        let _pok = if ((phys >= 4096) && (al_mod(phys, 4096) == 0) && (pend <= low_max)) {
            true
        } else {
            panic!("{}", "freestanding: --phys-addr must be page-aligned within low canonical physical range")
        };
        cons(base, phys)
    }
}

/// Build one 24-byte Elf64_Sym entry as a binary string.
// local
fn xa_fs_elf_sym24(name_off: Val, info: Val, shndx: Val, val: Val, sz: Val) -> Val {
    bytes_concat(
        vec![
            bytes_u32(name_off),
            bytes_byte(info),
            bytes_byte(0),
            xa_fs_u16_le(shndx),
            xa_fs_u64_le(val),
            xa_fs_u64_le(sz)
        ]
    )
}

/// Build one 64-byte Elf64_Shdr entry as a binary string.
// local
fn xa_fs_elf_shdr64(sh_name: Val, sh_type: Val, sh_flags: Val, sh_addr: Val, sh_off: Val, sh_sz: Val, sh_link: Val, sh_info: Val, sh_align: Val, sh_entsz: Val) -> Val {
    bytes_concat(
        vec![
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
}

/// Append global leaf symbols into `sym-acc` and `str-acc` for `--out-elf`.
// local
fn xa_fs_elf_exec_globs(lay: Val, base: Val, str_off: Val, sym_acc: Val, str_acc: Val) -> Val {
    if lay.is_none() {
        cons(bytes_concat(reverse(sym_acc)), bytes_concat(reverse(str_acc)))
    } else {
        let e = head(lay);
        let nm = nth(2, e);
        let va = (base + nth(3, e));
        let sz = nth(4, e);
        xa_fs_elf_exec_globs(tail(lay), base, al_wrap((str_off + al_wrap((nm.len() + 1)))), cons(xa_fs_elf_sym24(str_off, 18, 1, va, sz), sym_acc), cons(concat(nm, bytes_byte(0)), str_acc))
    }
}

/// Emit standalone zero-libc strict-W^X 5-section `ET_EXEC` callable leaf container (`--out-elf`).
// local
fn xa_fs_build_elf(is_x64: Val, code_bytes: Val, layout: Val, oob_off: Val, leaf_align: Val, base: Val, phys: Val, entry_off: Val) -> Val {
    let code_len = code_bytes.len();
    let e_machine = (if al_truthy(&(is_x64)) { 62 } else { 183 });
    let entry_va = (base + entry_off);
    let oob_sz = (if al_truthy(&(is_x64)) { 2 } else { 4 });
    let s0 = vec![xa_fs_elf_sym24(0, 0, 0, 0, 0), xa_fs_elf_sym24(0, 3, 1, base, 0)];
    let has_lo = (!oob_off.is_none());
    let first_glob = (if al_truthy(&(has_lo)) { 3 } else { 2 });
    let str0 = if al_truthy(&(has_lo)) {
        vec![concat("rt_prim_oob", bytes_byte(0)), bytes_byte(0)]
    } else {
        vec![bytes_byte(0)]
    };
    let s1 = if al_truthy(&(has_lo)) {
        cons(xa_fs_elf_sym24(1, 2, 1, (base + oob_off), oob_sz), reverse(s0))
    } else {
        reverse(s0)
    };
    let str_off0 = (if al_truthy(&(has_lo)) { 13 } else { 1 });
    let gs = xa_fs_elf_exec_globs(layout, base, str_off0, s1, str0);
    let sym_str = head(gs);
    let str_str = tail(gs);
    let shstr = bytes_concat(
        vec![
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
    );
    let text_off = 4096;
    let sym_off = xa_obj_elf_align(al_wrap((text_off + code_len)), 8);
    let pad_sym = al_wrap((sym_off - al_wrap((text_off + code_len))));
    let str_off = al_wrap((sym_off + sym_str.len()));
    let shstr_off = al_wrap((str_off + str_str.len()));
    let shdr_off = xa_obj_elf_align(al_wrap((shstr_off + shstr.len())), 8);
    let pad_shdr = al_wrap((shdr_off - al_wrap((shstr_off + shstr.len()))));
    let ehdr = bytes_concat(
        vec![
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
    );
    let phdr = bytes_concat(
        vec![
            bytes_u32(1),
            bytes_u32(5),
            xa_fs_u64_le(text_off),
            xa_fs_u64_le(base),
            xa_fs_u64_le(phys),
            xa_fs_u64_le(code_len),
            xa_fs_u64_le(code_len),
            xa_fs_u64_le(4096)
        ]
    );
    let shdrs = bytes_concat(
        vec![
            xa_fs_elf_shdr64(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
            xa_fs_elf_shdr64(1, 1, 6, base, text_off, code_len, 0, 0, leaf_align, 0),
            xa_fs_elf_shdr64(7, 2, 0, 0, sym_off, sym_str.len(), 3, first_glob, 8, 24),
            xa_fs_elf_shdr64(15, 3, 0, 0, str_off, str_str.len(), 0, 0, 1, 0),
            xa_fs_elf_shdr64(23, 3, 0, 0, shstr_off, shstr.len(), 0, 0, 1, 0)
        ]
    );
    bytes_concat(
        vec![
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
}

/// True when string `s` appears in string list `xs`.
// local
fn xa_fs_str_in_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_fs_str_in_p(s, tail(xs))
    }
}

/// True when `s` is a C99 or C++20 reserved keyword.
// local
fn xa_fs_c_keyword_p(s: Val) -> Val {
    xa_fs_str_in_p(s, vec![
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
}

/// True when `s` collides with a standard `<stdint.h>` typedef or macro name.
// local
fn xa_fs_stdint_ident_p(s: Val) -> Val {
    xa_fs_str_in_p(s, vec![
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
}

/// Convert ASCII lowercase letters in `s` to uppercase for case-insensitive macro/header collision checks.
// local
fn xa_fs_upcase_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let c = al_at(s, i);
        xa_fs_upcase_loop(s, al_wrap((i + 1)), n, cons(bytes_byte((if ((c >= 97) && (c <= 122)) { al_wrap((c - 32)) } else { c })), acc))
    }
}

/// Return ASCII-uppercased copy of string `s`.
// local
fn xa_fs_upcase(s: Val) -> Val {
    xa_fs_upcase_loop(s, 0, s.len(), None)
}

/// Validate a C99+C++20 freestanding header identifier: `[A-Za-z][A-Za-z0-9_]*`, no leading `_`, no `__`, no keyword/`stdint.h`.
// local
fn xa_fs_check_c_ident(s: Val, ctx: Val) -> Val {
    if ((!stringp(s)) ||
        (s.len() == 0) ||
        (!(al_truthy(&(xa_fs_alpha_p(al_at(s, 0)))))) ||
        (!(al_truthy(&(xa_fs_chars_ok_loop(s, 0, s.len(), sym("cident"))))))) {
        panic!("{}", concat("freestanding --emit-header: invalid C/C++ identifier for ", concat(ctx, concat(": ", s.to_string()))));
    } else if (string_find(s, "__", 0) >= 0) {
        panic!("{}", concat("freestanding --emit-header: reserved '__' identifier forbidden for ", concat(ctx, concat(": ", s))));
    } else if al_truthy(&(xa_fs_c_keyword_p(s))) {
        panic!("{}", concat("freestanding --emit-header: C99/C++20 keyword forbidden for ", concat(ctx, concat(": ", s))));
    } else if (al_truthy(&(xa_fs_stdint_ident_p(s))) || al_truthy(&(xa_fs_stdint_ident_p(xa_fs_upcase(s))))) {
        panic!("{}", concat("freestanding --emit-header: <stdint.h> identifier collision for ", concat(ctx, concat(": ", s))));
    } else {
        s
    }
}

/// Sanitize header basename into an uppercase single-underscore guard token (never containing `__`).
// local
fn xa_fs_guard_tok_loop(s: Val, i: Val, n: Val, prev_us: Val, acc: Val) -> Val {
    if (i >= n) {
        let r = bytes_concat(reverse(acc));
        if (r.len() == 0) {
            "HEADER"
        } else {
            r
        }
    } else {
        let c = al_at(s, i);
        let u = (if ((c >= 97) && (c <= 122)) { al_wrap((c - 32)) } else { (if (((c >= 65) && (c <= 90)) || ((c >= 48) && (c <= 57))) { c } else { 95 }) });
        if (u == 95) {
            if (al_truthy(&(prev_us)) || acc.is_none()) {
                xa_fs_guard_tok_loop(s, al_wrap((i + 1)), n, true, acc)
            } else {
                xa_fs_guard_tok_loop(s, al_wrap((i + 1)), n, true, cons("_", acc))
            }
        } else {
            xa_fs_guard_tok_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(u), acc))
        }
    }
}

/// Derive header include guard `ALIEN_S_<GUARD>_H` from header output path `hdr-path`.
// local
fn xa_fs_header_guard(hdr_path: Val) -> Val {
    let sl = xa_fs_last_slash(hdr_path, 0, -1);
    let base = if (sl < 0) {
        hdr_path
    } else {
        (&hdr_path[al_wrap((sl + 1))..hdr_path.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    let raw = xa_fs_guard_tok_loop(base, 0, base.len(), None, None);
    let trim = if ((raw.len() > 0) && (al_at(raw, al_wrap((raw.len() - 1))) == 95)) {
        (&raw[0..al_wrap((raw.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        raw
    };
    concat("ALIEN_S_", concat((if (trim.len() == 0) { "MOD" } else { trim }), "_H"))
}

/// Emit `#define <STRUCT>_OFF_<FIELD> <O>` lines for one struct's fields, registering every macro in `macro-m`.
// local
fn xa_fs_hdr_fields(snm: Val, fields: Val, macro_m: Val, lines_acc: Val) -> Val {
    if fields.is_none() {
        cons(macro_m, lines_acc)
    } else {
        let fd = head(fields);
        let fnm = nth(0, fd);
        let off = nth(1, fd);
        let mnm = concat(snm, concat("_OFF_", fnm));
        let uk = xa_fs_upcase(mnm);
        let _ok = xa_fs_check_c_ident(mnm, "struct field macro");
        let _dup = if macro_m.contains_key(uk) {
            panic!("{}", concat("freestanding --emit-header: duplicate macro identifier ", mnm))
        } else {
            true
        };
        xa_fs_hdr_fields(snm, tail(fields), map_put(macro_m, uk, true), cons(bytes_concat(vec!["#define ", mnm, " ", off.to_string(), "\n"]), lines_acc))
    }
}

/// Emit all struct `#define` blocks, returning `(cons macro-m lines-rev)`.
// local
fn xa_fs_hdr_structs(structs: Val, macro_m: Val, lines_acc: Val) -> Val {
    if structs.is_none() {
        cons(macro_m, lines_acc)
    } else {
        let st = head(structs);
        let snm = nth(0, st);
        let sz = nth(1, st);
        let fields = nth(2, st);
        let szm = concat(snm, "_SIZEOF");
        let uk = xa_fs_upcase(szm);
        let _ok = xa_fs_check_c_ident(szm, "struct sizeof macro");
        let _dup = if macro_m.contains_key(uk) {
            panic!("{}", concat("freestanding --emit-header: duplicate macro identifier ", szm))
        } else {
            true
        };
        let fr = xa_fs_hdr_fields(snm, fields, map_put(macro_m, uk, true), cons(bytes_concat(vec!["#define ", szm, " ", sz.to_string(), "\n"]), lines_acc));
        xa_fs_hdr_structs(tail(structs), head(fr), cons("\n", tail(fr)))
    }
}

/// Build flattened C parameter list for one leaf, rejecting invalid/reserved/duplicate/macro-colliding parameter names.
// local
fn xa_fs_hdr_params(ps: Val, fn_nm: Val, macro_m: Val, seen_p: Val, acc: Val) -> Val {
    if ps.is_none() {
        if acc.is_none() {
            "void"
        } else {
            xa_fs_join(reverse(acc), ", ", None)
        }
    } else {
        let p = head(ps);
        let pnm = nth(0, p);
        let pk = nth(1, p);
        if al_eq(pk, sym("i64")) {
            let _ok = xa_fs_check_c_ident(pnm, concat("parameter of ", fn_nm));
            let uk = xa_fs_upcase(pnm);
            let _dup = if (seen_p.contains_key(uk) || macro_m.contains_key(uk)) {
                panic!("{}", concat("freestanding --emit-header: parameter name collision: ", pnm))
            } else {
                true
            };
            xa_fs_hdr_params(tail(ps), fn_nm, macro_m, map_put(seen_p, uk, true), cons(concat("int64_t ", pnm), acc))
        } else {
            let bnm = concat(pnm, "_base");
            let lnm = concat(pnm, "_len");
            let ub = xa_fs_upcase(bnm);
            let ul = xa_fs_upcase(lnm);
            let _ok1 = xa_fs_check_c_ident(bnm, concat("slice base param of ", fn_nm));
            let _ok2 = xa_fs_check_c_ident(lnm, concat("slice len param of ", fn_nm));
            let _d1 = if (seen_p.contains_key(ub) ||
                    macro_m.contains_key(ub) ||
                    seen_p.contains_key(ul) ||
                    macro_m.contains_key(ul) ||
                    (ub == ul)) {
                panic!("{}", concat("freestanding --emit-header: slice parameter collision for ", pnm))
            } else {
                true
            };
            let ptyp = (if al_eq(pk, sym("slice-mut")) { "uint8_t *" } else { "const uint8_t *" });
            xa_fs_hdr_params(tail(ps), fn_nm, macro_m, map_put(map_put(seen_p, ub, true), ul, true), cons(concat("int64_t ", lnm), cons(concat(ptyp, bnm), acc)))
        }
    }
}

/// Collect uppercased exported leaf function names into `m` for pairwise parameter-vs-function header collision checks.
// local
fn xa_fs_hdr_fn_set(leaves: Val, m: Val) -> Val {
    if leaves.is_none() {
        m
    } else {
        xa_fs_hdr_fn_set(tail(leaves), map_put(m, xa_fs_upcase(nth(1, head(leaves))), true))
    }
}

/// Emit C prototypes for all exported leaves, enforcing pairwise collision rejection across macros, functions, and params.
// local
fn xa_fs_hdr_protos(leaves: Val, macro_m: Val, all_fn_m: Val, glob_m: Val, lines_acc: Val) -> Val {
    if leaves.is_none() {
        reverse(lines_acc)
    } else {
        let lf = head(leaves);
        let emit = nth(1, lf);
        let ps = nth(2, lf);
        let _ok = xa_fs_check_c_ident(emit, "exported leaf function");
        let uk = xa_fs_upcase(emit);
        let _dup = if (macro_m.contains_key(uk) || glob_m.contains_key(uk)) {
            panic!("{}", concat("freestanding --emit-header: identifier collision with ", emit))
        } else {
            true
        };
        let pstr = xa_fs_hdr_params(ps, emit, all_fn_m, HashMap::new(), None);
        xa_fs_hdr_protos(tail(leaves), macro_m, all_fn_m, map_put(glob_m, uk, true), cons(bytes_concat(vec!["int64_t ", emit, "(", pstr, ");\n"]), lines_acc))
    }
}

/// Build complete freestanding C99+C++20 `extern "C"` header text (`#include <stdint.h>` only).
// local
fn xa_fs_build_header(hdr_path: Val, structs: Val, leaves: Val) -> Val {
    let guard = xa_fs_check_c_ident(xa_fs_header_guard(hdr_path), "header guard");
    let sr = xa_fs_hdr_structs(structs, map_put(HashMap::new(), xa_fs_upcase(guard), true), None);
    let macro_m = head(sr);
    let struct_lines = reverse(tail(sr));
    let all_fn_m = xa_fs_hdr_fn_set(leaves, macro_m);
    let proto_lines = xa_fs_hdr_protos(leaves, macro_m, all_fn_m, macro_m, None);
    bytes_concat(
        xa_append_fast(
            vec![
                "#ifndef ",
                guard,
                "\n#define ",
                guard,
                "\n\n#include <stdint.h>\n\n",
                "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"
            ],
            xa_append_fast(
                struct_lines,
                xa_append_fast(proto_lines, vec!["\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", guard, " */\n"])
            )
        )
    )
}

/// Format leaf entries for S-expression `--emit-symmap`.
// local
fn xa_fs_symmap_leaves_sexp(lay: Val, code_bytes: Val, acc: Val) -> Val {
    if lay.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let e = head(lay);
        let raw = nth(0, e);
        let mir = nth(1, e);
        let emit = nth(2, e);
        let off = nth(3, e);
        let sz = nth(4, e);
        let aw = nth(5, e);
        let isr = nth(6, e);
        let priv_ = nth(7, e);
        let h = xa_xif_sha256_hex((&code_bytes[off..al_wrap((off + sz))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let line = concat("    (leaf (name ", concat(xa_ir_sexp_esc(raw), concat(") (mir ", concat(xa_ir_sexp_esc(mir), concat(") (symbol ", concat(xa_ir_sexp_esc(emit), concat(") (offset ", concat(off.to_string(), concat(") (size ", concat(sz.to_string(), concat(") (abi-words ", concat(aw.to_string(), concat(") (isr ", concat((if al_truthy(&(isr)) { "t" } else { "nil" }), concat(") (priv ", concat((if al_truthy(&(priv_)) { "t" } else { "nil" }), concat(") (sha256 ", concat(xa_ir_sexp_esc(h), "))\n"))))))))))))))))));
        xa_fs_symmap_leaves_sexp(tail(lay), code_bytes, cons(line, acc))
    }
}

/// Format 4-tuple relocation entries for S-expression `--emit-symmap`.
// local
fn xa_fs_symmap_relocs_sexp(r4s: Val, acc: Val) -> Val {
    if r4s.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let r = head(r4s);
        xa_fs_symmap_relocs_sexp(tail(r4s), cons(
            concat("    (", concat((nth(0, r)).to_string(), concat(" ", concat((nth(1, r)).to_string(), concat(" ", concat(xa_ir_sexp_esc(nth(2, r)), concat(" ", concat((nth(3, r)).to_string(), ")\n")))))))),
            acc
        ))
    }
}

/// Format leaf entries for JSON `--emit-symmap`.
// local
fn xa_fs_symmap_leaves_json(lay: Val, code_bytes: Val, acc: Val) -> Val {
    if lay.is_none() {
        xa_fs_join(reverse(acc), ",\n", None)
    } else {
        let e = head(lay);
        let raw = nth(0, e);
        let mir = nth(1, e);
        let emit = nth(2, e);
        let off = nth(3, e);
        let sz = nth(4, e);
        let aw = nth(5, e);
        let isr = nth(6, e);
        let priv_ = nth(7, e);
        let h = xa_xif_sha256_hex((&code_bytes[off..al_wrap((off + sz))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let obj = bytes_concat(
            vec![
                "    {\"name\": ",
                xa_ir_sexp_esc(raw),
                ", \"mir\": ",
                xa_ir_sexp_esc(mir),
                ", \"symbol\": ",
                xa_ir_sexp_esc(emit),
                ", \"offset\": ",
                off.to_string(),
                ", \"size\": ",
                sz.to_string(),
                ", \"abi_words\": ",
                aw.to_string(),
                ", \"isr\": ",
                (if al_truthy(&(isr)) { "true" } else { "false" }),
                ", \"priv\": ",
                (if al_truthy(&(priv_)) { "true" } else { "false" }),
                ", \"sha256\": ",
                xa_ir_sexp_esc(h),
                "}"
            ]
        );
        xa_fs_symmap_leaves_json(tail(lay), code_bytes, cons(obj, acc))
    }
}

/// Format 4-tuple relocation entries for JSON `--emit-symmap`.
// local
fn xa_fs_symmap_relocs_json(r4s: Val, acc: Val) -> Val {
    if r4s.is_none() {
        xa_fs_join(reverse(acc), ",\n", None)
    } else {
        let r = head(r4s);
        xa_fs_symmap_relocs_json(tail(r4s), cons(
            concat("    {\"r_offset\": ", concat((nth(0, r)).to_string(), concat(", \"r_type\": ", concat((nth(1, r)).to_string(), concat(", \"target_sym\": ", concat(xa_ir_sexp_esc(nth(2, r)), concat(", \"r_addend\": ", concat((nth(3, r)).to_string(), "}")))))))),
            acc
        ))
    }
}

/// Emit deterministic symbol/layout/relocation/SHA-256 manifest in S-expression or JSON (`.json`).
// local
fn xa_fs_build_symmap(path: Val, tgt_name: Val, isa: Val, sec_name: Val, leaf_align: Val, code_bytes: Val, has_oob: Val, trap_mode: Val, trap_sym: Val, oob_off: Val, lay: Val, r4s: Val) -> Val {
    let code_sha = xa_xif_sha256_hex(code_bytes);
    let tm_str = (if al_eq(trap_mode, sym("inline")) { "inline" } else { (if al_eq(trap_mode, sym("extern")) { "extern" } else { "sym" }) });
    let tsym = (if al_truthy(&(has_oob)) { trap_sym } else { None });
    if al_truthy(&(xa_fs_sfx_p(path, ".json"))) {
        bytes_concat(
            vec![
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
                leaf_align.to_string(),
                ",\n",
                "  \"code_size\": ",
                code_bytes.len().to_string(),
                ",\n",
                "  \"code_sha256\": ",
                xa_ir_sexp_esc(code_sha),
                ",\n",
                "  \"trap_mode\": ",
                xa_ir_sexp_esc(tm_str),
                ",\n",
                "  \"trap_symbol\": ",
                (if tsym.is_none() { "null" } else { xa_ir_sexp_esc(tsym) }),
                ",\n",
                "  \"trap_offset\": ",
                (if oob_off.is_none() { "null" } else { oob_off.to_string() }),
                ",\n",
                "  \"leaves\": [\n",
                xa_fs_symmap_leaves_json(lay, code_bytes, None),
                "\n  ],\n",
                "  \"relocations\": [\n",
                xa_fs_symmap_relocs_json(r4s, None),
                "\n  ]\n}\n"
            ]
        )
    } else {
        bytes_concat(
            vec![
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
                leaf_align.to_string(),
                ")\n",
                "  (code-size ",
                code_bytes.len().to_string(),
                ")\n",
                "  (code-sha256 ",
                xa_ir_sexp_esc(code_sha),
                ")\n",
                "  (trap-mode ",
                xa_ir_sexp_esc(tm_str),
                ")\n",
                "  (trap-symbol ",
                (if tsym.is_none() { "nil" } else { xa_ir_sexp_esc(tsym) }),
                ")\n",
                "  (trap-offset ",
                (if oob_off.is_none() { "nil" } else { oob_off.to_string() }),
                ")\n",
                "  (leaves\n",
                xa_fs_symmap_leaves_sexp(lay, code_bytes, None),
                "  )\n",
                "  (relocations\n",
                xa_fs_symmap_relocs_sexp(r4s, None),
                "  ))\n"
            ]
        )
    }
}

/// Relabel x86-64 leaf entry `(0 nm)`, tail-call `(7 nm)`, and intra-module call `(9 nm)` to `xfn:<nm>` for canonical `--emit-mir`.
// local
fn xa_fs_mir_x64_relabel(ir: Val, leaf_set: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        let op = head(ins);
        let ins1 = if (((op == 0) || (op == 7) || (op == 9)) &&
                stringp(nth(1, ins)) &&
                leaf_set.contains_key(nth(1, ins))) {
            cons(op, cons(concat("xfn:", nth(1, ins)), tail(tail(ins))))
        } else {
            ins
        };
        xa_fs_mir_x64_relabel(tail(ir), leaf_set, cons(ins1, acc))
    }
}

/// Compute AArch64 stack frame size in bytes from prologue `stp-pre` and `sub-i sp, sp, imm`.
// local
fn xa_fs_a64_frame_bytes(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        acc
    } else {
        let ins = head(ir);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) || al_eq(op, sym("mov-rr"))) {
            xa_fs_a64_frame_bytes(tail(ir), acc)
        } else if (al_eq(op, sym("stp-pre")) && (nth(3, ins) == 31) && (nth(4, ins) < 0)) {
            xa_fs_a64_frame_bytes(tail(ir), al_wrap((acc + al_wrap((al_wrap((0 - nth(4, ins))) * 8)))))
        } else if (al_eq(op, sym("sub-i")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)) {
            xa_fs_a64_frame_bytes(tail(ir), al_wrap((acc + nth(3, ins))))
        } else {
            acc
        }
    }
}

/// Serialize x86-64 per-leaf canonical MIR entries for `(xa-air-mir-dump "x64-alien-s" nil nil (...))`.
// local
fn xa_fs_mir_x64_entries(prepped: Val, leaves: Val, leaf_set: Val, acc: Val) -> Val {
    if prepped.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let ir = xa_fs_mir_x64_relabel(tail(head(prepped)), leaf_set, None);
        let mir_nm = concat("xfn:", nth(0, head(leaves)));
        let ent = bytes_concat(vec!["(", xa_ir_sexp_esc(mir_nm), " 0 0 t\n", xa_ir_sexp_list(ir), " nil)\n"]);
        xa_fs_mir_x64_entries(tail(prepped), tail(leaves), leaf_set, cons(ent, acc))
    }
}

/// Serialize AArch64 per-leaf canonical MIR entries for `(xa-air-a64-mir-dump-v2 "a64-alien-s" nil nil (...))`.
// local
fn xa_fs_mir_a64_entries(prepped: Val, lfuncs: Val, acc: Val) -> Val {
    if prepped.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let ir = tail(head(prepped));
        let afn = head(lfuncs);
        let nm = xa_air_fn_name(afn);
        let fb = xa_fs_a64_frame_bytes(ir, 0);
        let ent = bytes_concat(
            vec![
                "(",
                xa_ir_sexp_esc(nm),
                " 0 ",
                fb.to_string(),
                " t\n",
                xa_dump_air_a64_insts(ir),
                " nil",
                xa_be_a64_mir_dump_ev_data(afn, ir, None),
                ")\n"
            ]
        );
        xa_fs_mir_a64_entries(tail(prepped), tail(lfuncs), cons(ent, acc))
    }
}

/// Emit canonical post-relaxation MIR dump keeping `"rt_prim_oob"` and unprefixed canonical labels.
// local
fn xa_fs_build_mir(isa: Val, prepped: Val, leaves: Val, lfuncs: Val) -> Val {
    if (isa == "x86-64") {
        bytes_concat(
            vec![
                "(xa-air-mir-dump \"x64-alien-s\" nil nil\n(\n",
                xa_fs_mir_x64_entries(prepped, leaves, xa_fs_build_leaf_set(leaves, HashMap::new()), None),
                "))\n"
            ]
        )
    } else {
        bytes_concat(
            vec![
                xa_be_a64_mir_dump_head("a64-alien-s", None, None),
                "(\n",
                xa_fs_mir_a64_entries(prepped, lfuncs, None),
                "))\n"
            ]
        )
    }
}

/// Best-effort unlink of all staged temp file paths in `tmps`.
// local
// !caps: (!fs-rw !try)
fn xa_fs_cleanup_tmps(tmps: Val) -> Val {
    if tmps.is_none() {
        None
    } else {
        let _u = xa_try(
            (|| {
                sys_unlink(head(tmps))
            })
        );
        xa_fs_cleanup_tmps(tail(tmps))
    }
}

/// Write each `(dst . content)` into a private sibling temp file, returning `((tmp . dst) ...)` in order.
// local
// !caps: (!fs-rw !try)
fn xa_fs_stage_files(outputs: Val, ts: Val, idx: Val, staged: Val) -> Val {
    if outputs.is_none() {
        reverse(staged)
    } else {
        let it = head(outputs);
        let dst = head(it);
        let content = tail(it);
        let tmp = concat(dst, concat(".xa-fs-tmp.", concat(ts, concat(".", idx.to_string()))));
        let r = xa_try(
            (|| {
                write_file(tmp, content)
            })
        );
        if (vecp(r) && al_eq(r[0], sym("ok"))) {
            xa_fs_stage_files(tail(outputs), ts, al_wrap((idx + 1)), cons(cons(tmp, dst), staged))
        } else {
            xa_fs_cleanup_tmps(cons(tmp, xa_fs_fst_list(staged, None)));
            panic!("{}", concat("freestanding: failed staging output ", concat(dst, concat(": ", (if vecp(r) { r[1] } else { r }).to_string()))));
        }
    }
}

/// Extract list of `car`s from a list of pairs.
// local
fn xa_fs_fst_list(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_fs_fst_list(tail(ps), cons(head(head(ps)), acc))
    }
}

/// Atomically publish all staged `(tmp . dst)` files via `sys-rename`, cleaning up remaining temps on error.
// local
// !caps: (!fs-rw !try)
fn xa_fs_publish_staged(staged: Val) -> Val {
    if staged.is_none() {
        true
    } else {
        let it = head(staged);
        let tmp = head(it);
        let dst = tail(it);
        let r = xa_try(
            (|| {
                sys_rename(tmp, dst)
            })
        );
        if (vecp(r) && al_eq(r[0], sym("ok"))) {
            xa_fs_publish_staged(tail(staged))
        } else {
            xa_fs_cleanup_tmps(xa_fs_fst_list(staged, None));
            panic!("{}", concat("freestanding: failed publishing output ", concat(dst, concat(": ", (if vecp(r) { r[1] } else { r }).to_string()))));
        }
    }
}

/// Build direct `fn-lbl-map` mapping each leaf raw name to `(list raw nil abi-words)` for both x86-64 and AArch64.
// local
fn xa_fs_build_lmap(leaves: Val, is_x64: Val, m: Val) -> Val {
    if leaves.is_none() {
        m
    } else {
        let lf = head(leaves);
        let raw = nth(0, lf);
        let aw = nth(3, lf);
        xa_fs_build_lmap(tail(leaves), is_x64, map_put(m, raw, vec![raw, None, aw]))
    }
}

/// Build allowed direct-call target set `{raw-leaf-names...} U {"rt_prim_oob"}`.
// local
fn xa_fs_build_call_set(leaves: Val, is_x64: Val, m: Val) -> Val {
    if leaves.is_none() {
        map_put(m, "rt_prim_oob", true)
    } else {
        xa_fs_build_call_set(tail(leaves), is_x64, map_put(m, nth(0, head(leaves)), true))
    }
}

/// Build set of raw leaf names in the module.
// local
fn xa_fs_build_leaf_set(leaves: Val, m: Val) -> Val {
    if leaves.is_none() {
        m
    } else {
        xa_fs_build_leaf_set(tail(leaves), map_put(m, nth(0, head(leaves)), true))
    }
}

/// Validate all parsed freestanding options and return normalized configuration vector.
// local
// !caps: (!fs-ro !try)
fn xa_fs_validate_opts(opts: Val) -> Val {
    let td = xa_tgt_lookup(opts.get("target"));
    let _tchk = if (pairp(td) && al_truthy(&(xa_tgt_freestanding_p(td)))) {
        true
    } else {
        panic!("{}", concat("freestanding: expected freestanding target, got: ", opts.get("target").to_string()))
    };
    let isa = xa_tgt_isa(td);
    let is_x64 = (isa == "x86-64");
    let fpath = opts.get("file");
    let _fchk = if (stringp(fpath) && (fpath.len() > 0)) {
        true
    } else {
        panic!("{}", "freestanding: missing required --file <path.aln>")
    };
    let out_obj = opts.get("out-obj");
    let out_elf = opts.get("out-elf");
    let out_bin = opts.get("out-bin");
    let has_obj = (stringp(out_obj) && (out_obj.len() > 0));
    let has_elf = (stringp(out_elf) && (out_elf.len() > 0));
    let has_bin = (stringp(out_bin) && (out_bin.len() > 0));
    let _pchk = if (al_truthy(&(has_obj)) || al_truthy(&(has_elf)) || al_truthy(&(has_bin))) {
        true
    } else {
        panic!("{}", "freestanding: at least one primary output (--out-obj, --out-elf, or --out-bin) is required")
    };
    let _echk = if ((!al_truthy(&(has_elf))) &&
            (opts.contains_key("base-addr") || opts.contains_key("phys-addr") || opts.contains_key("entry"))) {
        panic!("{}", "freestanding: --base-addr, --phys-addr, and --entry require --out-elf")
    } else {
        true
    };
    let _schk = if ((!al_truthy(&(has_obj))) && opts.contains_key("section")) {
        panic!("{}", "freestanding: --section requires --out-obj")
    } else {
        true
    };
    let sec_name = if opts.contains_key("section") {
        xa_fs_validate_section(opts.get("section"))
    } else {
        ".text"
    };
    let sym_pfx = xa_fs_validate_sym_pfx(opts.get("sym-prefix"));
    let leaf_align = xa_fs_validate_leaf_align(opts.get("leaf-align"), (!al_truthy(&(is_x64))));
    let tm = xa_fs_validate_trap_mode(opts.get("trap-mode"), has_obj, has_elf, has_bin);
    let cwd = sys_getcwd();
    let _alias = xa_fs_check_path_aliases(vec![
        cons("--file", fpath),
        cons("--out-obj", out_obj),
        cons("--out-elf", out_elf),
        cons("--out-bin", out_bin),
        cons("--emit-header", opts.get("emit-header")),
        cons("--emit-symmap", opts.get("emit-symmap")),
        cons("--emit-mir", opts.get("emit-mir"))
    ], HashMap::new(), HashMap::new(), cwd);
    vec![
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
        (!opts.get("o2").is_none()),
        (!opts.get("allow-priv-isa").is_none()),
        (!opts.get("allow-fp-simd").is_none()),
        opts.get("quoted-defs"),
        opts.get("base-addr"),
        opts.get("phys-addr"),
        opts.get("entry")
    ]
}

/// Compile AArch64 AIR-L functions sequentially without IPRA so every `call-leaf` preserves strict AAPCS64 call-clobbers.
// local
fn xa_fs_a64_compile_fns(funcs: Val, lmap: Val, cmod: Val, target: Val, acc: Val) -> Val {
    if funcs.is_none() {
        xa_air_ok(vec![reverse(acc), cmod])
    } else {
        let r = xa_be_a64_compile_fn_with_tgt(head(funcs), lmap, HashMap::new(), cmod, None, true, target);
        if al_truthy(&(xa_air_err_p(r))) {
            r
        } else {
            let pl = tail(r);
            xa_fs_a64_compile_fns(tail(funcs), lmap, nth(1, pl), target, cons(nth(0, pl), acc))
        }
    }
}

/// Compile AIR-L module `lmod` through the x86-64 or AArch64 backend, audit final MIR, layout, and encode.
// local
fn xa_fs_compile_backend(lmod: Val, leaves: Val, priv_m: Val, cfg: Val) -> Val {
    let isa = cfg[1];
    let is_x64 = cfg[2];
    let leaf_align = cfg[12];
    let trap_mode = cfg[13];
    let trap_sym = cfg[14];
    let o2_p = cfg[15];
    let allow_priv = cfg[16];
    let allow_fp = cfg[17];
    let ext_trap_p = (!(al_eq(trap_mode, sym("inline"))));
    let lmap = xa_fs_build_lmap(leaves, is_x64, HashMap::new());
    let call_m = xa_fs_build_call_set(leaves, is_x64, HashMap::new());
    let cmod0 = if (al_truthy(&(is_x64)) && al_truthy(&(o2_p))) {
        xa_cmod_set_o2(xa_cmod_new(), true)
    } else {
        xa_cmod_new()
    };
    let cres = if al_truthy(&(is_x64)) {
        xa_be_x64_compile_mod_full_opts_ex(lmod, lmap, cmod0, None, true, None, true, ext_trap_p)
    } else {
        xa_fs_a64_compile_fns(xa_air_mod_funcs(lmod), lmap, cmod0, xa_air_ra_target_a64(), None)
    };
    let _cerr = if al_truthy(&(xa_air_err_p(cres))) {
        panic!("{}", concat("freestanding backend failed: ", tail(cres).to_string()))
    } else {
        true
    };
    let raw_irs = nth(0, tail(cres));
    let cmod1 = nth(1, tail(cres));
    let _nd = if xa_cmod_xcmdata(cmod1).is_none() {
        true
    } else {
        panic!("{}", "freestanding: generated constant/data pool is forbidden on freestanding targets")
    };
    let prepped = if al_truthy(&(is_x64)) {
        xa_fs_x64_prep_leaves(raw_irs, cmod1, o2_p, ext_trap_p, leaf_align, al_wrap((xa_fs_x64_max_lbl_all(raw_irs, 1000) + 1)), None)
    } else {
        xa_fs_a64_prep_leaves(raw_irs, None)
    };
    let audit_irs = xa_fs_cdr_list(prepped, None);
    let _ma = xa_fs_audit_mir(audit_irs, leaves, isa, call_m, allow_priv, allow_fp, ext_trap_p);
    let has_oob = xa_fs_any_oob_p(prepped, is_x64);
    let lay_res = xa_fs_layout_leaves(prepped, leaves, isa, leaf_align, priv_m, 0, 0, None, None);
    let enc = xa_fs_encode_authoritative(nth(0, lay_res), nth(2, lay_res), isa, leaf_align, has_oob, trap_mode, trap_sym);
    vec![prepped, has_oob, nth(1, lay_res), enc]
}

/// Extract list of `cdr`s from a list of pairs in order.
// local
fn xa_fs_cdr_list(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_fs_cdr_list(tail(ps), cons(tail(head(ps)), acc))
    }
}

/// Assemble all requested output `(path . bytes)` pairs before any file is written.
// local
fn xa_fs_build_outputs(cfg: Val, structs: Val, leaves: Val, lfuncs: Val, prepped: Val, has_oob: Val, lay: Val, enc: Val) -> Val {
    let td = cfg[0];
    let isa = cfg[1];
    let is_x64 = cfg[2];
    let out_obj = cfg[4];
    let out_elf = cfg[5];
    let out_bin = cfg[6];
    let emit_hdr = cfg[7];
    let emit_sym = cfg[8];
    let emit_mir = cfg[9];
    let sec_name = cfg[10];
    let leaf_align = cfg[12];
    let trap_mode = cfg[13];
    let trap_sym = cfg[14];
    let code_bytes = nth(0, enc);
    let trelocs = nth(1, enc);
    let r4s = nth(2, enc);
    let oob_off = nth(3, enc);
    let outs = None;
    let outs_2 = if stringp(emit_hdr) {
        cons(cons(emit_hdr, xa_fs_build_header(emit_hdr, structs, leaves)), outs)
    } else {
        outs
    };
    let outs_3 = if stringp(emit_mir) {
        cons(cons(emit_mir, xa_fs_build_mir(isa, prepped, leaves, lfuncs)), outs_2)
    } else {
        outs_2
    };
    let outs_4 = if stringp(emit_sym) {
        cons(
            cons(
                emit_sym,
                xa_fs_build_symmap(emit_sym, xa_tgt_name(td), isa, sec_name, leaf_align, code_bytes, has_oob, trap_mode, trap_sym, oob_off, lay, r4s)
            ),
            outs_3
        )
    } else {
        outs_3
    };
    let outs_5 = (if stringp(out_bin) { cons(cons(out_bin, code_bytes), outs_4) } else { outs_4 });
    let outs_6 = if stringp(out_obj) {
        cons(
            cons(
                out_obj,
                xa_fs_build_obj(isa, code_bytes, trelocs, r4s, oob_off, has_oob, trap_mode, trap_sym, lay, sec_name, leaf_align)
            ),
            outs_5
        )
    } else {
        outs_5
    };
    let outs_7 = if stringp(out_elf) {
        {
            let eoff = xa_fs_find_entry_off(cfg[21], lay);
            let ap = xa_fs_validate_elf_addrs(cfg[19], cfg[20], code_bytes.len(), is_x64);
            cons(
                cons(
                    out_elf,
                    xa_fs_build_elf(is_x64, code_bytes, lay, oob_off, leaf_align, head(ap), tail(ap), eoff)
                ),
                outs_6
            )
        }
    } else {
        outs_6
    };
    reverse(outs_7)
}

/// Return `t` when AIR-L op `op` accepts a non-imm32 `i64` immediate suitable for freestanding loop hoisting on `is-x64`.
// local
fn xa_fs_hl_op_p(op: Val, is_x64: Val) -> Val {
    if (op == "l.mul") {
        true
    } else {
        if (op == "l.mulh") {
            true
        } else {
            if (op == "l.umulh") {
                true
            } else {
                if (op == "l.add") {
                    true
                } else {
                    if (op == "l.sub") {
                        true
                    } else {
                        if (op == "l.eq") {
                            true
                        } else {
                            if (op == "l.ne") {
                                true
                            } else {
                                if (op == "l.lt") {
                                    true
                                } else {
                                    if (op == "l.le") {
                                        true
                                    } else {
                                        if (op == "l.gt") {
                                            true
                                        } else {
                                            if (op == "l.ge") {
                                                true
                                            } else {
                                                if (op == "l.ult") {
                                                    true
                                                } else {
                                                    if (op == "l.ule") {
                                                        true
                                                    } else {
                                                        if (op == "l.ugt") {
                                                            true
                                                        } else {
                                                            if (op == "l.uge") {
                                                                true
                                                            } else {
                                                                if al_truthy(&(is_x64)) {
                                                                    ((op == "l.and") || ((op == "l.or") || (op == "l.xor")))
                                                                } else {
                                                                    None
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Return `c` when operand `arg` is a non-imm32 `i64` immediate (excluding `l.add` with `0`), else `nil`.
// local
fn xa_fs_hl_big_imm(op: Val, arg: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(arg), sym("imm-i")) &&
        (!((op == "l.add") && (arg == vec![sym("imm-i"), 0])))) {
        let c = xa_air_v_op_arg1(arg);
        if (numberp(c) && (!f64p(c)) && (!al_truthy(&(xa_air_opt_kb_imm32_p(c))))) {
            c
        } else {
            None
        }
    } else {
        None
    }
}

/// Tally non-imm32 `i64` immediate operand occurrences in `insts[i..n)` into `(cnt-m . keys)`.
// local
fn xa_fs_hl_count_insts(insts: Val, i: Val, n: Val, is_x64: Val, cnt_m: Val, ks: Val) -> Val {
    if (i >= n) {
        cons(cnt_m, ks)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_fs_hl_op_p(op, is_x64))) && pairp(args) && pairp(tail(args))) {
            let c0 = xa_fs_hl_big_imm(op, nth(0, args));
            let c1 = xa_fs_hl_big_imm(op, nth(1, args));
            let r0 = if c0.is_none() {
                cons(cnt_m, ks)
            } else {
                {
                    let p = (if cnt_m.contains_key(c0) { cnt_m.get(c0) } else { 0 });
                    cons(map_put(cnt_m, c0, al_wrap((p + 1))), (if (p == 0) { cons(c0, ks) } else { ks }))
                }
            };
            let cm1 = head(r0);
            let ks1 = tail(r0);
            let r1 = if c1.is_none() {
                r0
            } else {
                {
                    let p = (if cm1.contains_key(c1) { cm1.get(c1) } else { 0 });
                    cons(map_put(cm1, c1, al_wrap((p + 1))), (if (p == 0) { cons(c1, ks1) } else { ks1 }))
                }
            };
            xa_fs_hl_count_insts(insts, al_wrap((i + 1)), n, is_x64, head(r1), tail(r1))
        } else {
            xa_fs_hl_count_insts(insts, al_wrap((i + 1)), n, is_x64, cnt_m, ks)
        }
    }
}

/// Tally non-imm32 `i64` immediate occurrences across all loop blocks `bids`.
// local
fn xa_fs_hl_count_blks(bids: Val, bm: Val, is_x64: Val, cnt_m: Val, ks: Val) -> Val {
    if bids.is_none() {
        cons(cnt_m, ks)
    } else {
        let iv = bm.get(head(bids));
        let r = xa_fs_hl_count_insts(iv, 0, iv.len(), is_x64, cnt_m, ks);
        xa_fs_hl_count_blks(tail(bids), bm, is_x64, head(r), tail(r))
    }
}

/// Scan preheader instructions `iv[i..n)` for existing non-imm32 `(= (v i64) (l.add (imm-i k) (imm-i 0)))` defs into `k -> v`.
// local
fn xa_fs_hl_pre_defs(iv: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let k = if ((op == "l.add") &&
                pairp(dsts) &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                pairp(args) &&
                pairp(tail(args)) &&
                (nth(1, args) == vec![sym("imm-i"), 0]) &&
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i"))) {
            xa_air_v_op_arg1(nth(0, args))
        } else {
            None
        };
        let m1 = if ((!k.is_none()) && numberp(k) && (!f64p(k)) && (!al_truthy(&(xa_air_opt_kb_imm32_p(k))))) {
            map_put(m, k, nth(0, head(dsts)))
        } else {
            m
        };
        xa_fs_hl_pre_defs(iv, al_wrap((i + 1)), n, m1)
    }
}

/// Pick the highest-frequency unchosen constant from `ks` in `cnt-m`.
// local
fn xa_fs_hl_pick_best(ks: Val, cnt_m: Val, taken: Val, best_k: Val, best_w: Val) -> Val {
    if ks.is_none() {
        best_k
    } else {
        let k = head(ks);
        let w = cnt_m.get(k);
        if ((!taken.contains_key(k)) && (w > best_w)) {
            xa_fs_hl_pick_best(tail(ks), cnt_m, taken, k, w)
        } else {
            xa_fs_hl_pick_best(tail(ks), cnt_m, taken, best_k, best_w)
        }
    }
}

/// Select up to `rem` constants to hoist into preheader, reusing preheader defs in `pre-m` when present.
/// Returns `(list km pins-km pins id)` where `pins-km` holds only newly prepended constants (dominating all of `pre`).
// local
fn xa_fs_hl_pick_n(ks: Val, cnt_m: Val, pre_m: Val, valtbl: Val, rem: Val, id: Val, km: Val, pkm: Val, ins_acc: Val) -> Val {
    if (rem <= 0) {
        vec![km, pkm, reverse(ins_acc), id]
    } else {
        let bk = xa_fs_hl_pick_best(ks, cnt_m, km, None, 0);
        if bk.is_none() {
            vec![km, pkm, reverse(ins_acc), id]
        } else if pre_m.contains_key(bk) {
            xa_fs_hl_pick_n(ks, cnt_m, pre_m, valtbl, al_wrap((rem - 1)), id, map_put(km, bk, pre_m.get(bk)), pkm, ins_acc)
        } else {
            let fr = xa_air_opt_fresh_var("_fshk_", id, valtbl);
            let vn = head(fr);
            let mi = xa_air_mk_inst(
                vec![vec![vn, "i64"]],
                "l.add",
                vec![vec![sym("imm-i"), bk], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            );
            xa_fs_hl_pick_n(ks, cnt_m, pre_m, valtbl, al_wrap((rem - 1)), tail(fr), map_put(km, bk, vn), map_put(pkm, bk, vn), cons(mi, ins_acc))
        }
    }
}

/// Rewrite hoisted immediate operands in `insts[i..n)` to `(var vn)` according to `km`; returns new vec or `nil`.
// local
fn xa_fs_hl_rw_insts(insts: Val, i: Val, n: Val, is_x64: Val, km: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_fs_hl_op_p(op, is_x64))) && pairp(args) && pairp(tail(args))) {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            let c0 = xa_fs_hl_big_imm(op, a0);
            let c1 = xa_fs_hl_big_imm(op, a1);
            let h0 = ((!c0.is_none()) && km.contains_key(c0));
            let h1 = ((!c1.is_none()) && km.contains_key(c1));
            if (al_truthy(&(h0)) || al_truthy(&(h1))) {
                let na0 = (if al_truthy(&(h0)) { vec![sym("var"), km.get(c0)] } else { a0 });
                let na1 = (if al_truthy(&(h1)) { vec![sym("var"), km.get(c1)] } else { a1 });
                let nins = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    cons(na0, cons(na1, tail(tail(args)))),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_fs_hl_rw_insts(insts, al_wrap((i + 1)), n, is_x64, km, cons(nins, acc), true)
            } else {
                xa_fs_hl_rw_insts(insts, al_wrap((i + 1)), n, is_x64, km, cons(ins, acc), chg)
            }
        } else {
            xa_fs_hl_rw_insts(insts, al_wrap((i + 1)), n, is_x64, km, cons(ins, acc), chg)
        }
    }
}

/// Rewrite hoisted immediate operands across every block in `bids`.
// local
fn xa_fs_hl_rw_blks(bids: Val, bm: Val, is_x64: Val, km: Val) -> Val {
    if bids.is_none() {
        bm
    } else {
        let b = head(bids);
        let iv = bm.get(b);
        let nv = xa_fs_hl_rw_insts(iv, 0, iv.len(), is_x64, km, None, None);
        xa_fs_hl_rw_blks(tail(bids), (if nv.is_none() { bm } else { map_put(bm, b, nv) }), is_x64, km)
    }
}

/// Prepend `pins` at the start of `pv` (before existing instructions so `br` compare-branch fusion stays intact).
// local
fn xa_fs_hl_vec_prepend(pins: Val, pv: Val, i: Val, n: Val, acc: Val) -> Val {
    if pairp(pins) {
        xa_fs_hl_vec_prepend(tail(pins), pv, i, n, cons(head(pins), acc))
    } else if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_fs_hl_vec_prepend(None, pv, al_wrap((i + 1)), n, cons(al_vec_ref(pv, i), acc))
    }
}

/// Hoist non-imm32 loop-invariant constants across all natural loops `hdrs` into their preheaders.
// local
fn xa_fs_hl_loops(hdrs: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, blocks: Val, blkidx: Val, valtbl: Val, bm: Val, entry_ins: Val, id: Val, is_x64: Val, chg: Val) -> Val {
    if hdrs.is_none() {
        vec![bm, entry_ins, id, chg]
    } else {
        let h = head(hdrs);
        let li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl);
        let bids = nth(1, li);
        let pre = nth(2, li);
        if (pre.is_none() ||
            (numberp(pre) && hm.contains_key(pre)) ||
            (!(al_truthy(&(xa_air_opt_lh_loop_safe_p(bids, bm)))))) {
            xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, is_x64, chg)
        } else {
            let cr = xa_fs_hl_count_blks(bids, bm, is_x64, HashMap::new(), None);
            let pre_m = if al_eq(pre, sym("entry")) {
                HashMap::new()
            } else {
                {
                    let e0 = bm.get(0);
                    let pm0 = xa_fs_hl_pre_defs(e0, 0, e0.len(), HashMap::new());
                    if (numberp(pre) && (!(pre == 0))) {
                        let pv0 = bm.get(pre);
                        xa_fs_hl_pre_defs(pv0, 0, pv0.len(), pm0)
                    } else {
                        pm0
                    }
                }
            };
            let pr = xa_fs_hl_pick_n(tail(cr), head(cr), pre_m, valtbl, 4, id, HashMap::new(), HashMap::new(), None);
            let km = nth(0, pr);
            let pkm = nth(1, pr);
            let pins = nth(2, pr);
            let nid = nth(3, pr);
            if (km.len() == 0) {
                xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, nid, is_x64, chg)
            } else {
                let bm1 = xa_fs_hl_rw_blks(bids, bm, is_x64, km);
                if pins.is_none() {
                    xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, entry_ins, nid, is_x64, true)
                } else if al_eq(pre, sym("entry")) {
                    xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, xa_append_fast(entry_ins, pins), nid, is_x64, true)
                } else {
                    let pv = bm1.get(pre);
                    let pv_rw = xa_fs_hl_rw_insts(pv, 0, pv.len(), is_x64, pkm, None, None);
                    let pv2 = (if pv_rw.is_none() { pv } else { pv_rw });
                    let npv = xa_fs_hl_vec_prepend(pins, pv2, 0, pv2.len(), None);
                    xa_fs_hl_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, map_put(bm1, pre, npv), entry_ins, nid, is_x64, true)
                }
            }
        }
    }
}

/// Compute nearest common dominator of block ids `a` and `b` using immediate-dominator map `idom` and RPO numbering `rn`.
// local
fn xa_fs_hl_lca(a: Val, b: Val, idom: Val, rn: Val) -> Val {
    if (a == b) {
        a
    } else if (rn.get(a) > rn.get(b)) {
        let pa = idom.get(a);
        if (pa.is_none() || (pa == a)) {
            0
        } else {
            xa_fs_hl_lca(pa, b, idom, rn)
        }
    } else {
        let pb = idom.get(b);
        if (pb.is_none() || (pb == b)) {
            0
        } else {
            xa_fs_hl_lca(a, pb, idom, rn)
        }
    }
}

/// Collect per-constant `(lca-blk . use-count)` across reachable blocks `b..nb-1` for both `l.add (imm-i k) 0` and big `imm-i k`.
// local
fn xa_fs_hl_scan_const_blks(bm: Val, b: Val, nb: Val, is_x64: Val, idom: Val, rn: Val, lca_m: Val, cnt_m: Val, ks: Val) -> Val {
    if (b >= nb) {
        vec![lca_m, cnt_m, ks]
    } else if (!rn.contains_key(b)) {
        xa_fs_hl_scan_const_blks(bm, al_wrap((b + 1)), nb, is_x64, idom, rn, lca_m, cnt_m, ks)
    } else {
        let iv = bm.get(b);
        let cm = head(xa_fs_hl_count_insts(iv, 0, iv.len(), is_x64, HashMap::new(), None));
        let pm = xa_fs_hl_pre_defs(iv, 0, iv.len(), HashMap::new());
        let r = xa_fs_hl_upd_blks(xa_append_fast(map_keys(cm), map_keys(pm)), b, idom, rn, lca_m, cnt_m, ks);
        xa_fs_hl_scan_const_blks(bm, al_wrap((b + 1)), nb, is_x64, idom, rn, nth(0, r), nth(1, r), nth(2, r))
    }
}

/// Update `(lca-m cnt-m ks)` with every constant in `ck` seen in block `b`.
// local
fn xa_fs_hl_upd_blks(ck: Val, b: Val, idom: Val, rn: Val, lca_m: Val, cnt_m: Val, ks: Val) -> Val {
    if ck.is_none() {
        vec![lca_m, cnt_m, ks]
    } else {
        let k = head(ck);
        if lca_m.contains_key(k) {
            xa_fs_hl_upd_blks(tail(ck), b, idom, rn, map_put(lca_m, k, xa_fs_hl_lca(lca_m.get(k), b, idom, rn)), map_put(cnt_m, k, al_wrap((cnt_m.get(k) + 1))), ks)
        } else {
            xa_fs_hl_upd_blks(tail(ck), b, idom, rn, map_put(lca_m, k, b), map_put(cnt_m, k, 1), cons(k, ks))
        }
    }
}

/// Filter constants appearing in `>= 2` blocks whose LCA is `lca` (never promoting across calls).
// local
fn xa_fs_hl_pick_multi(ks: Val, lca_m: Val, cnt_m: Val, valtbl: Val, id: Val, target_m: Val, km: Val, pins_m: Val) -> Val {
    if ks.is_none() {
        vec![km, pins_m]
    } else {
        let k = head(ks);
        if (cnt_m.get(k) < 2) {
            xa_fs_hl_pick_multi(tail(ks), lca_m, cnt_m, valtbl, id, target_m, km, pins_m)
        } else {
            let lca = lca_m.get(k);
            let fr = xa_air_opt_fresh_var("_fslca_", id, valtbl);
            let vn = head(fr);
            let mi = xa_air_mk_inst(
                vec![vec![vn, "i64"]],
                "l.add",
                vec![vec![sym("imm-i"), k], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            );
            let prev = (if pins_m.contains_key(lca) { pins_m.get(lca) } else { None });
            xa_fs_hl_pick_multi(tail(ks), lca_m, cnt_m, valtbl, tail(fr), map_put(target_m, k, lca), map_put(km, k, vn), map_put(pins_m, lca, cons(mi, prev)))
        }
    }
}

/// Replace `(= (old i64) (l.add (imm-i k) (imm-i 0)))` for `k` in `km` by recording `old -> (var new)` in `subst`, dropping old def.
// local
fn xa_fs_hl_drop_dups(iv: Val, i: Val, n: Val, km: Val, acc: Val, subst: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), subst)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let k = if ((op == "l.add") &&
                pairp(dsts) &&
                (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
                pairp(args) &&
                pairp(tail(args)) &&
                (nth(1, args) == vec![sym("imm-i"), 0]) &&
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i"))) {
            xa_air_v_op_arg1(nth(0, args))
        } else {
            None
        };
        if ((!k.is_none()) && km.contains_key(k)) {
            xa_fs_hl_drop_dups(iv, al_wrap((i + 1)), n, km, acc, map_put(subst, nth(0, head(dsts)), vec![sym("var"), km.get(k)]))
        } else {
            xa_fs_hl_drop_dups(iv, al_wrap((i + 1)), n, km, cons(ins, acc), subst)
        }
    }
}

/// Apply LCA constant deduplication across all blocks `b..nb-1` (only for call-free functions).
// local
fn xa_fs_hl_dedup_lca_pass1(bm: Val, b: Val, nb: Val, is_x64: Val, km: Val, pins_m: Val, subst: Val) -> Val {
    if (b >= nb) {
        cons(bm, subst)
    } else {
        let iv0 = bm.get(b);
        let dr = xa_fs_hl_drop_dups(iv0, 0, iv0.len(), km, None, subst);
        let iv1 = head(dr);
        let rw = xa_fs_hl_rw_insts(iv1, 0, iv1.len(), is_x64, km, None, None);
        let iv2 = (if rw.is_none() { iv1 } else { rw });
        let iv3 = if pins_m.contains_key(b) {
            xa_fs_hl_vec_prepend(pins_m.get(b), iv2, 0, iv2.len(), None)
        } else {
            iv2
        };
        xa_fs_hl_dedup_lca_pass1(map_put(bm, b, iv3), al_wrap((b + 1)), nb, is_x64, km, pins_m, tail(dr))
    }
}

/// Substitute dropped duplicate `l.add (imm-i k) 0` variable names across every instruction and terminator of `blocks`.
// local
fn xa_fs_hl_subst_blks(blks: Val, subst: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(blks);
        let iv = xa_air_blk_insts(blk);
        let niv = xa_air_opt_subst_insts_if_changed(iv, 0, iv.len(), subst);
        let ntm = if xa_air_blk_term(blk).is_none() {
            None
        } else {
            xa_air_opt_subst_term(xa_air_blk_term(blk), subst)
        };
        let nblk = xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            niv,
            ntm,
            xa_air_blk_attrs(blk)
        );
        xa_fs_hl_subst_blks(tail(blks), subst, cons(nblk, acc))
    }
}

/// True when every block `b..nb-1` is free of calls/barriers (`xa-air-opt-lh-loop-safe-p`).
// local
fn xa_fs_hl_all_safe_p(bm: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else if (!(al_truthy(&(xa_air_opt_lh_loop_safe_p(vec![b], bm))))) {
        None
    } else {
        xa_fs_hl_all_safe_p(bm, al_wrap((b + 1)), nb)
    }
}

/// Hoist non-imm32 `i64` constants out of call-free natural loops and share cross-block duplicates at their dominator LCA.
// local
fn xa_fs_hoist_imm64_fn(fn_: Val, is_x64: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb <= 1) ||
        blkidx.is_none() ||
        (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)))) {
        fn_
    } else {
        let valtbl = xa_air_fn_valtbl(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, HashMap::new());
        if (hm.len() == 0) {
            fn_
        } else {
            let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let bm0 = xa_air_opt_licm_bm_init(blocks, 0, nb, HashMap::new());
            let hdrs = xa_air_opt_licm_headers(rpo, hm, None);
            let res = xa_fs_hl_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm0, None, 0, is_x64, None);
            let bm1 = nth(0, res);
            let do_lca = (if (nth(1, res)).is_none() { xa_fs_hl_all_safe_p(bm1, 0, nb) } else { None });
            let sc = if al_truthy(&(do_lca)) {
                xa_fs_hl_scan_const_blks(bm1, 0, nb, is_x64, idom, rn, HashMap::new(), HashMap::new(), None)
            } else {
                None
            };
            let pm = if sc.is_none() {
                None
            } else {
                xa_fs_hl_pick_multi(nth(2, sc), nth(0, sc), nth(1, sc), valtbl, 0, HashMap::new(), HashMap::new(), HashMap::new())
            };
            let has_lca = ((!pm.is_none()) && ((nth(0, pm)).len() > 0));
            let lp = if al_truthy(&(has_lca)) {
                xa_fs_hl_dedup_lca_pass1(bm1, 0, nb, is_x64, nth(0, pm), nth(1, pm), HashMap::new())
            } else {
                None
            };
            let bm2 = (if al_truthy(&(has_lca)) { head(lp) } else { bm1 });
            let subst = (if al_truthy(&(has_lca)) { tail(lp) } else { None });
            let chg = al_or(nth(3, res), || has_lca);
            if (!al_truthy(&(chg))) {
                fn_
            } else {
                let blks0 = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, bm2, None);
                let blks1 = if (al_truthy(&(has_lca)) && (subst.len() > 0)) {
                    xa_fs_hl_subst_blks(blks0, subst, None)
                } else {
                    blks0
                };
                let blks2 = if (nth(1, res)).is_none() {
                    blks1
                } else {
                    xa_air_opt_licm_entry_pre(blks1, nth(1, res), blkidx, valtbl)
                };
                xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(blks2))
            }
        }
    }
}

/// Attach `"loop-opt"` and `"no-loop-vec"` to each freestanding `-O2` AIR-L function so full scalar AIR-L `-O2` runs.
// local
fn xa_fs_tag_o2_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let as0 = xa_air_fn_attrs(fn_);
        let as1 = (if al_truthy(&(xa_air_v_has_attr_p(as0, "loop-opt"))) { as0 } else { cons("loop-opt", as0) });
        let as2 = if al_truthy(&(xa_air_v_has_attr_p(as1, "no-loop-vec"))) {
            as1
        } else {
            cons("no-loop-vec", as1)
        };
        let nfn = xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            as2
        );
        xa_fs_tag_o2_fns(tail(fns), cons(nfn, acc))
    }
}

/// Apply `xa-fs-hoist-imm64-fn` to every function in a freestanding `-O2` AIR-L module.
// local
fn xa_fs_hoist_imm64_fns(fns: Val, is_x64: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_fs_hoist_imm64_fns(tail(fns), is_x64, cons(xa_fs_hoist_imm64_fn(head(fns), is_x64), acc))
    }
}

/// Run freestanding AIR-L optimization (`-O2` attaches `loop-opt` + `no-loop-vec` and hoists non-imm32 loop constants).
// local
fn xa_fs_opt_lmod(m0: Val, o2_p: Val, is_x64: Val) -> Val {
    let m1 = if al_truthy(&(o2_p)) {
        xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_fs_tag_o2_fns(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        )
    } else {
        m0
    };
    let opt = xa_air_opt_l_mod(m1);
    let lmod0 = if al_truthy(&(xa_air_err_p(opt))) {
        panic!("{}", concat("freestanding AIR-L opt failed: ", tail(opt).to_string()))
    } else {
        tail(opt)
    };
    if al_truthy(&(o2_p)) {
        xa_air_mk_mod(
            xa_air_mod_name(lmod0),
            xa_air_mod_data(lmod0),
            xa_fs_hoist_imm64_fns(xa_air_mod_funcs(lmod0), is_x64, None),
            xa_air_mod_attrs(lmod0)
        )
    } else {
        lmod0
    }
}

/// Main freestanding compiler CLI entrypoint (`x86-64-none`, `aarch64-none`); returns `0` on success.
// !caps: (!io !fs !try)
pub fn xa_fs_compile_cli(av: Val) -> Val {
    let opts = xa_fs_parse_cli(av, HashMap::new());
    let cfg = xa_fs_validate_opts(opts);
    let isa = cfg[1];
    let is_x64 = cfg[2];
    let fpath = cfg[3];
    let sym_pfx = cfg[11];
    let trap_mode = cfg[13];
    let trap_sym = cfg[14];
    let o2_p = cfg[15];
    let allow_priv = cfg[16];
    let allow_fp = cfg[17];
    let qdefs = cfg[18];
    let raw_forms = xa_std_parse_lisp(read_file(fpath));
    let forms = (if qdefs.is_none() { raw_forms } else { xa_fs_extract_qdefs(raw_forms, qdefs) });
    let meta = xa_fs_scan_src_meta(forms, sym_pfx, allow_fp, None, None);
    let structs = head(meta);
    let leaves = tail(meta);
    let _nonempty = if pairp(leaves) {
        true
    } else {
        panic!("{}", "freestanding: module contains zero leaf definitions")
    };
    let _sval = xa_fs_validate_leaf_syms(leaves, trap_mode, trap_sym, HashMap::new());
    let routines = xa_air_rt_s_expand_mod(forms);
    let m0 = xa_air_rt_lower_mod("freestanding", routines, isa);
    let lmod = xa_fs_opt_lmod(m0, o2_p, is_x64);
    let vr = xa_air_verify_mod_opts(lmod, true);
    let _vchk = if al_truthy(&(head(vr))) {
        true
    } else {
        panic!("{}", concat("freestanding AIR verify failed: ", xa_air_drv_join_errs(nth(1, vr), "")))
    };
    let priv_m = xa_fs_audit_lmod(lmod, isa, xa_fs_build_leaf_set(leaves, HashMap::new()), allow_priv, allow_fp);
    let be = xa_fs_compile_backend(lmod, leaves, priv_m, cfg);
    let outs = xa_fs_build_outputs(cfg, structs, leaves, xa_air_mod_funcs(lmod), nth(0, be), nth(1, be), nth(2, be), nth(3, be));
    let staged = xa_fs_stage_files(outs, (&xa_xif_sha256_hex(sys_random_bytes(16))[0..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, None);
    let _pub = xa_fs_publish_staged(staged);
    0
}

