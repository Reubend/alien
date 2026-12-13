// [Alien pure view (rust) | 244 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of SSA variable names, diagnostic messages, or reserved identifier strings.
pub type XaAirLStrList = Vec<String>;

/// List of generated or parameter symbol names in AST lowering.
pub type XaAirLSymList = Vec<Symbol>;

/// Pair of AIR-H opcode strings for compound accessor expansions (`cadr`/`cddr`/etc.).
pub type XaAirLStrPair = (String, String);

/// String-to-string lookup map used by lowering environments and kind maps.
pub type XaAirLStrMap = HashMap<String, String>;

/// String membership set used by Tarjan SCC and f64 box-elision analyses.
pub type XaAirLStrSet = HashMap<String, bool>;

/// Function-name to effect-bitmask map used by interprocedural effect summarization.
pub type XaAirLEffMap = HashMap<String, i64>;

/// Check whether an integer fits in the signed 61-bit tagged fixnum range ([-2^60, 2^60-1]).
pub fn xa_air_l_fixnum_fits(n: Val) -> bool {
    ((n >= -1152921504606846976) && (n <= 1152921504606846975))
}

/// Test whether a value is a symbol whose print name equals the target string.
pub fn xa_air_l_sym_eq(s: Val, target: String) -> bool {
    (symbolp(s) && (symbol_to_string(s) == target))
}

/// Extract the leading symbol name of a list form as a string, or nil for non-symbol heads.
pub fn xa_air_l_head_name(expr: Val) -> Val {
    if (pairp(expr) && symbolp(head(expr))) {
        symbol_to_string(head(expr))
    } else {
        None
    }
}

/// Concatenate verifier error entries into a single `; `-delimited diagnostic string.
pub fn xa_air_l_join_errs(errs: Val, acc: String) -> String {
    if errs.is_none() {
        acc
    } else if pairp(errs) {
        let hd = head(errs);
        let s = (if stringp(hd) { hd } else { hd.to_string() });
        let nxt = (if (acc == "") { s } else { xa_cat3(acc, "; ", s) });
        xa_air_l_join_errs(tail(errs), nxt)
    } else {
        let s = (if stringp(errs) { errs } else { errs.to_string() });
        if (acc == "") {
            s
        } else {
            xa_cat3(acc, "; ", s)
        }
    }
}

/// Build an AIR return-type list containing the requested count of `val` entries.
pub fn xa_air_l_n_vals(n: i64, acc: XaAirLStrList) -> XaAirLStrList {
    if (n <= 0) {
        acc
    } else {
        xa_air_l_n_vals(al_wrap((n - 1)), cons("val", acc))
    }
}

/// Take the first N elements of a list, padding missing tail slots with nil.
pub fn xa_air_l_take_n(xs: Vec<Val>, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (n <= 0) {
        reverse(acc)
    } else if xs.is_none() {
        xa_air_l_take_n(None, al_wrap((n - 1)), cons(None, acc))
    } else {
        xa_air_l_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Wrap SSA variable names into `(var <name>)` AIR instruction operands.
pub fn xa_air_l_map_vars(vnames: XaAirLStrList, acc: Vec<Val>) -> Vec<Val> {
    if vnames.is_none() {
        reverse(acc)
    } else {
        xa_air_l_map_vars(tail(vnames), cons(vec![sym("var"), head(vnames)], acc))
    }
}

/// Recognize `!`-prefixed capability or annotation symbols (length > 1, leading `!`).
pub fn xa_air_l_bang_sym_p(x: Val) -> bool {
    if symbolp(x) {
        {
            let s = symbol_to_string(x);
            ((s.len() > 1) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Check that a syntactic keyword is not shadowed by a lexical binding or user function.
pub fn xa_air_l_kw_free_p(nm: String, env: Val, fn_sigs: Val) -> bool {
    ((xa_sb_has_p(nm, env)).is_none() && (xa_sb_has_p(nm, fn_sigs)).is_none())
}

/// State vector: 5-slot hot (vec vid insts-rev blk-hdr fblks cold) + 27-slot cold
/// Hot slots:
///  0: next-vid          1: cur-binsts-rev    2: blk-hdr (nil or (vec bname bparams battrs))
///  3: finished-blks-rev 4: cold (25 slots)
/// Cold slots:
///  0: cur-fn            1: cur-arity         2: cur-ret-count     3: fn-sigs
///  4: data-tbl          5: data-rev          6: next-data-id      7: next-bid
///  8: used-names        9: loop-hdr-p       10: arena-depth      11: catch-stack
///  12: req-caps         13: fn-caps          14: ret-guards       15: (self-target . pguards)
///  16: pure-clo-p       17: is-main-p        18: next-lam-id      19: lifted-fns-rev
///  20: setq-names       21: mut-keys         22: mut-vals         23: next-mut-id
///  24: root-fn          25: fbip-vars        26: dbg (`-g` only: `#(current-src keymap)`, see xa_dwarf_stmt.aln)
pub fn xa_air_l_mk_st(fn_sigs: Val, data_tbl: Val, data_rev: Val, next_data_id: Val) -> Val {
    vec![
        0,
        None,
        None,
        None,
        vec![
            None,
            0,
            1,
            fn_sigs,
            data_tbl,
            data_rev,
            next_data_id,
            0,
            HashMap::new(),
            None,
            0,
            None,
            0,
            0,
            None,
            cons("entry", None),
            None,
            None,
            0,
            None,
            None,
            None,
            None,
            0,
            None,
            None,
            None
        ]
    ]
}

/// Read the name of the function currently being lowered from cold state.
pub fn xa_air_l_st_fn(st: Val) -> Val {
    st[4][0]
}

/// Read the parameter count of the function currently being lowered.
pub fn xa_air_l_st_arity(st: Val) -> Val {
    st[4][1]
}

/// Read the declared or inferred return arity of the current function (negative means callee-forwarded).
pub fn xa_air_l_st_retcnt(st: Val) -> Val {
    st[4][2]
}

/// Read the module function signature map (`name -> (arity retcnt caps ret-guards)`).
pub fn xa_air_l_st_fnsigs(st: Val) -> Val {
    st[4][3]
}

/// Read the deduplication map from interned constant keys to module data labels.
pub fn xa_air_l_st_datatbl(st: Val) -> Val {
    st[4][4]
}

/// Read the reversed list of interned module data entries emitted so far.
pub fn xa_air_l_st_datarev(st: Val) -> Val {
    st[4][5]
}

/// Read the next sequential counter for interned module data labels.
pub fn xa_air_l_st_dataid(st: Val) -> Val {
    st[4][6]
}

/// Read the next SSA value counter used to mint fresh virtual register names.
pub fn xa_air_l_st_vid(st: Val) -> Val {
    st[0]
}

/// Read the next basic-block counter used to mint fresh block labels.
pub fn xa_air_l_st_bid(st: Val) -> Val {
    st[4][7]
}

/// Read the set of reserved SSA names (such as parameters) that fresh value IDs must avoid.
pub fn xa_air_l_st_used(st: Val) -> Val {
    st[4][8]
}

/// Read the label of the currently open basic block, or nil when no block is open.
pub fn xa_air_l_st_bname(st: Val) -> Val {
    let h = st[2];
    if h.is_none() {
        None
    } else {
        h[0]
    }
}

/// Read the SSA block-parameter list of the currently open basic block.
pub fn xa_air_l_st_bparams(st: Val) -> Val {
    let h = st[2];
    if h.is_none() {
        None
    } else {
        h[1]
    }
}

/// Read the reversed instruction list accumulated in the currently open basic block.
pub fn xa_air_l_st_binsts(st: Val) -> Val {
    st[1]
}

/// Read the attribute list (e.g. `cold`, `handler`) of the currently open basic block.
pub fn xa_air_l_st_battrs(st: Val) -> Val {
    let h = st[2];
    if h.is_none() {
        None
    } else {
        h[2]
    }
}

/// Read the reversed list of finalized raw basic blocks for the current function.
pub fn xa_air_l_st_fblks(st: Val) -> Val {
    st[3]
}

/// Read whether a self-tail-call back-edge was emitted, requiring a `loop-header` block attribute.
pub fn xa_air_l_st_loophdr(st: Val) -> Val {
    st[4][9]
}

/// Read the current lexical nesting depth of enclosing `with-arena` regions.
pub fn xa_air_l_st_adepth(st: Val) -> Val {
    st[4][10]
}

/// Read the stack of lexically enclosing `catch-return` frames for local early-return lowering.
pub fn xa_air_l_st_cstack(st: Val) -> Val {
    st[4][11]
}

/// Read the bitmask of capabilities dynamically required by instructions lowered in the current function.
pub fn xa_air_l_st_rcaps(st: Val) -> Val {
    st[4][12]
}

/// Read the declared capability bitmask of the function currently being lowered.
pub fn xa_air_l_st_fncaps(st: Val) -> Val {
    st[4][13]
}

/// Read the per-slot return type guard kinds enforced before returning from the current function.
pub fn xa_air_l_st_retguards(st: Val) -> Val {
    st[4][14]
}

/// Read the target block label for self-tail-call jumps (`entry` or `body_0` after parameter guards); slot 15's head is
/// `(label . self1-plan)` while a guard-bypass plan is installed (see `xa-air-l-s1-plan`).
pub fn xa_air_l_st_selftgt(st: Val) -> Val {
    let x = head(st[4][15]);
    if pairp(x) {
        head(x)
    } else {
        x
    }
}

/// Read the current function's self-tail guard-bypass plan (`xa-air-l-s1-plan`), or nil.
pub fn xa_air_l_st_self1(st: Val) -> Val {
    let x = head(st[4][15]);
    if pairp(x) {
        tail(x)
    } else {
        None
    }
}

/// Install or replace the current function's self-tail guard-bypass plan.
pub fn xa_air_l_st_set_self1(st: Val, plan: Val) -> Val {
    xa_air_l_st_with_cold(st, vec_set(st[4], 15, cons(cons(xa_air_l_st_selftgt(st), plan), xa_air_l_st_pguards(st))))
}

/// Read the per-parameter scalar guard kinds re-enforced on self-tail-call back-edges, or nil when none exist.
pub fn xa_air_l_st_pguards(st: Val) -> Val {
    tail(st[4][15])
}

/// Read whether closures in this module are statically verified pure (omitting `dyn` caps on calls).
pub fn xa_air_l_st_pureclop(st: Val) -> Val {
    st[4][16]
}

/// Read whether the function currently being lowered is the synthetic top-level entry function.
pub fn xa_air_l_st_ismainp(st: Val) -> Val {
    st[4][17]
}

/// Read the next sequential counter for naming lifted `lambda` functions.
pub fn xa_air_l_st_lamid(st: Val) -> Val {
    st[4][18]
}

/// Read the reversed list of lifted `lambda` AIR functions accumulated across the module.
pub fn xa_air_l_st_lifted(st: Val) -> Val {
    st[4][19]
}

/// Read the set of variable names assigned via `__xa_setq` anywhere in the current function.
pub fn xa_air_l_st_setqnames(st: Val) -> Val {
    st[4][20]
}

/// Read the ordered list of active mutable-variable keys threaded as implicit SSA block parameters.
pub fn xa_air_l_st_mutkeys(st: Val) -> Val {
    st[4][21]
}

/// Read the map from active mutable-variable keys to their current SSA value names.
pub fn xa_air_l_st_mutvals(st: Val) -> Val {
    st[4][22]
}

/// Read the next disambiguating ID counter for unique mutable-variable keys (`name@id`).
pub fn xa_air_l_st_mutid(st: Val) -> Val {
    st[4][23]
}

/// Read the enclosing top-level function name used to namespace lifted lambda symbols.
pub fn xa_air_l_st_rootfn(st: Val) -> Val {
    st[4][24]
}

/// Read the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`, or nil.
pub fn xa_air_l_st_fbip(st: Val) -> Val {
    st[4][25]
}

/// Rebuild the hot 5-slot lowering state vector with a replacement cold state vector.
pub fn xa_air_l_st_with_cold(st: Val, ncold: Val) -> Val {
    vec![st[0], st[1], st[2], st[3], ncold]
}

/// Reset per-function lowering state (blocks, counters, caps, mutables) while preserving module-wide data
/// and lifted lambdas.
pub fn xa_air_l_st_reset_fn(st: Val, fname: Val, arity: Val, retcnt: Val, used: Val, fn_caps: Val, ret_guards: Val, self_tgt: Val, pguards: Val) -> Val {
    let c = st[4];
    vec![
        0,
        None,
        None,
        None,
        vec![
            fname,
            arity,
            retcnt,
            c[3],
            c[4],
            c[5],
            c[6],
            0,
            used,
            None,
            0,
            None,
            0,
            fn_caps,
            ret_guards,
            cons(self_tgt, pguards),
            c[16],
            c[17],
            c[18],
            c[19],
            c[20],
            None,
            HashMap::new(),
            0,
            c[24],
            None,
            None
        ]
    ]
}

/// Replace the currently open basic block header and instruction list in the lowering state.
pub fn xa_air_l_st_set_blk(st: Val, bname: Val, bparams: Val, binsts: Val, battrs: Val) -> Val {
    let hdr = if (bname.is_none() && bparams.is_none() && battrs.is_none()) {
        None
    } else {
        vec![bname, bparams, battrs]
    };
    vec![st[0], binsts, hdr, st[3], st[4]]
}

/// Prepend a closed raw block to the function's finished block list and clear the open block.
pub fn xa_air_l_st_add_fblk(st: Val, fblk: Val) -> Val {
    vec![st[0], None, None, cons(fblk, st[3]), st[4]]
}

/// Update both the next SSA value counter and the reserved-names map.
pub fn xa_air_l_st_set_vid(st: Val, vid: Val, used: Val) -> Val {
    let c = st[4];
    vec![
        vid,
        st[1],
        st[2],
        st[3],
        vec![
            c[0],
            c[1],
            c[2],
            c[3],
            c[4],
            c[5],
            c[6],
            c[7],
            used,
            c[9],
            c[10],
            c[11],
            c[12],
            c[13],
            c[14],
            c[15],
            c[16],
            c[17],
            c[18],
            c[19],
            c[20],
            c[21],
            c[22],
            c[23],
            c[24],
            c[25],
            c[26]
        ]
    ]
}

/// Advance the hot SSA value counter without reallocating the cold state vector.
pub fn xa_air_l_st_set_vid_only(st: Val, vid: Val) -> Val {
    vec![vid, st[1], st[2], st[3], st[4]]
}

/// Atomically advance the SSA value counter and prepend an emitted instruction to the open block.
pub fn xa_air_l_st_set_vid_inst(st: Val, vid: Val, ins: Val) -> Val {
    vec![vid, cons(xa_air_l_dbg_ins(st, ins), st[1]), st[2], st[3], st[4]]
}

/// Prepend an instruction onto the currently open basic block's reversed instruction list.
pub fn xa_air_l_st_push_inst(st: Val, ins: Val) -> Val {
    vec![st[0], cons(xa_air_l_dbg_ins(st, ins), st[1]), st[2], st[3], st[4]]
}

/// The `-g` debug slot (`#(current-src keymap)`), nil in an ordinary build.
pub fn xa_air_l_st_dbg(st: Val) -> Val {
    st[4][26]
}

/// Replace the `-g` debug slot.
pub fn xa_air_l_st_set_dbg(st: Val, d: Val) -> Val {
    xa_air_l_st_with_cold(st, vec_set(st[4], 26, d))
}

/// Instruction `ins` stamped with the current `-g` source position (`ins` itself in an ordinary build).
pub fn xa_air_l_dbg_ins(st: Val, ins: Val) -> Val {
    let d = st[4][26];
    if d.is_none() {
        ins
    } else {
        xa_dws_l_stamp(ins, d)
    }
}

/// Update the next basic-block ID counter in the cold lowering state.
pub fn xa_air_l_st_set_bid(st: Val, bid: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec_set(c, 7, bid))
}

/// Update the module interned-data lookup table, reversed entry list, and next data ID counter.
pub fn xa_air_l_st_set_data(st: Val, data_tbl: Val, data_rev: Val, data_id: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec![
        c[0],
        c[1],
        c[2],
        c[3],
        data_tbl,
        data_rev,
        data_id,
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14],
        c[15],
        c[16],
        c[17],
        c[18],
        c[19],
        c[20],
        c[21],
        c[22],
        c[23],
        c[24],
        c[25],
        c[26]
    ])
}

/// Mark the current function as having a self-tail-call back-edge so its target block gets `loop-header`.
pub fn xa_air_l_st_set_loophdr(st: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec_set(c, 9, true))
}

/// Update the active `with-arena` nesting depth in the lowering state.
pub fn xa_air_l_st_set_adepth(st: Val, ad: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec_set(c, 10, ad))
}

/// Replace the active lexical `catch-return` handler stack in the lowering state.
pub fn xa_air_l_st_set_cstack(st: Val, cs: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec_set(c, 11, cs))
}

/// Bitwise-OR a required capability bitmask into the current function's observed capability set.
pub fn xa_air_l_st_add_cap(st: Val, cap_bit: Val) -> Val {
    let c = st[4];
    if ((c[12] & cap_bit) == cap_bit) {
        st
    } else {
        xa_air_l_st_with_cold(st, vec_set(c, 12, (c[12] | cap_bit)))
    }
}

/// Configure per-function lowering options: immutable module-wide pure-closure mode, entry-function flag, `setq` set,
/// and root function name.
pub fn xa_air_l_st_set_opts(st: Val, pure_clo_p: Val, is_main_p: Val, setq_names: Val, root_fn: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec![
        c[0],
        c[1],
        c[2],
        c[3],
        c[4],
        c[5],
        c[6],
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14],
        c[15],
        pure_clo_p,
        is_main_p,
        c[18],
        c[19],
        setq_names,
        c[21],
        c[22],
        c[23],
        root_fn,
        c[25],
        c[26]
    ])
}

/// Set the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`.
pub fn xa_air_l_st_set_fbip(st: Val, fbip_vars: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec_set(c, 25, fbip_vars))
}

/// Update the SSA mutable-variable threading state (key order, key-to-SSA map, and key counter).
pub fn xa_air_l_st_set_mut(st: Val, mut_keys: Val, mut_vals: Val, mut_id: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec![
        c[0],
        c[1],
        c[2],
        c[3],
        c[4],
        c[5],
        c[6],
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14],
        c[15],
        c[16],
        c[17],
        c[18],
        c[19],
        c[20],
        mut_keys,
        mut_vals,
        mut_id,
        c[24],
        c[25],
        c[26]
    ])
}

/// Update module-wide function signatures, lambda counter, and lifted lambda list.
pub fn xa_air_l_st_set_lam(st: Val, fn_sigs: Val, lam_id: Val, lifted_fns: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec![
        c[0],
        c[1],
        c[2],
        fn_sigs,
        c[4],
        c[5],
        c[6],
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14],
        c[15],
        c[16],
        c[17],
        lam_id,
        lifted_fns,
        c[20],
        c[21],
        c[22],
        c[23],
        c[24],
        c[25],
        c[26]
    ])
}

/// Construct a fresh per-function lowering state for a lifted `lambda` while sharing module data and
/// lambda counters.
pub fn xa_air_l_st_mk_lam(st: Val, lam_name: Val, arity: Val, retcnt: Val, fn_sigs0: Val, rguards: Val, self_tgt: Val, pguards: Val, nlam_id: Val, sq: Val, root0: Val, used0: Val) -> Val {
    let c = st[4];
    vec![
        0,
        None,
        None,
        None,
        vec![
            lam_name,
            arity,
            retcnt,
            fn_sigs0,
            c[4],
            c[5],
            c[6],
            0,
            used0,
            None,
            0,
            None,
            0,
            c[13],
            rguards,
            cons(self_tgt, pguards),
            c[16],
            None,
            nlam_id,
            c[19],
            sq,
            None,
            HashMap::new(),
            0,
            root0,
            None,
            c[26]
        ]
    ]
}

/// Restore the enclosing function's lowering state after compiling a lambda, merging back data,
/// signatures, and lifted lambdas.
pub fn xa_air_l_st_restore_lam(st: Val, st_end: Val, fn_sigs1: Val, nlifted: Val) -> Val {
    let c = st[4];
    xa_air_l_st_with_cold(st, vec![
        c[0],
        c[1],
        c[2],
        fn_sigs1,
        xa_air_l_st_datatbl(st_end),
        xa_air_l_st_datarev(st_end),
        xa_air_l_st_dataid(st_end),
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14],
        c[15],
        c[16],
        c[17],
        xa_air_l_st_lamid(st_end),
        nlifted,
        c[20],
        c[21],
        c[22],
        c[23],
        c[24],
        c[25],
        c[26]
    ])
}

/// Zero-allocation decimal string for SSA indices 64..127 (binary dispatch into static RO-data).
// local
fn xa_air_l_num_str_hi(vid: i64) -> String {
    if (vid < 96) {
        if (vid < 80) {
            if (vid < 72) {
                match vid {
                    64 => {
                        "64"
                    }
                    65 => {
                        "65"
                    }
                    66 => {
                        "66"
                    }
                    67 => {
                        "67"
                    }
                    68 => {
                        "68"
                    }
                    69 => {
                        "69"
                    }
                    70 => {
                        "70"
                    }
                    _ => {
                        "71"
                    }
                }
            } else {
                match vid {
                    72 => {
                        "72"
                    }
                    73 => {
                        "73"
                    }
                    74 => {
                        "74"
                    }
                    75 => {
                        "75"
                    }
                    76 => {
                        "76"
                    }
                    77 => {
                        "77"
                    }
                    78 => {
                        "78"
                    }
                    _ => {
                        "79"
                    }
                }
            }
        } else if (vid < 88) {
            match vid {
                80 => {
                    "80"
                }
                81 => {
                    "81"
                }
                82 => {
                    "82"
                }
                83 => {
                    "83"
                }
                84 => {
                    "84"
                }
                85 => {
                    "85"
                }
                86 => {
                    "86"
                }
                _ => {
                    "87"
                }
            }
        } else {
            match vid {
                88 => {
                    "88"
                }
                89 => {
                    "89"
                }
                90 => {
                    "90"
                }
                91 => {
                    "91"
                }
                92 => {
                    "92"
                }
                93 => {
                    "93"
                }
                94 => {
                    "94"
                }
                _ => {
                    "95"
                }
            }
        }
    } else if (vid < 112) {
        if (vid < 104) {
            match vid {
                96 => {
                    "96"
                }
                97 => {
                    "97"
                }
                98 => {
                    "98"
                }
                99 => {
                    "99"
                }
                100 => {
                    "100"
                }
                101 => {
                    "101"
                }
                102 => {
                    "102"
                }
                _ => {
                    "103"
                }
            }
        } else {
            match vid {
                104 => {
                    "104"
                }
                105 => {
                    "105"
                }
                106 => {
                    "106"
                }
                107 => {
                    "107"
                }
                108 => {
                    "108"
                }
                109 => {
                    "109"
                }
                110 => {
                    "110"
                }
                _ => {
                    "111"
                }
            }
        }
    } else if (vid < 120) {
        match vid {
            112 => {
                "112"
            }
            113 => {
                "113"
            }
            114 => {
                "114"
            }
            115 => {
                "115"
            }
            116 => {
                "116"
            }
            117 => {
                "117"
            }
            118 => {
                "118"
            }
            _ => {
                "119"
            }
        }
    } else {
        match vid {
            120 => {
                "120"
            }
            121 => {
                "121"
            }
            122 => {
                "122"
            }
            123 => {
                "123"
            }
            124 => {
                "124"
            }
            125 => {
                "125"
            }
            126 => {
                "126"
            }
            _ => {
                "127"
            }
        }
    }
}

/// Zero-allocation decimal string for small SSA indices 0..127 (binary dispatch into static RO-data), else `number-to-string`.
// local
fn xa_air_l_num_str(vid: i64) -> String {
    if ((vid < 0) || (vid >= 128)) {
        number_to_string(vid)
    } else if (vid >= 64) {
        xa_air_l_num_str_hi(vid)
    } else if (vid < 32) {
        if (vid < 16) {
            if (vid < 8) {
                match vid {
                    0 => {
                        "0"
                    }
                    1 => {
                        "1"
                    }
                    2 => {
                        "2"
                    }
                    3 => {
                        "3"
                    }
                    4 => {
                        "4"
                    }
                    5 => {
                        "5"
                    }
                    6 => {
                        "6"
                    }
                    _ => {
                        "7"
                    }
                }
            } else {
                match vid {
                    8 => {
                        "8"
                    }
                    9 => {
                        "9"
                    }
                    10 => {
                        "10"
                    }
                    11 => {
                        "11"
                    }
                    12 => {
                        "12"
                    }
                    13 => {
                        "13"
                    }
                    14 => {
                        "14"
                    }
                    _ => {
                        "15"
                    }
                }
            }
        } else if (vid < 24) {
            match vid {
                16 => {
                    "16"
                }
                17 => {
                    "17"
                }
                18 => {
                    "18"
                }
                19 => {
                    "19"
                }
                20 => {
                    "20"
                }
                21 => {
                    "21"
                }
                22 => {
                    "22"
                }
                _ => {
                    "23"
                }
            }
        } else {
            match vid {
                24 => {
                    "24"
                }
                25 => {
                    "25"
                }
                26 => {
                    "26"
                }
                27 => {
                    "27"
                }
                28 => {
                    "28"
                }
                29 => {
                    "29"
                }
                30 => {
                    "30"
                }
                _ => {
                    "31"
                }
            }
        }
    } else if (vid < 48) {
        if (vid < 40) {
            match vid {
                32 => {
                    "32"
                }
                33 => {
                    "33"
                }
                34 => {
                    "34"
                }
                35 => {
                    "35"
                }
                36 => {
                    "36"
                }
                37 => {
                    "37"
                }
                38 => {
                    "38"
                }
                _ => {
                    "39"
                }
            }
        } else {
            match vid {
                40 => {
                    "40"
                }
                41 => {
                    "41"
                }
                42 => {
                    "42"
                }
                43 => {
                    "43"
                }
                44 => {
                    "44"
                }
                45 => {
                    "45"
                }
                46 => {
                    "46"
                }
                _ => {
                    "47"
                }
            }
        }
    } else if (vid < 56) {
        match vid {
            48 => {
                "48"
            }
            49 => {
                "49"
            }
            50 => {
                "50"
            }
            51 => {
                "51"
            }
            52 => {
                "52"
            }
            53 => {
                "53"
            }
            54 => {
                "54"
            }
            _ => {
                "55"
            }
        }
    } else {
        match vid {
            56 => {
                "56"
            }
            57 => {
                "57"
            }
            58 => {
                "58"
            }
            59 => {
                "59"
            }
            60 => {
                "60"
            }
            61 => {
                "61"
            }
            62 => {
                "62"
            }
            _ => {
                "63"
            }
        }
    }
}

/// Scan forward from the value counter until finding a prefixed SSA name absent from the reserved set.
pub fn xa_air_l_fresh_val_loop(pfx: Val, vid: Val, used: Val) -> Val {
    let cand = concat(pfx, xa_air_l_num_str(vid));
    if (used.is_none() || used.contains_key(cand).is_none()) {
        cons(cand, al_wrap((vid + 1)))
    } else {
        xa_air_l_fresh_val_loop(pfx, al_wrap((vid + 1)), used)
    }
}

/// Allocate a single fresh SSA variable name and advance the lowering state's value counter.
pub fn xa_air_l_fresh_val(pfx: Val, st: Val) -> Val {
    let r = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
    cons(head(r), xa_air_l_st_set_vid_only(st, tail(r)))
}

/// Allocate a sequence of fresh SSA variable names for multi-value destinations or block parameters.
pub fn xa_air_l_fresh_vals_loop(pfx: Val, n: Val, st: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(reverse(acc), st)
    } else {
        let vr = xa_air_l_fresh_val(pfx, st);
        xa_air_l_fresh_vals_loop(pfx, al_wrap((n - 1)), tail(vr), cons(head(vr), acc))
    }
}

/// Allocate a fresh basic-block label and advance the lowering state's block counter.
pub fn xa_air_l_fresh_blk(pfx: Val, st: Val) -> Val {
    let bid = xa_air_l_st_bid(st);
    let nm = concat(pfx, number_to_string(bid));
    let st1 = xa_air_l_st_set_bid(st, al_wrap((bid + 1)));
    cons(nm, st1)
}

/// Deduplicate a constant payload into module data, returning an existing label on hit or allocating a new entry.
pub fn xa_air_l_intern_data(pfx: Val, kind: Val, key: Val, payload: Val, st: Val) -> Val {
    let tbl = xa_air_l_st_datatbl(st);
    let lbl0 = tbl.get(key);
    if (!lbl0.is_none()) {
        cons(lbl0, st)
    } else {
        let did = xa_air_l_st_dataid(st);
        let lbl = concat(pfx, number_to_string(did));
        let ntbl = map_put(tbl, key, lbl);
        let ndata = cons(vec![lbl, kind, payload], xa_air_l_st_datarev(st));
        let st1 = xa_air_l_st_set_data(st, ntbl, ndata, al_wrap((did + 1)));
        cons(lbl, st1)
    }
}

/// Push vector elements `i..n-1` onto the bounded-size traversal stack `stk` tail-recursively.
pub fn xa_air_l_small_vec_push(v: Val, i: Val, n: Val, stk: Val) -> Val {
    if (i >= n) {
        stk
    } else {
        xa_air_l_small_vec_push(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), stk))
    }
}

/// Tail-recursively check whether an S-expression datum (pairs and vectors) contains at most `rem` nodes.
pub fn xa_air_l_small_sexp_p(cur: Val, stk: Val, rem: Val) -> Val {
    if (rem <= 0) {
        None
    } else if pairp(cur) {
        xa_air_l_small_sexp_p(head(cur), cons(tail(cur), stk), al_wrap((rem - 1)))
    } else if vecp(cur) {
        let n = cur.len();
        if (n >= rem) {
            None
        } else if (n == 0) {
            if stk.is_none() {
                true
            } else {
                xa_air_l_small_sexp_p(head(stk), tail(stk), al_wrap((rem - 1)))
            }
        } else {
            xa_air_l_small_sexp_p(cur[0], xa_air_l_small_vec_push(cur, 1, n, stk), al_wrap((rem - 1)))
        }
    } else if stk.is_none() {
        true
    } else {
        xa_air_l_small_sexp_p(head(stk), tail(stk), al_wrap((rem - 1)))
    }
}

/// Encode a capability bitmask into AIR `cap` or `caps` instruction attributes (collapsing mask 6 to `fs`).
pub fn xa_air_l_caps_attrs(mask: Val) -> Val {
    if (mask == 0) {
        None
    } else if (mask == 6) {
        vec![vec!["cap", "fs"]]
    } else {
        let names = xa_air_cap_names(mask);
        if (pairp(names) && tail(names).is_none()) {
            vec![vec!["cap", head(names)]]
        } else {
            vec![vec!["caps", mask]]
        }
    }
}

/// Open a new basic block with empty instructions, explicit parameters, and attributes.
pub fn xa_air_l_open_blk(bname: Val, bparams: Val, battrs: Val, st: Val) -> Val {
    xa_air_l_st_set_blk(st, bname, bparams, None, battrs)
}

/// Append a constructed AIR instruction to the currently open basic block.
pub fn xa_air_l_emit_inst(ins: Val, st: Val) -> Val {
    xa_air_l_st_push_inst(st, ins)
}

/// Finalize the open basic block with a terminator, reversing its instructions into program order.
pub fn xa_air_l_close_blk(term: Val, st: Val) -> Val {
    let d = xa_air_l_st_dbg(st);
    let fblk = vec![
        xa_air_l_st_bname(st),
        xa_air_l_st_bparams(st),
        reverse(xa_air_l_st_binsts(st)),
        (if d.is_none() { term } else { xa_dws_l_stamp_term(term, d) }),
        xa_air_l_st_battrs(st)
    ];
    xa_air_l_st_add_fblk(st, fblk)
}

/// Emit a single-result AIR instruction with a fresh SSA destination and no attributes.
pub fn xa_air_l_emit1(pfx: Val, ty: Val, op: Val, args: Val, st: Val) -> Val {
    let vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
    let vn = head(vr);
    let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, None, None);
    cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))
}

/// Emit a single-result AIR instruction with a fresh SSA destination and explicit attributes.
pub fn xa_air_l_emit1_attrs(pfx: Val, ty: Val, op: Val, args: Val, attrs: Val, st: Val) -> Val {
    let vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
    let vn = head(vr);
    let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, None, None, attrs);
    cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))
}

/// Like xa-air-l-emit1, attaching `facts` to the single destination (e.g. a callee's enforced return kind).
pub fn xa_air_l_emit1_facts(pfx: Val, ty: Val, op: Val, args: Val, facts: Val, st: Val) -> Val {
    let vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st));
    let vn = head(vr);
    let ins = xa_air_mk_inst(vec![vec![vn, ty]], op, args, facts, None, None);
    cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))
}

/// Convert SSA variable names into `(name "val")` instruction destination descriptors.
pub fn xa_air_l_mk_dst_specs(vns: Val, acc: Val) -> Val {
    if vns.is_none() {
        reverse(acc)
    } else {
        xa_air_l_mk_dst_specs(tail(vns), cons(vec![head(vns), "val"], acc))
    }
}

/// Emit a multi-value AIR instruction producing multiple fresh `val` SSA destinations.
pub fn xa_air_l_emit_mv(pfx: Val, n: Val, op: Val, args: Val, attrs: Val, st: Val) -> Val {
    let vr = xa_air_l_fresh_vals_loop(pfx, n, st, None);
    let vns = head(vr);
    let st1 = tail(vr);
    let dsts = xa_air_l_mk_dst_specs(vns, None);
    let ins = xa_air_mk_inst(dsts, op, args, None, None, attrs);
    cons(vns, xa_air_l_emit_inst(ins, st1))
}

/// Emit a zero-result side-effecting AIR instruction (e.g. region enter/exit or store).
pub fn xa_air_l_emit_0(op: Val, args: Val, st: Val) -> Val {
    xa_air_l_emit_inst(xa_air_mk_inst(None, op, args, None, None, None), st)
}

/// Intern a string literal in module data and emit an `h.const` referencing its label with `(kind string)` fact and
/// `(attr slen N)`, its byte length, which constant-table bounds-check folding (xa-air-opt-kb-fn) reads.
pub fn xa_air_l_emit_str_const(s: Val, st: Val) -> Val {
    let dr = xa_air_l_intern_data("str_", "string", concat("S:", s), s, st);
    let vr = xa_air_l_fresh_val_loop("v", xa_air_l_st_vid(tail(dr)), xa_air_l_st_used(tail(dr)));
    let ins = xa_air_mk_inst(
        vec![vec![head(vr), "val"]],
        "h.const",
        vec![vec![sym("imm-data"), head(dr)]],
        vec![vec!["kind", "string"]],
        None,
        vec![vec!["slen", s.len()]]
    );
    cons(head(vr), xa_air_l_st_set_vid_inst(tail(dr), tail(vr), ins))
}

/// Emit an `h.const` producing the immediate `nil` value.
pub fn xa_air_l_emit_nil(st: Val) -> Val {
    xa_air_l_emit1("v", "val", "h.const", vec![vec![sym("imm-nil")]], st)
}

/// Emit an `h.const` producing the immediate `t` value.
pub fn xa_air_l_emit_t(st: Val) -> Val {
    xa_air_l_emit1("v", "val", "h.const", vec![vec![sym("imm-t")]], st)
}

/// Emit an immediate `h.const` for 61-bit fixnums, or intern wider integers as `bigint` module data.
pub fn xa_air_l_emit_int(n: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_l_fixnum_fits(n))) {
        let r = xa_air_l_emit1("v", "val", "h.const", vec![vec![sym("imm-i"), n]], st);
        cons(head(r), xa_vlin_sv_put_ci(head(r), n, tail(r)))
    } else {
        let dr = xa_air_l_intern_data("bi_", "bigint", concat("B:", number_to_string(n)), n, st);
        xa_air_l_emit1_facts("v", "val", "h.const", vec![vec![sym("imm-data"), head(dr)]], vec![vec!["kind", "bigint"]], tail(dr))
    }
}

/// Intern an `f64` constant in module data and emit an `h.const` referencing its label. No `(kind f64)` fact is
/// attached: a speculative fixed-offset load inside a branch the optimizer has not yet proven dead would then be
/// bounds-checked against the `f64` header window and rejected by `xa-air-verify-mod`.
pub fn xa_air_l_emit_f64(f: Val, st: Val) -> Val {
    let dr = xa_air_l_intern_data("f64_", "f64", concat("F:", f64_to_str(f)), f, st);
    xa_air_l_emit1("v", "val", "h.const", vec![vec![sym("imm-data"), head(dr)]], tail(dr))
}

/// True when element x is a list headed by the reader's `__xa_vec_lit` vector-literal marker.
pub fn xa_air_l_vec_lit_head_p(x: Val) -> bool {
    if pairp(x) {
        (if symbolp(head(x)) { xa_air_l_sym_eq(head(x), "__xa_vec_lit") } else { None })
    } else {
        None
    }
}

/// Push every car of list spine x, then a non-nil improper tail (or embedded `__xa_vec_lit` tail), onto the element worklist.
pub fn xa_air_l_ml_spine_push(x: Val, work: Val) -> Val {
    if al_truthy(&(xa_air_l_vec_lit_head_p(x))) {
        cons(x, work)
    } else if pairp(x) {
        xa_air_l_ml_spine_push(tail(x), cons(head(x), work))
    } else if x.is_none() {
        work
    } else {
        cons(x, work)
    }
}

/// Push the elements of vector v from index i onto acc (the result is the element list reversed).
pub fn xa_air_l_ml_vec_rev(v: Val, i: i64, acc: Val) -> Val {
    if (i >= v.len()) {
        acc
    } else {
        xa_air_l_ml_vec_rev(v, al_wrap((i + 1)), cons(al_vec_ref(v, i), acc))
    }
}

/// Scan a worklist of element-position values for a `(__xa_vec_lit ...)` form inside pairs or vectors.
pub fn xa_air_l_has_vec_lit_loop(work: Val) -> bool {
    if work.is_none() {
        None
    } else {
        let x = head(work);
        if al_truthy(&(xa_air_l_vec_lit_head_p(x))) {
            true
        } else if pairp(x) {
            xa_air_l_has_vec_lit_loop(xa_air_l_ml_spine_push(x, tail(work)))
        } else if vecp(x) {
            xa_air_l_has_vec_lit_loop(xa_air_l_ml_vec_rev(x, 0, tail(work)))
        } else {
            xa_air_l_has_vec_lit_loop(tail(work))
        }
    }
}

/// Turn reversed elements into `(v e)` conversion items in source order ahead of work.
pub fn xa_air_l_ml_push_rev(rev: Val, work: Val) -> Val {
    if rev.is_none() {
        work
    } else {
        xa_air_l_ml_push_rev(tail(rev), cons(vec![sym("v"), head(rev)], work))
    }
}

/// Pop n converted values from vals onto acc (restoring source order); returns (acc . remaining-vals).
pub fn xa_air_l_ml_pop(n: i64, vals: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(acc, vals)
    } else {
        xa_air_l_ml_pop(al_wrap((n - 1)), tail(vals), cons(head(vals), acc))
    }
}

/// Walk list spine x collecting its cars reversed and their count (stopping before embedded proper `__xa_vec_lit` tails); returns (rev-cars n tail).
pub fn xa_air_l_ml_spine(x: Val, rev: Val, n: i64) -> Val {
    if (pairp(x) &&
        (!((n > 0) && al_truthy(&(xa_air_l_vec_lit_head_p(x))) && al_truthy(&(xa_air_proper_list_p(x)))))) {
        xa_air_l_ml_spine(tail(x), cons(head(x), rev), al_wrap((n + 1)))
    } else {
        vec![rev, n, x]
    }
}

/// Iterative post-order rebuild: `(v x)` converts an element, `(w n)` pops n values into a vector and
/// `(l n tail?)` pops n cars (after the converted improper tail when tail? is set) into a list.
pub fn xa_air_l_ml_loop(work: Val, vals: Val) -> Val {
    if work.is_none() {
        head(vals)
    } else {
        let it = head(work);
        let rest = tail(work);
        let tag = head(it);
        if al_eq(tag, sym("v")) {
            let x = nth(1, it);
            if (al_truthy(&(xa_air_l_vec_lit_head_p(x))) && al_truthy(&(xa_air_proper_list_p(x)))) {
                xa_air_l_ml_loop(xa_air_l_ml_push_rev(reverse(tail(x)), cons(vec![sym("w"), xa_list_len(tail(x))], rest)), vals)
            } else if pairp(x) {
                let sp = xa_air_l_ml_spine(x, None, 0);
                let tl = nth(2, sp);
                let has_tl = (!tl.is_none());
                let rev = (if al_truthy(&(has_tl)) { cons(tl, head(sp)) } else { head(sp) });
                xa_air_l_ml_loop(xa_air_l_ml_push_rev(rev, cons(vec![sym("l"), nth(1, sp), has_tl], rest)), vals)
            } else if vecp(x) {
                xa_air_l_ml_loop(xa_air_l_ml_push_rev(xa_air_l_ml_vec_rev(x, 0, None), cons(vec![sym("w"), x.len()], rest)), vals)
            } else {
                xa_air_l_ml_loop(rest, cons(x, vals))
            }
        } else if al_eq(tag, sym("w")) {
            let pr = xa_air_l_ml_pop(nth(1, it), vals, None);
            xa_air_l_ml_loop(rest, cons(xa_air_list_to_vec(head(pr)), tail(pr)))
        } else {
            let has_tl = nth(2, it);
            let tl = (if al_truthy(&(has_tl)) { head(vals) } else { None });
            let vals1 = (if al_truthy(&(has_tl)) { tail(vals) } else { vals });
            let pr = xa_air_l_ml_pop(nth(1, it), vals1, tl);
            xa_air_l_ml_loop(rest, cons(head(pr), tail(pr)))
        }
    }
}

/// Materialize every nested `(__xa_vec_lit ...)` form of quoted or vector literal data into a real vector (improper
/// pairs preserved) so module data, `--emit-air` text and alien-air-eval agree with native code; marker-free data is
/// returned unchanged.
pub fn xa_air_l_materialize_vec_lits(x: Val) -> Val {
    if al_truthy(&(xa_air_l_has_vec_lit_loop(vec![x]))) {
        xa_air_l_ml_loop(vec![vec![sym("v"), x]], None)
    } else {
        x
    }
}

/// Emit a quoted cons-list constant keyed by source datum identity `src` (distinct source literals never alias under
/// `eq`, while copies sharing one source datum share its label). No `(kind pair)` fact is attached: speculative tag-5
/// header reads (`rt_b_at`, `vecp`) inside a branch the optimizer has not yet proven dead would then be bounds-checked
/// against the pair window `[-1..15]` and rejected by `xa-air-verify-mod`.
pub fn xa_air_l_emit_pair_data_src(src: Val, p0: Val, st: Val) -> Val {
    let p = xa_air_l_materialize_vec_lits(p0);
    let dr = xa_air_l_ident_data("pair_", "pair", src, p, st);
    xa_air_l_emit1("v", "val", "h.const", vec![vec![sym("imm-data"), head(dr)]], tail(dr))
}

/// Emit a constant vector literal keyed by source datum identity `src` (distinct source literals never alias under
/// `eq`, while copies sharing one source datum share its label) with `(kind vec)` fact.
pub fn xa_air_l_emit_vec_data_src(src: Val, v0: Val, st: Val) -> Val {
    let v = xa_air_l_materialize_vec_lits(v0);
    let dr = xa_air_l_ident_data("vec_", "vec", src, v, st);
    let r = xa_air_l_emit1_facts("v", "val", "h.const", vec![vec![sym("imm-data"), head(dr)]], vec![vec!["kind", "vec"]], tail(dr));
    cons(head(r), xa_vlin_sv_put_vs(head(r), 104, v.len(), tail(r)))
}

/// Emit a constant vector literal keyed by `v0`'s own object identity.
pub fn xa_air_l_emit_vec_data(v0: Val, st: Val) -> Val {
    xa_air_l_emit_vec_data_src(v0, v0, st)
}

/// Emit an `h.const` producing an immediate symbol value.
pub fn xa_air_l_emit_sym(s: Val, st: Val) -> Val {
    xa_air_l_emit1("v", "val", "h.const", vec![vec![sym("imm-sym"), s]], st)
}

/// Materialize a `b1` condition into a boxed Lisp boolean (`t` or `nil`) using a branch diamond and join block.
pub fn xa_air_l_b1_to_val(cvar: Val, st: Val) -> Val {
    let brt = xa_air_l_fresh_blk("bt_", st);
    let bt = head(brt);
    let brf = xa_air_l_fresh_blk("bf_", tail(brt));
    let bf = head(brf);
    let brj = xa_air_l_fresh_blk("bj_", tail(brf));
    let bj = head(brj);
    let vr = xa_air_l_fresh_val("b_", tail(brj));
    let rnm = head(vr);
    let st1 = tail(vr);
    let term = xa_air_mk_term(
        "br",
        vec![vec![sym("var"), cvar], vec![sym("blk-ref"), bt, None], vec![sym("blk-ref"), bf, None]],
        None,
        None
    );
    let st2 = xa_air_l_close_blk(term, st1);
    let st3 = xa_air_l_open_blk(bt, None, None, st2);
    let rt = xa_air_l_emit_t(st3);
    let st4 = xa_air_l_close_blk(xa_air_mk_term("jump", vec![vec![sym("blk-ref"), bj, vec![vec![sym("var"), head(rt)]]]], None, None), tail(rt));
    let st5 = xa_air_l_open_blk(bf, None, None, st4);
    let rf = xa_air_l_emit_nil(st5);
    let __th_1 = xa_air_l_close_blk(xa_air_mk_term("jump", vec![vec![sym("blk-ref"), bj, vec![vec![sym("var"), head(rf)]]]], None, None), tail(rf));
    let __th_2 = xa_air_l_open_blk(bj, vec![vec![rnm, "val", None]], None, __th_1);
    cons(rnm, __th_2)
}

/// Normalize a list of SSA values to a target arity by truncating or padding trailing slots with `nil`.
pub fn xa_air_l_pad_vals_loop(vns: Val, target_n: Val, st: Val, acc: Val) -> Val {
    if (target_n <= 0) {
        cons(reverse(acc), st)
    } else if pairp(vns) {
        xa_air_l_pad_vals_loop(tail(vns), al_wrap((target_n - 1)), st, cons(head(vns), acc))
    } else {
        let nr = xa_air_l_emit_nil(st);
        xa_air_l_pad_vals_loop(None, al_wrap((target_n - 1)), tail(nr), cons(head(nr), acc))
    }
}

/// Map a canonical lowercase type annotation name (e.g. `i64`, `str`, `fn`) to its AIR runtime guard kind.
pub fn xa_air_l_guard_kind_sym(s: Val) -> Val {
    let low = string_downcase(s);
    if ((low == "i64") || (low == "fixnum") || (low == "fix")) {
        "fix"
    } else if ((low == "int") || (low == "integer")) {
        "int"
    } else if ((low == "num") || (low == "number")) {
        "number"
    } else if ((low == "str") || (low == "string")) {
        "string"
    } else if ((low == "sym") || (low == "symbol")) {
        "symbol"
    } else if ((low == "vec") || (low == "vector")) {
        "vec"
    } else if (low == "map") {
        "map"
    } else if (low == "pair") {
        "pair"
    } else if (low == "list") {
        "list"
    } else if ((low == "f64") || (low == "float")) {
        "f64"
    } else if (low == "pid") {
        "pid"
    } else if (low == "slice") {
        "slice"
    } else if (low == "strbuf") {
        "strbuf"
    } else if ((low == "ext-bytes") || (low == "mut-bytes")) {
        low
    } else if ((low == "closure") || (low == "fn") || (low == "function")) {
        "closure"
    } else if ((low == "f64-vec") ||
        (low == "i64-vec") ||
        (low == "f32-vec") ||
        (low == "i32-vec") ||
        (low == "u8-vec") ||
        (low == "bigint") ||
        (low == "future") ||
        (low == "cell") ||
        (low == "hnode") ||
        (low == "raw-f64-struct") ||
        (low == "raw-i64-struct")) {
        low
    } else {
        None
    }
}

/// Extract an AIR guard kind from a parameter or return type annotation (stripping leading `!` and
/// handling compound heads).
pub fn xa_air_l_guard_kind(typ: Val) -> Val {
    if symbolp(typ) {
        let s = symbol_to_string(typ);
        if ((s.len() > 1) && (al_at(s, 0) == 33)) {
            xa_air_l_guard_kind_sym((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            xa_air_l_guard_kind_sym(s)
        }
    } else if stringp(typ) {
        xa_air_l_guard_kind_sym(typ)
    } else if (pairp(typ) && al_truthy(&(xa_air_proper_list_p(typ))) && symbolp(head(typ))) {
        let hs = string_downcase(symbol_to_string(head(typ)));
        if (hs == "pair") {
            "pair"
        } else if (hs == "list") {
            "list"
        } else if ((hs == "vec") || (hs == "vector") || (hs == "!vec")) {
            "vec"
        } else if ((hs == "map") || (hs == "!map")) {
            "map"
        } else if (hs == "future") {
            "future"
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a parameter name can serve directly as an AIR SSA identifier without alpha-renaming.
pub fn xa_air_l_valid_ssa_nm_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() > 0) &&
            (
                (!(nm == "t")) &&
                ((!(nm == "nil")) && (!xa_air_val_ident_str(string_to_symbol(nm)).is_none()))
            )
        )
    )
}

/// Synthesize a collision-free `p_<raw>_<idx>` SSA identifier for a parameter whose source name is not
/// valid in AIR.
pub fn xa_air_l_fresh_param_name(raw_nm: Val, idx: Val, seen: Val) -> Val {
    let cand = xa_cat4("p_", raw_nm, "_", number_to_string(idx));
    if (al_truthy(&(xa_air_l_valid_ssa_nm_p(cand))) && (xa_sb_has_p(cand, seen)).is_none()) {
        cons(cand, al_wrap((idx + 1)))
    } else {
        xa_air_l_fresh_param_name(raw_nm, al_wrap((idx + 1)), seen)
    }
}

/// Extract an Alien source variable name from a symbol (allowing the empty symbol `||`).
pub fn xa_air_l_var_sym_str(x: Val) -> Val {
    if symbolp(x) {
        symbol_to_string(x)
    } else {
        None
    }
}

/// Parse a single untyped `x` or typed `(x Type)` parameter form into `(name . guard-kind)`.
pub fn xa_air_l_parse_param(p: Val) -> Val {
    if symbolp(p) {
        let nm = xa_air_l_var_sym_str(p);
        if nm.is_none() {
            xa_air_err("air-lower: invalid parameter name")
        } else {
            xa_air_ok(cons(nm, None))
        }
    } else if (pairp(p) && al_truthy(&(xa_air_proper_list_p(p))) && (xa_list_len(p) >= 2)) {
        let nm = xa_air_l_var_sym_str(head(p));
        if nm.is_none() {
            xa_air_err("air-lower: invalid typed parameter name")
        } else {
            xa_air_ok(cons(nm, xa_air_l_guard_kind(nth(1, p))))
        }
    } else {
        xa_air_err("air-lower: malformed parameter")
    }
}

/// Validate parameter forms in order, rejecting malformed entries and duplicate names.
pub fn xa_air_l_parse_params_collect(ps: Val, seen: Val, raws_rev: Val) -> Val {
    if ps.is_none() {
        xa_air_ok(cons(reverse(raws_rev), seen))
    } else {
        let pr = xa_air_l_parse_param(head(ps));
        if al_truthy(&(xa_air_err_p(pr))) {
            pr
        } else {
            let nm = head(tail(pr));
            let gk = tail(tail(pr));
            if al_truthy(&(xa_sb_has_p(nm, seen))) {
                xa_air_err(concat("air-lower: duplicate parameter ", nm))
            } else {
                xa_air_l_parse_params_collect(tail(ps), xa_sb_put(nm, true, seen), cons(cons(nm, gk), raws_rev))
            }
        }
    }
}

/// Assign valid AIR SSA identifiers to parsed parameters while preserving their guard kinds and raw source names.
pub fn xa_air_l_finalize_params_loop(raws: Val, seen: Val, idx: Val, pacc: Val, gacc: Val, rnacc: Val) -> Val {
    if raws.is_none() {
        vec![reverse(pacc), reverse(gacc), reverse(rnacc)]
    } else {
        let it = head(raws);
        let raw_nm = head(it);
        let gk = tail(it);
        if al_truthy(&(xa_air_l_valid_ssa_nm_p(raw_nm))) {
            xa_air_l_finalize_params_loop(tail(raws), seen, idx, cons(vec![raw_nm, "val", None], pacc), cons(gk, gacc), cons(raw_nm, rnacc))
        } else {
            let fr = xa_air_l_fresh_param_name(raw_nm, idx, seen);
            let ssa_nm = head(fr);
            xa_air_l_finalize_params_loop(tail(raws), xa_sb_put(ssa_nm, true, seen), tail(fr), cons(vec![ssa_nm, "val", None], pacc), cons(gk, gacc), cons(raw_nm, rnacc))
        }
    }
}

/// Parse a parameter list into `(ssa-params guard-kinds raw-names)` ready for entry block construction.
pub fn xa_air_l_parse_params_full(ps: Val) -> Val {
    let cr = xa_air_l_parse_params_collect(ps, HashMap::new(), None);
    if al_truthy(&(xa_air_err_p(cr))) {
        cr
    } else {
        let raws = head(tail(cr));
        let seen = tail(tail(cr));
        xa_air_ok(xa_air_l_finalize_params_loop(raws, seen, 0, None, None, None))
    }
}

/// Parse a parameter list and return only the `(ssa-params . guard-kinds)` projection.
pub fn xa_air_l_parse_params_loop(ps: Val, seen: Val, acc: Val, gacc: Val) -> Val {
    let fr = xa_air_l_parse_params_full(ps);
    if al_truthy(&(xa_air_err_p(fr))) {
        fr
    } else {
        xa_air_ok(cons(nth(0, tail(fr)), nth(1, tail(fr))))
    }
}

/// Parse a single `!cap` symbol into its capability bitmask, rejecting removed `!pure` and unknown caps.
pub fn xa_air_l_parse_one_cap(sym_2: Val) -> Val {
    if (!al_truthy(&(xa_air_l_bang_sym_p(sym_2)))) {
        xa_air_err(concat("air-lower: invalid capability annotation ", sym_2.to_string()))
    } else {
        let raw = symbol_to_string(sym_2);
        let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let bit = xa_air_cap_bit(low);
        if (low == "pure") {
            xa_air_err("air-lower: !pure is removed; functions are pure by default")
        } else if (bit == 0) {
            xa_air_err(concat("air-lower: unknown capability ", raw))
        } else {
            xa_air_ok(bit)
        }
    }
}

/// Combine a list of `!cap` capability symbols into a bitwise-OR capability mask.
pub fn xa_air_l_parse_cap_list(xs: Val, mask: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(mask)
    } else {
        let cr = xa_air_l_parse_one_cap(head(xs));
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            xa_air_l_parse_cap_list(tail(xs), (mask | tail(cr)))
        }
    }
}

/// Parse either a single `!cap` annotation or a non-empty list of capability annotations into a bitmask.
pub fn xa_air_l_parse_caps(c0: Val) -> Val {
    if symbolp(c0) {
        xa_air_l_parse_one_cap(c0)
    } else if (pairp(c0) && al_truthy(&(xa_air_proper_list_p(c0)))) {
        if c0.is_none() {
            xa_air_err("air-lower: empty capability list")
        } else {
            xa_air_l_parse_cap_list(c0, 0)
        }
    } else {
        xa_air_err("air-lower: malformed capability spec")
    }
}

/// Drop leading `requires`, `ensures`, and `decreases` contract clauses before lowering a function body.
pub fn xa_air_l_strip_contracts(body: Val) -> Val {
    if (pairp(body) && pairp(tail(body))) {
        let hn = xa_air_l_head_name(head(body));
        if ((hn == "requires") || (hn == "ensures") || (hn == "decreases")) {
            xa_air_l_strip_contracts(tail(body))
        } else {
            body
        }
    } else {
        body
    }
}

/// Determine the declared return-value count from a return type (`(values ...)` arity or 1).
pub fn xa_air_l_ret_count_from_type(rawret: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_air_proper_list_p(rawret))) &&
        al_truthy(&(xa_air_l_sym_eq(head(rawret), "values")))) {
        xa_list_len(tail(rawret))
    } else {
        1
    }
}

/// Map a list of `(values ...)` return types to guard kinds, returning nil when none require runtime checks.
pub fn xa_air_l_ret_guards_list(ts: Val, has_any: Val, acc: Val) -> Val {
    if ts.is_none() {
        if al_truthy(&(has_any)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let gk = xa_air_l_guard_kind(head(ts));
        xa_air_l_ret_guards_list(tail(ts), (if al_truthy(&(has_any)) { has_any } else { (!gk.is_none()) }), cons(gk, acc))
    }
}

/// Extract per-slot return guard kinds from a scalar or `(values ...)` return type annotation.
pub fn xa_air_l_ret_guards_from_type(rawret: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_air_proper_list_p(rawret))) &&
        al_truthy(&(xa_air_l_sym_eq(head(rawret), "values")))) {
        xa_air_l_ret_guards_list(tail(rawret), None, None)
    } else {
        let gk = xa_air_l_guard_kind(rawret);
        if gk.is_none() {
            None
        } else {
            vec![gk]
        }
    }
}

/// Parse a `let`/`let*` binding (`(x e)`, `((x T) e)`, or `(x !T e)`) into `(name rhs-expr)`.
pub fn xa_air_l_let_bind_name(b: Val) -> Val {
    if (!pairp(b)) {
        None
    } else {
        let b1 = tail(b);
        if (!pairp(b1)) {
            None
        } else {
            let b2 = tail(b1);
            let hd = head(b);
            if b2.is_none() {
                if symbolp(hd) {
                    vec![symbol_to_string(hd), head(b1)]
                } else if (pairp(hd) && symbolp(head(hd)) && al_truthy(&(xa_air_proper_list_p(tail(hd))))) {
                    vec![symbol_to_string(head(hd)), head(b1)]
                } else {
                    None
                }
            } else if (pairp(b2) && tail(b2).is_none() && symbolp(hd) && al_truthy(&(xa_air_l_bang_sym_p(head(b1))))) {
                vec![symbol_to_string(hd), head(b2)]
            } else {
                None
            }
        }
    }
}

/// Recognize special forms that are lowered structurally rather than called as ordinary functions or `->>` steps.
pub fn xa_air_l_special_form_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "__xa_vec_lit") ||
            (
                (hn == "__xa_uniq") ||
                (
                    (hn == "__xa_while") ||
                    (
                        (hn == "__xa_setq") ||
                        (
                            (hn == "__xa_raw_f64_struct") ||
                            (
                                (hn == "__xa_raw_f64_ref") ||
                                (
                                    (hn == "__xa_raw_i64_struct") ||
                                    (
                                        (hn == "__xa_raw_i64_ref") ||
                                        (
                                            (hn == "__xa_plain_vec_p") ||
                                            (
                                                (hn == "__xa_raw_f64_struct_p") ||
                                                (
                                                    (hn == "__xa_raw_i64_struct_p") ||
                                                    (
                                                        (hn == "__xa_lam_ret") ||
                                                        (
                                                            (hn == "lambda") ||
                                                            (
                                                                (hn == "->>") ||
                                                                (
                                                                    (hn == "progn") ||
                                                                    (
                                                                        (hn == "let") ||
                                                                        (
                                                                            (hn == "let*") ||
                                                                            (
                                                                                (hn == "if") ||
                                                                                (
                                                                                    (hn == "cond") ||
                                                                                    (
                                                                                        (hn == "case") ||
                                                                                        (
                                                                                            (hn == "and") ||
                                                                                            (
                                                                                                (hn == "or") ||
                                                                                                (
                                                                                                    (hn == "values") ||
                                                                                                    (
                                                                                                        (hn == "mv-let") ||
                                                                                                        (
                                                                                                            (hn == "bind") ||
                                                                                                            (
                                                                                                                (hn == "with-arena") ||
                                                                                                                (
                                                                                                                    (hn == "catch-return") ||
                                                                                                                    (
                                                                                                                        (hn == "return-val") ||
                                                                                                                        (
                                                                                                                            (hn == "def") ||
                                                                                                                            ((hn == "def-") || ((hn == "defun") || ((hn == "defun-local") || (hn == "export"))))
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Push every expression in a list onto the return-count analysis worklist with the same mode and environment.
pub fn xa_air_l_push_all_mode(exprs: Val, mode: Val, env: Val, in_catch: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else {
        xa_air_l_push_all_mode(tail(exprs), mode, env, in_catch, cons(vec![mode, head(exprs), env, in_catch], stk))
    }
}

/// Push a sequential body onto the return-count worklist, analyzing only the tail form in `mode` (and
/// non-tail forms when inside `catch-return`).
pub fn xa_air_l_push_seq_mode(exprs: Val, mode: Val, env: Val, in_catch: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else if tail(exprs).is_none() {
        cons(vec![mode, head(exprs), env, in_catch], stk)
    } else if al_truthy(&(in_catch)) {
        xa_air_l_push_seq_mode(tail(exprs), mode, env, in_catch, cons(vec![sym("scan-ret"), head(exprs), env, true], stk))
    } else {
        xa_air_l_push_seq_mode(tail(exprs), mode, env, in_catch, stk)
    }
}

/// Add all names bound by a `let` binding list into a lexical shadowing set.
pub fn xa_air_l_bind_let_names(bs: Val, env: Val) -> Val {
    if bs.is_none() {
        env
    } else {
        let bn = xa_air_l_let_bind_name(head(bs));
        if bn.is_none() {
            xa_air_l_bind_let_names(tail(bs), env)
        } else {
            xa_air_l_bind_let_names(tail(bs), xa_sb_put(head(bn), true, env))
        }
    }
}

/// Add a list of symbol names (e.g. `mv-let`/`bind` targets) into a lexical shadowing set.
pub fn xa_air_l_bind_sym_names(vs: Val, env: Val) -> Val {
    if vs.is_none() {
        env
    } else {
        let nm = xa_air_l_var_sym_str(head(vs));
        if nm.is_none() {
            xa_air_l_bind_sym_names(tail(vs), env)
        } else {
            xa_air_l_bind_sym_names(tail(vs), xa_sb_put(nm, true, env))
        }
    }
}

/// Walk `let`/`let*` bindings for return-count inference, scanning RHS forms inside `catch-return` and
/// updating sequential shadowing.
pub fn xa_air_l_push_let_binds(bs: Val, seq_p: Val, mode_rhs: Val, env: Val, in_catch: Val, stk: Val) -> Val {
    if bs.is_none() {
        cons(env, stk)
    } else {
        let bn = xa_air_l_let_bind_name(head(bs));
        let s1 = if (al_truthy(&(in_catch)) && (!bn.is_none())) {
            cons(vec![sym("scan-ret"), nth(1, bn), env, true], stk)
        } else {
            stk
        };
        let nenv = (if (al_truthy(&(seq_p)) && (!bn.is_none())) { xa_sb_put(head(bn), true, env) } else { env });
        xa_air_l_push_let_binds(tail(bs), seq_p, mode_rhs, nenv, in_catch, s1)
    }
}

/// Push `cond` test and body expressions onto the return-count inference worklist.
pub fn xa_air_l_push_cond_clauses(cls: Val, mode: Val, env: Val, in_catch: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_l_push_cond_clauses(tail(cls), mode, env, in_catch, stk)
        } else {
            let tst = head(cl);
            let cbdy = tail(cl);
            if cbdy.is_none() {
                xa_air_l_push_cond_clauses(tail(cls), mode, env, in_catch, cons(vec![mode, tst, env, in_catch], stk))
            } else {
                let __th_1 = (if al_truthy(&(in_catch)) { cons(vec![sym("scan-ret"), tst, env, true], stk) } else { stk });
                let __th_2 = xa_air_l_push_seq_mode(cbdy, mode, env, in_catch, __th_1);
                xa_air_l_push_cond_clauses(tail(cls), mode, env, in_catch, __th_2)
            }
        }
    }
}

/// Push `case` clause bodies onto the return-count worklist and track whether any clause has an empty body.
pub fn xa_air_l_push_case_clauses(cls: Val, mode: Val, env: Val, in_catch: Val, stk: Val, has_empty: Val) -> Val {
    if cls.is_none() {
        cons(has_empty, stk)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_l_push_case_clauses(tail(cls), mode, env, in_catch, stk, has_empty)
        } else {
            let cbdy = tail(cl);
            if cbdy.is_none() {
                xa_air_l_push_case_clauses(tail(cls), mode, env, in_catch, stk, true)
            } else {
                xa_air_l_push_case_clauses(tail(cls), mode, env, in_catch, xa_air_l_push_seq_mode(cbdy, mode, env, in_catch, stk), has_empty)
            }
        }
    }
}

/// Inside `catch-return`, queue non-final `->>` step arguments for `return-val` scanning.
pub fn xa_air_l_push_thread_nonlast(steps: Val, env: Val, stk: Val) -> Val {
    if (steps.is_none() || tail(steps).is_none()) {
        stk
    } else {
        let s = head(steps);
        let s1 = if (pairp(s) && al_truthy(&(xa_air_proper_list_p(s)))) {
            xa_air_l_push_all_mode(tail(s), sym("scan-ret"), env, true, stk)
        } else {
            stk
        };
        xa_air_l_push_thread_nonlast(tail(steps), env, s1)
    }
}

/// A negative inferred count describes a function whose actual result arity
/// follows its tail callee. Its AIR signature reserves up to eight value lanes.
pub fn xa_air_l_retcnt_capacity(rc: Val) -> Val {
    if (rc < 0) {
        8
    } else {
        rc
    }
}

/// Query either the scalar arities used during the module fixpoint or a read-only signature table view.
/// The latter avoids projecting the whole module before inferring each lambda or return-val expression.
// local
fn xa_air_l_retcnt_get(name: Val, arities: Val) -> Val {
    if pairp(arities) {
        nth(1, xa_sb_get_val(name, head(arities)))
    } else {
        xa_sb_get_val(name, arities)
    }
}

/// Test membership independently of the result count, preserving catch-return's unknown-callee rules.
// local
fn xa_air_l_retcnt_has_p(name: Val, arities: Val) -> Val {
    xa_sb_has_p(name, (if pairp(arities) { head(arities) } else { arities }))
}

/// Look up the inferred return-value count of a call target, returning -1 for dynamic/higher-order callees.
pub fn xa_air_l_infer_call_retcnt(hn: Val, env: Val, fn_ret_map: Val) -> Val {
    let alias_p = (if (!hn.is_none()) { xa_bi_alias_p(hn) } else { None });
    let name = (if al_truthy(&(alias_p)) { xa_bi_name(hn) } else { hn });
    let lexical_p = if (!al_truthy(&(alias_p))) {
        (if (!name.is_none()) { xa_sb_has_p(name, env) } else { None })
    } else {
        None
    };
    let rc = if (al_truthy(&(alias_p)) || al_truthy(&(lexical_p)) || name.is_none()) {
        None
    } else {
        xa_air_l_retcnt_get(name, fn_ret_map)
    };
    if (!rc.is_none()) {
        rc
    } else if ((!al_truthy(&(lexical_p))) && (name == "ffi-f64-dot-norm-ptr")) {
        2
    } else if (name.is_none() || al_truthy(&(lexical_p)) || (name == "funcall") || (name == "apply")) {
        -1
    } else {
        1
    }
}

/// Infer the return-value count of a call with arguments, resolving unshadowed known-fn/builtin `funcall`/`apply` targets.
pub fn xa_air_l_infer_call_retcnt_args(hn: Val, args: Val, env: Val, fn_ret_map: Val) -> Val {
    let alias_p = (if (!hn.is_none()) { xa_bi_alias_p(hn) } else { None });
    let name = (if al_truthy(&(alias_p)) { xa_bi_name(hn) } else { hn });
    let lexical_p = if (!al_truthy(&(alias_p))) {
        (if (!name.is_none()) { xa_sb_has_p(name, env) } else { None })
    } else {
        None
    };
    let rc = if (al_truthy(&(alias_p)) || al_truthy(&(lexical_p)) || name.is_none()) {
        None
    } else {
        xa_air_l_retcnt_get(name, fn_ret_map)
    };
    if (!rc.is_none()) {
        rc
    } else if ((!al_truthy(&(lexical_p))) && (name == "ffi-f64-dot-norm-ptr")) {
        2
    } else if ((!al_truthy(&(lexical_p))) && ((name == "funcall") || (name == "apply"))) {
        if (pairp(args) && symbolp(head(args)) && (!head(args).is_none()) && (!(al_eq(head(args), true)))) {
            let tnm = symbol_to_string(head(args));
            let t_alias = xa_bi_alias_p(tnm);
            let t_base = (if al_truthy(&(t_alias)) { xa_bi_name(tnm) } else { tnm });
            if ((t_base == "funcall") || (t_base == "apply")) {
                -1
            } else if ((!al_truthy(&(t_alias))) && al_truthy(&(xa_sb_has_p(t_base, env)))) {
                -1
            } else if ((!al_truthy(&(t_alias))) && al_truthy(&(xa_air_l_retcnt_has_p(t_base, fn_ret_map)))) {
                xa_air_l_retcnt_get(t_base, fn_ret_map)
            } else if (t_base == "ffi-f64-dot-norm-ptr") {
                2
            } else if al_truthy(&(xa_air_l_builtin_sym_p(t_base))) {
                1
            } else {
                -1
            }
        } else {
            -1
        }
    } else if (name.is_none() || al_truthy(&(lexical_p))) {
        -1
    } else {
        1
    }
}

/// Threaded pipeline arity handling for the return count worklist, resolving the final step call in tail position.
// local
fn xa_air_l_infer_retcnt_thread(mode: Val, args: Val, env: Val, in_catch: Val, rem: Val, fn_ret_map: Val, has_mv: Val, max_cnt: Val) -> Val {
    if args.is_none() {
        xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
    } else {
        let init = head(args);
        let steps = tail(args);
        if steps.is_none() {
            xa_air_l_infer_retcnt_loop(cons(vec![mode, init, env, in_catch], rem), fn_ret_map, has_mv, max_cnt)
        } else {
            let s1 = (if al_truthy(&(in_catch)) { cons(vec![sym("scan-ret"), init, env, true], rem) } else { rem });
            let s2 = (if al_truthy(&(in_catch)) { xa_air_l_push_thread_nonlast(steps, env, s1) } else { s1 });
            let ls = head(reverse(steps));
            let s3 = if (al_truthy(&(in_catch)) && pairp(ls) && al_truthy(&(xa_air_proper_list_p(ls)))) {
                xa_air_l_push_all_mode(tail(ls), sym("scan-ret"), env, true, s2)
            } else {
                s2
            };
            let lhn = (if symbolp(ls) { symbol_to_string(ls) } else { (if (pairp(ls) && al_truthy(&(xa_air_proper_list_p(ls))) && symbolp(head(ls))) { symbol_to_string(head(ls)) } else { None }) });
            if (!(al_eq(mode, sym("tail")))) {
                xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, max_cnt)
            } else {
                let rc = xa_air_l_infer_call_retcnt(lhn, env, fn_ret_map);
                if (rc < 0) {
                    -1
                } else if (rc == 1) {
                    xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, (if (max_cnt < 1) { 1 } else { max_cnt }))
                } else {
                    xa_air_l_infer_retcnt_loop(s3, fn_ret_map, true, (if (rc > max_cnt) { rc } else { max_cnt }))
                }
            }
        }
    }
}

/// Default call arity handling for the return count worklist, applying catch and tail rules to the resolved call.
// local
fn xa_air_l_infer_retcnt_call(mode: Val, args: Val, env: Val, in_catch: Val, hn: Val, rem: Val, fn_ret_map: Val, has_mv: Val, max_cnt: Val) -> Val {
    let s1 = if al_truthy(&(in_catch)) {
        xa_air_l_push_all_mode(args, sym("scan-ret"), env, true, rem)
    } else {
        rem
    };
    let rc = xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map);
    let bn = (if al_truthy(&(xa_bi_alias_p(hn))) { xa_bi_name(hn) } else { hn });
    if (al_truthy(&(in_catch)) &&
        ((rc < 0) ||
            al_truthy(&(xa_air_l_retcnt_has_p(hn, fn_ret_map))) ||
            (bn == "funcall") ||
            (bn == "apply"))) {
        -1
    } else if (!(al_eq(mode, sym("tail")))) {
        xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, max_cnt)
    } else if (rc < 0) {
        -1
    } else if (rc == 1) {
        xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, (if (max_cnt < 1) { 1 } else { max_cnt }))
    } else {
        xa_air_l_infer_retcnt_loop(s1, fn_ret_map, true, (if (rc > max_cnt) { rc } else { max_cnt }))
    }
}

/// Worklist-driven analyzer inferring a function body's return arity (1, N, or -1 for callee-forwarded
/// dynamic arity).
pub fn xa_air_l_infer_retcnt_loop(stk: Val, fn_ret_map: Val, has_mv: Val, max_cnt: Val) -> Val {
    if stk.is_none() {
        if al_truthy(&(has_mv)) {
            max_cnt
        } else {
            1
        }
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let mode = nth(0, it);
        let e = nth(1, it);
        let env = nth(2, it);
        let in_catch = nth(3, it);
        if (!pairp(e)) {
            let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
            xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
        } else if (!al_truthy(&(xa_air_proper_list_p(e)))) {
            xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
        } else if (!symbolp(head(e))) {
            if (al_eq(mode, sym("tail")) || al_truthy(&(in_catch))) {
                -1
            } else {
                xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
            }
        } else {
            let hn = symbol_to_string(head(e));
            let args = tail(e);
            if ((hn == "quote") || (hn == "lambda") || (hn == "__xa_vec_lit")) {
                let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
            } else if ((hn == "__xa_while") ||
                (hn == "__xa_raw_f64_struct") ||
                (hn == "__xa_raw_f64_ref") ||
                (hn == "__xa_raw_i64_struct") ||
                (hn == "__xa_raw_i64_ref") ||
                (hn == "__xa_plain_vec_p") ||
                (hn == "__xa_raw_f64_struct_p") ||
                (hn == "__xa_raw_i64_struct_p") ||
                (hn == "__xa_lam_ret")) {
                let s1 = if al_truthy(&(in_catch)) {
                    xa_air_l_push_all_mode(args, sym("scan-ret"), env, true, rem)
                } else {
                    rem
                };
                let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
            } else if (hn == "__xa_setq") {
                let s1 = if (al_truthy(&(in_catch)) && pairp(tail(args))) {
                    cons(vec![sym("scan-ret"), nth(1, args), env, true], rem)
                } else {
                    rem
                };
                let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
            } else if (hn == "__xa_uniq") {
                if pairp(tail(args)) {
                    xa_air_l_infer_retcnt_loop(cons(vec![mode, nth(1, args), env, in_catch], rem), fn_ret_map, has_mv, max_cnt)
                } else {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                }
            } else if (hn == "values") {
                let s1 = if al_truthy(&(in_catch)) {
                    xa_air_l_push_all_mode(args, sym("scan-ret"), env, true, rem)
                } else {
                    rem
                };
                if al_eq(mode, sym("tail")) {
                    let nv = xa_list_len(args);
                    xa_air_l_infer_retcnt_loop(s1, fn_ret_map, true, (if (nv > max_cnt) { nv } else { max_cnt }))
                } else {
                    xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, max_cnt)
                }
            } else if ((hn == "progn") || (hn == "with-arena")) {
                if args.is_none() {
                    let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
                } else {
                    xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(args, mode, env, in_catch, rem), fn_ret_map, has_mv, max_cnt)
                }
            } else if (hn == "catch-return") {
                if al_eq(mode, sym("scan-ret")) {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                } else if args.is_none() {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, (if (max_cnt < 1) { 1 } else { max_cnt }))
                } else {
                    xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(args, sym("tail"), env, true, rem), fn_ret_map, has_mv, max_cnt)
                }
            } else if (hn == "return-val") {
                if al_truthy(&(in_catch)) {
                    if pairp(args) {
                        xa_air_l_infer_retcnt_loop(cons(vec![sym("tail"), head(args), env, true], rem), fn_ret_map, has_mv, max_cnt)
                    } else {
                        xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, (if (max_cnt < 1) { 1 } else { max_cnt }))
                    }
                } else {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                }
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                } else {
                    let seq_p = (hn == "let*");
                    let pr = xa_air_l_push_let_binds(head(args), seq_p, sym("scan-ret"), env, in_catch, rem);
                    let nenv = (if al_truthy(&(seq_p)) { head(pr) } else { xa_air_l_bind_let_names(head(args), env) });
                    let s1 = tail(pr);
                    let bdy = tail(args);
                    if bdy.is_none() {
                        let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                        xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
                    } else {
                        xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1), fn_ret_map, has_mv, max_cnt)
                    }
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                } else {
                    let vars = head(args);
                    let prod = nth(1, args);
                    let bdy = tail(tail(args));
                    let nenv = xa_air_l_bind_sym_names(vars, env);
                    let s1 = (if al_truthy(&(in_catch)) { cons(vec![sym("scan-ret"), prod, env, true], rem) } else { rem });
                    if bdy.is_none() {
                        let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                        xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
                    } else {
                        xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1), fn_ret_map, has_mv, max_cnt)
                    }
                }
            } else if (hn == "if") {
                if tail(args).is_none() {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                } else {
                    let s1 = if al_truthy(&(in_catch)) {
                        cons(vec![sym("scan-ret"), nth(0, args), env, true], rem)
                    } else {
                        rem
                    };
                    let s2 = cons(vec![mode, nth(1, args), env, in_catch], s1);
                    let has_els = pairp(tail(tail(args)));
                    let s3 = (if al_truthy(&(has_els)) { cons(vec![mode, nth(2, args), env, in_catch], s2) } else { s2 });
                    let nc = if ((!al_truthy(&(has_els))) && al_eq(mode, sym("tail")) && (max_cnt < 1)) {
                        1
                    } else {
                        max_cnt
                    };
                    xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, nc)
                }
            } else if (hn == "cond") {
                if args.is_none() {
                    let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
                } else {
                    xa_air_l_infer_retcnt_loop(xa_air_l_push_cond_clauses(args, mode, env, in_catch, rem), fn_ret_map, has_mv, max_cnt)
                }
            } else if (hn == "case") {
                if args.is_none() {
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                } else {
                    let s1 = if al_truthy(&(in_catch)) {
                        cons(vec![sym("scan-ret"), head(args), env, true], rem)
                    } else {
                        rem
                    };
                    let cr = xa_air_l_push_case_clauses(tail(args), mode, env, in_catch, s1, None);
                    let nc = if ((tail(args).is_none() || al_truthy(&(head(cr)))) && al_eq(mode, sym("tail")) && (max_cnt < 1)) {
                        1
                    } else {
                        max_cnt
                    };
                    xa_air_l_infer_retcnt_loop(tail(cr), fn_ret_map, has_mv, nc)
                }
            } else if ((hn == "and") || (hn == "or")) {
                if args.is_none() {
                    let nc = (if (al_eq(mode, sym("tail")) && (max_cnt < 1)) { 1 } else { max_cnt });
                    xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
                } else {
                    xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(args, mode, env, in_catch, rem), fn_ret_map, has_mv, max_cnt)
                }
            } else if ((hn == "->>") && al_truthy(&(in_catch)) && pairp(tail(args))) {
                -1
            } else if (hn == "->>") {
                xa_air_l_infer_retcnt_thread(mode, args, env, in_catch, rem, fn_ret_map, has_mv, max_cnt)
            } else {
                xa_air_l_infer_retcnt_call(mode, args, env, in_catch, hn, rem, fn_ret_map, has_mv, max_cnt)
            }
        }
    }
}

/// Seed a lexical shadowing set with parameter names from either string names or `(name ...)` descriptors.
pub fn xa_air_l_seed_param_names_set(params: Val, m: Val) -> Val {
    if params.is_none() {
        m
    } else {
        let it = head(params);
        xa_air_l_seed_param_names_set(tail(params), xa_sb_put((if stringp(it) { it } else { nth(0, it) }), true, m))
    }
}

/// Infer the return-value arity of a single expression in tail position.
pub fn xa_air_l_infer_expr_retcnt(expr: Val, env: Val, fn_ret_map: Val) -> Val {
    xa_air_l_infer_retcnt_loop(vec![vec![sym("tail"), expr, env, None]], fn_ret_map, None, 0)
}

/// Infer the return-value arity of a function or lambda from its tail body expression and parameter shadowing set.
pub fn xa_air_l_infer_fn_retcnt(body: Val, params: Val, fn_ret_map: Val) -> Val {
    let last_b = head(reverse(body));
    let env0 = xa_air_l_seed_param_names_set(params, HashMap::new());
    xa_air_l_infer_expr_retcnt(last_b, env0, fn_ret_map)
}

/// Initialize the function return-count map from parsed top-level definition records.
pub fn xa_air_l_fnsigs_to_retmap_defs(defs: Val, m: Val) -> Val {
    if defs.is_none() {
        m
    } else {
        let d = head(defs);
        xa_air_l_fnsigs_to_retmap_defs(tail(defs), xa_sb_put(nth(0, d), nth(2, d), m))
    }
}

/// The prefilter must admit every call the fixed-point pass could widen.
pub fn xa_air_l_call_can_mv_p(hn: Val, env: Val, mv_set: Val, fn_ret_map: Val) -> Val {
    if (!(xa_air_l_infer_call_retcnt(hn, env, fn_ret_map) == 1)) {
        true
    } else {
        if (!hn.is_none()) {
            (if (!al_truthy(&(xa_bi_alias_p(hn)))) { xa_sb_has_p(hn, mv_set) } else { None })
        } else {
            None
        }
    }
}

/// Prefilter helper checking whether a call (including `funcall`/`apply` of a candidate callee) may yield multiple values.
pub fn xa_air_l_call_can_mv_p_args(hn: Val, args: Val, env: Val, mv_set: Val, fn_ret_map: Val) -> Val {
    if (!(xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map) == 1)) {
        true
    } else {
        al_or(
            if (!hn.is_none()) {
                (if (!al_truthy(&(xa_bi_alias_p(hn)))) { xa_sb_has_p(hn, mv_set) } else { None })
            } else {
                None
            },
            || {
                let bn = (if ((!hn.is_none()) && al_truthy(&(xa_bi_alias_p(hn)))) { xa_bi_name(hn) } else { hn });
                if ((bn == "funcall") || (bn == "apply")) {
                    if pairp(args) {
                        if symbolp(head(args)) {
                            {
                                let tnm = symbol_to_string(head(args));
                                (if (!al_truthy(&(xa_bi_alias_p(tnm)))) { xa_sb_has_p(tnm, mv_set) } else { None })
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
        )
    }
}

/// Fast prefilter worklist checking whether an expression can return multiple values or forward a dynamic
/// multi-value tail call.
pub fn xa_air_l_expr_can_mv_loop(stk: Val, mv_set: Val, fn_ret_map: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let mode = nth(0, it);
        let e = nth(1, it);
        let env = nth(2, it);
        let in_catch = nth(3, it);
        if ((!pairp(e)) || (!al_truthy(&(xa_air_proper_list_p(e))))) {
            xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
        } else if (!symbolp(head(e))) {
            if al_eq(mode, sym("tail")) {
                true
            } else {
                if al_truthy(&(in_catch)) {
                    in_catch
                } else {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                }
            }
        } else {
            let hn = symbol_to_string(head(e));
            let args = tail(e);
            if ((hn == "quote") || (hn == "lambda") || (hn == "__xa_vec_lit")) {
                xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
            } else if ((hn == "__xa_while") ||
                (hn == "__xa_raw_f64_struct") ||
                (hn == "__xa_raw_f64_ref") ||
                (hn == "__xa_raw_i64_struct") ||
                (hn == "__xa_raw_i64_ref") ||
                (hn == "__xa_plain_vec_p") ||
                (hn == "__xa_raw_f64_struct_p") ||
                (hn == "__xa_raw_i64_struct_p") ||
                (hn == "__xa_lam_ret")) {
                xa_air_l_expr_can_mv_loop(if al_truthy(&(in_catch)) {
                    xa_air_l_push_all_mode(args, sym("scan-ret"), env, true, rem)
                } else {
                    rem
                }, mv_set, fn_ret_map)
            } else if (hn == "__xa_setq") {
                xa_air_l_expr_can_mv_loop(if (al_truthy(&(in_catch)) && pairp(tail(args))) {
                    cons(vec![sym("scan-ret"), nth(1, args), env, true], rem)
                } else {
                    rem
                }, mv_set, fn_ret_map)
            } else if (hn == "__xa_uniq") {
                xa_air_l_expr_can_mv_loop((if pairp(tail(args)) { cons(vec![mode, nth(1, args), env, in_catch], rem) } else { rem }), mv_set, fn_ret_map)
            } else if (hn == "values") {
                if (al_eq(mode, sym("tail")) && (!(xa_list_len(args) == 1))) {
                    true
                } else {
                    xa_air_l_expr_can_mv_loop(if al_truthy(&(in_catch)) {
                        xa_air_l_push_all_mode(args, sym("scan-ret"), env, true, rem)
                    } else {
                        rem
                    }, mv_set, fn_ret_map)
                }
            } else if ((hn == "progn") || (hn == "with-arena") || (hn == "and") || (hn == "or")) {
                xa_air_l_expr_can_mv_loop((if args.is_none() { rem } else { xa_air_l_push_seq_mode(args, mode, env, in_catch, rem) }), mv_set, fn_ret_map)
            } else if (hn == "catch-return") {
                if (al_eq(mode, sym("scan-ret")) || args.is_none()) {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                } else {
                    xa_air_l_expr_can_mv_loop(xa_air_l_push_seq_mode(args, sym("tail"), env, true, rem), mv_set, fn_ret_map)
                }
            } else if (hn == "return-val") {
                xa_air_l_expr_can_mv_loop(if (al_truthy(&(in_catch)) && pairp(args)) {
                    cons(vec![sym("tail"), head(args), env, true], rem)
                } else {
                    rem
                }, mv_set, fn_ret_map)
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                } else {
                    let seq_p = (hn == "let*");
                    let pr = xa_air_l_push_let_binds(head(args), seq_p, sym("scan-ret"), env, in_catch, rem);
                    let nenv = (if al_truthy(&(seq_p)) { head(pr) } else { xa_air_l_bind_let_names(head(args), env) });
                    let s1 = tail(pr);
                    let bdy = tail(args);
                    xa_air_l_expr_can_mv_loop((if bdy.is_none() { s1 } else { xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1) }), mv_set, fn_ret_map)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                } else {
                    let nenv = xa_air_l_bind_sym_names(head(args), env);
                    let s1 = if al_truthy(&(in_catch)) {
                        cons(vec![sym("scan-ret"), nth(1, args), env, true], rem)
                    } else {
                        rem
                    };
                    let bdy = tail(tail(args));
                    xa_air_l_expr_can_mv_loop((if bdy.is_none() { s1 } else { xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1) }), mv_set, fn_ret_map)
                }
            } else if (hn == "if") {
                if tail(args).is_none() {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                } else {
                    let s1 = if al_truthy(&(in_catch)) {
                        cons(vec![sym("scan-ret"), nth(0, args), env, true], rem)
                    } else {
                        rem
                    };
                    let s2 = cons(vec![mode, nth(1, args), env, in_catch], s1);
                    let s3 = (if pairp(tail(tail(args))) { cons(vec![mode, nth(2, args), env, in_catch], s2) } else { s2 });
                    xa_air_l_expr_can_mv_loop(s3, mv_set, fn_ret_map)
                }
            } else if (hn == "cond") {
                xa_air_l_expr_can_mv_loop((if args.is_none() { rem } else { xa_air_l_push_cond_clauses(args, mode, env, in_catch, rem) }), mv_set, fn_ret_map)
            } else if (hn == "case") {
                if args.is_none() {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                } else {
                    let s1 = if al_truthy(&(in_catch)) {
                        cons(vec![sym("scan-ret"), head(args), env, true], rem)
                    } else {
                        rem
                    };
                    let cr = xa_air_l_push_case_clauses(tail(args), mode, env, in_catch, s1, None);
                    xa_air_l_expr_can_mv_loop(tail(cr), mv_set, fn_ret_map)
                }
            } else if (hn == "->>") {
                if args.is_none() {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                } else if tail(args).is_none() {
                    xa_air_l_expr_can_mv_loop(cons(vec![mode, head(args), env, in_catch], rem), mv_set, fn_ret_map)
                } else if al_truthy(&(in_catch)) {
                    true
                } else if al_eq(mode, sym("tail")) {
                    let step = head(reverse(tail(args)));
                    let head_2 = (if pairp(step) { head(step) } else { step });
                    let lhn = (if symbolp(head_2) { symbol_to_string(head_2) } else { None });
                    al_or(
                        xa_air_l_call_can_mv_p(lhn, env, mv_set, fn_ret_map),
                        || xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                    )
                } else {
                    xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                }
            } else {
                let bn = (if al_truthy(&(xa_bi_alias_p(hn))) { xa_bi_name(hn) } else { hn });
                al_or(
                    if al_truthy(&((if al_truthy(&(in_catch)) { in_catch } else { al_eq(mode, sym("tail")) }))) {
                        xa_air_l_call_can_mv_p_args(hn, args, env, mv_set, fn_ret_map)
                    } else {
                        None
                    },
                    || al_or(
                        if al_truthy(&(in_catch)) {
                            al_or(xa_sb_has_p(hn, fn_ret_map), || ((bn == "funcall") || (bn == "apply")))
                        } else {
                            None
                        },
                        || xa_air_l_expr_can_mv_loop(if al_truthy(&(in_catch)) {
                            xa_air_l_push_all_mode(args, sym("scan-ret"), env, true, rem)
                        } else {
                            rem
                        }, mv_set, fn_ret_map)
                    )
                )
            }
        }
    }
}

/// Collect top-level functions lacking explicit return annotations as candidates for multi-value arity widening.
pub fn xa_air_l_build_mv_cand_set(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        xa_air_l_build_mv_cand_set(tail(defs), if (al_truthy(&(nth(5, d))) || al_truthy(&(nth(8, d)))) {
            acc
        } else {
            xa_sb_put(nth(0, d), true, acc)
        })
    }
}

/// Last proper element of non-empty list `xs` without reversing.
// local
fn xa_air_l_last_car(xs: Val) -> Val {
    if pairp(tail(xs)) {
        xa_air_l_last_car(tail(xs))
    } else {
        head(xs)
    }
}

/// Filter unannotated definitions down to those whose bodies can potentially return multiple values.
pub fn xa_air_l_filter_mv_defs(defs: Val, mv_set: Val, fn_ret_map: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let is_main = nth(5, d);
        let has_ret = nth(8, d);
        if (al_truthy(&(is_main)) || al_truthy(&(has_ret))) {
            xa_air_l_filter_mv_defs(tail(defs), mv_set, fn_ret_map, acc)
        } else {
            let b = nth(4, d);
            let last_b = (if pairp(b) { xa_air_l_last_car(b) } else { None });
            let env0 = xa_air_l_seed_param_names_set(nth(9, d), HashMap::new());
            let keep = xa_air_l_expr_can_mv_loop(vec![vec![sym("tail"), last_b, env0, None]], mv_set, fn_ret_map);
            xa_air_l_filter_mv_defs(tail(defs), mv_set, fn_ret_map, (if al_truthy(&(keep)) { cons(d, acc) } else { acc }))
        }
    }
}

/// Run one fixpoint pass updating inferred return counts across candidate multi-value definitions.
pub fn xa_air_l_retcnt_fp_pass(defs: Val, fn_ret_map: Val, changed: Val) -> Val {
    if defs.is_none() {
        cons(fn_ret_map, changed)
    } else {
        let d = head(defs);
        let fname = nth(0, d);
        let params = nth(9, d);
        let body = nth(4, d);
        let is_main = nth(5, d);
        let has_ret = nth(8, d);
        if (al_truthy(&(is_main)) || al_truthy(&(has_ret))) {
            xa_air_l_retcnt_fp_pass(tail(defs), fn_ret_map, changed)
        } else {
            let old_rc = xa_sb_get_val(fname, fn_ret_map);
            let new_rc = xa_air_l_infer_fn_retcnt(body, params, fn_ret_map);
            if (old_rc == new_rc) {
                xa_air_l_retcnt_fp_pass(tail(defs), fn_ret_map, changed)
            } else {
                xa_air_l_retcnt_fp_pass(tail(defs), xa_sb_put(fname, new_rc, fn_ret_map), true)
            }
        }
    }
}

/// Iterate return-count inference until fixpoint or the iteration bound is reached.
pub fn xa_air_l_retcnt_fp_loop(defs: Val, fn_ret_map: Val, iters: Val) -> Val {
    if (iters <= 0) {
        fn_ret_map
    } else {
        let res = xa_air_l_retcnt_fp_pass(defs, fn_ret_map, None);
        if tail(res).is_none() {
            head(res)
        } else {
            xa_air_l_retcnt_fp_loop(defs, head(res), al_wrap((iters - 1)))
        }
    }
}

/// Write converged return counts back into parsed definition records and the module signature table; a sig's fifth
/// element marks callees that return exactly `rc` values on every path (see `xa-air-l-exact-mv-loop`).
pub fn xa_air_l_apply_retcnt_defs(defs: Val, fn_ret_map: Val, exact_m: Val, fn_sigs: Val, acc: Val) -> Val {
    if defs.is_none() {
        vec![fn_sigs, reverse(acc)]
    } else {
        let d = head(defs);
        let fname = nth(0, d);
        let rc = xa_sb_get_val(fname, fn_ret_map);
        let ex = xa_sb_get_val(fname, exact_m);
        let old_sig = xa_sb_get_val(fname, fn_sigs);
        let same = (
            (rc == nth(2, d)) &&
            (
                ex.is_none() &&
                (pairp(old_sig) && ((xa_list_len(old_sig) >= 5) && (nth(4, old_sig)).is_none()))
            )
        );
        if al_truthy(&(same)) {
            xa_air_l_apply_retcnt_defs(tail(defs), fn_ret_map, exact_m, fn_sigs, cons(d, acc))
        } else {
            xa_air_l_apply_retcnt_upd(d, fname, rc, ex, tail(defs), fn_ret_map, exact_m, fn_sigs, acc)
        }
    }
}

/// Optional trailing fields of a def record from index `k` on (`kst` at 11, struct guard info at 12), or nil.
pub fn xa_air_l_def_tail(d: Val, k: Val) -> Val {
    if d.is_none() {
        None
    } else if (k <= 0) {
        d
    } else {
        xa_air_l_def_tail(tail(d), al_wrap((k - 1)))
    }
}

/// Parse a top-level `def`/`defun` form into a normalized definition record with params, return guards,
/// caps, and stripped body.
pub fn xa_air_l_parse_def(form: Val) -> Val {
    if ((!al_truthy(&(xa_air_proper_list_p(form)))) || (xa_list_len(form) < 4)) {
        xa_air_err("air-lower: malformed def form")
    } else {
        let fname = xa_air_ident_str(nth(1, form));
        let pforms = nth(2, form);
        let rest = tail(tail(tail(form)));
        if fname.is_none() {
            xa_air_err("air-lower: def name must be non-empty symbol")
        } else if (!al_truthy(&(xa_air_proper_list_p(pforms)))) {
            xa_air_err("air-lower: def params must be proper list")
        } else {
            let pr = xa_air_l_parse_params_full(pforms);
            if al_truthy(&(xa_air_err_p(pr))) {
                pr
            } else {
                let pinfo = tail(pr);
                let params = nth(0, pinfo);
                let pguards = nth(1, pinfo);
                let raw_pnames = nth(2, pinfo);
                let has_ret = if pairp(rest) {
                    (if al_truthy(&(xa_air_l_sym_eq(head(rest), "->"))) { pairp(tail(rest)) } else { None })
                } else {
                    None
                };
                let rawret = (if al_truthy(&(has_ret)) { nth(1, rest) } else { None });
                let after_ret = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
                let has_cap = if pairp(after_ret) {
                    if pairp(tail(after_ret)) {
                        al_or(
                            xa_air_l_bang_sym_p(head(after_ret)),
                            || (if pairp(head(after_ret)) { xa_air_l_bang_sym_p(head(head(after_ret))) } else { None })
                        )
                    } else {
                        None
                    }
                } else {
                    None
                };
                let cr = (if al_truthy(&(has_cap)) { xa_air_l_parse_caps(head(after_ret)) } else { xa_air_ok(0) });
                let body0 = (if al_truthy(&(has_cap)) { tail(after_ret) } else { after_ret });
                let body = xa_air_l_strip_contracts(body0);
                if al_truthy(&(xa_air_err_p(cr))) {
                    cr
                } else if (xa_list_len(params) > 1030) {
                    xa_air_err(concat("air-lower: Too many function parameters (max 1030) in ", fname))
                } else if body.is_none() {
                    xa_air_err(concat("air-lower: empty body in ", fname))
                } else {
                    let retcnt = (if al_truthy(&(has_ret)) { xa_air_l_ret_count_from_type(rawret) } else { 1 });
                    let rguards = (if al_truthy(&(has_ret)) { xa_air_l_ret_guards_from_type(rawret) } else { None });
                    if (retcnt > 8) {
                        xa_air_err("values: more than 8 return values not supported")
                    } else {
                        xa_air_ok(vec![fname, params, retcnt, tail(cr), body, None, pguards, rguards, has_ret, raw_pnames])
                    }
                }
            }
        }
    }
}

/// Run the multi-value prefilter and fixpoint return-arity inference across all module definitions, then find the
/// exact multi-value functions. Imported signatures (`sigs0` entries no local def overrides, e.g. XAO externs whose
/// dynamic -1 count is unknown) seed the map so a local tail call to them widens the caller exactly as a funcall does.
pub fn xa_air_l_resolve_retcnts(defs0: Val, sigs0: Val) -> Val {
    let rm0 = xa_air_l_fnsigs_to_retmap_defs(defs0, xa_air_l_fnsigs_to_retmap(sigs0));
    let mv_set = xa_air_l_build_mv_cand_set(defs0, HashMap::new());
    let mv_defs = xa_air_l_filter_mv_defs(defs0, mv_set, rm0, None);
    let rm1 = if mv_defs.is_none() {
        rm0
    } else {
        xa_air_l_retcnt_fp_loop(mv_defs, rm0, al_wrap((xa_list_len(mv_defs) + 2)))
    };
    let ex0 = xa_air_l_exact_cands(mv_defs, rm1, HashMap::new());
    let ex1 = if (ex0.len() == 0) {
        ex0
    } else {
        xa_air_l_exact_fp_loop(mv_defs, rm1, sigs0, ex0, al_wrap((xa_list_len(mv_defs) + 2)))
    };
    xa_air_l_apply_retcnt_defs(defs0, rm1, ex1, sigs0, None)
}

/// Add the stdlib `get-or`/`map-get-or` markers (`xa-air-l-std-getor-mark`) to the `(fn-sigs defs)` scan result;
/// unchanged in instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
pub fn xa_air_l_std_getor_apply(sd: Val, cmod: Val) -> Val {
    if ((!xa_cmod_trace_fn(cmod).is_none()) ||
        (!xa_cmod_xcmprof(cmod).is_none()) ||
        al_truthy(&(xa_cmod_contracts_p(cmod)))) {
        sd
    } else {
        vec![xa_air_l_std_getor_mark(nth(1, sd), nth(0, sd), nth(0, sd)), nth(1, sd)]
    }
}

/// True when `body` is the embedded stdlib `get-or`/`map-get-or` body (`src/xa_stdlib_embed.aln`), as written or with
/// the front end's `(if (null c) a b)` -> `(if c b a)` normalization applied.
pub fn xa_air_l_std_getor_body_p(body: Val) -> Val {
    (
        (body == vec![
            vec![
                sym("if"),
                vec![sym("mapp"), sym("m")],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), vec![sym("map-get"), sym("m"), sym("k")]]],
                    vec![
                        sym("if"),
                        sym("v"),
                        sym("v"),
                        vec![sym("if"), vec![sym("map-has"), sym("m"), sym("k")], None, sym("default")]
                    ]
                ],
                vec![sym("error"), "map-get-or: expected map"]
            ]
        ]) ||
        (body == vec![
            vec![
                sym("if"),
                vec![sym("null"), vec![sym("mapp"), sym("m")]],
                vec![sym("error"), "map-get-or: expected map"],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), vec![sym("map-get"), sym("m"), sym("k")]]],
                    vec![
                        sym("if"),
                        vec![sym("null"), sym("v")],
                        vec![sym("if"), vec![sym("map-has"), sym("m"), sym("k")], None, sym("default")],
                        sym("v")
                    ]
                ]
            ]
        ])
    )
}

/// True when def record `d` is the unmodified stdlib `get-or`/`map-get-or` and no module function shadows a name its
/// body depends on, so a call to it may take the inline HAMT lookup (`xa-air-h2l-emit-get-or`).
pub fn xa_air_l_std_getor_p(d: Val, fn_sigs: Val) -> Val {
    let nm = nth(0, d);
    if ((nm == "get-or") || (nm == "map-get-or")) {
        if (nth(9, d) == vec!["m", "k", "default"]) {
            if (nth(6, d) == vec![None, None, None]) {
                if (nth(7, d)).is_none() {
                    if (nth(8, d)).is_none() {
                        if (nth(3, d) == 0) {
                            if al_truthy(&(xa_air_l_std_getor_body_p(nth(4, d)))) {
                                (!(al_truthy(&(xa_sb_has_p("if", fn_sigs))) ||
                                    al_truthy(&(xa_sb_has_p("let", fn_sigs))) ||
                                    al_truthy(&(xa_sb_has_p("null", fn_sigs))) ||
                                    al_truthy(&(xa_sb_has_p("mapp", fn_sigs))) ||
                                    al_truthy(&(xa_sb_has_p("map-get", fn_sigs))) ||
                                    al_truthy(&(xa_sb_has_p("map-has", fn_sigs))) ||
                                    al_truthy(&(xa_sb_has_p("error", fn_sigs)))))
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

/// Signature-table key of the stdlib marker for function `nm` (see `xa-air-l-std-getor-mark`).
pub fn xa_air_l_std_getor_key(nm: Val) -> Val {
    concat("(std ", concat(nm, ")"))
}

/// True when `fn-sigs` carries the stdlib `get-or` marker for callee `fname`.
pub fn xa_air_l_std_getor_call_p(fname: Val, fn_sigs: Val) -> Val {
    let sig = xa_sb_get_val(xa_air_l_std_getor_key(fname), fn_sigs);
    (pairp(sig) && ((xa_list_len(sig) == 7) && al_eq(nth(6, sig), sym("std-getor"))))
}

/// Record a marker entry `"(std <name>)"` in `fn-sigs` for each stdlib `get-or`/`map-get-or` def
/// `xa-air-l-std-getor-p` accepts. The entry is shaped like a signature (arity -1, one result, tag `std-getor` at
/// index 6) so whole-table scans stay valid; an existing entry of that name (a function literally named so) is kept.
pub fn xa_air_l_std_getor_mark(defs: Val, sigs0: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else if (al_truthy(&(xa_air_l_std_getor_p(head(defs), sigs0))) &&
        (!(al_truthy(&(xa_sb_has_p(xa_air_l_std_getor_key(nth(0, head(defs))), acc)))))) {
        xa_air_l_std_getor_mark(tail(defs), sigs0, xa_sb_put(
            xa_air_l_std_getor_key(nth(0, head(defs))),
            vec![-1, 1, 0, None, None, None, sym("std-getor")],
            acc
        ))
    } else {
        xa_air_l_std_getor_mark(tail(defs), sigs0, acc)
    }
}

/// Tail-position worklist: t when every path returns exactly `n` values (non-call tails pad to `n`; tail calls must hit an
/// exact local function of count `n`); nil for other user/imported, closure, funcall/apply, `->>` or catch tails.
pub fn xa_air_l_exact_mv_loop(stk: Val, n: Val, fn_ret_map: Val, sigs: Val, exact_m: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = nth(1, it);
        let env = nth(2, it);
        if (!pairp(e)) {
            xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
        } else if ((!al_truthy(&(xa_air_proper_list_p(e)))) || (!symbolp(head(e)))) {
            None
        } else {
            let hn = symbol_to_string(head(e));
            let args = tail(e);
            if ((hn == "quote") ||
                (hn == "lambda") ||
                (hn == "values") ||
                (hn == "__xa_vec_lit") ||
                (hn == "__xa_while") ||
                (hn == "__xa_setq") ||
                (hn == "__xa_raw_f64_struct") ||
                (hn == "__xa_raw_f64_ref") ||
                (hn == "__xa_raw_i64_struct") ||
                (hn == "__xa_raw_i64_ref") ||
                (hn == "__xa_plain_vec_p") ||
                (hn == "__xa_raw_f64_struct_p") ||
                (hn == "__xa_raw_i64_struct_p") ||
                (hn == "__xa_lam_ret")) {
                xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
            } else if (hn == "__xa_uniq") {
                xa_air_l_exact_mv_loop((if pairp(tail(args)) { cons(vec![sym("tail"), nth(1, args), env, None], rem) } else { rem }), n, fn_ret_map, sigs, exact_m)
            } else if ((hn == "catch-return") || (hn == "return-val") || (hn == "->>")) {
                None
            } else if ((hn == "progn") || (hn == "with-arena") || (hn == "and") || (hn == "or")) {
                xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(args, sym("tail"), env, None, rem), n, fn_ret_map, sigs, exact_m)
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    None
                } else {
                    xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(tail(args), sym("tail"), xa_air_l_bind_let_names(head(args), env), None, rem), n, fn_ret_map, sigs, exact_m)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    None
                } else {
                    xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(tail(tail(args)), sym("tail"), xa_air_l_bind_sym_names(head(args), env), None, rem), n, fn_ret_map, sigs, exact_m)
                }
            } else if (hn == "if") {
                let s1 = (if pairp(tail(args)) { cons(vec![sym("tail"), nth(1, args), env, None], rem) } else { rem });
                let s2 = if (pairp(tail(args)) && pairp(tail(tail(args)))) {
                    cons(vec![sym("tail"), nth(2, args), env, None], s1)
                } else {
                    s1
                };
                xa_air_l_exact_mv_loop(s2, n, fn_ret_map, sigs, exact_m)
            } else if (hn == "cond") {
                xa_air_l_exact_mv_loop(xa_air_l_push_cond_clauses(args, sym("tail"), env, None, rem), n, fn_ret_map, sigs, exact_m)
            } else if (hn == "case") {
                if args.is_none() {
                    xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
                } else {
                    xa_air_l_exact_mv_loop(tail(xa_air_l_push_case_clauses(tail(args), sym("tail"), env, None, rem, None)), n, fn_ret_map, sigs, exact_m)
                }
            } else {
                let alias_p = xa_bi_alias_p(hn);
                let bn = (if al_truthy(&(alias_p)) { xa_bi_name(hn) } else { hn });
                if ((!al_truthy(&(alias_p))) && al_truthy(&(xa_sb_has_p(hn, env)))) {
                    None
                } else if ((!al_truthy(&(alias_p))) &&
                    (al_truthy(&(xa_sb_has_p(hn, fn_ret_map))) || al_truthy(&(xa_sb_has_p(hn, sigs))))) {
                    if (al_truthy(&(xa_sb_get_val(hn, exact_m))) && (xa_sb_get_val(hn, fn_ret_map) == n)) {
                        xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
                    } else {
                        None
                    }
                } else if ((bn == "funcall") || (bn == "apply")) {
                    None
                } else {
                    xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
                }
            }
        }
    }
}

/// Optimistic exact-MV candidates: unannotated non-entry definitions whose inferred return count is >= 2.
pub fn xa_air_l_exact_cands(defs: Val, fn_ret_map: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let rc = xa_sb_get_val(nth(0, d), fn_ret_map);
        xa_air_l_exact_cands(tail(defs), fn_ret_map, if (numberp(rc) && (rc >= 2) && (!(al_truthy(&(nth(5, d))))) && (!(al_truthy(&(nth(8, d)))))) {
            xa_sb_put(nth(0, d), true, acc)
        } else {
            acc
        })
    }
}

/// One pass dropping candidates that have an inexact tail position under the current exact set.
pub fn xa_air_l_exact_fp_pass(defs: Val, fn_ret_map: Val, sigs: Val, exact_m: Val, changed: Val) -> Val {
    if defs.is_none() {
        cons(exact_m, changed)
    } else {
        let d = head(defs);
        let fname = nth(0, d);
        if (!(al_truthy(&(xa_sb_get_val(fname, exact_m))))) {
            xa_air_l_exact_fp_pass(tail(defs), fn_ret_map, sigs, exact_m, changed)
        } else {
            let n = xa_sb_get_val(fname, fn_ret_map);
            let env0 = xa_air_l_seed_param_names_set(nth(9, d), HashMap::new());
            let ok = xa_air_l_exact_mv_loop(vec![vec![sym("tail"), head(reverse(nth(4, d))), env0, None]], n, fn_ret_map, sigs, exact_m);
            if al_truthy(&(ok)) {
                xa_air_l_exact_fp_pass(tail(defs), fn_ret_map, sigs, exact_m, changed)
            } else {
                xa_air_l_exact_fp_pass(tail(defs), fn_ret_map, sigs, xa_sb_put(fname, None, exact_m), true)
            }
        }
    }
}

/// Iterate the exact-MV pass to its greatest fixpoint (a non-converged bound falls back to no exact functions).
pub fn xa_air_l_exact_fp_loop(defs: Val, fn_ret_map: Val, sigs: Val, exact_m: Val, iters: Val) -> Val {
    if (iters <= 0) {
        HashMap::new()
    } else {
        let res = xa_air_l_exact_fp_pass(defs, fn_ret_map, sigs, exact_m, None);
        if tail(res).is_none() {
            head(res)
        } else {
            xa_air_l_exact_fp_loop(defs, fn_ret_map, sigs, head(res), al_wrap((iters - 1)))
        }
    }
}

/// Partition top-level forms into function definitions and top-level statements, synthesizing the entry
/// function and resolving return arities.
pub fn xa_air_l_scan_top_loop(forms: Val, fn_sigs: Val, defs_rev: Val, tops_rev: Val, top_fn_name: Val) -> Val {
    if forms.is_none() {
        let tfn = (if (stringp(top_fn_name) && (top_fn_name.len() > 0)) { top_fn_name } else { "xa_main" });
        let base_res = (if tops_rev.is_none() { xa_air_ok(vec![fn_sigs, reverse(defs_rev)]) } else { (if al_truthy(&(xa_sb_has_p(tfn, fn_sigs))) { xa_air_err(concat("air-lower: top-level expressions conflict with existing ", concat(tfn, " definition"))) } else { {
            let main_def = vec![tfn, None, 1, 0, reverse(tops_rev), true, None, None, true, None];
            let nsigs = xa_sb_put(tfn, vec![0, 1, 0], fn_sigs);
            xa_air_ok(vec![nsigs, reverse(cons(main_def, defs_rev))])
        } }) });
        if al_truthy(&(xa_air_err_p(base_res))) {
            base_res
        } else {
            xa_air_ok(xa_air_l_resolve_retcnts(nth(1, tail(base_res)), nth(0, tail(base_res))))
        }
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if pairp(f) {
            let hn = xa_air_l_head_name(f);
            if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let dr = xa_air_l_parse_def(f);
                if al_truthy(&(xa_air_err_p(dr))) {
                    dr
                } else {
                    let d = tail(dr);
                    let fnm = nth(0, d);
                    if al_truthy(&(xa_sb_has_p(fnm, fn_sigs))) {
                        xa_air_err(concat("air-lower: duplicate function ", fnm))
                    } else {
                        let nsigs = xa_sb_put(fnm, vec![xa_list_len(nth(1, d)), nth(2, d), nth(3, d), nth(7, d)], fn_sigs);
                        xa_air_l_scan_top_loop(rem, nsigs, cons(d, defs_rev), tops_rev, top_fn_name)
                    }
                }
            } else if (hn == "extern-c") {
                let d = xa_ffi_parse_extern(f);
                let anm = xa_ffi_ext_alien_name(d);
                let csym = xa_ffi_ext_c_sym(d);
                let ps = xa_ffi_ext_params(d);
                let rty = xa_ffi_ext_ret(d);
                if al_truthy(&(xa_sb_has_p(anm, fn_sigs))) {
                    xa_air_err(concat("air-lower: duplicate function ", anm))
                } else {
                    let nsigs = xa_sb_put(
                        anm,
                        vec![xa_ffi_list_len(ps), 1, 512, None, None, None, sym("extern-c"), csym, ps, rty],
                        fn_sigs
                    );
                    xa_air_l_scan_top_loop(rem, nsigs, defs_rev, tops_rev, top_fn_name)
                }
            } else if ((hn == "export") ||
                (hn == "export-c") ||
                (hn == "module") ||
                (hn == "import") ||
                (hn == "declare")) {
                xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, tops_rev, top_fn_name)
            } else {
                xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, cons(f, tops_rev), top_fn_name)
            }
        } else {
            xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, cons(f, tops_rev), top_fn_name)
        }
    }
}

/// Verify that every `->>` pipeline step is a callable symbol or proper list and not a special form.
pub fn xa_air_l_validate_thread_steps(steps: Val) -> Val {
    if steps.is_none() {
        xa_air_ok(true)
    } else {
        let s = head(steps);
        if (symbolp(s) && (!s.is_none()) && (!(al_eq(s, true)))) {
            if al_truthy(&(xa_air_l_special_form_p(symbol_to_string(s)))) {
                xa_air_err(concat("air-lower: special form not allowed as ->> step: ", symbol_to_string(s)))
            } else {
                xa_air_l_validate_thread_steps(tail(steps))
            }
        } else if (pairp(s) && al_truthy(&(xa_air_proper_list_p(s)))) {
            if (symbolp(head(s)) && al_truthy(&(xa_air_l_special_form_p(symbol_to_string(head(s)))))) {
                xa_air_err(concat("air-lower: special form not allowed as ->> step: ", symbol_to_string(head(s))))
            } else {
                xa_air_l_validate_thread_steps(tail(steps))
            }
        } else {
            xa_air_err("air-lower: invalid ->> step")
        }
    }
}

/// Lower a `quote` datum into an `h.const` immediate or interned module data reference.
pub fn xa_air_l_quote_eval(qval: Val, st: Val) -> Val {
    if qval.is_none() {
        xa_air_l_emit_nil(st)
    } else if al_eq(qval, true) {
        xa_air_l_emit_t(st)
    } else if numberp(qval) {
        xa_air_l_emit_int(qval, st)
    } else if f64p(qval) {
        xa_air_l_emit_f64(qval, st)
    } else if stringp(qval) {
        xa_air_l_emit_str_const(qval, st)
    } else if symbolp(qval) {
        xa_air_l_emit_sym(symbol_to_string(qval), st)
    } else if vecp(qval) {
        xa_air_l_emit_vec_data_src(qval, qval, st)
    } else if pairp(qval) {
        if (al_truthy(&(xa_air_proper_list_p(qval))) &&
            symbolp(head(qval)) &&
            al_truthy(&(xa_air_l_sym_eq(head(qval), "__xa_vec_lit")))) {
            xa_air_l_emit_vec_data_src(qval, xa_air_list_to_vec(tail(qval)), st)
        } else {
            xa_air_l_emit_pair_data_src(qval, qval, st)
        }
    } else {
        xa_air_l_emit_nil(st)
    }
}

/// Builtins the lowerer expands inline rather than via a runtime `rt_clo_*` symbol. `fixnump` is the whole list:
/// direct calls lower to one `h.is fix` tag test on x86-64 and AArch64, and value-position references synthesize
/// a zero-capture pure lambda `(lambda (__xa_fp_x) (__xa_b_fixnump __xa_fp_x))` so `(map fixnump xs)` and
/// Phase 19 builtin parity work without adding a runtime template entry.
pub fn xa_air_l_inline_only_builtin_p(bnm: Val) -> Val {
    (bnm == "fixnump")
}

/// Map a single-argument type predicate builtin (e.g. `pairp`, `f64p`) to its AIR `h.is` kind name. `fixnump`
/// and the compiler-synthesized `__xa_fixp` (user code cannot name `__xa_` operators) share the one-op `fix`
/// tag test, so `fixnump` needs no runtime routine and no x86-64 template entry of its own.
pub fn xa_air_l_pred_kind(hn: Val) -> Val {
    if (hn == "pairp") {
        "pair"
    } else if (hn == "stringp") {
        "string"
    } else if (hn == "symbolp") {
        "symbol"
    } else if (hn == "vecp") {
        "vec"
    } else if (hn == "f64p") {
        "f64"
    } else if (hn == "mapp") {
        "map"
    } else if (hn == "pidp") {
        "pid"
    } else if (hn == "slicep") {
        "slice"
    } else if (hn == "strbufp") {
        "strbuf"
    } else if (hn == "ext-bytes-p") {
        "ext-bytes"
    } else if (hn == "mut-bytes-p") {
        "mut-bytes"
    } else if (hn == "functionp") {
        "closure"
    } else if (hn == "i64-vecp") {
        "i64-vec"
    } else if (hn == "f64-vecp") {
        "f64-vec"
    } else if (hn == "f32-vecp") {
        "f32-vec"
    } else if (hn == "i32-vecp") {
        "i32-vec"
    } else if (hn == "u8-vecp") {
        "u8-vec"
    } else if (hn == "futurep") {
        "future"
    } else if ((hn == "fixnump") || (hn == "__xa_fixp")) {
        "fix"
    } else {
        None
    }
}

/// Map a binary comparison builtin (generic, fixnum, `eq`, `equal`) to its AIR-H `b1`-producing opcode.
pub fn xa_air_l_cmp_op(hn: String) -> Val {
    if (hn == "<") {
        "h.lt"
    } else if (hn == "<=") {
        "h.le"
    } else if (hn == ">") {
        "h.gt"
    } else if ((hn == ">=") || (hn == "__xa_contract_nonnegative")) {
        "h.ge"
    } else if (hn == "=") {
        "h.num.eq"
    } else if (hn == "fx<") {
        "h.fx.lt"
    } else if (hn == "fx<=") {
        "h.fx.le"
    } else if (hn == "fx>") {
        "h.fx.gt"
    } else if (hn == "fx>=") {
        "h.fx.ge"
    } else if (hn == "fx=") {
        "h.fx.eq"
    } else if (hn == "eq") {
        "h.eq"
    } else if (hn == "equal") {
        "h.equal"
    } else {
        None
    }
}

/// Map a unary structural builtin (`car`, `cdr`, `vec-len`, `string-length`) to its AIR-H opcode.
pub fn xa_air_l_unary_h_op(hn: String) -> Val {
    if (hn == "car") {
        "h.car"
    } else if (hn == "cdr") {
        "h.cdr"
    } else if (hn == "vec-len") {
        "h.vec.len"
    } else if (hn == "string-length") {
        "h.str.len"
    } else {
        None
    }
}

/// Expand 2-deep cons accessors (`cadr`, `cddr`, `caar`, `cdar`) into ordered pairs of `h.car`/`h.cdr` opcodes.
pub fn xa_air_l_compound_pair_ops(hn: String) -> Val {
    if (hn == "cadr") {
        cons("h.cdr", "h.car")
    } else if (hn == "cddr") {
        cons("h.cdr", "h.cdr")
    } else if (hn == "caar") {
        cons("h.car", "h.car")
    } else if (hn == "cdar") {
        cons("h.car", "h.cdr")
    } else {
        None
    }
}

/// Map a binary fixnum, pair, vector, string-byte, or map builtin to its AIR-H opcode.
pub fn xa_air_l_binary_h_op(hn: String) -> Val {
    if (hn == "fx+") {
        "h.fx.add"
    } else if (hn == "fx*") {
        "h.fx.mul"
    } else if (hn == "fx/") {
        "h.fx.div"
    } else if (hn == "fxmod") {
        "h.fx.mod"
    } else if (hn == "fxand") {
        "h.fx.and"
    } else if (hn == "fxor") {
        "h.fx.or"
    } else if (hn == "fxxor") {
        "h.fx.xor"
    } else if (hn == "fxshl") {
        "h.fx.shl"
    } else if (hn == "fxshr") {
        "h.fx.shr"
    } else if (hn == "cons") {
        "h.cons"
    } else if (hn == "mod") {
        "h.mod"
    } else if (hn == "vec-ref") {
        "h.vec.ref"
    } else if ((hn == "char-code-at") || (hn == "byte")) {
        "h.str.byte"
    } else if ((hn == "get") || (hn == "map-get")) {
        "h.map.get"
    } else {
        None
    }
}

/// Map a ternary container update builtin (`vec-set`, `map-put`) to its AIR-H opcode.
pub fn xa_air_l_ternary_h_op(hn: Val) -> Val {
    if (hn == "vec-set") {
        "h.vec.set"
    } else if (hn == "map-put") {
        "h.map.put"
    } else {
        None
    }
}

/// Map explicit fused arithmetic and binary16 conversions to their pure boxed entry points.
pub fn xa_air_l_w13_fp_builtin(hn: Val) -> Val {
    if (hn == "f64-fma") {
        vec![3, 3, "rt_b_f64_fma", None]
    } else if (hn == "f32-fma") {
        vec![3, 3, "rt_b_f32_fma", None]
    } else if (hn == "f16-bits->f32") {
        vec![1, 1, "rt_b_f16_bits_to_f32", None]
    } else if (hn == "f32->f16-bits") {
        vec![1, 1, "rt_b_f32_to_f16_bits", None]
    } else {
        None
    }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for `ext-bytes-*` and `ffi-ext-bytes-wrap` builtins, else nil.
// local
fn xa_air_l_rt_builtin_eb(hn: Val) -> Val {
    if (hn == "ffi-ext-bytes-wrap") {
        vec![1, 1, "rt_ffi_ext_bytes_wrap", "ffi"]
    } else if (hn == "ext-bytes-from-str") {
        vec![1, 1, "rt_ext_bytes_from_str", None]
    } else if (hn == "ext-bytes-len") {
        vec![1, 1, "rt_ext_bytes_len", None]
    } else if (hn == "ext-bytes-u8-at") {
        vec![2, 2, "rt_ext_bytes_u8_at", None]
    } else if (hn == "ext-bytes-u16-at") {
        vec![2, 2, "rt_ext_bytes_u16_at", None]
    } else if (hn == "ext-bytes-u32-at") {
        vec![2, 2, "rt_ext_bytes_u32_at", None]
    } else if (hn == "ext-bytes-i64-at") {
        vec![2, 2, "rt_ext_bytes_i64_at", None]
    } else if (hn == "ext-bytes-u64-at") {
        vec![2, 2, "rt_ext_bytes_u64_at", None]
    } else if (hn == "ext-bytes-slice") {
        vec![3, 3, "rt_ext_bytes_slice", None]
    } else if (hn == "ext-bytes-to-str") {
        vec![3, 3, "rt_ext_bytes_to_str", None]
    } else if (hn == "ext-bytes-crc32c") {
        vec![4, 4, "rt_ext_bytes_crc32c", None]
    } else if (hn == "ext-bytes-eq") {
        vec![2, 2, "rt_ext_bytes_eq", None]
    } else if (hn == "ext-bytes-eq-str-at") {
        vec![3, 3, "rt_ext_bytes_eq_str_at", None]
    } else if (hn == "ext-bytes-cmp-str-range") {
        vec![4, 4, "rt_ext_bytes_cmp_str_range", None]
    } else if (hn == "ext-bytes-f32-dot-at") {
        vec![4, 4, "rt_ext_bytes_f32_dot_at", None]
    } else if (hn == "ext-bytes-f32-l2-at") {
        vec![4, 4, "rt_ext_bytes_f32_l2_at", None]
    } else if (hn == "ext-bytes-f32-dot-batch") {
        vec![9, 9, "rt_b_ext_bytes_f32_dot_batch", None]
    } else if (hn == "ext-bytes-f32-certify-slab") {
        vec![5, 5, "rt_b_ext_bytes_f32_certify_slab", None]
    } else if (hn == "ext-bytes-f32-beam-search") {
        vec![4, 4, "rt_b_ext_bytes_f32_beam_search", None]
    } else {
        None
    }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `< 109` (`_`..`l`), else nil.
pub fn xa_air_l_rt_builtin_lo(hn: Val) -> Val {
    if (hn == "len") {
        vec![1, 1, "rt_b_len", None]
    } else if (hn == "length") {
        vec![1, 1, "rt_b_length", None]
    } else if (hn == "at") {
        vec![2, 2, "rt_b_at", None]
    } else if (hn == "elt") {
        vec![2, 2, "rt_b_elt", None]
    } else if (hn == "append") {
        vec![0, -1, "rt_b_append", None]
    } else if (hn == "assoc") {
        vec![2, 2, "rt_b_assoc", None]
    } else if (hn == "del") {
        vec![2, 2, "rt_b_map_del", None]
    } else if (hn == "has") {
        vec![2, 2, "rt_b_map_has", None]
    } else if (hn == "apply") {
        vec![2, -1, "rt_b_apply", "dyn"]
    } else if (hn == "funcall") {
        vec![1, -1, "rt_b_funcall", "dyn"]
    } else if (hn == "char-code") {
        vec![1, 1, "rt_b_char_code", None]
    } else if (hn == "int") {
        vec![1, 1, "rt_b_int", None]
    } else if (hn == "f64") {
        vec![1, 1, "rt_b_f64", None]
    } else if (hn == "f64->int") {
        vec![1, 1, "rt_b_f64_to_int", None]
    } else if (hn == "f64->str") {
        vec![1, 1, "rt_b_f64_to_str", None]
    } else if (hn == "f64+") {
        vec![2, 2, "rt_b_f64_add", None]
    } else if (hn == "f64-") {
        vec![2, 2, "rt_b_f64_sub", None]
    } else if (hn == "f64*") {
        vec![2, 2, "rt_b_f64_mul", None]
    } else if (hn == "f64/") {
        vec![2, 2, "rt_b_f64_div", None]
    } else if (hn == "f64sqrt") {
        vec![1, 1, "rt_b_f64_sqrt", None]
    } else if (hn == "f64-floor") {
        vec![1, 1, "rt_b_f64_floor", None]
    } else if (hn == "f64-ceil") {
        vec![1, 1, "rt_b_f64_ceil", None]
    } else if (hn == "f64-trunc") {
        vec![1, 1, "rt_b_f64_trunc", None]
    } else if (hn == "f64<") {
        vec![2, 2, "rt_b_f64_lt", None]
    } else if (hn == "f64>") {
        vec![2, 2, "rt_b_f64_gt", None]
    } else if (hn == "f64=") {
        vec![2, 2, "rt_b_f64_eq", None]
    } else if (hn == "format-sexp") {
        vec![1, 1, "rt_b_format_sexp", None]
    } else if (hn == "ffi-ptr-add") {
        vec![2, 2, "rt_ffi_ptr_add", "ffi"]
    } else if (hn == "ffi-read-bytes") {
        vec![2, 2, "rt_ffi_read_bytes", "ffi"]
    } else if (hn == "ffi-write-bytes") {
        vec![3, 3, "rt_ffi_write_bytes", "ffi"]
    } else if (hn == "ffi-read-str") {
        vec![2, 2, "rt_ffi_read_str", "ffi"]
    } else if (hn == "ffi-read-cstr") {
        vec![2, 2, "rt_ffi_read_cstr", "ffi"]
    } else if (hn == "ffi-read-i64") {
        vec![2, 2, "rt_ffi_read_i64", "ffi"]
    } else if (hn == "ffi-read-i64-fx") {
        vec![2, 2, "rt_ffi_read_i64_fx", "ffi"]
    } else if (hn == "ffi-write-i64") {
        vec![3, 3, "rt_ffi_write_i64", "ffi"]
    } else if (hn == "ffi-read-i32") {
        vec![2, 2, "rt_ffi_read_i32", "ffi"]
    } else if (hn == "ffi-read-u32") {
        vec![2, 2, "rt_ffi_read_u32", "ffi"]
    } else if (hn == "ffi-write-i32") {
        vec![3, 3, "rt_ffi_write_i32", "ffi"]
    } else if (hn == "ffi-read-f64") {
        vec![2, 2, "rt_ffi_read_f64", "ffi"]
    } else if (hn == "ffi-write-f64") {
        vec![3, 3, "rt_ffi_write_f64", "ffi"]
    } else if (hn == "ffi-read-f32") {
        vec![2, 2, "rt_ffi_read_f32", "ffi"]
    } else if (hn == "ffi-write-f32") {
        vec![3, 3, "rt_ffi_write_f32", "ffi"]
    } else if (hn == "ffi-read-u32-be") {
        vec![2, 2, "rt_ffi_read_u32_be", "ffi"]
    } else if (hn == "ffi-write-u32-be") {
        vec![3, 3, "rt_ffi_write_u32_be", "ffi"]
    } else if (hn == "ffi-read-u64-be") {
        vec![2, 2, "rt_ffi_read_u64_be", "ffi"]
    } else if (hn == "ffi-write-u64-be") {
        vec![3, 3, "rt_ffi_write_u64_be", "ffi"]
    } else if (hn == "ffi-alloc-buf") {
        vec![1, 1, "rt_ffi_alloc_buf", "ffi"]
    } else if (hn == "ffi-free-buf") {
        vec![2, 2, "rt_ffi_free_buf", "ffi"]
    } else if (hn == "ffi-state-get") {
        vec![0, 0, "rt_ffi_state_get", "ffi"]
    } else if (hn == "ffi-state-set") {
        vec![1, 1, "rt_ffi_state_set", "ffi"]
    } else if (hn == "ffi-handle-new") {
        vec![1, 1, "rt_ffi_handle_new", "ffi"]
    } else if (hn == "ffi-handle-get") {
        vec![1, 1, "rt_ffi_handle_get", "ffi"]
    } else if (hn == "ffi-handle-set") {
        vec![2, 2, "rt_ffi_handle_set", "ffi"]
    } else if (hn == "ffi-handle-take") {
        vec![1, 1, "rt_ffi_handle_take", "ffi"]
    } else if (hn == "ffi-handle-put") {
        vec![2, 2, "rt_ffi_handle_put", "ffi"]
    } else if (hn == "ffi-handle-poison") {
        vec![1, 1, "rt_ffi_handle_poison", "ffi"]
    } else if (hn == "ffi-handle-free") {
        vec![1, 1, "rt_ffi_handle_free", "ffi"]
    } else if (hn == "ffi-handle-valid-p") {
        vec![1, 1, "rt_ffi_handle_valid_p", "ffi"]
    } else if (hn == "ffi-secret-alloc") {
        vec![1, 1, "rt_ffi_secret_alloc", "ffi"]
    } else if (hn == "ffi-zeroize!") {
        vec![2, 2, "rt_ffi_zeroize", "ffi"]
    } else if (hn == "ffi-read-u8") {
        vec![2, 2, "rt_ffi_read_u8", "ffi"]
    } else if (hn == "ffi-write-u8") {
        vec![3, 3, "rt_ffi_write_u8", "ffi"]
    } else if (hn == "ffi-memcpy") {
        vec![3, 3, "rt_ffi_memcpy", "ffi"]
    } else if (hn == "ffi-memset") {
        vec![3, 3, "rt_ffi_memset", "ffi"]
    } else if (hn == "ffi-find-json-special") {
        vec![3, 3, "rt_ffi_find_json_special", "ffi"]
    } else if (hn == "ffi-skip-json-ws") {
        vec![3, 3, "rt_ffi_skip_json_ws", "ffi"]
    } else if (hn == "ffi-span-eq") {
        vec![3, 3, "rt_ffi_span_eq", "ffi"]
    } else if (hn == "ffi-copy-at") {
        vec![5, 5, "rt_ffi_copy_at", "ffi"]
    } else if (hn == "ffi-scan-copy-json-str") {
        vec![6, 6, "rt_ffi_scan_copy_json_str", "ffi"]
    } else if (hn == "ffi-parse-i64-to") {
        vec![5, 5, "rt_ffi_parse_i64_to", "ffi"]
    } else if (hn == "ffi-parse-f64-to") {
        vec![5, 5, "rt_ffi_parse_f64_to", "ffi"]
    } else if (hn == "ffi-memeq") {
        vec![5, 5, "rt_ffi_memeq", "ffi"]
    } else if (hn == "ffi-read-leb128-to") {
        vec![5, 5, "rt_ffi_read_leb128_to", "ffi"]
    } else if (hn == "ffi-read-zigzag-to") {
        vec![5, 5, "rt_ffi_read_zigzag_to", "ffi"]
    } else if (hn == "ffi-read-zigzag-array") {
        vec![5, 5, "rt_ffi_read_zigzag_array", "ffi"]
    } else if (hn == "ffi-write-leb128") {
        vec![4, 4, "rt_ffi_write_leb128", "ffi"]
    } else if (hn == "ffi-write-zigzag") {
        vec![4, 4, "rt_ffi_write_zigzag", "ffi"]
    } else if (hn == "ffi-write-i64-dec") {
        vec![4, 4, "rt_ffi_write_i64_dec", "ffi"]
    } else if (hn == "ffi-write-zigzag-from") {
        vec![5, 5, "rt_ffi_write_zigzag_from", "ffi"]
    } else if (hn == "ffi-write-zigzag-array") {
        vec![5, 5, "rt_ffi_write_zigzag_array", "ffi"]
    } else if (hn == "ffi-read-f64-vec") {
        vec![2, 2, "rt_ffi_read_f64_vec", "ffi"]
    } else if (hn == "ffi-read-f64-vec-into!") {
        vec![3, 3, "rt_ffi_read_f64_vec_into", "ffi"]
    } else if (hn == "ffi-write-f64-vec") {
        vec![3, 3, "rt_ffi_write_f64_vec", "ffi"]
    } else if (hn == "ffi-read-i64-vec") {
        vec![2, 2, "rt_ffi_read_i64_vec", "ffi"]
    } else if (hn == "ffi-write-i64-vec") {
        vec![3, 3, "rt_ffi_write_i64_vec", "ffi"]
    } else if (hn == "ffi-f64-dot-ptr") {
        vec![3, 3, "rt_ffi_f64_dot_ptr", "ffi"]
    } else if (hn == "ffi-f64-dot-norm-ptr") {
        vec![3, 3, "rt_ffi_f64_dot_norm_ptr", "ffi"]
    } else if (hn == "cli-args") {
        vec![0, 0, "rt_b_cli_args", "io"]
    } else if (hn == "append-file") {
        vec![2, 2, "rt_b_append_file", "fs-rw"]
    } else if (hn == "fd-open") {
        vec![3, 3, "rt_b_fd_open", "fs-rw"]
    } else if (hn == "fd-close") {
        vec![1, 1, "rt_b_fd_close", "fs-rw"]
    } else if (hn == "fd-size") {
        vec![1, 1, "rt_b_fd_size", "fs-ro"]
    } else if (hn == "fd-pread") {
        vec![3, 3, "rt_b_fd_pread", "fs-ro"]
    } else if (hn == "fd-pwrite") {
        vec![3, 3, "rt_b_fd_pwrite", "fs-rw"]
    } else if (hn == "fd-write-append") {
        vec![2, 2, "rt_b_fd_write_append", "fs-rw"]
    } else if (hn == "fd-pread-u8") {
        vec![3, 3, "rt_b_fd_pread_u8", "fs-ro"]
    } else if (hn == "fd-pwrite-u8") {
        vec![5, 5, "rt_b_fd_pwrite_u8", "fs-rw"]
    } else if (hn == "fd-pwrite-u8-slice") {
        vec![5, 5, "rt_b_fd_pwrite_u8", "fs-rw"]
    } else if (hn == "crc32c-u8-vec") {
        vec![4, 4, "rt_b_crc32c_u8_vec", None]
    } else if (hn == "crc32c-str") {
        vec![4, 4, "rt_b_crc32c_str", None]
    } else if (hn == "crc32-ieee-u8-vec") {
        vec![4, 4, "rt_b_crc32_ieee_u8_vec", None]
    } else if (hn == "crc32-ieee-str") {
        vec![4, 4, "rt_b_crc32_ieee_str", None]
    } else if (hn == "adler32-update") {
        vec![4, 4, "rt_b_adler32_update", None]
    } else if (hn == "adler32-combine") {
        vec![3, 3, "rt_b_adler32_combine", None]
    } else if (hn == "fd-fdatasync") {
        vec![1, 1, "rt_b_fd_fdatasync", "fs-rw"]
    } else if (hn == "fd-ftruncate") {
        vec![2, 2, "rt_b_fd_ftruncate", "fs-rw"]
    } else if (hn == "fd-fallocate") {
        vec![3, 3, "rt_b_fd_fallocate", "fs-rw"]
    } else if (hn == "fd-fallocate-keep-size") {
        vec![3, 3, "rt_b_fd_fallocate_keep_size", "fs-rw"]
    } else if (hn == "fd-fsync-dir") {
        vec![1, 1, "rt_b_fd_fsync_dir", "fs-rw"]
    } else if (hn == "fd-flock") {
        vec![2, 2, "rt_b_fd_flock", "fs-rw"]
    } else if (hn == "fd-mmap-ro") {
        vec![3, 3, "rt_b_fd_mmap_ro", "fs-ro"]
    } else if (hn == "fd-munmap") {
        vec![1, 1, "rt_b_fd_munmap", "fs-ro"]
    } else if (hn == "fd-mmap-len") {
        vec![1, 1, "rt_b_fd_mmap_len", "fs-ro"]
    } else if (hn == "fd-mmap-read-u8") {
        vec![3, 3, "rt_b_fd_mmap_read_u8", "fs-ro"]
    } else if (hn == "fd-mmap-read-i64") {
        vec![2, 2, "rt_b_fd_mmap_read_i64", "fs-ro"]
    } else if (hn == "fd-mmap-read-i64-vec") {
        vec![3, 3, "rt_b_fd_mmap_read_i64_vec", "fs-ro"]
    } else if (hn == "fd-mmap-read-f64-vec") {
        vec![3, 3, "rt_b_fd_mmap_read_f64_vec", "fs-ro"]
    } else if (hn == "fd-mmap-read-i32-vec") {
        vec![3, 3, "rt_b_fd_mmap_read_i32_vec", "fs-ro"]
    } else if (hn == "fd-mmap-read-f32-vec") {
        vec![3, 3, "rt_b_fd_mmap_read_f32_vec", "fs-ro"]
    } else if (hn == "bytes-crc32c") {
        vec![3, 3, "rt_b_bytes_crc32c", None]
    } else if (hn == "bytes-to-i64-vec") {
        vec![3, 3, "rt_b_bytes_to_i64_vec", None]
    } else if (hn == "bytes-to-f64-vec") {
        vec![3, 3, "rt_b_bytes_to_f64_vec", None]
    } else if (hn == "bytes-to-i32-vec") {
        vec![3, 3, "rt_b_bytes_to_i32_vec", None]
    } else if (hn == "bytes-to-f32-vec") {
        vec![3, 3, "rt_b_bytes_to_f32_vec", None]
    } else if (hn == "bytes-from-tvec") {
        vec![3, 3, "rt_b_bytes_from_tvec", None]
    } else if (hn == "i32-vec-filter-range") {
        vec![5, 5, "rt_b_i32_vec_filter_range", None]
    } else if (hn == "f64-vec-filter-sel") {
        vec![5, 5, "rt_b_f64_vec_filter_sel", None]
    } else if (hn == "i32-vec-hist") {
        vec![4, 4, "rt_b_i32_vec_hist", None]
    } else if (hn == "f64-vec-scatter-add") {
        vec![5, 5, "rt_b_f64_vec_scatter_add", None]
    } else if (hn == "i64-vec-radix-part8") {
        vec![4, 4, "rt_b_i64_vec_radix_part8", None]
    } else if (hn == "i32-vec-pack-cond") {
        vec![7, 7, "rt_b_i32_vec_pack_cond", None]
    } else if (hn == "i64-vec-count-distinct-sel") {
        vec![2, 2, "rt_b_i64_vec_count_distinct_sel", None]
    } else if (hn == "i64-vec-hash-sum") {
        vec![4, 4, "rt_b_i64_vec_hash_sum", None]
    } else if (hn == "f64-vec-mul-add1") {
        vec![3, 3, "rt_b_f64_vec_mul_add1", None]
    } else if (hn == "f64-vec-scatter-add2") {
        vec![6, 6, "rt_b_f64_vec_scatter_add2", None]
    } else if (hn == "i32-vec-filter-sel") {
        vec![4, 4, "rt_b_i32_vec_filter_sel", None]
    } else if (hn == "f64-vec-dot-sel") {
        vec![3, 3, "rt_b_f64_vec_dot_sel", None]
    } else if (hn == "i32-vec-mask-range") {
        vec![5, 5, "rt_b_i32_vec_mask_range", None]
    } else if (hn == "f64-vec-mask-filter") {
        vec![6, 6, "rt_b_f64_vec_mask_filter", None]
    } else if (hn == "f64-vec-mask-dot") {
        vec![4, 4, "rt_b_f64_vec_mask_dot", None]
    } else if (hn == "__xa_b_f64") {
        vec![1, 1, "rt_b_f64", None]
    } else if (hn == "__xa_slice_chk") {
        vec![3, 3, "rt_slice_chk", None]
    } else if (hn == "__xa_str_range_to_str") {
        vec![3, 3, "rt_str_range_to_str", None]
    } else if (hn == "__xa_str_range_to_sym") {
        vec![3, 3, "rt_str_range_to_sym", None]
    } else if (hn == "__xa_map_get_str_range") {
        vec![4, 4, "rt_map_get_str_range", None]
    } else if (hn == "__xa_str_range_eq") {
        vec![4, 4, "rt_str_range_eq", None]
    } else {
        al_or(xa_air_l_rt_builtin_eb(hn), || xa_air_l_w13_fp_builtin(hn))
    }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for `mut-bytes-*` builtins, else nil.
// local
fn xa_air_l_rt_builtin_mb(hn: Val) -> Val {
    if (hn == "mut-bytes-len") {
        vec![1, 1, "rt_mut_bytes_len", None]
    } else if (hn == "mut-bytes-u8-at") {
        vec![2, 2, "rt_mut_bytes_u8_at", None]
    } else if (hn == "mut-bytes-u16-at") {
        vec![2, 2, "rt_mut_bytes_u16_at", None]
    } else if (hn == "mut-bytes-u32-at") {
        vec![2, 2, "rt_mut_bytes_u32_at", None]
    } else if (hn == "mut-bytes-i64-at") {
        vec![2, 2, "rt_mut_bytes_i64_at", None]
    } else if (hn == "mut-bytes-set-u8!") {
        vec![3, 3, "rt_mut_bytes_set_u8", None]
    } else if (hn == "mut-bytes-set-u16!") {
        vec![3, 3, "rt_mut_bytes_set_u16", None]
    } else if (hn == "mut-bytes-set-u32!") {
        vec![3, 3, "rt_mut_bytes_set_u32", None]
    } else if (hn == "mut-bytes-set-i64!") {
        vec![3, 3, "rt_mut_bytes_set_i64", None]
    } else if (hn == "mut-bytes-fill!") {
        vec![4, 4, "rt_mut_bytes_fill", None]
    } else if (hn == "mut-bytes-copy-from!") {
        vec![5, 5, "rt_mut_bytes_copy_from", None]
    } else if (hn == "mut-bytes-swizzle4!") {
        vec![6, 6, "rt_mut_bytes_swizzle4", None]
    } else if (hn == "mut-bytes-color-conv!") {
        vec![9, 9, "rt_mut_bytes_color_conv", None]
    } else if (hn == "mut-bytes-png-unfilter-row!") {
        vec![9, 9, "rt_mut_bytes_png_unfilter", None]
    } else if (hn == "mut-bytes-yuv420-to-rgba!") {
        vec![9, 9, "rt_mut_bytes_yuv420_to_rgba", None]
    } else {
        None
    }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte in `109..114` (`m`..`r`), else nil.
pub fn xa_air_l_rt_builtin_mid(hn: Val) -> Val {
    if al_truthy(&(string_eq_at(hn, 0, "mut-bytes-"))) {
        xa_air_l_rt_builtin_mb(hn)
    } else if (hn == "nth") {
        vec![2, 2, "rt_b_nth", None]
    } else if (hn == "put") {
        vec![3, 3, "rt_b_put", None]
    } else if (hn == "reverse") {
        vec![1, 1, "rt_b_reverse", None]
    } else if (hn == "member") {
        vec![2, 2, "rt_b_member", None]
    } else if (hn == "make-map") {
        vec![0, 0, "rt_b_make_map", None]
    } else if (hn == "map-has") {
        vec![2, 2, "rt_b_map_has", None]
    } else if (hn == "map-del") {
        vec![2, 2, "rt_b_map_del", None]
    } else if (hn == "map-len") {
        vec![1, 1, "rt_b_map_len", None]
    } else if (hn == "map-keys") {
        vec![1, 1, "rt_b_map_keys", None]
    } else if (hn == "map-from-pairs") {
        vec![1, 1, "rt_b_map_from_pairs", None]
    } else if (hn == "map-merge") {
        vec![2, 2, "rt_b_map_merge", None]
    } else if (hn == "map-fold") {
        vec![3, 3, "rt_b_map_fold", None]
    } else if (hn == "number-to-string") {
        vec![1, 1, "rt_b_number_to_string", None]
    } else if (hn == "numberp") {
        vec![1, 1, "rt_b_numberp", None]
    } else if (hn == "parse-lisp") {
        vec![1, 1, "rt_b_parse_lisp", None]
    } else if (hn == "print") {
        vec![0, -1, "rt_b_print", "io"]
    } else if (hn == "print-err") {
        vec![0, -1, "rt_b_print_err", "io"]
    } else if (hn == "read-line") {
        vec![0, 0, "rt_b_read_line", "io"]
    } else if (hn == "proc-spawn") {
        vec![1, 1, "rt_b_proc_spawn", "exec"]
    } else if (hn == "proc-write") {
        vec![2, 2, "rt_b_proc_write", "exec"]
    } else if (hn == "proc-read-line") {
        vec![1, 1, "rt_b_proc_read_line", "exec"]
    } else if (hn == "proc-wait") {
        vec![1, 1, "rt_b_proc_wait", "exec"]
    } else if (hn == "read-file") {
        vec![1, 1, "rt_b_read_file", "fs-ro"]
    } else {
        None
    }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `>= 115` (`s`..`z`), else nil.
pub fn xa_air_l_rt_builtin_hi(hn: Val) -> Val {
    if (hn == "str") {
        vec![1, 1, "rt_b_str", None]
    } else if (hn == "sym") {
        vec![1, 1, "rt_b_sym", None]
    } else if ((hn == "sub") || (hn == "substring")) {
        vec![3, 3, "rt_b_substring", None]
    } else if (hn == "symbol-to-string") {
        vec![1, 1, "rt_b_symbol_to_string", None]
    } else if (hn == "string-downcase") {
        vec![1, 1, "rt_b_string_downcase", None]
    } else if (hn == "string-to-symbol") {
        vec![1, 1, "rt_b_string_to_symbol", None]
    } else if (hn == "string-to-number") {
        vec![1, 1, "rt_b_string_to_number", None]
    } else if (hn == "string-ref") {
        vec![2, 2, "rt_b_string_ref", None]
    } else if (hn == "string-find") {
        vec![3, 3, "rt_b_string_find", None]
    } else if (hn == "string-eq-at") {
        vec![3, 3, "rt_b_string_eq_at", None]
    } else if (hn == "string-join") {
        vec![2, 2, "rt_b_string_join", None]
    } else if (hn == "sha256") {
        vec![1, 1, "rt_b_sha256", None]
    } else if (hn == "sys-argv") {
        vec![0, 0, "rt_b_sys_argv", "io"]
    } else if (hn == "sys-time-ns") {
        vec![0, 0, "rt_b_sys_time_ns", "io"]
    } else if (hn == "sys-wall-seconds") {
        vec![0, 0, "rt_b_sys_wall_seconds", "io"]
    } else if (hn == "sys-random-bytes") {
        vec![1, 1, "rt_b_sys_random_bytes", "fs-ro"]
    } else if (hn == "secret-slot-random") {
        vec![1, 1, "rt_b_secret_slot_random", "fs-ro"]
    } else if (hn == "secret-slot-from-ffi") {
        vec![2, 2, "rt_b_secret_slot_from_ffi", "ffi"]
    } else if (hn == "sys-fd-read-ptr") {
        vec![3, 3, "rt_b_sys_fd_read_ptr", "io+ffi"]
    } else if (hn == "sys-fd-read-exact-ptr") {
        vec![3, 3, "rt_b_sys_fd_read_exact_ptr", "io+ffi"]
    } else if (hn == "sys-fd-write-ptr") {
        vec![3, 3, "rt_b_sys_fd_write_ptr", "io+ffi"]
    } else if (hn == "sys-fd-read-bytes") {
        vec![2, 2, "rt_b_sys_fd_read_bytes", "io+fs-ro"]
    } else if (hn == "sys-fd-write-bytes") {
        vec![4, 4, "rt_b_sys_fd_write_bytes", "io+fs-rw"]
    } else if (hn == "write-file") {
        vec![2, 2, "rt_b_write_file", "fs-rw"]
    } else if (hn == "write-stdout") {
        vec![1, 1, "rt_b_write_stdout", "io"]
    } else if (hn == "xa-try") {
        vec![1, 1, "rt_b_xa_try", "try"]
    } else if (hn == "uring-probe") {
        vec![0, 0, "rt_b_uring_probe", "fs-ro"]
    } else if (hn == "uring-batch-pwrite-sync") {
        vec![4, 4, "rt_b_uring_batch_pwrite_sync", "fs-rw"]
    } else if (hn == "uring-batch-pread-u8") {
        vec![3, 3, "rt_b_uring_batch_pread_u8", "fs-ro"]
    } else if (hn == "uring-open") {
        vec![1, 1, "rt_b_uring_open", "fs-ro"]
    } else if (hn == "uring-close") {
        vec![1, 1, "rt_b_uring_close", "fs-ro"]
    } else if (hn == "uring-ring-pwrite-sync") {
        vec![5, 5, "rt_b_uring_ring_pwrite_sync", "fs-rw"]
    } else if (hn == "uring-ring-pread-u8") {
        vec![4, 4, "rt_b_uring_ring_pread_u8", "fs-ro"]
    } else {
        None
    }
}

/// Returns `(list min-args max-args rt-name cap-or-nil)` or nil, dispatched by first character before general fallback.
pub fn xa_air_l_rt_builtin(hn: Val) -> Val {
    let c0 = (if (stringp(hn) && (hn.len() > 0)) { al_at(hn, 0) } else { 0 });
    let hit = (if (c0 < 109) { xa_air_l_rt_builtin_lo(hn) } else { (if (c0 < 115) { xa_air_l_rt_builtin_mid(hn) } else { xa_air_l_rt_builtin_hi(hn) }) });
    if (!hit.is_none()) {
        hit
    } else {
        let bi = xa_builtin_info(hn);
        if bi.is_none() {
            None
        } else {
            let ar = nth(0, bi);
            let rt = nth(1, bi);
            let rng = xa_builtin_arity_range(hn, ar);
            let cap = xa_op_required_cap(hn);
            vec![head(rng), tail(rng), rt, cap]
        }
    }
}

/// Left-fold a variadic arithmetic operator over evaluated SSA operands using binary AIR-H instructions.
pub fn xa_air_l_fold_binop_loop(op: Val, acc: Val, vnames: Val, st: Val) -> Val {
    if vnames.is_none() {
        cons(acc, st)
    } else {
        let r = xa_air_l_emit1("v", "val", op, vec![vec![sym("var"), acc], vec![sym("var"), head(vnames)]], st);
        xa_air_l_fold_binop_loop(op, head(r), tail(vnames), tail(r))
    }
}

/// Fold the third and later operands of a direct +, - or * call, tagging each step `(attr vfold t)` so its cold path
/// (rt_add2_fold / rt_sub2_fold / rt_mul2_fold) raises alien-eval's f64-fold diagnostic for a non-f64 operand.
pub fn xa_air_l_fold_arith_loop(op: Val, acc: Val, vnames: Val, st: Val) -> Val {
    if vnames.is_none() {
        cons(acc, st)
    } else {
        let r = xa_air_l_emit1_attrs("v", "val", op, vec![vec![sym("var"), acc], vec![sym("var"), head(vnames)]], vec![vec!["vfold", true]], st);
        xa_air_l_fold_arith_loop(op, head(r), tail(vnames), tail(r))
    }
}

/// Left-fold a direct 2+ operand +, - or *: the first binary step is a plain AIR-H op (so (+ 1.5 2) still raises
/// "Expected integer") and every later step continues the fold through xa-air-l-fold-arith-loop.
pub fn xa_air_l_fold_arith(op: Val, vnames: Val, st: Val) -> Val {
    let r = xa_air_l_emit1("v", "val", op, vec![vec![sym("var"), head(vnames)], vec![sym("var"), head(tail(vnames))]], st);
    xa_air_l_fold_arith_loop(op, head(r), tail(tail(vnames)), tail(r))
}

/// Right-fold reversed evaluated element SSA values into a linked list via `h.cons` instructions.
pub fn xa_air_l_build_list_loop(rev_vs: Val, tail_v: Val, st: Val) -> Val {
    if rev_vs.is_none() {
        cons(tail_v, st)
    } else {
        let r = xa_air_l_emit1("p", "val", "h.cons", vec![vec![sym("var"), head(rev_vs)], vec![sym("var"), tail_v]], st);
        xa_air_l_build_list_loop(tail(rev_vs), head(r), tail(r))
    }
}

/// Sequentially insert evaluated key/value SSA pairs into a map via `h.map.put` instructions.
pub fn xa_air_l_build_map_loop(vs: Val, cur_m: Val, st: Val) -> Val {
    if vs.is_none() {
        cons(cur_m, st)
    } else {
        let k = head(vs);
        let v = nth(1, vs);
        let r = xa_air_l_emit1("m", "val", "h.map.put", vec![vec![sym("var"), cur_m], vec![sym("var"), k], vec![sym("var"), v]], st);
        xa_air_l_build_map_loop(tail(tail(vs)), head(r), tail(r))
    }
}

/// Validate parallel `let` bindings for syntactic well-formedness and duplicate variable names.
pub fn xa_air_l_check_let_binds(bs: Val, seen: Val) -> Val {
    if bs.is_none() {
        xa_air_ok(true)
    } else {
        let bn = xa_air_l_let_bind_name(head(bs));
        if bn.is_none() {
            xa_air_err("air-lower: malformed let binding")
        } else {
            let nm = head(bn);
            if al_truthy(&(xa_sb_has_p(nm, seen))) {
                xa_air_err(concat("air-lower: duplicate let binding ", nm))
            } else {
                xa_air_l_check_let_binds(tail(bs), xa_sb_put(nm, true, seen))
            }
        }
    }
}

/// Validate `mv-let`/`bind` target variable symbols, rejecting non-symbols and duplicates.
pub fn xa_air_l_check_mv_vars(vars: Val, seen: Val) -> Val {
    if vars.is_none() {
        xa_air_ok(true)
    } else {
        let v = head(vars);
        if (!symbolp(v)) {
            xa_air_err("air-lower: mv-let/bind target must be symbol")
        } else {
            let nm = xa_air_l_var_sym_str(v);
            if nm.is_none() {
                xa_air_err("air-lower: invalid mv-let/bind variable")
            } else if al_truthy(&(xa_sb_has_p(nm, seen))) {
                xa_air_err(concat("air-lower: duplicate mv-let/bind variable ", nm))
            } else {
                xa_air_l_check_mv_vars(tail(vars), xa_sb_put(nm, true, seen))
            }
        }
    }
}

/// Resolve an environment entry to its current SSA variable name, dereferencing `(mut key)` slots via state.
pub fn xa_air_l_lookup_var(vh: Val, st: Val) -> Val {
    if (pairp(vh) && al_eq(head(vh), sym("mut"))) {
        xa_sb_get_val(nth(1, vh), xa_air_l_st_mutvals(st))
    } else {
        vh
    }
}

/// Bind a lexical variable in the environment, allocating a threaded `(mut key)` slot when the name is
/// mutated by `__xa_setq`.
pub fn xa_air_l_bind_lex(nm: Val, ssa_var: Val, env: Val, st0: Val) -> Val {
    let st_d = (if xa_air_l_st_dbg(st0).is_none() { st0 } else { xa_dws_l_record_local(st0, nm, ssa_var) });
    let st = (if xa_air_l_st_fbip(st_d).is_none() { st_d } else { xa_air_l_uniq_bind(st_d, nm, ssa_var) });
    let sq = xa_air_l_st_setqnames(st);
    if (sq.is_none() || (xa_sb_has_p(nm, sq)).is_none()) {
        cons(xa_sb_put(nm, ssa_var, env), st)
    } else {
        let mid = xa_air_l_st_mutid(st);
        let mkey = concat(nm, concat("@", number_to_string(mid)));
        let nenv = xa_sb_put(nm, vec![sym("mut"), mkey], env);
        let st1 = xa_air_l_st_set_mut(st, xa_append_fast(xa_air_l_st_mutkeys(st), vec![mkey]), xa_sb_put(mkey, ssa_var, xa_air_l_st_mutvals(st)), al_wrap((mid + 1)));
        cons(nenv, st1)
    }
}

/// Commit all evaluated parallel `let` bindings into the lexical environment and mutable-variable state.
pub fn xa_air_l_bind_parallel_env_st(pairs: Val, env: Val, st: Val) -> Val {
    if pairs.is_none() {
        cons(env, st)
    } else {
        let p = head(pairs);
        let br = xa_air_l_bind_lex(head(p), tail(p), env, st);
        xa_air_l_bind_parallel_env_st(tail(pairs), head(br), tail(br))
    }
}

/// Bind `mv-let`/`bind` target variables to produced SSA values, threading mutable slots for `setq`-assigned names.
pub fn xa_air_l_bind_mv_env_st(vars: Val, vnames: Val, env: Val, st: Val) -> Val {
    if vars.is_none() {
        cons(env, st)
    } else {
        let nm = xa_air_l_var_sym_str(head(vars));
        if nm.is_none() {
            xa_air_l_bind_mv_env_st(tail(vars), tail(vnames), env, st)
        } else {
            let br = xa_air_l_bind_lex(nm, head(vnames), env, st);
            xa_air_l_bind_mv_env_st(tail(vars), tail(vnames), head(br), tail(br))
        }
    }
}

/// Bind a list of `(name . ssa-var)` pairs directly into an immutable lexical environment.
pub fn xa_air_l_bind_parallel_env(pairs: Val, env: Val) -> Val {
    if pairs.is_none() {
        env
    } else {
        let p = head(pairs);
        xa_air_l_bind_parallel_env(tail(pairs), xa_sb_put(head(p), tail(p), env))
    }
}

/// Bind target variable symbols to SSA value names directly into an immutable lexical environment.
pub fn xa_air_l_bind_mv_env(vars: Val, vnames: Val, env: Val) -> Val {
    if vars.is_none() {
        env
    } else {
        let nm = xa_air_l_var_sym_str(head(vars));
        if nm.is_none() {
            xa_air_l_bind_mv_env(tail(vars), tail(vnames), env)
        } else {
            xa_air_l_bind_mv_env(tail(vars), tail(vnames), xa_sb_put(nm, head(vnames), env))
        }
    }
}

/// Collect `(var <ssa>)` branch arguments for an ordered list of active mutable-variable keys.
pub fn xa_air_l_mut_blk_args_keys(mkeys: Val, mvals: Val, acc: Val) -> Val {
    if mkeys.is_none() {
        reverse(acc)
    } else {
        let mv = xa_sb_get_val(head(mkeys), mvals);
        xa_air_l_mut_blk_args_keys(tail(mkeys), mvals, cons(vec![sym("var"), (if mv.is_none() { "" } else { mv })], acc))
    }
}

/// Collect implicit branch arguments for all currently active mutable variables in state.
pub fn xa_air_l_mut_blk_args(st: Val) -> Val {
    let mkeys = xa_air_l_st_mutkeys(st);
    if mkeys.is_none() {
        None
    } else {
        xa_air_l_mut_blk_args_keys(mkeys, xa_air_l_st_mutvals(st), None)
    }
}

/// Rebind active mutable-variable keys to the fresh SSA block parameters of a newly opened block.
pub fn xa_air_l_put_mut_params(mkeys: Val, mpnames: Val, mvals: Val) -> Val {
    if (mkeys.is_none() || mpnames.is_none()) {
        mvals
    } else {
        xa_air_l_put_mut_params(tail(mkeys), tail(mpnames), xa_sb_put(head(mkeys), head(mpnames), mvals))
    }
}

/// Open a basic block and append fresh SSA block parameters for all active mutable variables.
pub fn xa_air_l_open_blk_mut(bname: Val, bparams: Val, battrs: Val, st: Val) -> Val {
    let mkeys = xa_air_l_st_mutkeys(st);
    if mkeys.is_none() {
        xa_air_l_open_blk(bname, bparams, battrs, st)
    } else {
        let vr = xa_air_l_fresh_vals_loop("mv_", xa_list_len(mkeys), st, None);
        let mpnames = head(vr);
        let st1 = tail(vr);
        let mparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(mpnames, None), None);
        let nmvals = xa_air_l_put_mut_params(mkeys, mpnames, xa_air_l_st_mutvals(st1));
        let st2 = xa_air_l_st_set_mut(st1, mkeys, nmvals, xa_air_l_st_mutid(st1));
        xa_air_l_open_blk(bname, xa_append_fast(bparams, mparams), battrs, st2)
    }
}

/// Build an unconditional `jump` terminator forwarding explicit arguments plus all active
/// mutable-variable SSA values.
pub fn xa_air_l_jump_term(target: Val, arg_vars: Val, st: Val) -> Val {
    let vargs = xa_air_l_map_vars(arg_vars, None);
    let margs = xa_air_l_mut_blk_args(st);
    xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), target, (if margs.is_none() { vargs } else { xa_append_fast(vargs, margs) })]],
        None,
        None
    )
}

/// Build a conditional `br` terminator forwarding all active mutable-variable SSA values along both branches.
pub fn xa_air_l_br_term(cvar: Val, t_blk: Val, f_blk: Val, st: Val) -> Val {
    let margs = xa_air_l_mut_blk_args(st);
    xa_air_mk_term(
        "br",
        vec![vec![sym("var"), cvar], vec![sym("blk-ref"), t_blk, margs], vec![sym("blk-ref"), f_blk, margs]],
        None,
        None
    )
}

/// Carry a known-struct proof (see `xa-air-l-sacc-note`) from SSA value `v` to its refinement `nv`.
pub fn xa_air_l_sacc_copy(v: Val, nv: Val, st: Val) -> Val {
    let km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2);
    let hit = (if km.is_none() { None } else { xa_sb_get_val(xa_air_l_sacc_key(v), km) });
    if pairp(hit) {
        xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(xa_air_l_sacc_key(nv), hit, km))
    } else {
        st
    }
}

/// Emit an `h.refine` flow-sensitive type narrowing instruction at a branch target and rebind the refined variable
/// (the fixnum kind is the bare `fix` fact; every other predicate kind is a `(kind K)` fact). The refinement is the same
/// object, so it inherits the variable's ownership and known-struct facts (`xa-air-l-s1-km-copy`): a raw f64/i64 struct
/// parameter its own body-wrapping guard refines keeps its unchecked, unboxed field reads.
pub fn xa_air_l_apply_refine(bname: Val, ref_info: Val, env: Val, st: Val) -> Val {
    if ((!ref_info.is_none()) && (bname == nth(0, ref_info))) {
        let sym_2 = nth(1, ref_info);
        let orig_v = nth(2, ref_info);
        let kind = nth(3, ref_info);
        let rr = xa_air_l_emit1(concat(sym_2, "_r"), "val", "h.refine", vec![
            vec![sym("var"), orig_v],
            vec![sym("imm-fact"), (if (kind == "fix") { "fix" } else { vec!["kind", kind] })]
        ], st);
        cons(
            xa_sb_put(sym_2, head(rr), env),
            xa_air_l_refine_own_copy(sym_2, orig_v, head(rr), xa_air_l_s1_km_copy(orig_v, head(rr), tail(rr)))
        )
    } else {
        cons(env, st)
    }
}

/// Emit `h.check` runtime guards for each non-nil parameter guard slot on a self-tail-call edge so
/// recursive iterations enforce declared scalar parameter types identically to function entry. A descriptor
/// with no single AIR kind (the `int` union) re-enforces through the same member chain function entry uses.
pub fn xa_air_l_apply_pguards_loop(vnames: Val, pguards: Val, st: Val, acc: Val) -> Val {
    if (vnames.is_none() || pguards.is_none()) {
        cons(xa_rev_prepend(acc, vnames), st)
    } else if head(pguards).is_none() {
        xa_air_l_apply_pguards_loop(tail(vnames), tail(pguards), st, cons(head(vnames), acc))
    } else if stringp(xa_air_l_gk_expand(head(pguards))) {
        let r = xa_air_l_emit1("pg", "val", "h.check", vec![vec![sym("imm-kind"), xa_air_l_gk_expand(head(pguards))], vec![sym("var"), head(vnames)]], st);
        xa_air_l_apply_pguards_loop(tail(vnames), tail(pguards), tail(r), cons(head(r), acc))
    } else {
        let r = xa_air_l_emit_one_retguard_nonopt(head(vnames), xa_air_l_gk_expand(head(pguards)), st);
        xa_air_l_apply_pguards_loop(tail(vnames), tail(pguards), tail(r), cons(head(r), acc))
    }
}

/// Build a plain conditional `br` terminator without mutable-variable block arguments for local guard checks.
pub fn xa_air_l_emit_br_plain(cvar: Val, t_blk: Val, f_blk: Val) -> Val {
    xa_air_mk_term(
        "br",
        vec![vec![sym("var"), cvar], vec![sym("blk-ref"), t_blk, None], vec![sym("blk-ref"), f_blk, None]],
        None,
        None
    )
}

/// Branch to `bok` iff `v` is a plain tag-5 boxed vector (subtag 104 only, rejecting raw structs 120/152), else `btr`.
/// The vec-family test goes through `h.is`, whose own header read is lowered in H->L (so no AIR-H kind window
/// applies), and the subtag read is taken through an `h.refine (kind vec)` justified by that test, keeping the
/// `-5` offset in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint fact such as `(kind pair)`.
pub fn xa_air_l_emit_plain_vec_guard_br(v: Val, bok: Val, btr: Val, st: Val) -> Val {
    let kr = xa_air_l_emit1("pvk", "b1", "h.is", vec![vec![sym("imm-kind"), "vec"], vec![sym("var"), v]], st);
    let bh = xa_air_l_fresh_blk("pvh_", tail(kr));
    let st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), head(bh), btr), tail(bh));
    let st2 = xa_air_l_open_blk(head(bh), None, None, st1);
    let vvr = xa_air_l_emit1("pvv", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", "vec"]]], st2);
    let hdr = xa_air_l_emit1("pvhd", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), -5]], tail(vvr));
    let subr = xa_air_l_emit1("pvsb", "i64", "l.and", vec![vec![sym("var"), head(hdr)], vec![sym("imm-i"), 248]], tail(hdr));
    let i104 = xa_air_l_emit1("pv104", "b1", "l.eq", vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 104]], tail(subr));
    xa_air_l_close_blk(xa_air_l_emit_br_plain(head(i104), bok, btr), tail(i104))
}

/// Mint a guard's success block, reusing the caller's block when a union member supplies one.
pub fn xa_air_l_guard_ok_blk(pfx: Val, bok0: Val, st: Val) -> Val {
    if bok0.is_none() {
        xa_air_l_fresh_blk(pfx, st)
    } else {
        cons(bok0, st)
    }
}

/// Mint a guard's failure block: the caller's next-member block for a union member, else a private trap block.
pub fn xa_air_l_guard_fail_blk(pfx: Val, bfail: Val, st: Val) -> Val {
    if bfail.is_none() {
        xa_air_l_fresh_blk(pfx, st)
    } else {
        cons(bfail, st)
    }
}

/// Close a guard emitted in trapping mode by raising `Type error` on the cold failure block and opening the
/// success block; a union member (non-nil `bfail`) leaves both blocks to the chain that owns them.
pub fn xa_air_l_finish_guard_blks(bok: Val, btr: Val, bfail: Val, st: Val) -> Val {
    if bfail.is_none() {
        let __th_1 = st;
        let __th_2 = xa_air_l_open_blk(btr, None, vec!["cold"], __th_1);
        let __th_3 = xa_air_l_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "type"]], None, None), __th_2);
        xa_air_l_open_blk(bok, None, None, __th_3)
    } else {
        st
    }
}

/// Emit a runtime return guard validating a `(tuple ...)` plain boxed vector (subtag 104) of exact length `n`.
/// `bok0`/`bfail` are nil for a standalone guard (own success block, trap on failure) and name the chain's
/// blocks when this is one member of a `(or ...)` union guard.
pub fn xa_air_l_emit_tup_retguard(v: Val, n: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let bl = xa_air_l_fresh_blk("tgl_", st);
    let okr = xa_air_l_guard_ok_blk("tgok_", bok0, tail(bl));
    let trr = xa_air_l_guard_fail_blk("tgtr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    if n.is_none() {
        let __th_1 = xa_air_l_emit_plain_vec_guard_br(v, bok, btr, tail(trr));
        let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
        cons(v, __th_2)
    } else {
        let st1 = xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr));
        let st2 = xa_air_l_open_blk(head(bl), None, None, st1);
        let vvr = xa_air_l_emit1("tgv", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", "vec"]]], st2);
        let lnr = xa_air_l_emit1("tgln", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), 3]], tail(vvr));
        let lck = xa_air_l_emit1("tglk", "b1", "l.eq", vec![vec![sym("var"), head(lnr)], vec![sym("imm-i"), n]], tail(lnr));
        let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), bok, btr), tail(lck));
        let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
        cons(head(vvr), __th_2)
    }
}

/// Emit a runtime return guard validating a Wave-T9B length-indexed typed vector (`f64-vec` .. `u8-vec`) of
/// exact length `n`: the AIR kind test, then the element count the header stores at +3. The count load runs on
/// the refined value, so its offset stays inside that kind's layout window for `xa-air-verify-mod`.
/// `bok0`/`bfail` are nil for a standalone guard and name the chain's blocks inside a `(or ...)` union guard.
pub fn xa_air_l_emit_tvec_retguard(v: Val, kind: Val, n: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let bl = xa_air_l_fresh_blk("tvl_", st);
    let okr = xa_air_l_guard_ok_blk("tvok_", bok0, tail(bl));
    let trr = xa_air_l_guard_fail_blk("tvtr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    let kr = xa_air_l_emit1("tvk", "b1", "h.is", vec![vec![sym("imm-kind"), kind], vec![sym("var"), v]], tail(trr));
    let st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), head(bl), btr), tail(kr));
    let st2 = xa_air_l_open_blk(head(bl), None, None, st1);
    let vvr = xa_air_l_emit1("tvv", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", kind]]], st2);
    let lnr = xa_air_l_emit1("tvln", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), 3]], tail(vvr));
    let lck = xa_air_l_emit1("tvlk", "b1", "l.eq", vec![vec![sym("var"), head(lnr)], vec![sym("imm-i"), n]], tail(lnr));
    let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), bok, btr), tail(lck));
    let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
    cons(head(vvr), __th_2)
}

/// Emit a runtime guard validating an ADT value: a plain boxed vector whose slot-0 fixnum tag lies in
/// `[base, base + nvars)`. Returns the `vec`-refined value so field reads inside the guarded region stay in bounds.
pub fn xa_air_l_emit_adt_retguard(v: Val, base: Val, nvars: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let bl = xa_air_l_fresh_blk("agl_", st);
    let bt = xa_air_l_fresh_blk("agt_", tail(bl));
    let blo = xa_air_l_fresh_blk("aglo_", tail(bt));
    let bhi = xa_air_l_fresh_blk("aghi_", tail(blo));
    let okr = xa_air_l_guard_ok_blk("agok_", bok0, tail(bhi));
    let trr = xa_air_l_guard_fail_blk("agtr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    let st1 = xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr));
    let st2 = xa_air_l_open_blk(head(bl), None, None, st1);
    let vvr = xa_air_l_emit1("agv", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", "vec"]]], st2);
    let lnr = xa_air_l_emit1("agln", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), 3]], tail(vvr));
    let lck = xa_air_l_emit1("aglk", "b1", "l.ge", vec![vec![sym("var"), head(lnr)], vec![sym("imm-i"), 1]], tail(lnr));
    let st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), head(bt), btr), tail(lck));
    let st4 = xa_air_l_open_blk(head(bt), None, None, st3);
    let t0r = xa_air_l_emit1("agtg", "val", "l.load", vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(vvr)], vec![sym("imm-i"), 11]], st4);
    let fkr = xa_air_l_emit1("agfk", "b1", "h.is", vec![vec![sym("imm-kind"), "fix"], vec![sym("var"), head(t0r)]], tail(t0r));
    let st5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(fkr), head(blo), btr), tail(fkr));
    let st6 = xa_air_l_open_blk(head(blo), None, None, st5);
    let tfr = xa_air_l_emit1("agtf", "val", "h.refine", vec![vec![sym("var"), head(t0r)], vec![sym("imm-fact"), "fix"]], st6);
    let cbr = xa_air_l_emit_int(base, tail(tfr));
    let g1r = xa_air_l_emit1("agg1", "b1", "h.fx.ge", vec![vec![sym("var"), head(tfr)], vec![sym("var"), head(cbr)]], tail(cbr));
    let st7 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(g1r), head(bhi), btr), tail(g1r));
    let st8 = xa_air_l_open_blk(head(bhi), None, None, st7);
    let cer = xa_air_l_emit_int(al_wrap((base + nvars)), st8);
    let g2r = xa_air_l_emit1("agg2", "b1", "h.fx.lt", vec![vec![sym("var"), head(tfr)], vec![sym("var"), head(cer)]], tail(cer));
    let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(g2r), bok, btr), tail(g2r));
    let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
    cons(head(vvr), __th_2)
}

/// Emit a runtime guard validating a boxed (`struct`) or raw (`raw-f64-struct` / `raw-i64-struct`) struct value:
/// its kind, its exact field count, and its slot-0 tag symbol. The field reads go through an `h.refine` justified
/// by the kind test just branched on, so the header and slot offsets stay in bounds for `xa-air-verify-mod` even
/// when `v` still carries a disjoint fact such as `(kind pair)` (a union member sees exactly that).
pub fn xa_air_l_emit_struct_retguard(v: Val, gk: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let is_boxed = al_eq(head(gk), sym("struct"));
    let kstr = (if al_eq(head(gk), sym("raw-f64-struct")) { "raw-f64-struct" } else { (if al_eq(head(gk), sym("raw-i64-struct")) { "raw-i64-struct" } else { "vec" }) });
    let nf = nth(1, gk);
    let tsym_str = nth(2, gk);
    let bl = xa_air_l_fresh_blk("sgl_", st);
    let bt = xa_air_l_fresh_blk("sgt_", tail(bl));
    let okr = xa_air_l_guard_ok_blk("sgok_", bok0, tail(bt));
    let trr = xa_air_l_guard_fail_blk("sgtr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    let st1 = if al_truthy(&(is_boxed)) {
        xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr))
    } else {
        {
            let kr = xa_air_l_emit1("sgk", "b1", "h.is", vec![vec![sym("imm-kind"), kstr], vec![sym("var"), v]], tail(trr));
            xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), head(bl), btr), tail(kr))
        }
    };
    let st2 = xa_air_l_open_blk(head(bl), None, None, st1);
    let vvr = xa_air_l_emit1("sgv", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", kstr]]], st2);
    let sv = head(vvr);
    let raw_p = (!(al_eq(head(gk), sym("struct"))));
    let lck = if al_truthy(&(raw_p)) {
        {
            let hdr = xa_air_l_emit1("sghd", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), sv], vec![sym("imm-i"), -5]], tail(vvr));
            let szr = xa_air_l_emit1("sgsz", "i64", "l.shr", vec![vec![sym("var"), head(hdr)], vec![sym("imm-i"), 8]], tail(hdr));
            xa_air_l_emit1("sglk", "b1", "l.eq", vec![vec![sym("var"), head(szr)], vec![sym("imm-i"), al_wrap((8 * al_wrap((nf + 2))))]], tail(szr))
        }
    } else {
        {
            let lnr = xa_air_l_emit1("sgln", "i64", "l.load", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), sv], vec![sym("imm-i"), 3]], tail(vvr));
            xa_air_l_emit1("sglk", "b1", "l.eq", vec![vec![sym("var"), head(lnr)], vec![sym("imm-i"), al_wrap((nf + 1))]], tail(lnr))
        }
    };
    let st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), head(bt), btr), tail(lck));
    let st4 = xa_air_l_open_blk(head(bt), None, None, st3);
    let t0r = xa_air_l_emit1("sgt0", "val", "l.load", vec![
        vec![sym("imm-type"), "val"],
        vec![sym("var"), sv],
        vec![sym("imm-i"), (if al_truthy(&(raw_p)) { 3 } else { 11 })]
    ], st4);
    let tgr = xa_air_l_quote_eval(string_to_symbol(tsym_str), tail(t0r));
    let tck = xa_air_l_emit1("sgtk", "b1", "h.eq", vec![vec![sym("var"), head(t0r)], vec![sym("var"), head(tgr)]], tail(tgr));
    let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tck), bok, btr), tail(tck));
    let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
    cons(sv, __th_2)
}

/// Emit one non-optional return-type guard (scalar `h.check`, boxed/raw struct, ADT, `pvec`, `tup`, or `(or ...)`
/// union) on `v`; a nested `(opt ...)` descriptor goes back through the nullable wrapper.
pub fn xa_air_l_emit_one_retguard_nonopt(v: Val, gk0: Val, st: Val) -> Val {
    let gk = xa_air_l_gk_expand(gk0);
    if stringp(gk) {
        xa_air_l_emit1("rg", "val", "h.check", vec![vec![sym("imm-kind"), gk], vec![sym("var"), v]], st)
    } else if al_truthy(&(xa_air_l_gk_or_p(gk))) {
        xa_air_l_emit_or_retguard(v, tail(gk), st)
    } else if (pairp(gk) && al_eq(head(gk), sym("opt"))) {
        xa_air_l_emit_one_retguard(v, gk, st)
    } else if (pairp(gk) && al_eq(head(gk), sym("adt"))) {
        xa_air_l_emit_adt_retguard(v, nth(1, gk), nth(2, gk), None, None, st)
    } else if (pairp(gk) &&
        (al_eq(head(gk), sym("struct")) ||
            al_eq(head(gk), sym("raw-f64-struct")) ||
            al_eq(head(gk), sym("raw-i64-struct")))) {
        xa_air_l_emit_struct_retguard(v, gk, None, None, st)
    } else if (pairp(gk) && al_eq(head(gk), sym("pvec"))) {
        xa_air_l_emit_pvec_retguard(v, None, None, st)
    } else if (pairp(gk) && al_eq(head(gk), sym("tup"))) {
        xa_air_l_emit_tup_retguard(v, nth(1, gk), None, None, st)
    } else if al_truthy(&(xa_air_l_gk_tvec_p(gk))) {
        xa_air_l_emit_tvec_retguard(v, nth(1, gk), nth(2, gk), None, None, st)
    } else if al_truthy(&(xa_air_l_gk_symlit_p(gk))) {
        xa_air_l_emit_symlit_retguard(v, nth(1, gk), None, None, st)
    } else if al_truthy(&(xa_air_l_gk_rec_p(gk))) {
        xa_air_l_emit_rec_retguard(v, nth(2, gk), None, None, st)
    } else {
        cons(v, st)
    }
}

/// True for a Wave-T12 singleton symbol guard descriptor `(symlit "<name>")`. Carrying it as a first-class return
/// guard (not a body-wrapping `let`) keeps self and same-guard tail calls in tail position.
pub fn xa_air_l_gk_symlit_p(gk: Val) -> Val {
    (pairp(gk) && (al_eq(head(gk), sym("symlit")) && (pairp(tail(gk)) && stringp(nth(1, gk)))))
}

/// Emit a singleton symbol guard: `v` must be `eq` to the interned symbol `nm`, so a wrong symbol and every
/// non-symbol fail. `bok0`/`bfail` are nil for a standalone trapping guard and name the chain's blocks when this
/// is one member of a `(or ...)` union guard.
pub fn xa_air_l_emit_symlit_retguard(v: Val, nm: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let okr = xa_air_l_guard_ok_blk("ylok_", bok0, st);
    let trr = xa_air_l_guard_fail_blk("yltr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    let sr = xa_air_l_emit_sym(nm, tail(trr));
    let ck = xa_air_l_emit1("ylk", "b1", "h.eq", vec![vec![sym("var"), v], vec![sym("var"), head(sr)]], tail(sr));
    let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(ck), bok, btr), tail(ck));
    let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
    cons(v, __th_2)
}

/// True for a Wave-T15 record guard descriptor `(rec "<canon>" "<predicate>")`. Equality of two descriptors compares
/// the full canonical shape, so a self or same-record tail call stays a direct tail call.
pub fn xa_air_l_gk_rec_p(gk: Val) -> Val {
    (
        pairp(gk) &&
        (
            al_eq(head(gk), sym("rec")) &&
            (pairp(tail(gk)) && (stringp(nth(1, gk)) && (pairp(tail(tail(gk))) && stringp(nth(2, gk)))))
        )
    )
}

/// Emit a record guard: one call to the unit's pure predicate `pname`, which tests `mapp`, the declared keys and
/// field values and closed-record exactness; a nil answer fails. `bok0`/`bfail` are nil for a standalone trapping
/// guard and name the chain's blocks inside a `(or ...)` / `(opt ...)` guard.
pub fn xa_air_l_emit_rec_retguard(v: Val, pname: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let okr = xa_air_l_guard_ok_blk("rcok_", bok0, st);
    let trr = xa_air_l_guard_fail_blk("rctr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    let cr = xa_air_l_emit1("rcc", "val", "call", vec![vec![sym("imm-sym"), pname], vec![sym("var"), v]], tail(trr));
    let nr = xa_air_l_emit1("rcn", "b1", "h.null?", vec![vec![sym("var"), head(cr)]], tail(cr));
    let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(nr), btr, bok), tail(nr));
    let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
    cons(v, __th_2)
}

/// True for a union guard descriptor `(cons 'or members)`: the value must satisfy at least one member.
pub fn xa_air_l_gk_or_p(gk: Val) -> Val {
    (pairp(gk) && al_eq(head(gk), sym("or")))
}

/// True for the `int` guard descriptor (spelled `int` or `integer` in source): the Alien integer type, whose
/// values are the 61-bit tagged fixnums and the heap BigInts alike, never an `f64`. It is kept as a descriptor
/// string rather than an AIR kind because no single header kind covers both representations, so the closed-world
/// analysis can still reason about it while `xa-air-l-gk-expand` turns it into a test at every emission site.
pub fn xa_air_l_gk_int_p(gk: Val) -> Val {
    (stringp(gk) && ((gk == "int") || (gk == "integer")))
}

/// Expand a scalar guard descriptor into one an emitter can lower directly: `int` becomes the `(or fix bigint)`
/// union matching `integerp` (a BigInt argument must never trap), `num` the `number` kind matching `numberp`
/// (fixnum, BigInt or `f64`), and every other descriptor passes through untouched. Both expansions use only
/// kinds `h.is` already lowers, so x86-64 and AArch64, `-O1` and `-O2` enforce the identical test.
pub fn xa_air_l_gk_expand(gk: Val) -> Val {
    if al_truthy(&(xa_air_l_gk_int_p(gk))) {
        vec![sym("or"), "fix", "bigint"]
    } else if (stringp(gk) && (gk == "num")) {
        "number"
    } else {
        gk
    }
}

/// True for the kinds the `int` guard accepts: a tagged fixnum, a heap BigInt, or the union `"int"` (never `f64`).
pub fn xa_air_l_int_kind_p(k: Val) -> Val {
    ((k == "fix") || ((k == "bigint") || (k == "int")))
}

/// True for the head symbol of a composite guard descriptor, so a descriptor carried as the cdr of a dotted
/// `(cons 'opt inner)` is recognized as the whole inner descriptor and never read as a one-element list.
pub fn xa_air_l_gk_head_p(h: Val) -> Val {
    (
        al_eq(h, sym("or")) ||
        (
            al_eq(h, sym("opt")) ||
            (
                al_eq(h, sym("pvec")) ||
                (
                    al_eq(h, sym("tup")) ||
                    (
                        al_eq(h, sym("adt")) ||
                        (
                            al_eq(h, sym("tvec")) ||
                            (
                                al_eq(h, sym("symlit")) ||
                                (
                                    al_eq(h, sym("rec")) ||
                                    (
                                        al_eq(h, sym("struct")) ||
                                        (al_eq(h, sym("raw-f64-struct")) || al_eq(h, sym("raw-i64-struct")))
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

/// Inner descriptor of a nullable guard descriptor, accepting the canonical `(list 'opt inner)` spelling and the
/// dotted `(cons 'opt inner)` one a normalized `(? T)` type carries.
pub fn xa_air_l_gk_opt_inner(gk: Val) -> Val {
    let d = tail(gk);
    if (!pairp(d)) {
        d
    } else if al_truthy(&(xa_air_l_gk_head_p(head(d)))) {
        d
    } else if tail(d).is_none() {
        head(d)
    } else {
        d
    }
}

/// True for an AIR kind name `h.is` can test (exactly the names `xa-air-h2l-kind-spec` lowers); an unknown name
/// would lower to a constant-false test, so a guard naming one is elided instead of rejecting every value.
pub fn xa_air_l_kind_testable_p(k: Val) -> Val {
    (stringp(k) && (!xa_air_h2l_kind_spec(k).is_none()))
}

/// Emit an unconditional jump to `blk`, used when a guard descriptor carries no runtime check.
pub fn xa_air_l_emit_guard_jump(v: Val, blk: Val, st: Val) -> Val {
    cons(
        v,
        xa_air_l_close_blk(xa_air_mk_term("jump", vec![vec![sym("blk-ref"), blk, None]], None, None), st)
    )
}

/// Emit a scalar kind test on `v` branching to `bok` or `bfail` (the non-trapping `h.is` form of `h.check`).
pub fn xa_air_l_emit_kind_test_br(v: Val, k: Val, bok: Val, bfail: Val, st: Val) -> Val {
    if xa_air_l_kind_testable_p(k).is_none() {
        xa_air_l_emit_guard_jump(v, bok, st)
    } else {
        let kr = xa_air_l_emit1("mgk", "b1", "h.is", vec![vec![sym("imm-kind"), k], vec![sym("var"), v]], st);
        cons(v, xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), bok, bfail), tail(kr)))
    }
}

/// Emit a nullable guard test: `nil` short-circuits to `bok`, any other value must satisfy `inner`.
pub fn xa_air_l_emit_opt_test_br(v: Val, inner: Val, bok: Val, bfail: Val, st: Val) -> Val {
    let knil = xa_air_l_emit1("ogn", "b1", "h.null?", vec![vec![sym("var"), v]], st);
    let bchk = xa_air_l_fresh_blk("ogc_", tail(knil));
    let st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(knil), bok, head(bchk)), tail(bchk));
    xa_air_l_emit_guard_test_br(v, inner, bok, bfail, xa_air_l_open_blk(head(bchk), None, None, st1))
}

/// Emit one guard descriptor as a test on `v` branching to `bok` (passes) or `bfail` (fails), never trapping:
/// the building block union members chain through. An unrecognized descriptor jumps to `bok` (no check).
pub fn xa_air_l_emit_guard_test_br(v: Val, gk0: Val, bok: Val, bfail: Val, st: Val) -> Val {
    let gk = xa_air_l_gk_expand(gk0);
    if (gk == 1) {
        xa_air_l_emit_kind_test_br(v, "fix", bok, bfail, st)
    } else if stringp(gk) {
        xa_air_l_emit_kind_test_br(v, gk, bok, bfail, st)
    } else if (!pairp(gk)) {
        xa_air_l_emit_guard_jump(v, bok, st)
    } else if al_eq(head(gk), sym("or")) {
        xa_air_l_emit_or_members_br(v, tail(gk), bok, bfail, st)
    } else if al_eq(head(gk), sym("opt")) {
        xa_air_l_emit_opt_test_br(v, xa_air_l_gk_opt_inner(gk), bok, bfail, st)
    } else if al_eq(head(gk), sym("adt")) {
        xa_air_l_emit_adt_retguard(v, nth(1, gk), nth(2, gk), bok, bfail, st)
    } else if (al_eq(head(gk), sym("struct")) ||
        al_eq(head(gk), sym("raw-f64-struct")) ||
        al_eq(head(gk), sym("raw-i64-struct"))) {
        xa_air_l_emit_struct_retguard(v, gk, bok, bfail, st)
    } else if al_eq(head(gk), sym("pvec")) {
        xa_air_l_emit_pvec_retguard(v, bok, bfail, st)
    } else if al_eq(head(gk), sym("tup")) {
        xa_air_l_emit_tup_retguard(v, nth(1, gk), bok, bfail, st)
    } else if al_eq(head(gk), sym("tvec")) {
        xa_air_l_emit_tvec_retguard(v, nth(1, gk), nth(2, gk), bok, bfail, st)
    } else if al_truthy(&(xa_air_l_gk_symlit_p(gk))) {
        xa_air_l_emit_symlit_retguard(v, nth(1, gk), bok, bfail, st)
    } else if al_truthy(&(xa_air_l_gk_rec_p(gk))) {
        xa_air_l_emit_rec_retguard(v, nth(2, gk), bok, bfail, st)
    } else {
        xa_air_l_emit_guard_jump(v, bok, st)
    }
}

/// Emit a short-circuiting chain of union member tests: the first member that accepts `v` jumps to `bok`, and
/// the last member's failure falls through to `bfail`. An empty member list carries no check.
pub fn xa_air_l_emit_or_members_br(v: Val, ms: Val, bok: Val, bfail: Val, st: Val) -> Val {
    if ms.is_none() {
        xa_air_l_emit_guard_jump(v, bok, st)
    } else if tail(ms).is_none() {
        xa_air_l_emit_guard_test_br(v, head(ms), bok, bfail, st)
    } else {
        let bn = xa_air_l_fresh_blk("orn_", st);
        let r = xa_air_l_emit_guard_test_br(v, head(ms), bok, head(bn), tail(bn));
        xa_air_l_emit_or_members_br(v, tail(ms), bok, bfail, xa_air_l_open_blk(head(bn), None, None, tail(r)))
    }
}

/// Emit a refined `(or "fix" "bigint")` (`int`) guard joining `h.refine fix` and `h.refine bigint` into a
/// block parameter so H->L multi-pred kind inference proves `"int"` (non-string) without extra runtime checks.
pub fn xa_air_l_emit_int_retguard(v: Val, st: Val) -> Val {
    let bf = xa_air_l_fresh_blk("orfx_", st);
    let bn = xa_air_l_fresh_blk("orn_", tail(bf));
    let bb = xa_air_l_fresh_blk("orbg_", tail(bn));
    let bok = xa_air_l_fresh_blk("orok_", tail(bb));
    let btr = xa_air_l_fresh_blk("ortr_", tail(bok));
    let vr = xa_air_l_fresh_val("ori_", tail(btr));
    let kf = xa_air_l_emit1("mgk", "b1", "h.is", vec![vec![sym("imm-kind"), "fix"], vec![sym("var"), v]], tail(vr));
    let st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kf), head(bf), head(bn)), tail(kf));
    let rf = xa_air_l_emit1("rfx", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), "fix"]], xa_air_l_open_blk(head(bf), None, None, st1));
    let st2 = xa_air_l_close_blk(xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), head(bok), vec![vec![sym("var"), head(rf)]]]],
        None,
        None
    ), tail(rf));
    let kb = xa_air_l_emit1("mgk", "b1", "h.is", vec![vec![sym("imm-kind"), "bigint"], vec![sym("var"), v]], xa_air_l_open_blk(head(bn), None, None, st2));
    let st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kb), head(bb), head(btr)), tail(kb));
    let rb = xa_air_l_emit1("rbg", "val", "h.refine", vec![vec![sym("var"), v], vec![sym("imm-fact"), vec!["kind", "bigint"]]], xa_air_l_open_blk(head(bb), None, vec!["cold"], st3));
    let st4 = xa_air_l_close_blk(xa_air_mk_term(
        "jump",
        vec![vec![sym("blk-ref"), head(bok), vec![vec![sym("var"), head(rb)]]]],
        None,
        None
    ), tail(rb));
    let __th_1 = st4;
    let __th_2 = xa_air_l_open_blk(head(btr), None, vec!["cold"], __th_1);
    let __th_3 = xa_air_l_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "type"]], None, None), __th_2);
    let __th_4 = xa_air_l_open_blk(head(bok), vec![vec![head(vr), "val", None]], None, __th_3);
    cons(head(vr), __th_4)
}

/// Emit a union return guard: `v` must satisfy at least one member descriptor, else it raises `Type error`.
/// The result keeps the unrefined value because each member proves a different kind on its own edge.
pub fn xa_air_l_emit_or_retguard(v: Val, ms: Val, st: Val) -> Val {
    if ((ms == vec!["fix", "bigint"]) || (ms == vec!["bigint", "fix"])) {
        xa_air_l_emit_int_retguard(v, st)
    } else {
        let bok = xa_air_l_fresh_blk("orok_", st);
        let btr = xa_air_l_fresh_blk("ortr_", tail(bok));
        let r = xa_air_l_emit_or_members_br(v, ms, head(bok), head(btr), tail(btr));
        let __th_1 = tail(r);
        let __th_2 = xa_air_l_open_blk(head(btr), None, vec!["cold"], __th_1);
        let __th_3 = xa_air_l_close_blk(xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "type"]], None, None), __th_2);
        let __th_4 = xa_air_l_open_blk(head(bok), None, None, __th_3);
        cons(v, __th_4)
    }
}

/// Emit one return-type guard on `v`, handling optional `(? T)` (`(opt inner-gk)`) by short-circuiting `nil`.
pub fn xa_air_l_emit_one_retguard(v: Val, gk: Val, st: Val) -> Val {
    if (pairp(gk) && al_eq(head(gk), sym("opt"))) {
        let knil = xa_air_l_emit1("ogn", "b1", "h.null?", vec![vec![sym("var"), v]], st);
        let bchk = xa_air_l_fresh_blk("ogc_", tail(knil));
        let bok = xa_air_l_fresh_blk("ogok_", tail(bchk));
        let st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(knil), head(bok), head(bchk)), tail(bok));
        let st2 = xa_air_l_open_blk(head(bchk), None, None, st1);
        let ir = xa_air_l_emit_one_retguard_nonopt(v, xa_air_l_gk_opt_inner(gk), st2);
        let __th_1 = xa_air_l_close_blk(xa_air_mk_term("jump", vec![vec![sym("blk-ref"), head(bok), None]], None, None), tail(ir));
        let __th_2 = xa_air_l_open_blk(head(bok), None, None, __th_1);
        cons(v, __th_2)
    } else {
        xa_air_l_emit_one_retguard_nonopt(v, gk, st)
    }
}

/// Emit a full AIR-H return guard validating all `xa-pvec-ok-p` invariants (N-10) on value `v`:
/// 5-slot plain vec tagged `'__pvec`, fixnum `cnt >= 0`, fixnum `shift` in `{5,10,...,60}`,
/// 32-slot `tail` vec, and `nil` or 32-slot `root` vec. `bok0`/`bfail` name the chain's blocks when this is
/// one member of a `(or ...)` union guard, and are nil for a standalone trapping guard.
pub fn xa_air_l_emit_pvec_retguard(v: Val, bok0: Val, bfail: Val, st: Val) -> Val {
    let bl = xa_air_l_fresh_blk("pvl_", st);
    let bt = xa_air_l_fresh_blk("pvt_", tail(bl));
    let bc = xa_air_l_fresh_blk("pvc_", tail(bt));
    let bcg = xa_air_l_fresh_blk("pvcg_", tail(bc));
    let bs = xa_air_l_fresh_blk("pvs_", tail(bcg));
    let bsg = xa_air_l_fresh_blk("pvsg_", tail(bs));
    let bsl = xa_air_l_fresh_blk("pvsl_", tail(bsg));
    let bsm = xa_air_l_fresh_blk("pvsm_", tail(bsl));
    let btl = xa_air_l_fresh_blk("pvtl_", tail(bsm));
    let btll = xa_air_l_fresh_blk("pvtll_", tail(btl));
    let br = xa_air_l_fresh_blk("pvr_", tail(btll));
    let brv = xa_air_l_fresh_blk("pvrv_", tail(br));
    let brvl = xa_air_l_fresh_blk("pvrvl_", tail(brv));
    let okr = xa_air_l_guard_ok_blk("pvok_", bok0, tail(brvl));
    let trr = xa_air_l_guard_fail_blk("pvtr_", bfail, tail(okr));
    let bok = head(okr);
    let btr = head(trr);
    let st1 = xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr));
    let st2 = xa_air_l_open_blk(head(bl), None, None, st1);
    let lnr = xa_air_l_emit1("pvln", "val", "h.vec.len", vec![vec![sym("var"), v]], st2);
    let c5 = xa_air_l_emit_int(5, tail(lnr));
    let lck = xa_air_l_emit1("pvlk", "b1", "h.fx.eq", vec![vec![sym("var"), head(lnr)], vec![sym("var"), head(c5)]], tail(c5));
    let st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), head(bt), btr), tail(lck));
    let st4 = xa_air_l_open_blk(head(bt), None, None, st3);
    let c0 = xa_air_l_emit_int(0, st4);
    let t0r = xa_air_l_emit1("pvt0", "val", "h.vec.ref", vec![vec![sym("var"), v], vec![sym("var"), head(c0)]], tail(c0));
    let tgr = xa_air_l_quote_eval(sym("__pvec"), tail(t0r));
    let tck = xa_air_l_emit1("pvtk", "b1", "h.eq", vec![vec![sym("var"), head(t0r)], vec![sym("var"), head(tgr)]], tail(tgr));
    let st5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tck), head(bc), btr), tail(tck));
    let st6 = xa_air_l_open_blk(head(bc), None, None, st5);
    let c1 = xa_air_l_emit_int(1, st6);
    let cntr = xa_air_l_emit1("pvcnt", "val", "h.vec.ref", vec![vec![sym("var"), v], vec![sym("var"), head(c1)]], tail(c1));
    let cfix = xa_air_l_emit1("pvcf", "b1", "h.is", vec![vec![sym("imm-kind"), "fix"], vec![sym("var"), head(cntr)]], tail(cntr));
    let st7 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cfix), head(bcg), btr), tail(cfix));
    let st8 = xa_air_l_open_blk(head(bcg), None, None, st7);
    let z0 = xa_air_l_emit_int(0, st8);
    let cge = xa_air_l_emit1("pvcg", "b1", "h.fx.ge", vec![vec![sym("var"), head(cntr)], vec![sym("var"), head(z0)]], tail(z0));
    let st9 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cge), head(bs), btr), tail(cge));
    let st10 = xa_air_l_open_blk(head(bs), None, None, st9);
    let c2 = xa_air_l_emit_int(2, st10);
    let shfr = xa_air_l_emit1("pvshf", "val", "h.vec.ref", vec![vec![sym("var"), v], vec![sym("var"), head(c2)]], tail(c2));
    let sfix = xa_air_l_emit1("pvsf", "b1", "h.is", vec![vec![sym("imm-kind"), "fix"], vec![sym("var"), head(shfr)]], tail(shfr));
    let st11 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(sfix), head(bsg), btr), tail(sfix));
    let st12 = xa_air_l_open_blk(head(bsg), None, None, st11);
    let k5 = xa_air_l_emit_int(5, st12);
    let sge5 = xa_air_l_emit1("pvsg5", "b1", "h.fx.ge", vec![vec![sym("var"), head(shfr)], vec![sym("var"), head(k5)]], tail(k5));
    let st13 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(sge5), head(bsl), btr), tail(sge5));
    let st14 = xa_air_l_open_blk(head(bsl), None, None, st13);
    let k60 = xa_air_l_emit_int(60, st14);
    let sle60 = xa_air_l_emit1("pvsl60", "b1", "h.fx.le", vec![vec![sym("var"), head(shfr)], vec![sym("var"), head(k60)]], tail(k60));
    let st15 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(sle60), head(bsm), btr), tail(sle60));
    let st16 = xa_air_l_open_blk(head(bsm), None, None, st15);
    let k60b = xa_air_l_emit_int(60, st16);
    let seq60 = xa_air_l_emit1("pvse60", "b1", "h.fx.eq", vec![vec![sym("var"), head(shfr)], vec![sym("var"), head(k60b)]], tail(k60b));
    let bmask = xa_air_l_fresh_blk("pvmk_", tail(seq60));
    let st17 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(seq60), head(btl), head(bmask)), tail(bmask));
    let st18 = xa_air_l_open_blk(head(bmask), None, None, st17);
    let km = xa_air_l_emit_int(37191016277640224, st18);
    let k1 = xa_air_l_emit_int(1, tail(km));
    let shr1 = xa_air_l_emit1("pvshr", "val", "h.fx.shr", vec![vec![sym("var"), head(km)], vec![sym("var"), head(shfr)]], tail(k1));
    let and1 = xa_air_l_emit1("pvand", "val", "h.fx.and", vec![vec![sym("var"), head(shr1)], vec![sym("var"), head(k1)]], tail(shr1));
    let meq1 = xa_air_l_emit1("pvmeq", "b1", "h.fx.eq", vec![vec![sym("var"), head(and1)], vec![sym("var"), head(k1)]], tail(and1));
    let st19 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(meq1), head(btl), btr), tail(meq1));
    let st20 = xa_air_l_open_blk(head(btl), None, None, st19);
    let c4 = xa_air_l_emit_int(4, st20);
    let tlr = xa_air_l_emit1("pvtl", "val", "h.vec.ref", vec![vec![sym("var"), v], vec![sym("var"), head(c4)]], tail(c4));
    let tlvec = xa_air_l_emit1("pvtlv", "b1", "h.is", vec![vec![sym("imm-kind"), "vec"], vec![sym("var"), head(tlr)]], tail(tlr));
    let st21 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tlvec), head(btll), btr), tail(tlvec));
    let st22 = xa_air_l_open_blk(head(btll), None, None, st21);
    let tlln = xa_air_l_emit1("pvtll", "val", "h.vec.len", vec![vec![sym("var"), head(tlr)]], st22);
    let k32a = xa_air_l_emit_int(32, tail(tlln));
    let tllck = xa_air_l_emit1("pvtlk", "b1", "h.fx.eq", vec![vec![sym("var"), head(tlln)], vec![sym("var"), head(k32a)]], tail(k32a));
    let st23 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tllck), head(br), btr), tail(tllck));
    let st24 = xa_air_l_open_blk(head(br), None, None, st23);
    let c3 = xa_air_l_emit_int(3, st24);
    let rtr = xa_air_l_emit1("pvrt", "val", "h.vec.ref", vec![vec![sym("var"), v], vec![sym("var"), head(c3)]], tail(c3));
    let rtnil = xa_air_l_emit1("pvrn", "b1", "h.null?", vec![vec![sym("var"), head(rtr)]], tail(rtr));
    let st25 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(rtnil), bok, head(brv)), tail(rtnil));
    let st26 = xa_air_l_open_blk(head(brv), None, None, st25);
    let rtvec = xa_air_l_emit1("pvrv", "b1", "h.is", vec![vec![sym("imm-kind"), "vec"], vec![sym("var"), head(rtr)]], st26);
    let st27 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(rtvec), head(brvl), btr), tail(rtvec));
    let st28 = xa_air_l_open_blk(head(brvl), None, None, st27);
    let rtln = xa_air_l_emit1("pvrl", "val", "h.vec.len", vec![vec![sym("var"), head(rtr)]], st28);
    let k32b = xa_air_l_emit_int(32, tail(rtln));
    let rtlck = xa_air_l_emit1("pvrlk", "b1", "h.fx.eq", vec![vec![sym("var"), head(rtln)], vec![sym("var"), head(k32b)]], tail(k32b));
    let __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(rtlck), bok, btr), tail(rtlck));
    let __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1);
    cons(v, __th_2)
}

/// Emit return type guards for each non-nil guard slot before a function returns.
pub fn xa_air_l_apply_retguards_loop(rvars: Val, rguards: Val, st: Val, acc: Val) -> Val {
    if (rvars.is_none() || rguards.is_none()) {
        cons(xa_rev_prepend(acc, rvars), st)
    } else if head(rguards).is_none() {
        xa_air_l_apply_retguards_loop(tail(rvars), tail(rguards), st, cons(head(rvars), acc))
    } else {
        let r = xa_air_l_emit_one_retguard(head(rvars), head(rguards), st);
        xa_air_l_apply_retguards_loop(tail(rvars), tail(rguards), tail(r), cons(head(r), acc))
    }
}

/// Classify the current function's tail-call return guard for `rt_tail_guard`: nil (var-results, direct tailcall),
/// `"any"` (MV truncation only), `"<kind>"` (primitive type guard + truncation, which `(pid M)` normalizes into),
/// or `'unsupported` (struct/ADT/`pvec`/tuple/union/MV, all composite checks that need a full post-call guard, and
/// any raw `f64` return, whose caller reads an FP register that no tagged-`val` tail callee writes).
pub fn xa_air_l_tail_retguard_kind(st: Val) -> Val {
    let rcnt = xa_air_l_st_retcnt(st);
    let rguards = xa_air_l_st_retguards(st);
    if ((rcnt < 0) && rguards.is_none()) {
        None
    } else if (xa_air_l_rcc_cur_rty(st) == "f64") {
        sym("unsupported")
    } else if (rcnt == 1) {
        if rguards.is_none() {
            "any"
        } else if tail(rguards).is_none() {
            let g0 = head(rguards);
            if g0.is_none() {
                "any"
            } else if (g0 == "strbuf") {
                sym("unsupported")
            } else if al_truthy(&(xa_air_l_gk_int_p(g0))) {
                sym("unsupported")
            } else if stringp(g0) {
                g0
            } else {
                sym("unsupported")
            }
        } else {
            sym("unsupported")
        }
    } else {
        sym("unsupported")
    }
}

/// Extract the static or dynamic (`"call"` / join / handler) result-count metadata carried by a lowered
/// value result.
pub fn xa_air_l_result_count(vres: Val) -> Val {
    let count = nth(3, vres);
    if (!count.is_none()) {
        count
    } else if al_eq(head(vres), sym("ok")) {
        1
    } else {
        xa_list_len(nth(1, vres))
    }
}

/// Emit `h.catch.exit` on normal or local-return exit from `catch-return`, attaching result-count
/// metadata for multi-value handlers.
pub fn xa_air_l_emit_catch_exit(handler: Val, vres: Val, st: Val) -> Val {
    if handler.is_none() {
        xa_air_l_emit_0("h.catch.exit", None, st)
    } else {
        let count = xa_air_l_result_count(vres);
        let args = (if (count == "call") { vec![vec![sym("var"), head(nth(1, vres))]] } else { None });
        let attrs = vec![vec!["catch-result-count", count]];
        xa_air_l_emit_inst(xa_air_mk_inst(None, "h.catch.exit", args, None, None, attrs), st)
    }
}

/// Coerce a lowered expression result to the caller's expected value arity, or emit return guards and
/// close the block with `ret` in tail position.
pub fn xa_air_l_finish_val(vres: Val, in_tail: Val, want_mv: Val, st: Val) -> Val {
    if (al_eq(head(vres), sym("err")) || al_eq(head(vres), sym("term"))) {
        cons(vres, st)
    } else if in_tail.is_none() {
        let tag = head(vres);
        if (al_eq(tag, sym("ok")) && (want_mv > 1)) {
            let pr = xa_air_l_pad_vals_loop(vec![nth(1, vres)], want_mv, st, None);
            cons(vec![sym("mv"), head(pr), None, 1], tail(pr))
        } else if (al_eq(tag, sym("mv")) && (want_mv == 1)) {
            let vs = nth(1, vres);
            if pairp(vs) {
                cons(vec![sym("ok"), head(vs)], st)
            } else {
                let nr = xa_air_l_emit_nil(st);
                cons(vec![sym("ok"), head(nr)], tail(nr))
            }
        } else {
            cons(vres, st)
        }
    } else {
        let rcnt = xa_air_l_st_retcnt(st);
        let vs = (if al_eq(head(vres), sym("ok")) { vec![nth(1, vres)] } else { nth(1, vres) });
        let pr = (if (rcnt < 0) { cons(vs, st) } else { (if (xa_list_len(vs) < rcnt) { xa_air_l_pad_vals_loop(vs, rcnt, st, None) } else { cons(xa_air_l_take_n(vs, rcnt, None), st) }) });
        let rguards = xa_air_l_st_retguards(st);
        let gr0 = if rguards.is_none() {
            pr
        } else {
            xa_air_l_apply_retguards_loop(head(pr), rguards, tail(pr), None)
        };
        let gr = if ((rcnt == 1) && pairp(head(gr0)) && (xa_air_l_rcc_cur_rty(tail(gr0)) == "f64")) {
            {
                let u = xa_air_l_emit1("ur", "f64", "h.f64.unbox", vec![vec![sym("var"), head(head(gr0))]], tail(gr0));
                cons(vec![head(u)], tail(u))
            }
        } else {
            gr0
        };
        let rvars = head(gr);
        let st1 = tail(gr);
        let attrs = if (rcnt < 0) {
            if (nth(3, vres)).is_none() {
                nth(2, vres)
            } else {
                vec![vec!["catch-result-count", nth(3, vres)]]
            }
        } else {
            None
        };
        let term = xa_air_mk_term("ret", xa_air_l_map_vars(rvars, None), None, attrs);
        cons(vec![sym("term")], xa_air_l_close_blk(term, st1))
    }
}

/// True when every non-nil caller return guard slot is implied by the callee's own (identical) declared guard,
/// i.e. a tail call may skip the caller's guard because the callee checks its result itself.
pub fn xa_air_l_ret_guards_covered_p(caller: Val, callee: Val) -> Val {
    if caller.is_none() {
        true
    } else if callee.is_none() {
        None
    } else if (head(caller).is_none() || (head(caller) == head(callee))) {
        xa_air_l_ret_guards_covered_p(tail(caller), tail(callee))
    } else {
        None
    }
}

/// Slow path of `xa-air-l-apply-retcnt-defs`: rebuilds `d` and updates `fn-sigs` when `rc` or `exact-m` changed.
// local
fn xa_air_l_apply_retcnt_upd(d: Val, fname: Val, rc: Val, ex: Val, rest: Val, fn_ret_map: Val, exact_m: Val, fn_sigs: Val, acc: Val) -> Val {
    let params = nth(1, d);
    let caps = nth(3, d);
    let fbip = (if (xa_list_len(d) > 10) { nth(10, d) } else { None });
    let nd = if (rc == nth(2, d)) {
        d
    } else {
        xa_append_fast(
            vec![
                fname,
                params,
                rc,
                caps,
                nth(4, d),
                nth(5, d),
                nth(6, d),
                nth(7, d),
                nth(8, d),
                nth(9, d),
                fbip
            ],
            xa_air_l_def_tail(d, 11)
        )
    };
    let nsigs = xa_sb_put(fname, vec![xa_list_len(params), rc, caps, nth(7, d), ex], fn_sigs);
    xa_air_l_apply_retcnt_defs(rest, fn_ret_map, exact_m, nsigs, cons(nd, acc))
}

