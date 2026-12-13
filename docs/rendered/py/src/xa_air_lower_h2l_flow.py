# [Alien pure view (python) | 236 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Keep function-signature names reserved even in parsed AIR where only block parameters are indexed.
# local
def xa_air_h2l_reserve_params(ps, used):
    if (ps is None):
        return used
    else:
        name = head(head(ps))
        return xa_air_h2l_reserve_params(tail(ps), (used if (name in used) else xa_sb_put(name, True, used)))

# Shortlist box producers before edge kind propagation. An immediate runtime callee cannot change under SSA substitution.
def xa_air_h2l_f64_site_p(op, args):
    return (
        True
        if al_equal(op, "h.f64.box")
        else (
            (
                (
                    (
                        lambda callee:
                            (
                                True
                                if al_equal(callee, "rt_b_at")
                                else (
                                    True
                                    if al_equal(callee, "rt_b_f32_vec_ref")
                                    else al_or(
                                        string_eq_at(callee, 0, "rt_b_f64"),
                                        lambda: (
                                            True
                                            if al_equal(callee, "rt_b_bits_to_f64")
                                            else (
                                                True
                                                if al_equal(callee, "rt_ffi_read_f64")
                                                else (
                                                    True
                                                    if al_equal(callee, "rt_ffi_read_f32")
                                                    else (True if al_equal(callee, "rt_ffi_f64_dot_ptr") else xa_word_rt_f64_p(callee))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                    )(str(xa_air_v_op_arg1(head(args))))
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
    )

# Propagate known kinds (fixnum immediates or typed variables) from a single predecessor's branch
# arguments to target block parameters.
def xa_air_h2l_prop_param_kinds(params, args, kind_map):
    if ((params is None) or (args is None)):
        return kind_map
    else:
        pnm = nth(0, head(params))
        a = head(args)
        ak = ("fix" if al_eq(xa_air_v_op_tag(a), sym("imm-i")) else (xa_sb_get_val(xa_air_v_op_arg1(a), kind_map) if al_eq(xa_air_v_op_tag(a), sym("var")) else None))
        nkm = (
            xa_sb_put(pnm, ak, kind_map)
            if ((not (ak is None)) and (xa_sb_has_p(pnm, kind_map) is None))
            else kind_map
        )
        return xa_air_h2l_prop_param_kinds(tail(params), tail(args), nkm)

# Propagate kinds along a non-handler block's only forward edge. Instruction-level targets may have extra edges.
# local
def xa_air_h2l_prop_single_pred(blocks, b, nb, emap, irefs, kind_map):
    if (b >= nb):
        return kind_map
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        bname = xa_air_blk_name(blk)
        edges = (emap.get(bname) if pairp(ps) else None)
        edge = (head(edges) if (pairp(edges) and (tail(edges) is None)) else None)
        nkm = (
            xa_air_h2l_prop_param_kinds(ps, tail(edge), kind_map)
            if (pairp(edge) and
                (head(edge) < b) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
                (not (bname in irefs)) and
                al_num_eq(xa_list_len(ps), xa_list_len(tail(edge))))
            else kind_map
        )
        return xa_air_h2l_prop_single_pred(blocks, al_wrap((b + 1)), nb, emap, irefs, nkm)

# Record terminator edges as target -> list of (source index . arguments), including repeated switch targets.
# local
def xa_air_h2l_rec_edge_args(ops, b, emap):
    if (ops is None):
        return emap
    else:
        opnd = head(ops)
        if al_eq(xa_air_v_op_tag(opnd), sym("blk-ref")):
            tname = nth(1, opnd)
            return xa_air_h2l_rec_edge_args(tail(ops), b, map_put(emap, tname, cons(cons(b, nth(2, opnd)), emap.get(tname))))
        elif (pairp(opnd) and al_eq(head(opnd), sym("sw-arm"))):
            return xa_air_h2l_rec_edge_args(cons(nth(2, opnd), tail(ops)), b, emap)
        else:
            return xa_air_h2l_rec_edge_args(tail(ops), b, emap)

# Add the blocks named by blk-ref operands (bare or inside sw-arm groups) of one non-terminator instruction (catch
# handlers, h.case arms) to `acc`.
def xa_air_h2l_mark_inst_blkrefs(ops, acc):
    if (ops is None):
        return acc
    else:
        o = head(ops)
        tag = (head(o) if pairp(o) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_h2l_mark_inst_blkrefs(tail(ops), xa_sb_put(head(tail(o)), True, acc))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_h2l_mark_inst_blkrefs(cons(nth(2, o), tail(ops)), acc)
        else:
            return xa_air_h2l_mark_inst_blkrefs(tail(ops), acc)

# True iff every recorded edge passes exactly np arguments.
def xa_air_h2l_mp_edges_arity_p(edges, np):
    if (edges is None):
        return True
    elif al_num_eq(xa_list_len(tail(head(edges))), np):
        return xa_air_h2l_mp_edges_arity_p(tail(edges), np)
    else:
        return None

# Convert recorded edge list `((src . args) ...)` into a list of argument vectors for O(1) param indexing.
def xa_air_h2l_mp_edges_vecs(edges, acc):
    if (edges is None):
        return reverse(acc)
    else:
        return xa_air_h2l_mp_edges_vecs(tail(edges), cons(xa_air_list_to_vec(tail(head(edges))), acc))

# Param blocks eligible for edge-based kind inference: (bname params edge-vecs) in forward block order for each
# non-entry, non-handler block that no instruction operand names and whose recorded edges all pass one arg per param.
def xa_air_h2l_mp_cands(blocks, b, nb, emap, irefs, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        ps = xa_air_blk_params(blk)
        edges = xa_sb_get_val(bname, emap)
        ok = (
            (
                (
                    (
                        xa_air_h2l_mp_edges_arity_p(edges, xa_list_len(ps))
                        if (xa_sb_get_val(bname, irefs) is None)
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
                    else None
                )
                if pairp(edges)
                else None
            )
            if pairp(ps)
            else None
        )
        return xa_air_h2l_mp_cands(blocks, al_wrap((b + 1)), nb, emap, irefs, (cons([bname, ps, xa_air_h2l_mp_edges_vecs(edges, None)], acc) if al_truthy(ok) else acc))

# Add the val-typed params of one candidate block that have no kind yet to the candidate set.
def xa_air_h2l_mp_cset_params(ps, kind_map, acc):
    if (ps is None):
        return acc
    else:
        pnm = nth(0, head(ps))
        return xa_air_h2l_mp_cset_params(tail(ps), kind_map, (
            acc
            if (al_truthy(xa_sb_has_p(pnm, kind_map)) or (not al_equal(str(nth(1, head(ps))), "val")))
            else xa_sb_put(pnm, True, acc)
        ))

# Set of all not-yet-kinded params of the candidate blocks.
def xa_air_h2l_mp_cset(cands, kind_map, acc):
    if (cands is None):
        return acc
    else:
        return xa_air_h2l_mp_cset(tail(cands), kind_map, xa_air_h2l_mp_cset_params(nth(1, head(cands)), kind_map, acc))

# Canonical name of a kind that edge-based param inference propagates (fixnums, boxed `f64`, the list family, the
# vector family, strings, symbols, maps and typed vectors; the `str`/`sym` kind aliases of `h.check` canonicalize),
# else nil. A param every edge feeds a boxed `f64` (an `if`/`cond` join of f64 arms, a loop-carried float) becomes an
# `f64` param: its consumers take the inline unboxed path and `xa-air-h2l-fp-select` may unbox it entirely.
def xa_air_h2l_mp_kind(k):
    if al_equal(k, "str"):
        return "string"
    elif al_equal(k, "sym"):
        return "symbol"
    elif (al_equal(k, "fix") or
        al_equal(k, "bigint") or
        al_equal(k, "int") or
        al_equal(k, "number") or
        al_equal(k, "f64") or
        al_equal(k, "pair") or
        al_equal(k, "nil") or
        al_equal(k, "list") or
        al_equal(k, "vec") or
        al_equal(k, "struct") or
        al_equal(k, "raw-f64-struct") or
        al_equal(k, "raw-i64-struct") or
        al_equal(k, "string") or
        al_equal(k, "symbol") or
        al_equal(k, "map") or
        al_equal(k, "future") or
        al_equal(k, "i64-vec") or
        al_equal(k, "f64-vec") or
        al_equal(k, "f32-vec") or
        al_equal(k, "i32-vec") or
        al_equal(k, "u8-vec")):
        return k
    else:
        return None

# True for the members of the integer family (`fix`, `bigint`, `int`).
def xa_air_h2l_mp_int_fam_p(k):
    return (al_equal(k, "fix") or (al_equal(k, "bigint") or al_equal(k, "int")))

# True for the members of the numeric family (`fix`, `bigint`, `int`, `f64`, `number`).
def xa_air_h2l_mp_num_fam_p(k):
    return al_or(xa_air_h2l_mp_int_fam_p(k), lambda: (al_equal(k, "f64") or al_equal(k, "number")))

# True for the members of the list family (`pair`, `nil`, `list`).
def xa_air_h2l_mp_list_fam_p(k):
    return (al_equal(k, "pair") or (al_equal(k, "nil") or al_equal(k, "list")))

# True for the members of the vector family (every one a tag-5 object with subtag 104, 120 or 152).
def xa_air_h2l_mp_vec_fam_p(k):
    return (
        al_equal(k, "vec") or
        (al_equal(k, "struct") or (al_equal(k, "raw-f64-struct") or al_equal(k, "raw-i64-struct")))
    )

# Kind of one edge argument under the current assumption: a propagated kind (`xa-air-h2l-mp-kind`; fixnum literals
# count as "fix"), 'top (undecided candidate param) or 'none.
def xa_air_h2l_mp_arg_kind(a, kind_map, cset, pk):
    tg = xa_air_v_op_tag(a)
    if al_eq(tg, sym("imm-i")):
        if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a))):
            return "fix"
        else:
            return sym("none")
    elif al_eq(tg, sym("imm-nil")):
        return "nil"
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(a)
        k = xa_sb_get_val(vn, kind_map)
        if (not (k is None)):
            ck = xa_air_h2l_mp_kind(k)
            if (ck is None):
                return sym("none")
            else:
                return ck
        else:
            p = xa_sb_get_val(vn, pk)
            if (not (p is None)):
                return p
            elif al_truthy(xa_sb_has_p(vn, cset)):
                return sym("top")
            else:
                return sym("none")
    else:
        return sym("none")

# Lattice join of edge kinds: 'top is the identity, 'none absorbs, equal kinds stay, two members of the list or vector
# family widen to `list` or `vec`, and any other pair is 'none.
def xa_air_h2l_mp_meet(acc, k):
    if al_eq(k, sym("top")):
        return acc
    elif al_eq(acc, sym("top")):
        return k
    elif (al_eq(acc, sym("none")) or al_eq(k, sym("none"))):
        return sym("none")
    elif al_equal(acc, k):
        return acc
    elif (al_truthy(xa_air_h2l_mp_list_fam_p(acc)) and al_truthy(xa_air_h2l_mp_list_fam_p(k))):
        return "list"
    elif (al_truthy(xa_air_h2l_mp_vec_fam_p(acc)) and al_truthy(xa_air_h2l_mp_vec_fam_p(k))):
        return "vec"
    elif (al_truthy(xa_air_h2l_mp_int_fam_p(acc)) and al_truthy(xa_air_h2l_mp_int_fam_p(k))):
        return "int"
    elif (al_truthy(xa_air_h2l_mp_num_fam_p(acc)) and al_truthy(xa_air_h2l_mp_num_fam_p(k))):
        return "number"
    else:
        return sym("none")

# Meet of argument j over every edge argument vector.
def xa_air_h2l_mp_edges_meet(edges, j, kind_map, cset, pk, acc):
    if ((edges is None) or al_eq(acc, sym("none"))):
        return acc
    else:
        return xa_air_h2l_mp_edges_meet(tail(edges), j, kind_map, cset, pk, xa_air_h2l_mp_meet(acc, xa_air_h2l_mp_arg_kind(al_vec_ref(head(edges), j), kind_map, cset, pk)))

# Re-evaluate the candidate params of one block; returns (pk . changed). States only descend (top -> kind -> family
# kind -> none), so params already at `'none` are skipped immediately.
def xa_air_h2l_mp_update_params(ps, j, edges, kind_map, cset, pk, changed):
    if (ps is None):
        return cons(pk, changed)
    else:
        pnm = nth(0, head(ps))
        if (not al_truthy(xa_sb_has_p(pnm, cset))):
            return xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, pk, changed)
        else:
            cur0 = xa_sb_get_val(pnm, pk)
            if al_eq(cur0, sym("none")):
                return xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, pk, changed)
            else:
                cur = (sym("top") if (cur0 is None) else cur0)
                nk = xa_air_h2l_mp_edges_meet(edges, j, kind_map, cset, pk, sym("top"))
                if (al_eq(nk, sym("top")) or al_equal(nk, cur)):
                    return xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, pk, changed)
                else:
                    return xa_air_h2l_mp_update_params(tail(ps), al_wrap((j + 1)), edges, kind_map, cset, xa_sb_put(pnm, nk, pk), True)

# One pass over all candidate blocks; returns (pk . changed).
def xa_air_h2l_mp_pass(cands, kind_map, cset, pk, changed):
    if (cands is None):
        return cons(pk, changed)
    else:
        c = head(cands)
        r = xa_air_h2l_mp_update_params(nth(1, c), 0, nth(2, c), kind_map, cset, pk, changed)
        return xa_air_h2l_mp_pass(tail(cands), kind_map, cset, head(r), tail(r))

# Iterate passes to the greatest fixpoint; a run that has not converged within `iters` passes infers nothing.
def xa_air_h2l_mp_fix(cands, kind_map, cset, pk, iters):
    r = xa_air_h2l_mp_pass(cands, kind_map, cset, pk, None)
    if (tail(r) is None):
        return head(r)
    elif (iters <= 0):
        return {}
    else:
        return xa_air_h2l_mp_fix(cands, kind_map, cset, head(r), al_wrap((iters - 1)))

# Copy the params that settled on a concrete kind into the kind map.
def xa_air_h2l_mp_merge(ks, pk, kind_map):
    if (ks is None):
        return kind_map
    else:
        k = xa_sb_get_val(head(ks), pk)
        return xa_air_h2l_mp_merge(tail(ks), pk, (xa_sb_put(head(ks), k, kind_map) if stringp(k) else kind_map))

# Edge-based kinds for params of multi-predecessor blocks (loop headers, joins): a param gets the join of the kinds
# every incoming terminator edge passes, with params passed around a cycle optimistically assumed to agree until some
# edge disagrees (`sc` is the edge pair from xa-air-h2l-scan-meta). Lets h2l drop tag checks on loop-carried typed counters,
# accumulators and lists (a `list` param tested non-nil is a pair).
def xa_air_h2l_prop_multi_pred(blocks, nb, sc, kind_map):
    cands = xa_air_h2l_mp_cands(blocks, 1, nb, head(sc), tail(sc), None)
    cset = xa_air_h2l_mp_cset(cands, kind_map, {})
    if al_num_eq(al_len(cset), 0):
        return kind_map
    else:
        pk = xa_air_h2l_mp_fix(cands, kind_map, cset, {}, al_wrap((al_wrap((4 * al_len(cset))) + 4)))
        return xa_air_h2l_mp_merge(map_keys(pk), pk, kind_map)

# Classify an instruction as an inline unboxed-f64 consumer (`'unbox`, `'sqrt` (one f64 operand: `f64sqrt`,
# `f64->bits`, `f64->int` or `int`), `'f64-to-str`, `'f64-set`, `'f64-push` (an inline float append), `'bin` or the
# `f64-vec-axpy` / `f64-vec-scale` scalar kinds of `xa-air-h2l-f64v-sc-site`) that can read `f64-unbox-map` directly.
def xa_air_h2l_is_f64_consumer_op_p(op, args, dsts, attrs, valtbl):
    if (al_equal(op, "h.f64.unbox") and
        al_num_eq(xa_list_len(args), 1) and
        pairp(dsts) and
        (tail(dsts) is None) and
        al_equal(xa_air_v_op_type(nth(0, args), valtbl), "val") and
        al_equal(xa_air_v_dst_type(head(dsts)), "f64")):
        return sym("unbox")
    elif (al_equal(op, "call.rt") and
        pairp(dsts) and
        (tail(dsts) is None) and
        al_truthy((lambda d0ty: (al_bool((d0ty is None)) or al_equal(d0ty, "val")))(xa_air_v_dst_type(head(dsts)))) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))):
        cname = str(xa_air_v_op_arg1(nth(0, args)))
        ca = xa_air_v_get_attr(attrs, "cap")
        if (((ca is None) or al_equal(str(tail(ca)), "ffi")) and
            (al_equal(cname, "rt_ffi_write_f64") or al_equal(cname, "rt_ffi_write_f32")) and
            al_num_eq(xa_list_len(args), 4) and
            (not (nth(0, head(dsts)) is None)) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")):
            return sym("f64-set")
        elif (not (ca is None)):
            return None
        elif (not (xa_air_h2l_f64v_sc_site(cname, args, nth(0, head(dsts)), valtbl) is None)):
            return head(xa_air_h2l_f64v_sc_site(cname, args, nth(0, head(dsts)), valtbl))
        elif ((not (xa_air_h2l_f64_un_lop(cname) is None)) and
            al_num_eq(xa_list_len(args), 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
            return sym("sqrt")
        elif (al_equal(cname, "rt_b_f64_to_str") and
            al_num_eq(xa_list_len(args), 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
            return sym("f64-to-str")
        elif ((al_equal(cname, "rt_fbip_f64_vec_set") or al_equal(cname, "rt_fbip_f32_vec_set")) and
            al_num_eq(xa_list_len(args), 4) and
            (not (nth(0, head(dsts)) is None)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")):
            return sym("f64-set")
        elif al_truthy(xa_air_h2l_word_pushf_p(cname, args, valtbl, nth(0, head(dsts)))):
            return sym("f64-push")
        elif al_truthy(xa_air_h2l_word_f2b_p(cname, args, valtbl, nth(0, head(dsts)))):
            return sym("sqrt")
        elif al_truthy(xa_air_h2l_f2i_p(cname, args, valtbl, nth(0, head(dsts)))):
            return sym("sqrt")
        elif (((not (xa_air_h2l_f64_bin_lop(cname) is None)) or
                (not (xa_air_h2l_f64_cmp_pred(cname) is None))) and
            al_num_eq(xa_list_len(args), 3) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")):
            return sym("bin")
        else:
            return None
    else:
        return None

# Check whether an instruction produces a boxed `f64` (`h.f64.box`, known-f64 `f64` math/sqrt, `rt_b_f64`, a
# typed `f64-vec` element read, or `f64-vec-sum` / `f64-vec-dot`) eligible for box elision.
def xa_air_h2l_is_f64_box_cand_p(op, args, orig_args, dsts, attrs, valtbl, blocks, kmap):
    if (not (pairp(dsts) and (tail(dsts) is None))):
        return None
    else:
        d0ty = xa_air_v_dst_type(head(dsts))
        if (al_equal(op, "h.f64.box") and
            al_num_eq(xa_list_len(args), 1) and
            al_equal(xa_air_v_op_type(nth(0, args), valtbl), "f64") and
            ((d0ty is None) or al_equal(d0ty, "val")) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))):
            return True
        elif (al_equal(op, "call.rt") and
            ((d0ty is None) or al_equal(d0ty, "val")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))):
            cname = str(xa_air_v_op_arg1(nth(0, args)))
            ca = xa_air_v_get_attr(attrs, "cap")
            if (((ca is None) or al_equal(str(tail(ca)), "ffi")) and
                (al_truthy(xa_air_h2l_ffi_f64_read_p(cname, args, valtbl)) or
                    al_truthy(xa_air_h2l_ffi_f64_dot_p(cname, args, nth(0, head(dsts)), valtbl)))):
                return True
            elif (not (ca is None)):
                return None
            elif al_truthy(xa_air_h2l_fma_inline_p(cname, args, orig_args, kmap)):
                return True
            elif ((not (xa_air_h2l_f64_bin_lop(cname) is None)) and
                al_num_eq(xa_list_len(args), 3) and
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")):
                return (
                    al_or(
                        xa_air_h2l_op_is_kind_p(nth(2, orig_args), kmap, "f64"),
                        lambda: xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "f64")
                    )
                    if al_truthy(al_or(
                        xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
                        lambda: xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
                    ))
                    else None
                )
            elif ((not (xa_air_h2l_f64_un_lop(cname) is None)) and
                al_num_eq(xa_list_len(args), 2) and
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
                return al_or(
                    xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
                    lambda: xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
                )
            elif ((al_equal(cname, "rt_b_f64") or al_equal(cname, "rt_b_f64_i64")) and
                al_num_eq(xa_list_len(args), 2) and
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
                return True
            elif al_truthy(xa_air_h2l_tvec_float_p(xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl))):
                return True
            elif al_truthy(xa_air_h2l_f64v_red_p(cname, args, nth(0, head(dsts)), valtbl)):
                return True
            elif al_truthy(xa_air_h2l_word_f64_p(cname, args, valtbl)):
                return True
            elif al_truthy(xa_air_h2l_word_b2f_p(cname, args, valtbl)):
                return True
            else:
                return None
        else:
            return None

# Boxes of raw f64 parameters may unbox from their dominating parameter in every block.
# local
def xa_air_h2l_pbox_add(op, dst, args, valtbl, pbox):
    if (al_equal(op, "h.f64.box") and
        pairp(args) and
        (tail(args) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        name = xa_air_v_op_arg1(head(args))
        ve = xa_air_v_val_entry(name, valtbl)
        if ((not (ve is None)) and al_equal(str(nth(1, ve)), "f64") and al_equal(str(nth(5, ve)), "param")):
            return map_put(pbox, dst, name)
        else:
            return pbox
    else:
        return pbox

# Confirm post-propagation box-elision candidates and collect raw parameter boxes from the same shortlist.
# local
def xa_air_h2l_f64_sites(sites, valtbl, blocks, subst, kmap, def_blk, cands, pbox):
    if (sites is None):
        return [def_blk, cands, pbox]
    else:
        site = head(sites)
        ins = tail(site)
        dsts = xa_air_inst_dsts(ins)
        dst = head(head(dsts))
        op = str(xa_air_inst_op(ins))
        orig_args = xa_air_inst_args(ins)
        args = xa_air_h2l_subst_ops(orig_args, subst)
        cand = xa_air_h2l_is_f64_box_cand_p(op, args, orig_args, dsts, xa_air_inst_attrs(ins), valtbl, blocks, kmap)
        return xa_air_h2l_f64_sites(tail(sites), valtbl, blocks, subst, kmap, (map_put(def_blk, dst, head(site)) if al_truthy(cand) else def_blk), (cons(dst, cands) if al_truthy(cand) else cands), xa_air_h2l_pbox_add(op, dst, orig_args, valtbl, pbox))

# Mark every SSA variable (and its substitution root) referenced in arbitrary operands or terminators as
# requiring a boxed representation.
def xa_air_h2l_mark_vars_stk(stk, subst, must_box):
    if (stk is None):
        return must_box
    else:
        opnd = head(stk)
        rem = tail(stk)
        if (not pairp(opnd)):
            return xa_air_h2l_mark_vars_stk(rem, subst, must_box)
        else:
            tag = head(opnd)
            if al_eq(tag, sym("var")):
                vn = nth(1, opnd)
                rv = xa_air_h2l_resolve_var(vn, subst, 0)
                mb1 = xa_sb_put(vn, True, must_box)
                return xa_air_h2l_mark_vars_stk(rem, subst, (mb1 if al_equal(rv, vn) else xa_sb_put(rv, True, mb1)))
            elif al_eq(tag, sym("blk-ref")):
                return xa_air_h2l_mark_vars_stk(xa_append_fast(nth(2, opnd), rem), subst, must_box)
            elif al_eq(tag, sym("sw-arm")):
                return xa_air_h2l_mark_vars_stk(cons(nth(2, opnd), rem), subst, must_box)
            else:
                return xa_air_h2l_mark_vars_stk(rem, subst, must_box)

# Mark an f64 consumer operand as `must-box` if it crosses a basic-block boundary, differs from its
# substitution alias, or pairs with a non-f64 sibling.
def xa_air_h2l_mark_f64_arg(opnd, orig_opnd, b, other_op, other_orig_op, is_bin, def_blk, kmap, pbox, must_box):
    mb0 = (
        xa_sb_put(xa_air_v_op_arg1(orig_opnd), True, must_box)
        if (al_eq(xa_air_v_op_tag(orig_opnd), sym("var")) and
            ((not al_eq(xa_air_v_op_tag(opnd), sym("var"))) or
                (not al_equal(xa_air_v_op_arg1(orig_opnd), xa_air_v_op_arg1(opnd)))))
        else must_box
    )
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return mb0
    else:
        vn = xa_air_v_op_arg1(opnd)
        db = xa_sb_get_val(vn, def_blk)
        if (((db is None) or (db > b)) and (not al_truthy(xa_sb_has_p(vn, pbox)))):
            return xa_sb_put(vn, True, mb0)
        elif (al_truthy(is_bin) and
            (not (al_truthy(xa_air_h2l_op_is_kind_p(other_orig_op, kmap, "f64")) or
                al_truthy(xa_air_h2l_op_is_kind_p(other_op, kmap, "f64"))))):
            return xa_sb_put(vn, True, mb0)
        else:
            return mb0

# Scan a block's instructions to mark every SSA value that escapes an intra-block unboxed f64 consumer
# as `must-box`.
def xa_air_h2l_scan_f64_uses_insts(insts, i, n, b, valtbl, subst, def_blk, kmap, pbox, must_box):
    if (i >= n):
        return must_box
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        orig_args = xa_air_inst_args(ins)
        args = xa_air_h2l_subst_ops(orig_args, subst)
        ckind = (sym("skip") if (al_equal(op, "h.check") and
            al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap))) else (sym("fma") if (al_equal(op, "call.rt") and
            pairp(dsts) and
            (xa_air_v_get_attr(xa_air_inst_attrs(ins), "cap") is None) and
            al_truthy(xa_air_h2l_fma_inline_p(xa_air_v_callee_name(args), args, orig_args, kmap))) else xa_air_h2l_is_f64_consumer_op_p(op, args, dsts, xa_air_inst_attrs(ins), valtbl)))
        nmb = (must_box if al_eq(ckind, sym("skip")) else (xa_air_h2l_mark_f64_arg(nth(0, args), nth(0, orig_args), b, None, None, None, def_blk, kmap, pbox, must_box) if al_eq(ckind, sym("unbox")) else (xa_air_h2l_mark_f64_arg(nth(1, args), nth(1, orig_args), b, None, None, None, def_blk, kmap, pbox, must_box) if al_eq(ckind, sym("sqrt")) else (xa_air_h2l_mark_f64_arg(nth(1, args), nth(1, orig_args), b, None, None, None, def_blk, kmap, pbox, must_box) if al_eq(ckind, sym("f64-to-str")) else ((
            lambda mb1:
                xa_air_h2l_mark_f64_arg(nth(3, args), nth(3, orig_args), b, None, None, None, def_blk, kmap, pbox, mb1)
        )(xa_air_h2l_mark_vars_stk([nth(1, orig_args), nth(2, orig_args)], subst, must_box)) if al_eq(ckind, sym("f64-set")) else ((
            lambda mb1:
                xa_air_h2l_mark_f64_arg(nth(2, args), nth(2, orig_args), b, None, None, None, def_blk, kmap, pbox, mb1)
        )(xa_air_h2l_mark_vars_stk([nth(1, orig_args)], subst, must_box)) if al_eq(ckind, sym("f64-push")) else ((
            lambda si:
                xa_air_h2l_mark_f64_arg(nth(si, args), nth(si, orig_args), b, None, None, None, def_blk, kmap, pbox, xa_air_h2l_mark_vars_stk(xa_air_h2l_f64v_sc_rest(ckind, orig_args), subst, must_box))
        )(xa_air_h2l_f64v_sc_idx(ckind)) if (al_eq(ckind, sym("f64-sc1")) or al_eq(ckind, sym("f64-sc2"))) else (xa_air_h2l_mark_fma_args(tail(args), tail(orig_args), b, def_blk, kmap, pbox, must_box) if al_eq(ckind, sym("fma")) else ((
            lambda mb1:
                xa_air_h2l_mark_f64_arg(nth(2, args), nth(2, orig_args), b, nth(1, args), nth(1, orig_args), True, def_blk, kmap, pbox, mb1)
        )(xa_air_h2l_mark_f64_arg(nth(1, args), nth(1, orig_args), b, nth(2, args), nth(2, orig_args), True, def_blk, kmap, pbox, must_box)) if al_eq(ckind, sym("bin")) else xa_air_h2l_mark_vars_stk(orig_args, subst, must_box))))))))))
        return xa_air_h2l_scan_f64_uses_insts(insts, al_wrap((i + 1)), n, b, valtbl, subst, def_blk, kmap, pbox, nmb)

# Mark the edge arguments of one `blk-ref` as `must-box`, except an argument defined in this block `b` that flows into
# an unboxed f64 parameter (`conv`): its raw value is still in the block's `f64-unbox-map` at the terminator.
def xa_air_h2l_fp_mark_edge_args(args, qs, b, subst, def_blk, conv, must_box):
    if (args is None):
        return must_box
    else:
        a = head(args)
        q = (head(qs) if pairp(qs) else None)
        rv = (
            xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else None
        )
        db = (None if (rv is None) else xa_sb_get_val(rv, def_blk))
        keep = (
            (
                (
                    (al_bool((not (db is None))) and al_bool((db <= b)))
                    if al_truthy(xa_sb_has_p(nth(0, q), conv))
                    else None
                )
                if pairp(q)
                else None
            )
            if (not (rv is None))
            else None
        )
        return xa_air_h2l_fp_mark_edge_args(tail(args), (tail(qs) if pairp(qs) else None), b, subst, def_blk, conv, (must_box if al_truthy(keep) else xa_air_h2l_mark_vars_stk([a], subst, must_box)))

# Mark terminator operands as `must-box` (see `xa-air-h2l-fp-mark-edge-args` for edges into unboxed f64 params).
def xa_air_h2l_fp_mark_term(ops, b, subst, def_blk, conv, bpm, must_box):
    if (ops is None):
        return must_box
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            return xa_air_h2l_fp_mark_term(tail(ops), b, subst, def_blk, conv, bpm, xa_air_h2l_fp_mark_edge_args(nth(2, o), xa_sb_get_val(nth(1, o), bpm), b, subst, def_blk, conv, must_box))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_h2l_fp_mark_term(cons(nth(2, o), tail(ops)), b, subst, def_blk, conv, bpm, must_box)
        else:
            return xa_air_h2l_fp_mark_term(tail(ops), b, subst, def_blk, conv, bpm, xa_air_h2l_mark_vars_stk([o], subst, must_box))

# Scan all instructions and terminators of a function to compute the complete `must-box` set for f64
# box-elision analysis.
def xa_air_h2l_scan_f64_uses_blks(blocks, b, nb, valtbl, subst, def_blk, kmap, conv, bpm, pbox, must_box):
    if (b >= nb):
        return must_box
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        mb1 = xa_air_h2l_scan_f64_uses_insts(insts, 0, al_len(insts), b, valtbl, subst, def_blk, kmap, pbox, must_box)
        term = xa_air_blk_term(blk)
        mb2 = (mb1 if (term is None) else (xa_air_h2l_mark_vars_stk(xa_air_term_args(term), subst, mb1) if al_num_eq(al_len(conv), 0) else xa_air_h2l_fp_mark_term(xa_air_term_args(term), b, subst, def_blk, conv, bpm, mb1)))
        return xa_air_h2l_scan_f64_uses_blks(blocks, al_wrap((b + 1)), nb, valtbl, subst, def_blk, kmap, conv, bpm, pbox, mb2)

# Subtract `must-box` variables from box-elision candidates to form the final `elide-box-set`.
def xa_air_h2l_build_elide_set(cands: XaAirLStrList, must_box: XaAirLStrSet, acc: XaAirLStrSet) -> XaAirLStrSet:
    if (cands is None):
        return acc
    else:
        v = head(cands)
        return xa_air_h2l_build_elide_set(tail(cands), must_box, (acc if (v in must_box) else map_put(acc, v, True)))

# For converted loop edges, preserve the same-block test even when substitution roots are not box candidates.
# local
def xa_air_h2l_single_def_blocks(blocks, b, nb, insts, i, n, acc):
    if (i < n):
        ds = xa_air_inst_dsts(al_vec_ref(insts, i))
        return xa_air_h2l_single_def_blocks(blocks, b, nb, insts, al_wrap((i + 1)), n, (map_put(acc, head(head(ds)), al_wrap((b - 1))) if (pairp(ds) and (tail(ds) is None)) else acc))
    elif (b >= nb):
        return acc
    else:
        v = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_h2l_single_def_blocks(blocks, al_wrap((b + 1)), nb, v, 0, al_len(v), acc)

# Compute the subset of box candidates whose uses can consume their unboxed representations; `mb0` holds the box
# producers that keep their box regardless (one value two box events could share, see `xa-air-h2l-fp-mat-bad`).
# local
def xa_air_h2l_f64_elide_set(blocks, nb, valtbl, subst, kmap, conv, bpm, info, mb0):
    cands = nth(1, info)
    if (cands is None):
        return {}
    else:
        defs = (
            head(info)
            if al_num_eq(al_len(conv), 0)
            else xa_air_h2l_single_def_blocks(blocks, 0, nb, None, 0, 0, {})
        )
        mb = xa_air_h2l_scan_f64_uses_blks(blocks, 0, nb, valtbl, subst, defs, kmap, conv, bpm, nth(2, info), mb0)
        return xa_air_h2l_build_elide_set(cands, mb, {})

# Drop candidates used by an instruction or terminator of another block.
def xa_air_h2l_localf_prune(blocks, b, nb, cands):
    if (b >= nb):
        return cands
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        c1 = xa_air_h2l_localf_prune_insts(xa_air_blk_insts(blk), 0, b, cands)
        return xa_air_h2l_localf_prune(blocks, al_wrap((b + 1)), nb, (c1 if (term is None) else xa_air_h2l_localf_prune_ops(xa_air_term_args(term), b, c1)))

# Prune over one block's instruction operands.
def xa_air_h2l_localf_prune_insts(insts, i, b, cands):
    if (i >= al_len(insts)):
        return cands
    else:
        return xa_air_h2l_localf_prune_insts(insts, al_wrap((i + 1)), b, xa_air_h2l_localf_prune_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, cands))

# Prune over an operand list (nested `blk-ref`/`sw-arm` arguments included).
def xa_air_h2l_localf_prune_ops(ops, b, cands):
    if (ops is None):
        return cands
    else:
        o = head(ops)
        if (not pairp(o)):
            return xa_air_h2l_localf_prune_ops(tail(ops), b, cands)
        elif al_eq(head(o), sym("var")):
            db = xa_sb_get_val(nth(1, o), cands)
            return xa_air_h2l_localf_prune_ops(tail(ops), b, (cands if ((db is None) or al_num_eq(db, b)) else map_del(cands, nth(1, o))))
        elif al_eq(head(o), sym("blk-ref")):
            return xa_air_h2l_localf_prune_ops(xa_append_fast(nth(2, o), tail(ops)), b, cands)
        elif al_eq(head(o), sym("sw-arm")):
            return xa_air_h2l_localf_prune_ops(cons(nth(2, o), tail(ops)), b, cands)
        else:
            return xa_air_h2l_localf_prune_ops(tail(ops), b, cands)

# Union of two `name -> raw` maps (entries of `b` win).
def xa_air_h2l_merge_maps(ks, b, a):
    if (ks is None):
        return a
    else:
        return xa_air_h2l_merge_maps(tail(ks), b, xa_sb_put(head(ks), xa_sb_get_val(head(ks), b), a))

# Map block names to their AIR-H parameter lists (edge positions -> target parameters).
def xa_air_h2l_fp_bparams(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        return xa_air_h2l_fp_bparams(blocks, al_wrap((b + 1)), nb, xa_sb_put(xa_air_blk_name(blk), xa_air_blk_params(blk), acc))

# True when an operand list holds only SSA variables.
def xa_air_h2l_fp_all_vars_p(ops):
    if (ops is None):
        return True
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("var")):
        return xa_air_h2l_fp_all_vars_p(tail(ops))
    else:
        return None

# Every edge passes one variable per parameter. An edge argument is unboxed before its terminator, so a conditional
# edge (`br`/`switch`) loads it even on the untaken path: there, every argument of an `f64` parameter must itself be a
# known `f64` (as edge-based inference proves for a join of f64 arms); an unconditional `jump` may rely on the target
# parameter's own fact.
# local
def xa_air_h2l_fp_edges_ok_p(edges, ps, blocks, kmap):
    if (edges is None):
        return True
    else:
        edge = head(edges)
        args = tail(edge)
        term = xa_air_blk_term(al_vec_ref(blocks, head(edge)))
        return (
            (
                (
                    xa_air_h2l_fp_edges_ok_p(tail(edges), ps, blocks, kmap)
                    if al_truthy((
                        True
                        if al_equal(str(xa_air_term_op(term)), "jump")
                        else xa_air_h2l_fp_args_known_p(args, ps, kmap)
                    ))
                    else None
                )
                if al_truthy(xa_air_h2l_fp_all_vars_p(args))
                else None
            )
            if al_num_eq(xa_list_len(args), xa_list_len(ps))
            else None
        )

# True when every edge argument bound to an `f64`-kind parameter is a known `f64` variable.
def xa_air_h2l_fp_args_known_p(args, ps, kmap):
    if ((args is None) or (ps is None)):
        return True
    elif (al_equal(xa_sb_get_val(nth(0, head(ps)), kmap), "f64") and
        (not al_equal(xa_sb_get_val(xa_air_v_op_arg1(head(args)), kmap), "f64"))):
        return None
    else:
        return xa_air_h2l_fp_args_known_p(tail(args), tail(ps), kmap)

# Add a block's `val` parameters whose kind is `f64` to the candidate set.
def xa_air_h2l_fp_cand_params(ps, kmap, acc):
    if (ps is None):
        return acc
    else:
        p = head(ps)
        return xa_air_h2l_fp_cand_params(tail(ps), kmap, (
            xa_sb_put(nth(0, p), True, acc)
            if (al_equal(str(nth(1, p)), "val") and al_equal(xa_sb_get_val(nth(0, p), kmap), "f64"))
            else acc
        ))

# Candidate parameters of non-entry, non-handler blocks (loop headers, and joins of two or more edges: a block with a
# single incoming edge only renames its argument) that no instruction operand names and whose incoming edges all
# pass one variable per parameter (see `xa-air-h2l-fp-edges-ok-p`).
# local
def xa_air_h2l_fp_cands(blocks, b, nb, emap, irefs, kmap, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        ps = xa_air_blk_params(blk)
        attrs = xa_air_blk_attrs(blk)
        edges = xa_sb_get_val(bname, emap)
        ok = (
            (
                (
                    (
                        (
                            xa_air_h2l_fp_edges_ok_p(edges, ps, blocks, kmap)
                            if (xa_sb_get_val(bname, irefs) is None)
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(attrs, "handler")))
                        else None
                    )
                    if al_truthy(al_or(xa_air_v_has_attr_p(attrs, "loop-header"), lambda: pairp(tail(edges))))
                    else None
                )
                if pairp(edges)
                else None
            )
            if pairp(ps)
            else None
        )
        return xa_air_h2l_fp_cands(blocks, al_wrap((b + 1)), nb, emap, irefs, kmap, (xa_air_h2l_fp_cand_params(ps, kmap, acc) if al_truthy(ok) else acc))

# Mark every candidate variable occurring anywhere in an operand stack (nested `blk-ref`/`sw-arm` included) as bad.
def xa_air_h2l_fp_bad_ops(stk, cands, bad):
    if (stk is None):
        return bad
    else:
        o = head(stk)
        rem = tail(stk)
        if (not pairp(o)):
            return xa_air_h2l_fp_bad_ops(rem, cands, bad)
        elif al_eq(head(o), sym("var")):
            return xa_air_h2l_fp_bad_ops(rem, cands, (xa_sb_put(nth(1, o), True, bad) if al_truthy(xa_sb_has_p(nth(1, o), cands)) else bad))
        elif al_eq(head(o), sym("blk-ref")):
            return xa_air_h2l_fp_bad_ops(xa_append_fast(nth(2, o), rem), cands, bad)
        elif al_eq(head(o), sym("sw-arm")):
            return xa_air_h2l_fp_bad_ops(cons(nth(2, o), rem), cands, bad)
        else:
            return xa_air_h2l_fp_bad_ops(rem, cands, bad)

# A candidate operand of a binary f64 op stays raw only when the other operand is known f64 (else the op's cold
# runtime fallback would need the box).
def xa_air_h2l_fp_bin_opnd(opnd, other, other_orig, cands, kmap, bad):
    if (al_eq(xa_air_v_op_tag(opnd), sym("var")) and
        al_truthy(xa_sb_has_p(xa_air_v_op_arg1(opnd), cands)) and
        (not (al_truthy(xa_air_h2l_op_is_kind_p(other, kmap, "f64")) or
            al_truthy(xa_air_h2l_op_is_kind_p(other_orig, kmap, "f64"))))):
        return xa_sb_put(xa_air_v_op_arg1(opnd), True, bad)
    else:
        return bad

# Scan one block's instructions: candidates are fine as inline f64 consumer operands, bad anywhere else (a refinement
# the H->L substitution collapses is no use; a narrowing one stays an instruction reading the box).
def xa_air_h2l_fp_scan_insts(insts, i, n, subst, valtbl, cands, kmap, bad):
    if (i >= n):
        return bad
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        orig_args = xa_air_inst_args(ins)
        args = xa_air_h2l_subst_ops(orig_args, subst)
        ck = (sym("skip") if (al_equal(op, "h.check") and
            al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap))) else (xa_air_h2l_is_f64_consumer_op_p(op, args, xa_air_inst_dsts(ins), xa_air_inst_attrs(ins), valtbl) if (not al_equal(op, "h.refine")) else (None if al_truthy(xa_air_h2l_refine_narrows_p(orig_args, kmap)) else sym("skip"))))
        nbad = (bad if (al_eq(ck, sym("skip")) or
            al_eq(ck, sym("unbox")) or
            al_eq(ck, sym("sqrt")) or
            al_eq(ck, sym("f64-to-str"))) else (xa_air_h2l_fp_bad_ops([nth(1, args), nth(2, args)], cands, bad) if al_eq(ck, sym("f64-set")) else (xa_air_h2l_fp_bad_ops(xa_air_h2l_f64v_sc_rest(ck, args), cands, bad) if (al_eq(ck, sym("f64-sc1")) or al_eq(ck, sym("f64-sc2"))) else (xa_air_h2l_fp_bin_opnd(nth(2, args), nth(1, args), nth(1, orig_args), cands, kmap, xa_air_h2l_fp_bin_opnd(nth(1, args), nth(2, args), nth(2, orig_args), cands, kmap, bad)) if al_eq(ck, sym("bin")) else xa_air_h2l_fp_bad_ops(args, cands, bad)))))
        return xa_air_h2l_fp_scan_insts(insts, al_wrap((i + 1)), n, subst, valtbl, cands, kmap, nbad)

# Record the edge uses of one `blk-ref`: a candidate passed to a candidate parameter depends on it, to anything
# else it is bad. Returns `(bad . deps)`.
def xa_air_h2l_fp_edge_uses(args, qs, cands, bad, deps):
    if (args is None):
        return cons(bad, deps)
    else:
        a = head(args)
        q = (head(qs) if pairp(qs) else None)
        v = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        if ((v is None) or (not al_truthy(xa_sb_has_p(v, cands)))):
            return xa_air_h2l_fp_edge_uses(tail(args), (tail(qs) if pairp(qs) else None), cands, bad, deps)
        elif (pairp(q) and al_truthy(xa_sb_has_p(nth(0, q), cands))):
            return xa_air_h2l_fp_edge_uses(tail(args), tail(qs), cands, bad, xa_sb_put(v, cons(nth(0, q), xa_sb_get_val(v, deps)), deps))
        else:
            return xa_air_h2l_fp_edge_uses(tail(args), (tail(qs) if pairp(qs) else None), cands, xa_sb_put(v, True, bad), deps)

# Scan terminator operands: edges via `xa-air-h2l-fp-edge-uses`, a lone candidate under `ret` is fine, anything else
# bad. Returns `(bad . deps)`.
def xa_air_h2l_fp_scan_term(ops, cands, bpm, bad, deps):
    if (ops is None):
        return cons(bad, deps)
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            r = xa_air_h2l_fp_edge_uses(nth(2, o), xa_sb_get_val(nth(1, o), bpm), cands, bad, deps)
            return xa_air_h2l_fp_scan_term(tail(ops), cands, bpm, head(r), tail(r))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_h2l_fp_scan_term(cons(nth(2, o), tail(ops)), cands, bpm, bad, deps)
        else:
            return xa_air_h2l_fp_scan_term(tail(ops), cands, bpm, xa_air_h2l_fp_bad_ops([o], cands, bad), deps)

# True for a terminator that leaves the function (`ret`, `tailcall`, `trap`).
def xa_air_h2l_fp_exit_op_p(top):
    return (al_equal(top, "ret") or (al_equal(top, "tailcall") or al_equal(top, "trap")))

# Names of the blocks a terminator's operands branch to (`blk-ref`, also inside `sw-arm`).
def xa_air_h2l_fp_term_succs(ops, acc):
    if (ops is None):
        return acc
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("blk-ref"))):
        return xa_air_h2l_fp_term_succs(tail(ops), cons(nth(1, head(ops)), acc))
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("sw-arm"))):
        return xa_air_h2l_fp_term_succs(cons(nth(2, head(ops)), tail(ops)), acc)
    else:
        return xa_air_h2l_fp_term_succs(tail(ops), acc)

# Successor names of a block (its terminator's branch targets).
def xa_air_h2l_fp_blk_succs(blk):
    term = xa_air_blk_term(blk)
    if (term is None):
        return None
    else:
        return xa_air_h2l_fp_term_succs(xa_air_term_args(term), None)

# One backward pass adding to the final region `er` each block that leaves the function or (unless `exits-only`)
# only branches into `er`. Returns `(er . changed)`.
def xa_air_h2l_fp_er_pass(blocks, b, exits_only, er, changed):
    if (b < 0):
        return cons(er, changed)
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        in_p = (
            (
                al_or(
                    xa_air_h2l_fp_exit_op_p(top),
                    lambda: (
                        (
                            xa_air_h2l_fp_all_in_p(xa_air_h2l_fp_blk_succs(blk), er)
                            if (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch"))
                            else None
                        )
                        if (not al_truthy(exits_only))
                        else None
                    )
                )
                if (not al_truthy(xa_sb_has_p(bname, er)))
                else None
            )
            if (not (term is None))
            else None
        )
        return xa_air_h2l_fp_er_pass(blocks, al_wrap((b - 1)), exits_only, (xa_sb_put(bname, True, er) if al_truthy(in_p) else er), (changed if al_truthy(changed) else in_p))

# Final region: the blocks from which every path leaves the function without re-entering a cycle (least fixpoint of
# `xa-air-h2l-fp-er-pass`), so each runs at most once per call. With instruction-level edges (`irefs`: `h.case` arms)
# the terminators miss successors, so only the exit blocks themselves qualify.
def xa_air_h2l_fp_er(blocks, nb, irefs, er):
    r = xa_air_h2l_fp_er_pass(blocks, al_wrap((nb - 1)), al_bool((al_len(irefs) > 0)), er, None)
    if (al_truthy(tail(r)) and al_num_eq(al_len(irefs), 0)):
        return xa_air_h2l_fp_er(blocks, nb, irefs, head(r))
    else:
        return head(r)

# The final-region blocks reachable from the names of `stk`, as a set.
def xa_air_h2l_fp_er_reach(stk, blocks, bidx, er, seen):
    if (stk is None):
        return seen
    elif (al_truthy(xa_sb_has_p(head(stk), seen)) or
        (not al_truthy(xa_sb_has_p(head(stk), er))) or
        (bidx.get(head(stk)) is None)):
        return xa_air_h2l_fp_er_reach(tail(stk), blocks, bidx, er, seen)
    else:
        return xa_air_h2l_fp_er_reach(xa_rev_prepend(xa_air_h2l_fp_blk_succs(al_vec_ref(blocks, bidx.get(head(stk)))), tail(stk)), blocks, bidx, er, xa_sb_put(head(stk), True, seen))

# Box events of block `b`: the candidates its top re-boxes (`mat`) and the candidate its single-value `ret` returns
# (`r1`). Each event boxes its value afresh when the value's memo is `nil` (its box was elided).
def xa_air_h2l_fp_evs(b, mat, r1):
    ms = xa_sb_get_val(b, mat)
    rv = xa_sb_get_val(b, r1)
    if ((rv is None) or al_truthy(xa_air_h2l_fp_name_in_p(rv, ms))):
        return ms
    else:
        return cons(rv, ms)

# Box events of every block of `bs`, prepended to `acc`.
def xa_air_h2l_fp_evs_of(bs, mat, r1, acc):
    if (bs is None):
        return acc
    else:
        return xa_air_h2l_fp_evs_of(tail(bs), mat, r1, xa_append_fast(xa_air_h2l_fp_evs(head(bs), mat, r1), acc))

# Keep one box per value on every path: resolve each two box events of one path (two of one block, or one of block
# `u` and one of a final-region block `u` reaches; `us` are the event blocks) that may box one elided value. `anc`
# maps each event candidate to its final-region ancestry and `al` holds the loop-region may-alias facts. Returns
# `acc`, `(bad . mbox)`.
def xa_air_h2l_fp_mat_bad(us, mat, r1, anc, al, cands, ercs, blocks, bidx, er, acc):
    if (us is None):
        return acc
    else:
        evs = xa_air_h2l_fp_evs(head(us), mat, r1)
        rs = map_keys(xa_air_h2l_fp_er_reach(xa_air_h2l_fp_blk_succs(al_vec_ref(blocks, bidx.get(head(us)))), blocks, bidx, er, {}))
        return xa_air_h2l_fp_mat_bad(tail(us), mat, r1, anc, al, cands, ercs, blocks, bidx, er, xa_air_h2l_fp_pair_bad(evs, evs, xa_air_h2l_fp_evs_of(rs, mat, r1, None), anc, al, cands, ercs, acc))

# Resolve each event of `ps` against every other event of its block (`evs`) and every event of a later block
# (`later`, where the same candidate counts too).
def xa_air_h2l_fp_pair_bad(ps, evs, later, anc, al, cands, ercs, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_h2l_fp_pair_bad(tail(ps), evs, later, anc, al, cands, ercs, xa_air_h2l_fp_clash_all(head(ps), xa_air_h2l_fp_drop_name(head(ps), evs, later), anc, al, cands, ercs, acc))

# Resolve the events of `p` and of each name of `qs`.
def xa_air_h2l_fp_clash_all(p, qs, anc, al, cands, ercs, acc):
    if (qs is None):
        return acc
    else:
        return xa_air_h2l_fp_clash_all(p, tail(qs), anc, al, cands, ercs, xa_air_h2l_fp_clash(p, head(qs), anc, al, cands, ercs, acc))

# Resolve two box events of `p` and `q`: when `q` is `p` the candidate stays boxed (`bad`, as before), else the
# shared final-region ancestry and the origins of each loop-region alias between an ancestor of each keep their box
# (`xa-air-h2l-fp-resolve`).
def xa_air_h2l_fp_clash(p, q, anc, al, cands, ercs, acc):
    pm = xa_sb_get_val(p, anc)
    ap = ([p] if (pm is None) else map_keys(pm))
    aq = (xa_sb_put(q, True, {}) if (xa_sb_get_val(q, anc) is None) else xa_sb_get_val(q, anc))
    if al_equal(p, q):
        return cons(xa_sb_put(p, True, head(acc)), tail(acc))
    else:
        return xa_air_h2l_fp_al_clash(ap, map_keys(aq), al, cands, ercs, xa_air_h2l_fp_resolve(xa_air_h2l_fp_inter(ap, aq, None), cands, ercs, acc))

# Resolve the origins of each loop-region alias between a name of `us` and a name of `vs`.
def xa_air_h2l_fp_al_clash(us, vs, al, cands, ercs, acc):
    if (us is None):
        return acc
    else:
        return xa_air_h2l_fp_al_clash(tail(us), vs, al, cands, ercs, xa_air_h2l_fp_al_clash1(head(us), vs, al, cands, ercs, acc))

# Resolve the origins of each loop-region alias between `u` and a name of `vs`.
def xa_air_h2l_fp_al_clash1(u, vs, al, cands, ercs, acc):
    if (vs is None):
        return acc
    else:
        os = xa_air_h2l_fp_al_get(al, u, head(vs))
        return xa_air_h2l_fp_al_clash1(u, tail(vs), al, cands, ercs, (acc if (os is None) else xa_air_h2l_fp_resolve(map_keys(os), cands, ercs, acc)))

# Give a box to each possible origin of a shared elided value among `xs`: a box producer keeps its box (`mbox`) and
# a candidate defined outside the final region stays boxed (`bad`); a final-region candidate needs nothing, since
# its own origins are among `xs` and it then carries their box as its memo. `acc` is `(bad . mbox)`.
def xa_air_h2l_fp_resolve(xs, cands, ercs, acc):
    if (xs is None):
        return acc
    elif (not al_truthy(xa_sb_has_p(head(xs), cands))):
        return xa_air_h2l_fp_resolve(tail(xs), cands, ercs, cons(head(acc), xa_sb_put(head(xs), True, tail(acc))))
    elif al_truthy(xa_sb_has_p(head(xs), ercs)):
        return xa_air_h2l_fp_resolve(tail(xs), cands, ercs, acc)
    else:
        return xa_air_h2l_fp_resolve(tail(xs), cands, ercs, cons(xa_sb_put(head(xs), True, head(acc)), tail(acc)))

# The names of `xs` that set `m` holds, prepended to `acc`.
def xa_air_h2l_fp_inter(xs, m, acc):
    if (xs is None):
        return acc
    elif al_truthy(xa_sb_has_p(head(xs), m)):
        return xa_air_h2l_fp_inter(tail(xs), m, cons(head(xs), acc))
    else:
        return xa_air_h2l_fp_inter(tail(xs), m, acc)

# The names of `xs` other than `p`, prepended to `acc`.
def xa_air_h2l_fp_drop_name(p, xs, acc):
    if (xs is None):
        return acc
    elif al_equal(p, head(xs)):
        return xa_air_h2l_fp_drop_name(p, tail(xs), acc)
    else:
        return xa_air_h2l_fp_drop_name(p, tail(xs), cons(head(xs), acc))

# Map each name of `ps` to its ancestor set along the reverse nil-flow edges `rdeps` (itself included).
def xa_air_h2l_fp_anc_map(ps, rdeps, acc):
    if (ps is None):
        return acc
    elif al_truthy(xa_sb_has_p(head(ps), acc)):
        return xa_air_h2l_fp_anc_map(tail(ps), rdeps, acc)
    else:
        return xa_air_h2l_fp_anc_map(tail(ps), rdeps, xa_sb_put(head(ps), xa_air_h2l_fp_anc([head(ps)], rdeps, {}), acc))

# The names reachable from the names of `stk` along `rdeps`, as a set.
def xa_air_h2l_fp_anc(stk, rdeps, seen):
    if (stk is None):
        return seen
    elif al_truthy(xa_sb_has_p(head(stk), seen)):
        return xa_air_h2l_fp_anc(tail(stk), rdeps, seen)
    else:
        return xa_air_h2l_fp_anc(xa_rev_prepend(xa_sb_get_val(head(stk), rdeps), tail(stk)), rdeps, xa_sb_put(head(stk), True, seen))

# Edge records `(src dst args)` of the function: source and target block names and the argument operands after
# `subst`.
def xa_air_h2l_fp_edges(blocks, b, nb, subst, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        return xa_air_h2l_fp_edges(blocks, al_wrap((b + 1)), nb, subst, (
            acc
            if (term is None)
            else xa_air_h2l_fp_edges_ops(xa_air_h2l_subst_ops(xa_air_term_args(term), subst), xa_air_blk_name(blk), acc)
        ))

# Add the edges of a terminator's `blk-ref`/`sw-arm` operands leaving block `sn`.
def xa_air_h2l_fp_edges_ops(ops, sn, acc):
    if (ops is None):
        return acc
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("blk-ref"))):
        return xa_air_h2l_fp_edges_ops(tail(ops), sn, cons([sn, nth(1, head(ops)), nth(2, head(ops))], acc))
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("sw-arm"))):
        return xa_air_h2l_fp_edges_ops(cons(nth(2, head(ops)), tail(ops)), sn, acc)
    else:
        return xa_air_h2l_fp_edges_ops(tail(ops), sn, acc)

# `(param . arg)` pairs of one edge for the target parameters `ps` that are candidates with a variable argument,
# prepended to `acc`.
def xa_air_h2l_fp_edge_pairs(ps, args, cands, acc):
    if ((ps is None) or (args is None)):
        return acc
    else:
        return xa_air_h2l_fp_edge_pairs(tail(ps), tail(args), cands, (
            cons(cons(nth(0, head(ps)), xa_air_v_op_arg1(head(args))), acc)
            if (al_truthy(xa_sb_has_p(nth(0, head(ps)), cands)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")))
            else acc
        ))

# Reverse nil-flow edges into final-region blocks, `q -> (v ...)`: a value `v` that may carry a `nil` memo (`ncap`:
# a candidate or an elidable box producer) passed to candidate parameter `q`, unless the source block re-boxes `v`
# first (it then passes that box as the memo). These blocks run at most once per call, so the edges are exact.
def xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, mat, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        return xa_air_h2l_fp_rdeps(tail(es), bpm, er, cands, ncap, mat, (
            xa_air_h2l_fp_rdeps_pairs(xa_air_h2l_fp_edge_pairs(xa_sb_get_val(nth(1, e), bpm), nth(2, e), cands, None), ncap, xa_sb_get_val(nth(0, e), mat), acc)
            if al_truthy(xa_sb_has_p(nth(1, e), er))
            else acc
        ))

# Add the nil-flow `(param . arg)` pairs of one edge (`rb`: the candidates its source block re-boxes).
def xa_air_h2l_fp_rdeps_pairs(prs, ncap, rb, acc):
    if (prs is None):
        return acc
    elif (al_truthy(xa_sb_has_p(tail(head(prs)), ncap)) and
        (not al_truthy(xa_air_h2l_fp_name_in_p(tail(head(prs)), rb)))):
        return xa_air_h2l_fp_rdeps_pairs(tail(prs), ncap, rb, xa_sb_put(head(head(prs)), cons(tail(head(prs)), xa_sb_get_val(head(head(prs)), acc)), acc))
    else:
        return xa_air_h2l_fp_rdeps_pairs(tail(prs), ncap, rb, acc)

# Origin set recorded for the may-alias fact of `x` and `y` in `al`, or nil.
def xa_air_h2l_fp_al_get(al, x, y):
    return xa_sb_get_val(y, xa_sb_get_val(x, al))

# Add origin set `os` to the symmetric may-alias fact of `x` and `y`; returns `(al . changed)`.
def xa_air_h2l_fp_al_add(al, x, y, os):
    old = xa_air_h2l_fp_al_get(al, x, y)
    nw = xa_air_h2l_fp_set_add(map_keys(os), ({} if (old is None) else old))
    if ((not (old is None)) and al_num_eq(al_len(nw), al_len(old))):
        return cons(al, None)
    else:
        al1 = xa_sb_put(x, xa_sb_put(y, nw, xa_sb_get_val(x, al)), al)
        return cons(xa_sb_put(y, xa_sb_put(x, nw, xa_sb_get_val(y, al1)), al1), True)

# One pass of the loop-region may-alias analysis over the edges `es` into non-final blocks. Values that may carry a
# `nil` memo alias (hold one elided box at once) as follows: two candidate parameters of the target when their edge
# arguments are one value or alias, and a parameter and a value live at the target (defined in a strict dominator,
# `dmap`) when its argument is or aliases that value. A fresh box producer of the loop body aliases nothing older,
# so a parameter shifted into another one (the previous best kept as runner-up) is not an alias. Each fact records
# the origins of the shared box. Returns `(al . changed)`.
def xa_air_h2l_fp_al_pass(es, bpm, er, cands, ncap, dmap, blkidx, idom, al, changed):
    if (es is None):
        return cons(al, changed)
    else:
        tn = nth(1, head(es))
        prs = (
            None
            if al_truthy(xa_sb_has_p(tn, er))
            else xa_air_h2l_fp_edge_pairs(xa_sb_get_val(tn, bpm), nth(2, head(es)), cands, None)
        )
        r = xa_air_h2l_fp_al_edge(prs, prs, ncap, dmap, blkidx.get(tn), idom, al, None)
        return xa_air_h2l_fp_al_pass(tail(es), bpm, er, cands, ncap, dmap, blkidx, idom, head(r), (changed if al_truthy(changed) else tail(r)))

# Apply both alias rules to each `(param . arg)` pair of `ps` (`prs`: all pairs of the edge into block index `ti`).
def xa_air_h2l_fp_al_edge(ps, prs, ncap, dmap, ti, idom, al, changed):
    if (ps is None):
        return cons(al, changed)
    else:
        y = head(head(ps))
        a = tail(head(ps))
        r1 = xa_air_h2l_fp_al_r1(y, a, prs, ncap, al, changed)
        am = xa_sb_get_val(a, head(r1))
        zs = (None if (not al_truthy(xa_sb_has_p(a, ncap))) else ([a] if (am is None) else cons(a, map_keys(am))))
        r2 = xa_air_h2l_fp_al_r2(y, a, zs, prs, dmap, ti, idom, head(r1), tail(r1))
        return xa_air_h2l_fp_al_edge(tail(ps), prs, ncap, dmap, ti, idom, head(r2), tail(r2))

# Rule 1: parameter `y` (argument `a`) aliases each other parameter of the edge whose argument is `a` or aliases it.
def xa_air_h2l_fp_al_r1(y, a, qs, ncap, al, changed):
    if (qs is None):
        return cons(al, changed)
    else:
        a2 = tail(head(qs))
        os = (None if al_equal(y, head(head(qs))) else ((xa_sb_put(a, True, {}) if al_truthy(xa_sb_has_p(a, ncap)) else None) if al_equal(a, a2) else xa_air_h2l_fp_al_get(al, a, a2)))
        r = (cons(al, None) if (os is None) else xa_air_h2l_fp_al_add(al, y, head(head(qs)), os))
        return xa_air_h2l_fp_al_r1(y, a, tail(qs), ncap, head(r), (changed if al_truthy(changed) else tail(r)))

# Rule 2: parameter `y` (argument `a`) aliases each value of `zs` (`a` itself, then the values aliasing it) that is
# live at the target: not one of its parameters (`prs`) and defined in a strict dominator of block index `ti`.
def xa_air_h2l_fp_al_r2(y, a, zs, prs, dmap, ti, idom, al, changed):
    if (zs is None):
        return cons(al, changed)
    else:
        z = head(zs)
        d = xa_sb_get_val(z, dmap)
        os = (None if ((d is None) or
            (ti is None) or
            al_num_eq(d, ti) or
            (not al_truthy(xa_air_v_dom_p(d, ti, idom))) or
            al_truthy(xa_air_h2l_fp_pair_name_p(z, prs))) else (xa_sb_put(a, True, {}) if al_equal(z, a) else xa_air_h2l_fp_al_get(al, a, z)))
        r = (cons(al, None) if (os is None) else xa_air_h2l_fp_al_add(al, y, z, os))
        return xa_air_h2l_fp_al_r2(y, a, tail(zs), prs, dmap, ti, idom, head(r), (changed if al_truthy(changed) else tail(r)))

# True when `z` is the parameter of some `(param . arg)` pair of `prs`.
def xa_air_h2l_fp_pair_name_p(z, prs):
    if (prs is None):
        return None
    elif al_equal(z, head(head(prs))):
        return True
    else:
        return xa_air_h2l_fp_pair_name_p(z, tail(prs))

# The loop-region may-alias facts: `xa-air-h2l-fp-al-pass` iterated to its fixpoint (facts and origins only grow).
def xa_air_h2l_fp_al_fix(es, bpm, er, cands, ncap, dmap, blkidx, idom, al):
    r = xa_air_h2l_fp_al_pass(es, bpm, er, cands, ncap, dmap, blkidx, idom, al, None)
    if al_truthy(tail(r)):
        return xa_air_h2l_fp_al_fix(es, bpm, er, cands, ncap, dmap, blkidx, idom, head(r))
    else:
        return head(r)

# Block index of each candidate parameter, added to `dmap` (which holds the box producers' blocks), and the set of
# candidates whose block is in the final region. Returns `(dmap . ercs)`.
def xa_air_h2l_fp_cand_blks(blocks, b, nb, cands, er, dmap, ercs):
    if (b >= nb):
        return cons(dmap, ercs)
    else:
        blk = al_vec_ref(blocks, b)
        r = xa_air_h2l_fp_cand_blk_ps(xa_air_blk_params(blk), b, xa_sb_has_p(xa_air_blk_name(blk), er), cands, dmap, ercs)
        return xa_air_h2l_fp_cand_blks(blocks, al_wrap((b + 1)), nb, cands, er, head(r), tail(r))

# Record the candidates among one block's parameters `ps` (block index `b`, final region when `in-er`).
def xa_air_h2l_fp_cand_blk_ps(ps, b, in_er, cands, dmap, ercs):
    if (ps is None):
        return cons(dmap, ercs)
    elif al_truthy(xa_sb_has_p(nth(0, head(ps)), cands)):
        return xa_air_h2l_fp_cand_blk_ps(tail(ps), b, in_er, cands, xa_sb_put(nth(0, head(ps)), b, dmap), (xa_sb_put(nth(0, head(ps)), True, ercs) if al_truthy(in_er) else ercs))
    else:
        return xa_air_h2l_fp_cand_blk_ps(tail(ps), b, in_er, cands, dmap, ercs)

# Resolve the box events of the event blocks `us` (`xa-air-h2l-fp-mat-bad`); `pdef` maps each elidable box producer to
# its block. Returns `(bad . mbox)`: `bad` extended with the candidates that stay boxed, and the producers that keep
# their box.
def xa_air_h2l_fp_ev_bad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, cands, pdef, bad):
    es = xa_air_h2l_fp_edges(blocks, 0, nb, subst, None)
    ncap = xa_air_h2l_fp_set_add(map_keys(pdef), xa_air_h2l_fp_set_add(map_keys(cands), {}))
    cb = xa_air_h2l_fp_cand_blks(blocks, 0, nb, cands, er, xa_air_h2l_merge_maps(map_keys(pdef), pdef, {}), {})
    anc = xa_air_h2l_fp_anc_map(xa_air_h2l_fp_evs_of(us, mat, r1, None), xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, mat, {}), {})
    al = xa_air_h2l_fp_al_fix(es, bpm, er, cands, ncap, head(cb), blkidx, nth(2, xa_air_opt_blks_pri(blocks, blkidx)), {})
    return xa_air_h2l_fp_mat_bad(us, mat, r1, anc, al, cands, tail(cb), blocks, blkidx, er, cons(bad, {}))

# True when name `p` occurs in list `xs`.
def xa_air_h2l_fp_name_in_p(p, xs):
    if (xs is None):
        return None
    elif al_equal(p, head(xs)):
        return True
    else:
        return xa_air_h2l_fp_name_in_p(p, tail(xs))

# Scan every block for candidate uses, returning `(bad deps rets mat r1)`: `rets` holds the candidates a single-value
# `ret` returns, `r1` maps each such block to the candidate it returns, and `mat` maps each final-region (`er`) block
# to the candidates it uses boxed. Such a block runs at most once per call, so it re-boxes the raw value there (once,
# reusing the memo) instead of keeping the parameter boxed on every iteration.
def xa_air_h2l_fp_scan_blks(blocks, b, nb, subst, valtbl, cands, kmap, bpm, er, bad, deps, rets, mat, r1):
    if (b >= nb):
        return [bad, deps, rets, mat, r1]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_h2l_subst_ops(xa_air_term_args(term), subst))
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        exit_p = xa_sb_has_p(xa_air_blk_name(blk), er)
        bad1 = xa_air_h2l_fp_scan_insts(insts, 0, al_len(insts), subst, valtbl, cands, kmap, ({} if al_truthy(exit_p) else bad))
        ret1 = (
            al_equal(top, "ret") and
            (
                pairp(targs) and
                (al_bool((tail(targs) is None)) and al_eq(xa_air_v_op_tag(head(targs)), sym("var")))
            )
        )
        rv = (xa_air_v_op_arg1(head(targs)) if al_truthy(ret1) else None)
        r = (cons(bad1, deps) if (term is None) else (cons(bad1, deps) if al_truthy(ret1) else (xa_air_h2l_fp_scan_term(targs, cands, bpm, bad1, deps) if (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch")) else cons(xa_air_h2l_fp_bad_ops(targs, cands, bad1), deps))))
        bm = (head(r) if al_truthy(exit_p) else None)
        return xa_air_h2l_fp_scan_blks(blocks, al_wrap((b + 1)), nb, subst, valtbl, cands, kmap, bpm, er, (bad if al_truthy(exit_p) else head(r)), tail(r), (xa_sb_put(rv, True, rets) if al_truthy(ret1) else rets), (
            mat
            if ((bm is None) or al_num_eq(al_len(bm), 0))
            else xa_sb_put(xa_air_blk_name(blk), map_keys(bm), mat)
        ), (
            xa_sb_put(xa_air_blk_name(blk), rv, r1)
            if (al_truthy(ret1) and al_truthy(xa_sb_has_p(rv, cands)))
            else r1
        ))

# Add every candidate some exit block re-boxes to the set `acc` (those parameters carry a memo).
def xa_air_h2l_fp_mat_cands(ks, mat, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_h2l_fp_mat_cands(tail(ks), mat, xa_air_h2l_fp_set_add(xa_sb_get_val(head(ks), mat), acc))

# Add the names of a list to a set.
def xa_air_h2l_fp_set_add(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_h2l_fp_set_add(tail(xs), xa_sb_put(head(xs), True, acc))

# Candidates that are neither bad nor (transitively) passed to a dropped candidate parameter.
def xa_air_h2l_fp_keep(names, bad, deps, acc):
    if (names is None):
        return acc
    else:
        return xa_air_h2l_fp_keep(tail(names), bad, deps, (acc if al_truthy(xa_sb_has_p(head(names), bad)) else xa_sb_put(head(names), True, acc)))

# Drop every kept candidate with a dependency outside the kept set; returns `(set . changed)`.
def xa_air_h2l_fp_prune(names, deps, keep, changed):
    if (names is None):
        return cons(keep, changed)
    else:
        v = head(names)
        ds = xa_sb_get_val(v, deps)
        ok = xa_air_h2l_fp_all_in_p(ds, keep)
        if (al_truthy(ok) or (not al_truthy(xa_sb_has_p(v, keep)))):
            return xa_air_h2l_fp_prune(tail(names), deps, keep, changed)
        else:
            return xa_air_h2l_fp_prune(tail(names), deps, map_del(keep, v), True)

# True when every name of a list is in set `m`.
def xa_air_h2l_fp_all_in_p(xs, m):
    if (xs is None):
        return True
    elif al_truthy(xa_sb_has_p(head(xs), m)):
        return xa_air_h2l_fp_all_in_p(tail(xs), m)
    else:
        return None

# Iterate `xa-air-h2l-fp-prune` to its fixpoint (each pass removes at least one name, so it terminates).
def xa_air_h2l_fp_prune_fix(deps, keep):
    r = xa_air_h2l_fp_prune(map_keys(keep), deps, keep, None)
    if al_truthy(tail(r)):
        return xa_air_h2l_fp_prune_fix(deps, head(r))
    else:
        return head(r)

# Selected parameters that need a memo: those returned by a `ret`, and (transitively) those passed to one that does.
def xa_air_h2l_fp_memo_fix(names, deps, keep, memo):
    r = xa_air_h2l_fp_memo_pass(names, deps, keep, memo, None)
    if al_truthy(tail(r)):
        return xa_air_h2l_fp_memo_fix(names, deps, keep, head(r))
    else:
        return head(r)

# One propagation pass of `xa-air-h2l-fp-memo-fix`; returns `(memo . changed)`.
def xa_air_h2l_fp_memo_pass(names, deps, keep, memo, changed):
    if (names is None):
        return cons(memo, changed)
    else:
        v = head(names)
        if (al_truthy(xa_sb_has_p(v, memo)) or
            (not al_truthy(xa_sb_has_p(v, keep))) or
            (not al_truthy(xa_air_h2l_fp_any_in_p(xa_sb_get_val(v, deps), memo)))):
            return xa_air_h2l_fp_memo_pass(tail(names), deps, keep, memo, changed)
        else:
            return xa_air_h2l_fp_memo_pass(tail(names), deps, keep, xa_sb_put(v, True, memo), True)

# True when some name of a list is in set `m`.
def xa_air_h2l_fp_any_in_p(xs, m):
    if (xs is None):
        return None
    elif al_truthy(xa_sb_has_p(head(xs), m)):
        return True
    else:
        return xa_air_h2l_fp_any_in_p(tail(xs), m)

# Kept members of a candidate set.
def xa_air_h2l_fp_only_kept(names, keep, acc):
    if (names is None):
        return acc
    else:
        return xa_air_h2l_fp_only_kept(tail(names), keep, (xa_sb_put(head(names), True, acc) if al_truthy(xa_sb_has_p(head(names), keep)) else acc))

# The f64 block parameters to unbox, the subset needing a memo (returned or re-boxed by an exit block), the
# block-parameter index, the exit-block re-box map and the box producers that must keep their box (see
# `xa-air-h2l-fp-mat-bad`; `pdef` maps each elidable producer to its block). Build the index only when at least one
# candidate needs edge-use analysis, and run the box-event analysis only when some block boxes a candidate (`us`).
# local
def xa_air_h2l_fp_select(blocks, nb, blkidx, escan, kmap, subst, valtbl, pdef):
    cands = xa_air_h2l_fp_cands(blocks, 1, nb, head(escan), tail(escan), kmap, {})
    if al_num_eq(al_len(cands), 0):
        return [cands, {}, None, {}, {}]
    else:
        bpm = xa_air_h2l_fp_bparams(blocks, 0, nb, {})
        er = xa_air_h2l_fp_er(blocks, nb, tail(escan), {})
        r = xa_air_h2l_fp_scan_blks(blocks, 0, nb, subst, valtbl, cands, kmap, bpm, er, {}, {}, {}, {}, {})
        deps = nth(1, r)
        mat = nth(3, r)
        r1 = nth(4, r)
        us = map_keys(xa_air_h2l_fp_set_add(map_keys(r1), xa_air_h2l_fp_set_add(map_keys(mat), {})))
        bm = (
            cons(nth(0, r), {})
            if (us is None)
            else xa_air_h2l_fp_ev_bad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, cands, pdef, nth(0, r))
        )
        keep = xa_air_h2l_fp_prune_fix(deps, xa_air_h2l_fp_keep(map_keys(cands), head(bm), deps, {}))
        names = map_keys(keep)
        need = xa_air_h2l_fp_mat_cands(map_keys(mat), mat, nth(2, r))
        return [
            keep,
            xa_air_h2l_fp_memo_fix(names, deps, keep, xa_air_h2l_fp_only_kept(map_keys(need), keep, {})),
            bpm,
            mat,
            tail(bm)
        ]

# Assign fresh raw `f64` names (and memo `val` names where `memo` asks) to each selected parameter: returns
# `((conv . seed) . st)` with `conv`: name -> (raw . memo-or-nil) and `seed`: name -> raw (the `f64-unbox-map` every
# block starts with).
def xa_air_h2l_fp_names(names, memo, conv, seed, st):
    if (names is None):
        return cons(cons(conv, seed), st)
    else:
        rr = xa_air_h2l_fresh_val(st)
        mr = (
            xa_air_h2l_fresh_val(tail(rr))
            if al_truthy(xa_sb_has_p(head(names), memo))
            else cons(None, tail(rr))
        )
        return xa_air_h2l_fp_names(tail(names), memo, xa_sb_put(head(names), cons(head(rr), head(mr)), conv), xa_sb_put(head(names), head(rr), seed), tail(mr))

# Rewrite a block's parameters: each selected one becomes its raw `f64` parameter, and the memo `val` parameters are
# appended in order.
def xa_air_h2l_fp_block_params(ps, conv, pacc, macc):
    if (ps is None):
        return xa_append_fast(reverse(pacc), reverse(macc))
    else:
        p = head(ps)
        c = xa_sb_get_val(nth(0, p), conv)
        if (c is None):
            return xa_air_h2l_fp_block_params(tail(ps), conv, cons(p, pacc), macc)
        else:
            return xa_air_h2l_fp_block_params(tail(ps), conv, cons([head(c), "f64", None], pacc), (macc if (tail(c) is None) else cons([tail(c), "val", None], macc)))

# Raw f64 operand and (when `want-memo`) memo operand for edge argument `a` into a selected parameter: a selected
# parameter forwards its own pair; a value with a live unboxed register passes it (memo `nil` when its box was elided,
# else the box); any other (known f64) value is loaded. Returns `((raw . memo) . st)`.
def xa_air_h2l_fp_edge_arg(a, conv, want_memo, st):
    v = xa_air_v_op_arg1(a)
    c = xa_sb_get_val(v, conv)
    uv = xa_sb_get_val(v, xa_air_h2l_st_f64map(st))
    if (not (c is None)):
        return cons(cons([sym("var"), head(c)], ([sym("var"), tail(c)] if al_truthy(want_memo) else None)), st)
    elif ((not (uv is None)) and al_truthy(xa_sb_has_p(v, xa_air_h2l_st_elidebox(st)))):
        if al_truthy(want_memo):
            nr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], st)
            return cons(cons([sym("var"), uv], [sym("var"), head(nr)]), tail(nr))
        else:
            return cons(cons([sym("var"), uv], None), st)
    elif (not (uv is None)):
        return cons(cons([sym("var"), uv], a), st)
    else:
        lr = xa_air_h2l_emit_fresh("f64", "l.load", [[sym("imm-type"), "f64"], a, [sym("imm-i"), 3]], st)
        return cons(cons([sym("var"), head(lr)], a), tail(lr))

# Rewrite the arguments of one edge into a block with selected parameters (memo arguments appended in order).
# Returns `(args . st)`.
def xa_air_h2l_fp_edge_args(args, qs, conv, racc, macc, st):
    if (args is None):
        return cons(xa_append_fast(reverse(racc), reverse(macc)), st)
    else:
        a = head(args)
        q = (head(qs) if pairp(qs) else None)
        if (pairp(q) and al_truthy(xa_sb_has_p(nth(0, q), conv))):
            wm = al_bool((not (tail(xa_sb_get_val(nth(0, q), conv)) is None)))
            r = xa_air_h2l_fp_edge_arg(a, conv, wm, st)
            return xa_air_h2l_fp_edge_args(tail(args), tail(qs), conv, cons(head(head(r)), racc), (cons(tail(head(r)), macc) if al_truthy(wm) else macc), tail(r))
        else:
            return xa_air_h2l_fp_edge_args(tail(args), (tail(qs) if pairp(qs) else None), conv, cons(a, racc), macc, st)

# Rewrite the `blk-ref`/`sw-arm` operands of a terminator for targets with selected parameters. Returns `(ops . st)`.
def xa_air_h2l_fp_term_ops(ops, conv, bpm, acc, st):
    if (ops is None):
        return cons(reverse(acc), st)
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            r = xa_air_h2l_fp_edge_args(nth(2, o), xa_sb_get_val(nth(1, o), bpm), conv, None, None, st)
            return xa_air_h2l_fp_term_ops(tail(ops), conv, bpm, cons([sym("blk-ref"), nth(1, o), head(r)], acc), tail(r))
        elif (pairp(o) and
            al_eq(head(o), sym("sw-arm")) and
            pairp(nth(2, o)) and
            al_eq(head(nth(2, o)), sym("blk-ref"))):
            b = nth(2, o)
            r = xa_air_h2l_fp_edge_args(nth(2, b), xa_sb_get_val(nth(1, b), bpm), conv, None, None, st)
            return xa_air_h2l_fp_term_ops(tail(ops), conv, bpm, cons([sym("sw-arm"), nth(1, o), [sym("blk-ref"), nth(1, b), head(r)]], acc), tail(r))
        else:
            return xa_air_h2l_fp_term_ops(tail(ops), conv, bpm, cons(o, acc), st)

# Close the current block with a (substituted) terminator, unboxing edges into selected parameters; a `ret` of a
# selected parameter returns its memo box when present and boxes the raw value otherwise.
def xa_air_h2l_fp_close(term, conv, bpm, st):
    top = str(xa_air_term_op(term))
    targs = xa_air_term_args(term)
    src = xa_air_term_src(term)
    tattrs = xa_air_term_attrs(term)
    c = (
        xa_sb_get_val(xa_air_v_op_arg1(head(targs)), conv)
        if (al_equal(top, "ret") and
            pairp(targs) and
            (tail(targs) is None) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("var")))
        else None
    )
    if (not (c is None)):
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), tail(c)]], st)
        cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        brb = xa_air_h2l_fresh_blk(tail(cr))
        brr = xa_air_h2l_fresh_blk(tail(brb))
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brb), None, head(brr), None, src), tail(brr))
        st2 = xa_air_h2l_close_blk(
            xa_air_mk_term("ret", [[sym("var"), tail(c)]], src, tattrs),
            xa_air_h2l_open_blk(head(brr), None, None, st1)
        )
        bxr = xa_air_h2l_box_f64_to(head(c), None, None, None, xa_air_h2l_open_blk(head(brb), None, None, st2))
        return xa_air_h2l_close_blk(xa_air_mk_term("ret", [[sym("var"), head(bxr)]], src, tattrs), tail(bxr))
    elif (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch")):
        r = xa_air_h2l_fp_term_ops(targs, conv, bpm, None, st)
        return xa_air_h2l_close_blk(xa_air_mk_term(xa_air_term_op(term), head(r), src, tattrs), tail(r))
    else:
        return xa_air_h2l_close_blk(term, st)

# Re-box, at the top of an exit block, each unboxed parameter of `ps` it uses boxed (see `xa-air-h2l-fp-mat-one`).
def xa_air_h2l_fp_mat_blk(ps, conv, st):
    if (ps is None):
        return st
    elif al_truthy(xa_sb_has_p(head(ps), conv)):
        return xa_air_h2l_fp_mat_blk(tail(ps), conv, xa_air_h2l_fp_mat_one(head(ps), xa_sb_get_val(head(ps), conv), st))
    else:
        return xa_air_h2l_fp_mat_blk(tail(ps), conv, st)

# Re-box unboxed parameter `p` (`c` = `(raw . memo-or-nil)`) once: its non-nil memo (the original box, keeping its
# identity) or else a fresh box. The block's boxed uses of `p` read the box through the substitution map, and f64
# consumers keep the raw register through `f64-unbox-map`.
def xa_air_h2l_fp_mat_one(p, c, st):
    src = xa_air_h2l_st_src(st)
    r = (
        xa_air_h2l_box_f64_to(head(c), None, None, None, st)
        if (tail(c) is None)
        else (
            lambda wr:
                (
                    lambda cr:
                        (
                            lambda brb:
                                (
                                    lambda brj:
                                        (
                                            lambda jv:
                                                (
                                                    lambda st1:
                                                        (
                                                            lambda bxr:
                                                                (
                                                                    lambda st2:
                                                                        cons(head(jv), xa_air_h2l_open_blk(head(brj), [[head(jv), "val", None]], None, st2))
                                                                )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brj), [head(bxr)], src), tail(bxr)))
                                                        )(xa_air_h2l_box_f64_to(head(c), None, None, None, xa_air_h2l_open_blk(head(brb), None, None, st1)))
                                                )(xa_air_h2l_close_blk(
                                                        xa_air_h2l_br_term(head(cr), head(brb), None, head(brj), [tail(c)], src),
                                                        tail(jv)
                                                    ))
                                        )(xa_air_h2l_fresh_val(tail(brj)))
                                )(xa_air_h2l_fresh_blk(tail(brb)))
                        )(xa_air_h2l_fresh_blk(tail(cr)))
                )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), tail(c)]], st))
    )
    st3 = tail(r)
    st4 = xa_air_h2l_st_set_kinds(
        st3,
        xa_sb_put(head(r), "f64", xa_air_h2l_st_kmap(st3)),
        xa_air_h2l_st_dkmap(st3)
    )
    return xa_air_h2l_st_set_f64map(
        xa_air_h2l_st_set_subst(st4, xa_sb_put(p, head(r), xa_air_h2l_st_subst(st4))),
        xa_sb_put(head(r), head(c), xa_air_h2l_st_f64map(st4))
    )

# Lower all AIR-H instructions in a block's instruction vector sequentially into AIR-L.
def xa_air_h2l_insts_loop(insts, i, n, valtbl, blocks, st):
    if (i >= n):
        return st
    else:
        ins0 = al_vec_ref(insts, i)
        op0 = (ins0[2] if vecp(ins0) else xa_air_inst_op(ins0))
        ins = (
            xa_air_h2l_maybe_fxuse_inst(ins0, insts, i, n, valtbl, blocks, st)
            if (al_equal(op0, "call.rt") or al_eq(op0, sym("call.rt")))
            else ins0
        )
        return xa_air_h2l_insts_loop(insts, al_wrap((i + 1)), n, valtbl, blocks, xa_air_h2l_inst(ins, valtbl, blocks, st))

# Lower every basic block of a function from AIR-H to AIR-L, resetting `f64-unbox-map` per block (to the raw
# registers of unboxed f64 parameters, `fp` = `(conv seed bpm mat)` or nil) and substituting terminator operands. An
# exit block first re-boxes the unboxed parameters it uses boxed (`mat`, see `xa-air-h2l-fp-mat-one`).
def xa_air_h2l_blks_loop(blocks, b, nb, valtbl, fp, up, seed, st):
    if (b >= nb):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        bs = xa_word_u64_blk_setup(
            bname,
            xa_air_blk_params(blk),
            xa_air_blk_attrs(blk),
            b,
            fp,
            up,
            seed,
            valtbl,
            st
        )
        st1 = nth(0, bs)
        bvt = nth(1, bs)
        vs1 = xa_air_h2l_st_vs(st1)
        fz = (None if (vs1 is None) else xa_sb_get_val(b, vs1[7]))
        if (not (fz is None)):
            return xa_air_h2l_blks_loop(blocks, al_wrap((b + 1)), nb, valtbl, fp, up, seed, xa_air_h2l_st_set_subst(
                xa_air_h2l_emit_is_br(fz, xa_air_h2l_vs_leave(b, xa_air_h2l_insts_loop(insts, 0, al_wrap((al_len(insts) - 1)), bvt, blocks, st1))),
                xa_air_h2l_st_subst(st)
            ))
        else:
            return xa_air_h2l_blks_loop_term(blocks, b, nb, valtbl, bvt, fp, up, seed, insts, term, st1, st)

# Value table for one exit block's instructions: each re-boxed parameter's box (its substitute) borrows the
# parameter's own entry (a boxed `val` with its `f64` facts), so type and fact queries on the box still answer.
def xa_air_h2l_fp_mat_vt(ps, subst, valtbl):
    if (ps is None):
        return valtbl
    elif al_truthy(xa_sb_has_p(head(ps), subst)):
        return xa_air_h2l_fp_mat_vt(tail(ps), subst, map_put(valtbl, xa_sb_get_val(head(ps), subst), valtbl.get(head(ps))))
    else:
        return xa_air_h2l_fp_mat_vt(tail(ps), subst, valtbl)

# Lower block `b`'s instructions and its own terminator (the unfused path of `xa-air-h2l-blks-loop`), then continue;
# `bvt` is the value table for this block's instructions (`valtbl` plus any re-boxed parameter).
def xa_air_h2l_blks_loop_term(blocks, b, nb, valtbl, bvt, fp, up, seed, insts, term, st1, st):
    st2 = xa_air_h2l_vs_leave(b, xa_air_h2l_insts_loop(insts, 0, al_len(insts), bvt, blocks, st1))
    sub2 = xa_air_h2l_st_subst(st2)
    nterm = (None if (term is None) else (term if al_num_eq(al_len(sub2), 0) else (
        lambda targs:
            (
                lambda ntargs:
                    (
                        term
                        if al_eq(ntargs, targs)
                        else xa_air_mk_term(xa_air_term_op(term), ntargs, xa_air_term_src(term), xa_air_term_attrs(term))
                    )
            )(xa_air_h2l_subst_ops(targs, sub2))
    )(xa_air_term_args(term))))
    return xa_air_h2l_blks_loop(blocks, al_wrap((b + 1)), nb, valtbl, fp, up, seed, xa_air_h2l_st_set_subst(
        xa_word_u64_close_both(nterm, fp, up, valtbl, blocks, st2),
        xa_air_h2l_st_subst(st)
    ))

# Append all deferred per-function shared cold trap blocks at the end of the lowered function.
def xa_air_h2l_emit_shared_trap_blks(ents, st):
    if (ents is None):
        return st
    else:
        e = head(ents)
        return xa_air_h2l_emit_shared_trap_blks(tail(ents), xa_air_h2l_emit_trap_blk(head(tail(e)), head(e), tail(tail(e)), st))

# Root SSA name of a `var` operand through the refine/check substitution map, else nil.
def xa_air_h2l_vs_root(op, subst):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_air_h2l_resolve_var(xa_air_v_op_arg1(op), subst, 0)
    else:
        return None

# Constant non-negative index `k` of an element-read index operand (a raw `i64` immediate or a constant fixnum).
def xa_air_h2l_vs_const_idx(io, valtbl, blocks):
    is_i64 = al_equal(xa_air_v_op_type(io, valtbl), "i64")
    return xa_air_h2l_const_nonneg_idx(
        io,
        is_i64,
        (None if al_truthy(is_i64) else xa_air_h2l_const_fixnum(io, valtbl, blocks)),
        268435454
    )

# True for the runtime length routines of a vector family whose result is the element count the header stores at
# +3: exactly the quantity `vec-len`/`len` return and every element bounds check compares against.
def xa_air_h2l_vs_tlen_rt_p(cn):
    return (
        al_equal(cn, "rt_b_vec_len") or
        (
            al_equal(cn, "rt_b_f64_vec_len") or
            (
                al_equal(cn, "rt_b_i64_vec_len") or
                (
                    al_equal(cn, "rt_b_f32_vec_len") or
                    (al_equal(cn, "rt_b_i32_vec_len") or al_equal(cn, "rt_b_u8_vec_len"))
                )
            )
        )
    )

# Kind a length routine verifies before returning the count, as the short tag the length keys carry: "gen" for
# polymorphic `len` (which accepts strings, lists and maps and verifies no vector kind at all) and one tag per
# vector family. Nil for anything that is not a length routine. Keys are partitioned by this tag so a length a
# dominating read produced under one kind never stands in for a read that must still verify a different one.
def xa_air_h2l_vs_len_kt(cn):
    if al_equal(cn, "rt_b_len"):
        return "gen"
    elif al_equal(cn, "rt_b_vec_len"):
        return "vec"
    elif al_equal(cn, "rt_b_f64_vec_len"):
        return "f64v"
    elif al_equal(cn, "rt_b_i64_vec_len"):
        return "i64v"
    elif al_equal(cn, "rt_b_f32_vec_len"):
        return "f32v"
    elif al_equal(cn, "rt_b_i32_vec_len"):
        return "i32v"
    elif al_equal(cn, "rt_b_u8_vec_len"):
        return "u8v"
    elif al_equal(cn, "rt_b_string_length"):
        return "str"
    else:
        return None

# Verified kind of a length-read descriptor tag, else nil for the element-read and `h.vec.new` tags. `h.vec.len`
# ("L") verifies the plain vector kind exactly as `rt_b_vec_len` ("Nvec") does, so both carry "vec".
def xa_air_h2l_vs_tag_kt(tag):
    if al_equal(tag, "L"):
        return "vec"
    elif al_equal(tag, "Ngen"):
        return "gen"
    elif al_equal(tag, "Nvec"):
        return "vec"
    elif al_equal(tag, "Nf64v"):
        return "f64v"
    elif al_equal(tag, "Ni64v"):
        return "i64v"
    elif al_equal(tag, "Nf32v"):
        return "f32v"
    elif al_equal(tag, "Ni32v"):
        return "i32v"
    elif al_equal(tag, "Nu8v"):
        return "u8v"
    elif al_equal(tag, "Nstr"):
        return "str"
    else:
        return None

# Kind tags of the typed length families, in key order: the facts a polymorphic `len` may soundly reuse, since
# each one was established by a routine that proved its container kind before returning the element/byte count.
def xa_air_h2l_vs_kind_tags():
    return ["vec", "f64v", "i64v", "f32v", "i32v", "u8v", "str"]

# True for the runtime element-read routines of a typed vector: a completed read proves the stored count
# exceeds the index (unlike `rt_b_at` on a list, which yields nil past the end).
def xa_air_h2l_vs_tref_rt_p(cn):
    return (
        al_equal(cn, "rt_b_f64_vec_ref") or
        (
            al_equal(cn, "rt_b_i64_vec_ref") or
            (
                al_equal(cn, "rt_b_f32_vec_ref") or
                (al_equal(cn, "rt_b_i32_vec_ref") or al_equal(cn, "rt_b_u8_vec_ref"))
            )
        )
    )

# Constant negative index `k` (`-1` = last element) of an element-read index operand, else nil. Only `vec-ref`
# and the typed `*-vec-ref` routines resolve a negative index against the length, so only they use this.
def xa_air_h2l_vs_neg_idx(io, valtbl, blocks):
    is_i64 = al_equal(xa_air_v_op_type(io, valtbl), "i64")
    k = (xa_air_v_op_arg1(io) if (al_truthy(is_i64) and al_eq(xa_air_v_op_tag(io), sym("imm-i"))) else (None if al_truthy(is_i64) else (lambda c: (tail(c) if pairp(c) else None))(xa_air_h2l_const_fixnum(io, valtbl, blocks))))
    if (numberp(k) and (f64p(k) is None) and (k < 0) and (k > -268435454)):
        return k
    else:
        return None

# Vector-read descriptor `(tag root k)` of a single-destination AIR-H instruction: "L" `h.vec.len`, "N<kind>" a
# length routine tagged with the kind it verifies ("Ngen" polymorphic `rt_b_len`, "Nvec", "Nf64v", "Ni64v",
# "Nf32v", "Ni32v", "Nu8v"), "R" constant-index `h.vec.ref`, "A" constant-index `rt_b_at`, "T" constant-index
# typed `rt_b_*_vec_ref`, "G" negative constant-index `vec-ref` / typed `*-vec-ref`, "V" `h.vec.new`
# (root = its result, k = its length).
def xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks):
    if (not (al_equal(op, "call.rt") or
        al_equal(op, "h.str.len") or
        al_truthy(string_eq_at(op, 0, "h.vec.")))):
        return None
    else:
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        if ((not pairp(dsts)) or pairp(tail(dsts)) or (not al_equal(xa_air_v_dst_type(head(dsts)), "val"))):
            return None
        elif al_equal(op, "h.vec.len"):
            r = (xa_air_h2l_vs_root(head(args), subst) if pairp(args) else None)
            if (r is None):
                return None
            else:
                return ["L", r, None]
        elif al_equal(op, "h.str.len"):
            r = (xa_air_h2l_vs_root(head(args), subst) if pairp(args) else None)
            if (r is None):
                return None
            else:
                return ["Nstr", r, None]
        elif al_equal(op, "h.vec.ref"):
            if (pairp(args) and pairp(tail(args))):
                r = xa_air_h2l_vs_root(head(args), subst)
                k = xa_air_h2l_vs_const_idx(nth(1, args), valtbl, blocks)
                if (r is None):
                    return None
                elif (not (k is None)):
                    return ["R", r, k]
                else:
                    nk = xa_air_h2l_vs_neg_idx(nth(1, args), valtbl, blocks)
                    if (nk is None):
                        return None
                    else:
                        return ["G", r, nk]
            else:
                return None
        elif al_equal(op, "h.vec.new"):
            return ["V", head(head(dsts)), xa_list_len(args)]
        elif (al_equal(op, "call.rt") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            cn = str(xa_air_v_op_arg1(head(args)))
            if ((not (xa_air_h2l_vs_len_kt(cn) is None)) and al_num_eq(xa_list_len(args), 2)):
                r = xa_air_h2l_vs_root(nth(1, args), subst)
                if (r is None):
                    return None
                else:
                    return [("N" + xa_air_h2l_vs_len_kt(cn)), r, None]
            elif (al_equal(cn, "rt_b_at") and al_num_eq(xa_list_len(args), 3)):
                r = xa_air_h2l_vs_root(nth(1, args), subst)
                k = xa_air_h2l_vs_const_idx(nth(2, args), valtbl, blocks)
                if ((r is None) or (k is None)):
                    return None
                else:
                    return ["A", r, k]
            elif (al_truthy(xa_air_h2l_vs_tref_rt_p(cn)) and al_num_eq(xa_list_len(args), 3)):
                r = xa_air_h2l_vs_root(nth(1, args), subst)
                k = xa_air_h2l_vs_const_idx(nth(2, args), valtbl, blocks)
                if (r is None):
                    return None
                elif (not (k is None)):
                    return ["T", r, k]
                else:
                    nk = xa_air_h2l_vs_neg_idx(nth(2, args), valtbl, blocks)
                    if (nk is None):
                        return None
                    else:
                        return ["G", r, nk]
            else:
                return None
        else:
            return None

# In-place FBIP updates disable vector read reuse, but not length facts or header-subtag checks.
def xa_air_h2l_vs_fbip_p(op, args):
    return al_or(
        (string_eq_at(op, al_wrap((al_len(op) - 6)), ".reuse") if (al_len(op) >= 6) else None),
        lambda: (
            (
                (
                    string_eq_at(str(xa_air_v_op_arg1(head(args))), 0, "rt_fbip_")
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
    )

# Read-key string of descriptor tag `tag` on `root` (with constant index `k` for element reads).
def xa_air_h2l_vs_key(tag, root, k):
    if (k is None):
        return xa_cat3(tag, "|", root)
    else:
        return xa_cat5(tag, "|", root, "|", str(k))

# Defining AIR-H instruction of SSA value `vn` (via the value table), or nil for parameters and unknown values.
def xa_air_h2l_vs_def_inst(vn, valtbl, blocks):
    ve = xa_air_v_val_entry(vn, valtbl)
    if (not pairp(ve)):
        return None
    else:
        t3 = tail(tail(tail(ve)))
        vb = head(t3)
        vi = head(tail(t3))
        if ((not numberp(vb)) or (not numberp(vi)) or (vb < 0) or (vi < 0) or (vb >= al_len(blocks))):
            return None
        else:
            insts = xa_air_blk_insts(al_vec_ref(blocks, vb))
            if (vi >= al_len(insts)):
                return None
            else:
                return al_vec_ref(insts, vi)

# Relation of a comparison opcode on fixnums as 'ge/'gt/'le/'lt/'eq, else nil.
def xa_air_h2l_vs_rel(op):
    if (al_equal(op, "h.fx.ge") or al_equal(op, "h.ge")):
        return sym("ge")
    elif (al_equal(op, "h.fx.gt") or al_equal(op, "h.gt")):
        return sym("gt")
    elif (al_equal(op, "h.fx.le") or al_equal(op, "h.le")):
        return sym("le")
    elif (al_equal(op, "h.fx.lt") or al_equal(op, "h.lt")):
        return sym("lt")
    elif (al_equal(op, "h.fx.eq") or al_equal(op, "h.num.eq") or al_equal(op, "h.eq")):
        return sym("eq")
    else:
        return None

# Relation with its operands swapped.
def xa_air_h2l_vs_flip(rel):
    if al_eq(rel, sym("ge")):
        return sym("le")
    elif al_eq(rel, sym("gt")):
        return sym("lt")
    elif al_eq(rel, sym("le")):
        return sym("ge")
    elif al_eq(rel, sym("lt")):
        return sym("gt")
    else:
        return rel

# Raise the proven minimum length of `root` in `ml` to `n` (bounds below 1 prove nothing).
def xa_air_h2l_vs_raise(root, n, ml):
    old = xa_sb_get_val(root, ml)
    if ((n < 1) or ((not (old is None)) and (old >= n))):
        return ml
    else:
        return xa_sb_put(root, n, ml)

# Key of the exact-length fact of `root` under verified kind `kt` in the length-fact map (`E|<kt>|<root>`): the
# length read of `root` on this edge is exactly `N`, not merely at least `N`, and the routine that proved it
# verified kind `kt`. Partitioning by kind keeps a fact a polymorphic `len` (or one vector family) established
# from folding a read that must still verify a different kind. `P|` and `A|` (`at` reads) share the same map.
def xa_air_h2l_vs_exact_key(root, kt):
    return xa_cat4("E|", kt, "|", root)

# Record `length(root) == n` as verified under kind `kt` (a `len == N` branch edge, or the exact size of an
# `h.vec.new`). A later contradictory fact of the same kind simply replaces this one: it dominates, and two
# different exact lengths of one value make the code holding both unreachable.
def xa_air_h2l_vs_set_exact(root, kt, n, ml):
    if ((root is None) or (kt is None) or (n < 0)):
        return ml
    else:
        return xa_sb_put(xa_air_h2l_vs_exact_key(root, kt), n, ml)

# Exact length proven for `root` under verified kind `kt`, else nil.
def xa_air_h2l_vs_exact_get(root, kt, ml):
    if ((root is None) or (kt is None)):
        return None
    else:
        return xa_sb_get_val(xa_air_h2l_vs_exact_key(root, kt), ml)

# Exact length proven for `root` under any kind in `kts`, else nil. Only a read whose own verification is implied
# by the fact's kind may use this: a fact of any vector family proves both the kind and the element count a
# polymorphic `len` would return, and every negative constant index resolves against that same count once the
# read's own kind check has passed.
def xa_air_h2l_vs_exact_any(root, kts, ml):
    if ((root is None) or (kts is None)):
        return None
    else:
        v = xa_air_h2l_vs_exact_get(root, head(kts), ml)
        if (v is None):
            return xa_air_h2l_vs_exact_any(root, tail(kts), ml)
        else:
            return v

# Exact length of `root` proven under any kind: the polymorphic fact first, then each vector family's. Only a read
# whose own verification the fact's kind implies may use it: every family's fact proves both the kind and the
# element count `len` returns, and a negative constant index resolves against that count once the read's own kind
# check has passed.
def xa_air_h2l_vs_exact_any_kind(root, ml):
    g = xa_air_h2l_vs_exact_get(root, "gen", ml)
    if (g is None):
        return xa_air_h2l_vs_exact_any(root, xa_air_h2l_vs_kind_tags(), ml)
    else:
        return g

# Minimum length implied by `len REL k` having truth value `truth` (nil when it bounds nothing from below).
def xa_air_h2l_vs_bound(rel, truth, k):
    if (al_truthy(truth) and (al_eq(rel, sym("ge")) or al_eq(rel, sym("eq")))):
        return k
    elif (al_truthy(truth) and al_eq(rel, sym("gt"))):
        return al_wrap((k + 1))
    elif ((not al_truthy(truth)) and al_eq(rel, sym("lt"))):
        return k
    elif ((not al_truthy(truth)) and al_eq(rel, sym("le"))):
        return al_wrap((k + 1))
    else:
        return None

# Add the length facts of branch condition `c-op` taking value `truth`: a comparison of a length read (`lenof` maps
# length-read results to `(root . kind)`, the value read and the kind that read verified) with a fixnum constant
# raises the minimum length, and a true `len == N` edge also pins the exact length under that kind (which folds
# later length reads verifying the same kind, and proves constant indices in bounds).
def xa_air_h2l_vs_cond_fact(c_op, truth, valtbl, blocks, lenof, ml):
    ins = (
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks)
        if al_eq(xa_air_v_op_tag(c_op), sym("var"))
        else None
    )
    if (ins is None):
        return ml
    else:
        rel = xa_air_h2l_vs_rel(str(xa_air_inst_op(ins)))
        args = xa_air_inst_args(ins)
        if ((rel is None) or (not al_num_eq(xa_list_len(args), 2))):
            return ml
        else:
            a = nth(0, args)
            b = nth(1, args)
            ra = (xa_sb_get_val(xa_air_v_op_arg1(a), lenof) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
            rb = (xa_sb_get_val(xa_air_v_op_arg1(b), lenof) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
            kb = (None if (ra is None) else xa_air_h2l_const_fixnum(b, valtbl, blocks))
            ka = (None if ((not (ra is None)) or (rb is None)) else xa_air_h2l_const_fixnum(a, valtbl, blocks))
            rp = (rb if (kb is None) else ra)
            root = (None if (rp is None) else head(rp))
            kt = (None if (rp is None) else tail(rp))
            rel2 = (xa_air_h2l_vs_flip(rel) if (kb is None) else rel)
            kc = (ka if (kb is None) else kb)
            k = (None if (kc is None) else tail(kc))
            n = (None if (k is None) else xa_air_h2l_vs_bound(rel2, truth, k))
            ml1 = (ml if ((n is None) or (root is None)) else xa_air_h2l_vs_raise(root, n, ml))
            if (al_truthy(truth) and al_eq(rel2, sym("eq")) and (not (k is None)) and (k >= 0)):
                return xa_air_h2l_vs_set_exact(root, kt, k, ml1)
            else:
                return ml1

# Length facts on entry to block `b` from its single predecessor `p`'s `br` terminator: the constant length bounds of
# `xa-air-h2l-vs-cond-fact`, then the relational facts of `xa-air-h2l-bce-cond-fact`.
def xa_air_h2l_vs_edge_fact(p, b, blocks, subst, valtbl, lenof, ml):
    term = xa_air_blk_term(al_vec_ref(blocks, p))
    targs = (None if (term is None) else xa_air_term_args(term))
    if ((term is None) or
        (not al_equal(str(xa_air_term_op(term)), "br")) or
        (not al_num_eq(xa_list_len(targs), 3)) or
        (not al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))):
        return ml
    else:
        bname = xa_air_blk_name(al_vec_ref(blocks, b))
        tn = nth(1, nth(1, targs))
        fname = nth(1, nth(2, targs))
        truth = (True if (al_equal(tn, bname) and (not al_equal(fname, bname))) else (sym("f") if (al_equal(fname, bname) and (not al_equal(tn, bname))) else None))
        if (truth is None):
            return ml
        else:
            tv = al_eq(truth, True)
            return xa_air_h2l_bce_cond_fact(nth(0, targs), tv, subst, valtbl, blocks, lenof, xa_air_h2l_vs_cond_fact(nth(0, targs), tv, valtbl, blocks, lenof, ml))

# Truth of comparison `ins` (a length read against a fixnum constant, either operand order) implied by the proven
# minimum lengths `ml` (lengths are never negative): 't, 'f, or nil when undecided. Only plain `ml` keys count: the
# `A|` keys that `at` reads raise do not bound list lengths (`at` past a list's end yields nil).
def xa_air_h2l_vs_cmp_truth(op, ins, valtbl, blocks, lenof, ml):
    rel = xa_air_h2l_vs_rel(op)
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if ((rel is None) or
        (not al_num_eq(xa_list_len(args), 2)) or
        (not pairp(dsts)) or
        pairp(tail(dsts)) or
        (not al_equal(xa_air_v_dst_type(head(dsts)), "b1"))):
        return None
    else:
        a = nth(0, args)
        b = nth(1, args)
        ra = (xa_sb_get_val(xa_air_v_op_arg1(a), lenof) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        rb = (
            xa_sb_get_val(xa_air_v_op_arg1(b), lenof)
            if ((ra is None) and al_eq(xa_air_v_op_tag(b), sym("var")))
            else None
        )
        kc = (xa_air_h2l_const_fixnum(b, valtbl, blocks) if (not (ra is None)) else (xa_air_h2l_const_fixnum(a, valtbl, blocks) if (not (rb is None)) else None))
        if (kc is None):
            return None
        else:
            r = (xa_air_h2l_vs_flip(rel) if (ra is None) else rel)
            m0 = xa_sb_get_val(head((rb if (ra is None) else ra)), ml)
            m = (0 if (m0 is None) else m0)
            k = tail(kc)
            if (al_eq(r, sym("ge")) and (m >= k)):
                return True
            elif (al_eq(r, sym("gt")) and (m > k)):
                return True
            elif (al_eq(r, sym("lt")) and (m >= k)):
                return sym("f")
            elif (al_eq(r, sym("le")) and (m > k)):
                return sym("f")
            elif (al_eq(r, sym("eq")) and (m > k)):
                return sym("f")
            else:
                return None

# Extract the `var` operand when `c-op` is `l.eq (l.and (l.load i64 v -5) 248) 104`, proving `v` is a plain
# tag-5 boxed vector (subtag 104); returns its resolved root name or nil.
def xa_air_h2l_vs_plain_cond_root(c_op, subst, valtbl, blocks):
    cins = (
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks)
        if al_eq(xa_air_v_op_tag(c_op), sym("var"))
        else None
    )
    if ((cins is None) or
        (not al_equal(str(xa_air_inst_op(cins)), "l.eq")) or
        (not al_num_eq(xa_list_len(xa_air_inst_args(cins)), 2))):
        return None
    else:
        ca = xa_air_inst_args(cins)
        sub_op = (nth(0, ca) if (al_eq(xa_air_v_op_tag(nth(1, ca)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, ca)), 104)) else (nth(1, ca) if (al_eq(xa_air_v_op_tag(nth(0, ca)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(0, ca)), 104)) else None))
        sins = (
            xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(sub_op), valtbl, blocks)
            if ((not (sub_op is None)) and al_eq(xa_air_v_op_tag(sub_op), sym("var")))
            else None
        )
        if ((sins is None) or
            (not al_equal(str(xa_air_inst_op(sins)), "l.and")) or
            (not al_num_eq(xa_list_len(xa_air_inst_args(sins)), 2))):
            return None
        else:
            sa = xa_air_inst_args(sins)
            hdr_op = (nth(0, sa) if (al_eq(xa_air_v_op_tag(nth(1, sa)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, sa)), 248)) else (nth(1, sa) if (al_eq(xa_air_v_op_tag(nth(0, sa)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(0, sa)), 248)) else None))
            hins = (
                xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(hdr_op), valtbl, blocks)
                if ((not (hdr_op is None)) and al_eq(xa_air_v_op_tag(hdr_op), sym("var")))
                else None
            )
            if ((not (hins is None)) and
                al_equal(str(xa_air_inst_op(hins)), "l.load") and
                al_num_eq(xa_list_len(xa_air_inst_args(hins)), 3) and
                al_truthy((
                    lambda ha:
                        (
                            al_eq(xa_air_v_op_tag(nth(0, ha)), sym("imm-type")) and
                            (
                                al_equal(str(xa_air_v_op_arg1(nth(0, ha))), "i64") and
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, ha)), sym("imm-i")) and
                                    al_equal(xa_air_v_op_arg1(nth(2, ha)), -5)
                                )
                            )
                        )
                )(xa_air_inst_args(hins)))):
                return xa_air_h2l_vs_root(nth(1, xa_air_inst_args(hins)), subst)
            else:
                return None

# Plain-vector (`subtag 104`) edge facts on entry to block `b` from its single predecessor `p`'s `br` terminator.
def xa_air_h2l_vs_edge_plain(p, b, blocks, subst, valtbl, plain):
    term = xa_air_blk_term(al_vec_ref(blocks, p))
    targs = (None if (term is None) else xa_air_term_args(term))
    if ((term is None) or
        (not al_equal(str(xa_air_term_op(term)), "br")) or
        (not al_num_eq(xa_list_len(targs), 3)) or
        (not al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))):
        return plain
    else:
        bname = xa_air_blk_name(al_vec_ref(blocks, b))
        tn = nth(1, nth(1, targs))
        fname = nth(1, nth(2, targs))
        if (al_equal(tn, bname) and (not al_equal(fname, bname))):
            pr = xa_air_h2l_vs_plain_cond_root(nth(0, targs), subst, valtbl, blocks)
            if (pr is None):
                return plain
            else:
                return xa_sb_put(pr, True, plain)
        else:
            return plain

# Extract vector root for dynamic-index `h.vec.ref` / `rt_b_at` (for recording plain-vec reads).
def xa_air_h2l_vs_dyn_vec_root(ins, subst):
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if ((not pairp(dsts)) or pairp(tail(dsts)) or (not al_equal(xa_air_v_dst_type(head(dsts)), "val"))):
        return None
    elif (al_equal(op, "h.vec.ref") and pairp(args)):
        return xa_air_h2l_vs_root(head(args), subst)
    elif (al_equal(op, "call.rt") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_equal(str(xa_air_v_op_arg1(head(args))), "rt_b_at")):
        return xa_air_h2l_vs_root(nth(1, args), subst)
    else:
        return None

# Collect resolved SSA variable names of `h.vec.new` arguments (<= 12 elements, all `'var`), or nil.
def xa_air_h2l_vs_vn_args(args, subst, cse, acc):
    if (args is None):
        return xa_air_list_to_vec(reverse(acc))
    elif (not al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        return None
    else:
        r0 = xa_air_h2l_resolve_var(xa_air_v_op_arg1(head(args)), subst, 0)
        r1 = xa_air_h2l_resolve_var(r0, cse, 0)
        return xa_air_h2l_vs_vn_args(tail(args), subst, cse, cons(r1, acc))

# Recognize `(l.load (imm-type "val") v (imm-i off))` at a plain-vector element slot (`off = 11 + 8*k`, `k >= 0`),
# returning `(root . k)` or nil.
def xa_air_h2l_vs_vload_slot(ins, subst):
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    if (al_equal(op, "l.load") and
        pairp(dsts) and
        (tail(dsts) is None) and
        al_equal(xa_air_v_dst_type(head(dsts)), "val") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, args))), "val") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))):
        off = xa_air_v_op_arg1(nth(2, args))
        if (numberp(off) and (not f64p(off)) and (off >= 11) and al_num_eq((al_wrap((off - 11)) & 7), 0)):
            return cons(xa_air_h2l_vs_root(nth(1, args), subst), (al_wrap((off - 11)) >> 3))
        else:
            return None
    else:
        return None

# True when a call, raw write, volatile read or fence invalidates heap-vector forwarding.
def xa_air_h2l_vs_call_clobbers_p(ins):
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    if (al_equal(op, "call") or
        al_equal(op, "call.clo") or
        al_equal(op, "call.u") or
        al_equal(op, "h.mv.call") or
        al_equal(op, "l.store") or
        al_equal(op, "l.storex") or
        al_equal(op, "l.store.rel") or
        al_equal(op, "l.store.sc") or
        al_equal(op, "l.store.wb") or
        al_equal(op, "l.store.vol") or
        al_equal(op, "l.load.vol") or
        al_equal(op, "l.fence")):
        return True
    elif al_equal(op, "call.rt"):
        args = xa_air_inst_args(ins)
        cn = (
            str(xa_air_v_op_arg1(head(args)))
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else ""
        )
        return al_bool((not (al_equal(cn, "rt_b_at") or
            al_equal(cn, "rt_b_len") or
            al_equal(cn, "rt_b_vec_len") or
            al_equal(cn, "rt_b_vec_ref") or
            al_equal(cn, "rt_b_string_length") or
            al_equal(cn, "rt_b_char_code_at"))))
    else:
        return None

# Look up an intra-block forwarded element variable from `vne` (`root -> elem-vec`) for slot `k`, else nil.
def xa_air_h2l_vs_vne_get(root, k, vne):
    if (al_num_eq(al_len(vne), 0) or (root is None) or (k is None) or (k < 0)):
        return None
    else:
        ev = xa_sb_get_val(root, vne)
        if ((not (ev is None)) and (k < al_len(ev))):
            return al_vec_ref(ev, k)
        else:
            return None

# Walk one block's instructions with the reads available (`avail`: key -> result), length bounds (`ml`),
# proven plain-vector (`subtag 104`) set (`plain`), and intra-block `h.vec.new` elements (`vne`).
# `acc` is `(vec cse inb lenof cmpk plain-insts)`. Returns `((list avail ml plain) . acc)`.
# True when element read `tag` on `root` may stand in for a dominated identical read: never for `at` ("A": each read
# of a packed float or wide i64 element boxes afresh), and for `h.vec.ref` ("R") only on a vector this function built
# with `h.vec.new` (marked `P|root` in `ml`: its slots hold values, whereas a raw f64 struct field boxes afresh).
def xa_air_h2l_vs_reuse_p(tag, root, ml):
    return (al_equal(tag, "R") and al_bool((not (xa_sb_get_val(("P|" + root), ml) is None))))

# Result of a dominating length read of `root` that a polymorphic `len` read may stand down for: any typed
# family's read, which verified its kind and returned the same element count `len` would. The reverse never
# holds, so a typed read only ever reuses its own kind's key.
def xa_air_h2l_vs_gen_prev(root, kts, avail):
    if (kts is None):
        return None
    else:
        v = xa_sb_get_val(xa_air_h2l_vs_key(("N" + head(kts)), root, None), avail)
        if (v is None):
            return xa_air_h2l_vs_gen_prev(root, tail(kts), avail)
        else:
            return v

# Walk block instructions in order, recording verified vector shapes and redundant reads.
def xa_air_h2l_vs_insts(insts, i, n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, acc):
    if (i >= n):
        return cons([avail, ml, plain], acc)
    else:
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        op0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
        op = (op0 if stringp(op0) else str(op0))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        d = (
            xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks)
            if ((al_num_eq(c0, 99) and al_equal(op, "call.rt")) or
                (al_num_eq(c0, 104) and
                    (al_len(op) >= 6) and
                    (al_truthy(string_eq_at(op, 0, "h.vec.")) or al_equal(op, "h.str.len"))))
            else None
        )
        if (d is None):
            vl = (xa_air_h2l_vs_vload_slot(ins, subst) if (al_truthy(cse_ok) and (al_len(vne) > 0)) else None)
            fwd = (None if (vl is None) else xa_air_h2l_vs_vne_get(head(vl), tail(vl), vne))
            if (not (fwd is None)):
                dsts = (ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins))
                return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, [xa_sb_put(head(head(dsts)), fwd, acc[0]), acc[1], acc[2], acc[3], acc[4], acc[5], acc[6]])
            else:
                lenof = acc[2]
                ct = (
                    None
                    if al_num_eq(al_len(lenof), 0)
                    else xa_air_h2l_vs_cmp_truth(op, ins, valtbl, blocks, lenof, ml)
                )
                is_hc = (al_bool(al_num_eq(c0, 104)) and al_equal(op, "h.const"))
                is_const_vec = (
                    (
                        lambda dsts, args:
                            (
                                pairp(dsts) and
                                (
                                    al_bool((tail(dsts) is None)) and
                                    (
                                        pairp(args) and
                                        (
                                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) and
                                            al_equal(xa_sb_get_val(str(xa_air_v_op_arg1(head(args))), data_map), "vec")
                                        )
                                    )
                                )
                            )
                    )((ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins)), (ins[3] if al_truthy(isv) else xa_air_inst_args(ins)))
                    if al_truthy(is_hc)
                    else None
                )
                nplain = (
                    xa_sb_put(head(head((ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins)))), True, plain)
                    if al_truthy(is_const_vec)
                    else plain
                )
                nvne = ({} if ((al_len(vne) > 0) and al_truthy(xa_air_h2l_vs_call_clobbers_p(ins))) else vne)
                dr = (None if al_num_eq(al_len(nplain), 0) else xa_air_h2l_vs_dyn_vec_root(ins, subst))
                pi = (
                    xa_sb_put(head(head((ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins)))), True, acc[4])
                    if ((not (dr is None)) and al_truthy(xa_sb_has_p(dr, nplain)))
                    else acc[4]
                )
                nacc = (
                    acc
                    if ((ct is None) and al_eq(pi, acc[4]))
                    else [
                        acc[0],
                        acc[1],
                        acc[2],
                        (
                            acc[3]
                            if (ct is None)
                            else xa_sb_put(head(head((ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins)))), ct, acc[3])
                        ),
                        pi,
                        acc[5],
                        acc[6]
                    ]
                )
                if (al_num_eq(c0, 104) and (al_equal(op, "h.fx.add") or al_equal(op, "h.add"))):
                    ml1 = xa_air_wproof_lin_add_off(
                        op,
                        ins,
                        subst,
                        valtbl,
                        blocks,
                        xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml)
                    )
                    return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml1, nplain, nvne, nacc)
                elif ((al_num_eq(c0, 104) and (al_equal(op, "h.vec.ref") or al_equal(op, "h.str.byte"))) or
                    (al_num_eq(c0, 99) and al_equal(op, "call.rt"))):
                    vr = xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks)
                    nacc2 = (
                        vec_set(
                            nacc,
                            1,
                            xa_sb_put(head(head((ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins)))), True, nacc[1])
                        )
                        if ((not (vr is None)) and al_truthy(xa_air_h2l_bce_inb_p(head(vr), tail(vr), ml)))
                        else nacc
                    )
                    return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, nplain, nvne, nacc2)
                else:
                    return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, nplain, nvne, nacc)
        else:
            tag = nth(0, d)
            root = nth(1, d)
            k = nth(2, d)
            kt = xa_air_h2l_vs_tag_kt(tag)
            dst = head(head(xa_air_inst_dsts(ins)))
            key = xa_air_h2l_vs_key(tag, root, k)
            fwd = (
                xa_air_h2l_vs_vne_get(root, k, vne)
                if (al_truthy(cse_ok) and (al_equal(tag, "R") or al_equal(tag, "A")))
                else None
            )
            prev = (fwd if (not (fwd is None)) else (None if ((not al_truthy(cse_ok)) or
                al_equal(tag, "V") or
                al_equal(tag, "A") or
                al_equal(tag, "T") or
                al_equal(tag, "G") or
                (al_equal(tag, "R") and (not al_truthy(xa_air_h2l_vs_reuse_p(tag, root, ml))))) else (xa_sb_get_val(key, avail) if (not (xa_sb_get_val(key, avail) is None)) else (xa_air_h2l_vs_gen_prev(root, xa_air_h2l_vs_kind_tags(), avail) if al_equal(tag, "Ngen") else None))))
            lenof = (acc[2] if (kt is None) else xa_sb_put(dst, cons(root, kt), acc[2]))
            pi = (
                xa_sb_put(dst, True, acc[4])
                if ((not al_equal(tag, "V")) and al_truthy(xa_sb_has_p(root, plain)))
                else acc[4]
            )
            if al_equal(tag, "V"):
                vargs = xa_air_inst_args(ins)
                ev = (
                    xa_air_h2l_vs_vn_args(vargs, subst, acc[0], None)
                    if (al_truthy(cse_ok) and (k <= 12))
                    else None
                )
                nvne = (vne if (ev is None) else xa_sb_put(root, ev, vne))
                return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, xa_sb_put(
                    ("P|" + root),
                    1,
                    xa_air_h2l_vs_set_exact(root, "vec", k, xa_air_h2l_vs_raise(root, k, ml))
                ), xa_sb_put(root, True, plain), nvne, acc)
            elif ((not (prev is None)) and
                ((kt is None) or (xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml) is None))):
                return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, [xa_sb_put(dst, prev, acc[0]), acc[1], lenof, acc[3], pi, acc[5], acc[6]])
            elif (not (kt is None)):
                ex = xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml)
                lenk = (acc[5] if (ex is None) else xa_sb_put(dst, ex, acc[5]))
                return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, (xa_sb_put(key, dst, avail) if al_truthy(cse_ok) else avail), ml, plain, vne, [acc[0], acc[1], lenof, acc[3], pi, lenk, acc[6]])
            elif al_equal(tag, "G"):
                ex = xa_air_h2l_vs_exact_any_kind(root, ml)
                nk = (None if (ex is None) else al_wrap((ex + k)))
                ok = (al_bool((not (nk is None))) and al_bool((nk >= 0)))
                inb = (xa_sb_put(dst, True, acc[1]) if al_truthy(ok) else acc[1])
                negk = (xa_sb_put(dst, nk, acc[6]) if al_truthy(ok) else acc[6])
                return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, avail, ml, plain, vne, [acc[0], inb, lenof, acc[3], pi, acc[5], negk])
            else:
                akey = ("A|" + root)
                h0 = xa_air_h2l_bce_minlen(root, ml)
                h1 = xa_sb_get_val(akey, ml)
                have = (h0 if (h1 is None) else (h1 if (h0 is None) else (h1 if (h1 > h0) else h0)))
                inb = (xa_sb_put(dst, True, acc[1]) if ((not (have is None)) and (have > k)) else acc[1])
                return xa_air_h2l_vs_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, data_map, cse_ok, (
                    xa_sb_put(key, dst, avail)
                    if (al_truthy(cse_ok) and al_truthy(xa_air_h2l_vs_reuse_p(tag, root, ml)))
                    else avail
                ), xa_air_h2l_vs_raise((akey if al_equal(tag, "A") else root), al_wrap((k + 1)), ml), plain, vne, [acc[0], inb, lenof, acc[3], pi, acc[5], acc[6]])

# Member test on a list of SSA name strings.
def xa_air_h2l_bce_mem_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xa_air_h2l_bce_mem_p(s, tail(xs))

# True when some name of `xs` is a member of `ys`.
def xa_air_h2l_bce_any_mem_p(xs, ys):
    if (xs is None):
        return None
    elif al_truthy(xa_air_h2l_bce_mem_p(head(xs), ys)):
        return True
    else:
        return xa_air_h2l_bce_any_mem_p(tail(xs), ys)

# Union of two name lists: `xs` plus every name of `ys` it lacks.
def xa_air_h2l_bce_union(xs, ys):
    if (ys is None):
        return xs
    elif al_truthy(xa_air_h2l_bce_mem_p(head(ys), xs)):
        return xa_air_h2l_bce_union(xs, tail(ys))
    else:
        return xa_air_h2l_bce_union(cons(head(ys), xs), tail(ys))

# Equal-length class of `r`, which always contains `r` itself.
def xa_air_h2l_bce_class(r, ml):
    q = xa_sb_get_val(("Q|" + r), ml)
    if (q is None):
        return [r]
    else:
        return q

# Publish class `cls` under the `Q|` key of every member in `ms`, so the relation stays symmetric.
def xa_air_h2l_bce_put_class(ms, cls, ml):
    if (ms is None):
        return ml
    else:
        return xa_air_h2l_bce_put_class(tail(ms), cls, xa_sb_put(("Q|" + head(ms)), cls, ml))

# Record `len ra == len rb` by merging both classes; a class past 16 members is not grown (the fact is dropped).
def xa_air_h2l_bce_eqlen(ra, rb, ml):
    if ((ra is None) or (rb is None) or al_equal(ra, rb)):
        return ml
    else:
        cls = xa_air_h2l_bce_union(xa_air_h2l_bce_class(ra, ml), xa_air_h2l_bce_class(rb, ml))
        if (xa_list_len(cls) > 16):
            return ml
        else:
            return xa_air_h2l_bce_put_class(cls, cls, ml)

# Largest positive minimum length `ml` proves for a member of `ms`, else `best`.
def xa_air_h2l_bce_minlen_loop(ms, ml, best):
    if (ms is None):
        return best
    else:
        v = xa_sb_get_val(head(ms), ml)
        return xa_air_h2l_bce_minlen_loop(tail(ms), ml, (v if (numberp(v) and (v > best)) else best))

# Proven minimum length of `r` through its equal-length class, or nil when none is positive.
def xa_air_h2l_bce_minlen(r, ml):
    m = xa_air_h2l_bce_minlen_loop(xa_air_h2l_bce_class(r, ml), ml, 0)
    if (m > 0):
        return m
    else:
        return None

# Record `i < len r` and propagate through dominating H2L-local ` lin:` length relations.
def xa_air_h2l_bce_add_ub(i, r, ml):
    cur = xa_sb_get_val(("B|" + i), ml)
    ml1 = (ml if al_truthy(xa_air_h2l_bce_mem_p(r, cur)) else xa_sb_put(("B|" + i), cons(r, cur), ml))
    return xa_air_lin_ub_closure(i, r, ml1)

# Record `i < k`, keeping the tightest bound; bounds outside `1 .. 2^28` are not recorded.
def xa_air_h2l_bce_add_kb(i, k, ml):
    cur = xa_sb_get_val(("K|" + i), ml)
    if ((k < 1) or (k > 268435454) or (numberp(cur) and (cur <= k))):
        return ml
    else:
        return xa_sb_put(("K|" + i), k, ml)

# Record `i >= 0`.
def xa_air_h2l_bce_add_ge0(i, ml):
    if (i is None):
        return ml
    else:
        return xa_sb_put(("Z|" + i), True, ml)

# Fixnum value of an operand defined by a fixnum `h.const`, else nil (AIR-H comparisons take `val` operands only).
def xa_air_h2l_bce_const(op, valtbl, blocks):
    c = xa_air_h2l_const_fixnum(op, valtbl, blocks)
    if pairp(c):
        return tail(c)
    else:
        return None

# True when operand `op` is proven non-negative: a non-negative fixnum constant, or a value with a `Z|` fact.
def xa_air_h2l_bce_ge0_p(op, subst, valtbl, blocks, ml):
    k = xa_air_h2l_bce_const(op, valtbl, blocks)
    if (not (k is None)):
        return al_bool((k >= 0))
    else:
        r = xa_air_h2l_vs_root(op, subst)
        return (al_bool((not (r is None))) and al_bool((not (xa_sb_get_val(("Z|" + r), ml) is None))))

# True when value `r` is bounded above by a length or a constant.
def xa_air_h2l_bce_bounded_p(r, ml):
    return (
        al_bool((not (xa_sb_get_val(("B|" + r), ml) is None))) or
        al_bool((not (xa_sb_get_val(("K|" + r), ml) is None)))
    )

# Interval `(lo . hi)` (inclusive lower and exclusive upper bound, nil when open) that `i REL k` having value
# `truth` implies for `i`, or nil.
def xa_air_h2l_bce_cint(rel, truth, k):
    if (al_truthy(truth) and al_eq(rel, sym("lt"))):
        return cons(None, k)
    elif (al_truthy(truth) and al_eq(rel, sym("le"))):
        return cons(None, al_wrap((k + 1)))
    elif (al_truthy(truth) and al_eq(rel, sym("gt"))):
        return cons(al_wrap((k + 1)), None)
    elif (al_truthy(truth) and al_eq(rel, sym("ge"))):
        return cons(k, None)
    elif (al_truthy(truth) and al_eq(rel, sym("eq"))):
        return cons(k, al_wrap((k + 1)))
    elif al_truthy(truth):
        return None
    elif al_eq(rel, sym("lt")):
        return cons(k, None)
    elif al_eq(rel, sym("le")):
        return cons(al_wrap((k + 1)), None)
    elif al_eq(rel, sym("gt")):
        return cons(None, al_wrap((k + 1)))
    elif al_eq(rel, sym("ge")):
        return cons(None, k)
    else:
        return None

# Facts of `i REL k` for index root `i` and fixnum constant `k`: a lower bound of at least 0 gives `Z|i`, an upper
# bound gives `K|i`.
def xa_air_h2l_bce_idx_const(i, rel, truth, k, ml):
    iv = xa_air_h2l_bce_cint(rel, truth, k)
    if ((i is None) or (iv is None)):
        return ml
    else:
        ml1 = (xa_air_h2l_bce_add_ge0(i, ml) if ((not (head(iv) is None)) and (head(iv) >= 0)) else ml)
        if (tail(iv) is None):
            return ml1
        else:
            return xa_air_h2l_bce_add_kb(i, tail(iv), ml1)

# Facts of `i REL len r`: only `i < len r` (a true `<` or a false `>=`) bounds an index.
def xa_air_h2l_bce_idx_len(i, rel, truth, r, ml):
    if ((not (i is None)) and
        (not (r is None)) and
        ((al_truthy(truth) and al_eq(rel, sym("lt"))) or
            ((not al_truthy(truth)) and al_eq(rel, sym("ge"))))):
        return xa_air_h2l_bce_add_ub(i, r, ml)
    else:
        return ml

# Relational facts of branch condition `c-op` taking value `truth`: compound exact linear relations, equality of
# two length reads, length read against index, and constant against index. `lenof` maps length reads to `(root . kind)`.
def xa_air_h2l_bce_cond_fact(c_op, truth, subst, valtbl, blocks, lenof, ml):
    ins = (
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), valtbl, blocks)
        if al_eq(xa_air_v_op_tag(c_op), sym("var"))
        else None
    )
    if (ins is None):
        return ml
    else:
        op = str(xa_air_inst_op(ins))
        rel = xa_air_h2l_vs_rel(op)
        args = xa_air_inst_args(ins)
        if ((rel is None) or (not al_num_eq(xa_list_len(args), 2))):
            return ml
        else:
            return xa_air_h2l_bce_cmp_fact(op, rel, truth, nth(0, args), nth(1, args), subst, valtbl, blocks, lenof, ml)

# Dispatch of `xa-air-h2l-bce-cond-fact` on the shapes of the two comparison operands `a REL b`.
def xa_air_h2l_bce_cmp_fact(op, rel, truth, a, b, subst, valtbl, blocks, lenof, ml):
    la = (xa_sb_get_val(xa_air_v_op_arg1(a), lenof) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
    lb = (xa_sb_get_val(xa_air_v_op_arg1(b), lenof) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
    ka = (xa_air_h2l_bce_const(a, valtbl, blocks) if (la is None) else None)
    kb = (xa_air_h2l_bce_const(b, valtbl, blocks) if (lb is None) else None)
    lp = xa_air_lin_cmp_pair(op, a, b, la, lb, ka, kb, subst, valtbl, blocks, lenof)
    ml1 = (ml if (lp is None) else xa_air_lin_cmp_fact(op, rel, truth, head(lp), tail(lp), ml))
    if ((not (la is None)) and (not (lb is None))):
        if (al_truthy(truth) and al_eq(rel, sym("eq"))):
            return xa_air_h2l_bce_eqlen(head(la), head(lb), ml1)
        else:
            return ml1
    elif (not (la is None)):
        if (kb is None):
            return xa_air_h2l_bce_idx_len(xa_air_h2l_vs_root(b, subst), xa_air_h2l_vs_flip(rel), truth, head(la), ml1)
        else:
            return ml1
    elif (not (lb is None)):
        if (ka is None):
            return xa_air_h2l_bce_idx_len(xa_air_h2l_vs_root(a, subst), rel, truth, head(lb), ml1)
        else:
            return ml1
    elif ((ka is None) and (not (kb is None))):
        return xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(a, subst), rel, truth, kb, ml1)
    elif ((kb is None) and (not (ka is None))):
        return xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(b, subst), xa_air_h2l_vs_flip(rel), truth, ka, ml1)
    else:
        return ml1

# `Z|` fact for the result of `x + c` (`0 <= c <= 1024`, either operand order) when `x` is non-negative and bounded
# above by a length or a constant, so the fixnum sum can neither wrap nor go negative.
def xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if (not ((al_equal(op, "h.fx.add") or al_equal(op, "h.add")) and
        al_num_eq(xa_list_len(args), 2) and
        pairp(dsts) and
        (tail(dsts) is None))):
        return ml
    else:
        kb = xa_air_h2l_bce_const(nth(1, args), valtbl, blocks)
        k = (xa_air_h2l_bce_const(nth(0, args), valtbl, blocks) if (kb is None) else kb)
        x = (nth(1, args) if (kb is None) else nth(0, args))
        xr = xa_air_h2l_vs_root(x, subst)
        if ((not (k is None)) and
            (k >= 0) and
            (k <= 1024) and
            (not (xr is None)) and
            al_truthy(xa_air_h2l_bce_ge0_p(x, subst, valtbl, blocks, ml)) and
            al_truthy(xa_air_h2l_bce_bounded_p(xr, ml))):
            return xa_air_h2l_bce_add_ge0(head(head(dsts)), ml)
        else:
            return ml

# `(root . index-root)` of an element read with a variable `val` index: `h.vec.ref` or a typed `rt_b_*_vec_ref`
# reader. Constant indices take the `R`/`T` descriptor path instead, so they yield nil here.
def xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if (not (pairp(dsts) and (tail(dsts) is None))):
        return None
    elif ((al_equal(op, "h.vec.ref") or al_equal(op, "h.str.byte")) and al_num_eq(xa_list_len(args), 2)):
        return xa_air_h2l_bce_var_read_ops(nth(0, args), nth(1, args), subst, valtbl, blocks)
    elif (al_equal(op, "call.rt") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_truthy(xa_air_h2l_vs_tref_rt_p(str(xa_air_v_op_arg1(head(args)))))):
        return xa_air_h2l_bce_var_read_ops(nth(1, args), nth(2, args), subst, valtbl, blocks)
    else:
        return None

# Roots of a read's vector and `val` index operands, nil for an immediate or constant index.
def xa_air_h2l_bce_var_read_ops(v_op, i_op, subst, valtbl, blocks):
    r = xa_air_h2l_vs_root(v_op, subst)
    ir = xa_air_h2l_vs_root(i_op, subst)
    if ((r is None) or
        (ir is None) or
        (not al_equal(xa_air_v_op_type(i_op, valtbl), "val")) or
        (not (xa_air_h2l_bce_const(i_op, valtbl, blocks) is None))):
        return None
    else:
        return cons(r, ir)

# True when index root `i` is proven within `[0, len r)`: non-negative, and below the length of a member of `r`'s
# class (directly or via ` lin:` relations) or below a constant that the class's proven minimum length reaches.
def xa_air_h2l_bce_inb_p(r, i, ml):
    return (
        (
            lambda bi, cls:
                al_or(
                    xa_air_h2l_bce_any_mem_p(bi, cls),
                    lambda: al_or(
                        (
                            (
                                xa_air_lin_bfs(bi, None, cls, ml, {}, 32)
                                if (not (xa_sb_get_val((" lin?|" + r), ml) is None))
                                else None
                            )
                            if pairp(bi)
                            else None
                        ),
                        lambda: (
                            lambda k, m:
                                (numberp(k) and (numberp(m) and al_bool((k <= m))))
                        )(xa_sb_get_val(("K|" + i), ml), xa_air_h2l_bce_minlen(r, ml))
                    )
                )
        )(xa_sb_get_val(("B|" + i), ml), xa_air_h2l_bce_class(r, ml))
        if (not (xa_sb_get_val(("Z|" + i), ml) is None))
        else None
    )

# Relational step of one non-descriptor instruction: record a non-negative sum and mark a variable-index read proven
# in bounds in the `inb` slot of `acc`. Returns `(ml . acc)`.
def xa_air_h2l_bce_inst(op, ins, subst, valtbl, blocks, ml, acc):
    ml1 = xa_air_wproof_lin_add_off(
        op,
        ins,
        subst,
        valtbl,
        blocks,
        xa_air_h2l_bce_add_fact(op, ins, subst, valtbl, blocks, ml)
    )
    vr = xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks)
    if ((not (vr is None)) and al_truthy(xa_air_h2l_bce_inb_p(head(vr), tail(vr), ml1))):
        return cons(ml1, vec_set(acc, 1, xa_sb_put(head(head(xa_air_inst_dsts(ins))), True, acc[1])))
    else:
        return cons(ml1, acc)

# Loop-header induction for block `b`: proves `ge0` obligations `(pred param arg)` and exact-unchanged-SSA linear
# relation obligations `('lin pred param src fwd arg)` checked by `xa-air-h2l-bce-obl-fail`; `deny` blocks retries.
def xa_air_h2l_bce_induct(b, blocks, preds_m, subst, valtbl, ends, deny, ml, obl):
    blk = al_vec_ref(blocks, b)
    ps = xa_air_blk_params(blk)
    preds = xa_sb_get_val(b, preds_m)
    if ((ps is None) or (preds is None) or al_eq(deny, True)):
        return cons(ml, obl)
    else:
        return xa_air_h2l_bce_induct_params(ps, 0, xa_air_blk_name(blk), preds, blocks, subst, valtbl, ends, deny, ml, obl)

# Induction over block parameters `ps` (parameter index `j` onward) of the block named `bname`.
def xa_air_h2l_bce_induct_params(ps, j, bname, preds, blocks, subst, valtbl, ends, deny, ml, obl):
    if (ps is None):
        return cons(ml, obl)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        vp = (al_bool((not (pn is None))) and al_equal(str(xa_air_v_param_type(p)), "val"))
        r = (
            cons(None, None)
            if ((not al_truthy(vp)) or al_truthy(xa_sb_has_p(pn, deny)))
            else xa_air_h2l_bce_induct_edges(preds, j, pn, bname, blocks, subst, valtbl, ends, None)
        )
        ml1 = (xa_air_h2l_bce_add_ge0(pn, ml) if al_truthy(head(r)) else ml)
        obl1 = (xa_append_fast(tail(r), obl) if al_truthy(head(r)) else obl)
        lr = (
            cons(ml1, obl1)
            if ((not al_truthy(vp)) or al_truthy(xa_sb_has_p(("L|" + pn), deny)))
            else xa_air_lin_induct_param(preds, j, pn, bname, blocks, subst, ends, ml1, obl1)
        )
        return xa_air_h2l_bce_induct_params(tail(ps), al_wrap((j + 1)), bname, preds, blocks, subst, valtbl, ends, deny, head(lr), tail(lr))

# Check parameter `j` (`pn`) on every edge into `bname` from the blocks `preds`: `(ok . obligations)`.
def xa_air_h2l_bce_induct_edges(preds, j, pn, bname, blocks, subst, valtbl, ends, acc):
    if (preds is None):
        return cons(True, acc)
    else:
        pd = head(preds)
        term = xa_air_blk_term(al_vec_ref(blocks, pd))
        eds = (
            None
            if (term is None)
            else xa_sb_get_val(bname, xa_air_h2l_rec_edge_args(xa_air_term_args(term), pd, {}))
        )
        r = (
            cons(None, None)
            if (eds is None)
            else xa_air_h2l_bce_induct_args(eds, j, pn, xa_sb_get_val(pd, ends), subst, valtbl, blocks, acc)
        )
        if al_truthy(head(r)):
            return xa_air_h2l_bce_induct_edges(tail(preds), j, pn, bname, blocks, subst, valtbl, ends, tail(r))
        else:
            return cons(None, None)

# Check argument `j` on each edge `(pred . args)` of `eds` from one predecessor whose end facts are `pend` (nil when
# that block is not walked yet): `(ok . obligations)`.
def xa_air_h2l_bce_induct_args(eds, j, pn, pend, subst, valtbl, blocks, acc):
    if (eds is None):
        return cons(True, acc)
    else:
        ed = head(eds)
        args = tail(ed)
        a = (nth(j, args) if (j < xa_list_len(args)) else None)
        if (a is None):
            return cons(None, None)
        elif (not (pend is None)):
            if al_truthy(xa_air_h2l_bce_ge0_p(a, subst, valtbl, blocks, nth(1, pend))):
                return xa_air_h2l_bce_induct_args(tail(eds), j, pn, pend, subst, valtbl, blocks, acc)
            else:
                return cons(None, None)
        elif al_truthy(xa_air_h2l_bce_back_arg_p(a, pn, subst, valtbl, blocks)):
            return xa_air_h2l_bce_induct_args(tail(eds), j, pn, pend, subst, valtbl, blocks, cons([head(ed), pn, a], acc))
        else:
            return cons(None, None)

# Back-edge argument shape worth assuming for parameter `pn`: the parameter itself, a non-negative constant, or a
# value an `h.fx.add`/`h.add` defines (the obligation check still proves it).
def xa_air_h2l_bce_back_arg_p(a, pn, subst, valtbl, blocks):
    k = xa_air_h2l_bce_const(a, valtbl, blocks)
    r = xa_air_h2l_vs_root(a, subst)
    if (not (k is None)):
        return al_bool((k >= 0))
    elif (r is None):
        return None
    elif al_equal(r, pn):
        return True
    else:
        ins = xa_air_h2l_vs_def_inst(r, valtbl, blocks)
        return (
            (lambda op: (al_equal(op, "h.fx.add") or al_equal(op, "h.add")))(str(xa_air_inst_op(ins)))
            if (not (ins is None))
            else None
        )

# Parameters (as a name set extending `acc`) whose back-edge obligations the finished walk does not discharge:
# `ge0` obligations require non-negativity, `'lin` obligations require the exact unchanged dominating SSA value.
def xa_air_h2l_bce_obl_fail(obl, subst, valtbl, blocks, ends, acc):
    if (obl is None):
        return acc
    else:
        o = head(obl)
        is_lin = al_eq(head(o), sym("lin"))
        pend = xa_sb_get_val(nth((1 if al_truthy(is_lin) else 0), o), ends)
        ok = (
            (
                (
                    (al_equal(nth(5, o), nth(2, o)) or al_equal(nth(5, o), nth(4, o))) and
                    al_bool((not (xa_sb_get_val((" lin?|" + nth(3, o)), nth(1, pend)) is None)))
                )
                if al_truthy(is_lin)
                else xa_air_h2l_bce_ge0_p(nth(2, o), subst, valtbl, blocks, nth(1, pend))
            )
            if (not (pend is None))
            else None
        )
        return xa_air_h2l_bce_obl_fail(tail(obl), subst, valtbl, blocks, ends, (
            acc
            if al_truthy(ok)
            else xa_sb_put((("L|" + nth(2, o)) if al_truthy(is_lin) else nth(1, o)), True, acc)
        ))

# True when `n` is an exact integer within the H2L linear arithmetic budget.
def xa_air_lin_ok_p(n):
    return (
        numberp(n) and
        (al_bool((not f64p(n))) and (al_bool((n >= -268435454)) and al_bool((n <= 268435454))))
    )

# Add `sc * len(root)` into term alist `ts` (removing zero entries); returns `'bad` on overflow or > 16 terms.
def xa_air_lin_add_term(root, sc, ts, acc):
    if al_num_eq(sc, 0):
        return xa_rev_prepend(acc, ts)
    elif (ts is None):
        if (xa_list_len(acc) >= 16):
            return sym("bad")
        else:
            return cons(cons(root, sc), reverse(acc))
    elif al_equal(head(head(ts)), root):
        nc = (tail(head(ts)) + sc)
        if (not al_truthy(xa_air_lin_ok_p(nc))):
            return sym("bad")
        elif al_num_eq(nc, 0):
            return xa_rev_prepend(acc, tail(ts))
        else:
            return xa_rev_prepend(acc, cons(cons(root, nc), tail(ts)))
    else:
        return xa_air_lin_add_term(root, sc, tail(ts), cons(head(ts), acc))

# Exact promoting binary arithmetic `(kind a0 a1)` of `ins` (`h.add`/`h.sub`/`h.mul` or `rt_b_add`/`sub`/`mul`), else nil.
# local
def xa_air_lin_arith_op(ins):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    n = xa_list_len(args)
    if (al_num_eq(n, 2) and (al_equal(op, "h.add") or al_equal(op, "h.sub") or al_equal(op, "h.mul"))):
        return [
            (sym("add") if al_equal(op, "h.add") else (sym("sub") if al_equal(op, "h.sub") else sym("mul"))),
            nth(0, args),
            nth(1, args)
        ]
    elif (al_num_eq(n, 3) and
        al_equal(op, "call.rt") and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
        cn = str(xa_air_v_op_arg1(head(args)))
        if al_equal(cn, "rt_b_add"):
            return [sym("add"), nth(1, args), nth(2, args)]
        elif al_equal(cn, "rt_b_sub"):
            return [sym("sub"), nth(1, args), nth(2, args)]
        elif al_equal(cn, "rt_b_mul"):
            return [sym("mul"), nth(1, args), nth(2, args)]
        else:
            return None
    else:
        return None

# Tail-recursively resolve worklist `stk` of `(scale operand depth)` into `(c0 . terms)` over exact promoting arithmetic.
def xa_air_lin_eval_stk(stk, c0, ts, steps, subst, valtbl, blocks, lenof):
    if (stk is None):
        return cons(c0, ts)
    else:
        it = head(stk)
        rem = tail(stk)
        sc = nth(0, it)
        op = nth(1, it)
        dp = nth(2, it)
        if ((dp > 8) or (steps >= 32)):
            return None
        else:
            k = xa_air_h2l_bce_const(op, valtbl, blocks)
            if (not (k is None)):
                nc = (c0 + (sc * k))
                if (al_truthy(xa_air_lin_ok_p(k)) and al_truthy(xa_air_lin_ok_p(nc))):
                    return xa_air_lin_eval_stk(rem, nc, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                else:
                    return None
            elif (not al_eq(xa_air_v_op_tag(op), sym("var"))):
                return None
            else:
                vn = xa_air_v_op_arg1(op)
                lo0 = xa_sb_get_val(vn, lenof)
                rv = (xa_air_h2l_resolve_var(vn, subst, 0) if (lo0 is None) else vn)
                lo = (xa_sb_get_val(rv, lenof) if (lo0 is None) else lo0)
                if (not (lo is None)):
                    nt = xa_air_lin_add_term(head(lo), sc, ts, None)
                    if al_eq(nt, sym("bad")):
                        return None
                    else:
                        return xa_air_lin_eval_stk(rem, c0, nt, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                else:
                    ins = xa_air_h2l_vs_def_inst(rv, valtbl, blocks)
                    ao = (None if (ins is None) else xa_air_lin_arith_op(ins))
                    dp1 = al_wrap((dp + 1))
                    if (ao is None):
                        return None
                    elif al_eq(head(ao), sym("add")):
                        return xa_air_lin_eval_stk(cons([sc, nth(1, ao), dp1], cons([sc, nth(2, ao), dp1], rem)), c0, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                    elif al_eq(head(ao), sym("sub")):
                        nsc = (0 - sc)
                        if al_truthy(xa_air_lin_ok_p(nsc)):
                            return xa_air_lin_eval_stk(cons([sc, nth(1, ao), dp1], cons([nsc, nth(2, ao), dp1], rem)), c0, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                        else:
                            return None
                    else:
                        k0 = xa_air_h2l_bce_const(nth(1, ao), valtbl, blocks)
                        mc = (xa_air_h2l_bce_const(nth(2, ao), valtbl, blocks) if (k0 is None) else k0)
                        arg = (nth(1, ao) if (k0 is None) else nth(2, ao))
                        nsc = ((sc * mc) if ((not (mc is None)) and al_truthy(xa_air_lin_ok_p(mc))) else None)
                        if ((not (nsc is None)) and al_truthy(xa_air_lin_ok_p(nsc))):
                            return xa_air_lin_eval_stk(cons([nsc, arg, dp1], rem), c0, ts, al_wrap((steps + 1)), subst, valtbl, blocks, lenof)
                        else:
                            return None

# Subtract every `(r . c)` of `bts` from `ts`; returns `'bad` on overflow or > 16 terms.
def xa_air_lin_sub_ts(bts, ts):
    if ((bts is None) or al_eq(ts, sym("bad"))):
        return ts
    else:
        nc = (0 - tail(head(bts)))
        if al_truthy(xa_air_lin_ok_p(nc)):
            return xa_air_lin_sub_ts(tail(bts), xa_air_lin_add_term(head(head(bts)), nc, ts, None))
        else:
            return sym("bad")

# Compute `ea - eb - cshift` as `(c0 . terms)`, or nil on missing operand or budget overflow.
def xa_air_lin_sub(ea, eb, cshift):
    if ((ea is None) or (eb is None)):
        return None
    else:
        c0 = ((head(ea) - head(eb)) - cshift)
        ts = (xa_air_lin_sub_ts(tail(eb), tail(ea)) if al_truthy(xa_air_lin_ok_p(c0)) else sym("bad"))
        if al_eq(ts, sym("bad")):
            return None
        else:
            return cons(c0, ts)

# Partition term alist `ts` into `(pos . neg)` with positive magnitudes on both sides.
# local
def xa_air_lin_split(ts, pos, neg):
    if (ts is None):
        return cons(pos, neg)
    elif (tail(head(ts)) > 0):
        return xa_air_lin_split(tail(ts), cons(head(ts), pos), neg)
    else:
        return xa_air_lin_split(tail(ts), pos, cons(cons(head(head(ts)), (0 - tail(head(ts)))), neg))

# Record `len(p) >= len(q)` in H2L-local ` lin:` state (capped at 16 peers per key) and mark both roots.
# local
def xa_air_lin_put_ge(p, q, ml):
    if ((p is None) or (q is None) or al_equal(p, q)):
        return ml
    else:
        k = (" lin:" + q)
        cur = xa_sb_get_val(k, ml)
        ml1 = (
            ml
            if (al_truthy(xa_air_h2l_bce_mem_p(p, cur)) or (xa_list_len(cur) >= 16))
            else xa_sb_put(k, cons(p, cur), ml)
        )
        return xa_sb_put((" lin?|" + p), True, xa_sb_put((" lin?|" + q), True, ml1))

# Derive `len(p) >= len(q)` (and minimum length transfer) for each `(q . dq)` in `neg` with `dq >= cp` and `c >= 0`.
# local
def xa_air_lin_rec_neg(p, cp, c, neg, ml):
    if (neg is None):
        return ml
    else:
        it = head(neg)
        q = head(it)
        dq = tail(it)
        ml1 = (
            (
                lambda ml0:
                    (
                        lambda mq:
                            (
                                lambda mp:
                                    (
                                        xa_air_h2l_vs_raise(p, mp, ml0)
                                        if ((not (mp is None)) and al_truthy(xa_air_lin_ok_p(mp)))
                                        else ml0
                                    )
                            )((None if (mq is None) else (mq + al_wrap((c // cp)))))
                    )(xa_air_h2l_bce_minlen(q, ml0))
            )(xa_air_wproof_lin_put_off(p, q, (c if al_num_eq(cp, 1) else 0), xa_air_lin_put_ge(p, q, ml)))
            if ((dq >= cp) and (not al_equal(p, q)))
            else ml
        )
        return xa_air_lin_rec_neg(p, cp, c, tail(neg), ml1)

# Record bounds from exact inequality `c0 + sum(ci * len(ri)) >= 0`: single positive term and non-negative offset only.
def xa_air_lin_record_ge(diff, ml):
    if (diff is None):
        return ml
    else:
        c = (0 - head(diff))
        sp = xa_air_lin_split(tail(diff), None, None)
        pos = head(sp)
        if ((c < 0) or (pos is None) or (not (tail(pos) is None))):
            return ml
        else:
            p = head(head(pos))
            cp = tail(head(pos))
            minp = (al_wrap(((c + (cp - 1)) // cp)) if (c > 0) else 0)
            ml1 = (xa_air_h2l_vs_raise(p, minp, ml) if ((minp > 0) and al_truthy(xa_air_lin_ok_p(minp))) else ml)
            return xa_air_lin_rec_neg(p, cp, c, tail(sp), ml1)

# Evaluated pair `(ea . eb)` when `a REL b` is a qualifying exact promoting linear length comparison, else nil.
# local
def xa_air_lin_cmp_pair(op, a, b, la, lb, ka, kb, subst, valtbl, blocks, lenof):
    if (not (al_equal(op, "h.num.eq") or
        al_equal(op, "h.ge") or
        al_equal(op, "h.gt") or
        al_equal(op, "h.le") or
        al_equal(op, "h.lt"))):
        return None
    elif (al_equal(op, "h.num.eq") and (not (la is None)) and (not (lb is None))):
        return None
    elif (((not (la is None)) and (not (kb is None))) or
        ((not (lb is None)) and (not (ka is None))) or
        ((not (ka is None)) and (not (kb is None)))):
        return None
    else:
        ea = xa_air_lin_eval_stk([[1, a, 0]], 0, None, 0, subst, valtbl, blocks, lenof)
        eb = (
            None
            if (ea is None)
            else xa_air_lin_eval_stk([[1, b, 0]], 0, None, 0, subst, valtbl, blocks, lenof)
        )
        if ((not (eb is None)) and (pairp(tail(ea)) or pairp(tail(eb)))):
            return cons(ea, eb)
        else:
            return None

# Record exact linear length relations on the taken edge of `op` (`ea REL eb` with truth value `truth`).
# local
def xa_air_lin_cmp_fact(op, rel, truth, ea, eb, ml):
    if al_equal(op, "h.num.eq"):
        if al_truthy(truth):
            return xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, 0), xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, 0), ml))
        else:
            return ml
    elif ((al_truthy(truth) and al_eq(rel, sym("ge"))) or
        ((not al_truthy(truth)) and al_eq(rel, sym("lt")))):
        return xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, 0), ml)
    elif ((al_truthy(truth) and al_eq(rel, sym("gt"))) or
        ((not al_truthy(truth)) and al_eq(rel, sym("le")))):
        return xa_air_lin_record_ge(xa_air_lin_sub(ea, eb, 1), ml)
    elif ((al_truthy(truth) and al_eq(rel, sym("le"))) or
        ((not al_truthy(truth)) and al_eq(rel, sym("gt")))):
        return xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, 0), ml)
    elif ((al_truthy(truth) and al_eq(rel, sym("lt"))) or
        ((not al_truthy(truth)) and al_eq(rel, sym("ge")))):
        return xa_air_lin_record_ge(xa_air_lin_sub(eb, ea, 1), ml)
    else:
        return ml

# Bounded BFS over `Q|` and ` lin:`: when `i` is non-nil records into `B|i` (returning `ml`), else tests `targets` hit.
# local
def xa_air_lin_bfs(stk, i, targets, ml, seen, steps):
    if ((stk is None) or (steps <= 0)):
        if (i is None):
            return None
        else:
            return ml
    else:
        x = head(stk)
        rem = tail(stk)
        if al_truthy(xa_sb_has_p(x, seen)):
            return xa_air_lin_bfs(rem, i, targets, ml, seen, steps)
        elif ((i is None) and al_truthy(xa_air_h2l_bce_mem_p(x, targets))):
            return True
        else:
            cur = (None if (i is None) else xa_sb_get_val(("B|" + i), ml))
            ml1 = (
                ml
                if ((i is None) or al_truthy(xa_air_h2l_bce_mem_p(x, cur)) or (xa_list_len(cur) >= 32))
                else xa_sb_put(("B|" + i), cons(x, cur), ml)
            )
            s1 = xa_append_fast(xa_air_h2l_bce_class(x, ml1), xa_append_fast(xa_sb_get_val((" lin:" + x), ml1), rem))
            return xa_air_lin_bfs(s1, i, targets, ml1, xa_sb_put(x, True, seen), al_wrap((steps - 1)))

# Propagate `i < len(r)` to every `p` with `len(p) >= len(r) + C` (`C >= 0`) via H2L-local ` lin:` relations.
# local
def xa_air_lin_ub_closure(i, r, ml):
    if ((xa_sb_get_val((" lin?|" + r), ml) is None) and (xa_sb_get_val(("Q|" + r), ml) is None)):
        return ml
    else:
        return xa_air_lin_bfs(xa_air_h2l_bce_class(r, ml), i, None, ml, {}, 32)

# Scan edges `eds` from one predecessor for parameter `j` (`pn`) linear invariance: returns `(ok fwd bargs)`.
# local
def xa_air_lin_induct_args(eds, j, pn, pend, subst, ml, fwd, bargs):
    if (eds is None):
        return [True, fwd, bargs]
    else:
        ed = head(eds)
        args = tail(ed)
        a = (nth(j, args) if (j < xa_list_len(args)) else None)
        if ((a is None) or (not al_eq(xa_air_v_op_tag(a), sym("var")))):
            return [None, None, None]
        else:
            anm = xa_air_v_op_arg1(a)
            if (not (pend is None)):
                sk = xa_air_h2l_resolve_var(anm, subst, 0)
                if ((not al_equal(anm, pn)) and
                    (not (xa_sb_get_val((" lin?|" + sk), ml) is None)) and
                    ((fwd is None) or al_equal(fwd, anm))):
                    return xa_air_lin_induct_args(tail(eds), j, pn, pend, subst, ml, anm, bargs)
                else:
                    return [None, None, None]
            else:
                return xa_air_lin_induct_args(tail(eds), j, pn, pend, subst, ml, fwd, cons(cons(head(ed), anm), bargs))

# Collect forward dominating SSA value `fwd` and unwalked back-edge args across all predecessors `preds`.
# local
def xa_air_lin_induct_edges(preds, j, pn, bname, blocks, subst, ends, ml, fwd, bargs):
    if (preds is None):
        return [True, fwd, bargs]
    else:
        pd = head(preds)
        term = xa_air_blk_term(al_vec_ref(blocks, pd))
        eds = (
            None
            if (term is None)
            else xa_sb_get_val(bname, xa_air_h2l_rec_edge_args(xa_air_term_args(term), pd, {}))
        )
        r = (
            [None, None, None]
            if (eds is None)
            else xa_air_lin_induct_args(eds, j, pn, xa_sb_get_val(pd, ends), subst, ml, fwd, bargs)
        )
        if al_truthy(head(r)):
            return xa_air_lin_induct_edges(tail(preds), j, pn, bname, blocks, subst, ends, ml, nth(1, r), nth(2, r))
        else:
            return [None, None, None]

# Verify every back-edge arg is the exact raw SSA name `pn` or `fwd` (no alias equivalence); returns `(ok . obls)`.
# local
def xa_air_lin_induct_backs(bargs, pn, fwd, src, acc):
    if (bargs is None):
        return cons(True, acc)
    elif (al_equal(tail(head(bargs)), pn) or al_equal(tail(head(bargs)), fwd)):
        return xa_air_lin_induct_backs(tail(bargs), pn, fwd, src, cons([sym("lin"), head(head(bargs)), pn, src, fwd, tail(head(bargs))], acc))
    else:
        return cons(None, None)

# Carry H2L-local linear relations onto block parameter `pn` only when every back edge passes the exact unchanged SSA value.
# local
def xa_air_lin_induct_param(preds, j, pn, bname, blocks, subst, ends, ml, obl):
    r = xa_air_lin_induct_edges(preds, j, pn, bname, blocks, subst, ends, ml, None, None)
    fwd = nth(1, r)
    if ((head(r) is None) or (fwd is None)):
        return cons(ml, obl)
    else:
        src = xa_air_h2l_resolve_var(fwd, subst, 0)
        br = xa_air_lin_induct_backs(nth(2, r), pn, fwd, src, None)
        if (head(br) is None):
            return cons(ml, obl)
        else:
            return cons(xa_air_lin_put_ge(src, pn, xa_air_lin_put_ge(pn, src, ml)), xa_append_fast(tail(br), obl))

# Seed the relational facts that block parameters `ps` import from the `-O2` inter-procedural analysis
# (`xa-o2-bce-*`, attached by `xa-air-l-bce-apply`): `(range LO HI)` with `LO >= 0` gives `Z|p`, `(len-is K)` the exact
# length `K` (any kind, as a polymorphic `len` would return it), and parameters sharing one `(len-class ID)` merge into
# one equal-length class; a certified `(cert FACT)` (xa-air-wproof-gate) seeds its relation. `cls` accumulates `(ID . first-param)`.
def xa_air_h2l_bce_param_facts(ps, cls, ml):
    if (ps is None):
        return ml
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        r = (
            xa_air_h2l_bce_param_fact_list(xa_air_v_param_facts(p), pn, cls, ml)
            if stringp(pn)
            else cons(cls, ml)
        )
        return xa_air_h2l_bce_param_facts(tail(ps), head(r), tail(r))

# Facts of one parameter `pn` (see `xa-air-h2l-bce-param-facts`). Returns `(cls . ml)`.
def xa_air_h2l_bce_param_fact_list(fs, pn, cls, ml):
    if (fs is None):
        return cons(cls, ml)
    else:
        f = head(fs)
        hd = (str(head(f)) if pairp(f) else "")
        n = (xa_list_len(f) if pairp(f) else 0)
        if (al_equal(hd, "range") and al_num_eq(n, 3) and numberp(nth(1, f)) and (nth(1, f) >= 0)):
            return xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_h2l_bce_add_ge0(pn, ml))
        elif (al_equal(hd, "len-is") and al_num_eq(n, 2) and numberp(nth(1, f)) and (nth(1, f) >= 0)):
            return xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_h2l_vs_set_exact(pn, "gen", nth(1, f), xa_air_h2l_vs_raise(pn, nth(1, f), ml)))
        elif (al_equal(hd, "cert") and al_num_eq(n, 2)):
            return xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_wproof_seed_cert(pn, nth(1, f), ml))
        elif (al_equal(hd, "len-class") and al_num_eq(n, 2)):
            id = str(nth(1, f))
            hit = xa_sb_get_val(id, cls)
            if (hit is None):
                return xa_air_h2l_bce_param_fact_list(tail(fs), pn, xa_sb_put(id, pn, cls), ml)
            else:
                return xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, xa_air_h2l_bce_eqlen(hit, pn, ml))
        else:
            return xa_air_h2l_bce_param_fact_list(tail(fs), pn, cls, ml)

# Exact length a length read verifying kind tag `kt` of `root` may fold to: any family's exact fact for a polymorphic
# `len`; for a typed family, a fact under that family, or any family's fact when the read's operand is already proven
# to be of that family (by an `h.refine` kind fact or a parameter kind fact), so folding drops no check that could
# fail. Nil when nothing applies.
def xa_air_h2l_bce_len_exact(kt, root, ins, valtbl, blocks, ml):
    if al_equal(kt, "gen"):
        return xa_air_h2l_vs_exact_any_kind(root, ml)
    elif (not (xa_air_h2l_vs_exact_get(root, kt, ml) is None)):
        return xa_air_h2l_vs_exact_get(root, kt, ml)
    elif al_truthy(xa_air_h2l_bce_kind_proven_p(xa_air_h2l_bce_kt_kind(kt), ins, valtbl, blocks)):
        return xa_air_h2l_vs_exact_any_kind(root, ml)
    else:
        return None

# Packed vector kind a typed length tag verifies, else nil (the plain-vector tag spans several subtags).
def xa_air_h2l_bce_kt_kind(kt):
    if al_equal(kt, "f64v"):
        return "f64-vec"
    elif al_equal(kt, "i64v"):
        return "i64-vec"
    elif al_equal(kt, "f32v"):
        return "f32-vec"
    elif al_equal(kt, "i32v"):
        return "i32-vec"
    elif al_equal(kt, "u8v"):
        return "u8-vec"
    else:
        return None

# True when the operand of length routine call `ins` carries kind `k`: a parameter or value fact, or an `h.refine` of
# that kind defining it.
def xa_air_h2l_bce_kind_proven_p(k, ins, valtbl, blocks):
    args = xa_air_inst_args(ins)
    op = (nth(1, args) if (stringp(k) and al_num_eq(xa_list_len(args), 2)) else None)
    vn = (
        xa_air_v_op_arg1(op)
        if ((not (op is None)) and al_eq(xa_air_v_op_tag(op), sym("var")))
        else None
    )
    kf = ["kind", k]
    if (vn is None):
        return None
    elif al_truthy(xa_air_h2l_bce_mem_fact_p(kf, xa_air_v_val_facts(vn, valtbl))):
        return True
    else:
        d = xa_air_h2l_vs_def_inst(vn, valtbl, blocks)
        return (
            (
                (
                    lambda ra:
                        (
                            al_bool(al_num_eq(xa_list_len(ra), 2)) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, ra)), sym("imm-fact")) and
                                al_equal(xa_air_v_op_arg1(nth(1, ra)), kf)
                            )
                        )
                )(xa_air_inst_args(d))
                if al_equal(str(xa_air_inst_op(d)), "h.refine")
                else None
            )
            if (not (d is None))
            else None
        )

# Member test of a fact in a fact list (`equal`).
def xa_air_h2l_bce_mem_fact_p(f, fs):
    if (fs is None):
        return None
    elif al_equal(head(fs), f):
        return True
    else:
        return xa_air_h2l_bce_mem_fact_p(f, tail(fs))

# Add every key of `bad` to the name set `deny`.
def xa_air_h2l_bce_deny_add(ks, deny):
    if (ks is None):
        return deny
    else:
        return xa_air_h2l_bce_deny_add(tail(ks), xa_sb_put(head(ks), True, deny))

# True when block `x`, which `d` (the immediate dominator of `b`) dominates, is dominated by `b`: `b` then lies on the
# `idom` chain from `x` below `d`, so the walk stops at `d` instead of climbing to the entry (bounded by `n` steps).
def xa_air_h2l_vs_dom_below_p(x, b, d, idom, n):
    if al_num_eq(x, b):
        return True
    elif (al_num_eq(x, d) or (n <= 0)):
        return None
    else:
        i = xa_sb_get_val(x, idom)
        if (i is None):
            return None
        else:
            return xa_air_h2l_vs_dom_below_p(i, b, d, idom, al_wrap((n - 1)))

# True when the predecessor list `ps` of block `b` is one edge from its immediate dominator `d` plus back edges from
# blocks `b` dominates. Every path into `b` then crosses that edge first, and back edges change no value defined
# before `b`, so the edge's facts (about such values) hold throughout `b`, as for a single-predecessor block. `d`
# dominates every predecessor, so each dominance walk ends at `d` (`xa-air-h2l-vs-dom-below-p`), never at the entry.
def xa_air_h2l_vs_fwd_edge_p(ps, d, b, idom, seen_d):
    if (ps is None):
        return seen_d
    elif al_num_eq(head(ps), d):
        if al_truthy(seen_d):
            return None
        else:
            return xa_air_h2l_vs_fwd_edge_p(tail(ps), d, b, idom, True)
    elif al_truthy(xa_air_h2l_vs_dom_below_p(head(ps), b, d, idom, 100000)):
        return xa_air_h2l_vs_fwd_edge_p(tail(ps), d, b, idom, seen_d)
    else:
        return None

# Seed `(ml . plain)` at block 0 from certified `wproof-body` twin `shape` facts (`tag5` + `sub:104`, and `w:3:i:K` count),
# so folding plain-struct guards never causes H2L to re-emit subtag or bounds traps in the guard-free twin.
# local
def xa_air_h2l_vs_twin_seed(efs, ps, ml, plain):
    if (efs is None):
        return cons(ml, plain)
    else:
        ef = head(efs)
        idx = (head(ef) if pairp(ef) else -1)
        cn = (tail(ef) if pairp(ef) else None)
        p = (nth(idx, ps) if (numberp(idx) and (idx >= 0) and (idx < xa_list_len(ps))) else None)
        pn = (None if (p is None) else xa_air_v_param_name(p))
        as_ = (tail(tail(cn)) if (stringp(pn) and al_truthy(xa_air_wproof_shape_p(cn))) else None)
        is_p104 = (
            (
                xa_air_wproof_atom_mem_p("sub:104", as_)
                if al_truthy(xa_air_wproof_atom_mem_p("tag5", as_))
                else None
            )
            if pairp(as_)
            else None
        )
        k = (xa_air_wproof_vec_count(as_) if al_truthy(is_p104) else None)
        return xa_air_h2l_vs_twin_seed(tail(efs), ps, (ml if (k is None) else xa_air_h2l_vs_set_exact(pn, "vec", k, xa_air_h2l_vs_raise(pn, k, ml))), (xa_sb_put(pn, True, plain) if al_truthy(is_p104) else plain))

# Walk the reachable blocks in reverse postorder, starting each from the facts at the end of its immediate dominator
# plus its single-predecessor edge facts and its loop-header induction facts (entry seeds any certified twin shape).
# Returns `(acc obligations ends)`.
def xa_air_h2l_vs_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, ends, acc, deny, obl, tw_seed):
    if (rpo is None):
        return [acc, obl, ends]
    else:
        b = head(rpo)
        d = (None if al_num_eq(b, 0) else xa_sb_get_val(b, idom))
        base = (None if (d is None) else xa_sb_get_val(d, ends))
        avail0 = ({} if (base is None) else nth(0, base))
        ml0 = (nth(1, base) if (not (base is None)) else (head(tw_seed) if (al_num_eq(b, 0) and (not (tw_seed is None))) else {}))
        plain0 = (nth(2, base) if (not (base is None)) else (tail(tw_seed) if (al_num_eq(b, 0) and (not (tw_seed is None))) else {}))
        ps = (None if (base is None) else xa_sb_get_val(b, preds_m))
        single_p = (xa_air_h2l_vs_fwd_edge_p(ps, d, b, idom, None) if pairp(ps) else None)
        ml1 = (
            xa_air_h2l_vs_edge_fact(d, b, blocks, subst, valtbl, acc[2], ml0)
            if al_truthy(single_p)
            else ml0
        )
        mlp = xa_air_h2l_bce_param_facts(xa_air_blk_params(al_vec_ref(blocks, b)), None, ml1)
        ir = (
            cons(mlp, obl)
            if al_num_eq(b, 0)
            else xa_air_h2l_bce_induct(b, blocks, preds_m, subst, valtbl, ends, deny, mlp, obl)
        )
        plain1 = (
            xa_air_h2l_vs_edge_plain(d, b, blocks, subst, valtbl, plain0)
            if al_truthy(single_p)
            else plain0
        )
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_h2l_vs_insts(insts, 0, al_len(insts), subst, valtbl, blocks, data_map, cse_ok, avail0, head(ir), plain1, {}, acc)
        return xa_air_h2l_vs_walk(tail(rpo), blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, xa_sb_put(b, head(r), ends), tail(r), deny, tail(ir), tw_seed)

# Walk until every loop-header induction assumption is discharged: a round whose obligations fail reruns with the
# failing parameters denied, and after 8 rounds induction is switched off altogether. Returns the walk's `acc`.
def xa_air_h2l_vs_fix_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, deny, round, tw_seed):
    w = xa_air_h2l_vs_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, {}, [{}, {}, {}, {}, {}, {}, {}], deny, None, tw_seed)
    bad = (
        {}
        if (nth(1, w) is None)
        else xa_air_h2l_bce_obl_fail(nth(1, w), subst, valtbl, blocks, nth(2, w), {})
    )
    if al_num_eq(al_len(bad), 0):
        return head(w)
    elif (round >= 8):
        return xa_air_h2l_vs_fix_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, True, round, tw_seed)
    else:
        return xa_air_h2l_vs_fix_walk(rpo, blocks, idom, preds_m, subst, valtbl, data_map, cse_ok, xa_air_h2l_bce_deny_add(map_keys(bad), deny), al_wrap((round + 1)), tw_seed)

# Vector shape facts of a region-free AIR-H function: `(cse . vs)` where `cse` maps each skipped read's result to the
# reused one (merged into the substitution map) and `vs` is the 9-slot H->L state vector
# `(vec skip inb hdr-cur hdr-ends idom cmpk edge-hdrs fuse plain-insts)`; nil when the function has no vector reads.
def xa_air_h2l_vs_analyze(fn, subst, valtbl, data_map, cls):
    if al_eq(cls, sym("none")):
        return None
    else:
        blocks = xa_air_fn_blocks(fn)
        cr = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn))
        preds_m = nth(0, cr)
        idom = nth(2, cr)
        tw_efs = xa_air_wproof_twin_facts(fn)
        tw_seed = (None if (tw_efs is None) else xa_air_h2l_vs_twin_seed(tw_efs, xa_air_fn_params(fn), {}, {}))
        vsubst = (
            subst
            if (tw_seed is None)
            else xa_air_wproof_param_alias(
                blocks,
                1,
                al_len(blocks),
                xa_air_wproof_l_edges(blocks, 0, al_len(blocks), {}),
                subst
            )
        )
        acc = xa_air_h2l_vs_fix_walk(nth(1, cr), blocks, idom, preds_m, vsubst, valtbl, data_map, al_eq(cls, sym("ok")), {}, 0, tw_seed)
        cse = acc[0]
        return cons(cse, [cse, acc[1], {}, {}, idom, acc[3], {}, {}, acc[4], acc[5], acc[6]])

# True when vector read `dst` operates on a value proven to be a plain subtag-104 boxed vector.
def xa_air_h2l_vs_plain_p(dst, st):
    vs = xa_air_h2l_st_vs(st)
    return ((xa_sb_has_p(dst, vs[8]) if (not (dst is None)) else None) if (not (vs is None)) else None)

# Published header subtag of vector root `v-op` visible in the current block, or nil.
def xa_air_h2l_vs_hdr_get(v_op, st):
    vs = xa_air_h2l_st_vs(st)
    if ((vs is None) or (not al_eq(xa_air_v_op_tag(v_op), sym("var")))):
        return None
    else:
        return xa_sb_get_val(xa_air_v_op_arg1(v_op), vs[2])

# Header subtag of known vector `v-op`: the published subtag, else a fresh header load and mask whose subtag is
# published for the reads this one dominates (only the masked subtag, so the full header word never stays live
# across later safepoints). Returns `(sub . st)`.
def xa_air_h2l_vs_hdr(v_op, st):
    hit = xa_air_h2l_vs_hdr_get(v_op, st)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), -5]], st)
        subr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248]], tail(hdrr))
        vs = xa_air_h2l_st_vs(tail(subr))
        return cons(
            head(subr),
            (
                tail(subr)
                if ((vs is None) or (not al_eq(xa_air_v_op_tag(v_op), sym("var"))))
                else xa_air_h2l_st_set_vs(
                    tail(subr),
                    xa_air_h2l_vs_with(vs, 2, xa_sb_put(xa_air_v_op_arg1(v_op), head(subr), vs[2]))
                )
            )
        )

# Exact constant length a dominating fact proved for the vector whose length read produced `dst`, else nil:
# the length folds to that constant instead of reloading the header count.
def xa_air_h2l_vs_len_known(dst, st):
    vs = xa_air_h2l_st_vs(st)
    if ((vs is None) or (dst is None)):
        return None
    else:
        return xa_sb_get_val(dst, vs[9])

# Non-negative index a negative constant index normalized to (`E + k` for a value of proven exact length
# `E`), else nil: the read lowers as that constant index, with no runtime index resolution.
def xa_air_h2l_vs_negk(dst, st):
    vs = xa_air_h2l_st_vs(st)
    if ((vs is None) or (dst is None)):
        return None
    else:
        return xa_sb_get_val(dst, vs[10])

# True when element read `dst` was proven in bounds of the plain-vector length.
def xa_air_h2l_vs_inb_p(dst, st):
    vs = xa_air_h2l_st_vs(st)
    return ((xa_sb_has_p(dst, vs[1]) if (not (dst is None)) else None) if (not (vs is None)) else None)

# Start lowering block `b`: the published headers are those at the end of its immediate dominator when that block
# was already lowered (blocks lower in index order), else none; plus the subtag a fused vector test published for its
# true edge into `b` (`xa-air-h2l-emit-is-br`).
def xa_air_h2l_vs_enter(b, st):
    vs = xa_air_h2l_st_vs(st)
    if (vs is None):
        return st
    else:
        d = (None if al_num_eq(b, 0) else xa_sb_get_val(b, vs[4]))
        cur0 = (None if (d is None) else xa_sb_get_val(d, vs[3]))
        cur1 = ({} if (cur0 is None) else cur0)
        eh = xa_sb_get_val(b, vs[6])
        return xa_air_h2l_st_set_vs(
            st,
            xa_air_h2l_vs_with(vs, 2, (cur1 if (eh is None) else xa_sb_put(head(eh), tail(eh), cur1)))
        )

# Blocks whose `br` terminator only tests the vector-family `h.is` the block computes last: block index ->
# `(cvar x-op subtags t-name f-name t-idx src)`. The test result has no other use, neither target takes arguments, and the
# true target has no other predecessor (nor an instruction operand naming it), so the subtag the fused test loads
# dominates that target (`xa-air-h2l-emit-is-br`).
def xa_air_h2l_fuse_blocks(blocks, nb, blkidx, emap, irefs):
    cands = xa_air_h2l_fuse_cands(blocks, 0, nb, blkidx, emap, irefs, {})
    if al_num_eq(al_len(cands), 0):
        return cands
    else:
        ks = map_keys(cands)
        uses = xa_air_h2l_fuse_uses(blocks, 0, nb, xa_air_h2l_fuse_cvars(ks, cands, {}), {})
        return xa_air_h2l_fuse_keep(ks, cands, uses, {})

# Collect `xa-air-h2l-fuse-cand` entries of blocks `b..nb-1` into `acc`.
def xa_air_h2l_fuse_cands(blocks, b, nb, blkidx, emap, irefs, acc):
    if (b >= nb):
        return acc
    else:
        c = xa_air_h2l_fuse_cand(al_vec_ref(blocks, b), blkidx, emap, irefs)
        return xa_air_h2l_fuse_cands(blocks, al_wrap((b + 1)), nb, blkidx, emap, irefs, (acc if (c is None) else xa_sb_put(b, c, acc)))

# Fusion entry of one block (see `xa-air-h2l-fuse-blocks`; the single-use check comes later), else nil.
def xa_air_h2l_fuse_cand(blk, blkidx, emap, irefs):
    term = xa_air_blk_term(blk)
    insts = xa_air_blk_insts(blk)
    n = al_len(insts)
    targs = (None if (term is None) else xa_air_term_args(term))
    if ((term is None) or
        al_num_eq(n, 0) or
        (not al_equal(str(xa_air_term_op(term)), "br")) or
        (not al_num_eq(xa_list_len(targs), 3))):
        return None
    else:
        cop = nth(0, targs)
        tref = nth(1, targs)
        fref = nth(2, targs)
        ins = al_vec_ref(insts, al_wrap((n - 1)))
        dsts = xa_air_inst_dsts(ins)
        iargs = xa_air_inst_args(ins)
        kd = (
            str(xa_air_v_op_arg1(nth(0, iargs)))
            if (al_num_eq(xa_list_len(iargs), 2) and al_eq(xa_air_v_op_tag(nth(0, iargs)), sym("imm-kind")))
            else None
        )
        if (al_eq(xa_air_v_op_tag(cop), sym("var")) and
            al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(fref), sym("blk-ref")) and
            (nth(2, tref) is None) and
            (nth(2, fref) is None) and
            (not al_equal(nth(1, tref), nth(1, fref))) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(head(head(dsts)), xa_air_v_op_arg1(cop)) and
            al_equal(str(xa_air_inst_op(ins)), "h.is") and
            (not (kd is None)) and
            al_truthy(xa_air_h2l_mp_vec_fam_p(kd)) and
            al_eq(xa_air_v_op_tag(nth(1, iargs)), sym("var")) and
            al_truthy((lambda edges: (pairp(edges) and al_bool((tail(edges) is None))))(emap.get(nth(1, tref)))) and
            (xa_sb_get_val(nth(1, tref), irefs) is None) and
            al_truthy(xa_sb_has_p(nth(1, tref), blkidx))):
            return [
                xa_air_v_op_arg1(cop),
                nth(1, iargs),
                tail(xa_air_h2l_kind_spec(kd)),
                nth(1, tref),
                nth(1, fref),
                xa_sb_get_val(nth(1, tref), blkidx),
                xa_air_inst_src(ins)
            ]
        else:
            return None

# Set of the candidates' test result names.
def xa_air_h2l_fuse_cvars(ks, cands, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_h2l_fuse_cvars(tail(ks), cands, xa_sb_put(head(xa_sb_get_val(head(ks), cands)), True, acc))

# Count the operand uses of the names in `cset` across every instruction and terminator of blocks `b..nb-1`.
def xa_air_h2l_fuse_uses(blocks, b, nb, cset, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        a1 = xa_air_h2l_fuse_uses_insts(insts, 0, al_len(insts), cset, acc)
        return xa_air_h2l_fuse_uses(blocks, al_wrap((b + 1)), nb, cset, (a1 if (term is None) else xa_air_h2l_fuse_count_ops(xa_air_term_args(term), cset, a1)))

# Count candidate uses in the operands of instructions `i..n-1`.
def xa_air_h2l_fuse_uses_insts(insts, i, n, cset, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_h2l_fuse_uses_insts(insts, al_wrap((i + 1)), n, cset, xa_air_h2l_fuse_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), cset, acc))

# Count candidate `var` operands, including those inside `blk-ref` argument lists and `sw-arm` groups.
def xa_air_h2l_fuse_count_ops(ops, cset, acc):
    if (ops is None):
        return acc
    else:
        o = head(ops)
        if (not pairp(o)):
            return xa_air_h2l_fuse_count_ops(tail(ops), cset, acc)
        elif al_eq(head(o), sym("var")):
            nm = nth(1, o)
            return xa_air_h2l_fuse_count_ops(tail(ops), cset, (
                xa_sb_put(
                    nm,
                    al_wrap((1 + (xa_sb_get_val(nm, acc) if al_truthy(xa_sb_has_p(nm, acc)) else 0))),
                    acc
                )
                if al_truthy(xa_sb_has_p(nm, cset))
                else acc
            ))
        elif al_eq(head(o), sym("blk-ref")):
            return xa_air_h2l_fuse_count_ops(xa_append_fast(nth(2, o), tail(ops)), cset, acc)
        elif al_eq(head(o), sym("sw-arm")):
            return xa_air_h2l_fuse_count_ops(cons(nth(2, o), tail(ops)), cset, acc)
        else:
            return xa_air_h2l_fuse_count_ops(tail(ops), cset, acc)

# Keep the candidates whose test result is used exactly once (by their own `br`).
def xa_air_h2l_fuse_keep(ks, cands, uses, acc):
    if (ks is None):
        return acc
    else:
        c = xa_sb_get_val(head(ks), cands)
        return xa_air_h2l_fuse_keep(tail(ks), cands, uses, (xa_sb_put(head(ks), c, acc) if al_equal(xa_sb_get_val(head(c), uses), 1) else acc))

# Lower a fused vector-family test and `br` (`xa-air-h2l-fuse-blocks` entry `fz`) into tag-5 and header-subtag
# branches straight to the targets, publishing the loaded subtag for the true target, whose only predecessor this
# test is: its first vector read reuses the subtag instead of reloading the header.
def xa_air_h2l_emit_is_br(fz, st):
    x_op = xa_air_h2l_subst_op(nth(1, fz), xa_air_h2l_st_subst(st))
    subtags = nth(2, fz)
    tblk = nth(3, fz)
    fblk = nth(4, fz)
    src = nth(6, fz)
    st0 = xa_air_h2l_st_set_src(st, src)
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st0)
    tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    t5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 5]], tail(tr))
    brh = xa_air_h2l_fresh_blk(tail(t5r))
    hblk = head(brh)
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(hblk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(t5r), hblk, None, fblk, None, src), __th_1))
    )(tail(brh))
    hr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), -5]], st1)
    sr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 248]], tail(hr))
    st2 = xa_air_h2l_emit_subtag_br(head(sr), subtags, tblk, fblk, src, tail(sr))
    vs = xa_air_h2l_st_vs(st2)
    if ((vs is None) or (not al_eq(xa_air_v_op_tag(x_op), sym("var")))):
        return st2
    else:
        return xa_air_h2l_st_set_vs(
            st2,
            xa_air_h2l_vs_with(vs, 6, xa_sb_put(nth(5, fz), cons(xa_air_v_op_arg1(x_op), head(sr)), vs[6]))
        )

# Branch on masked subtag `subv`: each listed subtag jumps to `tblk`, and a mismatch of the last one to `fblk`.
def xa_air_h2l_emit_subtag_br(subv, subtags, tblk, fblk, src, st):
    cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), subv], [sym("imm-i"), head(subtags)]], st)
    if (tail(subtags) is None):
        return xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), tblk, None, fblk, None, src), tail(cr))
    else:
        brn = xa_air_h2l_fresh_blk(tail(cr))
        __th_1 = tail(brn)
        __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), tblk, None, head(brn), None, src), __th_1)
        __th_3 = xa_air_h2l_open_blk(head(brn), None, None, __th_2)
        return xa_air_h2l_emit_subtag_br(subv, tail(subtags), tblk, fblk, src, __th_3)

# Copy of the 9-slot vector shape state `vs` with slot `i` replaced by `v`.
def xa_air_h2l_vs_with(vs, i, v):
    return [
        (v if al_num_eq(i, 0) else vs[0]),
        (v if al_num_eq(i, 1) else vs[1]),
        (v if al_num_eq(i, 2) else vs[2]),
        (v if al_num_eq(i, 3) else vs[3]),
        (v if al_num_eq(i, 4) else vs[4]),
        (v if al_num_eq(i, 5) else vs[5]),
        (v if al_num_eq(i, 6) else vs[6]),
        (v if al_num_eq(i, 7) else vs[7]),
        (v if al_num_eq(i, 8) else vs[8]),
        (v if al_num_eq(i, 9) else vs[9]),
        (v if al_num_eq(i, 10) else vs[10])
    ]

# Add each skipped read's `result -> reused result` pair to the refine/check substitution map.
def xa_air_h2l_vs_merge_subst(ks, cse, subst):
    if (ks is None):
        return subst
    else:
        return xa_air_h2l_vs_merge_subst(tail(ks), cse, xa_sb_put(head(ks), xa_sb_get_val(head(ks), cse), subst))

# Finish lowering block `b`: remember its published headers for the blocks it dominates.
def xa_air_h2l_vs_leave(b, st):
    vs = xa_air_h2l_st_vs(st)
    if (vs is None):
        return st
    else:
        return xa_air_h2l_st_set_vs(st, xa_air_h2l_vs_with(vs, 3, xa_sb_put(b, vs[2], vs[3])))

# Legalize one AIR-H function into AIR-L using module data kinds: check the consumed-builder freeze sites
# (xa-air-sbf-fn), peel small block-0 u64 loops when Pass B unboxes at least one param, seed kinds/substs,
# compute f64/u64 box elision, lower all blocks, and rebuild indices.
def xa_air_h2l_fn_with_data(fn0, data_map):
    fn_base = xa_air_sbf_fn(xa_air_wproof_gate(fn0, data_map))
    fn_peeled = xa_word_u64_peel_entry(fn_base, data_map)
    return xa_air_h2l_fn_core(fn_peeled, fn_base, data_map)

def xa_air_h2l_fn_core(fn, fn_base, data_map):
    fparams = xa_air_fn_params(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    blkidx = xa_air_fn_blkidx(fn)
    sr = xa_air_h2l_seed_blks_u(blocks, 0, nb, fparams, None, 0, 0, {}, {}, None, {}, 0, data_map)
    meta = xa_air_h2l_scan_meta_u(blocks, 0, nb, None, 0, 0, head(sr), valtbl, {}, {}, None, sym("none"))
    escan = head(meta)
    kmap1 = (
        nth(1, sr)
        if (nb <= 1)
        else xa_air_h2l_prop_multi_pred(blocks, nb, escan, xa_air_h2l_prop_single_pred(blocks, 1, nb, head(escan), tail(escan), nth(1, sr)))
    )
    has_reg = nth(1, meta)
    has_f64 = nth(4, sr)
    has_claim = al_or(nth(5, sr), lambda: al_bool((not (xa_air_wproof_tbl(data_map) is None))))
    vsr = (
        None
        if (al_truthy(has_reg) or (al_len(tail(escan)) > 0))
        else xa_air_h2l_vs_analyze(fn, head(sr), valtbl, data_map, nth(2, meta))
    )
    subst0 = (
        head(sr)
        if (vsr is None)
        else xa_air_h2l_vs_merge_subst(map_keys(head(vsr)), head(vsr), head(sr))
    )
    em0 = {}
    finfo = (
        [em0, None, em0]
        if (nth(2, sr) is None)
        else xa_air_h2l_f64_sites(reverse(nth(2, sr)), valtbl, blocks, subst0, kmap1, {}, None, {})
    )
    fsel = (
        [em0, em0, None, em0, em0]
        if (al_truthy(has_reg) or (not al_truthy(has_f64)) or (nb <= 1))
        else xa_air_h2l_fp_select(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, head(finfo))
    )
    conv0 = head(fsel)
    bpm = nth(2, fsel)
    pbox = nth(2, finfo)
    elide_m = (
        em0
        if (nth(1, finfo) is None)
        else xa_air_h2l_f64_elide_set(blocks, nb, valtbl, subst0, kmap1, conv0, bpm, finfo, nth(4, fsel))
    )
    o2_p = (
        al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact"))))
        if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt"))
        else None
    )
    uvals0 = (xa_air_h2l_reserve_params(fparams, valtbl) if al_truthy(nth(6, sr)) else None)
    st0a = xa_air_h2l_st_set_o2(
        xa_air_h2l_st_set_elidebox(
            xa_air_h2l_st_set_kinds(xa_air_h2l_mk_st(uvals0, blkidx, subst0), kmap1, data_map),
            elide_m
        ),
        o2_p
    )
    lc = nth(3, sr)
    st0l = xa_air_h2l_st_set_localf(
        st0a,
        (lc if al_num_eq(al_len(lc), 0) else xa_air_h2l_localf_prune(blocks, 0, nb, lc))
    )
    st0v = (
        st0l
        if (vsr is None)
        else xa_air_h2l_st_set_vs(
            st0l,
            xa_air_h2l_vs_with(tail(vsr), 7, xa_air_h2l_fuse_blocks(blocks, nb, blkidx, head(escan), tail(escan)))
        )
    )
    st0b = (xa_air_h2l_st_set_traptype(st0v, sym("no-share")) if al_truthy(has_reg) else st0v)
    fpn = (
        None
        if al_num_eq(al_len(conv0), 0)
        else xa_air_h2l_fp_names(map_keys(conv0), nth(1, fsel), {}, {}, st0b)
    )
    fp = (None if (fpn is None) else [head(head(fpn)), tail(head(fpn)), bpm, nth(3, fsel)])
    st0f = (st0b if (fpn is None) else tail(fpn))
    ur = xa_word_u64_init(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, data_map, has_reg, conv0, st0f)
    up = head(ur)
    st0 = tail(ur)
    if ((up is None) and (not al_eq(fn, fn_base))):
        return xa_air_h2l_fn_core(fn_base, fn_base, data_map)
    else:
        seed = ((em0 if (fp is None) else nth(1, fp)) if al_num_eq(al_len(pbox), 0) else (pbox if (fp is None) else xa_air_h2l_merge_maps(map_keys(pbox), pbox, nth(1, fp))))
        st1 = xa_air_h2l_blks_loop(blocks, 0, nb, valtbl, fp, up, seed, st0)
        tt = xa_air_h2l_st_traptype(st1)
        st2 = (xa_air_h2l_emit_shared_trap_blks(tt, st1) if pairp(tt) else st1)
        rblks0 = reverse(xa_air_h2l_st_fblks(st2))
        raw_blks = (xa_air_wproof_strip_raw(rblks0) if al_truthy(has_claim) else rblks0)
        bi = xa_air_l_build_blks_loop(raw_blks, 0, None, None, None, em0, None, 0, em0)
        return xa_air_h2l_contract_fn(
            xa_air_mk_fn(
                xa_air_fn_name(fn),
                (xa_air_wproof_strip_ps(fparams) if al_truthy(has_claim) else fparams),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_list_to_vec(nth(0, bi)),
                nth(1, bi),
                nth(2, bi),
                nth(3, bi),
                xa_dws_h2l_remap_locals(xa_air_fn_attrs(fn), xa_air_h2l_st_f64map(st2))
            )
        )

# Legalize a standalone AIR-H function into AIR-L with an empty module data-kind map.
def xa_air_h2l_fn(fn):
    return xa_air_h2l_fn_with_data(fn, {})

# Legalize every function in a module from AIR-H to AIR-L in order.
def xa_air_h2l_fns_loop(fns, data_map, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_h2l_fns_loop(tail(fns), data_map, cons(xa_air_h2l_fn_with_data(head(fns), data_map), acc))

# Legalize an entire AIR-H module into AIR-L and recompute exact interprocedural effect summaries on the
# lowered functions.
def xa_air_h2l_mod(hmod):
    wcr = xa_air_wproof_certify_fns(
        xa_air_mod_funcs(hmod),
        xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod), {})
    )
    fns1 = xa_air_h2l_fns_loop(head(wcr), tail(wcr), None)
    priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod), "privileged")
    fns = xa_air_l_fix_effects_opts(fns1, priv_p)
    return xa_air_ok(xa_air_mk_mod(xa_air_mod_name(hmod), xa_air_mod_data(hmod), fns, xa_air_mod_attrs(hmod)))

# Public API: lower module forms to AIR-H, verify, legalize to AIR-L, and verify the resulting AIR-L module.
def xa_air_lower_to_l_mod_forms(mod_name, forms, top_fn_name):
    hr = xa_air_lower_mod_forms(mod_name, forms, top_fn_name)
    if al_truthy(xa_air_err_p(hr)):
        return hr
    else:
        hmod = tail(hr)
        priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod), "privileged")
        vr1 = xa_air_verify_mod_opts(hmod, priv_p)
        if (head(vr1) is None):
            return xa_air_err(xa_air_l_join_errs(nth(1, vr1), ""))
        else:
            lr = xa_air_h2l_mod(hmod)
            if al_truthy(xa_air_err_p(lr)):
                return lr
            else:
                lmod = tail(lr)
                vr2 = xa_air_verify_mod_opts(lmod, priv_p)
                if (head(vr2) is None):
                    return xa_air_err(xa_air_l_join_errs(nth(1, vr2), ""))
                else:
                    return xa_air_ok(lmod)

# Public API: lower module forms to verified AIR-L using the default `xa_main` entry function name.
def xa_air_lower_to_l_forms(mod_name, forms):
    return xa_air_lower_to_l_mod_forms(mod_name, forms, "xa_main")

# Public API: parse an ALIEN source string, lower and verify to AIR-L, and pretty-print as AIR text.
def xa_air_lower_to_l_text(mod_name, src):
    if (not stringp(src)):
        return xa_air_err("air-lower: expected string source")
    else:
        forms = xa_std_parse_lisp(src)
        lr = xa_air_lower_to_l_forms(mod_name, forms)
        if al_truthy(xa_air_err_p(lr)):
            return lr
        else:
            return xa_air_ok(xa_air_print_mod(tail(lr)))

