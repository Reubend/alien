// [Alien pure view (rust) | 126 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Validates every refinement fact in a list against xa-air-fact-valid-p, recording verifier errors.
pub fn xa_air_v_check_facts_list(facts: Val, fn_name: Val, blk_name: Val, src: Val, ctx: Val, errs: Val) -> Val {
    if facts.is_none() {
        errs
    } else {
        let f = head(facts);
        if al_truthy(&(xa_air_fact_valid_p(f))) {
            xa_air_v_check_facts_list(tail(facts), fn_name, blk_name, src, ctx, errs)
        } else {
            xa_air_v_check_facts_list(tail(facts), fn_name, blk_name, src, ctx, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Invalid fact ", format_sexp(f), " on ", ctx)
            ))
        }
    }
}

/// Validates function parameter uniqueness, types, and facts, rejecting imported young or unique facts.
pub fn xa_air_v_check_fn_params(params: Val, seen: Val, fn_name: Val, errs: Val) -> Val {
    if params.is_none() {
        errs
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p);
        let facts = xa_air_v_param_facts(p);
        let e0 = if (!(al_truthy(&(xa_sb_has_p(nm, seen))))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, None, None, concat("Duplicate function param ", nm.to_string()))
        };
        let e1 = if al_truthy(&(xa_air_type_valid_p(ty))) {
            e0
        } else {
            xa_air_v_push_err(
                e0,
                fn_name,
                None,
                None,
                xa_cat4("Invalid type on function param ", nm.to_string(), ": ", format_sexp(ty))
            )
        };
        let e2 = xa_air_v_check_facts_list(facts, fn_name, None, None, concat("function param ", nm.to_string()), e1);
        let e3 = if al_truthy(&(xa_air_v_has_fact_p(facts, "young"))) {
            xa_air_v_push_err(
                e2,
                fn_name,
                None,
                None,
                concat("Function param ", concat(nm.to_string(), " cannot carry imported young fact"))
            )
        } else {
            e2
        };
        let e4 = if al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) {
            xa_air_v_push_err(
                e3,
                fn_name,
                None,
                None,
                concat("Function param ", concat(nm.to_string(), " cannot carry imported unique fact"))
            )
        } else {
            e3
        };
        xa_air_v_check_fn_params(tail(params), xa_sb_put(nm, true, seen), fn_name, e4)
    }
}

/// Validates that every declared return type in a function signature is a well-formed AIR type.
pub fn xa_air_v_check_fn_rets(rets: Val, idx: Val, fn_name: Val, errs: Val) -> Val {
    if rets.is_none() {
        errs
    } else {
        let ty = head(rets);
        let e1 = if al_truthy(&(xa_air_type_valid_p(ty))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                None,
                None,
                xa_cat4("Invalid return type #", idx.to_string(), ": ", format_sexp(ty))
            )
        };
        xa_air_v_check_fn_rets(tail(rets), al_wrap((idx + 1)), fn_name, e1)
    }
}

/// Checks whether every refinement fact in the first list is structurally present in the second.
pub fn xa_air_v_fact_set_eq_loop(fs: Val, other: Val) -> Val {
    if fs.is_none() {
        true
    } else if al_truthy(&(xa_air_v_in_list_p(head(fs), other))) {
        xa_air_v_fact_set_eq_loop(tail(fs), other)
    } else {
        None
    }
}

/// Tests order-independent set equality between two refinement fact lists.
pub fn xa_air_v_facts_eq_p(f1: Val, f2: Val) -> Val {
    if al_truthy(&(xa_air_v_fact_set_eq_loop(f1, f2))) {
        xa_air_v_fact_set_eq_loop(f2, f1)
    } else {
        None
    }
}

/// Verifies that the entry block's parameters match the function signature in count, names, types, and facts.
pub fn xa_air_v_check_entry_params_loop(fparams: Val, eparams: Val, idx: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if (fparams.is_none() && eparams.is_none()) {
        errs
    } else if (fparams.is_none() || eparams.is_none()) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            None,
            "Entry block parameter count does not match function parameter count"
        )
    } else {
        let fp = head(fparams);
        let ep = head(eparams);
        let fnm = xa_air_v_param_name(fp);
        let fty = xa_air_v_param_type(fp);
        let ffacts = xa_air_v_param_facts(fp);
        let enm = xa_air_v_param_name(ep);
        let ety = xa_air_v_param_type(ep);
        let efacts = xa_air_v_param_facts(ep);
        let e1 = if (fnm == enm) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                None,
                xa_cat4(
                    "Entry block param #",
                    idx.to_string(),
                    " name ",
                    xa_cat3(enm.to_string(), " does not match function param ", fnm.to_string())
                )
            )
        };
        let e2 = if (al_truthy(&(xa_air_type_valid_p(fty))) &&
                al_truthy(&(xa_air_type_valid_p(ety))) &&
                al_truthy(&(xa_air_type_eq_p(fty, ety)))) {
            e1
        } else {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                None,
                xa_cat4(
                    "Entry block param ",
                    enm.to_string(),
                    " type ",
                    xa_cat3(format_sexp(ety), " does not match function param type ", format_sexp(fty))
                )
            )
        };
        let e3 = if al_truthy(&(xa_air_v_facts_eq_p(ffacts, efacts))) {
            e2
        } else {
            xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                None,
                concat("Entry block param ", concat(enm.to_string(), " facts do not match function param facts"))
            )
        };
        xa_air_v_check_entry_params_loop(tail(fparams), tail(eparams), al_wrap((idx + 1)), fn_name, blk_name, e3)
    }
}

/// Verifies that every valtbl entry has a valid type, valid facts, and a live defining site in the CFG.
pub fn xa_air_v_check_valtbl_entries(vnames: Val, valtbl: Val, seen_defs: Val, fn_name: Val, errs: Val) -> Val {
    if vnames.is_none() {
        errs
    } else {
        let vn = head(vnames);
        let e = xa_air_v_val_entry(vn, valtbl);
        if e.is_none() {
            xa_air_v_check_valtbl_entries(tail(vnames), valtbl, seen_defs, fn_name, xa_air_v_push_err(errs, fn_name, None, None, concat("Missing valtbl entry for ", vn.to_string())))
        } else {
            let ty = nth(1, e);
            let facts = nth(2, e);
            let e1 = if al_truthy(&(xa_air_type_valid_p(ty))) {
                errs
            } else {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    None,
                    None,
                    xa_cat4("Invalid valtbl type for ", vn.to_string(), ": ", format_sexp(ty))
                )
            };
            let e2 = xa_air_v_check_facts_list(facts, fn_name, None, None, concat("value ", vn.to_string()), e1);
            let e3 = if (!(al_truthy(&(xa_sb_has_p(vn, seen_defs))))) {
                xa_air_v_push_err(
                    e2,
                    fn_name,
                    None,
                    None,
                    concat("Orphan valtbl entry without defining site: ", vn.to_string())
                )
            } else {
                e2
            };
            xa_air_v_check_valtbl_entries(tail(vnames), valtbl, seen_defs, fn_name, e3)
        }
    }
}

/// Checks block-argument arity and type compatibility along a CFG edge into a target block.
pub fn xa_air_v_check_edge_args(arg_ops: Val, bparams: Val, idx: Val, bname: Val, blocks: Val, blkidx: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (arg_ops.is_none() && bparams.is_none()) {
        errs
    } else if (arg_ops.is_none() || bparams.is_none()) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(
                "Block-param arity mismatch on edge to block ",
                bname.to_string(),
                xa_cat3(" (got ", (al_wrap((idx + xa_list_len(arg_ops)))).to_string(), ", expected "),
                concat((al_wrap((idx + xa_list_len(bparams)))).to_string(), ")")
            )
        )
    } else {
        let aop = head(arg_ops);
        let bp = head(bparams);
        let pty = xa_air_v_param_type(bp);
        let aty = xa_air_v_op_type(aop, valtbl);
        let e1 = if (aty.is_none() ||
                pty.is_none() ||
                (!al_truthy(&(xa_air_type_valid_p(pty)))) ||
                al_truthy(&(xa_air_type_eq_p(aty, pty)))) {
            if (aty.is_none() && (!(al_eq(xa_air_v_op_tag(aop), sym("var"))))) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4(
                        "Invalid operand on edge to ",
                        bname.to_string(),
                        concat(" param ", xa_air_v_param_name(bp).to_string()),
                        concat(" for expected type ", format_sexp(pty))
                    )
                )
            } else {
                errs
            }
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(
                    "Block-param type mismatch on edge to ",
                    bname.to_string(),
                    xa_cat3(" param ", xa_air_v_param_name(bp).to_string(), ": expected "),
                    xa_cat3(format_sexp(pty), ", got ", format_sexp(aty))
                )
            )
        };
        xa_air_v_check_edge_args(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), bname, blocks, blkidx, valtbl, fn_name, blk_name, src, e1)
    }
}

/// Tests whether every parameter of a block has type val (required for omitted-arg catch handlers).
pub fn xa_air_v_all_val_params_p(bparams: Val) -> Val {
    if bparams.is_none() {
        true
    } else if (xa_air_v_param_type(head(bparams)) == "val") {
        xa_air_v_all_val_params_p(tail(bparams))
    } else {
        None
    }
}

/// Verifies that a block reference names an existing block and satisfies handler or normal edge-arg rules.
pub fn xa_air_v_check_blkref(bname: Val, arg_ops: Val, blocks: Val, blkidx: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, allow_handler_omit_p: Val, errs: Val) -> Val {
    let tid = xa_sb_get_val(bname, blkidx);
    if tid.is_none() {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Unknown target block ", bname.to_string()))
    } else {
        let tblk = xa_air_v_blk_at(blocks, tid);
        let bparams = xa_air_blk_params(tblk);
        let is_hnd = xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler");
        if al_truthy(&(allow_handler_omit_p)) {
            if (!al_truthy(&(is_hnd))) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    concat("h.catch.enter target block must carry (attrs handler): ", bname.to_string())
                )
            } else if (arg_ops.is_none() && al_truthy(&(xa_air_v_all_val_params_p(bparams)))) {
                errs
            } else {
                xa_air_v_check_edge_args(arg_ops, bparams, 0, bname, blocks, blkidx, valtbl, fn_name, blk_name, src, errs)
            }
        } else {
            xa_air_v_check_edge_args(arg_ops, bparams, 0, bname, blocks, blkidx, valtbl, fn_name, blk_name, src, errs)
        }
    }
}

/// Recursively validates all operands in an instruction or terminator (vars, types, facts, data, block refs).
pub fn xa_air_v_check_op_list(ops: Val, blocks: Val, blkidx: Val, valtbl: Val, data_map: Val, fn_name: Val, blk_name: Val, src: Val, allow_handler_omit_p: Val, errs: Val) -> Val {
    if ops.is_none() {
        errs
    } else {
        let op = head(ops);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            if (!(al_truthy(&(xa_sb_has_p(vn, valtbl))))) {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Undefined variable ", vn.to_string())))
            } else {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
            }
        } else if al_eq(tag, sym("imm-type")) {
            let ty = xa_air_v_op_arg1(op);
            if xa_air_type_valid_p(ty).is_none() {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Invalid imm-type ", format_sexp(ty))))
            } else {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
            }
        } else if al_eq(tag, sym("imm-fact")) {
            let f = xa_air_v_op_arg1(op);
            if xa_air_fact_valid_p(f).is_none() {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Invalid imm-fact ", format_sexp(f))))
            } else {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
            }
        } else if al_eq(tag, sym("imm-data")) {
            let lbl = xa_air_v_op_arg1(op).to_string();
            if (!(al_truthy(&(xa_sb_has_p(lbl, data_map))))) {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Unknown data label ", lbl)))
            } else {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
            }
        } else if al_eq(tag, sym("blk-ref")) {
            let bname = xa_air_v_op_arg1(op);
            let arg_ops = xa_air_v_op_arg2(op);
            let e1 = xa_air_v_check_blkref(bname, arg_ops, blocks, blkidx, valtbl, fn_name, blk_name, src, allow_handler_omit_p, errs);
            xa_air_v_check_op_list(xa_append_fast(arg_ops, tail(ops)), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, e1)
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(op);
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
                let bname = xa_air_v_op_arg1(bref);
                let arg_ops = xa_air_v_op_arg2(bref);
                let e1 = xa_air_v_check_blkref(bname, arg_ops, blocks, blkidx, valtbl, fn_name, blk_name, src, None, errs);
                xa_air_v_check_op_list(xa_append_fast(arg_ops, tail(ops)), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, e1)
            } else {
                xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, xa_air_v_push_err(errs, fn_name, blk_name, src, "Invalid sw-arm target (expected blk-ref)"))
            }
        } else {
            xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
        }
    }
}

/// Lists AIR opcodes that allocate or tag fresh storage eligible to introduce a unique fact.
pub fn xa_air_v_unique_alloc_op_p(opstr: Val) -> Val {
    (
        (opstr == "h.cons") ||
        (
            (opstr == "h.vec.new") ||
            (
                (opstr == "h.vec.set") ||
                (
                    (opstr == "h.vec.set.reuse") ||
                    (
                        (opstr == "h.map.put") ||
                        (
                            (opstr == "h.map.put.reuse") ||
                            (
                                (opstr == "h.rev.reuse") ||
                                (
                                    (opstr == "h.str.cat") ||
                                    (
                                        (opstr == "h.struct.new") ||
                                        (
                                            (opstr == "h.clo.new") ||
                                            (
                                                (opstr == "h.f64.box") ||
                                                ((opstr == "l.alloc") || ((opstr == "l.alloc.fill") || (opstr == "l.tag")))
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

/// Fresh-allocating runtime calls (results never alias an input)
pub fn xa_air_v_unique_alloc_rt_p(cname: Val) -> Val {
    (
        (cname == "rt_b_map_put") ||
        (
            (cname == "rt_b_vec_set") ||
            (
                (cname == "rt_b_vec") ||
                (
                    (cname == "rt_b_vec_make") ||
                    (
                        (cname == "rt_b_vecx_append") ||
                        (
                            (cname == "rt_b_vecx_push") ||
                            (
                                (cname == "rt_b_vecx_sub") ||
                                (
                                    (cname == "rt_b_vecx_take") ||
                                    (
                                        (cname == "rt_b_vecx_drop") ||
                                        (
                                            (cname == "rt_b_vecx_tail") ||
                                            (
                                                (cname == "rt_b_list_to_vec") ||
                                                (
                                                    (cname == "rt_b_f64_vec_make") ||
                                                    ((cname == "rt_str_append2") || ((cname == "rt_b_string_append") || (cname == "rt_f64_box")))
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

/// In-place FBIP runtime calls: may only produce unique when marked consuming (reuse)
pub fn xa_air_v_fbip_rt_p(cname: Val) -> Val {
    ((cname == "rt_fbip_map_put") || ((cname == "rt_fbip_vec_set") || (cname == "rt_fbip_reverse")))
}

/// Tests whether an instruction's attributes mark it as in-place consuming via (reuse t) or reuse.
pub fn xa_air_v_reuse_attr_p(attrs: Val) -> Val {
    let rattr = xa_air_v_get_attr(attrs, "reuse");
    if ((!rattr.is_none()) && (!tail(rattr).is_none())) {
        true
    } else {
        al_or(xa_air_v_in_list_p("reuse", attrs), || xa_air_v_in_list_p(sym("reuse"), attrs))
    }
}

/// Checks whether an instruction (AIR op or fresh/FBIP call.rt) may legally produce a unique result.
pub fn xa_air_v_unique_alloc_inst_p(opstr: Val, args: Val, attrs: Val) -> Val {
    al_or(
        xa_air_v_unique_alloc_op_p(opstr),
        || if (opstr == "call.rt") {
            {
                let cn = xa_air_v_callee_name(args);
                if stringp(cn) {
                    al_or(
                        xa_air_v_unique_alloc_rt_p(cn),
                        || (if al_truthy(&(xa_air_v_fbip_rt_p(cn))) { xa_air_v_reuse_attr_p(attrs) } else { None })
                    )
                } else {
                    None
                }
            }
        } else {
            None
        }
    )
}

/// Verifies that the defining site of a unique-annotated SSA value is a legal fresh or consuming allocation.
pub fn xa_air_v_unique_def_ok_p(e: Val, blocks: Val) -> Val {
    let def_op = (nth(5, e)).to_string();
    if al_truthy(&(xa_air_v_unique_alloc_op_p(def_op))) {
        true
    } else if ((def_op == "call.rt") && (!blocks.is_none())) {
        let b = nth(3, e);
        let i = nth(4, e);
        if ((b >= 0) && (b < xa_air_v_nblks(blocks))) {
            let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
            if ((i >= 0) && (i < xa_air_v_ninsts(insts))) {
                let ins = xa_air_v_inst_at(insts, i);
                xa_air_v_unique_alloc_inst_p(def_op, xa_air_inst_args(ins), xa_air_inst_attrs(ins))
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

/// Audits valtbl entries to reject illegal unique facts on constants, entry params, h.refine, or non-alloc ops.
pub fn xa_air_v_check_unique_const_valtbl_blks(vnames: Val, valtbl: Val, blocks: Val, fn_name: Val, errs: Val) -> Val {
    if vnames.is_none() {
        errs
    } else {
        let vn = head(vnames);
        let e = xa_air_v_val_entry(vn, valtbl);
        if e.is_none() {
            xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
        } else {
            let facts = nth(2, e);
            let def_op = (nth(5, e)).to_string();
            if al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) {
                if ((def_op == "h.const") || (def_op == "imm-data") || (def_op == "h.refine")) {
                    xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, xa_air_v_push_err(
                        errs,
                        fn_name,
                        None,
                        None,
                        xa_cat3("Illegal unique fact on ", def_op, concat(" value ", vn.to_string()))
                    ))
                } else if (def_op == "param") {
                    if (nth(3, e) <= 0) {
                        xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, xa_air_v_push_err(
                            errs,
                            fn_name,
                            None,
                            None,
                            concat("Illegal unique fact on param value ", vn.to_string())
                        ))
                    } else {
                        xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
                    }
                } else if (!(al_truthy(&(xa_air_v_unique_def_ok_p(e, blocks))))) {
                    xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, xa_air_v_push_err(
                        errs,
                        fn_name,
                        None,
                        None,
                        xa_cat3("Illegal unique fact on non-allocating op ", def_op, concat(" value ", vn.to_string()))
                    ))
                } else {
                    xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
                }
            } else {
                xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
            }
        }
    }
}

/// Convenience wrapper invoking xa-air-v-check-unique-const-valtbl-blks without block lookup.
pub fn xa_air_v_check_unique_const_valtbl(vnames: Val, valtbl: Val, fn_name: Val, errs: Val) -> Val {
    xa_air_v_check_unique_const_valtbl_blks(vnames, valtbl, None, fn_name, errs)
}

/// Identifies fixed-offset AIR-L memory and atomic instructions subject to constant-offset bounds checking.
pub fn xa_air_v_mem_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.load") ||
        (
            (opstr == "l.load.imm") ||
            (
                (opstr == "l.load.vol") ||
                (
                    (opstr == "l.store") ||
                    (
                        (opstr == "l.store.vol") ||
                        (
                            (opstr == "l.store.wb") ||
                            (
                                (opstr == "v.load") ||
                                (
                                    (opstr == "v.store") ||
                                    (
                                        (opstr == "l.load.acq") ||
                                        (
                                            (opstr == "l.load.sc") ||
                                            (
                                                (opstr == "l.store.rel") ||
                                                (
                                                    (opstr == "l.store.sc") ||
                                                    ((opstr == "l.cas") || ((opstr == "l.xchg") || (opstr == "l.xadd")))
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

/// Normalizes memory instruction operands into (imm-type base offset val) with or without a leading type.
pub fn xa_air_v_mem_operands(args: Val) -> Val {
    if args.is_none() {
        vec![None, None, None, None]
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) {
        vec![
            xa_air_v_op_arg1(head(args)),
            (if pairp(tail(args)) { nth(1, args) } else { None }),
            (if pairp(tail(tail(args))) { nth(2, args) } else { None }),
            (if pairp(tail(tail(tail(args)))) { nth(3, args) } else { None })
        ]
    } else {
        vec![
            None,
            head(args),
            (if pairp(tail(args)) { nth(1, args) } else { None }),
            (if pairp(tail(tail(args))) { nth(2, args) } else { None })
        ]
    }
}

/// Resolves the heap-layout window governing a constant-offset access on a val base: the nearest `kind`
/// refinement, or only the header word of a tag-N object when a `tag` refinement contradicts that kind. Facts that
/// disagree describe a path no value takes, and the one access the compiler emits there is a union member guard
/// reading the header of a tag-5 object it statically knows as a string, so every other offset fails closed and a
/// contradicting non-pointer tag (0 or 7) admits none. Returns `(name tag min-off max-off var-size-p)`, or nil when
/// no layout is known.
pub fn xa_air_v_offset_window(bname: Val, valtbl: Val, blocks: Val) -> Val {
    let kf = xa_air_v_chain_get_fact_loop(bname, "kind", valtbl, blocks, HashMap::new(), 0);
    if kf.is_none() {
        None
    } else {
        let kname = tail(kf);
        let kinfo = xa_air_kind_info(kname);
        if kinfo.is_none() {
            None
        } else {
            let tf = xa_air_v_chain_get_fact_loop(bname, "tag", valtbl, blocks, HashMap::new(), 0);
            let tg = (if tf.is_none() { None } else { tail(tf) });
            if ((!numberp(tg)) || (tg == nth(1, kinfo))) {
                vec![kname, nth(1, kinfo), nth(2, kinfo), nth(3, kinfo), nth(4, kinfo)]
            } else if ((tg >= 1) && (tg <= 6)) {
                vec![concat(kname, concat(" refined to tag ", tg.to_string())), tg, (0 - tg), (0 - tg), None]
            } else {
                vec![concat(kname, concat(" refined to non-pointer tag ", tg.to_string())), tg, 0, -8, None]
            }
        }
    }
}

/// Verifies constant byte offsets against known heap object kind bounds (min-off..max-off) and access width.
pub fn xa_air_v_check_const_offset(opstr: Val, args: Val, valtbl: Val, blocks: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if xa_air_v_mem_op_p(opstr).is_none() {
        errs
    } else {
        let mops = xa_air_v_mem_operands(args);
        let mty = nth(0, mops);
        let base_op = nth(1, mops);
        let off_op = nth(2, mops);
        if (al_eq(xa_air_v_op_tag(base_op), sym("var")) && al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))) {
            let bname = xa_air_v_op_arg1(base_op);
            let bty = xa_air_v_val_type(bname, valtbl);
            let off = xa_air_v_op_arg1(off_op);
            let win = xa_air_v_offset_window(bname, valtbl, blocks);
            if win.is_none() {
                errs
            } else {
                let kname = nth(0, win);
                let tag = nth(1, win);
                let min_off = nth(2, win);
                let max_off = nth(3, win);
                let var_p = nth(4, win);
                let tb = (if mty.is_none() { 8 } else { xa_air_type_bytes(mty) });
                let w = (if (tb > 0) { tb } else { 8 });
                let lo = (if al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))) { (min_off + tag) } else { min_off });
                let hi_end = if al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))) {
                    ((max_off + tag) + 8)
                } else {
                    (max_off + 8)
                };
                if ((off < lo) || (var_p.is_none() && ((off + w) > hi_end))) {
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Constant offset ",
                            off.to_string(),
                            " (width ",
                            w.to_string(),
                            xa_cat5(
                                ") out of bounds for kind ",
                                kname.to_string(),
                                " [",
                                lo.to_string(),
                                concat("..", concat((hi_end - w).to_string(), "]"))
                            )
                        )
                    )
                } else {
                    errs
                }
            }
        } else {
            errs
        }
    }
}

/// Extracts the thread-context slot name string from a symbol, string, or kind immediate operand.
pub fn xa_air_v_tc_slot_name(slot_op: Val) -> Val {
    let stag = xa_air_v_op_tag(slot_op);
    if (al_eq(stag, sym("imm-sym")) || al_eq(stag, sym("imm-str")) || al_eq(stag, sym("imm-kind"))) {
        xa_air_v_op_arg1(slot_op).to_string()
    } else if (stringp(slot_op) || symbolp(slot_op)) {
        slot_op.to_string()
    } else {
        None
    }
}

/// Validates an indexed TC slot access (i64 index, array-sized slot, bounds check, privileged dynamic index).
pub fn xa_air_v_check_tc_idx(idx_op: Val, opstr: Val, sname: Val, qwords: Val, priv_p: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let ity = xa_air_v_op_type(idx_op, valtbl);
    let e0 = if al_truthy(&(xa_air_v_type_is_p(ity, "i64"))) {
        errs
    } else {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " index must have type i64"))
    };
    if (qwords == 1) {
        xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            concat(opstr, concat(" indexed form not allowed on scalar slot ", sname))
        )
    } else if al_eq(xa_air_v_op_tag(idx_op), sym("imm-i")) {
        let k = xa_air_v_op_arg1(idx_op);
        if ((k < 0) || (k >= qwords)) {
            xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " index out of bounds for TC slot ", sname, concat(": ", k.to_string()))
            )
        } else {
            e0
        }
    } else if priv_p.is_none() {
        xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            concat(opstr, " dynamic TC index requires privileged module")
        )
    } else {
        e0
    }
}

/// Loads that copy a memory word into their destination (plain, indexed, ordered, TC, and atomic old-value reads).
pub fn xa_air_v_ptr_mem_load_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.load") ||
        (
            (opstr == "l.load.imm") ||
            (
                (opstr == "l.load.vol") ||
                (
                    (opstr == "l.load.acq") ||
                    (
                        (opstr == "l.load.sc") ||
                        (
                            (opstr == "l.loadx") ||
                            ((opstr == "l.tc.load") || ((opstr == "l.cas") || ((opstr == "l.xchg") || (opstr == "l.xadd"))))
                        )
                    )
                )
            )
        )
    )
}

/// Stores and atomics whose last operand is the word written to memory (plain, indexed, ordered, and TC stores).
pub fn xa_air_v_ptr_mem_store_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.store") ||
        (
            (opstr == "l.store.vol") ||
            (
                (opstr == "l.storex") ||
                (
                    (opstr == "l.store.rel") ||
                    (
                        (opstr == "l.store.sc") ||
                        (
                            (opstr == "l.tc.store") ||
                            ((opstr == "l.cas") || ((opstr == "l.xchg") || (opstr == "l.xadd")))
                        )
                    )
                )
            )
        )
    )
}

/// Returns the last operand of an operand list (the value a store or atomic writes), or nil when empty.
pub fn xa_air_v_last_arg(args: Val) -> Val {
    if (!pairp(args)) {
        None
    } else if tail(args).is_none() {
        head(args)
    } else {
        xa_air_v_last_arg(tail(args))
    }
}

/// True when any instruction destination is declared with type `ptr`.
pub fn xa_air_v_any_ptr_dst_p(dsts: Val) -> Val {
    if dsts.is_none() {
        None
    } else if al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "ptr"))) {
        true
    } else {
        xa_air_v_any_ptr_dst_p(tail(dsts))
    }
}

/// Rejects a raw `ptr` moved through memory (a `(type ptr)` access, a ptr loaded into a dst, or a ptr operand stored)
/// outside privileged modules: Rule P1 sees only SSA values there (mirrors alien-ir-verify; lowering never emits one).
pub fn xa_air_v_check_ptr_mem(opstr: Val, args: Val, dsts: Val, valtbl: Val, priv_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (al_truthy(&(priv_p)) ||
        (!(al_truthy(&(xa_air_v_ptr_mem_load_op_p(opstr))) ||
            al_truthy(&(xa_air_v_ptr_mem_store_op_p(opstr)))))) {
        errs
    } else {
        let mty = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            xa_air_v_op_arg1(head(args))
        } else {
            None
        };
        let ld_ptr = if al_truthy(&(xa_air_v_ptr_mem_load_op_p(opstr))) {
            xa_air_v_any_ptr_dst_p(dsts)
        } else {
            None
        };
        let st_ptr = if al_truthy(&(xa_air_v_ptr_mem_store_op_p(opstr))) {
            xa_air_v_type_is_p(xa_air_v_op_type(xa_air_v_last_arg(args), valtbl), "ptr")
        } else {
            None
        };
        if (al_truthy(&(xa_air_v_type_is_p(mty, "ptr"))) || al_truthy(&(ld_ptr)) || al_truthy(&(st_ptr))) {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat(opstr, " moves a raw ptr through memory, which requires a privileged module (Rule P1 cannot track it)")
            )
        } else {
            errs
        }
    }
}

/// Verifies l.tc.load/l.tc.store slot existence, privilege level, GC-scanned val typing, and index bounds.
/// Sandboxed builtin fast paths may read the sandbox mode, but only privileged code can write it.
pub fn xa_air_v_check_tc_op(opstr: Val, args: Val, dsts: Val, valtbl: Val, priv_p: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if (!((opstr == "l.tc.load") || (opstr == "l.tc.store"))) {
        errs
    } else {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let slot_op = (if pairp(rem) { head(rem) } else { None });
        let sname = xa_air_v_tc_slot_name(slot_op);
        let sinfo = (if sname.is_none() { None } else { xa_air_tc_slot_info(sname) });
        if sinfo.is_none() {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Unknown or invalid TC slot in ", concat(opstr, concat(": ", format_sexp(slot_op))))
            )
        } else {
            let scanned_p = nth(1, sinfo);
            let qwords = xa_air_tc_slot_qwords(sname);
            let nrem = xa_list_len(rem);
            let read_sandbox_p = if (sname == "sandbox") {
                if (opstr == "l.tc.load") {
                    if (nrem == 1) {
                        (if pairp(dsts) { xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "i64") } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let ep = if (priv_p.is_none() && xa_air_tc_slot_public_p(sname).is_none() && read_sandbox_p.is_none()) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    concat("l.tc.load/store on privileged TC slot requires privileged module: ", sname)
                )
            } else {
                errs
            };
            if (opstr == "l.tc.load") {
                let e1 = if (xa_list_len(dsts) == 1) {
                    ep
                } else {
                    xa_air_v_push_err(ep, fn_name, blk_name, src, "l.tc.load must have 1 dst")
                };
                let e2 = if pairp(dsts) {
                    {
                        let dty = xa_air_v_dst_type(head(dsts));
                        let ea = if ((!(al_truthy(&(xa_air_v_type_is_p(dty, "ptr"))))) &&
                                (mty.is_none() || al_truthy(&(xa_air_type_eq_p(dty, mty))))) {
                            e1
                        } else {
                            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tc.load dst type mismatches imm-type")
                        };
                        if (al_truthy(&(scanned_p)) && (xa_air_v_type_is_p(dty, "val")).is_none()) {
                            xa_air_v_push_err(
                                ea,
                                fn_name,
                                blk_name,
                                src,
                                concat("GC-scanned TC slot ", concat(sname, " requires val dst"))
                            )
                        } else {
                            ea
                        }
                    }
                } else {
                    e1
                };
                if (nrem == 1) {
                    e2
                } else if (nrem == 2) {
                    xa_air_v_check_tc_idx(nth(1, rem), opstr, sname, qwords, priv_p, valtbl, fn_name, blk_name, src, e2)
                } else {
                    xa_air_v_push_err(e2, fn_name, blk_name, src, "Malformed l.tc.load operands")
                }
            } else {
                let e0 = if dsts.is_none() {
                    ep
                } else {
                    xa_air_v_push_err(ep, fn_name, blk_name, src, "l.tc.store cannot have dsts")
                };
                if (nrem == 2) {
                    let val_op = nth(1, rem);
                    let vty = xa_air_v_op_type(val_op, valtbl);
                    let e1 = if ((!vty.is_none()) &&
                            (!(al_truthy(&(xa_air_v_type_is_p(vty, "ptr"))))) &&
                            (mty.is_none() || al_truthy(&(xa_air_type_eq_p(vty, mty))))) {
                        e0
                    } else {
                        xa_air_v_push_err(e0, fn_name, blk_name, src, "l.tc.store value type mismatches imm-type")
                    };
                    if (al_truthy(&(scanned_p)) && (vty.is_none() || (xa_air_v_type_is_p(vty, "val")).is_none())) {
                        xa_air_v_push_err(
                            e1,
                            fn_name,
                            blk_name,
                            src,
                            xa_cat4("Cannot store non-val type ", format_sexp(vty), " into GC-scanned TC slot ", sname)
                        )
                    } else {
                        e1
                    }
                } else if (nrem == 3) {
                    let idx_op = nth(1, rem);
                    let val_op = nth(2, rem);
                    let vty = xa_air_v_op_type(val_op, valtbl);
                    let e1 = xa_air_v_check_tc_idx(idx_op, opstr, sname, qwords, priv_p, valtbl, fn_name, blk_name, src, e0);
                    let e2 = if ((!vty.is_none()) &&
                            (!(al_truthy(&(xa_air_v_type_is_p(vty, "ptr"))))) &&
                            (mty.is_none() || al_truthy(&(xa_air_type_eq_p(vty, mty))))) {
                        e1
                    } else {
                        xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tc.store value type mismatches imm-type")
                    };
                    if (al_truthy(&(scanned_p)) && (vty.is_none() || (xa_air_v_type_is_p(vty, "val")).is_none())) {
                        xa_air_v_push_err(
                            e2,
                            fn_name,
                            blk_name,
                            src,
                            xa_cat4("Cannot store non-val type ", format_sexp(vty), " into GC-scanned TC slot ", sname)
                        )
                    } else {
                        e2
                    }
                } else {
                    xa_air_v_push_err(e0, fn_name, blk_name, src, "Malformed l.tc.store operands")
                }
            }
        }
    }
}

/// Rejects memory orderings that are semantically illegal for a specific atomic load, store, or fence op.
pub fn xa_air_v_atomic_ord_bad_p(opstr: Val, ostr: Val) -> Val {
    if al_truthy(&(xa_air_io_ord_p(ostr))) {
        (!(opstr == "l.fence"))
    } else if (opstr == "l.load.acq") {
        (
            (ostr == "rel") ||
            (
                (ostr == "release") ||
                ((ostr == "acqrel") || ((ostr == "acq_rel") || ((ostr == "rlx") || (ostr == "relaxed"))))
            )
        )
    } else if (opstr == "l.load.sc") {
        (
            (ostr == "rel") ||
            (
                (ostr == "release") ||
                (
                    (ostr == "acqrel") ||
                    (
                        (ostr == "acq_rel") ||
                        ((ostr == "acq") || ((ostr == "acquire") || ((ostr == "rlx") || (ostr == "relaxed"))))
                    )
                )
            )
        )
    } else if (opstr == "l.store.rel") {
        (
            (ostr == "acq") ||
            (
                (ostr == "acquire") ||
                ((ostr == "acqrel") || ((ostr == "acq_rel") || ((ostr == "rlx") || (ostr == "relaxed"))))
            )
        )
    } else if (opstr == "l.store.sc") {
        (
            (ostr == "acq") ||
            (
                (ostr == "acquire") ||
                (
                    (ostr == "acqrel") ||
                    (
                        (ostr == "acq_rel") ||
                        ((ostr == "rel") || ((ostr == "release") || ((ostr == "rlx") || (ostr == "relaxed"))))
                    )
                )
            )
        )
    } else if (opstr == "l.fence") {
        ((ostr == "rlx") || (ostr == "relaxed"))
    } else {
        None
    }
}

/// Extracts the byte-offset operand from an atomic memory instruction's remaining arguments.
pub fn xa_air_v_atomic_off_op(opstr: Val, rem: Val) -> Val {
    let n = xa_list_len(rem);
    if ((opstr == "l.load.acq") || (opstr == "l.load.sc")) {
        if (n >= 2) {
            nth(1, rem)
        } else {
            None
        }
    } else if ((opstr == "l.store.rel") ||
        (opstr == "l.store.sc") ||
        (opstr == "l.xchg") ||
        (opstr == "l.xadd")) {
        if (n >= 3) {
            nth(1, rem)
        } else {
            None
        }
    } else if (opstr == "l.cas") {
        if (n >= 4) {
            nth(1, rem)
        } else {
            None
        }
    } else {
        None
    }
}

/// Identifies atomic RMW and fence ops (l.cas, l.xchg, l.xadd, l.fence) requiring an explicit (ord ...) clause.
pub fn xa_air_v_atomic_needs_ord_p(opstr: Val) -> Val {
    ((opstr == "l.cas") || ((opstr == "l.xchg") || ((opstr == "l.xadd") || (opstr == "l.fence"))))
}

/// Resolves the 3-bit runtime pointer tag for a val base from its tag or kind refinement chain.
pub fn xa_air_v_val_tag_num(bname: Val, valtbl: Val, blocks: Val) -> Val {
    let th = xa_air_v_chain_get_fact_loop(bname, "tag", valtbl, blocks, HashMap::new(), 0);
    if (!th.is_none()) {
        tail(th)
    } else {
        let kh = xa_air_v_chain_get_fact_loop(bname, "kind", valtbl, blocks, HashMap::new(), 0);
        if kh.is_none() {
            None
        } else {
            let ki = xa_air_kind_info(tail(kh));
            if ki.is_none() {
                None
            } else {
                nth(1, ki)
            }
        }
    }
}

/// Resolves the order attribute or the legacy positional fence operand, returning an attribute pair.
pub fn xa_air_v_explicit_ord(opstr: Val, args: Val, attrs: Val) -> Val {
    let oa1 = xa_air_v_get_attr(attrs, "ord");
    let oa2 = (if oa1.is_none() { xa_air_v_get_attr(attrs, "ordering") } else { oa1 });
    if (oa2.is_none() &&
        (opstr == "l.fence") &&
        pairp(args) &&
        (al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) ||
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-str")))) {
        cons(true, xa_air_v_op_arg1(head(args)))
    } else {
        oa2
    }
}

/// Returns the hardware I/O fence order for both canonical attributes and positional spelling.
pub fn xa_air_v_io_fence_ord(args: Val, attrs: Val) -> Val {
    let oa = xa_air_v_explicit_ord("l.fence", args, attrs);
    let ord = (if oa.is_none() { None } else { tail(oa).to_string() });
    if al_truthy(&(xa_air_io_ord_p(ord))) {
        ord
    } else {
        None
    }
}

/// Count both spellings so extra ordering clauses cannot be silently ignored.
pub fn xa_air_v_ord_attr_count(attrs: Val) -> Val {
    al_wrap((xa_air_v_count_tag(attrs, "ord", 0) + xa_air_v_count_tag(attrs, "ordering", 0)))
}

/// Verifies atomic ordering clauses and natural alignment of constant offsets (accounting for tagged val pointers).
pub fn xa_air_v_check_atomic(opstr: Val, flags: Val, args: Val, attrs: Val, valtbl: Val, blocks: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if ((flags & 8) == 0) {
        if (pairp(attrs) && (xa_air_v_ord_attr_count(attrs) > 0)) {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                "Ordering attributes are only valid on atomic ops and l.fence"
            )
        } else {
            errs
        }
    } else {
        let ord_cnt = xa_air_v_ord_attr_count(attrs);
        let e0 = (if (ord_cnt > 1) { xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat("Duplicate ord attribute on atomic op ", opstr)
        ) } else { (if ((opstr == "l.fence") && pairp(args) && (ord_cnt > 0)) { xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "l.fence cannot mix a positional ordering and an ordering attribute"
        ) } else { errs }) });
        let oa = xa_air_v_explicit_ord(opstr, args, attrs);
        let e1 = (if oa.is_none() { if al_truthy(&(xa_air_v_atomic_needs_ord_p(opstr))) {
            xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                concat("Atomic op ", concat(opstr, " requires explicit ordering (ord ...)"))
            )
        } else {
            e0
        } } else { {
            let ord = tail(oa);
            if xa_air_ord_valid_p(ord).is_none() {
                xa_air_v_push_err(e0, fn_name, blk_name, src, concat("Invalid atomic ordering ", format_sexp(ord)))
            } else if al_truthy(&(xa_air_v_atomic_ord_bad_p(opstr, ord.to_string()))) {
                xa_air_v_push_err(
                    e0,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Illegal ordering ", ord.to_string(), " for atomic op ", opstr)
                )
            } else {
                e0
            }
        } });
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let tb = (if mty.is_none() { 8 } else { xa_air_type_bytes(mty) });
        let align = (if (tb > 0) { tb } else { 8 });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let base_op = (if pairp(rem) { head(rem) } else { None });
        let off_op = xa_air_v_atomic_off_op(opstr, rem);
        if (al_eq(xa_air_v_op_tag(base_op), sym("var")) && al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))) {
            let bname = xa_air_v_op_arg1(base_op);
            let bty = xa_air_v_val_type(bname, valtbl);
            let off = xa_air_v_op_arg1(off_op);
            if al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))) {
                if (!(al_mod(off, align) == 0)) {
                    xa_air_v_push_err(
                        e1,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Misaligned atomic offset ",
                            off.to_string(),
                            " (align ",
                            align.to_string(),
                            concat(") on ptr in ", opstr)
                        )
                    )
                } else {
                    e1
                }
            } else if al_truthy(&(xa_air_v_type_is_p(bty, "val"))) {
                let tg = xa_air_v_val_tag_num(bname, valtbl, blocks);
                if tg.is_none() {
                    xa_air_v_push_err(
                        e1,
                        fn_name,
                        blk_name,
                        src,
                        concat("Atomic op on val base without known tag/kind in ", opstr)
                    )
                } else if (!(al_mod((off + tg), align) == 0)) {
                    xa_air_v_push_err(
                        e1,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Misaligned atomic offset ",
                            off.to_string(),
                            " (tag ",
                            tg.to_string(),
                            concat(", align ", concat(align.to_string(), concat(") on val in ", opstr)))
                        )
                    )
                } else {
                    e1
                }
            } else {
                e1
            }
        } else {
            e1
        }
    }
}

/// Verifies that every operand in a list has the exact expected AIR type.
pub fn xa_air_v_check_all_args_type(args: Val, expected: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if args.is_none() {
        errs
    } else {
        let aty = xa_air_v_op_type(head(args), valtbl);
        if ((!aty.is_none()) && al_truthy(&(xa_air_type_eq_p(aty, expected)))) {
            xa_air_v_check_all_args_type(tail(args), expected, valtbl, fn_name, blk_name, src, opstr, errs)
        } else {
            xa_air_v_check_all_args_type(tail(args), expected, valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(opstr, " expects arg of type ", format_sexp(expected), ", got ", format_sexp(aty))
            ))
        }
    }
}

/// Verifies that every operand in a list has an unboxed raw integer type (i8..i64).
pub fn xa_air_v_check_all_args_raw_int(args: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if args.is_none() {
        errs
    } else {
        let aty = xa_air_v_op_type(head(args), valtbl);
        if ((!aty.is_none()) && al_truthy(&(xa_air_v_raw_int_type_p(aty)))) {
            xa_air_v_check_all_args_raw_int(tail(args), valtbl, fn_name, blk_name, src, opstr, errs)
        } else {
            xa_air_v_check_all_args_raw_int(tail(args), valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " expects raw integer arg, got ", format_sexp(aty), "")
            ))
        }
    }
}

/// Verifies that every operand in a list has a raw integer or ptr type for low-level comparisons.
pub fn xa_air_v_check_all_args_int_or_ptr(args: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if args.is_none() {
        errs
    } else {
        let aty = xa_air_v_op_type(head(args), valtbl);
        if ((!aty.is_none()) &&
            (al_truthy(&(xa_air_v_raw_int_type_p(aty))) || al_truthy(&(xa_air_v_type_is_p(aty, "ptr"))))) {
            xa_air_v_check_all_args_int_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, errs)
        } else {
            xa_air_v_check_all_args_int_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " expects raw integer or ptr arg, got ", format_sexp(aty), "")
            ))
        }
    }
}

/// Checks direct call argument count and types against the callee function's declared parameters.
pub fn xa_air_v_check_call_sig_args(cargs: Val, fparams: Val, idx: Val, cname: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if (cargs.is_none() && fparams.is_none()) {
        errs
    } else if (cargs.is_none() || fparams.is_none()) {
        xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4(opstr, " to ", cname, " arity mismatch"))
    } else {
        let aty = xa_air_v_op_type(head(cargs), valtbl);
        let pty = xa_air_v_param_type(head(fparams));
        let e1 = if ((!aty.is_none()) && (!pty.is_none()) && al_truthy(&(xa_air_type_eq_p(aty, pty)))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(
                    opstr,
                    " to ",
                    cname,
                    " arg #",
                    xa_cat3(idx.to_string(), " type mismatch: expected ", format_sexp(pty))
                )
            )
        };
        xa_air_v_check_call_sig_args(tail(cargs), tail(fparams), al_wrap((idx + 1)), cname, valtbl, fn_name, blk_name, src, opstr, e1)
    }
}

/// Checks direct call destination count and types against the callee function's declared return types.
pub fn xa_air_v_check_call_sig_rets(dsts: Val, frets: Val, idx: Val, cname: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if (dsts.is_none() && frets.is_none()) {
        errs
    } else if (dsts.is_none() || frets.is_none()) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " to ", cname, " return arity mismatch")
        )
    } else {
        let dty = xa_air_v_dst_type(head(dsts));
        let rty = head(frets);
        let e1 = if ((!dty.is_none()) && (!rty.is_none()) && al_truthy(&(xa_air_type_eq_p(dty, rty)))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(
                    opstr,
                    " to ",
                    cname,
                    " ret #",
                    xa_cat3(idx.to_string(), " type mismatch: expected ", format_sexp(rty))
                )
            )
        };
        xa_air_v_check_call_sig_rets(tail(dsts), tail(frets), al_wrap((idx + 1)), cname, fn_name, blk_name, src, opstr, e1)
    }
}

/// Verifies that a tail-callee's return type list matches the enclosing caller's return signature.
pub fn xa_air_v_check_type_lists_match(t1: Val, t2: Val, idx: Val, cname: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if (t1.is_none() && t2.is_none()) {
        errs
    } else if (t1.is_none() || t2.is_none()) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " to ", cname, " return arity does not match caller")
        )
    } else {
        let e1 = if al_truthy(&(xa_air_type_eq_p(head(t1), head(t2)))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(
                    opstr,
                    " to ",
                    cname,
                    " ret #",
                    concat(idx.to_string(), " does not match caller return type")
                )
            )
        };
        xa_air_v_check_type_lists_match(tail(t1), tail(t2), al_wrap((idx + 1)), cname, fn_name, blk_name, src, opstr, e1)
    }
}

/// Verifies that syscall arguments passed to l.sys are all i64 or ptr.
pub fn xa_air_v_check_all_args_i64_or_ptr(args: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if args.is_none() {
        errs
    } else {
        let aty = xa_air_v_op_type(head(args), valtbl);
        if ((!aty.is_none()) &&
            (al_truthy(&(xa_air_v_type_is_p(aty, "i64"))) || al_truthy(&(xa_air_v_type_is_p(aty, "ptr"))))) {
            xa_air_v_check_all_args_i64_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, errs)
        } else {
            xa_air_v_check_all_args_i64_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " expects i64 or ptr arg, got ", format_sexp(aty), "")
            ))
        }
    }
}

/// Whitelists the supported Linux x86-64 syscall names permitted in l.sys instructions.
pub fn xa_air_v_known_sys_p(sname: Val) -> Val {
    (
        (sname == "read") ||
        (
            (sname == "write") ||
            (
                (sname == "open") ||
                (
                    (sname == "close") ||
                    (
                        (sname == "stat") ||
                        (
                            (sname == "fstat") ||
                            (
                                (sname == "lstat") ||
                                (
                                    (sname == "poll") ||
                                    (
                                        (sname == "lseek") ||
                                        (
                                            (sname == "mmap") ||
                                            (
                                                (sname == "mprotect") ||
                                                (
                                                    (sname == "munmap") ||
                                                    (
                                                        (sname == "madvise") ||
                                                        (
                                                            (sname == "mlock") ||
                                                            (
                                                                (sname == "brk") ||
                                                                (
                                                                    (sname == "rt_sigaction") ||
                                                                    (
                                                                        (sname == "ioctl") ||
                                                                        (
                                                                            (sname == "pread64") ||
                                                                            (
                                                                                (sname == "pwrite64") ||
                                                                                (
                                                                                    (sname == "pipe") ||
                                                                                    (
                                                                                        (sname == "sched_yield") ||
                                                                                        (
                                                                                            (sname == "dup") ||
                                                                                            (
                                                                                                (sname == "dup2") ||
                                                                                                (
                                                                                                    (sname == "nanosleep") ||
                                                                                                    (
                                                                                                        (sname == "getpid") ||
                                                                                                        (
                                                                                                            (sname == "socket") ||
                                                                                                            (
                                                                                                                (sname == "connect") ||
                                                                                                                (
                                                                                                                    (sname == "accept") ||
                                                                                                                    (
                                                                                                                        (sname == "sendto") ||
                                                                                                                        (
                                                                                                                            (sname == "recvfrom") ||
                                                                                                                            (
                                                                                                                                (sname == "shutdown") ||
                                                                                                                                (
                                                                                                                                    (sname == "bind") ||
                                                                                                                                    (
                                                                                                                                        (sname == "listen") ||
                                                                                                                                        (
                                                                                                                                            (sname == "setsockopt") ||
                                                                                                                                            (
                                                                                                                                                (sname == "getsockopt") ||
                                                                                                                                                (
                                                                                                                                                    (sname == "clone") ||
                                                                                                                                                    (
                                                                                                                                                        (sname == "fork") ||
                                                                                                                                                        (
                                                                                                                                                            (sname == "execve") ||
                                                                                                                                                            (
                                                                                                                                                                (sname == "exit") ||
                                                                                                                                                                (
                                                                                                                                                                    (sname == "wait4") ||
                                                                                                                                                                    (
                                                                                                                                                                        (sname == "waitid") ||
                                                                                                                                                                        (
                                                                                                                                                                            (sname == "kill") ||
                                                                                                                                                                            (
                                                                                                                                                                                (sname == "setpgid") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (sname == "fcntl") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (sname == "flock") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (sname == "fsync") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (sname == "fdatasync") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (sname == "ftruncate") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (sname == "fallocate") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (sname == "getcwd") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (sname == "chdir") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (sname == "rename") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (sname == "mkdir") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (sname == "rmdir") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (sname == "unlink") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (sname == "readlink") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (sname == "chmod") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (sname == "umask") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (sname == "getrlimit") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (sname == "getuid") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (sname == "getgid") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (sname == "geteuid") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (sname == "getegid") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (sname == "getppid") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (sname == "arch_prctl") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (sname == "gettid") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (sname == "futex") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (sname == "getdents64") ||
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (sname == "clock_gettime") ||
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (sname == "exit_group") ||
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (sname == "openat") ||
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (sname == "mkdirat") ||
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (sname == "newfstatat") ||
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (sname == "unlinkat") ||
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                (sname == "readlinkat") ||
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    (sname == "renameat") ||
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        (sname == "fchmodat") ||
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            (sname == "ppoll") ||
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (sname == "dup3") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (sname == "pipe2") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (sname == "renameat2") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (sname == "getrandom") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (sname == "statx") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (sname == "prctl") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (sname == "accept4") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (sname == "prlimit64") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (sname == "seccomp") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (sname == "close_range") ||
                                                                                                                                                                                                                                                                                                                                                                    ((sname == "fchmod") || ((sname == "io_uring_setup") || (sname == "io_uring_enter")))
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

/// Checks whether an operand refers to static imm-data or an immutable SSA value.
pub fn xa_air_v_op_immutable_p(op: Val, valtbl: Val, blocks: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-data")) {
        true
    } else {
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            xa_air_v_val_immutable_p(xa_air_v_op_arg1(op), valtbl, blocks)
        } else {
            None
        }
    }
}

/// Selects the memory typing checker for loads, stores, and barriered stores.
pub fn xa_air_v_typing_mem_op_p(opstr: Val) -> bool {
    (
        (opstr == "l.load") ||
        (
            (opstr == "l.load.imm") ||
            (
                (opstr == "l.load.vol") ||
                (
                    (opstr == "l.load.acq") ||
                    (
                        (opstr == "l.load.sc") ||
                        (
                            (opstr == "l.loadx") ||
                            (
                                (opstr == "l.store") ||
                                (
                                    (opstr == "l.store.vol") ||
                                    (
                                        (opstr == "l.store.rel") ||
                                        ((opstr == "l.store.sc") || ((opstr == "l.storex") || (opstr == "l.store.wb")))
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

/// Memory loads, stores, and write-barrier stores.
pub fn xa_air_v_check_inst_typing_mem(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if ((opstr == "l.load") ||
        (opstr == "l.load.imm") ||
        (opstr == "l.load.vol") ||
        (opstr == "l.load.acq") ||
        (opstr == "l.load.sc")) {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let base_op = (if pairp(rem) { head(rem) } else { None });
        let off_op = (if (pairp(rem) && pairp(tail(rem))) { nth(1, rem) } else { None });
        let bty = xa_air_v_op_type(base_op, valtbl);
        let oty = xa_air_v_op_type(off_op, valtbl);
        let e1 = if (ndsts == 1) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " requires 1 dst"))
        };
        let e2 = if (mty.is_none() || d0ty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " dst type mismatches imm-type"))
        };
        let e3 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, concat(opstr, " base must be val or ptr"))
        };
        let e4 = if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e3
        } else {
            xa_air_v_push_err(e3, fn_name, blk_name, src, concat(opstr, " offset must be i64"))
        };
        if (opstr == "l.load.imm") {
            if (al_eq(xa_air_v_op_tag(base_op), sym("var")) &&
                al_truthy(&(xa_air_v_val_immutable_p(xa_air_v_op_arg1(base_op), valtbl, blocks)))) {
                e4
            } else if al_eq(xa_air_v_op_tag(base_op), sym("imm-data")) {
                e4
            } else {
                xa_air_v_push_err(e4, fn_name, blk_name, src, "l.load.imm requires immutable or constant base")
            }
        } else {
            e4
        }
    } else if (opstr == "l.loadx") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bty = (if pairp(rem) { xa_air_v_op_type(head(rem), valtbl) } else { None });
        let ity = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let e1 = if (ndsts == 1) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.loadx requires 1 dst")
        };
        let e2 = if (mty.is_none() || d0ty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.loadx dst type mismatches imm-type")
        };
        let e3 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.loadx base must be val or ptr")
        };
        xa_air_v_check_idx_tail(
            rem,
            None,
            valtbl,
            fn_name,
            blk_name,
            src,
            "l.loadx",
            if ((!ity.is_none()) && al_truthy(&(xa_air_v_type_is_p(ity, "i64")))) {
                e3
            } else {
                xa_air_v_push_err(e3, fn_name, blk_name, src, "l.loadx index must be i64")
            }
        )
    } else if ((opstr == "l.store") ||
        (opstr == "l.store.vol") ||
        (opstr == "l.store.rel") ||
        (opstr == "l.store.sc")) {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bop = (if pairp(rem) { head(rem) } else { None });
        let bty = (if pairp(rem) { xa_air_v_op_type(bop, valtbl) } else { None });
        let oty = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let vop = (if (pairp(rem) && pairp(tail(tail(rem)))) { nth(2, rem) } else { None });
        let vty = xa_air_v_op_type(vop, valtbl);
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " cannot have dsts"))
        };
        let e2 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " base must be val or ptr"))
        };
        let e3 = if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, concat(opstr, " offset must be i64"))
        };
        let e4 = xa_air_v_check_mut_base(
            bop,
            priv_p,
            fn_name,
            blk_name,
            src,
            opstr,
            if ((!vty.is_none()) && (mty.is_none() || al_truthy(&(xa_air_type_eq_p(vty, mty))))) {
                e3
            } else {
                xa_air_v_push_err(e3, fn_name, blk_name, src, concat(opstr, " stored value mismatches imm-type"))
            }
        );
        if (al_truthy(&(xa_air_v_type_is_p(mty, "val"))) &&
            (!(al_truthy(&(xa_air_v_op_is_val_p(vop, valtbl, data_map)))))) {
            xa_air_v_push_err(
                e4,
                fn_name,
                blk_name,
                src,
                concat(opstr, " val store requires tagged val operand")
            )
        } else {
            e4
        }
    } else if (opstr == "l.storex") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bop = (if pairp(rem) { head(rem) } else { None });
        let bty = (if pairp(rem) { xa_air_v_op_type(bop, valtbl) } else { None });
        let ity = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let vop = (if pairp(rem) { head(reverse(rem)) } else { None });
        let vty = xa_air_v_op_type(vop, valtbl);
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.storex cannot have dsts")
        };
        let e2 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.storex base must be val or ptr")
        };
        let e3 = xa_air_v_check_idx_tail(
            rem,
            true,
            valtbl,
            fn_name,
            blk_name,
            src,
            "l.storex",
            if ((!ity.is_none()) && al_truthy(&(xa_air_v_type_is_p(ity, "i64")))) {
                e2
            } else {
                xa_air_v_push_err(e2, fn_name, blk_name, src, "l.storex index must be i64")
            }
        );
        let e4 = xa_air_v_check_mut_base(
            bop,
            priv_p,
            fn_name,
            blk_name,
            src,
            "l.storex",
            if ((!vty.is_none()) && (mty.is_none() || al_truthy(&(xa_air_type_eq_p(vty, mty))))) {
                e3
            } else {
                xa_air_v_push_err(e3, fn_name, blk_name, src, "l.storex stored value mismatches imm-type")
            }
        );
        if (al_truthy(&(xa_air_v_type_is_p(mty, "val"))) &&
            (!(al_truthy(&(xa_air_v_op_is_val_p(vop, valtbl, data_map)))))) {
            xa_air_v_push_err(e4, fn_name, blk_name, src, "l.storex val store requires tagged val operand")
        } else {
            e4
        }
    } else if (opstr == "l.store.wb") {
        let mops = xa_air_v_mem_operands(args);
        let mty = nth(0, mops);
        let base_op = nth(1, mops);
        let off_op = nth(2, mops);
        let val_op = nth(3, mops);
        let bty = xa_air_v_op_type(base_op, valtbl);
        let oty = xa_air_v_op_type(off_op, valtbl);
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.store.wb cannot have dsts")
        };
        let e2 = if (mty.is_none() || al_truthy(&(xa_air_v_type_is_p(mty, "val")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.store.wb imm-type must be val")
        };
        let e3 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.store.wb base must be val or ptr")
        };
        let e4 = if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e3
        } else {
            xa_air_v_push_err(e3, fn_name, blk_name, src, "l.store.wb offset must be i64")
        };
        let e5 = if al_truthy(&(xa_air_v_op_is_val_p(val_op, valtbl, data_map))) {
            e4
        } else {
            xa_air_v_push_err(e4, fn_name, blk_name, src, "l.store.wb value must have tagged val type")
        };
        if (al_eq(xa_air_v_op_tag(base_op), sym("imm-data")) ||
            (al_eq(xa_air_v_op_tag(base_op), sym("var")) &&
                al_truthy(&(xa_air_v_val_immutable_p(xa_air_v_op_arg1(base_op), valtbl, blocks))))) {
            xa_air_v_push_err(e5, fn_name, blk_name, src, "l.store.wb illegal on immutable or constant base")
        } else {
            e5
        }
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-conv.
pub fn xa_air_v_typing_conv_op_p(opstr: Val) -> bool {
    (
        (opstr == "l.bitcast") ||
        (
            (opstr == "l.val.bits") ||
            (
                (opstr == "l.fix.word") ||
                (
                    (opstr == "l.alloc") ||
                    (
                        (opstr == "l.alloc.fill") ||
                        (
                            (opstr == "l.tag") ||
                            (
                                (opstr == "l.addr") ||
                                (
                                    (opstr == "l.add") ||
                                    (
                                        (opstr == "l.sub") ||
                                        (
                                            (opstr == "l.mul") ||
                                            (
                                                (opstr == "l.and") ||
                                                (
                                                    (opstr == "l.or") ||
                                                    (
                                                        (opstr == "l.xor") ||
                                                        (
                                                            (opstr == "l.shl") ||
                                                            (
                                                                (opstr == "l.shr") ||
                                                                (
                                                                    (opstr == "l.sar") ||
                                                                    (
                                                                        (opstr == "l.sdiv") ||
                                                                        (
                                                                            (opstr == "l.udiv") ||
                                                                            (
                                                                                (opstr == "l.srem") ||
                                                                                (
                                                                                    (opstr == "l.urem") ||
                                                                                    (
                                                                                        (opstr == "l.mulh") ||
                                                                                        (
                                                                                            (opstr == "l.umulh") ||
                                                                                            (
                                                                                                (opstr == "l.not") ||
                                                                                                (
                                                                                                    (opstr == "l.neg") ||
                                                                                                    (
                                                                                                        (opstr == "l.popcnt") ||
                                                                                                        (
                                                                                                            (opstr == "l.clz") ||
                                                                                                            (
                                                                                                                (opstr == "l.ctz") ||
                                                                                                                (
                                                                                                                    (opstr == "l.bswap") ||
                                                                                                                    (
                                                                                                                        (opstr == "l.rotr32") ||
                                                                                                                        (
                                                                                                                            (opstr == "l.zext") ||
                                                                                                                            (
                                                                                                                                (opstr == "l.sext") ||
                                                                                                                                (
                                                                                                                                    (opstr == "l.trunc") ||
                                                                                                                                    (
                                                                                                                                        (opstr == "l.add.ovf") ||
                                                                                                                                        (
                                                                                                                                            (opstr == "l.sub.ovf") ||
                                                                                                                                            ((opstr == "l.mul.ovf") || ((opstr == "l.add.c") || (opstr == "l.sub.c")))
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

/// Bitcasts, scalar conversions, allocations, tags, and raw-integer ALU ops.
pub fn xa_air_v_check_inst_typing_conv(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if (opstr == "l.bitcast") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let src_op = if al_truthy(&(has_ty)) {
            (if pairp(tail(args)) { nth(1, args) } else { None })
        } else {
            head(args)
        };
        let sty = xa_air_v_op_type(src_op, valtbl);
        let e1 = if (ndsts == 1) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.bitcast requires 1 dst")
        };
        let e2 = if (mty.is_none() || d0ty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.bitcast dst type mismatches imm-type")
        };
        let bad_d = if d0ty.is_none() {
            true
        } else {
            al_or(
                xa_air_v_type_is_p(d0ty, "val"),
                || al_or(
                    xa_air_v_type_is_p(d0ty, "ptr"),
                    || al_or(xa_air_v_type_is_p(d0ty, "b1"), || xa_air_v_vec_type_p(d0ty))
                )
            )
        };
        let bad_s = if sty.is_none() {
            true
        } else {
            al_or(
                xa_air_v_type_is_p(sty, "val"),
                || al_or(
                    xa_air_v_type_is_p(sty, "ptr"),
                    || al_or(xa_air_v_type_is_p(sty, "b1"), || xa_air_v_vec_type_p(sty))
                )
            )
        };
        if (al_truthy(&(bad_d)) ||
            al_truthy(&(bad_s)) ||
            (!(xa_air_type_bytes(d0ty) == xa_air_type_bytes(sty)))) {
            xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                xa_cat4("Illegal l.bitcast between ", format_sexp(sty), " and ", format_sexp(d0ty))
            )
        } else {
            e2
        }
    } else if (opstr == "l.val.bits") {
        let vty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.val.bits must produce 1 i64 dst")
        };
        if ((!vty.is_none()) && al_truthy(&(xa_air_v_type_is_p(vty, "val")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.val.bits arg0 must have type val")
        }
    } else if (opstr == "l.fix.word") {
        let wty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.fix.word must produce 1 val dst")
        };
        if ((!wty.is_none()) && al_truthy(&(xa_air_v_type_is_p(wty, "i64")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.fix.word arg0 must have type i64")
        }
    } else if ((opstr == "l.alloc") || (opstr == "l.alloc.fill")) {
        let nty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let hty = (if (pairp(args) && pairp(tail(args))) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "ptr")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 ptr dst"))
        };
        let e2 = if ((!nty.is_none()) && al_truthy(&(xa_air_v_type_is_p(nty, "i64")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " size must be i64"))
        };
        let e3 = if ((!hty.is_none()) && al_truthy(&(xa_air_v_type_is_p(hty, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, concat(opstr, " header must be i64"))
        };
        if (opstr == "l.alloc.fill") {
            let fty = if (pairp(args) && pairp(tail(tail(args)))) {
                xa_air_v_op_type(nth(2, args), valtbl)
            } else {
                None
            };
            if (fty.is_none() ||
                al_truthy(&(xa_air_v_vec_type_p(fty))) ||
                al_truthy(&(xa_air_v_type_is_p(fty, "ptr")))) {
                xa_air_v_push_err(
                    e3,
                    fn_name,
                    blk_name,
                    src,
                    "l.alloc.fill fill operand must be a non-ptr scalar or val"
                )
            } else {
                e3
            }
        } else {
            e3
        }
    } else if (opstr == "l.tag") {
        let pty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let t_op = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.tag must produce 1 val dst")
        };
        let e2 = if ((!pty.is_none()) && al_truthy(&(xa_air_v_type_is_p(pty, "ptr")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tag arg0 must have type ptr")
        };
        if al_eq(xa_air_v_op_tag(t_op), sym("imm-i")) {
            let tg = xa_air_v_op_arg1(t_op);
            if ((tg >= 1) && (tg <= 6)) {
                e2
            } else {
                xa_air_v_push_err(
                    e2,
                    fn_name,
                    blk_name,
                    src,
                    concat("l.tag immediate tag must be in 1..6, got ", tg.to_string())
                )
            }
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.tag arg1 must be imm-i in 1..6")
        }
    } else if (opstr == "l.addr") {
        let vty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "ptr")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.addr must produce 1 ptr dst")
        };
        if ((!vty.is_none()) && al_truthy(&(xa_air_v_type_is_p(vty, "val")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.addr arg0 must have type val")
        }
    } else if ((opstr == "l.add") ||
        (opstr == "l.sub") ||
        (opstr == "l.mul") ||
        (opstr == "l.and") ||
        (opstr == "l.or") ||
        (opstr == "l.xor") ||
        (opstr == "l.shl") ||
        (opstr == "l.shr") ||
        (opstr == "l.sar") ||
        (opstr == "l.sdiv") ||
        (opstr == "l.udiv") ||
        (opstr == "l.srem") ||
        (opstr == "l.urem") ||
        (opstr == "l.mulh") ||
        (opstr == "l.umulh") ||
        (opstr == "l.not") ||
        (opstr == "l.neg") ||
        (opstr == "l.popcnt") ||
        (opstr == "l.clz") ||
        (opstr == "l.ctz") ||
        (opstr == "l.bswap") ||
        (opstr == "l.rotr32")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_raw_int_type_p(d0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 raw integer dst"))
        };
        xa_air_v_check_all_args_raw_int(args, valtbl, fn_name, blk_name, src, opstr, e1)
    } else if ((opstr == "l.zext") || (opstr == "l.sext") || (opstr == "l.trunc")) {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let src_op = if al_truthy(&(has_ty)) {
            (if pairp(tail(args)) { nth(1, args) } else { None })
        } else {
            head(args)
        };
        let sty = xa_air_v_op_type(src_op, valtbl);
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_raw_int_type_p(d0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 raw integer dst"))
        };
        let e2 = if (mty.is_none() || d0ty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " dst type mismatches imm-type"))
        };
        if ((!sty.is_none()) &&
            (al_truthy(&(xa_air_v_raw_int_type_p(sty))) ||
                ((opstr == "l.zext") && al_truthy(&(xa_air_v_type_is_p(sty, "b1")))))) {
            e2
        } else {
            xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                concat(opstr, " invalid source type ", format_sexp(sty))
            )
        }
    } else if ((opstr == "l.add.ovf") ||
        (opstr == "l.sub.ovf") ||
        (opstr == "l.mul.ovf") ||
        (opstr == "l.add.c") ||
        (opstr == "l.sub.c")) {
        let e1 = if ((ndsts == 2) &&
                al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(nth(0, dsts)), "i64"))) &&
                al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(nth(1, dsts)), "b1")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must have dsts (i64 b1)"))
        };
        xa_air_v_check_all_args_type(args, "i64", valtbl, fn_name, blk_name, src, opstr, e1)
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-cmp.
pub fn xa_air_v_typing_cmp_op_p(opstr: Val) -> bool {
    (
        (opstr == "l.eq") ||
        (
            (opstr == "l.ne") ||
            (
                (opstr == "l.lt") ||
                (
                    (opstr == "l.le") ||
                    (
                        (opstr == "l.gt") ||
                        (
                            (opstr == "l.ge") ||
                            (
                                (opstr == "l.ult") ||
                                (
                                    (opstr == "l.ule") ||
                                    (
                                        (opstr == "l.ugt") ||
                                        (
                                            (opstr == "l.uge") ||
                                            (
                                                (opstr == "l.fcmp") ||
                                                (
                                                    (opstr == "l.select") ||
                                                    (
                                                        (opstr == "l.fadd") ||
                                                        (
                                                            (opstr == "l.fsub") ||
                                                            (
                                                                (opstr == "l.fmul") ||
                                                                (
                                                                    (opstr == "l.fdiv") ||
                                                                    (
                                                                        (opstr == "l.fsqrt") ||
                                                                        (
                                                                            (opstr == "l.ffloor") ||
                                                                            (
                                                                                (opstr == "l.fceil") ||
                                                                                (
                                                                                    (opstr == "l.ftrunc") ||
                                                                                    (
                                                                                        (opstr == "l.fma") ||
                                                                                        (
                                                                                            (opstr == "l.fmsub") ||
                                                                                            (
                                                                                                (opstr == "l.fmin") ||
                                                                                                (
                                                                                                    (opstr == "l.fmax") ||
                                                                                                    (
                                                                                                        (opstr == "l.cvt.i64.f64") ||
                                                                                                        (
                                                                                                            (opstr == "l.cvt.f64.i64") ||
                                                                                                            (
                                                                                                                (opstr == "l.cvt.f32.f64") ||
                                                                                                                (
                                                                                                                    (opstr == "l.cvt.f64.f32") ||
                                                                                                                    ((opstr == "l.cas") || ((opstr == "l.xchg") || (opstr == "l.xadd")))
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

/// Comparisons, float arithmetic, conversions, and atomic compare-exchange ops.
pub fn xa_air_v_check_inst_typing_cmp(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if ((opstr == "l.eq") ||
        (opstr == "l.ne") ||
        (opstr == "l.lt") ||
        (opstr == "l.le") ||
        (opstr == "l.gt") ||
        (opstr == "l.ge") ||
        (opstr == "l.ult") ||
        (opstr == "l.ule") ||
        (opstr == "l.ugt") ||
        (opstr == "l.uge")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "b1")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 b1 dst"))
        };
        xa_air_v_check_all_args_int_or_ptr(args, valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "l.fcmp") {
        xa_air_v_check_fcmp(args, ndsts, d0ty, valtbl, fn_name, blk_name, src, errs)
    } else if (opstr == "l.select") {
        let cty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let t1 = (if (pairp(args) && pairp(tail(args))) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
        let t2 = if (pairp(args) && pairp(tail(tail(args)))) {
            xa_air_v_op_type(nth(2, args), valtbl)
        } else {
            None
        };
        let e1 = if (ndsts == 1) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.select requires 1 dst")
        };
        let e2 = if ((!cty.is_none()) && al_truthy(&(xa_air_v_type_is_p(cty, "b1")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.select cond must be b1")
        };
        if ((!d0ty.is_none()) &&
            (!t1.is_none()) &&
            (!t2.is_none()) &&
            al_truthy(&(xa_air_type_eq_p(d0ty, t1))) &&
            al_truthy(&(xa_air_type_eq_p(d0ty, t2)))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.select arm types must match dst type")
        }
    } else if ((opstr == "l.fadd") ||
        (opstr == "l.fsub") ||
        (opstr == "l.fmul") ||
        (opstr == "l.fdiv") ||
        (opstr == "l.fsqrt") ||
        (opstr == "l.fma") ||
        (opstr == "l.fmsub")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_float_type_p(d0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 float dst"))
        };
        xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1)
    } else if ((opstr == "l.fmin") ||
        (opstr == "l.fmax") ||
        (opstr == "l.ffloor") ||
        (opstr == "l.fceil") ||
        (opstr == "l.ftrunc")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "f64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 f64 dst"))
        };
        xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "l.cvt.i64.f64") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.i64.f64 must produce i64")
        };
        xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "l.cvt.f64.i64") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "f64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f64.i64 must produce f64")
        };
        xa_air_v_check_all_args_type(args, "i64", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "l.cvt.f32.f64") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "f32")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f32.f64 must produce f32")
        };
        xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "l.cvt.f64.f32") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "f64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f64.f32 must produce f64")
        };
        xa_air_v_check_all_args_type(args, "f32", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "l.cas") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bty = (if pairp(rem) { xa_air_v_op_type(nth(0, rem), valtbl) } else { None });
        let oty = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let oldty = if (pairp(rem) && pairp(tail(tail(rem)))) {
            xa_air_v_op_type(nth(2, rem), valtbl)
        } else {
            None
        };
        let newty = if (pairp(rem) && pairp(tail(tail(tail(rem))))) {
            xa_air_v_op_type(nth(3, rem), valtbl)
        } else {
            None
        };
        let e1 = if ((ndsts == 1) || (ndsts == 2)) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cas must have 1 or 2 dsts")
        };
        let e2 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.cas base must be val or ptr")
        };
        let e3 = if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.cas offset must be i64")
        };
        let e3b = xa_air_v_check_mut_base(
            (if pairp(rem) { nth(0, rem) } else { None }),
            priv_p,
            fn_name,
            blk_name,
            src,
            "l.cas",
            e3
        );
        if ((!mty.is_none()) &&
            (!oldty.is_none()) &&
            (!newty.is_none()) &&
            al_truthy(&(xa_air_type_eq_p(oldty, mty))) &&
            al_truthy(&(xa_air_type_eq_p(newty, mty)))) {
            e3b
        } else {
            xa_air_v_push_err(e3b, fn_name, blk_name, src, "l.cas old/new types must match imm-type")
        }
    } else if ((opstr == "l.xchg") || (opstr == "l.xadd")) {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bty = (if pairp(rem) { xa_air_v_op_type(nth(0, rem), valtbl) } else { None });
        let oty = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let vty = if (pairp(rem) && pairp(tail(tail(rem)))) {
            xa_air_v_op_type(nth(2, rem), valtbl)
        } else {
            None
        };
        let e1 = if ((ndsts == 1) && (mty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty))))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " dst must match imm-type"))
        };
        let e2 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " base must be val or ptr"))
        };
        let e3 = if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, concat(opstr, " offset must be i64"))
        };
        let e3b = xa_air_v_check_mut_base(
            (if pairp(rem) { nth(0, rem) } else { None }),
            priv_p,
            fn_name,
            blk_name,
            src,
            opstr,
            e3
        );
        if ((!vty.is_none()) && (mty.is_none() || al_truthy(&(xa_air_type_eq_p(vty, mty))))) {
            e3b
        } else {
            xa_air_v_push_err(e3b, fn_name, blk_name, src, concat(opstr, " value must match imm-type"))
        }
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-h.
pub fn xa_air_v_typing_h_op_p(opstr: Val) -> bool {
    (
        (opstr == "h.refine") ||
        (
            (opstr == "h.f64.unbox") ||
            (
                (opstr == "h.f64.box") ||
                (
                    (opstr == "h.is") ||
                    (
                        (opstr == "h.null?") ||
                        (
                            (opstr == "h.fx.eq") ||
                            (
                                (opstr == "h.fx.lt") ||
                                (
                                    (opstr == "h.fx.le") ||
                                    (
                                        (opstr == "h.fx.gt") ||
                                        (
                                            (opstr == "h.fx.ge") ||
                                            (
                                                (opstr == "h.num.eq") ||
                                                (
                                                    (opstr == "h.lt") ||
                                                    (
                                                        (opstr == "h.le") ||
                                                        (
                                                            (opstr == "h.gt") ||
                                                            (
                                                                (opstr == "h.ge") ||
                                                                (
                                                                    (opstr == "h.eq") ||
                                                                    (
                                                                        (opstr == "h.ne") ||
                                                                        (
                                                                            (opstr == "h.equal") ||
                                                                            (
                                                                                (opstr == "h.const") ||
                                                                                (
                                                                                    (opstr == "h.check") ||
                                                                                    (
                                                                                        (opstr == "h.add") ||
                                                                                        (
                                                                                            (opstr == "h.sub") ||
                                                                                            (
                                                                                                (opstr == "h.mul") ||
                                                                                                (
                                                                                                    (opstr == "h.div") ||
                                                                                                    (
                                                                                                        (opstr == "h.mod") ||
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
                                                                                                                                                    (opstr == "h.cons") ||
                                                                                                                                                    (
                                                                                                                                                        (opstr == "h.car") ||
                                                                                                                                                        (
                                                                                                                                                            (opstr == "h.cdr") ||
                                                                                                                                                            (
                                                                                                                                                                (opstr == "h.vec.new") ||
                                                                                                                                                                (
                                                                                                                                                                    (opstr == "h.vec.len") ||
                                                                                                                                                                    (
                                                                                                                                                                        (opstr == "h.str.len") ||
                                                                                                                                                                        (
                                                                                                                                                                            (opstr == "h.str.cat") ||
                                                                                                                                                                            (
                                                                                                                                                                                (opstr == "h.map.get") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (opstr == "h.map.put") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (opstr == "h.map.put.reuse") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (opstr == "h.rev.reuse") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (opstr == "h.vec.ref") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (opstr == "h.vec.set") ||
                                                                                                                                                                                                    ((opstr == "h.vec.set.reuse") || ((opstr == "h.str.byte") || (opstr == "h.arena.exit")))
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

/// AIR-H value, unboxing, checked, vector, and arena-exit ops.
pub fn xa_air_v_check_inst_typing_h(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if (opstr == "h.refine") {
        let a0 = (if pairp(args) { nth(0, args) } else { None });
        let a1 = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
        let a0ty = xa_air_v_op_type(a0, valtbl);
        let e1 = if ((ndsts == 1) && (!a0ty.is_none()) && al_truthy(&(xa_air_type_eq_p(d0ty, a0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "h.refine dst type must match input type")
        };
        if (al_eq(xa_air_v_op_tag(a1), sym("imm-fact")) &&
            al_truthy(&(xa_air_fact_dyn_p(xa_air_v_op_arg1(a1))))) {
            e1
        } else {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                "h.refine fact must be dynamically checkable (unique/young/immutable/noescape forbidden)"
            )
        }
    } else if (opstr == "h.f64.unbox") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "f64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "h.f64.unbox must produce f64")
        };
        xa_air_v_check_all_args_type(args, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "h.f64.box") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "h.f64.box must produce val")
        };
        xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if ((opstr == "h.is") ||
        (opstr == "h.null?") ||
        (opstr == "h.fx.eq") ||
        (opstr == "h.fx.lt") ||
        (opstr == "h.fx.le") ||
        (opstr == "h.fx.gt") ||
        (opstr == "h.fx.ge") ||
        (opstr == "h.num.eq") ||
        (opstr == "h.lt") ||
        (opstr == "h.le") ||
        (opstr == "h.gt") ||
        (opstr == "h.ge") ||
        (opstr == "h.eq") ||
        (opstr == "h.ne") ||
        (opstr == "h.equal")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "b1")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce b1"))
        };
        let vargs = if ((opstr == "h.is") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))) {
            tail(args)
        } else {
            args
        };
        xa_air_v_check_all_args_type(vargs, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if (opstr == "h.const") {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "h.const must produce 1 val dst")
        };
        let a0 = (if pairp(args) { head(args) } else { None });
        if (priv_p.is_none() && al_eq(xa_air_v_op_tag(a0), sym("imm-data"))) {
            let dk = xa_sb_get_val(xa_air_v_op_arg1(a0), data_map);
            if (al_truthy(&(xa_air_v_data_kind_val_p(dk))) || (dk == "f64")) {
                e1
            } else {
                xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    concat("h.const cannot load non-val data kind ", dk.to_string())
                )
            }
        } else {
            e1
        }
    } else if ((opstr == "h.check") ||
        (opstr == "h.add") ||
        (opstr == "h.sub") ||
        (opstr == "h.mul") ||
        (opstr == "h.div") ||
        (opstr == "h.mod") ||
        (opstr == "h.fx.add") ||
        (opstr == "h.fx.sub") ||
        (opstr == "h.fx.mul") ||
        (opstr == "h.fx.div") ||
        (opstr == "h.fx.mod") ||
        (opstr == "h.fx.and") ||
        (opstr == "h.fx.or") ||
        (opstr == "h.fx.xor") ||
        (opstr == "h.fx.shl") ||
        (opstr == "h.fx.shr") ||
        (opstr == "h.cons") ||
        (opstr == "h.car") ||
        (opstr == "h.cdr") ||
        (opstr == "h.vec.new") ||
        (opstr == "h.vec.len") ||
        (opstr == "h.str.len") ||
        (opstr == "h.str.cat") ||
        (opstr == "h.map.get") ||
        (opstr == "h.map.put") ||
        (opstr == "h.map.put.reuse") ||
        (opstr == "h.rev.reuse")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 val dst"))
        };
        let vargs = if ((opstr == "h.check") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))) {
            tail(args)
        } else {
            args
        };
        xa_air_v_check_all_args_type(vargs, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    } else if ((opstr == "h.vec.ref") ||
        (opstr == "h.vec.set") ||
        (opstr == "h.vec.set.reuse") ||
        (opstr == "h.str.byte")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 val dst"))
        };
        let a0ty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let a1ty = (if (pairp(args) && pairp(tail(args))) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
        let e2 = if ((!a0ty.is_none()) && al_truthy(&(xa_air_v_type_is_p(a0ty, "val")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " arg0 must be val"))
        };
        let e3 = if ((!a1ty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(a1ty, "val"))) || al_truthy(&(xa_air_v_type_is_p(a1ty, "i64"))))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, concat(opstr, " index must be val or i64"))
        };
        if ((opstr == "h.vec.set") || (opstr == "h.vec.set.reuse")) {
            let a2ty = if (pairp(args) && pairp(tail(tail(args)))) {
                xa_air_v_op_type(nth(2, args), valtbl)
            } else {
                None
            };
            if ((!a2ty.is_none()) && al_truthy(&(xa_air_v_type_is_p(a2ty, "val")))) {
                e3
            } else {
                xa_air_v_push_err(e3, fn_name, blk_name, src, concat(opstr, " elem must be val"))
            }
        } else {
            e3
        }
    } else if (opstr == "h.arena.exit") {
        let e1 = if (ndsts == xa_list_len(args)) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "h.arena.exit dst count must equal arg count")
        };
        xa_air_v_check_all_args_type(args, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-vec-a.
pub fn xa_air_v_typing_vec_a_op_p(opstr: Val) -> bool {
    (
        (opstr == "v.load") ||
        (
            (opstr == "v.store") ||
            (
                (opstr == "v.add") ||
                (
                    (opstr == "v.sub") ||
                    (
                        (opstr == "v.mul") ||
                        (
                            (opstr == "v.min") ||
                            (
                                (opstr == "v.max") ||
                                (
                                    (opstr == "v.fma") ||
                                    (
                                        (opstr == "v.cmpeq") ||
                                        (
                                            (opstr == "v.cmpgt") ||
                                            (
                                                (opstr == "v.or") ||
                                                (
                                                    (opstr == "v.and") ||
                                                    (
                                                        (opstr == "v.xor") ||
                                                        (
                                                            (opstr == "v.broadcast") ||
                                                            (
                                                                (opstr == "v.pack") ||
                                                                ((opstr == "v.packh") || ((opstr == "v.widen") || ((opstr == "v.div") || (opstr == "v.sqrt"))))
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

/// SIMD loads, stores, arithmetic, broadcast, and widen ops.
pub fn xa_air_v_check_inst_typing_vec_a(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if (opstr == "v.load") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bty = (if pairp(rem) { xa_air_v_op_type(nth(0, rem), valtbl) } else { None });
        let oty = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_vec_type_p(d0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.load must produce vec dst")
        };
        let e2 = if (mty.is_none() || d0ty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.load dst mismatches imm-type")
        };
        let e3 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "v.load base must be val or ptr")
        };
        if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e3
        } else {
            xa_air_v_push_err(e3, fn_name, blk_name, src, "v.load offset must be i64")
        }
    } else if (opstr == "v.store") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let bty = (if pairp(rem) { xa_air_v_op_type(nth(0, rem), valtbl) } else { None });
        let oty = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
        let vty = if (pairp(rem) && pairp(tail(tail(rem)))) {
            xa_air_v_op_type(nth(2, rem), valtbl)
        } else {
            None
        };
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.store cannot have dsts")
        };
        let e2 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "val"))) || al_truthy(&(xa_air_v_type_is_p(bty, "ptr"))))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.store base must be val or ptr")
        };
        let e3 = if ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "v.store offset must be i64")
        };
        let e3b = xa_air_v_check_mut_base(
            (if pairp(rem) { nth(0, rem) } else { None }),
            priv_p,
            fn_name,
            blk_name,
            src,
            "v.store",
            e3
        );
        if (al_truthy(&(xa_air_v_vec_type_p(vty))) &&
            (mty.is_none() || al_truthy(&(xa_air_type_eq_p(vty, mty))))) {
            e3b
        } else {
            xa_air_v_push_err(e3b, fn_name, blk_name, src, "v.store value must be vec matching imm-type")
        }
    } else if ((opstr == "v.add") ||
        (opstr == "v.sub") ||
        (opstr == "v.mul") ||
        (opstr == "v.min") ||
        (opstr == "v.max") ||
        (opstr == "v.fma") ||
        (opstr == "v.cmpeq") ||
        (opstr == "v.cmpgt") ||
        (opstr == "v.or") ||
        (opstr == "v.and") ||
        (opstr == "v.xor")) {
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_vec_type_p(d0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce vec dst"))
        };
        xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1)
    } else if ((opstr == "v.div") || (opstr == "v.sqrt")) {
        let e1 = if ((ndsts == 1) &&
                al_truthy(&(xa_air_v_vec_type_p(d0ty))) &&
                ((nth(1, d0ty)).to_string() == "f64") &&
                ((nth(2, d0ty) == 2) || (nth(2, d0ty) == 4))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat(opstr, " must produce one (vec f64 2) or (vec f64 4) dst")
            )
        };
        xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1)
    } else if ((opstr == "v.pack") || (opstr == "v.packh")) {
        xa_air_v_check_pack(opstr, ndsts, d0ty, args, valtbl, fn_name, blk_name, src, errs)
    } else if (opstr == "v.broadcast") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = if al_truthy(&(has_ty)) {
            (if pairp(tail(args)) { nth(1, args) } else { None })
        } else {
            head(args)
        };
        let sty = xa_air_v_op_type(src_op, valtbl);
        let ety = (if al_truthy(&(xa_air_v_vec_type_p(d0ty))) { nth(1, d0ty) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_vec_type_p(d0ty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.broadcast must produce vec dst")
        };
        if ((!ety.is_none()) &&
            (!sty.is_none()) &&
            (al_truthy(&(xa_air_type_eq_p(sty, ety))) ||
                (al_truthy(&(xa_air_v_type_is_p(sty, "i64"))) &&
                    ((ety == "i8") || (ety == "i16") || (ety == "i32"))) ||
                ((ety == "f32") && al_eq(xa_air_v_op_tag(src_op), sym("imm-f"))))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.broadcast arg must match vec element type")
        }
    } else if (opstr == "v.widen") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let src_op = (if pairp(rem) { head(rem) } else { None });
        let sty = xa_air_v_op_type(src_op, valtbl);
        let pair_ok = if al_truthy(&(xa_air_v_vec_type_p(sty))) {
            if al_truthy(&(xa_air_v_vec_type_p(d0ty))) {
                (
                    (
                        ((nth(1, sty) == "f32") && (nth(1, d0ty) == "f64")) ||
                        ((nth(1, sty) == "i32") && (nth(1, d0ty) == "i64"))
                    ) &&
                    (nth(2, sty) >= nth(2, d0ty))
                )
            } else {
                None
            }
        } else {
            None
        };
        let e0 = if (pairp(rem) && tail(rem).is_none()) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.widen expects exactly 1 vector operand")
        };
        let e1 = if (ndsts == 1) {
            e0
        } else {
            xa_air_v_push_err(e0, fn_name, blk_name, src, "v.widen must produce one vec dst")
        };
        let e2 = if (mty.is_none() || d0ty.is_none() || al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.widen dst mismatches imm-type")
        };
        if al_truthy(&(pair_ok)) {
            e2
        } else {
            xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                "v.widen needs (vec f32 M)->(vec f64 N) or (vec i32 M)->(vec i64 N), M >= N"
            )
        }
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-vec-b.
pub fn xa_air_v_typing_vec_b_op_p(opstr: Val) -> bool {
    (
        (opstr == "v.extract") ||
        ((opstr == "v.zeroupper") || ((opstr == "v.movemask") || (opstr == "v.reduce")))
    )
}

/// SIMD extract, zeroupper, movemask, and reduce ops.
pub fn xa_air_v_check_inst_typing_vec_b(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if (opstr == "v.extract") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let src_op = (if pairp(rem) { head(rem) } else { None });
        let k_op = (if (pairp(rem) && pairp(tail(rem))) { nth(1, rem) } else { None });
        let sty = xa_air_v_op_type(src_op, valtbl);
        let k = if ((!k_op.is_none()) && al_eq(xa_air_v_op_tag(k_op), sym("imm-i"))) {
            xa_air_v_op_arg1(k_op)
        } else {
            -1
        };
        let e0 = if (al_truthy(&(has_ty)) &&
                (ndsts == 1) &&
                (!d0ty.is_none()) &&
                al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.extract needs one dst of its imm-type")
        };
        let e1 = if (pairp(rem) && pairp(tail(rem)) && tail(tail(rem)).is_none() && (k >= 0)) {
            e0
        } else {
            xa_air_v_push_err(e0, fn_name, blk_name, src, "v.extract expects a vector and an immediate index")
        };
        if (!al_truthy(&(xa_air_v_vec_type_p(sty)))) {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.extract arg must be vec")
        } else if al_truthy(&(xa_air_v_vec_type_p(d0ty))) {
            if ((nth(1, d0ty) == nth(1, sty)) &&
                (al_wrap((nth(2, d0ty) * al_wrap((k + 1)))) <= nth(2, sty)) &&
                al_truthy(&(xa_air_v_extract_part_bytes_ok_p(d0ty)))) {
                e1
            } else {
                xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    "v.extract sub-vector out of range, element mismatch, or not 4, 8 or 16 bytes"
                )
            }
        } else if ((!d0ty.is_none()) && al_truthy(&(xa_air_type_eq_p(d0ty, nth(1, sty)))) && (k < nth(2, sty))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.extract lane out of range or element mismatch")
        }
    } else if (opstr == "v.zeroupper") {
        if ((ndsts == 0) && args.is_none()) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.zeroupper takes no operands and no dsts")
        }
    } else if (opstr == "v.movemask") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let src_op = (if pairp(rem) { head(rem) } else { None });
        let sty = xa_air_v_op_type(src_op, valtbl);
        let e0 = if (pairp(rem) && tail(rem).is_none()) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.movemask expects exactly 1 vector operand")
        };
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            e0
        } else {
            xa_air_v_push_err(e0, fn_name, blk_name, src, "v.movemask must produce i64 dst")
        };
        let e2 = if (mty.is_none() || sty.is_none() || al_truthy(&(xa_air_type_eq_p(sty, mty)))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "v.movemask arg mismatches imm-type")
        };
        if al_truthy(&(xa_air_v_vec_type_p(sty))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "v.movemask arg must be vec")
        }
    } else if (opstr == "v.reduce") {
        let has_rop = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")));
        let rop = (if al_truthy(&(has_rop)) { string_downcase(xa_air_v_op_arg1(head(args))) } else { "add" });
        let rem0 = (if al_truthy(&(has_rop)) { tail(args) } else { args });
        let has_ty = (pairp(rem0) && al_eq(xa_air_v_op_tag(head(rem0)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(rem0)) } else { None });
        let rem = (if al_truthy(&(has_ty)) { tail(rem0) } else { rem0 });
        let src_op = (if pairp(rem) { head(rem) } else { None });
        let sty = xa_air_v_op_type(src_op, valtbl);
        let e0 = if (pairp(rem) && tail(rem).is_none()) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "v.reduce expects exactly 1 vector operand")
        };
        let e1 = if (mty.is_none() || sty.is_none() || al_truthy(&(xa_air_type_eq_p(sty, mty)))) {
            e0
        } else {
            xa_air_v_push_err(e0, fn_name, blk_name, src, "v.reduce arg mismatches imm-type")
        };
        let ety = (if al_truthy(&(xa_air_v_vec_type_p(sty))) { nth(1, sty) } else { None });
        let rop_ok = (if ((rop == "add") || (rop == "mul") || (rop == "min") || (rop == "max")) { true } else { (if ((rop == "and") || (rop == "or") || (rop == "xor")) { (!al_truthy(&(xa_air_v_float_type_p(ety)))) } else { None }) });
        let e2 = if (ety.is_none() || al_truthy(&(rop_ok))) {
            e1
        } else {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                xa_cat4("v.reduce invalid reduction op ", rop, " for element type ", ety.to_string())
            )
        };
        if ((ndsts == 1) &&
            al_truthy(&(xa_air_v_vec_type_p(sty))) &&
            al_truthy(&(xa_air_type_eq_p(d0ty, ety)))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "v.reduce dst must match vec element type")
        }
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-misc.
pub fn xa_air_v_typing_misc_op_p(opstr: Val) -> bool {
    (
        (opstr == "l.clo.self") ||
        (
            (opstr == "l.ptr.to.i64") ||
            (
                (opstr == "l.i64.to.ptr") ||
                (
                    (opstr == "l.ptr.add") ||
                    (
                        (opstr == "l.val.from.i64") ||
                        (
                            (opstr == "l.hp.get") ||
                            (
                                (opstr == "l.hl.get") ||
                                (
                                    (opstr == "l.fp.get") ||
                                    (
                                        (opstr == "l.hp.set") ||
                                        (
                                            (opstr == "l.hl.set") ||
                                            (
                                                (opstr == "l.sym.addr") ||
                                                ((opstr == "l.alloca") || ((opstr == "l.icache.flush") || (opstr == "l.isa")))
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

/// Closure, pointer, header-pointer, symbol, alloca, and cache-flush ops.
pub fn xa_air_v_check_inst_typing_misc(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if (opstr == "l.clo.self") {
        if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.clo.self must produce 1 val dst")
        }
    } else if (opstr == "l.ptr.to.i64") {
        let pty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.ptr.to.i64 must produce 1 i64 dst")
        };
        if ((!pty.is_none()) && al_truthy(&(xa_air_v_type_is_p(pty, "ptr")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.ptr.to.i64 arg0 must have type ptr")
        }
    } else if (opstr == "l.i64.to.ptr") {
        let ity = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "ptr")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.i64.to.ptr must produce 1 ptr dst")
        };
        if ((!ity.is_none()) && al_truthy(&(xa_air_v_type_is_p(ity, "i64")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.i64.to.ptr arg0 must have type i64")
        }
    } else if (opstr == "l.ptr.add") {
        let pty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let ity = (if (pairp(args) && pairp(tail(args))) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "ptr")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.ptr.add must produce 1 ptr dst")
        };
        let e2 = if ((!pty.is_none()) && al_truthy(&(xa_air_v_type_is_p(pty, "ptr")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.ptr.add arg0 must have type ptr")
        };
        if ((!ity.is_none()) && al_truthy(&(xa_air_v_type_is_p(ity, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.ptr.add arg1 must have type i64")
        }
    } else if (opstr == "l.val.from.i64") {
        let wty = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "val")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.val.from.i64 must produce 1 val dst")
        };
        if ((!wty.is_none()) && al_truthy(&(xa_air_v_type_is_p(wty, "i64")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.val.from.i64 arg0 must have type i64")
        }
    } else if ((opstr == "l.hp.get") || (opstr == "l.hl.get") || (opstr == "l.fp.get")) {
        if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " must produce 1 i64 dst"))
        }
    } else if ((opstr == "l.hp.set") || (opstr == "l.hl.set")) {
        let ity = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " cannot have dsts"))
        };
        if ((!ity.is_none()) && al_truthy(&(xa_air_v_type_is_p(ity, "i64")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " arg0 must have type i64"))
        }
    } else if (opstr == "l.sym.addr") {
        let a0 = (if pairp(args) { nth(0, args) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.sym.addr must produce 1 i64 dst")
        };
        if al_eq(xa_air_v_op_tag(a0), sym("imm-sym")) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.sym.addr arg0 must be (sym LABEL)")
        }
    } else if (opstr == "l.alloca") {
        let a0 = (if pairp(args) { nth(0, args) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "ptr")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.alloca must produce 1 ptr dst")
        };
        if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) {
            let n = xa_air_v_op_arg1(a0);
            if (numberp(n) && (!f64p(n)) && (n >= 1) && (n <= 65536)) {
                e1
            } else {
                xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    concat("l.alloca size must be in 1..65536, got ", n.to_string())
                )
            }
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.alloca arg0 must be (i N) in 1..65536")
        }
    } else if (opstr == "l.icache.flush") {
        let t0 = (if pairp(args) { xa_air_v_op_type(nth(0, args), valtbl) } else { None });
        let t1 = (if (pairp(args) && pairp(tail(args))) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.icache.flush cannot have dsts")
        };
        let e2 = if ((!t0.is_none()) && al_truthy(&(xa_air_v_type_is_p(t0, "i64")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.icache.flush arg0 must have type i64")
        };
        if ((!t1.is_none()) && al_truthy(&(xa_air_v_type_is_p(t1, "i64")))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.icache.flush arg1 must have type i64")
        }
    } else if (opstr == "l.isa") {
        xa_air_v_check_isa_inst(inst, valtbl, fn_name, blk_name, errs)
    } else {
        errs
    }
}

/// True for opcodes handled by xa-air-v-check-inst-typing-sys.
pub fn xa_air_v_typing_sys_op_p(opstr: Val) -> bool {
    if (opstr == "l.sys") {
        true
    } else {
        if (opstr == "l.memcpy") {
            true
        } else {
            (if (opstr == "l.memset") { true } else { xa_air_v_any_call_op_p(opstr) })
        }
    }
}

/// System, memory-copy, memory-set, and call ops.
pub fn xa_air_v_check_inst_typing_sys(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    let args = xa_air_inst_args(inst);
    let dsts = xa_air_inst_dsts(inst);
    let src = xa_air_inst_src(inst);
    let ndsts = xa_list_len(dsts);
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    if (opstr == "l.sys") {
        let a0 = (if pairp(args) { nth(0, args) } else { None });
        let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "i64")))) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.sys must produce 1 i64 dst")
        };
        let e2 = (if (!(al_eq(xa_air_v_op_tag(a0), sym("imm-sym")))) { xa_air_v_push_err(e1, fn_name, blk_name, src, "l.sys arg0 must be syscall symbol") } else { (if (!al_truthy(&(xa_air_v_known_sys_p(xa_air_v_op_arg1(a0).to_string())))) { xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            concat("Unknown syscall name in l.sys: ", xa_air_v_op_arg1(a0).to_string())
        ) } else { e1 }) });
        if pairp(args) {
            xa_air_v_check_all_args_i64_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, e2)
        } else {
            e2
        }
    } else if (opstr == "l.memcpy") {
        let dst_op = (if pairp(args) { nth(0, args) } else { None });
        let src_op = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
        let dty = xa_air_v_op_type(dst_op, valtbl);
        let sty = xa_air_v_op_type(src_op, valtbl);
        let nty = if (pairp(args) && pairp(tail(tail(args)))) {
            xa_air_v_op_type(nth(2, args), valtbl)
        } else {
            None
        };
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.memcpy cannot have dsts")
        };
        let e2 = if ((!dty.is_none()) && al_truthy(&(xa_air_v_type_is_p(dty, "ptr")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.memcpy dst must be ptr")
        };
        let e2b = if al_truthy(&(xa_air_v_op_immutable_p(dst_op, valtbl, blocks))) {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.memcpy dst cannot be immutable or constant")
        } else {
            e2
        };
        let e3 = if ((!sty.is_none()) && al_truthy(&(xa_air_v_type_is_p(sty, "ptr")))) {
            e2b
        } else {
            xa_air_v_push_err(e2b, fn_name, blk_name, src, "l.memcpy src must be ptr")
        };
        if ((!nty.is_none()) && al_truthy(&(xa_air_v_type_is_p(nty, "i64")))) {
            e3
        } else {
            xa_air_v_push_err(e3, fn_name, blk_name, src, "l.memcpy size must be i64")
        }
    } else if (opstr == "l.memset") {
        let dst_op = (if pairp(args) { nth(0, args) } else { None });
        let dty = xa_air_v_op_type(dst_op, valtbl);
        let bty = (if (pairp(args) && pairp(tail(args))) { xa_air_v_op_type(nth(1, args), valtbl) } else { None });
        let nty = if (pairp(args) && pairp(tail(tail(args)))) {
            xa_air_v_op_type(nth(2, args), valtbl)
        } else {
            None
        };
        let e1 = if (ndsts == 0) {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, src, "l.memset cannot have dsts")
        };
        let e2 = if ((!dty.is_none()) && al_truthy(&(xa_air_v_type_is_p(dty, "ptr")))) {
            e1
        } else {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "l.memset dst must be ptr")
        };
        let e2b = if al_truthy(&(xa_air_v_op_immutable_p(dst_op, valtbl, blocks))) {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.memset dst cannot be immutable or constant")
        } else {
            e2
        };
        let e3 = if ((!bty.is_none()) &&
                (al_truthy(&(xa_air_v_type_is_p(bty, "i64"))) || al_truthy(&(xa_air_v_type_is_p(bty, "i8"))))) {
            e2b
        } else {
            xa_air_v_push_err(e2b, fn_name, blk_name, src, "l.memset byte must be i64 or i8")
        };
        if ((!nty.is_none()) && al_truthy(&(xa_air_v_type_is_p(nty, "i64")))) {
            e3
        } else {
            xa_air_v_push_err(e3, fn_name, blk_name, src, "l.memset size must be i64")
        }
    } else if al_truthy(&(xa_air_v_any_call_op_p(opstr))) {
        if ((opstr == "call.ext") || (opstr == "call.ext.raw")) {
            xa_air_v_check_inst_types_call_ext_hook(opstr, args, dsts, valtbl, fn_name, blk_name, src, errs)
        } else {
            let mvc = xa_air_v_count_mv_dsts(dsts, 0, 0);
            let e0 = xa_air_v_check_mv_counts(
                head(mvc),
                tail(mvc),
                concat(opstr, " result"),
                fn_name,
                blk_name,
                src,
                errs
            );
            let xargs = (if (opstr == "call.rt") { if ((xa_air_v_callee_name(args) == "rt_b_funcall") && pairp(args) && pairp(tail(args))) {
                tail(tail(args))
            } else {
                None
            } } else { (if pairp(args) { tail(args) } else { None }) });
            let exqw = (if xargs.is_none() { 0 } else { xa_air_v_extra_qwords_ops(xargs, valtbl, 0, 0, 0) });
            let e1 = xa_air_v_check_extra_args(exqw, opstr, fn_name, blk_name, src, e0);
            if ((opstr == "call") || (opstr == "call.u")) {
                let cname = xa_air_v_callee_name(args);
                let callee = (if cname.is_none() { None } else { xa_sb_get_val(cname, fn_map) });
                if callee.is_none() {
                    e1
                } else {
                    let e2 = xa_air_v_check_call_sig_args(tail(args), xa_air_fn_params(callee), 0, cname, valtbl, fn_name, blk_name, src, opstr, e1);
                    xa_air_v_check_call_sig_rets(dsts, xa_air_fn_rets(callee), 0, cname, fn_name, blk_name, src, opstr, e2)
                }
            } else {
                e1
            }
        }
    } else {
        errs
    }
}

/// Check that a uniform-result operation defines only values of the requested type.
pub fn xa_air_v_uniform_dsts_p(dsts: Val, ty: Val) -> Val {
    if dsts.is_none() {
        true
    } else if al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), ty))) {
        xa_air_v_uniform_dsts_p(tail(dsts), ty)
    } else {
        None
    }
}

/// Validate operands before they cross a boxed ABI, including the kind of static-data references.
pub fn xa_air_v_operands_typed_p(args: Val, ty: Val, valtbl: Val, data_map: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(if (ty == "val") {
        xa_air_v_op_is_val_p(head(args), valtbl, data_map)
    } else {
        xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), ty)
    })) {
        xa_air_v_operands_typed_p(tail(args), ty, valtbl, data_map)
    } else {
        None
    }
}

/// Match the 45 canonical __acr_b_* builtin closure symbols emitted by xa-acr-pass.
// local
fn xa_air_v_acr_clo_target_p(name: Val) -> Val {
    if al_truthy(&(string_eq_at(name, 0, "__acr_b_"))) {
        {
            let s = (&name[8..name.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            (
                (s == "self") ||
                (
                    (s == "spawn") ||
                    (
                        (s == "send") ||
                        (
                            (s == "recv") ||
                            (
                                (s == "recv_timeout") ||
                                (
                                    (s == "recv_mbox_raw") ||
                                    (
                                        (s == "monitor") ||
                                        (
                                            (s == "read_file") ||
                                            (
                                                (s == "write_file") ||
                                                (
                                                    (s == "append_file") ||
                                                    (
                                                        (s == "bytes_write_file") ||
                                                        (
                                                            (s == "fd_flock") ||
                                                            (
                                                                (s == "fd_fdatasync") ||
                                                                (
                                                                    (s == "fd_fsync_dir") ||
                                                                    (
                                                                        (s == "sys_stat") ||
                                                                        (
                                                                            (s == "sys_mkdir") ||
                                                                            (
                                                                                (s == "sys_rename") ||
                                                                                (
                                                                                    (s == "sys_unlink") ||
                                                                                    (
                                                                                        (s == "read_line") ||
                                                                                        (
                                                                                            (s == "sys_exec") ||
                                                                                            (
                                                                                                (s == "proc_spawn") ||
                                                                                                (
                                                                                                    (s == "proc_write") ||
                                                                                                    (
                                                                                                        (s == "proc_read_line") ||
                                                                                                        (
                                                                                                            (s == "proc_wait") ||
                                                                                                            (
                                                                                                                (s == "sys_lstat") ||
                                                                                                                (
                                                                                                                    (s == "sys_readlink") ||
                                                                                                                    (
                                                                                                                        (s == "sys_getcwd") ||
                                                                                                                        (
                                                                                                                            (s == "sys_readdir") ||
                                                                                                                            (
                                                                                                                                (s == "unix_listen") ||
                                                                                                                                (
                                                                                                                                    (s == "unix_connect") ||
                                                                                                                                    (
                                                                                                                                        (s == "unix_accept") ||
                                                                                                                                        (
                                                                                                                                            (s == "unix_read_line") ||
                                                                                                                                            (
                                                                                                                                                (s == "unix_read_line_bounded") ||
                                                                                                                                                (
                                                                                                                                                    (s == "unix_write") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "unix_write_bounded") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "unix_close") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "future") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "force") ||
                                                                                                                                                                    (
                                                                                                                                                                        (s == "pmap") ||
                                                                                                                                                                        (
                                                                                                                                                                            (s == "pmap_vec") ||
                                                                                                                                                                            (
                                                                                                                                                                                (s == "pfold") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (s == "par_run") ||
                                                                                                                                                                                    ((s == "node_listen") || ((s == "node_connect") || (s == "shm_ring_call")))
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
    } else {
        None
    }
}

/// Require a known local target, or a capture-free registered builtin, ACR builtin, or XAO sibling.
pub fn xa_air_v_boxed_clo_target_p(args: Val, fn_map: Val) -> Val {
    let name = xa_air_v_op_arg1(head(args));
    if (!stringp(name)) {
        None
    } else {
        let alias = string_eq_at(name, 0, "__xa_b_");
        let fn_ = xa_air_v_clo_local(name, fn_map);
        if fn_.is_none() {
            if tail(args).is_none() {
                al_or(
                    xa_air_v_acr_clo_target_p(name),
                    || if (!((xa_air_v_clo_ext(name, fn_map)).is_none())) {
                        true
                    } else {
                        {
                            let bi = xa_builtin_info(
                                if al_truthy(&(alias)) {
                                    (&name[7..name.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                                } else {
                                    name
                                }
                            );
                            (pairp(bi) && (!((nth(2, bi)).is_none())))
                        }
                    }
                )
            } else {
                None
            }
        } else {
            true
        }
    }
}

/// Resolve an explicit struct layout to the ABI type of its fields.
pub fn xa_air_v_struct_field_type(op: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-kind")) {
        let k = xa_air_v_op_arg1(op);
        if (k == "raw-i64-struct") {
            "i64"
        } else if (k == "raw-f64-struct") {
            "f64"
        } else if ((k == "struct") || (k == "vec")) {
            "val"
        } else {
            None
        }
    } else {
        None
    }
}

/// Match construction and field access to the tagged or raw struct layout.
pub fn xa_air_v_struct_typing_p(op: Val, args: Val, dsts: Val, valtbl: Val, data_map: Val) -> Val {
    let new_p = (op == "h.struct.new");
    let kind_p = if al_truthy(&(new_p)) {
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))
    } else {
        (xa_list_len(args) == 3)
    };
    let field = (if al_truthy(&(kind_p)) { xa_air_v_struct_field_type(head(args)) } else { "val" });
    let rem = (if al_truthy(&(kind_p)) { tail(args) } else { args });
    if (!field.is_none()) {
        if pairp(dsts) {
            if tail(dsts).is_none() {
                if al_truthy(&(xa_air_v_uniform_dsts_p(dsts, (if al_truthy(&(new_p)) { "val" } else { field })))) {
                    if al_truthy(&(new_p)) {
                        xa_air_v_operands_typed_p(rem, field, valtbl, data_map)
                    } else {
                        if pairp(rem) {
                            if pairp(tail(rem)) {
                                if tail(tail(rem)).is_none() {
                                    if al_truthy(&(xa_air_v_op_is_val_p(head(rem), valtbl, data_map))) {
                                        {
                                            let idx = xa_air_v_op_type(nth(1, rem), valtbl);
                                            al_or(xa_air_v_type_is_p(idx, "val"), || xa_air_v_type_is_p(idx, "i64"))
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
        }
    } else {
        None
    }
}

/// Match boxed closure ABI, structured control results, and machine intrinsic types.
/// Generic instruction validation also checks opcode arity and operand shape.
pub fn xa_air_v_extra_typing_p(op: Val, args: Val, dsts: Val, valtbl: Val, data_map: Val, fn_map: Val) -> Val {
    if ((op == "call.clo") || (op == "h.mv.call")) {
        if pairp(args) {
            if al_truthy(&(xa_air_v_uniform_dsts_p(dsts, "val"))) {
                xa_air_v_operands_typed_p(args, "val", valtbl, data_map)
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == "h.clo.new") {
        if pairp(args) {
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                if pairp(dsts) {
                    if tail(dsts).is_none() {
                        if al_truthy(&(xa_air_v_uniform_dsts_p(dsts, "val"))) {
                            if al_truthy(&(xa_air_v_operands_typed_p(tail(args), "val", valtbl, data_map))) {
                                xa_air_v_boxed_clo_target_p(args, fn_map)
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
    } else if ((op == "h.struct.new") || (op == "h.struct.get")) {
        xa_air_v_struct_typing_p(op, args, dsts, valtbl, data_map)
    } else if (op == "h.case") {
        if pairp(args) {
            if al_truthy(&(xa_air_v_op_is_val_p(head(args), valtbl, data_map))) {
                xa_air_v_uniform_dsts_p(dsts, "val")
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == "h.catch.enter") {
        (
            dsts.is_none() &&
            (pairp(args) && (tail(args).is_none() && al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))))
        )
    } else if (op == "h.catch.exit") {
        (if dsts.is_none() { xa_air_v_operands_typed_p(args, "val", valtbl, data_map) } else { None })
    } else if (op == "h.fuel") {
        if dsts.is_none() {
            if args.is_none() {
                true
            } else {
                xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), "i64")
            }
        } else {
            None
        }
    } else if ((op == "h.arena.enter") || (op == "l.spin-hint")) {
        (dsts.is_none() && args.is_none())
    } else if (op == "l.cycles") {
        if args.is_none() {
            if pairp(dsts) {
                (if tail(dsts).is_none() { xa_air_v_uniform_dsts_p(dsts, "i64") } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == "l.cpu.has") {
        if pairp(args) {
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                if pairp(dsts) {
                    if tail(dsts).is_none() {
                        {
                            let ty = xa_air_v_dst_type(head(dsts));
                            al_or(xa_air_v_type_is_p(ty, "b1"), || xa_air_v_raw_int_type_p(ty))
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

/// Identify the boxed control and machine operations checked by the extra typing rules.
pub fn xa_air_v_extra_typing_op_p(op: Val) -> Val {
    (
        (op == "call.clo") ||
        (
            (op == "h.mv.call") ||
            (
                (op == "h.clo.new") ||
                (
                    (op == "h.struct.new") ||
                    (
                        (op == "h.struct.get") ||
                        (
                            (op == "h.case") ||
                            (
                                (op == "h.catch.enter") ||
                                (
                                    (op == "h.catch.exit") ||
                                    (
                                        (op == "h.fuel") ||
                                        (
                                            (op == "h.arena.enter") ||
                                            ((op == "l.spin-hint") || ((op == "l.cycles") || (op == "l.cpu.has")))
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

/// Dispatch operand, result and call-signature checks, rejecting operations without a typing rule.
pub fn xa_air_v_check_inst_typing(inst: Val, valtbl: Val, blocks: Val, data_map: Val, fn_map: Val, priv_p: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    let opstr = xa_air_inst_op(inst).to_string();
    if (opstr == "l.fence") {
        if xa_air_inst_dsts(inst).is_none() {
            errs
        } else {
            xa_air_v_push_err(errs, fn_name, blk_name, xa_air_inst_src(inst), "l.fence cannot have dsts")
        }
    } else if al_truthy(&(xa_air_v_typing_mem_op_p(opstr))) {
        xa_air_v_check_inst_typing_mem(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_conv_op_p(opstr))) {
        xa_air_v_check_inst_typing_conv(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_cmp_op_p(opstr))) {
        xa_air_v_check_inst_typing_cmp(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_h_op_p(opstr))) {
        xa_air_v_check_inst_typing_h(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_vec_a_op_p(opstr))) {
        xa_air_v_check_inst_typing_vec_a(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_vec_b_op_p(opstr))) {
        xa_air_v_check_inst_typing_vec_b(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_misc_op_p(opstr))) {
        xa_air_v_check_inst_typing_misc(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else if al_truthy(&(xa_air_v_typing_w13_op_p(opstr))) {
        xa_air_v_check_inst_typing_w13(inst, valtbl, fn_name, blk_name, errs)
    } else if ((opstr == "l.tc.load") || (opstr == "l.tc.store")) {
        xa_air_v_check_tc_op(opstr, xa_air_inst_args(inst), xa_air_inst_dsts(inst), valtbl, priv_p, fn_name, blk_name, xa_air_inst_src(inst), errs)
    } else if al_truthy(&(xa_air_v_extra_typing_op_p(opstr))) {
        if al_truthy(&(xa_air_v_extra_typing_p(opstr, xa_air_inst_args(inst), xa_air_inst_dsts(inst), valtbl, data_map, fn_map))) {
            if al_truthy(&(xa_air_v_any_call_op_p(opstr))) {
                xa_air_v_check_inst_typing_sys(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
            } else {
                errs
            }
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                xa_air_inst_src(inst),
                concat("Invalid operands or destinations for ", opstr)
            )
        }
    } else if al_truthy(&(xa_air_v_typing_sys_op_p(opstr))) {
        xa_air_v_check_inst_typing_sys(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    } else {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            xa_air_inst_src(inst),
            concat("No typing rule for AIR opcode ", opstr)
        )
    }
}

/// Validate that every argument of call.ext/call.ext.raw is a raw machine scalar (never val), and variadic tail args are promoted (i64/ptr/f64).
pub fn xa_air_v_check_ext_args(cargs: Val, idx: Val, nfixed: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if cargs.is_none() {
        errs
    } else {
        let a = head(cargs);
        let aty = xa_air_v_op_type(a, valtbl);
        let raw_ok = if (!aty.is_none()) {
            al_or(
                xa_air_v_type_is_p(aty, "i64"),
                || al_or(
                    xa_air_v_type_is_p(aty, "ptr"),
                    || al_or(xa_air_v_type_is_p(aty, "f64"), || xa_air_v_type_is_p(aty, "f32"))
                )
            )
        } else {
            None
        };
        let e1 = if al_truthy(&(raw_ok)) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat(opstr, " arg must be raw i64/ptr/f64/f32 (never val)")
            )
        };
        let e2 = if ((nfixed > 0) &&
                (idx >= nfixed) &&
                (!aty.is_none()) &&
                al_truthy(&(xa_air_v_type_is_p(aty, "f32")))) {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                concat(opstr, " variadic arg must be promoted (i64/ptr/f64, not f32)")
            )
        } else {
            e1
        };
        xa_air_v_check_ext_args(tail(cargs), al_wrap((idx + 1)), nfixed, valtbl, fn_name, blk_name, src, opstr, e2)
    }
}

/// Validate call.ext / call.ext.raw metadata (sym name, non-negative i nfixed), raw args, and optional single raw return.
pub fn xa_air_v_check_ext_call(args: Val, dsts: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    let a0 = (if pairp(args) { head(args) } else { None });
    let a1 = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
    let e0 = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))) {
        errs
    } else {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " arg0 must be (sym C_NAME)"))
    };
    let nf_ok = (
        (!a1.is_none()) &&
        (
            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
            (numberp(xa_air_v_op_arg1(a1)) && (xa_air_v_op_arg1(a1) >= 0))
        )
    );
    let nfixed = (if al_truthy(&(nf_ok)) { xa_air_v_op_arg1(a1) } else { 0 });
    let e1 = if al_truthy(&(nf_ok)) {
        e0
    } else {
        xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            concat(opstr, " arg1 must be non-negative (i nfixed)")
        )
    };
    let e2 = (if (pairp(dsts) && pairp(tail(dsts))) { xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " supports at most 1 return value")) } else { (if pairp(dsts) { {
        let rty = xa_air_v_dst_type(head(dsts));
        if (al_truthy(&(xa_air_v_type_is_p(rty, "i64"))) ||
            al_truthy(&(xa_air_v_type_is_p(rty, "ptr"))) ||
            al_truthy(&(xa_air_v_type_is_p(rty, "f64"))) ||
            al_truthy(&(xa_air_v_type_is_p(rty, "f32")))) {
            e1
        } else {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                concat(opstr, " return must be raw i64/ptr/f64/f32 (never val)")
            )
        }
    } } else { e1 }) });
    let cargs = (if (pairp(args) && pairp(tail(args))) { tail(tail(args)) } else { None });
    xa_air_v_check_ext_args(cargs, 0, nfixed, valtbl, fn_name, blk_name, src, opstr, e2)
}

/// Verifies instruction operand/result types across arithmetic, memory, control, and call operations.
pub fn xa_air_v_check_inst_types_call_ext_hook(opstr: Val, args: Val, dsts: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if ((opstr == "call.ext") || (opstr == "call.ext.raw")) {
        xa_air_v_check_ext_call(args, dsts, valtbl, fn_name, blk_name, src, opstr, errs)
    } else {
        errs
    }
}

/// Computes a feature bitmask (ptr, young, unique) over a parameter list to gate optional verifier passes.
pub fn xa_air_v_params_feat_mask(params: Val, valtbl: Val, mask: Val) -> Val {
    if params.is_none() {
        mask
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p);
        let facts = xa_air_v_param_facts(p);
        let vty = xa_air_v_val_type(nm, valtbl);
        let vfacts = xa_air_v_val_facts(nm, valtbl);
        let b2 = if (al_truthy(&(xa_air_v_type_is_p(ty, "ptr"))) || al_truthy(&(xa_air_v_type_is_p(vty, "ptr")))) {
            2
        } else {
            0
        };
        let b4 = if (al_truthy(&(xa_air_v_has_fact_p(facts, "young"))) ||
                al_truthy(&(xa_air_v_has_fact_p(vfacts, "young")))) {
            4
        } else {
            0
        };
        let b16 = if (al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) ||
                al_truthy(&(xa_air_v_has_fact_p(vfacts, "unique")))) {
            16
        } else {
            0
        };
        xa_air_v_params_feat_mask(tail(params), valtbl, (mask | ((b2 | b4) | b16)))
    }
}

/// Validates block parameters for SSA uniqueness, valid types/facts, valtbl consistency, and entry unique bans.
pub fn xa_air_v_reg_check_blk_params(params: Val, b: Val, valtbl: Val, seen_defs: Val, fmask: Val, fn_name: Val, blk_name: Val, errs: Val) -> Val {
    if params.is_none() {
        vec![seen_defs, errs, fmask]
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let ty = xa_air_v_param_type(p);
        let facts = xa_air_v_param_facts(p);
        let e0 = if (!(al_truthy(&(xa_sb_has_p(nm, seen_defs))))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                None,
                concat("Duplicate SSA definition of ", nm.to_string())
            )
        };
        let ns = if (!(al_truthy(&(xa_sb_has_p(nm, seen_defs))))) {
            xa_sb_put(nm, vec![ty, b, -1], seen_defs)
        } else {
            seen_defs
        };
        let e1 = if al_truthy(&(xa_air_type_valid_p(ty))) {
            e0
        } else {
            xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                None,
                xa_cat4("Invalid block param type on ", nm.to_string(), ": ", format_sexp(ty))
            )
        };
        let e2 = xa_air_v_check_facts_list(facts, fn_name, blk_name, None, concat("block param ", nm.to_string()), e1);
        let ve = xa_air_v_val_entry(nm, valtbl);
        let e2u = if ((b == 0) &&
                (al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) ||
                    ((!ve.is_none()) && al_truthy(&(xa_air_v_has_fact_p(nth(2, ve), "unique")))))) {
            xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                None,
                concat("Entry block param ", concat(nm.to_string(), " cannot carry imported unique fact"))
            )
        } else {
            e2
        };
        let e3 = (if ve.is_none() { xa_air_v_push_err(
            e2u,
            fn_name,
            blk_name,
            None,
            concat("Block param missing from valtbl: ", nm.to_string())
        ) } else { (if (((!al_truthy(&(xa_air_type_valid_p(ty)))) ||
                (!(al_truthy(&(xa_air_type_valid_p(nth(1, ve)))))) ||
                al_truthy(&(xa_air_type_eq_p(ty, nth(1, ve))))) &&
            (nth(3, ve) == b) &&
            ((nth(4, ve) < 0) || ((nth(5, ve)).to_string() == "param"))) { e2u } else { xa_air_v_push_err(
            e2u,
            fn_name,
            blk_name,
            None,
            concat("valtbl metadata mismatch for block param ", nm.to_string())
        ) }) });
        let b2 = if (al_truthy(&(xa_air_v_type_is_p(ty, "ptr"))) ||
                ((!ve.is_none()) && al_truthy(&(xa_air_v_type_is_p(nth(1, ve), "ptr"))))) {
            2
        } else {
            0
        };
        let b4 = if (al_truthy(&(xa_air_v_has_fact_p(facts, "young"))) ||
                ((!ve.is_none()) && al_truthy(&(xa_air_v_has_fact_p(nth(2, ve), "young"))))) {
            4
        } else {
            0
        };
        let b16 = if (al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) ||
                ((!ve.is_none()) && al_truthy(&(xa_air_v_has_fact_p(nth(2, ve), "unique"))))) {
            16
        } else {
            0
        };
        let nmask = (fmask | ((b2 | b4) | b16));
        xa_air_v_reg_check_blk_params(tail(params), b, valtbl, ns, nmask, fn_name, blk_name, e3)
    }
}

/// Validates instruction destinations for SSA uniqueness, valid types, valtbl consistency, and feature flags.
pub fn xa_air_v_reg_check_dsts(dsts: Val, b: Val, i: Val, valtbl: Val, seen_defs: Val, fmask: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if dsts.is_none() {
        vec![seen_defs, errs, fmask]
    } else {
        let d = head(dsts);
        let nm = xa_air_v_dst_name(d);
        let ty = xa_air_v_dst_type(d);
        let e0 = if (!(al_truthy(&(xa_sb_has_p(nm, seen_defs))))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Duplicate SSA definition of ", nm.to_string())
            )
        };
        let ns = if (!(al_truthy(&(xa_sb_has_p(nm, seen_defs))))) {
            xa_sb_put(nm, vec![ty, b, i], seen_defs)
        } else {
            seen_defs
        };
        let e1 = if al_truthy(&(xa_air_type_valid_p(ty))) {
            e0
        } else {
            xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                xa_cat4("Invalid dst type on ", nm.to_string(), ": ", format_sexp(ty))
            )
        };
        let ve = xa_air_v_val_entry(nm, valtbl);
        let e2 = (if ve.is_none() { xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            concat("Dst variable missing from valtbl: ", nm.to_string())
        ) } else { (if (((!al_truthy(&(xa_air_type_valid_p(ty)))) ||
                (!(al_truthy(&(xa_air_type_valid_p(nth(1, ve)))))) ||
                al_truthy(&(xa_air_type_eq_p(ty, nth(1, ve))))) &&
            (nth(3, ve) == b) &&
            (nth(4, ve) == i)) { e1 } else { xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            concat("valtbl metadata mismatch for dst ", nm.to_string())
        ) }) });
        let b2 = if (al_truthy(&(xa_air_v_type_is_p(ty, "ptr"))) ||
                ((!ve.is_none()) && al_truthy(&(xa_air_v_type_is_p(nth(1, ve), "ptr"))))) {
            2
        } else {
            0
        };
        let b4 = if ((!ve.is_none()) && al_truthy(&(xa_air_v_has_fact_p(nth(2, ve), "young")))) {
            4
        } else {
            0
        };
        let b16 = if ((!ve.is_none()) && al_truthy(&(xa_air_v_has_fact_p(nth(2, ve), "unique")))) {
            16
        } else {
            0
        };
        let nmask = (fmask | ((b2 | b4) | b16));
        xa_air_v_reg_check_dsts(tail(dsts), b, i, valtbl, ns, nmask, fn_name, blk_name, src, e2)
    }
}

/// Rejects unique facts attached to destinations of h.const, h.refine, or imm-data operations.
pub fn xa_air_v_check_unique_const_dsts(dsts: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if dsts.is_none() {
        errs
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        let facts = xa_air_v_val_facts(nm, valtbl);
        if al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) {
            xa_air_v_check_unique_const_dsts(tail(dsts), valtbl, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                concat("Illegal unique fact on constant/refined value ", nm.to_string())
            ))
        } else {
            xa_air_v_check_unique_const_dsts(tail(dsts), valtbl, fn_name, blk_name, src, errs)
        }
    }
}

/// Rejects unique facts attached to destinations of non-allocating instructions.
pub fn xa_air_v_check_unique_nonalloc_dsts(dsts: Val, opstr: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if dsts.is_none() {
        errs
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        let facts = xa_air_v_val_facts(nm, valtbl);
        if al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))) {
            xa_air_v_check_unique_nonalloc_dsts(tail(dsts), opstr, valtbl, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Illegal unique fact on non-allocating op ", opstr, " value ", nm.to_string())
            ))
        } else {
            xa_air_v_check_unique_nonalloc_dsts(tail(dsts), opstr, valtbl, fn_name, blk_name, src, errs)
        }
    }
}

/// Walks a block's instructions checking op validity, arity, prefix pinning, unique, TC, offsets, atomics, and typing.
pub fn xa_air_v_check_insts_struct(insts: Val, i: Val, n: Val, b: Val, seen_non_refine: Val, blocks: Val, blkidx: Val, valtbl: Val, data_map: Val, fn_map: Val, seen_defs: Val, fmask: Val, fn_name: Val, blk_name: Val, priv_p: Val, errs: Val) -> Val {
    if (i >= n) {
        vec![seen_defs, errs, fmask]
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(inst);
        let opstr = op.to_string();
        let args = xa_air_inst_args(inst);
        let dsts = xa_air_inst_dsts(inst);
        let facts = xa_air_inst_facts(inst);
        let attrs = xa_air_inst_attrs(inst);
        let src = xa_air_inst_src(inst);
        let info = xa_air_op_info(op);
        let nargs = xa_list_len(args);
        let e1 = if info.is_none() {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Unknown instruction op ", opstr))
        } else {
            {
                let catstr = (nth(1, info)).to_string();
                let min_a = nth(2, info);
                let max_a = nth(3, info);
                let ea = if (catstr == "op") {
                    errs
                } else {
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat4("Expected op category \"op\" for ", opstr, ", got ", catstr)
                    )
                };
                let eb = if ((nargs >= min_a) && (max_a.is_none() || (max_a < 0) || (nargs <= max_a))) {
                    ea
                } else {
                    xa_air_v_push_err(
                        ea,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Arg count mismatch for ",
                            opstr,
                            ": got ",
                            nargs.to_string(),
                            xa_cat5(", expected [", min_a.to_string(), "..", max_a.to_string(), "]")
                        )
                    )
                };
                eb
            }
        };
        let flags = xa_air_v_op_flags(info);
        let is_refine = ((opstr == "h.refine") || (!((flags & 4) == 0)));
        let e2 = if (al_truthy(&(is_refine)) && al_truthy(&(seen_non_refine))) {
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                concat("Pinned op ", opstr, " must appear only in the leading prefix of block")
            )
        } else {
            e1
        };
        let next_non_refine = (if al_truthy(&(is_refine)) { seen_non_refine } else { true });
        let dres = xa_air_v_reg_check_dsts(dsts, b, i, valtbl, seen_defs, fmask, fn_name, blk_name, src, e2);
        let ns = nth(0, dres);
        let e3 = nth(1, dres);
        let fmask1 = nth(2, dres);
        let is_catch_ent = ((!((flags & 128) == 0)) || (opstr == "h.catch.enter"));
        let b32 = (if al_truthy(&(is_catch_ent)) { 32 } else { 0 });
        let b64 = (if ((!((flags & 256) == 0)) || (opstr == "h.catch.exit")) { 64 } else { 0 });
        let b1 = if ((!((flags & 96) == 0)) || (opstr == "h.arena.enter") || (opstr == "h.arena.exit")) {
            1
        } else {
            0
        };
        let is_ptr_op = (
            (opstr == "l.alloc") ||
            ((opstr == "l.alloc.fill") || ((opstr == "l.addr") || (opstr == "l.tag")))
        );
        let b2 = (if al_truthy(&(is_ptr_op)) { 2 } else { 0 });
        let b4 = if (al_truthy(&(is_ptr_op)) ||
                al_truthy(&(xa_air_v_wb_op_p(opstr))) ||
                al_truthy(&(xa_air_v_has_fact_p(facts, "young"))) ||
                ((opstr == "h.refine") && al_truthy(&(xa_air_v_args_have_young_fact_p(args))))) {
            4
        } else {
            0
        };
        let b8 = (if al_truthy(&(xa_air_v_consuming_op_p(opstr, flags, attrs))) { 8 } else { 0 });
        let unique_fact_p = xa_air_v_has_fact_p(facts, "unique");
        let b16 = (if al_truthy(&(unique_fact_p)) { 16 } else { 0 });
        let nmask = (fmask1 | ((b1 | b2) | ((b4 | b8) | (b16 | (b32 | b64)))));
        let e4a = if facts.is_none() {
            e3
        } else {
            xa_air_v_check_facts_list(facts, fn_name, blk_name, src, concat("inst ", opstr), e3)
        };
        let e4 = if (xa_air_v_get_attr(attrs, "ret-guard")).is_none() {
            e4a
        } else {
            xa_air_v_push_err(
                e4a,
                fn_name,
                blk_name,
                src,
                concat("ret-guard attribute is only valid on tailcall terminators, not ", opstr)
            )
        };
        let e5 = xa_air_v_check_op_list(args, blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, is_catch_ent, e4);
        let e6 = (if ((opstr == "h.const") ||
            (opstr == "h.refine") ||
            (al_truthy(&(xa_air_v_has_imm_data_arg_p(args))) &&
                ((opstr == "l.addr") || (opstr == "l.tag") || (opstr == "l.copy")))) { {
            let ea = xa_air_v_check_unique_const_dsts(dsts, valtbl, fn_name, blk_name, src, e5);
            if al_truthy(&(unique_fact_p)) {
                xa_air_v_push_err(ea, fn_name, blk_name, src, concat("Illegal unique fact on ", opstr))
            } else {
                ea
            }
        } } else { (if (!(al_truthy(&(xa_air_v_unique_alloc_inst_p(opstr, args, attrs))))) { {
            let ea = xa_air_v_check_unique_nonalloc_dsts(dsts, opstr, valtbl, fn_name, blk_name, src, e5);
            if al_truthy(&(unique_fact_p)) {
                xa_air_v_push_err(
                    ea,
                    fn_name,
                    blk_name,
                    src,
                    concat("Illegal unique fact on non-allocating op ", opstr)
                )
            } else {
                ea
            }
        } } else { e5 }) });
        let __th_1 = if al_truthy(&(is_catch_ent)) {
            if ((nargs == 1) && al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))) {
                e6
            } else {
                xa_air_v_push_err(
                    e6,
                    fn_name,
                    blk_name,
                    src,
                    "h.catch.enter requires exactly 1 (blk HANDLER) argument"
                )
            }
        } else {
            e6
        };
        let __th_2 = xa_air_v_check_ptr_mem(opstr, args, dsts, valtbl, priv_p, fn_name, blk_name, src, __th_1);
        let __th_3 = xa_air_v_check_const_offset(opstr, args, valtbl, blocks, fn_name, blk_name, src, __th_2);
        let __th_4 = xa_air_v_check_atomic(opstr, flags, args, attrs, valtbl, blocks, fn_name, blk_name, src, __th_3);
        let __th_5 = xa_air_v_check_inst_typing(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, __th_4);
        xa_air_v_check_insts_struct(insts, al_wrap((i + 1)), n, b, next_non_refine, blocks, blkidx, valtbl, data_map, fn_map, ns, nmask, fn_name, blk_name, priv_p, __th_5)
    }
}

/// Returns true when every element of a return/parameter type list is tagged `val`.
pub fn xa_air_v_all_val_types_p(ts: Val) -> Val {
    if ts.is_none() {
        true
    } else if al_truthy(&(xa_air_v_type_is_p(head(ts), "val"))) {
        xa_air_v_all_val_types_p(tail(ts))
    } else {
        None
    }
}

/// Validates a tailcall `(attr ret-guard <kind>)` descriptor against the supported runtime guard codes.
pub fn xa_air_v_ret_guard_kind_valid_p(k: Val) -> Val {
    (
        stringp(k) &&
        (
            (k == "any") ||
            (
                (k == "fix") ||
                (
                    (k == "f64") ||
                    (
                        (k == "string") ||
                        (
                            (k == "symbol") ||
                            (
                                (k == "pair") ||
                                (
                                    (k == "list") ||
                                    (
                                        (k == "vec") ||
                                        (
                                            (k == "map") ||
                                            (
                                                (k == "closure") ||
                                                (
                                                    (k == "slice") ||
                                                    (
                                                        (k == "pid") ||
                                                        (
                                                            (k == "i64-vec") ||
                                                            (
                                                                (k == "f64-vec") ||
                                                                (
                                                                    (k == "f32-vec") ||
                                                                    (
                                                                        (k == "i32-vec") ||
                                                                        (
                                                                            (k == "u8-vec") ||
                                                                            (
                                                                                (k == "number") ||
                                                                                (
                                                                                    (k == "bigint") ||
                                                                                    (
                                                                                        (k == "future") ||
                                                                                        (
                                                                                            (k == "raw-f64-struct") ||
                                                                                            ((k == "raw-i64-struct") || ((k == "ext-bytes") || (k == "mut-bytes")))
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

/// Verifies that a `tailcall.rt` target with `(attr ret-guard ...)` returns tagged `val` results.
pub fn xa_air_v_rt_returns_val_p(cname: Val, fn_map: Val) -> Val {
    let callee = (if cname.is_none() { None } else { xa_sb_get_val(cname, fn_map) });
    if (!callee.is_none()) {
        xa_air_v_all_val_types_p(xa_air_fn_rets(callee))
    } else if (!stringp(cname)) {
        None
    } else if ((cname == "rt_call_clo") || (cname == "rt_call_clo_vec")) {
        true
    } else if ((cname.len() >= 5) &&
        ((&cname[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_b_")) {
        true
    } else {
        None
    }
}

/// Checks a tail call's `(attr ret-guard K)`: `rt_tail_guard` checks and returns one tagged value, so K must be a known
/// guard kind and the caller must return exactly one `val` (not var-results).
pub fn xa_air_v_check_tailcall_rg(rk: Val, opstr: Val, fn_map: Val, fn_rets: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let cur_fn = xa_sb_get_val(fn_name, fn_map);
    let vr_p = if cur_fn.is_none() {
        None
    } else {
        xa_air_v_has_attr_p(xa_air_fn_attrs(cur_fn), "var-results")
    };
    if (!al_truthy(&(xa_air_v_ret_guard_kind_valid_p(rk)))) {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Invalid ret-guard kind on ", opstr))
    } else if (al_truthy(&(vr_p)) ||
        (!(pairp(fn_rets) &&
            tail(fn_rets).is_none() &&
            al_truthy(&(xa_air_v_type_is_p(head(fn_rets), "val")))))) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat(opstr, " ret-guard requires single val return signature")
        )
    } else {
        errs
    }
}

/// Checks that the results `cre-ts` of an unguarded tail callee `cname` (a module function) are results the caller can
/// hand back unchanged: identical types, or no more `val`s than an all-`val` caller returns.
pub fn xa_air_v_check_tailcall_rets(cname: Val, cre_ts: Val, fn_rets: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if (al_truthy(&(xa_air_v_all_val_types_p(cre_ts))) &&
        al_truthy(&(xa_air_v_all_val_types_p(fn_rets))) &&
        (xa_list_len(cre_ts) <= xa_list_len(fn_rets))) {
        errs
    } else {
        xa_air_v_check_type_lists_match(cre_ts, fn_rets, 0, cname, fn_name, blk_name, src, opstr, errs)
    }
}

/// Checks a direct `tailcall`/`tailcall.u` to module function `callee`: its parameter types, and results the caller can
/// hand back unchanged (xa-air-v-check-tailcall-rets; all `val` behind a `ret-guard`).
pub fn xa_air_v_check_tailcall_direct(cname: Val, callee: Val, args: Val, rg_a: Val, valtbl: Val, fn_rets: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    let eb = xa_air_v_check_call_sig_args(tail(args), xa_air_fn_params(callee), 0, cname, valtbl, fn_name, blk_name, src, opstr, errs);
    let cre_ts = xa_air_fn_rets(callee);
    if (!rg_a.is_none()) {
        if al_truthy(&(xa_air_v_all_val_types_p(cre_ts))) {
            eb
        } else {
            xa_air_v_push_err(
                eb,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " to ", cname, " ret-guard callee must return val results")
            )
        }
    } else {
        xa_air_v_check_tailcall_rets(cname, cre_ts, fn_rets, fn_name, blk_name, src, opstr, eb)
    }
}

/// True when the `tailcall.rt` target `cname` outside the module is a runtime routine returning tagged values: a closure
/// dispatcher or an `rt_b_*` builtin other than `rt_b_error`, which never returns.
pub fn xa_air_v_rt_tagged_val_name_p(cname: Val) -> Val {
    (
        stringp(cname) &&
        (
            (!(cname == "rt_b_error")) &&
            (
                (cname == "rt_call_clo") ||
                (
                    (cname == "rt_call_clo_vec") ||
                    (
                        (cname.len() >= 5) &&
                        ((&cname[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_b_")
                    )
                )
            )
        )
    )
}

/// Error text for a closure or tagged-`val` runtime tail call from a caller whose results are not one or more `val`s.
pub fn xa_air_v_tailcall_val_ret_msg(head_2: Val, fn_rets: Val) -> Val {
    concat(head_2, if fn_rets.is_none() {
        " requires an all-val caller return signature (the caller returns no values)"
    } else {
        " requires an all-val caller return signature"
    })
}

/// Verifies a tail-call terminator: its TC extra arguments, its `ret-guard`, a direct or module-defined `tailcall.rt`
/// callee's signature, and the caller's results for a closure or tagged-`val` runtime target: the caller hands them back
/// unchanged, so its results must be one or more `val`s (not an unboxed `f64`, not none).
pub fn xa_air_v_check_tailcall_term(term: Val, opstr: Val, args: Val, valtbl: Val, fn_map: Val, fn_rets: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let xargs = (if (opstr == "tailcall.rt") { if ((xa_air_v_callee_name(args) == "rt_b_funcall") && pairp(args) && pairp(tail(args))) {
        tail(tail(args))
    } else {
        None
    } } else { (if pairp(args) { tail(args) } else { None }) });
    let exqw = (if xargs.is_none() { 0 } else { xa_air_v_extra_qwords_ops(xargs, valtbl, 0, 0, 0) });
    let ea0 = xa_air_v_check_extra_args(exqw, opstr, fn_name, blk_name, src, errs);
    let rg_a = xa_air_v_get_attr(xa_air_term_attrs(term), "ret-guard");
    let ea = if rg_a.is_none() {
        ea0
    } else {
        xa_air_v_check_tailcall_rg(tail(rg_a), opstr, fn_map, fn_rets, fn_name, blk_name, src, ea0)
    };
    let cname = xa_air_v_callee_name(args);
    let callee = (if cname.is_none() { None } else { xa_sb_get_val(cname, fn_map) });
    if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
        if callee.is_none() {
            ea
        } else {
            xa_air_v_check_tailcall_direct(cname, callee, args, rg_a, valtbl, fn_rets, fn_name, blk_name, src, opstr, ea)
        }
    } else if ((opstr == "tailcall.rt") && (!rg_a.is_none())) {
        if al_truthy(&(xa_air_v_rt_returns_val_p(cname, fn_map))) {
            ea
        } else {
            xa_air_v_push_err(
                ea,
                fn_name,
                blk_name,
                src,
                concat("tailcall.rt ret-guard target must return tagged val: ", cname.to_string())
            )
        }
    } else if ((opstr == "tailcall.rt") && (!callee.is_none())) {
        xa_air_v_check_tailcall_rets(cname, xa_air_fn_rets(callee), fn_rets, fn_name, blk_name, src, opstr, ea)
    } else if ((!rg_a.is_none()) || (pairp(fn_rets) && al_truthy(&(xa_air_v_all_val_types_p(fn_rets))))) {
        ea
    } else if (opstr == "tailcall.clo") {
        xa_air_v_push_err(
            ea,
            fn_name,
            blk_name,
            src,
            xa_air_v_tailcall_val_ret_msg("tailcall.clo", fn_rets)
        )
    } else if ((opstr == "tailcall.rt") && al_truthy(&(xa_air_v_rt_tagged_val_name_p(cname)))) {
        xa_air_v_push_err(
            ea,
            fn_name,
            blk_name,
            src,
            xa_air_v_tailcall_val_ret_msg(concat("tailcall.rt to ", cname), fn_rets)
        )
    } else {
        ea
    }
}

/// Verifies a block's terminator opcode, arity, operands, ret/catch-ret ABI limits, br/switch/trap, and tailcall sigs.
pub fn xa_air_v_check_term_struct(term: Val, blocks: Val, blkidx: Val, valtbl: Val, data_map: Val, fn_map: Val, fn_rets: Val, fn_name: Val, blk_name: Val, allow_leaf_bail_p: Val, errs: Val) -> Val {
    if term.is_none() {
        xa_air_v_push_err(errs, fn_name, blk_name, None, "Block is missing a terminator")
    } else {
        let op = xa_air_term_op(term);
        let opstr = op.to_string();
        let args = xa_air_term_args(term);
        let src = xa_air_term_src(term);
        let info = xa_air_op_info(op);
        let nargs = xa_list_len(args);
        let e1 = if info.is_none() {
            xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Unknown terminator op ", opstr))
        } else {
            {
                let catstr = (nth(1, info)).to_string();
                let min_a = nth(2, info);
                let max_a = nth(3, info);
                let ea = if (catstr == "term") {
                    errs
                } else {
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat4("Expected term category \"term\" for ", opstr, ", got ", catstr)
                    )
                };
                let eb = if ((nargs >= min_a) && (max_a.is_none() || (max_a < 0) || (nargs <= max_a))) {
                    ea
                } else {
                    xa_air_v_push_err(
                        ea,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Terminator arg count mismatch for ",
                            opstr,
                            ": got ",
                            nargs.to_string(),
                            xa_cat5(", expected [", min_a.to_string(), "..", max_a.to_string(), "]")
                        )
                    )
                };
                eb
            }
        };
        let attrs = xa_air_term_attrs(term);
        let e1a = if (pairp(attrs) && (xa_air_v_ord_attr_count(attrs) > 0)) {
            xa_air_v_push_err(e1, fn_name, blk_name, src, "Ordering attributes are not valid on terminators")
        } else {
            e1
        };
        let e2a = xa_air_v_check_op_list(args, blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, e1a);
        let e2 = if ((!al_truthy(&(xa_air_v_tailcall_op_p(opstr)))) &&
                (!((xa_air_v_get_attr(xa_air_term_attrs(term), "ret-guard")).is_none()))) {
            xa_air_v_push_err(
                e2a,
                fn_name,
                blk_name,
                src,
                concat("ret-guard attribute is only valid on tailcall terminators, not ", opstr)
            )
        } else {
            e2a
        };
        let e3 = (if (opstr == "ret") { {
            let mvc = xa_air_v_count_mv_ops(args, valtbl, 0, 0);
            let ea = xa_air_v_check_mv_counts(head(mvc), tail(mvc), "ret", fn_name, blk_name, src, e2);
            xa_air_v_check_ret_types(
                args,
                fn_rets,
                xa_air_v_has_attr_p(xa_air_fn_attrs(xa_sb_get_val(fn_name, fn_map)), "var-results"),
                0,
                fn_name,
                blk_name,
                src,
                valtbl,
                ea
            )
        } } else { (if (opstr == "h.catch-ret") { {
            let mvc = xa_air_v_count_mv_ops(args, valtbl, 0, 0);
            let ea = xa_air_v_check_mv_counts(head(mvc), 0, "h.catch-ret", fn_name, blk_name, src, e2);
            if (tail(mvc) > 0) {
                xa_air_v_push_err(ea, fn_name, blk_name, src, "h.catch-ret does not support FP/SIMD operands")
            } else {
                ea
            }
        } } else { (if (opstr == "jump") { if ((nargs == 1) && al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))) {
            e2
        } else {
            xa_air_v_push_err(e2, fn_name, blk_name, src, "jump requires single blk-ref argument")
        } } else { (if (opstr == "br") { {
            let ea = if (nargs == 3) {
                {
                    let cty = xa_air_v_op_type(head(args), valtbl);
                    if ((!cty.is_none()) && al_truthy(&(xa_air_v_type_is_p(cty, "b1")))) {
                        e2
                    } else {
                        xa_air_v_push_err(
                            e2,
                            fn_name,
                            blk_name,
                            src,
                            concat("br condition must have type b1, got ", format_sexp(cty))
                        )
                    }
                }
            } else {
                e2
            };
            if ((nargs == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, args)), sym("blk-ref"))) {
                ea
            } else {
                xa_air_v_push_err(ea, fn_name, blk_name, src, "br requires two blk-ref targets")
            }
        } } else { (if (opstr == "switch") { if pairp(args) {
            {
                let sty = xa_air_v_op_type(head(args), valtbl);
                let ea = if ((!sty.is_none()) &&
                        (al_truthy(&(xa_air_v_type_is_p(sty, "val"))) || al_truthy(&(xa_air_v_raw_int_type_p(sty))))) {
                    e2
                } else {
                    xa_air_v_push_err(
                        e2,
                        fn_name,
                        blk_name,
                        src,
                        concat("switch scrutinee must be val or raw integer, got ", format_sexp(sty))
                    )
                };
                xa_air_v_check_switch_arms(tail(args), HashMap::new(), fn_name, blk_name, src, ea)
            }
        } else {
            e2
        } } else { (if (opstr == "trap") { xa_air_v_check_trap_term(args, fn_name, blk_name, src, allow_leaf_bail_p, e2) } else { (if al_truthy(&(xa_air_v_tailcall_op_p(opstr))) { xa_air_v_check_tailcall_term(term, opstr, args, valtbl, fn_map, fn_rets, fn_name, blk_name, src, e2) } else { e2 }) }) }) }) }) }) });
        e3
    }
}

/// Iterates over all basic blocks to verify blkidx consistency, block params, instructions, and terminators.
/// `allow-leaf-bail-p` is carried unchanged into every terminator check (xa-air-v-check-trap-term).
pub fn xa_air_v_check_blks_struct(blocks: Val, b: Val, nb: Val, blkidx: Val, valtbl: Val, data_map: Val, fn_map: Val, fn_rets: Val, seen_defs: Val, fmask: Val, fn_name: Val, priv_p: Val, allow_leaf_bail_p: Val, errs: Val) -> Val {
    if (b >= nb) {
        vec![seen_defs, errs, fmask]
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let bid0 = xa_sb_get_val(bname, blkidx);
        let e1 = if (bid0.is_none() || (!(bid0 == b))) {
            xa_air_v_push_err(errs, fn_name, bname, None, "Block index mismatch in blkidx")
        } else {
            errs
        };
        let pres = xa_air_v_reg_check_blk_params(xa_air_blk_params(blk), b, valtbl, seen_defs, fmask, fn_name, bname, e1);
        let ns1 = nth(0, pres);
        let e2 = nth(1, pres);
        let fm1 = nth(2, pres);
        let ires = xa_air_v_check_insts_struct(insts, 0, xa_air_v_ninsts(insts), b, None, blocks, blkidx, valtbl, data_map, fn_map, ns1, fm1, fn_name, bname, priv_p, e2);
        let ns2 = nth(0, ires);
        let fm2 = nth(2, ires);
        let __th_1 = ires;
        let __th_2 = nth(1, __th_1);
        let __th_3 = xa_air_v_check_term_struct(xa_air_blk_term(blk), blocks, blkidx, valtbl, data_map, fn_map, fn_rets, fn_name, bname, allow_leaf_bail_p, __th_2);
        xa_air_v_check_blks_struct(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, data_map, fn_map, fn_rets, ns2, fm2, fn_name, priv_p, allow_leaf_bail_p, __th_3)
    }
}

/// Converts a list of capability names or bitmasks into a combined mask, reporting unknown capabilities.
pub fn xa_air_v_caps_to_mask(caps: Val, acc: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    if caps.is_none() {
        cons(acc, errs)
    } else {
        let c = head(caps);
        if numberp(c) {
            xa_air_v_caps_to_mask(tail(caps), (acc | c), fn_name, blk_name, src, errs)
        } else {
            let b = xa_air_cap_bit(c.to_string());
            if (numberp(b) && (!(b == 0))) {
                xa_air_v_caps_to_mask(tail(caps), (acc | b), fn_name, blk_name, src, errs)
            } else {
                xa_air_v_caps_to_mask(tail(caps), acc, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, concat("Unknown capability ", c.to_string())))
            }
        }
    }
}

/// Verifies each required capability in a list against a function's allowed capability set.
pub fn xa_air_v_check_req_cap_list(reqs: Val, allowed: Val, fn_name: Val, blk_name: Val, src: Val, ctx: Val, errs: Val) -> Val {
    if reqs.is_none() {
        errs
    } else {
        let r = head(reqs);
        if numberp(r) {
            if ((r == 0) || al_truthy(&(xa_air_cap_allowed_p(r, allowed)))) {
                xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, errs)
            } else {
                xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", r.to_string())
                ))
            }
        } else if (xa_air_cap_bit(r.to_string()) == 0) {
            xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Unknown capability ", r.to_string(), " in ", ctx)
            ))
        } else if al_truthy(&(xa_air_cap_allowed_p(r.to_string(), allowed))) {
            xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, errs)
        } else {
            xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Capability violation in ", ctx, ": requires ", r.to_string())
            ))
        }
    }
}

/// Checks whether a single capability, list, or bitmask is permitted by a function's declared capabilities.
pub fn xa_air_v_check_cap_allowed(req: Val, allowed: Val, fn_name: Val, blk_name: Val, src: Val, ctx: Val, errs: Val) -> Val {
    if (req.is_none() || (req == 0)) {
        errs
    } else if numberp(allowed) {
        if numberp(req) {
            if ((req == 0) || al_truthy(&(xa_air_cap_allowed_p(req, allowed)))) {
                errs
            } else {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", format_sexp(req))
                )
            }
        } else if pairp(req) {
            let mr = xa_air_v_caps_to_mask(req, 0, fn_name, blk_name, src, errs);
            let rmask = head(mr);
            let e1 = tail(mr);
            if ((rmask == 0) || al_truthy(&(xa_air_cap_allowed_p(rmask, allowed)))) {
                e1
            } else {
                xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", format_sexp(req))
                )
            }
        } else {
            let rmask = xa_air_cap_bit(req.to_string());
            if (rmask.is_none() || (rmask == 0)) {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Unknown capability ", req.to_string(), " in ", ctx)
                )
            } else if al_truthy(&(xa_air_cap_allowed_p(rmask, allowed))) {
                errs
            } else {
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", req.to_string())
                )
            }
        }
    } else if pairp(req) {
        xa_air_v_check_req_cap_list(req, allowed, fn_name, blk_name, src, ctx, errs)
    } else {
        if (xa_air_cap_bit(req.to_string()) == 0) {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Unknown capability ", req.to_string(), " in ", ctx)
            )
        } else if al_truthy(&(xa_air_cap_allowed_p(req.to_string(), allowed))) {
            errs
        } else {
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Capability violation in ", ctx, ": requires ", req.to_string())
            )
        }
    }
}

/// Validates (cap ...) and (caps ...) instruction/terminator attributes against the function's capabilities.
pub fn xa_air_v_check_attr_caps(attrs: Val, allowed: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val, has_cap: Val) -> Val {
    if attrs.is_none() {
        cons(has_cap, errs)
    } else {
        let a = head(attrs);
        if (pairp(a) && (head(a).to_string() == "cap") && pairp(tail(a))) {
            let e1 = xa_air_v_check_cap_allowed(nth(1, a), allowed, fn_name, blk_name, src, opstr, errs);
            xa_air_v_check_attr_caps(tail(attrs), allowed, fn_name, blk_name, src, opstr, e1, true)
        } else if (pairp(a) && (head(a).to_string() == "caps")) {
            let e1 = xa_air_v_check_cap_allowed(tail(a), allowed, fn_name, blk_name, src, opstr, errs);
            xa_air_v_check_attr_caps(tail(attrs), allowed, fn_name, blk_name, src, opstr, e1, (if al_truthy(&(has_cap)) { has_cap } else { (!tail(a).is_none()) }))
        } else {
            xa_air_v_check_attr_caps(tail(attrs), allowed, fn_name, blk_name, src, opstr, errs, has_cap)
        }
    }
}

/// `(own . deps)` plus one op's charges (what xa-air-v-check-op-caps-eff requires of it, a module callee or closure
/// target counted as a dependency instead of by its caps, its declared caps forgiven on the closure's caps attrs, and
/// no (dyn Trait) thunk charged), or 'unk once a direct call leaves the module.
pub fn xa_air_v_eff_add(acc: Val, op: Val, args: Val, attrs: Val, fn_map: Val) -> Val {
    if al_eq(acc, sym("unk")) {
        acc
    } else {
        let opstr = op.to_string();
        let cn = xa_air_v_callee_name(args);
        let dep = xa_air_v_eff_dep(opstr, args, fn_map);
        let pa = xa_air_v_get_attr(attrs, "pure");
        let am = xa_air_v_cap_minus(xa_air_v_attrs_req_mask(attrs, 0), xa_air_v_clo_decl_mask(opstr, args, fn_map));
        let ext = if ((opstr == "h.clo.new") && (!al_truthy(&(xa_air_v_dyn_thunk_p(cn))))) {
            xa_air_v_clo_ext(cn, fn_map)
        } else {
            None
        };
        if (dep.is_none() && al_truthy(&(xa_air_v_call_op_p(opstr))) && stringp(cn)) {
            sym("unk")
        } else {
            cons(
                ((head(acc) | xa_air_v_req_mask(xa_air_v_op_extra_cap(xa_air_op_info(op)), 0)) | ((am | xa_air_v_req_mask((if ext.is_none() { None } else { nth(2, ext) }), 0)) | if (((opstr == "call.clo") || (opstr == "tailcall.clo") || (opstr == "h.mv.call")) &&
                        (pa.is_none() || tail(pa).is_none())) {
                    256
                } else {
                    0
                })),
                (if dep.is_none() { tail(acc) } else { cons(dep, tail(acc)) })
            )
        }
    }
}

/// `(own . deps)` charges of insts[i..n) onto `acc` (xa-air-v-eff-add).
pub fn xa_air_v_eff_insts(insts: Val, i: Val, n: Val, fn_map: Val, acc: Val) -> Val {
    if (al_eq(acc, sym("unk")) || (i >= n)) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        xa_air_v_eff_insts(insts, al_wrap((i + 1)), n, fn_map, xa_air_v_eff_add(acc, xa_air_inst_op(ins), xa_air_inst_args(ins), xa_air_inst_attrs(ins), fn_map))
    }
}

/// `(own . deps)` charges of the instructions and terminators of blocks[b..) onto `acc`, or 'unk.
pub fn xa_air_v_eff_blks(blocks: Val, b: Val, nb: Val, fn_map: Val, acc: Val) -> Val {
    if (al_eq(acc, sym("unk")) || (b >= nb)) {
        acc
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let a1 = xa_air_v_eff_insts(insts, 0, xa_air_v_ninsts(insts), fn_map, acc);
        let tm = xa_air_blk_term(blk);
        xa_air_v_eff_blks(blocks, al_wrap((b + 1)), nb, fn_map, if tm.is_none() {
            a1
        } else {
            xa_air_v_eff_add(a1, xa_air_term_op(tm), xa_air_term_args(tm), xa_air_term_attrs(tm), fn_map)
        })
    }
}

/// Checks privilege/capability constraints for one op or terminator and accumulates its effect bitmask.
pub fn xa_air_v_check_op_caps_eff(op: Val, args: Val, attrs: Val, src: Val, priv_p: Val, fn_caps: Val, fn_map: Val, fn_name: Val, blk_name: Val, used_eff: Val, errs: Val) -> Val {
    let opstr = op.to_string();
    let info = xa_air_op_info(op);
    let op_eff = xa_air_v_op_eff(info);
    let op_flags = xa_air_v_op_flags(info);
    let aeres = xa_air_v_attr_eff_mask(attrs, 0, None);
    let has_attr_eff = head(aeres);
    let attr_eff = tail(aeres);
    let extra_cap = xa_air_v_op_extra_cap(info);
    let ffi_i2p_p = {
        let ca = xa_air_v_get_attr(attrs, "cap");
        if (!ca.is_none()) {
            if (tail(ca).to_string() == "ffi") {
                if (opstr == "l.i64.to.ptr") {
                    true
                } else {
                    if (opstr == "call.ext") {
                        true
                    } else {
                        if (opstr == "l.sym.addr") {
                            if pairp(args) {
                                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                                    {
                                        let sn = xa_air_v_op_arg1(head(args)).to_string();
                                        (if (sn.len() >= 11) { string_eq_at(sn, 0, "__alien_cb_") } else { None })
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
            } else {
                None
            }
        } else {
            None
        }
    };
    let e0 = if (priv_p.is_none() && ffi_i2p_p.is_none() && (!((op_flags & 1024) == 0))) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat("Privileged op ", concat(opstr, " requires privileged module"))
        )
    } else {
        errs
    };
    let e1 = if al_truthy(&(priv_p)) {
        e0
    } else {
        {
            let ea = xa_air_v_check_cap_allowed(extra_cap, fn_caps, fn_name, blk_name, src, opstr, e0);
            let cr = xa_air_v_check_attr_caps(attrs, xa_air_v_attr_allowed(opstr, args, fn_caps, fn_map), fn_name, blk_name, src, opstr, ea, None);
            let has_cap = head(cr);
            let eb = tail(cr);
            let ec = if ((opstr == "l.sys") && has_cap.is_none()) {
                xa_air_v_push_err(
                    eb,
                    fn_name,
                    blk_name,
                    src,
                    "l.sys requires explicit (cap ...) attribute in non-privileged module"
                )
            } else {
                eb
            };
            if ((opstr == "call.clo") || (opstr == "tailcall.clo") || (opstr == "h.mv.call")) {
                let pa = xa_air_v_get_attr(attrs, "pure");
                if ((!pa.is_none()) && (!tail(pa).is_none())) {
                    ec
                } else {
                    xa_air_v_check_cap_allowed("dyn", fn_caps, fn_name, blk_name, src, opstr, ec)
                }
            } else if (opstr == "h.clo.new") {
                let cname = xa_air_v_callee_name(args);
                let local = xa_air_v_clo_local(cname, fn_map);
                let ext = xa_air_v_clo_ext(cname, fn_map);
                if ((al_truthy(&(local)) || al_truthy(&(ext))) && (!al_truthy(&(xa_air_v_dyn_thunk_p(cname))))) {
                    xa_air_v_check_cap_allowed((if al_truthy(&(local)) { xa_air_v_fn_eff_caps(cname, local, fn_map) } else { nth(2, ext) }), fn_caps, fn_name, blk_name, src, xa_cat3(opstr, " ", cname), ec)
                } else {
                    ec
                }
            } else {
                ec
            }
        }
    };
    let rg_a = xa_air_v_get_attr(attrs, "ret-guard");
    let rg_trap = (if ((!rg_a.is_none()) && (!(tail(rg_a) == "any"))) { 32 } else { 0 });
    if al_truthy(&(xa_air_v_call_op_p(opstr))) {
        let cname = xa_air_v_callee_name(args);
        let is_nontail = ((opstr == "call") || (opstr == "call.u"));
        let call_trap = ((if al_truthy(&(is_nontail)) { 32 } else { 0 }) | rg_trap);
        let callee = (if cname.is_none() { None } else { xa_sb_get_val(cname, fn_map) });
        let rec_div = (if (cname == fn_name) { 64 } else { 0 });
        if callee.is_none() {
            cons((((used_eff | op_eff) | attr_eff) | call_trap), e1)
        } else {
            let ceff = {
                let ce = xa_air_fn_effects(callee);
                if ce.is_none() {
                    0
                } else {
                    ce
                }
            };
            let u2 = ((((used_eff | ceff) | attr_eff) | call_trap) | rec_div);
            let e2 = if al_truthy(&(priv_p)) {
                e1
            } else {
                xa_air_v_check_cap_allowed(xa_air_v_fn_eff_caps(cname, callee, fn_map), fn_caps, fn_name, blk_name, src, xa_cat3(opstr, " ", cname), e1)
            };
            cons(u2, e2)
        }
    } else if ((opstr == "call.rt") || (opstr == "tailcall.rt")) {
        let call_trap = ((if (opstr == "call.rt") { 32 } else { 0 }) | rg_trap);
        let u1 = if (al_truthy(&(priv_p)) && al_truthy(&(has_attr_eff))) {
            ((used_eff | attr_eff) | call_trap)
        } else {
            (((used_eff | op_eff) | attr_eff) | call_trap)
        };
        cons(u1, e1)
    } else if ((opstr == "call.clo") || (opstr == "h.mv.call")) {
        cons((((used_eff | op_eff) | attr_eff) | 32), e1)
    } else {
        cons((((used_eff | op_eff) | attr_eff) | rg_trap), e1)
    }
}

/// Accumulates effect masks and checks privilege/capability rules across all instructions in a block.
pub fn xa_air_v_caps_eff_insts(insts: Val, i: Val, n: Val, priv_p: Val, fn_caps: Val, fn_map: Val, fn_name: Val, blk_name: Val, used_eff: Val, errs: Val) -> Val {
    if (i >= n) {
        cons(used_eff, errs)
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let res = xa_air_v_check_op_caps_eff(xa_air_inst_op(inst), xa_air_inst_args(inst), xa_air_inst_attrs(inst), xa_air_inst_src(inst), priv_p, fn_caps, fn_map, fn_name, blk_name, used_eff, errs);
        xa_air_v_caps_eff_insts(insts, al_wrap((i + 1)), n, priv_p, fn_caps, fn_map, fn_name, blk_name, head(res), tail(res))
    }
}

/// Accumulates effect masks and checks privilege/capability rules across all blocks' instructions and terminators.
pub fn xa_air_v_caps_eff_blks(blocks: Val, b: Val, nb: Val, priv_p: Val, fn_caps: Val, fn_map: Val, fn_name: Val, used_eff: Val, errs: Val) -> Val {
    if (b >= nb) {
        cons(used_eff, errs)
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_air_v_caps_eff_insts(insts, 0, xa_air_v_ninsts(insts), priv_p, fn_caps, fn_map, fn_name, bname, used_eff, errs);
        let term = xa_air_blk_term(blk);
        let r2 = if term.is_none() {
            r1
        } else {
            xa_air_v_check_op_caps_eff(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term), xa_air_term_src(term), priv_p, fn_caps, fn_map, fn_name, bname, head(r1), tail(r1))
        };
        xa_air_v_caps_eff_blks(blocks, al_wrap((b + 1)), nb, priv_p, fn_caps, fn_map, fn_name, head(r2), tail(r2))
    }
}

/// Tests whether any successor block has an RPO index <= the predecessor's (indicating a CFG back-edge).
pub fn xa_air_v_has_back_edge_succs(succs: Val, pred_rpo: Val, rpo_num: Val) -> Val {
    if succs.is_none() {
        None
    } else {
        let srpo = xa_sb_get_val(head(succs), rpo_num);
        if ((!srpo.is_none()) && (srpo <= pred_rpo)) {
            true
        } else {
            xa_air_v_has_back_edge_succs(tail(succs), pred_rpo, rpo_num)
        }
    }
}

/// Detects whether a function's reachable CFG contains any loop back-edge (requiring div unless total).
pub fn xa_air_v_has_back_edge_p(rpo: Val, succs_m: Val, rpo_num: Val) -> Val {
    if rpo.is_none() {
        None
    } else {
        let b = head(rpo);
        let brpo = xa_sb_get_val(b, rpo_num);
        let succs = xa_sb_get_val(b, succs_m);
        if ((!succs.is_none()) && al_truthy(&(xa_air_v_has_back_edge_succs(succs, brpo, rpo_num)))) {
            true
        } else {
            xa_air_v_has_back_edge_p(tail(rpo), succs_m, rpo_num)
        }
    }
}

/// Verifies that declared function effects cover all body, callee, and loop effects and that capability checks hold.
pub fn xa_air_v_check_caps_and_effects(fn_: Val, mod_attrs: Val, allow_priv_p: Val, fn_map: Val, rpo: Val, succs_m: Val, rpo_num: Val, errs: Val) -> Val {
    let fn_name = xa_air_fn_name(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let priv_p = (if al_truthy(&(allow_priv_p)) { xa_air_v_has_attr_p(mod_attrs, "privileged") } else { None });
    let fn_caps = xa_air_fn_caps(fn_);
    let decl_eff = {
        let de = xa_air_fn_effects(fn_);
        if de.is_none() {
            0
        } else {
            de
        }
    };
    let res = xa_air_v_caps_eff_blks(blocks, 0, nb, priv_p, fn_caps, fn_map, fn_name, 0, errs);
    let loop_div = if ((xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "total")).is_none() &&
            al_truthy(&(xa_air_v_has_back_edge_p(rpo, succs_m, rpo_num)))) {
        64
    } else {
        0
    };
    let used_eff = (head(res) | loop_div);
    let e1 = tail(res);
    if ((used_eff & decl_eff) == used_eff) {
        e1
    } else {
        let missing = al_wrap(((used_eff | decl_eff) - decl_eff));
        xa_air_v_push_err(
            e1,
            fn_name,
            None,
            None,
            xa_cat4(
                "Effect summary mismatch: declared mask ",
                decl_eff.to_string(),
                " does not cover used effects ",
                concat(used_eff.to_string(), concat(" (missing bits ", concat(missing.to_string(), ")")))
            )
        )
    }
}

/// Runs the full target-neutral AIR verifier pipeline on one function (structure, SSA, dom, regions, P1, alloc, reuse, caps).
/// Unchanged 5-argument entry: delegates with `allow-leaf-bail-p = nil`, so any `"leaf_bail"` trap is rejected.
pub fn xa_air_v_verify_fn_opts(fn_: Val, mod_attrs: Val, fn_map: Val, data_map: Val, allow_priv_p: Val) -> Val {
    xa_air_v_verify_fn_opts2(fn_, mod_attrs, fn_map, data_map, allow_priv_p, None)
}

/// Internal entry (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.1): leaf clones call it with `allow-priv-p = nil` and
/// `allow-leaf-bail-p = t`; unprivileged `"noguard"` and `"no-tc"` are each rejected regardless of the flag.
pub fn xa_air_v_verify_fn_opts2(fn_: Val, mod_attrs: Val, fn_map: Val, data_map: Val, allow_priv_p: Val, allow_leaf_bail_p: Val) -> Val {
    let fn_name = xa_air_fn_name(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    let valtbl = xa_air_fn_valtbl(fn_);
    let blkidx = xa_air_fn_blkidx(fn_);
    let fparams = xa_air_fn_params(fn_);
    let frets = xa_air_fn_rets(fn_);
    let ordered_vars = xa_air_v_ordered_vars(fn_);
    let priv_p = (if al_truthy(&(allow_priv_p)) { xa_air_v_has_attr_p(mod_attrs, "privileged") } else { None });
    let fattrs = xa_air_fn_attrs(fn_);
    let e0 = xa_air_v_check_fn_params(fparams, HashMap::new(), fn_name, None);
    let e0p = xa_air_v_check_extra_args(
        xa_air_v_extra_qwords_params(fparams, 0, 0, 0),
        "Function parameters",
        fn_name,
        None,
        None,
        e0
    );
    let e0a = if (priv_p.is_none() && al_truthy(&(xa_air_v_has_attr_p(fattrs, "noguard")))) {
        xa_air_v_push_err(e0p, fn_name, None, None, "Function attr noguard requires privileged module")
    } else {
        e0p
    };
    let e0t = if (priv_p.is_none() && al_truthy(&(xa_air_v_has_attr_p(fattrs, "no-tc")))) {
        xa_air_v_push_err(e0a, fn_name, None, None, "Function attr no-tc requires privileged module")
    } else {
        e0a
    };
    let e0b = if (priv_p.is_none() && al_truthy(&(xa_air_v_has_attr_p(fattrs, "entry")))) {
        xa_air_v_push_err(e0t, fn_name, None, None, "Function attr entry requires privileged module")
    } else {
        e0t
    };
    let e0c = if (priv_p.is_none() &&
            (al_truthy(&(xa_air_v_has_attr_p(fattrs, "hw-sha1"))) ||
                al_truthy(&(xa_air_v_has_attr_p(fattrs, "a64-aead-hw"))))) {
        xa_air_v_push_err(
            e0b,
            fn_name,
            None,
            None,
            "Function attr hw-sha1/a64-aead-hw requires privileged module"
        )
    } else {
        e0b
    };
    let e1a = xa_air_v_check_fn_rets(frets, 0, fn_name, e0c);
    let rmvc = xa_air_v_count_mv_types(frets, 0, 0);
    let e1b = if (al_truthy(&(xa_air_v_has_attr_p(fattrs, "var-results"))) &&
            (!(frets == vec!["val", "val", "val", "val", "val", "val", "val", "val"]))) {
        xa_air_v_push_err(
            e1a,
            fn_name,
            None,
            None,
            "Function attr var-results requires eight val result slots"
        )
    } else {
        e1a
    };
    let e1 = xa_air_v_check_mv_counts(
        head(rmvc),
        tail(rmvc),
        "Function return signature",
        fn_name,
        None,
        None,
        e1b
    );
    if (nb <= 0) {
        let errs = reverse(xa_air_v_push_err(e1, fn_name, None, None, "Function has no basic blocks"));
        vec![errs.is_none(), errs]
    } else {
        let blk0 = xa_air_v_blk_at(blocks, 0);
        let e2 = xa_air_v_check_entry_params_loop(fparams, xa_air_blk_params(blk0), 0, fn_name, xa_air_blk_name(blk0), e1);
        let feat_mask0 = xa_air_v_params_feat_mask(fparams, valtbl, 0);
        let sres = xa_air_v_check_blks_struct(blocks, 0, nb, blkidx, valtbl, data_map, fn_map, frets, HashMap::new(), feat_mask0, fn_name, priv_p, allow_leaf_bail_p, e2);
        let seen_defs = nth(0, sres);
        let e3 = nth(1, sres);
        let feat_mask = nth(2, sres);
        let e4 = xa_air_v_check_valtbl_entries(ordered_vars, valtbl, seen_defs, fn_name, e3);
        let e5 = xa_air_v_check_unique_const_valtbl_blks(ordered_vars, valtbl, blocks, fn_name, e4);
        let cfg = xa_air_v_build_cfg_opts(
            blocks,
            0,
            nb,
            blkidx,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            (!((feat_mask & 32) == 0))
        );
        let edges_m = nth(0, cfg);
        let succs_m = nth(1, cfg);
        let preds_m = nth(2, cfg);
        let in_edges_m = nth(3, cfg);
        let htargets_m = nth(4, cfg);
        let s0 = xa_sb_get_val(0, succs_m);
        let rpo = xa_air_v_dfs_rpo_loop(vec![cons(0, s0)], xa_sb_put(0, true, HashMap::new()), None, succs_m);
        let rpo_num = xa_air_v_build_rpo_num(rpo, 0, HashMap::new());
        let idom = xa_air_v_compute_idom_loop(rpo, preds_m, xa_sb_put(0, 0, HashMap::new()), rpo_num);
        let e6 = xa_air_v_check_dom_blks(blocks, 0, nb, rpo_num, valtbl, idom, htargets_m, fn_name, e5);
        let uses_m = if (!((feat_mask & 24) == 0)) {
            xa_air_v_count_fn_uses(blocks, 0, nb, valtbl, HashMap::new())
        } else {
            HashMap::new()
        };
        let e7 = xa_air_v_check_unique_blks_uses(blocks, 0, nb, in_edges_m, valtbl, uses_m, fn_name, e6);
        let rres = if (e7.is_none() && ((feat_mask & 97) == 0)) {
            cons(HashMap::new(), e7)
        } else {
            xa_air_v_check_regions_cfg(fn_, ordered_vars, (!((feat_mask & 1) == 0)), succs_m, e7)
        };
        let rstack_m = head(rres);
        let e8 = tail(rres);
        let do_young_wb = (if al_truthy(&(allow_priv_p)) { allow_priv_p } else { (!((feat_mask & 4) == 0)) });
        let do_p1 = (if al_truthy(&(allow_priv_p)) { allow_priv_p } else { (!((feat_mask & 2) == 0)) });
        let hptrs = if al_truthy(&(do_young_wb)) {
            xa_air_v_compute_heap_ptrs(blocks, edges_m)
        } else {
            HashMap::new()
        };
        let e9 = if al_truthy(&(do_young_wb)) {
            xa_air_v_check_young_and_wb(
                fn_,
                rpo,
                rpo_num,
                succs_m,
                in_edges_m,
                hptrs,
                fn_map,
                priv_p,
                ordered_vars,
                e8
            )
        } else {
            e8
        };
        let e10 = xa_air_v_check_p1_and_alloc_ext(
            fn_,
            rpo_num,
            rstack_m,
            data_map,
            fn_map,
            priv_p,
            ordered_vars,
            do_p1,
            do_young_wb,
            e9
        );
        let e11 = if (!((feat_mask & 8) == 0)) {
            xa_air_v_check_consume_uses(fn_, rpo_num, rstack_m, ordered_vars, uses_m, e10)
        } else {
            e10
        };
        let e12 = xa_air_v_check_caps_and_effects(fn_, mod_attrs, allow_priv_p, fn_map, rpo, succs_m, rpo_num, e11);
        let errs = reverse(e12);
        vec![errs.is_none(), errs]
    }
}

/// Verifies a single AIR function with privileged mode enabled and an empty static data map.
pub fn xa_air_verify_fn(fn_: Val, mod_attrs: Val, fn_map: Val) -> Val {
    xa_air_v_verify_fn_opts(fn_, mod_attrs, fn_map, HashMap::new(), true)
}

/// Builds the module's static data label map while checking for duplicate labels, valid kinds, and valid payloads.
pub fn xa_air_v_build_data_map_opts(data_list: Val, data_map: Val, priv_p: Val, errs: Val) -> Val {
    if data_list.is_none() {
        cons(data_map, errs)
    } else {
        let d = head(data_list);
        let lbl = (nth(0, d)).to_string();
        let kind = (nth(1, d)).to_string();
        let has_pl = (pairp(tail(d)) && pairp(tail(tail(d))));
        let payload = (if al_truthy(&(has_pl)) { nth(2, d) } else { None });
        let e1 = if (!(al_truthy(&(xa_sb_has_p(lbl, data_map))))) {
            errs
        } else {
            xa_air_v_push_err(errs, "<module>", None, None, concat("Duplicate data label ", lbl))
        };
        let e2 = if (al_truthy(&(xa_air_data_kind_valid_p(kind))) || al_truthy(&(xa_air_type_valid_p(kind)))) {
            e1
        } else {
            xa_air_v_push_err(e1, "<module>", None, None, xa_cat4("Invalid data kind ", kind, " on ", lbl))
        };
        let e3 = if (has_pl.is_none() || al_truthy(&(xa_air_v_data_payload_ok_p(kind, payload)))) {
            e2
        } else {
            xa_air_v_push_err(e2, "<module>", None, None, xa_cat4("Invalid ", kind, " data payload on ", lbl))
        };
        let e4 = if (priv_p.is_none() && (kind == "raw")) {
            xa_air_v_push_err(
                e3,
                "<module>",
                None,
                None,
                concat("Raw data section requires privileged module on ", lbl)
            )
        } else {
            e3
        };
        xa_air_v_build_data_map_opts(tail(data_list), xa_sb_put(lbl, kind, data_map), priv_p, e4)
    }
}

/// Builds the module static-data kind map with privileged data kinds enabled by default.
pub fn xa_air_v_build_data_map(data_list: Val, data_map: Val, errs: Val) -> Val {
    xa_air_v_build_data_map_opts(data_list, data_map, true, errs)
}

/// Builds the module's function lookup table while rejecting duplicate function names.
pub fn xa_air_v_build_fn_map(funcs: Val, fn_map: Val, errs: Val) -> Val {
    if funcs.is_none() {
        cons(fn_map, errs)
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        if (!(al_truthy(&(xa_sb_has_p(nm, fn_map))))) {
            xa_air_v_build_fn_map(tail(funcs), xa_sb_put(nm, fn_, fn_map), errs)
        } else {
            xa_air_v_build_fn_map(tail(funcs), fn_map, xa_air_v_push_err(errs, nm, None, None, "Duplicate function name in module"))
        }
    }
}

/// Identifies runtime-reserved linker labels (_start, rt_gc_entry, xa_init_program) forbidden as entry aliases.
pub fn xa_air_v_reserved_entry_lbl_p(lbl: Val) -> Val {
    ((lbl == "_start") || ((lbl == "rt_gc_entry") || (lbl == "xa_init_program")))
}

/// Validates exported (entry ...) alias names against duplicates, function names, and reserved labels.
pub fn xa_air_v_check_entry_names_loop(xs: Val, fn_name: Val, fn_map: Val, seen_aliases: Val, errs: Val) -> Val {
    if xs.is_none() {
        cons(seen_aliases, errs)
    } else {
        let x = head(xs);
        if (stringp(x) || symbolp(x)) {
            let anm = (if stringp(x) { x } else { symbol_to_string(x) });
            let e1 = if (!(al_truthy(&(xa_sb_has_p(anm, seen_aliases))))) {
                errs
            } else {
                xa_air_v_push_err(errs, fn_name, None, None, concat("Duplicate entry alias ", anm))
            };
            let e2 = if (!(al_truthy(&(xa_sb_has_p(anm, fn_map))))) {
                e1
            } else {
                xa_air_v_push_err(e1, fn_name, None, None, concat("Entry alias collides with function name ", anm))
            };
            let e3 = if xa_air_v_reserved_entry_lbl_p(anm).is_none() {
                e2
            } else {
                xa_air_v_push_err(e2, fn_name, None, None, concat("Entry alias collides with reserved label ", anm))
            };
            let nsa = if (!(al_truthy(&(xa_sb_has_p(anm, seen_aliases))))) {
                xa_sb_put(anm, true, seen_aliases)
            } else {
                seen_aliases
            };
            xa_air_v_check_entry_names_loop(tail(xs), fn_name, fn_map, nsa, e3)
        } else if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x)))) {
            xa_air_v_check_entry_names_loop(xa_append_fast(x, tail(xs)), fn_name, fn_map, seen_aliases, errs)
        } else {
            xa_air_v_check_entry_names_loop(tail(xs), fn_name, fn_map, seen_aliases, errs)
        }
    }
}

/// Scans a function's attribute list to verify all (entry ...) alias declarations.
pub fn xa_air_v_check_fn_entry_aliases(attrs: Val, fn_name: Val, fn_map: Val, seen_aliases: Val, errs: Val) -> Val {
    if attrs.is_none() {
        cons(seen_aliases, errs)
    } else {
        let it = head(attrs);
        if (pairp(it) && (string_downcase(head(it).to_string()) == "entry") && pairp(tail(it))) {
            let res = xa_air_v_check_entry_names_loop(tail(it), fn_name, fn_map, seen_aliases, errs);
            xa_air_v_check_fn_entry_aliases(tail(attrs), fn_name, fn_map, head(res), tail(res))
        } else {
            xa_air_v_check_fn_entry_aliases(tail(attrs), fn_name, fn_map, seen_aliases, errs)
        }
    }
}

/// Verifies uniqueness and non-collision of (entry ...) aliases across every function in a module.
pub fn xa_air_v_check_all_entry_aliases(funcs: Val, fn_map: Val, seen_aliases: Val, errs: Val) -> Val {
    if funcs.is_none() {
        errs
    } else {
        let fn_ = head(funcs);
        let res = xa_air_v_check_fn_entry_aliases(xa_air_fn_attrs(fn_), xa_air_fn_name(fn_), fn_map, seen_aliases, errs);
        xa_air_v_check_all_entry_aliases(tail(funcs), fn_map, head(res), tail(res))
    }
}

/// Verifies every function in a module sequentially and accumulates all verifier diagnostics.
pub fn xa_air_v_verify_funcs_loop(funcs: Val, mod_attrs: Val, fn_map: Val, data_map: Val, allow_priv_p: Val, acc_errs: Val) -> Val {
    if funcs.is_none() {
        acc_errs
    } else {
        let res = xa_air_v_verify_fn_opts(head(funcs), mod_attrs, fn_map, data_map, allow_priv_p);
        let ferrs = nth(1, res);
        xa_air_v_verify_funcs_loop(tail(funcs), mod_attrs, fn_map, data_map, allow_priv_p, xa_rev_prepend(ferrs, acc_errs))
    }
}

/// Verifies an AIR module's attributes, static data, entry aliases, and functions with optional privilege allowance.
pub fn xa_air_verify_mod_opts(mod_: Val, allow_priv_p: Val) -> Val {
    xa_air_verify_mod_ext_opts(mod_, allow_priv_p, None)
}

/// Verify a module with optional compiler-validated sibling closure signatures; AIR names are string keys. The W13-C
/// backstop (xa-air-wproof-verify-mod) rejects unproven worker calls and leaked claim facts.
pub fn xa_air_verify_mod_ext_opts(mod_: Val, allow_priv_p: Val, ext_sigs: Val) -> Val {
    let funcs = xa_air_mod_funcs(mod_);
    let mod_attrs = xa_air_mod_attrs(mod_);
    let data_list = xa_air_mod_data(mod_);
    let ep = if (allow_priv_p.is_none() && al_truthy(&(xa_air_v_has_attr_p(mod_attrs, "privileged")))) {
        vec![concat("[AIR verify] ", concat(xa_air_mod_name(mod_).to_string(), ": Module declares privileged attr without allow-privileged-p"))]
    } else {
        None
    };
    let mod_priv_p = (if al_truthy(&(allow_priv_p)) { xa_air_v_has_attr_p(mod_attrs, "privileged") } else { None });
    let dm_res = xa_air_v_build_data_map_opts(data_list, HashMap::new(), mod_priv_p, ep);
    let data_map = head(dm_res);
    let e0 = tail(dm_res);
    let fm_res = xa_air_v_build_fn_map(funcs, HashMap::new(), e0);
    let fn_map0 = if al_truthy(&(ext_sigs)) {
        map_put(head(fm_res), sym("xa-verify-extern-sigs"), ext_sigs)
    } else {
        head(fm_res)
    };
    let fn_map = xa_air_v_attach_eff_caps(funcs, fn_map0, mod_priv_p);
    let e1 = tail(fm_res);
    let e1b = xa_air_v_check_all_entry_aliases(funcs, fn_map, HashMap::new(), e1);
    let e2 = xa_air_wproof_verify_mod(
        funcs,
        xa_air_v_verify_funcs_loop(funcs, mod_attrs, fn_map, data_map, allow_priv_p, e1b)
    );
    let abi_err = xa_air_w13b_verify_abi_mod(mod_);
    let e3 = if abi_err.is_none() {
        e2
    } else {
        cons(concat("[AIR verify] ", concat(xa_air_mod_name(mod_).to_string(), concat(": ", abi_err))), e2)
    };
    let errs = reverse(e3);
    vec![errs.is_none(), errs]
}

/// Public entry point verifying an unprivileged air-mod record.
pub fn xa_air_verify_mod(mod_: Val) -> Val {
    xa_air_verify_mod_opts(mod_, None)
}

/// Parses and verifies textual AIR source as an unprivileged module.
pub fn xa_air_verify_str(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        vec![None, vec![tail(pr)]]
    } else {
        xa_air_verify_mod(tail(pr))
    }
}

/// Parses and verifies textual AIR source with privileged module features permitted.
pub fn xa_air_verify_str_priv(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        vec![None, vec![tail(pr)]]
    } else {
        xa_air_verify_mod_opts(tail(pr), true)
    }
}

/// True when every `tag0` attr key on instructions in `iv[i..n)` is a string (never a symbol).
// local
fn xa_air_r12fs_tag0_str_iv(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let at = xa_air_inst_attrs(al_vec_ref(iv, i));
        let bad = if al_truthy(&(xa_air_v_has_attr_p(at, "tag0"))) {
            (pairp(head(at)) && (!stringp(head(head(at)))))
        } else {
            None
        };
        if al_truthy(&(bad)) {
            None
        } else {
            xa_air_r12fs_tag0_str_iv(iv, al_wrap((i + 1)), n)
        }
    }
}

/// Direct AIR-L text harness for R12-1 `tag0` string-key and falsy-`tag0` soundness unit tests.
pub fn xa_air_opt_r12_unbox_fix_sel_text(src: String) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let f = head(xa_air_mod_funcs(m));
        let f1 = xa_air_opt_r12_unbox_fix_sel_fn(f);
        let m1 = xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), vec![f1], xa_air_mod_attrs(m));
        let vr = xa_air_verify_mod(m1);
        let b0 = xa_air_fn_blocks(f1)[0];
        let iv = xa_air_blk_insts(b0);
        vec![head(vr), xa_air_r12fs_tag0_str_iv(iv, 0, iv.len()), xa_air_print_mod(m1)]
    }
}

/// Tags each function in `fns` with `mod-local` for `xa-air-r7m-dead-ptw-text`.
// local
fn xa_air_r7m_tag_ml(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f = head(fns);
        xa_air_r7m_tag_ml(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_air_fn_blocks(f),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                cons("mod-local", xa_air_fn_attrs(f))
            ),
            acc
        ))
    }
}

/// Direct AIR-L text harness verifying `xa-air-r7m-ptw-wrappers` and `xa-air-r7m-dead-ptw-map-data`.
pub fn xa_air_r7m_dead_ptw_text(src: String) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), None);
        let ptw_m = xa_air_r3_ptw_twins_map(fns);
        let wr_m = xa_air_r7m_ptw_wrappers(map_keys(ptw_m), ptw_m, HashMap::new());
        let dm = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, xa_air_mod_data(m));
        vec![map_keys(wr_m), map_keys(dm)]
    }
}

