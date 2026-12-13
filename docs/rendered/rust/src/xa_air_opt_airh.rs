// [Alien pure view (rust) | 188 fns, 0 structs | 0 effectful]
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

/// Retrieves known facts for an AIR-H operand from the fact-map or directly from immediate tags.
pub fn xa_air_opt_h_op_facts(opnd: Val, fm: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("var")) {
            xa_air_opt_fmap_get(fm, nth(1, opnd))
        } else if al_eq(tag, sym("imm-nil")) {
            vec![vec!["tag", 7]]
        } else if (al_eq(tag, sym("imm-t")) || al_eq(tag, sym("imm-sym"))) {
            vec![vec!["kind", "symbol"]]
        } else {
            None
        }
    }
}

/// Seeds a block's entry fact-map with facts already annotated on its SSA block parameters.
pub fn xa_air_opt_h_seed_params(params: Val, fm: Val) -> Val {
    if params.is_none() {
        fm
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let pf = xa_air_v_param_facts(p);
        xa_air_opt_h_seed_params(tail(params), xa_air_opt_fmap_add_list(fm, nm, pf))
    }
}

/// Filter unreachable predecessors only when the rank map is supplied. The CFG already deduplicates edges.
// local
fn xa_air_opt_h_filter_rpreds(preds: Val, rpo_num: Val, acc: Val) -> Val {
    if preds.is_none() {
        reverse(acc)
    } else {
        let p = head(preds);
        xa_air_opt_h_filter_rpreds(tail(preds), rpo_num, (if al_truthy(&(xa_air_opt_rn_has(rpo_num, p))) { cons(p, acc) } else { acc }))
    }
}

/// The common fully reachable CFG can share its predecessor list directly.
// local
fn xa_air_opt_h_rpreds(preds: Val, rpo_num: Val) -> Val {
    if (rpo_num.is_none() || preds.is_none()) {
        preds
    } else if tail(preds).is_none() {
        if al_truthy(&(xa_air_opt_rn_has(rpo_num, head(preds)))) {
            preds
        } else {
            None
        }
    } else {
        xa_air_opt_h_filter_rpreds(preds, rpo_num, None)
    }
}

/// Checks whether every reachable predecessor has finished single-pass RPO fact propagation.
pub fn xa_air_opt_h_all_done_p(preds: Val, done_m: Val) -> Val {
    if preds.is_none() {
        true
    } else if (!done_m.contains_key(head(preds))) {
        None
    } else {
        xa_air_opt_h_all_done_p(tail(preds), done_m)
    }
}

/// Read a saved block exit or pre-catch field. An unprocessed predecessor has no snapshot.
// local
fn xa_air_opt_h_exit_field(exits: Val, block: Val, field: Val) -> Val {
    let snapshot = exits.get(block);
    if snapshot.is_none() {
        None
    } else {
        al_vec_ref(snapshot, field)
    }
}

/// Intersects exit fact-maps across all reachable predecessors of a CFG merge block.
pub fn xa_air_opt_h_inter_preds_fm(preds: Val, exit_m: Val, acc: Val) -> Val {
    if preds.is_none() {
        acc
    } else {
        let pf = xa_air_opt_h_exit_field(exit_m, head(preds), 0);
        xa_air_opt_h_inter_preds_fm(tail(preds), exit_m, xa_air_opt_fmap_inter(acc, pf))
    }
}

/// Intersects exit checked-value maps across all reachable predecessors so reused checks dominate the join.
pub fn xa_air_opt_h_inter_preds_chk(preds: Val, exits: Val, acc: Val) -> Val {
    if preds.is_none() {
        acc
    } else {
        let pc = xa_air_opt_h_exit_field(exits, head(preds), 1);
        xa_air_opt_h_inter_preds_chk(tail(preds), exits, xa_air_opt_fmap_inter(acc, pc))
    }
}

/// Projects incoming branch-argument facts from one predecessor onto the target block's parameter names.
pub fn xa_air_opt_h_edge_param_facts(arg_ops: Val, bparams: Val, pred_fm: Val, acc_m: Val) -> Val {
    if (arg_ops.is_none() || bparams.is_none()) {
        acc_m
    } else {
        let bp = head(bparams);
        let bnm = xa_air_v_param_name(bp);
        let af = xa_air_opt_h_op_facts(head(arg_ops), pred_fm);
        xa_air_opt_h_edge_param_facts(tail(arg_ops), tail(bparams), pred_fm, (if af.is_none() { acc_m } else { map_put(acc_m, bnm, af) }))
    }
}

/// Intersects incoming edge-argument fact maps across multiple predecessors for each block parameter.
pub fn xa_air_opt_h_inter_param_maps(bparams: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if bparams.is_none() {
        acc
    } else {
        let bnm = xa_air_v_param_name(head(bparams));
        let fl1 = m1.get(bnm);
        let fl2 = m2.get(bnm);
        if (fl1.is_none() || fl2.is_none()) {
            xa_air_opt_h_inter_param_maps(tail(bparams), m1, m2, acc)
        } else {
            let common = xa_air_opt_facts_inter_loop(fl1, fl2, None);
            xa_air_opt_h_inter_param_maps(tail(bparams), m1, m2, (if common.is_none() { acc } else { map_put(acc, bnm, common) }))
        }
    }
}

/// Collects and intersects incoming branch-argument facts across all non-handler incoming edges.
pub fn xa_air_opt_h_collect_in_param_facts(in_edges: Val, bparams: Val, exit_m: Val, cur: Val, has_any: Val) -> Val {
    if in_edges.is_none() {
        if al_truthy(&(has_any)) {
            cur
        } else {
            HashMap::new()
        }
    } else {
        let ed = head(in_edges);
        let pred = head(ed);
        let arg_ops = nth(1, ed);
        let handler_p = nth(2, ed);
        let pfm = xa_air_opt_h_exit_field(exit_m, pred, 0);
        if (al_truthy(&(handler_p)) || arg_ops.is_none()) {
            HashMap::new()
        } else if pfm.is_none() {
            xa_air_opt_h_collect_in_param_facts(tail(in_edges), bparams, exit_m, cur, has_any)
        } else {
            let pm = xa_air_opt_h_edge_param_facts(arg_ops, bparams, pfm, HashMap::new());
            if has_any.is_none() {
                xa_air_opt_h_collect_in_param_facts(tail(in_edges), bparams, exit_m, pm, true)
            } else {
                xa_air_opt_h_collect_in_param_facts(tail(in_edges), bparams, exit_m, xa_air_opt_h_inter_param_maps(bparams, cur, pm, HashMap::new()), true)
            }
        }
    }
}

/// Installs intersected incoming edge-argument facts for a block's parameters into its entry fact-map.
pub fn xa_air_opt_h_apply_edge_pfacts(bparams: Val, pm: Val, fm: Val) -> Val {
    if bparams.is_none() {
        fm
    } else {
        let bnm = xa_air_v_param_name(head(bparams));
        let fl = pm.get(bnm);
        xa_air_opt_h_apply_edge_pfacts(tail(bparams), pm, (if fl.is_none() { fm } else { xa_air_opt_fmap_add_list(fm, bnm, fl) }))
    }
}

/// Propagates (kind pair) up the h.car/h.cdr provenance chain once a child value is proven non-nil.
pub fn xa_air_opt_h_add_carcdr_parents(v: Val, carcdr_m: Val, fm: Val, steps: Val) -> Val {
    if ((steps >= 16) || (carcdr_m.len() == 0)) {
        fm
    } else {
        let p = carcdr_m.get(v);
        if p.is_none() {
            fm
        } else {
            xa_air_opt_h_add_carcdr_parents(p, carcdr_m, xa_air_opt_fmap_add(fm, p, vec!["kind", "pair"]), al_wrap((steps + 1)))
        }
    }
}

/// Refines a single-predecessor block's entry fact-map along the true edge of an h.is or h.null? branch,
/// records internal `non-nil` along the false edge of an h.null? branch, propagates (kind pair) up any h.car/h.cdr
/// provenance chain when a value is proven non-nil, and on the true edge of `h.eq a b` shares each operand's type
/// facts with the other.
pub fn xa_air_opt_h_branch_edge_fact(pred_blk: Val, cur_bname: Val, cond_m: Val, carcdr_m: Val, fm: Val) -> Val {
    let term = xa_air_blk_term(pred_blk);
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        let targs = xa_air_term_args(term);
        let c_op = nth(0, targs);
        let t_ref = nth(1, targs);
        let f_ref = nth(2, targs);
        let t_name = xa_air_v_op_arg1(t_ref);
        let f_name = xa_air_v_op_arg1(f_ref);
        if (al_eq(xa_air_v_op_tag(c_op), sym("var")) && (!(t_name == f_name))) {
            let ci = cond_m.get(xa_air_v_op_arg1(c_op));
            if ci.is_none() {
                fm
            } else if (cur_bname == t_name) {
                if al_eq(head(ci), sym("is")) {
                    let kf = xa_air_opt_h_kind_to_fact(nth(1, ci));
                    let vn = nth(2, ci);
                    if kf.is_none() {
                        fm
                    } else {
                        let fm1 = xa_air_opt_fmap_add(fm, vn, kf);
                        if al_truthy(&(xa_air_opt_h_facts_non_nil_p(vec![kf]))) {
                            xa_air_opt_h_add_carcdr_parents(vn, carcdr_m, fm1, 0)
                        } else {
                            fm1
                        }
                    }
                } else if al_eq(head(ci), sym("null")) {
                    xa_air_opt_fmap_add(fm, nth(1, ci), vec!["tag", 7])
                } else if al_eq(head(ci), sym("eq")) {
                    xa_air_opt_h_eq_edge_facts(fm, carcdr_m, nth(1, ci), nth(2, ci))
                } else {
                    fm
                }
            } else if ((cur_bname == f_name) && al_eq(head(ci), sym("null"))) {
                let vn = nth(1, ci);
                let fm1 = xa_air_opt_fmap_add(fm, vn, "non-nil");
                xa_air_opt_h_add_carcdr_parents(vn, carcdr_m, fm1, 0)
            } else {
                fm
            }
        } else {
            fm
        }
    } else {
        fm
    }
}

/// Keeps only representation facts (fix, kind, tag, non-nil) that hold for every word identical to a value.
pub fn xa_air_opt_h_type_facts(flist: Val, acc: Val) -> Val {
    if flist.is_none() {
        acc
    } else {
        let f = head(flist);
        xa_air_opt_h_type_facts(tail(flist), if ((f == "fix") || (f == "non-nil") || (pairp(f) && ((head(f) == "kind") || (head(f) == "tag")))) {
            cons(f, acc)
        } else {
            acc
        })
    }
}

/// True edge of `h.eq a b`: both operands are the same word, so each var operand inherits the other's representation
/// facts, and a non-nil operand proves pair sources along both operands' h.car/h.cdr provenance chains.
pub fn xa_air_opt_h_eq_edge_facts(fm: Val, carcdr_m: Val, a_op: Val, b_op: Val) -> Val {
    let af = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(a_op, fm), None);
    let bf = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(b_op, fm), None);
    let an = (if al_eq(xa_air_v_op_tag(a_op), sym("var")) { xa_air_v_op_arg1(a_op) } else { None });
    let bn = (if al_eq(xa_air_v_op_tag(b_op), sym("var")) { xa_air_v_op_arg1(b_op) } else { None });
    let fm1 = (if an.is_none() { fm } else { xa_air_opt_fmap_add_list(fm, an, bf) });
    let fm2 = (if bn.is_none() { fm1 } else { xa_air_opt_fmap_add_list(fm1, bn, af) });
    if (al_truthy(&(xa_air_opt_h_facts_non_nil_p(af))) ||
        al_truthy(&(xa_air_opt_h_facts_non_nil_p(bf)))) {
        let fm3 = (if an.is_none() { fm2 } else { xa_air_opt_h_add_carcdr_parents(an, carcdr_m, fm2, 0) });
        if bn.is_none() {
            fm3
        } else {
            xa_air_opt_h_add_carcdr_parents(bn, carcdr_m, fm3, 0)
        }
    } else {
        fm2
    }
}

/// Maps known call.rt runtime primitive names to their statically guaranteed return kind/fixnum fact.
pub fn xa_air_opt_h_rt_proven_fact(rtn: Val) -> Val {
    if (!xa_air_rt_simd_fact(rtn).is_none()) {
        xa_air_rt_simd_fact(rtn)
    } else if ((rtn == "rt_b_f64") ||
        (rtn == "rt_b_f64_i64") ||
        (rtn == "rt_b_f64_add") ||
        (rtn == "rt_b_f64_sub") ||
        (rtn == "rt_b_f64_mul") ||
        (rtn == "rt_b_f64_div") ||
        (rtn == "rt_b_f64_sqrt") ||
        (rtn == "rt_b_f64_floor") ||
        (rtn == "rt_b_f64_ceil") ||
        (rtn == "rt_b_f64_trunc") ||
        (rtn == "rt_f64_box") ||
        (rtn == "rt_b_f64_vec_ref") ||
        (xa_word_rt_kind(rtn) == "f64") ||
        (rtn == "rt_b_f32_vec_ref") ||
        (rtn == "rt_b_f32_vec_sum") ||
        (rtn == "rt_b_f32_vec_dot") ||
        (rtn == "rt_b_f64_vec_sum") ||
        (rtn == "rt_b_f64_vec_dot") ||
        (rtn == "rt_ffi_read_f64") ||
        (rtn == "rt_ffi_read_f32") ||
        (rtn == "rt_ffi_f64_dot_ptr")) {
        vec!["kind", "f64"]
    } else if ((rtn == "rt_b_f64_to_str") ||
        (rtn == "rt_b_number_to_string") ||
        (rtn == "rt_b_substring") ||
        (rtn == "rt_b_str") ||
        (rtn == "rt_b_string_downcase") ||
        (rtn == "rt_b_string_append") ||
        (xa_word_rt_kind(rtn) == "string") ||
        (rtn == "rt_str_append2") ||
        (rtn == "rt_b_symbol_to_string") ||
        (rtn == "rt_b_string_ref") ||
        (rtn == "rt_b_string_join") ||
        (rtn == "rt_b_slice_to_string") ||
        (rtn == "rt_b_format_sexp") ||
        (rtn == "rt_b_sha256") ||
        (rtn == "rt_str_range_to_str") ||
        (rtn == "rt_b_mmap_file") ||
        (rtn == "rt_b_read_file") ||
        (rtn == "rt_b_bytes_concat") ||
        (rtn == "rt_b_bytes_byte") ||
        (rtn == "rt_ffi_read_str")) {
        vec!["kind", "string"]
    } else if ((rtn == "rt_b_string_length") ||
        (rtn == "rt_b_vec_len") ||
        (rtn == "rt_b_char_code") ||
        (rtn == "rt_b_char_code_at") ||
        (rtn == "rt_b_map_len") ||
        (rtn == "rt_b_f64_vec_len") ||
        (rtn == "rt_b_i64_vec_len") ||
        (rtn == "rt_b_i32_vec_len") ||
        (rtn == "rt_b_f32_vec_len") ||
        (rtn == "rt_b_u8_vec_len") ||
        (rtn == "rt_b_i32_vec_ref") ||
        (rtn == "rt_b_u8_vec_ref") ||
        (rtn == "rt_b_len") ||
        (rtn == "rt_b_length") ||
        (rtn == "rt_b_string_find") ||
        (rtn == "rt_b_bytes_skip_ws") ||
        (rtn == "rt_b_bytes_scan_atom") ||
        (rtn == "rt_b_bytes_find_byte") ||
        al_truthy(&(xa_word_rt_fixres_p(rtn))) ||
        (rtn == "rt_b_bytes_crc32c") ||
        (rtn == "rt_b_i64_vec_count_distinct_sel") ||
        (rtn == "rt_b_bytes_find_json_special") ||
        (rtn == "rt_b_bytes_skip_json_ws") ||
        (rtn == "rt_b_bytes_find_byte_in") ||
        (rtn == "rt_b_bytes_find_non_ascii") ||
        (rtn == "rt_b_bytes_find_html_special") ||
        (rtn == "rt_ffi_read_u8") ||
        (rtn == "rt_ffi_read_i64_fx") ||
        (rtn == "rt_ffi_read_i32") ||
        (rtn == "rt_ffi_read_u32") ||
        (rtn == "rt_ffi_read_u32_be") ||
        (rtn == "rt_ffi_memcpy") ||
        (rtn == "rt_ffi_memset") ||
        (rtn == "rt_ffi_find_json_special") ||
        (rtn == "rt_ffi_skip_json_ws") ||
        (rtn == "rt_ffi_copy_at") ||
        (rtn == "rt_ffi_scan_copy_json_str") ||
        (rtn == "rt_ffi_parse_i64_to") ||
        (rtn == "rt_ffi_read_leb128_to") ||
        (rtn == "rt_ffi_read_zigzag_to") ||
        (rtn == "rt_ffi_read_zigzag_array") ||
        (rtn == "rt_ffi_parse_f64_to") ||
        (rtn == "rt_ffi_write_leb128") ||
        (rtn == "rt_ffi_write_zigzag") ||
        (rtn == "rt_ffi_write_zigzag_from") ||
        (rtn == "rt_ffi_write_zigzag_array") ||
        (rtn == "rt_ffi_write_bytes") ||
        (rtn == "rt_ffi_write_i64_dec")) {
        "fix"
    } else if ((rtn == "rt_ffi_write_i64") ||
        (rtn == "rt_ffi_write_i32") ||
        (rtn == "rt_ffi_write_u8") ||
        (rtn == "rt_ffi_write_f64") ||
        (rtn == "rt_ffi_write_f32") ||
        (rtn == "rt_ffi_write_u32_be") ||
        (rtn == "rt_ffi_write_u64_be")) {
        vec!["tag", 7]
    } else if ((rtn == "rt_ffi_read_i64_vec") ||
        (rtn == "rt_b_i64_vec_make") ||
        (rtn == "rt_b_fd_mmap_read_i64_vec") ||
        (rtn == "rt_b_i64_vec_from_list") ||
        (rtn == "rt_b_i64_vec_set") ||
        (rtn == "rt_b_bytes_to_i64_vec") ||
        (rtn == "rt_fbip_i64_vec_set") ||
        (rtn == "rt_b_i32_vec_hist") ||
        al_truthy(&(xa_word_ntt_rt_p(rtn)))) {
        vec!["kind", "i64-vec"]
    } else if ((rtn == "rt_b_i32_vec_make") ||
        (rtn == "rt_b_i32_vec_from_list") ||
        (rtn == "rt_b_fd_mmap_read_i32_vec") ||
        (rtn == "rt_b_bytes_to_i32_vec") ||
        (rtn == "rt_b_i32_vec_set") ||
        (rtn == "rt_fbip_i32_vec_set") ||
        (rtn == "rt_b_i32_vec_filter_range") ||
        (rtn == "rt_b_f64_vec_filter_sel") ||
        (rtn == "rt_b_i32_vec_add") ||
        (rtn == "rt_b_i32_vec_pack_cond") ||
        (rtn == "rt_b_i32_vec_filter_sel")) {
        vec!["kind", "i32-vec"]
    } else if ((rtn == "rt_b_f32_vec_make") ||
        (rtn == "rt_b_f32_vec_from_list") ||
        (rtn == "rt_b_fd_mmap_read_f32_vec") ||
        (rtn == "rt_b_f32_vec_set") ||
        (rtn == "rt_fbip_f32_vec_set") ||
        (rtn == "rt_b_bytes_to_f32_vec") ||
        (rtn == "rt_b_f32_vec_add") ||
        (rtn == "rt_b_f32_vec_scale")) {
        vec!["kind", "f32-vec"]
    } else if ((rtn == "rt_b_u8_vec_make") ||
        (rtn == "rt_b_u8_vec_from_list") ||
        (rtn == "rt_b_fd_mmap_read_u8") ||
        (rtn == "rt_b_u8_vec_set") ||
        (rtn == "rt_fbip_u8_vec_set") ||
        (rtn == "rt_b_i32_vec_mask_range") ||
        (rtn == "rt_b_u8_vec_copy_str") ||
        (rtn == "rt_fbip_u8_vec_copy_str") ||
        (rtn == "rt_b_f64_vec_mask_filter") ||
        (rtn == "rt_b_u8_vec_copy_str_2d") ||
        (rtn == "rt_fbip_u8_vec_copy_str_2d") ||
        (rtn == "rt_b_u8_vec_blit_2d") ||
        (rtn == "rt_fbip_u8_vec_blit_2d")) {
        vec!["kind", "u8-vec"]
    } else if ((rtn == "rt_b_make_map") ||
        (rtn == "rt_b_map_put") ||
        (rtn == "rt_fbip_map_put") ||
        (rtn == "rt_b_map_from_pairs") ||
        (rtn == "rt_b_map_merge") ||
        (rtn == "rt_b_map_del")) {
        vec!["kind", "map"]
    } else if ((rtn == "rt_b_sym") ||
        (rtn == "rt_b_string_to_symbol") ||
        (rtn == "rt_str_range_to_sym") ||
        (rtn == "rt_intern_buf_ptr") ||
        (rtn == "rt_intern_buf")) {
        vec!["kind", "symbol"]
    } else if ((rtn == "rt_b_f64_vec_from_list") ||
        (rtn == "rt_b_f64_vec_set") ||
        (rtn == "rt_fbip_f64_vec_set") ||
        (rtn == "rt_b_f64_vec_add") ||
        (rtn == "rt_b_f64_vec_mul") ||
        (rtn == "rt_b_f64_vec_scale") ||
        (rtn == "rt_b_f64_vec_axpy") ||
        (rtn == "rt_fbip_f64_vec_axpy") ||
        (rtn == "rt_b_fd_mmap_read_f64_vec") ||
        (rtn == "rt_b_bytes_to_f64_vec") ||
        (rtn == "rt_ffi_read_f64_vec") ||
        (rtn == "rt_b_f64_vec_scatter_add") ||
        (rtn == "rt_b_f64_vec_mul_add1") ||
        (rtn == "rt_b_f64_vec_make")) {
        vec!["kind", "f64-vec"]
    } else {
        xa_word_rt_kind_fact(rtn)
    }
}

/// Derives the proven output kind/fixnum/tag fact of an AIR-H defining instruction via prefix-char dispatch.
pub fn xa_air_opt_h_def_proven_fact(opstr: Val, args: Val) -> Val {
    if (opstr.len() < 3) {
        None
    } else {
        let c0 = al_at(opstr, 0);
        let c2 = al_at(opstr, 2);
        if (c0 == 99) {
            if ((opstr == "call.rt") && pairp(args) && al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))) {
                xa_air_opt_h_rt_proven_fact((xa_air_v_op_arg1(nth(0, args))).to_string())
            } else {
                None
            }
        } else if (!(c0 == 104)) {
            None
        } else if (c2 == 99) {
            if (opstr == "h.const") {
                let a0 = nth(0, args);
                if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0))))) {
                    "fix"
                } else if al_eq(xa_air_v_op_tag(a0), sym("imm-nil")) {
                    vec!["tag", 7]
                } else if (al_eq(xa_air_v_op_tag(a0), sym("imm-t")) || al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))) {
                    vec!["kind", "symbol"]
                } else {
                    None
                }
            } else if (opstr == "h.cons") {
                vec!["kind", "pair"]
            } else if (opstr == "h.clo.new") {
                vec!["kind", "closure"]
            } else if (opstr == "h.check") {
                xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(nth(0, args)))
            } else {
                None
            }
        } else if (c2 == 102) {
            if (opstr == "h.f64.box") {
                vec!["kind", "f64"]
            } else if ((opstr == "h.fx.add") ||
                (opstr == "h.fx.sub") ||
                (opstr == "h.fx.mul") ||
                (opstr == "h.fx.div") ||
                (opstr == "h.fx.mod") ||
                (opstr == "h.fx.and") ||
                (opstr == "h.fx.or") ||
                (opstr == "h.fx.xor") ||
                (opstr == "h.fx.shl") ||
                (opstr == "h.fx.shr")) {
                "fix"
            } else {
                None
            }
        } else if (c2 == 109) {
            if ((opstr == "h.map.put") || (opstr == "h.map.put.reuse")) {
                vec!["kind", "map"]
            } else {
                None
            }
        } else if (c2 == 114) {
            if (opstr == "h.refine") {
                xa_air_v_op_arg1(nth(1, args))
            } else {
                None
            }
        } else if (c2 == 115) {
            if (opstr == "h.str.cat") {
                vec!["kind", "string"]
            } else if ((opstr == "h.str.len") || (opstr == "h.str.byte")) {
                "fix"
            } else {
                None
            }
        } else if (c2 == 118) {
            if (opstr == "h.vec.len") {
                "fix"
            } else if ((opstr == "h.vec.new") || (opstr == "h.vec.set") || (opstr == "h.vec.set.reuse")) {
                vec!["kind", "vec"]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Builds the composite "var::kind" key used to remember dominating h.check outputs for copy reuse.
pub fn xa_air_opt_h_chk_key(vn: Val, kind: Val) -> Val {
    xa_cat3(vn, "::", kind)
}

/// Materializes a folded AIR-H b1 constant as (h.eq nil nil) for true or (h.eq nil t) for false.
pub fn xa_air_opt_h_b1_fold_inst(dsts: Val, src: Val, attrs: Val, truth_p: Val) -> Val {
    let rhs = if al_truthy(&(truth_p)) {
        vec![vec![sym("imm-nil")], vec![sym("imm-nil")]]
    } else {
        vec![vec![sym("imm-nil")], vec![sym("imm-t")]]
    };
    xa_air_mk_inst(dsts, "h.eq", rhs, None, src, attrs)
}

/// Extracts a known 61-bit fixnum constant from an 'imm-i operand or the propagated constant-int map.
pub fn xa_air_opt_h_op_int_const(opnd: Val, cint_m: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else if al_eq(head(opnd), sym("imm-i")) {
        let v = nth(1, opnd);
        if (numberp(v) && (!f64p(v)) && al_truthy(&(xa_air_l_fixnum_fits(v)))) {
            cons(true, v)
        } else {
            None
        }
    } else if al_eq(head(opnd), sym("var")) {
        xa_air_opt_pmap_get(cint_m, nth(1, opnd))
    } else {
        None
    }
}

/// Checks whether an operand is a constant integer in [-2^20, 2^20] for overflow-free shr1 addition proofs.
pub fn xa_air_opt_h_op_small_const_p(opnd: Val, cint_m: Val) -> Val {
    let c = xa_air_opt_h_op_int_const(opnd, cint_m);
    ((!c.is_none()) && ((tail(c) >= -1048576) && (tail(c) <= 1048576)))
}

/// Checks whether a 'var operand is known to come from a fixnum right-shift by 1..60 bits.
pub fn xa_air_opt_h_op_shr1_p(opnd: Val, shr1_m: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        xa_air_opt_pmap_has_p(shr1_m, xa_air_v_op_arg1(opnd))
    } else {
        None
    }
}

/// Intersects two string-keyed maps, retaining only keys present in both with equal values.
pub fn xa_air_opt_h_inter_sb_loop(keys: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let h1 = xa_sb_get(k, m1);
        let h2 = xa_sb_get(k, m2);
        if ((!h1.is_none()) && (!h2.is_none()) && (tail(h1) == tail(h2))) {
            xa_air_opt_h_inter_sb_loop(tail(keys), m1, m2, map_put(acc, k, tail(h1)))
        } else {
            xa_air_opt_h_inter_sb_loop(tail(keys), m1, m2, acc)
        }
    }
}

/// Intersects two metadata maps (cint-m or shr1-m) at a CFG join, bailing out above xa-air-opt-join-limit.
pub fn xa_air_opt_h_inter_sb(m1: Val, m2: Val) -> Val {
    if ((m1.len() == 0) ||
        (m2.len() == 0) ||
        (m1.len() > xa_air_opt_join_limit()) ||
        (m2.len() > xa_air_opt_join_limit())) {
        HashMap::new()
    } else {
        xa_air_opt_h_inter_sb_loop(map_keys(m1), m1, m2, HashMap::new())
    }
}

/// Intersects (cint-m . shr1-m) fixnum-range metadata pairs across all reachable predecessors.
pub fn xa_air_opt_h_inter_preds_meta(rpreds: Val, exits: Val, cur: Val) -> Val {
    if rpreds.is_none() {
        cur
    } else {
        let pm = xa_air_opt_h_exit_field(exits, head(rpreds), 2);
        if pm.is_none() {
            cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty())
        } else {
            xa_air_opt_h_inter_preds_meta(tail(rpreds), exits, cons(xa_air_opt_pmap_inter(head(cur), head(pm)), xa_air_opt_pmap_inter(tail(cur), tail(pm))))
        }
    }
}

/// Drops a redundant variable check by redirecting its uses to the first dominating checked value, if any.
// local
fn xa_air_opt_h_facts_check_subst(subst: Val, chk_m: Val, d0: Val, x_op: Val, kind: Val) -> Val {
    let xnm = xa_air_v_op_arg1(x_op);
    let chkh = xa_air_opt_fmap_get(chk_m, xa_air_opt_h_chk_key(xnm, kind));
    let rep = (if chkh.is_none() { xnm } else { head(chkh) });
    map_put(subst, d0, vec![sym("var"), rep])
}

/// For a retained check, learns the source's kind and propagates non-nil evidence to its pair ancestors.
// local
fn xa_air_opt_h_facts_check_source(xvar: Val, kf: Val, carcdr_m: Val, fm: Val) -> Val {
    if (stringp(xvar) && (!kf.is_none())) {
        let fm2a = xa_air_opt_fmap_add(fm, xvar, kf);
        if al_truthy(&(xa_air_opt_h_facts_non_nil_p(vec![kf]))) {
            xa_air_opt_h_add_carcdr_parents(xvar, carcdr_m, fm2a, 0)
        } else {
            fm2a
        }
    } else {
        fm
    }
}

/// Infers an opcode's result fact, including fixnum add/sub when the range evidence rules out overflow.
// local
fn xa_air_opt_h_facts_result(single_dst: Val, opstr: Val, args: Val, cint_m: Val, shr1_m: Val) -> Val {
    let pf0 = (if al_truthy(&(single_dst)) { xa_air_opt_h_def_proven_fact(opstr, args) } else { None });
    if (pf0.is_none() &&
        al_truthy(&(single_dst)) &&
        ((opstr == "h.add") || (opstr == "h.sub")) &&
        pairp(args) &&
        pairp(tail(args))) {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        if ((al_truthy(&(xa_air_opt_h_op_small_const_p(a0, cint_m))) &&
                al_truthy(&(xa_air_opt_h_op_shr1_p(a1, shr1_m)))) ||
            (al_truthy(&(xa_air_opt_h_op_small_const_p(a1, cint_m))) &&
                al_truthy(&(xa_air_opt_h_op_shr1_p(a0, shr1_m))))) {
            "fix"
        } else {
            None
        }
    } else {
        pf0
    }
}

/// Extends the fact map with result and successful-consumer evidence, then copies source facts through h.refine.
// local
fn xa_air_opt_h_facts_def_map(opstr: Val, d0: Val, args: Val, nfacts: Val, post_fact: Val, carcdr_m: Val, fm: Val) -> Val {
    let fm1 = (if stringp(d0) { xa_air_opt_fmap_add_list(fm, d0, nfacts) } else { fm });
    let fm1p = if post_fact.is_none() {
        fm1
    } else {
        {
            let v = head(post_fact);
            let k = tail(post_fact);
            let f = xa_air_opt_fmap_add(fm1, v, vec!["kind", k]);
            if (k == "pair") {
                xa_air_opt_h_add_carcdr_parents(v, carcdr_m, f, 0)
            } else {
                f
            }
        }
    };
    if ((opstr == "h.refine") &&
        stringp(d0) &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        xa_air_opt_fmap_add_list(fm1p, d0, xa_air_opt_fmap_get(fm1p, xa_air_v_op_arg1(head(args))))
    } else {
        fm1p
    }
}

/// Tracks pair ancestry through selectors and refinements, discarding it when the arena exits.
// local
fn xa_air_opt_h_facts_carcdr_map(is_aexit: Val, single_dst: Val, opstr: Val, d0: Val, args: Val, carcdr_m: Val) -> Val {
    if al_truthy(&(is_aexit)) {
        HashMap::new()
    } else if (al_truthy(&(single_dst)) &&
        stringp(d0) &&
        ((opstr == "h.car") || (opstr == "h.cdr")) &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) {
        map_put(carcdr_m, d0, xa_air_v_op_arg1(nth(0, args)))
    } else if (al_truthy(&(single_dst)) &&
        stringp(d0) &&
        (opstr == "h.refine") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        let p = carcdr_m.get(xa_air_v_op_arg1(head(args)));
        if p.is_none() {
            carcdr_m
        } else {
            map_put(carcdr_m, d0, p)
        }
    } else {
        carcdr_m
    }
}

/// Remembers fixnum constants for later arithmetic range proofs.
// local
fn xa_air_opt_h_facts_cint_map(opstr: Val, d0: Val, args: Val, cint_m: Val) -> Val {
    if (stringp(d0) && (opstr == "h.const") && pairp(args)) {
        let c0 = xa_air_opt_h_op_int_const(nth(0, args), cint_m);
        if c0.is_none() {
            cint_m
        } else {
            xa_air_opt_pmap_put(cint_m, d0, tail(c0))
        }
    } else {
        cint_m
    }
}

/// Remembers right shifts that bound the result's magnitude, preserving the bound through h.refine.
// local
fn xa_air_opt_h_facts_shr1_map(opstr: Val, d0: Val, args: Val, cint_m: Val, shr1_m: Val) -> Val {
    if (stringp(d0) && (opstr == "h.fx.shr") && pairp(args) && pairp(tail(args))) {
        let sh = xa_air_opt_h_op_int_const(nth(1, args), cint_m);
        if ((!sh.is_none()) && (tail(sh) >= 1) && (tail(sh) <= 60)) {
            xa_air_opt_pmap_put(shr1_m, d0, true)
        } else {
            shr1_m
        }
    } else if ((opstr == "h.refine") &&
        stringp(d0) &&
        pairp(args) &&
        al_truthy(&(xa_air_opt_h_op_shr1_p(head(args), shr1_m)))) {
        xa_air_opt_pmap_put(shr1_m, d0, true)
    } else {
        shr1_m
    }
}

/// Propagates intra-block facts and substitutions, recording predicate evidence for CFG edges.
/// Carries the pre-catch snapshot and preserves the original instruction vector until an edit.
// local
fn xa_air_opt_h_facts_insts(insts: Vec<Val>, i: i64, n: i64, fm: Val, chk_m: Val, cond_m: Val, carcdr_m: Val, cint_m: Val, shr1_m: Val, subst: Val, pre_fm: Val, pre_chk: Val, has_ce: Val, acc: Val, chg: Val, mv_m: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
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
    } else {
        let orig = al_vec_ref(insts, i);
        let ins0 = (if (subst.len() == 0) { orig } else { xa_air_opt_subst_inst(orig, subst) });
        let sub_chg = (!(al_eq(ins0, orig)));
        let dsts = xa_air_inst_dsts(ins0);
        let op = xa_air_inst_op(ins0);
        let args = xa_air_inst_args(ins0);
        let facts0 = xa_air_inst_facts(ins0);
        let isrc = xa_air_inst_src(ins0);
        let attrs = xa_air_inst_attrs(ins0);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
        let is_ce = (has_ce.is_none() && (opstr == "h.catch.enter"));
        let npre_fm = (if al_truthy(&(is_ce)) { fm } else { pre_fm });
        let npre_chk = (if al_truthy(&(is_ce)) { chk_m } else { pre_chk });
        let nhas_ce = (if al_truthy(&(has_ce)) { has_ce } else { is_ce });
        let class = xa_air_opt_h_facts_inst_class(opstr, dsts, args, cond_m);
        if al_eq(class, sym("check")) {
            let kind = xa_air_v_op_arg1(nth(0, args));
            let x_op = nth(1, args);
            let xf = xa_air_opt_h_op_facts(x_op, fm);
            let can_elide = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xf, kind))) {
                (!(al_truthy(&(xa_air_opt_tags_has_p(facts0, "unique")))))
            } else {
                None
            };
            if al_truthy(&(can_elide)) {
                if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
                    let nsubst = xa_air_opt_h_facts_check_subst(subst, chk_m, d0, x_op, kind);
                    xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm, chk_m, cond_m, carcdr_m, cint_m, shr1_m, nsubst, npre_fm, npre_chk, nhas_ce, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true, mv_m)
                } else {
                    let kf = xa_air_opt_h_kind_to_fact(kind);
                    let nfacts = (if kf.is_none() { facts0 } else { xa_air_opt_facts_add(facts0, kf) });
                    let nins = xa_air_mk_inst(dsts, "h.const", vec![x_op], nfacts, isrc, attrs);
                    let nfm = xa_air_opt_fmap_add_list(fm, d0, nfacts);
                    xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, nfm, chk_m, cond_m, carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true, mv_m)
                }
            } else {
                let kf = xa_air_opt_h_kind_to_fact(kind);
                let nfacts = (if kf.is_none() { facts0 } else { xa_air_opt_facts_add(facts0, kf) });
                let fchg = (!(nfacts == facts0));
                let nins = (if al_truthy(&(fchg)) { xa_air_mk_inst(dsts, op, args, nfacts, isrc, attrs) } else { ins0 });
                let fm1 = xa_air_opt_fmap_add_list(fm, d0, nfacts);
                let xvar = (if al_eq(xa_air_v_op_tag(x_op), sym("var")) { xa_air_v_op_arg1(x_op) } else { None });
                let fm2 = xa_air_opt_h_facts_check_source(xvar, kf, carcdr_m, fm1);
                let nchk = if stringp(xvar) {
                    xa_air_opt_fmap_put_once(chk_m, xa_air_opt_h_chk_key(xvar, kind), vec![d0])
                } else {
                    chk_m
                };
                xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm2, nchk, cond_m, carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (if al_truthy(&(sub_chg)) { sub_chg } else { fchg })), (if al_truthy(&(chg)) { chg } else { (if al_truthy(&(sub_chg)) { sub_chg } else { fchg }) }), mv_m)
            }
        } else if al_truthy(&(class)) {
            let spec = xa_air_opt_h_facts_test_spec(class, opstr, args, cond_m);
            let kind = tail(spec);
            let x_op = head(spec);
            let xf = xa_air_opt_h_op_facts(x_op, fm);
            let truth = xa_air_opt_h_facts_test_truth(class, xf, kind);
            if al_eq(truth, sym("unknown")) {
                let ncond = xa_air_opt_h_facts_test_source(class, cond_m, d0, x_op, kind);
                xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm, chk_m, ncond, carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, ins0, acc, chg, sub_chg), (if al_truthy(&(chg)) { chg } else { sub_chg }), mv_m)
            } else {
                let nins = xa_air_opt_h_b1_fold_inst(dsts, isrc, attrs, truth);
                xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, fm, chk_m, map_put(cond_m, d0, vec![sym("k"), truth]), carcdr_m, cint_m, shr1_m, subst, npre_fm, npre_chk, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true), true, mv_m)
            }
        } else {
            let single_dst = (pairp(dsts) && tail(dsts).is_none());
            let pf = xa_air_opt_h_facts_result(single_dst, opstr, args, cint_m, shr1_m);
            let nfacts = (if pf.is_none() { facts0 } else { xa_air_opt_facts_add(facts0, pf) });
            let er = xa_air_opt_h_enrich_consumer(opstr, args, attrs, fm);
            let nattrs = (if er.is_none() { attrs } else { head(er) });
            let post_fact = tail(er);
            let fchg = ((!(nfacts == facts0)) || (!(nattrs == attrs)));
            let nins = (if al_truthy(&(fchg)) { xa_air_mk_inst(dsts, op, args, nfacts, isrc, nattrs) } else { ins0 });
            let nfm = xa_air_opt_h_mv_seed_fm(
                opstr,
                dsts,
                args,
                nattrs,
                mv_m,
                xa_air_opt_h_facts_def_map(opstr, d0, args, nfacts, post_fact, carcdr_m, fm)
            );
            let is_aexit = (opstr == "h.arena.exit");
            let nchk = (if al_truthy(&(is_aexit)) { xa_air_opt_fmap_empty() } else { chk_m });
            let npre_chk2 = if (al_truthy(&(is_aexit)) && al_truthy(&(nhas_ce))) {
                xa_air_opt_fmap_empty()
            } else {
                npre_chk
            };
            let ncarcdr = xa_air_opt_h_facts_carcdr_map(is_aexit, single_dst, opstr, d0, args, carcdr_m);
            let ncint = xa_air_opt_h_facts_cint_map(opstr, d0, args, cint_m);
            let nshr1 = xa_air_opt_h_facts_shr1_map(opstr, d0, args, cint_m, shr1_m);
            xa_air_opt_h_facts_insts(insts, al_wrap((i + 1)), n, nfm, nchk, xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args), ncarcdr, ncint, nshr1, subst, npre_fm, npre_chk2, nhas_ce, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (if al_truthy(&(sub_chg)) { sub_chg } else { fchg })), (if al_truthy(&(chg)) { chg } else { (if al_truthy(&(sub_chg)) { sub_chg } else { fchg }) }), mv_m)
        }
    }
}

/// Checks whether an AIR-H opcode consumes two fixnum-fast-path operands (for k0/k1 fixnum attribute hints).
pub fn xa_air_opt_h_fix2_op_p(opstr: Val) -> Val {
    if ((opstr.len() < 3) || (!(al_at(opstr, 0) == 104))) {
        None
    } else {
        let c2 = al_at(opstr, 2);
        if (c2 == 102) {
            (
                (opstr == "h.fx.add") ||
                (
                    (opstr == "h.fx.sub") ||
                    (
                        (opstr == "h.fx.mul") ||
                        (
                            (opstr == "h.fx.div") ||
                            (
                                (opstr == "h.fx.mod") ||
                                (
                                    (opstr == "h.fx.and") ||
                                    (
                                        (opstr == "h.fx.or") ||
                                        (
                                            (opstr == "h.fx.xor") ||
                                            (
                                                (opstr == "h.fx.shl") ||
                                                (
                                                    (opstr == "h.fx.shr") ||
                                                    (
                                                        (opstr == "h.fx.eq") ||
                                                        (
                                                            (opstr == "h.fx.lt") ||
                                                            ((opstr == "h.fx.le") || ((opstr == "h.fx.gt") || (opstr == "h.fx.ge")))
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
        } else if (c2 == 97) {
            (opstr == "h.add")
        } else if (c2 == 100) {
            (opstr == "h.div")
        } else if (c2 == 103) {
            ((opstr == "h.gt") || (opstr == "h.ge"))
        } else if (c2 == 108) {
            ((opstr == "h.lt") || (opstr == "h.le"))
        } else if (c2 == 109) {
            ((opstr == "h.mul") || (opstr == "h.mod"))
        } else if (c2 == 110) {
            (opstr == "h.num.eq")
        } else if (c2 == 115) {
            (opstr == "h.sub")
        } else {
            None
        }
    }
}

/// Attaches flow-sensitive operand-kind attributes (`k0`/`k1`/`k2`/`non-nil`) from `fm` onto H-level
/// consumer instructions so H-to-L lowering elides redundant tag checks; returns `(attrs . (var . kind))`,
/// or nil to keep the existing attributes. The optional fact holds only after normal completion.
pub fn xa_air_opt_h_enrich_consumer(opstr: Val, args: Val, attrs: Val, fm: Val) -> Val {
    if (args.is_none() || (opstr.len() < 3)) {
        None
    } else {
        let c0 = al_at(opstr, 0);
        let c2 = al_at(opstr, 2);
        if (c0 == 99) {
            if ((opstr == "call.rt") &&
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) &&
                pairp(tail(args))) {
                let rtn = (xa_air_v_op_arg1(nth(0, args))).to_string();
                if ((rtn == "rt_b_len") || (rtn == "rt_b_at")) {
                    let f1 = xa_air_opt_h_op_facts(nth(1, args), fm);
                    let a1 = (if al_truthy(&(xa_air_opt_h_facts_satisfy_p(f1, "string"))) { xa_air_opt_attrs_set(attrs, "k1", "string") } else { (if al_truthy(&(xa_air_opt_h_facts_satisfy_p(f1, "vec"))) { xa_air_opt_attrs_set(attrs, "k1", "vec") } else { attrs }) });
                    let a2 = if ((rtn == "rt_b_at") &&
                            pairp(tail(tail(args))) &&
                            al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(2, args), fm), "fix")))) {
                        xa_air_opt_attrs_set(a1, "k2", "fix")
                    } else {
                        a1
                    };
                    cons(a2, None)
                } else if ((rtn == "rt_b_f64") || (rtn == "rt_b_f64_i64") || (rtn == "rt_b_f64_to_str")) {
                    if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))) {
                        cons(xa_air_opt_attrs_set(attrs, "k1", "fix"), None)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (!(c0 == 104)) {
            None
        } else if (c2 == 99) {
            if ((opstr == "h.car") || (opstr == "h.cdr")) {
                let a0 = head(args);
                let f0 = xa_air_opt_h_op_facts(a0, fm);
                let v = (if al_eq(xa_air_v_op_tag(a0), sym("var")) { xa_air_v_op_arg1(a0) } else { None });
                if (al_truthy(&(xa_air_opt_h_facts_satisfy_p(f0, "pair"))) ||
                    (al_truthy(&(xa_air_opt_h_facts_satisfy_p(f0, "list"))) &&
                        al_truthy(&(xa_air_opt_h_facts_non_nil_p(f0))))) {
                    cons(xa_air_opt_attrs_set(attrs, "k0", "pair"), None)
                } else if al_truthy(&(xa_air_opt_h_facts_non_nil_p(f0))) {
                    cons(
                        xa_air_opt_attrs_set(attrs, "non-nil", true),
                        (if v.is_none() { None } else { cons(v, "pair") })
                    )
                } else if al_truthy(&(xa_air_opt_h_facts_satisfy_p(f0, "list"))) {
                    cons(xa_air_opt_attrs_set(attrs, "k0", "list"), None)
                } else {
                    if v.is_none() {
                        None
                    } else {
                        cons(attrs, cons(v, "list"))
                    }
                }
            } else {
                None
            }
        } else if (c2 == 118) {
            if (opstr == "h.vec.len") {
                if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "vec"))) {
                    cons(xa_air_opt_attrs_set(attrs, "k0", "vec"), None)
                } else {
                    None
                }
            } else if ((opstr == "h.vec.ref") && pairp(tail(args))) {
                let a1 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "vec"))) {
                    xa_air_opt_attrs_set(attrs, "k0", "vec")
                } else {
                    attrs
                };
                let a2 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))) {
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                } else {
                    a1
                };
                cons(a2, None)
            } else {
                None
            }
        } else if (c2 == 115) {
            if (opstr == "h.str.len") {
                if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "string"))) {
                    cons(xa_air_opt_attrs_set(attrs, "k0", "string"), None)
                } else {
                    None
                }
            } else if ((opstr == "h.str.byte") && pairp(tail(args))) {
                let a1 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "string"))) {
                    xa_air_opt_attrs_set(attrs, "k0", "string")
                } else {
                    attrs
                };
                let a2 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))) {
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                } else {
                    a1
                };
                cons(a2, None)
            } else if ((opstr == "h.sub") && pairp(tail(args))) {
                let a1 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "fix"))) {
                    xa_air_opt_attrs_set(attrs, "k0", "fix")
                } else {
                    attrs
                };
                let a2 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))) {
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                } else {
                    a1
                };
                cons(a2, None)
            } else {
                None
            }
        } else if (c2 == 109) {
            if ((opstr == "h.map.get") && pairp(tail(args))) {
                let a1 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "map"))) {
                    xa_air_opt_attrs_set(attrs, "k0", "map")
                } else {
                    attrs
                };
                let a2 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "symbol"))) {
                    xa_air_opt_attrs_set(a1, "k1", "symbol")
                } else {
                    a1
                };
                cons(a2, None)
            } else if (((opstr == "h.mul") || (opstr == "h.mod")) && pairp(tail(args))) {
                let a1 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "fix"))) {
                    xa_air_opt_attrs_set(attrs, "k0", "fix")
                } else {
                    attrs
                };
                let a2 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))) {
                    xa_air_opt_attrs_set(a1, "k1", "fix")
                } else {
                    a1
                };
                cons(a2, None)
            } else {
                None
            }
        } else if ((c2 == 102) && (opstr == "h.f64.unbox")) {
            if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "f64"))) {
                cons(xa_air_opt_attrs_set(attrs, "k0", "f64"), None)
            } else {
                None
            }
        } else if (pairp(tail(args)) && al_truthy(&(xa_air_opt_h_fix2_op_p(opstr)))) {
            let a1 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(0, args), fm), "fix"))) {
                xa_air_opt_attrs_set(attrs, "k0", "fix")
            } else {
                attrs
            };
            let a2 = if al_truthy(&(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(nth(1, args), fm), "fix"))) {
                xa_air_opt_attrs_set(a1, "k1", "fix")
            } else {
                a1
            };
            cons(a2, None)
        } else {
            None
        }
    }
}

/// Filters an internal fact list down to verifier-legal AIR facts (`"fix"` and `(kind K)`), dropping internal markers.
pub fn xa_air_opt_h_filter_ir_facts(flist: Val, acc: Val) -> Val {
    if flist.is_none() {
        reverse(acc)
    } else {
        let f = head(flist);
        if ((f == "fix") ||
            (pairp(f) &&
                (head(f) == "kind") &&
                pairp(tail(f)) &&
                stringp(nth(1, f)) &&
                (!((xa_air_kind_info(nth(1, f))).is_none())))) {
            xa_air_opt_h_filter_ir_facts(tail(flist), cons(f, acc))
        } else {
            xa_air_opt_h_filter_ir_facts(tail(flist), acc)
        }
    }
}

/// Merges converged IR-valid facts from `pm` onto a block's formal parameter specs; returns `(new-params . changed)`.
pub fn xa_air_opt_h_attach_param_facts(bparams: Val, pm: Val, acc: Val, chg: Val) -> Val {
    if bparams.is_none() {
        cons(reverse(acc), chg)
    } else {
        let p = head(bparams);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p);
        let pf0 = xa_air_v_param_facts(p);
        let add0 = pm.get(nm);
        let add = (if add0.is_none() { None } else { xa_air_opt_h_filter_ir_facts(add0, None) });
        let pf1 = (if add.is_none() { pf0 } else { xa_air_opt_facts_merge(pf0, add) });
        let pchg = (!(pf1 == pf0));
        xa_air_opt_h_attach_param_facts(tail(bparams), pm, cons((if al_truthy(&(pchg)) { vec![nm, ty, pf1] } else { p }), acc), (if al_truthy(&(chg)) { chg } else { pchg }))
    }
}

/// Checks whether any reachable predecessor of block `b` has RPO rank >= `b`'s rank (indicating a back-edge).
pub fn xa_air_opt_h_has_backedge_p(preds: Val, brank: Val, rpo_num: Val) -> Val {
    if preds.is_none() {
        None
    } else {
        let pr = xa_air_opt_rn_get(rpo_num, head(preds));
        if ((!pr.is_none()) && (pr >= brank)) {
            true
        } else {
            xa_air_opt_h_has_backedge_p(tail(preds), brank, rpo_num)
        }
    }
}

/// Collects all non-entry, non-handler loop headers that carry block parameters eligible for fact fixpoint.
pub fn xa_air_opt_h_find_lh_bparams(rpo: Val, blocks: Val, preds_m: Val, in_edges_m: Val, rpo_num: Val, acc: Val) -> Val {
    if rpo.is_none() {
        reverse(acc)
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        if ((!(b == 0)) &&
            pairp(xa_air_blk_params(blk)) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))))) &&
            (!al_truthy(&(xa_air_opt_h_has_handler_in_edge_p(in_edges_m.get(b))))) &&
            al_truthy(&(xa_air_opt_h_has_backedge_p(preds_m.get(b), xa_air_opt_rn_get(rpo_num, b), rpo_num)))) {
            xa_air_opt_h_find_lh_bparams(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, cons(b, acc))
        } else {
            xa_air_opt_h_find_lh_bparams(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, acc)
        }
    }
}

/// Fast fact-only instruction scan (no IR mutation) used inside the loop-header parameter fact fixpoint.
pub fn xa_air_opt_h_lh_scan_insts(insts: Val, i: Val, n: Val, fm: Val, cond_m: Val, carcdr_m: Val, pre_fm: Val, has_ce: Val, mv_m: Val) -> Val {
    if (i >= n) {
        vec![fm, cond_m, pre_fm, has_ce, carcdr_m]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let facts0 = xa_air_inst_facts(ins);
        let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
        let is_ce = (has_ce.is_none() && (opstr == "h.catch.enter"));
        let npre = (if al_truthy(&(is_ce)) { fm } else { pre_fm });
        let nce = (if al_truthy(&(has_ce)) { has_ce } else { is_ce });
        if ((opstr == "h.check") && pairp(dsts) && pairp(args) && pairp(tail(args))) {
            let kf = xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(nth(0, args)));
            let nf = (if kf.is_none() { facts0 } else { xa_air_opt_facts_add(facts0, kf) });
            let fm1 = xa_air_opt_fmap_add_list(fm, d0, nf);
            let xop = nth(1, args);
            let fm2 = if (al_eq(xa_air_v_op_tag(xop), sym("var")) && (!kf.is_none())) {
                {
                    let xv = xa_air_v_op_arg1(xop);
                    let fm2a = xa_air_opt_fmap_add(fm1, xv, kf);
                    if al_truthy(&(xa_air_opt_h_facts_non_nil_p(vec![kf]))) {
                        xa_air_opt_h_add_carcdr_parents(xv, carcdr_m, fm2a, 0)
                    } else {
                        fm2a
                    }
                }
            } else {
                fm1
            };
            xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm2, cond_m, carcdr_m, npre, nce, mv_m)
        } else if ((opstr == "h.is") && pairp(dsts) && pairp(args) && pairp(tail(args))) {
            let xop = nth(1, args);
            let nc = if al_eq(xa_air_v_op_tag(xop), sym("var")) {
                map_put(cond_m, d0, vec![sym("is"), xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(xop)])
            } else {
                cond_m
            };
            xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm, nc, carcdr_m, npre, nce, mv_m)
        } else if ((opstr == "h.null?") && pairp(dsts) && pairp(args)) {
            let xop = nth(0, args);
            let nc = if al_eq(xa_air_v_op_tag(xop), sym("var")) {
                map_put(cond_m, d0, vec![sym("null"), xa_air_v_op_arg1(xop)])
            } else {
                cond_m
            };
            xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm, nc, carcdr_m, npre, nce, mv_m)
        } else {
            let single_dst = (pairp(dsts) && tail(dsts).is_none());
            let pf = (if al_truthy(&(single_dst)) { xa_air_opt_h_def_proven_fact(opstr, args) } else { None });
            let nf = (if pf.is_none() { facts0 } else { xa_air_opt_facts_add(facts0, pf) });
            let fm1 = xa_air_opt_h_mv_seed_fm(
                opstr,
                dsts,
                args,
                xa_air_inst_attrs(ins),
                mv_m,
                (if stringp(d0) { xa_air_opt_fmap_add_list(fm, d0, nf) } else { fm })
            );
            let fm2 = if ((opstr == "h.refine") &&
                    stringp(d0) &&
                    pairp(args) &&
                    al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
                xa_air_opt_fmap_add_list(fm1, d0, xa_air_opt_fmap_get(fm1, xa_air_v_op_arg1(head(args))))
            } else {
                fm1
            };
            let fm3 = if (((opstr == "h.car") || (opstr == "h.cdr")) &&
                    pairp(args) &&
                    al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
                    al_truthy(&(xa_air_opt_h_facts_non_nil_p(xa_air_opt_h_op_facts(nth(0, args), fm2))))) {
                {
                    let xv = xa_air_v_op_arg1(nth(0, args));
                    xa_air_opt_h_add_carcdr_parents(xv, carcdr_m, xa_air_opt_fmap_add(fm2, xv, vec!["kind", "pair"]), 0)
                }
            } else {
                fm2
            };
            let ncarcdr = (if (al_truthy(&(single_dst)) &&
                stringp(d0) &&
                ((opstr == "h.car") || (opstr == "h.cdr")) &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) { map_put(carcdr_m, d0, xa_air_v_op_arg1(nth(0, args))) } else { (if (al_truthy(&(single_dst)) &&
                stringp(d0) &&
                (opstr == "h.refine") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { {
                let p = carcdr_m.get(xa_air_v_op_arg1(head(args)));
                if p.is_none() {
                    carcdr_m
                } else {
                    map_put(carcdr_m, d0, p)
                }
            } } else { carcdr_m }) });
            xa_air_opt_h_lh_scan_insts(insts, al_wrap((i + 1)), n, fm3, xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args), ncarcdr, npre, nce, mv_m)
        }
    }
}

/// Single RPO pass of the loop-header fact-only fixpoint computing block exit fact maps.
pub fn xa_air_opt_h_lh_scan_rpo(rpo: Val, blocks: Val, preds_m: Val, in_edges_m: Val, rpo_num: Val, idom: Val, lh_pfacts: Val, exit_m: Val, cond_m: Val, carcdr_m: Val, mv_m: Val) -> Val {
    if rpo.is_none() {
        exit_m
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let bparams = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let in_edges = in_edges_m.get(b);
        let is_handler = al_or(
            xa_air_opt_h_has_handler_in_edge_p(in_edges),
            || xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")
        );
        let rpreds = if ((b == 0) || al_truthy(&(is_handler))) {
            None
        } else {
            xa_air_opt_h_rpreds(preds_m.get(b), rpo_num)
        };
        let all_done = (if rpreds.is_none() { None } else { xa_air_opt_h_all_done_p(rpreds, exit_m) });
        let in_fm = (if (b == 0) { xa_air_opt_h_seed_params(bparams, xa_air_opt_fmap_empty()) } else { (if al_truthy(&(is_handler)) { {
            let epf = xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None);
            let pfm = xa_air_opt_h_apply_edge_pfacts(bparams, epf, xa_air_opt_fmap_empty());
            xa_air_opt_h_seed_params(bparams, pfm)
        } } else { (if (pairp(rpreds) && tail(rpreds).is_none() && al_truthy(&(all_done))) { {
            let p = head(rpreds);
            let pfm = xa_air_opt_h_exit_field(exit_m, p, 0);
            let pfm1 = xa_air_opt_h_branch_edge_fact(al_vec_ref(blocks, p), bname, cond_m, carcdr_m, pfm);
            let epf = if bparams.is_none() {
                HashMap::new()
            } else {
                xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None)
            };
            let pfm2 = (if bparams.is_none() { pfm1 } else { xa_air_opt_h_apply_edge_pfacts(bparams, epf, pfm1) });
            if bparams.is_none() {
                pfm2
            } else {
                xa_air_opt_h_seed_params(bparams, pfm2)
            }
        } } else { (if (pairp(rpreds) && al_truthy(&(all_done))) { {
            let p0 = head(rpreds);
            let fm0 = xa_air_opt_h_exit_field(exit_m, p0, 0);
            let fm1 = xa_air_opt_h_inter_preds_fm(tail(rpreds), exit_m, fm0);
            let epf = if bparams.is_none() {
                HashMap::new()
            } else {
                xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None)
            };
            let fm2 = (if bparams.is_none() { fm1 } else { xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm1) });
            if bparams.is_none() {
                fm2
            } else {
                xa_air_opt_h_seed_params(bparams, fm2)
            }
        } } else { {
            let dh = xa_sb_get(b, idom);
            let dom = (if dh.is_none() { 0 } else { tail(dh) });
            let pfm = xa_air_opt_h_exit_field(exit_m, dom, 3);
            let fm1 = (if (!pfm.is_none()) { pfm } else { xa_air_opt_h_exit_field(exit_m, dom, 0) });
            let fm0 = (if fm1.is_none() { xa_air_opt_fmap_empty() } else { fm1 });
            let lpm = lh_pfacts.get(b);
            let epf = (if (!lpm.is_none()) { lpm } else { (if bparams.is_none() { HashMap::new() } else { xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None) }) });
            let fm2 = (if bparams.is_none() { fm0 } else { xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm0) });
            if bparams.is_none() {
                fm2
            } else {
                xa_air_opt_h_seed_params(bparams, fm2)
            }
        } }) }) }) });
        let sr = xa_air_opt_h_lh_scan_insts(insts, 0, insts.len(), in_fm, cond_m, carcdr_m, None, None, mv_m);
        let efm = nth(0, sr);
        let ncond = nth(1, sr);
        let ncarcdr = nth(4, sr);
        let pre = (if al_truthy(&(nth(3, sr))) { nth(2, sr) } else { None });
        xa_air_opt_h_lh_scan_rpo(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, idom, lh_pfacts, map_put(exit_m, b, vec![efm, None, None, pre]), ncond, ncarcdr, mv_m)
    }
}

/// Filters a block-param fact map down to verifier-valid IR facts for each parameter.
pub fn xa_air_opt_h_filter_pm_loop(bparams: Val, pm: Val, acc: Val) -> Val {
    if bparams.is_none() {
        acc
    } else {
        let nm = xa_air_v_param_name(head(bparams));
        let fl = pm.get(nm);
        let vfl = (if fl.is_none() { None } else { xa_air_opt_h_filter_ir_facts(fl, None) });
        xa_air_opt_h_filter_pm_loop(tail(bparams), pm, (if vfl.is_none() { acc } else { map_put(acc, nm, vfl) }))
    }
}

/// Updates candidate loop-header parameter fact maps from all incoming edges (forward + back-edges).
pub fn xa_air_opt_h_lh_update_all(lhs: Val, blocks: Val, in_edges_m: Val, exit_m: Val, prev_m: Val, out_m: Val, chg: Val) -> Val {
    if lhs.is_none() {
        cons(out_m, chg)
    } else {
        let b = head(lhs);
        let bparams = xa_air_blk_params(al_vec_ref(blocks, b));
        let epf0 = xa_air_opt_h_collect_in_param_facts(in_edges_m.get(b), bparams, exit_m, HashMap::new(), None);
        let epf = xa_air_opt_h_filter_pm_loop(bparams, epf0, HashMap::new());
        let prev = prev_m.get(b);
        let same = ((!prev.is_none()) && (epf == prev));
        xa_air_opt_h_lh_update_all(tail(lhs), blocks, in_edges_m, exit_m, prev_m, map_put(out_m, b, epf), (if al_truthy(&(chg)) { chg } else { (!al_truthy(&(same))) }))
    }
}

/// Bounded monotonically-shrinking fixpoint proving inductive loop-header block-parameter facts.
pub fn xa_air_opt_h_lh_fixpoint(lhs: Val, rpo: Val, blocks: Val, preds_m: Val, in_edges_m: Val, rpo_num: Val, idom: Val, cur_m: Val, rem: Val, mv_m: Val) -> Val {
    if (rem <= 0) {
        HashMap::new()
    } else {
        let exit_m = xa_air_opt_h_lh_scan_rpo(rpo, blocks, preds_m, in_edges_m, rpo_num, idom, cur_m, HashMap::new(), HashMap::new(), HashMap::new(), mv_m);
        let ur = xa_air_opt_h_lh_update_all(lhs, blocks, in_edges_m, exit_m, cur_m, HashMap::new(), None);
        if tail(ur).is_none() {
            head(ur)
        } else {
            xa_air_opt_h_lh_fixpoint(lhs, rpo, blocks, preds_m, in_edges_m, rpo_num, idom, head(ur), al_wrap((rem - 1)), mv_m)
        }
    }
}

/// Checks whether any incoming CFG edge to a block is an exception-handler edge.
pub fn xa_air_opt_h_has_handler_in_edge_p(in_edges: Val) -> Val {
    if in_edges.is_none() {
        None
    } else if al_truthy(&(nth(2, head(in_edges)))) {
        true
    } else {
        xa_air_opt_h_has_handler_in_edge_p(tail(in_edges))
    }
}

/// Tests whether the edge from processed predecessor `p` into block `bname` can be taken: `live-m` maps a block whose
/// `br` condition this fact pass folded to its only live successor's name, and a block entered only over dead edges to
/// 'none (all its out-edges are dead).
pub fn xa_air_opt_h_edge_live_p(p: Val, live_m: Val, bname: Val) -> Val {
    let lv = live_m.get(p);
    (lv.is_none() || (stringp(lv) && (lv == bname)))
}

/// Keeps the predecessors in `ps` whose edge into block `bname` can still be taken (xa-air-opt-h-edge-live-p).
pub fn xa_air_opt_h_live_preds(ps: Val, live_m: Val, bname: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_live_preds(tail(ps), live_m, bname, if al_truthy(&(xa_air_opt_h_edge_live_p(head(ps), live_m, bname))) {
            cons(head(ps), acc)
        } else {
            acc
        })
    }
}

/// Keeps the incoming edges `(pred args handler-p)` of block `bname` that can still be taken.
pub fn xa_air_opt_h_live_in_edges(eds: Val, live_m: Val, bname: Val, acc: Val) -> Val {
    if eds.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_live_in_edges(tail(eds), live_m, bname, if al_truthy(&(xa_air_opt_h_edge_live_p(head(head(eds)), live_m, bname))) {
            cons(head(eds), acc)
        } else {
            acc
        })
    }
}

/// Name of the only successor a two-way `br` can take once the fact pass folded its condition (('k truth) in
/// cond-m), or nil while both edges stay live.
pub fn xa_air_opt_h_decided_succ(term: Val, cond_m: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        let targs = xa_air_term_args(term);
        let c_op = nth(0, targs);
        let t_ref = nth(1, targs);
        let f_ref = nth(2, targs);
        if (al_eq(xa_air_v_op_tag(c_op), sym("var")) &&
            al_eq(xa_air_v_op_tag(t_ref), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(f_ref), sym("blk-ref")) &&
            (!(xa_air_v_op_arg1(t_ref) == xa_air_v_op_arg1(f_ref)))) {
            let ci = cond_m.get(xa_air_v_op_arg1(c_op));
            if (!(pairp(ci) && al_eq(head(ci), sym("k")))) {
                None
            } else if al_truthy(&(nth(1, ci))) {
                xa_air_v_op_arg1(t_ref)
            } else {
                xa_air_v_op_arg1(f_ref)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Drives AIR-H forward fact propagation in RPO order, joining predecessors, isolating catch handlers,
/// and falling back to pre-catch immediate-dominator facts at loop headers. Value, parameter and fixnum facts join
/// only predecessors whose edge is live (`live-m`), so a cascade of joins left with one live edge folds in one walk;
/// reusable check results still intersect every CFG predecessor, as they must dominate until cfold drops dead edges.
/// A single snapshot per block contains exit facts, checks, integer metadata and the optional pre-catch state.
// local
// !unique: blks_m: !map
fn xa_air_opt_h_facts_rpo_loop(rpo: Val, blocks: Vec<Val>, preds_m: Val, in_edges_m: Val, rpo_num: Val, idom: Val, lh_pfacts: Val, exit_m: Val, cond_m: Val, carcdr_m: Val, subst: Val, blks_m: HashMap<Val, Val>, live_m: Val, mv_m: Val) -> Val {
    if rpo.is_none() {
        vec![subst, blks_m]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let bparams0 = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let term0 = xa_air_blk_term(blk);
        let battrs = xa_air_blk_attrs(blk);
        let lpm = (if lh_pfacts.is_none() { None } else { lh_pfacts.get(b) });
        let ap = if (lpm.is_none() || bparams0.is_none()) {
            cons(bparams0, None)
        } else {
            xa_air_opt_h_attach_param_facts(bparams0, lpm, None, None)
        };
        let bparams = head(ap);
        let pchg = tail(ap);
        let in_edges0 = in_edges_m.get(b);
        let is_handler = al_or(
            xa_air_opt_h_has_handler_in_edge_p(in_edges0),
            || xa_air_opt_tags_has_p(battrs, "handler")
        );
        let rpreds = if ((b == 0) || al_truthy(&(is_handler))) {
            None
        } else {
            xa_air_opt_h_rpreds(preds_m.get(b), rpo_num)
        };
        let all_done = (if rpreds.is_none() { None } else { xa_air_opt_h_all_done_p(rpreds, exit_m) });
        let lpreds = if (al_truthy(&(all_done)) && (live_m.len() > 0)) {
            xa_air_opt_h_live_preds(rpreds, live_m, bname, None)
        } else {
            rpreds
        };
        let dead_p = (if al_truthy(&(all_done)) { lpreds.is_none() } else { None });
        let fpreds = (if (al_truthy(&(dead_p)) || al_eq(lpreds, rpreds)) { rpreds } else { (if (xa_list_len(lpreds) == xa_list_len(rpreds)) { rpreds } else { lpreds }) });
        let in_edges = if al_eq(fpreds, rpreds) {
            in_edges0
        } else {
            xa_air_opt_h_live_in_edges(in_edges0, live_m, bname, None)
        };
        let in_meta = (if ((b == 0) || al_truthy(&(is_handler))) { cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty()) } else { (if (pairp(fpreds) && tail(fpreds).is_none() && al_truthy(&(all_done))) { {
            let pm = xa_air_opt_h_exit_field(exit_m, head(fpreds), 2);
            if pm.is_none() {
                cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty())
            } else {
                pm
            }
        } } else { (if (pairp(fpreds) && al_truthy(&(all_done))) { {
            let pm0 = xa_air_opt_h_exit_field(exit_m, head(fpreds), 2);
            if pm0.is_none() {
                cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty())
            } else {
                xa_air_opt_h_inter_preds_meta(tail(fpreds), exit_m, pm0)
            }
        } } else { cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty()) }) }) });
        let in_res = (if (b == 0) { cons(xa_air_opt_h_seed_params(bparams, xa_air_opt_fmap_empty()), xa_air_opt_fmap_empty()) } else { (if al_truthy(&(is_handler)) { {
            let epf = xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None);
            let pfm = xa_air_opt_h_apply_edge_pfacts(bparams, epf, xa_air_opt_fmap_empty());
            cons(xa_air_opt_h_seed_params(bparams, pfm), xa_air_opt_fmap_empty())
        } } else { (if (pairp(fpreds) && tail(fpreds).is_none() && al_truthy(&(all_done))) { {
            let p = head(fpreds);
            let pfm = xa_air_opt_h_exit_field(exit_m, p, 0);
            let pchk = if tail(rpreds).is_none() {
                xa_air_opt_h_exit_field(exit_m, p, 1)
            } else {
                xa_air_opt_h_inter_preds_chk(tail(rpreds), exit_m, xa_air_opt_h_exit_field(exit_m, head(rpreds), 1))
            };
            let pfm1 = xa_air_opt_h_branch_edge_fact(al_vec_ref(blocks, p), bname, cond_m, carcdr_m, pfm);
            let epf = if bparams.is_none() {
                HashMap::new()
            } else {
                xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None)
            };
            let pfm2 = (if bparams.is_none() { pfm1 } else { xa_air_opt_h_apply_edge_pfacts(bparams, epf, pfm1) });
            cons((if bparams.is_none() { pfm2 } else { xa_air_opt_h_seed_params(bparams, pfm2) }), pchk)
        } } else { (if (pairp(fpreds) && al_truthy(&(all_done))) { {
            let p0 = head(fpreds);
            let fm0 = xa_air_opt_h_exit_field(exit_m, p0, 0);
            let fm1 = xa_air_opt_h_inter_preds_fm(tail(fpreds), exit_m, fm0);
            let ck1 = xa_air_opt_h_inter_preds_chk(tail(rpreds), exit_m, xa_air_opt_h_exit_field(exit_m, head(rpreds), 1));
            let epf = if bparams.is_none() {
                HashMap::new()
            } else {
                xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, HashMap::new(), None)
            };
            let fm2 = (if bparams.is_none() { fm1 } else { xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm1) });
            cons((if bparams.is_none() { fm2 } else { xa_air_opt_h_seed_params(bparams, fm2) }), ck1)
        } } else { {
            let dh = xa_sb_get(b, idom);
            let dom = (if dh.is_none() { 0 } else { tail(dh) });
            let snapshot = exit_m.get(dom);
            let fm1 = (if snapshot.is_none() { None } else { al_or(snapshot[3], || snapshot[0]) });
            let ck1 = (if snapshot.is_none() { None } else { al_or(snapshot[4], || snapshot[1]) });
            let fm0 = (if fm1.is_none() { xa_air_opt_fmap_empty() } else { fm1 });
            let ck0 = (if ck1.is_none() { xa_air_opt_fmap_empty() } else { ck1 });
            cons((if bparams.is_none() { fm0 } else { xa_air_opt_h_seed_params(bparams, fm0) }), ck0)
        } }) }) }) });
        let ir = xa_air_opt_h_facts_insts(insts, 0, insts.len(), head(in_res), tail(in_res), cond_m, carcdr_m, head(in_meta), tail(in_meta), subst, None, None, None, None, None, mv_m);
        let ninsts = head(ir);
        let ir1 = tail(ir);
        let efm = head(ir1);
        let ir2 = tail(ir1);
        let echk = head(ir2);
        let ir3 = tail(ir2);
        let ncond = head(ir3);
        let ir4 = tail(ir3);
        let ecint = head(ir4);
        let ir5 = tail(ir4);
        let eshr1 = head(ir5);
        let ir6 = tail(ir5);
        let nsubst = head(ir6);
        let ir7 = tail(ir6);
        let ichg = head(ir7);
        let ir8 = tail(ir7);
        let ir9 = tail(ir8);
        let ir10 = tail(ir9);
        let has_ce = head(ir10);
        let ncarcdr = head(tail(ir10));
        let nterm = xa_air_opt_subst_term(term0, nsubst);
        let bchg = if al_truthy(&(pchg)) {
            pchg
        } else {
            (if al_truthy(&(ichg)) { ichg } else { (!(al_eq(nterm, term0))) })
        };
        let nlive = if al_truthy(&(dead_p)) {
            map_put(live_m, b, sym("none"))
        } else {
            {
                let ls = xa_air_opt_h_decided_succ(nterm, ncond);
                if ls.is_none() {
                    live_m
                } else {
                    map_put(live_m, b, ls)
                }
            }
        };
        xa_air_opt_h_facts_rpo_loop(tail(rpo), blocks, preds_m, in_edges_m, rpo_num, idom, lh_pfacts, map_put(exit_m, b, vec![
            efm,
            echk,
            cons(ecint, eshr1),
            (if al_truthy(&(has_ce)) { head(ir8) } else { None }),
            (if al_truthy(&(has_ce)) { head(ir9) } else { None })
        ]), ncond, ncarcdr, nsubst, if al_truthy(&(bchg)) {
            map_put(blks_m, b, xa_air_mk_blk(b, bname, bparams, ninsts, nterm, battrs))
        } else {
            blks_m
        }, nlive, mv_m)
    }
}

/// Overlays a sparse map of modified blocks onto the original block vector to build the updated vector.
pub fn xa_air_opt_h_merge_blks(blocks: Val, b: Val, nb: Val, blks_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let nb1 = blks_m.get(b);
        xa_air_opt_h_merge_blks(blocks, al_wrap((b + 1)), nb, blks_m, cons((if nb1.is_none() { al_vec_ref(blocks, b) } else { nb1 }), acc))
    }
}

/// Builds succs, preds, and in-edges for AIR-H facts using in-place `!map`s, skipping instruction scans without handlers.
// !unique: succs_m: !map, preds_m: !map, in_edges_m: !map
pub fn xa_air_opt_h_cfg_loop(blocks: Val, b: Val, nb: Val, blkidx: Val, has_hnd: Val, succs_m: HashMap<Val, Val>, preds_m: HashMap<Val, Val>, in_edges_m: HashMap<Val, Val>) -> Val {
    if (b >= nb) {
        vec![succs_m, preds_m, in_edges_m]
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let alledges = if al_truthy(&(has_hnd)) {
            {
                let insts = xa_air_blk_insts(blk);
                let cres = xa_air_v_catch_edges_insts(insts, 0, insts.len(), blkidx, None, HashMap::new());
                xa_append_fast(tedges, head(cres))
            }
        } else {
            tedges
        };
        let succs = xa_air_v_edges_to_succs(alledges, None);
        xa_air_opt_h_cfg_loop(blocks, al_wrap((b + 1)), nb, blkidx, has_hnd, map_put(succs_m, b, succs), xa_air_opt_add_preds_u(b, succs, preds_m), xa_air_opt_add_in_edges_u(b, alledges, in_edges_m))
    }
}

/// Checks in O(B) whether any reachable block has a backedge (predecessor with RPO rank >= block's rank).
pub fn xa_air_opt_h_any_backedge_p(rpo: Val, preds_m: Val, rpo_num: Val) -> Val {
    if rpo.is_none() {
        None
    } else {
        let b = head(rpo);
        if al_truthy(&(xa_air_opt_h_has_backedge_p(preds_m.get(b), xa_air_opt_rn_get(rpo_num, b), rpo_num))) {
            true
        } else {
            xa_air_opt_h_any_backedge_p(tail(rpo), preds_m, rpo_num)
        }
    }
}

/// Single-block AIR-H needs intra-block facts and substitutions but no predecessor or exit-state tables.
// local
fn xa_air_opt_h_facts_one(blocks: Val, mv_m: Val) -> Val {
    let blk = blocks[0];
    let params = xa_air_blk_params(blk);
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let rr = cons(vec![0], map_put(HashMap::new(), 0, 0));
    let ir = xa_air_opt_h_facts_insts(insts, 0, insts.len(), xa_air_opt_h_seed_params(params, xa_air_opt_fmap_empty()), xa_air_opt_fmap_empty(), HashMap::new(), HashMap::new(), xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty(), HashMap::new(), None, None, None, None, None, mv_m);
    let nt = xa_air_opt_subst_term(term, nth(6, ir));
    if (al_truthy(&(nth(7, ir))) || (!(al_eq(term, nt)))) {
        vec![
            vec![xa_air_mk_blk(0, xa_air_blk_name(blk), params, head(ir), nt, xa_air_blk_attrs(blk))],
            true,
            rr
        ]
    } else {
        vec![blocks, None, rr]
    }
}

/// Executes AIR-H fact propagation and guard elimination with optional multi-value return-slot facts `mv-m`.
pub fn xa_air_opt_h_facts_with_rpo_mv(blocks: Val, blkidx: Val, mv_m: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 0) {
        vec![blocks, None, None]
    } else if (nb == 1) {
        xa_air_opt_h_facts_one(blocks, mv_m)
    } else {
        xa_air_opt_h_facts_multi(blocks, blkidx, nb, mv_m)
    }
}

/// Executes AIR-H fact propagation and guard elimination over a block vector and applies deferred substs.
pub fn xa_air_opt_h_facts_with_rpo(blocks: Val, blkidx: Val) -> Val {
    xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, None)
}

/// Propagate facts where multiple blocks can contribute incoming facts or exceptional edges.
// local
fn xa_air_opt_h_facts_multi(blocks: Val, blkidx: Val, nb: i64, mv_m: Val) -> Val {
    let has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb);
    let hcfg = xa_air_opt_h_cfg_loop(blocks, 0, nb, blkidx, has_hnd, HashMap::new(), HashMap::new(), HashMap::new());
    let rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, nth(0, hcfg));
    let rpo_num = xa_air_opt_rpo_rank(rpo, nb);
    let rpo_pair = cons(rpo, rpo_num);
    let preds_m = nth(1, hcfg);
    let in_edges_m = nth(2, hcfg);
    let has_loop = xa_air_opt_h_any_backedge_p(rpo, preds_m, rpo_num);
    let idom = if al_truthy(&(has_loop)) {
        if i64_vecp(rpo_num) {
            xa_air_opt_idom_dense(rpo, preds_m, nb, rpo_num)
        } else {
            xa_air_v_compute_idom_loop(
                rpo,
                preds_m,
                map_put(HashMap::new(), 0, 0),
                xa_air_opt_rn_map(rpo, rpo_num)
            )
        }
    } else {
        HashMap::new()
    };
    let lhs = if al_truthy(&(has_loop)) {
        xa_air_opt_h_find_lh_bparams(rpo, blocks, preds_m, in_edges_m, rpo_num, None)
    } else {
        None
    };
    let lh_pfacts = if lhs.is_none() {
        None
    } else {
        xa_air_opt_h_lh_fixpoint(lhs, rpo, blocks, preds_m, in_edges_m, rpo_num, idom, HashMap::new(), 3, mv_m)
    };
    let all_vis = (xa_air_opt_rn_count(rpo_num) == nb);
    let res = xa_air_opt_h_facts_rpo_loop(rpo, blocks, preds_m, in_edges_m, (if al_truthy(&(all_vis)) { None } else { rpo_num }), idom, lh_pfacts, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), mv_m);
    let subst = nth(0, res);
    let blks_m = nth(1, res);
    let changed = (blks_m.len() > 0);
    let has_subst = (subst.len() > 0);
    if (al_truthy(&(changed)) || al_truthy(&(has_subst))) {
        let next = if al_truthy(&(changed)) {
            xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None)
        } else {
            blocks
        };
        vec![
            if ((!al_truthy(&(has_subst))) || al_truthy(&(all_vis))) {
                next
            } else {
                xa_air_opt_apply_subst_blks(next, 0, nb, subst, None)
            },
            true,
            rpo_pair
        ]
    } else {
        vec![blocks, None, rpo_pair]
    }
}

/// Runs AIR-H fact propagation over raw block arrays and returns `(blocks . changed-p)`.
pub fn xa_air_opt_h_facts_core(blocks: Val, blkidx: Val) -> Val {
    let r = xa_air_opt_h_facts_with_rpo(blocks, blkidx);
    cons(nth(0, r), nth(1, r))
}

/// Standalone AIR-H fact-propagation and redundant-check elimination pass on a function.
pub fn xa_air_opt_h_facts(fn_: Val) -> Val {
    let r = xa_air_opt_h_facts_core(xa_air_fn_blocks(fn_), xa_air_fn_blkidx(fn_));
    if tail(r).is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, head(r))
    }
}

/// H-level Constant Folding & Branch Simplification
/// Resolves an AIR-H operand to a tagged constant (nil, case-folded sym, or 61-bit fix) from immediates or cval-m.
pub fn xa_air_opt_h_resolve_cval(opnd: Val, cval_m: Val) -> Val {
    if (!pairp(opnd)) {
        None
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("imm-nil")) {
            cons(None, None)
        } else if al_eq(tag, sym("imm-t")) {
            cons(sym("sym"), "t")
        } else if al_eq(tag, sym("imm-sym")) {
            cons(sym("sym"), string_downcase((nth(1, opnd)).to_string()))
        } else if al_eq(tag, sym("imm-i")) {
            let n = nth(1, opnd);
            if al_truthy(&(xa_air_l_fixnum_fits(n))) {
                cons(sym("fix"), n)
            } else {
                None
            }
        } else if al_eq(tag, sym("var")) {
            cval_m.get(nth(1, opnd))
        } else if al_eq(tag, sym("imm-data")) {
            let literals = cval_m.get(sym("literal-vecs"));
            let v = (if literals.is_none() { None } else { literals.get((nth(1, opnd)).to_string()) });
            if v.is_none() {
                None
            } else {
                cons(sym("vec"), v)
            }
        } else {
            None
        }
    }
}

/// Evaluates h.eq statically for identical SSA vars or resolved constants (folding t with sym t, case-insensitive).
pub fn xa_air_opt_h_eval_eq(a_op: Val, b_op: Val, cval_m: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a_op), sym("var")) &&
        al_eq(xa_air_v_op_tag(b_op), sym("var")) &&
        (xa_air_v_op_arg1(a_op) == xa_air_v_op_arg1(b_op))) {
        cons(true, true)
    } else {
        let ca = xa_air_opt_h_resolve_cval(a_op, cval_m);
        let cb = xa_air_opt_h_resolve_cval(b_op, cval_m);
        if (ca.is_none() || cb.is_none()) {
            None
        } else {
            let ta = head(ca);
            let tb = head(cb);
            if (!(al_eq(ta, tb))) {
                cons(true, None)
            } else if (al_eq(ta, None) || al_eq(ta, true)) {
                cons(true, true)
            } else if al_eq(ta, sym("sym")) {
                cons(true, (tail(ca) == tail(cb)))
            } else if al_eq(ta, sym("fix")) {
                cons(true, (tail(ca) == tail(cb)))
            } else {
                None
            }
        }
    }
}

/// Constant-folds wrapping fixnum binary ops (h.fx.*), leaving division or modulo by zero unfolded.
pub fn xa_air_opt_h_eval_fx_bin(opstr: Val, a: Val, b: Val) -> Val {
    if (opstr == "h.fx.add") {
        cons(true, al_wrap((a + b)))
    } else if (opstr == "h.fx.sub") {
        cons(true, al_wrap((a - b)))
    } else if (opstr == "h.fx.mul") {
        cons(true, al_wrap((a * b)))
    } else if (opstr == "h.fx.and") {
        cons(true, (a & b))
    } else if (opstr == "h.fx.or") {
        cons(true, (a | b))
    } else if (opstr == "h.fx.xor") {
        cons(true, (a ^ b))
    } else if (opstr == "h.fx.shl") {
        cons(true, al_wrap((a << (b & 63))))
    } else if (opstr == "h.fx.shr") {
        cons(true, (a >> (b & 63)))
    } else if ((opstr == "h.fx.div") && (!(b == 0))) {
        cons(true, al_wrap(al_div(a, b)))
    } else if ((opstr == "h.fx.mod") && (!(b == 0))) {
        cons(true, al_mod(a, b))
    } else {
        None
    }
}

/// Constant-folds fixnum and generic numeric comparisons on two known fixnums.
pub fn xa_air_opt_h_eval_fx_cmp(opstr: Val, a: Val, b: Val) -> Val {
    if ((opstr == "h.fx.eq") || (opstr == "h.num.eq")) {
        cons(true, (a == b))
    } else if ((opstr == "h.fx.lt") || (opstr == "h.lt")) {
        cons(true, (a < b))
    } else if ((opstr == "h.fx.le") || (opstr == "h.le")) {
        cons(true, (a <= b))
    } else if ((opstr == "h.fx.gt") || (opstr == "h.gt")) {
        cons(true, (a > b))
    } else if ((opstr == "h.fx.ge") || (opstr == "h.ge")) {
        cons(true, (a >= b))
    } else {
        None
    }
}

/// Constant-folds generic h.add/h.sub/h.mul on two fixnums only when the exact result fits in 61 bits
/// so BigInt-promoting arithmetic is never mis-folded.
pub fn xa_air_opt_h_eval_gen_arith(opstr: Val, a: Val, b: Val) -> Val {
    let r = (if (opstr == "h.add") { (a + b) } else { (if (opstr == "h.sub") { (a - b) } else { (if (opstr == "h.mul") { (a * b) } else { None }) }) });
    if (numberp(r) && al_truthy(&(xa_air_l_fixnum_fits(r)))) {
        cons(true, r)
    } else {
        None
    }
}

/// Evaluates safe scalar projections of a boxed static vector, preserving errors on other operands.
pub fn xa_air_opt_h_cfold_vec_read(op: Val, args: Val, cval_m: Val) -> Val {
    let a = xa_air_opt_h_resolve_cval(head(args), cval_m);
    if (!(al_eq(head(a), sym("vec")))) {
        None
    } else {
        let v = tail(a);
        let n = v.len();
        if (op == "h.vec.len") {
            cons(sym("fix"), n)
        } else {
            let idx = xa_air_opt_h_resolve_cval(nth(1, args), cval_m);
            let i = tail(idx);
            if (al_eq(head(idx), sym("fix")) && (i >= 0) && (i < n)) {
                let e = al_vec_ref(v, i);
                if (numberp(e) && (!f64p(e)) && al_truthy(&(xa_air_l_fixnum_fits(e)))) {
                    cons(sym("fix"), e)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Intra-block AIR-H constant folding for immutable vector reads, predicates, and scalar arithmetic.
pub fn xa_air_opt_h_cfold_insts(insts: Val, i: Val, n: Val, cval_m: Val, cb1_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), cval_m, cb1_m, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins);
        let args = xa_air_inst_args(ins);
        let facts = xa_air_inst_facts(ins);
        let src = xa_air_inst_src(ins);
        let attrs = xa_air_inst_attrs(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
        if ((opstr == "h.const") && stringp(d0) && pairp(args)) {
            let cv = xa_air_opt_h_resolve_cval(nth(0, args), cval_m);
            xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, (if cv.is_none() { cval_m } else { map_put(cval_m, d0, cv) }), cb1_m, cons(ins, acc), chg)
        } else if ((opstr == "h.refine") && stringp(d0) && pairp(args)) {
            let cv = xa_air_opt_h_resolve_cval(head(args), cval_m);
            if (pairp(cv) &&
                al_eq(head(cv), sym("fix")) &&
                attrs.is_none() &&
                al_truthy(&(xa_air_opt_h_refine_prefix_ok_p(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv))))) {
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv), cb1_m, cons(
                    xa_air_mk_inst(dsts, "h.const", vec![vec![sym("imm-i"), tail(cv)]], vec!["fix"], src, None),
                    acc
                ), true)
            } else {
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, (if (!cv.is_none()) { map_put(cval_m, d0, cv) } else { cval_m }), cb1_m, cons(ins, acc), chg)
            }
        } else if (stringp(d0) && pairp(args) && ((opstr == "h.vec.len") || (opstr == "h.vec.ref"))) {
            let cv = xa_air_opt_h_cfold_vec_read(opstr, args, cval_m);
            if cv.is_none() {
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            } else {
                let ni = xa_air_mk_inst(dsts, "h.const", vec![vec![sym("imm-i"), tail(cv)]], vec!["fix"], src, None);
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv), cb1_m, cons(ni, acc), true)
            }
        } else if ((opstr == "h.is") &&
            stringp(d0) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")) &&
            (xa_air_v_op_arg1(head(args)) == "vec") &&
            al_eq(head(xa_air_opt_h_resolve_cval(nth(1, args), cval_m)), sym("vec"))) {
            let ni = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, true);
            xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, sym("true")), cons(ni, acc), true)
        } else if ((opstr == "h.null?") && stringp(d0) && pairp(args)) {
            let ca = xa_air_opt_h_resolve_cval(nth(0, args), cval_m);
            if ca.is_none() {
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            } else {
                let truth = al_eq(head(ca), None);
                let nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth);
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, (if al_truthy(&(truth)) { sym("true") } else { sym("false") })), cons(nins, acc), true)
            }
        } else if (((opstr == "h.eq") || (opstr == "h.ne")) && stringp(d0) && pairp(args) && pairp(tail(args))) {
            let er = xa_air_opt_h_eval_eq(nth(0, args), nth(1, args), cval_m);
            if er.is_none() {
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            } else {
                let truth = (if (opstr == "h.eq") { tail(er) } else { (!al_truthy(&(tail(er)))) });
                let nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth);
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, (if al_truthy(&(truth)) { sym("true") } else { sym("false") })), cons(nins, acc), true)
            }
        } else if (stringp(d0) && pairp(args) && pairp(tail(args))) {
            let ca = xa_air_opt_h_resolve_cval(nth(0, args), cval_m);
            if ((!ca.is_none()) && al_eq(head(ca), sym("fix"))) {
                let cb = xa_air_opt_h_resolve_cval(nth(1, args), cval_m);
                if ((!cb.is_none()) && al_eq(head(cb), sym("fix"))) {
                    let av = tail(ca);
                    let bv = tail(cb);
                    let fxr = xa_air_opt_h_eval_fx_bin(opstr, av, bv);
                    let gar = (if fxr.is_none() { xa_air_opt_h_eval_gen_arith(opstr, av, bv) } else { fxr });
                    if (!gar.is_none()) {
                        let rv = xa_air_opt_fx_wrap(tail(gar));
                        let nf = xa_air_opt_facts_add(xa_air_opt_facts_del_unique(facts), "fix");
                        let nins = xa_air_mk_inst(dsts, "h.const", vec![vec![sym("imm-i"), rv]], nf, src, attrs);
                        xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cons(sym("fix"), rv)), cb1_m, cons(nins, acc), true)
                    } else {
                        let cmpr = xa_air_opt_h_eval_fx_cmp(opstr, av, bv);
                        if cmpr.is_none() {
                            xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
                        } else {
                            let truth = tail(cmpr);
                            let nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth);
                            xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, map_put(cb1_m, d0, (if al_truthy(&(truth)) { sym("true") } else { sym("false") })), cons(nins, acc), true)
                        }
                    }
                } else {
                    xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
                }
            } else {
                xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
            }
        } else {
            xa_air_opt_h_cfold_insts(insts, al_wrap((i + 1)), n, cval_m, cb1_m, cons(ins, acc), chg)
        }
    }
}

/// Strips "unique" and "young" ownership facts when folding a defining instruction into a constant.
pub fn xa_air_opt_facts_del_unique(facts: Val) -> Val {
    xa_air_opt_attrs_del_loop(xa_air_opt_attrs_del_loop(facts, "unique", None), "young", None)
}

/// Rewrites a conditional br terminator into an unconditional jump when its b1 condition is statically known.
pub fn xa_air_opt_cfold_term(term: Val, cb1_m: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        let args = xa_air_term_args(term);
        let c_op = nth(0, args);
        if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
            let cv = cb1_m.get(xa_air_v_op_arg1(c_op));
            if cv.is_none() {
                term
            } else {
                let tgt = (if al_eq(cv, sym("true")) { nth(1, args) } else { nth(2, args) });
                xa_air_mk_term("jump", vec![tgt], xa_air_term_src(term), xa_air_term_attrs(term))
            }
        } else {
            term
        }
    } else {
        term
    }
}

/// Runs AIR-H constant folding and branch simplification across blocks in RPO order.
pub fn xa_air_opt_h_cfold_rpo_loop(rpo: Val, blocks: Val, cval_m: Val, cb1_m: Val, blks_m: Val) -> Val {
    if rpo.is_none() {
        blks_m
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_opt_h_cfold_insts(insts, 0, insts.len(), cval_m, cb1_m, None, None);
        let ncval = nth(1, ir);
        let ncb1 = nth(2, ir);
        let ichg = nth(3, ir);
        let term0 = xa_air_blk_term(blk);
        let nterm = xa_air_opt_cfold_term(term0, ncb1);
        let bchg = (if al_truthy(&(ichg)) { ichg } else { (!(al_eq(nterm, term0))) });
        let nblks_m = if al_truthy(&(bchg)) {
            map_put(blks_m, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                nterm,
                xa_air_blk_attrs(blk)
            ))
        } else {
            blks_m
        };
        xa_air_opt_h_cfold_rpo_loop(tail(rpo), blocks, ncval, ncb1, nblks_m)
    }
}

/// Executes AIR-H constant folding and branch simplification on a block vector and merges modified blocks.
pub fn xa_air_opt_h_cfold_with_rpo(blocks: Val, blkidx: Val, rpo_opt: Val, literals: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 0) {
        cons(blocks, None)
    } else {
        let rpo = (if (nb == 1) { vec![0] } else { (if (!rpo_opt.is_none()) { rpo_opt } else { head(xa_air_opt_blks_rpo(blocks, blkidx)) }) });
        let cvals = if literals.is_none() {
            HashMap::new()
        } else {
            map_put(HashMap::new(), sym("literal-vecs"), literals)
        };
        let blks_m = xa_air_opt_h_cfold_rpo_loop(rpo, blocks, cvals, HashMap::new(), HashMap::new());
        if (blks_m.len() == 0) {
            cons(blocks, None)
        } else {
            cons(xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None), true)
        }
    }
}

/// Runs AIR-H constant folding and branch simplification without a cached RPO, returning `(blocks . changed-p)`.
pub fn xa_air_opt_h_cfold_core(blocks: Val, blkidx: Val) -> Val {
    xa_air_opt_h_cfold_with_rpo(blocks, blkidx, None, None)
}

/// Standalone AIR-H constant-folding and branch-simplification pass on a function.
pub fn xa_air_opt_h_cfold(fn_: Val) -> Val {
    let r = xa_air_opt_h_cfold_core(xa_air_fn_blocks(fn_), xa_air_fn_blkidx(fn_));
    if tail(r).is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, head(r))
    }
}

/// H-level DCE & unreachable block pruning
/// Prunes CFG-unreachable blocks and runs reverse-RPO effect-safe DCE on an AIR-H function.
pub fn xa_air_opt_h_dce(fn_: Val) -> Val {
    xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(fn_))
}

/// Bounded Leaf Inliner at AIR-H
/// True when `fn` carries a wproof-pinned or finalized attribute that inlining must never inline or mutate.
// local
fn xa_air_opt_h_inline_pinned_p(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    al_or(
        xa_air_v_has_attr_p(attrs, "wproof"),
        || al_or(
            xa_air_v_has_attr_p(attrs, "wproof-body"),
            || al_or(xa_air_v_has_attr_p(attrs, "wproof-calls"), || xa_air_v_has_attr_p(attrs, "h-final"))
        )
    )
}

/// Rejects AIR-H candidates with instrumentation, special entry/wproof ABI, or dynamic return arity.
pub fn xa_air_opt_h_inline_fn_forbidden_attr_p(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    al_or(
        xa_air_v_has_attr_p(attrs, "noinline"),
        || al_or(
            xa_air_v_has_attr_p(attrs, "entry"),
            || al_or(
                xa_air_v_has_attr_p(attrs, "noguard"),
                || al_or(
                    xa_air_v_has_attr_p(attrs, "prof-fid"),
                    || al_or(
                        xa_air_v_has_attr_p(attrs, "trace"),
                        || al_or(
                            xa_air_v_has_attr_p(attrs, "noreturn"),
                            || al_or(xa_air_v_has_attr_p(attrs, "var-results"), || xa_air_opt_h_inline_pinned_p(fn_))
                        )
                    )
                )
            )
        )
    )
}

/// Checks whether any destination SSA value carries the "unique" FBIP ownership fact (blocking inlining).
pub fn xa_air_opt_h_inline_dsts_unique_p(dsts: Val, valtbl: Val) -> Val {
    if dsts.is_none() {
        None
    } else if al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_dst_name(head(dsts)), valtbl), "unique"))) {
        true
    } else {
        xa_air_opt_h_inline_dsts_unique_p(tail(dsts), valtbl)
    }
}

/// Verifies that none of a candidate callee's parameters carry "unique" ownership facts.
pub fn xa_air_opt_h_inline_params_ok_p(params: Val, valtbl: Val) -> Val {
    if params.is_none() {
        true
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        if (al_truthy(&(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "unique"))) ||
            al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(nm, valtbl), "unique")))) {
            None
        } else {
            xa_air_opt_h_inline_params_ok_p(tail(params), valtbl)
        }
    }
}

/// Ensures every imm-data operand in a candidate callee references immutable data (vector literals; boxed f64 if `rt-ok`).
pub fn xa_air_opt_h_inline_data_ok_p(args: Val, data_kinds: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let a = head(args);
        if al_eq(xa_air_v_op_tag(a), sym("imm-data")) {
            let dk = data_kinds.get(xa_air_v_op_arg1(a).to_string());
            if ((dk == "string") ||
                (dk == "symbol") ||
                (dk == "bigint") ||
                (dk == "vec") ||
                ((dk == "f64") && al_truthy(&(data_kinds.get(sym("rt-ok")))))) {
                xa_air_opt_h_inline_data_ok_p(tail(args), data_kinds)
            } else {
                None
            }
        } else {
            xa_air_opt_h_inline_data_ok_p(tail(args), data_kinds)
        }
    }
}

/// Whitelist of non-reentrant, non-allocating leaf runtime routines that only read or write foreign/ffi
/// memory and never capture continuations, inspect caller frames, mutate the sandbox TLS slot or invoke
/// closures. Added so small `!ffi` helpers (streaming parsers, scanners) that call just one of these
/// leaves can be inlined at AIR-H, letting GVN eliminate repeated `rdi` / `sandbox` checks across calls.
pub fn xa_air_opt_h_inline_leaf_rt_p(rt_name: Val) -> Val {
    if (!stringp(rt_name)) {
        None
    } else {
        (
            (rt_name == "rt_ffi_find_json_special") ||
            (
                (rt_name == "rt_ffi_skip_json_ws") ||
                (
                    (rt_name == "rt_ffi_span_eq") ||
                    (
                        (rt_name == "rt_ffi_memeq") ||
                        (
                            (rt_name == "rt_ffi_copy_at") ||
                            (
                                (rt_name == "rt_ffi_memcpy") ||
                                (
                                    (rt_name == "rt_ffi_memset") ||
                                    (
                                        (rt_name == "rt_ffi_read_u8") ||
                                        (
                                            (rt_name == "rt_ffi_write_u8") ||
                                            (
                                                (rt_name == "rt_ffi_read_i64_fx") ||
                                                (
                                                    (rt_name == "rt_ffi_read_i32") ||
                                                    (
                                                        (rt_name == "rt_ffi_read_u32") ||
                                                        (
                                                            (rt_name == "rt_ffi_write_i32") ||
                                                            (
                                                                (rt_name == "rt_ffi_read_u32_be") ||
                                                                (
                                                                    (rt_name == "rt_ffi_write_u32_be") ||
                                                                    (
                                                                        (rt_name == "rt_ffi_read_u64_be") ||
                                                                        (
                                                                            (rt_name == "rt_ffi_write_u64_be") ||
                                                                            (
                                                                                (rt_name == "rt_ffi_write_i64") ||
                                                                                (
                                                                                    (rt_name == "rt_ffi_read_f64") ||
                                                                                    (
                                                                                        (rt_name == "rt_ffi_write_f64") ||
                                                                                        (
                                                                                            (rt_name == "rt_ffi_read_f32") ||
                                                                                            (
                                                                                                (rt_name == "rt_ffi_write_f32") ||
                                                                                                (
                                                                                                    (rt_name == "rt_ffi_f64_dot_ptr") ||
                                                                                                    (
                                                                                                        (rt_name == "rt_ffi_scan_copy_json_str") ||
                                                                                                        (
                                                                                                            (rt_name == "rt_ffi_parse_i64_to") ||
                                                                                                            (
                                                                                                                (rt_name == "rt_ffi_read_leb128_to") ||
                                                                                                                (
                                                                                                                    (rt_name == "rt_ffi_read_zigzag_to") ||
                                                                                                                    (
                                                                                                                        (rt_name == "rt_ffi_read_zigzag_array") ||
                                                                                                                        (
                                                                                                                            (rt_name == "rt_ffi_parse_f64_to") ||
                                                                                                                            (
                                                                                                                                (rt_name == "rt_ffi_write_leb128") ||
                                                                                                                                (
                                                                                                                                    (rt_name == "rt_ffi_write_zigzag") ||
                                                                                                                                    (
                                                                                                                                        (rt_name == "rt_ffi_write_zigzag_from") ||
                                                                                                                                        (
                                                                                                                                            (rt_name == "rt_ffi_write_zigzag_array") ||
                                                                                                                                            ((rt_name == "rt_ffi_write_bytes") || (rt_name == "rt_ffi_write_i64_dec"))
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
}

/// True when a direct `call`/`call.u` inside a candidate acyclic callee is safe to clone during AIR-H inlining.
/// Accepts only a static `imm-sym` target distinct from the enclosing callee name (blocking direct self-recursion
/// expansion; caller-name indirect recursion is already bounded by the 360/200-inst caller growth budget and the
/// 2-pass cap in `xa-air-opt-h-inline-local-fns`). Rejects `ret-guard`/`handler`/`noinline`/`unique`/`caps`/
/// `safepoint` attrs (accepting only absent or `(cap ffi)` matching `xa-air-opt-h-inline-call-rt-ok-p`), `unique`
/// facts, `unique` dsts, and enforces immutable-data args. Enables fast-path / cold-slow-path helper inlining.
/// Under the `keep-frames` data-kinds flag (`xa-air-opt-h-inline-mod`) it accepts none: the callee's frame is live
/// across such a non-tail call, so cloning it would drop that frame from runtime backtraces.
pub fn xa_air_opt_h_inline_dir_call_ok_p(opstr: Val, callee_name: Val, valtbl: Val, data_kinds: Val, args: Val, attrs: Val, facts: Val, dsts: Val) -> Val {
    if data_kinds.get(sym("keep-frames")).is_none() {
        if ((opstr == "call") || (opstr == "call.u")) {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    if (!(xa_air_v_op_arg1(head(args)).to_string() == callee_name)) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noinline"))))) {
                                    if al_truthy(&({
                                            let ca = xa_air_v_get_attr(attrs, "cap");
                                            (ca.is_none() || (tail(ca).to_string() == "ffi"))
                                        })) {
                                        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "caps"))))) {
                                            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))))) {
                                                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "unique"))))) {
                                                    if (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) {
                                                        if (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))))) {
                                                            xa_air_opt_h_inline_data_ok_p(args, data_kinds)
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

/// Zero-alloc pure non-reentrant string/bytes/len runtime leaves safe to clone inside `-O2` multi-value (`mv-rt`) callees.
// local
fn xa_air_opt_h_inline_o2_rt_p(rt_name: Val, data_kinds: Val) -> Val {
    (
        (!data_kinds.get(sym("rt-ok")).is_none()) &&
        (
            (!data_kinds.get(sym("mv-rt")).is_none()) &&
            (
                (rt_name == "rt_b_len") ||
                (
                    (rt_name == "rt_b_string_length") ||
                    (
                        (rt_name == "rt_b_vec_len") ||
                        (
                            (rt_name == "rt_b_i64_vec_len") ||
                            (
                                (rt_name == "rt_b_i32_vec_len") ||
                                (
                                    (rt_name == "rt_b_u8_vec_len") ||
                                    (
                                        (rt_name == "rt_b_f64_vec_len") ||
                                        (
                                            (rt_name == "rt_b_f32_vec_len") ||
                                            (
                                                (rt_name == "rt_b_bytes_find_byte") ||
                                                (
                                                    (rt_name == "rt_b_bytes_find_byte_in") ||
                                                    (
                                                        (rt_name == "rt_b_bytes_skip_ws") ||
                                                        (
                                                            (rt_name == "rt_b_bytes_find_json_special") ||
                                                            (
                                                                (rt_name == "rt_b_bytes_byte") ||
                                                                (
                                                                    (rt_name == "rt_b_bytes_scan_atom") ||
                                                                    (
                                                                        (rt_name == "rt_b_char_code_at") ||
                                                                        ((rt_name == "rt_b_string_eq_at") || (rt_name == "rt_b_string_find"))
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

/// True when a `call.rt` is to a whitelisted leaf runtime safe to clone in an inline (no `unique`/`ret-guard`/
/// `handler`/`caps`/`noinline` attrs, only absent or `(cap ffi)`, no `unique` facts or dsts, immutable data args).
pub fn xa_air_opt_h_inline_call_rt_ok_p(ins: Val, valtbl: Val, data_kinds: Val, args: Val, attrs: Val, facts: Val, dsts: Val) -> Val {
    if pairp(args) {
        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
            if al_truthy(&({
                    let rtn = xa_air_v_op_arg1(head(args)).to_string();
                    al_or(
                        xa_air_opt_sroa_inl_rt_p(rtn, data_kinds),
                        || xa_air_opt_h_inline_o2_rt_p(rtn, data_kinds)
                    )
                })) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noinline"))))) {
                            if al_truthy(&({
                                    let ca = xa_air_v_get_attr(attrs, "cap");
                                    (ca.is_none() || (tail(ca).to_string() == "ffi"))
                                })) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "caps"))))) {
                                    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))))) {
                                        if (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) {
                                            if (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))))) {
                                                xa_air_opt_h_inline_data_ok_p(args, data_kinds)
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

/// Checks whether an instruction is safe to clone during AIR-H inlining. In addition to `h.refine` (allowed
/// only in multi-block DAG callees), `call.rt` to a whitelisted leaf runtime and the canonical
/// `l.tc.load sandbox` / `l.i64.to.ptr` ops emitted inline by `xa-air-l-emit-ffi-scalar` are allowed so
/// small `!ffi` helpers whose body is just `(ffi-* ...)` + `(call.rt rt_ffi_*)` can be inlined under the
/// existing cap-subset, data-immutability, unique-ownership and attribute safety checks.
pub fn xa_air_opt_h_inline_inst_ok_p(ins: Val, valtbl: Val, data_kinds: Val, allow_refine_p: Val, callee_name: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let opstr = op.to_string();
    let info = xa_air_op_info(op);
    if info.is_none() {
        None
    } else {
        let flags = xa_air_v_op_flags(info);
        let attrs = xa_air_inst_attrs(ins);
        let facts = xa_air_inst_facts(ins);
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        if (opstr == "call.rt") {
            xa_air_opt_h_inline_call_rt_ok_p(ins, valtbl, data_kinds, args, attrs, facts, dsts)
        } else if ((opstr == "call") || (opstr == "call.u")) {
            xa_air_opt_h_inline_dir_call_ok_p(opstr, callee_name, valtbl, data_kinds, args, attrs, facts, dsts)
        } else if al_truthy(&(xa_air_v_any_call_op_p(opstr))) {
            None
        } else if (opstr == "h.refine") {
            let a0 = (if pairp(args) { head(args) } else { None });
            let ty0 = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) {
                xa_air_v_op_type(a0, valtbl)
            } else {
                None
            };
            if al_truthy(&(allow_refine_p)) {
                (
                    (!ty0.is_none()) &&
                    (
                        (ty0.to_string() == "val") &&
                        (
                            (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) &&
                            (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))))
                        )
                    )
                )
            } else {
                None
            }
        } else if ((opstr == "h.catch.enter") ||
            (opstr == "h.catch.exit") ||
            (opstr == "h.arena.enter") ||
            (opstr == "h.arena.exit") ||
            (opstr == "h.clo.new") ||
            (opstr == "h.case") ||
            (opstr == "l.alloca") ||
            (opstr == "l.clo.self") ||
            (opstr == "l.sys") ||
            (opstr == "l.tc.store")) {
            None
        } else if (opstr == "l.tc.load") {
            (
                pairp(args) &&
                (
                    pairp(tail(args)) &&
                    (
                        tail(tail(args)).is_none() &&
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
                            (
                                (xa_air_v_op_arg1(head(args)) == "i64") &&
                                (
                                    al_eq(xa_air_v_op_tag(head(tail(args))), sym("imm-sym")) &&
                                    (
                                        (xa_air_v_op_arg1(head(tail(args))) == "sandbox") &&
                                        (
                                            (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) &&
                                            (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } else if (opstr == "l.i64.to.ptr") {
            let ca = xa_air_v_get_attr(attrs, "cap");
            (
                (!ca.is_none()) &&
                (
                    (tail(ca).to_string() == "ffi") &&
                    (
                        (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) &&
                        (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))))
                    )
                )
            )
        } else if (!((flags & 1510) == 0)) {
            None
        } else if al_truthy(&(xa_air_v_is_consuming_p(ins))) {
            None
        } else if al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) {
            None
        } else if al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))) {
            None
        } else if (!(al_truthy(&(xa_air_opt_h_inline_data_ok_p(args, data_kinds))))) {
            None
        } else {
            true
        }
    }
}

/// Verifies that every instruction in a candidate callee block passes AIR-H inline safety checks.
pub fn xa_air_opt_h_inline_insts_ok_p(insts: Val, i: Val, n: Val, valtbl: Val, data_kinds: Val, allow_refine_p: Val, callee_name: Val) -> Val {
    if (i >= n) {
        true
    } else if (!(al_truthy(&(xa_air_opt_h_inline_inst_ok_p(al_vec_ref(insts, i), valtbl, data_kinds, allow_refine_p, callee_name))))) {
        None
    } else {
        xa_air_opt_h_inline_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl, data_kinds, allow_refine_p, callee_name)
    }
}

/// Validates a candidate callee terminator: arity-matching ret, or jump/br/switch (and `trap` for a callee marked
/// `trap-ok` by `xa-air-opt-sroa-inl-kinds`) when multi-block inlining is enabled. Also accepts a direct `tailcall` /
/// `tailcall.u` to a non-self `imm-sym` target in multi-block (allow-ctrl-p) mode: `xa-air-opt-h-inline-clone-term-tc`
/// rewrites it into a `(call g ...)` plus a `(jump post-bname ...)` so fast-path / cold-slow-path helpers inline.
pub fn xa_air_opt_h_inline_term_ok_p(term: Val, nrets: Val, data_kinds: Val, allow_ctrl_p: Val, callee_name: Val) -> Val {
    if term.is_none() {
        None
    } else {
        let opstr = xa_air_term_op(term).to_string();
        let targs = xa_air_term_args(term);
        let tattrs = xa_air_term_attrs(term);
        if al_truthy(&(xa_air_opt_h_inline_data_ok_p(targs, data_kinds))) {
            (if (opstr == "ret") { (xa_list_len(targs) == nrets) } else { (if (al_truthy(&(allow_ctrl_p)) &&
                ((opstr == "jump") ||
                    (opstr == "br") ||
                    (opstr == "switch") ||
                    ((opstr == "trap") && al_truthy(&(data_kinds.get(sym("trap-ok"))))))) { true } else { (if (al_truthy(&(allow_ctrl_p)) && ((opstr == "tailcall") || (opstr == "tailcall.u"))) { if pairp(targs) {
                if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) {
                    if (!(xa_air_v_op_arg1(head(targs)).to_string() == callee_name)) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "ret-guard"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "handler"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "noinline"))))) {
                                    if al_truthy(&({
                                            let ca = xa_air_v_get_attr(tattrs, "cap");
                                            (ca.is_none() || (tail(ca).to_string() == "ffi"))
                                        })) {
                                        (
                                            (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "caps"))))) &&
                                            (
                                                (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "safepoint"))))) &&
                                                (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "unique")))))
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
                }
            } else {
                None
            } } else { None }) }) })
        } else {
            None
        }
    }
}

/// Verifies that every 'blk-ref and 'sw-arm target in a candidate terminator resolves in the callee's blkidx.
pub fn xa_air_opt_h_inline_term_refs_valid_p(ops: Val, blkidx: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let op = head(ops);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("blk-ref")) {
            if blkidx.get(xa_air_v_op_arg1(op)).is_none() {
                None
            } else {
                xa_air_opt_h_inline_term_refs_valid_p(tail(ops), blkidx)
            }
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(op);
            if ((!(al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))) ||
                blkidx.get(xa_air_v_op_arg1(bref)).is_none()) {
                None
            } else {
                xa_air_opt_h_inline_term_refs_valid_p(tail(ops), blkidx)
            }
        } else {
            xa_air_opt_h_inline_term_refs_valid_p(tail(ops), blkidx)
        }
    }
}

/// Checks whether block 0 has any incoming CFG edge, which disqualifies entry-block splicing during multi-block inlining.
pub fn xa_air_opt_h_inline_entry_has_pred_p(blocks: Val, b: Val, nb: Val, blkidx: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let succs = xa_air_opt_blk_succs(al_vec_ref(blocks, b), blkidx);
        if al_truthy(&(xa_air_opt_list_has_eq_p(succs, 0))) {
            true
        } else {
            xa_air_opt_h_inline_entry_has_pred_p(blocks, al_wrap((b + 1)), nb, blkidx)
        }
    }
}

/// Iterative three-color DFS (gray=1, black=2) detecting back-edges from one starting block in a callee CFG.
pub fn xa_air_opt_h_inline_dfs_acyclic(stk: Val, color: Val, blocks: Val, blkidx: Val) -> Val {
    if stk.is_none() {
        cons(true, color)
    } else {
        let top = head(stk);
        let b = head(top);
        let rem = tail(top);
        if rem.is_none() {
            xa_air_opt_h_inline_dfs_acyclic(tail(stk), map_put(color, b, 2), blocks, blkidx)
        } else {
            let s = head(rem);
            let nstk = cons(cons(b, tail(rem)), tail(stk));
            let sc = color.get(s);
            if ((!sc.is_none()) && (sc == 1)) {
                cons(None, color)
            } else if ((!sc.is_none()) && (sc == 2)) {
                xa_air_opt_h_inline_dfs_acyclic(nstk, color, blocks, blkidx)
            } else {
                let ss = xa_air_opt_blk_succs(al_vec_ref(blocks, s), blkidx);
                xa_air_opt_h_inline_dfs_acyclic(cons(cons(s, ss), nstk), map_put(color, s, 1), blocks, blkidx)
            }
        }
    }
}

/// Runs three-color cycle detection across all blocks of a callee to prove its CFG is a DAG.
pub fn xa_air_opt_h_inline_acyclic_all_p(b: Val, nb: Val, color: Val, blocks: Val, blkidx: Val) -> Val {
    if (b >= nb) {
        true
    } else if (!color.get(b).is_none()) {
        xa_air_opt_h_inline_acyclic_all_p(al_wrap((b + 1)), nb, color, blocks, blkidx)
    } else {
        let ss = xa_air_opt_blk_succs(al_vec_ref(blocks, b), blkidx);
        let dr = xa_air_opt_h_inline_dfs_acyclic(vec![cons(b, ss)], map_put(color, b, 1), blocks, blkidx);
        if head(dr).is_none() {
            None
        } else {
            xa_air_opt_h_inline_acyclic_all_p(al_wrap((b + 1)), nb, tail(dr), blocks, blkidx)
        }
    }
}

/// Proves a multi-block callee is acyclic and has an entry block with no predecessors before splicing.
pub fn xa_air_opt_h_inline_acyclic_p(blocks: Val, blkidx: Val) -> Val {
    let nb = blocks.len();
    if (!(al_truthy(&(xa_air_opt_h_inline_entry_has_pred_p(blocks, 0, nb, blkidx))))) {
        xa_air_opt_h_inline_acyclic_all_p(0, nb, HashMap::new(), blocks, blkidx)
    } else {
        None
    }
}

/// Validates the instruction budget (`max-insts` whole-callee cap), presence of at least one return, and clone
/// safety of a DAG candidate. Multiple `ret` blocks are allowed: `xa-air-opt-h-inline-clone-term` converts each
/// into a jump passing all return values to the caller's split continuation block.
pub fn xa_air_opt_h_inline_multi_blks_ok_p(blocks: Val, b: Val, nb: Val, nrets: Val, valtbl: Val, blkidx: Val, data_kinds: Val, tot_insts: Val, ret_count: Val, max_insts: Val, callee_name: Val) -> Val {
    if (b >= nb) {
        (ret_count >= 1)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let ntot = al_wrap((tot_insts + ni));
        let term = xa_air_blk_term(blk);
        let nret = (if (xa_air_term_op(term).to_string() == "ret") { al_wrap((ret_count + 1)) } else { ret_count });
        if ((al_wrap((ntot + nb)) <= max_insts) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
            al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl))) &&
            al_truthy(&(xa_air_opt_h_inline_insts_ok_p(insts, 0, ni, valtbl, data_kinds, true, callee_name))) &&
            al_truthy(&(xa_air_opt_h_inline_term_ok_p(term, nrets, data_kinds, true, callee_name))) &&
            al_truthy(&(xa_air_opt_h_inline_term_refs_valid_p(xa_air_term_args(term), blkidx)))) {
            xa_air_opt_h_inline_multi_blks_ok_p(blocks, al_wrap((b + 1)), nb, nrets, valtbl, blkidx, data_kinds, ntot, nret, max_insts, callee_name)
        } else {
            None
        }
    }
}

/// True when `insts[i..n)` has no heavy generic BigInt/box op (`h.div`, `h.mod`, `h.f64.box`).
// local
fn xa_air_opt_h_mv_no_heavy_insts_p(insts: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if ((op == "h.div") || (op == "h.mod") || (op == "h.f64.box")) {
            None
        } else {
            xa_air_opt_h_mv_no_heavy_insts_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when `blocks[b..nb)` has no heavy generic BigInt/box op (admits >12-block pure multi-value DAGs).
// local
fn xa_air_opt_h_mv_no_heavy_p(blocks: Val, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        true
    } else {
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_h_mv_no_heavy_insts_p(is, 0, is.len()))) {
            xa_air_opt_h_mv_no_heavy_p(blocks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

/// Classifies a small leaf or bounded acyclic decision tree for inlining under the caller's growth budget. Pure
/// (`caps == 0`) fast multi-value (`2..4` returns) DAGs get `<= 96` insts / `<= 28` blocks (other pure MV: `64` / `12`;
/// impure MV: `160` / `28`), keeping `--opt-size`, `--wasm-compact`, and code size tightly bounded.
pub fn xa_air_opt_h_inline_callee_ok_p(fn_: Val, data_kinds: Val) -> Val {
    if al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_))) {
        None
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let valtbl = xa_air_fn_valtbl(fn_);
        let nrets = xa_list_len(xa_air_fn_rets(fn_));
        let pure_p = (xa_air_fn_caps(fn_) == 0);
        let compact_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wasm-compact");
        let size_p = if al_truthy(&(compact_p)) {
            compact_p
        } else {
            xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size")
        };
        let mv_fast = if al_truthy(&(pure_p)) {
            (if (nrets > 1) { xa_air_opt_h_mv_no_heavy_p(blocks, 0, nb) } else { None })
        } else {
            None
        };
        let max_insts = (if al_truthy(&(compact_p)) { 10 } else { (if al_truthy(&(size_p)) { 12 } else { (if al_truthy(&(pure_p)) { (if (nrets > 1) { (if al_truthy(&(mv_fast)) { 96 } else { 64 }) } else { 720 }) } else { (if (nrets > 1) { 160 } else { 180 }) }) }) });
        let dk_fn = {
            let d0 = xa_air_opt_sroa_inl_kinds(fn_, data_kinds);
            if (nrets > 1) {
                map_put(d0, sym("mv-rt"), true)
            } else {
                d0
            }
        };
        if (nb == 1) {
            let blk0 = blocks[0];
            let insts = xa_air_blk_insts(blk0);
            let term = xa_air_blk_term(blk0);
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk0), "handler"))))) {
                if (insts.len() <= (if al_truthy(&(compact_p)) { 10 } else { (if al_truthy(&(size_p)) { 12 } else { (if al_truthy(&(pure_p)) { 120 } else { 40 }) }) })) {
                    if al_truthy(&(xa_air_opt_h_inline_term_ok_p(term, nrets, dk_fn, None, xa_air_fn_name(fn_)))) {
                        if (xa_list_len(xa_air_blk_params(blk0)) == xa_list_len(xa_air_fn_params(fn_))) {
                            if al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(fn_), valtbl))) {
                                xa_air_opt_h_inline_insts_ok_p(insts, 0, insts.len(), valtbl, dk_fn, None, xa_air_fn_name(fn_))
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
        } else if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))))) &&
            (nb >= 2) &&
            (nrets <= 4) &&
            al_truthy(&((if al_truthy(&(compact_p)) { (nb <= 3) } else { (if al_truthy(&(pure_p)) { (nb <= (if (nrets > 1) { (if al_truthy(&(mv_fast)) { 28 } else { 12 }) } else { 360 })) } else { (nb <= (if (nrets > 1) { 28 } else { 36 })) }) })))) {
            let blk0 = blocks[0];
            let blkidx = xa_air_fn_blkidx(fn_);
            if (xa_list_len(xa_air_blk_params(blk0)) == xa_list_len(xa_air_fn_params(fn_))) {
                if al_truthy(&(xa_air_opt_h_inline_multi_blks_ok_p(blocks, 0, nb, nrets, valtbl, blkidx, dk_fn, 0, 0, max_insts, xa_air_fn_name(fn_)))) {
                    xa_air_opt_h_inline_acyclic_p(blocks, blkidx)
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

/// Indexes each module function name to its declared AIR return-type list.
// local
fn xa_air_opt_h_inline_build_rets_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        xa_air_opt_h_inline_build_rets_map(tail(fns), map_put(acc, xa_air_fn_name(fn_), xa_air_fn_rets(fn_)))
    }
}

/// True when every `tailcall` / `tailcall.u` terminator in `blocks` targets a known function whose return
/// signature exactly matches `fn-rets` (required because rewriting `tailcall g` to non-tail `(call g ...)`
/// enforces exact call return-arity match, unlike shorter-returning `val` tailcalls).
// local
fn xa_air_opt_h_inline_tc_rets_match_p(blocks: Val, b: Val, nb: Val, fn_rets: Val, rets_map: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        if term.is_none() {
            None
        } else {
            let opstr = xa_air_term_op(term).to_string();
            let targs = xa_air_term_args(term);
            if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
                let tgt = if (pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
                    xa_air_v_op_arg1(head(targs)).to_string()
                } else {
                    None
                };
                if ((!tgt.is_none()) && rets_map.contains_key(tgt) && (rets_map.get(tgt) == fn_rets)) {
                    xa_air_opt_h_inline_tc_rets_match_p(blocks, al_wrap((b + 1)), nb, fn_rets, rets_map)
                } else {
                    None
                }
            } else {
                xa_air_opt_h_inline_tc_rets_match_p(blocks, al_wrap((b + 1)), nb, fn_rets, rets_map)
            }
        }
    }
}

/// Accumulates inline-eligible module callees whose tailcalls match their own return signature.
pub fn xa_air_opt_h_inline_build_cands_loop(fns: Val, data_kinds: Val, rets_map: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let ok = if al_truthy(&(xa_air_opt_h_inline_callee_ok_p(fn_, data_kinds))) {
            xa_air_opt_h_inline_tc_rets_match_p(blks, 0, blks.len(), xa_air_fn_rets(fn_), rets_map)
        } else {
            None
        };
        let nacc = (if al_truthy(&(ok)) { map_put(acc, xa_air_fn_name(fn_), fn_) } else { acc });
        xa_air_opt_h_inline_build_cands_loop(tail(fns), data_kinds, rets_map, nacc)
    }
}

/// Collects all module functions passing xa-air-opt-h-inline-callee-ok-p and tailcall return parity into a callee map.
pub fn xa_air_opt_h_inline_build_cands(fns: Val, data_kinds: Val, acc: Val) -> Val {
    xa_air_opt_h_inline_build_cands_loop(fns, data_kinds, xa_air_opt_h_inline_build_rets_map(fns, HashMap::new()), acc)
}

/// Verifies that call-site argument count and SSA types exactly match the callee's entry parameters.
pub fn xa_air_opt_h_inline_args_match_p(cargs: Val, cparams: Val, valtbl: Val) -> Val {
    if (cargs.is_none() && cparams.is_none()) {
        true
    } else if (cargs.is_none() || cparams.is_none()) {
        None
    } else {
        let aty = xa_air_v_op_type(head(cargs), valtbl);
        let pty = xa_air_v_param_type(head(cparams));
        if ((!aty.is_none()) && al_truthy(&(xa_air_type_eq_p(aty, pty)))) {
            xa_air_opt_h_inline_args_match_p(tail(cargs), tail(cparams), valtbl)
        } else {
            None
        }
    }
}

/// Verifies that call-site destination count and SSA types exactly match the callee's return signature.
pub fn xa_air_opt_h_inline_dsts_match_p(dsts: Val, frets: Val) -> Val {
    if (dsts.is_none() && frets.is_none()) {
        true
    } else if (dsts.is_none() || frets.is_none()) {
        None
    } else {
        if al_truthy(&(xa_air_type_eq_p(xa_air_v_dst_type(head(dsts)), head(frets)))) {
            xa_air_opt_h_inline_dsts_match_p(tail(dsts), tail(frets))
        } else {
            None
        }
    }
}

/// Substitutes a cloned callee 'var operand through the inliner's fresh-name/argument map.
pub fn xa_air_opt_h_inline_subst_op(opnd: Val, subst: Val) -> Val {
    if (pairp(opnd) && al_eq(head(opnd), sym("var"))) {
        let rep = subst.get(nth(1, opnd));
        if rep.is_none() {
            opnd
        } else {
            rep
        }
    } else {
        opnd
    }
}

/// Applies the inliner's variable-renaming map across a list of cloned callee operands.
pub fn xa_air_opt_h_inline_subst_ops(ops: Val, subst: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_inline_subst_ops(tail(ops), subst, cons(xa_air_opt_h_inline_subst_op(head(ops), subst), acc))
    }
}

/// Rewrites variable names inside ("len-of" v) facts on cloned instructions, dropping the fact if replaced by a non-var.
pub fn xa_air_opt_h_inline_rename_fact(f: Val, subst: Val) -> Val {
    if (pairp(f) && (head(f) == "len-of") && pairp(tail(f))) {
        let rep = xa_air_opt_h_inline_subst_op(vec![sym("var"), nth(1, f)], subst);
        if al_eq(xa_air_v_op_tag(rep), sym("var")) {
            vec!["len-of", xa_air_v_op_arg1(rep)]
        } else {
            None
        }
    } else {
        f
    }
}

/// Renames all variable-bearing facts on a cloned callee instruction.
pub fn xa_air_opt_h_inline_rename_facts(facts: Val, subst: Val, acc: Val) -> Val {
    if facts.is_none() {
        reverse(acc)
    } else {
        let nf = xa_air_opt_h_inline_rename_fact(head(facts), subst);
        xa_air_opt_h_inline_rename_facts(tail(facts), subst, (if nf.is_none() { acc } else { cons(nf, acc) }))
    }
}

/// Binds callee parameters to call-site args, materializing h.const temps for non-var val args to keep 'var invariants.
pub fn xa_air_opt_h_inline_bind_params(cparams: Val, cargs: Val, src: Val, used_names: Val, cur_vt: Val, cnt: Val, inl_subst: Val, acc: Val, emitted: Val) -> Val {
    if cparams.is_none() {
        vec![used_names, cur_vt, cnt, inl_subst, acc, emitted]
    } else {
        let p = head(cparams);
        let pname = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p);
        let carg = head(cargs);
        if al_eq(xa_air_v_op_tag(carg), sym("var")) {
            xa_air_opt_h_inline_bind_params(tail(cparams), tail(cargs), src, used_names, cur_vt, cnt, map_put(inl_subst, pname, carg), acc, emitted)
        } else if (pty.to_string() == "val") {
            let fr = xa_air_opt_fresh_var(concat(pname, "_i"), cnt, used_names);
            let tname = head(fr);
            let pf = xa_air_opt_h_def_proven_fact("h.const", vec![carg]);
            let nfacts = (if pf.is_none() { None } else { vec![pf] });
            let cins = xa_air_mk_inst(vec![vec![tname, "val"]], "h.const", vec![carg], nfacts, src, None);
            xa_air_opt_h_inline_bind_params(tail(cparams), tail(cargs), src, map_put(used_names, tname, true), map_put(cur_vt, tname, vec![-1, "val", nfacts, -1, -1, "h.const"]), tail(fr), map_put(inl_subst, pname, vec![sym("var"), tname]), cons(cins, acc), al_wrap((emitted + 1)))
        } else {
            xa_air_opt_h_inline_bind_params(tail(cparams), tail(cargs), src, used_names, cur_vt, cnt, map_put(inl_subst, pname, carg), acc, emitted)
        }
    }
}

/// Allocates caller-unique SSA names for a cloned instruction's destinations and records them in inl-subst and valtbl.
pub fn xa_air_opt_h_inline_rename_dsts(cdsts: Val, inst_facts: Val, op: Val, used_names: Val, cur_vt: Val, cnt: Val, inl_subst: Val, acc: Val) -> Val {
    if cdsts.is_none() {
        vec![reverse(acc), used_names, cur_vt, cnt, inl_subst]
    } else {
        let d = head(cdsts);
        let dname = xa_air_v_dst_name(d);
        let dty = xa_air_v_dst_type(d);
        let fr = xa_air_opt_fresh_var(concat(dname, "_i"), cnt, used_names);
        let ndname = head(fr);
        let ncnt = tail(fr);
        let nused = map_put(used_names, ndname, true);
        let ncur_vt = map_put(cur_vt, ndname, vec![-1, dty, inst_facts, -1, -1, op]);
        let nsubst = map_put(inl_subst, dname, vec![sym("var"), ndname]);
        xa_air_opt_h_inline_rename_dsts(tail(cdsts), inst_facts, op, nused, ncur_vt, ncnt, nsubst, cons(vec![ndname, dty], acc))
    }
}

/// Clones a callee block's instructions into the caller with fresh destinations, substituted args, renamed facts, and source spans.
pub fn xa_air_opt_h_inline_clone_insts(cinsts: Val, i: Val, n: Val, call_src: Val, used_names: Val, cur_vt: Val, cnt: Val, inl_subst: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![used_names, cur_vt, cnt, inl_subst, acc]
    } else {
        let cins = al_vec_ref(cinsts, i);
        let op = xa_air_inst_op(cins);
        let cfacts = xa_air_inst_facts(cins);
        let nargs = xa_air_opt_h_inline_subst_ops(xa_air_inst_args(cins), inl_subst, None);
        let dr = xa_air_opt_h_inline_rename_dsts(xa_air_inst_dsts(cins), cfacts, op, used_names, cur_vt, cnt, inl_subst, None);
        let ndsts = nth(0, dr);
        let u1 = nth(1, dr);
        let vt1 = nth(2, dr);
        let cnt1 = nth(3, dr);
        let sub1 = nth(4, dr);
        let nfacts = xa_air_opt_h_inline_rename_facts(cfacts, sub1, None);
        let csrc = xa_dws_inl_merge(xa_air_inst_src(cins), call_src);
        let nins = xa_air_mk_inst(ndsts, op, nargs, nfacts, csrc, xa_air_inst_attrs(cins));
        xa_air_opt_h_inline_clone_insts(cinsts, al_wrap((i + 1)), n, call_src, u1, vt1, cnt1, sub1, cons(nins, acc))
    }
}

/// Wires single-block callee return values to call destinations via ret-subst (for vars) or materialized const ops (for immediates).
pub fn xa_air_opt_h_inline_bind_rets(dsts: Val, srets: Val, src: Val, ret_subst: Val, acc: Val, emitted: Val) -> Val {
    if dsts.is_none() {
        vec![ret_subst, acc, emitted]
    } else {
        let d = head(dsts);
        let dname = xa_air_v_dst_name(d);
        let dty = xa_air_v_dst_type(d);
        let r = head(srets);
        if al_eq(xa_air_v_op_tag(r), sym("var")) {
            xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, map_put(ret_subst, dname, r), acc, emitted)
        } else if (dty.to_string() == "val") {
            let pf = xa_air_opt_h_def_proven_fact("h.const", vec![r]);
            let nfacts = (if pf.is_none() { None } else { vec![pf] });
            let cins = xa_air_mk_inst(vec![d], "h.const", vec![r], nfacts, src, None);
            xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, ret_subst, cons(cins, acc), al_wrap((emitted + 1)))
        } else if ((dty.to_string() == "i64") && al_eq(xa_air_v_op_tag(r), sym("imm-i"))) {
            let cins = xa_air_mk_inst(vec![d], "l.add", vec![r, vec![sym("imm-i"), 0]], None, src, None);
            xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, ret_subst, cons(cins, acc), al_wrap((emitted + 1)))
        } else {
            xa_air_opt_h_inline_bind_rets(tail(dsts), tail(srets), src, map_put(ret_subst, dname, r), acc, emitted)
        }
    }
}

/// Sums instruction counts across a callee's blocks to enforce the per-caller 200-inst inlining budget.
pub fn xa_air_opt_h_inline_count_insts_blks(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_opt_h_inline_count_insts_blks(blocks, al_wrap((b + 1)), nb, al_wrap((acc + (xa_air_blk_insts(al_vec_ref(blocks, b))).len())))
    }
}

/// Seeds the caller's used-block-name set so cloned callee blocks and split continuations never collide.
pub fn xa_air_opt_h_inline_seed_bnames(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_opt_h_inline_seed_bnames(blocks, al_wrap((b + 1)), nb, map_put(acc, xa_air_blk_name(al_vec_ref(blocks, b)), true))
    }
}

/// Allocates fresh caller-unique block names for every block of a multi-block callee.
pub fn xa_air_opt_h_inline_alloc_bnames(blocks: Val, b: Val, nb: Val, used_bnames: Val, b_cnt: Val, bname_map: Val) -> Val {
    if (b >= nb) {
        vec![used_bnames, b_cnt, bname_map]
    } else {
        let old_bn = xa_air_blk_name(al_vec_ref(blocks, b));
        let fr = xa_air_opt_fresh_var(concat(old_bn, "_ib"), b_cnt, used_bnames);
        let new_bn = head(fr);
        let ncnt = tail(fr);
        xa_air_opt_h_inline_alloc_bnames(blocks, al_wrap((b + 1)), nb, map_put(used_bnames, new_bn, true), ncnt, map_put(bname_map, old_bn, new_bn))
    }
}

/// Allocates fresh SSA names for a cloned non-entry callee block's parameters and updates inl-subst and valtbl.
pub fn xa_air_opt_h_inline_rename_bparams(bparams: Val, used_names: Val, cur_vt: Val, cnt: Val, inl_subst: Val, acc: Val) -> Val {
    if bparams.is_none() {
        vec![reverse(acc), used_names, cur_vt, cnt, inl_subst]
    } else {
        let p = head(bparams);
        let pname = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p);
        let pfacts = xa_air_v_param_facts(p);
        let fr = xa_air_opt_fresh_var(concat(pname, "_i"), cnt, used_names);
        let npname = head(fr);
        let ncnt = tail(fr);
        let nused = map_put(used_names, npname, true);
        let ncur_vt = map_put(cur_vt, npname, vec![-1, pty, pfacts, -1, -1, "param"]);
        let nsubst = map_put(inl_subst, pname, vec![sym("var"), npname]);
        xa_air_opt_h_inline_rename_bparams(tail(bparams), nused, ncur_vt, ncnt, nsubst, cons(vec![npname, pty, pfacts], acc))
    }
}

/// Remaps a cloned 'blk-ref target label through bname-map and substitutes its block-argument operands.
pub fn xa_air_opt_h_inline_rewrite_blk_ref(opnd: Val, inl_subst: Val, bname_map: Val) -> Val {
    let old_bn = nth(1, opnd);
    let new_bn = bname_map.get(old_bn);
    vec![
        sym("blk-ref"),
        (if new_bn.is_none() { old_bn } else { new_bn }),
        xa_air_opt_h_inline_subst_ops(nth(2, opnd), inl_subst, None)
    ]
}

/// Rewrites a single terminator operand ('var, 'blk-ref, or 'sw-arm) for a cloned callee block.
pub fn xa_air_opt_h_inline_rewrite_term_op(opnd: Val, inl_subst: Val, bname_map: Val) -> Val {
    if (!pairp(opnd)) {
        opnd
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("var")) {
            xa_air_opt_h_inline_subst_op(opnd, inl_subst)
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_opt_h_inline_rewrite_blk_ref(opnd, inl_subst, bname_map)
        } else if al_eq(tag, sym("sw-arm")) {
            let tgt = nth(2, opnd);
            vec![
                sym("sw-arm"),
                nth(1, opnd),
                if (pairp(tgt) && al_eq(head(tgt), sym("blk-ref"))) {
                    xa_air_opt_h_inline_rewrite_blk_ref(tgt, inl_subst, bname_map)
                } else {
                    tgt
                }
            ]
        } else {
            opnd
        }
    }
}

/// Rewrites all operands of a cloned callee block's non-return terminator.
pub fn xa_air_opt_h_inline_rewrite_term_ops(ops: Val, inl_subst: Val, bname_map: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_inline_rewrite_term_ops(tail(ops), inl_subst, bname_map, cons(xa_air_opt_h_inline_rewrite_term_op(head(ops), inl_subst, bname_map), acc))
    }
}

/// Clones a multi-block callee terminator, lowering ret into a jump to the caller's split continuation block.
pub fn xa_air_opt_h_inline_clone_term(term: Val, post_bname: Val, call_src: Val, inl_subst: Val, bname_map: Val) -> Val {
    let opstr = xa_air_term_op(term).to_string();
    let targs = xa_air_term_args(term);
    let tsrc = xa_dws_inl_merge(xa_air_term_src(term), call_src);
    if (opstr == "ret") {
        let srets = xa_air_opt_h_inline_subst_ops(targs, inl_subst, None);
        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), post_bname, srets]], tsrc, None)
    } else {
        xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_opt_h_inline_rewrite_term_ops(targs, inl_subst, bname_map, None),
            tsrc,
            xa_air_term_attrs(term)
        )
    }
}

/// Allocates fresh caller-unique SSA dsts (names `_tc_r0`..`_tc_r{k-1}`) of types `frets` for a tailcall rewrite,
/// registering each in `cur-vt`. Returns (list dsts var-ops used-names cur-vt cnt) with var-ops as the `(var name)`
/// operand list the follow-on `jump` will carry as continuation-block arguments.
pub fn xa_air_opt_h_inline_tc_fresh_dsts(frets: Val, i: Val, n: Val, used_names: Val, cur_vt: Val, cnt: Val, dsts_acc: Val, vars_acc: Val) -> Val {
    if (i >= n) {
        vec![reverse(dsts_acc), reverse(vars_acc), used_names, cur_vt, cnt]
    } else {
        let ty = head(frets);
        let fr = xa_air_opt_fresh_var("_tc_r", cnt, used_names);
        let nm = head(fr);
        let ncnt = tail(fr);
        xa_air_opt_h_inline_tc_fresh_dsts(tail(frets), al_wrap((i + 1)), n, map_put(used_names, nm, true), map_put(cur_vt, nm, vec![-1, ty, None, -1, -1, "call"]), ncnt, cons(vec![nm, ty], dsts_acc), cons(vec![sym("var"), nm], vars_acc))
    }
}

/// Tailcall-aware variant of `xa-air-opt-h-inline-clone-term` used by `xa-air-opt-h-inline-clone-blks-rpo-tc`.
/// Lowers `ret` into a jump to the caller's split continuation block, and lowers a non-self direct `tailcall` /
/// `tailcall.u` (as pre-validated by `xa-air-opt-h-inline-term-ok-p`) into a `(call g ...)` + `(jump post-bname ...)`
/// pair so fast-path / cold-slow-path helpers inline end-to-end. Returns (list new-term extra-insts used cur-vt cnt);
/// extra-insts is nil for non-tailcall terminators.
pub fn xa_air_opt_h_inline_clone_term_tc(term: Val, post_bname: Val, call_src: Val, inl_subst: Val, bname_map: Val, frets: Val, mv_exact_p: Val, used_names: Val, cur_vt: Val, cnt: Val) -> Val {
    let opstr = xa_air_term_op(term).to_string();
    let targs = xa_air_term_args(term);
    let tsrc = xa_dws_inl_merge(xa_air_term_src(term), call_src);
    if (opstr == "ret") {
        let srets = xa_air_opt_h_inline_subst_ops(targs, inl_subst, None);
        vec![
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), post_bname, srets]], tsrc, None),
            None,
            used_names,
            cur_vt,
            cnt
        ]
    } else if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
        let nargs = xa_air_opt_h_inline_subst_ops(targs, inl_subst, None);
        let tattrs0 = xa_air_term_attrs(term);
        let nrets = xa_list_len(frets);
        let tattrs = if (al_truthy(&(mv_exact_p)) &&
                (nrets >= 2) &&
                (xa_air_v_get_attr(tattrs0, "mv-exact")).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(tattrs0, "ret-guard")))))) {
            cons(vec!["mv-exact", true], tattrs0)
        } else {
            tattrs0
        };
        let fr = xa_air_opt_h_inline_tc_fresh_dsts(frets, 0, nrets, used_names, cur_vt, cnt, None, None);
        let ndsts = nth(0, fr);
        let nvars = nth(1, fr);
        let u1 = nth(2, fr);
        let vt1 = nth(3, fr);
        let cnt1 = nth(4, fr);
        let call_op = (if (opstr == "tailcall.u") { "call.u" } else { "call" });
        let call_ins = xa_air_mk_inst(ndsts, call_op, nargs, None, tsrc, tattrs);
        let jump_term = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), post_bname, nvars]], tsrc, None);
        vec![jump_term, vec![call_ins], u1, vt1, cnt1]
    } else {
        vec![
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
    }
}

/// Clones a multi-block callee's blocks in RPO order into extra-blks-m so value renamings dominate all cloned uses.
pub fn xa_air_opt_h_inline_clone_blks_rpo(crpo: Val, cblocks: Val, bname_map: Val, post_bname: Val, call_src: Val, used_names: Val, cur_vt: Val, cnt: Val, inl_subst: Val, next_bid: Val, extra_blks_m: Val) -> Val {
    if crpo.is_none() {
        vec![used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m]
    } else {
        let cb = head(crpo);
        let cblk = al_vec_ref(cblocks, cb);
        let new_bn = bname_map.get(xa_air_blk_name(cblk));
        let pr = if (cb == 0) {
            vec![None, used_names, cur_vt, cnt, inl_subst]
        } else {
            xa_air_opt_h_inline_rename_bparams(xa_air_blk_params(cblk), used_names, cur_vt, cnt, inl_subst, None)
        };
        let nbparams = nth(0, pr);
        let cinsts = xa_air_blk_insts(cblk);
        let cl = xa_air_opt_h_inline_clone_insts(cinsts, 0, cinsts.len(), call_src, nth(1, pr), nth(2, pr), nth(3, pr), nth(4, pr), None);
        let ninsts = xa_air_list_to_vec(reverse(nth(4, cl)));
        let nterm = xa_air_opt_h_inline_clone_term(xa_air_blk_term(cblk), post_bname, call_src, nth(3, cl), bname_map);
        let __th_1 = cblk;
        let __th_2 = xa_air_blk_attrs(__th_1);
        let __th_3 = xa_air_mk_blk(next_bid, new_bn, nbparams, ninsts, nterm, __th_2);
        let __th_4 = map_put(extra_blks_m, next_bid, __th_3);
        xa_air_opt_h_inline_clone_blks_rpo(tail(crpo), cblocks, bname_map, post_bname, call_src, nth(0, cl), nth(1, cl), nth(2, cl), nth(3, cl), al_wrap((next_bid + 1)), __th_4)
    }
}

/// True when a candidate acyclic callee contains any `tailcall` / `tailcall.u` terminator that would, after
/// cloning via `xa-air-opt-h-inline-clone-term-tc`, lower to `(call caller-name ...) + (jump post ...)` inside
/// the caller: a non-tail self-recursion that the compiler can never prove bounded. Rejecting such inlinings
/// preserves mutual tail recursion (e.g. the classic `even-p` <-> `odd-p` pair) under our fast-path cold-call
/// inlining extension.
pub fn xa_air_opt_h_inline_blk_tc_targets_p(blk: Val, caller_name: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if term.is_none() {
        None
    } else {
        let opstr = xa_air_term_op(term).to_string();
        let targs = xa_air_term_args(term);
        (
            ((opstr == "tailcall") || (opstr == "tailcall.u")) &&
            (
                pairp(targs) &&
                (
                    al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) &&
                    (xa_air_v_op_arg1(head(targs)).to_string() == caller_name)
                )
            )
        )
    }
}

/// Walks every block of a candidate callee rejecting it when any tailcall terminator targets caller-name.
pub fn xa_air_opt_h_inline_callee_tc_safe_p(blocks: Val, b: Val, nb: Val, caller_name: Val) -> Val {
    if (b >= nb) {
        true
    } else if al_truthy(&(xa_air_opt_h_inline_blk_tc_targets_p(al_vec_ref(blocks, b), caller_name))) {
        None
    } else {
        xa_air_opt_h_inline_callee_tc_safe_p(blocks, al_wrap((b + 1)), nb, caller_name)
    }
}

/// Tailcall-aware RPO clone used by the fast-path / cold-slow-path AIR-H inliner: identical to
/// `xa-air-opt-h-inline-clone-blks-rpo` but threads `callee-frets` through `xa-air-opt-h-inline-clone-term-tc`
/// so block-ending `tailcall` / `tailcall.u` terminators are lowered into `(call g ...)` + `(jump post-bname ...)`.
pub fn xa_air_opt_h_inline_clone_blks_rpo_tc(crpo: Val, cblocks: Val, bname_map: Val, post_bname: Val, call_src: Val, callee_frets: Val, mv_exact_p: Val, used_names: Val, cur_vt: Val, cnt: Val, inl_subst: Val, next_bid: Val, extra_blks_m: Val) -> Val {
    if crpo.is_none() {
        vec![used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m]
    } else {
        let cb = head(crpo);
        let cblk = al_vec_ref(cblocks, cb);
        let new_bn = bname_map.get(xa_air_blk_name(cblk));
        let pr = if (cb == 0) {
            vec![None, used_names, cur_vt, cnt, inl_subst]
        } else {
            xa_air_opt_h_inline_rename_bparams(xa_air_blk_params(cblk), used_names, cur_vt, cnt, inl_subst, None)
        };
        let nbparams = nth(0, pr);
        let cinsts = xa_air_blk_insts(cblk);
        let cl = xa_air_opt_h_inline_clone_insts(cinsts, 0, cinsts.len(), call_src, nth(1, pr), nth(2, pr), nth(3, pr), nth(4, pr), None);
        let tr = xa_air_opt_h_inline_clone_term_tc(xa_air_blk_term(cblk), post_bname, call_src, nth(3, cl), bname_map, callee_frets, mv_exact_p, nth(0, cl), nth(1, cl), nth(2, cl));
        let nterm = nth(0, tr);
        let tc_extra = nth(1, tr);
        let u2 = nth(2, tr);
        let vt2 = nth(3, tr);
        let cnt2 = nth(4, tr);
        let ninsts = xa_air_list_to_vec(reverse((if tc_extra.is_none() { nth(4, cl) } else { cons(head(tc_extra), nth(4, cl)) })));
        xa_air_opt_h_inline_clone_blks_rpo_tc(tail(crpo), cblocks, bname_map, post_bname, call_src, callee_frets, mv_exact_p, u2, vt2, cnt2, nth(3, cl), al_wrap((next_bid + 1)), map_put(extra_blks_m, next_bid, xa_air_mk_blk(next_bid, new_bn, nbparams, ninsts, nterm, xa_air_blk_attrs(cblk))))
    }
}

/// Operand is provably "fix"-tagged: fixnum-fitting `imm-i`, or SSA `var` whose valtbl facts carry "fix".
pub fn xa_air_opt_h_op_proven_fix_p(opnd: Val, valtbl: Val) -> Val {
    let tag = xa_air_v_op_tag(opnd);
    if al_eq(tag, sym("imm-i")) {
        let v = xa_air_v_op_arg1(opnd);
        (if numberp(v) { (if (!f64p(v)) { xa_air_l_fixnum_fits(v) } else { None }) } else { None })
    } else if al_eq(tag, sym("var")) {
        xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(opnd), valtbl), "fix")
    } else {
        None
    }
}

/// Builds a list of n booleans, all `v` (v=t seeds GFP all-true, v=nil marks unprovable exits).
pub fn xa_air_opt_h_mkbs(n: Val, v: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_air_opt_h_mkbs(al_wrap((n - 1)), v, cons(v, acc))
    }
}

/// Pairwise-AND of two equal-length boolean lists.
pub fn xa_air_opt_h_and_bools(xs: Val, ys: Val, acc: Val) -> Val {
    if (xs.is_none() || ys.is_none()) {
        reverse(acc)
    } else {
        xa_air_opt_h_and_bools(tail(xs), tail(ys), cons((if al_truthy(&(head(xs))) { head(ys) } else { None }), acc))
    }
}

/// Per-slot fix booleans for a `ret` operand list; args shorter than nrets fill with nil.
pub fn xa_air_opt_h_ret_args_fix(args: Val, valtbl: Val, i: Val, nrets: Val, acc: Val) -> Val {
    if (i >= nrets) {
        reverse(acc)
    } else {
        let a = (if (i < xa_list_len(args)) { nth(i, args) } else { None });
        xa_air_opt_h_ret_args_fix(args, valtbl, al_wrap((i + 1)), nrets, cons((if (!a.is_none()) { xa_air_opt_h_op_proven_fix_p(a, valtbl) } else { None }), acc))
    }
}

/// Per-slot fix booleans for one exit (`ret` or direct `tailcall`/`tailcall.u`); nil if target unprovable.
pub fn xa_air_opt_h_ret_slot_fix(term: Val, valtbl: Val, fn_fix_map: Val, nrets: Val) -> Val {
    let op = xa_air_term_op(term).to_string();
    let args = xa_air_term_args(term);
    if (op == "ret") {
        xa_air_opt_h_ret_args_fix(args, valtbl, 0, nrets, None)
    } else if ((op == "tailcall") || (op == "tailcall.u")) {
        let cn = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        let entry = (if cn.is_none() { None } else { fn_fix_map.get(cn) });
        if ((!entry.is_none()) && (xa_list_len(entry) == nrets)) {
            entry
        } else {
            None
        }
    } else {
        None
    }
}

/// Visits every block of one function AND-ing per-slot fix contributions across all exits. Internal
/// terminators (jump/br/switch/null) contribute nothing; unknown exits (tailcall.clo etc.) force all-false.
pub fn xa_air_opt_h_fn_slot_fix_visit_blks(blocks: Val, b: Val, nb: Val, valtbl: Val, fn_fix_map: Val, nrets: Val, acc: Val) -> Val {
    if (b >= nb) {
        if acc.is_none() {
            xa_air_opt_h_mkbs(nrets, None, None)
        } else {
            acc
        }
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let op = (if term.is_none() { None } else { xa_air_term_op(term).to_string() });
        if (op.is_none() || (op == "jump") || (op == "br") || (op == "switch") || (op == "trap")) {
            xa_air_opt_h_fn_slot_fix_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fn_fix_map, nrets, acc)
        } else if ((op == "ret") || (op == "tailcall") || (op == "tailcall.u")) {
            let this = xa_air_opt_h_ret_slot_fix(term, valtbl, fn_fix_map, nrets);
            let this2 = (if this.is_none() { xa_air_opt_h_mkbs(nrets, None, None) } else { this });
            let nacc = (if acc.is_none() { this2 } else { xa_air_opt_h_and_bools(acc, this2, None) });
            xa_air_opt_h_fn_slot_fix_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fn_fix_map, nrets, nacc)
        } else {
            xa_air_opt_h_mkbs(nrets, None, None)
        }
    }
}

/// Seeds GFP with all-true booleans for every local fn with at least one return.
// !unique: acc: !map, -> !map
pub fn xa_air_opt_h_fn_slot_fix_init(funcs: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if funcs.is_none() {
        acc
    } else {
        let fn_ = head(funcs);
        let nrets = xa_list_len(xa_air_fn_rets(fn_));
        xa_air_opt_h_fn_slot_fix_init(tail(funcs), if (nrets <= 0) {
            acc
        } else {
            map_put(acc, xa_air_fn_name(fn_), xa_air_opt_h_mkbs(nrets, true, None))
        })
    }
}

/// One GFP sweep: recomputes every fn's per-slot fix bool list using `prev-map` for tailcall lookups.
// !unique: acc: !map
pub fn xa_air_opt_h_fn_slot_fix_iter(funcs: Val, acc: HashMap<Val, Val>, chg: Val, prev_map: Val) -> Val {
    if funcs.is_none() {
        cons(acc, chg)
    } else {
        let fn_ = head(funcs);
        let nrets = xa_list_len(xa_air_fn_rets(fn_));
        if (nrets <= 0) {
            xa_air_opt_h_fn_slot_fix_iter(tail(funcs), acc, chg, prev_map)
        } else {
            let bs = xa_air_opt_h_fn_slot_fix_visit_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), xa_air_fn_valtbl(fn_), prev_map, nrets, None);
            let name = xa_air_fn_name(fn_);
            let diff = (!(prev_map.get(name) == bs));
            xa_air_opt_h_fn_slot_fix_iter(tail(funcs), map_put(acc, name, bs), (if al_truthy(&(chg)) { chg } else { diff }), prev_map)
        }
    }
}

/// Bounded (<=8 sweeps) GFP of `fn-name -> (list bool_0 ...)`; AND across every returning exit so a slot's
/// bool goes from t to nil as soon as any ret returns a non-proven-fix value or any tailcall targets a
/// function whose matching slot is not proven fix.
pub fn xa_air_opt_h_fn_slot_fix_fp(funcs: Val, prev: Val, iter: Val, maxi: Val) -> Val {
    if (iter >= maxi) {
        HashMap::new()
    } else {
        let r = xa_air_opt_h_fn_slot_fix_iter(funcs, HashMap::new(), None, prev);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_air_opt_h_fn_slot_fix_fp(funcs, head(r), al_wrap((iter + 1)), maxi)
        }
    }
}

/// Public builder: returns the converged fn-slot-fix-map keyed by local fn name.
pub fn xa_air_opt_h_fn_slot_fix_build(funcs: Val) -> Val {
    xa_air_opt_h_fn_slot_fix_fp(funcs, xa_air_opt_h_fn_slot_fix_init(funcs, HashMap::new()), 0, 8)
}

/// Translates per-slot fix booleans into a list of facts lists; only `val`-typed slots get `("fix")` when proven.
pub fn xa_air_opt_h_inline_mv_slot_facts(fix_bs: Val, dsts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_inline_mv_slot_facts((if pairp(fix_bs) { tail(fix_bs) } else { None }), tail(dsts), cons(
            if (pairp(fix_bs) &&
                    al_truthy(&(head(fix_bs))) &&
                    (xa_air_v_dst_type(head(dsts)).to_string() == "val")) {
                vec!["fix"]
            } else {
                None
            },
            acc
        ))
    }
}

/// Per-slot facts list for continuation params: scalar calls keep instr facts on the single dst;
/// multi-value calls consult `fn-fix-m` so proven-fix return slots retain their refinement across inlining.
pub fn xa_air_opt_h_inline_post_slot_facts(dsts: Val, callee_name: Val, fn_fix_m: Val, scalar_facts: Val) -> Val {
    if dsts.is_none() {
        None
    } else if tail(dsts).is_none() {
        vec![scalar_facts]
    } else {
        xa_air_opt_h_inline_mv_slot_facts(fn_fix_m.get(callee_name), dsts, None)
    }
}

/// Makes one continuation parameter per call result; `per-slot-facts` lists the facts attached to each dst in
/// order. Scalar calls use the instruction's full fact list; multi-value calls use per-slot fix bits from
/// `fn-fix-m` so proven-fix return slots retain their refinement across the inlined boundary.
pub fn xa_air_opt_h_inline_post_params(dsts: Val, per_slot_facts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        let d0 = head(dsts);
        let sf = (if pairp(per_slot_facts) { head(per_slot_facts) } else { None });
        xa_air_opt_h_inline_post_params(tail(dsts), (if pairp(per_slot_facts) { tail(per_slot_facts) } else { None }), cons(vec![xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), sf], acc))
    }
}

/// Splices eligible direct calls or splits the caller block around a cloned DAG, enforcing call guards,
/// types and a caller growth budget of 360 for pure callees or 200 for impure ones.
pub fn xa_air_opt_h_inline_insts(insts: Val, i: Val, n: Val, caller_name: Val, caller_caps: Val, cand_map: Val, fn_fix_m: Val, cur_bid: Val, cur_bname: Val, cur_bparams: Val, cur_battrs: Val, orig_nb: Val, used_names: Val, cur_vt: Val, cnt: Val, used_bnames: Val, b_cnt: Val, next_bid: Val, ret_subst: Val, added: Val, blks_m: Val, extra_blks_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![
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
    } else {
        let orig = al_vec_ref(insts, i);
        let ins = (if (ret_subst.len() == 0) { orig } else { xa_air_opt_subst_inst(orig, ret_subst) });
        let sub_chg = (!(al_eq(ins, orig)));
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let attrs = xa_air_inst_attrs(ins);
        let callee = if ((opstr == "call") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noinline"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ret-guard"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "cap"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "caps"))))) &&
                (!(al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))))) &&
                (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(dsts, cur_vt)))))) {
            {
                let cn = xa_air_v_op_arg1(head(args)).to_string();
                if (cn == caller_name) {
                    None
                } else {
                    cand_map.get(cn)
                }
            }
        } else {
            None
        };
        if callee.is_none() {
            xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, cons(ins, acc), (if al_truthy(&(chg)) { chg } else { sub_chg }))
        } else {
            let callee_caps = {
                let c = xa_air_fn_caps(callee);
                if numberp(c) {
                    c
                } else {
                    0
                }
            };
            let cargs = tail(args);
            let cblocks = xa_air_fn_blocks(callee);
            let cnb = cblocks.len();
            let cblk0 = cblocks[0];
            let cparams = xa_air_blk_params(cblk0);
            let tot_cni = if (cnb == 1) {
                xa_air_blk_insts(cblk0).len()
            } else {
                xa_air_opt_h_inline_count_insts_blks(cblocks, 0, cnb, 0)
            };
            let nargs = xa_list_len(cargs);
            let est_raw = al_wrap((tot_cni + al_wrap((nargs + al_wrap((xa_list_len(dsts) + cnb))))));
            let tiny_leaf = if (callee_caps == 0) {
                (if (tot_cni <= 20) { xa_air_opt_h_fn_leaf_only_p(callee) } else { None })
            } else {
                None
            };
            let const_bonus = if (callee_caps == 0) {
                if (nargs >= 4) {
                    {
                        let nc = xa_air_opt_h_inline_const_args(cargs, cur_vt, 0);
                        ((nc >= 4) && (al_wrap((nc * 2)) >= nargs))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let est_max = (if (al_truthy(&(tiny_leaf)) || al_truthy(&(const_bonus))) { (est_raw >> 2) } else { est_raw });
            let caller_budget = (if al_truthy(&(tiny_leaf)) { 1600 } else { (if al_truthy(&(const_bonus)) { 1200 } else { (if (callee_caps == 0) { 400 } else { 300 }) }) });
            let can_inline = if al_truthy(&(xa_air_cap_allowed_p(callee_caps, caller_caps))) {
                if (al_wrap((added + est_max)) <= caller_budget) {
                    if al_truthy(&(xa_air_opt_h_inline_args_match_p(cargs, cparams, cur_vt))) {
                        if al_truthy(&(xa_air_opt_h_inline_dsts_match_p(dsts, xa_air_fn_rets(callee)))) {
                            xa_air_opt_h_inline_callee_tc_safe_p(cblocks, 0, cnb, caller_name)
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
            if can_inline.is_none() {
                xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, cons(ins, acc), (if al_truthy(&(chg)) { chg } else { sub_chg }))
            } else if (cnb == 1) {
                let cinsts = xa_air_blk_insts(cblk0);
                let cni = cinsts.len();
                let ret_args = xa_air_term_args(xa_air_blk_term(cblk0));
                let csrc = xa_air_inst_src(ins);
                let isrc = xa_dws_inl_ctx(csrc, xa_air_fn_name(callee), vec![cur_bid, i, cnt]);
                let bp = xa_air_opt_h_inline_bind_params(cparams, cargs, csrc, used_names, cur_vt, cnt, HashMap::new(), acc, 0);
                let cl = xa_air_opt_h_inline_clone_insts(cinsts, 0, cni, isrc, nth(0, bp), nth(1, bp), nth(2, bp), nth(3, bp), nth(4, bp));
                let srets = xa_air_opt_h_inline_subst_ops(ret_args, nth(3, cl), None);
                let br = xa_air_opt_h_inline_bind_rets(dsts, srets, csrc, ret_subst, nth(4, cl), 0);
                let net_added = al_wrap((al_wrap((cni + al_wrap((nth(5, bp) + nth(2, br))))) - 1));
                xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, cur_bid, cur_bname, cur_bparams, cur_battrs, orig_nb, nth(0, cl), nth(1, cl), nth(2, cl), used_bnames, b_cnt, next_bid, nth(0, br), al_wrap((added + net_added)), blks_m, extra_blks_m, nth(1, br), true)
            } else {
                let csrc = xa_air_inst_src(ins);
                let bp = xa_air_opt_h_inline_bind_params(cparams, cargs, csrc, used_names, cur_vt, cnt, HashMap::new(), acc, 0);
                let u1 = nth(0, bp);
                let vt1 = nth(1, bp);
                let cnt1 = nth(2, bp);
                let inl_sub1 = nth(3, bp);
                let pre_acc = nth(4, bp);
                let bp_emit = nth(5, bp);
                let abn = xa_air_opt_h_inline_alloc_bnames(cblocks, 0, cnb, used_bnames, b_cnt, HashMap::new());
                let ub1 = nth(0, abn);
                let bc1 = nth(1, abn);
                let bname_map = nth(2, abn);
                let post_fr = xa_air_opt_fresh_var(concat(cur_bname, "_post"), bc1, ub1);
                let post_bn = head(post_fr);
                let bc2 = tail(post_fr);
                let ub2 = map_put(ub1, post_bn, true);
                let cb0_bn = bname_map.get(xa_air_blk_name(cblk0));
                let pre_term = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cb0_bn, None]], csrc, None);
                let pre_blk = xa_air_mk_blk(
                    cur_bid,
                    cur_bname,
                    cur_bparams,
                    xa_air_list_to_vec(reverse(pre_acc)),
                    pre_term,
                    cur_battrs
                );
                let blks_m1 = (if (cur_bid < orig_nb) { map_put(blks_m, cur_bid, pre_blk) } else { blks_m });
                let ex1 = (if (cur_bid >= orig_nb) { map_put(extra_blks_m, cur_bid, pre_blk) } else { extra_blks_m });
                let crpo = head(xa_air_opt_blks_rpo(cblocks, xa_air_fn_blkidx(callee)));
                let clb = xa_air_opt_h_inline_clone_blks_rpo_tc(crpo, cblocks, bname_map, post_bn, xa_dws_inl_ctx(csrc, xa_air_fn_name(callee), vec![cur_bid, i, cnt]), xa_air_fn_rets(callee), (
                    (!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact")).is_none())) &&
                    (xa_list_len(dsts) == xa_list_len(xa_air_fn_rets(callee)))
                ), u1, vt1, cnt1, inl_sub1, next_bid, ex1);
                let u2 = nth(0, clb);
                let vt2 = nth(1, clb);
                let cnt2 = nth(2, clb);
                let next_bid1 = nth(4, clb);
                let ex2 = nth(5, clb);
                let post_bid = next_bid1;
                let next_bid2 = al_wrap((post_bid + 1));
                let post_params = xa_air_opt_h_inline_post_params(dsts, xa_air_opt_h_inline_post_slot_facts(dsts, xa_air_fn_name(callee), fn_fix_m, xa_air_inst_facts(ins)), None);
                let net_added = {
                    let raw = al_wrap((tot_cni + al_wrap((bp_emit + cnb))));
                    if (al_truthy(&(tiny_leaf)) || al_truthy(&(const_bonus))) {
                        (raw >> 2)
                    } else {
                        raw
                    }
                };
                xa_air_opt_h_inline_insts(insts, al_wrap((i + 1)), n, caller_name, caller_caps, cand_map, fn_fix_m, post_bid, post_bn, post_params, None, orig_nb, u2, vt2, cnt2, ub2, bc2, next_bid2, ret_subst, al_wrap((added + net_added)), blks_m1, ex2, None, true)
            }
        }
    }
}

/// Walks caller blocks in RPO order to inline calls, rewrite terminators with ret-subst, and collect split blocks.
pub fn xa_air_opt_h_inline_rpo_loop(rpo: Val, blocks: Val, orig_nb: Val, caller_name: Val, caller_caps: Val, cand_map: Val, fn_fix_m: Val, used_names: Val, cur_vt: Val, cnt: Val, used_bnames: Val, b_cnt: Val, next_bid: Val, ret_subst: Val, added: Val, blks_m: Val, extra_blks_m: Val) -> Val {
    if rpo.is_none() {
        vec![ret_subst, blks_m, extra_blks_m, next_bid]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_opt_h_inline_insts(insts, 0, insts.len(), caller_name, caller_caps, cand_map, fn_fix_m, b, xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), orig_nb, used_names, cur_vt, cnt, used_bnames, b_cnt, next_bid, ret_subst, added, blks_m, extra_blks_m, None, None);
        let ninsts = nth(0, ir);
        let fin_bid = nth(1, ir);
        let fin_bn = nth(2, ir);
        let fin_bp = nth(3, ir);
        let fin_ba = nth(4, ir);
        let u1 = nth(5, ir);
        let vt1 = nth(6, ir);
        let cnt1 = nth(7, ir);
        let ub1 = nth(8, ir);
        let bc1 = nth(9, ir);
        let nbid1 = nth(10, ir);
        let rsub1 = nth(11, ir);
        let add1 = nth(12, ir);
        let blks_m1 = nth(13, ir);
        let ex1 = nth(14, ir);
        let ichg = nth(15, ir);
        let term0 = xa_air_blk_term(blk);
        let nterm = xa_air_opt_subst_term(term0, rsub1);
        let bchg = (if al_truthy(&(ichg)) { ichg } else { (!(al_eq(nterm, term0))) });
        let fin_blk = if (al_truthy(&(bchg)) || (fin_bid >= orig_nb)) {
            xa_air_mk_blk(fin_bid, fin_bn, fin_bp, ninsts, nterm, fin_ba)
        } else {
            None
        };
        let nblks_m = if ((fin_bid < orig_nb) && (!fin_blk.is_none())) {
            map_put(blks_m1, fin_bid, fin_blk)
        } else {
            blks_m1
        };
        let nex = (if (fin_bid >= orig_nb) { map_put(ex1, fin_bid, fin_blk) } else { ex1 });
        xa_air_opt_h_inline_rpo_loop(tail(rpo), blocks, orig_nb, caller_name, caller_caps, cand_map, fn_fix_m, u1, vt1, cnt1, ub1, bc1, nbid1, rsub1, add1, nblks_m, nex)
    }
}

/// Converts a block vector into a reversed list for O(N) appending of newly cloned inline blocks.
pub fn xa_air_opt_vec_to_rev_list(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_vec_to_rev_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Appends newly cloned callee and continuation blocks in ID order onto the caller's block vector.
pub fn xa_air_opt_h_inline_append_extra(b: Val, end_b: Val, extra_blks_m: Val, acc: Val) -> Val {
    if (b >= end_b) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_h_inline_append_extra(al_wrap((b + 1)), end_b, extra_blks_m, cons(extra_blks_m.get(b), acc))
    }
}

/// Runs bounded leaf and small-DAG AIR-H inlining on one caller function and rebuilds metadata if modified.
pub fn xa_air_opt_h_inline_fn(fn_: Val, cand_map: Val, fn_fix_m: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb <= 0) ||
        al_truthy(&(xa_air_opt_h_inline_pinned_p(fn_))) ||
        (!(al_truthy(&(xa_air_opt_h_inline_has_site_p(blocks, 0, nb, cand_map, xa_air_fn_name(fn_))))))) {
        fn_
    } else {
        let valtbl = {
            let v = xa_air_fn_valtbl(fn_);
            if mapp(v) {
                v
            } else {
                HashMap::new()
            }
        };
        let used_names = valtbl;
        let used_bnames = xa_air_opt_h_inline_seed_bnames(blocks, 0, nb, HashMap::new());
        let caller_caps = {
            let c = xa_air_fn_caps(fn_);
            if numberp(c) {
                c
            } else {
                0
            }
        };
        let rpo = (if (nb == 1) { vec![0] } else { head(xa_air_opt_blks_rpo(blocks, xa_air_fn_blkidx(fn_))) });
        let rr = xa_air_opt_h_inline_rpo_loop(rpo, blocks, nb, xa_air_fn_name(fn_), caller_caps, cand_map, fn_fix_m, used_names, valtbl, 0, used_bnames, 0, nb, HashMap::new(), 0, HashMap::new(), HashMap::new());
        let ret_subst = nth(0, rr);
        let blks_m = nth(1, rr);
        let extra_blks_m = nth(2, rr);
        let end_bid = nth(3, rr);
        if ((blks_m.len() == 0) && (extra_blks_m.len() == 0) && (ret_subst.len() == 0)) {
            fn_
        } else {
            let blks0 = if (blks_m.len() == 0) {
                blocks
            } else {
                xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None)
            };
            let blks1 = if (extra_blks_m.len() == 0) {
                blks0
            } else {
                xa_air_opt_h_inline_append_extra(nb, end_bid, extra_blks_m, xa_air_opt_vec_to_rev_list(blks0, 0, blks0.len(), None))
            };
            let blks2 = if (ret_subst.len() == 0) {
                blks1
            } else {
                xa_air_opt_apply_subst_blks(blks1, 0, blks1.len(), ret_subst, None)
            };
            xa_air_opt_rebuild_fn(
                (if (ret_subst.len() == 0) { fn_ } else { xa_dws_h_subst_locals(fn_, ret_subst) }),
                blks2
            )
        }
    }
}

/// Applies AIR-H inlining to every function in a module's function list, preserving list identity when unchanged.
pub fn xa_air_opt_h_inline_fns_loop(fns: Val, orig: Val, cand_map: Val, fn_fix_m: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(fns);
        let nfn = xa_air_opt_h_inline_fn(fn_, cand_map, fn_fix_m);
        xa_air_opt_h_inline_fns_loop(tail(fns), orig, cand_map, fn_fix_m, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// Linear scan over one block's instructions for a direct `call` or `call.u` opcode.
pub fn xa_air_opt_h_fn_insts_have_call_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        ((op == "call") || (op == "call.u"))
    })) {
        true
    } else {
        xa_air_opt_h_fn_insts_have_call_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when one block's instruction stream or terminator contains a `call`/`call.u`/`tailcall`/`tailcall.u` site.
pub fn xa_air_opt_h_fn_blk_has_call_site_p(blk: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if ((!term.is_none()) &&
        al_truthy(&({
            let top = xa_air_term_op(term).to_string();
            ((top == "tailcall") || (top == "tailcall.u"))
        }))) {
        true
    } else {
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_h_fn_insts_have_call_p(insts, 0, insts.len())
    }
}

/// Tail-recursive block loop backing `xa-air-opt-h-fn-leaf-only-p`.
pub fn xa_air_opt_h_fn_leaf_only_blks(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else if al_truthy(&(xa_air_opt_h_fn_blk_has_call_site_p(al_vec_ref(blocks, b)))) {
        None
    } else {
        xa_air_opt_h_fn_leaf_only_blks(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when a callee is a leaf: no `call`/`call.u` insts and no `tailcall`/`tailcall.u` terminators.
/// Required by `xa-air-opt-h-tc-devirt-ok-p`: rewriting a caller's `(tailcall callee ...)` into
/// `(call callee ...) + (ret result)` is only sound when callee cannot reach back into the caller
/// (preserving mutual tail recursion such as `even-p` <-> `odd-p` after the W6A fast-path / cold
/// -slow-path extension relaxed `xa-air-opt-h-inline-term-ok-p` to accept non-self tailcalls).
pub fn xa_air_opt_h_fn_leaf_only_p(fn_: Val) -> Val {
    xa_air_opt_h_fn_leaf_only_blks(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len())
}

/// True when `callee` is a pure/ffi, non-forbidden acyclic LEAF callee (1..4 returns) whose tailcall may be
/// devirtualized into `call` + `ret` so the inliner can splice it. Callsite still requires `(null attrs)` for guards.
pub fn xa_air_opt_h_tc_devirt_ok_p(callee: Val, caller_caps: Val) -> Val {
    if (!callee.is_none()) {
        if (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(callee)))) {
            if al_truthy(&({
                    let cc = {
                        let c = xa_air_fn_caps(callee);
                        if numberp(c) {
                            c
                        } else {
                            0
                        }
                    };
                    (if ((cc == 0) || (cc == 512)) { xa_air_cap_allowed_p(cc, caller_caps) } else { None })
                })) {
                if al_truthy(&({
                        let nr = xa_list_len(xa_air_fn_rets(callee));
                        ((nr >= 1) && (nr <= 4))
                    })) {
                    xa_air_opt_h_fn_leaf_only_p(callee)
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

/// Allocates fresh `tcd_N` destinations and `(var tcd_N)` operands matching `rets` for tailcall devirtualization.
// local
fn xa_air_opt_h_tc_devirt_dsts(rets: Val, used_names: Val, cnt: Val, dsts_acc: Val, vars_acc: Val) -> Val {
    if rets.is_none() {
        vec![reverse(dsts_acc), reverse(vars_acc), used_names, cnt]
    } else {
        let fr = xa_air_opt_fresh_var("tcd_", cnt, used_names);
        let nm = head(fr);
        xa_air_opt_h_tc_devirt_dsts(tail(rets), map_put(used_names, nm, true), tail(fr), cons(vec![nm, head(rets), None], dsts_acc), cons(vec![sym("var"), nm], vars_acc))
    }
}

/// Rewrites one eligible `(tailcall (sym <leaf>) args...)` (1..4 exact-matching returns) into a trailing `call`
/// (carrying `(attr mv-exact t)` for 2..4 returns) plus `(ret tcd_0 ...)`. Returns `(blk used-names cnt)`.
pub fn xa_air_opt_h_tc_devirt_blk(blk: Val, caller_name: Val, caller_caps: Val, caller_rets: Val, cand_map: Val, used_names: Val, cnt: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if term.is_none() {
        vec![blk, used_names, cnt]
    } else {
        let opstr = xa_air_term_op(term).to_string();
        let is_tc = ((opstr == "tailcall") || (opstr == "tailcall.u"));
        let targs = (if al_truthy(&(is_tc)) { xa_air_term_args(term) } else { None });
        let first = (if pairp(targs) { head(targs) } else { None });
        let cnm = if (al_truthy(&(is_tc)) && (!first.is_none()) && al_eq(xa_air_v_op_tag(first), sym("imm-sym"))) {
            xa_air_v_op_arg1(first).to_string()
        } else {
            None
        };
        let callee = (if (cnm.is_none() || (cnm == caller_name)) { None } else { cand_map.get(cnm) });
        let nr = xa_list_len(caller_rets);
        let ok = if (!callee.is_none()) {
            if xa_air_term_attrs(term).is_none() {
                if al_truthy(&(xa_air_opt_h_tc_devirt_ok_p(callee, caller_caps))) {
                    ((nr >= 1) && ((nr <= 4) && (caller_rets == xa_air_fn_rets(callee))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            vec![blk, used_names, cnt]
        } else {
            let tsrc = xa_air_term_src(term);
            let dr = xa_air_opt_h_tc_devirt_dsts(caller_rets, used_names, cnt, None, None);
            let cattrs = (if (nr >= 2) { vec![vec!["mv-exact", true]] } else { None });
            let call_ins = xa_air_mk_inst(nth(0, dr), "call", targs, None, tsrc, cattrs);
            let old_insts = xa_air_blk_insts(blk);
            let new_insts = xa_air_list_to_vec(reverse(cons(call_ins, xa_air_opt_vec_to_rev_list(old_insts, 0, old_insts.len(), None))));
            let new_term = xa_air_mk_term("ret", nth(1, dr), tsrc, None);
            let new_blk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                new_insts,
                new_term,
                xa_air_blk_attrs(blk)
            );
            vec![new_blk, nth(2, dr), nth(3, dr)]
        }
    }
}

/// Walk every block of `fn` running `xa-air-opt-h-tc-devirt-blk`; if any changed, rebuild the function.
pub fn xa_air_opt_h_tc_devirt_fn_loop(blocks: Val, i: Val, n: Val, caller_name: Val, caller_caps: Val, caller_rets: Val, cand_map: Val, used_names: Val, cnt: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), chg]
    } else {
        let blk = al_vec_ref(blocks, i);
        let dr = xa_air_opt_h_tc_devirt_blk(blk, caller_name, caller_caps, caller_rets, cand_map, used_names, cnt);
        let nb = nth(0, dr);
        xa_air_opt_h_tc_devirt_fn_loop(blocks, al_wrap((i + 1)), n, caller_name, caller_caps, caller_rets, cand_map, nth(1, dr), nth(2, dr), cons(nb, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nb, blk))) }))
    }
}

/// Apply the tailcall-to-call+ret devirtualization across one caller's blocks and rebuild metadata if changed.
pub fn xa_air_opt_h_tc_devirt_fn(fn_: Val, cand_map: Val) -> Val {
    if (al_truthy(&(xa_air_opt_h_inline_pinned_p(fn_))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "var-results")))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let cc = {
            let c = xa_air_fn_caps(fn_);
            if numberp(c) {
                c
            } else {
                0
            }
        };
        let used = {
            let v = xa_air_fn_valtbl(fn_);
            if mapp(v) {
                v
            } else {
                HashMap::new()
            }
        };
        let dr = xa_air_opt_h_tc_devirt_fn_loop(blocks, 0, nb, xa_air_fn_name(fn_), cc, xa_air_fn_rets(fn_), cand_map, used, 0, None, None);
        if (nth(1, dr)).is_none() {
            fn_
        } else {
            xa_air_opt_rebuild_fn(fn_, nth(0, dr))
        }
    }
}

/// Devirt every function in the module list before the main inliner runs, preserving list identity when unchanged.
pub fn xa_air_opt_h_tc_devirt_fns_loop(fns: Val, orig: Val, cand_map: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            orig
        }
    } else {
        let fn_ = head(fns);
        let nfn = xa_air_opt_h_tc_devirt_fn(fn_, cand_map);
        xa_air_opt_h_tc_devirt_fns_loop(tail(fns), orig, cand_map, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

/// At -O2 (`loop-opt`), fold + simplify single-pred block params/merges on changed functions.
// local
fn xa_air_opt_h_inline_fold_one(fn_: Val) -> Val {
    let f1 = xa_air_opt_h_fn_with_literals(fn_, None);
    let bs = xa_air_fn_blocks(f1);
    let nb = bs.len();
    if ((nb <= 1) || al_truthy(&(xa_air_opt_has_handler_p(bs, 0, nb)))) {
        f1
    } else {
        let sc = xa_air_opt_l_simp_cfg_core(bs, bs, xa_air_fn_blkidx(f1), xa_air_fn_valtbl(f1), None, None, true);
        if (nth(2, sc)).is_none() {
            f1
        } else {
            xa_air_opt_h_fn_with_literals(xa_air_opt_rebuild_fn_bi(f1, nth(0, sc), nth(1, sc)), None)
        }
    }
}

// local
fn xa_air_opt_h_inline_fold_o2(old: Val, new: Val, acc: Val, chg: Val) -> Val {
    if (old.is_none() || new.is_none()) {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let f0 = head(old);
        let f1 = head(new);
        let nf = if ((!(al_eq(f0, f1))) && al_truthy(&(xa_air_ipa_loop_opt_p(f1)))) {
            xa_air_opt_h_inline_fold_one(f1)
        } else {
            f1
        };
        xa_air_opt_h_inline_fold_o2(tail(old), tail(new), cons(nf, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nf, f1))) }))
    }
}

/// Bounded multi-pass AIR-H local inlining loop (2 passes at -O1, up to 4 with inter-pass fold at -O2).
// local
fn xa_air_opt_h_inline_pass_loop(funcs: Val, data_kinds: Val, rets_map: Val, cand_map: Val, rem: Val) -> Val {
    if ((rem <= 0) || (cand_map.len() == 0)) {
        funcs
    } else {
        let devirt_fns = xa_air_opt_par_tc_devirt_fns(funcs, funcs, cand_map);
        let cand_map2 = if al_eq(devirt_fns, funcs) {
            cand_map
        } else {
            xa_air_opt_h_inline_update_cands(funcs, devirt_fns, data_kinds, rets_map, cand_map)
        };
        let fix_m = if al_truthy(&(xa_air_opt_h_mv_cands_p(map_keys(cand_map2), cand_map2))) {
            xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(devirt_fns, None))
        } else {
            HashMap::new()
        };
        let pass1 = xa_air_opt_h_inline_fns_loop(devirt_fns, devirt_fns, cand_map2, fix_m, None, None);
        if (al_eq(pass1, devirt_fns) || (rem <= 1)) {
            pass1
        } else {
            let p1f0 = xa_air_opt_h_inline_fold_o2(devirt_fns, pass1, None, None);
            let pass1b = (if p1f0.is_none() { pass1 } else { p1f0 });
            let cand_next = xa_air_opt_h_inline_update_cands(devirt_fns, pass1b, data_kinds, rets_map, cand_map2);
            xa_air_opt_h_inline_pass_loop(pass1b, data_kinds, rets_map, cand_next, al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_opt_h_inline_local_fns(funcs: Val, data_kinds: Val) -> Val {
    let rets_map = xa_air_opt_h_inline_build_rets_map(funcs, HashMap::new());
    let cand_map = xa_air_opt_h_inline_build_cands_loop(funcs, data_kinds, rets_map, HashMap::new());
    xa_air_opt_h_inline_pass_loop(funcs, data_kinds, rets_map, cand_map, (if al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs))) { 4 } else { 2 }))
}

/// Resolve a statically made closure through the caller's SSA table, without following phi or mutable loads.
pub fn xa_air_opt_h_known_clo_origin(opnd: Val, caller: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ve = xa_air_fn_valtbl(caller).get(xa_air_v_op_arg1(opnd));
        if (ve.is_none() || (!(nth(5, ve) == "h.clo.new"))) {
            None
        } else {
            al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(caller), nth(3, ve))), nth(4, ve))
        }
    }
}

/// Recognize the fixed-arity, capture-free, scalar closure ABI that is interchangeable with a direct call.
pub fn xa_air_opt_h_known_clo_call(args: Val, caller: Val, targets: Val) -> Val {
    let origin = xa_air_opt_h_known_clo_origin(head(args), caller);
    let ca = (if origin.is_none() { None } else { xa_air_inst_args(origin) });
    if (ca.is_none() || pairp(tail(ca))) {
        None
    } else {
        let callee = targets.get(xa_air_v_callee_name(ca));
        if ((!callee.is_none()) &&
            al_truthy(&(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(callee), xa_air_fn_valtbl(caller))))) {
            cons(head(ca), tail(args))
        } else {
            None
        }
    }
}

/// Keep only semantic-free dynamic call attributes; never bypass an explicit noinline or effect override.
pub fn xa_air_opt_h_known_clo_attrs_p(attrs: Val) -> Val {
    (
        attrs.is_none() ||
        (
            tail(attrs).is_none() &&
            (pairp(head(attrs)) && ((head(head(attrs)) == "pure") || (head(attrs) == vec!["cap", "dyn"])))
        )
    )
}

/// Scan only instructions which might call a closure, avoiding operand/destination loads on other ops.
pub fn xa_air_opt_h_known_clo_inst(ins: Val, caller: Val, targets: Val) -> Val {
    let op = xa_air_inst_op(ins);
    if ((op == "call.clo") ||
        ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_b_funcall"))) {
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let cargs = (if (op == "call.clo") { args } else { tail(args) });
        if (pairp(cargs) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)) == "val") &&
            al_truthy(&(xa_air_opt_h_known_clo_attrs_p(xa_air_inst_attrs(ins))))) {
            let direct = xa_air_opt_h_known_clo_call(cargs, caller, targets);
            if direct.is_none() {
                ins
            } else {
                xa_air_mk_inst(dsts, "call", direct, xa_air_inst_facts(ins), xa_air_inst_src(ins), None)
            }
        } else {
            ins
        }
    } else {
        ins
    }
}

/// A scalar closure target already clears the MV marker. Keep actual type guards and their error order.
pub fn xa_air_opt_h_known_clo_term(term: Val, caller: Val, targets: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term) == "tailcall.clo")) {
        let attrs = xa_air_term_attrs(term);
        let guard = xa_air_v_get_attr(attrs, "ret-guard");
        let rest = (if (pairp(head(attrs)) && (head(head(attrs)) == "ret-guard")) { tail(attrs) } else { attrs });
        let direct = if al_truthy(&(xa_air_opt_h_known_clo_attrs_p(rest))) {
            xa_air_opt_h_known_clo_call(xa_air_term_args(term), caller, targets)
        } else {
            None
        };
        if direct.is_none() {
            term
        } else {
            xa_air_mk_term(
                "tailcall",
                direct,
                xa_air_term_src(term),
                if (guard.is_none() || (tail(guard) == "any")) {
                    None
                } else {
                    vec![vec!["ret-guard", tail(guard)]]
                }
            )
        }
    } else {
        term
    }
}

/// Rewrite known closure dispatches in one block; preserve the original vector on no change.
pub fn xa_air_opt_h_known_clo_insts(insts: Val, i: Val, n: Val, caller: Val, targets: Val, acc: Val, changed: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(changed)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            insts
        }
    } else {
        let ins = al_vec_ref(insts, i);
        let next = xa_air_opt_h_known_clo_inst(ins, caller, targets);
        xa_air_opt_h_known_clo_insts(insts, al_wrap((i + 1)), n, caller, targets, cons(next, acc), (if al_truthy(&(changed)) { changed } else { (!(al_eq(ins, next))) }))
    }
}

/// Find a local scalar tail target whose ABI already clears the multiple-value marker.
pub fn xa_air_opt_h_scalar_tail_target(term: Val, targets: Val) -> Val {
    let op = xa_air_term_op(term);
    if ((op == "tailcall") || (op == "tailcall.u")) {
        targets.get(xa_air_v_callee_name(xa_air_term_args(term)))
    } else {
        None
    }
}

/// Drop only the truncation-only guard on a fixed scalar target; preserve all real type guards.
pub fn xa_air_opt_h_scalar_tail_term(term: Val, targets: Val) -> Val {
    if ((!term.is_none()) &&
        (xa_air_term_attrs(term) == vec![vec!["ret-guard", "any"]]) &&
        al_truthy(&(xa_air_opt_h_scalar_tail_target(term, targets)))) {
        xa_air_mk_term(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_src(term), None)
    } else {
        term
    }
}

/// Collect only changed blocks so a function with no specialized calls needs no metadata rebuild.
pub fn xa_air_opt_h_known_clo_blks(blocks: Val, b: Val, nb: Val, caller: Val, targets: Val, changes: Val) -> Val {
    if (b >= nb) {
        changes
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let i1 = xa_air_opt_h_known_clo_insts(insts, 0, insts.len(), caller, targets, None, None);
        let t1 = xa_air_opt_h_scalar_tail_term(xa_air_opt_h_known_clo_term(term, caller, targets), targets);
        xa_air_opt_h_known_clo_blks(blocks, al_wrap((b + 1)), nb, caller, targets, if (al_eq(insts, i1) && al_eq(term, t1)) {
            changes
        } else {
            map_put(changes, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), i1, t1, xa_air_blk_attrs(blk)))
        })
    }
}

/// Drop an unused known static closure. M4b materializes it as an address, not a heap allocation.
pub fn xa_air_opt_h_known_clo_dead_p(ins: Val, uses: Val, targets: Val) -> Val {
    if (xa_air_inst_op(ins) == "h.clo.new") {
        if tail(xa_air_inst_args(ins)).is_none() {
            if targets.contains_key(xa_air_v_callee_name(xa_air_inst_args(ins))) {
                xa_air_opt_all_dsts_unused_p(xa_air_inst_dsts(ins), uses)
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

/// Keep every live closure and all potentially allocating captured closures in the rebuilt block.
pub fn xa_air_opt_h_known_clo_live_insts(insts: Val, i: Val, n: Val, uses: Val, targets: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_h_known_clo_live_insts(insts, al_wrap((i + 1)), n, uses, targets, if al_truthy(&(xa_air_opt_h_known_clo_dead_p(ins, uses, targets))) {
            acc
        } else {
            cons(ins, acc)
        })
    }
}

/// Remove now-unused static closure materializations only after counting uses across the whole rewritten CFG.
pub fn xa_air_opt_h_known_clo_live_blks(blocks: Val, b: Val, nb: Val, uses: Val, targets: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let next = xa_air_opt_h_known_clo_live_insts(insts, 0, insts.len(), uses, targets, None);
        xa_air_opt_h_known_clo_live_blks(blocks, al_wrap((b + 1)), nb, uses, targets, cons(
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
    }
}

/// Keep the original function when dispatch cannot be made direct.
pub fn xa_air_opt_h_known_clo_fn(fn_: Val, targets: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let changes = xa_air_opt_h_known_clo_blks(blocks, 0, nb, fn_, targets, HashMap::new());
    if (changes.len() == 0) {
        fn_
    } else {
        let rewritten = xa_air_opt_h_merge_blks(blocks, 0, nb, changes, None);
        let uses = xa_air_opt_count_uses_blks(rewritten, 0, nb, HashMap::new());
        xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_known_clo_live_blks(rewritten, 0, nb, uses, targets, None))
    }
}

/// Index closure targets as well as non-variadic scalar direct callees in the current namespace.
pub fn xa_air_opt_h_known_clo_targets(funcs: Val, targets: Val) -> Val {
    if funcs.is_none() {
        targets
    } else {
        let fn_ = head(funcs);
        let rets = xa_air_fn_rets(fn_);
        xa_air_opt_h_known_clo_targets(tail(funcs), if ((rets == vec!["val"]) &&
                (xa_air_fn_caps(fn_) == 0) &&
                (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_))))) {
            map_put(targets, xa_air_fn_name(fn_), fn_)
        } else {
            targets
        })
    }
}

/// Apply static dispatch before inlining so newly direct calls can also be spliced.
pub fn xa_air_opt_h_known_clo_fns(funcs: Val, targets: Val, acc: Val) -> Val {
    if funcs.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_known_clo_fns(tail(funcs), targets, cons(xa_air_opt_h_known_clo_fn(head(funcs), targets), acc))
    }
}

/// Specialize static closures among local AIR-H definitions.
pub fn xa_air_opt_h_known_clo_local(funcs: Val) -> Val {
    let targets = xa_air_opt_h_known_clo_targets(funcs, HashMap::new());
    if (targets.len() == 0) {
        funcs
    } else {
        xa_air_opt_par_known_clo_fns(funcs, targets)
    }
}

/// Collects 2..4-return multi-value inline candidates for the post-IPA-ret-SROA inlining round.
// local
fn xa_air_opt_h_inline_mv_cands(fns: Val, data_kinds: Val, rets_map: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nr = xa_list_len(xa_air_fn_rets(fn_));
        let blks = xa_air_fn_blocks(fn_);
        let ok = if (nr >= 2) {
            if (nr <= 4) {
                if al_truthy(&(xa_air_opt_h_inline_callee_ok_p(fn_, data_kinds))) {
                    xa_air_opt_h_inline_tc_rets_match_p(blks, 0, blks.len(), xa_air_fn_rets(fn_), rets_map)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_air_opt_h_inline_mv_cands(tail(fns), data_kinds, rets_map, (if al_truthy(&(ok)) { map_put(acc, xa_air_fn_name(fn_), fn_) } else { acc }))
    }
}

/// Post-IPA-ret-SROA `-O2` pass: inlines newly created/eligible 2..4-return multi-value helpers before ABI promotion,
/// under `keep-frames` (a ret-SROA clone calling its recursive owner must keep that frame in runtime backtraces).
// local
fn xa_air_opt_h_inline_mv_post_fns(funcs: Val, data_kinds: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_par_any_loop_opt_p(funcs)))) {
        funcs
    } else {
        let dk = map_put(data_kinds, sym("keep-frames"), true);
        let rets_map = xa_air_opt_h_inline_build_rets_map(funcs, HashMap::new());
        let cand_map = xa_air_opt_h_inline_mv_cands(funcs, dk, rets_map, HashMap::new());
        if (cand_map.len() == 0) {
            funcs
        } else {
            xa_air_opt_h_inline_pass_loop(funcs, dk, rets_map, cand_map, 2)
        }
    }
}

/// Specialize known scalar calls, local closures, IPA HOFs, inlining, IPA return-value SROA, post-SROA MV inlining,
/// and W13-B ABI promotion (x86-64 `-O2` M4b path; may clone non-tail direct calls).
pub fn xa_air_opt_h_inline_m4b_fns(funcs: Val, data_kinds: Val) -> Val {
    xa_air_ipa_plist_mod(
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
}

/// True when any function in `fns` carries the `wasm-compact` attribute.
// local
fn xa_air_opt_h_any_compact_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "wasm-compact"))) {
        true
    } else {
        xa_air_opt_h_any_compact_p(tail(fns))
    }
}

/// Public AIR-H module inline entry (`keep-frames` preserves non-tail backtrace frames; `--wasm-compact` skips bloat).
pub fn xa_air_opt_h_inline_mod(hmod: Val) -> Val {
    if (!(pairp(hmod) && al_eq(head(hmod), sym("air-mod")))) {
        hmod
    } else {
        let funcs = xa_air_mod_funcs(hmod);
        let compact_p = xa_air_opt_h_any_compact_p(funcs);
        let data_kinds = map_put(xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(hmod), HashMap::new()), sym("keep-frames"), true);
        let nfuns = if al_truthy(&(compact_p)) {
            xa_air_opt_h_mv_stamp_fns_dk(xa_air_sroa_clo_fns(funcs, data_kinds), data_kinds)
        } else {
            xa_air_ipa_plist_mod(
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
        };
        if al_eq(nfuns, funcs) {
            hmod
        } else {
            xa_air_mk_mod(xa_air_mod_name(hmod), xa_air_mod_data(hmod), nfuns, xa_air_mod_attrs(hmod))
        }
    }
}

/// Public AIR-H Entry Points
/// Maps each non-entry empty passthrough block's name to its jump target, the index that drives
/// passthrough-only threading of empty join wrappers (such as `els_1 -> jump ifj_3`).
pub fn xa_air_opt_h_build_pt_map(blocks: Val, b: Val, nb: Val, pt_m: Val) -> Val {
    if (b >= nb) {
        pt_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let pt = (if (b == 0) { None } else { xa_air_opt_l_passthru_target(blk) });
        xa_air_opt_h_build_pt_map(blocks, al_wrap((b + 1)), nb, (if pt.is_none() { pt_m } else { map_put(pt_m, xa_air_blk_name(blk), pt) }))
    }
}

/// Eliminates trivial empty passthrough blocks in AIR-H before fact narrowing and GVN, so empty join
/// wrappers do not destroy branch facts or GVN availability across short-circuit `(and ...)` / `(or ...)` paths.
pub fn xa_air_opt_h_passthru_core(blocks: Val) -> Val {
    let nb = blocks.len();
    let pt_m = xa_air_opt_h_build_pt_map(blocks, 0, nb, HashMap::new());
    if (pt_m.len() == 0) {
        cons(blocks, None)
    } else {
        xa_air_opt_l_thread_blks_opt(blocks, 0, nb, pt_m, HashMap::new(), true, None, None)
    }
}

/// Registers newly appended PRE edge-split blocks into `blkidx` without scanning unchanged blocks.
pub fn xa_air_opt_h_pre_blkidx(blocks: Val, i: Val, nb: Val, blkidx: Val) -> Val {
    if (i >= nb) {
        blkidx
    } else {
        xa_air_opt_h_pre_blkidx(blocks, al_wrap((i + 1)), nb, map_put(blkidx, xa_air_blk_name(al_vec_ref(blocks, i)), i))
    }
}

/// Runs the full AIR-H optimization pipeline on a single function (passthrough cleanup, fact narrowing,
/// GVN + jump threading, read-only PRE on threaded joins, constant folding, pruning, DCE, and iterative
/// refolding over any CFG whose joins lost predecessors until no further branch folds).
pub fn xa_air_opt_h_fn_with_literals(fn_: Val, literals: Val) -> Val {
    let blocks0 = xa_air_fn_blocks(fn_);
    let blkidx0 = xa_air_fn_blkidx(fn_);
    let valtbl0 = xa_air_fn_valtbl(fn_);
    let mv_m = xa_air_opt_h_mv_map_of(fn_, literals);
    let pt = xa_air_opt_h_passthru_core(blocks0);
    let fr = xa_air_opt_h_facts_with_rpo_mv(head(pt), blkidx0, mv_m);
    let rr0 = nth(2, fr);
    let nbh = (nth(0, fr)).len();
    let has_hnd = (if (nbh <= 1) { None } else { xa_air_opt_has_handler_p(nth(0, fr), 0, nbh) });
    let gv = xa_air_opt_gvn_jt(nth(0, fr), blkidx0, rr0, true, valtbl0, has_hnd, true);
    let pre = if al_truthy(&(nth(2, gv))) {
        xa_air_opt_h_pre_after_jt(nth(0, gv), blkidx0, valtbl0, has_hnd)
    } else {
        cons(nth(0, gv), None)
    };
    let pre_chg = tail(pre);
    let pre_blks = head(pre);
    let blkidx1 = if (al_truthy(&(pre_chg)) && (pre_blks.len() > nbh)) {
        xa_air_opt_h_pre_blkidx(pre_blks, nbh, pre_blks.len(), blkidx0)
    } else {
        blkidx0
    };
    let gv_rr = (if al_truthy(&(pre_chg)) { None } else { nth(3, gv) });
    let cr = xa_air_opt_h_cfold_with_rpo(pre_blks, blkidx1, (if gv_rr.is_none() { None } else { head(gv_rr) }), literals);
    let pr = xa_air_opt_prune_unreachable_with_rpo(
        head(cr),
        blkidx1,
        (if (al_truthy(&(pre_chg)) || al_truthy(&(tail(cr)))) { None } else { gv_rr })
    );
    let has_hcase = if (!al_truthy(&(has_hnd))) {
        if ((nth(0, pr)).len() > 1) {
            if (!(al_eq(nth(3, pr), (if gv_rr.is_none() { None } else { head(gv_rr) })))) {
                xa_air_opt_rpo_has_hcase_p(nth(3, pr), nth(0, pr))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let dr = xa_air_opt_dce_after_prune(pr, (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase }));
    let rf = if (al_truthy(&(tail(pt))) ||
            al_truthy(&(nth(2, gv))) ||
            al_truthy(&(pre_chg)) ||
            al_truthy(&(tail(cr))) ||
            al_truthy(&(nth(2, pr)))) {
        xa_air_opt_h_refold_loop(head(dr), nth(1, pr), al_wrap((head(dr).len() + 2)), None, literals, mv_m)
    } else {
        None
    };
    if (pairp(rf) && al_truthy(&(nth(1, rf)))) {
        xa_air_opt_rebuild_fn_bi(fn_, nth(0, rf), nth(2, rf))
    } else if (al_truthy(&(tail(pt))) ||
        al_truthy(&(nth(1, fr))) ||
        al_truthy(&(nth(1, gv))) ||
        al_truthy(&(pre_chg)) ||
        al_truthy(&(tail(cr))) ||
        al_truthy(&(nth(2, pr))) ||
        al_truthy(&(tail(dr)))) {
        xa_air_opt_rebuild_fn_bi(fn_, head(dr), nth(1, pr))
    } else {
        fn_
    }
}

/// Optimizes an isolated function (after `-O2` SROA) without information about the module's data declarations.
pub fn xa_air_opt_h_fn(fn_: Val) -> Val {
    xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn(fn_), None)
}

/// Further AIR-H fact rounds over a CFG that the first round threaded, folded or pruned: a join that lost predecessors
/// gives its parameters the facts of the remaining edge arguments, so type tests that only now became decidable fold,
/// and cfold, pruning and DCE drop their dead tag-dispatch blocks (whose header or field loads on a now statically known
/// kind the AIR verifier rejects). Returns (blocks . changed).
pub fn xa_air_opt_h_refold(blocks: Val, blkidx: Val) -> Val {
    let r = xa_air_opt_h_refold_loop(blocks, blkidx, al_wrap((blocks.len() + 2)), None, None, None);
    cons(nth(0, r), nth(1, r))
}

/// One refold round (facts, cfold, pruning, DCE), repeated while its cfold turns a `br` into a `jump` (pruning only
/// follows such a fold): a join that fold strips of a predecessor gets its new facts from the next round's fact pass.
/// Each repeat removes a `br`, so the rounds stay below the block count `fuel` starts from and reach the fixed point.
/// Returns (blocks changed blkidx), `chg` saying an earlier round changed them and `blkidx` indexing the result.
pub fn xa_air_opt_h_refold_loop(blocks: Val, blkidx: Val, fuel: i64, chg: Val, literals: Val, mv_m: Val) -> Val {
    let fr = xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, mv_m);
    let rr = nth(2, fr);
    if (nth(1, fr)).is_none() {
        vec![blocks, chg, blkidx]
    } else {
        let fb = nth(0, fr);
        let cr = xa_air_opt_h_cfold_with_rpo(fb, blkidx, (if rr.is_none() { None } else { head(rr) }), literals);
        let pr = xa_air_opt_prune_unreachable_with_rpo(
            head(cr),
            blkidx,
            (if al_truthy(&(tail(cr))) { None } else { rr })
        );
        let dr = xa_air_opt_dce_with_rpo(nth(0, pr), nth(1, pr), nth(3, pr));
        if ((fuel > 0) &&
            (al_truthy(&(nth(2, pr))) ||
                (al_truthy(&(tail(cr))) && al_truthy(&(xa_air_opt_h_term_folded_p(fb, head(cr), 0, fb.len())))))) {
            xa_air_opt_h_refold_loop(head(dr), nth(1, pr), al_wrap((fuel - 1)), true, literals, mv_m)
        } else {
            vec![head(dr), true, nth(1, pr)]
        }
    }
}

/// Tests whether AIR-H constant folding turned a terminator of blocks `b`..`nb`-1 into a jump: cfold keeps every
/// terminator it does not fold `eq` to the one it read, so an identity change marks a removed CFG edge.
pub fn xa_air_opt_h_term_folded_p(old: Val, new: Val, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if (!(al_eq(xa_air_blk_term(al_vec_ref(old, b)), xa_air_blk_term(al_vec_ref(new, b))))) {
        true
    } else {
        xa_air_opt_h_term_folded_p(old, new, al_wrap((b + 1)), nb)
    }
}

/// Applies the per-function AIR-H optimization pipeline across a module's function list: the same SROA, box
/// forwarding (with the H-to-L data kinds `dk`) and tag threading as native lowering (`xa-air-opt-h-fn-dk`).
pub fn xa_air_opt_h_fns_loop(fns: Val, literals: Val, dk: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_h_fns_loop(tail(fns), literals, dk, cons(xa_air_opt_h_fn_dk_lit(head(fns), dk, literals), acc))
    }
}

/// Runs the AIR-H module optimization pipeline: optional inlining, per-function passes, a second inline+cfold
/// round so freshly-folded constants (such as devirted tailcalls now returning a `h.const (data vec_N)` leaf
/// through a 1-block pure ADT constructor) can further propagate, and an effect fixpoint.
pub fn xa_air_opt_h_mod_opts(hmod: Val, no_inline_p: Val) -> Val {
    if (!(pairp(hmod) && al_eq(head(hmod), sym("air-mod")))) {
        xa_air_err("xa-air-opt-h-mod: expected air-mod record")
    } else {
        let kinds = xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(hmod), HashMap::new());
        let literals = kinds.get(sym("literal-vecs"));
        let dk = xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod), HashMap::new());
        let hmod1 = (if al_truthy(&(no_inline_p)) { hmod } else { xa_air_opt_h_inline_mod(hmod) });
        let lit1 = xa_air_opt_h_mv_attach_literals(literals, xa_air_mod_funcs(hmod1));
        let fns1 = xa_air_opt_par_h_fns(xa_air_mod_funcs(hmod1), lit1, dk);
        let hmod2 = if al_truthy(&(no_inline_p)) {
            hmod1
        } else {
            xa_air_opt_h_inline_mod(xa_air_mk_mod(xa_air_mod_name(hmod1), xa_air_mod_data(hmod1), fns1, xa_air_mod_attrs(hmod1)))
        };
        let lit2 = if al_truthy(&(no_inline_p)) {
            lit1
        } else {
            xa_air_opt_h_mv_attach_literals(literals, xa_air_mod_funcs(hmod2))
        };
        let fns2 = if al_truthy(&(no_inline_p)) {
            fns1
        } else {
            xa_air_opt_par_h_fns(xa_air_mod_funcs(hmod2), lit2, dk)
        };
        let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod2), "privileged");
        let fns = xa_air_l_fix_effects_opts(fns2, priv_p);
        xa_air_ok(xa_air_mk_mod(xa_air_mod_name(hmod2), xa_air_mod_data(hmod2), fns, xa_air_mod_attrs(hmod2)))
    }
}

/// Public AIR-H module optimizer entry point with bounded inlining enabled.
pub fn xa_air_opt_h_mod(hmod: Val) -> Val {
    xa_air_opt_h_mod_opts(hmod, None)
}

