// [Alien pure view (rust) | 155 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Normalizes an Alien-S v2 keyword (symbol, string, or nil) to a lowercase string for dispatch.
pub fn xa_air_rt_kw_str(x: Val) -> Val {
    if x.is_none() {
        "nil"
    } else if symbolp(x) {
        symbol_to_string(x)
    } else if stringp(x) {
        string_downcase(x)
    } else {
        None
    }
}

/// Extracts a routine, data, or symbol label name verbatim from a string or symbol.
pub fn xa_air_rt_lbl_str(x: Val) -> Val {
    if stringp(x) {
        x
    } else if symbolp(x) {
        symbol_to_string(x)
    } else {
        None
    }
}

/// Parses and validates an Alien-S v2 type designator against the AIR type system: a scalar type name, or a
/// `(vec ELEM LANES)` SIMD vector type (canonicalized by the AIR type parser).
pub fn xa_air_rt_parse_ty(x: Val) -> Val {
    if symbolp(x) {
        let s = symbol_to_string(x);
        if al_truthy(&(xa_air_type_valid_p(s))) {
            s
        } else {
            panic!("{}", concat("xa-air-rt: invalid type ", s));
        }
    } else if stringp(x) {
        if al_truthy(&(xa_air_type_valid_p(x))) {
            x
        } else {
            panic!("{}", concat("xa-air-rt: invalid type ", x));
        }
    } else if pairp(x) {
        let r = xa_air_parse_type(x);
        if al_truthy(&(xa_air_err_p(r))) {
            panic!("{}", tail(r));
        } else {
            tail(r)
        }
    } else {
        panic!("{}", "xa-air-rt: type must be symbol, string or (vec ELEM LANES)");
    }
}

/// Wraps a list of SSA variable names into (var name) AIR operands in original order.
pub fn xa_air_rt_rev_map_vars(vnames: Val, acc: Val) -> Val {
    if vnames.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_rev_map_vars(tail(vnames), cons(vec![sym("var"), head(vnames)], acc))
    }
}

/// Tail-recursive equality membership check for small Stage-0 slot-ID and symbol lists.
pub fn xa_air_rt_in_list_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_rt_in_list_p(x, tail(xs))
    }
}

/// Removes all occurrences of a symbol from a list while preserving relative order.
pub fn xa_air_rt_del_sym_loop(xs: Val, nm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == nm) {
        xa_air_rt_del_sym_loop(tail(xs), nm, acc)
    } else {
        xa_air_rt_del_sym_loop(tail(xs), nm, cons(head(xs), acc))
    }
}

/// Allocates a fresh 7-slot hot / 9-slot cold SSA lowering state for one Alien-S v2 routine.
pub fn xa_air_rt_mk_st(target: Val, fn_sigs: Val, fn_rets: Val) -> Val {
    vec![
        0,
        None,
        None,
        vec![0, HashMap::new(), HashMap::new(), HashMap::new(), None, target, fn_sigs, fn_rets, None],
        0,
        HashMap::new(),
        None
    ]
}

/// Reports whether the lowerer currently has an open basic block accepting instructions.
pub fn xa_air_rt_st_open_p(st: Val) -> Val {
    (!st[6].is_none())
}

/// Returns the label name of the currently open basic block, or nil when closed.
pub fn xa_air_rt_st_bname(st: Val) -> Val {
    let b = st[6];
    if b.is_none() {
        None
    } else {
        b[0]
    }
}

/// Returns the SSA block-parameter list of the currently open basic block, or nil when closed.
pub fn xa_air_rt_st_bparams(st: Val) -> Val {
    let b = st[6];
    if b.is_none() {
        None
    } else {
        b[1]
    }
}

/// Returns the attribute list (e.g. loop-header) of the currently open basic block.
pub fn xa_air_rt_st_battrs(st: Val) -> Val {
    let b = st[6];
    if b.is_none() {
        None
    } else {
        b[2]
    }
}

/// Returns the reversed instruction accumulator for the currently open basic block.
pub fn xa_air_rt_st_insts(st: Val) -> Val {
    st[1]
}

/// Returns the reversed list of already-closed raw basic blocks for the current routine.
pub fn xa_air_rt_st_fblks(st: Val) -> Val {
    st[2]
}

/// Returns the next monotonically increasing SSA value-ID counter from the hot state.
pub fn xa_air_rt_st_vid(st: Val) -> Val {
    st[0]
}

/// Returns the next basic-block-ID counter from the hot state.
pub fn xa_air_rt_st_bid(st: Val) -> Val {
    st[4]
}

/// Returns the map of already-allocated SSA value and block names to prevent collisions.
pub fn xa_air_rt_st_used(st: Val) -> Val {
    st[5]
}

/// Returns the next lexical variable slot-ID counter from the cold state.
pub fn xa_air_rt_st_sid(st: Val) -> Val {
    st[3][0]
}

/// Returns the lexical variable-name to slot-ID map active at the current program point.
pub fn xa_air_rt_st_env(st: Val) -> Val {
    st[3][1]
}

/// Returns the slot-ID to AIR type map for all lexical variables in the current routine.
pub fn xa_air_rt_st_stys(st: Val) -> Val {
    st[3][2]
}

/// Returns the current SSA operand map (slot-ID -> AIR operand) tracking mutable variable versions.
pub fn xa_air_rt_st_svals(st: Val) -> Val {
    st[3][3]
}

/// Returns the stack of enclosing while-loop descriptors used to lower break and continue.
pub fn xa_air_rt_st_loops(st: Val) -> Val {
    st[3][4]
}

/// Returns the compilation target string ("x86-64", "aarch64", or "portable") for impl selection.
pub fn xa_air_rt_st_target(st: Val) -> Val {
    st[3][5]
}

/// Returns the module-wide routine-name to return-type-list map for call lowering.
pub fn xa_air_rt_st_sigs(st: Val) -> Val {
    st[3][6]
}

/// Returns the declared return-type list of the routine currently being lowered.
pub fn xa_air_rt_st_rets(st: Val) -> Val {
    st[3][7]
}

/// Returns the ordered list of in-scope lexical slot IDs eligible for join-point block parameters.
pub fn xa_air_rt_st_asids(st: Val) -> Val {
    st[3][8]
}

/// Returns the open block's typed Alien-S address cache (alist of `"ptr idx"` keys to `l.ptr.add` results), or nil.
/// Each entry was computed in this block or in a block that dominates it (see xa-air-rt-s-guarded).
pub fn xa_air_rt_st_pcache(st: Val) -> Val {
    let b = st[6];
    if (b.is_none() || (b.len() < 4)) {
        None
    } else {
        b[3]
    }
}

/// Replaces the open block's address cache; a closed block keeps no cache.
pub fn xa_air_rt_st_set_pcache(st: Val, c: Val) -> Val {
    let b = st[6];
    if b.is_none() {
        st
    } else {
        vec![st[0], st[1], st[2], st[3], st[4], st[5], vec![b[0], b[1], b[2], c]]
    }
}

/// Functionally replaces the 9-slot cold state vector while keeping all hot slots.
pub fn xa_air_rt_st_with_cold(st: Val, ncold: Val) -> Val {
    vec![st[0], st[1], st[2], ncold, st[4], st[5], st[6]]
}

/// Updates the open basic block descriptor, current instruction list, and closed block list.
pub fn xa_air_rt_st_set_blk(st: Val, cbid: Val, bname: Val, bparams: Val, battrs: Val, insts_rev: Val, fblks_rev: Val) -> Val {
    vec![
        st[0],
        insts_rev,
        fblks_rev,
        st[3],
        st[4],
        st[5],
        (if cbid.is_none() { None } else { vec![bname, bparams, battrs] })
    ]
}

/// Updates the SSA value/block ID counters and reserved-name set after allocating a fresh name.
pub fn xa_air_rt_st_set_ids(st: Val, vid: Val, bid: Val, used: Val) -> Val {
    vec![vid, st[1], st[2], st[3], bid, used, st[6]]
}

/// Replaces lexical environment, slot-type/value maps, and active slot-ID list on scope changes.
pub fn xa_air_rt_st_set_vars(st: Val, sid_cnt: Val, env: Val, stys: Val, svals: Val, asids: Val) -> Val {
    let c = st[3];
    xa_air_rt_st_with_cold(st, vec![sid_cnt, env, stys, svals, c[4], c[5], c[6], c[7], asids])
}

/// Replaces only the current slot-ID to SSA-operand map (used on set! and CFG joins).
pub fn xa_air_rt_st_set_svals(st: Val, svals: Val) -> Val {
    let c = st[3];
    xa_air_rt_st_with_cold(st, vec![c[0], c[1], c[2], svals, c[4], c[5], c[6], c[7], c[8]])
}

/// Replaces the active while-loop stack when entering or leaving a loop body.
pub fn xa_air_rt_st_set_loops(st: Val, loops: Val) -> Val {
    let c = st[3];
    xa_air_rt_st_with_cold(st, vec![c[0], c[1], c[2], c[3], loops, c[5], c[6], c[7], c[8]])
}

/// Probes prefixed numeric candidates until finding an unused SSA value or block name.
pub fn xa_air_rt_fresh_name_loop(pfx: Val, id: Val, used: Val) -> Val {
    let cand = concat(pfx, number_to_string(id));
    if al_truthy(&(xa_sb_has_p(cand, used))) {
        xa_air_rt_fresh_name_loop(pfx, al_wrap((id + 1)), used)
    } else {
        vec![cand, al_wrap((id + 1)), xa_sb_put(cand, true, used)]
    }
}

/// Allocates a collision-free SSA value name with the given prefix and advances the value counter.
pub fn xa_air_rt_fresh_val(pfx: Val, st: Val) -> Val {
    let r = xa_air_rt_fresh_name_loop(pfx, xa_air_rt_st_vid(st), xa_air_rt_st_used(st));
    cons(nth(0, r), xa_air_rt_st_set_ids(st, nth(1, r), xa_air_rt_st_bid(st), nth(2, r)))
}

/// Allocates a collision-free basic block label with the given prefix and advances the block counter.
pub fn xa_air_rt_fresh_blk(pfx: Val, st: Val) -> Val {
    let r = xa_air_rt_fresh_name_loop(pfx, xa_air_rt_st_bid(st), xa_air_rt_st_used(st));
    cons(nth(0, r), xa_air_rt_st_set_ids(st, xa_air_rt_st_vid(st), nth(1, r), nth(2, r)))
}

/// Opens a new basic block with empty instruction list, ready to receive lowered AIR instructions.
pub fn xa_air_rt_open_blk(bname: Val, bparams: Val, battrs: Val, st: Val) -> Val {
    xa_air_rt_st_set_blk(st, 1, bname, bparams, battrs, None, xa_air_rt_st_fblks(st))
}

/// Appends an AIR instruction to the currently open block, dropping instructions in unreachable code.
pub fn xa_air_rt_push_inst(ins: Val, st: Val) -> Val {
    if (!al_truthy(&(xa_air_rt_st_open_p(st)))) {
        st
    } else {
        vec![st[0], cons(ins, st[1]), st[2], st[3], st[4], st[5], st[6]]
    }
}

/// Finalizes the open basic block with its terminator and pushes it onto the closed-blocks list.
pub fn xa_air_rt_close_blk(term: Val, st: Val) -> Val {
    if (!al_truthy(&(xa_air_rt_st_open_p(st)))) {
        st
    } else {
        let fb = vec![
            xa_air_rt_st_bname(st),
            xa_air_rt_st_bparams(st),
            reverse(xa_air_rt_st_insts(st)),
            term,
            xa_air_rt_st_battrs(st)
        ];
        xa_air_rt_st_set_blk(st, None, None, None, None, None, cons(fb, xa_air_rt_st_fblks(st)))
    }
}

/// Emits a single-result AIR instruction with attributes, returning ((var . ty) . next-state); the fresh
/// name and the instruction push share one hot-state rebuild (the push is dropped in unreachable code).
pub fn xa_air_rt_emit1_attrs(pfx: Val, ty: Val, op: Val, args: Val, attrs: Val, st: Val) -> Val {
    let r = xa_air_rt_fresh_name_loop(pfx, st[0], st[5]);
    let vn = head(r);
    let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, None, attrs);
    let insts = (if st[6].is_none() { st[1] } else { cons(ins, st[1]) });
    cons(cons(vec![sym("var"), vn], ty), vec![nth(1, r), insts, st[2], st[3], st[4], nth(2, r), st[6]])
}

/// Emits a single-result AIR instruction without extra attributes, returning ((var . ty) . next-state).
pub fn xa_air_rt_emit1(pfx: Val, ty: Val, op: Val, args: Val, st: Val) -> Val {
    xa_air_rt_emit1_attrs(pfx, ty, op, args, None, st)
}

/// Emits a zero-result side-effecting AIR instruction carrying explicit attributes (e.g. memory ordering).
pub fn xa_air_rt_emit0_attrs(op: Val, args: Val, attrs: Val, st: Val) -> Val {
    xa_air_rt_push_inst(xa_air_mk_inst(None, op, args, None, None, attrs), st)
}

/// Emits a zero-result side-effecting AIR instruction (stores, fences, memcpy, void calls).
pub fn xa_air_rt_emit0(op: Val, args: Val, st: Val) -> Val {
    xa_air_rt_emit0_attrs(op, args, None, st)
}

/// Allocates a new lexical slot ID, binding a source variable name to its AIR type and initial operand.
pub fn xa_air_rt_bind_slot(nm: Val, ty: Val, op: Val, st: Val) -> Val {
    let sid = xa_air_rt_st_sid(st);
    let env = xa_sb_put(nm, sid, xa_air_rt_st_env(st));
    let stys = xa_sb_put(sid, ty, xa_air_rt_st_stys(st));
    let svals = xa_sb_put(sid, op, xa_air_rt_st_svals(st));
    let asids = cons(sid, xa_air_rt_st_asids(st));
    xa_air_rt_st_set_vars(st, al_wrap((sid + 1)), env, stys, svals, asids)
}

/// Collects identifier names introduced by a let/let*/let-mv binding list for shadowing analysis.
pub fn xa_air_rt_extract_bindings_names(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        let b = head(bs);
        if (pairp(b) && pairp(tail(b))) {
            let nm = xa_air_ident_str(head(b));
            xa_air_rt_extract_bindings_names(tail(bs), (if stringp(nm) { cons(nm, acc) } else { acc }))
        } else {
            xa_air_rt_extract_bindings_names(tail(bs), acc)
        }
    }
}

/// Masks shadowed local variable names to nil in a scan environment so inner set! forms are ignored.
pub fn xa_air_rt_shadow_env(names: Val, env: Val) -> Val {
    if names.is_none() {
        env
    } else {
        xa_air_rt_shadow_env(tail(names), xa_sb_put(head(names), None, env))
    }
}

/// Worklist-scans a while-loop body for outer slot IDs mutated by set! to determine loop-header SSA params.
pub fn xa_air_rt_scan_mut_loop(wl: Val, sids_rev: Val, seen: Val) -> Val {
    if wl.is_none() {
        reverse(sids_rev)
    } else {
        let item = head(wl);
        let rem = tail(wl);
        let form = head(item);
        let env = tail(item);
        if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))))) {
            xa_air_rt_scan_mut_loop(rem, sids_rev, seen)
        } else {
            let hd = xa_air_rt_kw_str(head(form));
            if (hd == "set!") {
                let nm = xa_air_ident_str(nth(1, form));
                let h = (if stringp(nm) { xa_sb_get(nm, env) } else { None });
                let sid = (if h.is_none() { None } else { tail(h) });
                if ((!sid.is_none()) && (xa_air_rt_in_list_p(sid, seen)).is_none()) {
                    xa_air_rt_scan_mut_loop(rem, cons(sid, sids_rev), cons(sid, seen))
                } else {
                    xa_air_rt_scan_mut_loop(rem, sids_rev, seen)
                }
            } else if ((hd == "let") || (hd == "let*")) {
                let bnames = xa_air_rt_extract_bindings_names(nth(1, form), None);
                let nenv = xa_air_rt_shadow_env(bnames, env);
                let body = tail(tail(form));
                let wl1 = xa_air_rt_push_forms(body, nenv, rem);
                xa_air_rt_scan_mut_loop(wl1, sids_rev, seen)
            } else if (hd == "let-mv") {
                let bnames = xa_air_rt_extract_bindings_names(nth(1, form), None);
                let nenv = xa_air_rt_shadow_env(bnames, env);
                let body = tail(tail(tail(form)));
                let wl1 = xa_air_rt_push_forms(body, nenv, rem);
                xa_air_rt_scan_mut_loop(wl1, sids_rev, seen)
            } else if (hd == "if") {
                let w0 = (if (xa_list_len(form) >= 4) { cons(cons(nth(3, form), env), rem) } else { rem });
                let w1 = (if (xa_list_len(form) >= 3) { cons(cons(nth(2, form), env), w0) } else { w0 });
                xa_air_rt_scan_mut_loop(w1, sids_rev, seen)
            } else if ((hd == "progn") || (hd == "when") || (hd == "unless") || (hd == "while")) {
                let sub = (if (hd == "progn") { tail(form) } else { tail(tail(form)) });
                xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(sub, env, rem), sids_rev, seen)
            } else if (hd == "impl") {
                let wl1 = xa_air_rt_push_impl_bodies(tail(form), env, rem);
                xa_air_rt_scan_mut_loop(wl1, sids_rev, seen)
            } else {
                xa_air_rt_scan_mut_loop(rem, sids_rev, seen)
            }
        }
    }
}

/// Pairs each form with its lexical scan environment and prepends them onto the mutation-scan worklist.
pub fn xa_air_rt_push_forms_acc(xs: Val, env: Val, acc: Val, wl: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(acc, wl)
    } else {
        xa_air_rt_push_forms_acc(tail(xs), env, cons(cons(head(xs), env), acc), wl)
    }
}

/// Enqueues a sequence of AST forms under one scan environment onto the mutation-scan worklist.
pub fn xa_air_rt_push_forms(xs: Val, env: Val, wl: Val) -> Val {
    xa_air_rt_push_forms_acc(xs, env, None, wl)
}

/// Enqueues all target-conditional (impl ...) arm bodies for conservative loop-mutation analysis.
pub fn xa_air_rt_push_impl_bodies(arms: Val, env: Val, wl: Val) -> Val {
    if arms.is_none() {
        wl
    } else {
        let arm = head(arms);
        xa_air_rt_push_impl_bodies(tail(arms), env, (if pairp(arm) { xa_air_rt_push_forms(tail(arm), env, wl) } else { wl }))
    }
}

/// Parses an Alien-S v2 routine parameter list ((name ty) ...) into AIR parameter descriptors.
pub fn xa_air_rt_parse_param_list(pforms: Val, acc: Val) -> Val {
    if pforms.is_none() {
        reverse(acc)
    } else {
        let p = head(pforms);
        if (!(pairp(p) && (xa_list_len(p) == 2))) {
            panic!("{}", "xa-air-rt: routine param must be (name ty)");
        } else {
            let nm = xa_air_ident_str(nth(0, p));
            let ty = xa_air_rt_parse_ty(nth(1, p));
            xa_air_rt_parse_param_list(tail(pforms), cons(vec![nm, ty, None], acc))
        }
    }
}

/// Parses and validates a routine's (-> (ty ...)) return-type list.
pub fn xa_air_rt_parse_ret_list(rforms: Val, acc: Val) -> Val {
    if rforms.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_parse_ret_list(tail(rforms), cons(xa_air_rt_parse_ty(head(rforms)), acc))
    }
}

/// Extracts string label aliases from an (entry ...) routine attribute.
pub fn xa_air_rt_parse_entry_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let s = xa_air_rt_lbl_str(head(xs));
        if stringp(s) {
            xa_air_rt_parse_entry_names(tail(xs), cons(s, acc))
        } else {
            panic!("{}", "xa-air-rt: invalid entry alias name");
        }
    }
}

/// Parses a routine's (attrs ...) clause into normalized AIR attribute strings and (entry ...) pairs.
pub fn xa_air_rt_parse_attrs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let a = head(xs);
        if (symbolp(a) || stringp(a)) {
            xa_air_rt_parse_attrs(tail(xs), cons(xa_air_rt_kw_str(a), acc))
        } else if (pairp(a) && al_truthy(&(xa_air_proper_list_p(a)))) {
            let hd = xa_air_rt_kw_str(head(a));
            if (hd == "entry") {
                xa_air_rt_parse_attrs(tail(xs), cons(cons("entry", xa_air_rt_parse_entry_names(tail(a), None)), acc))
            } else {
                xa_air_rt_parse_attrs(tail(xs), cons(cons(hd, tail(a)), acc))
            }
        } else {
            panic!("{}", "xa-air-rt: invalid routine attr");
        }
    }
}

/// Parses a top-level (routine name params [-> rets] [(attrs ...)] body...) header.
pub fn xa_air_rt_parse_routine_hdr(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) >= 3))) {
        panic!("{}", "xa-air-rt: malformed routine form");
    } else {
        let hd = xa_air_rt_kw_str(nth(0, form));
        let fname = xa_air_rt_lbl_str(nth(1, form));
        let params = xa_air_rt_parse_param_list(nth(2, form), None);
        let tail0 = tail(tail(tail(form)));
        let has_arrow = (pairp(tail0) && (xa_air_rt_kw_str(head(tail0)) == "->"));
        let rets = if al_truthy(&(has_arrow)) {
            {
                let rf = nth(1, tail0);
                if rf.is_none() {
                    None
                } else {
                    xa_air_rt_parse_ret_list(rf, None)
                }
            }
        } else {
            None
        };
        let tail1 = (if al_truthy(&(has_arrow)) { tail(tail(tail0)) } else { tail0 });
        let has_attrs = (pairp(tail1) && (pairp(head(tail1)) && (xa_air_rt_kw_str(head(head(tail1))) == "attrs")));
        let attrs = (if al_truthy(&(has_attrs)) { xa_air_rt_parse_attrs(tail(head(tail1)), None) } else { None });
        let body = (if al_truthy(&(has_attrs)) { tail(tail1) } else { tail1 });
        if ((!(hd == "routine")) || (!stringp(fname))) {
            panic!("{}", "xa-air-rt: expected (routine name ...)");
        } else {
            vec![fname, params, rets, attrs, body]
        }
    }
}

/// Reports whether an external hand-assembled trampoline symbol is a non-GC leaf (read/write only).
pub fn xa_air_rt_nogc_ext_p(fnm: Val) -> Val {
    (
        (fnm == "rt_sha256_blocks_shani") ||
        (
            (fnm == "rt_sha1_blocks_shani") ||
            (
                (fnm == "rt_crc32c_hw") ||
                (
                    (fnm == "rt_x64_detect_avx2_fma") ||
                    (
                        (fnm == "rt_x64_detect_avx512vl_dq") ||
                        (
                            (fnm == "rt_x64_detect_sse41") ||
                            (
                                (fnm == "rt_x64_detect_sha_ni") ||
                                (
                                    (fnm == "rt_aead_hw_probe") ||
                                    (
                                        (fnm == "rt_aead_aes128_ecb_hw") ||
                                        (
                                            (fnm == "rt_aead_aes_ecb_hw") ||
                                            (
                                                (fnm == "rt_aead_aes128_cbcmac_hw") ||
                                                (
                                                    (fnm == "rt_aead_aes128_ctr_hw") ||
                                                    (
                                                        (fnm == "rt_aead_aes128_gcm_hw") ||
                                                        (
                                                            (fnm == "rt_aead_aes256_gcm_hw") ||
                                                            (
                                                                (fnm == "rt_aead_chacha20_avx2") ||
                                                                (
                                                                    (fnm == "rt_aead_chacha20_avx512") ||
                                                                    (
                                                                        (fnm == "rt_aead_aes256_gcm_siv_hw") ||
                                                                        (
                                                                            (fnm == "rt_argon2_fill_block_avx512") ||
                                                                            (
                                                                                (fnm == "rt_argon2_fill_block_avx2") ||
                                                                                (
                                                                                    (fnm == "rt_sha512_hw_probe") ||
                                                                                    (
                                                                                        (fnm == "rt_sha512_blocks_hw") ||
                                                                                        (
                                                                                            (fnm == "rt_sha512_blocks_avx512") ||
                                                                                            (
                                                                                                (fnm == "rt_pqc_hw_probe") ||
                                                                                                (
                                                                                                    (fnm == "rt_keccak4x_hw") ||
                                                                                                    (
                                                                                                        (fnm == "rt_keccak1x_hw") ||
                                                                                                        (
                                                                                                            (fnm == "rt_keccak1x_avx512") ||
                                                                                                            (
                                                                                                                (fnm == "rt_keccak1x_absorb_avx512") ||
                                                                                                                (
                                                                                                                    (fnm == "rt_pqmul_avx2") ||
                                                                                                                    (
                                                                                                                        (fnm == "rt_ntt_avx2") ||
                                                                                                                        (
                                                                                                                            (fnm == "rt_ecc_hw_probe") ||
                                                                                                                            (
                                                                                                                                (fnm == "rt_fe25519_mul_hw") ||
                                                                                                                                (
                                                                                                                                    (fnm == "rt_fe25519_sq_hw") ||
                                                                                                                                    (
                                                                                                                                        (fnm == "rt_p256_mont_mul_hw") ||
                                                                                                                                        (
                                                                                                                                            (fnm == "rt_p256_mont_sq_hw") ||
                                                                                                                                            (
                                                                                                                                                (fnm == "rt_fe25519_add_hw") ||
                                                                                                                                                (
                                                                                                                                                    (fnm == "rt_fe25519_sub_hw") ||
                                                                                                                                                    (
                                                                                                                                                        (fnm == "rt_p256_add_hw") ||
                                                                                                                                                        (
                                                                                                                                                            (fnm == "rt_p256_sub_hw") ||
                                                                                                                                                            (
                                                                                                                                                                (fnm == "rt_p256_dbl_hw") ||
                                                                                                                                                                (
                                                                                                                                                                    (fnm == "rt_p256_madd_hw") ||
                                                                                                                                                                    (
                                                                                                                                                                        (fnm == "rt_fe25519_ed_dbl_hw") ||
                                                                                                                                                                        (
                                                                                                                                                                            (fnm == "rt_fe25519_ed_add_hw") ||
                                                                                                                                                                            (
                                                                                                                                                                                (fnm == "rt_ecc_lookup_hw") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (fnm == "rt_p384_mont_mul_hw") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (fnm == "rt_p384_mont_sq_hw") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (fnm == "rt_p384_add_hw") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (fnm == "rt_p384_sub_hw") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (fnm == "rt_p384_lookup_hw") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (fnm == "rt_modexp_hw_probe") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (fnm == "rt_mont_mul_hw") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (fnm == "rt_mont_sqr_hw") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (fnm == "rt_mont_gather_hw") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (fnm == "rt_mont_rmodn_hw") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (fnm == "rt_ffi_bmi2_probe") ||
                                                                                                                                                                                                                            ((fnm == "rt_ffi_leb128_dec_bmi2") || (fnm == "rt_ffi_leb128_enc_bmi2"))
                                                                                                                                                                                                                        )
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                )
                                                                                                                                                                                                            )
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Seeds the routine signature map with return types for hand-assembled trampolines and GC/allocator entries.
pub fn xa_air_rt_default_sigs() -> Val {
    let m = HashMap::new();
    let m_2 = xa_sb_put("rt_gc_entry", None, m);
    let m_3 = xa_sb_put("rt_alloc", vec!["i64"], m_2);
    let m_4 = xa_sb_put("rt_alloc_slow", vec!["i64"], m_3);
    let m_5 = xa_sb_put("rt_call_clo", vec!["val"], m_4);
    let m_6 = xa_sb_put("rt_call_clo_vec", vec!["val"], m_5);
    let m_7 = xa_sb_put("rt_clone_thread", vec!["i64"], m_6);
    let m_8 = xa_sb_put("rt_jit_invoke_tramp", vec!["val"], m_7);
    let m_9 = xa_sb_put("rt_sb_longjmp", None, m_8);
    let m_10 = xa_sb_put("rt_sha256_blocks_shani", None, m_9);
    let m_11 = xa_sb_put("rt_sha1_blocks_shani", None, m_10);
    let m_12 = xa_sb_put("rt_crc32c_hw", vec!["i64"], m_11);
    let m_13 = xa_sb_put("rt_x64_detect_avx2_fma", None, m_12);
    let m_14 = xa_sb_put("rt_x64_detect_avx512vl_dq", None, m_13);
    let m_15 = xa_sb_put("rt_x64_detect_sse41", None, m_14);
    let m_16 = xa_sb_put("rt_x64_detect_sha_ni", None, m_15);
    let m_17 = xa_sb_put("rt_aead_hw_probe", vec!["i64"], m_16);
    let m_18 = xa_sb_put("rt_aead_aes128_ecb_hw", vec!["i64"], m_17);
    let m_19 = xa_sb_put("rt_aead_aes_ecb_hw", vec!["i64"], m_18);
    let m_20 = xa_sb_put("rt_aead_aes128_cbcmac_hw", vec!["i64"], m_19);
    let m_21 = xa_sb_put("rt_aead_aes128_ctr_hw", vec!["i64"], m_20);
    let m_22 = xa_sb_put("rt_aead_aes128_gcm_hw", vec!["i64"], m_21);
    let m_23 = xa_sb_put("rt_aead_aes256_gcm_hw", vec!["i64"], m_22);
    let m_24 = xa_sb_put("rt_aead_chacha20_avx2", vec!["i64"], m_23);
    let m_25 = xa_sb_put("rt_aead_chacha20_avx512", vec!["i64"], m_24);
    let m_26 = xa_sb_put("rt_aead_aes256_gcm_siv_hw", vec!["i64"], m_25);
    let m_27 = xa_sb_put("rt_argon2_fill_block_avx512", vec!["i64"], m_26);
    let m_28 = xa_sb_put("rt_argon2_fill_block_avx2", vec!["i64"], m_27);
    let m_29 = xa_sb_put("rt_sha512_hw_probe", vec!["i64"], m_28);
    let m_30 = xa_sb_put("rt_wasm_memory_size", vec!["i64"], m_29);
    let m_31 = xa_sb_put("rt_sha512_blocks_hw", vec!["i64"], m_30);
    let m_32 = xa_sb_put("rt_sha512_blocks_avx512", vec!["i64"], m_31);
    let m_33 = xa_sb_put("rt_pqc_hw_probe", vec!["i64"], m_32);
    let m_34 = xa_sb_put("rt_keccak4x_hw", vec!["i64"], m_33);
    let m_35 = xa_sb_put("rt_keccak1x_hw", vec!["i64"], m_34);
    let m_36 = xa_sb_put("rt_keccak1x_avx512", vec!["i64"], m_35);
    let m_37 = xa_sb_put("rt_keccak1x_absorb_avx512", vec!["i64"], m_36);
    let m_38 = xa_sb_put("rt_pqmul_avx2", vec!["i64"], m_37);
    let m_39 = xa_sb_put("rt_ntt_avx2", vec!["i64"], m_38);
    let m_40 = xa_sb_put("rt_ecc_hw_probe", vec!["i64"], m_39);
    let m_41 = xa_sb_put("rt_fe25519_mul_hw", vec!["i64"], m_40);
    let m_42 = xa_sb_put("rt_fe25519_sq_hw", vec!["i64"], m_41);
    let m_43 = xa_sb_put("rt_p256_mont_mul_hw", vec!["i64"], m_42);
    let m_44 = xa_sb_put("rt_p256_mont_sq_hw", vec!["i64"], m_43);
    let m_45 = xa_sb_put("rt_fe25519_add_hw", vec!["i64"], m_44);
    let m_46 = xa_sb_put("rt_fe25519_sub_hw", vec!["i64"], m_45);
    let m_47 = xa_sb_put("rt_p256_add_hw", vec!["i64"], m_46);
    let m_48 = xa_sb_put("rt_p256_sub_hw", vec!["i64"], m_47);
    let m_49 = xa_sb_put("rt_p256_dbl_hw", vec!["i64"], m_48);
    let m_50 = xa_sb_put("rt_p256_madd_hw", vec!["i64"], m_49);
    let m_51 = xa_sb_put("rt_fe25519_ed_dbl_hw", vec!["i64"], m_50);
    let m_52 = xa_sb_put("rt_fe25519_ed_add_hw", vec!["i64"], m_51);
    let m_53 = xa_sb_put("rt_ecc_lookup_hw", vec!["i64"], m_52);
    let m_54 = xa_sb_put("rt_p384_mont_mul_hw", vec!["i64"], m_53);
    let m_55 = xa_sb_put("rt_p384_mont_sq_hw", vec!["i64"], m_54);
    let m_56 = xa_sb_put("rt_p384_add_hw", vec!["i64"], m_55);
    let m_57 = xa_sb_put("rt_p384_sub_hw", vec!["i64"], m_56);
    let m_58 = xa_sb_put("rt_p384_lookup_hw", vec!["i64"], m_57);
    let m_59 = xa_sb_put("rt_modexp_hw_probe", vec!["i64"], m_58);
    let m_60 = xa_sb_put("rt_mont_mul_hw", vec!["i64"], m_59);
    let m_61 = xa_sb_put("rt_mont_sqr_hw", vec!["i64"], m_60);
    let m_62 = xa_sb_put("rt_mont_gather_hw", vec!["i64"], m_61);
    let m_63 = xa_sb_put("rt_mont_rmodn_hw", vec!["i64"], m_62);
    let m_64 = xa_sb_put("rt_ffi_bmi2_probe", vec!["i64"], m_63);
    let m_65 = xa_sb_put("rt_ffi_leb128_dec_bmi2", vec!["val"], m_64);
    let m_66 = xa_sb_put("rt_ffi_leb128_enc_bmi2", vec!["val"], m_65);
    let m_67 = xa_sb_put("rt_b_xa_try", vec!["val"], m_66);
    let m_68 = xa_sb_put("rt_unwind_return", None, m_67);
    let m_69 = xa_sb_put("rt_lib_run_init_on_tc", vec!["i64"], m_68);
    let m_70 = xa_sb_put("rt_restore_heap_regs", None, m_69);
    let m_71 = xa_sb_put("xa_init_program", None, m_70);
    m_71
}

/// Pre-scans module forms to collect every routine's declared return-type list before lowering calls.
pub fn xa_air_rt_scan_mod_sigs(forms: Val, sigs: Val) -> Val {
    if forms.is_none() {
        sigs
    } else {
        let f = head(forms);
        if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "routine")) {
            let hdr = xa_air_rt_parse_routine_hdr(f);
            xa_air_rt_scan_mod_sigs(tail(forms), xa_sb_put(nth(0, hdr), nth(2, hdr), sigs))
        } else {
            xa_air_rt_scan_mod_sigs(tail(forms), sigs)
        }
    }
}

/// Maps an Alien-S v2 integer/bitwise binary operator keyword to its AIR-L opcode.
pub fn xa_air_rt_bin_alu_op(hd: Val) -> Val {
    if (hd == "+") {
        "l.add"
    } else if (hd == "-") {
        "l.sub"
    } else if (hd == "*") {
        "l.mul"
    } else if (hd == "sdiv") {
        "l.sdiv"
    } else if (hd == "srem") {
        "l.srem"
    } else if (hd == "udiv") {
        "l.udiv"
    } else if (hd == "urem") {
        "l.urem"
    } else if (hd == "and") {
        "l.and"
    } else if (hd == "or") {
        "l.or"
    } else if (hd == "xor") {
        "l.xor"
    } else if (hd == "shl") {
        "l.shl"
    } else if (hd == "shr") {
        "l.shr"
    } else if (hd == "sar") {
        "l.sar"
    } else {
        None
    }
}

/// Maps an Alien-S v2 signed or unsigned integer comparison keyword to its AIR-L opcode.
pub fn xa_air_rt_cmp_op(hd: Val) -> Val {
    if (hd == "==") {
        "l.eq"
    } else if (hd == "!=") {
        "l.ne"
    } else if (hd == "<") {
        "l.lt"
    } else if (hd == "<=") {
        "l.le"
    } else if (hd == ">") {
        "l.gt"
    } else if (hd == ">=") {
        "l.ge"
    } else if (hd == "u<") {
        "l.ult"
    } else if (hd == "u<=") {
        "l.ule"
    } else if (hd == "u>") {
        "l.ugt"
    } else if (hd == "u>=") {
        "l.uge"
    } else {
        None
    }
}

/// Maps an Alien-S v2 f64 or f32 binary arithmetic keyword to its (AIR-L-opcode result-type) pair.
pub fn xa_air_rt_fbin_op(hd: Val) -> Val {
    if (hd == "fadd") {
        vec!["l.fadd", "f64"]
    } else if (hd == "fsub") {
        vec!["l.fsub", "f64"]
    } else if (hd == "fmul") {
        vec!["l.fmul", "f64"]
    } else if (hd == "fdiv") {
        vec!["l.fdiv", "f64"]
    } else if (hd == "f32-add") {
        vec!["l.fadd", "f32"]
    } else if (hd == "f32-sub") {
        vec!["l.fsub", "f32"]
    } else if (hd == "f32-mul") {
        vec!["l.fmul", "f32"]
    } else if (hd == "f32-div") {
        vec!["l.fdiv", "f32"]
    } else {
        None
    }
}

/// Maps an Alien-S v2 floating-point comparison keyword to its AIR l.fcmp predicate symbol.
pub fn xa_air_rt_fcmp_op(hd: Val) -> Val {
    if (hd == "f==") {
        "oeq"
    } else if (hd == "f!=") {
        "une"
    } else if (hd == "f<") {
        "olt"
    } else if (hd == "f<=") {
        "ole"
    } else if (hd == "f>") {
        "ogt"
    } else if (hd == "f>=") {
        "oge"
    } else if (hd == "f-ord") {
        "ord"
    } else {
        None
    }
}

/// Resolves an ISA string, canonical target triple, or target descriptor to its ordered (impl ...) fallback chain.
/// Legacy ISA strings ("x86-64", "aarch64") prepend "static" so zero-libc --out-elf builds emit zero external C calls.
pub fn xa_air_rt_target_chain(target: Val) -> Val {
    if (pairp(target) && (xa_list_len(target) >= 8)) {
        xa_tgt_impl_chain(target)
    } else if (target == "x86-64") {
        vec!["static", "x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"]
    } else if (target == "aarch64") {
        vec!["static", "aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"]
    } else if stringp(target) {
        let td = xa_tgt_lookup(target);
        if (!td.is_none()) {
            xa_tgt_impl_chain(td)
        } else {
            vec![target, "portable"]
        }
    } else {
        vec!["portable"]
    }
}

/// Reports whether a target string or descriptor belongs to the Apple (Darwin/iOS) target family.
pub fn xa_air_rt_target_apple_p(target: Val) -> Val {
    (!((xa_air_rt_in_list_p("apple", xa_air_rt_target_chain(target))).is_none()))
}

/// Reports whether a target string or descriptor belongs to the Windows target family.
pub fn xa_air_rt_target_windows_p(target: Val) -> Val {
    (!((xa_air_rt_in_list_p("windows", xa_air_rt_target_chain(target))).is_none()))
}

/// Reports whether a target lowers Linux (sys ...) forms through PAL bridge routines (Apple or Windows).
pub fn xa_air_rt_target_pal_sys_p(target: Val) -> Val {
    al_or(xa_air_rt_target_apple_p(target), || xa_air_rt_target_windows_p(target))
}

/// Maps a Linux syscall name to its PAL compatibility bridge routine when lowering for Apple or Windows.
pub fn xa_air_rt_sys_pal_name(sname: Val) -> Val {
    if (sname == "mmap") {
        "rt_pal_sys_mmap"
    } else if (sname == "munmap") {
        "rt_pal_munmap"
    } else if (sname == "mprotect") {
        "rt_pal_mprotect"
    } else if (sname == "madvise") {
        "rt_pal_madvise"
    } else if (sname == "close") {
        "rt_pal_close"
    } else if (sname == "read") {
        "rt_pal_read"
    } else if (sname == "write") {
        "rt_pal_write"
    } else if (sname == "openat") {
        "rt_pal_sys_openat"
    } else if (sname == "exit_group") {
        "rt_pal_exit"
    } else if (sname == "sched_yield") {
        "rt_pal_sched_yield"
    } else if (sname == "gettid") {
        "rt_pal_tid"
    } else if (sname == "getrandom") {
        "rt_pal_sys_getrandom"
    } else if (sname == "clock_gettime") {
        "rt_pal_sys_clock_gettime"
    } else if (sname == "nanosleep") {
        "rt_pal_sys_nanosleep"
    } else if (sname == "futex") {
        "rt_pal_sys_futex"
    } else if (sname == "fcntl") {
        "rt_pal_sys_fcntl"
    } else if (sname == "socket") {
        "rt_pal_socket"
    } else if (sname == "bind") {
        "rt_pal_bind"
    } else if (sname == "listen") {
        "rt_pal_listen"
    } else if (sname == "accept4") {
        "rt_pal_sys_accept4"
    } else if (sname == "connect") {
        "rt_pal_connect"
    } else if (sname == "sendto") {
        "rt_pal_sendto"
    } else if (sname == "recvfrom") {
        "rt_pal_recvfrom"
    } else if (sname == "setsockopt") {
        "rt_pal_setsockopt"
    } else if (sname == "shutdown") {
        "rt_pal_shutdown"
    } else if (sname == "ppoll") {
        "rt_pal_sys_ppoll"
    } else if (sname == "pipe2") {
        "rt_pal_sys_pipe2"
    } else if (sname == "mkdirat") {
        "rt_pal_sys_mkdirat"
    } else if (sname == "unlinkat") {
        "rt_pal_sys_unlinkat"
    } else if (sname == "renameat") {
        "rt_pal_sys_renameat"
    } else if (sname == "readlinkat") {
        "rt_pal_sys_readlinkat"
    } else if (sname == "getcwd") {
        "rt_pal_getcwd"
    } else if (sname == "fchmod") {
        "rt_pal_sys_fchmod"
    } else if (sname == "fchmodat") {
        "rt_pal_sys_fchmodat"
    } else if (sname == "wait4") {
        "rt_pal_sys_wait4"
    } else if (sname == "kill") {
        "rt_pal_sys_kill"
    } else if (sname == "dup3") {
        "rt_pal_sys_dup3"
    } else if (sname == "ioctl") {
        "rt_pal_sys_ioctl"
    } else if (sname == "rt_sigaction") {
        "rt_pal_sys_sigaction"
    } else if (sname == "prlimit64") {
        "rt_pal_sys_prlimit64"
    } else if (sname == "getrlimit") {
        "rt_pal_sys_getrlimit"
    } else if (sname == "prctl") {
        "rt_pal_sys_enosys5"
    } else if (sname == "seccomp") {
        "rt_pal_sys_enosys3"
    } else if (sname == "close_range") {
        "rt_pal_sys_enosys3"
    } else if (sname == "clone") {
        "rt_pal_sys_enosys5"
    } else if (sname == "execve") {
        "rt_pal_sys_enosys3"
    } else if (sname == "statx") {
        "rt_pal_sys_statx"
    } else if (sname == "newfstatat") {
        "rt_pal_sys_fstatat"
    } else if (sname == "getdents64") {
        "rt_pal_sys_enosys3"
    } else if (sname == "pread64") {
        "rt_pal_sys_enosys4"
    } else if (sname == "pwrite64") {
        "rt_pal_sys_enosys4"
    } else if (sname == "fdatasync") {
        "rt_pal_sys_enosys1"
    } else if (sname == "ftruncate") {
        "rt_pal_sys_enosys2"
    } else if (sname == "fallocate") {
        "rt_pal_sys_enosys4"
    } else if (sname == "fsync") {
        "rt_pal_sys_enosys1"
    } else if (sname == "flock") {
        "rt_pal_sys_enosys2"
    } else if (sname == "io_uring_setup") {
        "rt_pal_sys_enosys2"
    } else if (sname == "io_uring_enter") {
        "rt_pal_sys_enosys6"
    } else {
        "rt_pal_sys_enosys0"
    }
}

/// Compatibility alias mapping a Linux syscall name to its PAL bridge routine on Apple or Windows targets.
pub fn xa_air_rt_apple_sys_pal_name(sname: Val) -> Val {
    xa_air_rt_sys_pal_name(sname)
}

/// Searches (impl ...) arms for the exact key string and returns its body list or nil.
pub fn xa_air_rt_find_impl_arm(arms: Val, key: Val) -> Val {
    if arms.is_none() {
        None
    } else {
        let a = head(arms);
        let k = (if pairp(a) { xa_air_rt_kw_str(head(a)) } else { None });
        if (k == key) {
            tail(a)
        } else {
            xa_air_rt_find_impl_arm(tail(arms), key)
        }
    }
}

/// Walks an ordered target-chain list, returning the first matching (impl ...) arm body or nil.
pub fn xa_air_rt_pick_impl_chain(arms: Val, chain: Val) -> Val {
    if chain.is_none() {
        None
    } else {
        let hit = xa_air_rt_find_impl_arm(arms, head(chain));
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_rt_pick_impl_chain(arms, tail(chain))
        }
    }
}

/// Selects the highest-priority matching target arm from an (impl ...) form using the target's impl-chain.
pub fn xa_air_rt_pick_impl(arms: Val, target: Val) -> Val {
    xa_air_rt_pick_impl_chain(arms, xa_air_rt_target_chain(target))
}

/// Snapshots the current SSA operand for each listed slot ID to form branch/jump block arguments.
pub fn xa_air_rt_sids_ops(sids: Val, svals: Val, acc: Val) -> Val {
    if sids.is_none() {
        reverse(acc)
    } else {
        let sid = head(sids);
        let h = xa_sb_get(sid, svals);
        xa_air_rt_sids_ops(tail(sids), svals, cons((if h.is_none() { vec![sym("imm-i"), 0] } else { tail(h) }), acc))
    }
}

/// Finds active slot IDs whose SSA operands differ between two branches and therefore need join parameters.
pub fn xa_air_rt_diff_sids_loop(sids: Val, v1: Val, v2: Val, acc: Val) -> Val {
    if sids.is_none() {
        reverse(acc)
    } else {
        let sid = head(sids);
        let h1 = xa_sb_get(sid, v1);
        let h2 = xa_sb_get(sid, v2);
        let o1 = (if h1.is_none() { None } else { tail(h1) });
        let o2 = (if h2.is_none() { None } else { tail(h2) });
        xa_air_rt_diff_sids_loop(tail(sids), v1, v2, (if (o1 == o2) { acc } else { cons(sid, acc) }))
    }
}

/// Creates fresh SSA block parameters for mutated slots and returns the updated slot-to-operand map.
pub fn xa_air_rt_mk_blk_params(sids: Val, pfx: Val, stys: Val, st: Val, params_acc: Val, vals_map: Val) -> Val {
    if sids.is_none() {
        vec![reverse(params_acc), vals_map, st]
    } else {
        let sid = head(sids);
        let ty = tail(xa_sb_get(sid, stys));
        let vr = xa_air_rt_fresh_val(pfx, st);
        let vn = head(vr);
        let st1 = tail(vr);
        xa_air_rt_mk_blk_params(tail(sids), pfx, stys, st1, cons(vec![vn, ty, None], params_acc), xa_sb_put(sid, vec![sym("var"), vn], vals_map))
    }
}

/// Backpatches a branch's placeholder "__pending__" jump terminator once the join block and phi args are known.
pub fn xa_air_rt_patch_last_jump(fblks: Val, target_bid: Val, jblk_name: Val, args: Val) -> Val {
    xa_air_rt_patch_fblks_loop(fblks, target_bid, jblk_name, args, None)
}

/// Searches closed blocks for a specific predecessor block and replaces its terminator with a finalized jump.
pub fn xa_air_rt_patch_fblks_loop(fblks: Val, target_bname: Val, jblk_name: Val, args: Val, acc: Val) -> Val {
    if fblks.is_none() {
        reverse(acc)
    } else {
        let fb = head(fblks);
        if (nth(0, fb) == target_bname) {
            let nfb = vec![
                nth(0, fb),
                nth(1, fb),
                nth(2, fb),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jblk_name, args]], None, None),
                nth(4, fb)
            ];
            xa_rev_prepend(acc, cons(nfb, tail(fblks)))
        } else {
            xa_air_rt_patch_fblks_loop(tail(fblks), target_bname, jblk_name, args, cons(fb, acc))
        }
    }
}

/// Closes the current open block with an unconditional jump carrying block arguments.
pub fn xa_air_rt_close_with_jump(bname: Val, args: Val, st: Val) -> Val {
    xa_air_rt_close_blk(xa_air_mk_term("jump", vec![vec![sym("blk-ref"), bname, args]], None, None), st)
}

/// Distinguishes integer literals from f64 constants during condition and memory-address folding.
pub fn xa_air_rt_int_lit_p(x: Val) -> Val {
    (numberp(x) && (!f64p(x)))
}

/// Detects statically true integer `==`/`!=` literal comparisons so `while` and `step-cond` can elide dead tests.
pub fn xa_air_rt_const_true_p(form: Val) -> Val {
    if (pairp(form) &&
        al_truthy(&(xa_air_proper_list_p(form))) &&
        (xa_list_len(form) == 3) &&
        al_truthy(&(xa_air_rt_int_lit_p(nth(1, form)))) &&
        al_truthy(&(xa_air_rt_int_lit_p(nth(2, form))))) {
        let hd = xa_air_rt_kw_str(head(form));
        (
            ((hd == "==") && (nth(1, form) == nth(2, form))) ||
            ((hd == "!=") && (!(nth(1, form) == nth(2, form))))
        )
    } else {
        None
    }
}

/// Recognizes expressions guaranteed to yield an AIR `b1` value for direct short-circuit branching and `select`-to-`zext` lowering.
pub fn xa_air_rt_b1_expr_p(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))))) {
        None
    } else {
        let hd = xa_air_rt_kw_str(head(form));
        if (!xa_air_rt_cmp_op(hd).is_none()) {
            true
        } else if (!xa_air_rt_fcmp_op(hd).is_none()) {
            true
        } else if (hd == "not") {
            true
        } else if ((hd == "and") || (hd == "or")) {
            if tail(form).is_none() {
                true
            } else {
                xa_air_rt_b1_expr_p(nth(1, form))
            }
        } else {
            None
        }
    }
}

/// Scans a loop body worklist (skipping nested `while`s and picking the active `impl` branch) to detect
/// whether any `break` exits the enclosing loop.
pub fn xa_air_rt_scan_break_loop(wl: Val, target: Val) -> Val {
    if wl.is_none() {
        None
    } else {
        let f = head(wl);
        let rest = tail(wl);
        if (!(pairp(f) && al_truthy(&(xa_air_proper_list_p(f))))) {
            xa_air_rt_scan_break_loop(rest, target)
        } else {
            let hd = xa_air_rt_kw_str(head(f));
            if (hd == "break") {
                true
            } else if (hd == "while") {
                xa_air_rt_scan_break_loop(rest, target)
            } else if (hd == "progn") {
                xa_air_rt_scan_break_loop(xa_append_fast(tail(f), rest), target)
            } else if ((hd == "let") || (hd == "let*")) {
                xa_air_rt_scan_break_loop(xa_append_fast(tail(tail(f)), rest), target)
            } else if (hd == "let-mv") {
                xa_air_rt_scan_break_loop(xa_append_fast(tail(tail(tail(f))), rest), target)
            } else if (hd == "if") {
                let wl1 = (if (xa_list_len(f) >= 4) { cons(nth(3, f), rest) } else { rest });
                xa_air_rt_scan_break_loop(cons(nth(2, f), wl1), target)
            } else if ((hd == "when") || (hd == "unless")) {
                xa_air_rt_scan_break_loop(xa_append_fast(tail(tail(f)), rest), target)
            } else if (hd == "impl") {
                let br = xa_air_rt_pick_impl(tail(f), target);
                if br.is_none() {
                    xa_air_rt_scan_break_loop(rest, target)
                } else {
                    xa_air_rt_scan_break_loop(xa_append_fast(br, rest), target)
                }
            } else {
                xa_air_rt_scan_break_loop(rest, target)
            }
        }
    }
}

/// Guards folded memory displacements within +/-1 MiB so combined offsets stay safely within native addressing-mode limits.
pub fn xa_air_rt_disp_ok_p(d: Val) -> Val {
    ((d >= -1048576) && (d <= 1048576))
}

/// Peels constant integer offsets out of nested `+`/`-` chains into a `(residual . disp)` pair whenever
/// the accumulated displacement stays in range.
pub fn xa_air_rt_peel_i64_const(expr: Val, acc: Val) -> Val {
    if (pairp(expr) && al_truthy(&(xa_air_proper_list_p(expr))) && (xa_list_len(expr) == 3)) {
        let hd = xa_air_rt_kw_str(head(expr));
        let a = nth(1, expr);
        let b = nth(2, expr);
        if ((hd == "+") &&
            al_truthy(&(xa_air_rt_int_lit_p(b))) &&
            al_truthy(&(xa_air_rt_disp_ok_p((acc + b))))) {
            xa_air_rt_peel_i64_const(a, (acc + b))
        } else if ((hd == "+") &&
            al_truthy(&(xa_air_rt_int_lit_p(a))) &&
            al_truthy(&(xa_air_rt_disp_ok_p((acc + a))))) {
            xa_air_rt_peel_i64_const(b, (acc + a))
        } else if ((hd == "-") &&
            al_truthy(&(xa_air_rt_int_lit_p(b))) &&
            al_truthy(&(xa_air_rt_disp_ok_p((acc - b))))) {
            xa_air_rt_peel_i64_const(a, (acc - b))
        } else {
            cons(expr, acc)
        }
    } else {
        cons(expr, acc)
    }
}

/// Extracts a constant byte displacement from `i64->ptr` (canceling `val->i64` round-trips) or constant `ptr+`
/// bases, returning `(base . disp)`.
pub fn xa_air_rt_peel_base(base_form: Val) -> Val {
    if (pairp(base_form) && al_truthy(&(xa_air_proper_list_p(base_form)))) {
        let hd = xa_air_rt_kw_str(head(base_form));
        let n = xa_list_len(base_form);
        if ((hd == "i64->ptr") && (n == 2)) {
            let pr = xa_air_rt_peel_i64_const(nth(1, base_form), 0);
            let e0 = head(pr);
            let k0 = tail(pr);
            if (pairp(e0) &&
                al_truthy(&(xa_air_proper_list_p(e0))) &&
                (xa_list_len(e0) == 2) &&
                (xa_air_rt_kw_str(head(e0)) == "val->i64")) {
                cons(nth(1, e0), k0)
            } else if (k0 == 0) {
                cons(base_form, 0)
            } else {
                cons(vec![sym("i64->ptr"), e0], k0)
            }
        } else if ((hd == "ptr+") &&
            (n == 3) &&
            al_truthy(&(xa_air_rt_int_lit_p(nth(2, base_form)))) &&
            al_truthy(&(xa_air_rt_disp_ok_p(nth(2, base_form))))) {
            cons(nth(1, base_form), nth(2, base_form))
        } else {
            cons(base_form, 0)
        }
    } else {
        cons(base_form, 0)
    }
}

/// Matches scaled-index expressions (`*` by scale, or `shl` by 2/3 for scale 4/8) and returns the unscaled
/// index expression or `nil` for SIB folding.
pub fn xa_air_rt_match_scaled(expr: Val, scale: Val) -> Val {
    if (pairp(expr) && al_truthy(&(xa_air_proper_list_p(expr))) && (xa_list_len(expr) == 3)) {
        let hd = xa_air_rt_kw_str(head(expr));
        let a = nth(1, expr);
        let b = nth(2, expr);
        if ((hd == "*") && al_truthy(&(xa_air_rt_int_lit_p(b))) && (b == scale)) {
            a
        } else if ((hd == "*") && al_truthy(&(xa_air_rt_int_lit_p(a))) && (a == scale)) {
            b
        } else if ((hd == "shl") && (scale == 8) && al_truthy(&(xa_air_rt_int_lit_p(b))) && (b == 3)) {
            a
        } else if ((hd == "shl") && (scale == 4) && al_truthy(&(xa_air_rt_int_lit_p(b))) && (b == 2)) {
            a
        } else {
            None
        }
    } else {
        None
    }
}

/// Maps an AIR memory element type to its native SIB index scale (8, 4, 1) or 0 when indexed addressing is unsupported.
pub fn xa_air_rt_native_sib_scale(mty: Val) -> Val {
    if ((mty == "i64") || (mty == "val") || (mty == "ptr")) {
        8
    } else if (mty == "i32") {
        4
    } else if (mty == "i8") {
        1
    } else {
        0
    }
}

/// Returns either (list 'load base-form off-form) or (list 'loadx base-form idx-form scale disp)
pub fn xa_air_rt_fold_mem(mty: Val, base_form: Val, off_form: Val) -> Val {
    let bp = xa_air_rt_peel_base(base_form);
    let b0 = head(bp);
    let k0 = tail(bp);
    let op = xa_air_rt_peel_i64_const(off_form, 0);
    let o0 = head(op);
    let k1 = tail(op);
    let tot = (k0 + k1);
    let sc = xa_air_rt_native_sib_scale(mty);
    if (al_truthy(&(xa_air_rt_int_lit_p(o0))) && al_truthy(&(xa_air_rt_disp_ok_p((o0 + tot))))) {
        let cdisp = (o0 + tot);
        if ((sc > 0) &&
            pairp(b0) &&
            al_truthy(&(xa_air_proper_list_p(b0))) &&
            (xa_list_len(b0) == 2) &&
            (xa_air_rt_kw_str(head(b0)) == "i64->ptr") &&
            pairp(nth(1, b0)) &&
            al_truthy(&(xa_air_proper_list_p(nth(1, b0)))) &&
            (xa_list_len(nth(1, b0)) == 3) &&
            (xa_air_rt_kw_str(head(nth(1, b0))) == "+")) {
            let a1 = nth(1, nth(1, b0));
            let a2 = nth(2, nth(1, b0));
            let idx2 = (if (sc == 1) { a2 } else { xa_air_rt_match_scaled(a2, sc) });
            let idx1 = (if (!idx2.is_none()) { None } else { (if (sc == 1) { None } else { xa_air_rt_match_scaled(a1, sc) }) });
            if (!idx2.is_none()) {
                let bp2 = xa_air_rt_peel_base(vec![sym("i64->ptr"), a1]);
                if al_truthy(&(xa_air_rt_disp_ok_p((cdisp + tail(bp2))))) {
                    vec![sym("loadx"), head(bp2), idx2, sc, (cdisp + tail(bp2))]
                } else {
                    vec![sym("load"), b0, cdisp]
                }
            } else if ((!idx1.is_none()) && symbolp(a2)) {
                let bp2 = xa_air_rt_peel_base(vec![sym("i64->ptr"), a2]);
                if al_truthy(&(xa_air_rt_disp_ok_p((cdisp + tail(bp2))))) {
                    vec![sym("loadx"), head(bp2), idx1, sc, (cdisp + tail(bp2))]
                } else {
                    vec![sym("load"), b0, cdisp]
                }
            } else {
                vec![sym("load"), b0, cdisp]
            }
        } else {
            vec![sym("load"), b0, cdisp]
        }
    } else if ((sc > 1) && al_truthy(&(xa_air_rt_disp_ok_p(tot)))) {
        let idx = xa_air_rt_match_scaled(o0, sc);
        if (!idx.is_none()) {
            vec![sym("loadx"), b0, idx, sc, tot]
        } else if (k0 == 0) {
            vec![sym("load"), b0, off_form]
        } else {
            vec![sym("load"), b0, vec![sym("+"), off_form, k0]]
        }
    } else if ((sc == 1) && al_truthy(&(xa_air_rt_disp_ok_p(tot)))) {
        vec![sym("loadx"), b0, o0, 1, tot]
    } else {
        if (k0 == 0) {
            vec![sym("load"), b0, off_form]
        } else {
            vec![sym("load"), base_form, off_form]
        }
    }
}

/// Lowers boolean conditions directly into CFG branches (inverting `not`, short-circuiting `b1` `and`/`or`,
/// and eliding constant-true tests) before falling back to value evaluation.
pub fn xa_air_rt_step_cond(cond_e: Val, tb: Val, targs: Val, fb: Val, fargs: Val, kstk: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_rt_const_true_p(cond_e))) {
        xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(tb, targs, st))
    } else if (pairp(cond_e) && al_truthy(&(xa_air_proper_list_p(cond_e)))) {
        let hd = xa_air_rt_kw_str(head(cond_e));
        let n = xa_list_len(cond_e);
        if ((hd == "not") && (n == 2)) {
            xa_air_rt_step_cond(nth(1, cond_e), fb, fargs, tb, targs, kstk, st)
        } else if ((hd == "and") && (n == 1)) {
            xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(tb, targs, st))
        } else if ((hd == "and") && (n == 2)) {
            xa_air_rt_step_cond(nth(1, cond_e), tb, targs, fb, fargs, kstk, st)
        } else if ((hd == "and") && (n >= 3) && al_truthy(&(xa_air_rt_b1_expr_p(nth(1, cond_e))))) {
            let brm = xa_air_rt_fresh_blk("ca_", st);
            let mid = head(brm);
            let rest_e = (if (n == 3) { nth(2, cond_e) } else { cons(sym("and"), tail(tail(cond_e))) });
            xa_air_rt_step_cond(nth(1, cond_e), mid, None, fb, fargs, cons(vec![sym("k-cond-next"), mid, rest_e, tb, targs, fb, fargs], kstk), tail(brm))
        } else if ((hd == "or") && (n == 1)) {
            xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(fb, fargs, st))
        } else if ((hd == "or") && (n == 2)) {
            xa_air_rt_step_cond(nth(1, cond_e), tb, targs, fb, fargs, kstk, st)
        } else if ((hd == "or") && (n >= 3) && al_truthy(&(xa_air_rt_b1_expr_p(nth(1, cond_e))))) {
            let brm = xa_air_rt_fresh_blk("co_", st);
            let mid = head(brm);
            let rest_e = (if (n == 3) { nth(2, cond_e) } else { cons(sym("or"), tail(tail(cond_e))) });
            xa_air_rt_step_cond(nth(1, cond_e), tb, targs, mid, None, cons(vec![sym("k-cond-next"), mid, rest_e, tb, targs, fb, fargs], kstk), tail(brm))
        } else {
            xa_air_rt_step(vec![sym("expr"), cond_e], cons(vec![sym("k-br-cond"), tb, targs, fb, fargs], kstk), st)
        }
    } else {
        xa_air_rt_step(vec![sym("expr"), cond_e], cons(vec![sym("k-br-cond"), tb, targs, fb, fargs], kstk), st)
    }
}

/// Resolves a thread-context (TC) slot's AIR type ("val" for GC-traced slots, "i64" for raw slots).
pub fn xa_air_rt_tc_slot_ty(sname: Val) -> Val {
    let info = xa_air_tc_slot_info(sname);
    if info.is_none() {
        panic!("{}", concat("xa-air-rt: unknown TC slot ", sname));
    } else if al_truthy(&(nth(1, info))) {
        "val"
    } else {
        "i64"
    }
}

/// Looks up a lexical variable's current SSA operand and AIR type, erroring if unbound.
pub fn xa_air_rt_eval_var(nm: Val, st: Val) -> Val {
    let key = (if stringp(nm) { nm } else { format_sexp(nm) });
    let h = xa_sb_get(key, xa_air_rt_st_env(st));
    let sid = (if h.is_none() { None } else { tail(h) });
    if sid.is_none() {
        panic!("{}", concat("xa-air-rt: unbound variable ", key));
    } else {
        let vop = tail(xa_sb_get(sid, xa_air_rt_st_svals(st)));
        let ty = tail(xa_sb_get(sid, xa_air_rt_st_stys(st)));
        cons(vop, ty)
    }
}

/// Parses (let-mv ((name ty) ...) ...) multi-value result bindings into (name . ty) pairs.
pub fn xa_air_rt_parse_mv_bindings(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        if (!(pairp(b) && (xa_list_len(b) == 2))) {
            panic!("{}", "xa-air-rt: let-mv binding must be (name ty)");
        } else {
            let nm = xa_air_ident_str(nth(0, b));
            let ty = xa_air_rt_parse_ty(nth(1, b));
            if (!stringp(nm)) {
                panic!("{}", "xa-air-rt: let-mv binding name must be identifier");
            } else {
                xa_air_rt_parse_mv_bindings(tail(bs), cons(cons(nm, ty), acc))
            }
        }
    }
}

/// Allocates fresh SSA destination names for a multi-value instruction (ovf arithmetic, CAS, multi-ret call).
pub fn xa_air_rt_fresh_mv_dsts(bs: Val, pfx: Val, st: Val, dsts_rev: Val, vars_rev: Val) -> Val {
    if bs.is_none() {
        vec![reverse(dsts_rev), reverse(vars_rev), st]
    } else {
        let b = head(bs);
        let nm = head(b);
        let ty = tail(b);
        let vr = xa_air_rt_fresh_val(pfx, st);
        let vn = head(vr);
        xa_air_rt_fresh_mv_dsts(tail(bs), pfx, tail(vr), cons(vec![vn, ty], dsts_rev), cons(vec![nm, ty, vec![sym("var"), vn]], vars_rev))
    }
}

/// Emits branchless 64-bit SWAR Hamming weight using pure integer ALU ops (ISR-safe, zero CPUID/FP/SIMD).
pub fn xa_air_rt_emit_popcnt_swar(op: Val, st: Val) -> Val {
    let s1 = xa_air_rt_emit1("ps_", "i64", "l.shr", vec![op, vec![sym("imm-i"), 1]], st);
    let m1 = xa_air_rt_emit1("ps_", "i64", "l.and", vec![head(head(s1)), vec![sym("imm-i"), 6148914691236517205]], tail(s1));
    let x1 = xa_air_rt_emit1("ps_", "i64", "l.sub", vec![op, head(head(m1))], tail(m1));
    let a2 = xa_air_rt_emit1("ps_", "i64", "l.and", vec![head(head(x1)), vec![sym("imm-i"), 3689348814741910323]], tail(x1));
    let s2 = xa_air_rt_emit1("ps_", "i64", "l.shr", vec![head(head(x1)), vec![sym("imm-i"), 2]], tail(a2));
    let b2 = xa_air_rt_emit1("ps_", "i64", "l.and", vec![head(head(s2)), vec![sym("imm-i"), 3689348814741910323]], tail(s2));
    let x2 = xa_air_rt_emit1("ps_", "i64", "l.add", vec![head(head(a2)), head(head(b2))], tail(b2));
    let s3 = xa_air_rt_emit1("ps_", "i64", "l.shr", vec![head(head(x2)), vec![sym("imm-i"), 4]], tail(x2));
    let a3 = xa_air_rt_emit1("ps_", "i64", "l.add", vec![head(head(x2)), head(head(s3))], tail(s3));
    let x3 = xa_air_rt_emit1("ps_", "i64", "l.and", vec![head(head(a3)), vec![sym("imm-i"), 1085102592571150095]], tail(a3));
    let p4 = xa_air_rt_emit1("ps_", "i64", "l.mul", vec![head(head(x3)), vec![sym("imm-i"), 72340172838076673]], tail(x3));
    xa_air_rt_emit1("ps_", "i64", "l.shr", vec![head(head(p4)), vec![sym("imm-i"), 56]], tail(p4))
}

/// Emits the AIR-L instruction for a unary Alien-S v2 operator (casts, bitops, float converts, boolean not).
pub fn xa_air_rt_apply_unop(hd: Val, pair_op: Val, st: Val) -> Val {
    let op = head(pair_op);
    if (hd == "val->i64") {
        xa_air_rt_emit1("vb_", "i64", "l.val.bits", vec![op], st)
    } else if (hd == "i64->val") {
        xa_air_rt_emit1("iv_", "val", "l.val.from.i64", vec![op], st)
    } else if (hd == "ptr->i64") {
        xa_air_rt_emit1("pi_", "i64", "l.ptr.to.i64", vec![op], st)
    } else if (hd == "i64->ptr") {
        xa_air_rt_emit1("ip_", "ptr", "l.i64.to.ptr", vec![op], st)
    } else if (hd == "fix-word") {
        xa_air_rt_emit1("fx_", "val", "l.fix.word", vec![op], st)
    } else if (hd == "neg") {
        xa_air_rt_emit1("ng_", "i64", "l.neg", vec![op], st)
    } else if (hd == "fsqrt") {
        xa_air_rt_emit1("sq_", "f64", "l.fsqrt", vec![op], st)
    } else if (hd == "ffloor") {
        xa_air_rt_emit1("fl_", "f64", "l.ffloor", vec![op], st)
    } else if (hd == "fceil") {
        xa_air_rt_emit1("cl_", "f64", "l.fceil", vec![op], st)
    } else if (hd == "ftrunc") {
        xa_air_rt_emit1("tr_", "f64", "l.ftrunc", vec![op], st)
    } else if (hd == "i64->f64") {
        xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.i64", vec![op], st)
    } else if (hd == "f64->i64") {
        xa_air_rt_emit1("ci_", "i64", "l.cvt.i64.f64", vec![op], st)
    } else if (hd == "f32->f64") {
        xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.f32", vec![op], st)
    } else if (hd == "f64->f32") {
        xa_air_rt_emit1("cf_", "f32", "l.cvt.f32.f64", vec![op], st)
    } else if (hd == "popcnt") {
        xa_air_rt_emit1("pc_", "i64", "l.popcnt", vec![op], st)
    } else if (hd == "popcnt-swar") {
        xa_air_rt_emit_popcnt_swar(op, st)
    } else if (hd == "clz") {
        xa_air_rt_emit1("lz_", "i64", "l.clz", vec![op], st)
    } else if (hd == "ctz") {
        xa_air_rt_emit1("tz_", "i64", "l.ctz", vec![op], st)
    } else if (hd == "bswap32") {
        xa_air_rt_emit1("bs_", "i32", "l.bswap", vec![op], st)
    } else if (hd == "bswap64") {
        xa_air_rt_emit1("bs_", "i64", "l.bswap", vec![op], st)
    } else if (hd == "not") {
        let r1 = xa_air_rt_emit1("nz_", "i64", "l.zext", vec![vec![sym("imm-type"), "i64"], op], st);
        xa_air_rt_emit1("nt_", "b1", "l.eq", vec![head(head(r1)), vec![sym("imm-i"), 0]], tail(r1))
    } else {
        panic!("{}", concat("xa-air-rt: unknown unary op ", hd));
    }
}

/// Emits `opc a b` (true means out of bounds) in the open block and closes it with a branch to err-ref
/// or a fresh continuation block; returns (continuation-block . st) with the continuation still unopened.
pub fn xa_air_rt_s_guard(opc: Val, a: Val, b: Val, err_ref: Val, st: Val) -> Val {
    let c = xa_air_rt_emit1("ck_", "b1", opc, vec![a, b], st);
    let nx = xa_air_rt_fresh_blk("sck_", tail(c));
    let br = xa_air_mk_term("br", vec![head(head(c)), err_ref, vec![sym("blk-ref"), head(nx), None]], None, None);
    cons(head(nx), xa_air_rt_close_blk(br, tail(nx)))
}

/// Emits guard specs in order: `(opc a b)` traps when true (b may be 'tmp), `("subk" x k)` sets tmp = x - k and
/// `("addk" x k)` sets tmp = x + k.
/// Returns (pending-block . st): pending, when non-nil, is the closed predecessor's unopened continuation.
pub fn xa_air_rt_s_guards_loop(specs: Val, tmp: Val, err_ref: Val, nxt: Val, st: Val) -> Val {
    if specs.is_none() {
        cons(nxt, st)
    } else {
        let st1 = (if nxt.is_none() { st } else { xa_air_rt_open_blk(nxt, None, None, st) });
        let sp = head(specs);
        if ((head(sp) == "subk") || (head(sp) == "addk")) {
            let r = xa_air_rt_emit1("lm_", "i64", (if (head(sp) == "subk") { "l.sub" } else { "l.add" }), vec![nth(1, sp), vec![sym("imm-i"), nth(2, sp)]], st1);
            xa_air_rt_s_guards_loop(tail(specs), head(head(r)), err_ref, None, tail(r))
        } else {
            let g = xa_air_rt_s_guard(head(sp), nth(1, sp), (if al_eq(nth(2, sp), sym("tmp")) { tmp } else { nth(2, sp) }), err_ref, st1);
            xa_air_rt_s_guards_loop(tail(specs), tmp, err_ref, head(g), tail(g))
        }
    }
}

/// Emits typed Alien-S bounds guards (ending in a guard), one shared cold `trap bounds` block, and
/// opens the in-bounds continuation block.
pub fn xa_air_rt_s_guarded(specs: Val, st: Val) -> Val {
    let chk = (if specs.is_none() { panic!("{}", "xa-air-rt: checked access without guards") } else { true });
    let err = xa_air_rt_fresh_blk("soob_", st);
    let pc = xa_air_rt_st_pcache(st);
    let r = xa_air_rt_s_guards_loop(specs, None, vec![sym("blk-ref"), head(err), None], None, tail(err));
    let __th_1 = xa_air_rt_open_blk(head(err), None, vec!["cold"], tail(r));
    let __th_2 = xa_air_rt_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "bounds"]], None, None), __th_1);
    let __th_3 = xa_air_rt_open_blk(head(r), None, None, __th_2);
    xa_air_rt_st_set_pcache_to(pc, __th_3)
}

/// Argument-order adapter of xa-air-rt-st-set-pcache for `->>` pipelines.
pub fn xa_air_rt_st_set_pcache_to(c: Val, st: Val) -> Val {
    xa_air_rt_st_set_pcache(st, c)
}

/// Guard specs for a checked access. For span > 1, guard len before computing len - span, unless "range" proves
/// len >= span. The unsigned comparison rejects both negative and too-large indices. "none" keeps no index checks.
/// "bounded" (index proven in a small nonnegative range) needs only `len < idx + span`, which cannot wrap.
pub fn xa_air_rt_s_idx_specs(mode: Val, len_2: Val, idx: Val, span: Val) -> Val {
    let neg = vec!["l.lt", idx, vec![sym("imm-i"), 0]];
    let has_end = ((mode == "both") || (mode == "end"));
    if ((span > 1) && (mode == "range")) {
        vec![vec!["subk", len_2, span], vec!["l.ugt", idx, sym("tmp")]]
    } else if ((span > 1) && (mode == "bounded") && al_eq(xa_air_v_op_tag(idx), sym("imm-i"))) {
        vec![vec!["l.lt", len_2, vec![sym("imm-i"), (xa_air_v_op_arg1(idx) + span)]]]
    } else if ((span > 1) && (mode == "bounded")) {
        vec![vec!["addk", idx, span], vec!["l.lt", len_2, sym("tmp")]]
    } else if (!(al_truthy(&(has_end)) || (mode == "neg") || (mode == "none"))) {
        panic!("{}", concat("xa-air-rt: unknown typed Alien-S check mode ", mode.to_string()));
    } else if ((span > 1) && al_truthy(&(has_end))) {
        vec![
            vec!["l.lt", len_2, vec![sym("imm-i"), span]],
            vec!["subk", len_2, span],
            vec!["l.ugt", idx, sym("tmp")]
        ]
    } else if (mode == "none") {
        None
    } else if (span > 1) {
        vec![neg]
    } else if (mode == "both") {
        vec![neg, vec!["l.ge", idx, len_2]]
    } else if (mode == "end") {
        vec![vec!["l.ge", idx, len_2]]
    } else {
        vec![neg]
    }
}

/// Checked byte read for typed Alien-S `at`: emits the index guards mode requires, then zero-extends the byte.
pub fn xa_air_rt_s_byte_at(mode: Val, ptr: Val, len_2: Val, idx: Val, st: Val) -> Val {
    let st1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(mode, len_2, idx, 1), st);
    let byte = xa_air_rt_emit1("ld_", "i8", "l.load", vec![vec![sym("imm-type"), "i8"], ptr, idx], st1);
    xa_air_rt_emit1("cv_", "i64", "l.zext", vec![vec![sym("imm-type"), "i64"], head(head(byte))], tail(byte))
}

/// Checked little-endian 8-byte read for typed Alien-S `load-u64` (unaligned; both targets are little-endian).
pub fn xa_air_rt_s_load_u64(mode: Val, ptr: Val, len_2: Val, idx: Val, st: Val) -> Val {
    let st1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(mode, len_2, idx, 8), st);
    xa_air_rt_emit1("ld_", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], ptr, idx], st1)
}

/// Checked byte store for typed Alien-S `put!`: the index guards mode requires, then a value guard
/// (unsigned val > 255) before truncating and storing i8.
pub fn xa_air_rt_s_byte_put(mode: Val, ptr: Val, len_2: Val, idx: Val, val: Val, st: Val) -> Val {
    let specs = xa_append_fast(
        xa_air_rt_s_idx_specs(mode, len_2, idx, 1),
        vec![vec!["l.ugt", val, vec![sym("imm-i"), 255]]]
    );
    let st1 = xa_air_rt_s_guarded(specs, st);
    let bval = xa_air_rt_emit1("cv_", "i8", "l.trunc", vec![vec![sym("imm-type"), "i8"], val], st1);
    xa_air_rt_emit0("l.store", vec![vec![sym("imm-type"), "i8"], ptr, idx, head(head(bval))], tail(bval))
}

/// Maps typed Alien-S access byte width (1, 2, 4, or 8) to its AIR-L integer memory type string.
pub fn xa_air_rt_s_width_ty(w: Val) -> Val {
    if (w == 1) {
        "i8"
    } else if (w == 2) {
        "i16"
    } else if (w == 4) {
        "i32"
    } else if (w == 8) {
        "i64"
    } else {
        panic!("{}", concat("xa-air-rt: unsupported Alien-S width ", w.to_string()));
    }
}

/// Forms the `(base . offset)` address of a checked access once the base index is validated. A literal base index
/// stays a single displacement; a variable one with a field offset becomes `ptr + idx` plus an immediate offset, so
/// the backend folds the field offset into the memory operand instead of materializing `idx + off` and `ptr + that`.
pub fn xa_air_rt_s_addr(ptr: Val, idx: Val, off: Val, st: Val) -> Val {
    if (off == 0) {
        cons(cons(ptr, idx), st)
    } else if al_eq(xa_air_v_op_tag(idx), sym("imm-i")) {
        cons(cons(ptr, vec![sym("imm-i"), xa_air_opt_i64_wrap((xa_air_v_op_arg1(idx) + off))]), st)
    } else {
        let key = concat(ptr.to_string(), concat(" ", idx.to_string()));
        let pc = xa_air_rt_st_pcache(st);
        let hit = if (al_eq(xa_air_v_op_tag(ptr), sym("var")) && al_eq(xa_air_v_op_tag(idx), sym("var"))) {
            assoc(key, pc)
        } else {
            None
        };
        if (!hit.is_none()) {
            cons(cons(tail(hit), vec![sym("imm-i"), off]), st)
        } else {
            let r = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", vec![ptr, idx], st);
            cons(
                cons(head(head(r)), vec![sym("imm-i"), off]),
                xa_air_rt_st_set_pcache(tail(r), cons(cons(key, head(head(r))), pc))
            )
        }
    }
}

/// Checked multi-width little-endian load for typed Alien-S `load-u16`/`load-u32`/`field-get`.
/// Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` before adding `off`,
/// and zero-extends sub-64-bit loads.
pub fn xa_air_rt_s_load_w(w: Val, off: Val, mode: Val, ptr: Val, len_2: Val, idx: Val, st: Val) -> Val {
    let ok_off = if (numberp(off) && (off >= 0) && ((off + w) <= 65544)) {
        true
    } else {
        panic!("{}", concat("xa-air-rt: invalid Alien-S field offset ", off.to_string()))
    };
    let specs = xa_air_rt_s_idx_specs(mode, len_2, idx, (off + w));
    let st1 = (if specs.is_none() { st } else { xa_air_rt_s_guarded(specs, st) });
    let ad = xa_air_rt_s_addr(ptr, idx, off, st1);
    let mty = xa_air_rt_s_width_ty(w);
    let ld = xa_air_rt_emit1("ld_", mty, "l.load", vec![vec![sym("imm-type"), mty], head(head(ad)), tail(head(ad))], tail(ad));
    if (w == 8) {
        ld
    } else {
        xa_air_rt_emit1("cv_", "i64", "l.zext", vec![vec![sym("imm-type"), "i64"], head(head(ld))], tail(ld))
    }
}

/// True when a stored operand is an integer literal already inside the unsigned width range `0..vmax`.
pub fn xa_air_rt_s_imm_fits_p(val: Val, vmax: Val) -> Val {
    if al_eq(xa_air_v_op_tag(val), sym("imm-i")) {
        {
            let k = xa_air_v_op_arg1(val);
            (numberp(k) && ((!f64p(k)) && ((k >= 0) && (k <= vmax))))
        }
    } else {
        None
    }
}

/// Checked multi-width little-endian store for typed Alien-S `put-u16!`/`put-u32!`/`put-u64!`/`field-put!`.
/// Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` and unsigned value range before
/// storing; an in-range literal needs no value guard.
pub fn xa_air_rt_s_put_w(w: Val, off: Val, mode: Val, ptr: Val, len_2: Val, idx: Val, val: Val, st: Val) -> Val {
    let ok_off = if (numberp(off) && (off >= 0) && ((off + w) <= 65544)) {
        true
    } else {
        panic!("{}", concat("xa-air-rt: invalid Alien-S field offset ", off.to_string()))
    };
    let ispecs = xa_air_rt_s_idx_specs(mode, len_2, idx, (off + w));
    let vmax = (if (w == 1) { 255 } else { (if (w == 2) { 65535 } else { (if (w == 4) { 4294967295 } else { -1 }) }) });
    let lit_p = (if (vmax >= 0) { xa_air_rt_s_imm_fits_p(val, vmax) } else { None });
    let specs = if ((vmax >= 0) && (!al_truthy(&(lit_p)))) {
        xa_append_fast(ispecs, vec![vec!["l.ugt", val, vec![sym("imm-i"), vmax]]])
    } else {
        ispecs
    };
    let st1 = (if specs.is_none() { st } else { xa_air_rt_s_guarded(specs, st) });
    let ad = xa_air_rt_s_addr(ptr, idx, off, st1);
    let mty = xa_air_rt_s_width_ty(w);
    if (w == 8) {
        xa_air_rt_emit0("l.store", vec![vec![sym("imm-type"), mty], head(head(ad)), tail(head(ad)), val], tail(ad))
    } else {
        let tval = xa_air_rt_emit1("cv_", mty, "l.trunc", vec![vec![sym("imm-type"), mty], val], tail(ad));
        xa_air_rt_emit0("l.store", vec![vec![sym("imm-type"), mty], head(head(ad)), tail(head(ad)), head(head(tval))], tail(tval))
    }
}

/// Checks both the mapping base and the byte offset for natural alignment, then bounds under `mode`.
/// Combining the low bits with OR prevents a misaligned base and offset cancelling each other; an aligned immediate
/// offset only needs to test `base & mask`. 1-byte MMIO needs no alignment check.
pub fn xa_air_rt_s_mmio_checked(w: Val, mode: Val, len_2: Val, base: Val, idx: Val, val: Val, st: Val) -> Val {
    let mask = (if (w == 1) { 0 } else { (if (w == 2) { 1 } else { (if (w == 4) { 3 } else { (if (w == 8) { 7 } else { panic!("{}", "xa-air-rt: invalid MMIO width") }) }) }) });
    let native_p = if al_truthy(&(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
        panic!("{}", "Alien-S: MMIO is not supported on wasm32")
    } else {
        true
    };
    let vmax = (if (w == 1) { 255 } else { (if (w == 2) { 65535 } else { (if (w == 4) { 4294967295 } else { -1 }) }) });
    let bchecks = xa_air_rt_s_idx_specs(mode, len_2, idx, w);
    let vchecks = if (al_truthy(&(val)) && (vmax >= 0) && (!(al_truthy(&(xa_air_rt_s_imm_fits_p(val, vmax)))))) {
        xa_append_fast(bchecks, vec![vec!["l.ugt", val, vec![sym("imm-i"), vmax]]])
    } else {
        bchecks
    };
    if (mask == 0) {
        if vchecks.is_none() {
            st
        } else {
            xa_air_rt_s_guarded(vchecks, st)
        }
    } else {
        let idx_al = (al_eq(xa_air_v_op_tag(idx), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(idx), w) == 0));
        let low = if al_truthy(&(idx_al)) {
            xa_air_rt_emit1("ma_", "i64", "l.and", vec![base, vec![sym("imm-i"), mask]], st)
        } else {
            {
                let bits = xa_air_rt_emit1("mo_", "i64", "l.or", vec![base, idx], st);
                xa_air_rt_emit1("ma_", "i64", "l.and", vec![head(head(bits)), vec![sym("imm-i"), mask]], tail(bits))
            }
        };
        xa_air_rt_s_guarded(cons(vec!["l.ne", head(head(low)), vec![sym("imm-i"), 0]], vchecks), tail(low))
    }
}

/// Verifies target architecture compatibility for an `l.isa` intrinsic and returns its attribute list.
// local
fn xa_air_rt_isa_attrs(kind: Val, sysreg: Val, st: Val) -> Val {
    let info = xa_air_isa_info(kind);
    let _ok = if info.is_none() {
        panic!("{}", concat("xa-air-rt: unknown ISA intrinsic ", kind))
    } else {
        true
    };
    let arch = nth(0, info);
    let chain = xa_air_rt_target_chain(xa_air_rt_st_target(st));
    let _tgt = (if (arch == "x64") { if al_truthy(&(xa_air_rt_in_list_p("x86-64", chain))) {
        true
    } else {
        panic!("{}", concat("Alien-S: x86-64 ISA intrinsic ", kind, " is not supported on this target"))
    } } else { (if (arch == "a64") { if al_truthy(&(xa_air_rt_in_list_p("aarch64", chain))) {
        true
    } else {
        panic!("{}", concat("Alien-S: AArch64 ISA intrinsic ", kind, " is not supported on this target"))
    } } else { panic!("{}", concat("Alien-S: unsupported ISA arch for ", kind)) }) });
    if sysreg.is_none() {
        vec![vec!["isa", kind]]
    } else {
        vec![vec!["isa", kind], vec!["sysreg", sysreg]]
    }
}

/// Issues a single volatile register read after validation; u32 is zero-extended to the leaf ABI.
pub fn xa_air_rt_s_mmio_load(extra: Val, vals: Val, st: Val) -> Val {
    let w = (if pairp(extra) { head(extra) } else { extra });
    let mode = (if pairp(extra) { xa_air_rt_kw_str(tail(extra)) } else { "both" });
    let ptr = head(nth(0, vals));
    let idx = head(nth(3, vals));
    let st1 = xa_air_rt_s_mmio_checked(w, mode, head(nth(1, vals)), head(nth(2, vals)), idx, None, st);
    let ty = xa_air_rt_s_width_ty(w);
    let ld = xa_air_rt_emit1("mv_", ty, "l.load.vol", vec![vec![sym("imm-type"), ty], ptr, idx], st1);
    if (w == 8) {
        ld
    } else {
        xa_air_rt_emit1("cv_", "i64", "l.zext", vec![vec![sym("imm-type"), "i64"], head(head(ld))], tail(ld))
    }
}

/// Issues a single volatile register write (never a read/modify/write) after validation.
pub fn xa_air_rt_s_mmio_put(extra: Val, vals: Val, st: Val) -> Val {
    let w = (if pairp(extra) { head(extra) } else { extra });
    let mode = (if pairp(extra) { xa_air_rt_kw_str(tail(extra)) } else { "both" });
    let ptr = head(nth(0, vals));
    let idx = head(nth(3, vals));
    let val = head(nth(4, vals));
    let st1 = xa_air_rt_s_mmio_checked(w, mode, head(nth(1, vals)), head(nth(2, vals)), idx, val, st);
    let ty = xa_air_rt_s_width_ty(w);
    let v = if (w == 8) {
        cons(val, st1)
    } else {
        {
            let tr = xa_air_rt_emit1("cv_", ty, "l.trunc", vec![vec![sym("imm-type"), ty], val], st1);
            cons(head(head(tr)), tail(tr))
        }
    };
    xa_air_rt_emit0("l.store.vol", vec![vec![sym("imm-type"), ty], ptr, idx, head(v)], tail(v))
}

/// Checks 8-byte alignment (unless already proven) and bounds for a 64-bit atomic slice operation.
pub fn xa_air_rt_s_atomic_checked(extra: Val, len_2: Val, base: Val, idx: Val, st: Val) -> Val {
    let al_p = head(extra);
    let mode = xa_air_rt_kw_str(tail(extra));
    let _chk = if al_truthy(&(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
        panic!("{}", "Alien-S: atomic slice ops are not supported on wasm32")
    } else {
        true
    };
    let bchecks = xa_air_rt_s_idx_specs(mode, len_2, idx, 8);
    if al_truthy(&(al_p)) {
        if bchecks.is_none() {
            st
        } else {
            xa_air_rt_s_guarded(bchecks, st)
        }
    } else {
        let idx_al = (al_eq(xa_air_v_op_tag(idx), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(idx), 8) == 0));
        let low = if al_truthy(&(idx_al)) {
            xa_air_rt_emit1("aa_", "i64", "l.and", vec![base, vec![sym("imm-i"), 7]], st)
        } else {
            {
                let bits = xa_air_rt_emit1("ao_", "i64", "l.or", vec![base, idx], st);
                xa_air_rt_emit1("aa_", "i64", "l.and", vec![head(head(bits)), vec![sym("imm-i"), 7]], tail(bits))
            }
        };
        xa_air_rt_s_guarded(cons(vec!["l.ne", head(head(low)), vec![sym("imm-i"), 0]], bchecks), tail(low))
    }
}

/// `((base . off) . st)` for a checked atomic: a literal 8-aligned index stays a `[ptr + imm]` operand, any other
/// index becomes `ptr + idx` with offset 0, so the AIR verifier's atomic alignment rule never sees a misaligned
/// immediate (a literal one the guard always traps, or a local the AIR-L optimizer later folds to a constant).
pub fn xa_air_rt_s_atomic_addr(ptr: Val, idx: Val, st: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(idx), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(idx), 8) == 0)) {
        cons(cons(ptr, idx), st)
    } else {
        let r = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", vec![ptr, idx], st);
        cons(cons(head(head(r)), vec![sym("imm-i"), 0]), tail(r))
    }
}

/// Issues a checked 64-bit acquire atomic load from a byte slice.
pub fn xa_air_rt_s_atomic_load(extra: Val, vals: Val, st: Val) -> Val {
    let idx = head(nth(3, vals));
    let st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st);
    let ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1);
    xa_air_rt_emit1_attrs("la_", "i64", "l.load.acq", vec![vec![sym("imm-type"), "i64"], head(head(ad)), tail(head(ad))], vec![vec!["ord", "acq"]], tail(ad))
}

/// Issues a checked 64-bit release atomic store to a mutable byte slice.
pub fn xa_air_rt_s_atomic_store(extra: Val, vals: Val, st: Val) -> Val {
    let idx = head(nth(3, vals));
    let val = head(nth(4, vals));
    let st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st);
    let ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1);
    xa_air_rt_emit0_attrs("l.store.rel", vec![vec![sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), val], vec![vec!["ord", "rel"]], tail(ad))
}

/// Issues a checked 64-bit seq-cst compare-and-swap returning the previous 64-bit word.
pub fn xa_air_rt_s_atomic_cas(extra: Val, vals: Val, st: Val) -> Val {
    let idx = head(nth(3, vals));
    let exp = head(nth(4, vals));
    let des = head(nth(5, vals));
    let st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st);
    let ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1);
    xa_air_rt_emit1_attrs("ac_", "i64", "l.cas", vec![vec![sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), exp, des], vec![vec!["ord", "sc"]], tail(ad))
}

/// Issues a checked 64-bit seq-cst atomic fetch-add returning the previous 64-bit word.
pub fn xa_air_rt_s_atomic_xadd(extra: Val, vals: Val, st: Val) -> Val {
    let idx = head(nth(3, vals));
    let delta = head(nth(4, vals));
    let st1 = xa_air_rt_s_atomic_checked(extra, head(nth(1, vals)), head(nth(2, vals)), idx, st);
    let ad = xa_air_rt_s_atomic_addr(head(nth(0, vals)), idx, st1);
    xa_air_rt_emit1_attrs("ax_", "i64", "l.xadd", vec![vec![sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), delta], vec![vec!["ord", "sc"]], tail(ad))
}

/// Emits a non-GC leaf call with read/write/trap/div effects, plus sync only for I/O-bearing callees.
pub fn xa_air_rt_s_call_leaf(callee: Val, vals: Val, st: Val) -> Val {
    let ops = xa_air_rt_collect_ops(vals, None);
    xa_air_rt_emit1_attrs("sl_", "i64", "call.rt", cons(vec![sym("imm-sym"), head(callee)], ops), vec![vec!["nogc", true], vec!["eff", (if al_truthy(&(tail(callee))) { 227 } else { 99 })]], st)
}

/// Emits a volatile load after rejecting wasm32 targets.
// local
fn xa_air_rt_emit_load_vol(mty: Val, vals: Val, st: Val) -> Val {
    let _chk = if al_truthy(&(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
        panic!("{}", "Alien-S: MMIO is not supported on wasm32")
    } else {
        true
    };
    xa_air_rt_emit1("lv_", mty, "l.load.vol", vec![vec![sym("imm-type"), mty], head(nth(0, vals)), head(nth(1, vals))], st)
}

/// Emits the AIR instruction for a value-producing Alien-S v2 form once all argument expressions are lowered.
pub fn xa_air_rt_finish_expr_call(kind: Val, extra: Val, vals: Val, st: Val) -> Val {
    if (kind == sym("unop")) {
        xa_air_rt_apply_unop(extra, nth(0, vals), st)
    } else if (kind == sym("ty-unop")) {
        let op = head(nth(0, vals));
        let dty = extra;
        let air_op = head(extra);
        let mty = tail(extra);
        xa_air_rt_emit1("cv_", mty, air_op, vec![vec![sym("imm-type"), mty], op], st)
    } else if (kind == sym("binop")) {
        let a = head(nth(0, vals));
        let b = head(nth(1, vals));
        xa_air_rt_emit1("op_", nth(1, extra), nth(0, extra), vec![a, b], st)
    } else if (kind == sym("fcmp")) {
        xa_air_rt_emit1("fc_", "b1", "l.fcmp", vec![vec![sym("imm-sym"), extra], head(nth(0, vals)), head(nth(1, vals))], st)
    } else if (kind == sym("rotr32")) {
        let rty = (if (tail(nth(0, vals)) == "i32") { "i32" } else { "i64" });
        xa_air_rt_emit1("rr_", rty, "l.rotr32", vec![head(nth(0, vals)), head(nth(1, vals))], st)
    } else if (kind == sym("alloca")) {
        xa_air_rt_emit1("al_", "ptr", "l.alloca", vec![head(nth(0, vals))], st)
    } else if (kind == sym("ptr+")) {
        xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", vec![head(nth(0, vals)), head(nth(1, vals))], st)
    } else if (kind == sym("select")) {
        xa_air_rt_emit1("sl_", tail(nth(1, vals)), "l.select", vec![head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    } else if (kind == sym("fma")) {
        xa_air_rt_emit1("fm_", extra, "l.fma", vec![head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    } else if (kind == sym("fmsub")) {
        xa_air_rt_emit1("fms_", extra, "l.fmsub", vec![head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    } else if (kind == sym("f16")) {
        xa_air_rt_emit1("hf_", tail(extra), head(extra), vec![head(nth(0, vals))], st)
    } else if (kind == sym("s-byte-at")) {
        xa_air_rt_s_byte_at(extra, head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), st)
    } else if (kind == sym("s-load-u64")) {
        xa_air_rt_s_load_u64(extra, head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), st)
    } else if (kind == sym("s-load-w")) {
        xa_air_rt_s_load_w(nth(0, extra), nth(1, extra), nth(2, extra), head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), st)
    } else if (kind == sym("s-mmio-load")) {
        xa_air_rt_s_mmio_load(extra, vals, st)
    } else if (kind == sym("s-atomic-load")) {
        xa_air_rt_s_atomic_load(extra, vals, st)
    } else if (kind == sym("s-atomic-cas")) {
        xa_air_rt_s_atomic_cas(extra, vals, st)
    } else if (kind == sym("s-atomic-xadd")) {
        xa_air_rt_s_atomic_xadd(extra, vals, st)
    } else if (kind == sym("s-call-leaf")) {
        xa_air_rt_s_call_leaf(extra, vals, st)
    } else if (kind == sym("load")) {
        xa_air_rt_emit1("ld_", extra, "l.load", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals))], st)
    } else if (kind == sym("load-acq")) {
        xa_air_rt_emit1_attrs("la_", extra, "l.load.acq", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals))], vec![vec!["ord", "acq"]], st)
    } else if (kind == sym("load-vol")) {
        xa_air_rt_emit_load_vol(extra, vals, st)
    } else if (kind == sym("isa-expr")) {
        xa_air_rt_emit1_attrs("is_", "i64", "l.isa", xa_air_rt_collect_ops(vals, None), extra, st)
    } else if (kind == sym("xadd")) {
        xa_air_rt_emit1_attrs("xa_", extra, "l.xadd", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], vec![vec!["ord", "sc"]], st)
    } else if (kind == sym("xchg")) {
        xa_air_rt_emit1_attrs("xx_", extra, "l.xchg", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], vec![vec!["ord", "sc"]], st)
    } else if (kind == sym("loadx")) {
        let mty = nth(0, extra);
        let sc = nth(1, extra);
        let disp = nth(2, extra);
        xa_air_rt_emit1("lx_", mty, "l.loadx", vec![
            vec![sym("imm-type"), mty],
            head(nth(0, vals)),
            head(nth(1, vals)),
            vec![sym("imm-i"), sc],
            vec![sym("imm-i"), disp]
        ], st)
    } else if (kind == sym("call-expr")) {
        let fnm = extra;
        let h = xa_sb_get(fnm, xa_air_rt_st_sigs(st));
        let rets = (if h.is_none() { None } else { tail(h) });
        let rty = if pairp(rets) {
            head(rets)
        } else {
            panic!("{}", concat("xa-air-rt: void/unknown call in expr: ", fnm))
        };
        let ops = xa_air_rt_collect_ops(vals, None);
        if al_truthy(&(xa_air_rt_nogc_ext_p(fnm))) {
            xa_air_rt_emit1_attrs("cr_", rty, "call.rt", cons(vec![sym("imm-sym"), fnm], ops), vec![vec!["nogc", true], vec!["eff", 3]], st)
        } else {
            xa_air_rt_emit1("cr_", rty, "call", cons(vec![sym("imm-sym"), fnm], ops), st)
        }
    } else if (kind == sym("call-clo-expr")) {
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit1("cc_", "val", "call.clo", ops, st)
    } else if (kind == sym("call-rt-expr")) {
        let fnm = extra;
        let h = xa_sb_get(fnm, xa_air_rt_st_sigs(st));
        let rets = (if h.is_none() { vec!["val"] } else { tail(h) });
        let rty = (if pairp(rets) { head(rets) } else { "val" });
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit1("rt_", rty, "call.rt", cons(vec![sym("imm-sym"), fnm], ops), st)
    } else if (kind == sym("call-ext-expr")) {
        let csym = nth(0, extra);
        let nfixed = nth(1, extra);
        let rty = nth(2, extra);
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit1("cx_", rty, "call.ext", cons(vec![sym("imm-sym"), csym], cons(vec![sym("imm-i"), nfixed], ops)), st)
    } else if (kind == sym("call-ext-raw-expr")) {
        let csym = nth(0, extra);
        let nfixed = nth(1, extra);
        let rty = nth(2, extra);
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit1("cr_", rty, "call.ext.raw", cons(vec![sym("imm-sym"), csym], cons(vec![sym("imm-i"), nfixed], ops)), st)
    } else if (kind == sym("sys-expr")) {
        let ops = xa_air_rt_collect_ops(vals, None);
        if al_truthy(&(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(st)))) {
            xa_air_rt_emit1("sy_", "i64", "call", cons(vec![sym("imm-sym"), xa_air_rt_sys_pal_name(extra)], ops), st)
        } else {
            xa_air_rt_emit1("sy_", "i64", "l.sys", cons(vec![sym("imm-sym"), extra], ops), st)
        }
    } else if (kind == sym("vload")) {
        xa_air_rt_emit1("vl_", extra, "v.load", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals))], st)
    } else if (kind == sym("vbin")) {
        xa_air_rt_emit1("vb_", tail(nth(0, vals)), extra, vec![head(nth(0, vals)), head(nth(1, vals))], st)
    } else if (kind == sym("vfma")) {
        xa_air_rt_emit1("vf_", tail(nth(2, vals)), "v.fma", vec![head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    } else if (kind == sym("vbcast")) {
        xa_air_rt_emit1("vc_", extra, "v.broadcast", vec![vec![sym("imm-type"), extra], head(nth(0, vals))], st)
    } else if (kind == sym("vmask")) {
        xa_air_rt_emit1("vm_", "i64", "v.movemask", vec![vec![sym("imm-type"), tail(nth(0, vals))], head(nth(0, vals))], st)
    } else if (kind == sym("vred")) {
        let vty = tail(nth(0, vals));
        if (!al_truthy(&(xa_air_v_vec_type_p(vty)))) {
            panic!("{}", "xa-air-rt: vred expects a (vec ELEM LANES) operand");
        } else if (al_truthy(&(xa_air_v_float_type_p(nth(1, vty)))) &&
            ((extra == "and") || (extra == "or") || (extra == "xor"))) {
            panic!("{}", "xa-air-rt: vred and/or/xor needs integer lanes");
        } else {
            xa_air_rt_emit1("vr_", nth(1, vty), "v.reduce", vec![vec![sym("imm-sym"), extra], vec![sym("imm-type"), vty], head(nth(0, vals))], st)
        }
    } else if (kind == sym("vwiden")) {
        xa_air_rt_emit1("vw_", extra, "v.widen", vec![vec![sym("imm-type"), extra], head(nth(0, vals))], st)
    } else if (kind == sym("vget")) {
        xa_air_rt_emit1("vg_", head(extra), "v.extract", vec![vec![sym("imm-type"), head(extra)], head(nth(0, vals)), vec![sym("imm-i"), tail(extra)]], st)
    } else {
        panic!("{}", "xa-air-rt: unknown expr call kind");
    }
}

/// Strips type tags from evaluated (operand . type) pairs to produce a flat AIR argument operand list.
pub fn xa_air_rt_collect_ops(vals: Val, acc: Val) -> Val {
    if vals.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_collect_ops(tail(vals), cons(head(head(vals)), acc))
    }
}

/// Emits the AIR instruction or block terminator for a statement form once all argument expressions are lowered.
pub fn xa_air_rt_finish_stmt_call(kind: Val, extra: Val, vals: Val, st: Val) -> Val {
    if (kind == sym("s-byte-put")) {
        xa_air_rt_s_byte_put(extra, head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), head(nth(3, vals)), st)
    } else if (kind == sym("s-put-w")) {
        xa_air_rt_s_put_w(nth(0, extra), nth(1, extra), nth(2, extra), head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals)), head(nth(3, vals)), st)
    } else if (kind == sym("s-mmio-put")) {
        xa_air_rt_s_mmio_put(extra, vals, st)
    } else if (kind == sym("s-atomic-store")) {
        xa_air_rt_s_atomic_store(extra, vals, st)
    } else if (kind == sym("s-atomic-cas-void")) {
        tail(xa_air_rt_s_atomic_cas(extra, vals, st))
    } else if (kind == sym("s-atomic-xadd-void")) {
        tail(xa_air_rt_s_atomic_xadd(extra, vals, st))
    } else if (kind == sym("store")) {
        xa_air_rt_emit0("l.store", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    } else if (kind == sym("store-rel")) {
        xa_air_rt_emit0_attrs("l.store.rel", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], vec![vec!["ord", "rel"]], st)
    } else if (kind == sym("xadd-void")) {
        tail(xa_air_rt_emit1_attrs("xa_", extra, "l.xadd", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], vec![vec!["ord", "sc"]], st))
    } else if (kind == sym("xchg-void")) {
        tail(xa_air_rt_emit1_attrs("xx_", extra, "l.xchg", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], vec![vec!["ord", "sc"]], st))
    } else if (kind == sym("storex")) {
        let mty = nth(0, extra);
        let sc = nth(1, extra);
        let disp = nth(2, extra);
        xa_air_rt_emit0("l.storex", vec![
            vec![sym("imm-type"), mty],
            head(nth(0, vals)),
            head(nth(1, vals)),
            vec![sym("imm-i"), sc],
            vec![sym("imm-i"), disp],
            head(nth(2, vals))
        ], st)
    } else if (kind == sym("tc-store")) {
        let sname = extra;
        let sty = xa_air_rt_tc_slot_ty(sname);
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit0("l.tc.store", cons(vec![sym("imm-type"), sty], cons(vec![sym("imm-sym"), sname], ops)), st)
    } else if (kind == sym("hp-set")) {
        xa_air_rt_emit0("l.hp.set", vec![head(nth(0, vals))], st)
    } else if (kind == sym("hl-set")) {
        xa_air_rt_emit0("l.hl.set", vec![head(nth(0, vals))], st)
    } else if (kind == sym("memcpy")) {
        xa_air_rt_emit0("l.memcpy", xa_air_rt_collect_ops(vals, None), st)
    } else if (kind == sym("memset")) {
        xa_air_rt_emit0("l.memset", xa_air_rt_collect_ops(vals, None), st)
    } else if (kind == sym("icache-flush")) {
        xa_air_rt_emit0("l.icache.flush", xa_air_rt_collect_ops(vals, None), st)
    } else if (kind == sym("isa-void")) {
        xa_air_rt_emit0_attrs("l.isa", xa_air_rt_collect_ops(vals, None), extra, st)
    } else if (kind == sym("let-mv")) {
        let bs = nth(0, extra);
        let aop = nth(1, extra);
        let mty = nth(2, extra);
        let attrs = nth(3, extra);
        let ops0 = xa_air_rt_collect_ops(vals, None);
        let ops = (if mty.is_none() { ops0 } else { cons(vec![sym("imm-type"), mty], ops0) });
        let mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, None, None);
        let dsts = nth(0, mr);
        let vars = nth(1, mr);
        let st1 = xa_air_rt_push_inst(xa_air_mk_inst(dsts, aop, ops, None, None, attrs), nth(2, mr));
        xa_air_rt_bind_list_slots(vars, st1)
    } else if (kind == sym("let-mv-call")) {
        let bs = nth(0, extra);
        let fnm = nth(1, extra);
        let ops = cons(vec![sym("imm-sym"), fnm], xa_air_rt_collect_ops(vals, None));
        let mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, None, None);
        let dsts = nth(0, mr);
        let vars = nth(1, mr);
        let st1 = xa_air_rt_push_inst(xa_air_mk_inst(dsts, "call", ops, None, None, None), nth(2, mr));
        xa_air_rt_bind_list_slots(vars, st1)
    } else if (kind == sym("let-mv-clo")) {
        let bs = nth(0, extra);
        let ops = xa_air_rt_collect_ops(vals, None);
        let mr = xa_air_rt_fresh_mv_dsts(bs, "mv_", st, None, None);
        let dsts = nth(0, mr);
        let vars = nth(1, mr);
        let st1 = xa_air_rt_push_inst(xa_air_mk_inst(dsts, "call.clo", ops, None, None, None), nth(2, mr));
        xa_air_rt_bind_list_slots(vars, st1)
    } else if (kind == sym("sys-void")) {
        let ops = xa_air_rt_collect_ops(vals, None);
        if al_truthy(&(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(st)))) {
            let pnm = xa_air_rt_sys_pal_name(extra);
            let h = xa_sb_get(pnm, xa_air_rt_st_sigs(st));
            let rets = (if h.is_none() { None } else { tail(h) });
            if pairp(rets) {
                tail(xa_air_rt_emit1("sv_", head(rets), "call", cons(vec![sym("imm-sym"), pnm], ops), st))
            } else {
                xa_air_rt_emit0("call", cons(vec![sym("imm-sym"), pnm], ops), st)
            }
        } else {
            tail(xa_air_rt_emit1("sv_", "i64", "l.sys", cons(vec![sym("imm-sym"), extra], ops), st))
        }
    } else if (kind == sym("call-ext-void")) {
        let csym = nth(0, extra);
        let nfixed = nth(1, extra);
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit0("call.ext", cons(vec![sym("imm-sym"), csym], cons(vec![sym("imm-i"), nfixed], ops)), st)
    } else if (kind == sym("call-ext-raw-void")) {
        let csym = nth(0, extra);
        let nfixed = nth(1, extra);
        let ops = xa_air_rt_collect_ops(vals, None);
        xa_air_rt_emit0("call.ext.raw", cons(vec![sym("imm-sym"), csym], cons(vec![sym("imm-i"), nfixed], ops)), st)
    } else if (kind == sym("call-void")) {
        let fnm = extra;
        let h = xa_sb_get(fnm, xa_air_rt_st_sigs(st));
        let rets = (if h.is_none() { None } else { tail(h) });
        let ops = xa_air_rt_collect_ops(vals, None);
        if al_truthy(&(xa_air_rt_nogc_ext_p(fnm))) {
            xa_air_rt_emit0_attrs("call.rt", cons(vec![sym("imm-sym"), fnm], ops), vec![vec!["nogc", true], vec!["eff", 3]], st)
        } else if pairp(rets) {
            tail(xa_air_rt_emit1("cv_", head(rets), "call", cons(vec![sym("imm-sym"), fnm], ops), st))
        } else {
            xa_air_rt_emit0("call", cons(vec![sym("imm-sym"), fnm], ops), st)
        }
    } else if (kind == sym("call-clo-void")) {
        let ops = xa_air_rt_collect_ops(vals, None);
        tail(xa_air_rt_emit1("cv_", "val", "call.clo", ops, st))
    } else if (kind == sym("ret")) {
        xa_air_rt_close_blk(xa_air_mk_term("ret", xa_air_rt_collect_ops(vals, None), None, None), st)
    } else if (kind == sym("tailcall")) {
        let ops = xa_air_rt_collect_ops(vals, None);
        if al_truthy(&(xa_air_rt_nogc_ext_p(extra))) {
            xa_air_rt_close_blk(xa_air_mk_term(
                "tailcall.rt",
                cons(vec![sym("imm-sym"), extra], ops),
                None,
                vec![vec!["nogc", true], vec!["eff", 3]]
            ), st)
        } else {
            xa_air_rt_close_blk(xa_air_mk_term("tailcall", cons(vec![sym("imm-sym"), extra], ops), None, None), st)
        }
    } else if (kind == sym("tailcall-clo")) {
        xa_air_rt_close_blk(xa_air_mk_term("tailcall.clo", xa_air_rt_collect_ops(vals, None), None, None), st)
    } else if (kind == sym("vstore")) {
        xa_air_rt_emit0("v.store", vec![vec![sym("imm-type"), extra], head(nth(0, vals)), head(nth(1, vals)), head(nth(2, vals))], st)
    } else {
        panic!("{}", "xa-air-rt: unknown stmt call kind");
    }
}

/// Tail-recursive CPS trampoline dispatching statement, expression, value-continuation, and unit-continuation steps.
pub fn xa_air_rt_step(task: Val, kstk: Val, st: Val) -> Val {
    let tag = head(task);
    if al_eq(tag, sym("unit")) {
        xa_air_rt_apply_k_unit(kstk, st)
    } else if al_eq(tag, sym("val")) {
        xa_air_rt_apply_k_val(nth(1, task), kstk, st)
    } else if al_eq(tag, sym("expr")) {
        xa_air_rt_step_expr(nth(1, task), kstk, st)
    } else if al_eq(tag, sym("stmt")) {
        if (!al_truthy(&(xa_air_rt_st_open_p(st)))) {
            xa_air_rt_apply_k_unit(kstk, st)
        } else {
            xa_air_rt_step_stmt(nth(1, task), kstk, st)
        }
    } else {
        panic!("{}", "xa-air-rt: invalid CPS task");
    }
}

/// Resumes unit-returning continuations for sequencing, lexical scope exit, statement if-joins, and while exits.
pub fn xa_air_rt_apply_k_unit(kstk: Val, st: Val) -> Val {
    if kstk.is_none() {
        st
    } else {
        let k = head(kstk);
        let krem = tail(kstk);
        let kt = head(k);
        if al_eq(kt, sym("k-seq")) {
            let stmts = nth(1, k);
            if (stmts.is_none() || (!al_truthy(&(xa_air_rt_st_open_p(st))))) {
                xa_air_rt_apply_k_unit(krem, st)
            } else {
                xa_air_rt_step(vec![sym("stmt"), head(stmts)], cons(vec![sym("k-seq"), tail(stmts)], krem), st)
            }
        } else if al_eq(kt, sym("k-let-end")) {
            let saved_env = nth(1, k);
            let saved_asids = nth(2, k);
            xa_air_rt_apply_k_unit(krem, xa_air_rt_st_set_vars(st, xa_air_rt_st_sid(st), saved_env, xa_air_rt_st_stys(st), xa_air_rt_st_svals(st), saved_asids))
        } else if al_eq(kt, sym("k-if-then")) {
            let else_s = nth(1, k);
            let has_else = nth(2, k);
            let pre_sids = nth(3, k);
            let pre_vals = nth(4, k);
            let else_b = nth(6, k);
            let then_open = xa_air_rt_st_open_p(st);
            let then_end_b = xa_air_rt_st_bname(st);
            let then_end_vals = xa_air_rt_st_svals(st);
            if (!al_truthy(&(has_else))) {
                if (!al_truthy(&(then_open))) {
                    let st1 = xa_air_rt_st_set_svals(st, pre_vals);
                    xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(else_b, None, None, st1))
                } else {
                    let jr = xa_air_rt_fresh_blk("ifj_", st);
                    let join_b = head(jr);
                    let st1 = tail(jr);
                    let diff_sids = xa_air_rt_diff_sids_loop(pre_sids, pre_vals, then_end_vals, None);
                    let then_args = xa_air_rt_sids_ops(diff_sids, then_end_vals, None);
                    let false_args = xa_air_rt_sids_ops(diff_sids, pre_vals, None);
                    let st2 = xa_air_rt_close_with_jump(join_b, then_args, st1);
                    let st3 = xa_air_rt_open_blk(else_b, None, None, st2);
                    let st4 = xa_air_rt_close_with_jump(join_b, false_args, st3);
                    let jpr = xa_air_rt_mk_blk_params(diff_sids, "jp_", xa_air_rt_st_stys(st4), st4, None, pre_vals);
                    xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, nth(0, jpr), None, xa_air_rt_st_set_svals(nth(2, jpr), nth(1, jpr))))
                }
            } else {
                let st0 = (if al_truthy(&(then_open)) { xa_air_rt_close_with_jump("__pending__", None, st) } else { st });
                let st1 = xa_air_rt_open_blk(else_b, None, None, xa_air_rt_st_set_svals(st0, pre_vals));
                xa_air_rt_step(vec![sym("stmt"), else_s], cons(vec![sym("k-if-else"), pre_sids, pre_vals, then_open, then_end_b, then_end_vals], krem), st1)
            }
        } else {
            xa_air_rt_apply_k_unit_join(kt, k, krem, st)
        }
    }
}

/// Resumes the if-join unit continuations of xa-air-rt-apply-k-unit: else-branch joins, cond-chain steps and if entries.
// local
fn xa_air_rt_apply_k_unit_join(kt: Val, k: Val, krem: Val, st: Val) -> Val {
    if al_eq(kt, sym("k-if-else")) {
        let pre_sids = nth(1, k);
        let pre_vals = nth(2, k);
        let then_open = nth(3, k);
        let then_end_b = nth(4, k);
        let then_end_vals = nth(5, k);
        let else_open = xa_air_rt_st_open_p(st);
        let else_end_b = xa_air_rt_st_bname(st);
        let else_end_vals = xa_air_rt_st_svals(st);
        if ((!al_truthy(&(then_open))) && (!al_truthy(&(else_open)))) {
            xa_air_rt_apply_k_unit(krem, st)
        } else if (al_truthy(&(then_open)) && (!al_truthy(&(else_open)))) {
            let jr = xa_air_rt_fresh_blk("ifj_", st);
            let join_b = head(jr);
            let st1 = tail(jr);
            let nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st1), then_end_b, join_b, None);
            let st2 = xa_air_rt_st_set_blk(st1, None, None, None, None, None, nfblks);
            let st3 = xa_air_rt_st_set_svals(st2, then_end_vals);
            xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, None, None, st3))
        } else if ((!al_truthy(&(then_open))) && al_truthy(&(else_open))) {
            let jr = xa_air_rt_fresh_blk("ifj_", st);
            let join_b = head(jr);
            let st1 = tail(jr);
            let st2 = xa_air_rt_close_with_jump(join_b, None, st1);
            let st3 = xa_air_rt_st_set_svals(st2, else_end_vals);
            xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, None, None, st3))
        } else {
            let jr = xa_air_rt_fresh_blk("ifj_", st);
            let join_b = head(jr);
            let st1 = tail(jr);
            let diff_sids = xa_air_rt_diff_sids_loop(pre_sids, then_end_vals, else_end_vals, None);
            let then_args = xa_air_rt_sids_ops(diff_sids, then_end_vals, None);
            let else_args = xa_air_rt_sids_ops(diff_sids, else_end_vals, None);
            let st2 = xa_air_rt_close_with_jump(join_b, else_args, st1);
            let nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st2), then_end_b, join_b, then_args);
            let st3 = xa_air_rt_st_set_blk(st2, None, None, None, None, None, nfblks);
            let jpr = xa_air_rt_mk_blk_params(diff_sids, "jp_", xa_air_rt_st_stys(st3), st3, None, then_end_vals);
            xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(join_b, nth(0, jpr), None, xa_air_rt_st_set_svals(nth(2, jpr), nth(1, jpr))))
        }
    } else if al_eq(kt, sym("k-cond-next")) {
        let mid_b = nth(1, k);
        let rest_e = nth(2, k);
        let tb = nth(3, k);
        let targs = nth(4, k);
        let fb = nth(5, k);
        let fargs = nth(6, k);
        xa_air_rt_step_cond(rest_e, tb, targs, fb, fargs, krem, xa_air_rt_open_blk(mid_b, None, None, st))
    } else if al_eq(kt, sym("k-if-enter")) {
        let then_s = nth(1, k);
        let else_s = nth(2, k);
        let has_else = nth(3, k);
        let pre_sids = nth(4, k);
        let pre_vals = nth(5, k);
        let then_b = nth(6, k);
        let else_b = nth(7, k);
        xa_air_rt_step(vec![sym("stmt"), then_s], cons(vec![sym("k-if-then"), else_s, has_else, pre_sids, pre_vals, then_b, else_b], krem), xa_air_rt_open_blk(then_b, None, None, st))
    } else if al_eq(kt, sym("k-if-expr-enter")) {
        let then_e = nth(1, k);
        let else_e = nth(2, k);
        let pre_sids = nth(3, k);
        let pre_vals = nth(4, k);
        let then_b = nth(5, k);
        let else_b = nth(6, k);
        xa_air_rt_step(vec![sym("expr"), then_e], cons(vec![sym("k-if-expr-then"), else_e, else_b, pre_sids, pre_vals], krem), xa_air_rt_open_blk(then_b, None, None, st))
    } else {
        xa_air_rt_apply_k_unit_loop(kt, k, krem, st)
    }
}

/// Resumes the while-loop unit continuations of xa-air-rt-apply-k-unit (body entry and back-edge/exit); errors on any other kont.
// local
fn xa_air_rt_apply_k_unit_loop(kt: Val, k: Val, krem: Val, st: Val) -> Val {
    if al_eq(kt, sym("k-while-enter")) {
        let hdr_b = nth(1, k);
        let body_b = nth(2, k);
        let after_b = nth(3, k);
        let mut_sids = nth(4, k);
        let after_params = nth(5, k);
        let after_svals = nth(6, k);
        let saved_loops = nth(7, k);
        let body = nth(8, k);
        let has_brk = nth(9, k);
        let loop_rec = vec![hdr_b, after_b, mut_sids];
        let st2 = xa_air_rt_open_blk(body_b, None, None, xa_air_rt_st_set_loops(st, cons(loop_rec, saved_loops)));
        xa_air_rt_step(vec![sym("stmt"), cons(sym("progn"), body)], cons(
            vec![
                sym("k-while-body-end"),
                hdr_b,
                after_b,
                mut_sids,
                after_params,
                after_svals,
                saved_loops,
                has_brk
            ],
            krem
        ), st2)
    } else if al_eq(kt, sym("k-while-body-end")) {
        let hdr_b = nth(1, k);
        let after_b = nth(2, k);
        let mut_sids = nth(3, k);
        let after_params = nth(4, k);
        let after_svals = nth(5, k);
        let saved_loops = nth(6, k);
        let has_brk = nth(7, k);
        let st0 = xa_air_rt_st_set_loops(st, saved_loops);
        let st1 = if al_truthy(&(xa_air_rt_st_open_p(st0))) {
            xa_air_rt_close_with_jump(hdr_b, xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st0), None), st0)
        } else {
            st0
        };
        if al_truthy(&(has_brk)) {
            xa_air_rt_apply_k_unit(krem, xa_air_rt_open_blk(after_b, after_params, None, xa_air_rt_st_set_svals(st1, after_svals)))
        } else {
            xa_air_rt_apply_k_unit(krem, st1)
        }
    } else {
        panic!("{}", "xa-air-rt: unexpected unit kont");
    }
}

/// Resumes value-receiving continuations for argument evaluation, n-ary folds, short-circuit logic, set!, let, if, and while.
pub fn xa_air_rt_apply_k_val(val_pair: Val, kstk: Val, st: Val) -> Val {
    let k = head(kstk);
    let krem = tail(kstk);
    let kt = head(k);
    let op = head(val_pair);
    let ty = tail(val_pair);
    if al_eq(kt, sym("k-args")) {
        let fn_kind = nth(1, k);
        let extra = nth(2, k);
        let rem_exprs = nth(3, k);
        let acc_pairs = cons(val_pair, nth(4, k));
        let is_stmt = nth(5, k);
        if pairp(rem_exprs) {
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-args"), fn_kind, extra, tail(rem_exprs), acc_pairs, is_stmt], krem), st)
        } else {
            let vals = reverse(acc_pairs);
            if al_truthy(&(is_stmt)) {
                xa_air_rt_apply_k_unit(krem, xa_air_rt_finish_stmt_call(fn_kind, extra, vals, st))
            } else {
                let res = xa_air_rt_finish_expr_call(fn_kind, extra, vals, st);
                xa_air_rt_apply_k_val(head(res), krem, tail(res))
            }
        }
    } else if al_eq(kt, sym("k-fold")) {
        let air_op = nth(1, k);
        let out_ty = nth(2, k);
        let rem_exprs = nth(3, k);
        let prev_pair = nth(4, k);
        let res = if prev_pair.is_none() {
            cons(val_pair, st)
        } else {
            xa_air_rt_emit1("fl_", out_ty, air_op, vec![head(prev_pair), op], st)
        };
        if pairp(rem_exprs) {
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-fold"), air_op, out_ty, tail(rem_exprs), head(res)], krem), tail(res))
        } else {
            xa_air_rt_apply_k_val(head(res), krem, tail(res))
        }
    } else if al_eq(kt, sym("k-and-first")) {
        let rem_exprs = nth(1, k);
        if rem_exprs.is_none() {
            xa_air_rt_apply_k_val(val_pair, krem, st)
        } else if (ty == "b1") {
            let brt = xa_air_rt_fresh_blk("andt_", st);
            let tb = head(brt);
            let brj = xa_air_rt_fresh_blk("andj_", tail(brt));
            let jb = head(brj);
            let __th_1 = brj;
            let __th_2 = tail(__th_1);
            let __th_3 = xa_air_rt_close_blk(xa_air_mk_term(
                "br",
                vec![op, vec![sym("blk-ref"), tb, None], vec![sym("blk-ref"), jb, vec![op]]],
                None,
                None
            ), __th_2);
            let __th_4 = xa_air_rt_open_blk(tb, None, None, __th_3);
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-logic-rest"), sym("and"), tail(rem_exprs), jb], krem), __th_4)
        } else {
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-fold"), "l.and", ty, tail(rem_exprs), val_pair], krem), st)
        }
    } else {
        xa_air_rt_apply_k_val_logic(kt, k, krem, op, ty, val_pair, st)
    }
}

/// Resumes the short-circuit or and logic-chain value continuations of xa-air-rt-apply-k-val, plus set! stores.
// local
fn xa_air_rt_apply_k_val_logic(kt: Val, k: Val, krem: Val, op: Val, ty: Val, val_pair: Val, st: Val) -> Val {
    if al_eq(kt, sym("k-or-first")) {
        let rem_exprs = nth(1, k);
        if rem_exprs.is_none() {
            xa_air_rt_apply_k_val(val_pair, krem, st)
        } else if (ty == "b1") {
            let brf = xa_air_rt_fresh_blk("orf_", st);
            let fb = head(brf);
            let brj = xa_air_rt_fresh_blk("orj_", tail(brf));
            let jb = head(brj);
            let __th_1 = brj;
            let __th_2 = tail(__th_1);
            let __th_3 = xa_air_rt_close_blk(xa_air_mk_term(
                "br",
                vec![op, vec![sym("blk-ref"), jb, vec![op]], vec![sym("blk-ref"), fb, None]],
                None,
                None
            ), __th_2);
            let __th_4 = xa_air_rt_open_blk(fb, None, None, __th_3);
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-logic-rest"), sym("or"), tail(rem_exprs), jb], krem), __th_4)
        } else {
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-fold"), "l.or", ty, tail(rem_exprs), val_pair], krem), st)
        }
    } else if al_eq(kt, sym("k-logic-rest")) {
        let lkind = nth(1, k);
        let rem_exprs = nth(2, k);
        let jb = nth(3, k);
        if rem_exprs.is_none() {
            let vr = xa_air_rt_fresh_val("lg_", st);
            let vn = head(vr);
            let __th_1 = xa_air_rt_close_with_jump(jb, vec![op], tail(vr));
            let __th_2 = xa_air_rt_open_blk(jb, vec![vec![vn, "b1", None]], None, __th_1);
            xa_air_rt_apply_k_val(cons(vec![sym("var"), vn], "b1"), krem, __th_2)
        } else {
            let brn = xa_air_rt_fresh_blk("lgn_", st);
            let nb = head(brn);
            let st1 = tail(brn);
            let tref = if al_eq(lkind, sym("and")) {
                vec![sym("blk-ref"), nb, None]
            } else {
                vec![sym("blk-ref"), jb, vec![op]]
            };
            let fref = if al_eq(lkind, sym("and")) {
                vec![sym("blk-ref"), jb, vec![op]]
            } else {
                vec![sym("blk-ref"), nb, None]
            };
            let __th_1 = st1;
            let __th_2 = xa_air_rt_close_blk(xa_air_mk_term("br", vec![op, tref, fref], None, None), __th_1);
            let __th_3 = xa_air_rt_open_blk(nb, None, None, __th_2);
            xa_air_rt_step(vec![sym("expr"), head(rem_exprs)], cons(vec![sym("k-logic-rest"), lkind, tail(rem_exprs), jb], krem), __th_3)
        }
    } else if al_eq(kt, sym("k-set")) {
        let nm = nth(1, k);
        let h = xa_sb_get(nm, xa_air_rt_st_env(st));
        let sid = (if h.is_none() { panic!("{}", concat("xa-air-rt: set! unbound ", nm)) } else { tail(h) });
        let st1 = xa_air_rt_st_set_svals(st, xa_sb_put(sid, op, xa_air_rt_st_svals(st)));
        xa_air_rt_apply_k_unit(krem, st1)
    } else {
        xa_air_rt_apply_k_val_bind(kt, k, krem, op, ty, val_pair, st)
    }
}

/// Resumes the let-binding, branch-condition and if-expression value continuations of xa-air-rt-apply-k-val;
/// errors on any other kont.
// local
fn xa_air_rt_apply_k_val_bind(kt: Val, k: Val, krem: Val, op: Val, ty: Val, val_pair: Val, st: Val) -> Val {
    if al_eq(kt, sym("k-let-step")) {
        let is_seq = nth(1, k);
        let rem_bs = nth(2, k);
        let done_bs = cons(vec![nth(7, k), nth(8, k), op], nth(3, k));
        let body = nth(4, k);
        let saved_env = nth(5, k);
        let saved_asids = nth(6, k);
        let st1 = (if al_truthy(&(is_seq)) { xa_air_rt_bind_slot(nth(7, k), nth(8, k), op, st) } else { st });
        if pairp(rem_bs) {
            let nb = head(rem_bs);
            let nnm = xa_air_ident_str(nth(0, nb));
            let nty = xa_air_rt_parse_ty(nth(1, nb));
            xa_air_rt_step(vec![sym("expr"), nth(2, nb)], cons(
                vec![sym("k-let-step"), is_seq, tail(rem_bs), done_bs, body, saved_env, saved_asids, nnm, nty],
                krem
            ), st1)
        } else {
            let st2 = (if al_truthy(&(is_seq)) { st1 } else { xa_air_rt_bind_list_slots(reverse(done_bs), st1) });
            xa_air_rt_step(vec![sym("stmt"), cons(sym("progn"), body)], cons(vec![sym("k-let-end"), saved_env, saved_asids], krem), st2)
        }
    } else if al_eq(kt, sym("k-br-cond")) {
        let tb = nth(1, k);
        let targs = nth(2, k);
        let fb = nth(3, k);
        let fargs = nth(4, k);
        xa_air_rt_apply_k_unit(krem, xa_air_rt_close_blk(xa_air_mk_term(
            "br",
            vec![op, vec![sym("blk-ref"), tb, targs], vec![sym("blk-ref"), fb, fargs]],
            None,
            None
        ), st))
    } else if al_eq(kt, sym("k-if-expr-then")) {
        let else_e = nth(1, k);
        let else_b = nth(2, k);
        let pre_sids = nth(3, k);
        let pre_vals = nth(4, k);
        let then_end_b = xa_air_rt_st_bname(st);
        let then_end_vals = xa_air_rt_st_svals(st);
        let st0 = xa_air_rt_close_with_jump("__pending__", None, st);
        let st1 = xa_air_rt_open_blk(else_b, None, None, xa_air_rt_st_set_svals(st0, pre_vals));
        xa_air_rt_step(vec![sym("expr"), else_e], cons(vec![sym("k-if-expr-else"), pre_sids, pre_vals, then_end_b, then_end_vals, val_pair], krem), st1)
    } else if al_eq(kt, sym("k-if-expr-else")) {
        let pre_sids = nth(1, k);
        let pre_vals = nth(2, k);
        let then_end_b = nth(3, k);
        let then_end_vals = nth(4, k);
        let then_pair = nth(5, k);
        let then_op = head(then_pair);
        let rty = tail(then_pair);
        let jr = xa_air_rt_fresh_blk("iej_", st);
        let join_b = head(jr);
        let st1 = tail(jr);
        let diff_sids = xa_air_rt_diff_sids_loop(pre_sids, then_end_vals, xa_air_rt_st_svals(st1), None);
        let then_args = cons(then_op, xa_air_rt_sids_ops(diff_sids, then_end_vals, None));
        let else_args = cons(op, xa_air_rt_sids_ops(diff_sids, xa_air_rt_st_svals(st1), None));
        let st2 = xa_air_rt_close_with_jump(join_b, else_args, st1);
        let nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(st2), then_end_b, join_b, then_args);
        let st3 = xa_air_rt_st_set_blk(st2, None, None, None, None, None, nfblks);
        let vr = xa_air_rt_fresh_val("ie_", st3);
        let rvn = head(vr);
        let jpr = xa_air_rt_mk_blk_params(diff_sids, "jep_", xa_air_rt_st_stys(tail(vr)), tail(vr), None, then_end_vals);
        let jparams = cons(vec![rvn, rty, None], nth(0, jpr));
        let st4 = xa_air_rt_open_blk(join_b, jparams, None, xa_air_rt_st_set_svals(nth(2, jpr), nth(1, jpr)));
        xa_air_rt_apply_k_val(cons(vec![sym("var"), rvn], rty), krem, st4)
    } else {
        panic!("{}", "xa-air-rt: unexpected val kont");
    }
}

/// Commits a batch of evaluated (name ty operand) bindings into the lexical environment (parallel let / let-mv).
pub fn xa_air_rt_bind_list_slots(items: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else {
        let it = head(items);
        xa_air_rt_bind_list_slots(tail(items), xa_air_rt_bind_slot(nth(0, it), nth(1, it), nth(2, it), st))
    }
}

/// Evaluates an argument expression list left-to-right in CPS before finalizing a statement or expression call.
pub fn xa_air_rt_eval_args(kind: Val, extra: Val, exprs: Val, is_stmt: Val, kstk: Val, st: Val) -> Val {
    if exprs.is_none() {
        if al_truthy(&(is_stmt)) {
            xa_air_rt_apply_k_unit(kstk, xa_air_rt_finish_stmt_call(kind, extra, None, st))
        } else {
            let res = xa_air_rt_finish_expr_call(kind, extra, None, st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        }
    } else {
        xa_air_rt_step(vec![sym("expr"), head(exprs)], cons(vec![sym("k-args"), kind, extra, tail(exprs), None, is_stmt], kstk), st)
    }
}

/// Lowers one value-producing Alien-S v2 expression (literals, vars, TC/heap regs, ALU, loads, calls, if-expr) via CPS.
pub fn xa_air_rt_step_expr(form: Val, kstk: Val, st: Val) -> Val {
    if f64p(form) {
        xa_air_rt_apply_k_val(cons(vec![sym("imm-f"), f64_to_str(form)], "f64"), kstk, st)
    } else if numberp(form) {
        xa_air_rt_apply_k_val(cons(vec![sym("imm-i"), form], "i64"), kstk, st)
    } else if symbolp(form) {
        let nm = symbol_to_string(form);
        let res = xa_air_rt_eval_var(nm, st);
        xa_air_rt_apply_k_val(res, kstk, st)
    } else if stringp(form) {
        let res = xa_air_rt_emit1("cs_", "val", "h.const", vec![vec![sym("imm-str"), form]], st);
        xa_air_rt_apply_k_val(head(res), kstk, tail(res))
    } else if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))))) {
        panic!("{}", "xa-air-rt: invalid expr");
    } else {
        let hd = xa_air_rt_kw_str(head(form));
        if (hd == "nil") {
            let res = xa_air_rt_emit1("cn_", "val", "h.const", vec![vec![sym("imm-nil")]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "true") {
            let res = xa_air_rt_emit1("ct_", "val", "h.const", vec![vec![sym("imm-t")]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "f") {
            let fr = xa_air_parse_operand_f(nth(1, form));
            if al_truthy(&(xa_air_err_p(fr))) {
                panic!("{}", tail(fr));
            } else {
                xa_air_rt_apply_k_val(cons(tail(fr), "f64"), kstk, st)
            }
        } else if (hd == "arch-id") {
            let aid = if al_truthy(&(xa_air_rt_in_list_p("aarch64", xa_air_rt_target_chain(xa_air_rt_st_target(st))))) {
                1
            } else {
                0
            };
            xa_air_rt_apply_k_val(cons(vec![sym("imm-i"), aid], "i64"), kstk, st)
        } else if (hd == "alloca") {
            let sz = nth(1, form);
            if (numberp(sz) && (!f64p(sz))) {
                xa_air_rt_eval_args(sym("alloca"), None, vec![sz], None, kstk, st)
            } else {
                panic!("{}", "xa-air-rt: alloca size must be integer constant");
            }
        } else if (hd == "sym") {
            let sn = xa_air_rt_lbl_str(nth(1, form));
            let res = xa_air_rt_emit1("cs_", "val", "h.const", vec![vec![sym("imm-sym"), sn]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "data") {
            let dn = xa_air_rt_lbl_str(nth(1, form));
            let res = xa_air_rt_emit1("cd_", "val", "h.const", vec![vec![sym("imm-data"), dn]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "hp-get") {
            let res = xa_air_rt_emit1("hp_", "i64", "l.hp.get", None, st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "hl-get") {
            let res = xa_air_rt_emit1("hl_", "i64", "l.hl.get", None, st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "fp-get") {
            let res = xa_air_rt_emit1("fp_", "i64", "l.fp.get", None, st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "cycles") {
            let res = xa_air_rt_emit1("cy_", "i64", "l.cycles", None, st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "clo-self") {
            let res = xa_air_rt_emit1("cs_", "val", "l.clo.self", None, st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "sym-addr") {
            let lbl = xa_air_rt_lbl_str(nth(1, form));
            let res = xa_air_rt_emit1("sa_", "i64", "l.sym.addr", vec![vec![sym("imm-sym"), lbl]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else if (hd == "tc-load") {
            let sname = xa_air_rt_kw_str(nth(1, form));
            let sty = xa_air_rt_tc_slot_ty(sname);
            let res = xa_air_rt_emit1("tc_", sty, "l.tc.load", vec![vec![sym("imm-type"), sty], vec![sym("imm-sym"), sname]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else {
            xa_air_rt_step_expr_alu(hd, form, kstk, st)
        }
    }
}

/// Lowers the conversion, unary, ALU, comparison, select and fma expression ops of xa-air-rt-step-expr.
// local
fn xa_air_rt_step_expr_alu(hd: Val, form: Val, kstk: Val, st: Val) -> Val {
    if ((hd == "val->i64") ||
        (hd == "i64->val") ||
        (hd == "ptr->i64") ||
        (hd == "i64->ptr") ||
        (hd == "fix-word") ||
        (hd == "neg") ||
        (hd == "not") ||
        (hd == "fsqrt") ||
        (hd == "ffloor") ||
        (hd == "fceil") ||
        (hd == "ftrunc") ||
        (hd == "i64->f64") ||
        (hd == "f64->i64") ||
        (hd == "f32->f64") ||
        (hd == "f64->f32") ||
        (hd == "popcnt") ||
        (hd == "popcnt-swar") ||
        (hd == "clz") ||
        (hd == "ctz") ||
        (hd == "bswap32") ||
        (hd == "bswap64")) {
        xa_air_rt_eval_args(sym("unop"), hd, vec![nth(1, form)], None, kstk, st)
    } else if (hd == "f64->bits") {
        xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "i64"), vec![nth(1, form)], None, kstk, st)
    } else if (hd == "bits->f64") {
        xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "f64"), vec![nth(1, form)], None, kstk, st)
    } else if (hd == "f32->bits") {
        xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "i32"), vec![nth(1, form)], None, kstk, st)
    } else if (hd == "bits->f32") {
        xa_air_rt_eval_args(sym("ty-unop"), cons("l.bitcast", "f32"), vec![nth(1, form)], None, kstk, st)
    } else if ((hd == "zext") || (hd == "sext") || (hd == "trunc")) {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        let aop = concat("l.", hd);
        xa_air_rt_eval_args(sym("ty-unop"), cons(aop, mty), vec![nth(2, form)], None, kstk, st)
    } else if ((hd == "-") && (xa_list_len(form) == 2)) {
        xa_air_rt_eval_args(sym("unop"), "neg", vec![nth(1, form)], None, kstk, st)
    } else if (hd == "and") {
        if tail(form).is_none() {
            let res = xa_air_rt_emit1("tr_", "b1", "l.eq", vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else {
            xa_air_rt_step(vec![sym("expr"), nth(1, form)], cons(vec![sym("k-and-first"), tail(tail(form))], kstk), st)
        }
    } else if (hd == "or") {
        if tail(form).is_none() {
            let res = xa_air_rt_emit1("fl_", "b1", "l.eq", vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]], st);
            xa_air_rt_apply_k_val(head(res), kstk, tail(res))
        } else {
            xa_air_rt_step(vec![sym("expr"), nth(1, form)], cons(vec![sym("k-or-first"), tail(tail(form))], kstk), st)
        }
    } else if (!xa_air_rt_bin_alu_op(hd).is_none()) {
        let aop = xa_air_rt_bin_alu_op(hd);
        if (xa_list_len(form) > 3) {
            xa_air_rt_step(vec![sym("expr"), nth(1, form)], cons(vec![sym("k-fold"), aop, "i64", tail(tail(form)), None], kstk), st)
        } else {
            xa_air_rt_eval_args(sym("binop"), vec![aop, "i64"], vec![nth(1, form), nth(2, form)], None, kstk, st)
        }
    } else if (!xa_air_rt_fbin_op(hd).is_none()) {
        let fpair = xa_air_rt_fbin_op(hd);
        if (xa_list_len(form) > 3) {
            xa_air_rt_step(vec![sym("expr"), nth(1, form)], cons(vec![sym("k-fold"), nth(0, fpair), nth(1, fpair), tail(tail(form)), None], kstk), st)
        } else {
            xa_air_rt_eval_args(sym("binop"), fpair, vec![nth(1, form), nth(2, form)], None, kstk, st)
        }
    } else if (!xa_air_rt_cmp_op(hd).is_none()) {
        xa_air_rt_eval_args(sym("binop"), vec![xa_air_rt_cmp_op(hd), "b1"], vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (!xa_air_rt_fcmp_op(hd).is_none()) {
        xa_air_rt_eval_args(sym("fcmp"), xa_air_rt_fcmp_op(hd), vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (hd == "rotr32") {
        xa_air_rt_eval_args(sym("rotr32"), None, vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (hd == "mulh") {
        xa_air_rt_eval_args(sym("binop"), vec!["l.mulh", "i64"], vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (hd == "umulh") {
        xa_air_rt_eval_args(sym("binop"), vec!["l.umulh", "i64"], vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (hd == "ptr+") {
        xa_air_rt_eval_args(sym("ptr+"), None, vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (hd == "select") {
        if ((xa_list_len(form) == 4) &&
            al_truthy(&(xa_air_rt_b1_expr_p(nth(1, form)))) &&
            al_truthy(&(xa_air_rt_int_lit_p(nth(2, form)))) &&
            al_truthy(&(xa_air_rt_int_lit_p(nth(3, form)))) &&
            (nth(2, form) == 1) &&
            (nth(3, form) == 0)) {
            xa_air_rt_eval_args(sym("ty-unop"), cons("l.zext", "i64"), vec![nth(1, form)], None, kstk, st)
        } else {
            xa_air_rt_eval_args(sym("select"), None, vec![nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
        }
    } else if (hd == "fma") {
        xa_air_rt_eval_args(sym("fma"), "f64", vec![nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "f32-fma") {
        xa_air_rt_eval_args(sym("fma"), "f32", vec![nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "fmsub") {
        xa_air_rt_eval_args(sym("fmsub"), "f64", vec![nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "f32-fmsub") {
        xa_air_rt_eval_args(sym("fmsub"), "f32", vec![nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "f16-widen") {
        xa_air_rt_eval_args(sym("f16"), cons("l.f16.widen", "f32"), vec![nth(1, form)], None, kstk, st)
    } else if (hd == "f16-narrow") {
        xa_air_rt_eval_args(sym("f16"), cons("l.f16.narrow", "i64"), vec![nth(1, form)], None, kstk, st)
    } else {
        xa_air_rt_step_expr_mem(hd, form, kstk, st)
    }
}

/// Lowers the if-expression, slice, load, atomic, call and syscall expression ops of xa-air-rt-step-expr.
// local
fn xa_air_rt_step_expr_mem(hd: Val, form: Val, kstk: Val, st: Val) -> Val {
    if (hd == "if") {
        let ce = nth(1, form);
        let te = nth(2, form);
        let ee = nth(3, form);
        if (al_truthy(&(xa_air_rt_int_lit_p(te))) &&
            al_truthy(&(xa_air_rt_int_lit_p(ee))) &&
            (te == 1) &&
            (ee == 0) &&
            pairp(ce) &&
            al_truthy(&(xa_air_proper_list_p(ce))) &&
            ((!xa_air_rt_cmp_op(xa_air_rt_kw_str(head(ce))).is_none()) ||
                (!xa_air_rt_fcmp_op(xa_air_rt_kw_str(head(ce))).is_none()))) {
            xa_air_rt_eval_args(sym("ty-unop"), cons("l.zext", "i64"), vec![ce], None, kstk, st)
        } else {
            let pre_sids = xa_air_rt_st_asids(st);
            let pre_vals = xa_air_rt_st_svals(st);
            let brt = xa_air_rt_fresh_blk("iet_", st);
            let then_b = head(brt);
            let bre = xa_air_rt_fresh_blk("iee_", tail(brt));
            let else_b = head(bre);
            xa_air_rt_step_cond(ce, then_b, None, else_b, None, cons(vec![sym("k-if-expr-enter"), te, ee, pre_sids, pre_vals, then_b, else_b], kstk), tail(bre))
        }
    } else if (hd == "xa-s-byte-at") {
        xa_air_rt_eval_args(sym("s-byte-at"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    } else if (hd == "xa-s-load-u64") {
        xa_air_rt_eval_args(sym("s-load-u64"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    } else if (hd == "xa-s-load-w") {
        xa_air_rt_eval_args(sym("s-load-w"), vec![nth(1, form), nth(2, form), xa_air_rt_kw_str(nth(3, form))], tail(tail(tail(tail(form)))), None, kstk, st)
    } else if (hd == "xa-s-mmio-load") {
        xa_air_rt_eval_args(sym("s-mmio-load"), nth(1, form), tail(tail(form)), None, kstk, st)
    } else if (hd == "xa-s-atomic-load") {
        xa_air_rt_eval_args(sym("s-atomic-load"), nth(1, form), tail(tail(form)), None, kstk, st)
    } else if (hd == "xa-s-atomic-cas") {
        xa_air_rt_eval_args(sym("s-atomic-cas"), nth(1, form), tail(tail(form)), None, kstk, st)
    } else if (hd == "xa-s-atomic-xadd") {
        xa_air_rt_eval_args(sym("s-atomic-xadd"), nth(1, form), tail(tail(form)), None, kstk, st)
    } else if ((hd == "xa-s-call-leaf") || (hd == "xa-s-call-leaf-sync")) {
        xa_air_rt_eval_args(sym("s-call-leaf"), cons(xa_air_rt_lbl_str(nth(1, form)), (hd == "xa-s-call-leaf-sync")), tail(tail(form)), None, kstk, st)
    } else if (hd == "load") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        let fm = xa_air_rt_fold_mem(mty, nth(2, form), nth(3, form));
        if al_eq(head(fm), sym("loadx")) {
            xa_air_rt_eval_args(sym("loadx"), vec![mty, nth(3, fm), nth(4, fm)], vec![nth(1, fm), nth(2, fm)], None, kstk, st)
        } else {
            xa_air_rt_eval_args(sym("load"), mty, vec![nth(1, fm), nth(2, fm)], None, kstk, st)
        }
    } else if (hd == "load-acq") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("load-acq"), mty, vec![nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "load-vol") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("load-vol"), mty, vec![nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "isa") {
        let kind = nth(1, form);
        let has_sr = (kind == "a64-mrs");
        let sr = (if al_truthy(&(has_sr)) { nth(2, form) } else { None });
        let aforms = (if al_truthy(&(has_sr)) { tail(tail(tail(form))) } else { tail(tail(form)) });
        let attrs = xa_air_rt_isa_attrs(kind, sr, st);
        xa_air_rt_eval_args(sym("isa-expr"), attrs, aforms, None, kstk, st)
    } else if (hd == "xadd") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("xadd"), mty, vec![nth(2, form), nth(3, form), nth(4, form)], None, kstk, st)
    } else if (hd == "xchg") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("xchg"), mty, vec![nth(2, form), nth(3, form), nth(4, form)], None, kstk, st)
    } else if (hd == "loadx") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        let sc = nth(4, form);
        let disp = nth(5, form);
        xa_air_rt_eval_args(sym("loadx"), vec![mty, sc, disp], vec![nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "call") {
        xa_air_rt_eval_args(sym("call-expr"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    } else if (hd == "call-clo") {
        xa_air_rt_eval_args(sym("call-clo-expr"), None, tail(form), None, kstk, st)
    } else if (hd == "call-rt") {
        xa_air_rt_eval_args(sym("call-rt-expr"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    } else if (hd == "call-ext") {
        xa_air_rt_eval_args(sym("call-ext-expr"), vec![xa_air_rt_lbl_str(nth(1, form)), nth(2, form), "i64"], tail(tail(tail(form))), None, kstk, st)
    } else if (hd == "call-ext-raw") {
        xa_air_rt_eval_args(sym("call-ext-raw-expr"), vec![xa_air_rt_lbl_str(nth(1, form)), nth(2, form), "i64"], tail(tail(tail(form))), None, kstk, st)
    } else if (hd == "call-ext-ty") {
        xa_air_rt_eval_args(sym("call-ext-expr"), vec![xa_air_rt_lbl_str(nth(2, form)), nth(3, form), xa_air_rt_parse_ty(nth(1, form))], tail(tail(tail(tail(form)))), None, kstk, st)
    } else if (hd == "call-ext-raw-ty") {
        xa_air_rt_eval_args(sym("call-ext-raw-expr"), vec![xa_air_rt_lbl_str(nth(2, form)), nth(3, form), xa_air_rt_parse_ty(nth(1, form))], tail(tail(tail(tail(form)))), None, kstk, st)
    } else if (hd == "sys") {
        xa_air_rt_eval_args(sym("sys-expr"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), None, kstk, st)
    } else {
        xa_air_rt_step_expr_simd(hd, form, kstk, st)
    }
}

/// Lowers the SIMD vector expression ops of xa-air-rt-step-expr; errors on any unsupported op.
// local
fn xa_air_rt_step_expr_simd(hd: Val, form: Val, kstk: Val, st: Val) -> Val {
    if (hd == "vload") {
        xa_air_rt_eval_args(sym("vload"), xa_air_rt_parse_ty(nth(1, form)), vec![nth(2, form), nth(3, form)], None, kstk, st)
    } else if ((hd == "vadd") ||
        (hd == "vmul") ||
        (hd == "veq") ||
        (hd == "vgt") ||
        (hd == "vor") ||
        (hd == "vxor")) {
        xa_air_rt_eval_args(sym("vbin"), (if (hd == "vadd") { "v.add" } else { (if (hd == "vmul") { "v.mul" } else { (if (hd == "vor") { "v.or" } else { (if (hd == "vxor") { "v.xor" } else { (if (hd == "vgt") { "v.cmpgt" } else { "v.cmpeq" }) }) }) }) }), vec![nth(1, form), nth(2, form)], None, kstk, st)
    } else if (hd == "vfma") {
        xa_air_rt_eval_args(sym("vfma"), None, vec![nth(1, form), nth(2, form), nth(3, form)], None, kstk, st)
    } else if (hd == "vbcast") {
        xa_air_rt_eval_args(sym("vbcast"), xa_air_rt_parse_ty(nth(1, form)), vec![nth(2, form)], None, kstk, st)
    } else if (hd == "vzero") {
        let vty = xa_air_rt_parse_ty(nth(1, form));
        let chk = if al_truthy(&(xa_air_v_vec_type_p(vty))) {
            true
        } else {
            panic!("{}", "xa-air-rt: vzero expects (vec ELEM LANES)")
        };
        let z = if al_truthy(&(xa_air_v_float_type_p(nth(1, vty)))) {
            vec![sym("imm-f"), "0.0"]
        } else {
            vec![sym("imm-i"), 0]
        };
        let res = xa_air_rt_emit1("vz_", vty, "v.broadcast", vec![vec![sym("imm-type"), vty], z], st);
        xa_air_rt_apply_k_val(head(res), kstk, tail(res))
    } else if (hd == "vmask") {
        xa_air_rt_eval_args(sym("vmask"), None, vec![nth(1, form)], None, kstk, st)
    } else if (hd == "vred") {
        let rop = (if symbolp(nth(1, form)) { symbol_to_string(nth(1, form)) } else { "" });
        if (!(xa_list_len(form) == 3)) {
            panic!("{}", "xa-air-rt: vred expects (vred OP v)");
        } else if (!((rop == "add") ||
            (rop == "mul") ||
            (rop == "min") ||
            (rop == "max") ||
            (rop == "and") ||
            (rop == "or") ||
            (rop == "xor"))) {
            panic!("{}", "xa-air-rt: vred op must be add, mul, min, max, and, or or xor");
        } else {
            xa_air_rt_eval_args(sym("vred"), rop, vec![nth(2, form)], None, kstk, st)
        }
    } else if (hd == "vwiden") {
        xa_air_rt_eval_args(sym("vwiden"), xa_air_rt_parse_ty(nth(1, form)), vec![nth(2, form)], None, kstk, st)
    } else if (hd == "vget") {
        let k = nth(3, form);
        if (!(numberp(k) && (k >= 0) && (k < 64))) {
            panic!("{}", "xa-air-rt: vget lane/half index must be a literal 0..63");
        } else {
            xa_air_rt_eval_args(sym("vget"), cons(xa_air_rt_parse_ty(nth(1, form)), k), vec![nth(2, form)], None, kstk, st)
        }
    } else {
        panic!("{}", concat("xa-air-rt: unsupported expr op ", (if stringp(hd) { hd } else { format_sexp(form) })));
    }
}

/// Lowers one Alien-S v2 statement (progn, let/let*/let-mv, set!, if/when/unless, while/break/continue, stores, ret/tailcall, impl).
pub fn xa_air_rt_step_stmt(form: Val, kstk: Val, st: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))))) {
        panic!("{}", "xa-air-rt: invalid stmt");
    } else {
        let hd = xa_air_rt_kw_str(head(form));
        if (hd == "progn") {
            xa_air_rt_apply_k_unit(cons(vec![sym("k-seq"), tail(form)], kstk), st)
        } else if ((hd == "let") || (hd == "let*")) {
            let is_seq = (hd == "let*");
            let bs = nth(1, form);
            let body = tail(tail(form));
            let saved_env = xa_air_rt_st_env(st);
            let saved_asids = xa_air_rt_st_asids(st);
            if bs.is_none() {
                xa_air_rt_step(vec![sym("stmt"), cons(sym("progn"), body)], kstk, st)
            } else {
                let b0 = head(bs);
                let nm0 = xa_air_ident_str(nth(0, b0));
                let ty0 = xa_air_rt_parse_ty(nth(1, b0));
                xa_air_rt_step(vec![sym("expr"), nth(2, b0)], cons(vec![sym("k-let-step"), is_seq, tail(bs), None, body, saved_env, saved_asids, nm0, ty0], kstk), st)
            }
        } else if (hd == "let-mv") {
            let bs = xa_air_rt_parse_mv_bindings(nth(1, form), None);
            let expr = nth(2, form);
            let body = tail(tail(tail(form)));
            let saved_env = xa_air_rt_st_env(st);
            let saved_asids = xa_air_rt_st_asids(st);
            let kstk1 = cons(vec![sym("k-seq"), body], cons(vec![sym("k-let-end"), saved_env, saved_asids], kstk));
            let ehd = if (pairp(expr) && al_truthy(&(xa_air_proper_list_p(expr)))) {
                xa_air_rt_kw_str(head(expr))
            } else {
                panic!("{}", "xa-air-rt: let-mv expr must be a form")
            };
            if (ehd == "add-ovf") {
                xa_air_rt_eval_args(sym("let-mv"), vec![bs, "l.add.ovf", None, None], vec![nth(1, expr), nth(2, expr)], true, kstk1, st)
            } else if (ehd == "sub-ovf") {
                xa_air_rt_eval_args(sym("let-mv"), vec![bs, "l.sub.ovf", None, None], vec![nth(1, expr), nth(2, expr)], true, kstk1, st)
            } else if (ehd == "mul-ovf") {
                xa_air_rt_eval_args(sym("let-mv"), vec![bs, "l.mul.ovf", None, None], vec![nth(1, expr), nth(2, expr)], true, kstk1, st)
            } else if (ehd == "cas") {
                let mty = xa_air_rt_parse_ty(nth(1, expr));
                xa_air_rt_eval_args(sym("let-mv"), vec![bs, "l.cas", mty, vec![vec!["ord", "sc"]]], vec![nth(2, expr), nth(3, expr), nth(4, expr), nth(5, expr)], true, kstk1, st)
            } else if (ehd == "call") {
                xa_air_rt_eval_args(sym("let-mv-call"), vec![bs, xa_air_rt_lbl_str(nth(1, expr))], tail(tail(expr)), true, kstk1, st)
            } else if (ehd == "call-clo") {
                xa_air_rt_eval_args(sym("let-mv-clo"), vec![bs], tail(expr), true, kstk1, st)
            } else if (ehd == "isa") {
                let kind = nth(1, expr);
                let attrs = xa_air_rt_isa_attrs(kind, None, st);
                xa_air_rt_eval_args(sym("let-mv"), vec![bs, "l.isa", None, attrs], tail(tail(expr)), true, kstk1, st)
            } else {
                panic!("{}", concat("xa-air-rt: unsupported let-mv expr ", (if stringp(ehd) { ehd } else { format_sexp(expr) })));
            }
        } else if (hd == "set!") {
            let nm = xa_air_ident_str(nth(1, form));
            xa_air_rt_step(vec![sym("expr"), nth(2, form)], cons(vec![sym("k-set"), nm], kstk), st)
        } else if (hd == "if") {
            let n = xa_list_len(form);
            let cond_e = nth(1, form);
            let then_s = nth(2, form);
            let has_else = (n >= 4);
            let else_s = (if al_truthy(&(has_else)) { nth(3, form) } else { None });
            let pre_sids = xa_air_rt_st_asids(st);
            let pre_vals = xa_air_rt_st_svals(st);
            let brt = xa_air_rt_fresh_blk("ift_", st);
            let then_b = head(brt);
            let bre = xa_air_rt_fresh_blk("ife_", tail(brt));
            let else_b = head(bre);
            xa_air_rt_step_cond(cond_e, then_b, None, else_b, None, cons(vec![sym("k-if-enter"), then_s, else_s, has_else, pre_sids, pre_vals, then_b, else_b], kstk), tail(bre))
        } else if (hd == "when") {
            xa_air_rt_step_stmt(vec![sym("if"), nth(1, form), cons(sym("progn"), tail(tail(form)))], kstk, st)
        } else if (hd == "unless") {
            xa_air_rt_step_stmt(vec![sym("if"), vec![sym("not"), nth(1, form)], cons(sym("progn"), tail(tail(form)))], kstk, st)
        } else {
            xa_air_rt_step_stmt_ctl(hd, form, kstk, st)
        }
    }
}

/// Lowers the while/break/continue, ret, call and tailcall statements of xa-air-rt-step-stmt.
// local
fn xa_air_rt_step_stmt_ctl(hd: Val, form: Val, kstk: Val, st: Val) -> Val {
    if (hd == "while") {
        let cond_e = nth(1, form);
        let body = tail(tail(form));
        let env = xa_air_rt_st_env(st);
        let mut_sids = xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(body, env, None), None, None);
        let pre_vals = xa_air_rt_st_svals(st);
        let stys = xa_air_rt_st_stys(st);
        let init_args = xa_air_rt_sids_ops(mut_sids, pre_vals, None);
        let is_inf = xa_air_rt_const_true_p(cond_e);
        let has_brk = if al_truthy(&(is_inf)) {
            xa_air_rt_scan_break_loop(body, xa_air_rt_st_target(st))
        } else {
            true
        };
        let brh = xa_air_rt_fresh_blk("wh_", st);
        let hdr_b = head(brh);
        let brb = if al_truthy(&(is_inf)) {
            cons(hdr_b, tail(brh))
        } else {
            xa_air_rt_fresh_blk("wb_", tail(brh))
        };
        let body_b = head(brb);
        let bra = xa_air_rt_fresh_blk("wa_", tail(brb));
        let after_b = head(bra);
        let st1 = xa_air_rt_close_with_jump(hdr_b, init_args, tail(bra));
        let hpr = xa_air_rt_mk_blk_params(mut_sids, "whp_", stys, st1, None, pre_vals);
        let hdr_params = nth(0, hpr);
        let hdr_svals = nth(1, hpr);
        let hdr_ops = xa_air_rt_sids_ops(mut_sids, hdr_svals, None);
        let apr = xa_air_rt_mk_blk_params(mut_sids, "wap_", stys, nth(2, hpr), None, pre_vals);
        let after_params = nth(0, apr);
        let after_svals = nth(1, apr);
        let st2 = xa_air_rt_open_blk(hdr_b, hdr_params, vec!["loop-header"], xa_air_rt_st_set_svals(nth(2, apr), hdr_svals));
        let saved_loops = xa_air_rt_st_loops(st2);
        if al_truthy(&(is_inf)) {
            let loop_rec = vec![hdr_b, after_b, mut_sids];
            let st3 = xa_air_rt_st_set_loops(st2, cons(loop_rec, saved_loops));
            xa_air_rt_step(vec![sym("stmt"), cons(sym("progn"), body)], cons(
                vec![
                    sym("k-while-body-end"),
                    hdr_b,
                    after_b,
                    mut_sids,
                    after_params,
                    after_svals,
                    saved_loops,
                    has_brk
                ],
                kstk
            ), st3)
        } else {
            xa_air_rt_step_cond(cond_e, body_b, None, after_b, hdr_ops, cons(
                vec![
                    sym("k-while-enter"),
                    hdr_b,
                    body_b,
                    after_b,
                    mut_sids,
                    after_params,
                    after_svals,
                    saved_loops,
                    body,
                    true
                ],
                kstk
            ), st2)
        }
    } else if (hd == "break") {
        let loops = xa_air_rt_st_loops(st);
        if loops.is_none() {
            panic!("{}", "xa-air-rt: break outside while");
        } else {
            let lp = head(loops);
            let after_b = nth(1, lp);
            let mut_sids = nth(2, lp);
            let args = xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st), None);
            xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(after_b, args, st))
        }
    } else if (hd == "continue") {
        let loops = xa_air_rt_st_loops(st);
        if loops.is_none() {
            panic!("{}", "xa-air-rt: continue outside while");
        } else {
            let lp = head(loops);
            let hdr_b = nth(0, lp);
            let mut_sids = nth(2, lp);
            let args = xa_air_rt_sids_ops(mut_sids, xa_air_rt_st_svals(st), None);
            xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_with_jump(hdr_b, args, st))
        }
    } else if (hd == "ret") {
        xa_air_rt_eval_args(sym("ret"), None, tail(form), true, kstk, st)
    } else if ((hd == "call") || (hd == "call-void")) {
        xa_air_rt_eval_args(sym("call-void"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), true, kstk, st)
    } else if ((hd == "call-ext") || (hd == "call-ext-void")) {
        xa_air_rt_eval_args(sym("call-ext-void"), vec![xa_air_rt_lbl_str(nth(1, form)), nth(2, form)], tail(tail(tail(form))), true, kstk, st)
    } else if ((hd == "call-ext-raw") || (hd == "call-ext-raw-void")) {
        xa_air_rt_eval_args(sym("call-ext-raw-void"), vec![xa_air_rt_lbl_str(nth(1, form)), nth(2, form)], tail(tail(tail(form))), true, kstk, st)
    } else if (hd == "call-clo") {
        xa_air_rt_eval_args(sym("call-clo-void"), None, tail(form), true, kstk, st)
    } else if (hd == "tailcall") {
        xa_air_rt_eval_args(sym("tailcall"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), true, kstk, st)
    } else if (hd == "tailcall-clo") {
        xa_air_rt_eval_args(sym("tailcall-clo"), None, tail(form), true, kstk, st)
    } else if (hd == "xa-s-byte-put") {
        xa_air_rt_eval_args(sym("s-byte-put"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), true, kstk, st)
    } else if (hd == "xa-s-put-w") {
        xa_air_rt_eval_args(sym("s-put-w"), vec![nth(1, form), nth(2, form), xa_air_rt_kw_str(nth(3, form))], tail(tail(tail(tail(form)))), true, kstk, st)
    } else if (hd == "xa-s-mmio-put") {
        xa_air_rt_eval_args(sym("s-mmio-put"), nth(1, form), tail(tail(form)), true, kstk, st)
    } else if (hd == "xa-s-atomic-store") {
        xa_air_rt_eval_args(sym("s-atomic-store"), nth(1, form), tail(tail(form)), true, kstk, st)
    } else if (hd == "xa-s-atomic-cas") {
        xa_air_rt_eval_args(sym("s-atomic-cas-void"), nth(1, form), tail(tail(form)), true, kstk, st)
    } else if (hd == "xa-s-atomic-xadd") {
        xa_air_rt_eval_args(sym("s-atomic-xadd-void"), nth(1, form), tail(tail(form)), true, kstk, st)
    } else {
        xa_air_rt_step_stmt_mem(hd, form, kstk, st)
    }
}

/// Lowers the store, atomic, fence, memory, syscall, trap, impl and SIMD statements of xa-air-rt-step-stmt;
/// errors on any unsupported op.
// local
fn xa_air_rt_step_stmt_mem(hd: Val, form: Val, kstk: Val, st: Val) -> Val {
    if (hd == "store") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        let fm = xa_air_rt_fold_mem(mty, nth(2, form), nth(3, form));
        if al_eq(head(fm), sym("loadx")) {
            xa_air_rt_eval_args(sym("storex"), vec![mty, nth(3, fm), nth(4, fm)], vec![nth(1, fm), nth(2, fm), nth(4, form)], true, kstk, st)
        } else {
            xa_air_rt_eval_args(sym("store"), mty, vec![nth(1, fm), nth(2, fm), nth(4, form)], true, kstk, st)
        }
    } else if (hd == "store-rel") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("store-rel"), mty, vec![nth(2, form), nth(3, form), nth(4, form)], true, kstk, st)
    } else if (hd == "xadd") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("xadd-void"), mty, vec![nth(2, form), nth(3, form), nth(4, form)], true, kstk, st)
    } else if (hd == "xchg") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        xa_air_rt_eval_args(sym("xchg-void"), mty, vec![nth(2, form), nth(3, form), nth(4, form)], true, kstk, st)
    } else if (hd == "fence") {
        let ord = (if pairp(tail(form)) { xa_air_rt_kw_str(nth(1, form)) } else { "sc" });
        xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0_attrs("l.fence", None, vec![vec!["ord", ord]], st))
    } else if (hd == "spin-hint") {
        xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0("l.spin-hint", None, st))
    } else if (hd == "isa-void") {
        let kind = nth(1, form);
        let has_sr = (kind == "a64-msr");
        let sr = (if al_truthy(&(has_sr)) { nth(2, form) } else { None });
        let aforms = (if al_truthy(&(has_sr)) { tail(tail(tail(form))) } else { tail(tail(form)) });
        let attrs = xa_air_rt_isa_attrs(kind, sr, st);
        xa_air_rt_eval_args(sym("isa-void"), attrs, aforms, true, kstk, st)
    } else if (hd == "storex") {
        let mty = xa_air_rt_parse_ty(nth(1, form));
        let sc = nth(4, form);
        let disp = nth(5, form);
        xa_air_rt_eval_args(sym("storex"), vec![mty, sc, disp], vec![nth(2, form), nth(3, form), nth(6, form)], true, kstk, st)
    } else if (hd == "tc-store") {
        xa_air_rt_eval_args(sym("tc-store"), xa_air_rt_kw_str(nth(1, form)), tail(tail(form)), true, kstk, st)
    } else if (hd == "hp-set") {
        xa_air_rt_eval_args(sym("hp-set"), None, vec![nth(1, form)], true, kstk, st)
    } else if (hd == "hl-set") {
        xa_air_rt_eval_args(sym("hl-set"), None, vec![nth(1, form)], true, kstk, st)
    } else if (hd == "memcpy") {
        xa_air_rt_eval_args(sym("memcpy"), None, vec![nth(1, form), nth(2, form), nth(3, form)], true, kstk, st)
    } else if (hd == "memset") {
        xa_air_rt_eval_args(sym("memset"), None, vec![nth(1, form), nth(2, form), nth(3, form)], true, kstk, st)
    } else if (hd == "icache-flush") {
        xa_air_rt_eval_args(sym("icache-flush"), None, vec![nth(1, form), nth(2, form)], true, kstk, st)
    } else if (hd == "sys-void") {
        xa_air_rt_eval_args(sym("sys-void"), xa_air_rt_lbl_str(nth(1, form)), tail(tail(form)), true, kstk, st)
    } else if (hd == "trap") {
        let tk = xa_air_rt_kw_str(nth(1, form));
        xa_air_rt_apply_k_unit(kstk, xa_air_rt_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), tk]], None, None), st))
    } else if (hd == "impl") {
        let branch = xa_air_rt_pick_impl(tail(form), xa_air_rt_st_target(st));
        if branch.is_none() {
            xa_air_rt_apply_k_unit(kstk, st)
        } else {
            xa_air_rt_step(vec![sym("stmt"), cons(sym("progn"), branch)], kstk, st)
        }
    } else if (hd == "vstore") {
        xa_air_rt_eval_args(sym("vstore"), xa_air_rt_parse_ty(nth(1, form)), vec![nth(2, form), nth(3, form), nth(4, form)], true, kstk, st)
    } else if (hd == "vzeroupper") {
        xa_air_rt_apply_k_unit(kstk, xa_air_rt_emit0("v.zeroupper", None, st))
    } else {
        panic!("{}", concat("xa-air-rt: unsupported stmt op ", hd));
    }
}

/// Reserves routine parameter names in the used-name map and binds their initial SSA slots before lowering the body.
pub fn xa_air_rt_seed_params(params: Val, st: Val) -> Val {
    if params.is_none() {
        st
    } else {
        let p = head(params);
        let nm = nth(0, p);
        let ty = nth(1, p);
        let __th_1 = st;
        let __th_2 = xa_air_rt_st_used(__th_1);
        let __th_3 = xa_sb_put(nm, true, __th_2);
        let __th_4 = xa_air_rt_st_set_ids(st, xa_air_rt_st_vid(st), xa_air_rt_st_bid(st), __th_3);
        let __th_5 = xa_air_rt_bind_slot(nm, ty, vec![sym("var"), nm], __th_4);
        xa_air_rt_seed_params(tail(params), __th_5)
    }
}

/// Lowers one Alien-S v2 (routine ...) form into a verified AIR-L function record using the module signature map.
pub fn xa_air_rt_lower_routine_sigs(form: Val, target: Val, sig_map: Val) -> Val {
    let hdr = xa_air_rt_parse_routine_hdr(form);
    let fname = nth(0, hdr);
    let params = nth(1, hdr);
    let rets = nth(2, hdr);
    let attrs = nth(3, hdr);
    let body = nth(4, hdr);
    let st0 = xa_air_rt_seed_params(params, xa_air_rt_mk_st(target, sig_map, rets));
    let st1 = xa_air_rt_open_blk("entry", params, None, st0);
    let st2 = xa_air_rt_step(vec![sym("stmt"), cons(sym("progn"), body)], None, st1);
    let st3 = if al_truthy(&(xa_air_rt_st_open_p(st2))) {
        if rets.is_none() {
            xa_air_rt_close_blk(xa_air_mk_term("ret", None, None, None), st2)
        } else {
            panic!("{}", concat("xa-air-rt: missing ret in non-void routine ", fname))
        }
    } else {
        st2
    };
    let raw_blks = reverse(xa_air_rt_st_fblks(st3));
    let bi = xa_air_l_build_blks_loop(raw_blks, 0, None, None, None, HashMap::new(), None, 0, HashMap::new());
    xa_air_mk_fn(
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
}

/// Standalone entry point lowering a single Alien-S v2 routine with default trampoline signatures.
pub fn xa_air_rt_lower_routine(form: Val, target: Val) -> Val {
    let hdr = xa_air_rt_parse_routine_hdr(form);
    let sigs = xa_sb_put(nth(0, hdr), nth(2, hdr), xa_air_rt_default_sigs());
    xa_air_rt_lower_routine_sigs(form, target, sigs)
}

/// Partitions module forms into parsed static (data ...) records and raw (routine ...) forms.
pub fn xa_air_rt_split_mod_items(forms: Val, data_rev: Val, rforms_rev: Val) -> Val {
    if forms.is_none() {
        cons(reverse(data_rev), reverse(rforms_rev))
    } else {
        let f = head(forms);
        if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "data")) {
            let dr = xa_air_parse_data(f);
            if al_truthy(&(xa_air_err_p(dr))) {
                panic!("{}", tail(dr));
            } else {
                xa_air_rt_split_mod_items(tail(forms), cons(tail(dr), data_rev), rforms_rev)
            }
        } else if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "routine")) {
            xa_air_rt_split_mod_items(tail(forms), data_rev, cons(f, rforms_rev))
        } else {
            panic!("{}", "xa-air-rt: unknown module form");
        }
    }
}

/// Tail-recursively lowers a list of Alien-S v2 routine forms into AIR-L functions.
pub fn xa_air_rt_lower_routines_seq(rforms: Val, target: Val, sigs: Val, acc: Val) -> Val {
    if rforms.is_none() {
        reverse(acc)
    } else {
        let fn_ = xa_air_rt_lower_routine_sigs(head(rforms), target, sigs);
        xa_air_rt_lower_routines_seq(tail(rforms), target, sigs, cons(fn_, acc))
    }
}

/// Lowers a list of Alien-S v2 routines under shared module signatures.
pub fn xa_air_rt_lower_routines(rforms: Val, target: Val, sigs: Val) -> Val {
    xa_air_rt_lower_routines_seq(rforms, target, sigs, None)
}

/// Splits and lowers a module's static data and routines into a (data . funcs) pair.
pub fn xa_air_rt_lower_mod_items(forms: Val, target: Val, sigs: Val, data_rev: Val, fns_rev: Val) -> Val {
    let dr = xa_air_rt_split_mod_items(forms, data_rev, None);
    let data = head(dr);
    let fns = xa_air_rt_lower_routines(tail(dr), target, sigs);
    cons(data, (if fns_rev.is_none() { fns } else { xa_append_fast(reverse(fns_rev), fns) }))
}

/// Lowers an Alien-S v2 module into a privileged AIR-L module, optionally running fixed-point effect inference.
pub fn xa_air_rt_lower_mod_opts(name: Val, forms: Val, target: Val, fix_eff_p: Val) -> Val {
    let mn = xa_air_rt_lbl_str(name);
    let sigs = xa_air_rt_scan_mod_sigs(forms, xa_air_rt_default_sigs());
    let df = xa_air_rt_lower_mod_items(forms, target, sigs, None, None);
    let fns = (if al_truthy(&(fix_eff_p)) { xa_air_l_fix_effects_opts(tail(df), true) } else { tail(df) });
    xa_air_mk_mod(mn, head(df), fns, vec!["privileged"])
}

/// Public entry lowering an Alien-S v2 module with full effect inference enabled.
pub fn xa_air_rt_lower_mod(name: Val, forms: Val, target: Val) -> Val {
    xa_air_rt_lower_mod_opts(name, forms, target, true)
}

/// Extracts the string name of a raw (routine ...) form, or nil for non-routine forms.
pub fn xa_air_rt_routine_name(f: Val) -> Val {
    if (pairp(f) && (xa_air_rt_kw_str(head(f)) == "routine") && pairp(tail(f))) {
        xa_air_rt_lbl_str(nth(1, f))
    } else {
        None
    }
}

/// Indexes an override routine list by routine name so later waves replace M4a core stubs in place.
pub fn xa_air_rt_build_ov_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let f = head(xs);
        let nm = xa_air_rt_routine_name(f);
        if stringp(nm) {
            xa_air_rt_build_ov_map(tail(xs), xa_sb_put(nm, f, m))
        } else {
            xa_air_rt_build_ov_map(tail(xs), m)
        }
    }
}

/// Replaces matching base routines with their override definitions while preserving base declaration order.
pub fn xa_air_rt_merge_base_loop(base: Val, ov_map: Val, seen: Val, acc: Val) -> Val {
    if base.is_none() {
        cons(seen, acc)
    } else {
        let f = head(base);
        let nm = xa_air_rt_routine_name(f);
        let h = (if stringp(nm) { xa_sb_get(nm, ov_map) } else { None });
        if (!h.is_none()) {
            xa_air_rt_merge_base_loop(tail(base), ov_map, xa_sb_put(nm, true, seen), cons(tail(h), acc))
        } else {
            xa_air_rt_merge_base_loop(tail(base), ov_map, seen, cons(f, acc))
        }
    }
}

/// Appends newly introduced override routines that did not replace an existing base routine.
pub fn xa_air_rt_merge_ov_loop(ovs: Val, ov_map: Val, seen: Val, acc: Val) -> Val {
    if ovs.is_none() {
        reverse(acc)
    } else {
        let f = head(ovs);
        let nm = xa_air_rt_routine_name(f);
        if (!stringp(nm)) {
            xa_air_rt_merge_ov_loop(tail(ovs), ov_map, seen, cons(f, acc))
        } else if (!((xa_sb_get(nm, seen)).is_none())) {
            xa_air_rt_merge_ov_loop(tail(ovs), ov_map, seen, acc)
        } else {
            let h = xa_sb_get(nm, ov_map);
            xa_air_rt_merge_ov_loop(tail(ovs), ov_map, xa_sb_put(nm, true, seen), cons((if h.is_none() { f } else { tail(h) }), acc))
        }
    }
}

/// Merges two routine lists by name so later runtime waves cleanly override earlier core stubs.
pub fn xa_air_rt_merge_routines(base_routines: Val, override_routines: Val) -> Val {
    if override_routines.is_none() {
        base_routines
    } else {
        let ov_map = xa_air_rt_build_ov_map(override_routines, HashMap::new());
        let r0 = xa_air_rt_merge_base_loop(base_routines, ov_map, HashMap::new(), None);
        xa_air_rt_merge_ov_loop(override_routines, ov_map, head(r0), tail(r0))
    }
}

/// Merges raw routine layers, keeping the pairwise semantics for an explicitly supplied base list.
pub fn xa_air_rt_merge_routine_groups(routine_lists: Val, acc: Val) -> Val {
    if routine_lists.is_none() {
        acc
    } else if acc.is_none() {
        xa_air_rt_merge_routine_groups_indexed(routine_lists)
    } else {
        xa_air_rt_merge_routine_groups(tail(routine_lists), xa_air_rt_merge_routines(acc, head(routine_lists)))
    }
}

/// Flattens nested lists of static (data ...) forms from all runtime waves into a single list.
pub fn xa_air_rt_flatten_data(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if x.is_none() {
            xa_air_rt_flatten_data(tail(xs), acc)
        } else if (pairp(x) && (xa_air_rt_kw_str(head(x)) == "data")) {
            xa_air_rt_flatten_data(tail(xs), cons(x, acc))
        } else if pairp(x) {
            xa_air_rt_flatten_data(tail(xs), xa_rev_prepend(x, acc))
        } else {
            panic!("{}", "xa-air-rt: invalid data-list item");
        }
    }
}

/// Flattens wave data, merges layered routine groups by name, and lowers them as one privileged AIR-L module.
pub fn xa_air_rt_lower_mod_groups(mod_name: Val, target: Val, data_list: Val, routine_lists: Val) -> Val {
    let dlist = xa_air_rt_flatten_data(data_list, None);
    let routines = xa_air_rt_merge_routine_groups(routine_lists, None);
    let forms = xa_append_fast(dlist, routines);
    xa_air_rt_lower_mod(mod_name, forms, target)
}

