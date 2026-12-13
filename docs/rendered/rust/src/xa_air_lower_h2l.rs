// [Alien pure view (rust) | 235 fns, 0 structs | 0 effectful]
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

/// State vector: 6-slot hot (vec vid insts-rev fblks-rev bid blk-hdr cold) + 15-slot cold
/// Hot slots:
///  0: next-vid       1: cur-binsts-rev  2: fblks-rev       3: next-bid
///  4: blk-hdr (nil or (vec bname bparams battrs))           5: cold (15 slots)
/// Cold slots:
///  0: used-vals      1: used-blks       2: subst           3: cur-src
///  4: kind-map       5: data-kind-map   6: f64-unbox-map   7: elide-box-set
///  8: trap-type (nil or (cons bid src))
///  9: vector shape facts (nil or 9-slot vec, see xa-air-h2l-vs-*)
/// 10: block-local `h.f64.unbox` results (used only in their defining block; renamed instead of copied)
/// 11: structurally tag-0 fixnum values (xa-air-h2l-note-fxw)
/// 12: u64-unbox-map (boxed `val` -> raw unboxed `i64` SSA vreg)
/// 13: elide-u64-set (u64-producing destinations whose `val` boxing is elided)
/// 14: o2-p (non-nil for `-O2` non-compact functions enabling heavy inline HAMT lowerings)
pub fn xa_air_h2l_mk_st(used_vals: Val, used_blks: Val, subst: Val) -> Val {
    vec![
        0,
        None,
        None,
        0,
        None,
        vec![
            used_vals,
            used_blks,
            subst,
            None,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            None,
            None,
            None,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            None
        ]
    ]
}

/// Read the next SSA value counter for fresh `l_*` AIR-L virtual registers.
pub fn xa_air_h2l_st_vid(st: Val) -> Val {
    st[0]
}

/// Read the reversed instruction list accumulated in the currently open AIR-L block.
pub fn xa_air_h2l_st_insts(st: Val) -> Val {
    st[1]
}

/// Read the reversed list of finalized raw AIR-L basic blocks for the current function.
pub fn xa_air_h2l_st_fblks(st: Val) -> Val {
    st[2]
}

/// Read the next basic-block counter for fresh `lb_*` AIR-L block labels.
pub fn xa_air_h2l_st_bid(st: Val) -> Val {
    st[3]
}

/// Read the set of pre-existing SSA value names in the function that fresh `l_*` names must skip.
pub fn xa_air_h2l_st_uvals(st: Val) -> Val {
    st[5][0]
}

/// Read the set of pre-existing basic-block labels in the function that fresh `lb_*` names must skip.
pub fn xa_air_h2l_st_ublks(st: Val) -> Val {
    st[5][1]
}

/// Read the variable substitution map collapsing eliminated `h.refine`/`h.check` results to their source
/// SSA values.
pub fn xa_air_h2l_st_subst(st: Val) -> Val {
    st[5][2]
}

/// Read the source-location metadata attached to the AIR-H instruction currently being lowered.
pub fn xa_air_h2l_st_src(st: Val) -> Val {
    st[5][3]
}

/// Read the SSA value-to-kind map used to elide redundant tag checks during H->L lowering.
pub fn xa_air_h2l_st_kmap(st: Val) -> Val {
    st[5][4]
}

/// Read the module data-label-to-kind map used to infer constant kinds from `imm-data` operands.
pub fn xa_air_h2l_st_dkmap(st: Val) -> Val {
    st[5][5]
}

/// Read the per-block map from boxed `val` f64 destinations to their live unboxed `f64` SSA counterparts.
pub fn xa_air_h2l_st_f64map(st: Val) -> Val {
    st[5][6]
}

/// Read the set of f64-producing SSA destinations whose heap box allocation can be elided safely.
pub fn xa_air_h2l_st_elidebox(st: Val) -> Val {
    st[5][7]
}

/// Read the shared per-function trap-block alist `(kind bid . src)`, or `'no-share` inside arena/catch regions.
pub fn xa_air_h2l_st_traptype(st: Val) -> Val {
    st[5][8]
}

/// Rebuild the hot 6-slot H->L state vector with a replacement cold state vector.
pub fn xa_air_h2l_st_with_cold(st: Val, ncold: Val) -> Val {
    vec![st[0], st[1], st[2], st[3], st[4], ncold]
}

/// Advance the hot `l_*` SSA value counter in the H->L state.
pub fn xa_air_h2l_st_set_vid(st: Val, vid: Val) -> Val {
    vec![vid, st[1], st[2], st[3], st[4], st[5]]
}

/// Atomically advance the `l_*` SSA value counter and prepend an emitted AIR-L instruction.
pub fn xa_air_h2l_st_set_vid_inst(st: Val, vid: Val, ins: Val) -> Val {
    vec![vid, cons(ins, st[1]), st[2], st[3], st[4], st[5]]
}

/// Prepend a lowered AIR-L instruction onto the currently open block's reversed instruction list.
pub fn xa_air_h2l_st_push_inst(st: Val, ins: Val) -> Val {
    vec_set(st, 1, cons(ins, st[1]))
}

/// Update the next `lb_*` basic-block ID counter in the hot H->L state.
pub fn xa_air_h2l_st_set_bid(st: Val, bid: Val) -> Val {
    vec![st[0], st[1], st[2], bid, st[4], st[5]]
}

/// Replace the currently open AIR-L block header and instruction list.
pub fn xa_air_h2l_st_set_blk(st: Val, bname: Val, bparams: Val, binsts: Val, battrs: Val) -> Val {
    let hdr = if (bname.is_none() && bparams.is_none() && battrs.is_none()) {
        None
    } else {
        vec![bname, bparams, battrs]
    };
    vec![st[0], binsts, st[2], st[3], hdr, st[5]]
}

/// Append a closed raw AIR-L block to the finished list and clear the open block header and instructions.
pub fn xa_air_h2l_st_add_fblk(st: Val, fblk: Val) -> Val {
    vec![st[0], None, cons(fblk, st[2]), st[3], None, st[5]]
}

/// Set the current source-location tag propagated to all AIR-L instructions emitted for the active H instruction.
pub fn xa_air_h2l_st_set_src(st: Val, src: Val) -> Val {
    let c = st[5];
    if al_eq(c[3], src) {
        st
    } else {
        xa_air_h2l_st_with_cold(st, vec_set(c, 3, src))
    }
}

/// Install the precomputed SSA `kind-map` and module `data-kind-map` into the H->L state.
pub fn xa_air_h2l_st_set_kinds(st: Val, kind_map: Val, data_map: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec![
        c[0],
        c[1],
        c[2],
        c[3],
        kind_map,
        data_map,
        c[6],
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14]
    ])
}

/// Read the function-wide boxed-to-unboxed `u64` raw `i64` tracking map.
pub fn xa_air_h2l_st_u64map(st: Val) -> Val {
    st[5][12]
}

/// Replace the boxed-to-unboxed `u64` raw `i64` tracking map.
pub fn xa_air_h2l_st_set_u64map(st: Val, u64map: Val) -> Val {
    let c = st[5];
    if al_eq(c[12], u64map) {
        st
    } else {
        xa_air_h2l_st_with_cold(st, vec_set(c, 12, u64map))
    }
}

/// Read the precomputed set of u64 destinations whose `val` boxing can be elided.
pub fn xa_air_h2l_st_elideu64(st: Val) -> Val {
    st[5][13]
}

/// Install the precomputed set of u64 destinations whose `val` boxing can be elided.
pub fn xa_air_h2l_st_set_elideu64(st: Val, m: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec_set(c, 13, m))
}

/// Read whether heavy `-O2` inline H->L lowerings (e.g. fixnum/short-string HAMT map-get) are enabled.
pub fn xa_air_h2l_st_o2_p(st: Val) -> Val {
    st[5][14]
}

/// Enable or disable heavy `-O2` inline H->L lowerings for the current function.
pub fn xa_air_h2l_st_set_o2(st: Val, o2_p: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec_set(c, 14, o2_p))
}

/// Replace the function-wide boxed-to-unboxed `f64` tracking map (entries valid wherever `def-blk[dst]` dominates under SSA).
pub fn xa_air_h2l_st_set_f64map(st: Val, f64map: Val) -> Val {
    let c = st[5];
    if al_eq(c[6], f64map) {
        st
    } else {
        xa_air_h2l_st_with_cold(st, vec_set(c, 6, f64map))
    }
}

/// Install the precomputed set of f64 destinations whose heap boxing can be elided.
pub fn xa_air_h2l_st_set_elidebox(st: Val, elidebox: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec_set(c, 7, elidebox))
}

/// Update the shared trap-block registry (or set `'no-share` for functions containing regions).
pub fn xa_air_h2l_st_set_traptype(st: Val, tt: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec_set(c, 8, tt))
}

/// Read the set of block-local `h.f64.unbox` results.
pub fn xa_air_h2l_st_localf(st: Val) -> Val {
    st[5][10]
}

/// Install the set of block-local `h.f64.unbox` results.
pub fn xa_air_h2l_st_set_localf(st: Val, m: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec_set(c, 10, m))
}

/// Replace the substitution map (block-local renames are added and dropped around one block).
pub fn xa_air_h2l_st_set_subst(st: Val, subst: Val) -> Val {
    let c = st[5];
    if al_eq(c[2], subst) {
        st
    } else {
        xa_air_h2l_st_with_cold(st, vec_set(c, 2, subst))
    }
}

/// Read the per-function vector shape facts (`xa-air-h2l-vs-analyze`), or nil when disabled.
pub fn xa_air_h2l_st_vs(st: Val) -> Val {
    st[5][9]
}

/// Replace the vector shape facts.
pub fn xa_air_h2l_st_set_vs(st: Val, vs: Val) -> Val {
    let c = st[5];
    xa_air_h2l_st_with_cold(st, vec_set(c, 9, vs))
}

/// Read the set of values whose lowering made them fixnums by construction (xa-air-h2l-note-fxw).
pub fn xa_air_h2l_st_fxw(st: Val) -> Val {
    st[5][11]
}

/// True when instruction `ins` defines `w` with its low 3 bits zero by construction: a left shift by 3 or more, or an
/// `l.and` or `l.mul` with an immediate multiple of 8. alien-ir-verify proves the same results fixnums (GC-root rule
/// R1) from the machine code alone, without the compiler's facts.
pub fn xa_air_h2l_tag0_def_p(ins: Val, w: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if pairp(ds) {
        if tail(ds).is_none() {
            if (xa_air_v_dst_name(head(ds)) == w) {
                if (xa_air_v_dst_type(head(ds)).to_string() == "i64") {
                    if pairp(args) {
                        if pairp(tail(args)) {
                            {
                                let a0 = head(args);
                                let a1 = nth(1, args);
                                if (op == "l.shl") {
                                    if al_eq(xa_air_v_op_tag(a1), sym("imm-i")) {
                                        if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a1)))) {
                                            ((xa_air_v_op_arg1(a1) & 63) >= 3)
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else if ((op == "l.and") || (op == "l.mul")) {
                                    (
                                        (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(a1), 8) == 0)) ||
                                        (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(a0), 8) == 0))
                                    )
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
}

/// Before `dname` is defined by `(l.fix.word w)`, record it as a fixnum by construction when the instruction emitted
/// just before defines `w` that way (xa-air-h2l-tag0-def-p), as the inline word, byte and shift lowerings do; returns
/// the state. A product keeps such a value as its tagged factor (xa-air-h2l-mul-untag-b-p).
pub fn xa_air_h2l_note_fxw(dname: Val, op: Val, args: Val, st: Val) -> Val {
    if ((op == "l.fix.word") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        pairp(xa_air_h2l_st_insts(st)) &&
        al_truthy(&(xa_air_h2l_tag0_def_p(head(xa_air_h2l_st_insts(st)), xa_air_v_op_arg1(head(args)))))) {
        let c = st[5];
        xa_air_h2l_st_with_cold(st, vec_set(c, 11, map_put(c[11], dname, true)))
    } else {
        st
    }
}

/// True when operand `opnd` of a fixnum product carries a tag witness alien-ir-verify sees in the machine code: this
/// lowering tag-checks it (`fix` nil: not statically proven) or it is a fixnum by construction (xa-air-h2l-note-fxw).
pub fn xa_air_h2l_mul_witness_p(opnd: Val, fix: Val, st: Val) -> Val {
    (
        (!al_truthy(&(fix))) ||
        (
            al_eq(xa_air_v_op_tag(opnd), sym("var")) &&
            xa_air_h2l_st_fxw(st).contains_key(xa_air_v_op_arg1(opnd))
        )
    )
}

/// True when a product of two variable fixnums untags its second operand instead of its first. `(w >> 3) * v` is
/// tag-correct only when `v` is a fixnum, so the tagged factor must be the operand with a visible witness whenever
/// only one has one. Untagging a fixnum by construction (`x << 3`) lets strength reduction fold `(x << 3) >> 3` to
/// the raw `x`, leaving a raw times a fact-trusted factor that alien-ir-verify cannot prove a fixnum (R1) when the
/// product is live across a GC call, such as the cold call of an inline `bytes-u64-at`.
pub fn xa_air_h2l_mul_untag_b_p(a_op: Val, b_op: Val, a_fix: Val, b_fix: Val, st: Val) -> Val {
    if (!(al_truthy(&(xa_air_h2l_mul_witness_p(b_op, b_fix, st))))) {
        xa_air_h2l_mul_witness_p(a_op, a_fix, st)
    } else {
        None
    }
}

/// Defining instruction of SSA var `vn` in `fn` (its first destination is `vn`), or nil for a block parameter.
pub fn xa_air_l_r1w_def(vn: Val, fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let ve = xa_air_v_val_entry(vn, xa_air_fn_valtbl(fn_));
    let b = (if ve.is_none() { -1 } else { nth(3, ve) });
    let i = (if ve.is_none() { -1 } else { nth(4, ve) });
    if ((!numberp(b)) || (!numberp(i)) || (b < 0) || (i < 0) || (b >= xa_air_v_nblks(blocks))) {
        None
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
        let d = (if (i < xa_air_v_ninsts(insts)) { xa_air_v_inst_at(insts, i) } else { None });
        let ds = (if d.is_none() { None } else { xa_air_inst_dsts(d) });
        if (pairp(ds) && (xa_air_v_dst_name(head(ds)) == vn)) {
            d
        } else {
            None
        }
    }
}

/// True when `ins` may reach a safepoint or a call: a call, an allocation, a barrier store (`l.store.wb`, whose
/// remembered-set slow path is a call) or any AIR-H op.
pub fn xa_air_l_r1w_call_ins_p(ins: Val) -> Val {
    let o = xa_air_inst_op(ins).to_string();
    al_or(
        xa_air_v_any_call_op_p(o),
        || al_or(
            string_eq_at(o, 0, "l.alloc"),
            || (if (o == "l.store.wb") { true } else { string_eq_at(o, 0, "h.") })
        )
    )
}

/// True when an instruction of `insts[i..n)` satisfies xa-air-l-r1w-call-ins-p.
pub fn xa_air_l_r1w_calls_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_l_r1w_call_ins_p(al_vec_ref(insts, i)))) {
        true
    } else {
        xa_air_l_r1w_calls_p(insts, al_wrap((i + 1)), n)
    }
}

/// Block names a terminator's operands `args` target (`blk-ref` operands and the targets of `sw-arm` operands).
pub fn xa_air_l_r1w_targets(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) {
        xa_air_l_r1w_targets(tail(args), cons(xa_air_v_op_arg1(head(args)), acc))
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("sw-arm")) {
        xa_air_l_r1w_targets(tail(args), cons(xa_air_v_op_arg1(nth(2, head(args))), acc))
    } else {
        xa_air_l_r1w_targets(tail(args), acc)
    }
}

/// xa-air-l-r1w-preds entries for edges from block `b` to the names `ts` using in-place `!map`.
// !unique: m: !map, -> !map
pub fn xa_air_l_r1w_preds_add(ts: Val, b: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ts.is_none() {
        m
    } else {
        let e = m.get(head(ts));
        xa_air_l_r1w_preds_add(tail(ts), b, map_put(m, head(ts), (if e.is_none() { cons(1, b) } else { cons(al_wrap((head(e) + 1)), b) })))
    }
}

/// Names of the handler blocks `h.catch.enter` instructions of `insts[i..n)` name (implicit unwind edges).
pub fn xa_air_l_r1w_catch_targets(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_l_r1w_catch_targets(insts, al_wrap((i + 1)), n, if (xa_air_inst_op(ins).to_string() == "h.catch.enter") {
            xa_air_l_r1w_targets(xa_air_inst_args(ins), acc)
        } else {
            acc
        })
    }
}

/// Map from block name to `(edge-count . last-predecessor-index)` over `blocks[b..nb)`: terminator edges, the implicit
/// edges of `h.catch.enter` handlers, and (seeded by xa-air-l-r1w-fn) the function entry into block 0.
// !unique: m: !map, -> !map
pub fn xa_air_l_r1w_preds(blocks: Val, b: Val, nb: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let insts = xa_air_blk_insts(blk);
        let ts = (if (!tm.is_none()) { xa_air_l_r1w_targets(xa_air_term_args(tm), None) } else { None });
        xa_air_l_r1w_preds(blocks, al_wrap((b + 1)), nb, xa_air_l_r1w_preds_add(xa_air_l_r1w_catch_targets(insts, 0, insts.len(), ts), b, m))
    }
}

/// True when SSA var `vn` is defined before position `j` of block `b` with no instruction that may call in between
/// (xa-air-l-r1w-call-ins-p): in `b` itself, or in one of up to `k` unique predecessors reached through call-free blocks.
pub fn xa_air_l_r1w_local_p(vn: Val, b: Val, j: Val, fn_: Val, preds: Val, k: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let ve = xa_air_v_val_entry(vn, xa_air_fn_valtbl(fn_));
    let db = (if ve.is_none() { -1 } else { nth(3, ve) });
    let di = (if ve.is_none() { -1 } else { nth(4, ve) });
    let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    let here = (numberp(db) && (db == b));
    if (!numberp(di)) {
        None
    } else if al_truthy(&(xa_air_l_r1w_calls_p(insts, (if al_truthy(&(here)) { al_wrap((di + 1)) } else { 0 }), j))) {
        None
    } else if al_truthy(&(here)) {
        (di < j)
    } else if (k <= 0) {
        None
    } else {
        let e = preds.get(xa_air_blk_name(al_vec_ref(blocks, b)));
        if (!e.is_none()) {
            if (head(e) == 1) {
                if (tail(e) >= 0) {
                    xa_air_l_r1w_local_p(vn, tail(e), (xa_air_blk_insts(al_vec_ref(blocks, tail(e)))).len(), fn_, preds, al_wrap((k - 1)))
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

/// True when product factor `op` of the multiply at `insts[j]` of block `b` is a fixnum word alien-ir-verify proves
/// whatever the register allocation: a constant multiple of 8, or an i64 left shift by 3 or more or `l.and` / `l.mul`
/// by a multiple of 8 defined with no call before the multiply (xa-air-l-r1w-local-p; the proof then survives every
/// move, spill and reload).
pub fn xa_air_l_r1w_built_p(op: Val, b: Val, j: Val, fn_: Val, preds: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-i")) {
        let n = xa_air_v_op_arg1(op);
        (numberp(n) && ((!f64p(n)) && (al_mod(n, 8) == 0)))
    } else if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let d = xa_air_l_r1w_def(xa_air_v_op_arg1(op), fn_);
        if (!d.is_none()) {
            if al_truthy(&(xa_air_h2l_tag0_def_p(d, xa_air_v_op_arg1(op)))) {
                xa_air_l_r1w_local_p(xa_air_v_op_arg1(op), b, j, fn_, preds, 4)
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

/// True when `insts[j]` (an `l.mul`) is followed by an `l.mulh` / `l.umulh` of the same operands, which the x86-64
/// backend fuses into a one-operand multiply that carries no fixnum proof.
pub fn xa_air_l_r1w_mulh_next_p(insts: Val, j: Val) -> Val {
    if (al_wrap((j + 1)) < insts.len()) {
        {
            let nx = al_vec_ref(insts, al_wrap((j + 1)));
            if al_truthy(&(xa_air_l_r1w_eq2(xa_air_inst_op(nx).to_string(), "l.mulh", "l.umulh"))) {
                (xa_air_inst_args(nx) == xa_air_inst_args(al_vec_ref(insts, j)))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// True when string `s` equals `a` or `b`.
pub fn xa_air_l_r1w_eq2(s: Val, a: Val, b: Val) -> Val {
    ((s == a) || (s == b))
}

/// True when the `l.mul` / `l.mul.ovf` at `insts[j]` of block `b` has a register-allocation-proof fixnum factor
/// (xa-air-l-r1w-built-p) and no fused high multiply (xa-air-l-r1w-mulh-next-p): its product is a proven fixnum.
pub fn xa_air_l_r1w_mul_ok_p(insts: Val, j: Val, b: Val, fn_: Val, preds: Val) -> Val {
    let a = xa_air_inst_args(al_vec_ref(insts, j));
    if pairp(a) {
        if pairp(tail(a)) {
            if (!(al_truthy(&(xa_air_l_r1w_mulh_next_p(insts, j))))) {
                al_or(
                    xa_air_l_r1w_built_p(nth(0, a), b, j, fn_, preds),
                    || xa_air_l_r1w_built_p(nth(1, a), b, j, fn_, preds)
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
}

/// True when operand `op` is a var in the tainted set `tm`.
pub fn xa_air_l_r1w_tainted_op_p(op: Val, tm: Val) -> Val {
    (al_eq(xa_air_v_op_tag(op), sym("var")) && tm.contains_key(xa_air_v_op_arg1(op)))
}

/// True when some operand of `args` is tainted (xa-air-l-r1w-tainted-op-p).
pub fn xa_air_l_r1w_any_tainted_p(args: Val, tm: Val) -> Val {
    if args.is_none() {
        None
    } else if al_truthy(&(xa_air_l_r1w_tainted_op_p(head(args), tm))) {
        true
    } else {
        xa_air_l_r1w_any_tainted_p(tail(args), tm)
    }
}

/// True when `ins` re-establishes a fixnum proof whatever its inputs: an `l.and` with an immediate multiple of 8 or a
/// left shift by an immediate 3 or more.
pub fn xa_air_l_r1w_clears_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let a = xa_air_inst_args(ins);
    if pairp(a) {
        if pairp(tail(a)) {
            {
                let c = nth(1, a);
                if al_eq(xa_air_v_op_tag(c), sym("imm-i")) {
                    if numberp(xa_air_v_op_arg1(c)) {
                        if (!f64p(xa_air_v_op_arg1(c))) {
                            if ((op == "l.and") && (al_mod(xa_air_v_op_arg1(c), 8) == 0)) {
                                true
                            } else {
                                if (op == "l.shl") {
                                    if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(c)))) {
                                        ((xa_air_v_op_arg1(c) & 63) >= 3)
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
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when the first destination of `ins` is tainted by it, given the tainted set `tm`: an unproven product
/// (xa-air-l-r1w-mul-ok-p) or an `i64` op other than a proof-restoring one (xa-air-l-r1w-clears-p) with a tainted
/// operand. A tainted value may be a raw word to alien-ir-verify.
pub fn xa_air_l_r1w_taints_p(insts: Val, j: Val, b: Val, fn_: Val, preds: Val, tm: Val) -> Val {
    let ins = al_vec_ref(insts, j);
    let ds = xa_air_inst_dsts(ins);
    let op = xa_air_inst_op(ins).to_string();
    if pairp(ds) {
        if (xa_air_v_dst_type(head(ds)).to_string() == "i64") {
            (if al_truthy(&(xa_air_l_r1w_eq2(op, "l.mul", "l.mul.ovf"))) { (!(al_truthy(&(xa_air_l_r1w_mul_ok_p(insts, j, b, fn_, preds))))) } else { (if al_truthy(&(xa_air_l_r1w_clears_p(ins))) { None } else { (if al_truthy(&(string_eq_at(op, 0, "l."))) { xa_air_l_r1w_any_tainted_p(xa_air_inst_args(ins), tm) } else { None }) }) })
        } else {
            None
        }
    } else {
        None
    }
}

/// Tainted set `tm` after the instructions `insts[j..n)` of block `b`.
pub fn xa_air_l_r1w_taint_insts(insts: Val, j: Val, n: Val, b: Val, fn_: Val, preds: Val, tm: Val) -> Val {
    if (j >= n) {
        tm
    } else {
        xa_air_l_r1w_taint_insts(insts, al_wrap((j + 1)), n, b, fn_, preds, if al_truthy(&(xa_air_l_r1w_taints_p(insts, j, b, fn_, preds, tm))) {
            map_put(tm, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(insts, j)))), true)
        } else {
            tm
        })
    }
}

/// Tainted set `tm` after marking each `i64` block parameter of `params` whose incoming argument in `vals` is tainted.
pub fn xa_air_l_r1w_taint_params(params: Val, vals: Val, tm: Val) -> Val {
    if (params.is_none() || vals.is_none()) {
        tm
    } else {
        xa_air_l_r1w_taint_params(tail(params), tail(vals), if ((xa_air_v_param_type(head(params)).to_string() == "i64") &&
                al_truthy(&(xa_air_l_r1w_tainted_op_p(head(vals), tm)))) {
            map_put(tm, xa_air_v_param_name(head(params)), true)
        } else {
            tm
        })
    }
}

/// Tainted set `tm` after the edge arguments of terminator operands `args` (`blk-ref` and `sw-arm` targets).
pub fn xa_air_l_r1w_taint_edges(args: Val, fn_: Val, tm: Val) -> Val {
    if args.is_none() {
        tm
    } else {
        let a = head(args);
        let br = (if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) { a } else { (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { None }) });
        let bi = (if br.is_none() { None } else { xa_air_fn_blkidx(fn_).get(xa_air_v_op_arg1(br)) });
        xa_air_l_r1w_taint_edges(tail(args), fn_, if numberp(bi) {
            xa_air_l_r1w_taint_params(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(fn_), bi)), nth(2, br), tm)
        } else {
            tm
        })
    }
}

/// One pass of the taint analysis over `blocks[b..nb)`.
pub fn xa_air_l_r1w_taint_blks(blocks: Val, b: Val, nb: Val, fn_: Val, preds: Val, tm: Val) -> Val {
    if (b >= nb) {
        tm
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm1 = xa_air_l_r1w_taint_insts(insts, 0, insts.len(), b, fn_, preds, tm);
        let term = xa_air_blk_term(blk);
        xa_air_l_r1w_taint_blks(blocks, al_wrap((b + 1)), nb, fn_, preds, if (!term.is_none()) {
            xa_air_l_r1w_taint_edges(xa_air_term_args(term), fn_, tm1)
        } else {
            tm1
        })
    }
}

/// Fixpoint of xa-air-l-r1w-taint-blks from `tm` (the set only grows, so it ends within the number of values).
pub fn xa_air_l_r1w_taint_fix(blocks: Val, nb: Val, fn_: Val, preds: Val, tm: Val) -> Val {
    let tm1 = xa_air_l_r1w_taint_blks(blocks, 0, nb, fn_, preds, tm);
    if (tm1.len() == tm.len()) {
        tm1
    } else {
        xa_air_l_r1w_taint_fix(blocks, nb, fn_, preds, tm1)
    }
}

/// `attrs` without its `tag0` entries.
pub fn xa_air_l_r1w_drop_tag0(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == "tag0")) {
        xa_air_l_r1w_drop_tag0(tail(attrs), acc)
    } else {
        xa_air_l_r1w_drop_tag0(tail(attrs), cons(head(attrs), acc))
    }
}

/// True when `ins` is an `l.fix.word` carrying `tag0` whose operand is tainted in `tm`.
pub fn xa_air_l_r1w_strip_p(ins: Val, tm: Val) -> Val {
    if (xa_air_inst_op(ins).to_string() == "l.fix.word") {
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))) {
            if pairp(xa_air_inst_args(ins)) {
                xa_air_l_r1w_tainted_op_p(head(xa_air_inst_args(ins)), tm)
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

/// Instructions of one block with the `tag0` of every tainted `l.fix.word` dropped, or nil when none is.
pub fn xa_air_l_r1w_insts(insts: Val, i: Val, n: Val, tm: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        if al_truthy(&(xa_air_l_r1w_strip_p(ins, tm))) {
            xa_air_l_r1w_insts(insts, al_wrap((i + 1)), n, tm, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_inst_args(ins),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(ins), None)
                ),
                acc
            ), true)
        } else {
            xa_air_l_r1w_insts(insts, al_wrap((i + 1)), n, tm, cons(ins, acc), chg)
        }
    }
}

/// Blocks `blocks[b..)` rewritten by xa-air-l-r1w-insts onto `acc`, with `chg` true once any block changed.
pub fn xa_air_l_r1w_blks(blocks: Val, b: Val, nb: Val, tm: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_l_r1w_insts(insts, 0, insts.len(), tm, None, None);
        xa_air_l_r1w_blks(blocks, al_wrap((b + 1)), nb, tm, cons(
            if ni.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ni,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { (!ni.is_none()) }))
    }
}

/// Scan `insts[i..n)` for R1W necessity bitmask: bit 1 `l.mul`/`l.mul.ovf` seed, bit 2 `l.fix.word` sink.
// local
fn xa_air_l_r1w_need_insts(insts: Val, i: i64, n: i64, mask: i64) -> i64 {
    if ((i >= n) || (mask == 3)) {
        mask
    } else {
        let ins = al_vec_ref(insts, i);
        let o0 = (if vecp(ins) { ins[2] } else { xa_air_inst_op(ins) });
        let op = (if stringp(o0) { o0 } else { o0.to_string() });
        let m1 = (if ((op == "l.mul") || (op == "l.mul.ovf")) { (mask | 1) } else { (if (op == "l.fix.word") { (mask | 2) } else { mask }) });
        xa_air_l_r1w_need_insts(insts, al_wrap((i + 1)), n, m1)
    }
}

/// True when `blocks[b..nb)` contains both an `l.mul`/`l.mul.ovf` taint source and an `l.fix.word` target.
// local
fn xa_air_l_r1w_needs_p(blocks: Val, b: i64, nb: i64, mask: i64) -> bool {
    if (mask == 3) {
        true
    } else if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_l_r1w_needs_p(blocks, al_wrap((b + 1)), nb, xa_air_l_r1w_need_insts(insts, 0, insts.len(), mask))
    }
}

/// GC-root rule R1 legalization of a function's final AIR-L, run by both backends before instruction selection.
/// Products whose fixnum proof alien-ir-verify might not see after register allocation (no constant or call-free
/// built factor, xa-air-l-r1w-mul-ok-p) taint every `i64` value computed from them up to a proof-restoring mask or
/// shift, through block parameters too; each `l.fix.word` of a tainted value loses `tag0`, so the backend masks it.
pub fn xa_air_l_r1w_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    if ((nb == 0) || (!(al_truthy(&(xa_air_l_r1w_needs_p(blocks, 0, nb, 0)))))) {
        fn_
    } else {
        let preds0: HashMap<Val, Val> = map_put(HashMap::new(), xa_air_blk_name(blocks[0]), cons(1, -1)); // !unique
        let preds = xa_air_l_r1w_preds(blocks, 0, nb, preds0);
        let tm = xa_air_l_r1w_taint_fix(blocks, nb, fn_, preds, HashMap::new());
        let nbs = (if (tm.len() == 0) { None } else { xa_air_l_r1w_blks(blocks, 0, nb, tm, None, None) });
        if nbs.is_none() {
            fn_
        } else {
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                nbs,
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                xa_air_fn_attrs(fn_)
            )
        }
    }
}

/// Zero-allocation static RO-data `"l_64".."l_127"` lookup via binary dispatch.
// local
fn xa_air_h2l_l_name_hi(vid: i64) -> String {
    if (vid < 96) {
        if (vid < 80) {
            if (vid < 72) {
                match vid {
                    64 => {
                        "l_64"
                    }
                    65 => {
                        "l_65"
                    }
                    66 => {
                        "l_66"
                    }
                    67 => {
                        "l_67"
                    }
                    68 => {
                        "l_68"
                    }
                    69 => {
                        "l_69"
                    }
                    70 => {
                        "l_70"
                    }
                    _ => {
                        "l_71"
                    }
                }
            } else {
                match vid {
                    72 => {
                        "l_72"
                    }
                    73 => {
                        "l_73"
                    }
                    74 => {
                        "l_74"
                    }
                    75 => {
                        "l_75"
                    }
                    76 => {
                        "l_76"
                    }
                    77 => {
                        "l_77"
                    }
                    78 => {
                        "l_78"
                    }
                    _ => {
                        "l_79"
                    }
                }
            }
        } else if (vid < 88) {
            match vid {
                80 => {
                    "l_80"
                }
                81 => {
                    "l_81"
                }
                82 => {
                    "l_82"
                }
                83 => {
                    "l_83"
                }
                84 => {
                    "l_84"
                }
                85 => {
                    "l_85"
                }
                86 => {
                    "l_86"
                }
                _ => {
                    "l_87"
                }
            }
        } else {
            match vid {
                88 => {
                    "l_88"
                }
                89 => {
                    "l_89"
                }
                90 => {
                    "l_90"
                }
                91 => {
                    "l_91"
                }
                92 => {
                    "l_92"
                }
                93 => {
                    "l_93"
                }
                94 => {
                    "l_94"
                }
                _ => {
                    "l_95"
                }
            }
        }
    } else if (vid < 112) {
        if (vid < 104) {
            match vid {
                96 => {
                    "l_96"
                }
                97 => {
                    "l_97"
                }
                98 => {
                    "l_98"
                }
                99 => {
                    "l_99"
                }
                100 => {
                    "l_100"
                }
                101 => {
                    "l_101"
                }
                102 => {
                    "l_102"
                }
                _ => {
                    "l_103"
                }
            }
        } else {
            match vid {
                104 => {
                    "l_104"
                }
                105 => {
                    "l_105"
                }
                106 => {
                    "l_106"
                }
                107 => {
                    "l_107"
                }
                108 => {
                    "l_108"
                }
                109 => {
                    "l_109"
                }
                110 => {
                    "l_110"
                }
                _ => {
                    "l_111"
                }
            }
        }
    } else if (vid < 120) {
        match vid {
            112 => {
                "l_112"
            }
            113 => {
                "l_113"
            }
            114 => {
                "l_114"
            }
            115 => {
                "l_115"
            }
            116 => {
                "l_116"
            }
            117 => {
                "l_117"
            }
            118 => {
                "l_118"
            }
            _ => {
                "l_119"
            }
        }
    } else {
        match vid {
            120 => {
                "l_120"
            }
            121 => {
                "l_121"
            }
            122 => {
                "l_122"
            }
            123 => {
                "l_123"
            }
            124 => {
                "l_124"
            }
            125 => {
                "l_125"
            }
            126 => {
                "l_126"
            }
            _ => {
                "l_127"
            }
        }
    }
}

/// Zero-allocation static RO-data `"l_0".."l_127"` lookup via binary dispatch, else `cat` + `number-to-string`.
// local
fn xa_air_h2l_l_name(vid: i64) -> String {
    if ((vid < 0) || (vid >= 128)) {
        concat("l_", number_to_string(vid))
    } else if (vid >= 64) {
        xa_air_h2l_l_name_hi(vid)
    } else if (vid < 32) {
        if (vid < 16) {
            if (vid < 8) {
                match vid {
                    0 => {
                        "l_0"
                    }
                    1 => {
                        "l_1"
                    }
                    2 => {
                        "l_2"
                    }
                    3 => {
                        "l_3"
                    }
                    4 => {
                        "l_4"
                    }
                    5 => {
                        "l_5"
                    }
                    6 => {
                        "l_6"
                    }
                    _ => {
                        "l_7"
                    }
                }
            } else {
                match vid {
                    8 => {
                        "l_8"
                    }
                    9 => {
                        "l_9"
                    }
                    10 => {
                        "l_10"
                    }
                    11 => {
                        "l_11"
                    }
                    12 => {
                        "l_12"
                    }
                    13 => {
                        "l_13"
                    }
                    14 => {
                        "l_14"
                    }
                    _ => {
                        "l_15"
                    }
                }
            }
        } else if (vid < 24) {
            match vid {
                16 => {
                    "l_16"
                }
                17 => {
                    "l_17"
                }
                18 => {
                    "l_18"
                }
                19 => {
                    "l_19"
                }
                20 => {
                    "l_20"
                }
                21 => {
                    "l_21"
                }
                22 => {
                    "l_22"
                }
                _ => {
                    "l_23"
                }
            }
        } else {
            match vid {
                24 => {
                    "l_24"
                }
                25 => {
                    "l_25"
                }
                26 => {
                    "l_26"
                }
                27 => {
                    "l_27"
                }
                28 => {
                    "l_28"
                }
                29 => {
                    "l_29"
                }
                30 => {
                    "l_30"
                }
                _ => {
                    "l_31"
                }
            }
        }
    } else if (vid < 48) {
        if (vid < 40) {
            match vid {
                32 => {
                    "l_32"
                }
                33 => {
                    "l_33"
                }
                34 => {
                    "l_34"
                }
                35 => {
                    "l_35"
                }
                36 => {
                    "l_36"
                }
                37 => {
                    "l_37"
                }
                38 => {
                    "l_38"
                }
                _ => {
                    "l_39"
                }
            }
        } else {
            match vid {
                40 => {
                    "l_40"
                }
                41 => {
                    "l_41"
                }
                42 => {
                    "l_42"
                }
                43 => {
                    "l_43"
                }
                44 => {
                    "l_44"
                }
                45 => {
                    "l_45"
                }
                46 => {
                    "l_46"
                }
                _ => {
                    "l_47"
                }
            }
        }
    } else if (vid < 56) {
        match vid {
            48 => {
                "l_48"
            }
            49 => {
                "l_49"
            }
            50 => {
                "l_50"
            }
            51 => {
                "l_51"
            }
            52 => {
                "l_52"
            }
            53 => {
                "l_53"
            }
            54 => {
                "l_54"
            }
            _ => {
                "l_55"
            }
        }
    } else {
        match vid {
            56 => {
                "l_56"
            }
            57 => {
                "l_57"
            }
            58 => {
                "l_58"
            }
            59 => {
                "l_59"
            }
            60 => {
                "l_60"
            }
            61 => {
                "l_61"
            }
            62 => {
                "l_62"
            }
            _ => {
                "l_63"
            }
        }
    }
}

/// Scan forward from `vid` until `"l_<vid>"` is absent from `used`, returning `(name . next-vid)`.
// local
fn xa_air_h2l_fresh_l_loop(vid: i64, used: Val) -> Val {
    let cand = xa_air_h2l_l_name(vid);
    if used.contains_key(cand).is_none() {
        cons(cand, al_wrap((vid + 1)))
    } else {
        xa_air_h2l_fresh_l_loop(al_wrap((vid + 1)), used)
    }
}

/// Allocate a fresh `l_*` SSA variable name avoiding all pre-existing value names in the function.
pub fn xa_air_h2l_fresh_val(st: Val) -> Val {
    let vid = xa_air_h2l_st_vid(st);
    let uv = xa_air_h2l_st_uvals(st);
    if uv.is_none() {
        cons(xa_air_h2l_l_name(vid), xa_air_h2l_st_set_vid(st, al_wrap((vid + 1))))
    } else {
        let r = xa_air_h2l_fresh_l_loop(vid, uv);
        cons(head(r), xa_air_h2l_st_set_vid(st, tail(r)))
    }
}

/// Allocate a fresh `lb_*` basic-block label avoiding all pre-existing block labels in the function.
pub fn xa_air_h2l_fresh_blk(st: Val) -> Val {
    let r = xa_air_l_fresh_val_loop("lb_", xa_air_h2l_st_bid(st), xa_air_h2l_st_ublks(st));
    cons(head(r), xa_air_h2l_st_set_bid(st, tail(r)))
}

/// Look up an existing shared trap block entry by trap kind in the function's trap alist.
pub fn xa_air_h2l_trap_find(kind: Val, lst: Val) -> Val {
    if lst.is_none() {
        None
    } else if (head(head(lst)) == kind) {
        head(lst)
    } else {
        xa_air_h2l_trap_find(kind, tail(lst))
    }
}

/// Shared per-function trap blocks, one per trap kind (an alist of (kind bid . src)); 'no-share inside regions.
pub fn xa_air_h2l_ensure_type_trap_blk(kind: Val, src: Val, st: Val) -> Val {
    let cur = xa_air_h2l_st_traptype(st);
    let ent = (if pairp(cur) { xa_air_h2l_trap_find(kind, cur) } else { None });
    if pairp(ent) {
        cons(head(tail(ent)), st)
    } else if al_eq(cur, sym("no-share")) {
        xa_air_h2l_fresh_blk(st)
    } else {
        let brt = xa_air_h2l_fresh_blk(st);
        let tblk = head(brt);
        cons(tblk, xa_air_h2l_st_set_traptype(tail(brt), cons(cons(kind, cons(tblk, src)), cur)))
    }
}

/// Emit a local cold trap block immediately when trap-block sharing is disabled (`'no-share`); no-op when shared.
pub fn xa_air_h2l_finish_local_trap_blk(kind: Val, tblk: Val, src: Val, st: Val) -> Val {
    if al_eq(xa_air_h2l_st_traptype(st), sym("no-share")) {
        xa_air_h2l_emit_trap_blk(tblk, kind, src, st)
    } else {
        st
    }
}

/// Trap block carrying the offending value (kind "i64": typed-i64 guard failure needs the value's type for the message).
/// Always emitted locally (the value is only in scope here), right after the branch that targets it.
pub fn xa_air_h2l_emit_trap_blk_val(bname: Val, trap_kind: Val, vop: Val, src: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_air_h2l_open_blk(bname, None, vec!["cold"], __th_1);
    xa_air_h2l_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), trap_kind], vop], src, None), __th_2)
}

/// Open an AIR-L basic block with empty instructions, explicit parameters, and attributes.
pub fn xa_air_h2l_open_blk(bname: Val, bparams: Val, battrs: Val, st: Val) -> Val {
    xa_air_h2l_st_set_blk(st, bname, bparams, None, battrs)
}

/// Append a pre-constructed AIR-L instruction to the currently open block.
pub fn xa_air_h2l_emit_inst(ins: Val, st: Val) -> Val {
    xa_air_h2l_st_push_inst(st, ins)
}

/// Specialize 1-arg `tailcall.rt rt_b_print` / `rt_b_print_err` on a proven `"string"` argument to `rt_b_print*_str`.
// local
fn xa_air_h2l_spec_print_term(term: Val, kmap: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "tailcall.rt")) {
        let args = xa_air_term_args(term);
        if (pairp(args) &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) &&
            al_truthy(&({
                let cn = (xa_air_v_op_arg1(nth(0, args))).to_string();
                ((cn == "rt_b_print") || (cn == "rt_b_print_err"))
            })) &&
            al_truthy(&(xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "string")))) {
            let cn = if ((xa_air_v_op_arg1(nth(0, args))).to_string() == "rt_b_print") {
                "rt_b_print_str"
            } else {
                "rt_b_print_err_str"
            };
            xa_air_mk_term(
                "tailcall.rt",
                vec![vec![sym("imm-sym"), cn], nth(1, args)],
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        } else {
            term
        }
    } else {
        term
    }
}

/// Record a raw block in lowering order, unpacking the shared header only once; for cold B3 error-sink blocks
/// carrying unboxed `f64` values in `f64map`, materializes `rt_f64_box` immediately before each audited sink use.
pub fn xa_air_h2l_close_blk(term: Val, st: Val) -> Val {
    let term_2 = xa_air_h2l_spec_print_term(term, xa_air_h2l_st_kmap(st));
    let hdr = st[4];
    let insts0 = reverse(xa_air_h2l_st_insts(st));
    let battrs = (if hdr.is_none() { None } else { hdr[2] });
    let f64m = xa_air_h2l_st_f64map(st);
    let b3_p = if (!f64m.is_none()) {
        if (f64m.len() > 0) {
            if al_truthy(&(xa_air_v_has_attr_p(battrs, "cold"))) {
                xa_air_h2l_b3_sink_term_p(term_2)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let rw = if al_truthy(&(b3_p)) {
        xa_air_h2l_b3_box_at_sink_l(insts0, term_2, f64m, st)
    } else {
        vec![insts0, term_2, st]
    };
    let fblk = if hdr.is_none() {
        vec![None, None, nth(0, rw), nth(1, rw), None]
    } else {
        vec![hdr[0], hdr[1], nth(0, rw), nth(1, rw), battrs]
    };
    xa_air_h2l_st_add_fblk(nth(2, rw), fblk)
}

/// Emit an AIR-L instruction carrying the current source location and empty fact list.
pub fn xa_air_h2l_emit(dsts: Val, op: Val, args: Val, attrs: Val, st: Val) -> Val {
    xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, op, args, None, xa_air_h2l_st_src(st), attrs), st)
}

/// Emit an AIR-L instruction preserving explicit type/aliasing facts and attributes.
pub fn xa_air_h2l_emit_facts(dsts: Val, op: Val, args: Val, facts: Val, attrs: Val, st: Val) -> Val {
    xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, op, args, facts, xa_air_h2l_st_src(st), attrs), st)
}

/// Emit a single-destination AIR-L instruction writing into an already-named SSA variable (noting a fixnum built by
/// construction, xa-air-h2l-note-fxw).
pub fn xa_air_h2l_emit_dst(dname: Val, ty: Val, op: Val, args: Val, attrs: Val, st: Val) -> Val {
    xa_air_h2l_emit(vec![vec![dname, ty]], op, args, attrs, xa_air_h2l_note_fxw(dname, op, args, st))
}

/// Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with no attributes.
pub fn xa_air_h2l_emit_fresh(ty: Val, op: Val, args: Val, st: Val) -> Val {
    let vid = xa_air_h2l_st_vid(st);
    let uv = xa_air_h2l_st_uvals(st);
    if uv.is_none() {
        let vn = xa_air_h2l_l_name(vid);
        let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, xa_air_h2l_st_src(st), None);
        cons(vn, xa_air_h2l_st_set_vid_inst(st, al_wrap((vid + 1)), ins))
    } else {
        let vr = xa_air_h2l_fresh_l_loop(vid, uv);
        let vn = head(vr);
        let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, xa_air_h2l_st_src(st), None);
        cons(vn, xa_air_h2l_st_set_vid_inst(st, tail(vr), ins))
    }
}

/// Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with explicit attributes.
pub fn xa_air_h2l_emit_fresh_attrs(ty: Val, op: Val, args: Val, attrs: Val, st: Val) -> Val {
    let vid = xa_air_h2l_st_vid(st);
    let uv = xa_air_h2l_st_uvals(st);
    if uv.is_none() {
        let vn = xa_air_h2l_l_name(vid);
        let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, xa_air_h2l_st_src(st), attrs);
        cons(vn, xa_air_h2l_st_set_vid_inst(st, al_wrap((vid + 1)), ins))
    } else {
        let vr = xa_air_h2l_fresh_l_loop(vid, uv);
        let vn = head(vr);
        let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, xa_air_h2l_st_src(st), attrs);
        cons(vn, xa_air_h2l_st_set_vid_inst(st, tail(vr), ins))
    }
}

/// Construct an unconditional AIR-L `jump` terminator forwarding SSA variable arguments.
pub fn xa_air_h2l_jump_term(target: Val, arg_vars: Val, src: Val) -> Val {
    xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), target, xa_air_l_map_vars(arg_vars, None)]],
        src,
        None
    )
}

/// Construct a conditional AIR-L `br` terminator forwarding branch arguments to both target blocks.
pub fn xa_air_h2l_br_term(cond_v: Val, t_blk: Val, t_args: Val, f_blk: Val, f_args: Val, src: Val) -> Val {
    xa_air_mk_term(
        "br",
        vec![
            vec![sym("var"), cond_v],
            vec![sym("blk-ref"), t_blk, xa_air_l_map_vars(t_args, None)],
            vec![sym("blk-ref"), f_blk, xa_air_l_map_vars(f_args, None)]
        ],
        src,
        None
    )
}

/// Emit a standalone cold basic block terminating immediately with `(trap <kind>)`.
pub fn xa_air_h2l_emit_trap_blk(bname: Val, trap_kind: Val, src: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_air_h2l_open_blk(bname, None, vec!["cold"], __th_1);
    xa_air_h2l_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), trap_kind]], src, None), __th_2)
}

/// True when every element in `[i, n)` of static vector datum `v` is an inline 61-bit fixnum (never BigInt/f64/heap).
pub fn xa_air_h2l_all_fix_vec_p(v: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let e = al_vec_ref(v, i);
        if (numberp(e) && f64p(e).is_none() && (e >= -1152921504606846976) && (e <= 1152921504606846975)) {
            xa_air_h2l_all_fix_vec_p(v, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Fact / kind helpers for H->L
/// Map each module data label to its runtime kind string (`string`, `f64`, `vec`, `pair`, `bigint`); a string
/// payload of at most 32 bytes is also kept under "$s:<label>" for `xa-air-h2l-short-str-const`, an `f64`
/// payload under "$f:<label>" for `xa-air-h2l-f64-const-raw`, and a plain subtag-104 `vec` literal's exact
/// length under "$vl:<label>" (plus "$vf:<label>" = t when every element is a fixnum).
pub fn xa_air_h2l_build_data_kinds(data: Val, acc: Val) -> Val {
    if data.is_none() {
        acc
    } else {
        let d = head(data);
        xa_air_h2l_build_data_kinds(tail(data), if (pairp(d) && pairp(tail(d)) && stringp(nth(0, d))) {
            {
                let k = (nth(1, d)).to_string();
                let pl_p = pairp(tail(tail(d)));
                let acc1 = xa_sb_put(nth(0, d), k, acc);
                if ((k == "string") && al_truthy(&(pl_p)) && stringp(nth(2, d)) && ((nth(2, d)).len() <= 32)) {
                    xa_sb_put(concat("$s:", nth(0, d)), nth(2, d), acc1)
                } else if ((k == "f64") && al_truthy(&(pl_p)) && f64p(nth(2, d))) {
                    xa_sb_put(concat("$f:", nth(0, d)), nth(2, d), acc1)
                } else if ((k == "vec") && al_truthy(&(pl_p)) && vecp(nth(2, d))) {
                    let v = nth(2, d);
                    let vn = v.len();
                    let acc2 = xa_sb_put(concat("$vl:", nth(0, d)), vn, acc1);
                    if al_truthy(&(xa_air_h2l_all_fix_vec_p(v, 0, vn))) {
                        xa_sb_put(concat("$vf:", nth(0, d)), true, acc2)
                    } else {
                        acc2
                    }
                } else if ((k == "bigint") && al_truthy(&(pl_p)) && numberp(nth(2, d)) && (f64p(nth(2, d))).is_none()) {
                    let nv = nth(2, d);
                    let u64 = al_mod(nv, 18446744073709551616i128);
                    let i64v = (if (u64 >= 9223372036854775808i128) { (u64 - 18446744073709551616i128) } else { u64 });
                    let acc2 = xa_sb_put(concat("$i:", nth(0, d)), i64v, acc1);
                    if ((nv >= 0) && (nv < 18446744073709551616i128)) {
                        xa_sb_put(concat("$u:", nth(0, d)), true, acc2)
                    } else {
                        acc2
                    }
                } else {
                    acc1
                }
            }
        } else {
            acc
        })
    }
}

/// Extract the first recognized runtime kind name from an AIR fact list (`"pair"`, `("kind" "pair")`, or the
/// fixnum fact `"fix"`, which maps to kind "fix").
pub fn xa_air_h2l_extract_fact_kind(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else {
        let f = head(facts);
        if stringp(f) {
            if ((f == "fix") || (!xa_air_kind_info(f).is_none())) {
                f
            } else {
                xa_air_h2l_extract_fact_kind(tail(facts))
            }
        } else if (pairp(f) && (head(f).to_string() == "kind") && pairp(tail(f))) {
            (nth(1, f)).to_string()
        } else {
            xa_air_h2l_extract_fact_kind(tail(facts))
        }
    }
}

/// Check whether a variable operand is recorded as having `target-kind` in the function's kind map.
pub fn xa_air_h2l_op_is_kind_p(orig_op: Val, kind_map: Val, target_kind: Val) -> Val {
    (
        al_eq(xa_air_v_op_tag(orig_op), sym("var")) &&
        (xa_sb_get_val(xa_air_v_op_arg1(orig_op), kind_map) == target_kind)
    )
}

/// Normalize short kind aliases (`str`/`sym`/`clo`/`struct`) before kind-disjointness checks.
pub fn xa_air_h2l_norm_kind(k: Val) -> Val {
    if (k == "str") {
        "string"
    } else if (k == "sym") {
        "symbol"
    } else if (k == "clo") {
        "closure"
    } else if (k == "struct") {
        "vec"
    } else {
        k
    }
}

/// Return the known static kind string of a variable operand from `kind-map` or the verifier fact chain, else nil.
pub fn xa_air_h2l_op_known_kind(op: Val, kind_map: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(op);
        let km = xa_sb_get_val(vn, kind_map);
        if stringp(km) {
            km
        } else if (valtbl.is_none() || blocks.is_none()) {
            None
        } else {
            let kf = xa_air_v_chain_get_fact_loop(vn, "kind", valtbl, blocks, HashMap::new(), 0);
            if kf.is_none() {
                None
            } else {
                tail(kf).to_string()
            }
        }
    }
}

/// Test whether a value statically known to have kind `known` (or nil if unknown) can possibly match `target`.
pub fn xa_air_h2l_kind_may_be_p(known: Val, target: Val) -> Val {
    if known.is_none() {
        true
    } else {
        let kk = xa_air_h2l_norm_kind(known);
        let tk = xa_air_h2l_norm_kind(target);
        if (kk == tk) {
            true
        } else if (tk == "vec") {
            ((kk == "raw-f64-struct") || (kk == "raw-i64-struct"))
        } else if ((tk == "raw-f64-struct") || (tk == "raw-i64-struct")) {
            (kk == "vec")
        } else if (tk == "pair") {
            (kk == "list")
        } else if (tk == "nil") {
            (kk == "list")
        } else if (tk == "list") {
            ((kk == "pair") || (kk == "nil"))
        } else if (tk == "number") {
            ((kk == "fix") || ((kk == "bigint") || ((kk == "int") || (kk == "f64"))))
        } else if ((tk == "fix") || (tk == "bigint")) {
            ((kk == "number") || (kk == "int"))
        } else if (tk == "f64") {
            (kk == "number")
        } else if (tk == "int") {
            ((kk == "fix") || ((kk == "bigint") || (kk == "number")))
        } else {
            None
        }
    }
}

/// Test whether `op` can possibly have runtime kind `target`, avoiding dead tagged loads on conflicting `(kind ...)` facts.
pub fn xa_air_h2l_op_may_be_kind_p(op: Val, kind_map: Val, valtbl: Val, blocks: Val, target: Val) -> Val {
    xa_air_h2l_kind_may_be_p(xa_air_h2l_op_known_kind(op, kind_map, valtbl, blocks), target)
}

/// True for `at` on a receiver proven to be an i32/u8 vector or a string: every element or byte code it returns is a
/// fixnum (any other outcome traps), so arithmetic and index uses of the result need no tag test.
pub fn xa_air_h2l_at_fix_p(rtn: Val, args: Val, kind_map: Val) -> Val {
    if (rtn == "rt_b_at") {
        if (xa_list_len(args) == 3) {
            if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                {
                    let k = xa_sb_get_val(xa_air_v_op_arg1(nth(1, args)), kind_map);
                    ((k == "i32-vec") || ((k == "u8-vec") || ((k == "string") || (k == "str"))))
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

/// Infer the static runtime kind produced by an AIR-H instruction from its facts, opcode, constant
/// payload, or runtime callee.
pub fn xa_air_h2l_inst_kind(op: Val, args: Val, facts: Val, kind_map: Val, data_map: Val) -> Val {
    let fk = xa_air_h2l_extract_fact_kind(facts);
    if (!fk.is_none()) {
        fk
    } else if (op == "h.const") {
        if args.is_none() {
            None
        } else {
            let tg = xa_air_v_op_tag(head(args));
            if al_eq(tg, sym("imm-i")) {
                "fix"
            } else if al_eq(tg, sym("imm-nil")) {
                "nil"
            } else if al_eq(tg, sym("imm-sym")) {
                "symbol"
            } else if al_eq(tg, sym("imm-str")) {
                "string"
            } else if al_eq(tg, sym("imm-data")) {
                xa_sb_get_val(xa_air_v_op_arg1(head(args)).to_string(), data_map)
            } else {
                None
            }
        }
    } else if (op == "l.fix.word") {
        "fix"
    } else if al_truthy(&(string_eq_at(op, 0, "l."))) {
        None
    } else if (op == "h.refine") {
        let f1 = (if pairp(tail(args)) { xa_air_v_op_arg1(nth(1, args)) } else { None });
        let rk = (if f1.is_none() { None } else { xa_air_h2l_extract_fact_kind(vec![f1]) });
        if (!rk.is_none()) {
            rk
        } else if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            xa_sb_get_val(xa_air_v_op_arg1(head(args)), kind_map)
        } else {
            None
        }
    } else if (op == "h.check") {
        if pairp(args) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        }
    } else if (op == "h.cons") {
        "pair"
    } else if (op == "h.vec.new") {
        "vec"
    } else if (op == "h.f64.box") {
        "f64"
    } else if ((op == "h.map.put") || (op == "h.map.put.reuse")) {
        "map"
    } else if ((al_truthy(&(string_eq_at(op, 0, "h.fx."))) &&
            ((!xa_air_h2l_fx_bin_l_op(op).is_none()) ||
                (op == "h.fx.mul") ||
                (op == "h.fx.shl") ||
                (op == "h.fx.shr") ||
                (op == "h.fx.div") ||
                (op == "h.fx.mod"))) ||
        (op == "h.vec.len") ||
        (op == "h.str.len") ||
        (op == "h.str.byte")) {
        "fix"
    } else if (op == "call.rt") {
        let rtn = if (pairp(args) && al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))) {
            (xa_air_v_op_arg1(nth(0, args))).to_string()
        } else {
            None
        };
        if ((rtn == "rt_b_f64_add") ||
            (rtn == "rt_b_f64_sub") ||
            (rtn == "rt_b_f64_mul") ||
            (rtn == "rt_b_f64_div") ||
            (rtn == "rt_b_f64_fma") ||
            (rtn == "rt_b_f32_fma") ||
            (rtn == "rt_b_f64_sqrt") ||
            (rtn == "rt_b_f64_floor") ||
            (rtn == "rt_b_f64_ceil") ||
            (rtn == "rt_b_f64_trunc") ||
            (rtn == "rt_b_f64") ||
            (rtn == "rt_b_f64_i64")) {
            "f64"
        } else if ((rtn == "rt_b_make_map") ||
            (rtn == "rt_b_map_put") ||
            (rtn == "rt_fbip_map_put") ||
            (rtn == "rt_b_map_from_pairs") ||
            (rtn == "rt_b_map_merge") ||
            (rtn == "rt_b_map_del")) {
            "map"
        } else if ((rtn == "rt_b_sym") || (rtn == "rt_b_string_to_symbol") || (rtn == "rt_str_range_to_sym")) {
            "symbol"
        } else if ((rtn == "rt_b_f64_to_str") ||
            (rtn == "rt_b_str") ||
            (rtn == "rt_str_append2") ||
            (rtn == "rt_b_string_append") ||
            (rtn == "rt_b_number_to_string") ||
            (rtn == "rt_b_symbol_to_string") ||
            (rtn == "rt_b_mmap_file") ||
            (rtn == "rt_b_read_file") ||
            (rtn == "rt_b_bytes_concat") ||
            (rtn == "rt_b_strbuf_to_str") ||
            (rtn == "rt_b_print_str") ||
            (rtn == "rt_b_print_err_str")) {
            "string"
        } else if ((rtn == "rt_b_vec") || (rtn == "rt_b_vec_set") || (rtn == "rt_fbip_vec_set")) {
            "vec"
        } else if ((rtn == "rt_b_f64_vec_ref") ||
            (rtn == "rt_b_f32_vec_ref") ||
            (rtn == "rt_ext_bytes_f32_dot_at") ||
            (rtn == "rt_ext_bytes_f32_l2_at") ||
            (rtn == "rt_ffi_read_f64") ||
            (rtn == "rt_ffi_read_f32") ||
            (rtn == "rt_ffi_f64_dot_ptr") ||
            ((rtn == "rt_b_at") &&
                (xa_list_len(args) == 3) &&
                (al_truthy(&(xa_air_h2l_op_is_kind_p(nth(1, args), kind_map, "f64-vec"))) ||
                    al_truthy(&(xa_air_h2l_op_is_kind_p(nth(1, args), kind_map, "f32-vec")))))) {
            "f64"
        } else if ((rtn == "rt_b_i64_vec_make") ||
            (rtn == "rt_b_i64_vec_from_list") ||
            (rtn == "rt_b_i64_vec_set") ||
            (rtn == "rt_fbip_i64_vec_set") ||
            al_truthy(&(xa_word_ntt_rt_p(rtn))) ||
            (rtn == "rt_b_fd_mmap_read_i64_vec") ||
            (rtn == "rt_b_bytes_to_i64_vec") ||
            (rtn == "rt_b_i32_vec_hist")) {
            "i64-vec"
        } else if ((rtn == "rt_b_f64_vec_from_list") ||
            (rtn == "rt_b_f64_vec_set") ||
            (rtn == "rt_fbip_f64_vec_set") ||
            (rtn == "rt_b_fd_mmap_read_f64_vec") ||
            (rtn == "rt_b_bytes_to_f64_vec") ||
            (rtn == "rt_b_f64_vec_scatter_add") ||
            (rtn == "rt_b_f64_vec_mul_add1")) {
            "f64-vec"
        } else if ((rtn == "rt_b_i32_vec_make") ||
            (rtn == "rt_b_i32_vec_from_list") ||
            (rtn == "rt_b_i32_vec_set") ||
            (rtn == "rt_fbip_i32_vec_set") ||
            (rtn == "rt_b_fd_mmap_read_i32_vec") ||
            (rtn == "rt_b_bytes_to_i32_vec") ||
            (rtn == "rt_b_i32_vec_filter_range") ||
            (rtn == "rt_b_f64_vec_filter_sel") ||
            (rtn == "rt_b_i32_vec_pack_cond") ||
            (rtn == "rt_b_i32_vec_filter_sel")) {
            "i32-vec"
        } else if ((rtn == "rt_b_f32_vec_make") ||
            (rtn == "rt_b_f32_vec_from_list") ||
            (rtn == "rt_b_f32_vec_set") ||
            (rtn == "rt_fbip_f32_vec_set") ||
            (rtn == "rt_b_fd_mmap_read_f32_vec") ||
            (rtn == "rt_b_bytes_to_f32_vec")) {
            "f32-vec"
        } else if ((rtn == "rt_b_u8_vec_make") ||
            (rtn == "rt_b_u8_vec_from_list") ||
            (rtn == "rt_b_u8_vec_set") ||
            (rtn == "rt_fbip_u8_vec_set") ||
            (rtn == "rt_b_fd_mmap_read_u8") ||
            (rtn == "rt_b_i32_vec_mask_range") ||
            (rtn == "rt_b_f64_vec_mask_filter")) {
            "u8-vec"
        } else if ((rtn == "rt_ext_bytes_from_str") ||
            (rtn == "rt_ext_bytes_slice") ||
            (rtn == "rt_ffi_ext_bytes_wrap")) {
            "ext-bytes"
        } else if ((rtn == "rt_mut_bytes_set_u8") ||
            (rtn == "rt_mut_bytes_set_u16") ||
            (rtn == "rt_mut_bytes_set_u32") ||
            (rtn == "rt_mut_bytes_set_i64") ||
            (rtn == "rt_mut_bytes_fill") ||
            (rtn == "rt_mut_bytes_copy_from") ||
            (rtn == "rt_mut_bytes_swizzle4") ||
            (rtn == "rt_mut_bytes_color_conv") ||
            (rtn == "rt_mut_bytes_png_unfilter") ||
            (rtn == "rt_mut_bytes_yuv420_to_rgba")) {
            "mut-bytes"
        } else if (rtn == "rt_ext_bytes_to_str") {
            "string"
        } else if ((rtn == "rt_ext_bytes_len") ||
            (rtn == "rt_ext_bytes_u8_at") ||
            (rtn == "rt_ext_bytes_u16_at") ||
            (rtn == "rt_ext_bytes_u32_at") ||
            (rtn == "rt_ext_bytes_crc32c") ||
            (rtn == "rt_ext_bytes_cmp_str_range") ||
            (rtn == "rt_mut_bytes_len") ||
            (rtn == "rt_mut_bytes_u8_at") ||
            (rtn == "rt_mut_bytes_u16_at") ||
            (rtn == "rt_mut_bytes_u32_at")) {
            "fix"
        } else if ((rtn == "rt_b_i64_vec_ref") ||
            (rtn == "rt_i64_to_val") ||
            (rtn == "rt_u64_to_val") ||
            (rtn == "rt_b_f64_to_int") ||
            (rtn == "rt_b_int") ||
            (rtn == "rt_ffi_i64_to_val") ||
            (rtn == "rt_ffi_u64_to_val") ||
            (rtn == "rt_ffi_read_i64") ||
            (rtn == "rt_ffi_read_i32") ||
            (rtn == "rt_ffi_read_u32") ||
            (rtn == "rt_ffi_read_u8") ||
            (rtn == "rt_ffi_read_u32_be") ||
            (rtn == "rt_ffi_read_u64_be")) {
            "int"
        } else if ((rtn == "rt_add2") ||
            (rtn == "rt_sub2") ||
            (rtn == "rt_mul2") ||
            (rtn == "rt_div2") ||
            (rtn == "rt_mod2") ||
            (rtn == "rt_neg")) {
            "number"
        } else if (rtn == "rt_b_future") {
            "future"
        } else if ((rtn == "rt_b_len") ||
            (rtn == "rt_b_length") ||
            (rtn == "rt_b_i64_vec_len") ||
            (rtn == "rt_b_f64_vec_len") ||
            (rtn == "rt_b_i32_vec_len") ||
            (rtn == "rt_b_f32_vec_len") ||
            (rtn == "rt_b_u8_vec_len") ||
            (rtn == "rt_b_i32_vec_ref") ||
            (rtn == "rt_b_u8_vec_ref") ||
            (rtn == "rt_b_vec_len") ||
            (rtn == "rt_b_string_length") ||
            (rtn == "rt_b_bytes_skip_ws") ||
            (rtn == "rt_b_bytes_scan_atom") ||
            (rtn == "rt_b_bytes_find_byte") ||
            al_truthy(&(xa_word_rt_fix_p(rtn))) ||
            (rtn == "rt_b_bytes_crc32c") ||
            (rtn == "rt_b_i64_vec_count_distinct_sel") ||
            (rtn == "rt_b_bytes_find_byte_in") ||
            (rtn == "rt_b_bytes_find_json_special") ||
            (rtn == "rt_b_bytes_find_html_special") ||
            (rtn == "rt_b_bytes_skip_json_ws") ||
            (rtn == "rt_b_strbuf_len") ||
            al_truthy(&(xa_air_h2l_at_fix_p(rtn, args, kind_map)))) {
            "fix"
        } else {
            xa_word_rt_kind(rtn)
        }
    } else {
        None
    }
}

/// True when an `h.refine` re-proves a heap kind contradicting the static kind its input already carries, so
/// collapsing the refinement into that input would strip the justification a guarded header or field read at a
/// negative offset needs to pass `xa-air-verify-mod` on the AIR-L module. Such a refinement is lowered as a
/// real AIR-L instruction (both backend kits emit it as a move) instead of being substituted away.
pub fn xa_air_h2l_refine_narrows_p(args: Val, kind_map: Val) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args))) || (!(al_eq(xa_air_v_op_tag(head(args)), sym("var"))))) {
        None
    } else {
        let f1 = xa_air_v_op_arg1(nth(1, args));
        let rk = (if f1.is_none() { None } else { xa_air_h2l_extract_fact_kind(vec![f1]) });
        let pk = xa_sb_get_val(xa_air_v_op_arg1(head(args)), kind_map);
        ((!rk.is_none()) && ((!pk.is_none()) && (!(rk == pk))))
    }
}

/// Kind classification for h.is / h.check
/// Classify an AIR kind name into its low-level representation test: exact word (`nil`), 3-bit low tag,
/// heap header subtag list, `list`, or `number`.
pub fn xa_air_h2l_kind_spec(k: Val) -> Val {
    if (k == "nil") {
        cons(sym("word"), 7)
    } else if (k == "fix") {
        cons(sym("tag"), 0)
    } else if (k == "pair") {
        cons(sym("tag"), 1)
    } else if ((k == "string") || (k == "str")) {
        cons(sym("tag"), 2)
    } else if ((k == "symbol") || (k == "sym")) {
        cons(sym("tag"), 3)
    } else if ((k == "closure") || (k == "clo")) {
        cons(sym("tag"), 4)
    } else if (k == "bigint") {
        cons(sym("tag"), 6)
    } else if (k == "number") {
        cons(sym("number"), None)
    } else if (k == "list") {
        cons(sym("list"), None)
    } else if (k == "cell") {
        cons(sym("subtags"), vec![40])
    } else if (k == "f64-vec") {
        cons(sym("subtags"), vec![56])
    } else if (k == "ext-bytes") {
        cons(sym("subtags"), vec![64])
    } else if (k == "mut-bytes") {
        cons(sym("subtags"), vec![96])
    } else if (k == "pid") {
        cons(sym("subtags"), vec![72])
    } else if (k == "f32-vec") {
        cons(sym("subtags"), vec![88])
    } else if ((k == "vec") || (k == "struct")) {
        cons(sym("subtags"), vec![104, 120, 152])
    } else if (k == "raw-f64-struct") {
        cons(sym("subtags"), vec![120])
    } else if (k == "i64-vec") {
        cons(sym("subtags"), vec![136])
    } else if (k == "raw-i64-struct") {
        cons(sym("subtags"), vec![152])
    } else if (k == "map") {
        cons(sym("subtags"), vec![168])
    } else if (k == "future") {
        cons(sym("subtags"), vec![176])
    } else if (k == "i32-vec") {
        cons(sym("subtags"), vec![184])
    } else if (k == "slice") {
        cons(sym("subtags"), vec![200])
    } else if (k == "strbuf") {
        cons(sym("subtags"), vec![208])
    } else if (k == "f64") {
        cons(sym("subtags"), vec![216])
    } else if (k == "hnode") {
        cons(sym("subtags"), vec![232])
    } else if (k == "u8-vec") {
        cons(sym("subtags"), vec![248])
    } else {
        None
    }
}

/// Refine a value on the edge where its 3-bit pointer tag was just proven to be 5, so the header read at `-5`
/// stays inside the window `xa-air-verify-mod` checks even when the value still carries a disjoint static kind
/// fact. A union member guard reaches exactly that: `(or f64 str)` tests the `f64` subtag on a value the
/// compiler already knows is a string. Non-variable operands carry no facts and pass through unchanged.
pub fn xa_air_h2l_refine_tag5(x_op: Val, st: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(x_op), sym("var")))) {
        cons(x_op, st)
    } else {
        let rr = xa_air_h2l_emit_fresh("val", "h.refine", vec![x_op, vec![sym("imm-fact"), vec!["tag", 5]]], st);
        cons(vec![sym("var"), head(rr)], tail(rr))
    }
}

/// Emit a short-circuiting chain of `l.eq` branches checking an object's masked header subtag against one
/// or more valid subtag codes.
pub fn xa_air_h2l_emit_subtag_loop(subv: Val, subtags: Val, jblk: Val, src: Val, st: Val) -> Val {
    let st1 = head(subtags);
    let rem = tail(subtags);
    if rem.is_none() {
        let cr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), subv], vec![sym("imm-i"), st1]], st);
        let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr));
        st2
    } else {
        let cr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), subv], vec![sym("imm-i"), st1]], st);
        let brn = xa_air_h2l_fresh_blk(tail(cr));
        let nblk = head(brn);
        let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), jblk, vec![head(cr)], nblk, None, src), tail(brn));
        let __th_2 = xa_air_h2l_open_blk(nblk, None, None, __th_1);
        xa_air_h2l_emit_subtag_loop(subv, rem, jblk, src, __th_2)
    }
}

/// Choose the destination `b1` SSA variable name for a multi-block `h.is` join block (reusing `dst-opt`
/// or allocating fresh).
pub fn xa_air_h2l_emit_is_join_res(dst_opt: Val, st: Val) -> Val {
    if dst_opt.is_none() {
        xa_air_h2l_fresh_val(st)
    } else {
        cons(dst_opt, st)
    }
}

/// Lower an `h.is` / `h.check` runtime kind test into AIR-L low-tag, word, or tag-5 header subtag comparisons.
pub fn xa_air_h2l_emit_is(kind: Val, x_op: Val, dst_opt: Val, st: Val) -> Val {
    let spec = xa_air_h2l_kind_spec(kind);
    let known = xa_air_h2l_op_known_kind(x_op, xa_air_h2l_st_kmap(st), None, None);
    let src = xa_air_h2l_st_src(st);
    if (spec.is_none() || (!(al_truthy(&(xa_air_h2l_kind_may_be_p(known, kind)))))) {
        if dst_opt.is_none() {
            xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]], st)
        } else {
            cons(
                dst_opt,
                xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]], None, st)
            )
        }
    } else if (al_eq(head(spec), sym("number")) &&
        ((known == "fix") || (known == "bigint") || (known == "f64") || (known == "number"))) {
        if dst_opt.is_none() {
            xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]], st)
        } else {
            cons(
                dst_opt,
                xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]], None, st)
            )
        }
    } else {
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
        let wv = head(wr);
        let st1 = tail(wr);
        if al_eq(head(spec), sym("word")) {
            if dst_opt.is_none() {
                xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), wv], vec![sym("imm-i"), tail(spec)]], st1)
            } else {
                cons(
                    dst_opt,
                    xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", vec![vec![sym("var"), wv], vec![sym("imm-i"), tail(spec)]], None, st1)
                )
            }
        } else if al_eq(head(spec), sym("tag")) {
            let tr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), wv], vec![sym("imm-i"), 7]], st1);
            let tv = head(tr);
            let st2 = tail(tr);
            if dst_opt.is_none() {
                xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), tv], vec![sym("imm-i"), tail(spec)]], st2)
            } else {
                cons(
                    dst_opt,
                    xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", vec![vec![sym("var"), tv], vec![sym("imm-i"), tail(spec)]], None, st2)
                )
            }
        } else if al_eq(head(spec), sym("list")) {
            let nr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), wv], vec![sym("imm-i"), 7]], st1);
            let is_nil = head(nr);
            let brp = xa_air_h2l_fresh_blk(tail(nr));
            let pblk = head(brp);
            let brj = xa_air_h2l_fresh_blk(tail(brp));
            let jblk = head(brj);
            let st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is_nil, jblk, vec![is_nil], pblk, None, src), tail(brj));
            let st3 = xa_air_h2l_open_blk(pblk, None, None, st2);
            let tr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), wv], vec![sym("imm-i"), 7]], st3);
            let pr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 1]], tail(tr));
            let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(pr)], src), tail(pr));
            let rr = xa_air_h2l_emit_is_join_res(dst_opt, st4);
            let rv = head(rr);
            cons(rv, xa_air_h2l_open_blk(jblk, vec![vec![rv, "b1", None]], None, tail(rr)))
        } else if al_eq(head(spec), sym("subtags")) {
            let tr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), wv], vec![sym("imm-i"), 7]], st1);
            let t5r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 5]], tail(tr));
            let is_t5 = head(t5r);
            let brh = xa_air_h2l_fresh_blk(tail(t5r));
            let hblk = head(brh);
            let brj = xa_air_h2l_fresh_blk(tail(brh));
            let jblk = head(brj);
            let st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is_t5, hblk, None, jblk, vec![is_t5], src), tail(brj));
            let st3 = xa_air_h2l_open_blk(hblk, None, None, st2);
            let rfr = xa_air_h2l_refine_tag5(x_op, st3);
            let hr = xa_air_h2l_emit_fresh("i64", "l.load", vec![vec![sym("imm-type"), "i64"], head(rfr), vec![sym("imm-i"), -5]], tail(rfr));
            let sr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 248]], tail(hr));
            let st4 = xa_air_h2l_emit_subtag_loop(head(sr), tail(spec), jblk, src, tail(sr));
            let rr = xa_air_h2l_emit_is_join_res(dst_opt, st4);
            let rv = head(rr);
            cons(rv, xa_air_h2l_open_blk(jblk, vec![vec![rv, "b1", None]], None, tail(rr)))
        } else {
            let tr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), wv], vec![sym("imm-i"), 7]], st1);
            let tg = head(tr);
            let fr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), tg], vec![sym("imm-i"), 0]], tail(tr));
            let is_fix = head(fr);
            let brb = xa_air_h2l_fresh_blk(tail(fr));
            let bblk = head(brb);
            let br5 = xa_air_h2l_fresh_blk(tail(brb));
            let t5blk = head(br5);
            let brh = xa_air_h2l_fresh_blk(tail(br5));
            let hblk = head(brh);
            let brj = xa_air_h2l_fresh_blk(tail(brh));
            let jblk = head(brj);
            let st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is_fix, jblk, vec![is_fix], bblk, None, src), tail(brj));
            let st3 = xa_air_h2l_open_blk(bblk, None, None, st2);
            let bir = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), tg], vec![sym("imm-i"), 6]], st3);
            let st4 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bir), jblk, vec![head(bir)], t5blk, None, src), tail(bir));
            let st5 = xa_air_h2l_open_blk(t5blk, None, None, st4);
            let t5r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), tg], vec![sym("imm-i"), 5]], st5);
            let st6 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(t5r), hblk, None, jblk, vec![head(t5r)], src), tail(t5r));
            let st7 = xa_air_h2l_open_blk(hblk, None, None, st6);
            let rfr = xa_air_h2l_refine_tag5(x_op, st7);
            let hr = xa_air_h2l_emit_fresh("i64", "l.load", vec![vec![sym("imm-type"), "i64"], head(rfr), vec![sym("imm-i"), -5]], tail(rfr));
            let sr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 248]], tail(hr));
            let f64r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), 216]], tail(sr));
            let st8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(f64r)], src), tail(f64r));
            let rr = xa_air_h2l_emit_is_join_res(dst_opt, st8);
            let rv = head(rr);
            cons(rv, xa_air_h2l_open_blk(jblk, vec![vec![rv, "b1", None]], None, tail(rr)))
        }
    }
}

/// Constant fixnum, known-fixnum, and power-of-2 helpers
/// Resolve an SSA operand back to its compile-time 61-bit fixnum immediate `(t . n)` if defined by
/// `h.const`, else nil.
pub fn xa_air_h2l_const_fixnum(opnd: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        if ve.is_none() {
            None
        } else {
            let def_site = tail(tail(tail(ve)));
            let def_inst = tail(def_site);
            let op0 = head(tail(def_inst));
            if (!((if stringp(op0) { op0 } else { op0.to_string() }) == "h.const")) {
                None
            } else {
                let b = head(def_site);
                let i = head(def_inst);
                if ((b >= 0) && (b < blocks.len()) && (i >= 0)) {
                    let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
                    if (i < insts.len()) {
                        let inst = al_vec_ref(insts, i);
                        let iargs = (if vecp(inst) { inst[3] } else { xa_air_inst_args(inst) });
                        if (pairp(iargs) && al_eq(xa_air_v_op_tag(head(iargs)), sym("imm-i"))) {
                            let n = xa_air_v_op_arg1(head(iargs));
                            if (numberp(n) && (!f64p(n)) && al_truthy(&(xa_air_l_fixnum_fits(n)))) {
                                cons(true, n)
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
    }
}

/// Check whether an operand is statically known to hold a tagged fixnum via immediate, `fix` fact chain,
/// or `h.const`.
pub fn xa_air_h2l_op_known_fix_p(opnd: Val, valtbl: Val, blocks: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        xa_air_l_fixnum_fits(xa_air_v_op_arg1(opnd))
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(opnd);
        al_or(
            xa_air_v_chain_has_fact_loop(vn, "fix", valtbl, blocks, HashMap::new(), 0),
            || (!((xa_air_h2l_const_fixnum(opnd, valtbl, blocks)).is_none()))
        )
    } else {
        None
    }
}

/// Check whether an SSA operand is directly produced by `h.vec.new` (guaranteeing standard boxed vector
/// layout, subtag 104).
pub fn xa_air_h2l_known_vec_new_p(opnd: Val, valtbl: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        {
            let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
            ((!ve.is_none()) && ((nth(5, ve)).to_string() == "h.vec.new"))
        }
    } else {
        None
    }
}

/// Repeatedly divide by 2 to find the exponent `k` (<= 59) of a power-of-two integer, or return -1.
pub fn xa_air_h2l_pow2_exp_loop(n: Val, k: i64) -> i64 {
    if (k > 59) {
        -1
    } else if (n == 1) {
        k
    } else if (!(al_mod(n, 2) == 0)) {
        -1
    } else {
        xa_air_h2l_pow2_exp_loop(al_div(n, 2), al_wrap((k + 1)))
    }
}

/// Return `k >= 1` when `n` is a positive integer power of two (`2^k`), or -1 otherwise.
pub fn xa_air_h2l_pow2_exp(n: Val) -> i64 {
    if ((!numberp(n)) || f64p(n) || (n <= 1)) {
        -1
    } else {
        xa_air_h2l_pow2_exp_loop(n, 0)
    }
}

/// Compute `2^k` iteratively for building power-of-two modulo bitmasks.
pub fn xa_air_h2l_pow2_val_loop(k: i64, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_air_h2l_pow2_val_loop(al_wrap((k - 1)), (acc * 2))
    }
}

/// Extract a tagged fixnum operand's 64-bit bit pattern (folded to `n * 8` when constant, or via `l.val.bits`).
pub fn xa_air_h2l_fx_unbox(opnd: Val, cnst: Val, st: Val) -> Val {
    if (!cnst.is_none()) {
        cons(vec![sym("imm-i"), (tail(cnst) * 8)], st)
    } else {
        let r = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![opnd], st);
        cons(vec![sym("var"), head(r)], tail(r))
    }
}

/// Emit the minimal low-3-bit tag-zero check covering only operands not statically proven to be fixnums.
pub fn xa_air_h2l_fx_tag_cond(wa_op: Val, wb_op: Val, a_fix: Val, b_fix: Val, st: Val) -> Val {
    if (al_truthy(&(a_fix)) && al_truthy(&(b_fix))) {
        cons(None, st)
    } else if al_truthy(&(a_fix)) {
        let andr = xa_air_h2l_emit_fresh("i64", "l.and", vec![wb_op, vec![sym("imm-i"), 7]], st);
        let okr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(andr)], vec![sym("imm-i"), 0]], tail(andr));
        cons(head(okr), tail(okr))
    } else if al_truthy(&(b_fix)) {
        let andr = xa_air_h2l_emit_fresh("i64", "l.and", vec![wa_op, vec![sym("imm-i"), 7]], st);
        let okr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(andr)], vec![sym("imm-i"), 0]], tail(andr));
        cons(head(okr), tail(okr))
    } else {
        let orr = xa_air_h2l_emit_fresh("i64", "l.or", vec![wa_op, wb_op], st);
        let andr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(orr)], vec![sym("imm-i"), 7]], tail(orr));
        let okr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(andr)], vec![sym("imm-i"), 0]], tail(andr));
        cons(head(okr), tail(okr))
    }
}

/// Fixnum guard + op lowering for h.fx.*
/// Unbox two `h.fx.*` operands and emit a branch to an `int` type-trap block if either operand lacks a
/// static fixnum proof.
pub fn xa_air_h2l_guard_fx2(a_op: Val, b_op: Val, a_fix: Val, b_fix: Val, a_const: Val, b_const: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
    let wa_op = head(ar);
    let br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar));
    let wb_op = head(br);
    let cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, tail(br));
    let ok_v = head(cr);
    let st1 = tail(cr);
    if ok_v.is_none() {
        vec![wa_op, wb_op, st1]
    } else {
        let bro = xa_air_h2l_fresh_blk(st1);
        let oblk = head(bro);
        let brt = xa_air_h2l_ensure_type_trap_blk("int", src, tail(bro));
        let tblk = head(brt);
        let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, oblk, None, tblk, None, src), tail(brt));
        let __th_2 = xa_air_h2l_finish_local_trap_blk("int", tblk, src, __th_1);
        let __th_3 = xa_air_h2l_open_blk(oblk, None, None, __th_2);
        vec![wa_op, wb_op, __th_3]
    }
}

/// Map fixnum arithmetic/bitwise AIR-H opcodes whose tagged-word representations operate directly (`add`,
/// `sub`, `and`, `or`, `xor`) to AIR-L ops.
pub fn xa_air_h2l_fx_bin_l_op(op: Val) -> Val {
    if (op == "h.fx.add") {
        "l.add"
    } else if (op == "h.fx.sub") {
        "l.sub"
    } else if (op == "h.fx.and") {
        "l.and"
    } else if (op == "h.fx.or") {
        "l.or"
    } else if (op == "h.fx.xor") {
        "l.xor"
    } else {
        None
    }
}

/// Map fixnum comparison AIR-H opcodes (`h.fx.eq`/`lt`/`le`/`gt`/`ge`) to signed AIR-L integer comparisons.
pub fn xa_air_h2l_fx_cmp_l_op(op: Val) -> Val {
    if (op == "h.fx.eq") {
        "l.eq"
    } else if (op == "h.fx.lt") {
        "l.lt"
    } else if (op == "h.fx.le") {
        "l.le"
    } else if (op == "h.fx.gt") {
        "l.gt"
    } else if (op == "h.fx.ge") {
        "l.ge"
    } else {
        None
    }
}

/// Emit strength-reduced floored division (`sar k` + mask `-8`) or modulo (`and (2^k - 1)*8`) on tagged
/// fixnum words for power-of-two divisors.
pub fn xa_air_h2l_emit_pow2_divmod_body(is_div: Val, wa_op: Val, k: Val, dst_opt: Val, attrs: Val, st: Val) -> Val {
    let rr = if al_truthy(&(is_div)) {
        {
            let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wa_op, vec![sym("imm-i"), k]], st);
            xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), -8]], tail(sr))
        }
    } else {
        {
            let mask = ((xa_air_h2l_pow2_val_loop(k, 1) - 1) * 8);
            xa_air_h2l_emit_fresh("i64", "l.and", vec![wa_op, vec![sym("imm-i"), mask]], st)
        }
    };
    let fattrs = if al_truthy(&(xa_air_v_has_attr_p(attrs, "tag0"))) {
        attrs
    } else {
        cons(vec!["tag0", true], attrs)
    };
    if dst_opt.is_none() {
        xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", vec![vec![sym("var"), head(rr)]], fattrs, tail(rr))
    } else {
        xa_air_h2l_emit_dst(dst_opt, "val", "l.fix.word", vec![vec![sym("var"), head(rr)]], fattrs, tail(rr))
    }
}

/// Produce -1 when the truncated remainder must be adjusted for a variable divisor, else 0.
/// A fixnum remainder cannot be INT64_MIN: xor/sub can select rem or -rem before testing its sign.
pub fn xa_air_h2l_floor_adjust_mask(rem: Val, bu_op: Val, st: Val) -> Val {
    let sign = xa_air_h2l_emit_fresh("i64", "l.sar", vec![bu_op, vec![sym("imm-i"), 63]], st);
    let sop = vec![sym("var"), head(sign)];
    let flip = xa_air_h2l_emit_fresh("i64", "l.xor", vec![vec![sym("var"), rem], sop], tail(sign));
    let dir = xa_air_h2l_emit_fresh("i64", "l.sub", vec![vec![sym("var"), head(flip)], sop], tail(flip));
    xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), head(dir)], vec![sym("imm-i"), 63]], tail(dir))
}

/// Branch-free floor fix for a constant divisor d != 0: m = (d > 0 ? rem : -rem) >> 63 is -1 iff rem's sign opposes d
/// (|rem| < |d|, no overflow); the floored result is q + m or rem + (m & d). Returns (i64-var . st).
pub fn xa_air_h2l_floor_adjust_const(is_div: Val, q: Val, rem: Val, d: Val, st: Val) -> Val {
    let tr = if (d > 0) {
        cons(rem, st)
    } else {
        xa_air_h2l_emit_fresh("i64", "l.sub", vec![vec![sym("imm-i"), 0], vec![sym("var"), rem]], st)
    };
    let mr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 63]], tail(tr));
    if al_truthy(&(is_div)) {
        xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), q], vec![sym("var"), head(mr)]], tail(mr))
    } else {
        let ar = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(mr)], vec![sym("imm-i"), d]], tail(mr));
        xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), rem], vec![sym("var"), head(ar)]], tail(ar))
    }
}

/// Lower general fixnum floored division or modulo using signed `l.sdiv`/`l.srem` with branchless
/// sign-mismatch floor adjustment.
pub fn xa_air_h2l_emit_floored_divmod_body(is_div: Val, wa_op: Val, wb_op: Val, a_const: Val, b_const: Val, dst_opt: Val, attrs: Val, st: Val) -> Val {
    let aur = if (!a_const.is_none()) {
        cons(vec![sym("imm-i"), tail(a_const)], st)
    } else {
        {
            let r = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wa_op, vec![sym("imm-i"), 3]], st);
            cons(vec![sym("var"), head(r)], tail(r))
        }
    };
    let au_op = head(aur);
    let bur = if (!b_const.is_none()) {
        cons(vec![sym("imm-i"), tail(b_const)], tail(aur))
    } else {
        {
            let r = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wb_op, vec![sym("imm-i"), 3]], tail(aur));
            cons(vec![sym("var"), head(r)], tail(r))
        }
    };
    let bu_op = head(bur);
    let qrr = if al_truthy(&(is_div)) {
        {
            let qr = xa_air_h2l_emit_fresh("i64", "l.sdiv", vec![au_op, bu_op], tail(bur));
            let qv = head(qr);
            let pr = xa_air_h2l_emit_fresh("i64", "l.mul", vec![vec![sym("var"), qv], bu_op], tail(qr));
            let rr = xa_air_h2l_emit_fresh("i64", "l.sub", vec![au_op, vec![sym("var"), head(pr)]], tail(pr));
            vec![qv, head(rr), tail(rr)]
        }
    } else {
        {
            let rr = xa_air_h2l_emit_fresh("i64", "l.srem", vec![au_op, bu_op], tail(bur));
            vec![None, head(rr), tail(rr)]
        }
    };
    let q = nth(0, qrr);
    let rem = nth(1, qrr);
    let selr = if ((!b_const.is_none()) && (!(tail(b_const) == 0))) {
        xa_air_h2l_floor_adjust_const(is_div, q, rem, tail(b_const), nth(2, qrr))
    } else {
        {
            let mr = xa_air_h2l_floor_adjust_mask(rem, bu_op, nth(2, qrr));
            let mask = vec![sym("var"), head(mr)];
            if al_truthy(&(is_div)) {
                xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), q], mask], tail(mr))
            } else {
                let ar = xa_air_h2l_emit_fresh("i64", "l.and", vec![mask, bu_op], tail(mr));
                xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), rem], vec![sym("var"), head(ar)]], tail(ar))
            }
        }
    };
    let shr = xa_air_h2l_emit_fresh("i64", "l.shl", vec![vec![sym("var"), head(selr)], vec![sym("imm-i"), 3]], tail(selr));
    let fattrs = if al_truthy(&(xa_air_v_has_attr_p(attrs, "tag0"))) {
        attrs
    } else {
        cons(vec!["tag0", true], attrs)
    };
    if dst_opt.is_none() {
        xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", vec![vec![sym("var"), head(shr)]], fattrs, tail(shr))
    } else {
        xa_air_h2l_emit_dst(dst_opt, "val", "l.fix.word", vec![vec![sym("var"), head(shr)]], fattrs, tail(shr))
    }
}

/// Lower `h.fx.div`/`h.fx.mod` with a zero-divisor `div0` trap check (skipped for non-zero constants) and
/// power-of-two fast path.
pub fn xa_air_h2l_emit_fx_divmod(is_div: Val, wa_op: Val, wb_op: Val, a_const: Val, b_const: Val, dst: Val, attrs: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let nb = (if b_const.is_none() { None } else { tail(b_const) });
    let p2k = (if nb.is_none() { -1 } else { xa_air_h2l_pow2_exp(nb) });
    let is_pow2_fast = (if (p2k >= 1) { (if al_truthy(&(is_div)) { is_div } else { (p2k <= 28) }) } else { None });
    let st_body = if ((!nb.is_none()) && (!(nb == 0))) {
        st
    } else {
        {
            let nzr = xa_air_h2l_emit_fresh("b1", "l.ne", vec![wb_op, vec![sym("imm-i"), 0]], st);
            let brd = xa_air_h2l_fresh_blk(tail(nzr));
            let dblk = head(brd);
            let br0 = xa_air_h2l_fresh_blk(tail(brd));
            let zblk = head(br0);
            let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nzr), dblk, None, zblk, None, src), tail(br0));
            let __th_2 = xa_air_h2l_emit_trap_blk(zblk, "div0", src, __th_1);
            xa_air_h2l_open_blk(dblk, None, None, __th_2)
        }
    };
    if al_truthy(&(is_pow2_fast)) {
        xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, dst, attrs, st_body)
    } else {
        xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, dst, attrs, st_body)
    }
}

/// Split a positive integer into `(s . q)` with `n = 2^s * q` and `q` odd.
pub fn xa_air_h2l_odd_split(n: Val, s: i64) -> Val {
    if (al_mod(n, 2) == 0) {
        xa_air_h2l_odd_split(al_div(n, 2), al_wrap((s + 1)))
    } else {
        cons(s, n)
    }
}

/// One Newton step `x * (2 - q*x) mod 2^64` per call (operands kept non-negative), doubling the correct low
/// bits of the inverse of odd `q`; the seed `q` is right to 3 bits, so 5 steps reach 64.
pub fn xa_air_h2l_u64_inv_loop(q: Val, x: Val, k: i64) -> Val {
    if (k <= 0) {
        x
    } else {
        let w = 18446744073709551616i128;
        let qx = al_mod((q * x), w);
        let f = al_mod(((w + 2) - qx), w);
        xa_air_h2l_u64_inv_loop(q, al_mod((x * f), w), al_wrap((k - 1)))
    }
}

/// The inverse of odd `q` modulo 2^64, in signed i64 form for an `imm-i` operand.
pub fn xa_air_h2l_u64_inv(q: Val) -> Val {
    let x = xa_air_h2l_u64_inv_loop(q, q, 5);
    if (x >= 9223372036854775808i128) {
        (x - 18446744073709551616i128)
    } else {
        x
    }
}

/// `(x . d)` when operand `m` (unsubstituted, so it still names the dividend's `h.fx.mod`) is the result of
/// `(h.fx.mod x C)` for a variable dividend `x` (after substitution) and a constant C whose |C| = d has an odd
/// factor of at least 3 (powers of two keep their cheaper mask lowering), else nil.
pub fn xa_air_h2l_fxmod_def(m_orig: Val, m_op: Val, valtbl: Val, blocks: Val, subst: Val) -> Val {
    if ((!(al_eq(xa_air_v_op_tag(m_orig), sym("var")))) || (!(m_orig == m_op))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(m_orig), valtbl);
        if (ve.is_none() ||
            (!((nth(5, ve)).to_string() == "h.fx.mod")) ||
            (nth(3, ve) < 0) ||
            (nth(4, ve) < 0)) {
            None
        } else {
            let iargs = xa_air_inst_args(xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve)));
            if (!(pairp(iargs) && pairp(tail(iargs)))) {
                None
            } else {
                let c = xa_air_h2l_const_fixnum(head(tail(iargs)), valtbl, blocks);
                let cv = (if c.is_none() { 0 } else { tail(c) });
                let d = (if (cv < 0) { (0 - cv) } else { cv });
                let x = head(xa_air_h2l_subst_ops(vec![head(iargs)], subst));
                if ((d > 2) && al_eq(xa_air_v_op_tag(x), sym("var")) && (tail(xa_air_h2l_odd_split(d, 0)) > 1)) {
                    cons(x, d)
                } else {
                    None
                }
            }
        }
    }
}

/// `(x . d)` when an `h.fx.eq` compares a qualifying `(h.fx.mod x C)` result (xa-air-h2l-fxmod-def) with the
/// constant 0, on either side, else nil.
pub fn xa_air_h2l_fx_eq0_mod(orig_args: Val, args: Val, a_const: Val, b_const: Val, valtbl: Val, blocks: Val, subst: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)) && pairp(orig_args) && pairp(tail(orig_args)))) {
        None
    } else if ((!b_const.is_none()) && (tail(b_const) == 0) && a_const.is_none()) {
        xa_air_h2l_fxmod_def(head(orig_args), head(args), valtbl, blocks, subst)
    } else if ((!a_const.is_none()) && (tail(a_const) == 0) && b_const.is_none()) {
        xa_air_h2l_fxmod_def(head(tail(orig_args)), head(tail(args)), valtbl, blocks, subst)
    } else {
        None
    }
}

/// Lower `(fx= (fxmod x C) 0)` to a multiply divisibility test on the dividend (the `h.fx.mod`, which dominates the
/// compare, already checked x's fixnum tag; its value goes dead when the compare was its only use). With |C| = d =
/// 2^s * q, q odd: x' = x + K*d (K*d = ceil(2^60/d)*d) is a non-negative u64 below 2^62 and d | x iff d | x', and
/// d | x' iff rotr64(x' * q^-1 mod 2^64, s) <=u floor((2^64 - 1) / d).
pub fn xa_air_h2l_emit_fx_divisible(x: Val, d: Val, dst: Val, st: Val) -> Val {
    let sq = xa_air_h2l_odd_split(d, 0);
    let s = head(sq);
    let kd = (al_div((1152921504606846975 + d), d) * d);
    let xb = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x], st);
    let xu = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), head(xb)], vec![sym("imm-i"), 3]], tail(xb));
    let xp = xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), head(xu)], vec![sym("imm-i"), kd]], tail(xu));
    let pr = xa_air_h2l_emit_fresh("i64", "l.mul", vec![vec![sym("var"), head(xp)], vec![sym("imm-i"), xa_air_h2l_u64_inv(tail(sq))]], tail(xp));
    let rr = if (s == 0) {
        pr
    } else {
        {
            let lo = xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), head(pr)], vec![sym("imm-i"), s]], tail(pr));
            let hi = xa_air_h2l_emit_fresh("i64", "l.shl", vec![vec![sym("var"), head(pr)], vec![sym("imm-i"), al_wrap((64 - s))]], tail(lo));
            xa_air_h2l_emit_fresh("i64", "l.or", vec![vec![sym("var"), head(lo)], vec![sym("var"), head(hi)]], tail(hi))
        }
    };
    xa_air_h2l_emit_dst(dst, "b1", "l.ule", vec![vec![sym("var"), head(rr)], vec![sym("imm-i"), al_div(18446744073709551615i128, d)]], None, tail(rr))
}

/// Lower any `h.fx.*` arithmetic, bitwise, shift, comparison, or divmod instruction into guarded AIR-L
/// integer operations. A product of two variables untags the operand without a visible tag witness
/// (xa-air-h2l-mul-untag-b-p), so its tagged factor is the checked or by-construction one.
pub fn xa_air_h2l_emit_fx(op: Val, a_op: Val, b_op: Val, dst: Val, attrs: Val, a_fix: Val, b_fix: Val, a_const: Val, b_const: Val, st: Val) -> Val {
    let gr = xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st);
    let wa_op = nth(0, gr);
    let wb_op = nth(1, gr);
    let st1 = nth(2, gr);
    let binop = xa_air_h2l_fx_bin_l_op(op);
    let cmpop = xa_air_h2l_fx_cmp_l_op(op);
    let t0_attrs = if al_truthy(&(xa_air_v_has_attr_p(attrs, "tag0"))) {
        attrs
    } else {
        cons(vec!["tag0", true], attrs)
    };
    if (!binop.is_none()) {
        let rr = xa_air_h2l_emit_fresh("i64", binop, vec![wa_op, wb_op], st1);
        xa_air_h2l_emit_dst(dst, "val", "l.fix.word", vec![vec![sym("var"), head(rr)]], t0_attrs, tail(rr))
    } else if (!cmpop.is_none()) {
        xa_air_h2l_emit_dst(dst, "b1", cmpop, vec![wa_op, wb_op], attrs, st1)
    } else if (op == "h.fx.mul") {
        let rr = (if ((!a_const.is_none()) && al_truthy(&(xa_air_h2l_mul_untag_p(wb_op, tail(a_const), b_fix)))) { {
            let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wb_op, vec![sym("imm-i"), 3]], st1);
            xa_air_h2l_emit_fresh("i64", "l.mul", vec![vec![sym("imm-i"), (tail(a_const) * 8)], vec![sym("var"), head(sr)]], tail(sr))
        } } else { (if (!a_const.is_none()) { xa_air_h2l_emit_fresh("i64", "l.mul", vec![vec![sym("imm-i"), tail(a_const)], wb_op], st1) } else { (if ((!b_const.is_none()) && al_truthy(&(xa_air_h2l_mul_untag_p(wa_op, tail(b_const), a_fix)))) { {
            let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wa_op, vec![sym("imm-i"), 3]], st1);
            xa_air_h2l_emit_fresh("i64", "l.mul", vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), (tail(b_const) * 8)]], tail(sr))
        } } else { (if (!b_const.is_none()) { xa_air_h2l_emit_fresh("i64", "l.mul", vec![wa_op, vec![sym("imm-i"), tail(b_const)]], st1) } else { {
            let sw = xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st1);
            let ur = xa_air_h2l_emit_fresh("i64", "l.sar", vec![(if al_truthy(&(sw)) { wb_op } else { wa_op }), vec![sym("imm-i"), 3]], st1);
            xa_air_h2l_emit_fresh("i64", "l.mul", vec![vec![sym("var"), head(ur)], (if al_truthy(&(sw)) { wa_op } else { wb_op })], tail(ur))
        } }) }) }) });
        xa_air_h2l_emit_dst(dst, "val", "l.fix.word", vec![vec![sym("var"), head(rr)]], t0_attrs, tail(rr))
    } else if (op == "h.fx.shl") {
        let sr = if (!b_const.is_none()) {
            cons(vec![sym("imm-i"), tail(b_const)], st1)
        } else {
            {
                let r = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wb_op, vec![sym("imm-i"), 3]], st1);
                cons(vec![sym("var"), head(r)], tail(r))
            }
        };
        let rr = xa_air_h2l_emit_fresh("i64", "l.shl", vec![wa_op, head(sr)], tail(sr));
        xa_air_h2l_emit_dst(dst, "val", "l.fix.word", vec![vec![sym("var"), head(rr)]], t0_attrs, tail(rr))
    } else if (op == "h.fx.shr") {
        let aur = if (!a_const.is_none()) {
            cons(vec![sym("imm-i"), tail(a_const)], st1)
        } else {
            {
                let r = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wa_op, vec![sym("imm-i"), 3]], st1);
                cons(vec![sym("var"), head(r)], tail(r))
            }
        };
        let sr = if (!b_const.is_none()) {
            cons(vec![sym("imm-i"), tail(b_const)], tail(aur))
        } else {
            {
                let r = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wb_op, vec![sym("imm-i"), 3]], tail(aur));
                cons(vec![sym("var"), head(r)], tail(r))
            }
        };
        let rur = xa_air_h2l_emit_fresh("i64", "l.sar", vec![head(aur), head(sr)], tail(sr));
        let rr = xa_air_h2l_emit_fresh("i64", "l.shl", vec![vec![sym("var"), head(rur)], vec![sym("imm-i"), 3]], tail(rur));
        xa_air_h2l_emit_dst(dst, "val", "l.fix.word", vec![vec![sym("var"), head(rr)]], t0_attrs, tail(rr))
    } else {
        xa_air_h2l_emit_fx_divmod((op == "h.fx.div"), wa_op, wb_op, a_const, b_const, dst, attrs, st1)
    }
}

/// Generic arithmetic (h.add / h.sub / h.mul) and comparisons (h.lt / h.le / h.gt / h.ge / h.num.eq)
/// Map generic `h.add`/`h.sub`/`h.mul` to `(overflow-l-op runtime-fallback is-mul)` descriptors.
pub fn xa_air_h2l_gen_arith_info(op: Val) -> Val {
    if (op == "h.add") {
        vec!["l.add.ovf", "rt_add2", None]
    } else if (op == "h.sub") {
        vec!["l.sub.ovf", "rt_sub2", None]
    } else if (op == "h.mul") {
        vec!["l.mul.ovf", "rt_mul2", true]
    } else {
        None
    }
}

/// Like xa-air-h2l-gen-arith-info, but a later step of a direct n-ary fold (`(attr vfold t)`) falls back to the
/// rt_*2_fold routine, which raises the f64-fold diagnostic when the accumulator is f64 and the operand is not.
pub fn xa_air_h2l_gen_arith_info_attrs(op: Val, attrs: Val) -> Val {
    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "vfold"))))) {
        xa_air_h2l_gen_arith_info(op)
    } else if (op == "h.add") {
        vec!["l.add.ovf", "rt_add2_fold", None]
    } else if (op == "h.sub") {
        vec!["l.sub.ovf", "rt_sub2_fold", None]
    } else if (op == "h.mul") {
        vec!["l.mul.ovf", "rt_mul2_fold", true]
    } else {
        None
    }
}

/// Map generic numeric comparisons (`h.lt`/`le`/`gt`/`ge`/`h.num.eq`) to `(l-cmp-op runtime-fallback)` descriptors.
pub fn xa_air_h2l_gen_cmp_info(op: Val) -> Val {
    if (op == "h.lt") {
        vec!["l.lt", "rt_b_lt"]
    } else if (op == "h.le") {
        vec!["l.le", "rt_b_le"]
    } else if (op == "h.gt") {
        vec!["l.gt", "rt_b_gt"]
    } else if (op == "h.ge") {
        vec!["l.ge", "rt_b_ge"]
    } else if (op == "h.num.eq") {
        vec!["l.eq", "rt_b_num_eq"]
    } else {
        None
    }
}

/// True when a generic `h.mul` fast path by fixnum constant `c` must untag its variable operand `w-op` first. The
/// tagged word times the untagged `c` is tag-correct only for a proven fixnum, and a fact-trusted operand (`trusted`:
/// no tag check was emitted, as for a typed call result or a closed-world `def-` parameter) carries no proof that
/// alien-ir-verify can see, so its product would be raw (R1) whenever it stays live across a GC call.
pub fn xa_air_h2l_mul_untag_p(w_op: Val, c: Val, trusted: Val) -> Val {
    if al_truthy(&(trusted)) {
        (al_eq(head(w_op), sym("var")) && (!(al_mod(c, 8) == 0)))
    } else {
        None
    }
}

/// Emit the fixnum fast-path overflow-checked arithmetic op (`l.add/sub/mul.ovf`) branching to the slow
/// path on signed overflow. A constant multiplier against a fact-trusted operand (xa-air-h2l-mul-untag-p) multiplies
/// `(w >> 3)` by the tagged constant `8c` like the variable-multiplier path: the same product and overflow flag for
/// every fixnum `w`, with the low 3 bits zero whatever `w` holds, so the result is a fixnum word by construction.
pub fn xa_air_h2l_emit_gen_arith_body(ovf_op: Val, is_mul: Val, wa_op: Val, wb_op: Val, a_const: Val, b_const: Val, trusted: Val, oblk: Val, sblk: Val, src: Val, st: Val) -> Val {
    let lr = (if (!al_truthy(&(is_mul))) { vec![wa_op, wb_op, st] } else { (if ((!a_const.is_none()) && al_truthy(&(xa_air_h2l_mul_untag_p(wb_op, tail(a_const), trusted)))) { {
        let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wb_op, vec![sym("imm-i"), 3]], st);
        vec![vec![sym("imm-i"), (tail(a_const) * 8)], vec![sym("var"), head(sr)], tail(sr)]
    } } else { (if (!a_const.is_none()) { vec![vec![sym("imm-i"), tail(a_const)], wb_op, st] } else { (if ((!b_const.is_none()) && al_truthy(&(xa_air_h2l_mul_untag_p(wa_op, tail(b_const), trusted)))) { {
        let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wa_op, vec![sym("imm-i"), 3]], st);
        vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), (tail(b_const) * 8)], tail(sr)]
    } } else { (if (!b_const.is_none()) { vec![wa_op, vec![sym("imm-i"), tail(b_const)], st] } else { {
        let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wa_op, vec![sym("imm-i"), 3]], st);
        vec![vec![sym("var"), head(sr)], wb_op, tail(sr)]
    } }) }) }) }) });
    let lhs = nth(0, lr);
    let rhs = nth(1, lr);
    let st1 = nth(2, lr);
    let rwr = xa_air_h2l_fresh_val(st1);
    let rw = head(rwr);
    let ovfr = xa_air_h2l_fresh_val(tail(rwr));
    let ovf = head(ovfr);
    let __th_1 = xa_air_h2l_emit(vec![vec![rw, "i64"], vec![ovf, "b1"]], ovf_op, vec![lhs, rhs], None, tail(ovfr));
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ovf, sblk, None, oblk, None, src), __th_1);
    cons(rw, __th_2)
}

/// Lower generic `h.add`/`h.sub`/`h.mul` into an inline fixnum fast path with overflow check and cold
/// runtime fallback (`rt_add2`/`sub2`/`mul2`). A product of two variables passes its operands swapped when only the
/// first has a visible tag witness (xa-air-h2l-mul-untag-b-p), so the body untags the other one.
pub fn xa_air_h2l_emit_gen_arith(info: Val, a_op: Val, b_op: Val, dst: Val, a_fix: Val, b_fix: Val, a_const: Val, b_const: Val, st: Val) -> Val {
    let ovf_op = nth(0, info);
    let rt_lbl = nth(1, info);
    let is_mul = nth(2, info);
    let src = xa_air_h2l_st_src(st);
    let ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
    let wa_op = head(ar);
    let br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar));
    let wb_op = head(br);
    let cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, tail(br));
    let ok_v = head(cr);
    let st1 = tail(cr);
    let bro = xa_air_h2l_fresh_blk(st1);
    let oblk = head(bro);
    let brs = xa_air_h2l_fresh_blk(tail(bro));
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let st2 = if ok_v.is_none() {
        tail(brj)
    } else {
        {
            let brf = xa_air_h2l_fresh_blk(tail(brj));
            let fblk = head(brf);
            let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, fblk, None, sblk, None, src), tail(brf));
            xa_air_h2l_open_blk(fblk, None, None, s0)
        }
    };
    let sw = if al_truthy(&(is_mul)) {
        if a_const.is_none() {
            (if b_const.is_none() { xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st2) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let bdr = xa_air_h2l_emit_gen_arith_body(ovf_op, is_mul, (if al_truthy(&(sw)) { wb_op } else { wa_op }), (if al_truthy(&(sw)) { wa_op } else { wb_op }), a_const, b_const, ok_v.is_none(), oblk, sblk, src, st2);
    let rw = head(bdr);
    let st5 = tail(bdr);
    let st6 = xa_air_h2l_open_blk(oblk, None, None, st5);
    let fvr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", vec![vec![sym("var"), rw]], vec![vec!["tag0", true]], st6);
    let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fvr)], src), tail(fvr));
    let st8 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st7);
    let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rt_lbl], a_op, b_op], st8);
    let st9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st9)
}

/// Lower generic numeric comparisons into an inline fixnum comparison fast path with cold runtime
/// fallback for bignums/f64.
pub fn xa_air_h2l_emit_gen_cmp(info: Val, a_op: Val, b_op: Val, dst: Val, a_fix: Val, b_fix: Val, a_const: Val, b_const: Val, st: Val) -> Val {
    let lcmp = nth(0, info);
    let rt_lbl = nth(1, info);
    let src = xa_air_h2l_st_src(st);
    let ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
    let wa_op = head(ar);
    let br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar));
    let wb_op = head(br);
    let cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, tail(br));
    let ok_v = head(cr);
    let st1 = tail(cr);
    if ok_v.is_none() {
        xa_air_h2l_emit_dst(dst, "b1", lcmp, vec![wa_op, wb_op], None, st1)
    } else {
        let brf = xa_air_h2l_fresh_blk(st1);
        let fblk = head(brf);
        let brs = xa_air_h2l_fresh_blk(tail(brf));
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, fblk, None, sblk, None, src), tail(brj));
        let st3 = xa_air_h2l_open_blk(fblk, None, None, st2);
        let fcr = xa_air_h2l_emit_fresh("b1", lcmp, vec![wa_op, wb_op], st3);
        let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fcr)], src), tail(fcr));
        let st5 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st4);
        let srr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rt_lbl], a_op, b_op], st5);
        let swr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(srr)]], tail(srr));
        let scr = xa_air_h2l_emit_fresh("b1", "l.ne", vec![vec![sym("var"), head(swr)], vec![sym("imm-i"), 7]], tail(swr));
        let st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(scr)], src), tail(scr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "b1", None]], None, st6)
    }
}

/// Emit the chained fast-path guards (fixnum tags, non-zero divisor, and `INT_MIN / -1` overflow) routing
/// edge cases to the runtime fallback.
pub fn xa_air_h2l_emit_gen_divmod_guards(wa_op: Val, wb_op: Val, a_fix: Val, b_fix: Val, a_const: Val, nb: Val, need_tag: Val, need_nz: Val, need_ovf: Val, fblk: Val, sblk: Val, src: Val, st: Val) -> Val {
    let st1 = if (!al_truthy(&(need_tag))) {
        st
    } else {
        {
            let cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, st);
            let ok_v = head(cr);
            if (al_truthy(&(need_nz)) || al_truthy(&(need_ovf))) {
                let br = xa_air_h2l_fresh_blk(tail(cr));
                let nxblk = head(br);
                let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, nxblk, None, sblk, None, src), tail(br));
                xa_air_h2l_open_blk(nxblk, None, None, s0)
            } else {
                xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, fblk, None, sblk, None, src), tail(cr))
            }
        }
    };
    let st2 = if (!al_truthy(&(need_nz))) {
        st1
    } else {
        {
            let nzr = xa_air_h2l_emit_fresh("b1", "l.ne", vec![wb_op, vec![sym("imm-i"), 0]], st1);
            if al_truthy(&(need_ovf)) {
                let br = xa_air_h2l_fresh_blk(tail(nzr));
                let ovblk = head(br);
                let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nzr), ovblk, None, sblk, None, src), tail(br));
                xa_air_h2l_open_blk(ovblk, None, None, s0)
            } else {
                xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nzr), fblk, None, sblk, None, src), tail(nzr))
            }
        }
    };
    if (!al_truthy(&(need_ovf))) {
        st2
    } else if ((!nb.is_none()) && (nb == -1)) {
        let nminr = xa_air_h2l_emit_fresh("b1", "l.ne", vec![wa_op, vec![sym("imm-i"), -9223372036854775808]], st2);
        xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nminr), fblk, None, sblk, None, src), tail(nminr))
    } else {
        let ism1r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![wb_op, vec![sym("imm-i"), -8]], st2);
        let brm = xa_air_h2l_fresh_blk(tail(ism1r));
        let m1blk = head(brm);
        let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ism1r), m1blk, None, fblk, None, src), tail(brm));
        let s1 = xa_air_h2l_open_blk(m1blk, None, vec!["cold"], s0);
        let nminr = xa_air_h2l_emit_fresh("b1", "l.ne", vec![wa_op, vec![sym("imm-i"), -9223372036854775808]], s1);
        xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nminr), fblk, None, sblk, None, src), tail(nminr))
    }
}

/// Lower generic `h.div`/`h.mod` using power-of-two or floored fixnum fast paths with cold
/// `rt_div2`/`rt_mod2` fallback for bignums, zero, or overflow.
pub fn xa_air_h2l_emit_gen_divmod(is_div: Val, a_op: Val, b_op: Val, dst: Val, a_fix: Val, b_fix: Val, a_const: Val, b_const: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let rt_lbl = (if al_truthy(&(is_div)) { "rt_div2" } else { "rt_mod2" });
    let nb = (if b_const.is_none() { None } else { tail(b_const) });
    let p2k = (if nb.is_none() { -1 } else { xa_air_h2l_pow2_exp(nb) });
    let is_pow2_fast = (if (p2k >= 1) { (if al_truthy(&(is_div)) { is_div } else { (p2k <= 28) }) } else { None });
    if ((!nb.is_none()) && (nb == 0)) {
        xa_air_h2l_emit_dst(dst, "val", "call.rt", vec![vec![sym("imm-sym"), rt_lbl], a_op, b_op], None, st)
    } else if al_truthy(&(is_pow2_fast)) {
        let ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
        let wa_op = head(ar);
        let st1 = tail(ar);
        if al_truthy(&(a_fix)) {
            xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, dst, None, st1)
        } else {
            let andr = xa_air_h2l_emit_fresh("i64", "l.and", vec![wa_op, vec![sym("imm-i"), 7]], st1);
            let fxr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(andr)], vec![sym("imm-i"), 0]], tail(andr));
            let brf = xa_air_h2l_fresh_blk(tail(fxr));
            let fblk = head(brf);
            let brs = xa_air_h2l_fresh_blk(tail(brf));
            let sblk = head(brs);
            let brj = xa_air_h2l_fresh_blk(tail(brs));
            let jblk = head(brj);
            let st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(fxr), fblk, None, sblk, None, src), tail(brj));
            let st3 = xa_air_h2l_open_blk(fblk, None, None, st2);
            let rr = xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, None, None, st3);
            let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(rr)], src), tail(rr));
            let st5 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st4);
            let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rt_lbl], a_op, b_op], st5);
            let st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
            xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st6)
        }
    } else {
        let ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
        let wa_op = head(ar);
        let br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar));
        let wb_op = head(br);
        let st1 = tail(br);
        let need_tag = (!(al_truthy(&(a_fix)) && al_truthy(&(b_fix))));
        let need_nz = nb.is_none();
        let need_ovf = ((nb.is_none() || (nb == -1)) && (a_const.is_none() || (tail(a_const) == -1152921504606846976)));
        if ((!al_truthy(&(need_tag))) && (!al_truthy(&(need_nz))) && (!al_truthy(&(need_ovf)))) {
            xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, dst, None, st1)
        } else {
            let brf = xa_air_h2l_fresh_blk(st1);
            let fblk = head(brf);
            let brs = xa_air_h2l_fresh_blk(tail(brf));
            let sblk = head(brs);
            let brj = xa_air_h2l_fresh_blk(tail(brs));
            let jblk = head(brj);
            let st2 = xa_air_h2l_emit_gen_divmod_guards(wa_op, wb_op, a_fix, b_fix, a_const, nb, need_tag, need_nz, need_ovf, fblk, sblk, src, tail(brj));
            let st3 = xa_air_h2l_open_blk(fblk, None, None, st2);
            let rr = xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, None, None, st3);
            let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(rr)], src), tail(rr));
            let st5 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st4);
            let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rt_lbl], a_op, b_op], st5);
            let st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
            xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st6)
        }
    }
}

/// True when terminator `tm` is a B3 cold-sink terminator (`trap`, `unreachable`, or audited `tailcall.rt`).
pub fn xa_air_h2l_b3_sink_term_p(tm: Val) -> Val {
    let top = xa_air_term_op(tm).to_string();
    let targs = xa_air_term_args(tm);
    if ((top == "trap") || (top == "unreachable")) {
        true
    } else if ((top == "tailcall.rt") && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
        xa_air_dual_b3_sink_p(xa_air_v_op_arg1(head(targs)).to_string())
    } else {
        None
    }
}

/// Emit AIR-L `call.rt rt_f64_box` immediately before each audited B3 sink operand whose var is mapped in `f64map`.
pub fn xa_air_h2l_b3_box_args_l(args: Val, f64map: Val, st: Val, pre: Val, acc: Val) -> Val {
    if args.is_none() {
        vec![pre, reverse(acc), st]
    } else {
        let op = head(args);
        if (al_eq(xa_air_v_op_tag(op), sym("var")) && f64map.contains_key(xa_air_v_op_arg1(op))) {
            let rawv = f64map.get(xa_air_v_op_arg1(op));
            let fr = xa_air_h2l_fresh_val(st);
            let bnm = head(fr);
            let bins = xa_air_mk_inst(
                vec![vec![bnm, "val"]],
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_f64_box"], vec![sym("var"), rawv]],
                None,
                None,
                None
            );
            xa_air_h2l_b3_box_args_l(tail(args), f64map, tail(fr), cons(bins, pre), cons(vec![sym("var"), bnm], acc))
        } else {
            xa_air_h2l_b3_box_args_l(tail(args), f64map, st, pre, cons(op, acc))
        }
    }
}

/// Rewrite an AIR-L instruction list `insts` in a cold B3 sink block, placing `rt_f64_box` directly before audited sinks.
pub fn xa_air_h2l_b3_rw_insts_l(insts: Val, f64map: Val, st: Val, acc: Val) -> Val {
    if insts.is_none() {
        cons(reverse(acc), st)
    } else {
        let ins = head(insts);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let is_sink = if (op == "call.rt") {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    xa_air_dual_b3_sink_p(xa_air_v_op_arg1(head(args)).to_string())
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(is_sink))) {
            xa_air_h2l_b3_rw_insts_l(tail(insts), f64map, st, cons(ins, acc))
        } else {
            let br = xa_air_h2l_b3_box_args_l(tail(args), f64map, st, None, None);
            let nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                cons(head(args), nth(1, br)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            let acc1 = (if (nth(0, br)).is_none() { acc } else { xa_append_fast(nth(0, br), acc) });
            xa_air_h2l_b3_rw_insts_l(tail(insts), f64map, nth(2, br), cons(nins, acc1))
        }
    }
}

/// Materialize AIR-L `rt_f64_box` directly before audited B3 sink instructions/terminators in a cold block.
pub fn xa_air_h2l_b3_box_at_sink_l(insts: Val, tm: Val, f64map: Val, st: Val) -> Val {
    let ir = xa_air_h2l_b3_rw_insts_l(insts, f64map, st, None);
    let top = xa_air_term_op(tm).to_string();
    let targs = xa_air_term_args(tm);
    let is_tsink = al_or(
        if (top == "tailcall.rt") {
            if pairp(targs) {
                if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) {
                    xa_air_dual_b3_sink_p(xa_air_v_op_arg1(head(targs)).to_string())
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        },
        || ((top == "trap") && (pairp(targs) && pairp(tail(targs))))
    );
    if (!al_truthy(&(is_tsink))) {
        vec![head(ir), tm, tail(ir)]
    } else {
        let br = xa_air_h2l_b3_box_args_l(tail(targs), f64map, tail(ir), None, None);
        let ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            cons(head(targs), nth(1, br)),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        );
        let ninsts = (if (nth(0, br)).is_none() { head(ir) } else { xa_append_fast(head(ir), reverse(nth(0, br))) });
        vec![ninsts, ntm, nth(2, br)]
    }
}

/// True when block `blk` is a cold block ending in `trap`, `unreachable`, or a `tailcall.rt` to an audited B3 sink.
pub fn xa_air_h2l_b3_sink_blk_p(blk: Val) -> Val {
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
        xa_air_h2l_b3_sink_term_p(xa_air_blk_term(blk))
    } else {
        None
    }
}

/// Emit `h.f64.box` immediately before each audited B3 sink operand in `args` whose var is in `f64-set`.
pub fn xa_air_h2l_b3_box_args(args: Val, f64_set: Val, uid: Val, pre: Val, acc: Val) -> Val {
    if args.is_none() {
        vec![pre, reverse(acc), uid]
    } else {
        let op = head(args);
        if (al_eq(xa_air_v_op_tag(op), sym("var")) && f64_set.contains_key(xa_air_v_op_arg1(op))) {
            let bnm = concat("__b3_box_", uid.to_string());
            let bins = xa_air_mk_inst(vec![vec![bnm, "val"]], "h.f64.box", vec![op], None, None, None);
            xa_air_h2l_b3_box_args(tail(args), f64_set, al_wrap((uid + 1)), cons(bins, pre), cons(vec![sym("var"), bnm], acc))
        } else {
            xa_air_h2l_b3_box_args(tail(args), f64_set, uid, pre, cons(op, acc))
        }
    }
}

/// Rewrite instructions of cold sink block `insts` to materialize `h.f64.box` directly before audited `call.rt` sinks.
pub fn xa_air_h2l_b3_rw_insts(insts: Val, i: Val, n: Val, f64_set: Val, uid: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), uid)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let is_sink = if (op == "call.rt") {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    xa_air_dual_b3_sink_p(xa_air_v_op_arg1(head(args)).to_string())
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(is_sink))) {
            xa_air_h2l_b3_rw_insts(insts, al_wrap((i + 1)), n, f64_set, uid, cons(ins, acc))
        } else {
            let br = xa_air_h2l_b3_box_args(tail(args), f64_set, uid, None, None);
            let nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                cons(head(args), nth(1, br)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            let acc1 = (if (nth(0, br)).is_none() { acc } else { xa_append_fast(nth(0, br), acc) });
            xa_air_h2l_b3_rw_insts(insts, al_wrap((i + 1)), n, f64_set, nth(2, br), cons(nins, acc1))
        }
    }
}

/// Materialize `h.f64.box` immediately before each audited B3 sink use in cold block `blk` (never lifted to block entry).
pub fn xa_air_h2l_b3_box_at_sink(blk: Val, f64_set: Val) -> Val {
    if (!al_truthy(&(xa_air_h2l_b3_sink_blk_p(blk)))) {
        blk
    } else {
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_h2l_b3_rw_insts(insts, 0, insts.len(), f64_set, 0, None);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm).to_string();
        let targs = xa_air_term_args(tm);
        let is_tsink = if (top == "tailcall.rt") {
            if pairp(targs) {
                if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) {
                    xa_air_dual_b3_sink_p(xa_air_v_op_arg1(head(targs)).to_string())
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(is_tsink))) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ir),
                tm,
                xa_air_blk_attrs(blk)
            )
        } else {
            let br = xa_air_h2l_b3_box_args(tail(targs), f64_set, tail(ir), None, None);
            let ntm = xa_air_mk_term(
                xa_air_term_op(tm),
                cons(head(targs), nth(1, br)),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            );
            let ninsts = if (nth(0, br)).is_none() {
                head(ir)
            } else {
                xa_air_list_to_vec(xa_append_fast(xa_air_w13b_vec_to_list(head(ir), 0, head(ir).len(), None), reverse(nth(0, br))))
            };
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                ntm,
                xa_air_blk_attrs(blk)
            )
        }
    }
}

/// True when `l.load` instruction `d` reads root `r` at an immediate offset.
pub fn xa_air_wproof_load_of_p(fi: Val, d: Val, r: Val) -> Val {
    let as_ = xa_air_inst_args(d);
    (
        (xa_air_inst_op(d).to_string() == "l.load") &&
        (
            (xa_list_len(as_) == 3) &&
            (
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                (xa_air_h2l_vs_root(nth(1, as_), fi[3]) == r)
            )
        )
    )
}

/// Atoms on root `r` that dominating guard success edges establish at the site before instruction `i` of block `b`:
/// walking `b`'s dominator chain, every block entered only through the true edge of a guard whose witness origins
/// reach the site kill-free.
pub fn xa_air_wproof_guard_atoms(fi: Val, lvl: Val, r: Val, c: Val, b: Val, i: Val, steps: Val, acc: Val) -> Val {
    if ((!numberp(c)) || (c < 0) || (steps <= 0)) {
        acc
    } else {
        let ps = fi[5].get(c);
        let p = (if (pairp(ps) && tail(ps).is_none()) { head(ps) } else { -1 });
        let term = (if (p < 0) { None } else { xa_air_blk_term(al_vec_ref(fi[1], p)) });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let tr = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
            xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], c)))
        } else {
            None
        };
        let as_ = (if al_eq(tr, true) { xa_air_wproof_cond_atoms(fi, nth(0, targs), r, true) } else { None });
        let ok = (if pairp(as_) { xa_air_wproof_ops_kf_p(fi, lvl, vec![nth(0, targs)], b, i) } else { None });
        let d = fi[7].get(c);
        xa_air_wproof_guard_atoms(fi, lvl, r, (if ((c == 0) || d.is_none() || (d == c)) { -1 } else { d }), b, i, al_wrap((steps - 1)), (if al_truthy(&(ok)) { xa_air_wproof_atoms_union(acc, as_) } else { acc }))
    }
}

/// Facts `acc` plus, for each argument root of `roots` (position `j` on), its raw `shape` atom set: the W1 atoms of a
/// constructor that reaches the site kill-free and the W2 guard atoms, kept when they name a struct symbol.
pub fn xa_air_wproof_shape_raw(fi: Val, roots: Val, lvl: Val, b: Val, i: Val, j: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let r = head(roots);
        let oa = (if stringp(r) { xa_air_wproof_obj_atoms(fi, r) } else { None });
        let w1 = if (pairp(oa) && al_truthy(&(xa_air_wproof_ops_kf_p(fi, lvl, vec![vec![sym("var"), r]], b, i)))) {
            oa
        } else {
            None
        };
        let as_ = (if stringp(r) { xa_air_wproof_guard_atoms(fi, lvl, r, b, b, i, 64, w1) } else { None });
        xa_air_wproof_shape_raw(fi, tail(roots), lvl, b, i, al_wrap((j + 1)), if stringp(xa_air_wproof_atom_tail(as_, "w:")) {
            cons(cons(j, cons("shape", cons("*", as_))), acc)
        } else {
            acc
        })
    }
}

/// `shape` facts of `needs` (`(J . ("shape" S ATOM ...))`) whose atoms one `shape` fact of `have` at the same position
/// contains, consed onto `acc`.
pub fn xa_air_wproof_shape_up(needs: Val, have: Val, acc: Val) -> Val {
    if needs.is_none() {
        acc
    } else if (al_truthy(&(xa_air_wproof_shape_p(tail(head(needs))))) &&
        al_truthy(&(xa_air_wproof_has_atoms_p(head(needs), have)))) {
        xa_air_wproof_shape_up(tail(needs), have, cons(head(needs), acc))
    } else {
        xa_air_wproof_shape_up(tail(needs), have, acc)
    }
}

/// True when a `shape` fact of `have` at the position of `nd` contains every atom of `nd`.
pub fn xa_air_wproof_has_atoms_p(nd: Val, have: Val) -> Val {
    if have.is_none() {
        None
    } else if (pairp(head(have)) &&
        (head(head(have)) == head(nd)) &&
        al_truthy(&(xa_air_wproof_shape_p(tail(head(have))))) &&
        al_truthy(&(xa_air_wproof_atoms_sub_p(tail(tail(tail(nd))), tail(tail(tail(head(have)))))))) {
        true
    } else {
        xa_air_wproof_has_atoms_p(nd, tail(have))
    }
}

/// True when AIR-H function `fn` loads a struct symbol constant (`h.const (sym __struct_...)`), the only functions
/// whose guards can need a `shape` fact.
pub fn xa_air_wproof_struct_fn_p(fn_: Val) -> Val {
    xa_air_wproof_struct_blks_p(xa_air_fn_blocks(fn_), 0)
}

/// Scan of blocks `b..` for xa-air-wproof-struct-fn-p.
pub fn xa_air_wproof_struct_blks_p(blocks: Val, b: Val) -> Val {
    if (b >= blocks.len()) {
        None
    } else if al_truthy(&(xa_air_wproof_struct_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0))) {
        true
    } else {
        xa_air_wproof_struct_blks_p(blocks, al_wrap((b + 1)))
    }
}

/// Scan of instructions `i..` for a struct symbol constant.
pub fn xa_air_wproof_struct_insts_p(insts: Val, i: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if al_truthy(&({
        let x = al_vec_ref(insts, i);
        let a = head(xa_air_inst_args(x));
        if (xa_air_inst_op(x).to_string() == "h.const") {
            if al_eq(xa_air_v_op_tag(a), sym("imm-sym")) {
                string_eq_at(xa_air_v_op_arg1(a).to_string(), 0, "__struct_")
            } else {
                None
            }
        } else {
            None
        }
    })) {
        true
    } else {
        xa_air_wproof_struct_insts_p(insts, al_wrap((i + 1)))
    }
}

/// Map from each function of `fns` whose struct guards test a parameter to its `shape` needs.
pub fn xa_air_wproof_needs_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let ns = if al_truthy(&(xa_air_wproof_struct_fn_p(head(fns)))) {
            xa_air_wproof_shape_needs(head(fns))
        } else {
            None
        };
        xa_air_wproof_needs_map(tail(fns), (if ns.is_none() { acc } else { map_put(acc, xa_air_fn_name(head(fns)), ns) }))
    }
}

/// `shape` facts `(J . ("shape" S ATOM ...))` the struct guards of AIR-H function `fn` test on its parameters: per
/// parameter, the atoms of every guard branch the entry reaches kill-free, when they include a struct symbol word.
pub fn xa_air_wproof_shape_needs(fn_: Val) -> Val {
    xa_air_wproof_needs_ps(xa_air_wproof_h_info(fn_), xa_air_fn_params(fn_), 0, None)
}

/// Needs of the parameters `ps` (position `j` on).
pub fn xa_air_wproof_needs_ps(fi: Val, ps: Val, j: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let as_ = xa_air_wproof_tested_atoms(fi, xa_air_v_param_name(head(ps)), 0, fi[1].len(), None);
        let sy = xa_air_wproof_atom_sym(as_);
        xa_air_wproof_needs_ps(fi, tail(ps), al_wrap((j + 1)), (if sy.is_none() { acc } else { cons(cons(j, cons("shape", cons(sy, as_))), acc) }))
    }
}

/// Struct symbol of the first `w:O:s:S` atom of `as` that names a `__struct_` symbol, else nil.
pub fn xa_air_wproof_atom_sym(as_: Val) -> Val {
    if as_.is_none() {
        None
    } else if (al_truthy(&(string_eq_at(head(as_), 0, "w:"))) &&
        (string_find(head(as_), ":s:__struct_", 0) >= 0)) {
        (&head(as_)[al_wrap((string_find(head(as_), ":s:", 0) + 3))..head(as_).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        xa_air_wproof_atom_sym(tail(as_))
    }
}

/// Atoms on root `r` of the `br` guards of blocks `c..nb-1` that the entry reaches kill-free.
pub fn xa_air_wproof_tested_atoms(fi: Val, r: Val, c: Val, nb: Val, acc: Val) -> Val {
    if (c >= nb) {
        acc
    } else {
        let term = xa_air_blk_term(al_vec_ref(fi[1], c));
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let as_ = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
            xa_air_wproof_cond_atoms(fi, nth(0, targs), r, None)
        } else {
            None
        };
        xa_air_wproof_tested_atoms(fi, r, al_wrap((c + 1)), nb, if (pairp(as_) && al_truthy(&(xa_air_wproof_kf_p(fi, HashMap::new(), 0, -1, c, -1)))) {
            xa_air_wproof_atoms_union(acc, as_)
        } else {
            acc
        })
    }
}

/// Shared guard elision (C3), also called by hook B for `__air_lam_<name>_f64`: in an AIR-H `(wproof-body twin ...)`
/// twin, every struct guard whose atoms a kill-free certified `shape` entry fact of the tested parameter contains is
/// folded to its success edge; any other function and a scanned (certificate-free) definition come back unchanged.
pub fn xa_air_l_worker_drop_guards(fn_: Val) -> Val {
    let efs = if (pairp(fn_) && al_eq(head(fn_), sym("air-fn"))) {
        xa_air_wproof_shape_efs(xa_air_wproof_twin_facts(fn_), None)
    } else {
        None
    };
    if efs.is_none() {
        fn_
    } else {
        let fi = xa_air_wproof_h_info(fn_);
        let r = xa_air_wproof_fold_blks(fi, xa_air_fn_params(fn_), efs, 0, None, None);
        if tail(r).is_none() {
            fn_
        } else {
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_list_to_vec(head(r)),
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                xa_air_fn_attrs(fn_)
            )
        }
    }
}

/// `shape` facts of the entry list `efs`.
pub fn xa_air_wproof_shape_efs(efs: Val, acc: Val) -> Val {
    if efs.is_none() {
        reverse(acc)
    } else if (pairp(head(efs)) && al_truthy(&(xa_air_wproof_shape_p(tail(head(efs)))))) {
        xa_air_wproof_shape_efs(tail(efs), cons(head(efs), acc))
    } else {
        xa_air_wproof_shape_efs(tail(efs), acc)
    }
}

/// `(blocks . changed)` of blocks `b..` with the certified guard branches folded.
pub fn xa_air_wproof_fold_blks(fi: Val, ps: Val, efs: Val, b: Val, acc: Val, ch: Val) -> Val {
    if (b >= fi[1].len()) {
        cons(reverse(acc), ch)
    } else {
        let blk = al_vec_ref(fi[1], b);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let fold = if (!term.is_none()) {
            if (xa_air_term_op(term).to_string() == "br") {
                if (xa_list_len(targs) == 3) {
                    if al_truthy(&(xa_air_wproof_fold_p(fi, ps, efs, nth(0, targs)))) {
                        xa_air_wproof_kf_p(fi, HashMap::new(), 0, -1, b, -1)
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
        xa_air_wproof_fold_blks(fi, ps, efs, al_wrap((b + 1)), cons(
            if al_truthy(&(fold)) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_wproof_drop_is(xa_air_blk_insts(blk), nth(0, targs), fi[1]),
                    xa_air_mk_term("jump", vec![nth(1, targs)], xa_air_term_src(term), xa_air_term_attrs(term)),
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            },
            acc
        ), (if al_truthy(&(ch)) { ch } else { fold }))
    }
}

/// Instructions `insts` without the `h.is` that defines the folded condition `c-op` when nothing else of `blocks` uses
/// it (H2L lowers an `h.is` value to branches that the AIR-L cleanup would otherwise keep alive).
pub fn xa_air_wproof_drop_is(insts: Val, c_op: Val, blocks: Val) -> Val {
    let c = (if al_eq(xa_air_v_op_tag(c_op), sym("var")) { xa_air_v_op_arg1(c_op) } else { None });
    let k = (if c.is_none() { -1 } else { xa_air_wproof_dst_idx(insts, 0, c) });
    if ((k < 0) ||
        (!((xa_air_inst_op(al_vec_ref(insts, k))).to_string() == "h.is")) ||
        (xa_air_wproof_var_uses(blocks, 0, c, 0) > 1)) {
        insts
    } else {
        xa_air_list_to_vec(xa_air_wproof_vec_drop(insts, k, 0, None))
    }
}

/// Elements of `v` from `i` without index `k`, as a list.
pub fn xa_air_wproof_vec_drop(v: Val, k: Val, i: Val, acc: Val) -> Val {
    if (i >= v.len()) {
        reverse(acc)
    } else if (i == k) {
        xa_air_wproof_vec_drop(v, k, al_wrap((i + 1)), acc)
    } else {
        xa_air_wproof_vec_drop(v, k, al_wrap((i + 1)), cons(al_vec_ref(v, i), acc))
    }
}

/// Number of operand occurrences of variable `c` in the instructions and terminators of blocks `b..` (from `n`).
pub fn xa_air_wproof_var_uses(blocks: Val, b: Val, c: Val, n: Val) -> Val {
    if (b >= blocks.len()) {
        n
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let ts = (if term.is_none() { None } else { xa_air_term_args(term) });
        xa_air_wproof_var_uses(blocks, al_wrap((b + 1)), c, xa_air_wproof_tree_uses(vec![ts, xa_air_wproof_triples_insts(xa_air_blk_insts(blk), 0, None)], c, 100000, n))
    }
}

/// Occurrences of the operand `(var c)` in the tree worklist `stk` (at most `k` nodes), added to `n`.
pub fn xa_air_wproof_tree_uses(stk: Val, c: Val, k: Val, n: Val) -> Val {
    if (stk.is_none() || (k <= 0)) {
        n
    } else if (pairp(head(stk)) &&
        al_eq(head(head(stk)), sym("var")) &&
        pairp(tail(head(stk))) &&
        (nth(1, head(stk)) == c)) {
        xa_air_wproof_tree_uses(tail(stk), c, al_wrap((k - 1)), al_wrap((n + 1)))
    } else if pairp(head(stk)) {
        xa_air_wproof_tree_uses(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), c, al_wrap((k - 1)), n)
    } else {
        xa_air_wproof_tree_uses(tail(stk), c, al_wrap((k - 1)), n)
    }
}

/// True when condition `c-op` tests atoms of one entry parameter that its `shape` fact of `efs` contains.
pub fn xa_air_wproof_fold_p(fi: Val, ps: Val, efs: Val, c_op: Val) -> Val {
    if efs.is_none() {
        None
    } else if al_truthy(&({
        let j = head(head(efs));
        let as_ = if (j < xa_list_len(ps)) {
            xa_air_wproof_cond_atoms(fi, c_op, xa_air_v_param_name(nth(j, ps)), None)
        } else {
            None
        };
        (if pairp(as_) { xa_air_wproof_atoms_sub_p(as_, tail(tail(tail(head(efs))))) } else { None })
    })) {
        true
    } else {
        xa_air_wproof_fold_p(fi, ps, tail(efs), c_op)
    }
}

/// True when the AST worklist `stk` holds both a length read (`len`, `vec-len`, `*-vec-len`) and a W1/W2 source
/// (`=`, `*-vec-make`), the shape of every site the certifier can accept.
pub fn xa_air_wproof_ast_scan(stk: Val, l: Val, w: Val, steps: Val) -> Val {
    if (al_truthy(&(l)) && al_truthy(&(w))) {
        true
    } else if (stk.is_none() || (steps <= 0)) {
        None
    } else if pairp(head(stk)) {
        xa_air_wproof_ast_scan(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), l, w, al_wrap((steps - 1)))
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        let s = symbol_to_string(head(stk));
        xa_air_wproof_ast_scan(tail(stk), if al_truthy(&(l)) {
            l
        } else {
            if (s == "len") {
                true
            } else {
                (if (s == "vec-len") { true } else { xa_air_wproof_ends_p(s, "-vec-len") })
            }
        }, if al_truthy(&(w)) {
            w
        } else {
            (if (s == "=") { true } else { xa_air_wproof_ends_p(s, "-vec-make") })
        }, al_wrap((steps - 1)))
    } else {
        xa_air_wproof_ast_scan(tail(stk), l, w, al_wrap((steps - 1)))
    }
}

/// True when the AST worklist `stk` calls a struct constructor (a `make-*` symbol), the W1 source of a `shape` fact.
pub fn xa_air_wproof_ast_mk_p(stk: Val, steps: Val) -> Val {
    if (stk.is_none() || (steps <= 0)) {
        None
    } else if pairp(head(stk)) {
        xa_air_wproof_ast_mk_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), al_wrap((steps - 1)))
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(string_eq_at(symbol_to_string(head(stk)), 0, "make-")))) {
        true
    } else {
        xa_air_wproof_ast_mk_p(tail(stk), al_wrap((steps - 1)))
    }
}

/// True when string `s` ends with `sfx`.
pub fn xa_air_wproof_ends_p(s: Val, sfx: Val) -> Val {
    if (s.len() >= sfx.len()) {
        string_eq_at(s, al_wrap((s.len() - sfx.len())), sfx)
    } else {
        None
    }
}

/// True when some definition named in `names` has a body the scan accepts, or calls a struct constructor (`make-*`,
/// a `shape` W1 source).
pub fn xa_air_wproof_ast_defs_p(names: Val, funs: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let h = xa_sb_get(head(names), funs);
        if (pairp(h) &&
            pairp(tail(h)) &&
            (al_truthy(&(xa_air_wproof_ast_scan(vec![nth(3, tail(h))], None, None, 200000))) ||
                al_truthy(&(xa_air_wproof_ast_mk_p(vec![nth(3, tail(h))], 200000))))) {
            true
        } else {
            xa_air_wproof_ast_defs_p(tail(names), funs)
        }
    }
}

/// Sound over-approximation of "may carry W13-C proposals" that keeps certificate-blind chunk-local workers off: an
/// `-O2` module (twins are `loop-opt` kernels only) with an inter-procedural `bcetbl`, or a definition that both reads
/// a length and compares or constructs one. A false answer can only lose the optimization, never fold a guard.
pub fn xa_air_wproof_module_proposals_p(cmod: Val) -> Val {
    if al_truthy(&(xa_cmod_o2_p(cmod))) {
        if (!xa_lintbl_bce(xa_cmod_lintbl(cmod)).is_none()) {
            true
        } else {
            xa_air_wproof_ast_defs_p(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod))
        }
    } else {
        None
    }
}

/// In-place `!map` predecessor accumulator matching `xa-air-v-add-preds` semantics with zero HAMT node copies.
// !unique: preds_m: !map, -> !map
pub fn xa_air_opt_add_preds_u(b: i64, succs: Val, preds_m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if succs.is_none() {
        preds_m
    } else {
        let s = head(succs);
        xa_air_opt_add_preds_u(b, tail(succs), map_put(preds_m, s, cons(b, preds_m.get(s))))
    }
}

/// In-place `!map` incoming-edge accumulator matching `xa-air-v-add-in-edges` semantics with zero HAMT node copies.
// !unique: in_edges_m: !map, -> !map
pub fn xa_air_opt_add_in_edges_u(b: i64, edges: Val, in_edges_m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if edges.is_none() {
        in_edges_m
    } else {
        let e = head(edges);
        let s = head(e);
        xa_air_opt_add_in_edges_u(b, tail(edges), map_put(in_edges_m, s, cons(cons(b, tail(e)), in_edges_m.get(s))))
    }
}

/// True when any candidate in `cand-map` has >= 2 return values (the only case `xa-air-opt-h-inline-post-slot-facts`
/// queries `fn-fix-m`).
pub fn xa_air_opt_h_mv_cands_p(ks: Val, cand_map: Val) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&({
        let fn_ = cand_map.get(head(ks));
        ((!fn_.is_none()) && pairp(tail(xa_air_fn_rets(fn_))))
    })) {
        true
    } else {
        xa_air_opt_h_mv_cands_p(tail(ks), cand_map)
    }
}

/// Filters `funcs` to multi-return functions (`nrets >= 2`); tailcalls match return arity so 1-return functions never
/// affect multi-return slot fixpoint results.
pub fn xa_air_opt_h_filter_mv_fns(funcs: Val, acc: Val) -> Val {
    if funcs.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(funcs);
        xa_air_opt_h_filter_mv_fns(tail(funcs), (if pairp(tail(xa_air_fn_rets(fn_))) { cons(fn_, acc) } else { acc }))
    }
}

/// Populates dense predecessor vector `pv` from `preds-m` over `0..nb-1`.
// local
// !unique: pv: !vec, -> !vec
fn xa_air_opt_idom_pv_loop(preds_m: Val, b: i64, nb: i64, pv: Vec<Val>) -> Vec<Val> {
    if (b >= nb) {
        pv
    } else {
        xa_air_opt_idom_pv_loop(preds_m, al_wrap((b + 1)), nb, vec_set(pv, b, preds_m.get(b)))
    }
}

/// Single-function `!i64-vec` CHK dominator pass (state-machine arms keep `idv` uniquely owned without borrows).
/// Modes: `0` intersect, `1` merge remaining preds, `2` find first processed pred, `3` next RPO block (single-pred fast path).
// local
// !unique: idv: !i64-vec, -> !i64-vec
fn xa_air_opt_idom_d_step(mode: i64, rpo: Val, pv: Vec<Val>, nb: i64, b: i64, ps: Val, cur: i64, f1: i64, f2: i64, idv: Vec<i64>, rnv: Vec<i64>) -> Vec<i64> {
    if (mode == 0) {
        if (f1 == f2) {
            xa_air_opt_idom_d_step(1, rpo, pv, nb, b, ps, f1, 0, 0, idv, rnv)
        } else if (al_vec_ref(rnv, f1) > al_vec_ref(rnv, f2)) {
            xa_air_opt_idom_d_step(0, rpo, pv, nb, b, ps, cur, al_vec_ref(idv, f1), f2, idv, rnv)
        } else {
            xa_air_opt_idom_d_step(0, rpo, pv, nb, b, ps, cur, f1, al_vec_ref(idv, f2), idv, rnv)
        }
    } else if (mode == 1) {
        if ps.is_none() {
            if (al_vec_ref(idv, b) == cur) {
                xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, idv, rnv)
            } else {
                xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, i64_vec_set(i64_vec_set(idv, b, cur), nb, 1), rnv)
            }
        } else {
            let p = head(ps);
            if (al_vec_ref(idv, p) < 0) {
                xa_air_opt_idom_d_step(1, rpo, pv, nb, b, tail(ps), cur, 0, 0, idv, rnv)
            } else {
                xa_air_opt_idom_d_step(0, rpo, pv, nb, b, tail(ps), cur, p, cur, idv, rnv)
            }
        }
    } else if (mode == 2) {
        if ps.is_none() {
            xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, idv, rnv)
        } else if (al_vec_ref(idv, head(ps)) >= 0) {
            xa_air_opt_idom_d_step(1, rpo, pv, nb, b, tail(ps), head(ps), 0, 0, idv, rnv)
        } else {
            xa_air_opt_idom_d_step(2, rpo, pv, nb, b, tail(ps), 0, 0, 0, idv, rnv)
        }
    } else if rpo.is_none() {
        idv
    } else {
        let nb0 = head(rpo);
        let ps0 = (if (nb0 == 0) { None } else { al_vec_ref(pv, nb0) });
        if ps0.is_none() {
            xa_air_opt_idom_d_step(3, tail(rpo), pv, nb, 0, None, 0, 0, 0, idv, rnv)
        } else if tail(ps0).is_none() {
            let p0 = head(ps0);
            if ((al_vec_ref(idv, p0) < 0) || (al_vec_ref(idv, nb0) == p0)) {
                xa_air_opt_idom_d_step(3, tail(rpo), pv, nb, 0, None, 0, 0, 0, idv, rnv)
            } else {
                xa_air_opt_idom_d_step(3, tail(rpo), pv, nb, 0, None, 0, 0, 0, i64_vec_set(i64_vec_set(idv, nb0, p0), nb, 1), rnv)
            }
        } else {
            xa_air_opt_idom_d_step(2, tail(rpo), pv, nb, nb0, ps0, 0, 0, 0, idv, rnv)
        }
    }
}

/// Converges dense CHK dominators in place over `idv[0..nb)` (slot `nb` is the per-sweep changed flag).
// local
// !unique: idv: !i64-vec, -> !i64-vec
fn xa_air_opt_idom_d_fix(rpo: Val, pv: Vec<Val>, nb: i64, idv: Vec<i64>, rnv: Vec<i64>) -> Vec<i64> {
    let v1: Vec<i64> = xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, i64_vec_set(idv, nb, 0), rnv); // !unique
    if (al_vec_ref(v1, nb) == 0) {
        v1
    } else {
        xa_air_opt_idom_d_fix(rpo, pv, nb, v1, rnv)
    }
}

/// Materializes converged dense `idv` into a `!map` (`b -> idom(b)`) once at the end of dominator computation.
// local
// !unique: m: !map, -> !map
fn xa_air_opt_idom_d_tomap(rpo: Val, idv: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if rpo.is_none() {
        m
    } else {
        let b = head(rpo);
        let d = al_vec_ref(idv, b);
        xa_air_opt_idom_d_tomap(tail(rpo), idv, (if (d >= 0) { map_put(m, b, d) } else { m }))
    }
}

/// Computes the exact Cooper-Harvey-Kennedy immediate-dominator map using dense `!i64-vec` tables for `nb <= dense-cap`.
// !unique: -> !map
pub fn xa_air_opt_idom_dense(rpo: Val, preds_m: Val, nb: i64, rnv: Val) -> HashMap<Val, Val> {
    if rpo.is_none() {
        HashMap::new()
    } else if (tail(rpo).is_none() && (head(rpo) == 0)) {
        map_put(HashMap::new(), 0, 0)
    } else {
        let pv = xa_air_opt_idom_pv_loop(preds_m, 0, nb, xa_air_mk_vec_fill(nb, None));
        let idv: Vec<i64> = xa_air_opt_idom_d_fix(rpo, pv, nb, i64_vec_set(vec![-1; (al_wrap((nb + 1))) as usize], 0, 0), rnv); // !unique
        xa_air_opt_idom_d_tomap(rpo, idv, HashMap::new())
    }
}

/// True when every successor in `ss` has strictly greater RPO rank than `ru`.
// local
fn xa_air_wproof_dag_succs_p(ss: Val, ru: i64, rnv: Vec<i64>) -> bool {
    if ss.is_none() {
        true
    } else if (al_vec_ref(rnv, head(ss)) <= ru) {
        None
    } else {
        xa_air_wproof_dag_succs_p(tail(ss), ru, rnv)
    }
}

/// True when the reachable subgraph of `sm` is a DAG under RPO rank vector `rnv`.
pub fn xa_air_wproof_dag_p(sm: Vec<Val>, rnv: Vec<i64>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        true
    } else {
        let ru = al_vec_ref(rnv, b);
        if ((ru >= 0) && (!(al_truthy(&(xa_air_wproof_dag_succs_p(al_vec_ref(sm, b), ru, rnv)))))) {
            None
        } else {
            xa_air_wproof_dag_p(sm, rnv, al_wrap((b + 1)), nb)
        }
    }
}

/// Analysis record of an AIR-H function with optional RPO and dominators plus slot 11 DAG RPO rank vector.
pub fn xa_air_wproof_h_info_opts(fn_: Val, need_rpo: Val, need_idom: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let valtbl = xa_air_fn_valtbl(fn_);
    let subst = xa_air_wproof_subst_of(fn_);
    let lenof = xa_air_wproof_scan_lenof_blks(blocks, 0, nb, valtbl, subst, HashMap::new());
    let blkidx = xa_air_fn_blkidx(fn_);
    if (nb > xa_air_opt_dense_cap()) {
        let cr = xa_air_opt_blks_cfg_rpo(blocks, blkidx);
        let preds = nth(2, nth(0, cr));
        vec![
            fn_,
            blocks,
            valtbl,
            subst,
            lenof,
            preds,
            nth(1, cr),
            nth(3, cr),
            -1,
            HashMap::new(),
            xa_air_wproof_succs_v(preds, 0, nb, xa_air_mk_vec_fill(nb, None)),
            None
        ]
    } else {
        let has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb);
        let sp = xa_air_opt_pri_loop(blocks, al_wrap((nb - 1)), blkidx, has_hnd, None, HashMap::new());
        let preds = tail(sp);
        let sm = head(sp);
        let rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, sm);
        let rnv = xa_air_opt_rpo_rank(rpo, nb);
        let idom = (if al_truthy(&(need_idom)) { xa_air_opt_idom_dense(rpo, preds, nb, rnv) } else { None });
        let dag_rnv = (if al_truthy(&(xa_air_wproof_dag_p(sm, rnv, 0, nb))) { rnv } else { None });
        vec![
            fn_,
            blocks,
            valtbl,
            subst,
            lenof,
            preds,
            (if al_truthy(&(need_rpo)) { rpo } else { None }),
            idom,
            -1,
            HashMap::new(),
            sm,
            dag_rnv
        ]
    }
}

/// Collect `!map` of function names that load a `__struct_*` constant.
// !unique: acc: !map, -> !map
pub fn xa_air_wproof_struct_set(fns: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        xa_air_wproof_struct_set(tail(fns), if al_truthy(&(xa_air_wproof_struct_fn_p(fn_))) {
            map_put(acc, xa_air_fn_name(fn_), true)
        } else {
            acc
        })
    }
}

/// Role bitmask over `insts[i..n)`: bit 1 call to `names`, bit 2 len-src, bit 4 shape-src, bit 8 call to `sfs-m`/clo.
// local
fn xa_air_wproof_role_insts(insts: Val, i: i64, n: i64, names: Val, sfs_m: Val, has_st: Val, mask: i64) -> i64 {
    if ((i >= n) || (mask == (if al_truthy(&(has_st)) { 15 } else { 3 }))) {
        mask
    } else {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let op0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
        if (c0 == 99) {
            let args = (if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) });
            let is_dir = ((op == "call") || (op == "call.u"));
            let is_clo = ((!al_truthy(&(is_dir))) && (op == "call.clo"));
            let cn = (if al_truthy(&(is_dir)) { xa_air_v_callee_name(args) } else { None });
            let m1 = if ((!((mask & 1) == 0)) ||
                    al_truthy(&(is_clo)) ||
                    (stringp(cn) && al_truthy(&(xa_sb_has_p(cn, names))))) {
                (mask | 1)
            } else {
                mask
            };
            let m2 = if (((m1 & 2) == 0) &&
                    (!al_truthy(&(is_dir))) &&
                    (!al_truthy(&(is_clo))) &&
                    (op == "call.rt") &&
                    pairp(args) &&
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                    al_truthy(&(xa_air_wproof_make_rt_p(xa_air_v_op_arg1(head(args)).to_string())))) {
                (m1 | 2)
            } else {
                m1
            };
            let m4 = if (al_truthy(&(has_st)) &&
                    ((m2 & 8) == 0) &&
                    (al_truthy(&(is_clo)) || (stringp(cn) && sfs_m.contains_key(cn)))) {
                (m2 | 8)
            } else {
                m2
            };
            xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, m4)
        } else if (c0 == 104) {
            let m2 = if (((mask & 2) == 0) && ((op == "h.num.eq") || (op == "h.vec.new"))) {
                (mask | 2)
            } else {
                mask
            };
            let m3 = if (al_truthy(&(has_st)) &&
                    ((m2 & 4) == 0) &&
                    ((op == "h.is") || (op == "h.fx.eq") || (op == "h.eq") || (op == "h.vec.new"))) {
                (m2 | 4)
            } else {
                m2
            };
            xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, m3)
        } else if (al_truthy(&(has_st)) &&
            (c0 == 108) &&
            ((mask & 4) == 0) &&
            ((op == "l.tag") || (op == "l.eq"))) {
            xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, (mask | 4))
        } else {
            xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, mask)
        }
    }
}

/// Role bitmask over blocks `b..nb-1` for Stage-A selective finalization.
// local
fn xa_air_wproof_role_blks(blocks: Val, b: i64, nb: i64, names: Val, sfs_m: Val, has_st: Val, mask: i64) -> i64 {
    if ((b >= nb) || (mask == (if al_truthy(&(has_st)) { 15 } else { 3 }))) {
        mask
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let top = if term.is_none() {
            ""
        } else {
            {
                let o = xa_air_term_op(term);
                if stringp(o) {
                    o
                } else {
                    o.to_string()
                }
            }
        };
        let is_dir = ((top == "tailcall") || (top == "tailcall.u"));
        let cn = (if al_truthy(&(is_dir)) { xa_air_v_callee_name(xa_air_term_args(term)) } else { None });
        let is_clo = (top == "tailcall.clo");
        let m0 = if ((!((mask & 1) == 0)) ||
                al_truthy(&(is_clo)) ||
                (stringp(cn) && al_truthy(&(xa_sb_has_p(cn, names))))) {
            (mask | 1)
        } else {
            mask
        };
        let m1 = if (al_truthy(&(has_st)) &&
                ((m0 & 8) == 0) &&
                (al_truthy(&(is_clo)) || (stringp(cn) && sfs_m.contains_key(cn)))) {
            (m0 | 8)
        } else {
            m0
        };
        let insts = xa_air_blk_insts(blk);
        xa_air_wproof_role_blks(blocks, al_wrap((b + 1)), nb, names, sfs_m, has_st, xa_air_wproof_role_insts(insts, 0, insts.len(), names, sfs_m, has_st, m1))
    }
}

/// Partition `fns` into `(list stage-a-fns wcaller-names sfunc-names)` for Stage-A selective wproof finalization.
pub fn xa_air_wproof_stage_a_split(fns: Val, names: Val, sfs_m: Val, has_st: Val, stg: Val, wcs: Val, sfs: Val) -> Val {
    if fns.is_none() {
        vec![reverse(stg), reverse(wcs), reverse(sfs)]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let role = xa_air_wproof_role_blks(blks, 0, blks.len(), names, sfs_m, has_st, 0);
        let is_wc = (
            ((!((role & 1) == 0)) && (!((role & 2) == 0))) ||
            ((!((role & 8) == 0)) && (!((role & 4) == 0)))
        );
        let is_sf = (if al_truthy(&(has_st)) { sfs_m.contains_key(nm) } else { None });
        xa_air_wproof_stage_a_split(tail(fns), names, sfs_m, has_st, (if (al_truthy(&(is_wc)) || al_truthy(&(is_sf))) { cons(fn_, stg) } else { stg }), (if al_truthy(&(is_wc)) { cons(nm, wcs) } else { wcs }), (if al_truthy(&(is_sf)) { cons(nm, sfs) } else { sfs }))
    }
}

/// True when `insts[i..)` holds a direct `call` or a `call.clo` that AIR-H opt may devirtualize into `call`.
// local
fn xa_air_wproof_has_call_or_clo_p(insts: Val, i: i64) -> bool {
    if (i >= insts.len()) {
        None
    } else {
        let o0 = xa_air_inst_op(al_vec_ref(insts, i));
        let o = (if stringp(o0) { o0 } else { o0.to_string() });
        if ((o == "call") || (o == "call.clo")) {
            true
        } else {
            xa_air_wproof_has_call_or_clo_p(insts, al_wrap((i + 1)))
        }
    }
}

/// True when `blocks[b..)` holds a `loop-header`, a direct `call`, or a devirtualizable `call.clo`.
pub fn xa_air_wproof_has_loop_or_clo_p(blocks: Val, b: i64) -> bool {
    if (b >= blocks.len()) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
        true
    } else if al_truthy(&(xa_air_wproof_has_call_or_clo_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0))) {
        true
    } else {
        xa_air_wproof_has_loop_or_clo_p(blocks, al_wrap((b + 1)))
    }
}

/// Map functions of `fns` by name into `!map` `acc`.
// !unique: acc: !map, -> !map
pub fn xa_air_wproof_fn_map_u(fns: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if fns.is_none() {
        acc
    } else {
        xa_air_wproof_fn_map_u(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))
    }
}

/// Add functions of `fns` by name into persistent map `acc`.
pub fn xa_air_wproof_fn_map_add(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_wproof_fn_map_add(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))
    }
}

/// Collect functions named in `ks` from `fm` that are not yet in `fin-m`, have a free twin name in `fm`, and may satisfy `loop-kernel-p`.
pub fn xa_air_wproof_pick_cands(ks: Val, fm: Val, fin_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        let fn_ = if (fin_m.contains_key(k) || fm.contains_key(xa_air_wproof_twin_name(k))) {
            None
        } else {
            fm.get(k)
        };
        xa_air_wproof_pick_cands(tail(ks), fm, fin_m, if ((!fn_.is_none()) &&
                al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) &&
                al_truthy(&(xa_air_wproof_has_loop_or_clo_p(xa_air_fn_blocks(fn_), 0)))) {
            cons(fn_, acc)
        } else {
            acc
        })
    }
}

/// Drop keys of `ks` whose twin name is already taken in module map `fm0`.
pub fn xa_air_wproof_free_keys(ks: Val, fm0: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_free_keys(tail(ks), fm0, (if fm0.contains_key(xa_air_wproof_twin_name(head(ks))) { acc } else { cons(head(ks), acc) }))
    }
}

/// Replace every function in `fns` whose name appears in `fin-m` with its finalized record, preserving order.
pub fn xa_air_wproof_merge_final(fns: Val, fin_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let hit = fin_m.get(xa_air_fn_name(fn_));
        xa_air_wproof_merge_final(tail(fns), fin_m, cons((if hit.is_none() { fn_ } else { hit }), acc))
    }
}

/// Collect functions in `fns` not yet finalized in `fin-m`, preserving order.
pub fn xa_air_wproof_unfinalized(fns: Val, fin_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        xa_air_wproof_unfinalized(tail(fns), fin_m, (if fin_m.contains_key(xa_air_fn_name(fn_)) { acc } else { cons(fn_, acc) }))
    }
}

/// Look up each name in `ks` inside `fin-m`, preserving order.
pub fn xa_air_wproof_lookup_fns(ks: Val, fin_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let fn_ = fin_m.get(head(ks));
        xa_air_wproof_lookup_fns(tail(ks), fin_m, (if fn_.is_none() { acc } else { cons(fn_, acc) }))
    }
}

/// Extend cached site list `sl-m` (caller -> t) with any twin in `tw` not yet analyzed, returning list `sl`.
pub fn xa_air_wproof_sl_add_twins(ks: Val, fm: Val, nm: Val, sl_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if sl_m.contains_key(k) {
            xa_air_wproof_sl_add_twins(tail(ks), fm, nm, sl_m, acc)
        } else {
            let fn_ = fm.get(k);
            xa_air_wproof_sl_add_twins(tail(ks), fm, nm, map_put(sl_m, k, true), (if fn_.is_none() { acc } else { cons(cons(k, xa_air_wproof_fn_sites(fn_, fm, nm)), acc) }))
        }
    }
}

/// Build `(name -> t)` set of callers already present in site list `sl`.
// !unique: m: !map, -> !map
pub fn xa_air_wproof_sl_keys(sl: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if sl.is_none() {
        m
    } else {
        xa_air_wproof_sl_keys(tail(sl), map_put(m, head(head(sl)), true))
    }
}

/// Distribute `fns` across `nw` load-balanced buckets weighted by block count using uniquely owned `!i64-vec` / `!vec`;
/// `i < nw` scans for the lightest bucket `bi` with weight `bv`, `i = nw` assigns `(car fns)` to `bi` and advances.
// local
// !unique: loads: !i64-vec, bkts: !vec
fn xa_air_wproof_lpt_pack(fns: Val, nw: i64, i: i64, bi: i64, bv: i64, dk: Val, loads: Vec<i64>, bkts: Vec<Val>) -> Val {
    if fns.is_none() {
        xa_air_wproof_lpt_wrap(bkts, 0, nw, dk, None)
    } else if (i < nw) {
        let v = al_vec_ref(loads, i);
        if (v < bv) {
            xa_air_wproof_lpt_pack(fns, nw, al_wrap((i + 1)), i, v, dk, loads, bkts)
        } else {
            xa_air_wproof_lpt_pack(fns, nw, al_wrap((i + 1)), bi, bv, dk, loads, bkts)
        }
    } else {
        let fn_ = head(fns);
        let w = al_wrap((xa_air_fn_blocks(fn_).len() + 1));
        let loads1: Vec<i64> = i64_vec_set(loads, bi, al_wrap((al_vec_ref(loads, bi) + w))); // !unique
        let bkts1: Vec<Val> = vec_set(bkts, bi, cons(fn_, al_vec_ref(bkts, bi))); // !unique
        let rest = tail(fns);
        if rest.is_none() {
            xa_air_wproof_lpt_wrap(bkts1, 0, nw, dk, None)
        } else {
            xa_air_wproof_lpt_pack(rest, nw, 1, 0, loads1[0], dk, loads1, bkts1)
        }
    }
}

/// Wrap non-empty LPT buckets `bkts[i..nw)` into a task vector of `(fns . dk)` pairs.
// local
fn xa_air_wproof_lpt_wrap(bkts: Val, i: i64, nw: i64, dk: Val, acc: Val) -> Val {
    if (i >= nw) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = al_vec_ref(bkts, i);
        xa_air_wproof_lpt_wrap(bkts, al_wrap((i + 1)), nw, dk, (if b.is_none() { acc } else { cons(cons(b, dk), acc) }))
    }
}

/// Insert finalized function lists from worker result vector `res[i..n)` into map `acc`.
// local
fn xa_air_wproof_merge_map_res(res: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_wproof_merge_map_res(res, al_wrap((i + 1)), n, xa_air_wproof_fn_map_add(al_vec_ref(res, i), acc))
    }
}

/// Finalize `fns` in parallel using up to 16 load-balanced buckets and merge results into `acc` (unordered map insert).
pub fn xa_air_wproof_final_h_map(fns: Val, dk: Val, acc: Val) -> Val {
    let n = xa_list_len(fns);
    if (n < 24) {
        xa_air_wproof_fn_map_add(xa_air_wproof_final_loop(fns, dk, None), acc)
    } else {
        let nw = (if (n >= 128) { 16 } else { 8 });
        let tasks = xa_air_wproof_lpt_pack(fns, nw, 1, 0, 0, dk, vec![0; (nw) as usize], if (nw == 16) {
            vec![None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None]
        } else {
            vec![None, None, None, None, None, None, None, None]
        });
        let res = pmap_vec(xa_air_wproof_final_chunk, tasks);
        xa_air_wproof_merge_map_res(res, 0, res.len(), acc)
    }
}

/// Collect twin names in `ks` absent from `sfs-m` whose entry facts in `tw` carry a `shape` fact (W3-propagated shape twins).
// local
// !unique: acc: !map, -> !map
fn xa_air_wproof_tw_extra_shape(ks: Val, tw: Val, sfs_m: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_air_wproof_tw_extra_shape(tail(ks), tw, sfs_m, if ((!sfs_m.contains_key(k)) && al_truthy(&(xa_air_wproof_any_shape_p(tw.get(k))))) {
            map_put(acc, k, true)
        } else {
            acc
        })
    }
}

/// Append site lists for finalized callers in `fns` not yet in `sl-m` that witness a shape fact for a W3 non-`sfs-m` twin in `tsh`.
// local
fn xa_air_wproof_sl_add_sh_loop(fns: Val, fm: Val, nm: Val, tsh: Val, sl_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let k = xa_air_fn_name(fn_);
        if sl_m.contains_key(k) {
            xa_air_wproof_sl_add_sh_loop(tail(fns), fm, nm, tsh, sl_m, acc)
        } else {
            let blks = xa_air_fn_blocks(fn_);
            let role = xa_air_wproof_role_blks(blks, 0, blks.len(), fm, tsh, true, 0);
            xa_air_wproof_sl_add_sh_loop(tail(fns), fm, nm, tsh, sl_m, if ((!((role & 4) == 0)) && (!((role & 8) == 0))) {
                cons(cons(k, xa_air_wproof_fn_sites(fn_, fm, nm)), acc)
            } else {
                acc
            })
        }
    }
}

/// Extend `sl` with any non-`wcs` shape-witness callers of W3 twins that gained a `shape` entry fact without being in `sfs-m`.
pub fn xa_air_wproof_sl_add_extra_shape(fns: Val, fm: Val, nm: Val, tw: Val, sfs_m: Val, sl: Val) -> Val {
    let tsh = xa_air_wproof_tw_extra_shape(map_keys(tw), tw, sfs_m, HashMap::new());
    if (tsh.len() == 0) {
        sl
    } else {
        xa_air_wproof_sl_add_sh_loop(fns, fm, nm, tsh, xa_air_wproof_sl_keys(sl, HashMap::new()), sl)
    }
}

/// True when SSA name `nm` starts with `"l_"` (may collide with H2L fresh names).
// local
fn xa_air_h2l_l_pfx_p(nm: Val) -> bool {
    (stringp(nm) && ((nm.len() >= 2) && ((al_at(nm, 0) == 108) && (al_at(nm, 1) == 95))))
}

/// True when any destination in `dsts` starts with `"l_"`.
// local
fn xa_air_h2l_dsts_l_pfx_p(dsts: Val) -> bool {
    if dsts.is_none() {
        None
    } else if al_truthy(&(xa_air_h2l_l_pfx_p(head(head(dsts))))) {
        true
    } else {
        xa_air_h2l_dsts_l_pfx_p(tail(dsts))
    }
}

/// Fused in-place `!map` H2L metadata seeder over `blocks[0..nb)` (plus `fparams`): populates `subst` and `localf`
/// via `!map` with zero HAMT spine copies and tracks `has-f64` (bit 1), `has-claim` (bit 2), and `has-l-pfx` (bit 4).
// !unique: subst: !map, localf: !map
pub fn xa_air_h2l_seed_blks_u(blocks: Val, b: i64, nb: i64, bparams: Val, insts: Val, i: i64, ni: i64, subst: HashMap<Val, Val>, kind_map: Val, sites: Val, localf: HashMap<Val, Val>, flags: i64, data_map: Val) -> Val {
    if pairp(bparams) {
        let p = head(bparams);
        let pn = head(p);
        let pf = nth(2, p);
        let pk = xa_air_h2l_extract_fact_kind(pf);
        let f1 = (if (((flags & 1) == 0) && (pk == "f64")) { (flags | 1) } else { flags });
        let f2 = if (((f1 & 2) == 0) && pairp(pf) && al_truthy(&(xa_air_wproof_facts_claim_p(pf)))) {
            (f1 | 2)
        } else {
            f1
        };
        let f3 = (if (((f2 & 4) == 0) && al_truthy(&(xa_air_h2l_l_pfx_p(pn)))) { (f2 | 4) } else { f2 });
        xa_air_h2l_seed_blks_u(blocks, b, nb, tail(bparams), insts, i, ni, subst, (if pk.is_none() { kind_map } else { map_put(kind_map, pn, pk) }), sites, localf, f3, data_map)
    } else if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let dsts = (if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) });
        let facts = (if al_truthy(&(isv)) { ins[4] } else { xa_air_inst_facts(ins) });
        let f0 = if (((flags & 2) == 0) && pairp(facts) && al_truthy(&(xa_air_wproof_facts_claim_p(facts)))) {
            (flags | 2)
        } else {
            flags
        };
        if (dsts.is_none() || (!tail(dsts).is_none())) {
            let fl = if (pairp(dsts) && ((f0 & 4) == 0) && al_truthy(&(xa_air_h2l_dsts_l_pfx_p(dsts)))) {
                (f0 | 4)
            } else {
                f0
            };
            xa_air_h2l_seed_blks_u(blocks, b, nb, None, insts, al_wrap((i + 1)), ni, subst, kind_map, sites, localf, fl, data_map)
        } else {
            let dnm = head(head(dsts));
            let op0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            let args = (if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) });
            let ns: HashMap<Val, Val> = (if ((op == "h.refine") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { if al_truthy(&(xa_air_h2l_refine_narrows_p(args, kind_map))) {
                subst
            } else {
                map_put(subst, dnm, xa_air_v_op_arg1(head(args)))
            } } else { (if ((op == "h.check") && pairp(tail(args)) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) { map_put(subst, dnm, xa_air_v_op_arg1(nth(1, args))) } else { subst }) }); // !unique
            let ik = xa_air_h2l_inst_kind(op, args, facts, kind_map, data_map);
            let nkm = (if ik.is_none() { kind_map } else { map_put(kind_map, dnm, ik) });
            let is_unb = (op == "h.f64.unbox");
            let nl: HashMap<Val, Val> = (if al_truthy(&(is_unb)) { map_put(localf, dnm, al_wrap((b - 1))) } else { localf }); // !unique
            let is_fs = xa_air_h2l_f64_site_p(op, args);
            let nsites = (if al_truthy(&(is_fs)) { cons(cons(al_wrap((b - 1)), ins), sites) } else { sites });
            let f1 = if (((f0 & 1) == 0) && (al_truthy(&(is_fs)) || al_truthy(&(is_unb)) || (ik == "f64"))) {
                (f0 | 1)
            } else {
                f0
            };
            let f2 = if (((f1 & 4) == 0) && (dnm.len() >= 2) && (al_at(dnm, 0) == 108) && (al_at(dnm, 1) == 95)) {
                (f1 | 4)
            } else {
                f1
            };
            xa_air_h2l_seed_blks_u(blocks, b, nb, None, insts, al_wrap((i + 1)), ni, ns, nkm, nsites, nl, f2, data_map)
        }
    } else if (b >= nb) {
        vec![
            subst,
            kind_map,
            sites,
            localf,
            (!((flags & 1) == 0)),
            (!((flags & 2) == 0)),
            (!((flags & 4) == 0))
        ]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        xa_air_h2l_seed_blks_u(blocks, al_wrap((b + 1)), nb, xa_air_blk_params(blk), iv, 0, iv.len(), subst, kind_map, sites, localf, flags, data_map)
    }
}

/// In-place `!map` terminator edge recorder matching `xa-air-h2l-rec-edge-args`.
// local
// !unique: emap: !map, -> !map
fn xa_air_h2l_rec_edge_u(ops: Val, b: i64, emap: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ops.is_none() {
        emap
    } else {
        let opnd = head(ops);
        if al_eq(xa_air_v_op_tag(opnd), sym("blk-ref")) {
            let tname = nth(1, opnd);
            xa_air_h2l_rec_edge_u(tail(ops), b, map_put(emap, tname, cons(cons(b, nth(2, opnd)), emap.get(tname))))
        } else if (pairp(opnd) && al_eq(head(opnd), sym("sw-arm"))) {
            xa_air_h2l_rec_edge_u(cons(nth(2, opnd), tail(ops)), b, emap)
        } else {
            xa_air_h2l_rec_edge_u(tail(ops), b, emap)
        }
    }
}

/// In-place `!map` instruction block-ref collector matching `xa-air-h2l-mark-inst-blkrefs`.
// local
// !unique: acc: !map, -> !map
fn xa_air_h2l_mark_refs_u(ops: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        let tag = (if pairp(o) { head(o) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_h2l_mark_refs_u(tail(ops), map_put(acc, head(tail(o)), true))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_h2l_mark_refs_u(cons(nth(2, o), tail(ops)), acc)
        } else {
            xa_air_h2l_mark_refs_u(tail(ops), acc)
        }
    }
}

/// Fused in-place `!map` H2L metadata scanner collecting `((emap . irefs) region cls)` with zero HAMT spine copies.
// !unique: emap: !map, irefs: !map
pub fn xa_air_h2l_scan_meta_u(blocks: Val, b: i64, nb: i64, insts: Val, i: i64, ni: i64, subst: Val, valtbl: Val, emap: HashMap<Val, Val>, irefs: HashMap<Val, Val>, region: Val, cls: Val) -> Val {
    if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let op0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = (if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) });
        let next_refs: HashMap<Val, Val> = xa_air_h2l_mark_refs_u(args, irefs); // !unique
        let next_region = if al_truthy(&(region)) {
            region
        } else {
            (
                (op == "h.arena.enter") ||
                ((op == "h.arena.exit") || ((op == "h.catch.enter") || (op == "h.catch.exit")))
            )
        };
        let next_cls = (if (al_truthy(&(next_region)) || (next_refs.len() > 0)) { sym("none") } else { (if al_eq(cls, sym("fbip")) { cls } else { (if al_truthy(&(xa_air_h2l_vs_fbip_p(op, args))) { sym("fbip") } else { (if (al_eq(cls, sym("none")) &&
            ((!((xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks)).is_none())) ||
                (!((xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks)).is_none())))) { sym("ok") } else { cls }) }) }) });
        xa_air_h2l_scan_meta_u(blocks, b, nb, insts, al_wrap((i + 1)), ni, subst, valtbl, emap, next_refs, next_region, next_cls)
    } else if (b >= nb) {
        vec![cons(emap, irefs), region, cls]
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let iv = xa_air_blk_insts(blk);
        let nemap: HashMap<Val, Val> = (if term.is_none() { emap } else { xa_air_h2l_rec_edge_u(xa_air_term_args(term), b, emap) }); // !unique
        xa_air_h2l_scan_meta_u(blocks, al_wrap((b + 1)), nb, iv, 0, iv.len(), subst, valtbl, nemap, irefs, if al_truthy(&(region)) {
            region
        } else {
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")
        }, cls)
    }
}

/// Clamped fixnum interval constructor `[-10^15, 10^15]` (always safe from 61-bit fixnum overflow).
// local
fn xa_air_r2_mk_iv(lo: i64, hi: i64) -> Val {
    if (numberp(lo) &&
        numberp(hi) &&
        (lo <= hi) &&
        (lo >= -1000000000000000) &&
        (hi <= 1000000000000000)) {
        cons(lo, hi)
    } else {
        None
    }
}

/// Intersect two half-open signed intervals `(lo . hi)` where `nil` means unbounded (`-inf` or `+inf`).
/// Returns `nil` when empty (`lo > hi`); never fabricates finite bounds on unbounded endpoints.
// local
fn xa_air_r2_iv_inter(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        let alo = head(a);
        let ahi = tail(a);
        let blo = head(b);
        let bhi = tail(b);
        let lo = (if alo.is_none() { blo } else { (if blo.is_none() { alo } else { (if (alo > blo) { alo } else { blo }) }) });
        let hi = (if ahi.is_none() { bhi } else { (if bhi.is_none() { ahi } else { (if (ahi < bhi) { ahi } else { bhi }) }) });
        if ((!lo.is_none()) && (!hi.is_none()) && (lo > hi)) {
            None
        } else {
            cons(lo, hi)
        }
    }
}

/// Interval of operand `opnd` under `rng-m` (or nil).
// local
fn xa_air_r2_op_iv(opnd: Val, rng_m: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            xa_air_r2_mk_iv(k, k)
        } else {
            None
        }
    } else if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        rng_m.get(xa_air_v_op_arg1(opnd))
    } else {
        None
    }
}

// local
fn xa_air_r2_iv_bnd_p(iv: Val) -> Val {
    ((!iv.is_none()) && ((!head(iv).is_none()) && (!tail(iv).is_none())))
}

/// Exact interval for a single `i64` instruction under `rng-m` and `vt`.
// local
fn xa_air_r2_inst_iv(op: Val, as_: Val, rng_m: Val, vt: Val) -> Val {
    let na = xa_list_len(as_);
    if ((op == "l.sext") && (na == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let ty = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        if (ty == "i32") {
            cons(-2147483648, 2147483647)
        } else if (ty == "i16") {
            cons(-32768, 32767)
        } else if (ty == "i8") {
            cons(-128, 127)
        } else {
            None
        }
    } else if ((op == "l.zext") && (na == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let ty = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        if (ty == "i32") {
            cons(0, 4294967295)
        } else if (ty == "i16") {
            cons(0, 65535)
        } else if (ty == "i8") {
            cons(0, 255)
        } else if (ty == "b1") {
            cons(0, 1)
        } else {
            None
        }
    } else if ((op == "l.val.bits") && (na == 1) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
        let vn = xa_air_v_op_arg1(nth(0, as_));
        let fs = xa_air_v_val_facts(vn, vt);
        let rg = if al_truthy(&(xa_air_opt_tags_has_p(fs, "fix"))) {
            xa_air_opt_bw_range_fact(fs)
        } else {
            None
        };
        if ((!rg.is_none()) &&
            al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) &&
            al_truthy(&(xa_air_s3_fixnum_p(tail(rg)))) &&
            (head(rg) >= -1000000000000) &&
            (tail(rg) <= 1000000000000)) {
            cons((head(rg) * 8), (tail(rg) * 8))
        } else {
            None
        }
    } else if ((op == "l.and") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        if ((k >= 0) && (k <= 1000000000000000)) {
            cons(0, k)
        } else {
            None
        }
    } else if (((op == "l.rem") || (op == "l.urem")) &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let d = xa_air_v_op_arg1(nth(1, as_));
        let ia = xa_air_r2_op_iv(nth(0, as_), rng_m);
        if ((d >= 1) && (d <= 1073741823)) {
            if ((op == "l.urem") || ((!ia.is_none()) && (!head(ia).is_none()) && (head(ia) >= 0))) {
                cons(0, al_wrap((d - 1)))
            } else {
                cons(al_wrap((1 - d)), al_wrap((d - 1)))
            }
        } else {
            None
        }
    } else if ((op == "l.shl") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        let ia = xa_air_r2_op_iv(nth(0, as_), rng_m);
        if (al_truthy(&(xa_air_r2_iv_bnd_p(ia))) &&
            (k >= 1) &&
            (k <= 10) &&
            (head(ia) >= -100000000000) &&
            (tail(ia) <= 100000000000)) {
            xa_air_r2_mk_iv(al_wrap((head(ia) << (k & 63))), al_wrap((tail(ia) << (k & 63))))
        } else {
            None
        }
    } else if ((op == "l.sar") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        let ia = xa_air_r2_op_iv(nth(0, as_), rng_m);
        if (al_truthy(&(xa_air_r2_iv_bnd_p(ia))) && (k >= 1) && (k <= 30)) {
            cons(xa_air_dp_sar_exact(head(ia), k), xa_air_dp_sar_exact(tail(ia), k))
        } else if ((k >= 33) && (k <= 62)) {
            let h = al_wrap((1 << (al_wrap((63 - k)) & 63)));
            cons(al_wrap((0 - h)), al_wrap((h - 1)))
        } else {
            None
        }
    } else if (((op == "l.add") || (op == "l.sub")) && (na == 2)) {
        let ia = xa_air_r2_op_iv(nth(0, as_), rng_m);
        let ib = xa_air_r2_op_iv(nth(1, as_), rng_m);
        if ((!al_truthy(&(xa_air_r2_iv_bnd_p(ia)))) ||
            (!al_truthy(&(xa_air_r2_iv_bnd_p(ib)))) ||
            (head(ia) < -100000000000000) ||
            (tail(ia) > 100000000000000) ||
            (head(ib) < -100000000000000) ||
            (tail(ib) > 100000000000000)) {
            None
        } else if (op == "l.add") {
            xa_air_r2_mk_iv((head(ia) + head(ib)), (tail(ia) + tail(ib)))
        } else {
            xa_air_r2_mk_iv((head(ia) - tail(ib)), (tail(ia) - head(ib)))
        }
    } else if ((op == "l.select") && (na == 3)) {
        let ia = xa_air_r2_op_iv(nth(1, as_), rng_m);
        let ib = xa_air_r2_op_iv(nth(2, as_), rng_m);
        if ((!al_truthy(&(xa_air_r2_iv_bnd_p(ia)))) || (!al_truthy(&(xa_air_r2_iv_bnd_p(ib))))) {
            None
        } else {
            cons(
                (if (head(ia) < head(ib)) { head(ia) } else { head(ib) }),
                (if (tail(ia) > tail(ib)) { tail(ia) } else { tail(ib) })
            )
        }
    } else {
        None
    }
}

/// Build canonical upper-bound key for `(l.ult x L)` when `L < 2^56` is guaranteed (`len-m` var or small const).
// local
fn xa_air_r2_ult_key(lim: Val, len_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(lim), sym("var")) && len_m.contains_key(xa_air_v_op_arg1(lim))) {
        concat("v:", xa_air_v_op_arg1(lim))
    } else if (al_eq(xa_air_v_op_tag(lim), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lim)))) &&
        (xa_air_v_op_arg1(lim) > 0) &&
        (xa_air_v_op_arg1(lim) < 72057594037927936)) {
        concat("i:", number_to_string(xa_air_v_op_arg1(lim)))
    } else {
        None
    }
}

/// Extract `(base . k)` for `v = (l.add base (i k))` with `0 <= k <= 64`, else `(v . 0)`.
// local
fn xa_air_r2_base_off(v: Val, def_m: Val) -> Val {
    let ins = def_m.get(v);
    if ((!ins.is_none()) && (xa_air_inst_op(ins).to_string() == "l.add")) {
        let as_ = xa_air_inst_args(ins);
        if ((xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 64)) {
            cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        } else {
            cons(v, 0)
        }
    } else {
        cons(v, 0)
    }
}

/// Record `(l.ult v L)` into `(rng-m ult-m win-m)`. Uses half-open `(0 . nil)` when `L` is var or `> 10^15`.
// local
fn xa_air_r2_add_ult(v: Val, lim: Val, len_m: Val, def_m: Val, rng_m: Val, ult_m: Val, win_m: Val) -> Val {
    let lk = xa_air_r2_ult_key(lim, len_m);
    if lk.is_none() {
        vec![rng_m, ult_m, win_m]
    } else {
        let k_hi = if al_eq(xa_air_v_op_tag(lim), sym("imm-i")) {
            {
                let kv = xa_air_v_op_arg1(lim);
                if (kv <= 1000000000000000) {
                    al_wrap((kv - 1))
                } else {
                    None
                }
            }
        } else {
            None
        };
        let iv1 = xa_air_r2_iv_inter(rng_m.get(v), cons(0, k_hi));
        let rm1 = (if iv1.is_none() { rng_m } else { map_put(rng_m, v, iv1) });
        let um1 = map_put(ult_m, concat(v, ":", lk), true);
        let bo = xa_air_r2_base_off(v, def_m);
        let wk = concat(head(bo), ":", lk);
        let dk = tail(bo);
        let old = win_m.get(wk);
        let wm1 = (if old.is_none() { map_put(win_m, wk, cons(dk, dk)) } else { map_put(win_m, wk, cons(
            (if (dk < head(old)) { dk } else { head(old) }),
            (if (dk > tail(old)) { dk } else { tail(old) })
        )) });
        vec![rm1, um1, wm1]
    }
}

/// Refine `(rng-m ult-m win-m)` across a single-predecessor conditional branch edge `p -> b` using exact half-open intervals.
// local
fn xa_air_r2_refine_edge(pblk: Val, bname: Val, len_m: Val, def_m: Val, st: Val) -> Val {
    let rm = nth(0, st);
    let um = nth(1, st);
    let wm = nth(2, st);
    let tm = xa_air_blk_term(pblk);
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        st
    } else {
        let tas = xa_air_term_args(tm);
        if ((xa_list_len(tas) < 3) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))))) {
            st
        } else {
            let tnm = (xa_air_v_op_arg1(nth(1, tas))).to_string();
            let fnm = (xa_air_v_op_arg1(nth(2, tas))).to_string();
            if (tnm == fnm) {
                st
            } else {
                let is_t = (tnm == bname);
                let is_f = (fnm == bname);
                let cins = if (al_truthy(&(is_t)) || al_truthy(&(is_f))) {
                    def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                } else {
                    None
                };
                let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
                let cas = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
                if (!(xa_list_len(cas) == 2)) {
                    st
                } else if (al_truthy(&(is_t)) && (cop == "l.ult") && al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))) {
                    xa_air_r2_add_ult(xa_air_v_op_arg1(nth(0, cas)), nth(1, cas), len_m, def_m, rm, um, wm)
                } else if (al_truthy(&(is_f)) && (cop == "l.ult") && al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))) {
                    let vx = xa_air_v_op_arg1(nth(0, cas));
                    let lim = nth(1, cas);
                    let ivx = rm.get(vx);
                    let lk = xa_air_r2_ult_key(lim, len_m);
                    if ((!lk.is_none()) && (!ivx.is_none()) && (!head(ivx).is_none()) && (head(ivx) >= 0)) {
                        let um1 = map_put(um, concat("ge:", concat(vx, concat(":", lk))), true);
                        let rm1 = if al_eq(xa_air_v_op_tag(lim), sym("imm-i")) {
                            {
                                let ni = xa_air_r2_iv_inter(ivx, cons(xa_air_v_op_arg1(lim), None));
                                if ni.is_none() {
                                    rm
                                } else {
                                    map_put(rm, vx, ni)
                                }
                            }
                        } else {
                            rm
                        };
                        vec![rm1, um1, wm]
                    } else {
                        st
                    }
                } else if (al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                    (xa_air_v_op_arg1(nth(1, cas)) >= -100000000000000) &&
                    (xa_air_v_op_arg1(nth(1, cas)) <= 100000000000000)) {
                    let x = xa_air_v_op_arg1(nth(0, cas));
                    let k = xa_air_v_op_arg1(nth(1, cas));
                    let eff = (if ((al_truthy(&(is_t)) && (cop == "l.ge")) || (al_truthy(&(is_f)) && (cop == "l.lt"))) { cons(k, None) } else { (if ((al_truthy(&(is_t)) && (cop == "l.gt")) || (al_truthy(&(is_f)) && (cop == "l.le"))) { cons((k + 1), None) } else { (if ((al_truthy(&(is_t)) && (cop == "l.le")) || (al_truthy(&(is_f)) && (cop == "l.gt"))) { cons(None, k) } else { (if ((al_truthy(&(is_t)) && (cop == "l.lt")) || (al_truthy(&(is_f)) && (cop == "l.ge"))) { cons(None, (k - 1)) } else { None }) }) }) });
                    let ni = (if eff.is_none() { None } else { xa_air_r2_iv_inter(rm.get(x), eff) });
                    if ni.is_none() {
                        st
                    } else {
                        vec![map_put(rm, x, ni), um, wm]
                    }
                } else {
                    st
                }
            }
        }
    }
}

/// Evaluate a `b1` comparison under `(rm um wm)` with half-open `nil` endpoints; returns `1`, `0`, or `-1` (unknown).
// local
fn xa_air_r2_eval_cmp(op: Val, as_: Val, rm: Val, um: Val, wm: Val, len_m: Val, def_m: Val) -> i64 {
    if (!(xa_list_len(as_) == 2)) {
        -1
    } else {
        let a = nth(0, as_);
        let b = nth(1, as_);
        if (op == "l.ult") {
            let ia = xa_air_r2_op_iv(a, rm);
            let lk = xa_air_r2_ult_key(b, len_m);
            if (al_truthy(&(xa_air_r2_iv_bnd_p(ia))) &&
                al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(b)))) &&
                (xa_air_v_op_arg1(b) > 0) &&
                (head(ia) >= 0) &&
                (tail(ia) < xa_air_v_op_arg1(b))) {
                1
            } else if ((!lk.is_none()) && al_eq(xa_air_v_op_tag(a), sym("var"))) {
                let vx = xa_air_v_op_arg1(a);
                if um.contains_key(concat(vx, ":", lk)) {
                    1
                } else {
                    let ai = def_m.get(vx);
                    let ge_false = if (!ai.is_none()) {
                        if (xa_air_inst_op(ai).to_string() == "l.add") {
                            if (xa_list_len(xa_air_inst_args(ai)) == 2) {
                                {
                                    let x0 = nth(0, xa_air_inst_args(ai));
                                    let x1 = nth(1, xa_air_inst_args(ai));
                                    (
                                        (
                                            (x1 == b) &&
                                            (
                                                al_eq(xa_air_v_op_tag(x0), sym("var")) &&
                                                um.contains_key(concat("ge:", concat(xa_air_v_op_arg1(x0), concat(":", lk))))
                                            )
                                        ) ||
                                        (
                                            (x0 == b) &&
                                            (
                                                al_eq(xa_air_v_op_tag(x1), sym("var")) &&
                                                um.contains_key(concat("ge:", concat(xa_air_v_op_arg1(x1), concat(":", lk))))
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
                    };
                    if al_truthy(&(ge_false)) {
                        0
                    } else {
                        let bo = xa_air_r2_base_off(vx, def_m);
                        let w = wm.get(concat(head(bo), ":", lk));
                        if ((!w.is_none()) && (head(w) == 0) && (tail(bo) >= 0) && (tail(bo) <= tail(w))) {
                            1
                        } else {
                            -1
                        }
                    }
                }
            } else {
                -1
            }
        } else if ((op == "l.lt") || (op == "l.le") || (op == "l.gt") || (op == "l.ge")) {
            let ia = xa_air_r2_op_iv(a, rm);
            let ib = xa_air_r2_op_iv(b, rm);
            if (ia.is_none() || ib.is_none()) {
                -1
            } else {
                let l0 = head(ia);
                let h0 = tail(ia);
                let l1 = head(ib);
                let h1 = tail(ib);
                if (op == "l.lt") {
                    if ((!h0.is_none()) && (!l1.is_none()) && (h0 < l1)) {
                        1
                    } else if ((!l0.is_none()) && (!h1.is_none()) && (l0 >= h1)) {
                        0
                    } else {
                        -1
                    }
                } else if (op == "l.le") {
                    if ((!h0.is_none()) && (!l1.is_none()) && (h0 <= l1)) {
                        1
                    } else if ((!l0.is_none()) && (!h1.is_none()) && (l0 > h1)) {
                        0
                    } else {
                        -1
                    }
                } else if (op == "l.gt") {
                    if ((!l0.is_none()) && (!h1.is_none()) && (l0 > h1)) {
                        1
                    } else if ((!h0.is_none()) && (!l1.is_none()) && (h0 <= l1)) {
                        0
                    } else {
                        -1
                    }
                } else {
                    if ((!l0.is_none()) && (!h1.is_none()) && (l0 >= h1)) {
                        1
                    } else if ((!h0.is_none()) && (!l1.is_none()) && (h0 < l1)) {
                        0
                    } else {
                        -1
                    }
                }
            }
        } else {
            -1
        }
    }
}

/// Rewrite instructions of one block under `(rm um wm)`, updating `rm` with freshly defined intervals.
// local
fn xa_air_r2_dom_insts(insts: Vec<Val>, i: i64, n: i64, rm: Val, um: Val, wm: Val, len_m: Val, def_m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), rm, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let one = (pairp(ds) && tail(ds).is_none());
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        let ev = if (al_truthy(&(one)) && (dty == "b1")) {
            xa_air_r2_eval_cmp(op, as_, rm, um, wm, len_m, def_m)
        } else {
            -1
        };
        if (ev >= 0) {
            let nins = xa_air_mk_inst(
                ds,
                "l.eq",
                if (ev == 1) {
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]]
                } else {
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]]
                },
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r2_dom_insts(insts, al_wrap((i + 1)), n, rm, um, wm, len_m, def_m, vt, cons(nins, acc), true)
        } else {
            let iv = (if (al_truthy(&(one)) && (dty == "i64")) { xa_air_r2_inst_iv(op, as_, rm, vt) } else { None });
            let rm1 = (if iv.is_none() { rm } else { map_put(rm, xa_air_v_dst_name(head(ds)), iv) });
            xa_air_r2_dom_insts(insts, al_wrap((i + 1)), n, rm1, um, wm, len_m, def_m, vt, cons(ins, acc), chg)
        }
    }
}

/// Multi-predecessor `l.ult` parameter intersection (covers Python-style negative-index wrap joins `els_1 + lb_3 -> lb_2(p0)`):
/// if `b` has 1 `i64` param `p0`, is not a loop-header/handler, and EVERY incoming edge `p -> b` comes from the true branch
/// of `(br (l.ult a_j L) (blk-ref b (a_j)) _)` with the exact same upper bound `L` (`len-m` or small const), then `p0 <u L`!
// local
fn xa_air_r2_edge_ult_lim(pblk: Val, bnm: Val, def_m: Val, len_m: Val) -> Val {
    let tm = xa_air_blk_term(pblk);
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        if ((xa_list_len(tas) < 3) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!((xa_air_v_op_arg1(nth(1, tas))).to_string() == bnm)) ||
            (al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                ((xa_air_v_op_arg1(nth(2, tas))).to_string() == bnm))) {
            None
        } else {
            let eargs = nth(2, nth(1, tas));
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            if (pairp(eargs) &&
                tail(eargs).is_none() &&
                (xa_list_len(cas) == 2) &&
                (head(eargs) == nth(0, cas)) &&
                (!((xa_air_r2_ult_key(nth(1, cas), len_m)).is_none()))) {
                nth(1, cas)
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r2_all_preds_ult(ps: Val, blocks: Val, bnm: Val, def_m: Val, len_m: Val, lim: Val) -> Val {
    if ps.is_none() {
        lim
    } else {
        let l1 = xa_air_r2_edge_ult_lim(al_vec_ref(blocks, head(ps)), bnm, def_m, len_m);
        if l1.is_none() {
            None
        } else if lim.is_none() {
            xa_air_r2_all_preds_ult(tail(ps), blocks, bnm, def_m, len_m, l1)
        } else if (l1 == lim) {
            xa_air_r2_all_preds_ult(tail(ps), blocks, bnm, def_m, len_m, lim)
        } else {
            None
        }
    }
}

// local
fn xa_air_r2_refine_multi(blk: Val, b: i64, blocks: Val, preds_m: Val, def_m: Val, len_m: Val, st: Val) -> Val {
    let bps = xa_air_blk_params(blk);
    let ps = preds_m.get(b);
    if (ps.is_none() ||
        (!pairp(bps)) ||
        pairp(tail(bps)) ||
        (!(xa_air_v_param_type(head(bps)).to_string() == "i64")) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header")))) {
        st
    } else {
        let lim = xa_air_r2_all_preds_ult(ps, blocks, xa_air_blk_name(blk).to_string(), def_m, len_m, None);
        if lim.is_none() {
            st
        } else {
            xa_air_r2_add_ult(xa_air_v_param_name(head(bps)), lim, len_m, def_m, nth(0, st), nth(1, st), nth(2, st))
        }
    }
}

/// RPO dominator walk for post-PTW bounds-check & interval folding (resets on handlers & instruction-edge targets).
// local
fn xa_air_r2_dom_walk(rpo: Val, blocks: Val, idom: Val, pred_cnt: Val, preds_m: Val, inst_tgts: Val, len_m: Val, def_m: Val, vt: Val, ex_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        cons(edits, chg)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let is_h = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
            || inst_tgts.contains_key(xa_air_blk_name(blk).to_string())
        );
        let pid = (if ((b == 0) || al_truthy(&(is_h))) { None } else { idom.get(b) });
        let pst = if pid.is_none() {
            vec![HashMap::new(), HashMap::new(), HashMap::new()]
        } else {
            {
                let s = ex_m.get(pid);
                if s.is_none() {
                    vec![HashMap::new(), HashMap::new(), HashMap::new()]
                } else {
                    s
                }
            }
        };
        let st0 = (if ((!pid.is_none()) && (pred_cnt.get(b) == 1)) { xa_air_r2_refine_edge(al_vec_ref(blocks, pid), xa_air_blk_name(blk).to_string(), len_m, def_m, pst) } else { (if ((!pid.is_none()) && (!al_truthy(&(is_h)))) { xa_air_r2_refine_multi(blk, b, blocks, preds_m, def_m, len_m, pst) } else { pst }) });
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_r2_dom_insts(insts, 0, insts.len(), nth(0, st0), nth(1, st0), nth(2, st0), len_m, def_m, vt, None, None);
        let ed1 = if al_truthy(&(nth(2, ir))) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        let ex1 = map_put(ex_m, b, vec![nth(1, ir), nth(1, st0), nth(2, st0)]);
        xa_air_r2_dom_walk(tail(rpo), blocks, idom, pred_cnt, preds_m, inst_tgts, len_m, def_m, vt, ex1, ed1, (if al_truthy(&(chg)) { chg } else { nth(2, ir) }))
    }
}

/// Public entry R2-B1: Post-PTW dominator BCE + multi-pred wrap-join BCE + window-interior BCE + s32/non-neg interval folding.
pub fn xa_air_opt_r2_post_dom_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 2) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blocks, blkidx);
            let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
            let sc = xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
            let preds_m = xa_air_r2u_preds(blocks, 0, nb, blkidx, HashMap::new());
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let wr = xa_air_r2_dom_walk(nth(1, pri), blocks, nth(2, pri), pred_cnt, preds_m, inst_tgts, len_m, nth(0, sc), vt, HashMap::new(), HashMap::new(), None);
            if (!al_truthy(&(tail(wr)))) {
                fn_
            } else {
                let nblks = xa_air_r2_apply_edits(blocks, 0, nb, head(wr), None);
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, nblks))
            }
        }
    }
}

pub fn xa_air_r2_apply_edits(blocks: Vec<Val>, b: i64, nb: i64, edits: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r2_apply_edits(blocks, al_wrap((b + 1)), nb, edits, cons((if edits.contains_key(b) { edits.get(b) } else { al_vec_ref(blocks, b) }), acc))
    }
}

/// R2-B2: Hoist metadata-free constant `(l.trunc (type i8|i16|i32) (imm-i K))` from single-preheader loop bodies into preheader.
// local
fn xa_air_r2_ch_strip(insts: Vec<Val>, i: i64, n: i64, kept: Val, hoisted: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(kept)), reverse(hoisted))
    } else {
        let ins = al_vec_ref(insts, i);
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dty = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        if ((xa_air_inst_op(ins).to_string() == "l.trunc") &&
            (xa_list_len(as_) == 2) &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            ((dty == "i8") || (dty == "i16") || (dty == "i32")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            xa_air_r2_ch_strip(insts, al_wrap((i + 1)), n, kept, cons(ins, hoisted))
        } else {
            xa_air_r2_ch_strip(insts, al_wrap((i + 1)), n, cons(ins, kept), hoisted)
        }
    }
}

// local
fn xa_air_r2_ch_scan(blocks: Vec<Val>, b: i64, nb: i64, idom: Val, pre_m: Val, edits: Val, app_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![edits, app_m, chg]
    } else {
        let pid = idom.get(b);
        let pre = (if pid.is_none() { None } else { pre_m.get(pid) });
        if pre.is_none() {
            xa_air_r2_ch_scan(blocks, al_wrap((b + 1)), nb, idom, pre_m, edits, app_m, chg)
        } else {
            let blk = al_vec_ref(blocks, b);
            let r = xa_air_r2_ch_strip(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), None, None);
            if tail(r).is_none() {
                xa_air_r2_ch_scan(blocks, al_wrap((b + 1)), nb, idom, pre_m, edits, app_m, chg)
            } else {
                let nbk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                );
                xa_air_r2_ch_scan(blocks, al_wrap((b + 1)), nb, idom, pre_m, map_put(edits, b, nbk), map_put(app_m, pre, xa_append_fast(app_m.get(pre), tail(r))), true)
            }
        }
    }
}

// local
fn xa_air_r2_ch_pre_map(blocks: Vec<Val>, b: i64, nb: i64, idom: Val, inst_tgts: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let ok = if (b > 0) {
            if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))) {
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                    (!inst_tgts.contains_key(bn))
                )
            } else {
                None
            }
        } else {
            None
        };
        let pb = (if al_truthy(&(ok)) { idom.get(b) } else { None });
        let ptm = (if pb.is_none() { None } else { xa_air_blk_term(al_vec_ref(blocks, pb)) });
        let p_ok = (
            (!ptm.is_none()) &&
            (
                (xa_air_term_op(ptm).to_string() == "jump") &&
                (
                    pairp(xa_air_term_args(ptm)) &&
                    (xa_air_v_op_arg1(head(xa_air_term_args(ptm))).to_string() == bn)
                )
            )
        );
        xa_air_r2_ch_pre_map(blocks, al_wrap((b + 1)), nb, idom, inst_tgts, (if al_truthy(&(p_ok)) { map_put(m, b, pb) } else { m }))
    }
}

pub fn xa_air_opt_r2_const_hoist_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 3) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let idom = nth(2, xa_air_opt_blks_pri(blocks, blkidx));
            let pre_m = xa_air_r2_ch_pre_map(blocks, 1, nb, idom, xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new()), HashMap::new());
            if (pre_m.len() == 0) {
                fn_
            } else {
                let r = xa_air_r2_ch_scan(blocks, 1, nb, idom, pre_m, HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, r))))) {
                    fn_
                } else {
                    xa_air_opt_rebuild_fn(fn_, xa_air_r2_ch_apply(blocks, 0, nb, nth(0, r), nth(1, r), None))
                }
            }
        }
    }
}

// local
fn xa_air_r2_ch_apply(blocks: Vec<Val>, b: i64, nb: i64, edits: Val, app_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b0 = (if edits.contains_key(b) { edits.get(b) } else { al_vec_ref(blocks, b) });
        let ex = app_m.get(b);
        let b1 = if ex.is_none() {
            b0
        } else {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), None)),
                        ex
                    )
                ),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        };
        xa_air_r2_ch_apply(blocks, al_wrap((b + 1)), nb, edits, app_m, cons(b1, acc))
    }
}

