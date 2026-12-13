# [Alien pure view (python) | 188 fns, 0 structs | 0 effectful]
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

# Retrieves known facts for an AIR-H operand from the fact-map or directly from immediate tags.
def xa_air_opt_h_op_facts(opnd, fm):
    if (not pairp(opnd)):
        return None
    else:
        tag = head(opnd)
        if al_eq(tag, sym("var")):
            return xa_air_opt_fmap_get(fm, nth(1, opnd))
        elif al_eq(tag, sym("imm-nil")):
            return [["tag", 7]]
        elif (al_eq(tag, sym("imm-t")) or al_eq(tag, sym("imm-sym"))):
            return [["kind", "symbol"]]
        else:
            return None

# Seeds a block's entry fact-map with facts already annotated on its SSA block parameters.
def xa_air_opt_h_seed_params(params, fm):
    if (params is None):
        return fm
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        pf = xa_air_v_param_facts(p)
        return xa_air_opt_h_seed_params(tail(params), xa_air_opt_fmap_add_list(fm, nm, pf))

# Filter unreachable predecessors only when the rank map is supplied. The CFG already deduplicates edges.
# local
def xa_air_opt_h_filter_rpreds(preds, rpo_num, acc):
    if (preds is None):
        return reverse(acc)
    else:
        p = head(preds)
        return xa_air_opt_h_filter_rpreds(tail(preds), rpo_num, (cons(p, acc) if al_truthy(xa_air_opt_rn_has(rpo_num, p)) else acc))

# The common fully reachable CFG can share its predecessor list directly.
# local
def xa_air_opt_h_rpreds(preds, rpo_num):
    if ((rpo_num is None) or (preds is None)):
        return preds
    elif (tail(preds) is None):
        if al_truthy(xa_air_opt_rn_has(rpo_num, head(preds))):
            return preds
        else:
            return None
    else:
        return xa_air_opt_h_filter_rpreds(preds, rpo_num, None)

# Checks whether every reachable predecessor has finished single-pass RPO fact propagation.
def xa_air_opt_h_all_done_p(preds, done_m):
    if (preds is None):
        return True
    elif (not (head(preds) in done_m)):
        return None
    else:
        return xa_air_opt_h_all_done_p(tail(preds), done_m)

# Read a saved block exit or pre-catch field. An unprocessed predecessor has no snapshot.
# local
def xa_air_opt_h_exit_field(exits, block, field):
    snapshot = exits.get(block)
    if (snapshot is None):
        return None
    else:
        return al_vec_ref(snapshot, field)

# Intersects exit fact-maps across all reachable predecessors of a CFG merge block.
def xa_air_opt_h_inter_preds_fm(preds, exit_m, acc):
    if (preds is None):
        return acc
    else:
        pf = xa_air_opt_h_exit_field(exit_m, head(preds), 0)
        return xa_air_opt_h_inter_preds_fm(tail(preds), exit_m, xa_air_opt_fmap_inter(acc, pf))

# Intersects exit checked-value maps across all reachable predecessors so reused checks dominate the join.
def xa_air_opt_h_inter_preds_chk(preds, exits, acc):
    if (preds is None):
        return acc
    else:
        pc = xa_air_opt_h_exit_field(exits, head(preds), 1)
        return xa_air_opt_h_inter_preds_chk(tail(preds), exits, xa_air_opt_fmap_inter(acc, pc))

# Projects incoming branch-argument facts from one predecessor onto the target block's parameter names.
def xa_air_opt_h_edge_param_facts(arg_ops, bparams, pred_fm, acc_m):
    if ((arg_ops is None) or (bparams is None)):
        return acc_m
    else:
        bp = head(bparams)
        bnm = xa_air_v_param_name(bp)
        af = xa_air_opt_h_op_facts(head(arg_ops), pred_fm)
        return xa_air_opt_h_edge_param_facts(tail(arg_ops), tail(bparams), pred_fm, (acc_m if (af is None) else map_put(acc_m, bnm, af)))

# Intersects incoming edge-argument fact maps across multiple predecessors for each block parameter.
def xa_air_opt_h_inter_param_maps(bparams, m1, m2, acc):
    if (bparams is None):
        return acc
    else:
        bnm = xa_air_v_param_name(head(bparams))
        fl1 = m1.get(bnm)
        fl2 = m2.get(bnm)
        if ((fl1 is None) or (fl2 is None)):
            return xa_air_opt_h_inter_param_maps(tail(bparams), m1, m2, acc)
        else:
            common = xa_air_opt_facts_inter_loop(fl1, fl2, None)
            return xa_air_opt_h_inter_param_maps(tail(bparams), m1, m2, (acc if (common is None) else map_put(acc, bnm, common)))

# Collects and intersects incoming branch-argument facts across all non-handler incoming edges.
def xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, cur, has_any):
    if (in_edges is None):
        if al_truthy(has_any):
            return cur
        else:
            return {}
    else:
        ed = head(in_edges)
        pred = head(ed)
        arg_ops = nth(1, ed)
        handler_p = nth(2, ed)
        pfm = xa_air_opt_h_exit_field(exit_m, pred, 0)
        if (al_truthy(handler_p) or (arg_ops is None)):
            return {}
        elif (pfm is None):
            return xa_air_opt_h_collect_in_param_facts(tail(in_edges), bparams, exit_m, cur, has_any)
        else:
            pm = xa_air_opt_h_edge_param_facts(arg_ops, bparams, pfm, {})
            if (has_any is None):
                return xa_air_opt_h_collect_in_param_facts(tail(in_edges), bparams, exit_m, pm, True)
            else:
                return xa_air_opt_h_collect_in_param_facts(tail(in_edges), bparams, exit_m, xa_air_opt_h_inter_param_maps(bparams, cur, pm, {}), True)

# Installs intersected incoming edge-argument facts for a block's parameters into its entry fact-map.
def xa_air_opt_h_apply_edge_pfacts(bparams, pm, fm):
    if (bparams is None):
        return fm
    else:
        bnm = xa_air_v_param_name(head(bparams))
        fl = pm.get(bnm)
        return xa_air_opt_h_apply_edge_pfacts(tail(bparams), pm, (fm if (fl is None) else xa_air_opt_fmap_add_list(fm, bnm, fl)))

# Propagates (kind pair) up the h.car/h.cdr provenance chain once a child value is proven non-nil.
def xa_air_opt_h_add_carcdr_parents(v, carcdr_m, fm, steps):
    if ((steps >= 16) or al_num_eq(al_len(carcdr_m), 0)):
        return fm
    else:
        p = carcdr_m.get(v)
        if (p is None):
            return fm
        else:
            return xa_air_opt_h_add_carcdr_parents(p, carcdr_m, xa_air_opt_fmap_add(fm, p, ["kind", "pair"]), al_wrap((steps + 1)))

# Refines a single-predecessor block's entry fact-map along the true edge of an h.is or h.null? branch,
# records internal `non-nil` along the false edge of an h.null? branch, propagates (kind pair) up any h.car/h.cdr
# provenance chain when a value is proven non-nil, and on the true edge of `h.eq a b` shares each operand's type
# facts with the other.
def xa_air_opt_h_branch_edge_fact(pred_blk, cur_bname, cond_m, carcdr_m, fm):
    term = xa_air_blk_term(pred_blk)
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br")):
        targs = xa_air_term_args(term)
        c_op = nth(0, targs)
        t_ref = nth(1, targs)
        f_ref = nth(2, targs)
        t_name = xa_air_v_op_arg1(t_ref)
        f_name = xa_air_v_op_arg1(f_ref)
        if (al_eq(xa_air_v_op_tag(c_op), sym("var")) and (not al_equal(t_name, f_name))):
            ci = cond_m.get(xa_air_v_op_arg1(c_op))
            if (ci is None):
                return fm
            elif al_equal(cur_bname, t_name):
                if al_eq(head(ci), sym("is")):
                    kf = xa_air_opt_h_kind_to_fact(nth(1, ci))
                    vn = nth(2, ci)
                    if (kf is None):
                        return fm
                    else:
                        fm1 = xa_air_opt_fmap_add(fm, vn, kf)
                        if al_truthy(xa_air_opt_h_facts_non_nil_p([kf])):
                            return xa_air_opt_h_add_carcdr_parents(vn, carcdr_m, fm1, 0)
                        else:
                            return fm1
                elif al_eq(head(ci), sym("null")):
                    return xa_air_opt_fmap_add(fm, nth(1, ci), ["tag", 7])
                elif al_eq(head(ci), sym("eq")):
                    return xa_air_opt_h_eq_edge_facts(fm, carcdr_m, nth(1, ci), nth(2, ci))
                else:
                    return fm
            elif (al_equal(cur_bname, f_name) and al_eq(head(ci), sym("null"))):
                vn = nth(1, ci)
                fm1 = xa_air_opt_fmap_add(fm, vn, "non-nil")
                return xa_air_opt_h_add_carcdr_parents(vn, carcdr_m, fm1, 0)
            else:
                return fm
        else:
            return fm
    else:
        return fm

# Keeps only representation facts (fix, kind, tag, non-nil) that hold for every word identical to a value.
def xa_air_opt_h_type_facts(flist, acc):
    if (flist is None):
        return acc
    else:
        f = head(flist)
        return xa_air_opt_h_type_facts(tail(flist), (
            cons(f, acc)
            if (al_equal(f, "fix") or
                al_equal(f, "non-nil") or
                (pairp(f) and (al_equal(head(f), "kind") or al_equal(head(f), "tag"))))
            else acc
        ))

# True edge of `h.eq a b`: both operands are the same word, so each var operand inherits the other's representation
# facts, and a non-nil operand proves pair sources along both operands' h.car/h.cdr provenance chains.
def xa_air_opt_h_eq_edge_facts(fm, carcdr_m, a_op, b_op):
    af = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(a_op, fm), None)
    bf = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(b_op, fm), None)
    an = (xa_air_v_op_arg1(a_op) if al_eq(xa_air_v_op_tag(a_op), sym("var")) else None)
    bn = (xa_air_v_op_arg1(b_op) if al_eq(xa_air_v_op_tag(b_op), sym("var")) else None)
    fm1 = (fm if (an is None) else xa_air_opt_fmap_add_list(fm, an, bf))
    fm2 = (fm1 if (bn is None) else xa_air_opt_fmap_add_list(fm1, bn, af))
    if (al_truthy(xa_air_opt_h_facts_non_nil_p(af)) or al_truthy(xa_air_opt_h_facts_non_nil_p(bf))):
        fm3 = (fm2 if (an is None) else xa_air_opt_h_add_carcdr_parents(an, carcdr_m, fm2, 0))
        if (bn is None):
            return fm3
        else:
            return xa_air_opt_h_add_carcdr_parents(bn, carcdr_m, fm3, 0)
    else:
        return fm2

# Maps known call.rt runtime primitive names to their statically guaranteed return kind/fixnum fact.
def xa_air_opt_h_rt_proven_fact(rtn):
    if (not (xa_air_rt_simd_fact(rtn) is None)):
        return xa_air_rt_simd_fact(rtn)
    elif (al_equal(rtn, "rt_b_f64") or
        al_equal(rtn, "rt_b_f64_i64") or
        al_equal(rtn, "rt_b_f64_add") or
        al_equal(rtn, "rt_b_f64_sub") or
        al_equal(rtn, "rt_b_f64_mul") or
        al_equal(rtn, "rt_b_f64_div") or
        al_equal(rtn, "rt_b_f64_sqrt") or
        al_equal(rtn, "rt_b_f64_floor") or
        al_equal(rtn, "rt_b_f64_ceil") or
        al_equal(rtn, "rt_b_f64_trunc") or
        al_equal(rtn, "rt_f64_box") or
        al_equal(rtn, "rt_b_f64_vec_ref") or
        al_equal(xa_word_rt_kind(rtn), "f64") or
        al_equal(rtn, "rt_b_f32_vec_ref") or
        al_equal(rtn, "rt_b_f32_vec_sum") or
        al_equal(rtn, "rt_b_f32_vec_dot") or
        al_equal(rtn, "rt_b_f64_vec_sum") or
        al_equal(rtn, "rt_b_f64_vec_dot") or
        al_equal(rtn, "rt_ffi_read_f64") or
        al_equal(rtn, "rt_ffi_read_f32") or
        al_equal(rtn, "rt_ffi_f64_dot_ptr")):
        return ["kind", "f64"]
    elif (al_equal(rtn, "rt_b_f64_to_str") or
        al_equal(rtn, "rt_b_number_to_string") or
        al_equal(rtn, "rt_b_substring") or
        al_equal(rtn, "rt_b_str") or
        al_equal(rtn, "rt_b_string_downcase") or
        al_equal(rtn, "rt_b_string_append") or
        al_equal(xa_word_rt_kind(rtn), "string") or
        al_equal(rtn, "rt_str_append2") or
        al_equal(rtn, "rt_b_symbol_to_string") or
        al_equal(rtn, "rt_b_string_ref") or
        al_equal(rtn, "rt_b_string_join") or
        al_equal(rtn, "rt_b_slice_to_string") or
        al_equal(rtn, "rt_b_format_sexp") or
        al_equal(rtn, "rt_b_sha256") or
        al_equal(rtn, "rt_str_range_to_str") or
        al_equal(rtn, "rt_b_mmap_file") or
        al_equal(rtn, "rt_b_read_file") or
        al_equal(rtn, "rt_b_bytes_concat") or
        al_equal(rtn, "rt_b_bytes_byte") or
        al_equal(rtn, "rt_ffi_read_str")):
        return ["kind", "string"]
    elif (al_equal(rtn, "rt_b_string_length") or
        al_equal(rtn, "rt_b_vec_len") or
        al_equal(rtn, "rt_b_char_code") or
        al_equal(rtn, "rt_b_char_code_at") or
        al_equal(rtn, "rt_b_map_len") or
        al_equal(rtn, "rt_b_f64_vec_len") or
        al_equal(rtn, "rt_b_i64_vec_len") or
        al_equal(rtn, "rt_b_i32_vec_len") or
        al_equal(rtn, "rt_b_f32_vec_len") or
        al_equal(rtn, "rt_b_u8_vec_len") or
        al_equal(rtn, "rt_b_i32_vec_ref") or
        al_equal(rtn, "rt_b_u8_vec_ref") or
        al_equal(rtn, "rt_b_len") or
        al_equal(rtn, "rt_b_length") or
        al_equal(rtn, "rt_b_string_find") or
        al_equal(rtn, "rt_b_bytes_skip_ws") or
        al_equal(rtn, "rt_b_bytes_scan_atom") or
        al_equal(rtn, "rt_b_bytes_find_byte") or
        al_truthy(xa_word_rt_fixres_p(rtn)) or
        al_equal(rtn, "rt_b_bytes_crc32c") or
        al_equal(rtn, "rt_b_i64_vec_count_distinct_sel") or
        al_equal(rtn, "rt_b_bytes_find_json_special") or
        al_equal(rtn, "rt_b_bytes_skip_json_ws") or
        al_equal(rtn, "rt_b_bytes_find_byte_in") or
        al_equal(rtn, "rt_b_bytes_find_non_ascii") or
        al_equal(rtn, "rt_b_bytes_find_html_special") or
        al_equal(rtn, "rt_ffi_read_u8") or
        al_equal(rtn, "rt_ffi_read_i64_fx") or
        al_equal(rtn, "rt_ffi_read_i32") or
        al_equal(rtn, "rt_ffi_read_u32") or
        al_equal(rtn, "rt_ffi_read_u32_be") or
        al_equal(rtn, "rt_ffi_memcpy") or
        al_equal(rtn, "rt_ffi_memset") or
        al_equal(rtn, "rt_ffi_find_json_special") or
        al_equal(rtn, "rt_ffi_skip_json_ws") or
        al_equal(rtn, "rt_ffi_copy_at") or
        al_equal(rtn, "rt_ffi_scan_copy_json_str") or
        al_equal(rtn, "rt_ffi_parse_i64_to") or
        al_equal(rtn, "rt_ffi_read_leb128_to") or
        al_equal(rtn, "rt_ffi_read_zigzag_to") or
        al_equal(rtn, "rt_ffi_read_zigzag_array") or
        al_equal(rtn, "rt_ffi_parse_f64_to") or
        al_equal(rtn, "rt_ffi_write_leb128") or
        al_equal(rtn, "rt_ffi_write_zigzag") or
        al_equal(rtn, "rt_ffi_write_zigzag_from") or
        al_equal(rtn, "rt_ffi_write_zigzag_array") or
        al_equal(rtn, "rt_ffi_write_bytes") or
        al_equal(rtn, "rt_ffi_write_i64_dec")):
        return "fix"
    elif (al_equal(rtn, "rt_ffi_write_i64") or
        al_equal(rtn, "rt_ffi_write_i32") or
        al_equal(rtn, "rt_ffi_write_u8") or
        al_equal(rtn, "rt_ffi_write_f64") or
        al_equal(rtn, "rt_ffi_write_f32") or
        al_equal(rtn, "rt_ffi_write_u32_be") or
        al_equal(rtn, "rt_ffi_write_u64_be")):
        return ["tag", 7]
    elif (al_equal(rtn, "rt_ffi_read_i64_vec") or
        al_equal(rtn, "rt_b_i64_vec_make") or
        al_equal(rtn, "rt_b_fd_mmap_read_i64_vec") or
        al_equal(rtn, "rt_b_i64_vec_from_list") or
        al_equal(rtn, "rt_b_i64_vec_set") or
        al_equal(rtn, "rt_b_bytes_to_i64_vec") or
        al_equal(rtn, "rt_fbip_i64_vec_set") or
        al_equal(rtn, "rt_b_i32_vec_hist") or
        al_truthy(xa_word_ntt_rt_p(rtn))):
        return ["kind", "i64-vec"]
    elif (al_equal(rtn, "rt_b_i32_vec_make") or
        al_equal(rtn, "rt_b_i32_vec_from_list") or
        al_equal(rtn, "rt_b_fd_mmap_read_i32_vec") or
        al_equal(rtn, "rt_b_bytes_to_i32_vec") or
        al_equal(rtn, "rt_b_i32_vec_set") or
        al_equal(rtn, "rt_fbip_i32_vec_set") or
        al_equal(rtn, "rt_b_i32_vec_filter_range") or
        al_equal(rtn, "rt_b_f64_vec_filter_sel") or
        al_equal(rtn, "rt_b_i32_vec_add") or
        al_equal(rtn, "rt_b_i32_vec_pack_cond") or
        al_equal(rtn, "rt_b_i32_vec_filter_sel")):
        return ["kind", "i32-vec"]
    elif (al_equal(rtn, "rt_b_f32_vec_make") or
        al_equal(rtn, "rt_b_f32_vec_from_list") or
        al_equal(rtn, "rt_b_fd_mmap_read_f32_vec") or
        al_equal(rtn, "rt_b_f32_vec_set") or
        al_equal(rtn, "rt_fbip_f32_vec_set") or
        al_equal(rtn, "rt_b_bytes_to_f32_vec") or
        al_equal(rtn, "rt_b_f32_vec_add") or
        al_equal(rtn, "rt_b_f32_vec_scale")):
        return ["kind", "f32-vec"]
    elif (al_equal(rtn, "rt_b_u8_vec_make") or
        al_equal(rtn, "rt_b_u8_vec_from_list") or
        al_equal(rtn, "rt_b_fd_mmap_read_u8") or
        al_equal(rtn, "rt_b_u8_vec_set") or
        al_equal(rtn, "rt_fbip_u8_vec_set") or
        al_equal(rtn, "rt_b_i32_vec_mask_range") or
        al_equal(rtn, "rt_b_u8_vec_copy_str") or
        al_equal(rtn, "rt_fbip_u8_vec_copy_str") or
        al_equal(rtn, "rt_b_f64_vec_mask_filter") or
        al_equal(rtn, "rt_b_u8_vec_copy_str_2d") or
        al_equal(rtn, "rt_fbip_u8_vec_copy_str_2d") or
        al_equal(rtn, "rt_b_u8_vec_blit_2d") or
        al_equal(rtn, "rt_fbip_u8_vec_blit_2d")):
        return ["kind", "u8-vec"]
    elif (al_equal(rtn, "rt_b_make_map") or
        al_equal(rtn, "rt_b_map_put") or
        al_equal(rtn, "rt_fbip_map_put") or
        al_equal(rtn, "rt_b_map_from_pairs") or
        al_equal(rtn, "rt_b_map_merge") or
        al_equal(rtn, "rt_b_map_del")):
        return ["kind", "map"]
    elif (al_equal(rtn, "rt_b_sym") or
        al_equal(rtn, "rt_b_string_to_symbol") or
        al_equal(rtn, "rt_str_range_to_sym") or
        al_equal(rtn, "rt_intern_buf_ptr") or
        al_equal(rtn, "rt_intern_buf")):
        return ["kind", "symbol"]
    elif (al_equal(rtn, "rt_b_f64_vec_from_list") or
        al_equal(rtn, "rt_b_f64_vec_set") or
        al_equal(rtn, "rt_fbip_f64_vec_set") or
        al_equal(rtn, "rt_b_f64_vec_add") or
        al_equal(rtn, "rt_b_f64_vec_mul") or
        al_equal(rtn, "rt_b_f64_vec_scale") or
        al_equal(rtn, "rt_b_f64_vec_axpy") or
        al_equal(rtn, "rt_fbip_f64_vec_axpy") or
        al_equal(rtn, "rt_b_fd_mmap_read_f64_vec") or
        al_equal(rtn, "rt_b_bytes_to_f64_vec") or
        al_equal(rtn, "rt_ffi_read_f64_vec") or
        al_equal(rtn, "rt_b_f64_vec_scatter_add") or
        al_equal(rtn, "rt_b_f64_vec_mul_add1") or
        al_equal(rtn, "rt_b_f64_vec_make")):
        return ["kind", "f64-vec"]
    else:
        return xa_word_rt_kind_fact(rtn)

# Derives the proven output kind/fixnum/tag fact of an AIR-H defining instruction via prefix-char dispatch.
def xa_air_opt_h_def_proven_fact(opstr, args):
    if (al_len(opstr) < 3):
        return None
    else:
        c0 = al_at(opstr, 0)
        c2 = al_at(opstr, 2)
        if al_num_eq(c0, 99):
            if (al_equal(opstr, "call.rt") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))):
                return xa_air_opt_h_rt_proven_fact(str(xa_air_v_op_arg1(nth(0, args))))
            else:
                return None
        elif (not al_num_eq(c0, 104)):
            return None
        elif al_num_eq(c2, 99):
            if al_equal(opstr, "h.const"):
                a0 = nth(0, args)
                if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                    al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0)))):
                    return "fix"
                elif al_eq(xa_air_v_op_tag(a0), sym("imm-nil")):
                    return ["tag", 7]
                elif (al_eq(xa_air_v_op_tag(a0), sym("imm-t")) or al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))):
                    return ["kind", "symbol"]
                else:
                    return None
            elif al_equal(opstr, "h.cons"):
                return ["kind", "pair"]
            elif al_equal(opstr, "h.clo.new"):
                return ["kind", "closure"]
            elif al_equal(opstr, "h.check"):
                return xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(nth(0, args)))
            else:
                return None
        elif al_num_eq(c2, 102):
            if al_equal(opstr, "h.f64.box"):
                return ["kind", "f64"]
            elif (al_equal(opstr, "h.fx.add") or
                al_equal(opstr, "h.fx.sub") or
                al_equal(opstr, "h.fx.mul") or
                al_equal(opstr, "h.fx.div") or
                al_equal(opstr, "h.fx.mod") or
                al_equal(opstr, "h.fx.and") or
                al_equal(opstr, "h.fx.or") or
                al_equal(opstr, "h.fx.xor") or
                al_equal(opstr, "h.fx.shl") or
                al_equal(opstr, "h.fx.shr")):
                return "fix"
            else:
                return None
        elif al_num_eq(c2, 109):
            if (al_equal(opstr, "h.map.put") or al_equal(opstr, "h.map.put.reuse")):
                return ["kind", "map"]
            else:
                return None
        elif al_num_eq(c2, 114):
            if al_equal(opstr, "h.refine"):
                return xa_air_v_op_arg1(nth(1, args))
            else:
                return None
        elif al_num_eq(c2, 115):
            if al_equal(opstr, "h.str.cat"):
                return ["kind", "string"]
            elif (al_equal(opstr, "h.str.len") or al_equal(opstr, "h.str.byte")):
                return "fix"
            else:
                return None
        elif al_num_eq(c2, 118):
            if al_equal(opstr, "h.vec.len"):
                return "fix"
            elif (al_equal(opstr, "h.vec.new") or
                al_equal(opstr, "h.vec.set") or
                al_equal(opstr, "h.vec.set.reuse")):
                return ["kind", "vec"]
            else:
                return None
        else:
            return None

# Builds the composite "var::kind" key used to remember dominating h.check outputs for copy reuse.
def xa_air_opt_h_chk_key(vn, kind):
    return xa_cat3(vn, "::", kind)

# Materializes a folded AIR-H b1 constant as (h.eq nil nil) for true or (h.eq nil t) for false.
def xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth_p):
    rhs = (
        [[sym("imm-nil")], [sym("imm-nil")]]
        if al_truthy(truth_p)
        else [[sym("imm-nil")], [sym("imm-t")]]
    )
    return xa_air_mk_inst(dsts, "h.eq", rhs, None, src, attrs)

# Extracts a known 61-bit fixnum constant from an 'imm-i operand or the propagated constant-int map.
def xa_air_opt_h_op_int_const(opnd, cint_m):
    if (not pairp(opnd)):
        return None
    elif al_eq(head(opnd), sym("imm-i")):
        v = nth(1, opnd)
        if (numberp(v) and (not f64p(v)) and al_truthy(xa_air_l_fixnum_fits(v))):
            return cons(True, v)
        else:
            return None
    elif al_eq(head(opnd), sym("var")):
        return xa_air_opt_pmap_get(cint_m, nth(1, opnd))
    else:
        return None

# Checks whether an operand is a constant integer in [-2^20, 2^20] for overflow-free shr1 addition proofs.
def xa_air_opt_h_op_small_const_p(opnd, cint_m):
    c = xa_air_opt_h_op_int_const(opnd, cint_m)
    return (
        al_bool((not (c is None))) and
        (al_bool((tail(c) >= -1048576)) and al_bool((tail(c) <= 1048576)))
    )

# Checks whether a 'var operand is known to come from a fixnum right-shift by 1..60 bits.
def xa_air_opt_h_op_shr1_p(opnd, shr1_m):
    return (
        xa_air_opt_pmap_has_p(shr1_m, xa_air_v_op_arg1(opnd))
        if al_eq(xa_air_v_op_tag(opnd), sym("var"))
        else None
    )

# Intersects two string-keyed maps, retaining only keys present in both with equal values.
def xa_air_opt_h_inter_sb_loop(keys, m1, m2, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        h1 = xa_sb_get(k, m1)
        h2 = xa_sb_get(k, m2)
        if ((not (h1 is None)) and (not (h2 is None)) and al_equal(tail(h1), tail(h2))):
            return xa_air_opt_h_inter_sb_loop(tail(keys), m1, m2, map_put(acc, k, tail(h1)))
        else:
            return xa_air_opt_h_inter_sb_loop(tail(keys), m1, m2, acc)

# Intersects two metadata maps (cint-m or shr1-m) at a CFG join, bailing out above xa-air-opt-join-limit.
def xa_air_opt_h_inter_sb(m1, m2):
    if (al_num_eq(al_len(m1), 0) or
        al_num_eq(al_len(m2), 0) or
        (al_len(m1) > xa_air_opt_join_limit()) or
        (al_len(m2) > xa_air_opt_join_limit())):
        return {}
    else:
        return xa_air_opt_h_inter_sb_loop(map_keys(m1), m1, m2, {})

# Intersects (cint-m . shr1-m) fixnum-range metadata pairs across all reachable predecessors.
def xa_air_opt_h_inter_preds_meta(rpreds, exits, cur):
    if (rpreds is None):
        return cur
    else:
        pm = xa_air_opt_h_exit_field(exits, head(rpreds), 2)
        if (pm is None):
            return cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty())
        else:
            return xa_air_opt_h_inter_preds_meta(tail(rpreds), exits, cons(xa_air_opt_pmap_inter(head(cur), head(pm)), xa_air_opt_pmap_inter(tail(cur), tail(pm))))

# Drops a redundant variable check by redirecting its uses to the first dominating checked value, if any.
# local
def xa_air_opt_h_facts_check_subst(subst, chk_m, d0, x_op, kind):
    xnm = xa_air_v_op_arg1(x_op)
    chkh = xa_air_opt_fmap_get(chk_m, xa_air_opt_h_chk_key(xnm, kind))
    rep = (xnm if (chkh is None) else head(chkh))
    return map_put(subst, d0, [sym("var"), rep])

# For a retained check, learns the source's kind and propagates non-nil evidence to its pair ancestors.
# local
def xa_air_opt_h_facts_check_source(xvar, kf, carcdr_m, fm):
    if (stringp(xvar) and (not (kf is None))):
        fm2a = xa_air_opt_fmap_add(fm, xvar, kf)
        if al_truthy(xa_air_opt_h_facts_non_nil_p([kf])):
            return xa_air_opt_h_add_carcdr_parents(xvar, carcdr_m, fm2a, 0)
        else:
            return fm2a
    else:
        return fm

# Infers an opcode's result fact, including fixnum add/sub when the range evidence rules out overflow.
# local
def xa_air_opt_h_facts_result(single_dst, opstr, args, cint_m, shr1_m):
    pf0 = (xa_air_opt_h_def_proven_fact(opstr, args) if al_truthy(single_dst) else None)
    if ((pf0 is None) and
        al_truthy(single_dst) and
        (al_equal(opstr, "h.add") or al_equal(opstr, "h.sub")) and
        pairp(args) and
        pairp(tail(args))):
        a0 = nth(0, args)
        a1 = nth(1, args)
        if ((al_truthy(xa_air_opt_h_op_small_const_p(a0, cint_m)) and
                al_truthy(xa_air_opt_h_op_shr1_p(a1, shr1_m))) or
            (al_truthy(xa_air_opt_h_op_small_const_p(a1, cint_m)) and
                al_truthy(xa_air_opt_h_op_shr1_p(a0, shr1_m)))):
            return "fix"
        else:
            return None
    else:
        return pf0

# Extends the fact map with result and successful-consumer evidence, then copies source facts through h.refine.
# local
def xa_air_opt_h_facts_def_map(opstr, d0, args, nfacts, post_fact, carcdr_m, fm):
    fm1 = (xa_air_opt_fmap_add_list(fm, d0, nfacts) if stringp(d0) else fm)
    fm1p = (
        fm1
        if (post_fact is None)
        else (
            lambda v:
                (
                    lambda k:
                        (
                            lambda f:
                                (xa_air_opt_h_add_carcdr_parents(v, carcdr_m, f, 0) if al_equal(k, "pair") else f)
                        )(xa_air_opt_fmap_add(fm1, v, ["kind", k]))
                )(tail(post_fact))
        )(head(post_fact))
    )
    if (al_equal(opstr, "h.refine") and
        stringp(d0) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        return xa_air_opt_fmap_add_list(fm1p, d0, xa_air_opt_fmap_get(fm1p, xa_air_v_op_arg1(head(args))))
    else:
        return fm1p

# Tracks pair ancestry through selectors and refinements, discarding it when the arena exits.
# local
def xa_air_opt_h_facts_carcdr_map(is_aexit, single_dst, opstr, d0, args, carcdr_m):
    if al_truthy(is_aexit):
        return {}
    elif (al_truthy(single_dst) and
        stringp(d0) and
        (al_equal(opstr, "h.car") or al_equal(opstr, "h.cdr")) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))):
        return map_put(carcdr_m, d0, xa_air_v_op_arg1(nth(0, args)))
    elif (al_truthy(single_dst) and
        stringp(d0) and
        al_equal(opstr, "h.refine") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        p = carcdr_m.get(xa_air_v_op_arg1(head(args)))
        if (p is None):
            return carcdr_m
        else:
            return map_put(carcdr_m, d0, p)
    else:
        return carcdr_m

# Remembers fixnum constants for later arithmetic range proofs.
# local
def xa_air_opt_h_facts_cint_map(opstr, d0, args, cint_m):
    if (stringp(d0) and al_equal(opstr, "h.const") and pairp(args)):
        c0 = xa_air_opt_h_op_int_const(nth(0, args), cint_m)
        if (c0 is None):
            return cint_m
        else:
            return xa_air_opt_pmap_put(cint_m, d0, tail(c0))
    else:
        return cint_m

# Remembers right shifts that bound the result's magnitude, preserving the bound through h.refine.
# local
def xa_air_opt_h_facts_shr1_map(opstr, d0, args, cint_m, shr1_m):
    if (stringp(d0) and al_equal(opstr, "h.fx.shr") and pairp(args) and pairp(tail(args))):
        sh = xa_air_opt_h_op_int_const(nth(1, args), cint_m)
        if ((not (sh is None)) and (tail(sh) >= 1) and (tail(sh) <= 60)):
            return xa_air_opt_pmap_put(shr1_m, d0, True)
        else:
            return shr1_m
    elif (al_equal(opstr, "h.refine") and
        stringp(d0) and
        pairp(args) and
        al_truthy(xa_air_opt_h_op_shr1_p(head(args), shr1_m))):
        return xa_air_opt_pmap_put(shr1_m, d0, True)
    else:
        return shr1_m

# Propagates intra-block facts and substitutions, recording predicate evidence for CFG edges.
# Carries the pre-catch snapshot and preserves the original instruction vector until an edit.
# local
def xa_air_opt_h_facts_insts(insts: list[Any], i: int, n: int, fm, chk_m, cond_m, carcdr_m, cint_m, shr1_m, subst, pre_fm, pre_chk, has_ce, acc, chg, mv_m):
    if (i >= n):
        return [
            (xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts),
            fm,
            chk_m,
            cond_m,
            cint_m,
            shr1_m,
            subst,
            chg,
            pre_fm,
            pre_chk,
            has_ce,
            carcdr_m
        ]
    else:
        orig = al_vec_ref(insts, i)
        ins0 = (orig if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(orig, subst))
        sub_chg = al_bool((not al_eq(ins0, orig)))
        dsts = xa_air_inst_dsts(ins0)
        op = xa_air_inst_op(ins0)
        args = xa_air_inst_args(ins0)
        facts0 = xa_air_inst_facts(ins0)
        isrc = xa_air_inst_src(ins0)
        attrs = xa_air_inst_attrs(ins0)
        opstr = (op if stringp(op) else str(op))
        d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
        is_ce = (al_bool((has_ce is None)) and al_equal(opstr, "h.catch.enter"))
        npre_fm = (fm if al_truthy(is_ce) else pre_fm)
        npre_chk = (chk_m if al_truthy(is_ce) else pre_chk)
        nhas_ce = (has_ce if al_truthy(has_ce) else is_ce)
        class_ = xa_air_opt_h_facts_inst_class(opstr, dsts, args, cond_m)
        if al_eq(class_, sym("check")):
            kind = xa_air_v_op_arg1(nth(0, args))
            x_op = nth(1, args)
            xf = xa_air_opt_h_op_facts(x_op, fm)
            can_elide = (
                al_bool((not al_truthy(xa_air_opt_tags_has_p(facts0, "unique"))))
                if al_truthy(xa_air_opt_h_facts_satisfy_p(xf, kind))
                else None
            )
            if al_truthy(can_elide):
                if al_eq(xa_air_v_op_tag(x_op), sym("var")):
                    nsubst = xa_air_opt_h_facts_check_subst(subst, chk_m, d0, x_op, kind)
                    return xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm, chk_m, cond_m, carcdr_m, cint_m, shr1_m, nsubst, npre_fm, npre_chk, nhas_ce, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True, mv_m)
                else:
                    kf = xa_air_opt_h_kind_to_fact(kind)
                    nfacts = (facts0 if (kf is None) else xa_air_opt_facts_add(facts0, kf))
                    nins = xa_air_mk_inst(dsts, "h.const", [x_op], nfacts, isrc, attrs)
                    nfm = xa_air_opt_fmap_add_list(fm, d0, nfacts)
                    return xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, nfm, chk_m, cond_m, carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True, mv_m)
            else:
                kf = xa_air_opt_h_kind_to_fact(kind)
                nfacts = (facts0 if (kf is None) else xa_air_opt_facts_add(facts0, kf))
                fchg = al_bool((not al_equal(nfacts, facts0)))
                nins = (xa_air_mk_inst(dsts, op, args, nfacts, isrc, attrs) if al_truthy(fchg) else ins0)
                fm1 = xa_air_opt_fmap_add_list(fm, d0, nfacts)
                xvar = (xa_air_v_op_arg1(x_op) if al_eq(xa_air_v_op_tag(x_op), sym("var")) else None)
                fm2 = xa_air_opt_h_facts_check_source(xvar, kf, carcdr_m, fm1)
                nchk = (
                    xa_air_opt_fmap_put_once(chk_m, xa_air_opt_h_chk_key(xvar, kind), [d0])
                    if stringp(xvar)
                    else chk_m
                )
                return xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm2, nchk, cond_m, carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (sub_chg if al_truthy(sub_chg) else fchg)), (chg if al_truthy(chg) else (sub_chg if al_truthy(sub_chg) else fchg)), mv_m)
        elif al_truthy(class_):
            spec = xa_air_opt_h_facts_test_spec(class_, opstr, args, cond_m)
            kind = tail(spec)
            x_op = head(spec)
            xf = xa_air_opt_h_op_facts(x_op, fm)
            truth = xa_air_opt_h_facts_test_truth(class_, xf, kind)
            if al_eq(truth, sym("unknown")):
                ncond = xa_air_opt_h_facts_test_source(class_, cond_m, d0, x_op, kind)
                return xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm, chk_m, ncond, carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, ins0, acc, chg, sub_chg), (chg if al_truthy(chg) else sub_chg), mv_m)
            else:
                nins = xa_air_opt_h_b1_fold_inst(dsts, isrc, attrs, truth)
                return xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm, chk_m, map_put(cond_m, d0, [sym("k"), truth]), carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True, mv_m)
        else:
            single_dst = (pairp(dsts) and al_bool((tail(dsts) is None)))
            pf = xa_air_opt_h_facts_result(single_dst, opstr, args, cint_m, shr1_m)
            nfacts = (facts0 if (pf is None) else xa_air_opt_facts_add(facts0, pf))
            er = xa_air_opt_h_enrich_consumer(opstr, args, attrs, fm)
            nattrs = (attrs if (er is None) else head(er))
            post_fact = tail(er)
            fchg = (al_bool((not al_equal(nfacts, facts0))) or al_bool((not al_equal(nattrs, attrs))))
            nins = (xa_air_mk_inst(dsts, op, args, nfacts, isrc, nattrs) if al_truthy(fchg) else ins0)
            nfm = xa_air_opt_h_mv_seed_fm(
                opstr,
                dsts,
                args,
                nattrs,
                mv_m,
                xa_air_opt_h_facts_def_map(opstr, d0, args, nfacts, post_fact, carcdr_m, fm)
            )
            is_aexit = al_equal(opstr, "h.arena.exit")
            nchk = (xa_air_opt_fmap_empty() if al_truthy(is_aexit) else chk_m)
            npre_chk2 = (xa_air_opt_fmap_empty() if (al_truthy(is_aexit) and al_truthy(nhas_ce)) else npre_chk)
            ncarcdr = xa_air_opt_h_facts_carcdr_map(is_aexit, single_dst, opstr, d0, args, carcdr_m)
            ncint = xa_air_opt_h_facts_cint_map(opstr, d0, args, cint_m)
            nshr1 = xa_air_opt_h_facts_shr1_map(opstr, d0, args, cint_m, shr1_m)
            return xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, nfm, nchk, xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args), ncarcdr, ncint, nshr1, subst, npre_fm, npre_chk2, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (sub_chg if al_truthy(sub_chg) else fchg)), (chg if al_truthy(chg) else (sub_chg if al_truthy(sub_chg) else fchg)), mv_m)

# Checks whether an AIR-H opcode consumes two fixnum-fast-path operands (for k0/k1 fixnum attribute hints).
def xa_air_opt_h_fix2_op_p(opstr):
    if ((al_len(opstr) < 3) or (not al_num_eq(al_at(opstr, 0), 104))):
        return None
    else:
        c2 = al_at(opstr, 2)
        if al_num_eq(c2, 102):
            return (
                al_equal(opstr, "h.fx.add") or
                (
                    al_equal(opstr, "h.fx.sub") or
                    (
                        al_equal(opstr, "h.fx.mul") or
                        (
                            al_equal(opstr, "h.fx.div") or
                            (
                                al_equal(opstr, "h.fx.mod") or
                                (
                                    al_equal(opstr, "h.fx.and") or
                                    (
                                        al_equal(opstr, "h.fx.or") or
                                        (
                                            al_equal(opstr, "h.fx.xor") or
                                            (
                                                al_equal(opstr, "h.fx.shl") or
                                                (
                                                    al_equal(opstr, "h.fx.shr") or
                                                    (
                                                        al_equal(opstr, "h.fx.eq") or
                                                        (
                                                            al_equal(opstr, "h.fx.lt") or
                                                            (al_equal(opstr, "h.fx.le") or (al_equal(opstr, "h.fx.gt") or al_equal(opstr, "h.fx.ge")))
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
        elif al_num_eq(c2, 97):
            return al_equal(opstr, "h.add")
        elif al_num_eq(c2, 100):
            return al_equal(opstr, "h.div")
        elif al_num_eq(c2, 103):
            return (al_equal(opstr, "h.gt") or al_equal(opstr, "h.ge"))
        elif al_num_eq(c2, 108):
            return (al_equal(opstr, "h.lt") or al_equal(opstr, "h.le"))
        elif al_num_eq(c2, 109):
            return (al_equal(opstr, "h.mul") or al_equal(opstr, "h.mod"))
        elif al_num_eq(c2, 110):
            return al_equal(opstr, "h.num.eq")
        elif al_num_eq(c2, 115):
            return al_equal(opstr, "h.sub")
        else:
            return None

# Attaches flow-sensitive operand-kind attributes (`k0`/`k1`/`k2`/`non-nil`) from `fm` onto H-level
# consumer instructions so H-to-L lowering elides redundant tag checks; returns `(attrs . (var . kind))`,
# or nil to keep the existing attributes. The optional fact holds only after normal completion.
def xa_air_opt_h_enrich_consumer(opstr, args, attrs, fm):
    if ((args is None) or (al_len(opstr) < 3)):
        return None
    else:
        c0 = al_at(opstr, 0)
        c2 = al_at(opstr, 2)
        if al_num_eq(c0, 99):
            if (al_equal(opstr, "call.rt") and
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) and
                pairp(tail(args))):
                rtn = str(xa_air_v_op_arg1(nth(0, args)))
                if (al_equal(rtn, "rt_b_len") or al_equal(rtn, "rt_b_at")):
                    f1 = xa_air_opt_h_op_facts(nth(1, args), fm)
                    a1 = (xa_air_opt_attrs_set(attrs, "k1", "string") if al_truthy(xa_air_opt_h_facts_satisfy_p(f1, "string")) else (xa_air_opt_attrs_set(attrs, "k1", "vec") if al_truthy(xa_air_opt_h_facts_satisfy_p(f1, "vec")) else attrs))
                    a2 = (
                        xa_air_opt_attrs_set(a1, "k2", "fix")
                        if (al_equal(rtn, "rt_b_at") and
                            pairp(tail(tail(args))) and
                            al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(2, args), fm), "fix")))
                        else a1
                    )
                    return cons(a2, None)
                elif (al_equal(rtn, "rt_b_f64") or al_equal(rtn, "rt_b_f64_i64") or al_equal(rtn, "rt_b_f64_to_str")):
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix")):
                        return cons(xa_air_opt_attrs_set(attrs, "k1", "fix"), None)
                    else:
                        return None
                else:
                    return None
            else:
                return None
        elif (not al_num_eq(c0, 104)):
            return None
        elif al_num_eq(c2, 99):
            if (al_equal(opstr, "h.car") or al_equal(opstr, "h.cdr")):
                a0 = head(args)
                f0 = xa_air_opt_h_op_facts(a0, fm)
                v = (xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("var")) else None)
                if (al_truthy(xa_air_opt_h_facts_satisfy_p(f0, "pair")) or
                    (al_truthy(xa_air_opt_h_facts_satisfy_p(f0, "list")) and
                        al_truthy(xa_air_opt_h_facts_non_nil_p(f0)))):
                    return cons(xa_air_opt_attrs_set(attrs, "k0", "pair"), None)
                elif al_truthy(xa_air_opt_h_facts_non_nil_p(f0)):
                    return cons(xa_air_opt_attrs_set(attrs, "non-nil", True), (None if (v is None) else cons(v, "pair")))
                elif al_truthy(xa_air_opt_h_facts_satisfy_p(f0, "list")):
                    return cons(xa_air_opt_attrs_set(attrs, "k0", "list"), None)
                else:
                    if (v is None):
                        return None
                    else:
                        return cons(attrs, cons(v, "list"))
            else:
                return None
        elif al_num_eq(c2, 118):
            if al_equal(opstr, "h.vec.len"):
                if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "vec")):
                    return cons(xa_air_opt_attrs_set(attrs, "k0", "vec"), None)
                else:
                    return None
            elif (al_equal(opstr, "h.vec.ref") and pairp(tail(args))):
                a1 = (
                    xa_air_opt_attrs_set(attrs, "k0", "vec")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "vec"))
                    else attrs
                )
                a2 = (
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))
                    else a1
                )
                return cons(a2, None)
            else:
                return None
        elif al_num_eq(c2, 115):
            if al_equal(opstr, "h.str.len"):
                if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "string")):
                    return cons(xa_air_opt_attrs_set(attrs, "k0", "string"), None)
                else:
                    return None
            elif (al_equal(opstr, "h.str.byte") and pairp(tail(args))):
                a1 = (
                    xa_air_opt_attrs_set(attrs, "k0", "string")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "string"))
                    else attrs
                )
                a2 = (
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))
                    else a1
                )
                return cons(a2, None)
            elif (al_equal(opstr, "h.sub") and pairp(tail(args))):
                a1 = (
                    xa_air_opt_attrs_set(attrs, "k0", "fix")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "fix"))
                    else attrs
                )
                a2 = (
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))
                    else a1
                )
                return cons(a2, None)
            else:
                return None
        elif al_num_eq(c2, 109):
            if (al_equal(opstr, "h.map.get") and pairp(tail(args))):
                a1 = (
                    xa_air_opt_attrs_set(attrs, "k0", "map")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "map"))
                    else attrs
                )
                a2 = (
                    xa_air_opt_attrs_set(a1, "k1", "symbol")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "symbol"))
                    else a1
                )
                return cons(a2, None)
            elif ((al_equal(opstr, "h.mul") or al_equal(opstr, "h.mod")) and pairp(tail(args))):
                a1 = (
                    xa_air_opt_attrs_set(attrs, "k0", "fix")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "fix"))
                    else attrs
                )
                a2 = (
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                    if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))
                    else a1
                )
                return cons(a2, None)
            else:
                return None
        elif (al_num_eq(c2, 102) and al_equal(opstr, "h.f64.unbox")):
            if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "f64")):
                return cons(xa_air_opt_attrs_set(attrs, "k0", "f64"), None)
            else:
                return None
        elif (pairp(tail(args)) and al_truthy(xa_air_opt_h_fix2_op_p(opstr))):
            a1 = (
                xa_air_opt_attrs_set(attrs, "k0", "fix")
                if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "fix"))
                else attrs
            )
            a2 = (
                xa_air_opt_attrs_set(a1, "k1", "fix")
                if al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))
                else a1
            )
            return cons(a2, None)
        else:
            return None

# Filters an internal fact list down to verifier-legal AIR facts (`"fix"` and `(kind K)`), dropping internal markers.
def xa_air_opt_h_filter_ir_facts(flist, acc):
    if (flist is None):
        return reverse(acc)
    else:
        f = head(flist)
        if (al_equal(f, "fix") or
            (pairp(f) and
                al_equal(head(f), "kind") and
                pairp(tail(f)) and
                stringp(nth(1, f)) and
                (not (xa_air_kind_info(nth(1, f)) is None)))):
            return xa_air_opt_h_filter_ir_facts(tail(flist), cons(f, acc))
        else:
            return xa_air_opt_h_filter_ir_facts(tail(flist), acc)

# Merges converged IR-valid facts from `pm` onto a block's formal parameter specs; returns `(new-params . changed)`.
def xa_air_opt_h_attach_param_facts(bparams, pm, acc, chg):
    if (bparams is None):
        return cons(reverse(acc), chg)
    else:
        p = head(bparams)
        nm = xa_air_v_param_name(p)
        ty = xa_air_v_param_type(p)
        pf0 = xa_air_v_param_facts(p)
        add0 = pm.get(nm)
        add = (None if (add0 is None) else xa_air_opt_h_filter_ir_facts(add0, None))
        pf1 = (pf0 if (add is None) else xa_air_opt_facts_merge(pf0, add))
        pchg = al_bool((not al_equal(pf1, pf0)))
        return xa_air_opt_h_attach_param_facts(tail(bparams), pm, cons(([nm, ty, pf1] if al_truthy(pchg) else p), acc), (chg if al_truthy(chg) else pchg))

# Checks whether any reachable predecessor of block `b` has RPO rank >= `b`'s rank (indicating a back-edge).
def xa_air_opt_h_has_backedge_p(preds, brank, rpo_num):
    if (preds is None):
        return None
    else:
        pr = xa_air_opt_rn_get(rpo_num, head(preds))
        if ((not (pr is None)) and (pr >= brank)):
            return True
        else:
            return xa_air_opt_h_has_backedge_p(tail(preds), brank, rpo_num)

# Collects all non-entry, non-handler loop headers that carry block parameters eligible for fact fixpoint.
def xa_air_opt_h_find_lh_bparams(rpo, blocks, preds_m, in_edges_m, rpo_num, acc):
    if (rpo is None):
        return reverse(acc)
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        if ((not al_num_eq(b, 0)) and
            pairp(xa_air_blk_params(blk)) and
            (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))) and
            (not al_truthy(xa_air_opt_h_has_handler_in_edge_p(in_edges_m.get(b)))) and
            al_truthy(xa_air_opt_h_has_backedge_p(preds_m.get(b), xa_air_opt_rn_get(rpo_num, b), rpo_num))):
            return xa_air_opt_h_find_lh_bparams(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, cons(b, acc))
        else:
            return xa_air_opt_h_find_lh_bparams(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, acc)

# Fast fact-only instruction scan (no IR mutation) used inside the loop-header parameter fact fixpoint.
def xa_air_opt_h_lh_scan_insts(insts, i, n, fm, cond_m, carcdr_m, pre_fm, has_ce, mv_m):
    if (i >= n):
        return [fm, cond_m, pre_fm, has_ce, carcdr_m]
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        facts0 = xa_air_inst_facts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
        is_ce = (al_bool((has_ce is None)) and al_equal(opstr, "h.catch.enter"))
        npre = (fm if al_truthy(is_ce) else pre_fm)
        nce = (has_ce if al_truthy(has_ce) else is_ce)
        if (al_equal(opstr, "h.check") and pairp(dsts) and pairp(args) and pairp(tail(args))):
            kf = xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(nth(0, args)))
            nf = (facts0 if (kf is None) else xa_air_opt_facts_add(facts0, kf))
            fm1 = xa_air_opt_fmap_add_list(fm, d0, nf)
            xop = nth(1, args)
            fm2 = (
                (
                    lambda xv:
                        (
                            lambda fm2a:
                                (
                                    xa_air_opt_h_add_carcdr_parents(xv, carcdr_m, fm2a, 0)
                                    if al_truthy(xa_air_opt_h_facts_non_nil_p([kf]))
                                    else fm2a
                                )
                        )(xa_air_opt_fmap_add(fm1, xv, kf))
                )(xa_air_v_op_arg1(xop))
                if (al_eq(xa_air_v_op_tag(xop), sym("var")) and (not (kf is None)))
                else fm1
            )
            return xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm2, cond_m, carcdr_m, npre, nce, mv_m)
        elif (al_equal(opstr, "h.is") and pairp(dsts) and pairp(args) and pairp(tail(args))):
            xop = nth(1, args)
            nc = (
                map_put(cond_m, d0, [sym("is"), xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(xop)])
                if al_eq(xa_air_v_op_tag(xop), sym("var"))
                else cond_m
            )
            return xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm, nc, carcdr_m, npre, nce, mv_m)
        elif (al_equal(opstr, "h.null?") and pairp(dsts) and pairp(args)):
            xop = nth(0, args)
            nc = (
                map_put(cond_m, d0, [sym("null"), xa_air_v_op_arg1(xop)])
                if al_eq(xa_air_v_op_tag(xop), sym("var"))
                else cond_m
            )
            return xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm, nc, carcdr_m, npre, nce, mv_m)
        else:
            single_dst = (pairp(dsts) and al_bool((tail(dsts) is None)))
            pf = (xa_air_opt_h_def_proven_fact(opstr, args) if al_truthy(single_dst) else None)
            nf = (facts0 if (pf is None) else xa_air_opt_facts_add(facts0, pf))
            fm1 = xa_air_opt_h_mv_seed_fm(
                opstr,
                dsts,
                args,
                xa_air_inst_attrs(ins),
                mv_m,
                (xa_air_opt_fmap_add_list(fm, d0, nf) if stringp(d0) else fm)
            )
            fm2 = (
                xa_air_opt_fmap_add_list(fm1, d0, xa_air_opt_fmap_get(fm1, xa_air_v_op_arg1(head(args))))
                if (al_equal(opstr, "h.refine") and
                    stringp(d0) and
                    pairp(args) and
                    al_eq(xa_air_v_op_tag(head(args)), sym("var")))
                else fm1
            )
            fm3 = (
                (
                    lambda xv:
                        xa_air_opt_h_add_carcdr_parents(xv, carcdr_m, xa_air_opt_fmap_add(fm2, xv, ["kind", "pair"]), 0)
                )(xa_air_v_op_arg1(nth(0, args)))
                if ((al_equal(opstr, "h.car") or al_equal(opstr, "h.cdr")) and
                    pairp(args) and
                    al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                    al_truthy(xa_air_opt_h_facts_non_nil_p(xa_air_opt_h_op_facts(nth(0, args), fm2))))
                else fm2
            )
            ncarcdr = (map_put(carcdr_m, d0, xa_air_v_op_arg1(nth(0, args))) if (al_truthy(single_dst) and
                stringp(d0) and
                (al_equal(opstr, "h.car") or al_equal(opstr, "h.cdr")) and
                pairp(args) and
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) else ((
                lambda p:
                    (carcdr_m if (p is None) else map_put(carcdr_m, d0, p))
            )(carcdr_m.get(xa_air_v_op_arg1(head(args)))) if (al_truthy(single_dst) and
                stringp(d0) and
                al_equal(opstr, "h.refine") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else carcdr_m))
            return xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm3, xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args), ncarcdr, npre, nce, mv_m)

# Single RPO pass of the loop-header fact-only fixpoint computing block exit fact maps.
def xa_air_opt_h_lh_scan_rpo(rpo, blocks, preds_m, in_edges_m, rpo_num, idom, lh_pfacts, exit_m, cond_m, carcdr_m, mv_m):
    if (rpo is None):
        return exit_m
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        bparams = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        in_edges = in_edges_m.get(b)
        is_handler = al_or(
            xa_air_opt_h_has_handler_in_edge_p(in_edges),
            lambda: xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")
        )
        rpreds = (
            None
            if (al_num_eq(b, 0) or al_truthy(is_handler))
            else xa_air_opt_h_rpreds(preds_m.get(b), rpo_num)
        )
        all_done = (None if (rpreds is None) else xa_air_opt_h_all_done_p(rpreds, exit_m))
        in_fm = (xa_air_opt_h_seed_params(bparams, xa_air_opt_fmap_empty()) if al_num_eq(b, 0) else ((
            lambda epf:
                (
                    lambda pfm:
                        xa_air_opt_h_seed_params(bparams, pfm)
                )(xa_air_opt_h_apply_edge_pfacts(bparams, epf, xa_air_opt_fmap_empty()))
        )(xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None)) if al_truthy(is_handler) else ((
            lambda p:
                (
                    lambda pfm:
                        (
                            lambda pfm1:
                                (
                                    lambda epf:
                                        (
                                            lambda pfm2:
                                                (pfm2 if (bparams is None) else xa_air_opt_h_seed_params(bparams, pfm2))
                                        )((pfm1 if (bparams is None) else xa_air_opt_h_apply_edge_pfacts(bparams, epf, pfm1)))
                                )((
                                        {}
                                        if (bparams is None)
                                        else xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None)
                                    ))
                        )(xa_air_opt_h_branch_edge_fact(al_vec_ref(blocks, p), bname, cond_m, carcdr_m, pfm))
                )(xa_air_opt_h_exit_field(exit_m, p, 0))
        )(head(rpreds)) if (pairp(rpreds) and (tail(rpreds) is None) and al_truthy(all_done)) else ((
            lambda p0:
                (
                    lambda fm0:
                        (
                            lambda fm1:
                                (
                                    lambda epf:
                                        (
                                            lambda fm2:
                                                (fm2 if (bparams is None) else xa_air_opt_h_seed_params(bparams, fm2))
                                        )((fm1 if (bparams is None) else xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm1)))
                                )((
                                        {}
                                        if (bparams is None)
                                        else xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None)
                                    ))
                        )(xa_air_opt_h_inter_preds_fm(tail(rpreds), exit_m, fm0))
                )(xa_air_opt_h_exit_field(exit_m, p0, 0))
        )(head(rpreds)) if (pairp(rpreds) and al_truthy(all_done)) else (
            lambda dh:
                (
                    lambda dom:
                        (
                            lambda pfm:
                                (
                                    lambda fm1:
                                        (
                                            lambda fm0:
                                                (
                                                    lambda lpm:
                                                        (
                                                            lambda epf:
                                                                (
                                                                    lambda fm2:
                                                                        (fm2 if (bparams is None) else xa_air_opt_h_seed_params(bparams, fm2))
                                                                )((fm0 if (bparams is None) else xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm0)))
                                                        )((lpm if (not (lpm is None)) else ({} if (bparams is None) else xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None))))
                                                )(lh_pfacts.get(b))
                                        )((xa_air_opt_fmap_empty() if (fm1 is None) else fm1))
                                )((pfm if (not (pfm is None)) else xa_air_opt_h_exit_field(exit_m, dom, 0)))
                        )(xa_air_opt_h_exit_field(exit_m, dom, 3))
                )((0 if (dh is None) else tail(dh)))
        )(xa_sb_get(b, idom))))))
        sr = xa_air_opt_h_lh_scan_insts(insts, 0, al_len(insts), in_fm, cond_m, carcdr_m, None, None, mv_m)
        efm = nth(0, sr)
        ncond = nth(1, sr)
        ncarcdr = nth(4, sr)
        pre = (nth(2, sr) if al_truthy(nth(3, sr)) else None)
        return xa_air_opt_h_lh_scan_rpo(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, idom, lh_pfacts, map_put(exit_m, b, [efm, None, None, pre]), ncond, ncarcdr, mv_m)

# Filters a block-param fact map down to verifier-valid IR facts for each parameter.
def xa_air_opt_h_filter_pm_loop(bparams, pm, acc):
    if (bparams is None):
        return acc
    else:
        nm = xa_air_v_param_name(head(bparams))
        fl = pm.get(nm)
        vfl = (None if (fl is None) else xa_air_opt_h_filter_ir_facts(fl, None))
        return xa_air_opt_h_filter_pm_loop(tail(bparams), pm, (acc if (vfl is None) else map_put(acc, nm, vfl)))

# Updates candidate loop-header parameter fact maps from all incoming edges (forward + back-edges).
def xa_air_opt_h_lh_update_all(lhs, blocks, in_edges_m, exit_m, prev_m, out_m, chg):
    if (lhs is None):
        return cons(out_m, chg)
    else:
        b = head(lhs)
        bparams = xa_air_blk_params(al_vec_ref(blocks, b))
        epf0 = xa_air_opt_h_collect_in_param_facts(in_edges_m.get(b), bparams, exit_m, {}, None)
        epf = xa_air_opt_h_filter_pm_loop(bparams, epf0, {})
        prev = prev_m.get(b)
        same = (al_bool((not (prev is None))) and al_equal(epf, prev))
        return xa_air_opt_h_lh_update_all(tail(lhs), blocks, in_edges_m, exit_m, prev_m, map_put(out_m, b, epf), (chg if al_truthy(chg) else al_bool((not al_truthy(same)))))

# Bounded monotonically-shrinking fixpoint proving inductive loop-header block-parameter facts.
def xa_air_opt_h_lh_fixpoint(lhs, rpo, blocks, preds_m, in_edges_m, rpo_num, idom, cur_m, rem, mv_m):
    if (rem <= 0):
        return {}
    else:
        exit_m = xa_air_opt_h_lh_scan_rpo(rpo, blocks, preds_m, in_edges_m, rpo_num, idom, cur_m, {}, {}, {}, mv_m)
        ur = xa_air_opt_h_lh_update_all(lhs, blocks, in_edges_m, exit_m, cur_m, {}, None)
        if (tail(ur) is None):
            return head(ur)
        else:
            return xa_air_opt_h_lh_fixpoint(lhs, rpo, blocks, preds_m, in_edges_m, rpo_num, idom, head(ur), al_wrap((rem - 1)), mv_m)

# Checks whether any incoming CFG edge to a block is an exception-handler edge.
def xa_air_opt_h_has_handler_in_edge_p(in_edges):
    if (in_edges is None):
        return None
    elif al_truthy(nth(2, head(in_edges))):
        return True
    else:
        return xa_air_opt_h_has_handler_in_edge_p(tail(in_edges))

# Tests whether the edge from processed predecessor `p` into block `bname` can be taken: `live-m` maps a block whose
# `br` condition this fact pass folded to its only live successor's name, and a block entered only over dead edges to
# 'none (all its out-edges are dead).
def xa_air_opt_h_edge_live_p(p, live_m, bname):
    lv = live_m.get(p)
    return (al_bool((lv is None)) or (stringp(lv) and al_equal(lv, bname)))

# Keeps the predecessors in `ps` whose edge into block `bname` can still be taken (xa-air-opt-h-edge-live-p).
def xa_air_opt_h_live_preds(ps, live_m, bname, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_live_preds(tail(ps), live_m, bname, (cons(head(ps), acc) if al_truthy(xa_air_opt_h_edge_live_p(head(ps), live_m, bname)) else acc))

# Keeps the incoming edges `(pred args handler-p)` of block `bname` that can still be taken.
def xa_air_opt_h_live_in_edges(eds, live_m, bname, acc):
    if (eds is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_live_in_edges(tail(eds), live_m, bname, (
            cons(head(eds), acc)
            if al_truthy(xa_air_opt_h_edge_live_p(head(head(eds)), live_m, bname))
            else acc
        ))

# Name of the only successor a two-way `br` can take once the fact pass folded its condition (('k truth) in
# cond-m), or nil while both edges stay live.
def xa_air_opt_h_decided_succ(term, cond_m):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br")):
        targs = xa_air_term_args(term)
        c_op = nth(0, targs)
        t_ref = nth(1, targs)
        f_ref = nth(2, targs)
        if (al_eq(xa_air_v_op_tag(c_op), sym("var")) and
            al_eq(xa_air_v_op_tag(t_ref), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(f_ref), sym("blk-ref")) and
            (not al_equal(xa_air_v_op_arg1(t_ref), xa_air_v_op_arg1(f_ref)))):
            ci = cond_m.get(xa_air_v_op_arg1(c_op))
            if (not (pairp(ci) and al_eq(head(ci), sym("k")))):
                return None
            elif al_truthy(nth(1, ci)):
                return xa_air_v_op_arg1(t_ref)
            else:
                return xa_air_v_op_arg1(f_ref)
        else:
            return None
    else:
        return None

# Drives AIR-H forward fact propagation in RPO order, joining predecessors, isolating catch handlers,
# and falling back to pre-catch immediate-dominator facts at loop headers. Value, parameter and fixnum facts join
# only predecessors whose edge is live (`live-m`), so a cascade of joins left with one live edge folds in one walk;
# reusable check results still intersect every CFG predecessor, as they must dominate until cfold drops dead edges.
# A single snapshot per block contains exit facts, checks, integer metadata and the optional pre-catch state.
# local
# !unique: blks_m: !map
def xa_air_opt_h_facts_rpo_loop(rpo, blocks: list[Any], preds_m, in_edges_m, rpo_num, idom, lh_pfacts, exit_m, cond_m, carcdr_m, subst, blks_m: dict[Any, Any], live_m, mv_m):
    if (rpo is None):
        return [subst, blks_m]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        bparams0 = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        term0 = xa_air_blk_term(blk)
        battrs = xa_air_blk_attrs(blk)
        lpm = (None if (lh_pfacts is None) else lh_pfacts.get(b))
        ap = (
            cons(bparams0, None)
            if ((lpm is None) or (bparams0 is None))
            else xa_air_opt_h_attach_param_facts(bparams0, lpm, None, None)
        )
        bparams = head(ap)
        pchg = tail(ap)
        in_edges0 = in_edges_m.get(b)
        is_handler = al_or(
            xa_air_opt_h_has_handler_in_edge_p(in_edges0),
            lambda: xa_air_opt_tags_has_p(battrs, "handler")
        )
        rpreds = (
            None
            if (al_num_eq(b, 0) or al_truthy(is_handler))
            else xa_air_opt_h_rpreds(preds_m.get(b), rpo_num)
        )
        all_done = (None if (rpreds is None) else xa_air_opt_h_all_done_p(rpreds, exit_m))
        lpreds = (
            xa_air_opt_h_live_preds(rpreds, live_m, bname, None)
            if (al_truthy(all_done) and (al_len(live_m) > 0))
            else rpreds
        )
        dead_p = (al_bool((lpreds is None)) if al_truthy(all_done) else None)
        fpreds = (rpreds if (al_truthy(dead_p) or al_eq(lpreds, rpreds)) else (rpreds if al_num_eq(xa_list_len(lpreds), xa_list_len(rpreds)) else lpreds))
        in_edges = (
            in_edges0
            if al_eq(fpreds, rpreds)
            else xa_air_opt_h_live_in_edges(in_edges0, live_m, bname, None)
        )
        in_meta = (cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty()) if (al_num_eq(b, 0) or al_truthy(is_handler)) else ((
            lambda pm:
                (cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty()) if (pm is None) else pm)
        )(xa_air_opt_h_exit_field(exit_m, head(fpreds), 2)) if (pairp(fpreds) and (tail(fpreds) is None) and al_truthy(all_done)) else ((
            lambda pm0:
                (
                    cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty())
                    if (pm0 is None)
                    else xa_air_opt_h_inter_preds_meta(tail(fpreds), exit_m, pm0)
                )
        )(xa_air_opt_h_exit_field(exit_m, head(fpreds), 2)) if (pairp(fpreds) and al_truthy(all_done)) else cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty()))))
        in_res = (cons(xa_air_opt_h_seed_params(bparams, xa_air_opt_fmap_empty()), xa_air_opt_fmap_empty()) if al_num_eq(b, 0) else ((
            lambda epf:
                (
                    lambda pfm:
                        cons(xa_air_opt_h_seed_params(bparams, pfm), xa_air_opt_fmap_empty())
                )(xa_air_opt_h_apply_edge_pfacts(bparams, epf, xa_air_opt_fmap_empty()))
        )(xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None)) if al_truthy(is_handler) else ((
            lambda p:
                (
                    lambda pfm:
                        (
                            lambda pchk:
                                (
                                    lambda pfm1:
                                        (
                                            lambda epf:
                                                (
                                                    lambda pfm2:
                                                        cons((pfm2 if (bparams is None) else xa_air_opt_h_seed_params(bparams, pfm2)), pchk)
                                                )((pfm1 if (bparams is None) else xa_air_opt_h_apply_edge_pfacts(bparams, epf, pfm1)))
                                        )((
                                                {}
                                                if (bparams is None)
                                                else xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None)
                                            ))
                                )(xa_air_opt_h_branch_edge_fact(al_vec_ref(blocks, p), bname, cond_m, carcdr_m, pfm))
                        )((
                                xa_air_opt_h_exit_field(exit_m, p, 1)
                                if (tail(rpreds) is None)
                                else xa_air_opt_h_inter_preds_chk(tail(rpreds), exit_m, xa_air_opt_h_exit_field(exit_m, head(rpreds), 1))
                            ))
                )(xa_air_opt_h_exit_field(exit_m, p, 0))
        )(head(fpreds)) if (pairp(fpreds) and (tail(fpreds) is None) and al_truthy(all_done)) else ((
            lambda p0:
                (
                    lambda fm0:
                        (
                            lambda fm1:
                                (
                                    lambda ck1:
                                        (
                                            lambda epf:
                                                (
                                                    lambda fm2:
                                                        cons((fm2 if (bparams is None) else xa_air_opt_h_seed_params(bparams, fm2)), ck1)
                                                )((fm1 if (bparams is None) else xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm1)))
                                        )((
                                                {}
                                                if (bparams is None)
                                                else xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, {}, None)
                                            ))
                                )(xa_air_opt_h_inter_preds_chk(tail(rpreds), exit_m, xa_air_opt_h_exit_field(exit_m, head(rpreds), 1)))
                        )(xa_air_opt_h_inter_preds_fm(tail(fpreds), exit_m, fm0))
                )(xa_air_opt_h_exit_field(exit_m, p0, 0))
        )(head(fpreds)) if (pairp(fpreds) and al_truthy(all_done)) else (
            lambda dh:
                (
                    lambda dom:
                        (
                            lambda snapshot:
                                (
                                    lambda fm1:
                                        (
                                            lambda ck1:
                                                (
                                                    lambda fm0:
                                                        (
                                                            lambda ck0:
                                                                cons((fm0 if (bparams is None) else xa_air_opt_h_seed_params(bparams, fm0)), ck0)
                                                        )((xa_air_opt_fmap_empty() if (ck1 is None) else ck1))
                                                )((xa_air_opt_fmap_empty() if (fm1 is None) else fm1))
                                        )((None if (snapshot is None) else al_or(snapshot[4], lambda: snapshot[1])))
                                )((None if (snapshot is None) else al_or(snapshot[3], lambda: snapshot[0])))
                        )(exit_m.get(dom))
                )((0 if (dh is None) else tail(dh)))
        )(xa_sb_get(b, idom))))))
        ir = xa_air_opt_h_facts_insts(insts, 0, al_len(insts), head(in_res), tail(in_res), cond_m, carcdr_m, head(in_meta), tail(in_meta), subst, None, None, None, None, None, mv_m)
        ninsts = head(ir)
        ir1 = tail(ir)
        efm = head(ir1)
        ir2 = tail(ir1)
        echk = head(ir2)
        ir3 = tail(ir2)
        ncond = head(ir3)
        ir4 = tail(ir3)
        ecint = head(ir4)
        ir5 = tail(ir4)
        eshr1 = head(ir5)
        ir6 = tail(ir5)
        nsubst = head(ir6)
        ir7 = tail(ir6)
        ichg = head(ir7)
        ir8 = tail(ir7)
        ir9 = tail(ir8)
        ir10 = tail(ir9)
        has_ce = head(ir10)
        ncarcdr = head(tail(ir10))
        nterm = xa_air_opt_subst_term(term0, nsubst)
        bchg = (pchg if al_truthy(pchg) else (ichg if al_truthy(ichg) else al_bool((not al_eq(nterm, term0)))))
        nlive = (
            map_put(live_m, b, sym("none"))
            if al_truthy(dead_p)
            else (
                lambda ls:
                    (live_m if (ls is None) else map_put(live_m, b, ls))
            )(xa_air_opt_h_decided_succ(nterm, ncond))
        )
        return xa_air_opt_h_facts_rpo_loop(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, idom, lh_pfacts, map_put(exit_m, b, [
            efm,
            echk,
            cons(ecint, eshr1),
            (head(ir8) if al_truthy(has_ce) else None),
            (head(ir9) if al_truthy(has_ce) else None)
        ]), ncond, ncarcdr, nsubst, (
            map_put(blks_m, b, xa_air_mk_blk(b, bname, bparams, ninsts, nterm, battrs))
            if al_truthy(bchg)
            else blks_m
        ), nlive, mv_m)

# Overlays a sparse map of modified blocks onto the original block vector to build the updated vector.
def xa_air_opt_h_merge_blks(blocks, b, nb, blks_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        nb1 = blks_m.get(b)
        return xa_air_opt_h_merge_blks(blocks, al_wrap((b + 1)), nb, blks_m, cons((al_vec_ref(blocks, b) if (nb1 is None) else nb1), acc))

# Builds succs, preds, and in-edges for AIR-H facts using in-place `!map`s, skipping instruction scans without handlers.
# !unique: succs_m: !map, preds_m: !map, in_edges_m: !map
def xa_air_opt_h_cfg_loop(blocks, b, nb, blkidx, has_hnd, succs_m: dict[Any, Any], preds_m: dict[Any, Any], in_edges_m: dict[Any, Any]):
    if (b >= nb):
        return [succs_m, preds_m, in_edges_m]
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        alledges = (
            (
                lambda insts:
                    (
                        lambda cres:
                            xa_append_fast(tedges, head(cres))
                    )(xa_air_v_catch_edges_insts(insts, 0, al_len(insts), blkidx, None, {}))
            )(xa_air_blk_insts(blk))
            if al_truthy(has_hnd)
            else tedges
        )
        succs = xa_air_v_edges_to_succs(alledges, None)
        return xa_air_opt_h_cfg_loop(blocks, al_wrap((b + 1)), nb, blkidx, has_hnd, map_put(succs_m, b, succs), xa_air_opt_add_preds_u(b, succs, preds_m), xa_air_opt_add_in_edges_u(b, alledges, in_edges_m))

# Checks in O(B) whether any reachable block has a backedge (predecessor with RPO rank >= block's rank).
def xa_air_opt_h_any_backedge_p(rpo, preds_m, rpo_num):
    if (rpo is None):
        return None
    else:
        b = head(rpo)
        if al_truthy(xa_air_opt_h_has_backedge_p(preds_m.get(b), xa_air_opt_rn_get(rpo_num, b), rpo_num)):
            return True
        else:
            return xa_air_opt_h_any_backedge_p(tail(rpo), preds_m, rpo_num)

# Single-block AIR-H needs intra-block facts and substitutions but no predecessor or exit-state tables.
# local
def xa_air_opt_h_facts_one(blocks, mv_m):
    blk = blocks[0]
    params = xa_air_blk_params(blk)
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    rr = cons([0], map_put({}, 0, 0))
    ir = xa_air_opt_h_facts_insts(insts, 0, al_len(insts), xa_air_opt_h_seed_params(params, xa_air_opt_fmap_empty()), xa_air_opt_fmap_empty(), {}, {}, xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty(), {}, None, None, None, None, None, mv_m)
    nt = xa_air_opt_subst_term(term, nth(6, ir))
    if (al_truthy(nth(7, ir)) or (not al_eq(term, nt))):
        return [[xa_air_mk_blk(0, xa_air_blk_name(blk), params, head(ir), nt, xa_air_blk_attrs(blk))], True, rr]
    else:
        return [blocks, None, rr]

# Executes AIR-H fact propagation and guard elimination with optional multi-value return-slot facts `mv-m`.
def xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, mv_m):
    nb = al_len(blocks)
    if (nb <= 0):
        return [blocks, None, None]
    elif al_num_eq(nb, 1):
        return xa_air_opt_h_facts_one(blocks, mv_m)
    else:
        return xa_air_opt_h_facts_multi(blocks, blkidx, nb, mv_m)

# Executes AIR-H fact propagation and guard elimination over a block vector and applies deferred substs.
def xa_air_opt_h_facts_with_rpo(blocks, blkidx):
    return xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, None)

# Propagate facts where multiple blocks can contribute incoming facts or exceptional edges.
# local
def xa_air_opt_h_facts_multi(blocks, blkidx, nb: int, mv_m):
    has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb)
    hcfg = xa_air_opt_h_cfg_loop(blocks, 0, nb, blkidx, has_hnd, {}, {}, {})
    rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, nth(0, hcfg))
    rpo_num = xa_air_opt_rpo_rank(rpo, nb)
    rpo_pair = cons(rpo, rpo_num)
    preds_m = nth(1, hcfg)
    in_edges_m = nth(2, hcfg)
    has_loop = xa_air_opt_h_any_backedge_p(rpo, preds_m, rpo_num)
    idom = (
        (
            xa_air_opt_idom_dense(rpo, preds_m, nb, rpo_num)
            if isinstance(rpo_num, list)
            else xa_air_v_compute_idom_loop(rpo, preds_m, map_put({}, 0, 0), xa_air_opt_rn_map(rpo, rpo_num))
        )
        if al_truthy(has_loop)
        else {}
    )
    lhs = (
        xa_air_opt_h_find_lh_bparams(rpo, blocks, preds_m, in_edges_m, rpo_num, None)
        if al_truthy(has_loop)
        else None
    )
    lh_pfacts = (
        None
        if (lhs is None)
        else xa_air_opt_h_lh_fixpoint(lhs, rpo, blocks, preds_m, in_edges_m, rpo_num, idom, {}, 3, mv_m)
    )
    all_vis = al_bool(al_num_eq(xa_air_opt_rn_count(rpo_num), nb))
    res = xa_air_opt_h_facts_rpo_loop(rpo, blocks, preds_m, in_edges_m, (None if al_truthy(all_vis) else rpo_num), idom, lh_pfacts, {}, {}, {}, {}, {}, {}, mv_m)
    subst = nth(0, res)
    blks_m = nth(1, res)
    changed = al_bool((al_len(blks_m) > 0))
    has_subst = al_bool((al_len(subst) > 0))
    if (al_truthy(changed) or al_truthy(has_subst)):
        next = (xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None) if al_truthy(changed) else blocks)
        return [
            (
                next
                if ((not al_truthy(has_subst)) or al_truthy(all_vis))
                else xa_air_opt_apply_subst_blks(next, 0, nb, subst, None)
            ),
            True,
            rpo_pair
        ]
    else:
        return [blocks, None, rpo_pair]

# Runs AIR-H fact propagation over raw block arrays and returns `(blocks . changed-p)`.
def xa_air_opt_h_facts_core(blocks, blkidx):
    r = xa_air_opt_h_facts_with_rpo(blocks, blkidx)
    return cons(nth(0, r), nth(1, r))

# Standalone AIR-H fact-propagation and redundant-check elimination pass on a function.
def xa_air_opt_h_facts(fn):
    r = xa_air_opt_h_facts_core(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn))
    if (tail(r) is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, head(r))

# H-level Constant Folding & Branch Simplification
# Resolves an AIR-H operand to a tagged constant (nil, case-folded sym, or 61-bit fix) from immediates or cval-m.
def xa_air_opt_h_resolve_cval(opnd, cval_m):
    if (not pairp(opnd)):
        return None
    else:
        tag = head(opnd)
        if al_eq(tag, sym("imm-nil")):
            return cons(None, None)
        elif al_eq(tag, sym("imm-t")):
            return cons(sym("sym"), "t")
        elif al_eq(tag, sym("imm-sym")):
            return cons(sym("sym"), string_downcase(str(nth(1, opnd))))
        elif al_eq(tag, sym("imm-i")):
            n = nth(1, opnd)
            if al_truthy(xa_air_l_fixnum_fits(n)):
                return cons(sym("fix"), n)
            else:
                return None
        elif al_eq(tag, sym("var")):
            return cval_m.get(nth(1, opnd))
        elif al_eq(tag, sym("imm-data")):
            literals = cval_m.get(sym("literal-vecs"))
            v = (None if (literals is None) else literals.get(str(nth(1, opnd))))
            if (v is None):
                return None
            else:
                return cons(sym("vec"), v)
        else:
            return None

# Evaluates h.eq statically for identical SSA vars or resolved constants (folding t with sym t, case-insensitive).
def xa_air_opt_h_eval_eq(a_op, b_op, cval_m):
    if (al_eq(xa_air_v_op_tag(a_op), sym("var")) and
        al_eq(xa_air_v_op_tag(b_op), sym("var")) and
        al_equal(xa_air_v_op_arg1(a_op), xa_air_v_op_arg1(b_op))):
        return cons(True, True)
    else:
        ca = xa_air_opt_h_resolve_cval(a_op, cval_m)
        cb = xa_air_opt_h_resolve_cval(b_op, cval_m)
        if ((ca is None) or (cb is None)):
            return None
        else:
            ta = head(ca)
            tb = head(cb)
            if (not al_eq(ta, tb)):
                return cons(True, None)
            elif (al_eq(ta, None) or al_eq(ta, True)):
                return cons(True, True)
            elif al_eq(ta, sym("sym")):
                return cons(True, al_equal(tail(ca), tail(cb)))
            elif al_eq(ta, sym("fix")):
                return cons(True, al_bool(al_num_eq(tail(ca), tail(cb))))
            else:
                return None

# Constant-folds wrapping fixnum binary ops (h.fx.*), leaving division or modulo by zero unfolded.
def xa_air_opt_h_eval_fx_bin(opstr, a, b):
    if al_equal(opstr, "h.fx.add"):
        return cons(True, al_wrap((a + b)))
    elif al_equal(opstr, "h.fx.sub"):
        return cons(True, al_wrap((a - b)))
    elif al_equal(opstr, "h.fx.mul"):
        return cons(True, al_wrap((a * b)))
    elif al_equal(opstr, "h.fx.and"):
        return cons(True, (a & b))
    elif al_equal(opstr, "h.fx.or"):
        return cons(True, (a | b))
    elif al_equal(opstr, "h.fx.xor"):
        return cons(True, (a ^ b))
    elif al_equal(opstr, "h.fx.shl"):
        return cons(True, al_wrap((a << (b & 63))))
    elif al_equal(opstr, "h.fx.shr"):
        return cons(True, (a >> (b & 63)))
    elif (al_equal(opstr, "h.fx.div") and (not al_num_eq(b, 0))):
        return cons(True, al_wrap((a // b)))
    elif (al_equal(opstr, "h.fx.mod") and (not al_num_eq(b, 0))):
        return cons(True, (a % b))
    else:
        return None

# Constant-folds fixnum and generic numeric comparisons on two known fixnums.
def xa_air_opt_h_eval_fx_cmp(opstr, a, b):
    if (al_equal(opstr, "h.fx.eq") or al_equal(opstr, "h.num.eq")):
        return cons(True, al_bool(al_num_eq(a, b)))
    elif (al_equal(opstr, "h.fx.lt") or al_equal(opstr, "h.lt")):
        return cons(True, al_bool((a < b)))
    elif (al_equal(opstr, "h.fx.le") or al_equal(opstr, "h.le")):
        return cons(True, al_bool((a <= b)))
    elif (al_equal(opstr, "h.fx.gt") or al_equal(opstr, "h.gt")):
        return cons(True, al_bool((a > b)))
    elif (al_equal(opstr, "h.fx.ge") or al_equal(opstr, "h.ge")):
        return cons(True, al_bool((a >= b)))
    else:
        return None

# Constant-folds generic h.add/h.sub/h.mul on two fixnums only when the exact result fits in 61 bits
# so BigInt-promoting arithmetic is never mis-folded.
def xa_air_opt_h_eval_gen_arith(opstr, a, b):
    r = ((a + b) if al_equal(opstr, "h.add") else ((a - b) if al_equal(opstr, "h.sub") else ((a * b) if al_equal(opstr, "h.mul") else None)))
    if (numberp(r) and al_truthy(xa_air_l_fixnum_fits(r))):
        return cons(True, r)
    else:
        return None

# Evaluates safe scalar projections of a boxed static vector, preserving errors on other operands.
def xa_air_opt_h_cfold_vec_read(op, args, cval_m):
    a = xa_air_opt_h_resolve_cval(head(args), cval_m)
    if (not al_eq(head(a), sym("vec"))):
        return None
    else:
        v = tail(a)
        n = al_len(v)
        if al_equal(op, "h.vec.len"):
            return cons(sym("fix"), n)
        else:
            idx = xa_air_opt_h_resolve_cval(nth(1, args), cval_m)
            i = tail(idx)
            if (al_eq(head(idx), sym("fix")) and (i >= 0) and (i < n)):
                e = al_vec_ref(v, i)
                if (numberp(e) and (not f64p(e)) and al_truthy(xa_air_l_fixnum_fits(e))):
                    return cons(sym("fix"), e)
                else:
                    return None
            else:
                return None

# Intra-block AIR-H constant folding for immutable vector reads, predicates, and scalar arithmetic.
def xa_air_opt_h_cfold_insts(insts, i, n, cval_m, cb1_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), cval_m, cb1_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        op = xa_air_inst_op(ins)
        args = xa_air_inst_args(ins)
        facts = xa_air_inst_facts(ins)
        src = xa_air_inst_src(ins)
        attrs = xa_air_inst_attrs(ins)
        opstr = (op if stringp(op) else str(op))
        d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
        if (al_equal(opstr, "h.const") and stringp(d0) and pairp(args)):
            cv = xa_air_opt_h_resolve_cval(nth(0, args), cval_m)
            return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, (cval_m if (cv is None) else map_put(cval_m, d0, cv)), cb1_m, cons(ins, acc), chg)
        elif (al_equal(opstr, "h.refine") and stringp(d0) and pairp(args)):
            cv = xa_air_opt_h_resolve_cval(head(args), cval_m)
            if (pairp(cv) and
                al_eq(head(cv), sym("fix")) and
                (attrs is None) and
                al_truthy(xa_air_opt_h_refine_prefix_ok_p(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv)))):
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv), cb1_m, cons(xa_air_mk_inst(dsts, "h.const", [[sym("imm-i"), tail(cv)]], ["fix"], src, None), acc), True)
            else:
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, (map_put(cval_m, d0, cv) if (not (cv is None)) else cval_m), cb1_m, cons(ins, acc), chg)
        elif (stringp(d0) and pairp(args) and (al_equal(opstr, "h.vec.len") or al_equal(opstr, "h.vec.ref"))):
            cv = xa_air_opt_h_cfold_vec_read(opstr, args, cval_m)
            if (cv is None):
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            else:
                ni = xa_air_mk_inst(dsts, "h.const", [[sym("imm-i"), tail(cv)]], ["fix"], src, None)
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv), cb1_m, cons(ni, acc), True)
        elif (al_equal(opstr, "h.is") and
            stringp(d0) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")) and
            al_equal(xa_air_v_op_arg1(head(args)), "vec") and
            al_eq(head(xa_air_opt_h_resolve_cval(nth(1, args), cval_m)), sym("vec"))):
            ni = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, True)
            return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, sym("true")), cons(ni, acc), True)
        elif (al_equal(opstr, "h.null?") and stringp(d0) and pairp(args)):
            ca = xa_air_opt_h_resolve_cval(nth(0, args), cval_m)
            if (ca is None):
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            else:
                truth = al_eq(head(ca), None)
                nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth)
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, (sym("true") if al_truthy(truth) else sym("false"))), cons(nins, acc), True)
        elif ((al_equal(opstr, "h.eq") or al_equal(opstr, "h.ne")) and
            stringp(d0) and
            pairp(args) and
            pairp(tail(args))):
            er = xa_air_opt_h_eval_eq(nth(0, args), nth(1, args), cval_m)
            if (er is None):
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            else:
                truth = (tail(er) if al_equal(opstr, "h.eq") else al_bool((not al_truthy(tail(er)))))
                nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth)
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, (sym("true") if al_truthy(truth) else sym("false"))), cons(nins, acc), True)
        elif (stringp(d0) and pairp(args) and pairp(tail(args))):
            ca = xa_air_opt_h_resolve_cval(nth(0, args), cval_m)
            if ((not (ca is None)) and al_eq(head(ca), sym("fix"))):
                cb = xa_air_opt_h_resolve_cval(nth(1, args), cval_m)
                if ((not (cb is None)) and al_eq(head(cb), sym("fix"))):
                    av = tail(ca)
                    bv = tail(cb)
                    fxr = xa_air_opt_h_eval_fx_bin(opstr, av, bv)
                    gar = (xa_air_opt_h_eval_gen_arith(opstr, av, bv) if (fxr is None) else fxr)
                    if (not (gar is None)):
                        rv = xa_air_opt_fx_wrap(tail(gar))
                        nf = xa_air_opt_facts_add(xa_air_opt_facts_del_unique(facts), "fix")
                        nins = xa_air_mk_inst(dsts, "h.const", [[sym("imm-i"), rv]], nf, src, attrs)
                        return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cons(sym("fix"), rv)), cb1_m, cons(nins, acc), True)
                    else:
                        cmpr = xa_air_opt_h_eval_fx_cmp(opstr, av, bv)
                        if (cmpr is None):
                            return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
                        else:
                            truth = tail(cmpr)
                            nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth)
                            return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, (sym("true") if al_truthy(truth) else sym("false"))), cons(nins, acc), True)
                else:
                    return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            else:
                return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
        else:
            return xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)

# Strips "unique" and "young" ownership facts when folding a defining instruction into a constant.
def xa_air_opt_facts_del_unique(facts):
    return xa_air_opt_attrs_del_loop(xa_air_opt_attrs_del_loop(facts, "unique", None), "young", None)

# Rewrites a conditional br terminator into an unconditional jump when its b1 condition is statically known.
def xa_air_opt_cfold_term(term, cb1_m):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br")):
        args = xa_air_term_args(term)
        c_op = nth(0, args)
        if al_eq(xa_air_v_op_tag(c_op), sym("var")):
            cv = cb1_m.get(xa_air_v_op_arg1(c_op))
            if (cv is None):
                return term
            else:
                tgt = (nth(1, args) if al_eq(cv, sym("true")) else nth(2, args))
                return xa_air_mk_term("jump", [tgt], xa_air_term_src(term), xa_air_term_attrs(term))
        else:
            return term
    else:
        return term

# Runs AIR-H constant folding and branch simplification across blocks in RPO order.
def xa_air_opt_h_cfold_rpo_loop(rpo, blocks, cval_m, cb1_m, blks_m):
    if (rpo is None):
        return blks_m
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_opt_h_cfold_insts(insts, 0, al_len(insts), cval_m, cb1_m, None, None)
        ncval = nth(1, ir)
        ncb1 = nth(2, ir)
        ichg = nth(3, ir)
        term0 = xa_air_blk_term(blk)
        nterm = xa_air_opt_cfold_term(term0, ncb1)
        bchg = (ichg if al_truthy(ichg) else al_bool((not al_eq(nterm, term0))))
        nblks_m = (
            map_put(blks_m, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                nterm,
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else blks_m
        )
        return xa_air_opt_h_cfold_rpo_loop(tail(rpo), blocks, ncval, ncb1, nblks_m)

# Executes AIR-H constant folding and branch simplification on a block vector and merges modified blocks.
def xa_air_opt_h_cfold_with_rpo(blocks, blkidx, rpo_opt, literals):
    nb = al_len(blocks)
    if (nb <= 0):
        return cons(blocks, None)
    else:
        rpo = ([0] if al_num_eq(nb, 1) else (rpo_opt if (not (rpo_opt is None)) else head(xa_air_opt_blks_rpo(blocks, blkidx))))
        cvals = ({} if (literals is None) else map_put({}, sym("literal-vecs"), literals))
        blks_m = xa_air_opt_h_cfold_rpo_loop(rpo, blocks, cvals, {}, {})
        if al_num_eq(al_len(blks_m), 0):
            return cons(blocks, None)
        else:
            return cons(xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None), True)

# Runs AIR-H constant folding and branch simplification without a cached RPO, returning `(blocks . changed-p)`.
def xa_air_opt_h_cfold_core(blocks, blkidx):
    return xa_air_opt_h_cfold_with_rpo(blocks, blkidx, None, None)

# Standalone AIR-H constant-folding and branch-simplification pass on a function.
def xa_air_opt_h_cfold(fn):
    r = xa_air_opt_h_cfold_core(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn))
    if (tail(r) is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, head(r))

# H-level DCE & unreachable block pruning
# Prunes CFG-unreachable blocks and runs reverse-RPO effect-safe DCE on an AIR-H function.
def xa_air_opt_h_dce(fn):
    return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(fn))

# Bounded Leaf Inliner at AIR-H
# True when `fn` carries a wproof-pinned or finalized attribute that inlining must never inline or mutate.
# local
def xa_air_opt_h_inline_pinned_p(fn):
    attrs = xa_air_fn_attrs(fn)
    return al_or(
        xa_air_v_has_attr_p(attrs, "wproof"),
        lambda: al_or(
            xa_air_v_has_attr_p(attrs, "wproof-body"),
            lambda: al_or(xa_air_v_has_attr_p(attrs, "wproof-calls"), lambda: xa_air_v_has_attr_p(attrs, "h-final"))
        )
    )

# Rejects AIR-H candidates with instrumentation, special entry/wproof ABI, or dynamic return arity.
def xa_air_opt_h_inline_fn_forbidden_attr_p(fn):
    attrs = xa_air_fn_attrs(fn)
    return al_or(
        xa_air_v_has_attr_p(attrs, "noinline"),
        lambda: al_or(
            xa_air_v_has_attr_p(attrs, "entry"),
            lambda: al_or(
                xa_air_v_has_attr_p(attrs, "noguard"),
                lambda: al_or(
                    xa_air_v_has_attr_p(attrs, "prof-fid"),
                    lambda: al_or(
                        xa_air_v_has_attr_p(attrs, "trace"),
                        lambda: al_or(
                            xa_air_v_has_attr_p(attrs, "noreturn"),
                            lambda: al_or(xa_air_v_has_attr_p(attrs, "var-results"), lambda: xa_air_opt_h_inline_pinned_p(fn))
                        )
                    )
                )
            )
        )
    )

# Checks whether any destination SSA value carries the "unique" FBIP ownership fact (blocking inlining).
def xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl):
    if (dsts is None):
        return None
    elif al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_dst_name(head(dsts)), valtbl), "unique")):
        return True
    else:
        return xa_air_opt_h_inline_dsts_unique_p(tail(dsts), valtbl)

# Verifies that none of a candidate callee's parameters carry "unique" ownership facts.
def xa_air_opt_h_inline_params_ok_p(params, valtbl):
    if (params is None):
        return True
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        if (al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "unique")) or
            al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(nm, valtbl), "unique"))):
            return None
        else:
            return xa_air_opt_h_inline_params_ok_p(tail(params), valtbl)

# Ensures every imm-data operand in a candidate callee references immutable data (vector literals; boxed f64 if `rt-ok`).
def xa_air_opt_h_inline_data_ok_p(args, data_kinds):
    if (args is None):
        return True
    else:
        a = head(args)
        if al_eq(xa_air_v_op_tag(a), sym("imm-data")):
            dk = data_kinds.get(str(xa_air_v_op_arg1(a)))
            if (al_equal(dk, "string") or
                al_equal(dk, "symbol") or
                al_equal(dk, "bigint") or
                al_equal(dk, "vec") or
                (al_equal(dk, "f64") and al_truthy(data_kinds.get(sym("rt-ok"))))):
                return xa_air_opt_h_inline_data_ok_p(tail(args), data_kinds)
            else:
                return None
        else:
            return xa_air_opt_h_inline_data_ok_p(tail(args), data_kinds)

# Whitelist of non-reentrant, non-allocating leaf runtime routines that only read or write foreign/ffi
# memory and never capture continuations, inspect caller frames, mutate the sandbox TLS slot or invoke
# closures. Added so small `!ffi` helpers (streaming parsers, scanners) that call just one of these
# leaves can be inlined at AIR-H, letting GVN eliminate repeated `rdi` / `sandbox` checks across calls.
def xa_air_opt_h_inline_leaf_rt_p(rt_name):
    if (not stringp(rt_name)):
        return None
    else:
        return (
            al_equal(rt_name, "rt_ffi_find_json_special") or
            (
                al_equal(rt_name, "rt_ffi_skip_json_ws") or
                (
                    al_equal(rt_name, "rt_ffi_span_eq") or
                    (
                        al_equal(rt_name, "rt_ffi_memeq") or
                        (
                            al_equal(rt_name, "rt_ffi_copy_at") or
                            (
                                al_equal(rt_name, "rt_ffi_memcpy") or
                                (
                                    al_equal(rt_name, "rt_ffi_memset") or
                                    (
                                        al_equal(rt_name, "rt_ffi_read_u8") or
                                        (
                                            al_equal(rt_name, "rt_ffi_write_u8") or
                                            (
                                                al_equal(rt_name, "rt_ffi_read_i64_fx") or
                                                (
                                                    al_equal(rt_name, "rt_ffi_read_i32") or
                                                    (
                                                        al_equal(rt_name, "rt_ffi_read_u32") or
                                                        (
                                                            al_equal(rt_name, "rt_ffi_write_i32") or
                                                            (
                                                                al_equal(rt_name, "rt_ffi_read_u32_be") or
                                                                (
                                                                    al_equal(rt_name, "rt_ffi_write_u32_be") or
                                                                    (
                                                                        al_equal(rt_name, "rt_ffi_read_u64_be") or
                                                                        (
                                                                            al_equal(rt_name, "rt_ffi_write_u64_be") or
                                                                            (
                                                                                al_equal(rt_name, "rt_ffi_write_i64") or
                                                                                (
                                                                                    al_equal(rt_name, "rt_ffi_read_f64") or
                                                                                    (
                                                                                        al_equal(rt_name, "rt_ffi_write_f64") or
                                                                                        (
                                                                                            al_equal(rt_name, "rt_ffi_read_f32") or
                                                                                            (
                                                                                                al_equal(rt_name, "rt_ffi_write_f32") or
                                                                                                (
                                                                                                    al_equal(rt_name, "rt_ffi_f64_dot_ptr") or
                                                                                                    (
                                                                                                        al_equal(rt_name, "rt_ffi_scan_copy_json_str") or
                                                                                                        (
                                                                                                            al_equal(rt_name, "rt_ffi_parse_i64_to") or
                                                                                                            (
                                                                                                                al_equal(rt_name, "rt_ffi_read_leb128_to") or
                                                                                                                (
                                                                                                                    al_equal(rt_name, "rt_ffi_read_zigzag_to") or
                                                                                                                    (
                                                                                                                        al_equal(rt_name, "rt_ffi_read_zigzag_array") or
                                                                                                                        (
                                                                                                                            al_equal(rt_name, "rt_ffi_parse_f64_to") or
                                                                                                                            (
                                                                                                                                al_equal(rt_name, "rt_ffi_write_leb128") or
                                                                                                                                (
                                                                                                                                    al_equal(rt_name, "rt_ffi_write_zigzag") or
                                                                                                                                    (
                                                                                                                                        al_equal(rt_name, "rt_ffi_write_zigzag_from") or
                                                                                                                                        (
                                                                                                                                            al_equal(rt_name, "rt_ffi_write_zigzag_array") or
                                                                                                                                            (al_equal(rt_name, "rt_ffi_write_bytes") or al_equal(rt_name, "rt_ffi_write_i64_dec"))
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

# True when a direct `call`/`call.u` inside a candidate acyclic callee is safe to clone during AIR-H inlining.
# Accepts only a static `imm-sym` target distinct from the enclosing callee name (blocking direct self-recursion
# expansion; caller-name indirect recursion is already bounded by the 360/200-inst caller growth budget and the
# 2-pass cap in `xa-air-opt-h-inline-local-fns`). Rejects `ret-guard`/`handler`/`noinline`/`unique`/`caps`/
# `safepoint` attrs (accepting only absent or `(cap ffi)` matching `xa-air-opt-h-inline-call-rt-ok-p`), `unique`
# facts, `unique` dsts, and enforces immutable-data args. Enables fast-path / cold-slow-path helper inlining.
# Under the `keep-frames` data-kinds flag (`xa-air-opt-h-inline-mod`) it accepts none: the callee's frame is live
# across such a non-tail call, so cloning it would drop that frame from runtime backtraces.
def xa_air_opt_h_inline_dir_call_ok_p(opstr, callee_name, valtbl, data_kinds, args, attrs, facts, dsts):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            xa_air_opt_h_inline_data_ok_p(args, data_kinds)
                                                            if (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))
                                                            else None
                                                        )
                                                        if (not al_truthy(xa_air_v_has_fact_p(facts, "unique")))
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "unique")))
                                                    else None
                                                )
                                                if (not al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))
                                                else None
                                            )
                                            if (not al_truthy(xa_air_v_has_attr_p(attrs, "caps")))
                                            else None
                                        )
                                        if al_truthy((
                                            lambda ca:
                                                (al_bool((ca is None)) or al_equal(str(tail(ca)), "ffi"))
                                        )(xa_air_v_get_attr(attrs, "cap")))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(attrs, "handler")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))
                            else None
                        )
                        if (not al_equal(str(xa_air_v_op_arg1(head(args))), callee_name))
                        else None
                    )
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if (al_equal(opstr, "call") or al_equal(opstr, "call.u"))
            else None
        )
        if (data_kinds.get(sym("keep-frames")) is None)
        else None
    )

# Zero-alloc pure non-reentrant string/bytes/len runtime leaves safe to clone inside `-O2` multi-value (`mv-rt`) callees.
# local
def xa_air_opt_h_inline_o2_rt_p(rt_name, data_kinds):
    return (
        al_bool((not (data_kinds.get(sym("rt-ok")) is None))) and
        (
            al_bool((not (data_kinds.get(sym("mv-rt")) is None))) and
            (
                al_equal(rt_name, "rt_b_len") or
                (
                    al_equal(rt_name, "rt_b_string_length") or
                    (
                        al_equal(rt_name, "rt_b_vec_len") or
                        (
                            al_equal(rt_name, "rt_b_i64_vec_len") or
                            (
                                al_equal(rt_name, "rt_b_i32_vec_len") or
                                (
                                    al_equal(rt_name, "rt_b_u8_vec_len") or
                                    (
                                        al_equal(rt_name, "rt_b_f64_vec_len") or
                                        (
                                            al_equal(rt_name, "rt_b_f32_vec_len") or
                                            (
                                                al_equal(rt_name, "rt_b_bytes_find_byte") or
                                                (
                                                    al_equal(rt_name, "rt_b_bytes_find_byte_in") or
                                                    (
                                                        al_equal(rt_name, "rt_b_bytes_skip_ws") or
                                                        (
                                                            al_equal(rt_name, "rt_b_bytes_find_json_special") or
                                                            (
                                                                al_equal(rt_name, "rt_b_bytes_byte") or
                                                                (
                                                                    al_equal(rt_name, "rt_b_bytes_scan_atom") or
                                                                    (
                                                                        al_equal(rt_name, "rt_b_char_code_at") or
                                                                        (al_equal(rt_name, "rt_b_string_eq_at") or al_equal(rt_name, "rt_b_string_find"))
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

# True when a `call.rt` is to a whitelisted leaf runtime safe to clone in an inline (no `unique`/`ret-guard`/
# `handler`/`caps`/`noinline` attrs, only absent or `(cap ffi)`, no `unique` facts or dsts, immutable data args).
def xa_air_opt_h_inline_call_rt_ok_p(ins, valtbl, data_kinds, args, attrs, facts, dsts):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xa_air_opt_h_inline_data_ok_p(args, data_kinds)
                                                if (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))
                                                else None
                                            )
                                            if (not al_truthy(xa_air_v_has_fact_p(facts, "unique")))
                                            else None
                                        )
                                        if (not al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "caps")))
                                    else None
                                )
                                if al_truthy((
                                    lambda ca:
                                        (al_bool((ca is None)) or al_equal(str(tail(ca)), "ffi"))
                                )(xa_air_v_get_attr(attrs, "cap")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(attrs, "handler")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))
                    else None
                )
                if al_truthy((
                    lambda rtn:
                        al_or(
                            xa_air_opt_sroa_inl_rt_p(rtn, data_kinds),
                            lambda: xa_air_opt_h_inline_o2_rt_p(rtn, data_kinds)
                        )
                )(str(xa_air_v_op_arg1(head(args)))))
                else None
            )
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
            else None
        )
        if pairp(args)
        else None
    )

# Checks whether an instruction is safe to clone during AIR-H inlining. In addition to `h.refine` (allowed
# only in multi-block DAG callees), `call.rt` to a whitelisted leaf runtime and the canonical
# `l.tc.load sandbox` / `l.i64.to.ptr` ops emitted inline by `xa-air-l-emit-ffi-scalar` are allowed so
# small `!ffi` helpers whose body is just `(ffi-* ...)` + `(call.rt rt_ffi_*)` can be inlined under the
# existing cap-subset, data-immutability, unique-ownership and attribute safety checks.
def xa_air_opt_h_inline_inst_ok_p(ins, valtbl, data_kinds, allow_refine_p, callee_name):
    op = xa_air_inst_op(ins)
    opstr = str(op)
    info = xa_air_op_info(op)
    if (info is None):
        return None
    else:
        flags = xa_air_v_op_flags(info)
        attrs = xa_air_inst_attrs(ins)
        facts = xa_air_inst_facts(ins)
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        if al_equal(opstr, "call.rt"):
            return xa_air_opt_h_inline_call_rt_ok_p(ins, valtbl, data_kinds, args, attrs, facts, dsts)
        elif (al_equal(opstr, "call") or al_equal(opstr, "call.u")):
            return xa_air_opt_h_inline_dir_call_ok_p(opstr, callee_name, valtbl, data_kinds, args, attrs, facts, dsts)
        elif al_truthy(xa_air_v_any_call_op_p(opstr)):
            return None
        elif al_equal(opstr, "h.refine"):
            a0 = (head(args) if pairp(args) else None)
            ty0 = (
                xa_air_v_op_type(a0, valtbl)
                if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("var")))
                else None
            )
            return (
                (
                    al_bool((not (ty0 is None))) and
                    (
                        al_equal(str(ty0), "val") and
                        (
                            al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "unique")))) and
                            al_bool((not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))))
                        )
                    )
                )
                if al_truthy(allow_refine_p)
                else None
            )
        elif (al_equal(opstr, "h.catch.enter") or
            al_equal(opstr, "h.catch.exit") or
            al_equal(opstr, "h.arena.enter") or
            al_equal(opstr, "h.arena.exit") or
            al_equal(opstr, "h.clo.new") or
            al_equal(opstr, "h.case") or
            al_equal(opstr, "l.alloca") or
            al_equal(opstr, "l.clo.self") or
            al_equal(opstr, "l.sys") or
            al_equal(opstr, "l.tc.store")):
            return None
        elif al_equal(opstr, "l.tc.load"):
            return (
                pairp(args) and
                (
                    pairp(tail(args)) and
                    (
                        al_bool((tail(tail(args)) is None)) and
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
                            (
                                al_equal(xa_air_v_op_arg1(head(args)), "i64") and
                                (
                                    al_eq(xa_air_v_op_tag(head(tail(args))), sym("imm-sym")) and
                                    (
                                        al_equal(xa_air_v_op_arg1(head(tail(args))), "sandbox") and
                                        (
                                            al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "unique")))) and
                                            al_bool((not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(opstr, "l.i64.to.ptr"):
            ca = xa_air_v_get_attr(attrs, "cap")
            return (
                al_bool((not (ca is None))) and
                (
                    al_equal(str(tail(ca)), "ffi") and
                    (
                        al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "unique")))) and
                        al_bool((not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))))
                    )
                )
            )
        elif (not al_num_eq((flags & 1510), 0)):
            return None
        elif al_truthy(xa_air_v_is_consuming_p(ins)):
            return None
        elif al_truthy(xa_air_v_has_fact_p(facts, "unique")):
            return None
        elif al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)):
            return None
        elif (not al_truthy(xa_air_opt_h_inline_data_ok_p(args, data_kinds))):
            return None
        else:
            return True

# Verifies that every instruction in a candidate callee block passes AIR-H inline safety checks.
def xa_air_opt_h_inline_insts_ok_p(insts, i, n, valtbl, data_kinds, allow_refine_p, callee_name):
    if (i >= n):
        return True
    elif (not al_truthy(xa_air_opt_h_inline_inst_ok_p(al_vec_ref(insts, i), valtbl, data_kinds, allow_refine_p, callee_name))):
        return None
    else:
        return xa_air_opt_h_inline_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl, data_kinds, allow_refine_p, callee_name)

# Validates a candidate callee terminator: arity-matching ret, or jump/br/switch (and `trap` for a callee marked
# `trap-ok` by `xa-air-opt-sroa-inl-kinds`) when multi-block inlining is enabled. Also accepts a direct `tailcall` /
# `tailcall.u` to a non-self `imm-sym` target in multi-block (allow-ctrl-p) mode: `xa-air-opt-h-inline-clone-term-tc`
# rewrites it into a `(call g ...)` plus a `(jump post-bname ...)` so fast-path / cold-slow-path helpers inline.
def xa_air_opt_h_inline_term_ok_p(term, nrets, data_kinds, allow_ctrl_p, callee_name):
    if (term is None):
        return None
    else:
        opstr = str(xa_air_term_op(term))
        targs = xa_air_term_args(term)
        tattrs = xa_air_term_attrs(term)
        return (
            (al_bool(al_num_eq(xa_list_len(targs), nrets)) if al_equal(opstr, "ret") else (True if (al_truthy(allow_ctrl_p) and
                (al_equal(opstr, "jump") or
                    al_equal(opstr, "br") or
                    al_equal(opstr, "switch") or
                    (al_equal(opstr, "trap") and al_truthy(data_kinds.get(sym("trap-ok")))))) else ((
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            al_bool((not al_truthy(xa_air_v_has_attr_p(tattrs, "caps")))) and
                                            (
                                                al_bool((not al_truthy(xa_air_v_has_attr_p(tattrs, "safepoint")))) and
                                                al_bool((not al_truthy(xa_air_v_has_attr_p(tattrs, "unique"))))
                                            )
                                        )
                                        if al_truthy((
                                            lambda ca:
                                                (al_bool((ca is None)) or al_equal(str(tail(ca)), "ffi"))
                                        )(xa_air_v_get_attr(tattrs, "cap")))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(tattrs, "noinline")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(tattrs, "handler")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(tattrs, "ret-guard")))
                            else None
                        )
                        if (not al_equal(str(xa_air_v_op_arg1(head(targs))), callee_name))
                        else None
                    )
                    if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))
                    else None
                )
                if pairp(targs)
                else None
            ) if (al_truthy(allow_ctrl_p) and (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u"))) else None)))
            if al_truthy(xa_air_opt_h_inline_data_ok_p(targs, data_kinds))
            else None
        )

# Verifies that every 'blk-ref and 'sw-arm target in a candidate terminator resolves in the callee's blkidx.
def xa_air_opt_h_inline_term_refs_valid_p(ops, blkidx):
    if (ops is None):
        return True
    else:
        op = head(ops)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("blk-ref")):
            if (blkidx.get(xa_air_v_op_arg1(op)) is None):
                return None
            else:
                return xa_air_opt_h_inline_term_refs_valid_p(tail(ops), blkidx)
        elif al_eq(tag, sym("sw-arm")):
            bref = xa_air_v_op_arg2(op)
            if ((not al_eq(xa_air_v_op_tag(bref), sym("blk-ref"))) or
                (blkidx.get(xa_air_v_op_arg1(bref)) is None)):
                return None
            else:
                return xa_air_opt_h_inline_term_refs_valid_p(tail(ops), blkidx)
        else:
            return xa_air_opt_h_inline_term_refs_valid_p(tail(ops), blkidx)

# Checks whether block 0 has any incoming CFG edge, which disqualifies entry-block splicing during multi-block inlining.
def xa_air_opt_h_inline_entry_has_pred_p(blocks, b, nb, blkidx):
    if (b >= nb):
        return None
    else:
        succs = xa_air_opt_blk_succs(al_vec_ref(blocks, b), blkidx)
        if al_truthy(xa_air_opt_list_has_eq_p(succs, 0)):
            return True
        else:
            return xa_air_opt_h_inline_entry_has_pred_p(blocks, al_wrap((b + 1)), nb, blkidx)

# Iterative three-color DFS (gray=1, black=2) detecting back-edges from one starting block in a callee CFG.
def xa_air_opt_h_inline_dfs_acyclic(stk, color, blocks, blkidx):
    if (stk is None):
        return cons(True, color)
    else:
        top = head(stk)
        b = head(top)
        rem = tail(top)
        if (rem is None):
            return xa_air_opt_h_inline_dfs_acyclic(tail(stk), map_put(color, b, 2), blocks, blkidx)
        else:
            s = head(rem)
            nstk = cons(cons(b, tail(rem)), tail(stk))
            sc = color.get(s)
            if ((not (sc is None)) and al_num_eq(sc, 1)):
                return cons(None, color)
            elif ((not (sc is None)) and al_num_eq(sc, 2)):
                return xa_air_opt_h_inline_dfs_acyclic(nstk, color, blocks, blkidx)
            else:
                ss = xa_air_opt_blk_succs(al_vec_ref(blocks, s), blkidx)
                return xa_air_opt_h_inline_dfs_acyclic(cons(cons(s, ss), nstk), map_put(color, s, 1), blocks, blkidx)

# Runs three-color cycle detection across all blocks of a callee to prove its CFG is a DAG.
def xa_air_opt_h_inline_acyclic_all_p(b, nb, color, blocks, blkidx):
    if (b >= nb):
        return True
    elif (not (color.get(b) is None)):
        return xa_air_opt_h_inline_acyclic_all_p(al_wrap((b + 1)), nb, color, blocks, blkidx)
    else:
        ss = xa_air_opt_blk_succs(al_vec_ref(blocks, b), blkidx)
        dr = xa_air_opt_h_inline_dfs_acyclic([cons(b, ss)], map_put(color, b, 1), blocks, blkidx)
        if (head(dr) is None):
            return None
        else:
            return xa_air_opt_h_inline_acyclic_all_p(al_wrap((b + 1)), nb, tail(dr), blocks, blkidx)

# Proves a multi-block callee is acyclic and has an entry block with no predecessors before splicing.
def xa_air_opt_h_inline_acyclic_p(blocks, blkidx):
    nb = al_len(blocks)
    return (
        xa_air_opt_h_inline_acyclic_all_p(0, nb, {}, blocks, blkidx)
        if (not al_truthy(xa_air_opt_h_inline_entry_has_pred_p(blocks, 0, nb, blkidx)))
        else None
    )

# Validates the instruction budget (`max-insts` whole-callee cap), presence of at least one return, and clone
# safety of a DAG candidate. Multiple `ret` blocks are allowed: `xa-air-opt-h-inline-clone-term` converts each
# into a jump passing all return values to the caller's split continuation block.
def xa_air_opt_h_inline_multi_blks_ok_p(blocks, b, nb, nrets, valtbl, blkidx, data_kinds, tot_insts, ret_count, max_insts, callee_name):
    if (b >= nb):
        return al_bool((ret_count >= 1))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        ntot = al_wrap((tot_insts + ni))
        term = xa_air_blk_term(blk)
        nret = (al_wrap((ret_count + 1)) if al_equal(str(xa_air_term_op(term)), "ret") else ret_count)
        if ((al_wrap((ntot + nb)) <= max_insts) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
            al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl)) and
            al_truthy(xa_air_opt_h_inline_insts_ok_p(insts, 0, ni, valtbl, data_kinds, True, callee_name)) and
            al_truthy(xa_air_opt_h_inline_term_ok_p(term, nrets, data_kinds, True, callee_name)) and
            al_truthy(xa_air_opt_h_inline_term_refs_valid_p(xa_air_term_args(term), blkidx))):
            return xa_air_opt_h_inline_multi_blks_ok_p(blocks, al_wrap((b + 1)), nb, nrets, valtbl, blkidx, data_kinds, ntot, nret, max_insts, callee_name)
        else:
            return None

# True when `insts[i..n)` has no heavy generic BigInt/box op (`h.div`, `h.mod`, `h.f64.box`).
# local
def xa_air_opt_h_mv_no_heavy_insts_p(insts, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_equal(op, "h.div") or al_equal(op, "h.mod") or al_equal(op, "h.f64.box")):
            return None
        else:
            return xa_air_opt_h_mv_no_heavy_insts_p(insts, al_wrap((i + 1)), n)

# True when `blocks[b..nb)` has no heavy generic BigInt/box op (admits >12-block pure multi-value DAGs).
# local
def xa_air_opt_h_mv_no_heavy_p(blocks, b: int, nb: int) -> bool:
    if (b >= nb):
        return True
    else:
        is_ = xa_air_blk_insts(al_vec_ref(blocks, b))
        return (
            xa_air_opt_h_mv_no_heavy_p(blocks, al_wrap((b + 1)), nb)
            if al_truthy(xa_air_opt_h_mv_no_heavy_insts_p(is_, 0, al_len(is_)))
            else None
        )

# Classifies a small leaf or bounded acyclic decision tree for inlining under the caller's growth budget. Pure
# (`caps == 0`) fast multi-value (`2..4` returns) DAGs get `<= 96` insts / `<= 28` blocks (other pure MV: `64` / `12`;
# impure MV: `160` / `28`), keeping `--opt-size`, `--wasm-compact`, and code size tightly bounded.
def xa_air_opt_h_inline_callee_ok_p(fn, data_kinds):
    if al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)):
        return None
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        valtbl = xa_air_fn_valtbl(fn)
        nrets = xa_list_len(xa_air_fn_rets(fn))
        pure_p = al_equal(xa_air_fn_caps(fn), 0)
        compact_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact")
        size_p = (compact_p if al_truthy(compact_p) else xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size"))
        mv_fast = (
            (xa_air_opt_h_mv_no_heavy_p(blocks, 0, nb) if (nrets > 1) else None)
            if al_truthy(pure_p)
            else None
        )
        max_insts = (10 if al_truthy(compact_p) else (12 if al_truthy(size_p) else (((96 if al_truthy(mv_fast) else 64) if (nrets > 1) else 720) if al_truthy(pure_p) else (160 if (nrets > 1) else 180))))
        dk_fn = (
            lambda d0:
                (map_put(d0, sym("mv-rt"), True) if (nrets > 1) else d0)
        )(xa_air_opt_sroa_inl_kinds(fn, data_kinds))
        if al_num_eq(nb, 1):
            blk0 = blocks[0]
            insts = xa_air_blk_insts(blk0)
            term = xa_air_blk_term(blk0)
            return (
                (
                    (
                        (
                            (
                                xa_air_opt_h_inline_insts_ok_p(insts, 0, al_len(insts), valtbl, dk_fn, None, xa_air_fn_name(fn))
                                if al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(fn), valtbl))
                                else None
                            )
                            if al_num_eq(xa_list_len(xa_air_blk_params(blk0)), xa_list_len(xa_air_fn_params(fn)))
                            else None
                        )
                        if al_truthy(xa_air_opt_h_inline_term_ok_p(term, nrets, dk_fn, None, xa_air_fn_name(fn)))
                        else None
                    )
                    if (al_len(insts) <= (10 if al_truthy(compact_p) else (12 if al_truthy(size_p) else (120 if al_truthy(pure_p) else 40))))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk0), "handler")))
                else None
            )
        elif ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size"))) and
            (nb >= 2) and
            (nrets <= 4) and
            al_truthy((al_bool((nb <= 3)) if al_truthy(compact_p) else (al_bool((nb <= ((28 if al_truthy(mv_fast) else 12) if (nrets > 1) else 360))) if al_truthy(pure_p) else al_bool((nb <= (28 if (nrets > 1) else 36))))))):
            blk0 = blocks[0]
            blkidx = xa_air_fn_blkidx(fn)
            return (
                (
                    xa_air_opt_h_inline_acyclic_p(blocks, blkidx)
                    if al_truthy(xa_air_opt_h_inline_multi_blks_ok_p(blocks, 0, nb, nrets, valtbl, blkidx, dk_fn, 0, 0, max_insts, xa_air_fn_name(fn)))
                    else None
                )
                if al_num_eq(xa_list_len(xa_air_blk_params(blk0)), xa_list_len(xa_air_fn_params(fn)))
                else None
            )
        else:
            return None

# Indexes each module function name to its declared AIR return-type list.
# local
def xa_air_opt_h_inline_build_rets_map(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        return xa_air_opt_h_inline_build_rets_map(tail(fns), map_put(acc, xa_air_fn_name(fn), xa_air_fn_rets(fn)))

# True when every `tailcall` / `tailcall.u` terminator in `blocks` targets a known function whose return
# signature exactly matches `fn-rets` (required because rewriting `tailcall g` to non-tail `(call g ...)`
# enforces exact call return-arity match, unlike shorter-returning `val` tailcalls).
# local
def xa_air_opt_h_inline_tc_rets_match_p(blocks, b, nb, fn_rets, rets_map):
    if (b >= nb):
        return True
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        if (term is None):
            return None
        else:
            opstr = str(xa_air_term_op(term))
            targs = xa_air_term_args(term)
            if (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
                tgt = (
                    str(xa_air_v_op_arg1(head(targs)))
                    if (pairp(targs) and al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
                    else None
                )
                if ((not (tgt is None)) and (tgt in rets_map) and al_equal(rets_map.get(tgt), fn_rets)):
                    return xa_air_opt_h_inline_tc_rets_match_p(blocks, al_wrap((b + 1)), nb, fn_rets, rets_map)
                else:
                    return None
            else:
                return xa_air_opt_h_inline_tc_rets_match_p(blocks, al_wrap((b + 1)), nb, fn_rets, rets_map)

# Accumulates inline-eligible module callees whose tailcalls match their own return signature.
def xa_air_opt_h_inline_build_cands_loop(fns, data_kinds, rets_map, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        ok = (
            xa_air_opt_h_inline_tc_rets_match_p(blks, 0, al_len(blks), xa_air_fn_rets(fn), rets_map)
            if al_truthy(xa_air_opt_h_inline_callee_ok_p(fn, data_kinds))
            else None
        )
        nacc = (map_put(acc, xa_air_fn_name(fn), fn) if al_truthy(ok) else acc)
        return xa_air_opt_h_inline_build_cands_loop(tail(fns), data_kinds, rets_map, nacc)

# Collects all module functions passing xa-air-opt-h-inline-callee-ok-p and tailcall return parity into a callee map.
def xa_air_opt_h_inline_build_cands(fns, data_kinds, acc):
    return xa_air_opt_h_inline_build_cands_loop(fns, data_kinds, xa_air_opt_h_inline_build_rets_map(fns, {}), acc)

# Verifies that call-site argument count and SSA types exactly match the callee's entry parameters.
def xa_air_opt_h_inline_args_match_p(cargs, cparams, valtbl):
    if ((cargs is None) and (cparams is None)):
        return True
    elif ((cargs is None) or (cparams is None)):
        return None
    else:
        aty = xa_air_v_op_type(head(cargs), valtbl)
        pty = xa_air_v_param_type(head(cparams))
        if ((not (aty is None)) and al_truthy(xa_air_type_eq_p(aty, pty))):
            return xa_air_opt_h_inline_args_match_p(tail(cargs), tail(cparams), valtbl)
        else:
            return None

# Verifies that call-site destination count and SSA types exactly match the callee's return signature.
def xa_air_opt_h_inline_dsts_match_p(dsts, frets):
    if ((dsts is None) and (frets is None)):
        return True
    elif ((dsts is None) or (frets is None)):
        return None
    else:
        if al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(head(dsts)), head(frets))):
            return xa_air_opt_h_inline_dsts_match_p(tail(dsts), tail(frets))
        else:
            return None

# Substitutes a cloned callee 'var operand through the inliner's fresh-name/argument map.
def xa_air_opt_h_inline_subst_op(opnd, subst):
    if (pairp(opnd) and al_eq(head(opnd), sym("var"))):
        rep = subst.get(nth(1, opnd))
        if (rep is None):
            return opnd
        else:
            return rep
    else:
        return opnd

# Applies the inliner's variable-renaming map across a list of cloned callee operands.
def xa_air_opt_h_inline_subst_ops(ops, subst, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_inline_subst_ops(tail(ops), subst, cons(xa_air_opt_h_inline_subst_op(head(ops), subst), acc))

# Rewrites variable names inside ("len-of" v) facts on cloned instructions, dropping the fact if replaced by a non-var.
def xa_air_opt_h_inline_rename_fact(f, subst):
    if (pairp(f) and al_equal(head(f), "len-of") and pairp(tail(f))):
        rep = xa_air_opt_h_inline_subst_op([sym("var"), nth(1, f)], subst)
        if al_eq(xa_air_v_op_tag(rep), sym("var")):
            return ["len-of", xa_air_v_op_arg1(rep)]
        else:
            return None
    else:
        return f

# Renames all variable-bearing facts on a cloned callee instruction.
def xa_air_opt_h_inline_rename_facts(facts, subst, acc):
    if (facts is None):
        return reverse(acc)
    else:
        nf = xa_air_opt_h_inline_rename_fact(head(facts), subst)
        return xa_air_opt_h_inline_rename_facts(tail(facts), subst, (acc if (nf is None) else cons(nf, acc)))

# Binds callee parameters to call-site args, materializing h.const temps for non-var val args to keep 'var invariants.
def xa_air_opt_h_inline_bind_params(cparams, cargs, src, used_names, cur_vt, cnt, inl_subst, acc, emitted):
    if (cparams is None):
        return [used_names, cur_vt, cnt, inl_subst, acc, emitted]
    else:
        p = head(cparams)
        pname = xa_air_v_param_name(p)
        pty = xa_air_v_param_type(p)
        carg = head(cargs)
        if al_eq(xa_air_v_op_tag(carg), sym("var")):
            return xa_air_opt_h_inline_bind_params(tail(cparams), tail(cargs), src, used_names, cur_vt, cnt, map_put(inl_subst, pname, carg), acc, emitted)
        elif al_equal(str(pty), "val"):
            fr = xa_air_opt_fresh_var((pname + "_i"), cnt, used_names)
            tname = head(fr)
            pf = xa_air_opt_h_def_proven_fact("h.const", [carg])
            nfacts = (None if (pf is None) else [pf])
            cins = xa_air_mk_inst([[tname, "val"]], "h.const", [carg], nfacts, src, None)
            return xa_air_opt_h_inline_bind_params(tail(cparams), tail(cargs), src, map_put(used_names, tname, True), map_put(cur_vt, tname, [-1, "val", nfacts, -1, -1, "h.const"]), tail(fr), map_put(inl_subst, pname, [sym("var"), tname]), cons(cins, acc), al_wrap((emitted + 1)))
        else:
            return xa_air_opt_h_inline_bind_params(tail(cparams), tail(cargs), src, used_names, cur_vt, cnt, map_put(inl_subst, pname, carg), acc, emitted)

# Allocates caller-unique SSA names for a cloned instruction's destinations and records them in inl-subst and valtbl.
def xa_air_opt_h_inline_rename_dsts(cdsts, inst_facts, op, used_names, cur_vt, cnt, inl_subst, acc):
    if (cdsts is None):
        return [reverse(acc), used_names, cur_vt, cnt, inl_subst]
    else:
        d = head(cdsts)
        dname = xa_air_v_dst_name(d)
        dty = xa_air_v_dst_type(d)
        fr = xa_air_opt_fresh_var((dname + "_i"), cnt, used_names)
        ndname = head(fr)
        ncnt = tail(fr)
        nused = map_put(used_names, ndname, True)
        ncur_vt = map_put(cur_vt, ndname, [-1, dty, inst_facts, -1, -1, op])
        nsubst = map_put(inl_subst, dname, [sym("var"), ndname])
        return xa_air_opt_h_inline_rename_dsts(tail(cdsts), inst_facts, op, nused, ncur_vt, ncnt, nsubst, cons([ndname, dty], acc))

# Clones a callee block's instructions into the caller with fresh destinations, substituted args, renamed facts, and source spans.
def xa_air_opt_h_inline_clone_insts(cinsts, i, n, call_src, used_names, cur_vt, cnt, inl_subst, acc):
    if (i >= n):
        return [used_names, cur_vt, cnt, inl_subst, acc]
    else:
        cins = al_vec_ref(cinsts, i)
        op = xa_air_inst_op(cins)
        cfacts = xa_air_inst_facts(cins)
        nargs = xa_air_opt_h_inline_subst_ops(xa_air_inst_args(cins), inl_subst, None)
        dr = xa_air_opt_h_inline_rename_dsts(xa_air_inst_dsts(cins), cfacts, op, used_names, cur_vt, cnt, inl_subst, None)
        ndsts = nth(0, dr)
        u1 = nth(1, dr)
        vt1 = nth(2, dr)
        cnt1 = nth(3, dr)
        sub1 = nth(4, dr)
        nfacts = xa_air_opt_h_inline_rename_facts(cfacts, sub1, None)
        csrc = xa_dws_inl_merge(xa_air_inst_src(cins), call_src)
        nins = xa_air_mk_inst(ndsts, op, nargs, nfacts, csrc, xa_air_inst_attrs(cins))
        return xa_air_opt_h_inline_clone_insts(cinsts, al_wrap((i + 1)), n, call_src, u1, vt1, cnt1, sub1, cons(nins, acc))

# Wires single-block callee return values to call destinations via ret-subst (for vars) or materialized const ops (for immediates).
def xa_air_opt_h_inline_bind_rets(dsts, srets, src, ret_subst, acc, emitted):
    if (dsts is None):
        return [ret_subst, acc, emitted]
    else:
        d = head(dsts)
        dname = xa_air_v_dst_name(d)
        dty = xa_air_v_dst_type(d)
        r = head(srets)
        if al_eq(xa_air_v_op_tag(r), sym("var")):
            return xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, map_put(ret_subst, dname, r), acc, emitted)
        elif al_equal(str(dty), "val"):
            pf = xa_air_opt_h_def_proven_fact("h.const", [r])
            nfacts = (None if (pf is None) else [pf])
            cins = xa_air_mk_inst([d], "h.const", [r], nfacts, src, None)
            return xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, ret_subst, cons(cins, acc), al_wrap((emitted + 1)))
        elif (al_equal(str(dty), "i64") and al_eq(xa_air_v_op_tag(r), sym("imm-i"))):
            cins = xa_air_mk_inst([d], "l.add", [r, [sym("imm-i"), 0]], None, src, None)
            return xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, ret_subst, cons(cins, acc), al_wrap((emitted + 1)))
        else:
            return xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, map_put(ret_subst, dname, r), acc, emitted)

# Sums instruction counts across a callee's blocks to enforce the per-caller 200-inst inlining budget.
def xa_air_opt_h_inline_count_insts_blks(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_opt_h_inline_count_insts_blks(blocks, al_wrap((b + 1)), nb, al_wrap((acc + al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))))

# Seeds the caller's used-block-name set so cloned callee blocks and split continuations never collide.
def xa_air_opt_h_inline_seed_bnames(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_opt_h_inline_seed_bnames(blocks, al_wrap((b + 1)), nb, map_put(acc, xa_air_blk_name(al_vec_ref(blocks, b)), True))

# Allocates fresh caller-unique block names for every block of a multi-block callee.
def xa_air_opt_h_inline_alloc_bnames(blocks, b, nb, used_bnames, b_cnt, bname_map):
    if (b >= nb):
        return [used_bnames, b_cnt, bname_map]
    else:
        old_bn = xa_air_blk_name(al_vec_ref(blocks, b))
        fr = xa_air_opt_fresh_var((old_bn + "_ib"), b_cnt, used_bnames)
        new_bn = head(fr)
        ncnt = tail(fr)
        return xa_air_opt_h_inline_alloc_bnames(blocks, al_wrap((b + 1)), nb, map_put(used_bnames, new_bn, True), ncnt, map_put(bname_map, old_bn, new_bn))

# Allocates fresh SSA names for a cloned non-entry callee block's parameters and updates inl-subst and valtbl.
def xa_air_opt_h_inline_rename_bparams(bparams, used_names, cur_vt, cnt, inl_subst, acc):
    if (bparams is None):
        return [reverse(acc), used_names, cur_vt, cnt, inl_subst]
    else:
        p = head(bparams)
        pname = xa_air_v_param_name(p)
        pty = xa_air_v_param_type(p)
        pfacts = xa_air_v_param_facts(p)
        fr = xa_air_opt_fresh_var((pname + "_i"), cnt, used_names)
        npname = head(fr)
        ncnt = tail(fr)
        nused = map_put(used_names, npname, True)
        ncur_vt = map_put(cur_vt, npname, [-1, pty, pfacts, -1, -1, "param"])
        nsubst = map_put(inl_subst, pname, [sym("var"), npname])
        return xa_air_opt_h_inline_rename_bparams(tail(bparams), nused, ncur_vt, ncnt, nsubst, cons([npname, pty, pfacts], acc))

# Remaps a cloned 'blk-ref target label through bname-map and substitutes its block-argument operands.
def xa_air_opt_h_inline_rewrite_blk_ref(opnd, inl_subst, bname_map):
    old_bn = nth(1, opnd)
    new_bn = bname_map.get(old_bn)
    return [
        sym("blk-ref"),
        (old_bn if (new_bn is None) else new_bn),
        xa_air_opt_h_inline_subst_ops(nth(2, opnd), inl_subst, None)
    ]

# Rewrites a single terminator operand ('var, 'blk-ref, or 'sw-arm) for a cloned callee block.
def xa_air_opt_h_inline_rewrite_term_op(opnd, inl_subst, bname_map):
    if (not pairp(opnd)):
        return opnd
    else:
        tag = head(opnd)
        if al_eq(tag, sym("var")):
            return xa_air_opt_h_inline_subst_op(opnd, inl_subst)
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_opt_h_inline_rewrite_blk_ref(opnd, inl_subst, bname_map)
        elif al_eq(tag, sym("sw-arm")):
            tgt = nth(2, opnd)
            return [
                sym("sw-arm"),
                nth(1, opnd),
                (
                    xa_air_opt_h_inline_rewrite_blk_ref(tgt, inl_subst, bname_map)
                    if (pairp(tgt) and al_eq(head(tgt), sym("blk-ref")))
                    else tgt
                )
            ]
        else:
            return opnd

# Rewrites all operands of a cloned callee block's non-return terminator.
def xa_air_opt_h_inline_rewrite_term_ops(ops, inl_subst, bname_map, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_inline_rewrite_term_ops(tail(ops), inl_subst, bname_map, cons(xa_air_opt_h_inline_rewrite_term_op(head(ops), inl_subst, bname_map), acc))

# Clones a multi-block callee terminator, lowering ret into a jump to the caller's split continuation block.
def xa_air_opt_h_inline_clone_term(term, post_bname, call_src, inl_subst, bname_map):
    opstr = str(xa_air_term_op(term))
    targs = xa_air_term_args(term)
    tsrc = xa_dws_inl_merge(xa_air_term_src(term), call_src)
    if al_equal(opstr, "ret"):
        srets = xa_air_opt_h_inline_subst_ops(targs, inl_subst, None)
        return xa_air_mk_term("jump", [[sym("blk-ref"), post_bname, srets]], tsrc, None)
    else:
        return xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_opt_h_inline_rewrite_term_ops(targs, inl_subst, bname_map, None),
            tsrc,
            xa_air_term_attrs(term)
        )

# Allocates fresh caller-unique SSA dsts (names `_tc_r0`..`_tc_r{k-1}`) of types `frets` for a tailcall rewrite,
# registering each in `cur-vt`. Returns (list dsts var-ops used-names cur-vt cnt) with var-ops as the `(var name)`
# operand list the follow-on `jump` will carry as continuation-block arguments.
def xa_air_opt_h_inline_tc_fresh_dsts(frets, i, n, used_names, cur_vt, cnt, dsts_acc, vars_acc):
    if (i >= n):
        return [reverse(dsts_acc), reverse(vars_acc), used_names, cur_vt, cnt]
    else:
        ty = head(frets)
        fr = xa_air_opt_fresh_var("_tc_r", cnt, used_names)
        nm = head(fr)
        ncnt = tail(fr)
        return xa_air_opt_h_inline_tc_fresh_dsts(tail(frets), al_wrap((i + 1)), n, map_put(used_names, nm, True), map_put(cur_vt, nm, [-1, ty, None, -1, -1, "call"]), ncnt, cons([nm, ty], dsts_acc), cons([sym("var"), nm], vars_acc))

# Tailcall-aware variant of `xa-air-opt-h-inline-clone-term` used by `xa-air-opt-h-inline-clone-blks-rpo-tc`.
# Lowers `ret` into a jump to the caller's split continuation block, and lowers a non-self direct `tailcall` /
# `tailcall.u` (as pre-validated by `xa-air-opt-h-inline-term-ok-p`) into a `(call g ...)` + `(jump post-bname ...)`
# pair so fast-path / cold-slow-path helpers inline end-to-end. Returns (list new-term extra-insts used cur-vt cnt);
# extra-insts is nil for non-tailcall terminators.
def xa_air_opt_h_inline_clone_term_tc(term, post_bname, call_src, inl_subst, bname_map, frets, mv_exact_p, used_names, cur_vt, cnt):
    opstr = str(xa_air_term_op(term))
    targs = xa_air_term_args(term)
    tsrc = xa_dws_inl_merge(xa_air_term_src(term), call_src)
    if al_equal(opstr, "ret"):
        srets = xa_air_opt_h_inline_subst_ops(targs, inl_subst, None)
        return [
            xa_air_mk_term("jump", [[sym("blk-ref"), post_bname, srets]], tsrc, None),
            None,
            used_names,
            cur_vt,
            cnt
        ]
    elif (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
        nargs = xa_air_opt_h_inline_subst_ops(targs, inl_subst, None)
        tattrs0 = xa_air_term_attrs(term)
        nrets = xa_list_len(frets)
        tattrs = (
            cons(["mv-exact", True], tattrs0)
            if (al_truthy(mv_exact_p) and
                (nrets >= 2) and
                (xa_air_v_get_attr(tattrs0, "mv-exact") is None) and
                (not al_truthy(xa_air_v_has_attr_p(tattrs0, "ret-guard"))))
            else tattrs0
        )
        fr = xa_air_opt_h_inline_tc_fresh_dsts(frets, 0, nrets, used_names, cur_vt, cnt, None, None)
        ndsts = nth(0, fr)
        nvars = nth(1, fr)
        u1 = nth(2, fr)
        vt1 = nth(3, fr)
        cnt1 = nth(4, fr)
        call_op = ("call.u" if al_equal(opstr, "tailcall.u") else "call")
        call_ins = xa_air_mk_inst(ndsts, call_op, nargs, None, tsrc, tattrs)
        jump_term = xa_air_mk_term("jump", [[sym("blk-ref"), post_bname, nvars]], tsrc, None)
        return [jump_term, [call_ins], u1, vt1, cnt1]
    else:
        return [
            xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_opt_h_inline_rewrite_term_ops(targs, inl_subst, bname_map, None),
                tsrc,
                xa_air_term_attrs(term)
            ),
            None,
            used_names,
            cur_vt,
            cnt
        ]

# Clones a multi-block callee's blocks in RPO order into extra-blks-m so value renamings dominate all cloned uses.
def xa_air_opt_h_inline_clone_blks_rpo(crpo, cblocks, bname_map, post_bname, call_src, used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m):
    if (crpo is None):
        return [used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m]
    else:
        cb = head(crpo)
        cblk = al_vec_ref(cblocks, cb)
        new_bn = bname_map.get(xa_air_blk_name(cblk))
        pr = (
            [None, used_names, cur_vt, cnt, inl_subst]
            if al_num_eq(cb, 0)
            else xa_air_opt_h_inline_rename_bparams(xa_air_blk_params(cblk), used_names, cur_vt, cnt, inl_subst, None)
        )
        nbparams = nth(0, pr)
        cinsts = xa_air_blk_insts(cblk)
        cl = xa_air_opt_h_inline_clone_insts(cinsts, 0, al_len(cinsts), call_src, nth(1, pr), nth(2, pr), nth(3, pr), nth(4, pr), None)
        ninsts = xa_air_list_to_vec(reverse(nth(4, cl)))
        nterm = xa_air_opt_h_inline_clone_term(xa_air_blk_term(cblk), post_bname, call_src, nth(3, cl), bname_map)
        __th_1 = cblk
        __th_2 = xa_air_blk_attrs(__th_1)
        __th_3 = xa_air_mk_blk(next_bid, new_bn, nbparams, ninsts, nterm, __th_2)
        __th_4 = map_put(extra_blks_m, next_bid, __th_3)
        return xa_air_opt_h_inline_clone_blks_rpo(tail(crpo), cblocks, bname_map, post_bname, call_src, nth(0, cl), nth(1, cl), nth(2, cl), nth(3, cl), al_wrap((next_bid + 1)), __th_4)

# True when a candidate acyclic callee contains any `tailcall` / `tailcall.u` terminator that would, after
# cloning via `xa-air-opt-h-inline-clone-term-tc`, lower to `(call caller-name ...) + (jump post ...)` inside
# the caller: a non-tail self-recursion that the compiler can never prove bounded. Rejecting such inlinings
# preserves mutual tail recursion (e.g. the classic `even-p` <-> `odd-p` pair) under our fast-path cold-call
# inlining extension.
def xa_air_opt_h_inline_blk_tc_targets_p(blk, caller_name):
    term = xa_air_blk_term(blk)
    if (term is None):
        return None
    else:
        opstr = str(xa_air_term_op(term))
        targs = xa_air_term_args(term)
        return (
            (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")) and
            (
                pairp(targs) and
                (
                    al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(head(targs))), caller_name)
                )
            )
        )

# Walks every block of a candidate callee rejecting it when any tailcall terminator targets caller-name.
def xa_air_opt_h_inline_callee_tc_safe_p(blocks, b, nb, caller_name):
    if (b >= nb):
        return True
    elif al_truthy(xa_air_opt_h_inline_blk_tc_targets_p(al_vec_ref(blocks, b), caller_name)):
        return None
    else:
        return xa_air_opt_h_inline_callee_tc_safe_p(blocks, al_wrap((b + 1)), nb, caller_name)

# Tailcall-aware RPO clone used by the fast-path / cold-slow-path AIR-H inliner: identical to
# `xa-air-opt-h-inline-clone-blks-rpo` but threads `callee-frets` through `xa-air-opt-h-inline-clone-term-tc`
# so block-ending `tailcall` / `tailcall.u` terminators are lowered into `(call g ...)` + `(jump post-bname ...)`.
def xa_air_opt_h_inline_clone_blks_rpo_tc(crpo, cblocks, bname_map, post_bname, call_src, callee_frets, mv_exact_p, used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m):
    if (crpo is None):
        return [used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m]
    else:
        cb = head(crpo)
        cblk = al_vec_ref(cblocks, cb)
        new_bn = bname_map.get(xa_air_blk_name(cblk))
        pr = (
            [None, used_names, cur_vt, cnt, inl_subst]
            if al_num_eq(cb, 0)
            else xa_air_opt_h_inline_rename_bparams(xa_air_blk_params(cblk), used_names, cur_vt, cnt, inl_subst, None)
        )
        nbparams = nth(0, pr)
        cinsts = xa_air_blk_insts(cblk)
        cl = xa_air_opt_h_inline_clone_insts(cinsts, 0, al_len(cinsts), call_src, nth(1, pr), nth(2, pr), nth(3, pr), nth(4, pr), None)
        tr = xa_air_opt_h_inline_clone_term_tc(xa_air_blk_term(cblk), post_bname, call_src, nth(3, cl), bname_map, callee_frets, mv_exact_p, nth(0, cl), nth(1, cl), nth(2, cl))
        nterm = nth(0, tr)
        tc_extra = nth(1, tr)
        u2 = nth(2, tr)
        vt2 = nth(3, tr)
        cnt2 = nth(4, tr)
        ninsts = xa_air_list_to_vec(reverse((nth(4, cl) if (tc_extra is None) else cons(head(tc_extra), nth(4, cl)))))
        return xa_air_opt_h_inline_clone_blks_rpo_tc(tail(crpo), cblocks, bname_map, post_bname, call_src, callee_frets, mv_exact_p, u2, vt2, cnt2, nth(3, cl), al_wrap((next_bid + 1)), map_put(extra_blks_m, next_bid, xa_air_mk_blk(next_bid, new_bn, nbparams, ninsts, nterm, xa_air_blk_attrs(cblk))))

# Operand is provably "fix"-tagged: fixnum-fitting `imm-i`, or SSA `var` whose valtbl facts carry "fix".
def xa_air_opt_h_op_proven_fix_p(opnd, valtbl):
    tag = xa_air_v_op_tag(opnd)
    if al_eq(tag, sym("imm-i")):
        v = xa_air_v_op_arg1(opnd)
        return ((xa_air_l_fixnum_fits(v) if (not f64p(v)) else None) if numberp(v) else None)
    elif al_eq(tag, sym("var")):
        return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(opnd), valtbl), "fix")
    else:
        return None

# Builds a list of n booleans, all `v` (v=t seeds GFP all-true, v=nil marks unprovable exits).
def xa_air_opt_h_mkbs(n, v, acc):
    if (n <= 0):
        return acc
    else:
        return xa_air_opt_h_mkbs(al_wrap((n - 1)), v, cons(v, acc))

# Pairwise-AND of two equal-length boolean lists.
def xa_air_opt_h_and_bools(xs, ys, acc):
    if ((xs is None) or (ys is None)):
        return reverse(acc)
    else:
        return xa_air_opt_h_and_bools(tail(xs), tail(ys), cons((head(ys) if al_truthy(head(xs)) else None), acc))

# Per-slot fix booleans for a `ret` operand list; args shorter than nrets fill with nil.
def xa_air_opt_h_ret_args_fix(args, valtbl, i, nrets, acc):
    if (i >= nrets):
        return reverse(acc)
    else:
        a = (nth(i, args) if (i < xa_list_len(args)) else None)
        return xa_air_opt_h_ret_args_fix(args, valtbl, al_wrap((i + 1)), nrets, cons((xa_air_opt_h_op_proven_fix_p(a, valtbl) if (not (a is None)) else None), acc))

# Per-slot fix booleans for one exit (`ret` or direct `tailcall`/`tailcall.u`); nil if target unprovable.
def xa_air_opt_h_ret_slot_fix(term, valtbl, fn_fix_map, nrets):
    op = str(xa_air_term_op(term))
    args = xa_air_term_args(term)
    if al_equal(op, "ret"):
        return xa_air_opt_h_ret_args_fix(args, valtbl, 0, nrets, None)
    elif (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
        cn = (
            str(xa_air_v_op_arg1(head(args)))
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        entry = (None if (cn is None) else fn_fix_map.get(cn))
        if ((not (entry is None)) and al_num_eq(xa_list_len(entry), nrets)):
            return entry
        else:
            return None
    else:
        return None

# Visits every block of one function AND-ing per-slot fix contributions across all exits. Internal
# terminators (jump/br/switch/null) contribute nothing; unknown exits (tailcall.clo etc.) force all-false.
def xa_air_opt_h_fn_slot_fix_visit_blks(blocks, b, nb, valtbl, fn_fix_map, nrets, acc):
    if (b >= nb):
        if (acc is None):
            return xa_air_opt_h_mkbs(nrets, None, None)
        else:
            return acc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        op = (None if (term is None) else str(xa_air_term_op(term)))
        if ((op is None) or
            al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "trap")):
            return xa_air_opt_h_fn_slot_fix_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fn_fix_map, nrets, acc)
        elif (al_equal(op, "ret") or al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
            this = xa_air_opt_h_ret_slot_fix(term, valtbl, fn_fix_map, nrets)
            this2 = (xa_air_opt_h_mkbs(nrets, None, None) if (this is None) else this)
            nacc = (this2 if (acc is None) else xa_air_opt_h_and_bools(acc, this2, None))
            return xa_air_opt_h_fn_slot_fix_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fn_fix_map, nrets, nacc)
        else:
            return xa_air_opt_h_mkbs(nrets, None, None)

# Seeds GFP with all-true booleans for every local fn with at least one return.
# !unique: acc: !map, -> !map
def xa_air_opt_h_fn_slot_fix_init(funcs, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (funcs is None):
        return acc
    else:
        fn = head(funcs)
        nrets = xa_list_len(xa_air_fn_rets(fn))
        return xa_air_opt_h_fn_slot_fix_init(tail(funcs), (
            acc
            if (nrets <= 0)
            else map_put(acc, xa_air_fn_name(fn), xa_air_opt_h_mkbs(nrets, True, None))
        ))

# One GFP sweep: recomputes every fn's per-slot fix bool list using `prev-map` for tailcall lookups.
# !unique: acc: !map
def xa_air_opt_h_fn_slot_fix_iter(funcs, acc: dict[Any, Any], chg, prev_map):
    if (funcs is None):
        return cons(acc, chg)
    else:
        fn = head(funcs)
        nrets = xa_list_len(xa_air_fn_rets(fn))
        if (nrets <= 0):
            return xa_air_opt_h_fn_slot_fix_iter(tail(funcs), acc, chg, prev_map)
        else:
            bs = xa_air_opt_h_fn_slot_fix_visit_blks(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), xa_air_fn_valtbl(fn), prev_map, nrets, None)
            name = xa_air_fn_name(fn)
            diff = al_bool((not al_equal(prev_map.get(name), bs)))
            return xa_air_opt_h_fn_slot_fix_iter(tail(funcs), map_put(acc, name, bs), (chg if al_truthy(chg) else diff), prev_map)

# Bounded (<=8 sweeps) GFP of `fn-name -> (list bool_0 ...)`; AND across every returning exit so a slot's
# bool goes from t to nil as soon as any ret returns a non-proven-fix value or any tailcall targets a
# function whose matching slot is not proven fix.
def xa_air_opt_h_fn_slot_fix_fp(funcs, prev, iter, maxi):
    if (iter >= maxi):
        return {}
    else:
        r = xa_air_opt_h_fn_slot_fix_iter(funcs, {}, None, prev)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_air_opt_h_fn_slot_fix_fp(funcs, head(r), al_wrap((iter + 1)), maxi)

# Public builder: returns the converged fn-slot-fix-map keyed by local fn name.
def xa_air_opt_h_fn_slot_fix_build(funcs):
    return xa_air_opt_h_fn_slot_fix_fp(funcs, xa_air_opt_h_fn_slot_fix_init(funcs, {}), 0, 8)

# Translates per-slot fix booleans into a list of facts lists; only `val`-typed slots get `("fix")` when proven.
def xa_air_opt_h_inline_mv_slot_facts(fix_bs, dsts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_inline_mv_slot_facts((tail(fix_bs) if pairp(fix_bs) else None), tail(dsts), cons(
            (
                ["fix"]
                if (pairp(fix_bs) and
                    al_truthy(head(fix_bs)) and
                    al_equal(str(xa_air_v_dst_type(head(dsts))), "val"))
                else None
            ),
            acc
        ))

# Per-slot facts list for continuation params: scalar calls keep instr facts on the single dst;
# multi-value calls consult `fn-fix-m` so proven-fix return slots retain their refinement across inlining.
def xa_air_opt_h_inline_post_slot_facts(dsts, callee_name, fn_fix_m, scalar_facts):
    if (dsts is None):
        return None
    elif (tail(dsts) is None):
        return [scalar_facts]
    else:
        return xa_air_opt_h_inline_mv_slot_facts(fn_fix_m.get(callee_name), dsts, None)

# Makes one continuation parameter per call result; `per-slot-facts` lists the facts attached to each dst in
# order. Scalar calls use the instruction's full fact list; multi-value calls use per-slot fix bits from
# `fn-fix-m` so proven-fix return slots retain their refinement across the inlined boundary.
def xa_air_opt_h_inline_post_params(dsts, per_slot_facts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        d0 = head(dsts)
        sf = (head(per_slot_facts) if pairp(per_slot_facts) else None)
        return xa_air_opt_h_inline_post_params(tail(dsts), (tail(per_slot_facts) if pairp(per_slot_facts) else None), cons([xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), sf], acc))

# Splices eligible direct calls or splits the caller block around a cloned DAG, enforcing call guards,
# types and a caller growth budget of 360 for pure callees or 200 for impure ones.
def xa_air_opt_h_inline_insts(insts, i, n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, acc, chg):
    if (i >= n):
        return [
            xa_air_list_to_vec(reverse(acc)),
            cur_bid,
            cur_bname,
            cur_bparams,
            cur_battrs,
            used_names,
            cur_vt,
            cnt,
            used_bnames,
            b_cnt,
            next_bid,
            ret_subst,
            added,
            blks_m,
            extra_blks_m,
            chg
        ]
    else:
        orig = al_vec_ref(insts, i)
        ins = (orig if al_num_eq(al_len(ret_subst), 0) else xa_air_opt_subst_inst(orig, ret_subst))
        sub_chg = al_bool((not al_eq(ins, orig)))
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        attrs = xa_air_inst_attrs(ins)
        callee = (
            (
                lambda cn:
                    (None if al_equal(cn, caller_name) else cand_map.get(cn))
            )(str(xa_air_v_op_arg1(head(args))))
            if (al_equal(opstr, "call") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "noinline"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "cap"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "caps"))) and
                (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))) and
                (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, cur_vt))))
            else None
        )
        if (callee is None):
            return xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, cons(ins, acc), (chg if al_truthy(chg) else sub_chg))
        else:
            callee_caps = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(callee))
            cargs = tail(args)
            cblocks = xa_air_fn_blocks(callee)
            cnb = al_len(cblocks)
            cblk0 = cblocks[0]
            cparams = xa_air_blk_params(cblk0)
            tot_cni = (
                al_len(xa_air_blk_insts(cblk0))
                if al_num_eq(cnb, 1)
                else xa_air_opt_h_inline_count_insts_blks(cblocks, 0, cnb, 0)
            )
            nargs = xa_list_len(cargs)
            est_raw = al_wrap((tot_cni + al_wrap((nargs + al_wrap((xa_list_len(dsts) + cnb))))))
            tiny_leaf = (
                (xa_air_opt_h_fn_leaf_only_p(callee) if (tot_cni <= 20) else None)
                if al_num_eq(callee_caps, 0)
                else None
            )
            const_bonus = (
                (
                    (
                        lambda nc:
                            (al_bool((nc >= 4)) and al_bool((al_wrap((nc * 2)) >= nargs)))
                    )(xa_air_opt_h_inline_const_args(cargs, cur_vt, 0))
                    if (nargs >= 4)
                    else None
                )
                if al_num_eq(callee_caps, 0)
                else None
            )
            est_max = ((est_raw >> 2) if (al_truthy(tiny_leaf) or al_truthy(const_bonus)) else est_raw)
            caller_budget = (1600 if al_truthy(tiny_leaf) else (1200 if al_truthy(const_bonus) else (400 if al_num_eq(callee_caps, 0) else 300)))
            can_inline = (
                (
                    (
                        (
                            xa_air_opt_h_inline_callee_tc_safe_p(cblocks, 0, cnb, caller_name)
                            if al_truthy(xa_air_opt_h_inline_dsts_match_p(dsts, xa_air_fn_rets(callee)))
                            else None
                        )
                        if al_truthy(xa_air_opt_h_inline_args_match_p(cargs, cparams, cur_vt))
                        else None
                    )
                    if (al_wrap((added + est_max)) <= caller_budget)
                    else None
                )
                if al_truthy(xa_air_cap_allowed_p(callee_caps, caller_caps))
                else None
            )
            if (can_inline is None):
                return xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, cons(ins, acc), (chg if al_truthy(chg) else sub_chg))
            elif al_num_eq(cnb, 1):
                cinsts = xa_air_blk_insts(cblk0)
                cni = al_len(cinsts)
                ret_args = xa_air_term_args(xa_air_blk_term(cblk0))
                csrc = xa_air_inst_src(ins)
                isrc = xa_dws_inl_ctx(csrc, xa_air_fn_name(callee), [cur_bid, i, cnt])
                bp = xa_air_opt_h_inline_bind_params(cparams, cargs, csrc, used_names, cur_vt, cnt, {}, acc, 0)
                cl = xa_air_opt_h_inline_clone_insts(cinsts, 0, cni, isrc, nth(0, bp), nth(1, bp), nth(2, bp), nth(3, bp), nth(4, bp))
                srets = xa_air_opt_h_inline_subst_ops(ret_args, nth(3, cl), None)
                br = xa_air_opt_h_inline_bind_rets(dsts, srets, csrc, ret_subst, nth(4, cl), 0)
                net_added = al_wrap((al_wrap((cni + al_wrap((nth(5, bp) + nth(2, br))))) - 1))
                return xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, nth(0, cl), nth(1, cl), nth(2, cl), used_bnames, b_cnt, next_bid, nth(0, br), al_wrap((added + net_added)), blks_m, extra_blks_m, nth(1, br), True)
            else:
                csrc = xa_air_inst_src(ins)
                bp = xa_air_opt_h_inline_bind_params(cparams, cargs, csrc, used_names, cur_vt, cnt, {}, acc, 0)
                u1 = nth(0, bp)
                vt1 = nth(1, bp)
                cnt1 = nth(2, bp)
                inl_sub1 = nth(3, bp)
                pre_acc = nth(4, bp)
                bp_emit = nth(5, bp)
                abn = xa_air_opt_h_inline_alloc_bnames(cblocks, 0, cnb, used_bnames, b_cnt, {})
                ub1 = nth(0, abn)
                bc1 = nth(1, abn)
                bname_map = nth(2, abn)
                post_fr = xa_air_opt_fresh_var((cur_bname + "_post"), bc1, ub1)
                post_bn = head(post_fr)
                bc2 = tail(post_fr)
                ub2 = map_put(ub1, post_bn, True)
                cb0_bn = bname_map.get(xa_air_blk_name(cblk0))
                pre_term = xa_air_mk_term("jump", [[sym("blk-ref"), cb0_bn, None]], csrc, None)
                pre_blk = xa_air_mk_blk(
                    cur_bid,
                    cur_bname,
                    cur_bparams,
                    xa_air_list_to_vec(reverse(pre_acc)),
                    pre_term,
                    cur_battrs
                )
                blks_m1 = (map_put(blks_m, cur_bid, pre_blk) if (cur_bid < orig_nb) else blks_m)
                ex1 = (map_put(extra_blks_m, cur_bid, pre_blk) if (cur_bid >= orig_nb) else extra_blks_m)
                crpo = head(xa_air_opt_blks_rpo(cblocks, xa_air_fn_blkidx(callee)))
                clb = xa_air_opt_h_inline_clone_blks_rpo_tc(crpo, cblocks, bname_map, post_bn, xa_dws_inl_ctx(csrc, xa_air_fn_name(callee), [cur_bid, i, cnt]), xa_air_fn_rets(callee), (
                    al_bool((not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact") is None))) and
                    al_bool(al_num_eq(xa_list_len(dsts), xa_list_len(xa_air_fn_rets(callee))))
                ), u1, vt1, cnt1, inl_sub1, next_bid, ex1)
                u2 = nth(0, clb)
                vt2 = nth(1, clb)
                cnt2 = nth(2, clb)
                next_bid1 = nth(4, clb)
                ex2 = nth(5, clb)
                post_bid = next_bid1
                next_bid2 = al_wrap((post_bid + 1))
                post_params = xa_air_opt_h_inline_post_params(dsts, xa_air_opt_h_inline_post_slot_facts(dsts, xa_air_fn_name(callee), fn_fix_m, xa_air_inst_facts(ins)), None)
                net_added = (
                    lambda raw:
                        ((raw >> 2) if (al_truthy(tiny_leaf) or al_truthy(const_bonus)) else raw)
                )(al_wrap((tot_cni + al_wrap((bp_emit + cnb)))))
                return xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, post_bid, post_bn, post_params, None, orig_nb, u2, vt2, cnt2, ub2, bc2, next_bid2, ret_subst, al_wrap((added + net_added)), blks_m1, ex2, None, True)

# Walks caller blocks in RPO order to inline calls, rewrite terminators with ret-subst, and collect split blocks.
def xa_air_opt_h_inline_rpo_loop(rpo, blocks, orig_nb, caller_name, caller_caps, cand_map, fn_fix_m, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m):
    if (rpo is None):
        return [ret_subst, blks_m, extra_blks_m, next_bid]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_opt_h_inline_insts(insts, 0, al_len(insts), caller_name, caller_caps, cand_map, fn_fix_m, b, xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, None, None)
        ninsts = nth(0, ir)
        fin_bid = nth(1, ir)
        fin_bn = nth(2, ir)
        fin_bp = nth(3, ir)
        fin_ba = nth(4, ir)
        u1 = nth(5, ir)
        vt1 = nth(6, ir)
        cnt1 = nth(7, ir)
        ub1 = nth(8, ir)
        bc1 = nth(9, ir)
        nbid1 = nth(10, ir)
        rsub1 = nth(11, ir)
        add1 = nth(12, ir)
        blks_m1 = nth(13, ir)
        ex1 = nth(14, ir)
        ichg = nth(15, ir)
        term0 = xa_air_blk_term(blk)
        nterm = xa_air_opt_subst_term(term0, rsub1)
        bchg = (ichg if al_truthy(ichg) else al_bool((not al_eq(nterm, term0))))
        fin_blk = (
            xa_air_mk_blk(fin_bid, fin_bn, fin_bp, ninsts, nterm, fin_ba)
            if (al_truthy(bchg) or (fin_bid >= orig_nb))
            else None
        )
        nblks_m = (
            map_put(blks_m1, fin_bid, fin_blk)
            if ((fin_bid < orig_nb) and (not (fin_blk is None)))
            else blks_m1
        )
        nex = (map_put(ex1, fin_bid, fin_blk) if (fin_bid >= orig_nb) else ex1)
        return xa_air_opt_h_inline_rpo_loop(tail(rpo), blocks, orig_nb, caller_name, caller_caps, cand_map, fn_fix_m, u1, vt1, cnt1, ub1, bc1, nbid1, rsub1, add1, nblks_m, nex)

# Converts a block vector into a reversed list for O(N) appending of newly cloned inline blocks.
def xa_air_opt_vec_to_rev_list(v, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_vec_to_rev_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Appends newly cloned callee and continuation blocks in ID order onto the caller's block vector.
def xa_air_opt_h_inline_append_extra(b, end_b, extra_blks_m, acc):
    if (b >= end_b):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_h_inline_append_extra(al_wrap((b + 1)), end_b, extra_blks_m, cons(extra_blks_m.get(b), acc))

# Runs bounded leaf and small-DAG AIR-H inlining on one caller function and rebuilds metadata if modified.
def xa_air_opt_h_inline_fn(fn, cand_map, fn_fix_m):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb <= 0) or
        al_truthy(xa_air_opt_h_inline_pinned_p(fn)) or
        (not al_truthy(xa_air_opt_h_inline_has_site_p(blocks, 0, nb, cand_map, xa_air_fn_name(fn))))):
        return fn
    else:
        valtbl = (lambda v: (v if mapp(v) else {}))(xa_air_fn_valtbl(fn))
        used_names = valtbl
        used_bnames = xa_air_opt_h_inline_seed_bnames(blocks, 0, nb, {})
        caller_caps = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(fn))
        rpo = ([0] if al_num_eq(nb, 1) else head(xa_air_opt_blks_rpo(blocks, xa_air_fn_blkidx(fn))))
        rr = xa_air_opt_h_inline_rpo_loop(rpo, blocks, nb, xa_air_fn_name(fn), caller_caps, cand_map, fn_fix_m, used_names, valtbl, 0, used_bnames, 0, nb, {}, 0, {}, {})
        ret_subst = nth(0, rr)
        blks_m = nth(1, rr)
        extra_blks_m = nth(2, rr)
        end_bid = nth(3, rr)
        if (al_num_eq(al_len(blks_m), 0) and
            al_num_eq(al_len(extra_blks_m), 0) and
            al_num_eq(al_len(ret_subst), 0)):
            return fn
        else:
            blks0 = (
                blocks
                if al_num_eq(al_len(blks_m), 0)
                else xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None)
            )
            blks1 = (
                blks0
                if al_num_eq(al_len(extra_blks_m), 0)
                else xa_air_opt_h_inline_append_extra(nb, end_bid, extra_blks_m, xa_air_opt_vec_to_rev_list(blks0, 0, al_len(blks0), None))
            )
            blks2 = (
                blks1
                if al_num_eq(al_len(ret_subst), 0)
                else xa_air_opt_apply_subst_blks(blks1, 0, al_len(blks1), ret_subst, None)
            )
            return xa_air_opt_rebuild_fn(
                (fn if al_num_eq(al_len(ret_subst), 0) else xa_dws_h_subst_locals(fn, ret_subst)),
                blks2
            )

# Applies AIR-H inlining to every function in a module's function list, preserving list identity when unchanged.
def xa_air_opt_h_inline_fns_loop(fns, orig, cand_map, fn_fix_m, acc, chg):
    if (fns is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(fns)
        nfn = xa_air_opt_h_inline_fn(fn, cand_map, fn_fix_m)
        return xa_air_opt_h_inline_fns_loop(tail(fns), orig, cand_map, fn_fix_m, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# Linear scan over one block's instructions for a direct `call` or `call.u` opcode.
def xa_air_opt_h_fn_insts_have_call_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (al_equal(op, "call") or al_equal(op, "call.u"))
    )(str(xa_air_inst_op(al_vec_ref(insts, i))))):
        return True
    else:
        return xa_air_opt_h_fn_insts_have_call_p(insts, al_wrap((i + 1)), n)

# True when one block's instruction stream or terminator contains a `call`/`call.u`/`tailcall`/`tailcall.u` site.
def xa_air_opt_h_fn_blk_has_call_site_p(blk):
    term = xa_air_blk_term(blk)
    if ((not (term is None)) and
        al_truthy((
            lambda top:
                (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
        )(str(xa_air_term_op(term))))):
        return True
    else:
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_h_fn_insts_have_call_p(insts, 0, al_len(insts))

# Tail-recursive block loop backing `xa-air-opt-h-fn-leaf-only-p`.
def xa_air_opt_h_fn_leaf_only_blks(blocks, b, nb):
    if (b >= nb):
        return True
    elif al_truthy(xa_air_opt_h_fn_blk_has_call_site_p(al_vec_ref(blocks, b))):
        return None
    else:
        return xa_air_opt_h_fn_leaf_only_blks(blocks, al_wrap((b + 1)), nb)

# True when a callee is a leaf: no `call`/`call.u` insts and no `tailcall`/`tailcall.u` terminators.
# Required by `xa-air-opt-h-tc-devirt-ok-p`: rewriting a caller's `(tailcall callee ...)` into
# `(call callee ...) + (ret result)` is only sound when callee cannot reach back into the caller
# (preserving mutual tail recursion such as `even-p` <-> `odd-p` after the W6A fast-path / cold
# -slow-path extension relaxed `xa-air-opt-h-inline-term-ok-p` to accept non-self tailcalls).
def xa_air_opt_h_fn_leaf_only_p(fn):
    return xa_air_opt_h_fn_leaf_only_blks(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)))

# True when `callee` is a pure/ffi, non-forbidden acyclic LEAF callee (1..4 returns) whose tailcall may be
# devirtualized into `call` + `ret` so the inliner can splice it. Callsite still requires `(null attrs)` for guards.
def xa_air_opt_h_tc_devirt_ok_p(callee, caller_caps):
    return (
        (
            (
                (
                    xa_air_opt_h_fn_leaf_only_p(callee)
                    if al_truthy((lambda nr: (al_bool((nr >= 1)) and al_bool((nr <= 4))))(xa_list_len(xa_air_fn_rets(callee))))
                    else None
                )
                if al_truthy((
                    lambda cc:
                        (xa_air_cap_allowed_p(cc, caller_caps) if (al_num_eq(cc, 0) or al_num_eq(cc, 512)) else None)
                )((lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(callee))))
                else None
            )
            if (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(callee)))
            else None
        )
        if (not (callee is None))
        else None
    )

# Allocates fresh `tcd_N` destinations and `(var tcd_N)` operands matching `rets` for tailcall devirtualization.
# local
def xa_air_opt_h_tc_devirt_dsts(rets, used_names, cnt, dsts_acc, vars_acc):
    if (rets is None):
        return [reverse(dsts_acc), reverse(vars_acc), used_names, cnt]
    else:
        fr = xa_air_opt_fresh_var("tcd_", cnt, used_names)
        nm = head(fr)
        return xa_air_opt_h_tc_devirt_dsts(tail(rets), map_put(used_names, nm, True), tail(fr), cons([nm, head(rets), None], dsts_acc), cons([sym("var"), nm], vars_acc))

# Rewrites one eligible `(tailcall (sym <leaf>) args...)` (1..4 exact-matching returns) into a trailing `call`
# (carrying `(attr mv-exact t)` for 2..4 returns) plus `(ret tcd_0 ...)`. Returns `(blk used-names cnt)`.
def xa_air_opt_h_tc_devirt_blk(blk, caller_name, caller_caps, caller_rets, cand_map, used_names, cnt):
    term = xa_air_blk_term(blk)
    if (term is None):
        return [blk, used_names, cnt]
    else:
        opstr = str(xa_air_term_op(term))
        is_tc = (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u"))
        targs = (xa_air_term_args(term) if al_truthy(is_tc) else None)
        first = (head(targs) if pairp(targs) else None)
        cnm = (
            str(xa_air_v_op_arg1(first))
            if (al_truthy(is_tc) and (not (first is None)) and al_eq(xa_air_v_op_tag(first), sym("imm-sym")))
            else None
        )
        callee = (None if ((cnm is None) or al_equal(cnm, caller_name)) else cand_map.get(cnm))
        nr = xa_list_len(caller_rets)
        ok = (
            (
                (
                    (al_bool((nr >= 1)) and (al_bool((nr <= 4)) and al_equal(caller_rets, xa_air_fn_rets(callee))))
                    if al_truthy(xa_air_opt_h_tc_devirt_ok_p(callee, caller_caps))
                    else None
                )
                if (xa_air_term_attrs(term) is None)
                else None
            )
            if (not (callee is None))
            else None
        )
        if (not al_truthy(ok)):
            return [blk, used_names, cnt]
        else:
            tsrc = xa_air_term_src(term)
            dr = xa_air_opt_h_tc_devirt_dsts(caller_rets, used_names, cnt, None, None)
            cattrs = ([["mv-exact", True]] if (nr >= 2) else None)
            call_ins = xa_air_mk_inst(nth(0, dr), "call", targs, None, tsrc, cattrs)
            old_insts = xa_air_blk_insts(blk)
            new_insts = xa_air_list_to_vec(reverse(cons(call_ins, xa_air_opt_vec_to_rev_list(old_insts, 0, al_len(old_insts), None))))
            new_term = xa_air_mk_term("ret", nth(1, dr), tsrc, None)
            new_blk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                new_insts,
                new_term,
                xa_air_blk_attrs(blk)
            )
            return [new_blk, nth(2, dr), nth(3, dr)]

# Walk every block of `fn` running `xa-air-opt-h-tc-devirt-blk`; if any changed, rebuild the function.
def xa_air_opt_h_tc_devirt_fn_loop(blocks, i, n, caller_name, caller_caps, caller_rets, cand_map, used_names, cnt, acc, chg):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), chg]
    else:
        blk = al_vec_ref(blocks, i)
        dr = xa_air_opt_h_tc_devirt_blk(blk, caller_name, caller_caps, caller_rets, cand_map, used_names, cnt)
        nb = nth(0, dr)
        return xa_air_opt_h_tc_devirt_fn_loop(blocks, al_wrap((i + 1)), n, caller_name, caller_caps, caller_rets, cand_map, nth(1, dr), nth(2, dr), cons(nb, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nb, blk)))))

# Apply the tailcall-to-call+ret devirtualization across one caller's blocks and rebuild metadata if changed.
def xa_air_opt_h_tc_devirt_fn(fn, cand_map):
    if (al_truthy(xa_air_opt_h_inline_pinned_p(fn)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "var-results"))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        cc = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(fn))
        used = (lambda v: (v if mapp(v) else {}))(xa_air_fn_valtbl(fn))
        dr = xa_air_opt_h_tc_devirt_fn_loop(blocks, 0, nb, xa_air_fn_name(fn), cc, xa_air_fn_rets(fn), cand_map, used, 0, None, None)
        if (nth(1, dr) is None):
            return fn
        else:
            return xa_air_opt_rebuild_fn(fn, nth(0, dr))

# Devirt every function in the module list before the main inliner runs, preserving list identity when unchanged.
def xa_air_opt_h_tc_devirt_fns_loop(fns, orig, cand_map, acc, chg):
    if (fns is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(fns)
        nfn = xa_air_opt_h_tc_devirt_fn(fn, cand_map)
        return xa_air_opt_h_tc_devirt_fns_loop(tail(fns), orig, cand_map, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# At -O2 (`loop-opt`), fold + simplify single-pred block params/merges on changed functions.
# local
def xa_air_opt_h_inline_fold_one(fn):
    f1 = xa_air_opt_h_fn_with_literals(fn, None)
    bs = xa_air_fn_blocks(f1)
    nb = al_len(bs)
    if ((nb <= 1) or al_truthy(xa_air_opt_has_handler_p(bs, 0, nb))):
        return f1
    else:
        sc = xa_air_opt_l_simp_cfg_core(bs, bs, xa_air_fn_blkidx(f1), xa_air_fn_valtbl(f1), None, None, True)
        if (nth(2, sc) is None):
            return f1
        else:
            return xa_air_opt_h_fn_with_literals(xa_air_opt_rebuild_fn_bi(f1, nth(0, sc), nth(1, sc)), None)

# local
def xa_air_opt_h_inline_fold_o2(old, new, acc, chg):
    if ((old is None) or (new is None)):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return None
    else:
        f0 = head(old)
        f1 = head(new)
        nf = (
            xa_air_opt_h_inline_fold_one(f1)
            if ((not al_eq(f0, f1)) and al_truthy(xa_air_ipa_loop_opt_p(f1)))
            else f1
        )
        return xa_air_opt_h_inline_fold_o2(tail(old), tail(new), cons(nf, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nf, f1)))))

# Bounded multi-pass AIR-H local inlining loop (2 passes at -O1, up to 4 with inter-pass fold at -O2).
# local
def xa_air_opt_h_inline_pass_loop(funcs, data_kinds, rets_map, cand_map, rem):
    if ((rem <= 0) or al_num_eq(al_len(cand_map), 0)):
        return funcs
    else:
        devirt_fns = xa_air_opt_par_tc_devirt_fns(funcs, funcs, cand_map)
        cand_map2 = (
            cand_map
            if al_eq(devirt_fns, funcs)
            else xa_air_opt_h_inline_update_cands(funcs, devirt_fns, data_kinds, rets_map, cand_map)
        )
        fix_m = (
            xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(devirt_fns, None))
            if al_truthy(xa_air_opt_h_mv_cands_p(map_keys(cand_map2), cand_map2))
            else {}
        )
        pass1 = xa_air_opt_h_inline_fns_loop(devirt_fns, devirt_fns, cand_map2, fix_m, None, None)
        if (al_eq(pass1, devirt_fns) or (rem <= 1)):
            return pass1
        else:
            p1f0 = xa_air_opt_h_inline_fold_o2(devirt_fns, pass1, None, None)
            pass1b = (pass1 if (p1f0 is None) else p1f0)
            cand_next = xa_air_opt_h_inline_update_cands(devirt_fns, pass1b, data_kinds, rets_map, cand_map2)
            return xa_air_opt_h_inline_pass_loop(pass1b, data_kinds, rets_map, cand_next, al_wrap((rem - 1)))

def xa_air_opt_h_inline_local_fns(funcs, data_kinds):
    rets_map = xa_air_opt_h_inline_build_rets_map(funcs, {})
    cand_map = xa_air_opt_h_inline_build_cands_loop(funcs, data_kinds, rets_map, {})
    return xa_air_opt_h_inline_pass_loop(funcs, data_kinds, rets_map, cand_map, (4 if al_truthy(xa_air_opt_par_any_loop_opt_p(funcs)) else 2))

# Resolve a statically made closure through the caller's SSA table, without following phi or mutable loads.
def xa_air_opt_h_known_clo_origin(opnd, caller):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ve = xa_air_fn_valtbl(caller).get(xa_air_v_op_arg1(opnd))
        if ((ve is None) or (not al_equal(nth(5, ve), "h.clo.new"))):
            return None
        else:
            return al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(caller), nth(3, ve))), nth(4, ve))

# Recognize the fixed-arity, capture-free, scalar closure ABI that is interchangeable with a direct call.
def xa_air_opt_h_known_clo_call(args, caller, targets):
    origin = xa_air_opt_h_known_clo_origin(head(args), caller)
    ca = (None if (origin is None) else xa_air_inst_args(origin))
    if ((ca is None) or pairp(tail(ca))):
        return None
    else:
        callee = targets.get(xa_air_v_callee_name(ca))
        if ((not (callee is None)) and
            al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(callee), xa_air_fn_valtbl(caller)))):
            return cons(head(ca), tail(args))
        else:
            return None

# Keep only semantic-free dynamic call attributes; never bypass an explicit noinline or effect override.
def xa_air_opt_h_known_clo_attrs_p(attrs):
    return (
        al_bool((attrs is None)) or
        (
            al_bool((tail(attrs) is None)) and
            (
                pairp(head(attrs)) and
                (al_equal(head(head(attrs)), "pure") or al_equal(head(attrs), ["cap", "dyn"]))
            )
        )
    )

# Scan only instructions which might call a closure, avoiding operand/destination loads on other ops.
def xa_air_opt_h_known_clo_inst(ins, caller, targets):
    op = xa_air_inst_op(ins)
    if (al_equal(op, "call.clo") or
        (al_equal(op, "call.rt") and
            al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_b_funcall"))):
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        cargs = (args if al_equal(op, "call.clo") else tail(args))
        if (pairp(cargs) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(xa_air_v_dst_type(head(dsts)), "val") and
            al_truthy(xa_air_opt_h_known_clo_attrs_p(xa_air_inst_attrs(ins)))):
            direct = xa_air_opt_h_known_clo_call(cargs, caller, targets)
            if (direct is None):
                return ins
            else:
                return xa_air_mk_inst(dsts, "call", direct, xa_air_inst_facts(ins), xa_air_inst_src(ins), None)
        else:
            return ins
    else:
        return ins

# A scalar closure target already clears the MV marker. Keep actual type guards and their error order.
def xa_air_opt_h_known_clo_term(term, caller, targets):
    if ((not (term is None)) and al_equal(xa_air_term_op(term), "tailcall.clo")):
        attrs = xa_air_term_attrs(term)
        guard = xa_air_v_get_attr(attrs, "ret-guard")
        rest = (tail(attrs) if (pairp(head(attrs)) and al_equal(head(head(attrs)), "ret-guard")) else attrs)
        direct = (
            xa_air_opt_h_known_clo_call(xa_air_term_args(term), caller, targets)
            if al_truthy(xa_air_opt_h_known_clo_attrs_p(rest))
            else None
        )
        if (direct is None):
            return term
        else:
            return xa_air_mk_term(
                "tailcall",
                direct,
                xa_air_term_src(term),
                (None if ((guard is None) or al_equal(tail(guard), "any")) else [["ret-guard", tail(guard)]])
            )
    else:
        return term

# Rewrite known closure dispatches in one block; preserve the original vector on no change.
def xa_air_opt_h_known_clo_insts(insts, i, n, caller, targets, acc, changed):
    if (i >= n):
        if al_truthy(changed):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return insts
    else:
        ins = al_vec_ref(insts, i)
        next = xa_air_opt_h_known_clo_inst(ins, caller, targets)
        return xa_air_opt_h_known_clo_insts(insts, al_wrap((i + 1)), n, caller, targets, cons(next, acc), (changed if al_truthy(changed) else al_bool((not al_eq(ins, next)))))

# Find a local scalar tail target whose ABI already clears the multiple-value marker.
def xa_air_opt_h_scalar_tail_target(term, targets):
    op = xa_air_term_op(term)
    if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
        return targets.get(xa_air_v_callee_name(xa_air_term_args(term)))
    else:
        return None

# Drop only the truncation-only guard on a fixed scalar target; preserve all real type guards.
def xa_air_opt_h_scalar_tail_term(term, targets):
    if ((not (term is None)) and
        al_equal(xa_air_term_attrs(term), [["ret-guard", "any"]]) and
        al_truthy(xa_air_opt_h_scalar_tail_target(term, targets))):
        return xa_air_mk_term(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_src(term), None)
    else:
        return term

# Collect only changed blocks so a function with no specialized calls needs no metadata rebuild.
def xa_air_opt_h_known_clo_blks(blocks, b, nb, caller, targets, changes):
    if (b >= nb):
        return changes
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        i1 = xa_air_opt_h_known_clo_insts(insts, 0, al_len(insts), caller, targets, None, None)
        t1 = xa_air_opt_h_scalar_tail_term(xa_air_opt_h_known_clo_term(term, caller, targets), targets)
        return xa_air_opt_h_known_clo_blks(blocks, al_wrap((b + 1)), nb, caller, targets, (
            changes
            if (al_eq(insts, i1) and al_eq(term, t1))
            else map_put(changes, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), i1, t1, xa_air_blk_attrs(blk)))
        ))

# Drop an unused known static closure. M4b materializes it as an address, not a heap allocation.
def xa_air_opt_h_known_clo_dead_p(ins, uses, targets):
    return (
        (
            (
                xa_air_opt_all_dsts_unused_p(xa_air_inst_dsts(ins), uses)
                if (xa_air_v_callee_name(xa_air_inst_args(ins)) in targets)
                else None
            )
            if (tail(xa_air_inst_args(ins)) is None)
            else None
        )
        if al_equal(xa_air_inst_op(ins), "h.clo.new")
        else None
    )

# Keep every live closure and all potentially allocating captured closures in the rebuilt block.
def xa_air_opt_h_known_clo_live_insts(insts, i, n, uses, targets, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_h_known_clo_live_insts(insts, al_wrap((i + 1)), n, uses, targets, (acc if al_truthy(xa_air_opt_h_known_clo_dead_p(ins, uses, targets)) else cons(ins, acc)))

# Remove now-unused static closure materializations only after counting uses across the whole rewritten CFG.
def xa_air_opt_h_known_clo_live_blks(blocks, b, nb, uses, targets, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        next = xa_air_opt_h_known_clo_live_insts(insts, 0, al_len(insts), uses, targets, None)
        return xa_air_opt_h_known_clo_live_blks(blocks, al_wrap((b + 1)), nb, uses, targets, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                next,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Keep the original function when dispatch cannot be made direct.
def xa_air_opt_h_known_clo_fn(fn, targets):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    changes = xa_air_opt_h_known_clo_blks(blocks, 0, nb, fn, targets, {})
    if al_num_eq(al_len(changes), 0):
        return fn
    else:
        rewritten = xa_air_opt_h_merge_blks(blocks, 0, nb, changes, None)
        uses = xa_air_opt_count_uses_blks(rewritten, 0, nb, {})
        return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_known_clo_live_blks(rewritten, 0, nb, uses, targets, None))

# Index closure targets as well as non-variadic scalar direct callees in the current namespace.
def xa_air_opt_h_known_clo_targets(funcs, targets):
    if (funcs is None):
        return targets
    else:
        fn = head(funcs)
        rets = xa_air_fn_rets(fn)
        return xa_air_opt_h_known_clo_targets(tail(funcs), (
            map_put(targets, xa_air_fn_name(fn), fn)
            if (al_equal(rets, ["val"]) and
                al_equal(xa_air_fn_caps(fn), 0) and
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))))
            else targets
        ))

# Apply static dispatch before inlining so newly direct calls can also be spliced.
def xa_air_opt_h_known_clo_fns(funcs, targets, acc):
    if (funcs is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_known_clo_fns(tail(funcs), targets, cons(xa_air_opt_h_known_clo_fn(head(funcs), targets), acc))

# Specialize static closures among local AIR-H definitions.
def xa_air_opt_h_known_clo_local(funcs):
    targets = xa_air_opt_h_known_clo_targets(funcs, {})
    if al_num_eq(al_len(targets), 0):
        return funcs
    else:
        return xa_air_opt_par_known_clo_fns(funcs, targets)

# Collects 2..4-return multi-value inline candidates for the post-IPA-ret-SROA inlining round.
# local
def xa_air_opt_h_inline_mv_cands(fns, data_kinds, rets_map, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nr = xa_list_len(xa_air_fn_rets(fn))
        blks = xa_air_fn_blocks(fn)
        ok = (
            (
                (
                    xa_air_opt_h_inline_tc_rets_match_p(blks, 0, al_len(blks), xa_air_fn_rets(fn), rets_map)
                    if al_truthy(xa_air_opt_h_inline_callee_ok_p(fn, data_kinds))
                    else None
                )
                if (nr <= 4)
                else None
            )
            if (nr >= 2)
            else None
        )
        return xa_air_opt_h_inline_mv_cands(tail(fns), data_kinds, rets_map, (map_put(acc, xa_air_fn_name(fn), fn) if al_truthy(ok) else acc))

# Post-IPA-ret-SROA `-O2` pass: inlines newly created/eligible 2..4-return multi-value helpers before ABI promotion,
# under `keep-frames` (a ret-SROA clone calling its recursive owner must keep that frame in runtime backtraces).
# local
def xa_air_opt_h_inline_mv_post_fns(funcs, data_kinds):
    if (not al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))):
        return funcs
    else:
        dk = map_put(data_kinds, sym("keep-frames"), True)
        rets_map = xa_air_opt_h_inline_build_rets_map(funcs, {})
        cand_map = xa_air_opt_h_inline_mv_cands(funcs, dk, rets_map, {})
        if al_num_eq(al_len(cand_map), 0):
            return funcs
        else:
            return xa_air_opt_h_inline_pass_loop(funcs, dk, rets_map, cand_map, 2)

# Specialize known scalar calls, local closures, IPA HOFs, inlining, IPA return-value SROA, post-SROA MV inlining,
# and W13-B ABI promotion (x86-64 `-O2` M4b path; may clone non-tail direct calls).
def xa_air_opt_h_inline_m4b_fns(funcs, data_kinds):
    return xa_air_ipa_plist_mod(
        xa_air_opt_h_mv_stamp_fns_dk(
            xa_air_w13b_promote_mod(
                xa_air_opt_h_inline_mv_post_fns(xa_air_ipa_ret_sroa(
                    xa_air_opt_h_inline_leaf_loops_fns(
                        xa_air_ipa_spec_fixnum(
                            xa_air_opt_h_inline_local_fns(xa_air_ipa_spec_hof(
                                xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(funcs), data_kinds),
                                data_kinds
                            ), data_kinds)
                        ),
                        data_kinds
                    ),
                    data_kinds
                ), data_kinds),
                data_kinds
            ),
            data_kinds
        ),
        data_kinds
    )

# True when any function in `fns` carries the `wasm-compact` attribute.
# local
def xa_air_opt_h_any_compact_p(fns):
    if (fns is None):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "wasm-compact")):
        return True
    else:
        return xa_air_opt_h_any_compact_p(tail(fns))

# Public AIR-H module inline entry (`keep-frames` preserves non-tail backtrace frames; `--wasm-compact` skips bloat).
def xa_air_opt_h_inline_mod(hmod):
    if (not (pairp(hmod) and al_eq(head(hmod), sym("air-mod")))):
        return hmod
    else:
        funcs = xa_air_mod_funcs(hmod)
        compact_p = xa_air_opt_h_any_compact_p(funcs)
        data_kinds = map_put(xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(hmod), {}), sym("keep-frames"), True)
        nfuns = (
            xa_air_opt_h_mv_stamp_fns_dk(xa_air_sroa_clo_fns(funcs, data_kinds), data_kinds)
            if al_truthy(compact_p)
            else xa_air_ipa_plist_mod(
                xa_air_opt_h_mv_stamp_fns_dk(
                    xa_air_w13b_promote_mod(
                        xa_air_opt_h_inline_mv_post_fns(xa_air_ipa_ret_sroa(
                            xa_air_opt_h_inline_leaf_loops_fns(
                                xa_air_ipa_spec_fixnum(xa_air_opt_h_inline_local_fns(xa_air_ipa_spec_hof(xa_air_sroa_clo_fns(funcs, data_kinds), data_kinds), data_kinds)),
                                data_kinds
                            ),
                            data_kinds
                        ), data_kinds),
                        data_kinds
                    ),
                    data_kinds
                ),
                data_kinds
            )
        )
        if al_eq(nfuns, funcs):
            return hmod
        else:
            return xa_air_mk_mod(xa_air_mod_name(hmod), xa_air_mod_data(hmod), nfuns, xa_air_mod_attrs(hmod))

# Public AIR-H Entry Points
# Maps each non-entry empty passthrough block's name to its jump target, the index that drives
# passthrough-only threading of empty join wrappers (such as `els_1 -> jump ifj_3`).
def xa_air_opt_h_build_pt_map(blocks, b, nb, pt_m):
    if (b >= nb):
        return pt_m
    else:
        blk = al_vec_ref(blocks, b)
        pt = (None if al_num_eq(b, 0) else xa_air_opt_l_passthru_target(blk))
        return xa_air_opt_h_build_pt_map(blocks, al_wrap((b + 1)), nb, (pt_m if (pt is None) else map_put(pt_m, xa_air_blk_name(blk), pt)))

# Eliminates trivial empty passthrough blocks in AIR-H before fact narrowing and GVN, so empty join
# wrappers do not destroy branch facts or GVN availability across short-circuit `(and ...)` / `(or ...)` paths.
def xa_air_opt_h_passthru_core(blocks):
    nb = al_len(blocks)
    pt_m = xa_air_opt_h_build_pt_map(blocks, 0, nb, {})
    if al_num_eq(al_len(pt_m), 0):
        return cons(blocks, None)
    else:
        return xa_air_opt_l_thread_blks_opt(blocks, 0, nb, pt_m, {}, True, None, None)

# Registers newly appended PRE edge-split blocks into `blkidx` without scanning unchanged blocks.
def xa_air_opt_h_pre_blkidx(blocks, i, nb, blkidx):
    if (i >= nb):
        return blkidx
    else:
        return xa_air_opt_h_pre_blkidx(blocks, al_wrap((i + 1)), nb, map_put(blkidx, xa_air_blk_name(al_vec_ref(blocks, i)), i))

# Runs the full AIR-H optimization pipeline on a single function (passthrough cleanup, fact narrowing,
# GVN + jump threading, read-only PRE on threaded joins, constant folding, pruning, DCE, and iterative
# refolding over any CFG whose joins lost predecessors until no further branch folds).
def xa_air_opt_h_fn_with_literals(fn, literals):
    blocks0 = xa_air_fn_blocks(fn)
    blkidx0 = xa_air_fn_blkidx(fn)
    valtbl0 = xa_air_fn_valtbl(fn)
    mv_m = xa_air_opt_h_mv_map_of(fn, literals)
    pt = xa_air_opt_h_passthru_core(blocks0)
    fr = xa_air_opt_h_facts_with_rpo_mv(head(pt), blkidx0, mv_m)
    rr0 = nth(2, fr)
    nbh = al_len(nth(0, fr))
    has_hnd = (None if (nbh <= 1) else xa_air_opt_has_handler_p(nth(0, fr), 0, nbh))
    gv = xa_air_opt_gvn_jt(nth(0, fr), blkidx0, rr0, True, valtbl0, has_hnd, True)
    pre = (
        xa_air_opt_h_pre_after_jt(nth(0, gv), blkidx0, valtbl0, has_hnd)
        if al_truthy(nth(2, gv))
        else cons(nth(0, gv), None)
    )
    pre_chg = tail(pre)
    pre_blks = head(pre)
    blkidx1 = (
        xa_air_opt_h_pre_blkidx(pre_blks, nbh, al_len(pre_blks), blkidx0)
        if (al_truthy(pre_chg) and (al_len(pre_blks) > nbh))
        else blkidx0
    )
    gv_rr = (None if al_truthy(pre_chg) else nth(3, gv))
    cr = xa_air_opt_h_cfold_with_rpo(pre_blks, blkidx1, (None if (gv_rr is None) else head(gv_rr)), literals)
    pr = xa_air_opt_prune_unreachable_with_rpo(
        head(cr),
        blkidx1,
        (None if (al_truthy(pre_chg) or al_truthy(tail(cr))) else gv_rr)
    )
    has_hcase = (
        (
            (
                xa_air_opt_rpo_has_hcase_p(nth(3, pr), nth(0, pr))
                if (not al_eq(nth(3, pr), (None if (gv_rr is None) else head(gv_rr))))
                else None
            )
            if (al_len(nth(0, pr)) > 1)
            else None
        )
        if (not al_truthy(has_hnd))
        else None
    )
    dr = xa_air_opt_dce_after_prune(pr, (has_hnd if al_truthy(has_hnd) else has_hcase))
    rf = (
        xa_air_opt_h_refold_loop(head(dr), nth(1, pr), al_wrap((al_len(head(dr)) + 2)), None, literals, mv_m)
        if (al_truthy(tail(pt)) or
            al_truthy(nth(2, gv)) or
            al_truthy(pre_chg) or
            al_truthy(tail(cr)) or
            al_truthy(nth(2, pr)))
        else None
    )
    if (pairp(rf) and al_truthy(nth(1, rf))):
        return xa_air_opt_rebuild_fn_bi(fn, nth(0, rf), nth(2, rf))
    elif (al_truthy(tail(pt)) or
        al_truthy(nth(1, fr)) or
        al_truthy(nth(1, gv)) or
        al_truthy(pre_chg) or
        al_truthy(tail(cr)) or
        al_truthy(nth(2, pr)) or
        al_truthy(tail(dr))):
        return xa_air_opt_rebuild_fn_bi(fn, head(dr), nth(1, pr))
    else:
        return fn

# Optimizes an isolated function (after `-O2` SROA) without information about the module's data declarations.
def xa_air_opt_h_fn(fn):
    return xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn(fn), None)

# Further AIR-H fact rounds over a CFG that the first round threaded, folded or pruned: a join that lost predecessors
# gives its parameters the facts of the remaining edge arguments, so type tests that only now became decidable fold,
# and cfold, pruning and DCE drop their dead tag-dispatch blocks (whose header or field loads on a now statically known
# kind the AIR verifier rejects). Returns (blocks . changed).
def xa_air_opt_h_refold(blocks, blkidx):
    r = xa_air_opt_h_refold_loop(blocks, blkidx, al_wrap((al_len(blocks) + 2)), None, None, None)
    return cons(nth(0, r), nth(1, r))

# One refold round (facts, cfold, pruning, DCE), repeated while its cfold turns a `br` into a `jump` (pruning only
# follows such a fold): a join that fold strips of a predecessor gets its new facts from the next round's fact pass.
# Each repeat removes a `br`, so the rounds stay below the block count `fuel` starts from and reach the fixed point.
# Returns (blocks changed blkidx), `chg` saying an earlier round changed them and `blkidx` indexing the result.
def xa_air_opt_h_refold_loop(blocks, blkidx, fuel: int, chg, literals, mv_m):
    fr = xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, mv_m)
    rr = nth(2, fr)
    if (nth(1, fr) is None):
        return [blocks, chg, blkidx]
    else:
        fb = nth(0, fr)
        cr = xa_air_opt_h_cfold_with_rpo(fb, blkidx, (None if (rr is None) else head(rr)), literals)
        pr = xa_air_opt_prune_unreachable_with_rpo(head(cr), blkidx, (None if al_truthy(tail(cr)) else rr))
        dr = xa_air_opt_dce_with_rpo(nth(0, pr), nth(1, pr), nth(3, pr))
        if ((fuel > 0) and
            (al_truthy(nth(2, pr)) or
                (al_truthy(tail(cr)) and al_truthy(xa_air_opt_h_term_folded_p(fb, head(cr), 0, al_len(fb)))))):
            return xa_air_opt_h_refold_loop(head(dr), nth(1, pr), al_wrap((fuel - 1)), True, literals, mv_m)
        else:
            return [head(dr), True, nth(1, pr)]

# Tests whether AIR-H constant folding turned a terminator of blocks `b`..`nb`-1 into a jump: cfold keeps every
# terminator it does not fold `eq` to the one it read, so an identity change marks a removed CFG edge.
def xa_air_opt_h_term_folded_p(old, new, b: int, nb: int):
    if (b >= nb):
        return None
    elif (not al_eq(xa_air_blk_term(al_vec_ref(old, b)), xa_air_blk_term(al_vec_ref(new, b)))):
        return True
    else:
        return xa_air_opt_h_term_folded_p(old, new, al_wrap((b + 1)), nb)

# Applies the per-function AIR-H optimization pipeline across a module's function list: the same SROA, box
# forwarding (with the H-to-L data kinds `dk`) and tag threading as native lowering (`xa-air-opt-h-fn-dk`).
def xa_air_opt_h_fns_loop(fns, literals, dk, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_h_fns_loop(tail(fns), literals, dk, cons(xa_air_opt_h_fn_dk_lit(head(fns), dk, literals), acc))

# Runs the AIR-H module optimization pipeline: optional inlining, per-function passes, a second inline+cfold
# round so freshly-folded constants (such as devirted tailcalls now returning a `h.const (data vec_N)` leaf
# through a 1-block pure ADT constructor) can further propagate, and an effect fixpoint.
def xa_air_opt_h_mod_opts(hmod, no_inline_p):
    if (not (pairp(hmod) and al_eq(head(hmod), sym("air-mod")))):
        return xa_air_err("xa-air-opt-h-mod: expected air-mod record")
    else:
        kinds = xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(hmod), {})
        literals = kinds.get(sym("literal-vecs"))
        dk = xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod), {})
        hmod1 = (hmod if al_truthy(no_inline_p) else xa_air_opt_h_inline_mod(hmod))
        lit1 = xa_air_opt_h_mv_attach_literals(literals, xa_air_mod_funcs(hmod1))
        fns1 = xa_air_opt_par_h_fns(xa_air_mod_funcs(hmod1), lit1, dk)
        hmod2 = (
            hmod1
            if al_truthy(no_inline_p)
            else xa_air_opt_h_inline_mod(xa_air_mk_mod(xa_air_mod_name(hmod1), xa_air_mod_data(hmod1), fns1, xa_air_mod_attrs(hmod1)))
        )
        lit2 = (
            lit1
            if al_truthy(no_inline_p)
            else xa_air_opt_h_mv_attach_literals(literals, xa_air_mod_funcs(hmod2))
        )
        fns2 = (fns1 if al_truthy(no_inline_p) else xa_air_opt_par_h_fns(xa_air_mod_funcs(hmod2), lit2, dk))
        priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod2), "privileged")
        fns = xa_air_l_fix_effects_opts(fns2, priv_p)
        return xa_air_ok(xa_air_mk_mod(xa_air_mod_name(hmod2), xa_air_mod_data(hmod2), fns, xa_air_mod_attrs(hmod2)))

# Public AIR-H module optimizer entry point with bounded inlining enabled.
def xa_air_opt_h_mod(hmod):
    return xa_air_opt_h_mod_opts(hmod, None)

