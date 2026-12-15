// [Alien pure view (rust) | 51 fns, 0 structs | 14 effectful]
// effects: sys-exec=6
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

/// Self-test helper appending an x86-64 RIP-relative instruction prefix, 4-byte placeholder, and TEXT_REL32 record.
pub fn xal_emit_rip(code_rev: XalStrlist, rels_rev: Vec<XalIntstrpair>, cur_len: i64, pfx_bytes: String, sym_2: String) -> Val {
    let plen = pfx_bytes.len();
    let rel_off = al_wrap((cur_len + plen));
    let nc = cons(bytes_u32(0), cons(pfx_bytes, code_rev));
    let nr = cons(cons(rel_off, sym_2), rels_rev);
    (nc, nr, al_wrap((rel_off + 4)))
}

/// Self-test helper appending literal machine code bytes to the synthetic object code buffer.
pub fn xal_emit_raw(code_rev: XalStrlist, cur_len: i64, b: String) -> Val {
    (cons(b, code_rev), al_wrap((cur_len + b.len())))
}

/// Construct a synthetic x86-64 XaoObject verifying global bounds, exports table, and cross-object relocations (returns exit code 42).
pub fn xal_self_test_build_obj2() -> Vec<Val> {
    xal_binds(
        ((c1(r1, l1))(xal_emit_rip(None, None, 0, xal_bytes_of(vec![72, 141, 5]), "xg_const_val")))(
            c2(l2)(xal_emit_raw(c1, l1, xal_bytes_of(vec![72, 199, 0, 10, 0, 0, 0]))),
            (c3(r3, l3))(xal_emit_rip(c2, r1, l2, xal_bytes_of(vec![72, 141, 5]), "xm_mut_accum")),
            c4(l4)(xal_emit_raw(c3, l3, xal_bytes_of(vec![72, 199, 0, 2, 0, 0, 0, 195])))
        ),
        {
            let pad = xal_align_pad(l4, 16);
            let c5 = (if (pad > 0) { cons(xal_nops(pad), c4) } else { c4 });
            let fn_off = al_wrap((l4 + pad));
            xal_binds(
                ((c6(r6, l6))(xal_emit_rip(c5, r3, fn_off, xal_bytes_of(vec![72, 141, 53]), "obj2_glob_bounds")))(
                    c7(l7)(xal_emit_raw(c6, l6, xal_bytes_of(vec![72, 139, 6, 72, 59, 70, 8, 116, 6, 184, 91, 0, 0, 0, 195]))),
                    (c8(r8, l8))(xal_emit_rip(c7, r6, l7, xal_bytes_of(vec![72, 141, 21]), "xg_const_val")),
                    c9(l9)(xal_emit_raw(c8, l8, xal_bytes_of(vec![72, 59, 86, 8, 115, 6, 184, 92, 0, 0, 0, 195, 72, 59, 86, 16, 114, 6, 184, 92, 0, 0, 0, 195]))),
                    c10(l10)(xal_emit_raw(c9, l9, xal_bytes_of(vec![72, 139, 70, 16, 72, 59, 70, 24, 116, 6, 184, 93, 0, 0, 0, 195]))),
                    (c11(r11, l11))(xal_emit_rip(c10, r8, l10, xal_bytes_of(vec![72, 141, 13]), "xm_mut_accum")),
                    c12(l12)(xal_emit_raw(c11, l11, xal_bytes_of(vec![72, 59, 78, 24, 115, 6, 184, 94, 0, 0, 0, 195, 72, 59, 78, 32, 114, 6, 184, 94, 0, 0, 0, 195]))),
                    c13(l13)(xal_emit_raw(c12, l12, xal_bytes_of(vec![72, 139, 70, 32, 72, 59, 70, 40, 116, 6, 184, 95, 0, 0, 0, 195]))),
                    (c14(r14, l14))(xal_emit_rip(c13, r11, l13, xal_bytes_of(vec![76, 139, 5]), "obj2_exports_ref")),
                    c15(l15)(xal_emit_raw(c14, l14, xal_bytes_of(vec![77, 139, 0]))),
                    (c16(r16, l16))(xal_emit_rip(c15, r14, l15, xal_bytes_of(vec![76, 141, 13]), "obj2_name_cstr")),
                    c17(l17)(xal_emit_raw(c16, l16, xal_bytes_of(vec![77, 57, 200, 116, 6, 184, 99, 0, 0, 0, 195, 72, 139, 2, 72, 3, 1]))),
                    (c18(r18, l18))(xal_emit_rip(c17, r16, l17, xal_bytes_of(vec![76, 139, 5]), "rt_ptr_to_obj2")),
                    c19(_l19)(xal_emit_raw(c18, l18, xal_bytes_of(vec![73, 3, 0, 195])))
                ),
                {
                    let cdata = bytes_concat(vec![bytes_u64(30), bytes_u64(0), "mock-fn", bytes_byte(0), bytes_u64(0), xal_zeros(48)]);
                    xal_build_obj(
                        "o_mock2_",
                        "init_obj2",
                        None,
                        bytes_concat(reverse(c19)),
                        vec![cons("init_obj2", 0), cons("obj2_get_exit_code", fn_off)],
                        reverse(r18),
                        bytes_u64(0),
                        vec![cons("xg_const_val", 0)],
                        bytes_u64(0),
                        vec![cons("xm_mut_accum", 0)],
                        cdata,
                        vec![
                            cons("obj2_cval", 0),
                            cons("obj2_clo_ptr", 8),
                            cons("obj2_name_cstr", 16),
                            cons("obj2_exports_ref", 24),
                            cons("obj2_glob_bounds", 32)
                        ],
                        vec![
                            cons(8, "obj2_get_exit_code"),
                            cons(24, "xa_exports_table"),
                            cons(32, "xa_user_globals_start"),
                            cons(40, "xa_const_globals_start"),
                            cons(48, "xa_const_globals_end"),
                            cons(56, "xa_mut_globals_start"),
                            cons(64, "xa_mut_globals_end"),
                            cons(72, "xa_user_globals_end")
                        ],
                        vec![vec!["mock-fn", "obj2_clo_ptr", "obj2_name_cstr", 0]]
                    )
                }
            )
        }
    )
}

/// Check lexical scanning, extern serialization and splice reference tracking.
// local
fn xal_st_sigs_reader() -> Option<String> {
    let sample = bytes_concat(
        vec![
            "; comment (def fake (x) x)\n",
            "(def g-str () \"(def in-str (a) a)\")\n",
            "'(def quoted-fn (q) q)\n",
            "'\"str-clears-quote\" (def after-str (s) s)\n",
            "(defun add-two ; inline comment\n",
            "  (a b) (+ a b *ext-g* (ext-fn a)))\n",
            "(def- helper () nil)\n",
            "(def zero-nil nil 7)\n"
        ]
    );
    let sig = xal_scan_sigs(sample);
    let df = al_at(sig, 0);
    let ldf = al_at(sig, 1);
    let refs = al_at(sig, 3);
    let ext_e0: XalStranypair = cons("ext-fn", 1);
    let ext_e1: XalStranypair = cons("mut", cons(1, 1));
    let ext_e2: XalStranypair = cons("log1", cons(1, cons(0, 1)));
    let ext_e3: XalStranypair = cons("um", cons(2, cons(1, 257)));
    let ext_str = xal_format_externs(vec![ext_e0, ext_e1, ext_e2, ext_e3]);
    if (!((df.len() == 4) &&
        (df.get("g-str") == 0) &&
        (df.get("after-str") == 1) &&
        (df.get("add-two") == 2) &&
        (df.get("zero-nil") == 0))) {
        "Self-test failed: bad defuns map"
    } else if (!((ldf.len() == 1) && (ldf.get("helper") == 0))) {
        "Self-test failed: bad local-defuns map"
    } else if (!(refs.contains_key("*ext-g*") && refs.contains_key("ext-fn"))) {
        "Self-test failed: missing referenced_syms"
    } else if (refs.contains_key("fake") || refs.contains_key("in-str")) {
        "Self-test failed: comment or string leaked into referenced_syms"
    } else if df.contains_key("quoted-fn") {
        "Self-test failed: quoted-fn wrongly recorded as defun"
    } else if (!(ext_str == "((\"ext-fn\" . 1) (\"mut\" 1 . 1) (\"log1\" 1 0 . 1) (\"um\" 2 1 . 257))\n")) {
        concat("Self-test failed: bad format-externs: ", ext_str)
    } else if al_truthy(&({
        let evil_nm = "z . 0)) ((xif-sig \"id-vec\" 1 (def id-vec (v) -> !vec nil))) ;";
        let evil_ext = xal_format_externs(vec![cons(evil_nm, 0)]);
        let parsed_e = parse_lisp(evil_ext);
        (!(pairp(parsed_e) &&
            tail(parsed_e).is_none() &&
            pairp(head(parsed_e)) &&
            tail(head(parsed_e)).is_none() &&
            (head(head(head(parsed_e))) == evil_nm) &&
            (tail(head(head(parsed_e))) == 0)))
    })) {
        "Self-test failed: xal-format-externs did not neutralize symbol injection"
    } else if (!((al_at(xal_scan_sigs("(def f (xs) `(1 ,@xs))\n"), 3)).contains_key("xa-std-proper-list-p"))) {
        "Self-test failed: ,@ splice scanner missed xa-std-proper-list-p ref"
    } else if (!(al_truthy(&(xal_is_int_slice("99999999999999999999", 0, 20))))) {
        "Self-test failed: BigInt token should scan as integer"
    } else {
        None
    }
}

/// Check module export visibility, imports and CLI numeric bounds.
// local
fn xal_st_sigs_module() -> Option<String> {
    let mod_sample = bytes_concat(
        vec![
            "(import base)\n",
            "(module util.math (export add typed)\n",
            "  (import helper :as h)\n",
            "  (def- priv (x) x)\n",
            "  (def unexp () 1)\n",
            "  (def add (a b) (+ a b))\n",
            "  (def typed ((x i64) (y (vec i64))) -> i64 (+ x 1)))\n"
        ]
    );
    let msig = xal_scan_sigs(mod_sample);
    let mdf = al_at(msig, 0);
    let mldf = al_at(msig, 1);
    let mimps = al_at(msig, 4);
    if (!((mdf.len() == 2) && (mdf.get("util.math/add") == 2) && (mdf.get("util.math/typed") == 2))) {
        "Self-test failed: bad module exported defuns map"
    } else if (!((mldf.len() == 2) && (mldf.get("util.math/priv") == 1) && (mldf.get("util.math/unexp") == 0))) {
        "Self-test failed: bad module local-defuns map"
    } else if (!(mimps.contains_key("base") && mimps.contains_key("helper"))) {
        "Self-test failed: missing module imports"
    } else if al_truthy(&({
        let (_ov, ok_ov) = xal_parse_int_slice("99999999999999999999", 0, 20);
        ok_ov
    })) {
        "Self-test failed: integer overflow was not rejected"
    } else if (xal_err_of(xal_parse_cli(vec!["--workers", "65"], xal_default_cli_opts()))).is_none() {
        "Self-test failed: --workers 65 was not rejected"
    } else if (xal_err_of(xal_parse_cli(vec!["--bss-size", "268435457"], xal_default_cli_opts()))).is_none() {
        "Self-test failed: --bss-size > 256MiB was not rejected"
    } else {
        None
    }
}

/// Check that private sibling-module definitions do not hide cross-module externs.
// local
fn xal_st_sigs_privacy() -> Option<String> {
    let sum_mm = xal_scan_summary(
        "(module m (def helper () 99))\n(module n (export g) (def g () (helper)))\n",
        72,
        1,
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    );
    let sum_mm_loc = xal_scan_summary(
        "(module m (def helper () 99) (def f () (helper)))\n",
        50,
        1,
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
    );
    let hlp_tok = concat(bytes_u32(6), "helper");
    if ((string_find(al_at(sum_mm, 5), hlp_tok, 0) < 0) ||
        (string_find(al_at(sum_mm_loc, 5), hlp_tok, 0) >= 0) ||
        (string_find(al_at(sum_mm_loc, 10), hlp_tok, 0) < 0)) {
        "Self-test failed: cross-module top-level extern hidden by sibling module def"
    } else {
        None
    }
}

/// Check declaration-key invalidation and XSG8 round-trip of declaration keys and pruned refs.
// local
fn xal_st_sigs_cache() -> Option<String> {
    let s_a1 = al_at(xal_scan_sigs("(struct pt (x i64))\n"), 7);
    let s_a2 = al_at(xal_scan_sigs("(struct pt (x i64) (y i64))\n"), 7);
    let s_b1 = al_at(xal_scan_sigs("(data box (Box (v i64)))\n"), 7);
    let s_b2 = al_at(xal_scan_sigs("(data box (Box (v i64)) Empty)\n"), 7);
    let s_c1 = al_at(xal_scan_sigs("(defmacro m (x) x)\n"), 7);
    let s_c2 = al_at(xal_scan_sigs("(defmacro m (x) (+ x 1))\n"), 7);
    let s_d1 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x) :as c) (def a () 1))\n"), 7);
    let s_d2 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x y) :as c) (def a () 1))\n"), 7);
    let s_d3 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x) :as d) (def a () 1))\n"), 7);
    let s_d4 = al_at(xal_scan_sigs("(module foo (export a e) (import b :only (x) :as c) (def a () 1))\n"), 7);
    let cmap0 = map_put(HashMap::new(), "u.aln", xal_scan_summary(
        "(struct pt (x i64))\n(def f () 1)\n",
        30,
        7,
        "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
    ));
    let blob = xal_enc_sig_entries(vec!["u.aln"], cmap0, vec![bytes_u32(1), "XSG8"]);
    let cmap1 = xal_dec_sig_entries(blob, 8, blob.len(), 1, HashMap::new());
    let f_tok = concat(bytes_u32(1), "f");
    if ((s_a1 == s_a2) ||
        (s_b1 == s_b2) ||
        (s_c1 == s_c2) ||
        (s_d1 == s_d2) ||
        (s_d1 == s_d3) ||
        (s_d1 == s_d4) ||
        (!(al_at(cmap1.get("u.aln"), 7) == s_a1)) ||
        (string_find(al_at(cmap1.get("u.aln"), 10), f_tok, 0) < 0)) {
        "Self-test failed: XSG8 decl signature or pruned-refs round-trip mismatch"
    } else {
        None
    }
}

/// Check extraction, visibility and serialization of unique parameter masks.
// local
fn xal_st_sigs_unique() -> Option<String> {
    let sum_u = xal_scan_summary(
        "(def mut ((v !vec)) -> !vec v)\n",
        31,
        1,
        "1111111111111111111111111111111111111111111111111111111111111111"
    );
    let sum_s = xal_scan_summary(
        "(def mut ((v vec)) -> vec v)\n",
        30,
        1,
        "2222222222222222222222222222222222222222222222222222222222222222"
    );
    let umap_u = xal_unpack_u64_map(al_at(sum_u, 8));
    let umap_s = xal_unpack_u64_map(al_at(sum_s, 8));
    let ext_u = xal_format_externs(vec![cons("mut", xal_ext_sig_val("mut", 1, umap_u, HashMap::new()))]);
    let ext_s = xal_format_externs(vec![cons("mut", xal_ext_sig_val("mut", 1, umap_s, HashMap::new()))]);
    let sum_m = xal_scan_summary(
        "(def mfn ((a i64) (b !i64-vec) (c (vec i64)) (d !map (> (len d) 0))) -> i64 0)\n",
        79,
        1,
        "3333333333333333333333333333333333333333333333333333333333333333"
    );
    let umap_m = xal_unpack_u64_map(al_at(sum_m, 8));
    let sum_mod = xal_scan_summary(
        "(module um (export mu) (def mu ((v !vec)) -> !vec v) (def hu ((v !vec)) v))\n",
        73,
        1,
        "4444444444444444444444444444444444444444444444444444444444444444"
    );
    let umap_mod = xal_unpack_u64_map(al_at(sum_mod, 8));
    if ((!(umap_u.get("mut") == 1)) ||
        umap_s.contains_key("mut") ||
        (al_at(sum_u, 7) == al_at(sum_s, 7)) ||
        (!(umap_m.get("mfn") == 10)) ||
        (!(umap_mod.get("um/mu") == 1)) ||
        umap_mod.contains_key("um/hu")) {
        "Self-test failed: !unique umask extraction or hash invalidation"
    } else if ((!(ext_u == "((\"mut\" 1 . 1))\n")) || (!(ext_s == "((\"mut\" . 1))\n"))) {
        concat("Self-test failed: !unique externs formatting: ", ext_u, " / ", ext_s)
    } else {
        None
    }
}

/// Check effect masks, foreign declarations and XSG8 capability round-trip.
// local
fn xal_st_sigs_effects() -> Option<String> {
    let sum_c0 = xal_scan_summary(
        "(def cfn (x) x)\n",
        15,
        1,
        "5555555555555555555555555555555555555555555555555555555555555555"
    );
    let sum_c1 = xal_scan_summary(
        "(def cfn (x) !io (print x))\n",
        27,
        1,
        "6666666666666666666666666666666666666666666666666666666666666666"
    );
    let sum_c2 = xal_scan_summary(
        "(def cret ((x i64)) -> (vec i64) (!fs-ro !dyn) x)\n",
        50,
        1,
        "7777777777777777777777777777777777777777777777777777777777777777"
    );
    let sum_c3 = xal_scan_summary(
        "(def cnil nil -> (i64 (> result 0)) (!io !try) 1)\n",
        49,
        1,
        "8888888888888888888888888888888888888888888888888888888888888888"
    );
    let sum_cm = xal_scan_summary(
        "(module cm (export cpub) (def cpub () !exec 1) (def chid () !net 2))\n",
        73,
        1,
        "9999999999999999999999999999999999999999999999999999999999999999"
    );
    let sum_ffi1 = xal_scan_summary(
        "(def f1 (p) !ffi (ffi-ptr-add p 8))\n",
        36,
        1,
        "c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1"
    );
    let sum_ffi2 = xal_scan_summary(
        "(def f2 (p) (!ffi !ffi) (ffi-read-i64 p 0))\n",
        44,
        1,
        "c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2"
    );
    let sum_ffi3 = xal_scan_summary(
        "(def f3 (p) (!io !ffi) (ffi-write-i64 p 0 1))\n",
        46,
        1,
        "c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3"
    );
    let sum_ext1 = xal_scan_summary(
        "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n",
        52,
        1,
        "c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4"
    );
    let sum_ext2 = xal_scan_summary(
        "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> i64)\n",
        52,
        1,
        "c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5"
    );
    let cpm_c0 = xal_unpack_u64_map(al_at(sum_c0, 9));
    let cpm_c1 = xal_unpack_u64_map(al_at(sum_c1, 9));
    let cpm_c2 = xal_unpack_u64_map(al_at(sum_c2, 9));
    let cpm_c3 = xal_unpack_u64_map(al_at(sum_c3, 9));
    let cpm_cm = xal_unpack_u64_map(al_at(sum_cm, 9));
    let cpm_f1 = xal_unpack_u64_map(al_at(sum_ffi1, 9));
    let cpm_f2 = xal_unpack_u64_map(al_at(sum_ffi2, 9));
    let cpm_f3 = xal_unpack_u64_map(al_at(sum_ffi3, 9));
    let ccache0 = map_put(HashMap::new(), "c.aln", sum_c1);
    let cblob = xal_enc_sig_entries(vec!["c.aln"], ccache0, vec![bytes_u32(1), "XSG8"]);
    let ccache1 = xal_dec_sig_entries(cblob, 8, cblob.len(), 1, HashMap::new());
    if (cpm_c0.contains_key("cfn") ||
        (!(cpm_c1.get("cfn") == 1)) ||
        (al_at(sum_c0, 7) == al_at(sum_c1, 7)) ||
        (!(cpm_c2.get("cret") == 258)) ||
        (!(cpm_c3.get("cnil") == 129)) ||
        (!(cpm_cm.get("cm/cpub") == 16)) ||
        cpm_cm.contains_key("cm/chid") ||
        (!(al_at(ccache1.get("c.aln"), 9) == al_at(sum_c1, 9))) ||
        (!(cpm_f1.get("f1") == 512)) ||
        (!(cpm_f2.get("f2") == 512)) ||
        (!(cpm_f3.get("f3") == 513)) ||
        (al_at(sum_ext1, 7) == al_at(sum_ext2, 7)) ||
        (!al_truthy(&(xal_cchk_mask_valid_p(512)))) ||
        (!al_truthy(&(xal_cchk_mask_valid_p(1023)))) ||
        al_truthy(&(xal_cchk_mask_valid_p(1024))) ||
        (!al_truthy(&(xal_cchk_mask_valid_p(66048)))) ||
        (!al_truthy(&(xal_cchk_mask_valid_p(66559)))) ||
        al_truthy(&(xal_cchk_mask_valid_p(66560))) ||
        (!(al_truthy(&(xal_unit_may_have_iface_p("(extern-c c-h \"hypot\" ((x f64)) -> f64)\n"))))) ||
        (!(al_truthy(&(xal_unit_may_have_iface_p("(export-c \"my_fn\" my-fn ((x i64)) -> i64)\n")))))) {
        "Self-test failed: effect cap cmask scan, !ffi bit 9, hash invalidation, or XSG8 cap round-trip"
    } else {
        None
    }
}

/// Run the signature checks in order and report the first failure.
pub fn xal_run_self_test_sigs() -> Option<String> {
    al_or(
        xal_st_sigs_reader(),
        || al_or(
            xal_st_sigs_module(),
            || al_or(
                xal_run_self_test_xif(),
                || al_or(
                    xal_run_self_test_xif_closure(),
                    || al_or(
                        xal_st_sig_overrides(),
                        || al_or(
                            xal_st_sigs_privacy(),
                            || al_or(
                                xal_st_sigs_cache(),
                                || al_or(
                                    xal_st_sigs_unique(),
                                    || al_or(
                                        xal_st_sigs_effects(),
                                        || al_or(
                                            xal_run_self_test_t14_tgen(),
                                            || al_or(
                                                xal_run_self_test_t15(),
                                                || al_or(xal_st_ref_marks(), || al_or(xal_run_self_test_xu(), || xal_run_self_test_t18()))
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

/// Wave-T18D: slot 5 of `__xa_type_meta` carries a refined alias's predicate (`(refine (b pred ...) ...)`) or a refined
/// container alias's raw target (`(ctr T)`); the linker accepts exactly those shapes and the legacy `t` marker, and
/// rejects reserved `__xa_` names, bad binders, non-call predicates, improper lists and non-container targets.
// local
fn xal_st_ref_marks() -> Option<String> {
    let ok = vec![
        "(__xa_type_meta \"port\" 0 nil i64 (refine (p (and (>= p 1) (<= p 65535)))))",
        "(__xa_type_meta \"privport\" 0 nil port (refine (q (<= q 1023))))",
        "(__xa_type_meta \"ports\" 0 nil (vec i64) (ctr (vec Port)))",
        "(__xa_type_meta \"pm\" 0 nil (map str i64) (ctr (map str Port)))",
        "(__xa_type_meta \"legacy\" 0 nil i64 t)",
        "(__xa_type_meta \"optport\" 0 nil (? i64) (ctr (? Port)))",
        "(__xa_type_meta \"rr\" 0 nil (record (:p i64)) (ctr (record (:p Port) (:q :opt (i64 q (> q 0))))))",
        "(__xa_type_meta \"p4\" 0 nil (vec i64 4) (ctr (vec Port 4)))",
        "(__xa_type_meta \"pos\" 0 nil (vec i64) (ctr (vec (i64 p (> p 0)))))",
        "(__xa_type_meta \"posf\" 0 nil f64 (refine (x (> x 0.0))))"
    ];
    let bad = vec![
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p (__xa_contract_fail \"x\"))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (__xa_re (> __xa_re 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (:k (> 1 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p 5)))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p)))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p (> p . 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (ctr (fn (i64) i64)))",
        "(__xa_type_meta \"p\" 0 nil i64 (ctr (vec Port) extra))",
        "(__xa_type_meta \"p\" 0 nil i64 (assume (p (> p 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 nil)",
        "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 p 123))))",
        "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 _ (> 1 0)))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (_ (> 1 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (a/b (> a/b 0))))",
        "(__xa_type_meta \"p\" 0 nil (? i64) (ctr (? (__xa_x))))",
        "(__xa_type_meta \"p\" 0 nil i64 (ctr Port))"
    ];
    if (!al_truthy(&(xal_st_all_valid_meta_p(ok)))) {
        "Self-test failed: XIF1 rejected a well-formed refinement mark in __xa_type_meta"
    } else if al_truthy(&(xal_st_any_valid_meta_p(bad))) {
        "Self-test failed: XIF1 accepted a malformed refinement mark in __xa_type_meta"
    } else {
        None
    }
}

/// True when every metadata text of a list passes `xal-xif-valid-meta-p`.
// local
fn xal_st_all_valid_meta_p(ms: XalStrlist) -> bool {
    if ms.is_none() {
        true
    } else if al_truthy(&(xal_xif_valid_meta_p(head(ms)))) {
        xal_st_all_valid_meta_p(tail(ms))
    } else {
        None
    }
}

/// Interface (XIF1) protocol: trigger/meta/sig lines parse, escaped weird names round-trip, bad input is rejected
pub fn xal_run_self_test_xif() -> Val {
    let txt = bytes_concat(
        vec![
            "XIF1\n",
            "T pt make-pt mod:m a\\sb\n",
            "M (__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)\n",
            "S make-pt 1 (def make-pt ((x any)) -> pt nil)\n",
            "S a\\s\"b 1 (def |a \"b| ((x i64)) -> i64 nil)\n"
        ]
    );
    let (rec, err) = xal_xif_parse(txt);
    if al_truthy(&(err)) {
        concat("Self-test failed: interface parse: ", err)
    } else if (!((al_at(rec, 0) == vec!["pt", "make-pt", "mod:m", "a b"]) &&
        (xal_list_len(al_at(rec, 1)) == 1) &&
        (head(al_at(rec, 1)) == "(__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)") &&
        (xal_list_len(al_at(rec, 2)) == 2) &&
        (al_at(head(al_at(rec, 2)), 0) == "make-pt") &&
        (al_at(head(al_at(rec, 2)), 1) == 1) &&
        (al_at(head(al_at(rec, 2)), 2) == "(def make-pt ((x any)) -> pt nil)") &&
        (al_at(head(tail(al_at(rec, 2))), 0) == "a \"b") &&
        (xal_xif_meta_name("(__xa_struct_meta \"p\\\"t\" 1)") == "p\"t"))) {
        "Self-test failed: bad interface record"
    } else if al_truthy(&({
        let smap = map_put(HashMap::new(), "a \"b", vec![0, 1, "(def |a \"b| ((x i64)) -> i64 nil)"]);
        let sits = xal_xif_sig_items(vec!["a \"b"], smap, None);
        let parsed_s = parse_lisp(head(sits));
        (!(pairp(parsed_s) && tail(parsed_s).is_none() && (nth(1, head(parsed_s)) == "a \"b")))
    })) {
        "Self-test failed: xal-xif-sig-items did not escape quote in name"
    } else if (!(al_truthy(&(xal_err_of(xal_xif_parse("XIF0\n")))) &&
        al_truthy(&(xal_err_of(xal_xif_parse("XIF1\nS broken\n")))) &&
        al_truthy(&(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def g (x) nil)\n")))) &&
        al_truthy(&(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x) nil) (def h () nil)\n")))) &&
        al_truthy(&(xal_err_of(xal_xif_parse("XIF1\nM (def bogus () 1)\n")))) &&
        al_truthy(&(xal_err_of(xal_xif_parse("XIF1\nT bad\\q\n")))))) {
        "Self-test failed: malformed interface accepted"
    } else {
        xal_binds(
            (k1(m1)(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 1))\n", "fh1")))(
                k2(m2)(xal_iface_header_key("; comment\n(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 999))\n", "fh2")),
                k3(m3)(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> f64 (+ a 1))\n", "fh3")),
                k4(m4)(xal_iface_header_key("(def plain (x) (+ x 1))\n", "fh4")),
                k5(m5)(xal_iface_header_key("(defmacro m (x) x)\n(def f ((a i64)) -> i64 a)\n", "fh5")),
                k6(m6)(xal_iface_header_key("(def |f x| ((a i64)) -> i64 a)\n", "fh6"))
            ),
            (if (!(al_truthy(&(m1)) && al_truthy(&(m2)) && (k1 == k2) && (!(k1 == "fh1")))) { "Self-test failed: xal-iface-header-key changed on body-only edit" } else { (if ((!al_truthy(&(m3))) || (k1 == k3)) { "Self-test failed: xal-iface-header-key missed return-type change" } else { (if al_truthy(&(m4)) { "Self-test failed: xal-iface-header-key false positive on untyped file" } else { (if (!(al_truthy(&(m5)) && (k5 == "fh5"))) { "Self-test failed: xal-iface-header-key did not fail closed on defmacro" } else { (if (!(al_truthy(&(m6)) && (k6 == "fh6"))) { "Self-test failed: xal-iface-header-key did not fail closed on |...|" } else { xal_run_self_test_t7_types() }) }) }) }) })
        )
    }
}

/// Wave-T15 Feature B: signature stubs carrying record types must follow the record grammar (keyword keys, one type
/// or `:opt` plus one type per field, no duplicate keys, `&open [r]` last, nested records too), and the
/// `(__xa_xif_feat "t15")` marker validates and is never treated as a duplicate across units.
pub fn xal_run_self_test_t15_records() -> Val {
    if (!(al_truthy(&(xal_xif_valid_stub_p(
        "f",
        "(def f ((c (record (:host str) (:t :opt i64) &open))) -> (record (:x result)) nil)"
    ))))) {
        "Self-test failed: xal-xif-valid-stub-p rejected a well-formed record stub"
    } else if (!(al_truthy(&(xal_xif_valid_stub_p("g", "(def (g r) ((c (!record (:a (record (:b i64))) &open r))) -> i64 nil)"))))) {
        "Self-test failed: xal-xif-valid-stub-p rejected a row-polymorphic nested record stub"
    } else if (!(al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((record i64)) -> i64 nil)"))) &&
        al_truthy(&(xal_xif_valid_stub_p("g", "(def g (record x) -> i64 nil)"))))) {
        "Self-test failed: xal-xif-valid-stub-p read a parameter named record as a record type"
    } else if al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((c (record (:a i64) &open t))) -> i64 nil)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted t as a row variable"
    } else if al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((c (record (:k)))) -> i64 nil)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted the malformed record field (:k)"
    } else if al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((c (record (:k i64) (:k str)))) -> i64 nil)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted a duplicate record key"
    } else if al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((c (record &open (:k i64)))) -> i64 nil)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted a misplaced &open"
    } else if al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((c (record (k i64)))) -> i64 nil)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted a non-keyword record key"
    } else if al_truthy(&(xal_xif_valid_stub_p("f", "(def f ((c (list (record (:a (record (:b :maybe i64))))))) -> i64 nil)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted a malformed nested record"
    } else if (!(al_truthy(&(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")"))))) {
        "Self-test failed: xal-xif-valid-meta-p rejected the t15 feature marker"
    } else if (!(al_truthy(&(xal_xif_valid_meta_p("(__xa_xif_feat \"t18\")"))))) {
        "Self-test failed: xal-xif-valid-meta-p rejected the t18 feature marker"
    } else if al_truthy(&(xal_xif_valid_meta_p("(__xa_xif_feat \"t99\")"))) {
        "Self-test failed: xal-xif-valid-meta-p accepted an unknown feature marker"
    } else if (!((xal_xif_meta_dup_key("(__xa_xif_feat \"t15\")")).is_none())) {
        "Self-test failed: the t15 feature marker got a duplicate-detection key"
    } else {
        None
    }
}

/// Verify XIF1 stub validation, header-key invalidation, and XSG8 sig scanning for T7 effect-poly defs and new types.
pub fn xal_run_self_test_t7_types() -> Val {
    let stub_opt = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e nil)";
    let stub_t7 = "(def (t7-fn !e) ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (!io !e) nil)";
    let stub_bad_hdr = "(def (bad-fn 123) ((x i64)) -> i64 nil)";
    let src_eff1 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n";
    let src_eff2 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None (None))))\n";
    let src_eff3 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) (match o ((Some x) (Some (f x))) (None None)))\n";
    let src_eff4 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b (!io !e)))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n";
    let src_cap1 = "(def log-x ((x i64)) -> i64 !io x)\n";
    let src_cap2 = "(def log-x ((x i64)) -> i64 !net x)\n";
    let src_t7a = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (if (null x) nil (vec (force fut) \"ok\")))\n";
    let src_t7b = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n";
    let src_t7c = "(def f ((x (? str)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n";
    let src_type1 = "(type OptInt (? i64))\n";
    let src_type2 = "(type OptInt (? str))\n";
    let sig_eff = xal_scan_sigs(src_eff1);
    let sig_ioe = xal_scan_sigs(src_eff3);
    let sig_rev = xal_scan_sigs("(def (rev-cap !e) ((f (fn () i64 (!e !net)))) -> i64 (!e !net) (f))\n");
    let sig_mod = xal_scan_sigs("(module em (export om) (def (om a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) o))\n");
    let dh_t1 = al_at(xal_scan_sigs(src_type1), 7);
    let dh_t2 = al_at(xal_scan_sigs(src_type2), 7);
    if (!(al_truthy(&(xal_xif_valid_stub_p("option-map", stub_opt))))) {
        "Self-test failed: xal-xif-valid-stub-p rejected effect-poly option-map stub"
    } else if (!(al_truthy(&(xal_xif_valid_stub_p("t7-fn", stub_t7))))) {
        "Self-test failed: xal-xif-valid-stub-p rejected T7 (?/tuple/future/!e) stub"
    } else if al_truthy(&(xal_xif_valid_stub_p("bad-fn", stub_bad_hdr))) {
        "Self-test failed: xal-xif-valid-stub-p accepted non-symbol generic header"
    } else if al_truthy(&(xal_xif_valid_stub_p("bad-dot", "(def (bad-dot a) (x) nil . tail)"))) {
        "Self-test failed: xal-xif-valid-stub-p accepted improper stub list"
    } else if (!(((al_at(sig_eff, 0)).get("option-map") == 2) &&
        (!((al_at(sig_eff, 9)).contains_key("option-map"))) &&
        ((al_at(sig_ioe, 0)).get("option-map") == 2) &&
        ((al_at(sig_ioe, 9)).get("option-map") == 1) &&
        ((al_at(sig_rev, 0)).get("rev-cap") == 1) &&
        ((al_at(sig_rev, 9)).get("rev-cap") == 8) &&
        ((al_at(sig_mod, 0)).get("em/om") == 2) &&
        ((al_at(sig_mod, 9)).get("em/om") == 1) &&
        ((al_at(xal_scan_sigs("(def (. a) (x) x)\n(def (g . b) (x) x)\n"), 0)).len() == 0))) {
        "Self-test failed: XSG8 scanner missed generic/effect-poly def arity, cap mask, or malformed header rejection"
    } else if (dh_t1 == dh_t2) {
        "Self-test failed: XSG8 decl hash missed (type ...) alias change"
    } else if (!(al_truthy(&(xal_unit_may_have_iface_p(src_eff1))) &&
        al_truthy(&(xal_unit_may_have_iface_p(src_t7a))) &&
        al_truthy(&(xal_unit_may_have_iface_p(src_type1))) &&
        al_truthy(&(xal_unit_may_have_iface_p("(def f (x) !io (print x))\n"))) &&
        al_truthy(&(xal_unit_may_have_iface_p("(def f (x) (!io !net) (print x))\n"))) &&
        al_truthy(&(xal_unit_may_have_iface_p("(def f (x) (|!io|) (print x))\n"))) &&
        al_truthy(&(xal_unit_may_have_iface_p("(def f (x) (\\!io) (print x))\n"))) &&
        al_truthy(&(xal_unit_may_have_iface_p("(def f (x) (|!io| !net) (print x))\n"))) &&
        (!(al_truthy(&(xal_unit_may_have_iface_p("(def plain (x) (+ x 1))\n"))))))) {
        "Self-test failed: xal-unit-may-have-iface-p regression on T7 forms"
    } else {
        xal_binds(
            (ke1(me1)(xal_iface_header_key(src_eff1, "e1")))(
                ke2(me2)(xal_iface_header_key(src_eff2, "e2")),
                ke3(me3)(xal_iface_header_key(src_eff3, "e3")),
                ke4(me4)(xal_iface_header_key(src_eff4, "e4")),
                kc1(mc1)(xal_iface_header_key(src_cap1, "c1")),
                kc2(mc2)(xal_iface_header_key(src_cap2, "c2")),
                kt1(mt1)(xal_iface_header_key(src_t7a, "t1")),
                kt2(mt2)(xal_iface_header_key(src_t7b, "t2")),
                kt3(mt3)(xal_iface_header_key(src_t7c, "t3"))
            ),
            (if (!(al_truthy(&(me1)) && al_truthy(&(me2)) && (ke1 == ke2) && (!(ke1 == "e1")))) { "Self-test failed: xal-iface-header-key failed on effect-poly body-only edit" } else { (if ((!al_truthy(&(me3))) || (ke1 == ke3)) { "Self-test failed: xal-iface-header-key missed !e -> (!io !e) cap change" } else { (if ((!al_truthy(&(me4))) || (ke1 == ke4)) { "Self-test failed: xal-iface-header-key missed fn effect param change" } else { (if ((!al_truthy(&(mc1))) || (!al_truthy(&(mc2))) || (kc1 == kc2)) { "Self-test failed: xal-iface-header-key missed !io -> !net cap change" } else { (if (!(al_truthy(&(mt1)) && al_truthy(&(mt2)) && (kt1 == kt2) && (!(kt1 == "t1")))) { "Self-test failed: xal-iface-header-key changed on (?/tuple/future) body-only edit" } else { (if ((!al_truthy(&(mt3))) || (kt1 == kt3)) { "Self-test failed: xal-iface-header-key missed (? i64) -> (? str) change" } else { al_or(xal_run_self_test_t15_records(), || xal_run_self_test_t7_multi_unit_eff()) }) }) }) }) }) })
        )
    }
}

/// Verify multi-unit XIF1/XSG8 propagation and !e -> (!io !e) header-key invalidation for effect-polymorphic apply-e.
pub fn xal_run_self_test_t7_multi_unit_eff() -> Val {
    let stub_ae = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e nil)";
    let stub_ae_io = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) nil)";
    let src_u0_e = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (f x))\n";
    let src_u0_e2 = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (+ (f x) 1))\n";
    let src_u0_ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) (f x))\n";
    let src_u0_noret_e = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) !e (f x))\n";
    let src_u0_noret_ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) (!io !e) (f x))\n";
    let src_u1 = "(def main () -> i64 !io (apply-e (lambda ((n i64)) -> i64 (+ n 1)) 41))\n";
    let xif_u0_txt = concat("XIF1\nT apply-e\nS apply-e 2 ", stub_ae, "\n");
    let sum_u0_e = xal_scan_summary(
        src_u0_e,
        src_u0_e.len(),
        1,
        "1111111111111111111111111111111111111111111111111111111111111111"
    );
    let sum_u0_ioe = xal_scan_summary(
        src_u0_ioe,
        src_u0_ioe.len(),
        2,
        "2222222222222222222222222222222222222222222222222222222222222222"
    );
    let sum_u1 = xal_scan_summary(
        src_u1,
        src_u1.len(),
        1,
        "3333333333333333333333333333333333333333333333333333333333333333"
    );
    let cm_u0_e = xal_unpack_u64_map(al_at(sum_u0_e, 9));
    let cm_u0_ioe = xal_unpack_u64_map(al_at(sum_u0_ioe, 9));
    let (rec_u0, perr) = xal_xif_parse(xif_u0_txt);
    if (al_truthy(&(perr)) ||
        (!(al_truthy(&(xal_xif_valid_stub_p("apply-e", stub_ae))))) ||
        (!(al_truthy(&(xal_xif_valid_stub_p("apply-e", stub_ae_io)))))) {
        "Self-test failed: XIF1 rejected apply-e effect-poly stub"
    } else {
        let imap = map_put(map_put(HashMap::new(), 0, rec_u0), 1, vec![None, None, None]);
        let ictx = xal_xif_context(imap, 2, HashMap::new());
        let xif_for_u1 = xal_xif_text_for(1, al_at(sum_u1, 5), al_at(sum_u1, 10), "", ictx);
        xal_binds(
            (ka1(ma1)(xal_iface_header_key(src_u0_e, "ae1")))(
                ka2(ma2)(xal_iface_header_key(src_u0_e2, "ae2")),
                ka3(ma3)(xal_iface_header_key(src_u0_ioe, "ae3")),
                kn1(mn1)(xal_iface_header_key(src_u0_noret_e, "an1")),
                kn2(mn2)(xal_iface_header_key(src_u0_noret_ioe, "an2"))
            ),
            (if (string_find(xif_for_u1, concat("(xif-sig \"apply-e\" 2 ", stub_ae, ")"), 0) < 0) { "Self-test failed: multi-unit XIF1 did not propagate apply-e effect-poly stub to caller unit" } else { (if (cm_u0_e.contains_key("apply-e") ||
                (!(cm_u0_ioe.get("apply-e") == 1)) ||
                (al_at(sum_u0_e, 7) == al_at(sum_u0_ioe, 7))) { "Self-test failed: XSG8 cmask or decl-hash missed apply-e !e -> (!io !e) change" } else { (if (!(al_truthy(&(ma1)) && al_truthy(&(ma2)) && (ka1 == ka2) && (!(ka1 == "ae1")))) { "Self-test failed: xal-iface-header-key changed on apply-e body-only edit" } else { (if ((!al_truthy(&(ma3))) || (ka1 == ka3)) { "Self-test failed: xal-iface-header-key missed apply-e !e -> (!io !e) invalidation" } else { (if ((!al_truthy(&(mn1))) || (!al_truthy(&(mn2))) || (kn1 == kn2)) { "Self-test failed: xal-iface-header-key missed no-ret apply-e !e -> (!io !e) invalidation" } else { xal_run_self_test_w8_fixes() }) }) }) }) })
        )
    }
}

/// Verify W8 linker fixes: string return type + !io cap scanning, sole-body !io/(!io) not misparsed as caps,
/// untyped (values ...) XIF1 trigger, bit-16 clo-ok verification, CAP_CHECKED high-bit rejection at the
/// XAO1, binary cchk, and link-check boundaries, the private-xao-v8 cache key bump, and the tc CLI flags.
pub fn xal_run_self_test_w8_fixes() -> Val {
    let s_str = xal_scan_sigs("(def f () -> \"i64\" !io (print 1))\n");
    let s_sb1 = xal_scan_sigs("(def f (!io) !io)\n");
    let s_sb2 = xal_scan_sigs("(def f () (!io))\n");
    let cm_str = al_at(s_str, 9);
    let cm_sb1 = al_at(s_sb1, 9);
    let cm_sb2 = al_at(s_sb2, 9);
    let mv_src = "(def get-p () (values 1 2))\n";
    let base_opts = xal_default_cli_opts();
    let x6_after = xal_xao6_cmd(vec!["comp", "--call", "xa-compile-xao-air-x64", "--strict-types", "--arg", "u0"]);
    let x6_notc = xal_xao6_cmd(vec!["comp", "--call", "xa-compile-xao-a64", "--no-typecheck", "--arg", "u0"]);
    let x6_before = xal_xao6_cmd(vec!["comp", "--strict-types", "--call", "xa-compile-xao-air-x64", "--arg", "u0"]);
    let x6_val_skip = xal_xao6_cmd(vec!["comp", "--arg", "--call", "xa-compile-xao-air-x64"]);
    let cchk_ok = map_put(HashMap::new(), "noisy", 65537);
    let cchk_hi = map_put(HashMap::new(), "noisy", 131073);
    let cchk_hi_clo = map_put(HashMap::new(), "noisy", 196609);
    let cchk_mid = map_put(HashMap::new(), "noisy", 1025);
    let cchk_bare = map_put(HashMap::new(), "noisy", 65536);
    let cchk_neg = map_put(HashMap::new(), "noisy", -1);
    let cexp_io = map_put(HashMap::new(), "noisy", cons(1, 1));
    let want_bad = "Link error: invalid CAP_CHECKED mask for noisy";
    let bin_ok = bytes_concat(vec![bytes_u32(5), "noisy", bytes_u32(65537), bytes_u32(0)]);
    let bin_hi17 = bytes_concat(vec![bytes_u32(5), "noisy", bytes_u32(131073), bytes_u32(0)]);
    let bin_hi63 = bytes_concat(vec![bytes_u32(5), "noisy", bytes_u32(1), bytes_u32(2147483648)]);
    let bin_short = bytes_concat(vec![bytes_u32(5), "noisy", bytes_u32(65537)]);
    let xao1_hi = "XAO1 o_hi_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED noisy 131073\nEND\n";
    let key_v7 = xal_hash16_multi(vec!["private-xao-v7", "x86_64-linux", sha256("same")]);
    let key_v8 = xal_compiler_cache_key("x86_64-linux", "same");
    let key_strict = xal_compiler_cache_key_tc("x86_64-linux", "strict", "same");
    let key_notc = xal_compiler_cache_key_tc("x86_64-linux", "notc", "same");
    xal_binds(
        (kmv(mmv)(xal_iface_header_key(mv_src, "mv1")))(
            op1(e1)(xal_parse_cli(vec!["--strict-types"], base_opts)),
            op2(e2)(xal_parse_cli(vec!["--strict-types", "--no-typecheck"], base_opts)),
            op3(e3)(xal_parse_cli(vec!["--no-typecheck"], base_opts)),
            _op4(e4)(xal_parse_cli(vec!["--no-typecheck", "--strict-types"], base_opts)),
            _xo(e_xao1_hi)(xal_parse_xao1(xao1_hi))
        ),
        (if (!(cm_str.get("f") == 1)) { "Self-test failed: XSG8 missed !io after string literal return type" } else { (if (cm_sb1.contains_key("f") || cm_sb2.contains_key("f")) { "Self-test failed: XSG8 misparsed sole-body !io or (!io) as capability clause" } else { (if ((!al_truthy(&(xal_unit_may_have_iface_p(mv_src)))) ||
            (!al_truthy(&(mmv))) ||
            (!(kmv == "mv1"))) { "Self-test failed: untyped (values ...) must trigger XIF1 extraction" } else { (if (!((xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_ok, cexp_io, HashMap::new())).is_none())) { "Self-test failed: bit-16 clo-ok flag in obj-cchk must allow verified effect-poly closure pass" } else { (if ((!(xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_hi, cexp_io, HashMap::new()) == want_bad)) ||
            (!(xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_hi_clo, cexp_io, HashMap::new()) == want_bad)) ||
            (!(xal_check_one_cap(sym("fn"), "noisy", 0, None, cchk_mid, cexp_io, HashMap::new()) == want_bad)) ||
            (!(xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_bare, cexp_io, HashMap::new()) == want_bad)) ||
            (!(xal_check_one_cap(sym("fn"), "noisy", 1, None, cchk_neg, cexp_io, HashMap::new()) == want_bad))) { "Self-test failed: xal-check-one-cap did not reject unvalidated CAP_CHECKED bits" } else { (if e_xao1_hi.is_none() { "Self-test failed: xal-parse-xao1 did not reject high-bit CAP_CHECKED" } else { (if ((!(al_truthy(&(xal_validate_cchk_bin(bin_ok, 0, bin_ok.len()))))) ||
            al_truthy(&(xal_validate_cchk_bin(bin_hi17, 0, bin_hi17.len()))) ||
            al_truthy(&(xal_validate_cchk_bin(bin_hi63, 0, bin_hi63.len()))) ||
            al_truthy(&(xal_validate_cchk_bin(bin_short, 0, bin_short.len())))) { "Self-test failed: xal-validate-cchk-bin did not reject high-bit, u64-hi, or truncated CAP_CHECKED" } else { (if ((key_v8 == key_v7) ||
            (key_v8 == key_strict) ||
            (key_v8 == key_notc) ||
            (key_strict == key_notc)) { "Self-test failed: private-xao-v8 cache key did not invalidate v7 or isolate tc-mode" } else { (if ((!(x6_after == vec!["comp", "--call", "xa-compile-xao7-air-x64", "--strict-types", "--arg", "u0"])) ||
            (!(x6_notc == vec!["comp", "--call", "xa-compile-xao7-a64", "--no-typecheck", "--arg", "u0"])) ||
            (!(x6_before == vec!["comp", "--strict-types", "--call", "xa-compile-xao7-air-x64", "--arg", "u0"])) ||
            (!x6_val_skip.is_none())) { "Self-test failed: xal-xao6-cmd did not preserve XAO7 fast path with tc flags" } else { (if (al_truthy(&(e1)) ||
            (!(al_at(op1, 9) == "strict")) ||
            al_truthy(&(e3)) ||
            (!(al_at(op3, 9) == "notc"))) { "Self-test failed: xal-parse-cli did not accept --strict-types / --no-typecheck" } else { (if (e2.is_none() || e4.is_none()) { "Self-test failed: xal-parse-cli did not reject --strict-types with --no-typecheck" } else { xal_run_self_test_t9a_types() }) }) }) }) }) }) }) }) }) }) })
    )
}

/// Verify XIF1 stub validation/serialization, XSG8 arity scanning, and header-key invalidation for the Wave-T9A
/// surface types: typed &rest binders, typed actors (pid M), and closed unions (or T1 T2 ...).
pub fn xal_run_self_test_t9a_types() -> Val {
    let stub_rest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 nil)";
    let stub_bare = "(def bare-rest (a &rest xs) nil)";
    let stub_pid = "(def ping ((p (pid Msg)) (x (or i64 str))) -> (pid Msg) nil)";
    let stub_union = "(def pick ((x (? (or i64 str)))) -> (or i64 str (list i64)) nil)";
    let meta_union = "(__xa_type_meta \"u\" 0 nil (or i64 str))";
    let src_rest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n";
    let src_rest2 = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs) 1))\n";
    let src_rest3 = "(def rest-sum ((a i64) &rest (xs (list str))) -> i64 (+ a (len xs)))\n";
    let src_bare = "(def bare-rest (a &rest xs) (list a xs))\n";
    let src_bare2 = "(def bare-rest (a b) (list a b))\n";
    let src_union = "(def pick ((x (or i64 str))) -> (or i64 str) x)\n";
    let src_union2 = "(def pick ((x (or i64 sym))) -> (or i64 str) x)\n";
    let src_pid = "(def ping ((p (pid i64))) -> (pid i64) p)\n";
    let src_pid2 = "(def ping ((p (pid str))) -> (pid i64) p)\n";
    let xif_txt = concat("XIF1\nT rest-sum ping pick\n", "M ", meta_union, "\n", "S rest-sum 2 ", stub_rest, "\n", "S ping 2 ", stub_pid, "\n", "S pick 1 ", stub_union, "\n");
    let df_rest = al_at(xal_scan_sigs(src_rest), 0);
    let df_bare = al_at(xal_scan_sigs(src_bare), 0);
    let df_pid = al_at(xal_scan_sigs(src_pid), 0);
    let df_union = al_at(xal_scan_sigs(src_union), 0);
    let (rec, perr) = xal_xif_parse(xif_txt);
    if al_truthy(&(perr)) {
        concat("Self-test failed: T9A interface parse: ", perr)
    } else if (!(al_truthy(&(xal_xif_valid_stub_p("rest-sum", stub_rest))) &&
        al_truthy(&(xal_xif_valid_stub_p("bare-rest", stub_bare))) &&
        al_truthy(&(xal_xif_valid_stub_p("ping", stub_pid))) &&
        al_truthy(&(xal_xif_valid_stub_p("pick", stub_union))) &&
        al_truthy(&(xal_xif_valid_meta_p(meta_union))))) {
        "Self-test failed: XIF1 rejected a T9A typed &rest / bare &rest / (pid M) / (or ...) stub"
    } else if (!((xal_list_len(al_at(rec, 2)) == 3) &&
        (al_at(head(al_at(rec, 2)), 0) == "rest-sum") &&
        (al_at(head(al_at(rec, 2)), 1) == 2) &&
        (al_at(head(al_at(rec, 2)), 2) == stub_rest))) {
        "Self-test failed: XIF1 did not round-trip the T9A typed &rest stub"
    } else if (!(al_map_get_or(df_rest, "rest-sum", -1) == 2)) {
        "Self-test failed: XSG8 sig scan counted the &rest marker as a parameter"
    } else if (!(al_map_get_or(df_bare, "bare-rest", -1) == 2)) {
        "Self-test failed: XSG8 sig scan miscounted a bare &rest parameter list"
    } else if (!((al_map_get_or(df_pid, "ping", -1) == 1) && (al_map_get_or(df_union, "pick", -1) == 1))) {
        "Self-test failed: XSG8 sig scan miscounted (pid M) / (or ...) parameters"
    } else {
        xal_binds(
            (kr1(mr1)(xal_iface_header_key(src_rest, "r1")))(
                kr2(mr2)(xal_iface_header_key(src_rest2, "r2")),
                kr3(mr3)(xal_iface_header_key(src_rest3, "r3")),
                kb1(mb1)(xal_iface_header_key(src_bare, "b1")),
                kb2(mb2)(xal_iface_header_key(src_bare2, "b2")),
                ku1(mu1)(xal_iface_header_key(src_union, "u1")),
                ku2(mu2)(xal_iface_header_key(src_union2, "u2")),
                kp1(mp1)(xal_iface_header_key(src_pid, "p1")),
                kp2(mp2)(xal_iface_header_key(src_pid2, "p2"))
            ),
            (if (!(al_truthy(&(mr1)) && al_truthy(&(mr2)) && (kr1 == kr2) && (!(kr1 == "r1")))) { "Self-test failed: xal-iface-header-key changed on a typed &rest body-only edit" } else { (if ((!al_truthy(&(mr3))) || (kr1 == kr3)) { "Self-test failed: xal-iface-header-key missed &rest (list i64) -> (list str) change" } else { (if (!al_truthy(&(mb1))) { "Self-test failed: xal-iface-header-key treated a bare &rest unit as interface-free" } else { (if (kb1 == kb2) { "Self-test failed: xal-iface-header-key missed bare (a &rest xs) -> (a b) change" } else { (if ((!al_truthy(&(mu1))) || (!al_truthy(&(mu2))) || (ku1 == ku2)) { "Self-test failed: xal-iface-header-key missed (or i64 str) -> (or i64 sym) change" } else { (if ((!al_truthy(&(mp1))) || (!al_truthy(&(mp2))) || (kp1 == kp2)) { "Self-test failed: xal-iface-header-key missed (pid i64) -> (pid str) change" } else { xal_run_self_test_t9b_types() }) }) }) }) }) })
        )
    }
}

/// Verify XIF1 stub validation/serialization, XSG8 arity and uniqueness scanning, and header-key invalidation for the
/// Wave-T9B surface types: effect-parameterized struct/data/type headers and length-indexed vectors, plus a
/// real cross-unit `(type (Handler !e) ...)` alias pulled through the XIF closure by a sibling stub.
pub fn xal_run_self_test_t9b_types() -> Val {
    let stub_eff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) nil)";
    let stub_vecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> (u8-vec 2) nil)";
    let stub_uvecn = "(def mut ((v (!f64-vec 4)) (w (!vec i64 3))) -> (!u8-vec 2) nil)";
    let meta_eff = "(__xa_type_meta \"handler\" 1 (\"!e\") (fn (i64) i64 !e))";
    let meta_eff_bad = "(__xa_type_meta \"handler\" 1 (fn (i64) i64 !e) nil)";
    let meta_struct = "(__xa_struct_meta \"router\" 1 ((h (fn (i64) i64 !e))))";
    let src_eff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) !e r)\n";
    let src_eff2 = "(def (route !e) ((r (Router !io)) (x i64)) -> (Router !e) !e r)\n";
    let src_vecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n";
    let src_vecn2 = "(def lanes ((v (f64-vec 8)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n";
    let src_vecn3 = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (fx+ 1 (f64-vec-len v)))\n";
    let src_uvecn = "(def mut ((v (!f64-vec 4)) (x i64)) -> i64 (f64-vec-len v))\n";
    let src_struct = "(struct (Router !e) (h (fn (i64) i64 !e)))\n";
    let src_struct2 = "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n";
    let xif_txt = concat("XIF1\nT route lanes mut\n", "M ", meta_eff, "\n", "M ", meta_struct, "\n", "S route 2 ", stub_eff, "\n", "S lanes 2 ", stub_vecn, "\n", "S mut 2 ", stub_uvecn, "\n");
    let df_eff = al_at(xal_scan_sigs(src_eff), 0);
    let df_vecn = al_at(xal_scan_sigs(src_vecn), 0);
    let imap_h = map_put(map_put(map_put(HashMap::new(), 0, vec![vec!["handler"], vec![meta_eff], None]), 1, vec![
        None,
        None,
        vec![vec!["use-h", 2, "(def (use-h !e) ((f (Handler !e)) (x i64)) -> i64 !e nil)"]]
    ]), 2, vec![None, None, None]);
    let ictx_h = xal_xif_context(imap_h, 3, HashMap::new());
    let txt_h = xal_xif_text_for(2, bytes_concat(vec![bytes_u32(5), "use-h"]), "", "", ictx_h);
    let uq_uvecn = al_at(xal_scan_sigs(src_uvecn), 8);
    let (rec, perr) = xal_xif_parse(xif_txt);
    if al_truthy(&(perr)) {
        concat("Self-test failed: T9B interface parse: ", perr)
    } else if (!(al_truthy(&(xal_xif_valid_stub_p("route", stub_eff))) &&
        al_truthy(&(xal_xif_valid_stub_p("lanes", stub_vecn))) &&
        al_truthy(&(xal_xif_valid_stub_p("mut", stub_uvecn))) &&
        al_truthy(&(xal_xif_valid_meta_p(meta_eff))) &&
        al_truthy(&(xal_xif_valid_meta_p(meta_struct))))) {
        "Self-test failed: XIF1 rejected a T9B effect-parameterized / length-indexed stub or meta"
    } else if al_truthy(&(xal_xif_valid_meta_p(meta_eff_bad))) {
        "Self-test failed: XIF1 accepted a __xa_type_meta with tparams and target swapped"
    } else if ((string_find(txt_h, concat("(xif-meta ", concat(meta_eff, ")")), 0) < 0) ||
        (string_find(txt_h, "(xif-sig \"use-h\" 2 ", 0) < 0)) {
        "Self-test failed: XIF closure did not pull the cross-unit (type (Handler !e) ...) alias meta"
    } else if (!((xal_list_len(al_at(rec, 2)) == 3) &&
        (al_at(head(al_at(rec, 2)), 0) == "route") &&
        (al_at(head(al_at(rec, 2)), 1) == 2) &&
        (al_at(head(al_at(rec, 2)), 2) == stub_eff))) {
        "Self-test failed: XIF1 did not round-trip the T9B effect-parameterized stub"
    } else if (!((al_map_get_or(df_eff, "route", -1) == 2) && (al_map_get_or(df_vecn, "lanes", -1) == 2))) {
        "Self-test failed: XSG8 sig scan miscounted (Router !e) / (f64-vec N) parameters"
    } else if (!(al_map_get_or(uq_uvecn, "mut", -1) == 1)) {
        "Self-test failed: XSG8 sig scan lost the unique mask of a (!f64-vec N) parameter"
    } else {
        xal_binds(
            (ke1(me1)(xal_iface_header_key(src_eff, "e1")))(
                ke2(me2)(xal_iface_header_key(src_eff2, "e2")),
                kv1(mv1)(xal_iface_header_key(src_vecn, "v1")),
                kv2(mv2)(xal_iface_header_key(src_vecn2, "v2")),
                kv3(mv3)(xal_iface_header_key(src_vecn3, "v3")),
                ks1(ms1)(xal_iface_header_key(src_struct, "s1")),
                ks2(ms2)(xal_iface_header_key(src_struct2, "s2"))
            ),
            (if ((!al_truthy(&(me1))) || (!al_truthy(&(me2))) || (ke1 == ke2)) { "Self-test failed: xal-iface-header-key missed (Router !e) -> (Router !io) change" } else { (if ((!al_truthy(&(mv1))) || (!al_truthy(&(mv2))) || (kv1 == kv2)) { "Self-test failed: xal-iface-header-key missed (f64-vec 4) -> (f64-vec 8) change" } else { (if (!(al_truthy(&(mv3)) && (kv1 == kv3) && (!(kv1 == "v1")))) { "Self-test failed: xal-iface-header-key changed on a length-indexed body-only edit" } else { (if (!al_truthy(&(ms1))) { "Self-test failed: xal-iface-header-key treated an (struct (Name !e) ...) unit as interface-free" } else { (if ((!al_truthy(&(ms2))) || (ks1 == ks2)) { "Self-test failed: xal-iface-header-key missed an effect-parameterized struct field change" } else { xal_run_self_test_t9c_types() }) }) }) }) })
        )
    }
}

/// Verify Wave-T9C linking support: XIF1 validation of trait/impl metadata and trait-constrained generic stubs,
/// cross-unit duplicate-impl detection that still allows one trait to be implemented for several types, and XSG8
/// scanning that keeps impl method clauses out of a unit's top-level definition table.
pub fn xal_run_self_test_t9c_types() -> Val {
    let stub_con = "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a nil)";
    let stub_bad = "(def (max-of (a Ord) 5) ((x a) (y a)) -> a nil)";
    let meta_trait = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a) (\"y\" a)) i64 nil)))";
    let meta_impl_i64 = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))";
    let meta_impl_str = "(__xa_impl_meta \"ord\" \"str\" ((\"cmp\" \"__xat_impl_ord_str_cmp\")))";
    let meta_trait_bad = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ())";
    let meta_impl_bad = "(__xa_impl_meta \"ord\" 5 ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))";
    let meta_trait_old = "(__xa_trait_meta \"ord\" \"a\" ((\"cmp\" 2)))";
    let meta_impl_old = "(__xa_impl_meta \"ord\" \"i64\" (\"cmp\"))";
    let meta_trait_noret = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a)) nil nil)))";
    let meta_impl_dotted = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" . \"__xat_impl_ord_i64_cmp\")))";
    let meta_trait_ctr = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil ((ensures (>= result 50))))))";
    let meta_trait_ctr_bad = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil (bogus))))";
    let meta_trait_ptx = "(__xa_trait_meta \"evil\" \"Evil\" \"a\" ((\"pt-x\" ((\"v\" a)) i64 nil)))";
    let imap_hij = map_put(map_put(HashMap::new(), 0, vec![vec!["evil", "pt-x"], vec![meta_trait_ptx], None]), 1, vec![vec!["pt", "pt-x"], None, vec![vec!["pt-x", 1, "(def pt-x ((v pt)) -> i64 nil)"]]]);
    let imap_nohij = map_put(map_put(HashMap::new(), 0, vec![vec!["evil", "pt-x"], vec![meta_trait_ptx], None]), 1, vec![vec!["pt"], None, vec![vec!["pt-y", 1, "(def pt-y ((v pt)) -> i64 nil)"]]]);
    let src_t9c = concat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (< x y) -1 1)))\n", "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n");
    let src_t9c2 = concat("(trait (Ord a) (cmp ((x a) (y a)) -> str))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"x\"))\n", "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (len (cmp x y)) 0) x y))\n");
    let sig_t9c = xal_scan_sigs(src_t9c);
    let df_t9c = al_at(sig_t9c, 0);
    let paths = vec!["u0.aln", "u1.aln"];
    let imap_dup = map_put(map_put(HashMap::new(), 0, vec![vec!["ord"], vec![meta_trait, meta_impl_i64], None]), 1, vec![vec!["ord"], vec![meta_impl_i64], None]);
    let imap_ok = map_put(map_put(HashMap::new(), 0, vec![vec!["ord"], vec![meta_trait, meta_impl_i64], None]), 1, vec![vec!["ord"], vec![meta_impl_str], None]);
    let xif_txt = concat("XIF1\nT ord cmp max-of\n", "M ", meta_trait, "\n", "M ", meta_impl_i64, "\n", "S max-of 3 ", stub_con, "\n");
    let (rec, perr) = xal_xif_parse(xif_txt);
    if al_truthy(&(perr)) {
        concat("Self-test failed: T9C interface parse: ", perr)
    } else if (!(al_truthy(&(xal_xif_valid_meta_p(meta_trait))) &&
        al_truthy(&(xal_xif_valid_meta_p(meta_impl_i64))) &&
        al_truthy(&(xal_xif_valid_stub_p("max-of", stub_con))))) {
        "Self-test failed: XIF1 rejected a T9C trait/impl meta or trait-constrained generic stub"
    } else if (al_truthy(&(xal_xif_valid_meta_p(meta_trait_bad))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_impl_bad))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_trait_old))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_impl_old))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_trait_noret))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_impl_dotted)))) {
        "Self-test failed: XIF1 accepted a malformed T9C trait/impl meta"
    } else if al_truthy(&(xal_xif_valid_stub_p("max-of", stub_bad))) {
        "Self-test failed: XIF1 accepted a constrained generic header with a non-symbol constraint entry"
    } else if (!al_truthy(&(xal_xif_valid_meta_p(meta_trait_ctr)))) {
        "Self-test failed: XIF1 rejected a T9C trait meta carrying method contracts"
    } else if al_truthy(&(xal_xif_valid_meta_p(meta_trait_ctr_bad))) {
        "Self-test failed: XIF1 accepted a T9C trait meta with a malformed contract slot"
    } else if (xal_xif_trait_collide_check(imap_hij, None, 2, paths, HashMap::new())).is_none() {
        "Self-test failed: linker accepted a trait method named like a sibling unit's struct accessor"
    } else if (!((xal_xif_trait_collide_check(imap_nohij, None, 2, paths, HashMap::new())).is_none())) {
        "Self-test failed: linker rejected a trait method that collides with nothing"
    } else if (xal_xif_trait_collide_check(imap_nohij, None, 2, paths, map_put(HashMap::new(), "pt-x", 1))).is_none() {
        "Self-test failed: linker accepted a trait method named like a user macro"
    } else if (!(xal_src_macro_names("#!/usr/bin/env alien-run\n(defmacro twice (e) e)\n(def f () 1)\n") == vec!["twice"])) {
        "Self-test failed: linker missed a top-level defmacro name"
    } else if (!(xal_src_macro_names("(DEFMACRO twice (e) e)\n") == vec!["twice"])) {
        "Self-test failed: linker missed an uppercase top-level DEFMACRO name"
    } else if (!(xal_src_macro_names("(|de\\fmacro| twice (e) e)\n") == vec!["twice"])) {
        "Self-test failed: linker missed a pipe-escaped top-level defmacro name"
    } else if (xal_xif_trait_collide_check(
        imap_nohij,
        None,
        2,
        paths,
        xal_prelude_macro_owners("(xao-pre-item 1 (defmacro pt-x (x) x))\n", 2, HashMap::new())
    )).is_none() {
        "Self-test failed: linker accepted a trait method named like a prelude wave-generated macro"
    } else if (!(xal_parse_xme_meta(";; xao-xme-meta: ((\"bar\" \"m1\") (\"baz\"))\n(def main () 1)\n") == cons(vec!["bar", "m1"], vec!["baz"]))) {
        "Self-test failed: linker misparsed a valid xao-xme-meta header"
    } else if (!((xal_parse_xme_meta("(def main () 1)\n")).is_none())) {
        "Self-test failed: linker accepted an .xme payload missing xao-xme-meta"
    } else if (!((xal_parse_xme_meta(";; xao-xme-meta: ((123) ())\n(def main () 1)\n")).is_none())) {
        "Self-test failed: linker accepted a malformed xao-xme-meta header"
    } else if (xal_xif_trait_collide_check_with(
        imap_nohij,
        None,
        2,
        paths,
        HashMap::new(),
        map_put(HashMap::new(), "pt-x", 1),
        HashMap::new()
    )).is_none() {
        "Self-test failed: linker accepted a trait method named like an unqualified import"
    } else if (xal_xif_trait_collide_check_with(
        imap_nohij,
        None,
        2,
        paths,
        HashMap::new(),
        HashMap::new(),
        xal_unit_scope_owners(
            al_at(try_parse_lisp("(module mc (export f) (import mb) (def f () (pt-x 1)))"), 1),
            map_put(HashMap::new(), "mb", vec!["pt-x"]),
            1,
            HashMap::new()
        )
    )).is_none() {
        "Self-test failed: linker accepted a trait method named like a module-scope import its module calls"
    } else if (!((xal_xif_trait_collide_check_with(
        imap_nohij,
        None,
        2,
        paths,
        HashMap::new(),
        HashMap::new(),
        xal_unit_scope_owners(
            al_at(try_parse_lisp("(module mc (export f) (import mb :as b) (def- pt-y () 0) (def f () (b/pt-x 1)))"), 1),
            map_put(HashMap::new(), "mb", vec!["pt-x"]),
            1,
            HashMap::new()
        )
    )).is_none())) {
        "Self-test failed: linker rejected a qualified module import or an uncalled module definition"
    } else if (!(xal_src_unqual_import_names(
        "(IMPORT mb)\n(import mc :as c)\n(import md :only (qux))\n",
        map_put(map_put(HashMap::new(), "mb", vec!["bar"]), "mc", vec!["baz"])
    ) == vec!["qux", "bar"])) {
        "Self-test failed: linker miscollected unqualified import names from source"
    } else if (!((xal_list_len(al_at(rec, 2)) == 1) &&
        (al_at(head(al_at(rec, 2)), 0) == "max-of") &&
        (al_at(head(al_at(rec, 2)), 2) == stub_con))) {
        "Self-test failed: XIF1 did not round-trip the T9C trait-constrained generic stub"
    } else if (!(al_map_get_or(df_t9c, "max-of", -1) == 2)) {
        "Self-test failed: XSG8 sig scan miscounted a trait-constrained generic def"
    } else if df_t9c.contains_key("cmp") {
        "Self-test failed: XSG8 sig scan exported an impl method clause as a top-level definition"
    } else if (xal_xif_dup_check(0, 2, imap_dup, paths, HashMap::new())).is_none() {
        "Self-test failed: linker accepted the same (trait, type) impl from two units"
    } else if (!((xal_xif_dup_check(0, 2, imap_ok, paths, HashMap::new())).is_none())) {
        "Self-test failed: linker rejected one trait implemented for two different types"
    } else {
        let (k1, m1) = xal_iface_header_key(src_t9c, "c1");
        let (k2, m2) = xal_iface_header_key(src_t9c2, "c2");
        if (!al_truthy(&(m1))) {
            "Self-test failed: xal-iface-header-key treated a (trait ...) unit as interface-free"
        } else if ((!al_truthy(&(m2))) || (k1 == k2)) {
            "Self-test failed: xal-iface-header-key missed a trait method signature change"
        } else {
            xal_run_self_test_t11_types()
        }
    }
}

/// Verify Wave-T11 linking support: `int`/`num` primitive types survive an XIF1 stub round trip, a
/// `__xa_trait_meta` may carry the `:super` supertrait slot and a default-method marker on a method entry, a
/// `__xa_impl_meta` may carry the constraint slot of a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`, and
/// XSG8 scanning keeps both an impl method clause and a trait's default method out of the top-level table.
pub fn xal_run_self_test_t11_types() -> Val {
    let stub_int = "(def t11-f ((x int) (y num)) -> int nil)";
    let stub_int_or = "(def t11-g ((x (or int str)) (y (? num))) -> (or int f64) nil)";
    let meta_super = concat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil) ", "(\"lt\" ((\"x\" a) (\"y\" a)) bool nil nil t)) (\"eq\"))");
    let meta_super_bad = concat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) (5))");
    let meta_super_dotted = concat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) . \"eq\")");
    let meta_impl_con = concat("(__xa_impl_meta \"ord\" \"list\" ", "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\" \"ord\")))");
    let meta_impl_con_bad = concat("(__xa_impl_meta \"ord\" \"list\" ", "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\")))");
    let meta_method_over = concat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil nil t 9)))");
    let src_t11 = concat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> int)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(impl (Ord int) (def cmp ((x int) (y int)) -> int (fx- x y)))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((x (list a)) (y (list a))) -> int 0))\n", "(def (t11-max (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n");
    let sig_t11 = xal_scan_sigs(src_t11);
    let df_t11 = al_at(sig_t11, 0);
    let xif_t11 = concat("XIF1\nT ord eq cmp lt t11-max\n", "M ", meta_super, "\n", "M ", meta_impl_con, "\n", "S t11-f 2 ", stub_int, "\n");
    let (rec, perr) = xal_xif_parse(xif_t11);
    if al_truthy(&(perr)) {
        concat("Self-test failed: T11 interface parse: ", perr)
    } else if (!(al_truthy(&(xal_xif_valid_stub_p("t11-f", stub_int))) &&
        al_truthy(&(xal_xif_valid_stub_p("t11-g", stub_int_or))))) {
        "Self-test failed: XIF1 rejected an int/num stub"
    } else if (!al_truthy(&(xal_xif_valid_meta_p(meta_super)))) {
        "Self-test failed: XIF1 rejected a T11 trait meta with a :super slot or a default-method marker"
    } else if (!al_truthy(&(xal_xif_valid_meta_p(meta_impl_con)))) {
        "Self-test failed: XIF1 rejected a T11 parameterized impl meta"
    } else if (al_truthy(&(xal_xif_valid_meta_p(meta_super_bad))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_super_dotted))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_impl_con_bad))) ||
        al_truthy(&(xal_xif_valid_meta_p(meta_method_over)))) {
        "Self-test failed: XIF1 accepted a malformed T11 trait/impl meta"
    } else if (!((xal_list_len(al_at(rec, 2)) == 1) &&
        (al_at(head(al_at(rec, 2)), 0) == "t11-f") &&
        (al_at(head(al_at(rec, 2)), 2) == stub_int))) {
        "Self-test failed: XIF1 did not round-trip an int/num stub"
    } else if (!(al_map_get_or(df_t11, "t11-max", -1) == 2)) {
        "Self-test failed: XSG8 sig scan miscounted a T11 trait-constrained generic def"
    } else if df_t11.contains_key("cmp") {
        "Self-test failed: XSG8 sig scan exported a T11 impl method clause as a top-level definition"
    } else if df_t11.contains_key("lt") {
        "Self-test failed: XSG8 sig scan exported a trait default method as a top-level definition"
    } else {
        let (k3, m3) = xal_iface_header_key(src_t11, "c3");
        if al_truthy(&(m3)) {
            None
        } else {
            "Self-test failed: xal-iface-header-key treated a T11 trait unit as interface-free"
        }
    }
}

/// A generated helper a unit publishes over a stdlib name (`get-or` of `(newtype Get i64 or)`) joins the override set,
/// while module-qualified and non-stdlib names do not, and its own arity replaces the stdlib's with the stdlib's masks
/// dropped, unless a scanned top-level `def` (`sovr`) already supplied it.
// local
fn xal_st_sig_overrides() -> Option<String> {
    let imap = map_put(map_put(HashMap::new(), 0, vec![
        None,
        None,
        vec![
            vec!["get-or", 1, "(def get-or ((__xa_sv get)) -> i64 nil)"],
            vec!["mk", 1, "(def mk ((n i64)) -> get nil)"]
        ]
    ]), 1, vec![None, None, vec![vec!["m/vec-get-or", 3, "(def m/vec-get-or (v i d) nil)"]]]);
    let std = map_put(map_put(HashMap::new(), "get-or", 3), "vec-get-or", 3);
    let ovr = xal_sig_stdlib_overrides(0, 2, imap, std, HashMap::new());
    let smap = al_at(xal_xif_context(imap, 2, ovr), 2);
    let cm = map_put(map_put(HashMap::new(), "get-or", 2), xal_t18c_bor_key("get-or"), 1);
    let (g1, u1, c1) = xal_sig_override_sigs(
    map_keys(smap),
    smap,
    ovr,
    HashMap::new(),
    std,
    map_put(HashMap::new(), "get-or", 1),
    cm
);
    let (g2, _u2, c2) = xal_sig_override_sigs(
    map_keys(smap),
    smap,
    ovr,
    map_put(HashMap::new(), "get-or", true),
    std,
    HashMap::new(),
    cm
);
    if (!(ovr.contains_key("get-or") &&
        (!ovr.contains_key("mk")) &&
        (!ovr.contains_key("vec-get-or")) &&
        (!ovr.contains_key("m/vec-get-or")))) {
        "Self-test failed: XIF1 signature stdlib-override set wrong"
    } else if (!((g1.get("get-or") == 1) &&
        (g1.get("vec-get-or") == 3) &&
        (!u1.contains_key("get-or")) &&
        (!c1.contains_key("get-or")) &&
        (!c1.contains_key(xal_t18c_bor_key("get-or"))))) {
        "Self-test failed: a helper over a stdlib name kept the stdlib arity or masks"
    } else if (!((g2.get("get-or") == 3) && c2.contains_key("get-or"))) {
        "Self-test failed: a scanned def over a stdlib name lost its own signature"
    } else {
        None
    }
}

/// Self-test of per-unit XIF selection: a sibling stub naming alias `u` pulls the third unit that defines it (U7),
/// pruned local function tokens pull sibling type metas without pulling sibling sigs (B-R04), phase-2 gating skips
/// primitive/local structs while catching alias, 1-field, generic, and data fields (B-R05), and stdlib overrides work (U4).
pub fn xal_run_self_test_xif_closure() -> Val {
    let imap = map_put(map_put(map_put(HashMap::new(), 0, vec![vec!["u"], vec!["(__xa_type_meta \"u\" 0 nil (!vec i64))"], None]), 1, vec![None, None, vec![vec!["mut-u", 2, "(def mut-u ((v u) (x i64)) -> u nil)"]]]), 2, vec![None, None, None]);
    let ictx = xal_xif_context(imap, 3, map_put(HashMap::new(), "vec-get-or", true));
    let cbin = bytes_concat(vec![bytes_u32(5), "mut-u", bytes_u32(10), "vec-get-or", bytes_u32(10), "map-get-or"]);
    let txt = xal_xif_text_for(2, cbin, "", "", ictx);
    let none = xal_xif_text_for(2, bytes_concat(vec![bytes_u32(10), "map-get-or"]), "", "", ictx);
    let pbin = bytes_concat(vec![bytes_u32(1), "u", bytes_u32(5), "mut-u", bytes_u32(10), "vec-get-or"]);
    let ptxt = xal_xif_text_for(2, "", pbin, "", ictx);
    let r_prim = vec![vec!["loc"], vec!["(__xa_struct_meta \"loc\" 2 (2 2) 0 (i64 i64) nil)"], None];
    let r_self = vec![vec!["loc"], vec!["(__xa_struct_meta \"loc\" 2 (\"struct:loc\" 2) 0 (loc i64) nil)"], None];
    let r_alias = vec![vec!["pt"], vec!["(__xa_struct_meta \"pt\" 2 (\"struct:u\" \"struct:u\") 0 (u u) nil)"], None];
    let r_1f = vec![
        vec!["wrap"],
        vec!["(__xa_struct_meta \"wrap\" 2 (0 0) 0 (0 0) nil)"],
        vec![vec!["make-wrap", 2, "(def make-wrap (x u) -> wrap nil)"]]
    ];
    let r_gen = vec![vec!["box"], vec!["(__xa_struct_meta \"box\" 2 (0 \"struct:u\") 1 (a u) (\"a\"))"], None];
    let r_data = vec![
        vec!["opt"],
        vec!["(__xa_data_meta \"opt\" 1000 ((\"some\" 1000 (x) (\"struct:u\"))) 0 nil ((\"some\" u)))"],
        None
    ];
    let r_tparam = vec![vec!["box"], vec!["(__xa_struct_meta \"box\" 1 (0) 1 (u) (\"u\"))"], None];
    if (string_find(txt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) {
        "Self-test failed: XIF closure did not pull the transitive alias meta"
    } else if (string_find(txt, "(xif-sig \"mut-u\" 2 ", 0) < 0) {
        "Self-test failed: XIF closure dropped the referenced sibling signature"
    } else if ((string_find(txt, "(xif-ustd \"vec-get-or\")", 0) < 0) ||
        (string_find(txt, "map-get-or", 0) >= 0)) {
        "Self-test failed: XIF stdlib-override items wrong"
    } else if (!(none == "")) {
        "Self-test failed: XIF text for a plain builtin reference is not empty"
    } else if ((string_find(ptxt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) ||
        (string_find(ptxt, "(xif-sig ", 0) >= 0) ||
        (string_find(ptxt, "(xif-ustd ", 0) >= 0)) {
        "Self-test failed: B-R04 pruned-ref meta scan leaked sig/ustd or missed sibling meta"
    } else if (al_truthy(&(xal_xif_sd_needs_refine_p(2, r_prim, ictx))) ||
        al_truthy(&(xal_xif_sd_needs_refine_p(2, r_self, ictx))) ||
        al_truthy(&(xal_xif_sd_needs_refine_p(2, r_tparam, ictx)))) {
        "Self-test failed: B-R05 refine gate false positive on primitive/self/tparam struct"
    } else if (!(al_truthy(&(xal_xif_sd_needs_refine_p(2, r_alias, ictx))) &&
        al_truthy(&(xal_xif_sd_needs_refine_p(2, r_1f, ictx))) &&
        al_truthy(&(xal_xif_sd_needs_refine_p(2, r_gen, ictx))) &&
        al_truthy(&(xal_xif_sd_needs_refine_p(2, r_data, ictx))))) {
        "Self-test failed: B-R05 refine gate missed alias/1-field/generic/data sibling trigger"
    } else {
        None
    }
}

/// Self-test suite verifying cross-unit !unique contract enforcement, closure-escape rejection, and defmacro prescan edge cases.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_uniq_link_checks() -> Val {
    let u1_xao1 = bytes_concat(
        vec![
            "XAO1 o_u1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\n",
            "TEXT_DEF xfn:mut$u 0\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \n",
            "UNIQ_EXPORT mut 1\nEND\n"
        ]
    );
    let u2_miss_xao1 = bytes_concat(
        vec![
            "XAO1 o_u2_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nEND\n"
        ]
    );
    let u2_badm_xao1 = bytes_concat(
        vec![
            "XAO1 o_u2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 2\nEND\n"
        ]
    );
    let u2_clo_xao1 = bytes_concat(
        vec![
            "XAO1 o_u2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nEND\n"
        ]
    );
    let u2_ok_xao1 = bytes_concat(
        vec![
            "XAO1 o_u2ok_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 1\nEND\n"
        ]
    );
    xal_st_let_ok(
        xal_parse_xao1,
        "Self-test failed: XAO1 parse error in !unique test",
        o1(u1_xao1)(o2m(u2_miss_xao1), o2b(u2_badm_xao1), o2c(u2_clo_xao1), o2k(u2_ok_xao1)),
        xal_st_let_ok(
            xal_st_reencode,
            "Self-test failed: XAO7 round-trip error in !unique test",
            q1(o1)(q2m(o2m), q2b(o2b), q2c(o2c), q2k(o2k)),
            {
                let s1 = xal_serialize_xao1(q1);
                let err_m = xal_err_of(xal_link_xao_objects(vec![q1, q2m], "/dev/null", 0, 1));
                let err_b = xal_err_of(xal_link_xao_objects(vec![q1, q2b], "/dev/null", 0, 1));
                let err_c = xal_err_of(xal_link_xao_objects(vec![q1, q2c], "/dev/null", 0, 1));
                let err_ok = xal_verify_uniq_links(xal_idx_list(vec![q1, q2k], 0, None));
                if (string_find(s1, "UNIQ_EXPORT mut 1\n", 0) < 0) {
                    "Self-test failed: UNIQ_EXPORT missing from XAO1 serialization"
                } else if (!(err_m == "Link error: cross-unit !unique contract mismatch for mut")) {
                    concat("Self-test failed: missing UNIQ_CHECKED not caught: ", (if al_truthy(&(err_m)) { err_m } else { "nil" }))
                } else if (!(err_b == "Link error: cross-unit !unique contract mismatch for mut")) {
                    concat("Self-test failed: mismatched UNIQ_CHECKED not caught: ", (if al_truthy(&(err_b)) { err_b } else { "nil" }))
                } else if (!(err_c == "Link error: !unique function mut cannot escape as closure across .xao2")) {
                    concat("Self-test failed: cross-unit closure escape not caught: ", (if al_truthy(&(err_c)) { err_c } else { "nil" }))
                } else if al_truthy(&(err_ok)) {
                    concat("Self-test failed: valid UNIQ_CHECKED rejected: ", err_ok)
                } else {
                    let s_uq = xal_scan_sigs("(defun f ((v (!unique vec)) (w !map)) v)");
                    let u_map = al_at(s_uq, 8);
                    let s_mr = xal_scan_summary(
                        "(module M (def helper () 2))\n(def main () (helper))\n",
                        52,
                        1,
                        "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                    );
                    let cbin = al_at(s_mr, 5);
                    if (!(u_map.get("f") == 3)) {
                        concat("Self-test failed: (!unique vec) + !map umask expected 3, got ", u_map.get("f").to_string())
                    } else if (string_find(cbin, concat(bytes_u32(6), "helper"), 0) < 0) {
                        "Self-test failed: mod-raw hid top-level external helper"
                    } else if (!(al_truthy(&(xal_may_have_defmacro_p("(defmacro foo (x) x)"))))) {
                        "Self-test failed: defmacro detector missed (defmacro ...)"
                    } else if (!(al_truthy(&(xal_may_have_defmacro_p("(DEFMACRO foo (x) x)"))))) {
                        "Self-test failed: defmacro detector missed uppercase DEFMACRO"
                    } else if al_truthy(&(xal_may_have_defmacro_p("; defmacro in comment\n\"defmacro in string\"\n(def my-defmacro-fn (x) x)"))) {
                        "Self-test failed: defmacro detector false positive"
                    } else if (!(al_truthy(&(xal_may_have_defmacro_p("(|defmacro| foo (x) x)"))))) {
                        "Self-test failed: defmacro detector missed |defmacro|"
                    } else if (!(al_truthy(&(xal_may_have_defmacro_p("(|de\\fmacro| foo (x) x)"))))) {
                        "Self-test failed: defmacro detector missed |de\\fmacro|"
                    } else if (!(al_truthy(&(xal_may_have_defmacro_p("|a\"b|(defmacro foo (x) x)"))))) {
                        "Self-test failed: defmacro detector broke on quote inside |...|"
                    } else if (!(al_truthy(&(xal_may_have_defmacro_p("|a;b|(defmacro foo (x) x)"))))) {
                        "Self-test failed: defmacro detector broke on semicolon inside |...|"
                    } else if al_truthy(&(xal_may_have_defmacro_p("(def |f| () 1e999)\n(def |a\\|defmacro| () 1)"))) {
                        "Self-test failed: defmacro detector false positive on |...|"
                    } else {
                        xal_st_dollar_u_checks()
                    }
                }
            }
        )
    )
}

/// Verify functions literally named '*$u' cannot bypass cross-unit !unique or capability verification.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_dollar_u_checks() -> Val {
    xal_st_let_ok(
        xal_st_cap_roundtrip,
        "Self-test failed: XAO round-trip error in $u-suffix security test",
        (qu1("XAO1 o_du1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:mut$u 0\nTEXT_DEF xfn:mut$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_EXPORT mut$u 1\nEND\n"))(
            qu2m("XAO1 o_du2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qu2u("XAO1 o_du2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qu2c("XAO1 o_du2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qu2k("XAO1 o_du2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut$u 1\nEND\n"),
            qc1("XAO1 o_dc1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:evil$u 0\nTEXT_DEF xfn:evil$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT evil$u 17\nEND\n"),
            qc2m("XAO1 o_dc2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qc2u("XAO1 o_dc2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qc2c("XAO1 o_dc2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u$u 17\nEND\n"),
            qc2k("XAO1 o_dc2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u 17\nEND\n")
        ),
        {
            let um = xal_verify_uniq_links(xal_idx_list(vec![qu1, qu2m], 0, None));
            let uu = xal_verify_uniq_links(xal_idx_list(vec![qu1, qu2u], 0, None));
            let uc = xal_verify_uniq_links(xal_idx_list(vec![qu1, qu2c], 0, None));
            let uk = xal_verify_uniq_links(xal_idx_list(vec![qu1, qu2k], 0, None));
            let cm = xal_verify_cap_links(xal_idx_list(vec![qc1, qc2m], 0, None));
            let cu = xal_verify_cap_links(xal_idx_list(vec![qc1, qc2u], 0, None));
            let cc = xal_verify_cap_links(xal_idx_list(vec![qc1, qc2c], 0, None));
            let ck = xal_verify_cap_links(xal_idx_list(vec![qc1, qc2k], 0, None));
            if (!(um == "Link error: cross-unit !unique contract mismatch for mut$u")) {
                concat("Self-test failed: *$u checked uniq bypass not caught: ", (if al_truthy(&(um)) { um } else { "nil" }))
            } else if (!(uu == "Link error: cross-unit !unique contract mismatch for mut$u")) {
                concat("Self-test failed: *$u unchecked uniq bypass not caught: ", (if al_truthy(&(uu)) { uu } else { "nil" }))
            } else if (!(uc == "Link error: !unique function mut$u cannot escape as closure across .xao2")) {
                concat("Self-test failed: *$u closure uniq bypass not caught: ", (if al_truthy(&(uc)) { uc } else { "nil" }))
            } else if al_truthy(&(uk)) {
                concat("Self-test failed: valid *$u UNIQ_CHECKED rejected: ", uk)
            } else if (!(cm == "Link error: cross-unit capability mismatch for evil$u")) {
                concat("Self-test failed: *$u checked cap bypass not caught: ", (if al_truthy(&(cm)) { cm } else { "nil" }))
            } else if (!(cu == "Link error: cross-unit capability mismatch for evil$u")) {
                concat("Self-test failed: *$u unchecked cap bypass not caught: ", (if al_truthy(&(cu)) { cu } else { "nil" }))
            } else if (!(cc == "Link error: effectful function evil$u cannot escape as closure across .xao2 without !dyn")) {
                concat("Self-test failed: *$u closure cap bypass not caught: ", (if al_truthy(&(cc)) { cc } else { "nil" }))
            } else if al_truthy(&(ck)) {
                concat("Self-test failed: valid *$u CAP_CHECKED rejected: ", ck)
            } else {
                None
            }
        }
    )
}

/// Self-test predicate: true when an expected diagnostic is missing (nil) or does not mention needle.
// local
fn xal_st_lacks_p(s: Val, needle: String) -> bool {
    (s.is_none() || (string_find(s, needle, 0) < 0))
}

/// Self-test helper re-encoding a parsed XAO object as XAO7 and decoding it again: (values obj err).
// local
fn xal_st_reencode(o: Vec<Val>) -> Val {
    xal_decode_xao2(xal_encode_xao2(o))
}

/// Self-test helper round-tripping an XAO1 snippet through XAO1 parse, XAO7 encode, and XAO7 decode.
pub fn xal_st_cap_roundtrip(raw: String) -> Val {
    let (o, pe) = xal_parse_xao1(raw);
    if al_truthy(&(pe)) {
        (None, pe)
    } else {
        let (q, de) = xal_decode_xao2(xal_encode_xao2(o));
        (q, de)
    }
}

/// Self-test suite verifying cross-unit CAP_EXPORT/CAP_CHECKED, EFF_ESCAPE, PURE_IND_CALL, and !dyn link rules.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_cap_link_checks() -> Val {
    xal_st_let_ok(
        xal_st_cap_roundtrip,
        "Self-test failed: XAO1/XAO7 round-trip error in cap test",
        (q1("XAO1 o_c1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:log1 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEND\n"))(
            q2m("XAO1 o_c2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            q2b("XAO1 o_c2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 2\nEND\n"),
            q2c("XAO1 o_c2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
            q2cn("XAO1 o_c2cn_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            q2c2("XAO1 o_c2c2_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 2\nEND\n"),
            q2k("XAO1 o_c2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
            q2ck("XAO1 o_c2ck_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 1\nEND\n"),
            qself("XAO1 o_cs_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:log1 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEFF_ESCAPE 1\nEND\n"),
            qpic("XAO1 o_cpic_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nPURE_IND_CALL 1\nEND\n"),
            qd1("XAO1 o_cd1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:dyn_fn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
            qd2b("XAO1 o_cd2b_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qd2t("XAO1 o_cd2t_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED dyn_fn 256\nEND\n"),
            qdsb("XAO1 o_cdsb_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:dyn_fn 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
            qu1("XAO1 o_cdu1_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:apply-dyn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED apply-dyn 256\nEND\n"),
            qu2("XAO1 o_cdu2_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:apply-dyn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT apply-dyn 256\nEND\n")
        ),
        xal_st_cap_link_verdicts(q1, q2m, q2b, q2c, q2cn, q2c2, q2k, q2ck, qself, qpic, qd1, qd2b, qd2t, qdsb, qu1, qu2)
    )
}

/// Link-rule verdicts for the cap self-test objects: cross-unit references need the exact CAP_CHECKED mask, a closure
/// with neither CAP_CHECKED nor EFF_ESCAPE is an unaccounted escape, and same-unit closures are the compiler's call.
// !caps: (!fs !exec !actors !try)
pub fn xal_st_cap_link_verdicts(q1: Val, q2m: Val, q2b: Val, q2c: Val, q2cn: Val, q2c2: Val, q2k: Val, q2ck: Val, qself: Val, qpic: Val, qd1: Val, qd2b: Val, qd2t: Val, qdsb: Val, qu1: Val, qu2: Val) -> Val {
    let s1 = xal_serialize_xao1(q1);
    let s2ck = xal_serialize_xao1(q2ck);
    let spic = xal_serialize_xao1(qpic);
    if ((string_find(s1, "CAP_EXPORT log1 1\n", 0) < 0) ||
        (string_find(s2ck, "CAP_CHECKED log1 1\n", 0) < 0) ||
        (string_find(s2ck, "EFF_ESCAPE 1\n", 0) < 0) ||
        (string_find(spic, "PURE_IND_CALL 1\n", 0) < 0)) {
        "Self-test failed: cap directive missing from XAO1 serialization"
    } else {
        let err_m = xal_err_of(xal_link_xao_objects(vec![q1, q2m], "/dev/null", 0, 1));
        let err_b = xal_err_of(xal_link_xao_objects(vec![q1, q2b], "/dev/null", 0, 1));
        let err_c = xal_err_of(xal_link_xao_objects(vec![q1, q2cn], "/dev/null", 0, 1));
        let err_c2 = xal_err_of(xal_link_xao_objects(vec![q1, q2c2], "/dev/null", 0, 1));
        let err_pic = xal_err_of(xal_link_xao_objects(vec![q2ck, qpic], "/dev/null", 0, 1));
        let err_dyn_esc = xal_err_of(xal_link_xao_objects(vec![qd1, qd2b], "/dev/null", 0, 1));
        let err_ok = xal_verify_cap_links(xal_idx_list(vec![q1, q2k], 0, None));
        let err_cok = xal_verify_cap_links(xal_idx_list(vec![q1, q2ck], 0, None));
        let err_tok = xal_verify_cap_links(xal_idx_list(vec![q1, q2c], 0, None));
        let err_sok = xal_verify_cap_links(xal_idx_list(vec![qself], 0, None));
        let err_dyn_tok = xal_verify_cap_links(xal_idx_list(vec![qd1, qd2t], 0, None));
        let err_dyn_self = xal_verify_cap_links(xal_idx_list(vec![qdsb], 0, None));
        let err_dyn_ok = xal_verify_cap_links(xal_idx_list(vec![qu1, qu2], 0, None));
        if (!(err_m == "Link error: cross-unit capability mismatch for log1")) {
            concat("Self-test failed: missing CAP_CHECKED not caught: ", (if al_truthy(&(err_m)) { err_m } else { "nil" }))
        } else if (!(err_b == "Link error: cross-unit capability mismatch for log1")) {
            concat("Self-test failed: mismatched CAP_CHECKED not caught: ", (if al_truthy(&(err_b)) { err_b } else { "nil" }))
        } else if (!(err_c == "Link error: effectful function log1 cannot escape as closure across .xao2 without !dyn")) {
            concat("Self-test failed: unaccounted cap closure escape not caught: ", (if al_truthy(&(err_c)) { err_c } else { "nil" }))
        } else if (!(err_c2 == "Link error: cross-unit capability mismatch for log1")) {
            concat("Self-test failed: cap closure escape CAP_CHECKED mismatch not caught: ", (if al_truthy(&(err_c2)) { err_c2 } else { "nil" }))
        } else if (!(err_pic == "Link error: cannot link pure dynamic closure call with escaping effectful closure")) {
            concat("Self-test failed: EFF_ESCAPE + PURE_IND_CALL not caught: ", (if al_truthy(&(err_pic)) { err_pic } else { "nil" }))
        } else if al_truthy(&(xal_st_lacks_p(err_dyn_esc, "Link error"))) {
            concat("Self-test failed: unaccounted !dyn closure escape not caught: ", (if al_truthy(&(err_dyn_esc)) { err_dyn_esc } else { "nil" }))
        } else if al_truthy(&(err_ok)) {
            concat("Self-test failed: valid CAP_CHECKED rejected: ", err_ok)
        } else if al_truthy(&(err_cok)) {
            concat("Self-test failed: valid !dyn CAP_CHECKED closure rejected: ", err_cok)
        } else if al_truthy(&(err_tok)) {
            concat("Self-test failed: valid typed-effect/spawn closure (exact CAP_CHECKED, no EFF_ESCAPE) rejected: ", err_tok)
        } else if al_truthy(&(err_sok)) {
            concat("Self-test failed: valid same-unit !dyn closure rejected: ", err_sok)
        } else if al_truthy(&(err_dyn_tok)) {
            concat("Self-test failed: valid typed-effect !dyn(256) closure rejected: ", err_dyn_tok)
        } else if al_truthy(&(err_dyn_self)) {
            concat("Self-test failed: same-unit closure without EFF_ESCAPE rejected: ", err_dyn_self)
        } else if al_truthy(&(err_dyn_ok)) {
            concat("Self-test failed: valid EFF_ESCAPE + CAP_EXPORT !dyn(256) rejected: ", err_dyn_ok)
        } else {
            None
        }
    }
}

/// Create a mode-0700 private temporary directory for linker self-tests, validating absolute TMPDIR and passing `--`.
// !caps: !exec
pub fn xal_mktemp_dir(pfx: String) -> Val {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/${1}.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\"",
            "_",
            pfx
        ],
        ""
    );
    let rc = head(ex);
    let out = head(tail(ex));
    if ((rc == 0) && (out.len() > 0)) {
        let n = out.len();
        let clean = if (al_at(out, al_wrap((n - 1))) == 10) {
            (&out[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            out
        };
        (clean, None)
    } else {
        (None, "Failed to create private temporary directory")
    }
}

/// Recursively remove a temporary directory created during builds or self-tests.
// !caps: !exec
pub fn xal_rm_temp_dir(dir: Val) -> Val {
    if (al_truthy(&(dir)) && (dir.len() > 0)) {
        let _ = sys_exec(vec!["/bin/rm", "-rf", "--", dir], "");
        None
    } else {
        None
    }
}

/// Reader parity: the dependency/signature scanner tokenizes |...|, strings and comments exactly like the compiler's reader.
/// Expected defuns come from builtin parse-lisp; the scanner must report the same (name . arity) set, keep scanning code
/// that follows tokens such as '|;| '|"| '|)|, and never leak comment/string/bar-token text into the symbol references.
/// Extract the expected public (name . arity) map from builtin parse-lisp output for reader-parity testing.
pub fn xal_rc_expected_defs(forms: Vec<Val>, acc: XalIntmap) -> XalIntmap {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (head(head(forms)).to_string() == "def") &&
        pairp(tail(head(forms))) &&
        pairp(tail(tail(head(forms))))) {
        let hdr = head(tail(head(forms)));
        let nm = (if symbolp(hdr) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr))) { head(hdr) } else { None }) });
        if al_truthy(&(nm)) {
            xal_rc_expected_defs(tail(forms), map_put(acc, nm.to_string(), head(tail(tail(head(forms)))).len()))
        } else {
            xal_rc_expected_defs(tail(forms), acc)
        }
    } else {
        xal_rc_expected_defs(tail(forms), acc)
    }
}

/// Check that two defun arity maps agree on every key in ks.
pub fn xal_rc_map_same(a: XalIntmap, b: XalIntmap, ks: XalStrlist) -> bool {
    if ks.is_none() {
        true
    } else if (!(b.contains_key(head(ks)) && (al_map_get_or(a, head(ks), -1) == al_map_get_or(b, head(ks), -2)))) {
        None
    } else {
        xal_rc_map_same(a, b, tail(ks))
    }
}

/// Assert that xal-scan-sigs extracts the exact same public defun arities as builtin parse-lisp on a sample.
pub fn xal_rc_check_text(label: String, txt: String) -> Val {
    let r = try_parse_lisp(txt);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        concat(label, ": compiler reader rejects the sample: ", al_at(r, 1))
    } else {
        let want = xal_rc_expected_defs(al_at(r, 1), HashMap::new());
        let sig = xal_scan_sigs(txt);
        let got = al_at(sig, 0);
        if ((want.len() == got.len()) && al_truthy(&(xal_rc_map_same(want, got, map_keys(want))))) {
            None
        } else {
            concat(label, ": scanner defuns ", format_sexp(map_keys(got)), " differ from the compiler reader's ", format_sexp(map_keys(want)))
        }
    }
}

/// Locate tests/reader_corpus.aln relative to the current directory or parent directory.
// !caps: !fs-ro
pub fn xal_rc_corpus_path() -> Val {
    if (!sys_stat("tests/reader_corpus.aln").is_none()) {
        "tests/reader_corpus.aln"
    } else if (!sys_stat("../tests/reader_corpus.aln").is_none()) {
        "../tests/reader_corpus.aln"
    } else {
        None
    }
}

/// Self-test checking signature-scanner parity with the compiler's reader on |...| escapes, strings, comments, and reader_corpus.aln.
// !caps: (!fs-ro !try)
pub fn xal_st_reader_parity() -> Val {
    let s1 = bytes_concat(
        vec![
            "(def f1 (x) (+ x 1) '|;| (+ x 1000))\n",
            "(def |g h| (a b) '|\"| (zz a))\n",
            "(def f3 () '|)| (def-not 1))\n",
            "(def f4 (q) (ref-after |a b| |;| q))\n",
            "(def f5 () \"(def in-str (a) a) |\" ; (def in-comment () 1) |\n",
            "  (def |f 6| () 1))\n"
        ]
    );
    let e1 = xal_rc_check_text("sample", s1);
    let sig1 = xal_scan_sigs(s1);
    let refs1 = al_at(sig1, 3);
    let e2 = (if (!(refs1.contains_key("zz") &&
        refs1.contains_key("def-not") &&
        refs1.contains_key("ref-after") &&
        refs1.contains_key("g h"))) { "sample: code after |;| |\"| |)| tokens was not scanned as code" } else { (if (refs1.contains_key("in-str") ||
        refs1.contains_key("in-comment") ||
        refs1.contains_key("|g h|")) { "sample: string/comment/bar-token text leaked into references" } else { None }) });
    let cp = xal_rc_corpus_path();
    let e3 = (if cp.is_none() { None } else { xal_rc_check_text("corpus", read_file(cp)) });
    let sb_src = "#!/usr/bin/env alien-run ; (def in-shebang () 0) \"\n(def sb-f (x) (+ x 1))\n";
    let e4 = xal_rc_check_text("shebang", sb_src);
    let sb_refs = al_at(xal_scan_sigs(sb_src), 3);
    let e5 = if (sb_refs.contains_key("in-shebang") || sb_refs.contains_key("alien-run")) {
        "shebang: shebang line text leaked into references"
    } else {
        None
    };
    let vec_src = "'#(def fake1 (x) x)\n#(def fake2 (x) x)\n(def real-v (x) (fake1 x))\n";
    let e6 = xal_rc_check_text("vec-lit-top", vec_src);
    let vt_sym = concat("a", bytes_byte(11), "b");
    let vt_src = concat("(def ", vt_sym, " ((x i64)) -> i64 (+ x 1))\n");
    let e7 = xal_rc_check_text("vt-sym", vt_src);
    let gen_src = "(def (gfn a) ((x a) (v (!vec a))) -> (!vec a) !io (print x) v)\n(def- (gpriv a) ((x a)) -> a x)\n";
    let e8 = xal_rc_check_text("generic-def", gen_src);
    let gsig = xal_scan_sigs(gen_src);
    let e9 = (if (!(al_map_get_or(al_at(gsig, 8), "gfn", 0) == 2)) { "generic-def: (!vec a) uniqueness mask missing" } else { (if (!(al_map_get_or(al_at(gsig, 9), "gfn", 0) == 1)) { "generic-def: !io capability mask missing" } else { (if (!(xal_dup_defs_for_src(gen_src) == vec![cons("gfn", true), cons("gpriv", None)])) { "generic-def: xal-dup-defs-for-src missed generic headers" } else { None }) }) });
    if al_truthy(&(e1)) {
        e1
    } else {
        if al_truthy(&(e2)) {
            e2
        } else {
            if al_truthy(&(e3)) {
                e3
            } else {
                if al_truthy(&(e4)) {
                    e4
                } else {
                    if al_truthy(&(e5)) {
                        e5
                    } else {
                        if al_truthy(&(e6)) {
                            e6
                        } else {
                            (if al_truthy(&(e7)) { e7 } else { (if al_truthy(&(e8)) { e8 } else { e9 }) })
                        }
                    }
                }
            }
        }
    }
}

/// Execute the full XAO1/XAO7/ELF64 linker self-test, linking and running a synthetic x86-64 binary expecting exit code 42.
// !caps: (!fs !exec !actors !try)
pub fn xal_run_self_test() -> Val {
    xal_let_chain(
        None,
        fail_if(xal_run_self_test_sigs())(
            fail_if(xal_st_uniq_link_checks()),
            fail_if(xal_st_cap_link_checks()),
            fail_if(xal_st_t18c_borrow_checks()),
            fail_if(xal_run_self_test_t21()),
            fail_if(xal_run_self_test_t21a()),
            rt_text(xal_bytes_of(vec![232, 0, 0, 0, 0, 232, 0, 0, 0, 0, 72, 137, 199, 184, 60, 0, 0, 0, 15, 5])),
            rt_cdata(bytes_concat(vec![bytes_u64(10), bytes_u64(0)])),
            mock_rt(
                xal_build_obj(
                    "_runtime",
                    None,
                    true,
                    rt_text,
                    vec![cons("_start", 0)],
                    vec![cons(1, "xa_init_program"), cons(6, "obj2_get_exit_code")],
                    "",
                    None,
                    "",
                    None,
                    rt_cdata,
                    vec![cons("rt_magic", 0), cons("rt_ptr_to_obj2", 8)],
                    vec![cons(8, "obj2_cval")],
                    None
                )
            ),
            mock_obj2(xal_self_test_build_obj2()),
            wire_rt(xal_serialize_xao1(mock_rt)),
            wire_obj2(xal_serialize_xao1(mock_obj2)),
            fail_when(
                (string_find(wire_rt, "MDATA_", 0) >= 0),
                "Self-test failed: empty MDATA should be omitted in XAO1"
            ),
            fail_when(
                (
                    (string_find(wire_obj2, "MDATA_LEN 8\n", 0) < 0) ||
                    (string_find(wire_obj2, "MDATA_DEF xm_mut_accum 0\n", 0) < 0)
                ),
                "Self-test failed: MDATA directives missing from XAO1"
            ),
            {
                let (p_rt, e1) = xal_parse_xao1(wire_rt);
                None
            },
            fail_when(e1, concat("Self-test XAO1 parse rt: ", e1)),
            {
                let (p_obj2, e2) = xal_parse_xao1(wire_obj2);
                None
            },
            fail_when(e2, concat("Self-test XAO1 parse obj2: ", e2)),
            fail_when(
                (if (!(al_truthy(&(al_at(p_rt, 2))))) { true } else { al_at(p_obj2, 2) }),
                "Self-test failed: runtime detection mismatch"
            ),
            {
                let (q_rt, e3) = xal_decode_xao2(xal_encode_xao2(p_rt));
                None
            },
            fail_when(e3, concat("Self-test XAO2 rt: ", e3)),
            {
                let (q_obj2, e4) = xal_decode_xao2(xal_encode_xao2(p_obj2));
                None
            },
            fail_when(e4, concat("Self-test XAO2 obj2: ", e4)),
            bind_ok(td(td_err), xal_mktemp_dir("xa_xao_selftest")),
            elf_path(xal_path_join(td, "selftest_elf")),
            {
                let (stats, lerr) = xal_link_xao_objects(vec![q_rt, q_obj2], elf_path, 180224, 2);
                None
            }
        ),
        if al_truthy(&(lerr)) {
            {
                xal_rm_temp_dir(td);
                (None, concat("Self-test link: ", lerr))
            }
        } else {
            {
                let st = sys_stat(elf_path);
                let is_exec = (if al_truthy(&(st)) { (!((nth(2, st) & 64) == 0)) } else { None });
                let exres = sys_exec(vec![elf_path], "");
                let rc = head(exres);
                xal_rm_temp_dir(td);
                if (!al_truthy(&(is_exec))) {
                    (None, "Self-test failed: output ELF64 not executable")
                } else if (!(rc == 42)) {
                    (None, concat("Self-test ELF64 exited with ", rc.to_string(), ", expected 42"))
                } else {
                    (stats, None)
                }
            }
        }
    )
}

/// Packs symbol names as an XAO2 global definition table (`[u32 off, u32 slen, sym]*`, every offset 0).
pub fn xal_st_defs_bin(syms: XalStrlist, acc: XalStrlist) -> String {
    if syms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_st_defs_bin(tail(syms), cons(head(syms), cons(bytes_u32(head(syms).len()), cons(bytes_u32(0), acc))))
    }
}

/// A minimal user XaoObject for `xal-check-dup-syms`: global text defs and CAP_EXPORT masks.
pub fn xal_st_dup_obj(obj_id: String, syms: XalStrlist, cexp: XalIntmap) -> Vec<Val> {
    vec![
        obj_id,
        None,
        None,
        "",
        "",
        "",
        "",
        xal_st_defs_bin(syms, None),
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        xal_pack_u64_map(cexp),
        "",
        None,
        None
    ]
}

/// Wave-T14 linker checks: `__xa_tgen_meta` validation (a well-formed record and the retry marker accepted; a header
/// naming another function, an unconstrained header, a forged link list crossing modules, a private top-level link,
/// an out-of-range capability mask, a stub of the wrong arity or with `&rest`, a reserved `__xat_` name and a dotted
/// entry rejected) and template-instance COMDAT folding (two units defining one `__xat_` instance with equal exports
/// fold, unequal exports or a duplicate ordinary symbol fail the link).
pub fn xal_run_self_test_t14_tgen() -> Option<String> {
    let def_ok = "(defun (m/sort (a m/ord)) ((xs (list a))) -> (list a) (m/count xs 0))";
    let stub_ok = "(defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil)";
    let link_ok = concat("((\"m/count\" 2 0 0 nil ", stub_ok, "))");
    let rec_ok = concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ", link_ok, " (\"length\"))");
    let rec_caps = concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 1152921504606846975 1 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 !io nil))) ())");
    let none_ok = "(__xa_tgen_none \"m/sort\" \"it calls m/x\")";
    let bad = vec![
        concat("(__xa_tgen_meta \"m/other\" t ", def_ok, " ", link_ok, " ())"),
        concat("(__xa_tgen_meta \"m/sort\" t (defun (m/sort a) ((xs (list a))) -> (list a) xs) ", link_ok, " ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"q/count\" 2 0 0 nil (defun (q/count a) ((xs (list a)) (n i64)) nil))) ())"),
        concat("(__xa_tgen_meta \"sort\" t (defun (sort (a ord)) ((xs (list a))) (cnt xs)) ((\"cnt\" 1 0 0 nil (defun cnt (xs) nil))) ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 0 4096 nil ", stub_ok, ")) ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 3 0 0 nil ", stub_ok, ")) ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 1 0 0 nil (defun m/count (&rest xs) nil))) ())"),
        concat("(__xa_tgen_meta \"m/s__xat_i64\" t (defun (m/s__xat_i64 (a m/ord)) ((x a)) x) nil ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 0 0 nil . ", stub_ok, ")) ())"),
        concat("(__xa_tgen_meta \"m/sort\" maybe ", def_ok, " ", link_ok, " ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ", link_ok, ")"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ", link_ok, " (5))"),
        concat("(__xa_tgen_meta \"m/sort\" t (defun (m/sort (a m/ord)) ((xs (list a))) -> i64) ", link_ok, " ())"),
        concat("(__XA_TGEN_META \"m/sort\" t ", def_ok, " ", link_ok, " ())"),
        concat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 0 0 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil 7))) ())"),
        "(__xa_tgen_none \"m/sort\" \"\")",
        "(__XA_TGEN_RETRY)"
    ];
    let inst = "xfn:m/sort__xat_i64";
    let gid = map_put(map_put(HashMap::new(), "m/sort__xat_i64", 1), "__xat_gid:m/sort__xat_i64", 77);
    let o1 = xal_st_dup_obj("o11111111_", vec![inst, "xfn:m/a"], gid);
    let o2 = xal_st_dup_obj("o22222222_", vec![inst, "xfn:m/b"], gid);
    let o3 = xal_st_dup_obj("o33333333_", vec![inst], HashMap::new());
    let o4 = xal_st_dup_obj("o44444444_", vec!["xfn:m/a"], HashMap::new());
    let o5 = xal_st_dup_obj("o55555555_", vec![inst], map_put(gid, "__xat_gid:m/sort__xat_i64", 78));
    let o6 = xal_st_dup_obj("o66666666_", vec![inst], map_put(HashMap::new(), "m/sort__xat_i64", 1));
    let clo = "xclo:m/sort__xat_str";
    let o7 = xal_st_dup_obj("o77777777_", vec![clo], map_put(HashMap::new(), "__xat_gid:m/sort__xat_str", 5));
    let o8 = xal_st_dup_obj("o88888888_", vec![clo], map_put(HashMap::new(), "__xat_gid:m/sort__xat_str", 6));
    if (!(al_truthy(&(xal_xif_valid_meta_p(rec_ok))) &&
        al_truthy(&(xal_xif_valid_meta_p(rec_caps))) &&
        al_truthy(&(xal_xif_valid_meta_p(none_ok))) &&
        al_truthy(&(xal_xif_valid_meta_p("(__xa_tgen_retry)"))))) {
        "Self-test failed: XIF1 rejected a well-formed __xa_tgen_meta / __xa_tgen_none record or the retry marker"
    } else if al_truthy(&(xal_st_any_valid_meta_p(bad))) {
        "Self-test failed: XIF1 accepted a malformed or forged Wave-T14 record"
    } else if al_truthy(&(xal_xif_valid_meta_p("(__xa_tgen_retry 1)"))) {
        "Self-test failed: XIF1 accepted a malformed __xa_tgen_retry marker"
    } else if (!((xal_check_dup_syms(vec![cons(0, o1), cons(1, o2)])).is_none())) {
        "Self-test failed: equal template instances in two units were not folded"
    } else if (!(al_truthy(&(xal_st_has_p(xal_check_dup_syms(vec![cons(0, o1), cons(1, o3)]), "different capability"))))) {
        "Self-test failed: template instances with different exports were folded"
    } else if (!(al_truthy(&(xal_st_has_p(xal_check_dup_syms(vec![cons(0, o1), cons(1, o4)]), "is defined by both units"))))) {
        "Self-test failed: an ordinary symbol defined by two units was accepted"
    } else if (!(al_truthy(&(xal_st_has_p(xal_check_dup_syms(vec![cons(0, o1), cons(1, o5)]), "differs between"))))) {
        "Self-test failed: generated instances with different body identities were folded (t15c_comdat_assoc_mismatch_rej)"
    } else if (!(al_truthy(&(xal_st_has_p(xal_check_dup_syms(vec![cons(0, o1), cons(1, o6)]), "differs between"))))) {
        "Self-test failed: a generated instance without a body identity was folded"
    } else if (!(al_truthy(&(xal_st_has_p(xal_check_dup_syms(vec![cons(0, o7), cons(1, o8)]), "differs between"))))) {
        "Self-test failed: generated closures with different body identities were folded (t15c_comdat_closure_mismatch_rej)"
    } else if (!(al_truthy(&(xal_comdat_sym_p(inst))) &&
        al_truthy(&(xal_comdat_sym_p("xclo:m/sort__xat_str"))) &&
        (!al_truthy(&(xal_comdat_sym_p("xfn:m/sort")))) &&
        (!al_truthy(&(xal_comdat_sym_p("xa_top_x__xat_i64")))))) {
        "Self-test failed: COMDAT symbol classification"
    } else if (!((xal_stub_cap_mask(head(parse_lisp("(defun f (x) -> i64 (!io !fs-ro) nil)"))) == 3) &&
        (xal_stub_cap_mask(head(parse_lisp("(defun __xat_impl_a_b_c (x) -> i64 nil)"))) == 0))) {
        "Self-test failed: S-stub capability mask"
    } else {
        None
    }
}

/// True when some metadata text of a list passes `xal-xif-valid-meta-p`.
pub fn xal_st_any_valid_meta_p(ms: XalStrlist) -> bool {
    if ms.is_none() {
        None
    } else if al_truthy(&(xal_xif_valid_meta_p(head(ms)))) {
        true
    } else {
        xal_st_any_valid_meta_p(tail(ms))
    }
}

/// True when `s` is a string containing `needle`.
pub fn xal_st_has_p(s: Val, needle: String) -> bool {
    (stringp(s) && (string_find(s, needle, 0) >= 0))
}

/// The Wave-T14 library unit of the cross-unit checks: module `t14lib` with a trait, two impls, a public constrained
/// generic whose closure holds private templates (`sort-loop`, `insert-ord`) and private linked functions (the
/// unconstrained generic `count-up`, the effectful `say`), and a public non-template helper.
pub fn xal_st_t14_lib() -> String {
    concat("(module t14lib (export Ord cmp sort-ord show-max describe)\n", "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n", "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (cond ((< (len x) (len y)) -1) ((> (len x) (len y)) 1) (t 0))))\n", "  (def- (insert-ord (a Ord)) ((x a) (ys (list a))) -> (list a)\n", "    (cond ((null ys) (list x)) ((<= (cmp x (car ys)) 0) (cons x ys)) (t (cons (car ys) (insert-ord x (cdr ys))))))\n", "  (def- (count-up a) ((xs (list a)) (n i64)) -> i64 (if (null xs) n (count-up (cdr xs) (+ n 1))))\n", "  (def- (sort-loop (a Ord)) ((xs (list a)) (acc (list a))) -> (list a)\n", "    (if (null xs) acc (sort-loop (cdr xs) (insert-ord (car xs) acc))))\n", "  (def (sort-ord (a Ord)) ((xs (list a))) -> (list a) (if (< (count-up xs 0) 2) xs (sort-loop xs nil)))\n", "  (def- (say a) ((x a)) -> a !io (progn (if nil (print x) nil) x))\n", "  (def (show-max (a Ord)) ((x a) (y a)) -> a !io (say (if (>= (cmp x y) 0) x y)))\n", "  (def describe ((n i64)) -> str (cat \"n=\" (str n))))\n")
}

/// Wave-T14 across real units on `targets`: three units instantiate one library's constrained generic (two of them at
/// the same `i64` specializations, the effectful `show-max` included, folded at link, and one at a struct its own impl
/// declares), and every soundness
/// guard fails closed: a caller naming a private template or private linked function, redefining a linked name,
/// instantiating without an impl, calling an effectful instance from a pure function, or a unit redefining a
/// sibling module's public symbol.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_xif_t14_cross_unit(comp: String, qemu: String) -> Val {
    let lib = xal_st_t14_lib();
    let tgts = vec!["x86_64-linux", "aarch64-linux"];
    let imp = "(import t14lib :as a)\n";
    al_or(
        xal_st_xif_build_on(
            comp,
            "t14 cross-unit constrained generic (3 callers, folded i64 instance, caller-local impl)",
            vec![
                lib,
                concat(imp, "(def main () -> list !io (list (a/sort-ord (list 3 1 2)) (c-run) (d-run) (a/show-max 4 9)))\n"),
                concat(imp, "(def c-run () -> list !io (list (a/sort-ord (list 9 4)) (a/sort-ord (list \"bb\" \"a\")) (a/describe 7) (a/show-max 2 5)))\n"),
                concat(imp, "(struct MyRec (k i64) (tag str))\n", "(impl (a/Ord MyRec) (def cmp ((x MyRec) (y MyRec)) -> i64 (- (MyRec-k x) (MyRec-k y))))\n", "(def- tags ((rs (list MyRec)) (acc (list str))) -> (list str)\n", "  (if (null rs) (reverse acc) (tags (cdr rs) (cons (MyRec-tag (car rs)) acc))))\n", "(def d-run () -> (list str) (tags (a/sort-ord (list (make-MyRec 3 \"c\") (make-MyRec 1 \"a\") (make-MyRec 2 \"b\"))) nil))\n")
            ],
            "((1 2 3) ((4 9) (\"a\" \"bb\") \"n=7\" 5) (\"a\" \"b\" \"c\") 9)",
            None,
            tgts,
            qemu
        ),
        || al_or(
            xal_st_xif_build(
                comp,
                "t14 private template named by a caller",
                vec![lib, "(def main () -> list (t14lib/insert-ord 1 (t14lib/sort-ord (list 2))))\n"],
                "is private to the separately compiled unit",
                true
            ),
            || al_or(
                xal_st_xif_build(
                    comp,
                    "t14 private linked function named by a caller",
                    vec![
                        lib,
                        "(def main () -> i64 (+ (t14lib/count-up (list 1) 0) (len (t14lib/sort-ord (list 2 1)))))\n"
                    ],
                    "is private to the separately compiled unit",
                    true
                ),
                || al_or(
                    xal_st_xif_build(
                        comp,
                        "t14 caller redefining a linked name",
                        vec![lib, "(defun t14lib/count-up (xs n) 99)\n(def main () -> list (t14lib/sort-ord (list 2 1)))\n"],
                        "which a constrained generic of a separately compiled unit calls",
                        true
                    ),
                    || al_or(
                        xal_st_xif_build(
                            comp,
                            "t14 instantiation without an impl",
                            vec![lib, concat(imp, "(def main () -> list (a/sort-ord (list (quote x) (quote y))))\n")],
                            "does not implement trait",
                            true
                        ),
                        || al_or(
                            xal_st_xif_build(
                                comp,
                                "t14 effectful instance in a pure caller",
                                vec![lib, concat(imp, "(def main () -> i64 (a/show-max 3 8))\n")],
                                "requires !io",
                                true
                            ),
                            || xal_st_xif_build(
                                comp,
                                "t14 unit redefining a sibling module's public symbol",
                                vec![
                                    lib,
                                    "(def t14lib/describe ((n i64)) -> str \"forged\")\n(def main () -> str (t14lib/describe 1))\n"
                                ],
                                "is defined by both units",
                                true
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Build a minimal synthetic ELF64 with RW `PT_LOAD`, `.shstrtab`, and optional `.bss` `Elf64_Shdr` for self-testing.
// local
fn xal_st_synth_dbg_elf(with_bss: bool, ei_class: i64, ei_data: i64, bss_addr: i64) -> String {
    let shnum = (if al_truthy(&(with_bss)) { 3 } else { 2 });
    let shstrndx = (if al_truthy(&(with_bss)) { 2 } else { 1 });
    let ehdr = bytes_concat(
        vec![
            bytes_byte(127),
            "ELF",
            bytes_byte(ei_class),
            bytes_byte(ei_data),
            xal_zeros(34),
            bytes_u64(192),
            xal_zeros(10),
            bytes_byte(64),
            bytes_byte(0),
            bytes_byte(shnum),
            bytes_byte(0),
            bytes_byte(shstrndx),
            bytes_byte(0)
        ]
    );
    let ph_rx = xal_zeros(56);
    let ph_rw = bytes_concat(
        vec![
            bytes_u32(1),
            bytes_u32(6),
            bytes_u64(0),
            bytes_u64(4194304),
            bytes_u64(4194304),
            bytes_u64(4096),
            bytes_u64(184320),
            bytes_u64(4096)
        ]
    );
    let shstr = bytes_concat(vec![bytes_byte(0), ".bss", bytes_byte(0), ".shstrtab", bytes_byte(0)]);
    let sh_null = xal_zeros(64);
    let sh_bss = bytes_concat(
        vec![
            bytes_u32(1),
            bytes_u32(8),
            bytes_u64(3),
            bytes_u64(bss_addr),
            bytes_u64(4096),
            bytes_u64(180224),
            xal_zeros(24)
        ]
    );
    let sh_str = bytes_concat(
        vec![
            bytes_u32(6),
            bytes_u32(3),
            bytes_u64(0),
            bytes_u64(0),
            bytes_u64(176),
            bytes_u64(16),
            xal_zeros(24)
        ]
    );
    if al_truthy(&(with_bss)) {
        bytes_concat(vec![ehdr, ph_rx, ph_rw, shstr, sh_null, sh_bss, sh_str])
    } else {
        bytes_concat(vec![ehdr, ph_rx, ph_rw, shstr, sh_null, sh_str])
    }
}

/// Rewrite `p_vaddr`, `p_memsz`, `.bss` `sh_addr`, and `.bss` `sh_size` in a synthetic ELF64 fixture.
// local
fn xal_st_patch_elf_ranges(bs: String, pv: i64, pm: i64, sa: i64, ss: i64) -> String {
    bytes_concat(
        vec![
            (&bs[0..136] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            bytes_u64(pv),
            (&bs[144..160] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            bytes_u64(pm),
            (&bs[168..272] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            bytes_u64(sa),
            (&bs[280..288] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            bytes_u64(ss),
            (&bs[296..bs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        ]
    )
}

/// Verify `-g` / `--debug-prefix-map` CLI parity across all 6 targets, non-Linux `--acr` rejection, and ELF64 `.bss` shdr sync.
// !caps: !try
pub fn xal_st_dbg_parity() -> Option<String> {
    let ok_mac = xal_err_of(
        xal_parse_cli(
            vec![
                "--target",
                "aarch64-apple-darwin",
                "-g",
                "--debug-prefix-map",
                "/a=/b",
                "--debug-prefix-map",
                "/c=/d"
            ],
            xal_default_cli_opts()
        )
    );
    let ok_ios = xal_err_of(
        xal_parse_cli(
            vec!["--target", "aarch64-apple-ios", "-g", "--debug-prefix-map", "/a=/b"],
            xal_default_cli_opts()
        )
    );
    let ok_sim = xal_err_of(xal_parse_cli(vec!["--target", "aarch64-apple-ios-sim", "-g"], xal_default_cli_opts()));
    let ok_win = xal_err_of(
        xal_parse_cli(
            vec!["--target", "x86_64-pc-windows-msvc", "-g", "--debug-prefix-map", "/x=/y"],
            xal_default_cli_opts()
        )
    );
    let ok_acr_lin = xal_err_of(xal_parse_cli(vec!["--target", "x86_64-linux", "--acr", "-g"], xal_default_cli_opts()));
    let ok_acr_a64 = xal_err_of(xal_parse_cli(vec!["--target", "aarch64-linux", "--acr-coop", "-g"], xal_default_cli_opts()));
    let bad_map = xal_err_of(
        xal_parse_cli(
            vec!["--target", "aarch64-apple-darwin", "--debug-prefix-map", "/a=/b"],
            xal_default_cli_opts()
        )
    );
    let bad_acr_mac = xal_err_of(xal_parse_cli(vec!["--target", "aarch64-apple-darwin", "--acr-coop", "-g"], xal_default_cli_opts()));
    let bad_acr_ios = xal_err_of(xal_parse_cli(vec!["--target", "aarch64-apple-ios", "--acr", "-g"], xal_default_cli_opts()));
    let bad_acr_win = xal_err_of(xal_parse_cli(vec!["--target", "x86_64-pc-windows-msvc", "--acr", "-g"], xal_default_cli_opts()));
    let mopts = {
        let (o, _e) = xal_parse_cli(
        vec![
            "--target",
            "aarch64-apple-darwin",
            "-g",
            "--debug-prefix-map",
            "/a=/b",
            "--debug-prefix-map",
            "/c=/d"
        ],
        xal_default_cli_opts()
    );
        o
    };
    let dflags = if al_truthy(&(mopts)) {
        xal_dbg_obj_cli_flags(al_at(mopts, 9), "/wd", vec!["/wd/main.aln", "/wd/lib.aln"])
    } else {
        None
    };
    let elf0 = xal_st_synth_dbg_elf(true, 2, 1, 4198400);
    let elf_same = xal_dbg_patch_elf_bss_size(elf0, 180224);
    let elf_big = xal_dbg_patch_elf_bss_size(elf0, 524288);
    let elf_nobss = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(None, 2, 1, 4198400), 524288);
    let elf_cls32 = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(true, 1, 1, 4198400), 524288);
    let elf_be = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(true, 2, 2, 4198400), 524288);
    let elf_drift = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(true, 2, 1, 4198408), 524288);
    if (al_truthy(&(ok_mac)) ||
        al_truthy(&(ok_ios)) ||
        al_truthy(&(ok_sim)) ||
        al_truthy(&(ok_win)) ||
        al_truthy(&(ok_acr_lin)) ||
        al_truthy(&(ok_acr_a64))) {
        concat("dbg-parity self-test: valid -g target rejected: ", (if al_truthy(&(ok_mac)) {
            ok_mac
        } else {
            if al_truthy(&(ok_ios)) {
                ok_ios
            } else {
                if al_truthy(&(ok_sim)) {
                    ok_sim
                } else {
                    if al_truthy(&(ok_win)) {
                        ok_win
                    } else {
                        (if al_truthy(&(ok_acr_lin)) { ok_acr_lin } else { ok_acr_a64 })
                    }
                }
            }
        }).to_string())
    } else if bad_map.is_none() {
        "dbg-parity self-test: --debug-prefix-map without -g was not rejected"
    } else if (bad_acr_mac.is_none() || bad_acr_ios.is_none() || bad_acr_win.is_none()) {
        "dbg-parity self-test: non-Linux --acr/--acr-coop was not rejected"
    } else if (!(dflags == vec![
        "--debug-comp-dir",
        "/wd",
        "--debug-src",
        "/wd/main.aln",
        "--debug-src",
        "/wd/lib.aln",
        "--debug-map",
        "/a=/b",
        "--debug-map",
        "/c=/d"
    ])) {
        concat("dbg-parity self-test: unexpected obj CLI debug flags: ", dflags.to_string())
    } else if (!(elf_same == elf0)) {
        "dbg-parity self-test: --bss-size 180224 mutated ELF bytes"
    } else if (elf_big.is_none() ||
        (!(elf_big.len() == elf0.len())) ||
        (!(xal_elf_u64le(elf_big, 160) == 528384)) ||
        (!(xal_elf_u64le(elf_big, 288) == 524288)) ||
        (!((&elf_big[0..160] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&elf0[0..160] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) ||
        (!((&elf_big[168..288] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&elf0[168..288] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) ||
        (!((&elf_big[296..elf_big.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&elf0[296..elf0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))) {
        "dbg-parity self-test: ELF64 PT_LOAD/.bss sh_size patch mismatch"
    } else if ((!elf_nobss.is_none()) ||
        (!elf_cls32.is_none()) ||
        (!elf_be.is_none()) ||
        (!elf_drift.is_none())) {
        "dbg-parity self-test: invalid ELF64 header or misaligned .bss did not fail closed"
    } else if (!(xal_elf_u64le(concat(bytes_u32(0), bytes_u32(268435456)), 0) == -1)) {
        "dbg-parity self-test: xal-elf-u64le did not reject >= 2^60 value"
    } else if (!((xal_dbg_patch_elf_bss_size(
        xal_st_patch_elf_ranges(elf0, 0, 1152921504606846875, 0, 1152921504606846875),
        524288
    )).is_none())) {
        "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject p_memsz+delta 61-bit wrap"
    } else if (!((xal_dbg_patch_elf_bss_size(
        xal_st_patch_elf_ranges(elf0, 576460752303423488, 576460752303423488, 576460752303423488, 576460752303423488),
        524288
    )).is_none())) {
        "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject vaddr+memsz 61-bit wrap"
    } else if (!((xa_xao_ae_evex(xal_bytes_of(vec![98, 13, 125, 72, 111, 192]), 0, 0, 6)).is_none())) {
        "dbg-parity self-test: xa-xao-ae-evex accepted reserved P0[3:2] bits"
    } else if (!((xa_xao_ae_evex(xal_bytes_of(vec![98, 1, 121, 72, 111, 192]), 0, 0, 6)).is_none())) {
        "dbg-parity self-test: xa-xao-ae-evex accepted reserved P1[2]==0 bit"
    } else if al_truthy(&(al_at(xa_xao_ae_def_offs(concat(bytes_u32(0), bytes_u32(99), "abc"), 0, None), 0))) {
        "dbg-parity self-test: xa-xao-ae-def-offs did not fail closed on truncated slen"
    } else if al_truthy(&({
        let wdef = concat(bytes_u32(0), bytes_u32(10), "__air_w_f1");
        let rdup = xa_xao_abi_entry_owners_bin(concat(wdef, wdef), 0, al_wrap((2 * wdef.len())), 0, HashMap::new());
        (al_at(rdup, 1)).is_none()
    })) {
        "dbg-parity self-test: duplicate __air_w_* within one object was not rejected"
    } else if al_truthy(&({
        let obj = xal_build_obj(
            "o_trunc_",
            None,
            None,
            xal_bytes_of(vec![195]),
            None,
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
        let bad_obj = map_put(obj, 7, concat(bytes_u32(0), bytes_u32(99), "ab"));
        let bad_raw = xal_encode_xao2(bad_obj);
        let (dec, _err) = xal_decode_xao2_safe(bad_raw);
        (!dec.is_none())
    })) {
        "dbg-parity self-test: truncated XAO2 text_defs was not rejected at decode"
    } else if al_truthy(&({
        let z16 = xal_bytes_of(vec![0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]);
        let o0 = xal_build_obj(
            "o_xclo_",
            None,
            None,
            xal_bytes_of(vec![195]),
            None,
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
        let o16 = xal_build_obj(
            "o_xclo16_",
            None,
            None,
            xal_bytes_of(vec![195]),
            None,
            None,
            "",
            None,
            "",
            None,
            z16,
            None,
            None,
            None
        );
        let b_empty = xal_encode_xao2(map_put(o0, 15, concat(bytes_u32(0), bytes_u32(6), "xclo:f")));
        let b_part = xal_encode_xao2(map_put(o16, 15, concat(bytes_u32(8), bytes_u32(6), "xclo:f")));
        let b_max = xal_encode_xao2(map_put(o16, 15, concat(bytes_u32(4294967295), bytes_u32(6), "xclo:f")));
        let b_ok = xal_encode_xao2(map_put(o16, 15, concat(bytes_u32(0), bytes_u32(6), "xclo:f")));
        al_or(
            {
                let (d1, _e1) = xal_decode_xao2_safe(b_empty);
                (!d1.is_none())
            },
            || al_or(
                {
                    let (d2, _e2) = xal_decode_xao2_safe(b_part);
                    (!d2.is_none())
                },
                || al_or(
                    {
                        let (d3, _e3) = xal_decode_xao2_safe(b_max);
                        (!d3.is_none())
                    },
                    || {
                        let (d4, _e4) = xal_decode_xao2_safe(b_ok);
                        d4.is_none()
                    }
                )
            )
        )
    })) {
        "dbg-parity self-test: XAO2 xclo_defs .cdata offset bounds check failed"
    } else if (al_truthy(&(xa_xao_ae_worker_kind_ok_p(
            "raw-f64-v2",
            "x86_64-pc-windows-msvc",
            vec![sym("f64"), sym("f64")],
            vec![sym("f64")]
        ))) ||
        al_truthy(&(xa_xao_ae_worker_kind_ok_p(
            "raw-mv",
            "x86_64-linux",
            vec![sym("i64")],
            vec![sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")]
        ))) ||
        al_truthy(&(xa_xao_ae_worker_kind_ok_p(
            "raw-mv",
            "x86_64-pc-windows-msvc",
            vec![sym("f64")],
            vec![sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64")]
        ))) ||
        (!(al_truthy(&(xa_xao_ae_worker_kind_ok_p(
            "raw-mv",
            "aarch64-linux",
            vec![sym("i64")],
            vec![sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")]
        ))))) ||
        (!(al_truthy(&(xa_xao_ae_worker_kind_ok_p(
            "raw-f64-v2",
            "x86_64-linux",
            vec![sym("f64"), sym("f64")],
            vec![sym("f64")]
        )))))) {
        "dbg-parity self-test: XIF1 target-aware raw-f64-v2/raw-mv worker-kind check failed"
    } else {
        None
    }
}

/// Verify cgroup v1/v2 CPU + memory auto-worker parsing, 61-bit overflow safety, period-0 guard, and path sanitization.
// !caps: (!fs-ro !try)
pub fn xal_st_cgroup_workers() -> Option<String> {
    let huge = "99999999999999999999999999999999999999999999999999";
    let cg1 = "4:cpuset:/cs\n5:cpu,cpuacct:/dock/c1\n6:memory:/dock/m1/\r\n";
    let dw = xal_default_workers();
    if ((!(xal_parse_cg_mem_bytes("805306368\n") == 805306368)) ||
        (!(xal_parse_cg_mem_bytes("max\n") == -1)) ||
        (!(xal_parse_cg_mem_bytes("2305843009213693952\n") == -2)) ||
        (!(xal_parse_cg_mem_bytes("2305843009213698048\n") == -2)) ||
        (!(xal_parse_cg_mem_bytes("9223372036854771712\n") == -2)) ||
        (!(xal_parse_cg_mem_bytes(concat(huge, "\n")) == -2)) ||
        (!(xal_parse_cg_mem_bytes("0abc") == -1)) ||
        (!(xal_parse_cg_mem_bytes("123 456") == -1)) ||
        (!(xal_parse_cg_mem_bytes("  \n") == -1))) {
        "cgroup-workers self-test: xal-parse-cg-mem-bytes overflow or malformed-input check failed"
    } else if ((!(xal_parse_cg2_cpu_max("max 100000\n") == -1)) ||
        (!(xal_parse_cg2_cpu_max("0 100000\n") == 1)) ||
        (!(xal_parse_cg2_cpu_max("50000 100000\n") == 1)) ||
        (!(xal_parse_cg2_cpu_max("200000 100000\n") == 2)) ||
        (!(xal_parse_cg2_cpu_max("250000 100000\n") == 2)) ||
        (!(xal_parse_cg2_cpu_max("100000 0\n") == -1)) ||
        (!(xal_parse_cg2_cpu_max(concat(huge, " 100000\n")) == -1)) ||
        (!(xal_parse_cg2_cpu_max(concat("100000 ", huge, "\n")) == -1)) ||
        (!(xal_parse_cg2_cpu_max("100000\n") == -1)) ||
        (!(xal_parse_cg2_cpu_max("100000 100000 extra\n") == -1)) ||
        (!(xal_parse_cg2_cpu_max("  \n") == -1))) {
        "cgroup-workers self-test: xal-parse-cg2-cpu-max edge-case check failed"
    } else if ((!(xal_parse_cg1_cpu_quota("-1\n", "100000\n") == -1)) ||
        (!(xal_parse_cg1_cpu_quota("0\n", "100000\n") == 1)) ||
        (!(xal_parse_cg1_cpu_quota("50000\n", "100000\n") == 1)) ||
        (!(xal_parse_cg1_cpu_quota("300000\n", "100000\n") == 3)) ||
        (!(xal_parse_cg1_cpu_quota("100000\n", "0\n") == -1)) ||
        (!(xal_parse_cg1_cpu_quota(concat(huge, "\n"), "100000\n") == -1)) ||
        (!(xal_parse_cg1_cpu_quota("", "100000\n") == -1)) ||
        (!(xal_parse_cg1_cpu_quota("100000\n", "") == -1))) {
        "cgroup-workers self-test: xal-parse-cg1-cpu-quota edge-case check failed"
    } else if ((!(xal_cg_sanitize_path("/") == "")) ||
        (!(xal_cg_sanitize_path("/a/b/\r") == "/a/b")) ||
        (!xal_cg_sanitize_path("/a/../b").is_none()) ||
        (!xal_cg_sanitize_path("rel/path").is_none()) ||
        (!(xal_cg_find_v2_path("0::/user.slice/x\n") == "/user.slice/x")) ||
        (!(xal_cg_find_v1_path(cg1, "cpu") == "/dock/c1")) ||
        (!(xal_cg_find_v1_path(cg1, "memory") == "/dock/m1"))) {
        "cgroup-workers self-test: cgroup path extraction or sanitization failed"
    } else if ((!(xal_compute_default_workers(166, 158000000, -1, -1) == 12)) ||
        (!(xal_compute_default_workers(166, 158000000, 786432, -1) == 4)) ||
        (!(xal_compute_default_workers(166, 158000000, -1, 1) == 1)) ||
        (!(xal_compute_default_workers(166, 158000000, -1, 2) == 2)) ||
        (!(xal_compute_default_workers(0, 158000000, -1, 1) == 1)) ||
        (!(xal_compute_default_workers(166, -2, -1, -1) == 12)) ||
        (!(xal_compute_default_workers(2, 158000000, -1, 8) == 2)) ||
        (dw < 1) ||
        (dw > 12)) {
        "cgroup-workers self-test: xal-compute-default-workers or live xal-default-workers failed"
    } else {
        None
    }
}

/// Verify parallel compile jobs always report the lowest-index failing unit even when LPT dispatches larger later units first.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_st_comp_err_order() -> Option<String> {
    let mk_job = (|idx: i64, nm: String, sz: i64| {
        vec![
            sym("user"),
            "",
            concat("/nonexistent/xal_st_", nm),
            concat("o", idx.to_string(), "_"),
            vec![nm, "", "/tmp", idx, "0000000000000000", nm, "x86_64-linux", ""],
            "/tmp/xal_st_unused.xao2",
            sz,
            ""
        ]
    });
    let jobs = vec![
        mk_job(0, "u0.aln", 10),
        mk_job(1, "u1.aln", 50),
        mk_job(2, "u2.aln", 200),
        mk_job(3, "u3.aln", 500)
    ];
    let tagged = xal_tag_comp_jobs(jobs, 0, None);
    let pick = xal_comp_take_earliest(reverse(tagged), 3, None, None);
    let p0 = head(pick);
    let err2 = xal_run_compile_jobs(jobs, 2);
    let err4 = xal_run_compile_jobs(jobs, 4);
    let want = "Source changed during XAO build: u0.aln";
    if (p0.is_none() || (!(al_at(p0, 0) == 0)) || (!(xal_list_len(tail(pick)) == 2))) {
        "comp-err-order self-test: xal-comp-take-earliest failed to pick lowest index and prune >= limit"
    } else if (!(err2 == want)) {
        concat("comp-err-order self-test (--workers 2): expected ", want, ", got ", (if al_truthy(&(err2)) { err2 } else { "nil" }))
    } else if (!(err4 == want)) {
        concat("comp-err-order self-test (--workers 4): expected ", want, ", got ", (if al_truthy(&(err4)) { err4 } else { "nil" }))
    } else {
        None
    }
}

/// Verify CLI hardening: --acr/--acr-coop conflict in both orders, --self-test rejecting build-only flags, and absolute TMPDIR fallback.
// !caps: (!io !fs !exec !try)
pub fn xal_st_cli_hardening() -> Option<String> {
    let (o1, e1) = xal_parse_cli(vec!["--acr", "--acr-coop"], xal_default_cli_opts());
    let (o2, e2) = xal_parse_cli(vec!["--acr-coop", "--acr"], xal_default_cli_opts());
    let bin = head(sys_argv());
    let r_man = sys_exec(vec![bin, "--self-test", "--manifest", "/nonexistent"], "");
    let r_o2 = sys_exec(vec![bin, "--self-test", "-O2"], "");
    let r_tmp = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "TMPDIR=rel_bad_tmpdir; export TMPDIR; PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/xal_st_tmp.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\" && rm -rf -- \"$d\""
        ],
        ""
    );
    if ((!o1.is_none()) || e1.is_none()) {
        "cli-hardening self-test: --acr --acr-coop was not rejected"
    } else if ((!o2.is_none()) || e2.is_none()) {
        "cli-hardening self-test: --acr-coop --acr was not rejected"
    } else if (head(r_man) == 0) {
        "cli-hardening self-test: --self-test --manifest was not rejected"
    } else if (head(r_o2) == 0) {
        "cli-hardening self-test: --self-test -O2 was not rejected"
    } else if ((!(head(r_tmp) == 0)) || (string_find(head(tail(r_tmp)), "/tmp/xal_st_tmp.", 0) < 0)) {
        "cli-hardening self-test: relative TMPDIR did not fall back to /tmp"
    } else {
        None
    }
}

