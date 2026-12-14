# [Alien pure view (python) | 70 fns, 0 structs | 14 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Compare AArch64 labels in place, as on x86-64.
# local
def xa_acr_a64_starts_with_p(s, pfx):
    return (string_eq_at(s, 0, pfx) if stringp(s) else None)

# Verify lowered SSA argument types match the exact expected native ABI parameter types.
# local
def xa_acr_a64_asm_args_match(args, types, table):
    if (args is None):
        return al_bool((types is None))
    elif (types is None):
        return None
    elif al_equal(xa_air_v_op_type(head(args), table), head(types)):
        return xa_acr_a64_asm_args_match(tail(args), tail(types), table)
    else:
        return None

# Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
# local
def xa_acr_a64_asm_sig_ok(args, rets, table, roots_m):
    root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m)
    return (
        True
        if (root is None)
        else (
            xa_acr_a64_asm_args_match(tail(args), nth(1, root), table)
            if al_equal(nth(2, root), rets)
            else None
        )
    )

# Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
# local
def xa_acr_a64_check_asm_insts(is_, i, n, table, roots_m):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(is_, i)
        op = xa_air_inst_op(ins)
        if (al_truthy(xa_air_v_any_call_op_p(op)) and
            (not al_truthy(xa_acr_a64_asm_sig_ok(xa_air_inst_args(ins), xa_acr_param_types(xa_air_inst_dsts(ins), None), table, roots_m)))):
            raise RuntimeError(("acr-compile-a64: ASM call signature mismatch: " + xa_air_v_callee_name(xa_air_inst_args(ins))))
        else:
            return xa_acr_a64_check_asm_insts(is_, al_wrap((i + 1)), n, table, roots_m)

# Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
# local
def xa_acr_a64_check_asm_blocks(bs, i, n, table, rets, roots_m):
    if (i >= n):
        return True
    else:
        b = xa_air_v_blk_at(bs, i)
        is_ = xa_air_blk_insts(b)
        term = xa_air_blk_term(b)
        op = xa_air_term_op(term)
        xa_acr_a64_check_asm_insts(is_, 0, xa_air_v_ninsts(is_), table, roots_m)
        if ((al_equal(op, "tailcall.rt") or al_equal(op, "tailcall") or al_equal(op, "tailcall.u")) and
            (not al_truthy(xa_acr_a64_asm_sig_ok(xa_air_term_args(term), rets, table, roots_m)))):
            raise RuntimeError(("acr-compile-a64: ASM tailcall signature mismatch: " + xa_air_v_callee_name(xa_air_term_args(term))))
        else:
            return xa_acr_a64_check_asm_blocks(bs, al_wrap((i + 1)), n, table, rets, roots_m)

# Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
# local
def xa_acr_a64_check_asm_calls_m(fs, roots_m):
    if (fs is None):
        return True
    else:
        f = head(fs)
        bs = xa_air_fn_blocks(f)
        xa_acr_a64_check_asm_blocks(bs, 0, xa_air_v_nblks(bs), xa_air_fn_valtbl(f), xa_air_fn_rets(f), roots_m)
        return xa_acr_a64_check_asm_calls_m(tail(fs), roots_m)

# Check every lowered optional runtime routine against declared handwritten ASM root signatures.
# local
def xa_acr_a64_check_asm_calls(fs, roots):
    return xa_acr_a64_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, {}))

# Scan an AArch64 IR instruction list for all (lbl name) definitions, failing closed on duplicates
# and returning normalized label-only placeholders ((label name) ...) for xa-acr-validate-manifest.
# local
def xa_acr_a64_scan_asm_lbls(insts, seen, acc):
    if (insts is None):
        return xa_acr_ok(reverse(acc))
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else None)
        if al_eq(op, sym("lbl")):
            nm = nth(1, ins)
            if (not stringp(nm)):
                return xa_acr_err("acr-compile-a64: non-string label in AArch64 ASM IR")
            elif (not (xa_sb_get(nm, seen) is None)):
                return xa_acr_err(("acr-compile-a64: duplicate AArch64 ASM label: " + nm))
            else:
                return xa_acr_a64_scan_asm_lbls(tail(insts), xa_sb_put(nm, True, seen), cons([0, nm], acc))
        else:
            return xa_acr_a64_scan_asm_lbls(tail(insts), seen, acc)

# Rewrite Linux svc 0 traps/stubs in xa-acr-a64-switch-runtime-ir to public libSystem calls for Apple targets (zero svc).
# local
def xa_acr_a64_strip_svc_apple(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif al_equal(head(ir), [sym("lbl"), "rt_acr_madvise"]):
        return xa_acr_a64_strip_svc_apple(xa_acr_a64_skip_to_ret(tail(ir)), xa_rev_prepend(
            [
                [sym("lbl"), "rt_acr_madvise"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 2, 5, 0],
                [sym("bl"), "madvise"],
                [sym("sbfm"), 0, 0, 0, 31],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ],
            acc
        ))
    elif al_equal(head(ir), [sym("lbl"), "rt_acr_sys_mremap"]):
        return xa_acr_a64_strip_svc_apple(xa_acr_a64_skip_to_ret(tail(ir)), cons([sym("ret")], cons([sym("movn"), 0, 21, 0], cons([sym("lbl"), "rt_acr_sys_mremap"], acc))))
    elif (al_equal(head(ir), [sym("movz"), 8, 94, 0]) and
        pairp(tail(ir)) and
        al_equal(head(tail(ir)), [sym("svc"), 0])):
        return xa_acr_a64_strip_svc_apple(tail(tail(ir)), cons([sym("bl"), "_exit"], acc))
    else:
        return xa_acr_a64_strip_svc_apple(tail(ir), cons(head(ir), acc))

# Skip instructions up to and including the next (ret) instruction.
# local
def xa_acr_a64_skip_to_ret(ir):
    if (ir is None):
        return None
    elif al_equal(head(ir), [sym("ret")]):
        return tail(ir)
    else:
        return xa_acr_a64_skip_to_ret(tail(ir))

# Drop every `msr TPIDR_EL0` from AArch64 ACR ASM IR for Android: Bionic owns TPIDR_EL0 (its TLS, errno and
# pthread_self), and the green-context switch only needs x28 to name the incoming TC.
# local
def xa_acr_a64_strip_tpidr(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif (pairp(head(ir)) and al_eq(head(head(ir)), sym("msr-tpidr"))):
        return xa_acr_a64_strip_tpidr(tail(ir), acc)
    else:
        return xa_acr_a64_strip_tpidr(tail(ir), cons(head(ir), acc))

# Build the combined AArch64 ACR runtime + dirty-I/O + optional Linux epoll reactor handwritten ASM IR.
# Emits the raw Linux svc reactor stubs ONLY when td is nil or a Linux-kernel target (zero svc on Apple); Android keeps
# the Linux epoll stubs (io_uring / epoll_pwait2 stubbed to -ENOSYS) but never writes TPIDR_EL0.
# local
def xa_acr_a64_full_asm_ir_for(td):
    if ((not (td is None)) and al_truthy(xa_tgt_android_p(td))):
        return xa_acr_a64_strip_tpidr(xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir_android()), None)
    elif ((td is None) or al_truthy(xa_tgt_linux_kernel_p(td))):
        return xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir())
    else:
        return xa_acr_a64_strip_svc_apple(xa_acr_a64_switch_runtime_ir(), None)

# Build the default Linux AArch64 ACR handwritten ASM IR (context switch + Linux epoll svc stubs).
# local
def xa_acr_a64_full_asm_ir():
    return xa_acr_a64_full_asm_ir_for(None)

# Build the validated AArch64 ACR runtime + dirty-I/O + reactor manifest for target descriptor td (nil = Linux).
def xa_acr_a64_manifest_for(a64_asm_ir, td):
    chk = xa_be_a64_check_ir_opts(a64_asm_ir, None, 0, True)
    if (head(chk) is None):
        raise RuntimeError(("acr-compile-a64: AArch64 ASM IR check failed: " + xa_be_a64_join_errs(tail(chk))))
    else:
        lsr = xa_acr_a64_scan_asm_lbls(a64_asm_ir, {}, None)
        if (not al_truthy(xa_acr_ok_p(lsr))):
            raise RuntimeError(tail(lsr))
        else:
            linux_k = (True if (td is None) else xa_tgt_linux_kernel_p(td))
            asm_roots = (
                xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(None))
                if al_truthy(linux_k)
                else xa_acr_rt_asm_roots()
            )
            return xa_acr_mk_manifest(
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

# Build the validated AArch64 ACR runtime + dirty-I/O + epoll reactor manifest record for Linux AArch64.
def xa_acr_a64_manifest(a64_asm_ir):
    return xa_acr_a64_manifest_for(a64_asm_ir, None)

# Return t iff external target label lbl is a known noreturn error trap or unwind/guard exit.
# local
def xa_acr_a64_known_trap_p(lbl):
    return (
        (
            al_or(
                xa_acr_a64_starts_with_p(lbl, "rt_err_"),
                lambda: al_or(
                    xa_acr_a64_starts_with_p(lbl, "rt_prim_oob"),
                    lambda: al_or(
                        xa_acr_a64_starts_with_p(lbl, "rt_tail_guard"),
                        lambda: (
                            al_equal(lbl, "rt_div_zero") or
                            (
                                al_equal(lbl, "rt_fatal_str") or
                                (
                                    al_equal(lbl, "rt_gc_oom") or
                                    (
                                        al_equal(lbl, "rt_sb_stack_err") or
                                        (
                                            al_equal(lbl, "rt_sb_cap_err") or
                                            (
                                                al_equal(lbl, "rt_sandbox_fuel_err") or
                                                (al_equal(lbl, "rt_b_error") or al_equal(lbl, "rt_unwind_return"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if (not al_equal(lbl, "rt_err_i64_msg"))
            else None
        )
        if stringp(lbl)
        else None
    )

# Update jump-table register tracking state across one non-terminating AArch64 instruction,
# matching xa-be-a64-emit-switch-jtbl (`adr-lbl r xjtbl_*` -> `ldr-rx r r idx 1` -> `br r`).
# local
def xa_acr_a64_step_jtbl(op, ins, jst):
    if al_eq(op, sym("adr-lbl")):
        rd = nth(1, ins)
        lbl = nth(2, ins)
        if (stringp(lbl) and al_truthy(xa_acr_a64_starts_with_p(lbl, "xjtbl_"))):
            return [sym("base"), rd, lbl]
        else:
            return None
    elif al_eq(op, sym("ldr-rx")):
        rd = nth(1, ins)
        rn = nth(2, ins)
        if (pairp(jst) and al_eq(nth(0, jst), sym("base")) and al_num_eq(rn, nth(1, jst))):
            return [sym("loaded"), rd, nth(2, jst)]
        else:
            return None
    else:
        return None

# Construct a raw AArch64 machine basic block record:
# (list bid icnt poll-p tkind targ fall-p lbls-rev).
# local
def xa_acr_a64_mk_raw(bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev):
    return [bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev]

# Record any address-taken label operand from one non-terminating AArch64 instruction into refs.
# local
def xa_acr_a64_add_addr_ref(op, ins, refs):
    if (al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adr-lbl-add")) or al_eq(op, sym("adr-ldr-x"))):
        return xa_sb_put(nth(2, ins), True, refs)
    elif al_eq(op, sym("adr-str-x")):
        return xa_sb_put(nth(3, ins), True, refs)
    elif (al_eq(op, sym("u64-lbl")) or al_eq(op, sym("addr"))):
        return xa_sb_put(nth(1, ins), True, refs)
    else:
        return refs

# Pre-scan AArch64 IR for exact cold poll stubs: (lbl .L...) (bl "rt_acr_poll_slow") (b|b-far resume-lbl).
# Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
# local
def xa_acr_a64_scan_cold_stubs(xs, cm):
    if (xs is None):
        return cm
    else:
        ins = head(xs)
        rest = tail(xs)
        if (pairp(ins) and al_eq(head(ins), sym("lbl")) and pairp(tail(ins))):
            lbl = nth(1, ins)
            if al_truthy(xa_sb_has_p(lbl, cm)):
                return xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, sym("bad"), cm))
            elif (stringp(lbl) and
                al_truthy(xa_acr_a64_starts_with_p(lbl, ".L")) and
                pairp(rest) and
                pairp(tail(rest)) and
                al_equal(head(rest), [sym("bl"), "rt_acr_poll_slow"]) and
                pairp(head(tail(rest))) and
                (al_eq(head(head(tail(rest))), sym("b")) or al_eq(head(head(tail(rest))), sym("b-far"))) and
                pairp(tail(head(tail(rest)))) and
                al_truthy(xa_acr_a64_local_lbl_p(nth(1, head(tail(rest)))))):
                return xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, cons(sym("ok"), nth(1, head(tail(rest)))), cm))
            else:
                return xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, sym("bad"), cm))
        else:
            return xa_acr_a64_scan_cold_stubs(rest, cm)

# Collect address-taken AArch64 label refs in one pre-pass so cold poll stubs cannot be address-taken.
# local
def xa_acr_a64_scan_addr_refs(xs, refs):
    if (xs is None):
        return refs
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        return xa_acr_a64_scan_addr_refs(tail(xs), (
            xa_sb_put(nth(1, ins), True, refs)
            if al_eq(op, sym("bl"))
            else xa_acr_a64_add_addr_ref(op, ins, refs)
        ))

# Match an exact verified AArch64 inline poll sequence starting at ins/rest:
# (add-i12 16 28 30) (ldr-x 17 16 0) (subs-i 17 17 1) (str-x 17 16 0) (bcond|bcond-far "le" cold) (lbl resume)
# where cold is not address-taken and resolves in cold-map to (ok . resume). Returns (cons resume tail) or nil.
# local
def xa_acr_a64_match_inline_poll(ins, rest, cold_map, addr_refs):
    if (al_equal(ins, [sym("add-i12"), 16, 28, 30]) and
        pairp(rest) and
        al_equal(head(rest), [sym("ldr-x"), 17, 16, 0])):
        r1 = tail(rest)
        if (pairp(r1) and
            al_equal(head(r1), [sym("subs-i"), 17, 17, 1]) and
            pairp(tail(r1)) and
            al_equal(head(tail(r1)), [sym("str-x"), 17, 16, 0])):
            r2 = tail(tail(r1))
            if (pairp(r2) and pairp(tail(r2))):
                bi = head(r2)
                li = head(tail(r2))
                if (pairp(bi) and
                    (al_eq(head(bi), sym("bcond")) or al_eq(head(bi), sym("bcond-far"))) and
                    pairp(tail(bi)) and
                    al_equal(nth(1, bi), "le") and
                    pairp(tail(tail(bi))) and
                    pairp(li) and
                    al_eq(head(li), sym("lbl")) and
                    pairp(tail(li))):
                    cold_lbl = nth(2, bi)
                    res_lbl = nth(1, li)
                    st = xa_sb_get_val(cold_lbl, cold_map)
                    if ((not al_truthy(xa_sb_has_p(cold_lbl, addr_refs))) and
                        pairp(st) and
                        al_eq(head(st), sym("ok")) and
                        al_equal(tail(st), res_lbl)):
                        return cons(res_lbl, tail(tail(r2)))
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None
    else:
        return None

# Partition compiled AArch64 IR into machine basic blocks while simultaneously collecting address-taken
# label refs in one pass, splitting immediately after every `(bl "rt_acr_poll")` or verified inline poll.
# local
def xa_acr_a64_cfg_split(xs, bid, icnt, jst, lbls_rev, lbl_map, raw_acc, refs, cold_map, addr_refs):
    if (xs is None):
        if ((icnt > 0) or (not (lbls_rev is None))):
            return [
                reverse(cons(xa_acr_a64_mk_raw(bid, icnt, None, sym("none"), None, None, lbls_rev), raw_acc)),
                lbl_map,
                refs
            ]
        else:
            return [reverse(raw_acc), lbl_map, refs]
    else:
        ins = head(xs)
        rest = tail(xs)
        op = (head(ins) if pairp(ins) else None)
        in_hit = (
            xa_acr_a64_match_inline_poll(ins, rest, cold_map, addr_refs)
            if al_eq(op, sym("add-i12"))
            else None
        )
        if (not (in_hit is None)):
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 5)), True, sym("poll"), None, None, lbls_rev)
            nbid = al_wrap((bid + 1))
            res_lbl = head(in_hit)
            return xa_acr_a64_cfg_split(tail(in_hit), nbid, 0, None, [res_lbl], xa_sb_put(res_lbl, nbid, lbl_map), cons(blk, raw_acc), refs, cold_map, addr_refs)
        elif al_eq(op, sym("lbl")):
            lbl = nth(1, ins)
            if (icnt > 0):
                blk = xa_acr_a64_mk_raw(bid, icnt, None, sym("fall"), None, True, lbls_rev)
                nbid = al_wrap((bid + 1))
                return xa_acr_a64_cfg_split(rest, nbid, 0, None, [lbl], xa_sb_put(lbl, nbid, lbl_map), cons(blk, raw_acc), refs, cold_map, addr_refs)
            else:
                return xa_acr_a64_cfg_split(rest, bid, 0, None, cons(lbl, lbls_rev), xa_sb_put(lbl, bid, lbl_map), raw_acc, refs, cold_map, addr_refs)
        elif al_eq(op, sym("bl")):
            tgt = nth(1, ins)
            nic = al_wrap((icnt + 1))
            refs1 = xa_sb_put(nth(1, ins), True, refs)
            if al_equal(tgt, "rt_acr_poll"):
                blk = xa_acr_a64_mk_raw(bid, nic, True, sym("poll"), None, None, lbls_rev)
                return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs1, cold_map, addr_refs)
            elif al_truthy(xa_acr_a64_known_trap_p(tgt)):
                has_brk = (pairp(rest) and (pairp(head(rest)) and al_eq(head(head(rest)), sym("brk"))))
                rest1 = (tail(rest) if al_truthy(has_brk) else rest)
                nic1 = (al_wrap((nic + 1)) if al_truthy(has_brk) else nic)
                blk = xa_acr_a64_mk_raw(bid, nic1, None, sym("trap"), tgt, None, lbls_rev)
                return xa_acr_a64_cfg_split(rest1, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs1, cold_map, addr_refs)
            else:
                return xa_acr_a64_cfg_split(rest, bid, nic, None, lbls_rev, lbl_map, raw_acc, refs1, cold_map, addr_refs)
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far"))):
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jcc"), nth(2, ins), True, lbls_rev)
            return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jcc"), nth(3, ins), True, lbls_rev)
            return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        elif (al_eq(op, sym("b")) or al_eq(op, sym("b-far"))):
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("jmp"), nth(1, ins), None, lbls_rev)
            return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        elif al_eq(op, sym("ret")):
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("ret"), None, None, lbls_rev)
            return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        elif al_eq(op, sym("brk")):
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, sym("trap"), "brk", None, lbls_rev)
            return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        elif al_eq(op, sym("br")):
            r = nth(1, ins)
            is_jtbl = (pairp(jst) and (al_eq(nth(0, jst), sym("loaded")) and al_bool(al_num_eq(nth(1, jst), r))))
            blk = xa_acr_a64_mk_raw(bid, al_wrap((icnt + 1)), None, (sym("jtbl") if al_truthy(is_jtbl) else sym("br-ind")), (nth(2, jst) if al_truthy(is_jtbl) else r), None, lbls_rev)
            return xa_acr_a64_cfg_split(rest, al_wrap((bid + 1)), 0, None, None, lbl_map, cons(blk, raw_acc), refs, cold_map, addr_refs)
        else:
            return xa_acr_a64_cfg_split(rest, bid, al_wrap((icnt + 1)), xa_acr_a64_step_jtbl(op, ins, jst), lbls_rev, lbl_map, raw_acc, xa_acr_a64_add_addr_ref(op, ins, refs), cold_map, addr_refs)

# True iff any label in lbls starts with prefix pfx.
# local
def xa_acr_a64_lbls_has_pfx_p(lbls, pfx):
    if (lbls is None):
        return None
    elif al_truthy(xa_acr_a64_starts_with_p(head(lbls), pfx)):
        return True
    else:
        return xa_acr_a64_lbls_has_pfx_p(tail(lbls), pfx)

# Fallback scanner for jump-table trampoline blocks (xjta_* .. xjtd_*) immediately after a br block.
# local
def xa_acr_a64_scan_local_jtbl(raw_vec, i, nb, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjta_")):
            return xa_acr_a64_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, cons(i, acc))
        elif al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjtd_")):
            return reverse(cons(i, acc))
        else:
            return reverse(acc)

# Fallback scanner collecting all block IDs carrying any xjta_* or xjtd_* label in the function.
# local
def xa_acr_a64_all_jtbl_targets(raw_vec, i, nb, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if (al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjta_")) or
            al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjtd_"))):
            return xa_acr_a64_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, cons(i, acc))
        else:
            return xa_acr_a64_all_jtbl_targets(raw_vec, al_wrap((i + 1)), nb, acc)

# Append block ID dst to succs if not already present.
# local
def xa_acr_a64_add_succ(dst, succs):
    if al_truthy(xa_air_v_in_list_p(dst, succs)):
        return succs
    else:
        return cons(dst, succs)

# Resolve local jump-table targets with one membership lookup per slot, keeping AArch64's edge order.
# local
def xa_acr_a64_resolve_jtbl_lbls(lbls, lbl_map, fn_name, seen, acc):
    if (lbls is None):
        return acc
    else:
        l = head(lbls)
        bid = xa_sb_get_val(l, lbl_map)
        if (bid is None):
            raise RuntimeError(xa_cat4("acr-cfg-a64: jump table target not local in ", fn_name, ": ", str(l)))
        elif al_truthy(xa_sb_has_p(bid, seen)):
            return xa_acr_a64_resolve_jtbl_lbls(tail(lbls), lbl_map, fn_name, seen, acc)
        else:
            return xa_acr_a64_resolve_jtbl_lbls(tail(lbls), lbl_map, fn_name, xa_sb_put(bid, True, seen), cons(bid, acc))

# Resolve raw AArch64 machine blocks into (list icnt-vec succs-vec ext-vec) for the poll-free CFG.
# local
def xa_acr_a64_cfg_resolve(raw_vec, i, nb, lbl_map, jtbl_map, fn_name, ic_acc, sc_acc, ex_acc):
    if (i >= nb):
        return [
            xa_air_list_to_vec(reverse(ic_acc)),
            xa_air_list_to_vec(reverse(sc_acc)),
            xa_air_list_to_vec(reverse(ex_acc))
        ]
    else:
        rb = al_at(raw_vec, i)
        icnt = nth(1, rb)
        poll_p = nth(2, rb)
        tkind = nth(3, rb)
        targ = nth(4, rb)
        fall_p = nth(5, rb)
        succs0 = ([al_wrap((i + 1))] if (al_truthy(fall_p) and (al_wrap((i + 1)) < nb)) else None)
        res = (cons(None, None) if al_truthy(poll_p) else (cons(None, None) if (al_eq(tkind, sym("ret")) or al_eq(tkind, sym("trap")) or al_eq(tkind, sym("none"))) else (cons(succs0, None) if al_eq(tkind, sym("fall")) else ((
            lambda hit:
                (cons(xa_acr_a64_add_succ(tail(hit), succs0), None) if (not (hit is None)) else (cons(succs0, None) if al_truthy(xa_acr_a64_known_trap_p(targ)) else raise_err(xa_cat4("acr-cfg-a64: unresolved cond branch in ", fn_name, " -> ", str(targ)))))
        )(xa_sb_get(targ, lbl_map)) if al_eq(tkind, sym("jcc")) else ((
            lambda hit:
                (cons([tail(hit)], None) if (not (hit is None)) else (cons(None, None) if al_truthy(xa_acr_a64_known_trap_p(targ)) else cons(None, targ)))
        )(xa_sb_get(targ, lbl_map)) if al_eq(tkind, sym("jmp")) else ((
            lambda jhit:
                ((
                    lambda ts:
                        (raise_err(("acr-cfg-a64: empty jump table in " + fn_name)) if (ts is None) else cons(ts, None))
                )(xa_acr_a64_resolve_jtbl_lbls(tail(jhit), lbl_map, fn_name, None, None)) if (not (jhit is None)) else (raise_err(xa_cat4("acr-cfg-a64: jump table ", str(targ), " missing from .data metadata in ", fn_name)) if (not (jtbl_map is None)) else (
                    lambda t1:
                        (
                            lambda ts:
                                (
                                    raise_err(("acr-cfg-a64: unresolved jump table in " + fn_name))
                                    if (ts is None)
                                    else cons(ts, None)
                                )
                        )((xa_acr_a64_all_jtbl_targets(raw_vec, 0, nb, None) if (t1 is None) else t1))
                )(xa_acr_a64_scan_local_jtbl(raw_vec, al_wrap((i + 1)), nb, None))))
        )((None if (jtbl_map is None) else xa_sb_get(targ, jtbl_map))) if al_eq(tkind, sym("jtbl")) else (cons(None, "indirect:br") if al_eq(tkind, sym("br-ind")) else raise_err(("acr-cfg-a64: unexpected terminator in " + fn_name)))))))))
        return xa_acr_a64_cfg_resolve(raw_vec, al_wrap((i + 1)), nb, lbl_map, jtbl_map, fn_name, cons(icnt, ic_acc), cons(head(res), sc_acc), cons(tail(res), ex_acc))

# True iff an AArch64 label is function-local: a number or a ".L" string (as xa-be-a64-peep-local-lbl-p);
# any other string label is global and can be entered from outside the function.
# local
def xa_acr_a64_local_lbl_p(lbl):
    return (True if numberp(lbl) else xa_acr_a64_starts_with_p(lbl, ".L"))

# True iff a block's labels include a global entry label other than a jump-table target (xjta_/xjtd_ trampolines and
# xjtb_ direct targets), which is entered only through a jtbl edge.
# local
def xa_acr_a64_lbls_global_p(lbls):
    if (lbls is None):
        return None
    elif ((not al_truthy(xa_acr_a64_local_lbl_p(head(lbls)))) and
        (not al_truthy(xa_acr_a64_starts_with_p(head(lbls), "xjta_"))) and
        (not al_truthy(xa_acr_a64_starts_with_p(head(lbls), "xjtd_"))) and
        (not al_truthy(xa_acr_a64_starts_with_p(head(lbls), "xjtb_")))):
        return True
    else:
        return xa_acr_a64_lbls_global_p(tail(lbls))

# True iff any label in lbls is in the address-taken label set refs.
# local
def xa_acr_a64_lbls_in_refs_p(lbls, refs):
    if (lbls is None):
        return None
    elif al_truthy(xa_sb_has_p(head(lbls), refs)):
        return True
    else:
        return xa_acr_a64_lbls_in_refs_p(tail(lbls), refs)

# Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
# address-taken label, regardless of incoming edges (an edge from a dead block or a polled path never shields a
# landing pad that runtime unwind enters directly). An unreferenced local label never executes: not a root.
# local
def xa_acr_a64_collect_roots(raw_vec, i, nb, refs, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        lbls = nth(6, al_at(raw_vec, i))
        if (al_num_eq(i, 0) or
            al_truthy(xa_acr_a64_lbls_global_p(lbls)) or
            al_truthy(xa_acr_a64_lbls_in_refs_p(lbls, refs))):
            return xa_acr_a64_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, cons(i, acc))
        else:
            return xa_acr_a64_collect_roots(raw_vec, al_wrap((i + 1)), nb, refs, acc)

# Reject any path from an entry root to an external tail-jump without an intervening rt_acr_poll.
# local
def xa_acr_a64_check_entry_tail(stk, seen, succs_v, ext_v, fn_name):
    if (stk is None):
        return True
    else:
        u = head(stk)
        rest = tail(stk)
        if al_truthy(xa_sb_has_p(u, seen)):
            return xa_acr_a64_check_entry_tail(rest, seen, succs_v, ext_v, fn_name)
        else:
            ext = al_at(ext_v, u)
            if (not (ext is None)):
                raise RuntimeError(xa_cat4("acr-cfg-a64: unpolled external tail-jump in ", fn_name, " -> ", str(ext)))
            else:
                return xa_acr_a64_check_entry_tail(xa_append_fast(al_at(succs_v, u), rest), xa_sb_put(u, True, seen), succs_v, ext_v, fn_name)

# Verify post-RA AArch64 machine CFG of one user function using optional jump-table map jtbl-map:
# reject any poll-free cycle or unpolled external tail-jump, returning (cons t max-nonpoll-insts).
def xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir_list, jtbl_map):
    if (ir_list is None):
        raise RuntimeError(("acr-cfg-a64: empty IR for " + fn_name))
    else:
        cold_map = xa_acr_a64_scan_cold_stubs(ir_list, {})
        addr_refs0 = xa_acr_a64_scan_addr_refs(ir_list, {})
        sr = xa_acr_a64_cfg_split(ir_list, 0, 0, None, None, {}, None, {}, cold_map, addr_refs0)
        raw_blks = nth(0, sr)
        lbl_map = nth(1, sr)
        addr_refs = nth(2, sr)
        raw_vec = xa_air_list_to_vec(raw_blks)
        nb = al_len(raw_vec)
        if (nb <= 0):
            raise RuntimeError(("acr-cfg-a64: no machine blocks for " + fn_name))
        else:
            rr = xa_acr_a64_cfg_resolve(raw_vec, 0, nb, lbl_map, jtbl_map, fn_name, None, None, None)
            icnt_v = nth(0, rr)
            succs_v = nth(1, rr)
            ext_v = nth(2, rr)
            roots = xa_acr_a64_collect_roots(raw_vec, 0, nb, addr_refs, None)
            _e = xa_acr_a64_check_entry_tail(roots, {}, succs_v, ext_v, fn_name)
            mx = xa_acr_cfg_all_paths(
                0,
                nb,
                None,
                0,
                icnt_v,
                succs_v,
                fn_name,
                "acr-cfg-a64: poll-free cycle detected in "
            )
            if (mx > 100000):
                raise RuntimeError(xa_cat4("acr-cfg-a64: straight-line non-poll bound exceeded in ", fn_name, " max=", str(mx)))
            else:
                return cons(True, mx)

# Verify post-RA AArch64 machine CFG of one user function without an external jump-table map.
def xa_acr_verify_post_ra_cfg_a64(fn_name, ir_list):
    return xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir_list, None)

# Returns t when v is an exact integer (not an f64 float, NaN, or non-number).
# local
def xa_acr_a64_int_p(v):
    return (numberp(v) and al_bool((not f64p(v))))

# Conservative upper bound on the stack bytes one compiled AArch64 function claims below its entry sp:
# stp-pre to sp, sub-i/sub-i12 from sp. Fails closed on unresolvable SP decrements (sub-ext/sub-r/subs-*)
# or malformed/non-integer/out-of-range immediates or >1 GiB frame accumulation so no entry can bypass the guard page.
# local
def xa_acr_a64_user_frame_bytes(ir_list, acc):
    if (ir_list is None):
        return acc
    else:
        ins = head(ir_list)
        op = (head(ins) if pairp(ins) else None)
        add = ((
            lambda imm:
                (raise_err("acr-compile-a64: malformed stp-pre sp immediate") if ((not al_truthy(xa_acr_a64_int_p(imm))) or (imm < -64) or (imm > 63)) else (((0 - imm) * 8) if (imm < 0) else 0))
        )(nth(4, ins)) if (al_eq(op, sym("stp-pre")) and al_equal(nth(3, ins), 31)) else ((
            lambda imm:
                (
                    raise_err("acr-compile-a64: malformed sub-i sp immediate")
                    if ((not al_equal(nth(2, ins), 31)) or
                        (not al_truthy(xa_acr_a64_int_p(imm))) or
                        (imm < 0) or
                        (imm > 4095))
                    else imm
                )
        )(nth(3, ins)) if (al_eq(op, sym("sub-i")) and al_equal(nth(1, ins), 31)) else ((
            lambda pg:
                (
                    raise_err("acr-compile-a64: malformed sub-i12 sp immediate")
                    if ((not al_equal(nth(2, ins), 31)) or
                        (not al_truthy(xa_acr_a64_int_p(pg))) or
                        (pg < 0) or
                        (pg > 4095))
                    else (pg * 4096)
                )
        )(nth(3, ins)) if (al_eq(op, sym("sub-i12")) and al_equal(nth(1, ins), 31)) else (raise_err(("acr-compile-a64: unresolvable dynamic sp update: " + str(op))) if ((al_eq(op, sym("sub-ext")) or
                al_eq(op, sym("add-ext")) or
                al_eq(op, sym("sub-r")) or
                al_eq(op, sym("subs-i")) or
                al_eq(op, sym("subs-i12"))) and
            al_equal(nth(1, ins), 31)) else 0))))
        next = (acc + add)
        if (next > 1073741824):
            raise RuntimeError("acr-compile-a64: frame stack claim exceeds 1 GiB limit")
        else:
            return xa_acr_a64_user_frame_bytes(tail(ir_list), next)

# Larger of the running maximum frame claim mf and the claim of one compiled AArch64 function IR.
# local
def xa_acr_a64_max_frame(mf, ir_list):
    fb = xa_acr_a64_user_frame_bytes(ir_list, 16)
    if (fb > mf):
        return fb
    else:
        return mf

# Rewrite normalized ACR .data so the quad after (label "acr_max_frame") holds mf; fails closed
# when the label or its quad is missing (the runtime would otherwise size the guard for a 0 frame).
# local
def xa_acr_a64_patch_max_frame(xs, mf, acc):
    if (xs is None):
        raise RuntimeError("acr-compile-a64: acr_max_frame missing from the ACR runtime .data")
    elif (pairp(head(xs)) and
        al_equal(head(head(xs)), 0) and
        al_equal(nth(1, head(xs)), "acr_max_frame")):
        if (pairp(tail(xs)) and pairp(head(tail(xs))) and al_equal(head(head(tail(xs))), 46)):
            return xa_append_fast(reverse(acc), cons(head(xs), cons([46, mf], tail(tail(xs)))))
        else:
            raise RuntimeError("acr-compile-a64: acr_max_frame is not followed by a quad")
    else:
        return xa_acr_a64_patch_max_frame(tail(xs), mf, cons(head(xs), acc))

# Walk newly prepended cmod data entries (from cur down to stop-tail) and map each xjtbl_* label
# to its list of target label strings for exact post-RA AArch64 jump-table CFG verification.
# local
def xa_acr_a64_extract_jtbls(cur, stop_tail, tgts, acc):
    if ((cur is None) or al_eq(cur, stop_tail)):
        return acc
    else:
        it = head(cur)
        op = (head(it) if pairp(it) else -1)
        if al_num_eq(op, 47):
            return xa_acr_a64_extract_jtbls(tail(cur), stop_tail, cons(nth(1, it), tgts), acc)
        elif (al_num_eq(op, 0) and
            stringp(nth(1, it)) and
            al_truthy(xa_acr_a64_starts_with_p(nth(1, it), "xjtbl_"))):
            return xa_acr_a64_extract_jtbls(tail(cur), stop_tail, None, xa_sb_put(nth(1, it), tgts, acc))
        else:
            return xa_acr_a64_extract_jtbls(tail(cur), stop_tail, None, acc)

# Run post-RA AArch64 preemption CFG verification on one compiled user function when preempt-p is truthy.
# local
def xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p):
    if (preempt_p is None):
        return True
    else:
        vr = xa_acr_verify_post_ra_cfg_a64_opts(fname, ir_list, jtbl_map)
        if (pairp(vr) and al_truthy(head(vr))):
            return True
        else:
            raise RuntimeError(("acr-compile-a64: post-RA AArch64 CFG verification failed in " + fname))

# Compile a list of user AIR-L functions to AArch64 IR via stock xa-be-a64-compile-fn-with-tgt-sv,
# verify post-RA CFG when preempt-p is truthy, track the max frame size, and stream into one chunk.
# local
def xa_acr_a64_compile_user_loop(funcs, fn_lbl_map, data_map, cmod, preempt_p, target, sst, mf, sv_m):
    if (funcs is None):
        return [xa_be_a64_stream_finish_chunk(sst), cmod, mf]
    else:
        afn = head(funcs)
        fname = xa_air_fn_name(afn)
        old_data = xa_cmod_xcmdata(cmod)
        res = xa_be_a64_compile_fn_with_tgt_sv(afn, fn_lbl_map, data_map, cmod, None, None, target, sv_m)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list0 = nth(0, payload)
            ir_list = (xa_acr_inline_poll_a64(ir_list0, fname) if al_truthy(preempt_p) else ir_list0)
            new_cmod = nth(1, payload)
            jtbl_map = (
                xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {})
                if al_truthy(preempt_p)
                else None
            )
            xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p)
            return xa_acr_a64_compile_user_loop(tail(funcs), fn_lbl_map, data_map, xa_be_a64_cmod_reset_code(new_cmod), preempt_p, target, xa_be_a64_stream_add_fn_ir(xa_be_a64_qs_guard_fn_ir(ir_list, new_cmod, cmod), 0, sst), xa_acr_a64_max_frame(mf, ir_list), sv_m)

# Parallel AArch64 ACR user codegen worker: compiles, post-RA verifies, tracks max frame, and packs one chunk.
def xa_acr_a64_par_compile_user_chunk(task):
    base_id = nth(0, task)
    chunk_funcs = nth(1, task)
    cmod = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    preempt_p = nth(5, task)
    sv_m = nth(6, task)
    m0 = xa_be_a64_cmod_chunk_init(cmod, base_id)
    r = xa_acr_a64_compile_user_loop(chunk_funcs, fn_lbl_map, data_map, m0, preempt_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), 0, sv_m)
    return xa_air_ok(r)

# Fold the maximum frame byte claim across all parallel AArch64 worker chunk results.
# local
def xa_acr_a64_fold_chunk_mf(res_vec, i, n, mf):
    if (i >= n):
        return mf
    else:
        cr = al_at(res_vec, i)
        if al_truthy(xa_air_err_p(cr)):
            raise RuntimeError(tail(cr))
        else:
            cmf = nth(2, tail(cr))
            return xa_acr_a64_fold_chunk_mf(res_vec, al_wrap((i + 1)), n, (cmf if (cmf > mf) else mf))

# Compile a possibly empty list of user AIR-L functions into (list chunks cmod max-frame-bytes),
# parallelizing across pmap-vec workers when >= 16 functions exist.
# local
def xa_acr_a64_compile_user_chunks(funcs, fn_lbl_map, data_map, cmod, preempt_p, target, mf, sv_m):
    if (funcs is None):
        return [None, cmod, mf]
    else:
        nfuncs = xa_list_len(funcs)
        if ((nfuncs >= 16) and (xa_cmod_sandbox_p(cmod) is None)):
            nworkers = (8 if (nfuncs >= 24) else 4)
            cmodw = xa_air_strip_cmod_worker(cmod, xa_cmod_xcmprof(cmod))
            id0 = xa_cmod_xcmid(cmod)
            id_step = 10000000
            tasks = xa_air_split_chunks_rr(funcs, nworkers, id0, id_step, cmodw, fn_lbl_map, data_map, preempt_p, sv_m)
            res_vec = pmap_vec(xa_acr_a64_par_compile_user_chunk, tasks)
            mf1 = xa_acr_a64_fold_chunk_mf(res_vec, 0, nworkers, mf)
            new_id = (id0 + ((nworkers + 1) * id_step))
            mres = xa_be_a64_par_merge_packed_res(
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
            )
            if al_truthy(xa_air_err_p(mres)):
                raise RuntimeError(tail(mres))
            else:
                pl = tail(mres)
                return [nth(0, pl), nth(1, pl), mf1]
        else:
            r = xa_acr_a64_compile_user_loop(funcs, fn_lbl_map, data_map, cmod, preempt_p, target, xa_be_a64_stream_new(0, None), mf, sv_m)
            return [[nth(0, r)], nth(1, r), nth(2, r)]

# Route AArch64 rt_gc_entry's bl from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
# local
def xa_acr_a64_gc_run_gate(ir, seen, acc):
    if (ir is None):
        if al_truthy(seen):
            return reverse(acc)
        else:
            raise RuntimeError("acr-compile-a64: rt_gc_entry bl to rt_gc_run missing")
    elif al_equal(head(ir), [sym("bl"), "rt_gc_run"]):
        return xa_acr_a64_gc_run_gate(tail(ir), True, cons([sym("bl"), "rt_acr_gc_run"], acc))
    else:
        return xa_acr_a64_gc_run_gate(tail(ir), seen, cons(head(ir), acc))

# Compile user Alien forms with the bundled ACR green-actor runtime into a packed Linux AArch64
# static ELF64 binary. Runs the shared ACR front half (stage 1 + audit/rewrite/preempt pass), validates
# the AArch64 ACR manifest + ASM IR, live-lowers only reachable optional Alien-S v2 routines for "aarch64",
# verifies AIR + ASM call signatures + post-RA AArch64 CFG, tree-shakes stock AArch64 RT, and links packed ELF64.
# caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-a64-link` capture.
# !caps: (!jit !io !try)
def xa_acr_compile_user_forms_a64(forms, o2_p, preempt_p, caps_str, contracts, dbg):
    fr = xa_acr_front_opts(
        forms,
        o2_p,
        preempt_p,
        "acr-compile-a64: JIT-host compilation is not supported by the ACR runtime",
        caps_str,
        contracts,
        dbg
    )
    top_fn = nth(0, fr)
    fn_lbl_map0 = nth(1, fr)
    cmod0b = nth(2, fr)
    data_map = nth(3, fr)
    lmod1 = nth(4, fr)
    bclo_refs1 = nth(5, fr)
    fn_lbl_map = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map0))))
    a64_asm_ir = xa_acr_a64_full_asm_ir()
    man = xa_acr_a64_manifest(a64_asm_ir)
    manifest = xa_acr_prepare_manifest(man)
    stock_raw = tail(manifest)
    vr = head(manifest)
    if (not al_truthy(xa_acr_ok_p(vr))):
        raise RuntimeError(tail(vr))
    elif (not (xa_acr_man_bridge_map(man) is None)):
        raise RuntimeError("acr-compile-a64: unexpected bridge-map in bundled AArch64 ACR runtime manifest")
    else:
        vv = tail(vr)
        opt_data = nth(0, vv)
        opt_rforms0 = nth(1, vv)
        opt_sigs = nth(2, vv)
        opt_lbls = nth(3, vv)
        data_norm0 = nth(5, vv)
        user_lfuncs = xa_air_mod_funcs(lmod1)
        u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None)
        has_st_put = xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs0)
        has_st_take = xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs0)
        opt_user_refs0 = xa_acr_add_stash_opt_refs(
            u_refs0,
            (u_refs0 if (bclo_refs1 is None) else xa_rev_prepend(bclo_refs1, u_refs0))
        )
        opt_user_refs1 = cons("rt_acr_gc_run", opt_user_refs0)
        opt_user_refs = (cons("rt_acr_poll_slow", opt_user_refs1) if al_truthy(preempt_p) else opt_user_refs1)
        asm_opt_refs = xa_acr_scan_a64_asm_refs(a64_asm_ir, None)
        shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, "aarch64")
        opt_rforms = nth(0, shaken)
        data_norm = nth(1, shaken)
        merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw))
        merged_lbls = xa_acr_merge_map(opt_lbls, nth(3, stock_raw))
        opt_fns0 = xa_air_rt_lower_routines(opt_rforms, nth(3, shaken), merged_sigs)
        opt_fns = xa_air_l_fix_effects_opts(opt_fns0, True)
        _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man))
        opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, ["privileged"])
        ver = xa_acr_verify_mod_par(opt_lmod, True)
        if (nth(0, ver) is None):
            raise RuntimeError(("acr-compile-a64: optional AIR verification failed: " + xa_be_a64_join_errs(nth(1, ver))))
        else:
            cmod0p = xa_be_a64_cmod_with_dotprod(
                xa_be_a64_cmod_with_lse(
                    xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b),
                    xa_be_a64_cli_lse_p()
                ),
                xa_be_a64_cli_dotprod_p()
            )
            f_sp = xa_air_split_top_fn(user_lfuncs, top_fn, xa_cmod_xcmfuns(cmod0p), None, None)
            ra_tgt = xa_air_ra_target_a64()
            sv_m = xa_be_a64_compute_sv_lbls(user_lfuncs, fn_lbl_map)
            u_pr = xa_acr_a64_compile_user_chunks(head(f_sp), fn_lbl_map, data_map, cmod0p, preempt_p, ra_tgt, 0, sv_m)
            u_chunks = nth(0, u_pr)
            cmod0c1 = nth(1, u_pr)
            t_pr = xa_acr_a64_compile_user_chunks(tail(f_sp), fn_lbl_map, data_map, cmod0c1, preempt_p, ra_tgt, nth(2, u_pr), sv_m)
            top_chunks = nth(0, t_pr)
            cmod0c = nth(1, t_pr)
            mf = nth(2, t_pr)
            bclo_tbl = xa_air_rt_bclo_table()
            bclo_refs2 = xa_be_a64_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c))
            bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, None)
            u_refs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0), None)
            asm_refs = xa_acr_rt_stock_asm_refs()
            u_refs = (u_refs1 if (asm_refs is None) else xa_append_fast(asm_refs, u_refs1))
            extra_roots = xa_append_fast(u_refs, xa_be_a64_extra_roots(cmod0c, bclo_flbls, None))
            rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts("aarch64", None, extra_roots, None)
            rt_mod = head(rt_pr)
            rt_fn_lbl_map = tail(rt_pr)
            bclo_refs3 = xa_be_a64_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c))
            rt_mod_data = xa_air_mod_data(rt_mod)
            rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, {})
            cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c)
            rt_res = xa_be_a64_compile_mod_packed_par(xa_air_mod_funcs(rt_mod), rt_fn_lbl_map, rt_dm, cmod0r, None, None)
            rt_pl = (raise_err(tail(rt_res)) if al_truthy(xa_air_err_p(rt_res)) else tail(rt_res))
            rt_chunks = nth(0, rt_pl)
            cmod1 = xa_be_a64_cmod_reset_code(nth(1, rt_pl))
            opt_dm = xa_be_a64_build_data_map_loop(opt_data, {})
            cmod1p = xa_air_preintern_data_loop(opt_data, cmod1)
            opt_res = xa_be_a64_compile_mod_packed_par(opt_fns, merged_lbls, opt_dm, cmod1p, None, None)
            opt_pl = (raise_err(tail(opt_res)) if al_truthy(xa_air_err_p(opt_res)) else tail(opt_res))
            opt_chunks = nth(0, opt_pl)
            cmod2 = xa_be_a64_cmod_reset_code(nth(1, opt_pl))
            st_a64_0 = (
                [[sym("lbl"), "rt_b_recv_stash_put"], [sym("b"), "rt_acr_recv_stash_put"]]
                if al_truthy(has_st_put)
                else None
            )
            st_a64 = (
                xa_append_fast(
                    st_a64_0,
                    [[sym("lbl"), "rt_b_recv_stash_take"], [sym("b"), "rt_acr_recv_stash_take"]]
                )
                if al_truthy(has_st_take)
                else st_a64_0
            )
            asm_chunk = xa_be_a64_stream_finish_chunk(
                xa_be_a64_stream_add_fn_ir(
                    xa_append_fast(st_a64, xa_acr_shake_asm(a64_asm_ir, sym("lbl"), shaken)),
                    0,
                    xa_be_a64_stream_new(0, None)
                )
            )
            ipr = xa_be_a64_init_program_ir(cmod2, top_fn, fn_lbl_map)
            modf = head(ipr)
            init_ir = tail(ipr)
            bclo_refs_f = xa_be_a64_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(None, modf))
            jit_stubs = xa_be_a64_unused_jit_cli_stubs(rt_mod)
            pfx_ir = xa_append_fast(xa_acr_a64_gc_run_gate(xa_be_a64_trampoline_ir(), None, None), jit_stubs)
            pfx_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(pfx_ir, 0, xa_be_a64_stream_new(0, None)))
            init_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(init_ir, 0, xa_be_a64_stream_new(0, None)))
            code_chunks = cons(
                pfx_chunk,
                xa_append_fast(
                    rt_chunks,
                    xa_append_fast(opt_chunks, cons(asm_chunk, xa_append_fast(u_chunks, cons(init_chunk, top_chunks))))
                )
            )
            rt_data = xa_be_a64_rt_data_for_opts(bclo_refs_f, None)
            data_split = xa_acr_uring_split_data(data_norm)
            acr_data = cons(
                [sym("align8")],
                xa_be_a64_x86data_to_a64_loop(xa_acr_a64_patch_max_frame(head(data_split), mf, None), None)
            )
            udata = xa_be_a64_x86data_to_a64_loop(xa_append_fast(xa_build_user_data(modf), tail(data_split)), None)
            return xa_dwarf_a64_link(modf, code_chunks, rt_data, xa_append_fast(acr_data, udata), None)

# Compile user Alien forms with the preemptive AArch64 ACR runtime at -O1 into a packed ELF64.
# !caps: (!jit !io !try)
def xa_acr_compile_a64_elf_packed(forms):
    return xa_acr_compile_user_forms_a64(forms, None, True, "all", None, None)

# Compile user Alien forms with the preemptive AArch64 ACR runtime at -O2 into a packed ELF64.
# !caps: (!jit !io !try)
def xa_acr_compile_a64_elf_o2_packed(forms):
    return xa_acr_compile_user_forms_a64(forms, True, True, "all", None, None)

# Compile user Alien forms with the cooperative (no-preempt ablation) AArch64 ACR runtime at -O1.
# !caps: (!jit !io !try)
def xa_acr_compile_a64_elf_coop_packed(forms):
    return xa_acr_compile_user_forms_a64(forms, None, None, "all", None, None)

# Options entry of the AArch64 ACR ELF build, with the arguments of `xa-acr-compile-elf-opts`; `-g` flags the module
# `:dbg` as the stock AArch64 `-g` build does and returns the ELF bytes with DWARF 4, AArch64 CFI and `.symtab`.
# !caps: (!jit !io !fs-ro !try)
def xa_acr_compile_a64_elf_opts(forms, o2_p, preempt_p, rt_qos_p, caps_str, contracts, dbg):
    r = xa_acr_compile_user_forms_a64((xa_acr_rt_qos_stamp_forms(forms) if al_truthy(rt_qos_p) else forms), o2_p, preempt_p, (caps_str if stringp(caps_str) else "all"), contracts, al_bool((not (dbg is None))))
    if (dbg is None):
        return r
    elif (vecp(r) and al_eq(al_at(r, 0), sym("xa-dwarf-capture"))):
        return xa_dwarf_elf_from_capture(r, dbg, True)
    else:
        raise RuntimeError("-g: internal error: the ACR AArch64 pipeline dropped the debug-info request")

# Assert that xa-acr-verify-post-ra-cfg-a64 rejects a mutant AArch64 IR list fail-closed.
# local
# !caps: !try
def xa_acr_a64_st_expect_cfg_err(label, fn_name, ir):
    r = xa_try((lambda : xa_acr_verify_post_ra_cfg_a64(fn_name, ir)))
    if al_eq(al_at(r, 0), sym("ok")):
        raise RuntimeError(("acr-a64-selftest: expected CFG reject for " + label + ", but passed"))
    else:
        return True

# Like xa-acr-a64-st-expect-cfg-err, verifying with the exact jump-table map jm and requiring an acr-cfg-a64 reject
# whose message contains needle.
# local
# !caps: !try
def xa_acr_a64_st_expect_cfg_err_jt(label, fn_name, ir, jm, needle):
    r = xa_try((lambda : xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir, jm)))
    if (al_eq(al_at(r, 0), sym("err")) and
        al_truthy(xa_acr_a64_starts_with_p(al_at(r, 1), "acr-cfg-a64:")) and
        (string_find(al_at(r, 1), needle, 0) >= 0)):
        return True
    else:
        raise RuntimeError(("acr-a64-selftest: expected CFG reject containing \"" + needle + "\" for " + label + ": " + format_sexp(r)))

# Lower optional ACR routines for target td and verify AIR together with PAL routines when td uses PAL syscall bridges.
# local
def xa_acr_a64_lower_and_verify_opt(man, opt_data, opt_rforms, merged_sigs, td):
    opt_fns0 = xa_air_rt_lower_routines(opt_rforms, td, merged_sigs)
    pal_fns = (
        xa_air_rt_lower_routines(xa_air_rt_pal_routines(), td, merged_sigs)
        if al_truthy(xa_air_rt_target_pal_sys_p(td))
        else None
    )
    all_fns = xa_air_l_fix_effects_opts(xa_append_fast(opt_fns0, pal_fns), True)
    opt_fns = xa_acr_a64_take_n(all_fns, xa_list_len(opt_fns0), None)
    _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man))
    vdata = (
        xa_append_fast(
            opt_data,
            head(xa_air_rt_split_mod_items(
                xa_append_fast(xa_air_rt_pal_data(), xa_append_fast(xa_air_rt_w1s_data(), xa_air_rt_w2s_data())),
                None,
                None
            ))
        )
        if al_truthy(xa_air_rt_target_pal_sys_p(td))
        else opt_data
    )
    vmod = xa_air_mk_mod(xa_acr_man_name(man), vdata, all_fns, ["privileged"])
    ver = xa_air_verify_mod_opts(vmod, True)
    if (nth(0, ver) is None):
        raise RuntimeError(("acr-compile-a64: optional AIR verification failed: " + xa_be_a64_join_errs(nth(1, ver))))
    else:
        return cons(opt_fns, xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, ["privileged"]))

# Return the first n elements of xs tail-recursively.
# local
def xa_acr_a64_take_n(xs, n, acc):
    if ((n <= 0) or (xs is None)):
        return reverse(acc)
    else:
        return xa_acr_a64_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Compile user AIR-L functions to AArch64 IR lists for an ACR object, verifying the post-RA preemption CFG
# when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
# local
def xa_acr_a64_obj_compile_user(funcs, fn_lbl_map, data_map, cmod, preempt_p, ra_tgt, sv_m, irs, mf):
    if (funcs is None):
        return [cmod, irs, mf]
    else:
        afn = head(funcs)
        fname = xa_air_fn_name(afn)
        old_data = xa_cmod_xcmdata(cmod)
        res = xa_be_a64_compile_fn_with_tgt_sv(afn, fn_lbl_map, data_map, cmod, None, None, ra_tgt, sv_m)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list0 = nth(0, payload)
            ir_list = (xa_acr_inline_poll_a64(ir_list0, fname) if al_truthy(preempt_p) else ir_list0)
            new_cmod = nth(1, payload)
            jtbl_map = (
                xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {})
                if al_truthy(preempt_p)
                else None
            )
            xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p)
            return xa_acr_a64_obj_compile_user(tail(funcs), fn_lbl_map, data_map, xa_be_a64_cmod_reset_code(new_cmod), preempt_p, ra_tgt, sv_m, cons(ir_list, irs), xa_acr_a64_max_frame(mf, ir_list))

# Point the AArch64 `<pfx>alien_lib_shutdown` lifecycle wrapper at rt_acr_lib_shutdown when gate-p (every ACR library),
# which stops and joins every ACR thread before the stock teardown (or fails closed with -1).
def xa_acr_lib_shutdown_gate_a64(gate_p, ir, acc):
    if (not al_truthy(gate_p)):
        return ir
    elif (ir is None):
        return reverse(acc)
    elif al_equal(head(ir), [sym("b"), "rt_lib_shutdown"]):
        return xa_acr_lib_shutdown_gate_a64(gate_p, tail(ir), cons([sym("b"), "rt_acr_lib_shutdown"], acc))
    else:
        return xa_acr_lib_shutdown_gate_a64(gate_p, tail(ir), cons(head(ir), acc))

# Validate and resolve a target descriptor for AArch64 ACR .o emission, rejecting unknown and non-AArch64 targets.
def xa_acr_a64_check_obj_target(td):
    td1 = (xa_tgt_lookup(td) if stringp(td) else td)
    if (td1 is None):
        raise RuntimeError(("acr-compile-a64-obj: unknown target: " + str(td)))
    elif (not al_equal(xa_tgt_isa(td1), "aarch64")):
        raise RuntimeError(("acr-compile-a64-obj: not an AArch64 target: " + str(td)))
    elif (not (al_truthy(xa_tgt_apple_p(td1)) or
        al_truthy(xa_tgt_linux_p(td1)) or
        al_truthy(xa_tgt_android_p(td1)))):
        raise RuntimeError(("acr-compile-a64-obj: ACR is not supported on target " + xa_tgt_name(td1) + " (supported AArch64 ACR targets: aarch64-linux, aarch64-linux-android, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"))
    else:
        return td1

# Compile user Alien forms with the AArch64 ACR runtime into a relocatable .o (Mach-O on Apple with the kqueue
# reactor, pthread trampoline and zero svc; ELF64 on Linux; ELF64 on Android with the Linux epoll reactor, Bionic
# pthread_create threads and zero TPIDR_EL0 writes). Mirrors xa-acr-compile-user-forms-a64 (optional
# routine shaking, post-RA CFG checks, acr_max_frame patch) and xa-obj-finish-a64 (object layout, .bss split);
# nursery-bytes (--gc-size, xa-obj-main-nursery-bytes-td) sizes the main TC nursery of a non-library entry point.
# !caps: (!jit !io !try)
def xa_acr_compile_a64_obj_td(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes):
    return xa_acr_compile_a64_obj_td_fpc(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes, None)

# `xa-acr-compile-a64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
# !caps: (!jit !io !try)
def xa_acr_compile_a64_obj_td_fpc(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes, fp_contract):
    td0 = xa_acr_a64_check_obj_target(td)
    td1 = xa_acr_lib_td(td0, (lib_p if al_truthy(lib_p) else xa_tgt_ios_p(td0)))
    apple_p = xa_tgt_apple_p(td1)
    android_p = xa_tgt_android_p(td1)
    pthread_p = (apple_p if al_truthy(apple_p) else android_p)
    lib_p1 = (lib_p if al_truthy(lib_p) else xa_tgt_ios_p(td1))
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    s1 = xa_air_m4b_stage1_user_mt_fpc(
        forms,
        "all",
        True,
        True,
        o2_p,
        xa_mt_opts_mk_cli(td1, True, lib_p1, pfx, None, None, xa_be_a64_cli_lse_p()),
        preempt_p,
        fp_contract
    )
    top_fn = nth(0, s1)
    fn_lbl_map0 = nth(1, s1)
    cmod0b = nth(2, s1)
    data_map = nth(3, s1)
    lmod0 = nth(4, s1)
    uses_jit_p = nth(5, s1)
    bclo_refs0 = nth(6, s1)
    if al_truthy(uses_jit_p):
        raise RuntimeError("acr-compile-a64-obj: JIT-host compilation is not supported by the ACR runtime")
    else:
        pass_res = xa_acr_audit_and_rewrite_mod(lmod0, cmod0b, bclo_refs0, preempt_p)
        lmod1 = nth(0, pass_res)
        bclo_refs1 = nth(1, pass_res)
        fn_lbl_map = xa_acr_all_bclo_fn_lbls(fn_lbl_map0)
        a64_asm_ir = xa_acr_a64_full_asm_ir_for(td1)
        man = xa_acr_a64_manifest_for(a64_asm_ir, td1)
        manifest = xa_acr_prepare_manifest(man)
        stock_raw = tail(manifest)
        vr = head(manifest)
        if (not al_truthy(xa_acr_ok_p(vr))):
            raise RuntimeError(tail(vr))
        elif (not (xa_acr_man_bridge_map(man) is None)):
            raise RuntimeError("acr-compile-a64-obj: unexpected bridge-map in bundled AArch64 ACR runtime manifest")
        else:
            vv = tail(vr)
            opt_data = nth(0, vv)
            opt_rforms0 = nth(1, vv)
            opt_sigs = nth(2, vv)
            opt_lbls = nth(3, vv)
            data_norm0 = nth(5, vv)
            user_lfuncs = xa_air_mod_funcs(lmod1)
            u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None)
            opt_user_refs = xa_acr_lib_user_refs(
                lib_p1,
                xa_acr_add_core_opt_roots(
                    preempt_p,
                    (u_refs0 if (bclo_refs1 is None) else xa_rev_prepend(bclo_refs1, u_refs0))
                )
            )
            asm_opt_refs = xa_acr_scan_a64_asm_refs(a64_asm_ir, None)
            shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, td1)
            opt_rforms = nth(0, shaken)
            data_norm = nth(1, shaken)
            merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw))
            merged_lbls = xa_acr_lib_lbls(lib_p1, xa_acr_merge_map(opt_lbls, nth(3, stock_raw)))
            lv_pr = xa_acr_a64_lower_and_verify_opt(man, opt_data, opt_rforms, merged_sigs, td1)
            opt_fns = head(lv_pr)
            opt_lmod = tail(lv_pr)
            cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b)
            ra_tgt = xa_air_ra_target_a64()
            sv_m = xa_be_a64_compute_sv_lbls(user_lfuncs, fn_lbl_map)
            ur = xa_acr_a64_obj_compile_user(user_lfuncs, fn_lbl_map, data_map, cmod0p, preempt_p, ra_tgt, sv_m, None, 0)
            cmod0c = nth(0, ur)
            u_irs = reverse(nth(1, ur))
            mf = nth(2, ur)
            bclo_tbl = xa_air_rt_bclo_table()
            bclo_refs2 = xa_be_a64_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c))
            bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, None)
            u_refs1 = xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0)
            asm_refs = xa_acr_rt_stock_asm_refs()
            u_refs = (u_refs1 if (asm_refs is None) else xa_append_fast(asm_refs, u_refs1))
            ffi = xa_cmod_ffi(cmod0b)
            exts = (head(ffi) if pairp(ffi) else None)
            exps = (tail(ffi) if pairp(ffi) else None)
            cbs = xa_ffi_collect_callbacks(cmod0b)
            has_ffi = (
                al_bool((not (exps is None))) or
                (al_bool((not (exts is None))) or al_bool((not (cbs is None))))
            )
            eb_roots = (xa_ffi_eb_rt_roots() if al_truthy(lib_p1) else None)
            extra_roots = xa_obj_a64_darwin_main_roots(
                apple_p,
                lib_p1,
                xa_append_fast(
                    eb_roots,
                    xa_append_fast(u_refs, xa_obj_rt_roots_for(cmod0c, lib_p1, has_ffi, bclo_flbls))
                )
            )
            rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts(td1, None, extra_roots, None)
            rt_mod = head(rt_pr)
            rt_fn_lbl_map = xa_acr_lib_rt_lbls(lib_p1, merged_lbls, tail(rt_pr))
            bclo_refs3 = xa_be_a64_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c))
            rt_mod_data = xa_air_mod_data(rt_mod)
            rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, {})
            cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c)
            pswap = xa_obj_a64_apple_pthread_swap(pthread_p, xa_air_mod_funcs(rt_mod))
            rt_fns = head(pswap)
            rr = xa_obj_a64_compile_fns(rt_fns, rt_fn_lbl_map, rt_dm, cmod0r, ra_tgt, None)
            cmod1 = head(rr)
            rt_irs = tail(rr)
            opt_dm = xa_be_a64_build_data_map_loop(opt_data, {})
            cmod1p = xa_air_preintern_data_loop(opt_data, cmod1)
            or1 = xa_obj_a64_compile_fns(opt_fns, merged_lbls, opt_dm, cmod1p, ra_tgt, None)
            cmod2 = head(or1)
            opt_irs = tail(or1)
            ipr = xa_be_a64_init_program_ir(cmod2, top_fn, fn_lbl_map)
            modf = head(ipr)
            init_ir = tail(ipr)
            bclo_refs_f = xa_be_a64_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(None, modf))
            tramp_ir = xa_append_fast(
                xa_acr_a64_gc_run_gate(xa_obj_a64_rt_tramps(pthread_p, (lib_p1 if al_truthy(lib_p1) else has_ffi)), None, None),
                tail(pswap)
            )
            exp_ir = xa_obj_a64_emit_tramps_indexed(
                exps,
                pfx,
                td1,
                fn_lbl_map,
                lib_p1,
                None,
                xa_be_a64_use_lse_p(cmod0b),
                None
            )
            cb_ir = xa_be_a64_emit_callback_tramps_lse(cbs, lib_p1, td1, fn_lbl_map, xa_be_a64_use_lse_p(cmod0b))
            sa_p = xa_obj_sa_anchor_p(lib_p1, exps, cbs)
            main_ir0 = (None if al_truthy(lib_p1) else (xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(fn_lbl_map), td1, nursery_bytes) if al_truthy(apple_p) else xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(fn_lbl_map), nursery_bytes)))
            entry_ir = (xa_acr_lib_shutdown_gate_a64(True, xa_be_a64_emit_lib_lifecycle_wrappers(pfx), None) if al_truthy(lib_p1) else (xa_obj_a64_sa_anchor_main(main_ir0) if al_truthy(sa_p) else main_ir0))
            code_all = xa_obj_flatten_irs_rev(
                [
                    entry_ir,
                    exp_ir,
                    cb_ir,
                    tramp_ir,
                    (None if al_truthy(apple_p) else xa_be_a64_emit_pthread_start_tramp()),
                    a64_asm_ir,
                    xa_obj_flatten_irs_rev(rt_irs, None),
                    xa_obj_flatten_irs_rev(opt_irs, None),
                    xa_obj_flatten_irs_rev(u_irs, None),
                    init_ir
                ],
                None
            )
            rt_split = xa_rt_bss_split(
                xa_append_fast(
                    xa_be_a64_rt_data_for_opts_tgt(bclo_refs_f, None, td1, None),
                    xa_be_a64_rt_data_pal(apple_p)
                ),
                sym("lbl"),
                sym("zeros")
            )
            data_split = xa_acr_uring_split_data(data_norm)
            acr_data = cons(
                [sym("align8")],
                xa_be_a64_x86data_to_a64_loop(
                    xa_acr_a64_patch_max_frame(head(data_split), (mf if (mf > 4096) else 4096), None),
                    None
                )
            )
            udata0 = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(modf), None)
            udata = xa_append_fast(
                (xa_append_fast(udata0, xa_obj_a64_sa_anchor_data()) if al_truthy(sa_p) else udata0),
                xa_be_a64_x86data_to_a64_loop(tail(data_split), None)
            )
            data_all = xa_append_fast(head(rt_split), xa_append_fast(acr_data, udata))
            exp_csyms = xa_obj_export_c_syms(exps, None)
            gdefs = (
                xa_append_fast(xa_ffi_lifecycle_names_for_tgt(pfx, td1), exp_csyms)
                if al_truthy(lib_p1)
                else cons("main", exp_csyms)
            )
            opts = [
                cons(sym("lib-p"), lib_p1),
                cons(sym("lib-pfx"), pfx),
                cons(sym("minos"), None),
                cons(sym("sdk"), None),
                cons(sym("bss-lbls"), tail(tail(rt_split)))
            ]
            bundle = xa_be_a64_emit_obj_bundle(code_all, data_all, head(tail(rt_split)), gdefs, None, td1, opts)
            acr_exts = xa_air_rt_pal_ext_names_loop(opt_rforms0, ["madvise", "_exit"])
            _xchk = xa_obj_check_exts(
                xa_obj_b_exts(bundle),
                xa_obj_str_set_loop(acr_exts, xa_obj_allowed_exts_td(exts, td1))
            )
            return cons((xa_obj_macho_emit(bundle) if al_truthy(apple_p) else xa_obj_elf_emit(bundle)), ffi)

# CLI entrypoint compiling an AArch64 ACR source file to a relocatable .o (e.g. Apple Mach-O with kqueue reactor);
# --gc-size sets the entry point's main nursery (16 KiB aligned on Apple).
# !caps: (!io !fs !try !jit)
def xa_acr_compile_a64_obj_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    defaults = map_put(map_put({}, "target", "aarch64-apple-darwin"), "lib-prefix", "")
    opts = xa_obj_cli_parse(av, defaults)
    tgt = opts.get("target")
    out_obj = opts.get("out-obj")
    file_path = opts.get("file")
    lib_p = al_bool((not (opts.get("lib") is None)))
    lib_pfx = opts.get("lib-prefix")
    o2 = opts.get("o2")
    _chk1 = (
        True
        if (stringp(out_obj) and (al_len(out_obj) > 0))
        else raise_err("xa-acr-compile-a64-obj-cli: missing --out-obj <path.o>")
    )
    _chk2 = (
        True
        if (stringp(file_path) and (al_len(file_path) > 0))
        else raise_err("xa-acr-compile-a64-obj-cli: missing --file <path.aln>")
    )
    _chk_ltc = (
        raise_err(("Target error: --acr cannot be combined with --lib-tc=" + opts.get("lib-tc")))
        if (not (opts.get("lib-tc") is None))
        else True
    )
    _chk_w64 = (
        raise_err("Target error: --acr cannot be combined with --win64-leaf-tier2")
        if al_truthy(opts.get("win64-leaf-tier2"))
        else True
    )
    _chk3 = xa_acr_a64_check_obj_target(tgt)
    forms = xa_obj_read_forms_loop([file_path], None)
    return xa_acr_obj_write_outputs(
        opts,
        out_obj,
        xa_acr_compile_a64_obj_td_fpc(forms, _chk3, o2, True, lib_p, lib_pfx, xa_obj_main_nursery_bytes_td(opts.get("gc-size"), _chk3), opts.get("fp-contract"))
    )

# Check that an AArch64 ASM IR list contains zero raw svc instructions.
# local
def xa_acr_a64_ir_has_svc_p(ir):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_eq(head(head(ir)), sym("svc"))):
        return True
    else:
        return xa_acr_a64_ir_has_svc_p(tail(ir))

# True when AArch64 ASM IR contains an `msr TPIDR_EL0` or an svc preceded by `movz x8, #n` for n in nums.
# local
def xa_acr_a64_ir_bad_android_p(ir, nums, prev):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_eq(head(head(ir)), sym("msr-tpidr"))):
        return True
    elif (pairp(head(ir)) and
        al_eq(head(head(ir)), sym("svc")) and
        pairp(prev) and
        al_eq(head(prev), sym("movz")) and
        al_equal(nth(1, prev), 8) and
        (not (member(nth(2, prev), nums) is None))):
        return True
    else:
        return xa_acr_a64_ir_bad_android_p(tail(ir), nums, head(ir))

# Check that Android uses permitted instructions and passes manifest and AIR verification.
# local
def xa_acr_a64_st_android():
    and_td = xa_tgt_lookup("aarch64-linux-android")
    and_asm_ir = xa_acr_a64_full_asm_ir_for(and_td)
    _and_ir = (
        raise_err("acr-a64-selftest: Android ACR ASM IR writes TPIDR_EL0 or issues a seccomp-blocked svc")
        if al_truthy(xa_acr_a64_ir_bad_android_p(and_asm_ir, [220, 435, 425, 426, 427, 441], None))
        else True
    )
    and_man = xa_acr_a64_manifest_for(and_asm_ir, and_td)
    and_vr = xa_acr_validate_manifest(and_man)
    _and_ok = (
        raise_err(("acr-a64-selftest: Android manifest failed: " + tail(and_vr)))
        if (not al_truthy(xa_acr_ok_p(and_vr)))
        else (
            lambda avv:
                (
                    lambda araw:
                        (
                            lambda asigs:
                                (
                                    lambda _alv:
                                        True
                                )(xa_acr_a64_lower_and_verify_opt(and_man, nth(0, avv), nth(1, avv), asigs, and_td))
                        )(xa_acr_merge_map(nth(2, avv), nth(2, araw)))
                )(xa_air_rt_full_raw_and_lbl_map())
        )(tail(and_vr))
    )
    return _and_ok

# Check that Darwin uses no svc instructions and passes manifest and AIR verification.
# local
def xa_acr_a64_st_darwin():
    darwin_td = xa_tgt_lookup("aarch64-apple-darwin")
    darwin_asm_ir = xa_acr_a64_full_asm_ir_for(darwin_td)
    _no_svc = (
        raise_err("acr-a64-selftest: Apple ACR ASM IR must contain zero svc instructions")
        if al_truthy(xa_acr_a64_ir_has_svc_p(darwin_asm_ir))
        else True
    )
    darwin_man = xa_acr_a64_manifest_for(darwin_asm_ir, darwin_td)
    darwin_vr = xa_acr_validate_manifest(darwin_man)
    _d_ok = (
        raise_err(("acr-a64-selftest: Darwin manifest failed: " + tail(darwin_vr)))
        if (not al_truthy(xa_acr_ok_p(darwin_vr)))
        else (
            lambda dvv:
                (
                    lambda stock_raw:
                        (
                            lambda dsigs:
                                (
                                    lambda _dlv:
                                        True
                                )(xa_acr_a64_lower_and_verify_opt(darwin_man, nth(0, dvv), nth(1, dvv), dsigs, darwin_td))
                        )(xa_acr_merge_map(nth(2, dvv), nth(2, stock_raw)))
                )(xa_air_rt_full_raw_and_lbl_map())
        )(tail(darwin_vr))
    )
    return _d_ok

# Check that polled CFGs verify and that poll bypasses fail closed.
# local
# !caps: !try
def xa_acr_a64_st_cfg_cases():
    pos_ir = [
        [sym("lbl"), "f_pos"],
        [sym("bl"), "rt_acr_poll"],
        [sym("lbl"), ".Lloop"],
        [sym("bl"), "rt_acr_poll"],
        [sym("subs-i"), 0, 0, 1],
        [sym("bcond"), "gt", ".Lloop"],
        [sym("ret")]
    ]
    p_ok = xa_acr_verify_post_ra_cfg_a64("f_pos", pos_ir)
    _m1 = xa_acr_a64_st_expect_cfg_err("poll-free-loop", "f_bad_loop", [
        [sym("lbl"), "f_bad_loop"],
        [sym("bl"), "rt_acr_poll"],
        [sym("lbl"), ".Lloop"],
        [sym("subs-i"), 0, 0, 1],
        [sym("bcond"), "gt", ".Lloop"],
        [sym("ret")]
    ])
    _m2 = xa_acr_a64_st_expect_cfg_err("unpolled-tail", "f_bad_tail", [[sym("lbl"), "f_bad_tail"], [sym("b"), "other_fn"]])
    _m3 = xa_acr_a64_st_expect_cfg_err("shield-bypass-dead-edge-into-pad", "f_shield", [
        [sym("lbl"), "f_shield"],
        [sym("adr-lbl"), 0, 90000002],
        [sym("bl"), "rt_acr_poll"],
        [sym("ret")],
        [sym("lbl"), 90000001],
        [sym("b"), 90000002],
        [sym("lbl"), 90000002],
        [sym("b"), "other_fn"]
    ])
    _m4 = xa_acr_a64_st_expect_cfg_err("polled-edge-into-pad", "f_polled_pad", [
        [sym("lbl"), "f_polled_pad"],
        [sym("adr-lbl"), 0, 90000002],
        [sym("bl"), "rt_acr_poll"],
        [sym("b"), 90000002],
        [sym("lbl"), 90000002],
        [sym("b"), "other_fn"]
    ])
    m5_ir = [
        [sym("lbl"), "f_jt_missing"],
        [sym("bl"), "rt_acr_poll"],
        [sym("lbl"), ".Ldisp"],
        [sym("adr-lbl"), 16, "xjtbl_9"],
        [sym("ldr-rx"), 16, 16, 0, 1],
        [sym("br"), 16],
        [sym("lbl"), "xjta_1"],
        [sym("ret")],
        [sym("lbl"), "xjtb_2"],
        [sym("b"), ".Ldisp"]
    ]
    _m5 = xa_acr_a64_st_expect_cfg_err_jt("jtbl-missing-table", "f_jt_missing", m5_ir, xa_sb_put("xjtbl_1", ["xjtb_2"], {}), "missing from .data metadata")
    _m5e = xa_acr_a64_st_expect_cfg_err_jt("jtbl-missing-table-empty-map", "f_jt_missing", m5_ir, {}, "missing from .data metadata")
    dt_ok = xa_acr_verify_post_ra_cfg_a64("f_dead_tramp", [
        [sym("lbl"), "f_dead_tramp"],
        [sym("bl"), "rt_acr_poll"],
        [sym("subs-i"), 0, 0, 7],
        [sym("bcond"), "ne", 90000040],
        [sym("b"), 90000042],
        [sym("lbl"), 90000039],
        [sym("b"), 90000040],
        [sym("lbl"), 90000042],
        [sym("b"), "other_fn"],
        [sym("lbl"), 90000040],
        [sym("bl"), "rt_b_map_get_raw"],
        [sym("b"), 90000042]
    ])
    jt_ok = xa_acr_verify_post_ra_cfg_a64_opts("f_jt", [
        [sym("lbl"), "f_jt"],
        [sym("bl"), "rt_acr_poll"],
        [sym("adr-lbl"), 16, "xjtbl_1"],
        [sym("ldr-rx"), 16, 16, 0, 1],
        [sym("br"), 16],
        [sym("lbl"), "xjtb_2"],
        [sym("b"), "other_fn"],
        [sym("lbl"), "xjtb_3"],
        [sym("ret")]
    ], xa_sb_put("xjtbl_1", ["xjtb_2", "xjtb_3"], {}))
    if (not (pairp(p_ok) and
        al_truthy(head(p_ok)) and
        pairp(dt_ok) and
        al_truthy(head(dt_ok)) and
        pairp(jt_ok) and
        al_truthy(head(jt_ok)))):
        raise RuntimeError("acr-a64-selftest: positive CFG check failed")
    else:
        return True

# Check frame-byte accounting, max-frame patching, and object target acceptance.
# local
# !caps: !try
def xa_acr_a64_st_frame_guard():
    fg_ir = [
        [sym("lbl"), "xfn_fg"],
        [sym("ldr-x"), 16, 28, 504],
        [sym("cmp-sp"), 31, 16],
        [sym("bcond"), "ls", "rt_sb_stack_err"],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("sub-i"), 31, 31, 4095],
        [sym("sub-i12"), 31, 31, 2],
        [sym("bl"), "rt_acr_poll"],
        [sym("ret")]
    ]
    fb = xa_acr_a64_user_frame_bytes(fg_ir, 16)
    expected_fb = (16 + (16 + (4095 + 8192)))
    mf = xa_acr_a64_max_frame(xa_acr_a64_max_frame(0, fg_ir), [[sym("ret")]])
    dn = xa_norm_insts(xa_acr_rt_data_ir())
    pd = xa_acr_a64_patch_max_frame(dn, 54321, None)
    miss = xa_try((lambda : xa_acr_a64_patch_max_frame([[0, "acr_other"], [46, 0]], 1, None)))
    miss_nil = xa_try((lambda : xa_acr_a64_patch_max_frame(None, 1, None)))
    bad_q = xa_try((lambda : xa_acr_a64_patch_max_frame([[0, "acr_max_frame"], [0, "other"]], 1, None)))
    bad_ext = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("sub-ext"), 31, 31, 16]], 16)))
    bad_aext = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("add-ext"), 31, 31, 16]], 16)))
    bad_subr = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("sub-r"), 31, 31, 16]], 16)))
    bad_subsi = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("subs-i"), 31, 31, 16]], 16)))
    bad_subsi12 = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("subs-i12"), 31, 31, 1]], 16)))
    bad_flt = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("sub-i"), 31, 31, 0.5]], 16)))
    bad_neg = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("sub-i"), 31, 31, -16]], 16)))
    bad_ovf = xa_try((lambda : xa_acr_a64_user_frame_bytes([[sym("sub-i12"), 31, 31, 1]], 1073741824)))
    ok_and = xa_try((lambda : xa_acr_a64_check_obj_target("aarch64-linux-android")))
    ok_and2 = xa_try((lambda : xa_acr_a64_check_obj_target("arm64-android")))
    bad_x64 = xa_try((lambda : xa_acr_a64_check_obj_target("x86-64-linux")))
    bad_wasm = xa_try((lambda : xa_acr_a64_check_obj_target("wasm32-wasi")))
    if (not (vecp(ok_and) and
        al_eq(al_at(ok_and, 0), sym("ok")) and
        al_truthy(xa_tgt_android_p(al_at(ok_and, 1))))):
        raise RuntimeError("acr-a64-selftest: aarch64-linux-android rejected by xa-acr-a64-check-obj-target")
    elif (not (vecp(ok_and2) and
        al_eq(al_at(ok_and2, 0), sym("ok")) and
        al_truthy(xa_tgt_android_p(al_at(ok_and2, 1))))):
        raise RuntimeError("acr-a64-selftest: arm64-android alias rejected by xa-acr-a64-check-obj-target")
    elif (vecp(bad_x64) and al_eq(al_at(bad_x64, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: x86-64-linux accepted by xa-acr-a64-check-obj-target")
    elif (vecp(bad_wasm) and al_eq(al_at(bad_wasm, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: wasm32-wasi accepted by xa-acr-a64-check-obj-target")
    elif (not al_equal(fb, expected_fb)):
        raise RuntimeError(("acr-a64-selftest: frame bytes " + (str(fb) + (" != " + str(expected_fb)))))
    elif (not al_equal(mf, expected_fb)):
        raise RuntimeError(("acr-a64-selftest: max frame " + (str(mf) + (" != " + str(expected_fb)))))
    elif (not al_truthy(xa_acr_c_quad_after_p(pd, "acr_max_frame", 54321))):
        raise RuntimeError("acr-a64-selftest: acr_max_frame was not patched")
    elif (vecp(miss) and al_eq(al_at(miss, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: missing acr_max_frame label accepted")
    elif (vecp(miss_nil) and al_eq(al_at(miss_nil, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: nil .data accepted")
    elif (vecp(bad_q) and al_eq(al_at(bad_q, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: non-quad successor accepted")
    elif (vecp(bad_ext) and al_eq(al_at(bad_ext, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: dynamic sub-ext sp update accepted")
    elif (vecp(bad_aext) and al_eq(al_at(bad_aext, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: dynamic add-ext sp update accepted")
    elif (vecp(bad_subr) and al_eq(al_at(bad_subr, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: dynamic sub-r sp update accepted")
    elif (vecp(bad_subsi) and al_eq(al_at(bad_subsi, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: dynamic subs-i sp update accepted")
    elif (vecp(bad_subsi12) and al_eq(al_at(bad_subsi12, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: dynamic subs-i12 sp update accepted")
    elif (vecp(bad_flt) and al_eq(al_at(bad_flt, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: fractional f64 immediate accepted")
    elif (vecp(bad_neg) and al_eq(al_at(bad_neg, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: negative sub-i immediate accepted")
    elif (vecp(bad_ovf) and al_eq(al_at(bad_ovf, 0), sym("ok"))):
        raise RuntimeError("acr-a64-selftest: >1GiB frame overflow accepted")
    else:
        return True

# Verify AArch64 inline preemption fast-path acceptance and fail-closed mutation rejection.
# local
# !caps: !try
def xa_acr_a64_st_inline_poll():
    loop_src = [
        [sym("lbl"), "xfn_a64_ip"],
        [sym("bl"), "rt_acr_poll"],
        [sym("lbl"), ".Lhdr"],
        [sym("bl"), "rt_acr_poll"],
        [sym("subs-i"), 0, 0, 1],
        [sym("bcond"), "ne", ".Lhdr"],
        [sym("ret")]
    ]
    in_ir = xa_acr_inline_poll_a64(loop_src, "a64_ip")
    ok = xa_acr_verify_post_ra_cfg_a64("a64_ip", in_ir)
    if (not (pairp(ok) and al_eq(head(ok), True))):
        raise RuntimeError("acr-a64-selftest: valid AArch64 inline poll loop rejected")
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-off", "a64_ip_off", [
        [sym("lbl"), "xfn_a64_bo"],
        [sym("add-i12"), 16, 28, 31],
        [sym("ldr-x"), 17, 16, 0],
        [sym("subs-i"), 17, 17, 1],
        [sym("str-x"), 17, 16, 0],
        [sym("bcond"), "le", ".Lacr_p_0"],
        [sym("lbl"), ".Lacr_pr_0"],
        [sym("b"), "xfn_other"],
        [sym("lbl"), ".Lacr_p_0"],
        [sym("bl"), "rt_acr_poll_slow"],
        [sym("b"), ".Lacr_pr_0"]
    ])
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-cc", "a64_ip_cc", [
        [sym("lbl"), "xfn_a64_cc"],
        [sym("add-i12"), 16, 28, 30],
        [sym("ldr-x"), 17, 16, 0],
        [sym("subs-i"), 17, 17, 1],
        [sym("str-x"), 17, 16, 0],
        [sym("bcond"), "lt", ".Lacr_p_0"],
        [sym("lbl"), ".Lacr_pr_0"],
        [sym("b"), "xfn_other"],
        [sym("lbl"), ".Lacr_p_0"],
        [sym("bl"), "rt_acr_poll_slow"],
        [sym("b"), ".Lacr_pr_0"]
    ])
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-callee", "a64_ip_cal", [
        [sym("lbl"), "xfn_a64_cal"],
        [sym("add-i12"), 16, 28, 30],
        [sym("ldr-x"), 17, 16, 0],
        [sym("subs-i"), 17, 17, 1],
        [sym("str-x"), 17, 16, 0],
        [sym("bcond"), "le", ".Lacr_p_0"],
        [sym("lbl"), ".Lacr_pr_0"],
        [sym("b"), "xfn_other"],
        [sym("lbl"), ".Lacr_p_0"],
        [sym("bl"), "rt_acr_self"],
        [sym("b"), ".Lacr_pr_0"]
    ])
    xa_acr_a64_st_expect_cfg_err("a64-inline-missing-str", "a64_ip_str", [
        [sym("lbl"), "xfn_a64_str"],
        [sym("add-i12"), 16, 28, 30],
        [sym("ldr-x"), 17, 16, 0],
        [sym("subs-i"), 17, 17, 1],
        [sym("bcond"), "le", ".Lacr_p_0"],
        [sym("lbl"), ".Lacr_pr_0"],
        [sym("b"), "xfn_other"],
        [sym("lbl"), ".Lacr_p_0"],
        [sym("bl"), "rt_acr_poll_slow"],
        [sym("b"), ".Lacr_pr_0"]
    ])
    xa_acr_a64_st_expect_cfg_err("a64-inline-wrong-res", "a64_ip_res", [
        [sym("lbl"), "xfn_a64_res"],
        [sym("add-i12"), 16, 28, 30],
        [sym("ldr-x"), 17, 16, 0],
        [sym("subs-i"), 17, 17, 1],
        [sym("str-x"), 17, 16, 0],
        [sym("bcond"), "le", ".Lacr_p_0"],
        [sym("lbl"), ".Lacr_pr_0"],
        [sym("b"), "xfn_other"],
        [sym("lbl"), ".Lacr_p_0"],
        [sym("bl"), "rt_acr_poll_slow"],
        [sym("b"), ".Lother"],
        [sym("lbl"), ".Lother"],
        [sym("ret")]
    ])
    return True

# Verify AArch64 ACR manifests and runtime lowering, then check CFG and frame guards.
# !caps: (!jit !io !try)
def xa_acr_selftest_a64():
    xa_acr_a64_st_android()
    xa_acr_a64_st_darwin()
    a64_asm_ir = xa_acr_a64_full_asm_ir()
    man = xa_acr_a64_manifest(a64_asm_ir)
    vr = xa_acr_validate_manifest(man)
    if (not al_truthy(xa_acr_ok_p(vr))):
        raise RuntimeError(("acr-a64-selftest: manifest validation failed: " + tail(vr)))
    else:
        vv = tail(vr)
        opt_data = nth(0, vv)
        opt_rforms = nth(1, vv)
        opt_sigs = nth(2, vv)
        stock_raw = xa_air_rt_full_raw_and_lbl_map()
        merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw))
        opt_fns0 = xa_air_rt_lower_routines(opt_rforms, "aarch64", merged_sigs)
        opt_fns = xa_air_l_fix_effects_opts(opt_fns0, True)
        _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man))
        opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, ["privileged"])
        ver = xa_air_verify_mod_opts(opt_lmod, True)
        if (nth(0, ver) is None):
            raise RuntimeError(("acr-a64-selftest: AIR verify failed: " + xa_be_a64_join_errs(nth(1, ver))))
        else:
            _cfg = xa_acr_a64_st_cfg_cases()
            _ip = xa_acr_a64_st_inline_poll()
            _frame = xa_acr_a64_st_frame_guard()
            return ("acr-a64-selftest ok (" + str(xa_list_len(opt_fns)) + " aarch64 routines, " + str(xa_list_len(xa_acr_man_asm_roots(man))) + " asm roots, CFG + frame-guard verified)")

