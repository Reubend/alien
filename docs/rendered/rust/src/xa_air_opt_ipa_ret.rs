// [Alien pure view (rust) | 248 fns, 0 structs | 0 effectful]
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

/// Finds the instruction index defining SSA variable `nm` in `insts`, or -1.
pub fn xa_air_ipa_find_def_idx(insts: Val, i: i64, n: i64, nm: Val) -> Val {
    if (i >= n) {
        -1
    } else if (xa_air_sroa_dst1(al_vec_ref(insts, i)) == nm) {
        i
    } else {
        xa_air_ipa_find_def_idx(insts, al_wrap((i + 1)), n, nm)
    }
}

/// Resolves `opnd` to a constant symbol name if defined in `fn` by `(h.const (sym S))`, else nil.
pub fn xa_air_ipa_const_sym_of(opnd: Val, fn_: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ve = xa_air_fn_valtbl(fn_).get(xa_air_v_op_arg1(opnd));
        if (ve.is_none() || (!(nth(5, ve) == "h.const"))) {
            None
        } else {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(fn_), nth(3, ve))), nth(4, ve));
            let args = xa_air_inst_args(ins);
            if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
                xa_air_v_op_arg1(head(args)).to_string()
            } else {
                None
            }
        }
    }
}

/// Scans the instructions between `alloc-idx+1` and `tag-idx-1` for the stores of raw struct `pnm` whose `nf` fields
/// have type `fty`. Returns `(sym-name slots-map del-map store-cnt)` or nil on any other use.
pub fn xa_air_ipa_scan_raw_stores(insts: Val, i: i64, end: i64, pnm: Val, nf: i64, fty: Val, fn_: Val, sym_nm: Val, slots: Val, dels: Val, scnt: i64) -> Val {
    if (i >= end) {
        if ((!sym_nm.is_none()) && (slots.len() == nf) && (scnt == al_wrap((nf + 1)))) {
            vec![sym_nm, slots, dels, scnt]
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let p_used = xa_air_ipa_ops_ref_p(args, map_put(HashMap::new(), pnm, true));
        if (!al_truthy(&(p_used))) {
            xa_air_ipa_scan_raw_stores(insts, al_wrap((i + 1)), end, pnm, nf, fty, fn_, sym_nm, slots, dels, scnt)
        } else if (!((op == "l.store") &&
            (xa_list_len(args) == 4) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, args)) == pnm) &&
            (!(al_truthy(&(xa_air_ipa_ops_ref_p(vec![nth(3, args)], map_put(HashMap::new(), pnm, true)))))))) {
            None
        } else {
            let sty = xa_air_sroa_imm_type(nth(0, args));
            let off = xa_air_sroa_imm_int(nth(2, args));
            let val_op = nth(3, args);
            if ((sty == "val") && (!off.is_none()) && (off == 8) && sym_nm.is_none()) {
                let sn = xa_air_ipa_const_sym_of(val_op, fn_);
                if sn.is_none() {
                    None
                } else {
                    xa_air_ipa_scan_raw_stores(insts, al_wrap((i + 1)), end, pnm, nf, fty, fn_, sn, slots, map_put(dels, i, true), al_wrap((scnt + 1)))
                }
            } else if ((sty == fty) && (!off.is_none()) && (off >= 16) && (al_mod(al_wrap((off - 16)), 8) == 0)) {
                let slot = al_wrap(al_div(al_wrap((off - 16)), 8));
                if ((slot < 0) || (slot >= nf) || slots.contains_key(slot)) {
                    None
                } else {
                    xa_air_ipa_scan_raw_stores(insts, al_wrap((i + 1)), end, pnm, nf, fty, fn_, sym_nm, map_put(slots, slot, val_op), map_put(dels, i, true), al_wrap((scnt + 1)))
                }
            } else {
                None
            }
        }
    }
}

/// Collects ordered slot operands `0..nf-1` from `slots-map`.
pub fn xa_air_ipa_slots_list(slots: Val, k: i64, nf: i64, acc: Val) -> Val {
    if (k >= nf) {
        reverse(acc)
    } else {
        xa_air_ipa_slots_list(slots, al_wrap((k + 1)), nf, cons(slots.get(k), acc))
    }
}

/// Recognizes a fresh raw `i64` (header subtag 152) or `f64` (120) struct of 1..4 fields tagged at `tag-idx` of
/// `insts`, returning the site record `('raw fops fty (size hdr sym) nil dels)` or nil.
pub fn xa_air_ipa_match_raw_ret(insts: Val, tag_idx: i64, tag_ins: Val, fn_: Val, use_cnt: Val) -> Val {
    let targs = xa_air_inst_args(tag_ins);
    if (!((xa_list_len(targs) == 2) &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("var")) &&
        (xa_air_sroa_imm_int(nth(1, targs)) == 5))) {
        None
    } else {
        let pnm = xa_air_v_op_arg1(head(targs));
        let aidx = xa_air_ipa_find_def_idx(insts, 0, tag_idx, pnm);
        if (aidx < 0) {
            None
        } else {
            let ains = al_vec_ref(insts, aidx);
            let aop = xa_air_inst_op(ains).to_string();
            let aargs = xa_air_inst_args(ains);
            let sz = if ((aop == "l.alloc") && (xa_list_len(aargs) == 2)) {
                xa_air_sroa_imm_int(nth(0, aargs))
            } else {
                None
            };
            let hdr = (if (!sz.is_none()) { xa_air_sroa_imm_int(nth(1, aargs)) } else { None });
            let sub = (if hdr.is_none() { -1 } else { (hdr & 255) });
            let fty = (if (sub == 152) { "i64" } else { (if (sub == 120) { "f64" } else { None }) });
            let nf = if ((!sz.is_none()) && (sz >= 24) && (al_mod(al_wrap((sz - 16)), 8) == 0)) {
                al_wrap(al_div(al_wrap((sz - 16)), 8))
            } else {
                -1
            };
            if ((nf < 1) ||
                (nf > 4) ||
                fty.is_none() ||
                (!(xa_air_ipa_get_cnt(use_cnt, pnm) == al_wrap((nf + 2))))) {
                None
            } else {
                let sr = xa_air_ipa_scan_raw_stores(insts, al_wrap((aidx + 1)), tag_idx, pnm, nf, fty, fn_, None, HashMap::new(), map_put(map_put(HashMap::new(), aidx, true), tag_idx, true), 0);
                if sr.is_none() {
                    None
                } else {
                    vec![
                        sym("raw"),
                        xa_air_ipa_slots_list(nth(1, sr), 0, nf, None),
                        fty,
                        vec![sz, hdr, nth(0, sr)],
                        None,
                        nth(2, sr)
                    ]
                }
            }
        }
    }
}

/// True when `ops` are exactly `(var p)` of the parameters `ps`, in order.
pub fn xa_air_ipa_ops_are_params_p(ops: Val, ps: Val) -> Val {
    if (ops.is_none() && ps.is_none()) {
        true
    } else if (ops.is_none() || ps.is_none()) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        (xa_air_v_op_arg1(head(ops)) == xa_air_v_param_name(head(ps)))) {
        xa_air_ipa_ops_are_params_p(tail(ops), tail(ps))
    } else {
        None
    }
}

/// Return-join role of block `b` for `n` return slots: `t` for a root (an instruction-free, non-entry, non-handler block
/// of `n` parameters whose `ret` returns exactly them), the parent block name for an inner join (one that `jump`s
/// exactly its parameters to another block), or nil.
pub fn xa_air_ipa_rj_role(blk: Val, b: i64, n: i64) -> Val {
    let term = xa_air_blk_term(blk);
    let op = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
    let ps = xa_air_blk_params(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if ((b == 0) ||
        (xa_air_blk_insts(blk).len() > 0) ||
        (!(xa_list_len(ps) == n)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) {
        None
    } else if (op == "ret") {
        if al_truthy(&(xa_air_ipa_ops_are_params_p(targs, ps))) {
            true
        } else {
            None
        }
    } else if ((op == "jump") &&
        pairp(targs) &&
        tail(targs).is_none() &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
        al_truthy(&(xa_air_ipa_ops_are_params_p(xa_air_v_op_arg2(head(targs)), ps)))) {
        xa_air_v_op_arg1(head(targs))
    } else {
        None
    }
}

/// Records each block-reference target of the operands `ops` of block `b` in `inc` (name -> list of `(b kind args)`,
/// `kind` 'j for a `jump` and 'o for any other terminator or instruction).
pub fn xa_air_ipa_inc_ops(ops: Val, b: i64, kind: Val, inc: Val) -> Val {
    if ops.is_none() {
        inc
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) {
        let nm = xa_air_v_op_arg1(head(ops));
        xa_air_ipa_inc_ops(tail(ops), b, kind, map_put(inc, nm, cons(vec![b, kind, xa_air_v_op_arg2(head(ops))], inc.get(nm))))
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_ipa_inc_ops(cons(nth(2, head(ops)), tail(ops)), b, kind, inc)
    } else {
        xa_air_ipa_inc_ops(tail(ops), b, kind, inc)
    }
}

/// Incoming edges of every block (`xa-air-ipa-inc-ops`); targets of instruction operands (handlers, `h.case` arms) get
/// `(-1 o nil)` edges, so they never count as return joins or single-edge blocks.
pub fn xa_air_ipa_inc_blks(blocks: Val, b: i64, nb: i64, inc: Val) -> Val {
    if (b >= nb) {
        inc
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let k = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "jump")) {
            sym("j")
        } else {
            sym("o")
        };
        let inc1 = (if term.is_none() { inc } else { xa_air_ipa_inc_ops(xa_air_term_args(term), b, k, inc) });
        xa_air_ipa_inc_blks(blocks, al_wrap((b + 1)), nb, xa_air_ipa_inc_insts(xa_air_blk_insts(blk), 0, inc1))
    }
}

/// Records the block-reference targets of instruction operands as `(-1 o nil)` edges.
pub fn xa_air_ipa_inc_insts(insts: Val, i: i64, inc: Val) -> Val {
    if (i >= insts.len()) {
        inc
    } else {
        xa_air_ipa_inc_insts(insts, al_wrap((i + 1)), xa_air_ipa_inc_ops(xa_air_inst_args(al_vec_ref(insts, i)), -1, sym("o"), inc))
    }
}

/// True when every edge of `es` comes from a `jump` terminator.
pub fn xa_air_ipa_all_jumps_p(es: Val) -> Val {
    if es.is_none() {
        true
    } else if (!(al_eq(nth(1, head(es)), sym("j")))) {
        None
    } else {
        xa_air_ipa_all_jumps_p(tail(es))
    }
}

/// Candidate return joins of `blocks` from `b`: block name -> role for each block with a role whose incoming edges are
/// all `jump`s.
pub fn xa_air_ipa_rj_cands(blocks: Val, b: i64, nb: i64, n: i64, inc: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let role = xa_air_ipa_rj_role(blk, b, n);
        let es = (if role.is_none() { None } else { inc.get(xa_air_blk_name(blk)) });
        xa_air_ipa_rj_cands(blocks, al_wrap((b + 1)), nb, n, inc, if ((!role.is_none()) && pairp(es) && al_truthy(&(xa_air_ipa_all_jumps_p(es)))) {
            map_put(acc, xa_air_blk_name(blk), role)
        } else {
            acc
        })
    }
}

/// True when following the parent roles from join `nm` reaches a root within `fuel` steps.
pub fn xa_air_ipa_rj_rooted_p(nm: Val, cands: Val, fuel: i64) -> Val {
    let role = cands.get(nm);
    if al_eq(role, true) {
        true
    } else if (role.is_none() || (fuel <= 0)) {
        None
    } else {
        xa_air_ipa_rj_rooted_p(role, cands, al_wrap((fuel - 1)))
    }
}

/// The candidate joins of `ks` whose parent chain reaches a root.
pub fn xa_air_ipa_rj_keep(ks: Val, cands: Val, fuel: i64, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_ipa_rj_keep(tail(ks), cands, fuel, if al_truthy(&(xa_air_ipa_rj_rooted_p(head(ks), cands, fuel))) {
            map_put(acc, head(ks), cands.get(head(ks)))
        } else {
            acc
        })
    }
}

/// Return sites of `blocks` from `b`: returns `(sites fwds)` with sites `(b ops)` (the block whose `ret`, or `jump` into
/// a return join of `joins`, supplies the slot operands `ops`) and fwds `(b callee args)` (a plain `tailcall` of a
/// direct callee), or nil when a path ends in any other terminator.
pub fn xa_air_ipa_ret_sites(blocks: Val, b: i64, nb: i64, joins: Val, sites: Val, fwds: Val) -> Val {
    if (b >= nb) {
        vec![sites, fwds]
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let op = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let j_p = joins.contains_key(xa_air_blk_name(blk));
        if ((op == "trap") || (op == "unreachable") || (op == "br") || (op == "switch")) {
            xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, sites, fwds)
        } else if (op == "jump") {
            let tgt = xa_air_v_op_arg1(head(targs));
            xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, if (joins.contains_key(tgt) && (!al_truthy(&(j_p)))) {
                cons(vec![b, xa_air_v_op_arg2(head(targs))], sites)
            } else {
                sites
            }, fwds)
        } else if (op == "ret") {
            xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, (if al_truthy(&(j_p)) { sites } else { cons(vec![b, targs], sites) }), fwds)
        } else if ((op == "tailcall") &&
            xa_air_term_attrs(term).is_none() &&
            pairp(targs) &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, sites, cons(vec![b, xa_air_v_op_arg1(head(targs)).to_string(), tail(targs)], fwds))
        } else {
            None
        }
    }
}

/// Sole incoming argument lists: block name -> arguments, for every non-entry block of `ks` with exactly one incoming
/// terminator edge.
pub fn xa_air_ipa_inc1(ks: Val, inc: Val, entry: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let es = inc.get(head(ks));
        xa_air_ipa_inc1(tail(ks), inc, entry, if (pairp(es) && tail(es).is_none() && (nth(0, head(es)) >= 0) && (!(head(ks) == entry))) {
            map_put(acc, head(ks), nth(2, head(es)))
        } else {
            acc
        })
    }
}

/// Index of parameter `nm` in `ps`, or -1.
pub fn xa_air_ipa_param_idx(ps: Val, nm: Val, j: i64) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == nm) {
        j
    } else {
        xa_air_ipa_param_idx(tail(ps), nm, al_wrap((j + 1)))
    }
}

/// Defining instruction of variable `nm` under value table `vt` (nil for a parameter or an unknown name).
pub fn xa_air_ipa_def_inst(nm: Val, vt: Val, blocks: Val) -> Val {
    let ve = vt.get(nm);
    if (ve.is_none() || (!(numberp(nth(4, ve)))) || (nth(4, ve) < 0) || (nth(3, ve) >= blocks.len())) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve)));
        if (nth(4, ve) >= insts.len()) {
            None
        } else {
            al_vec_ref(insts, nth(4, ve))
        }
    }
}

/// Operand whose value `op` carries: walks `h.check` / `h.refine` sources and the parameters of single-edge blocks
/// (`inc1`) for at most `fuel` steps.
pub fn xa_air_ipa_resolve(op: Val, vt: Val, blocks: Val, inc1: Val, fuel: i64) -> Val {
    if ((fuel <= 0) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        op
    } else {
        let nm = xa_air_v_op_arg1(op);
        let ve = vt.get(nm);
        let dop = (if ve.is_none() { "" } else { nth(5, ve) });
        if (dop == "param") {
            let blk = al_vec_ref(blocks, nth(3, ve));
            let args = inc1.get(xa_air_blk_name(blk));
            let j = (if args.is_none() { -1 } else { xa_air_ipa_param_idx(xa_air_blk_params(blk), nm, 0) });
            if ((j < 0) || (j >= xa_list_len(args))) {
                op
            } else {
                xa_air_ipa_resolve(nth(j, args), vt, blocks, inc1, al_wrap((fuel - 1)))
            }
        } else if ((dop == "h.check") || (dop == "h.refine")) {
            let ins = xa_air_ipa_def_inst(nm, vt, blocks);
            let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
            let src = (if (dop == "h.check") { nth(1, args) } else { head(args) });
            if src.is_none() {
                op
            } else {
                xa_air_ipa_resolve(src, vt, blocks, inc1, al_wrap((fuel - 1)))
            }
        } else {
            op
        }
    }
}

/// Box class of slot operand `op` (`ctx` = `(vt blocks inc1 dk use-cnt)`): 'fresh for a single-use `h.f64.box` result
/// or an `f64` runtime result that H-to-L boxes (`rt_b_f64*`, `rt_b_f32_vec*`), 'const for a single-use `f64` datum,
/// 'f64 for any other proven `f64` (a shared box or datum, parameter, or field whose box already exists), or nil.
pub fn xa_air_ipa_f64_class(op: Val, ctx: Val) -> Val {
    let r = xa_air_ipa_resolve(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), 16);
    if (!(al_eq(xa_air_v_op_tag(r), sym("var")))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(r);
        let ve = (nth(0, ctx)).get(nm);
        let ins = xa_air_ipa_def_inst(nm, nth(0, ctx), nth(1, ctx));
        if ve.is_none() {
            None
        } else if ins.is_none() {
            if al_truthy(&(xa_air_opt_h_facts_satisfy_p(nth(2, ve), "f64"))) {
                sym("f64")
            } else {
                None
            }
        } else {
            let opstr = xa_air_inst_op(ins).to_string();
            let args = xa_air_inst_args(ins);
            if (!(al_truthy(&(xa_air_sroa_bx_def_f64_p(ins, opstr, args, nth(3, ctx)))))) {
                None
            } else if ((opstr == "h.f64.box") ||
                ((opstr == "call.rt") && al_truthy(&(xa_air_sroa_bx_raw_def_p(opstr, args, true))))) {
                xa_air_ipa_fresh_cls(op, ctx)
            } else if (opstr == "h.const") {
                if al_eq(xa_air_ipa_fresh_cls(op, ctx), sym("fresh")) {
                    sym("const")
                } else {
                    sym("f64")
                }
            } else {
                sym("f64")
            }
        }
    }
}

/// True when an operand of box class `c` may travel as a raw `f64` lane in an aggregate record: only a fresh private
/// box (`'fresh`) may be unboxed and re-boxed without breaking `eq` identity against interned `.rodata` `f64` datums.
pub fn xa_air_ipa_unboxable_p(c: Val) -> Val {
    al_eq(c, sym("fresh"))
}

/// Constant immediate a field operand stands for (a fixnum, symbol, nil or t immediate, or the `h.const` of one), or nil.
pub fn xa_air_ipa_const_imm(op: Val, ctx: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    if (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t"))) {
        op
    } else if al_eq(tag, sym("imm-i")) {
        if xa_air_sroa_imm_int(op).is_none() {
            None
        } else {
            op
        }
    } else if al_eq(tag, sym("var")) {
        let ins = xa_air_ipa_def_inst(xa_air_v_op_arg1(op), nth(0, ctx), nth(1, ctx));
        if ((!ins.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "h.const") &&
            pairp(xa_air_inst_args(ins)) &&
            (!(al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("var"))))) {
            xa_air_ipa_const_imm(head(xa_air_inst_args(ins)), ctx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Record a site returns in its single slot: `(kind fops fty rinfo nil dels)` for an `h.cons` (`pair`), an
/// `h.vec.new` of 1..8 elements (`vec`) or a raw struct (`raw`), defined in the site block `b` and used only by the
/// site; `dels` holds the indices of its construction. Nil otherwise.
pub fn xa_air_ipa_site_rec(op: Val, b: i64, fn_: Val, use_cnt: Val) -> Val {
    let nm = (if al_eq(xa_air_v_op_tag(op), sym("var")) { xa_air_v_op_arg1(op) } else { None });
    let ve = (if nm.is_none() { None } else { xa_air_fn_valtbl(fn_).get(nm) });
    if (ve.is_none() ||
        (!(nth(3, ve) == b)) ||
        (!(numberp(nth(4, ve)))) ||
        (nth(4, ve) < 0) ||
        (!(xa_air_ipa_get_cnt(use_cnt, nm) == 1))) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(fn_), b));
        let didx = nth(4, ve);
        let ins = al_vec_ref(insts, didx);
        let opstr = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let na = xa_list_len(args);
        if ((opstr == "h.cons") && (na == 2)) {
            vec![sym("pair"), args, None, None, None, map_put(HashMap::new(), didx, true)]
        } else if ((opstr == "h.vec.new") && (na >= 1) && (na <= 8)) {
            vec![sym("vec"), args, None, None, None, map_put(HashMap::new(), didx, true)]
        } else if (opstr == "l.tag") {
            xa_air_ipa_match_raw_ret(insts, didx, ins, fn_, use_cnt)
        } else {
            None
        }
    }
}

/// Site records of every site of `sites` (in order), or nil when one site returns no fresh record of the first one's
/// kind, arity and raw layout.
pub fn xa_air_ipa_site_recs(sites: Val, fn_: Val, use_cnt: Val, r0: Val, acc: Val) -> Val {
    if sites.is_none() {
        reverse(acc)
    } else {
        let s = head(sites);
        let ops = nth(1, s);
        let r = if (pairp(ops) && tail(ops).is_none()) {
            xa_air_ipa_site_rec(head(ops), nth(0, s), fn_, use_cnt)
        } else {
            None
        };
        if (r.is_none() ||
            ((!r0.is_none()) &&
                (!(al_eq(nth(0, r), nth(0, r0)) &&
                    (xa_list_len(nth(1, r)) == xa_list_len(nth(1, r0))) &&
                    (nth(2, r) == nth(2, r0)) &&
                    (nth(3, r) == nth(3, r0)))))) {
            None
        } else {
            xa_air_ipa_site_recs(tail(sites), fn_, use_cnt, (if r0.is_none() { r } else { r0 }), cons(r, acc))
        }
    }
}

/// Field operands `k` of every site record of `recs`.
pub fn xa_air_ipa_field_ops(recs: Val, k: i64, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        xa_air_ipa_field_ops(tail(recs), k, cons(nth(k, nth(1, head(recs))), acc))
    }
}

/// True when every element of `xs` is non-nil and `equal` to `x0`.
pub fn xa_air_ipa_all_same_p(xs: Val, x0: Val) -> Val {
    if xs.is_none() {
        true
    } else if (head(xs).is_none() || (!(head(xs) == x0))) {
        None
    } else {
        xa_air_ipa_all_same_p(tail(xs), x0)
    }
}

/// True when no element of `xs` is nil.
pub fn xa_air_ipa_all_some_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if head(xs).is_none() {
        None
    } else {
        xa_air_ipa_all_some_p(tail(xs))
    }
}

/// Mapping over `ops`: the constant immediate of each operand (`xa-air-ipa-const-imm`).
pub fn xa_air_ipa_map_const(ops: Val, ctx: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_ipa_map_const(tail(ops), ctx, cons(xa_air_ipa_const_imm(head(ops), ctx), acc))
    }
}

/// Mapping over `ops`: `t` for each operand that may travel as a raw `f64` lane (`xa-air-ipa-unboxable-p`), else nil.
pub fn xa_air_ipa_map_f64(ops: Val, ctx: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_ipa_map_f64(tail(ops), ctx, cons(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(head(ops), ctx)), acc))
    }
}

/// Tags (`tags`, one per site) whose sites hold an unboxable `f64` (`fs`) when the tags decide the class consistently:
/// returns `(ftags . ok)`.
pub fn xa_air_ipa_mix_tags(tags: Val, fs: Val, ftags: Val, vtags: Val) -> Val {
    if tags.is_none() {
        cons(ftags, true)
    } else if (!head(fs).is_none()) {
        if al_truthy(&(xa_air_v_in_list_p(head(tags), vtags))) {
            cons(None, None)
        } else {
            xa_air_ipa_mix_tags(tail(tags), tail(fs), if al_truthy(&(xa_air_v_in_list_p(head(tags), ftags))) {
                ftags
            } else {
                cons(head(tags), ftags)
            }, vtags)
        }
    } else {
        if al_truthy(&(xa_air_v_in_list_p(head(tags), ftags))) {
            cons(None, None)
        } else {
            xa_air_ipa_mix_tags(tail(tags), tail(fs), ftags, if al_truthy(&(xa_air_v_in_list_p(head(tags), vtags))) {
                vtags
            } else {
                cons(head(tags), vtags)
            })
        }
    }
}

/// Class of field `k` of record kind `kind` over the site operands `ops` (`tags` = the per-site constant tags of field
/// 0, or nil when one is not constant).
pub fn xa_air_ipa_field_cls(kind: Val, k: i64, fty: Val, ops: Val, tags: Val, ctx: Val) -> Val {
    if al_eq(kind, sym("raw")) {
        if (fty == "i64") {
            vec![sym("i64")]
        } else {
            vec![sym("rf64")]
        }
    } else {
        let cs = xa_air_ipa_map_const(ops, ctx, None);
        let fs = xa_air_ipa_map_f64(ops, ctx, None);
        if al_truthy(&(xa_air_ipa_all_same_p(cs, head(cs)))) {
            vec![sym("const"), head(cs)]
        } else if al_truthy(&(xa_air_ipa_all_some_p(fs))) {
            vec![sym("f64")]
        } else if (al_eq(kind, sym("vec")) &&
            (k > 0) &&
            al_truthy(&(xa_air_ipa_all_some_p(tags))) &&
            (!(al_truthy(&(xa_air_ipa_all_same_p(tags, head(tags))))))) {
            let mt = xa_air_ipa_mix_tags(tags, fs, None, None);
            if (al_truthy(&(tail(mt))) && pairp(head(mt))) {
                vec![sym("mix"), head(mt)]
            } else {
                vec![sym("val")]
            }
        } else {
            vec![sym("val")]
        }
    }
}

/// Classes of fields `k..nf-1` of the site records `recs`.
pub fn xa_air_ipa_fields_cls(recs: Val, kind: Val, k: i64, nf: i64, fty: Val, tags: Val, ctx: Val, acc: Val) -> Val {
    if (k >= nf) {
        reverse(acc)
    } else {
        xa_air_ipa_fields_cls(recs, kind, al_wrap((k + 1)), nf, fty, tags, ctx, cons(xa_air_ipa_field_cls(kind, k, fty, xa_air_ipa_field_ops(recs, k, None), tags, ctx), acc))
    }
}

/// Distinct elements of `xs` in first-seen order.
pub fn xa_air_ipa_distinct(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_v_in_list_p(head(xs), acc))) {
        xa_air_ipa_distinct(tail(xs), acc)
    } else {
        xa_air_ipa_distinct(tail(xs), cons(head(xs), acc))
    }
}

/// True when some field class of `fcls` is `mix`.
pub fn xa_air_ipa_has_mix_p(fcls: Val) -> Val {
    if fcls.is_none() {
        None
    } else if al_eq(head(head(fcls)), sym("mix")) {
        true
    } else {
        xa_air_ipa_has_mix_p(tail(fcls))
    }
}

/// Return lane types of a spec: one per `val` / `f64` / `i64` / `rf64` lane, two for `mix`, none for `const`.
pub fn xa_air_ipa_spec_rets(sp: Val) -> Val {
    if al_eq(head(sp), sym("mv")) {
        xa_air_ipa_mv_rets(nth(1, sp), None)
    } else {
        xa_air_ipa_agg_rets(nth(3, sp), None)
    }
}

/// Lane types of `mv` slot classes.
pub fn xa_air_ipa_mv_rets(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        xa_air_ipa_mv_rets(tail(cls), cons((if al_eq(head(cls), sym("f64")) { "f64" } else { "val" }), acc))
    }
}

/// Lane types of aggregate field classes.
pub fn xa_air_ipa_agg_rets(fcls: Val, acc: Val) -> Val {
    if fcls.is_none() {
        reverse(acc)
    } else {
        let c = head(head(fcls));
        xa_air_ipa_agg_rets(tail(fcls), (if al_eq(c, sym("const")) { acc } else { (if al_eq(c, sym("mix")) { cons("f64", cons("val", acc)) } else { (if (al_eq(c, sym("f64")) || al_eq(c, sym("rf64"))) { cons("f64", acc) } else { (if al_eq(c, sym("i64")) { cons("i64", acc) } else { cons("val", acc) }) }) }) }))
    }
}

/// Number of lanes of type `f64` (`fp` true) or of any other type among `rets`.
pub fn xa_air_ipa_count_lanes(rets: Val, fp: Val, n: i64) -> Val {
    if rets.is_none() {
        n
    } else {
        xa_air_ipa_count_lanes(tail(rets), fp, (if al_eq((head(rets) == "f64"), fp) { al_wrap((n + 1)) } else { n }))
    }
}

/// True when the lanes of spec `sp` fit every target's return registers (1..4 GPR-class and 0..4 `f64` lanes; the
/// x86-64, AArch64 and wasm32 conventions all return up to 4 of each without spilling).
pub fn xa_air_ipa_lanes_ok_p(sp: Val) -> Val {
    let rets = xa_air_ipa_spec_rets(sp);
    (
        pairp(rets) &&
        ((xa_air_ipa_count_lanes(rets, None, 0) <= 4) && (xa_air_ipa_count_lanes(rets, true, 0) <= 4))
    )
}

/// Per-site tags `cs` when every one is a fixnum immediate (an ADT constructor tag, compared by value), else nil, so a
/// `mix` field never has to tell two spellings of one symbol apart.
pub fn xa_air_ipa_fix_tags(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else if (!(al_eq(xa_air_v_op_tag(head(cs)), sym("imm-i")))) {
        None
    } else {
        xa_air_ipa_fix_tags(tail(cs), cons(head(cs), acc))
    }
}

/// Aggregate spec of the site records `recs`, or nil (more than 4 tags, or no lane to return).
pub fn xa_air_ipa_agg_spec(recs: Val, ctx: Val) -> Val {
    let r0 = head(recs);
    let kind = nth(0, r0);
    let nf = xa_list_len(nth(1, r0));
    let tags = if al_eq(kind, sym("vec")) {
        xa_air_ipa_fix_tags(xa_air_ipa_map_const(xa_air_ipa_field_ops(recs, 0, None), ctx, None), None)
    } else {
        None
    };
    let fcls = xa_air_ipa_fields_cls(recs, kind, 0, nf, nth(2, r0), tags, ctx, None);
    let dtags = (if al_truthy(&(xa_air_ipa_has_mix_p(fcls))) { xa_air_ipa_distinct(tags, None) } else { None });
    let sp = vec![sym("agg"), kind, nf, fcls, nth(3, r0), dtags];
    if ((xa_list_len(dtags) > 4) || (!al_truthy(&(xa_air_ipa_lanes_ok_p(sp))))) {
        None
    } else {
        sp
    }
}

/// Slot classes of an `mv` spec over `sites` from slot `j`: 'f64 when every site's operand is a fresh box.
pub fn xa_air_ipa_mv_cls(sites: Val, j: i64, n: i64, ctx: Val, acc: Val) -> Val {
    if (j >= n) {
        reverse(acc)
    } else {
        xa_air_ipa_mv_cls(sites, al_wrap((j + 1)), n, ctx, cons(
            (if al_truthy(&(xa_air_ipa_sites_fresh_p(sites, j, ctx))) { sym("f64") } else { sym("val") }),
            acc
        ))
    }
}

/// True when slot `j` of every site of `sites` is a fresh `f64` box.
pub fn xa_air_ipa_sites_fresh_p(sites: Val, j: i64, ctx: Val) -> Val {
    if sites.is_none() {
        true
    } else if (!(al_eq(xa_air_ipa_f64_class(nth(j, nth(1, head(sites))), ctx), sym("fresh")))) {
        None
    } else {
        xa_air_ipa_sites_fresh_p(tail(sites), j, ctx)
    }
}

/// True when every site of `sites` supplies exactly `n` operands.
pub fn xa_air_ipa_sites_arity_p(sites: Val, n: i64) -> Val {
    if sites.is_none() {
        true
    } else if (!(xa_list_len(nth(1, head(sites))) == n)) {
        None
    } else {
        xa_air_ipa_sites_arity_p(tail(sites), n)
    }
}

/// Spec of the local return sites `sites` of a function with `n` slots: an aggregate spec when `n` = 1 and every site
/// returns a fresh record, else an `mv` spec when some slot unboxes; nil otherwise.
pub fn xa_air_ipa_sites_spec(sites: Val, n: i64, fn_: Val, use_cnt: Val, ctx: Val) -> Val {
    if (!(al_truthy(&(xa_air_ipa_sites_arity_p(sites, n))))) {
        None
    } else {
        let recs = (if (n == 1) { xa_air_ipa_site_recs(sites, fn_, use_cnt, None, None) } else { None });
        if pairp(recs) {
            xa_air_ipa_agg_spec(recs, ctx)
        } else {
            let cls = xa_air_ipa_mv_cls(sites, 0, n, ctx, None);
            let sp = vec![sym("mv"), cls];
            if (al_truthy(&(xa_air_v_in_list_p(sym("f64"), cls))) && al_truthy(&(xa_air_ipa_lanes_ok_p(sp)))) {
                sp
            } else {
                None
            }
        }
    }
}

/// Local return analysis of `fn`: `(sites fwds joins spec ctx use-cnt)` (`spec` from the local sites alone, nil when they
/// do not agree on one), or nil when `fn` returns a non-`val` slot, holds a handler, exceeds 600 instructions or ends a
/// path in an unsupported terminator.
pub fn xa_air_ipa_ret_local(fn_: Val, dk: Val) -> Val {
    let rets = xa_air_fn_rets(fn_);
    if (rets.is_none() ||
        (!al_truthy(&(xa_air_ipa_all_val_p(rets)))) ||
        (xa_list_len(rets) > 4) ||
        (!(al_truthy(&(xa_air_ipa_callee_ok_p(fn_, 600)))))) {
        None
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let n = xa_list_len(rets);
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
                dk,
                use_cnt
            ];
            let sp = if (nth(0, sf)).is_none() {
                None
            } else {
                xa_air_ipa_sites_spec(nth(0, sf), n, fn_, use_cnt, ctx)
            };
            vec![nth(0, sf), nth(1, sf), joins, sp, ctx, use_cnt]
        }
    }
}

/// True when every type of `tys` is `val`.
pub fn xa_air_ipa_all_val_p(tys: Val) -> Val {
    if tys.is_none() {
        true
    } else if (!(head(tys).to_string() == "val")) {
        None
    } else {
        xa_air_ipa_all_val_p(tail(tys))
    }
}

/// Spec of a function from its local analysis `lc` and the specs `specs` known so far: 'pending while a forwarding
/// target is unresolved, 'none when no spec exists, else the spec its own sites and every target agree on.
pub fn xa_air_ipa_fn_spec(nm: Val, lc: Val, specs: Val, fm: Val, lcs: Val) -> Val {
    let fw = xa_air_ipa_fwd_spec(nth(1, lc), nm, specs, fm, lcs, None);
    let own = nth(3, lc);
    if al_eq(fw, sym("none")) {
        sym("none")
    } else if al_eq(fw, sym("pending")) {
        sym("pending")
    } else if fw.is_none() {
        if own.is_none() {
            sym("none")
        } else {
            own
        }
    } else if (nth(0, lc)).is_none() {
        fw
    } else if (own == fw) {
        fw
    } else {
        sym("none")
    }
}

/// Common spec of the forwarding sites `fwds` of function `nm` (self-forwards skipped): nil without other targets,
/// 'pending while one is unknown, 'none when one disagrees or is ineligible, else the spec.
pub fn xa_air_ipa_fwd_spec(fwds: Val, nm: Val, specs: Val, fm: Val, lcs: Val, acc: Val) -> Val {
    if fwds.is_none() {
        acc
    } else {
        let g = nth(1, head(fwds));
        let gs = specs.get(g);
        let gfn = fm.get(g);
        if (g == nm) {
            xa_air_ipa_fwd_spec(tail(fwds), nm, specs, fm, lcs, acc)
        } else if (gfn.is_none() ||
            lcs.get(g).is_none() ||
            al_eq(gs, sym("none")) ||
            (!(xa_air_fn_rets(gfn) == xa_air_fn_rets(fm.get(nm)))) ||
            (!(al_truthy(&(xa_air_opt_h_inline_args_match_p(
                nth(2, head(fwds)),
                xa_air_fn_params(gfn),
                xa_air_fn_valtbl(fm.get(nm))
            )))))) {
            sym("none")
        } else if (gs.is_none() || al_eq(gs, sym("pending"))) {
            sym("pending")
        } else if ((!acc.is_none()) && (!(acc == gs))) {
            sym("none")
        } else {
            xa_air_ipa_fwd_spec(tail(fwds), nm, specs, fm, lcs, gs)
        }
    }
}

/// Direct callees named by `call` instructions of the `loop-opt` functions of `fs` (the only sites Pass B rewrites).
pub fn xa_air_ipa_called_names(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let fn_ = head(fs);
        xa_air_ipa_called_names(tail(fs), if al_truthy(&(xa_air_ipa_loop_opt_p(fn_))) {
            xa_air_ipa_called_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), acc)
        } else {
            acc
        })
    }
}

/// Adds the direct `call` callees of `blocks` from `b` to the set `acc`.
pub fn xa_air_ipa_called_blks(blocks: Val, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_ipa_called_blks(blocks, al_wrap((b + 1)), nb, xa_air_ipa_called_insts(insts, 0, insts.len(), acc))
    }
}

/// Adds the direct `call` callees of `insts` from `i` to the set `acc`.
pub fn xa_air_ipa_called_insts(insts: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        xa_air_ipa_called_insts(insts, al_wrap((i + 1)), n, if ((xa_air_inst_op(ins).to_string() == "call") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            map_put(acc, xa_air_v_op_arg1(head(args)).to_string(), true)
        } else {
            acc
        })
    }
}

/// Local analyses of the functions named in `work` and, transitively, of their forwarding targets: name -> analysis
/// (absent when ineligible). `seen` bounds the walk.
pub fn xa_air_ipa_ret_locals(work: Val, fm: Val, dk: Val, seen: Val, acc: Val) -> Val {
    if work.is_none() {
        acc
    } else if seen.contains_key(head(work)) {
        xa_air_ipa_ret_locals(tail(work), fm, dk, seen, acc)
    } else {
        let nm = head(work);
        let fn_ = fm.get(nm);
        let lc = (if fn_.is_none() { None } else { xa_air_ipa_ret_local(fn_, dk) });
        xa_air_ipa_ret_locals((if lc.is_none() { tail(work) } else { xa_air_ipa_fwd_names(nth(1, lc), tail(work)) }), fm, dk, map_put(seen, nm, true), (if lc.is_none() { acc } else { map_put(acc, nm, lc) }))
    }
}

/// Pushes the forwarding target names of `fwds` onto `work`.
pub fn xa_air_ipa_fwd_names(fwds: Val, work: Val) -> Val {
    if fwds.is_none() {
        work
    } else {
        xa_air_ipa_fwd_names(tail(fwds), cons(nth(1, head(fwds)), work))
    }
}

/// One resolution round over `ks`: records every spec or 'none that can now be decided. Returns `(specs . changed)`.
pub fn xa_air_ipa_spec_round(ks: Val, lcs: Val, specs: Val, fm: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(specs, chg)
    } else {
        let nm = head(ks);
        let cur = specs.get(nm);
        if ((!cur.is_none()) && (!(al_eq(cur, sym("pending"))))) {
            xa_air_ipa_spec_round(tail(ks), lcs, specs, fm, chg)
        } else {
            let sp = xa_air_ipa_fn_spec(nm, lcs.get(nm), specs, fm, lcs);
            xa_air_ipa_spec_round(tail(ks), lcs, map_put(specs, nm, sp), fm, (if al_truthy(&(chg)) { chg } else { (!(sp == cur)) }))
        }
    }
}

/// Specs of every analyzed function: rounds until stable (bounded by `fuel`); a still-pending forwarder gets 'none.
pub fn xa_air_ipa_spec_fix(ks: Val, lcs: Val, specs: Val, fm: Val, fuel: i64) -> Val {
    let r = xa_air_ipa_spec_round(ks, lcs, specs, fm, None);
    if (al_truthy(&(tail(r))) && (fuel > 0)) {
        xa_air_ipa_spec_fix(ks, lcs, head(r), fm, al_wrap((fuel - 1)))
    } else {
        xa_air_ipa_spec_settle(ks, head(r))
    }
}

/// Replaces every 'pending spec of `ks` by 'none.
pub fn xa_air_ipa_spec_settle(ks: Val, specs: Val) -> Val {
    if ks.is_none() {
        specs
    } else if al_eq(specs.get(head(ks)), sym("pending")) {
        xa_air_ipa_spec_settle(tail(ks), map_put(specs, head(ks), sym("none")))
    } else {
        xa_air_ipa_spec_settle(tail(ks), specs)
    }
}

/// Fresh SSA name `base` + n in neither `vt` nor `taken`; returns `(name . taken2)`.
pub fn xa_air_ipa_fresh(base: Val, vt: Val, taken: Val) -> Val {
    let nm = xa_air_opt_licm_fresh(base, "", 0, vt, taken);
    cons(nm, map_put(taken, nm, true))
}

/// Unboxes operand `op` into a fresh `f64` lane. Returns `(lane-op insts-rev taken)`.
pub fn xa_air_ipa_unbox_lane(op: Val, src: Val, vt: Val, taken: Val, acc: Val) -> Val {
    let fr = xa_air_ipa_fresh("ipa_u", vt, taken);
    vec![
        vec![sym("var"), head(fr)],
        cons(xa_air_mk_inst(vec![vec![head(fr), "f64"]], "h.f64.unbox", vec![op], None, src, None), acc),
        tail(fr)
    ]
}

/// Materializes a raw `0.0` lane (the unused `f64` lane of a `mix` field holding a `val`). Returns `(lane-op insts-rev
/// taken)`.
pub fn xa_air_ipa_zero_lane(src: Val, vt: Val, taken: Val, acc: Val) -> Val {
    let fr = xa_air_ipa_fresh("ipa_z", vt, taken);
    vec![
        vec![sym("var"), head(fr)],
        cons(
            xa_air_mk_inst(
                vec![vec![head(fr), "f64"]],
                "l.bitcast",
                vec![vec![sym("imm-type"), "f64"], vec![sym("imm-i"), 0]],
                None,
                src,
                None
            ),
            acc
        ),
        tail(fr)
    ]
}

/// Lanes of an `mv` site: slot operands `ops` under classes `cls`. Returns `(lanes-rev insts-rev taken)`.
pub fn xa_air_ipa_mv_lanes(cls: Val, ops: Val, src: Val, vt: Val, taken: Val, lanes: Val, acc: Val) -> Val {
    if cls.is_none() {
        vec![lanes, acc, taken]
    } else if al_eq(head(cls), sym("f64")) {
        let u = xa_air_ipa_unbox_lane(head(ops), src, vt, taken, acc);
        xa_air_ipa_mv_lanes(tail(cls), tail(ops), src, vt, nth(2, u), cons(nth(0, u), lanes), nth(1, u))
    } else {
        xa_air_ipa_mv_lanes(tail(cls), tail(ops), src, vt, taken, cons(head(ops), lanes), acc)
    }
}

/// Lanes of an aggregate site: the field operands `fops` under the field classes `fcls` (`ctx` decides each `mix`
/// operand's lane). Returns `(lanes-rev insts-rev taken)`.
pub fn xa_air_ipa_agg_lanes(fcls: Val, fops: Val, ctx: Val, src: Val, vt: Val, taken: Val, lanes: Val, acc: Val) -> Val {
    if fcls.is_none() {
        vec![lanes, acc, taken]
    } else {
        let c = head(head(fcls));
        let o = head(fops);
        if al_eq(c, sym("const")) {
            xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, taken, lanes, acc)
        } else if al_eq(c, sym("f64")) {
            let u = xa_air_ipa_unbox_lane(o, src, vt, taken, acc);
            xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, nth(2, u), cons(nth(0, u), lanes), nth(1, u))
        } else if al_eq(c, sym("mix")) {
            if (!(al_truthy(&(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(o, ctx)))))) {
                let z = xa_air_ipa_zero_lane(src, vt, taken, acc);
                xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, nth(2, z), cons(nth(0, z), cons(o, lanes)), nth(1, z))
            } else {
                let u = xa_air_ipa_unbox_lane(o, src, vt, taken, acc);
                xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, nth(2, u), cons(nth(0, u), cons(vec![sym("imm-nil")], lanes)), nth(1, u))
            }
        } else {
            xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, taken, cons(o, lanes), acc)
        }
    }
}

/// Rewrites site block `blk` (index `b`, slot operands `ops`) of the clone: the record construction is dropped and its
/// terminator returns or forwards the lanes of spec `sp`. Returns `(block . taken)`.
pub fn xa_air_ipa_clone_site(blk: Val, b: i64, ops: Val, sp: Val, lc: Val, fn_: Val, taken: Val) -> Val {
    let vt = xa_air_fn_valtbl(fn_);
    let term = xa_air_blk_term(blk);
    let src = xa_air_term_src(term);
    let agg_p = al_eq(head(sp), sym("agg"));
    let rec = (if al_truthy(&(agg_p)) { xa_air_ipa_site_rec(head(ops), b, fn_, nth(5, lc)) } else { None });
    let lr = if al_truthy(&(agg_p)) {
        xa_air_ipa_agg_lanes(nth(3, sp), nth(1, rec), nth(4, lc), src, vt, taken, None, None)
    } else {
        xa_air_ipa_mv_lanes(nth(1, sp), ops, src, vt, taken, None, None)
    };
    let insts = xa_air_blk_insts(blk);
    let kept = if al_truthy(&(agg_p)) {
        xa_air_ipa_drop_inst_idxs(insts, 0, insts.len(), nth(5, rec), None)
    } else {
        insts
    };
    let ninsts = xa_air_list_to_vec(
        xa_append_fast(
            xa_air_opt_licm_vec_to_list(kept, al_wrap((kept.len() - 1)), None),
            reverse(nth(1, lr))
        )
    );
    let lanes = reverse(nth(0, lr));
    let targs = xa_air_term_args(term);
    let nterm = if (xa_air_term_op(term).to_string() == "ret") {
        xa_air_mk_term("ret", lanes, src, None)
    } else {
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), xa_air_v_op_arg1(head(targs)), lanes]], src, None)
    };
    cons(
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ninsts,
            nterm,
            xa_air_blk_attrs(blk)
        ),
        nth(2, lr)
    )
}

/// Fresh return-join parameters for the lane types `tys`. Returns `(params vars taken)`.
pub fn xa_air_ipa_join_params(tys: Val, vt: Val, taken: Val, ps: Val, vs: Val) -> Val {
    if tys.is_none() {
        vec![reverse(ps), reverse(vs), taken]
    } else {
        let fr = xa_air_ipa_fresh("ipa_j", vt, taken);
        xa_air_ipa_join_params(tail(tys), vt, tail(fr), cons(vec![head(fr), head(tys)], ps), cons(vec![sym("var"), head(fr)], vs))
    }
}

/// Rewrites return join `blk` (role `role`) of the clone to carry the lanes `tys`. Returns `(block . taken)`.
pub fn xa_air_ipa_clone_join(blk: Val, role: Val, tys: Val, vt: Val, taken: Val) -> Val {
    let jp = xa_air_ipa_join_params(tys, vt, taken, None, None);
    let src = xa_air_term_src(xa_air_blk_term(blk));
    let nterm = if al_eq(role, true) {
        xa_air_mk_term("ret", nth(1, jp), src, None)
    } else {
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), role, nth(1, jp)]], src, None)
    };
    cons(
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            nth(0, jp),
            xa_air_blk_insts(blk),
            nterm,
            xa_air_blk_attrs(blk)
        ),
        nth(2, jp)
    )
}

/// Map of the blocks of `xs` (`(b ...)` records) by block index.
pub fn xa_air_ipa_by_blk(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_ipa_by_blk(tail(xs), map_put(acc, nth(0, head(xs)), head(xs)))
    }
}

/// Rewrites every block of `fn` from `b` for its clone: sites (`sm`), return joins (`joins`) and forwarding tail calls
/// (`fwm`, retargeted through `names`). Returns the block list (reversed in `acc`).
pub fn xa_air_ipa_clone_blks(blocks: Val, b: i64, nb: i64, fn_: Val, sp: Val, lc: Val, sm: Val, fwm: Val, names: Val, tys: Val, taken: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let site = sm.get(b);
        let fwd = fwm.get(b);
        let role = (nth(2, lc)).get(xa_air_blk_name(blk));
        let r = (if (!site.is_none()) { xa_air_ipa_clone_site(blk, b, nth(1, site), sp, lc, fn_, taken) } else { (if (!role.is_none()) { xa_air_ipa_clone_join(blk, role, tys, xa_air_fn_valtbl(fn_), taken) } else { (if (!fwd.is_none()) { {
            let t0 = xa_air_blk_term(blk);
            cons(
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_mk_term(
                        "tailcall",
                        cons(vec![sym("imm-sym"), names.get(nth(1, fwd))], nth(2, fwd)),
                        xa_air_term_src(t0),
                        None
                    ),
                    xa_air_blk_attrs(blk)
                ),
                taken
            )
        } } else { cons(blk, taken) }) }) });
        xa_air_ipa_clone_blks(blocks, al_wrap((b + 1)), nb, fn_, sp, lc, sm, fwm, names, tys, tail(r), cons(head(r), acc))
    }
}

/// Clones `fn` (local analysis `lc`, spec `sp`) into `new-name` returning the lanes of `sp`; forwarding tail calls
/// target the clones named in `names` (original name -> clone name).
pub fn xa_air_ipa_ret_clone(fn_: Val, new_name: Val, sp: Val, lc: Val, names: Val, caller_attrs: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let tys = xa_air_ipa_spec_rets(sp);
    let nblks = xa_air_ipa_clone_blks(blocks, 0, blocks.len(), fn_, sp, lc, xa_air_ipa_by_blk(nth(0, lc), HashMap::new()), xa_air_ipa_by_blk(nth(1, lc), HashMap::new()), names, tys, HashMap::new(), None);
    let nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(fn_), caller_attrs, xa_air_ipa_origin_name(fn_));
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            new_name,
            xa_air_fn_params(fn_),
            tys,
            if al_truthy(&(xa_air_ipa_spec_unbox_p(sp))) {
                (xa_air_fn_effects(fn_) | xa_air_eff_bit("trap"))
            } else {
                xa_air_fn_effects(fn_)
            },
            xa_air_fn_caps(fn_),
            nblks,
            HashMap::new(),
            None,
            HashMap::new(),
            nattrs
        ),
        nblks
    )
}

/// True when a clone under spec `sp` unboxes a site value into an `f64` lane (`h.f64.unbox`, which carries the trap
/// effect): an `f64` slot of an `mv` spec, or an `f64` or `mix` field of an aggregate one.
pub fn xa_air_ipa_spec_unbox_p(sp: Val) -> Val {
    if al_eq(head(sp), sym("mv")) {
        (!((xa_air_ipa_memq_sym(sym("f64"), nth(1, sp))).is_none()))
    } else {
        xa_air_ipa_fcls_unbox_p(nth(3, sp))
    }
}

/// True when a field class of `fcls` is `f64` or `mix`.
pub fn xa_air_ipa_fcls_unbox_p(fcls: Val) -> Val {
    if fcls.is_none() {
        None
    } else if (al_eq(head(head(fcls)), sym("f64")) || al_eq(head(head(fcls)), sym("mix"))) {
        true
    } else {
        xa_air_ipa_fcls_unbox_p(tail(fcls))
    }
}

/// Tail of `xs` starting at the symbol `x`, or nil.
pub fn xa_air_ipa_memq_sym(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(head(xs), x) {
        xs
    } else {
        xa_air_ipa_memq_sym(x, tail(xs))
    }
}

/// Drops instruction indices in `dels` from `insts`.
pub fn xa_air_ipa_drop_inst_idxs(insts: Val, i: i64, n: i64, dels: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ipa_drop_inst_idxs(insts, al_wrap((i + 1)), n, dels, (if dels.contains_key(i) { acc } else { cons(al_vec_ref(insts, i), acc) }))
    }
}

/// Names of `fs` not yet cloned (`rc`) plus, transitively, their forwarding targets, in discovery order.
pub fn xa_air_ipa_clone_closure(work: Val, lcs: Val, rc: Val, seen: Val, acc: Val) -> Val {
    if work.is_none() {
        reverse(acc)
    } else if (seen.contains_key(head(work)) || rc.contains_key(head(work))) {
        xa_air_ipa_clone_closure(tail(work), lcs, rc, seen, acc)
    } else {
        let lc = lcs.get(head(work));
        xa_air_ipa_clone_closure(xa_air_ipa_fwd_names(nth(1, lc), tail(work)), lcs, rc, map_put(seen, head(work), true), cons(head(work), acc))
    }
}

/// Total instruction count of the functions named by `ns`.
pub fn xa_air_ipa_names_insts(ns: Val, fm: Val, acc: i64) -> Val {
    if ns.is_none() {
        acc
    } else {
        let blks = xa_air_fn_blocks(fm.get(head(ns)));
        xa_air_ipa_names_insts(tail(ns), fm, al_wrap((acc + xa_air_opt_h_inline_count_insts_blks(blks, 0, blks.len(), 0))))
    }
}

/// Allocates a fresh clone name for each of `ns`. Returns `(names . next-id)`.
pub fn xa_air_ipa_alloc_names(ns: Val, fm: Val, names: Val, id: i64) -> Val {
    if ns.is_none() {
        cons(names, id)
    } else {
        let fr = xa_air_ipa_fresh_name("ret", id, fm);
        xa_air_ipa_alloc_names(tail(ns), map_put(fm, head(fr), true), map_put(names, head(ns), head(fr)), tail(fr))
    }
}

/// Builds the clones of `ns` under `names`, adding them to `fm` and `new-fns`. Returns `(fm . new-fns)`.
pub fn xa_air_ipa_build_clones(ns: Val, st: Val, names: Val, caller_attrs: Val, fm: Val, new_fns: Val) -> Val {
    if ns.is_none() {
        cons(fm, new_fns)
    } else {
        let nm = head(ns);
        let cf = xa_air_ipa_ret_clone((nth(0, st)).get(nm), names.get(nm), (nth(1, st)).get(nm), (nth(7, st)).get(nm), names, caller_attrs);
        xa_air_ipa_build_clones(tail(ns), st, names, caller_attrs, map_put(fm, xa_air_fn_name(cf), cf), cons(cf, new_fns))
    }
}

/// Obtains or builds the unboxed clone of `hname` (and of the forwarding targets it reaches) in state
/// `st = (fm specs rcache nclones ninsts next-id new-fns lcs)`, within 64 clones and 24000 cloned instructions per module.
/// Returns `(clone-name . st2)` or nil.
pub fn xa_air_ipa_get_ret_spec(hname: Val, caller_attrs: Val, st: Val) -> Val {
    let hit = (nth(2, st)).get(hname);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let ns = xa_air_ipa_clone_closure(vec![hname], nth(7, st), nth(2, st), HashMap::new(), None);
        let ni = xa_air_ipa_names_insts(ns, nth(0, st), 0);
        if ((al_wrap((nth(3, st) + xa_list_len(ns))) > 64) || (al_wrap((nth(4, st) + ni)) > 24000)) {
            None
        } else {
            let an = xa_air_ipa_alloc_names(ns, nth(0, st), nth(2, st), nth(5, st));
            let bc = xa_air_ipa_build_clones(ns, st, head(an), caller_attrs, nth(0, st), nth(6, st));
            cons(
                head(an).get(hname),
                vec![
                    head(bc),
                    nth(1, st),
                    head(an),
                    al_wrap((nth(3, st) + xa_list_len(ns))),
                    al_wrap((nth(4, st) + ni)),
                    tail(an),
                    tail(bc),
                    nth(7, st)
                ]
            )
        }
    }
}

/// True when `nm` immediately escapes in `insts` (passed to any call or compared by `h.eq`).
pub fn xa_air_ipa_var_escapes_insts_p(insts: Val, i: i64, n: i64, vset: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if (((op == "call") ||
                (op == "call.u") ||
                (op == "call.rt") ||
                (op == "call.clo") ||
                (op == "h.mv.call") ||
                (op == "h.eq")) &&
            al_truthy(&(xa_air_ipa_ops_ref_p(xa_air_inst_args(ins), vset)))) {
            true
        } else {
            xa_air_ipa_var_escapes_insts_p(insts, al_wrap((i + 1)), n, vset)
        }
    }
}

/// True when `nm` immediately escapes in non-cold `blocks` (direct `ret`, `tailcall*`, call arg, or `h.eq`).
pub fn xa_air_ipa_var_escapes_p(blocks: Val, b: i64, nb: i64, vset: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold");
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        if ((!al_truthy(&(cold_p))) &&
            (al_truthy(&(xa_air_ipa_var_escapes_insts_p(insts, 0, insts.len(), vset))) ||
                (((top == "ret") || (top == "tailcall") || (top == "tailcall.u") || (top == "tailcall.clo")) &&
                    al_truthy(&(xa_air_ipa_ops_ref_p(xa_air_term_args(term), vset)))))) {
            true
        } else {
            xa_air_ipa_var_escapes_p(blocks, al_wrap((b + 1)), nb, vset)
        }
    }
}

/// Allocates fresh SSA destination specs `(name ty)` for each lane type in `ftys`.
pub fn xa_air_ipa_fresh_dsts(ftys: Val, used: Val, cnt: i64, dsts: Val, vars: Val) -> Val {
    if ftys.is_none() {
        vec![reverse(dsts), reverse(vars), used, cnt]
    } else {
        let fr = xa_air_opt_fresh_var("ipa_f", cnt, used);
        let nm = head(fr);
        let ncnt = tail(fr);
        xa_air_ipa_fresh_dsts(tail(ftys), map_put(used, nm, true), ncnt, cons(vec![nm, head(ftys)], dsts), cons(vec![sym("var"), nm], vars))
    }
}

/// Element of field class `c` rebuilt from `lanes`: a fresh `h.const` for `const`, a fresh box for `f64`, else the lane.
/// Returns `(elem lanes-rest insts-rev used cnt)`.
pub fn xa_air_ipa_recon_elem(c: Val, lanes: Val, src: Val, used: Val, cnt: i64, acc: Val) -> Val {
    let k = head(c);
    if al_eq(k, sym("const")) {
        let fr = xa_air_opt_fresh_var("ipa_s", cnt, used);
        vec![
            vec![sym("var"), head(fr)],
            lanes,
            cons(xa_air_mk_inst(vec![vec![head(fr), "val"]], "h.const", vec![nth(1, c)], None, src, None), acc),
            map_put(used, head(fr), true),
            tail(fr)
        ]
    } else if al_eq(k, sym("f64")) {
        let fr = xa_air_opt_fresh_var("ipa_b", cnt, used);
        vec![
            vec![sym("var"), head(fr)],
            tail(lanes),
            cons(
                xa_air_mk_inst(
                    vec![vec![head(fr), "val"]],
                    "h.f64.box",
                    vec![head(lanes)],
                    vec![vec!["kind", "f64"]],
                    src,
                    None
                ),
                acc
            ),
            map_put(used, head(fr), true),
            tail(fr)
        ]
    } else {
        vec![head(lanes), tail(lanes), acc, used, cnt]
    }
}

/// Elements of a record rebuilt from `lanes` under the field classes `fcls`; the constant `tag` of a dispatch arm (or
/// nil) decides each `mix` field. Returns `(elems insts-rev used cnt)`.
pub fn xa_air_ipa_recon_elems(fcls: Val, lanes: Val, tag: Val, src: Val, used: Val, cnt: i64, elems: Val, acc: Val) -> Val {
    if fcls.is_none() {
        vec![reverse(elems), acc, used, cnt]
    } else {
        let c = head(fcls);
        let mix_p = al_eq(head(c), sym("mix"));
        let r = (if (!al_truthy(&(mix_p))) { xa_air_ipa_recon_elem(c, lanes, src, used, cnt, acc) } else { (if al_truthy(&(xa_air_v_in_list_p(tag, nth(1, c)))) { xa_air_ipa_recon_elem(vec![sym("f64")], tail(lanes), src, used, cnt, acc) } else { vec![head(lanes), tail(tail(lanes)), acc, used, cnt] }) });
        xa_air_ipa_recon_elems(tail(fcls), nth(1, r), tag, src, nth(3, r), nth(4, r), cons(nth(0, r), elems), nth(2, r))
    }
}

/// Emits raw struct field stores of type `fty` at offsets `16 + 8k` onto reversed `acc`.
pub fn xa_air_ipa_emit_raw_stores(fvars: Val, pvar: Val, k: i64, fty: Val, src: Val, acc: Val) -> Val {
    if fvars.is_none() {
        acc
    } else {
        xa_air_ipa_emit_raw_stores(tail(fvars), pvar, al_wrap((k + 1)), fty, src, cons(
            xa_air_mk_inst(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), fty],
                    pvar,
                    vec![sym("imm-i"), al_wrap((16 + al_wrap((k * 8))))],
                    head(fvars)
                ],
                None,
                src,
                None
            ),
            acc
        ))
    }
}

/// Instructions (reversed onto `acc`) rebuilding record `r-dst` of aggregate spec `sp` from `elems`. Returns
/// `(insts-rev used cnt)`.
pub fn xa_air_ipa_recon_rec(sp: Val, r_dst: Val, elems: Val, src: Val, used: Val, cnt: i64, acc: Val) -> Val {
    let kind = nth(1, sp);
    if al_eq(kind, sym("pair")) {
        vec![cons(xa_air_mk_inst(vec![r_dst], "h.cons", elems, None, src, None), acc), used, cnt]
    } else if al_eq(kind, sym("vec")) {
        vec![cons(xa_air_mk_inst(vec![r_dst], "h.vec.new", elems, None, src, None), acc), used, cnt]
    } else {
        let ri = nth(4, sp);
        let f1 = xa_air_opt_fresh_var("ipa_s", cnt, used);
        let u1 = map_put(used, head(f1), true);
        let f2 = xa_air_opt_fresh_var("ipa_p", tail(f1), u1);
        let pvar = vec![sym("var"), head(f2)];
        let fty = (if al_eq(head(head(nth(3, sp))), sym("i64")) { "i64" } else { "f64" });
        let cins = xa_air_mk_inst(
            vec![vec![head(f1), "val"]],
            "h.const",
            vec![vec![sym("imm-sym"), nth(2, ri)]],
            None,
            src,
            None
        );
        let ains = xa_air_mk_inst(
            vec![vec![head(f2), "ptr"]],
            "l.alloc",
            vec![vec![sym("imm-i"), nth(0, ri)], vec![sym("imm-i"), nth(1, ri)]],
            None,
            src,
            None
        );
        let s0 = xa_air_mk_inst(
            None,
            "l.store",
            vec![vec![sym("imm-type"), "val"], pvar, vec![sym("imm-i"), 8], vec![sym("var"), head(f1)]],
            None,
            src,
            None
        );
        let acc1 = xa_air_ipa_emit_raw_stores(elems, pvar, 0, fty, src, cons(s0, cons(ains, cons(cins, acc))));
        vec![
            cons(xa_air_mk_inst(vec![r_dst], "l.tag", vec![pvar, vec![sym("imm-i"), 5]], None, src, None), acc1),
            map_put(u1, head(f2), true),
            tail(f2)
        ]
    }
}

/// Destinations of an `mv` call (the original `dsts`, with a fresh `f64` lane for each unboxed slot) and the re-boxing
/// of those slots. Returns `(dsts insts-rev used cnt)`.
pub fn xa_air_ipa_mv_dsts(cls: Val, dsts: Val, src: Val, used: Val, cnt: i64, nd: Val, acc: Val) -> Val {
    if cls.is_none() {
        vec![reverse(nd), acc, used, cnt]
    } else if al_eq(head(cls), sym("f64")) {
        let fr = xa_air_opt_fresh_var("ipa_f", cnt, used);
        xa_air_ipa_mv_dsts(tail(cls), tail(dsts), src, map_put(used, head(fr), true), tail(fr), cons(vec![head(fr), "f64"], nd), cons(
            xa_air_mk_inst(
                vec![vec![xa_air_v_dst_name(head(dsts)), "val"]],
                "h.f64.box",
                vec![vec![sym("var"), head(fr)]],
                vec![vec!["kind", "f64"]],
                src,
                None
            ),
            acc
        ))
    } else {
        xa_air_ipa_mv_dsts(tail(cls), tail(dsts), src, used, cnt, cons(head(dsts), nd), acc)
    }
}

/// Call-site entry of `ins` in caller `caller`: `(callee spec)` for a plain direct `call` of a callee with a spec other
/// than `caller` itself, whose capabilities, arguments and `val` results match, or nil.
pub fn xa_air_ipa_site_spec(ins: Val, caller: Val, vt: Val, ccaps: Val, st: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let hname = if ((xa_air_inst_op(ins).to_string() == "call") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
        xa_air_v_op_arg1(head(args)).to_string()
    } else {
        None
    };
    let sp = if (hname.is_none() || (hname == xa_air_fn_name(caller))) {
        None
    } else {
        (nth(1, st)).get(hname)
    };
    let hfn = if ((!pairp(sp)) || al_eq(sp, sym("none")) || al_eq(sp, sym("pending"))) {
        None
    } else {
        (nth(0, st)).get(hname)
    };
    if ((!hfn.is_none()) &&
        al_truthy(&(xa_air_ipa_call_ok_p(ins, vt))) &&
        al_truthy(&(xa_air_cap_allowed_p(
            {
                let c = xa_air_fn_caps(hfn);
                if numberp(c) {
                    c
                } else {
                    0
                }
            },
            ccaps
        ))) &&
        al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(hfn), vt))) &&
        al_truthy(&(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(hfn))))) {
        vec![hname, sp]
    } else {
        None
    }
}

/// Block under construction `(name params attrs insts-rev)` with `ins` appended.
pub fn xa_air_ipa_rc_push(cur: Val, ins: Val) -> Val {
    vec![nth(0, cur), nth(1, cur), nth(2, cur), cons(ins, nth(3, cur))]
}

/// Block under construction with the reversed instructions `insts-rev` appended.
pub fn xa_air_ipa_rc_push_all(cur: Val, insts_rev: Val) -> Val {
    vec![nth(0, cur), nth(1, cur), nth(2, cur), xa_append_fast(insts_rev, nth(3, cur))]
}

/// Finished block of `cur` ending in `term` (the rebuild renumbers ids).
pub fn xa_air_ipa_rc_close(cur: Val, term: Val) -> Val {
    xa_air_mk_blk(
        0,
        nth(0, cur),
        nth(1, cur),
        xa_air_list_to_vec(reverse(nth(3, cur))),
        term,
        nth(2, cur)
    )
}

/// Fresh block names for `k` blocks. Returns `(names used cnt)`.
pub fn xa_air_ipa_fresh_blks(k: i64, used: Val, cnt: i64, acc: Val) -> Val {
    if (k <= 0) {
        vec![reverse(acc), used, cnt]
    } else {
        let fr = xa_air_opt_fresh_var("ipa_rb", cnt, used);
        xa_air_ipa_fresh_blks(al_wrap((k - 1)), map_put(used, head(fr), true), tail(fr), cons(head(fr), acc))
    }
}

/// Dispatch arm rebuilding the `mix` record with constant `tag` from the call `lanes` (the tag lane first) and jumping
/// to `kname` with it. Returns `(block used cnt)`.
pub fn xa_air_ipa_rc_arm(sp: Val, tag: Val, lanes: Val, aname: Val, kname: Val, src: Val, attrs: Val, used: Val, cnt: i64) -> Val {
    let er = xa_air_ipa_recon_elems(cons(vec![sym("const"), tag], tail(nth(3, sp))), tail(lanes), tag, src, used, cnt, None, None);
    let fr = xa_air_opt_fresh_var("ipa_r", nth(3, er), nth(2, er));
    let rr = xa_air_ipa_recon_rec(sp, vec![head(fr), "val"], nth(0, er), src, map_put(nth(2, er), head(fr), true), tail(fr), nth(1, er));
    let term = xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), kname, vec![vec![sym("var"), head(fr)]]]],
        src,
        None
    );
    vec![xa_air_ipa_rc_close(vec![aname, None, attrs, nth(0, rr)], term), nth(1, rr), nth(2, rr)]
}

/// Test instructions (reversed onto `acc`) and branch of one dispatch step: `tag-lane == tag` goes to `then`.
/// Returns `(insts-rev term used cnt)`.
pub fn xa_air_ipa_rc_test(tag: Val, tag_lane: Val, then: Val, els: Val, src: Val, used: Val, cnt: i64, acc: Val) -> Val {
    let f1 = xa_air_opt_fresh_var("ipa_k", cnt, used);
    let u1 = map_put(used, head(f1), true);
    let f2 = xa_air_opt_fresh_var("ipa_q", tail(f1), u1);
    vec![
        cons(
            xa_air_mk_inst(
                vec![vec![head(f2), "b1"]],
                "h.eq",
                vec![tag_lane, vec![sym("var"), head(f1)]],
                None,
                src,
                None
            ),
            cons(xa_air_mk_inst(vec![vec![head(f1), "val"]], "h.const", vec![tag], None, src, None), acc)
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), head(f2)], vec![sym("blk-ref"), then, None], vec![sym("blk-ref"), els, None]],
            src,
            None
        ),
        map_put(u1, head(f2), true),
        tail(f2)
    ]
}

/// Emits the dispatch of the remaining tags `tags` (arm names `anames`, test block names `tnames`): `cur` is closed with
/// the test of the first tag, the later tests and every arm are added to `out`. Returns `(out used cnt)`.
pub fn xa_air_ipa_rc_chain(sp: Val, tags: Val, anames: Val, tnames: Val, lanes: Val, kname: Val, cur: Val, out: Val, src: Val, attrs: Val, used: Val, cnt: i64) -> Val {
    let ar = xa_air_ipa_rc_arm(sp, head(tags), lanes, head(anames), kname, src, attrs, used, cnt);
    if tail(tags).is_none() {
        vec![
            cons(
                nth(0, ar),
                cons(
                    xa_air_ipa_rc_close(cur, xa_air_mk_term("jump", vec![vec![sym("blk-ref"), head(anames), None]], src, None)),
                    out
                )
            ),
            nth(1, ar),
            nth(2, ar)
        ]
    } else {
        let els = (if tail(tail(tags)).is_none() { head(tail(anames)) } else { head(tnames) });
        let tr = xa_air_ipa_rc_test(head(tags), head(lanes), head(anames), els, src, nth(1, ar), nth(2, ar), nth(3, cur));
        let closed = xa_air_ipa_rc_close(vec![nth(0, cur), nth(1, cur), nth(2, cur), nth(0, tr)], nth(1, tr));
        let out1 = cons(nth(0, ar), cons(closed, out));
        if tail(tail(tags)).is_none() {
            let lr = xa_air_ipa_rc_arm(sp, head(tail(tags)), lanes, head(tail(anames)), kname, src, attrs, nth(2, tr), nth(3, tr));
            vec![cons(nth(0, lr), out1), nth(1, lr), nth(2, lr)]
        } else {
            xa_air_ipa_rc_chain(sp, tail(tags), tail(anames), tail(tnames), lanes, kname, vec![head(tnames), None, attrs, None], out1, src, attrs, nth(2, tr), nth(3, tr))
        }
    }
}

/// Rewrites call `ins` (callee `snm`, spec `sp`) onto block `cur`: an `mv` or plain aggregate site in place; a `mix`
/// site closes `cur` with its tag dispatch and continues in a fresh block taking the record. Returns
/// `(cur out used cnt)`.
pub fn xa_air_ipa_rc_site(ins: Val, snm: Val, sp: Val, cur: Val, out: Val, attrs: Val, used: Val, cnt: i64) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let src = xa_air_inst_src(ins);
    let tys = xa_air_ipa_spec_rets(sp);
    let cattrs = (if (xa_list_len(tys) >= 2) { vec![vec!["mv-exact", true]] } else { None });
    let cargs = cons(vec![sym("imm-sym"), snm], tail(xa_air_inst_args(ins)));
    if al_eq(head(sp), sym("mv")) {
        let md = xa_air_ipa_mv_dsts(nth(1, sp), dsts, src, used, cnt, None, None);
        let cins = xa_air_mk_inst(nth(0, md), "call", cargs, None, src, cattrs);
        vec![
            xa_air_ipa_rc_push_all(cur, xa_append_fast(nth(1, md), vec![cins])),
            out,
            nth(2, md),
            nth(3, md)
        ]
    } else {
        let fd = xa_air_ipa_fresh_dsts(tys, used, cnt, None, None);
        let cins = xa_air_mk_inst(nth(0, fd), "call", cargs, None, src, cattrs);
        let cur1 = xa_air_ipa_rc_push(cur, cins);
        if (nth(5, sp)).is_none() {
            let er = xa_air_ipa_recon_elems(nth(3, sp), nth(1, fd), None, src, nth(2, fd), nth(3, fd), None, None);
            let rr = xa_air_ipa_recon_rec(sp, head(dsts), nth(0, er), src, nth(2, er), nth(3, er), nth(1, er));
            vec![xa_air_ipa_rc_push_all(cur1, nth(0, rr)), out, nth(1, rr), nth(2, rr)]
        } else {
            let m = xa_list_len(nth(5, sp));
            let bn = xa_air_ipa_fresh_blks(al_wrap((al_wrap((m + al_wrap((m - 2)))) + 1)), nth(2, fd), nth(3, fd), None);
            let names = nth(0, bn);
            let kname = head(names);
            let anames = xa_air_ipa_take(tail(names), m, None);
            let tnames = xa_air_ipa_drop(tail(names), m);
            let cr = xa_air_ipa_rc_chain(sp, nth(5, sp), anames, tnames, nth(1, fd), kname, cur1, out, src, attrs, nth(1, bn), nth(2, bn));
            vec![
                vec![kname, vec![vec![xa_air_v_dst_name(head(dsts)), "val"]], attrs, None],
                nth(0, cr),
                nth(1, cr),
                nth(2, cr)
            ]
        }
    }
}

/// First `k` elements of `xs`.
pub fn xa_air_ipa_take(xs: Val, k: i64, acc: Val) -> Val {
    if ((k <= 0) || xs.is_none()) {
        reverse(acc)
    } else {
        xa_air_ipa_take(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// `xs` without its first `k` elements.
pub fn xa_air_ipa_drop(xs: Val, k: i64) -> Val {
    if ((k <= 0) || xs.is_none()) {
        xs
    } else {
        xa_air_ipa_drop(tail(xs), al_wrap((k - 1)))
    }
}

/// True when an aggregate call site with destination record `r` may be rewritten under spec `sp` in caller context `cx`:
/// the record must not escape, and a `mix` site needs a caller whose blocks may be split.
pub fn xa_air_ipa_agg_site_ok_p(sp: Val, r: Val, cx: Val) -> Val {
    if (!(al_truthy(&(xa_air_ipa_var_escapes_p(nth(2, cx), 0, nth(3, cx), map_put(HashMap::new(), r, true)))))) {
        (if (nth(5, sp)).is_none() { true } else { nth(5, cx) })
    } else {
        None
    }
}

/// Rewrites the call sites of `insts` from `i` in the non-cold caller block `blk` (`cx` = `(caller ccaps cblocks cnb vt
/// split-ok)`): `cur` is the block being built `(name params attrs insts-rev)` and `out` the finished blocks
/// (reversed). Returns `(out st used cnt chg)`.
pub fn xa_air_ipa_rc_insts(insts: Val, i: i64, n: i64, blk: Val, cx: Val, cur: Val, out: Val, st: Val, used: Val, cnt: i64, chg: Val) -> Val {
    if (i >= n) {
        vec![cons(xa_air_ipa_rc_close(cur, xa_air_blk_term(blk)), out), st, used, cnt, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let ss = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
            None
        } else {
            xa_air_ipa_site_spec(ins, nth(0, cx), nth(4, cx), nth(1, cx), st)
        };
        let sp = (if ss.is_none() { None } else { nth(1, ss) });
        let ok = if (!sp.is_none()) {
            if al_eq(head(sp), sym("mv")) {
                true
            } else {
                xa_air_ipa_agg_site_ok_p(sp, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), cx)
            }
        } else {
            None
        };
        let sr = if al_truthy(&(ok)) {
            xa_air_ipa_get_ret_spec(nth(0, ss), xa_air_fn_attrs(nth(0, cx)), st)
        } else {
            None
        };
        if sr.is_none() {
            xa_air_ipa_rc_insts(insts, al_wrap((i + 1)), n, blk, cx, xa_air_ipa_rc_push(cur, ins), out, st, used, cnt, chg)
        } else {
            let r = xa_air_ipa_rc_site(ins, head(sr), sp, cur, out, if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
                vec!["cold"]
            } else {
                None
            }, used, cnt);
            xa_air_ipa_rc_insts(insts, al_wrap((i + 1)), n, blk, cx, nth(0, r), nth(1, r), tail(sr), nth(2, r), nth(3, r), true)
        }
    }
}

/// Rewrites the call sites of every block of the caller from `b`. Returns `(blocks-rev st used cnt chg)`.
pub fn xa_air_ipa_rc_blks(blocks: Val, b: i64, nb: i64, cx: Val, st: Val, used: Val, cnt: i64, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![acc, st, used, cnt, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_ipa_rc_insts(insts, 0, insts.len(), blk, cx, vec![xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), None], None, st, used, cnt, None);
        xa_air_ipa_rc_blks(blocks, al_wrap((b + 1)), nb, cx, nth(1, r), nth(2, r), nth(3, r), (if al_truthy(&(nth(4, r))) { xa_append_fast(nth(0, r), acc) } else { cons(blk, acc) }), (if al_truthy(&(chg)) { chg } else { nth(4, r) }))
    }
}

/// True when a caller may have blocks split at call sites: no handler block and no catch, arena or `h.case` op.
pub fn xa_air_ipa_split_ok_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        true
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
        None
    } else if al_truthy(&(xa_air_ipa_region_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0))) {
        None
    } else {
        xa_air_ipa_split_ok_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when an instruction of `insts` from `i` opens or closes a catch or arena region or is an `h.case`.
pub fn xa_air_ipa_region_insts_p(insts: Val, i: i64) -> Val {
    if (i >= insts.len()) {
        None
    } else if al_truthy(&({
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        al_or(xa_air_sroa_bx_region_op_p(op), || (op == "h.case"))
    })) {
        true
    } else {
        xa_air_ipa_region_insts_p(insts, al_wrap((i + 1)))
    }
}

/// Adds every block name of `blocks` from `b` to the name set `used`.
pub fn xa_air_ipa_blk_names(blocks: Val, b: i64, nb: i64, used: Val) -> Val {
    if (b >= nb) {
        used
    } else {
        xa_air_ipa_blk_names(blocks, al_wrap((b + 1)), nb, map_put(used, xa_air_blk_name(al_vec_ref(blocks, b)), true))
    }
}

/// Applies return-value rewriting to the call sites of one `-O2` (`loop-opt`) caller.
pub fn xa_air_ipa_ret_caller(fn_: Val, st: Val) -> Val {
    if (!al_truthy(&(xa_air_ipa_loop_opt_p(fn_)))) {
        cons(fn_, st)
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let ccaps = {
            let c = xa_air_fn_caps(fn_);
            if numberp(c) {
                c
            } else {
                0
            }
        };
        let cx = vec![fn_, ccaps, blocks, nb, vt, xa_air_ipa_split_ok_p(blocks, 0, nb)];
        let used = xa_air_ipa_blk_names(blocks, 0, nb, (if mapp(vt) { vt } else { HashMap::new() }));
        let r = xa_air_ipa_rc_blks(blocks, 0, nb, cx, st, used, 0, None, None);
        if al_truthy(&(nth(4, r))) {
            cons(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(reverse(nth(0, r)))), nth(1, r))
        } else {
            cons(fn_, nth(1, r))
        }
    }
}

/// True when a block of `blocks` from `b` is a `loop-header` (the caller is a loop).
pub fn xa_air_ipa_loop_fn_p(blocks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
        true
    } else {
        xa_air_ipa_loop_fn_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// One Pass B sweep over `fs` rewriting the callers whose loop-ness is `loops` (loops first, so the module clone
/// budget goes to the call sites that repeat). Returns `(funcs st changed)`.
pub fn xa_air_ipa_ret_sroa_loop(fs: Val, loops: Val, st: Val, acc: Val, chg: Val) -> Val {
    if fs.is_none() {
        vec![reverse(acc), st, chg]
    } else {
        let fn_ = head(fs);
        let blks = xa_air_fn_blocks(fn_);
        let r = if al_eq(loops, xa_air_ipa_loop_fn_p(blks, 0, blks.len())) {
            xa_air_ipa_ret_caller(fn_, st)
        } else {
            cons(fn_, st)
        };
        let nfn = head(r);
        xa_air_ipa_ret_sroa_loop(tail(fs), loops, tail(r), cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// True when some name of `ks` has a spec in `specs`.
pub fn xa_air_ipa_any_spec_p(ks: Val, specs: Val) -> Val {
    if ks.is_none() {
        None
    } else if pairp(specs.get(head(ks))) {
        true
    } else {
        xa_air_ipa_any_spec_p(tail(ks), specs)
    }
}

/// Pass B entry point: unboxes the returns of the callees of `-O2` (`loop-opt`) callers (module data kinds
/// `data-kinds` name the `f64` literals).
pub fn xa_air_ipa_ret_sroa(funcs: Val, data_kinds: Val) -> Val {
    if (pairp(funcs) &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "wasm-compact")))) {
        funcs
    } else {
        let fm = xa_air_sroa_fn_map(funcs, HashMap::new());
        let lcs = xa_air_ipa_ret_locals(map_keys(xa_air_ipa_called_names(funcs, HashMap::new())), fm, data_kinds, HashMap::new(), HashMap::new());
        if (lcs.len() == 0) {
            funcs
        } else {
            let specs = xa_air_ipa_spec_fix(map_keys(lcs), lcs, HashMap::new(), fm, al_wrap((lcs.len() + 1)));
            if (!(al_truthy(&(xa_air_ipa_any_spec_p(map_keys(specs), specs))))) {
                funcs
            } else {
                let p1 = xa_air_ipa_ret_sroa_loop(funcs, true, vec![fm, specs, HashMap::new(), 0, 0, 0, None, lcs], None, None);
                let p2 = xa_air_ipa_ret_sroa_loop(nth(0, p1), None, nth(1, p1), None, None);
                let c1 = reverse(nth(6, nth(1, p2)));
                let st2 = xa_air_ipa_st_new_fns(nth(1, p2), None);
                let p3 = xa_air_ipa_ret_sroa_loop(c1, true, st2, None, None);
                let p4 = xa_air_ipa_ret_sroa_loop(nth(0, p3), None, nth(1, p3), None, None);
                if (al_truthy(&(nth(2, p1))) || al_truthy(&(nth(2, p2)))) {
                    xa_append_fast(nth(0, p2), xa_append_fast(nth(0, p4), reverse(nth(6, nth(1, p4)))))
                } else {
                    funcs
                }
            }
        }
    }
}

/// Pass B state `st` with its list of new clones replaced by `fns`.
pub fn xa_air_ipa_st_new_fns(st: Val, fns: Val) -> Val {
    vec![nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st), fns, nth(7, st)]
}

/// Operand `op` as a comparable immediate (a fixnum, symbol, `nil` or `t`), or nil.
pub fn xa_air_sroa_tt_imm(op: Val) -> Val {
    let tag = (if pairp(op) { head(op) } else { None });
    if al_eq(tag, sym("imm-i")) {
        if xa_air_sroa_imm_int(op).is_none() {
            None
        } else {
            op
        }
    } else if (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t"))) {
        op
    } else {
        None
    }
}

/// Value of operand `op` during a thread walk: its binding in `env` (an operand, `(cst imm)` for a skipped `h.const`, or
/// 'true / 'false for a decided test), then the `h.const` immediate `cvm` records for a variable, else the operand.
pub fn xa_air_sroa_tt_val(op: Val, env: Val, cvm: Val) -> Val {
    let nm = xa_air_sroa_vname(op);
    let v0 = (if ((!nm.is_none()) && env.contains_key(nm)) { env.get(nm) } else { op });
    let v = (if (pairp(v0) && al_eq(head(v0), sym("cst"))) { nth(1, v0) } else { v0 });
    let vn = (if symbolp(v) { None } else { xa_air_sroa_vname(v) });
    if ((!vn.is_none()) && cvm.contains_key(vn)) {
        cvm.get(vn)
    } else {
        v
    }
}

/// Truth ('true / 'false) of `h.eq` on two walk values, decided like AIR-H constant folding (`xa-air-opt-h-eval-eq`:
/// symbols compare case-insensitively and `t` is the symbol `t`), or nil unless both are comparable immediates.
pub fn xa_air_sroa_tt_eq(a: Val, b: Val) -> Val {
    let ia = (if symbolp(a) { None } else { xa_air_sroa_tt_imm(a) });
    let ib = (if symbolp(b) { None } else { xa_air_sroa_tt_imm(b) });
    if (ia.is_none() || ib.is_none()) {
        None
    } else {
        let r = xa_air_opt_h_eval_eq(ia, ib, HashMap::new());
        if r.is_none() {
            None
        } else if al_truthy(&(tail(r))) {
            sym("true")
        } else {
            sym("false")
        }
    }
}

/// Walk environment after the constant and test instructions of a skipped block: constants bind `(cst imm)` (their
/// immediate for tests only: an edge argument never becomes an immediate, which a `val` parameter would read as a raw
/// word), decided tests their truth and undecided ones their own name. Returns nil at any other instruction (the walk
/// stops before such a block).
pub fn xa_air_sroa_tt_insts(insts: Val, i: Val, n: Val, env: Val, cvm: Val) -> Val {
    if (i >= n) {
        env
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let d = xa_air_sroa_dst1(ins);
        let args = xa_air_inst_args(ins);
        if (d.is_none() || (!pairp(args))) {
            None
        } else if (op == "h.const") {
            let c = xa_air_sroa_tt_imm(head(args));
            xa_air_sroa_tt_insts(insts, al_wrap((i + 1)), n, map_put(env, d, (if c.is_none() { vec![sym("var"), d] } else { vec![sym("cst"), c] })), cvm)
        } else if (((op == "h.eq") || (op == "h.ne")) && pairp(tail(args))) {
            let r = xa_air_sroa_tt_eq(xa_air_sroa_tt_val(nth(0, args), env, cvm), xa_air_sroa_tt_val(nth(1, args), env, cvm));
            xa_air_sroa_tt_insts(insts, al_wrap((i + 1)), n, map_put(env, d, (if r.is_none() { vec![sym("var"), d] } else { (if (op == "h.eq") { r } else { (if al_eq(r, sym("true")) { sym("false") } else { sym("true") }) }) })), cvm)
        } else {
            None
        }
    }
}

/// Edge arguments `args` under the walk environment (a decided test or a skipped constant stands for its own,
/// region-local, name, which the safety check then rejects).
pub fn xa_air_sroa_tt_args(args: Val, env: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let nm = xa_air_sroa_vname(a);
        let v = (if ((!nm.is_none()) && env.contains_key(nm)) { env.get(nm) } else { a });
        xa_air_sroa_tt_args(tail(args), env, cons((if (symbolp(v) || al_eq(head(v), sym("cst"))) { a } else { v }), acc))
    }
}

/// Successor edge `(name args decided)` of a skipped block's terminator under `env`: a `jump`, or the arm of a `br`
/// whose condition the walk decided. Nil for any other terminator or an undecided `br`.
pub fn xa_air_sroa_tt_next(term: Val, env: Val) -> Val {
    let op = xa_air_term_op(term).to_string();
    let args = xa_air_term_args(term);
    let c = if ((op == "br") && pairp(args)) {
        xa_air_sroa_tt_val(head(args), env, HashMap::new())
    } else {
        None
    };
    let e = (if (op == "jump") { head(args) } else { (if al_eq(c, sym("true")) { nth(1, args) } else { (if al_eq(c, sym("false")) { nth(2, args) } else { None }) }) });
    if al_eq(xa_air_v_op_tag(e), sym("blk-ref")) {
        vec![nth(1, e), xa_air_sroa_tt_args(nth(2, e), env, None), (!(op == "jump"))]
    } else {
        None
    }
}

/// Binds block parameters to the walk values of their edge arguments.
pub fn xa_air_sroa_tt_bind(ps: Val, args: Val, env: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        env
    } else {
        xa_air_sroa_tt_bind(tail(ps), tail(args), map_put(env, xa_air_v_param_name(head(ps)), head(args)))
    }
}

/// Follows the edge into block `name` carrying `args` (`cx` = `(blocks blkidx inc badt cvm)`). The first block (the
/// join) may have any number of predecessors; each later one is skipped only when the previous block is its sole
/// predecessor and it holds nothing but constants and tests. Returns `(target targs decided region)` for the first block
/// the walk cannot skip, or nil to abort (a loop header, a special block, an arity mismatch, a cycle, or too long a
/// chain). A loop header is never walked through: the retargeted edge would enter its loop below the header, leaving a
/// cycle without one.
pub fn xa_air_sroa_tt_walk(name: Val, args: Val, env: Val, cx: Val, steps: i64, decided: Val, region: Val) -> Val {
    let bi = (nth(1, cx)).get(name);
    let blk = (if bi.is_none() { None } else { al_vec_ref(nth(0, cx), bi) });
    let first = (region.len() == 0);
    if (blk.is_none() ||
        (nth(3, cx)).contains_key(name) ||
        region.contains_key(name) ||
        (steps <= 0) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))) ||
        (!(xa_list_len(xa_air_blk_params(blk)) == xa_list_len(args)))) {
        None
    } else {
        let single = (if al_truthy(&(first)) { first } else { (xa_list_len((nth(2, cx)).get(name)) == 1) });
        let insts = xa_air_blk_insts(blk);
        let env1 = xa_air_sroa_tt_bind(xa_air_blk_params(blk), args, env);
        let env2 = if al_truthy(&(single)) {
            xa_air_sroa_tt_insts(insts, 0, insts.len(), env1, nth(4, cx))
        } else {
            None
        };
        let nx = (if env2.is_none() { None } else { xa_air_sroa_tt_next(xa_air_blk_term(blk), env2) });
        if (!nx.is_none()) {
            xa_air_sroa_tt_walk(nth(0, nx), nth(1, nx), env2, cx, al_wrap((steps - 1)), (if al_truthy(&(decided)) { decided } else { nth(2, nx) }), map_put(region, name, true))
        } else if al_truthy(&(first)) {
            None
        } else {
            vec![name, args, decided, region]
        }
    }
}

/// Adds the parameters and destinations of the region blocks `names` to the set `s`.
pub fn xa_air_sroa_tt_defs(names: Val, cx: Val, s: Val) -> Val {
    if names.is_none() {
        s
    } else {
        let blk = al_vec_ref(nth(0, cx), (nth(1, cx)).get(head(names)));
        xa_air_sroa_tt_defs(tail(names), cx, xa_air_sroa_defs_insts(
            xa_air_blk_insts(blk),
            0,
            xa_air_blk_insts(blk).len(),
            xa_air_sroa_defs_dsts(xa_air_blk_params(blk), s)
        ))
    }
}

/// True when an operand of `ops` (block-reference arguments included) names a member of `rn`.
pub fn xa_air_sroa_tt_ops_use_p(ops: Val, rn: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if (al_eq(tag, sym("var")) && rn.contains_key(nth(1, op))) {
            true
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_sroa_tt_ops_use_p(xa_append_fast(nth(2, op), tail(ops)), rn)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_sroa_tt_ops_use_p(cons(nth(2, op), tail(ops)), rn)
        } else {
            xa_air_sroa_tt_ops_use_p(tail(ops), rn)
        }
    }
}

/// True when a `len-of` fact of `facts` names a member of `rn`.
pub fn xa_air_sroa_tt_facts_use_p(facts: Val, rn: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) && (head(head(facts)) == "len-of") && rn.contains_key(nth(1, head(facts)))) {
        true
    } else {
        xa_air_sroa_tt_facts_use_p(tail(facts), rn)
    }
}

/// True when an instruction of `insts` from `i` reads a member of `rn`.
pub fn xa_air_sroa_tt_insts_use_p(insts: Val, i: Val, n: Val, rn: Val) -> Val {
    if (i >= n) {
        None
    } else if (al_truthy(&(xa_air_sroa_tt_ops_use_p(xa_air_inst_args(al_vec_ref(insts, i)), rn))) ||
        al_truthy(&(xa_air_sroa_tt_facts_use_p(xa_air_inst_facts(al_vec_ref(insts, i)), rn)))) {
        true
    } else {
        xa_air_sroa_tt_insts_use_p(insts, al_wrap((i + 1)), n, rn)
    }
}

/// True when the facts of a block parameter of `ps` name a member of `rn` (a `len-of` fact).
pub fn xa_air_sroa_tt_params_use_p(ps: Val, rn: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&(xa_air_sroa_tt_facts_use_p((if (pairp(tail(head(ps))) && pairp(tail(tail(head(ps))))) { nth(2, head(ps)) } else { None }), rn))) {
        true
    } else {
        xa_air_sroa_tt_params_use_p(tail(ps), rn)
    }
}

/// Worklist search from the thread target: true when a block reachable without entering the region reads a region
/// name in an instruction, a terminator or a parameter fact (the retargeted edge would bypass its definition).
pub fn xa_air_sroa_tt_unsafe_p(work: Val, cx: Val, region: Val, rn: Val, seen: Val) -> Val {
    if work.is_none() {
        None
    } else {
        let nm = head(work);
        let bi = (nth(1, cx)).get(nm);
        if (seen.contains_key(nm) || region.contains_key(nm) || bi.is_none()) {
            xa_air_sroa_tt_unsafe_p(tail(work), cx, region, rn, seen)
        } else {
            let blk = al_vec_ref(nth(0, cx), bi);
            let insts = xa_air_blk_insts(blk);
            if (al_truthy(&(xa_air_sroa_tt_insts_use_p(insts, 0, insts.len(), rn))) ||
                al_truthy(&(xa_air_sroa_tt_params_use_p(xa_air_blk_params(blk), rn))) ||
                al_truthy(&(xa_air_sroa_tt_ops_use_p(xa_air_term_args(xa_air_blk_term(blk)), rn)))) {
                true
            } else {
                xa_air_sroa_tt_unsafe_p(xa_append_fast(xa_air_sroa_succ_names(blk, HashMap::new()), tail(work)), cx, region, rn, map_put(seen, nm, true))
            }
        }
    }
}

/// Threaded replacement of the edge `e` leaving block `pname`, or nil: the walk must decide a branch, end at an
/// ordinary block other than `pname` that is not a loop header, pass it only values defined outside the region, and no
/// block it reaches without re-entering the region may read a region name.
pub fn xa_air_sroa_tt_edge(e: Val, pname: Val, cx: Val) -> Val {
    let w = if al_eq(xa_air_v_op_tag(e), sym("blk-ref")) {
        xa_air_sroa_tt_walk(nth(1, e), nth(2, e), HashMap::new(), cx, 12, None, HashMap::new())
    } else {
        None
    };
    if (w.is_none() ||
        (!(al_truthy(&(nth(2, w))))) ||
        (nth(0, w) == pname) ||
        (nth(3, w)).contains_key(pname)) {
        None
    } else {
        let tb = al_vec_ref(nth(0, cx), (nth(1, cx)).get(nth(0, w)));
        let rn = xa_air_sroa_tt_defs(map_keys(nth(3, w)), cx, HashMap::new());
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "loop-header"))) ||
            al_truthy(&(xa_air_sroa_tt_ops_use_p(nth(1, w), rn))) ||
            al_truthy(&(xa_air_sroa_tt_unsafe_p(vec![nth(0, w)], cx, nth(3, w), rn, HashMap::new())))) {
            None
        } else {
            vec![sym("blk-ref"), nth(0, w), nth(1, w)]
        }
    }
}

/// Terminator arguments `ops` with the first threadable block reference replaced. Returns `(ops . changed)`.
pub fn xa_air_sroa_tt_term_ops(ops: Val, pname: Val, cx: Val, acc: Val) -> Val {
    if ops.is_none() {
        cons(reverse(acc), None)
    } else {
        let ne = xa_air_sroa_tt_edge(head(ops), pname, cx);
        if ne.is_none() {
            xa_air_sroa_tt_term_ops(tail(ops), pname, cx, cons(head(ops), acc))
        } else {
            cons(xa_append_fast(reverse(acc), cons(ne, tail(ops))), true)
        }
    }
}

/// Blocks with the first threadable `jump` / `br` edge (from block `b`) retargeted, or nil when no edge threads.
pub fn xa_air_sroa_tt_scan(blocks: Val, b: i64, nb: i64, cx: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let op = xa_air_term_op(term).to_string();
        let r = if ((op == "jump") || (op == "br")) {
            xa_air_sroa_tt_term_ops(xa_air_term_args(term), xa_air_blk_name(blk), cx, None)
        } else {
            None
        };
        if (r.is_none() || (!al_truthy(&(tail(r))))) {
            xa_air_sroa_tt_scan(blocks, al_wrap((b + 1)), nb, cx)
        } else {
            xa_air_opt_h_merge_blks(
                blocks,
                0,
                nb,
                map_put(HashMap::new(), b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_mk_term(op, head(r), xa_air_term_src(term), xa_air_term_attrs(term)),
                    xa_air_blk_attrs(blk)
                )),
                None
            )
        }
    }
}

/// Threads up to `fuel` edges, one per round over a freshly indexed CFG. Returns the new blocks, or nil if none threads.
pub fn xa_air_sroa_tt_loop(blocks: Val, nb: i64, blkidx: Val, cvm: Val, fuel: i64, chg: Val) -> Val {
    if (fuel <= 0) {
        if al_truthy(&(chg)) {
            blocks
        } else {
            None
        }
    } else {
        let cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, HashMap::new(), HashMap::new());
        let r = xa_air_sroa_tt_scan(blocks, 0, nb, vec![blocks, blkidx, head(cfg), tail(cfg), cvm]);
        if r.is_none() {
            if al_truthy(&(chg)) {
                blocks
            } else {
                None
            }
        } else {
            xa_air_sroa_tt_loop(r, nb, blkidx, cvm, al_wrap((fuel - 1)), true)
        }
    }
}

/// Constant-tag jump threading of a handler-free function of at most 600 blocks (`fn` itself when nothing threads).
pub fn xa_air_sroa_tt_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 3) || (nb > 600) || al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let r = xa_air_sroa_tt_loop(blocks, nb, xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new()), xa_air_sroa_cv_scan(blocks, 0, nb, HashMap::new()), 8, None);
        if r.is_none() {
            fn_
        } else {
            xa_air_opt_rebuild_fn(fn_, r)
        }
    }
}

/// Adds, for each fact-free parameter of `ps` whose argument is a variable, `param -> argument` to `subst` and its index
/// to the dropped list of block `bname` in `drop`. Returns `(subst . drop)`.
pub fn xa_air_sroa_f1_params(ps: Val, args: Val, j: i64, bname: Val, acc: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        acc
    } else {
        let p = head(ps);
        let a = head(args);
        let ok = (
            (if (pairp(tail(p)) && pairp(tail(tail(p)))) { nth(2, p) } else { None }).is_none() &&
            ((!xa_air_sroa_vname(a).is_none()) && (!(xa_air_sroa_vname(a) == xa_air_v_param_name(p))))
        );
        xa_air_sroa_f1_params(tail(ps), tail(args), al_wrap((j + 1)), bname, if al_truthy(&(ok)) {
            cons(
                map_put(head(acc), xa_air_v_param_name(p), a),
                map_put(tail(acc), bname, cons(j, tail(acc).get(bname)))
            )
        } else {
            acc
        })
    }
}

/// Folding plan of blocks `b`.. with exactly one incoming terminator edge (`inc` maps a block to its incoming argument
/// lists; entry, handler and instruction-target blocks excluded). Returns `(subst . drop)`.
pub fn xa_air_sroa_f1_plan(blocks: Val, b: i64, nb: i64, inc: Val, badt: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let nm = xa_air_blk_name(blk);
        let es = inc.get(nm);
        xa_air_sroa_f1_plan(blocks, al_wrap((b + 1)), nb, inc, badt, if (xa_air_blk_params(blk).is_none() ||
                badt.contains_key(nm) ||
                (!pairp(es)) ||
                (!tail(es).is_none())) {
            acc
        } else {
            xa_air_sroa_f1_params(xa_air_blk_params(blk), head(es), 0, nm, acc)
        })
    }
}

/// Final operand of the substitution chain from `op` (at most `fuel` steps), or nil when the chain does not end within
/// them (a cycle).
pub fn xa_air_sroa_f1_final(op: Val, subst: Val, fuel: i64) -> Val {
    let nm = xa_air_sroa_vname(op);
    let rep = (if nm.is_none() { None } else { subst.get(nm) });
    if rep.is_none() {
        op
    } else if (fuel <= 0) {
        None
    } else {
        xa_air_sroa_f1_final(rep, subst, al_wrap((fuel - 1)))
    }
}

/// `subst` with every chain of `keys` resolved to its final operand, or nil when one does not end. Flattening first
/// keeps the rewrite independent of `xa-air-sroa-resolve`'s fixed step bound, which a longer chain of folded
/// single-predecessor parameters would exceed and leave a dropped parameter in use.
pub fn xa_air_sroa_f1_flatten(keys: Val, subst: Val, out: Val) -> Val {
    if keys.is_none() {
        out
    } else {
        let fin = xa_air_sroa_f1_final(subst.get(head(keys)), subst, subst.len());
        if fin.is_none() {
            None
        } else {
            xa_air_sroa_f1_flatten(tail(keys), subst, map_put(out, head(keys), fin))
        }
    }
}

/// Replaces the fact-free parameters of every single-predecessor block by the arguments of its incoming edge (`fn`
/// itself when none folds, or when a substitution chain is cyclic: unreachable blocks are pruned first, so none is).
pub fn xa_air_sroa_f1_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, HashMap::new(), HashMap::new());
    let pl = xa_air_sroa_f1_plan(blocks, 1, nb, head(cfg), tail(cfg), cons(HashMap::new(), HashMap::new()));
    let flat = if (head(pl).len() == 0) {
        None
    } else {
        xa_air_sroa_f1_flatten(map_keys(head(pl)), head(pl), HashMap::new())
    };
    if flat.is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(
            fn_,
            xa_air_sroa_rw_blocks(
                blocks,
                0,
                nb,
                xa_air_sroa_blkidx(blocks, 0, nb, HashMap::new()),
                HashMap::new(),
                vec![HashMap::new(), flat, HashMap::new(), tail(pl), HashMap::new(), None],
                None
            )
        )
    }
}

/// Parameter folding, constant folding and pruning, repeated (at most `fuel` more times) while one of them changes
/// the function: a dispatch whose tag a fold made constant then loses its dead arm and its join a predecessor.
pub fn xa_air_sroa_tt_settle(fn_: Val, fuel: i64) -> Val {
    let f1 = xa_air_sroa_f1_fn(fn_);
    let cf = xa_air_opt_h_cfold(f1);
    let pr = xa_air_opt_prune_unreachable(cf);
    if ((fuel <= 0) || (al_eq(f1, fn_) && al_eq(cf, f1) && al_eq(pr, cf))) {
        pr
    } else {
        xa_air_sroa_tt_settle(pr, al_wrap((fuel - 1)))
    }
}

/// Constant-tag threading of `fn` followed by the settle loop, or `fn` itself when nothing threads.
pub fn xa_air_sroa_tt_clean(fn_: Val) -> Val {
    let t1 = xa_air_sroa_tt_fn(fn_);
    if al_eq(t1, fn_) {
        fn_
    } else {
        xa_air_sroa_tt_settle(xa_air_opt_prune_unreachable(t1), 4)
    }
}

/// Self-test fixture functions, part 1: an `f64` pair returner, its tailcall forwarder and their callers (unboxed
/// `(f64 f64)` lanes), and a raw-f64-struct constructor read field by field (unboxed fields, no allocation left).
pub fn xa_air_ipa_ret_st_src_a() -> Val {
    let lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    concat("  (func rmv_loop ((a f64) (b f64)) -> (val val)\n", lo, "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n", "      (ret bx by)))\n", "  (func rmv_fwd ((a f64) (b f64)) -> (val val)\n", lo, "    (block entry ((a f64) (b f64))\n      (tailcall (sym rmv_loop) a b)))\n", "  (func use_rmv ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_fwd) a b) (attr mv-exact t))\n", "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n", "  (func rv2_loop ((a f64) (b f64)) -> (val)\n", lo, "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fmul x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (s val) (h.const (sym __struct_v2)))\n      (= (p ptr) (l.alloc (i 32) (i 8312)))\n", "      (l.store (type val) p (i 8) s)\n      (l.store (type f64) p (i 16) x)\n      (l.store (type f64) p (i 24) y)\n", "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n", "  (func use_rv2 ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= (r val) (call (sym rv2_loop) a b))\n", "      (= (x f64) (l.load (type f64) r (i 11)))\n      (= (y f64) (l.load (type f64) r (i 19)))\n", "      (= (z f64) (l.fadd x y))\n      (ret z)))\n")
}

/// Self-test fixture functions, part 2: a `Result`-shaped returner (`Ok` tag 7 with a fresh `f64` box, `Err` tag 8 with
/// a symbol) read by a caller (a `(val val f64)` clone and a tag dispatch at the call site), the same returner whose
/// record escapes (kept), and a join of two such records dispatched on their constant tags (threaded: no box left).
pub fn xa_air_ipa_ret_st_src_b() -> Val {
    let lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    concat("  (func rres_loop ((a f64) (n i64)) -> (val)\n", lo, "    (block entry ((a f64) (n i64))\n      (jump lp a n))\n", "    (block lp ((x f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (= (ng b1) (l.lt k1 (i 0)))\n      (br ng er lp2))\n", "    (block lp2 ()\n      (jump lp x k1))\n", "    (block er ()\n      (= (te val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n", "      (= (e val) (h.vec.new te m))\n      (ret e))\n", "    (block dn ()\n      (= (to val) (h.const (i 7)))\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n", "      (= (o val) (h.vec.new to bx))\n      (ret o)))\n", "  (func use_rres ((a f64)) -> (val)\n", lo, "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n", "      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n      (ret pv)))\n", "  (func use_rres_esc ((a f64)) -> (val)\n", lo, "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n      (ret r)))\n", "  (func tt_join ((a f64) (f b1)) -> (f64)\n", lo, "    (block entry ((a f64) (f b1))\n      (br f ok er))\n", "    (block ok ()\n      (= (t1 val) (h.const (i 7)))\n      (= (bx val) (h.f64.box a) (facts (kind f64)))\n", "      (= (r1 val) (h.vec.new t1 bx))\n      (jump j r1))\n", "    (block er ()\n      (= (t2 val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n", "      (= (r2 val) (h.vec.new t2 m))\n      (jump j r2))\n", "    (block j ((r val))\n      (= (i0 val) (h.const (i 0)))\n      (= (tg val) (h.vec.ref r i0))\n      (jump d tg))\n", "    (block d ((g val))\n      (= (k7 val) (h.const (i 7)))\n      (= (c b1) (h.eq g k7))\n      (br c hit miss))\n", "    (block hit ()\n      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n", "      (= (u f64) (h.f64.unbox pv))\n      (ret u))\n", "    (block miss ()\n      (= (w f64) (l.fadd a a))\n      (ret w))))\n")
}

/// Self-test fixture functions, part 3: a loop whose back edge passes the constant its header dispatches on (never
/// threaded past the header), a dispatch whose target block carries a `len-of` fact on a join parameter (never
/// threaded), and an `f64` pair returner declared without the trap effect (its clone unboxes, so it gains it).
pub fn xa_air_ipa_ret_st_src_c() -> Val {
    let lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
    concat("  (func tt_work ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val))\n      (ret x)))\n", "  (func tt_hdr ((k val) (tag val)) -> (val)\n", lo, "    (block entry ((k val) (tag val))\n      (jump hd k tag))\n", "    (block hd ((a val) (tv val))\n      (attrs loop-header)\n      (= (g val) (h.const (sym go)))\n", "      (= (c b1) (h.eq tv g))\n      (br c th el))\n", "    (block th ()\n      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym tt_work) z))\n", "      (= (n val) (h.const (i 999)))\n      (= (d b1) (h.eq r n))\n      (br d dn bk))\n", "    (block dn ()\n      (ret r))\n", "    (block bk ()\n      (= (o val) (h.const (i 1)))\n      (= (g2 val) (h.const (sym go)))\n      (jump hd o g2))\n", "    (block el ()\n      (= (q val) (h.const (i 0)))\n      (ret q)))\n", "  (func tt_lenf ((x val) (c b1)) -> (val)\n", lo, "    (block entry ((x val) (c b1))\n      (br c pa pb))\n", "    (block pa ()\n      (= (k7 val) (h.const (i 7)))\n      (jump jn k7 x))\n", "    (block pb ()\n      (= (k8 val) (h.const (i 8)))\n      (jump jn k8 x))\n", "    (block jn ((tv val) (v val))\n      (= (s7 val) (h.const (i 7)))\n      (= (e b1) (h.eq tv s7))\n", "      (br e (tg x) (ot x)))\n", "    (block tg ((w val ((len-of v))))\n      (ret w))\n", "    (block ot ((u val))\n      (ret u)))\n", "  (func rmv_nt ((a f64) (b f64)) -> (val val)\n    (attrs (effects read write alloc move hp div) loop-opt)\n", "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n", "      (ret bx by)))\n", "  (func use_rmv_nt ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_nt) a b) (attr mv-exact t))\n", "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n")
}

/// Blocks `c<k>`..`c<n>` of the chain fixture, each passing its parameter to the next and the last returning it.
pub fn xa_air_ipa_ret_st_chain_blks(k: i64, n: i64, acc: Val) -> Val {
    if (k > n) {
        acc
    } else {
        let ks = k.to_string();
        let hdr = concat("    (block c", concat(ks, concat(" ((p", concat(ks, " val))\n"))));
        let term = if (k == n) {
            concat("      (ret p", concat(ks, ")))\n"))
        } else {
            concat("      (jump c", concat((al_wrap((k + 1))).to_string(), concat(" p", concat(ks, "))\n"))))
        };
        xa_air_ipa_ret_st_chain_blks(al_wrap((k + 1)), n, concat(acc, concat(hdr, term)))
    }
}

/// Self-test fixture: `f1_chain`, a chain of `n` single-predecessor blocks each forwarding one parameter, longer than
/// the step bound of `xa-air-sroa-resolve`, so folding them must flatten the substitution first.
pub fn xa_air_ipa_ret_st_chain_src(n: i64) -> Val {
    concat("  (func f1_chain ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", concat("    (block entry ((x val))\n      (jump c1 x))\n", xa_air_ipa_ret_st_chain_blks(1, n, "")))
}

/// First block-reference target of the terminator of block `bname` in `fn`, or nil.
pub fn xa_air_ipa_ret_st_target(fn_: Val, bname: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let bi = (xa_air_sroa_blkidx(blocks, 0, blocks.len(), HashMap::new())).get(bname);
    let ops = (if bi.is_none() { None } else { xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, bi))) });
    let ref_ = xa_air_ipa_ret_st_first_ref(ops);
    if ref_.is_none() {
        None
    } else {
        nth(1, ref_)
    }
}

/// First block reference among the terminator operands `ops`, or nil.
pub fn xa_air_ipa_ret_st_first_ref(ops: Val) -> Val {
    if ops.is_none() {
        None
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) {
        head(ops)
    } else {
        xa_air_ipa_ret_st_first_ref(tail(ops))
    }
}

/// Operand returned by the last block of `fn`.
pub fn xa_air_ipa_ret_st_last_ret(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    head(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, al_wrap((blocks.len() - 1))))))
}

/// Second half of the return-slot self-test: a 75-block parameter chain folds to the entry parameter and verifies,
/// threading never passes a loop header or a `len-of` parameter fact naming a skipped value, and a clone that unboxes
/// declares the trap effect. Returns the failing check names consed onto `acc`.
pub fn xa_air_ipa_ret_selftest_b(acc: Val) -> Val {
    let pr = xa_air_parse_str(concat("(air-module st_ipa_ret_b\n", concat(xa_air_ipa_ret_st_src_c(), concat(xa_air_ipa_ret_st_chain_src(75), ")\n"))));
    if al_truthy(&(xa_air_err_p(pr))) {
        cons(concat("ipa-ret-b-parse: ", tail(pr).to_string()), acc)
    } else {
        let m0 = tail(pr);
        let ch = xa_air_sroa_f1_fn(xa_air_opt_licm_st_find_fn(m0, "f1_chain"));
        let hd = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(m0, "tt_hdr"));
        let lf = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(m0, "tt_lenf"));
        let f1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(m0), HashMap::new());
        let nt = xa_air_ipa_ret_st_clone(f1, "rmv_nt");
        let v0 = xa_air_verify_mod(m0);
        let v1 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(m0, vec![xa_air_opt_licm_st_find_fn(m0, "tt_work"), ch, hd, lf]));
        let v2 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(m0, f1));
        xa_append_fast(
            xa_air_opt_licm_st_fails(
                vec![
                    xa_air_opt_licm_st_check((!head(v0).is_none()), "ipa-ret-b-fixture-verify"),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_last_ret(ch) == vec![sym("var"), "x"]),
                        "ipa-ret-f1-chain75-flattened"
                    ),
                    xa_air_opt_licm_st_check((!head(v1).is_none()), "ipa-ret-f1-thread-verify"),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_target(hd, "bk") == "hd"),
                        "ipa-ret-thread-keeps-loop-header"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_ipa_ret_st_target(lf, "pa") == "jn"),
                        "ipa-ret-thread-param-fact-use"
                    ),
                    xa_air_opt_licm_st_check(
                        ((!nt.is_none()) && (!((xa_air_fn_effects(nt) & xa_air_eff_bit("trap")) == 0))),
                        "ipa-ret-clone-trap-effect"
                    ),
                    xa_air_opt_licm_st_check((!head(v2).is_none()), "ipa-ret-b-out-verify")
                ],
                None
            ),
            acc
        )
    }
}

/// Module `m0` with its functions replaced by `fs`.
pub fn xa_air_ipa_ret_st_mod(m0: Val, fs: Val) -> Val {
    xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), fs, xa_air_mod_attrs(m0))
}

/// First Pass B clone in `fns` whose `ipa-owner` is `owner`, or nil.
pub fn xa_air_ipa_ret_st_clone(fns: Val, owner: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_v_get_attr(xa_air_fn_attrs(head(fns)), "ipa-owner") == cons(true, owner)) {
        head(fns)
    } else {
        xa_air_ipa_ret_st_clone(tail(fns), owner)
    }
}

/// Return types of the first function of `fns` whose `ipa-owner` attribute is `owner` (a Pass B clone), or nil.
pub fn xa_air_ipa_ret_st_rets(fns: Val, owner: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_v_get_attr(xa_air_fn_attrs(head(fns)), "ipa-owner") == cons(true, owner)) {
        xa_air_fn_rets(head(fns))
    } else {
        xa_air_ipa_ret_st_rets(tail(fns), owner)
    }
}

/// Runs the return-slot self-test: Pass B over the fixtures (clone lane types, rewritten and kept call sites), SROA
/// after it (no allocation left in the readers), the threading pipeline on the merged dispatch, and the AIR verifier on
/// every result. Returns nil on success or a list of failing check names.
pub fn xa_air_ipa_ret_selftest() -> Val {
    let pr = xa_air_parse_str(concat("(air-module st_ipa_ret\n", concat(xa_air_ipa_ret_st_src_a(), xa_air_ipa_ret_st_src_b())));
    if al_truthy(&(xa_air_err_p(pr))) {
        vec![concat("ipa-ret-parse: ", tail(pr).to_string())]
    } else {
        let m0 = tail(pr);
        let f1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(m0), HashMap::new());
        let f2 = xa_air_sroa_st_map(f1, None);
        let mb = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f1, xa_air_mod_attrs(m0));
        let m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f2, xa_air_mod_attrs(m0));
        let tj = xa_air_opt_h_fn_dk(xa_air_opt_licm_st_find_fn(m0, "tt_join"), HashMap::new());
        let mt = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), vec![tj], xa_air_mod_attrs(m0));
        let v0 = xa_air_verify_mod(m0);
        let v1 = xa_air_verify_mod(m);
        let v2 = xa_air_verify_mod(mt);
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check((!head(v0).is_none()), "ipa-ret-fixture-verify"),
                xa_air_opt_licm_st_check((!head(v1).is_none()), "ipa-ret-out-verify"),
                xa_air_opt_licm_st_check(
                    (xa_air_ipa_ret_st_rets(f1, "rmv_loop") == vec!["f64", "f64"]),
                    "ipa-ret-mv-f64-lanes"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_ipa_ret_st_rets(f1, "rmv_fwd") == vec!["f64", "f64"]),
                    "ipa-ret-mv-forwarder"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(m, "use_rmv", "call") == 1) &&
                        (xa_air_sroa_st_n(m, "use_rmv", "h.f64.box") == 0)
                    ),
                    "ipa-ret-mv-caller-unboxed"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_ipa_ret_st_rets(f1, "rv2_loop") == vec!["f64", "f64"]),
                    "ipa-ret-raw-f64-lanes"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "use_rv2", "l.alloc") == 0),
                    "ipa-ret-raw-f64-zero-alloc"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_ipa_ret_st_rets(f1, "rres_loop") == vec!["val", "val", "f64"]),
                    "ipa-ret-mix-lanes"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(mb, "use_rres", "h.vec.new") == 2) &&
                        (xa_air_sroa_st_n(mb, "use_rres", "h.eq") == 1)
                    ),
                    "ipa-ret-mix-tag-dispatch"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_sroa_st_n(m, "use_rres", "h.vec.new") == 0),
                    "ipa-ret-mix-record-gone"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(mb, "use_rres_esc", "h.vec.new") == 0) &&
                        al_eq(xa_air_opt_licm_st_find_fn(mb, "use_rres_esc"), xa_air_opt_licm_st_find_fn(m0, "use_rres_esc"))
                    ),
                    "ipa-ret-mix-escape-not-rewritten"
                ),
                xa_air_opt_licm_st_check((!head(v2).is_none()), "ipa-ret-thread-verify"),
                xa_air_opt_licm_st_check(
                    (
                        (xa_air_sroa_st_n(mt, "tt_join", "h.f64.box") == 0) &&
                        (xa_air_sroa_st_n(mt, "tt_join", "h.vec.new") == 0)
                    ),
                    "ipa-ret-thread-box-gone"
                )
            ],
            xa_air_opt_ll_sb_selftest(xa_air_ipa_ret_selftest_b(None))
        )
    }
}

/// AIR-L fixture for Pass E forwarding-block dominance preservation (r13 defined in `fwd` and read in `hot`).
// local
fn xa_air_opt_sb_st_fwd_src() -> Val {
    concat("(air-module st_sb_fwd\n", "  (func f_sb ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) -> (val)\n", "    (attrs (effects read trap noreturn) loop-opt)\n", "    (block entry ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) (br f chk pre2))\n", "    (block chk () (= (ib i64) (l.val.bits i)) (= (ix i64) (l.sar ib (i 3))) (= (sl i64) (l.load (type i64) s (i 6))) (= (ok b1) (l.ult ix sl)) (br ok pre1 pre2))\n", "    (block pre1 () (= (b8 i8) (l.loadx (type i8) s ix (i 1) (i 14))) (= (bz i64) (l.zext (type i64) b8)) (jump (fwd i)))\n", "    (block pre2 () (jump (fwd n)))\n", "    (block fwd ((r13 val)) (jump (join r13)))\n", "    (block join ((p0 val)) (= (pb i64) (l.val.bits p0)) (= (nb i64) (l.val.bits n)) (= (rc b1) (l.lt pb nb)) (br rc bchk (done p0)))\n", "    (block bchk () (= (px i64) (l.sar pb (i 3))) (= (sl2 i64) (l.load (type i64) s (i 6))) (= (u2 b1) (l.ult px sl2)) (br u2 bload oob))\n", "    (block bload () (= (l8 i8) (l.loadx (type i8) s px (i 1) (i 14))) (= (lz i64) (l.zext (type i64) l8)) (= (ls i64) (l.shl lz (i 3))) (= (eq b1) (l.eq ls (i 472))) (br eq (done p0) hot))\n", "    (block hot () (ret r13))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done ((rv val)) (ret rv))))\n")
}

/// AIR-H fixture for Pass C relational `len-of` collision and cycle `div` effect-mask guards.
// local
fn xa_air_opt_ll_st_guard_src() -> Val {
    concat("(air-module st_ll_guard\n", "  (func leaf_len ((x val ((kind vec))) (n i64)) -> (val)\n", "    (attrs (effects read div) loop-opt)\n", "    (block h ((x val ((kind vec))) (n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n", "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h x n1)))\n", "    (block done () (= (r val) (h.const (i 0)) (facts (len-of x))) (ret r)))\n", "  (func c_lenof ((x val ((kind vec))) (y val ((kind vec)))) -> (val)\n", "    (attrs (effects read trap div) loop-opt)\n", "    (block b0 ((x val ((kind vec))) (y val ((kind vec)))) (= (res val) (call (sym leaf_len) y (i 5)) (facts (len-of x))) (ret res)))\n", "  (func leaf_tot ((n i64)) -> (val)\n", "    (attrs (effects read) total loop-opt)\n", "    (block h ((n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n", "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h n1)))\n", "    (block done () (= (r val) (h.const (i 0))) (ret r)))\n", "  (func c_nodiv () -> (val)\n", "    (attrs (effects read trap) loop-opt)\n", "    (block b0 () (= (res val) (call (sym leaf_tot) (i 3))) (ret res))))\n")
}

/// Self-test pinning Pass C (`len-of` collision, `div` effect mask) and Pass E (`peel-fwd` dominance).
// local
fn xa_air_opt_ll_sb_selftest(acc: Val) -> Val {
    let ps = xa_air_parse_str(xa_air_opt_sb_st_fwd_src());
    let ms = (if al_truthy(&(head(ps))) { tail(ps) } else { None });
    let fs1 = (if al_truthy(&(ms)) { xa_air_opt_l_str_bypass_fn(head(xa_air_mod_funcs(ms))) } else { None });
    let ms1 = if al_truthy(&(fs1)) {
        xa_air_mk_mod(xa_air_mod_name(ms), xa_air_mod_data(ms), vec![fs1], xa_air_mod_attrs(ms))
    } else {
        None
    };
    let pl = xa_air_parse_str(xa_air_opt_ll_st_guard_src());
    let ml = (if al_truthy(&(head(pl))) { tail(pl) } else { None });
    let fl1 = if al_truthy(&(ml)) {
        xa_air_opt_h_inline_leaf_loops_fns(xa_air_mod_funcs(ml), HashMap::new())
    } else {
        None
    };
    let ml1 = if al_truthy(&(fl1)) {
        xa_air_mk_mod(xa_air_mod_name(ml), xa_air_mod_data(ml), fl1, xa_air_mod_attrs(ml))
    } else {
        None
    };
    let fc1 = (if al_truthy(&(ml1)) { xa_air_opt_licm_st_find_fn(ml1, "c_lenof") } else { None });
    let fc2 = (if al_truthy(&(ml1)) { xa_air_opt_licm_st_find_fn(ml1, "c_nodiv") } else { None });
    xa_air_opt_licm_st_fails(
        vec![
            xa_air_opt_licm_st_check(
                ((!ms1.is_none()) && (!head(xa_air_verify_mod(ms1)).is_none())),
                "sb-peel-fwd-dom"
            ),
            xa_air_opt_licm_st_check(
                ((!ml1.is_none()) && (!head(xa_air_verify_mod(ml1)).is_none())),
                "ll-guard-verify"
            ),
            xa_air_opt_licm_st_check(
                ((!fc1.is_none()) && (xa_air_fn_blocks(fc1).len() == 1)),
                "ll-lenof-reject"
            ),
            xa_air_opt_licm_st_check(
                ((!fc2.is_none()) && (!((xa_air_fn_effects(fc2) & 64) == 0))),
                "ll-div-eff-prop"
            )
        ],
        acc
    )
}

/// True when block parameters `ps` carry no ownership/allocation-site or relational (`len-of`) fact.
pub fn xa_air_opt_ll_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let fs = xa_air_v_param_facts(head(ps));
        if (al_truthy(&(xa_air_v_has_fact_p(fs, "unique"))) ||
            al_truthy(&(xa_air_v_has_fact_p(fs, "young"))) ||
            al_truthy(&(xa_air_v_has_fact_p(fs, "consuming"))) ||
            al_truthy(&(xa_air_v_has_fact_p(fs, "noescape"))) ||
            al_truthy(&(xa_air_v_has_fact_p(fs, "len-of")))) {
            None
        } else {
            xa_air_opt_ll_params_ok_p(tail(ps))
        }
    }
}

// local
fn xa_air_opt_ll_pure_rt_p(rtn: Val) -> Val {
    (
        (rtn == "rt_b_i64_vec_ref") ||
        (
            (rtn == "rt_b_i32_vec_ref") ||
            (
                (rtn == "rt_b_i64_vec_set") ||
                (
                    (rtn == "rt_b_i32_vec_set") ||
                    (
                        (rtn == "rt_fbip_i64_vec_set") ||
                        ((rtn == "rt_fbip_i32_vec_set") || ((rtn == "rt_b_i64_vec_len") || (rtn == "rt_b_i32_vec_len")))
                    )
                )
            )
        )
    )
}

/// True when instruction `ins` is pure read-only leaf AIR-H (under `-O2` without `keep-frames`, single-caller leaf
/// loops also admit integer typed-vector ref/set/len primitive ops without `unique`/`consuming`/`ret-guard`/`caps`).
// local
fn xa_air_opt_ll_inst_ok_p(ins: Val, valtbl: Val, data_kinds: Val, cname: Val, vec_ok: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let info = xa_air_op_info(op);
    let as_ = xa_air_inst_args(ins);
    let at = xa_air_inst_attrs(ins);
    let s_f64_ok = if al_truthy(&(vec_ok)) {
        if (op == "call.rt") {
            if pairp(as_) {
                if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) {
                    xa_air_opt_ll_pure_rt_p(xa_air_v_op_arg1(head(as_)).to_string())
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
    if (!info.is_none()) {
        if al_truthy(&(s_f64_ok)) {
            if (!al_truthy(&(xa_air_v_is_consuming_p(ins)))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ret-guard"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "noinline"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(at, "caps"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(at, "safepoint"))))) {
                                    if (xa_air_v_get_attr(at, "cap")).is_none() {
                                        if (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))))) {
                                            if (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), valtbl))))) {
                                                xa_air_opt_h_inline_data_ok_p(as_, data_kinds)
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
            if (!al_truthy(&(xa_air_v_any_call_op_p(op)))) {
                if (!(op == "h.cons")) {
                    if (!(op == "h.vec.new")) {
                        if (!(op == "h.f64.box")) {
                            if (!(op == "h.clo.new")) {
                                if (!(op == "h.vec.make")) {
                                    if (!(op == "h.pvec.new")) {
                                        if (!(op == "l.alloc")) {
                                            if (!(op == "l.store")) {
                                                if (!(op == "l.storex")) {
                                                    if (!(op == "l.store.wb")) {
                                                        if (!(op == "l.tc.store")) {
                                                            if (!(op == "l.alloca")) {
                                                                if ((nth(4, info) & 158) == 0) {
                                                                    if ((nth(5, info) & 193) == 0) {
                                                                        xa_air_opt_h_inline_inst_ok_p(ins, valtbl, data_kinds, true, cname)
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
    } else {
        None
    }
}

/// Validates every instruction in `insts[i..n)` as pure read-only leaf AIR-H.
pub fn xa_air_opt_ll_insts_ok_p(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, data_kinds: Val, cname: Val, single_p: Val) -> Val {
    if (i >= n) {
        true
    } else if (!(al_truthy(&(xa_air_opt_ll_inst_ok_p(al_vec_ref(insts, i), valtbl, data_kinds, cname, single_p))))) {
        None
    } else {
        xa_air_opt_ll_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl, data_kinds, cname, single_p)
    }
}

/// Validates every block `b..nb-1` of a candidate leaf-loop callee; returns total instruction count or -1 on reject.
// local
fn xa_air_opt_ll_blks_ok(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, blkidx: Val, data_kinds: Val, cname: Val, single_p: Val, ni: i64, nret: i64, max_i: i64) -> Val {
    if (b >= nb) {
        if (nret >= 1) {
            ni
        } else {
            -1
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let k = insts.len();
        let ni1 = al_wrap((ni + k));
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(tm)) });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tm_ok = if (!tm.is_none()) {
            if al_truthy(&(xa_air_opt_h_inline_data_ok_p(tas, data_kinds))) {
                if al_truthy(&(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))) {
                    if xa_air_term_attrs(tm).is_none() {
                        if (top == "jump") {
                            true
                        } else {
                            if (top == "br") {
                                true
                            } else {
                                if (top == "switch") {
                                    true
                                } else {
                                    al_or(
                                        xa_air_opt_nonuser_trap_p(top, tas),
                                        || if (top == "ret") {
                                            (if (xa_list_len(tas) == 1) { xa_air_opt_licm_var_p(head(tas)) } else { None })
                                        } else {
                                            None
                                        }
                                    )
                                }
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
        };
        if ((ni1 <= max_i) &&
            al_truthy(&(tm_ok)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
            al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl))) &&
            al_truthy(&(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk)))) &&
            al_truthy(&(xa_air_opt_ll_insts_ok_p(insts, 0, k, valtbl, data_kinds, cname, single_p)))) {
            xa_air_opt_ll_blks_ok(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, data_kinds, cname, single_p, ni1, (if (top == "ret") { al_wrap((nret + 1)) } else { nret }), max_i)
        } else {
            -1
        }
    }
}

/// Counts direct `call`/`call.u`/`tailcall`/`tailcall.u` references to each function across the module.
// local
fn xa_air_opt_ll_cnt_insts(insts: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        xa_air_opt_ll_cnt_insts(insts, al_wrap((i + 1)), n, if (((op == "call") || (op == "call.u")) &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) {
            {
                let nm = xa_air_v_op_arg1(head(as_)).to_string();
                let old = acc.get(nm);
                map_put(acc, nm, (if old.is_none() { 1 } else { al_wrap((old + 1)) }))
            }
        } else {
            acc
        })
    }
}

/// Counts direct calls across blocks `b..nb-1` of one function.
// local
fn xa_air_opt_ll_cnt_blks(blocks: Vec<Val>, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let a1 = xa_air_opt_ll_cnt_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), acc);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(tm)) });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let a2 = if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(tas) &&
                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) {
            {
                let nm = xa_air_v_op_arg1(head(tas)).to_string();
                let old = a1.get(nm);
                map_put(a1, nm, (if old.is_none() { 1 } else { al_wrap((old + 1)) }))
            }
        } else {
            a1
        };
        xa_air_opt_ll_cnt_blks(blocks, al_wrap((b + 1)), nb, a2)
    }
}

pub fn xa_air_opt_ll_cnt_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_air_opt_ll_cnt_fns(tail(fns), xa_air_opt_ll_cnt_blks(blks, 0, blks.len(), acc))
    }
}

// local
fn xa_air_opt_ll_one_lh_p(blocks: Vec<Val>, b: i64, nb: i64, cnt: i64) -> Val {
    if (cnt > 1) {
        None
    } else if (b >= nb) {
        true
    } else {
        xa_air_opt_ll_one_lh_p(blocks, al_wrap((b + 1)), nb, if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
            al_wrap((cnt + 1))
        } else {
            cnt
        })
    }
}

/// Collects eligible tiny pure leaf-loop callees (`<= 8` blocks, `<= 16` insts, e.g. `memq`, `list-len-loop`,
/// `find-bs-before`, `scan-fixnum`, `all-digits`). Returns map `fname -> (fn . ninsts)`.
// local
fn xa_air_opt_ll_build_cands(fns: Val, data_kinds: Val, cnts: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let attrs = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let sites = {
            let c = cnts.get(nm);
            if c.is_none() {
                0
            } else {
                c
            }
        };
        let size_p = al_or(xa_air_v_has_attr_p(attrs, "opt-size"), || xa_air_v_has_attr_p(attrs, "wasm-compact"));
        let single_p = (
            (sites == 1) &&
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export")))))
            )
        );
        let vec_ok = if al_truthy(&(single_p)) {
            (data_kinds.get(sym("keep-frames")).is_none() && (!al_truthy(&(size_p))))
        } else {
            None
        };
        let ok0 = if al_truthy(&(xa_air_opt_licm_tag_p(attrs, "loop-opt"))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-body"))))) {
                if (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) {
                    if (xa_air_fn_caps(fn_) == 0) {
                        if (xa_list_len(xa_air_fn_rets(fn_)) == 1) {
                            if (nb >= 2) {
                                if (nb <= (if (al_truthy(&(single_p)) && al_truthy(&(vec_ok))) { 14 } else { 8 })) {
                                    if al_truthy(&((if al_truthy(&(size_p)) { (sites == 1) } else { (sites >= 1) }))) {
                                        if (xa_list_len(xa_air_blk_params(blocks[0])) == xa_list_len(xa_air_fn_params(fn_))) {
                                            if al_truthy(&(xa_air_opt_ll_one_lh_p(blocks, 0, nb, 0))) {
                                                (!(al_truthy(&(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn_))))))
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
        let ni = if al_truthy(&(ok0)) {
            xa_air_opt_ll_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), map_put(data_kinds, sym("trap-ok"), true), nm, vec_ok, 0, 0, (if al_truthy(&(single_p)) { (if al_truthy(&(vec_ok)) { 32 } else { 24 }) } else { 16 }))
        } else {
            -1
        };
        xa_air_opt_ll_build_cands(tail(fns), data_kinds, cnts, (if (ni >= 0) { map_put(acc, nm, cons(fn_, ni)) } else { acc }))
    }
}

/// Returns proven facts of call-site argument `opnd` in `caller`: `valtbl` facts plus `h.const` / `imm-i` fixnum fact.
// local
fn xa_air_opt_ll_arg_facts(opnd: Val, valtbl: Val, blocks: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(opnd)))) {
            vec!["fix"]
        } else {
            None
        }
    } else if al_eq(tg, sym("imm-nil")) {
        vec![vec!["tag", 7]]
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(opnd);
        let ve = xa_air_v_val_entry(vn, valtbl);
        let fs = (if ve.is_none() { None } else { nth(2, ve) });
        let b = (if ve.is_none() { -1 } else { nth(3, ve) });
        let idx = (if ve.is_none() { -1 } else { nth(4, ve) });
        if (numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0)) {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
            let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
            let as_ = xa_air_inst_args(ins);
            let pf = (if ((op == "call.rt") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) { {
                let rn = xa_air_v_op_arg1(head(as_)).to_string();
                if ((rn == "rt_b_bytes_find_byte") ||
                    (rn == "rt_b_bytes_skip_ws") ||
                    (rn == "rt_b_bytes_scan_atom") ||
                    (rn == "rt_b_bytes_find_json_special")) {
                    "fix"
                } else if ((rn == "rt_fbip_f64_vec_set") || (rn == "rt_b_f64_vec_set")) {
                    vec!["kind", "f64-vec"]
                } else if ((rn == "rt_fbip_f32_vec_set") || (rn == "rt_b_f32_vec_set")) {
                    vec!["kind", "f32-vec"]
                } else if ((rn == "rt_fbip_i64_vec_set") || (rn == "rt_b_i64_vec_set")) {
                    vec!["kind", "i64-vec"]
                } else if ((rn == "rt_fbip_i32_vec_set") || (rn == "rt_b_i32_vec_set")) {
                    vec!["kind", "i32-vec"]
                } else if ((rn == "rt_fbip_u8_vec_set") || (rn == "rt_b_u8_vec_set")) {
                    vec!["kind", "u8-vec"]
                } else {
                    xa_air_opt_h_def_proven_fact(op, as_)
                }
            } } else { (if ((op == "h.const") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))))) { vec!["range", xa_air_v_op_arg1(head(as_)), xa_air_v_op_arg1(head(as_))] } else { (if ((op == "l.fix.word") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(as_))))) &&
                ((xa_air_v_op_arg1(head(as_)) & 7) == 0) &&
                al_truthy(&(xa_air_l_fixnum_fits(al_div(xa_air_v_op_arg1(head(as_)), 8))))) { {
                let kv = al_div(xa_air_v_op_arg1(head(as_)), 8);
                vec!["range", kv, kv]
            } } else { (if ((op == "l.fix.word") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                al_truthy(&(xa_air_opt_r16_fixword_i32_p(xa_air_v_op_arg1(head(as_)), valtbl, blocks)))) { vec!["range", -2147483648, 2147483647] } else { (if al_truthy(&(xa_air_opt_r16_fixword_tag0_p(ins))) { "fix" } else { xa_air_opt_h_def_proven_fact(op, as_) }) }) }) }) });
            let fs1 = (if pf.is_none() { fs } else { xa_air_opt_facts_add(fs, pf) });
            if (pairp(pf) && (head(pf) == "range")) {
                xa_air_opt_facts_add(fs1, "fix")
            } else {
                fs1
            }
        } else {
            fs
        }
    } else {
        None
    }
}

pub fn xa_air_opt_ll_facts_cover_p(need: Val, have: Val) -> Val {
    if need.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_licm_facts_sub_p(vec![head(need)], have))) {
        xa_air_opt_ll_facts_cover_p(tail(need), have)
    } else if (pairp(head(need)) &&
        (head(head(need)).to_string() == "range") &&
        (xa_list_len(head(need)) == 3)) {
        let hr = xa_air_opt_bw_range_fact(have);
        if ((!hr.is_none()) && (nth(1, head(need)) <= head(hr)) && (tail(hr) <= nth(2, head(need)))) {
            xa_air_opt_ll_facts_cover_p(tail(need), have)
        } else {
            None
        }
    } else {
        None
    }
}

pub fn xa_air_opt_ll_args_ok_p(cargs: Val, cparams: Val, valtbl: Val, blocks: Val) -> Val {
    if (cargs.is_none() && cparams.is_none()) {
        true
    } else if (cargs.is_none() || cparams.is_none()) {
        None
    } else {
        let a = head(cargs);
        let p = head(cparams);
        let aty = xa_air_v_op_type(a, valtbl);
        let pfs = xa_air_v_param_facts(p);
        if ((!aty.is_none()) &&
            al_truthy(&(xa_air_type_eq_p(aty, xa_air_v_param_type(p)))) &&
            (pfs.is_none() ||
                al_truthy(&(xa_air_opt_ll_facts_cover_p(pfs, xa_air_opt_ll_arg_facts(a, valtbl, blocks)))))) {
            xa_air_opt_ll_args_ok_p(tail(cargs), tail(cparams), valtbl, blocks)
        } else {
            None
        }
    }
}

// local
fn xa_air_opt_ll_rets_cover_p(cblocks: Vec<Val>, b: i64, nb: i64, cvaltbl: Val, need_facts: Val) -> Val {
    if (need_facts.is_none() || (b >= nb)) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(cblocks, b));
        if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "ret")) {
            if al_truthy(&(xa_air_opt_ll_facts_cover_p(need_facts, xa_air_opt_ll_arg_facts(head(xa_air_term_args(tm)), cvaltbl, cblocks)))) {
                xa_air_opt_ll_rets_cover_p(cblocks, al_wrap((b + 1)), nb, cvaltbl, need_facts)
            } else {
                None
            }
        } else {
            xa_air_opt_ll_rets_cover_p(cblocks, al_wrap((b + 1)), nb, cvaltbl, need_facts)
        }
    }
}

/// Picks a fresh `ll<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
// local
fn xa_air_opt_ll_find_free(k: i64, used_m: Val) -> Val {
    let pfx = concat("ll", k.to_string(), "#");
    if used_m.contains_key(pfx) {
        xa_air_opt_ll_find_free(al_wrap((k + 1)), used_m)
    } else {
        pfx
    }
}

pub fn xa_air_opt_ll_pick_pfx(k: i64, blkidx: Val, valtbl: Val) -> Val {
    xa_air_opt_ll_find_free(k, xa_air_r5_ll_used_pfx(valtbl, xa_air_r5_ll_used_pfx(blkidx, HashMap::new())))
}

/// Builds `(vren . bren)` renaming maps for cloning every block, block param, and instruction dst of `cblocks`.
pub fn xa_air_opt_ll_ren_maps(cblocks: Vec<Val>, b: i64, nb: i64, pfx: Val, vren: Val, bren: Val) -> Val {
    if (b >= nb) {
        cons(vren, bren)
    } else {
        let blk = al_vec_ref(cblocks, b);
        let v1 = xa_air_opt_ll_ren_ps(xa_air_blk_params(blk), pfx, vren);
        let v2 = xa_air_opt_ll_ren_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pfx, v1);
        xa_air_opt_ll_ren_maps(cblocks, al_wrap((b + 1)), nb, pfx, v2, map_put(bren, xa_air_blk_name(blk), concat(pfx, xa_air_blk_name(blk))))
    }
}

// local
fn xa_air_opt_ll_ren_ps(ps: Val, pfx: Val, vren: Val) -> Val {
    if ps.is_none() {
        vren
    } else {
        let nm = head(head(ps));
        xa_air_opt_ll_ren_ps(tail(ps), pfx, map_put(vren, nm, vec![sym("var"), concat(pfx, nm)]))
    }
}

// local
fn xa_air_opt_ll_ren_is(insts: Vec<Val>, i: i64, n: i64, pfx: Val, vren: Val) -> Val {
    if (i >= n) {
        vren
    } else {
        xa_air_opt_ll_ren_is(insts, al_wrap((i + 1)), n, pfx, xa_air_opt_ll_ren_ps(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, vren))
    }
}

/// Materializes any non-var `val` argument in `cargs` as an `h.const` temp; returns `(arg-ops . const-insts)`.
pub fn xa_air_opt_ll_prep_args(cargs: Val, cparams: Val, pfx: Val, j: i64, src: Val, ops_acc: Val, ins_acc: Val) -> Val {
    if cargs.is_none() {
        cons(reverse(ops_acc), reverse(ins_acc))
    } else {
        let a = head(cargs);
        let pty = xa_air_v_param_type(head(cparams)).to_string();
        if ((!al_truthy(&(xa_air_opt_licm_var_p(a)))) && (pty == "val")) {
            let tn = concat(pfx, "a", j.to_string());
            let pf = xa_air_opt_h_def_proven_fact("h.const", vec![a]);
            let ci = xa_air_mk_inst(
                vec![vec![tn, "val"]],
                "h.const",
                vec![a],
                (if pf.is_none() { None } else { vec![pf] }),
                src,
                None
            );
            xa_air_opt_ll_prep_args(tail(cargs), tail(cparams), pfx, al_wrap((j + 1)), src, cons(vec![sym("var"), tn], ops_acc), cons(ci, ins_acc))
        } else {
            xa_air_opt_ll_prep_args(tail(cargs), tail(cparams), pfx, al_wrap((j + 1)), src, cons(a, ops_acc), ins_acc)
        }
    }
}

/// Clones callee blocks `b..nb-1`, rewriting `ret r0` to `jump (post-name r0)` when `post-name` is non-empty.
// local
fn xa_air_opt_ll_clone_blks(cblocks: Vec<Val>, b: i64, nb: i64, vren: Val, bren: Val, post_name: Val, call_src: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(cblocks, b);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
        let tsrc = {
            let s = xa_air_term_src(tm);
            if s.is_none() {
                call_src
            } else {
                s
            }
        };
        let ntm = if ((top == "ret") && (post_name.len() > 0)) {
            {
                let rv = xa_air_opt_bw_ren_op(head(xa_air_term_args(tm)), vren, bren);
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), post_name, vec![rv]]], tsrc, None)
            }
        } else {
            xa_air_opt_bw_ren_term(tm, vren, bren, "", None)
        };
        let nblk = xa_air_mk_blk(
            -1,
            bren.get(xa_air_blk_name(blk)),
            xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
            xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, vren, bren, None),
            ntm,
            xa_air_blk_attrs(blk)
        );
        xa_air_opt_ll_clone_blks(cblocks, al_wrap((b + 1)), nb, vren, bren, post_name, call_src, cons(nblk, acc))
    }
}

/// Copies instructions `insts[i..end)` into a fresh vector.
// local
fn xa_air_opt_ll_vec_slice(insts: Vec<Val>, i: i64, end: i64, acc: Val) -> Val {
    if (i >= end) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_ll_vec_slice(insts, al_wrap((i + 1)), end, cons(al_vec_ref(insts, i), acc))
    }
}

/// Updates `fn`'s effect mask to cover inlined cyclic callee `cfn` (including cycle `div` bit 64 unless `fn` is `total`).
pub fn xa_air_opt_ll_merge_eff(fn_: Val, cfn: Val) -> Val {
    let fe = {
        let e = xa_air_fn_effects(fn_);
        if numberp(e) {
            e
        } else {
            0
        }
    };
    let ce = {
        let e = xa_air_fn_effects(cfn);
        if numberp(e) {
            e
        } else {
            0
        }
    };
    let dv = (if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "total"))) { 0 } else { 64 });
    let ne = (fe | (ce | dv));
    if (ne == fe) {
        fn_
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            ne,
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            xa_air_fn_attrs(fn_)
        )
    }
}

/// Enforce effect-mask subsumption when inlining a callee with write/alloc/move/hp bits (bits 2|4|8|16 = 30):
/// every effect bit of `cfn` must already be present in the caller's effect mask `ceff` (which also runs `ll-merge-eff`).
// local
fn xa_air_opt_ll_eff_ok_p(cfn: Val, ceff: i64) -> Val {
    let e = {
        let v = xa_air_fn_effects(cfn);
        if numberp(v) {
            v
        } else {
            0
        }
    };
    (((e & 30) == 0) || ((e & ceff) == e))
}

/// Finds the first eligible leaf-loop call or tailcall in block `b`'s instructions/terminator.
/// Returns `('call b idx callee-fn ninsts)` or `('tc b -1 callee-fn ninsts)` or nil.
// local
fn xa_air_opt_ll_find_in_blk(b: i64, caller_nm: Val, caller_rets: Val, ceff: i64, blocks: Vec<Val>, valtbl: Val, cands: Val, budget: i64, nb: i64, max_nb: i64) -> Val {
    let blk = al_vec_ref(blocks, b);
    let insts = xa_air_blk_insts(blk);
    let hit = xa_air_opt_ll_find_inst(insts, 0, insts.len(), b, caller_nm, ceff, blocks, valtbl, cands, budget, nb, max_nb);
    if (!hit.is_none()) {
        hit
    } else {
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() || (!xa_air_term_attrs(tm).is_none())) {
            None
        } else {
            let top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
            let tas = xa_air_term_args(tm);
            if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(tas) &&
                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) {
                let cnm = xa_air_v_op_arg1(head(tas)).to_string();
                let cent = (if (cnm == caller_nm) { None } else { cands.get(cnm) });
                if ((!cent.is_none()) &&
                    (tail(cent) <= budget) &&
                    al_truthy(&(xa_air_opt_ll_eff_ok_p(head(cent), ceff))) &&
                    (al_wrap((nb + xa_air_fn_blocks(head(cent)).len())) <= max_nb) &&
                    (caller_rets == xa_air_fn_rets(head(cent))) &&
                    al_truthy(&(xa_air_opt_ll_args_ok_p(tail(tas), xa_air_fn_params(head(cent)), valtbl, blocks)))) {
                    vec![sym("tc"), b, -1, head(cent), tail(cent)]
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Scans `insts[i..n)` of block `b` for an eligible leaf-loop `call`/`call.u`.
// local
fn xa_air_opt_ll_find_inst(insts: Vec<Val>, i: i64, n: i64, b: i64, caller_nm: Val, ceff: i64, blocks: Vec<Val>, valtbl: Val, cands: Val, budget: i64, nb: i64, max_nb: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_get_attr(xa_air_inst_attrs(ins), "abi")).is_none() &&
            al_truthy(&(xa_air_ipa_call_ok_p(ins, valtbl)))) {
            let cnm = xa_air_v_op_arg1(head(as_)).to_string();
            let cent = (if (cnm == caller_nm) { None } else { cands.get(cnm) });
            let cfn = (if cent.is_none() { None } else { head(cent) });
            let cblks = (if cfn.is_none() { None } else { xa_air_fn_blocks(cfn) });
            if ((!cfn.is_none()) &&
                (tail(cent) <= budget) &&
                al_truthy(&(xa_air_opt_ll_eff_ok_p(cfn, ceff))) &&
                (al_wrap((nb + al_wrap((cblks.len() + 1)))) <= max_nb) &&
                al_truthy(&(xa_air_opt_h_inline_dsts_match_p(ds, xa_air_fn_rets(cfn)))) &&
                al_truthy(&(xa_air_opt_ll_params_ok_p(vec![vec![xa_air_v_dst_name(head(ds)), xa_air_v_dst_type(head(ds)), xa_air_inst_facts(ins)]]))) &&
                al_truthy(&(xa_air_opt_ll_args_ok_p(tail(as_), xa_air_fn_params(cfn), valtbl, blocks))) &&
                al_truthy(&(xa_air_r19ll_rets_cover_p(cfn, cblks, tail(as_), valtbl, blocks, xa_air_inst_facts(ins))))) {
                vec![sym("call"), b, i, cfn, tail(cent)]
            } else {
                xa_air_opt_ll_find_inst(insts, al_wrap((i + 1)), n, b, caller_nm, ceff, blocks, valtbl, cands, budget, nb, max_nb)
            }
        } else {
            xa_air_opt_ll_find_inst(insts, al_wrap((i + 1)), n, b, caller_nm, ceff, blocks, valtbl, cands, budget, nb, max_nb)
        }
    }
}

/// Finds the first eligible leaf-loop call site across blocks `b..nb-1` with explicit max-nb cap.
pub fn xa_air_opt_ll_find_site_ex(b: i64, nb: i64, caller_nm: Val, caller_rets: Val, ceff: i64, blocks: Vec<Val>, valtbl: Val, cands: Val, budget: i64, max_nb: i64, hot_only_p: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let hit = if (al_truthy(&(hot_only_p)) &&
                al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold")))) {
            None
        } else {
            xa_air_opt_ll_find_in_blk(b, caller_nm, caller_rets, ceff, blocks, valtbl, cands, budget, nb, max_nb)
        };
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_opt_ll_find_site_ex(al_wrap((b + 1)), nb, caller_nm, caller_rets, ceff, blocks, valtbl, cands, budget, max_nb, hot_only_p)
        }
    }
}

/// Inserts `extra` blocks right after block `b` (replacing `blocks[b]` with `new-b`), preserving hot block layout.
pub fn xa_air_opt_ll_splice_blks(blocks: Vec<Val>, i: i64, nb: i64, b: i64, new_b: Val, extra: Val, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else if (i == b) {
        xa_air_opt_ll_splice_blks(blocks, al_wrap((i + 1)), nb, b, new_b, extra, xa_air_opt_bw_rev_onto(extra, cons(new_b, acc)))
    } else {
        xa_air_opt_ll_splice_blks(blocks, al_wrap((i + 1)), nb, b, new_b, extra, cons(al_vec_ref(blocks, i), acc))
    }
}

/// Applies one leaf-loop inline site `hit` to `fn` and returns the rebuilt function.
pub fn xa_air_opt_ll_apply_pub(fn_: Val, hit: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let valtbl = xa_air_fn_valtbl(fn_);
    let kind = nth(0, hit);
    let b = nth(1, hit);
    let k = nth(2, hit);
    let cfn = nth(3, hit);
    let cblocks = xa_air_fn_blocks(cfn);
    let cnb = cblocks.len();
    let blk = al_vec_ref(blocks, b);
    let insts = xa_air_blk_insts(blk);
    let pfx = xa_air_opt_ll_pick_pfx(0, blkidx, valtbl);
    let rm = xa_air_opt_ll_ren_maps(cblocks, 0, cnb, pfx, HashMap::new(), HashMap::new());
    let vren = head(rm);
    let bren = tail(rm);
    let centry = bren.get(xa_air_blk_name(cblocks[0]));
    if al_eq(kind, sym("tc")) {
        let tm = xa_air_blk_term(blk);
        let tsrc = xa_air_term_src(tm);
        let pa = xa_air_opt_ll_prep_args(tail(xa_air_term_args(tm)), xa_air_fn_params(cfn), pfx, 0, tsrc, None, None);
        let ninsts = if tail(pa).is_none() {
            insts
        } else {
            xa_air_opt_licm_vec_append(insts, 0, insts.len(), tail(pa), None)
        };
        let ntm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), centry, head(pa)]], tsrc, None);
        let nblk = xa_air_mk_blk(-1, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk));
        let cblks = xa_air_opt_ll_clone_blks(cblocks, 0, cnb, vren, bren, "", tsrc, None);
        xa_air_opt_ll_merge_eff(xa_air_opt_rebuild_fn(fn_, xa_air_opt_ll_splice_blks(blocks, 0, nb, b, nblk, cblks, None)), cfn)
    } else {
        let ins = al_vec_ref(insts, k);
        let csrc = xa_air_inst_src(ins);
        let d0 = head(xa_air_inst_dsts(ins));
        let dfacts = xa_air_inst_facts(ins);
        let pdef = if dfacts.is_none() {
            vec![xa_air_v_dst_name(d0), xa_air_v_dst_type(d0)]
        } else {
            vec![xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), dfacts]
        };
        let pa = xa_air_opt_ll_prep_args(tail(xa_air_inst_args(ins)), xa_air_fn_params(cfn), pfx, 0, csrc, None, None);
        let pre0 = xa_air_opt_ll_vec_slice(insts, 0, k, None);
        let prei = if tail(pa).is_none() {
            pre0
        } else {
            xa_air_opt_licm_vec_append(pre0, 0, pre0.len(), tail(pa), None)
        };
        let post_nm = concat(pfx, "post");
        let pre_blk = xa_air_mk_blk(
            -1,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            prei,
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), centry, head(pa)]], csrc, None),
            xa_air_blk_attrs(blk)
        );
        let post_blk = xa_air_mk_blk(
            -1,
            post_nm,
            vec![pdef],
            xa_air_opt_ll_vec_slice(insts, al_wrap((k + 1)), insts.len(), None),
            xa_air_blk_term(blk),
            None
        );
        let cblks = xa_air_opt_ll_clone_blks(cblocks, 0, cnb, vren, bren, post_nm, csrc, None);
        xa_air_opt_ll_merge_eff(xa_air_opt_rebuild_fn(
            fn_,
            xa_air_opt_ll_splice_blks(blocks, 0, nb, b, pre_blk, xa_append_fast(cblks, vec![post_blk]), None)
        ), cfn)
    }
}

pub fn xa_air_opt_ll_fn_loop(fn_: Val, cands: Val, rem: i64, budget: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let ceff = {
        let v = xa_air_fn_effects(fn_);
        if numberp(v) {
            v
        } else {
            0
        }
    };
    if ((rem <= 0) || (budget <= 0) || (nb > 190)) {
        fn_
    } else {
        let hit = xa_air_opt_ll_find_site_ex(0, nb, xa_air_fn_name(fn_), xa_air_fn_rets(fn_), ceff, blocks, xa_air_fn_valtbl(fn_), cands, budget, 220, None);
        if hit.is_none() {
            fn_
        } else {
            xa_air_opt_ll_fn_loop(xa_air_opt_ll_apply_pub(fn_, hit), cands, al_wrap((rem - 1)), al_wrap((budget - nth(4, hit))))
        }
    }
}

pub fn xa_air_opt_ll_map_fns(fns: Val, cands: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let attrs = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nfn = if (al_truthy(&(xa_air_opt_licm_tag_p(attrs, "loop-opt"))) &&
                (!al_truthy(&(xa_air_ipa_top_init_p(fn_)))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-body"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "pure"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noalloc"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "total"))))) &&
                (!(al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, blocks.len())))))) {
            xa_air_opt_ll_fn_loop(fn_, cands, 8, 140)
        } else {
            fn_
        };
        xa_air_opt_ll_map_fns(tail(fns), cands, cons(nfn, acc))
    }
}

/// Count direct calls across live functions (including any closure/fn-ref `imm-sym` referenced function!).
// local
fn xa_air_opt_ll_cnt_live_fns(fns: Val, ref_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let live = if ref_m.contains_key(nm) {
            true
        } else {
            al_or(
                xa_air_v_has_attr_p(at, "entry"),
                || al_or(
                    xa_air_v_has_attr_p(at, "ffi-export"),
                    || (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "mod-local"))))) &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "closed-world")))))
                    )
                )
            )
        };
        xa_air_opt_ll_cnt_live_fns(tail(fns), ref_m, if al_truthy(&(live)) {
            {
                let blks = xa_air_fn_blocks(fn_);
                xa_air_opt_ll_cnt_blks(blks, 0, blks.len(), acc)
            }
        } else {
            acc
        })
    }
}

// local
fn xa_air_opt_ll_round(fns: Val, data_kinds: Val) -> Val {
    let ref_m = xa_air_r7m_ref_fns(fns, HashMap::new());
    let cnts = xa_air_opt_ll_cnt_live_fns(fns, ref_m, HashMap::new());
    let cands = xa_air_opt_ll_build_cands(fns, data_kinds, cnts, HashMap::new());
    if (cands.len() == 0) {
        fns
    } else {
        xa_air_opt_ll_map_fns(fns, cands, None)
    }
}

pub fn xa_air_opt_h_inline_leaf_loops_fns(fns: Val, data_kinds: Val) -> Val {
    let f1 = xa_air_opt_ll_round(fns, data_kinds);
    let f2 = (if al_eq(f1, fns) { fns } else { xa_air_opt_ll_round(f1, data_kinds) });
    xa_air_opt_h_fuse_mutual_tc_fns(f2, data_kinds)
}

/// Recognizes a plain scalar instruction whose only destination is the requested SSA name.
// local
fn xa_air_opt_l_guard_def_p(ins: Val, name: Val, op: Val, ty: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    (
        pairp(ds) &&
        (
            tail(ds).is_none() &&
            (
                (xa_air_v_dst_name(head(ds)) == name) &&
                (
                    (xa_air_v_dst_type(head(ds)) == ty) &&
                    (
                        (xa_air_inst_op(ins) == op) &&
                        (xa_air_inst_facts(ins).is_none() && xa_air_inst_attrs(ins).is_none())
                    )
                )
            )
        )
    )
}

/// Hoist `word & 7 == 1` past `word == 7`, moving the original nil comparison only when its old terminator is the sole user.
// local
fn xa_air_opt_l_pair_first_rewrite(b: Val, p: Val, pi: Val, pn: Val, pa: Val, n: Val, s: Val, si: Val, st: Val, blocks: Val, blkidx: Val, valtbl: Val, nil_test: Val) -> Val {
    let sn = si.len();
    let ma = al_at(si, al_wrap((sn - 2)));
    let te = al_at(si, al_wrap((sn - 1)));
    let sa = xa_air_term_args(st);
    let m = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(ma));
    let c = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(te));
    let err = nth(2, sa);
    let err_id = blkidx.get(xa_air_v_op_arg1(err));
    if (pairp(m) &&
        (tail(m) == 7) &&
        pairp(c) &&
        (tail(c) == 1) &&
        al_truthy(&(if (sn == 2) {
            (head(m) == head(n))
        } else {
            {
                let v = al_at(si, 0);
                let pv = al_at(pi, al_wrap((pn - 2)));
                if al_truthy(&(xa_air_opt_l_guard_def_p(v, head(m), "l.val.bits", "i64"))) {
                    if al_truthy(&(xa_air_opt_l_guard_def_p(pv, head(n), "l.val.bits", "i64"))) {
                        (xa_air_inst_args(v) == xa_air_inst_args(pv))
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        })) &&
        (xa_air_v_val_type(head(n), valtbl) == "i64") &&
        al_truthy(&(xa_air_opt_l_guard_def_p(ma, head(c), "l.and", "i64"))) &&
        al_eq(xa_air_v_op_tag(head(sa)), sym("var")) &&
        al_truthy(&(xa_air_opt_l_guard_def_p(te, xa_air_v_op_arg1(head(sa)), "l.eq", "b1"))) &&
        (!err_id.is_none()) &&
        (err_id > 0) &&
        (!(err_id == b)) &&
        (!(xa_air_v_op_arg1(nth(1, sa)) == xa_air_v_op_arg1(err))) &&
        al_truthy(&({
            let eb = al_at(blocks, err_id);
            (
                (xa_air_blk_insts(eb).len() == 0) &&
                (
                    (xa_air_term_op(xa_air_blk_term(eb)) == "trap") &&
                    (xa_air_term_args(xa_air_blk_term(eb)) == vec![vec![sym("imm-sym"), "pair"]])
                )
            )
        })) &&
        al_truthy(&({
            let name = xa_air_v_op_arg1(head(pa));
            ((xa_air_opt_l_fd_count_want(
                blocks,
                0,
                blocks.len(),
                map_put(HashMap::new(), name, true),
                HashMap::new()
            )).get(name) == 1)
        }))) {
        let src = xa_air_term_src(st);
        let si1 = vec![nil_test];
        let pi1 = xa_air_list_to_vec(reverse(xa_air_opt_vec_to_rev_list(si, 0, sn, xa_air_opt_vec_to_rev_list(pi, 0, al_wrap((pn - 1)), None))));
        let pt1 = xa_air_mk_term("br", vec![head(sa), nth(1, sa), nth(2, pa)], src, None);
        let st1 = xa_air_mk_term("br", vec![head(pa), nth(1, pa), err], src, None);
        let p1 = xa_air_mk_blk(b, xa_air_blk_name(p), xa_air_blk_params(p), pi1, pt1, xa_air_blk_attrs(p));
        let s1 = xa_air_mk_blk(xa_air_blk_id(s), xa_air_blk_name(s), None, si1, st1, vec!["cold"]);
        vec![p1, xa_air_blk_id(s), s1]
    } else {
        None
    }
}

/// Checks whether loop-header block `b` matches a nil-first list loop and returns `(p1 sid s1)` or nil.
// local
fn xa_air_opt_l_pair_first_blk(b: Val, blocks: Val, blkidx: Val, in_cnt: Val, valtbl: Val) -> Val {
    let p = al_at(blocks, b);
    let pi = xa_air_blk_insts(p);
    let pn = pi.len();
    let pt = xa_air_blk_term(p);
    if ((pn >= 2) &&
        (xa_air_term_op(pt) == "br") &&
        xa_air_term_attrs(pt).is_none() &&
        al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(p), "loop-header")))) {
        let pa = xa_air_term_args(pt);
        let nil_test = al_at(pi, al_wrap((pn - 1)));
        let n = if (al_eq(xa_air_v_op_tag(head(pa)), sym("var")) &&
                al_truthy(&(xa_air_opt_l_guard_def_p(nil_test, xa_air_v_op_arg1(head(pa)), "l.eq", "b1")))) {
            xa_air_opt_l_kgf_var_imm(xa_air_inst_args(nil_test))
        } else {
            None
        };
        let second = nth(2, pa);
        let sid = if (pairp(n) &&
                (tail(n) == 7) &&
                xa_air_v_op_arg2(second).is_none() &&
                (!(xa_air_v_op_arg1(nth(1, pa)) == xa_air_v_op_arg1(second)))) {
            blkidx.get(xa_air_v_op_arg1(second))
        } else {
            None
        };
        if ((!sid.is_none()) && (sid > 0) && (!(sid == b)) && (in_cnt.get(sid) == 1)) {
            let s = al_at(blocks, sid);
            let si = xa_air_blk_insts(s);
            let st = xa_air_blk_term(s);
            if (((si.len() == 2) || (si.len() == 3)) &&
                xa_air_blk_params(s).is_none() &&
                xa_air_blk_attrs(s).is_none() &&
                (xa_air_term_op(st) == "br") &&
                xa_air_term_attrs(st).is_none()) {
                xa_air_opt_l_pair_first_rewrite(b, p, pi, pn, pa, n, s, si, st, blocks, blkidx, valtbl, nil_test)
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

/// Loops over all blocks `b..nb-1` collecting disjoint pair-first loop-header rewrites into `acc`.
// local
fn xa_air_opt_l_pair_first_loop(b: Val, nb: Val, blocks: Val, blkidx: Val, in_cnt: Val, valtbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        if (acc.len() == 0) {
            None
        } else {
            acc
        }
    } else {
        let r = if acc.contains_key(b) {
            None
        } else {
            xa_air_opt_l_pair_first_blk(b, blocks, blkidx, in_cnt, valtbl)
        };
        xa_air_opt_l_pair_first_loop(al_wrap((b + 1)), nb, blocks, blkidx, in_cnt, valtbl, if ((!r.is_none()) && (!(acc.contains_key(nth(1, r))))) {
            map_put(map_put(acc, b, nth(0, r)), nth(1, r), nth(2, r))
        } else {
            acc
        })
    }
}

/// Public entry flipping every eligible nil-first list loop header in `blocks` to pair-first.
pub fn xa_air_opt_l_pair_first(blocks: Val, blkidx: Val, in_cnt: Val, valtbl: Val) -> Val {
    xa_air_opt_l_pair_first_loop(0, blocks.len(), blocks, blkidx, in_cnt, valtbl, HashMap::new())
}

/// Builds `var-name -> (blk-id . inst)` for every single-result instruction across blocks `b..nb-1`.
// local
fn xa_air_opt_sb_defs_is(insts: Vec<Val>, i: i64, n: i64, b: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        xa_air_opt_sb_defs_is(insts, al_wrap((i + 1)), n, b, if (pairp(ds) && tail(ds).is_none()) {
            map_put(acc, xa_air_v_dst_name(head(ds)), cons(b, ins))
        } else {
            acc
        })
    }
}

/// Walks blocks `b..nb-1` collecting single-result instruction definitions.
// local
fn xa_air_opt_sb_defs_bs(blocks: Vec<Val>, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_sb_defs_bs(blocks, al_wrap((b + 1)), nb, xa_air_opt_sb_defs_is(insts, 0, insts.len(), b, acc))
    }
}

/// True when `ln` is `(l.load (type i64) (var s-nm) (i 6))`.
// local
fn xa_air_opt_sb_str_len_p(ln: Val, s_nm: Val, def_m: Val) -> Val {
    let e = def_m.get(ln);
    if e.is_none() {
        None
    } else {
        let ins = tail(e);
        let as_ = xa_air_inst_args(ins);
        if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.load") {
            if (xa_list_len(as_) == 3) {
                if pairp(nth(0, as_)) {
                    if al_eq(head(nth(0, as_)), sym("imm-type")) {
                        if ((nth(1, nth(0, as_))).to_string() == "i64") {
                            if al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) {
                                ((nth(1, nth(1, as_)) == s_nm) && (xa_air_opt_loop_imm(nth(2, as_)) == 6))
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
}

/// True when `cn` is `(l.ult (var idx-nm) (var len-nm))` against `s-nm`'s length.
// local
fn xa_air_opt_sb_ult_len_p(cn: Val, idx_nm: Val, s_nm: Val, def_m: Val) -> Val {
    let e = def_m.get(cn);
    if e.is_none() {
        None
    } else {
        let ins = tail(e);
        let as_ = xa_air_inst_args(ins);
        if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.ult") {
            if (xa_list_len(as_) == 2) {
                if al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) {
                    if (nth(1, nth(0, as_)) == idx_nm) {
                        if al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) {
                            xa_air_opt_sb_str_len_p(nth(1, nth(1, as_)), s_nm, def_m)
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

/// True when `cn` is `(l.eq (l.and (var bits-nm) (i 7)) (i 0))`.
// local
fn xa_air_opt_sb_fix_chk_p(cn: Val, bits_nm: Val, def_m: Val) -> Val {
    let e = def_m.get(cn);
    if e.is_none() {
        None
    } else {
        let ins = tail(e);
        let as_ = xa_air_inst_args(ins);
        if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.eq") {
            if (xa_list_len(as_) == 2) {
                if al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) {
                    if (xa_air_opt_loop_imm(nth(1, as_)) == 0) {
                        {
                            let me = def_m.get(nth(1, nth(0, as_)));
                            if (!me.is_none()) {
                                if (xa_air_opt_licm_opstr(xa_air_inst_op(tail(me))) == "l.and") {
                                    {
                                        let mas = xa_air_inst_args(tail(me));
                                        if (xa_list_len(mas) == 2) {
                                            if al_truthy(&(xa_air_opt_licm_var_p(nth(0, mas)))) {
                                                ((nth(1, nth(0, mas)) == bits_nm) && (xa_air_opt_loop_imm(nth(1, mas)) == 7))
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

/// True when `b` is strictly dominated by the true arm of a `br` satisfying `kind` (`'ult` or `'fix`).
// local
fn xa_air_opt_sb_dom_true_p(b: i64, blocks: Vec<Val>, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, kind: Val, a: Val, b_arg: Val, steps: i64) -> Val {
    let p = idom.get(b);
    if (p.is_none() || (p == b) || (steps <= 0)) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, p));
        let hit = if (!tm.is_none()) {
            if (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") {
                if (preds_m.get(b) == vec![p]) {
                    {
                        let tas = xa_air_term_args(tm);
                        let c = nth(0, tas);
                        let tr = nth(1, tas);
                        let fr = nth(2, tas);
                        if al_truthy(&(xa_air_opt_licm_var_p(c))) {
                            if al_truthy(&(xa_air_opt_loop_ref_p(tr))) {
                                if al_truthy(&(xa_air_opt_loop_ref_p(fr))) {
                                    if (blkidx.get(nth(1, tr)) == b) {
                                        if (!(blkidx.get(nth(1, fr)) == b)) {
                                            if al_eq(kind, sym("ult")) {
                                                xa_air_opt_sb_ult_len_p(nth(1, c), a, b_arg, def_m)
                                            } else {
                                                xa_air_opt_sb_fix_chk_p(nth(1, c), a, def_m)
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
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(hit)) {
            true
        } else {
            xa_air_opt_sb_dom_true_p(p, blocks, blkidx, preds_m, idom, def_m, kind, a, b_arg, al_wrap((steps - 1)))
        }
    }
}

/// True when `vn` is proven a fixnum at block `b`.
// local
fn xa_air_opt_sb_proven_fix_p(vn: Val, bits_nm: Val, b: i64, blocks: Vec<Val>, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, valtbl: Val) -> Val {
    al_or(
        xa_air_v_has_fact_p(xa_air_opt_licm_facts_of(vn, valtbl), "fix"),
        || xa_air_opt_sb_dom_true_p(b, blocks, blkidx, preds_m, idom, def_m, sym("fix"), bits_nm, None, 8)
    )
}

/// Returns `(arg-bits-var)` when `arg-nm` matches untagged `idx-nm` at block `b` (delta 0 or 1..8), else nil.
// local
fn xa_air_opt_sb_match_idx(arg_nm: Val, idx_nm: Val, b: i64, blocks: Vec<Val>, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, valtbl: Val) -> Val {
    let ie = def_m.get(idx_nm);
    if ie.is_none() {
        None
    } else {
        let iins = tail(ie);
        let iop = xa_air_opt_licm_opstr(xa_air_inst_op(iins));
        let ias = xa_air_inst_args(iins);
        if ((iop == "l.sar") &&
            (xa_list_len(ias) == 2) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, ias)))) &&
            (xa_air_opt_loop_imm(nth(1, ias)) == 3)) {
            let bnm = nth(1, nth(0, ias));
            let be = def_m.get(bnm);
            if ((!be.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_inst_op(tail(be))) == "l.val.bits") &&
                al_truthy(&({
                    let bas = xa_air_inst_args(tail(be));
                    if (xa_list_len(bas) == 1) {
                        if al_truthy(&(xa_air_opt_licm_var_p(head(bas)))) {
                            if (nth(1, head(bas)) == arg_nm) {
                                xa_air_opt_sb_proven_fix_p(arg_nm, bnm, b, blocks, blkidx, preds_m, idom, def_m, valtbl)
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
                bnm
            } else {
                None
            }
        } else if ((iop == "l.add") &&
            (xa_list_len(ias) == 2) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, ias)))) &&
            al_truthy(&({
                let d = xa_air_opt_loop_imm(nth(1, ias));
                (numberp(d) && ((d >= 1) && (d <= 8)))
            }))) {
            let d = xa_air_opt_loop_imm(nth(1, ias));
            let s0e = def_m.get(nth(1, nth(0, ias)));
            let ae = def_m.get(arg_nm);
            if (s0e.is_none() ||
                ae.is_none() ||
                (!(xa_air_opt_licm_opstr(xa_air_inst_op(tail(s0e))) == "l.sar")) ||
                (!(xa_air_opt_licm_opstr(xa_air_inst_op(tail(ae))) == "l.fix.word"))) {
                None
            } else {
                let s0as = xa_air_inst_args(tail(s0e));
                let aas = xa_air_inst_args(tail(ae));
                let sumnm = if ((xa_list_len(aas) == 1) && al_truthy(&(xa_air_opt_licm_var_p(head(aas))))) {
                    nth(1, head(aas))
                } else {
                    None
                };
                let sume = (if sumnm.is_none() { None } else { def_m.get(sumnm) });
                if (sume.is_none() ||
                    (!(xa_list_len(s0as) == 2)) ||
                    (!(xa_air_opt_loop_imm(nth(1, s0as)) == 3)) ||
                    (!(al_truthy(&(xa_air_opt_licm_var_p(nth(0, s0as)))))) ||
                    (!(xa_air_opt_licm_opstr(xa_air_inst_op(tail(sume))) == "l.add"))) {
                    None
                } else {
                    let bnm = nth(1, nth(0, s0as));
                    let sumas = xa_air_inst_args(tail(sume));
                    let be = def_m.get(bnm);
                    if ((xa_list_len(sumas) == 2) &&
                        al_truthy(&(xa_air_opt_licm_var_p(nth(0, sumas)))) &&
                        (nth(1, nth(0, sumas)) == bnm) &&
                        (xa_air_opt_loop_imm(nth(1, sumas)) == al_wrap((d * 8))) &&
                        (!be.is_none()) &&
                        (xa_air_opt_licm_opstr(xa_air_inst_op(tail(be))) == "l.val.bits") &&
                        al_truthy(&({
                            let bas = xa_air_inst_args(tail(be));
                            if (xa_list_len(bas) == 1) {
                                if al_truthy(&(xa_air_opt_licm_var_p(head(bas)))) {
                                    xa_air_opt_sb_proven_fix_p(nth(1, head(bas)), bnm, b, blocks, blkidx, preds_m, idom, def_m, valtbl)
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }))) {
                        sumnm
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        }
    }
}

/// Scans block `cur` for `(l.zext i64 (l.loadx i8 s-nm idx 1 14))` matching `arg-nm` at pred `p`; returns `(b-var . bits-var)`.
// local
fn xa_air_opt_sb_scan_pre(insts: Vec<Val>, i: i64, n: i64, s_nm: Val, arg_nm: Val, p: i64, blocks: Vec<Val>, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, valtbl: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((op == "l.zext") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            pairp(nth(0, as_)) &&
            ((nth(1, nth(0, as_))).to_string() == "i64") &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_))))) {
            let le = def_m.get(nth(1, nth(1, as_)));
            if ((!le.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(tail(le))) == "l.loadx")) {
                let las = xa_air_inst_args(tail(le));
                let idx_nm = if ((xa_list_len(las) == 5) &&
                        pairp(nth(0, las)) &&
                        ((nth(1, nth(0, las))).to_string() == "i8") &&
                        al_truthy(&(xa_air_opt_licm_var_p(nth(1, las)))) &&
                        (nth(1, nth(1, las)) == s_nm) &&
                        al_truthy(&(xa_air_opt_licm_var_p(nth(2, las)))) &&
                        (xa_air_opt_loop_imm(nth(3, las)) == 1) &&
                        (xa_air_opt_loop_imm(nth(4, las)) == 14)) {
                    nth(1, nth(2, las))
                } else {
                    None
                };
                let bv = if ((!idx_nm.is_none()) &&
                        al_truthy(&(xa_air_opt_sb_dom_true_p(p, blocks, blkidx, preds_m, idom, def_m, sym("ult"), idx_nm, s_nm, 6)))) {
                    xa_air_opt_sb_match_idx(arg_nm, idx_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
                } else {
                    None
                };
                if (!bv.is_none()) {
                    cons(xa_air_v_dst_name(head(ds)), bv)
                } else {
                    xa_air_opt_sb_scan_pre(insts, al_wrap((i + 1)), n, s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
                }
            } else {
                xa_air_opt_sb_scan_pre(insts, al_wrap((i + 1)), n, s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
            }
        } else {
            xa_air_opt_sb_scan_pre(insts, al_wrap((i + 1)), n, s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
        }
    }
}

/// Walks up `cur`'s dominator chain (<= 6 steps) seeking `(b-var . bits-var)` for `(s-nm, arg-nm)`.
// local
fn xa_air_opt_sb_find_pre(cur: i64, p: i64, s_nm: Val, arg_nm: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, valtbl: Val, steps: i64) -> Val {
    let insts = xa_air_blk_insts(al_vec_ref(blocks, cur));
    let hit = xa_air_opt_sb_scan_pre(insts, 0, insts.len(), s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl);
    if (!hit.is_none()) {
        hit
    } else {
        let par = idom.get(cur);
        if (par.is_none() || (par == cur) || (steps <= 0)) {
            None
        } else {
            xa_air_opt_sb_find_pre(par, p, s_nm, arg_nm, blocks, blkidx, preds_m, idom, def_m, valtbl, al_wrap((steps - 1)))
        }
    }
}

/// Resolves optional 1-param empty forwarding jump `b -> target` (such as `lb_5 ((r13 val)) (jump cdj_5 r13)`),
/// only when its parameter has a single use (the forwarding jump itself) so bypassing `b` preserves SSA dominance.
// local
fn xa_air_opt_sb_peel_fwd(b: i64, blocks: Vec<Val>, blkidx: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let ps = xa_air_blk_params(blk);
    let tm = xa_air_blk_term(blk);
    if ((b > 0) &&
        (xa_air_blk_insts(blk).len() == 0) &&
        xa_air_blk_attrs(blk).is_none() &&
        pairp(ps) &&
        tail(ps).is_none() &&
        (!tm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "jump") &&
        al_truthy(&({
            let ref_ = head(xa_air_term_args(tm));
            let eas = (if al_truthy(&(xa_air_opt_loop_ref_p(ref_))) { nth(2, ref_) } else { None });
            let pnm = xa_air_v_param_name(head(ps));
            if pairp(eas) {
                if tail(eas).is_none() {
                    if al_truthy(&(xa_air_opt_licm_var_p(head(eas)))) {
                        (
                            (nth(1, head(eas)) == pnm) &&
                            ((xa_air_opt_l_fd_count_want(
                                blocks,
                                0,
                                blocks.len(),
                                map_put(HashMap::new(), pnm, true),
                                HashMap::new()
                            )).get(pnm) == 1)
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
        }))) {
        let tid = blkidx.get(nth(1, head(xa_air_term_args(tm))));
        if (numberp(tid) && (!(tid == b))) {
            tid
        } else {
            b
        }
    } else {
        b
    }
}

/// Matches `B_load` ending in `(l.loadx i8) -> (l.zext i64) -> [(l.shl 3) -> [l.fix.word]] -> (l.eq _ K|8*K) -> br`.
/// Returns `(b-load K t-ref f-ref bval-nm bz-nm bsh-nm)` or nil.
// local
fn xa_air_opt_sb_match_load(b_load: i64, s_nm: Val, idx_v: Val, tr_args: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    let lblk = al_vec_ref(blocks, b_load);
    let lps = xa_air_blk_params(lblk);
    let linsts = xa_air_blk_insts(lblk);
    let ni = linsts.len();
    let tm = xa_air_blk_term(lblk);
    let idx_ref = (if lps.is_none() { idx_v } else { (if (pairp(lps) &&
        tail(lps).is_none() &&
        (xa_air_v_param_type(head(lps)).to_string() == "i64") &&
        pairp(tr_args) &&
        tail(tr_args).is_none() &&
        al_truthy(&(xa_air_opt_licm_var_p(head(tr_args)))) &&
        (nth(1, head(tr_args)) == idx_v)) { xa_air_v_param_name(head(lps)) } else { None }) });
    if (idx_ref.is_none() ||
        (ni < 3) ||
        (ni > 5) ||
        tm.is_none() ||
        (!(xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br")) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(lblk), "handler"))) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(lblk), "loop-header")))) {
        None
    } else {
        let i0 = linsts[0];
        let i1 = linsts[1];
        let i_cmp = al_vec_ref(linsts, al_wrap((ni - 1)));
        let d0 = xa_air_inst_dsts(i0);
        let a0 = xa_air_inst_args(i0);
        let d1 = xa_air_inst_dsts(i1);
        let a1 = xa_air_inst_args(i1);
        let b8 = if ((xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.loadx") &&
                pairp(d0) &&
                tail(d0).is_none() &&
                (xa_list_len(a0) == 5) &&
                pairp(nth(0, a0)) &&
                ((nth(1, nth(0, a0))).to_string() == "i8") &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(1, a0)))) &&
                (nth(1, nth(1, a0)) == s_nm) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(2, a0)))) &&
                (nth(1, nth(2, a0)) == idx_ref) &&
                (xa_air_opt_loop_imm(nth(3, a0)) == 1) &&
                (xa_air_opt_loop_imm(nth(4, a0)) == 14)) {
            xa_air_v_dst_name(head(d0))
        } else {
            None
        };
        let bz = if ((!b8.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_inst_op(i1)) == "l.zext") &&
                pairp(d1) &&
                tail(d1).is_none() &&
                (xa_list_len(a1) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(1, a1)))) &&
                (nth(1, nth(1, a1)) == b8)) {
            xa_air_v_dst_name(head(d1))
        } else {
            None
        };
        let bsh = if ((!bz.is_none()) && (ni >= 4)) {
            {
                let i2 = linsts[2];
                let d2 = xa_air_inst_dsts(i2);
                let a2 = xa_air_inst_args(i2);
                if ((xa_air_opt_licm_opstr(xa_air_inst_op(i2)) == "l.shl") &&
                    pairp(d2) &&
                    tail(d2).is_none() &&
                    (xa_list_len(a2) == 2) &&
                    al_truthy(&(xa_air_opt_licm_var_p(nth(0, a2)))) &&
                    (nth(1, nth(0, a2)) == bz) &&
                    (xa_air_opt_loop_imm(nth(1, a2)) == 3)) {
                    xa_air_v_dst_name(head(d2))
                } else {
                    sym("bad")
                }
            }
        } else {
            None
        };
        let bval = if ((!bsh.is_none()) && (!(al_eq(bsh, sym("bad")))) && (ni == 5)) {
            {
                let i3 = linsts[3];
                let d3 = xa_air_inst_dsts(i3);
                let a3 = xa_air_inst_args(i3);
                if ((xa_air_opt_licm_opstr(xa_air_inst_op(i3)) == "l.fix.word") &&
                    pairp(d3) &&
                    tail(d3).is_none() &&
                    (xa_list_len(a3) == 1) &&
                    al_truthy(&(xa_air_opt_licm_var_p(head(a3)))) &&
                    (nth(1, head(a3)) == bsh)) {
                    xa_air_v_dst_name(head(d3))
                } else {
                    sym("bad")
                }
            }
        } else {
            None
        };
        let dc = xa_air_inst_dsts(i_cmp);
        let ac = xa_air_inst_args(i_cmp);
        let tas = xa_air_term_args(tm);
        let cvar = if ((!bz.is_none()) &&
                (!(al_eq(bsh, sym("bad")))) &&
                (!(al_eq(bval, sym("bad")))) &&
                (xa_air_opt_licm_opstr(xa_air_inst_op(i_cmp)) == "l.eq") &&
                pairp(dc) &&
                tail(dc).is_none() &&
                (xa_list_len(ac) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, ac)))) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, tas)))) &&
                (nth(1, nth(0, tas)) == xa_air_v_dst_name(head(dc)))) {
            nth(1, nth(0, ac))
        } else {
            None
        };
        let kv = {
            let imm = (if cvar.is_none() { None } else { xa_air_opt_loop_imm(nth(1, ac)) });
            if ((!bsh.is_none()) &&
                (cvar == bsh) &&
                numberp(imm) &&
                (imm >= 0) &&
                (imm <= 2040) &&
                (al_mod(imm, 8) == 0)) {
                (imm >> 3)
            } else if ((cvar == bz) && numberp(imm) && (imm >= 0) && (imm <= 255)) {
                imm
            } else {
                None
            }
        };
        if (numberp(kv) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(1, tas)))) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(2, tas))))) {
            vec![b_load, kv, nth(1, tas), nth(2, tas), bval, bz, bsh]
        } else {
            None
        }
    }
}

/// Collects all blocks reachable from `wl` without entering `stop-b` into `vis`.
// local
fn xa_air_opt_sb_reach(wl: Val, stop_b: i64, blocks: Vec<Val>, blkidx: Val, vis: Val) -> Val {
    if wl.is_none() {
        vis
    } else if ((head(wl) == stop_b) || vis.contains_key(head(wl))) {
        xa_air_opt_sb_reach(tail(wl), stop_b, blocks, blkidx, vis)
    } else {
        let ss = xa_air_opt_blk_succs(al_vec_ref(blocks, head(wl)), blkidx);
        xa_air_opt_sb_reach(xa_append_fast(ss, tail(wl)), stop_b, blocks, blkidx, map_put(vis, head(wl), true))
    }
}

/// True when no block in `bids` reads any SSA variable in `def-set`.
// local
fn xa_air_opt_sb_clean_reads_p(bids: Val, blocks: Vec<Val>, def_set: Val) -> Val {
    if bids.is_none() {
        true
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_opt_sb_reads_insts_p(insts, 0, insts.len(), def_set))) ||
            ((!tm.is_none()) && al_truthy(&(xa_air_opt_sb_reads_ops_p(xa_air_term_args(tm), def_set))))) {
            None
        } else {
            xa_air_opt_sb_clean_reads_p(tail(bids), blocks, def_set)
        }
    }
}

/// True when any instruction in `insts[i..n)` reads a variable in `def-set`.
// local
fn xa_air_opt_sb_reads_insts_p(insts: Vec<Val>, i: i64, n: i64, def_set: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_sb_reads_ops_p(xa_air_inst_args(al_vec_ref(insts, i)), def_set))) {
        true
    } else {
        xa_air_opt_sb_reads_insts_p(insts, al_wrap((i + 1)), n, def_set)
    }
}

/// True when any operand in `ops` (including `blk-ref` and `sw-arm` args) reads a variable in `def-set`.
// local
fn xa_air_opt_sb_reads_ops_p(ops: Val, def_set: Val) -> Val {
    if (!pairp(ops)) {
        None
    } else {
        let o = head(ops);
        if (al_truthy(&(xa_air_opt_licm_var_p(o))) && def_set.contains_key(nth(1, o))) {
            true
        } else if al_truthy(&(xa_air_opt_loop_ref_p(o))) {
            xa_air_opt_sb_reads_ops_p(xa_append_fast(nth(2, o), tail(ops)), def_set)
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_opt_sb_reads_ops_p(xa_append_fast(tail(tail(o)), tail(ops)), def_set)
        } else {
            xa_air_opt_sb_reads_ops_p(tail(ops), def_set)
        }
    }
}

/// Collects every SSA name defined (params + inst dsts) across block ids `bids` into `acc`.
// local
fn xa_air_opt_sb_collect_defs(bids: Val, blocks: Vec<Val>, acc: Val) -> Val {
    if bids.is_none() {
        acc
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let a1 = xa_air_opt_sb_add_ps(xa_air_blk_params(blk), acc);
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_sb_collect_defs(tail(bids), blocks, xa_air_opt_sb_add_is(insts, 0, insts.len(), a1))
    }
}

/// Adds param/dst names in `ps` to set `acc`.
// local
fn xa_air_opt_sb_add_ps(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_opt_sb_add_ps(tail(ps), map_put(acc, head(head(ps)), true))
    }
}

/// Adds instruction dst names in `insts[i..n)` to set `acc`.
// local
fn xa_air_opt_sb_add_is(insts: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_sb_add_is(insts, al_wrap((i + 1)), n, xa_air_opt_sb_add_ps(xa_air_inst_dsts(al_vec_ref(insts, i)), acc))
    }
}

/// Checks whether `b-chk` is a valid `(sar bits 3) <u len(s)` block feeding `b-load` matching `xa-air-opt-sb-match-load`.
/// Returns `(s-nm load-match)` or nil.
// local
fn xa_air_opt_sb_match_chk(b_chk: i64, bits_v: Val, j: i64, blocks: Vec<Val>, blkidx: Val, pred_cnt: Val, idom: Val, def_m: Val, valtbl: Val) -> Val {
    let blk = al_vec_ref(blocks, b_chk);
    let insts = xa_air_blk_insts(blk);
    let ni = insts.len();
    let tm = xa_air_blk_term(blk);
    if ((!(pred_cnt.get(b_chk) == 1)) ||
        pairp(xa_air_blk_params(blk)) ||
        (!xa_air_blk_attrs(blk).is_none()) ||
        (ni < 2) ||
        (ni > 3) ||
        tm.is_none() ||
        (!(xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br"))) {
        None
    } else {
        let tas = xa_air_term_args(tm);
        let c = nth(0, tas);
        let tr = nth(1, tas);
        let i0 = insts[0];
        let d0 = xa_air_inst_dsts(i0);
        let a0 = xa_air_inst_args(i0);
        let idx_v = if ((xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.sar") &&
                pairp(d0) &&
                tail(d0).is_none() &&
                (xa_list_len(a0) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, a0)))) &&
                (nth(1, nth(0, a0)) == bits_v) &&
                (xa_air_opt_loop_imm(nth(1, a0)) == 3)) {
            xa_air_v_dst_name(head(d0))
        } else {
            None
        };
        let iu = al_vec_ref(insts, al_wrap((ni - 1)));
        let du = xa_air_inst_dsts(iu);
        let au = xa_air_inst_args(iu);
        let ok_u = if (!idx_v.is_none()) {
            if pairp(du) {
                if tail(du).is_none() {
                    if (xa_air_opt_licm_opstr(xa_air_inst_op(iu)) == "l.ult") {
                        if (xa_list_len(au) == 2) {
                            if al_truthy(&(xa_air_opt_licm_var_p(nth(0, au)))) {
                                if (nth(1, nth(0, au)) == idx_v) {
                                    if al_truthy(&(xa_air_opt_licm_var_p(nth(1, au)))) {
                                        if al_truthy(&(xa_air_opt_licm_var_p(c))) {
                                            (if (nth(1, c) == xa_air_v_dst_name(head(du))) { xa_air_opt_loop_ref_p(tr) } else { None })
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
        let sle = (if al_truthy(&(ok_u)) { def_m.get(nth(1, nth(1, au))) } else { None });
        let s_nm = if ((!sle.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(tail(sle))) == "l.load")) {
            {
                let las = xa_air_inst_args(tail(sle));
                if ((xa_list_len(las) == 3) &&
                    pairp(nth(0, las)) &&
                    ((nth(1, nth(0, las))).to_string() == "i64") &&
                    al_truthy(&(xa_air_opt_licm_var_p(nth(1, las)))) &&
                    (xa_air_opt_loop_imm(nth(2, las)) == 6)) {
                    nth(1, nth(1, las))
                } else {
                    None
                }
            }
        } else {
            None
        };
        let se = (if s_nm.is_none() { None } else { xa_air_v_val_entry(s_nm, valtbl) });
        let mid_ok = if (ni == 2) {
            true
        } else {
            {
                let i1 = insts[1];
                let a1 = xa_air_inst_args(i1);
                if (xa_air_opt_licm_opstr(xa_air_inst_op(i1)) == "l.load") {
                    if (xa_list_len(a1) == 3) {
                        if pairp(nth(0, a1)) {
                            if ((nth(1, nth(0, a1))).to_string() == "i64") {
                                if al_truthy(&(xa_air_opt_licm_var_p(nth(1, a1)))) {
                                    ((nth(1, nth(1, a1)) == s_nm) && (xa_air_opt_loop_imm(nth(2, a1)) == 6))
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
        };
        let b_load = (if al_truthy(&(ok_u)) { blkidx.get(nth(1, tr)) } else { None });
        if (s_nm.is_none() ||
            se.is_none() ||
            (!al_truthy(&(mid_ok))) ||
            b_load.is_none() ||
            (b_load == j) ||
            (b_load == b_chk) ||
            (!(al_truthy(&(xa_air_opt_licm_str_kind_p(nth(2, se)))))) ||
            (!(numberp(nth(3, se)) && al_truthy(&(xa_air_v_dom_p(nth(3, se), j, idom)))))) {
            None
        } else {
            let lm = xa_air_opt_sb_match_load(b_load, s_nm, idx_v, nth(2, tr), blocks, blkidx);
            if lm.is_none() {
                None
            } else {
                cons(s_nm, lm)
            }
        }
    }
}

/// Extracts `(rng-op lim-val-var rng-true-is-chk)` from a range check `(cmp bits-v (val.bits lim-val))` in `rblk`.
// local
fn xa_air_opt_sb_rng_info(rblk: Val, bits_v: Val, b_chk_nm: Val, j: i64, idom: Val, def_m: Val, valtbl: Val) -> Val {
    let tm = xa_air_blk_term(rblk);
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let ce = if ((!tm.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, tas)))) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(1, tas)))) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(2, tas))))) {
        def_m.get(nth(1, nth(0, tas)))
    } else {
        None
    };
    if ce.is_none() {
        None
    } else {
        let cins = tail(ce);
        let cop = xa_air_opt_licm_opstr(xa_air_inst_op(cins));
        let cas = xa_air_inst_args(cins);
        let tr_is_chk = (nth(1, nth(1, tas)) == b_chk_nm);
        let fr_is_chk = (nth(1, nth(2, tas)) == b_chk_nm);
        if (((cop == "l.lt") || (cop == "l.ge") || (cop == "l.le") || (cop == "l.gt")) &&
            (al_truthy(&(tr_is_chk)) || al_truthy(&(fr_is_chk))) &&
            (!(al_truthy(&(tr_is_chk)) && al_truthy(&(fr_is_chk)))) &&
            (xa_list_len(cas) == 2) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, cas)))) &&
            (nth(1, nth(0, cas)) == bits_v) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(1, cas))))) {
            let lbe = def_m.get(nth(1, nth(1, cas)));
            let lim_v = if ((!lbe.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(tail(lbe))) == "l.val.bits")) {
                {
                    let las = xa_air_inst_args(tail(lbe));
                    if ((xa_list_len(las) == 1) && al_truthy(&(xa_air_opt_licm_var_p(head(las))))) {
                        nth(1, head(las))
                    } else {
                        None
                    }
                }
            } else {
                None
            };
            let le = (if lim_v.is_none() { None } else { xa_air_v_val_entry(lim_v, valtbl) });
            if ((!le.is_none()) &&
                numberp(nth(3, le)) &&
                (!(nth(3, le) == j)) &&
                al_truthy(&(xa_air_v_dom_p(nth(3, le), j, idom)))) {
                vec![cop, lim_v, tr_is_chk]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when every instruction in `insts[i..n)` is pure and trap-free (so bypassing the block skips no side effect).
// local
fn xa_air_opt_sb_pure_insts_p(insts: Vec<Val>, i: i64, n: i64, valtbl: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let ok = if (op == "l.val.bits") {
            true
        } else {
            if (op == "l.and") {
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
                                        if (op == "l.load") {
                                            xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(ins), valtbl)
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
        };
        if al_truthy(&(ok)) {
            xa_air_opt_sb_pure_insts_p(insts, al_wrap((i + 1)), n, valtbl)
        } else {
            None
        }
    }
}

/// True when every variable in `eas` (other than `p0` and `bval`) is defined in a block dominating `b`.
// local
fn xa_air_opt_sb_args_dom_p(eas: Val, p0: Val, bval: Val, b: i64, valtbl: Val, idom: Val) -> Val {
    if eas.is_none() {
        true
    } else {
        let a = head(eas);
        if (al_truthy(&(xa_air_opt_licm_var_p(a))) &&
            (!(nth(1, a) == p0)) &&
            (!(stringp(bval) && (nth(1, a) == bval)))) {
            let e = xa_air_v_val_entry(nth(1, a), valtbl);
            if ((!e.is_none()) && numberp(nth(3, e)) && al_truthy(&(xa_air_v_dom_p(nth(3, e), b, idom)))) {
                xa_air_opt_sb_args_dom_p(tail(eas), p0, bval, b, valtbl, idom)
            } else {
                None
            }
        } else {
            xa_air_opt_sb_args_dom_p(tail(eas), p0, bval, b, valtbl, idom)
        }
    }
}

/// Checks if join `j` matches a bypassable string-byte dispatch spine; returns a plan vector or nil.
/// Plan: #(j p0 s-nm rng-info b-load K hot-is-true hot-ref hot-tgt bval-nm need-p0-param spine-set)
// local
fn xa_air_opt_sb_plan_join(j: i64, blocks: Vec<Val>, blkidx: Val, pred_cnt: Val, idom: Val, def_m: Val, valtbl: Val) -> Val {
    let jblk = al_vec_ref(blocks, j);
    let jps = xa_air_blk_params(jblk);
    let jinsts = xa_air_blk_insts(jblk);
    let jni = jinsts.len();
    let jtm = xa_air_blk_term(jblk);
    if ((j <= 0) ||
        (!pairp(jps)) ||
        (!tail(jps).is_none()) ||
        (!(xa_air_v_param_type(head(jps)).to_string() == "val")) ||
        (!al_truthy(&(xa_air_opt_ll_params_ok_p(jps)))) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(jblk), "handler"))) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(jblk), "loop-header"))) ||
        (jni < 2) ||
        jtm.is_none() ||
        (!(xa_air_opt_licm_opstr(xa_air_term_op(jtm)) == "br")) ||
        (!(al_truthy(&(xa_air_opt_sb_pure_insts_p(jinsts, 0, jni, valtbl)))))) {
        None
    } else {
        let p0 = xa_air_v_param_name(head(jps));
        let i0 = jinsts[0];
        let d0 = xa_air_inst_dsts(i0);
        let a0 = xa_air_inst_args(i0);
        let bits_v = if ((xa_air_opt_licm_opstr(xa_air_inst_op(i0)) == "l.val.bits") &&
                pairp(d0) &&
                tail(d0).is_none() &&
                (xa_list_len(a0) == 1) &&
                al_truthy(&(xa_air_opt_licm_var_p(head(a0)))) &&
                (nth(1, head(a0)) == p0)) {
            xa_air_v_dst_name(head(d0))
        } else {
            None
        };
        let jtas = xa_air_term_args(jtm);
        let tid = if ((!bits_v.is_none()) &&
                al_truthy(&(xa_air_opt_loop_ref_p(nth(1, jtas)))) &&
                (nth(2, nth(1, jtas))).is_none()) {
            blkidx.get(nth(1, nth(1, jtas)))
        } else {
            None
        };
        let fid = if ((!bits_v.is_none()) &&
                al_truthy(&(xa_air_opt_loop_ref_p(nth(2, jtas)))) &&
                (nth(2, nth(2, jtas))).is_none()) {
            blkidx.get(nth(1, nth(2, jtas)))
        } else {
            None
        };
        if bits_v.is_none() {
            None
        } else {
            let ca_t = if numberp(tid) {
                xa_air_opt_sb_match_chk(tid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
            } else {
                None
            };
            let ca_f = if (ca_t.is_none() && numberp(fid)) {
                xa_air_opt_sb_match_chk(fid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
            } else {
                None
            };
            let found = (if (!ca_t.is_none()) { vec![
                -1,
                tid,
                ca_t,
                xa_air_opt_sb_rng_info(jblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, tid)), j, idom, def_m, valtbl)
            ] } else { (if (!ca_f.is_none()) { vec![
                -1,
                fid,
                ca_f,
                xa_air_opt_sb_rng_info(jblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, fid)), j, idom, def_m, valtbl)
            ] } else { (if ((jni >= 3) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, jtas)))) &&
                al_truthy(&(xa_air_opt_sb_fix_chk_p(nth(1, nth(0, jtas)), bits_v, def_m))) &&
                numberp(tid) &&
                (pred_cnt.get(tid) == 1)) { {
                let rblk = al_vec_ref(blocks, tid);
                let rinsts = xa_air_blk_insts(rblk);
                let rtm = xa_air_blk_term(rblk);
                let rtas = if ((!rtm.is_none()) &&
                        (xa_air_opt_licm_opstr(xa_air_term_op(rtm)) == "br") &&
                        al_truthy(&(xa_air_opt_sb_pure_insts_p(rinsts, 0, rinsts.len(), valtbl)))) {
                    xa_air_term_args(rtm)
                } else {
                    None
                };
                let rtid = if ((!rtas.is_none()) &&
                        al_truthy(&(xa_air_opt_loop_ref_p(nth(1, rtas)))) &&
                        (nth(2, nth(1, rtas))).is_none()) {
                    blkidx.get(nth(1, nth(1, rtas)))
                } else {
                    None
                };
                let rfid = if ((!rtas.is_none()) &&
                        al_truthy(&(xa_air_opt_loop_ref_p(nth(2, rtas)))) &&
                        (nth(2, nth(2, rtas))).is_none()) {
                    blkidx.get(nth(1, nth(2, rtas)))
                } else {
                    None
                };
                let cb_t = if numberp(rtid) {
                    xa_air_opt_sb_match_chk(rtid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
                } else {
                    None
                };
                let cb_f = if (cb_t.is_none() && numberp(rfid)) {
                    xa_air_opt_sb_match_chk(rfid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
                } else {
                    None
                };
                if (!cb_t.is_none()) {
                    vec![
                        tid,
                        rtid,
                        cb_t,
                        xa_air_opt_sb_rng_info(rblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, rtid)), j, idom, def_m, valtbl)
                    ]
                } else if (!cb_f.is_none()) {
                    vec![
                        tid,
                        rfid,
                        cb_f,
                        xa_air_opt_sb_rng_info(rblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, rfid)), j, idom, def_m, valtbl)
                    ]
                } else {
                    None
                }
            } } else { None }) }) });
            if (found.is_none() || (nth(3, found)).is_none()) {
                None
            } else {
                xa_air_opt_sb_pick_hot(j, p0, nth(0, found), nth(1, found), nth(2, found), nth(3, found), blocks, blkidx)
            }
        }
    }
}

/// Verifies whether one arm (`tref` or `fref`) of `b-load`'s branch is a clean direct-bypass target; returns plan vec or nil.
// local
fn xa_air_opt_sb_pick_hot(j: i64, p0: Val, b_rng: i64, b_chk: i64, chkm: Val, rng_info: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    let s_nm = head(chkm);
    let lm = tail(chkm);
    let b_load = nth(0, lm);
    let k_val = nth(1, lm);
    let tref = nth(2, lm);
    let fref = nth(3, lm);
    let bval = nth(4, lm);
    let sbids = (if (b_rng >= 0) { vec![j, b_rng, b_chk, b_load] } else { vec![j, b_chk, b_load] });
    let spine_m = xa_air_opt_sb_list_set(sbids, HashMap::new());
    let def_set = xa_air_opt_sb_collect_defs(sbids, blocks, HashMap::new());
    let rf = xa_air_opt_sb_arm_ok(fref, j, p0, bval, def_set, blocks, blkidx);
    let rt = if (!rf.is_none()) {
        None
    } else {
        xa_air_opt_sb_arm_ok(tref, j, p0, bval, def_set, blocks, blkidx)
    };
    if (!rf.is_none()) {
        vec![j, p0, s_nm, rng_info, b_load, k_val, None, fref, rf, bval, spine_m]
    } else if (!rt.is_none()) {
        vec![j, p0, s_nm, rng_info, b_load, k_val, true, tref, rt, bval, spine_m]
    } else {
        None
    }
}

/// Builds a membership map from integer list `xs`.
// local
fn xa_air_opt_sb_list_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_opt_sb_list_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// True when `hot-ref` is a clean bypass target (reads zero SSA defs from `def-set`); returns `hot-tgt` or nil.
// local
fn xa_air_opt_sb_arm_ok(hot_ref: Val, j: i64, p0: Val, bval: Val, def_set: Val, blocks: Vec<Val>, blkidx: Val) -> Val {
    let tid = blkidx.get(nth(1, hot_ref));
    let eas = nth(2, hot_ref);
    if (tid.is_none() ||
        (tid == j) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "cold"))) ||
        al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))) ||
        (!(al_truthy(&(xa_air_opt_sb_hot_args_ok_p(eas, p0, bval, def_set)))))) {
        None
    } else {
        let reach = xa_air_opt_sb_reach(vec![tid], j, blocks, blkidx, HashMap::new());
        if al_truthy(&(xa_air_opt_sb_clean_reads_p(map_keys(reach), blocks, def_set))) {
            tid
        } else {
            None
        }
    }
}

/// True when every edge argument in `eas` is either `p0`, `bval`, or defined outside `def-set`.
// local
fn xa_air_opt_sb_hot_args_ok_p(eas: Val, p0: Val, bval: Val, def_set: Val) -> Val {
    if eas.is_none() {
        true
    } else {
        let a = head(eas);
        if (al_truthy(&(xa_air_opt_licm_var_p(a))) &&
            def_set.contains_key(nth(1, a)) &&
            (!(nth(1, a) == p0)) &&
            (!(stringp(bval) && (nth(1, a) == bval)))) {
            None
        } else {
            xa_air_opt_sb_hot_args_ok_p(tail(eas), p0, bval, def_set)
        }
    }
}

/// Finds preloaded edges `(pred-b slot arg-nm b-var bits-var orig-ref)` targeting `j` outside `spine-m`.
// local
fn xa_air_opt_sb_find_edges(blocks: Vec<Val>, b: i64, nb: i64, plan: Val, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, valtbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (al_at(plan, 10)).contains_key(b) ||
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")))) {
            xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, acc)
        } else {
            let top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
            let tas = xa_air_term_args(tm);
            if ((top == "jump") && (xa_list_len(tas) == 1)) {
                let hit = xa_air_opt_sb_edge_match(b, 0, head(tas), plan, blocks, blkidx, preds_m, idom, def_m, valtbl);
                xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, (if hit.is_none() { acc } else { cons(hit, acc) }))
            } else if ((top == "br") && (xa_list_len(tas) == 3)) {
                let h1 = xa_air_opt_sb_edge_match(b, 1, nth(1, tas), plan, blocks, blkidx, preds_m, idom, def_m, valtbl);
                let a1 = (if h1.is_none() { acc } else { cons(h1, acc) });
                let h2 = xa_air_opt_sb_edge_match(b, 2, nth(2, tas), plan, blocks, blkidx, preds_m, idom, def_m, valtbl);
                xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, (if h2.is_none() { a1 } else { cons(h2, a1) }))
            } else {
                xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, acc)
            }
        }
    }
}

/// True when every param of `hot-tgt` corresponding to a rewritten `p0` or `bval` edge arg has facts covered on the bypass.
// local
fn xa_air_opt_sb_hot_pfacts_ok_p(eas: Val, hps: Val, p0: Val, bval: Val, anm: Val, valtbl: Val) -> Val {
    if (eas.is_none() || hps.is_none()) {
        true
    } else {
        let a = head(eas);
        let pfs = xa_air_v_param_facts(head(hps));
        let ok = (if pfs.is_none() { true } else { (if (al_truthy(&(xa_air_opt_licm_var_p(a))) && (nth(1, a) == p0)) { xa_air_opt_licm_facts_sub_p(pfs, xa_air_opt_facts_add(xa_air_opt_licm_facts_of(anm, valtbl), "fix")) } else { (if (al_truthy(&(xa_air_opt_licm_var_p(a))) && stringp(bval) && (nth(1, a) == bval)) { xa_air_opt_licm_facts_sub_p(pfs, vec!["fix"]) } else { true }) }) });
        if al_truthy(&(ok)) {
            xa_air_opt_sb_hot_pfacts_ok_p(tail(eas), tail(hps), p0, bval, anm, valtbl)
        } else {
            None
        }
    }
}

/// Checks one outgoing `blk-ref` of block `b` (at arg slot `slot`) against `plan`, verifying full dominance at `b`.
// local
fn xa_air_opt_sb_edge_match(b: i64, slot: i64, ref_: Val, plan: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, idom: Val, def_m: Val, valtbl: Val) -> Val {
    if (!(al_truthy(&(xa_air_opt_loop_ref_p(ref_))) &&
        pairp(nth(2, ref_)) &&
        (tail(nth(2, ref_))).is_none() &&
        al_truthy(&(xa_air_opt_licm_var_p(head(nth(2, ref_))))))) {
        None
    } else {
        let j = al_at(plan, 0);
        let s_nm = al_at(plan, 2);
        let lim_v = nth(1, al_at(plan, 3));
        let raw_tid = blkidx.get(nth(1, ref_));
        let tgt = (if numberp(raw_tid) { xa_air_opt_sb_peel_fwd(raw_tid, blocks, blkidx) } else { -1 });
        let se = xa_air_v_val_entry(s_nm, valtbl);
        let le = xa_air_v_val_entry(lim_v, valtbl);
        let anm = nth(1, head(nth(2, ref_)));
        let htgt = al_at(plan, 8);
        if ((!(tgt == j)) ||
            se.is_none() ||
            le.is_none() ||
            (!(numberp(nth(3, se)) && al_truthy(&(xa_air_v_dom_p(nth(3, se), b, idom))))) ||
            (!(numberp(nth(3, le)) && al_truthy(&(xa_air_v_dom_p(nth(3, le), b, idom))))) ||
            (!(al_truthy(&(xa_air_opt_sb_args_dom_p(nth(2, al_at(plan, 7)), al_at(plan, 1), al_at(plan, 9), b, valtbl, idom))))) ||
            (!(al_truthy(&(xa_air_opt_sb_hot_pfacts_ok_p(nth(2, al_at(plan, 7)), xa_air_blk_params(al_vec_ref(blocks, htgt)), al_at(plan, 1), al_at(plan, 9), anm, valtbl)))))) {
            None
        } else {
            let pre = xa_air_opt_sb_find_pre(b, b, s_nm, anm, blocks, blkidx, preds_m, idom, def_m, valtbl, 6);
            if pre.is_none() {
                None
            } else {
                vec![b, slot, anm, head(pre), tail(pre), ref_]
            }
        }
    }
}

/// Rewrites `hot-ref`'s argument list for a bypass edge, mapping `p0 -> arg-nm` and `bval -> bval-new`.
// local
fn xa_air_opt_sb_map_hot_args(eas: Val, p0: Val, bval: Val, arg_nm: Val, bval_new: Val, acc: Val) -> Val {
    if eas.is_none() {
        reverse(acc)
    } else {
        let a = head(eas);
        xa_air_opt_sb_map_hot_args(tail(eas), p0, bval, arg_nm, bval_new, cons(
            (if (al_truthy(&(xa_air_opt_licm_var_p(a))) && (nth(1, a) == p0)) { vec![sym("var"), arg_nm] } else { (if (al_truthy(&(xa_air_opt_licm_var_p(a))) && stringp(bval) && (nth(1, a) == bval)) { vec![sym("var"), bval_new] } else { a }) }),
            acc
        ))
    }
}

/// Builds the 2 or 3 tiny inline bypass blocks for one preloaded edge `ed`; returns `(entry-bname . new-blks)`.
/// Emits an explicit `(attrs cold)` fallback block so hot `br` arms stay 0-arg fallthroughs with zero trampolines.
// local
fn xa_air_opt_sb_mk_bypass(ed: Val, idx: i64, plan: Val, pfx: Val) -> Val {
    let p0 = al_at(plan, 1);
    let rng = al_at(plan, 3);
    let k_val = al_at(plan, 5);
    let hot_t = al_at(plan, 6);
    let hot_ref = al_at(plan, 7);
    let bval = al_at(plan, 9);
    let anm = nth(2, ed);
    let bvar = nth(3, ed);
    let bitsv = nth(4, ed);
    let orig_ref = nth(5, ed);
    let epfx = concat(pfx, "e", idx.to_string(), "_");
    let b0_nm = concat(epfx, "r");
    let b1_nm = concat(epfx, "c");
    let b2_nm = concat(epfx, "v");
    let fb_nm = concat(epfx, "fb");
    let nb_v = concat(epfx, "nb");
    let rc_v = concat(epfx, "rc");
    let cc_v = concat(epfx, "cc");
    let sh_v = concat(epfx, "sh");
    let fv_v = concat(epfx, "fv");
    let fb_ref = vec![sym("blk-ref"), fb_nm, None];
    let fb_blk = xa_air_mk_blk(
        -1,
        fb_nm,
        None,
        vec![],
        xa_air_mk_term("jump", vec![orig_ref], None, None),
        vec!["cold"]
    );
    let i_nb = xa_air_mk_inst(
        vec![vec![nb_v, "i64"]],
        "l.val.bits",
        vec![vec![sym("var"), nth(1, rng)]],
        None,
        None,
        None
    );
    let i_rc = xa_air_mk_inst(
        vec![vec![rc_v, "b1"]],
        nth(0, rng),
        vec![vec![sym("var"), bitsv], vec![sym("var"), nb_v]],
        None,
        None,
        None
    );
    let r_tr = (if al_truthy(&(nth(2, rng))) { vec![sym("blk-ref"), b1_nm, None] } else { fb_ref });
    let r_fr = (if al_truthy(&(nth(2, rng))) { fb_ref } else { vec![sym("blk-ref"), b1_nm, None] });
    let blk0 = xa_air_mk_blk(
        -1,
        b0_nm,
        None,
        vec![i_nb, i_rc],
        xa_air_mk_term("br", vec![vec![sym("var"), rc_v], r_tr, r_fr], None, None),
        None
    );
    let need_v = (if stringp(bval) { xa_air_opt_sb_hot_args_uses_p(nth(2, hot_ref), bval) } else { None });
    let hargs = xa_air_opt_sb_map_hot_args(nth(2, hot_ref), p0, bval, anm, fv_v, None);
    let href_new = vec![sym("blk-ref"), nth(1, hot_ref), hargs];
    let i_cc = xa_air_mk_inst(
        vec![vec![cc_v, "b1"]],
        "l.eq",
        vec![vec![sym("var"), bvar], vec![sym("imm-i"), k_val]],
        None,
        None,
        None
    );
    let need_b2 = (if al_truthy(&(need_v)) { need_v } else { pairp(hargs) });
    let htgt = (if al_truthy(&(need_b2)) { vec![sym("blk-ref"), b2_nm, None] } else { href_new });
    let c_tr = (if al_truthy(&(hot_t)) { htgt } else { fb_ref });
    let c_fr = (if al_truthy(&(hot_t)) { fb_ref } else { htgt });
    let blk1 = xa_air_mk_blk(
        -1,
        b1_nm,
        None,
        vec![i_cc],
        xa_air_mk_term("br", vec![vec![sym("var"), cc_v], c_tr, c_fr], None, None),
        None
    );
    if al_truthy(&(need_v)) {
        let i_sh = xa_air_mk_inst(
            vec![vec![sh_v, "i64"]],
            "l.shl",
            vec![vec![sym("var"), bvar], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        let i_fv = xa_air_mk_inst(
            vec![vec![fv_v, "val"]],
            "l.fix.word",
            vec![vec![sym("var"), sh_v]],
            vec!["fix"],
            None,
            vec![vec!["tag0", true]]
        );
        let blk2 = xa_air_mk_blk(
            -1,
            b2_nm,
            None,
            vec![i_sh, i_fv],
            xa_air_mk_term("jump", vec![href_new], None, None),
            None
        );
        cons(b0_nm, vec![blk0, blk1, blk2, fb_blk])
    } else if al_truthy(&(need_b2)) {
        cons(
            b0_nm,
            vec![
                blk0,
                blk1,
                xa_air_mk_blk(-1, b2_nm, None, vec![], xa_air_mk_term("jump", vec![href_new], None, None), None),
                fb_blk
            ]
        )
    } else {
        cons(b0_nm, vec![blk0, blk1, fb_blk])
    }
}

/// True when operand list `eas` references `vn`.
// local
fn xa_air_opt_sb_hot_args_uses_p(eas: Val, vn: Val) -> Val {
    if eas.is_none() {
        None
    } else if (al_truthy(&(xa_air_opt_licm_var_p(head(eas)))) && (nth(1, head(eas)) == vn)) {
        true
    } else {
        xa_air_opt_sb_hot_args_uses_p(tail(eas), vn)
    }
}

/// Builds `pred-blk-id -> ((slot . bypass-bname) ...)` and collects all new bypass blocks per pred.
// local
fn xa_air_opt_sb_build_bypasses(edges: Val, idx: i64, plan: Val, pfx: Val, redir_m: Val, blks_m: Val) -> Val {
    if edges.is_none() {
        cons(redir_m, blks_m)
    } else {
        let ed = head(edges);
        let pb = nth(0, ed);
        let slot = nth(1, ed);
        let mk = xa_air_opt_sb_mk_bypass(ed, idx, plan, pfx);
        let old_r = redir_m.get(pb);
        let old_b = blks_m.get(pb);
        xa_air_opt_sb_build_bypasses(tail(edges), al_wrap((idx + 1)), plan, pfx, map_put(redir_m, pb, cons(cons(slot, head(mk)), (if old_r.is_none() { None } else { old_r }))), map_put(blks_m, pb, xa_append_fast((if old_b.is_none() { None } else { old_b }), tail(mk))))
    }
}

/// Rewrites terminator of block `b` redirecting any bypassed `(slot . bname)` entries to `(blk-ref bname nil)`.
// local
fn xa_air_opt_sb_redir_term(tm: Val, rlist: Val) -> Val {
    let top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
    let tas = xa_air_term_args(tm);
    if (top == "jump") {
        let h = assoc(0, rlist);
        if h.is_none() {
            tm
        } else {
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), tail(h), None]],
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        }
    } else if (top == "br") {
        let h1 = assoc(1, rlist);
        let h2 = assoc(2, rlist);
        let nt = (if h1.is_none() { nth(1, tas) } else { vec![sym("blk-ref"), tail(h1), None] });
        let nf = (if h2.is_none() { nth(2, tas) } else { vec![sym("blk-ref"), tail(h2), None] });
        xa_air_mk_term("br", vec![nth(0, tas), nt, nf], xa_air_term_src(tm), xa_air_term_attrs(tm))
    } else {
        tm
    }
}

/// Applies one verified string-byte bypass plan `plan` + `edges` to `fn` and cleans up via `xa-air-opt-l-fn-core`.
// local
fn xa_air_opt_sb_apply(fn_: Val, plan: Val, edges: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let pfx = xa_air_opt_sb_pick_pfx(0, xa_air_fn_blkidx(fn_), xa_air_fn_valtbl(fn_));
    let built = xa_air_opt_sb_build_bypasses(edges, 0, plan, pfx, HashMap::new(), HashMap::new());
    let nblks = xa_air_opt_sb_emit_blks(blocks, 0, nb, head(built), tail(built), None);
    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(nblks)))
}

/// Picks a fresh `bp<k>#` prefix unused in `blkidx` and `valtbl`.
// local
fn xa_air_opt_sb_pick_pfx(k: i64, blkidx: Val, valtbl: Val) -> Val {
    let pfx = concat("bp", k.to_string(), "#");
    if (al_truthy(&(xa_air_opt_bw_pfx_free_m(blkidx, pfx))) &&
        al_truthy(&(xa_air_opt_bw_pfx_free_m(valtbl, pfx)))) {
        pfx
    } else {
        xa_air_opt_sb_pick_pfx(al_wrap((k + 1)), blkidx, valtbl)
    }
}

/// Assembles all blocks, inserting bypass blocks right after each matched predecessor for tight fallthrough locality.
// local
fn xa_air_opt_sb_emit_blks(blocks: Vec<Val>, b: i64, nb: i64, redir_m: Val, blks_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm0 = xa_air_blk_term(blk);
        let rlist = redir_m.get(b);
        let tm1 = if ((!rlist.is_none()) && (!tm0.is_none())) {
            xa_air_opt_sb_redir_term(tm0, rlist)
        } else {
            tm0
        };
        let nblk = xa_air_mk_blk(
            -1,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            tm1,
            xa_air_blk_attrs(blk)
        );
        let extra = blks_m.get(b);
        let acc1 = (if extra.is_none() { cons(nblk, acc) } else { xa_air_opt_bw_rev_onto(extra, cons(nblk, acc)) });
        xa_air_opt_sb_emit_blks(blocks, al_wrap((b + 1)), nb, redir_m, blks_m, acc1)
    }
}

/// Tries each RPO block not in `done-j` as a bypassable string-byte join; returns `(updated-fn . jname)` or nil.
// local
fn xa_air_opt_sb_try_rpo(fn_: Val, rpo: Val, blocks: Vec<Val>, blkidx: Val, preds_m: Val, pred_cnt: Val, idom: Val, def_m: Val, valtbl: Val, done_j: Val) -> Val {
    if rpo.is_none() {
        None
    } else {
        let j = head(rpo);
        let jnm = xa_air_blk_name(al_vec_ref(blocks, j));
        let plan = if done_j.contains_key(jnm) {
            None
        } else {
            xa_air_opt_sb_plan_join(j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
        };
        if plan.is_none() {
            xa_air_opt_sb_try_rpo(fn_, tail(rpo), blocks, blkidx, preds_m, pred_cnt, idom, def_m, valtbl, done_j)
        } else {
            let edges = xa_air_opt_sb_find_edges(blocks, 0, blocks.len(), plan, blkidx, preds_m, idom, def_m, valtbl, None);
            if edges.is_none() {
                xa_air_opt_sb_try_rpo(fn_, tail(rpo), blocks, blkidx, preds_m, pred_cnt, idom, def_m, valtbl, done_j)
            } else {
                cons(xa_air_opt_sb_apply(fn_, plan, edges), jnm)
            }
        }
    }
}

/// Bounded driver (up to `rem` distinct joins per function; `done-j` prevents re-matching cold fallback edges).
// local
fn xa_air_opt_sb_rounds(fn_: Val, rem: i64, done_j: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((rem <= 0) ||
        (nb < 5) ||
        blkidx.is_none() ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)))) {
        fn_
    } else {
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let res = xa_air_opt_sb_try_rpo(fn_, nth(1, pri), blocks, blkidx, nth(0, pri), pred_cnt, nth(2, pri), xa_air_opt_sb_defs_bs(blocks, 0, nb, HashMap::new()), xa_air_fn_valtbl(fn_), done_j);
        if res.is_none() {
            fn_
        } else {
            xa_air_opt_sb_rounds(head(res), al_wrap((rem - 1)), map_put(done_j, tail(res), true))
        }
    }
}

/// Public `-O2` zero-trampoline post-join immutable string-byte bypass pass for `loop-opt` functions.
pub fn xa_air_opt_l_str_bypass_fn(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    if ((!(al_truthy(&(xa_air_opt_licm_tag_p(attrs, "loop-opt"))))) ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-body")))) {
        fn_
    } else {
        xa_air_opt_sb_rounds(fn_, 4, HashMap::new())
    }
}

/// True when any function in `fns` contains an AIR-H `h.str.len` or `h.fx.sub` instruction (fast skip on AIR-L modules).
// local
fn xa_air_ipa_hrel_any_h_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        let nb = blks.len();
        if al_truthy(&(xa_air_ipa_hrel_any_blks(blks, 0, nb))) {
            true
        } else {
            xa_air_ipa_hrel_any_h_p(tail(fns))
        }
    }
}

/// Returns true if any block in `blks[b..nb)` contains an AIR-H opcode eligible for `hrel` IPA.
// local
fn xa_air_ipa_hrel_any_blks(blks: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let is = xa_air_blk_insts(al_vec_ref(blks, b));
        if al_truthy(&(xa_air_ipa_hrel_any_is(is, 0, is.len()))) {
            true
        } else {
            xa_air_ipa_hrel_any_blks(blks, al_wrap((b + 1)), nb)
        }
    }
}

/// Scans one instruction vector for `h.fx.*`, `h.str.len`, or `h.refine` opcodes.
// local
fn xa_air_ipa_hrel_any_is(is: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let op = (xa_air_inst_op(al_vec_ref(is, i))).to_string();
        if ((op == "h.str.len") || (op == "h.fx.sub")) {
            true
        } else {
            xa_air_ipa_hrel_any_is(is, al_wrap((i + 1)), n)
        }
    }
}

/// Map AIR-H fixnum comparison opcode to AIR-L equivalent for `xa-air-ipa-lr-edge-rm`, else nil.
// local
fn xa_air_ipa_hrel_cmp(op: Val) -> Val {
    if (op == "h.fx.gt") {
        "l.gt"
    } else if (op == "h.fx.ge") {
        "l.ge"
    } else if (op == "h.fx.lt") {
        "l.lt"
    } else if (op == "h.fx.le") {
        "l.le"
    } else if (op == "h.fx.eq") {
        "l.eq"
    } else if (op == "h.fx.ne") {
        "l.ne"
    } else {
        None
    }
}

/// Range-only argument merger for AIR-H IPA (never touches `plen`, avoiding spurious length-change flags).
// local
fn xa_air_ipa_hrel_merge_args(tgt: Val, blk_edge_p: Val, args: Val, ps: Val, idx: i64, vrm: Val, nprng: Val, widen_p: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(nprng, chg)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let pfs = xa_air_v_param_facts(p);
        let k = concat(tgt, ":", idx.to_string());
        let has_a = pairp(args);
        let a = (if al_truthy(&(has_a)) { head(args) } else { None });
        let self_id = if al_truthy(&(blk_edge_p)) {
            if al_truthy(&(has_a)) {
                (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pn))
            } else {
                None
            }
        } else {
            None
        };
        let old_r = nprng.get(k);
        let new_r = (if al_truthy(&(self_id)) { old_r } else { (if ((pty == "val") && (al_truthy(&(blk_edge_p)) || al_truthy(&(xa_air_v_has_fact_p(pfs, "fix"))))) { xa_air_ipa_lr_rng_join(
            old_r,
            (if al_truthy(&(has_a)) { xa_air_ipa_lr_val_rng(a, vrm) } else { sym("top") }),
            widen_p
        ) } else { sym("top") }) });
        let r_chg = (!(old_r == new_r));
        xa_air_ipa_hrel_merge_args(tgt, blk_edge_p, (if al_truthy(&(has_a)) { tail(args) } else { None }), tail(ps), al_wrap((idx + 1)), vrm, (if al_truthy(&(r_chg)) { map_put(nprng, k, new_r) } else { nprng }), widen_p, (if al_truthy(&(chg)) { chg } else { r_chg }))
    }
}

/// Merges call-site arguments into candidate `tgt`'s parameter range map during AIR-H IPA.
// local
fn xa_air_ipa_hrel_merge_site(tgt: Val, args: Val, cands: Val, vrm: Val, nprng: Val, widen_p: Val, chg: Val) -> Val {
    let cfn = cands.get(tgt);
    let r1 = if cfn.is_none() {
        cons(nprng, chg)
    } else {
        xa_air_ipa_hrel_merge_args(tgt, None, args, xa_air_fn_params(cfn), 0, vrm, nprng, widen_p, chg)
    };
    let pt = xa_air_wproof_partner(tgt);
    let pfn = (if pt.is_none() { None } else { cands.get(pt) });
    if pfn.is_none() {
        r1
    } else {
        xa_air_ipa_hrel_merge_args(pt, None, args, xa_air_fn_params(pfn), 0, vrm, head(r1), widen_p, tail(r1))
    }
}

/// Transfer one AIR-H block's instructions for relational `len-sub` + interval IPA.
// local
fn xa_air_ipa_hrel_insts(insts: Val, i: i64, n: i64, valtbl: Val, cands: Val, vrm: Val, st: Val, cm: Val, nprng: Val, nrel: Val, widen_p: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![vrm, st, cm, nprng, nrel, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let is_call = (
            ((op == "call") || (op == "call.u")) &&
            (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        );
        let tgt = (if al_truthy(&(is_call)) { xa_air_v_op_arg1(head(args)).to_string() } else { None });
        let mr = if tgt.is_none() {
            cons(nprng, chg)
        } else {
            xa_air_ipa_hrel_merge_site(tgt, tail(args), cands, vrm, nprng, widen_p, chg)
        };
        let lr = if tgt.is_none() {
            cons(nrel, tail(mr))
        } else {
            xa_air_ipa_lsub_site(tgt, tail(args), cands, st, nrel, tail(mr))
        };
        let rtn = if ((op == "call.rt") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            ""
        };
        let pvlen_p = if (rtn == "rt_b_i32_vec_len") {
            true
        } else {
            if (rtn == "rt_b_i64_vec_len") {
                true
            } else {
                if (rtn == "rt_b_u8_vec_len") {
                    true
                } else {
                    if (rtn == "rt_b_f64_vec_len") {
                        true
                    } else {
                        if (rtn == "rt_b_f32_vec_len") {
                            true
                        } else {
                            if (rtn == "rt_b_len") {
                                if pairp(tail(args)) {
                                    if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                                        {
                                            let fs = xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, args)), valtbl);
                                            al_or(xa_air_opt_licm_str_kind_p(fs), || xa_air_opt_licm_pvec_kind_p(fs))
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
        };
        let ctz_p = (
            (rtn == "rt_b_i64_ctz") ||
            (
                (rtn == "rt_b_i64_clz") ||
                (
                    (rtn == "rt_b_i64_popcnt") ||
                    ((rtn == "rt_b_u64_ctz") || ((rtn == "rt_b_u64_clz") || (rtn == "rt_b_u64_popcnt")))
                )
            )
        );
        let vrm1 = (if (!al_truthy(&(one))) { vrm } else { (if ((op == "h.const") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) { {
            let k = xa_air_v_op_arg1(head(args));
            if (al_truthy(&(xa_air_opt_kb_word_p(k))) &&
                (k >= -1152921504606846976) &&
                (k <= 1152921504606846975)) {
                map_put(vrm, d0, cons(k, k))
            } else {
                vrm
            }
        } } else { (if ((op == "h.str.len") || al_truthy(&(pvlen_p))) { map_put(vrm, d0, cons(0, 1152921504606846975)) } else { (if al_truthy(&(ctz_p)) { map_put(vrm, d0, cons(0, 64)) } else { (if (rtn == "rt_b_i32_vec_ref") { map_put(vrm, d0, cons(-2147483648, 2147483647)) } else { (if ((rtn == "rt_b_u8_vec_ref") || (rtn == "rt_b_char_code_at") || (rtn == "rt_b_bytes_u8_at")) { map_put(vrm, d0, cons(0, 255)) } else { (if (rtn == "rt_b_bytes_u16_at") { map_put(vrm, d0, cons(0, 65535)) } else { (if (rtn == "rt_b_bytes_u32_at") { map_put(vrm, d0, cons(0, 4294967295)) } else { (if ((op == "h.refine") && pairp(args)) { {
            let r = xa_air_ipa_lr_val_rng(head(args), vrm);
            if (al_eq(r, sym("bot")) || pairp(r)) {
                map_put(vrm, d0, r)
            } else {
                vrm
            }
        } } else { (if (((op == "h.fx.add") || (op == "h.fx.sub")) && pairp(args) && pairp(tail(args))) { {
            let ra = xa_air_ipa_lr_val_rng(nth(0, args), vrm);
            let rb = xa_air_ipa_lr_val_rng(nth(1, args), vrm);
            if (al_eq(ra, sym("bot")) || al_eq(rb, sym("bot"))) {
                map_put(vrm, d0, sym("bot"))
            } else if (pairp(ra) &&
                pairp(rb) &&
                (!head(ra).is_none()) &&
                (!tail(ra).is_none()) &&
                (!head(rb).is_none()) &&
                (!tail(rb).is_none())) {
                let sp = (op == "h.fx.sub");
                let lo0 = (if al_truthy(&(sp)) { (head(ra) - tail(rb)) } else { (head(ra) + head(rb)) });
                let hi0 = (if al_truthy(&(sp)) { (tail(ra) - head(rb)) } else { (tail(ra) + tail(rb)) });
                if ((lo0 >= -1152921504606846976) && (hi0 <= 1152921504606846975)) {
                    map_put(vrm, d0, cons(lo0, hi0))
                } else {
                    vrm
                }
            } else {
                vrm
            }
        } } else { (if ((op == "h.fx.shr") && pairp(args) && pairp(tail(args))) { {
            let ra = xa_air_ipa_lr_val_rng(nth(0, args), vrm);
            let rb = xa_air_ipa_lr_val_rng(nth(1, args), vrm);
            if (al_eq(ra, sym("bot")) || al_eq(rb, sym("bot"))) {
                map_put(vrm, d0, sym("bot"))
            } else if (pairp(ra) &&
                pairp(rb) &&
                (!head(rb).is_none()) &&
                (head(rb) == tail(rb)) &&
                (head(rb) >= 0) &&
                (head(rb) <= 60)) {
                let lo0 = (if head(ra).is_none() { None } else { xa_air_dp_sar_exact(head(ra), head(rb)) });
                let hi0 = (if tail(ra).is_none() { None } else { xa_air_dp_sar_exact(tail(ra), head(rb)) });
                if al_truthy(&(xa_air_ipa_lr_rng_ok_p(lo0, hi0))) {
                    map_put(vrm, d0, cons(lo0, hi0))
                } else {
                    vrm
                }
            } else {
                vrm
            }
        } } else { (if ((op == "h.fx.and") && pairp(args) && pairp(tail(args))) { {
            let r0 = xa_air_ipa_lr_val_rng(nth(0, args), vrm);
            let r1 = xa_air_ipa_lr_val_rng(nth(1, args), vrm);
            let nn0 = (pairp(r0) && ((!head(r0).is_none()) && (head(r0) >= 0)));
            let nn1 = (pairp(r1) && ((!head(r1).is_none()) && (head(r1) >= 0)));
            let hi0 = (if (al_truthy(&(nn0)) && (!tail(r0).is_none())) { tail(r0) } else { None });
            let hi1 = (if (al_truthy(&(nn1)) && (!tail(r1).is_none())) { tail(r1) } else { None });
            let nhi = (if ((!hi0.is_none()) && (!hi1.is_none())) { (if (hi0 < hi1) { hi0 } else { hi1 }) } else { (if (!hi0.is_none()) { hi0 } else { hi1 }) });
            if (al_truthy(&(nn0)) || al_truthy(&(nn1))) {
                map_put(vrm, d0, cons(0, nhi))
            } else {
                vrm
            }
        } } else { vrm }) }) }) }) }) }) }) }) }) }) }) });
        let st1 = (if (!al_truthy(&(one))) { st } else { (if ((op == "h.str.len") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { map_put(st, concat("lbv:", d0), cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(head(args)), st), 0)) } else { (if (al_truthy(&(pvlen_p)) && pairp(tail(args)) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) { map_put(st, concat("lbv:", d0), cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(nth(1, args)), st), 0)) } else { (if ((op == "h.refine") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { {
            let av = xa_air_v_op_arg1(head(args));
            let s1 = map_put(st, concat("ref:", d0), xa_air_opt_dp_ref_get(av, st));
            let lb = st.get(concat("lbv:", av));
            if lb.is_none() {
                s1
            } else {
                map_put(s1, concat("lbv:", d0), lb)
            }
        } } else { (if ((op == "h.fx.sub") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) { {
            let lb = st.get(concat("lbv:", xa_air_v_op_arg1(nth(0, args))));
            let ra = xa_air_ipa_lr_val_rng(nth(0, args), vrm);
            let rb = xa_air_ipa_lr_val_rng(nth(1, args), vrm);
            let k = (if (pairp(rb) && (!head(rb).is_none()) && (head(rb) == tail(rb))) { head(rb) } else { None });
            let no_wrap = (
                (!k.is_none()) &&
                (
                    pairp(ra) &&
                    (
                        (!head(ra).is_none()) &&
                        (
                            ((head(ra) - k) >= -1152921504606846976) &&
                            ((k >= 0) || ((!tail(ra).is_none()) && ((tail(ra) - k) <= 1152921504606846975)))
                        )
                    )
                )
            );
            if (pairp(lb) && al_truthy(&(no_wrap)) && ((tail(lb) + k) >= 0) && ((tail(lb) + k) <= 64)) {
                map_put(st, concat("lbv:", d0), cons(head(lb), (tail(lb) + k)))
            } else {
                st
            }
        } } else { st }) }) }) }) });
        let cop = if (al_truthy(&(one)) && pairp(args) && pairp(tail(args))) {
            xa_air_ipa_hrel_cmp(op)
        } else {
            None
        };
        let cm1 = (if cop.is_none() { cm } else { map_put(cm, d0, vec![cop, nth(0, args), nth(1, args)]) });
        xa_air_ipa_hrel_insts(insts, al_wrap((i + 1)), n, valtbl, cands, vrm1, st1, cm1, head(mr), head(lr), widen_p, tail(lr))
    }
}

/// Push one block-ref edge for AIR-H relational + interval IPA (back-edges to `b=0` merge into `nprng`/`nrel` too!).
// local
fn xa_air_ipa_hrel_push(nm: Val, op: Val, blkidx: Val, blks: Val, cands: Val, vrm: Val, st: Val, nprng: Val, nbrng: Val, nrel: Val, pst: Val, widen_p: Val, chg: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("blk-ref")))) {
        vec![nprng, nbrng, nrel, pst, chg]
    } else {
        let tbn = xa_air_v_op_arg1(op).to_string();
        let tbi = blkidx.get(tbn);
        if tbi.is_none() {
            vec![nprng, nbrng, nrel, pst, chg]
        } else {
            let ea = xa_air_v_op_arg2(op);
            let bps = xa_air_blk_params(al_vec_ref(blks, tbi));
            let b0_c = ((tbi == 0) && cands.contains_key(nm));
            let mr = if al_truthy(&(b0_c)) {
                xa_air_ipa_hrel_merge_args(nm, true, ea, bps, 0, vrm, nprng, widen_p, chg)
            } else {
                xa_air_ipa_hrel_merge_args(concat(nm, ":", tbn), true, ea, bps, 0, vrm, nbrng, widen_p, chg)
            };
            let lr = if al_truthy(&(b0_c)) {
                xa_air_ipa_lsub_site(nm, ea, cands, st, nrel, tail(mr))
            } else {
                cons(nrel, tail(mr))
            };
            let old = pst.get(tbi);
            let pst1 = (if old.is_none() { map_put(pst, tbi, cons(vrm, st)) } else { (if al_eq(old, sym("multi")) { pst } else { map_put(pst, tbi, sym("multi")) }) });
            vec![
                (if al_truthy(&(b0_c)) { head(mr) } else { nprng }),
                (if al_truthy(&(b0_c)) { nbrng } else { head(mr) }),
                head(lr),
                pst1,
                tail(lr)
            ]
        }
    }
}

/// Pushes every `sw-arm` and `default` target of an AIR-H `switch` terminator through `xa-air-ipa-hrel-push`.
// local
fn xa_air_ipa_hrel_push_sw(ops: Val, nm: Val, blkidx: Val, blks: Val, cands: Val, vr1: Val, st1: Val, np1: Val, nbrng: Val, nr1: Val, pst: Val, widen_p: Val, ch1: Val) -> Val {
    if ops.is_none() {
        vec![np1, nbrng, nr1, pst, ch1]
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        let tgt = (if al_eq(tg, sym("sw-arm")) { nth(2, op) } else { (if al_eq(tg, sym("blk-ref")) { op } else { None }) });
        if tgt.is_none() {
            xa_air_ipa_hrel_push_sw(tail(ops), nm, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1)
        } else {
            let e = xa_air_ipa_hrel_push(nm, tgt, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1);
            xa_air_ipa_hrel_push_sw(tail(ops), nm, blkidx, blks, cands, vr1, st1, nth(0, e), nth(1, e), nth(2, e), nth(3, e), widen_p, nth(4, e))
        }
    }
}

/// Transfer one AIR-H function in RPO during one IPA round.
// local
fn xa_air_ipa_hrel_rpo(fn_: Val, rpo: Val, pi: Val, cands: Val, prng: Val, brng: Val, rel_m: Val, pst: Val, ex: Val, nprng: Val, nbrng: Val, nrel: Val, widen_p: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![nprng, nbrng, nrel, chg]
    } else {
        let b = head(rpo);
        let nm = xa_air_fn_name(fn_).to_string();
        let blks = xa_air_fn_blocks(fn_);
        let blk = al_vec_ref(blks, b);
        let bn = xa_air_blk_name(blk).to_string();
        let idom = nth(1, pi);
        let be_m = nth(2, pi);
        let it = nth(3, pi);
        let is_be = be_m.contains_key(b);
        let bad = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), || it.contains_key(bn));
        let p0 = pst.get(b);
        let inh = (if al_truthy(&(bad)) { None } else { (if ((!al_truthy(&(is_be))) && pairp(p0)) { p0 } else { (if (b > 0) { {
            let d = idom.get(b);
            if d.is_none() {
                None
            } else {
                ex.get(d)
            }
        } } else { None }) }) });
        let v0 = (if pairp(inh) { head(inh) } else { HashMap::new() });
        let s0 = (if pairp(inh) { tail(inh) } else { HashMap::new() });
        let v1 = (if (b == 0) { tail(xa_air_ipa_lr_load_entry(
            nm,
            (cands.contains_key(nm) && (!al_truthy(&(bad)))),
            xa_air_blk_params(blk),
            0,
            HashMap::new(),
            prng,
            HashMap::new(),
            v0
        )) } else { (if al_truthy(&(is_be)) { tail(xa_air_ipa_lr_load_bp(
            concat(nm, ":", concat(bn, ":")),
            bad,
            xa_air_blk_params(blk),
            0,
            HashMap::new(),
            brng,
            HashMap::new(),
            v0
        )) } else { tail(xa_air_ipa_lr_load_bp(
            concat(nm, ":", concat(bn, ":")),
            bad,
            xa_air_blk_params(blk),
            0,
            HashMap::new(),
            nbrng,
            HashMap::new(),
            v0
        )) }) });
        let s1 = if ((b == 0) && cands.contains_key(nm) && (!al_truthy(&(bad)))) {
            xa_air_ipa_lsub_seed_ps(nm, xa_air_blk_params(blk), 0, xa_air_blk_params(blk), rel_m, true, s0)
        } else {
            s0
        };
        let ir = xa_air_ipa_hrel_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), xa_air_fn_valtbl(fn_), cands, v1, s1, HashMap::new(), nprng, nrel, widen_p, chg);
        let vr1 = nth(0, ir);
        let st1 = nth(1, ir);
        let cm1 = nth(2, ir);
        let np1 = nth(3, ir);
        let nr1 = nth(4, ir);
        let ch1 = nth(5, ir);
        let ex1 = map_put(ex, b, cons(vr1, st1));
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((top == "br") && pairp(tas) && pairp(tail(tas)) && pairp(tail(tail(tas)))) {
            let ci = if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) {
                cm1.get(xa_air_v_op_arg1(nth(0, tas)))
            } else {
                None
            };
            let vt = xa_air_ipa_lr_edge_rm(ci, true, vr1, HashMap::new());
            let vf = xa_air_ipa_lr_edge_rm(ci, None, vr1, HashMap::new());
            let e1 = xa_air_ipa_hrel_push(nm, nth(1, tas), xa_air_fn_blkidx(fn_), blks, cands, vt, st1, np1, nbrng, nr1, pst, widen_p, ch1);
            let e2 = xa_air_ipa_hrel_push(nm, nth(2, tas), xa_air_fn_blkidx(fn_), blks, cands, vf, st1, nth(0, e1), nth(1, e1), nth(2, e1), nth(3, e1), widen_p, nth(4, e1));
            xa_air_ipa_hrel_rpo(fn_, tail(rpo), pi, cands, prng, brng, rel_m, nth(3, e2), ex1, nth(0, e2), nth(1, e2), nth(2, e2), widen_p, nth(4, e2))
        } else if ((top == "jump") && pairp(tas)) {
            let e1 = xa_air_ipa_hrel_push(nm, nth(0, tas), xa_air_fn_blkidx(fn_), blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1);
            xa_air_ipa_hrel_rpo(fn_, tail(rpo), pi, cands, prng, brng, rel_m, nth(3, e1), ex1, nth(0, e1), nth(1, e1), nth(2, e1), widen_p, nth(4, e1))
        } else if ((top == "switch") && pairp(tas)) {
            let e1 = xa_air_ipa_hrel_push_sw(tail(tas), nm, xa_air_fn_blkidx(fn_), blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1);
            xa_air_ipa_hrel_rpo(fn_, tail(rpo), pi, cands, prng, brng, rel_m, nth(3, e1), ex1, nth(0, e1), nth(1, e1), nth(2, e1), widen_p, nth(4, e1))
        } else if (((top == "tailcall") || (top == "tailcall.u")) &&
            pairp(tas) &&
            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) {
            let tgt = xa_air_v_op_arg1(head(tas)).to_string();
            let mr = xa_air_ipa_hrel_merge_site(tgt, tail(tas), cands, vr1, np1, widen_p, ch1);
            let lr = xa_air_ipa_lsub_site(tgt, tail(tas), cands, st1, nr1, tail(mr));
            xa_air_ipa_hrel_rpo(fn_, tail(rpo), pi, cands, prng, brng, rel_m, pst, ex1, head(mr), nbrng, head(lr), widen_p, tail(lr))
        } else {
            xa_air_ipa_hrel_rpo(fn_, tail(rpo), pi, cands, prng, brng, rel_m, pst, ex1, np1, nbrng, nr1, widen_p, ch1)
        }
    }
}

/// Runs one whole-module AIR-H relational and interval IPA transfer round across `fns`.
// local
fn xa_air_ipa_hrel_round(fns: Val, pris: Val, cands: Val, prng: Val, brng: Val, rel_m: Val, nprng: Val, nbrng: Val, nrel: Val, widen_p: Val, chg: Val) -> Val {
    if fns.is_none() {
        vec![nprng, nbrng, nrel, chg]
    } else {
        let fn_ = head(fns);
        let pi = pris.get(xa_air_fn_name(fn_).to_string());
        let r = if pi.is_none() {
            vec![nprng, nbrng, nrel, chg]
        } else {
            xa_air_ipa_hrel_rpo(fn_, nth(0, pi), pi, cands, prng, brng, rel_m, HashMap::new(), HashMap::new(), nprng, nbrng, nrel, widen_p, chg)
        };
        xa_air_ipa_hrel_round(tail(fns), pris, cands, prng, brng, rel_m, nth(0, r), nth(1, r), nth(2, r), widen_p, nth(3, r))
    }
}

/// Narrows converged AIR-H parameter and block-parameter intervals up to `rem` rounds.
// local
fn xa_air_ipa_hrel_narrow(fns: Val, pris: Val, cands: Val, prng: Val, brng: Val, rel_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        cons(prng, rel_m)
    } else {
        let nr = xa_air_ipa_hrel_round(fns, pris, cands, prng, brng, rel_m, HashMap::new(), HashMap::new(), rel_m, None, None);
        let pr1 = xa_air_ipa_lr_narrow_inter(map_keys(prng), prng, nth(0, nr), HashMap::new());
        let br1 = if pr1.is_none() {
            None
        } else {
            xa_air_ipa_lr_narrow_inter(map_keys(brng), brng, nth(1, nr), HashMap::new())
        };
        if (pr1.is_none() || br1.is_none()) {
            cons(HashMap::new(), rel_m)
        } else {
            xa_air_ipa_hrel_narrow(fns, pris, cands, pr1, br1, rel_m, al_wrap((rem - 1)))
        }
    }
}

/// Iterates AIR-H relational and interval IPA to fixpoint (fail-closed at 36 rounds) then narrows.
// local
fn xa_air_ipa_hrel_fp(fns: Val, pris: Val, cands: Val, prng: Val, brng: Val, rel_m: Val, rnd: i64) -> Val {
    if (rnd >= 36) {
        None
    } else {
        let r = xa_air_ipa_hrel_round(fns, pris, cands, prng, brng, rel_m, prng, brng, rel_m, (rnd >= 12), None);
        if al_truthy(&(nth(3, r))) {
            xa_air_ipa_hrel_fp(fns, pris, cands, nth(0, r), nth(1, r), nth(2, r), al_wrap((rnd + 1)))
        } else {
            xa_air_ipa_hrel_narrow(fns, pris, cands, nth(0, r), nth(1, r), nth(2, r), 8)
        }
    }
}

/// Whole-module AIR-H relational `len(s) - K` + `(range lo hi)` IPA (returns `(prng . lsub)` or nil).
pub fn xa_air_ipa_hrel_mod(fns: Val, data: Val) -> Val {
    if (fns.is_none() || (!al_truthy(&(xa_air_ipa_hrel_any_h_p(fns))))) {
        None
    } else {
        let sc = xa_air_ipa2_scan_fns(fns, xa_air_ipa2_scan_data(data, HashMap::new()), HashMap::new());
        let cands = xa_air_ipa2_build_cands(fns, head(sc), tail(sc), HashMap::new());
        if (cands.len() == 0) {
            None
        } else {
            let res = xa_air_ipa_hrel_fp(fns, xa_air_ipa_lr_pris(fns, HashMap::new()), cands, HashMap::new(), HashMap::new(), HashMap::new(), 0);
            if (res.is_none() || ((head(res).len() == 0) && (tail(res).len() == 0))) {
                None
            } else {
                res
            }
        }
    }
}

/// Intra-procedural AIR-L interval propagation for already-loop-converted candidate `fn` (`b0` params already stamped).
// local
fn xa_air_ipa_hrel_loop_fp(fns: Val, pris: Val, blen: Val, brng: Val, rnd: i64) -> Val {
    if (rnd >= 24) {
        None
    } else {
        let r = xa_air_ipa_lr_round(
            fns,
            pris,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            blen,
            HashMap::new(),
            brng,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            blen,
            HashMap::new(),
            brng,
            HashMap::new(),
            (rnd >= 8),
            None
        );
        if al_truthy(&(nth(6, r))) {
            xa_air_ipa_hrel_loop_fp(fns, pris, nth(2, r), nth(4, r), al_wrap((rnd + 1)))
        } else {
            nth(
                4,
                xa_air_ipa_lr_narrow(
                    fns,
                    pris,
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new(),
                    nth(2, r),
                    HashMap::new(),
                    nth(4, r),
                    HashMap::new(),
                    6
                )
            )
        }
    }
}

/// Stamps intra-procedural AIR-L loop-header parameter ranges onto an already-loop-converted candidate.
// local
fn xa_air_ipa_hrel_stamp_loops(fn_: Val) -> Val {
    let nm = xa_air_fn_name(fn_).to_string();
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let pris = xa_air_ipa_lr_pris(vec![fn_], HashMap::new());
    let pi = pris.get(nm);
    if (pi.is_none() || ((nth(2, pi)).len() == 0)) {
        fn_
    } else {
        let brng = xa_air_ipa_hrel_loop_fp(vec![fn_], pris, HashMap::new(), HashMap::new(), 0);
        if (brng.is_none() || (brng.len() == 0)) {
            fn_
        } else {
            let ed = xa_air_ipa_lr_stamp_blks(
                nm,
                blks,
                1,
                nb,
                true,
                nth(3, pi),
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                brng,
                HashMap::new()
            );
            if (ed.len() == 0) {
                fn_
            } else {
                xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_merge_blks(blks, 0, nb, ed, None))
            }
        }
    }
}

/// Apply converged AIR-H `(prng . lsub)` seeds under key `knm` (base fn name for `__pwf` twins) to AIR-L candidate `fn`.
pub fn xa_air_ipa_hrel_apply_one(fn_: Val, knm: Val, hrel: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((nb == 0) || (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_))))) {
        fn_
    } else {
        let b0 = blks[0];
        let b0n = xa_air_blk_name(b0).to_string();
        let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "handler"))) || it.contains_key(b0n)) {
            fn_
        } else {
            let prng = head(hrel);
            let rel_m = tail(hrel);
            let fp_r = xa_air_ipa_lr_stamp_ps(xa_air_fn_params(fn_), knm, 0, HashMap::new(), prng, None, None);
            let bp_r = xa_air_ipa_lr_stamp_ps(xa_air_blk_params(b0), knm, 0, HashMap::new(), prng, None, None);
            let rseed = xa_air_ipa_lsub_seed_ps(knm, head(bp_r), 0, head(bp_r), rel_m, None, HashMap::new());
            let has_rel = (rseed.len() > 0);
            if ((!al_truthy(&(tail(fp_r)))) && (!al_truthy(&(tail(bp_r)))) && (!al_truthy(&(has_rel)))) {
                fn_
            } else {
                let nb0 = if al_truthy(&(tail(bp_r))) {
                    xa_air_mk_blk(
                        0,
                        xa_air_blk_name(b0),
                        head(bp_r),
                        xa_air_blk_insts(b0),
                        xa_air_blk_term(b0),
                        xa_air_blk_attrs(b0)
                    )
                } else {
                    b0
                };
                let nblks = if al_truthy(&(tail(bp_r))) {
                    xa_air_opt_h_merge_blks(blks, 0, nb, map_put(HashMap::new(), 0, nb0), None)
                } else {
                    blks
                };
                let fn1 = if (al_truthy(&(tail(fp_r))) || al_truthy(&(tail(bp_r)))) {
                    xa_air_opt_rebuild_fn(
                        xa_air_mk_fn(
                            xa_air_fn_name(fn_),
                            head(fp_r),
                            xa_air_fn_rets(fn_),
                            xa_air_fn_effects(fn_),
                            xa_air_fn_caps(fn_),
                            nblks,
                            HashMap::new(),
                            None,
                            HashMap::new(),
                            xa_air_fn_attrs(fn_)
                        ),
                        nblks
                    )
                } else {
                    fn_
                };
                let fn2 = (if (nb > 1) { xa_air_ipa_hrel_stamp_loops(fn1) } else { fn1 });
                if al_truthy(&(has_rel)) {
                    xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core_rel(xa_air_opt_l_sr(fn2), rseed))
                } else if (al_truthy(&(tail(fp_r))) || al_truthy(&(tail(bp_r)))) {
                    xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core(xa_air_opt_l_sr(fn2)))
                } else {
                    fn2
                }
            }
        }
    }
}

