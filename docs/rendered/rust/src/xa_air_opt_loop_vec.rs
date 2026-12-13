// [Alien pure view (rust) | 195 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when indexed memory op scale `isc` and index `idx` access unit-strided lane `u` of stride `sc`: either
/// untagged IV `u` with scale `sc`, or (for 8-byte lanes on a tagged IV) raw tagged bits `X` with scale 1.
pub fn xa_air_opt_lv_idx_ok_p(idx: Val, isc: Val, sc: i64, iv: Val, fx: Val) -> Val {
    al_or(
        (if (isc == sc) { xa_air_opt_loop_u_p(idx, iv[1], iv[2], fx) } else { None }),
        || if (sc == 8) {
            if al_truthy(&(iv[2])) {
                (if (isc == 1) { xa_air_opt_loop_x_p(idx, iv[1], true, fx) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// True when `op` is a `l.loadx` reading a contiguous unit-indexed element of type `ety`, scale `sc`, offset `off`
/// from an invariant vector/string with kind `kind`, using the loop's IV. Returns the base operand or nil.
pub fn xa_air_opt_lv_loadx_base(ins: Val, ety: Val, sc: i64, off: i64, kind: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let args = xa_air_inst_args(ins);
    if ((op == "l.loadx") &&
        (xa_list_len(args) == 5) &&
        pairp(nth(0, args)) &&
        al_eq(head(nth(0, args)), sym("imm-type")) &&
        ((nth(1, nth(0, args))).to_string() == ety) &&
        (xa_air_opt_loop_imm(nth(4, args)) == off) &&
        al_truthy(&(xa_air_opt_lv_idx_ok_p(nth(2, args), xa_air_opt_loop_imm(nth(3, args)), sc, iv, fx))) &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))) &&
        al_truthy(&(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, args)), fx[2]), kind))) &&
        al_truthy(&(xa_air_opt_loop_inv_p(nth(1, args), lp, fx)))) {
        nth(1, args)
    } else {
        None
    }
}

/// True when operand `a` is `(l.loadx ...)` matching `xa-air-opt-lv-loadx-base`; returns base operand or nil.
pub fn xa_air_opt_lv_loadx_op(a: Val, ety: Val, sc: i64, off: i64, kind: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let ins = (if al_truthy(&(xa_air_opt_licm_var_p(a))) { xa_air_opt_loop_def(nth(1, a), fx) } else { None });
    if ins.is_none() {
        None
    } else {
        xa_air_opt_lv_loadx_base(ins, ety, sc, off, kind, lp, iv, fx)
    }
}

/// True when `a` is an `i64` zero-extension of a contiguous `i8` load from `kind` at offset `off`: returns (base .
/// nil) for untagged `(l.zext i64 b)` or (base . t) for tagged `(l.shl (l.zext i64 b) 3)`, else nil.
pub fn xa_air_opt_lv_byte_op(a: Val, kind: Val, off: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let args = xa_air_opt_loop_def_args(a, fx);
    if ((op == "l.zext") && (xa_list_len(args) == 2)) {
        let b = xa_air_opt_lv_loadx_op(nth(1, args), "i8", 1, off, kind, lp, iv, fx);
        if b.is_none() {
            None
        } else {
            cons(b, None)
        }
    } else if ((op == "l.shl") && (xa_list_len(args) == 2) && (xa_air_opt_loop_imm(nth(1, args)) == 3)) {
        let z = nth(0, args);
        let za = if (xa_air_opt_loop_def_op(z, fx) == "l.zext") {
            xa_air_opt_loop_def_args(z, fx)
        } else {
            None
        };
        let b = if (pairp(za) && (xa_list_len(za) == 2)) {
            xa_air_opt_lv_loadx_op(nth(1, za), "i8", 1, off, kind, lp, iv, fx)
        } else {
            None
        };
        if b.is_none() {
            None
        } else {
            cons(b, true)
        }
    } else {
        None
    }
}

/// Checks that every header parameter of `lp` other than `pidx` and the allowed varying indices `ok-idxs` is loop
/// invariant (passed back unchanged by the latch).
pub fn xa_air_opt_lv_other_inv_p(hps: Val, k: i64, pidx: Val, ok_idxs: Val, lp: Val, fx: Val) -> Val {
    if hps.is_none() {
        true
    } else if ((k == pidx) ||
        al_truthy(&(xa_air_opt_lv_mem_i64_p(k, ok_idxs))) ||
        (nth(k, lp[6]) == vec![sym("var"), nth(0, head(hps))])) {
        xa_air_opt_lv_other_inv_p(tail(hps), al_wrap((k + 1)), pidx, ok_idxs, lp, fx)
    } else {
        None
    }
}

/// True when integer `x` appears in list `xs`.
pub fn xa_air_opt_lv_mem_i64_p(x: i64, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_opt_lv_mem_i64_p(x, tail(xs))
    }
}

/// Replaces element at index `idx` of list `xs` with `val`.
pub fn xa_air_opt_lv_set_nth(xs: Val, idx: i64, val: Val, k: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_lv_set_nth(tail(xs), idx, val, al_wrap((k + 1)), cons((if (k == idx) { val } else { head(xs) }), acc))
    }
}

/// True when `op` is a pure integer/unsigned/float comparison producing `b1`.
pub fn xa_air_opt_lv_cmp_op_p(op: Val) -> Val {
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
                                ((op == "l.ule") || ((op == "l.ugt") || ((op == "l.uge") || (op == "l.fcmp"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when a block contains no calls, allocs, stores, or region/sync ops (pure reads/ALU/comparisons only).
pub fn xa_air_opt_lv_pure_blk_p(blk: Val) -> Val {
    xa_air_opt_lv_pure_insts_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len())
}

/// Tail-recursive instruction scan for xa-air-opt-lv-pure-blk-p.
pub fn xa_air_opt_lv_pure_insts_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        if (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) ||
            al_truthy(&(xa_air_opt_lv_cmp_op_p(op))) ||
            (op == "l.load") ||
            (op == "l.loadx") ||
            (op == "l.mul.ovf")) {
            xa_air_opt_lv_pure_insts_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when every non-cold block in `bids` is pure (no calls, allocs, stores, or region/sync ops).
pub fn xa_air_opt_lv_noncold_pure_p(bids: Val, blocks: Val) -> Val {
    if bids.is_none() {
        true
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        if (al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) ||
            al_truthy(&(xa_air_opt_lv_pure_blk_p(blk)))) {
            xa_air_opt_lv_noncold_pure_p(tail(bids), blocks)
        } else {
            None
        }
    }
}

/// Counts `l.loadx` and `l.storex` instructions in `blk`: returns `(nloads . nstores)`.
pub fn xa_air_opt_lv_mem_counts(insts: Val, i: i64, n: i64, nl: i64, ns: i64) -> Val {
    if (i >= n) {
        cons(nl, ns)
    } else {
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        xa_air_opt_lv_mem_counts(insts, al_wrap((i + 1)), n, (if (op == "l.loadx") { al_wrap((nl + 1)) } else { nl }), (if (op == "l.storex") { al_wrap((ns + 1)) } else { ns }))
    }
}

/// Builds the common vector loop header block `vhdr`: params copied from `H` (plus `extra-ps`), tests `X <= lim_v`,
/// branches to `vbody` or `exit-ref`. Returns `(vhdr-blk vhdr-name h-vars extra-vars xv taken)`.
pub fn xa_air_opt_lv_mk_vhdr(lp: Val, iv: Val, fx: Val, lim_v: Val, extra_ps: Val, vbody_name: Val, exit_ref_fn: Val, taken: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let vn = xa_air_opt_loop_fresh_blk(lp[5], "_vec", 0, fx[1], taken);
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), map_put(taken, vn, true));
    let vps = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvars = xa_air_opt_loop_param_vars(vps, None);
    let evars = xa_air_opt_loop_param_vars(extra_ps, None);
    let ms0 = xa_air_opt_loop_ms(tail(r));
    let ivop = nth(iv[0], hvars);
    let xv = if al_truthy(&(iv[2])) {
        xa_air_opt_loop_emit(ms0, "lv_vx", "i64", "l.val.bits", vec![ivop], fx)
    } else {
        cons(ivop, ms0)
    };
    let cv = xa_air_opt_loop_emit(tail(xv), "lv_vc", "b1", "l.le", vec![head(xv), lim_v], fx);
    let eref = if stringp(exit_ref_fn) {
        vec![sym("blk-ref"), exit_ref_fn, append(hvars, evars)]
    } else {
        vec![sym("blk-ref"), lp[5], hvars]
    };
    let term = xa_air_mk_term("br", vec![head(cv), vec![sym("blk-ref"), vbody_name, None], eref], None, None);
    let blk = xa_air_mk_blk(
        -1,
        vn,
        append(vps, extra_ps),
        xa_air_list_to_vec(reverse(tail(cv)[0])),
        term,
        vec!["loop-header"]
    );
    vec![blk, vn, hvars, evars, head(xv), tail(cv)[1]]
}

/// Emits the common vector preheader range checks (`b0 >= 0`, `lim_v = L - W*step`, `lim_v < L`, `b0 <= lim_v`, `L +
/// step > L`, and `u_hi = untag(L - 1)`): returns `#(conds lim_v ml uhi ms)` or nil.
pub fn xa_air_opt_lv_pre_range(lp: Val, iv: Val, fx: Val, dk: Val, w: i64) -> Val {
    let am = dk[2];
    let pval = iv[2];
    let step = iv[5];
    let wstep = al_wrap((w * step));
    let b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(dk[3]), fx);
    let ml = xa_air_opt_loop_mat(iv[4], lp, fx, am, tail(b0), 0);
    if ml.is_none() {
        None
    } else {
        let c1 = xa_air_opt_loop_emit(tail(ml), "lv_nn", "b1", "l.ge", vec![head(b0), vec![sym("imm-i"), 0]], fx);
        let limv = xa_air_opt_loop_emit(
            tail(c1),
            "lv_vl",
            "i64",
            "l.sub",
            vec![head(ml), vec![sym("imm-i"), wstep]],
            fx
        );
        let c2 = xa_air_opt_loop_emit(tail(limv), "lv_vw", "b1", "l.lt", vec![head(limv), head(ml)], fx);
        let c3 = xa_air_opt_loop_emit(tail(c2), "lv_vt", "b1", "l.le", vec![head(b0), head(limv)], fx);
        let lc = xa_air_opt_loop_emit(
            tail(c3),
            "lv_lc",
            "i64",
            "l.add",
            vec![head(ml), vec![sym("imm-i"), step]],
            fx
        );
        let c4 = xa_air_opt_loop_emit(tail(lc), "lv_nw", "b1", "l.gt", vec![head(lc), head(ml)], fx);
        let lm1 = xa_air_opt_loop_emit(tail(c4), "lv_m1", "i64", "l.sub", vec![head(ml), vec![sym("imm-i"), 1]], fx);
        let uhi = if al_truthy(&(pval)) {
            xa_air_opt_loop_emit(tail(lm1), "lv_uh", "i64", "l.sar", vec![head(lm1), vec![sym("imm-i"), 3]], fx)
        } else {
            lm1
        };
        vec![vec![head(c1), head(c2), head(c3), head(c4)], head(limv), head(ml), head(uhi), tail(uhi)]
    }
}

/// Emits a bounds check `uhi < len(v)` for vector/string `v` (length offset `loff`: 3 for pvec, 6 for string): returns
/// `(cond . state)`.
pub fn xa_air_opt_lv_chk_len(v: Val, loff: i64, uhi: Val, ms: Val, fx: Val) -> Val {
    let ln = xa_air_opt_loop_emit(
        ms,
        "lv_ln",
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], v, vec![sym("imm-i"), loff]],
        fx
    );
    xa_air_opt_loop_emit(tail(ln), "lv_bl", "b1", "l.lt", vec![uhi, head(ln)], fx)
}

/// Emits the vector IV advance `i_v + w*step` (re-tagged if `pval`): returns `(iv-next . state)`.
pub fn xa_air_opt_lv_step_iv(xv: Val, iv: Val, w: i64, ms: Val, fx: Val) -> Val {
    let xn = xa_air_opt_loop_emit(
        ms,
        "lv_vn",
        "i64",
        "l.add",
        vec![xv, vec![sym("imm-i"), al_wrap((w * iv[5]))]],
        fx
    );
    if al_truthy(&(iv[2])) {
        xa_air_opt_loop_emit(tail(xn), "lv_vf", "val", "l.fix.word", vec![head(xn)], fx)
    } else {
        xn
    }
}

/// Emits the byte offset `base_off + idx*sc` for vector load/store (`sc` in 1, 4, 8): returns `(off . state)`.
pub fn xa_air_opt_lv_byte_off(xv: Val, iv: Val, sc: i64, boff: i64, ms: Val, fx: Val) -> Val {
    if (sc == 8) {
        if al_truthy(&(iv[2])) {
            xa_air_opt_loop_emit(ms, "lv_of", "i64", "l.add", vec![xv, vec![sym("imm-i"), boff]], fx)
        } else {
            let sh = xa_air_opt_loop_emit(ms, "lv_sh", "i64", "l.shl", vec![xv, vec![sym("imm-i"), 3]], fx);
            xa_air_opt_loop_emit(
                tail(sh),
                "lv_of",
                "i64",
                "l.add",
                vec![head(sh), vec![sym("imm-i"), boff]],
                fx
            )
        }
    } else if (sc == 4) {
        let s = if al_truthy(&(iv[2])) {
            xa_air_opt_loop_emit(ms, "lv_s4", "i64", "l.sar", vec![xv, vec![sym("imm-i"), 1]], fx)
        } else {
            xa_air_opt_loop_emit(ms, "lv_s4", "i64", "l.shl", vec![xv, vec![sym("imm-i"), 2]], fx)
        };
        xa_air_opt_loop_emit(tail(s), "lv_of", "i64", "l.add", vec![head(s), vec![sym("imm-i"), boff]], fx)
    } else {
        let u = if al_truthy(&(iv[2])) {
            xa_air_opt_loop_emit(ms, "lv_vu", "i64", "l.sar", vec![xv, vec![sym("imm-i"), 3]], fx)
        } else {
            cons(xv, ms)
        };
        xa_air_opt_loop_emit(tail(u), "lv_of", "i64", "l.add", vec![head(u), vec![sym("imm-i"), boff]], fx)
    }
}

/// Resolves a single-predecessor non-header block parameter `(var vn)` inside `lp` to its unique incoming argument.
pub fn xa_air_opt_lv_follow_1pred(op: Val, lp: Val, fx: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_licm_var_p(op)))) {
        op
    } else {
        let vn = nth(1, op);
        let blocks = fx[0];
        let hit = xa_air_opt_lv_find_bparam(lp[2], lp[0], blocks, vn);
        if hit.is_none() {
            op
        } else {
            let arg = xa_air_opt_lv_uniq_edge_arg(lp[2], blocks, head(hit), tail(hit), None);
            if (arg.is_none() || al_eq(arg, sym("many"))) {
                op
            } else {
                arg
            }
        }
    }
}

/// Finds non-header block `(bname . pidx)` defining block param `vn`, or nil.
pub fn xa_air_opt_lv_find_bparam(bids: Val, h: Val, blocks: Val, vn: Val) -> Val {
    if bids.is_none() {
        None
    } else if (head(bids) == h) {
        xa_air_opt_lv_find_bparam(tail(bids), h, blocks, vn)
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let idx = xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0);
        if (idx >= 0) {
            cons(xa_air_blk_name(blk), idx)
        } else {
            xa_air_opt_lv_find_bparam(tail(bids), h, blocks, vn)
        }
    }
}

/// Scans block refs in `bids` targeting `bname` and returns the unique `pidx`-th arg, nil if none, or 'many.
pub fn xa_air_opt_lv_uniq_edge_arg(bids: Val, blocks: Val, bname: Val, pidx: i64, found: Val) -> Val {
    if bids.is_none() {
        found
    } else {
        let r = xa_air_opt_lv_uniq_refs_arg(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), bname, pidx, found);
        if al_eq(r, sym("many")) {
            sym("many")
        } else {
            xa_air_opt_lv_uniq_edge_arg(tail(bids), blocks, bname, pidx, r)
        }
    }
}

/// Scans block refs list for edges targeting `bname` and extracts `pidx`-th arg.
pub fn xa_air_opt_lv_uniq_refs_arg(refs: Val, bname: Val, pidx: i64, found: Val) -> Val {
    if refs.is_none() {
        found
    } else {
        let rf = head(refs);
        if (nth(1, rf) == bname) {
            if (!found.is_none()) {
                sym("many")
            } else {
                xa_air_opt_lv_uniq_refs_arg(tail(refs), bname, pidx, nth(pidx, nth(2, rf)))
            }
        } else {
            xa_air_opt_lv_uniq_refs_arg(tail(refs), bname, pidx, found)
        }
    }
}

/// Matches an `i32-vec` load: untagged `(l.sext i64 (l.loadx i32 ...))` when `tag-p = nil`, or tagged `(l.shl ... 3)`
/// when `tag-p = t`. Returns the base vector operand or nil.
pub fn xa_air_opt_lv_i32_load(a: Val, tag_p: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let s = if al_truthy(&(tag_p)) {
        if ((xa_air_opt_loop_def_op(a, fx) == "l.shl") &&
                (nth(1, xa_air_opt_loop_def_args(a, fx)) == vec![sym("imm-i"), 3])) {
            nth(0, xa_air_opt_loop_def_args(a, fx))
        } else {
            None
        }
    } else {
        a
    };
    if ((!s.is_none()) &&
        (xa_air_opt_loop_def_op(s, fx) == "l.sext") &&
        (xa_list_len(xa_air_opt_loop_def_args(s, fx)) == 2)) {
        xa_air_opt_lv_loadx_op(nth(1, xa_air_opt_loop_def_args(s, fx)), "i32", 4, 11, "i32-vec", lp, iv, fx)
    } else {
        None
    }
}

/// Matches an `f32-vec` load: `(l.cvt.f64.f32 (l.loadx f32 ...))` or direct `(l.loadx f32 ...)`. Returns base or nil.
pub fn xa_air_opt_lv_f32_load(a: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let args = xa_air_opt_loop_def_args(a, fx);
    if ((op == "l.cvt.f64.f32") && (xa_list_len(args) == 1)) {
        xa_air_opt_lv_loadx_op(head(args), "f32", 4, 11, "f32-vec", lp, iv, fx)
    } else {
        xa_air_opt_lv_loadx_op(a, "f32", 4, 11, "f32-vec", lp, iv, fx)
    }
}

/// Extracts lane `k` of a `(vec i32 4)` and sign-extends it to `i64`: returns `(i64-op . state)`.
pub fn xa_air_opt_lv_ext_i32(vop: Val, k: i64, ms: Val, fx: Val) -> Val {
    let e = xa_air_opt_loop_emit(
        ms,
        "lv_e32",
        "i32",
        "v.extract",
        vec![vec![sym("imm-type"), "i32"], vop, vec![sym("imm-i"), k]],
        fx
    );
    xa_air_opt_loop_emit(
        tail(e),
        "lv_sx",
        "i64",
        "l.sext",
        vec![vec![sym("imm-type"), "i64"], head(e)],
        fx
    )
}

/// Reduces all 4 lanes of a `(vec i32 4)` with `l.or` (or `l.add` when `rop = "l.add"`): returns `(i64-op . state)`.
pub fn xa_air_opt_lv_red4_i32(vop: Val, rop: Val, ms: Val, fx: Val) -> Val {
    let e0 = xa_air_opt_lv_ext_i32(vop, 0, ms, fx);
    let e1 = xa_air_opt_lv_ext_i32(vop, 1, tail(e0), fx);
    let e2 = xa_air_opt_lv_ext_i32(vop, 2, tail(e1), fx);
    let e3 = xa_air_opt_lv_ext_i32(vop, 3, tail(e2), fx);
    let r0 = xa_air_opt_loop_emit(tail(e3), "lv_r0", "i64", rop, vec![head(e0), head(e1)], fx);
    let r1 = xa_air_opt_loop_emit(tail(r0), "lv_r1", "i64", rop, vec![head(e2), head(e3)], fx);
    xa_air_opt_loop_emit(tail(r1), "lv_r2", "i64", rop, vec![head(r0), head(r1)], fx)
}

/// Select block `sel-nm` of a dual-width rewrite: `(l.cpu.has (sym avx2-fma))` picks the 256-bit arm `t-nm` or the
/// 128-bit arm `f-nm`; marked `lv-avx2` for xa-air-opt-lv-avx2-strip-fn. Returns (blk . taken).
pub fn xa_air_opt_lv_avx2_sel(sel_nm: Val, t_nm: Val, f_nm: Val, taken: Val, fx: Val) -> Val {
    let e = xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(taken),
        "lv_hx",
        "b1",
        "l.cpu.has",
        vec![vec![sym("imm-sym"), "avx2-fma"]],
        fx
    );
    cons(
        xa_air_mk_blk(
            -1,
            sel_nm,
            None,
            xa_air_list_to_vec(reverse(tail(e)[0])),
            xa_air_mk_term(
                "br",
                vec![head(e), vec![sym("blk-ref"), t_nm, None], vec![sym("blk-ref"), f_nm, None]],
                None,
                None
            ),
            vec!["lv-avx2"]
        ),
        tail(e)[1]
    )
}

/// Exit block `vz-nm` of a 256-bit arm: `v.zeroupper` (no YMM value is live past the loop), then the original loop
/// header `href-nm` with the vector header's own parameters `hvars` (in scope: the header is the only predecessor), so
/// any edge copies run after the upper halves are clean.
pub fn xa_air_opt_lv_avx2_vz(vz_nm: Val, href_nm: Val, hvars: Val) -> Val {
    xa_air_mk_blk(
        -1,
        vz_nm,
        None,
        vec![xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)],
        xa_air_opt_loop_jump(vec![sym("blk-ref"), href_nm, hvars]),
        None
    )
}

/// Vector header block `b` (a `br c body exit`) with its exit edge redirected to the argument-free block `vz-nm`.
pub fn xa_air_opt_lv_avx2_hexit(b: Val, vz_nm: Val) -> Val {
    let ta = xa_air_term_args(xa_air_blk_term(b));
    xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_mk_term("br", vec![nth(0, ta), nth(1, ta), vec![sym("blk-ref"), vz_nm, None]], None, None),
        xa_air_blk_attrs(b)
    )
}

/// Function `fn` (just given a dual-width rewrite) with the `sync` effect bit (128) of its `v.zeroupper` exit added to
/// its declared effects, which must cover every effect its instructions use.
pub fn xa_air_opt_lv_avx2_eff(fn_: Val) -> Val {
    let e = xa_air_fn_effects(fn_);
    xa_air_mk_fn(
        xa_air_fn_name(fn_),
        xa_air_fn_params(fn_),
        xa_air_fn_rets(fn_),
        ((if numberp(e) { e } else { 0 }) | 128),
        xa_air_fn_caps(fn_),
        xa_air_fn_blocks(fn_),
        xa_air_fn_valtbl(fn_),
        xa_air_fn_valord(fn_),
        xa_air_fn_blkidx(fn_),
        xa_air_fn_attrs(fn_)
    )
}

/// True when AIR-L function `fn` holds a dual-width `lv-avx2` select.
pub fn xa_air_opt_lv_avx2_p(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    if vecp(blocks) {
        xa_air_opt_loop_attr_any_p(blocks, 0, blocks.len(), "lv-avx2")
    } else {
        None
    }
}

/// The blocks `b..nb-1` with every `lv-avx2` select `br c A F` replaced by an unmarked `jump F` (its 128-bit arm)
/// keeping its instructions, as a list.
pub fn xa_air_opt_lv_avx2_unsel(blocks: Val, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        xa_air_opt_lv_avx2_unsel(blocks, al_wrap((b + 1)), nb, cons(
            if (al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "lv-avx2"))) &&
                    (!term.is_none()) &&
                    (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
                    (xa_list_len(targs) == 3)) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_opt_loop_jump(nth(2, targs)),
                    None
                )
            } else {
                blk
            },
            acc
        ))
    }
}

/// Function `fn` with every dual-width select statically sent to its 128-bit arm: the 256-bit loops become unreachable
/// and are removed, and so is the dead CPU test. Run by every backend without 256-bit vectors (AArch64, wasm32) before
/// lowering, and by x86-64 when a 256-bit value would not stay in a register. A 256-bit arm still reachable afterwards
/// is a compiler error (fail closed).
pub fn xa_air_opt_lv_avx2_strip_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_lv_avx2_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let rw = xa_air_opt_lv_avx2_names(blocks, 0, nb, HashMap::new());
        let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_air_opt_lv_avx2_unsel(blocks, 0, nb, None))));
        let b1 = xa_air_fn_blocks(f1);
        let n1 = b1.len();
        if al_truthy(&(xa_air_opt_loop_attr_any_p(b1, 0, n1, "lv-avx2"))) {
            panic!("{}", concat("loop-opt: AVX2 select not removable in ", xa_air_fn_name(fn_).to_string()));
        } else {
            xa_air_opt_rebuild_fn(
                f1,
                xa_air_list_to_vec(xa_air_opt_loop_dce_blks(b1, 0, n1, rw, xa_air_pwf_uses(b1, 0, n1, HashMap::new()), None))
            )
        }
    }
}

/// Names of the `lv-avx2` blocks of `b..nb-1` as a set.
pub fn xa_air_opt_lv_avx2_names(blocks: Val, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-avx2"))) {
        xa_air_opt_lv_avx2_names(blocks, al_wrap((b + 1)), nb, map_put(m, xa_air_blk_name(al_vec_ref(blocks, b)), true))
    } else {
        xa_air_opt_lv_avx2_names(blocks, al_wrap((b + 1)), nb, m)
    }
}

/// Matches an accumulator increment block `iblk`: computes `acc + step` (8 for tagged `val`, 1 for `i64`) and jumps to
/// `jname` with that single result. Returns `acc-val-p` (t or nil) or 'no.
pub fn xa_air_opt_lv_beq_inc_p(iblk: Val, jname: Val, acc_nm: Val, acc_val: Val, fx: Val) -> Val {
    let term = xa_air_blk_term(iblk);
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (!(al_truthy(&(xa_air_opt_lv_pure_blk_p(iblk))) &&
        (!term.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "jump") &&
        (xa_list_len(args) == 1) &&
        (nth(1, head(args)) == jname) &&
        (xa_list_len(nth(2, head(args))) == 1))) {
        None
    } else {
        let v = head(nth(2, head(args)));
        let st = xa_air_opt_loop_plain_step(v, acc_nm, acc_val, fx);
        (st == (if al_truthy(&(acc_val)) { 8 } else { 1 }))
    }
}

/// Recognizes a 16-wide byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
pub fn xa_air_opt_lv_match_beq(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let bids = lp[2];
    let tbid = blkidx.get(nth(1, iv[6]));
    let tblk = (if numberp(tbid) { al_vec_ref(blocks, tbid) } else { None });
    let tterm = (if tblk.is_none() { None } else { xa_air_blk_term(tblk) });
    let targs = (if tterm.is_none() { None } else { xa_air_term_args(tterm) });
    if ((xa_list_len(bids) == 2) && numberp(tbid) && (tbid == lp[3])) {
        xa_air_opt_lv_match_beq_sel(lp, iv, fx, tblk, tterm)
    } else if (!((xa_list_len(bids) == 4) &&
        (!tblk.is_none()) &&
        al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk))) &&
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0) == cons(1, 0)) &&
        (!tterm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(tterm)) == "br") &&
        (xa_list_len(targs) == 3) &&
        (xa_air_opt_loop_def_op(nth(0, targs), fx) == "l.eq"))) {
        None
    } else {
        let eqa = xa_air_opt_loop_def_args(nth(0, targs), fx);
        let b0 = xa_air_opt_lv_byte_op(nth(0, eqa), "u8-vec", 11, lp, iv, fx);
        let b1 = (if b0.is_none() { xa_air_opt_lv_byte_op(nth(0, eqa), "string", 14, lp, iv, fx) } else { None });
        let b2 = if (b0.is_none() && b1.is_none()) {
            xa_air_opt_lv_byte_op(nth(1, eqa), "u8-vec", 11, lp, iv, fx)
        } else {
            None
        };
        let b3 = if (b0.is_none() && b1.is_none() && b2.is_none()) {
            xa_air_opt_lv_byte_op(nth(1, eqa), "string", 14, lp, iv, fx)
        } else {
            None
        };
        let bt = (if (!b0.is_none()) { b0 } else { (if (!b1.is_none()) { b1 } else { (if (!b2.is_none()) { b2 } else { b3 }) }) });
        let str_p = ((!b1.is_none()) || (!b3.is_none()));
        let tgt = (if ((!b0.is_none()) || (!b1.is_none())) { nth(1, eqa) } else { nth(0, eqa) });
        let inm = nth(1, nth(1, targs));
        let jnm = nth(1, nth(2, targs));
        let jargs = nth(2, nth(2, targs));
        let ibid = blkidx.get(inm);
        let jbid = blkidx.get(jnm);
        let jblk = (if numberp(jbid) { al_vec_ref(blocks, jbid) } else { None });
        let jps = (if jblk.is_none() { None } else { xa_air_blk_params(jblk) });
        let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
        if (!((!bt.is_none()) &&
            al_truthy(&(xa_air_opt_loop_inv_i64_p(tgt, lp, fx))) &&
            numberp(ibid) &&
            numberp(jbid) &&
            (jbid == lp[3]) &&
            (xa_list_len(jps) == 1) &&
            (xa_air_blk_insts(jblk).len() == 0) &&
            (xa_list_len(jargs) == 1) &&
            al_truthy(&(xa_air_opt_licm_var_p(head(jargs)))))) {
            None
        } else {
            let anm = nth(1, head(jargs));
            let aidx = xa_air_opt_loop_param_idx(hps, anm, 0);
            let aty = (if (aidx >= 0) { nth(1, nth(aidx, hps)) } else { None });
            let aval = (aty == "val");
            if ((aidx >= 0) &&
                (!(aidx == iv[0])) &&
                ((aty == "i64") ||
                    (al_truthy(&(aval)) && al_truthy(&(xa_air_opt_loop_fix_param_p(anm, lp, fx))))) &&
                (nth(aidx, lp[6]) == vec![sym("var"), nth(0, head(jps))]) &&
                al_truthy(&(xa_air_opt_lv_other_inv_p(hps, 0, iv[0], vec![aidx], lp, fx))) &&
                al_truthy(&(xa_air_opt_lv_beq_inc_p(al_vec_ref(blocks, ibid), jnm, anm, aval, fx)))) {
                vec![
                    head(bt),
                    tgt,
                    tail(bt),
                    (if al_truthy(&(str_p)) { 14 } else { 11 }),
                    (if al_truthy(&(str_p)) { 6 } else { 3 }),
                    aidx,
                    aval
                ]
            } else {
                None
            }
        }
    }
}

/// Emits the 16-wide `v16i8` byte-equal-count loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
pub fn xa_air_opt_lv_emit_beq(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 16);
    let msrc = (if pr.is_none() { None } else { xa_air_opt_loop_mat(spec[0], lp, fx, am, pr[4], 0) });
    let mtgt = (if msrc.is_none() { None } else { xa_air_opt_loop_mat(spec[1], lp, fx, am, tail(msrc), 0) });
    if mtgt.is_none() {
        None
    } else {
        let tlow = if al_truthy(&(spec[2])) {
            xa_air_opt_loop_emit(
                tail(mtgt),
                "lv_tl",
                "i64",
                "l.and",
                vec![head(mtgt), vec![sym("imm-i"), 7]],
                fx
            )
        } else {
            cons(None, tail(mtgt))
        };
        let ctag = if al_truthy(&(spec[2])) {
            xa_air_opt_loop_emit(tail(tlow), "lv_tf", "b1", "l.eq", vec![head(tlow), vec![sym("imm-i"), 0]], fx)
        } else {
            cons(None, tail(tlow))
        };
        let tgu = if al_truthy(&(spec[2])) {
            xa_air_opt_loop_emit(
                tail(ctag),
                "lv_tu",
                "i64",
                "l.sar",
                vec![head(mtgt), vec![sym("imm-i"), 3]],
                fx
            )
        } else {
            mtgt
        };
        let ct = xa_air_opt_loop_emit(
            tail(tgu),
            "lv_tb",
            "b1",
            "l.ult",
            vec![head(tgu), vec![sym("imm-i"), 256]],
            fx
        );
        let cl = xa_air_opt_lv_chk_len(head(msrc), spec[4], pr[3], tail(ct), fx);
        let vt = xa_air_opt_loop_emit(
            tail(cl),
            "lv_vt",
            vec![sym("vec"), "i8", 16],
            "v.broadcast",
            vec![vec![sym("imm-type"), vec![sym("vec"), "i8", 16]], head(tgu)],
            fx
        );
        let cs0 = cons(head(ct), cons(head(cl), pr[0]));
        let cs = (if al_truthy(&(spec[2])) { cons(head(ctag), cs0) } else { cs0 });
        let all = xa_air_opt_loop_all(cs, tail(vt), fx);
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tail(all)[1]);
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], None, vb_nm, None, map_put(tail(all)[1], vb_nm, true));
        let vbody = xa_air_opt_lv_beq_body(vb_nm, nth(1, vh), nth(2, vh), nth(4, vh), head(msrc), head(vt), iv, spec, fx, nth(5, vh));
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let dterm = xa_air_mk_term(
            "br",
            vec![head(all), vec![sym("blk-ref"), nth(1, vh), dps], vec![sym("blk-ref"), lp[5], dps]],
            None,
            None
        );
        let dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm);
        cons(
            xa_air_opt_loop_assemble(fn_, fx, lp, HashMap::new(), vec![dblk, nth(0, vh), vbody], dk[0]),
            nth(1, vh)
        )
    }
}

/// Builds the 16-wide `v16i8` loop body block for byte-equal-count.
pub fn xa_air_opt_lv_beq_body(vb_nm: Val, vh_nm: Val, hvars: Val, xv: Val, msrc: Val, vt: Val, iv: Val, spec: Val, fx: Val, taken: Val) -> Val {
    let ms0 = xa_air_opt_loop_ms(taken);
    let u = if al_truthy(&(iv[2])) {
        xa_air_opt_loop_emit(ms0, "lv_vu", "i64", "l.sar", vec![xv, vec![sym("imm-i"), 3]], fx)
    } else {
        cons(xv, ms0)
    };
    let off = xa_air_opt_loop_emit(
        tail(u),
        "lv_vo",
        "i64",
        "l.add",
        vec![head(u), vec![sym("imm-i"), spec[3]]],
        fx
    );
    let ld = xa_air_opt_loop_emit(
        tail(off),
        "lv_vl",
        vec![sym("vec"), "i8", 16],
        "v.load",
        vec![vec![sym("imm-type"), vec![sym("vec"), "i8", 16]], msrc, head(off)],
        fx
    );
    let eq = xa_air_opt_loop_emit(
        tail(ld),
        "lv_ve",
        vec![sym("vec"), "i8", 16],
        "v.cmpeq",
        vec![head(ld), vt],
        fx
    );
    let mk = xa_air_opt_loop_emit(
        tail(eq),
        "lv_vm",
        "i64",
        "v.movemask",
        vec![vec![sym("imm-type"), vec![sym("vec"), "i8", 16]], head(eq)],
        fx
    );
    let pc = xa_air_opt_loop_emit(tail(mk), "lv_vp", "i64", "l.popcnt", vec![head(mk)], fx);
    let aidx = spec[5];
    let av = nth(aidx, hvars);
    let an = if al_truthy(&(spec[6])) {
        {
            let p8 = xa_air_opt_loop_emit(tail(pc), "lv_p8", "i64", "l.shl", vec![head(pc), vec![sym("imm-i"), 3]], fx);
            let ab = xa_air_opt_loop_emit(tail(p8), "lv_ab", "i64", "l.val.bits", vec![av], fx);
            let as_ = xa_air_opt_loop_emit(tail(ab), "lv_as", "i64", "l.add", vec![head(ab), head(p8)], fx);
            xa_air_opt_loop_emit(tail(as_), "lv_af", "val", "l.fix.word", vec![head(as_)], fx)
        }
    } else {
        xa_air_opt_loop_emit(tail(pc), "lv_as", "i64", "l.add", vec![av, head(pc)], fx)
    };
    let in_ = xa_air_opt_lv_step_iv(xv, iv, 16, tail(an), fx);
    let args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None);
    let args2 = xa_air_opt_lv_set_nth(args1, aidx, head(an), 0, None);
    xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, args2]),
        None
    )
}

/// Maps scalar `i64` reduction op to its SIMD vector op, or nil.
pub fn xa_air_opt_lv_red_vop(op: Val) -> Val {
    if (op == "l.add") {
        "v.add"
    } else if (op == "l.xor") {
        "v.xor"
    } else if (op == "l.and") {
        "v.and"
    } else if (op == "l.or") {
        "v.or"
    } else {
        None
    }
}

/// Matches `acc OP elem` (or `elem OP acc`) for a direct reduction where `elem` is either `ld` (`i64`) or `(l.shl ld
/// 3)` (tagged `val`): returns `(rop src acc-idx acc-val)` or nil.
pub fn xa_air_opt_lv_match_red_direct(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let bids = lp[2];
    let tbid = fx[1].get(nth(1, iv[6]));
    let tblk = (if numberp(tbid) { al_vec_ref(blocks, tbid) } else { None });
    let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
    if (!((xa_list_len(bids) == 2) &&
        numberp(tbid) &&
        (tbid == lp[3]) &&
        al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk))) &&
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0) == cons(1, 0)))) {
        None
    } else {
        xa_air_opt_lv_find_red_param(hps, 0, lp, iv, fx, None)
    }
}

/// Finds the unique non-IV varying header parameter that reduces an `i64-vec` load via `add`/`xor`/`and`/`or`.
pub fn xa_air_opt_lv_find_red_param(hps: Val, k: i64, lp: Val, iv: Val, fx: Val, chk61_src: Val) -> Val {
    if hps.is_none() {
        None
    } else {
        let p = head(hps);
        let pn = nth(0, p);
        let pty = nth(1, p);
        let la = nth(k, lp[6]);
        if ((k == iv[0]) || (la == vec![sym("var"), pn])) {
            xa_air_opt_lv_find_red_param(tail(hps), al_wrap((k + 1)), lp, iv, fx, chk61_src)
        } else {
            let aval = (pty == "val");
            let w = (if (al_truthy(&(aval)) && (xa_air_opt_loop_def_op(la, fx) == "l.fix.word")) { head(xa_air_opt_loop_def_args(la, fx)) } else { (if (pty == "i64") { la } else { None }) });
            let rop = (if w.is_none() { None } else { xa_air_opt_loop_def_op(w, fx) });
            let wa = (if rop.is_none() { None } else { xa_air_opt_loop_def_args(w, fx) });
            let hps0 = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
            if (!((!xa_air_opt_lv_red_vop(rop).is_none()) &&
                (xa_list_len(wa) == 2) &&
                ((!al_truthy(&(aval))) || al_truthy(&(xa_air_opt_loop_fix_param_p(pn, lp, fx)))) &&
                al_truthy(&(xa_air_opt_lv_other_inv_p(hps0, 0, iv[0], vec![k], lp, fx))))) {
                None
            } else {
                let a0 = nth(0, wa);
                let a1 = nth(1, wa);
                let o0 = xa_air_opt_loop_x_p(a0, pn, aval, fx);
                let o1 = xa_air_opt_loop_x_p(a1, pn, aval, fx);
                let eop = (if al_truthy(&(o0)) { a1 } else { (if al_truthy(&(o1)) { a0 } else { None }) });
                if eop.is_none() {
                    None
                } else if (!chk61_src.is_none()) {
                    if (al_truthy(&(aval)) && (eop == nth(1, chk61_src))) {
                        vec![nth(0, chk61_src), rop, k, aval, true]
                    } else {
                        None
                    }
                } else {
                    let el = if al_truthy(&(aval)) {
                        if ((xa_air_opt_loop_def_op(eop, fx) == "l.shl") &&
                                (nth(1, xa_air_opt_loop_def_args(eop, fx)) == vec![sym("imm-i"), 3])) {
                            nth(0, xa_air_opt_loop_def_args(eop, fx))
                        } else {
                            None
                        }
                    } else {
                        eop
                    };
                    let src = if el.is_none() {
                        None
                    } else {
                        xa_air_opt_lv_loadx_op(el, "i64", 8, 11, "i64-vec", lp, iv, fx)
                    };
                    if src.is_none() {
                        None
                    } else {
                        vec![src, rop, k, aval, None]
                    }
                }
            }
        }
    }
}

/// True when `cond-op` is `(l.eq (l.and rvar 7) 0)` (fixnum low-tag check).
pub fn xa_air_opt_lv_fix_tag_cond_p(cond_op: Val, rvar: Val, fx: Val) -> Val {
    if (!(xa_air_opt_loop_def_op(cond_op, fx) == "l.eq")) {
        None
    } else {
        let ea = xa_air_opt_loop_def_args(cond_op, fx);
        let m = (if (nth(1, ea) == vec![sym("imm-i"), 0]) { nth(0, ea) } else { (if (nth(0, ea) == vec![sym("imm-i"), 0]) { nth(1, ea) } else { None }) });
        let ma = if ((!m.is_none()) && (xa_air_opt_loop_def_op(m, fx) == "l.and")) {
            xa_air_opt_loop_def_args(m, fx)
        } else {
            None
        };
        (
            (!ma.is_none()) &&
            (
                ((nth(0, ma) == rvar) && (nth(1, ma) == vec![sym("imm-i"), 7])) ||
                ((nth(1, ma) == rvar) && (nth(0, ma) == vec![sym("imm-i"), 7]))
            )
        )
    }
}

/// Parses the 61-bit fixnum range branch `targs` of an `i64-vec-ref` load block: either the `l.mul.ovf ld 8` form
/// (`(br ov cold ok)`) or the `l.eq (l.sar (l.shl ld 3) 3) ld` form (`(br ok ok cold)`). Returns `(src sh-op okb slb)`
/// or nil.
pub fn xa_air_opt_lv_chk61_branch(targs: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let blkidx = fx[1];
    let c = nth(0, targs);
    let cop = xa_air_opt_loop_def_op(c, fx);
    if (cop == "l.mul.ovf") {
        let cins = xa_air_opt_loop_def(nth(1, c), fx);
        let ca = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
        let ds = (if cins.is_none() { None } else { xa_air_inst_dsts(cins) });
        let ld_op = if ((xa_list_len(ca) == 2) &&
                (xa_list_len(ds) == 2) &&
                (nth(0, nth(1, ds)) == nth(1, c)) &&
                (xa_air_opt_loop_imm(nth(1, ca)) == 8)) {
            nth(0, ca)
        } else {
            None
        };
        let src = if ld_op.is_none() {
            None
        } else {
            xa_air_opt_lv_loadx_op(ld_op, "i64", 8, 11, "i64-vec", lp, iv, fx)
        };
        if src.is_none() {
            None
        } else {
            vec![
                src,
                vec![sym("var"), nth(0, nth(0, ds))],
                blkidx.get(nth(1, nth(2, targs))),
                blkidx.get(nth(1, nth(1, targs)))
            ]
        }
    } else if (cop == "l.eq") {
        let eqa = xa_air_opt_loop_def_args(c, fx);
        let sar_op = nth(0, eqa);
        let ld_op = nth(1, eqa);
        let sh_op = if ((xa_air_opt_loop_def_op(sar_op, fx) == "l.sar") &&
                (nth(1, xa_air_opt_loop_def_args(sar_op, fx)) == vec![sym("imm-i"), 3])) {
            nth(0, xa_air_opt_loop_def_args(sar_op, fx))
        } else {
            None
        };
        let src = if ((!sh_op.is_none()) &&
                (xa_air_opt_loop_def_op(sh_op, fx) == "l.shl") &&
                (nth(1, xa_air_opt_loop_def_args(sh_op, fx)) == vec![sym("imm-i"), 3]) &&
                (nth(0, xa_air_opt_loop_def_args(sh_op, fx)) == ld_op)) {
            xa_air_opt_lv_loadx_op(ld_op, "i64", 8, 11, "i64-vec", lp, iv, fx)
        } else {
            None
        };
        if src.is_none() {
            None
        } else {
            vec![src, sh_op, blkidx.get(nth(1, nth(1, targs))), blkidx.get(nth(1, nth(2, targs)))]
        }
    } else {
        None
    }
}

/// Recognizes a user-level `i64-vec-ref` reduction with the 61-bit fixnum check (either the 6-block returning-call
/// form `lb_3`/`lb_0`/`lb_1`/`lb_4`/`lb_5` or the 3-block direct-trap form): returns `#(src rop acc-idx t t)` or nil.
pub fn xa_air_opt_lv_match_red_chk61(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let nb = xa_list_len(lp[2]);
    let tbid = blkidx.get(nth(1, iv[6]));
    let tblk = (if numberp(tbid) { al_vec_ref(blocks, tbid) } else { None });
    let tterm = (if tblk.is_none() { None } else { xa_air_blk_term(tblk) });
    let targs = (if tterm.is_none() { None } else { xa_air_term_args(tterm) });
    let br61 = if (((nb == 6) || (nb == 3)) &&
            (!tblk.is_none()) &&
            al_truthy(&(xa_air_opt_lv_noncold_pure_p(lp[2], blocks))) &&
            (xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0) == cons(1, 0)) &&
            (!tterm.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(tterm)) == "br")) {
        xa_air_opt_lv_chk61_branch(targs, lp, iv, fx)
    } else {
        None
    };
    if br61.is_none() {
        None
    } else {
        let src = nth(0, br61);
        let sh_op = nth(1, br61);
        let okb = nth(2, br61);
        let slb = nth(3, br61);
        let lbid = lp[3];
        let lblk = al_vec_ref(blocks, lbid);
        if (!((!src.is_none()) &&
            numberp(okb) &&
            numberp(slb) &&
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, slb)), "cold"))))) {
            None
        } else if ((nb == 3) && (okb == lbid) && al_truthy(&(xa_air_opt_lv_trap_blk_p(slb, blocks)))) {
            xa_air_opt_lv_find_red_param(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0, lp, iv, fx, vec![src, sh_op])
        } else if (!(nb == 6)) {
            None
        } else {
            let okt = xa_air_blk_term(al_vec_ref(blocks, okb));
            let ok_ref = if ((!okt.is_none()) &&
                    (xa_air_opt_licm_opstr(xa_air_term_op(okt)) == "jump") &&
                    (xa_list_len(xa_air_term_args(okt)) == 1)) {
                head(xa_air_term_args(okt))
            } else {
                None
            };
            let ok_arg = if ((!ok_ref.is_none()) && (xa_list_len(nth(2, ok_ref)) == 1)) {
                head(nth(2, ok_ref))
            } else {
                None
            };
            let ok_box_p = (
                (!ok_arg.is_none()) &&
                (
                    (xa_air_opt_loop_def_op(ok_arg, fx) == "l.fix.word") &&
                    (xa_air_opt_loop_def_args(ok_arg, fx) == vec![sh_op])
                )
            );
            let jbid = (if al_truthy(&(ok_box_p)) { blkidx.get(nth(1, ok_ref)) } else { None });
            let jblk = (if numberp(jbid) { al_vec_ref(blocks, jbid) } else { None });
            let jps = (if jblk.is_none() { None } else { xa_air_blk_params(jblk) });
            let jterm = (if jblk.is_none() { None } else { xa_air_blk_term(jblk) });
            let jargs = (if jterm.is_none() { None } else { xa_air_term_args(jterm) });
            if (!((!jblk.is_none()) &&
                (xa_list_len(jps) == 1) &&
                (!jterm.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(jterm)) == "br") &&
                (nth(1, nth(1, jargs)) == xa_air_blk_name(lblk)) &&
                al_truthy(&(xa_air_opt_lv_trap_blk_p(blkidx.get(nth(1, nth(2, jargs))), blocks))))) {
                None
            } else {
                let rvar = xa_air_opt_lv_find_val_bits(xa_air_blk_insts(jblk), 0, xa_air_blk_insts(jblk).len(), nth(0, head(jps)));
                if (rvar.is_none() || (!(al_truthy(&(xa_air_opt_lv_fix_tag_cond_p(nth(0, jargs), rvar, fx)))))) {
                    None
                } else {
                    xa_air_opt_lv_find_red_param(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0, lp, iv, fx, vec![src, rvar])
                }
            }
        }
    }
}

/// True when block id `bid` is a cold trap block (single `trap` terminator, no instructions).
pub fn xa_air_opt_lv_trap_blk_p(bid: Val, blocks: Val) -> Val {
    if (!numberp(bid)) {
        None
    } else {
        let blk = al_vec_ref(blocks, bid);
        let term = xa_air_blk_term(blk);
        (
            (xa_air_blk_insts(blk).len() == 0) &&
            ((!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "trap"))
        )
    }
}

/// Finds `(l.val.bits vn)`.
pub fn xa_air_opt_lv_find_val_bits(insts: Val, i: i64, n: i64, vn: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        if ((xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.val.bits") &&
            (head(xa_air_inst_args(ins)) == vec![sym("var"), vn])) {
            vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins)))]
        } else {
            xa_air_opt_lv_find_val_bits(insts, al_wrap((i + 1)), n, vn)
        }
    }
}

/// Emits the 2-wide `v2i64` integer reduction loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
pub fn xa_air_opt_lv_emit_i64_red(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 2);
    let msrc = (if pr.is_none() { None } else { xa_air_opt_loop_mat(spec[0], lp, fx, am, pr[4], 0) });
    if msrc.is_none() {
        None
    } else {
        let cl = xa_air_opt_lv_chk_len(head(msrc), 3, pr[3], tail(msrc), fx);
        let rop = spec[1];
        let chk61 = spec[4];
        let idv = (if (rop == "l.and") { -1 } else { 0 });
        let vid = xa_air_opt_loop_emit(
            tail(cl),
            "lv_vi",
            vec![sym("vec"), "i64", 2],
            "v.broadcast",
            vec![vec![sym("imm-type"), vec![sym("vec"), "i64", 2]], vec![sym("imm-i"), idv]],
            fx
        );
        let vb = if al_truthy(&(chk61)) {
            xa_air_opt_loop_emit(
                tail(vid),
                "lv_vb",
                vec![sym("vec"), "i64", 2],
                "v.broadcast",
                vec![vec![sym("imm-type"), vec![sym("vec"), "i64", 2]], vec![sym("imm-i"), 1152921504606846976]],
                fx
            )
        } else {
            cons(None, tail(vid))
        };
        let vz = if al_truthy(&(chk61)) {
            xa_air_opt_loop_emit(
                tail(vb),
                "lv_vz",
                vec![sym("vec"), "i64", 2],
                "v.broadcast",
                vec![vec![sym("imm-type"), vec![sym("vec"), "i64", 2]], vec![sym("imm-i"), 0]],
                fx
            )
        } else {
            cons(None, tail(vb))
        };
        let all = xa_air_opt_loop_all(cons(head(cl), pr[0]), tail(vz), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, true));
        let va_nm = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], map_put(map_put(tk0, vb_nm, true), ve_nm, true));
        let vo_nm = if al_truthy(&(chk61)) {
            xa_air_opt_licm_fresh(
                "lv_vo",
                "_",
                0,
                fx[2],
                map_put(map_put(map_put(tk0, vb_nm, true), ve_nm, true), va_nm, true)
            )
        } else {
            None
        };
        let eps = if al_truthy(&(chk61)) {
            vec![vec![va_nm, vec![sym("vec"), "i64", 2]], vec![vo_nm, vec![sym("vec"), "i64", 2]]]
        } else {
            vec![vec![va_nm, vec![sym("vec"), "i64", 2]]]
        };
        let tk1 = if al_truthy(&(chk61)) {
            map_put(map_put(map_put(map_put(tk0, vb_nm, true), ve_nm, true), va_nm, true), vo_nm, true)
        } else {
            map_put(map_put(map_put(tk0, vb_nm, true), ve_nm, true), va_nm, true)
        };
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk1);
        let vbody = xa_air_opt_lv_i64_red_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), head(msrc), head(vb), iv, spec, fx, nth(5, vh));
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let vexit = xa_air_opt_lv_i64_red_exit(ve_nm, lp, nth(2, vh), nth(3, vh), dps, iv, spec, fx, tail(vbody));
        let init_e = (if al_truthy(&(chk61)) { vec![head(vid), head(vz)] } else { vec![head(vid)] });
        let dterm = xa_air_mk_term(
            "br",
            vec![
                head(all),
                vec![sym("blk-ref"), nth(1, vh), append(dps, init_e)],
                vec![sym("blk-ref"), lp[5], dps]
            ],
            None,
            None
        );
        let dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm);
        cons(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![dblk, nth(0, vh), head(vbody), vexit],
                dk[0]
            ),
            nth(1, vh)
        )
    }
}

/// Builds the 2-wide `v2i64` loop body block for `i64-vec` reduction: returns `(blk . taken)`.
pub fn xa_air_opt_lv_i64_red_body(vb_nm: Val, vh_nm: Val, hvars: Val, evars: Val, xv: Val, msrc: Val, vbias: Val, iv: Val, spec: Val, fx: Val, taken: Val) -> Val {
    let ms0 = xa_air_opt_loop_ms(taken);
    let boff = if al_truthy(&(iv[2])) {
        xa_air_opt_loop_emit(ms0, "lv_of", "i64", "l.add", vec![xv, vec![sym("imm-i"), 11]], fx)
    } else {
        {
            let sh = xa_air_opt_loop_emit(ms0, "lv_sh", "i64", "l.shl", vec![xv, vec![sym("imm-i"), 3]], fx);
            xa_air_opt_loop_emit(tail(sh), "lv_of", "i64", "l.add", vec![head(sh), vec![sym("imm-i"), 11]], fx)
        }
    };
    let ld = xa_air_opt_loop_emit(
        tail(boff),
        "lv_ld",
        vec![sym("vec"), "i64", 2],
        "v.load",
        vec![vec![sym("imm-type"), vec![sym("vec"), "i64", 2]], msrc, head(boff)],
        fx
    );
    let vop = xa_air_opt_lv_red_vop(spec[1]);
    let va2 = xa_air_opt_loop_emit(
        tail(ld),
        "lv_va",
        vec![sym("vec"), "i64", 2],
        vop,
        vec![nth(0, evars), head(ld)],
        fx
    );
    let vo2 = if al_truthy(&(spec[4])) {
        {
            let bt = xa_air_opt_loop_emit(
                tail(va2),
                "lv_bt",
                vec![sym("vec"), "i64", 2],
                "v.add",
                vec![head(ld), vbias],
                fx
            );
            xa_air_opt_loop_emit(
                tail(bt),
                "lv_vo",
                vec![sym("vec"), "i64", 2],
                "v.or",
                vec![nth(1, evars), head(bt)],
                fx
            )
        }
    } else {
        cons(None, tail(va2))
    };
    let in_ = xa_air_opt_lv_step_iv(xv, iv, 2, tail(vo2), fx);
    let args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None);
    let eargs = (if al_truthy(&(spec[4])) { vec![head(va2), head(vo2)] } else { vec![head(va2)] });
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, append(args1, eargs)]),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Builds the `v2i64` horizontal reduction + optional 61-bit trap-check exit block jumping to scalar `H`.
pub fn xa_air_opt_lv_i64_red_exit(ve_nm: Val, lp: Val, hvars: Val, evars: Val, dps: Val, iv: Val, spec: Val, fx: Val, taken: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvs = xa_air_opt_loop_param_vars(eps0, None);
    let va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r));
    let tk1 = map_put(tail(r), va_n, true);
    let vo_n = (if al_truthy(&(spec[4])) { xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], tk1) } else { None });
    let tk2 = (if al_truthy(&(spec[4])) { map_put(tk1, vo_n, true) } else { tk1 });
    let epx = if al_truthy(&(spec[4])) {
        vec![vec![va_n, vec![sym("vec"), "i64", 2]], vec![vo_n, vec![sym("vec"), "i64", 2]]]
    } else {
        vec![vec![va_n, vec![sym("vec"), "i64", 2]]]
    };
    let ms0 = xa_air_opt_loop_ms(tk2);
    let rop = spec[1];
    let e0 = xa_air_opt_loop_emit(
        ms0,
        "lv_e0",
        "i64",
        "v.extract",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), va_n], vec![sym("imm-i"), 0]],
        fx
    );
    let e1 = xa_air_opt_loop_emit(
        tail(e0),
        "lv_e1",
        "i64",
        "v.extract",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), va_n], vec![sym("imm-i"), 1]],
        fx
    );
    let rd = xa_air_opt_loop_emit(tail(e1), "lv_rd", "i64", rop, vec![head(e0), head(e1)], fx);
    let aidx = spec[2];
    let av = nth(aidx, hvs);
    let comb = if al_truthy(&(spec[3])) {
        {
            let r8 = xa_air_opt_loop_emit(tail(rd), "lv_r8", "i64", "l.shl", vec![head(rd), vec![sym("imm-i"), 3]], fx);
            let ab = xa_air_opt_loop_emit(tail(r8), "lv_ab", "i64", "l.val.bits", vec![av], fx);
            let ac = xa_air_opt_loop_emit(tail(ab), "lv_ac", "i64", rop, vec![head(ab), head(r8)], fx);
            xa_air_opt_loop_emit(tail(ac), "lv_af", "val", "l.fix.word", vec![head(ac)], fx)
        }
    } else {
        xa_air_opt_loop_emit(tail(rd), "lv_ac", "i64", rop, vec![av, head(rd)], fx)
    };
    let rem_args = xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None);
    if (!al_truthy(&(spec[4]))) {
        xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(comb)[0])),
            xa_air_opt_loop_jump(vec![sym("blk-ref"), lp[5], rem_args]),
            None
        )
    } else {
        let o0 = xa_air_opt_loop_emit(
            tail(comb),
            "lv_o0",
            "i64",
            "v.extract",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), vo_n], vec![sym("imm-i"), 0]],
            fx
        );
        let o1 = xa_air_opt_loop_emit(
            tail(o0),
            "lv_o1",
            "i64",
            "v.extract",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), vo_n], vec![sym("imm-i"), 1]],
            fx
        );
        let oo = xa_air_opt_loop_emit(tail(o1), "lv_oo", "i64", "l.or", vec![head(o0), head(o1)], fx);
        let om = xa_air_opt_loop_emit(
            tail(oo),
            "lv_om",
            "i64",
            "l.and",
            vec![head(oo), vec![sym("imm-i"), -2305843009213693952]],
            fx
        );
        let ok = xa_air_opt_loop_emit(tail(om), "lv_ok", "b1", "l.eq", vec![head(om), vec![sym("imm-i"), 0]], fx);
        xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(ok)[0])),
            xa_air_mk_term(
                "br",
                vec![head(ok), vec![sym("blk-ref"), lp[5], rem_args], vec![sym("blk-ref"), lp[5], dps]],
                None,
                None
            ),
            None
        )
    }
}

/// Maps scalar elementwise op to SIMD op for element type `ety`, or nil. `f64` lanes also map `l.fdiv` / `l.fsqrt` to
/// `v.div` / `v.sqrt` (`divpd`/`sqrtpd`, `fdiv`/`fsqrt` .2d, `f64x2.div`/`.sqrt`), each lane exactly the scalar op.
pub fn xa_air_opt_lv_map_vop(op: Val, ety: Val) -> Val {
    if ((ety == "f64") && (op == "l.fdiv")) {
        "v.div"
    } else if ((ety == "f64") && (op == "l.fsqrt")) {
        "v.sqrt"
    } else if ((ety == "f64") || (ety == "f32")) {
        if (op == "l.fadd") {
            "v.add"
        } else if (op == "l.fsub") {
            "v.sub"
        } else if (op == "l.fmul") {
            "v.mul"
        } else if (op == "l.fmin") {
            "v.min"
        } else if (op == "l.fmax") {
            "v.max"
        } else if (op == "l.fma") {
            "v.fma"
        } else {
            None
        }
    } else if (ety == "i64") {
        if (op == "l.add") {
            "v.add"
        } else if (op == "l.sub") {
            "v.sub"
        } else if (op == "l.xor") {
            "v.xor"
        } else if (op == "l.and") {
            "v.and"
        } else if (op == "l.or") {
            "v.or"
        } else {
            None
        }
    } else if (ety == "i32") {
        if (op == "l.add") {
            "v.add"
        } else if (op == "l.sub") {
            "v.sub"
        } else if (op == "l.mul") {
            "v.mul"
        } else if (op == "l.xor") {
            "v.xor"
        } else if (op == "l.and") {
            "v.and"
        } else if (op == "l.or") {
            "v.or"
        } else {
            None
        }
    } else if (ety == "i8") {
        if (op == "l.xor") {
            "v.xor"
        } else if (op == "l.and") {
            "v.and"
        } else if (op == "l.or") {
            "v.or"
        } else {
            None
        }
    } else {
        None
    }
}

/// Matches one leaf of an elementwise map expression: `('vec base-op)` for a contiguous load or `('sc inv-op tag-p)`
/// for a loop-invariant scalar, else nil.
pub fn xa_air_opt_lv_map_leaf(a: Val, ety: Val, kind: Val, sc: i64, tag_p: Val, lp: Val, iv: Val, fx: Val) -> Val {
    if (ety == "i8") {
        let bo = xa_air_opt_lv_byte_op(a, kind, 11, lp, iv, fx);
        if ((!bo.is_none()) && (tail(bo) == tag_p)) {
            vec![sym("vec"), head(bo)]
        } else if al_truthy(&(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
            vec![sym("sc"), a, tag_p]
        } else {
            None
        }
    } else if (ety == "f32") {
        let b = xa_air_opt_lv_f32_load(a, lp, iv, fx);
        if (!b.is_none()) {
            vec![sym("vec"), b]
        } else if (((!al_truthy(&(xa_air_opt_licm_var_p(a)))) ||
                (xa_air_opt_licm_type_of(nth(1, a), fx[2]) == "f64")) &&
            al_truthy(&(xa_air_opt_loop_inv_p(a, lp, fx)))) {
            vec![sym("sc"), a, None]
        } else {
            None
        }
    } else if (ety == "i32") {
        let b = xa_air_opt_lv_i32_load(a, tag_p, lp, iv, fx);
        if (!b.is_none()) {
            vec![sym("vec"), b]
        } else if al_truthy(&(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
            vec![sym("sc"), a, tag_p]
        } else {
            None
        }
    } else {
        let b = xa_air_opt_lv_loadx_op(a, ety, sc, 11, kind, lp, iv, fx);
        if (!b.is_none()) {
            vec![sym("vec"), b]
        } else if (((!al_truthy(&(xa_air_opt_licm_var_p(a)))) ||
                (xa_air_opt_licm_type_of(nth(1, a), fx[2]) == ety)) &&
            al_truthy(&(xa_air_opt_loop_inv_p(a, lp, fx)))) {
            vec![sym("sc"), a, None]
        } else {
            None
        }
    }
}

/// Sole argument of an exact typed conversion `a`, or nil; this checks the SSA destination type as well as the opcode.
pub fn xa_air_opt_lv_cvt_arg(a: Val, op: Val, ty: Val, fx: Val) -> Val {
    let args = if (al_truthy(&(xa_air_opt_licm_var_p(a))) &&
            (xa_air_opt_licm_type_of(nth(1, a), fx[2]) == ty) &&
            (xa_air_opt_loop_def_op(a, fx) == op)) {
        xa_air_opt_loop_def_args(a, fx)
    } else {
        None
    };
    if (pairp(args) && (xa_list_len(args) == 1)) {
        head(args)
    } else {
        None
    }
}

/// Peel only the H2L store chain `f32(f64(f32 FMA/FMSUB))`, returning the fused value or nil. The widening is exact
/// and the narrowing returns that f32 lane, with NaNs already quiet by the FMA. No instruction is changed or deleted.
pub fn xa_air_opt_lv_f32_fused_root(a: Val, lp: Val, fx: Val) -> Val {
    let w0 = xa_air_opt_lv_cvt_arg(a, "l.cvt.f32.f64", "f32", fx);
    let w = (if al_truthy(&(w0)) { xa_air_opt_lv_follow_1pred(w0, lp, fx) } else { None });
    let f0 = (if al_truthy(&(w)) { xa_air_opt_lv_cvt_arg(w, "l.cvt.f64.f32", "f64", fx) } else { None });
    let f = (if al_truthy(&(f0)) { xa_air_opt_lv_follow_1pred(f0, lp, fx) } else { None });
    if (al_truthy(&(f)) &&
        al_truthy(&(xa_air_opt_licm_var_p(f))) &&
        (xa_air_opt_licm_type_of(nth(1, f), fx[2]) == "f32") &&
        ((xa_air_opt_loop_def_op(f, fx) == "l.fma") || (xa_air_opt_loop_def_op(f, fx) == "l.fmsub"))) {
        f
    } else {
        None
    }
}

/// Matches a masked wrapping byte add `((a + b) & 255)` (or tagged `& 2040`) for `u8-vec` maps: returns `('bin "v.add" l0 l1)` or nil.
// local
fn xa_air_opt_lv_match_u8_add(op: Val, args: Val, tag_p: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let mask = (if al_truthy(&(tag_p)) { 2040 } else { 255 });
    let m1 = ((op == "l.and") && ((xa_list_len(args) == 2) && (xa_air_opt_loop_imm(nth(1, args)) == mask)));
    let m0 = (
        (!al_truthy(&(m1))) &&
        ((op == "l.and") && ((xa_list_len(args) == 2) && (xa_air_opt_loop_imm(nth(0, args)) == mask)))
    );
    let in_ = (if al_truthy(&(m1)) { nth(0, args) } else { (if al_truthy(&(m0)) { nth(1, args) } else { None }) });
    let ia = if ((!in_.is_none()) && (xa_air_opt_loop_def_op(in_, fx) == "l.add")) {
        xa_air_opt_loop_def_args(in_, fx)
    } else {
        None
    };
    if (!(xa_list_len(ia) == 2)) {
        None
    } else {
        let l0 = xa_air_opt_lv_map_leaf(nth(0, ia), "i8", "u8-vec", 1, tag_p, lp, iv, fx);
        let l1 = xa_air_opt_lv_map_leaf(nth(1, ia), "i8", "u8-vec", 1, tag_p, lp, iv, fx);
        if ((!l0.is_none()) &&
            (!l1.is_none()) &&
            (al_eq(head(l0), sym("vec")) || al_eq(head(l1), sym("vec")))) {
            vec![sym("bin"), "v.add", l0, l1]
        } else {
            None
        }
    }
}

/// Matches an elementwise map expression tree: a binary op, unfused axpy, or an already fused ternary op. A fused op
/// comes from an explicit builtin or fast H2L contraction, never from an unfused vector expression.
pub fn xa_air_opt_lv_map_expr(val: Val, ety: Val, kind: Val, sc: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let v1 = xa_air_opt_lv_follow_1pred(val, lp, fx);
    let cv_p = ((ety == "f32") && (xa_air_opt_loop_def_op(v1, fx) == "l.cvt.f32.f64"));
    let v2 = if al_truthy(&(cv_p)) {
        xa_air_opt_lv_follow_1pred(head(xa_air_opt_loop_def_args(v1, fx)), lp, fx)
    } else {
        v1
    };
    let tr_p = (((ety == "i8") || (ety == "i32")) && (xa_air_opt_loop_def_op(v2, fx) == "l.trunc"));
    let ta = (if al_truthy(&(tr_p)) { nth(1, xa_air_opt_loop_def_args(v2, fx)) } else { v2 });
    let tag_p = if al_truthy(&(tr_p)) {
        (
            (xa_air_opt_loop_def_op(ta, fx) == "l.sar") &&
            (nth(1, xa_air_opt_loop_def_args(ta, fx)) == vec![sym("imm-i"), 3])
        )
    } else {
        None
    };
    let fw = (if al_truthy(&(cv_p)) { xa_air_opt_lv_f32_fused_root(v1, lp, fx) } else { None });
    let v0 = (if al_truthy(&(fw)) { fw } else { (if al_truthy(&(tag_p)) { nth(0, xa_air_opt_loop_def_args(ta, fx)) } else { ta }) });
    let op = xa_air_opt_loop_def_op(v0, fx);
    let vop = xa_air_opt_lv_map_vop(op, ety);
    let args = xa_air_opt_loop_def_args(v0, fx);
    if (((op == "l.fma") || (op == "l.fmsub")) &&
        (xa_list_len(args) == 3) &&
        ((ety == "f64") || ((ety == "f32") && ((!al_truthy(&(cv_p))) || al_truthy(&(fw))))) &&
        al_truthy(&(xa_air_opt_licm_var_p(v0))) &&
        (xa_air_opt_licm_type_of(nth(1, v0), fx[2]) == ety)) {
        xa_air_opt_lv_map_fused(op, args, ety, kind, sc, lp, iv, fx)
    } else if ((ety == "i8") &&
        al_truthy(&(tr_p)) &&
        (op == "l.and") &&
        (!((xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx)).is_none()))) {
        xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx)
    } else if (vop.is_none() || (!(xa_list_len(args) == 2))) {
        None
    } else if ((ety == "i32") && (op == "l.mul") && al_truthy(&(tag_p))) {
        xa_air_opt_lv_match_i32_mul(nth(0, args), nth(1, args), lp, iv, fx)
    } else {
        let l0 = xa_air_opt_lv_map_leaf(nth(0, args), ety, kind, sc, tag_p, lp, iv, fx);
        let l1 = xa_air_opt_lv_map_leaf(nth(1, args), ety, kind, sc, tag_p, lp, iv, fx);
        if ((!l0.is_none()) &&
            (!l1.is_none()) &&
            (al_eq(head(l0), sym("vec")) || al_eq(head(l1), sym("vec")))) {
            vec![sym("bin"), vop, l0, l1]
        } else if ((ety == "f64") && (op == "l.fadd") && (!l1.is_none()) && al_eq(head(l1), sym("vec"))) {
            xa_air_opt_lv_match_axpy(nth(0, args), nth(1, l1), ety, kind, sc, None, lp, iv, fx)
        } else if ((ety == "f64") && (op == "l.fadd") && (!l0.is_none()) && al_eq(head(l0), sym("vec"))) {
            xa_air_opt_lv_match_axpy(nth(1, args), nth(1, l0), ety, kind, sc, true, lp, iv, fx)
        } else {
            None
        }
    }
}

/// Recognize three ordered scalar lanes, requiring at least one contiguous load.
pub fn xa_air_opt_lv_map_fused(op: Val, args: Val, ety: Val, kind: Val, sc: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let ls = xa_air_opt_lv_map_fused_leaves(args, ety, kind, sc, lp, iv, fx, None);
    if (pairp(ls) && pairp(xa_air_opt_lv_fused_bases(ls, None))) {
        vec![sym("fused"), op, ls]
    } else {
        None
    }
}

/// Load base under the exact H2L f32 operand chain `f32(f64(l.loadx f32))`, or nil. A peeled lane must still quiet a
/// signaling NaN before FMA's operand selection.
pub fn xa_air_opt_lv_f32_fused_load(a: Val, kind: Val, sc: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let w0 = xa_air_opt_lv_cvt_arg(a, "l.cvt.f32.f64", "f32", fx);
    let w = (if al_truthy(&(w0)) { xa_air_opt_lv_follow_1pred(w0, lp, fx) } else { None });
    let r0 = (if al_truthy(&(w)) { xa_air_opt_lv_cvt_arg(w, "l.cvt.f64.f32", "f64", fx) } else { None });
    let r = (if al_truthy(&(r0)) { xa_air_opt_lv_follow_1pred(r0, lp, fx) } else { None });
    if al_truthy(&(r)) {
        xa_air_opt_lv_loadx_op(r, "f32", sc, 11, kind, lp, iv, fx)
    } else {
        None
    }
}

/// One f32 fused leaf: a raw or exact-chain load, or an invariant f32 value retained as is (so an invariant
/// `l.cvt.f32.f64` keeps scalar rounding and NaN quieting, and is materialized only if its input is invariant).
pub fn xa_air_opt_lv_f32_fused_leaf(a: Val, kind: Val, sc: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let base = xa_air_opt_lv_loadx_op(a, "f32", sc, 11, kind, lp, iv, fx);
    let quiet_base = (if al_truthy(&(base)) { None } else { xa_air_opt_lv_f32_fused_load(a, kind, sc, lp, iv, fx) });
    if al_truthy(&(base)) {
        vec![sym("vec"), base]
    } else if al_truthy(&(quiet_base)) {
        vec![sym("vec"), quiet_base, true]
    } else if (al_truthy(&(xa_air_opt_licm_var_p(a))) &&
        (xa_air_opt_licm_type_of(nth(1, a), fx[2]) == "f32") &&
        al_truthy(&(xa_air_opt_loop_inv_p(a, lp, fx)))) {
        vec![sym("sc"), a, None]
    } else {
        None
    }
}

/// Resolve the operands of an FMA map at its true lane width, preserving operand order.
pub fn xa_air_opt_lv_map_fused_leaves(args: Val, ety: Val, kind: Val, sc: i64, lp: Val, iv: Val, fx: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = xa_air_opt_lv_follow_1pred(head(args), lp, fx);
        let l = if (ety == "f32") {
            xa_air_opt_lv_f32_fused_leaf(a, kind, sc, lp, iv, fx)
        } else {
            xa_air_opt_lv_map_leaf(a, ety, kind, sc, None, lp, iv, fx)
        };
        if l.is_none() {
            None
        } else {
            xa_air_opt_lv_map_fused_leaves(tail(args), ety, kind, sc, lp, iv, fx, cons(l, acc))
        }
    }
}

/// Collect fused map load bases in operand order for the ordinary range and alias checks.
pub fn xa_air_opt_lv_fused_bases(ls: Val, acc: Val) -> Val {
    if ls.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_lv_fused_bases(tail(ls), (if al_eq(head(head(ls)), sym("vec")) { cons(nth(1, head(ls)), acc) } else { acc }))
    }
}

/// Matches tagged `i32` `fx*` (`l.mul` with one untagged and one tagged operand): returns `('bin "v.mul" l0 l1)` or nil.
pub fn xa_air_opt_lv_match_i32_mul(a0: Val, a1: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let u0 = xa_air_opt_lv_map_leaf(a0, "i32", "i32-vec", 4, None, lp, iv, fx);
    let t1 = xa_air_opt_lv_map_leaf(a1, "i32", "i32-vec", 4, true, lp, iv, fx);
    if ((!u0.is_none()) &&
        (!t1.is_none()) &&
        (al_eq(head(u0), sym("vec")) || al_eq(head(t1), sym("vec")))) {
        vec![sym("bin"), "v.mul", u0, t1]
    } else {
        let t0 = xa_air_opt_lv_map_leaf(a0, "i32", "i32-vec", 4, true, lp, iv, fx);
        let u1 = xa_air_opt_lv_map_leaf(a1, "i32", "i32-vec", 4, None, lp, iv, fx);
        if ((!t0.is_none()) &&
            (!u1.is_none()) &&
            (al_eq(head(t0), sym("vec")) || al_eq(head(u1), sym("vec")))) {
            vec![sym("bin"), "v.mul", t0, u1]
        } else {
            None
        }
    }
}

/// Matches `fmul(alpha, a[i])` or `fmul(a[i], alpha)` inside `fadd(..., b[i])` for `f64` only (scalar `f32` saxpy
/// widens to `f64` before adding and rounds once, whereas `mulps+addps` rounds the intermediate product), preserving
/// scalar operand order for IEEE-754 NaN payload parity: returns `('axpy a b alpha mul-swap add-swap)` or nil.
pub fn xa_air_opt_lv_match_axpy(mul_op: Val, b_vec: Val, ety: Val, kind: Val, sc: i64, add_swap: Val, lp: Val, iv: Val, fx: Val) -> Val {
    if ((!(ety == "f64")) || (!(xa_air_opt_loop_def_op(mul_op, fx) == "l.fmul"))) {
        None
    } else {
        let ma = xa_air_opt_loop_def_args(mul_op, fx);
        let m0 = xa_air_opt_lv_map_leaf(nth(0, ma), ety, kind, sc, None, lp, iv, fx);
        let m1 = xa_air_opt_lv_map_leaf(nth(1, ma), ety, kind, sc, None, lp, iv, fx);
        if ((!m0.is_none()) &&
            (!m1.is_none()) &&
            al_eq(head(m0), sym("vec")) &&
            al_eq(head(m1), sym("sc"))) {
            vec![sym("axpy"), nth(1, m0), b_vec, nth(1, m1), None, add_swap]
        } else if ((!m0.is_none()) &&
            (!m1.is_none()) &&
            al_eq(head(m1), sym("vec")) &&
            al_eq(head(m0), sym("sc"))) {
            vec![sym("axpy"), nth(1, m1), b_vec, nth(1, m0), true, add_swap]
        } else {
            None
        }
    }
}

/// Finds the unique `l.storex` instruction inside blocks `bids`: returns `(blk-id . inst)` or nil if != 1 storex.
pub fn xa_air_opt_lv_find_storex(bids: Val, blocks: Val, found: Val) -> Val {
    if bids.is_none() {
        found
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let r = xa_air_opt_lv_find_storex_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), head(bids), found);
        if al_eq(r, sym("many")) {
            None
        } else {
            xa_air_opt_lv_find_storex(tail(bids), blocks, r)
        }
    }
}

/// Scans insts[i..n) for `l.storex`, returning 'many if more than one is found.
pub fn xa_air_opt_lv_find_storex_insts(insts: Val, i: i64, n: i64, bid: Val, found: Val) -> Val {
    if (i >= n) {
        found
    } else {
        let ins = al_vec_ref(insts, i);
        if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.storex") {
            if found.is_none() {
                xa_air_opt_lv_find_storex_insts(insts, al_wrap((i + 1)), n, bid, cons(bid, ins))
            } else {
                sym("many")
            }
        } else {
            xa_air_opt_lv_find_storex_insts(insts, al_wrap((i + 1)), n, bid, found)
        }
    }
}

/// Recognizes an elementwise map loop (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, or `u8-vec`, either 1-block pure
/// store or `pwf`-guarded FBIP loop) whose single store runs on every iteration: returns `#(ety kind sc lanes dst-op
/// dst-idx pwf-idx expr)` or nil.
pub fn xa_air_opt_lv_match_map(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let bids = lp[2];
    let st = xa_air_opt_lv_find_storex(bids, blocks, None);
    if st.is_none() {
        None
    } else {
        let sins = tail(st);
        let sargs = xa_air_inst_args(sins);
        let ety = if ((xa_list_len(sargs) == 6) &&
                pairp(nth(0, sargs)) &&
                al_eq(head(nth(0, sargs)), sym("imm-type"))) {
            (nth(1, nth(0, sargs))).to_string()
        } else {
            None
        };
        let sc = (if ((ety == "f64") || (ety == "i64")) { 8 } else { (if ((ety == "f32") || (ety == "i32")) { 4 } else { (if (ety == "i8") { 1 } else { 0 }) }) });
        let kind = (if (ety == "f64") { "f64-vec" } else { (if (ety == "f32") { "f32-vec" } else { (if (ety == "i64") { "i64-vec" } else { (if (ety == "i32") { "i32-vec" } else { (if (ety == "i8") { "u8-vec" } else { None }) }) }) }) });
        let lanes = (if (ety == "i8") { 16 } else { (if ((ety == "f32") || (ety == "i32")) { 4 } else { 2 }) });
        let dstop = (if (sc > 0) { nth(1, sargs) } else { None });
        let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
        if (!((sc > 0) &&
            (xa_air_opt_loop_imm(nth(4, sargs)) == 11) &&
            al_truthy(&(xa_air_opt_lv_idx_ok_p(nth(2, sargs), xa_air_opt_loop_imm(nth(3, sargs)), sc, iv, fx))) &&
            al_truthy(&(xa_air_opt_licm_var_p(dstop))) &&
            al_truthy(&(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, dstop), fx[2]), kind))))) {
            None
        } else {
            let didx = xa_air_opt_loop_param_idx(hps, nth(1, dstop), 0);
            let pwf_idx = xa_air_opt_lv_find_pwf_idx(hps, 0, xa_air_blk_attrs(al_vec_ref(blocks, lp[0])));
            let ok_idxs = (if ((didx >= 0) && (pwf_idx >= 0)) { vec![didx, pwf_idx] } else { (if (didx >= 0) { vec![didx] } else { None }) });
            let dead = if (didx >= 0) {
                xa_air_opt_lv_slow_blks(bids, st, lp, fx, HashMap::new())
            } else {
                HashMap::new()
            };
            let each = xa_air_opt_lv_store_each_iter_p(head(st), dead, lp, fx);
            let inv_ok = if al_truthy(&(each)) {
                if al_truthy(&(xa_air_opt_loop_inv_p(dstop, lp, fx))) {
                    xa_air_opt_lv_body_safe_map_p(bids, blocks, HashMap::new())
                } else {
                    None
                }
            } else {
                None
            };
            let pwf_ok = if al_truthy(&(each)) {
                if (didx >= 0) {
                    xa_air_opt_lv_pwf_store_ok_p(head(st), nth(1, dstop), didx, dead, lp, fx)
                } else {
                    None
                }
            } else {
                None
            };
            let oinv = if al_truthy(&(each)) {
                xa_air_opt_lv_other_inv_p(hps, 0, iv[0], ok_idxs, lp, fx)
            } else {
                None
            };
            let e3 = if (al_truthy(&(oinv)) &&
                    (al_truthy(&(pwf_ok)) || (al_truthy(&(inv_ok)) && (xa_list_len(bids) == 2)))) {
                xa_air_opt_lv_map_expr(nth(5, sargs), ety, kind, sc, lp, iv, fx)
            } else {
                None
            };
            let expr = if (e3.is_none() &&
                    al_truthy(&(oinv)) &&
                    (al_truthy(&(pwf_ok)) || (al_truthy(&(inv_ok)) && (head(st) == lp[3])))) {
                xa_air_opt_lv_mmt_expr(nth(5, sargs), ety, kind, sc, lp, iv, fx)
            } else {
                e3
            };
            if (expr.is_none() || al_truthy(&(xa_air_opt_list_has_eq_p(xa_air_opt_lv_expr_vecs(expr), dstop)))) {
                None
            } else {
                vec![ety, kind, sc, lanes, dstop, didx, pwf_idx, expr]
            }
        }
    }
}

/// Index of the `pwf` header parameter named by `(pwfc-<name>)` attribute, or -1.
pub fn xa_air_opt_lv_find_pwf_idx(hps: Val, k: i64, attrs: Val) -> Val {
    if hps.is_none() {
        -1
    } else if al_truthy(&(xa_air_opt_licm_tag_p(attrs, concat("pwfc-", nth(0, head(hps)))))) {
        k
    } else {
        xa_air_opt_lv_find_pwf_idx(tail(hps), al_wrap((k + 1)), attrs)
    }
}

/// Verifies that a `pwf`-guarded store block `sbid` jumps to the latch passing `(dst, 1)`, that the latch hands that
/// value (or `dst` itself) back to header parameter `didx`, and that every body block outside `dead` (the proven-dead
/// setter slow paths, xa-air-opt-lv-slow-blks) has no calls other than `rt_w1d_vec_writable`.
pub fn xa_air_opt_lv_pwf_store_ok_p(sbid: Val, dnm: Val, didx: i64, dead: Val, lp: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let sblk = al_vec_ref(blocks, sbid);
    let sterm = xa_air_blk_term(sblk);
    let sargs = (if sterm.is_none() { None } else { xa_air_term_args(sterm) });
    let lbid = lp[3];
    let lblk = al_vec_ref(blocks, lbid);
    let lps = xa_air_blk_params(lblk);
    let la = nth(didx, lp[6]);
    if (!sterm.is_none()) {
        if (xa_air_opt_licm_opstr(xa_air_term_op(sterm)) == "jump") {
            if (xa_list_len(sargs) == 1) {
                if (nth(1, head(sargs)) == xa_air_blk_name(lblk)) {
                    if ((nth(2, head(sargs)) == vec![vec![sym("var"), dnm]]) ||
                            (nth(2, head(sargs)) == vec![vec![sym("var"), dnm], vec![sym("imm-i"), 1]])) {
                        if ((la == vec![sym("var"), dnm]) || (pairp(lps) && (la == vec![sym("var"), nth(0, head(lps))]))) {
                            xa_air_opt_lv_body_safe_map_p(lp[2], blocks, dead)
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

/// True when every path from the header to the latch that avoids the proven-dead setter slow paths `dead` runs through
/// store block `sbid`, so the store executes on every vector iteration and a conditional store such as `(if c
/// (f64-vec-set v i x) v)` stays scalar. Any other cold block (a generic `vec-ref`, `at` or `vec-len` slow path that
/// rejoins the body) is walked like a hot one, and xa-air-opt-lv-body-safe-map-p rejects its call.
pub fn xa_air_opt_lv_store_each_iter_p(sbid: Val, dead: Val, lp: Val, fx: Val) -> Val {
    let h = lp[0];
    xa_air_opt_lv_no_bypass_p(xa_air_opt_lv_succ_ids(h, fx), map_put(dead, h, true), sbid, lp, fx)
}

/// Worklist walk of the loop body from the header that never enters `sbid` or a block of `seen` (the visited and the
/// proven-dead ones): nil as soon as it reaches the latch (a path that skips the store), t when the worklist drains.
pub fn xa_air_opt_lv_no_bypass_p(wl: Val, seen: Val, sbid: Val, lp: Val, fx: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let b = head(wl);
        if (seen.contains_key(b) || (b == sbid) || (!lp[1].contains_key(b))) {
            xa_air_opt_lv_no_bypass_p(tail(wl), seen, sbid, lp, fx)
        } else if (b == lp[3]) {
            None
        } else {
            xa_air_opt_lv_no_bypass_p(append(xa_air_opt_lv_succ_ids(b, fx), tail(wl)), map_put(seen, b, true), sbid, lp, fx)
        }
    }
}

/// Block ids of the targets of block `b`'s terminator (names missing from the block index are dropped).
pub fn xa_air_opt_lv_succ_ids(b: Val, fx: Val) -> Val {
    xa_air_opt_lv_ref_ids(xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], b)), fx[1], None)
}

/// Tail-recursive block-reference to block-id mapping for xa-air-opt-lv-succ-ids.
pub fn xa_air_opt_lv_ref_ids(refs: Val, blkidx: Val, acc: Val) -> Val {
    if refs.is_none() {
        acc
    } else {
        let tid = blkidx.get(nth(1, head(refs)));
        xa_air_opt_lv_ref_ids(tail(refs), blkidx, (if numberp(tid) { cons(tid, acc) } else { acc }))
    }
}

/// True when every block in `bids` outside `dead` (the proven-dead setter slow paths, xa-air-opt-lv-slow-blks), cold
/// ones included, has no calls other than `rt_w1d_vec_writable` and no allocations: the vector loop runs none of the
/// scalar body's blocks, so a cold block that calls a raising runtime routine (a generic `vec-ref` slow path) must
/// keep the loop scalar.
pub fn xa_air_opt_lv_body_safe_map_p(bids: Val, blocks: Val, dead: Val) -> Val {
    if bids.is_none() {
        true
    } else if (dead.contains_key(head(bids)) ||
        al_truthy(&(xa_air_opt_lv_safe_map_insts_p(xa_air_blk_insts(al_vec_ref(blocks, head(bids))), 0, (xa_air_blk_insts(al_vec_ref(blocks, head(bids)))).len())))) {
        xa_air_opt_lv_body_safe_map_p(tail(bids), blocks, dead)
    } else {
        None
    }
}

/// Map of the blocks among `bids` that are the in-place setter's own slow path for map store `st` (`(sbid . storex)`):
/// a cold `rt_fbip_<k>_vec_set` / `rt_b_<k>_vec_set` call on the stored container, after at most a boxing of the
/// value, that rejoins the store block's successor and is entered only on the failure arm of guards the vector loop
/// proves (xa-air-opt-lv-slow-guard-p). Such a block never runs in the vector range; no other block is exempt.
pub fn xa_air_opt_lv_slow_blks(bids: Val, st: Val, lp: Val, fx: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        xa_air_opt_lv_slow_blks(tail(bids), st, lp, fx, if al_truthy(&(xa_air_opt_lv_slow_path_p(head(bids), st, lp, fx))) {
            map_put(acc, head(bids), true)
        } else {
            acc
        })
    }
}

/// True when block id `b` is a setter slow path for map store `st` as described at xa-air-opt-lv-slow-blks.
pub fn xa_air_opt_lv_slow_path_p(b: i64, st: Val, lp: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blk = al_vec_ref(blocks, b);
    let ins = xa_air_blk_insts(blk);
    let n = ins.len();
    let term = xa_air_blk_term(blk);
    let sterm = xa_air_blk_term(al_vec_ref(blocks, head(st)));
    let call = (if (n > 0) { al_vec_ref(ins, al_wrap((n - 1))) } else { None });
    let cargs = (if call.is_none() { None } else { xa_air_inst_args(call) });
    if (!(b == head(st))) {
        if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
            if (!call.is_none()) {
                if (xa_air_opt_licm_opstr(xa_air_inst_op(call)) == "call.rt") {
                    if al_truthy(&(xa_air_opt_lv_setter_rt_p(xa_air_v_callee_name(cargs)))) {
                        if (nth(1, cargs) == nth(1, xa_air_inst_args(tail(st)))) {
                            if al_truthy(&(xa_air_opt_lv_box_insts_p(ins, 0, al_wrap((n - 1))))) {
                                if (!term.is_none()) {
                                    if (!sterm.is_none()) {
                                        if (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "jump") {
                                            if (xa_air_opt_licm_opstr(xa_air_term_op(sterm)) == "jump") {
                                                if (nth(1, head(xa_air_term_args(term))) == nth(1, head(xa_air_term_args(sterm)))) {
                                                    xa_air_opt_lv_guarded_preds_p(fx[3].get(b), xa_air_blk_name(blk), st, lp, fx)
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

/// True when runtime routine name `cn` is a packed-vector setter (`rt_fbip_<k>_vec_set` or `rt_b_<k>_vec_set`).
pub fn xa_air_opt_lv_setter_rt_p(cn: Val) -> Val {
    (
        (cn == "rt_fbip_f64_vec_set") ||
        (
            (cn == "rt_fbip_f32_vec_set") ||
            (
                (cn == "rt_fbip_i64_vec_set") ||
                (
                    (cn == "rt_fbip_i32_vec_set") ||
                    (
                        (cn == "rt_fbip_u8_vec_set") ||
                        (
                            (cn == "rt_b_f64_vec_set") ||
                            (
                                (cn == "rt_b_f32_vec_set") ||
                                ((cn == "rt_b_i64_vec_set") || ((cn == "rt_b_i32_vec_set") || (cn == "rt_b_u8_vec_set")))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when insts[i..n) only box the stored value (`l.alloc`, `l.store`.
pub fn xa_air_opt_lv_box_insts_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&({
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
        ((op == "l.alloc") || ((op == "l.store") || (op == "l.tag")))
    })) {
        xa_air_opt_lv_box_insts_p(insts, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// True when every predecessor (ids `ps`) of the block named `bn` is a loop block ending in `(br c T bn)` with `bn`
/// only on the failure arm (passing no values) of a guard `c` the vector loop proves for map store `st`.
pub fn xa_air_opt_lv_guarded_preds_p(ps: Val, bn: Val, st: Val, lp: Val, fx: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let pt = xa_air_blk_term(al_vec_ref(fx[0], head(ps)));
        let pa = (if pt.is_none() { None } else { xa_air_term_args(pt) });
        if (lp[1].contains_key(head(ps)) &&
            (!pt.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(pt)) == "br") &&
            (xa_list_len(pa) == 3) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(1, pa)))) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(2, pa)))) &&
            (!(nth(1, nth(1, pa)) == bn)) &&
            (nth(1, nth(2, pa)) == bn) &&
            (nth(2, nth(2, pa))).is_none() &&
            al_truthy(&(xa_air_opt_lv_slow_guard_p(nth(0, pa), st, fx)))) {
            xa_air_opt_lv_guarded_preds_p(tail(ps), bn, st, lp, fx)
        } else {
            None
        }
    }
}

/// True when branch condition `c` is a setter guard the vector map loop proves for store `st` on every vector
/// iteration: `sandbox != 2` and the stored container's `rt_w1d_vec_writable` probe (checked by the preheader, no call
/// in between), `index <u len(dst)` on the store index (the preheader's length check), or the stored value's byte
/// (`<=u 255`) or `i32` range test (byte xor/and/or is closed; `i32` maps replay the scalar loop on overflow and range
/// check their scalars in the preheader).
pub fn xa_air_opt_lv_slow_guard_p(c: Val, st: Val, fx: Val) -> Val {
    let sargs = xa_air_inst_args(tail(st));
    let dst = nth(1, sargs);
    let ety = (nth(1, nth(0, sargs))).to_string();
    let op = xa_air_opt_loop_def_op(c, fx);
    let ca = xa_air_opt_loop_def_args(c, fx);
    let k = (if (xa_list_len(ca) == 2) { xa_air_opt_loop_imm(nth(1, ca)) } else { None });
    let vt = if (xa_air_opt_loop_def_op(nth(5, sargs), fx) == "l.trunc") {
        nth(1, xa_air_opt_loop_def_args(nth(5, sargs), fx))
    } else {
        None
    };
    let w = (if (xa_list_len(ca) == 2) { nth(0, ca) } else { None });
    let wa = xa_air_opt_loop_def_args(w, fx);
    if w.is_none() {
        None
    } else if ((op == "l.ne") && (k == 2)) {
        xa_air_opt_licm_sandbox_tc_p(xa_air_opt_loop_def_op(w, fx), wa)
    } else if ((op == "l.ne") && (k == 0)) {
        xa_air_opt_lv_probe_of_p(w, dst, fx)
    } else if (op == "l.ult") {
        (
            (w == nth(2, sargs)) &&
            (
                (xa_air_opt_loop_def_op(nth(1, ca), fx) == "l.load") &&
                (
                    (nth(1, xa_air_opt_loop_def_args(nth(1, ca), fx)) == dst) &&
                    (xa_air_opt_loop_imm(nth(2, xa_air_opt_loop_def_args(nth(1, ca), fx))) == 3)
                )
            )
        )
    } else if vt.is_none() {
        None
    } else if (ety == "i8") {
        ((op == "l.ule") && ((k == 255) && (w == vt)))
    } else if (ety == "i32") {
        ((w == vt) && (((op == "l.ge") && (k == -2147483648)) || ((op == "l.le") && (k == 2147483647))))
    } else {
        None
    }
}

/// True when `w` is `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits dst) 5))`, the ownership probe of container `dst`.
pub fn xa_air_opt_lv_probe_of_p(w: Val, dst: Val, fx: Val) -> Val {
    let wa = xa_air_opt_loop_def_args(w, fx);
    let q = (if (xa_list_len(wa) == 2) { nth(1, wa) } else { None });
    let qa = xa_air_opt_loop_def_args(q, fx);
    (
        (xa_air_opt_loop_def_op(w, fx) == "call.rt") &&
        (
            (xa_air_v_callee_name(wa) == "rt_w1d_vec_writable") &&
            (
                (xa_air_opt_loop_def_op(q, fx) == "l.sub") &&
                (
                    (xa_list_len(qa) == 2) &&
                    (
                        (xa_air_opt_loop_imm(nth(1, qa)) == 5) &&
                        (
                            (xa_air_opt_loop_def_op(nth(0, qa), fx) == "l.val.bits") &&
                            (xa_air_opt_loop_def_args(nth(0, qa), fx) == vec![dst])
                        )
                    )
                )
            )
        )
    )
}

/// Tail-recursive instruction check for xa-air-opt-lv-body-safe-map-p.
pub fn xa_air_opt_lv_safe_map_insts_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        if (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) ||
            al_truthy(&(xa_air_opt_lv_cmp_op_p(op))) ||
            (op == "l.load") ||
            (op == "l.loadx") ||
            (op == "l.storex") ||
            (op == "l.tc.load") ||
            ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_w1d_vec_writable"))) {
            xa_air_opt_lv_safe_map_insts_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Collects all source vector operands referenced by a map expression `expr` (tree leaves in order for `'mmt`).
pub fn xa_air_opt_lv_expr_vecs(expr: Val) -> Val {
    if al_eq(head(expr), sym("axpy")) {
        vec![nth(1, expr), nth(2, expr)]
    } else if al_eq(head(expr), sym("fused")) {
        xa_air_opt_lv_fused_bases(nth(2, expr), None)
    } else if al_eq(head(expr), sym("mmt")) {
        xa_air_opt_lv_mmt_bases(xa_air_opt_lv_mmt_leaves(nth(1, expr), sym("vec"), None), None)
    } else {
        let l0 = nth(2, expr);
        let l1 = nth(3, expr);
        append(
            (if al_eq(head(l0), sym("vec")) { vec![nth(1, l0)] } else { None }),
            (if al_eq(head(l1), sym("vec")) { vec![nth(1, l1)] } else { None })
        )
    }
}

/// Base operands of `('vec base)` leaves vs (in reverse leaf order), prepended to acc so the result is in leaf order.
pub fn xa_air_opt_lv_mmt_bases(vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xa_air_opt_lv_mmt_bases(tail(vs), cons(nth(1, head(vs)), acc))
    }
}

/// Materializes all source vectors and emits bounds + pointer-disjointness (`dst != src`) checks: returns `(list
/// mat-vecs conds state)` or nil.
pub fn xa_air_opt_lv_mat_srcs(srcs: Val, dst_bits: Val, uhi: Val, lp: Val, fx: Val, am: Val, ms: Val, mvs: Val, conds: Val) -> Val {
    if srcs.is_none() {
        vec![reverse(mvs), conds, ms]
    } else {
        let r = xa_air_opt_loop_mat(head(srcs), lp, fx, am, ms, 0);
        if r.is_none() {
            None
        } else {
            let cl = xa_air_opt_lv_chk_len(head(r), 3, uhi, tail(r), fx);
            let sb = xa_air_opt_loop_emit(tail(cl), "lv_sb", "i64", "l.val.bits", vec![head(r)], fx);
            let cd = xa_air_opt_loop_emit(tail(sb), "lv_dj", "b1", "l.ne", vec![dst_bits, head(sb)], fx);
            xa_air_opt_lv_mat_srcs(tail(srcs), dst_bits, uhi, lp, fx, am, tail(cd), cons(head(r), mvs), cons(head(cl), cons(head(cd), conds)))
        }
    }
}

/// Emits FBIP writability checks (`sandbox != 2` and `rt_w1d_vec_writable`) when `didx >= 0`: returns `(conds . state)`.
pub fn xa_air_opt_lv_map_wr_chks(didx: i64, mdst: Val, ms: Val, fx: Val, conds: Val) -> Val {
    if (didx < 0) {
        cons(conds, ms)
    } else {
        let sb = xa_air_opt_loop_emit(
            ms,
            "lv_sb",
            "i64",
            "l.tc.load",
            vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
            fx
        );
        let csb = xa_air_opt_loop_emit(tail(sb), "lv_ns", "b1", "l.ne", vec![head(sb), vec![sym("imm-i"), 2]], fx);
        let db0 = xa_air_opt_loop_emit(tail(csb), "lv_d0", "i64", "l.val.bits", vec![mdst], fx);
        let dp = xa_air_opt_loop_emit(tail(db0), "lv_dp", "i64", "l.sub", vec![head(db0), vec![sym("imm-i"), 5]], fx);
        let wr = xa_air_opt_loop_emit(
            tail(dp),
            "lv_wr",
            "i64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_w1d_vec_writable"], head(dp)],
            fx
        );
        let cwr = xa_air_opt_loop_emit(tail(wr), "lv_cw", "b1", "l.ne", vec![head(wr), vec![sym("imm-i"), 0]], fx);
        cons(cons(head(csb), cons(head(cwr), conds)), tail(cwr))
    }
}

/// Emits the 128-bit SIMD elementwise map loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
pub fn xa_air_opt_lv_emit_map(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let lanes = spec[3];
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, lanes);
    let didx = spec[5];
    let mdst = (if pr.is_none() { None } else { (if (didx >= 0) { cons(am.get(nth(1, spec[4])), pr[4]) } else { xa_air_opt_loop_mat(spec[4], lp, fx, am, pr[4], 0) }) });
    if mdst.is_none() {
        None
    } else {
        let wc = xa_air_opt_lv_map_wr_chks(didx, head(mdst), tail(mdst), fx, pr[0]);
        let cdl = xa_air_opt_lv_chk_len(head(mdst), 3, pr[3], tail(wc), fx);
        let db = xa_air_opt_loop_emit(tail(cdl), "lv_db", "i64", "l.val.bits", vec![head(mdst)], fx);
        let sr = xa_air_opt_lv_mat_srcs(xa_air_opt_lv_expr_vecs(spec[7]), head(db), pr[3], lp, fx, am, tail(db), None, cons(head(cdl), head(wc)));
        if sr.is_none() {
            None
        } else if al_eq(head(spec[7]), sym("mmt")) {
            xa_air_opt_lv_emit_mmt_build(fn_, fx, lp, iv, spec, dk, pr, head(mdst), nth(0, sr), nth(1, sr), nth(2, sr))
        } else {
            xa_air_opt_lv_emit_map_build(fn_, fx, lp, iv, spec, dk, pr, head(mdst), nth(0, sr), nth(1, sr), nth(2, sr))
        }
    }
}

/// Prepares and broadcasts a scalar operand for a map expression, adding exact-f32 or i32-range preheader guards:
/// returns `(list vsc conds state)` or nil.
pub fn xa_air_opt_lv_map_prep_sc(ety: Val, vty: Val, expr: Val, lp: Val, fx: Val, am: Val, conds: Val, ms: Val) -> Val {
    let sv = xa_air_opt_lv_map_sc_val(ety, expr, lp, fx, am, conds, ms);
    if sv.is_none() {
        None
    } else if (nth(0, sv)).is_none() {
        sv
    } else {
        let vsc = xa_air_opt_loop_emit(
            nth(2, sv),
            "lv_vs",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], nth(0, sv)],
            fx
        );
        vec![head(vsc), nth(1, sv), tail(vsc)]
    }
}

/// The loop-invariant scalar operand of map expression `expr` (an axpy multiplier or a `('sc op tag-p)` leaf)
/// materialized in the preheader as the lane value every width broadcasts: an `f32` lane takes the scalar narrowed to
/// `f32` (guarded by an exact round trip, so the scalar op is the lane op), an `i32` lane the untagged scalar (guarded
/// to the `i32` range, or to 16 bits for a multiply), any other lane the scalar itself. Returns `(list scalar-or-nil
/// conds state)`, the guards consed onto `conds`, or nil when it cannot be materialized.
pub fn xa_air_opt_lv_map_sc_val(ety: Val, expr: Val, lp: Val, fx: Val, am: Val, conds: Val, ms: Val) -> Val {
    let sc_info = (if al_eq(head(expr), sym("axpy")) { vec![nth(3, expr), None] } else { (if al_eq(head(nth(2, expr)), sym("sc")) { vec![nth(1, nth(2, expr)), nth(2, nth(2, expr))] } else { (if al_eq(head(nth(3, expr)), sym("sc")) { vec![nth(1, nth(3, expr)), nth(2, nth(3, expr))] } else { None }) }) });
    let msc = (if sc_info.is_none() { None } else { xa_air_opt_loop_mat(nth(0, sc_info), lp, fx, am, ms, 0) });
    if sc_info.is_none() {
        vec![None, conds, ms]
    } else if msc.is_none() {
        None
    } else if (ety == "f32") {
        let f32s = xa_air_opt_loop_emit(tail(msc), "lv_sf", "f32", "l.cvt.f32.f64", vec![head(msc)], fx);
        let f64b = xa_air_opt_loop_emit(tail(f32s), "lv_sb", "f64", "l.cvt.f64.f32", vec![head(f32s)], fx);
        let ceq = xa_air_opt_loop_emit(
            tail(f64b),
            "lv_se",
            "b1",
            "l.fcmp",
            vec![vec![sym("imm-sym"), "oeq"], head(f64b), head(msc)],
            fx
        );
        vec![head(f32s), cons(head(ceq), conds), tail(ceq)]
    } else if (ety == "i32") {
        let tag_p = nth(1, sc_info);
        let su = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(tail(msc), "lv_su", "i64", "l.sar", vec![head(msc), vec![sym("imm-i"), 3]], fx)
        } else {
            msc
        };
        let mul_p = (al_eq(head(expr), sym("bin")) && (nth(1, expr) == "v.mul"));
        let lo = (if al_truthy(&(mul_p)) { -32768 } else { -2147483648 });
        let hi = (if al_truthy(&(mul_p)) { 32767 } else { 2147483647 });
        let cge = xa_air_opt_loop_emit(tail(su), "lv_s1", "b1", "l.ge", vec![head(su), vec![sym("imm-i"), lo]], fx);
        let cle = xa_air_opt_loop_emit(tail(cge), "lv_s2", "b1", "l.le", vec![head(su), vec![sym("imm-i"), hi]], fx);
        vec![head(su), cons(head(cge), cons(head(cle), conds)), tail(cle)]
    } else if (ety == "i8") {
        let tag_p = nth(1, sc_info);
        let tl = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(tail(msc), "lv_tl", "i64", "l.and", vec![head(msc), vec![sym("imm-i"), 7]], fx)
        } else {
            None
        };
        let ct = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(tail(tl), "lv_tf", "b1", "l.eq", vec![head(tl), vec![sym("imm-i"), 0]], fx)
        } else {
            None
        };
        let su = if al_truthy(&(tag_p)) {
            xa_air_opt_loop_emit(tail(ct), "lv_su", "i64", "l.sar", vec![head(msc), vec![sym("imm-i"), 3]], fx)
        } else {
            msc
        };
        let cs0 = (if al_truthy(&(tag_p)) { cons(head(ct), conds) } else { conds });
        let wrap_p = (al_eq(head(expr), sym("bin")) && (nth(1, expr) == "v.add"));
        if al_truthy(&(wrap_p)) {
            vec![head(su), cs0, tail(su)]
        } else {
            let cu = xa_air_opt_loop_emit(tail(su), "lv_s8", "b1", "l.ult", vec![head(su), vec![sym("imm-i"), 256]], fx);
            vec![head(su), cons(head(cu), cs0), tail(cu)]
        }
    } else {
        vec![head(msc), conds, tail(msc)]
    }
}

/// Returns the `i32` overflow tracking kind for a map (`'add`, `'sub`, `'mul`), or nil when no overflow check is needed.
pub fn xa_air_opt_lv_map_ovf_kind(ety: Val, expr: Val) -> Val {
    if ((ety == "i32") && al_eq(head(expr), sym("bin"))) {
        if (nth(1, expr) == "v.add") {
            sym("add")
        } else if (nth(1, expr) == "v.sub") {
            sym("sub")
        } else if (nth(1, expr) == "v.mul") {
            sym("mul")
        } else {
            None
        }
    } else {
        None
    }
}

/// Builds the `v_ovf` exit check block for `i32-vec` add/sub/mul maps: jumps to scalar remainder `H(hvs)` on ok or
/// replays scalar `H(dps)` if any lane overflowed (or exceeded 16-bit safe mul range).
pub fn xa_air_opt_lv_map_ovf_exit(ve_nm: Val, lp: Val, dps: Val, ovf_kind: Val, fx: Val, taken: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvs = xa_air_opt_loop_param_vars(eps0, None);
    let vo_n = xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], tail(r));
    let epx = vec![vec![vo_n, vec![sym("vec"), "i32", 4]]];
    let ms0 = xa_air_opt_loop_ms(map_put(tail(r), vo_n, true));
    let oo = xa_air_opt_lv_red4_i32(vec![sym("var"), vo_n], "l.or", ms0, fx);
    let mask = (if al_eq(ovf_kind, sym("mul")) { -65536 } else { -2147483648 });
    let om = xa_air_opt_loop_emit(
        tail(oo),
        "lv_om",
        "i64",
        "l.and",
        vec![head(oo), vec![sym("imm-i"), mask]],
        fx
    );
    let ok = xa_air_opt_loop_emit(tail(om), "lv_ok", "b1", "l.eq", vec![head(om), vec![sym("imm-i"), 0]], fx);
    xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, epx),
        xa_air_list_to_vec(reverse(tail(ok)[0])),
        xa_air_mk_term(
            "br",
            vec![head(ok), vec![sym("blk-ref"), lp[5], hvs], vec![sym("blk-ref"), lp[5], dps]],
            None,
            None
        ),
        None
    )
}

/// Second half of xa-air-opt-lv-emit-map: a map that also runs on 256-bit vectors (xa-air-opt-lv-map-wide) goes to
/// xa-air-opt-lv-emit-map-dual; otherwise broadcasts any scalar operand and builds `vhdr`, `vbody`, optional `vexit`,
/// and `dblk`.
pub fn xa_air_opt_lv_emit_map_build(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val, dk: Val, pr: Val, mdst: Val, msrcs: Val, conds: Val, ms: Val) -> Val {
    if (xa_air_opt_lv_map_wide(spec) > 0) {
        xa_air_opt_lv_emit_map_dual(fn_, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms)
    } else {
        xa_air_opt_lv_emit_map_w2(fn_, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms)
    }
}

/// Lanes of the 256-bit arm of a family 3 map, or 0 for a 128-bit-only map: every lane of the vector op must be
/// exactly the scalar op and have a register-resident AVX2 form (xa-be-x64-v-binop-opc). `f64` takes 4 lanes for an
/// add, sub, mul, div, axpy or fused FMA (`l.fmsub` and `min`/`max` keep the 2-lane form), `f32` 8 lanes for an add or
/// mul (vaddps / vmulps, each lane correctly rounded like the scalar op it replaces), `i64` 4 lanes for a wrapping
/// add, xor or or, and `i32` 8 or `i8` 32 lanes for an xor or or. An `i32` add, sub or mul, whose overflow tracking
/// needs per-lane AND and SUB forms, keeps the 128-bit loop.
pub fn xa_air_opt_lv_map_wide(spec: Val) -> Val {
    let ety = spec[0];
    let expr = spec[7];
    let vop = (if al_eq(head(expr), sym("bin")) { nth(1, expr) } else { "" });
    let bits_p = ((vop == "v.xor") || (vop == "v.or"));
    if (ety == "f64") {
        if (al_eq(head(expr), sym("axpy")) ||
            (al_eq(head(expr), sym("fused")) && (nth(1, expr) == "l.fma")) ||
            (vop == "v.add") ||
            (vop == "v.sub") ||
            (vop == "v.mul") ||
            (vop == "v.div")) {
            4
        } else {
            0
        }
    } else if (ety == "f32") {
        if ((vop == "v.add") || (vop == "v.mul")) {
            8
        } else {
            0
        }
    } else if (ety == "i64") {
        if (al_truthy(&(bits_p)) || (vop == "v.add")) {
            4
        } else {
            0
        }
    } else if (ety == "i32") {
        if al_truthy(&(bits_p)) {
            8
        } else {
            0
        }
    } else if (ety == "i8") {
        if al_truthy(&(bits_p)) {
            32
        } else {
            0
        }
    } else {
        0
    }
}

/// Materialize each invariant scalar leaf of a fused FMA expression once in the dispatch block.
// local
fn xa_air_opt_lv_fused_mat(ls: Val, lp: Val, fx: Val, am: Val, ms: Val, acc: Val) -> Val {
    if ls.is_none() {
        cons(reverse(acc), ms)
    } else if al_eq(head(head(ls)), sym("vec")) {
        xa_air_opt_lv_fused_mat(tail(ls), lp, fx, am, ms, cons(None, acc))
    } else {
        let r = xa_air_opt_loop_mat(nth(1, head(ls)), lp, fx, am, ms, 0);
        if r.is_none() {
            None
        } else {
            xa_air_opt_lv_fused_mat(tail(ls), lp, fx, am, tail(r), cons(head(r), acc))
        }
    }
}

/// Broadcast each materialized scalar of a fused FMA expression at width `vty` in an arm preheader.
// local
fn xa_air_opt_lv_fused_bcast(scs: Val, vty: Val, ms: Val, fx: Val, acc: Val) -> Val {
    if scs.is_none() {
        cons(reverse(acc), ms)
    } else if head(scs).is_none() {
        xa_air_opt_lv_fused_bcast(tail(scs), vty, ms, fx, cons(None, acc))
    } else {
        let b = xa_air_opt_loop_emit(
            ms,
            "lv_vs",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], head(scs)],
            fx
        );
        xa_air_opt_lv_fused_bcast(tail(scs), vty, tail(b), fx, cons(head(b), acc))
    }
}

/// One arm of a dual-width map at `w` lanes: the vector header `X <= lim` (exit redirected to the `v.zeroupper` block
/// `vz-nm` when given), a preheader `pre-nm` broadcasting the prepared scalar `msc` (nil: none, see
/// xa-air-opt-lv-map-sc-val) at that width, and the map body. Returns (list vhdr-blk pre-blk body-blk vh-name taken
/// hvars).
pub fn xa_air_opt_lv_map_arm(fx: Val, lp: Val, iv: Val, spec: Val, w: i64, lim: Val, msc: Val, mdst: Val, msrcs: Val, pre_nm: Val, vb_nm: Val, vz_nm: Val, vh_args: Val, taken: Val) -> Val {
    let vty = vec![sym("vec"), spec[0], w];
    let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim, None, vb_nm, None, taken);
    let bc = (if al_eq(head(spec[7]), sym("fused")) { xa_air_opt_lv_fused_bcast(msc, vty, xa_air_opt_loop_ms(nth(5, vh)), fx, None) } else { (if msc.is_none() { cons(None, xa_air_opt_loop_ms(nth(5, vh))) } else { xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(nth(5, vh)),
        "lv_vs",
        vty,
        "v.broadcast",
        vec![vec![sym("imm-type"), vty], msc],
        fx
    ) }) });
    let spw = vec![spec[0], spec[1], spec[2], w, spec[4], spec[5], spec[6], spec[7]];
    let body = xa_air_opt_lv_map_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), mdst, msrcs, head(bc), None, None, iv, spw, vty, fx, tail(bc)[1]);
    vec![
        (if vz_nm.is_none() { nth(0, vh) } else { xa_air_opt_lv_avx2_hexit(nth(0, vh), vz_nm) }),
        xa_air_mk_blk(
            -1,
            pre_nm,
            None,
            xa_air_list_to_vec(reverse(tail(bc)[0])),
            xa_air_opt_loop_jump(vec![sym("blk-ref"), nth(1, vh), vh_args]),
            None
        ),
        head(body),
        nth(1, vh),
        tail(body),
        nth(2, vh)
    ]
}

/// Dual-width elementwise map: the dispatch of xa-air-opt-lv-emit-map (bounds, writability and disjointness) also
/// prepares the scalar operand once (xa-air-opt-lv-map-sc-val, its guards joining the dispatch conditions) and the
/// wide limit L - W step for the W = xa-air-opt-lv-map-wide lanes (exact: the 128-bit conditions give L >= W/2 step >=
/// 0), then an `lv-avx2` select (xa-air-opt-lv-avx2-sel) picks the W-lane loop (its broadcast in its own preheader,
/// exit through `v.zeroupper`) or the 128-bit loop; both leave fewer than one vector of iterations to the original
/// scalar loop. Returns (new-fn . (vh2-name vh4-name)) or nil.
pub fn xa_air_opt_lv_emit_map_dual(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val, dk: Val, pr: Val, mdst: Val, msrcs: Val, conds: Val, ms: Val) -> Val {
    let expr = spec[7];
    let scv = if al_eq(head(expr), sym("fused")) {
        {
            let fm = xa_air_opt_lv_fused_mat(nth(2, expr), lp, fx, dk[2], ms, None);
            if fm.is_none() {
                None
            } else {
                vec![head(fm), conds, tail(fm)]
            }
        }
    } else {
        xa_air_opt_lv_map_sc_val(spec[0], expr, lp, fx, dk[2], conds, ms)
    };
    let wide = xa_air_opt_lv_map_wide(spec);
    if scv.is_none() {
        None
    } else {
        let l4 = xa_air_opt_loop_emit(
            nth(2, scv),
            "lv_v4",
            "i64",
            "l.sub",
            vec![pr[2], vec![sym("imm-i"), al_wrap((wide * iv[5]))]],
            fx
        );
        let all = xa_air_opt_loop_all(nth(1, scv), tail(l4), fx);
        let nm = xa_air_opt_lv_u_dual_names(lp, fx, tail(all)[1]);
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let pwf_idx = spec[6];
        let vh_args = if (pwf_idx >= 0) {
            xa_air_opt_lv_set_nth(dps, pwf_idx, vec![sym("imm-i"), 1], 0, None)
        } else {
            dps
        };
        let arm2 = xa_air_opt_lv_map_arm(fx, lp, iv, spec, spec[3], pr[1], nth(0, scv), mdst, msrcs, nm[3], nm[5], None, vh_args, nm[7]);
        let arm4 = xa_air_opt_lv_map_arm(fx, lp, iv, spec, wide, head(l4), nth(0, scv), mdst, msrcs, nm[2], nm[4], nm[6], vh_args, nth(4, arm2));
        let sel = xa_air_opt_lv_avx2_sel(nm[1], nm[2], nm[3], nth(4, arm4), fx);
        let dblk = xa_air_opt_loop_disp_blk(
            dk,
            tail(all),
            xa_air_mk_term(
                "br",
                vec![head(all), vec![sym("blk-ref"), nm[1], None], vec![sym("blk-ref"), lp[5], dps]],
                None,
                None
            )
        );
        let vz = xa_air_opt_lv_avx2_vz(nm[6], lp[5], nth(5, arm4));
        cons(
            xa_air_opt_lv_avx2_eff(xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![
                    dblk,
                    head(sel),
                    nth(1, arm4),
                    nth(0, arm4),
                    nth(2, arm4),
                    vz,
                    nth(1, arm2),
                    nth(0, arm2),
                    nth(2, arm2)
                ],
                dk[0]
            )),
            vec![nth(3, arm2), nth(3, arm4)]
        )
    }
}

/// The 2-lane (or single-width) map build of xa-air-opt-lv-emit-map-build: broadcasts any scalar operand, builds
/// `vhdr`, `vbody`, optional `vexit`, and `dblk`.
pub fn xa_air_opt_lv_emit_map_w2(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val, dk: Val, pr: Val, mdst: Val, msrcs: Val, conds: Val, ms: Val) -> Val {
    let ety = spec[0];
    let lanes = spec[3];
    let vty = vec![sym("vec"), ety, lanes];
    let expr = spec[7];
    let ovf_k = xa_air_opt_lv_map_ovf_kind(ety, expr);
    let scp = if al_eq(head(expr), sym("fused")) {
        xa_air_opt_lv_fused_broadcasts(nth(2, expr), vty, lp, fx, dk[2], conds, ms, None)
    } else {
        xa_air_opt_lv_map_prep_sc(ety, vty, expr, lp, fx, dk[2], conds, ms)
    };
    if scp.is_none() {
        None
    } else {
        let vsc = nth(0, scp);
        let vz = if (!ovf_k.is_none()) {
            xa_air_opt_loop_emit(
                nth(2, scp),
                "lv_vz",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 0]],
                fx
            )
        } else {
            cons(None, nth(2, scp))
        };
        let vb = if al_eq(ovf_k, sym("mul")) {
            xa_air_opt_loop_emit(
                tail(vz),
                "lv_vm",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 32768]],
                fx
            )
        } else {
            cons(None, tail(vz))
        };
        let all = xa_air_opt_loop_all(nth(1, scp), tail(vb), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let ve_nm = if (!ovf_k.is_none()) {
            xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, true))
        } else {
            None
        };
        let tk1 = if (!ovf_k.is_none()) {
            map_put(map_put(tk0, vb_nm, true), ve_nm, true)
        } else {
            map_put(tk0, vb_nm, true)
        };
        let vo_nm = (if (!ovf_k.is_none()) { xa_air_opt_licm_fresh("lv_vo", "_", 0, fx[2], tk1) } else { None });
        let eps = (if (!ovf_k.is_none()) { vec![vec![vo_nm, vty]] } else { None });
        let tk2 = (if (!ovf_k.is_none()) { map_put(tk1, vo_nm, true) } else { tk1 });
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk2);
        let vbody_r = xa_air_opt_lv_map_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), mdst, msrcs, vsc, head(vb), ovf_k, iv, spec, vty, fx, nth(5, vh));
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let pwf_idx = spec[6];
        let vh_args0 = if (pwf_idx >= 0) {
            xa_air_opt_lv_set_nth(dps, pwf_idx, vec![sym("imm-i"), 1], 0, None)
        } else {
            dps
        };
        let vh_args = (if (!ovf_k.is_none()) { append(vh_args0, vec![head(vz)]) } else { vh_args0 });
        let dterm = xa_air_mk_term(
            "br",
            vec![head(all), vec![sym("blk-ref"), nth(1, vh), vh_args], vec![sym("blk-ref"), lp[5], dps]],
            None,
            None
        );
        let dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm);
        let new_blks = if (!ovf_k.is_none()) {
            vec![
                dblk,
                nth(0, vh),
                head(vbody_r),
                xa_air_opt_lv_map_ovf_exit(ve_nm, lp, dps, ovf_k, fx, tail(vbody_r))
            ]
        } else {
            vec![dblk, nth(0, vh), head(vbody_r)]
        };
        cons(xa_air_opt_loop_assemble(fn_, fx, lp, HashMap::new(), new_blks, dk[0]), nth(1, vh))
    }
}

/// Materialize each invariant fused operand once, leaving a nil slot for each vector load.
pub fn xa_air_opt_lv_fused_broadcasts(ls: Val, vty: Val, lp: Val, fx: Val, am: Val, conds: Val, ms: Val, acc: Val) -> Val {
    if ls.is_none() {
        vec![reverse(acc), conds, ms]
    } else if al_eq(head(head(ls)), sym("vec")) {
        xa_air_opt_lv_fused_broadcasts(tail(ls), vty, lp, fx, am, conds, ms, cons(None, acc))
    } else {
        let r = xa_air_opt_loop_mat(nth(1, head(ls)), lp, fx, am, ms, 0);
        if r.is_none() {
            None
        } else {
            let b = xa_air_opt_loop_emit(
                tail(r),
                "lv_vs",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], head(r)],
                fx
            );
            xa_air_opt_lv_fused_broadcasts(tail(ls), vty, lp, fx, am, conds, tail(b), cons(head(b), acc))
        }
    }
}

/// Multiply peeled lanes by +1 before fusion to preserve the scalar conversions' NaN quieting order.
// local
fn xa_air_opt_lv_fused_quiet(r: Val, vty: Val, fx: Val) -> Val {
    let one = xa_air_opt_loop_emit(
        tail(r),
        "lv_f1",
        vty,
        "v.broadcast",
        vec![vec![sym("imm-type"), vty], vec![sym("imm-f"), "1.0"]],
        fx
    );
    xa_air_opt_loop_emit(tail(one), "lv_fq", vty, "v.mul", vec![head(r), head(one)], fx)
}

/// Assemble ordered FMA operands from vector loads and preheader broadcasts.
pub fn xa_air_opt_lv_fused_loads(srcs: Val, scs: Val, leaves: Val, off: Val, vty: Val, ms: Val, fx: Val, acc: Val) -> Val {
    if scs.is_none() {
        cons(reverse(acc), ms)
    } else if al_truthy(&(head(scs))) {
        xa_air_opt_lv_fused_loads(srcs, tail(scs), tail(leaves), off, vty, ms, fx, cons(head(scs), acc))
    } else {
        let r = xa_air_opt_loop_emit(
            ms,
            "lv_fl",
            vty,
            "v.load",
            vec![vec![sym("imm-type"), vty], head(srcs), off],
            fx
        );
        let q = (if al_truthy(&(nth(2, head(leaves)))) { xa_air_opt_lv_fused_quiet(r, vty, fx) } else { r });
        xa_air_opt_lv_fused_loads(tail(srcs), tail(scs), tail(leaves), off, vty, tail(q), fx, cons(head(q), acc))
    }
}

/// Lower a fused negative product per lane: no portable vector FMSUB, and negating a multiplicand changes NaN bits.
pub fn xa_air_opt_lv_fmsub_stores(args: Val, dst: Val, off: Val, vty: Val, k: i64, ms: Val, fx: Val) -> Val {
    if (k == nth(2, vty)) {
        ms
    } else {
        let ety = nth(1, vty);
        let ty = vec![sym("imm-type"), ety];
        let ix = vec![sym("imm-i"), k];
        let a = xa_air_opt_loop_emit(ms, "lv_fa", ety, "v.extract", vec![ty, nth(0, args), ix], fx);
        let b = xa_air_opt_loop_emit(tail(a), "lv_fb", ety, "v.extract", vec![ty, nth(1, args), ix], fx);
        let c = xa_air_opt_loop_emit(tail(b), "lv_fc", ety, "v.extract", vec![ty, nth(2, args), ix], fx);
        let r = xa_air_opt_loop_emit(tail(c), "lv_fs", ety, "l.fmsub", vec![head(a), head(b), head(c)], fx);
        let delta = al_wrap((k * (if (ety == "f64") { 8 } else { 4 })));
        let st = xa_air_mk_inst(
            None,
            "l.storex",
            vec![ty, dst, off, vec![sym("imm-i"), 1], vec![sym("imm-i"), delta], head(r)],
            None,
            None,
            None
        );
        let m = tail(r);
        xa_air_opt_lv_fmsub_stores(args, dst, off, vty, al_wrap((k + 1)), vec![cons(st, m[0]), m[1], m[2]], fx)
    }
}

/// Emit a fused map body after alias and bounds proofs, without changing the scalar epilogue.
pub fn xa_air_opt_lv_fused_map_store(expr: Val, msrcs: Val, vsc: Val, mdst: Val, off: Val, vty: Val, fx: Val) -> Val {
    let r = xa_air_opt_lv_fused_loads(msrcs, vsc, nth(2, expr), head(off), vty, tail(off), fx, None);
    if (nth(1, expr) == "l.fmsub") {
        xa_air_opt_lv_fmsub_stores(head(r), mdst, head(off), vty, 0, tail(r), fx)
    } else {
        let v = xa_air_opt_loop_emit(tail(r), "lv_fm", vty, "v.fma", head(r), fx);
        let st = xa_air_mk_inst(
            None,
            "v.store",
            vec![vec![sym("imm-type"), vty], mdst, head(off), head(v)],
            None,
            None,
            None
        );
        let m = tail(v);
        vec![cons(st, m[0]), m[1], m[2]]
    }
}

/// Updates `v_ovf` in `i32-vec` add/sub/mul map bodies: returns `(vo2 . state)`.
pub fn xa_air_opt_lv_map_ovf_step(ovf_k: Val, vo: Val, o0: Val, o1: Val, res: Val, v32k: Val, vty: Val, ms: Val, fx: Val) -> Val {
    if al_eq(ovf_k, sym("add")) {
        let x0 = xa_air_opt_loop_emit(ms, "lv_x0", vty, "v.xor", vec![o0, res], fx);
        let x1 = xa_air_opt_loop_emit(tail(x0), "lv_x1", vty, "v.xor", vec![o1, res], fx);
        let an = xa_air_opt_loop_emit(tail(x1), "lv_oa", vty, "v.and", vec![head(x0), head(x1)], fx);
        xa_air_opt_loop_emit(tail(an), "lv_vo", vty, "v.or", vec![vo, head(an)], fx)
    } else if al_eq(ovf_k, sym("sub")) {
        let x0 = xa_air_opt_loop_emit(ms, "lv_x0", vty, "v.xor", vec![o0, o1], fx);
        let x1 = xa_air_opt_loop_emit(tail(x0), "lv_x1", vty, "v.xor", vec![o0, res], fx);
        let an = xa_air_opt_loop_emit(tail(x1), "lv_oa", vty, "v.and", vec![head(x0), head(x1)], fx);
        xa_air_opt_loop_emit(tail(an), "lv_vo", vty, "v.or", vec![vo, head(an)], fx)
    } else {
        let b0 = xa_air_opt_loop_emit(ms, "lv_b0", vty, "v.add", vec![o0, v32k], fx);
        let b1 = xa_air_opt_loop_emit(tail(b0), "lv_b1", vty, "v.add", vec![o1, v32k], fx);
        let or0 = xa_air_opt_loop_emit(tail(b1), "lv_or", vty, "v.or", vec![head(b0), head(b1)], fx);
        xa_air_opt_loop_emit(tail(or0), "lv_vo", vty, "v.or", vec![vo, head(or0)], fx)
    }
}

/// Builds the 128-bit SIMD elementwise map body block: returns `(blk . taken)`.
pub fn xa_air_opt_lv_map_body(vb_nm: Val, vh_nm: Val, hvars: Val, evars: Val, xv: Val, mdst: Val, msrcs: Val, vsc: Val, v32k: Val, ovf_k: Val, iv: Val, spec: Val, vty: Val, fx: Val, taken: Val) -> Val {
    let ms0 = xa_air_opt_loop_ms(taken);
    let sc = spec[2];
    let lanes = spec[3];
    let off = xa_air_opt_lv_byte_off(xv, iv, sc, 11, ms0, fx);
    let expr = spec[7];
    let comp = (if al_eq(head(expr), sym("fused")) { None } else { (if al_eq(head(expr), sym("axpy")) { {
        let la = xa_air_opt_loop_emit(
            tail(off),
            "lv_la",
            vty,
            "v.load",
            vec![vec![sym("imm-type"), vty], nth(0, msrcs), head(off)],
            fx
        );
        let lb = xa_air_opt_loop_emit(
            tail(la),
            "lv_lb",
            vty,
            "v.load",
            vec![vec![sym("imm-type"), vty], nth(1, msrcs), head(off)],
            fx
        );
        let margs = (if al_truthy(&(nth(4, expr))) { vec![vsc, head(la)] } else { vec![head(la), vsc] });
        let mp = xa_air_opt_loop_emit(tail(lb), "lv_mp", vty, "v.mul", margs, fx);
        let aargs = (if al_truthy(&(nth(5, expr))) { vec![head(lb), head(mp)] } else { vec![head(mp), head(lb)] });
        let ad = xa_air_opt_loop_emit(tail(mp), "lv_ad", vty, "v.add", aargs, fx);
        vec![head(ad), head(la), head(lb), tail(ad)]
    } } else { {
        let l0 = nth(2, expr);
        let l1 = nth(3, expr);
        let o0 = if al_eq(head(l0), sym("vec")) {
            xa_air_opt_loop_emit(
                tail(off),
                "lv_la",
                vty,
                "v.load",
                vec![vec![sym("imm-type"), vty], nth(0, msrcs), head(off)],
                fx
            )
        } else {
            cons(vsc, tail(off))
        };
        let s1 = (if al_eq(head(l0), sym("vec")) { nth(1, msrcs) } else { nth(0, msrcs) });
        let o1 = if al_eq(head(l1), sym("vec")) {
            xa_air_opt_loop_emit(
                tail(o0),
                "lv_lb",
                vty,
                "v.load",
                vec![vec![sym("imm-type"), vty], s1, head(off)],
                fx
            )
        } else {
            cons(vsc, tail(o0))
        };
        let vr = xa_air_opt_loop_emit(tail(o1), "lv_vr", vty, nth(1, expr), vec![head(o0), head(o1)], fx);
        vec![head(vr), head(o0), head(o1), tail(vr)]
    } }) });
    let ms1 = if comp.is_none() {
        xa_air_opt_lv_fused_map_store(expr, msrcs, vsc, mdst, off, vty, fx)
    } else {
        {
            let st_ins = xa_air_mk_inst(
                None,
                "v.store",
                vec![vec![sym("imm-type"), vty], mdst, head(off), nth(0, comp)],
                None,
                None,
                None
            );
            vec![cons(st_ins, (nth(3, comp))[0]), (nth(3, comp))[1], (nth(3, comp))[2]]
        }
    };
    let vo2 = if (!ovf_k.is_none()) {
        xa_air_opt_lv_map_ovf_step(ovf_k, nth(0, evars), nth(1, comp), nth(2, comp), nth(0, comp), v32k, vty, ms1, fx)
    } else {
        cons(None, ms1)
    };
    let in_ = xa_air_opt_lv_step_iv(xv, iv, lanes, tail(vo2), fx);
    let args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None);
    let args2 = (if (!ovf_k.is_none()) { append(args1, vec![head(vo2)]) } else { args1 });
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, args2]),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Matches an `i32-vec` sum (1 load) or dot-product (2 loads) reduction loop: returns `#(kind srcA srcB aidx aval)` or nil.
pub fn xa_air_opt_lv_match_i32_sumdot(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let bids = lp[2];
    let tbid = fx[1].get(nth(1, iv[6]));
    let tblk = (if numberp(tbid) { al_vec_ref(blocks, tbid) } else { None });
    let mc = if tblk.is_none() {
        None
    } else {
        xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0)
    };
    if (!((xa_list_len(bids) == 2) &&
        numberp(tbid) &&
        (tbid == lp[3]) &&
        al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk))) &&
        ((mc == cons(1, 0)) || (mc == cons(2, 0))))) {
        None
    } else {
        xa_air_opt_lv_find_i32_sd_param(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0, head(mc), lp, iv, fx)
    }
}

/// Finds the unique non-IV varying header parameter that accumulates an `i32-vec` sum or dot-product.
pub fn xa_air_opt_lv_find_i32_sd_param(hps: Val, k: i64, nl: i64, lp: Val, iv: Val, fx: Val) -> Val {
    if hps.is_none() {
        None
    } else {
        let p = head(hps);
        let pn = nth(0, p);
        let pty = nth(1, p);
        let la = nth(k, lp[6]);
        if ((k == iv[0]) || (la == vec![sym("var"), pn])) {
            xa_air_opt_lv_find_i32_sd_param(tail(hps), al_wrap((k + 1)), nl, lp, iv, fx)
        } else {
            let aval = (pty == "val");
            let w = (if (al_truthy(&(aval)) && (xa_air_opt_loop_def_op(la, fx) == "l.fix.word")) { head(xa_air_opt_loop_def_args(la, fx)) } else { (if (pty == "i64") { la } else { None }) });
            let wa = if ((!w.is_none()) && (xa_air_opt_loop_def_op(w, fx) == "l.add")) {
                xa_air_opt_loop_def_args(w, fx)
            } else {
                None
            };
            let hps0 = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
            if (!((!wa.is_none()) &&
                (xa_list_len(wa) == 2) &&
                ((!al_truthy(&(aval))) || al_truthy(&(xa_air_opt_loop_fix_param_p(pn, lp, fx)))) &&
                al_truthy(&(xa_air_opt_lv_other_inv_p(hps0, 0, iv[0], vec![k], lp, fx))))) {
                None
            } else {
                let o0 = xa_air_opt_loop_x_p(nth(0, wa), pn, aval, fx);
                let o1 = xa_air_opt_loop_x_p(nth(1, wa), pn, aval, fx);
                let eop = (if al_truthy(&(o0)) { nth(1, wa) } else { (if al_truthy(&(o1)) { nth(0, wa) } else { None }) });
                if eop.is_none() {
                    None
                } else if (nl == 1) {
                    let s = xa_air_opt_lv_i32_load(eop, aval, lp, iv, fx);
                    if s.is_none() {
                        None
                    } else {
                        vec![sym("sum"), s, None, k, aval]
                    }
                } else if (xa_air_opt_loop_def_op(eop, fx) == "l.mul") {
                    let ma = xa_air_opt_loop_def_args(eop, fx);
                    let s0 = xa_air_opt_lv_i32_load(nth(0, ma), None, lp, iv, fx);
                    let s1 = xa_air_opt_lv_i32_load(nth(1, ma), aval, lp, iv, fx);
                    let t0 = if (al_truthy(&(aval)) && (s0.is_none() || s1.is_none())) {
                        xa_air_opt_lv_i32_load(nth(0, ma), true, lp, iv, fx)
                    } else {
                        None
                    };
                    let t1 = (if (!t0.is_none()) { xa_air_opt_lv_i32_load(nth(1, ma), None, lp, iv, fx) } else { None });
                    if ((!s0.is_none()) && (!s1.is_none())) {
                        vec![sym("dot"), s0, s1, k, aval]
                    } else if ((!t0.is_none()) && (!t1.is_none())) {
                        vec![sym("dot"), t0, t1, k, aval]
                    } else {
                        xa_air_opt_lv_match_u8_mul(ma, k, aval, lp, iv, fx)
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Emits the 4-wide `v4i32` sum or dot-product loop with exact signed-32 overflow fallback to scalar `H(dps)`.
pub fn xa_air_opt_lv_emit_i32_sumdot(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let dot_p = al_eq(spec[0], sym("dot"));
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 4);
    let msa = (if pr.is_none() { None } else { xa_air_opt_loop_mat(spec[1], lp, fx, am, pr[4], 0) });
    let msb = (if msa.is_none() { None } else { (if al_truthy(&(dot_p)) { xa_air_opt_loop_mat(spec[2], lp, fx, am, tail(msa), 0) } else { cons(None, tail(msa)) }) });
    if msb.is_none() {
        None
    } else {
        let vty = vec![sym("vec"), "i32", 4];
        let cla = xa_air_opt_lv_chk_len(head(msa), 3, pr[3], tail(msb), fx);
        let clb = if al_truthy(&(dot_p)) {
            xa_air_opt_lv_chk_len(head(msb), 3, pr[3], tail(cla), fx)
        } else {
            {
                let b0 = xa_air_opt_loop_b0(iv, dk, tail(cla), fx);
                let tc = xa_air_opt_loop_emit(tail(b0), "lv_tc", "i64", "l.sub", vec![pr[2], head(b0)], fx);
                xa_air_opt_loop_emit(
                    tail(tc),
                    "lv_cm",
                    "b1",
                    "l.le",
                    vec![head(tc), vec![sym("imm-i"), (if al_truthy(&(iv[2])) { 2097152 } else { 262144 })]],
                    fx
                )
            }
        };
        let vz = xa_air_opt_loop_emit(
            tail(clb),
            "lv_vz",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 0]],
            fx
        );
        let vb = xa_air_opt_loop_emit(
            tail(vz),
            "lv_vb",
            vty,
            "v.broadcast",
            vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 32768]],
            fx
        );
        let vg = if al_truthy(&(dot_p)) {
            xa_air_opt_loop_emit(
                tail(vb),
                "lv_vg",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 1073741824]],
                fx
            )
        } else {
            cons(None, tail(vb))
        };
        let cs = cons(head(clb), cons(head(cla), pr[0]));
        let all = xa_air_opt_loop_all(cs, tail(vg), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, true));
        let tk1 = map_put(map_put(tk0, vb_nm, true), ve_nm, true);
        let va_n = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], tk1);
        let vo_n = xa_air_opt_licm_fresh("lv_vo", "_", 0, fx[2], map_put(tk1, va_n, true));
        let vr_n = if al_truthy(&(dot_p)) {
            xa_air_opt_licm_fresh("lv_vr", "_", 0, fx[2], map_put(map_put(tk1, va_n, true), vo_n, true))
        } else {
            None
        };
        let eps = if al_truthy(&(dot_p)) {
            vec![vec![va_n, vty], vec![vo_n, vty], vec![vr_n, vty]]
        } else {
            vec![vec![va_n, vty], vec![vo_n, vty]]
        };
        let tk2 = if al_truthy(&(dot_p)) {
            map_put(map_put(map_put(tk1, va_n, true), vo_n, true), vr_n, true)
        } else {
            map_put(map_put(tk1, va_n, true), vo_n, true)
        };
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk2);
        let vbody = xa_air_opt_lv_i32_sd_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), head(msa), head(msb), cons(head(vb), head(vg)), iv, dot_p, fx, nth(5, vh));
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let vexit = xa_air_opt_lv_i32_sd_exit(ve_nm, lp, dps, spec, fx, tail(vbody));
        let init_e = if al_truthy(&(dot_p)) {
            vec![head(vz), head(vz), head(vz)]
        } else {
            vec![head(vz), head(vz)]
        };
        let dterm = xa_air_mk_term(
            "br",
            vec![
                head(all),
                vec![sym("blk-ref"), nth(1, vh), append(dps, init_e)],
                vec![sym("blk-ref"), lp[5], dps]
            ],
            None,
            None
        );
        let dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm);
        cons(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![dblk, nth(0, vh), head(vbody), vexit],
                dk[0]
            ),
            nth(1, vh)
        )
    }
}

/// Builds the 4-wide `v4i32` sum/dot body block with overflow and range tracking.
pub fn xa_air_opt_lv_i32_sd_body(vb_nm: Val, vh_nm: Val, hvars: Val, evars: Val, xv: Val, msa: Val, msb: Val, vk: Val, iv: Val, dot_p: Val, fx: Val, taken: Val) -> Val {
    let vty = vec![sym("vec"), "i32", 4];
    let v32k = head(vk);
    let ms0 = xa_air_opt_loop_ms(taken);
    let off = xa_air_opt_lv_byte_off(xv, iv, 4, 11, ms0, fx);
    let la = xa_air_opt_loop_emit(
        tail(off),
        "lv_la",
        vty,
        "v.load",
        vec![vec![sym("imm-type"), vty], msa, head(off)],
        fx
    );
    let step = if al_truthy(&(dot_p)) {
        {
            let lb = xa_air_opt_loop_emit(
                tail(la),
                "lv_lb",
                vty,
                "v.load",
                vec![vec![sym("imm-type"), vty], msb, head(off)],
                fx
            );
            let pr = xa_air_opt_loop_emit(tail(lb), "lv_pr", vty, "v.mul", vec![head(la), head(lb)], fx);
            let rn = xa_air_opt_lv_map_ovf_step(sym("mul"), nth(2, evars), head(la), head(lb), head(pr), v32k, vty, tail(pr), fx);
            let va2 = xa_air_opt_loop_emit(tail(rn), "lv_va", vty, "v.add", vec![nth(0, evars), head(pr)], fx);
            let ag = xa_air_opt_loop_emit(tail(va2), "lv_ag", vty, "v.add", vec![nth(0, evars), tail(vk)], fx);
            let vo2 = xa_air_opt_loop_emit(tail(ag), "lv_vo", vty, "v.or", vec![nth(1, evars), head(ag)], fx);
            vec![vec![head(va2), head(vo2), head(rn)], tail(vo2)]
        }
    } else {
        {
            let va2 = xa_air_opt_loop_emit(tail(la), "lv_va", vty, "v.add", vec![nth(0, evars), head(la)], fx);
            let b0 = xa_air_opt_loop_emit(tail(va2), "lv_b0", vty, "v.add", vec![head(la), v32k], fx);
            let vo2 = xa_air_opt_loop_emit(tail(b0), "lv_vo", vty, "v.or", vec![nth(1, evars), head(b0)], fx);
            vec![vec![head(va2), head(vo2)], tail(vo2)]
        }
    };
    let in_ = xa_air_opt_lv_step_iv(xv, iv, 4, nth(1, step), fx);
    let args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None);
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, append(args1, nth(0, step))]),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Adds an untagged `i64` horizontal sum `sm` into raw or tagged-fixnum accumulator `av`.
pub fn xa_air_opt_lv_add_acc(sm: Val, av: Val, aval: Val, ms: Val, fx: Val) -> Val {
    if al_truthy(&(aval)) {
        let r8 = xa_air_opt_loop_emit(ms, "lv_r8", "i64", "l.shl", vec![sm, vec![sym("imm-i"), 3]], fx);
        let ab = xa_air_opt_loop_emit(tail(r8), "lv_ab", "i64", "l.val.bits", vec![av], fx);
        let ac = xa_air_opt_loop_emit(tail(ab), "lv_ac", "i64", "l.add", vec![head(ab), head(r8)], fx);
        xa_air_opt_loop_emit(tail(ac), "lv_af", "val", "l.fix.word", vec![head(ac)], fx)
    } else {
        xa_air_opt_loop_emit(ms, "lv_ac", "i64", "l.add", vec![av, sm], fx)
    }
}

/// Builds the `v4i32` sum/dot horizontal reduction + overflow/range check exit block.
pub fn xa_air_opt_lv_i32_sd_exit(ve_nm: Val, lp: Val, dps: Val, spec: Val, fx: Val, taken: Val) -> Val {
    let vty = vec![sym("vec"), "i32", 4];
    let dot_p = al_eq(spec[0], sym("dot"));
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvs = xa_air_opt_loop_param_vars(eps0, None);
    let va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r));
    let vo_n = xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], map_put(tail(r), va_n, true));
    let vr_n = if al_truthy(&(dot_p)) {
        xa_air_opt_licm_fresh("lv_er", "_", 0, fx[2], map_put(map_put(tail(r), va_n, true), vo_n, true))
    } else {
        None
    };
    let epx = if al_truthy(&(dot_p)) {
        vec![vec![va_n, vty], vec![vo_n, vty], vec![vr_n, vty]]
    } else {
        vec![vec![va_n, vty], vec![vo_n, vty]]
    };
    let tk1 = if al_truthy(&(dot_p)) {
        map_put(map_put(map_put(tail(r), va_n, true), vo_n, true), vr_n, true)
    } else {
        map_put(map_put(tail(r), va_n, true), vo_n, true)
    };
    let ms0 = xa_air_opt_loop_ms(tk1);
    let sm = xa_air_opt_lv_red4_i32(vec![sym("var"), va_n], "l.add", ms0, fx);
    let aidx = spec[3];
    let av = nth(aidx, hvs);
    let comb = xa_air_opt_lv_add_acc(head(sm), av, spec[4], tail(sm), fx);
    let rem_args = xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None);
    let oo = xa_air_opt_lv_red4_i32(vec![sym("var"), vo_n], "l.or", tail(comb), fx);
    let om = xa_air_opt_loop_emit(
        tail(oo),
        "lv_om",
        "i64",
        "l.and",
        vec![head(oo), vec![sym("imm-i"), (if al_truthy(&(dot_p)) { -2147483648 } else { -65536 })]],
        fx
    );
    let chk = if al_truthy(&(dot_p)) {
        {
            let ro = xa_air_opt_lv_red4_i32(vec![sym("var"), vr_n], "l.or", tail(om), fx);
            let rm = xa_air_opt_loop_emit(
                tail(ro),
                "lv_rm",
                "i64",
                "l.and",
                vec![head(ro), vec![sym("imm-i"), -65536]],
                fx
            );
            xa_air_opt_loop_emit(tail(rm), "lv_ob", "i64", "l.or", vec![head(om), head(rm)], fx)
        }
    } else {
        om
    };
    let ok = xa_air_opt_loop_emit(tail(chk), "lv_ok", "b1", "l.eq", vec![head(chk), vec![sym("imm-i"), 0]], fx);
    xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, epx),
        xa_air_list_to_vec(reverse(tail(ok)[0])),
        xa_air_mk_term(
            "br",
            vec![head(ok), vec![sym("blk-ref"), lp[5], rem_args], vec![sym("blk-ref"), lp[5], dps]],
            None,
            None
        ),
        None
    )
}

/// Classifies `(br (cmp c0 c1) (J t-arg) (J f-arg))` as `("v.min" . acc-first-p)` or `("v.max" . acc-first-p)`, or nil.
pub fn xa_air_opt_lv_mm_dir(cop: Val, c0: Val, c1: Val, x_cmp: Val, a_cmp: Val, t_is_x: Val) -> Val {
    let lt_p = ((cop == "l.lt") || ((cop == "l.le") || (cop == "olt")));
    let gt_p = ((cop == "l.gt") || ((cop == "l.ge") || (cop == "ogt")));
    if (al_truthy(&(t_is_x)) && (c0 == x_cmp) && (c1 == a_cmp)) {
        if al_truthy(&(lt_p)) {
            cons("v.min", None)
        } else if al_truthy(&(gt_p)) {
            cons("v.max", None)
        } else {
            None
        }
    } else if (al_truthy(&(t_is_x)) && (c0 == a_cmp) && (c1 == x_cmp)) {
        if al_truthy(&(gt_p)) {
            cons("v.min", None)
        } else if al_truthy(&(lt_p)) {
            cons("v.max", None)
        } else {
            None
        }
    } else if ((!al_truthy(&(t_is_x))) && (c0 == a_cmp) && (c1 == x_cmp)) {
        if al_truthy(&(lt_p)) {
            cons("v.min", true)
        } else if al_truthy(&(gt_p)) {
            cons("v.max", true)
        } else {
            None
        }
    } else if ((!al_truthy(&(t_is_x))) && (c0 == x_cmp) && (c1 == a_cmp)) {
        if al_truthy(&(gt_p)) {
            cons("v.min", true)
        } else if al_truthy(&(lt_p)) {
            cons("v.max", true)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from a `br` diamond or if-converted `l.select` latch.
pub fn xa_air_opt_lv_int_mm_br(cblk: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let cterm = xa_air_blk_term(cblk);
    let cargs = (if cterm.is_none() { None } else { xa_air_term_args(cterm) });
    let lbid = lp[3];
    let lblk = al_vec_ref(blocks, lbid);
    let lps = xa_air_blk_params(lblk);
    if ((!cterm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(cterm)) == "jump")) {
        xa_air_opt_lv_int_mm_sel(cblk, lp, iv, fx)
    } else if (!((!cterm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(cterm)) == "br") &&
        (xa_list_len(cargs) == 3) &&
        (xa_list_len(lps) == 1) &&
        (xa_air_blk_insts(lblk).len() == 0) &&
        (nth(1, nth(1, cargs)) == xa_air_blk_name(lblk)) &&
        (nth(1, nth(2, cargs)) == xa_air_blk_name(lblk)) &&
        (xa_list_len(nth(2, nth(1, cargs))) == 1) &&
        (xa_list_len(nth(2, nth(2, cargs))) == 1))) {
        None
    } else {
        let cop = xa_air_opt_loop_def_op(nth(0, cargs), fx);
        let ca = xa_air_opt_loop_def_args(nth(0, cargs), fx);
        let ta = head(nth(2, nth(1, cargs)));
        let fa = head(nth(2, nth(2, cargs)));
        let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
        let aidx = xa_air_opt_lv_find_latch_param(hps, 0, nth(0, head(lps)), lp);
        if ((aidx < 0) ||
            (aidx == iv[0]) ||
            (!(xa_list_len(ca) == 2)) ||
            (!(al_truthy(&(xa_air_opt_lv_other_inv_p(hps, 0, iv[0], vec![aidx], lp, fx)))))) {
            None
        } else {
            let p = nth(aidx, hps);
            let pn = nth(0, p);
            let aval = (nth(1, p) == "val");
            let t_is_a = (ta == vec![sym("var"), pn]);
            let f_is_a = (fa == vec![sym("var"), pn]);
            if (!(((nth(1, p) == "i64") ||
                    (al_truthy(&(aval)) && al_truthy(&(xa_air_opt_loop_fix_param_p(pn, lp, fx))))) &&
                ((al_truthy(&(t_is_a)) && (!al_truthy(&(f_is_a)))) ||
                    (al_truthy(&(f_is_a)) && (!al_truthy(&(t_is_a))))))) {
                None
            } else {
                vec![
                    cop,
                    nth(0, ca),
                    nth(1, ca),
                    (if al_truthy(&(f_is_a)) { ta } else { fa }),
                    f_is_a,
                    aidx,
                    aval,
                    pn
                ]
            }
        }
    }
}

/// Finds the header parameter index whose latch arg is `(var vn)`, or -1.
pub fn xa_air_opt_lv_find_latch_param(hps: Val, k: i64, vn: Val, lp: Val) -> Val {
    if hps.is_none() {
        -1
    } else if (nth(k, lp[6]) == vec![sym("var"), vn]) {
        k
    } else {
        xa_air_opt_lv_find_latch_param(tail(hps), al_wrap((k + 1)), vn, lp)
    }
}

/// Recognizes an `i32-vec` or `i64-vec` `min`/`max` reduction (direct 2/3-block or `i64` `chk61` 3/4/6/7-block): returns
/// `#(ety vop src aidx aval chk61)` or nil.
pub fn xa_air_opt_lv_match_int_mm(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let bids = lp[2];
    let nb = xa_list_len(bids);
    let tbid = blkidx.get(nth(1, iv[6]));
    let tblk = (if numberp(tbid) { al_vec_ref(blocks, tbid) } else { None });
    let dres = if (((nb == 2) || (nb == 3)) &&
            (!tblk.is_none()) &&
            al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk))) &&
            al_eq((nb == 2), (tbid == lp[3])) &&
            (xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0) == cons(1, 0))) {
        {
            let b = xa_air_opt_lv_int_mm_br(tblk, lp, iv, fx);
            if b.is_none() {
                None
            } else {
                let xv = nth(3, b);
                let aval = nth(6, b);
                let pn = nth(7, b);
                let xb = if al_truthy(&(aval)) {
                    if (xa_air_opt_loop_def_op(xv, fx) == "l.fix.word") {
                        head(xa_air_opt_loop_def_args(xv, fx))
                    } else {
                        None
                    }
                } else {
                    xv
                };
                let a_cmp = (if al_truthy(&(xa_air_opt_loop_x_p(nth(1, b), pn, aval, fx))) { nth(1, b) } else { (if al_truthy(&(xa_air_opt_loop_x_p(nth(2, b), pn, aval, fx))) { nth(2, b) } else { None }) });
                let dir = if (xb.is_none() || a_cmp.is_none()) {
                    None
                } else {
                    xa_air_opt_lv_mm_dir(nth(0, b), nth(1, b), nth(2, b), xb, a_cmp, nth(4, b))
                };
                let s32 = (if dir.is_none() { None } else { xa_air_opt_lv_i32_load(xb, aval, lp, iv, fx) });
                let s64 = if (dir.is_none() || (!s32.is_none())) {
                    None
                } else {
                    {
                        let el = if al_truthy(&(aval)) {
                            if ((xa_air_opt_loop_def_op(xb, fx) == "l.shl") &&
                                    (nth(1, xa_air_opt_loop_def_args(xb, fx)) == vec![sym("imm-i"), 3])) {
                                nth(0, xa_air_opt_loop_def_args(xb, fx))
                            } else {
                                None
                            }
                        } else {
                            xb
                        };
                        if el.is_none() {
                            None
                        } else {
                            xa_air_opt_lv_loadx_op(el, "i64", 8, 11, "i64-vec", lp, iv, fx)
                        }
                    }
                };
                if (!s32.is_none()) {
                    vec!["i32", head(dir), s32, nth(5, b), aval, None]
                } else if (!s64.is_none()) {
                    vec!["i64", head(dir), s64, nth(5, b), aval, None]
                } else {
                    None
                }
            }
        }
    } else {
        None
    };
    if (!dres.is_none()) {
        dres
    } else if (((nb == 3) || (nb == 4) || (nb == 6) || (nb == 7)) &&
        (!tblk.is_none()) &&
        al_truthy(&(xa_air_opt_lv_noncold_pure_p(bids, blocks))) &&
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0) == cons(1, 0))) {
        xa_air_opt_lv_match_i64_mm_chk61(tblk, lp, iv, fx)
    } else {
        None
    }
}

/// Recognizes the 6/7-block (or 3/4-block direct-trap) user-level `i64-vec-ref` `min`/`max` reduction with 61-bit fixnum check.
pub fn xa_air_opt_lv_match_i64_mm_chk61(tblk: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let nb = xa_list_len(lp[2]);
    let tterm = xa_air_blk_term(tblk);
    let br61 = if ((!tterm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tterm)) == "br")) {
        xa_air_opt_lv_chk61_branch(xa_air_term_args(tterm), lp, iv, fx)
    } else {
        None
    };
    if br61.is_none() {
        None
    } else {
        let src = nth(0, br61);
        let sh_op = nth(1, br61);
        let okb = nth(2, br61);
        let slb = nth(3, br61);
        if (!((!src.is_none()) &&
            numberp(okb) &&
            numberp(slb) &&
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, slb)), "cold"))))) {
            None
        } else if (((nb == 3) || (nb == 4)) &&
            al_eq((nb == 3), (okb == lp[3])) &&
            al_truthy(&(xa_air_opt_lv_trap_blk_p(slb, blocks)))) {
            let b = xa_air_opt_lv_int_mm_br(al_vec_ref(blocks, okb), lp, iv, fx);
            if (b.is_none() ||
                (!(al_truthy(&(nth(6, b))))) ||
                (!((xa_air_opt_loop_def_op(nth(3, b), fx) == "l.fix.word") &&
                    (xa_air_opt_loop_def_args(nth(3, b), fx) == vec![sh_op])))) {
                None
            } else {
                let a_cmp = (if al_truthy(&(xa_air_opt_loop_x_p(nth(1, b), nth(7, b), true, fx))) { nth(1, b) } else { (if al_truthy(&(xa_air_opt_loop_x_p(nth(2, b), nth(7, b), true, fx))) { nth(2, b) } else { None }) });
                let dir = if a_cmp.is_none() {
                    None
                } else {
                    xa_air_opt_lv_mm_dir(nth(0, b), nth(1, b), nth(2, b), sh_op, a_cmp, nth(4, b))
                };
                if dir.is_none() {
                    None
                } else {
                    vec!["i64", head(dir), src, nth(5, b), true, true]
                }
            }
        } else if (!((nb == 6) || (nb == 7))) {
            None
        } else {
            let okt = xa_air_blk_term(al_vec_ref(blocks, okb));
            let ok_ref = if ((!okt.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(okt)) == "jump")) {
                head(xa_air_term_args(okt))
            } else {
                None
            };
            let ok_arg = if ((!ok_ref.is_none()) && (xa_list_len(nth(2, ok_ref)) == 1)) {
                head(nth(2, ok_ref))
            } else {
                None
            };
            let ok_box = (
                (!ok_arg.is_none()) &&
                (
                    (xa_air_opt_loop_def_op(ok_arg, fx) == "l.fix.word") &&
                    (xa_air_opt_loop_def_args(ok_arg, fx) == vec![sh_op])
                )
            );
            let jbid = (if al_truthy(&(ok_box)) { blkidx.get(nth(1, ok_ref)) } else { None });
            let jblk = (if numberp(jbid) { al_vec_ref(blocks, jbid) } else { None });
            let jps = (if jblk.is_none() { None } else { xa_air_blk_params(jblk) });
            let jterm = (if jblk.is_none() { None } else { xa_air_blk_term(jblk) });
            let jargs = (if jterm.is_none() { None } else { xa_air_term_args(jterm) });
            let cbid = if ((!jblk.is_none()) &&
                    (xa_list_len(jps) == 1) &&
                    (!jterm.is_none()) &&
                    (xa_air_opt_licm_opstr(xa_air_term_op(jterm)) == "br") &&
                    al_truthy(&(xa_air_opt_lv_trap_blk_p(blkidx.get(nth(1, nth(2, jargs))), blocks)))) {
                blkidx.get(nth(1, nth(1, jargs)))
            } else {
                None
            };
            let rvar = if (numberp(cbid) && al_eq((nb == 6), (cbid == lp[3]))) {
                xa_air_opt_lv_find_val_bits(xa_air_blk_insts(jblk), 0, xa_air_blk_insts(jblk).len(), nth(0, head(jps)))
            } else {
                None
            };
            if (rvar.is_none() || (!(al_truthy(&(xa_air_opt_lv_fix_tag_cond_p(nth(0, jargs), rvar, fx)))))) {
                None
            } else {
                let b = xa_air_opt_lv_int_mm_br(al_vec_ref(blocks, cbid), lp, iv, fx);
                if (b.is_none() ||
                    (!(al_truthy(&(nth(6, b))))) ||
                    (!(nth(3, b) == vec![sym("var"), nth(0, head(jps))]))) {
                    None
                } else {
                    let a_cmp = (if al_truthy(&(xa_air_opt_loop_x_p(nth(1, b), nth(7, b), true, fx))) { nth(1, b) } else { (if al_truthy(&(xa_air_opt_loop_x_p(nth(2, b), nth(7, b), true, fx))) { nth(2, b) } else { None }) });
                    let dir = if a_cmp.is_none() {
                        None
                    } else {
                        xa_air_opt_lv_mm_dir(nth(0, b), nth(1, b), nth(2, b), rvar, a_cmp, nth(4, b))
                    };
                    if dir.is_none() {
                        None
                    } else {
                        vec!["i64", head(dir), src, nth(5, b), true, true]
                    }
                }
            }
        }
    }
}

/// Emits the 4-wide `v4i32` or 2-wide `v2i64` `min`/`max` reduction loop: returns `(new-fn . vhdr-name)` or nil.
pub fn xa_air_opt_lv_emit_int_mm(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let ety = spec[0];
    let vop = spec[1];
    let i32_p = (ety == "i32");
    let lanes = (if al_truthy(&(i32_p)) { 4 } else { 2 });
    let vty = vec![sym("vec"), ety, lanes];
    let chk61 = spec[5];
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, lanes);
    let msrc = (if pr.is_none() { None } else { xa_air_opt_loop_mat(spec[2], lp, fx, am, pr[4], 0) });
    if msrc.is_none() {
        None
    } else {
        let cl = xa_air_opt_lv_chk_len(head(msrc), 3, pr[3], tail(msrc), fx);
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let va0 = if al_truthy(&(i32_p)) {
            xa_air_opt_loop_emit(
                tail(cl),
                "lv_vi",
                vty,
                "v.broadcast",
                vec![
                    vec![sym("imm-type"), vty],
                    vec![sym("imm-i"), (if (vop == "v.min") { 2147483647 } else { -2147483648 })]
                ],
                fx
            )
        } else {
            {
                let a0 = nth(spec[3], dps);
                let au = if al_truthy(&(spec[4])) {
                    {
                        let ab = xa_air_opt_loop_emit(tail(cl), "lv_ab", "i64", "l.val.bits", vec![a0], fx);
                        xa_air_opt_loop_emit(tail(ab), "lv_au", "i64", "l.sar", vec![head(ab), vec![sym("imm-i"), 3]], fx)
                    }
                } else {
                    cons(a0, tail(cl))
                };
                xa_air_opt_loop_emit(
                    tail(au),
                    "lv_vi",
                    vty,
                    "v.broadcast",
                    vec![vec![sym("imm-type"), vty], head(au)],
                    fx
                )
            }
        };
        let vb = if al_truthy(&(chk61)) {
            xa_air_opt_loop_emit(
                tail(va0),
                "lv_vb",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 1152921504606846976]],
                fx
            )
        } else {
            cons(None, tail(va0))
        };
        let vz = if al_truthy(&(chk61)) {
            xa_air_opt_loop_emit(
                tail(vb),
                "lv_vz",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], vec![sym("imm-i"), 0]],
                fx
            )
        } else {
            cons(None, tail(vb))
        };
        let all = xa_air_opt_loop_all(cons(head(cl), pr[0]), tail(vz), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, true));
        let tk1 = map_put(map_put(tk0, vb_nm, true), ve_nm, true);
        let va_n = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], tk1);
        let vo_n = if al_truthy(&(chk61)) {
            xa_air_opt_licm_fresh("lv_vo", "_", 0, fx[2], map_put(tk1, va_n, true))
        } else {
            None
        };
        let eps = if al_truthy(&(chk61)) {
            vec![vec![va_n, vty], vec![vo_n, vty]]
        } else {
            vec![vec![va_n, vty]]
        };
        let tk2 = if al_truthy(&(chk61)) {
            map_put(map_put(tk1, va_n, true), vo_n, true)
        } else {
            map_put(tk1, va_n, true)
        };
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk2);
        let vbody = xa_air_opt_lv_int_mm_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), head(msrc), head(vb), iv, spec, vty, lanes, fx, nth(5, vh));
        let vexit = xa_air_opt_lv_int_mm_exit(ve_nm, lp, dps, spec, vty, fx, tail(vbody));
        let init_e = (if al_truthy(&(chk61)) { vec![head(va0), head(vz)] } else { vec![head(va0)] });
        let dterm = xa_air_mk_term(
            "br",
            vec![
                head(all),
                vec![sym("blk-ref"), nth(1, vh), append(dps, init_e)],
                vec![sym("blk-ref"), lp[5], dps]
            ],
            None,
            None
        );
        let dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm);
        cons(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![dblk, nth(0, vh), head(vbody), vexit],
                dk[0]
            ),
            nth(1, vh)
        )
    }
}

/// Builds the `i32`/`i64` `min`/`max` reduction loop body: returns `(blk . taken)`.
pub fn xa_air_opt_lv_int_mm_body(vb_nm: Val, vh_nm: Val, hvars: Val, evars: Val, xv: Val, msrc: Val, vbias: Val, iv: Val, spec: Val, vty: Val, lanes: i64, fx: Val, taken: Val) -> Val {
    let sc = (if (lanes == 4) { 4 } else { 8 });
    let ms0 = xa_air_opt_loop_ms(taken);
    let off = xa_air_opt_lv_byte_off(xv, iv, sc, 11, ms0, fx);
    let ld = xa_air_opt_loop_emit(
        tail(off),
        "lv_ld",
        vty,
        "v.load",
        vec![vec![sym("imm-type"), vty], msrc, head(off)],
        fx
    );
    let va2 = xa_air_opt_loop_emit(tail(ld), "lv_va", vty, spec[1], vec![nth(0, evars), head(ld)], fx);
    let vo2 = if al_truthy(&(spec[5])) {
        {
            let bt = xa_air_opt_loop_emit(tail(va2), "lv_bt", vty, "v.add", vec![head(ld), vbias], fx);
            xa_air_opt_loop_emit(tail(bt), "lv_vo", vty, "v.or", vec![nth(1, evars), head(bt)], fx)
        }
    } else {
        cons(None, tail(va2))
    };
    let in_ = xa_air_opt_lv_step_iv(xv, iv, lanes, tail(vo2), fx);
    let args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None);
    let eargs = (if al_truthy(&(spec[5])) { vec![head(va2), head(vo2)] } else { vec![head(va2)] });
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, append(args1, eargs)]),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Emits scalar `i64` min/max of `a` and `b` via `l.lt`/`l.gt` + `l.select`: returns `(res . state)`.
pub fn xa_air_opt_lv_sc_imm(min_p: Val, a: Val, b: Val, ms: Val, fx: Val) -> Val {
    let c = xa_air_opt_loop_emit(
        ms,
        "lv_mc",
        "b1",
        (if al_truthy(&(min_p)) { "l.lt" } else { "l.gt" }),
        vec![a, b],
        fx
    );
    xa_air_opt_loop_emit(tail(c), "lv_ms", "i64", "l.select", vec![head(c), a, b], fx)
}

/// Builds the `i32`/`i64` `min`/`max` horizontal reduction + optional `chk61` exit block.
pub fn xa_air_opt_lv_int_mm_exit(ve_nm: Val, lp: Val, dps: Val, spec: Val, vty: Val, fx: Val, taken: Val) -> Val {
    let i32_p = (spec[0] == "i32");
    let min_p = (spec[1] == "v.min");
    let chk61 = spec[5];
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvs = xa_air_opt_loop_param_vars(eps0, None);
    let va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r));
    let tk1 = map_put(tail(r), va_n, true);
    let vo_n = (if al_truthy(&(chk61)) { xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], tk1) } else { None });
    let epx = if al_truthy(&(chk61)) {
        vec![vec![va_n, vty], vec![vo_n, vty]]
    } else {
        vec![vec![va_n, vty]]
    };
    let ms0 = xa_air_opt_loop_ms((if al_truthy(&(chk61)) { map_put(tk1, vo_n, true) } else { tk1 }));
    let e0 = if al_truthy(&(i32_p)) {
        xa_air_opt_lv_ext_i32(vec![sym("var"), va_n], 0, ms0, fx)
    } else {
        xa_air_opt_loop_emit(
            ms0,
            "lv_e0",
            "i64",
            "v.extract",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), va_n], vec![sym("imm-i"), 0]],
            fx
        )
    };
    let e1 = if al_truthy(&(i32_p)) {
        xa_air_opt_lv_ext_i32(vec![sym("var"), va_n], 1, tail(e0), fx)
    } else {
        xa_air_opt_loop_emit(
            tail(e0),
            "lv_e1",
            "i64",
            "v.extract",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), va_n], vec![sym("imm-i"), 1]],
            fx
        )
    };
    let r01 = xa_air_opt_lv_sc_imm(min_p, head(e0), head(e1), tail(e1), fx);
    let rd = if al_truthy(&(i32_p)) {
        {
            let e2 = xa_air_opt_lv_ext_i32(vec![sym("var"), va_n], 2, tail(r01), fx);
            let e3 = xa_air_opt_lv_ext_i32(vec![sym("var"), va_n], 3, tail(e2), fx);
            let r23 = xa_air_opt_lv_sc_imm(min_p, head(e2), head(e3), tail(e3), fx);
            xa_air_opt_lv_sc_imm(min_p, head(r01), head(r23), tail(r23), fx)
        }
    } else {
        r01
    };
    let aidx = spec[3];
    let av = nth(aidx, hvs);
    let comb = if al_truthy(&(spec[4])) {
        {
            let r8 = xa_air_opt_loop_emit(tail(rd), "lv_r8", "i64", "l.shl", vec![head(rd), vec![sym("imm-i"), 3]], fx);
            let ab = xa_air_opt_loop_emit(tail(r8), "lv_ab", "i64", "l.val.bits", vec![av], fx);
            let ac = xa_air_opt_lv_sc_imm(min_p, head(r8), head(ab), tail(ab), fx);
            xa_air_opt_loop_emit(tail(ac), "lv_af", "val", "l.fix.word", vec![head(ac)], fx)
        }
    } else {
        xa_air_opt_lv_sc_imm(min_p, head(rd), av, tail(rd), fx)
    };
    let rem_args = xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None);
    if (!al_truthy(&(chk61))) {
        xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(comb)[0])),
            xa_air_opt_loop_jump(vec![sym("blk-ref"), lp[5], rem_args]),
            None
        )
    } else {
        let o0 = xa_air_opt_loop_emit(
            tail(comb),
            "lv_o0",
            "i64",
            "v.extract",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), vo_n], vec![sym("imm-i"), 0]],
            fx
        );
        let o1 = xa_air_opt_loop_emit(
            tail(o0),
            "lv_o1",
            "i64",
            "v.extract",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), vo_n], vec![sym("imm-i"), 1]],
            fx
        );
        let oo = xa_air_opt_loop_emit(tail(o1), "lv_oo", "i64", "l.or", vec![head(o0), head(o1)], fx);
        let om = xa_air_opt_loop_emit(
            tail(oo),
            "lv_om",
            "i64",
            "l.and",
            vec![head(oo), vec![sym("imm-i"), -2305843009213693952]],
            fx
        );
        let ok = xa_air_opt_loop_emit(tail(om), "lv_ok", "b1", "l.eq", vec![head(om), vec![sym("imm-i"), 0]], fx);
        xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(ok)[0])),
            xa_air_mk_term(
                "br",
                vec![head(ok), vec![sym("blk-ref"), lp[5], rem_args], vec![sym("blk-ref"), lp[5], dps]],
                None,
                None
            ),
            None
        )
    }
}

/// Match one element-first `f64`/`f32` `min`/`max` op on `(var pn)`: `(list vop xop)` for `l.fmin`/`l.fmax` or `l.select`.
// local
fn xa_air_opt_lv_fmm2_op(la: Val, pn: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(la, fx);
    let args = xa_air_opt_loop_def_args(la, fx);
    let av = vec![sym("var"), pn];
    if (((op == "l.fmin") || (op == "l.fmax")) && (xa_list_len(args) == 2) && (nth(1, args) == av)) {
        vec![(if (op == "l.fmin") { "v.min" } else { "v.max" }), nth(0, args)]
    } else if ((op == "l.select") &&
        (xa_list_len(args) == 3) &&
        (xa_air_opt_loop_def_op(nth(0, args), fx) == "l.fcmp")) {
        let fa = xa_air_opt_loop_def_args(nth(0, args), fx);
        let cc = if ((xa_list_len(fa) == 3) && pairp(nth(0, fa)) && al_eq(head(nth(0, fa)), sym("imm-sym"))) {
            (nth(1, nth(0, fa))).to_string()
        } else {
            None
        };
        let t_is_a = (nth(1, args) == av);
        let f_is_a = (nth(2, args) == av);
        let xop = (if (al_truthy(&(f_is_a)) && (!al_truthy(&(t_is_a)))) { nth(1, args) } else { (if (al_truthy(&(t_is_a)) && (!al_truthy(&(f_is_a)))) { nth(2, args) } else { None }) });
        let dir = if (((cc == "olt") || (cc == "ogt")) && (!xop.is_none())) {
            xa_air_opt_lv_mm_dir(cc, nth(1, fa), nth(2, fa), xop, av, f_is_a)
        } else {
            None
        };
        if ((!dir.is_none()) && (!al_truthy(&(tail(dir))))) {
            vec![head(dir), xop]
        } else {
            None
        }
    } else {
        None
    }
}

/// Match `(l.loadx (type f64) base idx sc 11|19)` at lane `delta` (0 or 1) for unit-stride or 2x-unrolled `min`/`max`.
// local
fn xa_air_opt_lv_fmm2_ld(xop: Val, delta: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let ins = if al_truthy(&(xa_air_opt_licm_var_p(xop))) {
        xa_air_opt_loop_def(nth(1, xop), fx)
    } else {
        None
    };
    let as_ = if ((!ins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.loadx")) {
        xa_air_inst_args(ins)
    } else {
        None
    };
    let pval = iv[2];
    let unit = (if al_truthy(&(pval)) { 8 } else { 1 });
    let sc = (if (xa_list_len(as_) == 5) { xa_air_opt_loop_imm(nth(3, as_)) } else { None });
    let disp = (if (xa_list_len(as_) == 5) { xa_air_opt_loop_imm(nth(4, as_)) } else { None });
    let idx = (if (xa_list_len(as_) == 5) { nth(2, as_) } else { None });
    let idx_ok = (if (delta == 0) { (if (disp == 11) { xa_air_opt_lv_idx_ok_p(idx, sc, 8, iv, fx) } else { None }) } else { (if ((disp == 19) && al_truthy(&(xa_air_opt_lv_idx_ok_p(idx, sc, 8, iv, fx)))) { true } else { (if ((disp == 11) &&
        (sc == (if al_truthy(&(pval)) { 1 } else { 8 })) &&
        (xa_air_opt_loop_def_op(idx, fx) == "l.add")) { {
        let ia = xa_air_opt_loop_def_args(idx, fx);
        if (xa_list_len(ia) == 2) {
            al_or(
                if (xa_air_opt_loop_imm(nth(1, ia)) == unit) {
                    xa_air_opt_lv_idx_ok_p(nth(0, ia), sc, 8, iv, fx)
                } else {
                    None
                },
                || if (xa_air_opt_loop_imm(nth(0, ia)) == unit) {
                    xa_air_opt_lv_idx_ok_p(nth(1, ia), sc, 8, iv, fx)
                } else {
                    None
                }
            )
        } else {
            None
        }
    } } else { None }) }) });
    if (al_truthy(&(idx_ok)) &&
        pairp(nth(0, as_)) &&
        al_eq(head(nth(0, as_)), sym("imm-type")) &&
        ((nth(1, nth(0, as_))).to_string() == "f64") &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) &&
        al_truthy(&(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, as_)), fx[2]), "f64-vec"))) &&
        al_truthy(&(xa_air_opt_loop_inv_p(nth(1, as_), lp, fx)))) {
        nth(1, as_)
    } else {
        None
    }
}

/// Match 2x-unrolled same-acc `min(x[i+1], min(x[i], acc))` (or `max`) returning `(list "f64" vop src)` or nil.
// local
fn xa_air_opt_lv_fmm2_s2(la: Val, pn: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(la, fx);
    let args = xa_air_opt_loop_def_args(la, fx);
    let vop = (if (op == "l.fmin") { "v.min" } else { (if (op == "l.fmax") { "v.max" } else { None }) });
    let s1 = if ((!vop.is_none()) && (xa_list_len(args) == 2)) {
        xa_air_opt_lv_fmm2_ld(nth(0, args), 1, lp, iv, fx)
    } else {
        None
    };
    let m0 = (if s1.is_none() { None } else { xa_air_opt_lv_fmm2_op(nth(1, args), pn, fx) });
    let s0 = if ((!m0.is_none()) && (head(m0) == vop)) {
        xa_air_opt_lv_fmm2_ld(nth(1, m0), 0, lp, iv, fx)
    } else {
        None
    };
    if ((!s0.is_none()) && (s0 == s1)) {
        vec!["f64", vop, s0]
    } else {
        None
    }
}

/// Scan 2-block header params for 1..4 element-first `f64`/`f32` `min`/`max` accumulators (and proven caches): spec or nil.
// local
fn xa_air_opt_lv_find_fmm2_all(hps: Val, k: i64, step2_p: Val, cmap: Val, lp: Val, iv: Val, fx: Val, ety: Val, items: Val, cidxs: Val) -> Val {
    if hps.is_none() {
        if (pairp(items) &&
            (xa_list_len(items) <= 4) &&
            al_truthy(&(xa_air_opt_lv_fmm_cidxs_ok_p(cidxs, items)))) {
            vec![
                ety,
                reverse(items),
                reverse(cidxs),
                (if al_truthy(&(step2_p)) { 1 } else { (if (ety == "f32") { 4 } else { 2 }) })
            ]
        } else {
            None
        }
    } else {
        let p = head(hps);
        let pn = nth(0, p);
        let la = nth(k, lp[6]);
        if ((k == iv[0]) || (la == vec![sym("var"), pn])) {
            xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, ety, items, cidxs)
        } else if (cmap.contains_key(k) &&
            al_truthy(&(xa_air_opt_lv_fmm_cache_la_ok_p(la, pn, cmap.get(k), lp, fx)))) {
            xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, ety, items, cons(cons(k, cmap.get(k)), cidxs))
        } else if (!(nth(1, p) == "f64")) {
            None
        } else if al_truthy(&(step2_p)) {
            let m2 = xa_air_opt_lv_fmm2_s2(la, pn, lp, iv, fx);
            if (m2.is_none() || ((!ety.is_none()) && (!(ety == "f64")))) {
                None
            } else {
                xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, "f64", cons(vec![nth(1, m2), nth(2, m2), k], items), cidxs)
            }
        } else {
            let m1 = xa_air_opt_lv_fmm2_op(la, pn, fx);
            let s64 = if m1.is_none() {
                None
            } else {
                xa_air_opt_lv_loadx_op(nth(1, m1), "f64", 8, 11, "f64-vec", lp, iv, fx)
            };
            let s32 = if (m1.is_none() || (!s64.is_none())) {
                None
            } else {
                xa_air_opt_lv_f32_load(nth(1, m1), lp, iv, fx)
            };
            let nt = (if (!s64.is_none()) { "f64" } else { (if (!s32.is_none()) { "f32" } else { None }) });
            let src = (if (!s64.is_none()) { s64 } else { s32 });
            if (nt.is_none() || ((!ety.is_none()) && (!(ety == nt)))) {
                None
            } else {
                xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, nt, cons(vec![head(m1), src, k], items), cidxs)
            }
        }
    }
}

/// Recognizes 1..4 element-first `f64-vec`/`f32-vec` `min`/`max` reductions (2-block `l.fmin`/`l.fmax`/`l.select`,
/// including 2x-unrolled `step=2` and multi-value `(values lo hi ...)`, or 3-block `br l.fcmp`): `#(ety items cidxs step-k)`.
pub fn xa_air_opt_lv_match_flt_mm(lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let bids = lp[2];
    let nb = xa_list_len(bids);
    let unit = (if al_truthy(&(iv[2])) { 8 } else { 1 });
    let step2_p = (iv[5] == al_wrap((2 * unit)));
    let tbid = blkidx.get(nth(1, iv[6]));
    let tblk = (if numberp(tbid) { al_vec_ref(blocks, tbid) } else { None });
    let mc = if ((!tblk.is_none()) && al_truthy(&(xa_air_opt_lv_pure_blk_p(tblk)))) {
        xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len(), 0, 0)
    } else {
        None
    };
    if (!(((nb == 2) || ((nb == 3) && (!al_truthy(&(step2_p))))) &&
        pairp(mc) &&
        (head(mc) >= 1) &&
        (tail(mc) == 0))) {
        None
    } else if (nb == 2) {
        if (head(mc) > 4) {
            None
        } else {
            let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
            let cmap = xa_air_opt_lv_mv_cache_map(lp, iv, fx);
            xa_air_opt_lv_find_fmm2_all(hps, 0, step2_p, cmap, lp, iv, fx, None, None, None)
        }
    } else if (head(mc) == 1) {
        xa_air_opt_lv_match_flt_mm_3b(tblk, lp, iv, fx)
    } else {
        None
    }
}

/// Matches a 3-block element-first `br (l.fcmp olt/ogt ...)` float reduction loop; a second latch value `cidx` is
/// accepted only as the proven boxed-`f64` cache of the accumulator (xa-air-opt-lv-fmm-cache-p), never as an argmin
/// index, flag or other loop-carried value the vector exit would clobber.
pub fn xa_air_opt_lv_match_flt_mm_3b(tblk: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let lbid = lp[3];
    let lblk = al_vec_ref(blocks, lbid);
    let lps = xa_air_blk_params(lblk);
    let nlps = xa_list_len(lps);
    let tterm = xa_air_blk_term(tblk);
    let targs = (if tterm.is_none() { None } else { xa_air_term_args(tterm) });
    if (!((!tterm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(tterm)) == "br") &&
        (xa_list_len(targs) == 3) &&
        (xa_air_blk_insts(lblk).len() == 0) &&
        ((nlps == 1) || (nlps == 2)) &&
        (nth(1, nth(1, targs)) == xa_air_blk_name(lblk)) &&
        (nth(1, nth(2, targs)) == xa_air_blk_name(lblk)) &&
        (xa_air_opt_loop_def_op(nth(0, targs), fx) == "l.fcmp"))) {
        None
    } else {
        let fa = xa_air_opt_loop_def_args(nth(0, targs), fx);
        let cc = if ((xa_list_len(fa) == 3) && pairp(nth(0, fa)) && al_eq(head(nth(0, fa)), sym("imm-sym"))) {
            (nth(1, nth(0, fa))).to_string()
        } else {
            None
        };
        let t_as = nth(2, nth(1, targs));
        let f_as = nth(2, nth(2, targs));
        let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
        let aidx = xa_air_opt_lv_find_latch_param(hps, 0, nth(0, nth(0, lps)), lp);
        let cidx = (if (nlps == 2) { xa_air_opt_lv_find_latch_param(hps, 0, nth(0, nth(1, lps)), lp) } else { -1 });
        let ok_is = (if (cidx >= 0) { vec![aidx, cidx] } else { vec![aidx] });
        if (!(((cc == "olt") || (cc == "ogt")) &&
            (aidx >= 0) &&
            (!(aidx == iv[0])) &&
            (nth(1, nth(aidx, hps)) == "f64") &&
            ((cidx < 0) || (nth(1, nth(cidx, hps)) == "val")) &&
            al_truthy(&(xa_air_opt_lv_other_inv_p(hps, 0, iv[0], ok_is, lp, fx))))) {
            None
        } else {
            let anm = nth(0, nth(aidx, hps));
            let t_is_a = (nth(0, t_as) == vec![sym("var"), anm]);
            let f_is_a = (nth(0, f_as) == vec![sym("var"), anm]);
            let xop = (if (al_truthy(&(f_is_a)) && (!al_truthy(&(t_is_a)))) { nth(0, t_as) } else { (if (al_truthy(&(t_is_a)) && (!al_truthy(&(f_is_a)))) { nth(0, f_as) } else { None }) });
            let dir = if xop.is_none() {
                None
            } else {
                xa_air_opt_lv_mm_dir(cc, nth(1, fa), nth(2, fa), xop, vec![sym("var"), anm], f_is_a)
            };
            let s64 = if (dir.is_none() || al_truthy(&(tail(dir)))) {
                None
            } else {
                xa_air_opt_lv_loadx_op(xop, "f64", 8, 11, "f64-vec", lp, iv, fx)
            };
            let s32 = if (dir.is_none() || al_truthy(&(tail(dir))) || (!s64.is_none())) {
                None
            } else {
                xa_air_opt_lv_f32_load(xop, lp, iv, fx)
            };
            if (s64.is_none() && s32.is_none()) {
                None
            } else if ((cidx >= 0) &&
                (!(al_truthy(&(xa_air_opt_lv_fmm_cache_p(cidx, aidx, f_is_a, t_as, f_as, lp, iv, fx)))))) {
                None
            } else if (!s64.is_none()) {
                vec![
                    "f64",
                    vec![vec![head(dir), s64, aidx]],
                    (if (cidx >= 0) { vec![cons(cidx, aidx)] } else { None }),
                    2
                ]
            } else {
                vec![
                    "f32",
                    vec![vec![head(dir), s32, aidx]],
                    (if (cidx >= 0) { vec![cons(cidx, aidx)] } else { None }),
                    4
                ]
            }
        }
    }
}

/// True when the second latch value (header parameter `cidx`) is the boxed-`f64` cache h2l keeps beside the unboxed
/// accumulator `aidx`, the only value the vector exit may reset to nil: the loop enters with a box whose payload the
/// accumulator loads, the winning edge passes nil and the other edge the cache unchanged (so the cache is nil or a box
/// of the accumulator's bits), and the exit only re-boxes the accumulator when it is nil (xa-air-opt-lv-fmm-rebox-p).
pub fn xa_air_opt_lv_fmm_cache_p(cidx: i64, aidx: i64, f_is_a: Val, t_as: Val, f_as: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let cnm = nth(0, nth(cidx, hps));
    let win = (if al_truthy(&(f_is_a)) { t_as } else { f_as });
    let keep = (if al_truthy(&(f_is_a)) { f_as } else { t_as });
    let pc = nth(cidx, lp[7]);
    let pacc = nth(aidx, lp[7]);
    let la = xa_air_opt_loop_def_args(pacc, fx);
    if (xa_list_len(win) == 2) {
        if (xa_list_len(keep) == 2) {
            if (nth(1, keep) == vec![sym("var"), cnm]) {
                if (xa_air_opt_loop_def_op(nth(1, win), fx) == "h.const") {
                    if (xa_air_opt_loop_def_args(nth(1, win), fx) == vec![vec![sym("imm-nil")]]) {
                        if al_truthy(&(xa_air_opt_licm_var_p(pc))) {
                            if (xa_air_opt_loop_def_op(pacc, fx) == "l.load") {
                                if (xa_list_len(la) == 3) {
                                    if pairp(nth(0, la)) {
                                        if al_eq(head(nth(0, la)), sym("imm-type")) {
                                            if ((nth(1, nth(0, la))).to_string() == "f64") {
                                                if (nth(1, la) == pc) {
                                                    if (xa_air_opt_loop_imm(nth(2, la)) == 3) {
                                                        xa_air_opt_lv_fmm_rebox_p(cnm, nth(0, nth(aidx, hps)), iv, fx)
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

/// True when the loop exit E (the guard's exit edge, passing no values) is `(br (l.eq (l.val.bits C) 7) N R)` with R
/// `(ret C)` and N returning a fresh box of accumulator `anm`, and the cache C (header parameter `cnm`) has no use in
/// the function besides E, R and the keeping latch edge, so the result is the same `f64` whether C is nil or the box.
pub fn xa_air_opt_lv_fmm_rebox_p(cnm: Val, anm: Val, iv: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let blkidx = fx[1];
    let eref = iv[7];
    let eb = blkidx.get(nth(1, eref));
    let eblk = (if numberp(eb) { al_vec_ref(blocks, eb) } else { None });
    let ins = (if eblk.is_none() { None } else { xa_air_blk_insts(eblk) });
    let eterm = (if eblk.is_none() { None } else { xa_air_blk_term(eblk) });
    let ta = (if eterm.is_none() { None } else { xa_air_term_args(eterm) });
    let cv = vec![sym("var"), cnm];
    if (!eblk.is_none()) {
        if (nth(2, eref)).is_none() {
            if xa_air_blk_params(eblk).is_none() {
                if (ins.len() == 2) {
                    if (xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])) == "l.val.bits") {
                        if (xa_air_inst_args(ins[0]) == vec![cv]) {
                            if (xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])) == "l.eq") {
                                if (xa_air_inst_args(ins[1]) == vec![vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))], vec![sym("imm-i"), 7]]) {
                                    if (xa_air_opt_licm_opstr(xa_air_term_op(eterm)) == "br") {
                                        if (xa_list_len(ta) == 3) {
                                            if (nth(0, ta) == vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[1])))]) {
                                                if al_truthy(&(xa_air_opt_loop_ref_p(nth(1, ta)))) {
                                                    if al_truthy(&(xa_air_opt_loop_ref_p(nth(2, ta)))) {
                                                        if (nth(2, nth(1, ta))).is_none() {
                                                            if (nth(2, nth(2, ta))).is_none() {
                                                                if al_truthy(&(xa_air_opt_lv_ret_blk_p(blkidx.get(nth(1, nth(2, ta))), cv, blocks))) {
                                                                    if al_truthy(&(xa_air_opt_lv_box_blk_p(blkidx.get(nth(1, nth(1, ta))), anm, blocks))) {
                                                                        (xa_air_opt_lv_var_uses(blocks, 0, blocks.len(), cv, 0) == 3)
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
}

/// True when block id `bid` has no parameters or instructions and ends in `(ret v)` with `v` the operand `cv`.
pub fn xa_air_opt_lv_ret_blk_p(bid: Val, cv: Val, blocks: Val) -> Val {
    let blk = (if numberp(bid) { al_vec_ref(blocks, bid) } else { None });
    let term = (if blk.is_none() { None } else { xa_air_blk_term(blk) });
    (
        (!term.is_none()) &&
        (
            xa_air_blk_params(blk).is_none() &&
            (
                (xa_air_blk_insts(blk).len() == 0) &&
                ((xa_air_opt_licm_opstr(xa_air_term_op(term)) == "ret") && (xa_air_term_args(term) == vec![cv]))
            )
        )
    )
}

/// True when block id `bid` has no parameters and is exactly `p = alloc; store f64 p+8 <- anm; b = tag p 5; ret b`,
/// the re-boxing of accumulator `anm`.
pub fn xa_air_opt_lv_box_blk_p(bid: Val, anm: Val, blocks: Val) -> Val {
    let blk = (if numberp(bid) { al_vec_ref(blocks, bid) } else { None });
    let ins = (if blk.is_none() { None } else { xa_air_blk_insts(blk) });
    let term = (if blk.is_none() { None } else { xa_air_blk_term(blk) });
    let p = if ((!ins.is_none()) && (ins.len() == 3)) {
        vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))]
    } else {
        None
    };
    let sa = (if p.is_none() { None } else { xa_air_inst_args(ins[1]) });
    (
        (!p.is_none()) &&
        (
            (!term.is_none()) &&
            (
                xa_air_blk_params(blk).is_none() &&
                (
                    (xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])) == "l.alloc") &&
                    (
                        (xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])) == "l.store") &&
                        (
                            (xa_list_len(sa) == 4) &&
                            (
                                pairp(nth(0, sa)) &&
                                (
                                    ((nth(1, nth(0, sa))).to_string() == "f64") &&
                                    (
                                        (nth(1, sa) == p) &&
                                        (
                                            (xa_air_opt_loop_imm(nth(2, sa)) == 8) &&
                                            (
                                                (nth(3, sa) == vec![sym("var"), anm]) &&
                                                (
                                                    (xa_air_opt_licm_opstr(xa_air_inst_op(ins[2])) == "l.tag") &&
                                                    (
                                                        (xa_air_inst_args(ins[2]) == vec![p, vec![sym("imm-i"), 5]]) &&
                                                        (
                                                            (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "ret") &&
                                                            (xa_air_term_args(term) == vec![vec![sym("var"), nth(0, head(xa_air_inst_dsts(ins[2])))]])
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Number of operands equal to `cv` in the instructions and terminators (edge arguments included) of blocks b..nb-1.
pub fn xa_air_opt_lv_var_uses(blocks: Val, b: i64, nb: i64, cv: Val, acc: i64) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        xa_air_opt_lv_var_uses(blocks, al_wrap((b + 1)), nb, cv, xa_air_opt_lv_term_uses((if term.is_none() { None } else { xa_air_term_args(term) }), cv, xa_air_opt_lv_inst_uses(insts, 0, insts.len(), cv, acc)))
    }
}

/// Adds the operands equal to `cv` in the arguments.
pub fn xa_air_opt_lv_inst_uses(insts: Val, i: i64, n: i64, cv: Val, acc: i64) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_lv_inst_uses(insts, al_wrap((i + 1)), n, cv, xa_air_opt_lv_flat_uses(xa_air_inst_args(al_vec_ref(insts, i)), cv, acc))
    }
}

/// Adds the terminator operands equal to `cv` to a count, edge arguments of block references and switch arms included.
pub fn xa_air_opt_lv_term_uses(as_: Val, cv: Val, acc: i64) -> Val {
    if as_.is_none() {
        acc
    } else if al_truthy(&(xa_air_opt_loop_ref_p(head(as_)))) {
        xa_air_opt_lv_term_uses(tail(as_), cv, xa_air_opt_lv_flat_uses(nth(2, head(as_)), cv, acc))
    } else if (pairp(head(as_)) &&
        al_eq(head(head(as_)), sym("sw-arm")) &&
        al_truthy(&(xa_air_opt_loop_ref_p(nth(2, head(as_)))))) {
        xa_air_opt_lv_term_uses(tail(as_), cv, xa_air_opt_lv_flat_uses(nth(2, nth(2, head(as_))), cv, acc))
    } else {
        xa_air_opt_lv_term_uses(tail(as_), cv, (if (head(as_) == cv) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Adds the elements of the flat operand list `as` equal to `cv` to a count.
pub fn xa_air_opt_lv_flat_uses(as_: Val, cv: Val, acc: i64) -> Val {
    if as_.is_none() {
        acc
    } else if (head(as_) == cv) {
        xa_air_opt_lv_flat_uses(tail(as_), cv, al_wrap((acc + 1)))
    } else {
        xa_air_opt_lv_flat_uses(tail(as_), cv, acc)
    }
}

/// Materialize & length-check each unique source vector of `items` into `smap` (`(str src) -> msrc`): `(list smap conds ms)` or nil.
// local
fn xa_air_opt_lv_fmm_srcs(items: Val, hi: Val, lp: Val, fx: Val, am: Val, smap: Val, conds: Val, ms: Val) -> Val {
    if items.is_none() {
        vec![smap, conds, ms]
    } else {
        let src = nth(1, head(items));
        let k = src.to_string();
        if smap.contains_key(k) {
            xa_air_opt_lv_fmm_srcs(tail(items), hi, lp, fx, am, smap, conds, ms)
        } else {
            let msrc = xa_air_opt_loop_mat(src, lp, fx, am, ms, 0);
            if msrc.is_none() {
                None
            } else {
                let cl = xa_air_opt_lv_chk_len(head(msrc), 3, hi, tail(msrc), fx);
                xa_air_opt_lv_fmm_srcs(tail(items), hi, lp, fx, am, map_put(smap, k, head(msrc)), cons(head(cl), conds), tail(cl))
            }
        }
    }
}

/// Broadcast initial accumulators for `items` (with exact-`f32` guard when `f32-p`): `(list vinits conds ms)`.
// local
fn xa_air_opt_lv_fmm_inits(items: Val, dps: Val, f32_p: Val, vty: Val, fx: Val, vinits: Val, conds: Val, ms: Val) -> Val {
    if items.is_none() {
        vec![reverse(vinits), conds, ms]
    } else {
        let a0 = nth(nth(2, head(items)), dps);
        if al_truthy(&(f32_p)) {
            let sf = xa_air_opt_loop_emit(ms, "lv_sf", "f32", "l.cvt.f32.f64", vec![a0], fx);
            let sb = xa_air_opt_loop_emit(tail(sf), "lv_sb", "f64", "l.cvt.f64.f32", vec![head(sf)], fx);
            let ce = xa_air_opt_loop_emit(
                tail(sb),
                "lv_se",
                "b1",
                "l.fcmp",
                vec![vec![sym("imm-sym"), "oeq"], head(sb), a0],
                fx
            );
            let va = xa_air_opt_loop_emit(
                tail(ce),
                "lv_vi",
                vty,
                "v.broadcast",
                vec![vec![sym("imm-type"), vty], head(sf)],
                fx
            );
            xa_air_opt_lv_fmm_inits(tail(items), dps, f32_p, vty, fx, cons(head(va), vinits), cons(head(ce), conds), tail(va))
        } else {
            let va = xa_air_opt_loop_emit(ms, "lv_vi", vty, "v.broadcast", vec![vec![sym("imm-type"), vty], a0], fx);
            xa_air_opt_lv_fmm_inits(tail(items), dps, f32_p, vty, fx, cons(head(va), vinits), conds, tail(va))
        }
    }
}

/// Allocate fresh `(name vty)` params for `items`: `(eps . taken)`.
// local
fn xa_air_opt_lv_fmm_eps(items: Val, vty: Val, fx: Val, taken: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(reverse(acc), taken)
    } else {
        let nm = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], taken);
        xa_air_opt_lv_fmm_eps(tail(items), vty, fx, map_put(taken, nm, true), cons(vec![nm, vty], acc))
    }
}

/// Emits the 2-wide `v2f64` or 4-wide `v4f32` `min`/`max` reduction loop for 1..4 accumulators with D1 trip filter and exact exit guard.
pub fn xa_air_opt_lv_emit_flt_mm(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val) -> Val {
    let ety = spec[0];
    let items = spec[1];
    let step_k = spec[3];
    let f32_p = (ety == "f32");
    let lanes = (if al_truthy(&(f32_p)) { 4 } else { 2 });
    let vty = vec![sym("vec"), ety, lanes];
    let dk = xa_air_opt_loop_disp(lp, fx, HashMap::new());
    let am = dk[2];
    let pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, step_k);
    let unit = (if al_truthy(&(iv[2])) { 8 } else { 1 });
    let min_d = al_wrap((8 * unit));
    let b0 = (if pr.is_none() { None } else { xa_air_opt_loop_b0(iv, dk, pr[4], fx) });
    let mt = if b0.is_none() {
        None
    } else {
        xa_air_opt_loop_emit2(
            tail(b0),
            "lv_mt",
            "i64",
            "lv_mo",
            "b1",
            "l.sub.ovf",
            vec![pr[2], vec![sym("imm-i"), min_d]],
            fx
        )
    };
    let mc = if mt.is_none() {
        None
    } else {
        xa_air_opt_loop_emit(nth(2, mt), "lv_mc", "b1", "l.le", vec![head(b0), nth(0, mt)], fx)
    };
    let nf = if mc.is_none() {
        None
    } else {
        xa_air_opt_lv_u_noflags(vec![nth(1, mt)], tail(mc), fx, cons(head(mc), pr[0]))
    };
    let sr = if nf.is_none() {
        None
    } else {
        xa_air_opt_lv_fmm_srcs(items, pr[3], lp, fx, am, HashMap::new(), head(nf), tail(nf))
    };
    if sr.is_none() {
        None
    } else {
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let prep = xa_air_opt_lv_fmm_inits(items, dps, f32_p, vty, fx, None, nth(1, sr), nth(2, sr));
        let all = xa_air_opt_loop_all(nth(1, prep), nth(2, prep), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, true));
        let epr = xa_air_opt_lv_fmm_eps(items, vty, fx, map_put(map_put(tk0, vb_nm, true), ve_nm, true), None);
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], head(epr), vb_nm, ve_nm, tail(epr));
        let vbody = xa_air_opt_lv_flt_mm_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), nth(0, sr), iv, spec, vty, lanes, fx, nth(5, vh));
        let vexit = xa_air_opt_lv_flt_mm_exit(ve_nm, lp, dps, spec, vty, fx, tail(vbody));
        let dterm = xa_air_mk_term(
            "br",
            vec![
                head(all),
                vec![sym("blk-ref"), nth(1, vh), append(dps, nth(0, prep))],
                vec![sym("blk-ref"), lp[5], dps]
            ],
            None,
            None
        );
        let dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm);
        cons(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![dblk, nth(0, vh), head(vbody), vexit],
                dk[0]
            ),
            nth(1, vh)
        )
    }
}

/// Emit shared `v.load`s and element-first `v.min`/`v.max` updates for `items`: `(new-vas . ms)`.
// local
fn xa_air_opt_lv_fmm_steps(items: Val, evars: Val, smap: Val, off: Val, vty: Val, ms: Val, fx: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(reverse(acc), ms)
    } else {
        let it = head(items);
        let k = (nth(1, it)).to_string();
        let ld = if ms[2].contains_key(k) {
            cons(ms[2].get(k), ms)
        } else {
            {
                let r = xa_air_opt_loop_emit(
                    ms,
                    "lv_ld",
                    vty,
                    "v.load",
                    vec![vec![sym("imm-type"), vty], smap.get(k), off],
                    fx
                );
                cons(head(r), vec![tail(r)[0], tail(r)[1], map_put(tail(r)[2], k, head(r))])
            }
        };
        let va2 = xa_air_opt_loop_emit(tail(ld), "lv_va", vty, nth(0, it), vec![head(ld), head(evars)], fx);
        xa_air_opt_lv_fmm_steps(tail(items), tail(evars), smap, off, vty, tail(va2), fx, cons(head(va2), acc))
    }
}

/// Builds the element-first `f32`/`f64` `min`/`max` reduction loop body for 1..4 accumulators: returns `(blk . taken)`.
pub fn xa_air_opt_lv_flt_mm_body(vb_nm: Val, vh_nm: Val, hvars: Val, evars: Val, xv: Val, smap: Val, iv: Val, spec: Val, vty: Val, lanes: i64, fx: Val, taken: Val) -> Val {
    let sc = (if (lanes == 4) { 4 } else { 8 });
    let ms0 = xa_air_opt_loop_ms(taken);
    let off = xa_air_opt_lv_byte_off(xv, iv, sc, 11, ms0, fx);
    let st = xa_air_opt_lv_fmm_steps(spec[1], evars, smap, head(off), vty, tail(off), fx, None);
    let in_ = xa_air_opt_lv_step_iv(xv, iv, spec[3], tail(st), fx);
    let args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None);
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, append(args1, head(st))]),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Extracts lane `k` of `vop` (`f64` or `f32` widened to `f64`) and combines element-first with `acc` via `l.fmin`/`l.fmax`.
pub fn xa_air_opt_lv_flt_mm_lane(vop: Val, k: i64, f32_p: Val, sop: Val, acc: Val, ms: Val, fx: Val) -> Val {
    let e0 = xa_air_opt_loop_emit(
        ms,
        "lv_el",
        (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
        "v.extract",
        vec![
            vec![sym("imm-type"), (if al_truthy(&(f32_p)) { "f32" } else { "f64" })],
            vop,
            vec![sym("imm-i"), k]
        ],
        fx
    );
    let ef = if al_truthy(&(f32_p)) {
        xa_air_opt_loop_emit(tail(e0), "lv_ew", "f64", "l.cvt.f64.f32", vec![head(e0)], fx)
    } else {
        e0
    };
    xa_air_opt_loop_emit(tail(ef), "lv_rd", "f64", sop, vec![head(ef), acc], fx)
}

/// Horizontally reduce each accumulator in `items` and collect reduced float results `rfs`: `(list hvs rfs ms)`.
// local
fn xa_air_opt_lv_fmm_ex_all(items: Val, evars: Val, f32_p: Val, hvs: Val, rfs: Val, ms: Val, fx: Val) -> Val {
    if items.is_none() {
        vec![hvs, rfs, ms]
    } else {
        let it = head(items);
        let sop = (if (nth(0, it) == "v.min") { "l.fmin" } else { "l.fmax" });
        let aidx = nth(2, it);
        let vop = head(evars);
        let r0 = xa_air_opt_lv_flt_mm_lane(vop, 0, f32_p, sop, nth(aidx, hvs), ms, fx);
        let r1 = xa_air_opt_lv_flt_mm_lane(vop, 1, f32_p, sop, head(r0), tail(r0), fx);
        let rf = if al_truthy(&(f32_p)) {
            {
                let r2 = xa_air_opt_lv_flt_mm_lane(vop, 2, true, sop, head(r1), tail(r1), fx);
                xa_air_opt_lv_flt_mm_lane(vop, 3, true, sop, head(r2), tail(r2), fx)
            }
        } else {
            r1
        };
        xa_air_opt_lv_fmm_ex_all(tail(items), tail(evars), f32_p, xa_air_opt_lv_set_nth(hvs, aidx, head(rf), 0, None), cons(head(rf), rfs), tail(rf), fx)
    }
}

/// For each `(cidx . uidx)` pair in `cprs`, keep entry cache box when `uidx` is bit-identical to entry, else `nl`: `(hvs . ms)`.
// local
fn xa_air_opt_lv_fmm_upd_cs(cprs: Val, hvs0: Val, hvs1: Val, nl: Val, ms: Val, fx: Val) -> Val {
    if cprs.is_none() {
        cons(hvs1, ms)
    } else {
        let ci = head(head(cprs));
        let ui = tail(head(cprs));
        let b0 = xa_air_opt_loop_emit(
            ms,
            "lv_c0",
            "i64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i64"], nth(ui, hvs0)],
            fx
        );
        let b1 = xa_air_opt_loop_emit(
            tail(b0),
            "lv_c1",
            "i64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i64"], nth(ui, hvs1)],
            fx
        );
        let eq = xa_air_opt_loop_emit(tail(b1), "lv_ce", "b1", "l.eq", vec![head(b0), head(b1)], fx);
        let sv = xa_air_opt_loop_emit(tail(eq), "lv_cs", "val", "l.select", vec![head(eq), nth(ci, hvs0), nl], fx);
        xa_air_opt_lv_fmm_upd_cs(tail(cprs), hvs0, xa_air_opt_lv_set_nth(hvs1, ci, head(sv), 0, None), nl, tail(sv), fx)
    }
}

/// Builds the `f32`/`f64` `min`/`max` horizontal reduction + signed-zero fallback exit block for 1..4 accumulators.
pub fn xa_air_opt_lv_flt_mm_exit(ve_nm: Val, lp: Val, dps: Val, spec: Val, vty: Val, fx: Val, taken: Val) -> Val {
    let f32_p = (spec[0] == "f32");
    let items = spec[1];
    let cprs = spec[2];
    let hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]));
    let r = xa_air_opt_loop_name_vals(hps, fx, HashMap::new(), taken);
    let eps0 = xa_air_opt_loop_ren_params(hps, head(r), None);
    let hvs = xa_air_opt_loop_param_vars(eps0, None);
    let epr = xa_air_opt_lv_fmm_eps(items, vty, fx, tail(r), None);
    let ex = xa_air_opt_lv_fmm_ex_all(items, xa_air_opt_loop_param_vars(head(epr), None), f32_p, hvs, None, xa_air_opt_loop_ms(tail(epr)), fx);
    let cnil = if pairp(cprs) {
        xa_air_opt_loop_emit(nth(2, ex), "lv_nl", "val", "h.const", vec![vec![sym("imm-nil")]], fx)
    } else {
        cons(None, nth(2, ex))
    };
    let cu = if pairp(cprs) {
        xa_air_opt_lv_fmm_upd_cs(cprs, hvs, nth(0, ex), head(cnil), tail(cnil), fx)
    } else {
        cons(nth(0, ex), tail(cnil))
    };
    let cz = if (tail(nth(1, ex))).is_none() {
        xa_air_opt_loop_emit(
            tail(cu),
            "lv_cz",
            "b1",
            "l.fcmp",
            vec![vec![sym("imm-sym"), "oeq"], head(nth(1, ex)), vec![sym("imm-f"), "0.0"]],
            fx
        )
    } else {
        {
            let zs = xa_air_opt_lv_fmm_cz_all(nth(1, ex), None, tail(cu), fx);
            let o = xa_air_opt_loop_fold("l.or", head(zs), tail(zs), fx);
            xa_air_opt_loop_emit(tail(o), "lv_az", "b1", "l.ne", vec![head(o), vec![sym("imm-i"), 0]], fx)
        }
    };
    xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, head(epr)),
        xa_air_list_to_vec(reverse(tail(cz)[0])),
        xa_air_mk_term(
            "br",
            vec![head(cz), vec![sym("blk-ref"), lp[5], dps], vec![sym("blk-ref"), lp[5], head(cu)]],
            None,
            None
        ),
        None
    )
}

/// Emit `(l.fcmp (sym oeq) rf 0.0)` for every reduced float value in `rfs`: `(czs . ms)`.
// local
fn xa_air_opt_lv_fmm_cz_all(rfs: Val, acc: Val, ms: Val, fx: Val) -> Val {
    if rfs.is_none() {
        cons(acc, ms)
    } else {
        let cz = xa_air_opt_loop_emit(
            ms,
            "lv_cz",
            "b1",
            "l.fcmp",
            vec![vec![sym("imm-sym"), "oeq"], head(rfs), vec![sym("imm-f"), "0.0"]],
            fx
        );
        xa_air_opt_lv_fmm_cz_all(tail(rfs), cons(head(cz), acc), tail(cz), fx)
    }
}

/// Whether operand c is the compare-side form of phi argument arg: c itself (float diamonds), `(l.val.bits arg)`, the
/// word of `(l.fix.word c)`, or the tagged immediate `8k` of a forwarded fixnum constant `('kconst k)`.
pub fn xa_air_opt_lv_mmt_same_p(arg: Val, c: Val, fx: Val) -> Val {
    if (pairp(arg) && al_eq(head(arg), sym("kconst"))) {
        (c == vec![sym("imm-i"), (8 * nth(1, arg))])
    } else if (arg == c) {
        true
    } else if ((xa_air_opt_loop_def_op(c, fx) == "l.val.bits") &&
        (head(xa_air_opt_loop_def_args(c, fx)) == arg)) {
        true
    } else {
        (
            (xa_air_opt_loop_def_op(arg, fx) == "l.fix.word") &&
            (head(xa_air_opt_loop_def_args(arg, fx)) == c)
        )
    }
}

/// The compare operand (c0 or c1) standing for phi argument arg, or nil.
pub fn xa_air_opt_lv_mmt_corr(arg: Val, c0: Val, c1: Val, fx: Val) -> Val {
    if al_truthy(&(xa_air_opt_lv_mmt_same_p(arg, c0, fx))) {
        c0
    } else if al_truthy(&(xa_air_opt_lv_mmt_same_p(arg, c1, fx))) {
        c1
    } else {
        None
    }
}

/// Loop blocks among bids whose terminator references block name jn.
pub fn xa_air_opt_lv_mmt_preds(bids: Val, blocks: Val, jn: Val, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        xa_air_opt_lv_mmt_preds(tail(bids), blocks, jn, if al_truthy(&(xa_air_opt_lv_mmt_ref_p(xa_air_opt_loop_blk_refs(blk), jn))) {
            cons(blk, acc)
        } else {
            acc
        })
    }
}

/// Whether any block reference in refs targets block name jn.
pub fn xa_air_opt_lv_mmt_ref_p(refs: Val, jn: Val) -> Val {
    if refs.is_none() {
        None
    } else if (nth(1, head(refs)) == jn) {
        true
    } else {
        xa_air_opt_lv_mmt_ref_p(tail(refs), jn)
    }
}

/// Phi argument that branch target ref delivers to join jn: its one argument when ref targets jn, `('kconst k)` when
/// it targets a forwarding block holding only `(h.const (i k))` and a jump to jn with that value, else nil.
pub fn xa_air_opt_lv_mmt_edge_arg(ref_: Val, jn: Val, fx: Val) -> Val {
    if (nth(1, ref_) == jn) {
        if (xa_list_len(nth(2, ref_)) == 1) {
            head(nth(2, ref_))
        } else {
            None
        }
    } else {
        let eb = fx[1].get(nth(1, ref_));
        let blk = (if (numberp(eb) && (nth(2, ref_)).is_none()) { al_vec_ref(fx[0], eb) } else { None });
        let ins = if ((!blk.is_none()) && (xa_air_blk_insts(blk).len() == 1)) {
            xa_air_blk_insts(blk)[0]
        } else {
            None
        };
        let term = (if ins.is_none() { None } else { xa_air_blk_term(blk) });
        let ja = if ((!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "jump")) {
            head(xa_air_term_args(term))
        } else {
            None
        };
        let ia = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        let dn = (if ins.is_none() { None } else { xa_air_inst_dsts(ins) });
        if ((!ja.is_none()) &&
            (nth(1, ja) == jn) &&
            (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "h.const") &&
            (xa_list_len(dn) == 1) &&
            (nth(2, ja) == vec![vec![sym("var"), nth(0, head(dn))]]) &&
            (xa_list_len(ia) == 1) &&
            al_eq(head(head(ia)), sym("imm-i")) &&
            numberp(nth(1, head(ia))) &&
            (nth(1, head(ia)) < 1073741824) &&
            (nth(1, head(ia)) > -1073741824)) {
            vec![sym("kconst"), nth(1, head(ia))]
        } else {
            None
        }
    }
}

/// Compare `(cop c0 c1)` of branch condition operand c (integer compares, or `l.fcmp` with its `olt`/`ogt` predicate).
pub fn xa_air_opt_lv_mmt_cmp(c: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(c, fx);
    let ca = xa_air_opt_loop_def_args(c, fx);
    if ((op == "l.fcmp") && (xa_list_len(ca) == 3) && al_eq(head(head(ca)), sym("imm-sym"))) {
        let pr = string_downcase((nth(1, head(ca))).to_string());
        vec![
            (if (pr == "<") { "olt" } else { (if (pr == ">") { "ogt" } else { pr }) }),
            nth(1, ca),
            nth(2, ca)
        ]
    } else if (stringp(op) && (xa_list_len(ca) == 2)) {
        vec![op, nth(0, ca), nth(1, ca)]
    } else {
        None
    }
}

/// The `(cop c0 c1 t-arg f-arg)` of join block jn (one parameter) whose loop predecessors are one block ending in `(br
/// (cmp c0 c1) T F)` (T, F reaching jn directly or through a constant forwarding block), or nil.
pub fn xa_air_opt_lv_mmt_dmd(jn: Val, lp: Val, fx: Val) -> Val {
    let blocks = fx[0];
    let jb = fx[1].get(jn);
    let ps = xa_air_opt_lv_mmt_preds(lp[2], blocks, jn, None);
    let br = (if (!(numberp(jb) && (xa_list_len(xa_air_blk_params(al_vec_ref(blocks, jb))) == 1))) { None } else { (if (xa_list_len(ps) == 1) { head(ps) } else { (if (xa_list_len(ps) == 2) { if (xa_air_opt_licm_opstr(xa_air_term_op(xa_air_blk_term(head(ps)))) == "br") {
        head(ps)
    } else {
        nth(1, ps)
    } } else { None }) }) });
    let term = (if br.is_none() { None } else { xa_air_blk_term(br) });
    let ta = if ((!term.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br")) {
        xa_air_term_args(term)
    } else {
        None
    };
    let cm = (if (xa_list_len(ta) == 3) { xa_air_opt_lv_mmt_cmp(nth(0, ta), fx) } else { None });
    let t_arg = (if cm.is_none() { None } else { xa_air_opt_lv_mmt_edge_arg(nth(1, ta), jn, fx) });
    let f_arg = (if t_arg.is_none() { None } else { xa_air_opt_lv_mmt_edge_arg(nth(2, ta), jn, fx) });
    let fwd = al_wrap((2 - al_wrap(((if (nth(1, nth(1, ta)) == jn) { 1 } else { 0 }) + (if (nth(1, nth(2, ta)) == jn) { 1 } else { 0 })))));
    if ((!f_arg.is_none()) &&
        (fwd < 2) &&
        (xa_list_len(ps) == al_wrap((1 + fwd))) &&
        ((fwd == 0) || al_truthy(&(xa_air_opt_lv_mmt_fwd_ok_p(ta, jn, lp, fx))))) {
        vec![nth(0, cm), nth(1, cm), nth(2, cm), t_arg, f_arg]
    } else {
        None
    }
}

/// Whether every forwarding block of branch args ta (a target other than jn) has the branch block as its only loop
/// predecessor.
pub fn xa_air_opt_lv_mmt_fwd_ok_p(ta: Val, jn: Val, lp: Val, fx: Val) -> Val {
    let r1 = nth(1, ta);
    let r2 = nth(2, ta);
    (
        (
            (nth(1, r1) == jn) ||
            (xa_list_len(xa_air_opt_lv_mmt_preds(lp[2], fx[0], nth(1, r1), None)) == 1)
        ) &&
        (
            (nth(1, r2) == jn) ||
            (xa_list_len(xa_air_opt_lv_mmt_preds(lp[2], fx[0], nth(1, r2), None)) == 1)
        )
    )
}

/// Resolves a float operand: `l.fmin`/`l.fmax`, or a diamond join on `olt`/`ogt` (`(T < F) ? T : F` is exactly `v.min
/// T F`), becomes `('mm vop A B)` (depth d left), else a float map leaf. An `f32` node needs a load or node first and
/// an (exact-f32, so non-NaN) scalar second, so no NaN lane is ever selected.
pub fn xa_air_opt_lv_mmt_flt(a: Val, ety: Val, kind: Val, sc: i64, d: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(a, fx);
    let mm_p = ((op == "l.fmin") || (op == "l.fmax"));
    let hit = if ((d > 0) && (!al_truthy(&(mm_p))) && al_truthy(&(xa_air_opt_licm_var_p(a)))) {
        xa_air_opt_lv_find_bparam(lp[2], lp[0], fx[0], nth(1, a))
    } else {
        None
    };
    let dm = (if hit.is_none() { None } else { xa_air_opt_lv_mmt_dmd(head(hit), lp, fx) });
    let dir = if (dm.is_none() ||
            (!(al_truthy(&(xa_air_opt_licm_var_p(nth(3, dm)))))) ||
            (nth(3, dm) == nth(4, dm))) {
        None
    } else {
        xa_air_opt_lv_mm_dir(nth(0, dm), nth(1, dm), nth(2, dm), nth(3, dm), nth(4, dm), true)
    };
    let args = (if ((d > 0) && al_truthy(&(mm_p))) { xa_air_opt_loop_def_args(a, fx) } else { (if (!dir.is_none()) { vec![nth(3, dm), nth(4, dm)] } else { None }) });
    let vop = (if (!dir.is_none()) { head(dir) } else { (if (op == "l.fmin") { "v.min" } else { "v.max" }) });
    if ((!hit.is_none()) && dir.is_none()) {
        None
    } else if args.is_none() {
        xa_air_opt_lv_map_leaf(a, ety, kind, sc, None, lp, iv, fx)
    } else {
        xa_air_opt_lv_mmt_flt_node(vop, args, ety, kind, sc, d, lp, iv, fx)
    }
}

/// `('mm vop A B)` over float operands args (resolved by xa-air-opt-lv-mmt-flt at depth d - 1, with the `f32`
/// load-or-node-first, scalar-second rule), or nil.
pub fn xa_air_opt_lv_mmt_flt_node(vop: Val, args: Val, ety: Val, kind: Val, sc: i64, d: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let na = xa_air_opt_lv_mmt_flt(nth(0, args), ety, kind, sc, al_wrap((d - 1)), lp, iv, fx);
    let nb = if na.is_none() {
        None
    } else {
        xa_air_opt_lv_mmt_flt(nth(1, args), ety, kind, sc, al_wrap((d - 1)), lp, iv, fx)
    };
    if (na.is_none() || nb.is_none()) {
        None
    } else if ((ety == "f32") && (al_eq(head(na), sym("sc")) || (!(al_eq(head(nb), sym("sc")))))) {
        None
    } else {
        vec![sym("mm"), vop, na, nb]
    }
}

/// Leaves of min/max tree node tagged k ('vec or 'sc) in reverse left-to-right order, prepended to acc.
pub fn xa_air_opt_lv_mmt_leaves(node: Val, k: Val, acc: Val) -> Val {
    xa_air_opt_lv_mmt_leaves_stk(vec![node], k, acc)
}

/// Explicit-stack walk of xa-air-opt-lv-mmt-leaves (left child popped first).
pub fn xa_air_opt_lv_mmt_leaves_stk(stk: Val, k: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if al_eq(head(head(stk)), sym("mm")) {
        xa_air_opt_lv_mmt_leaves_stk(cons(nth(2, head(stk)), cons(nth(3, head(stk)), tail(stk))), k, acc)
    } else if al_eq(head(head(stk)), k) {
        xa_air_opt_lv_mmt_leaves_stk(tail(stk), k, cons(head(stk), acc))
    } else {
        xa_air_opt_lv_mmt_leaves_stk(tail(stk), k, acc)
    }
}

/// Recognizes a min/max tree map value (strips the `i32` store's `trunc`/`sar 3` and the `f32` store's conversion):
/// returns `('mmt tree)` for a depth 1..2 tree with at least one load and at most 3 scalars, or nil.
pub fn xa_air_opt_lv_mmt_expr(val: Val, ety: Val, kind: Val, sc: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let v1 = xa_air_opt_lv_follow_1pred(val, lp, fx);
    let cv_p = (xa_air_opt_loop_def_op(v1, fx) == "l.cvt.f32.f64");
    let v2 = if al_truthy(&(cv_p)) {
        xa_air_opt_lv_follow_1pred(head(xa_air_opt_loop_def_args(v1, fx)), lp, fx)
    } else {
        v1
    };
    let tr = if (xa_air_opt_loop_def_op(v2, fx) == "l.trunc") {
        nth(1, xa_air_opt_loop_def_args(v2, fx))
    } else {
        None
    };
    let tb = if ((!tr.is_none()) &&
            (xa_air_opt_loop_def_op(tr, fx) == "l.sar") &&
            (nth(1, xa_air_opt_loop_def_args(tr, fx)) == vec![sym("imm-i"), 3])) {
        nth(0, xa_air_opt_loop_def_args(tr, fx))
    } else {
        None
    };
    let tree = (if (ety == "i32") { (if (!tb.is_none()) { xa_air_opt_lv_mmt_i32(tb, 2, true, lp, iv, fx) } else { (if (!tr.is_none()) { xa_air_opt_lv_mmt_i32(tr, 2, None, lp, iv, fx) } else { None }) }) } else { (if (ety == "f32") { if al_truthy(&(cv_p)) {
        xa_air_opt_lv_mmt_flt(v2, ety, kind, sc, 2, lp, iv, fx)
    } else {
        None
    } } else { (if (ety == "f64") { xa_air_opt_lv_mmt_flt(v2, ety, kind, sc, 2, lp, iv, fx) } else { None }) }) });
    if (pairp(tree) &&
        al_eq(head(tree), sym("mm")) &&
        pairp(xa_air_opt_lv_mmt_leaves(tree, sym("vec"), None)) &&
        (xa_list_len(xa_air_opt_lv_mmt_leaves(tree, sym("sc"), None)) <= 3)) {
        vec![sym("mmt"), tree]
    } else {
        None
    }
}

/// Broadcasts the scalar leaves scs (with their `i32` range / exact-`f32` guards): returns `(vscs conds state)` or nil.
pub fn xa_air_opt_lv_mmt_bcast(scs: Val, ety: Val, vty: Val, lp: Val, fx: Val, am: Val, conds: Val, ms: Val, acc: Val) -> Val {
    if scs.is_none() {
        vec![reverse(acc), conds, ms]
    } else {
        let p = xa_air_opt_lv_map_prep_sc(ety, vty, vec![sym("bin"), "v.min", vec![sym("vec"), None], head(scs)], lp, fx, am, conds, ms);
        if p.is_none() {
            None
        } else {
            xa_air_opt_lv_mmt_bcast(tail(scs), ety, vty, lp, fx, am, nth(1, p), nth(2, p), cons(nth(0, p), acc))
        }
    }
}

/// Emits tree node in the vector body (loads of `msrcs` and broadcasts `vscs` consumed in leaf order): returns `(list
/// vec-op msrcs vscs state)`.
pub fn xa_air_opt_lv_mmt_emit(node: Val, vty: Val, msrcs: Val, vscs: Val, off: Val, ms: Val, fx: Val) -> Val {
    if al_eq(head(node), sym("vec")) {
        let l = xa_air_opt_loop_emit(
            ms,
            "lv_la",
            vty,
            "v.load",
            vec![vec![sym("imm-type"), vty], head(msrcs), off],
            fx
        );
        vec![head(l), tail(msrcs), vscs, tail(l)]
    } else if al_eq(head(node), sym("sc")) {
        vec![head(vscs), msrcs, tail(vscs), ms]
    } else {
        xa_air_opt_lv_mmt_emit_mm(node, vty, msrcs, vscs, off, ms, fx)
    }
}

/// Emits a `('mm vop A B)` node of xa-air-opt-lv-mmt-emit: A, then B, then `vop A B` in AIR operand order.
pub fn xa_air_opt_lv_mmt_emit_mm(node: Val, vty: Val, msrcs: Val, vscs: Val, off: Val, ms: Val, fx: Val) -> Val {
    let ra = xa_air_opt_lv_mmt_emit(nth(2, node), vty, msrcs, vscs, off, ms, fx);
    let rb = xa_air_opt_lv_mmt_emit(nth(3, node), vty, nth(1, ra), nth(2, ra), off, nth(3, ra), fx);
    let r = xa_air_opt_loop_emit(nth(3, rb), "lv_vr", vty, nth(1, node), vec![nth(0, ra), nth(0, rb)], fx);
    vec![head(r), nth(1, rb), nth(2, rb), tail(r)]
}

/// Builds the min/max tree map body block (loads, tree, `v.store`, IV step): returns `(blk . taken)`.
pub fn xa_air_opt_lv_mmt_body(vb_nm: Val, vh_nm: Val, hvars: Val, xv: Val, mdst: Val, msrcs: Val, vscs: Val, iv: Val, spec: Val, vty: Val, fx: Val, taken: Val) -> Val {
    let ms0 = xa_air_opt_loop_ms(taken);
    let off = xa_air_opt_lv_byte_off(xv, iv, spec[2], 11, ms0, fx);
    let r = xa_air_opt_lv_mmt_emit(nth(1, spec[7]), vty, msrcs, vscs, head(off), tail(off), fx);
    let st_ins = xa_air_mk_inst(
        None,
        "v.store",
        vec![vec![sym("imm-type"), vty], mdst, head(off), nth(0, r)],
        None,
        None,
        None
    );
    let ms1 = vec![cons(st_ins, (nth(3, r))[0]), (nth(3, r))[1], (nth(3, r))[2]];
    let in_ = xa_air_opt_lv_step_iv(xv, iv, spec[3], ms1, fx);
    let blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(vec![sym("blk-ref"), vh_nm, xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)]),
        None
    );
    cons(blk, tail(in_)[1])
}

/// Family 6 counterpart of xa-air-opt-lv-emit-map-build: broadcasts the tree's scalars, then builds `dblk`, `vhdr` and
/// the body (no exit block: the vector header leaves to the untouched scalar loop).
pub fn xa_air_opt_lv_emit_mmt_build(fn_: Val, fx: Val, lp: Val, iv: Val, spec: Val, dk: Val, pr: Val, mdst: Val, msrcs: Val, conds: Val, ms: Val) -> Val {
    let ety = spec[0];
    let vty = vec![sym("vec"), ety, spec[3]];
    let bp = xa_air_opt_lv_mmt_bcast(reverse(xa_air_opt_lv_mmt_leaves(nth(1, spec[7]), sym("sc"), None)), ety, vty, lp, fx, dk[2], conds, ms, None);
    if bp.is_none() {
        None
    } else {
        let all = xa_air_opt_loop_all(nth(1, bp), nth(2, bp), fx);
        let tk0 = tail(all)[1];
        let vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0);
        let vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], None, vb_nm, None, map_put(tk0, vb_nm, true));
        let vbody = xa_air_opt_lv_mmt_body(vb_nm, nth(1, vh), nth(2, vh), nth(4, vh), mdst, msrcs, nth(0, bp), iv, spec, vty, fx, nth(5, vh));
        let dps = xa_air_opt_loop_param_vars(dk[1], None);
        let pwf_idx = spec[6];
        let vh_args = if (pwf_idx >= 0) {
            xa_air_opt_lv_set_nth(dps, pwf_idx, vec![sym("imm-i"), 1], 0, None)
        } else {
            dps
        };
        let dterm = xa_air_mk_term(
            "br",
            vec![head(all), vec![sym("blk-ref"), nth(1, vh), vh_args], vec![sym("blk-ref"), lp[5], dps]],
            None,
            None
        );
        cons(
            xa_air_opt_loop_assemble(
                fn_,
                fx,
                lp,
                HashMap::new(),
                vec![xa_air_opt_loop_disp_blk(dk, tail(all), dterm), nth(0, vh), head(vbody)],
                dk[0]
            ),
            nth(1, vh)
        )
    }
}

/// True when every non-header successor of body blocks `bids` is either in `body` or a terminal `trap` block.
pub fn xa_air_opt_lv_closed_or_trap_p(bids: Val, h: Val, body: Val, blocks: Val, blkidx: Val) -> Val {
    if bids.is_none() {
        true
    } else if (head(bids) == h) {
        xa_air_opt_lv_closed_or_trap_p(tail(bids), h, body, blocks, blkidx)
    } else if al_truthy(&(xa_air_opt_lv_refs_in_or_trap_p(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), body, blocks, blkidx))) {
        xa_air_opt_lv_closed_or_trap_p(tail(bids), h, body, blocks, blkidx)
    } else {
        None
    }
}

/// True when every block reference targets either a body block or a terminal `trap` block.
pub fn xa_air_opt_lv_refs_in_or_trap_p(refs: Val, body: Val, blocks: Val, blkidx: Val) -> Val {
    if refs.is_none() {
        true
    } else {
        let tid = blkidx.get(nth(1, head(refs)));
        if (numberp(tid) &&
            (body.contains_key(tid) || al_truthy(&(xa_air_opt_lv_trap_blk_p(tid, blocks))))) {
            xa_air_opt_lv_refs_in_or_trap_p(tail(refs), body, blocks, blkidx)
        } else {
            None
        }
    }
}

/// Attempts SIMD auto-vectorization on one canonical unit-stride or 2x-unrolled loop `lp`: `(new-fn . vhdr-name)` or nil.
pub fn xa_air_opt_lv_try_loop(fn_: Val, fx: Val, lp: Val, iv: Val) -> Val {
    let step = (if al_truthy(&(iv[2])) { 8 } else { 1 });
    let s1_p = (iv[5] == step);
    let s2_p = (iv[5] == al_wrap((2 * step)));
    let hblk = al_vec_ref(fx[0], lp[0]);
    let closed = xa_air_opt_loop_closed_p(lp[2], lp[0], lp[1], fx[0], fx[1]);
    let closed_trap = if al_truthy(&(closed)) {
        closed
    } else {
        xa_air_opt_lv_closed_or_trap_p(lp[2], lp[0], lp[1], fx[0], fx[1])
    };
    let no_map = xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "acr-preempt");
    if (!(al_eq(iv[8], sym("add")) &&
        (al_truthy(&(s1_p)) || al_truthy(&(s2_p))) &&
        al_truthy(&(xa_air_opt_lv_pure_blk_p(hblk))))) {
        None
    } else if al_truthy(&(s2_p)) {
        let mm2 = (if al_truthy(&(closed)) { xa_air_opt_lv_match_flt_mm(lp, iv, fx) } else { None });
        if (!mm2.is_none()) {
            xa_air_opt_lv_emit_flt_mm(fn_, fx, lp, iv, mm2)
        } else {
            let fr2 = (if al_truthy(&(closed)) { xa_air_opt_lv_try_f64_red(fn_, fx, lp, iv) } else { None });
            if (!fr2.is_none()) {
                fr2
            } else if al_truthy(&(no_map)) {
                None
            } else {
                xa_air_opt_lv_s_try(fn_, fx, lp, iv)
            }
        }
    } else {
        let s1 = (if al_truthy(&(closed)) { xa_air_opt_lv_match_beq(lp, iv, fx) } else { None });
        if (!s1.is_none()) {
            xa_air_opt_lv_emit_beq(fn_, fx, lp, iv, s1)
        } else {
            let s2 = (if al_truthy(&(closed)) { xa_air_opt_lv_match_red_direct(lp, iv, fx) } else { None });
            if (!s2.is_none()) {
                xa_air_opt_lv_emit_i64_red(fn_, fx, lp, iv, s2)
            } else {
                let s3 = (if al_truthy(&(closed_trap)) { xa_air_opt_lv_match_red_chk61(lp, iv, fx) } else { None });
                if (!s3.is_none()) {
                    xa_air_opt_lv_emit_i64_red(fn_, fx, lp, iv, s3)
                } else {
                    let s4 = (if al_truthy(&(closed)) { xa_air_opt_lv_match_i32_sumdot(lp, iv, fx) } else { None });
                    if (!s4.is_none()) {
                        let r4 = if al_eq(s4[0], sym("u8sdot")) {
                            xa_air_opt_lv_emit_u8_sdot(fn_, fx, lp, iv, s4)
                        } else {
                            xa_air_opt_lv_emit_i32_sumdot(fn_, fx, lp, iv, s4)
                        };
                        if (!r4.is_none()) {
                            r4
                        } else if al_truthy(&(no_map)) {
                            None
                        } else {
                            xa_air_opt_lv_s_try(fn_, fx, lp, iv)
                        }
                    } else {
                        let s5 = (if al_truthy(&(closed_trap)) { xa_air_opt_lv_match_int_mm(lp, iv, fx) } else { None });
                        if (!s5.is_none()) {
                            xa_air_opt_lv_emit_int_mm(fn_, fx, lp, iv, s5)
                        } else {
                            let s6 = (if al_truthy(&(closed)) { xa_air_opt_lv_match_flt_mm(lp, iv, fx) } else { None });
                            if (!s6.is_none()) {
                                xa_air_opt_lv_emit_flt_mm(fn_, fx, lp, iv, s6)
                            } else {
                                let s6b = (if al_truthy(&(closed)) { xa_air_opt_lv_try_f64_red(fn_, fx, lp, iv) } else { None });
                                if (!s6b.is_none()) {
                                    s6b
                                } else {
                                    let s7 = if (al_truthy(&(closed)) && (!al_truthy(&(no_map)))) {
                                        xa_air_opt_lv_match_map(lp, iv, fx)
                                    } else {
                                        None
                                    };
                                    if (!s7.is_none()) {
                                        xa_air_opt_lv_emit_map(fn_, fx, lp, iv, s7)
                                    } else if al_truthy(&(no_map)) {
                                        None
                                    } else {
                                        xa_air_opt_lv_s_try(fn_, fx, lp, iv)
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

/// Tries vectorization on the headers `hdrs` (inner loops first): returns `(fn done real-p)` or nil.
pub fn xa_air_opt_lv_try_hdrs(hdrs: Val, fn_: Val, fx: Val, done: Val) -> Val {
    if hdrs.is_none() {
        None
    } else {
        let h = head(hdrs);
        let hn = xa_air_blk_name(al_vec_ref(fx[0], h));
        let bi = fx[1];
        let key = concat("vec:", hn);
        let skip = (
            done.contains_key(key) ||
            (
                bi.contains_key(concat(hn, "_lf0")) ||
                (
                    bi.contains_key(concat(hn, "_lvd0")) ||
                    (bi.contains_key(concat(hn, "_lve0")) || bi.contains_key(concat(hn, "_vec0")))
                )
            )
        );
        let lp = (if al_truthy(&(skip)) { None } else { xa_air_opt_loop_rec(h, fx) });
        let iv = (if lp.is_none() { None } else { xa_air_opt_loop_iv(lp, fx) });
        if al_truthy(&(skip)) {
            xa_air_opt_lv_try_hdrs(tail(hdrs), fn_, fx, map_put(done, key, true))
        } else if (iv.is_none() && (!lp.is_none())) {
            xa_air_opt_lv_try_hdrs(tail(hdrs), fn_, fx, map_put(done, key, true))
        } else if ((!lp.is_none()) && al_eq(lp[4], sym("entry"))) {
            vec![xa_air_opt_loop_canon_entry(fn_, fx), done, None]
        } else {
            let r = if lp.is_none() {
                xa_air_opt_lv_u_try(fn_, fx, h)
            } else {
                xa_air_opt_lv_try_loop(fn_, fx, lp, iv)
            };
            if al_eq(r, sym("entry")) {
                vec![xa_air_opt_loop_canon_entry(fn_, fx), done, None]
            } else if (r.is_none() || (!al_truthy(&(xa_air_opt_loop_fn_ok_p(head(r)))))) {
                xa_air_opt_lv_try_hdrs(tail(hdrs), fn_, fx, map_put(done, key, true))
            } else {
                vec![
                    head(r),
                    xa_air_opt_lv_done_vhs(map_put(done, key, true), (if pairp(tail(r)) { tail(r) } else { vec![tail(r)] })),
                    true
                ]
            }
        }
    }
}

/// `done` with the vectorization, strength-reduction and unrolling keys of every new vector header name of `vhs` set,
/// so later phases leave the vector loops (both arms of a dual-width rewrite) alone.
pub fn xa_air_opt_lv_done_vhs(done: Val, vhs: Val) -> Val {
    if vhs.is_none() {
        done
    } else {
        xa_air_opt_lv_done_vhs(map_put(map_put(map_put(done, concat("vec:", head(vhs)), true), concat("lsr:", head(vhs)), true), concat("unroll:", head(vhs)), true), tail(vhs))
    }
}

/// Runs loop `f64` box unboxing once, then SIMD auto-vectorization until no candidate remains or `left` is spent.
pub fn xa_air_opt_loop_vec_phase(fn0: Val, done0: Val, cnt: i64, left: i64) -> Val {
    let ub_p = (!done0.contains_key("ubx"));
    let fn1 = (if al_truthy(&(ub_p)) { xa_air_opt_lv_unbox_f64_fn(fn0, 8) } else { fn0 });
    let fn_ = (if al_eq(fn1, fn0) { fn0 } else { xa_air_opt_l_fn_core(fn1) });
    let cnt1 = (if al_eq(fn1, fn0) { cnt } else { al_wrap((cnt + 1)) });
    let done = (if al_truthy(&(ub_p)) { map_put(done0, "ubx", true) } else { done0 });
    let fx = if ((left <= 0) || (xa_air_fn_blocks(fn_).len() > 600)) {
        None
    } else {
        xa_air_opt_loop_fcx(fn_)
    };
    if fx.is_none() {
        vec![fn_, done, cnt1]
    } else {
        let r = xa_air_opt_lv_try_hdrs(xa_air_opt_licm_headers(fx[4], fx[6], None), fn_, fx, done);
        if r.is_none() {
            vec![fn_, done, cnt1]
        } else {
            xa_air_opt_loop_vec_phase(nth(0, r), nth(1, r), (if al_truthy(&(nth(2, r))) { al_wrap((cnt1 + 1)) } else { cnt1 }), al_wrap((left - 1)))
        }
    }
}

/// Map fixtures over a loop-carried `dst`: `lp_fcarry` stores on every iteration (vectorized), `lp_fcond` skips the
/// store on odd `i` and `lp_fswap` hands another vector back to the header (both must stay scalar).
pub fn xa_air_opt_lv_st_src() -> Val {
    concat(xa_air_opt_lv_st_fn("lp_fcarry", "      (jump st))\n", "(hdr mv i2)"), xa_air_opt_lv_st_fn("lp_fcond", "      (= (bt i64) (l.and i (i 1)))\n      (= (on b1) (l.eq bt (i 0)))\n      (br on st (lat dv)))\n", "(hdr mv i2)"), xa_air_opt_lv_st_fn("lp_fswap", "      (jump st))\n", "(hdr a i2)"), xa_air_opt_lv_st_fn("lp_fslow", concat("      (= (el i64) (l.load (type i64) e (i 3)))\n      (= (ok b1) (l.ult i el))\n      (br ok st slow))\n", "    (block slow () (attrs cold)\n      (= (r val) (call.rt (sym rt_b_vec_ref) e e))\n      (jump st))\n"), "(hdr mv i2)"), xa_air_opt_lv_st_fmm("lp_amin", "(lat x a)", "      (ret cv)))\n"), xa_air_opt_lv_st_fmm("lp_fcache", "(lat x nl)", concat("      (= (cb i64) (l.val.bits cv))\n      (= (cn b1) (l.eq cb (i 7)))\n      (br cn rebox back))\n", "    (block rebox ()\n      (= (p ptr) (l.alloc (i 16) (i 4312)))\n      (l.store (type f64) p (i 8) acc)\n", "      (= (bx val) (l.tag p (i 5)))\n      (ret bx))\n    (block back ()\n      (ret cv)))\n")))
}

/// One 3-block `f64` minimum fixture named `name` whose winning edge is the block reference text `win` (the other edge
/// keeps the accumulator and the second value `cv`, entered as the box `b` the accumulator loads) and whose exit block
/// `done` holds the text `exit`.
pub fn xa_air_opt_lv_st_fmm(name: Val, win: Val, exit: Val) -> Val {
    concat("  (func ", name, " ((a val ((kind f64-vec))) (n i64) (b val ((kind f64)))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a val ((kind f64-vec))) (n i64) (b val ((kind f64))))\n", "      (= (b0 f64) (l.load (type f64) b (i 3)))\n", "      (jump (hdr (i 0) b0 b)))\n", "    (block hdr ((i i64) (acc f64) (cv val)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (= (lt b1) (l.fcmp (sym olt) x acc))\n", "      (= (nl val) (h.const nil))\n", "      (br lt ", win, " (lat acc cv)))\n", "    (block lat ((m f64) (cc val))\n", "      (jump (hdr i2 m cc)))\n", "    (block done ()\n", exit)
}

/// One `dst[i] = a[i] * k` fixture named `name` (with a spare generic vector `e`): the `body` block text runs after
/// the header guard, block `st` stores and jumps to the latch `lat`, whose back edge is the block reference text
/// `back`.
pub fn xa_air_opt_lv_st_fn(name: Val, body: Val, back: Val) -> Val {
    concat("  (func ", name, " ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64))\n", "      (jump (hdr d (i 0))))\n", "    (block hdr ((dv val ((kind f64-vec))) (i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", body, "    (block st ()\n", "      (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (xm f64) (l.fmul xa k))\n", "      (l.storex (type f64) dv i (i 8) (i 11) xm)\n", "      (jump (lat dv)))\n", "    (block lat ((mv val ((kind f64-vec))))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump ", back, "))\n", "    (block done ()\n", "      (ret dv)))\n")
}

/// Carried-`dst` map (a dual-width `f64` map whose stripped form is the 2-lane loop), cold-call map, second-value
/// min/max, and soundness guard checks over the transformed loop self-test module `m`: nil when all pass, else
/// failures.
pub fn xa_air_opt_lv_st_checks(m: Val) -> Val {
    xa_air_opt_licm_st_fails(
        vec![
            xa_air_opt_licm_st_check(
                if (xa_air_opt_loop_st_n(m, "lp_fcarry", "v.mul") == 2) {
                    xa_air_opt_lv_st_dual_ok(m, "lp_fcarry", 2, 1)
                } else {
                    None
                },
                "loop-vec-carried-map"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_fcond", "v.mul") == 0),
                "loop-vec-cond-store-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_fswap", "v.mul") == 0),
                "loop-vec-swapped-dst-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_fslow", "v.mul") == 0),
                "loop-vec-cold-call-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_amin", "v.min") == 0),
                "loop-vec-fmm-carry-kept"
            ),
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_fcache", "v.min") == 1), "loop-vec-fmm-cache"),
            xa_air_opt_licm_st_check(xa_air_opt_lv_st_sar_ovf_ok_p(), "loop-sar-u-ovf-kept"),
            xa_air_opt_licm_st_check(xa_air_opt_lv_st_vsum_dom_ok_p(), "vsum-jump-dom-kept")
        ],
        None
    )
}

/// Verify `xa-air-opt-loop-fn` does not BCE-version `(l.sub (l.sar (l.add x 80) 3) base)` where `x + 80` can wrap.
// local
fn xa_air_opt_lv_st_sar_ovf_ok_p() -> Val {
    let s = "(air-module m (func f ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) -> (i64) (attrs loop-opt) (block entry ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) (= (ln i64) (l.load (type i64) v (i 3))) (jump hdr i0 (i 0))) (block hdr ((bi val (fix)) (acc i64)) (attrs loop-header) (= (x i64) (l.val.bits bi)) (= (lm i64) (l.val.bits lim)) (= (c b1) (l.lt x lm)) (br c bd done)) (block bd () (= (x1 i64) (l.add x (i 80))) (= (u1 i64) (l.sar x1 (i 3))) (= (idx i64) (l.sub u1 base)) (= (ok b1) (l.ult idx ln)) (br ok rd oob)) (block rd () (= (b i8) (l.loadx (type i8) v idx (i 1) (i 11))) (= (bu i64) (l.zext (type i64) b)) (= (nacc i64) (l.add acc bu)) (= (nx i64) (l.add x (i 8))) (= (nbi val) (l.fix.word nx) (attr tag0 t)) (jump hdr nbi nacc)) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret acc))))";
    let m0 = tail(xa_air_parse_mod(head(xa_std_parse_lisp(s))));
    let f1 = xa_air_opt_loop_fn(head(xa_air_mod_funcs(m0)));
    (xa_air_opt_loop_st_count(xa_air_fn_blocks(f1), 0, xa_air_fn_blocks(f1).len(), sym("loop-header"), 0) == 1)
}

/// Verify `xa-air-opt-licm-vsum-fn` does not clone a `jump` exit block when the post-loop block uses header/exit defs.
// local
fn xa_air_opt_lv_st_vsum_dom_ok_p() -> Val {
    let s = "(air-module m (func f ((v val ((kind u8-vec))) (n i64) (acc0 i64)) -> (i64) (attrs (effects read write alloc move hp trap div) loop-opt) (block entry ((v val ((kind u8-vec))) (n i64) (acc0 i64)) (jump hdr (i 0) acc0)) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n)) (br c ex bd)) (block ex () (= (ev i64) (l.add acc (i 7))) (jump after)) (block after () (= (out i64) (l.add ev i)) (ret out)) (block bd () (= (s val) (call.rt (sym rt_b_u8_vec_sum) v)) (= (sw i64) (l.val.bits s)) (= (su i64) (l.sar sw (i 3))) (= (nacc i64) (l.add acc su)) (= (ni i64) (l.add i (i 1))) (jump hdr ni nacc))))";
    let m0 = tail(xa_air_parse_mod(head(xa_std_parse_lisp(s))));
    let f0 = head(xa_air_mod_funcs(m0));
    let f1 = xa_air_opt_licm_vsum_fn(f0);
    let m1 = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_attrs(m0), xa_air_mod_data(m0), vec![f1]);
    (if al_eq(f1, f0) { head(xa_air_verify_mod(m1)) } else { None })
}

/// Top-level `'u` linear form `(1 nil nil q+c)` for `(l.sar (l.add|l.sub X (8*q)) 3)` or that shift plus/minus a small
/// constant `|c| <= 2^20` (no invariant terms or negative scale, so `0 <= u + q + c < len` guarantees `X + 8*q` never
/// wraps).
pub fn xa_air_opt_loop_idx_sar_u(i: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(i, fx);
    let as_ = xa_air_opt_loop_def_args(i, fx);
    if (!(xa_list_len(as_) == 2)) {
        None
    } else if ((op == "l.sar") && (xa_air_opt_loop_imm(nth(1, as_)) == 3)) {
        xa_air_opt_loop_lin_sar_u(nth(0, as_), iv, fx)
    } else if ((op == "l.add") || (op == "l.sub")) {
        let sub_p = (op == "l.sub");
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        let k0 = xa_air_opt_loop_imm(a0);
        let k1 = xa_air_opt_loop_imm(a1);
        let sr = (if (numberp(k1) && (k1 >= -1048576) && (k1 <= 1048576)) { cons(a0, (if al_truthy(&(sub_p)) { (0 - k1) } else { k1 })) } else { (if ((!al_truthy(&(sub_p))) && numberp(k0) && (k0 >= -1048576) && (k0 <= 1048576)) { cons(a1, k0) } else { None }) });
        let base = (if sr.is_none() { None } else { xa_air_opt_loop_idx_sar_u_base(head(sr), iv, fx) });
        if base.is_none() {
            None
        } else {
            vec![1, None, None, al_wrap((nth(3, base) + tail(sr)))]
        }
    } else {
        None
    }
}

/// Unwrap `(l.sar x 3)` into `xa-air-opt-loop-lin-sar-u`, else nil.
// local
fn xa_air_opt_loop_idx_sar_u_base(a: Val, iv: Val, fx: Val) -> Val {
    let as_ = xa_air_opt_loop_def_args(a, fx);
    if ((xa_air_opt_loop_def_op(a, fx) == "l.sar") &&
        (xa_list_len(as_) == 2) &&
        (xa_air_opt_loop_imm(nth(1, as_)) == 3)) {
        xa_air_opt_loop_lin_sar_u(nth(0, as_), iv, fx)
    } else {
        None
    }
}

/// Linear form `(1 nil nil q)` in `'u` for `(l.sar (l.add|l.sub X (8*q)) 3)` over a tagged IV `X` (`|q| <= 2^20`),
/// unifying multi-word byte offsets (`bytes-u32-at s (+ i 4)` first & last-byte checks) into one BCE group.
pub fn xa_air_opt_loop_lin_sar_u(x: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(x, fx);
    let as_ = xa_air_opt_loop_def_args(x, fx);
    let sub_p = (op == "l.sub");
    if (!(((op == "l.add") || al_truthy(&(sub_p))) && (xa_list_len(as_) == 2))) {
        None
    } else {
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        let k0 = xa_air_opt_loop_imm(a0);
        let k1 = xa_air_opt_loop_imm(a1);
        let pn = iv[1];
        let k = (if (numberp(k1) && al_truthy(&(xa_air_opt_loop_x_p(a0, pn, true, fx)))) { (if al_truthy(&(sub_p)) { (0 - k1) } else { k1 }) } else { (if ((!al_truthy(&(sub_p))) && numberp(k0) && al_truthy(&(xa_air_opt_loop_x_p(a1, pn, true, fx)))) { k0 } else { None }) });
        if (numberp(k) && ((k & 7) == 0)) {
            let q = (k >> 3);
            if ((q >= -1048576) && (q <= 1048576)) {
                vec![1, None, None, q]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Collect all single-result `i64` SSA instruction defs across every block in the function (excluding block params).
pub fn xa_air_s3_collect_defs(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val) -> Val {
    if (b >= nb) {
        def_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_s3_collect_defs(blocks, al_wrap((b + 1)), nb, xa_air_s3_collect_insts(insts, 0, insts.len(), def_m))
    }
}

// local
fn xa_air_s3_collect_insts(insts: Vec<Val>, i: i64, n: i64, def_m: Val) -> Val {
    if (i >= n) {
        def_m
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        xa_air_s3_collect_insts(insts, al_wrap((i + 1)), n, if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_type(head(ds)).to_string() == "i64")) {
            map_put(def_m, xa_air_v_dst_name(head(ds)), ins)
        } else {
            def_m
        })
    }
}

/// Bounded 3-round unsigned bit-width propagation over function-wide `def-m` (monotone, no phi cycles).
pub fn xa_air_s3_prop_uw(blocks: Vec<Val>, rounds: i64, uw_m: Val, valtbl: Val) -> Val {
    if (rounds <= 0) {
        uw_m
    } else {
        xa_air_s3_prop_uw(blocks, al_wrap((rounds - 1)), xa_air_s3_uw_blks(blocks, 0, blocks.len(), uw_m, valtbl), valtbl)
    }
}

// local
fn xa_air_s3_uw_blks(blocks: Vec<Val>, b: i64, nb: i64, uw_m: Val, valtbl: Val) -> Val {
    if (b >= nb) {
        uw_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_s3_uw_blks(blocks, al_wrap((b + 1)), nb, xa_air_s3_uw_insts(insts, 0, insts.len(), uw_m, valtbl), valtbl)
    }
}

// local
fn xa_air_s3_uw_insts(insts: Vec<Val>, i: i64, n: i64, uw_m: Val, valtbl: Val) -> Val {
    if (i >= n) {
        uw_m
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_type(head(ds)).to_string() == "i64")) {
            let d0 = xa_air_v_dst_name(head(ds));
            let nw = xa_air_s3_inst_uw(xa_air_inst_op(ins).to_string(), xa_air_inst_args(ins), uw_m, valtbl);
            let cur = uw_m.get(d0);
            xa_air_s3_uw_insts(insts, al_wrap((i + 1)), n, if ((nw >= 0) && (nw < 64) && (cur.is_none() || (nw < cur))) {
                map_put(uw_m, d0, nw)
            } else {
                uw_m
            }, valtbl)
        } else {
            xa_air_s3_uw_insts(insts, al_wrap((i + 1)), n, uw_m, valtbl)
        }
    }
}

/// True when `op` is a signed/equality 64-bit integer comparison safe for `shl 3` cancellation under `fits60`.
pub fn xa_air_s3_cmp_op_p(op: Val) -> Val {
    (
        (op == "l.eq") ||
        ((op == "l.ne") || ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || (op == "l.ge")))))
    )
}

/// Match `(l.shl x (i 3))` with `fits60(x)` -> `x`, else nil.
pub fn xa_air_s3_shl3_fit(v: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    let ins = def_m.get(v);
    if ins.is_none() {
        None
    } else {
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.shl") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            tail(tail(as_)).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&(xa_air_s3_fits60_p(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl)))) {
            xa_air_v_op_arg1(nth(0, as_))
        } else {
            None
        }
    }
}

/// Match `(l.and (l.shl x (i 3)) (i M))` (either order) with `M >= 0` and `(M & 7) == 0` -> `(cons x (fxshr M 3))`.
pub fn xa_air_s3_and_shl3(v: Val, def_m: Val) -> Val {
    let ins = def_m.get(v);
    if ins.is_none() {
        None
    } else {
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (!((op == "l.and") && pairp(as_) && pairp(tail(as_)) && tail(tail(as_)).is_none())) {
            None
        } else {
            let t0 = xa_air_v_op_tag(nth(0, as_));
            let t1 = xa_air_v_op_tag(nth(1, as_));
            let vp = (if (al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) { cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))) } else { (if (al_eq(t1, sym("var")) && al_eq(t0, sym("imm-i"))) { cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(0, as_))) } else { None }) });
            if vp.is_none() {
                None
            } else {
                let m = tail(vp);
                let sins = def_m.get(head(vp));
                if (al_truthy(&(xa_air_s3_fixnum_p(m))) &&
                    (m >= 0) &&
                    ((m & 7) == 0) &&
                    (!sins.is_none()) &&
                    (xa_air_inst_op(sins).to_string() == "l.shl") &&
                    al_truthy(&({
                        let sas = xa_air_inst_args(sins);
                        (
                            pairp(sas) &&
                            (
                                pairp(tail(sas)) &&
                                (
                                    tail(tail(sas)).is_none() &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                                        (al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, sas)) == 3))
                                    )
                                )
                            )
                        )
                    }))) {
                    cons(xa_air_v_op_arg1(nth(0, xa_air_inst_args(sins))), (m >> 3))
                } else {
                    None
                }
            }
        }
    }
}

/// Peel up to `d` invariant `l.add` addends and optional +1 lane step from `idx` down to the IV: `(invs . delta)` or nil.
pub fn xa_air_opt_lv_fr_peel_idx(idx: Val, iv: Val, lp: Val, fx: Val, invs: Val, delta: i64, d: i64) -> Val {
    let pn = iv[1];
    let pval = iv[2];
    let unit = (if al_truthy(&(pval)) { 8 } else { 1 });
    if ((al_truthy(&(pval)) && al_truthy(&(xa_air_opt_loop_x_p(idx, pn, true, fx)))) ||
        ((!al_truthy(&(pval))) && al_truthy(&(xa_air_opt_loop_u_p(idx, pn, None, fx))))) {
        if ((delta == 0) || (delta == 1)) {
            cons(reverse(invs), delta)
        } else {
            None
        }
    } else if (d <= 0) {
        None
    } else if ((xa_air_opt_loop_def_op(idx, fx) == "l.add") &&
        (xa_list_len(xa_air_opt_loop_def_args(idx, fx)) == 2)) {
        let as_ = xa_air_opt_loop_def_args(idx, fx);
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        let k0 = xa_air_opt_loop_imm(a0);
        let k1 = xa_air_opt_loop_imm(a1);
        if (k1 == unit) {
            xa_air_opt_lv_fr_peel_idx(a0, iv, lp, fx, invs, al_wrap((delta + 1)), al_wrap((d - 1)))
        } else if (k0 == unit) {
            xa_air_opt_lv_fr_peel_idx(a1, iv, lp, fx, invs, al_wrap((delta + 1)), al_wrap((d - 1)))
        } else if al_truthy(&(xa_air_opt_loop_inv_i64_p(a1, lp, fx))) {
            xa_air_opt_lv_fr_peel_idx(a0, iv, lp, fx, cons(a1, invs), delta, al_wrap((d - 1)))
        } else if al_truthy(&(xa_air_opt_loop_inv_i64_p(a0, lp, fx))) {
            xa_air_opt_lv_fr_peel_idx(a1, iv, lp, fx, cons(a0, invs), delta, al_wrap((d - 1)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Match `(l.loadx (type f64) base idx sc 11|19)` from invariant `f64-vec`: `(list base invs delta)` or nil.
pub fn xa_air_opt_lv_fr_ld(op: Val, lp: Val, iv: Val, fx: Val) -> Val {
    let ins = if al_truthy(&(xa_air_opt_licm_var_p(op))) {
        xa_air_opt_loop_def(nth(1, op), fx)
    } else {
        None
    };
    let as_ = if ((!ins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.loadx")) {
        xa_air_inst_args(ins)
    } else {
        None
    };
    let sc = (if (xa_list_len(as_) == 5) { xa_air_opt_loop_imm(nth(3, as_)) } else { None });
    let disp = (if (xa_list_len(as_) == 5) { xa_air_opt_loop_imm(nth(4, as_)) } else { None });
    let want_sc = (if al_truthy(&(iv[2])) { 1 } else { 8 });
    let d0 = (if (disp == 11) { 0 } else { (if (disp == 19) { 1 } else { -1 }) });
    if ((d0 >= 0) &&
        (sc == want_sc) &&
        pairp(nth(0, as_)) &&
        al_eq(head(nth(0, as_)), sym("imm-type")) &&
        ((nth(1, nth(0, as_))).to_string() == "f64") &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) &&
        al_truthy(&(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, as_)), fx[2]), "f64-vec"))) &&
        al_truthy(&(xa_air_opt_loop_inv_p(nth(1, as_), lp, fx)))) {
        let p = xa_air_opt_lv_fr_peel_idx(nth(2, as_), iv, lp, fx, None, d0, 4);
        if p.is_none() {
            None
        } else {
            vec![nth(1, as_), head(p), tail(p)]
        }
    } else {
        None
    }
}

/// Match a pure `f64` per-lane expression tree at lane `delta` (depth <= 6): `'ld`, `'sc`, `'un`, `'bin`, or `'fma`.
pub fn xa_air_opt_lv_fr_tree(op: Val, delta: i64, lp: Val, iv: Val, fx: Val, d: i64) -> Val {
    if ((d > 6) ||
        (!al_truthy(&(xa_air_opt_licm_var_p(op)))) ||
        (!(xa_air_opt_licm_type_of(nth(1, op), fx[2]) == "f64"))) {
        None
    } else if al_truthy(&({
        let ld = xa_air_opt_lv_fr_ld(op, lp, iv, fx);
        ((!ld.is_none()) && (nth(2, ld) == delta))
    })) {
        let ld = xa_air_opt_lv_fr_ld(op, lp, iv, fx);
        vec![sym("ld"), nth(0, ld), nth(1, ld)]
    } else if (al_truthy(&(xa_air_opt_loop_inv_p(op, lp, fx))) ||
        ((xa_air_opt_loop_def_op(op, fx) == "l.bitcast") &&
            (xa_list_len(xa_air_opt_loop_def_args(op, fx)) == 2) &&
            numberp(xa_air_opt_loop_imm(nth(1, xa_air_opt_loop_def_args(op, fx)))))) {
        vec![sym("sc"), op]
    } else {
        xa_air_opt_lv_fr_tree_op(op, delta, lp, iv, fx, d)
    }
}

/// Arithmetic node case of `xa-air-opt-lv-fr-tree` (mutual helper, zero non-tail self-recursion).
pub fn xa_air_opt_lv_fr_tree_op(op: Val, delta: i64, lp: Val, iv: Val, fx: Val, d: i64) -> Val {
    let iop = xa_air_opt_loop_def_op(op, fx);
    let as_ = xa_air_opt_loop_def_args(op, fx);
    let vop = xa_air_opt_lv_map_vop(iop, "f64");
    let site = xa_air_opt_licm_site(nth(1, op), fx[2], fx[0]);
    if (vop.is_none() ||
        (vop == "v.min") ||
        (vop == "v.max") ||
        site.is_none() ||
        (!(lp[1].contains_key(nth(0, site))))) {
        None
    } else if ((vop == "v.sqrt") && (xa_list_len(as_) == 1)) {
        let tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, al_wrap((d + 1)));
        if al_truthy(&(tx)) {
            vec![sym("un"), vop, tx]
        } else {
            None
        }
    } else if ((vop == "v.fma") && (xa_list_len(as_) == 3)) {
        let tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, al_wrap((d + 1)));
        let ty = if al_truthy(&(tx)) {
            xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, al_wrap((d + 1)))
        } else {
            None
        };
        let tz = if al_truthy(&(ty)) {
            xa_air_opt_lv_fr_tree(nth(2, as_), delta, lp, iv, fx, al_wrap((d + 1)))
        } else {
            None
        };
        if al_truthy(&(tz)) {
            vec![sym("fma"), tx, ty, tz]
        } else {
            None
        }
    } else if (xa_list_len(as_) == 2) {
        let tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, al_wrap((d + 1)));
        let ty = if al_truthy(&(tx)) {
            xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, al_wrap((d + 1)))
        } else {
            None
        };
        if al_truthy(&(ty)) {
            vec![sym("bin"), vop, tx, ty]
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect `(list lds scs has-ld nops)` from tree worklist `wl` (deduplicated).
pub fn xa_air_opt_lv_fr_scan(wl: Val, lds: Val, scs: Val, has_ld: Val, nops: i64) -> Val {
    if wl.is_none() {
        vec![lds, scs, has_ld, nops]
    } else {
        let nd = head(wl);
        let tg = (if pairp(nd) { head(nd) } else { None });
        if al_eq(tg, sym("ld")) {
            let lk = cons(nth(1, nd), nth(2, nd));
            xa_air_opt_lv_fr_scan(tail(wl), (if al_truthy(&(xa_air_opt_lv_mem_op_p(lk, lds))) { lds } else { cons(lk, lds) }), scs, true, nops)
        } else if al_eq(tg, sym("sc")) {
            let s = nth(1, nd);
            xa_air_opt_lv_fr_scan(tail(wl), lds, (if al_truthy(&(xa_air_opt_lv_mem_op_p(s, scs))) { scs } else { cons(s, scs) }), has_ld, nops)
        } else if al_eq(tg, sym("un")) {
            xa_air_opt_lv_fr_scan(cons(nth(2, nd), tail(wl)), lds, scs, has_ld, al_wrap((nops + 1)))
        } else if al_eq(tg, sym("bin")) {
            xa_air_opt_lv_fr_scan(cons(nth(2, nd), cons(nth(3, nd), tail(wl))), lds, scs, has_ld, al_wrap((nops + 1)))
        } else if al_eq(tg, sym("fma")) {
            xa_air_opt_lv_fr_scan(cons(nth(1, nd), cons(nth(2, nd), cons(nth(3, nd), tail(wl)))), lds, scs, has_ld, al_wrap((nops + 1)))
        } else {
            xa_air_opt_lv_fr_scan(tail(wl), lds, scs, has_ld, nops)
        }
    }
}

/// True when latch arg `la` unconditionally resets cache param `cnm` to `nil` and `cnm` has no in-loop uses (2 exit uses).
pub fn xa_air_opt_lv_fr_cache_la_ok_p(la: Val, cnm: Val, fx: Val) -> Val {
    let blocks = fx[0];
    (
        (xa_air_opt_loop_def_op(la, fx) == "h.const") &&
        (
            (xa_air_opt_loop_def_args(la, fx) == vec![vec![sym("imm-nil")]]) &&
            (xa_air_opt_lv_var_uses(blocks, 0, blocks.len(), vec![sym("var"), cnm], 0) == 2)
        )
    )
}

/// Classify header params `hps[k..]`: returns `(accs . cidxs)` when every param is IV, invariant, proven cache, or `f64` acc.
pub fn xa_air_opt_lv_fr_params(hps: Val, k: i64, iv: Val, lp: Val, cmap: Val, fx: Val, accs: Val, cidxs: Val) -> Val {
    if hps.is_none() {
        cons(reverse(accs), reverse(cidxs))
    } else {
        let p = head(hps);
        let pn = nth(0, p);
        let la = nth(k, lp[6]);
        if ((k == iv[0]) || (la == vec![sym("var"), pn])) {
            xa_air_opt_lv_fr_params(tail(hps), al_wrap((k + 1)), iv, lp, cmap, fx, accs, cidxs)
        } else if (cmap.contains_key(k) && al_truthy(&(xa_air_opt_lv_fr_cache_la_ok_p(la, pn, fx)))) {
            xa_air_opt_lv_fr_params(tail(hps), al_wrap((k + 1)), iv, lp, cmap, fx, accs, cons(k, cidxs))
        } else if (nth(1, p) == "f64") {
            xa_air_opt_lv_fr_params(tail(hps), al_wrap((k + 1)), iv, lp, cmap, fx, cons(k, accs), cidxs)
        } else {
            None
        }
    }
}

/// Match Mode A update of `f64` acc `(k, pn)` at lane `delta`: `('ufma tx ty)` or `('ubin vop af t)` or nil.
pub fn xa_air_opt_lv_fr_upd_a(la: Val, pn: Val, delta: i64, lp: Val, iv: Val, fx: Val) -> Val {
    let op = xa_air_opt_loop_def_op(la, fx);
    let as_ = xa_air_opt_loop_def_args(la, fx);
    let av = vec![sym("var"), pn];
    if ((op == "l.fma") && (xa_list_len(as_) == 3) && (nth(2, as_) == av)) {
        let tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, 0);
        let ty = (if al_truthy(&(tx)) { xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, 0) } else { None });
        if (al_truthy(&(tx)) &&
            al_truthy(&(ty)) &&
            al_truthy(&(nth(2, xa_air_opt_lv_fr_scan(vec![tx, ty], None, None, None, 0))))) {
            vec![sym("ufma"), tx, ty]
        } else {
            None
        }
    } else if ((xa_list_len(as_) == 2) && ((op == "l.fadd") || (op == "l.fsub") || (op == "l.fmul"))) {
        let vop = xa_air_opt_lv_map_vop(op, "f64");
        let af = (nth(0, as_) == av);
        let bs = (nth(1, as_) == av);
        let t0 = (if (al_truthy(&(af)) && (!al_truthy(&(bs)))) { xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, 0) } else { (if (al_truthy(&(bs)) && (!al_truthy(&(af)))) { xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, 0) } else { None }) });
        if (al_truthy(&(t0)) && al_truthy(&(nth(2, xa_air_opt_lv_fr_scan(vec![t0], None, None, None, 0))))) {
            vec![sym("ubin"), vop, af, t0]
        } else {
            None
        }
    } else {
        None
    }
}

/// Partition `accs` into `(d0-list . d1-list)` of `(k . upd)` for Mode A, or nil.
pub fn xa_air_opt_lv_fr_split_a(accs: Val, hps: Val, lp: Val, iv: Val, fx: Val, d0: Val, d1: Val) -> Val {
    if accs.is_none() {
        cons(reverse(d0), reverse(d1))
    } else {
        let k = head(accs);
        let pn = nth(0, nth(k, hps));
        let la = nth(k, lp[6]);
        let u0 = xa_air_opt_lv_fr_upd_a(la, pn, 0, lp, iv, fx);
        let u1 = (if al_truthy(&(u0)) { None } else { xa_air_opt_lv_fr_upd_a(la, pn, 1, lp, iv, fx) });
        if (!u0.is_none()) {
            xa_air_opt_lv_fr_split_a(tail(accs), hps, lp, iv, fx, cons(cons(k, u0), d0), d1)
        } else if (!u1.is_none()) {
            xa_air_opt_lv_fr_split_a(tail(accs), hps, lp, iv, fx, d0, cons(cons(k, u1), d1))
        } else {
            None
        }
    }
}

/// Pair every `(k0 . upd)` in `d0` with an unused matching `(k1 . upd)` in `d1`: list of `(list k0 k1 upd)` or nil.
pub fn xa_air_opt_lv_fr_pair_a(d0: Val, d1: Val, used: Val, acc: Val) -> Val {
    if d0.is_none() {
        if (used.len() == xa_list_len(d1)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let m = xa_air_opt_lv_fr_find_a(tail(head(d0)), d1, used);
        if m.is_none() {
            None
        } else {
            xa_air_opt_lv_fr_pair_a(tail(d0), d1, map_put(used, m, true), cons(vec![head(head(d0)), m, tail(head(d0))], acc))
        }
    }
}

/// Find first unused `(k1 . u1)` in `d1` with `u1 == want`, returning `k1` or nil.
pub fn xa_air_opt_lv_fr_find_a(want: Val, d1: Val, used: Val) -> Val {
    if d1.is_none() {
        None
    } else if ((!used.contains_key(head(head(d1)))) && (tail(head(d1)) == want)) {
        head(head(d1))
    } else {
        xa_air_opt_lv_fr_find_a(want, tail(d1), used)
    }
}

/// Match Mode B updates for `accs` (`step = 1`, `2..4` accs): list of `(list k sop af tree)` or nil.
pub fn xa_air_opt_lv_fr_match_b(accs: Val, hps: Val, lp: Val, iv: Val, fx: Val, out: Val) -> Val {
    if accs.is_none() {
        reverse(out)
    } else {
        let k = head(accs);
        let pn = nth(0, nth(k, hps));
        let av = vec![sym("var"), pn];
        let la = nth(k, lp[6]);
        let op = xa_air_opt_loop_def_op(la, fx);
        let as_ = xa_air_opt_loop_def_args(la, fx);
        let ok = ((xa_list_len(as_) == 2) && ((op == "l.fadd") || (op == "l.fsub")));
        let af = (if al_truthy(&(ok)) { (nth(0, as_) == av) } else { None });
        let bs = (if al_truthy(&(ok)) { ((op == "l.fadd") && (nth(1, as_) == av)) } else { None });
        let t0 = (if (al_truthy(&(af)) && (!al_truthy(&(bs)))) { xa_air_opt_lv_fr_tree(nth(1, as_), 0, lp, iv, fx, 0) } else { (if (al_truthy(&(bs)) && (!al_truthy(&(af)))) { xa_air_opt_lv_fr_tree(nth(0, as_), 0, lp, iv, fx, 0) } else { None }) });
        if (al_truthy(&(t0)) && al_truthy(&(nth(2, xa_air_opt_lv_fr_scan(vec![t0], None, None, None, 0))))) {
            xa_air_opt_lv_fr_match_b(tail(accs), hps, lp, iv, fx, cons(vec![k, op, af, t0], out))
        } else {
            None
        }
    }
}

