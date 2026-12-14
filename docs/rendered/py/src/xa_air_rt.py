# [Alien pure view (python) | 155 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Normalizes an Alien-S v2 keyword (symbol, string, or nil) to a lowercase string for dispatch.
def xa_air_rt_kw_str(x):
    if (x is None):
        return "nil"
    elif symbolp(x):
        return symbol_to_string(x)
    elif stringp(x):
        return string_downcase(x)
    else:
        return None

# Extracts a routine, data, or symbol label name verbatim from a string or symbol.
def xa_air_rt_lbl_str(x):
    if stringp(x):
        return x
    elif symbolp(x):
        return symbol_to_string(x)
    else:
        return None

# Parses and validates an Alien-S v2 type designator against the AIR type system: a scalar type name, or a
# `(vec ELEM LANES)` SIMD vector type (canonicalized by the AIR type parser).
def xa_air_rt_parse_ty(x):
    if symbolp(x):
        s = symbol_to_string(x)
        if al_truthy(xa_air_type_valid_p(s)):
            return s
        else:
            raise RuntimeError(("xa-air-rt: invalid type " + s))
    elif stringp(x):
        if al_truthy(xa_air_type_valid_p(x)):
            return x
        else:
            raise RuntimeError(("xa-air-rt: invalid type " + x))
    elif pairp(x):
        r = xa_air_parse_type(x)
        if al_truthy(xa_air_err_p(r)):
            raise RuntimeError(tail(r))
        else:
            return tail(r)
    else:
        raise RuntimeError("xa-air-rt: type must be symbol, string or (vec ELEM LANES)")

# Wraps a list of SSA variable names into (var name) AIR operands in original order.
def xa_air_rt_rev_map_vars(vnames, acc):
    if (vnames is None):
        return reverse(acc)
    else:
        return xa_air_rt_rev_map_vars(tail(vnames), cons([sym("var"), head(vnames)], acc))

# Tail-recursive equality membership check for small Stage-0 slot-ID and symbol lists.
def xa_air_rt_in_list_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_air_rt_in_list_p(x, tail(xs))

# Removes all occurrences of a symbol from a list while preserving relative order.
def xa_air_rt_del_sym_loop(xs, nm, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), nm):
        return xa_air_rt_del_sym_loop(tail(xs), nm, acc)
    else:
        return xa_air_rt_del_sym_loop(tail(xs), nm, cons(head(xs), acc))

# Allocates a fresh 7-slot hot / 9-slot cold SSA lowering state for one Alien-S v2 routine.
def xa_air_rt_mk_st(target, fn_sigs, fn_rets):
    return [0, None, None, [0, {}, {}, {}, None, target, fn_sigs, fn_rets, None], 0, {}, None]

# Reports whether the lowerer currently has an open basic block accepting instructions.
def xa_air_rt_st_open_p(st):
    return al_bool((not (st[6] is None)))

# Returns the label name of the currently open basic block, or nil when closed.
def xa_air_rt_st_bname(st):
    b = st[6]
    if (b is None):
        return None
    else:
        return b[0]

# Returns the SSA block-parameter list of the currently open basic block, or nil when closed.
def xa_air_rt_st_bparams(st):
    b = st[6]
    if (b is None):
        return None
    else:
        return b[1]

# Returns the attribute list (e.g. loop-header) of the currently open basic block.
def xa_air_rt_st_battrs(st):
    b = st[6]
    if (b is None):
        return None
    else:
        return b[2]

# Returns the reversed instruction accumulator for the currently open basic block.
def xa_air_rt_st_insts(st):
    return st[1]

# Returns the reversed list of already-closed raw basic blocks for the current routine.
def xa_air_rt_st_fblks(st):
    return st[2]

# Returns the next monotonically increasing SSA value-ID counter from the hot state.
def xa_air_rt_st_vid(st):
    return st[0]

# Returns the next basic-block-ID counter from the hot state.
def xa_air_rt_st_bid(st):
    return st[4]

# Returns the map of already-allocated SSA value and block names to prevent collisions.
def xa_air_rt_st_used(st):
    return st[5]

# Returns the next lexical variable slot-ID counter from the cold state.
def xa_air_rt_st_sid(st):
    return st[3][0]

# Returns the lexical variable-name to slot-ID map active at the current program point.
def xa_air_rt_st_env(st):
    return st[3][1]

# Returns the slot-ID to AIR type map for all lexical variables in the current routine.
def xa_air_rt_st_stys(st):
    return st[3][2]

# Returns the current SSA operand map (slot-ID -> AIR operand) tracking mutable variable versions.
def xa_air_rt_st_svals(st):
    return st[3][3]

# Returns the stack of enclosing while-loop descriptors used to lower break and continue.
def xa_air_rt_st_loops(st):
    return st[3][4]

# Returns the compilation target string ("x86-64", "aarch64", or "portable") for impl selection.
def xa_air_rt_st_target(st):
    return st[3][5]

# Returns the module-wide routine-name to return-type-list map for call lowering.
def xa_air_rt_st_sigs(st):
    return st[3][6]

# Returns the declared return-type list of the routine currently being lowered.
def xa_air_rt_st_rets(st):
    return st[3][7]

# Returns the ordered list of in-scope lexical slot IDs eligible for join-point block parameters.
def xa_air_rt_st_asids(st):
    return st[3][8]

# Returns the open block's typed Alien-S address cache (alist of `"ptr idx"` keys to `l.ptr.add` results), or nil.
# Each entry was computed in this block or in a block that dominates it (see xa-air-rt-s-guarded).
def xa_air_rt_st_pcache(st):
    b = st[6]
    if ((b is None) or (al_len(b) < 4)):
        return None
    else:
        return b[3]

# Replaces the open block's address cache; a closed block keeps no cache.
def xa_air_rt_st_set_pcache(st, c):
    b = st[6]
    if (b is None):
        return st
    else:
        return [st[0], st[1], st[2], st[3], st[4], st[5], [b[0], b[1], b[2], c]]

# Functionally replaces the 9-slot cold state vector while keeping all hot slots.
def xa_air_rt_st_with_cold(st, ncold):
    return [st[0], st[1], st[2], ncold, st[4], st[5], st[6]]

# Updates the open basic block descriptor, current instruction list, and closed block list.
def xa_air_rt_st_set_blk(st, cbid, bname, bparams, battrs, insts_rev, fblks_rev):
    return [
        st[0],
        insts_rev,
        fblks_rev,
        st[3],
        st[4],
        st[5],
        (None if (cbid is None) else [bname, bparams, battrs])
    ]

# Updates the SSA value/block ID counters and reserved-name set after allocating a fresh name.
def xa_air_rt_st_set_ids(st, vid, bid, used):
    return [vid, st[1], st[2], st[3], bid, used, st[6]]

# Replaces lexical environment, slot-type/value maps, and active slot-ID list on scope changes.
def xa_air_rt_st_set_vars(st, sid_cnt, env, stys, svals, asids):
    c = st[3]
    return xa_air_rt_st_with_cold(st, [sid_cnt, env, stys, svals, c[4], c[5], c[6], c[7], asids])

# Replaces only the current slot-ID to SSA-operand map (used on set! and CFG joins).
def xa_air_rt_st_set_svals(st, svals):
    c = st[3]
    return xa_air_rt_st_with_cold(st, [c[0], c[1], c[2], svals, c[4], c[5], c[6], c[7], c[8]])

# Replaces the active while-loop stack when entering or leaving a loop body.
def xa_air_rt_st_set_loops(st, loops):
    c = st[3]
    return xa_air_rt_st_with_cold(st, [c[0], c[1], c[2], c[3], loops, c[5], c[6], c[7], c[8]])

# Probes prefixed numeric candidates until finding an unused SSA value or block name.
def xa_air_rt_fresh_name_loop(pfx, id, used):
    cand = (pfx + number_to_string(id))
    if al_truthy(xa_sb_has_p(cand, used)):
        return xa_air_rt_fresh_name_loop(pfx, al_wrap((id + 1)), used)
    else:
        return [cand, al_wrap((id + 1)), xa_sb_put(cand, True, used)]

# Allocates a collision-free SSA value name with the given prefix and advances the value counter.
def xa_air_rt_fresh_val(pfx, st):
    r = xa_air_rt_fresh_name_loop(pfx, xa_air_rt_st_vid(st), xa_air_rt_st_used(st))
    return cons(nth(0, r), xa_air_rt_st_set_ids(st, nth(1, r), xa_air_rt_st_bid(st), nth(2, r)))

# Allocates a collision-free basic block label with the given prefix and advances the block counter.
def xa_air_rt_fresh_blk(pfx, st):
    r = xa_air_rt_fresh_name_loop(pfx, xa_air_rt_st_bid(st), xa_air_rt_st_used(st))
    return cons(nth(0, r), xa_air_rt_st_set_ids(st, xa_air_rt_st_vid(st), nth(1, r), nth(2, r)))

# Opens a new basic block with empty instruction list, ready to receive lowered AIR instructions.
def xa_air_rt_open_blk(bname, bparams, battrs, st):
    return xa_air_rt_st_set_blk(st, 1, bname, bparams, battrs, None, xa_air_rt_st_fblks(st))

# Appends an AIR instruction to the currently open block, dropping instructions in unreachable code.
def xa_air_rt_push_inst(ins, st):
    if (not al_truthy(xa_air_rt_st_open_p(st))):
        return st
    else:
        return [st[0], cons(ins, st[1]), st[2], st[3], st[4], st[5], st[6]]

# Finalizes the open basic block with its terminator and pushes it onto the closed-blocks list.
def xa_air_rt_close_blk(term, st):
    if (not al_truthy(xa_air_rt_st_open_p(st))):
        return st
    else:
        fb = [
            xa_air_rt_st_bname(st),
            xa_air_rt_st_bparams(st),
            reverse(xa_air_rt_st_insts(st)),
            term,
            xa_air_rt_st_battrs(st)
        ]
        return xa_air_rt_st_set_blk(st, None, None, None, None, None, cons(fb, xa_air_rt_st_fblks(st)))

# Emits a single-result AIR instruction with attributes, returning ((var . ty) . next-state); the fresh
# name and the instruction push share one hot-state rebuild (the push is dropped in unreachable code).
def xa_air_rt_emit1_attrs(pfx, ty, op, args, attrs, st):
    r = xa_air_rt_fresh_name_loop(pfx, st[0], st[5])
    vn = head(r)
    ins = xa_air_mk_inst([[vn, ty]], op, args, None, None, attrs)
    insts = (st[1] if (st[6] is None) else cons(ins, st[1]))
    return cons(cons([sym("var"), vn], ty), [nth(1, r), insts, st[2], st[3], st[4], nth(2, r), st[6]])

# Emits a single-result AIR instruction without extra attributes, returning ((var . ty) . next-state).
def xa_air_rt_emit1(pfx, ty, op, args, st):
    return xa_air_rt_emit1_attrs(pfx, ty, op, args, None, st)

# Emits a zero-result side-effecting AIR instruction carrying explicit attributes (e.g. memory ordering).
def xa_air_rt_emit0_attrs(op, args, attrs, st):
    return xa_air_rt_push_inst(xa_air_mk_inst(None, op, args, None, None, attrs), st)

# Emits a zero-result side-effecting AIR instruction (stores, fences, memcpy, void calls).
def xa_air_rt_emit0(op, args, st):
    return xa_air_rt_emit0_attrs(op, args, None, st)

# Allocates a new lexical slot ID, binding a source variable name to its AIR type and initial operand.
def xa_air_rt_bind_slot(nm, ty, op, st):
    sid = xa_air_rt_st_sid(st)
    env = xa_sb_put(nm, sid, xa_air_rt_st_env(st))
    stys = xa_sb_put(sid, ty, xa_air_rt_st_stys(st))
    svals = xa_sb_put(sid, op, xa_air_rt_st_svals(st))
    asids = cons(sid, xa_air_rt_st_asids(st))
    return xa_air_rt_st_set_vars(st, al_wrap((sid + 1)), env, stys, svals, asids)

# Collects identifier names introduced by a let/let*/let-mv binding list for shadowing analysis.
def xa_air_rt_extract_bindings_names(bs, acc):
    if (bs is None):
        return acc
    else:
        b = head(bs)
        if (pairp(b) and pairp(tail(b))):
            nm = xa_air_ident_str(head(b))
            return xa_air_rt_extract_bindings_names(tail(bs), (cons(nm, acc) if stringp(nm) else acc))
        else:
            return xa_air_rt_extract_bindings_names(tail(bs), acc)

# Masks shadowed local variable names to nil in a scan environment so inner set! forms are ignored.
def xa_air_rt_shadow_env(names, env):
    if (names is None):
        return env
    else:
        return xa_air_rt_shadow_env(tail(names), xa_sb_put(head(names), None, env))

# Worklist-scans a while-loop body for outer slot IDs mutated by set! to determine loop-header SSA params.
def xa_air_rt_scan_mut_loop(wl, sids_rev, seen):
    if (wl is None):
        return reverse(sids_rev)
    else:
        item = head(wl)
        rem = tail(wl)
        form = head(item)
        env = tail(item)
        if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)))):
            return xa_air_rt_scan_mut_loop(rem, sids_rev, seen)
        else:
            hd = xa_air_rt_kw_str(head(form))
            if al_equal(hd, "set!"):
                nm = xa_air_ident_str(nth(1, form))
                h = (xa_sb_get(nm, env) if stringp(nm) else None)
                sid = (None if (h is None) else tail(h))
                if ((not (sid is None)) and (xa_air_rt_in_list_p(sid, seen) is None)):
                    return xa_air_rt_scan_mut_loop(rem, cons(sid, sids_rev), cons(sid, seen))
                else:
                    return xa_air_rt_scan_mut_loop(rem, sids_rev, seen)
            elif (al_equal(hd, "let") or al_equal(hd, "let*")):
                bnames = xa_air_rt_extract_bindings_names(nth(1, form), None)
                nenv = xa_air_rt_shadow_env(bnames, env)
                body = tail(tail(form))
                wl1 = xa_air_rt_push_forms(body, nenv, rem)
                return xa_air_rt_scan_mut_loop(wl1, sids_rev, seen)
            elif al_equal(hd, "let-mv"):
                bnames = xa_air_rt_extract_bindings_names(nth(1, form), None)
                nenv = xa_air_rt_shadow_env(bnames, env)
                body = tail(tail(tail(form)))
                wl1 = xa_air_rt_push_forms(body, nenv, rem)
                return xa_air_rt_scan_mut_loop(wl1, sids_rev, seen)
            elif al_equal(hd, "if"):
                w0 = (cons(cons(nth(3, form), env), rem) if (xa_list_len(form) >= 4) else rem)
                w1 = (cons(cons(nth(2, form), env), w0) if (xa_list_len(form) >= 3) else w0)
                return xa_air_rt_scan_mut_loop(w1, sids_rev, seen)
            elif (al_equal(hd, "progn") or
                al_equal(hd, "when") or
                al_equal(hd, "unless") or
                al_equal(hd, "while")):
                sub = (tail(form) if al_equal(hd, "progn") else tail(tail(form)))
                return xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(sub, env, rem), sids_rev, seen)
            elif al_equal(hd, "impl"):
                wl1 = xa_air_rt_push_impl_bodies(tail(form), env, rem)
                return xa_air_rt_scan_mut_loop(wl1, sids_rev, seen)
            else:
                return xa_air_rt_scan_mut_loop(rem, sids_rev, seen)

# Pairs each form with its lexical scan environment and prepends them onto the mutation-scan worklist.
def xa_air_rt_push_forms_acc(xs, env, acc, wl):
    if (xs is None):
        return xa_rev_prepend(acc, wl)
    else:
        return xa_air_rt_push_forms_acc(tail(xs), env, cons(cons(head(xs), env), acc), wl)

# Enqueues a sequence of AST forms under one scan environment onto the mutation-scan worklist.
def xa_air_rt_push_forms(xs, env, wl):
    return xa_air_rt_push_forms_acc(xs, env, None, wl)

# Enqueues all target-conditional (impl ...) arm bodies for conservative loop-mutation analysis.
def xa_air_rt_push_impl_bodies(arms, env, wl):
    if (arms is None):
        return wl
    else:
        arm = head(arms)
        return xa_air_rt_push_impl_bodies(tail(arms), env, (xa_air_rt_push_forms(tail(arm), env, wl) if pairp(arm) else wl))

# Parses an Alien-S v2 routine parameter list ((name ty) ...) into AIR parameter descriptors.
def xa_air_rt_parse_param_list(pforms, acc):
    if (pforms is None):
        return reverse(acc)
    else:
        p = head(pforms)
        if (not (pairp(p) and al_equal(xa_list_len(p), 2))):
            raise RuntimeError("xa-air-rt: routine param must be (name ty)")
        else:
            nm = xa_air_ident_str(nth(0, p))
            ty = xa_air_rt_parse_ty(nth(1, p))
            return xa_air_rt_parse_param_list(tail(pforms), cons([nm, ty, None], acc))

# Parses and validates a routine's (-> (ty ...)) return-type list.
def xa_air_rt_parse_ret_list(rforms, acc):
    if (rforms is None):
        return reverse(acc)
    else:
        return xa_air_rt_parse_ret_list(tail(rforms), cons(xa_air_rt_parse_ty(head(rforms)), acc))

# Extracts string label aliases from an (entry ...) routine attribute.
def xa_air_rt_parse_entry_names(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        s = xa_air_rt_lbl_str(head(xs))
        if stringp(s):
            return xa_air_rt_parse_entry_names(tail(xs), cons(s, acc))
        else:
            raise RuntimeError("xa-air-rt: invalid entry alias name")

# Parses a routine's (attrs ...) clause into normalized AIR attribute strings and (entry ...) pairs.
def xa_air_rt_parse_attrs(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        a = head(xs)
        if (symbolp(a) or stringp(a)):
            return xa_air_rt_parse_attrs(tail(xs), cons(xa_air_rt_kw_str(a), acc))
        elif (pairp(a) and al_truthy(xa_air_proper_list_p(a))):
            hd = xa_air_rt_kw_str(head(a))
            if al_equal(hd, "entry"):
                return xa_air_rt_parse_attrs(tail(xs), cons(cons("entry", xa_air_rt_parse_entry_names(tail(a), None)), acc))
            else:
                return xa_air_rt_parse_attrs(tail(xs), cons(cons(hd, tail(a)), acc))
        else:
            raise RuntimeError("xa-air-rt: invalid routine attr")

# Parses a top-level (routine name params [-> rets] [(attrs ...)] body...) header.
def xa_air_rt_parse_routine_hdr(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and (xa_list_len(form) >= 3))):
        raise RuntimeError("xa-air-rt: malformed routine form")
    else:
        hd = xa_air_rt_kw_str(nth(0, form))
        fname = xa_air_rt_lbl_str(nth(1, form))
        params = xa_air_rt_parse_param_list(nth(2, form), None)
        tail0 = tail(tail(tail(form)))
        has_arrow = (pairp(tail0) and al_equal(xa_air_rt_kw_str(head(tail0)), "->"))
        rets = (
            (lambda rf: (None if (rf is None) else xa_air_rt_parse_ret_list(rf, None)))(nth(1, tail0))
            if al_truthy(has_arrow)
            else None
        )
        tail1 = (tail(tail(tail0)) if al_truthy(has_arrow) else tail0)
        has_attrs = (
            pairp(tail1) and
            (pairp(head(tail1)) and al_equal(xa_air_rt_kw_str(head(head(tail1))), "attrs"))
        )
        attrs = (xa_air_rt_parse_attrs(tail(head(tail1)), None) if al_truthy(has_attrs) else None)
        body = (tail(tail1) if al_truthy(has_attrs) else tail1)
        if ((not al_equal(hd, "routine")) or (not stringp(fname))):
            raise RuntimeError("xa-air-rt: expected (routine name ...)")
        else:
            return [fname, params, rets, attrs, body]

# Reports whether an external hand-assembled trampoline symbol is a non-GC leaf (read/write only).
def xa_air_rt_nogc_ext_p(fnm):
    return (
        al_equal(fnm, "rt_sha256_blocks_shani") or
        (
            al_equal(fnm, "rt_sha1_blocks_shani") or
            (
                al_equal(fnm, "rt_crc32c_hw") or
                (
                    al_equal(fnm, "rt_x64_detect_avx2_fma") or
                    (
                        al_equal(fnm, "rt_x64_detect_avx512vl_dq") or
                        (
                            al_equal(fnm, "rt_x64_detect_sse41") or
                            (
                                al_equal(fnm, "rt_x64_detect_sha_ni") or
                                (
                                    al_equal(fnm, "rt_aead_hw_probe") or
                                    (
                                        al_equal(fnm, "rt_aead_aes128_ecb_hw") or
                                        (
                                            al_equal(fnm, "rt_aead_aes_ecb_hw") or
                                            (
                                                al_equal(fnm, "rt_aead_aes128_cbcmac_hw") or
                                                (
                                                    al_equal(fnm, "rt_aead_aes128_ctr_hw") or
                                                    (
                                                        al_equal(fnm, "rt_aead_aes128_gcm_hw") or
                                                        (
                                                            al_equal(fnm, "rt_aead_aes256_gcm_hw") or
                                                            (
                                                                al_equal(fnm, "rt_aead_chacha20_avx2") or
                                                                (
                                                                    al_equal(fnm, "rt_aead_chacha20_avx512") or
                                                                    (
                                                                        al_equal(fnm, "rt_aead_aes256_gcm_siv_hw") or
                                                                        (
                                                                            al_equal(fnm, "rt_argon2_fill_block_avx512") or
                                                                            (
                                                                                al_equal(fnm, "rt_argon2_fill_block_avx2") or
                                                                                (
                                                                                    al_equal(fnm, "rt_sha512_hw_probe") or
                                                                                    (
                                                                                        al_equal(fnm, "rt_sha512_blocks_hw") or
                                                                                        (
                                                                                            al_equal(fnm, "rt_sha512_blocks_avx512") or
                                                                                            (
                                                                                                al_equal(fnm, "rt_pqc_hw_probe") or
                                                                                                (
                                                                                                    al_equal(fnm, "rt_keccak4x_hw") or
                                                                                                    (
                                                                                                        al_equal(fnm, "rt_keccak1x_hw") or
                                                                                                        (
                                                                                                            al_equal(fnm, "rt_keccak1x_avx512") or
                                                                                                            (
                                                                                                                al_equal(fnm, "rt_keccak1x_absorb_avx512") or
                                                                                                                (
                                                                                                                    al_equal(fnm, "rt_pqmul_avx2") or
                                                                                                                    (
                                                                                                                        al_equal(fnm, "rt_ntt_avx2") or
                                                                                                                        (
                                                                                                                            al_equal(fnm, "rt_ecc_hw_probe") or
                                                                                                                            (
                                                                                                                                al_equal(fnm, "rt_fe25519_mul_hw") or
                                                                                                                                (
                                                                                                                                    al_equal(fnm, "rt_fe25519_sq_hw") or
                                                                                                                                    (
                                                                                                                                        al_equal(fnm, "rt_p256_mont_mul_hw") or
                                                                                                                                        (
                                                                                                                                            al_equal(fnm, "rt_p256_mont_sq_hw") or
                                                                                                                                            (
                                                                                                                                                al_equal(fnm, "rt_fe25519_add_hw") or
                                                                                                                                                (
                                                                                                                                                    al_equal(fnm, "rt_fe25519_sub_hw") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(fnm, "rt_p256_add_hw") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(fnm, "rt_p256_sub_hw") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(fnm, "rt_p256_dbl_hw") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(fnm, "rt_p256_madd_hw") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(fnm, "rt_fe25519_ed_dbl_hw") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(fnm, "rt_fe25519_ed_add_hw") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(fnm, "rt_ecc_lookup_hw") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(fnm, "rt_p384_mont_mul_hw") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(fnm, "rt_p384_mont_sq_hw") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(fnm, "rt_p384_add_hw") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(fnm, "rt_p384_sub_hw") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(fnm, "rt_p384_lookup_hw") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(fnm, "rt_modexp_hw_probe") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(fnm, "rt_mont_mul_hw") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(fnm, "rt_mont_sqr_hw") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(fnm, "rt_mont_gather_hw") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(fnm, "rt_mont_rmodn_hw") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(fnm, "rt_ffi_bmi2_probe") or
                                                                                                                                                                                                                            (al_equal(fnm, "rt_ffi_leb128_dec_bmi2") or al_equal(fnm, "rt_ffi_leb128_enc_bmi2"))
                                                                                                                                                                                                                        )
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                )
                                                                                                                                                                                                            )
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Seeds the routine signature map with return types for hand-assembled trampolines and GC/allocator entries.
def xa_air_rt_default_sigs():
    m = {}
    m_2 = xa_sb_put("rt_gc_entry", None, m)
    m_3 = xa_sb_put("rt_alloc", ["i64"], m_2)
    m_4 = xa_sb_put("rt_alloc_slow", ["i64"], m_3)
    m_5 = xa_sb_put("rt_call_clo", ["val"], m_4)
    m_6 = xa_sb_put("rt_call_clo_vec", ["val"], m_5)
    m_7 = xa_sb_put("rt_clone_thread", ["i64"], m_6)
    m_8 = xa_sb_put("rt_jit_invoke_tramp", ["val"], m_7)
    m_9 = xa_sb_put("rt_sb_longjmp", None, m_8)
    m_10 = xa_sb_put("rt_sha256_blocks_shani", None, m_9)
    m_11 = xa_sb_put("rt_sha1_blocks_shani", None, m_10)
    m_12 = xa_sb_put("rt_crc32c_hw", ["i64"], m_11)
    m_13 = xa_sb_put("rt_x64_detect_avx2_fma", None, m_12)
    m_14 = xa_sb_put("rt_x64_detect_avx512vl_dq", None, m_13)
    m_15 = xa_sb_put("rt_x64_detect_sse41", None, m_14)
    m_16 = xa_sb_put("rt_x64_detect_sha_ni", None, m_15)
    m_17 = xa_sb_put("rt_aead_hw_probe", ["i64"], m_16)
    m_18 = xa_sb_put("rt_aead_aes128_ecb_hw", ["i64"], m_17)
    m_19 = xa_sb_put("rt_aead_aes_ecb_hw", ["i64"], m_18)
    m_20 = xa_sb_put("rt_aead_aes128_cbcmac_hw", ["i64"], m_19)
    m_21 = xa_sb_put("rt_aead_aes128_ctr_hw", ["i64"], m_20)
    m_22 = xa_sb_put("rt_aead_aes128_gcm_hw", ["i64"], m_21)
    m_23 = xa_sb_put("rt_aead_aes256_gcm_hw", ["i64"], m_22)
    m_24 = xa_sb_put("rt_aead_chacha20_avx2", ["i64"], m_23)
    m_25 = xa_sb_put("rt_aead_chacha20_avx512", ["i64"], m_24)
    m_26 = xa_sb_put("rt_aead_aes256_gcm_siv_hw", ["i64"], m_25)
    m_27 = xa_sb_put("rt_argon2_fill_block_avx512", ["i64"], m_26)
    m_28 = xa_sb_put("rt_argon2_fill_block_avx2", ["i64"], m_27)
    m_29 = xa_sb_put("rt_sha512_hw_probe", ["i64"], m_28)
    m_30 = xa_sb_put("rt_wasm_memory_size", ["i64"], m_29)
    m_31 = xa_sb_put("rt_sha512_blocks_hw", ["i64"], m_30)
    m_32 = xa_sb_put("rt_sha512_blocks_avx512", ["i64"], m_31)
    m_33 = xa_sb_put("rt_pqc_hw_probe", ["i64"], m_32)
    m_34 = xa_sb_put("rt_keccak4x_hw", ["i64"], m_33)
    m_35 = xa_sb_put("rt_keccak1x_hw", ["i64"], m_34)
    m_36 = xa_sb_put("rt_keccak1x_avx512", ["i64"], m_35)
    m_37 = xa_sb_put("rt_keccak1x_absorb_avx512", ["i64"], m_36)
    m_38 = xa_sb_put("rt_pqmul_avx2", ["i64"], m_37)
    m_39 = xa_sb_put("rt_ntt_avx2", ["i64"], m_38)
    m_40 = xa_sb_put("rt_ecc_hw_probe", ["i64"], m_39)
    m_41 = xa_sb_put("rt_fe25519_mul_hw", ["i64"], m_40)
    m_42 = xa_sb_put("rt_fe25519_sq_hw", ["i64"], m_41)
    m_43 = xa_sb_put("rt_p256_mont_mul_hw", ["i64"], m_42)
    m_44 = xa_sb_put("rt_p256_mont_sq_hw", ["i64"], m_43)
    m_45 = xa_sb_put("rt_fe25519_add_hw", ["i64"], m_44)
    m_46 = xa_sb_put("rt_fe25519_sub_hw", ["i64"], m_45)
    m_47 = xa_sb_put("rt_p256_add_hw", ["i64"], m_46)
    m_48 = xa_sb_put("rt_p256_sub_hw", ["i64"], m_47)
    m_49 = xa_sb_put("rt_p256_dbl_hw", ["i64"], m_48)
    m_50 = xa_sb_put("rt_p256_madd_hw", ["i64"], m_49)
    m_51 = xa_sb_put("rt_fe25519_ed_dbl_hw", ["i64"], m_50)
    m_52 = xa_sb_put("rt_fe25519_ed_add_hw", ["i64"], m_51)
    m_53 = xa_sb_put("rt_ecc_lookup_hw", ["i64"], m_52)
    m_54 = xa_sb_put("rt_p384_mont_mul_hw", ["i64"], m_53)
    m_55 = xa_sb_put("rt_p384_mont_sq_hw", ["i64"], m_54)
    m_56 = xa_sb_put("rt_p384_add_hw", ["i64"], m_55)
    m_57 = xa_sb_put("rt_p384_sub_hw", ["i64"], m_56)
    m_58 = xa_sb_put("rt_p384_lookup_hw", ["i64"], m_57)
    m_59 = xa_sb_put("rt_modexp_hw_probe", ["i64"], m_58)
    m_60 = xa_sb_put("rt_mont_mul_hw", ["i64"], m_59)
    m_61 = xa_sb_put("rt_mont_sqr_hw", ["i64"], m_60)
    m_62 = xa_sb_put("rt_mont_gather_hw", ["i64"], m_61)
    m_63 = xa_sb_put("rt_mont_rmodn_hw", ["i64"], m_62)
    m_64 = xa_sb_put("rt_ffi_bmi2_probe", ["i64"], m_63)
    m_65 = xa_sb_put("rt_ffi_leb128_dec_bmi2", ["val"], m_64)
    m_66 = xa_sb_put("rt_ffi_leb128_enc_bmi2", ["val"], m_65)
    m_67 = xa_sb_put("rt_b_xa_try", ["val"], m_66)
    m_68 = xa_sb_put("rt_unwind_return", None, m_67)
    m_69 = xa_sb_put("rt_lib_run_init_on_tc", ["i64"], m_68)
    m_70 = xa_sb_put("rt_restore_heap_regs", None, m_69)
    m_71 = xa_sb_put("xa_init_program", None, m_70)
    return m_71

# Pre-scans module forms to collect every routine's declared return-type list before lowering calls.
def xa_air_rt_scan_mod_sigs(forms, sigs):
    if (forms is None):
        return sigs
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            hdr = xa_air_rt_parse_routine_hdr(f)
            return xa_air_rt_scan_mod_sigs(tail(forms), xa_sb_put(nth(0, hdr), nth(2, hdr), sigs))
        else:
            return xa_air_rt_scan_mod_sigs(tail(forms), sigs)

# Maps an Alien-S v2 integer/bitwise binary operator keyword to its AIR-L opcode.
def xa_air_rt_bin_alu_op(hd):
    if al_equal(hd, "+"):
        return "l.add"
    elif al_equal(hd, "-"):
        return "l.sub"
    elif al_equal(hd, "*"):
        return "l.mul"
    elif al_equal(hd, "sdiv"):
        return "l.sdiv"
    elif al_equal(hd, "srem"):
        return "l.srem"
    elif al_equal(hd, "udiv"):
        return "l.udiv"
    elif al_equal(hd, "urem"):
        return "l.urem"
    elif al_equal(hd, "and"):
        return "l.and"
    elif al_equal(hd, "or"):
        return "l.or"
    elif al_equal(hd, "xor"):
        return "l.xor"
    elif al_equal(hd, "shl"):
        return "l.shl"
    elif al_equal(hd, "shr"):
        return "l.shr"
    elif al_equal(hd, "sar"):
        return "l.sar"
    else:
        return None

# Maps an Alien-S v2 signed or unsigned integer comparison keyword to its AIR-L opcode.
def xa_air_rt_cmp_op(hd):
    if al_equal(hd, "=="):
        return "l.eq"
    elif al_equal(hd, "!="):
        return "l.ne"
    elif al_equal(hd, "<"):
        return "l.lt"
    elif al_equal(hd, "<="):
        return "l.le"
    elif al_equal(hd, ">"):
        return "l.gt"
    elif al_equal(hd, ">="):
        return "l.ge"
    elif al_equal(hd, "u<"):
        return "l.ult"
    elif al_equal(hd, "u<="):
        return "l.ule"
    elif al_equal(hd, "u>"):
        return "l.ugt"
    elif al_equal(hd, "u>="):
        return "l.uge"
    else:
        return None

# Maps an Alien-S v2 f64 or f32 binary arithmetic keyword to its (AIR-L-opcode result-type) pair.
def xa_air_rt_fbin_op(hd):
    if al_equal(hd, "fadd"):
        return ["l.fadd", "f64"]
    elif al_equal(hd, "fsub"):
        return ["l.fsub", "f64"]
    elif al_equal(hd, "fmul"):
        return ["l.fmul", "f64"]
    elif al_equal(hd, "fdiv"):
        return ["l.fdiv", "f64"]
    elif al_equal(hd, "f32-add"):
        return ["l.fadd", "f32"]
    elif al_equal(hd, "f32-sub"):
        return ["l.fsub", "f32"]
    elif al_equal(hd, "f32-mul"):
        return ["l.fmul", "f32"]
    elif al_equal(hd, "f32-div"):
        return ["l.fdiv", "f32"]
    else:
        return None

# Maps an Alien-S v2 floating-point comparison keyword to its AIR l.fcmp predicate symbol.
def xa_air_rt_fcmp_op(hd):
    if al_equal(hd, "f=="):
        return "oeq"
    elif al_equal(hd, "f!="):
        return "une"
    elif al_equal(hd, "f<"):
        return "olt"
    elif al_equal(hd, "f<="):
        return "ole"
    elif al_equal(hd, "f>"):
        return "ogt"
    elif al_equal(hd, "f>="):
        return "oge"
    elif al_equal(hd, "f-ord"):
        return "ord"
    else:
        return None

# Resolves an ISA string, canonical target triple, or target descriptor to its ordered (impl ...) fallback chain.
# Legacy ISA strings ("x86-64", "aarch64") prepend "static" so zero-libc --out-elf builds emit zero external C calls.
def xa_air_rt_target_chain(target):
    if (pairp(target) and (xa_list_len(target) >= 8)):
        return xa_tgt_impl_chain(target)
    elif al_equal(target, "x86-64"):
        return ["static", "x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"]
    elif al_equal(target, "aarch64"):
        return ["static", "aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"]
    elif stringp(target):
        td = xa_tgt_lookup(target)
        if (not (td is None)):
            return xa_tgt_impl_chain(td)
        else:
            return [target, "portable"]
    else:
        return ["portable"]

# Reports whether a target string or descriptor belongs to the Apple (Darwin/iOS) target family.
def xa_air_rt_target_apple_p(target):
    return al_bool((not (xa_air_rt_in_list_p("apple", xa_air_rt_target_chain(target)) is None)))

# Reports whether a target string or descriptor belongs to the Windows target family.
def xa_air_rt_target_windows_p(target):
    return al_bool((not (xa_air_rt_in_list_p("windows", xa_air_rt_target_chain(target)) is None)))

# Reports whether a target lowers Linux (sys ...) forms through PAL bridge routines (Apple or Windows).
def xa_air_rt_target_pal_sys_p(target):
    return al_or(xa_air_rt_target_apple_p(target), lambda: xa_air_rt_target_windows_p(target))

# Maps a Linux syscall name to its PAL compatibility bridge routine when lowering for Apple or Windows.
def xa_air_rt_sys_pal_name(sname):
    if al_equal(sname, "mmap"):
        return "rt_pal_sys_mmap"
    elif al_equal(sname, "munmap"):
        return "rt_pal_munmap"
    elif al_equal(sname, "mprotect"):
        return "rt_pal_mprotect"
    elif al_equal(sname, "madvise"):
        return "rt_pal_madvise"
    elif al_equal(sname, "close"):
        return "rt_pal_close"
    elif al_equal(sname, "read"):
        return "rt_pal_read"
    elif al_equal(sname, "write"):
        return "rt_pal_write"
    elif al_equal(sname, "openat"):
        return "rt_pal_sys_openat"
    elif al_equal(sname, "exit_group"):
        return "rt_pal_exit"
    elif al_equal(sname, "sched_yield"):
        return "rt_pal_sched_yield"
    elif al_equal(sname, "gettid"):
        return "rt_pal_tid"
    elif al_equal(sname, "getrandom"):
        return "rt_pal_sys_getrandom"
    elif al_equal(sname, "clock_gettime"):
        return "rt_pal_sys_clock_gettime"
    elif al_equal(sname, "nanosleep"):
        return "rt_pal_sys_nanosleep"
    elif al_equal(sname, "futex"):
        return "rt_pal_sys_futex"
    elif al_equal(sname, "fcntl"):
        return "rt_pal_sys_fcntl"
    elif al_equal(sname, "socket"):
        return "rt_pal_socket"
    elif al_equal(sname, "bind"):
        return "rt_pal_bind"
    elif al_equal(sname, "listen"):
        return "rt_pal_listen"
    elif al_equal(sname, "accept4"):
        return "rt_pal_sys_accept4"
    elif al_equal(sname, "connect"):
        return "rt_pal_connect"
    elif al_equal(sname, "sendto"):
        return "rt_pal_sendto"
    elif al_equal(sname, "recvfrom"):
        return "rt_pal_recvfrom"
    elif al_equal(sname, "setsockopt"):
        return "rt_pal_setsockopt"
    elif al_equal(sname, "shutdown"):
        return "rt_pal_shutdown"
    elif al_equal(sname, "ppoll"):
        return "rt_pal_sys_ppoll"
    elif al_equal(sname, "pipe2"):
        return "rt_pal_sys_pipe2"
    elif al_equal(sname, "mkdirat"):
        return "rt_pal_sys_mkdirat"
    elif al_equal(sname, "unlinkat"):
        return "rt_pal_sys_unlinkat"
    elif al_equal(sname, "renameat"):
        return "rt_pal_sys_renameat"
    elif al_equal(sname, "readlinkat"):
        return "rt_pal_sys_readlinkat"
    elif al_equal(sname, "getcwd"):
        return "rt_pal_getcwd"
    elif al_equal(sname, "fchmod"):
        return "rt_pal_sys_fchmod"
    elif al_equal(sname, "fchmodat"):
        return "rt_pal_sys_fchmodat"
    elif al_equal(sname, "wait4"):
        return "rt_pal_sys_wait4"
    elif al_equal(sname, "kill"):
        return "rt_pal_sys_kill"
    elif al_equal(sname, "dup3"):
        return "rt_pal_sys_dup3"
    elif al_equal(sname, "ioctl"):
        return "rt_pal_sys_ioctl"
    elif al_equal(sname, "rt_sigaction"):
        return "rt_pal_sys_sigaction"
    elif al_equal(sname, "prlimit64"):
        return "rt_pal_sys_prlimit64"
    elif al_equal(sname, "getrlimit"):
        return "rt_pal_sys_getrlimit"
    elif al_equal(sname, "prctl"):
        return "rt_pal_sys_enosys5"
    elif al_equal(sname, "seccomp"):
        return "rt_pal_sys_enosys3"
    elif al_equal(sname, "close_range"):
        return "rt_pal_sys_enosys3"
    elif al_equal(sname, "clone"):
        return "rt_pal_sys_enosys5"
    elif al_equal(sname, "execve"):
        return "rt_pal_sys_enosys3"
    elif al_equal(sname, "statx"):
        return "rt_pal_sys_statx"
    elif al_equal(sname, "newfstatat"):
        return "rt_pal_sys_fstatat"
    elif al_equal(sname, "getdents64"):
        return "rt_pal_sys_enosys3"
    elif al_equal(sname, "pread64"):
        return "rt_pal_sys_enosys4"
    elif al_equal(sname, "pwrite64"):
        return "rt_pal_sys_enosys4"
    elif al_equal(sname, "fdatasync"):
        return "rt_pal_sys_enosys1"
    elif al_equal(sname, "ftruncate"):
        return "rt_pal_sys_enosys2"
    elif al_equal(sname, "fallocate"):
        return "rt_pal_sys_enosys4"
    elif al_equal(sname, "fsync"):
        return "rt_pal_sys_enosys1"
    elif al_equal(sname, "flock"):
        return "rt_pal_sys_enosys2"
    elif al_equal(sname, "io_uring_setup"):
        return "rt_pal_sys_enosys2"
    elif al_equal(sname, "io_uring_enter"):
        return "rt_pal_sys_enosys6"
    else:
        return "rt_pal_sys_enosys0"

# Compatibility alias mapping a Linux syscall name to its PAL bridge routine on Apple or Windows targets.
def xa_air_rt_apple_sys_pal_name(sname):
    return xa_air_rt_sys_pal_name(sname)

# Searches (impl ...) arms for the exact key string and returns its body list or nil.
def xa_air_rt_find_impl_arm(arms, key):
    if (arms is None):
        return None
    else:
        a = head(arms)
        k = (xa_air_rt_kw_str(head(a)) if pairp(a) else None)
        if al_equal(k, key):
            return tail(a)
        else:
            return xa_air_rt_find_impl_arm(tail(arms), key)

# Walks an ordered target-chain list, returning the first matching (impl ...) arm body or nil.
def xa_air_rt_pick_impl_chain(arms, chain):
    if (chain is None):
        return None
    else:
        hit = xa_air_rt_find_impl_arm(arms, head(chain))
        if (not (hit is None)):
            return hit
        else:
            return xa_air_rt_pick_impl_chain(arms, tail(chain))

# Selects the highest-priority matching target arm from an (impl ...) form using the target's impl-chain.
def xa_air_rt_pick_impl(arms, target):
    return xa_air_rt_pick_impl_chain(arms, xa_air_rt_target_chain(target))

# Snapshots the current SSA operand for each listed slot ID to form branch/jump block arguments.
def xa_air_rt_sids_ops(sids, svals, acc):
    if (sids is None):
        return reverse(acc)
    else:
        sid = head(sids)
        h = xa_sb_get(sid, svals)
        return xa_air_rt_sids_ops(tail(sids), svals, cons(([sym("imm-i"), 0] if (h is None) else tail(h)), acc))

# Finds active slot IDs whose SSA operands differ between two branches and therefore need join parameters.
def xa_air_rt_diff_sids_loop(sids, v1, v2, acc):
    if (sids is None):
        return reverse(acc)
    else:
        sid = head(sids)
        h1 = xa_sb_get(sid, v1)
        h2 = xa_sb_get(sid, v2)
        o1 = (None if (h1 is None) else tail(h1))
        o2 = (None if (h2 is None) else tail(h2))
        return xa_air_rt_diff_sids_loop(tail(sids), v1, v2, (acc if al_equal(o1, o2) else cons(sid, acc)))

# Creates fresh SSA block parameters for mutated slots and returns the updated slot-to-operand map.
def xa_air_rt_mk_blk_params(sids, pfx, stys, st, params_acc, vals_map):
    if (sids is None):
        return [reverse(params_acc), vals_map, st]
    else:
        sid = head(sids)
        ty = tail(xa_sb_get(sid, stys))
        vr = xa_air_rt_fresh_val(pfx, st)
        vn = head(vr)
        st1 = tail(vr)
        return xa_air_rt_mk_blk_params(tail(sids), pfx, stys, st1, cons([vn, ty, None], params_acc), xa_sb_put(sid, [sym("var"), vn], vals_map))

# Backpatches a branch's placeholder "__pending__" jump terminator once the join block and phi args are known.
def xa_air_rt_patch_last_jump(fblks, target_bid, jblk_name, args):
    return xa_air_rt_patch_fblks_loop(fblks, target_bid, jblk_name, args, None)

# Searches closed blocks for a specific predecessor block and replaces its terminator with a finalized jump.
def xa_air_rt_patch_fblks_loop(fblks, target_bname, jblk_name, args, acc):
    if (fblks is None):
        return reverse(acc)
    else:
        fb = head(fblks)
        if al_equal(nth(0, fb), target_bname):
            nfb = [
                nth(0, fb),
                nth(1, fb),
                nth(2, fb),
                xa_air_mk_term("jump", [[sym("blk-ref"), jblk_name, args]], None, None),
                nth(4, fb)
            ]
            return xa_rev_prepend(acc, cons(nfb, tail(fblks)))
        else:
            return xa_air_rt_patch_fblks_loop(tail(fblks), target_bname, jblk_name, args, cons(fb, acc))

# Closes the current open block with an unconditional jump carrying block arguments.
def xa_air_rt_close_with_jump(bname, args, st):
    return xa_air_rt_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), bname, args]], None, None), st)

# Distinguishes integer literals from f64 constants during condition and memory-address folding.
def xa_air_rt_int_lit_p(x):
    return (numberp(x) and al_bool((not f64p(x))))

# Detects statically true integer `==`/`!=` literal comparisons so `while` and `step-cond` can elide dead tests.
def xa_air_rt_const_true_p(form):
    if (pairp(form) and
        al_truthy(xa_air_proper_list_p(form)) and
        al_equal(xa_list_len(form), 3) and
        al_truthy(xa_air_rt_int_lit_p(nth(1, form))) and
        al_truthy(xa_air_rt_int_lit_p(nth(2, form)))):
        hd = xa_air_rt_kw_str(head(form))
        return (
            (al_equal(hd, "==") and al_bool(al_num_eq(nth(1, form), nth(2, form)))) or
            (al_equal(hd, "!=") and al_bool((not al_num_eq(nth(1, form), nth(2, form)))))
        )
    else:
        return None

# Recognizes expressions guaranteed to yield an AIR `b1` value for direct short-circuit branching and `select`-to-`zext` lowering.
def xa_air_rt_b1_expr_p(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)))):
        return None
    else:
        hd = xa_air_rt_kw_str(head(form))
        if (not (xa_air_rt_cmp_op(hd) is None)):
            return True
        elif (not (xa_air_rt_fcmp_op(hd) is None)):
            return True
        elif al_equal(hd, "not"):
            return True
        elif (al_equal(hd, "and") or al_equal(hd, "or")):
            if (tail(form) is None):
                return True
            else:
                return xa_air_rt_b1_expr_p(nth(1, form))
        else:
            return None

# Scans a loop body worklist (skipping nested `while`s and picking the active `impl` branch) to detect
# whether any `break` exits the enclosing loop.
def xa_air_rt_scan_break_loop(wl, target):
    if (wl is None):
        return None
    else:
        f = head(wl)
        rest = tail(wl)
        if (not (pairp(f) and al_truthy(xa_air_proper_list_p(f)))):
            return xa_air_rt_scan_break_loop(rest, target)
        else:
            hd = xa_air_rt_kw_str(head(f))
            if al_equal(hd, "break"):
                return True
            elif al_equal(hd, "while"):
                return xa_air_rt_scan_break_loop(rest, target)
            elif al_equal(hd, "progn"):
                return xa_air_rt_scan_break_loop(xa_append_fast(tail(f), rest), target)
            elif (al_equal(hd, "let") or al_equal(hd, "let*")):
                return xa_air_rt_scan_break_loop(xa_append_fast(tail(tail(f)), rest), target)
            elif al_equal(hd, "let-mv"):
                return xa_air_rt_scan_break_loop(xa_append_fast(tail(tail(tail(f))), rest), target)
            elif al_equal(hd, "if"):
                wl1 = (cons(nth(3, f), rest) if (xa_list_len(f) >= 4) else rest)
                return xa_air_rt_scan_break_loop(cons(nth(2, f), wl1), target)
            elif (al_equal(hd, "when") or al_equal(hd, "unless")):
                return xa_air_rt_scan_break_loop(xa_append_fast(tail(tail(f)), rest), target)
            elif al_equal(hd, "impl"):
                br = xa_air_rt_pick_impl(tail(f), target)
                if (br is None):
                    return xa_air_rt_scan_break_loop(rest, target)
                else:
                    return xa_air_rt_scan_break_loop(xa_append_fast(br, rest), target)
            else:
                return xa_air_rt_scan_break_loop(rest, target)

# Guards folded memory displacements within +/-1 MiB so combined offsets stay safely within native addressing-mode limits.
def xa_air_rt_disp_ok_p(d):
    return (al_bool((d >= -1048576)) and al_bool((d <= 1048576)))

# Peels constant integer offsets out of nested `+`/`-` chains into a `(residual . disp)` pair whenever
# the accumulated displacement stays in range.
def xa_air_rt_peel_i64_const(expr, acc):
    if (pairp(expr) and al_truthy(xa_air_proper_list_p(expr)) and al_equal(xa_list_len(expr), 3)):
        hd = xa_air_rt_kw_str(head(expr))
        a = nth(1, expr)
        b = nth(2, expr)
        if (al_equal(hd, "+") and
            al_truthy(xa_air_rt_int_lit_p(b)) and
            al_truthy(xa_air_rt_disp_ok_p((acc + b)))):
            return xa_air_rt_peel_i64_const(a, (acc + b))
        elif (al_equal(hd, "+") and
            al_truthy(xa_air_rt_int_lit_p(a)) and
            al_truthy(xa_air_rt_disp_ok_p((acc + a)))):
            return xa_air_rt_peel_i64_const(b, (acc + a))
        elif (al_equal(hd, "-") and
            al_truthy(xa_air_rt_int_lit_p(b)) and
            al_truthy(xa_air_rt_disp_ok_p((acc - b)))):
            return xa_air_rt_peel_i64_const(a, (acc - b))
        else:
            return cons(expr, acc)
    else:
        return cons(expr, acc)

# Extracts a constant byte displacement from `i64->ptr` (canceling `val->i64` round-trips) or constant `ptr+`
# bases, returning `(base . disp)`.
def xa_air_rt_peel_base(base_form):
    if (pairp(base_form) and al_truthy(xa_air_proper_list_p(base_form))):
        hd = xa_air_rt_kw_str(head(base_form))
        n = xa_list_len(base_form)
        if (al_equal(hd, "i64->ptr") and al_equal(n, 2)):
            pr = xa_air_rt_peel_i64_const(nth(1, base_form), 0)
            e0 = head(pr)
            k0 = tail(pr)
            if (pairp(e0) and
                al_truthy(xa_air_proper_list_p(e0)) and
                al_equal(xa_list_len(e0), 2) and
                al_equal(xa_air_rt_kw_str(head(e0)), "val->i64")):
                return cons(nth(1, e0), k0)
            elif al_num_eq(k0, 0):
                return cons(base_form, 0)
            else:
                return cons([sym("i64->ptr"), e0], k0)
        elif (al_equal(hd, "ptr+") and
            al_equal(n, 3) and
            al_truthy(xa_air_rt_int_lit_p(nth(2, base_form))) and
            al_truthy(xa_air_rt_disp_ok_p(nth(2, base_form)))):
            return cons(nth(1, base_form), nth(2, base_form))
        else:
            return cons(base_form, 0)
    else:
        return cons(base_form, 0)

# Matches scaled-index expressions (`*` by scale, or `shl` by 2/3 for scale 4/8) and returns the unscaled
# index expression or `nil` for SIB folding.
def xa_air_rt_match_scaled(expr, scale):
    if (pairp(expr) and al_truthy(xa_air_proper_list_p(expr)) and al_equal(xa_list_len(expr), 3)):
        hd = xa_air_rt_kw_str(head(expr))
        a = nth(1, expr)
        b = nth(2, expr)
        if (al_equal(hd, "*") and al_truthy(xa_air_rt_int_lit_p(b)) and al_num_eq(b, scale)):
            return a
        elif (al_equal(hd, "*") and al_truthy(xa_air_rt_int_lit_p(a)) and al_num_eq(a, scale)):
            return b
        elif (al_equal(hd, "shl") and
            al_num_eq(scale, 8) and
            al_truthy(xa_air_rt_int_lit_p(b)) and
            al_num_eq(b, 3)):
            return a
        elif (al_equal(hd, "shl") and
            al_num_eq(scale, 4) and
            al_truthy(xa_air_rt_int_lit_p(b)) and
            al_num_eq(b, 2)):
            return a
        else:
            return None
    else:
        return None

# Maps an AIR memory element type to its native SIB index scale (8, 4, 1) or 0 when indexed addressing is unsupported.
def xa_air_rt_native_sib_scale(mty):
    if (al_equal(mty, "i64") or al_equal(mty, "val") or al_equal(mty, "ptr")):
        return 8
    elif al_equal(mty, "i32"):
        return 4
    elif al_equal(mty, "i8"):
        return 1
    else:
        return 0

# Returns either (list 'load base-form off-form) or (list 'loadx base-form idx-form scale disp)
def xa_air_rt_fold_mem(mty, base_form, off_form):
    bp = xa_air_rt_peel_base(base_form)
    b0 = head(bp)
    k0 = tail(bp)
    op = xa_air_rt_peel_i64_const(off_form, 0)
    o0 = head(op)
    k1 = tail(op)
    tot = (k0 + k1)
    sc = xa_air_rt_native_sib_scale(mty)
    if (al_truthy(xa_air_rt_int_lit_p(o0)) and al_truthy(xa_air_rt_disp_ok_p((o0 + tot)))):
        cdisp = (o0 + tot)
        if ((sc > 0) and
            pairp(b0) and
            al_truthy(xa_air_proper_list_p(b0)) and
            al_equal(xa_list_len(b0), 2) and
            al_equal(xa_air_rt_kw_str(head(b0)), "i64->ptr") and
            pairp(nth(1, b0)) and
            al_truthy(xa_air_proper_list_p(nth(1, b0))) and
            al_equal(xa_list_len(nth(1, b0)), 3) and
            al_equal(xa_air_rt_kw_str(head(nth(1, b0))), "+")):
            a1 = nth(1, nth(1, b0))
            a2 = nth(2, nth(1, b0))
            idx2 = (a2 if al_num_eq(sc, 1) else xa_air_rt_match_scaled(a2, sc))
            idx1 = (None if (not (idx2 is None)) else (None if al_num_eq(sc, 1) else xa_air_rt_match_scaled(a1, sc)))
            if (not (idx2 is None)):
                bp2 = xa_air_rt_peel_base([sym("i64->ptr"), a1])
                if al_truthy(xa_air_rt_disp_ok_p((cdisp + tail(bp2)))):
                    return [sym("loadx"), head(bp2), idx2, sc, (cdisp + tail(bp2))]
                else:
                    return [sym("load"), b0, cdisp]
            elif ((not (idx1 is None)) and symbolp(a2)):
                bp2 = xa_air_rt_peel_base([sym("i64->ptr"), a2])
                if al_truthy(xa_air_rt_disp_ok_p((cdisp + tail(bp2)))):
                    return [sym("loadx"), head(bp2), idx1, sc, (cdisp + tail(bp2))]
                else:
                    return [sym("load"), b0, cdisp]
            else:
                return [sym("load"), b0, cdisp]
        else:
            return [sym("load"), b0, cdisp]
    elif ((sc > 1) and al_truthy(xa_air_rt_disp_ok_p(tot))):
        idx = xa_air_rt_match_scaled(o0, sc)
        if (not (idx is None)):
            return [sym("loadx"), b0, idx, sc, tot]
        elif al_num_eq(k0, 0):
            return [sym("load"), b0, off_form]
        else:
            return [sym("load"), b0, [sym("+"), off_form, k0]]
    elif (al_num_eq(sc, 1) and al_truthy(xa_air_rt_disp_ok_p(tot))):
        return [sym("loadx"), b0, o0, 1, tot]
    else:
        if al_num_eq(k0, 0):
            return [sym("load"), b0, off_form]
        else:
            return [sym("load"), base_form, off_form]

# Lowers boolean conditions directly into CFG branches (inverting `not`, short-circuiting `b1` `and`/`or`,
# and eliding constant-true tests) before falling back to value evaluation.
def xa_air_rt_step_cond(cond_e, tb, targs, fb, fargs, kstk, st):
    if al_truthy(xa_air_rt_const_true_p(cond_e)):
        return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(tb, targs, st))
    elif (pairp(cond_e) and al_truthy(xa_air_proper_list_p(cond_e))):
        hd = xa_air_rt_kw_str(head(cond_e))
        n = xa_list_len(cond_e)
        if (al_equal(hd, "not") and al_equal(n, 2)):
            return xa_air_rt_step_cond(nth(1, cond_e), fb, fargs, tb, targs, kstk, st)
        elif (al_equal(hd, "and") and al_equal(n, 1)):
            return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(tb, targs, st))
        elif (al_equal(hd, "and") and al_equal(n, 2)):
            return xa_air_rt_step_cond(nth(1, cond_e), tb, targs, fb, fargs, kstk, st)
        elif (al_equal(hd, "and") and (n >= 3) and al_truthy(xa_air_rt_b1_expr_p(nth(1, cond_e)))):
            brm = xa_air_rt_fresh_blk("ca_", st)
            mid = head(brm)
            rest_e = (nth(2, cond_e) if al_equal(n, 3) else cons(sym("and"), tail(tail(cond_e))))
            return xa_air_rt_step_cond(nth(1, cond_e), mid, None, fb, fargs, cons([sym("k-cond-next"), mid, rest_e, tb, targs, fb, fargs], kstk), tail(brm))
        elif (al_equal(hd, "or") and al_equal(n, 1)):
            return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(fb, fargs, st))
        elif (al_equal(hd, "or") and al_equal(n, 2)):
            return xa_air_rt_step_cond(nth(1, cond_e), tb, targs, fb, fargs, kstk, st)
        elif (al_equal(hd, "or") and (n >= 3) and al_truthy(xa_air_rt_b1_expr_p(nth(1, cond_e)))):
            brm = xa_air_rt_fresh_blk("co_", st)
            mid = head(brm)
            rest_e = (nth(2, cond_e) if al_equal(n, 3) else cons(sym("or"), tail(tail(cond_e))))
            return xa_air_rt_step_cond(nth(1, cond_e), tb, targs, mid, None, cons([sym("k-cond-next"), mid, rest_e, tb, targs, fb, fargs], kstk), tail(brm))
        else:
            return xa_air_rt_step([sym("expr"), cond_e], cons([sym("k-br-cond"), tb, targs, fb, fargs], kstk), st)
    else:
        return xa_air_rt_step([sym("expr"), cond_e], cons([sym("k-br-cond"), tb, targs, fb, fargs], kstk), st)

# Resolves a thread-context (TC) slot's AIR type ("val" for GC-traced slots, "i64" for raw slots).
def xa_air_rt_tc_slot_ty(sname):
    info = xa_air_tc_slot_info(sname)
    if (info is None):
        raise RuntimeError(("xa-air-rt: unknown TC slot " + sname))
    elif al_truthy(nth(1, info)):
        return "val"
    else:
        return "i64"

# Looks up a lexical variable's current SSA operand and AIR type, erroring if unbound.
def xa_air_rt_eval_var(nm, st):
    key = (nm if stringp(nm) else format_sexp(nm))
    h = xa_sb_get(key, xa_air_rt_st_env(st))
    sid = (None if (h is None) else tail(h))
    if (sid is None):
        raise RuntimeError(("xa-air-rt: unbound variable " + key))
    else:
        vop = tail(xa_sb_get(sid, xa_air_rt_st_svals(st)))
        ty = tail(xa_sb_get(sid, xa_air_rt_st_stys(st)))
        return cons(vop, ty)

# Parses (let-mv ((name ty) ...) ...) multi-value result bindings into (name . ty) pairs.
def xa_air_rt_parse_mv_bindings(bs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        if (not (pairp(b) and al_equal(xa_list_len(b), 2))):
            raise RuntimeError("xa-air-rt: let-mv binding must be (name ty)")
        else:
            nm = xa_air_ident_str(nth(0, b))
            ty = xa_air_rt_parse_ty(nth(1, b))
            if (not stringp(nm)):
                raise RuntimeError("xa-air-rt: let-mv binding name must be identifier")
            else:
                return xa_air_rt_parse_mv_bindings(tail(bs), cons(cons(nm, ty), acc))

# Allocates fresh SSA destination names for a multi-value instruction (ovf arithmetic, CAS, multi-ret call).
def xa_air_rt_fresh_mv_dsts(bs, pfx, st, dsts_rev, vars_rev):
    if (bs is None):
        return [reverse(dsts_rev), reverse(vars_rev), st]
    else:
        b = head(bs)
        nm = head(b)
        ty = tail(b)
        vr = xa_air_rt_fresh_val(pfx, st)
        vn = head(vr)
        return xa_air_rt_fresh_mv_dsts(tail(bs), pfx, tail(vr), cons([vn, ty], dsts_rev), cons([nm, ty, [sym("var"), vn]], vars_rev))

# Emits branchless 64-bit SWAR Hamming weight using pure integer ALU ops (ISR-safe, zero CPUID/FP/SIMD).
def xa_air_rt_emit_popcnt_swar(op, st):
    s1 = xa_air_rt_emit1("ps_", "i64", "l.shr", [op, [sym("imm-i"), 1]], st)
    m1 = xa_air_rt_emit1("ps_", "i64", "l.and", [head(head(s1)), [sym("imm-i"), 6148914691236517205]], tail(s1))
    x1 = xa_air_rt_emit1("ps_", "i64", "l.sub", [op, head(head(m1))], tail(m1))
    a2 = xa_air_rt_emit1("ps_", "i64", "l.and", [head(head(x1)), [sym("imm-i"), 3689348814741910323]], tail(x1))
    s2 = xa_air_rt_emit1("ps_", "i64", "l.shr", [head(head(x1)), [sym("imm-i"), 2]], tail(a2))
    b2 = xa_air_rt_emit1("ps_", "i64", "l.and", [head(head(s2)), [sym("imm-i"), 3689348814741910323]], tail(s2))
    x2 = xa_air_rt_emit1("ps_", "i64", "l.add", [head(head(a2)), head(head(b2))], tail(b2))
    s3 = xa_air_rt_emit1("ps_", "i64", "l.shr", [head(head(x2)), [sym("imm-i"), 4]], tail(x2))
    a3 = xa_air_rt_emit1("ps_", "i64", "l.add", [head(head(x2)), head(head(s3))], tail(s3))
    x3 = xa_air_rt_emit1("ps_", "i64", "l.and", [head(head(a3)), [sym("imm-i"), 1085102592571150095]], tail(a3))
    p4 = xa_air_rt_emit1("ps_", "i64", "l.mul", [head(head(x3)), [sym("imm-i"), 72340172838076673]], tail(x3))
    return xa_air_rt_emit1("ps_", "i64", "l.shr", [head(head(p4)), [sym("imm-i"), 56]], tail(p4))

# Emits the AIR-L instruction for a unary Alien-S v2 operator (casts, bitops, float converts, boolean not).
def xa_air_rt_apply_unop(hd, pair_op, st):
    op = head(pair_op)
    if al_equal(hd, "val->i64"):
        return xa_air_rt_emit1("vb_", "i64", "l.val.bits", [op], st)
    elif al_equal(hd, "i64->val"):
        return xa_air_rt_emit1("iv_", "val", "l.val.from.i64", [op], st)
    elif al_equal(hd, "ptr->i64"):
        return xa_air_rt_emit1("pi_", "i64", "l.ptr.to.i64", [op], st)
    elif al_equal(hd, "i64->ptr"):
        return xa_air_rt_emit1("ip_", "ptr", "l.i64.to.ptr", [op], st)
    elif al_equal(hd, "fix-word"):
        return xa_air_rt_emit1("fx_", "val", "l.fix.word", [op], st)
    elif al_equal(hd, "neg"):
        return xa_air_rt_emit1("ng_", "i64", "l.neg", [op], st)
    elif al_equal(hd, "fsqrt"):
        return xa_air_rt_emit1("sq_", "f64", "l.fsqrt", [op], st)
    elif al_equal(hd, "ffloor"):
        return xa_air_rt_emit1("fl_", "f64", "l.ffloor", [op], st)
    elif al_equal(hd, "fceil"):
        return xa_air_rt_emit1("cl_", "f64", "l.fceil", [op], st)
    elif al_equal(hd, "ftrunc"):
        return xa_air_rt_emit1("tr_", "f64", "l.ftrunc", [op], st)
    elif al_equal(hd, "i64->f64"):
        return xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.i64", [op], st)
    elif al_equal(hd, "f64->i64"):
        return xa_air_rt_emit1("ci_", "i64", "l.cvt.i64.f64", [op], st)
    elif al_equal(hd, "f32->f64"):
        return xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.f32", [op], st)
    elif al_equal(hd, "f64->f32"):
        return xa_air_rt_emit1("cf_", "f32", "l.cvt.f32.f64", [op], st)
    elif al_equal(hd, "popcnt"):
        return xa_air_rt_emit1("pc_", "i64", "l.popcnt", [op], st)
    elif al_equal(hd, "popcnt-swar"):
        return xa_air_rt_emit_popcnt_swar(op, st)
    elif al_equal(hd, "clz"):
        return xa_air_rt_emit1("lz_", "i64", "l.clz", [op], st)
    elif al_equal(hd, "ctz"):
        return xa_air_rt_emit1("tz_", "i64", "l.ctz", [op], st)
    elif al_equal(hd, "bswap32"):
        return xa_air_rt_emit1("bs_", "i32", "l.bswap", [op], st)
    elif al_equal(hd, "bswap64"):
        return xa_air_rt_emit1("bs_", "i64", "l.bswap", [op], st)
    elif al_equal(hd, "not"):
        r1 = xa_air_rt_emit1("nz_", "i64", "l.zext", [[sym("imm-type"), "i64"], op], st)
        return xa_air_rt_emit1("nt_", "b1", "l.eq", [head(head(r1)), [sym("imm-i"), 0]], tail(r1))
    else:
        raise RuntimeError(("xa-air-rt: unknown unary op " + hd))

# Emits `opc a b` (true means out of bounds) in the open block and closes it with a branch to err-ref
# or a fresh continuation block; returns (continuation-block . st) with the continuation still unopened.
def xa_air_rt_s_guard(opc, a, b, err_ref, st):
    c = xa_air_rt_emit1("ck_", "b1", opc, [a, b], st)
    nx = xa_air_rt_fresh_blk("sck_", tail(c))
    br = xa_air_mk_term("br", [head(head(c)), err_ref, [sym("blk-ref"), head(nx), None]], None, None)
    return cons(head(nx), xa_air_rt_close_blk(br, tail(nx)))

# Emits guard specs in order: `(opc a b)` traps when true (b may be 'tmp), `("subk" x k)` sets tmp = x - k and
# `("addk" x k)` sets tmp = x + k.
# Returns (pending-block . st): pending, when non-nil, is the closed predecessor's unopened continuation.
def xa_air_rt_s_guards_loop(specs, tmp, err_ref, nxt, st):
    if (specs is None):
        return cons(nxt, st)
    else:
        st1 = (st if (nxt is None) else xa_air_rt_open_blk(nxt, None, None, st))
        sp = head(specs)
        if (al_equal(head(sp), "subk") or al_equal(head(sp), "addk")):
            r = xa_air_rt_emit1("lm_", "i64", ("l.sub" if al_equal(head(sp), "subk") else "l.add"), [nth(1, sp), [sym("imm-i"), nth(2, sp)]], st1)
            return xa_air_rt_s_guards_loop(tail(specs), head(head(r)), err_ref, None, tail(r))
        else:
            g = xa_air_rt_s_guard(head(sp), nth(1, sp), (tmp if al_eq(nth(2, sp), sym("tmp")) else nth(2, sp)), err_ref, st1)
            return xa_air_rt_s_guards_loop(tail(specs), tmp, err_ref, head(g), tail(g))

# Emits typed Alien-S bounds guards (ending in a guard), one shared cold `trap bounds` block, and
# opens the in-bounds continuation block.
def xa_air_rt_s_guarded(specs, st):
    chk = (raise_err("xa-air-rt: checked access without guards") if (specs is None) else True)
    err = xa_air_rt_fresh_blk("soob_", st)
    pc = xa_air_rt_st_pcache(st)
    r = xa_air_rt_s_guards_loop(specs, None, [sym("blk-ref"), head(err), None], None, tail(err))
    __th_1 = xa_air_rt_open_blk(head(err), None, ["cold"], tail(r))
    __th_2 = xa_air_rt_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), "bounds"]], None, None), __th_1)
    __th_3 = xa_air_rt_open_blk(head(r), None, None, __th_2)
    return xa_air_rt_st_set_pcache_to(pc, __th_3)

# Argument-order adapter of xa-air-rt-st-set-pcache for `->>` pipelines.
def xa_air_rt_st_set_pcache_to(c, st):
    return xa_air_rt_st_set_pcache(st, c)

# Guard specs for a checked access. For span > 1, guard len before computing len - span, unless "range" proves
# len >= span. The unsigned comparison rejects both negative and too-large indices. "none" keeps no index checks.
# "bounded" (index proven in a small nonnegative range) needs only `len < idx + span`, which cannot wrap.
def xa_air_rt_s_idx_specs(mode, len_2, idx, span):
    neg = ["l.lt", idx, [sym("imm-i"), 0]]
    has_end = (al_equal(mode, "both") or al_equal(mode, "end"))
    if ((span > 1) and al_equal(mode, "range")):
        return [["subk", len_2, span], ["l.ugt", idx, sym("tmp")]]
    elif ((span > 1) and al_equal(mode, "bounded") and al_eq(xa_air_v_op_tag(idx), sym("imm-i"))):
        return [["l.lt", len_2, [sym("imm-i"), (xa_air_v_op_arg1(idx) + span)]]]
    elif ((span > 1) and al_equal(mode, "bounded")):
        return [["addk", idx, span], ["l.lt", len_2, sym("tmp")]]
    elif (not (al_truthy(has_end) or al_equal(mode, "neg") or al_equal(mode, "none"))):
        raise RuntimeError(("xa-air-rt: unknown typed Alien-S check mode " + str(mode)))
    elif ((span > 1) and al_truthy(has_end)):
        return [["l.lt", len_2, [sym("imm-i"), span]], ["subk", len_2, span], ["l.ugt", idx, sym("tmp")]]
    elif al_equal(mode, "none"):
        return None
    elif (span > 1):
        return [neg]
    elif al_equal(mode, "both"):
        return [neg, ["l.ge", idx, len_2]]
    elif al_equal(mode, "end"):
        return [["l.ge", idx, len_2]]
    else:
        return [neg]

# Checked byte read for typed Alien-S `at`: emits the index guards mode requires, then zero-extends the byte.
def xa_air_rt_s_byte_at(mode, ptr, len_2, idx, st):
    st1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(mode, len_2, idx, 1), st)
    byte = xa_air_rt_emit1("ld_", "i8", "l.load", [[sym("imm-type"), "i8"], ptr, idx], st1)
    return xa_air_rt_emit1("cv_", "i64", "l.zext", [[sym("imm-type"), "i64"], head(head(byte))], tail(byte))

# Checked little-endian 8-byte read for typed Alien-S `load-u64` (unaligned; both targets are little-endian).
def xa_air_rt_s_load_u64(mode, ptr, len_2, idx, st):
    st1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(mode, len_2, idx, 8), st)
    return xa_air_rt_emit1("ld_", "i64", "l.load", [[sym("imm-type"), "i64"], ptr, idx], st1)

# Checked byte store for typed Alien-S `put!`: the index guards mode requires, then a value guard
# (unsigned val > 255) before truncating and storing i8.
def xa_air_rt_s_byte_put(mode, ptr, len_2, idx, val, st):
    specs = xa_append_fast(xa_air_rt_s_idx_specs(mode, len_2, idx, 1), [["l.ugt", val, [sym("imm-i"), 255]]])
    st1 = xa_air_rt_s_guarded(specs, st)
    bval = xa_air_rt_emit1("cv_", "i8", "l.trunc", [[sym("imm-type"), "i8"], val], st1)
    return xa_air_rt_emit0("l.store", [[sym("imm-type"), "i8"], ptr, idx, head(head(bval))], tail(bval))

# Maps typed Alien-S access byte width (1, 2, 4, or 8) to its AIR-L integer memory type string.
def xa_air_rt_s_width_ty(w):
    if al_num_eq(w, 1):
        return "i8"
    elif al_num_eq(w, 2):
        return "i16"
    elif al_num_eq(w, 4):
        return "i32"
    elif al_num_eq(w, 8):
        return "i64"
    else:
        raise RuntimeError(("xa-air-rt: unsupported Alien-S width " + str(w)))

# Forms the `(base . offset)` address of a checked access once the base index is validated. A literal base index
# stays a single displacement; a variable one with a field offset becomes `ptr + idx` plus an immediate offset, so
# the backend folds the field offset into the memory operand instead of materializing `idx + off` and `ptr + that`.
def xa_air_rt_s_addr(ptr, idx, off, st):
    if al_num_eq(off, 0):
        return cons(cons(ptr, idx), st)
    elif al_eq(xa_air_v_op_tag(idx), sym("imm-i")):
        return cons(cons(ptr, [sym("imm-i"), xa_air_opt_i64_wrap((xa_air_v_op_arg1(idx) + off))]), st)
    else:
        key = (str(ptr) + (" " + str(idx)))
        pc = xa_air_rt_st_pcache(st)
        hit = (
            assoc(key, pc)
            if (al_eq(xa_air_v_op_tag(ptr), sym("var")) and al_eq(xa_air_v_op_tag(idx), sym("var")))
            else None
        )
        if (not (hit is None)):
            return cons(cons(tail(hit), [sym("imm-i"), off]), st)
        else:
            r = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", [ptr, idx], st)
            return cons(
                cons(head(head(r)), [sym("imm-i"), off]),
                xa_air_rt_st_set_pcache(tail(r), cons(cons(key, head(head(r))), pc))
            )

# Checked multi-width little-endian load for typed Alien-S `load-u16`/`load-u32`/`field-get`.
# Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` before adding `off`,
# and zero-extends sub-64-bit loads.
def xa_air_rt_s_load_w(w, off, mode, ptr, len_2, idx, st):
    ok_off = (
        True
        if (numberp(off) and (off >= 0) and ((off + w) <= 65544))
        else raise_err(("xa-air-rt: invalid Alien-S field offset " + str(off)))
    )
    specs = xa_air_rt_s_idx_specs(mode, len_2, idx, (off + w))
    st1 = (st if (specs is None) else xa_air_rt_s_guarded(specs, st))
    ad = xa_air_rt_s_addr(ptr, idx, off, st1)
    mty = xa_air_rt_s_width_ty(w)
    ld = xa_air_rt_emit1("ld_", mty, "l.load", [[sym("imm-type"), mty], head(head(ad)), tail(head(ad))], tail(ad))
    if al_num_eq(w, 8):
        return ld
    else:
        return xa_air_rt_emit1("cv_", "i64", "l.zext", [[sym("imm-type"), "i64"], head(head(ld))], tail(ld))

# True when a stored operand is an integer literal already inside the unsigned width range `0..vmax`.
def xa_air_rt_s_imm_fits_p(val, vmax):
    return (
        (
            lambda k:
                (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 0)) and al_bool((k <= vmax)))))
        )(xa_air_v_op_arg1(val))
        if al_eq(xa_air_v_op_tag(val), sym("imm-i"))
        else None
    )

# Checked multi-width little-endian store for typed Alien-S `put-u16!`/`put-u32!`/`put-u64!`/`field-put!`.
# Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` and unsigned value range before
# storing; an in-range literal needs no value guard.
def xa_air_rt_s_put_w(w, off, mode, ptr, len_2, idx, val, st):
    ok_off = (
        True
        if (numberp(off) and (off >= 0) and ((off + w) <= 65544))
        else raise_err(("xa-air-rt: invalid Alien-S field offset " + str(off)))
    )
    ispecs = xa_air_rt_s_idx_specs(mode, len_2, idx, (off + w))
    vmax = (255 if al_num_eq(w, 1) else (65535 if al_num_eq(w, 2) else (4294967295 if al_num_eq(w, 4) else -1)))
    lit_p = (xa_air_rt_s_imm_fits_p(val, vmax) if (vmax >= 0) else None)
    specs = (
        xa_append_fast(ispecs, [["l.ugt", val, [sym("imm-i"), vmax]]])
        if ((vmax >= 0) and (not al_truthy(lit_p)))
        else ispecs
    )
    st1 = (st if (specs is None) else xa_air_rt_s_guarded(specs, st))
    ad = xa_air_rt_s_addr(ptr, idx, off, st1)
    mty = xa_air_rt_s_width_ty(w)
    if al_num_eq(w, 8):
        return xa_air_rt_emit0("l.store", [[sym("imm-type"), mty], head(head(ad)), tail(head(ad)), val], tail(ad))
    else:
        tval = xa_air_rt_emit1("cv_", mty, "l.trunc", [[sym("imm-type"), mty], val], tail(ad))
        return xa_air_rt_emit0("l.store", [[sym("imm-type"), mty], head(head(ad)), tail(head(ad)), head(head(tval))], tail(tval))

# Checks both the mapping base and the byte offset for natural alignment, then bounds under `mode`.
# Combining the low bits with OR prevents a misaligned base and offset cancelling each other; an aligned immediate
# offset only needs to test `base & mask`. 1-byte MMIO needs no alignment check.
def xa_air_rt_s_mmio_checked(w, mode, len_2, base, idx, val, st):
    mask = (0 if al_num_eq(w, 1) else (1 if al_num_eq(w, 2) else (3 if al_num_eq(w, 4) else (7 if al_num_eq(w, 8) else raise_err("xa-air-rt: invalid MMIO width")))))
    native_p = (
        raise_err("Alien-S: MMIO is not supported on wasm32")
        if al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))
        else True
    )
    vmax = (255 if al_num_eq(w, 1) else (65535 if al_num_eq(w, 2) else (4294967295 if al_num_eq(w, 4) else -1)))
    bchecks = xa_air_rt_s_idx_specs(mode, len_2, idx, w)
    vchecks = (
        xa_append_fast(bchecks, [["l.ugt", val, [sym("imm-i"), vmax]]])
        if (al_truthy(val) and (vmax >= 0) and (not al_truthy(xa_air_rt_s_imm_fits_p(val, vmax))))
        else bchecks
    )
    if al_num_eq(mask, 0):
        if (vchecks is None):
            return st
        else:
            return xa_air_rt_s_guarded(vchecks, st)
    else:
        idx_al = (
            al_eq(xa_air_v_op_tag(idx), sym("imm-i")) and
            al_bool(al_num_eq((xa_air_v_op_arg1(idx) % w), 0))
        )
        low = (
            xa_air_rt_emit1("ma_", "i64", "l.and", [base, [sym("imm-i"), mask]], st)
            if al_truthy(idx_al)
            else (
                lambda bits:
                    xa_air_rt_emit1("ma_", "i64", "l.and", [head(head(bits)), [sym("imm-i"), mask]], tail(bits))
            )(xa_air_rt_emit1("mo_", "i64", "l.or", [base, idx], st))
        )
        return xa_air_rt_s_guarded(cons(["l.ne", head(head(low)), [sym("imm-i"), 0]], vchecks), tail(low))

# Verifies target architecture compatibility for an `l.isa` intrinsic and returns its attribute list.
# local
def xa_air_rt_isa_attrs(kind, sysreg, st):
    info = xa_air_isa_info(kind)
    _ok = (raise_err(("xa-air-rt: unknown ISA intrinsic " + kind)) if (info is None) else True)
    arch = nth(0, info)
    chain = xa_air_rt_target_chain(xa_air_rt_st_target(st))
    _tgt = ((
        True
        if al_truthy(xa_air_rt_in_list_p("x86-64", chain))
        else raise_err(("Alien-S: x86-64 ISA intrinsic " + kind + " is not supported on this target"))
    ) if al_equal(arch, "x64") else ((
        True
        if al_truthy(xa_air_rt_in_list_p("aarch64", chain))
        else raise_err(("Alien-S: AArch64 ISA intrinsic " + kind + " is not supported on this target"))
    ) if al_equal(arch, "a64") else raise_err(("Alien-S: unsupported ISA arch for " + kind))))
    if (sysreg is None):
        return [["isa", kind]]
    else:
        return [["isa", kind], ["sysreg", sysreg]]

# Issues a single volatile register read after validation; u32 is zero-extended to the leaf ABI.
def xa_air_rt_s_mmio_load(extra, vals, st):
    w = (head(extra) if pairp(extra) else extra)
    mode = (xa_air_rt_kw_str(tail(extra)) if pairp(extra) else "both")
    ptr = head(nth(0, vals))
    idx = head(nth(3, vals))
    st1 = xa_air_rt_s_mmio_checked(w, mode, head(nth(1, vals)), head(nth(2, vals)), idx, None, st)
    ty = xa_air_rt_s_width_ty(w)
    ld = xa_air_rt_emit1("mv_", ty, "l.load.vol", [[sym("imm-type"), ty], ptr, idx], st1)
    if al_num_eq(w, 8):
        return ld
    else:
        return xa_air_rt_emit1("cv_", "i64", "l.zext", [[sym("imm-type"), "i64"], head(head(ld))], tail(ld))

# Issues a single volatile register write (never a read/modify/write) after validation.
def xa_air_rt_s_mmio_put(extra, vals, st):
    w = (head(extra) if pairp(extra) else extra)
    mode = (xa_air_rt_kw_str(tail(extra)) if pairp(extra) else "both")
    ptr = head(nth(0, vals))
    idx = head(nth(3, vals))
    val = head(nth(4, vals))
    st1 = xa_air_rt_s_mmio_checked(w, mode, head(nth(1, vals)), head(nth(2, vals)), idx, val, st)
    ty = xa_air_rt_s_width_ty(w)
    v = (
        cons(val, st1)
        if al_num_eq(w, 8)
        else (
            lambda tr:
                cons(head(head(tr)), tail(tr))
        )(xa_air_rt_emit1("cv_", ty, "l.trunc", [[sym("imm-type"), ty], val], st1))
    )
    return xa_air_rt_emit0("l.store.vol", [[sym("imm-type"), ty], ptr, idx, head(v)], tail(v))

# Checks 8-byte alignment (unless already proven) and bounds for a 64-bit atomic slice operation.
def xa_air_rt_s_atomic_checked(extra, len_2, base, idx, st):
    al_p = head(extra)
    mode = xa_air_rt_kw_str(tail(extra))
    _chk = (
        raise_err("Alien-S: atomic slice ops are not supported on wasm32")
        if al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))
        else True
    )
    bchecks = xa_air_rt_s_idx_specs(mode, len_2, idx, 8)
    if al_truthy(al_p):
        if (bchecks is None):
            return st
        else:
            return xa_air_rt_s_guarded(bchecks, st)
    else:
        idx_al = (
            al_eq(xa_air_v_op_tag(idx), sym("imm-i")) and
            al_bool(al_num_eq((xa_air_v_op_arg1(idx) % 8), 0))
        )
        low = (
            xa_air_rt_emit1("aa_", "i64", "l.and", [base, [sym("imm-i"), 7]], st)
            if al_truthy(idx_al)
            else (
                lambda bits:
                    xa_air_rt_emit1("aa_", "i64", "l.and", [head(head(bits)), [sym("imm-i"), 7]], tail(bits))
            )(xa_air_rt_emit1("ao_", "i64", "l.or", [base, idx], st))
        )
        return xa_air_rt_s_guarded(cons(["l.ne", head(head(low)), [sym("imm-i"), 0]], bchecks), tail(low))

# `((base . off) . st)` for a checked atomic: a literal 8-aligned index stays a `[ptr + imm]` operand, any other
# index becomes `ptr + idx` with offset 0, so the AIR verifier's atomic alignment rule never sees a misaligned
# immediate (a literal one the guard always traps, or a local the AIR-L optimizer later folds to a constant).
def xa_air_rt_s_atomic_addr(ptr, idx, st):
    if (al_eq(xa_air_v_op_tag(idx), sym("imm-i")) and al_num_eq((xa_air_v_op_arg1(idx) % 8), 0)):
        return cons(cons(ptr, idx), st)
    else:
        r = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", [ptr, idx], st)
        return cons(cons(head(head(r)), [sym("imm-i"), 0]), tail(r))

# Issues a checked 64-bit acquire atomic load from a byte slice.
def xa_air_rt_s_atomic_load(extra, vals, st):
    idx = head(nth(3, vals))
    st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st)
    ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1)
    return xa_air_rt_emit1_attrs("la_", "i64", "l.load.acq", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad))], [["ord", "acq"]], tail(ad))

# Issues a checked 64-bit release atomic store to a mutable byte slice.
def xa_air_rt_s_atomic_store(extra, vals, st):
    idx = head(nth(3, vals))
    val = head(nth(4, vals))
    st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st)
    ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1)
    return xa_air_rt_emit0_attrs("l.store.rel", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), val], [["ord", "rel"]], tail(ad))

# Issues a checked 64-bit seq-cst compare-and-swap returning the previous 64-bit word.
def xa_air_rt_s_atomic_cas(extra, vals, st):
    idx = head(nth(3, vals))
    exp = head(nth(4, vals))
    des = head(nth(5, vals))
    st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st)
    ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1)
    return xa_air_rt_emit1_attrs("ac_", "i64", "l.cas", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), exp, des], [["ord", "sc"]], tail(ad))

# Issues a checked 64-bit seq-cst atomic fetch-add returning the previous 64-bit word.
def xa_air_rt_s_atomic_xadd(extra, vals, st):
    idx = head(nth(3, vals))
    delta = head(nth(4, vals))
    st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st)
    ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1)
    return xa_air_rt_emit1_attrs("ax_", "i64", "l.xadd", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), delta], [["ord", "sc"]], tail(ad))

# Emits a non-GC leaf call with read/write/trap/div effects, plus sync only for I/O-bearing callees.
def xa_air_rt_s_call_leaf(callee, vals, st):
    ops = xa_air_rt_collect_ops(vals, None)
    return xa_air_rt_emit1_attrs("sl_", "i64", "call.rt", cons([sym("imm-sym"), head(callee)], ops), [["nogc", True], ["eff", (227 if al_truthy(tail(callee)) else 99)]], st)

# Emits a volatile load after rejecting wasm32 targets.
# local
def xa_air_rt_emit_load_vol(mty, vals, st):
    _chk = (
        raise_err("Alien-S: MMIO is not supported on wasm32")
        if al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))
        else True
    )
    return xa_air_rt_emit1("lv_", mty, "l.load.vol", [[sym("imm-type"), mty], head(nth(0, vals)), head(nth(1, vals))], st)

# Emits the AIR instruction for a value-producing Alien-S v2 form once all argument expressions are lowered.
def xa_air_rt_finish_expr_call(kind, extra, vals, st):
    if al_equal(kind, sym("unop")):
        return xa_air_rt_apply_unop(extra, nth(0, vals), st)
    elif al_equal(kind, sym("ty-unop")):
        op = head(nth(0, vals))
        dty = extra
        air_op = head(extra)
        mty = tail(extra)
        return xa_air_rt_emit1("cv_", mty, air_op, [[sym("imm-type"), mty], op], st)
    elif al_equal(kind, sym("binop")):
        a = head(nth(0, vals))
        b = head(nth(1, vals))
        return xa_air_rt_emit1("op_", nth(1, extra), nth(0, extra), [a, b], st)
    elif al_equal(kind, sym("fcmp")):
        return xa_air_rt_emit1("fc_", "b1", "l.fcmp", [[sym("imm-sym"), extra], head(nth(0, vals)), head(nth(1, vals))], st)
    elif al_equal(kind, sym("rotr32")):
        rty = ("i32" if al_equal(tail(nth(0, vals)), "i32") else "i64")
        return xa_air_rt_emit1("rr_", rty, "l.rotr32", [head(nth(0, vals)), head(nth(1, vals))], st)
    elif al_equal(kind, sym("alloca")):
        return xa_air_rt_emit1("al_", "ptr", "l.alloca", [head(nth(0, vals))], st)
    elif al_equal(kind, sym("ptr+")):
        return xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", [head(nth(0, vals)), head(nth(1, vals))], st)
    elif al_equal(kind, sym("select")):
        return xa_air_rt_emit1("sl_", tail(nth(1, vals)), "l.select", [head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    elif al_equal(kind, sym("fma")):
        return xa_air_rt_emit1("fm_", extra, "l.fma", [head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    elif al_equal(kind, sym("fmsub")):
        return xa_air_rt_emit1("fms_", extra, "l.fmsub", [head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    elif al_equal(kind, sym("f16")):
        return xa_air_rt_emit1("hf_", tail(extra), head(extra), [head(nth(0, vals))], st)
    elif al_equal(kind, sym("s-byte-at")):
        return xa_air_rt_s_byte_at(extra, head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), st)
    elif al_equal(kind, sym("s-load-u64")):
        return xa_air_rt_s_load_u64(extra, head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), st)
    elif al_equal(kind, sym("s-load-w")):
        return xa_air_rt_s_load_w(nth(0, extra), nth(1, extra), nth(2, extra), head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), st)
    elif al_equal(kind, sym("s-mmio-load")):
        return xa_air_rt_s_mmio_load(extra, vals, st)
    elif al_equal(kind, sym("s-atomic-load")):
        return xa_air_rt_s_atomic_load(extra, vals, st)
    elif al_equal(kind, sym("s-atomic-cas")):
        return xa_air_rt_s_atomic_cas(extra, vals, st)
    elif al_equal(kind, sym("s-atomic-xadd")):
        return xa_air_rt_s_atomic_xadd(extra, vals, st)
    elif al_equal(kind, sym("s-call-leaf")):
        return xa_air_rt_s_call_leaf(extra, vals, st)
    elif al_equal(kind, sym("load")):
        return xa_air_rt_emit1("ld_", extra, "l.load", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals))], st)
    elif al_equal(kind, sym("load-acq")):
        return xa_air_rt_emit1_attrs("la_", extra, "l.load.acq", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals))], [["ord", "acq"]], st)
    elif al_equal(kind, sym("load-vol")):
        return xa_air_rt_emit_load_vol(extra, vals, st)
    elif al_equal(kind, sym("isa-expr")):
        return xa_air_rt_emit1_attrs("is_", "i64", "l.isa", xa_air_rt_collect_ops(vals, None), extra, st)
    elif al_equal(kind, sym("xadd")):
        return xa_air_rt_emit1_attrs("xa_", extra, "l.xadd", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], [["ord", "sc"]], st)
    elif al_equal(kind, sym("xchg")):
        return xa_air_rt_emit1_attrs("xx_", extra, "l.xchg", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], [["ord", "sc"]], st)
    elif al_equal(kind, sym("loadx")):
        mty = nth(0, extra)
        sc = nth(1, extra)
        disp = nth(2, extra)
        return xa_air_rt_emit1("lx_", mty, "l.loadx", [
            [sym("imm-type"), mty],
            head(nth(0, vals)),
            head(nth(1, vals)),
            [sym("imm-i"), sc],
            [sym("imm-i"), disp]
        ], st)
    elif al_equal(kind, sym("call-expr")):
        fnm = extra
        h = xa_sb_get(fnm, xa_air_rt_st_sigs(st))
        rets = (None if (h is None) else tail(h))
        rty = (head(rets) if pairp(rets) else raise_err(("xa-air-rt: void/unknown call in expr: " + fnm)))
        ops = xa_air_rt_collect_ops(vals, None)
        if al_truthy(xa_air_rt_nogc_ext_p(fnm)):
            return xa_air_rt_emit1_attrs("cr_", rty, "call.rt", cons([sym("imm-sym"), fnm], ops), [["nogc", True], ["eff", 3]], st)
        else:
            return xa_air_rt_emit1("cr_", rty, "call", cons([sym("imm-sym"), fnm], ops), st)
    elif al_equal(kind, sym("call-clo-expr")):
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit1("cc_", "val", "call.clo", ops, st)
    elif al_equal(kind, sym("call-rt-expr")):
        fnm = extra
        h = xa_sb_get(fnm, xa_air_rt_st_sigs(st))
        rets = (["val"] if (h is None) else tail(h))
        rty = (head(rets) if pairp(rets) else "val")
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit1("rt_", rty, "call.rt", cons([sym("imm-sym"), fnm], ops), st)
    elif al_equal(kind, sym("call-ext-expr")):
        csym = nth(0, extra)
        nfixed = nth(1, extra)
        rty = nth(2, extra)
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit1("cx_", rty, "call.ext", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st)
    elif al_equal(kind, sym("call-ext-raw-expr")):
        csym = nth(0, extra)
        nfixed = nth(1, extra)
        rty = nth(2, extra)
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit1("cr_", rty, "call.ext.raw", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st)
    elif al_equal(kind, sym("sys-expr")):
        ops = xa_air_rt_collect_ops(vals, None)
        if al_truthy(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(st))):
            return xa_air_rt_emit1("sy_", "i64", "call", cons([sym("imm-sym"), xa_air_rt_sys_pal_name(extra)], ops), st)
        else:
            return xa_air_rt_emit1("sy_", "i64", "l.sys", cons([sym("imm-sym"), extra], ops), st)
    elif al_equal(kind, sym("vload")):
        return xa_air_rt_emit1("vl_", extra, "v.load", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals))], st)
    elif al_equal(kind, sym("vbin")):
        return xa_air_rt_emit1("vb_", tail(nth(0, vals)), extra, [head(nth(0, vals)), head(nth(1, vals))], st)
    elif al_equal(kind, sym("vfma")):
        return xa_air_rt_emit1("vf_", tail(nth(2, vals)), "v.fma", [head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    elif al_equal(kind, sym("vbcast")):
        return xa_air_rt_emit1("vc_", extra, "v.broadcast", [[sym("imm-type"), extra], head(nth(0, vals))], st)
    elif al_equal(kind, sym("vmask")):
        return xa_air_rt_emit1("vm_", "i64", "v.movemask", [[sym("imm-type"), tail(nth(0, vals))], head(nth(0, vals))], st)
    elif al_equal(kind, sym("vred")):
        vty = tail(nth(0, vals))
        if (not al_truthy(xa_air_v_vec_type_p(vty))):
            raise RuntimeError("xa-air-rt: vred expects a (vec ELEM LANES) operand")
        elif (al_truthy(xa_air_v_float_type_p(nth(1, vty))) and
            (al_equal(extra, "and") or al_equal(extra, "or") or al_equal(extra, "xor"))):
            raise RuntimeError("xa-air-rt: vred and/or/xor needs integer lanes")
        else:
            return xa_air_rt_emit1("vr_", nth(1, vty), "v.reduce", [[sym("imm-sym"), extra], [sym("imm-type"), vty], head(nth(0, vals))], st)
    elif al_equal(kind, sym("vwiden")):
        return xa_air_rt_emit1("vw_", extra, "v.widen", [[sym("imm-type"), extra], head(nth(0, vals))], st)
    elif al_equal(kind, sym("vget")):
        return xa_air_rt_emit1("vg_", head(extra), "v.extract", [[sym("imm-type"), head(extra)], head(nth(0, vals)), [sym("imm-i"), tail(extra)]], st)
    else:
        raise RuntimeError("xa-air-rt: unknown expr call kind")

# Strips type tags from evaluated (operand . type) pairs to produce a flat AIR argument operand list.
def xa_air_rt_collect_ops(vals, acc):
    if (vals is None):
        return reverse(acc)
    else:
        return xa_air_rt_collect_ops(tail(vals), cons(head(head(vals)), acc))

# Emits the AIR instruction or block terminator for a statement form once all argument expressions are lowered.
def xa_air_rt_finish_stmt_call(kind, extra, vals, st):
    if al_equal(kind, sym("s-byte-put")):
        return xa_air_rt_s_byte_put(extra, head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), head(nth(3, vals)), st)
    elif al_equal(kind, sym("s-put-w")):
        return xa_air_rt_s_put_w(nth(0, extra), nth(1, extra), nth(2, extra), head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), head(nth(3, vals)), st)
    elif al_equal(kind, sym("s-mmio-put")):
        return xa_air_rt_s_mmio_put(extra, vals, st)
    elif al_equal(kind, sym("s-atomic-store")):
        return xa_air_rt_s_atomic_store(extra, vals, st)
    elif al_equal(kind, sym("s-atomic-cas-void")):
        return tail(xa_air_rt_s_atomic_cas(extra, vals, st))
    elif al_equal(kind, sym("s-atomic-xadd-void")):
        return tail(xa_air_rt_s_atomic_xadd(extra, vals, st))
    elif al_equal(kind, sym("store")):
        return xa_air_rt_emit0("l.store", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    elif al_equal(kind, sym("store-rel")):
        return xa_air_rt_emit0_attrs("l.store.rel", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], [["ord", "rel"]], st)
    elif al_equal(kind, sym("xadd-void")):
        return tail(xa_air_rt_emit1_attrs("xa_", extra, "l.xadd", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], [["ord", "sc"]], st))
    elif al_equal(kind, sym("xchg-void")):
        return tail(xa_air_rt_emit1_attrs("xx_", extra, "l.xchg", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], [["ord", "sc"]], st))
    elif al_equal(kind, sym("storex")):
        mty = nth(0, extra)
        sc = nth(1, extra)
        disp = nth(2, extra)
        return xa_air_rt_emit0("l.storex", [
            [sym("imm-type"), mty],
            head(nth(0, vals)),
            head(nth(1, vals)),
            [sym("imm-i"), sc],
            [sym("imm-i"), disp],
            head(nth(2, vals))
        ], st)
    elif al_equal(kind, sym("tc-store")):
        sname = extra
        sty = xa_air_rt_tc_slot_ty(sname)
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit0("l.tc.store", cons([sym("imm-type"), sty], cons([sym("imm-sym"), sname], ops)), st)
    elif al_equal(kind, sym("hp-set")):
        return xa_air_rt_emit0("l.hp.set", [head(nth(0, vals))], st)
    elif al_equal(kind, sym("hl-set")):
        return xa_air_rt_emit0("l.hl.set", [head(nth(0, vals))], st)
    elif al_equal(kind, sym("memcpy")):
        return xa_air_rt_emit0("l.memcpy", xa_air_rt_collect_ops(vals, None), st)
    elif al_equal(kind, sym("memset")):
        return xa_air_rt_emit0("l.memset", xa_air_rt_collect_ops(vals, None), st)
    elif al_equal(kind, sym("icache-flush")):
        return xa_air_rt_emit0("l.icache.flush", xa_air_rt_collect_ops(vals, None), st)
    elif al_equal(kind, sym("isa-void")):
        return xa_air_rt_emit0_attrs("l.isa", xa_air_rt_collect_ops(vals, None), extra, st)
    elif al_equal(kind, sym("let-mv")):
        bs = nth(0, extra)
        aop = nth(1, extra)
        mty = nth(2, extra)
        attrs = nth(3, extra)
        ops0 = xa_air_rt_collect_ops(vals, None)
        ops = (ops0 if (mty is None) else cons([sym("imm-type"), mty], ops0))
        mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, None, None)
        dsts = nth(0, mr)
        vars = nth(1, mr)
        st1 = xa_air_rt_push_inst(xa_air_mk_inst(dsts, aop, ops, None, None, attrs), nth(2, mr))
        return xa_air_rt_bind_list_slots(vars, st1)
    elif al_equal(kind, sym("let-mv-call")):
        bs = nth(0, extra)
        fnm = nth(1, extra)
        ops = cons([sym("imm-sym"), fnm], xa_air_rt_collect_ops(vals, None))
        mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, None, None)
        dsts = nth(0, mr)
        vars = nth(1, mr)
        st1 = xa_air_rt_push_inst(xa_air_mk_inst(dsts, "call", ops, None, None, None), nth(2, mr))
        return xa_air_rt_bind_list_slots(vars, st1)
    elif al_equal(kind, sym("let-mv-clo")):
        bs = nth(0, extra)
        ops = xa_air_rt_collect_ops(vals, None)
        mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, None, None)
        dsts = nth(0, mr)
        vars = nth(1, mr)
        st1 = xa_air_rt_push_inst(xa_air_mk_inst(dsts, "call.clo", ops, None, None, None), nth(2, mr))
        return xa_air_rt_bind_list_slots(vars, st1)
    elif al_equal(kind, sym("sys-void")):
        ops = xa_air_rt_collect_ops(vals, None)
        if al_truthy(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(st))):
            pnm = xa_air_rt_sys_pal_name(extra)
            h = xa_sb_get(pnm, xa_air_rt_st_sigs(st))
            rets = (None if (h is None) else tail(h))
            if pairp(rets):
                return tail(xa_air_rt_emit1("sv_", head(rets), "call", cons([sym("imm-sym"), pnm], ops), st))
            else:
                return xa_air_rt_emit0("call", cons([sym("imm-sym"), pnm], ops), st)
        else:
            return tail(xa_air_rt_emit1("sv_", "i64", "l.sys", cons([sym("imm-sym"), extra], ops), st))
    elif al_equal(kind, sym("call-ext-void")):
        csym = nth(0, extra)
        nfixed = nth(1, extra)
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit0("call.ext", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st)
    elif al_equal(kind, sym("call-ext-raw-void")):
        csym = nth(0, extra)
        nfixed = nth(1, extra)
        ops = xa_air_rt_collect_ops(vals, None)
        return xa_air_rt_emit0("call.ext.raw", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st)
    elif al_equal(kind, sym("call-void")):
        fnm = extra
        h = xa_sb_get(fnm, xa_air_rt_st_sigs(st))
        rets = (None if (h is None) else tail(h))
        ops = xa_air_rt_collect_ops(vals, None)
        if al_truthy(xa_air_rt_nogc_ext_p(fnm)):
            return xa_air_rt_emit0_attrs("call.rt", cons([sym("imm-sym"), fnm], ops), [["nogc", True], ["eff", 3]], st)
        elif pairp(rets):
            return tail(xa_air_rt_emit1("cv_", head(rets), "call", cons([sym("imm-sym"), fnm], ops), st))
        else:
            return xa_air_rt_emit0("call", cons([sym("imm-sym"), fnm], ops), st)
    elif al_equal(kind, sym("call-clo-void")):
        ops = xa_air_rt_collect_ops(vals, None)
        return tail(xa_air_rt_emit1("cv_", "val", "call.clo", ops, st))
    elif al_equal(kind, sym("ret")):
        return xa_air_rt_close_blk(xa_air_mk_term("ret", xa_air_rt_collect_ops(vals, None), None, None), st)
    elif al_equal(kind, sym("tailcall")):
        ops = xa_air_rt_collect_ops(vals, None)
        if al_truthy(xa_air_rt_nogc_ext_p(extra)):
            return xa_air_rt_close_blk(xa_air_mk_term(
                "tailcall.rt",
                cons([sym("imm-sym"), extra], ops),
                None,
                [["nogc", True], ["eff", 3]]
            ), st)
        else:
            return xa_air_rt_close_blk(xa_air_mk_term("tailcall", cons([sym("imm-sym"), extra], ops), None, None), st)
    elif al_equal(kind, sym("tailcall-clo")):
        return xa_air_rt_close_blk(xa_air_mk_term("tailcall.clo", xa_air_rt_collect_ops(vals, None), None, None), st)
    elif al_equal(kind, sym("vstore")):
        return xa_air_rt_emit0("v.store", [[sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    else:
        raise RuntimeError("xa-air-rt: unknown stmt call kind")

# Tail-recursive CPS trampoline dispatching statement, expression, value-continuation, and unit-continuation steps.
def xa_air_rt_step(task, kstk, st):
    tag = head(task)
    if al_eq(tag, sym("unit")):
        return xa_air_rt_apply_k_unit(kstk, st)
    elif al_eq(tag, sym("val")):
        return xa_air_rt_apply_k_val(nth(1, task), kstk, st)
    elif al_eq(tag, sym("expr")):
        return xa_air_rt_step_expr(nth(1, task), kstk, st)
    elif al_eq(tag, sym("stmt")):
        if (not al_truthy(xa_air_rt_st_open_p(st))):
            return xa_air_rt_apply_k_unit(kstk, st)
        else:
            return xa_air_rt_step_stmt(nth(1, task), kstk, st)
    else:
        raise RuntimeError("xa-air-rt: invalid CPS task")

# Resumes unit-returning continuations for sequencing, lexical scope exit, statement if-joins, and while exits.
def xa_air_rt_apply_k_unit(kstk, st):
    if (kstk is None):
        return st
    else:
        k = head(kstk)
        krem = tail(kstk)
        kt = head(k)
        if al_eq(kt, sym("k-seq")):
            stmts = nth(1, k)
            if ((stmts is None) or (not al_truthy(xa_air_rt_st_open_p(st)))):
                return xa_air_rt_apply_k_unit(krem, st)
            else:
                return xa_air_rt_step([sym("stmt"), head(stmts)], cons([sym("k-seq"), tail(stmts)], krem), st)
        elif al_eq(kt, sym("k-let-end")):
            saved_env = nth(1, k)
            saved_asids = nth(2, k)
            return xa_air_rt_apply_k_unit(krem, xa_air_rt_st_set_vars(st, xa_air_rt_st_sid(st), saved_env, xa_air_rt_st_stys(st), xa_air_rt_st_svals(st), saved_asids))
        elif al_eq(kt, sym("k-if-then")):
            else_s = nth(1, k)
            has_else = nth(2, k)
            pre_sids = nth(3, k)
            pre_vals = nth(4, k)
            else_b = nth(6, k)
            then_open = xa_air_rt_st_open_p(st)
            then_end_b = xa_air_rt_st_bname(st)
            then_end_vals = xa_air_rt_st_svals(st)
            if (not al_truthy(has_else)):
                if (not al_truthy(then_open)):
                    st1 = xa_air_rt_st_set_svals(st, pre_vals)
                    return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(else_b, None, None, st1))
                else:
                    jr = xa_air_rt_fresh_blk("ifj_", st)
                    join_b = head(jr)
                    st1 = tail(jr)
                    diff_sids = xa_air_rt_diff_sids_loop(pre_sids, pre_vals, then_end_vals, None)
                    then_args = xa_air_rt_sids_ops(diff_sids, then_end_vals, None)
                    false_args = xa_air_rt_sids_ops(diff_sids, pre_vals, None)
                    st2 = xa_air_rt_close_with_jump(join_b, then_args, st1)
                    st3 = xa_air_rt_open_blk(else_b, None, None, st2)
                    st4 = xa_air_rt_close_with_jump(join_b, false_args, st3)
                    jpr = xa_air_rt_mk_blk_params(diff_sids, "jp_", xa_air_rt_st_stys(st4), st4, None, pre_vals)
                    return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, nth(0, jpr), None, xa_air_rt_st_set_svals(nth(2, jpr), nth(1, jpr))))
            else:
                st0 = (xa_air_rt_close_with_jump("__pending__", None, st) if al_truthy(then_open) else st)
                st1 = xa_air_rt_open_blk(else_b, None, None, xa_air_rt_st_set_svals(st0, pre_vals))
                return xa_air_rt_step([sym("stmt"), else_s], cons([sym("k-if-else"), pre_sids, pre_vals, then_open, then_end_b, then_end_vals], krem), st1)
        else:
            return xa_air_rt_apply_k_unit_join(kt, k, krem, st)

# Resumes the if-join unit continuations of xa-air-rt-apply-k-unit: else-branch joins, cond-chain steps and if entries.
# local
def xa_air_rt_apply_k_unit_join(kt, k, krem, st):
    if al_eq(kt, sym("k-if-else")):
        pre_sids = nth(1, k)
        pre_vals = nth(2, k)
        then_open = nth(3, k)
        then_end_b = nth(4, k)
        then_end_vals = nth(5, k)
        else_open = xa_air_rt_st_open_p(st)
        else_end_b = xa_air_rt_st_bname(st)
        else_end_vals = xa_air_rt_st_svals(st)
        if ((not al_truthy(then_open)) and (not al_truthy(else_open))):
            return xa_air_rt_apply_k_unit(krem, st)
        elif (al_truthy(then_open) and (not al_truthy(else_open))):
            jr = xa_air_rt_fresh_blk("ifj_", st)
            join_b = head(jr)
            st1 = tail(jr)
            nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st1), then_end_b, join_b, None)
            st2 = xa_air_rt_st_set_blk(st1, None, None, None, None, None, nfblks)
            st3 = xa_air_rt_st_set_svals(st2, then_end_vals)
            return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, None, None, st3))
        elif ((not al_truthy(then_open)) and al_truthy(else_open)):
            jr = xa_air_rt_fresh_blk("ifj_", st)
            join_b = head(jr)
            st1 = tail(jr)
            st2 = xa_air_rt_close_with_jump(join_b, None, st1)
            st3 = xa_air_rt_st_set_svals(st2, else_end_vals)
            return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, None, None, st3))
        else:
            jr = xa_air_rt_fresh_blk("ifj_", st)
            join_b = head(jr)
            st1 = tail(jr)
            diff_sids = xa_air_rt_diff_sids_loop(pre_sids, then_end_vals, else_end_vals, None)
            then_args = xa_air_rt_sids_ops(diff_sids, then_end_vals, None)
            else_args = xa_air_rt_sids_ops(diff_sids, else_end_vals, None)
            st2 = xa_air_rt_close_with_jump(join_b, else_args, st1)
            nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st2), then_end_b, join_b, then_args)
            st3 = xa_air_rt_st_set_blk(st2, None, None, None, None, None, nfblks)
            jpr = xa_air_rt_mk_blk_params(diff_sids, "jp_", xa_air_rt_st_stys(st3), st3, None, then_end_vals)
            return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, nth(0, jpr), None, xa_air_rt_st_set_svals(nth(2, jpr), nth(1, jpr))))
    elif al_eq(kt, sym("k-cond-next")):
        mid_b = nth(1, k)
        rest_e = nth(2, k)
        tb = nth(3, k)
        targs = nth(4, k)
        fb = nth(5, k)
        fargs = nth(6, k)
        return xa_air_rt_step_cond(rest_e, tb, targs, fb, fargs, krem, xa_air_rt_open_blk(mid_b, None, None, st))
    elif al_eq(kt, sym("k-if-enter")):
        then_s = nth(1, k)
        else_s = nth(2, k)
        has_else = nth(3, k)
        pre_sids = nth(4, k)
        pre_vals = nth(5, k)
        then_b = nth(6, k)
        else_b = nth(7, k)
        return xa_air_rt_step([sym("stmt"), then_s], cons([sym("k-if-then"), else_s, has_else, pre_sids, pre_vals, then_b, else_b], krem), xa_air_rt_open_blk(then_b, None, None, st))
    elif al_eq(kt, sym("k-if-expr-enter")):
        then_e = nth(1, k)
        else_e = nth(2, k)
        pre_sids = nth(3, k)
        pre_vals = nth(4, k)
        then_b = nth(5, k)
        else_b = nth(6, k)
        return xa_air_rt_step([sym("expr"), then_e], cons([sym("k-if-expr-then"), else_e, else_b, pre_sids, pre_vals], krem), xa_air_rt_open_blk(then_b, None, None, st))
    else:
        return xa_air_rt_apply_k_unit_loop(kt, k, krem, st)

# Resumes the while-loop unit continuations of xa-air-rt-apply-k-unit (body entry and back-edge/exit); errors on any other kont.
# local
def xa_air_rt_apply_k_unit_loop(kt, k, krem, st):
    if al_eq(kt, sym("k-while-enter")):
        hdr_b = nth(1, k)
        body_b = nth(2, k)
        after_b = nth(3, k)
        mut_sids = nth(4, k)
        after_params = nth(5, k)
        after_svals = nth(6, k)
        saved_loops = nth(7, k)
        body = nth(8, k)
        has_brk = nth(9, k)
        loop_rec = [hdr_b, after_b, mut_sids]
        st2 = xa_air_rt_open_blk(body_b, None, None, xa_air_rt_st_set_loops(st, cons(loop_rec, saved_loops)))
        return xa_air_rt_step([sym("stmt"), cons(sym("progn"), body)], cons(
            [sym("k-while-body-end"), hdr_b, after_b, mut_sids, after_params, after_svals, saved_loops, has_brk],
            krem
        ), st2)
    elif al_eq(kt, sym("k-while-body-end")):
        hdr_b = nth(1, k)
        after_b = nth(2, k)
        mut_sids = nth(3, k)
        after_params = nth(4, k)
        after_svals = nth(5, k)
        saved_loops = nth(6, k)
        has_brk = nth(7, k)
        st0 = xa_air_rt_st_set_loops(st, saved_loops)
        st1 = (
            xa_air_rt_close_with_jump(hdr_b, xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st0), None), st0)
            if al_truthy(xa_air_rt_st_open_p(st0))
            else st0
        )
        if al_truthy(has_brk):
            return xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(after_b, after_params, None, xa_air_rt_st_set_svals(st1, after_svals)))
        else:
            return xa_air_rt_apply_k_unit(krem, st1)
    else:
        raise RuntimeError("xa-air-rt: unexpected unit kont")

# Resumes value-receiving continuations for argument evaluation, n-ary folds, short-circuit logic, set!, let, if, and while.
def xa_air_rt_apply_k_val(val_pair, kstk, st):
    k = head(kstk)
    krem = tail(kstk)
    kt = head(k)
    op = head(val_pair)
    ty = tail(val_pair)
    if al_eq(kt, sym("k-args")):
        fn_kind = nth(1, k)
        extra = nth(2, k)
        rem_exprs = nth(3, k)
        acc_pairs = cons(val_pair, nth(4, k))
        is_stmt = nth(5, k)
        if pairp(rem_exprs):
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-args"), fn_kind, extra, tail(rem_exprs), acc_pairs, is_stmt], krem), st)
        else:
            vals = reverse(acc_pairs)
            if al_truthy(is_stmt):
                return xa_air_rt_apply_k_unit(krem, xa_air_rt_finish_stmt_call(fn_kind, extra, vals, st))
            else:
                res = xa_air_rt_finish_expr_call(fn_kind, extra, vals, st)
                return xa_air_rt_apply_k_val(head(res), krem, tail(res))
    elif al_eq(kt, sym("k-fold")):
        air_op = nth(1, k)
        out_ty = nth(2, k)
        rem_exprs = nth(3, k)
        prev_pair = nth(4, k)
        res = (
            cons(val_pair, st)
            if (prev_pair is None)
            else xa_air_rt_emit1("fl_", out_ty, air_op, [head(prev_pair), op], st)
        )
        if pairp(rem_exprs):
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-fold"), air_op, out_ty, tail(rem_exprs), head(res)], krem), tail(res))
        else:
            return xa_air_rt_apply_k_val(head(res), krem, tail(res))
    elif al_eq(kt, sym("k-and-first")):
        rem_exprs = nth(1, k)
        if (rem_exprs is None):
            return xa_air_rt_apply_k_val(val_pair, krem, st)
        elif al_equal(ty, "b1"):
            brt = xa_air_rt_fresh_blk("andt_", st)
            tb = head(brt)
            brj = xa_air_rt_fresh_blk("andj_", tail(brt))
            jb = head(brj)
            __th_1 = brj
            __th_2 = tail(__th_1)
            __th_3 = xa_air_rt_close_blk(xa_air_mk_term("br", [op, [sym("blk-ref"), tb, None], [sym("blk-ref"), jb, [op]]], None, None), __th_2)
            __th_4 = xa_air_rt_open_blk(tb, None, None, __th_3)
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-logic-rest"), sym("and"), tail(rem_exprs), jb], krem), __th_4)
        else:
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-fold"), "l.and", ty, tail(rem_exprs), val_pair], krem), st)
    else:
        return xa_air_rt_apply_k_val_logic(kt, k, krem, op, ty, val_pair, st)

# Resumes the short-circuit or and logic-chain value continuations of xa-air-rt-apply-k-val, plus set! stores.
# local
def xa_air_rt_apply_k_val_logic(kt, k, krem, op, ty, val_pair, st):
    if al_eq(kt, sym("k-or-first")):
        rem_exprs = nth(1, k)
        if (rem_exprs is None):
            return xa_air_rt_apply_k_val(val_pair, krem, st)
        elif al_equal(ty, "b1"):
            brf = xa_air_rt_fresh_blk("orf_", st)
            fb = head(brf)
            brj = xa_air_rt_fresh_blk("orj_", tail(brf))
            jb = head(brj)
            __th_1 = brj
            __th_2 = tail(__th_1)
            __th_3 = xa_air_rt_close_blk(xa_air_mk_term("br", [op, [sym("blk-ref"), jb, [op]], [sym("blk-ref"), fb, None]], None, None), __th_2)
            __th_4 = xa_air_rt_open_blk(fb, None, None, __th_3)
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-logic-rest"), sym("or"), tail(rem_exprs), jb], krem), __th_4)
        else:
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-fold"), "l.or", ty, tail(rem_exprs), val_pair], krem), st)
    elif al_eq(kt, sym("k-logic-rest")):
        lkind = nth(1, k)
        rem_exprs = nth(2, k)
        jb = nth(3, k)
        if (rem_exprs is None):
            vr = xa_air_rt_fresh_val("lg_", st)
            vn = head(vr)
            __th_1 = xa_air_rt_close_with_jump(jb, [op], tail(vr))
            __th_2 = xa_air_rt_open_blk(jb, [[vn, "b1", None]], None, __th_1)
            return xa_air_rt_apply_k_val(cons([sym("var"), vn], "b1"), krem, __th_2)
        else:
            brn = xa_air_rt_fresh_blk("lgn_", st)
            nb = head(brn)
            st1 = tail(brn)
            tref = ([sym("blk-ref"), nb, None] if al_eq(lkind, sym("and")) else [sym("blk-ref"), jb, [op]])
            fref = ([sym("blk-ref"), jb, [op]] if al_eq(lkind, sym("and")) else [sym("blk-ref"), nb, None])
            __th_1 = st1
            __th_2 = xa_air_rt_close_blk(xa_air_mk_term("br", [op, tref, fref], None, None), __th_1)
            __th_3 = xa_air_rt_open_blk(nb, None, None, __th_2)
            return xa_air_rt_step([sym("expr"), head(rem_exprs)], cons([sym("k-logic-rest"), lkind, tail(rem_exprs), jb], krem), __th_3)
    elif al_eq(kt, sym("k-set")):
        nm = nth(1, k)
        h = xa_sb_get(nm, xa_air_rt_st_env(st))
        sid = (raise_err(("xa-air-rt: set! unbound " + nm)) if (h is None) else tail(h))
        st1 = xa_air_rt_st_set_svals(st, xa_sb_put(sid, op, xa_air_rt_st_svals(st)))
        return xa_air_rt_apply_k_unit(krem, st1)
    else:
        return xa_air_rt_apply_k_val_bind(kt, k, krem, op, ty, val_pair, st)

# Resumes the let-binding, branch-condition and if-expression value continuations of xa-air-rt-apply-k-val;
# errors on any other kont.
# local
def xa_air_rt_apply_k_val_bind(kt, k, krem, op, ty, val_pair, st):
    if al_eq(kt, sym("k-let-step")):
        is_seq = nth(1, k)
        rem_bs = nth(2, k)
        done_bs = cons([nth(7, k), nth(8, k), op], nth(3, k))
        body = nth(4, k)
        saved_env = nth(5, k)
        saved_asids = nth(6, k)
        st1 = (xa_air_rt_bind_slot(nth(7, k), nth(8, k), op, st) if al_truthy(is_seq) else st)
        if pairp(rem_bs):
            nb = head(rem_bs)
            nnm = xa_air_ident_str(nth(0, nb))
            nty = xa_air_rt_parse_ty(nth(1, nb))
            return xa_air_rt_step([sym("expr"), nth(2, nb)], cons(
                [sym("k-let-step"), is_seq, tail(rem_bs), done_bs, body, saved_env, saved_asids, nnm, nty],
                krem
            ), st1)
        else:
            st2 = (st1 if al_truthy(is_seq) else xa_air_rt_bind_list_slots(reverse(done_bs), st1))
            return xa_air_rt_step([sym("stmt"), cons(sym("progn"), body)], cons([sym("k-let-end"), saved_env, saved_asids], krem), st2)
    elif al_eq(kt, sym("k-br-cond")):
        tb = nth(1, k)
        targs = nth(2, k)
        fb = nth(3, k)
        fargs = nth(4, k)
        return xa_air_rt_apply_k_unit(krem, xa_air_rt_close_blk(xa_air_mk_term("br", [op, [sym("blk-ref"), tb, targs], [sym("blk-ref"), fb, fargs]], None, None), st))
    elif al_eq(kt, sym("k-if-expr-then")):
        else_e = nth(1, k)
        else_b = nth(2, k)
        pre_sids = nth(3, k)
        pre_vals = nth(4, k)
        then_end_b = xa_air_rt_st_bname(st)
        then_end_vals = xa_air_rt_st_svals(st)
        st0 = xa_air_rt_close_with_jump("__pending__", None, st)
        st1 = xa_air_rt_open_blk(else_b, None, None, xa_air_rt_st_set_svals(st0, pre_vals))
        return xa_air_rt_step([sym("expr"), else_e], cons([sym("k-if-expr-else"), pre_sids, pre_vals, then_end_b, then_end_vals, val_pair], krem), st1)
    elif al_eq(kt, sym("k-if-expr-else")):
        pre_sids = nth(1, k)
        pre_vals = nth(2, k)
        then_end_b = nth(3, k)
        then_end_vals = nth(4, k)
        then_pair = nth(5, k)
        then_op = head(then_pair)
        rty = tail(then_pair)
        jr = xa_air_rt_fresh_blk("iej_", st)
        join_b = head(jr)
        st1 = tail(jr)
        diff_sids = xa_air_rt_diff_sids_loop(pre_sids, then_end_vals, xa_air_rt_st_svals(st1), None)
        then_args = cons(then_op, xa_air_rt_sids_ops(diff_sids, then_end_vals, None))
        else_args = cons(op, xa_air_rt_sids_ops(diff_sids, xa_air_rt_st_svals(st1), None))
        st2 = xa_air_rt_close_with_jump(join_b, else_args, st1)
        nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st2), then_end_b, join_b, then_args)
        st3 = xa_air_rt_st_set_blk(st2, None, None, None, None, None, nfblks)
        vr = xa_air_rt_fresh_val("ie_", st3)
        rvn = head(vr)
        jpr = xa_air_rt_mk_blk_params(diff_sids, "jep_", xa_air_rt_st_stys(tail(vr)), tail(vr), None, then_end_vals)
        jparams = cons([rvn, rty, None], nth(0, jpr))
        st4 = xa_air_rt_open_blk(join_b, jparams, None, xa_air_rt_st_set_svals(nth(2, jpr), nth(1, jpr)))
        return xa_air_rt_apply_k_val(cons([sym("var"), rvn], rty), krem, st4)
    else:
        raise RuntimeError("xa-air-rt: unexpected val kont")

# Commits a batch of evaluated (name ty operand) bindings into the lexical environment (parallel let / let-mv).
def xa_air_rt_bind_list_slots(items, st):
    if (items is None):
        return st
    else:
        it = head(items)
        return xa_air_rt_bind_list_slots(tail(items), xa_air_rt_bind_slot(nth(0, it), nth(1, it), nth(2, it), st))

# Evaluates an argument expression list left-to-right in CPS before finalizing a statement or expression call.
def xa_air_rt_eval_args(kind, extra, exprs, is_stmt, kstk, st):
    if (exprs is None):
        if al_truthy(is_stmt):
            return xa_air_rt_apply_k_unit(kstk, xa_air_rt_finish_stmt_call(kind, extra, None, st))
        else:
            res = xa_air_rt_finish_expr_call(kind, extra, None, st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
    else:
        return xa_air_rt_step([sym("expr"), head(exprs)], cons([sym("k-args"), kind, extra, tail(exprs), None, is_stmt], kstk), st)

# Lowers one value-producing Alien-S v2 expression (literals, vars, TC/heap regs, ALU, loads, calls, if-expr) via CPS.
def xa_air_rt_step_expr(form, kstk, st):
    if f64p(form):
        return xa_air_rt_apply_k_val(cons([sym("imm-f"), f64_to_str(form)], "f64"), kstk, st)
    elif numberp(form):
        return xa_air_rt_apply_k_val(cons([sym("imm-i"), form], "i64"), kstk, st)
    elif symbolp(form):
        nm = symbol_to_string(form)
        res = xa_air_rt_eval_var(nm, st)
        return xa_air_rt_apply_k_val(res, kstk, st)
    elif stringp(form):
        res = xa_air_rt_emit1("cs_", "val", "h.const", [[sym("imm-str"), form]], st)
        return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
    elif (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)))):
        raise RuntimeError("xa-air-rt: invalid expr")
    else:
        hd = xa_air_rt_kw_str(head(form))
        if al_equal(hd, "nil"):
            res = xa_air_rt_emit1("cn_", "val", "h.const", [[sym("imm-nil")]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "true"):
            res = xa_air_rt_emit1("ct_", "val", "h.const", [[sym("imm-t")]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "f"):
            fr = xa_air_parse_operand_f(nth(1, form))
            if al_truthy(xa_air_err_p(fr)):
                raise RuntimeError(tail(fr))
            else:
                return xa_air_rt_apply_k_val(cons(tail(fr), "f64"), kstk, st)
        elif al_equal(hd, "arch-id"):
            aid = (
                1
                if al_truthy(xa_air_rt_in_list_p("aarch64", xa_air_rt_target_chain(xa_air_rt_st_target(st))))
                else 0
            )
            return xa_air_rt_apply_k_val(cons([sym("imm-i"), aid], "i64"), kstk, st)
        elif al_equal(hd, "alloca"):
            sz = nth(1, form)
            if (numberp(sz) and (not f64p(sz))):
                return xa_air_rt_eval_args(sym("alloca"), None, [sz], None, kstk, st)
            else:
                raise RuntimeError("xa-air-rt: alloca size must be integer constant")
        elif al_equal(hd, "sym"):
            sn = xa_air_rt_lbl_str(nth(1, form))
            res = xa_air_rt_emit1("cs_", "val", "h.const", [[sym("imm-sym"), sn]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "data"):
            dn = xa_air_rt_lbl_str(nth(1, form))
            res = xa_air_rt_emit1("cd_", "val", "h.const", [[sym("imm-data"), dn]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "hp-get"):
            res = xa_air_rt_emit1("hp_", "i64", "l.hp.get", None, st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "hl-get"):
            res = xa_air_rt_emit1("hl_", "i64", "l.hl.get", None, st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "fp-get"):
            res = xa_air_rt_emit1("fp_", "i64", "l.fp.get", None, st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "cycles"):
            res = xa_air_rt_emit1("cy_", "i64", "l.cycles", None, st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "clo-self"):
            res = xa_air_rt_emit1("cs_", "val", "l.clo.self", None, st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "sym-addr"):
            lbl = xa_air_rt_lbl_str(nth(1, form))
            res = xa_air_rt_emit1("sa_", "i64", "l.sym.addr", [[sym("imm-sym"), lbl]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        elif al_equal(hd, "tc-load"):
            sname = xa_air_rt_kw_str(nth(1, form))
            sty = xa_air_rt_tc_slot_ty(sname)
            res = xa_air_rt_emit1("tc_", sty, "l.tc.load", [[sym("imm-type"), sty], [sym("imm-sym"), sname]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        else:
            return xa_air_rt_step_expr_alu(hd, form, kstk, st)

# Lowers the conversion, unary, ALU, comparison, select and fma expression ops of xa-air-rt-step-expr.
# local
def xa_air_rt_step_expr_alu(hd, form, kstk, st):
    if (al_equal(hd, "val->i64") or
        al_equal(hd, "i64->val") or
        al_equal(hd, "ptr->i64") or
        al_equal(hd, "i64->ptr") or
        al_equal(hd, "fix-word") or
        al_equal(hd, "neg") or
        al_equal(hd, "not") or
        al_equal(hd, "fsqrt") or
        al_equal(hd, "ffloor") or
        al_equal(hd, "fceil") or
        al_equal(hd, "ftrunc") or
        al_equal(hd, "i64->f64") or
        al_equal(hd, "f64->i64") or
        al_equal(hd, "f32->f64") or
        al_equal(hd, "f64->f32") or
        al_equal(hd, "popcnt") or
        al_equal(hd, "popcnt-swar") or
        al_equal(hd, "clz") or
        al_equal(hd, "ctz") or
        al_equal(hd, "bswap32") or
        al_equal(hd, "bswap64")):
        return xa_air_rt_eval_args(sym("unop"), hd, [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "f64->bits"):
        return xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "i64"), [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "bits->f64"):
        return xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "f64"), [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "f32->bits"):
        return xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "i32"), [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "bits->f32"):
        return xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "f32"), [nth(1, form)], None, kstk, st)
    elif (al_equal(hd, "zext") or al_equal(hd, "sext") or al_equal(hd, "trunc")):
        mty = xa_air_rt_parse_ty(nth(1, form))
        aop = ("l." + hd)
        return xa_air_rt_eval_args(sym("ty-unop"), cons(aop, mty), [nth(2, form)], None, kstk, st)
    elif (al_equal(hd, "-") and al_equal(xa_list_len(form), 2)):
        return xa_air_rt_eval_args(sym("unop"), "neg", [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "and"):
        if (tail(form) is None):
            res = xa_air_rt_emit1("tr_", "b1", "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 0]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        else:
            return xa_air_rt_step([sym("expr"), nth(1, form)], cons([sym("k-and-first"), tail(tail(form))], kstk), st)
    elif al_equal(hd, "or"):
        if (tail(form) is None):
            res = xa_air_rt_emit1("fl_", "b1", "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 1]], st)
            return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        else:
            return xa_air_rt_step([sym("expr"), nth(1, form)], cons([sym("k-or-first"), tail(tail(form))], kstk), st)
    elif (not (xa_air_rt_bin_alu_op(hd) is None)):
        aop = xa_air_rt_bin_alu_op(hd)
        if (xa_list_len(form) > 3):
            return xa_air_rt_step([sym("expr"), nth(1, form)], cons([sym("k-fold"), aop, "i64", tail(tail(form)), None], kstk), st)
        else:
            return xa_air_rt_eval_args(sym("binop"), [aop, "i64"], [nth(1, form), nth(2, form)], None, kstk, st)
    elif (not (xa_air_rt_fbin_op(hd) is None)):
        fpair = xa_air_rt_fbin_op(hd)
        if (xa_list_len(form) > 3):
            return xa_air_rt_step([sym("expr"), nth(1, form)], cons([sym("k-fold"), nth(0, fpair), nth(1, fpair), tail(tail(form)), None], kstk), st)
        else:
            return xa_air_rt_eval_args(sym("binop"), fpair, [nth(1, form), nth(2, form)], None, kstk, st)
    elif (not (xa_air_rt_cmp_op(hd) is None)):
        return xa_air_rt_eval_args(sym("binop"), [xa_air_rt_cmp_op(hd), "b1"], [nth(1, form), nth(2, form)], None, kstk, st)
    elif (not (xa_air_rt_fcmp_op(hd) is None)):
        return xa_air_rt_eval_args(sym("fcmp"), xa_air_rt_fcmp_op(hd), [nth(1, form), nth(2, form)], None, kstk, st)
    elif al_equal(hd, "rotr32"):
        return xa_air_rt_eval_args(sym("rotr32"), None, [nth(1, form), nth(2, form)], None, kstk, st)
    elif al_equal(hd, "mulh"):
        return xa_air_rt_eval_args(sym("binop"), ["l.mulh", "i64"], [nth(1, form), nth(2, form)], None, kstk, st)
    elif al_equal(hd, "umulh"):
        return xa_air_rt_eval_args(sym("binop"), ["l.umulh", "i64"], [nth(1, form), nth(2, form)], None, kstk, st)
    elif al_equal(hd, "ptr+"):
        return xa_air_rt_eval_args(sym("ptr+"), None, [nth(1, form), nth(2, form)], None, kstk, st)
    elif al_equal(hd, "select"):
        if (al_equal(xa_list_len(form), 4) and
            al_truthy(xa_air_rt_b1_expr_p(nth(1, form))) and
            al_truthy(xa_air_rt_int_lit_p(nth(2, form))) and
            al_truthy(xa_air_rt_int_lit_p(nth(3, form))) and
            al_num_eq(nth(2, form), 1) and
            al_num_eq(nth(3, form), 0)):
            return xa_air_rt_eval_args(sym("ty-unop"), cons("l.zext", "i64"), [nth(1, form)], None, kstk, st)
        else:
            return xa_air_rt_eval_args(sym("select"), None, [nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "fma"):
        return xa_air_rt_eval_args(sym("fma"), "f64", [nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "f32-fma"):
        return xa_air_rt_eval_args(sym("fma"), "f32", [nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "fmsub"):
        return xa_air_rt_eval_args(sym("fmsub"), "f64", [nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "f32-fmsub"):
        return xa_air_rt_eval_args(sym("fmsub"), "f32", [nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "f16-widen"):
        return xa_air_rt_eval_args(sym("f16"), cons("l.f16.widen", "f32"), [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "f16-narrow"):
        return xa_air_rt_eval_args(sym("f16"), cons("l.f16.narrow", "i64"), [nth(1, form)], None, kstk, st)
    else:
        return xa_air_rt_step_expr_mem(hd, form, kstk, st)

# Lowers the if-expression, slice, load, atomic, call and syscall expression ops of xa-air-rt-step-expr.
# local
def xa_air_rt_step_expr_mem(hd, form, kstk, st):
    if al_equal(hd, "if"):
        ce = nth(1, form)
        te = nth(2, form)
        ee = nth(3, form)
        if (al_truthy(xa_air_rt_int_lit_p(te)) and
            al_truthy(xa_air_rt_int_lit_p(ee)) and
            al_num_eq(te, 1) and
            al_num_eq(ee, 0) and
            pairp(ce) and
            al_truthy(xa_air_proper_list_p(ce)) and
            ((not (xa_air_rt_cmp_op(xa_air_rt_kw_str(head(ce))) is None)) or
                (not (xa_air_rt_fcmp_op(xa_air_rt_kw_str(head(ce))) is None)))):
            return xa_air_rt_eval_args(sym("ty-unop"), cons("l.zext", "i64"), [ce], None, kstk, st)
        else:
            pre_sids = xa_air_rt_st_asids(st)
            pre_vals = xa_air_rt_st_svals(st)
            brt = xa_air_rt_fresh_blk("iet_", st)
            then_b = head(brt)
            bre = xa_air_rt_fresh_blk("iee_", tail(brt))
            else_b = head(bre)
            return xa_air_rt_step_cond(ce, then_b, None, else_b, None, cons([sym("k-if-expr-enter"), te, ee, pre_sids, pre_vals, then_b, else_b], kstk), tail(bre))
    elif al_equal(hd, "xa-s-byte-at"):
        return xa_air_rt_eval_args(sym("s-byte-at"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "xa-s-load-u64"):
        return xa_air_rt_eval_args(sym("s-load-u64"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "xa-s-load-w"):
        return xa_air_rt_eval_args(sym("s-load-w"), [nth(1, form), nth(2, form), xa_air_rt_kw_str(nth(3, form))], tail(tail(tail(tail(form)))), None, kstk, st)
    elif al_equal(hd, "xa-s-mmio-load"):
        return xa_air_rt_eval_args(sym("s-mmio-load"), nth(1, form), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "xa-s-atomic-load"):
        return xa_air_rt_eval_args(sym("s-atomic-load"), nth(1, form), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "xa-s-atomic-cas"):
        return xa_air_rt_eval_args(sym("s-atomic-cas"), nth(1, form), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "xa-s-atomic-xadd"):
        return xa_air_rt_eval_args(sym("s-atomic-xadd"), nth(1, form), tail(tail(form)), None, kstk, st)
    elif (al_equal(hd, "xa-s-call-leaf") or al_equal(hd, "xa-s-call-leaf-sync")):
        return xa_air_rt_eval_args(sym("s-call-leaf"), cons(xa_air_rt_lbl_str(nth(1, form)), al_equal(hd, "xa-s-call-leaf-sync")), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "load"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        fm = xa_air_rt_fold_mem(mty, nth(2, form), nth(3, form))
        if al_eq(head(fm), sym("loadx")):
            return xa_air_rt_eval_args(sym("loadx"), [mty, nth(3, fm), nth(4, fm)], [nth(1, fm), nth(2, fm)], None, kstk, st)
        else:
            return xa_air_rt_eval_args(sym("load"), mty, [nth(1, fm), nth(2, fm)], None, kstk, st)
    elif al_equal(hd, "load-acq"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("load-acq"), mty, [nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "load-vol"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("load-vol"), mty, [nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "isa"):
        kind = nth(1, form)
        has_sr = al_equal(kind, "a64-mrs")
        sr = (nth(2, form) if al_truthy(has_sr) else None)
        aforms = (tail(tail(tail(form))) if al_truthy(has_sr) else tail(tail(form)))
        attrs = xa_air_rt_isa_attrs(kind, sr, st)
        return xa_air_rt_eval_args(sym("isa-expr"), attrs, aforms, None, kstk, st)
    elif al_equal(hd, "xadd"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("xadd"), mty, [nth(2, form), nth(3, form), nth(4, form)], None, kstk, st)
    elif al_equal(hd, "xchg"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("xchg"), mty, [nth(2, form), nth(3, form), nth(4, form)], None, kstk, st)
    elif al_equal(hd, "loadx"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        sc = nth(4, form)
        disp = nth(5, form)
        return xa_air_rt_eval_args(sym("loadx"), [mty, sc, disp], [nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "call"):
        return xa_air_rt_eval_args(sym("call-expr"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "call-clo"):
        return xa_air_rt_eval_args(sym("call-clo-expr"), None, tail(form), None, kstk, st)
    elif al_equal(hd, "call-rt"):
        return xa_air_rt_eval_args(sym("call-rt-expr"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    elif al_equal(hd, "call-ext"):
        return xa_air_rt_eval_args(sym("call-ext-expr"), [xa_air_rt_lbl_str(nth(1, form)), nth(2, form), "i64"], tail(tail(tail(form))), None, kstk, st)
    elif al_equal(hd, "call-ext-raw"):
        return xa_air_rt_eval_args(sym("call-ext-raw-expr"), [xa_air_rt_lbl_str(nth(1, form)), nth(2, form), "i64"], tail(tail(tail(form))), None, kstk, st)
    elif al_equal(hd, "call-ext-ty"):
        return xa_air_rt_eval_args(sym("call-ext-expr"), [xa_air_rt_lbl_str(nth(2, form)), nth(3, form), xa_air_rt_parse_ty(nth(1, form))], tail(tail(tail(tail(form)))), None, kstk, st)
    elif al_equal(hd, "call-ext-raw-ty"):
        return xa_air_rt_eval_args(sym("call-ext-raw-expr"), [xa_air_rt_lbl_str(nth(2, form)), nth(3, form), xa_air_rt_parse_ty(nth(1, form))], tail(tail(tail(tail(form)))), None, kstk, st)
    elif al_equal(hd, "sys"):
        return xa_air_rt_eval_args(sym("sys-expr"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    else:
        return xa_air_rt_step_expr_simd(hd, form, kstk, st)

# Lowers the SIMD vector expression ops of xa-air-rt-step-expr; errors on any unsupported op.
# local
def xa_air_rt_step_expr_simd(hd, form, kstk, st):
    if al_equal(hd, "vload"):
        return xa_air_rt_eval_args(sym("vload"), xa_air_rt_parse_ty(nth(1, form)), [nth(2, form), nth(3, form)], None, kstk, st)
    elif (al_equal(hd, "vadd") or
        al_equal(hd, "vmul") or
        al_equal(hd, "veq") or
        al_equal(hd, "vgt") or
        al_equal(hd, "vor") or
        al_equal(hd, "vxor")):
        return xa_air_rt_eval_args(sym("vbin"), ("v.add" if al_equal(hd, "vadd") else ("v.mul" if al_equal(hd, "vmul") else ("v.or" if al_equal(hd, "vor") else ("v.xor" if al_equal(hd, "vxor") else ("v.cmpgt" if al_equal(hd, "vgt") else "v.cmpeq"))))), [nth(1, form), nth(2, form)], None, kstk, st)
    elif al_equal(hd, "vfma"):
        return xa_air_rt_eval_args(sym("vfma"), None, [nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    elif al_equal(hd, "vbcast"):
        return xa_air_rt_eval_args(sym("vbcast"), xa_air_rt_parse_ty(nth(1, form)), [nth(2, form)], None, kstk, st)
    elif al_equal(hd, "vzero"):
        vty = xa_air_rt_parse_ty(nth(1, form))
        chk = (
            True
            if al_truthy(xa_air_v_vec_type_p(vty))
            else raise_err("xa-air-rt: vzero expects (vec ELEM LANES)")
        )
        z = ([sym("imm-f"), "0.0"] if al_truthy(xa_air_v_float_type_p(nth(1, vty))) else [sym("imm-i"), 0])
        res = xa_air_rt_emit1("vz_", vty, "v.broadcast", [[sym("imm-type"), vty], z], st)
        return xa_air_rt_apply_k_val(head(res), kstk, tail(res))
    elif al_equal(hd, "vmask"):
        return xa_air_rt_eval_args(sym("vmask"), None, [nth(1, form)], None, kstk, st)
    elif al_equal(hd, "vred"):
        rop = (symbol_to_string(nth(1, form)) if symbolp(nth(1, form)) else "")
        if (not al_num_eq(xa_list_len(form), 3)):
            raise RuntimeError("xa-air-rt: vred expects (vred OP v)")
        elif (not (al_equal(rop, "add") or
            al_equal(rop, "mul") or
            al_equal(rop, "min") or
            al_equal(rop, "max") or
            al_equal(rop, "and") or
            al_equal(rop, "or") or
            al_equal(rop, "xor"))):
            raise RuntimeError("xa-air-rt: vred op must be add, mul, min, max, and, or or xor")
        else:
            return xa_air_rt_eval_args(sym("vred"), rop, [nth(2, form)], None, kstk, st)
    elif al_equal(hd, "vwiden"):
        return xa_air_rt_eval_args(sym("vwiden"), xa_air_rt_parse_ty(nth(1, form)), [nth(2, form)], None, kstk, st)
    elif al_equal(hd, "vget"):
        k = nth(3, form)
        if (not (numberp(k) and (k >= 0) and (k < 64))):
            raise RuntimeError("xa-air-rt: vget lane/half index must be a literal 0..63")
        else:
            return xa_air_rt_eval_args(sym("vget"), cons(xa_air_rt_parse_ty(nth(1, form)), k), [nth(2, form)], None, kstk, st)
    else:
        raise RuntimeError(("xa-air-rt: unsupported expr op " + (hd if stringp(hd) else format_sexp(form))))

# Lowers one Alien-S v2 statement (progn, let/let*/let-mv, set!, if/when/unless, while/break/continue, stores, ret/tailcall, impl).
def xa_air_rt_step_stmt(form, kstk, st):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)))):
        raise RuntimeError("xa-air-rt: invalid stmt")
    else:
        hd = xa_air_rt_kw_str(head(form))
        if al_equal(hd, "progn"):
            return xa_air_rt_apply_k_unit(cons([sym("k-seq"), tail(form)], kstk), st)
        elif (al_equal(hd, "let") or al_equal(hd, "let*")):
            is_seq = al_equal(hd, "let*")
            bs = nth(1, form)
            body = tail(tail(form))
            saved_env = xa_air_rt_st_env(st)
            saved_asids = xa_air_rt_st_asids(st)
            if (bs is None):
                return xa_air_rt_step([sym("stmt"), cons(sym("progn"), body)], kstk, st)
            else:
                b0 = head(bs)
                nm0 = xa_air_ident_str(nth(0, b0))
                ty0 = xa_air_rt_parse_ty(nth(1, b0))
                return xa_air_rt_step([sym("expr"), nth(2, b0)], cons([sym("k-let-step"), is_seq, tail(bs), None, body, saved_env, saved_asids, nm0, ty0], kstk), st)
        elif al_equal(hd, "let-mv"):
            bs = xa_air_rt_parse_mv_bindings(nth(1, form), None)
            expr = nth(2, form)
            body = tail(tail(tail(form)))
            saved_env = xa_air_rt_st_env(st)
            saved_asids = xa_air_rt_st_asids(st)
            kstk1 = cons([sym("k-seq"), body], cons([sym("k-let-end"), saved_env, saved_asids], kstk))
            ehd = (
                xa_air_rt_kw_str(head(expr))
                if (pairp(expr) and al_truthy(xa_air_proper_list_p(expr)))
                else raise_err("xa-air-rt: let-mv expr must be a form")
            )
            if al_equal(ehd, "add-ovf"):
                return xa_air_rt_eval_args(sym("let-mv"), [bs, "l.add.ovf", None, None], [nth(1, expr), nth(2, expr)], True, kstk1, st)
            elif al_equal(ehd, "sub-ovf"):
                return xa_air_rt_eval_args(sym("let-mv"), [bs, "l.sub.ovf", None, None], [nth(1, expr), nth(2, expr)], True, kstk1, st)
            elif al_equal(ehd, "mul-ovf"):
                return xa_air_rt_eval_args(sym("let-mv"), [bs, "l.mul.ovf", None, None], [nth(1, expr), nth(2, expr)], True, kstk1, st)
            elif al_equal(ehd, "cas"):
                mty = xa_air_rt_parse_ty(nth(1, expr))
                return xa_air_rt_eval_args(sym("let-mv"), [bs, "l.cas", mty, [["ord", "sc"]]], [nth(2, expr), nth(3, expr), nth(4, expr), nth(5, expr)], True, kstk1, st)
            elif al_equal(ehd, "call"):
                return xa_air_rt_eval_args(sym("let-mv-call"), [bs, xa_air_rt_lbl_str(nth(1, expr))], tail(tail(expr)), True, kstk1, st)
            elif al_equal(ehd, "call-clo"):
                return xa_air_rt_eval_args(sym("let-mv-clo"), [bs], tail(expr), True, kstk1, st)
            elif al_equal(ehd, "isa"):
                kind = nth(1, expr)
                attrs = xa_air_rt_isa_attrs(kind, None, st)
                return xa_air_rt_eval_args(sym("let-mv"), [bs, "l.isa", None, attrs], tail(tail(expr)), True, kstk1, st)
            else:
                raise RuntimeError(("xa-air-rt: unsupported let-mv expr " + (ehd if stringp(ehd) else format_sexp(expr))))
        elif al_equal(hd, "set!"):
            nm = xa_air_ident_str(nth(1, form))
            return xa_air_rt_step([sym("expr"), nth(2, form)], cons([sym("k-set"), nm], kstk), st)
        elif al_equal(hd, "if"):
            n = xa_list_len(form)
            cond_e = nth(1, form)
            then_s = nth(2, form)
            has_else = al_bool((n >= 4))
            else_s = (nth(3, form) if al_truthy(has_else) else None)
            pre_sids = xa_air_rt_st_asids(st)
            pre_vals = xa_air_rt_st_svals(st)
            brt = xa_air_rt_fresh_blk("ift_", st)
            then_b = head(brt)
            bre = xa_air_rt_fresh_blk("ife_", tail(brt))
            else_b = head(bre)
            return xa_air_rt_step_cond(cond_e, then_b, None, else_b, None, cons([sym("k-if-enter"), then_s, else_s, has_else, pre_sids, pre_vals, then_b, else_b], kstk), tail(bre))
        elif al_equal(hd, "when"):
            return xa_air_rt_step_stmt([sym("if"), nth(1, form), cons(sym("progn"), tail(tail(form)))], kstk, st)
        elif al_equal(hd, "unless"):
            return xa_air_rt_step_stmt([sym("if"), [sym("not"), nth(1, form)], cons(sym("progn"), tail(tail(form)))], kstk, st)
        else:
            return xa_air_rt_step_stmt_ctl(hd, form, kstk, st)

# Lowers the while/break/continue, ret, call and tailcall statements of xa-air-rt-step-stmt.
# local
def xa_air_rt_step_stmt_ctl(hd, form, kstk, st):
    if al_equal(hd, "while"):
        cond_e = nth(1, form)
        body = tail(tail(form))
        env = xa_air_rt_st_env(st)
        mut_sids = xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(body, env, None), None, None)
        pre_vals = xa_air_rt_st_svals(st)
        stys = xa_air_rt_st_stys(st)
        init_args = xa_air_rt_sids_ops(mut_sids, pre_vals, None)
        is_inf = xa_air_rt_const_true_p(cond_e)
        has_brk = (xa_air_rt_scan_break_loop(body, xa_air_rt_st_target(st)) if al_truthy(is_inf) else True)
        brh = xa_air_rt_fresh_blk("wh_", st)
        hdr_b = head(brh)
        brb = (cons(hdr_b, tail(brh)) if al_truthy(is_inf) else xa_air_rt_fresh_blk("wb_", tail(brh)))
        body_b = head(brb)
        bra = xa_air_rt_fresh_blk("wa_", tail(brb))
        after_b = head(bra)
        st1 = xa_air_rt_close_with_jump(hdr_b, init_args, tail(bra))
        hpr = xa_air_rt_mk_blk_params(mut_sids, "whp_", stys, st1, None, pre_vals)
        hdr_params = nth(0, hpr)
        hdr_svals = nth(1, hpr)
        hdr_ops = xa_air_rt_sids_ops(mut_sids, hdr_svals, None)
        apr = xa_air_rt_mk_blk_params(mut_sids, "wap_", stys, nth(2, hpr), None, pre_vals)
        after_params = nth(0, apr)
        after_svals = nth(1, apr)
        st2 = xa_air_rt_open_blk(hdr_b, hdr_params, ["loop-header"], xa_air_rt_st_set_svals(nth(2, apr), hdr_svals))
        saved_loops = xa_air_rt_st_loops(st2)
        if al_truthy(is_inf):
            loop_rec = [hdr_b, after_b, mut_sids]
            st3 = xa_air_rt_st_set_loops(st2, cons(loop_rec, saved_loops))
            return xa_air_rt_step([sym("stmt"), cons(sym("progn"), body)], cons(
                [sym("k-while-body-end"), hdr_b, after_b, mut_sids, after_params, after_svals, saved_loops, has_brk],
                kstk
            ), st3)
        else:
            return xa_air_rt_step_cond(cond_e, body_b, None, after_b, hdr_ops, cons(
                [
                    sym("k-while-enter"),
                    hdr_b,
                    body_b,
                    after_b,
                    mut_sids,
                    after_params,
                    after_svals,
                    saved_loops,
                    body,
                    True
                ],
                kstk
            ), st2)
    elif al_equal(hd, "break"):
        loops = xa_air_rt_st_loops(st)
        if (loops is None):
            raise RuntimeError("xa-air-rt: break outside while")
        else:
            lp = head(loops)
            after_b = nth(1, lp)
            mut_sids = nth(2, lp)
            args = xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st), None)
            return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(after_b, args, st))
    elif al_equal(hd, "continue"):
        loops = xa_air_rt_st_loops(st)
        if (loops is None):
            raise RuntimeError("xa-air-rt: continue outside while")
        else:
            lp = head(loops)
            hdr_b = nth(0, lp)
            mut_sids = nth(2, lp)
            args = xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st), None)
            return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(hdr_b, args, st))
    elif al_equal(hd, "ret"):
        return xa_air_rt_eval_args(sym("ret"), None, tail(form), True, kstk, st)
    elif (al_equal(hd, "call") or al_equal(hd, "call-void")):
        return xa_air_rt_eval_args(sym("call-void"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), True, kstk, st)
    elif (al_equal(hd, "call-ext") or al_equal(hd, "call-ext-void")):
        return xa_air_rt_eval_args(sym("call-ext-void"), [xa_air_rt_lbl_str(nth(1, form)), nth(2, form)], tail(tail(tail(form))), True, kstk, st)
    elif (al_equal(hd, "call-ext-raw") or al_equal(hd, "call-ext-raw-void")):
        return xa_air_rt_eval_args(sym("call-ext-raw-void"), [xa_air_rt_lbl_str(nth(1, form)), nth(2, form)], tail(tail(tail(form))), True, kstk, st)
    elif al_equal(hd, "call-clo"):
        return xa_air_rt_eval_args(sym("call-clo-void"), None, tail(form), True, kstk, st)
    elif al_equal(hd, "tailcall"):
        return xa_air_rt_eval_args(sym("tailcall"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "tailcall-clo"):
        return xa_air_rt_eval_args(sym("tailcall-clo"), None, tail(form), True, kstk, st)
    elif al_equal(hd, "xa-s-byte-put"):
        return xa_air_rt_eval_args(sym("s-byte-put"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "xa-s-put-w"):
        return xa_air_rt_eval_args(sym("s-put-w"), [nth(1, form), nth(2, form), xa_air_rt_kw_str(nth(3, form))], tail(tail(tail(tail(form)))), True, kstk, st)
    elif al_equal(hd, "xa-s-mmio-put"):
        return xa_air_rt_eval_args(sym("s-mmio-put"), nth(1, form), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "xa-s-atomic-store"):
        return xa_air_rt_eval_args(sym("s-atomic-store"), nth(1, form), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "xa-s-atomic-cas"):
        return xa_air_rt_eval_args(sym("s-atomic-cas-void"), nth(1, form), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "xa-s-atomic-xadd"):
        return xa_air_rt_eval_args(sym("s-atomic-xadd-void"), nth(1, form), tail(tail(form)), True, kstk, st)
    else:
        return xa_air_rt_step_stmt_mem(hd, form, kstk, st)

# Lowers the store, atomic, fence, memory, syscall, trap, impl and SIMD statements of xa-air-rt-step-stmt;
# errors on any unsupported op.
# local
def xa_air_rt_step_stmt_mem(hd, form, kstk, st):
    if al_equal(hd, "store"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        fm = xa_air_rt_fold_mem(mty, nth(2, form), nth(3, form))
        if al_eq(head(fm), sym("loadx")):
            return xa_air_rt_eval_args(sym("storex"), [mty, nth(3, fm), nth(4, fm)], [nth(1, fm), nth(2, fm), nth(4, form)], True, kstk, st)
        else:
            return xa_air_rt_eval_args(sym("store"), mty, [nth(1, fm), nth(2, fm), nth(4, form)], True, kstk, st)
    elif al_equal(hd, "store-rel"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("store-rel"), mty, [nth(2, form), nth(3, form), nth(4, form)], True, kstk, st)
    elif al_equal(hd, "xadd"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("xadd-void"), mty, [nth(2, form), nth(3, form), nth(4, form)], True, kstk, st)
    elif al_equal(hd, "xchg"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        return xa_air_rt_eval_args(sym("xchg-void"), mty, [nth(2, form), nth(3, form), nth(4, form)], True, kstk, st)
    elif al_equal(hd, "fence"):
        ord = (xa_air_rt_kw_str(nth(1, form)) if pairp(tail(form)) else "sc")
        return xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0_attrs("l.fence", None, [["ord", ord]], st))
    elif al_equal(hd, "spin-hint"):
        return xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0("l.spin-hint", None, st))
    elif al_equal(hd, "isa-void"):
        kind = nth(1, form)
        has_sr = al_equal(kind, "a64-msr")
        sr = (nth(2, form) if al_truthy(has_sr) else None)
        aforms = (tail(tail(tail(form))) if al_truthy(has_sr) else tail(tail(form)))
        attrs = xa_air_rt_isa_attrs(kind, sr, st)
        return xa_air_rt_eval_args(sym("isa-void"), attrs, aforms, True, kstk, st)
    elif al_equal(hd, "storex"):
        mty = xa_air_rt_parse_ty(nth(1, form))
        sc = nth(4, form)
        disp = nth(5, form)
        return xa_air_rt_eval_args(sym("storex"), [mty, sc, disp], [nth(2, form), nth(3, form), nth(6, form)], True, kstk, st)
    elif al_equal(hd, "tc-store"):
        return xa_air_rt_eval_args(sym("tc-store"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "hp-set"):
        return xa_air_rt_eval_args(sym("hp-set"), None, [nth(1, form)], True, kstk, st)
    elif al_equal(hd, "hl-set"):
        return xa_air_rt_eval_args(sym("hl-set"), None, [nth(1, form)], True, kstk, st)
    elif al_equal(hd, "memcpy"):
        return xa_air_rt_eval_args(sym("memcpy"), None, [nth(1, form), nth(2, form), nth(3, form)], True, kstk, st)
    elif al_equal(hd, "memset"):
        return xa_air_rt_eval_args(sym("memset"), None, [nth(1, form), nth(2, form), nth(3, form)], True, kstk, st)
    elif al_equal(hd, "icache-flush"):
        return xa_air_rt_eval_args(sym("icache-flush"), None, [nth(1, form), nth(2, form)], True, kstk, st)
    elif al_equal(hd, "sys-void"):
        return xa_air_rt_eval_args(sym("sys-void"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), True, kstk, st)
    elif al_equal(hd, "trap"):
        tk = xa_air_rt_kw_str(nth(1, form))
        return xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), tk]], None, None), st))
    elif al_equal(hd, "impl"):
        branch = xa_air_rt_pick_impl(tail(form), xa_air_rt_st_target(st))
        if (branch is None):
            return xa_air_rt_apply_k_unit(kstk, st)
        else:
            return xa_air_rt_step([sym("stmt"), cons(sym("progn"), branch)], kstk, st)
    elif al_equal(hd, "vstore"):
        return xa_air_rt_eval_args(sym("vstore"), xa_air_rt_parse_ty(nth(1, form)), [nth(2, form), nth(3, form), nth(4, form)], True, kstk, st)
    elif al_equal(hd, "vzeroupper"):
        return xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0("v.zeroupper", None, st))
    else:
        raise RuntimeError(("xa-air-rt: unsupported stmt op " + hd))

# Reserves routine parameter names in the used-name map and binds their initial SSA slots before lowering the body.
def xa_air_rt_seed_params(params, st):
    if (params is None):
        return st
    else:
        p = head(params)
        nm = nth(0, p)
        ty = nth(1, p)
        __th_1 = st
        __th_2 = xa_air_rt_st_used(__th_1)
        __th_3 = xa_sb_put(nm, True, __th_2)
        __th_4 = xa_air_rt_st_set_ids(st, xa_air_rt_st_vid(st), xa_air_rt_st_bid(st), __th_3)
        __th_5 = xa_air_rt_bind_slot(nm, ty, [sym("var"), nm], __th_4)
        return xa_air_rt_seed_params(tail(params), __th_5)

# Lowers one Alien-S v2 (routine ...) form into a verified AIR-L function record using the module signature map.
def xa_air_rt_lower_routine_sigs(form, target, sig_map):
    hdr = xa_air_rt_parse_routine_hdr(form)
    fname = nth(0, hdr)
    params = nth(1, hdr)
    rets = nth(2, hdr)
    attrs = nth(3, hdr)
    body = nth(4, hdr)
    st0 = xa_air_rt_seed_params(params, xa_air_rt_mk_st(target, sig_map, rets))
    st1 = xa_air_rt_open_blk("entry", params, None, st0)
    st2 = xa_air_rt_step([sym("stmt"), cons(sym("progn"), body)], None, st1)
    st3 = (
        (
            xa_air_rt_close_blk(xa_air_mk_term("ret", None, None, None), st2)
            if (rets is None)
            else raise_err(("xa-air-rt: missing ret in non-void routine " + fname))
        )
        if al_truthy(xa_air_rt_st_open_p(st2))
        else st2
    )
    raw_blks = reverse(xa_air_rt_st_fblks(st3))
    bi = xa_air_l_build_blks_loop(raw_blks, 0, None, None, None, {}, None, 0, {})
    return xa_air_mk_fn(
        fname,
        params,
        rets,
        0,
        0,
        xa_air_list_to_vec(nth(0, bi)),
        nth(1, bi),
        nth(2, bi),
        nth(3, bi),
        attrs
    )

# Standalone entry point lowering a single Alien-S v2 routine with default trampoline signatures.
def xa_air_rt_lower_routine(form, target):
    hdr = xa_air_rt_parse_routine_hdr(form)
    sigs = xa_sb_put(nth(0, hdr), nth(2, hdr), xa_air_rt_default_sigs())
    return xa_air_rt_lower_routine_sigs(form, target, sigs)

# Partitions module forms into parsed static (data ...) records and raw (routine ...) forms.
def xa_air_rt_split_mod_items(forms, data_rev, rforms_rev):
    if (forms is None):
        return cons(reverse(data_rev), reverse(rforms_rev))
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "data")):
            dr = xa_air_parse_data(f)
            if al_truthy(xa_air_err_p(dr)):
                raise RuntimeError(tail(dr))
            else:
                return xa_air_rt_split_mod_items(tail(forms), cons(tail(dr), data_rev), rforms_rev)
        elif (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            return xa_air_rt_split_mod_items(tail(forms), data_rev, cons(f, rforms_rev))
        else:
            raise RuntimeError("xa-air-rt: unknown module form")

# Tail-recursively lowers a list of Alien-S v2 routine forms into AIR-L functions.
def xa_air_rt_lower_routines_seq(rforms, target, sigs, acc):
    if (rforms is None):
        return reverse(acc)
    else:
        fn = xa_air_rt_lower_routine_sigs(head(rforms), target, sigs)
        return xa_air_rt_lower_routines_seq(tail(rforms), target, sigs, cons(fn, acc))

# Lowers a list of Alien-S v2 routines under shared module signatures.
def xa_air_rt_lower_routines(rforms, target, sigs):
    return xa_air_rt_lower_routines_seq(rforms, target, sigs, None)

# Splits and lowers a module's static data and routines into a (data . funcs) pair.
def xa_air_rt_lower_mod_items(forms, target, sigs, data_rev, fns_rev):
    dr = xa_air_rt_split_mod_items(forms, data_rev, None)
    data = head(dr)
    fns = xa_air_rt_lower_routines(tail(dr), target, sigs)
    return cons(data, (fns if (fns_rev is None) else xa_append_fast(reverse(fns_rev), fns)))

# Lowers an Alien-S v2 module into a privileged AIR-L module, optionally running fixed-point effect inference.
def xa_air_rt_lower_mod_opts(name, forms, target, fix_eff_p):
    mn = xa_air_rt_lbl_str(name)
    sigs = xa_air_rt_scan_mod_sigs(forms, xa_air_rt_default_sigs())
    df = xa_air_rt_lower_mod_items(forms, target, sigs, None, None)
    fns = (xa_air_l_fix_effects_opts(tail(df), True) if al_truthy(fix_eff_p) else tail(df))
    return xa_air_mk_mod(mn, head(df), fns, ["privileged"])

# Public entry lowering an Alien-S v2 module with full effect inference enabled.
def xa_air_rt_lower_mod(name, forms, target):
    return xa_air_rt_lower_mod_opts(name, forms, target, True)

# Extracts the string name of a raw (routine ...) form, or nil for non-routine forms.
def xa_air_rt_routine_name(f):
    if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine") and pairp(tail(f))):
        return xa_air_rt_lbl_str(nth(1, f))
    else:
        return None

# Indexes an override routine list by routine name so later waves replace M4a core stubs in place.
def xa_air_rt_build_ov_map(xs, m):
    if (xs is None):
        return m
    else:
        f = head(xs)
        nm = xa_air_rt_routine_name(f)
        if stringp(nm):
            return xa_air_rt_build_ov_map(tail(xs), xa_sb_put(nm, f, m))
        else:
            return xa_air_rt_build_ov_map(tail(xs), m)

# Replaces matching base routines with their override definitions while preserving base declaration order.
def xa_air_rt_merge_base_loop(base, ov_map, seen, acc):
    if (base is None):
        return cons(seen, acc)
    else:
        f = head(base)
        nm = xa_air_rt_routine_name(f)
        h = (xa_sb_get(nm, ov_map) if stringp(nm) else None)
        if (not (h is None)):
            return xa_air_rt_merge_base_loop(tail(base), ov_map, xa_sb_put(nm, True, seen), cons(tail(h), acc))
        else:
            return xa_air_rt_merge_base_loop(tail(base), ov_map, seen, cons(f, acc))

# Appends newly introduced override routines that did not replace an existing base routine.
def xa_air_rt_merge_ov_loop(ovs, ov_map, seen, acc):
    if (ovs is None):
        return reverse(acc)
    else:
        f = head(ovs)
        nm = xa_air_rt_routine_name(f)
        if (not stringp(nm)):
            return xa_air_rt_merge_ov_loop(tail(ovs), ov_map, seen, cons(f, acc))
        elif (not (xa_sb_get(nm, seen) is None)):
            return xa_air_rt_merge_ov_loop(tail(ovs), ov_map, seen, acc)
        else:
            h = xa_sb_get(nm, ov_map)
            return xa_air_rt_merge_ov_loop(tail(ovs), ov_map, xa_sb_put(nm, True, seen), cons((f if (h is None) else tail(h)), acc))

# Merges two routine lists by name so later runtime waves cleanly override earlier core stubs.
def xa_air_rt_merge_routines(base_routines, override_routines):
    if (override_routines is None):
        return base_routines
    else:
        ov_map = xa_air_rt_build_ov_map(override_routines, {})
        r0 = xa_air_rt_merge_base_loop(base_routines, ov_map, {}, None)
        return xa_air_rt_merge_ov_loop(override_routines, ov_map, head(r0), tail(r0))

# Merges raw routine layers, keeping the pairwise semantics for an explicitly supplied base list.
def xa_air_rt_merge_routine_groups(routine_lists, acc):
    if (routine_lists is None):
        return acc
    elif (acc is None):
        return xa_air_rt_merge_routine_groups_indexed(routine_lists)
    else:
        return xa_air_rt_merge_routine_groups(tail(routine_lists), xa_air_rt_merge_routines(acc, head(routine_lists)))

# Flattens nested lists of static (data ...) forms from all runtime waves into a single list.
def xa_air_rt_flatten_data(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (x is None):
            return xa_air_rt_flatten_data(tail(xs), acc)
        elif (pairp(x) and al_equal(xa_air_rt_kw_str(head(x)), "data")):
            return xa_air_rt_flatten_data(tail(xs), cons(x, acc))
        elif pairp(x):
            return xa_air_rt_flatten_data(tail(xs), xa_rev_prepend(x, acc))
        else:
            raise RuntimeError("xa-air-rt: invalid data-list item")

# Flattens wave data, merges layered routine groups by name, and lowers them as one privileged AIR-L module.
def xa_air_rt_lower_mod_groups(mod_name, target, data_list, routine_lists):
    dlist = xa_air_rt_flatten_data(data_list, None)
    routines = xa_air_rt_merge_routine_groups(routine_lists, None)
    forms = xa_append_fast(dlist, routines)
    return xa_air_rt_lower_mod(mod_name, forms, target)

