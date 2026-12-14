// [Alien pure view (rust) | 70 fns, 0 structs | 14 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Compare AArch64 labels in place, as on x86-64.
// local
fn xa_acr_a64_starts_with_p(s: Val, pfx: Val) -> Val {
    (if stringp(s) { string_eq_at(s, 0, pfx) } else { None })
}

/// Verify lowered SSA argument types match the exact expected native ABI parameter types.
// local
fn xa_acr_a64_asm_args_match(args: Val, types: Val, table: Val) -> Val {
    if args.is_none() {
        types.is_none()
    } else if types.is_none() {
        None
    } else if (xa_air_v_op_type(head(args), table) == head(types)) {
        xa_acr_a64_asm_args_match(tail(args), tail(types), table)
    } else {
        None
    }
}

/// Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
// local
fn xa_acr_a64_asm_sig_ok(args: Val, rets: Val, table: Val, roots_m: Val) -> Val {
    let root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m);
    if root.is_none() {
        true
    } else {
        if (nth(2, root) == rets) {
            xa_acr_a64_asm_args_match(tail(args), nth(1, root), table)
        } else {
            None
        }
    }
}

/// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
fn xa_acr_a64_check_asm_insts(is: Val, i: Val, n: Val, table: Val, roots_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(is, i);
        let op = xa_air_inst_op(ins);
        if (al_truthy(&(xa_air_v_any_call_op_p(op))) &&
            (!(al_truthy(&(xa_acr_a64_asm_sig_ok(xa_air_inst_args(ins), xa_acr_param_types(xa_air_inst_dsts(ins), None), table, roots_m)))))) {
            panic!("{}", concat("acr-compile-a64: ASM call signature mismatch: ", xa_air_v_callee_name(xa_air_inst_args(ins))));
        } else {
            xa_acr_a64_check_asm_insts(is, al_wrap((i + 1)), n, table, roots_m)
        }
    }
}

/// Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
// local
fn xa_acr_a64_check_asm_blocks(bs: Val, i: Val, n: Val, table: Val, rets: Val, roots_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let b = xa_air_v_blk_at(bs, i);
        let is = xa_air_blk_insts(b);
        let term = xa_air_blk_term(b);
        let op = xa_air_term_op(term);
        xa_acr_a64_check_asm_insts(is, 0, xa_air_v_ninsts(is), table, roots_m);
        if (((op == "tailcall.rt") || (op == "tailcall") || (op == "tailcall.u")) &&
            (!(al_truthy(&(xa_acr_a64_asm_sig_ok(xa_air_term_args(term), rets, table, roots_m)))))) {
            panic!("{}", concat("acr-compile-a64: ASM tailcall signature mismatch: ", xa_air_v_callee_name(xa_air_term_args(term))));
        } else {
            xa_acr_a64_check_asm_blocks(bs, al_wrap((i + 1)), n, table, rets, roots_m)
        }
    }
}

/// Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
// local
fn xa_acr_a64_check_asm_calls_m(fs: Val, roots_m: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let f = head(fs);
        let bs = xa_air_fn_blocks(f);
        xa_acr_a64_check_asm_blocks(bs, 0, xa_air_v_nblks(bs), xa_air_fn_valtbl(f), xa_air_fn_rets(f), roots_m);
        xa_acr_a64_check_asm_calls_m(tail(fs), roots_m)
    }
}

/// Check every lowered optional runtime routine against declared handwritten ASM root signatures.
// local
fn xa_acr_a64_check_asm_calls(fs: Val, roots: Val) -> Val {
    xa_acr_a64_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, HashMap::new()))
}

/// Scan an AArch64 IR instruction list for all (lbl name) definitions, failing closed on duplicates
/// and returning normalized label-only placeholders ((label name) ...) for xa-acr-validate-manifest.
// local
fn xa_acr_a64_scan_asm_lbls(insts: Val, seen: Val, acc: Val) -> Val {
    if insts.is_none() {
        xa_acr_ok(reverse(acc))
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { None });
        if al_eq(op, sym("lbl")) {
            let nm = nth(1, ins);
            if (!stringp(nm)) {
                xa_acr_err("acr-compile-a64: non-string label in AArch64 ASM IR")
            } else if (!((xa_sb_get(nm, seen)).is_none())) {
                xa_acr_err(concat("acr-compile-a64: duplicate AArch64 ASM label: ", nm))
            } else {
                xa_acr_a64_scan_asm_lbls(tail(insts), xa_sb_put(nm, true, seen), cons(vec![0, nm], acc))
            }
        } else {
            xa_acr_a64_scan_asm_lbls(tail(insts), seen, acc)
        }
    }
}

/// Rewrite Linux svc 0 traps/stubs in xa-acr-a64-switch-runtime-ir to public libSystem calls for Apple targets (zero svc).
// local
fn xa_acr_a64_strip_svc_apple(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (head(ir) == vec![sym("lbl"), "rt_acr_madvise"]) {
        xa_acr_a64_strip_svc_apple(xa_acr_a64_skip_to_ret(tail(ir)), xa_rev_prepend(
            vec![
                vec![sym("lbl"), "rt_acr_madvise"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 2, 5, 0],
                vec![sym("bl"), "madvise"],
                vec![sym("sbfm"), 0, 0, 0, 31],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ],
            acc
        ))
    } else if (head(ir) == vec![sym("lbl"), "rt_acr_sys_mremap"]) {
        xa_acr_a64_strip_svc_apple(xa_acr_a64_skip_to_ret(tail(ir)), cons(
            vec![sym("ret")],
            cons(vec![sym("movn"), 0, 21, 0], cons(vec![sym("lbl"), "rt_acr_sys_mremap"], acc))
        ))
    } else if ((head(ir) == vec![sym("movz"), 8, 94, 0]) &&
        pairp(tail(ir)) &&
        (head(tail(ir)) == vec![sym("svc"), 0])) {
        xa_acr_a64_strip_svc_apple(tail(tail(ir)), cons(vec![sym("bl"), "_exit"], acc))
    } else {
        xa_acr_a64_strip_svc_apple(tail(ir), cons(head(ir), acc))
    }
}

/// Skip instructions up to and including the next (ret) instruction.
// local
fn xa_acr_a64_skip_to_ret(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == vec![sym("ret")]) {
        tail(ir)
    } else {
        xa_acr_a64_skip_to_ret(tail(ir))
    }
}

/// Drop every `msr TPIDR_EL0` from AArch64 ACR ASM IR for Android: Bionic owns TPIDR_EL0 (its TLS, errno and
/// pthread_self), and the green-context switch only needs x28 to name the incoming TC.
// local
fn xa_acr_a64_strip_tpidr(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), sym("msr-tpidr"))) {
        xa_acr_a64_strip_tpidr(tail(ir), acc)
    } else {
        xa_acr_a64_strip_tpidr(tail(ir), cons(head(ir), acc))
    }
}

/// Build the combined AArch64 ACR runtime + dirty-I/O + optional Linux epoll reactor handwritten ASM IR.
/// Emits the raw Linux svc reactor stubs ONLY when td is nil or a Linux-kernel target (zero svc on Apple); Android keeps
/// the Linux epoll stubs (io_uring / epoll_pwait2 stubbed to -ENOSYS) but never writes TPIDR_EL0.
// local
fn xa_acr_a64_full_asm_ir_for(td: Val) -> Val {
    if ((!td.is_none()) && al_truthy(&(xa_tgt_android_p(td)))) {
        xa_acr_a64_strip_tpidr(xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir_android()), None)
    } else if (td.is_none() || al_truthy(&(xa_tgt_linux_kernel_p(td)))) {
        xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir())
    } else {
        xa_acr_a64_strip_svc_apple(xa_acr_a64_switch_runtime_ir(), None)
    }
}

/// Build the default Linux AArch64 ACR handwritten ASM IR (context switch + Linux epoll svc stubs).
// local
fn xa_acr_a64_full_asm_ir() -> Val {
    xa_acr_a64_full_asm_ir_for(None)
}

/// Build the validated AArch64 ACR runtime + dirty-I/O + reactor manifest for target descriptor td (nil = Linux).
pub fn xa_acr_a64_manifest_for(a64_asm_ir: Val, td: Val) -> Val {
    let chk = xa_be_a64_check_ir_opts(a64_asm_ir, None, 0, true);
    if head(chk).is_none() {
        panic!("{}", concat("acr-compile-a64: AArch64 ASM IR check failed: ", xa_be_a64_join_errs(tail(chk))));
    } else {
        let lsr = xa_acr_a64_scan_asm_lbls(a64_asm_ir, HashMap::new(), None);
        if (!al_truthy(&(xa_acr_ok_p(lsr)))) {
            panic!("{}", tail(lsr));
        } else {
            let linux_k = (if td.is_none() { true } else { xa_tgt_linux_kernel_p(td) });
            let asm_roots = if al_truthy(&(linux_k)) {
                xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(None))
            } else {
                xa_acr_rt_asm_roots()
            };
            xa_acr_mk_manifest(
                "xa_acr_runtime_dio_reactor_par_a64",
                xa_append_fast(
                    xa_acr_rt_forms(),
                    xa_append_fast(
                        xa_acr_dio_forms(),
                        xa_append_fast(
                            xa_acr_reactor_forms(),
                            xa_append_fast(
                                xa_acr_reactor_apple_forms_for(td),
                                xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms())
                            )
                        )
                    )
                ),
                xa_append_fast(
                    xa_acr_rt_expected_sigs(),
                    xa_append_fast(
                        xa_acr_dio_expected_sigs(),
                        xa_append_fast(
                            xa_acr_reactor_expected_sigs(),
                            xa_append_fast(
                                xa_acr_reactor_apple_sigs_for(td),
                                xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
                            )
                        )
                    )
                ),
                None,
                tail(lsr),
                asm_roots,
                xa_append_fast(
                    xa_acr_rt_data_ir(),
                    xa_append_fast(
                        xa_acr_dio_data_ir(),
                        xa_append_fast(
                            xa_acr_reactor_data_ir(),
                            xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
                        )
                    )
                ),
                xa_append_fast(
                    xa_acr_rt_data_labels(),
                    xa_append_fast(
                        xa_acr_dio_data_labels(),
                        xa_append_fast(
                            xa_acr_reactor_data_labels(),
                            xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
                        )
                    )
                ),
                xa_append_fast(
                    xa_acr_rt_reloc_targets(),
                    xa_append_fast(
                        xa_acr_dio_reloc_targets(),
                        xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
                    )
                )
            )
        }
    }
}

/// Build the validated AArch64 ACR runtime + dirty-I/O + epoll reactor manifest record for Linux AArch64.
pub fn xa_acr_a64_manifest(a64_asm_ir: Val) -> Val {
    xa_acr_a64_manifest_for(a64_asm_ir, None)
}

/// Return t iff external target label lbl is a known noreturn error trap or unwind/guard exit.
// local
fn xa_acr_a64_known_trap_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (!(lbl == "rt_err_i64_msg")) {
            al_or(
                xa_acr_a64_starts_with_p(lbl, "rt_err_"),
                || al_or(
                    xa_acr_a64_starts_with_p(lbl, "rt_prim_oob"),
                    || al_or(
                        xa_acr_a64_starts_with_p(lbl, "rt_tail_guard"),
                        || (
                            (lbl == "rt_div_zero") ||
                            (
                                (lbl == "rt_fatal_str") ||
                                (
                                    (lbl == "rt_gc_oom") ||
                                    (
                                        (lbl == "rt_sb_stack_err") ||
                                        (
                                            (lbl == "rt_sb_cap_err") ||
                                            ((lbl == "rt_sandbox_fuel_err") || ((lbl == "rt_b_error") || (lbl == "rt_unwind_return")))
                                        )
                                    )
                                )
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
}

/// Update jump-table register tracking state across one non-terminating AArch64 instruction,
/// matching xa-be-a64-emit-switch-jtbl (`adr-lbl r xjtbl_*` -> `ldr-rx r r idx 1` -> `br r`).
// local
fn xa_acr_a64_step_jtbl(op: Val, ins: Val, jst: Val) -> Val {
    if al_eq(op, sym("adr-lbl")) {
        let rd = nth(1, ins);
        let lbl = nth(2, ins);
        if (stringp(lbl) && al_truthy(&(xa_acr_a64_starts_with_p(lbl, "xjtbl_")))) {
            vec![sym("base"), rd, lbl]
        } else {
            None
        }
    } else if al_eq(op, sym("ldr-rx")) {
        let rd = nth(1, ins);
        let rn = nth(2, ins);
        if (pairp(jst) && al_eq(nth(0, jst), sym("base")) && (rn == nth(1, jst))) {
            vec![sym("loaded"), rd, nth(2, jst)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Construct a raw AArch64 machine basic block record:
/// (list bid icnt poll-p tkind targ fall-p lbls-rev).
// local
fn xa_acr_a64_mk_raw(bid: Val, icnt: Val, poll_p: Val, tkind: Val, targ: Val, fall_p: Val, lbls_rev: Val) -> Val {
    vec![bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev]
}

/// Record any address-taken label operand from one non-terminating AArch64 instruction into refs.
// local
fn xa_acr_a64_add_addr_ref(op: Val, ins: Val, refs: Val) -> Val {
    if (al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")) || al_eq(op, sym("adr-ldr-x"))) {
        xa_sb_put(nth(2, ins), true, refs)
    } else if al_eq(op, sym("adr-str-x")) {
        xa_sb_put(nth(3, ins), true, refs)
    } else if (al_eq(op, sym("u64-lbl")) || al_eq(op, sym("addr"))) {
        xa_sb_put(nth(1, ins), true, refs)
    } else {
        refs
    }
}

/// Pre-scan AArch64 IR for exact cold poll stubs: (lbl .L...) (bl "rt_acr_poll_slow") (b|b-far resume-lbl).
/// Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
// local
fn xa_acr_a64_scan_cold_stubs(xs: Val, cm: Val) -> Val {
    if xs.is_none() {
        cm
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        if (pairp(ins) && al_eq(head(ins), sym("lbl")) && pairp(tail(ins))) {
            let lbl = nth(1, ins);
            if al_truthy(&(xa_sb_has_p(lbl, cm))) {
                xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, sym("bad"), cm))
            } else if (stringp(lbl) &&
                al_truthy(&(xa_acr_a64_starts_with_p(lbl, ".L"))) &&
                pairp(rest) &&
                pairp(tail(rest)) &&
                (head(rest) == vec![sym("bl"), "rt_acr_poll_slow"]) &&
                pairp(head(tail(rest))) &&
                (al_eq(head(head(tail(rest))), sym("b")) || al_eq(head(head(tail(rest))), sym("b-far"))) &&
                pairp(tail(head(tail(rest)))) &&
                al_truthy(&(xa_acr_a64_local_lbl_p(nth(1, head(tail(rest))))))) {
                xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, cons(sym("ok"), nth(1, head(tail(rest)))), cm))
            } else {
                xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, sym("bad"), cm))
            }
        } else {
            xa_acr_a64_scan_cold_stubs(rest, cm)
        }
    }
}

/// Collect address-taken AArch64 label refs in one pre-pass so cold poll stubs cannot be address-taken.
// local
fn xa_acr_a64_scan_addr_refs(xs: Val, refs: Val) -> Val {
    if xs.is_none() {
        refs
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        xa_acr_a64_scan_addr_refs(tail(xs), if al_eq(op, sym("bl")) {
            xa_sb_put(nth(1, ins), true, refs)
        } else {
            xa_acr_a64_add_addr_ref(op, ins, refs)
        })
    }
}

/// Match an exact verified AArch64 inline poll sequence starting at ins/rest:
/// (add-i12 16 28 30) (ldr-x 17 16 0) (subs-i 17 17 1) (str-x 17 16 0) (bcond|bcond-far "le" cold) (lbl resume)
/// where cold is not address-taken and resolves in cold-map to (ok . resume). Returns (cons resume tail) or nil.
// local
fn xa_acr_a64_match_inline_poll(ins: Val, rest: Val, cold_map: Val, addr_refs: Val) -> Val {
    if ((ins == vec![sym("add-i12"), 16, 28, 30]) &&
        pairp(rest) &&
        (head(rest) == vec![sym("ldr-x"), 17, 16, 0])) {
        let r1 = tail(rest);
        if (pairp(r1) &&
            (head(r1) == vec![sym("subs-i"), 17, 17, 1]) &&
            pairp(tail(r1)) &&
            (head(tail(r1)) == vec![sym("str-x"), 17, 16, 0])) {
            let r2 = tail(tail(r1));
            if (pairp(r2) && pairp(tail(r2))) {
                let bi = head(r2);
                let li = head(tail(r2));
                if (pairp(bi) &&
                    (al_eq(head(bi), sym("bcond")) || al_eq(head(bi), sym("bcond-far"))) &&
                    pairp(tail(bi)) &&
                    (nth(1, bi) == "le") &&
                    pairp(tail(tail(bi))) &&
                    pairp(li) &&
                    al_eq(head(li), sym("lbl")) &&
                    pairp(tail(li))) {
                    let cold_lbl = nth(2, bi);
                    let res_lbl = nth(1, li);
                    let st = xa_sb_get_val(cold_lbl, cold_map);
                    if ((!(al_truthy(&(xa_sb_has_p(cold_lbl, addr_refs))))) &&
                        pairp(st) &&
                        al_eq(head(st), sym("ok")) &&
                        (tail(st) == res_lbl)) {
                        cons(res_lbl, tail(tail(r2)))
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

/// Partition compiled AArch64 IR into machine basic blocks while simultaneously collecting address-taken
/// label refs in one pass, splitting immediately after every `(bl "rt_acr_poll")` or verified inline poll.
// local
fn xa_acr_a64_cfg_split(xs: Val, bid: Val, icnt: Val, jst: Val, lbls_rev: Val, lbl_map: Val, raw_acc: Val, refs: Val, cold_map: Val, addr_refs: Val) -> Val {
    if xs.is_none() {
        if ((icnt > 0) || (!lbls_rev.is_none())) {
            vec![
                reverse(cons(xa_acr_a64_mk_raw(bid, icnt, None, sym("none"), None, None, lbls_rev), raw_acc)),
                lbl_map,
                refs
            ]
        } else {
            vec![reverse(raw_acc), lbl_map, refs]
        }
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        let in_hit = if al_eq(op, sym("add-i12")) {
            xa_acr_a64_match_inline_poll(ins, rest, cold_map, addr_refs)
        } else {
            None
        };
        if (!in_hit.is_none()) {
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 5)), true, sym("poll"), None, None, lbls_rev);
            let nbid = al_wrap((bid + 1));
            let res_lbl = head(in_hit);
            xa_acr_a64_cfg_split(tail(in_hit), nbid, 0, None, vec![res_lbl], xa_sb_put(res_lbl, nbid, lbl_map), cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else if al_eq(op, sym("lbl")) {
            let lbl = nth(1, ins);
            if (icnt > 0) {
                let blk = xa_acr_a64_mk_raw(bid, icnt, None, sym("fall"), None, true, lbls_rev);
                let nbid = al_wrap((bid + 1));
                xa_acr_a64_cfg_split(rest, nbid, 0, None, vec![lbl], xa_sb_put(lbl, nbid, lbl_map), cons(blk, raw_acc), refs, cold_map, addr_refs)
            } else {
                xa_acr_a64_cfg_split(rest, bid, 0, None, cons(lbl, lbls_rev), xa_sb_put(lbl, bid, lbl_map), raw_acc, refs, cold_map, addr_refs)
            }
        } else if al_eq(op, sym("bl")) {
            let tgt = nth(1, ins);
            let nic = al_wrap((icnt + 1));
            let refs1 = xa_sb_put(nth(1, ins), true, refs);
            if (tgt == "rt_acr_poll") {
                let blk = xa_acr_a64_mk_raw(bid, nic, true, sym("poll"), None, None, lbls_rev);
                xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs1, cold_map, addr_refs)
            } else if al_truthy(&(xa_acr_a64_known_trap_p(tgt))) {
                let has_brk = (pairp(rest) && (pairp(head(rest)) && al_eq(head(head(rest)), sym("brk"))));
                let rest1 = (if al_truthy(&(has_brk)) { tail(rest) } else { rest });
                let nic1 = (if al_truthy(&(has_brk)) { al_wrap((nic + 1)) } else { nic });
                let blk = xa_acr_a64_mk_raw(bid, nic1, None, sym("trap"), tgt, None, lbls_rev);
                xa_acr_a64_cfg_split(rest1, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs1, cold_map, addr_refs)
            } else {
                xa_acr_a64_cfg_split(rest, bid, nic, None, lbls_rev, lbl_map, raw_acc, refs1, cold_map, addr_refs)
            }
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far"))) {
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jcc"), nth(2, ins), true, lbls_rev);
            xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jcc"), nth(3, ins), true, lbls_rev);
            xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) {
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jmp"), nth(1, ins), None, lbls_rev);
            xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else if al_eq(op, sym("ret")) {
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("ret"), None, None, lbls_rev);
            xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else if al_eq(op, sym("brk")) {
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("trap"), "brk", None, lbls_rev);
            xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else if al_eq(op, sym("br")) {
            let r = nth(1, ins);
            let is_jtbl = (pairp(jst) && (al_eq(nth(0, jst), sym("loaded")) && (nth(1, jst) == r)));
            let blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, (if al_truthy(&(is_jtbl)) { sym("jtbl") } else { sym("br-ind") }), (if al_truthy(&(is_jtbl)) { nth(2, jst) } else { r }), None, lbls_rev);
            xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        } else {
            xa_acr_a64_cfg_split(rest, bid, al_wrap((icnt + 1)), xa_acr_a64_step_jtbl(op, ins, jst), lbls_rev, lbl_map, raw_acc, xa_acr_a64_add_addr_ref(op, ins, refs), cold_map, addr_refs)
        }
    }
}

/// True iff any label in lbls starts with prefix pfx.
// local
fn xa_acr_a64_lbls_has_pfx_p(lbls: Val, pfx: Val) -> Val {
    if lbls.is_none() {
        None
    } else if al_truthy(&(xa_acr_a64_starts_with_p(head(lbls), pfx))) {
        true
    } else {
        xa_acr_a64_lbls_has_pfx_p(tail(lbls), pfx)
    }
}

/// Fallback scanner for jump-table trampoline blocks (xjta_* .. xjtd_*) immediately after a br block.
// local
fn xa_acr_a64_scan_local_jtbl(raw_vec: Val, i: Val, nb: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if al_truthy(&(xa_acr_a64_lbls_has_pfx_p(lbls, "xjta_"))) {
            xa_acr_a64_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, cons(i, acc))
        } else if al_truthy(&(xa_acr_a64_lbls_has_pfx_p(lbls, "xjtd_"))) {
            reverse(cons(i, acc))
        } else {
            reverse(acc)
        }
    }
}

/// Fallback scanner collecting all block IDs carrying any xjta_* or xjtd_* label in the function.
// local
fn xa_acr_a64_all_jtbl_targets(raw_vec: Val, i: Val, nb: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if (al_truthy(&(xa_acr_a64_lbls_has_pfx_p(lbls, "xjta_"))) ||
            al_truthy(&(xa_acr_a64_lbls_has_pfx_p(lbls, "xjtd_")))) {
            xa_acr_a64_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, cons(i, acc))
        } else {
            xa_acr_a64_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, acc)
        }
    }
}

/// Append block ID dst to succs if not already present.
// local
fn xa_acr_a64_add_succ(dst: Val, succs: Val) -> Val {
    if al_truthy(&(xa_air_v_in_list_p(dst, succs))) {
        succs
    } else {
        cons(dst, succs)
    }
}

/// Resolve local jump-table targets with one membership lookup per slot, keeping AArch64's edge order.
// local
fn xa_acr_a64_resolve_jtbl_lbls(lbls: Val, lbl_map: Val, fn_name: Val, seen: Val, acc: Val) -> Val {
    if lbls.is_none() {
        acc
    } else {
        let l = head(lbls);
        let bid = xa_sb_get_val(l, lbl_map);
        if bid.is_none() {
            panic!("{}", xa_cat4("acr-cfg-a64: jump table target not local in ", fn_name, ": ", l.to_string()));
        } else if al_truthy(&(xa_sb_has_p(bid, seen))) {
            xa_acr_a64_resolve_jtbl_lbls(tail(lbls), lbl_map, fn_name, seen, acc)
        } else {
            xa_acr_a64_resolve_jtbl_lbls(tail(lbls), lbl_map, fn_name, xa_sb_put(bid, true, seen), cons(bid, acc))
        }
    }
}

/// Resolve raw AArch64 machine blocks into (list icnt-vec succs-vec ext-vec) for the poll-free CFG.
// local
fn xa_acr_a64_cfg_resolve(raw_vec: Val, i: Val, nb: Val, lbl_map: Val, jtbl_map: Val, fn_name: Val, ic_acc: Val, sc_acc: Val, ex_acc: Val) -> Val {
    if (i >= nb) {
        vec![
            xa_air_list_to_vec(reverse(ic_acc)),
            xa_air_list_to_vec(reverse(sc_acc)),
            xa_air_list_to_vec(reverse(ex_acc))
        ]
    } else {
        let rb = al_at(raw_vec, i);
        let icnt = nth(1, rb);
        let poll_p = nth(2, rb);
        let tkind = nth(3, rb);
        let targ = nth(4, rb);
        let fall_p = nth(5, rb);
        let succs0 = (if (al_truthy(&(fall_p)) && (al_wrap((i + 1)) < nb)) { vec![al_wrap((i + 1))] } else { None });
        let res = (if al_truthy(&(poll_p)) { cons(None, None) } else { (if (al_eq(tkind, sym("ret")) || al_eq(tkind, sym("trap")) || al_eq(tkind, sym("none"))) { cons(None, None) } else { (if al_eq(tkind, sym("fall")) { cons(succs0, None) } else { (if al_eq(tkind, sym("jcc")) { {
            let hit = xa_sb_get(targ, lbl_map);
            if (!hit.is_none()) {
                cons(xa_acr_a64_add_succ(tail(hit), succs0), None)
            } else if al_truthy(&(xa_acr_a64_known_trap_p(targ))) {
                cons(succs0, None)
            } else {
                panic!("{}", xa_cat4("acr-cfg-a64: unresolved cond branch in ", fn_name, " -> ", targ.to_string()));
            }
        } } else { (if al_eq(tkind, sym("jmp")) { {
            let hit = xa_sb_get(targ, lbl_map);
            if (!hit.is_none()) {
                cons(vec![tail(hit)], None)
            } else if al_truthy(&(xa_acr_a64_known_trap_p(targ))) {
                cons(None, None)
            } else {
                cons(None, targ)
            }
        } } else { (if al_eq(tkind, sym("jtbl")) { {
            let jhit = (if jtbl_map.is_none() { None } else { xa_sb_get(targ, jtbl_map) });
            if (!jhit.is_none()) {
                let ts = xa_acr_a64_resolve_jtbl_lbls(tail(jhit), lbl_map, fn_name, None, None);
                if ts.is_none() {
                    panic!("{}", concat("acr-cfg-a64: empty jump table in ", fn_name));
                } else {
                    cons(ts, None)
                }
            } else if (!jtbl_map.is_none()) {
                panic!("{}", xa_cat4("acr-cfg-a64: jump table ", targ.to_string(), " missing from .data metadata in ", fn_name));
            } else {
                let t1 = xa_acr_a64_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, None);
                let ts = (if t1.is_none() { xa_acr_a64_all_jtbl_targets(raw_vec, 0, nb, None) } else { t1 });
                if ts.is_none() {
                    panic!("{}", concat("acr-cfg-a64: unresolved jump table in ", fn_name));
                } else {
                    cons(ts, None)
                }
            }
        } } else { (if al_eq(tkind, sym("br-ind")) { cons(None, "indirect:br") } else { panic!("{}", concat("acr-cfg-a64: unexpected terminator in ", fn_name)) }) }) }) }) }) }) });
        xa_acr_a64_cfg_resolve(raw_vec, al_wrap((i + 1)), nb, lbl_map, jtbl_map, fn_name, cons(icnt, ic_acc), cons(head(res), sc_acc), cons(tail(res), ex_acc))
    }
}

/// True iff an AArch64 label is function-local: a number or a ".L" string (as xa-be-a64-peep-local-lbl-p);
/// any other string label is global and can be entered from outside the function.
// local
fn xa_acr_a64_local_lbl_p(lbl: Val) -> Val {
    (if numberp(lbl) { true } else { xa_acr_a64_starts_with_p(lbl, ".L") })
}

/// True iff a block's labels include a global entry label other than a jump-table target (xjta_/xjtd_ trampolines and
/// xjtb_ direct targets), which is entered only through a jtbl edge.
// local
fn xa_acr_a64_lbls_global_p(lbls: Val) -> Val {
    if lbls.is_none() {
        None
    } else if ((!al_truthy(&(xa_acr_a64_local_lbl_p(head(lbls))))) &&
        (!(al_truthy(&(xa_acr_a64_starts_with_p(head(lbls), "xjta_"))))) &&
        (!(al_truthy(&(xa_acr_a64_starts_with_p(head(lbls), "xjtd_"))))) &&
        (!(al_truthy(&(xa_acr_a64_starts_with_p(head(lbls), "xjtb_")))))) {
        true
    } else {
        xa_acr_a64_lbls_global_p(tail(lbls))
    }
}

/// True iff any label in lbls is in the address-taken label set refs.
// local
fn xa_acr_a64_lbls_in_refs_p(lbls: Val, refs: Val) -> Val {
    if lbls.is_none() {
        None
    } else if al_truthy(&(xa_sb_has_p(head(lbls), refs))) {
        true
    } else {
        xa_acr_a64_lbls_in_refs_p(tail(lbls), refs)
    }
}

/// Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
/// address-taken label, regardless of incoming edges (an edge from a dead block or a polled path never shields a
/// landing pad that runtime unwind enters directly). An unreferenced local label never executes: not a root.
// local
fn xa_acr_a64_collect_roots(raw_vec: Val, i: Val, nb: Val, refs: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let lbls = nth(6, al_at(raw_vec, i));
        if ((i == 0) ||
            al_truthy(&(xa_acr_a64_lbls_global_p(lbls))) ||
            al_truthy(&(xa_acr_a64_lbls_in_refs_p(lbls, refs)))) {
            xa_acr_a64_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, cons(i, acc))
        } else {
            xa_acr_a64_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, acc)
        }
    }
}

/// Reject any path from an entry root to an external tail-jump without an intervening rt_acr_poll.
// local
fn xa_acr_a64_check_entry_tail(stk: Val, seen: Val, succs_v: Val, ext_v: Val, fn_name: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let u = head(stk);
        let rest = tail(stk);
        if al_truthy(&(xa_sb_has_p(u, seen))) {
            xa_acr_a64_check_entry_tail(rest, seen, succs_v, ext_v, fn_name)
        } else {
            let ext = al_at(ext_v, u);
            if (!ext.is_none()) {
                panic!("{}", xa_cat4("acr-cfg-a64: unpolled external tail-jump in ", fn_name, " -> ", ext.to_string()));
            } else {
                xa_acr_a64_check_entry_tail(xa_append_fast(al_at(succs_v, u), rest), xa_sb_put(u, true, seen), succs_v, ext_v, fn_name)
            }
        }
    }
}

/// Verify post-RA AArch64 machine CFG of one user function using optional jump-table map jtbl-map:
/// reject any poll-free cycle or unpolled external tail-jump, returning (cons t max-nonpoll-insts).
pub fn xa_acr_verify_post_ra_cfg_a64_opts(fn_name: Val, ir_list: Val, jtbl_map: Val) -> Val {
    if ir_list.is_none() {
        panic!("{}", concat("acr-cfg-a64: empty IR for ", fn_name));
    } else {
        let cold_map = xa_acr_a64_scan_cold_stubs(ir_list, HashMap::new());
        let addr_refs0 = xa_acr_a64_scan_addr_refs(ir_list, HashMap::new());
        let sr = xa_acr_a64_cfg_split(ir_list, 0, 0, None, None, HashMap::new(), None, HashMap::new(), cold_map, addr_refs0);
        let raw_blks = nth(0, sr);
        let lbl_map = nth(1, sr);
        let addr_refs = nth(2, sr);
        let raw_vec = xa_air_list_to_vec(raw_blks);
        let nb = raw_vec.len();
        if (nb <= 0) {
            panic!("{}", concat("acr-cfg-a64: no machine blocks for ", fn_name));
        } else {
            let rr = xa_acr_a64_cfg_resolve(raw_vec, 0, nb, lbl_map, jtbl_map, fn_name, None, None, None);
            let icnt_v = nth(0, rr);
            let succs_v = nth(1, rr);
            let ext_v = nth(2, rr);
            let roots = xa_acr_a64_collect_roots(raw_vec, 0, nb, addr_refs, None);
            let _e = xa_acr_a64_check_entry_tail(roots, HashMap::new(), succs_v, ext_v, fn_name);
            let mx = xa_acr_cfg_all_paths(
                0,
                nb,
                None,
                0,
                icnt_v,
                succs_v,
                fn_name,
                "acr-cfg-a64: poll-free cycle detected in "
            );
            if (mx > 100000) {
                panic!("{}", xa_cat4("acr-cfg-a64: straight-line non-poll bound exceeded in ", fn_name, " max=", mx.to_string()));
            } else {
                cons(true, mx)
            }
        }
    }
}

/// Verify post-RA AArch64 machine CFG of one user function without an external jump-table map.
pub fn xa_acr_verify_post_ra_cfg_a64(fn_name: Val, ir_list: Val) -> Val {
    xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir_list, None)
}

/// Returns t when v is an exact integer (not an f64 float, NaN, or non-number).
// local
fn xa_acr_a64_int_p(v: Val) -> Val {
    (numberp(v) && (!f64p(v)))
}

/// Conservative upper bound on the stack bytes one compiled AArch64 function claims below its entry sp:
/// stp-pre to sp, sub-i/sub-i12 from sp. Fails closed on unresolvable SP decrements (sub-ext/sub-r/subs-*)
/// or malformed/non-integer/out-of-range immediates or >1 GiB frame accumulation so no entry can bypass the guard page.
// local
fn xa_acr_a64_user_frame_bytes(ir_list: Val, acc: Val) -> Val {
    if ir_list.is_none() {
        acc
    } else {
        let ins = head(ir_list);
        let op = (if pairp(ins) { head(ins) } else { None });
        let add = (if (al_eq(op, sym("stp-pre")) && (nth(3, ins) == 31)) { {
            let imm = nth(4, ins);
            if ((!al_truthy(&(xa_acr_a64_int_p(imm)))) || (imm < -64) || (imm > 63)) {
                panic!("{}", "acr-compile-a64: malformed stp-pre sp immediate");
            } else if (imm < 0) {
                ((0 - imm) * 8)
            } else {
                0
            }
        } } else { (if (al_eq(op, sym("sub-i")) && (nth(1, ins) == 31)) { {
            let imm = nth(3, ins);
            if ((!(nth(2, ins) == 31)) || (!al_truthy(&(xa_acr_a64_int_p(imm)))) || (imm < 0) || (imm > 4095)) {
                panic!("{}", "acr-compile-a64: malformed sub-i sp immediate");
            } else {
                imm
            }
        } } else { (if (al_eq(op, sym("sub-i12")) && (nth(1, ins) == 31)) { {
            let pg = nth(3, ins);
            if ((!(nth(2, ins) == 31)) || (!al_truthy(&(xa_acr_a64_int_p(pg)))) || (pg < 0) || (pg > 4095)) {
                panic!("{}", "acr-compile-a64: malformed sub-i12 sp immediate");
            } else {
                (pg * 4096)
            }
        } } else { (if ((al_eq(op, sym("sub-ext")) ||
                al_eq(op, sym("add-ext")) ||
                al_eq(op, sym("sub-r")) ||
                al_eq(op, sym("subs-i")) ||
                al_eq(op, sym("subs-i12"))) &&
            (nth(1, ins) == 31)) { panic!("{}", concat("acr-compile-a64: unresolvable dynamic sp update: ", op.to_string())) } else { 0 }) }) }) });
        let next = (acc + add);
        if (next > 1073741824) {
            panic!("{}", "acr-compile-a64: frame stack claim exceeds 1 GiB limit");
        } else {
            xa_acr_a64_user_frame_bytes(tail(ir_list), next)
        }
    }
}

/// Larger of the running maximum frame claim mf and the claim of one compiled AArch64 function IR.
// local
fn xa_acr_a64_max_frame(mf: Val, ir_list: Val) -> Val {
    let fb = xa_acr_a64_user_frame_bytes(ir_list, 16);
    if (fb > mf) {
        fb
    } else {
        mf
    }
}

/// Rewrite normalized ACR .data so the quad after (label "acr_max_frame") holds mf; fails closed
/// when the label or its quad is missing (the runtime would otherwise size the guard for a 0 frame).
// local
fn xa_acr_a64_patch_max_frame(xs: Val, mf: Val, acc: Val) -> Val {
    if xs.is_none() {
        panic!("{}", "acr-compile-a64: acr_max_frame missing from the ACR runtime .data");
    } else if (pairp(head(xs)) && (head(head(xs)) == 0) && (nth(1, head(xs)) == "acr_max_frame")) {
        if (pairp(tail(xs)) && pairp(head(tail(xs))) && (head(head(tail(xs))) == 46)) {
            xa_append_fast(reverse(acc), cons(head(xs), cons(vec![46, mf], tail(tail(xs)))))
        } else {
            panic!("{}", "acr-compile-a64: acr_max_frame is not followed by a quad");
        }
    } else {
        xa_acr_a64_patch_max_frame(tail(xs), mf, cons(head(xs), acc))
    }
}

/// Walk newly prepended cmod data entries (from cur down to stop-tail) and map each xjtbl_* label
/// to its list of target label strings for exact post-RA AArch64 jump-table CFG verification.
// local
fn xa_acr_a64_extract_jtbls(cur: Val, stop_tail: Val, tgts: Val, acc: Val) -> Val {
    if (cur.is_none() || al_eq(cur, stop_tail)) {
        acc
    } else {
        let it = head(cur);
        let op = (if pairp(it) { head(it) } else { -1 });
        if (op == 47) {
            xa_acr_a64_extract_jtbls(tail(cur), stop_tail, cons(nth(1, it), tgts), acc)
        } else if ((op == 0) &&
            stringp(nth(1, it)) &&
            al_truthy(&(xa_acr_a64_starts_with_p(nth(1, it), "xjtbl_")))) {
            xa_acr_a64_extract_jtbls(tail(cur), stop_tail, None, xa_sb_put(nth(1, it), tgts, acc))
        } else {
            xa_acr_a64_extract_jtbls(tail(cur), stop_tail, None, acc)
        }
    }
}

/// Run post-RA AArch64 preemption CFG verification on one compiled user function when preempt-p is truthy.
// local
fn xa_acr_a64_verify_user_ir(fname: Val, ir_list: Val, jtbl_map: Val, preempt_p: Val) -> Val {
    if preempt_p.is_none() {
        true
    } else {
        let vr = xa_acr_verify_post_ra_cfg_a64_opts(fname, ir_list, jtbl_map);
        if (pairp(vr) && al_truthy(&(head(vr)))) {
            true
        } else {
            panic!("{}", concat("acr-compile-a64: post-RA AArch64 CFG verification failed in ", fname));
        }
    }
}

/// Compile a list of user AIR-L functions to AArch64 IR via stock xa-be-a64-compile-fn-with-tgt-sv,
/// verify post-RA CFG when preempt-p is truthy, track the max frame size, and stream into one chunk.
// local
fn xa_acr_a64_compile_user_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, preempt_p: Val, target: Val, sst: Val, mf: Val, sv_m: Val) -> Val {
    if funcs.is_none() {
        vec![xa_be_a64_stream_finish_chunk(sst), cmod, mf]
    } else {
        let afn = head(funcs);
        let fname = xa_air_fn_name(afn);
        let old_data = xa_cmod_xcmdata(cmod);
        let res = xa_be_a64_compile_fn_with_tgt_sv(afn, fn_lbl_map, data_map, cmod, None, None, target, sv_m);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list0 = nth(0, payload);
            let ir_list = (if al_truthy(&(preempt_p)) { xa_acr_inline_poll_a64(ir_list0, fname) } else { ir_list0 });
            let new_cmod = nth(1, payload);
            let jtbl_map = if al_truthy(&(preempt_p)) {
                xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new())
            } else {
                None
            };
            xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p);
            xa_acr_a64_compile_user_loop(tail(funcs), fn_lbl_map, data_map, xa_be_a64_cmod_reset_code(new_cmod), preempt_p, target, xa_be_a64_stream_add_fn_ir(xa_be_a64_qs_guard_fn_ir(ir_list, new_cmod, cmod), 0, sst), xa_acr_a64_max_frame(mf, ir_list), sv_m)
        }
    }
}

/// Parallel AArch64 ACR user codegen worker: compiles, post-RA verifies, tracks max frame, and packs one chunk.
pub fn xa_acr_a64_par_compile_user_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let cmod = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let preempt_p = nth(5, task);
    let sv_m = nth(6, task);
    let m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
    let r = xa_acr_a64_compile_user_loop(chunk_funcs, fn_lbl_map, data_map, m0, preempt_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), 0, sv_m);
    xa_air_ok(r)
}

/// Fold the maximum frame byte claim across all parallel AArch64 worker chunk results.
// local
fn xa_acr_a64_fold_chunk_mf(res_vec: Val, i: Val, n: Val, mf: Val) -> Val {
    if (i >= n) {
        mf
    } else {
        let cr = al_at(res_vec, i);
        if al_truthy(&(xa_air_err_p(cr))) {
            panic!("{}", tail(cr));
        } else {
            let cmf = nth(2, tail(cr));
            xa_acr_a64_fold_chunk_mf(res_vec, al_wrap((i + 1)), n, (if (cmf > mf) { cmf } else { mf }))
        }
    }
}

/// Compile a possibly empty list of user AIR-L functions into (list chunks cmod max-frame-bytes),
/// parallelizing across pmap-vec workers when >= 16 functions exist.
// local
fn xa_acr_a64_compile_user_chunks(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, preempt_p: Val, target: Val, mf: Val, sv_m: Val) -> Val {
    if funcs.is_none() {
        vec![None, cmod, mf]
    } else {
        let nfuncs = xa_list_len(funcs);
        if ((nfuncs >= 16) && xa_cmod_sandbox_p(cmod).is_none()) {
            let nworkers = (if (nfuncs >= 24) { 8 } else { 4 });
            let cmodw = xa_air_strip_cmod_worker(cmod, xa_cmod_xcmprof(cmod));
            let id0 = xa_cmod_xcmid(cmod);
            let id_step = 10000000;
            let tasks = xa_air_split_chunks_rr(funcs, nworkers, id0, id_step, cmodw, fn_lbl_map, data_map, preempt_p, sv_m);
            let res_vec = pmap_vec(xa_acr_a64_par_compile_user_chunk, tasks);
            let mf1 = xa_acr_a64_fold_chunk_mf(res_vec, 0, nworkers, mf);
            let new_id = (id0 + ((nworkers + 1) * id_step));
            let mres = xa_be_a64_par_merge_packed_res(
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
            );
            if al_truthy(&(xa_air_err_p(mres))) {
                panic!("{}", tail(mres));
            } else {
                let pl = tail(mres);
                vec![nth(0, pl), nth(1, pl), mf1]
            }
        } else {
            let r = xa_acr_a64_compile_user_loop(funcs, fn_lbl_map, data_map, cmod, preempt_p, target, xa_be_a64_stream_new(0, None), mf, sv_m);
            vec![vec![nth(0, r)], nth(1, r), nth(2, r)]
        }
    }
}

/// Route AArch64 rt_gc_entry's bl from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
// local
fn xa_acr_a64_gc_run_gate(ir: Val, seen: Val, acc: Val) -> Val {
    if ir.is_none() {
        if al_truthy(&(seen)) {
            reverse(acc)
        } else {
            panic!("{}", "acr-compile-a64: rt_gc_entry bl to rt_gc_run missing");
        }
    } else if (head(ir) == vec![sym("bl"), "rt_gc_run"]) {
        xa_acr_a64_gc_run_gate(tail(ir), true, cons(vec![sym("bl"), "rt_acr_gc_run"], acc))
    } else {
        xa_acr_a64_gc_run_gate(tail(ir), seen, cons(head(ir), acc))
    }
}

/// Compile user Alien forms with the bundled ACR green-actor runtime into a packed Linux AArch64
/// static ELF64 binary. Runs the shared ACR front half (stage 1 + audit/rewrite/preempt pass), validates
/// the AArch64 ACR manifest + ASM IR, live-lowers only reachable optional Alien-S v2 routines for "aarch64",
/// verifies AIR + ASM call signatures + post-RA AArch64 CFG, tree-shakes stock AArch64 RT, and links packed ELF64.
/// caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-a64-link` capture.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_user_forms_a64(forms: Val, o2_p: Val, preempt_p: Val, caps_str: Val, contracts: Val, dbg: Val) -> Val {
    let fr = xa_acr_front_opts(
        forms,
        o2_p,
        preempt_p,
        "acr-compile-a64: JIT-host compilation is not supported by the ACR runtime",
        caps_str,
        contracts,
        dbg
    );
    let top_fn = nth(0, fr);
    let fn_lbl_map0 = nth(1, fr);
    let cmod0b = nth(2, fr);
    let data_map = nth(3, fr);
    let lmod1 = nth(4, fr);
    let bclo_refs1 = nth(5, fr);
    let fn_lbl_map = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map0))));
    let a64_asm_ir = xa_acr_a64_full_asm_ir();
    let man = xa_acr_a64_manifest(a64_asm_ir);
    let manifest = xa_acr_prepare_manifest(man);
    let stock_raw = tail(manifest);
    let vr = head(manifest);
    if (!al_truthy(&(xa_acr_ok_p(vr)))) {
        panic!("{}", tail(vr));
    } else if (!xa_acr_man_bridge_map(man).is_none()) {
        panic!("{}", "acr-compile-a64: unexpected bridge-map in bundled AArch64 ACR runtime manifest");
    } else {
        let vv = tail(vr);
        let opt_data = nth(0, vv);
        let opt_rforms0 = nth(1, vv);
        let opt_sigs = nth(2, vv);
        let opt_lbls = nth(3, vv);
        let data_norm0 = nth(5, vv);
        let user_lfuncs = xa_air_mod_funcs(lmod1);
        let u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None);
        let has_st_put = xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs0);
        let has_st_take = xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs0);
        let opt_user_refs0 = xa_acr_add_stash_opt_refs(
            u_refs0,
            (if bclo_refs1.is_none() { u_refs0 } else { xa_rev_prepend(bclo_refs1, u_refs0) })
        );
        let opt_user_refs1 = cons("rt_acr_gc_run", opt_user_refs0);
        let opt_user_refs = if al_truthy(&(preempt_p)) {
            cons("rt_acr_poll_slow", opt_user_refs1)
        } else {
            opt_user_refs1
        };
        let asm_opt_refs = xa_acr_scan_a64_asm_refs(a64_asm_ir, None);
        let shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, "aarch64");
        let opt_rforms = nth(0, shaken);
        let data_norm = nth(1, shaken);
        let merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw));
        let merged_lbls = xa_acr_merge_map(opt_lbls, nth(3, stock_raw));
        let opt_fns0 = xa_air_rt_lower_routines(opt_rforms, nth(3, shaken), merged_sigs);
        let opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
        let _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
        let opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, vec!["privileged"]);
        let ver = xa_acr_verify_mod_par(opt_lmod, true);
        if (nth(0, ver)).is_none() {
            panic!("{}", concat("acr-compile-a64: optional AIR verification failed: ", xa_be_a64_join_errs(nth(1, ver))));
        } else {
            let cmod0p = xa_be_a64_cmod_with_dotprod(
                xa_be_a64_cmod_with_lse(
                    xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b),
                    xa_be_a64_cli_lse_p()
                ),
                xa_be_a64_cli_dotprod_p()
            );
            let f_sp = xa_air_split_top_fn(user_lfuncs, top_fn, xa_cmod_xcmfuns(cmod0p), None, None);
            let ra_tgt = xa_air_ra_target_a64();
            let sv_m = xa_be_a64_compute_sv_lbls(user_lfuncs, fn_lbl_map);
            let u_pr = xa_acr_a64_compile_user_chunks(head(f_sp), fn_lbl_map, data_map, cmod0p, preempt_p, ra_tgt, 0, sv_m);
            let u_chunks = nth(0, u_pr);
            let cmod0c1 = nth(1, u_pr);
            let t_pr = xa_acr_a64_compile_user_chunks(tail(f_sp), fn_lbl_map, data_map, cmod0c1, preempt_p, ra_tgt, nth(2, u_pr), sv_m);
            let top_chunks = nth(0, t_pr);
            let cmod0c = nth(1, t_pr);
            let mf = nth(2, t_pr);
            let bclo_tbl = xa_air_rt_bclo_table();
            let bclo_refs2 = xa_be_a64_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c));
            let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, None);
            let u_refs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0), None);
            let asm_refs = xa_acr_rt_stock_asm_refs();
            let u_refs = (if asm_refs.is_none() { u_refs1 } else { xa_append_fast(asm_refs, u_refs1) });
            let extra_roots = xa_append_fast(u_refs, xa_be_a64_extra_roots(cmod0c, bclo_flbls, None));
            let rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts("aarch64", None, extra_roots, None);
            let rt_mod = head(rt_pr);
            let rt_fn_lbl_map = tail(rt_pr);
            let bclo_refs3 = xa_be_a64_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c));
            let rt_mod_data = xa_air_mod_data(rt_mod);
            let rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, HashMap::new());
            let cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
            let rt_res = xa_be_a64_compile_mod_packed_par(xa_air_mod_funcs(rt_mod), rt_fn_lbl_map, rt_dm, cmod0r, None, None);
            let rt_pl = (if al_truthy(&(xa_air_err_p(rt_res))) { panic!("{}", tail(rt_res)) } else { tail(rt_res) });
            let rt_chunks = nth(0, rt_pl);
            let cmod1 = xa_be_a64_cmod_reset_code(nth(1, rt_pl));
            let opt_dm = xa_be_a64_build_data_map_loop(opt_data, HashMap::new());
            let cmod1p = xa_air_preintern_data_loop(opt_data, cmod1);
            let opt_res = xa_be_a64_compile_mod_packed_par(opt_fns, merged_lbls, opt_dm, cmod1p, None, None);
            let opt_pl = (if al_truthy(&(xa_air_err_p(opt_res))) { panic!("{}", tail(opt_res)) } else { tail(opt_res) });
            let opt_chunks = nth(0, opt_pl);
            let cmod2 = xa_be_a64_cmod_reset_code(nth(1, opt_pl));
            let st_a64_0 = if al_truthy(&(has_st_put)) {
                vec![vec![sym("lbl"), "rt_b_recv_stash_put"], vec![sym("b"), "rt_acr_recv_stash_put"]]
            } else {
                None
            };
            let st_a64 = if al_truthy(&(has_st_take)) {
                xa_append_fast(
                    st_a64_0,
                    vec![vec![sym("lbl"), "rt_b_recv_stash_take"], vec![sym("b"), "rt_acr_recv_stash_take"]]
                )
            } else {
                st_a64_0
            };
            let asm_chunk = xa_be_a64_stream_finish_chunk(
                xa_be_a64_stream_add_fn_ir(
                    xa_append_fast(st_a64, xa_acr_shake_asm(a64_asm_ir, sym("lbl"), shaken)),
                    0,
                    xa_be_a64_stream_new(0, None)
                )
            );
            let ipr = xa_be_a64_init_program_ir(cmod2, top_fn, fn_lbl_map);
            let modf = head(ipr);
            let init_ir = tail(ipr);
            let bclo_refs_f = xa_be_a64_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(None, modf));
            let jit_stubs = xa_be_a64_unused_jit_cli_stubs(rt_mod);
            let pfx_ir = xa_append_fast(xa_acr_a64_gc_run_gate(xa_be_a64_trampoline_ir(), None, None), jit_stubs);
            let pfx_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(pfx_ir, 0, xa_be_a64_stream_new(0, None)));
            let init_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(init_ir, 0, xa_be_a64_stream_new(0, None)));
            let code_chunks = cons(
                pfx_chunk,
                xa_append_fast(
                    rt_chunks,
                    xa_append_fast(opt_chunks, cons(asm_chunk, xa_append_fast(u_chunks, cons(init_chunk, top_chunks))))
                )
            );
            let rt_data = xa_be_a64_rt_data_for_opts(bclo_refs_f, None);
            let data_split = xa_acr_uring_split_data(data_norm);
            let acr_data = cons(
                vec![sym("align8")],
                xa_be_a64_x86data_to_a64_loop(xa_acr_a64_patch_max_frame(head(data_split), mf, None), None)
            );
            let udata = xa_be_a64_x86data_to_a64_loop(xa_append_fast(xa_build_user_data(modf), tail(data_split)), None);
            xa_dwarf_a64_link(modf, code_chunks, rt_data, xa_append_fast(acr_data, udata), None)
        }
    }
}

/// Compile user Alien forms with the preemptive AArch64 ACR runtime at -O1 into a packed ELF64.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_elf_packed(forms: Val) -> Val {
    xa_acr_compile_user_forms_a64(forms, None, true, "all", None, None)
}

/// Compile user Alien forms with the preemptive AArch64 ACR runtime at -O2 into a packed ELF64.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_elf_o2_packed(forms: Val) -> Val {
    xa_acr_compile_user_forms_a64(forms, true, true, "all", None, None)
}

/// Compile user Alien forms with the cooperative (no-preempt ablation) AArch64 ACR runtime at -O1.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_elf_coop_packed(forms: Val) -> Val {
    xa_acr_compile_user_forms_a64(forms, None, None, "all", None, None)
}

/// Options entry of the AArch64 ACR ELF build, with the arguments of `xa-acr-compile-elf-opts`; `-g` flags the module
/// `:dbg` as the stock AArch64 `-g` build does and returns the ELF bytes with DWARF 4, AArch64 CFI and `.symtab`.
// !caps: (!jit !io !fs-ro !try)
pub fn xa_acr_compile_a64_elf_opts(forms: Val, o2_p: Val, preempt_p: Val, rt_qos_p: Val, caps_str: Val, contracts: Val, dbg: Val) -> Val {
    let r = xa_acr_compile_user_forms_a64((if al_truthy(&(rt_qos_p)) { xa_acr_rt_qos_stamp_forms(forms) } else { forms }), o2_p, preempt_p, (if stringp(caps_str) { caps_str } else { "all" }), contracts, (!dbg.is_none()));
    if dbg.is_none() {
        r
    } else if (vecp(r) && al_eq(al_at(r, 0), sym("xa-dwarf-capture"))) {
        xa_dwarf_elf_from_capture(r, dbg, true)
    } else {
        panic!("{}", "-g: internal error: the ACR AArch64 pipeline dropped the debug-info request");
    }
}

/// Assert that xa-acr-verify-post-ra-cfg-a64 rejects a mutant AArch64 IR list fail-closed.
// local
// !caps: !try
fn xa_acr_a64_st_expect_cfg_err(label: Val, fn_name: Val, ir: Val) -> Val {
    let r = xa_try(
        (|| {
            xa_acr_verify_post_ra_cfg_a64(fn_name, ir)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        panic!("{}", concat("acr-a64-selftest: expected CFG reject for ", label, ", but passed"));
    } else {
        true
    }
}

/// Like xa-acr-a64-st-expect-cfg-err, verifying with the exact jump-table map jm and requiring an acr-cfg-a64 reject
/// whose message contains needle.
// local
// !caps: !try
fn xa_acr_a64_st_expect_cfg_err_jt(label: Val, fn_name: Val, ir: Val, jm: Val, needle: Val) -> Val {
    let r = xa_try(
        (|| {
            xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir, jm)
        })
    );
    if (al_eq(al_at(r, 0), sym("err")) &&
        al_truthy(&(xa_acr_a64_starts_with_p(al_at(r, 1), "acr-cfg-a64:"))) &&
        (string_find(al_at(r, 1), needle, 0) >= 0)) {
        true
    } else {
        panic!("{}", concat("acr-a64-selftest: expected CFG reject containing \"", needle, "\" for ", label, ": ", format_sexp(r)));
    }
}

/// Lower optional ACR routines for target td and verify AIR together with PAL routines when td uses PAL syscall bridges.
// local
fn xa_acr_a64_lower_and_verify_opt(man: Val, opt_data: Val, opt_rforms: Val, merged_sigs: Val, td: Val) -> Val {
    let opt_fns0 = xa_air_rt_lower_routines(opt_rforms, td, merged_sigs);
    let pal_fns = if al_truthy(&(xa_air_rt_target_pal_sys_p(td))) {
        xa_air_rt_lower_routines(xa_air_rt_pal_routines(), td, merged_sigs)
    } else {
        None
    };
    let all_fns = xa_air_l_fix_effects_opts(xa_append_fast(opt_fns0, pal_fns), true);
    let opt_fns = xa_acr_a64_take_n(all_fns, xa_list_len(opt_fns0), None);
    let _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
    let vdata = if al_truthy(&(xa_air_rt_target_pal_sys_p(td))) {
        xa_append_fast(
            opt_data,
            head(xa_air_rt_split_mod_items(
                xa_append_fast(xa_air_rt_pal_data(), xa_append_fast(xa_air_rt_w1s_data(), xa_air_rt_w2s_data())),
                None,
                None
            ))
        )
    } else {
        opt_data
    };
    let vmod = xa_air_mk_mod(xa_acr_man_name(man), vdata, all_fns, vec!["privileged"]);
    let ver = xa_air_verify_mod_opts(vmod, true);
    if (nth(0, ver)).is_none() {
        panic!("{}", concat("acr-compile-a64: optional AIR verification failed: ", xa_be_a64_join_errs(nth(1, ver))));
    } else {
        cons(opt_fns, xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, vec!["privileged"]))
    }
}

/// Return the first n elements of xs tail-recursively.
// local
fn xa_acr_a64_take_n(xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        reverse(acc)
    } else {
        xa_acr_a64_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Compile user AIR-L functions to AArch64 IR lists for an ACR object, verifying the post-RA preemption CFG
/// when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
// local
fn xa_acr_a64_obj_compile_user(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, preempt_p: Val, ra_tgt: Val, sv_m: Val, irs: Val, mf: Val) -> Val {
    if funcs.is_none() {
        vec![cmod, irs, mf]
    } else {
        let afn = head(funcs);
        let fname = xa_air_fn_name(afn);
        let old_data = xa_cmod_xcmdata(cmod);
        let res = xa_be_a64_compile_fn_with_tgt_sv(afn, fn_lbl_map, data_map, cmod, None, None, ra_tgt, sv_m);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list0 = nth(0, payload);
            let ir_list = (if al_truthy(&(preempt_p)) { xa_acr_inline_poll_a64(ir_list0, fname) } else { ir_list0 });
            let new_cmod = nth(1, payload);
            let jtbl_map = if al_truthy(&(preempt_p)) {
                xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new())
            } else {
                None
            };
            xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p);
            xa_acr_a64_obj_compile_user(tail(funcs), fn_lbl_map, data_map, xa_be_a64_cmod_reset_code(new_cmod), preempt_p, ra_tgt, sv_m, cons(ir_list, irs), xa_acr_a64_max_frame(mf, ir_list))
        }
    }
}

/// Point the AArch64 `<pfx>alien_lib_shutdown` lifecycle wrapper at rt_acr_lib_shutdown when gate-p (every ACR library),
/// which stops and joins every ACR thread before the stock teardown (or fails closed with -1).
pub fn xa_acr_lib_shutdown_gate_a64(gate_p: Val, ir: Val, acc: Val) -> Val {
    if (!al_truthy(&(gate_p))) {
        ir
    } else if ir.is_none() {
        reverse(acc)
    } else if (head(ir) == vec![sym("b"), "rt_lib_shutdown"]) {
        xa_acr_lib_shutdown_gate_a64(gate_p, tail(ir), cons(vec![sym("b"), "rt_acr_lib_shutdown"], acc))
    } else {
        xa_acr_lib_shutdown_gate_a64(gate_p, tail(ir), cons(head(ir), acc))
    }
}

/// Validate and resolve a target descriptor for AArch64 ACR .o emission, rejecting unknown and non-AArch64 targets.
pub fn xa_acr_a64_check_obj_target(td: Val) -> Val {
    let td1 = (if stringp(td) { xa_tgt_lookup(td) } else { td });
    if td1.is_none() {
        panic!("{}", concat("acr-compile-a64-obj: unknown target: ", td.to_string()));
    } else if (!(xa_tgt_isa(td1) == "aarch64")) {
        panic!("{}", concat("acr-compile-a64-obj: not an AArch64 target: ", td.to_string()));
    } else if (!(al_truthy(&(xa_tgt_apple_p(td1))) ||
        al_truthy(&(xa_tgt_linux_p(td1))) ||
        al_truthy(&(xa_tgt_android_p(td1))))) {
        panic!("{}", concat("acr-compile-a64-obj: ACR is not supported on target ", xa_tgt_name(td1), " (supported AArch64 ACR targets: aarch64-linux, aarch64-linux-android, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
    } else {
        td1
    }
}

/// Compile user Alien forms with the AArch64 ACR runtime into a relocatable .o (Mach-O on Apple with the kqueue
/// reactor, pthread trampoline and zero svc; ELF64 on Linux; ELF64 on Android with the Linux epoll reactor, Bionic
/// pthread_create threads and zero TPIDR_EL0 writes). Mirrors xa-acr-compile-user-forms-a64 (optional
/// routine shaking, post-RA CFG checks, acr_max_frame patch) and xa-obj-finish-a64 (object layout, .bss split);
/// nursery-bytes (--gc-size, xa-obj-main-nursery-bytes-td) sizes the main TC nursery of a non-library entry point.
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_obj_td(forms: Val, td: Val, o2_p: Val, preempt_p: Val, lib_p: Val, lib_pfx: Val, nursery_bytes: Val) -> Val {
    xa_acr_compile_a64_obj_td_fpc(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes, None)
}

/// `xa-acr-compile-a64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_obj_td_fpc(forms: Val, td: Val, o2_p: Val, preempt_p: Val, lib_p: Val, lib_pfx: Val, nursery_bytes: Val, fp_contract: Val) -> Val {
    let td0 = xa_acr_a64_check_obj_target(td);
    let td1 = xa_acr_lib_td(td0, (if al_truthy(&(lib_p)) { lib_p } else { xa_tgt_ios_p(td0) }));
    let apple_p = xa_tgt_apple_p(td1);
    let android_p = xa_tgt_android_p(td1);
    let pthread_p = (if al_truthy(&(apple_p)) { apple_p } else { android_p });
    let lib_p1 = (if al_truthy(&(lib_p)) { lib_p } else { xa_tgt_ios_p(td1) });
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let s1 = xa_air_m4b_stage1_user_mt_fpc(
        forms,
        "all",
        true,
        true,
        o2_p,
        xa_mt_opts_mk_cli(td1, true, lib_p1, pfx, None, None, xa_be_a64_cli_lse_p()),
        preempt_p,
        fp_contract
    );
    let top_fn = nth(0, s1);
    let fn_lbl_map0 = nth(1, s1);
    let cmod0b = nth(2, s1);
    let data_map = nth(3, s1);
    let lmod0 = nth(4, s1);
    let uses_jit_p = nth(5, s1);
    let bclo_refs0 = nth(6, s1);
    if al_truthy(&(uses_jit_p)) {
        panic!("{}", "acr-compile-a64-obj: JIT-host compilation is not supported by the ACR runtime");
    } else {
        let pass_res = xa_acr_audit_and_rewrite_mod(lmod0, cmod0b, bclo_refs0, preempt_p);
        let lmod1 = nth(0, pass_res);
        let bclo_refs1 = nth(1, pass_res);
        let fn_lbl_map = xa_acr_all_bclo_fn_lbls(fn_lbl_map0);
        let a64_asm_ir = xa_acr_a64_full_asm_ir_for(td1);
        let man = xa_acr_a64_manifest_for(a64_asm_ir, td1);
        let manifest = xa_acr_prepare_manifest(man);
        let stock_raw = tail(manifest);
        let vr = head(manifest);
        if (!al_truthy(&(xa_acr_ok_p(vr)))) {
            panic!("{}", tail(vr));
        } else if (!xa_acr_man_bridge_map(man).is_none()) {
            panic!("{}", "acr-compile-a64-obj: unexpected bridge-map in bundled AArch64 ACR runtime manifest");
        } else {
            let vv = tail(vr);
            let opt_data = nth(0, vv);
            let opt_rforms0 = nth(1, vv);
            let opt_sigs = nth(2, vv);
            let opt_lbls = nth(3, vv);
            let data_norm0 = nth(5, vv);
            let user_lfuncs = xa_air_mod_funcs(lmod1);
            let u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None);
            let opt_user_refs = xa_acr_lib_user_refs(
                lib_p1,
                xa_acr_add_core_opt_roots(
                    preempt_p,
                    (if bclo_refs1.is_none() { u_refs0 } else { xa_rev_prepend(bclo_refs1, u_refs0) })
                )
            );
            let asm_opt_refs = xa_acr_scan_a64_asm_refs(a64_asm_ir, None);
            let shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, td1);
            let opt_rforms = nth(0, shaken);
            let data_norm = nth(1, shaken);
            let merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw));
            let merged_lbls = xa_acr_lib_lbls(lib_p1, xa_acr_merge_map(opt_lbls, nth(3, stock_raw)));
            let lv_pr = xa_acr_a64_lower_and_verify_opt(man, opt_data, opt_rforms, merged_sigs, td1);
            let opt_fns = head(lv_pr);
            let opt_lmod = tail(lv_pr);
            let cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b);
            let ra_tgt = xa_air_ra_target_a64();
            let sv_m = xa_be_a64_compute_sv_lbls(user_lfuncs, fn_lbl_map);
            let ur = xa_acr_a64_obj_compile_user(user_lfuncs, fn_lbl_map, data_map, cmod0p, preempt_p, ra_tgt, sv_m, None, 0);
            let cmod0c = nth(0, ur);
            let u_irs = reverse(nth(1, ur));
            let mf = nth(2, ur);
            let bclo_tbl = xa_air_rt_bclo_table();
            let bclo_refs2 = xa_be_a64_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c));
            let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, None);
            let u_refs1 = xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0);
            let asm_refs = xa_acr_rt_stock_asm_refs();
            let u_refs = (if asm_refs.is_none() { u_refs1 } else { xa_append_fast(asm_refs, u_refs1) });
            let ffi = xa_cmod_ffi(cmod0b);
            let exts = (if pairp(ffi) { head(ffi) } else { None });
            let exps = (if pairp(ffi) { tail(ffi) } else { None });
            let cbs = xa_ffi_collect_callbacks(cmod0b);
            let has_ffi = ((!exps.is_none()) || ((!exts.is_none()) || (!cbs.is_none())));
            let eb_roots = (if al_truthy(&(lib_p1)) { xa_ffi_eb_rt_roots() } else { None });
            let extra_roots = xa_obj_a64_darwin_main_roots(
                apple_p,
                lib_p1,
                xa_append_fast(
                    eb_roots,
                    xa_append_fast(u_refs, xa_obj_rt_roots_for(cmod0c, lib_p1, has_ffi, bclo_flbls))
                )
            );
            let rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts(td1, None, extra_roots, None);
            let rt_mod = head(rt_pr);
            let rt_fn_lbl_map = xa_acr_lib_rt_lbls(lib_p1, merged_lbls, tail(rt_pr));
            let bclo_refs3 = xa_be_a64_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c));
            let rt_mod_data = xa_air_mod_data(rt_mod);
            let rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, HashMap::new());
            let cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
            let pswap = xa_obj_a64_apple_pthread_swap(pthread_p, xa_air_mod_funcs(rt_mod));
            let rt_fns = head(pswap);
            let rr = xa_obj_a64_compile_fns(rt_fns, rt_fn_lbl_map, rt_dm, cmod0r, ra_tgt, None);
            let cmod1 = head(rr);
            let rt_irs = tail(rr);
            let opt_dm = xa_be_a64_build_data_map_loop(opt_data, HashMap::new());
            let cmod1p = xa_air_preintern_data_loop(opt_data, cmod1);
            let or1 = xa_obj_a64_compile_fns(opt_fns, merged_lbls, opt_dm, cmod1p, ra_tgt, None);
            let cmod2 = head(or1);
            let opt_irs = tail(or1);
            let ipr = xa_be_a64_init_program_ir(cmod2, top_fn, fn_lbl_map);
            let modf = head(ipr);
            let init_ir = tail(ipr);
            let bclo_refs_f = xa_be_a64_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(None, modf));
            let tramp_ir = xa_append_fast(
                xa_acr_a64_gc_run_gate(xa_obj_a64_rt_tramps(pthread_p, (if al_truthy(&(lib_p1)) { lib_p1 } else { has_ffi })), None, None),
                tail(pswap)
            );
            let exp_ir = xa_obj_a64_emit_tramps_indexed(
                exps,
                pfx,
                td1,
                fn_lbl_map,
                lib_p1,
                None,
                xa_be_a64_use_lse_p(cmod0b),
                None
            );
            let cb_ir = xa_be_a64_emit_callback_tramps_lse(cbs, lib_p1, td1, fn_lbl_map, xa_be_a64_use_lse_p(cmod0b));
            let sa_p = xa_obj_sa_anchor_p(lib_p1, exps, cbs);
            let main_ir0 = (if al_truthy(&(lib_p1)) { None } else { (if al_truthy(&(apple_p)) { xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(fn_lbl_map), td1, nursery_bytes) } else { xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(fn_lbl_map), nursery_bytes) }) });
            let entry_ir = (if al_truthy(&(lib_p1)) { xa_acr_lib_shutdown_gate_a64(true, xa_be_a64_emit_lib_lifecycle_wrappers(pfx), None) } else { (if al_truthy(&(sa_p)) { xa_obj_a64_sa_anchor_main(main_ir0) } else { main_ir0 }) });
            let code_all = xa_obj_flatten_irs_rev(
                vec![
                    entry_ir,
                    exp_ir,
                    cb_ir,
                    tramp_ir,
                    (if al_truthy(&(apple_p)) { None } else { xa_be_a64_emit_pthread_start_tramp() }),
                    a64_asm_ir,
                    xa_obj_flatten_irs_rev(rt_irs, None),
                    xa_obj_flatten_irs_rev(opt_irs, None),
                    xa_obj_flatten_irs_rev(u_irs, None),
                    init_ir
                ],
                None
            );
            let rt_split = xa_rt_bss_split(
                xa_append_fast(
                    xa_be_a64_rt_data_for_opts_tgt(bclo_refs_f, None, td1, None),
                    xa_be_a64_rt_data_pal(apple_p)
                ),
                sym("lbl"),
                sym("zeros")
            );
            let data_split = xa_acr_uring_split_data(data_norm);
            let acr_data = cons(
                vec![sym("align8")],
                xa_be_a64_x86data_to_a64_loop(
                    xa_acr_a64_patch_max_frame(head(data_split), (if (mf > 4096) { mf } else { 4096 }), None),
                    None
                )
            );
            let udata0 = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(modf), None);
            let udata = xa_append_fast(
                (if al_truthy(&(sa_p)) { xa_append_fast(udata0, xa_obj_a64_sa_anchor_data()) } else { udata0 }),
                xa_be_a64_x86data_to_a64_loop(tail(data_split), None)
            );
            let data_all = xa_append_fast(head(rt_split), xa_append_fast(acr_data, udata));
            let exp_csyms = xa_obj_export_c_syms(exps, None);
            let gdefs = if al_truthy(&(lib_p1)) {
                xa_append_fast(xa_ffi_lifecycle_names_for_tgt(pfx, td1), exp_csyms)
            } else {
                cons("main", exp_csyms)
            };
            let opts = vec![
                cons(sym("lib-p"), lib_p1),
                cons(sym("lib-pfx"), pfx),
                cons(sym("minos"), None),
                cons(sym("sdk"), None),
                cons(sym("bss-lbls"), tail(tail(rt_split)))
            ];
            let bundle = xa_be_a64_emit_obj_bundle(code_all, data_all, head(tail(rt_split)), gdefs, None, td1, opts);
            let acr_exts = xa_air_rt_pal_ext_names_loop(opt_rforms0, vec!["madvise", "_exit"]);
            let _xchk = xa_obj_check_exts(
                xa_obj_b_exts(bundle),
                xa_obj_str_set_loop(acr_exts, xa_obj_allowed_exts_td(exts, td1))
            );
            cons((if al_truthy(&(apple_p)) { xa_obj_macho_emit(bundle) } else { xa_obj_elf_emit(bundle) }), ffi)
        }
    }
}

/// CLI entrypoint compiling an AArch64 ACR source file to a relocatable .o (e.g. Apple Mach-O with kqueue reactor);
/// --gc-size sets the entry point's main nursery (16 KiB aligned on Apple).
// !caps: (!io !fs !try !jit)
pub fn xa_acr_compile_a64_obj_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    let defaults = map_put(map_put(HashMap::new(), "target", "aarch64-apple-darwin"), "lib-prefix", "");
    let opts = xa_obj_cli_parse(av, defaults);
    let tgt = opts.get("target");
    let out_obj = opts.get("out-obj");
    let file_path = opts.get("file");
    let lib_p = (!opts.get("lib").is_none());
    let lib_pfx = opts.get("lib-prefix");
    let o2 = opts.get("o2");
    let _chk1 = if (stringp(out_obj) && (out_obj.len() > 0)) {
        true
    } else {
        panic!("{}", "xa-acr-compile-a64-obj-cli: missing --out-obj <path.o>")
    };
    let _chk2 = if (stringp(file_path) && (file_path.len() > 0)) {
        true
    } else {
        panic!("{}", "xa-acr-compile-a64-obj-cli: missing --file <path.aln>")
    };
    let _chk_ltc = if (!opts.get("lib-tc").is_none()) {
        panic!("{}", concat("Target error: --acr cannot be combined with --lib-tc=", opts.get("lib-tc")))
    } else {
        true
    };
    let _chk_w64 = if al_truthy(&(opts.get("win64-leaf-tier2"))) {
        panic!("{}", "Target error: --acr cannot be combined with --win64-leaf-tier2")
    } else {
        true
    };
    let _chk3 = xa_acr_a64_check_obj_target(tgt);
    let forms = xa_obj_read_forms_loop(vec![file_path], None);
    xa_acr_obj_write_outputs(
        opts,
        out_obj,
        xa_acr_compile_a64_obj_td_fpc(forms, _chk3, o2, true, lib_p, lib_pfx, xa_obj_main_nursery_bytes_td(opts.get("gc-size"), _chk3), opts.get("fp-contract"))
    )
}

/// Check that an AArch64 ASM IR list contains zero raw svc instructions.
// local
fn xa_acr_a64_ir_has_svc_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), sym("svc"))) {
        true
    } else {
        xa_acr_a64_ir_has_svc_p(tail(ir))
    }
}

/// True when AArch64 ASM IR contains an `msr TPIDR_EL0` or an svc preceded by `movz x8, #n` for n in nums.
// local
fn xa_acr_a64_ir_bad_android_p(ir: Val, nums: Val, prev: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), sym("msr-tpidr"))) {
        true
    } else if (pairp(head(ir)) &&
        al_eq(head(head(ir)), sym("svc")) &&
        pairp(prev) &&
        al_eq(head(prev), sym("movz")) &&
        (nth(1, prev) == 8) &&
        (!((member(nth(2, prev), nums)).is_none()))) {
        true
    } else {
        xa_acr_a64_ir_bad_android_p(tail(ir), nums, head(ir))
    }
}

/// Check that Android uses permitted instructions and passes manifest and AIR verification.
// local
fn xa_acr_a64_st_android() -> Val {
    let and_td = xa_tgt_lookup("aarch64-linux-android");
    let and_asm_ir = xa_acr_a64_full_asm_ir_for(and_td);
    let _and_ir = if al_truthy(&(xa_acr_a64_ir_bad_android_p(and_asm_ir, vec![220, 435, 425, 426, 427, 441], None))) {
        panic!("{}", "acr-a64-selftest: Android ACR ASM IR writes TPIDR_EL0 or issues a seccomp-blocked svc")
    } else {
        true
    };
    let and_man = xa_acr_a64_manifest_for(and_asm_ir, and_td);
    let and_vr = xa_acr_validate_manifest(and_man);
    let _and_ok = if (!al_truthy(&(xa_acr_ok_p(and_vr)))) {
        panic!("{}", concat("acr-a64-selftest: Android manifest failed: ", tail(and_vr)))
    } else {
        {
            let avv = tail(and_vr);
            let araw = xa_air_rt_full_raw_and_lbl_map();
            let asigs = xa_acr_merge_map(nth(2, avv), nth(2, araw));
            let _alv = xa_acr_a64_lower_and_verify_opt(and_man, nth(0, avv), nth(1, avv), asigs, and_td);
            true
        }
    };
    _and_ok
}

/// Check that Darwin uses no svc instructions and passes manifest and AIR verification.
// local
fn xa_acr_a64_st_darwin() -> Val {
    let darwin_td = xa_tgt_lookup("aarch64-apple-darwin");
    let darwin_asm_ir = xa_acr_a64_full_asm_ir_for(darwin_td);
    let _no_svc = if al_truthy(&(xa_acr_a64_ir_has_svc_p(darwin_asm_ir))) {
        panic!("{}", "acr-a64-selftest: Apple ACR ASM IR must contain zero svc instructions")
    } else {
        true
    };
    let darwin_man = xa_acr_a64_manifest_for(darwin_asm_ir, darwin_td);
    let darwin_vr = xa_acr_validate_manifest(darwin_man);
    let _d_ok = if (!al_truthy(&(xa_acr_ok_p(darwin_vr)))) {
        panic!("{}", concat("acr-a64-selftest: Darwin manifest failed: ", tail(darwin_vr)))
    } else {
        {
            let dvv = tail(darwin_vr);
            let stock_raw = xa_air_rt_full_raw_and_lbl_map();
            let dsigs = xa_acr_merge_map(nth(2, dvv), nth(2, stock_raw));
            let _dlv = xa_acr_a64_lower_and_verify_opt(darwin_man, nth(0, dvv), nth(1, dvv), dsigs, darwin_td);
            true
        }
    };
    _d_ok
}

/// Check that polled CFGs verify and that poll bypasses fail closed.
// local
// !caps: !try
fn xa_acr_a64_st_cfg_cases() -> Val {
    let pos_ir = vec![
        vec![sym("lbl"), "f_pos"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("lbl"), ".Lloop"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("subs-i"), 0, 0, 1],
        vec![sym("bcond"), "gt", ".Lloop"],
        vec![sym("ret")]
    ];
    let p_ok = xa_acr_verify_post_ra_cfg_a64("f_pos", pos_ir);
    let _m1 = xa_acr_a64_st_expect_cfg_err("poll-free-loop", "f_bad_loop", vec![
        vec![sym("lbl"), "f_bad_loop"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("lbl"), ".Lloop"],
        vec![sym("subs-i"), 0, 0, 1],
        vec![sym("bcond"), "gt", ".Lloop"],
        vec![sym("ret")]
    ]);
    let _m2 = xa_acr_a64_st_expect_cfg_err("unpolled-tail", "f_bad_tail", vec![vec![sym("lbl"), "f_bad_tail"], vec![sym("b"), "other_fn"]]);
    let _m3 = xa_acr_a64_st_expect_cfg_err("shield-bypass-dead-edge-into-pad", "f_shield", vec![
        vec![sym("lbl"), "f_shield"],
        vec![sym("adr-lbl"), 0, 90000002],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("ret")],
        vec![sym("lbl"), 90000001],
        vec![sym("b"), 90000002],
        vec![sym("lbl"), 90000002],
        vec![sym("b"), "other_fn"]
    ]);
    let _m4 = xa_acr_a64_st_expect_cfg_err("polled-edge-into-pad", "f_polled_pad", vec![
        vec![sym("lbl"), "f_polled_pad"],
        vec![sym("adr-lbl"), 0, 90000002],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("b"), 90000002],
        vec![sym("lbl"), 90000002],
        vec![sym("b"), "other_fn"]
    ]);
    let m5_ir = vec![
        vec![sym("lbl"), "f_jt_missing"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("lbl"), ".Ldisp"],
        vec![sym("adr-lbl"), 16, "xjtbl_9"],
        vec![sym("ldr-rx"), 16, 16, 0, 1],
        vec![sym("br"), 16],
        vec![sym("lbl"), "xjta_1"],
        vec![sym("ret")],
        vec![sym("lbl"), "xjtb_2"],
        vec![sym("b"), ".Ldisp"]
    ];
    let _m5 = xa_acr_a64_st_expect_cfg_err_jt("jtbl-missing-table", "f_jt_missing", m5_ir, xa_sb_put("xjtbl_1", vec!["xjtb_2"], HashMap::new()), "missing from .data metadata");
    let _m5e = xa_acr_a64_st_expect_cfg_err_jt("jtbl-missing-table-empty-map", "f_jt_missing", m5_ir, HashMap::new(), "missing from .data metadata");
    let dt_ok = xa_acr_verify_post_ra_cfg_a64("f_dead_tramp", vec![
        vec![sym("lbl"), "f_dead_tramp"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("subs-i"), 0, 0, 7],
        vec![sym("bcond"), "ne", 90000040],
        vec![sym("b"), 90000042],
        vec![sym("lbl"), 90000039],
        vec![sym("b"), 90000040],
        vec![sym("lbl"), 90000042],
        vec![sym("b"), "other_fn"],
        vec![sym("lbl"), 90000040],
        vec![sym("bl"), "rt_b_map_get_raw"],
        vec![sym("b"), 90000042]
    ]);
    let jt_ok = xa_acr_verify_post_ra_cfg_a64_opts("f_jt", vec![
        vec![sym("lbl"), "f_jt"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("adr-lbl"), 16, "xjtbl_1"],
        vec![sym("ldr-rx"), 16, 16, 0, 1],
        vec![sym("br"), 16],
        vec![sym("lbl"), "xjtb_2"],
        vec![sym("b"), "other_fn"],
        vec![sym("lbl"), "xjtb_3"],
        vec![sym("ret")]
    ], xa_sb_put("xjtbl_1", vec!["xjtb_2", "xjtb_3"], HashMap::new()));
    if (!(pairp(p_ok) &&
        al_truthy(&(head(p_ok))) &&
        pairp(dt_ok) &&
        al_truthy(&(head(dt_ok))) &&
        pairp(jt_ok) &&
        al_truthy(&(head(jt_ok))))) {
        panic!("{}", "acr-a64-selftest: positive CFG check failed");
    } else {
        true
    }
}

/// Check frame-byte accounting, max-frame patching, and object target acceptance.
// local
// !caps: !try
fn xa_acr_a64_st_frame_guard() -> Val {
    let fg_ir = vec![
        vec![sym("lbl"), "xfn_fg"],
        vec![sym("ldr-x"), 16, 28, 504],
        vec![sym("cmp-sp"), 31, 16],
        vec![sym("bcond"), "ls", "rt_sb_stack_err"],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("sub-i"), 31, 31, 4095],
        vec![sym("sub-i12"), 31, 31, 2],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("ret")]
    ];
    let fb = xa_acr_a64_user_frame_bytes(fg_ir, 16);
    let expected_fb = (16 + (16 + (4095 + 8192)));
    let mf = xa_acr_a64_max_frame(xa_acr_a64_max_frame(0, fg_ir), vec![vec![sym("ret")]]);
    let dn = xa_norm_insts(xa_acr_rt_data_ir());
    let pd = xa_acr_a64_patch_max_frame(dn, 54321, None);
    let miss = xa_try(
        (|| {
            xa_acr_a64_patch_max_frame(vec![vec![0, "acr_other"], vec![46, 0]], 1, None)
        })
    );
    let miss_nil = xa_try(
        (|| {
            xa_acr_a64_patch_max_frame(None, 1, None)
        })
    );
    let bad_q = xa_try(
        (|| {
            xa_acr_a64_patch_max_frame(vec![vec![0, "acr_max_frame"], vec![0, "other"]], 1, None)
        })
    );
    let bad_ext = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("sub-ext"), 31, 31, 16]], 16)
        })
    );
    let bad_aext = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("add-ext"), 31, 31, 16]], 16)
        })
    );
    let bad_subr = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("sub-r"), 31, 31, 16]], 16)
        })
    );
    let bad_subsi = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("subs-i"), 31, 31, 16]], 16)
        })
    );
    let bad_subsi12 = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("subs-i12"), 31, 31, 1]], 16)
        })
    );
    let bad_flt = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("sub-i"), 31, 31, 0.5]], 16)
        })
    );
    let bad_neg = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("sub-i"), 31, 31, -16]], 16)
        })
    );
    let bad_ovf = xa_try(
        (|| {
            xa_acr_a64_user_frame_bytes(vec![vec![sym("sub-i12"), 31, 31, 1]], 1073741824)
        })
    );
    let ok_and = xa_try(
        (|| {
            xa_acr_a64_check_obj_target("aarch64-linux-android")
        })
    );
    let ok_and2 = xa_try(
        (|| {
            xa_acr_a64_check_obj_target("arm64-android")
        })
    );
    let bad_x64 = xa_try(
        (|| {
            xa_acr_a64_check_obj_target("x86-64-linux")
        })
    );
    let bad_wasm = xa_try(
        (|| {
            xa_acr_a64_check_obj_target("wasm32-wasi")
        })
    );
    if (!(vecp(ok_and) &&
        al_eq(al_at(ok_and, 0), sym("ok")) &&
        al_truthy(&(xa_tgt_android_p(al_at(ok_and, 1)))))) {
        panic!("{}", "acr-a64-selftest: aarch64-linux-android rejected by xa-acr-a64-check-obj-target");
    } else if (!(vecp(ok_and2) &&
        al_eq(al_at(ok_and2, 0), sym("ok")) &&
        al_truthy(&(xa_tgt_android_p(al_at(ok_and2, 1)))))) {
        panic!("{}", "acr-a64-selftest: arm64-android alias rejected by xa-acr-a64-check-obj-target");
    } else if (vecp(bad_x64) && al_eq(al_at(bad_x64, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: x86-64-linux accepted by xa-acr-a64-check-obj-target");
    } else if (vecp(bad_wasm) && al_eq(al_at(bad_wasm, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: wasm32-wasi accepted by xa-acr-a64-check-obj-target");
    } else if (!(fb == expected_fb)) {
        panic!("{}", concat("acr-a64-selftest: frame bytes ", concat(fb.to_string(), concat(" != ", expected_fb.to_string()))));
    } else if (!(mf == expected_fb)) {
        panic!("{}", concat("acr-a64-selftest: max frame ", concat(mf.to_string(), concat(" != ", expected_fb.to_string()))));
    } else if (!(al_truthy(&(xa_acr_c_quad_after_p(pd, "acr_max_frame", 54321))))) {
        panic!("{}", "acr-a64-selftest: acr_max_frame was not patched");
    } else if (vecp(miss) && al_eq(al_at(miss, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: missing acr_max_frame label accepted");
    } else if (vecp(miss_nil) && al_eq(al_at(miss_nil, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: nil .data accepted");
    } else if (vecp(bad_q) && al_eq(al_at(bad_q, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: non-quad successor accepted");
    } else if (vecp(bad_ext) && al_eq(al_at(bad_ext, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: dynamic sub-ext sp update accepted");
    } else if (vecp(bad_aext) && al_eq(al_at(bad_aext, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: dynamic add-ext sp update accepted");
    } else if (vecp(bad_subr) && al_eq(al_at(bad_subr, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: dynamic sub-r sp update accepted");
    } else if (vecp(bad_subsi) && al_eq(al_at(bad_subsi, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: dynamic subs-i sp update accepted");
    } else if (vecp(bad_subsi12) && al_eq(al_at(bad_subsi12, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: dynamic subs-i12 sp update accepted");
    } else if (vecp(bad_flt) && al_eq(al_at(bad_flt, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: fractional f64 immediate accepted");
    } else if (vecp(bad_neg) && al_eq(al_at(bad_neg, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: negative sub-i immediate accepted");
    } else if (vecp(bad_ovf) && al_eq(al_at(bad_ovf, 0), sym("ok"))) {
        panic!("{}", "acr-a64-selftest: >1GiB frame overflow accepted");
    } else {
        true
    }
}

/// Verify AArch64 inline preemption fast-path acceptance and fail-closed mutation rejection.
// local
// !caps: !try
fn xa_acr_a64_st_inline_poll() -> Val {
    let loop_src = vec![
        vec![sym("lbl"), "xfn_a64_ip"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("lbl"), ".Lhdr"],
        vec![sym("bl"), "rt_acr_poll"],
        vec![sym("subs-i"), 0, 0, 1],
        vec![sym("bcond"), "ne", ".Lhdr"],
        vec![sym("ret")]
    ];
    let in_ir = xa_acr_inline_poll_a64(loop_src, "a64_ip");
    let ok = xa_acr_verify_post_ra_cfg_a64("a64_ip", in_ir);
    if (!(pairp(ok) && al_eq(head(ok), true))) {
        panic!("{}", "acr-a64-selftest: valid AArch64 inline poll loop rejected");
    }
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-off", "a64_ip_off", vec![
        vec![sym("lbl"), "xfn_a64_bo"],
        vec![sym("add-i12"), 16, 28, 31],
        vec![sym("ldr-x"), 17, 16, 0],
        vec![sym("subs-i"), 17, 17, 1],
        vec![sym("str-x"), 17, 16, 0],
        vec![sym("bcond"), "le", ".Lacr_p_0"],
        vec![sym("lbl"), ".Lacr_pr_0"],
        vec![sym("b"), "xfn_other"],
        vec![sym("lbl"), ".Lacr_p_0"],
        vec![sym("bl"), "rt_acr_poll_slow"],
        vec![sym("b"), ".Lacr_pr_0"]
    ]);
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-cc", "a64_ip_cc", vec![
        vec![sym("lbl"), "xfn_a64_cc"],
        vec![sym("add-i12"), 16, 28, 30],
        vec![sym("ldr-x"), 17, 16, 0],
        vec![sym("subs-i"), 17, 17, 1],
        vec![sym("str-x"), 17, 16, 0],
        vec![sym("bcond"), "lt", ".Lacr_p_0"],
        vec![sym("lbl"), ".Lacr_pr_0"],
        vec![sym("b"), "xfn_other"],
        vec![sym("lbl"), ".Lacr_p_0"],
        vec![sym("bl"), "rt_acr_poll_slow"],
        vec![sym("b"), ".Lacr_pr_0"]
    ]);
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-callee", "a64_ip_cal", vec![
        vec![sym("lbl"), "xfn_a64_cal"],
        vec![sym("add-i12"), 16, 28, 30],
        vec![sym("ldr-x"), 17, 16, 0],
        vec![sym("subs-i"), 17, 17, 1],
        vec![sym("str-x"), 17, 16, 0],
        vec![sym("bcond"), "le", ".Lacr_p_0"],
        vec![sym("lbl"), ".Lacr_pr_0"],
        vec![sym("b"), "xfn_other"],
        vec![sym("lbl"), ".Lacr_p_0"],
        vec![sym("bl"), "rt_acr_self"],
        vec![sym("b"), ".Lacr_pr_0"]
    ]);
    xa_acr_a64_st_expect_cfg_err("a64-inline-missing-str", "a64_ip_str", vec![
        vec![sym("lbl"), "xfn_a64_str"],
        vec![sym("add-i12"), 16, 28, 30],
        vec![sym("ldr-x"), 17, 16, 0],
        vec![sym("subs-i"), 17, 17, 1],
        vec![sym("bcond"), "le", ".Lacr_p_0"],
        vec![sym("lbl"), ".Lacr_pr_0"],
        vec![sym("b"), "xfn_other"],
        vec![sym("lbl"), ".Lacr_p_0"],
        vec![sym("bl"), "rt_acr_poll_slow"],
        vec![sym("b"), ".Lacr_pr_0"]
    ]);
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-res", "a64_ip_res", vec![
        vec![sym("lbl"), "xfn_a64_res"],
        vec![sym("add-i12"), 16, 28, 30],
        vec![sym("ldr-x"), 17, 16, 0],
        vec![sym("subs-i"), 17, 17, 1],
        vec![sym("str-x"), 17, 16, 0],
        vec![sym("bcond"), "le", ".Lacr_p_0"],
        vec![sym("lbl"), ".Lacr_pr_0"],
        vec![sym("b"), "xfn_other"],
        vec![sym("lbl"), ".Lacr_p_0"],
        vec![sym("bl"), "rt_acr_poll_slow"],
        vec![sym("b"), ".Lother"],
        vec![sym("lbl"), ".Lother"],
        vec![sym("ret")]
    ]);
    true
}

/// Verify AArch64 ACR manifests and runtime lowering, then check CFG and frame guards.
// !caps: (!jit !io !try)
pub fn xa_acr_selftest_a64() -> Val {
    xa_acr_a64_st_android();
    xa_acr_a64_st_darwin();
    let a64_asm_ir = xa_acr_a64_full_asm_ir();
    let man = xa_acr_a64_manifest(a64_asm_ir);
    let vr = xa_acr_validate_manifest(man);
    if (!al_truthy(&(xa_acr_ok_p(vr)))) {
        panic!("{}", concat("acr-a64-selftest: manifest validation failed: ", tail(vr)));
    } else {
        let vv = tail(vr);
        let opt_data = nth(0, vv);
        let opt_rforms = nth(1, vv);
        let opt_sigs = nth(2, vv);
        let stock_raw = xa_air_rt_full_raw_and_lbl_map();
        let merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw));
        let opt_fns0 = xa_air_rt_lower_routines(opt_rforms, "aarch64", merged_sigs);
        let opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
        let _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
        let opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, vec!["privileged"]);
        let ver = xa_air_verify_mod_opts(opt_lmod, true);
        if (nth(0, ver)).is_none() {
            panic!("{}", concat("acr-a64-selftest: AIR verify failed: ", xa_be_a64_join_errs(nth(1, ver))));
        } else {
            let _cfg = xa_acr_a64_st_cfg_cases();
            let _ip = xa_acr_a64_st_inline_poll();
            let _frame = xa_acr_a64_st_frame_guard();
            concat("acr-a64-selftest ok (", xa_list_len(opt_fns).to_string(), " aarch64 routines, ", xa_list_len(xa_acr_man_asm_roots(man)).to_string(), " asm roots, CFG + frame-guard verified)")
        }
    }
}

