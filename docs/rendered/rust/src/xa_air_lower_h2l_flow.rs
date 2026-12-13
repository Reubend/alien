// [Alien pure view (rust) | 236 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Keep function-signature names reserved even in parsed AIR where only block parameters are indexed.
// local
fn xa_air_h2l_reserve_params(ps: Val, used: Val) -> Val {
    if ps.is_none() {
        used
    } else {
        let name = head(head(ps));
        xa_air_h2l_reserve_params(tail(ps), (if used.contains_key(name) { used } else { xa_sb_put(name, true, used) }))
    }
}

/// Shortlist box producers before edge kind propagation. An immediate runtime callee cannot change under SSA substitution.
pub fn xa_air_h2l_f64_site_p(op: Val, args: Val) -> Val {
    if (op == "h.f64.box") {
        true
    } else {
        if (op == "call.rt") {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    {
                        let callee = xa_air_v_op_arg1(head(args)).to_string();
                        if (callee == "rt_b_at") {
                            true
                        } else {
                            if (callee == "rt_b_f32_vec_ref") {
                                true
                            } else {
                                al_or(
                                    string_eq_at(callee, 0, "rt_b_f64"),
                                    || if (callee == "rt_b_bits_to_f64") {
                                        true
                                    } else {
                                        if (callee == "rt_ffi_read_f64") {
                                            true
                                        } else {
                                            if (callee == "rt_ffi_read_f32") {
                                                true
                                            } else {
                                                (if (callee == "rt_ffi_f64_dot_ptr") { true } else { xa_word_rt_f64_p(callee) })
                                            }
                                        }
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
    }
}

/// Propagate known kinds (fixnum immediates or typed variables) from a single predecessor's branch
/// arguments to target block parameters.
pub fn xa_air_h2l_prop_param_kinds(params: Val, args: Val, kind_map: Val) -> Val {
    if (params.is_none() || args.is_none()) {
        kind_map
    } else {
        let pnm = nth(0, head(params));
        let a = head(args);
        let ak = (if al_eq(xa_air_v_op_tag(a), sym("imm-i")) { "fix" } else { (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_sb_get_val(xa_air_v_op_arg1(a), kind_map) } else { None }) });
        let nkm = if ((!ak.is_none()) && (xa_sb_has_p(pnm, kind_map)).is_none()) {
            xa_sb_put(pnm, ak, kind_map)
        } else {
            kind_map
        };
        xa_air_h2l_prop_param_kinds(tail(params), tail(args), nkm)
    }
}

/// Propagate kinds along a non-handler block's only forward edge. Instruction-level targets may have extra edges.
// local
fn xa_air_h2l_prop_single_pred(blocks: Val, b: Val, nb: Val, emap: Val, irefs: Val, kind_map: Val) -> Val {
    if (b >= nb) {
        kind_map
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let bname = xa_air_blk_name(blk);
        let edges = (if pairp(ps) { emap.get(bname) } else { None });
        let edge = (if (pairp(edges) && tail(edges).is_none()) { head(edges) } else { None });
        let nkm = if (pairp(edge) &&
                (head(edge) < b) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                (!irefs.contains_key(bname)) &&
                (xa_list_len(ps) == xa_list_len(tail(edge)))) {
            xa_air_h2l_prop_param_kinds(ps, tail(edge), kind_map)
        } else {
            kind_map
        };
        xa_air_h2l_prop_single_pred(blocks, al_wrap((b + 1)), nb, emap, irefs, nkm)
    }
}

/// Record terminator edges as target -> list of (source index . arguments), including repeated switch targets.
// local
fn xa_air_h2l_rec_edge_args(ops: Val, b: Val, emap: Val) -> Val {
    if ops.is_none() {
        emap
    } else {
        let opnd = head(ops);
        if al_eq(xa_air_v_op_tag(opnd), sym("blk-ref")) {
            let tname = nth(1, opnd);
            xa_air_h2l_rec_edge_args(tail(ops), b, map_put(emap, tname, cons(cons(b, nth(2, opnd)), emap.get(tname))))
        } else if (pairp(opnd) && al_eq(head(opnd), sym("sw-arm"))) {
            xa_air_h2l_rec_edge_args(cons(nth(2, opnd), tail(ops)), b, emap)
        } else {
            xa_air_h2l_rec_edge_args(tail(ops), b, emap)
        }
    }
}

/// Add the blocks named by blk-ref operands (bare or inside sw-arm groups) of one non-terminator instruction (catch
/// handlers, h.case arms) to `acc`.
pub fn xa_air_h2l_mark_inst_blkrefs(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        let tag = (if pairp(o) { head(o) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            xa_air_h2l_mark_inst_blkrefs(tail(ops), xa_sb_put(head(tail(o)), true, acc))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_h2l_mark_inst_blkrefs(cons(nth(2, o), tail(ops)), acc)
        } else {
            xa_air_h2l_mark_inst_blkrefs(tail(ops), acc)
        }
    }
}

/// True iff every recorded edge passes exactly np arguments.
pub fn xa_air_h2l_mp_edges_arity_p(edges: Val, np: Val) -> Val {
    if edges.is_none() {
        true
    } else if (xa_list_len(tail(head(edges))) == np) {
        xa_air_h2l_mp_edges_arity_p(tail(edges), np)
    } else {
        None
    }
}

/// Convert recorded edge list `((src . args) ...)` into a list of argument vectors for O(1) param indexing.
pub fn xa_air_h2l_mp_edges_vecs(edges: Val, acc: Val) -> Val {
    if edges.is_none() {
        reverse(acc)
    } else {
        xa_air_h2l_mp_edges_vecs(tail(edges), cons(xa_air_list_to_vec(tail(head(edges))), acc))
    }
}

/// Param blocks eligible for edge-based kind inference: (bname params edge-vecs) in forward block order for each
/// non-entry, non-handler block that no instruction operand names and whose recorded edges all pass one arg per param.
pub fn xa_air_h2l_mp_cands(blocks: Val, b: Val, nb: Val, emap: Val, irefs: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let ps = xa_air_blk_params(blk);
        let edges = xa_sb_get_val(bname, emap);
        let ok = if pairp(ps) {
            if pairp(edges) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
                    if (xa_sb_get_val(bname, irefs)).is_none() {
                        xa_air_h2l_mp_edges_arity_p(edges, xa_list_len(ps))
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
        xa_air_h2l_mp_cands(blocks, al_wrap((b + 1)), nb, emap, irefs, if al_truthy(&(ok)) {
            cons(vec![bname, ps, xa_air_h2l_mp_edges_vecs(edges, None)], acc)
        } else {
            acc
        })
    }
}

/// Add the val-typed params of one candidate block that have no kind yet to the candidate set.
pub fn xa_air_h2l_mp_cset_params(ps: Val, kind_map: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let pnm = nth(0, head(ps));
        xa_air_h2l_mp_cset_params(tail(ps), kind_map, if (al_truthy(&(xa_sb_has_p(pnm, kind_map))) || (!((nth(1, head(ps))).to_string() == "val"))) {
            acc
        } else {
            xa_sb_put(pnm, true, acc)
        })
    }
}

/// Set of all not-yet-kinded params of the candidate blocks.
pub fn xa_air_h2l_mp_cset(cands: Val, kind_map: Val, acc: Val) -> Val {
    if cands.is_none() {
        acc
    } else {
        xa_air_h2l_mp_cset(tail(cands), kind_map, xa_air_h2l_mp_cset_params(nth(1, head(cands)), kind_map, acc))
    }
}

/// Canonical name of a kind that edge-based param inference propagates (fixnums, boxed `f64`, the list family, the
/// vector family, strings, symbols, maps and typed vectors; the `str`/`sym` kind aliases of `h.check` canonicalize),
/// else nil. A param every edge feeds a boxed `f64` (an `if`/`cond` join of f64 arms, a loop-carried float) becomes an
/// `f64` param: its consumers take the inline unboxed path and `xa-air-h2l-fp-select` may unbox it entirely.
pub fn xa_air_h2l_mp_kind(k: Val) -> Val {
    if (k == "str") {
        "string"
    } else if (k == "sym") {
        "symbol"
    } else if ((k == "fix") ||
        (k == "bigint") ||
        (k == "int") ||
        (k == "number") ||
        (k == "f64") ||
        (k == "pair") ||
        (k == "nil") ||
        (k == "list") ||
        (k == "vec") ||
        (k == "struct") ||
        (k == "raw-f64-struct") ||
        (k == "raw-i64-struct") ||
        (k == "string") ||
        (k == "symbol") ||
        (k == "map") ||
        (k == "future") ||
        (k == "i64-vec") ||
        (k == "f64-vec") ||
        (k == "f32-vec") ||
        (k == "i32-vec") ||
        (k == "u8-vec")) {
        k
    } else {
        None
    }
}

/// True for the members of the integer family (`fix`, `bigint`, `int`).
pub fn xa_air_h2l_mp_int_fam_p(k: Val) -> Val {
    ((k == "fix") || ((k == "bigint") || (k == "int")))
}

/// True for the members of the numeric family (`fix`, `bigint`, `int`, `f64`, `number`).
pub fn xa_air_h2l_mp_num_fam_p(k: Val) -> Val {
    al_or(xa_air_h2l_mp_int_fam_p(k), || ((k == "f64") || (k == "number")))
}

/// True for the members of the list family (`pair`, `nil`, `list`).
pub fn xa_air_h2l_mp_list_fam_p(k: Val) -> Val {
    ((k == "pair") || ((k == "nil") || (k == "list")))
}

/// True for the members of the vector family (every one a tag-5 object with subtag 104, 120 or 152).
pub fn xa_air_h2l_mp_vec_fam_p(k: Val) -> Val {
    ((k == "vec") || ((k == "struct") || ((k == "raw-f64-struct") || (k == "raw-i64-struct"))))
}

/// Kind of one edge argument under the current assumption: a propagated kind (`xa-air-h2l-mp-kind`; fixnum literals
/// count as "fix"), 'top (undecided candidate param) or 'none.
pub fn xa_air_h2l_mp_arg_kind(a: Val, kind_map: Val, cset: Val, pk: Val) -> Val {
    let tg = xa_air_v_op_tag(a);
    if al_eq(tg, sym("imm-i")) {
        if al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a)))) {
            "fix"
        } else {
            sym("none")
        }
    } else if al_eq(tg, sym("imm-nil")) {
        "nil"
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(a);
        let k = xa_sb_get_val(vn, kind_map);
        if (!k.is_none()) {
            let ck = xa_air_h2l_mp_kind(k);
            if ck.is_none() {
                sym("none")
            } else {
                ck
            }
        } else {
            let p = xa_sb_get_val(vn, pk);
            if (!p.is_none()) {
                p
            } else if al_truthy(&(xa_sb_has_p(vn, cset))) {
                sym("top")
            } else {
                sym("none")
            }
        }
    } else {
        sym("none")
    }
}

/// Lattice join of edge kinds: 'top is the identity, 'none absorbs, equal kinds stay, two members of the list or vector
/// family widen to `list` or `vec`, and any other pair is 'none.
pub fn xa_air_h2l_mp_meet(acc: Val, k: Val) -> Val {
    if al_eq(k, sym("top")) {
        acc
    } else if al_eq(acc, sym("top")) {
        k
    } else if (al_eq(acc, sym("none")) || al_eq(k, sym("none"))) {
        sym("none")
    } else if (acc == k) {
        acc
    } else if (al_truthy(&(xa_air_h2l_mp_list_fam_p(acc))) && al_truthy(&(xa_air_h2l_mp_list_fam_p(k)))) {
        "list"
    } else if (al_truthy(&(xa_air_h2l_mp_vec_fam_p(acc))) && al_truthy(&(xa_air_h2l_mp_vec_fam_p(k)))) {
        "vec"
    } else if (al_truthy(&(xa_air_h2l_mp_int_fam_p(acc))) && al_truthy(&(xa_air_h2l_mp_int_fam_p(k)))) {
        "int"
    } else if (al_truthy(&(xa_air_h2l_mp_num_fam_p(acc))) && al_truthy(&(xa_air_h2l_mp_num_fam_p(k)))) {
        "number"
    } else {
        sym("none")
    }
}

/// Meet of argument j over every edge argument vector.
pub fn xa_air_h2l_mp_edges_meet(edges: Val, j: Val, kind_map: Val, cset: Val, pk: Val, acc: Val) -> Val {
    if (edges.is_none() || al_eq(acc, sym("none"))) {
        acc
    } else {
        xa_air_h2l_mp_edges_meet(tail(edges), j, kind_map, cset, pk, xa_air_h2l_mp_meet(acc, xa_air_h2l_mp_arg_kind(al_vec_ref(head(edges), j), kind_map, cset, pk)))
    }
}

/// Re-evaluate the candidate params of one block; returns (pk . changed). States only descend (top -> kind -> family
/// kind -> none), so params already at `'none` are skipped immediately.
pub fn xa_air_h2l_mp_update_params(ps: Val, j: Val, edges: Val, kind_map: Val, cset: Val, pk: Val, changed: Val) -> Val {
    if ps.is_none() {
        cons(pk, changed)
    } else {
        let pnm = nth(0, head(ps));
        if (!(al_truthy(&(xa_sb_has_p(pnm, cset))))) {
            xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, pk, changed)
        } else {
            let cur0 = xa_sb_get_val(pnm, pk);
            if al_eq(cur0, sym("none")) {
                xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, pk, changed)
            } else {
                let cur = (if cur0.is_none() { sym("top") } else { cur0 });
                let nk = xa_air_h2l_mp_edges_meet(edges, j, kind_map, cset, pk, sym("top"));
                if (al_eq(nk, sym("top")) || (nk == cur)) {
                    xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, pk, changed)
                } else {
                    xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, xa_sb_put(pnm, nk, pk), true)
                }
            }
        }
    }
}

/// One pass over all candidate blocks; returns (pk . changed).
pub fn xa_air_h2l_mp_pass(cands: Val, kind_map: Val, cset: Val, pk: Val, changed: Val) -> Val {
    if cands.is_none() {
        cons(pk, changed)
    } else {
        let c = head(cands);
        let r = xa_air_h2l_mp_update_params(nth(1, c), 0, nth(2, c), kind_map, cset, pk, changed);
        xa_air_h2l_mp_pass(tail(cands), kind_map, cset, head(r), tail(r))
    }
}

/// Iterate passes to the greatest fixpoint; a run that has not converged within `iters` passes infers nothing.
pub fn xa_air_h2l_mp_fix(cands: Val, kind_map: Val, cset: Val, pk: Val, iters: Val) -> Val {
    let r = xa_air_h2l_mp_pass(cands, kind_map, cset, pk, None);
    if tail(r).is_none() {
        head(r)
    } else if (iters <= 0) {
        HashMap::new()
    } else {
        xa_air_h2l_mp_fix(cands, kind_map, cset, head(r), al_wrap((iters - 1)))
    }
}

/// Copy the params that settled on a concrete kind into the kind map.
pub fn xa_air_h2l_mp_merge(ks: Val, pk: Val, kind_map: Val) -> Val {
    if ks.is_none() {
        kind_map
    } else {
        let k = xa_sb_get_val(head(ks), pk);
        xa_air_h2l_mp_merge(tail(ks), pk, (if stringp(k) { xa_sb_put(head(ks), k, kind_map) } else { kind_map }))
    }
}

/// Edge-based kinds for params of multi-predecessor blocks (loop headers, joins): a param gets the join of the kinds
/// every incoming terminator edge passes, with params passed around a cycle optimistically assumed to agree until some
/// edge disagrees (`sc` is the edge pair from xa-air-h2l-scan-meta). Lets h2l drop tag checks on loop-carried typed counters,
/// accumulators and lists (a `list` param tested non-nil is a pair).
pub fn xa_air_h2l_prop_multi_pred(blocks: Val, nb: Val, sc: Val, kind_map: Val) -> Val {
    let cands = xa_air_h2l_mp_cands(blocks, 1, nb, head(sc), tail(sc), None);
    let cset = xa_air_h2l_mp_cset(cands, kind_map, HashMap::new());
    if (cset.len() == 0) {
        kind_map
    } else {
        let pk = xa_air_h2l_mp_fix(cands, kind_map, cset, HashMap::new(), al_wrap((al_wrap((4 * cset.len())) + 4)));
        xa_air_h2l_mp_merge(map_keys(pk), pk, kind_map)
    }
}

/// Classify an instruction as an inline unboxed-f64 consumer (`'unbox`, `'sqrt` (one f64 operand: `f64sqrt`,
/// `f64->bits`, `f64->int` or `int`), `'f64-to-str`, `'f64-set`, `'f64-push` (an inline float append), `'bin` or the
/// `f64-vec-axpy` / `f64-vec-scale` scalar kinds of `xa-air-h2l-f64v-sc-site`) that can read `f64-unbox-map` directly.
pub fn xa_air_h2l_is_f64_consumer_op_p(op: Val, args: Val, dsts: Val, attrs: Val, valtbl: Val) -> Val {
    if ((op == "h.f64.unbox") &&
        (xa_list_len(args) == 1) &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (xa_air_v_op_type(nth(0, args), valtbl) == "val") &&
        (xa_air_v_dst_type(head(dsts)) == "f64")) {
        sym("unbox")
    } else if ((op == "call.rt") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        al_truthy(&({
            let d0ty = xa_air_v_dst_type(head(dsts));
            (d0ty.is_none() || (d0ty == "val"))
        })) &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))) {
        let cname = (xa_air_v_op_arg1(nth(0, args))).to_string();
        let ca = xa_air_v_get_attr(attrs, "cap");
        if ((ca.is_none() || (tail(ca).to_string() == "ffi")) &&
            ((cname == "rt_ffi_write_f64") || (cname == "rt_ffi_write_f32")) &&
            (xa_list_len(args) == 4) &&
            (!((nth(0, head(dsts))).is_none())) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(3, args), valtbl) == "val")) {
            sym("f64-set")
        } else if (!ca.is_none()) {
            None
        } else if (!((xa_air_h2l_f64v_sc_site(cname, args, nth(0, head(dsts)), valtbl)).is_none())) {
            head(xa_air_h2l_f64v_sc_site(cname, args, nth(0, head(dsts)), valtbl))
        } else if ((!xa_air_h2l_f64_un_lop(cname).is_none()) &&
            (xa_list_len(args) == 2) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            sym("sqrt")
        } else if ((cname == "rt_b_f64_to_str") &&
            (xa_list_len(args) == 2) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            sym("f64-to-str")
        } else if (((cname == "rt_fbip_f64_vec_set") || (cname == "rt_fbip_f32_vec_set")) &&
            (xa_list_len(args) == 4) &&
            (!((nth(0, head(dsts))).is_none())) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(3, args), valtbl) == "val")) {
            sym("f64-set")
        } else if al_truthy(&(xa_air_h2l_word_pushf_p(cname, args, valtbl, nth(0, head(dsts))))) {
            sym("f64-push")
        } else if al_truthy(&(xa_air_h2l_word_f2b_p(cname, args, valtbl, nth(0, head(dsts))))) {
            sym("sqrt")
        } else if al_truthy(&(xa_air_h2l_f2i_p(cname, args, valtbl, nth(0, head(dsts))))) {
            sym("sqrt")
        } else if (((!xa_air_h2l_f64_bin_lop(cname).is_none()) || (!xa_air_h2l_f64_cmp_pred(cname).is_none())) &&
            (xa_list_len(args) == 3) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
            sym("bin")
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether an instruction produces a boxed `f64` (`h.f64.box`, known-f64 `f64` math/sqrt, `rt_b_f64`, a
/// typed `f64-vec` element read, or `f64-vec-sum` / `f64-vec-dot`) eligible for box elision.
pub fn xa_air_h2l_is_f64_box_cand_p(op: Val, args: Val, orig_args: Val, dsts: Val, attrs: Val, valtbl: Val, blocks: Val, kmap: Val) -> Val {
    if (!(pairp(dsts) && tail(dsts).is_none())) {
        None
    } else {
        let d0ty = xa_air_v_dst_type(head(dsts));
        if ((op == "h.f64.box") &&
            (xa_list_len(args) == 1) &&
            (xa_air_v_op_type(nth(0, args), valtbl) == "f64") &&
            (d0ty.is_none() || (d0ty == "val")) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) {
            true
        } else if ((op == "call.rt") &&
            (d0ty.is_none() || (d0ty == "val")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))) {
            let cname = (xa_air_v_op_arg1(nth(0, args))).to_string();
            let ca = xa_air_v_get_attr(attrs, "cap");
            if ((ca.is_none() || (tail(ca).to_string() == "ffi")) &&
                (al_truthy(&(xa_air_h2l_ffi_f64_read_p(cname, args, valtbl))) ||
                    al_truthy(&(xa_air_h2l_ffi_f64_dot_p(cname, args, nth(0, head(dsts)), valtbl))))) {
                true
            } else if (!ca.is_none()) {
                None
            } else if al_truthy(&(xa_air_h2l_fma_inline_p(cname, args, orig_args, kmap))) {
                true
            } else if ((!xa_air_h2l_f64_bin_lop(cname).is_none()) &&
                (xa_list_len(args) == 3) &&
                (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
                if al_truthy(&(al_or(
                        xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
                        || xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
                    ))) {
                    al_or(
                        xa_air_h2l_op_is_kind_p(nth(2, orig_args), kmap, "f64"),
                        || xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "f64")
                    )
                } else {
                    None
                }
            } else if ((!xa_air_h2l_f64_un_lop(cname).is_none()) &&
                (xa_list_len(args) == 2) &&
                (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
                al_or(
                    xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
                    || xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
                )
            } else if (((cname == "rt_b_f64") || (cname == "rt_b_f64_i64")) &&
                (xa_list_len(args) == 2) &&
                (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
                true
            } else if al_truthy(&(xa_air_h2l_tvec_float_p(xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl)))) {
                true
            } else if al_truthy(&(xa_air_h2l_f64v_red_p(cname, args, nth(0, head(dsts)), valtbl))) {
                true
            } else if al_truthy(&(xa_air_h2l_word_f64_p(cname, args, valtbl))) {
                true
            } else if al_truthy(&(xa_air_h2l_word_b2f_p(cname, args, valtbl))) {
                true
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Boxes of raw f64 parameters may unbox from their dominating parameter in every block.
// local
fn xa_air_h2l_pbox_add(op: Val, dst: Val, args: Val, valtbl: Val, pbox: Val) -> Val {
    if ((op == "h.f64.box") &&
        pairp(args) &&
        tail(args).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        let name = xa_air_v_op_arg1(head(args));
        let ve = xa_air_v_val_entry(name, valtbl);
        if ((!ve.is_none()) &&
            ((nth(1, ve)).to_string() == "f64") &&
            ((nth(5, ve)).to_string() == "param")) {
            map_put(pbox, dst, name)
        } else {
            pbox
        }
    } else {
        pbox
    }
}

/// Confirm post-propagation box-elision candidates and collect raw parameter boxes from the same shortlist.
// local
fn xa_air_h2l_f64_sites(sites: Val, valtbl: Val, blocks: Val, subst: Val, kmap: Val, def_blk: Val, cands: Val, pbox: Val) -> Val {
    if sites.is_none() {
        vec![def_blk, cands, pbox]
    } else {
        let site = head(sites);
        let ins = tail(site);
        let dsts = xa_air_inst_dsts(ins);
        let dst = head(head(dsts));
        let op = xa_air_inst_op(ins).to_string();
        let orig_args = xa_air_inst_args(ins);
        let args = xa_air_h2l_subst_ops(orig_args, subst);
        let cand = xa_air_h2l_is_f64_box_cand_p(op, args, orig_args, dsts, xa_air_inst_attrs(ins), valtbl, blocks, kmap);
        xa_air_h2l_f64_sites(tail(sites), valtbl, blocks, subst, kmap, (if al_truthy(&(cand)) { map_put(def_blk, dst, head(site)) } else { def_blk }), (if al_truthy(&(cand)) { cons(dst, cands) } else { cands }), xa_air_h2l_pbox_add(op, dst, orig_args, valtbl, pbox))
    }
}

/// Mark every SSA variable (and its substitution root) referenced in arbitrary operands or terminators as
/// requiring a boxed representation.
pub fn xa_air_h2l_mark_vars_stk(stk: Val, subst: Val, must_box: Val) -> Val {
    if stk.is_none() {
        must_box
    } else {
        let opnd = head(stk);
        let rem = tail(stk);
        if (!pairp(opnd)) {
            xa_air_h2l_mark_vars_stk(rem, subst, must_box)
        } else {
            let tag = head(opnd);
            if al_eq(tag, sym("var")) {
                let vn = nth(1, opnd);
                let rv = xa_air_h2l_resolve_var(vn, subst, 0);
                let mb1 = xa_sb_put(vn, true, must_box);
                xa_air_h2l_mark_vars_stk(rem, subst, (if (rv == vn) { mb1 } else { xa_sb_put(rv, true, mb1) }))
            } else if al_eq(tag, sym("blk-ref")) {
                xa_air_h2l_mark_vars_stk(xa_append_fast(nth(2, opnd), rem), subst, must_box)
            } else if al_eq(tag, sym("sw-arm")) {
                xa_air_h2l_mark_vars_stk(cons(nth(2, opnd), rem), subst, must_box)
            } else {
                xa_air_h2l_mark_vars_stk(rem, subst, must_box)
            }
        }
    }
}

/// Mark an f64 consumer operand as `must-box` if it crosses a basic-block boundary, differs from its
/// substitution alias, or pairs with a non-f64 sibling.
pub fn xa_air_h2l_mark_f64_arg(opnd: Val, orig_opnd: Val, b: Val, other_op: Val, other_orig_op: Val, is_bin: Val, def_blk: Val, kmap: Val, pbox: Val, must_box: Val) -> Val {
    let mb0 = if (al_eq(xa_air_v_op_tag(orig_opnd), sym("var")) &&
            ((!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) ||
                (!(xa_air_v_op_arg1(orig_opnd) == xa_air_v_op_arg1(opnd))))) {
        xa_sb_put(xa_air_v_op_arg1(orig_opnd), true, must_box)
    } else {
        must_box
    };
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        mb0
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let db = xa_sb_get_val(vn, def_blk);
        if ((db.is_none() || (db > b)) && (!(al_truthy(&(xa_sb_has_p(vn, pbox)))))) {
            xa_sb_put(vn, true, mb0)
        } else if (al_truthy(&(is_bin)) &&
            (!(al_truthy(&(xa_air_h2l_op_is_kind_p(other_orig_op, kmap, "f64"))) ||
                al_truthy(&(xa_air_h2l_op_is_kind_p(other_op, kmap, "f64")))))) {
            xa_sb_put(vn, true, mb0)
        } else {
            mb0
        }
    }
}

/// Scan a block's instructions to mark every SSA value that escapes an intra-block unboxed f64 consumer
/// as `must-box`.
pub fn xa_air_h2l_scan_f64_uses_insts(insts: Val, i: Val, n: Val, b: Val, valtbl: Val, subst: Val, def_blk: Val, kmap: Val, pbox: Val, must_box: Val) -> Val {
    if (i >= n) {
        must_box
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let orig_args = xa_air_inst_args(ins);
        let args = xa_air_h2l_subst_ops(orig_args, subst);
        let ckind = (if ((op == "h.check") &&
            al_truthy(&(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap)))) { sym("skip") } else { (if ((op == "call.rt") &&
            pairp(dsts) &&
            (xa_air_v_get_attr(xa_air_inst_attrs(ins), "cap")).is_none() &&
            al_truthy(&(xa_air_h2l_fma_inline_p(xa_air_v_callee_name(args), args, orig_args, kmap)))) { sym("fma") } else { xa_air_h2l_is_f64_consumer_op_p(op, args, dsts, xa_air_inst_attrs(ins), valtbl) }) });
        let nmb = (if al_eq(ckind, sym("skip")) { must_box } else { (if al_eq(ckind, sym("unbox")) { xa_air_h2l_mark_f64_arg(nth(0, args), nth(0, orig_args), b, None, None, None, def_blk, kmap, pbox, must_box) } else { (if al_eq(ckind, sym("sqrt")) { xa_air_h2l_mark_f64_arg(nth(1, args), nth(1, orig_args), b, None, None, None, def_blk, kmap, pbox, must_box) } else { (if al_eq(ckind, sym("f64-to-str")) { xa_air_h2l_mark_f64_arg(nth(1, args), nth(1, orig_args), b, None, None, None, def_blk, kmap, pbox, must_box) } else { (if al_eq(ckind, sym("f64-set")) { {
            let mb1 = xa_air_h2l_mark_vars_stk(vec![nth(1, orig_args), nth(2, orig_args)], subst, must_box);
            xa_air_h2l_mark_f64_arg(nth(3, args), nth(3, orig_args), b, None, None, None, def_blk, kmap, pbox, mb1)
        } } else { (if al_eq(ckind, sym("f64-push")) { {
            let mb1 = xa_air_h2l_mark_vars_stk(vec![nth(1, orig_args)], subst, must_box);
            xa_air_h2l_mark_f64_arg(nth(2, args), nth(2, orig_args), b, None, None, None, def_blk, kmap, pbox, mb1)
        } } else { (if (al_eq(ckind, sym("f64-sc1")) || al_eq(ckind, sym("f64-sc2"))) { {
            let si = xa_air_h2l_f64v_sc_idx(ckind);
            xa_air_h2l_mark_f64_arg(nth(si, args), nth(si, orig_args), b, None, None, None, def_blk, kmap, pbox, xa_air_h2l_mark_vars_stk(xa_air_h2l_f64v_sc_rest(ckind, orig_args), subst, must_box))
        } } else { (if al_eq(ckind, sym("fma")) { xa_air_h2l_mark_fma_args(tail(args), tail(orig_args), b, def_blk, kmap, pbox, must_box) } else { (if al_eq(ckind, sym("bin")) { {
            let mb1 = xa_air_h2l_mark_f64_arg(nth(1, args), nth(1, orig_args), b, nth(2, args), nth(2, orig_args), true, def_blk, kmap, pbox, must_box);
            xa_air_h2l_mark_f64_arg(nth(2, args), nth(2, orig_args), b, nth(1, args), nth(1, orig_args), true, def_blk, kmap, pbox, mb1)
        } } else { xa_air_h2l_mark_vars_stk(orig_args, subst, must_box) }) }) }) }) }) }) }) }) });
        xa_air_h2l_scan_f64_uses_insts(insts, al_wrap((i + 1)), n, b, valtbl, subst, def_blk, kmap, pbox, nmb)
    }
}

/// Mark the edge arguments of one `blk-ref` as `must-box`, except an argument defined in this block `b` that flows into
/// an unboxed f64 parameter (`conv`): its raw value is still in the block's `f64-unbox-map` at the terminator.
pub fn xa_air_h2l_fp_mark_edge_args(args: Val, qs: Val, b: Val, subst: Val, def_blk: Val, conv: Val, must_box: Val) -> Val {
    if args.is_none() {
        must_box
    } else {
        let a = head(args);
        let q = (if pairp(qs) { head(qs) } else { None });
        let rv = if al_eq(xa_air_v_op_tag(a), sym("var")) {
            xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
        } else {
            None
        };
        let db = (if rv.is_none() { None } else { xa_sb_get_val(rv, def_blk) });
        let keep = if (!rv.is_none()) {
            if pairp(q) {
                (if al_truthy(&(xa_sb_has_p(nth(0, q), conv))) { ((!db.is_none()) && (db <= b)) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        xa_air_h2l_fp_mark_edge_args(tail(args), (if pairp(qs) { tail(qs) } else { None }), b, subst, def_blk, conv, (if al_truthy(&(keep)) { must_box } else { xa_air_h2l_mark_vars_stk(vec![a], subst, must_box) }))
    }
}

/// Mark terminator operands as `must-box` (see `xa-air-h2l-fp-mark-edge-args` for edges into unboxed f64 params).
pub fn xa_air_h2l_fp_mark_term(ops: Val, b: Val, subst: Val, def_blk: Val, conv: Val, bpm: Val, must_box: Val) -> Val {
    if ops.is_none() {
        must_box
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            xa_air_h2l_fp_mark_term(tail(ops), b, subst, def_blk, conv, bpm, xa_air_h2l_fp_mark_edge_args(nth(2, o), xa_sb_get_val(nth(1, o), bpm), b, subst, def_blk, conv, must_box))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_h2l_fp_mark_term(cons(nth(2, o), tail(ops)), b, subst, def_blk, conv, bpm, must_box)
        } else {
            xa_air_h2l_fp_mark_term(tail(ops), b, subst, def_blk, conv, bpm, xa_air_h2l_mark_vars_stk(vec![o], subst, must_box))
        }
    }
}

/// Scan all instructions and terminators of a function to compute the complete `must-box` set for f64
/// box-elision analysis.
pub fn xa_air_h2l_scan_f64_uses_blks(blocks: Val, b: Val, nb: Val, valtbl: Val, subst: Val, def_blk: Val, kmap: Val, conv: Val, bpm: Val, pbox: Val, must_box: Val) -> Val {
    if (b >= nb) {
        must_box
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let mb1 = xa_air_h2l_scan_f64_uses_insts(insts, 0, insts.len(), b, valtbl, subst, def_blk, kmap, pbox, must_box);
        let term = xa_air_blk_term(blk);
        let mb2 = (if term.is_none() { mb1 } else { (if (conv.len() == 0) { xa_air_h2l_mark_vars_stk(xa_air_term_args(term), subst, mb1) } else { xa_air_h2l_fp_mark_term(xa_air_term_args(term), b, subst, def_blk, conv, bpm, mb1) }) });
        xa_air_h2l_scan_f64_uses_blks(blocks, al_wrap((b + 1)), nb, valtbl, subst, def_blk, kmap, conv, bpm, pbox, mb2)
    }
}

/// Subtract `must-box` variables from box-elision candidates to form the final `elide-box-set`.
pub fn xa_air_h2l_build_elide_set(cands: XaAirLStrList, must_box: XaAirLStrSet, acc: XaAirLStrSet) -> XaAirLStrSet {
    if cands.is_none() {
        acc
    } else {
        let v = head(cands);
        xa_air_h2l_build_elide_set(tail(cands), must_box, (if must_box.contains_key(v) { acc } else { map_put(acc, v, true) }))
    }
}

/// For converted loop edges, preserve the same-block test even when substitution roots are not box candidates.
// local
fn xa_air_h2l_single_def_blocks(blocks: Val, b: Val, nb: Val, insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i < n) {
        let ds = xa_air_inst_dsts(al_vec_ref(insts, i));
        xa_air_h2l_single_def_blocks(blocks, b, nb, insts, al_wrap((i + 1)), n, if (pairp(ds) && tail(ds).is_none()) {
            map_put(acc, head(head(ds)), al_wrap((b - 1)))
        } else {
            acc
        })
    } else if (b >= nb) {
        acc
    } else {
        let v = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_h2l_single_def_blocks(blocks, al_wrap((b + 1)), nb, v, 0, v.len(), acc)
    }
}

/// Compute the subset of box candidates whose uses can consume their unboxed representations; `mb0` holds the box
/// producers that keep their box regardless (one value two box events could share, see `xa-air-h2l-fp-mat-bad`).
// local
fn xa_air_h2l_f64_elide_set(blocks: Val, nb: Val, valtbl: Val, subst: Val, kmap: Val, conv: Val, bpm: Val, info: Val, mb0: Val) -> Val {
    let cands = nth(1, info);
    if cands.is_none() {
        HashMap::new()
    } else {
        let defs = if (conv.len() == 0) {
            head(info)
        } else {
            xa_air_h2l_single_def_blocks(blocks, 0, nb, None, 0, 0, HashMap::new())
        };
        let mb = xa_air_h2l_scan_f64_uses_blks(blocks, 0, nb, valtbl, subst, defs, kmap, conv, bpm, nth(2, info), mb0);
        xa_air_h2l_build_elide_set(cands, mb, HashMap::new())
    }
}

/// Drop candidates used by an instruction or terminator of another block.
pub fn xa_air_h2l_localf_prune(blocks: Val, b: Val, nb: Val, cands: Val) -> Val {
    if (b >= nb) {
        cands
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let c1 = xa_air_h2l_localf_prune_insts(xa_air_blk_insts(blk), 0, b, cands);
        xa_air_h2l_localf_prune(blocks, al_wrap((b + 1)), nb, (if term.is_none() { c1 } else { xa_air_h2l_localf_prune_ops(xa_air_term_args(term), b, c1) }))
    }
}

/// Prune over one block's instruction operands.
pub fn xa_air_h2l_localf_prune_insts(insts: Val, i: Val, b: Val, cands: Val) -> Val {
    if (i >= insts.len()) {
        cands
    } else {
        xa_air_h2l_localf_prune_insts(insts, al_wrap((i + 1)), b, xa_air_h2l_localf_prune_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, cands))
    }
}

/// Prune over an operand list (nested `blk-ref`/`sw-arm` arguments included).
pub fn xa_air_h2l_localf_prune_ops(ops: Val, b: Val, cands: Val) -> Val {
    if ops.is_none() {
        cands
    } else {
        let o = head(ops);
        if (!pairp(o)) {
            xa_air_h2l_localf_prune_ops(tail(ops), b, cands)
        } else if al_eq(head(o), sym("var")) {
            let db = xa_sb_get_val(nth(1, o), cands);
            xa_air_h2l_localf_prune_ops(tail(ops), b, (if (db.is_none() || (db == b)) { cands } else { map_del(cands, nth(1, o)) }))
        } else if al_eq(head(o), sym("blk-ref")) {
            xa_air_h2l_localf_prune_ops(xa_append_fast(nth(2, o), tail(ops)), b, cands)
        } else if al_eq(head(o), sym("sw-arm")) {
            xa_air_h2l_localf_prune_ops(cons(nth(2, o), tail(ops)), b, cands)
        } else {
            xa_air_h2l_localf_prune_ops(tail(ops), b, cands)
        }
    }
}

/// Union of two `name -> raw` maps (entries of `b` win).
pub fn xa_air_h2l_merge_maps(ks: Val, b: Val, a: Val) -> Val {
    if ks.is_none() {
        a
    } else {
        xa_air_h2l_merge_maps(tail(ks), b, xa_sb_put(head(ks), xa_sb_get_val(head(ks), b), a))
    }
}

/// Map block names to their AIR-H parameter lists (edge positions -> target parameters).
pub fn xa_air_h2l_fp_bparams(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        xa_air_h2l_fp_bparams(blocks, al_wrap((b + 1)), nb, xa_sb_put(xa_air_blk_name(blk), xa_air_blk_params(blk), acc))
    }
}

/// True when an operand list holds only SSA variables.
pub fn xa_air_h2l_fp_all_vars_p(ops: Val) -> Val {
    if ops.is_none() {
        true
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) {
        xa_air_h2l_fp_all_vars_p(tail(ops))
    } else {
        None
    }
}

/// Every edge passes one variable per parameter. An edge argument is unboxed before its terminator, so a conditional
/// edge (`br`/`switch`) loads it even on the untaken path: there, every argument of an `f64` parameter must itself be a
/// known `f64` (as edge-based inference proves for a join of f64 arms); an unconditional `jump` may rely on the target
/// parameter's own fact.
// local
fn xa_air_h2l_fp_edges_ok_p(edges: Val, ps: Val, blocks: Val, kmap: Val) -> Val {
    if edges.is_none() {
        true
    } else {
        let edge = head(edges);
        let args = tail(edge);
        let term = xa_air_blk_term(al_vec_ref(blocks, head(edge)));
        if (xa_list_len(args) == xa_list_len(ps)) {
            if al_truthy(&(xa_air_h2l_fp_all_vars_p(args))) {
                if al_truthy(&(if (xa_air_term_op(term).to_string() == "jump") {
                        true
                    } else {
                        xa_air_h2l_fp_args_known_p(args, ps, kmap)
                    })) {
                    xa_air_h2l_fp_edges_ok_p(tail(edges), ps, blocks, kmap)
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

/// True when every edge argument bound to an `f64`-kind parameter is a known `f64` variable.
pub fn xa_air_h2l_fp_args_known_p(args: Val, ps: Val, kmap: Val) -> Val {
    if (args.is_none() || ps.is_none()) {
        true
    } else if ((xa_sb_get_val(nth(0, head(ps)), kmap) == "f64") &&
        (!(xa_sb_get_val(xa_air_v_op_arg1(head(args)), kmap) == "f64"))) {
        None
    } else {
        xa_air_h2l_fp_args_known_p(tail(args), tail(ps), kmap)
    }
}

/// Add a block's `val` parameters whose kind is `f64` to the candidate set.
pub fn xa_air_h2l_fp_cand_params(ps: Val, kmap: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let p = head(ps);
        xa_air_h2l_fp_cand_params(tail(ps), kmap, if (((nth(1, p)).to_string() == "val") && (xa_sb_get_val(nth(0, p), kmap) == "f64")) {
            xa_sb_put(nth(0, p), true, acc)
        } else {
            acc
        })
    }
}

/// Candidate parameters of non-entry, non-handler blocks (loop headers, and joins of two or more edges: a block with a
/// single incoming edge only renames its argument) that no instruction operand names and whose incoming edges all
/// pass one variable per parameter (see `xa-air-h2l-fp-edges-ok-p`).
// local
fn xa_air_h2l_fp_cands(blocks: Val, b: Val, nb: Val, emap: Val, irefs: Val, kmap: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let ps = xa_air_blk_params(blk);
        let attrs = xa_air_blk_attrs(blk);
        let edges = xa_sb_get_val(bname, emap);
        let ok = if pairp(ps) {
            if pairp(edges) {
                if al_truthy(&(al_or(xa_air_v_has_attr_p(attrs, "loop-header"), || pairp(tail(edges))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))))) {
                        if (xa_sb_get_val(bname, irefs)).is_none() {
                            xa_air_h2l_fp_edges_ok_p(edges, ps, blocks, kmap)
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
        xa_air_h2l_fp_cands(blocks, al_wrap((b + 1)), nb, emap, irefs, kmap, (if al_truthy(&(ok)) { xa_air_h2l_fp_cand_params(ps, kmap, acc) } else { acc }))
    }
}

/// Mark every candidate variable occurring anywhere in an operand stack (nested `blk-ref`/`sw-arm` included) as bad.
pub fn xa_air_h2l_fp_bad_ops(stk: Val, cands: Val, bad: Val) -> Val {
    if stk.is_none() {
        bad
    } else {
        let o = head(stk);
        let rem = tail(stk);
        if (!pairp(o)) {
            xa_air_h2l_fp_bad_ops(rem, cands, bad)
        } else if al_eq(head(o), sym("var")) {
            xa_air_h2l_fp_bad_ops(rem, cands, if al_truthy(&(xa_sb_has_p(nth(1, o), cands))) {
                xa_sb_put(nth(1, o), true, bad)
            } else {
                bad
            })
        } else if al_eq(head(o), sym("blk-ref")) {
            xa_air_h2l_fp_bad_ops(xa_append_fast(nth(2, o), rem), cands, bad)
        } else if al_eq(head(o), sym("sw-arm")) {
            xa_air_h2l_fp_bad_ops(cons(nth(2, o), rem), cands, bad)
        } else {
            xa_air_h2l_fp_bad_ops(rem, cands, bad)
        }
    }
}

/// A candidate operand of a binary f64 op stays raw only when the other operand is known f64 (else the op's cold
/// runtime fallback would need the box).
pub fn xa_air_h2l_fp_bin_opnd(opnd: Val, other: Val, other_orig: Val, cands: Val, kmap: Val, bad: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(opnd), sym("var")) &&
        al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(opnd), cands))) &&
        (!(al_truthy(&(xa_air_h2l_op_is_kind_p(other, kmap, "f64"))) ||
            al_truthy(&(xa_air_h2l_op_is_kind_p(other_orig, kmap, "f64")))))) {
        xa_sb_put(xa_air_v_op_arg1(opnd), true, bad)
    } else {
        bad
    }
}

/// Scan one block's instructions: candidates are fine as inline f64 consumer operands, bad anywhere else (a refinement
/// the H->L substitution collapses is no use; a narrowing one stays an instruction reading the box).
pub fn xa_air_h2l_fp_scan_insts(insts: Val, i: Val, n: Val, subst: Val, valtbl: Val, cands: Val, kmap: Val, bad: Val) -> Val {
    if (i >= n) {
        bad
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let orig_args = xa_air_inst_args(ins);
        let args = xa_air_h2l_subst_ops(orig_args, subst);
        let ck = (if ((op == "h.check") &&
            al_truthy(&(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap)))) { sym("skip") } else { (if (!(op == "h.refine")) { xa_air_h2l_is_f64_consumer_op_p(op, args, xa_air_inst_dsts(ins), xa_air_inst_attrs(ins), valtbl) } else { (if al_truthy(&(xa_air_h2l_refine_narrows_p(orig_args, kmap))) { None } else { sym("skip") }) }) });
        let nbad = (if (al_eq(ck, sym("skip")) ||
            al_eq(ck, sym("unbox")) ||
            al_eq(ck, sym("sqrt")) ||
            al_eq(ck, sym("f64-to-str"))) { bad } else { (if al_eq(ck, sym("f64-set")) { xa_air_h2l_fp_bad_ops(vec![nth(1, args), nth(2, args)], cands, bad) } else { (if (al_eq(ck, sym("f64-sc1")) || al_eq(ck, sym("f64-sc2"))) { xa_air_h2l_fp_bad_ops(xa_air_h2l_f64v_sc_rest(ck, args), cands, bad) } else { (if al_eq(ck, sym("bin")) { xa_air_h2l_fp_bin_opnd(nth(2, args), nth(1, args), nth(1, orig_args), cands, kmap, xa_air_h2l_fp_bin_opnd(nth(1, args), nth(2, args), nth(2, orig_args), cands, kmap, bad)) } else { xa_air_h2l_fp_bad_ops(args, cands, bad) }) }) }) });
        xa_air_h2l_fp_scan_insts(insts, al_wrap((i + 1)), n, subst, valtbl, cands, kmap, nbad)
    }
}

/// Record the edge uses of one `blk-ref`: a candidate passed to a candidate parameter depends on it, to anything
/// else it is bad. Returns `(bad . deps)`.
pub fn xa_air_h2l_fp_edge_uses(args: Val, qs: Val, cands: Val, bad: Val, deps: Val) -> Val {
    if args.is_none() {
        cons(bad, deps)
    } else {
        let a = head(args);
        let q = (if pairp(qs) { head(qs) } else { None });
        let v = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        if (v.is_none() || (!(al_truthy(&(xa_sb_has_p(v, cands)))))) {
            xa_air_h2l_fp_edge_uses(tail(args), (if pairp(qs) { tail(qs) } else { None }), cands, bad, deps)
        } else if (pairp(q) && al_truthy(&(xa_sb_has_p(nth(0, q), cands)))) {
            xa_air_h2l_fp_edge_uses(tail(args), tail(qs), cands, bad, xa_sb_put(v, cons(nth(0, q), xa_sb_get_val(v, deps)), deps))
        } else {
            xa_air_h2l_fp_edge_uses(tail(args), (if pairp(qs) { tail(qs) } else { None }), cands, xa_sb_put(v, true, bad), deps)
        }
    }
}

/// Scan terminator operands: edges via `xa-air-h2l-fp-edge-uses`, a lone candidate under `ret` is fine, anything else
/// bad. Returns `(bad . deps)`.
pub fn xa_air_h2l_fp_scan_term(ops: Val, cands: Val, bpm: Val, bad: Val, deps: Val) -> Val {
    if ops.is_none() {
        cons(bad, deps)
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            let r = xa_air_h2l_fp_edge_uses(nth(2, o), xa_sb_get_val(nth(1, o), bpm), cands, bad, deps);
            xa_air_h2l_fp_scan_term(tail(ops), cands, bpm, head(r), tail(r))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_h2l_fp_scan_term(cons(nth(2, o), tail(ops)), cands, bpm, bad, deps)
        } else {
            xa_air_h2l_fp_scan_term(tail(ops), cands, bpm, xa_air_h2l_fp_bad_ops(vec![o], cands, bad), deps)
        }
    }
}

/// True for a terminator that leaves the function (`ret`, `tailcall`, `trap`).
pub fn xa_air_h2l_fp_exit_op_p(top: Val) -> Val {
    ((top == "ret") || ((top == "tailcall") || (top == "trap")))
}

/// Names of the blocks a terminator's operands branch to (`blk-ref`, also inside `sw-arm`).
pub fn xa_air_h2l_fp_term_succs(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref"))) {
        xa_air_h2l_fp_term_succs(tail(ops), cons(nth(1, head(ops)), acc))
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm"))) {
        xa_air_h2l_fp_term_succs(cons(nth(2, head(ops)), tail(ops)), acc)
    } else {
        xa_air_h2l_fp_term_succs(tail(ops), acc)
    }
}

/// Successor names of a block (its terminator's branch targets).
pub fn xa_air_h2l_fp_blk_succs(blk: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if term.is_none() {
        None
    } else {
        xa_air_h2l_fp_term_succs(xa_air_term_args(term), None)
    }
}

/// One backward pass adding to the final region `er` each block that leaves the function or (unless `exits-only`)
/// only branches into `er`. Returns `(er . changed)`.
pub fn xa_air_h2l_fp_er_pass(blocks: Val, b: Val, exits_only: Val, er: Val, changed: Val) -> Val {
    if (b < 0) {
        cons(er, changed)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let in_p = if (!term.is_none()) {
            if (!(al_truthy(&(xa_sb_has_p(bname, er))))) {
                al_or(
                    xa_air_h2l_fp_exit_op_p(top),
                    || if (!al_truthy(&(exits_only))) {
                        if ((top == "jump") || (top == "br") || (top == "switch")) {
                            xa_air_h2l_fp_all_in_p(xa_air_h2l_fp_blk_succs(blk), er)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                )
            } else {
                None
            }
        } else {
            None
        };
        xa_air_h2l_fp_er_pass(blocks, al_wrap((b - 1)), exits_only, (if al_truthy(&(in_p)) { xa_sb_put(bname, true, er) } else { er }), (if al_truthy(&(changed)) { changed } else { in_p }))
    }
}

/// Final region: the blocks from which every path leaves the function without re-entering a cycle (least fixpoint of
/// `xa-air-h2l-fp-er-pass`), so each runs at most once per call. With instruction-level edges (`irefs`: `h.case` arms)
/// the terminators miss successors, so only the exit blocks themselves qualify.
pub fn xa_air_h2l_fp_er(blocks: Val, nb: Val, irefs: Val, er: Val) -> Val {
    let r = xa_air_h2l_fp_er_pass(blocks, al_wrap((nb - 1)), (irefs.len() > 0), er, None);
    if (al_truthy(&(tail(r))) && (irefs.len() == 0)) {
        xa_air_h2l_fp_er(blocks, nb, irefs, head(r))
    } else {
        head(r)
    }
}

/// The final-region blocks reachable from the names of `stk`, as a set.
pub fn xa_air_h2l_fp_er_reach(stk: Val, blocks: Val, bidx: Val, er: Val, seen: Val) -> Val {
    if stk.is_none() {
        seen
    } else if (al_truthy(&(xa_sb_has_p(head(stk), seen))) ||
        (!(al_truthy(&(xa_sb_has_p(head(stk), er))))) ||
        bidx.get(head(stk)).is_none()) {
        xa_air_h2l_fp_er_reach(tail(stk), blocks, bidx, er, seen)
    } else {
        xa_air_h2l_fp_er_reach(xa_rev_prepend(xa_air_h2l_fp_blk_succs(al_vec_ref(blocks, bidx.get(head(stk)))), tail(stk)), blocks, bidx, er, xa_sb_put(head(stk), true, seen))
    }
}

/// Box events of block `b`: the candidates its top re-boxes (`mat`) and the candidate its single-value `ret` returns
/// (`r1`). Each event boxes its value afresh when the value's memo is `nil` (its box was elided).
pub fn xa_air_h2l_fp_evs(b: Val, mat: Val, r1: Val) -> Val {
    let ms = xa_sb_get_val(b, mat);
    let rv = xa_sb_get_val(b, r1);
    if (rv.is_none() || al_truthy(&(xa_air_h2l_fp_name_in_p(rv, ms)))) {
        ms
    } else {
        cons(rv, ms)
    }
}

/// Box events of every block of `bs`, prepended to `acc`.
pub fn xa_air_h2l_fp_evs_of(bs: Val, mat: Val, r1: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_air_h2l_fp_evs_of(tail(bs), mat, r1, xa_append_fast(xa_air_h2l_fp_evs(head(bs), mat, r1), acc))
    }
}

/// Keep one box per value on every path: resolve each two box events of one path (two of one block, or one of block
/// `u` and one of a final-region block `u` reaches; `us` are the event blocks) that may box one elided value. `anc`
/// maps each event candidate to its final-region ancestry and `al` holds the loop-region may-alias facts. Returns
/// `acc`, `(bad . mbox)`.
pub fn xa_air_h2l_fp_mat_bad(us: Val, mat: Val, r1: Val, anc: Val, al: Val, cands: Val, ercs: Val, blocks: Val, bidx: Val, er: Val, acc: Val) -> Val {
    if us.is_none() {
        acc
    } else {
        let evs = xa_air_h2l_fp_evs(head(us), mat, r1);
        let rs = map_keys(xa_air_h2l_fp_er_reach(xa_air_h2l_fp_blk_succs(al_vec_ref(blocks, bidx.get(head(us)))), blocks, bidx, er, HashMap::new()));
        xa_air_h2l_fp_mat_bad(tail(us), mat, r1, anc, al, cands, ercs, blocks, bidx, er, xa_air_h2l_fp_pair_bad(evs, evs, xa_air_h2l_fp_evs_of(rs, mat, r1, None), anc, al, cands, ercs, acc))
    }
}

/// Resolve each event of `ps` against every other event of its block (`evs`) and every event of a later block
/// (`later`, where the same candidate counts too).
pub fn xa_air_h2l_fp_pair_bad(ps: Val, evs: Val, later: Val, anc: Val, al: Val, cands: Val, ercs: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_h2l_fp_pair_bad(tail(ps), evs, later, anc, al, cands, ercs, xa_air_h2l_fp_clash_all(head(ps), xa_air_h2l_fp_drop_name(head(ps), evs, later), anc, al, cands, ercs, acc))
    }
}

/// Resolve the events of `p` and of each name of `qs`.
pub fn xa_air_h2l_fp_clash_all(p: Val, qs: Val, anc: Val, al: Val, cands: Val, ercs: Val, acc: Val) -> Val {
    if qs.is_none() {
        acc
    } else {
        xa_air_h2l_fp_clash_all(p, tail(qs), anc, al, cands, ercs, xa_air_h2l_fp_clash(p, head(qs), anc, al, cands, ercs, acc))
    }
}

/// Resolve two box events of `p` and `q`: when `q` is `p` the candidate stays boxed (`bad`, as before), else the
/// shared final-region ancestry and the origins of each loop-region alias between an ancestor of each keep their box
/// (`xa-air-h2l-fp-resolve`).
pub fn xa_air_h2l_fp_clash(p: Val, q: Val, anc: Val, al: Val, cands: Val, ercs: Val, acc: Val) -> Val {
    let pm = xa_sb_get_val(p, anc);
    let ap = (if pm.is_none() { vec![p] } else { map_keys(pm) });
    let aq = if (xa_sb_get_val(q, anc)).is_none() {
        xa_sb_put(q, true, HashMap::new())
    } else {
        xa_sb_get_val(q, anc)
    };
    if (p == q) {
        cons(xa_sb_put(p, true, head(acc)), tail(acc))
    } else {
        xa_air_h2l_fp_al_clash(ap, map_keys(aq), al, cands, ercs, xa_air_h2l_fp_resolve(xa_air_h2l_fp_inter(ap, aq, None), cands, ercs, acc))
    }
}

/// Resolve the origins of each loop-region alias between a name of `us` and a name of `vs`.
pub fn xa_air_h2l_fp_al_clash(us: Val, vs: Val, al: Val, cands: Val, ercs: Val, acc: Val) -> Val {
    if us.is_none() {
        acc
    } else {
        xa_air_h2l_fp_al_clash(tail(us), vs, al, cands, ercs, xa_air_h2l_fp_al_clash1(head(us), vs, al, cands, ercs, acc))
    }
}

/// Resolve the origins of each loop-region alias between `u` and a name of `vs`.
pub fn xa_air_h2l_fp_al_clash1(u: Val, vs: Val, al: Val, cands: Val, ercs: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        let os = xa_air_h2l_fp_al_get(al, u, head(vs));
        xa_air_h2l_fp_al_clash1(u, tail(vs), al, cands, ercs, (if os.is_none() { acc } else { xa_air_h2l_fp_resolve(map_keys(os), cands, ercs, acc) }))
    }
}

/// Give a box to each possible origin of a shared elided value among `xs`: a box producer keeps its box (`mbox`) and
/// a candidate defined outside the final region stays boxed (`bad`); a final-region candidate needs nothing, since
/// its own origins are among `xs` and it then carries their box as its memo. `acc` is `(bad . mbox)`.
pub fn xa_air_h2l_fp_resolve(xs: Val, cands: Val, ercs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (!(al_truthy(&(xa_sb_has_p(head(xs), cands))))) {
        xa_air_h2l_fp_resolve(tail(xs), cands, ercs, cons(head(acc), xa_sb_put(head(xs), true, tail(acc))))
    } else if al_truthy(&(xa_sb_has_p(head(xs), ercs))) {
        xa_air_h2l_fp_resolve(tail(xs), cands, ercs, acc)
    } else {
        xa_air_h2l_fp_resolve(tail(xs), cands, ercs, cons(xa_sb_put(head(xs), true, head(acc)), tail(acc)))
    }
}

/// The names of `xs` that set `m` holds, prepended to `acc`.
pub fn xa_air_h2l_fp_inter(xs: Val, m: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if al_truthy(&(xa_sb_has_p(head(xs), m))) {
        xa_air_h2l_fp_inter(tail(xs), m, cons(head(xs), acc))
    } else {
        xa_air_h2l_fp_inter(tail(xs), m, acc)
    }
}

/// The names of `xs` other than `p`, prepended to `acc`.
pub fn xa_air_h2l_fp_drop_name(p: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (p == head(xs)) {
        xa_air_h2l_fp_drop_name(p, tail(xs), acc)
    } else {
        xa_air_h2l_fp_drop_name(p, tail(xs), cons(head(xs), acc))
    }
}

/// Map each name of `ps` to its ancestor set along the reverse nil-flow edges `rdeps` (itself included).
pub fn xa_air_h2l_fp_anc_map(ps: Val, rdeps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if al_truthy(&(xa_sb_has_p(head(ps), acc))) {
        xa_air_h2l_fp_anc_map(tail(ps), rdeps, acc)
    } else {
        xa_air_h2l_fp_anc_map(tail(ps), rdeps, xa_sb_put(head(ps), xa_air_h2l_fp_anc(vec![head(ps)], rdeps, HashMap::new()), acc))
    }
}

/// The names reachable from the names of `stk` along `rdeps`, as a set.
pub fn xa_air_h2l_fp_anc(stk: Val, rdeps: Val, seen: Val) -> Val {
    if stk.is_none() {
        seen
    } else if al_truthy(&(xa_sb_has_p(head(stk), seen))) {
        xa_air_h2l_fp_anc(tail(stk), rdeps, seen)
    } else {
        xa_air_h2l_fp_anc(xa_rev_prepend(xa_sb_get_val(head(stk), rdeps), tail(stk)), rdeps, xa_sb_put(head(stk), true, seen))
    }
}

/// Edge records `(src dst args)` of the function: source and target block names and the argument operands after
/// `subst`.
pub fn xa_air_h2l_fp_edges(blocks: Val, b: Val, nb: Val, subst: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        xa_air_h2l_fp_edges(blocks, al_wrap((b + 1)), nb, subst, if term.is_none() {
            acc
        } else {
            xa_air_h2l_fp_edges_ops(xa_air_h2l_subst_ops(xa_air_term_args(term), subst), xa_air_blk_name(blk), acc)
        })
    }
}

/// Add the edges of a terminator's `blk-ref`/`sw-arm` operands leaving block `sn`.
pub fn xa_air_h2l_fp_edges_ops(ops: Val, sn: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref"))) {
        xa_air_h2l_fp_edges_ops(tail(ops), sn, cons(vec![sn, nth(1, head(ops)), nth(2, head(ops))], acc))
    } else if (pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm"))) {
        xa_air_h2l_fp_edges_ops(cons(nth(2, head(ops)), tail(ops)), sn, acc)
    } else {
        xa_air_h2l_fp_edges_ops(tail(ops), sn, acc)
    }
}

/// `(param . arg)` pairs of one edge for the target parameters `ps` that are candidates with a variable argument,
/// prepended to `acc`.
pub fn xa_air_h2l_fp_edge_pairs(ps: Val, args: Val, cands: Val, acc: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        acc
    } else {
        xa_air_h2l_fp_edge_pairs(tail(ps), tail(args), cands, if (al_truthy(&(xa_sb_has_p(nth(0, head(ps)), cands))) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            cons(cons(nth(0, head(ps)), xa_air_v_op_arg1(head(args))), acc)
        } else {
            acc
        })
    }
}

/// Reverse nil-flow edges into final-region blocks, `q -> (v ...)`: a value `v` that may carry a `nil` memo (`ncap`:
/// a candidate or an elidable box producer) passed to candidate parameter `q`, unless the source block re-boxes `v`
/// first (it then passes that box as the memo). These blocks run at most once per call, so the edges are exact.
pub fn xa_air_h2l_fp_rdeps(es: Val, bpm: Val, er: Val, cands: Val, ncap: Val, mat: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let e = head(es);
        xa_air_h2l_fp_rdeps(tail(es), bpm, er, cands, ncap, mat, if al_truthy(&(xa_sb_has_p(nth(1, e), er))) {
            xa_air_h2l_fp_rdeps_pairs(xa_air_h2l_fp_edge_pairs(xa_sb_get_val(nth(1, e), bpm), nth(2, e), cands, None), ncap, xa_sb_get_val(nth(0, e), mat), acc)
        } else {
            acc
        })
    }
}

/// Add the nil-flow `(param . arg)` pairs of one edge (`rb`: the candidates its source block re-boxes).
pub fn xa_air_h2l_fp_rdeps_pairs(prs: Val, ncap: Val, rb: Val, acc: Val) -> Val {
    if prs.is_none() {
        acc
    } else if (al_truthy(&(xa_sb_has_p(tail(head(prs)), ncap))) &&
        (!(al_truthy(&(xa_air_h2l_fp_name_in_p(tail(head(prs)), rb)))))) {
        xa_air_h2l_fp_rdeps_pairs(tail(prs), ncap, rb, xa_sb_put(head(head(prs)), cons(tail(head(prs)), xa_sb_get_val(head(head(prs)), acc)), acc))
    } else {
        xa_air_h2l_fp_rdeps_pairs(tail(prs), ncap, rb, acc)
    }
}

/// Origin set recorded for the may-alias fact of `x` and `y` in `al`, or nil.
pub fn xa_air_h2l_fp_al_get(al: Val, x: Val, y: Val) -> Val {
    xa_sb_get_val(y, xa_sb_get_val(x, al))
}

/// Add origin set `os` to the symmetric may-alias fact of `x` and `y`; returns `(al . changed)`.
pub fn xa_air_h2l_fp_al_add(al: Val, x: Val, y: Val, os: Val) -> Val {
    let old = xa_air_h2l_fp_al_get(al, x, y);
    let nw = xa_air_h2l_fp_set_add(map_keys(os), (if old.is_none() { HashMap::new() } else { old }));
    if ((!old.is_none()) && (nw.len() == old.len())) {
        cons(al, None)
    } else {
        let al1 = xa_sb_put(x, xa_sb_put(y, nw, xa_sb_get_val(x, al)), al);
        cons(xa_sb_put(y, xa_sb_put(x, nw, xa_sb_get_val(y, al1)), al1), true)
    }
}

/// One pass of the loop-region may-alias analysis over the edges `es` into non-final blocks. Values that may carry a
/// `nil` memo alias (hold one elided box at once) as follows: two candidate parameters of the target when their edge
/// arguments are one value or alias, and a parameter and a value live at the target (defined in a strict dominator,
/// `dmap`) when its argument is or aliases that value. A fresh box producer of the loop body aliases nothing older,
/// so a parameter shifted into another one (the previous best kept as runner-up) is not an alias. Each fact records
/// the origins of the shared box. Returns `(al . changed)`.
pub fn xa_air_h2l_fp_al_pass(es: Val, bpm: Val, er: Val, cands: Val, ncap: Val, dmap: Val, blkidx: Val, idom: Val, al: Val, changed: Val) -> Val {
    if es.is_none() {
        cons(al, changed)
    } else {
        let tn = nth(1, head(es));
        let prs = if al_truthy(&(xa_sb_has_p(tn, er))) {
            None
        } else {
            xa_air_h2l_fp_edge_pairs(xa_sb_get_val(tn, bpm), nth(2, head(es)), cands, None)
        };
        let r = xa_air_h2l_fp_al_edge(prs, prs, ncap, dmap, blkidx.get(tn), idom, al, None);
        xa_air_h2l_fp_al_pass(tail(es), bpm, er, cands, ncap, dmap, blkidx, idom, head(r), (if al_truthy(&(changed)) { changed } else { tail(r) }))
    }
}

/// Apply both alias rules to each `(param . arg)` pair of `ps` (`prs`: all pairs of the edge into block index `ti`).
pub fn xa_air_h2l_fp_al_edge(ps: Val, prs: Val, ncap: Val, dmap: Val, ti: Val, idom: Val, al: Val, changed: Val) -> Val {
    if ps.is_none() {
        cons(al, changed)
    } else {
        let y = head(head(ps));
        let a = tail(head(ps));
        let r1 = xa_air_h2l_fp_al_r1(y, a, prs, ncap, al, changed);
        let am = xa_sb_get_val(a, head(r1));
        let zs = (if (!(al_truthy(&(xa_sb_has_p(a, ncap))))) { None } else { (if am.is_none() { vec![a] } else { cons(a, map_keys(am)) }) });
        let r2 = xa_air_h2l_fp_al_r2(y, a, zs, prs, dmap, ti, idom, head(r1), tail(r1));
        xa_air_h2l_fp_al_edge(tail(ps), prs, ncap, dmap, ti, idom, head(r2), tail(r2))
    }
}

/// Rule 1: parameter `y` (argument `a`) aliases each other parameter of the edge whose argument is `a` or aliases it.
pub fn xa_air_h2l_fp_al_r1(y: Val, a: Val, qs: Val, ncap: Val, al: Val, changed: Val) -> Val {
    if qs.is_none() {
        cons(al, changed)
    } else {
        let a2 = tail(head(qs));
        let os = (if (y == head(head(qs))) { None } else { (if (a == a2) { (if al_truthy(&(xa_sb_has_p(a, ncap))) { xa_sb_put(a, true, HashMap::new()) } else { None }) } else { xa_air_h2l_fp_al_get(al, a, a2) }) });
        let r = (if os.is_none() { cons(al, None) } else { xa_air_h2l_fp_al_add(al, y, head(head(qs)), os) });
        xa_air_h2l_fp_al_r1(y, a, tail(qs), ncap, head(r), (if al_truthy(&(changed)) { changed } else { tail(r) }))
    }
}

/// Rule 2: parameter `y` (argument `a`) aliases each value of `zs` (`a` itself, then the values aliasing it) that is
/// live at the target: not one of its parameters (`prs`) and defined in a strict dominator of block index `ti`.
pub fn xa_air_h2l_fp_al_r2(y: Val, a: Val, zs: Val, prs: Val, dmap: Val, ti: Val, idom: Val, al: Val, changed: Val) -> Val {
    if zs.is_none() {
        cons(al, changed)
    } else {
        let z = head(zs);
        let d = xa_sb_get_val(z, dmap);
        let os = (if (d.is_none() ||
            ti.is_none() ||
            (d == ti) ||
            (!(al_truthy(&(xa_air_v_dom_p(d, ti, idom))))) ||
            al_truthy(&(xa_air_h2l_fp_pair_name_p(z, prs)))) { None } else { (if (z == a) { xa_sb_put(a, true, HashMap::new()) } else { xa_air_h2l_fp_al_get(al, a, z) }) });
        let r = (if os.is_none() { cons(al, None) } else { xa_air_h2l_fp_al_add(al, y, z, os) });
        xa_air_h2l_fp_al_r2(y, a, tail(zs), prs, dmap, ti, idom, head(r), (if al_truthy(&(changed)) { changed } else { tail(r) }))
    }
}

/// True when `z` is the parameter of some `(param . arg)` pair of `prs`.
pub fn xa_air_h2l_fp_pair_name_p(z: Val, prs: Val) -> Val {
    if prs.is_none() {
        None
    } else if (z == head(head(prs))) {
        true
    } else {
        xa_air_h2l_fp_pair_name_p(z, tail(prs))
    }
}

/// The loop-region may-alias facts: `xa-air-h2l-fp-al-pass` iterated to its fixpoint (facts and origins only grow).
pub fn xa_air_h2l_fp_al_fix(es: Val, bpm: Val, er: Val, cands: Val, ncap: Val, dmap: Val, blkidx: Val, idom: Val, al: Val) -> Val {
    let r = xa_air_h2l_fp_al_pass(es, bpm, er, cands, ncap, dmap, blkidx, idom, al, None);
    if al_truthy(&(tail(r))) {
        xa_air_h2l_fp_al_fix(es, bpm, er, cands, ncap, dmap, blkidx, idom, head(r))
    } else {
        head(r)
    }
}

/// Block index of each candidate parameter, added to `dmap` (which holds the box producers' blocks), and the set of
/// candidates whose block is in the final region. Returns `(dmap . ercs)`.
pub fn xa_air_h2l_fp_cand_blks(blocks: Val, b: Val, nb: Val, cands: Val, er: Val, dmap: Val, ercs: Val) -> Val {
    if (b >= nb) {
        cons(dmap, ercs)
    } else {
        let blk = al_vec_ref(blocks, b);
        let r = xa_air_h2l_fp_cand_blk_ps(xa_air_blk_params(blk), b, xa_sb_has_p(xa_air_blk_name(blk), er), cands, dmap, ercs);
        xa_air_h2l_fp_cand_blks(blocks, al_wrap((b + 1)), nb, cands, er, head(r), tail(r))
    }
}

/// Record the candidates among one block's parameters `ps` (block index `b`, final region when `in-er`).
pub fn xa_air_h2l_fp_cand_blk_ps(ps: Val, b: Val, in_er: Val, cands: Val, dmap: Val, ercs: Val) -> Val {
    if ps.is_none() {
        cons(dmap, ercs)
    } else if al_truthy(&(xa_sb_has_p(nth(0, head(ps)), cands))) {
        xa_air_h2l_fp_cand_blk_ps(tail(ps), b, in_er, cands, xa_sb_put(nth(0, head(ps)), b, dmap), (if al_truthy(&(in_er)) { xa_sb_put(nth(0, head(ps)), true, ercs) } else { ercs }))
    } else {
        xa_air_h2l_fp_cand_blk_ps(tail(ps), b, in_er, cands, dmap, ercs)
    }
}

/// Resolve the box events of the event blocks `us` (`xa-air-h2l-fp-mat-bad`); `pdef` maps each elidable box producer to
/// its block. Returns `(bad . mbox)`: `bad` extended with the candidates that stay boxed, and the producers that keep
/// their box.
pub fn xa_air_h2l_fp_ev_bad(us: Val, mat: Val, r1: Val, blocks: Val, nb: Val, blkidx: Val, bpm: Val, er: Val, subst: Val, cands: Val, pdef: Val, bad: Val) -> Val {
    let es = xa_air_h2l_fp_edges(blocks, 0, nb, subst, None);
    let ncap = xa_air_h2l_fp_set_add(map_keys(pdef), xa_air_h2l_fp_set_add(map_keys(cands), HashMap::new()));
    let cb = xa_air_h2l_fp_cand_blks(blocks, 0, nb, cands, er, xa_air_h2l_merge_maps(map_keys(pdef), pdef, HashMap::new()), HashMap::new());
    let anc = xa_air_h2l_fp_anc_map(xa_air_h2l_fp_evs_of(us, mat, r1, None), xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, mat, HashMap::new()), HashMap::new());
    let al = xa_air_h2l_fp_al_fix(es, bpm, er, cands, ncap, head(cb), blkidx, nth(2, xa_air_opt_blks_pri(blocks, blkidx)), HashMap::new());
    xa_air_h2l_fp_mat_bad(us, mat, r1, anc, al, cands, tail(cb), blocks, blkidx, er, cons(bad, HashMap::new()))
}

/// True when name `p` occurs in list `xs`.
pub fn xa_air_h2l_fp_name_in_p(p: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (p == head(xs)) {
        true
    } else {
        xa_air_h2l_fp_name_in_p(p, tail(xs))
    }
}

/// Scan every block for candidate uses, returning `(bad deps rets mat r1)`: `rets` holds the candidates a single-value
/// `ret` returns, `r1` maps each such block to the candidate it returns, and `mat` maps each final-region (`er`) block
/// to the candidates it uses boxed. Such a block runs at most once per call, so it re-boxes the raw value there (once,
/// reusing the memo) instead of keeping the parameter boxed on every iteration.
pub fn xa_air_h2l_fp_scan_blks(blocks: Val, b: Val, nb: Val, subst: Val, valtbl: Val, cands: Val, kmap: Val, bpm: Val, er: Val, bad: Val, deps: Val, rets: Val, mat: Val, r1: Val) -> Val {
    if (b >= nb) {
        vec![bad, deps, rets, mat, r1]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_h2l_subst_ops(xa_air_term_args(term), subst) });
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let exit_p = xa_sb_has_p(xa_air_blk_name(blk), er);
        let bad1 = xa_air_h2l_fp_scan_insts(insts, 0, insts.len(), subst, valtbl, cands, kmap, (if al_truthy(&(exit_p)) { HashMap::new() } else { bad }));
        let ret1 = (
            (top == "ret") &&
            (pairp(targs) && (tail(targs).is_none() && al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))
        );
        let rv = (if al_truthy(&(ret1)) { xa_air_v_op_arg1(head(targs)) } else { None });
        let r = (if term.is_none() { cons(bad1, deps) } else { (if al_truthy(&(ret1)) { cons(bad1, deps) } else { (if ((top == "jump") || (top == "br") || (top == "switch")) { xa_air_h2l_fp_scan_term(targs, cands, bpm, bad1, deps) } else { cons(xa_air_h2l_fp_bad_ops(targs, cands, bad1), deps) }) }) });
        let bm = (if al_truthy(&(exit_p)) { head(r) } else { None });
        xa_air_h2l_fp_scan_blks(blocks, al_wrap((b + 1)), nb, subst, valtbl, cands, kmap, bpm, er, (if al_truthy(&(exit_p)) { bad } else { head(r) }), tail(r), (if al_truthy(&(ret1)) { xa_sb_put(rv, true, rets) } else { rets }), if (bm.is_none() || (bm.len() == 0)) {
            mat
        } else {
            xa_sb_put(xa_air_blk_name(blk), map_keys(bm), mat)
        }, if (al_truthy(&(ret1)) && al_truthy(&(xa_sb_has_p(rv, cands)))) {
            xa_sb_put(xa_air_blk_name(blk), rv, r1)
        } else {
            r1
        })
    }
}

/// Add every candidate some exit block re-boxes to the set `acc` (those parameters carry a memo).
pub fn xa_air_h2l_fp_mat_cands(ks: Val, mat: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_h2l_fp_mat_cands(tail(ks), mat, xa_air_h2l_fp_set_add(xa_sb_get_val(head(ks), mat), acc))
    }
}

/// Add the names of a list to a set.
pub fn xa_air_h2l_fp_set_add(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_h2l_fp_set_add(tail(xs), xa_sb_put(head(xs), true, acc))
    }
}

/// Candidates that are neither bad nor (transitively) passed to a dropped candidate parameter.
pub fn xa_air_h2l_fp_keep(names: Val, bad: Val, deps: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_h2l_fp_keep(tail(names), bad, deps, if al_truthy(&(xa_sb_has_p(head(names), bad))) {
            acc
        } else {
            xa_sb_put(head(names), true, acc)
        })
    }
}

/// Drop every kept candidate with a dependency outside the kept set; returns `(set . changed)`.
pub fn xa_air_h2l_fp_prune(names: Val, deps: Val, keep: Val, changed: Val) -> Val {
    if names.is_none() {
        cons(keep, changed)
    } else {
        let v = head(names);
        let ds = xa_sb_get_val(v, deps);
        let ok = xa_air_h2l_fp_all_in_p(ds, keep);
        if (al_truthy(&(ok)) || (!(al_truthy(&(xa_sb_has_p(v, keep)))))) {
            xa_air_h2l_fp_prune(tail(names), deps, keep, changed)
        } else {
            xa_air_h2l_fp_prune(tail(names), deps, map_del(keep, v), true)
        }
    }
}

/// True when every name of a list is in set `m`.
pub fn xa_air_h2l_fp_all_in_p(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(head(xs), m))) {
        xa_air_h2l_fp_all_in_p(tail(xs), m)
    } else {
        None
    }
}

/// Iterate `xa-air-h2l-fp-prune` to its fixpoint (each pass removes at least one name, so it terminates).
pub fn xa_air_h2l_fp_prune_fix(deps: Val, keep: Val) -> Val {
    let r = xa_air_h2l_fp_prune(map_keys(keep), deps, keep, None);
    if al_truthy(&(tail(r))) {
        xa_air_h2l_fp_prune_fix(deps, head(r))
    } else {
        head(r)
    }
}

/// Selected parameters that need a memo: those returned by a `ret`, and (transitively) those passed to one that does.
pub fn xa_air_h2l_fp_memo_fix(names: Val, deps: Val, keep: Val, memo: Val) -> Val {
    let r = xa_air_h2l_fp_memo_pass(names, deps, keep, memo, None);
    if al_truthy(&(tail(r))) {
        xa_air_h2l_fp_memo_fix(names, deps, keep, head(r))
    } else {
        head(r)
    }
}

/// One propagation pass of `xa-air-h2l-fp-memo-fix`; returns `(memo . changed)`.
pub fn xa_air_h2l_fp_memo_pass(names: Val, deps: Val, keep: Val, memo: Val, changed: Val) -> Val {
    if names.is_none() {
        cons(memo, changed)
    } else {
        let v = head(names);
        if (al_truthy(&(xa_sb_has_p(v, memo))) ||
            (!(al_truthy(&(xa_sb_has_p(v, keep))))) ||
            (!(al_truthy(&(xa_air_h2l_fp_any_in_p(xa_sb_get_val(v, deps), memo)))))) {
            xa_air_h2l_fp_memo_pass(tail(names), deps, keep, memo, changed)
        } else {
            xa_air_h2l_fp_memo_pass(tail(names), deps, keep, xa_sb_put(v, true, memo), true)
        }
    }
}

/// True when some name of a list is in set `m`.
pub fn xa_air_h2l_fp_any_in_p(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_sb_has_p(head(xs), m))) {
        true
    } else {
        xa_air_h2l_fp_any_in_p(tail(xs), m)
    }
}

/// Kept members of a candidate set.
pub fn xa_air_h2l_fp_only_kept(names: Val, keep: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_h2l_fp_only_kept(tail(names), keep, if al_truthy(&(xa_sb_has_p(head(names), keep))) {
            xa_sb_put(head(names), true, acc)
        } else {
            acc
        })
    }
}

/// The f64 block parameters to unbox, the subset needing a memo (returned or re-boxed by an exit block), the
/// block-parameter index, the exit-block re-box map and the box producers that must keep their box (see
/// `xa-air-h2l-fp-mat-bad`; `pdef` maps each elidable producer to its block). Build the index only when at least one
/// candidate needs edge-use analysis, and run the box-event analysis only when some block boxes a candidate (`us`).
// local
fn xa_air_h2l_fp_select(blocks: Val, nb: Val, blkidx: Val, escan: Val, kmap: Val, subst: Val, valtbl: Val, pdef: Val) -> Val {
    let cands = xa_air_h2l_fp_cands(blocks, 1, nb, head(escan), tail(escan), kmap, HashMap::new());
    if (cands.len() == 0) {
        vec![cands, HashMap::new(), None, HashMap::new(), HashMap::new()]
    } else {
        let bpm = xa_air_h2l_fp_bparams(blocks, 0, nb, HashMap::new());
        let er = xa_air_h2l_fp_er(blocks, nb, tail(escan), HashMap::new());
        let r = xa_air_h2l_fp_scan_blks(blocks, 0, nb, subst, valtbl, cands, kmap, bpm, er, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
        let deps = nth(1, r);
        let mat = nth(3, r);
        let r1 = nth(4, r);
        let us = map_keys(xa_air_h2l_fp_set_add(map_keys(r1), xa_air_h2l_fp_set_add(map_keys(mat), HashMap::new())));
        let bm = if us.is_none() {
            cons(nth(0, r), HashMap::new())
        } else {
            xa_air_h2l_fp_ev_bad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, cands, pdef, nth(0, r))
        };
        let keep = xa_air_h2l_fp_prune_fix(deps, xa_air_h2l_fp_keep(map_keys(cands), head(bm), deps, HashMap::new()));
        let names = map_keys(keep);
        let need = xa_air_h2l_fp_mat_cands(map_keys(mat), mat, nth(2, r));
        vec![
            keep,
            xa_air_h2l_fp_memo_fix(names, deps, keep, xa_air_h2l_fp_only_kept(map_keys(need), keep, HashMap::new())),
            bpm,
            mat,
            tail(bm)
        ]
    }
}

/// Assign fresh raw `f64` names (and memo `val` names where `memo` asks) to each selected parameter: returns
/// `((conv . seed) . st)` with `conv`: name -> (raw . memo-or-nil) and `seed`: name -> raw (the `f64-unbox-map` every
/// block starts with).
pub fn xa_air_h2l_fp_names(names: Val, memo: Val, conv: Val, seed: Val, st: Val) -> Val {
    if names.is_none() {
        cons(cons(conv, seed), st)
    } else {
        let rr = xa_air_h2l_fresh_val(st);
        let mr = if al_truthy(&(xa_sb_has_p(head(names), memo))) {
            xa_air_h2l_fresh_val(tail(rr))
        } else {
            cons(None, tail(rr))
        };
        xa_air_h2l_fp_names(tail(names), memo, xa_sb_put(head(names), cons(head(rr), head(mr)), conv), xa_sb_put(head(names), head(rr), seed), tail(mr))
    }
}

/// Rewrite a block's parameters: each selected one becomes its raw `f64` parameter, and the memo `val` parameters are
/// appended in order.
pub fn xa_air_h2l_fp_block_params(ps: Val, conv: Val, pacc: Val, macc: Val) -> Val {
    if ps.is_none() {
        xa_append_fast(reverse(pacc), reverse(macc))
    } else {
        let p = head(ps);
        let c = xa_sb_get_val(nth(0, p), conv);
        if c.is_none() {
            xa_air_h2l_fp_block_params(tail(ps), conv, cons(p, pacc), macc)
        } else {
            xa_air_h2l_fp_block_params(tail(ps), conv, cons(vec![head(c), "f64", None], pacc), (if tail(c).is_none() { macc } else { cons(vec![tail(c), "val", None], macc) }))
        }
    }
}

/// Raw f64 operand and (when `want-memo`) memo operand for edge argument `a` into a selected parameter: a selected
/// parameter forwards its own pair; a value with a live unboxed register passes it (memo `nil` when its box was elided,
/// else the box); any other (known f64) value is loaded. Returns `((raw . memo) . st)`.
pub fn xa_air_h2l_fp_edge_arg(a: Val, conv: Val, want_memo: Val, st: Val) -> Val {
    let v = xa_air_v_op_arg1(a);
    let c = xa_sb_get_val(v, conv);
    let uv = xa_sb_get_val(v, xa_air_h2l_st_f64map(st));
    if (!c.is_none()) {
        cons(
            cons(
                vec![sym("var"), head(c)],
                (if al_truthy(&(want_memo)) { vec![sym("var"), tail(c)] } else { None })
            ),
            st
        )
    } else if ((!uv.is_none()) && al_truthy(&(xa_sb_has_p(v, xa_air_h2l_st_elidebox(st))))) {
        if al_truthy(&(want_memo)) {
            let nr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], st);
            cons(cons(vec![sym("var"), uv], vec![sym("var"), head(nr)]), tail(nr))
        } else {
            cons(cons(vec![sym("var"), uv], None), st)
        }
    } else if (!uv.is_none()) {
        cons(cons(vec![sym("var"), uv], a), st)
    } else {
        let lr = xa_air_h2l_emit_fresh(
            "f64",
            "l.load",
            vec![vec![sym("imm-type"), "f64"], a, vec![sym("imm-i"), 3]],
            st
        );
        cons(cons(vec![sym("var"), head(lr)], a), tail(lr))
    }
}

/// Rewrite the arguments of one edge into a block with selected parameters (memo arguments appended in order).
/// Returns `(args . st)`.
pub fn xa_air_h2l_fp_edge_args(args: Val, qs: Val, conv: Val, racc: Val, macc: Val, st: Val) -> Val {
    if args.is_none() {
        cons(xa_append_fast(reverse(racc), reverse(macc)), st)
    } else {
        let a = head(args);
        let q = (if pairp(qs) { head(qs) } else { None });
        if (pairp(q) && al_truthy(&(xa_sb_has_p(nth(0, q), conv)))) {
            let wm = (!((tail(xa_sb_get_val(nth(0, q), conv))).is_none()));
            let r = xa_air_h2l_fp_edge_arg(a, conv, wm, st);
            xa_air_h2l_fp_edge_args(tail(args), tail(qs), conv, cons(head(head(r)), racc), (if al_truthy(&(wm)) { cons(tail(head(r)), macc) } else { macc }), tail(r))
        } else {
            xa_air_h2l_fp_edge_args(tail(args), (if pairp(qs) { tail(qs) } else { None }), conv, cons(a, racc), macc, st)
        }
    }
}

/// Rewrite the `blk-ref`/`sw-arm` operands of a terminator for targets with selected parameters. Returns `(ops . st)`.
pub fn xa_air_h2l_fp_term_ops(ops: Val, conv: Val, bpm: Val, acc: Val, st: Val) -> Val {
    if ops.is_none() {
        cons(reverse(acc), st)
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            let r = xa_air_h2l_fp_edge_args(nth(2, o), xa_sb_get_val(nth(1, o), bpm), conv, None, None, st);
            xa_air_h2l_fp_term_ops(tail(ops), conv, bpm, cons(vec![sym("blk-ref"), nth(1, o), head(r)], acc), tail(r))
        } else if (pairp(o) &&
            al_eq(head(o), sym("sw-arm")) &&
            pairp(nth(2, o)) &&
            al_eq(head(nth(2, o)), sym("blk-ref"))) {
            let b = nth(2, o);
            let r = xa_air_h2l_fp_edge_args(nth(2, b), xa_sb_get_val(nth(1, b), bpm), conv, None, None, st);
            xa_air_h2l_fp_term_ops(tail(ops), conv, bpm, cons(vec![sym("sw-arm"), nth(1, o), vec![sym("blk-ref"), nth(1, b), head(r)]], acc), tail(r))
        } else {
            xa_air_h2l_fp_term_ops(tail(ops), conv, bpm, cons(o, acc), st)
        }
    }
}

/// Close the current block with a (substituted) terminator, unboxing edges into selected parameters; a `ret` of a
/// selected parameter returns its memo box when present and boxes the raw value otherwise.
pub fn xa_air_h2l_fp_close(term: Val, conv: Val, bpm: Val, st: Val) -> Val {
    let top = xa_air_term_op(term).to_string();
    let targs = xa_air_term_args(term);
    let src = xa_air_term_src(term);
    let tattrs = xa_air_term_attrs(term);
    let c = if ((top == "ret") &&
            pairp(targs) &&
            tail(targs).is_none() &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("var"))) {
        xa_sb_get_val(xa_air_v_op_arg1(head(targs)), conv)
    } else {
        None
    };
    if (!c.is_none()) {
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), tail(c)]], st);
        let cr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let brb = xa_air_h2l_fresh_blk(tail(cr));
        let brr = xa_air_h2l_fresh_blk(tail(brb));
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brb), None, head(brr), None, src), tail(brr));
        let st2 = xa_air_h2l_close_blk(
            xa_air_mk_term("ret", vec![vec![sym("var"), tail(c)]], src, tattrs),
            xa_air_h2l_open_blk(head(brr), None, None, st1)
        );
        let bxr = xa_air_h2l_box_f64_to(head(c), None, None, None, xa_air_h2l_open_blk(head(brb), None, None, st2));
        xa_air_h2l_close_blk(
            xa_air_mk_term("ret", vec![vec![sym("var"), head(bxr)]], src, tattrs),
            tail(bxr)
        )
    } else if ((top == "jump") || (top == "br") || (top == "switch")) {
        let r = xa_air_h2l_fp_term_ops(targs, conv, bpm, None, st);
        xa_air_h2l_close_blk(xa_air_mk_term(xa_air_term_op(term), head(r), src, tattrs), tail(r))
    } else {
        xa_air_h2l_close_blk(term, st)
    }
}

/// Re-box, at the top of an exit block, each unboxed parameter of `ps` it uses boxed (see `xa-air-h2l-fp-mat-one`).
pub fn xa_air_h2l_fp_mat_blk(ps: Val, conv: Val, st: Val) -> Val {
    if ps.is_none() {
        st
    } else if al_truthy(&(xa_sb_has_p(head(ps), conv))) {
        xa_air_h2l_fp_mat_blk(tail(ps), conv, xa_air_h2l_fp_mat_one(head(ps), xa_sb_get_val(head(ps), conv), st))
    } else {
        xa_air_h2l_fp_mat_blk(tail(ps), conv, st)
    }
}

/// Re-box unboxed parameter `p` (`c` = `(raw . memo-or-nil)`) once: its non-nil memo (the original box, keeping its
/// identity) or else a fresh box. The block's boxed uses of `p` read the box through the substitution map, and f64
/// consumers keep the raw register through `f64-unbox-map`.
pub fn xa_air_h2l_fp_mat_one(p: Val, c: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let r = if tail(c).is_none() {
        xa_air_h2l_box_f64_to(head(c), None, None, None, st)
    } else {
        {
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), tail(c)]], st);
            let cr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
                tail(wr)
            );
            let brb = xa_air_h2l_fresh_blk(tail(cr));
            let brj = xa_air_h2l_fresh_blk(tail(brb));
            let jv = xa_air_h2l_fresh_val(tail(brj));
            let st1 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(head(cr), head(brb), None, head(brj), vec![tail(c)], src),
                tail(jv)
            );
            let bxr = xa_air_h2l_box_f64_to(head(c), None, None, None, xa_air_h2l_open_blk(head(brb), None, None, st1));
            let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brj), vec![head(bxr)], src), tail(bxr));
            cons(head(jv), xa_air_h2l_open_blk(head(brj), vec![vec![head(jv), "val", None]], None, st2))
        }
    };
    let st3 = tail(r);
    let st4 = xa_air_h2l_st_set_kinds(
        st3,
        xa_sb_put(head(r), "f64", xa_air_h2l_st_kmap(st3)),
        xa_air_h2l_st_dkmap(st3)
    );
    xa_air_h2l_st_set_f64map(
        xa_air_h2l_st_set_subst(st4, xa_sb_put(p, head(r), xa_air_h2l_st_subst(st4))),
        xa_sb_put(head(r), head(c), xa_air_h2l_st_f64map(st4))
    )
}

/// Lower all AIR-H instructions in a block's instruction vector sequentially into AIR-L.
pub fn xa_air_h2l_insts_loop(insts: Val, i: Val, n: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins0 = al_vec_ref(insts, i);
        let op0 = (if vecp(ins0) { ins0[2] } else { xa_air_inst_op(ins0) });
        let ins = if ((op0 == "call.rt") || al_eq(op0, sym("call.rt"))) {
            xa_air_h2l_maybe_fxuse_inst(ins0, insts, i, n, valtbl, blocks, st)
        } else {
            ins0
        };
        xa_air_h2l_insts_loop(insts, al_wrap((i + 1)), n, valtbl, blocks, xa_air_h2l_inst(ins, valtbl, blocks, st))
    }
}

/// Lower every basic block of a function from AIR-H to AIR-L, resetting `f64-unbox-map` per block (to the raw
/// registers of unboxed f64 parameters, `fp` = `(conv seed bpm mat)` or nil) and substituting terminator operands. An
/// exit block first re-boxes the unboxed parameters it uses boxed (`mat`, see `xa-air-h2l-fp-mat-one`).
pub fn xa_air_h2l_blks_loop(blocks: Val, b: Val, nb: Val, valtbl: Val, fp: Val, up: Val, seed: Val, st: Val) -> Val {
    if (b >= nb) {
        st
    } else {
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let bs = xa_word_u64_blk_setup(
            bname,
            xa_air_blk_params(blk),
            xa_air_blk_attrs(blk),
            b,
            fp,
            up,
            seed,
            valtbl,
            st
        );
        let st1 = nth(0, bs);
        let bvt = nth(1, bs);
        let vs1 = xa_air_h2l_st_vs(st1);
        let fz = (if vs1.is_none() { None } else { xa_sb_get_val(b, vs1[7]) });
        if (!fz.is_none()) {
            xa_air_h2l_blks_loop(blocks, al_wrap((b + 1)), nb, valtbl, fp, up, seed, xa_air_h2l_st_set_subst(
                xa_air_h2l_emit_is_br(fz, xa_air_h2l_vs_leave(b, xa_air_h2l_insts_loop(insts, 0, al_wrap((insts.len() - 1)), bvt, blocks, st1))),
                xa_air_h2l_st_subst(st)
            ))
        } else {
            xa_air_h2l_blks_loop_term(blocks, b, nb, valtbl, bvt, fp, up, seed, insts, term, st1, st)
        }
    }
}

/// Value table for one exit block's instructions: each re-boxed parameter's box (its substitute) borrows the
/// parameter's own entry (a boxed `val` with its `f64` facts), so type and fact queries on the box still answer.
pub fn xa_air_h2l_fp_mat_vt(ps: Val, subst: Val, valtbl: Val) -> Val {
    if ps.is_none() {
        valtbl
    } else if al_truthy(&(xa_sb_has_p(head(ps), subst))) {
        xa_air_h2l_fp_mat_vt(tail(ps), subst, map_put(valtbl, xa_sb_get_val(head(ps), subst), valtbl.get(head(ps))))
    } else {
        xa_air_h2l_fp_mat_vt(tail(ps), subst, valtbl)
    }
}

/// Lower block `b`'s instructions and its own terminator (the unfused path of `xa-air-h2l-blks-loop`), then continue;
/// `bvt` is the value table for this block's instructions (`valtbl` plus any re-boxed parameter).
pub fn xa_air_h2l_blks_loop_term(blocks: Val, b: Val, nb: Val, valtbl: Val, bvt: Val, fp: Val, up: Val, seed: Val, insts: Val, term: Val, st1: Val, st: Val) -> Val {
    let st2 = xa_air_h2l_vs_leave(b, xa_air_h2l_insts_loop(insts, 0, insts.len(), bvt, blocks, st1));
    let sub2 = xa_air_h2l_st_subst(st2);
    let nterm = (if term.is_none() { None } else { (if (sub2.len() == 0) { term } else { {
        let targs = xa_air_term_args(term);
        let ntargs = xa_air_h2l_subst_ops(targs, sub2);
        if al_eq(ntargs, targs) {
            term
        } else {
            xa_air_mk_term(xa_air_term_op(term), ntargs, xa_air_term_src(term), xa_air_term_attrs(term))
        }
    } }) });
    xa_air_h2l_blks_loop(blocks, al_wrap((b + 1)), nb, valtbl, fp, up, seed, xa_air_h2l_st_set_subst(
        xa_word_u64_close_both(nterm, fp, up, valtbl, blocks, st2),
        xa_air_h2l_st_subst(st)
    ))
}

/// Append all deferred per-function shared cold trap blocks at the end of the lowered function.
pub fn xa_air_h2l_emit_shared_trap_blks(ents: Val, st: Val) -> Val {
    if ents.is_none() {
        st
    } else {
        let e = head(ents);
        xa_air_h2l_emit_shared_trap_blks(tail(ents), xa_air_h2l_emit_trap_blk(head(tail(e)), head(e), tail(tail(e)), st))
    }
}

/// Root SSA name of a `var` operand through the refine/check substitution map, else nil.
pub fn xa_air_h2l_vs_root(op: Val, subst: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_air_h2l_resolve_var(xa_air_v_op_arg1(op), subst, 0)
    } else {
        None
    }
}

/// Constant non-negative index `k` of an element-read index operand (a raw `i64` immediate or a constant fixnum).
pub fn xa_air_h2l_vs_const_idx(io: Val, valtbl: Val, blocks: Val) -> Val {
    let is_i64 = (xa_air_v_op_type(io, valtbl) == "i64");
    xa_air_h2l_const_nonneg_idx(
        io,
        is_i64,
        (if al_truthy(&(is_i64)) { None } else { xa_air_h2l_const_fixnum(io, valtbl, blocks) }),
        268435454
    )
}

/// True for the runtime length routines of a vector family whose result is the element count the header stores at
/// +3: exactly the quantity `vec-len`/`len` return and every element bounds check compares against.
pub fn xa_air_h2l_vs_tlen_rt_p(cn: Val) -> Val {
    (
        (cn == "rt_b_vec_len") ||
        (
            (cn == "rt_b_f64_vec_len") ||
            (
                (cn == "rt_b_i64_vec_len") ||
                ((cn == "rt_b_f32_vec_len") || ((cn == "rt_b_i32_vec_len") || (cn == "rt_b_u8_vec_len")))
            )
        )
    )
}

/// Kind a length routine verifies before returning the count, as the short tag the length keys carry: "gen" for
/// polymorphic `len` (which accepts strings, lists and maps and verifies no vector kind at all) and one tag per
/// vector family. Nil for anything that is not a length routine. Keys are partitioned by this tag so a length a
/// dominating read produced under one kind never stands in for a read that must still verify a different one.
pub fn xa_air_h2l_vs_len_kt(cn: Val) -> Val {
    if (cn == "rt_b_len") {
        "gen"
    } else if (cn == "rt_b_vec_len") {
        "vec"
    } else if (cn == "rt_b_f64_vec_len") {
        "f64v"
    } else if (cn == "rt_b_i64_vec_len") {
        "i64v"
    } else if (cn == "rt_b_f32_vec_len") {
        "f32v"
    } else if (cn == "rt_b_i32_vec_len") {
        "i32v"
    } else if (cn == "rt_b_u8_vec_len") {
        "u8v"
    } else if (cn == "rt_b_string_length") {
        "str"
    } else {
        None
    }
}

/// Verified kind of a length-read descriptor tag, else nil for the element-read and `h.vec.new` tags. `h.vec.len`
/// ("L") verifies the plain vector kind exactly as `rt_b_vec_len` ("Nvec") does, so both carry "vec".
pub fn xa_air_h2l_vs_tag_kt(tag: Val) -> Val {
    if (tag == "L") {
        "vec"
    } else if (tag == "Ngen") {
        "gen"
    } else if (tag == "Nvec") {
        "vec"
    } else if (tag == "Nf64v") {
        "f64v"
    } else if (tag == "Ni64v") {
        "i64v"
    } else if (tag == "Nf32v") {
        "f32v"
    } else if (tag == "Ni32v") {
        "i32v"
    } else if (tag == "Nu8v") {
        "u8v"
    } else if (tag == "Nstr") {
        "str"
    } else {
        None
    }
}

/// Kind tags of the typed length families, in key order: the facts a polymorphic `len` may soundly reuse, since
/// each one was established by a routine that proved its container kind before returning the element/byte count.
pub fn xa_air_h2l_vs_kind_tags() -> Val {
    vec!["vec", "f64v", "i64v", "f32v", "i32v", "u8v", "str"]
}

/// True for the runtime element-read routines of a typed vector: a completed read proves the stored count
/// exceeds the index (unlike `rt_b_at` on a list, which yields nil past the end).
pub fn xa_air_h2l_vs_tref_rt_p(cn: Val) -> Val {
    (
        (cn == "rt_b_f64_vec_ref") ||
        (
            (cn == "rt_b_i64_vec_ref") ||
            ((cn == "rt_b_f32_vec_ref") || ((cn == "rt_b_i32_vec_ref") || (cn == "rt_b_u8_vec_ref")))
        )
    )
}

/// Constant negative index `k` (`-1` = last element) of an element-read index operand, else nil. Only `vec-ref`
/// and the typed `*-vec-ref` routines resolve a negative index against the length, so only they use this.
pub fn xa_air_h2l_vs_neg_idx(io: Val, valtbl: Val, blocks: Val) -> Val {
    let is_i64 = (xa_air_v_op_type(io, valtbl) == "i64");
    let k = (if (al_truthy(&(is_i64)) && al_eq(xa_air_v_op_tag(io), sym("imm-i"))) { xa_air_v_op_arg1(io) } else { (if al_truthy(&(is_i64)) { None } else { {
        let c = xa_air_h2l_const_fixnum(io, valtbl, blocks);
        if pairp(c) {
            tail(c)
        } else {
            None
        }
    } }) });
    if (numberp(k) && f64p(k).is_none() && (k < 0) && (k > -268435454)) {
        k
    } else {
        None
    }
}

/// Vector-read descriptor `(tag root k)` of a single-destination AIR-H instruction: "L" `h.vec.len`, "N<kind>" a
/// length routine tagged with the kind it verifies ("Ngen" polymorphic `rt_b_len`, "Nvec", "Nf64v", "Ni64v",
/// "Nf32v", "Ni32v", "Nu8v"), "R" constant-index `h.vec.ref`, "A" constant-index `rt_b_at`, "T" constant-index
/// typed `rt_b_*_vec_ref`, "G" negative constant-index `vec-ref` / typed `*-vec-ref`, "V" `h.vec.new`
/// (root = its result, k = its length).
pub fn xa_air_h2l_vs_desc(op: Val, ins: Val, subst: Val, valtbl: Val, blocks: Val) -> Val {
    if (!((op == "call.rt") || (op == "h.str.len") || al_truthy(&(string_eq_at(op, 0, "h.vec."))))) {
        None
    } else {
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        if ((!pairp(dsts)) || pairp(tail(dsts)) || (!(xa_air_v_dst_type(head(dsts)) == "val"))) {
            None
        } else if (op == "h.vec.len") {
            let r = (if pairp(args) { xa_air_h2l_vs_root(head(args), subst) } else { None });
            if r.is_none() {
                None
            } else {
                vec!["L", r, None]
            }
        } else if (op == "h.str.len") {
            let r = (if pairp(args) { xa_air_h2l_vs_root(head(args), subst) } else { None });
            if r.is_none() {
                None
            } else {
                vec!["Nstr", r, None]
            }
        } else if (op == "h.vec.ref") {
            if (pairp(args) && pairp(tail(args))) {
                let r = xa_air_h2l_vs_root(head(args), subst);
                let k = xa_air_h2l_vs_const_idx(nth(1, args), valtbl, blocks);
                if r.is_none() {
                    None
                } else if (!k.is_none()) {
                    vec!["R", r, k]
                } else {
                    let nk = xa_air_h2l_vs_neg_idx(nth(1, args), valtbl, blocks);
                    if nk.is_none() {
                        None
                    } else {
                        vec!["G", r, nk]
                    }
                }
            } else {
                None
            }
        } else if (op == "h.vec.new") {
            vec!["V", head(head(dsts)), xa_list_len(args)]
        } else if ((op == "call.rt") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            let cn = xa_air_v_op_arg1(head(args)).to_string();
            if ((!xa_air_h2l_vs_len_kt(cn).is_none()) && (xa_list_len(args) == 2)) {
                let r = xa_air_h2l_vs_root(nth(1, args), subst);
                if r.is_none() {
                    None
                } else {
                    vec![concat("N", xa_air_h2l_vs_len_kt(cn)), r, None]
                }
            } else if ((cn == "rt_b_at") && (xa_list_len(args) == 3)) {
                let r = xa_air_h2l_vs_root(nth(1, args), subst);
                let k = xa_air_h2l_vs_const_idx(nth(2, args), valtbl, blocks);
                if (r.is_none() || k.is_none()) {
                    None
                } else {
                    vec!["A", r, k]
                }
            } else if (al_truthy(&(xa_air_h2l_vs_tref_rt_p(cn))) && (xa_list_len(args) == 3)) {
                let r = xa_air_h2l_vs_root(nth(1, args), subst);
                let k = xa_air_h2l_vs_const_idx(nth(2, args), valtbl, blocks);
                if r.is_none() {
                    None
                } else if (!k.is_none()) {
                    vec!["T", r, k]
                } else {
                    let nk = xa_air_h2l_vs_neg_idx(nth(2, args), valtbl, blocks);
                    if nk.is_none() {
                        None
                    } else {
                        vec!["G", r, nk]
                    }
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// In-place FBIP updates disable vector read reuse, but not length facts or header-subtag checks.
pub fn xa_air_h2l_vs_fbip_p(op: Val, args: Val) -> Val {
    al_or(
        (if (op.len() >= 6) { string_eq_at(op, al_wrap((op.len() - 6)), ".reuse") } else { None }),
        || if (op == "call.rt") {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    string_eq_at(xa_air_v_op_arg1(head(args)).to_string(), 0, "rt_fbip_")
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

/// Read-key string of descriptor tag `tag` on `root` (with constant index `k` for element reads).
pub fn xa_air_h2l_vs_key(tag: Val, root: Val, k: Val) -> Val {
    if k.is_none() {
        xa_cat3(tag, "|", root)
    } else {
        xa_cat5(tag, "|", root, "|", k.to_string())
    }
}

/// Defining AIR-H instruction of SSA value `vn` (via the value table), or nil for parameters and unknown values.
pub fn xa_air_h2l_vs_def_inst(vn: Val, valtbl: Val, blocks: Val) -> Val {
    let ve = xa_air_v_val_entry(vn, valtbl);
    if (!pairp(ve)) {
        None
    } else {
        let t3 = tail(tail(tail(ve)));
        let vb = head(t3);
        let vi = head(tail(t3));
        if ((!numberp(vb)) || (!numberp(vi)) || (vb < 0) || (vi < 0) || (vb >= blocks.len())) {
            None
        } else {
            let insts = xa_air_blk_insts(al_vec_ref(blocks, vb));
            if (vi >= insts.len()) {
                None
            } else {
                al_vec_ref(insts, vi)
            }
        }
    }
}

/// Relation of a comparison opcode on fixnums as 'ge/'gt/'le/'lt/'eq, else nil.
pub fn xa_air_h2l_vs_rel(op: Val) -> Val {
    if ((op == "h.fx.ge") || (op == "h.ge")) {
        sym("ge")
    } else if ((op == "h.fx.gt") || (op == "h.gt")) {
        sym("gt")
    } else if ((op == "h.fx.le") || (op == "h.le")) {
        sym("le")
    } else if ((op == "h.fx.lt") || (op == "h.lt")) {
        sym("lt")
    } else if ((op == "h.fx.eq") || (op == "h.num.eq") || (op == "h.eq")) {
        sym("eq")
    } else {
        None
    }
}

/// Relation with its operands swapped.
pub fn xa_air_h2l_vs_flip(rel: Val) -> Val {
    if al_eq(rel, sym("ge")) {
        sym("le")
    } else if al_eq(rel, sym("gt")) {
        sym("lt")
    } else if al_eq(rel, sym("le")) {
        sym("ge")
    } else if al_eq(rel, sym("lt")) {
        sym("gt")
    } else {
        rel
    }
}

/// Raise the proven minimum length of `root` in `ml` to `n` (bounds below 1 prove nothing).
pub fn xa_air_h2l_vs_raise(root: Val, n: Val, ml: Val) -> Val {
    let old = xa_sb_get_val(root, ml);
    if ((n < 1) || ((!old.is_none()) && (old >= n))) {
        ml
    } else {
        xa_sb_put(root, n, ml)
    }
}

/// Key of the exact-length fact of `root` under verified kind `kt` in the length-fact map (`E|<kt>|<root>`): the
/// length read of `root` on this edge is exactly `N`, not merely at least `N`, and the routine that proved it
/// verified kind `kt`. Partitioning by kind keeps a fact a polymorphic `len` (or one vector family) established
/// from folding a read that must still verify a different kind. `P|` and `A|` (`at` reads) share the same map.
pub fn xa_air_h2l_vs_exact_key(root: Val, kt: Val) -> Val {
    xa_cat4("E|", kt, "|", root)
}

/// Record `length(root) == n` as verified under kind `kt` (a `len == N` branch edge, or the exact size of an
/// `h.vec.new`). A later contradictory fact of the same kind simply replaces this one: it dominates, and two
/// different exact lengths of one value make the code holding both unreachable.
pub fn xa_air_h2l_vs_set_exact(root: Val, kt: Val, n: Val, ml: Val) -> Val {
    if (root.is_none() || kt.is_none() || (n < 0)) {
        ml
    } else {
        xa_sb_put(xa_air_h2l_vs_exact_key(root, kt), n, ml)
    }
}

/// Exact length proven for `root` under verified kind `kt`, else nil.
pub fn xa_air_h2l_vs_exact_get(root: Val, kt: Val, ml: Val) -> Val {
    if (root.is_none() || kt.is_none()) {
        None
    } else {
        xa_sb_get_val(xa_air_h2l_vs_exact_key(root, kt), ml)
    }
}

/// Exact length proven for `root` under any kind in `kts`, else nil. Only a read whose own verification is implied
/// by the fact's kind may use this: a fact of any vector family proves both the kind and the element count a
/// polymorphic `len` would return, and every negative constant index resolves against that same count once the
/// read's own kind check has passed.
pub fn xa_air_h2l_vs_exact_any(root: Val, kts: Val, ml: Val) -> Val {
    if (root.is_none() || kts.is_none()) {
        None
    } else {
        let v = xa_air_h2l_vs_exact_get(root, head(kts), ml);
        if v.is_none() {
            xa_air_h2l_vs_exact_any(root, tail(kts), ml)
        } else {
            v
        }
    }
}

/// Exact length of `root` proven under any kind: the polymorphic fact first, then each vector family's. Only a read
/// whose own verification the fact's kind implies may use it: every family's fact proves both the kind and the
/// element count `len` returns, and a negative constant index resolves against that count once the read's own kind
/// check has passed.
pub fn xa_air_h2l_vs_exact_any_kind(root: Val, ml: Val) -> Val {
    let g = xa_air_h2l_vs_exact_get(root, "gen", ml);
    if g.is_none() {
        xa_air_h2l_vs_exact_any(root, xa_air_h2l_vs_kind_tags(), ml)
    } else {
        g
    }
}

/// Minimum length implied by `len REL k` having truth value `truth` (nil when it bounds nothing from below).
pub fn xa_air_h2l_vs_bound(rel: Val, truth: Val, k: Val) -> Val {
    if (al_truthy(&(truth)) && (al_eq(rel, sym("ge")) || al_eq(rel, sym("eq")))) {
        k
    } else if (al_truthy(&(truth)) && al_eq(rel, sym("gt"))) {
        al_wrap((k + 1))
    } else if ((!al_truthy(&(truth))) && al_eq(rel, sym("lt"))) {
        k
    } else if ((!al_truthy(&(truth))) && al_eq(rel, sym("le"))) {
        al_wrap((k + 1))
    } else {
        None
    }
}

/// Add the length facts of branch condition `c-op` taking value `truth`: a comparison of a length read (`lenof` maps
/// length-read results to `(root . kind)`, the value read and the kind that read verified) with a fixnum constant
/// raises the minimum length, and a true `len == N` edge also pins the exact length under that kind (which folds
/// later length reads verifying the same kind, and proves constant indices in bounds).
pub fn xa_air_h2l_vs_cond_fact(c_op: Val, truth: Val, valtbl: Val, blocks: Val, lenof: Val, ml: Val) -> Val {
    let ins = if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks)
    } else {
        None
    };
    if ins.is_none() {
        ml
    } else {
        let rel = xa_air_h2l_vs_rel(xa_air_inst_op(ins).to_string());
        let args = xa_air_inst_args(ins);
        if (rel.is_none() || (!(xa_list_len(args) == 2))) {
            ml
        } else {
            let a = nth(0, args);
            let b = nth(1, args);
            let ra = if al_eq(xa_air_v_op_tag(a), sym("var")) {
                xa_sb_get_val(xa_air_v_op_arg1(a), lenof)
            } else {
                None
            };
            let rb = if al_eq(xa_air_v_op_tag(b), sym("var")) {
                xa_sb_get_val(xa_air_v_op_arg1(b), lenof)
            } else {
                None
            };
            let kb = (if ra.is_none() { None } else { xa_air_h2l_const_fixnum(b, valtbl, blocks) });
            let ka = if ((!ra.is_none()) || rb.is_none()) {
                None
            } else {
                xa_air_h2l_const_fixnum(a, valtbl, blocks)
            };
            let rp = (if kb.is_none() { rb } else { ra });
            let root = (if rp.is_none() { None } else { head(rp) });
            let kt = (if rp.is_none() { None } else { tail(rp) });
            let rel2 = (if kb.is_none() { xa_air_h2l_vs_flip(rel) } else { rel });
            let kc = (if kb.is_none() { ka } else { kb });
            let k = (if kc.is_none() { None } else { tail(kc) });
            let n = (if k.is_none() { None } else { xa_air_h2l_vs_bound(rel2, truth, k) });
            let ml1 = (if (n.is_none() || root.is_none()) { ml } else { xa_air_h2l_vs_raise(root, n, ml) });
            if (al_truthy(&(truth)) && al_eq(rel2, sym("eq")) && (!k.is_none()) && (k >= 0)) {
                xa_air_h2l_vs_set_exact(root, kt, k, ml1)
            } else {
                ml1
            }
        }
    }
}

/// Length facts on entry to block `b` from its single predecessor `p`'s `br` terminator: the constant length bounds of
/// `xa-air-h2l-vs-cond-fact`, then the relational facts of `xa-air-h2l-bce-cond-fact`.
pub fn xa_air_h2l_vs_edge_fact(p: Val, b: Val, blocks: Val, subst: Val, valtbl: Val, lenof: Val, ml: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(blocks, p));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (term.is_none() ||
        (!(xa_air_term_op(term).to_string() == "br")) ||
        (!(xa_list_len(targs) == 3)) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))))) {
        ml
    } else {
        let bname = xa_air_blk_name(al_vec_ref(blocks, b));
        let tn = nth(1, nth(1, targs));
        let fname = nth(1, nth(2, targs));
        let truth = (if ((tn == bname) && (!(fname == bname))) { true } else { (if ((fname == bname) && (!(tn == bname))) { sym("f") } else { None }) });
        if truth.is_none() {
            ml
        } else {
            let tv = al_eq(truth, true);
            xa_air_h2l_bce_cond_fact(nth(0, targs), tv, subst, valtbl, blocks, lenof, xa_air_h2l_vs_cond_fact(nth(0, targs), tv, valtbl, blocks, lenof, ml))
        }
    }
}

/// Truth of comparison `ins` (a length read against a fixnum constant, either operand order) implied by the proven
/// minimum lengths `ml` (lengths are never negative): 't, 'f, or nil when undecided. Only plain `ml` keys count: the
/// `A|` keys that `at` reads raise do not bound list lengths (`at` past a list's end yields nil).
pub fn xa_air_h2l_vs_cmp_truth(op: Val, ins: Val, valtbl: Val, blocks: Val, lenof: Val, ml: Val) -> Val {
    let rel = xa_air_h2l_vs_rel(op);
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    if (rel.is_none() ||
        (!(xa_list_len(args) == 2)) ||
        (!pairp(dsts)) ||
        pairp(tail(dsts)) ||
        (!(xa_air_v_dst_type(head(dsts)) == "b1"))) {
        None
    } else {
        let a = nth(0, args);
        let b = nth(1, args);
        let ra = if al_eq(xa_air_v_op_tag(a), sym("var")) {
            xa_sb_get_val(xa_air_v_op_arg1(a), lenof)
        } else {
            None
        };
        let rb = if (ra.is_none() && al_eq(xa_air_v_op_tag(b), sym("var"))) {
            xa_sb_get_val(xa_air_v_op_arg1(b), lenof)
        } else {
            None
        };
        let kc = (if (!ra.is_none()) { xa_air_h2l_const_fixnum(b, valtbl, blocks) } else { (if (!rb.is_none()) { xa_air_h2l_const_fixnum(a, valtbl, blocks) } else { None }) });
        if kc.is_none() {
            None
        } else {
            let r = (if ra.is_none() { xa_air_h2l_vs_flip(rel) } else { rel });
            let m0 = xa_sb_get_val(head((if ra.is_none() { rb } else { ra })), ml);
            let m = (if m0.is_none() { 0 } else { m0 });
            let k = tail(kc);
            if (al_eq(r, sym("ge")) && (m >= k)) {
                true
            } else if (al_eq(r, sym("gt")) && (m > k)) {
                true
            } else if (al_eq(r, sym("lt")) && (m >= k)) {
                sym("f")
            } else if (al_eq(r, sym("le")) && (m > k)) {
                sym("f")
            } else if (al_eq(r, sym("eq")) && (m > k)) {
                sym("f")
            } else {
                None
            }
        }
    }
}

/// Extract the `var` operand when `c-op` is `l.eq (l.and (l.load i64 v -5) 248) 104`, proving `v` is a plain
/// tag-5 boxed vector (subtag 104); returns its resolved root name or nil.
pub fn xa_air_h2l_vs_plain_cond_root(c_op: Val, subst: Val, valtbl: Val, blocks: Val) -> Val {
    let cins = if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks)
    } else {
        None
    };
    if (cins.is_none() ||
        (!(xa_air_inst_op(cins).to_string() == "l.eq")) ||
        (!(xa_list_len(xa_air_inst_args(cins)) == 2))) {
        None
    } else {
        let ca = xa_air_inst_args(cins);
        let sub_op = (if (al_eq(xa_air_v_op_tag(nth(1, ca)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, ca)) == 104)) { nth(0, ca) } else { (if (al_eq(xa_air_v_op_tag(nth(0, ca)), sym("imm-i")) && (xa_air_v_op_arg1(nth(0, ca)) == 104)) { nth(1, ca) } else { None }) });
        let sins = if ((!sub_op.is_none()) && al_eq(xa_air_v_op_tag(sub_op), sym("var"))) {
            xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(sub_op), valtbl, blocks)
        } else {
            None
        };
        if (sins.is_none() ||
            (!(xa_air_inst_op(sins).to_string() == "l.and")) ||
            (!(xa_list_len(xa_air_inst_args(sins)) == 2))) {
            None
        } else {
            let sa = xa_air_inst_args(sins);
            let hdr_op = (if (al_eq(xa_air_v_op_tag(nth(1, sa)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, sa)) == 248)) { nth(0, sa) } else { (if (al_eq(xa_air_v_op_tag(nth(0, sa)), sym("imm-i")) && (xa_air_v_op_arg1(nth(0, sa)) == 248)) { nth(1, sa) } else { None }) });
            let hins = if ((!hdr_op.is_none()) && al_eq(xa_air_v_op_tag(hdr_op), sym("var"))) {
                xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(hdr_op), valtbl, blocks)
            } else {
                None
            };
            if ((!hins.is_none()) &&
                (xa_air_inst_op(hins).to_string() == "l.load") &&
                (xa_list_len(xa_air_inst_args(hins)) == 3) &&
                al_truthy(&({
                    let ha = xa_air_inst_args(hins);
                    (
                        al_eq(xa_air_v_op_tag(nth(0, ha)), sym("imm-type")) &&
                        (
                            ((xa_air_v_op_arg1(nth(0, ha))).to_string() == "i64") &&
                            (al_eq(xa_air_v_op_tag(nth(2, ha)), sym("imm-i")) && (xa_air_v_op_arg1(nth(2, ha)) == -5))
                        )
                    )
                }))) {
                xa_air_h2l_vs_root(nth(1, xa_air_inst_args(hins)), subst)
            } else {
                None
            }
        }
    }
}

/// Plain-vector (`subtag 104`) edge facts on entry to block `b` from its single predecessor `p`'s `br` terminator.
pub fn xa_air_h2l_vs_edge_plain(p: Val, b: Val, blocks: Val, subst: Val, valtbl: Val, plain: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(blocks, p));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (term.is_none() ||
        (!(xa_air_term_op(term).to_string() == "br")) ||
        (!(xa_list_len(targs) == 3)) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))))) {
        plain
    } else {
        let bname = xa_air_blk_name(al_vec_ref(blocks, b));
        let tn = nth(1, nth(1, targs));
        let fname = nth(1, nth(2, targs));
        if ((tn == bname) && (!(fname == bname))) {
            let pr = xa_air_h2l_vs_plain_cond_root(nth(0, targs), subst, valtbl, blocks);
            if pr.is_none() {
                plain
            } else {
                xa_sb_put(pr, true, plain)
            }
        } else {
            plain
        }
    }
}

/// Extract vector root for dynamic-index `h.vec.ref` / `rt_b_at` (for recording plain-vec reads).
pub fn xa_air_h2l_vs_dyn_vec_root(ins: Val, subst: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    if ((!pairp(dsts)) || pairp(tail(dsts)) || (!(xa_air_v_dst_type(head(dsts)) == "val"))) {
        None
    } else if ((op == "h.vec.ref") && pairp(args)) {
        xa_air_h2l_vs_root(head(args), subst)
    } else if ((op == "call.rt") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        (xa_air_v_op_arg1(head(args)).to_string() == "rt_b_at")) {
        xa_air_h2l_vs_root(nth(1, args), subst)
    } else {
        None
    }
}

/// Collect resolved SSA variable names of `h.vec.new` arguments (<= 12 elements, all `'var`), or nil.
pub fn xa_air_h2l_vs_vn_args(args: Val, subst: Val, cse: Val, acc: Val) -> Val {
    if args.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else if (!(al_eq(xa_air_v_op_tag(head(args)), sym("var")))) {
        None
    } else {
        let r0 = xa_air_h2l_resolve_var(xa_air_v_op_arg1(head(args)), subst, 0);
        let r1 = xa_air_h2l_resolve_var(r0, cse, 0);
        xa_air_h2l_vs_vn_args(tail(args), subst, cse, cons(r1, acc))
    }
}

/// Recognize `(l.load (imm-type "val") v (imm-i off))` at a plain-vector element slot (`off = 11 + 8*k`, `k >= 0`),
/// returning `(root . k)` or nil.
pub fn xa_air_h2l_vs_vload_slot(ins: Val, subst: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    if ((op == "l.load") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (xa_air_v_dst_type(head(dsts)) == "val") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, args))).to_string() == "val") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))) {
        let off = xa_air_v_op_arg1(nth(2, args));
        if (numberp(off) && (!f64p(off)) && (off >= 11) && ((al_wrap((off - 11)) & 7) == 0)) {
            cons(xa_air_h2l_vs_root(nth(1, args), subst), (al_wrap((off - 11)) >> 3))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a call, raw write, volatile read or fence invalidates heap-vector forwarding.
pub fn xa_air_h2l_vs_call_clobbers_p(ins: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    if ((op == "call") ||
        (op == "call.clo") ||
        (op == "call.u") ||
        (op == "h.mv.call") ||
        (op == "l.store") ||
        (op == "l.storex") ||
        (op == "l.store.rel") ||
        (op == "l.store.sc") ||
        (op == "l.store.wb") ||
        (op == "l.store.vol") ||
        (op == "l.load.vol") ||
        (op == "l.fence")) {
        true
    } else if (op == "call.rt") {
        let args = xa_air_inst_args(ins);
        let cn = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            ""
        };
        (!((cn == "rt_b_at") ||
            (cn == "rt_b_len") ||
            (cn == "rt_b_vec_len") ||
            (cn == "rt_b_vec_ref") ||
            (cn == "rt_b_string_length") ||
            (cn == "rt_b_char_code_at")))
    } else {
        None
    }
}

/// Look up an intra-block forwarded element variable from `vne` (`root -> elem-vec`) for slot `k`, else nil.
pub fn xa_air_h2l_vs_vne_get(root: Val, k: Val, vne: Val) -> Val {
    if ((vne.len() == 0) || root.is_none() || k.is_none() || (k < 0)) {
        None
    } else {
        let ev = xa_sb_get_val(root, vne);
        if ((!ev.is_none()) && (k < ev.len())) {
            al_vec_ref(ev, k)
        } else {
            None
        }
    }
}

/// Walk one block's instructions with the reads available (`avail`: key -> result), length bounds (`ml`),
/// proven plain-vector (`subtag 104`) set (`plain`), and intra-block `h.vec.new` elements (`vne`).
/// `acc` is `(vec cse inb lenof cmpk plain-insts)`. Returns `((list avail ml plain) . acc)`.
/// True when element read `tag` on `root` may stand in for a dominated identical read: never for `at` ("A": each read
/// of a packed float or wide i64 element boxes afresh), and for `h.vec.ref` ("R") only on a vector this function built
/// with `h.vec.new` (marked `P|root` in `ml`: its slots hold values, whereas a raw f64 struct field boxes afresh).
pub fn xa_air_h2l_vs_reuse_p(tag: Val, root: Val, ml: Val) -> Val {
    ((tag == "R") && (!((xa_sb_get_val(concat("P|", root), ml)).is_none())))
}

/// Result of a dominating length read of `root` that a polymorphic `len` read may stand down for: any typed
/// family's read, which verified its kind and returned the same element count `len` would. The reverse never
/// holds, so a typed read only ever reuses its own kind's key.
pub fn xa_air_h2l_vs_gen_prev(root: Val, kts: Val, avail: Val) -> Val {
    if kts.is_none() {
        None
    } else {
        let v = xa_sb_get_val(xa_air_h2l_vs_key(concat("N", head(kts)), root, None), avail);
        if v.is_none() {
            xa_air_h2l_vs_gen_prev(root, tail(kts), avail)
        } else {
            v
        }
    }
}

/// Walk block instructions in order, recording verified vector shapes and redundant reads.
pub fn xa_air_h2l_vs_insts(insts: Val, i: Val, n: Val, subst: Val, valtbl: Val, blocks: Val, data_map: Val, cse_ok: Val, avail: Val, ml: Val, plain: Val, vne: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(vec![avail, ml, plain], acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let op0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
        let d = if (((c0 == 99) && (op == "call.rt")) ||
                ((c0 == 104) &&
                    (op.len() >= 6) &&
                    (al_truthy(&(string_eq_at(op, 0, "h.vec."))) || (op == "h.str.len")))) {
            xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks)
        } else {
            None
        };
        if d.is_none() {
            let vl = if (al_truthy(&(cse_ok)) && (vne.len() > 0)) {
                xa_air_h2l_vs_vload_slot(ins, subst)
            } else {
                None
            };
            let fwd = (if vl.is_none() { None } else { xa_air_h2l_vs_vne_get(head(vl), tail(vl), vne) });
            if (!fwd.is_none()) {
                let dsts = (if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) });
                xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, vec![xa_sb_put(head(head(dsts)), fwd, acc[0]), acc[1], acc[2], acc[3], acc[4], acc[5], acc[6]])
            } else {
                let lenof = acc[2];
                let ct = if (lenof.len() == 0) {
                    None
                } else {
                    xa_air_h2l_vs_cmp_truth(op, ins, valtbl, blocks, lenof, ml)
                };
                let is_hc = ((c0 == 104) && (op == "h.const"));
                let is_const_vec = if al_truthy(&(is_hc)) {
                    {
                        let dsts = (if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) });
                        let args = (if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) });
                        (
                            pairp(dsts) &&
                            (
                                tail(dsts).is_none() &&
                                (
                                    pairp(args) &&
                                    (
                                        al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) &&
                                        (xa_sb_get_val(xa_air_v_op_arg1(head(args)).to_string(), data_map) == "vec")
                                    )
                                )
                            )
                        )
                    }
                } else {
                    None
                };
                let nplain = if al_truthy(&(is_const_vec)) {
                    xa_sb_put(head(head((if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) }))), true, plain)
                } else {
                    plain
                };
                let nvne = if ((vne.len() > 0) && al_truthy(&(xa_air_h2l_vs_call_clobbers_p(ins)))) {
                    HashMap::new()
                } else {
                    vne
                };
                let dr = (if (nplain.len() == 0) { None } else { xa_air_h2l_vs_dyn_vec_root(ins, subst) });
                let pi = if ((!dr.is_none()) && al_truthy(&(xa_sb_has_p(dr, nplain)))) {
                    xa_sb_put(
                        head(head((if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) }))),
                        true,
                        acc[4]
                    )
                } else {
                    acc[4]
                };
                let nacc = if (ct.is_none() && al_eq(pi, acc[4])) {
                    acc
                } else {
                    vec![
                        acc[0],
                        acc[1],
                        acc[2],
                        if ct.is_none() {
                            acc[3]
                        } else {
                            xa_sb_put(head(head((if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) }))), ct, acc[3])
                        },
                        pi,
                        acc[5],
                        acc[6]
                    ]
                };
                if ((c0 == 104) && ((op == "h.fx.add") || (op == "h.add"))) {
                    let ml1 = xa_air_wproof_lin_add_off(
                        op,
                        ins,
                        subst,
                        valtbl,
                        blocks,
                        xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml)
                    );
                    xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml1, nplain, nvne, nacc)
                } else if (((c0 == 104) && ((op == "h.vec.ref") || (op == "h.str.byte"))) ||
                    ((c0 == 99) && (op == "call.rt"))) {
                    let vr = xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks);
                    let nacc2 = if ((!vr.is_none()) && al_truthy(&(xa_air_h2l_bce_inb_p(head(vr), tail(vr), ml)))) {
                        vec_set(
                            nacc,
                            1,
                            xa_sb_put(
                                head(head((if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) }))),
                                true,
                                nacc[1]
                            )
                        )
                    } else {
                        nacc
                    };
                    xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, nplain, nvne, nacc2)
                } else {
                    xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, nplain, nvne, nacc)
                }
            }
        } else {
            let tag = nth(0, d);
            let root = nth(1, d);
            let k = nth(2, d);
            let kt = xa_air_h2l_vs_tag_kt(tag);
            let dst = head(head(xa_air_inst_dsts(ins)));
            let key = xa_air_h2l_vs_key(tag, root, k);
            let fwd = if (al_truthy(&(cse_ok)) && ((tag == "R") || (tag == "A"))) {
                xa_air_h2l_vs_vne_get(root, k, vne)
            } else {
                None
            };
            let prev = (if (!fwd.is_none()) { fwd } else { (if ((!al_truthy(&(cse_ok))) ||
                (tag == "V") ||
                (tag == "A") ||
                (tag == "T") ||
                (tag == "G") ||
                ((tag == "R") && (!(al_truthy(&(xa_air_h2l_vs_reuse_p(tag, root, ml))))))) { None } else { (if (!((xa_sb_get_val(key, avail)).is_none())) { xa_sb_get_val(key, avail) } else { (if (tag == "Ngen") { xa_air_h2l_vs_gen_prev(root, xa_air_h2l_vs_kind_tags(), avail) } else { None }) }) }) });
            let lenof = (if kt.is_none() { acc[2] } else { xa_sb_put(dst, cons(root, kt), acc[2]) });
            let pi = if ((!(tag == "V")) && al_truthy(&(xa_sb_has_p(root, plain)))) {
                xa_sb_put(dst, true, acc[4])
            } else {
                acc[4]
            };
            if (tag == "V") {
                let vargs = xa_air_inst_args(ins);
                let ev = if (al_truthy(&(cse_ok)) && (k <= 12)) {
                    xa_air_h2l_vs_vn_args(vargs, subst, acc[0], None)
                } else {
                    None
                };
                let nvne = (if ev.is_none() { vne } else { xa_sb_put(root, ev, vne) });
                xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, xa_sb_put(
                    concat("P|", root),
                    1,
                    xa_air_h2l_vs_set_exact(root, "vec", k, xa_air_h2l_vs_raise(root, k, ml))
                ), xa_sb_put(root, true, plain), nvne, acc)
            } else if ((!prev.is_none()) &&
                (kt.is_none() || (xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml)).is_none())) {
                xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, vec![xa_sb_put(dst, prev, acc[0]), acc[1], lenof, acc[3], pi, acc[5], acc[6]])
            } else if (!kt.is_none()) {
                let ex = xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml);
                let lenk = (if ex.is_none() { acc[5] } else { xa_sb_put(dst, ex, acc[5]) });
                xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, (if al_truthy(&(cse_ok)) { xa_sb_put(key, dst, avail) } else { avail }), ml, plain, vne, vec![acc[0], acc[1], lenof, acc[3], pi, lenk, acc[6]])
            } else if (tag == "G") {
                let ex = xa_air_h2l_vs_exact_any_kind(root, ml);
                let nk = (if ex.is_none() { None } else { al_wrap((ex + k)) });
                let ok = ((!nk.is_none()) && (nk >= 0));
                let inb = (if al_truthy(&(ok)) { xa_sb_put(dst, true, acc[1]) } else { acc[1] });
                let negk = (if al_truthy(&(ok)) { xa_sb_put(dst, nk, acc[6]) } else { acc[6] });
                xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, vec![acc[0], inb, lenof, acc[3], pi, acc[5], negk])
            } else {
                let akey = concat("A|", root);
                let h0 = xa_air_h2l_bce_minlen(root, ml);
                let h1 = xa_sb_get_val(akey, ml);
                let have = (if h1.is_none() { h0 } else { (if h0.is_none() { h1 } else { (if (h1 > h0) { h1 } else { h0 }) }) });
                let inb = (if ((!have.is_none()) && (have > k)) { xa_sb_put(dst, true, acc[1]) } else { acc[1] });
                xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, if (al_truthy(&(cse_ok)) && al_truthy(&(xa_air_h2l_vs_reuse_p(tag, root, ml)))) {
                    xa_sb_put(key, dst, avail)
                } else {
                    avail
                }, xa_air_h2l_vs_raise((if (tag == "A") { akey } else { root }), al_wrap((k + 1)), ml), plain, vne, vec![acc[0], inb, lenof, acc[3], pi, acc[5], acc[6]])
            }
        }
    }
}

/// Member test on a list of SSA name strings.
pub fn xa_air_h2l_bce_mem_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xa_air_h2l_bce_mem_p(s, tail(xs))
    }
}

/// True when some name of `xs` is a member of `ys`.
pub fn xa_air_h2l_bce_any_mem_p(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_air_h2l_bce_mem_p(head(xs), ys))) {
        true
    } else {
        xa_air_h2l_bce_any_mem_p(tail(xs), ys)
    }
}

/// Union of two name lists: `xs` plus every name of `ys` it lacks.
pub fn xa_air_h2l_bce_union(xs: Val, ys: Val) -> Val {
    if ys.is_none() {
        xs
    } else if al_truthy(&(xa_air_h2l_bce_mem_p(head(ys), xs))) {
        xa_air_h2l_bce_union(xs, tail(ys))
    } else {
        xa_air_h2l_bce_union(cons(head(ys), xs), tail(ys))
    }
}

/// Equal-length class of `r`, which always contains `r` itself.
pub fn xa_air_h2l_bce_class(r: Val, ml: Val) -> Val {
    let q = xa_sb_get_val(concat("Q|", r), ml);
    if q.is_none() {
        vec![r]
    } else {
        q
    }
}

/// Publish class `cls` under the `Q|` key of every member in `ms`, so the relation stays symmetric.
pub fn xa_air_h2l_bce_put_class(ms: Val, cls: Val, ml: Val) -> Val {
    if ms.is_none() {
        ml
    } else {
        xa_air_h2l_bce_put_class(tail(ms), cls, xa_sb_put(concat("Q|", head(ms)), cls, ml))
    }
}

/// Record `len ra == len rb` by merging both classes; a class past 16 members is not grown (the fact is dropped).
pub fn xa_air_h2l_bce_eqlen(ra: Val, rb: Val, ml: Val) -> Val {
    if (ra.is_none() || rb.is_none() || (ra == rb)) {
        ml
    } else {
        let cls = xa_air_h2l_bce_union(xa_air_h2l_bce_class(ra, ml), xa_air_h2l_bce_class(rb, ml));
        if (xa_list_len(cls) > 16) {
            ml
        } else {
            xa_air_h2l_bce_put_class(cls, cls, ml)
        }
    }
}

/// Largest positive minimum length `ml` proves for a member of `ms`, else `best`.
pub fn xa_air_h2l_bce_minlen_loop(ms: Val, ml: Val, best: Val) -> Val {
    if ms.is_none() {
        best
    } else {
        let v = xa_sb_get_val(head(ms), ml);
        xa_air_h2l_bce_minlen_loop(tail(ms), ml, (if (numberp(v) && (v > best)) { v } else { best }))
    }
}

/// Proven minimum length of `r` through its equal-length class, or nil when none is positive.
pub fn xa_air_h2l_bce_minlen(r: Val, ml: Val) -> Val {
    let m = xa_air_h2l_bce_minlen_loop(xa_air_h2l_bce_class(r, ml), ml, 0);
    if (m > 0) {
        m
    } else {
        None
    }
}

/// Record `i < len r` and propagate through dominating H2L-local ` lin:` length relations.
pub fn xa_air_h2l_bce_add_ub(i: Val, r: Val, ml: Val) -> Val {
    let cur = xa_sb_get_val(concat("B|", i), ml);
    let ml1 = if al_truthy(&(xa_air_h2l_bce_mem_p(r, cur))) {
        ml
    } else {
        xa_sb_put(concat("B|", i), cons(r, cur), ml)
    };
    xa_air_lin_ub_closure(i, r, ml1)
}

/// Record `i < k`, keeping the tightest bound; bounds outside `1 .. 2^28` are not recorded.
pub fn xa_air_h2l_bce_add_kb(i: Val, k: Val, ml: Val) -> Val {
    let cur = xa_sb_get_val(concat("K|", i), ml);
    if ((k < 1) || (k > 268435454) || (numberp(cur) && (cur <= k))) {
        ml
    } else {
        xa_sb_put(concat("K|", i), k, ml)
    }
}

/// Record `i >= 0`.
pub fn xa_air_h2l_bce_add_ge0(i: Val, ml: Val) -> Val {
    if i.is_none() {
        ml
    } else {
        xa_sb_put(concat("Z|", i), true, ml)
    }
}

/// Fixnum value of an operand defined by a fixnum `h.const`, else nil (AIR-H comparisons take `val` operands only).
pub fn xa_air_h2l_bce_const(op: Val, valtbl: Val, blocks: Val) -> Val {
    let c = xa_air_h2l_const_fixnum(op, valtbl, blocks);
    if pairp(c) {
        tail(c)
    } else {
        None
    }
}

/// True when operand `op` is proven non-negative: a non-negative fixnum constant, or a value with a `Z|` fact.
pub fn xa_air_h2l_bce_ge0_p(op: Val, subst: Val, valtbl: Val, blocks: Val, ml: Val) -> Val {
    let k = xa_air_h2l_bce_const(op, valtbl, blocks);
    if (!k.is_none()) {
        (k >= 0)
    } else {
        let r = xa_air_h2l_vs_root(op, subst);
        ((!r.is_none()) && (!((xa_sb_get_val(concat("Z|", r), ml)).is_none())))
    }
}

/// True when value `r` is bounded above by a length or a constant.
pub fn xa_air_h2l_bce_bounded_p(r: Val, ml: Val) -> Val {
    (
        (!((xa_sb_get_val(concat("B|", r), ml)).is_none())) ||
        (!((xa_sb_get_val(concat("K|", r), ml)).is_none()))
    )
}

/// Interval `(lo . hi)` (inclusive lower and exclusive upper bound, nil when open) that `i REL k` having value
/// `truth` implies for `i`, or nil.
pub fn xa_air_h2l_bce_cint(rel: Val, truth: Val, k: Val) -> Val {
    if (al_truthy(&(truth)) && al_eq(rel, sym("lt"))) {
        cons(None, k)
    } else if (al_truthy(&(truth)) && al_eq(rel, sym("le"))) {
        cons(None, al_wrap((k + 1)))
    } else if (al_truthy(&(truth)) && al_eq(rel, sym("gt"))) {
        cons(al_wrap((k + 1)), None)
    } else if (al_truthy(&(truth)) && al_eq(rel, sym("ge"))) {
        cons(k, None)
    } else if (al_truthy(&(truth)) && al_eq(rel, sym("eq"))) {
        cons(k, al_wrap((k + 1)))
    } else if al_truthy(&(truth)) {
        None
    } else if al_eq(rel, sym("lt")) {
        cons(k, None)
    } else if al_eq(rel, sym("le")) {
        cons(al_wrap((k + 1)), None)
    } else if al_eq(rel, sym("gt")) {
        cons(None, al_wrap((k + 1)))
    } else if al_eq(rel, sym("ge")) {
        cons(None, k)
    } else {
        None
    }
}

/// Facts of `i REL k` for index root `i` and fixnum constant `k`: a lower bound of at least 0 gives `Z|i`, an upper
/// bound gives `K|i`.
pub fn xa_air_h2l_bce_idx_const(i: Val, rel: Val, truth: Val, k: Val, ml: Val) -> Val {
    let iv = xa_air_h2l_bce_cint(rel, truth, k);
    if (i.is_none() || iv.is_none()) {
        ml
    } else {
        let ml1 = (if ((!head(iv).is_none()) && (head(iv) >= 0)) { xa_air_h2l_bce_add_ge0(i, ml) } else { ml });
        if tail(iv).is_none() {
            ml1
        } else {
            xa_air_h2l_bce_add_kb(i, tail(iv), ml1)
        }
    }
}

/// Facts of `i REL len r`: only `i < len r` (a true `<` or a false `>=`) bounds an index.
pub fn xa_air_h2l_bce_idx_len(i: Val, rel: Val, truth: Val, r: Val, ml: Val) -> Val {
    if ((!i.is_none()) &&
        (!r.is_none()) &&
        ((al_truthy(&(truth)) && al_eq(rel, sym("lt"))) ||
            ((!al_truthy(&(truth))) && al_eq(rel, sym("ge"))))) {
        xa_air_h2l_bce_add_ub(i, r, ml)
    } else {
        ml
    }
}

/// Relational facts of branch condition `c-op` taking value `truth`: compound exact linear relations, equality of
/// two length reads, length read against index, and constant against index. `lenof` maps length reads to `(root . kind)`.
pub fn xa_air_h2l_bce_cond_fact(c_op: Val, truth: Val, subst: Val, valtbl: Val, blocks: Val, lenof: Val, ml: Val) -> Val {
    let ins = if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks)
    } else {
        None
    };
    if ins.is_none() {
        ml
    } else {
        let op = xa_air_inst_op(ins).to_string();
        let rel = xa_air_h2l_vs_rel(op);
        let args = xa_air_inst_args(ins);
        if (rel.is_none() || (!(xa_list_len(args) == 2))) {
            ml
        } else {
            xa_air_h2l_bce_cmp_fact(op, rel, truth, nth(0, args), nth(1, args), subst, valtbl, blocks, lenof, ml)
        }
    }
}

/// Dispatch of `xa-air-h2l-bce-cond-fact` on the shapes of the two comparison operands `a REL b`.
pub fn xa_air_h2l_bce_cmp_fact(op: Val, rel: Val, truth: Val, a: Val, b: Val, subst: Val, valtbl: Val, blocks: Val, lenof: Val, ml: Val) -> Val {
    let la = if al_eq(xa_air_v_op_tag(a), sym("var")) {
        xa_sb_get_val(xa_air_v_op_arg1(a), lenof)
    } else {
        None
    };
    let lb = if al_eq(xa_air_v_op_tag(b), sym("var")) {
        xa_sb_get_val(xa_air_v_op_arg1(b), lenof)
    } else {
        None
    };
    let ka = (if la.is_none() { xa_air_h2l_bce_const(a, valtbl, blocks) } else { None });
    let kb = (if lb.is_none() { xa_air_h2l_bce_const(b, valtbl, blocks) } else { None });
    let lp = xa_air_lin_cmp_pair(op, a, b, la, lb, ka, kb, subst, valtbl, blocks, lenof);
    let ml1 = (if lp.is_none() { ml } else { xa_air_lin_cmp_fact(op, rel, truth, head(lp), tail(lp), ml) });
    if ((!la.is_none()) && (!lb.is_none())) {
        if (al_truthy(&(truth)) && al_eq(rel, sym("eq"))) {
            xa_air_h2l_bce_eqlen(head(la), head(lb), ml1)
        } else {
            ml1
        }
    } else if (!la.is_none()) {
        if kb.is_none() {
            xa_air_h2l_bce_idx_len(xa_air_h2l_vs_root(b, subst), xa_air_h2l_vs_flip(rel), truth, head(la), ml1)
        } else {
            ml1
        }
    } else if (!lb.is_none()) {
        if ka.is_none() {
            xa_air_h2l_bce_idx_len(xa_air_h2l_vs_root(a, subst), rel, truth, head(lb), ml1)
        } else {
            ml1
        }
    } else if (ka.is_none() && (!kb.is_none())) {
        xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(a, subst), rel, truth, kb, ml1)
    } else if (kb.is_none() && (!ka.is_none())) {
        xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(b, subst), xa_air_h2l_vs_flip(rel), truth, ka, ml1)
    } else {
        ml1
    }
}

/// `Z|` fact for the result of `x + c` (`0 <= c <= 1024`, either operand order) when `x` is non-negative and bounded
/// above by a length or a constant, so the fixnum sum can neither wrap nor go negative.
pub fn xa_air_h2l_bce_add_fact(op: Val, ins: Val, subst: Val, valtbl: Val, blocks: Val, ml: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    if (!(((op == "h.fx.add") || (op == "h.add")) &&
        (xa_list_len(args) == 2) &&
        pairp(dsts) &&
        tail(dsts).is_none())) {
        ml
    } else {
        let kb = xa_air_h2l_bce_const(nth(1, args), valtbl, blocks);
        let k = (if kb.is_none() { xa_air_h2l_bce_const(nth(0, args), valtbl, blocks) } else { kb });
        let x = (if kb.is_none() { nth(1, args) } else { nth(0, args) });
        let xr = xa_air_h2l_vs_root(x, subst);
        if ((!k.is_none()) &&
            (k >= 0) &&
            (k <= 1024) &&
            (!xr.is_none()) &&
            al_truthy(&(xa_air_h2l_bce_ge0_p(x, subst, valtbl, blocks, ml))) &&
            al_truthy(&(xa_air_h2l_bce_bounded_p(xr, ml)))) {
            xa_air_h2l_bce_add_ge0(head(head(dsts)), ml)
        } else {
            ml
        }
    }
}

/// `(root . index-root)` of an element read with a variable `val` index: `h.vec.ref` or a typed `rt_b_*_vec_ref`
/// reader. Constant indices take the `R`/`T` descriptor path instead, so they yield nil here.
pub fn xa_air_h2l_bce_var_read(op: Val, ins: Val, subst: Val, valtbl: Val, blocks: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    if (!(pairp(dsts) && tail(dsts).is_none())) {
        None
    } else if (((op == "h.vec.ref") || (op == "h.str.byte")) && (xa_list_len(args) == 2)) {
        xa_air_h2l_bce_var_read_ops(nth(0, args), nth(1, args), subst, valtbl, blocks)
    } else if ((op == "call.rt") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        al_truthy(&(xa_air_h2l_vs_tref_rt_p(xa_air_v_op_arg1(head(args)).to_string())))) {
        xa_air_h2l_bce_var_read_ops(nth(1, args), nth(2, args), subst, valtbl, blocks)
    } else {
        None
    }
}

/// Roots of a read's vector and `val` index operands, nil for an immediate or constant index.
pub fn xa_air_h2l_bce_var_read_ops(v_op: Val, i_op: Val, subst: Val, valtbl: Val, blocks: Val) -> Val {
    let r = xa_air_h2l_vs_root(v_op, subst);
    let ir = xa_air_h2l_vs_root(i_op, subst);
    if (r.is_none() ||
        ir.is_none() ||
        (!(xa_air_v_op_type(i_op, valtbl) == "val")) ||
        (!((xa_air_h2l_bce_const(i_op, valtbl, blocks)).is_none()))) {
        None
    } else {
        cons(r, ir)
    }
}

/// True when index root `i` is proven within `[0, len r)`: non-negative, and below the length of a member of `r`'s
/// class (directly or via ` lin:` relations) or below a constant that the class's proven minimum length reaches.
pub fn xa_air_h2l_bce_inb_p(r: Val, i: Val, ml: Val) -> Val {
    if (!((xa_sb_get_val(concat("Z|", i), ml)).is_none())) {
        {
            let bi = xa_sb_get_val(concat("B|", i), ml);
            let cls = xa_air_h2l_bce_class(r, ml);
            al_or(
                xa_air_h2l_bce_any_mem_p(bi, cls),
                || al_or(
                    if pairp(bi) {
                        if (!((xa_sb_get_val(concat(" lin?|", r), ml)).is_none())) {
                            xa_air_lin_bfs(bi, None, cls, ml, HashMap::new(), 32)
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || {
                        let k = xa_sb_get_val(concat("K|", i), ml);
                        let m = xa_air_h2l_bce_minlen(r, ml);
                        (numberp(k) && (numberp(m) && (k <= m)))
                    }
                )
            )
        }
    } else {
        None
    }
}

/// Relational step of one non-descriptor instruction: record a non-negative sum and mark a variable-index read proven
/// in bounds in the `inb` slot of `acc`. Returns `(ml . acc)`.
pub fn xa_air_h2l_bce_inst(op: Val, ins: Val, subst: Val, valtbl: Val, blocks: Val, ml: Val, acc: Val) -> Val {
    let ml1 = xa_air_wproof_lin_add_off(
        op,
        ins,
        subst,
        valtbl,
        blocks,
        xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml)
    );
    let vr = xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks);
    if ((!vr.is_none()) && al_truthy(&(xa_air_h2l_bce_inb_p(head(vr), tail(vr), ml1)))) {
        cons(ml1, vec_set(acc, 1, xa_sb_put(head(head(xa_air_inst_dsts(ins))), true, acc[1])))
    } else {
        cons(ml1, acc)
    }
}

/// Loop-header induction for block `b`: proves `ge0` obligations `(pred param arg)` and exact-unchanged-SSA linear
/// relation obligations `('lin pred param src fwd arg)` checked by `xa-air-h2l-bce-obl-fail`; `deny` blocks retries.
pub fn xa_air_h2l_bce_induct(b: Val, blocks: Val, preds_m: Val, subst: Val, valtbl: Val, ends: Val, deny: Val, ml: Val, obl: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let ps = xa_air_blk_params(blk);
    let preds = xa_sb_get_val(b, preds_m);
    if (ps.is_none() || preds.is_none() || al_eq(deny, true)) {
        cons(ml, obl)
    } else {
        xa_air_h2l_bce_induct_params(ps, 0, xa_air_blk_name(blk), preds, blocks, subst, valtbl, ends, deny, ml, obl)
    }
}

/// Induction over block parameters `ps` (parameter index `j` onward) of the block named `bname`.
pub fn xa_air_h2l_bce_induct_params(ps: Val, j: Val, bname: Val, preds: Val, blocks: Val, subst: Val, valtbl: Val, ends: Val, deny: Val, ml: Val, obl: Val) -> Val {
    if ps.is_none() {
        cons(ml, obl)
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let vp = ((!pn.is_none()) && (xa_air_v_param_type(p).to_string() == "val"));
        let r = if ((!al_truthy(&(vp))) || al_truthy(&(xa_sb_has_p(pn, deny)))) {
            cons(None, None)
        } else {
            xa_air_h2l_bce_induct_edges(preds, j, pn, bname, blocks, subst, valtbl, ends, None)
        };
        let ml1 = (if al_truthy(&(head(r))) { xa_air_h2l_bce_add_ge0(pn, ml) } else { ml });
        let obl1 = (if al_truthy(&(head(r))) { xa_append_fast(tail(r), obl) } else { obl });
        let lr = if ((!al_truthy(&(vp))) || al_truthy(&(xa_sb_has_p(concat("L|", pn), deny)))) {
            cons(ml1, obl1)
        } else {
            xa_air_lin_induct_param(preds, j, pn, bname, blocks, subst, ends, ml1, obl1)
        };
        xa_air_h2l_bce_induct_params(tail(ps), al_wrap((j + 1)), bname, preds, blocks, subst, valtbl, ends, deny, head(lr), tail(lr))
    }
}

/// Check parameter `j` (`pn`) on every edge into `bname` from the blocks `preds`: `(ok . obligations)`.
pub fn xa_air_h2l_bce_induct_edges(preds: Val, j: Val, pn: Val, bname: Val, blocks: Val, subst: Val, valtbl: Val, ends: Val, acc: Val) -> Val {
    if preds.is_none() {
        cons(true, acc)
    } else {
        let pd = head(preds);
        let term = xa_air_blk_term(al_vec_ref(blocks, pd));
        let eds = if term.is_none() {
            None
        } else {
            xa_sb_get_val(bname, xa_air_h2l_rec_edge_args(xa_air_term_args(term), pd, HashMap::new()))
        };
        let r = if eds.is_none() {
            cons(None, None)
        } else {
            xa_air_h2l_bce_induct_args(eds, j, pn, xa_sb_get_val(pd, ends), subst, valtbl, blocks, acc)
        };
        if al_truthy(&(head(r))) {
            xa_air_h2l_bce_induct_edges(tail(preds), j, pn, bname, blocks, subst, valtbl, ends, tail(r))
        } else {
            cons(None, None)
        }
    }
}

/// Check argument `j` on each edge `(pred . args)` of `eds` from one predecessor whose end facts are `pend` (nil when
/// that block is not walked yet): `(ok . obligations)`.
pub fn xa_air_h2l_bce_induct_args(eds: Val, j: Val, pn: Val, pend: Val, subst: Val, valtbl: Val, blocks: Val, acc: Val) -> Val {
    if eds.is_none() {
        cons(true, acc)
    } else {
        let ed = head(eds);
        let args = tail(ed);
        let a = (if (j < xa_list_len(args)) { nth(j, args) } else { None });
        if a.is_none() {
            cons(None, None)
        } else if (!pend.is_none()) {
            if al_truthy(&(xa_air_h2l_bce_ge0_p(a, subst, valtbl, blocks, nth(1, pend)))) {
                xa_air_h2l_bce_induct_args(tail(eds), j, pn, pend, subst, valtbl, blocks, acc)
            } else {
                cons(None, None)
            }
        } else if al_truthy(&(xa_air_h2l_bce_back_arg_p(a, pn, subst, valtbl, blocks))) {
            xa_air_h2l_bce_induct_args(tail(eds), j, pn, pend, subst, valtbl, blocks, cons(vec![head(ed), pn, a], acc))
        } else {
            cons(None, None)
        }
    }
}

/// Back-edge argument shape worth assuming for parameter `pn`: the parameter itself, a non-negative constant, or a
/// value an `h.fx.add`/`h.add` defines (the obligation check still proves it).
pub fn xa_air_h2l_bce_back_arg_p(a: Val, pn: Val, subst: Val, valtbl: Val, blocks: Val) -> Val {
    let k = xa_air_h2l_bce_const(a, valtbl, blocks);
    let r = xa_air_h2l_vs_root(a, subst);
    if (!k.is_none()) {
        (k >= 0)
    } else if r.is_none() {
        None
    } else if (r == pn) {
        true
    } else {
        let ins = xa_air_h2l_vs_def_inst(r, valtbl, blocks);
        if (!ins.is_none()) {
            {
                let op = xa_air_inst_op(ins).to_string();
                ((op == "h.fx.add") || (op == "h.add"))
            }
        } else {
            None
        }
    }
}

/// Parameters (as a name set extending `acc`) whose back-edge obligations the finished walk does not discharge:
/// `ge0` obligations require non-negativity, `'lin` obligations require the exact unchanged dominating SSA value.
pub fn xa_air_h2l_bce_obl_fail(obl: Val, subst: Val, valtbl: Val, blocks: Val, ends: Val, acc: Val) -> Val {
    if obl.is_none() {
        acc
    } else {
        let o = head(obl);
        let is_lin = al_eq(head(o), sym("lin"));
        let pend = xa_sb_get_val(nth((if al_truthy(&(is_lin)) { 1 } else { 0 }), o), ends);
        let ok = if (!pend.is_none()) {
            if al_truthy(&(is_lin)) {
                (
                    ((nth(5, o) == nth(2, o)) || (nth(5, o) == nth(4, o))) &&
                    (!((xa_sb_get_val(concat(" lin?|", nth(3, o)), nth(1, pend))).is_none()))
                )
            } else {
                xa_air_h2l_bce_ge0_p(nth(2, o), subst, valtbl, blocks, nth(1, pend))
            }
        } else {
            None
        };
        xa_air_h2l_bce_obl_fail(tail(obl), subst, valtbl, blocks, ends, if al_truthy(&(ok)) {
            acc
        } else {
            xa_sb_put((if al_truthy(&(is_lin)) { concat("L|", nth(2, o)) } else { nth(1, o) }), true, acc)
        })
    }
}

/// True when `n` is an exact integer within the H2L linear arithmetic budget.
pub fn xa_air_lin_ok_p(n: Val) -> Val {
    (numberp(n) && ((!f64p(n)) && ((n >= -268435454) && (n <= 268435454))))
}

/// Add `sc * len(root)` into term alist `ts` (removing zero entries); returns `'bad` on overflow or > 16 terms.
pub fn xa_air_lin_add_term(root: Val, sc: Val, ts: Val, acc: Val) -> Val {
    if (sc == 0) {
        xa_rev_prepend(acc, ts)
    } else if ts.is_none() {
        if (xa_list_len(acc) >= 16) {
            sym("bad")
        } else {
            cons(cons(root, sc), reverse(acc))
        }
    } else if (head(head(ts)) == root) {
        let nc = (tail(head(ts)) + sc);
        if (!al_truthy(&(xa_air_lin_ok_p(nc)))) {
            sym("bad")
        } else if (nc == 0) {
            xa_rev_prepend(acc, tail(ts))
        } else {
            xa_rev_prepend(acc, cons(cons(root, nc), tail(ts)))
        }
    } else {
        xa_air_lin_add_term(root, sc, tail(ts), cons(head(ts), acc))
    }
}

/// Exact promoting binary arithmetic `(kind a0 a1)` of `ins` (`h.add`/`h.sub`/`h.mul` or `rt_b_add`/`sub`/`mul`), else nil.
// local
fn xa_air_lin_arith_op(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let n = xa_list_len(args);
    if ((n == 2) && ((op == "h.add") || (op == "h.sub") || (op == "h.mul"))) {
        vec![
            (if (op == "h.add") { sym("add") } else { (if (op == "h.sub") { sym("sub") } else { sym("mul") }) }),
            nth(0, args),
            nth(1, args)
        ]
    } else if ((n == 3) && (op == "call.rt") && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
        let cn = xa_air_v_op_arg1(head(args)).to_string();
        if (cn == "rt_b_add") {
            vec![sym("add"), nth(1, args), nth(2, args)]
        } else if (cn == "rt_b_sub") {
            vec![sym("sub"), nth(1, args), nth(2, args)]
        } else if (cn == "rt_b_mul") {
            vec![sym("mul"), nth(1, args), nth(2, args)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Tail-recursively resolve worklist `stk` of `(scale operand depth)` into `(c0 . terms)` over exact promoting arithmetic.
pub fn xa_air_lin_eval_stk(stk: Val, c0: Val, ts: Val, steps: Val, subst: Val, valtbl: Val, blocks: Val, lenof: Val) -> Val {
    if stk.is_none() {
        cons(c0, ts)
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let sc = nth(0, it);
        let op = nth(1, it);
        let dp = nth(2, it);
        if ((dp > 8) || (steps >= 32)) {
            None
        } else {
            let k = xa_air_h2l_bce_const(op, valtbl, blocks);
            if (!k.is_none()) {
                let nc = (c0 + (sc * k));
                if (al_truthy(&(xa_air_lin_ok_p(k))) && al_truthy(&(xa_air_lin_ok_p(nc)))) {
                    xa_air_lin_eval_stk(rem, nc, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                } else {
                    None
                }
            } else if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
                None
            } else {
                let vn = xa_air_v_op_arg1(op);
                let lo0 = xa_sb_get_val(vn, lenof);
                let rv = (if lo0.is_none() { xa_air_h2l_resolve_var(vn, subst, 0) } else { vn });
                let lo = (if lo0.is_none() { xa_sb_get_val(rv, lenof) } else { lo0 });
                if (!lo.is_none()) {
                    let nt = xa_air_lin_add_term(head(lo), sc, ts, None);
                    if al_eq(nt, sym("bad")) {
                        None
                    } else {
                        xa_air_lin_eval_stk(rem, c0, nt, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                    }
                } else {
                    let ins = xa_air_h2l_vs_def_inst(rv, valtbl, blocks);
                    let ao = (if ins.is_none() { None } else { xa_air_lin_arith_op(ins) });
                    let dp1 = al_wrap((dp + 1));
                    if ao.is_none() {
                        None
                    } else if al_eq(head(ao), sym("add")) {
                        xa_air_lin_eval_stk(cons(vec![sc, nth(1, ao), dp1], cons(vec![sc, nth(2, ao), dp1], rem)), c0, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                    } else if al_eq(head(ao), sym("sub")) {
                        let nsc = (0 - sc);
                        if al_truthy(&(xa_air_lin_ok_p(nsc))) {
                            xa_air_lin_eval_stk(cons(vec![sc, nth(1, ao), dp1], cons(vec![nsc, nth(2, ao), dp1], rem)), c0, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                        } else {
                            None
                        }
                    } else {
                        let k0 = xa_air_h2l_bce_const(nth(1, ao), valtbl, blocks);
                        let mc = (if k0.is_none() { xa_air_h2l_bce_const(nth(2, ao), valtbl, blocks) } else { k0 });
                        let arg = (if k0.is_none() { nth(1, ao) } else { nth(2, ao) });
                        let nsc = (if ((!mc.is_none()) && al_truthy(&(xa_air_lin_ok_p(mc)))) { (sc * mc) } else { None });
                        if ((!nsc.is_none()) && al_truthy(&(xa_air_lin_ok_p(nsc)))) {
                            xa_air_lin_eval_stk(cons(vec![nsc, arg, dp1], rem), c0, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }
}

/// Subtract every `(r . c)` of `bts` from `ts`; returns `'bad` on overflow or > 16 terms.
pub fn xa_air_lin_sub_ts(bts: Val, ts: Val) -> Val {
    if (bts.is_none() || al_eq(ts, sym("bad"))) {
        ts
    } else {
        let nc = (0 - tail(head(bts)));
        if al_truthy(&(xa_air_lin_ok_p(nc))) {
            xa_air_lin_sub_ts(tail(bts), xa_air_lin_add_term(head(head(bts)), nc, ts, None))
        } else {
            sym("bad")
        }
    }
}

/// Compute `ea - eb - cshift` as `(c0 . terms)`, or nil on missing operand or budget overflow.
pub fn xa_air_lin_sub(ea: Val, eb: Val, cshift: Val) -> Val {
    if (ea.is_none() || eb.is_none()) {
        None
    } else {
        let c0 = ((head(ea) - head(eb)) - cshift);
        let ts = if al_truthy(&(xa_air_lin_ok_p(c0))) {
            xa_air_lin_sub_ts(tail(eb), tail(ea))
        } else {
            sym("bad")
        };
        if al_eq(ts, sym("bad")) {
            None
        } else {
            cons(c0, ts)
        }
    }
}

/// Partition term alist `ts` into `(pos . neg)` with positive magnitudes on both sides.
// local
fn xa_air_lin_split(ts: Val, pos: Val, neg: Val) -> Val {
    if ts.is_none() {
        cons(pos, neg)
    } else if (tail(head(ts)) > 0) {
        xa_air_lin_split(tail(ts), cons(head(ts), pos), neg)
    } else {
        xa_air_lin_split(tail(ts), pos, cons(cons(head(head(ts)), (0 - tail(head(ts)))), neg))
    }
}

/// Record `len(p) >= len(q)` in H2L-local ` lin:` state (capped at 16 peers per key) and mark both roots.
// local
fn xa_air_lin_put_ge(p: Val, q: Val, ml: Val) -> Val {
    if (p.is_none() || q.is_none() || (p == q)) {
        ml
    } else {
        let k = concat(" lin:", q);
        let cur = xa_sb_get_val(k, ml);
        let ml1 = if (al_truthy(&(xa_air_h2l_bce_mem_p(p, cur))) || (xa_list_len(cur) >= 16)) {
            ml
        } else {
            xa_sb_put(k, cons(p, cur), ml)
        };
        xa_sb_put(concat(" lin?|", p), true, xa_sb_put(concat(" lin?|", q), true, ml1))
    }
}

/// Derive `len(p) >= len(q)` (and minimum length transfer) for each `(q . dq)` in `neg` with `dq >= cp` and `c >= 0`.
// local
fn xa_air_lin_rec_neg(p: Val, cp: Val, c: Val, neg: Val, ml: Val) -> Val {
    if neg.is_none() {
        ml
    } else {
        let it = head(neg);
        let q = head(it);
        let dq = tail(it);
        let ml1 = if ((dq >= cp) && (!(p == q))) {
            {
                let ml0 = xa_air_wproof_lin_put_off(p, q, (if (cp == 1) { c } else { 0 }), xa_air_lin_put_ge(p, q, ml));
                let mq = xa_air_h2l_bce_minlen(q, ml0);
                let mp = (if mq.is_none() { None } else { (mq + al_wrap(al_div(c, cp))) });
                if ((!mp.is_none()) && al_truthy(&(xa_air_lin_ok_p(mp)))) {
                    xa_air_h2l_vs_raise(p, mp, ml0)
                } else {
                    ml0
                }
            }
        } else {
            ml
        };
        xa_air_lin_rec_neg(p, cp, c, tail(neg), ml1)
    }
}

/// Record bounds from exact inequality `c0 + sum(ci * len(ri)) >= 0`: single positive term and non-negative offset only.
pub fn xa_air_lin_record_ge(diff: Val, ml: Val) -> Val {
    if diff.is_none() {
        ml
    } else {
        let c = (0 - head(diff));
        let sp = xa_air_lin_split(tail(diff), None, None);
        let pos = head(sp);
        if ((c < 0) || pos.is_none() || (!tail(pos).is_none())) {
            ml
        } else {
            let p = head(head(pos));
            let cp = tail(head(pos));
            let minp = (if (c > 0) { al_wrap(al_div((c + (cp - 1)), cp)) } else { 0 });
            let ml1 = if ((minp > 0) && al_truthy(&(xa_air_lin_ok_p(minp)))) {
                xa_air_h2l_vs_raise(p, minp, ml)
            } else {
                ml
            };
            xa_air_lin_rec_neg(p, cp, c, tail(sp), ml1)
        }
    }
}

/// Evaluated pair `(ea . eb)` when `a REL b` is a qualifying exact promoting linear length comparison, else nil.
// local
fn xa_air_lin_cmp_pair(op: Val, a: Val, b: Val, la: Val, lb: Val, ka: Val, kb: Val, subst: Val, valtbl: Val, blocks: Val, lenof: Val) -> Val {
    if (!((op == "h.num.eq") || (op == "h.ge") || (op == "h.gt") || (op == "h.le") || (op == "h.lt"))) {
        None
    } else if ((op == "h.num.eq") && (!la.is_none()) && (!lb.is_none())) {
        None
    } else if (((!la.is_none()) && (!kb.is_none())) ||
        ((!lb.is_none()) && (!ka.is_none())) ||
        ((!ka.is_none()) && (!kb.is_none()))) {
        None
    } else {
        let ea = xa_air_lin_eval_stk(vec![vec![1, a, 0]], 0, None, 0, subst, valtbl, blocks, lenof);
        let eb = if ea.is_none() {
            None
        } else {
            xa_air_lin_eval_stk(vec![vec![1, b, 0]], 0, None, 0, subst, valtbl, blocks, lenof)
        };
        if ((!eb.is_none()) && (pairp(tail(ea)) || pairp(tail(eb)))) {
            cons(ea, eb)
        } else {
            None
        }
    }
}

/// Record exact linear length relations on the taken edge of `op` (`ea REL eb` with truth value `truth`).
// local
fn xa_air_lin_cmp_fact(op: Val, rel: Val, truth: Val, ea: Val, eb: Val, ml: Val) -> Val {
    if (op == "h.num.eq") {
        if al_truthy(&(truth)) {
            xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, 0), xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, 0), ml))
        } else {
            ml
        }
    } else if ((al_truthy(&(truth)) && al_eq(rel, sym("ge"))) ||
        ((!al_truthy(&(truth))) && al_eq(rel, sym("lt")))) {
        xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, 0), ml)
    } else if ((al_truthy(&(truth)) && al_eq(rel, sym("gt"))) ||
        ((!al_truthy(&(truth))) && al_eq(rel, sym("le")))) {
        xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, 1), ml)
    } else if ((al_truthy(&(truth)) && al_eq(rel, sym("le"))) ||
        ((!al_truthy(&(truth))) && al_eq(rel, sym("gt")))) {
        xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, 0), ml)
    } else if ((al_truthy(&(truth)) && al_eq(rel, sym("lt"))) ||
        ((!al_truthy(&(truth))) && al_eq(rel, sym("ge")))) {
        xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, 1), ml)
    } else {
        ml
    }
}

/// Bounded BFS over `Q|` and ` lin:`: when `i` is non-nil records into `B|i` (returning `ml`), else tests `targets` hit.
// local
fn xa_air_lin_bfs(stk: Val, i: Val, targets: Val, ml: Val, seen: Val, steps: Val) -> Val {
    if (stk.is_none() || (steps <= 0)) {
        if i.is_none() {
            None
        } else {
            ml
        }
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_sb_has_p(x, seen))) {
            xa_air_lin_bfs(rem, i, targets, ml, seen, steps)
        } else if (i.is_none() && al_truthy(&(xa_air_h2l_bce_mem_p(x, targets)))) {
            true
        } else {
            let cur = (if i.is_none() { None } else { xa_sb_get_val(concat("B|", i), ml) });
            let ml1 = if (i.is_none() || al_truthy(&(xa_air_h2l_bce_mem_p(x, cur))) || (xa_list_len(cur) >= 32)) {
                ml
            } else {
                xa_sb_put(concat("B|", i), cons(x, cur), ml)
            };
            let s1 = xa_append_fast(
                xa_air_h2l_bce_class(x, ml1),
                xa_append_fast(xa_sb_get_val(concat(" lin:", x), ml1), rem)
            );
            xa_air_lin_bfs(s1, i, targets, ml1, xa_sb_put(x, true, seen), al_wrap((steps - 1)))
        }
    }
}

/// Propagate `i < len(r)` to every `p` with `len(p) >= len(r) + C` (`C >= 0`) via H2L-local ` lin:` relations.
// local
fn xa_air_lin_ub_closure(i: Val, r: Val, ml: Val) -> Val {
    if ((xa_sb_get_val(concat(" lin?|", r), ml)).is_none() &&
        (xa_sb_get_val(concat("Q|", r), ml)).is_none()) {
        ml
    } else {
        xa_air_lin_bfs(xa_air_h2l_bce_class(r, ml), i, None, ml, HashMap::new(), 32)
    }
}

/// Scan edges `eds` from one predecessor for parameter `j` (`pn`) linear invariance: returns `(ok fwd bargs)`.
// local
fn xa_air_lin_induct_args(eds: Val, j: Val, pn: Val, pend: Val, subst: Val, ml: Val, fwd: Val, bargs: Val) -> Val {
    if eds.is_none() {
        vec![true, fwd, bargs]
    } else {
        let ed = head(eds);
        let args = tail(ed);
        let a = (if (j < xa_list_len(args)) { nth(j, args) } else { None });
        if (a.is_none() || (!(al_eq(xa_air_v_op_tag(a), sym("var"))))) {
            vec![None, None, None]
        } else {
            let anm = xa_air_v_op_arg1(a);
            if (!pend.is_none()) {
                let sk = xa_air_h2l_resolve_var(anm, subst, 0);
                if ((!(anm == pn)) &&
                    (!((xa_sb_get_val(concat(" lin?|", sk), ml)).is_none())) &&
                    (fwd.is_none() || (fwd == anm))) {
                    xa_air_lin_induct_args(tail(eds), j, pn, pend, subst, ml, anm, bargs)
                } else {
                    vec![None, None, None]
                }
            } else {
                xa_air_lin_induct_args(tail(eds), j, pn, pend, subst, ml, fwd, cons(cons(head(ed), anm), bargs))
            }
        }
    }
}

/// Collect forward dominating SSA value `fwd` and unwalked back-edge args across all predecessors `preds`.
// local
fn xa_air_lin_induct_edges(preds: Val, j: Val, pn: Val, bname: Val, blocks: Val, subst: Val, ends: Val, ml: Val, fwd: Val, bargs: Val) -> Val {
    if preds.is_none() {
        vec![true, fwd, bargs]
    } else {
        let pd = head(preds);
        let term = xa_air_blk_term(al_vec_ref(blocks, pd));
        let eds = if term.is_none() {
            None
        } else {
            xa_sb_get_val(bname, xa_air_h2l_rec_edge_args(xa_air_term_args(term), pd, HashMap::new()))
        };
        let r = if eds.is_none() {
            vec![None, None, None]
        } else {
            xa_air_lin_induct_args(eds, j, pn, xa_sb_get_val(pd, ends), subst, ml, fwd, bargs)
        };
        if al_truthy(&(head(r))) {
            xa_air_lin_induct_edges(tail(preds), j, pn, bname, blocks, subst, ends, ml, nth(1, r), nth(2, r))
        } else {
            vec![None, None, None]
        }
    }
}

/// Verify every back-edge arg is the exact raw SSA name `pn` or `fwd` (no alias equivalence); returns `(ok . obls)`.
// local
fn xa_air_lin_induct_backs(bargs: Val, pn: Val, fwd: Val, src: Val, acc: Val) -> Val {
    if bargs.is_none() {
        cons(true, acc)
    } else if ((tail(head(bargs)) == pn) || (tail(head(bargs)) == fwd)) {
        xa_air_lin_induct_backs(tail(bargs), pn, fwd, src, cons(vec![sym("lin"), head(head(bargs)), pn, src, fwd, tail(head(bargs))], acc))
    } else {
        cons(None, None)
    }
}

/// Carry H2L-local linear relations onto block parameter `pn` only when every back edge passes the exact unchanged SSA value.
// local
fn xa_air_lin_induct_param(preds: Val, j: Val, pn: Val, bname: Val, blocks: Val, subst: Val, ends: Val, ml: Val, obl: Val) -> Val {
    let r = xa_air_lin_induct_edges(preds, j, pn, bname, blocks, subst, ends, ml, None, None);
    let fwd = nth(1, r);
    if (head(r).is_none() || fwd.is_none()) {
        cons(ml, obl)
    } else {
        let src = xa_air_h2l_resolve_var(fwd, subst, 0);
        let br = xa_air_lin_induct_backs(nth(2, r), pn, fwd, src, None);
        if head(br).is_none() {
            cons(ml, obl)
        } else {
            cons(xa_air_lin_put_ge(src, pn, xa_air_lin_put_ge(pn, src, ml)), xa_append_fast(tail(br), obl))
        }
    }
}

/// Seed the relational facts that block parameters `ps` import from the `-O2` inter-procedural analysis
/// (`xa-o2-bce-*`, attached by `xa-air-l-bce-apply`): `(range LO HI)` with `LO >= 0` gives `Z|p`, `(len-is K)` the exact
/// length `K` (any kind, as a polymorphic `len` would return it), and parameters sharing one `(len-class ID)` merge into
/// one equal-length class; a certified `(cert FACT)` (xa-air-wproof-gate) seeds its relation. `cls` accumulates `(ID . first-param)`.
pub fn xa_air_h2l_bce_param_facts(ps: Val, cls: Val, ml: Val) -> Val {
    if ps.is_none() {
        ml
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let r = if stringp(pn) {
            xa_air_h2l_bce_param_fact_list(xa_air_v_param_facts(p), pn, cls, ml)
        } else {
            cons(cls, ml)
        };
        xa_air_h2l_bce_param_facts(tail(ps), head(r), tail(r))
    }
}

/// Facts of one parameter `pn` (see `xa-air-h2l-bce-param-facts`). Returns `(cls . ml)`.
pub fn xa_air_h2l_bce_param_fact_list(fs: Val, pn: Val, cls: Val, ml: Val) -> Val {
    if fs.is_none() {
        cons(cls, ml)
    } else {
        let f = head(fs);
        let hd = (if pairp(f) { head(f).to_string() } else { "" });
        let n = (if pairp(f) { xa_list_len(f) } else { 0 });
        if ((hd == "range") && (n == 3) && numberp(nth(1, f)) && (nth(1, f) >= 0)) {
            xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_h2l_bce_add_ge0(pn, ml))
        } else if ((hd == "len-is") && (n == 2) && numberp(nth(1, f)) && (nth(1, f) >= 0)) {
            xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_h2l_vs_set_exact(pn, "gen", nth(1, f), xa_air_h2l_vs_raise(pn, nth(1, f), ml)))
        } else if ((hd == "cert") && (n == 2)) {
            xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_wproof_seed_cert(pn, nth(1, f), ml))
        } else if ((hd == "len-class") && (n == 2)) {
            let id = (nth(1, f)).to_string();
            let hit = xa_sb_get_val(id, cls);
            if hit.is_none() {
                xa_air_h2l_bce_param_fact_list(tail(fs), pn, xa_sb_put(id, pn, cls), ml)
            } else {
                xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_h2l_bce_eqlen(hit, pn, ml))
            }
        } else {
            xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, ml)
        }
    }
}

/// Exact length a length read verifying kind tag `kt` of `root` may fold to: any family's exact fact for a polymorphic
/// `len`; for a typed family, a fact under that family, or any family's fact when the read's operand is already proven
/// to be of that family (by an `h.refine` kind fact or a parameter kind fact), so folding drops no check that could
/// fail. Nil when nothing applies.
pub fn xa_air_h2l_bce_len_exact(kt: Val, root: Val, ins: Val, valtbl: Val, blocks: Val, ml: Val) -> Val {
    if (kt == "gen") {
        xa_air_h2l_vs_exact_any_kind(root, ml)
    } else if (!((xa_air_h2l_vs_exact_get(root, kt, ml)).is_none())) {
        xa_air_h2l_vs_exact_get(root, kt, ml)
    } else if al_truthy(&(xa_air_h2l_bce_kind_proven_p(xa_air_h2l_bce_kt_kind(kt), ins, valtbl, blocks))) {
        xa_air_h2l_vs_exact_any_kind(root, ml)
    } else {
        None
    }
}

/// Packed vector kind a typed length tag verifies, else nil (the plain-vector tag spans several subtags).
pub fn xa_air_h2l_bce_kt_kind(kt: Val) -> Val {
    if (kt == "f64v") {
        "f64-vec"
    } else if (kt == "i64v") {
        "i64-vec"
    } else if (kt == "f32v") {
        "f32-vec"
    } else if (kt == "i32v") {
        "i32-vec"
    } else if (kt == "u8v") {
        "u8-vec"
    } else {
        None
    }
}

/// True when the operand of length routine call `ins` carries kind `k`: a parameter or value fact, or an `h.refine` of
/// that kind defining it.
pub fn xa_air_h2l_bce_kind_proven_p(k: Val, ins: Val, valtbl: Val, blocks: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let op = (if (stringp(k) && (xa_list_len(args) == 2)) { nth(1, args) } else { None });
    let vn = if ((!op.is_none()) && al_eq(xa_air_v_op_tag(op), sym("var"))) {
        xa_air_v_op_arg1(op)
    } else {
        None
    };
    let kf = vec!["kind", k];
    if vn.is_none() {
        None
    } else if al_truthy(&(xa_air_h2l_bce_mem_fact_p(kf, xa_air_v_val_facts(vn, valtbl)))) {
        true
    } else {
        let d = xa_air_h2l_vs_def_inst(vn, valtbl, blocks);
        if (!d.is_none()) {
            if (xa_air_inst_op(d).to_string() == "h.refine") {
                {
                    let ra = xa_air_inst_args(d);
                    (
                        (xa_list_len(ra) == 2) &&
                        (al_eq(xa_air_v_op_tag(nth(1, ra)), sym("imm-fact")) && (xa_air_v_op_arg1(nth(1, ra)) == kf))
                    )
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Member test of a fact in a fact list (`equal`).
pub fn xa_air_h2l_bce_mem_fact_p(f: Val, fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (head(fs) == f) {
        true
    } else {
        xa_air_h2l_bce_mem_fact_p(f, tail(fs))
    }
}

/// Add every key of `bad` to the name set `deny`.
pub fn xa_air_h2l_bce_deny_add(ks: Val, deny: Val) -> Val {
    if ks.is_none() {
        deny
    } else {
        xa_air_h2l_bce_deny_add(tail(ks), xa_sb_put(head(ks), true, deny))
    }
}

/// True when block `x`, which `d` (the immediate dominator of `b`) dominates, is dominated by `b`: `b` then lies on the
/// `idom` chain from `x` below `d`, so the walk stops at `d` instead of climbing to the entry (bounded by `n` steps).
pub fn xa_air_h2l_vs_dom_below_p(x: Val, b: Val, d: Val, idom: Val, n: Val) -> Val {
    if (x == b) {
        true
    } else if ((x == d) || (n <= 0)) {
        None
    } else {
        let i = xa_sb_get_val(x, idom);
        if i.is_none() {
            None
        } else {
            xa_air_h2l_vs_dom_below_p(i, b, d, idom, al_wrap((n - 1)))
        }
    }
}

/// True when the predecessor list `ps` of block `b` is one edge from its immediate dominator `d` plus back edges from
/// blocks `b` dominates. Every path into `b` then crosses that edge first, and back edges change no value defined
/// before `b`, so the edge's facts (about such values) hold throughout `b`, as for a single-predecessor block. `d`
/// dominates every predecessor, so each dominance walk ends at `d` (`xa-air-h2l-vs-dom-below-p`), never at the entry.
pub fn xa_air_h2l_vs_fwd_edge_p(ps: Val, d: Val, b: Val, idom: Val, seen_d: Val) -> Val {
    if ps.is_none() {
        seen_d
    } else if (head(ps) == d) {
        if al_truthy(&(seen_d)) {
            None
        } else {
            xa_air_h2l_vs_fwd_edge_p(tail(ps), d, b, idom, true)
        }
    } else if al_truthy(&(xa_air_h2l_vs_dom_below_p(head(ps), b, d, idom, 100000))) {
        xa_air_h2l_vs_fwd_edge_p(tail(ps), d, b, idom, seen_d)
    } else {
        None
    }
}

/// Seed `(ml . plain)` at block 0 from certified `wproof-body` twin `shape` facts (`tag5` + `sub:104`, and `w:3:i:K` count),
/// so folding plain-struct guards never causes H2L to re-emit subtag or bounds traps in the guard-free twin.
// local
fn xa_air_h2l_vs_twin_seed(efs: Val, ps: Val, ml: Val, plain: Val) -> Val {
    if efs.is_none() {
        cons(ml, plain)
    } else {
        let ef = head(efs);
        let idx = (if pairp(ef) { head(ef) } else { -1 });
        let cn = (if pairp(ef) { tail(ef) } else { None });
        let p = (if (numberp(idx) && (idx >= 0) && (idx < xa_list_len(ps))) { nth(idx, ps) } else { None });
        let pn = (if p.is_none() { None } else { xa_air_v_param_name(p) });
        let as_ = (if (stringp(pn) && al_truthy(&(xa_air_wproof_shape_p(cn)))) { tail(tail(cn)) } else { None });
        let is_p104 = if pairp(as_) {
            if al_truthy(&(xa_air_wproof_atom_mem_p("tag5", as_))) {
                xa_air_wproof_atom_mem_p("sub:104", as_)
            } else {
                None
            }
        } else {
            None
        };
        let k = (if al_truthy(&(is_p104)) { xa_air_wproof_vec_count(as_) } else { None });
        xa_air_h2l_vs_twin_seed(tail(efs), ps, if k.is_none() {
            ml
        } else {
            xa_air_h2l_vs_set_exact(pn, "vec", k, xa_air_h2l_vs_raise(pn, k, ml))
        }, (if al_truthy(&(is_p104)) { xa_sb_put(pn, true, plain) } else { plain }))
    }
}

/// Walk the reachable blocks in reverse postorder, starting each from the facts at the end of its immediate dominator
/// plus its single-predecessor edge facts and its loop-header induction facts (entry seeds any certified twin shape).
/// Returns `(acc obligations ends)`.
pub fn xa_air_h2l_vs_walk(rpo: Val, blocks: Val, idom: Val, preds_m: Val, subst: Val, valtbl: Val, data_map: Val, cse_ok: Val, ends: Val, acc: Val, deny: Val, obl: Val, tw_seed: Val) -> Val {
    if rpo.is_none() {
        vec![acc, obl, ends]
    } else {
        let b = head(rpo);
        let d = (if (b == 0) { None } else { xa_sb_get_val(b, idom) });
        let base = (if d.is_none() { None } else { xa_sb_get_val(d, ends) });
        let avail0 = (if base.is_none() { HashMap::new() } else { nth(0, base) });
        let ml0 = (if (!base.is_none()) { nth(1, base) } else { (if ((b == 0) && (!tw_seed.is_none())) { head(tw_seed) } else { HashMap::new() }) });
        let plain0 = (if (!base.is_none()) { nth(2, base) } else { (if ((b == 0) && (!tw_seed.is_none())) { tail(tw_seed) } else { HashMap::new() }) });
        let ps = (if base.is_none() { None } else { xa_sb_get_val(b, preds_m) });
        let single_p = (if pairp(ps) { xa_air_h2l_vs_fwd_edge_p(ps, d, b, idom, None) } else { None });
        let ml1 = if al_truthy(&(single_p)) {
            xa_air_h2l_vs_edge_fact(d, b, blocks, subst, valtbl, acc[2], ml0)
        } else {
            ml0
        };
        let mlp = xa_air_h2l_bce_param_facts(xa_air_blk_params(al_vec_ref(blocks, b)), None, ml1);
        let ir = if (b == 0) {
            cons(mlp, obl)
        } else {
            xa_air_h2l_bce_induct(b, blocks, preds_m, subst, valtbl, ends, deny, mlp, obl)
        };
        let plain1 = if al_truthy(&(single_p)) {
            xa_air_h2l_vs_edge_plain(d, b, blocks, subst, valtbl, plain0)
        } else {
            plain0
        };
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_h2l_vs_insts(insts, 0, insts.len(), subst, valtbl, blocks, data_map, cse_ok, avail0, head(ir), plain1, HashMap::new(), acc);
        xa_air_h2l_vs_walk(tail(rpo), blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, xa_sb_put(b, head(r), ends), tail(r), deny, tail(ir), tw_seed)
    }
}

/// Walk until every loop-header induction assumption is discharged: a round whose obligations fail reruns with the
/// failing parameters denied, and after 8 rounds induction is switched off altogether. Returns the walk's `acc`.
pub fn xa_air_h2l_vs_fix_walk(rpo: Val, blocks: Val, idom: Val, preds_m: Val, subst: Val, valtbl: Val, data_map: Val, cse_ok: Val, deny: Val, round: Val, tw_seed: Val) -> Val {
    let w = xa_air_h2l_vs_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, HashMap::new(), vec![
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    ], deny, None, tw_seed);
    let bad = if (nth(1, w)).is_none() {
        HashMap::new()
    } else {
        xa_air_h2l_bce_obl_fail(nth(1, w), subst, valtbl, blocks, nth(2, w), HashMap::new())
    };
    if (bad.len() == 0) {
        head(w)
    } else if (round >= 8) {
        xa_air_h2l_vs_fix_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, true, round, tw_seed)
    } else {
        xa_air_h2l_vs_fix_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, xa_air_h2l_bce_deny_add(map_keys(bad), deny), al_wrap((round + 1)), tw_seed)
    }
}

/// Vector shape facts of a region-free AIR-H function: `(cse . vs)` where `cse` maps each skipped read's result to the
/// reused one (merged into the substitution map) and `vs` is the 9-slot H->L state vector
/// `(vec skip inb hdr-cur hdr-ends idom cmpk edge-hdrs fuse plain-insts)`; nil when the function has no vector reads.
pub fn xa_air_h2l_vs_analyze(fn_: Val, subst: Val, valtbl: Val, data_map: Val, cls: Val) -> Val {
    if al_eq(cls, sym("none")) {
        None
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let cr = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn_));
        let preds_m = nth(0, cr);
        let idom = nth(2, cr);
        let tw_efs = xa_air_wproof_twin_facts(fn_);
        let tw_seed = if tw_efs.is_none() {
            None
        } else {
            xa_air_h2l_vs_twin_seed(tw_efs, xa_air_fn_params(fn_), HashMap::new(), HashMap::new())
        };
        let vsubst = if tw_seed.is_none() {
            subst
        } else {
            xa_air_wproof_param_alias(
                blocks,
                1,
                blocks.len(),
                xa_air_wproof_l_edges(blocks, 0, blocks.len(), HashMap::new()),
                subst
            )
        };
        let acc = xa_air_h2l_vs_fix_walk(nth(1, cr), blocks, idom, preds_m, vsubst, valtbl, data_map, al_eq(cls, sym("ok")), HashMap::new(), 0, tw_seed);
        let cse = acc[0];
        cons(
            cse,
            vec![
                cse,
                acc[1],
                HashMap::new(),
                HashMap::new(),
                idom,
                acc[3],
                HashMap::new(),
                HashMap::new(),
                acc[4],
                acc[5],
                acc[6]
            ]
        )
    }
}

/// True when vector read `dst` operates on a value proven to be a plain subtag-104 boxed vector.
pub fn xa_air_h2l_vs_plain_p(dst: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if (!vs.is_none()) {
        (if (!dst.is_none()) { xa_sb_has_p(dst, vs[8]) } else { None })
    } else {
        None
    }
}

/// Published header subtag of vector root `v-op` visible in the current block, or nil.
pub fn xa_air_h2l_vs_hdr_get(v_op: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if (vs.is_none() || (!(al_eq(xa_air_v_op_tag(v_op), sym("var"))))) {
        None
    } else {
        xa_sb_get_val(xa_air_v_op_arg1(v_op), vs[2])
    }
}

/// Header subtag of known vector `v-op`: the published subtag, else a fresh header load and mask whose subtag is
/// published for the reads this one dominates (only the masked subtag, so the full header word never stays live
/// across later safepoints). Returns `(sub . st)`.
pub fn xa_air_h2l_vs_hdr(v_op: Val, st: Val) -> Val {
    let hit = xa_air_h2l_vs_hdr_get(v_op, st);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let hdrr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), -5]],
            st
        );
        let subr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 248]],
            tail(hdrr)
        );
        let vs = xa_air_h2l_st_vs(tail(subr));
        cons(
            head(subr),
            if (vs.is_none() || (!(al_eq(xa_air_v_op_tag(v_op), sym("var"))))) {
                tail(subr)
            } else {
                xa_air_h2l_st_set_vs(
                    tail(subr),
                    xa_air_h2l_vs_with(vs, 2, xa_sb_put(xa_air_v_op_arg1(v_op), head(subr), vs[2]))
                )
            }
        )
    }
}

/// Exact constant length a dominating fact proved for the vector whose length read produced `dst`, else nil:
/// the length folds to that constant instead of reloading the header count.
pub fn xa_air_h2l_vs_len_known(dst: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if (vs.is_none() || dst.is_none()) {
        None
    } else {
        xa_sb_get_val(dst, vs[9])
    }
}

/// Non-negative index a negative constant index normalized to (`E + k` for a value of proven exact length
/// `E`), else nil: the read lowers as that constant index, with no runtime index resolution.
pub fn xa_air_h2l_vs_negk(dst: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if (vs.is_none() || dst.is_none()) {
        None
    } else {
        xa_sb_get_val(dst, vs[10])
    }
}

/// True when element read `dst` was proven in bounds of the plain-vector length.
pub fn xa_air_h2l_vs_inb_p(dst: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if (!vs.is_none()) {
        (if (!dst.is_none()) { xa_sb_has_p(dst, vs[1]) } else { None })
    } else {
        None
    }
}

/// Start lowering block `b`: the published headers are those at the end of its immediate dominator when that block
/// was already lowered (blocks lower in index order), else none; plus the subtag a fused vector test published for its
/// true edge into `b` (`xa-air-h2l-emit-is-br`).
pub fn xa_air_h2l_vs_enter(b: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if vs.is_none() {
        st
    } else {
        let d = (if (b == 0) { None } else { xa_sb_get_val(b, vs[4]) });
        let cur0 = (if d.is_none() { None } else { xa_sb_get_val(d, vs[3]) });
        let cur1 = (if cur0.is_none() { HashMap::new() } else { cur0 });
        let eh = xa_sb_get_val(b, vs[6]);
        xa_air_h2l_st_set_vs(
            st,
            xa_air_h2l_vs_with(vs, 2, (if eh.is_none() { cur1 } else { xa_sb_put(head(eh), tail(eh), cur1) }))
        )
    }
}

/// Blocks whose `br` terminator only tests the vector-family `h.is` the block computes last: block index ->
/// `(cvar x-op subtags t-name f-name t-idx src)`. The test result has no other use, neither target takes arguments, and the
/// true target has no other predecessor (nor an instruction operand naming it), so the subtag the fused test loads
/// dominates that target (`xa-air-h2l-emit-is-br`).
pub fn xa_air_h2l_fuse_blocks(blocks: Val, nb: Val, blkidx: Val, emap: Val, irefs: Val) -> Val {
    let cands = xa_air_h2l_fuse_cands(blocks, 0, nb, blkidx, emap, irefs, HashMap::new());
    if (cands.len() == 0) {
        cands
    } else {
        let ks = map_keys(cands);
        let uses = xa_air_h2l_fuse_uses(blocks, 0, nb, xa_air_h2l_fuse_cvars(ks, cands, HashMap::new()), HashMap::new());
        xa_air_h2l_fuse_keep(ks, cands, uses, HashMap::new())
    }
}

/// Collect `xa-air-h2l-fuse-cand` entries of blocks `b..nb-1` into `acc`.
pub fn xa_air_h2l_fuse_cands(blocks: Val, b: Val, nb: Val, blkidx: Val, emap: Val, irefs: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let c = xa_air_h2l_fuse_cand(al_vec_ref(blocks, b), blkidx, emap, irefs);
        xa_air_h2l_fuse_cands(blocks, al_wrap((b + 1)), nb, blkidx, emap, irefs, (if c.is_none() { acc } else { xa_sb_put(b, c, acc) }))
    }
}

/// Fusion entry of one block (see `xa-air-h2l-fuse-blocks`; the single-use check comes later), else nil.
pub fn xa_air_h2l_fuse_cand(blk: Val, blkidx: Val, emap: Val, irefs: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let insts = xa_air_blk_insts(blk);
    let n = insts.len();
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (term.is_none() ||
        (n == 0) ||
        (!(xa_air_term_op(term).to_string() == "br")) ||
        (!(xa_list_len(targs) == 3))) {
        None
    } else {
        let cop = nth(0, targs);
        let tref = nth(1, targs);
        let fref = nth(2, targs);
        let ins = al_vec_ref(insts, al_wrap((n - 1)));
        let dsts = xa_air_inst_dsts(ins);
        let iargs = xa_air_inst_args(ins);
        let kd = if ((xa_list_len(iargs) == 2) && al_eq(xa_air_v_op_tag(nth(0, iargs)), sym("imm-kind"))) {
            (xa_air_v_op_arg1(nth(0, iargs))).to_string()
        } else {
            None
        };
        if (al_eq(xa_air_v_op_tag(cop), sym("var")) &&
            al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(fref), sym("blk-ref")) &&
            (nth(2, tref)).is_none() &&
            (nth(2, fref)).is_none() &&
            (!(nth(1, tref) == nth(1, fref))) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (head(head(dsts)) == xa_air_v_op_arg1(cop)) &&
            (xa_air_inst_op(ins).to_string() == "h.is") &&
            (!kd.is_none()) &&
            al_truthy(&(xa_air_h2l_mp_vec_fam_p(kd))) &&
            al_eq(xa_air_v_op_tag(nth(1, iargs)), sym("var")) &&
            al_truthy(&({
                let edges = emap.get(nth(1, tref));
                (pairp(edges) && tail(edges).is_none())
            })) &&
            (xa_sb_get_val(nth(1, tref), irefs)).is_none() &&
            al_truthy(&(xa_sb_has_p(nth(1, tref), blkidx)))) {
            vec![
                xa_air_v_op_arg1(cop),
                nth(1, iargs),
                tail(xa_air_h2l_kind_spec(kd)),
                nth(1, tref),
                nth(1, fref),
                xa_sb_get_val(nth(1, tref), blkidx),
                xa_air_inst_src(ins)
            ]
        } else {
            None
        }
    }
}

/// Set of the candidates' test result names.
pub fn xa_air_h2l_fuse_cvars(ks: Val, cands: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_h2l_fuse_cvars(tail(ks), cands, xa_sb_put(head(xa_sb_get_val(head(ks), cands)), true, acc))
    }
}

/// Count the operand uses of the names in `cset` across every instruction and terminator of blocks `b..nb-1`.
pub fn xa_air_h2l_fuse_uses(blocks: Val, b: Val, nb: Val, cset: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let a1 = xa_air_h2l_fuse_uses_insts(insts, 0, insts.len(), cset, acc);
        xa_air_h2l_fuse_uses(blocks, al_wrap((b + 1)), nb, cset, (if term.is_none() { a1 } else { xa_air_h2l_fuse_count_ops(xa_air_term_args(term), cset, a1) }))
    }
}

/// Count candidate uses in the operands of instructions `i..n-1`.
pub fn xa_air_h2l_fuse_uses_insts(insts: Val, i: Val, n: Val, cset: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_h2l_fuse_uses_insts(insts, al_wrap((i + 1)), n, cset, xa_air_h2l_fuse_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), cset, acc))
    }
}

/// Count candidate `var` operands, including those inside `blk-ref` argument lists and `sw-arm` groups.
pub fn xa_air_h2l_fuse_count_ops(ops: Val, cset: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        if (!pairp(o)) {
            xa_air_h2l_fuse_count_ops(tail(ops), cset, acc)
        } else if al_eq(head(o), sym("var")) {
            let nm = nth(1, o);
            xa_air_h2l_fuse_count_ops(tail(ops), cset, if al_truthy(&(xa_sb_has_p(nm, cset))) {
                xa_sb_put(
                    nm,
                    al_wrap((1 + (if al_truthy(&(xa_sb_has_p(nm, acc))) { xa_sb_get_val(nm, acc) } else { 0 }))),
                    acc
                )
            } else {
                acc
            })
        } else if al_eq(head(o), sym("blk-ref")) {
            xa_air_h2l_fuse_count_ops(xa_append_fast(nth(2, o), tail(ops)), cset, acc)
        } else if al_eq(head(o), sym("sw-arm")) {
            xa_air_h2l_fuse_count_ops(cons(nth(2, o), tail(ops)), cset, acc)
        } else {
            xa_air_h2l_fuse_count_ops(tail(ops), cset, acc)
        }
    }
}

/// Keep the candidates whose test result is used exactly once (by their own `br`).
pub fn xa_air_h2l_fuse_keep(ks: Val, cands: Val, uses: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let c = xa_sb_get_val(head(ks), cands);
        xa_air_h2l_fuse_keep(tail(ks), cands, uses, (if (xa_sb_get_val(head(c), uses) == 1) { xa_sb_put(head(ks), c, acc) } else { acc }))
    }
}

/// Lower a fused vector-family test and `br` (`xa-air-h2l-fuse-blocks` entry `fz`) into tag-5 and header-subtag
/// branches straight to the targets, publishing the loaded subtag for the true target, whose only predecessor this
/// test is: its first vector read reuses the subtag instead of reloading the header.
pub fn xa_air_h2l_emit_is_br(fz: Val, st: Val) -> Val {
    let x_op = xa_air_h2l_subst_op(nth(1, fz), xa_air_h2l_st_subst(st));
    let subtags = nth(2, fz);
    let tblk = nth(3, fz);
    let fblk = nth(4, fz);
    let src = nth(6, fz);
    let st0 = xa_air_h2l_st_set_src(st, src);
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st0);
    let tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let t5r = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 5]],
        tail(tr)
    );
    let brh = xa_air_h2l_fresh_blk(tail(t5r));
    let hblk = head(brh);
    let st1 = {
        let __th_1 = tail(brh);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(t5r), hblk, None, fblk, None, src), __th_1);
        xa_air_h2l_open_blk(hblk, None, None, __th_2)
    };
    let hr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), -5]],
        st1
    );
    let sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 248]],
        tail(hr)
    );
    let st2 = xa_air_h2l_emit_subtag_br(head(sr), subtags, tblk, fblk, src, tail(sr));
    let vs = xa_air_h2l_st_vs(st2);
    if (vs.is_none() || (!(al_eq(xa_air_v_op_tag(x_op), sym("var"))))) {
        st2
    } else {
        xa_air_h2l_st_set_vs(
            st2,
            xa_air_h2l_vs_with(vs, 6, xa_sb_put(nth(5, fz), cons(xa_air_v_op_arg1(x_op), head(sr)), vs[6]))
        )
    }
}

/// Branch on masked subtag `subv`: each listed subtag jumps to `tblk`, and a mismatch of the last one to `fblk`.
pub fn xa_air_h2l_emit_subtag_br(subv: Val, subtags: Val, tblk: Val, fblk: Val, src: Val, st: Val) -> Val {
    let cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), subv], vec![sym("imm-i"), head(subtags)]],
        st
    );
    if tail(subtags).is_none() {
        xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), tblk, None, fblk, None, src), tail(cr))
    } else {
        let brn = xa_air_h2l_fresh_blk(tail(cr));
        let __th_1 = tail(brn);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), tblk, None, head(brn), None, src), __th_1);
        let __th_3 = xa_air_h2l_open_blk(head(brn), None, None, __th_2);
        xa_air_h2l_emit_subtag_br(subv, tail(subtags), tblk, fblk, src, __th_3)
    }
}

/// Copy of the 9-slot vector shape state `vs` with slot `i` replaced by `v`.
pub fn xa_air_h2l_vs_with(vs: Val, i: Val, v: Val) -> Val {
    vec![
        (if (i == 0) { v } else { vs[0] }),
        (if (i == 1) { v } else { vs[1] }),
        (if (i == 2) { v } else { vs[2] }),
        (if (i == 3) { v } else { vs[3] }),
        (if (i == 4) { v } else { vs[4] }),
        (if (i == 5) { v } else { vs[5] }),
        (if (i == 6) { v } else { vs[6] }),
        (if (i == 7) { v } else { vs[7] }),
        (if (i == 8) { v } else { vs[8] }),
        (if (i == 9) { v } else { vs[9] }),
        (if (i == 10) { v } else { vs[10] })
    ]
}

/// Add each skipped read's `result -> reused result` pair to the refine/check substitution map.
pub fn xa_air_h2l_vs_merge_subst(ks: Val, cse: Val, subst: Val) -> Val {
    if ks.is_none() {
        subst
    } else {
        xa_air_h2l_vs_merge_subst(tail(ks), cse, xa_sb_put(head(ks), xa_sb_get_val(head(ks), cse), subst))
    }
}

/// Finish lowering block `b`: remember its published headers for the blocks it dominates.
pub fn xa_air_h2l_vs_leave(b: Val, st: Val) -> Val {
    let vs = xa_air_h2l_st_vs(st);
    if vs.is_none() {
        st
    } else {
        xa_air_h2l_st_set_vs(st, xa_air_h2l_vs_with(vs, 3, xa_sb_put(b, vs[2], vs[3])))
    }
}

/// Legalize one AIR-H function into AIR-L using module data kinds: check the consumed-builder freeze sites
/// (xa-air-sbf-fn), peel small block-0 u64 loops when Pass B unboxes at least one param, seed kinds/substs,
/// compute f64/u64 box elision, lower all blocks, and rebuild indices.
pub fn xa_air_h2l_fn_with_data(fn0: Val, data_map: Val) -> Val {
    let fn_base = xa_air_sbf_fn(xa_air_wproof_gate(fn0, data_map));
    let fn_peeled = xa_word_u64_peel_entry(fn_base, data_map);
    xa_air_h2l_fn_core(fn_peeled, fn_base, data_map)
}

pub fn xa_air_h2l_fn_core(fn_: Val, fn_base: Val, data_map: Val) -> Val {
    let fparams = xa_air_fn_params(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let valtbl = xa_air_fn_valtbl(fn_);
    let blkidx = xa_air_fn_blkidx(fn_);
    let sr = xa_air_h2l_seed_blks_u(
        blocks,
        0,
        nb,
        fparams,
        None,
        0,
        0,
        HashMap::new(),
        HashMap::new(),
        None,
        HashMap::new(),
        0,
        data_map
    );
    let meta = xa_air_h2l_scan_meta_u(
        blocks,
        0,
        nb,
        None,
        0,
        0,
        head(sr),
        valtbl,
        HashMap::new(),
        HashMap::new(),
        None,
        sym("none")
    );
    let escan = head(meta);
    let kmap1 = if (nb <= 1) {
        nth(1, sr)
    } else {
        xa_air_h2l_prop_multi_pred(blocks, nb, escan, xa_air_h2l_prop_single_pred(blocks, 1, nb, head(escan), tail(escan), nth(1, sr)))
    };
    let has_reg = nth(1, meta);
    let has_f64 = nth(4, sr);
    let has_claim = al_or(nth(5, sr), || (!xa_air_wproof_tbl(data_map).is_none()));
    let vsr = if (al_truthy(&(has_reg)) || (tail(escan).len() > 0)) {
        None
    } else {
        xa_air_h2l_vs_analyze(fn_, head(sr), valtbl, data_map, nth(2, meta))
    };
    let subst0 = if vsr.is_none() {
        head(sr)
    } else {
        xa_air_h2l_vs_merge_subst(map_keys(head(vsr)), head(vsr), head(sr))
    };
    let em0 = HashMap::new();
    let finfo = if (nth(2, sr)).is_none() {
        vec![em0, None, em0]
    } else {
        xa_air_h2l_f64_sites(reverse(nth(2, sr)), valtbl, blocks, subst0, kmap1, HashMap::new(), None, HashMap::new())
    };
    let fsel = if (al_truthy(&(has_reg)) || (!al_truthy(&(has_f64))) || (nb <= 1)) {
        vec![em0, em0, None, em0, em0]
    } else {
        xa_air_h2l_fp_select(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, head(finfo))
    };
    let conv0 = head(fsel);
    let bpm = nth(2, fsel);
    let pbox = nth(2, finfo);
    let elide_m = if (nth(1, finfo)).is_none() {
        em0
    } else {
        xa_air_h2l_f64_elide_set(blocks, nb, valtbl, subst0, kmap1, conv0, bpm, finfo, nth(4, fsel))
    };
    let o2_p = if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "loop-opt"))) {
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wasm-compact")))))
    } else {
        None
    };
    let uvals0 = (if al_truthy(&(nth(6, sr))) { xa_air_h2l_reserve_params(fparams, valtbl) } else { None });
    let st0a = xa_air_h2l_st_set_o2(
        xa_air_h2l_st_set_elidebox(
            xa_air_h2l_st_set_kinds(xa_air_h2l_mk_st(uvals0, blkidx, subst0), kmap1, data_map),
            elide_m
        ),
        o2_p
    );
    let lc = nth(3, sr);
    let st0l = xa_air_h2l_st_set_localf(
        st0a,
        (if (lc.len() == 0) { lc } else { xa_air_h2l_localf_prune(blocks, 0, nb, lc) })
    );
    let st0v = if vsr.is_none() {
        st0l
    } else {
        xa_air_h2l_st_set_vs(
            st0l,
            xa_air_h2l_vs_with(tail(vsr), 7, xa_air_h2l_fuse_blocks(blocks, nb, blkidx, head(escan), tail(escan)))
        )
    };
    let st0b = (if al_truthy(&(has_reg)) { xa_air_h2l_st_set_traptype(st0v, sym("no-share")) } else { st0v });
    let fpn = if (conv0.len() == 0) {
        None
    } else {
        xa_air_h2l_fp_names(map_keys(conv0), nth(1, fsel), HashMap::new(), HashMap::new(), st0b)
    };
    let fp = (if fpn.is_none() { None } else { vec![head(head(fpn)), tail(head(fpn)), bpm, nth(3, fsel)] });
    let st0f = (if fpn.is_none() { st0b } else { tail(fpn) });
    let ur = xa_word_u64_init(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, data_map, has_reg, conv0, st0f);
    let up = head(ur);
    let st0 = tail(ur);
    if (up.is_none() && (!(al_eq(fn_, fn_base)))) {
        xa_air_h2l_fn_core(fn_base, fn_base, data_map)
    } else {
        let seed = (if (pbox.len() == 0) { (if fp.is_none() { em0 } else { nth(1, fp) }) } else { (if fp.is_none() { pbox } else { xa_air_h2l_merge_maps(map_keys(pbox), pbox, nth(1, fp)) }) });
        let st1 = xa_air_h2l_blks_loop(blocks, 0, nb, valtbl, fp, up, seed, st0);
        let tt = xa_air_h2l_st_traptype(st1);
        let st2 = (if pairp(tt) { xa_air_h2l_emit_shared_trap_blks(tt, st1) } else { st1 });
        let rblks0 = reverse(xa_air_h2l_st_fblks(st2));
        let raw_blks = (if al_truthy(&(has_claim)) { xa_air_wproof_strip_raw(rblks0) } else { rblks0 });
        let bi = xa_air_l_build_blks_loop(raw_blks, 0, None, None, None, em0, None, 0, em0);
        xa_air_h2l_contract_fn(
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                (if al_truthy(&(has_claim)) { xa_air_wproof_strip_ps(fparams) } else { fparams }),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_list_to_vec(nth(0, bi)),
                nth(1, bi),
                nth(2, bi),
                nth(3, bi),
                xa_dws_h2l_remap_locals(xa_air_fn_attrs(fn_), xa_air_h2l_st_f64map(st2))
            )
        )
    }
}

/// Legalize a standalone AIR-H function into AIR-L with an empty module data-kind map.
pub fn xa_air_h2l_fn(fn_: Val) -> Val {
    xa_air_h2l_fn_with_data(fn_, HashMap::new())
}

/// Legalize every function in a module from AIR-H to AIR-L in order.
pub fn xa_air_h2l_fns_loop(fns: Val, data_map: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_h2l_fns_loop(tail(fns), data_map, cons(xa_air_h2l_fn_with_data(head(fns), data_map), acc))
    }
}

/// Legalize an entire AIR-H module into AIR-L and recompute exact interprocedural effect summaries on the
/// lowered functions.
pub fn xa_air_h2l_mod(hmod: Val) -> Val {
    let wcr = xa_air_wproof_certify_fns(
        xa_air_mod_funcs(hmod),
        xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod), HashMap::new())
    );
    let fns1 = xa_air_h2l_fns_loop(head(wcr), tail(wcr), None);
    let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod), "privileged");
    let fns = xa_air_l_fix_effects_opts(fns1, priv_p);
    xa_air_ok(xa_air_mk_mod(xa_air_mod_name(hmod), xa_air_mod_data(hmod), fns, xa_air_mod_attrs(hmod)))
}

/// Public API: lower module forms to AIR-H, verify, legalize to AIR-L, and verify the resulting AIR-L module.
pub fn xa_air_lower_to_l_mod_forms(mod_name: Val, forms: Val, top_fn_name: Val) -> Val {
    let hr = xa_air_lower_mod_forms(mod_name, forms, top_fn_name);
    if al_truthy(&(xa_air_err_p(hr))) {
        hr
    } else {
        let hmod = tail(hr);
        let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod), "privileged");
        let vr1 = xa_air_verify_mod_opts(hmod, priv_p);
        if head(vr1).is_none() {
            xa_air_err(xa_air_l_join_errs(nth(1, vr1), ""))
        } else {
            let lr = xa_air_h2l_mod(hmod);
            if al_truthy(&(xa_air_err_p(lr))) {
                lr
            } else {
                let lmod = tail(lr);
                let vr2 = xa_air_verify_mod_opts(lmod, priv_p);
                if head(vr2).is_none() {
                    xa_air_err(xa_air_l_join_errs(nth(1, vr2), ""))
                } else {
                    xa_air_ok(lmod)
                }
            }
        }
    }
}

/// Public API: lower module forms to verified AIR-L using the default `xa_main` entry function name.
pub fn xa_air_lower_to_l_forms(mod_name: Val, forms: Val) -> Val {
    xa_air_lower_to_l_mod_forms(mod_name, forms, "xa_main")
}

/// Public API: parse an ALIEN source string, lower and verify to AIR-L, and pretty-print as AIR text.
pub fn xa_air_lower_to_l_text(mod_name: Val, src: Val) -> Val {
    if (!stringp(src)) {
        xa_air_err("air-lower: expected string source")
    } else {
        let forms = xa_std_parse_lisp(src);
        let lr = xa_air_lower_to_l_forms(mod_name, forms);
        if al_truthy(&(xa_air_err_p(lr))) {
            lr
        } else {
            xa_air_ok(xa_air_print_mod(tail(lr)))
        }
    }
}

