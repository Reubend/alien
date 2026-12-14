// [Alien pure view (rust) | 93 fns, 0 structs | 1 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Selftest helper: check whether an AArch64 IR list contains any instruction with mnemonic `op`.
pub fn xa_be_a64_ir_has_op_p(ir: Val, op: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), op)) {
        true
    } else {
        xa_be_a64_ir_has_op_p(tail(ir), op)
    }
}

/// Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple.
pub fn xa_be_a64_ir_has_exact_op_p(ir: Val, pat: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == pat) {
        true
    } else {
        xa_be_a64_ir_has_exact_op_p(tail(ir), pat)
    }
}

/// Selftest helper: return the 0-based index of the first AArch64 IR instruction matching `pat`, or -1 if absent.
pub fn xa_be_a64_ir_index_exact(ir: Val, pat: Val, idx: Val) -> Val {
    if ir.is_none() {
        -1
    } else if (head(ir) == pat) {
        idx
    } else {
        xa_be_a64_ir_index_exact(tail(ir), pat, al_wrap((idx + 1)))
    }
}

/// Selftest helper: return the 0-based index of the first AArch64 IR instruction with mnemonic `op`, or -1 if absent.
pub fn xa_be_a64_ir_index_op(ir: Val, op: Val, idx: Val) -> Val {
    if ir.is_none() {
        -1
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), op)) {
        idx
    } else {
        xa_be_a64_ir_index_op(tail(ir), op, al_wrap((idx + 1)))
    }
}

/// Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list.
pub fn xa_be_a64_ir_count_op_loop(ir: Val, op: Val, acc: Val) -> Val {
    if ir.is_none() {
        acc
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), op)) {
        xa_be_a64_ir_count_op_loop(tail(ir), op, al_wrap((acc + 1)))
    } else {
        xa_be_a64_ir_count_op_loop(tail(ir), op, acc)
    }
}

/// Selftest helper: check whether an AArch64 IR list defines `(lbl <lbl>)`.
pub fn xa_be_a64_ir_has_lbl_def_p(ir: Val, lbl: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == vec![sym("lbl"), lbl]) {
        true
    } else {
        xa_be_a64_ir_has_lbl_def_p(tail(ir), lbl)
    }
}

/// Selftest helper: check whether an AArch64 IR list branches to or calls `lbl`.
pub fn xa_be_a64_ir_has_lbl_ref_p(ir: Val, lbl: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) &&
        al_truthy(&({
            let op = head(head(ir));
            (
                ((al_eq(op, sym("b")) || al_eq(op, sym("bl"))) && (nth(1, head(ir)) == lbl)) ||
                (
                    (
                        (al_eq(op, sym("bcond")) || (al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz")))) &&
                        (nth(2, head(ir)) == lbl)
                    ) ||
                    ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) && (nth(3, head(ir)) == lbl))
                )
            )
        }))) {
        true
    } else {
        xa_be_a64_ir_has_lbl_ref_p(tail(ir), lbl)
    }
}

/// Return the multi-function AIR selftest module exercising arithmetic, FP/f32, SIMD, atomics, arenas, catches, and batch alloc.
pub fn xa_be_a64_selftest_src() -> Val {
    "(air-module be_a64_test\n    (data d_str string \"hello\")\n    (data d_big bigint 123456789012345678901234567890)\n    (data d_f64 f64 3.5)\n    (data d_pair pair (1 . 2))\n    (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n      (attrs (effects read write alloc move hp) (caps))\n      (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n        (= (p ptr) (l.alloc (i 24) (i 6152)))\n        (l.store (type val) p (i 8) a)\n        (l.store (type val) p (i 16) g)\n        (= (pv val) (l.tag p (i 1)))\n        (l.store.wb (type val) pv (i 7) b)\n        (ret pv g)))\n    (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n      (attrs (effects div trap) (caps))\n      (block entry ((x i64) (y i64) (fx f64) (fy f64))\n        (= ((s i64) (ovf b1)) (l.add.ovf x y))\n        (= ((mp i64) (mov b1)) (l.mul.ovf x y))\n        (= (q i64) (l.sdiv s y))\n        (= (r i64) (l.srem mp y))\n        (= (sh i64) (l.shl q r))\n        (= (rt i32) (l.trunc q))\n        (= (r32 i32) (l.trunc r))\n        (= (rr i32) (l.rotr32 rt r32))\n        (= (pc i64) (l.popcnt sh))\n        (= (lz i64) (l.clz pc))\n        (= (tz i64) (l.ctz lz))\n        (= (has_neon b1) (l.cpu.has (sym neon)))\n        (= (fz f64) (l.fadd fx fy))\n        (= (fm f64) (l.fma fx fy fz))\n        (= (fs f64) (l.fsqrt fm))\n        (= (fc b1) (l.fcmp (sym ult) fx fs))\n        (= (f32a f32) (l.cvt.f32.f64 fx))\n        (= (f32b f32) (l.cvt.f32.f64 fy))\n        (= (f32m f32) (l.fma f32a f32b f32a))\n        (= (f32s f32) (l.fsqrt f32m))\n        (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n        (= (fc64 i64) (l.zext fc))\n        (= (f32c64 i64) (l.zext f32c))\n        (= (cboth i64) (l.or fc64 f32c64))\n        (= (tzc i64) (l.add tz cboth))\n        (= (rri i64) (l.zext rr))\n        (= (tzi i64) (l.add tzc rri))\n        (= (fi i64) (l.cvt.i64.f64 fm))\n        (= (mov64 i64) (l.zext mov))\n        (= (sel0 i64) (l.select ovf fi tzi))\n        (= (sel i64) (l.add sel0 mov64))\n        (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n      (block b0 ((v0 i64))\n        (= (b0v i64) (l.add v0 (i 10)))\n        (ret b0v))\n      (block b1 ((v1 i64))\n        (= (b1v i64) (l.sub v1 (i 1)))\n        (ret b1v))\n      (block bdef ((vd i64))\n        (ret vd)))\n    (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n      (attrs (effects) (caps))\n      (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n        (= (s89 f64) (l.fadd a8 a9))\n        (= (s f64) (l.fadd a0 s89))\n        (= (cinf val) (h.const (f inf)))\n        (ret cinf s)))\n    (func simd_mem ((p ptr) (n i64)) -> (i64)\n      (attrs (effects read write alloc move hp sync) (caps))\n      (block entry ((p ptr) (n i64))\n        (l.storex (type i64) p n (i 8) (i 0) (i 42))\n        (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n        (= (c1 i32) (l.trunc (i 1)))\n        (= (c2 i32) (l.trunc (i 2)))\n        (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n        (= (cnil val) (h.const nil))\n        (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n        (= (dynt val) (l.tag dynp (i 1)))\n        (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n        (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n        (= (vc (vec f64 2)) (v.fma va vb va))\n        (v.store (type (vec f64 2)) dynp (i 0) vc)\n        (= (rsum f64) (v.reduce vc))\n        (= (c7 i32) (l.trunc (i 7)))\n        (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n        (= (vj (vec i32 4)) (v.add vi vi))\n        (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n        (= (msk i64) (v.movemask vceq))\n        (= (ri i64) (l.cvt.i64.f64 rsum))\n        (= (s1 i64) (l.add msk ri))\n        (= (s2 i64) (l.add lv s1))\n        (ret s2)))\n    (func arena_catch_mv ((x val) (n i64)) -> (val)\n      (attrs (effects read write alloc move hp trap div) (caps dyn))\n      (block entry ((x val) (n i64))\n        (= cnil (h.const nil))\n        (= ct (h.const t))\n        (= csym (h.const (sym foo)))\n        (= cstr (h.const \"hi\"))\n        (= cs (h.const (data d_str)))\n        (= cb (h.const (data d_big)))\n        (= cf (h.const (data d_f64)))\n        (= cp (h.const (data d_pair)))\n        (= clo0 (h.clo.new (sym helper)))\n        (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n        (h.arena.enter)\n        (= (p ptr) (l.alloc (i 24) (i 6152)))\n        (l.store (type val) p (i 8) r0)\n        (l.store (type val) p (i 16) r1)\n        (= (av val) (l.tag p (i 1)))\n        (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n        (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n        (h.catch.enter (blk hblk))\n        (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n        (h.catch.exit)\n        (ret cv))\n      (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n        (ret hv0)))\n    (func tail_fp_target ((a f64) (b f64)) -> (f64)\n      (attrs (effects) (caps))\n      (block entry ((a f64) (b f64))\n        (= (s f64) (l.fadd a b))\n        (ret s)))\n    (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n      (attrs (effects) (caps))\n      (block entry ((a f64) (b f64))\n        (tailcall tail_fp_target b a)))\n    (func m3_features ((x val) (y i64)) -> (val)\n      (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n      (block entry ((x val) (y i64))\n        (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n        (l.store (type val) p1 (i 8) x)\n        (l.store (type val) p1 (i 16) x)\n        (= (t1 val) (l.tag p1 (i 1)))\n        (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n        (l.store (type val) p2 (i 8) t1)\n        (l.store (type val) p2 (i 16) t1)\n        (= (t2 val) (l.tag p2 (i 1)))\n        (ret t2)))\n    (func reg_fixes ((p ptr) (idx i64) (a f32)) -> (f32)\n      (attrs (effects read write) (caps))\n      (block entry ((p ptr) (idx i64) (a f32))\n        (l.store (type f64) p idx (f #x3ff0000000000001))\n        (= (fa f32) (l.fadd a a))\n        (ret fa))))"
}

/// Return the privileged AIR selftest module testing `l.sys`, `l.hp.get/set`, `noguard`, and `(entry ...)` aliases.
pub fn xa_be_a64_selftest_priv_src() -> Val {
    "(air-module be_a64_priv (attrs privileged)\n    (func sys_demo ((fd i64) (buf ptr) (n i64)) -> (i64)\n      (attrs (effects read write move hp trap div sync) (caps io) noguard (entry \"my_sys_alias\"))\n      (block entry ((fd i64) (buf ptr) (n i64))\n        (= (r i64) (l.sys (sym write) fd buf n))\n        (= (hp i64) (l.hp.get))\n        (l.hp.set hp)\n        (ret r))))"
}

/// Verify that far-branch widening encodes unconditional `AL`/`NV` (cond 14/15) as `B target; NOP` in ELF and XAO1.
pub fn xa_be_a64_far_unconditional_selftest() -> Val {
    let tbl = map_put(HashMap::new(), "far", cons(1048584, true));
    let expected = cons(335806466, 3573751839);
    let local = xa_be_a64_enc_text_xao_bcond_far("nv", "far", 0, tbl, None, None);
    let external = xa_be_a64_enc_text_xao_bcond_far(15, "external", 0, tbl, None, None);
    if ((expected == xa_be_a64_bcond_far_words("al", "far", 0, tbl)) &&
        (expected == xa_be_a64_bcond_far_words(15, "far", 0, tbl)) &&
        (local == vec![vec![xa_pk_u32(3573751839), xa_pk_u32(335806466)], None]) &&
        (external == vec![
            vec![xa_pk_u32(3573751839), xa_pk_u32(335544320)],
            vec![vec!["TEXT_REL_A64_JUMP26", 0, "external"]]
        ])) {
        true
    } else {
        panic!("{}", "AArch64 far AL/NV branch encoding failed");
    }
}

/// Verify that streaming packed assembly encodes local and external `bcond-far` with `AL`/`NV` correctly.
pub fn xa_be_a64_packed_far_unconditional_selftest() -> Val {
    let ltbl = map_put(HashMap::new(), 1, cons(1048584, true));
    let local = xa_be_a64_fn_encode_loop(
        vec![vec![sym("bcond-far"), "nv", 1]],
        0,
        0,
        ltbl,
        HashMap::new(),
        None,
        None,
        0
    );
    let external = xa_be_a64_fn_encode_loop(
        vec![vec![sym("bcond-far"), 15, "external"]],
        0,
        0,
        ltbl,
        HashMap::new(),
        None,
        None,
        0
    );
    if ((local == vec![vec![xa_pk_u32(3573751839), xa_pk_u32(335806466)], None, 2]) &&
        (external == vec![vec![xa_pk_u32(3573751839), xa_pk_u32(0)], vec![vec![sym("b26"), 0, "external", 335544320]], 2])) {
        true
    } else {
        panic!("{}", "AArch64 packed far NV branch encoding failed");
    }
}

/// LLVM-sourced (clang --target=aarch64-linux-gnu, objdump) words for the NEON forms of xa-be-a64-inst-word, covering
/// every mnemonic, arrangement class, shift/lane limit and register extreme the lowering emits (the FDIV / FSQRT
/// vector words come from the Arm ARM field layout, each checked against GNU objdump -m aarch64).
pub fn xa_be_a64_neon_enc_table() -> Val {
    vec![
        vec![vec![sym("v-add"), sym("b8"), 0, 1, 2], 237143072],
        vec![vec![sym("v-add"), sym("b16"), 3, 4, 5], 1311081603],
        vec![vec![sym("v-add"), sym("h4"), 6, 7, 8], 241730790],
        vec![vec![sym("v-add"), sym("h8"), 9, 10, 11], 1315669321],
        vec![vec![sym("v-add"), sym("s2"), 12, 13, 14], 246318508],
        vec![vec![sym("v-add"), sym("s4"), 15, 16, 17], 1320257039],
        vec![vec![sym("v-add"), sym("d2"), 29, 30, 31], 1325369309],
        vec![vec![sym("v-mul"), sym("b16"), 0, 1, 2], 1310891040],
        vec![vec![sym("v-mul"), sym("h8"), 3, 4, 5], 1315282051],
        vec![vec![sym("v-mul"), sym("s2"), 6, 7, 8], 245931238],
        vec![vec![sym("v-mul"), sym("s4"), 30, 31, 0], 1319149566],
        vec![vec![sym("v-mla"), sym("h4"), 1, 2, 3], 241407041],
        vec![vec![sym("v-mla"), sym("s4"), 31, 30, 29], 1321048031],
        vec![vec![sym("v-smin"), sym("b8"), 0, 1, 2], 237136928],
        vec![vec![sym("v-smin"), sym("b16"), 3, 4, 5], 1311075459],
        vec![vec![sym("v-smin"), sym("h8"), 9, 10, 11], 1315663177],
        vec![vec![sym("v-smin"), sym("s4"), 15, 16, 17], 1320250895],
        vec![vec![sym("v-smax"), sym("b8"), 0, 1, 2], 237134880],
        vec![vec![sym("v-smax"), sym("b16"), 31, 30, 29], 1312647135],
        vec![vec![sym("v-smax"), sym("h8"), 4, 5, 6], 1315333284],
        vec![vec![sym("v-smax"), sym("s4"), 10, 11, 12], 1319921002],
        vec![vec![sym("v-bsl"), sym("b8"), 0, 1, 2], 778181664],
        vec![vec![sym("v-bsl"), sym("b16"), 31, 30, 29], 1853693919],
        vec![vec![sym("v-cmeq"), sym("b16"), 0, 1, 2], 1847757856],
        vec![vec![sym("v-cmeq"), sym("s2"), 3, 4, 5], 782601347],
        vec![vec![sym("v-cmeq"), sym("d2"), 6, 7, 8], 1860734182],
        vec![vec![sym("v-cmgt"), sym("b16"), 0, 1, 2], 1310864416],
        vec![vec![sym("v-cmgt"), sym("d2"), 6, 7, 8], 1323840742],
        vec![vec![sym("v-fadd"), sym("s2"), 0, 1, 2], 237163552],
        vec![vec![sym("v-fadd"), sym("s4"), 3, 4, 5], 1311102083],
        vec![vec![sym("v-fadd"), sym("d2"), 30, 31, 29], 1316870142],
        vec![vec![sym("v-fmul"), sym("s4"), 6, 7, 8], 1848171750],
        vec![vec![sym("v-fmul"), sym("d2"), 9, 10, 11], 1852562761],
        vec![vec![sym("v-fdiv"), sym("d2"), 9, 10, 11], 1852570953],
        vec![vec![sym("v-fdiv"), sym("d2"), 31, 30, 29], 1853751263],
        vec![vec![sym("v-fdiv"), sym("d2"), 0, 0, 0], 1851849728],
        vec![vec![sym("v-fdiv"), sym("s4"), 3, 4, 5], 1847983235],
        vec![vec![sym("v-fdiv"), sym("s2"), 12, 13, 14], 774831532],
        vec![vec![sym("v-fsqrt"), sym("d2"), 9, 10], 1860303177],
        vec![vec![sym("v-fsqrt"), sym("d2"), 31, 30], 1860303839],
        vec![vec![sym("v-fsqrt"), sym("d2"), 0, 31], 1860303840],
        vec![vec![sym("v-fsqrt"), sym("s4"), 15, 16], 1856109071],
        vec![vec![sym("v-fsqrt"), sym("s2"), 1, 2], 782366785],
        vec![vec![sym("v-fmla"), sym("s2"), 12, 13, 14], 237948332],
        vec![vec![sym("v-fmla"), sym("s4"), 15, 16, 17], 1311886863],
        vec![vec![sym("v-fmla"), sym("d2"), 31, 30, 0], 1314967519],
        vec![vec![sym("v-fmls"), sym("s4"), 15, 16, 17], 1320275471],
        vec![vec![sym("v-fmls"), sym("d2"), 31, 30, 0], 1323356127],
        vec![vec![sym("v-fcmeq"), sym("s4"), 1, 2, 3], 1310975041],
        vec![vec![sym("v-fcmeq"), sym("d2"), 4, 5, 6], 1315366052],
        vec![vec![sym("v-fcmgt"), sym("s4"), 1, 2, 3], 1856234561],
        vec![vec![sym("v-fcmgt"), sym("d2"), 4, 5, 6], 1860625572],
        vec![vec![sym("crc32cb"), 0, 1, 3], 449007648],
        vec![vec![sym("crc32ch"), 0, 1, 3], 449008672],
        vec![vec![sym("crc32cw"), 0, 1, 3], 449009696],
        vec![vec![sym("crc32cx"), 0, 1, 3], 2596494368],
        vec![vec![sym("v-rev32"), 4, 5], 1847593124],
        vec![vec![sym("v-sha1c"), 0, 1, 2], 1577189408],
        vec![vec![sym("v-sha1p"), 0, 1, 2], 1577193504],
        vec![vec![sym("v-sha1m"), 0, 1, 2], 1577197600],
        vec![vec![sym("v-sha1su0"), 4, 5, 6], 1577463972],
        vec![vec![sym("v-sha1h"), 2, 0], 1579681794],
        vec![vec![sym("v-sha1su1"), 4, 7], 1579686116],
        vec![vec![sym("v-sha256h"), 0, 1, 16], 1578123296],
        vec![vec![sym("v-sha256h2"), 1, 17, 16], 1578127905],
        vec![vec![sym("v-sha256su0"), 4, 5], 1579690148],
        vec![vec![sym("v-sha256su1"), 4, 6, 7], 1577541828],
        vec![vec![sym("v-orr"), sym("b8"), 7, 8, 9], 245964039],
        vec![vec![sym("v-orr"), sym("b16"), 10, 11, 12], 1319902570],
        vec![vec![sym("v-mov"), 30, 7], 1319574782],
        vec![vec![sym("v-mov"), 0, 31], 1321148384],
        vec![vec![sym("v-fcvtl"), 1, 2], 241268801],
        vec![vec![sym("v-fcvtl2"), 30, 31], 1315011582],
        vec![vec![sym("v-sxtl"), 3, 4], 253797507],
        vec![vec![sym("v-smull-s4"), 0, 1, 2], 241352736],
        vec![vec![sym("v-smull2-s4"), 0, 1, 2], 1315094560],
        vec![vec![sym("v-smull-h8"), 0, 1, 2], 237158432],
        vec![vec![sym("v-smull2-h8"), 0, 1, 2], 1310900256],
        vec![vec![sym("v-saddlp-s4"), 0, 1], 1314924576],
        vec![vec![sym("v-addp-s4"), 0, 1, 2], 1319287840],
        vec![vec![sym("v-sdot-s4"), 0, 1, 2], 1317180448],
        vec![vec![sym("v-ushr"), sym("b8"), 0, 1, 1], 789513248],
        vec![vec![sym("v-ushr"), sym("b16"), 31, 30, 7], 1862862815],
        vec![vec![sym("v-ushr"), sym("h4"), 2, 3, 15], 789644386],
        vec![vec![sym("v-ushr"), sym("h8"), 4, 5, 16], 1863320740],
        vec![vec![sym("v-ushr"), sym("s2"), 6, 7, 31], 790693094],
        vec![vec![sym("v-ushr"), sym("s4"), 8, 9, 32], 1864369448],
        vec![vec![sym("v-ushr"), sym("d2"), 10, 11, 63], 1866532202],
        vec![vec![sym("v-ushr"), sym("d2"), 12, 13, 64], 1866466732],
        vec![vec![sym("v-usra"), sym("h4"), 31, 31, 7], 790173695],
        vec![vec![sym("v-usra"), sym("h8"), 31, 31, 7], 1863915519],
        vec![vec![sym("v-usra"), sym("s2"), 31, 31, 14], 791812095],
        vec![vec![sym("v-usra"), sym("s4"), 31, 31, 14], 1865553919],
        vec![vec![sym("v-usra"), sym("s4"), 31, 31, 15], 1865488383],
        vec![vec![sym("v-usra"), sym("d2"), 31, 31, 28], 1868830719],
        vec![vec![sym("v-usra"), sym("d2"), 31, 31, 31], 1868634111],
        vec![vec![sym("v-addv"), sym("b8"), 0, 1], 238139424],
        vec![vec![sym("v-addv"), sym("b16"), 2, 3], 1311881314],
        vec![vec![sym("v-addv"), sym("h4"), 4, 5], 242333860],
        vec![vec![sym("v-addv"), sym("h8"), 6, 7], 1316075750],
        vec![vec![sym("v-addv"), sym("s4"), 31, 30], 1320270815],
        vec![vec![sym("v-sminv"), sym("b16"), 0, 1], 1311877152],
        vec![vec![sym("v-sminv"), sym("h8"), 2, 3], 1316071522],
        vec![vec![sym("v-sminv"), sym("s4"), 4, 5], 1320265892],
        vec![vec![sym("v-sminv"), sym("b8"), 6, 7], 238135526],
        vec![vec![sym("v-smaxv"), sym("b16"), 31, 30], 1311812575],
        vec![vec![sym("v-smaxv"), sym("h4"), 8, 9], 242264360],
        vec![vec![sym("v-smaxv"), sym("s4"), 10, 11], 1320200554],
        vec![vec![sym("v-addp-d"), 31, 30], 1592900575],
        vec![vec![sym("v-faddp-d"), 1, 2], 2121324609],
        vec![vec![sym("v-dup-gpr"), sym("b8"), 0, 16], 234950144],
        vec![vec![sym("v-dup-gpr"), sym("b16"), 1, 17], 1308692001],
        vec![vec![sym("v-dup-gpr"), sym("h4"), 2, 3], 235015266],
        vec![vec![sym("v-dup-gpr"), sym("h8"), 4, 5], 1308757156],
        vec![vec![sym("v-dup-gpr"), sym("s2"), 6, 7], 235146470],
        vec![vec![sym("v-dup-gpr"), sym("s4"), 30, 0], 1308888094],
        vec![vec![sym("v-dup-gpr"), sym("d2"), 31, 16], 1309150751],
        vec![vec![sym("v-dup-elt"), sym("d2"), 0, 31, 0], 1309149152],
        vec![vec![sym("v-dup-elt"), sym("d2"), 1, 2, 1], 1310196801],
        vec![vec![sym("v-dup-elt"), sym("s4"), 3, 4, 3], 1310459011],
        vec![vec![sym("v-dup-elt"), sym("s2"), 5, 6, 0], 235144389],
        vec![vec![sym("v-dup-s"), 0, 1, 3], 1578894368],
        vec![vec![sym("v-dup-s"), 30, 31, 0], 1577322494],
        vec![vec![sym("v-dup-d"), 2, 3, 1], 1578632290],
        vec![vec![sym("v-dup-d"), 31, 30, 0], 1577584607],
        vec![vec![sym("v-umov-b"), 0, 1, 15], 236928032],
        vec![vec![sym("v-umov-b"), 16, 31, 0], 234962928],
        vec![vec![sym("v-umov-b"), 17, 31, 8], 236011505],
        vec![vec![sym("v-umov-h"), 2, 3, 7], 236862562],
        vec![vec![sym("v-umov-s"), 4, 5, 3], 236731556],
        vec![vec![sym("v-umov-d"), 6, 7, 1], 1310211302],
        vec![vec![sym("v-umov-d"), 16, 31, 0], 1309163504],
        vec![vec![sym("v-smov-b"), 0, 1, 15], 1310665760],
        vec![vec![sym("v-smov-b"), 16, 31, 0], 1308700656],
        vec![vec![sym("v-smov-h"), 2, 3, 7], 1310600290],
        vec![vec![sym("v-smov-s"), 4, 5, 3], 1310469284],
        vec![vec![sym("v-movi0"), 31], 1862329375],
        vec![vec![sym("v-movi0"), 0], 1862329344],
        vec![vec![sym("ldr-rq"), 0, 1, 2, 0], 1021470752],
        vec![vec![sym("ldr-rq"), 3, 4, 5, 1], 1021671555],
        vec![vec![sym("str-rq"), 6, 7, 8, 0], 1017669862],
        vec![vec![sym("str-rq"), 30, 16, 17, 1], 1018264094]
    ]
}

/// NEON forms the A64 IR checker must reject: reserved or unknown arrangements, registers past 31, shifts outside
/// 1..esize, lane indices past the 128-bit register (including ones whose product with the lane width would wrap a
/// fixnum) and register-offset scales other than 0/1.
pub fn xa_be_a64_neon_bad_forms() -> Val {
    vec![
        vec![sym("v-mul"), sym("d2"), 0, 1, 2],
        vec![sym("v-mla"), sym("d2"), 0, 1, 2],
        vec![sym("v-smin"), sym("d2"), 0, 1, 2],
        vec![sym("v-smax"), sym("d2"), 0, 1, 2],
        vec![sym("v-bsl"), sym("s4"), 0, 1, 2],
        vec![sym("v-addv"), sym("s2"), 0, 1],
        vec![sym("v-addv"), sym("d2"), 0, 1],
        vec![sym("v-sminv"), sym("d2"), 0, 1],
        vec![sym("v-orr"), sym("s4"), 0, 1, 2],
        vec![sym("v-fadd"), sym("b16"), 0, 1, 2],
        vec![sym("v-fmla"), sym("h8"), 0, 1, 2],
        vec![sym("v-add"), sym("q4"), 0, 1, 2],
        vec![sym("v-add"), sym("s4"), 32, 0, 0],
        vec![sym("v-ushr"), sym("b16"), 0, 1, 0],
        vec![sym("v-ushr"), sym("b16"), 0, 1, 9],
        vec![sym("v-usra"), sym("d2"), 0, 1, 65],
        vec![sym("v-dup-elt"), sym("d2"), 0, 1, 2],
        vec![sym("v-dup-elt"), sym("b16"), 0, 1, 16],
        vec![sym("v-umov-b"), 0, 1, 16],
        vec![sym("v-smov-s"), 0, 1, 4],
        vec![sym("v-dup-d"), 0, 1, 2],
        vec![sym("v-movi0"), 32],
        vec![sym("ldr-rq"), 0, 1, 2, 2],
        vec![sym("v-dup-gpr"), sym("x2"), 0, 1],
        vec![sym("v-mov"), 0, 32],
        vec![sym("v-umov-d"), 0, 1, 18014398509481984],
        vec![sym("v-umov-b"), 0, 1, 144115188075855872],
        vec![sym("v-dup-elt"), sym("d2"), 0, 1, 1152921504606846975]
    ]
}

/// Collect the table entries whose encoding differs from LLVM or which the checker rejects.
pub fn xa_be_a64_neon_enc_loop(tbl: Val, acc: Val) -> Val {
    if tbl.is_none() {
        reverse(acc)
    } else {
        let ins = head(head(tbl));
        let want = nth(1, head(tbl));
        let got = xa_be_a64_inst_word(ins, 0, HashMap::new());
        let errs = xa_be_a64_chk_one_inst(ins, 0, None);
        xa_be_a64_neon_enc_loop(tail(tbl), (if ((got == want) && errs.is_none()) { acc } else { cons(vec![ins, want, got, errs], acc) }))
    }
}

/// Collect the forms of `forms` that the checker wrongly accepts.
pub fn xa_be_a64_neon_bad_loop(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        xa_be_a64_neon_bad_loop(tail(forms), if (xa_be_a64_chk_one_inst(head(forms), 0, None)).is_none() {
            cons(head(forms), acc)
        } else {
            acc
        })
    }
}

/// Whether instruction `ins` matches `pat` element-wise, the symbol `_` matching any element.
pub fn xa_be_a64_ins_match_p(ins: Val, pat: Val) -> Val {
    if pat.is_none() {
        ins.is_none()
    } else if (!pairp(ins)) {
        None
    } else if (al_eq(head(pat), sym("_")) || (head(pat) == head(ins))) {
        xa_be_a64_ins_match_p(tail(ins), tail(pat))
    } else {
        None
    }
}

/// Whether some instruction of `ir` matches `pat` (see xa-be-a64-ins-match-p).
pub fn xa_be_a64_ir_match_p(ir: Val, pat: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&(xa_be_a64_ins_match_p(head(ir), pat))) {
        true
    } else {
        xa_be_a64_ir_match_p(tail(ir), pat)
    }
}

/// Concatenate a module's per-function IR lists.
pub fn xa_be_a64_neon_cat_irs(irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        acc
    } else {
        xa_be_a64_neon_cat_irs(tail(irs), xa_append_fast(acc, head(irs)))
    }
}

/// Collect the patterns no instruction of `ir` matches.
pub fn xa_be_a64_neon_missing_loop(ir: Val, pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else {
        xa_be_a64_neon_missing_loop(ir, tail(pats), (if al_truthy(&(xa_be_a64_ir_match_p(ir, head(pats)))) { acc } else { cons(head(pats), acc) }))
    }
}

/// AIR module whose f64x2/f32x4/i32x4/u8x16 `v.*` ops must take their NEON forms (i64x2 multiply and multiply-add keep
/// the lane emulation); its execution counterpart is the NEON step of tests/run_air_m5a_selftest.aln.
pub fn xa_be_a64_neon_selftest_src() -> Val {
    "(air-module a64_neon (attrs privileged)\n     (func n_f64 ((p ptr)) -> (f64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec f64 2)) (v.load (type (vec f64 2)) p (i 0)))\n         (= (b (vec f64 2)) (v.load (type (vec f64 2)) p (i 16)))\n         (= (c (vec f64 2)) (v.fma a b a))\n         (= (d (vec f64 2)) (v.mul c b))\n         (= (e (vec f64 2)) (v.add d a))\n         (= (z (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 0.0)))\n         (= (q (vec f64 2)) (v.cmpeq e z))\n         (v.store (type (vec f64 2)) p (i 32) q)\n         (= (k (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n         (v.store (type (vec f64 2)) p (i 48) k)\n         (= (h f64) (v.extract (type f64) e (i 1)))\n         (= (s f64) (v.reduce (sym add) (type (vec f64 2)) e))\n         (= (dv (vec f64 2)) (v.div e b))\n         (= (sq (vec f64 2)) (v.sqrt dv))\n         (v.store (type (vec f64 2)) p (i 64) sq)\n         (= (r f64) (l.fadd s h))\n         (ret r)))\n     (func n_f32 ((p ptr)) -> (f32)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n         (= (b (vec f32 4)) (v.fma a a a))\n         (= (w (vec f64 2)) (v.widen (type (vec f64 2)) b))\n         (v.store (type (vec f64 2)) p (i 16) w)\n         (= (s f32) (v.reduce (sym add) (type (vec f32 4)) b))\n         (ret s)))\n     (func n_i32 ((p ptr) (k i64)) -> (i64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (k i64))\n         (= (a (vec i32 4)) (v.load (type (vec i32 4)) p k))\n         (= (b (vec i32 4)) (v.mul a a))\n         (= (c (vec i32 4)) (v.fma a b a))\n         (= (d (vec i32 4)) (v.add c b))\n         (= (w (vec i64 2)) (v.widen (type (vec i64 2)) d))\n         (v.store (type (vec i64 2)) p k w)\n         (= (e i32) (v.extract (type i32) d (i 2)))\n         (= (s i32) (v.reduce (sym add) (type (vec i32 4)) d))\n         (= (s64 i64) (l.sext (type i64) s))\n         (= (e64 i64) (l.sext (type i64) e))\n         (= (r i64) (l.add s64 e64))\n         (ret r)))\n     (func n_u8 ((p ptr) (tg i64)) -> (i64)\n       (attrs (effects read) noguard)\n       (block b0 ((p ptr) (tg i64))\n         (= (tv (vec i8 16)) (v.broadcast (type (vec i8 16)) tg))\n         (= (a (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n         (= (e (vec i8 16)) (v.cmpeq a tv))\n         (= (g (vec i8 16)) (v.cmpgt tv a))\n         (= (o (vec i8 16)) (v.or e g))\n         (= (m i64) (v.movemask (type (vec i8 16)) o))\n         (= (lo i8) (v.reduce (sym min) (type (vec i8 16)) e))\n         (= (hi i8) (v.reduce (sym max) (type (vec i8 16)) e))\n         (= (lo64 i64) (l.sext (type i64) lo))\n         (= (hi64 i64) (l.sext (type i64) hi))\n         (= (r1 i64) (l.add m lo64))\n         (= (r i64) (l.add r1 hi64))\n         (ret r)))\n     (func n_i64 ((p ptr)) -> (i64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec i64 2)) (v.load (type (vec i64 2)) p (i 0)))\n         (= (b (vec i64 2)) (v.mul a a))\n         (v.store (type (vec i64 2)) p (i 16) b)\n         (= (c (vec i64 2)) (v.fma a b a))\n         (v.store (type (vec i64 2)) p (i 32) c)\n         (= (x i64) (v.extract (type i64) b (i 1)))\n         (= (s i64) (v.reduce (sym add) (type (vec i64 2)) a))\n         (= (r i64) (l.add s x))\n         (ret r))))"
}

/// NEON instruction shapes the lowering of xa-be-a64-neon-selftest-src must produce (`_` = any operand).
pub fn xa_be_a64_neon_lower_pats() -> Val {
    vec![
        vec![sym("v-fmla"), sym("d2"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-fmul"), sym("d2"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-fadd"), sym("d2"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-fcmeq"), sym("d2"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-movi0"), sym("_")],
        vec![sym("v-dup-d"), sym("_"), sym("_"), 1],
        vec![sym("v-dup-elt"), sym("d2"), sym("_"), 31, 0],
        vec![sym("v-faddp-d"), sym("_"), sym("_")],
        vec![sym("v-fmla"), sym("s4"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-fcvtl"), sym("_"), sym("_")],
        vec![sym("v-fcvtl2"), 30, sym("_")],
        vec![sym("fcvt-sd"), sym("_"), 31],
        vec![sym("v-mul"), sym("s4"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-mla"), sym("s4"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-add"), sym("s4"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-sxtl"), sym("_"), sym("_")],
        vec![sym("v-smov-s"), sym("_"), sym("_"), 2],
        vec![sym("v-addv"), sym("s4"), 31, sym("_")],
        vec![sym("v-smov-s"), sym("_"), 31, 0],
        vec![sym("v-dup-gpr"), sym("b16"), sym("_"), sym("_")],
        vec![sym("v-cmeq"), sym("b16"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-cmgt"), sym("b16"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-orr"), sym("b16"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-ushr"), sym("b16"), 31, sym("_"), 7],
        vec![sym("v-usra"), sym("h8"), 31, 31, 7],
        vec![sym("v-usra"), sym("s4"), 31, 31, 14],
        vec![sym("v-usra"), sym("d2"), 31, 31, 28],
        vec![sym("v-umov-b"), sym("_"), 31, 0],
        vec![sym("v-umov-b"), 17, 31, 8],
        vec![sym("add-r-lsl"), sym("_"), sym("_"), 17, 8],
        vec![sym("v-sminv"), sym("b16"), 31, sym("_")],
        vec![sym("v-smaxv"), sym("b16"), 31, sym("_")],
        vec![sym("v-smov-b"), sym("_"), 31, 0],
        vec![sym("v-addp-d"), 31, sym("_")],
        vec![sym("v-umov-d"), sym("_"), 31, 0],
        vec![sym("v-umov-d"), sym("_"), sym("_"), 1],
        vec![sym("v-fdiv"), sym("d2"), sym("_"), sym("_"), sym("_")],
        vec![sym("v-fsqrt"), sym("d2"), sym("_"), sym("_")]
    ]
}

/// Compile the NEON self-test module (full or fast RA) and return the problems: a compile error, the lowering shapes
/// it lacks, or an i64x2 multiply / multiply-add that left the lane emulation.
pub fn xa_be_a64_neon_lower_check(fast_p: Val) -> Val {
    let pr = xa_air_parse_str(xa_be_a64_neon_selftest_src());
    let cr = if al_truthy(&(head(pr))) {
        xa_be_a64_compile_mod_opts(tail(pr), HashMap::new(), xa_cmod_new(), fast_p, true)
    } else {
        xa_air_err(concat("parse: ", tail(pr).to_string()))
    };
    let ir = if al_truthy(&(xa_air_err_p(cr))) {
        None
    } else {
        xa_be_a64_neon_cat_irs(nth(0, tail(cr)), None)
    };
    if al_truthy(&(xa_air_err_p(cr))) {
        vec![sym("compile"), tail(cr)]
    } else if (al_truthy(&(xa_be_a64_ir_match_p(ir, vec![sym("v-mul"), sym("d2"), sym("_"), sym("_"), sym("_")]))) ||
        al_truthy(&(xa_be_a64_ir_match_p(ir, vec![sym("v-mla"), sym("d2"), sym("_"), sym("_"), sym("_")])))) {
        vec![sym("i64-mul-not-emulated")]
    } else {
        xa_be_a64_neon_missing_loop(ir, if al_truthy(&(fast_p)) {
            xa_be_a64_neon_lower_pats()
        } else {
            cons(
                vec![sym("ldr-rq"), sym("_"), sym("_"), sym("_"), 0],
                cons(vec![sym("str-rq"), sym("_"), sym("_"), sym("_"), 0], xa_be_a64_neon_lower_pats())
            )
        }, None)
    }
}

/// AArch64 NEON self-test: LLVM-checked encodings, checker rejections, and the NEON shapes of the v.* lowering under
/// both register allocators (i64x2 multiply stays emulated). Returns t or raises with the failures.
pub fn xa_be_a64_neon_selftest() -> Val {
    let enc_bad = xa_be_a64_neon_enc_loop(xa_be_a64_neon_enc_table(), None);
    let chk_bad = xa_be_a64_neon_bad_loop(xa_be_a64_neon_bad_forms(), None);
    let full_bad = xa_be_a64_neon_lower_check(None);
    let fast_bad = xa_be_a64_neon_lower_check(true);
    if (enc_bad.is_none() && chk_bad.is_none() && full_bad.is_none() && fast_bad.is_none()) {
        true
    } else {
        panic!("{}", concat("a64 NEON selftest failed: ", format_sexp(vec![sym("enc"), enc_bad, sym("chk"), chk_bad, sym("full"), full_bad, sym("fast"), fast_bad])));
    }
}

/// Selftest helper: generate dense AIR switch arm text `(k (blk))` for keys lo..hi-1.
pub fn xa_be_a64_jtbl_arms_text(k: Val, hi: Val, blk: Val, acc: Val) -> Val {
    if (k >= hi) {
        string_join(reverse(acc), " ")
    } else {
        xa_be_a64_jtbl_arms_text(al_wrap((k + 1)), hi, blk, cons(concat("(", concat(k.to_string(), concat(" (", concat(blk, "))")))), acc))
    }
}

/// Selftest helper: true when an AArch64 IR list contains `(cmp-i _ imm)`.
pub fn xa_be_a64_ir_has_cmp_i_p(ir: Val, imm: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), sym("cmp-i")) && (nth(2, head(ir)) == imm)) {
        true
    } else {
        xa_be_a64_ir_has_cmp_i_p(tail(ir), imm)
    }
}

/// Self-test for AArch64 cold-safepoint l.alloc, direct jump-tables (incl. i8 mask safety),
/// shifted-reg/madd/cmp-select isel fusions, new D/Q pair + shifted-ALU encodings, and peephole wins.
pub fn xa_be_a64_p4_codegen_selftest() -> Val {
    let _exact_armv8_word_encodings_vals = xa_be_a64_p4_codegen_selftest_exact_armv8_word_encodings();
    let enc_ok = head(_exact_armv8_word_encodings_vals);
    let csp_ok = nth(1, _exact_armv8_word_encodings_vals);
    let jt_ok = nth(2, _exact_armv8_word_encodings_vals);
    let fus_ok = nth(3, _exact_armv8_word_encodings_vals);
    let _peephole_unit_checks_jump_vals = xa_be_a64_p4_codegen_selftest_peephole_unit_checks_jump();
    let p_out = head(_peephole_unit_checks_jump_vals);
    let peep_ok = nth(1, _peephole_unit_checks_jump_vals);
    let peep_snd_ok = nth(2, _peephole_unit_checks_jump_vals);
    let bad_ldp = nth(3, _peephole_unit_checks_jump_vals);
    if (al_truthy(&(enc_ok)) &&
        al_truthy(&(csp_ok)) &&
        al_truthy(&(jt_ok)) &&
        al_truthy(&(fus_ok)) &&
        al_truthy(&(peep_ok)) &&
        al_truthy(&(peep_snd_ok)) &&
        head(bad_ldp).is_none()) {
        true
    } else {
        panic!("{}", concat("a64 p4 codegen selftest failed: ", format_sexp(
    vec![
        sym("enc"),
        enc_ok,
        sym("csp"),
        csp_ok,
        sym("jt"),
        jt_ok,
        sym("fus"),
        fus_ok,
        sym("peep"),
        peep_ok,
        sym("peep-snd"),
        peep_snd_ok,
        sym("bad-ldp"),
        head(bad_ldp),
        sym("p-out"),
        p_out
    ]
)));
    }
}

/// Check segment of `xa-be-a64-p4-codegen-selftest`: Exact ARMv8 word encodings verified against objdump
/// Evaluates bindings `enc-ok` through `fus-ok` in order and returns the list (enc-ok csp-ok jt-ok fus-ok) consumed by later checks.
// local
fn xa_be_a64_p4_codegen_selftest_exact_armv8_word_encodings() -> Val {
    let enc_ok = (
        (xa_be_a64_inst_word(vec![sym("stp-d-off"), 8, 9, 29, -2], 0, None) == 1832855464) &&
        (
            (xa_be_a64_inst_word(vec![sym("ldp-d-off"), 8, 9, 29, -2], 0, None) == 1837049768) &&
            (
                (xa_be_a64_inst_word(vec![sym("stp-q-off"), 0, 1, 0, 2], 0, None) == 2902524928) &&
                (
                    (xa_be_a64_inst_word(vec![sym("ldp-q-off"), 0, 1, 1, -2], 0, None) == 2910782496) &&
                    (
                        (xa_be_a64_inst_word(vec![sym("add-r-lsr"), 0, 1, 2, 5], 0, None) == 2336363552) &&
                        (
                            (xa_be_a64_inst_word(vec![sym("add-r-asr"), 0, 1, 2, 5], 0, None) == 2340557856) &&
                            (
                                (xa_be_a64_inst_word(vec![sym("sub-r-lsr"), 0, 1, 2, 5], 0, None) == 3410105376) &&
                                (
                                    (xa_be_a64_inst_word(vec![sym("sub-r-asr"), 0, 1, 2, 5], 0, None) == 3414299680) &&
                                    (
                                        (xa_be_a64_inst_word(vec![sym("and-r-lsl"), 0, 1, 2, 5], 0, None) == 2315392032) &&
                                        (
                                            (xa_be_a64_inst_word(vec![sym("and-r-lsr"), 0, 1, 2, 5], 0, None) == 2319586336) &&
                                            (
                                                (xa_be_a64_inst_word(vec![sym("and-r-asr"), 0, 1, 2, 5], 0, None) == 2323780640) &&
                                                (
                                                    (xa_be_a64_inst_word(vec![sym("orr-r-lsl"), 0, 1, 2, 5], 0, None) == 2852262944) &&
                                                    (
                                                        (xa_be_a64_inst_word(vec![sym("orr-r-lsr"), 0, 1, 2, 5], 0, None) == 2856457248) &&
                                                        (
                                                            (xa_be_a64_inst_word(vec![sym("orr-r-asr"), 0, 1, 2, 5], 0, None) == 2860651552) &&
                                                            (
                                                                (xa_be_a64_inst_word(vec![sym("eor-r-lsl"), 0, 1, 2, 5], 0, None) == 3389133856) &&
                                                                (
                                                                    (xa_be_a64_inst_word(vec![sym("eor-r-lsr"), 0, 1, 2, 5], 0, None) == 3393328160) &&
                                                                    (xa_be_a64_inst_word(vec![sym("eor-r-asr"), 0, 1, 2, 5], 0, None) == 3397522464)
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
    );
    let csp_src = "(air-module a64_csp_test\n              (func cons5 ((a val) (b val) (c val) (d val) (e val) (f f64)) -> (val f64)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p1 (i 8) a)\n                  (l.store (type val) p1 (i 16) b)\n                  (= (v1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p2 (i 8) c)\n                  (l.store (type val) p2 (i 16) d)\n                  (= (v2 val) (l.tag p2 (i 1)))\n                  (= (p3 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p3 (i 8) v1)\n                  (l.store (type val) p3 (i 16) e)\n                  (= (v3 val) (l.tag p3 (i 1)))\n                  (= (p4 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p4 (i 8) v2)\n                  (l.store (type val) p4 (i 16) v3)\n                  (= (v4 val) (l.tag p4 (i 1)))\n                  (ret v4 f))))";
    let csp_pr = xa_air_parse_str(csp_src);
    let csp_mod = if al_truthy(&(head(csp_pr))) {
        tail(csp_pr)
    } else {
        panic!("{}", concat("a64 csp parse: ", tail(csp_pr)))
    };
    let csp_tgt = xa_air_ra_target_a64();
    let csp_mir = xa_be_a64_build_mir(head(xa_air_mod_funcs(csp_mod)), csp_tgt);
    let csp_ra = xa_air_ra_allocate_opts(nth(0, csp_mir), csp_tgt, true);
    let csp_cr = xa_be_a64_compile_mod_opts(csp_mod, HashMap::new(), xa_cmod_new(), None, true);
    let csp_ir = (if al_truthy(&(xa_air_err_p(csp_cr))) { None } else { nth(0, nth(0, tail(csp_cr))) });
    let csp_ok = if (!al_truthy(&(xa_air_err_p(csp_cr)))) {
        if pairp(xa_air_ra_res_save_plan(csp_ra)) {
            if al_truthy(&(xa_be_a64_ir_has_op_p(csp_ir, sym("bl")))) {
                xa_be_a64_ir_has_op_p(csp_ir, sym("stp-off"))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let jtbl_src = string_join(
        vec![
            "(air-module a64_jtbl_mask",
            "(func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
            "(= (x i8) (l.and a (i 128))) (switch x",
            xa_be_a64_jtbl_arms_text(0, 64, "b0", None),
            "(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
            "(block bd () (ret (i 42))))",
            "(func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
            "(= (x i64) (l.and a (i 7))) (switch x",
            xa_be_a64_jtbl_arms_text(0, 8, "b0", None),
            "(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))"
        ],
        " "
    );
    let jt_pr = xa_air_parse_str(jtbl_src);
    let jt_cr = if al_truthy(&(head(jt_pr))) {
        xa_be_a64_compile_mod_opts(tail(jt_pr), HashMap::new(), xa_cmod_new(), None, true)
    } else {
        xa_air_err("jt parse")
    };
    let jt_irs = (if al_truthy(&(xa_air_err_p(jt_cr))) { None } else { nth(0, tail(jt_cr)) });
    let jt_ok = if pairp(jt_irs) {
        if pairp(tail(jt_irs)) {
            if al_truthy(&(xa_be_a64_ir_has_op_p(nth(0, jt_irs), sym("ldr-rx")))) {
                if al_truthy(&(xa_be_a64_ir_has_cmp_i_p(nth(0, jt_irs), 129))) {
                    if al_truthy(&(xa_be_a64_ir_has_op_p(nth(1, jt_irs), sym("ldr-rx")))) {
                        (!(al_truthy(&(xa_be_a64_ir_has_cmp_i_p(nth(1, jt_irs), 8)))))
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
    };
    let fus_src = "(air-module a64_fus_test\n              (func fus_all ((a i64) (b i64) (c i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((a i64) (b i64) (c i64))\n                  (= (lt b1) (l.ult a (i 4)))\n                  (= (cl i64) (l.select lt a (i 4)))\n                  (= (sh i64) (l.shl b (i 5)))\n                  (= (xr i64) (l.xor cl sh))\n                  (= (sh2 i64) (l.shr xr (i 16)))\n                  (= (bf i64) (l.and sh2 (i 127)))\n                  (= (p1 i64) (l.mul a b))\n                  (= (m1 i64) (l.add p1 bf))\n                  (= (p2 i64) (l.mul b c))\n                  (= (m2 i64) (l.sub m1 p2))\n                  (= (ng i64) (l.sub (i 0) m2))\n                  (ret ng))))";
    let fus_pr = xa_air_parse_str(fus_src);
    let fus_cr = if al_truthy(&(head(fus_pr))) {
        xa_be_a64_compile_mod_opts(tail(fus_pr), HashMap::new(), xa_cmod_new(), None, true)
    } else {
        xa_air_err("fus parse")
    };
    let fus_ir = (if al_truthy(&(xa_air_err_p(fus_cr))) { None } else { nth(0, nth(0, tail(fus_cr))) });
    let fus_ok = if (!al_truthy(&(xa_air_err_p(fus_cr)))) {
        if (!(al_truthy(&(xa_be_a64_ir_has_op_p(fus_ir, sym("cset")))))) {
            if al_truthy(&(xa_be_a64_ir_has_op_p(fus_ir, sym("csel")))) {
                if al_truthy(&(xa_be_a64_ir_has_op_p(fus_ir, sym("eor-r-lsl")))) {
                    if al_truthy(&(xa_be_a64_ir_has_op_p(fus_ir, sym("ubfm")))) {
                        if al_truthy(&(xa_be_a64_ir_has_op_p(fus_ir, sym("madd")))) {
                            if al_truthy(&(xa_be_a64_ir_has_op_p(fus_ir, sym("msub")))) {
                                xa_be_a64_ir_has_op_p(fus_ir, sym("neg-r"))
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
    };
    vec![enc_ok, csp_ok, jt_ok, fus_ok]
}

/// Check segment of `xa-be-a64-p4-codegen-selftest`: Peephole unit checks (jump-thread, mov-op/mem fwd, retarget, ubfx, ext-m, tst->tbz, mov...
/// Evaluates bindings `p-out` through `bad-ldp` in order and returns the list (p-out peep-ok peep-snd-ok bad-ldp) consumed by later checks.
// local
fn xa_be_a64_p4_codegen_selftest_peephole_unit_checks_jump() -> Val {
    let p_out = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "p4_fn"],
            vec![sym("mov-rr"), 1, 0],
            vec![sym("and-bm"), 1, 1, 0, 2],
            vec![sym("add-i"), 2, 0, 14],
            vec![sym("add-i"), 2, 0, 14],
            vec![sym("movz"), 16, 6152, 0],
            vec![sym("movz"), 16, 6152, 0],
            vec![sym("ubfm"), 3, 0, 16, 63],
            vec![sym("and-bm"), 3, 3, 0, 6],
            vec![sym("v-smov-b"), 4, 0, 0],
            vec![sym("sbfm"), 4, 4, 0, 7],
            vec![sym("add-i"), 5, 0, 1],
            vec![sym("mov-rr"), 6, 5],
            vec![sym("mov-rr"), 5, 1],
            vec![sym("str-x"), 16, 2, 24],
            vec![sym("str-x"), 4, 2, 40],
            vec![sym("str-x"), 6, 2, 56],
            vec![sym("str-x"), 5, 2, 72],
            vec![sym("tst-bm"), 0, 61, 0],
            vec![sym("bcond"), "eq", 101],
            vec![sym("lbl"), 100],
            vec![sym("b"), 102],
            vec![sym("lbl"), 101],
            vec![sym("stur-q"), 30, 29, -32],
            vec![sym("ldur-q"), 30, 29, -32],
            vec![sym("ldur-q"), 1, 0, 0],
            vec![sym("ldur-q"), 2, 0, 16],
            vec![sym("ldur-x"), 0, 0, 0],
            vec![sym("ldur-x"), 1, 0, 8],
            vec![sym("stur-x"), 1, 2, 8],
            vec![sym("stur-x"), 3, 2, 16],
            vec![sym("add-r"), 7, 0, 1],
            vec![sym("ldur-x"), 7, 7, 0],
            vec![sym("add-r-lsl"), 8, 0, 1, 3],
            vec![sym("ldur-x"), 8, 8, 0],
            vec![sym("mov-rr"), 2, 1],
            vec![sym("cmp-i"), 2, 7],
            vec![sym("bcond"), "eq", 102],
            vec![sym("and-bm"), 2, 2, 0, 2],
            vec![sym("mov-rr"), 16, 2],
            vec![sym("stur-x"), 16, 29, -48],
            vec![sym("lbl"), 102],
            vec![sym("movz"), 0, 7, 0],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let ld65k = reverse(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 65496, 17, None));
    let peep_ok = if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("and-bm"), 1, 0, 0, 2]))) {
        if (xa_be_a64_ir_count_op_loop(p_out, sym("add-i"), 0) == 2) {
            if (xa_be_a64_ir_count_op_loop(p_out, sym("movz"), 0) == 2) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ubfm"), 3, 0, 16, 22]))) {
                    if (!(al_truthy(&(xa_be_a64_ir_has_op_p(p_out, sym("sbfm")))))) {
                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("add-i"), 6, 0, 1]))) {
                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("tbnz"), 0, 3, 102]))) {
                                if (!(al_truthy(&(xa_be_a64_ir_has_op_p(p_out, sym("tst-bm")))))) {
                                    if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ldur-q"), 30, 29, -32]))))) {
                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ldp-q-off"), 1, 2, 0, 0]))) {
                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ldur-x"), 0, 0, 0]))) {
                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ldur-x"), 1, 0, 8]))) {
                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("stp-off"), 1, 3, 2, 1]))) {
                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("stur-x"), 2, 29, -48]))) {
                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ldr-rx"), 7, 0, 1, 0]))) {
                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("ldr-rx"), 8, 0, 1, 1]))) {
                                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("cmp-i"), 1, 7]))) {
                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_out, vec![sym("and-bm"), 2, 1, 0, 2]))) {
                                                                            if (xa_list_len(ld65k) == 2) {
                                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ld65k, vec![sym("add-i12"), 16, 28, 15]))) {
                                                                                    xa_be_a64_ir_has_exact_op_p(ld65k, vec![sym("ldr-x"), 16, 16, 4056])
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
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let p_b_x16 = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "f_bx16"],
            vec![sym("mov-rr"), 16, 1],
            vec![sym("stur-x"), 2, 16, 0],
            vec![sym("b"), 10],
            vec![sym("lbl"), 20],
            vec![sym("ret")],
            vec![sym("lbl"), 10],
            vec![sym("mov-rr"), 0, 16],
            vec![sym("ret")]
        ]
    );
    let p_b_rx17 = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "f_brx17"],
            vec![sym("add-r-lsl"), 17, 20, 3, 3],
            vec![sym("stur-x"), 16, 17, 0],
            vec![sym("b"), 12],
            vec![sym("lbl"), 22],
            vec![sym("ret")],
            vec![sym("lbl"), 12],
            vec![sym("add-i"), 0, 17, 16],
            vec![sym("ret")]
        ]
    );
    let p_ovl_q = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "f_ovlq"],
            vec![sym("stur-q"), 0, 29, -64],
            vec![sym("stur-q"), 1, 29, -72],
            vec![sym("ldur-q"), 0, 29, -64],
            vec![sym("ret")]
        ]
    );
    let p_ovl_x = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "f_ovlx"],
            vec![sym("stur-x"), 0, 29, -16],
            vec![sym("stur-x"), 1, 29, -20],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("ret")]
        ]
    );
    let peep_snd_ok = if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_b_x16, vec![sym("mov-rr"), 16, 1]))) {
        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_b_rx17, vec![sym("add-r-lsl"), 17, 20, 3, 3]))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_ovl_q, vec![sym("ldur-q"), 0, 29, -64]))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(p_ovl_x, vec![sym("ldur-x"), 0, 29, -16]))) {
                    if al_truthy(&(xa_be_a64_ins_fp_below_p(vec![sym("add-r"), 1, 2, 29], -8))) {
                        xa_be_a64_ins_fp_below_p(vec![sym("ldr-rx"), 1, 2, 29, 0], -8)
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
    };
    let bad_ldp = xa_be_a64_check_ir_opts(
        vec![vec![sym("lbl"), "f"], vec![sym("ldp-off"), 1, 1, 29, -2], vec![sym("ret")]],
        None,
        0,
        true
    );
    vec![p_out, peep_ok, peep_snd_ok, bad_ldp]
}

/// Self-test for Round 2 AArch64 encodings, fast bitmask encoder, peephole/liveness DCE/retarget/fusions,
/// 1-apart LDP/STP + xzr STP pairing, isel (`csinc`/`csinv`/`cmp-i12`/`adds-i12`), shared epilogue, and MV clamp fix.
pub fn xa_be_a64_r2_codegen_selftest() -> Val {
    let _exact_armv8_word_encodings_vals = xa_be_a64_r2_codegen_selftest_exact_armv8_word_encodings();
    let enc_ok = head(_exact_armv8_word_encodings_vals);
    let adr_ok = nth(1, _exact_armv8_word_encodings_vals);
    let bm_ok = nth(2, _exact_armv8_word_encodings_vals);
    let r2_p = nth(3, _exact_armv8_word_encodings_vals);
    let peep2_ok = nth(4, _exact_armv8_word_encodings_vals);
    let _full_air_l_compilation_vals = xa_be_a64_r2_codegen_selftest_full_air_l_compilation();
    let ir_isel = head(_full_air_l_compilation_vals);
    let ir_epi = nth(1, _full_air_l_compilation_vals);
    let isel_ok = nth(2, _full_air_l_compilation_vals);
    let bad_aadd = nth(3, _full_air_l_compilation_vals);
    let bad_astr = nth(4, _full_air_l_compilation_vals);
    let bad_cmps = nth(5, _full_air_l_compilation_vals);
    let rev_hp = nth(6, _full_air_l_compilation_vals);
    let rev_fl = nth(7, _full_air_l_compilation_vals);
    let rev_al = nth(8, _full_air_l_compilation_vals);
    let rev_tr = nth(9, _full_air_l_compilation_vals);
    let rev_gc_bl = nth(10, _full_air_l_compilation_vals);
    let rev_gc_tr = nth(11, _full_air_l_compilation_vals);
    let rev_fp_mv = nth(12, _full_air_l_compilation_vals);
    let _g_x29_derived_registers_vals = xa_be_a64_r2_codegen_selftest_x29_derived();
    let rev_fp_sub = head(_g_x29_derived_registers_vals);
    let rev_xzr = nth(1, _g_x29_derived_registers_vals);
    let rev_fp_alias = nth(2, _g_x29_derived_registers_vals);
    let rev_fp_off = nth(3, _g_x29_derived_registers_vals);
    let rev_fp_loop = nth(4, _g_x29_derived_registers_vals);
    let rev_ok = xa_be_a64_r2_codegen_selftest_rev_ok(rev_hp, rev_fl, rev_al, rev_tr, rev_gc_bl, rev_gc_tr, rev_fp_mv, rev_fp_sub, rev_xzr, rev_fp_alias, rev_fp_off, rev_fp_loop);
    if (al_truthy(&(enc_ok)) &&
        al_truthy(&(adr_ok)) &&
        al_truthy(&(bm_ok)) &&
        al_truthy(&(peep2_ok)) &&
        al_truthy(&(isel_ok)) &&
        al_truthy(&(rev_ok)) &&
        head(bad_aadd).is_none() &&
        head(bad_astr).is_none() &&
        head(bad_cmps).is_none()) {
        true
    } else {
        panic!("{}", concat("a64 r2 codegen selftest failed: ", format_sexp(
    vec![
        sym("enc"),
        enc_ok,
        sym("adr"),
        adr_ok,
        sym("bm"),
        bm_ok,
        sym("peep2"),
        peep2_ok,
        sym("isel"),
        isel_ok,
        sym("rev"),
        rev_ok,
        sym("baadd"),
        head(bad_aadd),
        sym("bastr"),
        head(bad_astr),
        sym("bcmps"),
        head(bad_cmps),
        sym("r2-p"),
        r2_p,
        sym("rev-hp"),
        rev_hp,
        sym("rev-fl"),
        rev_fl,
        sym("rev-al"),
        rev_al,
        sym("rev-tr"),
        rev_tr,
        sym("ir-isel"),
        ir_isel,
        sym("ir-epi"),
        ir_epi
    ]
)));
    }
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: Exact ARMv8 word encodings verified against GNU objdump -D -b binary -m aarch64
/// Evaluates bindings `enc-ok` through `peep2-ok` in order and returns the list (enc-ok adr-ok bm-ok r2-p peep2-ok) consumed by later checks.
// local
fn xa_be_a64_r2_codegen_selftest_exact_armv8_word_encodings() -> Val {
    let enc_ok = (
        (xa_be_a64_inst_word(vec![sym("csinc"), 0, 1, 2, "eq"], 0, None) == 2592212000) &&
        (
            (xa_be_a64_inst_word(vec![sym("csinv"), 0, 1, 2, "ne"], 0, None) == 3665956896) &&
            (
                (xa_be_a64_inst_word(vec![sym("csneg"), 0, 1, 1, "ge"], 0, None) == 3665929248) &&
                (
                    (xa_be_a64_inst_word(vec![sym("cmp-i12"), 0, 1], 0, None) == 4047504415) &&
                    (
                        (xa_be_a64_inst_word(vec![sym("cmn-i12"), 0, 1], 0, None) == 2973762591) &&
                        (
                            (xa_be_a64_inst_word(vec![sym("adds-i12"), 0, 1, 1], 0, None) == 2973762592) &&
                            (
                                (xa_be_a64_inst_word(vec![sym("subs-i12"), 0, 1, 1], 0, None) == 4047504416) &&
                                (
                                    (xa_be_a64_inst_word(vec![sym("cmp-r-lsl"), 0, 1, 3], 0, None) == 3942714399) &&
                                    (
                                        (xa_be_a64_inst_word(vec![sym("cmp-r-lsr"), 0, 1, 3], 0, None) == 3946908703) &&
                                        (
                                            (xa_be_a64_inst_word(vec![sym("cmp-r-asr"), 0, 1, 3], 0, None) == 3951103007) &&
                                            (
                                                (xa_be_a64_inst_word(vec![sym("tst-r-lsl"), 0, 1, 3], 0, None) == 3925937183) &&
                                                (
                                                    (xa_be_a64_inst_word(vec![sym("tst-r-lsr"), 0, 1, 3], 0, None) == 3930131487) &&
                                                    (
                                                        (xa_be_a64_inst_word(vec![sym("tst-r-asr"), 0, 1, 3], 0, None) == 3934325791) &&
                                                        (xa_be_a64_inst_word(vec![sym("bic-r"), 0, 1, 2], 0, None) == 2317484064)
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
    );
    let lbls_a = map_put(HashMap::new(), "rt_val_t", cons(4259856, None));
    let w_aldr = xa_be_a64_adrp_ldr_words(0, "rt_val_t", 4194480, lbls_a);
    let w_aadd = xa_be_a64_adrp_add_words(0, "rt_val_t", 5, 4194480, lbls_a);
    let w_astr = xa_be_a64_adrp_str_words(1, 2, "rt_val_t", 4194480, lbls_a);
    let xao_exp = xa_be_a64_xao_widen_ext_bcond(
        vec![
            vec![sym("adr-ldr-x"), 0, "rt_val_t"],
            vec![sym("adr-lbl-add"), 1, "xstr_0", 2],
            vec![sym("adr-str-x"), 3, 4, "rt_val_t"]
        ],
        HashMap::new(),
        None
    );
    let adr_ok = if (head(w_aldr) == 2415919232) {
        if (tail(w_aldr) == 4181723136) {
            if (head(w_aadd) == 2415919232) {
                if (tail(w_aadd) == 2432717824) {
                    if (head(w_astr) == 2415919234) {
                        if (tail(w_astr) == 4177528897) {
                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(xao_exp, vec![sym("adr-lbl"), 0, "rt_val_t"]))) {
                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(xao_exp, vec![sym("ldr-x"), 0, 0, 0]))) {
                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(xao_exp, vec![sym("add-i"), 1, 1, 2]))) {
                                        xa_be_a64_ir_has_exact_op_p(xao_exp, vec![sym("str-x"), 3, 4, 0])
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
    };
    let bm_ok = (
        (xa_be_a64_encode_bitmask(7) == vec![1, 0, 2]) &&
        (
            (xa_be_a64_encode_bitmask(-8) == vec![1, 61, 60]) &&
            (
                (xa_be_a64_encode_bitmask(15) == vec![1, 0, 3]) &&
                (
                    (xa_be_a64_encode_bitmask(-16) == vec![1, 60, 59]) &&
                    (
                        (xa_be_a64_encode_bitmask(255) == vec![1, 0, 7]) &&
                        (
                            (xa_be_a64_encode_bitmask(65535) == vec![1, 0, 15]) &&
                            (
                                (xa_be_a64_encode_bitmask(4294967295) == vec![1, 0, 31]) &&
                                (
                                    (xa_be_a64_encode_bitmask(248) == vec![1, 61, 4]) &&
                                    (
                                        (xa_be_a64_encode_bitmask(-2) == vec![1, 63, 62]) &&
                                        (
                                            (xa_be_a64_encode_bitmask(-65536) == vec![1, 48, 47]) &&
                                            (
                                                xa_be_a64_encode_bitmask(0).is_none() &&
                                                (xa_be_a64_encode_bitmask(-1).is_none() && xa_be_a64_encode_bitmask(5).is_none())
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
    );
    let r2_p = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "r2_fn"],
            vec![sym("add-i"), 9, 0, 99],
            vec![sym("cmp-i"), 1, 0],
            vec![sym("cset"), 10, "lt"],
            vec![sym("neg-r"), 11, 1],
            vec![sym("cmp-i"), 10, 0],
            vec![sym("csel"), 1, 11, 1, "ne"],
            vec![sym("cmp-i"), 2, 0],
            vec![sym("cset"), 12, "gt"],
            vec![sym("add-r"), 2, 2, 12],
            vec![sym("mvn-r"), 13, 3],
            vec![sym("and-r"), 3, 2, 13],
            vec![sym("ubfm"), 4, 1, 61, 60],
            vec![sym("and-bm"), 4, 4, 61, 60],
            vec![sym("ubfm"), 6, 3, 8, 7],
            vec![sym("sbfm"), 6, 6, 56, 63],
            vec![sym("ubfm"), 7, 4, 61, 60],
            vec![sym("cmp-r"), 6, 7],
            vec![sym("bcond"), "eq", 20],
            vec![sym("movz"), 16, 0, 0],
            vec![sym("stur-x"), 16, 29, -16],
            vec![sym("stur-x"), 6, 29, -8],
            vec![sym("ldur-x"), 14, 29, -32],
            vec![sym("add-i"), 0, 4, 1],
            vec![sym("ldur-x"), 15, 29, -24],
            vec![sym("adr-lbl"), 16, "rt_val_t"],
            vec![sym("ldr-x"), 16, 16, 0],
            vec![sym("add-r"), 0, 0, 14],
            vec![sym("add-r"), 0, 0, 15],
            vec![sym("add-r"), 0, 0, 16],
            vec![sym("add-r"), 0, 0, 1],
            vec![sym("add-r"), 0, 0, 2],
            vec![sym("add-r"), 0, 0, 3],
            vec![sym("add-i"), 5, 0, 8],
            vec![sym("stur-x"), 2, 29, -48],
            vec![sym("mov-rr"), 0, 5],
            vec![sym("lbl"), 20],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let r2_haz = xa_be_a64_peep_pair_ldst(
        vec![vec![sym("stur-x"), 16, 29, -8], vec![sym("movz"), 16, 7, 0], vec![sym("stur-x"), 16, 29, -16]],
        None
    );
    let peep2_ok = if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("add-i"), 9, 0, 99]))))) {
        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("add-i"), 0, 0, 8]))) {
            if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("mov-rr"), 0, 5]))))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("csneg"), 1, 1, 1, "ge"]))) {
                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("csinc"), 2, 2, 2, "le"]))) {
                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("bic-r"), 3, 2, 3]))) {
                            if (!(al_truthy(&(xa_be_a64_ir_has_op_p(r2_p, sym("and-bm")))))) {
                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("sbfm"), 6, 3, 0, 7]))) {
                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("cmp-r-lsl"), 6, 4, 3]))) {
                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("stp-off"), 31, 6, 29, -2]))) {
                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("ldp-off"), 14, 15, 29, -4]))) {
                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r2_p, vec![sym("adr-ldr-x"), 16, "rt_val_t"]))) {
                                                    (!(al_truthy(&(xa_be_a64_ir_has_op_p(r2_haz, sym("stp-off"))))))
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
    };
    vec![enc_ok, adr_ok, bm_ok, r2_p, peep2_ok]
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: Full AIR-L compilation checks: cmp-i12/cmn-i12/adds-i12, select->csinc/csinv, shared ep...
/// Evaluates bindings `r2-src` through `rev-fp-mv` in order and returns the list (ir-isel ir-epi isel-ok bad-aadd bad-astr bad-cmps rev-hp rev-fl rev-al rev-tr rev-gc-bl rev-gc-tr rev-fp-mv) consumed by later checks.
// local
fn xa_be_a64_r2_codegen_selftest_full_air_l_compilation() -> Val {
    let r2_src = "(air-module a64_r2_isel\n              (func callee ((x val)) -> (val val)\n                (attrs (effects) (caps))\n                (block entry ((x val)) (ret x x)))\n              (func r2_isel ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c1 b1) (l.eq x (i 4096)))\n                  (= (s1 i64) (l.select c1 y (i 1)))\n                  (= (c2 b1) (l.eq s1 (i -4096)))\n                  (= (s2 i64) (l.select c2 (i -1) s1))\n                  (= ((s3 i64) (ov b1)) (l.add.ovf s2 (i 4096)))\n                  (ret s3)))\n              (func r2_epi ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap) (caps))\n                (block entry ((x val) (n i64))\n                  (= ((r0 val) (r1 val)) (call (sym callee) x))\n                  (= (c1 b1) (l.eq n (i 1)))\n                  (br c1 (b1) (b2)))\n                (block b1 () (ret r0))\n                (block b2 ()\n                  (= (c2 b1) (l.eq n (i 2)))\n                  (br c2 (b3) (b4)))\n                (block b3 () (attrs cold) (ret r1))\n                (block b4 () (attrs cold) (ret x))))";
    let r2_pr = xa_air_parse_str(r2_src);
    let r2_mod = if al_truthy(&(head(r2_pr))) {
        tail(r2_pr)
    } else {
        panic!("{}", concat("r2 parse: ", tail(r2_pr)))
    };
    let r2_fmap = map_put(map_put(map_put(HashMap::new(), "callee", vec!["xfn_callee", "xclo_callee", 1]), "r2_isel", vec!["xfn_r2_isel", "xclo_r2_isel", 2]), "r2_epi", vec!["xfn_r2_epi", "xclo_r2_epi", 2]);
    let r2_cr = xa_be_a64_compile_mod_opts(r2_mod, r2_fmap, xa_cmod_new(), None, true);
    let r2_irs = (if al_truthy(&(xa_air_err_p(r2_cr))) { None } else { nth(0, tail(r2_cr)) });
    let ir_isel = (if pairp(r2_irs) { nth(1, r2_irs) } else { None });
    let ir_epi = (if pairp(r2_irs) { nth(2, r2_irs) } else { None });
    let isel_ok = if (!al_truthy(&(xa_air_err_p(r2_cr)))) {
        if al_truthy(&(xa_be_a64_ir_has_op_p(ir_isel, sym("cmp-i12")))) {
            if al_truthy(&(xa_be_a64_ir_has_op_p(ir_isel, sym("cmn-i12")))) {
                if al_truthy(&(xa_be_a64_ir_has_op_p(ir_isel, sym("adds-i12")))) {
                    if al_truthy(&(xa_be_a64_ir_has_op_p(ir_isel, sym("csinc")))) {
                        if al_truthy(&(xa_be_a64_ir_has_op_p(ir_isel, sym("csinv")))) {
                            (
                                (xa_be_a64_ir_count_op_loop(ir_epi, sym("ret"), 0) == 1) &&
                                (xa_be_a64_ir_count_op_loop(ir_epi, sym("csel"), 0) == 1)
                            )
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
    };
    let bad_aadd = xa_be_a64_check_ir_opts(
        vec![vec![sym("lbl"), "f"], vec![sym("adr-lbl-add"), 0, "xstr_0", 8], vec![sym("ret")]],
        None,
        0,
        true
    );
    let bad_astr = xa_be_a64_check_ir_opts(
        vec![vec![sym("lbl"), "f"], vec![sym("adr-str-x"), 1, 1, "rt_val_t"], vec![sym("ret")]],
        None,
        0,
        true
    );
    let bad_cmps = xa_be_a64_check_ir_opts(
        vec![vec![sym("lbl"), "f"], vec![sym("cmp-r-lsl"), 0, 1, 64], vec![sym("ret")]],
        None,
        0,
        true
    );
    let rev_hp = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_hp"],
            vec![sym("add-i"), 27, 27, 24],
            vec![sym("mov-rr"), 0, 27],
            vec![sym("add-i"), 26, 26, 16],
            vec![sym("ldr-x"), 1, 26, 0],
            vec![sym("bl"), "rt_gc_run"],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fl = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fl"],
            vec![sym("cmp-i"), 0, 1],
            vec![sym("cset"), 2, "eq"],
            vec![sym("cmp-i"), 2, 0],
            vec![sym("csel"), 1, 3, 4, "ne"],
            vec![sym("lbl"), 10],
            vec![sym("bcond"), "eq", 10],
            vec![sym("mov-rr"), 0, 1],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_al = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_al"],
            vec![sym("adr-lbl"), 0, "rt_gc_run"],
            vec![sym("ldr-x"), 0, 0, 0],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_tr = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_tr"],
            vec![sym("adr-lbl"), 16, 10],
            vec![sym("str-x"), 16, 28, 208],
            vec![sym("add-i"), 19, 0, 5],
            vec![sym("b"), "rt_err_type"],
            vec![sym("lbl"), 10],
            vec![sym("mov-rr"), 0, 19],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_gc_bl = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_gc_bl"],
            vec![sym("movz"), 19, 7, 0],
            vec![sym("movz"), 20, 7, 0],
            vec![sym("bl"), "rt_arena_exit"],
            vec![sym("ldp-off"), 19, 20, 29, -4],
            vec![sym("mov-rr"), 31, 29],
            vec![sym("ldp-post"), 29, 30, 31, 2],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_gc_tr = xa_be_a64_peephole(vec![vec![sym("lbl"), "rev_gc_tr"], vec![sym("movz"), 21, 7, 0], vec![sym("b"), "rt_err_type"]]);
    let rev_fp_mv = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_mv"],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("mov-rr"), 2, 29],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 2, -16],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    vec![
        ir_isel,
        ir_epi,
        isel_ok,
        bad_aadd,
        bad_astr,
        bad_cmps,
        rev_hp,
        rev_fl,
        rev_al,
        rev_tr,
        rev_gc_bl,
        rev_gc_tr,
        rev_fp_mv
    ]
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: (g) x29-derived registers (rev-4 R10 LOW-1): a store through a copy/offset of x29 made...
/// Evaluates bindings `rev-fp-sub` through `rev-fp-loop` in order and returns the list (rev-fp-sub rev-xzr rev-fp-alias rev-fp-off rev-fp-loop) consumed by later checks.
// local
fn xa_be_a64_r2_codegen_selftest_x29_derived() -> Val {
    let rev_fp_sub = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_sub"],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("subs-i"), 2, 29, 16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 2, 0],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_xzr = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_xzr"],
            vec![sym("ubfm"), 1, 0, 61, 60],
            vec![sym("and-bm"), 31, 1, 61, 60],
            vec![sym("mov-rr"), 0, 1],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_alias = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_alias"],
            vec![sym("mov-rr"), 2, 29],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 2, -16],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_off = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_off"],
            vec![sym("sub-i"), 2, 29, 16],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 2, 0],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_loop = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_loop"],
            vec![sym("movz"), 19, 0, 0],
            vec![sym("lbl"), 13],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 19, -16],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("mov-rr"), 19, 29],
            vec![sym("cbnz"), 0, 13],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    vec![rev_fp_sub, rev_xzr, rev_fp_alias, rev_fp_off, rev_fp_loop]
}

/// Check segment of `xa-be-a64-r2-codegen-selftest`: indirect entries: a `br` target (non-local label) and an address-taken catch handler en...
/// Evaluates bindings `rev-fp-esc` through `rev-ok` in order and returns `rev-ok`.
// local
fn xa_be_a64_r2_codegen_selftest_rev_ok(rev_hp: Val, rev_fl: Val, rev_al: Val, rev_tr: Val, rev_gc_bl: Val, rev_gc_tr: Val, rev_fp_mv: Val, rev_fp_sub: Val, rev_xzr: Val, rev_fp_alias: Val, rev_fp_off: Val, rev_fp_loop: Val) -> Val {
    let rev_fp_esc = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_esc"],
            vec![sym("sub-i"), 2, 29, 16],
            vec![sym("str-x"), 2, 5, 0],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("ldr-x"), 4, 5, 0],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 4, 0],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_cs = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_cs"],
            vec![sym("mov-rr"), 19, 29],
            vec![sym("bl"), "rt_fp_any"],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 19, -16],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_br = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_br"],
            vec![sym("mov-rr"), 19, 29],
            vec![sym("ldr-x"), 16, 28, 8],
            vec![sym("br"), 16],
            vec![sym("lbl"), "rev_fp_br_t"],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 19, -16],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_catch = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_catch"],
            vec![sym("mov-rr"), 19, 29],
            vec![sym("adr-lbl"), 0, ".Lrev_fp_h"],
            vec![sym("bl"), "rt_fp_try"],
            vec![sym("b"), ".Lrev_fp_out"],
            vec![sym("lbl"), ".Lrev_fp_h"],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("stur-x"), 3, 19, -16],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("lbl"), ".Lrev_fp_out"],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_fp_alloca = xa_be_a64_peephole_ex(
        vec![
            vec![sym("lbl"), "rev_fp_alloca"],
            vec![sym("sub-i"), 2, 29, 128],
            vec![sym("sub-i"), 4, 29, 16],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("str-x"), 3, 2, 0],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("stur-x"), 3, 4, -8],
            vec![sym("ldur-x"), 5, 29, -16],
            vec![sym("add-r"), 0, 0, 5],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ],
        -64,
        true
    );
    let rev_fp_heap = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "rev_fp_heap"],
            vec![sym("sub-i12"), 17, 29, 1],
            vec![sym("stur-x"), 6, 17, -16],
            vec![sym("add-i"), 17, 5, 8],
            vec![sym("movz"), 1, 11, 0],
            vec![sym("stur-x"), 1, 29, -16],
            vec![sym("movz"), 3, 22, 0],
            vec![sym("str-x"), 3, 17, 0],
            vec![sym("str-x"), 3, 7, 8],
            vec![sym("ldur-x"), 0, 29, -16],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let rev_ok = if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_hp, vec![sym("add-i"), 27, 27, 24]))) {
        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_hp, vec![sym("mov-rr"), 0, 27]))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_hp, vec![sym("add-i"), 26, 26, 16]))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fl, vec![sym("cmp-i"), 2, 0]))) {
                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fl, vec![sym("cset"), 2, "eq"]))) {
                        if (!al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_gc_run")))) {
                            if (!al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_gc_entry")))) {
                                if (!al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_cli_file_arg")))) {
                                    if (!al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_val_to_i64")))) {
                                        if al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_val_t"))) {
                                            if al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_val_empty_str"))) {
                                                if al_truthy(&(xa_be_a64_peep_aligned8_lbl_p("rt_cli_argc"))) {
                                                    if (!(al_truthy(&(xa_be_a64_ir_has_op_p(rev_al, sym("adr-ldr-x")))))) {
                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_al, vec![sym("adr-lbl"), 0, "rt_gc_run"]))) {
                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_tr, vec![sym("add-i"), 19, 0, 5]))) {
                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_gc_bl, vec![sym("movz"), 19, 7, 0]))) {
                                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_gc_bl, vec![sym("movz"), 20, 7, 0]))) {
                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_gc_tr, vec![sym("movz"), 21, 7, 0]))) {
                                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_mv, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_sub, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                    if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_xzr, vec![sym("mov-rr"), 31, 1]))))) {
                                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_alias, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_off, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_loop, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_esc, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_cs, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_br, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_catch, vec![sym("ldur-x"), 0, 29, -16]))) {
                                                                                                                    if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_alloca, vec![sym("ldur-x"), 0, 29, -16]))))) {
                                                                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_alloca, vec![sym("ldur-x"), 5, 29, -16]))) {
                                                                                                                            (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(rev_fp_heap, vec![sym("ldur-x"), 0, 29, -16])))))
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
    };
    rev_ok
}

/// Unit & adversarial regression tests for Round 3 AArch64 codegen: callee-saved remapping + frameless leaf recovery,
/// early-exit shrink-wrapping (with BTBL trap framing & swap hazard rejection), tbz/tbnz #63, ubfx/sbfx, LHS shift-cmp,
/// narrow-load boxed char cmp, spilled-base ldr-rx/str-rx, trap DCE, rt_tail_guard_chk x11 liveness, and dup mvclr removal.
pub fn xa_be_a64_r3_codegen_selftest() -> Val {
    let _peephole_round_3_cmp_vals = xa_be_a64_r3_codegen_selftest_peephole_round_3_cmp();
    let r3_p = head(_peephole_round_3_cmp_vals);
    let peep3_ok = nth(1, _peephole_round_3_cmp_vals);
    let fr_unc = nth(2, _peephole_round_3_cmp_vals);
    let rcs_leaf = nth(3, _peephole_round_3_cmp_vals);
    let rcs_ok = nth(4, _peephole_round_3_cmp_vals);
    let fr_cnt = nth(5, _peephole_round_3_cmp_vals);
    let sw_out = nth(6, _peephole_round_3_cmp_vals);
    let sw_haz = nth(7, _peephole_round_3_cmp_vals);
    let sw_ok = xa_be_a64_r3_codegen_selftest_sw_ok(fr_unc, fr_cnt, sw_out, sw_haz);
    let _full_air_l_compilation_vals = xa_be_a64_r3_codegen_selftest_full_air_l_compilation(fr_cnt);
    let ir_r3 = head(_full_air_l_compilation_vals);
    let isel3_ok = nth(1, _full_air_l_compilation_vals);
    let mv3_ok = nth(2, _full_air_l_compilation_vals);
    if (al_truthy(&(peep3_ok)) &&
        al_truthy(&(rcs_ok)) &&
        al_truthy(&(sw_ok)) &&
        al_truthy(&(isel3_ok)) &&
        al_truthy(&(mv3_ok))) {
        true
    } else {
        panic!("{}", concat("a64 r3 codegen selftest failed: ", format_sexp(
    vec![
        sym("peep3"),
        peep3_ok,
        sym("rcs"),
        rcs_ok,
        sym("sw"),
        sw_ok,
        sym("isel3"),
        isel3_ok,
        sym("mv3"),
        mv3_ok,
        sym("r3-p"),
        r3_p,
        sym("rcs-leaf"),
        rcs_leaf,
        sym("sw-out"),
        sw_out,
        sym("sw-haz"),
        sw_haz,
        sym("ir-r3"),
        ir_r3
    ]
)));
    }
}

/// Check segment of `xa-be-a64-r3-codegen-selftest`: Peephole Round 3: cmp-i 0 + b.lt/b.ge -> tbnz/tbz #63, 1-bit and-bm+cbz -> tbz,
/// Evaluates bindings `r3-p` through `sw-haz` in order and returns the list (r3-p peep3-ok fr-unc rcs-leaf rcs-ok fr-cnt sw-out sw-haz) consumed by later checks.
// local
fn xa_be_a64_r3_codegen_selftest_peephole_round_3_cmp() -> Val {
    let r3_p = xa_be_a64_peephole(
        vec![
            vec![sym("lbl"), "r3_fn"],
            vec![sym("cmp-i"), 0, 0],
            vec![sym("bcond"), "lt", 10],
            vec![sym("and-bm"), 4, 1, 62, 0],
            vec![sym("cbz"), 4, 10],
            vec![sym("and-bm"), 5, 2, 0, 10],
            vec![sym("ubfm"), 2, 5, 10, 63],
            vec![sym("ubfm"), 6, 3, 48, 47],
            vec![sym("sbfm"), 3, 6, 24, 63],
            vec![sym("ubfm"), 7, 1, 61, 60],
            vec![sym("cmp-r"), 7, 2],
            vec![sym("bcond"), "lt", 10],
            vec![sym("ldr-rb"), 8, 1, 2, 0],
            vec![sym("ubfm"), 8, 8, 61, 60],
            vec![sym("cmp-i"), 8, 736],
            vec![sym("bcond"), "eq", 20],
            vec![sym("mov-rr"), 9, 0],
            vec![sym("bl"), "rt_err_pair"],
            vec![sym("brk"), 0],
            vec![sym("lbl"), 10],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("add-r"), 0, 2, 3],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")],
            vec![sym("lbl"), 20],
            vec![sym("movz"), 11, 5, 0],
            vec![sym("bl"), "rt_tail_guard_chk"],
            vec![sym("str-x"), 31, 28, 224],
            vec![sym("ret")]
        ]
    );
    let peep3_ok = if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("tbnz"), 0, 63, 10]))) {
        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("tbz"), 1, 2, 10]))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("ubfm"), 2, 2, 10, 10]))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("sbfm"), 3, 3, 8, 47]))) {
                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("cmp-r-lsl"), 2, 1, 3]))) {
                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("bcond"), "gt", 10]))) {
                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("cmp-i"), 8, 92]))) {
                                if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("mov-rr"), 9, 0]))))) {
                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(r3_p, vec![sym("movz"), 11, 5, 0]))) {
                                        (xa_be_a64_ir_count_op_loop(r3_p, sym("str-x"), 0) == 2)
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
    };
    let fr_unc = vec![
        sym("a64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        vec!["x19"],
        vec![cons("x19", -16)],
        vec![cons("x23", -24)],
        None,
        HashMap::new(),
        -48,
        -64,
        -80,
        -96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        32,
        HashMap::new()
    ];
    let ir_leaf_cs = vec![
        vec![sym("lbl"), "r3_leaf"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 32],
        vec![sym("stur-x"), 31, 29, -8],
        vec![sym("stp-off"), 23, 19, 29, -3],
        vec![sym("mov-rr"), 19, 0],
        vec![sym("add-i"), 23, 1, 5],
        vec![sym("cbz"), 19, 10],
        vec![sym("add-r"), 0, 19, 23],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 23, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("bl"), "rt_err_type"],
        vec![sym("brk"), 0]
    ];
    let rcs_leaf = xa_be_a64_remap_callee_saved(ir_leaf_cs, fr_unc, None, None, HashMap::new());
    let ir_catch_cs = vec![
        vec![sym("lbl"), "r3_catch"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 32],
        vec![sym("stur-x"), 31, 29, -8],
        vec![sym("stp-off"), 23, 19, 29, -3],
        vec![sym("adr-lbl"), 16, 10],
        vec![sym("str-x"), 16, 28, 208],
        vec![sym("mov-rr"), 19, 0],
        vec![sym("add-i"), 23, 1, 5],
        vec![sym("add-r"), 0, 19, 23],
        vec![sym("lbl"), 10],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 23, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let rcs_catch = xa_be_a64_remap_callee_saved(ir_catch_cs, fr_unc, None, None, HashMap::new());
    let rcs_ok = if (!(al_truthy(&(xa_be_a64_ir_has_op_p(rcs_leaf, sym("stp-off")))))) {
        if (!(al_truthy(&(xa_be_a64_ir_has_op_p(rcs_leaf, sym("ldp-off")))))) {
            if (!(al_truthy(&(xa_be_a64_ir_has_op_p(rcs_leaf, sym("ldp-post")))))) {
                if (!al_truthy(&(xa_be_a64_ir_uses_neg_fp_p(rcs_leaf)))) {
                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(rcs_leaf, vec![sym("stp-pre"), 29, 30, 31, -2]))) {
                        if al_truthy(&(head(xa_be_a64_check_ir_opts(rcs_leaf, None, 0, None)))) {
                            if al_truthy(&(xa_be_a64_ir_has_op_p(rcs_catch, sym("stp-off")))) {
                                xa_be_a64_ir_has_op_p(rcs_catch, sym("ldp-off"))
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
    };
    let fr_cnt = vec![
        sym("a64-frame"),
        true,
        None,
        2,
        0,
        3,
        2,
        vec!["x19", "x20"],
        None,
        None,
        None,
        HashMap::new(),
        -48,
        -64,
        -80,
        -96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        32,
        HashMap::new()
    ];
    let ir_sw_in = vec![
        vec![sym("lbl"), "r3_sw"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 48],
        vec![sym("movz"), 16, 3, 0],
        vec![sym("stur-x"), 16, 29, -8],
        vec![sym("stp-off"), 20, 19, 29, -3],
        vec![sym("movz"), 16, 7, 0],
        vec![sym("stur-x"), 16, 29, -32],
        vec![sym("tst-bm"), 0, 0, 2],
        vec![sym("bcond"), "ne", 10],
        vec![sym("mov-rr"), 19, 0],
        vec![sym("mov-rr"), 20, 1],
        vec![sym("cbz"), 19, 20],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("add-r"), 0, 0, 20],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("mov-rr"), 0, 20],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("bl"), "rt_err_type"],
        vec![sym("brk"), 0]
    ];
    let sw_out = head(xa_be_a64_shrink_wrap(ir_sw_in, fr_cnt, None, None, xa_cmod_new()));
    let ir_sw_haz = vec![
        vec![sym("lbl"), "r3_swhaz"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 32],
        vec![sym("stur-x"), 31, 29, -8],
        vec![sym("stp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 19, 0],
        vec![sym("mov-rr"), 20, 1],
        vec![sym("cbz"), 2, 20],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("mov-rr"), 0, 20],
        vec![sym("add-r"), 0, 0, 19],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let sw_haz = head(xa_be_a64_shrink_wrap(ir_sw_haz, fr_unc, true, None, xa_cmod_new()));
    vec![r3_p, peep3_ok, fr_unc, rcs_leaf, rcs_ok, fr_cnt, sw_out, sw_haz]
}

/// Check segment of `xa-be-a64-r3-codegen-selftest`: Regression #1: multi-insn movz/movk x16 entry constant MUST NOT split across prologue
/// Evaluates bindings `ir-sw-x16a` through `sw-ok` in order and returns `sw-ok`.
// local
fn xa_be_a64_r3_codegen_selftest_sw_ok(fr_unc: Val, fr_cnt: Val, sw_out: Val, sw_haz: Val) -> Val {
    let ir_sw_x16a = vec![
        vec![sym("lbl"), "r3_sw_x16a"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 32],
        vec![sym("stur-x"), 31, 29, -8],
        vec![sym("stp-off"), 20, 19, 29, -3],
        vec![sym("movz"), 16, 46080, 0],
        vec![sym("movk"), 16, 37282, 1],
        vec![sym("cmp-r"), 0, 16],
        vec![sym("bcond"), "eq", 20],
        vec![sym("movz"), 16, 1, 0],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("movz"), 0, 6216, 0],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let sw_x16a = head(xa_be_a64_shrink_wrap(ir_sw_x16a, fr_unc, None, None, xa_cmod_new()));
    let ir_sw_x16b = vec![
        vec![sym("lbl"), "r3_sw_x16b"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 48],
        vec![sym("movz"), 16, 3, 0],
        vec![sym("stur-x"), 16, 29, -8],
        vec![sym("stp-off"), 20, 19, 29, -3],
        vec![sym("movz"), 16, 7, 0],
        vec![sym("stur-x"), 16, 29, -32],
        vec![sym("mul"), 3, 0, 16],
        vec![sym("cmp-i"), 3, 168],
        vec![sym("bcond"), "eq", 20],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("movz"), 0, 7992, 0],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let sw_x16b = head(xa_be_a64_shrink_wrap(ir_sw_x16b, fr_cnt, None, None, xa_cmod_new()));
    let ir_sw_x16c = vec![
        vec![sym("lbl"), "r3_sw_x16c"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 48],
        vec![sym("movz"), 16, 3, 0],
        vec![sym("stur-x"), 16, 29, -8],
        vec![sym("stp-off"), 20, 19, 29, -3],
        vec![sym("movz"), 16, 7, 0],
        vec![sym("stur-x"), 16, 29, -32],
        vec![sym("cbz"), 0, 20],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ldp-off"), 20, 19, 29, -3],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let sw_x16c = head(xa_be_a64_shrink_wrap(ir_sw_x16c, fr_cnt, None, None, xa_cmod_new()));
    let ir_sw_x17a = vec![
        vec![sym("lbl"), "r15_sw_x17a"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 32],
        vec![sym("movz"), 16, 3, 0],
        vec![sym("movz"), 17, 7, 0],
        vec![sym("stp-off"), 17, 16, 29, -2],
        vec![sym("stp-off"), 17, 17, 29, -4],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("csel"), 0, 2, 17, "gt"],
        vec![sym("cbz"), 1, 20],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let sw_x17a = head(xa_be_a64_shrink_wrap(ir_sw_x17a, fr_cnt, None, None, xa_cmod_new()));
    let ir_sw_x17b = vec![
        vec![sym("lbl"), "r15_sw_x17b"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 32],
        vec![sym("movz"), 16, 3, 0],
        vec![sym("movz"), 17, 7, 0],
        vec![sym("stp-off"), 17, 16, 29, -2],
        vec![sym("stp-off"), 17, 17, 29, -4],
        vec![sym("cbz"), 0, 20],
        vec![sym("bl"), "rt_alloc"],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("mov-rr"), 0, 17],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("mov-rr"), 31, 29],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("ret")]
    ];
    let sw_x17b = head(xa_be_a64_shrink_wrap(ir_sw_x17b, fr_cnt, None, None, xa_cmod_new()));
    let scm_adj_ir = vec![
        vec![sym("lbl"), "f"],
        vec![sym("cbz"), 0, 100],
        vec![sym("mov-rr"), 5, 3],
        vec![sym("cbnz"), 1, 200],
        vec![sym("movz"), 5, 0, 0],
        vec![sym("add-r"), 0, 5, 5],
        vec![sym("ret")],
        vec![sym("lbl"), 100],
        vec![sym("lbl"), 200],
        vec![sym("add-r"), 0, 5, 0],
        vec![sym("ret")]
    ];
    let scm_adj_out = xa_be_a64_peep_sink_cold_mov(scm_adj_ir);
    let scm_ok_ir = vec![
        vec![sym("lbl"), "f"],
        vec![sym("mov-rr"), 5, 3],
        vec![sym("cbnz"), 1, 200],
        vec![sym("movz"), 5, 0, 0],
        vec![sym("add-r"), 0, 5, 5],
        vec![sym("ret")],
        vec![sym("lbl"), 200],
        vec![sym("add-r"), 0, 5, 0],
        vec![sym("ret")]
    ];
    let scm_ok_out = xa_be_a64_peep_sink_cold_mov(scm_ok_ir);
    let sw_ok = if (xa_be_a64_ir_index_exact(sw_out, vec![sym("tst-bm"), 0, 0, 2], 0) < xa_be_a64_ir_index_exact(sw_out, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) {
        if (xa_be_a64_ir_index_exact(sw_out, vec![sym("cbz"), 0, nth(2, nth(5, sw_out))], 0) < xa_be_a64_ir_index_exact(sw_out, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) {
            if al_truthy(&(head(xa_be_a64_check_ir_opts(sw_out, true, 3, None)))) {
                if (xa_be_a64_ir_index_exact(sw_haz, vec![sym("cbz"), 2, 20], 0) > xa_be_a64_ir_index_exact(sw_haz, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) {
                    if (xa_be_a64_ir_index_exact(sw_x16a, vec![sym("movz"), 16, 46080, 0], 0) < xa_be_a64_ir_index_exact(sw_x16a, vec![sym("movk"), 16, 37282, 1], 0)) {
                        if al_truthy(&(head(xa_be_a64_check_ir_opts(sw_x16a, None, 0, None)))) {
                            (
                                (xa_be_a64_ir_index_exact(sw_x16b, vec![sym("mul"), 3, 0, 16], 0) > xa_be_a64_ir_index_exact(sw_x16b, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) &&
                                (
                                    (xa_be_a64_ir_index_exact(sw_x16c, vec![sym("cbz"), 0, 20], 0) > xa_be_a64_ir_index_exact(sw_x16c, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) &&
                                    (
                                        (xa_be_a64_ir_index_exact(sw_x17a, vec![sym("csel"), 0, 2, 17, "gt"], 0) > xa_be_a64_ir_index_exact(sw_x17a, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) &&
                                        (
                                            (xa_be_a64_ir_index_exact(sw_x17b, vec![sym("cbz"), 0, 20], 0) > xa_be_a64_ir_index_exact(sw_x17b, vec![sym("stp-pre"), 29, 30, 31, -2], 0)) &&
                                            (
                                                (scm_adj_out == scm_adj_ir) &&
                                                (scm_ok_out == vec![
                                                    vec![sym("lbl"), "f"],
                                                    vec![sym("cbnz"), 1, 200],
                                                    vec![sym("movz"), 5, 0, 0],
                                                    vec![sym("add-r"), 0, 5, 5],
                                                    vec![sym("ret")],
                                                    vec![sym("lbl"), 200],
                                                    vec![sym("mov-rr"), 5, 3],
                                                    vec![sym("add-r"), 0, 5, 0],
                                                    vec![sym("ret")]
                                                ])
                                            )
                                        )
                                    )
                                )
                            )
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
    };
    sw_ok
}

/// Check segment of `xa-be-a64-r3-codegen-selftest`: Full AIR-L compilation checks: sign-bit tbnz #63, and+shr -> ubfx, shl+sar -> sbfx, shi...
/// Evaluates bindings `r3-src` through `mv3-ok` in order and returns the list (ir-r3 isel3-ok mv3-ok) consumed by later checks.
// local
fn xa_be_a64_r3_codegen_selftest_full_air_l_compilation(fr_cnt: Val) -> Val {
    let r3_src = "(air-module a64_r3_isel\n              (func r3_sign ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x (i 0)))\n                  (br c (neg) (pos)))\n                (block neg () (ret y))\n                (block pos ()\n                  (= (a i64) (l.and x (i 2047)))\n                  (= (u i64) (l.shr a (i 10)))\n                  (= (s1 i64) (l.shl y (i 16)))\n                  (= (s2 i64) (l.sar s1 (i 24)))\n                  (= (r i64) (l.add u s2))\n                  (= (sh i64) (l.shl r (i 3)))\n                  (= (c2 b1) (l.lt sh x))\n                  (br c2 (lo) (hi)))\n                (block lo () (ret r))\n                (block hi () (ret x))))";
    let r3_pr = xa_air_parse_str(r3_src);
    let r3_mod = if al_truthy(&(head(r3_pr))) {
        tail(r3_pr)
    } else {
        panic!("{}", concat("r3 parse: ", tail(r3_pr)))
    };
    let r3_fmap = map_put(HashMap::new(), "r3_sign", vec!["xfn_r3_sign", "xclo_r3_sign", 2]);
    let r3_cr = xa_be_a64_compile_mod_opts(r3_mod, r3_fmap, xa_cmod_new(), None, true);
    let ir_r3 = (if al_truthy(&(xa_air_err_p(r3_cr))) { None } else { nth(0, nth(0, tail(r3_cr))) });
    let isel3_ok = if (!al_truthy(&(xa_air_err_p(r3_cr)))) {
        if al_truthy(&(al_or(xa_be_a64_ir_has_op_p(ir_r3, sym("tbnz")), || xa_be_a64_ir_has_op_p(ir_r3, sym("tbz"))))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ir_r3, vec![sym("ubfm"), 2, 0, 10, 10]))) {
                if al_truthy(&(xa_be_a64_ir_has_op_p(ir_r3, sym("sbfm")))) {
                    if al_truthy(&(xa_be_a64_ir_has_op_p(ir_r3, sym("cmp-r-lsl")))) {
                        (
                            (xa_be_a64_rt_fixed_arity_1("rt_b_cons") == 2) &&
                            (
                                (xa_be_a64_rt_fixed_arity_1("rt_b_self") == 0) &&
                                (
                                    (xa_be_a64_rt_fixed_arity_1("rt_jit_invoke_tramp") == 7) &&
                                    (
                                        (xa_be_a64_rt_fixed_arity_1("rt_b_bytes_find_non_ascii") == 2) &&
                                        (xa_be_a64_rt_fixed_arity_1("rt_unknown_xyz") == -1)
                                    )
                                )
                            )
                        )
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
    };
    let mv_dead_ir = reverse(
        nth(
            0,
            xa_be_a64_emit_mv_gpr_recv_core(
                vec!["x0", "x1", "x2"],
                vec![cons(sym("gpr"), 0), cons(sym("gpr"), 1), cons(sym("gpr"), 2)],
                vec![true, None, None],
                fr_cnt,
                None,
                vec![None, None, xa_cmod_new()]
            )
        )
    );
    let mv_live_ir = reverse(
        nth(
            0,
            xa_be_a64_emit_mv_gpr_recv_core(
                vec!["x0", "x1", "x2"],
                vec![cons(sym("gpr"), 0), cons(sym("gpr"), 1), cons(sym("gpr"), 2)],
                vec![true, true, None],
                fr_cnt,
                None,
                vec![None, None, xa_cmod_new()]
            )
        )
    );
    let mv3_ok = if (!(al_truthy(&(xa_be_a64_ir_has_op_p(mv_dead_ir, sym("ldp-off")))))) {
        if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(mv_dead_ir, vec![sym("ldr-x"), 16, 28, 224]))))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(mv_dead_ir, vec![sym("str-x"), 31, 28, 224]))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(mv_live_ir, vec![sym("ldp-off"), 17, 16, 28, 27]))) {
                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(mv_live_ir, vec![sym("ccmp-i"), 17, 1, 4, "eq"]))) {
                        (!(al_truthy(&(xa_be_a64_ir_has_op_p(mv_live_ir, sym("bcond"))))))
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
    };
    vec![ir_r3, isel3_ok, mv3_ok]
}

/// Exercise late branch, addressing, and frame peepholes and their rejection cases.
pub fn xa_be_a64_r5_local_peep_selftest() -> Val {
    let loop_ir = vec![
        vec![sym("lbl"), "fn"],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("lbl"), 10],
        vec![sym("cmp-i"), 0, 3],
        vec![sym("bcond"), "ge", 12],
        vec![sym("lbl"), 11],
        vec![sym("add-i"), 0, 0, 1],
        vec![sym("b"), 10],
        vec![sym("lbl"), 12],
        vec![sym("ret")]
    ];
    let loop_out = vec![
        vec![sym("lbl"), "fn"],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("b"), 10],
        vec![sym("lbl"), 11],
        vec![sym("add-i"), 0, 0, 1],
        vec![sym("lbl"), 10],
        vec![sym("cmp-i"), 0, 3],
        vec![sym("bcond"), "lt", 11],
        vec![sym("lbl"), 12],
        vec![sym("ret")]
    ];
    let no_rotate = vec![
        vec![sym("lbl"), "fn"],
        vec![sym("lbl"), 10],
        vec![sym("cbz"), 3, 12],
        vec![sym("lbl"), 11],
        vec![sym("align8")],
        vec![sym("b"), 10],
        vec![sym("lbl"), 12],
        vec![sym("ret")]
    ];
    let adr = vec![sym("add-r-lsl"), 13, 8, 12, 3];
    let mid = vec![sym("ldr-rx"), 14, 9, 12, 0];
    let mem = vec![sym("stur-x"), 14, 13, 0];
    let store_ir = vec![
        vec![sym("stur-x"), 0, 29, -16],
        vec![sym("ldur-x"), 0, 29, -16],
        vec![sym("stp-off"), 1, 2, 29, -4],
        vec![sym("ldur-x"), 2, 29, -24],
        vec![sym("lbl"), 1],
        vec![sym("ldur-x"), 1, 29, -32],
        vec![sym("ret")]
    ];
    let store_out = vec![
        vec![sym("stur-x"), 0, 29, -16],
        vec![sym("stp-off"), 1, 2, 29, -4],
        vec![sym("lbl"), 1],
        vec![sym("ldur-x"), 1, 29, -32],
        vec![sym("ret")]
    ];
    let wide = reverse(nth(0, xa_be_a64_init_nil_slots(0, 10, vec![None, None, None])));
    let wide_edge = reverse(nth(0, xa_be_a64_init_nil_slots(119, 127, vec![None, None, None])));
    if (xa_be_a64_peep_rotate_loops(loop_ir, None) == loop_out) {
        if (xa_be_a64_peep_rotate_loops(no_rotate, None) == no_rotate) {
            if (xa_be_a64_peep_branch_select(
                    vec![sym("bcond"), "eq", 12],
                    vec![vec![sym("add-i"), 0, 1, 1], vec![sym("lbl"), 12]],
                    12
                ) == vec![sym("csinc"), 0, 0, 1, "eq"]) {
                if (xa_be_a64_peep_branch_select(
                        vec![sym("bcond"), "ne", 12],
                        vec![vec![sym("movn"), 2, 0, 0], vec![sym("lbl"), 12]],
                        12
                    ) == vec![sym("csinv"), 2, 2, 31, "ne"]) {
                    if (xa_be_a64_peep_branch_select(
                            vec![sym("bcond"), "eq", 12],
                            vec![vec![sym("mov-rr"), 0, 31], vec![sym("lbl"), 12]],
                            12
                        )).is_none() {
                        if (xa_be_a64_peep_branch_select(
                                vec![sym("bcond"), "eq", 12],
                                vec![vec![sym("lbl"), 11], vec![sym("mov-rr"), 0, 1], vec![sym("lbl"), 12]],
                                12
                            )).is_none() {
                            if (xa_be_a64_peep_bwd_fold_addr_middle(adr, mid, mem, 0) == vec![sym("str-rx"), 14, 8, 12, 1]) {
                                if (xa_be_a64_peep_bwd_fold_addr_middle(adr, vec![sym("ldr-rx"), 8, 9, 12, 0], mem, 0)).is_none() {
                                    if (xa_be_a64_peep_bwd_fold_addr_middle(adr, vec![sym("ldr-rx"), 14, 9, 13, 0], mem, 0)).is_none() {
                                        if (xa_be_a64_peep_bwd_fold_addr_middle(adr, mid, mem, xa_be_a64_peep_gbit(13))).is_none() {
                                            if (xa_be_a64_peep_final_reloads(store_ir, -64, None) == store_out) {
                                                if (xa_be_a64_peep_final_reloads(store_ir, -8, None) == store_ir) {
                                                    if (wide == vec![
                                                            vec![sym("stur-x"), 16, 29, -16],
                                                            vec![sym("v-dup-gpr"), sym("d2"), 31, 16],
                                                            vec![sym("stp-q-off"), 31, 31, 29, -3],
                                                            vec![sym("stp-q-off"), 31, 31, 29, -5],
                                                            vec![sym("stur-x"), 16, 29, -88]
                                                        ]) {
                                                        if (wide_edge == vec![
                                                                vec![sym("v-dup-gpr"), sym("d2"), 31, 16],
                                                                vec![sym("stp-q-off"), 31, 31, 29, -62],
                                                                vec![sym("stp-q-off"), 31, 31, 29, -64]
                                                            ]) {
                                                            xa_be_a64_csp_own_peep_selftest()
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
}

/// Verify csp-v1 owner tracking across diamond csel/csneg and fused tbnz, plus fpd/x17 cold-safepoint save preservation.
pub fn xa_be_a64_csp_own_peep_selftest() -> Val {
    let o7 = vec![7, 1, None];
    let o8 = vec![8, 0, None];
    let o9 = vec![9, 0, None];
    let o12a = vec![12, 0, None];
    let o12b = vec![12, 3, None];
    let o12c = vec![12, 4, None];
    let o16 = vec![16, 0, None];
    let i_movz = vec![sym("movz"), 21, 8192, 1];
    let i_ldur = vec![sym("ldur-x"), 0, 19, 6];
    let csel_in = vec![
        vec![sym("bcond"), "gt", 10],
        vec![sym("mov-rr"), 21, 1],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        i_movz,
        vec![sym("lbl"), 11],
        i_ldur
    ];
    let csel_oin = vec![o7, o7, o7, o8, o8, o9, o9];
    let csel_out = vec![i_movz, vec![sym("csel"), 21, 21, 1, "gt"], i_ldur];
    let csel_oout = xa_be_a64_own_step(csel_in, csel_oin, csel_out);
    let csneg_oout = xa_be_a64_own_step(csel_in, csel_oin, vec![i_movz, vec![sym("csneg"), 21, 21, 21, "le"], i_ldur]);
    let i_bl = vec![sym("bl"), "xfn_1"];
    let i_lbl16 = vec![sym("lbl"), 20];
    let br_in = vec![i_bl, vec![sym("tst-bm"), 0, 54, 0], vec![sym("bcond"), "ne", 21], i_lbl16];
    let br_oin = vec![o12a, o12b, o12c, o16];
    let br_oout = xa_be_a64_own_step(br_in, br_oin, vec![i_bl, vec![sym("tbnz"), 0, 10, 21], i_lbl16]);
    let sw_oout = xa_be_a64_own_step(
        br_in,
        br_oin,
        vec![i_bl, vec![sym("cmp-i"), 0, 7], vec![sym("cbnz"), 0, 21], i_lbl16]
    );
    let cm = vec![cons(10, 3), cons(12, 3)];
    let fpd8 = xa_be_a64_peep_gbit(8);
    if (nth(1, csel_oout) == o8) {
        if (nth(1, csneg_oout) == o8) {
            if (nth(1, br_oout) == o12c) {
                if (nth(2, sw_oout)).is_none() {
                    if (xa_be_a64_peep_copy_prop_fpd(vec![sym("str-x"), 10, 17, 0], cm, 0) == vec![sym("str-x"), 10, 17, 0]) {
                        if (xa_be_a64_peep_copy_prop_fpd(vec![sym("str-x"), 10, 8, 0], cm, fpd8) == vec![sym("str-x"), 10, 8, 0]) {
                            if (xa_be_a64_peep_copy_prop_fpd(vec![sym("stp-off"), 10, 12, 8, -2], cm, fpd8) == vec![sym("stp-off"), 10, 12, 8, -2]) {
                                if (xa_be_a64_peep_copy_prop_fpd(vec![sym("str-x"), 10, 5, 0], cm, fpd8) == vec![sym("str-x"), 3, 5, 0]) {
                                    xa_be_a64_td_x1617_selftest()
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

/// Verify `xa-be-a64-peep-fold-tail-diamond` rejects upward-exposed `x16`/`x17`/`movk` reads in `seq-s` while allowing
/// internal `x16` definitions and non-scratch `seq-s`, plus `xa-be-a64-own-step` dst-retarget same-tail ownership.
pub fn xa_be_a64_td_x1617_selftest() -> Val {
    let ref_ = map_put(HashMap::new(), 10, 1);
    let bm = HashMap::new();
    let br = vec![sym("bcond"), "gt", 10];
    let td_x16 = vec![
        vec![sym("mov-rr"), 0, 16],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        vec![sym("ldur-x"), 16, 29, -64],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("lbl"), 11]
    ];
    let td_x17 = vec![
        vec![sym("mov-rr"), 0, 17],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        vec![sym("ldur-x"), 17, 29, -64],
        vec![sym("mov-rr"), 0, 17],
        vec![sym("lbl"), 11]
    ];
    let td_movk = vec![
        vec![sym("movk"), 16, 1, 1],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        vec![sym("ldur-x"), 16, 29, -64],
        vec![sym("movk"), 16, 1, 1],
        vec![sym("lbl"), 11]
    ];
    let td_def16 = vec![
        vec![sym("movz"), 16, 42, 0],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        vec![sym("neg-r"), 2, 2],
        vec![sym("movz"), 16, 42, 0],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("lbl"), 11]
    ];
    let td_def16k = vec![
        vec![sym("movz"), 16, 42, 0],
        vec![sym("movk"), 16, 1, 1],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        vec![sym("neg-r"), 2, 2],
        vec![sym("movz"), 16, 42, 0],
        vec![sym("movk"), 16, 1, 1],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("lbl"), 11]
    ];
    let td_ok = vec![
        vec![sym("mov-rr"), 0, 1],
        vec![sym("b"), 11],
        vec![sym("lbl"), 10],
        vec![sym("neg-r"), 1, 1],
        vec![sym("mov-rr"), 0, 1],
        vec![sym("lbl"), 11]
    ];
    let i_st = vec![sym("stur-x"), 1, 0, 24];
    let i_b = vec![sym("b"), 3];
    let o4 = vec![6, 4, None];
    let o5 = vec![6, 5, None];
    let o6 = vec![6, 6, None];
    let o8 = vec![6, 8, None];
    let o10 = vec![6, 10, None];
    let own_in = vec![
        i_st,
        vec![sym("add-i"), 1, 0, 5],
        vec![sym("ldur-x"), 19, 1, 19],
        vec![sym("mov-rr"), 2, 20],
        vec![sym("add-i"), 2, 2, 8],
        vec![sym("mov-rr"), 20, 2],
        i_b
    ];
    let own_oin = vec![o4, o5, o6, vec![6, 7, None], o8, o10, o10];
    let own_out = vec![i_st, vec![sym("ldr-x"), 19, 0, 24], vec![sym("add-i"), 20, 20, 8], i_b];
    let own_res = xa_be_a64_own_step(own_in, own_oin, own_out);
    let o56 = vec![56, 0, None];
    let o57 = vec![57, 0, None];
    let o59 = vec![59, 0, None];
    let ld_in = vec![
        i_st,
        vec![sym("ldur-x"), 0, 21, 35],
        vec![sym("ldur-x"), 1, 21, 43],
        vec![sym("mov-rr"), 2, 1],
        vec![sym("mov-rr"), 1, 0],
        i_b
    ];
    let ld_res = xa_be_a64_own_step(
        ld_in,
        vec![o4, o56, o57, o59, o59, o10],
        vec![i_st, vec![sym("ldur-x"), 1, 21, 35], vec![sym("ldur-x"), 2, 21, 43], i_b]
    );
    if (xa_be_a64_peep_fold_tail_diamond(br, td_x16, 10, ref_, bm)).is_none() {
        if (xa_be_a64_peep_fold_tail_diamond(br, td_x17, 10, ref_, bm)).is_none() {
            if (xa_be_a64_peep_fold_tail_diamond(br, td_movk, 10, ref_, bm)).is_none() {
                if pairp(xa_be_a64_peep_fold_tail_diamond(br, td_def16, 10, ref_, bm)) {
                    if pairp(xa_be_a64_peep_fold_tail_diamond(br, td_def16k, 10, ref_, bm)) {
                        if pairp(xa_be_a64_peep_fold_tail_diamond(br, td_ok, 10, ref_, bm)) {
                            if (nth(1, own_res) == o6) {
                                if (nth(2, own_res) == o8) {
                                    if (nth(1, ld_res) == o56) {
                                        (if (nth(2, ld_res) == o57) { xa_be_a64_cold_stub_csel_selftest() } else { None })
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
}

/// Verify A-CSP cold-range isolation across shrink-wrap early-ret + cold rt_div_zero stubs and 3/4-insn csneg/csinv folding.
pub fn xa_be_a64_cold_stub_csel_selftest() -> Val {
    let ir_cs = vec![
        vec![sym("lbl"), "f"],
        vec![sym("cmp-i"), 3, 0],
        vec![sym("bcond"), "le", 13],
        vec![sym("sbfm"), 2, 3, 3, 63],
        vec![sym("cbz"), 2, 14],
        vec![sym("sdiv"), 5, 4, 2],
        vec![sym("ret")],
        vec![sym("lbl"), 11],
        vec![sym("bl"), "rt_err_not_num"],
        vec![sym("brk"), 0],
        vec![sym("lbl"), 13],
        vec![sym("mov-rr"), 0, 2],
        vec![sym("str-x"), 31, 28, 224],
        vec![sym("ret")],
        vec![sym("lbl"), 14],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("bl"), "rt_div_zero"],
        vec![sym("brk"), 0]
    ];
    let v_cs = xa_air_list_to_vec(ir_cs);
    let o02 = vec![0, 2, None];
    let o41 = vec![4, 1, None];
    let o42 = vec![4, 2, None];
    let o80 = vec![8, 0, None];
    let o42c = vec![4, 2, true];
    let os_cs = vec![
        sym("pro"),
        o02,
        o02,
        o41,
        None,
        o42,
        o42,
        o80,
        o80,
        o80,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        o42c,
        o42c
    ];
    let pos_cs = map_put(map_put(map_put(HashMap::new(), 0, 0), 4, 1), 8, 2);
    let fin = xa_be_a64_ev_final_owners(v_cs, ir_cs, os_cs, pos_cs);
    let ir_rt = vec![
        vec![sym("lbl"), "f"],
        vec![sym("cbz"), 0, 10],
        vec![sym("cbz"), 1, 13],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("bl"), "rt_div_zero"],
        vec![sym("brk"), 0],
        vec![sym("lbl"), 13],
        vec![sym("mov-rr"), 0, 2],
        vec![sym("ret")]
    ];
    let os_rt = vec![sym("pro"), o02, o41, o42, o42c, o42c, o42c, None, None, None];
    let st_rt = xa_be_a64_ev_stubs(
        ir_rt,
        os_rt,
        None,
        None,
        None,
        xa_be_a64_ev_br_owners(ir_rt, os_rt, HashMap::new())
    );
    let f_neg = xa_be_a64_peep_fold_csel_fuse3(
        vec![sym("neg-r"), 6, 1],
        vec![vec![sym("cmp-i"), 5, 0], vec![sym("csel"), 5, 1, 6, "eq"], vec![sym("ret")]],
        vec![64, 0, 0]
    );
    let f_imm4 = xa_be_a64_peep_fold_csel_fuse3(
        vec![sym("movz"), 4, 56, 0],
        vec![
            vec![sym("movn"), 5, 55, 0],
            vec![sym("cmp-r"), 0, 1],
            vec![sym("csel"), 4, 4, 5, "eq"],
            vec![sym("ret")]
        ],
        vec![48, 48, 16, 0]
    );
    let f_inv3 = xa_be_a64_peep_fold_csel_fuse3(
        vec![sym("movz"), 4, 42, 0],
        vec![vec![sym("movn"), 5, 42, 0], vec![sym("csel"), 4, 4, 5, "gt"], vec![sym("ret")]],
        vec![48, 16, 0]
    );
    let m_dup = xa_be_a64_ev_mono(
        vec![o41, vec![8, 0, None, 1], o41, vec![4, 0, None], o42],
        pos_cs,
        sym("pro"),
        None,
        HashMap::new(),
        None
    );
    (
        (al_at(fin, 10) == o80) &&
        (
            (al_at(fin, 13) == o80) &&
            (
                (al_at(fin, 14) == vec![4, 1, true]) &&
                (
                    (al_at(fin, 18) == vec![4, 1, true]) &&
                    (
                        (nth(7, st_rt) == vec![-1, -1, true]) &&
                        (
                            (nth(9, st_rt) == vec![-1, -1, true]) &&
                            (
                                pairp(f_neg) &&
                                (
                                    (nth(1, f_neg) == vec![sym("cmp-i"), 5, 0]) &&
                                    (
                                        (nth(2, f_neg) == vec![sym("csneg"), 5, 1, 1, "eq"]) &&
                                        (
                                            pairp(f_imm4) &&
                                            (
                                                (nth(1, f_imm4) == vec![sym("movz"), 4, 56, 0]) &&
                                                (
                                                    (nth(2, f_imm4) == vec![sym("cmp-r"), 0, 1]) &&
                                                    (
                                                        (head(nth(3, f_imm4)) == vec![sym("csneg"), 4, 4, 4, "eq"]) &&
                                                        (
                                                            pairp(f_inv3) &&
                                                            (
                                                                (nth(1, f_inv3) == vec![sym("movz"), 4, 42, 0]) &&
                                                                (
                                                                    (nth(2, f_inv3) == vec![sym("csinv"), 4, 4, 4, "gt"]) &&
                                                                    (
                                                                        (nth(0, m_dup) == o41) &&
                                                                        (
                                                                            (nth(1, m_dup) == vec![8, 0, None, 1]) &&
                                                                            (
                                                                                (nth(2, m_dup) == vec![-1, -1, None, 0]) &&
                                                                                ((nth(3, m_dup) == vec![-1, -1, None, 0]) && (nth(4, m_dup) == o42))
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

/// Seed parcopy simulator state `(cons regs mem)`: register location `"xN"`/`"dN"` or `(raw-slot k)` (via frame `fr`)
/// initially holds the location itself as a unique token.
pub fn xa_be_a64_pcmix_seed(loc: Val, regs: Val, mem: Val, fr: Val) -> Val {
    if stringp(loc) {
        cons(map_put(regs, loc, loc), mem)
    } else {
        cons(regs, map_put(mem, xa_be_a64_fr_raw_map(fr).get(nth(1, loc)), loc))
    }
}

/// Seed every destination and source location of a parallel copy `copies` (`(dst . src)` pairs) with its own token.
pub fn xa_be_a64_pcmix_init(copies: Val, regs: Val, mem: Val, fr: Val) -> Val {
    if copies.is_none() {
        cons(regs, mem)
    } else {
        let s1 = xa_be_a64_pcmix_seed(head(head(copies)), regs, mem, fr);
        let s2 = xa_be_a64_pcmix_seed(tail(head(copies)), head(s1), tail(s1), fr);
        xa_be_a64_pcmix_init(tail(copies), head(s2), tail(s2), fr)
    }
}

/// Execute the `x29`-relative move subset a lowered parallel copy may contain over register map `regs` and 8-byte slot
/// map `mem` (a 16-byte `q` store also writes `hi` into the upper lane); returns `(cons regs mem)`, or nil on other ops.
pub fn xa_be_a64_pcmix_sim(xs: Val, regs: Val, mem: Val) -> Val {
    if xs.is_none() {
        cons(regs, mem)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let a = nth(1, ins);
        let b = nth(2, ins);
        let off = (if pairp(tail(tail(tail(ins)))) { nth(3, ins) } else { 0 });
        let mem_p = (b == 29);
        let __xar_case_k = op;
        if __xar_case_k == sym("mov-rr") {
            xa_be_a64_pcmix_sim(tail(xs), map_put(regs, concat("x", a.to_string()), regs.get(concat("x", b.to_string()))), mem)
        } else if __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("v-mov") {
            xa_be_a64_pcmix_sim(tail(xs), map_put(regs, concat("d", a.to_string()), regs.get(concat("d", b.to_string()))), mem)
        } else if __xar_case_k == sym("fmov-xd") {
            xa_be_a64_pcmix_sim(tail(xs), map_put(regs, concat("x", a.to_string()), regs.get(concat("d", b.to_string()))), mem)
        } else if __xar_case_k == sym("fmov-dx") {
            xa_be_a64_pcmix_sim(tail(xs), map_put(regs, concat("d", a.to_string()), regs.get(concat("x", b.to_string()))), mem)
        } else if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") {
            if al_truthy(&(mem_p)) {
                xa_be_a64_pcmix_sim(tail(xs), map_put(regs, concat("x", a.to_string()), mem.get(off)), mem)
            } else {
                None
            }
        } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
            if al_truthy(&(mem_p)) {
                xa_be_a64_pcmix_sim(tail(xs), regs, map_put(mem, off, regs.get(concat("x", a.to_string()))))
            } else {
                None
            }
        } else if __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-q") {
            if al_truthy(&(mem_p)) {
                xa_be_a64_pcmix_sim(tail(xs), map_put(regs, concat("d", a.to_string()), mem.get(off)), mem)
            } else {
                None
            }
        } else if __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") {
            if al_truthy(&(mem_p)) {
                xa_be_a64_pcmix_sim(tail(xs), regs, map_put(mem, off, regs.get(concat("d", a.to_string()))))
            } else {
                None
            }
        } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
            if al_truthy(&(mem_p)) {
                xa_be_a64_pcmix_sim(tail(xs), regs, map_put(map_put(mem, off, regs.get(concat("d", a.to_string()))), al_wrap((off + 8)), sym("hi")))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when every `(dst . src)` copy in `rem` finds `src`'s initial token at `dst` in the final simulator state.
pub fn xa_be_a64_pcmix_check(rem: Val, regs: Val, mem: Val, fr: Val) -> Val {
    if rem.is_none() {
        true
    } else if al_truthy(&({
        let d = head(head(rem));
        ((if stringp(d) { regs.get(d) } else { mem.get(xa_be_a64_fr_raw_map(fr).get(nth(1, d))) }) == tail(head(rem)))
    })) {
        xa_be_a64_pcmix_check(tail(rem), regs, mem, fr)
    } else {
        None
    }
}

/// Resolve, lower and simulate one AArch64 parallel copy, returning true when it delivers every source to its destination.
pub fn xa_be_a64_pcmix_run(copies: Val, fr: Val) -> Val {
    let movs = xa_air_ra_resolve_parcopy(copies, "x16");
    let ins = reverse(head(xa_be_a64_emit_parcopy_movs(movs, fr, vec![None, None, None])));
    let init = xa_be_a64_pcmix_init(copies, HashMap::new(), HashMap::new(), fr);
    let fin = xa_be_a64_pcmix_sim(ins, head(init), tail(init));
    (if (!fin.is_none()) { xa_be_a64_pcmix_check(copies, head(fin), tail(fin), fr) } else { None })
}

/// Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux AArch64 ELF64 executable
/// whose `_start` calls `xfn_main` and exits with its return code (for multi-target qemu-aarch64 regression tests).
// !caps: (!io !fs-rw)
pub fn xa_be_a64_air_elf_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let in_path = nth(0, args);
    let out_path = nth(1, args);
    let pr = xa_air_parse_str(read_file(in_path));
    let m = if al_truthy(&(head(pr))) {
        tail(pr)
    } else {
        panic!("{}", concat("A64 AIR-L parse failed: ", tail(pr).to_string()))
    };
    let cmod = if ((xa_list_len(args) >= 3) && (nth(2, args) == "--a64-dotprod")) {
        xa_be_a64_cmod_with_dotprod(xa_cmod_new(), sym("on"))
    } else {
        xa_cmod_new()
    };
    let res = xa_be_a64_compile_mod_opts(m, HashMap::new(), cmod, None, true);
    let irs = if al_truthy(&(xa_air_err_p(res))) {
        panic!("{}", tail(res).to_string())
    } else {
        nth(1, res)
    };
    let fn_ir = xa_obj_flatten_irs_rev(irs, None);
    let start_ir = vec![
        vec![sym("lbl"), "_start"],
        vec![sym("adr-lbl"), 28, "tc_stub"],
        vec![sym("bl"), "xfn_main"],
        vec![sym("movz"), 8, 94, 0],
        vec![sym("svc"), 0]
    ];
    let elf = xa_be_a64_emit_elf(
        xa_append_fast(start_ir, fn_ir),
        vec![vec![sym("align16")], vec![sym("lbl"), "tc_stub"], vec![sym("zeros"), 4096]],
        0
    );
    xa_obj_write_file(out_path, xa_chunks_to_bytes(tail(elf)));
    0
}

/// Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC).
pub fn xa_be_a64_emit_c_tramp_core(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, lib_p: Val, tgt_desc: Val) -> Val {
    let lse_p = (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    );
    xa_be_a64_emit_c_tramp_core_lse(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p)
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle.
pub fn xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val, lib_p: Val, lse_p: Val, out_p: Val) -> Val {
    let c_sym = xa_ffi_exp_c_sym(export_decl);
    let alien_fn = if stringp(alien_fn_lbl) {
        alien_fn_lbl
    } else {
        xa_ffi_exp_alien_fn(export_decl).to_string()
    };
    let params = xa_ffi_exp_params(export_decl);
    let ret_ty = xa_ffi_exp_ret(export_decl);
    let on_err = xa_ffi_exp_on_error(export_decl);
    xa_be_a64_emit_c_tramp_core_lse_err_opt(
        c_sym,
        alien_fn,
        params,
        ret_ty,
        lib_p,
        tgt_desc,
        lse_p,
        on_err,
        out_p
    )
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle.
pub fn xa_be_a64_emit_export_c_tramp_lbl_opts_lse(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val, lib_p: Val, lse_p: Val) -> Val {
    xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p, None)
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label.
pub fn xa_be_a64_emit_export_c_tramp_lbl_opts(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val, lib_p: Val) -> Val {
    let lse_p = (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    );
    xa_be_a64_emit_export_c_tramp_lbl_opts_lse(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p)
}

/// Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode).
pub fn xa_be_a64_emit_export_c_tramp_lbl(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val) -> Val {
    xa_be_a64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, true)
}

/// Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors.
pub fn xa_be_a64_emit_callback_tramps_loop(cbs: Val, lib_p: Val, tgt_desc: Val, fn_lbl_map: Val, lse_p: Val, acc: Val) -> Val {
    if cbs.is_none() {
        reverse(acc)
    } else {
        let cb = head(cbs);
        let cb_lbl = nth(0, cb);
        let afn = nth(1, cb);
        let params = nth(2, cb);
        let ret_ty = nth(3, cb);
        let k = string_downcase(afn.to_string());
        let hit = (if fn_lbl_map.is_none() { None } else { xa_sb_get(k, fn_lbl_map) });
        let flbl = (if hit.is_none() { xa_be_a64_fn_lbl(k, fn_lbl_map) } else { head(tail(hit)) });
        let tir = xa_be_a64_emit_c_tramp_core_lse(cb_lbl, flbl, params, ret_ty, lib_p, tgt_desc, lse_p);
        xa_be_a64_emit_callback_tramps_loop(tail(cbs), lib_p, tgt_desc, fn_lbl_map, lse_p, xa_rev_prepend(tir, acc))
    }
}

/// Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle.
pub fn xa_be_a64_emit_callback_tramps_lse(cbs: Val, lib_p: Val, tgt_desc: Val, fn_lbl_map: Val, lse_p: Val) -> Val {
    xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, None)
}

/// Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors.
pub fn xa_be_a64_emit_callback_tramps(cbs: Val, lib_p: Val, tgt_desc: Val, fn_lbl_map: Val) -> Val {
    let lse_p = (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    );
    xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, None)
}

/// Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly.
pub fn xa_be_a64_emit_export_c_tramp(export_decl: Val, lib_pfx: Val, tgt_desc: Val) -> Val {
    xa_be_a64_emit_export_c_tramp_lbl(export_decl, lib_pfx, tgt_desc, xa_ffi_exp_alien_fn(export_decl).to_string())
}

/// Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc.
pub fn xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx: Val, eb_p: Val) -> Val {
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let saved_regs = xa_append_fast(vec![cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None));
    let frame_sz = 128;
    let a0 = vec![vec![sym("lbl"), "rt_lib_run_init_on_tc"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 28, 0], __th_3);
        let __th_5 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_4);
        let __th_6 = xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_5);
        let __th_7 = cons(vec![sym("movz"), 19, 7, 0], __th_6);
        let __th_8 = cons(vec![sym("movz"), 20, 7, 0], __th_7);
        let __th_9 = cons(vec![sym("movz"), 21, 7, 0], __th_8);
        let __th_10 = cons(vec![sym("movz"), 22, 7, 0], __th_9);
        let __th_11 = xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_10);
        let __th_12 = cons(vec![sym("str-x"), 31, 29, 0], __th_11);
        let __th_13 = cons(vec![sym("stur-x"), 31, 29, -8], __th_12);
        let __th_14 = xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_13);
        let __th_15 = cons(vec![sym("add-i"), 16, 31, 0], __th_14);
        let __th_16 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_15);
        let __th_17 = cons(vec![sym("adr-lbl"), 16, ".Lrt_a64_init_catch"], __th_16);
        let __th_18 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_17);
        let __th_19 = cons(vec![sym("movz"), 16, 3, 0], __th_18);
        let __th_20 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_19);
        let __th_21 = cons(vec![sym("bl"), "rt_lib_init_globals_on_tc"], __th_20);
        let __th_22 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_21);
        let __th_23 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_22);
        let __th_24 = cons(vec![sym("movz"), 0, 0, 0], __th_23);
        let __th_25 = cons(vec![sym("b"), ".Lrt_a64_init_done"], __th_24);
        let __th_26 = cons(vec![sym("lbl"), ".Lrt_a64_init_catch"], __th_25);
        let __th_27 = cons(vec![sym("movz"), 19, 7, 0], __th_26);
        let __th_28 = cons(vec![sym("movz"), 20, 7, 0], __th_27);
        let __th_29 = cons(vec![sym("movz"), 21, 7, 0], __th_28);
        let __th_30 = cons(vec![sym("movz"), 22, 7, 0], __th_29);
        let __th_31 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_30);
        let __th_32 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_31);
        let __th_33 = cons(vec![sym("add-i"), 31, 16, 0], __th_32);
        let __th_34 = cons(vec![sym("bl"), "rt_ffi_set_last_err_val"], __th_33);
        let __th_35 = cons(vec![sym("movz"), 0, 0, 0], __th_34);
        let __th_36 = cons(vec![sym("bl"), "rt_ffi_cleanup_unwind"], __th_35);
        let __th_37 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_36);
        let __th_38 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_37);
        let __th_39 = cons(vec![sym("movn"), 0, 0, 0], __th_38);
        let __th_40 = cons(vec![sym("lbl"), ".Lrt_a64_init_done"], __th_39);
        let __th_41 = xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_40);
        let __th_42 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_41);
        cons(vec![sym("ret")], __th_42)
    };
    xa_append_fast(
        vec![
            vec![sym("lbl"), concat(pfx, "alien_abi_version")],
            vec![sym("movz"), 0, 1, 0],
            vec![sym("ret")],
            vec![sym("lbl"), concat(pfx, "alien_lib_init")],
            vec![sym("b"), "rt_lib_init"],
            vec![sym("lbl"), concat(pfx, "alien_lib_thread_detach")],
            vec![sym("b"), "rt_lib_thread_detach"],
            vec![sym("lbl"), concat(pfx, "alien_lib_shutdown")],
            vec![sym("b"), "rt_lib_shutdown"],
            vec![sym("lbl"), concat(pfx, "alien_last_error")],
            vec![sym("b"), "rt_lib_last_error"]
        ],
        xa_append_fast(
            if al_truthy(&(eb_p)) {
                vec![
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_registry_init")],
                    vec![sym("b"), "rt_lib_ext_bytes_registry_init"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_bind_registry")],
                    vec![sym("b"), "rt_lib_ext_bytes_bind_registry"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_disable_host_reg")],
                    vec![sym("b"), "rt_lib_ext_bytes_disable_host_reg"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_set_va_cap")],
                    vec![sym("b"), "rt_lib_ext_bytes_set_va_cap"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_va_reserve")],
                    vec![sym("b"), "rt_lib_ext_bytes_va_reserve"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_va_release")],
                    vec![sym("b"), "rt_lib_ext_bytes_va_release"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_va_quarantine_raw")],
                    vec![sym("b"), "rt_lib_ext_bytes_va_quarantine_raw"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_register")],
                    vec![sym("b"), "rt_lib_ext_bytes_register"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_pin")],
                    vec![sym("b"), "rt_lib_ext_bytes_pin"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_unpin")],
                    vec![sym("b"), "rt_lib_ext_bytes_unpin"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_revoke")],
                    vec![sym("b"), "rt_lib_ext_bytes_revoke"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_force_revoke_tag")],
                    vec![sym("b"), "rt_lib_ext_bytes_force_revoke_tag"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_force_revoke_thread")],
                    vec![sym("b"), "rt_lib_ext_bytes_force_revoke_thread"]
                ]
            } else {
                None
            },
            reverse(a1)
        )
    )
}

/// Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
pub fn xa_be_a64_emit_lib_lifecycle_wrappers(lib_pfx: Val) -> Val {
    xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, true)
}

/// Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
/// pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
/// x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
/// runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
pub fn xa_be_a64_emit_pthread_start_tramp() -> Val {
    let gprs = xa_append_fast(vec![cons(29, 0), cons(30, 8)], xa_be_a64_tramp_reg_pairs(19, 28, 16, None));
    let fprs = xa_be_a64_tramp_reg_pairs(8, 15, 96, None);
    let a0 = vec![vec![sym("lbl"), "rt_thr_pthread_start"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, -176, 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), gprs, __th_2);
        let __th_4 = xa_be_a64_tramp_save_regs(sym("d"), fprs, __th_3);
        let __th_5 = cons(vec![sym("str-x"), 0, 31, 160], __th_4);
        let __th_6 = cons(vec![sym("ldr-x"), 28, 0, 16], __th_5);
        let __th_7 = cons(vec![sym("str-x"), 28, 28, 0], __th_6);
        let __th_8 = cons(vec![sym("ldr-x"), 27, 28, 16], __th_7);
        let __th_9 = cons(vec![sym("ldr-x"), 26, 28, 24], __th_8);
        let __th_10 = cons(vec![sym("ldr-x"), 16, 28, 504], __th_9);
        let __th_11 = cons(vec![sym("cmp-i"), 16, 0], __th_10);
        let __th_12 = cons(vec![sym("bcond"), "ne", ".La_thr_start_sg_ok"], __th_11);
        let __th_13 = cons(vec![sym("sub-i12"), 16, 31, 64], __th_12);
        let __th_14 = cons(vec![sym("str-x"), 16, 28, 504], __th_13);
        let __th_15 = cons(vec![sym("lbl"), ".La_thr_start_sg_ok"], __th_14);
        let __th_16 = cons(vec![sym("ldr-x"), 9, 0, 0], __th_15);
        let __th_17 = cons(vec![sym("ldr-x"), 0, 0, 8], __th_16);
        let __th_18 = cons(vec![sym("movz"), 29, 0, 0], __th_17);
        let __th_19 = cons(vec![sym("movz"), 19, 7, 0], __th_18);
        let __th_20 = cons(vec![sym("movz"), 20, 7, 0], __th_19);
        let __th_21 = cons(vec![sym("movz"), 21, 7, 0], __th_20);
        let __th_22 = cons(vec![sym("movz"), 22, 7, 0], __th_21);
        let __th_23 = cons(vec![sym("blr"), 9], __th_22);
        let __th_24 = xa_be_a64_tramp_load_regs(sym("d"), fprs, __th_23);
        let __th_25 = xa_be_a64_tramp_load_regs(sym("x"), gprs, __th_24);
        let __th_26 = xa_be_a64_emit_add_off_onto(31, 31, 176, 17, __th_25);
        let __th_27 = cons(vec![sym("movz"), 0, 0, 0], __th_26);
        cons(vec![sym("ret")], __th_27)
    };
    reverse(a1)
}

/// Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved).
pub fn xa_be_a64_emit_darwin_main_sized(entry_fn_lbl: Val, tgt_desc: Val, nursery_bytes: Val) -> Val {
    let _chk = if ((!tgt_desc.is_none()) && al_truthy(&(xa_tgt_darwin_p(tgt_desc)))) {
        true
    } else {
        panic!("{}", "xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target")
    };
    let saved_regs = xa_append_fast(vec![cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None));
    let frame_sz = 128;
    let fail_lbl = ".Ldarwin_main_fail";
    let done_lbl = ".Ldarwin_main_done";
    let a0 = vec![vec![sym("lbl"), "main"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 19, 0], __th_3);
        cons(vec![sym("mov-rr"), 20, 1], __th_4)
    };
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("bl"), "rt_pal_futex_table_init"], __th_1);
        let __th_3 = cons(vec![sym("cmp-i"), 0, 0], __th_2);
        cons(vec![sym("bcond"), "lt", fail_lbl], __th_3)
    };
    let a3 = {
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("movz"), 0, 0, 0], __th_1);
        let __th_3 = xa_be_a64_emit_imm64_onto(1, 131072, __th_2);
        let __th_4 = cons(vec![sym("movz"), 2, 3, 0], __th_3);
        let __th_5 = cons(vec![sym("movz"), 3, 4098, 0], __th_4);
        let __th_6 = cons(vec![sym("movn"), 4, 0, 0], __th_5);
        let __th_7 = cons(vec![sym("movz"), 5, 0, 0], __th_6);
        let __th_8 = cons(vec![sym("bl"), "mmap"], __th_7);
        let __th_9 = cons(vec![sym("cmn-i"), 0, 1], __th_8);
        let __th_10 = cons(vec![sym("bcond"), "eq", fail_lbl], __th_9);
        let __th_11 = cons(vec![sym("mov-rr"), 28, 0], __th_10);
        cons(vec![sym("str-x"), 28, 28, 0], __th_11)
    };
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![sym("bl"), "pthread_self"], __th_1);
        let __th_3 = cons(vec![sym("mov-rr"), 21, 0], __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 0, 21], __th_3);
        let __th_5 = cons(vec![sym("bl"), "pthread_get_stackaddr_np"], __th_4);
        let __th_6 = cons(vec![sym("mov-rr"), 22, 0], __th_5);
        let __th_7 = cons(vec![sym("mov-rr"), 0, 21], __th_6);
        let __th_8 = cons(vec![sym("bl"), "pthread_get_stacksize_np"], __th_7);
        let __th_9 = cons(vec![sym("sub-r"), 22, 22, 0], __th_8);
        let __th_10 = xa_be_a64_emit_add_off_onto(22, 22, 65536, 17, __th_9);
        xa_be_a64_emit_store_off_onto(sym("x"), 22, 28, 504, 17, __th_10)
    };
    let a5 = {
        let __th_1 = a4;
        let __th_2 = cons(vec![sym("mov-rr"), 0, 19], __th_1);
        let __th_3 = cons(vec![sym("mov-rr"), 1, 20], __th_2);
        let __th_4 = xa_be_a64_emit_imm64_onto(2, nursery_bytes, __th_3);
        let __th_5 = cons(vec![sym("bl"), "rt_init_main_tc"], __th_4);
        let __th_6 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_5);
        let __th_7 = xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_6);
        let __th_8 = cons(vec![sym("movz"), 19, 7, 0], __th_7);
        let __th_9 = cons(vec![sym("movz"), 20, 7, 0], __th_8);
        let __th_10 = cons(vec![sym("movz"), 21, 7, 0], __th_9);
        let __th_11 = cons(vec![sym("movz"), 22, 7, 0], __th_10);
        let __th_12 = xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_11);
        let __th_13 = cons(vec![sym("str-x"), 31, 29, 0], __th_12);
        let __th_14 = cons(vec![sym("stur-x"), 31, 29, -8], __th_13);
        let __th_15 = cons(vec![sym("bl"), "rt_sigaction_ign_pipe"], __th_14);
        let __th_16 = cons(vec![sym("bl"), "xa_init_program"], __th_15);
        cons(vec![sym("bl"), "rt_freeze_const_globals"], __th_16)
    };
    let a5b = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
        cons(vec![sym("bl"), entry_fn_lbl], a5)
    } else {
        cons(vec![sym("movz"), 0, 0, 0], a5)
    };
    let a5c = {
        let __th_1 = a5b;
        let __th_2 = cons(vec![sym("tst-bm"), 0, 0, 2], __th_1);
        let __th_3 = cons(vec![sym("sbfm"), 16, 0, 3, 63], __th_2);
        let __th_4 = cons(vec![sym("movz"), 17, 0, 0], __th_3);
        let __th_5 = cons(vec![sym("csel"), 0, 16, 17, "eq"], __th_4);
        cons(vec![sym("b"), done_lbl], __th_5)
    };
    let a6 = {
        let __th_1 = a5c;
        let __th_2 = cons(vec![sym("lbl"), fail_lbl], __th_1);
        let __th_3 = cons(vec![sym("movz"), 0, 1, 0], __th_2);
        let __th_4 = cons(vec![sym("lbl"), done_lbl], __th_3);
        let __th_5 = xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_4);
        let __th_6 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_5);
        cons(vec![sym("ret")], __th_6)
    };
    reverse(a6)
}

/// Preserve the default nursery size for callers that emit a Darwin entrypoint directly.
pub fn xa_be_a64_emit_darwin_main(entry_fn_lbl: Val, tgt_desc: Val) -> Val {
    xa_be_a64_emit_darwin_main_sized(entry_fn_lbl, tgt_desc, 4194304)
}

/// Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables.
pub fn xa_be_a64_emit_linux_c_main(entry_fn_lbl: Val, nursery_bytes: Val) -> Val {
    let saved_regs = xa_append_fast(vec![cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None));
    let frame_sz = 128;
    let fail_lbl = ".La64_cmain_fail";
    let done_lbl = ".La64_cmain_done";
    let a0 = vec![vec![sym("lbl"), "main"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 19, 0], __th_3);
        let __th_5 = cons(vec![sym("mov-rr"), 20, 1], __th_4);
        let __th_6 = cons(vec![sym("mov-rr"), 0, 2], __th_5);
        let __th_7 = cons(vec![sym("bl"), "a64_detect_cpu_features"], __th_6);
        let __th_8 = xa_be_a64_emit_imm64_onto(0, 131072, __th_7);
        let __th_9 = cons(vec![sym("bl"), "rt_pal_mmap_anon_raw"], __th_8);
        let __th_10 = cons(vec![sym("cmp-i"), 0, 0], __th_9);
        let __th_11 = cons(vec![sym("bcond"), "le", fail_lbl], __th_10);
        let __th_12 = cons(vec![sym("mov-rr"), 28, 0], __th_11);
        let __th_13 = cons(vec![sym("str-x"), 28, 28, 0], __th_12);
        let __th_14 = cons(vec![sym("bl"), "rt_pal_stack_limit_raw"], __th_13);
        let __th_15 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 28, 504, 17, __th_14);
        let __th_16 = cons(vec![sym("mov-rr"), 0, 19], __th_15);
        let __th_17 = cons(vec![sym("mov-rr"), 1, 20], __th_16);
        let __th_18 = xa_be_a64_emit_imm64_onto(2, nursery_bytes, __th_17);
        let __th_19 = cons(vec![sym("bl"), "rt_init_main_tc"], __th_18);
        let __th_20 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_19);
        let __th_21 = xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_20);
        let __th_22 = cons(vec![sym("movz"), 19, 7, 0], __th_21);
        let __th_23 = cons(vec![sym("movz"), 20, 7, 0], __th_22);
        let __th_24 = cons(vec![sym("movz"), 21, 7, 0], __th_23);
        let __th_25 = cons(vec![sym("movz"), 22, 7, 0], __th_24);
        let __th_26 = xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_25);
        let __th_27 = cons(vec![sym("str-x"), 31, 29, 0], __th_26);
        let __th_28 = cons(vec![sym("stur-x"), 31, 29, -8], __th_27);
        let __th_29 = cons(vec![sym("bl"), "xa_init_program"], __th_28);
        cons(vec![sym("bl"), "rt_freeze_const_globals"], __th_29)
    };
    let a2 = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
        cons(vec![sym("bl"), entry_fn_lbl], a1)
    } else {
        cons(vec![sym("movz"), 0, 0, 0], a1)
    };
    let a3 = {
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("tst-bm"), 0, 0, 2], __th_1);
        let __th_3 = cons(vec![sym("sbfm"), 16, 0, 3, 63], __th_2);
        let __th_4 = cons(vec![sym("movz"), 17, 0, 0], __th_3);
        let __th_5 = cons(vec![sym("csel"), 0, 16, 17, "eq"], __th_4);
        let __th_6 = cons(vec![sym("b"), done_lbl], __th_5);
        let __th_7 = cons(vec![sym("lbl"), fail_lbl], __th_6);
        let __th_8 = cons(vec![sym("movz"), 0, 1, 0], __th_7);
        let __th_9 = cons(vec![sym("lbl"), done_lbl], __th_8);
        let __th_10 = xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_9);
        let __th_11 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_10);
        cons(vec![sym("ret")], __th_11)
    };
    reverse(a3)
}

/// Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially.
pub fn xa_be_a64_compile_mod_par(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod0: Val, fast_ra_p: Val, check_p: Val) -> Val {
    let nfuncs = xa_list_len(funcs);
    let cmod = (if (nfuncs < 32) { cmod0 } else { xa_cmod_prereg_quote_dm(data_map, cmod0) });
    if (nfuncs < 32) {
        xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, None)
    } else {
        let nworkers = 8;
        let q = al_div(nfuncs, nworkers);
        let r = al_mod(nfuncs, nworkers);
        let id0 = xa_cmod_xcmid(cmod);
        let id_step = 10000000;
        let tasks = xa_be_a64_par_split_tasks(
            funcs,
            0,
            nworkers,
            q,
            r,
            id0,
            id_step,
            cmod,
            fn_lbl_map,
            data_map,
            fast_ra_p,
            check_p,
            None
        );
        let res_vec = pmap_vec(xa_be_a64_par_compile_chunk, tasks);
        let new_id = (id0 + ((nworkers + 1) * id_step));
        xa_be_a64_par_merge_res(
            res_vec,
            0,
            nworkers,
            cmod,
            new_id,
            None,
            xa_cmod_xcmsyms(cmod),
            xa_cmod_xcmsymord(cmod),
            xa_cmod_xcmstrs(cmod),
            xa_cmod_xcmstrord(cmod),
            xa_cmod_xcmbigs(cmod),
            xa_cmod_xcmbigord(cmod),
            xa_cmod_xcmquos(cmod),
            xa_cmod_xcmdata(cmod)
        )
    }
}

/// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`.
pub fn xa_be_a64_compile_fns_packed_loop_sv(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sst: Val, sv_m: Val) -> Val {
    xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, sv_m, None)
}

/// `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`).
pub fn xa_be_a64_compile_fns_packed_loop_nhr(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sst: Val, sv_m: Val, nhr: Val) -> Val {
    if funcs.is_none() {
        xa_air_ok(vec![xa_be_a64_stream_finish_chunk(sst), cmod])
    } else {
        let res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            check_p,
            target,
            sv_m,
            nhr
        );
        if al_truthy(&(xa_air_err_p(res))) {
            res
        } else {
            let payload = tail(res);
            let cmod1 = nth(1, payload);
            let fn_ir = xa_be_a64_qs_guard_fn_ir(nth(0, payload), cmod1, cmod);
            let sst1 = xa_be_a64_stream_add_fn_ir(fn_ir, 0, sst);
            xa_be_a64_compile_fns_packed_loop_nhr(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, sst1, sv_m, nhr)
        }
    }
}

/// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory.
pub fn xa_be_a64_compile_fns_packed_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sst: Val) -> Val {
    xa_be_a64_compile_fns_packed_loop_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, None)
}

/// Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk.
pub fn xa_be_a64_par_compile_packed_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let cmod = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let fast_ra_p = nth(5, task);
    let check_p = nth(6, task);
    let sv_m = (if (xa_list_len(task) > 7) { nth(7, task) } else { None });
    let nhr = (if (xa_list_len(task) > 8) { nth(8, task) } else { None });
    let m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
    xa_be_a64_compile_fns_packed_loop_nhr(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, check_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m, nhr)
}

/// Merge parallel-assembled packed code chunks and intern tables in deterministic worker order.
pub fn xa_be_a64_par_merge_packed_res(res_vec: Val, idx: Val, nchunks: Val, cmod: Val, new_id: Val, chunks_rev: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= nchunks) {
        xa_air_ok(
            vec![
                reverse(chunks_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data)
            ]
        )
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            let ch = nth(0, pl);
            let cm = nth(1, pl);
            let csymord = xa_cmod_xcmsymord(cm);
            let cstrord = xa_cmod_xcmstrord(cm);
            let cbigord = xa_cmod_xcmbigord(cm);
            let cquos = xa_cmod_xcmquos(cm);
            let cdata = xa_cmod_xcmdata(cm);
            xa_be_a64_par_merge_packed_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, cons(ch, chunks_rev), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))
        }
    }
}

/// Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`.
pub fn xa_be_a64_compile_mod_packed_par(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val) -> Val {
    xa_be_a64_compile_mod_packed_par_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, None)
}

/// `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code).
pub fn xa_be_a64_compile_mod_packed_par_nhr(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, nhr: Val) -> Val {
    let nfuncs = xa_list_len(funcs);
    let sv_m = xa_be_a64_compute_sv_lbls(funcs, fn_lbl_map);
    if ((nfuncs < 32) || (!xa_cmod_sandbox_p(cmod).is_none())) {
        let r = xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m, nhr);
        if al_truthy(&(xa_air_err_p(r))) {
            r
        } else {
            xa_air_ok(vec![vec![nth(0, tail(r))], nth(1, tail(r))])
        }
    } else {
        let nworkers = 8;
        let q = al_div(nfuncs, nworkers);
        let r = al_mod(nfuncs, nworkers);
        let id0 = xa_cmod_xcmid(cmod);
        let id_step = 10000000;
        let tasks = xa_be_a64_par_tasks_add_nhr(
            xa_be_a64_par_split_tasks_sv(
                funcs,
                0,
                nworkers,
                q,
                r,
                id0,
                id_step,
                cmod,
                fn_lbl_map,
                data_map,
                fast_ra_p,
                check_p,
                sv_m,
                None
            ),
            0,
            nworkers,
            nhr
        );
        let res_vec = pmap_vec(xa_be_a64_par_compile_packed_chunk, tasks);
        let new_id = (id0 + ((nworkers + 1) * id_step));
        xa_be_a64_par_merge_packed_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
    }
}

/// Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
/// below makes this prediction safe even if a future Alien-S construct is not recognized here.
// local
fn xa_be_a64_rt_sv_body(xs: Val, next: Val, deps: Val, fn_lbl_map: Val) -> Val {
    if xs.is_none() {
        if next.is_none() {
            cons(true, deps)
        } else {
            xa_be_a64_rt_sv_body(head(next), tail(next), deps, fn_lbl_map)
        }
    } else if (!pairp(head(xs))) {
        xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
    } else {
        let f = head(xs);
        let op = head(f);
        let __xar_case_k = op;
        if __xar_case_k == sym("ret") {
            if pairp(tail(tail(f))) {
                None
            } else {
                xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
            }
        } else if __xar_case_k == sym("tailcall-clo") {
            None
        } else if __xar_case_k == sym("tailcall") {
            let nm = xa_air_rt_lbl_str(head(tail(f)));
            if al_truthy(&(xa_air_rt_nogc_ext_p(nm))) {
                if al_truthy(&(xa_be_a64_peep_rt_sv_p(nm))) {
                    xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
                } else {
                    None
                }
            } else {
                xa_be_a64_rt_sv_body(tail(xs), next, cons(xa_be_a64_fn_lbl(nm, fn_lbl_map), deps), fn_lbl_map)
            }
        } else if __xar_case_k == sym("impl") {
            xa_be_a64_rt_sv_body(xa_air_rt_pick_impl(tail(f), "aarch64"), cons(tail(xs), next), deps, fn_lbl_map)
        } else {
            xa_be_a64_rt_sv_body(f, cons(tail(xs), next), deps, fn_lbl_map)
        }
    }
}

/// Seed the shared return map and tail dependencies with the original (not lowered) runtime form order.
// local
fn xa_be_a64_rt_sv_init(rforms: Val, fn_lbl_map: Val, sv_m: Val, deps: Val) -> Val {
    if rforms.is_none() {
        xa_be_a64_sv_fixpoint(deps, sv_m)
    } else {
        let hdr = xa_air_rt_parse_routine_hdr(head(rforms));
        let nm = xa_be_a64_fn_lbl(head(hdr), fn_lbl_map);
        let r = xa_be_a64_rt_sv_body(nth(4, hdr), None, None, fn_lbl_map);
        if r.is_none() {
            xa_be_a64_rt_sv_init(tail(rforms), fn_lbl_map, sv_m, deps)
        } else {
            xa_be_a64_rt_sv_init(tail(rforms), fn_lbl_map, map_put(sv_m, nm, true), (if tail(r).is_none() { deps } else { cons(cons(nm, tail(r)), deps) }))
        }
    }
}

/// Confirm global predictions against each lowered AIR-L function and the same tail dependency relation.
// local
fn xa_be_a64_rt_sv_matches_p(fns: Val, fn_lbl_map: Val, sv_m: Val) -> Val {
    if fns.is_none() {
        true
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nm = xa_be_a64_fn_lbl(xa_air_fn_name(fn_), fn_lbl_map);
        let r = xa_be_a64_sv_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, None);
        let ok = (if al_truthy(&(head(r))) { xa_be_a64_sv_deps_ok_p(tail(r), sv_m) } else { None });
        if ((!ok.is_none()) == sv_m.contains_key(nm)) {
            xa_be_a64_rt_sv_matches_p(tail(fns), fn_lbl_map, sv_m)
        } else {
            None
        }
    }
}

/// Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`.
// local
fn xa_be_a64_rr_rt_tasks(bmap: Val, k: Val, nworkers: Val, id0: Val, id_step: Val, cmod: Val, fn_lbl_map: Val, data_map: Val, fast_p: Val, shared: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_a64_rr_rt_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, cmod, fn_lbl_map, data_map, fast_p, shared, cons(
            vec![
                (id0 + ((k + 1) * id_step)),
                reverse(xa_sb_get_val(k, bmap)),
                cmod,
                fn_lbl_map,
                data_map,
                fast_p,
                None,
                shared
            ],
            acc
        ))
    }
}

/// Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path.
// local
fn xa_be_a64_full_rt_chunk(task: Val) -> Val {
    let rt_lbls = nth(3, task);
    let shared = nth(7, task);
    let fns = xa_air_rt_lower_routines(nth(1, task), "aarch64", head(shared));
    let sv_m = tail(shared);
    let cm = xa_be_a64_cmod_chunk_init(nth(2, task), head(task));
    if al_truthy(&(xa_be_a64_rt_sv_matches_p(fns, rt_lbls, sv_m))) {
        xa_be_a64_compile_fns_packed_loop_sv(fns, rt_lbls, nth(4, task), cm, nth(5, task), None, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m)
    } else {
        None
    }
}

/// A prediction mismatch discards every packed worker result before linking.
// local
fn xa_be_a64_full_rt_lowered_p(chunks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        if (!((al_at(chunks, i)).is_none())) {
            xa_be_a64_full_rt_lowered_p(chunks, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L.
pub fn xa_be_a64_compile_full_rt_packed(rforms: Val, sigs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val) -> Val {
    let n = xa_list_len(rforms);
    let nworkers = (if (n >= 120) { 8 } else { 4 });
    let id0 = xa_cmod_xcmid(cmod);
    let id_step = 10000000;
    let sv_m = xa_be_a64_rt_sv_init(rforms, fn_lbl_map, HashMap::new(), None);
    if ((n < 48) || (!xa_cmod_sandbox_p(cmod).is_none())) {
        xa_be_a64_compile_mod_packed_par(xa_air_rt_lower_routines(rforms, "aarch64", sigs), fn_lbl_map, data_map, cmod, None, None)
    } else {
        let bmap = xa_air_rr_deal_loop(rforms, 0, nworkers, HashMap::new());
        let tasks = xa_be_a64_rr_rt_tasks(bmap, 0, nworkers, id0, id_step, cmod, fn_lbl_map, data_map, None, cons(sigs, sv_m), None);
        let res_vec = pmap_vec(xa_be_a64_full_rt_chunk, tasks);
        let new_id = al_wrap((id0 + al_wrap((al_wrap((nworkers + 1)) * id_step))));
        if al_truthy(&(xa_be_a64_full_rt_lowered_p(res_vec, 0, nworkers))) {
            xa_be_a64_par_merge_packed_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
        } else {
            xa_be_a64_compile_mod_packed_par(xa_air_rt_lower_routines(rforms, "aarch64", sigs), fn_lbl_map, data_map, cmod, None, None)
        }
    }
}

/// Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`.
pub fn xa_be_a64_ast_sv_builtin_p(bn: Val) -> Val {
    (
        stringp(bn) &&
        (
            (bn.len() >= 1) &&
            (
                (bn == "+") ||
                (
                    (bn == "-") ||
                    (
                        (bn == "*") ||
                        (
                            (bn == "/") ||
                            (
                                (bn == "mod") ||
                                (
                                    (bn == "fx+") ||
                                    (
                                        (bn == "fx-") ||
                                        (
                                            (bn == "fx*") ||
                                            (
                                                (bn == "fx/") ||
                                                (
                                                    (bn == "fxmod") ||
                                                    (
                                                        (bn == "fxand") ||
                                                        (
                                                            (bn == "fxor") ||
                                                            (
                                                                (bn == "fxxor") ||
                                                                (
                                                                    (bn == "fxshl") ||
                                                                    (
                                                                        (bn == "fxshr") ||
                                                                        (
                                                                            (bn == "fx=") ||
                                                                            (
                                                                                (bn == "fx<") ||
                                                                                (
                                                                                    (bn == "fx<=") ||
                                                                                    (
                                                                                        (bn == "fx>") ||
                                                                                        (
                                                                                            (bn == "fx>=") ||
                                                                                            (
                                                                                                (bn == "=") ||
                                                                                                (
                                                                                                    (bn == "<") ||
                                                                                                    (
                                                                                                        (bn == "<=") ||
                                                                                                        (
                                                                                                            (bn == ">") ||
                                                                                                            (
                                                                                                                (bn == ">=") ||
                                                                                                                (
                                                                                                                    (bn == "eq") ||
                                                                                                                    (
                                                                                                                        (bn == "equal") ||
                                                                                                                        (
                                                                                                                            (bn == "null") ||
                                                                                                                            (
                                                                                                                                (bn == "not") ||
                                                                                                                                (
                                                                                                                                    (bn == "pairp") ||
                                                                                                                                    (
                                                                                                                                        (bn == "symbolp") ||
                                                                                                                                        (
                                                                                                                                            (bn == "stringp") ||
                                                                                                                                            (
                                                                                                                                                (bn == "numberp") ||
                                                                                                                                                (
                                                                                                                                                    (bn == "f64p") ||
                                                                                                                                                    (
                                                                                                                                                        (bn == "vecp") ||
                                                                                                                                                        (
                                                                                                                                                            (bn == "mapp") ||
                                                                                                                                                            (
                                                                                                                                                                (bn == "car") ||
                                                                                                                                                                (
                                                                                                                                                                    (bn == "cdr") ||
                                                                                                                                                                    (
                                                                                                                                                                        (bn == "cadr") ||
                                                                                                                                                                        (
                                                                                                                                                                            (bn == "cddr") ||
                                                                                                                                                                            (
                                                                                                                                                                                (bn == "caar") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (bn == "cdar") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (bn == "cons") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (bn == "list") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (bn == "vec") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (bn == "len") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (bn == "length") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (bn == "at") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (bn == "put") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (bn == "get") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (bn == "get-or") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (bn == "has") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (bn == "del") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (bn == "cat") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (bn == "sub") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (bn == "byte") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (bn == "char-code") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (bn == "char-code-at") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (bn == "substring") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (bn == "reverse") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (bn == "string-append") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (bn == "string-downcase") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (bn == "bytes-concat") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (bn == "bytes-skip-ws") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (bn == "bytes-scan-atom") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (bn == "bytes-find-byte") ||
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (bn == "bytes-find-html-special") ||
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (bn == "str-range-to-sym") ||
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (bn == "str-range-to-str") ||
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (bn == "slice") ||
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (bn == "vec-ref") ||
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (bn == "vec-len") ||
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                (bn == "map") ||
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    (bn == "make-map") ||
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        (bn == "map-get") ||
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            (bn == "map-put") ||
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (bn == "map-get-or") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (bn == "map-has") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (bn == "map-del") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (bn == "map-keys") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (bn == "map-len") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (bn == "int") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (bn == "str") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (bn == "sym") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (bn == "format-sexp") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (bn == "string-to-symbol") ||
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        (bn == "symbol-to-string") ||
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            (bn == "string-to-number") ||
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                (bn == "number-to-string") ||
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    (bn == "error") ||
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        (bn == "string-ref") ||
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            (bn == "append") ||
                                                                                                                                                                                                                                                                                                                                                                                            ((bn == "assoc") || ((bn == "nth") || ((bn == "elt") || (bn == "member"))))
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
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Push tail expression of every `cond` clause onto the AST single-value scan stack.
pub fn xa_be_a64_ast_sv_push_cond(cls: Val, env: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl)))) {
            let tl = (if pairp(tail(cl)) { head(reverse(tail(cl))) } else { head(cl) });
            xa_be_a64_ast_sv_push_cond(tail(cls), env, cons(cons(tl, env), stk))
        } else {
            xa_be_a64_ast_sv_push_cond(tail(cls), env, stk)
        }
    }
}

/// Push tail expression of every `case` clause onto the AST single-value scan stack.
pub fn xa_be_a64_ast_sv_push_case(cls: Val, env: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))) && pairp(tail(cl))) {
            xa_be_a64_ast_sv_push_case(tail(cls), env, cons(cons(head(reverse(tail(cl))), env), stk))
        } else {
            xa_be_a64_ast_sv_push_case(tail(cls), env, stk)
        }
    }
}

/// Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return).
pub fn xa_be_a64_ast_sv_push_all(es: Val, env: Val, stk: Val) -> Val {
    if es.is_none() {
        stk
    } else {
        xa_be_a64_ast_sv_push_all(tail(es), env, cons(cons(head(es), env), stk))
    }
}

/// Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`.
pub fn xa_be_a64_ast_sv_expr_loop(stk: Val, fn_sigs: Val, fn_lbl_map: Val, deps: Val) -> Val {
    if stk.is_none() {
        cons(true, deps)
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let env = tail(it);
        if ((!pairp(e)) || (!al_truthy(&(xa_air_proper_list_p(e))))) {
            xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
        } else if (!symbolp(head(e))) {
            cons(None, None)
        } else {
            let hn0 = symbol_to_string(head(e));
            let is_ali = xa_bi_alias_p(hn0);
            let hn = (if al_truthy(&(is_ali)) { xa_bi_name(hn0) } else { hn0 });
            let args = tail(e);
            if ((hn == "quote") ||
                (hn == "lambda") ||
                (hn == "__xa_vec_lit") ||
                (hn == "__xa_while") ||
                (hn == "__xa_setq") ||
                (hn == "__xa_raw_f64_struct") ||
                (hn == "__xa_raw_f64_ref") ||
                (hn == "__xa_raw_i64_struct") ||
                (hn == "__xa_raw_i64_ref") ||
                (hn == "__xa_plain_vec_p") ||
                (hn == "__xa_raw_f64_struct_p") ||
                (hn == "__xa_raw_i64_struct_p")) {
                xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
            } else if (hn == "values") {
                if (xa_list_len(args) == 1) {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if (hn == "__xa_uniq") {
                xa_be_a64_ast_sv_expr_loop((if pairp(tail(args)) { cons(cons(nth(1, args), env), rem) } else { rem }), fn_sigs, fn_lbl_map, deps)
            } else if ((hn == "progn") || (hn == "with-arena") || (hn == "and")) {
                xa_be_a64_ast_sv_expr_loop((if args.is_none() { rem } else { cons(cons(head(reverse(args)), env), rem) }), fn_sigs, fn_lbl_map, deps)
            } else if (hn == "or") {
                xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_all(args, env, rem), fn_sigs, fn_lbl_map, deps)
            } else if (hn == "if") {
                if tail(args).is_none() {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    let s1 = cons(cons(nth(1, args), env), rem);
                    let s2 = (if pairp(tail(tail(args))) { cons(cons(nth(2, args), env), s1) } else { s1 });
                    xa_be_a64_ast_sv_expr_loop(s2, fn_sigs, fn_lbl_map, deps)
                }
            } else if (hn == "cond") {
                xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_cond(args, env, rem), fn_sigs, fn_lbl_map, deps)
            } else if (hn == "case") {
                if args.is_none() {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_case(tail(args), env, rem), fn_sigs, fn_lbl_map, deps)
                }
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    cons(None, None)
                } else {
                    let nenv = xa_air_l_bind_let_names(head(args), env);
                    let bdy = tail(args);
                    xa_be_a64_ast_sv_expr_loop((if bdy.is_none() { rem } else { cons(cons(head(reverse(bdy)), nenv), rem) }), fn_sigs, fn_lbl_map, deps)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    cons(None, None)
                } else {
                    let nenv = xa_air_l_bind_sym_names(head(args), env);
                    let bdy = tail(tail(args));
                    xa_be_a64_ast_sv_expr_loop((if bdy.is_none() { rem } else { cons(cons(head(reverse(bdy)), nenv), rem) }), fn_sigs, fn_lbl_map, deps)
                }
            } else if (hn == "apply") {
                if (pairp(args) &&
                    symbolp(head(args)) &&
                    al_truthy(&({
                        let an0 = symbol_to_string(head(args));
                        let a_ali = xa_bi_alias_p(an0);
                        let an = (if al_truthy(&(a_ali)) { xa_bi_name(an0) } else { an0 });
                        if al_truthy(&((if al_truthy(&(a_ali)) { a_ali } else { (!(al_truthy(&(xa_sb_has_p(an0, env))))) }))) {
                            (
                                (an == "+") ||
                                (
                                    (an == "*") ||
                                    ((an == "list") || ((an == "vec") || ((an == "append") || (an == "string-append"))))
                                )
                            )
                        } else {
                            None
                        }
                    }))) {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if ((hn == "catch-return") || (hn == "return-val") || (hn == "->>")) {
                cons(None, None)
            } else if al_truthy(&(is_ali)) {
                if al_truthy(&(xa_be_a64_ast_sv_builtin_p(hn))) {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if al_truthy(&(xa_sb_has_p(hn, env))) {
                cons(None, None)
            } else if al_truthy(&(xa_sb_has_p(hn, fn_sigs))) {
                xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, cons(xa_be_a64_fn_lbl(hn, fn_lbl_map), deps))
            } else if al_truthy(&(xa_be_a64_ast_sv_builtin_p(hn))) {
                xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
            } else {
                cons(None, None)
            }
        }
    }
}

/// Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline.
pub fn xa_be_a64_ast_sv_init(defs: Val, fn_sigs: Val, fn_lbl_map: Val, sv_m: Val, deps: Val) -> Val {
    if defs.is_none() {
        cons(sv_m, deps)
    } else {
        let d = head(defs);
        let fname = nth(0, d);
        let sig = xa_sb_get_val(fname, fn_sigs);
        let body = nth(4, d);
        let is_main = nth(5, d);
        if ((!al_truthy(&(is_main))) && (!sig.is_none()) && (!(nth(1, sig) > 1)) && pairp(body)) {
            let flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
            let env0 = xa_air_l_seed_param_names_set(nth(9, d), HashMap::new());
            let sr = xa_be_a64_ast_sv_expr_loop(vec![cons(head(reverse(body)), env0)], fn_sigs, fn_lbl_map, None);
            if al_truthy(&(head(sr))) {
                xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, map_put(sv_m, flbl, true), (if tail(sr).is_none() { deps } else { cons(cons(flbl, tail(sr)), deps) }))
            } else {
                xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, sv_m, deps)
            }
        } else {
            xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, sv_m, deps)
        }
    }
}

/// Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
/// for the fused parallel AArch64 pipeline (`>=64` defs).
pub fn xa_be_a64_compute_ast_sv_lbls(defs: Val, fn_sigs: Val, fn_lbl_map: Val) -> Val {
    let ir = xa_be_a64_ast_sv_init(defs, fn_sigs, fn_lbl_map, HashMap::new(), None);
    if tail(ir).is_none() {
        head(ir)
    } else {
        xa_be_a64_sv_fixpoint(tail(ir), head(ir))
    }
}

/// Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
/// for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
pub fn xa_be_a64_split_fused_chunks_loop(items: Val, k: Val, nworkers: Val, q: Val, r: Val, id0: Val, cmodp: Val, fn_sigs: Val, fn_lbl_map0: Val, top_fn: Val, prof: Val, sv_m: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ck = (q + (if (k < r) { 1 } else { 0 }));
        let pr = xa_be_a64_par_take_drop(items, ck, None);
        let task = vec![
            k,
            (id0 + ((k + 1) * 10000000)),
            ((k + 1) * 1000000),
            head(pr),
            cmodp,
            fn_sigs,
            fn_lbl_map0,
            top_fn,
            prof,
            sv_m
        ];
        xa_be_a64_split_fused_chunks_loop(tail(pr), (k + 1), nworkers, q, r, id0, cmodp, fn_sigs, fn_lbl_map0, top_fn, prof, sv_m, cons(task, acc))
    }
}

/// Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks.
pub fn xa_be_a64_dedup_refs_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(seen, acc)
    } else {
        let x = head(xs);
        if (stringp(x) && (!seen.contains_key(x))) {
            xa_be_a64_dedup_refs_loop(tail(xs), map_put(seen, x, true), cons(x, acc))
        } else {
            xa_be_a64_dedup_refs_loop(tail(xs), seen, acc)
        }
    }
}

/// Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
/// scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
pub fn xa_be_a64_par_fused_chunk_loop(hfuncs: Val, data_kinds: Val, funs: Val, top_fn: Val, prof: Val, sv_m: Val, fn_lbl_map: Val, data_map: Val, bclo_tbl: Val, mod_: Val, sst: Val, target: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val) -> Val {
    if hfuncs.is_none() {
        vec![mod_, sst, jit_p, bclo_seen, bclo_acc, rt_acc]
    } else {
        let afn1 = xa_air_opt_h_fn_dk(head(hfuncs), data_kinds);
        let afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds);
        let afn3 = xa_air_opt_l_fn(afn2);
        let afn4 = (if prof.is_none() { afn3 } else { xa_air_attach_prof_fid_one(afn3, funs, top_fn) });
        let blks = xa_air_fn_blocks(afn4);
        let nb = xa_air_v_nblks(blks);
        let fn_refs = (if al_truthy(&(jit_p)) { None } else { xa_air_rt_shake_scan_blks(blks, 0, nb, None) });
        let br = if al_truthy(&(jit_p)) {
            cons(bclo_seen, bclo_acc)
        } else {
            xa_air_rt_collect_blks_bclos(blks, 0, nb, bclo_tbl, bclo_seen, bclo_acc)
        };
        let nb_seen = head(br);
        let nb_acc = tail(br);
        let jit1 = if al_truthy(&(jit_p)) {
            jit_p
        } else {
            al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn4)),
                || al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    || (if (!(al_eq(nb_acc, bclo_acc))) { xa_air_m4b_any_full_runtime_ref_p(nb_acc) } else { None })
                )
            )
        };
        let rr = if al_truthy(&(jit1)) {
            cons(rt_seen, rt_acc)
        } else {
            xa_be_a64_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        };
        let res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            afn4,
            fn_lbl_map,
            data_map,
            mod_,
            None,
            None,
            target,
            sv_m,
            sym("local")
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let new_mod = nth(1, payload);
            let fn_ir = xa_be_a64_qs_guard_fn_ir(nth(0, payload), new_mod, mod_);
            let nsst = xa_be_a64_stream_add_fn_ir(fn_ir, 0, sst);
            xa_be_a64_par_fused_chunk_loop(tail(hfuncs), data_kinds, funs, top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, xa_be_a64_cmod_reset_code(new_mod), nsst, target, jit1, nb_seen, nb_acc, head(rr), tail(rr))
        }
    }
}

/// Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
/// and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
pub fn xa_be_a64_par_fused_chunk(task: Val) -> Val {
    let k = nth(0, task);
    let base_id = nth(1, task);
    let base_did = nth(2, task);
    let chunk_defs = nth(3, task);
    let cmodp = nth(4, task);
    let fn_sigs = nth(5, task);
    let fn_lbl_map0 = nth(6, task);
    let top_fn = nth(7, task);
    let prof = nth(8, task);
    let sv_m = (if (xa_list_len(task) > 9) { nth(9, task) } else { None });
    let st0 = xa_air_l_mk_st(fn_sigs, HashMap::new(), None, base_did);
    let st0a = xa_air_l_st_set_opts(st0, true, None, None, top_fn);
    let lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None);
    if al_truthy(&(xa_air_err_p(lr))) {
        panic!("{}", tail(lr));
    } else {
        let hfuncs = head(tail(lr));
        let chunk_data = tail(tail(lr));
        let data_map = xa_air_build_data_map_loop(chunk_data, HashMap::new());
        let data_kinds = xa_air_h2l_build_data_kinds(chunk_data, HashMap::new());
        let objpfx = concat("_c", concat(k.to_string(), "_"));
        let fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs, fn_lbl_map0, objpfx, 0);
        let m0a = xa_be_a64_cmod_chunk_init(cmodp, base_id);
        let m0 = xa_be_a64_cmod_set_data(
            m0a,
            xa_air_emit_lam_clos_loop(hfuncs, fn_lbl_map, top_fn, fn_lbl_map0, xa_cmod_xcmdata(m0a))
        );
        let bclo_tbl = xa_air_rt_bclo_table();
        let target = xa_air_ra_target_a64();
        let res = xa_be_a64_par_fused_chunk_loop(hfuncs, data_kinds, xa_cmod_xcmfuns(m0), top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, m0, xa_be_a64_stream_new(0, None), target, None, HashMap::new(), None, HashMap::new(), None);
        let mf = nth(0, res);
        let csst = nth(1, res);
        let jit0 = nth(2, res);
        let bseen0 = nth(3, res);
        let bacc0 = nth(4, res);
        let rt_refs = nth(5, res);
        let chunk = xa_be_a64_stream_finish_chunk(csst);
        let b1 = if al_truthy(&(jit0)) {
            cons(bseen0, bacc0)
        } else {
            xa_air_rt_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0)
        };
        let b2 = if al_truthy(&(jit0)) {
            b1
        } else {
            xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(mf), bclo_tbl, head(b1), tail(b1))
        };
        let b3 = if al_truthy(&(jit0)) {
            b2
        } else {
            xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(mf), bclo_tbl, head(b2), tail(b2))
        };
        let bclo_refs = (if al_truthy(&(jit0)) { None } else { reverse(tail(b3)) });
        let uses_jit_p = (if al_truthy(&(jit0)) { jit0 } else { xa_air_m4b_any_full_runtime_ref_p(bclo_refs) });
        let u_refs = (if al_truthy(&(uses_jit_p)) { None } else { rt_refs });
        xa_air_ok(vec![chunk, mf, u_refs, bclo_refs, uses_jit_p])
    }
}

/// Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag).
pub fn xa_be_a64_par_merge_fused_res(res_vec: Val, idx: Val, nchunks: Val, cmod: Val, new_id: Val, chunks_rev: Val, urefs_rev: Val, bclo_refs: Val, uses_jit_p: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= nchunks) {
        xa_air_ok(
            vec![
                reverse(chunks_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data),
                reverse(urefs_rev),
                bclo_refs,
                uses_jit_p
            ]
        )
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            let ch = nth(0, pl);
            let cm = nth(1, pl);
            let curefs = nth(2, pl);
            let cbclos = nth(3, pl);
            let cjit = nth(4, pl);
            let csymord = xa_cmod_xcmsymord(cm);
            let cstrord = xa_cmod_xcmstrord(cm);
            let cbigord = xa_cmod_xcmbigord(cm);
            let cquos = xa_cmod_xcmquos(cm);
            let cdata = xa_cmod_xcmdata(cm);
            xa_be_a64_par_merge_fused_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, cons(ch, chunks_rev), xa_rev_prepend(curefs, urefs_rev), xa_be_a64_merge_bclos(bclo_refs, cbclos), (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { cjit }), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))
        }
    }
}

/// Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
pub fn xa_be_a64_compile_mod_par_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val, verify_p: Val, check_p: Val) -> Val {
    let vres = if al_truthy(&(verify_p)) {
        xa_air_verify_mod_opts(air_l_mod, allow_priv_p)
    } else {
        vec![true, None]
    };
    if (nth(0, vres)).is_none() {
        xa_air_err(concat("AIR module verification failed: ", xa_be_a64_join_errs(nth(1, vres))))
    } else {
        let dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), HashMap::new());
        xa_be_a64_compile_mod_par(xa_air_mod_funcs(air_l_mod), fn_lbl_map, dm, cmod, fast_ra_p, check_p)
    }
}

/// Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
pub fn xa_be_a64_compile_mod_full_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val, verify_p: Val, check_p: Val) -> Val {
    let vres = if al_truthy(&(verify_p)) {
        xa_air_verify_mod_opts(air_l_mod, allow_priv_p)
    } else {
        vec![true, None]
    };
    if (nth(0, vres)).is_none() {
        xa_air_err(concat("AIR module verification failed: ", xa_be_a64_join_errs(nth(1, vres))))
    } else {
        let dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), HashMap::new());
        xa_be_a64_compile_mod_loop_opts(
            xa_air_mod_funcs(air_l_mod),
            fn_lbl_map,
            dm,
            cmod,
            fast_ra_p,
            check_p,
            None
        )
    }
}

/// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
pub fn xa_be_a64_compile_mod_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val) -> Val {
    xa_be_a64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, true, true)
}

/// Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists.
pub fn xa_be_a64_compile_mod(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val) -> Val {
    xa_be_a64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, None)
}

