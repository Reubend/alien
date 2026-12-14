// [Alien pure view (rust) | 221 fns, 0 structs | 0 effectful]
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

/// Smallest cons-cell count shipped as a global-DAG static image; 16 packs medium quoted lists off the startup heap.
pub fn xa_qs_min_cells() -> Val {
    16
}

/// Whether the global static quote DAG totals 64Ki+ cells, the compiler-sized case `xa-qs-prefault-ir` serves.
pub fn xa_qs_prefault_p(ncells: Val) -> Val {
    (ncells >= 65536)
}

/// Direct-spine cons-cell counter for static quote eligibility: walks `x` with work stack `stk`, returning total cons
/// cells or -1 at the first vector/map/other non-encodable value without pushing nil/atom tails onto `stk`.
// local
fn xa_qs_cells_walk(x: Val, stk: Val, n: i64) -> i64 {
    if pairp(x) {
        let hd = head(x);
        let tl = tail(x);
        if al_truthy(&(xa_qs_marker_p(hd))) {
            -1
        } else if pairp(hd) {
            if pairp(tl) {
                xa_qs_cells_walk(hd, cons(tl, stk), al_wrap((n + 1)))
            } else if (tl.is_none() || numberp(tl) || f64p(tl) || stringp(tl) || symbolp(tl)) {
                xa_qs_cells_walk(hd, stk, al_wrap((n + 1)))
            } else {
                -1
            }
        } else if (hd.is_none() || numberp(hd) || f64p(hd) || stringp(hd) || symbolp(hd)) {
            if pairp(tl) {
                xa_qs_cells_walk(tl, stk, al_wrap((n + 1)))
            } else if (tl.is_none() || numberp(tl) || f64p(tl) || stringp(tl) || symbolp(tl)) {
                if stk.is_none() {
                    al_wrap((n + 1))
                } else {
                    xa_qs_cells_walk(head(stk), tail(stk), al_wrap((n + 1)))
                }
            } else {
                -1
            }
        } else {
            -1
        }
    } else if (x.is_none() || numberp(x) || f64p(x) || stringp(x) || symbolp(x)) {
        if stk.is_none() {
            n
        } else {
            xa_qs_cells_walk(head(stk), tail(stk), n)
        }
    } else {
        -1
    }
}

/// Count the cons cells of the quoted data on the work stack `stk` while every atom has a static encoding (nil,
/// numbers, strings, symbols); -1 at the first vector or map literal or other value.
pub fn xa_qs_cells_loop(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        n
    } else {
        xa_qs_cells_walk(head(stk), tail(stk), n)
    }
}

/// True when quoted datum `qv` ships as a lazily unpacked static image: an encodable pair of at least
/// `xa-qs-min-cells` cells.
pub fn xa_qs_static_p(qv: Val) -> Val {
    (pairp(qv) && (xa_qs_cells_loop(vec![qv], 0) >= xa_qs_min_cells()))
}

/// Static quote slot labels added to the quote list `qs` in front of the pre-compile list `old`.
pub fn xa_qs_new_lbls(qs: Val, old: Val, mod_: Val, acc: Val) -> Val {
    if (qs.is_none() || al_eq(qs, old)) {
        acc
    } else {
        let ent = head(qs);
        xa_qs_new_lbls(tail(qs), old, mod_, if al_truthy(&(xa_qs_static_p(tail(ent)))) {
            cons(xa_obj_sym("xq_", head(ent), mod_), acc)
        } else {
            acc
        })
    }
}

/// True when slot label `s` appears in `lbls`.
pub fn xa_qs_lbl_in_p(s: Val, lbls: Val) -> Val {
    if lbls.is_none() {
        None
    } else if (s == head(lbls)) {
        true
    } else {
        xa_qs_lbl_in_p(s, tail(lbls))
    }
}

/// True when an instruction's operand list `ops` references any static quote slot in `lbls`.
pub fn xa_qs_ins_has_p(ops: Val, lbls: Val) -> Val {
    if (!pairp(ops)) {
        None
    } else if (stringp(head(ops)) && al_truthy(&(xa_qs_lbl_in_p(head(ops), lbls)))) {
        true
    } else {
        xa_qs_ins_has_p(tail(ops), lbls)
    }
}

/// Rewrite one function's final IR so every instruction touching a static quote slot first runs `call xa_qs_chk`,
/// which leaves the flags and all registers intact.
pub fn xa_qs_rewrite_ir(ir: Val, lbls: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        let hit = (if pairp(ins) { xa_qs_ins_has_p(tail(ins), lbls) } else { None });
        xa_qs_rewrite_ir(tail(ir), lbls, cons(ins, (if al_truthy(&(hit)) { cons(vec![9, "xa_qs_chk"], acc) } else { acc })))
    }
}

/// Resolve non-pair, non-nil, non-small-fixnum atom `x` to `(list lbl tag qmod1 wide-m1 wide-rev1 nwide1)` for `xa-qs-hc-u`.
// local
fn xa_qs_atom_info(x: Val, qmod: Val, wide_m: Val, wide_rev: Val, nwide: Val) -> Val {
    if f64p(x) {
        let pr = xa_cmod_add_quote(x, qmod);
        vec![xa_obj_sym("xq_", head(pr), tail(pr)), 2, tail(pr), wide_m, wide_rev, nwide]
    } else if numberp(x) {
        if al_truthy(&(xa_fixnum_fits(x))) {
            let hit = wide_m.get(x);
            if (!hit.is_none()) {
                vec![hit, 2, qmod, wide_m, wide_rev, nwide]
            } else {
                let lbl = xa_obj_sym("xqw_", nwide, qmod);
                vec![
                    lbl,
                    2,
                    qmod,
                    map_put(wide_m, x, lbl),
                    cons(cons(lbl, (x * 8)), wide_rev),
                    al_wrap((nwide + 1))
                ]
            }
        } else {
            let pr = xa_cmod_intern_big(x.to_string(), qmod);
            vec![xa_obj_sym("xbig_", head(pr), tail(pr)), 2, tail(pr), wide_m, wide_rev, nwide]
        }
    } else if stringp(x) {
        if (x.len() == 0) {
            vec!["rt_val_empty_str", 2, qmod, wide_m, wide_rev, nwide]
        } else {
            let pr = xa_cmod_intern_str(x, qmod);
            vec![xa_obj_sym("xstr_", head(pr), tail(pr)), 4, tail(pr), wide_m, wide_rev, nwide]
        }
    } else {
        let low = string_downcase(x.to_string());
        if (low == "t") {
            vec!["rt_val_t", 2, qmod, wide_m, wide_rev, nwide]
        } else {
            let pr = xa_cmod_intern_sym(low, qmod);
            vec![xa_obj_sym("xsym_", head(pr), tail(pr)), 2, tail(pr), wide_m, wide_rev, nwide]
        }
    }
}

/// Little-endian 8-byte image word for wide fixnum `w` (may exceed fixnum range, split into two 32-bit halves).
pub fn xa_qs_word_bytes(w: Val) -> Val {
    if ((w >= -1152921504606846976) && (w <= 1152921504606846975)) {
        bytes_u64(w)
    } else {
        let lo = al_mod(w, 4294967296);
        let hi = al_mod(al_div((w - lo), 4294967296), 4294967296);
        bytes_concat(vec![bytes_u32(lo), bytes_u32(hi)])
    }
}

/// Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
// local
fn xa_qs_push_cell(car_w: Val, cdr_w: Val, acc: Val) -> Val {
    if (cdr_w < 268435456) {
        cons(bytes_u64((car_w | al_wrap((cdr_w << 32)))), acc)
    } else {
        cons(bytes_u32(cdr_w), cons(bytes_u32(car_w), acc))
    }
}

/// Fused in-place `!map`/`!vec` bottom-up DAG hash-conser for static quotes using unique `(vec)` sentinel `mark`
/// (collision-free since `xa-qs-static-p` rejects vectors), eliminating per-pair vector/HAMT copies and tag conses.
// local
// !unique: src_m: !map, hc_f: !map, hc_s: !map, misc: !vec
fn xa_qs_hc_u(sq: Val, roots_rev: Val, qid: Val, stk: Val, w_stk: Val, mark: Val, src_m: HashMap<Val, Val>, hc_f: HashMap<Val, Val>, hc_s: HashMap<Val, Val>, misc: Vec<Val>, bytes_rev: Val, ncells: i64) -> Val {
    if stk.is_none() {
        let roots1 = cons(cons(qid, (head(w_stk) >> 3)), roots_rev);
        if sq.is_none() {
            vec![
                reverse(roots1),
                vec![
                    al_at(misc, 0),
                    src_m,
                    al_at(misc, 1),
                    al_at(misc, 2),
                    al_at(misc, 3),
                    al_at(misc, 4),
                    al_at(misc, 5),
                    hc_f,
                    hc_s,
                    bytes_rev,
                    ncells
                ]
            ]
        } else {
            let ent = head(sq);
            xa_qs_hc_u(tail(sq), roots1, head(ent), vec![tail(ent)], None, mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        }
    } else {
        let top = head(stk);
        let rem = tail(stk);
        if al_eq(top, mark) {
            let cdr_w = head(w_stk);
            let w1 = tail(w_stk);
            let car_w = head(w1);
            let w2 = tail(w1);
            let fast_p = ((car_w < 1073741824) && (cdr_w < 1073741824));
            let k = if al_truthy(&(fast_p)) {
                (al_wrap((car_w << 30)) | cdr_w)
            } else {
                ((car_w * 4294967296) + cdr_w)
            };
            let hit = (if al_truthy(&(fast_p)) { hc_f.get(k) } else { hc_s.get(k) });
            if (!hit.is_none()) {
                xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((hit << 3)) | 1), w2), mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
            } else {
                let _chk = if (ncells >= 536870912) {
                    panic!("{}", "xa-qs-intern-pair: DAG cell index overflow")
                } else {
                    None
                };
                xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((ncells << 3)) | 1), w2), mark, src_m, (if al_truthy(&(fast_p)) { map_put(hc_f, k, ncells) } else { hc_f }), (if al_truthy(&(fast_p)) { hc_s } else { map_put(hc_s, k, ncells) }), misc, xa_qs_push_cell(car_w, cdr_w, bytes_rev), al_wrap((ncells + 1)))
            }
        } else if pairp(top) {
            xa_qs_hc_u(sq, roots_rev, qid, cons(head(top), cons(tail(top), cons(mark, rem))), w_stk, mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        } else if top.is_none() {
            xa_qs_hc_u(sq, roots_rev, qid, rem, cons(7, w_stk), mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        } else if (numberp(top) && (!f64p(top)) && (top >= -268435456) && (top <= 268435455)) {
            let w0 = al_wrap((top * 8));
            xa_qs_hc_u(sq, roots_rev, qid, rem, cons((if (w0 < 0) { (w0 + 4294967296) } else { w0 }), w_stk), mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        } else {
            let info = xa_qs_atom_info(top, al_at(misc, 0), al_at(misc, 3), al_at(misc, 4), al_at(misc, 5));
            let lbl = nth(0, info);
            let tag = nth(1, info);
            let m1: Vec<Val> = vec_set(
                vec_set(vec_set(vec_set(misc, 0, nth(2, info)), 3, nth(3, info)), 4, nth(4, info)),
                5,
                nth(5, info)
            ); // !unique
            let hit = src_m.get(lbl);
            if (!hit.is_none()) {
                xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((hit << 3)) | tag), w_stk), mark, src_m, hc_f, hc_s, m1, bytes_rev, ncells)
            } else {
                let idx = al_at(m1, 2);
                let _chk = if (idx >= 536870912) {
                    panic!("{}", "xa-qs-src-word: source table index overflow")
                } else {
                    None
                };
                let m2: Vec<Val> = vec_set(vec_set(m1, 1, cons(lbl, al_at(m1, 1))), 2, al_wrap((idx + 1))); // !unique
                xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((idx << 3)) | tag), w_stk), mark, map_put(src_m, lbl, idx), hc_f, hc_s, m2, bytes_rev, ncells)
            }
        }
    }
}

/// Hash-cons every static quote of `sq` (`(qid . datum)` entries) into one shared DAG; returns `#(roots-fwd st)`.
pub fn xa_qs_images_loop(sq: Val, roots_rev: Val, st: Val) -> Val {
    if sq.is_none() {
        vec![reverse(roots_rev), st]
    } else {
        let ent = head(sq);
        let s1 = al_at(st, 1);
        let s7 = al_at(st, 7);
        let s8 = al_at(st, 8);
        let src_m: HashMap<Val, Val> = if (s1.len() == 0) {
            HashMap::new()
        } else {
            xa_air_copy_to_umap(map_keys(s1), s1, HashMap::new())
        }; // !unique
        let hc_f: HashMap<Val, Val> = if (s7.len() == 0) {
            HashMap::new()
        } else {
            xa_air_copy_to_umap(map_keys(s7), s7, HashMap::new())
        }; // !unique
        let hc_s: HashMap<Val, Val> = if (s8.len() == 0) {
            HashMap::new()
        } else {
            xa_air_copy_to_umap(map_keys(s8), s8, HashMap::new())
        }; // !unique
        let misc: Vec<Val> = vec![al_at(st, 0), al_at(st, 2), al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 6)]; // !unique
        xa_qs_hc_u(tail(sq), roots_rev, head(ent), vec![tail(ent)], None, vec![], src_m, hc_f, hc_s, misc, al_at(st, 9), al_at(st, 10))
    }
}

/// Static quote entries of the emission-ordered quote list `rquos`, kept in order.
pub fn xa_qs_static_quos(rquos: Val, acc: Val) -> Val {
    if rquos.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_qs_static_p(tail(head(rquos))))) {
        xa_qs_static_quos(tail(rquos), cons(head(rquos), acc))
    } else {
        xa_qs_static_quos(tail(rquos), acc)
    }
}

/// Build a map of static quote IDs for O(1) filtering in `xa-qs-eager-quos`.
pub fn xa_qs_qid_set(sq: Val, m: Val) -> Val {
    if sq.is_none() {
        m
    } else {
        xa_qs_qid_set(tail(sq), map_put(m, head(head(sq)), true))
    }
}

/// The emission-ordered quote list `rquos` without the static entries in `sq-m`: the quotes `xa_init_program` builds.
pub fn xa_qs_eager_quos(rquos: Val, sq_m: Val, acc: Val) -> Val {
    if rquos.is_none() {
        reverse(acc)
    } else if sq_m.contains_key(head(head(rquos))) {
        xa_qs_eager_quos(tail(rquos), sq_m, acc)
    } else {
        xa_qs_eager_quos(tail(rquos), sq_m, cons(head(rquos), acc))
    }
}

/// Prepend wide-fixnum 8-byte data slots onto reversed data accumulator `acc`.
// local
fn xa_qs_wide_items(ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        let w = head(ws);
        xa_qs_wide_items(tail(ws), cons(vec![48, xa_qs_word_bytes(tail(w))], cons(vec![0, head(w)], acc)))
    }
}

/// Prepend `(root-byte-off+1, &xq_<qid>)` pairs for each static quote onto reversed data accumulator `acc`.
// local
fn xa_qs_root_items(roots: Val, mod_: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let r = head(roots);
        xa_qs_root_items(tail(roots), mod_, cons(
            vec![47, xa_obj_sym("xq_", head(r), mod_)],
            cons(vec![46, al_wrap((al_wrap((tail(r) * 24)) + 1))], acc)
        ))
    }
}

/// Prepend the source table entries (labels in index order) onto `acc`.
pub fn xa_qs_src_items(lbls: Val, acc: Val) -> Val {
    if lbls.is_none() {
        acc
    } else {
        xa_qs_src_items(tail(lbls), cons(vec![47, head(lbls)], acc))
    }
}

/// User-data records for the compact global DAG (`xa_qs_state`, wide fixnums, `xa_qs_src`, `xa_qs_roots`, `xqp_all`)
/// followed by the 16-aligned `.bss` target buffer `xa_qs_cells` (moved to NOBITS by `xa-rt-bss-split`).
pub fn xa_qs_data(roots: Val, wide_rev: Val, srcs: Val, packed_bytes: Val, ncells: Val, mod_: Val) -> Val {
    let bss_bytes = (al_wrap((al_wrap((ncells * 24)) + 15)) & -16);
    reverse(
        {
            let __th_1 = vec![
                vec![46, bss_bytes],
                vec![46, xa_list_len(roots)],
                vec![46, ncells],
                vec![46, 0],
                vec![46, 0],
                vec![46, 0],
                vec![0, "xa_qs_state"],
                vec![50]
            ];
            let __th_2 = xa_qs_wide_items(reverse(wide_rev), __th_1);
            let __th_3 = cons(vec![0, "xa_qs_src"], __th_2);
            let __th_4 = xa_qs_src_items(srcs, __th_3);
            let __th_5 = cons(vec![0, "xa_qs_roots"], __th_4);
            let __th_6 = xa_qs_root_items(roots, mod_, __th_5);
            let __th_7 = cons(vec![0, "xqp_all"], __th_6);
            let __th_8 = cons(vec![48, packed_bytes], __th_7);
            let __th_9 = cons(vec![51], __th_8);
            let __th_10 = cons(vec![0, "xa_qs_cells"], __th_9);
            cons(vec![49, bss_bytes], __th_10)
        }
    )
}

/// Append one field unpack of `xa_qs_fix`: load u32 `[rdi+src-off]`, decode tag 1 (DAG cell), 2 (source slot),
/// 4 (static string), or sign-extended small fixnum / nil (7), and store the 64-bit value at `[rdx+dst-off]`.
pub fn xa_qs_fix_field_ir(src_off: Val, dst_off: Val, sfx: Val, acc: Val) -> Val {
    let la = concat(".Lxa_qs_fa", sfx);
    let lb = concat(".Lxa_qs_fb", sfx);
    let lc = concat(".Lxa_qs_fc", sfx);
    let le = concat(".Lxa_qs_fe", sfx);
    xa_asm(
        acc,
        mov_rm32(0, 7, src_off),
        mov_rr(9, 0),
        and_ri(9, 7),
        cmp_ri(9, 1),
        jcc("ne", la),
        shr_ri(0, 3),
        imul_rri(0, 0, 24),
        add_rr(0, 6),
        add_ri(0, 1),
        jmp(le),
        label(la),
        cmp_ri(9, 2),
        jcc("ne", lb),
        shr_ri(0, 3),
        mov_rx64(0, 8, 0),
        mov_rm(0, 0, 0),
        jmp(le),
        label(lb),
        cmp_ri(9, 4),
        jcc("ne", lc),
        shr_ri(0, 3),
        mov_rx64(0, 8, 0),
        add_ri(0, 2),
        jmp(le),
        label(lc),
        shl_ri(0, 32),
        sar_ri(0, 32),
        label(le),
        mov_mr(2, dst_off, 0)
    )
}

/// Raw `xa_qs_chk` / `xa_qs_fix` routines (forward IR). `xa_qs_chk` returns immediately when `[xa_qs_state]` is set;
/// otherwise it takes the spin lock at `[xa_qs_state+8]`, optionally kicks `rt_w2s_qs_pf_kick` on `xa_qs_cells`,
/// runs `xa_qs_fix` to unpack `xqp_all` into `.bss` `xa_qs_cells` and populate all `xq_*` root slots, publishes the
/// flag and unlocks while preserving flags and every register.
pub fn xa_qs_routines_ir() -> Val {
    let pushfq = bytes_byte(156);
    let popfq = bytes_byte(157);
    let a0 = xa_asm(
        None,
        label("xa_qs_chk"),
        ascii(pushfq),
        push(0),
        mov_rrip(0, "xa_qs_state"),
        test_rr(0, 0),
        jcc("e", ".Lxa_qs_slow"),
        pop(0),
        ascii(popfq),
        ret(),
        label(".Lxa_qs_slow"),
        push(3),
        push(1),
        push(2),
        push(6),
        push(7),
        push(8),
        push(9),
        push(10),
        push(11),
        lea_rip(3, "xa_qs_state"),
        mov_rm(0, 3, 16),
        cmp_ri(0, 1),
        jcc("ne", ".Lxa_qs_retry"),
        mov_rgs(0, 224),
        push(0),
        mov_rr(3, 4),
        and_ri(4, -16),
        lea_rip(7, "xa_qs_state"),
        add_ri(7, 16),
        lea_rip(6, "xa_qs_cells"),
        mov_rm(2, 7, 24),
        add_rr(2, 6),
        call("rt_w2s_qs_pf_kick"),
        mov_rr(4, 3),
        pop(0),
        mov_gsr(224, 0),
        lea_rip(3, "xa_qs_state"),
        label(".Lxa_qs_retry"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_out"),
        mov_ri(0, 0),
        mov_ri(1, 1),
        lock_cmpxchg_mr(3, 8, 1),
        jcc("ne", ".Lxa_qs_spin"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_unlock"),
        call("xa_qs_fix"),
        mov_ri(0, 1),
        mov_mr(3, 0, 0),
        label(".Lxa_qs_unlock"),
        mov_ri(0, 0),
        mov_mr(3, 8, 0),
        jmp(".Lxa_qs_out"),
        label(".Lxa_qs_spin"),
        pause(),
        jmp(".Lxa_qs_retry"),
        label(".Lxa_qs_out"),
        pop(11),
        pop(10),
        pop(9),
        pop(8),
        pop(7),
        pop(6),
        pop(2),
        pop(1),
        pop(3),
        pop(0),
        ascii(popfq),
        ret()
    );
    xa_qs_fix_ir(a0)
}

/// Append leaf `xa_qs_fix` IR onto reversed accumulator `a0` and return the combined forward IR list.
/// Unpacks `xqp_all` into `.bss` `xa_qs_cells` and populates `xa_qs_roots` without touching `rsp`/`rbp`/XMM.
pub fn xa_qs_fix_ir(a0: Val) -> Val {
    let a1 = xa_asm(
        a0,
        label("xa_qs_fix"),
        lea_rip(6, "xa_qs_cells"),
        mov_rr(2, 6),
        lea_rip(7, "xqp_all"),
        mov_rm(1, 3, 24),
        lea_rip(8, "xa_qs_src"),
        mov_ri(11, 6152),
        label(".Lxa_qs_cell"),
        test_rr(1, 1),
        jcc("e", ".Lxa_qs_roots"),
        mov_mr(2, 0, 11)
    );
    let a2 = xa_qs_fix_field_ir(4, 16, "d", xa_qs_fix_field_ir(0, 8, "a", a1));
    reverse(
        xa_asm(
            a2,
            add_ri(7, 8),
            add_ri(2, 24),
            sub_ri(1, 1),
            jmp(".Lxa_qs_cell"),
            label(".Lxa_qs_roots"),
            lea_rip(7, "xa_qs_roots"),
            mov_rm(1, 3, 32),
            label(".Lxa_qs_rloop"),
            test_rr(1, 1),
            jcc("e", ".Lxa_qs_done"),
            mov_rm(0, 7, 0),
            add_rr(0, 6),
            mov_rm(9, 7, 8),
            mov_mr(9, 0, 0),
            add_ri(7, 16),
            sub_ri(1, 1),
            jmp(".Lxa_qs_rloop"),
            label(".Lxa_qs_done"),
            ret()
        )
    )
}

/// Startup IR run first in `xa_init_program` when the global DAG has 64Ki+ cells: it calls `rt_w2s_qs_prefault`
/// over the `.bss` cell buffer `[xa_qs_cells, xa_qs_cells + bss_bytes)`.
pub fn xa_qs_prefault_ir() -> Val {
    reverse(
        xa_asm(
            None,
            lea_rip(7, "xa_qs_state"),
            add_ri(7, 16),
            lea_rip(6, "xa_qs_cells"),
            mov_rm(2, 7, 24),
            add_rr(2, 6),
            call("rt_w2s_qs_prefault")
        )
    )
}

/// `xa-air-m4b-compile-init-program` for the par-fused M4b paths, whose workers rewrote every static quote slot load
/// (`xa-qs-rewrite-ir`). Returns `((cmod . sst) . qs-data)`: static quotes are hash-consed into one compact global
/// DAG unpacked lazily into `.bss` `xa_qs_cells`, while small quotes stay in `xa_init_program`.
pub fn xa_air_m4b_compile_init_program_qs(cmod: Val, top_fn: Val, sst: Val) -> Val {
    let qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None);
    let sq = xa_qs_static_quos(reverse(xa_cmod_xcmquos(qmod0)), None);
    if sq.is_none() {
        cons(xa_air_m4b_init_program_core(qmod0, reverse(xa_cmod_xcmquos(qmod0)), top_fn, sst, None), None)
    } else {
        let st0 = vec![
            qmod0,
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            HashMap::new(),
            None,
            0
        ];
        let ir = xa_qs_images_loop(sq, None, st0);
        let st1 = al_at(ir, 1);
        let qmod1 = al_at(st1, 0);
        let ncells = al_at(st1, 10);
        let pre_ir = (if al_truthy(&(xa_qs_prefault_p(ncells))) { xa_qs_prefault_ir() } else { None });
        let eager = xa_qs_eager_quos(reverse(xa_cmod_xcmquos(qmod1)), xa_qs_qid_set(sq, HashMap::new()), None);
        let ipr = xa_air_m4b_init_program_core(qmod1, eager, top_fn, sst, pre_ir);
        let sst2 = xa_stream_add_ir(xa_qs_routines_ir(), 4194304, tail(ipr));
        let packed = bytes_concat(reverse(al_at(st1, 9)));
        cons(
            cons(head(ipr), sst2),
            xa_qs_data(al_at(ir, 0), al_at(st1, 5), reverse(al_at(st1, 2)), packed, ncells, qmod1)
        )
    }
}

/// Build pooled AOT data, then append the separately laid-out static quote images when present.
pub fn xa_air_m4b_user_data_qs(mod_: Val, qsd: Val) -> Val {
    let data = xa_build_user_data_pooled(mod_);
    if qsd.is_none() {
        data
    } else {
        xa_append_fast(data, qsd)
    }
}

/// Compile `xa_init_program` for M4b ELF binaries, honoring `rt_opt_sbworker` skip and 16-byte stack alignment.
pub fn xa_air_m4b_compile_init_program(cmod: Val, top_fn: Val, sst: Val) -> Val {
    let qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None);
    xa_air_m4b_init_program_core(qmod0, reverse(xa_cmod_xcmquos(qmod0)), top_fn, sst, None)
}

/// Init program body over the code-reset module `qmod0`, building the emission-ordered quotes `rquos`; the forward
/// IR `pre-ir` runs right after the prologue, before symbol interning.
pub fn xa_air_m4b_init_program_core(qmod0: Val, rquos: Val, top_fn: Val, sst: Val, pre_ir: Val) -> Val {
    let initregs = vec![3, 14, 15];
    let ctx0 = make_xa_fnctx("", "", None, None, 0, 0, None, None, None, None, None, initregs, 0, None);
    if (xa_list_len(rquos) >= 16) {
        let pi = xa_init_preintern_quotes(rquos, 0, 0, 0, None, qmod0);
        let maxs = nth(0, pi);
        let totw = nth(1, pi);
        let wquos = nth(2, pi);
        let smod2 = nth(3, pi);
        let nslots0 = (3 + maxs);
        let nslots = (if ((nslots0 & 1) == 0) { al_wrap((nslots0 + 1)) } else { nslots0 });
        let objpfx = xa_cmod_xcmobjpfx(smod2);
        let pbuf0 = xa_asm(None, label("xa_init_program"));
        let pbuf1 = xa_rt_pro_with(nslots, 0, pbuf0);
        let pbuf2 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, xa_rev_prepend(pre_ir, pbuf1));
        let pbuf3 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, pbuf2);
        let sst1 = xa_stream_add_ir(xa_peephole_for_mod(reverse(pbuf3), smod2), 4194304, sst);
        let sst2 = xa_init_stream_par_quotes(wquos, rquos, totw, 0, xa_cmod_o2_p(smod2), smod2, 4194304, sst1);
        let fbuf = xa_asm(None, call("rt_freeze_const_globals"));
        let topcode = if xa_cmod_xcmtops(smod2).is_none() {
            None
        } else {
            xa_asm(None, call(concat("xfn_", top_fn)))
        };
        let tpr = xa_emit_init_topcode(topcode, true, smod2, fbuf);
        let smod2b = tail(tpr);
        let tbuf = xa_rt_epi_onto(head(tpr));
        let sst3 = xa_stream_add_ir(xa_peephole_for_mod(reverse(tbuf), smod2b), 4194304, sst2);
        let smod3 = xa_cmod_upd(smod2b, _code, None);
        cons(smod3, sst3)
    } else {
        let rq = xa_init_quotes_loop(rquos, ctx0, qmod0);
        let ctx2 = head(rq);
        let qmod1 = tail(rq);
        let quocode = reverse(xa_cmod_xcmcode(qmod1));
        let smod2 = xa_cmod_upd(qmod1, _code, None);
        let objpfx = xa_cmod_xcmobjpfx(smod2);
        let nslots0 = (3 + xa_fnctx_xfcmaxslot(ctx2));
        let nslots = (if ((nslots0 & 1) == 0) { al_wrap((nslots0 + 1)) } else { nslots0 });
        let buf = xa_asm(None, label("xa_init_program"));
        let buf_2 = xa_rt_pro_with(nslots, 0, buf);
        let buf_3 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, xa_rev_prepend(pre_ir, buf_2));
        let buf_4 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_3);
        let buf_5 = xa_rev_prepend(quocode, buf_4);
        let buf_6 = xa_asm(buf_5, call("rt_freeze_const_globals"));
        let topcode = if xa_cmod_xcmtops(smod2).is_none() {
            None
        } else {
            xa_asm(None, call(concat("xfn_", top_fn)))
        };
        let tpr = xa_emit_init_topcode(topcode, true, smod2, buf_6);
        let smod2b = tail(tpr);
        let buf_7 = xa_rt_epi_onto(head(tpr));
        let opt = xa_peephole_for_mod(reverse(buf_7), smod2b);
        let sst2 = xa_stream_add_ir(opt, 4194304, sst);
        let smod3 = xa_cmod_upd(smod2b, _code, None);
        cons(smod3, sst2)
    }
}

/// Resolve referenced builtin closure labels (`rt_clo_*`) to their underlying runtime function names as tree-shaking roots.
pub fn xa_air_m4b_bclo_target_fns(refs: Val, tbl: Val, acc: Val) -> Val {
    if refs.is_none() {
        acc
    } else {
        let hit = xa_sb_get(head(refs), tbl);
        if hit.is_none() {
            xa_air_m4b_bclo_target_fns(tail(refs), tbl, acc)
        } else {
            xa_air_m4b_bclo_target_fns(tail(refs), tbl, cons(nth(0, tail(hit)), acc))
        }
    }
}

/// Deduplicate a concatenated list of builtin closure label names while preserving first-seen order.
pub fn xa_air_m4b_merge_bclos_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (xa_sb_get(x, seen)).is_none() {
            xa_air_m4b_merge_bclos_loop(tail(xs), xa_sb_put(x, true, seen), cons(x, acc))
        } else {
            xa_air_m4b_merge_bclos_loop(tail(xs), seen, acc)
        }
    }
}

/// Merge two builtin-closure reference lists without duplicates.
pub fn xa_air_m4b_merge_bclos(a: Val, b: Val) -> Val {
    xa_air_m4b_merge_bclos_loop(xa_append_fast(a, b), HashMap::new(), None)
}

/// Runtime functions the fixed M4b trampolines, startup and CLI paths call in every static ELF, whatever the program.
pub fn xa_air_m4b_static_rt_roots() -> Val {
    vec![
        "rt_gc_run",
        "rt_intern_buf",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth",
        "rt_fatal_str",
        "rt_b_vec",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_freeze_const_globals",
        "rt_find_export",
        "rt_write_cstr",
        "rt_write_all",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_prim_oob",
        "rt_sb_stack_err",
        "rt_alloc",
        "rt_alloc_slow",
        "rt_rem_slot",
        "rt_cli_env_telemetry",
        "rt_print_profile"
    ]
}

/// Minimal startup roots for compact shaken static ELFs (`dd-p` adds `m4b_parse_cli_dashdash` deps when `cli-args` is live).
pub fn xa_air_m4b_static_rt_roots_compact(dd_p: Val) -> Val {
    let base = vec![
        "rt_intern_buf",
        "rt_freeze_const_globals",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_find_export",
        "rt_write_cstr",
        "rt_write_all",
        "rt_cli_env_telemetry",
        "rt_print_profile",
        "rt_fatal_str",
        "rt_call_clo"
    ];
    if al_truthy(&(dd_p)) {
        cons("rt_w1s_str_from_cstr", cons("rt_b_cons", base))
    } else {
        base
    }
}

/// Runtime calls only the generic startup dispatcher emits; an exported xa-cli-main already owns argument handling.
pub fn xa_air_m4b_generic_cli_roots() -> Val {
    vec![
        "rt_cstr_to_num",
        "rt_b_parse_lisp",
        "rt_cli_args_list",
        "rt_apply_list",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_cli_file_arg",
        "rt_cli_aln_file_arg",
        "rt_cli_aln_manifest",
        "rt_cli_validate_flags",
        "rt_cli_run_repl",
        "rt_cli_run_comp_daemon",
        "rt_cli_emit_result"
    ]
}

/// Check every exported function in `names` against `funs`: mode `'zero` requires arity == 0, `'repl` checks arity == 2 or -1.
// local
fn xa_air_m4b_exports_arity_loop(names: Val, cmod: Val, funs: Val, mode: Val) -> Val {
    if names.is_none() {
        al_eq(mode, sym("zero"))
    } else {
        let nm = head(names);
        if (!(al_truthy(&(xa_air_m4b_export_p(cmod, nm))))) {
            xa_air_m4b_exports_arity_loop(tail(names), cmod, funs, mode)
        } else {
            let rec = xa_sb_get_val(nm, funs);
            let ar = (if pairp(rec) { nth(1, rec) } else { -1 });
            if al_eq(mode, sym("zero")) {
                if (numberp(ar) && (ar == 0)) {
                    xa_air_m4b_exports_arity_loop(tail(names), cmod, funs, mode)
                } else {
                    None
                }
            } else if (numberp(ar) && ((ar == 2) || (ar == -1))) {
                true
            } else {
                xa_air_m4b_exports_arity_loop(tail(names), cmod, funs, mode)
            }
        }
    }
}

/// True when every exported function in `cmod` has fixed arity 0 (so CLI argument flags cannot invoke any export).
pub fn xa_air_m4b_exports_all_zero_p(cmod: Val) -> Val {
    if (!cmod.is_none()) {
        xa_air_m4b_exports_arity_loop(xa_cmod_xcmfunord(cmod), cmod, xa_cmod_xcmfuns(cmod), sym("zero"))
    } else {
        None
    }
}

/// True when at least one exported function in `cmod` can serve as a 2-arg `--repl-step` handler (arity 2 or variadic).
pub fn xa_air_m4b_exports_has_repl_step_p(cmod: Val) -> Val {
    if (!cmod.is_none()) {
        xa_air_m4b_exports_arity_loop(xa_cmod_xcmfunord(cmod), cmod, xa_cmod_xcmfuns(cmod), sym("repl"))
    } else {
        None
    }
}

/// Compute the shaken x86-64 trampoline bitmask from `cli-main-p`, kept runtime set `rt-kept`, `u-refs`, and `bclo-refs0`.
pub fn xa_air_m4b_tramp_mask_from_kept(cli_main_p: Val, rt_kept: Val, u_refs: Val, bclo_refs0: Val) -> Val {
    let m0 = (if al_truthy(&(cli_main_p)) { 1 } else { 0 });
    let m1 = (if al_truthy(&(xa_sb_has_p("rt_gc_run", rt_kept))) { (m0 | 2) } else { m0 });
    let try_p = al_or(
        xa_sb_has_p("rt_b_xa_try", rt_kept),
        || al_or(
            xa_air_rt_refs_use_try_p(u_refs),
            || al_or(
                xa_sb_has_p("rt_w2p_try_fresh_arena", rt_kept),
                || xa_sb_has_p("rt_w2p_exec_future_inline_try", rt_kept)
            )
        )
    );
    let catch_p = if (!al_truthy(&(try_p))) {
        al_or(
            xa_sb_has_p("rt_catch_barrier", rt_kept),
            || al_or(
                xa_sb_has_p("rt_unwind_return", rt_kept),
                || al_or(
                    xa_sb_has_p("rt_bad_ret", rt_kept),
                    || al_or(
                        xa_sb_has_p("rt_w2p_call_clo_barrier", rt_kept),
                        || al_or(
                            xa_air_rt_in_list_p("rt_catch_barrier", u_refs),
                            || xa_air_rt_in_list_p("rt_unwind_return", u_refs)
                        )
                    )
                )
            )
        )
    } else {
        None
    };
    let m2 = (if al_truthy(&(try_p)) { (m1 | 4) } else { (if al_truthy(&(catch_p)) { (m1 | 1024) } else { m1 }) });
    let m3 = if (al_truthy(&(xa_sb_has_p("rt_clone_thread", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_pal_spawn_thread", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_pal_thread_spawn", rt_kept)))) {
        (m2 | 8)
    } else {
        m2
    };
    let m4 = if (al_truthy(&(xa_sb_has_p("rt_tail_guard", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_tail_guard_chk", rt_kept))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_tail_guard", u_refs)))) {
        (m3 | 32)
    } else {
        m3
    };
    let m5 = if (al_truthy(&(xa_sb_has_p("rt_call_clo_vec", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_b_apply", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_w1s_apply", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_apply_list", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_apply_list_plain", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_w2p_task_vec_entry", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_call_clo_task_vec", rt_kept)))) {
        (m4 | 64)
    } else {
        m4
    };
    let m6 = if (al_truthy(&(xa_sb_has_p("rt_b_cli_args", rt_kept))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_b_cli_args", u_refs))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0)))) {
        (m5 | 128)
    } else {
        m5
    };
    let sblj_p = if al_truthy(&(try_p)) {
        try_p
    } else {
        al_or(
            xa_sb_has_p("rt_fatal_str", rt_kept),
            || al_or(
                xa_sb_has_p("rt_b_error", rt_kept),
                || al_or(
                    xa_sb_has_p("rt_w2s_error_uncaught", rt_kept),
                    || al_or(
                        xa_sb_has_p("rt_sb_longjmp", rt_kept),
                        || al_or(
                            xa_sb_has_p("rt_jit_invoke_tramp", rt_kept),
                            || xa_sb_has_p("rt_w2p_actor_catch", rt_kept)
                        )
                    )
                )
            )
        )
    };
    let m7 = (if al_truthy(&(sblj_p)) { (m6 | 256) } else { m6 });
    let m8 = if (al_truthy(&(xa_sb_has_p("rt_crc32c_raw", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_crc32c_hw", rt_kept)))) {
        (m7 | 512)
    } else {
        m7
    };
    let m9 = if (al_truthy(&(xa_sb_has_p("rt_w1d_vec_writable", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_x64_wr_slow", rt_kept))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_w1d_vec_writable", u_refs)))) {
        (m8 | 2048)
    } else {
        m8
    };
    let m10 = if (al_truthy(&(xa_sb_has_p("rt_soft_f64_floor", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_soft_f64_ceil", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_soft_f64_trunc", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_soft_f64_round", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_b_f64_floor", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_b_f64_ceil", rt_kept))) ||
            al_truthy(&(xa_sb_has_p("rt_b_f64_trunc", rt_kept))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_soft_f64_floor", u_refs))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_soft_f64_ceil", u_refs))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_soft_f64_trunc", u_refs))) ||
            al_truthy(&(xa_air_rt_in_list_p("rt_has_sse41", u_refs)))) {
        (m9 | 4096)
    } else {
        m9
    };
    if al_truthy(&(xa_air_rt_in_list_p("rt_has_avx512vl_dq", u_refs))) {
        (m10 | 8192)
    } else {
        m10
    }
}

/// Prove the startup lookup for export name `nm` succeeds using the exact export rules of `xa-build-user-data`.
pub fn xa_air_m4b_export_p(cmod: Val, nm: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(nm, xa_cmod_xcmfuns(cmod)))) {
        if al_truthy(&(xa_str_in_list_p(nm, xa_cmod_xcmfunord(cmod)))) {
            {
                let exps = xa_cmod_xcmexports(cmod);
                if exps.is_none() {
                    (xa_sb_get_val(nm, xa_cmod_xcmlocals(cmod))).is_none()
                } else {
                    xa_str_in_list_p(nm, exps)
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Prove the startup lookup succeeds using the same export rules as xa-build-user-data, not mere name presence.
pub fn xa_air_m4b_main_export_p(cmod: Val) -> Val {
    xa_air_m4b_export_p(cmod, "xa-cli-main")
}

/// True when `cmod` exports both `--compile-daemon` hooks (`xa-daemon-prefix` and `xa-daemon-compile`).
pub fn xa_air_m4b_daemon_export_p(cmod: Val) -> Val {
    if al_truthy(&(xa_air_m4b_export_p(cmod, "xa-daemon-prefix"))) {
        xa_air_m4b_export_p(cmod, "xa-daemon-compile")
    } else {
        None
    }
}

/// Build the set of runtime functions directly called by M4b trampolines, quote/bignum init, and builtin closures for RT tree-shaking.
pub fn xa_air_m4b_extra_roots_opts(cmod: Val, bclo_refs: Val, bclo_tbl: Val, uses_jit_p: Val) -> Val {
    let base = xa_air_m4b_static_rt_roots();
    let r0a = if al_truthy(&(xa_air_m4b_main_export_p(cmod))) {
        base
    } else {
        xa_rev_prepend(xa_air_m4b_generic_cli_roots(), base)
    };
    let r0 = if al_truthy(&(uses_jit_p)) {
        cons("rt_sandbox_worker_main", cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", r0a)))
    } else {
        r0a
    };
    let __th_1 = (if xa_cmod_xcmbigord(cmod).is_none() { r0 } else { cons("rt_cstr_to_num", r0) });
    let __th_2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod), None, __th_1);
    xa_air_m4b_bclo_target_fns(bclo_refs, bclo_tbl, __th_2)
}

/// True when the shaken runtime retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
// local
fn xa_rt_shani_needed_p(rt_names: Val) -> Val {
    xa_air_m4b_rt_shani_needed_p(rt_names)
}

/// Emit minimal fallback stubs for shaken-out JIT/sandbox CLI entrypoints (`rt_sandbox_worker_main`, `rt_w2s_jit_cli_*`) in non-JIT M4b builds.
/// `rt-names` is the name -> t membership map of the kept runtime routines.
pub fn xa_air_m4b_nonjit_stubs_ir(rt_names: Val) -> Val {
    let a0 = None;
    let a1 = if (xa_sb_has_p("rt_sandbox_worker_main", rt_names)).is_none() {
        xa_asm(a0, label("rt_sandbox_worker_main"), mov_ri(7, 1), mov_ri(0, 231), syscall())
    } else {
        a0
    };
    let a2 = if (!(al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_exec", rt_names))) ||
            al_truthy(&(xa_sb_has_p("rt_aot_jit_cli_exec", rt_names))))) {
        xa_asm(a1, label("rt_w2s_jit_cli_exec"), mov_ri(7, 1), mov_ri(0, 231), syscall())
    } else {
        a1
    };
    let a3 = if (xa_sb_has_p("rt_w2s_jit_cli_cleanup", rt_names)).is_none() {
        xa_asm(a2, label("rt_w2s_jit_cli_cleanup"), ret())
    } else {
        a2
    };
    let base = reverse(xa_air_m4b_standalone_jit_stubs(xa_air_rt_standalone_jit_alts(), rt_names, a3));
    let with_shani = if al_truthy(&(xa_rt_shani_needed_p(rt_names))) {
        xa_append_fast(base, reverse(xa_air_m4b_tramp_shani_only_ir(None)))
    } else {
        base
    };
    let with_aead = if al_truthy(&(xa_rt_aead_needed_p(rt_names))) {
        xa_append_fast(with_shani, xa_rt_aead_x64_ir())
    } else {
        with_shani
    };
    let with_ecc = if al_truthy(&(xa_rt_ecc_needed_p(rt_names))) {
        xa_append_fast(with_aead, xa_rt_ecc_x64_ir())
    } else {
        with_aead
    };
    let with_modexp = if al_truthy(&(xa_rt_modexp_needed_p(rt_names))) {
        xa_append_fast(with_ecc, xa_rt_modexp_x64_ir())
    } else {
        with_ecc
    };
    if al_truthy(&(xa_rt_ffi_bmi2_needed_p(rt_names))) {
        xa_append_fast(with_modexp, xa_rt_ffi_bmi2_x64_ir())
    } else {
        with_modexp
    }
}

/// Emit the 16 `rt_err_i64_r0..15` compatibility stubs jumping to `rt_err_not_num` for JIT-emitted code in M4b binaries.
pub fn xa_air_m4b_jit_err_i64_stubs(i: Val, acc: Val) -> Val {
    if (i > 15) {
        acc
    } else {
        xa_air_m4b_jit_err_i64_stubs((i + 1), xa_asm(acc, label(concat("rt_err_i64_r", i.to_string())), jmp("rt_err_not_num")))
    }
}

/// Emit JIT runtime compatibility bridges (`rt_bytes_notstr`, `rt_cons_slow`, `rt_f64_xmm0_to_int`, `rt_err_i64_r*`) and AEAD + ECC HW leaves for M4b.
pub fn xa_air_m4b_jit_compat_ir() -> Val {
    xa_append_fast(
        reverse(
            xa_air_m4b_jit_err_i64_stubs(0, xa_asm(
                None,
                label("rt_bytes_notstr"),
                jmp("rt_err_not_str"),
                label("rt_f64_xmm0_to_int"),
                movq_rx(1, 0),
                shr_ri(1, 52),
                and_ri(1, 2047),
                cmp_ri(1, 2047),
                jcc("e", "rt_err_type"),
                cvttsd2si_rx(7, 0),
                mov_ri(1, 1),
                shl_ri(1, 63),
                cmp_rr(7, 1),
                jcc("ne", "rt_i64_to_val"),
                movq_rx(1, 0),
                mov_ri(2, 50144),
                shl_ri(2, 48),
                cmp_rr(1, 2),
                jcc("ne", "rt_err_type"),
                jmp("rt_i64_to_val")
            ))
        ),
        xa_append_fast(
            reverse(xa_air_m4b_tramp_shani_only_ir(None)),
            xa_append_fast(
                xa_rt_aead_x64_ir(),
                xa_append_fast(xa_rt_ecc_x64_ir(), xa_append_fast(xa_rt_modexp_x64_ir(), xa_rt_ffi_bmi2_x64_ir()))
            )
        )
    )
}

/// Append unseen string references from `xs` into `acc` while updating the deduplication map `seen`.
pub fn xa_air_m4b_dedup_refs_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(seen, acc)
    } else {
        let x = head(xs);
        if (stringp(x) && (xa_sb_get(x, seen)).is_none()) {
            xa_air_m4b_dedup_refs_loop(tail(xs), xa_sb_put(x, true, seen), cons(x, acc))
        } else {
            xa_air_m4b_dedup_refs_loop(tail(xs), seen, acc)
        }
    }
}

/// Scan newly prepended prefix `[cur .. stop)` of a bclo accumulator for full-runtime references in O(delta).
// local
fn xa_air_m4b_any_full_rt_until_p(cur: Val, stop: Val) -> Val {
    if (cur.is_none() || al_eq(cur, stop)) {
        None
    } else if al_truthy(&(xa_air_m4b_full_runtime_ref_p(head(cur)))) {
        true
    } else {
        xa_air_m4b_any_full_rt_until_p(tail(cur), stop)
    }
}

/// Lower one fused worker chunk `hfuncs` through H-opt -> H2L -> L-opt -> optional `--profile` fid tag,
/// collecting runtime-shaker refs, builtin-closure refs (or raw `"rt_clo_*"` candidates when `bclo-tbl` is `'raw`),
/// optional `hrel` param metadata (`meta`), and JIT usage. Returns `(list lfuncs jit bseen bacc rt-acc meta)`.
// local
fn xa_air_m4b_par_fused_lower_loop(hfuncs: Val, data_kinds: Val, bclo_tbl: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val, pctx: Val, kd_ctx: Val, meta: Val, acc: Val) -> Val {
    if hfuncs.is_none() {
        vec![reverse(acc), jit_p, bclo_seen, bclo_acc, rt_acc, meta]
    } else {
        let it = head(hfuncs);
        let afn2 = if al_eq(head(it), sym("ptw-l")) {
            xa_air_opt_kd_apply_one(tail(it), kd_ctx)
        } else {
            xa_air_opt_kd_apply_one(
                xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds),
                kd_ctx
            )
        };
        let meta1 = (if meta.is_none() { None } else { xa_air_m4b_hrel_meta_push(afn2, kd_ctx, meta) });
        let afn3 = if al_eq(head(it), sym("ptw-l")) {
            xa_air_m4b_opt_l_fn_post_ro(afn2, None)
        } else {
            xa_air_m4b_opt_l_fn(afn2)
        };
        let afn4 = (if pctx.is_none() { afn3 } else { xa_air_attach_prof_fid_one(afn3, head(pctx), tail(pctx)) });
        let blks = xa_air_fn_blocks(afn3);
        let nb = xa_air_v_nblks(blks);
        let fn_refs = (if al_truthy(&(jit_p)) { None } else { xa_air_rt_shake_scan_blks(blks, 0, nb, None) });
        let br = if al_truthy(&(jit_p)) {
            cons(bclo_seen, bclo_acc)
        } else {
            xa_air_m4b_collect_blks_bclos(blks, nb, bclo_tbl, bclo_seen, bclo_acc)
        };
        let nb_seen = head(br);
        let nb_acc = tail(br);
        let jit1 = if al_truthy(&(jit_p)) {
            jit_p
        } else {
            al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn3)),
                || al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    || xa_air_m4b_any_full_rt_until_p(nb_acc, bclo_acc)
                )
            )
        };
        let rr = if al_truthy(&(jit1)) {
            cons(rt_seen, rt_acc)
        } else {
            xa_air_m4b_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        };
        xa_air_m4b_par_fused_lower_loop(tail(hfuncs), data_kinds, bclo_tbl, jit1, nb_seen, nb_acc, head(rr), tail(rr), pctx, kd_ctx, meta1, cons(afn4, acc))
    }
}

/// Compile and stream already-lowered chunk `lfuncs` with chunk-wide GC and no-heap-regs facts.
// local
fn xa_air_m4b_par_fused_be_loop(lfuncs: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    if lfuncs.is_none() {
        vec![mod_, sst, sdefs]
    } else {
        let res = xa_be_x64_compile_fn_with_facts_nhr(
            head(lfuncs),
            fn_lbl_map,
            data_map,
            mod_,
            None,
            None,
            target,
            None,
            nogc_fns,
            nhr_ctx
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_mod = nth(1, payload);
            let opt0 = xa_peephole_o2(ir_list);
            let nq = xa_cmod_xcmquos(new_mod);
            let qsl = if al_eq(nq, xa_cmod_xcmquos(mod_)) {
                None
            } else {
                xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod_), new_mod, None)
            };
            let opt = (if qsl.is_none() { opt0 } else { xa_qs_rewrite_ir(opt0, qsl, None) });
            let streamed = xa_par_stream_fn(opt, sst, sdefs);
            let nsst = head(streamed);
            let nsdefs = tail(streamed);
            xa_air_m4b_par_fused_be_loop(tail(lfuncs), fn_lbl_map, data_map, xa_par_reset_code(new_mod), nsst, nsdefs, target, nogc_fns, nhr_ctx)
        }
    }
}

/// Fast 1-pass streaming fused M4b worker loop for known full-JIT builds (`jit-p` already true, `meta` nil), skipping dead
/// runtime-shaker and builtin-closure scans per function while preserving exact output code and quote rewrites.
// local
fn xa_air_m4b_par_fused_stream_jit_loop(hfuncs: Val, data_kinds: Val, fn_lbl_map: Val, data_map: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, ptw_nogc: Val, nhr_ctx: Val, bclo_seen: Val, bclo_acc: Val, rt_acc: Val, pctx: Val, kd_ctx: Val) -> Val {
    if hfuncs.is_none() {
        vec![mod_, sst, sdefs, true, bclo_seen, bclo_acc, rt_acc, None]
    } else {
        let it = head(hfuncs);
        let afn2 = if al_eq(head(it), sym("ptw-l")) {
            (if kd_ctx.is_none() { tail(it) } else { xa_air_opt_kd_apply_one(tail(it), kd_ctx) })
        } else {
            {
                let l0 = xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds);
                if kd_ctx.is_none() {
                    l0
                } else {
                    xa_air_opt_kd_apply_one(l0, kd_ctx)
                }
            }
        };
        let afn3 = if al_eq(head(it), sym("ptw-l")) {
            xa_air_m4b_opt_l_fn_post_ro(afn2, None)
        } else {
            xa_air_m4b_opt_l_fn(afn2)
        };
        let afn4 = (if pctx.is_none() { afn3 } else { xa_air_attach_prof_fid_one(afn3, head(pctx), tail(pctx)) });
        let res = xa_be_x64_compile_fn_with_facts_nhr(
            afn4,
            fn_lbl_map,
            data_map,
            mod_,
            None,
            None,
            target,
            None,
            ptw_nogc,
            nhr_ctx
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_mod = nth(1, payload);
            let opt0 = xa_peephole_o2(ir_list);
            let nq = xa_cmod_xcmquos(new_mod);
            let qsl = if al_eq(nq, xa_cmod_xcmquos(mod_)) {
                None
            } else {
                xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod_), new_mod, None)
            };
            let opt = (if qsl.is_none() { opt0 } else { xa_qs_rewrite_ir(opt0, qsl, None) });
            let streamed = xa_par_stream_fn(opt, sst, sdefs);
            xa_air_m4b_par_fused_stream_jit_loop(tail(hfuncs), data_kinds, fn_lbl_map, data_map, xa_par_reset_code(new_mod), head(streamed), tail(streamed), target, ptw_nogc, nhr_ctx, bclo_seen, bclo_acc, rt_acc, pctx, kd_ctx)
        }
    }
}

/// Streaming 1-pass fused M4b worker loop for large chunks (>128 fns): drops each AIR-L function immediately after
/// codegen so nursery/GC pressure stays O(1), while forwarding whole-PTW `ptw-nogc` + `nhr-ctx` facts.
// local
fn xa_air_m4b_par_fused_stream_loop(hfuncs: Val, data_kinds: Val, fn_lbl_map: Val, data_map: Val, bclo_tbl: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, ptw_nogc: Val, nhr_ctx: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val, pctx: Val, kd_ctx: Val, meta: Val) -> Val {
    if hfuncs.is_none() {
        vec![mod_, sst, sdefs, jit_p, bclo_seen, bclo_acc, rt_acc, meta]
    } else if (al_truthy(&(jit_p)) && meta.is_none()) {
        xa_air_m4b_par_fused_stream_jit_loop(hfuncs, data_kinds, fn_lbl_map, data_map, mod_, sst, sdefs, target, ptw_nogc, nhr_ctx, bclo_seen, bclo_acc, rt_acc, pctx, kd_ctx)
    } else {
        let it = head(hfuncs);
        let afn2 = if al_eq(head(it), sym("ptw-l")) {
            xa_air_opt_kd_apply_one(tail(it), kd_ctx)
        } else {
            xa_air_opt_kd_apply_one(
                xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds),
                kd_ctx
            )
        };
        let meta1 = (if meta.is_none() { None } else { xa_air_m4b_hrel_meta_push(afn2, kd_ctx, meta) });
        let afn3 = if al_eq(head(it), sym("ptw-l")) {
            xa_air_m4b_opt_l_fn_post_ro(afn2, None)
        } else {
            xa_air_m4b_opt_l_fn(afn2)
        };
        let afn4 = (if pctx.is_none() { afn3 } else { xa_air_attach_prof_fid_one(afn3, head(pctx), tail(pctx)) });
        let blks = xa_air_fn_blocks(afn3);
        let nb = xa_air_v_nblks(blks);
        let fn_refs = (if al_truthy(&(jit_p)) { None } else { xa_air_rt_shake_scan_blks(blks, 0, nb, None) });
        let br = if al_truthy(&(jit_p)) {
            cons(bclo_seen, bclo_acc)
        } else {
            xa_air_m4b_collect_blks_bclos(blks, nb, bclo_tbl, bclo_seen, bclo_acc)
        };
        let nb_seen = head(br);
        let nb_acc = tail(br);
        let jit1 = if al_truthy(&(jit_p)) {
            jit_p
        } else {
            al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn3)),
                || al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    || xa_air_m4b_any_full_rt_until_p(nb_acc, bclo_acc)
                )
            )
        };
        let rr = if al_truthy(&(jit1)) {
            cons(rt_seen, rt_acc)
        } else {
            xa_air_m4b_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        };
        let afn4b = if ((!al_truthy(&(jit_p))) &&
                (!al_truthy(&(jit1))) &&
                (!kd_ctx.is_none()) &&
                xa_cmod_sandbox_p(mod_).is_none()) {
            xa_air_opt_no_sb2_fn(afn4)
        } else {
            afn4
        };
        let res = xa_be_x64_compile_fn_with_facts_nhr(
            afn4b,
            fn_lbl_map,
            data_map,
            mod_,
            None,
            None,
            target,
            None,
            ptw_nogc,
            nhr_ctx
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_mod = nth(1, payload);
            let opt0 = xa_peephole_o2(ir_list);
            let nq = xa_cmod_xcmquos(new_mod);
            let qsl = if al_eq(nq, xa_cmod_xcmquos(mod_)) {
                None
            } else {
                xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod_), new_mod, None)
            };
            let opt = (if qsl.is_none() { opt0 } else { xa_qs_rewrite_ir(opt0, qsl, None) });
            let streamed = xa_par_stream_fn(opt, sst, sdefs);
            xa_air_m4b_par_fused_stream_loop(tail(hfuncs), data_kinds, fn_lbl_map, data_map, bclo_tbl, xa_par_reset_code(new_mod), head(streamed), tail(streamed), target, ptw_nogc, nhr_ctx, jit1, nb_seen, nb_acc, head(rr), tail(rr), pctx, kd_ctx, meta1)
        }
    }
}

/// Union two optional string-set maps (`a` and `b`), returning nil when both are empty.
// local
fn xa_air_m4b_union_sets(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        xa_air_m4b_union_keys(map_keys(b), a)
    }
}

// local
fn xa_air_m4b_union_keys(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_m4b_union_keys(tail(ks), map_put(acc, head(ks), true))
    }
}

/// Merge chunk-local `nhr-ctx` with precomputed whole-PTW `nhr-m` (`nil` or map).
// local
fn xa_air_m4b_merge_nhr_ctx(nhr_ctx: Val, ptw_nhr: Val, target: Val) -> Val {
    if ptw_nhr.is_none() {
        nhr_ctx
    } else if (pairp(nhr_ctx) && al_truthy(&(xa_cmod_map_p(head(nhr_ctx))))) {
        cons(xa_air_m4b_union_sets(head(nhr_ctx), ptw_nhr), tail(nhr_ctx))
    } else {
        cons(ptw_nhr, xa_air_ra_target_x64_for_nhr(target))
    }
}

/// Fused M4b worker inner loop with optional precomputed whole-PTW facts and optional `hrel` metadata capture (`want-meta`).
pub fn xa_air_m4b_par_fused_chunk_loop_meta(hfuncs: Val, data_kinds: Val, fn_lbl_map: Val, data_map: Val, bclo_tbl: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val, pctx: Val, kd_ctx: Val, ptw_facts: Val, want_meta: Val) -> Val {
    let ptw_nogc = (if pairp(ptw_facts) { head(ptw_facts) } else { None });
    let ptw_nhr = (if pairp(ptw_facts) { tail(ptw_facts) } else { None });
    let meta0 = (if al_truthy(&(want_meta)) { vec![sym("meta")] } else { None });
    if (xa_list_len(hfuncs) > 128) {
        xa_air_m4b_par_fused_stream_loop(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod_, sst, sdefs, target, ptw_nogc, if ptw_nhr.is_none() {
            cons(sym("local"), xa_air_ra_target_x64_for_nhr(target))
        } else {
            cons(ptw_nhr, xa_air_ra_target_x64_for_nhr(target))
        }, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, meta0)
    } else {
        let lr = xa_air_m4b_par_fused_lower_loop(hfuncs, data_kinds, bclo_tbl, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, meta0, None);
        let lfuncs0 = nth(0, lr);
        let lfuncs = if ((!al_truthy(&(jit_p))) &&
                (!(al_truthy(&(nth(1, lr))))) &&
                (!kd_ctx.is_none()) &&
                xa_cmod_sandbox_p(mod_).is_none()) {
            xa_air_opt_no_sb2_fns(lfuncs0, None)
        } else {
            lfuncs0
        };
        let nogc_fns = xa_air_m4b_union_sets(xa_be_x64_compute_nogc_fns(lfuncs), ptw_nogc);
        let nhr_ctx = xa_air_m4b_merge_nhr_ctx(xa_be_x64_mk_nhr_ctx(lfuncs, target), ptw_nhr, target);
        let br = xa_air_m4b_par_fused_be_loop(lfuncs, fn_lbl_map, data_map, mod_, sst, sdefs, target, nogc_fns, nhr_ctx);
        vec![nth(0, br), nth(1, br), nth(2, br), nth(1, lr), nth(2, lr), nth(3, lr), nth(4, lr), nth(5, lr)]
    }
}

/// Fused M4b worker inner loop with optional precomputed whole-PTW `(ptw-nogc . ptw-nhr)` facts.
pub fn xa_air_m4b_par_fused_chunk_loop_ex(hfuncs: Val, data_kinds: Val, fn_lbl_map: Val, data_map: Val, bclo_tbl: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val, pctx: Val, kd_ctx: Val, ptw_facts: Val) -> Val {
    xa_air_m4b_par_fused_chunk_loop_meta(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod_, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, ptw_facts, None)
}

/// Fused M4b worker inner loop (wrapper without precomputed PTW facts).
pub fn xa_air_m4b_par_fused_chunk_loop(hfuncs: Val, data_kinds: Val, fn_lbl_map: Val, data_map: Val, bclo_tbl: Val, mod_: Val, sst: Val, sdefs: Val, target: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val, pctx: Val, kd_ctx: Val) -> Val {
    xa_air_m4b_par_fused_chunk_loop_ex(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod_, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, None)
}

/// Whether source-level instrumentation requires preserving M4b calls as written.
pub fn xa_air_m4b_no_inline_p(cmod: Val, prof: Val) -> Val {
    if al_truthy(&(prof)) {
        prof
    } else {
        al_or(xa_cmod_trace_fn(cmod), || xa_cmod_contracts_p(cmod))
    }
}

/// Find private inlinees using the -O2 inliner's 95-node AST screen, without admitting a self-recursive peel.
pub fn xa_air_m4b_inline_candidates(names: Val, funs: Val, counts: Val, utbl: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let name = head(names);
        let count = xa_o2_cc_get(name, counts);
        let rec = xa_sb_get_val(name, funs);
        let body = nth(3, rec);
        let uniq = tail(xa_uq_utbl_get(name, utbl));
        let cost = if ((count > 0) &&
                (count <= 3) &&
                (nth(1, rec) <= 6) &&
                pairp(body) &&
                tail(body).is_none() &&
                uniq.is_none()) {
            xa_o2_inline_ast_loop(body, name, funs, 0, 0, 0)
        } else {
            None
        };
        xa_air_m4b_inline_candidates(tail(names), funs, counts, utbl, if (al_truthy(&(cost)) && (nth(1, cost) == 0) && ((count == 1) || (head(cost) <= 35))) {
            map_put(acc, name, count)
        } else {
            acc
        })
    }
}

/// Thin inlinee screen over every definition the private screen did not pick: called at least once, non-recursive, at
/// most 8 parameters, none unique, and a single-form body of at most 16 AST nodes (accessor-style getters and the thin
/// wrappers a module exports over its private kernels). Maps a private name to 0 and any other name to -1; the lowered
/// body must still fit the thin AIR budget (`xa-air-m4b-thin-fits-p`).
// local
fn xa_air_m4b_inline_thin_cands(names: Val, funs: Val, counts: Val, utbl: Val, privs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let name = head(names);
        let rec = xa_sb_get_val(name, funs);
        let body = nth(3, rec);
        let cost = if ((!acc.contains_key(name)) &&
                (xa_o2_cc_get(name, counts) > 0) &&
                numberp(nth(1, rec)) &&
                (nth(1, rec) <= 8) &&
                pairp(body) &&
                tail(body).is_none() &&
                (tail(xa_uq_utbl_get(name, utbl))).is_none()) {
            xa_o2_inline_ast_loop(body, name, funs, 0, 0, 0)
        } else {
            None
        };
        xa_air_m4b_inline_thin_cands(tail(names), funs, counts, utbl, privs, if (al_truthy(&(cost)) &&
                (nth(1, cost) == 0) &&
                (head(cost) <= (if al_truthy(&(xa_sb_has_p(name, privs))) { 28 } else { 16 }))) {
            map_put(acc, name, (if al_truthy(&(xa_sb_has_p(name, privs))) { 0 } else { -1 }))
        } else {
            acc
        })
    }
}

/// Reuse the -O2 inliner's call-site cost estimate for private callees (count >= 1) and add the thin screen's entries
/// (0 for private, -1 for exported names). Dead-definition removal separately proves there are no references.
pub fn xa_air_m4b_inline_plan(cmod: Val) -> Val {
    let locals = xa_cmod_xcmlocals(cmod);
    let names = xa_cmod_xcmfunord(cmod);
    let exports = xa_build_name_set(xa_cmod_xcmexports(cmod), None);
    let private = xa_air_m4b_inline_private(names, locals, exports, None);
    let funs = xa_cmod_xcmfuns(cmod);
    let utbl = xa_cmod_utbl(cmod);
    let counts = xa_o2_cc_defuns(names, funs, xa_o2_cc_scan(xa_cmod_xcmtops(cmod), "", funs, HashMap::new()));
    xa_air_m4b_inline_thin_cands(names, funs, counts, utbl, xa_build_name_set(private, None), if private.is_none() {
        HashMap::new()
    } else {
        xa_air_m4b_inline_candidates(private, funs, counts, utbl, HashMap::new())
    })
}

/// Collect only private definitions which are not named in an explicit export list.
pub fn xa_air_m4b_inline_private(names: Val, locals: Val, exports: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let name = head(names);
        xa_air_m4b_inline_private(tail(names), locals, exports, if (al_truthy(&(xa_sb_get_val(name, locals))) && (!(al_truthy(&(xa_sb_has_p(name, exports)))))) {
            cons(name, acc)
        } else {
            acc
        })
    }
}

/// Reject context-sensitive ops and ownership facts before reusing the AIR-H instruction cloner.
pub fn xa_air_m4b_inline_safe_insts(insts: Val, i: Val, n: Val, vt: Val, kinds: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_at(insts, i);
        let op = xa_air_inst_op(ins);
        if (!((op == "h.catch.enter") ||
                (op == "h.catch.exit") ||
                (op == "h.arena.enter") ||
                (op == "h.arena.exit") ||
                (op == "h.clo.new") ||
                (op == "h.case") ||
                (op == "call.clo") ||
                (op == "h.mv.call") ||
                ((op == "call.rt") &&
                    al_truthy(&(xa_air_v_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(ins)))))))) {
            if (!al_truthy(&(xa_air_v_is_consuming_p(ins)))) {
                if (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))))) {
                    if (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt))))) {
                        if al_truthy(&(xa_air_m4b_inline_data_ok_p(xa_air_inst_args(ins), kinds))) {
                            xa_air_m4b_inline_safe_insts(insts, al_wrap((i + 1)), n, vt, kinds)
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
}

/// `xa-air-opt-h-inline-data-ok-p` that also admits a boxed `f64` literal (immutable shared data, as the single M4b data
/// list makes every label module-wide), so an `f64` kernel comparing against `0.0` stays inlinable.
// local
fn xa_air_m4b_inline_data_ok_p(args: Val, kinds: Val) -> Val {
    if args.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) &&
        (kinds.get(xa_air_v_op_arg1(head(args)).to_string()) == "f64")) {
        xa_air_m4b_inline_data_ok_p(tail(args), kinds)
    } else if al_truthy(&(xa_air_opt_h_inline_data_ok_p(vec![head(args)], kinds))) {
        xa_air_m4b_inline_data_ok_p(tail(args), kinds)
    } else {
        None
    }
}

/// Normalize a fixed-width forwarding tail call so each cloned exit can jump to the caller's continuation.
pub fn xa_air_m4b_inline_returning_block(blk: Val, sigs: Val, nrets: Val, rets: Val, used: Val, next: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let args = xa_air_term_args(term);
    let op = xa_air_term_op(term);
    let sig = (if (op == "tailcall") { xa_sb_get_val(xa_air_v_callee_name(args), sigs) } else { None });
    let tret = if (al_truthy(&(sig)) && (xa_list_len(sig) > 5) && pairp(nth(5, sig))) {
        tail(nth(5, sig))
    } else {
        "val"
    };
    if (!al_truthy(&(xa_air_v_tailcall_op_p(op)))) {
        cons(blk, next)
    } else if (al_truthy(&(sig)) &&
        xa_air_term_attrs(term).is_none() &&
        (nth(1, sig) == nrets) &&
        (((nrets == 1) && (tret == head(rets))) || ((nrets > 1) && al_truthy(&(nth(4, sig)))))) {
        let fr = xa_air_m4b_inline_results(rets, used, next, None);
        let dsts = head(fr);
        let c = xa_air_mk_inst(
            dsts,
            "call",
            args,
            xa_air_m4b_inline_call_facts(sig, nrets, tret),
            xa_air_term_src(term),
            (if (nrets > 1) { vec![vec!["mv-exact", true]] } else { None })
        );
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_list_to_vec(reverse(cons(c, xa_air_opt_vec_to_rev_list(insts, 0, insts.len(), None))));
        let ret = xa_air_mk_term("ret", xa_air_m4b_inline_result_ops(dsts, None), xa_air_term_src(term), None);
        cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                ret,
                xa_air_blk_attrs(blk)
            ),
            tail(fr)
        )
    } else {
        None
    }
}

/// The fact a normalized single-value `val` tail call's result carries: the one its target's single return guard proves
/// (as `xa-air-l-emit-call1` gives every direct call), so a join of an inlined chain keeps the result's `f64` kind.
// local
fn xa_air_m4b_inline_call_facts(sig: Val, nrets: Val, tret: Val) -> Val {
    let rg = (if ((nrets == 1) && (tret == "val")) { nth(3, sig) } else { None });
    let f = (if (pairp(rg) && tail(rg).is_none()) { xa_air_l_retguard_fact(head(rg)) } else { None });
    if f.is_none() {
        None
    } else {
        vec![f]
    }
}

/// Make collision-free AIR destinations preserving exact return types for a fixed-width tail call.
pub fn xa_air_m4b_inline_results(rets: Val, used: Val, next: Val, acc: Val) -> Val {
    if rets.is_none() {
        cons(reverse(acc), next)
    } else {
        let fr = xa_air_opt_fresh_var("inlret", next, used);
        xa_air_m4b_inline_results(tail(rets), used, tail(fr), cons(vec![head(fr), head(rets)], acc))
    }
}

/// Project SSA variables from a fixed-width result list.
pub fn xa_air_m4b_inline_result_ops(dsts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        xa_air_m4b_inline_result_ops(tail(dsts), cons(vec![sym("var"), head(head(dsts))], acc))
    }
}

/// Validate an acyclic lowered body and normalize its fixed-width exits for the existing AIR cloner.
pub fn xa_air_m4b_inline_callee_blocks(blocks: Val, i: Val, n: Val, vt: Val, kinds: Val, sigs: Val, nrets: Val, rets: Val, next: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let blk = al_at(blocks, i);
        let ins = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let op = xa_air_term_op(term);
        if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
            al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt))) &&
            al_truthy(&(xa_air_m4b_inline_safe_insts(ins, 0, ins.len(), vt, kinds))) &&
            al_truthy(&(if (op == "ret") {
                (xa_air_term_attrs(term).is_none() && (xa_list_len(xa_air_term_args(term)) == nrets))
            } else {
                if (op == "jump") {
                    true
                } else {
                    if (op == "br") {
                        true
                    } else {
                        if (op == "switch") {
                            true
                        } else {
                            (if (op == "trap") { true } else { xa_air_v_tailcall_op_p(op) })
                        }
                    }
                }
            }))) {
            let r = xa_air_m4b_inline_returning_block(blk, sigs, nrets, rets, vt, next);
            if al_truthy(&(r)) {
                xa_air_m4b_inline_callee_blocks(blocks, al_wrap((i + 1)), n, vt, kinds, sigs, nrets, rets, tail(r), cons(head(r), acc))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Index private fixed-width callees with bounded, acyclic AIR bodies; keep all of their lowered type checks. A callee
/// must also pass xa-air-m4b-inline-capfree-p (`fmap` maps names to functions), so a clone never moves a capability.
pub fn xa_air_m4b_inline_air_candidates(fns: Val, plan: Val, sigs: Val, kinds: Val, fmap: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let name = xa_air_fn_name(fn_);
        let sig = (if plan.contains_key(name) { xa_sb_get_val(name, sigs) } else { None });
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let rets = xa_air_fn_rets(fn_);
        let nrets = (if al_truthy(&(sig)) { nth(1, sig) } else { 0 });
        let new = if (al_truthy(&(sig)) &&
                (nrets > 0) &&
                (xa_list_len(rets) == nrets) &&
                ((nrets == 1) || al_truthy(&(nth(4, sig)))) &&
                (nb <= 16) &&
                (xa_air_fn_caps(fn_) == 0) &&
                (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) &&
                al_truthy(&(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn_)))) &&
                al_truthy(&(xa_air_m4b_inline_capfree_p(fn_, fmap)))) {
            xa_air_m4b_inline_callee_blocks(blocks, 0, nb, xa_air_fn_valtbl(fn_), kinds, sigs, nrets, rets, 0, None)
        } else {
            None
        };
        xa_air_m4b_inline_air_candidates(tail(fns), plan, sigs, kinds, fmap, if al_truthy(&(new)) {
            map_put(acc, name, xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(new)))
        } else {
            acc
        })
    }
}

/// True when `fn` is pure under an empty capability grant: the AIR verifier's capability walk (xa-air-v-caps-eff-blks,
/// zero caps, unprivileged) finds no `(cap ...)` / `(caps ...)` attribute, privileged op, unproven-pure dynamic call or
/// call of a function holding a capability (`fmap` maps names to functions). Inlining such a body into any caller,
/// under any `--caps` grant, adds no capability use to it.
// local
fn xa_air_m4b_inline_capfree_p(fn_: Val, fmap: Val) -> Val {
    let bs = xa_air_fn_blocks(fn_);
    (tail(xa_air_v_caps_eff_blks(bs, 0, bs.len(), None, 0, fmap, xa_air_fn_name(fn_), 0, None))).is_none()
}

/// The inline plan `acc` with the raw worker of each dual-entry function among `names` (the xa-air-l-dual-target of its
/// signature in `sigs`) given its wrapper's plan entry: every direct call of the function enters the worker, so the
/// inliner takes the worker there, and a call site it skips still passes `f64` arguments unboxed.
// local
fn xa_air_m4b_inline_plan_duals(names: Val, sigs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let w = xa_air_l_dual_target(xa_sb_get_val(head(names), sigs));
        xa_air_m4b_inline_plan_duals(tail(names), sigs, (if stringp(w) { map_put(acc, w, acc.get(head(names))) } else { acc }))
    }
}

/// Thin AIR budget: a normalized private `def-` inlinee of at most 20 instructions over at most 10 blocks (or an
/// exported cross-module thin callee of at most 8 instructions over at most 8 blocks).
// local
fn xa_air_m4b_thin_fits_p(fn_: Val, priv_p: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    (
        (blocks.len() <= (if al_truthy(&(priv_p)) { 10 } else { 8 })) &&
        (xa_air_opt_h_inline_count_insts_blks(blocks, 0, blocks.len(), 0) <= (if al_truthy(&(priv_p)) { 20 } else { 8 }))
    )
}

/// Split the normalized candidates `cands` (names `names`): thin ones join the thin set and inline under the per-caller
/// thin cap, other ones stay only when the private screen picked them (plan count >= 1). Returns `(cands . thin)`.
// local
fn xa_air_m4b_inline_thin_split(names: Val, cands: Val, plan: Val, acc: Val, thin: Val) -> Val {
    if names.is_none() {
        cons(acc, thin)
    } else {
        let nm = head(names);
        let fn_ = cands.get(nm);
        let pv = plan.get(nm);
        let tp = xa_air_m4b_thin_fits_p(fn_, (numberp(pv) && (pv >= 0)));
        xa_air_m4b_inline_thin_split(tail(names), cands, plan, (if (al_truthy(&(tp)) || (numberp(pv) && (pv > 0))) { map_put(acc, nm, fn_) } else { acc }), (if al_truthy(&(tp)) { map_put(thin, nm, true) } else { thin }))
    }
}

/// The entries of map `m` whose names `keep` holds.
// local
fn xa_air_m4b_inline_sub_map(names: Val, m: Val, keep: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if keep.contains_key(head(names)) {
        xa_air_m4b_inline_sub_map(tail(names), m, keep, map_put(acc, head(names), m.get(head(names))))
    } else {
        xa_air_m4b_inline_sub_map(tail(names), m, keep, acc)
    }
}

/// Collapse thin-to-thin chains once, keeping an expanded body within the private (28/14) or exported (16/12) cap.
// local
fn xa_air_m4b_inline_thin_chain(names: Val, cands: Val, thin: Val, tcands: Val, plan: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let fn_ = cands.get(nm);
        let pv = plan.get(nm);
        let priv_p = (numberp(pv) && (pv >= 0));
        let nf = if thin.contains_key(nm) {
            head(xa_air_m4b_inline_air_fns(vec![fn_], tcands, thin, None))
        } else {
            fn_
        };
        let nbs = xa_air_fn_blocks(nf);
        xa_air_m4b_inline_thin_chain(tail(names), cands, thin, tcands, plan, map_put(acc, nm, if ((!(al_eq(nf, fn_))) &&
                (nbs.len() <= (if al_truthy(&(priv_p)) { 14 } else { 12 })) &&
                (xa_air_opt_h_inline_count_insts_blks(nbs, 0, nbs.len(), 0) <= (if al_truthy(&(priv_p)) { 28 } else { 16 }))) {
            nf
        } else {
            fn_
        }))
    }
}

/// Final candidate set for one compile: the private picks plus thin callees with their thin chains collapsed.
/// Returns `(cands . thin)`.
// local
fn xa_air_m4b_inline_final_cands(cands0: Val, plan: Val) -> Val {
    let ct = xa_air_m4b_inline_thin_split(map_keys(cands0), cands0, plan, HashMap::new(), HashMap::new());
    let cands = head(ct);
    let thin = tail(ct);
    if (thin.len() == 0) {
        ct
    } else {
        cons(
            xa_air_m4b_inline_thin_chain(map_keys(cands), cands, thin, xa_air_m4b_inline_sub_map(map_keys(cands), cands, thin, HashMap::new()), plan, HashMap::new()),
            thin
        )
    }
}

/// Pick an ordinary direct call whose result ABI agrees exactly with the normalized inlinee.
pub fn xa_air_m4b_inline_call_candidate(ins: Val, caller: Val, candidates: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let name = (if (xa_air_inst_op(ins) == "call") { xa_air_v_callee_name(args) } else { None });
    let cand = if (al_truthy(&(name)) && (!(name == xa_air_fn_name(caller)))) {
        candidates.get(name)
    } else {
        None
    };
    let attrs = xa_air_inst_attrs(ins);
    let dsts = xa_air_inst_dsts(ins);
    let vt = xa_air_fn_valtbl(caller);
    if (al_truthy(&(cand)) &&
        (attrs.is_none() || (attrs == vec![vec!["mv-exact", true]])) &&
        (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))))) &&
        (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, vt))))) &&
        al_truthy(&(xa_air_opt_h_inline_dsts_match_p(dsts, xa_air_fn_rets(cand)))) &&
        al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(cand), vt)))) {
        cand
    } else {
        None
    }
}

/// Split the original block once per selected call. Never rescan a cloned body, including mutual recursion.
/// `ctx` is `(vt cnt used-bnames b-cnt out n-private thin n-thin cold)`: at most 3 private and 16 thin sites per caller,
/// and no thin site in a cold block (`cold` marks the original block being scanned), where inlining buys nothing.
pub fn xa_air_m4b_inline_block(ins: Val, i: Val, n: Val, cur_name: Val, params: Val, attrs: Val, term: Val, caller: Val, candidates: Val, acc: Val, ctx: Val) -> Val {
    if (i >= n) {
        vec![
            cons(xa_air_mk_blk(0, cur_name, params, xa_air_list_to_vec(reverse(acc)), term, attrs), nth(4, ctx)),
            nth(0, ctx),
            nth(1, ctx),
            nth(2, ctx),
            nth(3, ctx),
            nth(5, ctx),
            nth(7, ctx)
        ]
    } else {
        let site = al_at(ins, i);
        let cand0 = xa_air_m4b_inline_call_candidate(site, caller, candidates);
        let thin_p = (if al_truthy(&(cand0)) { (nth(6, ctx)).contains_key(xa_air_fn_name(cand0)) } else { None });
        let cand = (if cand0.is_none() { None } else { (if al_truthy(&(thin_p)) { (if ((nth(7, ctx) < 16) && (!(al_truthy(&(nth(8, ctx)))))) { cand0 } else { None }) } else { (if (nth(5, ctx) < 3) { cand0 } else { None }) }) });
        if cand.is_none() {
            xa_air_m4b_inline_block(ins, al_wrap((i + 1)), n, cur_name, params, attrs, term, caller, candidates, cons(site, acc), ctx)
        } else {
            let blocks = xa_air_fn_blocks(cand);
            let src = xa_air_inst_src(site);
            let abn = xa_air_opt_h_inline_alloc_bnames(blocks, 0, blocks.len(), nth(2, ctx), nth(3, ctx), HashMap::new());
            let bmap = nth(2, abn);
            let post = xa_air_opt_fresh_var("inljoin", nth(1, abn), nth(0, abn));
            let entry = bmap.get(xa_air_blk_name(al_at(blocks, 0)));
            let args = tail(xa_air_inst_args(site));
            let bp = xa_air_opt_h_inline_bind_params(
                xa_air_fn_params(cand),
                args,
                src,
                nth(0, ctx),
                xa_air_fn_valtbl(caller),
                nth(1, ctx),
                HashMap::new(),
                acc,
                0
            );
            let jmp = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), entry, None]], src, None);
            let pre = xa_air_mk_blk(0, cur_name, params, xa_air_list_to_vec(reverse(nth(4, bp))), jmp, attrs);
            let crpo = head(xa_air_opt_blks_rpo(blocks, xa_air_fn_blkidx(cand)));
            let cl = xa_air_opt_h_inline_clone_blks_rpo(
                crpo,
                blocks,
                bmap,
                head(post),
                xa_dws_inl_ctx(src, xa_air_fn_name(cand), head(post)),
                nth(0, bp),
                nth(1, bp),
                nth(2, bp),
                nth(3, bp),
                0,
                HashMap::new()
            );
            let out = xa_air_m4b_inline_clones(nth(5, cl), 0, nth(4, cl), cons(pre, nth(4, ctx)));
            let post_params = xa_air_m4b_inline_post_params(xa_air_inst_dsts(site), xa_air_inst_facts(site), None);
            let next = vec![
                nth(0, cl),
                nth(2, cl),
                map_put(nth(0, abn), head(post), true),
                tail(post),
                out,
                (if al_truthy(&(thin_p)) { nth(5, ctx) } else { al_wrap((nth(5, ctx) + 1)) }),
                nth(6, ctx),
                (if al_truthy(&(thin_p)) { al_wrap((nth(7, ctx) + 1)) } else { nth(7, ctx) }),
                nth(8, ctx)
            ];
            xa_air_m4b_inline_block(ins, al_wrap((i + 1)), n, head(post), post_params, None, term, caller, candidates, None, next)
        }
    }
}

/// Append cloned CFG blocks in RPO to the reversed output; rebuild assigns the final block IDs.
pub fn xa_air_m4b_inline_clones(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_m4b_inline_clones(blks, al_wrap((i + 1)), n, cons(blks.get(i), acc))
    }
}

/// Bind the original call result names, including all MV slots, on the continuation block.
pub fn xa_air_m4b_inline_post_params(dsts: Val, facts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        let d = head(dsts);
        xa_air_m4b_inline_post_params(tail(dsts), facts, cons(vec![xa_air_v_dst_name(d), xa_air_v_dst_type(d), facts], acc))
    }
}

/// Walk only original blocks and preserve the original function when no call was changed.
pub fn xa_air_m4b_inline_blocks(blocks: Val, i: Val, n: Val, caller: Val, candidates: Val, ctx: Val) -> Val {
    if (i >= n) {
        if ((nth(5, ctx) == 0) && (nth(7, ctx) == 0)) {
            caller
        } else {
            xa_air_opt_rebuild_fn(caller, xa_air_list_to_vec(reverse(nth(4, ctx))))
        }
    } else {
        let blk = al_at(blocks, i);
        let ins = xa_air_blk_insts(blk);
        let r = xa_air_m4b_inline_block(ins, 0, ins.len(), xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), xa_air_blk_term(blk), caller, candidates, None, ctx);
        xa_air_m4b_inline_blocks(blocks, al_wrap((i + 1)), n, caller, candidates, vec![
            nth(1, r),
            nth(2, r),
            nth(3, r),
            nth(4, r),
            nth(0, r),
            nth(5, r),
            nth(6, ctx),
            nth(6, r),
            if (al_wrap((i + 1)) < n) {
                xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(blocks, al_wrap((i + 1)))), "cold")
            } else {
                None
            }
        ])
    }
}

/// Rewrite one caller with a small per-function expansion budget (`thin` names thin callees) and jump merging,
/// skipping callers with zero matching `call` sites before allocating block-name maps.
pub fn xa_air_m4b_inline_air_one(fn_: Val, candidates: Val, thin: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb <= 0) ||
        (!(al_truthy(&(xa_air_opt_h_inline_has_site_p(blocks, 0, nb, candidates, xa_air_fn_name(fn_))))))) {
        fn_
    } else {
        let nf = xa_air_m4b_inline_blocks(blocks, 0, nb, fn_, candidates, vec![
            xa_air_fn_valtbl(fn_),
            0,
            xa_air_opt_h_inline_seed_bnames(blocks, 0, nb, HashMap::new()),
            0,
            None,
            0,
            thin,
            0,
            xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(blocks, 0)), "cold")
        ]);
        if al_eq(nf, fn_) {
            fn_
        } else {
            xa_air_m4b_merge_jumps(nf)
        }
    }
}

/// Rewrite callers with a small per-function expansion budget (`thin` names the thin callees), retaining original
/// exported definitions.
pub fn xa_air_m4b_inline_air_fns(fns: Val, candidates: Val, thin: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_m4b_inline_air_fns(tail(fns), candidates, thin, cons(xa_air_m4b_inline_air_one(head(fns), candidates, thin), acc))
    }
}

/// Count each terminator edge into a block (`blk-ref`, also inside `sw-arm`) in `cnt`.
// local
fn xa_air_m4b_mj_count(ops: Val, cnt: Val) -> Val {
    if ops.is_none() {
        cnt
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref"))) {
        let o = cnt.get(nth(1, head(ops)));
        xa_air_m4b_mj_count(tail(ops), map_put(cnt, nth(1, head(ops)), (if o.is_none() { 1 } else { al_wrap((o + 1)) })))
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm"))) {
        xa_air_m4b_mj_count(cons(nth(2, head(ops)), tail(ops)), cnt)
    } else {
        xa_air_m4b_mj_count(tail(ops), cnt)
    }
}

/// True when an instruction of `insts` from `i` on opens or closes a catch or arena region or names a block (`h.case`).
// local
fn xa_air_m4b_mj_region_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        (
            (op == "h.catch.enter") ||
            (
                (op == "h.catch.exit") ||
                ((op == "h.arena.enter") || ((op == "h.arena.exit") || (op == "h.case")))
            )
        )
    })) {
        true
    } else {
        xa_air_m4b_mj_region_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when no instruction of `insts` from `i` on is pinned (`h.refine` or a flag-4 op): the AIR verifier keeps those
/// in the leading prefix of their own block, justified by its entry edge.
// local
fn xa_air_m4b_mj_unpinned_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&({
        let op = xa_air_inst_op(al_vec_ref(insts, i));
        let info = xa_air_op_info(op);
        (info.is_none() || ((op.to_string() == "h.refine") || (!((xa_air_v_op_flags(info) & 4) == 0))))
    })) {
        None
    } else {
        xa_air_m4b_mj_unpinned_p(insts, al_wrap((i + 1)), n)
    }
}

/// Predecessor-edge count of every block name, and whether some instruction opens a region or names a block (such a
/// function is left alone). Returns `(cnt . region)`.
// local
fn xa_air_m4b_mj_scan(blocks: Val, b: Val, nb: Val, cnt: Val, region: Val) -> Val {
    if (b >= nb) {
        cons(cnt, region)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let insts = xa_air_blk_insts(blk);
        xa_air_m4b_mj_scan(blocks, al_wrap((b + 1)), nb, (if term.is_none() { cnt } else { xa_air_m4b_mj_count(xa_air_term_args(term), cnt) }), (if al_truthy(&(region)) { region } else { xa_air_m4b_mj_region_p(insts, 0, insts.len()) }))
    }
}

/// True when every fact of `pfs` (a block parameter's facts) is `equal` to one of `afs` (its argument's facts).
// local
fn xa_air_m4b_mj_facts_in_p(pfs: Val, afs: Val) -> Val {
    if pfs.is_none() {
        true
    } else if al_truthy(&(xa_air_m4b_mj_mem_p(head(pfs), afs))) {
        xa_air_m4b_mj_facts_in_p(tail(pfs), afs)
    } else {
        None
    }
}

/// True when `x` is `equal` to an element of `xs`.
// local
fn xa_air_m4b_mj_mem_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_m4b_mj_mem_p(x, tail(xs))
    }
}

/// Facts value `nm` is known to carry: its value-table facts, plus the kind an `h.check` defining it proves (the check
/// traps otherwise), which AIR-H facts only record later.
// local
fn xa_air_m4b_mj_arg_facts(nm: Val, vt: Val, blocks: Val) -> Val {
    let ve = xa_air_v_val_entry(nm, vt);
    let fs = nth(2, ve);
    let ins = if (pairp(ve) && (nth(5, ve) == "h.check") && numberp(nth(3, ve)) && numberp(nth(4, ve))) {
        al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve))), nth(4, ve))
    } else {
        None
    };
    let a0 = (if ins.is_none() { None } else { head(xa_air_inst_args(ins)) });
    let k = if (pairp(a0) && al_eq(xa_air_v_op_tag(a0), sym("imm-kind"))) {
        xa_air_v_op_arg1(a0).to_string()
    } else {
        None
    };
    if k.is_none() {
        fs
    } else if (k == "fix") {
        cons("fix", fs)
    } else {
        cons(vec!["kind", k], fs)
    }
}

/// Bind the parameters `ps` of a block being absorbed to its edge arguments `args` (resolved through the substitution
/// built so far) in `subst`; nil when an argument is not a variable or is not known (`xa-air-m4b-mj-arg-facts`) to carry
/// a fact its parameter carries, so no fact is ever lost.
// local
fn xa_air_m4b_mj_bind(ps: Val, args: Val, vt: Val, blocks: Val, subst: Val) -> Val {
    let a = (if pairp(args) { xa_air_opt_subst_resolve(head(args), subst, 0) } else { None });
    if (ps.is_none() && args.is_none()) {
        subst
    } else if (ps.is_none() || args.is_none()) {
        None
    } else if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
        None
    } else if (!(al_truthy(&(xa_air_m4b_mj_facts_in_p(nth(2, head(ps)), xa_air_m4b_mj_arg_facts(xa_air_v_op_arg1(a), vt, blocks)))))) {
        None
    } else {
        xa_air_m4b_mj_bind(tail(ps), tail(args), vt, blocks, map_put(subst, nth(0, head(ps)), a))
    }
}

/// Index of the block that terminator `term` of block `self` may absorb: the target of an unconditional `jump` that no
/// other edge enters, holding no pinned instruction, and neither the entry, a handler nor a loop header; else nil.
// local
fn xa_air_m4b_mj_target(term: Val, self_: Val, entry: Val, blocks: Val, blkidx: Val, cnt: Val, absorbed: Val) -> Val {
    let targs = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "jump")) {
        xa_air_term_args(term)
    } else {
        None
    };
    let r = if (pairp(targs) &&
            tail(targs).is_none() &&
            pairp(head(targs)) &&
            al_eq(head(head(targs)), sym("blk-ref"))) {
        head(targs)
    } else {
        None
    };
    let nm = (if r.is_none() { None } else { nth(1, r) });
    let ci = (if nm.is_none() { None } else { blkidx.get(nm) });
    let c = (if ci.is_none() { None } else { al_vec_ref(blocks, ci) });
    if ((!c.is_none()) &&
        (!(nm == self_)) &&
        (!(nm == entry)) &&
        (cnt.get(nm) == 1) &&
        (!absorbed.contains_key(ci)) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(c), "handler"))))) &&
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(c), "loop-header"))))) &&
        al_truthy(&(xa_air_m4b_mj_unpinned_p(xa_air_blk_insts(c), 0, xa_air_blk_insts(c).len())))) {
        ci
    } else {
        None
    }
}

/// Absorb the chain of single-entry jump targets that follows block `self` (reversed instructions `insts-rev`, current
/// terminator `term`), at most `fuel` blocks. Returns `(insts-rev term absorbed subst)`.
// local
fn xa_air_m4b_mj_chain(self_: Val, insts_rev: Val, term: Val, blocks: Val, blkidx: Val, entry: Val, cnt: Val, vt: Val, absorbed: Val, subst: Val, fuel: Val) -> Val {
    let ci = if (fuel <= 0) {
        None
    } else {
        xa_air_m4b_mj_target(term, self_, entry, blocks, blkidx, cnt, absorbed)
    };
    let c = (if ci.is_none() { None } else { al_vec_ref(blocks, ci) });
    let s2 = if c.is_none() {
        None
    } else {
        xa_air_m4b_mj_bind(xa_air_blk_params(c), nth(2, head(xa_air_term_args(term))), vt, blocks, subst)
    };
    if s2.is_none() {
        vec![insts_rev, term, absorbed, subst]
    } else {
        xa_air_m4b_mj_chain(self_, xa_air_opt_vec_to_rev_list(xa_air_blk_insts(c), 0, xa_air_blk_insts(c).len(), insts_rev), xa_air_blk_term(c), blocks, blkidx, entry, cnt, vt, map_put(absorbed, ci, true), s2, al_wrap((fuel - 1)))
    }
}

/// Visit the blocks of `rpo` in order, each absorbing its chain (absorbed blocks are skipped; a block's only
/// predecessor precedes it in RPO). Returns `(rewritten-map absorbed subst)`.
// local
fn xa_air_m4b_mj_loop(rpo: Val, blocks: Val, blkidx: Val, entry: Val, cnt: Val, vt: Val, out: Val, absorbed: Val, subst: Val) -> Val {
    if rpo.is_none() {
        vec![out, absorbed, subst]
    } else if absorbed.contains_key(head(rpo)) {
        xa_air_m4b_mj_loop(tail(rpo), blocks, blkidx, entry, cnt, vt, out, absorbed, subst)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_m4b_mj_chain(xa_air_blk_name(blk), xa_air_opt_vec_to_rev_list(insts, 0, insts.len(), None), xa_air_blk_term(blk), blocks, blkidx, entry, cnt, vt, absorbed, subst, 64);
        xa_air_m4b_mj_loop(tail(rpo), blocks, blkidx, entry, cnt, vt, if al_eq(nth(1, r), xa_air_blk_term(blk)) {
            out
        } else {
            map_put(out, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(reverse(nth(0, r))),
                nth(1, r),
                xa_air_blk_attrs(blk)
            ))
        }, nth(2, r), nth(3, r))
    }
}

/// Blocks `b`..`nb`-1 with the rewritten ones of `out`, dropping the absorbed ones.
// local
fn xa_air_m4b_mj_keep(blocks: Val, b: Val, nb: Val, out: Val, absorbed: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else if absorbed.contains_key(b) {
        xa_air_m4b_mj_keep(blocks, al_wrap((b + 1)), nb, out, absorbed, acc)
    } else {
        xa_air_m4b_mj_keep(blocks, al_wrap((b + 1)), nb, out, absorbed, cons(
            {
                let o = out.get(b);
                if o.is_none() {
                    al_vec_ref(blocks, b)
                } else {
                    o
                }
            },
            acc
        ))
    }
}

/// In a function the M4b inliner rewrote, merge every block that a single unconditional `jump` enters into the block
/// ending in that jump, binding its parameters to the edge arguments. Inlining splits the caller around each clone; this
/// removes the split, the clone's entry-to-body hand-off and a single-return continuation, so the f64 join analysis
/// (`xa-air-h2l-fp-select`) sees no single-entry parameter that would keep an inlined helper's float boxed. A function
/// with a catch, arena or `h.case` region is left unchanged.
// local
fn xa_air_m4b_merge_jumps(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let sc = xa_air_m4b_mj_scan(blocks, 0, nb, HashMap::new(), None);
    let r = if al_truthy(&(tail(sc))) {
        vec![None, HashMap::new(), None]
    } else {
        xa_air_m4b_mj_loop(head(xa_air_opt_blks_rpo(blocks, blkidx)), blocks, blkidx, xa_air_blk_name(blocks[0]), head(sc), xa_air_fn_valtbl(fn_), HashMap::new(), HashMap::new(), HashMap::new())
    };
    if ((nth(1, r)).len() == 0) {
        fn_
    } else {
        let kept = xa_air_m4b_mj_keep(blocks, 0, nb, nth(0, r), nth(1, r), None);
        xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(fn_, xa_air_opt_apply_subst_blks(kept, 0, kept.len(), nth(2, r), None)), None)
    }
}

/// Direct-spine AST node weight walker skipping atoms and single-tail pushes, capping at `lim`.
// local
fn xa_air_expr_weight_walk(x: Val, stk: Val, w: i64, lim: i64) -> i64 {
    if (w >= lim) {
        w
    } else if pairp(x) {
        let hd = head(x);
        let tl = tail(x);
        if al_eq(hd, sym("quote")) {
            let w2 = al_wrap((w + 2));
            if ((w2 >= lim) || stk.is_none()) {
                w2
            } else {
                xa_air_expr_weight_walk(head(stk), tail(stk), w2, lim)
            }
        } else if pairp(hd) {
            xa_air_expr_weight_walk(hd, (if pairp(tl) { cons(tl, stk) } else { stk }), al_wrap((w + 1)), lim)
        } else if pairp(tl) {
            xa_air_expr_weight_walk(tl, stk, al_wrap((w + 1)), lim)
        } else if stk.is_none() {
            al_wrap((w + 1))
        } else {
            xa_air_expr_weight_walk(head(stk), tail(stk), al_wrap((w + 1)), lim)
        }
    } else if stk.is_none() {
        w
    } else {
        xa_air_expr_weight_walk(head(stk), tail(stk), w, lim)
    }
}

/// Estimate unquoted AST node weight of an expression, skipping inside `(quote ...)` and capping at `lim`.
pub fn xa_air_expr_weight_loop(stk: Val, w: Val, lim: Val) -> Val {
    if (stk.is_none() || (w >= lim)) {
        w
    } else {
        xa_air_expr_weight_walk(head(stk), tail(stk), w, lim)
    }
}

/// Compute unquoted AST compilation weight for a scanned definition record `(fname params retcnt caps body ...)`.
pub fn xa_air_def_weight(d: Val) -> Val {
    xa_air_expr_weight_loop(vec![nth(4, d)], 1, 2500)
}

/// Sum AIR block instruction counts across a function's block vector to weight parallel compilation chunks.
pub fn xa_air_hfn_blks_weight(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_hfn_blks_weight(blks, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((2 + (xa_air_blk_insts(al_at(blks, i))).len())))))
    }
}

/// Compute total AIR instruction weight for an already-lowered AIR-H function (or `'ptw-l` pre-lowered entry).
pub fn xa_air_hfn_weight(afn: Val) -> Val {
    let blks = xa_air_fn_blocks((if al_eq(head(afn), sym("ptw-l")) { tail(afn) } else { afn }));
    xa_air_hfn_blks_weight(blks, 0, blks.len(), 1)
}

/// Sum total AIR-H instruction counts across a list of lowered functions for O(n) inline size guarding.
pub fn xa_air_m4b_count_fns_insts(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_m4b_count_fns_insts(tail(fns), al_wrap((acc + xa_air_hfn_weight(head(fns)))))
    }
}

/// Stable descending merge of two `(weight . item)` lists sorted by non-increasing fixnum weight.
pub fn xa_air_wmerge_desc(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(head(a)) >= head(head(b))) {
        xa_air_wmerge_desc(tail(a), b, cons(head(a), acc))
    } else {
        xa_air_wmerge_desc(a, tail(b), cons(head(b), acc))
    }
}

/// Merge adjacent pairs of descending sorted runs into a single pass of bottom-up merge sort.
pub fn xa_air_wmerge_pass_desc(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_air_wmerge_pass_desc(tail(tail(runs)), cons(xa_air_wmerge_desc(head(runs), nth(1, runs), None), acc))
    }
}

/// Split `(weight . item)` pairs into maximal non-increasing runs for bottom-up natural merge sort.
pub fn xa_air_wruns_desc(xs: Val, cur_rev: Val, runs: Val) -> Val {
    if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else if (cur_rev.is_none() || (head(head(cur_rev)) >= head(head(xs)))) {
        xa_air_wruns_desc(tail(xs), cons(head(xs), cur_rev), runs)
    } else {
        xa_air_wruns_desc(tail(xs), vec![head(xs)], cons(reverse(cur_rev), runs))
    }
}

/// Repeatedly merge descending run lists until a single globally sorted list remains.
pub fn xa_air_wmsort_runs_desc(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_air_wmsort_runs_desc(xa_air_wmerge_pass_desc(runs, None))
    }
}

/// Deterministically sort `(weight . item)` pairs by non-increasing fixnum weight (preserving input order on ties).
pub fn xa_air_wsort_desc(xs: Val) -> Val {
    xa_air_wmsort_runs_desc(xa_air_wruns_desc(xs, None, None))
}

/// Attach unquoted AST weights to scanned defs in module order.
pub fn xa_air_weight_defs_loop(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        xa_air_weight_defs_loop(tail(defs), cons(cons(xa_air_def_weight(d), d), acc))
    }
}

/// Attach AIR instruction weights to lowered AIR-H functions in module order.
pub fn xa_air_weight_hfns_loop(hfns: Val, acc: Val) -> Val {
    if hfns.is_none() {
        reverse(acc)
    } else {
        let f = head(hfns);
        xa_air_weight_hfns_loop(tail(hfns), cons(cons(xa_air_hfn_weight(f), f), acc))
    }
}

/// Maps each pre-certification function name to its original weight so LPT chunking preserves exact baseline layout.
// local
// !unique: acc: !map, -> !map
fn xa_air_hfn_weight_map(hfns: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if hfns.is_none() {
        acc
    } else {
        let f = head(hfns);
        xa_air_hfn_weight_map(tail(hfns), map_put(acc, xa_air_fn_name(f), xa_air_hfn_weight(f)))
    }
}

/// Pairs each function in `hfns` with its pre-certification weight from `wmap` (falling back to current weight).
// local
fn xa_air_weight_hfns_orig_loop(hfns: Val, wmap: Val, acc: Val) -> Val {
    if hfns.is_none() {
        reverse(acc)
    } else {
        let f = head(hfns);
        let af = (if al_eq(head(f), sym("ptw-l")) { tail(f) } else { f });
        let w0 = wmap.get(xa_air_fn_name(af));
        xa_air_weight_hfns_orig_loop(tail(hfns), wmap, cons(cons((if w0.is_none() { xa_air_hfn_weight(af) } else { w0 }), f), acc))
    }
}

/// Find the bucket index in `[0, k)` with minimum current load (breaking ties by smallest index).
pub fn xa_air_lpt_min_idx(loads: Val, i: Val, k: Val, best_i: Val, best_v: Val) -> Val {
    if (i >= k) {
        best_i
    } else {
        let v = al_vec_ref(loads, i);
        if (v < best_v) {
            xa_air_lpt_min_idx(loads, al_wrap((i + 1)), k, i, v)
        } else {
            xa_air_lpt_min_idx(loads, al_wrap((i + 1)), k, best_i, best_v)
        }
    }
}

/// Greedily assign descending weighted items to the lightest of `k` buckets (deterministic LPT scheduling).
pub fn xa_air_lpt_assign(witems: Val, loads: Val, bmap: Val, k: Val) -> Val {
    if witems.is_none() {
        cons(loads, bmap)
    } else {
        let wi = head(witems);
        let w = head(wi);
        let it = tail(wi);
        let bi = xa_air_lpt_min_idx(loads, 1, k, 0, loads[0]);
        let nloads = i64_vec_set(loads, bi, al_wrap((al_vec_ref(loads, bi) + w)));
        let cur = xa_sb_get_val(bi, bmap);
        let nbmap = xa_sb_put(bi, cons(it, cur), bmap);
        xa_air_lpt_assign(tail(witems), nloads, nbmap, k)
    }
}

/// Collect non-empty LPT buckets as `(load . forward-items)` pairs for heaviest-first work-stealing ordering.
pub fn xa_air_lpt_collect(loads: Val, bmap: Val, i: Val, k: Val, acc: Val) -> Val {
    if (i >= k) {
        reverse(acc)
    } else {
        let rev = xa_sb_get_val(i, bmap);
        if rev.is_none() {
            xa_air_lpt_collect(loads, bmap, al_wrap((i + 1)), k, acc)
        } else {
            xa_air_lpt_collect(loads, bmap, al_wrap((i + 1)), k, cons(cons(al_vec_ref(loads, i), reverse(rev)), acc))
        }
    }
}

/// Strip total-load keys from sorted LPT buckets to produce the final chunk list (heaviest chunk first).
pub fn xa_air_lpt_strip_loads(wbuckets: Val, acc: Val) -> Val {
    if wbuckets.is_none() {
        reverse(acc)
    } else {
        xa_air_lpt_strip_loads(tail(wbuckets), cons(tail(head(wbuckets)), acc))
    }
}

/// Scan `!i64-vec` `loads[i..k)` for the lightest bucket, update `loads` and `!map` `bmap` in place, and continue `xa-air-lpt-assign-u`.
// local
// !unique: loads: !i64-vec, bmap: !map
fn xa_air_lpt_scan_u(witems: Val, loads: Vec<i64>, bmap: HashMap<Val, Val>, i: i64, k: i64, bi: i64, bv: i64) -> Val {
    if (i >= k) {
        let wi = head(witems);
        let nw = al_wrap((bv + head(wi)));
        let cur = bmap.get(bi);
        xa_air_lpt_assign_u(tail(witems), i64_vec_set(loads, bi, nw), map_put(bmap, bi, cons(tail(wi), cur)), k)
    } else {
        let v = al_vec_ref(loads, i);
        if (v < bv) {
            xa_air_lpt_scan_u(witems, loads, bmap, al_wrap((i + 1)), k, i, v)
        } else {
            xa_air_lpt_scan_u(witems, loads, bmap, al_wrap((i + 1)), k, bi, bv)
        }
    }
}

/// Greedily assign descending weighted items to the lightest of `k` buckets using in-place `!i64-vec` and `!map` updates.
// local
// !unique: loads: !i64-vec, bmap: !map
fn xa_air_lpt_assign_u(witems: Val, loads: Vec<i64>, bmap: HashMap<Val, Val>, k: i64) -> Val {
    if witems.is_none() {
        cons(loads, bmap)
    } else {
        let v0 = loads[0];
        xa_air_lpt_scan_u(witems, loads, bmap, 1, k, 0, v0)
    }
}

/// Partition weighted items into up to `nchunks` (clamped >= 1) deterministic LPT buckets ordered heaviest-first for `pmap-vec`.
pub fn xa_air_lpt_partition(witems: Val, nchunks: Val) -> Val {
    if witems.is_none() {
        None
    } else {
        let n = xa_list_len(witems);
        let nc = (if (nchunks < 1) { 1 } else { nchunks });
        let k = (if (n < nc) { n } else { nc });
        let sorted = xa_air_wsort_desc(witems);
        let loads: Vec<i64> = vec![0; (k) as usize]; // !unique
        let bmap: HashMap<Val, Val> = HashMap::new(); // !unique
        let res = xa_air_lpt_assign_u(sorted, loads, bmap, k);
        let raw_b = xa_air_lpt_collect(head(res), tail(res), 0, k, None);
        xa_air_lpt_strip_loads(xa_air_wsort_desc(raw_b), None)
    }
}

/// Choose deterministic user chunk count: compiler-scale unified-JIT builds use 64 chunks so each chunk stays
/// L3-resident inside the 16 MiB worker nursery and avoids wave-tail stragglers; all non-JIT builds keep exact layout.
pub fn xa_air_choose_nchunks(n: Val, unified_jit_p: Val) -> Val {
    if (al_truthy(&(unified_jit_p)) && (n >= 4096)) {
        64
    } else if (n >= 256) {
        16
    } else if (n >= 48) {
        if al_truthy(&(unified_jit_p)) {
            11
        } else {
            12
        }
    } else if al_truthy(&(unified_jit_p)) {
        7
    } else {
        8
    }
}

/// Lower a list of scanned definitions to AIR-H, using LPT-balanced parallel chunks from 64 defs on.
pub fn xa_air_m4b_lower_defs_par(defs: Val, sigs: Val, top_fn: Val, pure_clo: Val) -> Val {
    let n = xa_list_len(defs);
    if (n >= 64) {
        let k = (if (n >= 160) { 16 } else { 8 });
        let chunks = xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), k);
        let tasks = xa_air_mk_lower_tasks(chunks, 0, sigs, top_fn, pure_clo, None);
        xa_air_merge_lower_chunks(pmap_vec(xa_air_par_lower_chunk, tasks), 0, None, None)
    } else {
        let r = xa_air_par_lower_chunk(vec![0, defs, sigs, top_fn, pure_clo]);
        if al_truthy(&(xa_air_err_p(r))) {
            panic!("{}", tail(r));
        } else {
            tail(r)
        }
    }
}

/// Pack LPT def chunks into a vector of `xa-air-par-lower-chunk` tasks with disjoint data-label base IDs.
pub fn xa_air_mk_lower_tasks(chunks: Val, idx: Val, sigs: Val, top_fn: Val, pure_clo: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_mk_lower_tasks(tail(chunks), al_wrap((idx + 1)), sigs, top_fn, pure_clo, cons(vec![(al_wrap((idx + 1)) * 1000000), head(chunks), sigs, top_fn, pure_clo], acc))
    }
}

/// Prove a private definition has no remaining direct call, tail call, or closure reference.
pub fn xa_air_m4b_inline_live_name(op: Val, args: Val, candidates: Val, live: Val) -> Val {
    if (al_truthy(&(xa_air_v_call_op_p(op))) || (op == "h.clo.new")) {
        let name = xa_air_v_callee_name(args);
        if candidates.contains_key(name) {
            map_put(live, name, true)
        } else {
            live
        }
    } else {
        live
    }
}

/// Accumulate candidate references in one lowered instruction vector.
pub fn xa_air_m4b_inline_live_insts(ins: Val, i: Val, n: Val, candidates: Val, live: Val) -> Val {
    if (i >= n) {
        live
    } else {
        let in_ = al_at(ins, i);
        xa_air_m4b_inline_live_insts(ins, al_wrap((i + 1)), n, candidates, xa_air_m4b_inline_live_name(xa_air_inst_op(in_), xa_air_inst_args(in_), candidates, live))
    }
}

/// Include terminators so a surviving tail call keeps its target and closure metadata.
pub fn xa_air_m4b_inline_live_blocks(blocks: Val, i: Val, n: Val, candidates: Val, live: Val) -> Val {
    if (i >= n) {
        live
    } else {
        let b = al_at(blocks, i);
        let ins = xa_air_blk_insts(b);
        let term = xa_air_blk_term(b);
        let next = xa_air_m4b_inline_live_name(xa_air_term_op(term), xa_air_term_args(term), candidates, live);
        xa_air_m4b_inline_live_blocks(blocks, al_wrap((i + 1)), n, candidates, xa_air_m4b_inline_live_insts(ins, 0, ins.len(), candidates, next))
    }
}

/// Scan all rewritten functions, including top-level and lifted closures, before filtering any definitions.
pub fn xa_air_m4b_inline_live_fns(fns: Val, candidates: Val, live: Val) -> Val {
    if fns.is_none() {
        live
    } else {
        let blocks = xa_air_fn_blocks(head(fns));
        xa_air_m4b_inline_live_fns(tail(fns), candidates, xa_air_m4b_inline_live_blocks(blocks, 0, blocks.len(), candidates, live))
    }
}

/// Keep emitted code in order; retain runtime hooks even when they have no source-level callers.
pub fn xa_air_m4b_inline_shake_fns(fns: Val, candidates: Val, live: Val, dead: Val, kept: Val) -> Val {
    if fns.is_none() {
        cons(reverse(kept), dead)
    } else {
        let fn_ = head(fns);
        let name = xa_air_fn_name(fn_);
        if (candidates.contains_key(name) &&
            (!live.contains_key(name)) &&
            (!al_truthy(&(xa_fp_std_hook_p(name)))) &&
            (!al_truthy(&(xa_air_rt_jit_fn_name_p(name))))) {
            xa_air_m4b_inline_shake_fns(tail(fns), candidates, live, map_put(dead, name, true), kept)
        } else {
            xa_air_m4b_inline_shake_fns(tail(fns), candidates, live, dead, cons(fn_, kept))
        }
    }
}

/// Drop closure and backtrace data for the private definitions removed from codegen.
pub fn xa_air_m4b_inline_keep_ord(names: Val, dead: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_air_m4b_inline_keep_ord(tail(names), dead, (if dead.contains_key(head(names)) { acc } else { cons(head(names), acc) }))
    }
}

/// Keep just the codegen flags and literal IDs that M4b fused workers consume; the parent retains analysis state.
pub fn xa_air_m4b_worker_cmod(mod_: Val, prof: Val) -> Val {
    make_xa_cmod(
        None,
        None,
        xa_cmod_xcmid(mod_),
        (if al_truthy(&(prof)) { xa_cmod_xcmfuns(mod_) } else { None }),
        None,
        None,
        None,
        None,
        None,
        xa_cmod_xcmsyms(mod_),
        None,
        xa_cmod_xcmstrs(mod_),
        None,
        xa_cmod_xcmbigs(mod_),
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        xa_cmod_xcmprof(mod_),
        xa_cmod_xcmobjpfx(mod_),
        xa_cmod_xcmpure(mod_),
        xa_cmod_o2_p(mod_),
        xa_cmod_xcmqlbls(mod_),
        xa_cmod_xcmdbg(mod_)
    )
}

/// Fused M4b parallel worker: lowers a slice of defs to AIR, specializes known local closures when inline-p is set,
/// registers lifted lambdas, and compiles each function into a packed x86-64 chunk.
pub fn xa_air_m4b_par_fused_chunk(task: Val) -> Val {
    let k = nth(0, task);
    let base_id = nth(1, task);
    let base_did = nth(2, task);
    let chunk_defs = nth(3, task);
    let cmodp = nth(4, task);
    let fn_sigs = nth(5, task);
    let flm_in = nth(6, task);
    let fn_lbl_map0 = if ((!flm_in.is_none()) && flm_in.contains_key(sym("xa-fpx-preconditions"))) {
        flm_in
    } else {
        xa_be_x64_fpx_label_map(flm_in)
    };
    let top_fn = nth(7, task);
    let wopts = nth(8, task);
    let init_jit_p = nth(0, wopts);
    let prof = nth(1, wopts);
    let inline_p = nth(2, wopts);
    let pure_clo = nth(3, wopts);
    let wt4 = tail(tail(tail(tail(wopts))));
    let hoist_bclo = (if pairp(wt4) { head(wt4) } else { None });
    let hoist_tgt = (if (pairp(wt4) && pairp(tail(wt4))) { head(tail(wt4)) } else { None });
    let o1_ctx = if (pairp(wt4) && pairp(tail(wt4)) && pairp(tail(tail(wt4)))) {
        head(tail(tail(wt4)))
    } else {
        None
    };
    let st0 = xa_air_l_mk_st(fn_sigs, HashMap::new(), None, base_did);
    let st0a = xa_air_l_st_set_opts(st0, pure_clo, None, None, top_fn);
    let lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None);
    if al_truthy(&(xa_air_err_p(lr))) {
        panic!("{}", tail(lr));
    } else {
        let hfuncs0 = head(tail(lr));
        let chunk_data = tail(tail(lr));
        let leaf_data = (if o1_ctx.is_none() { None } else { nth(2, o1_ctx) });
        let dm0 = xa_air_build_data_map_loop(chunk_data, HashMap::new());
        let data_map = (if leaf_data.is_none() { dm0 } else { xa_air_build_data_map_loop(leaf_data, dm0) });
        let dk0 = xa_air_h2l_build_data_kinds(chunk_data, HashMap::new());
        let data_kinds = (if leaf_data.is_none() { dk0 } else { xa_air_h2l_build_data_kinds(leaf_data, dk0) });
        let hfuncs1 = (if al_truthy(&(inline_p)) { xa_air_opt_h_known_clo_local(hfuncs0) } else { (if (!o1_ctx.is_none()) { xa_air_m4b_o1_chunk_opt(hfuncs0, o1_ctx, data_kinds) } else { hfuncs0 }) });
        let objpfx = xa_cat3("_c", k.to_string(), "_");
        let fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs1, fn_lbl_map0, objpfx, 0);
        let m0 = xa_cmod_upd(
            cmodp,
            _code,
            None,
            _cold,
            None,
            _id,
            base_id,
            _lams,
            None,
            _symord,
            None,
            _strord,
            None,
            _bigord,
            None,
            _quos,
            None,
            _data,
            xa_air_emit_lam_clos_loop(hfuncs1, fn_lbl_map, top_fn, fn_lbl_map0, None),
            _dbg,
            xa_dws_dbg_worker(xa_cmod_xcmdbg(cmodp), base_id)
        );
        let bclo_tbl = (if al_truthy(&(init_jit_p)) { HashMap::new() } else { (if (!hoist_bclo.is_none()) { hoist_bclo } else { xa_air_rt_bclo_table() }) });
        let target = (if hoist_tgt.is_none() { xa_air_ra_target_x64() } else { hoist_tgt });
        let pctx = (if prof.is_none() { None } else { cons(xa_cmod_xcmfuns(m0), top_fn) });
        let res = xa_air_m4b_par_fused_chunk_loop(hfuncs1, data_kinds, fn_lbl_map, data_map, bclo_tbl, m0, xa_stream_new(0, None), None, target, init_jit_p, HashMap::new(), None, HashMap::new(), None, pctx, None);
        let mf = nth(0, res);
        let csst = nth(1, res);
        let sdefs = nth(2, res);
        let jit0 = nth(3, res);
        let bseen0 = nth(4, res);
        let bacc0 = nth(5, res);
        let rt_refs = nth(6, res);
        let b1 = if (al_truthy(&(jit0)) || chunk_data.is_none()) {
            cons(bseen0, bacc0)
        } else {
            xa_air_m4b_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0)
        };
        let mfd = xa_cmod_xcmdata(mf);
        let mfq = xa_cmod_xcmquos(mf);
        let b2 = if (al_truthy(&(jit0)) || mfd.is_none()) {
            b1
        } else {
            xa_air_m4b_scan_sexp_bclos(mfd, bclo_tbl, head(b1), tail(b1))
        };
        let b3 = if (al_truthy(&(jit0)) || mfq.is_none()) {
            b2
        } else {
            xa_air_m4b_scan_sexp_bclos(mfq, bclo_tbl, head(b2), tail(b2))
        };
        let bclos = (if al_truthy(&(jit0)) { None } else { reverse(tail(b3)) });
        let jit_f = (if al_truthy(&(jit0)) { jit0 } else { xa_air_m4b_any_full_runtime_ref_p(bclos) });
        let cpos0 = head(csst);
        let cpad = (if al_truthy(&(xa_cmod_o2_p(mf))) { xa_align32_pad(cpos0) } else { 0 });
        let cpos = al_wrap((cpos0 + cpad));
        let cacc = xa_push_nops(cpad, nth(2, csst));
        let packed = xa_par_pack_cacc(cacc, 0, None, None);
        let pchunk = vec![
            cpos,
            nth(0, packed),
            nth(1, packed),
            nth(2, packed),
            sdefs,
            xa_cmod_xcmcold(mf),
            xa_cmod_xcmsymord(mf),
            xa_cmod_xcmstrord(mf),
            xa_cmod_xcmbigord(mf),
            mfq,
            mfd,
            xa_cmod_xcmdbg(mf)
        ];
        vec![pchunk, jit_f, bclos, (if al_truthy(&(jit_f)) { None } else { rt_refs })]
    }
}

/// Sum cons-cell counts of all static quote images (`>= xa-qs-min-cells` cells) in `(qid . qv)` list `quos`.
// local
fn xa_air_m4b_qs_cells_sum(quos: Val, acc: Val) -> Val {
    if quos.is_none() {
        acc
    } else {
        let qv = tail(head(quos));
        let n = (if pairp(qv) { xa_qs_cells_loop(vec![qv], 0) } else { -1 });
        xa_air_m4b_qs_cells_sum(tail(quos), (if (n >= xa_qs_min_cells()) { al_wrap((acc + n)) } else { acc }))
    }
}

/// True when `call.rt` callee `rtn` always allocates and returns a fresh boxed `f64` value (`rt_b_f64` is excluded
/// because it returns an existing `f64` argument unchanged, preserving `eq` identity).
// local
fn xa_air_m4b_f64_rt_fresh_p(op: Val, args: Val) -> Val {
    if (op == "call.rt") {
        if pairp(args) {
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                {
                    let rtn = xa_air_v_op_arg1(head(args)).to_string();
                    (
                        (rtn == "rt_b_f64_add") ||
                        (
                            (rtn == "rt_b_f64_sub") ||
                            (
                                (rtn == "rt_b_f64_mul") ||
                                (
                                    (rtn == "rt_b_f64_div") ||
                                    (
                                        (rtn == "rt_b_f64_sqrt") ||
                                        (
                                            (rtn == "rt_b_f64_floor") ||
                                            (
                                                (rtn == "rt_b_f64_ceil") ||
                                                ((rtn == "rt_b_f64_trunc") || ((rtn == "rt_b_f64_vec_ref") || (rtn == "rt_b_f32_vec_ref")))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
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

/// True when `call.rt` callee `rtn` is guaranteed to return a boxed `f64` value (may alias its input, e.g. `rt_b_f64`).
// local
fn xa_air_m4b_f64_rt_known_p(op: Val, args: Val) -> Val {
    al_or(
        xa_air_m4b_f64_rt_fresh_p(op, args),
        || (
            (op == "call.rt") &&
            (
                pairp(args) &&
                (
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(args)).to_string() == "rt_b_f64")
                )
            )
        )
    )
}

/// True when instruction `(op args)` consumes boxed `f64` operands without observing `eq` identity or escaping them.
/// When `allow-unbox-p` is nil, `h.f64.unbox` is treated as escaping so Rule 2(b) leaves box->unbox chains for Rule 1.
// local
fn xa_air_m4b_f64_rt_safe_use_p(op: Val, args: Val, allow_unbox_p: Val) -> Val {
    al_or(
        (if al_truthy(&(allow_unbox_p)) { (op == "h.f64.unbox") } else { None }),
        || if (op == "call.rt") {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    {
                        let rtn = xa_air_v_op_arg1(head(args)).to_string();
                        (
                            (rtn == "rt_b_f64_add") ||
                            (
                                (rtn == "rt_b_f64_sub") ||
                                (
                                    (rtn == "rt_b_f64_mul") ||
                                    (
                                        (rtn == "rt_b_f64_div") ||
                                        (
                                            (rtn == "rt_b_f64_sqrt") ||
                                            (
                                                (rtn == "rt_b_f64_floor") ||
                                                (
                                                    (rtn == "rt_b_f64_ceil") ||
                                                    (
                                                        (rtn == "rt_b_f64_trunc") ||
                                                        (
                                                            (rtn == "rt_b_f64_lt") ||
                                                            (
                                                                (rtn == "rt_b_f64_gt") ||
                                                                (
                                                                    (rtn == "rt_b_f64_eq") ||
                                                                    ((rtn == "rt_b_f64_to_int") || ((rtn == "rt_b_f64_vec_set") || (rtn == "rt_b_f32_vec_set")))
                                                                )
                                                            )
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
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Record every variable referenced in operand list `ops` (including inside `blk-ref` and `sw-arm`) into `esc`.
// local
fn xa_air_m4b_mark_ops(ops: Val, esc: Val) -> Val {
    if ops.is_none() {
        esc
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            xa_air_m4b_mark_ops(tail(ops), map_put(esc, xa_air_v_op_arg1(o), true))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_m4b_mark_ops(xa_append_fast(nth(2, o), tail(ops)), esc)
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_m4b_mark_ops(cons(nth(2, o), tail(ops)), esc)
        } else {
            xa_air_m4b_mark_ops(tail(ops), esc)
        }
    }
}

/// Record operands of instructions that may escape or observe identity on a `val` into `esc`.
// local
fn xa_air_m4b_f64_esc_insts(insts: Val, i: Val, n: Val, allow_unbox_p: Val, esc: Val) -> Val {
    if (i >= n) {
        esc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        xa_air_m4b_f64_esc_insts(insts, al_wrap((i + 1)), n, allow_unbox_p, if al_truthy(&(xa_air_m4b_f64_rt_safe_use_p(op, args, allow_unbox_p))) {
            esc
        } else {
            xa_air_m4b_mark_ops(args, esc)
        })
    }
}

/// Collect all variables in `blocks` that reach a terminator or any non-f64-consumer instruction.
// local
fn xa_air_m4b_f64_esc_blks(blocks: Val, b: Val, nb: Val, allow_unbox_p: Val, esc: Val) -> Val {
    if (b >= nb) {
        esc
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let e1 = xa_air_m4b_f64_esc_insts(iv, 0, iv.len(), allow_unbox_p, esc);
        let e2 = (if term.is_none() { e1 } else { xa_air_m4b_mark_ops(xa_air_term_args(term), e1) });
        xa_air_m4b_f64_esc_blks(blocks, al_wrap((b + 1)), nb, allow_unbox_p, e2)
    }
}

/// Live use count of `nm` from incremental map `rem` (falling back to initial `uses`).
// local
fn xa_air_m4b_live_use(nm: Val, uses: Val, rem: Val) -> Val {
    let c0 = rem.get(nm);
    let c = (if c0.is_none() { uses.get(nm) } else { c0 });
    if numberp(c) {
        c
    } else {
        0
    }
}

/// Update live use counts `rem` when folding instruction `d0 -> tgt` that consumed operand `consumed`.
// local
fn xa_air_m4b_transfer_uses(d0: Val, consumed: Val, tgt: Val, uses: Val, rem: Val) -> Val {
    let dc = xa_air_m4b_live_use(d0, uses, rem);
    let cc = xa_air_m4b_live_use(consumed, uses, rem);
    let r1 = map_put(rem, consumed, al_wrap((cc - 1)));
    let tc = xa_air_m4b_live_use(tgt, uses, r1);
    map_put(r1, tgt, al_wrap((tc + dc)))
}

/// Fast check for whether any instruction in `blocks` is `h.f64.box` or `h.f64.unbox`.
// local
fn xa_air_m4b_has_f64_box_insts_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        ((op == "h.f64.box") || (op == "h.f64.unbox"))
    })) {
        true
    } else {
        xa_air_m4b_has_f64_box_insts_p(insts, al_wrap((i + 1)), n)
    }
}

/// Fast scan across all blocks of a function to skip `xa-air-m4b-f64-clean` with zero allocations when absent.
// local
fn xa_air_m4b_has_f64_box_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_m4b_has_f64_box_insts_p(iv, 0, iv.len()))) {
            true
        } else {
            xa_air_m4b_has_f64_box_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Fold same-block `(h.f64.unbox (h.f64.box raw))` and `(h.f64.box (h.f64.unbox x))` roundtrips in one block.
/// `st` is `(box-src unb-src fresh-f64 known-f64 rem cand-dead sub chg)`. Returns `(insts-vec rem cand-dead sub chg)`.
// local
fn xa_air_m4b_f64_clean_insts(insts: Val, i: Val, n: Val, vt: Val, kinds: Val, uses: Val, esc: Val, st: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), nth(4, st), nth(5, st), nth(6, st), nth(7, st)]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let sub = nth(6, st);
        let args0 = xa_air_inst_args(ins);
        let args = (if (sub.len() == 0) { args0 } else { xa_air_opt_subst_ops(args0, sub, None) });
        let ins1 = if al_eq(args, args0) {
            ins
        } else {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                args,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        };
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let uq = al_or(
            xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"),
            || (if al_truthy(&(d0)) { xa_air_opt_h_inline_dsts_unique_p(ds, vt) } else { None })
        );
        let a0v = if (pairp(args) && tail(args).is_none() && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            xa_air_v_op_arg1(head(args))
        } else {
            None
        };
        if (al_truthy(&(d0)) &&
            (!al_truthy(&(uq))) &&
            al_truthy(&(a0v)) &&
            (op == "h.f64.unbox") &&
            (nth(0, st)).contains_key(a0v)) {
            let raw = (nth(0, st)).get(a0v);
            let rem1 = xa_air_m4b_transfer_uses(d0, a0v, raw, uses, nth(4, st));
            xa_air_m4b_f64_clean_insts(insts, al_wrap((i + 1)), n, vt, kinds, uses, esc, vec![
                nth(0, st),
                nth(1, st),
                nth(2, st),
                nth(3, st),
                rem1,
                map_put(nth(5, st), a0v, true),
                map_put(sub, d0, vec![sym("var"), raw]),
                true
            ], acc)
        } else if (al_truthy(&(d0)) &&
            (!al_truthy(&(uq))) &&
            al_truthy(&(a0v)) &&
            (op == "h.f64.box") &&
            (nth(1, st)).contains_key(a0v) &&
            al_truthy(&({
                let x = (nth(1, st)).get(a0v);
                if (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(x, vt), "unique"))))) {
                    if ((nth(2, st)).contains_key(x) &&
                            (xa_air_m4b_live_use(x, uses, nth(4, st)) == 1) &&
                            (xa_air_m4b_live_use(a0v, uses, nth(4, st)) == 1)) {
                        true
                    } else {
                        if (!esc.contains_key(d0)) {
                            if (nth(3, st)).contains_key(x) {
                                true
                            } else {
                                xa_air_opt_h_facts_satisfy_p(xa_air_v_val_facts(x, vt), "f64")
                            }
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            }))) {
            let x = (nth(1, st)).get(a0v);
            let fr1 = (if (nth(2, st)).contains_key(x) { map_del(nth(2, st), x) } else { nth(2, st) });
            let rem1 = xa_air_m4b_transfer_uses(d0, a0v, x, uses, nth(4, st));
            xa_air_m4b_f64_clean_insts(insts, al_wrap((i + 1)), n, vt, kinds, uses, esc, vec![
                nth(0, st),
                nth(1, st),
                fr1,
                nth(3, st),
                rem1,
                map_put(nth(5, st), a0v, true),
                map_put(sub, d0, vec![sym("var"), x]),
                true
            ], acc)
        } else {
            let bs1 = if (al_truthy(&(d0)) && (!al_truthy(&(uq))) && al_truthy(&(a0v)) && (op == "h.f64.box")) {
                map_put(nth(0, st), d0, a0v)
            } else {
                nth(0, st)
            };
            let us1 = if (al_truthy(&(d0)) && (!al_truthy(&(uq))) && al_truthy(&(a0v)) && (op == "h.f64.unbox")) {
                map_put(nth(1, st), d0, a0v)
            } else {
                nth(1, st)
            };
            let is_fr = if al_truthy(&(d0)) {
                if (!al_truthy(&(uq))) {
                    (if (op == "h.f64.box") { true } else { xa_air_m4b_f64_rt_fresh_p(op, args) })
                } else {
                    None
                }
            } else {
                None
            };
            let fr1 = (if al_truthy(&(is_fr)) { map_put(nth(2, st), d0, true) } else { nth(2, st) });
            let is_kn = if al_truthy(&(is_fr)) {
                is_fr
            } else {
                al_or(
                    if al_truthy(&(d0)) {
                        (if (!al_truthy(&(uq))) { xa_air_m4b_f64_rt_known_p(op, args) } else { None })
                    } else {
                        None
                    },
                    || if al_truthy(&(d0)) {
                        (
                            (!kinds.is_none()) &&
                            (
                                (op == "h.const") &&
                                (
                                    pairp(args) &&
                                    (
                                        al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) &&
                                        (xa_sb_get_val(xa_air_v_op_arg1(head(args)).to_string(), kinds) == "f64")
                                    )
                                )
                            )
                        )
                    } else {
                        None
                    }
                )
            };
            let kn1 = (if al_truthy(&(is_kn)) { map_put(nth(3, st), d0, true) } else { nth(3, st) });
            xa_air_m4b_f64_clean_insts(insts, al_wrap((i + 1)), n, vt, kinds, uses, esc, vec![bs1, us1, fr1, kn1, nth(4, st), nth(5, st), sub, nth(7, st)], cons(ins1, acc))
        }
    }
}

/// Filter instructions of `iv` dropping any `cand-dead` def whose final post-substitution use count in `uses2` is 0.
// local
fn xa_air_m4b_prune_dead_insts(iv: Val, i: Val, n: Val, cand_dead: Val, uses2: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(iv, i);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let drop = (if al_truthy(&(d0)) { (cand_dead.contains_key(d0) && uses2.get(d0).is_none()) } else { None });
        xa_air_m4b_prune_dead_insts(iv, al_wrap((i + 1)), n, cand_dead, uses2, (if al_truthy(&(drop)) { acc } else { cons(ins, acc) }))
    }
}

/// Drop truly dead `cand-dead` box/unbox instructions across all substituted blocks using exact post-subst `uses2`.
// local
fn xa_air_m4b_prune_dead_blks(blocks: Val, b: Val, nb: Val, cand_dead: Val, uses2: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let niv = xa_air_m4b_prune_dead_insts(iv, 0, iv.len(), cand_dead, uses2, None);
        xa_air_m4b_prune_dead_blks(blocks, al_wrap((b + 1)), nb, cand_dead, uses2, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                niv,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Run same-block `h.f64.box`/`h.f64.unbox` cleanup over all blocks of a function.
// local
fn xa_air_m4b_f64_clean_blks(blocks: Val, b: Val, nb: Val, vt: Val, kinds: Val, uses: Val, esc: Val, rem: Val, cdead: Val, sub: Val, chg: Val, acc: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), cdead, sub, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_m4b_f64_clean_insts(iv, 0, iv.len(), vt, kinds, uses, esc, vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), rem, cdead, sub, chg], None);
        let sub1 = nth(3, r);
        let term0 = xa_air_blk_term(blk);
        let term1 = (if (sub1.len() == 0) { term0 } else { xa_air_opt_subst_term(term0, sub1) });
        xa_air_m4b_f64_clean_blks(blocks, al_wrap((b + 1)), nb, vt, kinds, uses, esc, nth(1, r), nth(2, r), sub1, nth(4, r), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                term1,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Eliminate redundant same-block `h.f64.box`/`h.f64.unbox` pairs left by M4b jump merging or -O1 `_rmv` unboxing.
pub fn xa_air_m4b_f64_clean(fn_: Val, kinds: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (!(al_truthy(&(xa_air_m4b_has_f64_box_p(blocks, 0, nb))))) {
        fn_
    } else {
        let vt = xa_air_fn_valtbl(fn_);
        let uses = xa_air_opt_count_uses_blks(blocks, 0, nb, HashMap::new());
        let esc = xa_air_m4b_f64_esc_blks(blocks, 0, nb, None, HashMap::new());
        let r = xa_air_m4b_f64_clean_blks(blocks, 0, nb, vt, kinds, uses, esc, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
        if (!(al_truthy(&(nth(3, r))))) {
            fn_
        } else {
            let bs1 = nth(0, r);
            let cdead = nth(1, r);
            let sub = nth(2, r);
            let bs2 = (if (sub.len() == 0) { bs1 } else { xa_air_opt_apply_subst_blks(bs1, 0, bs1.len(), sub, None) });
            let bs3 = if (cdead.len() == 0) {
                bs2
            } else {
                xa_air_m4b_prune_dead_blks(bs2, 0, bs2.len(), cdead, xa_air_opt_count_uses_blks(bs2, 0, bs2.len(), HashMap::new()), None)
            };
            xa_air_opt_rebuild_fn(fn_, bs3)
        }
    }
}

/// True when `fn` is a closed-world `_rmv` / `_rmv6` multi-return worker eligible for in-place `f64` slot unboxing.
// local
fn xa_air_m4b_rmv_worker_p(fn_: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let rets = xa_air_fn_rets(fn_);
    let n = xa_list_len(rets);
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "closed-world"))) {
        if al_truthy(&(al_or(xa_air_w13b_ends_with_p(nm, "_rmv"), || xa_air_w13b_ends_with_p(nm, "_rmv6")))) {
            (if (n >= 2) { (if (n <= 8) { xa_air_ipa_all_val_p(rets) } else { None }) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `fns` contains at least one closed-world `_rmv` / `_rmv6` worker.
pub fn xa_air_m4b_rmv_any_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&({
        let nm = xa_air_fn_name(head(fns));
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "closed-world"))) {
            al_or(xa_air_w13b_ends_with_p(nm, "_rmv"), || xa_air_w13b_ends_with_p(nm, "_rmv6"))
        } else {
            None
        }
    })) {
        true
    } else {
        xa_air_m4b_rmv_any_p(tail(fns))
    }
}

/// True when any function in `fns` already carries the `raw-mv` attribute (indicating `xa-air-w13b-promote-mod` ran).
pub fn xa_air_m4b_any_raw_mv_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "raw-mv"))) {
        true
    } else {
        xa_air_m4b_any_raw_mv_p(tail(fns))
    }
}

/// True when S-expression worklist `stk` contains a `(values ...)` form anywhere outside quotes.
// local
fn xa_air_m4b_sexp_has_values_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_air_m4b_sexp_has_values_p(rem)
        } else if al_eq(head(x), sym("quote")) {
            xa_air_m4b_sexp_has_values_p(rem)
        } else if (symbolp(head(x)) &&
            (head(x).to_string() == "values") &&
            pairp(tail(x)) &&
            pairp(tail(tail(x)))) {
            true
        } else {
            xa_air_m4b_sexp_has_values_p(cons(head(x), cons(tail(x), rem)))
        }
    }
}

/// True when any private `def-` in `names` contains a multi-value `(values ...)` form.
// local
fn xa_air_m4b_priv_has_values_p(names: Val, funs: Val) -> Val {
    if names.is_none() {
        None
    } else if al_truthy(&({
        let rec = xa_sb_get_val(head(names), funs);
        (if pairp(rec) { xa_air_m4b_sexp_has_values_p(nth(3, rec)) } else { None })
    })) {
        true
    } else {
        xa_air_m4b_priv_has_values_p(tail(names), funs)
    }
}

/// Fast AST check for whether `-O1` `cmod` can produce any closed-world `_rmv` workers.
pub fn xa_air_m4b_o1_has_rmv_p(cmod: Val) -> Val {
    if al_truthy(&(xa_air_w13b_mode_on_p(cmod))) {
        {
            let exports = xa_build_name_set(xa_cmod_xcmexports(cmod), None);
            let priv_ = xa_air_m4b_inline_private(xa_cmod_xcmfunord(cmod), xa_cmod_xcmlocals(cmod), exports, None);
            xa_air_m4b_priv_has_values_p(priv_, xa_cmod_xcmfuns(cmod))
        }
    } else {
        None
    }
}

/// Collect eligible closed-world `_rmv` workers into map `acc`.
// local
fn xa_air_m4b_rmv_collect_cands(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        xa_air_m4b_rmv_collect_cands(tail(fns), if al_truthy(&(xa_air_m4b_rmv_worker_p(fn_))) {
            map_put(acc, xa_air_fn_name(fn_), fn_)
        } else {
            acc
        })
    }
}

/// Bitmask of destination indices `j` in `dsts` whose variable appears in `esc` (cannot unbox `'const` slots).
// local
fn xa_air_m4b_rmv_dst_esc_mask(dsts: Val, j: Val, esc: Val, mask: Val) -> Val {
    if dsts.is_none() {
        mask
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        xa_air_m4b_rmv_dst_esc_mask(tail(dsts), al_wrap((j + 1)), esc, (if esc.contains_key(nm) { (mask | al_wrap((1 << (j & 63)))) } else { mask }))
    }
}

/// Scan instructions of one caller block for calls targeting `_rmv` candidates `cands`, updating `(bad . ncm)`.
// local
fn xa_air_m4b_rmv_scan_insts(insts: Val, i: Val, n: Val, vt: Val, esc: Val, cands: Val, bad: Val, ncm: Val) -> Val {
    if (i >= n) {
        cons(bad, ncm)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let cname = if (((op == "call") || (op == "call.u")) &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        let cfn = (if cname.is_none() { None } else { cands.get(cname) });
        if cfn.is_none() {
            xa_air_m4b_rmv_scan_insts(insts, al_wrap((i + 1)), n, vt, esc, cands, bad, ncm)
        } else {
            let ok = if (op == "call") {
                if al_truthy(&(xa_air_ipa_call_ok_p(ins, vt))) {
                    if xa_air_inst_facts(ins).is_none() {
                        if (xa_air_v_get_attr(xa_air_inst_attrs(ins), "abi")).is_none() {
                            if al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(cfn), vt))) {
                                xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(cfn))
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
            let nbad = (if al_truthy(&(ok)) { bad } else { map_put(bad, cname, true) });
            let m0 = {
                let v = ncm.get(cname);
                if v.is_none() {
                    0
                } else {
                    v
                }
            };
            let m1 = xa_air_m4b_rmv_dst_esc_mask(xa_air_inst_dsts(ins), 0, esc, m0);
            xa_air_m4b_rmv_scan_insts(insts, al_wrap((i + 1)), n, vt, esc, cands, nbad, map_put(ncm, cname, m1))
        }
    }
}

/// Scan blocks of one caller for `_rmv` call safety and non-plain `tailcall` / `tailcall.u` into candidates.
// local
fn xa_air_m4b_rmv_scan_blks(blocks: Val, b: Val, nb: Val, vt: Val, esc: Val, cands: Val, bad: Val, ncm: Val) -> Val {
    if (b >= nb) {
        cons(bad, ncm)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_m4b_rmv_scan_insts(iv, 0, iv.len(), vt, esc, cands, bad, ncm);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let tc = if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(targs) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(targs)).to_string()
        } else {
            None
        };
        let nbad = if (al_truthy(&(tc)) &&
                cands.contains_key(tc) &&
                ((top == "tailcall.u") || (!xa_air_term_attrs(term).is_none()))) {
            map_put(head(r), tc, true)
        } else {
            head(r)
        };
        xa_air_m4b_rmv_scan_blks(blocks, al_wrap((b + 1)), nb, vt, esc, cands, nbad, tail(r))
    }
}

/// Scan all callers in `fns` for unsafe `_rmv` sites and per-slot escape masks. Returns `(bad . ncm)`.
// local
fn xa_air_m4b_rmv_scan_callers(fns: Val, cands: Val, bad: Val, ncm: Val) -> Val {
    if fns.is_none() {
        cons(bad, ncm)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let esc = xa_air_m4b_f64_esc_blks(blks, 0, nb, true, HashMap::new());
        let r = xa_air_m4b_rmv_scan_blks(blks, 0, nb, xa_air_fn_valtbl(fn_), esc, cands, bad, ncm);
        xa_air_m4b_rmv_scan_callers(tail(fns), cands, head(r), tail(r))
    }
}

/// True when operand `op` has exact use count 1 at every hop along single-edge params and checks back to a fresh
/// non-aliasing producer (rejecting `rt_b_f64` and any box that also escapes into a list, vec, or sibling slot).
// local
fn xa_air_m4b_rmv_unique_chain_p(op: Val, vt: Val, blocks: Val, inc1: Val, use_cnt: Val, fuel: Val) -> Val {
    if ((fuel <= 0) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(op);
        if (!(use_cnt.get(nm) == 1)) {
            None
        } else {
            let ve = vt.get(nm);
            let dop = (if ve.is_none() { "" } else { nth(5, ve) });
            if (dop == "param") {
                let blk = al_vec_ref(blocks, nth(3, ve));
                let args = inc1.get(xa_air_blk_name(blk));
                let j = (if args.is_none() { -1 } else { xa_air_ipa_param_idx(xa_air_blk_params(blk), nm, 0) });
                if ((j < 0) || (j >= xa_list_len(args))) {
                    None
                } else {
                    xa_air_m4b_rmv_unique_chain_p(nth(j, args), vt, blocks, inc1, use_cnt, al_wrap((fuel - 1)))
                }
            } else if ((dop == "h.check") || (dop == "h.refine")) {
                let ins = xa_air_ipa_def_inst(nm, vt, blocks);
                let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
                let src = (if (dop == "h.check") { nth(1, args) } else { head(args) });
                if src.is_none() {
                    None
                } else {
                    xa_air_m4b_rmv_unique_chain_p(src, vt, blocks, inc1, use_cnt, al_wrap((fuel - 1)))
                }
            } else if (dop == "call.rt") {
                let ins = xa_air_ipa_def_inst(nm, vt, blocks);
                let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
                (!(pairp(args) &&
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(args)).to_string() == "rt_b_f64")))
            } else {
                true
            }
        }
    }
}

/// Classify slot `j` across all return `sites`: `'f64` when every site is uniquely-used fresh (or fresh/const with >=1
/// uniquely-used fresh and `allow-const` true), else `'val`.
// local
fn xa_air_m4b_rmv_slot_cls(sites: Val, j: Val, ctx: Val, use_cnt: Val, allow_const: Val, has_fresh: Val) -> Val {
    if sites.is_none() {
        if al_truthy(&(has_fresh)) {
            sym("f64")
        } else {
            sym("val")
        }
    } else {
        let op = nth(j, nth(1, head(sites)));
        let c = xa_air_ipa_f64_class(op, ctx);
        if (al_eq(c, sym("fresh")) &&
            al_truthy(&(xa_air_m4b_rmv_unique_chain_p(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), use_cnt, 16)))) {
            xa_air_m4b_rmv_slot_cls(tail(sites), j, ctx, use_cnt, allow_const, true)
        } else if (al_truthy(&(allow_const)) && al_eq(c, sym("const"))) {
            xa_air_m4b_rmv_slot_cls(tail(sites), j, ctx, use_cnt, allow_const, has_fresh)
        } else {
            sym("val")
        }
    }
}

/// Classify all `n` return slots of a candidate `_rmv` worker from `j` upward.
// local
fn xa_air_m4b_rmv_cls_loop(sites: Val, j: Val, n: Val, ctx: Val, use_cnt: Val, ncm: Val, acc: Val) -> Val {
    if (j >= n) {
        reverse(acc)
    } else {
        let allow_c = ((ncm & al_wrap((1 << (j & 63)))) == 0);
        xa_air_m4b_rmv_cls_loop(sites, al_wrap((j + 1)), n, ctx, use_cnt, ncm, cons(xa_air_m4b_rmv_slot_cls(sites, j, ctx, use_cnt, allow_c, None), acc))
    }
}

/// True when `cls` fits `raw-mv` hardware registers (`ng <= 4`, `nf <= fp-lim`, `ng + nf <= 8`).
// local
fn xa_air_m4b_rmv_lanes_ok_p(cls: Val, fp_lim: Val, ng: Val, nf: Val) -> Val {
    if cls.is_none() {
        ((ng <= 4) && ((nf <= fp_lim) && (al_wrap((ng + nf)) <= 8)))
    } else if al_eq(head(cls), sym("f64")) {
        xa_air_m4b_rmv_lanes_ok_p(tail(cls), fp_lim, ng, al_wrap((nf + 1)))
    } else {
        xa_air_m4b_rmv_lanes_ok_p(tail(cls), fp_lim, al_wrap((ng + 1)), nf)
    }
}

/// Local multi-return `f64`-unboxing analysis of closed-world `_rmv` worker `fn` (`2..8` slots).
// local
fn xa_air_m4b_rmv_local(fn_: Val, dk: Val, ncm: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let rets = xa_air_fn_rets(fn_);
    let n = xa_list_len(rets);
    let fp_lim = (if al_truthy(&(xa_air_w13b_ends_with_p(nm, "_rmv6"))) { 6 } else { 8 });
    if (!(al_truthy(&(xa_air_ipa_callee_ok_p(fn_, 600))))) {
        None
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let inc = xa_air_ipa_inc_blks(blocks, 0, nb, HashMap::new());
        let rc = xa_air_ipa_rj_cands(blocks, 0, nb, n, inc, HashMap::new());
        let joins = xa_air_ipa_rj_keep(map_keys(rc), rc, al_wrap((rc.len() + 1)), HashMap::new());
        let sf = xa_air_ipa_ret_sites(blocks, 0, nb, joins, None, None);
        if (sf.is_none() || ((nth(0, sf)).is_none() && (nth(1, sf)).is_none())) {
            None
        } else {
            let vt = xa_air_fn_valtbl(fn_);
            let use_cnt = xa_air_opt_count_uses_blks(blocks, 0, nb, HashMap::new());
            let ctx = vec![
                vt,
                blocks,
                xa_air_ipa_inc1(map_keys(inc), inc, xa_air_blk_name(blocks[0]), HashMap::new()),
                dk
            ];
            let cls = if (nth(0, sf)).is_none() {
                None
            } else {
                xa_air_m4b_rmv_cls_loop(nth(0, sf), 0, n, ctx, use_cnt, ncm, None)
            };
            let sp = if (al_truthy(&(cls)) &&
                    al_truthy(&(xa_air_v_in_list_p(sym("f64"), cls))) &&
                    al_truthy(&(xa_air_m4b_rmv_lanes_ok_p(cls, fp_lim, 0, 0)))) {
                vec![sym("mv"), cls]
            } else {
                None
            };
            vec![nth(0, sf), nth(1, sf), joins, sp, ctx, use_cnt]
        }
    }
}

/// Analyze all non-escaped, non-bad `_rmv` candidates in `names` into `(lcs . specs)`.
// local
fn xa_air_m4b_rmv_analyze(names: Val, cands: Val, esc: Val, bad_mv: Val, bad: Val, nstail: Val, ncm: Val, dk: Val, lcs: Val, specs: Val) -> Val {
    if names.is_none() {
        cons(lcs, specs)
    } else {
        let nm = head(names);
        let skip = (esc.contains_key(nm) || (bad_mv.contains_key(nm) || bad.contains_key(nm)));
        let mask = if nstail.contains_key(nm) {
            -1
        } else {
            {
                let v = ncm.get(nm);
                if v.is_none() {
                    0
                } else {
                    v
                }
            }
        };
        let lc = (if al_truthy(&(skip)) { None } else { xa_air_m4b_rmv_local(cands.get(nm), dk, mask) });
        let sp0 = (if lc.is_none() { None } else { nth(3, lc) });
        xa_air_m4b_rmv_analyze(tail(names), cands, esc, bad_mv, bad, nstail, ncm, dk, (if lc.is_none() { lcs } else { map_put(lcs, nm, lc) }), (if lc.is_none() { specs } else { (if (!sp0.is_none()) { map_put(specs, nm, sp0) } else { (if (!((nth(1, lc)).is_none())) { map_put(specs, nm, sym("pending")) } else { specs }) }) }))
    }
}

/// Resolve forwarding `fwds` of candidate `nm` against `specs`: returns `cur`, `'pending`, or `nil` (reject).
// local
fn xa_air_m4b_rmv_fwds_ok(fwds: Val, nm: Val, cur: Val, specs: Val) -> Val {
    if fwds.is_none() {
        cur
    } else {
        let tgt = nth(1, head(fwds));
        let tsp = (if (tgt == nm) { cur } else { specs.get(tgt) });
        if (tgt == nm) {
            xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, cur, specs)
        } else if tsp.is_none() {
            None
        } else if al_eq(tsp, sym("pending")) {
            xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, (if cur.is_none() { sym("pending") } else { cur }), specs)
        } else if (cur.is_none() || al_eq(cur, sym("pending"))) {
            xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, tsp, specs)
        } else if (cur == tsp) {
            xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, cur, specs)
        } else {
            None
        }
    }
}

/// True when every tailcall target in `tgts` of caller `caller` agrees with `caller`'s spec in `specs`.
// local
fn xa_air_m4b_rmv_tedge_ok_p(tgts: Val, caller: Val, csp: Val, specs: Val) -> Val {
    if tgts.is_none() {
        true
    } else if al_truthy(&({
        let tgt = head(tgts);
        let tsp = (if symbolp(tgt) { None } else { specs.get(tgt) });
        (((!csp.is_none()) && (!(csp == tsp))) || ((!tsp.is_none()) && (!(csp == tsp))))
    })) {
        None
    } else {
        xa_air_m4b_rmv_tedge_ok_p(tail(tgts), caller, csp, specs)
    }
}

/// Demote any candidate in `specs` touched by an inconsistent tailcall edge in `tkeys` / `tedges`.
// local
fn xa_air_m4b_rmv_demote_tedges(tkeys: Val, tedges: Val, specs: Val, chg: Val) -> Val {
    if tkeys.is_none() {
        cons(specs, chg)
    } else {
        let caller = head(tkeys);
        let tgts = tedges.get(caller);
        let csp = specs.get(caller);
        if al_truthy(&(xa_air_m4b_rmv_tedge_ok_p(tgts, caller, csp, specs))) {
            xa_air_m4b_rmv_demote_tedges(tail(tkeys), tedges, specs, chg)
        } else {
            let s1 = (if csp.is_none() { specs } else { map_del(specs, caller) });
            let s2 = xa_air_m4b_rmv_del_tgts(tgts, s1);
            xa_air_m4b_rmv_demote_tedges(tail(tkeys), tedges, s2, true)
        }
    }
}

/// Remove every string target in `tgts` present in `specs`.
// local
fn xa_air_m4b_rmv_del_tgts(tgts: Val, specs: Val) -> Val {
    if tgts.is_none() {
        specs
    } else {
        let t0 = head(tgts);
        xa_air_m4b_rmv_del_tgts(tail(tgts), (if (stringp(t0) && specs.contains_key(t0)) { map_del(specs, t0) } else { specs }))
    }
}

/// One pass resolving `fwds` and checking symmetric tailcall agreement across `lcs` and `tedges`.
// local
fn xa_air_m4b_rmv_fix_step(names: Val, lcs: Val, specs: Val, acc: Val, chg: Val) -> Val {
    if names.is_none() {
        cons(acc, chg)
    } else {
        let nm = head(names);
        let old = specs.get(nm);
        let lc = lcs.get(nm);
        let cur = (if (old.is_none() || al_eq(old, sym("pending"))) { nth(3, lc) } else { old });
        let nxt = (if old.is_none() { None } else { xa_air_m4b_rmv_fwds_ok(nth(1, lc), nm, cur, specs) });
        xa_air_m4b_rmv_fix_step(tail(names), lcs, specs, (if nxt.is_none() { acc } else { map_put(acc, nm, nxt) }), (if al_truthy(&(chg)) { chg } else { (!(nxt == old)) }))
    }
}

/// Drop any unresolved `'pending` entries from `specs`.
// local
fn xa_air_m4b_rmv_drop_pending(names: Val, specs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let sp = specs.get(head(names));
        xa_air_m4b_rmv_drop_pending(tail(names), specs, (if (pairp(sp) && al_eq(head(sp), sym("mv"))) { map_put(acc, head(names), sp) } else { acc }))
    }
}

/// Resolve forwarding `fwds` to fixpoint before dropping unresolved `'pending` entries.
// local
fn xa_air_m4b_rmv_resolve_loop(names: Val, lcs: Val, specs: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        xa_air_m4b_rmv_drop_pending(map_keys(specs), specs, HashMap::new())
    } else {
        let r = xa_air_m4b_rmv_fix_step(names, lcs, specs, HashMap::new(), None);
        if (!al_truthy(&(tail(r)))) {
            xa_air_m4b_rmv_drop_pending(map_keys(head(r)), head(r), HashMap::new())
        } else {
            xa_air_m4b_rmv_resolve_loop(names, lcs, head(r), al_wrap((fuel - 1)))
        }
    }
}

/// Repeatedly demote any candidate in `specs` incident to an inconsistent tailcall edge until fixpoint.
// local
fn xa_air_m4b_rmv_demote_loop(tkeys: Val, tedges: Val, specs: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        specs
    } else {
        let r = xa_air_m4b_rmv_demote_tedges(tkeys, tedges, specs, None);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_air_m4b_rmv_demote_loop(tkeys, tedges, head(r), al_wrap((fuel - 1)))
        }
    }
}

/// Iterate `_rmv` spec resolution first, then symmetric tailcall demotion to fixpoint.
// local
fn xa_air_m4b_rmv_fix(names: Val, tkeys: Val, lcs: Val, tedges: Val, specs: Val, fuel: Val) -> Val {
    let sp1 = xa_air_m4b_rmv_resolve_loop(names, lcs, specs, fuel);
    xa_air_m4b_rmv_demote_loop(tkeys, tedges, sp1, fuel)
}

/// Identity map `nm -> nm` for in-place `_rmv` rewrites.
// local
fn xa_air_m4b_id_map(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_m4b_id_map(tail(names), map_put(acc, head(names), head(names)))
    }
}

/// Rewrite one surviving `_rmv` worker in place to return raw `f64` lanes for its unboxed slots.
// local
fn xa_air_m4b_rmv_rewrite_callee(fn_: Val, sp: Val, lc: Val, names: Val, dk: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let sm = xa_air_ipa_by_blk(nth(0, lc), HashMap::new());
    let fwm = xa_air_ipa_by_blk(nth(1, lc), HashMap::new());
    let tys = xa_air_ipa_spec_rets(sp);
    let nblks = xa_air_ipa_clone_blks(blks, 0, blks.len(), fn_, sp, lc, sm, fwm, names, tys, HashMap::new(), None);
    let eff = ({
        let e = xa_air_fn_effects(fn_);
        if numberp(e) {
            e
        } else {
            0
        }
    } | xa_air_eff_bit("trap"));
    let nf0 = xa_air_mk_fn(
        xa_air_fn_name(fn_),
        xa_air_fn_params(fn_),
        tys,
        eff,
        xa_air_fn_caps(fn_),
        nblks,
        None,
        None,
        None,
        xa_air_fn_attrs(fn_)
    );
    xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(nf0, nblks), dk)
}

/// Rewrite direct `call` sites targeting in-place unboxed `_rmv` workers in one block's instructions.
// local
fn xa_air_m4b_rmv_rw_insts(insts: Val, i: Val, n: Val, specs: Val, used: Val, cnt: Val, chg: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), used, cnt, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let cname = if ((xa_air_inst_op(ins).to_string() == "call") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        let sp = (if cname.is_none() { None } else { specs.get(cname) });
        if sp.is_none() {
            xa_air_m4b_rmv_rw_insts(insts, al_wrap((i + 1)), n, specs, used, cnt, chg, cons(ins, acc))
        } else {
            let src = xa_air_inst_src(ins);
            let mr = xa_air_ipa_mv_dsts(nth(1, sp), xa_air_inst_dsts(ins), src, used, cnt, None, None);
            let attrs0 = xa_air_inst_attrs(ins);
            let attrs = if al_truthy(&(xa_air_v_has_attr_p(attrs0, "mv-exact"))) {
                attrs0
            } else {
                cons(vec!["mv-exact", true], attrs0)
            };
            let ncall = xa_air_mk_inst(nth(0, mr), "call", args, None, src, attrs);
            xa_air_m4b_rmv_rw_insts(insts, al_wrap((i + 1)), n, specs, nth(2, mr), nth(3, mr), true, xa_append_fast(nth(1, mr), cons(ncall, acc)))
        }
    }
}

/// Rewrite all blocks of one caller for in-place unboxed `_rmv` callees in `specs`.
// local
fn xa_air_m4b_rmv_rw_blks(blocks: Val, b: Val, nb: Val, specs: Val, used: Val, cnt: Val, chg: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_m4b_rmv_rw_insts(iv, 0, iv.len(), specs, used, cnt, chg, None);
        xa_air_m4b_rmv_rw_blks(blocks, al_wrap((b + 1)), nb, specs, nth(1, r), nth(2, r), nth(3, r), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Rewrite one function in place: first its own return sites if in `specs`, then every direct call to `specs`.
// local
fn xa_air_m4b_rmv_rw_fn(fn_: Val, specs: Val, lcs: Val, names: Val, dk: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let sp = specs.get(nm);
    let f1 = if sp.is_none() {
        fn_
    } else {
        xa_air_m4b_rmv_rewrite_callee(fn_, sp, lcs.get(nm), names, dk)
    };
    let blks = xa_air_fn_blocks(f1);
    let nb = blks.len();
    let r = xa_air_m4b_rmv_rw_blks(blks, 0, nb, specs, xa_air_fn_valtbl(f1), 0, None, None);
    if (!al_truthy(&(tail(r)))) {
        f1
    } else {
        xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(f1, head(r)), dk)
    }
}

/// Apply in-place `_rmv` rewrites to all functions of `fns`.
// local
fn xa_air_m4b_rmv_rw_fns(fns: Val, specs: Val, lcs: Val, names: Val, dk: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_m4b_rmv_rw_fns(tail(fns), specs, lcs, names, dk, cons(xa_air_m4b_rmv_rw_fn(head(fns), specs, lcs, names, dk), acc))
    }
}

/// Strip `"closed-world"` from `attrs` so an excluded `_rmv` worker stays on legacy multi-return.
// local
fn xa_air_m4b_drop_cw_attr(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if ((head(attrs) == "closed-world") ||
        (symbolp(head(attrs)) && (symbol_to_string(head(attrs)) == "closed-world"))) {
        xa_air_m4b_drop_cw_attr(tail(attrs), acc)
    } else {
        xa_air_m4b_drop_cw_attr(tail(attrs), cons(head(attrs), acc))
    }
}

/// Strip `"closed-world"` from any function in `fns` not in `allow` so cross-chunk callers keep their legacy ABI.
// local
fn xa_air_m4b_rmv_keep_cw(fns: Val, allow: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        xa_air_m4b_rmv_keep_cw(tail(fns), allow, cons(
            if (al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "closed-world"))) &&
                    (!allow.contains_key(xa_air_fn_name(fn_)))) {
                xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    xa_air_fn_blocks(fn_),
                    xa_air_fn_valtbl(fn_),
                    xa_air_fn_valord(fn_),
                    xa_air_fn_blkidx(fn_),
                    xa_air_m4b_drop_cw_attr(xa_air_fn_attrs(fn_), None)
                )
            } else {
                fn_
            },
            acc
        ))
    }
}

/// Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod`.
/// When `allow` is non-nil (chunk-0 parallel `-O1`), only workers in `allow` keep `"closed-world"` so non-co-located
/// workers (such as `raw-f64-v2` helpers called from other chunks) keep their legacy ABI.
pub fn xa_air_m4b_o1_unbox_rmv_fns_allow(fns: Val, data_kinds: Val, allow: Val) -> Val {
    let fns0 = (if allow.is_none() { fns } else { xa_air_m4b_rmv_keep_cw(fns, allow, None) });
    if (!al_truthy(&(xa_air_m4b_rmv_any_p(fns0)))) {
        if allow.is_none() {
            xa_air_w13b_promote_mod(fns0, data_kinds)
        } else {
            fns0
        }
    } else {
        let cands = xa_air_m4b_rmv_collect_cands(fns0, HashMap::new());
        let fns1 = if (cands.len() == 0) {
            fns0
        } else {
            {
                let fm = xa_air_l_build_fn_map(fns0, HashMap::new());
                let sc = xa_air_w13b_scan_mod(fns0, fm, vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]);
                let cr = xa_air_m4b_rmv_scan_callers(fns0, cands, HashMap::new(), HashMap::new());
                let an = xa_air_m4b_rmv_analyze(map_keys(cands), cands, nth(0, sc), nth(3, sc), head(cr), nth(1, sc), tail(cr), data_kinds, HashMap::new(), HashMap::new());
                let lcs = head(an);
                let specs = xa_air_m4b_rmv_fix(map_keys(lcs), map_keys(nth(2, sc)), lcs, nth(2, sc), tail(an), al_wrap((lcs.len() + 4)));
                if (specs.len() == 0) {
                    fns0
                } else {
                    xa_air_m4b_rmv_rw_fns(fns0, specs, lcs, xa_air_m4b_id_map(map_keys(specs), HashMap::new()), data_kinds, None)
                }
            }
        };
        xa_air_w13b_promote_mod(fns1, data_kinds)
    }
}

/// Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod` (`raw-mv` + `(attr abi ...)`).
pub fn xa_air_m4b_o1_unbox_rmv_fns(fns: Val, data_kinds: Val) -> Val {
    xa_air_m4b_o1_unbox_rmv_fns_allow(fns, data_kinds, None)
}

/// Fast AST screen for `-O1` tiny trap-free leaf helpers (pre-gated by `xa-air-expr-weight-loop` so large functions exit
/// in <= 20 steps with zero full-AST walks): private `def-` (<= 6 args, <= 20 AST nodes) -> 0, exported (<= 4 args,
/// <= 12 AST nodes) -> -1.
// local
fn xa_air_m4b_o1_leaf_ast_loop(names: Val, funs: Val, utbl: Val, privs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let name = head(names);
        let priv_p = xa_sb_has_p(name, privs);
        let rec = xa_sb_get_val(name, funs);
        let body = nth(3, rec);
        let max_ar = (if al_truthy(&(priv_p)) { 6 } else { 4 });
        let max_nd = (if al_truthy(&(priv_p)) { 20 } else { 12 });
        let cost = if (numberp(nth(1, rec)) &&
                (nth(1, rec) <= max_ar) &&
                pairp(body) &&
                tail(body).is_none() &&
                (xa_air_expr_weight_loop(body, 0, al_wrap((max_nd + 1))) <= max_nd) &&
                (!(al_truthy(&(xa_uq_fn_has_uparam_p(name, utbl)))))) {
            xa_o2_inline_ast_loop(body, name, funs, 0, 0, 0)
        } else {
            None
        };
        xa_air_m4b_o1_leaf_ast_loop(tail(names), funs, utbl, privs, if (al_truthy(&(cost)) && (nth(1, cost) == 0) && (nth(2, cost) == 0) && (head(cost) <= max_nd)) {
            map_put(acc, name, (if al_truthy(&(priv_p)) { 0 } else { -1 }))
        } else {
            acc
        })
    }
}

/// Build the `-O1` tiny leaf inline plan without any whole-module call-count scan.
pub fn xa_air_m4b_o1_inline_plan(cmod: Val) -> Val {
    let names = xa_cmod_xcmfunord(cmod);
    let exports = xa_build_name_set(xa_cmod_xcmexports(cmod), None);
    let privs = xa_build_name_set(xa_air_m4b_inline_private(names, xa_cmod_xcmlocals(cmod), exports, None), None);
    if names.is_none() {
        HashMap::new()
    } else {
        xa_air_m4b_o1_leaf_ast_loop(names, xa_cmod_xcmfuns(cmod), xa_cmod_utbl(cmod), privs, HashMap::new())
    }
}

/// True when every instruction in `insts` is strictly trap-free (never traps at runtime, so `-O1` backtraces never drop
/// a frame): pure arithmetic/compare on proven params, `h.const`, `h.f64.box`/`unbox`, and compiler struct `l.load`.
// local
fn xa_air_m4b_o1_trapfree_insts_p(insts: Val, i: Val, n: Val, vt: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let ok = (if ((op == "h.const") ||
            (op == "h.f64.box") ||
            (op == "h.null?") ||
            (op == "h.truthy?") ||
            (op == "h.eq") ||
            (op == "h.fx.add") ||
            (op == "h.fx.sub") ||
            (op == "h.fx.mul") ||
            (op == "h.fx.and") ||
            (op == "h.fx.or") ||
            (op == "h.fx.xor") ||
            (op == "h.fx.shl") ||
            (op == "h.fx.shr") ||
            (op == "h.fx.lt") ||
            (op == "h.fx.le") ||
            (op == "h.fx.gt") ||
            (op == "h.fx.ge") ||
            (op == "h.fx.eq")) { true } else { (if ((op == "h.f64.unbox") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { {
            let v = xa_air_v_op_arg1(head(args));
            let ve = vt.get(v);
            let dop = (if ve.is_none() { "" } else { nth(5, ve) });
            if (dop == "h.f64.box") {
                true
            } else {
                if (dop == "call.rt") {
                    true
                } else {
                    xa_air_opt_h_facts_satisfy_p((if ve.is_none() { None } else { nth(2, ve) }), "f64")
                }
            }
        } } else { (if ((op == "l.load") &&
            (xa_list_len(args) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, args)) == "__xa_sv")) { true } else { (if ((op == "call.rt") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) { {
            let rtn = xa_air_v_op_arg1(head(args)).to_string();
            (
                (rtn == "rt_b_f64_add") ||
                (
                    (rtn == "rt_b_f64_sub") ||
                    (
                        (rtn == "rt_b_f64_mul") ||
                        (
                            (rtn == "rt_b_f64_div") ||
                            (
                                (rtn == "rt_b_f64_sqrt") ||
                                (
                                    (rtn == "rt_b_f64_floor") ||
                                    (
                                        (rtn == "rt_b_f64_ceil") ||
                                        (
                                            (rtn == "rt_b_f64_trunc") ||
                                            (
                                                (rtn == "rt_b_f64_lt") ||
                                                (
                                                    (rtn == "rt_b_f64_gt") ||
                                                    ((rtn == "rt_b_f64_eq") || ((rtn == "rt_b_null") || (rtn == "rt_b_eq")))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } } else { None }) }) }) });
        if al_truthy(&(ok)) {
            xa_air_m4b_o1_trapfree_insts_p(insts, al_wrap((i + 1)), n, vt)
        } else {
            None
        }
    }
}

/// True when all blocks of `fn` use only strictly trap-free ops and non-trapping terminators.
// local
fn xa_air_m4b_o1_leaf_blks_p(blocks: Val, b: Val, nb: Val, vt: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        if (((top == "ret") || (top == "jump") || (top == "br") || (top == "switch")) &&
            al_truthy(&(xa_air_m4b_o1_trapfree_insts_p(iv, 0, iv.len(), vt)))) {
            xa_air_m4b_o1_leaf_blks_p(blocks, al_wrap((b + 1)), nb, vt)
        } else {
            None
        }
    }
}

/// True when every parameter of a trap-free `-O1` leaf has a statically proven scalar/struct type (never trapping on entry).
// local
fn xa_air_m4b_o1_trapfree_params_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(head(ps))) {
        None
    } else if al_truthy(&({
        let nm = xa_air_v_param_name(head(ps));
        let ty = xa_air_v_param_type(head(ps)).to_string();
        let fs = xa_air_v_param_facts(head(ps));
        if (ty == "f64") {
            true
        } else {
            if (ty == "i64") {
                true
            } else {
                if (ty == "b1") {
                    true
                } else {
                    al_or(
                        xa_air_v_has_fact_p(fs, "fix"),
                        || al_or(
                            xa_air_opt_h_facts_satisfy_p(fs, "f64"),
                            || if (nm == "__xa_sv") {
                                al_or(
                                    xa_air_opt_h_facts_satisfy_p(fs, "vec"),
                                    || al_or(
                                        xa_air_opt_h_facts_satisfy_p(fs, "raw-f64-struct"),
                                        || xa_air_opt_h_facts_satisfy_p(fs, "raw-i64-struct")
                                    )
                                )
                            } else {
                                None
                            }
                        )
                    )
                }
            }
        }
    })) {
        xa_air_m4b_o1_trapfree_params_p(tail(ps))
    } else {
        None
    }
}

/// Filter normalized AIR-H inline candidates `cands` into `(all . micro)` for `-O1`: strictly trap-free single-return
/// leaves (`nb <= 2`, private `ni <= 10`, exported `ni <= 6`; `micro` holds size-neutral `ni <= 6` leaves).
pub fn xa_air_m4b_o1_leaf_cands(names: Val, cands: Val, plan: Val, all: Val, micro: Val) -> Val {
    if names.is_none() {
        cons(all, micro)
    } else {
        let nm = head(names);
        let fn_ = cands.get(nm);
        let pv = plan.get(nm);
        let priv_p = (numberp(pv) && (pv >= 0));
        let bs = xa_air_fn_blocks(fn_);
        let nb = bs.len();
        let ni = xa_air_opt_h_inline_count_insts_blks(bs, 0, nb, 0);
        let nrets = xa_list_len(xa_air_fn_rets(fn_));
        let ok = if (nrets == 1) {
            if (nb <= 2) {
                if (ni <= (if al_truthy(&(priv_p)) { 10 } else { 6 })) {
                    if al_truthy(&(xa_air_m4b_o1_trapfree_params_p(xa_air_fn_params(fn_)))) {
                        xa_air_m4b_o1_leaf_blks_p(bs, 0, nb, xa_air_fn_valtbl(fn_))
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
        let mic_p = (if al_truthy(&(ok)) { (ni <= 6) } else { None });
        xa_air_m4b_o1_leaf_cands(tail(names), cands, plan, (if al_truthy(&(ok)) { map_put(all, nm, fn_) } else { all }), (if al_truthy(&(mic_p)) { map_put(micro, nm, fn_) } else { micro }))
    }
}

/// Build a name -> t set from list `names`.
pub fn xa_air_m4b_name_set(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_m4b_name_set(tail(names), map_put(acc, head(names), true))
    }
}

/// Run `xa-air-m4b-f64-clean` with `kinds` on every function in `fns` whose identity changed during inlining.
pub fn xa_air_m4b_f64_clean_changed(orig: Val, cur: Val, kinds: Val, acc: Val) -> Val {
    if cur.is_none() {
        reverse(acc)
    } else {
        let o = head(orig);
        let c = head(cur);
        xa_air_m4b_f64_clean_changed(tail(orig), tail(cur), kinds, cons((if al_eq(o, c) { c } else { xa_air_m4b_f64_clean(c, kinds) }), acc))
    }
}

/// Keep only scanned `defs` in `plan` that are single-return, cap-free, and already pass `xa-air-m4b-o1-trapfree-params-p`
/// so untyped defs are never lowered unnecessarily on the parent thread.
pub fn xa_air_m4b_filter_defs(defs: Val, plan: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        xa_air_m4b_filter_defs(tail(defs), plan, if (plan.contains_key(nth(0, d)) &&
                (nth(2, d) == 1) &&
                al_truthy(&({
                    let c = nth(3, d);
                    (c.is_none() || (c == 0))
                })) &&
                al_truthy(&(xa_air_m4b_o1_trapfree_params_p(nth(1, d))))) {
            cons(d, acc)
        } else {
            acc
        })
    }
}

/// Collect `_rmv` / `_rmv6` worker names present in `defs` into map `acc`.
// local
fn xa_air_m4b_rmv_def_workers(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let nm = nth(0, head(defs));
        xa_air_m4b_rmv_def_workers(tail(defs), if (al_truthy(&(xa_air_w13b_ends_with_p(nm, "_rmv"))) ||
                al_truthy(&(xa_air_w13b_ends_with_p(nm, "_rmv6")))) {
            map_put(acc, nm, true)
        } else {
            acc
        })
    }
}

/// Map every `_rmv` worker and its dual-entry owner name (and lowercased spelling) to its worker name in `acc`.
// local
fn xa_air_m4b_rmv_owner_map(keys: Val, sigs: Val, rmv_w: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let w = xa_air_l_dual_target(xa_sb_get_val(k, sigs));
        if (stringp(w) && rmv_w.contains_key(w)) {
            xa_air_m4b_rmv_owner_map(tail(keys), sigs, rmv_w, map_put(map_put(map_put(map_put(acc, k, w), string_downcase(k), w), w, w), string_downcase(w), w))
        } else {
            xa_air_m4b_rmv_owner_map(tail(keys), sigs, rmv_w, acc)
        }
    }
}

/// Collect every worker name in `omap` referenced by any symbol in S-expression worklist `stk`.
// local
fn xa_air_m4b_sexp_hit_omap(stk: Val, omap: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let s = x.to_string();
            let w0 = omap.get(s);
            let w = (if w0.is_none() { omap.get(string_downcase(s)) } else { w0 });
            xa_air_m4b_sexp_hit_omap(rem, omap, (if w.is_none() { acc } else { map_put(acc, w, true) }))
        } else if pairp(x) {
            xa_air_m4b_sexp_hit_omap(cons(head(x), cons(tail(x), rem)), omap, acc)
        } else {
            xa_air_m4b_sexp_hit_omap(rem, omap, acc)
        }
    }
}

/// True when S-expression worklist `stk` contains any symbol present in `omap`.
// local
fn xa_air_m4b_sexp_any_omap_p(stk: Val, omap: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let s = x.to_string();
            if (omap.contains_key(s) || omap.contains_key(string_downcase(s))) {
                true
            } else {
                xa_air_m4b_sexp_any_omap_p(rem, omap)
            }
        } else if pairp(x) {
            xa_air_m4b_sexp_any_omap_p(cons(head(x), cons(tail(x), rem)), omap)
        } else {
            xa_air_m4b_sexp_any_omap_p(rem, omap)
        }
    }
}

/// Partition `defs` into `(rmv-defs . rest-defs)`: any def naming or mentioning an `_rmv` worker/owner joins `rmv-defs`.
// local
fn xa_air_m4b_split_rmv_defs(defs: Val, omap: Val, r_acc: Val, o_acc: Val) -> Val {
    if defs.is_none() {
        cons(reverse(r_acc), reverse(o_acc))
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let hit = if omap.contains_key(nm) {
            true
        } else {
            if omap.contains_key(string_downcase(nm)) {
                true
            } else {
                xa_air_m4b_sexp_any_omap_p(vec![nth(4, d)], omap)
            }
        };
        xa_air_m4b_split_rmv_defs(tail(defs), omap, (if al_truthy(&(hit)) { cons(d, r_acc) } else { r_acc }), (if al_truthy(&(hit)) { o_acc } else { cons(d, o_acc) }))
    }
}

/// Collect any `_rmv` worker names mentioned by `top-defs` into `acc` (excluded from chunk-0 `_rmv` promotion).
// local
fn xa_air_m4b_top_rmv_excl(top_defs: Val, omap: Val, acc: Val) -> Val {
    if top_defs.is_none() {
        acc
    } else {
        xa_air_m4b_top_rmv_excl(tail(top_defs), omap, xa_air_m4b_sexp_hit_omap(vec![nth(4, head(top_defs))], omap, acc))
    }
}

/// Collect `_rmv` / `_rmv6` worker names present in `omap` and not excluded by `rmv-excl` (safe to promote in chunk 0).
// local
fn xa_air_m4b_rmv_allow_set(keys: Val, omap: Val, rmv_excl: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let w = omap.get(head(keys));
        xa_air_m4b_rmv_allow_set(tail(keys), omap, rmv_excl, (if (stringp(w) && (!rmv_excl.contains_key(w))) { map_put(acc, w, true) } else { acc }))
    }
}

/// Prepare `-O1` parallel fused-chunk metadata on the parent: lower only tiny trap-free leaf defs (with `base-did = 0`)
/// and co-locate any `_rmv` workers with all of their referencing defs in chunk 0.
/// Returns `(list u-chunks has-rmv-chunk o1-leaves o1-micro leaf-data rmv-allow)`.
pub fn xa_air_m4b_o1_par_prep(cmod0: Val, fn_sigs: Val, defs: Val, top_defs: Val, top_fn: Val, pure_clo: Val, nchunks: Val) -> Val {
    let plan0 = xa_air_m4b_o1_inline_plan(cmod0);
    let plan = if (plan0.len() == 0) {
        plan0
    } else {
        xa_air_m4b_inline_plan_duals(map_keys(plan0), fn_sigs, plan0)
    };
    let ldefs = (if (plan.len() == 0) { None } else { xa_air_m4b_filter_defs(defs, plan, None) });
    let lres = if ldefs.is_none() {
        vec![HashMap::new(), HashMap::new(), None]
    } else {
        {
            let lr = xa_air_l_lower_defs_loop(
                ldefs,
                xa_air_l_st_set_opts(xa_air_l_mk_st(fn_sigs, HashMap::new(), None, 0), pure_clo, None, None, top_fn),
                None
            );
            if al_truthy(&(xa_air_err_p(lr))) {
                vec![HashMap::new(), HashMap::new(), None]
            } else {
                let lfns = head(tail(lr));
                let ldata = tail(tail(lr));
                let ldk = xa_air_opt_h_inline_build_data_kinds(ldata, HashMap::new());
                let c0 = xa_air_m4b_inline_air_candidates(lfns, plan, fn_sigs, ldk, xa_air_l_build_fn_map(lfns, HashMap::new()), HashMap::new());
                let cp = if (c0.len() == 0) {
                    cons(HashMap::new(), HashMap::new())
                } else {
                    xa_air_m4b_o1_leaf_cands(map_keys(c0), c0, plan, HashMap::new(), HashMap::new())
                };
                vec![head(cp), tail(cp), (if (head(cp).len() == 0) { None } else { ldata })]
            }
        }
    };
    let rmv_w = xa_air_m4b_rmv_def_workers(defs, HashMap::new());
    let omap = if (rmv_w.len() == 0) {
        HashMap::new()
    } else {
        xa_air_m4b_rmv_owner_map(map_keys(fn_sigs), fn_sigs, rmv_w, HashMap::new())
    };
    let rmv_excl = if (omap.len() == 0) {
        HashMap::new()
    } else {
        xa_air_m4b_top_rmv_excl(top_defs, omap, HashMap::new())
    };
    let rmv_allow = if (omap.len() == 0) {
        HashMap::new()
    } else {
        xa_air_m4b_rmv_allow_set(map_keys(omap), omap, rmv_excl, HashMap::new())
    };
    let sp = (if (rmv_allow.len() == 0) { None } else { xa_air_m4b_split_rmv_defs(defs, omap, None, None) });
    let use_rc = ((!sp.is_none()) && ((!head(sp).is_none()) && (xa_list_len(head(sp)) <= 128)));
    let chunks = if al_truthy(&(use_rc)) {
        {
            let rc = if tail(sp).is_none() {
                None
            } else {
                xa_air_lpt_partition(xa_air_weight_defs_loop(tail(sp), None), (if (nchunks > 1) { al_wrap((nchunks - 1)) } else { 1 }))
            };
            cons(head(sp), rc)
        }
    } else {
        xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), nchunks)
    };
    vec![chunks, use_rc, nth(0, lres), nth(1, lres), nth(2, lres), rmv_allow]
}

/// Run per-chunk `-O1` bounded trap-free tiny leaf inlining and (on chunk 0) closed-world `_rmv` unboxing in parallel.
pub fn xa_air_m4b_o1_chunk_opt(hfuncs: Val, o1_ctx: Val, data_kinds: Val) -> Val {
    let leaves = nth(0, o1_ctx);
    let micro = nth(1, o1_ctx);
    let rmv_p = nth(3, o1_ctx);
    let rmv_allow = nth(4, o1_ctx);
    let h1 = if (leaves.len() == 0) {
        hfuncs
    } else {
        {
            let room = al_wrap(al_div(al_wrap((15 * al_wrap((xa_air_m4b_fns_insts(hfuncs, 0) + 200)))), 1000));
            let p1 = xa_air_m4b_thin_pass(
                hfuncs,
                leaves,
                xa_air_m4b_name_set(map_keys(leaves), HashMap::new()),
                true,
                room,
                None,
                None
            );
            let p2 = if (micro.len() == 0) {
                p1
            } else {
                xa_air_m4b_thin_pass(
                    nth(0, p1),
                    micro,
                    xa_air_m4b_name_set(map_keys(micro), HashMap::new()),
                    None,
                    nth(1, p1),
                    nth(2, p1),
                    None
                )
            };
            if al_truthy(&(nth(2, p2))) {
                xa_air_m4b_f64_clean_changed(hfuncs, nth(0, p2), data_kinds, None)
            } else {
                hfuncs
            }
        }
    };
    if al_truthy(&(rmv_p)) {
        xa_air_m4b_o1_unbox_rmv_fns_allow(h1, data_kinds, rmv_allow)
    } else {
        h1
    }
}

/// True when `lbl` is an unseen `"rt_clo_*"` candidate string (zero `bclo-tbl` lookup inside parallel workers).
// local
fn xa_air_m4b_raw_bclo_p(lbl: Val, seen: Val) -> Val {
    if (lbl.len() >= 7) {
        if (al_at(lbl, 0) == 114) {
            if al_truthy(&(string_eq_at(lbl, 0, "rt_clo_"))) {
                (!(al_truthy(&(xa_sb_has_p(lbl, seen)))))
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

/// Iteratively collect unseen `"rt_clo_*"` candidate strings from S-expression worklist `xs`/`stk` without `bclo-tbl`.
// local
fn xa_air_m4b_scan_list_raw_bclos(xs: Val, stk: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        if stk.is_none() {
            cons(seen, acc)
        } else {
            xa_air_m4b_scan_list_raw_bclos(head(stk), tail(stk), seen, acc)
        }
    } else if pairp(xs) {
        let hd = head(xs);
        let tl = tail(xs);
        if pairp(hd) {
            let h1 = head(hd);
            let h2 = tail(hd);
            if (pairp(h2) && tail(h2).is_none() && symbolp(h1) && al_truthy(&(xa_air_rt_air_tag_sym_p(h1)))) {
                let v = head(h2);
                if stringp(v) {
                    if al_truthy(&(xa_air_m4b_raw_bclo_p(v, seen))) {
                        xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(v, true, seen), cons(v, acc))
                    } else {
                        xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
                    }
                } else if (numberp(v) || v.is_none() || f64p(v)) {
                    xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
                } else {
                    xa_air_m4b_scan_list_raw_bclos(h2, (if tl.is_none() { stk } else { cons(tl, stk) }), seen, acc)
                }
            } else {
                xa_air_m4b_scan_list_raw_bclos(hd, (if tl.is_none() { stk } else { cons(tl, stk) }), seen, acc)
            }
        } else if stringp(hd) {
            if al_truthy(&(xa_air_m4b_raw_bclo_p(hd, seen))) {
                xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(hd, true, seen), cons(hd, acc))
            } else {
                xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
            }
        } else if symbolp(hd) {
            if al_truthy(&(xa_air_rt_air_tag_sym_p(hd))) {
                xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
            } else {
                let s = symbol_to_string(hd);
                if al_truthy(&(xa_air_m4b_raw_bclo_p(s, seen))) {
                    xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(s, true, seen), cons(s, acc))
                } else {
                    xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
                }
            }
        } else if vecp(hd) {
            xa_air_m4b_scan_list_raw_bclos(xa_air_rt_push_vec_elems(hd, 0, hd.len(), None), (if tl.is_none() { stk } else { cons(tl, stk) }), seen, acc)
        } else {
            xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
        }
    } else if (stringp(xs) || symbolp(xs) || vecp(xs)) {
        xa_air_m4b_scan_list_raw_bclos(vec![xs], stk, seen, acc)
    } else {
        xa_air_m4b_scan_list_raw_bclos(None, stk, seen, acc)
    }
}

/// Collect unseen `"rt_clo_*"` candidates from block instructions `insts[i..n)` (including `h.clo.new` callees).
// local
fn xa_air_m4b_collect_insts_raw_bclos(insts: Val, i: Val, n: Val, seen: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(seen, acc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        let res1 = if ((op.len() == 9) && (op == "h.clo.new")) {
            {
                let lbl = xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(args));
                if (stringp(lbl) && al_truthy(&(xa_air_m4b_raw_bclo_p(lbl, seen)))) {
                    xa_air_m4b_scan_list_raw_bclos(args, None, xa_sb_put(lbl, true, seen), cons(lbl, acc))
                } else {
                    xa_air_m4b_scan_list_raw_bclos(args, None, seen, acc)
                }
            }
        } else {
            xa_air_m4b_scan_list_raw_bclos(args, None, seen, acc)
        };
        xa_air_m4b_collect_insts_raw_bclos(insts, al_wrap((i + 1)), n, head(res1), tail(res1))
    }
}

/// Collect unseen `"rt_clo_*"` candidates across all blocks and terminators `blks[b..nb)` without `bclo-tbl`.
// local
fn xa_air_m4b_collect_blks_raw_bclos(blks: Val, b: Val, nb: Val, seen: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(seen, acc)
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let insts = xa_air_blk_insts(blk);
        let r0 = xa_air_m4b_collect_insts_raw_bclos(insts, 0, xa_air_v_ninsts(insts), seen, acc);
        let tm = xa_air_blk_term(blk);
        let r1 = if tm.is_none() {
            r0
        } else {
            xa_air_m4b_scan_list_raw_bclos(xa_air_term_args(tm), None, head(r0), tail(r0))
        };
        xa_air_m4b_collect_blks_raw_bclos(blks, al_wrap((b + 1)), nb, head(r1), tail(r1))
    }
}

/// Dispatch S-expression bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-scan-sexp-bclos`.
pub fn xa_air_m4b_scan_sexp_bclos(stk: Val, tbl: Val, seen: Val, acc: Val) -> Val {
    if al_eq(tbl, sym("raw")) {
        xa_air_m4b_scan_list_raw_bclos(stk, None, seen, acc)
    } else {
        xa_air_rt_scan_sexp_bclos(stk, tbl, seen, acc)
    }
}

/// Dispatch AIR block bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-collect-blks-bclos`.
pub fn xa_air_m4b_collect_blks_bclos(blks: Val, nb: Val, tbl: Val, seen: Val, acc: Val) -> Val {
    if al_eq(tbl, sym("raw")) {
        xa_air_m4b_collect_blks_raw_bclos(blks, 0, nb, seen, acc)
    } else {
        xa_air_rt_collect_blks_bclos(blks, 0, nb, tbl, seen, acc)
    }
}

/// Filter worker raw `"rt_clo_*"` candidate list `xs` against parent `bclo-tbl` while preserving order.
pub fn xa_air_m4b_filter_bclos(xs: Val, tbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        xa_air_m4b_filter_bclos(tail(xs), tbl, (if al_truthy(&(xa_sb_has_p(x, tbl))) { cons(x, acc) } else { acc }))
    }
}

/// Strip trailing `"__pwf"` suffix from a PTW twin function name to match its base function's closed-world key.
pub fn xa_air_m4b_base_nm(nm: Val) -> Val {
    let n = nm.len();
    if ((n > 5) && al_truthy(&(string_eq_at(nm, al_wrap((n - 5)), "__pwf")))) {
        (&nm[0..al_wrap((n - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        nm
    }
}

/// True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for closed-world KD/`hrel` seeding.
pub fn xa_air_m4b_mod_local_ok_p(fn_: Val) -> Val {
    let a = xa_air_fn_attrs(fn_);
    if al_truthy(&(xa_air_v_has_attr_p(a, "mod-local"))) {
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(a, "entry"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(a, "ffi-export")))))
        )
    } else {
        None
    }
}

/// Capture minimal `(nm fn-params b0-params)` metadata for post-wave `hrel` hit validation when `fn` is eligible.
// local
fn xa_air_m4b_hrel_meta_push(fn_: Val, kd_ctx: Val, meta: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let bnm = xa_air_m4b_base_nm(nm);
    let blks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blks) { blks.len() } else { 0 });
    if ((nb > 0) &&
        al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) &&
        (kd_ctx.is_none() || ((!head(kd_ctx).contains_key(nm)) && (!head(kd_ctx).contains_key(bnm)))) &&
        (al_truthy(&(xa_air_m4b_mod_local_ok_p(fn_))) || (!(nm == bnm)))) {
        cons(vec![nm, xa_air_fn_params(fn_), xa_air_blk_params(blks[0])], meta)
    } else {
        meta
    }
}

/// Collect block-index successor list from terminator operands `args` (`blk-ref` and `sw-arm` targets).
// local
fn xa_air_m4b_term_succs(args: Val, blkidx: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        let tg = xa_air_v_op_tag(a);
        let bref = (if al_eq(tg, sym("blk-ref")) { a } else { (if al_eq(tg, sym("sw-arm")) { nth(2, a) } else { None }) });
        let tid = if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(bref))
        } else {
            None
        };
        xa_air_m4b_term_succs(tail(args), blkidx, (if numberp(tid) { cons(tid, acc) } else { acc }))
    }
}

/// True when any instruction in `insts[i..n)` is `h.case` or references a block (`blk-ref`) via an abnormal edge.
// local
fn xa_air_m4b_insts_abn_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "h.case") || (op == "h.catch.enter")) {
            true
        } else {
            xa_air_m4b_insts_abn_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Iterative 3-color DFS over `!i64-vec` `color` (0=white, 1=gray, 2=black) detecting any cycle reachable from block 0.
// local
// !unique: color: !i64-vec
fn xa_air_m4b_dfs_cycle(stk: Val, color: Vec<i64>, blocks: Vec<Val>, blkidx: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let top = head(stk);
        let u = head(top);
        let ss = tail(top);
        if ss.is_none() {
            xa_air_m4b_dfs_cycle(tail(stk), i64_vec_set(color, u, 2), blocks, blkidx)
        } else {
            let v = head(ss);
            let rem = tail(ss);
            let cv = al_vec_ref(color, v);
            if (cv == 1) {
                true
            } else if (cv == 2) {
                xa_air_m4b_dfs_cycle(cons(cons(u, rem), tail(stk)), color, blocks, blkidx)
            } else {
                let vblk = al_vec_ref(blocks, v);
                let viv = xa_air_blk_insts(vblk);
                if al_truthy(&(xa_air_m4b_insts_abn_p(viv, 0, viv.len()))) {
                    true
                } else {
                    let vtm = xa_air_blk_term(vblk);
                    let vss = (if vtm.is_none() { None } else { xa_air_m4b_term_succs(xa_air_term_args(vtm), blkidx, None) });
                    xa_air_m4b_dfs_cycle(cons(cons(v, vss), cons(cons(u, rem), tail(stk))), i64_vec_set(color, v, 1), blocks, blkidx)
                }
            }
        }
    }
}

/// True when `blocks` contains any reachable cycle or abnormal block-target op (`h.case`/`h.catch.enter`) from block 0.
/// Uses `xa-air-opt-licm-has-retreat-p` first so forward-ordered DAGs return `nil` with zero `!i64-vec` allocations.
pub fn xa_air_m4b_blks_has_cycle_p(blocks: Vec<Val>, blkidx: Val) -> Val {
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((nb <= 0) ||
        blkidx.is_none() ||
        (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx)))))) {
        None
    } else {
        let b0 = blocks[0];
        let iv0 = xa_air_blk_insts(b0);
        if al_truthy(&(xa_air_m4b_insts_abn_p(iv0, 0, iv0.len()))) {
            true
        } else {
            let tm0 = xa_air_blk_term(b0);
            let s0 = (if tm0.is_none() { None } else { xa_air_m4b_term_succs(xa_air_term_args(tm0), blkidx, None) });
            xa_air_m4b_dfs_cycle(vec![cons(0, s0)], i64_vec_set(vec![0; (nb) as usize], 0, 1), blocks, blkidx)
        }
    }
}

/// Scan instructions `insts[i..n)` setting feature bits: 4=l.sar, 8=l.ult, 16=l.loadx, 32=f64, 64=l.sdiv/udiv, 128=l.load, 256=or/xor/trunc.
// local
fn xa_air_m4b_l_op_mask_insts(insts: Vec<Val>, i: i64, n: i64, m: i64) -> i64 {
    if ((i >= n) || ((m & 508) == 508)) {
        m
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        let bit = (if (op == "l.sar") { 4 } else { (if (op == "l.ult") { 8 } else { (if (op == "l.loadx") { 16 } else { (if (op == "l.load") { 128 } else { (if ((op == "l.or") || (op == "l.xor") || (op == "l.trunc")) { 256 } else { (if ((op == "l.sdiv") || (op == "l.udiv")) { 64 } else { (if ((op == "l.fcmp") ||
            (op == "l.fmin") ||
            (op == "l.fmax") ||
            (op == "l.fsub") ||
            (op == "l.fneg") ||
            (op == "l.fabs") ||
            (op == "l.fadd") ||
            (op == "l.fmul") ||
            (op == "l.fdiv") ||
            (op == "l.fsqrt") ||
            (op == "l.ffloor") ||
            (op == "l.fceil") ||
            (op == "l.ftrunc") ||
            (op == "h.f64.box") ||
            (op == "h.f64.unbox")) { 32 } else { 0 }) }) }) }) }) }) });
        xa_air_m4b_l_op_mask_insts(insts, al_wrap((i + 1)), n, (m | bit))
    }
}

/// Single-pass O(insts) feature bitmask across `blocks[b..nb)` (bit 1=cold/pwf-cold, 2=loop-header, 4..256=opcodes).
// local
fn xa_air_m4b_l_scan_mask_loop(blocks: Vec<Val>, b: i64, nb: i64, m: i64) -> i64 {
    if ((b >= nb) || (m == 511)) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let ba = xa_air_blk_attrs(blk);
        let m1 = if (al_truthy(&(xa_air_v_has_attr_p(ba, "cold"))) ||
                al_truthy(&(xa_air_v_has_attr_p(ba, "pwf-cold")))) {
            (m | 1)
        } else {
            m
        };
        let m2 = (if al_truthy(&(xa_air_v_has_attr_p(ba, "loop-header"))) { (m1 | 2) } else { m1 });
        let iv = xa_air_blk_insts(blk);
        xa_air_m4b_l_scan_mask_loop(blocks, al_wrap((b + 1)), nb, xa_air_m4b_l_op_mask_insts(iv, 0, iv.len(), m2))
    }
}

/// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-pre`: skips provably no-op loop/f64/bswap/str-bypass/O2 passes.
pub fn xa_air_m4b_opt_l_fn_pre(fn0: Val) -> Val {
    let f00 = xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(fn0));
    let b00 = xa_air_fn_blocks(f00);
    let nb0 = (if vecp(b00) { b00.len() } else { 0 });
    let loop_p = xa_air_opt_loop_enabled_p(f00);
    let pm = if (nb0 >= (if al_truthy(&(loop_p)) { 12 } else { 32 })) {
        xa_air_m4b_l_scan_mask_loop(b00, 0, nb0, 0)
    } else {
        511
    };
    if (!al_truthy(&(loop_p))) {
        let fa1 = (if ((pm & 260) == 0) { f00 } else { xa_air_opt_l_bswap_fn(f00) });
        let fa2 = xa_air_opt_l_unswitch_fn(fa1);
        let f0a = (if (al_eq(fa2, f00) && ((pm & 32) == 0)) { fa2 } else { xa_air_opt_l_fminmax_fn(fa2) });
        let cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(f0a), xa_air_fn_blkidx(f0a));
        let f1 = (if al_truthy(&(cyc)) { xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0a)) } else { f0a });
        let caps1 = xa_air_fn_caps(f1);
        let f2 = if ((!(al_eq(f1, f0a))) &&
                numberp(caps1) &&
                (!((caps1 & 512) == 0)) &&
                (!(xa_air_fn_blocks(f1).len() == xa_air_fn_blocks(f0a).len()))) {
            xa_air_opt_l_fn_core(f1)
        } else {
            f1
        };
        let f2a = if al_truthy(&(cyc)) {
            xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_unroll_scan_fn(f2))
        } else {
            f2
        };
        xa_air_opt_l_cse_imm64_fn(f2a)
    } else {
        let fa1 = (if ((pm & 260) == 0) { f00 } else { xa_air_opt_l_bswap_fn(f00) });
        let fa2 = xa_air_opt_licm_sink_fn(fa1);
        let fa3 = xa_air_opt_l_unswitch_fn(fa2);
        let fa4 = if (al_eq(fa3, f00) && (((pm & 8) == 0) || ((pm & 128) == 0))) {
            fa3
        } else {
            xa_air_opt_l_str_bypass_fn(fa3)
        };
        let fa5 = (if (al_eq(fa4, f00) && ((pm & 32) == 0)) { fa4 } else { xa_air_opt_l_fminmax_fn(fa4) });
        let f0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(fa5));
        let cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(f0), xa_air_fn_blkidx(f0));
        let f1 = (if al_truthy(&(cyc)) { xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0)) } else { f0 });
        let caps1 = xa_air_fn_caps(f1);
        let f2 = if ((!(al_eq(f1, f0))) &&
                numberp(caps1) &&
                (!((caps1 & 512) == 0)) &&
                (!(xa_air_fn_blocks(f1).len() == xa_air_fn_blocks(f0).len()))) {
            xa_air_opt_l_fn_core(f1)
        } else {
            f1
        };
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(f2), "opt-size"))) {
            xa_air_opt_l_o2_post_pre(
                xa_air_opt_l_cse_imm64_fn(
                    if al_truthy(&(cyc)) {
                        xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_o2_pre(f2))
                    } else {
                        xa_air_opt_l_o2_pre(f2)
                    }
                )
            )
        } else if al_truthy(&(cyc)) {
            xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(f2)))))))
        } else {
            let f2p = (if (al_eq(f2, f00) && ((pm & 40) == 0)) { f2 } else { xa_air_opt_l_o2_pre(f2) });
            let f2b = (if (al_eq(f2p, f00) && ((pm & 8) == 0)) { f2p } else { xa_air_opt_bw_fn(f2p) });
            xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(f2b))
        }
    }
}

/// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-post-ro`: skips provably no-op DAG `uiv2` rollback loops
/// (`c-base == 0`), `-O1`-only skips, and idempotent `r1-sar3` / `r1-sink-br` re-runs.
pub fn xa_air_m4b_opt_l_fn_post_ro(fn_: Val, ro_fns: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let bnm = xa_air_m4b_base_nm(nm);
    if (!(nm == bnm)) {
        xa_air_opt_l_fn_post_ro(fn_, ro_fns)
    } else {
        let loop_p = xa_air_opt_loop_enabled_p(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = (if vecp(blks) { blks.len() } else { 0 });
        let probe_p = (if (nb >= 4) { xa_air_pwf_any_probe_p(blks, 0, nb) } else { None });
        let cyc = if (al_truthy(&(loop_p)) && (!al_truthy(&(probe_p)))) {
            xa_air_m4b_blks_has_cycle_p(blks, xa_air_fn_blkidx(fn_))
        } else {
            true
        };
        let q0 = (if al_truthy(&(probe_p)) { xa_air_opt_pwf_fn_ro(fn_, ro_fns) } else { fn_ });
        let q1a = (if (!al_truthy(&(loop_p))) { q0 } else { (if (al_truthy(&(probe_p)) || al_truthy(&(cyc))) { xa_air_opt_l_shl_factor_fn(q0) } else { {
            let fb0 = xa_air_opt_l_shl_factor_core(q0);
            let fb1 = xa_air_opt_l_cold_sink_fn(fb0);
            if (al_eq(fb0, q0) && al_eq(fb1, fb0)) {
                fb1
            } else {
                xa_air_opt_l_shl_factor_core(fb1)
            }
        } }) });
        let q1 = if ((!al_truthy(&(loop_p))) || al_eq(q1a, q0)) {
            q1a
        } else {
            xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(q1a)))
        };
        if (!al_truthy(&(loop_p))) {
            let q5 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(q1));
            if xa_air_wproof_calls_of(q5).is_none() {
                q5
            } else {
                xa_air_wproof_l_check(q5)
            }
        } else {
            let q6 = xa_air_opt_r1_dedup_phi_fn(xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(q1))));
            let qblks = xa_air_fn_blocks(q6);
            let qnb = qblks.len();
            let qm = (if (qnb >= 16) { xa_air_m4b_l_scan_mask_loop(qblks, 0, qnb, 0) } else { 511 });
            let q7 = xa_air_opt_r1_sar3_fn(q6);
            let s3f1 = al_eq(q7, q6);
            let q8 = (if ((qm & 2) == 0) { q7 } else { xa_air_opt_r1_unbox_lh_fn(q7) });
            let q9 = if (al_eq(q8, q7) && (((qm & 4) == 0) || ((qm & 8) == 0))) {
                q8
            } else {
                xa_air_opt_r1_ult_add_fn(q8)
            };
            let skip10 = (if al_truthy(&(s3f1)) { (al_eq(q8, q7) && al_eq(q9, q8)) } else { None });
            let q10 = (if al_truthy(&(skip10)) { q9 } else { xa_air_opt_r1_sar3_fn(q9) });
            let s3f2 = (if al_truthy(&(skip10)) { true } else { al_eq(q10, q9) });
            let q11 = (if (al_eq(q10, q6) && ((qm & 8) == 0)) { q10 } else { xa_air_opt_r1_bce_win_fn(q10) });
            let q12 = (if (al_eq(q11, q6) && ((qm & 4) == 0)) { q11 } else { xa_air_opt_r1_untag_use_fn(q11) });
            let q13 = if (al_truthy(&(s3f2)) && al_eq(q11, q10) && al_eq(q12, q11)) {
                q12
            } else {
                xa_air_opt_r1_sar3_fn(q12)
            };
            let q14 = xa_air_opt_r2_post_dom_fn(q13);
            let q15 = xa_air_opt_r1_sink_br_fn(q14);
            let q16 = (if (al_eq(q15, q6) && ((qm & 16) == 0)) { q15 } else { xa_air_opt_r1_load2_win_fn(q15) });
            let q17 = (if (al_eq(q15, q14) && al_eq(q16, q15)) { q16 } else { xa_air_opt_r1_sink_br_fn(q16) });
            let q18 = xa_air_opt_r1_sink_cold_fn(q17);
            if xa_air_wproof_calls_of(q18).is_none() {
                q18
            } else {
                xa_air_wproof_l_check(q18)
            }
        }
    }
}

/// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn`.
pub fn xa_air_m4b_opt_l_fn(fn0: Val) -> Val {
    xa_air_m4b_opt_l_fn_post_ro(xa_air_m4b_opt_l_fn_pre(fn0), None)
}

