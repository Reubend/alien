# [Alien pure view (python) | 244 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of SSA variable names, diagnostic messages, or reserved identifier strings.
type XaAirLStrList = list[str]

# List of generated or parameter symbol names in AST lowering.
type XaAirLSymList = list[str]

# Pair of AIR-H opcode strings for compound accessor expansions (`cadr`/`cddr`/etc.).
type XaAirLStrPair = tuple[str, str]

# String-to-string lookup map used by lowering environments and kind maps.
type XaAirLStrMap = dict[str, str]

# String membership set used by Tarjan SCC and f64 box-elision analyses.
type XaAirLStrSet = dict[str, bool]

# Function-name to effect-bitmask map used by interprocedural effect summarization.
type XaAirLEffMap = dict[str, int]

# Check whether an integer fits in the signed 61-bit tagged fixnum range ([-2^60, 2^60-1]).
def xa_air_l_fixnum_fits(n) -> bool:
    return (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975)))

# Test whether a value is a symbol whose print name equals the target string.
def xa_air_l_sym_eq(s, target: str) -> bool:
    return (symbolp(s) and al_equal(symbol_to_string(s), target))

# Extract the leading symbol name of a list form as a string, or nil for non-symbol heads.
def xa_air_l_head_name(expr):
    if (pairp(expr) and symbolp(head(expr))):
        return symbol_to_string(head(expr))
    else:
        return None

# Concatenate verifier error entries into a single `; `-delimited diagnostic string.
def xa_air_l_join_errs(errs, acc: str) -> str:
    if (errs is None):
        return acc
    elif pairp(errs):
        hd = head(errs)
        s = (hd if stringp(hd) else str(hd))
        nxt = (s if al_equal(acc, "") else xa_cat3(acc, "; ", s))
        return xa_air_l_join_errs(tail(errs), nxt)
    else:
        s = (errs if stringp(errs) else str(errs))
        if al_equal(acc, ""):
            return s
        else:
            return xa_cat3(acc, "; ", s)

# Build an AIR return-type list containing the requested count of `val` entries.
def xa_air_l_n_vals(n: int, acc: XaAirLStrList) -> XaAirLStrList:
    if (n <= 0):
        return acc
    else:
        return xa_air_l_n_vals(al_wrap((n - 1)), cons("val", acc))

# Take the first N elements of a list, padding missing tail slots with nil.
def xa_air_l_take_n(xs: list[Any], n: int, acc: list[Any]) -> list[Any]:
    if (n <= 0):
        return reverse(acc)
    elif (xs is None):
        return xa_air_l_take_n(None, al_wrap((n - 1)), cons(None, acc))
    else:
        return xa_air_l_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Wrap SSA variable names into `(var <name>)` AIR instruction operands.
def xa_air_l_map_vars(vnames: XaAirLStrList, acc: list[Any]) -> list[Any]:
    if (vnames is None):
        return reverse(acc)
    else:
        return xa_air_l_map_vars(tail(vnames), cons([sym("var"), head(vnames)], acc))

# Recognize `!`-prefixed capability or annotation symbols (length > 1, leading `!`).
def xa_air_l_bang_sym_p(x) -> bool:
    return (
        (
            lambda s:
                (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33)))
        )(symbol_to_string(x))
        if symbolp(x)
        else None
    )

# Check that a syntactic keyword is not shadowed by a lexical binding or user function.
def xa_air_l_kw_free_p(nm: str, env, fn_sigs) -> bool:
    return (al_bool((xa_sb_has_p(nm, env) is None)) and al_bool((xa_sb_has_p(nm, fn_sigs) is None)))

# State vector: 5-slot hot (vec vid insts-rev blk-hdr fblks cold) + 27-slot cold
# Hot slots:
#  0: next-vid          1: cur-binsts-rev    2: blk-hdr (nil or (vec bname bparams battrs))
#  3: finished-blks-rev 4: cold (25 slots)
# Cold slots:
#  0: cur-fn            1: cur-arity         2: cur-ret-count     3: fn-sigs
#  4: data-tbl          5: data-rev          6: next-data-id      7: next-bid
#  8: used-names        9: loop-hdr-p       10: arena-depth      11: catch-stack
#  12: req-caps         13: fn-caps          14: ret-guards       15: (self-target . pguards)
#  16: pure-clo-p       17: is-main-p        18: next-lam-id      19: lifted-fns-rev
#  20: setq-names       21: mut-keys         22: mut-vals         23: next-mut-id
#  24: root-fn          25: fbip-vars        26: dbg (`-g` only: `#(current-src keymap)`, see xa_dwarf_stmt.aln)
def xa_air_l_mk_st(fn_sigs, data_tbl, data_rev, next_data_id):
    return [
        0,
        None,
        None,
        None,
        [
            None,
            0,
            1,
            fn_sigs,
            data_tbl,
            data_rev,
            next_data_id,
            0,
            {},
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

# Read the name of the function currently being lowered from cold state.
def xa_air_l_st_fn(st):
    return st[4][0]

# Read the parameter count of the function currently being lowered.
def xa_air_l_st_arity(st):
    return st[4][1]

# Read the declared or inferred return arity of the current function (negative means callee-forwarded).
def xa_air_l_st_retcnt(st):
    return st[4][2]

# Read the module function signature map (`name -> (arity retcnt caps ret-guards)`).
def xa_air_l_st_fnsigs(st):
    return st[4][3]

# Read the deduplication map from interned constant keys to module data labels.
def xa_air_l_st_datatbl(st):
    return st[4][4]

# Read the reversed list of interned module data entries emitted so far.
def xa_air_l_st_datarev(st):
    return st[4][5]

# Read the next sequential counter for interned module data labels.
def xa_air_l_st_dataid(st):
    return st[4][6]

# Read the next SSA value counter used to mint fresh virtual register names.
def xa_air_l_st_vid(st):
    return st[0]

# Read the next basic-block counter used to mint fresh block labels.
def xa_air_l_st_bid(st):
    return st[4][7]

# Read the set of reserved SSA names (such as parameters) that fresh value IDs must avoid.
def xa_air_l_st_used(st):
    return st[4][8]

# Read the label of the currently open basic block, or nil when no block is open.
def xa_air_l_st_bname(st):
    h = st[2]
    if (h is None):
        return None
    else:
        return h[0]

# Read the SSA block-parameter list of the currently open basic block.
def xa_air_l_st_bparams(st):
    h = st[2]
    if (h is None):
        return None
    else:
        return h[1]

# Read the reversed instruction list accumulated in the currently open basic block.
def xa_air_l_st_binsts(st):
    return st[1]

# Read the attribute list (e.g. `cold`, `handler`) of the currently open basic block.
def xa_air_l_st_battrs(st):
    h = st[2]
    if (h is None):
        return None
    else:
        return h[2]

# Read the reversed list of finalized raw basic blocks for the current function.
def xa_air_l_st_fblks(st):
    return st[3]

# Read whether a self-tail-call back-edge was emitted, requiring a `loop-header` block attribute.
def xa_air_l_st_loophdr(st):
    return st[4][9]

# Read the current lexical nesting depth of enclosing `with-arena` regions.
def xa_air_l_st_adepth(st):
    return st[4][10]

# Read the stack of lexically enclosing `catch-return` frames for local early-return lowering.
def xa_air_l_st_cstack(st):
    return st[4][11]

# Read the bitmask of capabilities dynamically required by instructions lowered in the current function.
def xa_air_l_st_rcaps(st):
    return st[4][12]

# Read the declared capability bitmask of the function currently being lowered.
def xa_air_l_st_fncaps(st):
    return st[4][13]

# Read the per-slot return type guard kinds enforced before returning from the current function.
def xa_air_l_st_retguards(st):
    return st[4][14]

# Read the target block label for self-tail-call jumps (`entry` or `body_0` after parameter guards); slot 15's head is
# `(label . self1-plan)` while a guard-bypass plan is installed (see `xa-air-l-s1-plan`).
def xa_air_l_st_selftgt(st):
    x = head(st[4][15])
    if pairp(x):
        return head(x)
    else:
        return x

# Read the current function's self-tail guard-bypass plan (`xa-air-l-s1-plan`), or nil.
def xa_air_l_st_self1(st):
    x = head(st[4][15])
    if pairp(x):
        return tail(x)
    else:
        return None

# Install or replace the current function's self-tail guard-bypass plan.
def xa_air_l_st_set_self1(st, plan):
    return xa_air_l_st_with_cold(st, vec_set(st[4], 15, cons(cons(xa_air_l_st_selftgt(st), plan), xa_air_l_st_pguards(st))))

# Read the per-parameter scalar guard kinds re-enforced on self-tail-call back-edges, or nil when none exist.
def xa_air_l_st_pguards(st):
    return tail(st[4][15])

# Read whether closures in this module are statically verified pure (omitting `dyn` caps on calls).
def xa_air_l_st_pureclop(st):
    return st[4][16]

# Read whether the function currently being lowered is the synthetic top-level entry function.
def xa_air_l_st_ismainp(st):
    return st[4][17]

# Read the next sequential counter for naming lifted `lambda` functions.
def xa_air_l_st_lamid(st):
    return st[4][18]

# Read the reversed list of lifted `lambda` AIR functions accumulated across the module.
def xa_air_l_st_lifted(st):
    return st[4][19]

# Read the set of variable names assigned via `__xa_setq` anywhere in the current function.
def xa_air_l_st_setqnames(st):
    return st[4][20]

# Read the ordered list of active mutable-variable keys threaded as implicit SSA block parameters.
def xa_air_l_st_mutkeys(st):
    return st[4][21]

# Read the map from active mutable-variable keys to their current SSA value names.
def xa_air_l_st_mutvals(st):
    return st[4][22]

# Read the next disambiguating ID counter for unique mutable-variable keys (`name@id`).
def xa_air_l_st_mutid(st):
    return st[4][23]

# Read the enclosing top-level function name used to namespace lifted lambda symbols.
def xa_air_l_st_rootfn(st):
    return st[4][24]

# Read the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`, or nil.
def xa_air_l_st_fbip(st):
    return st[4][25]

# Rebuild the hot 5-slot lowering state vector with a replacement cold state vector.
def xa_air_l_st_with_cold(st, ncold):
    return [st[0], st[1], st[2], st[3], ncold]

# Reset per-function lowering state (blocks, counters, caps, mutables) while preserving module-wide data
# and lifted lambdas.
def xa_air_l_st_reset_fn(st, fname, arity, retcnt, used, fn_caps, ret_guards, self_tgt, pguards):
    c = st[4]
    return [
        0,
        None,
        None,
        None,
        [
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
            {},
            0,
            c[24],
            None,
            None
        ]
    ]

# Replace the currently open basic block header and instruction list in the lowering state.
def xa_air_l_st_set_blk(st, bname, bparams, binsts, battrs):
    hdr = (
        None
        if ((bname is None) and (bparams is None) and (battrs is None))
        else [bname, bparams, battrs]
    )
    return [st[0], binsts, hdr, st[3], st[4]]

# Prepend a closed raw block to the function's finished block list and clear the open block.
def xa_air_l_st_add_fblk(st, fblk):
    return [st[0], None, None, cons(fblk, st[3]), st[4]]

# Update both the next SSA value counter and the reserved-names map.
def xa_air_l_st_set_vid(st, vid, used):
    c = st[4]
    return [
        vid,
        st[1],
        st[2],
        st[3],
        [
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

# Advance the hot SSA value counter without reallocating the cold state vector.
def xa_air_l_st_set_vid_only(st, vid):
    return [vid, st[1], st[2], st[3], st[4]]

# Atomically advance the SSA value counter and prepend an emitted instruction to the open block.
def xa_air_l_st_set_vid_inst(st, vid, ins):
    return [vid, cons(xa_air_l_dbg_ins(st, ins), st[1]), st[2], st[3], st[4]]

# Prepend an instruction onto the currently open basic block's reversed instruction list.
def xa_air_l_st_push_inst(st, ins):
    return [st[0], cons(xa_air_l_dbg_ins(st, ins), st[1]), st[2], st[3], st[4]]

# The `-g` debug slot (`#(current-src keymap)`), nil in an ordinary build.
def xa_air_l_st_dbg(st):
    return st[4][26]

# Replace the `-g` debug slot.
def xa_air_l_st_set_dbg(st, d):
    return xa_air_l_st_with_cold(st, vec_set(st[4], 26, d))

# Instruction `ins` stamped with the current `-g` source position (`ins` itself in an ordinary build).
def xa_air_l_dbg_ins(st, ins):
    d = st[4][26]
    if (d is None):
        return ins
    else:
        return xa_dws_l_stamp(ins, d)

# Update the next basic-block ID counter in the cold lowering state.
def xa_air_l_st_set_bid(st, bid):
    c = st[4]
    return xa_air_l_st_with_cold(st, vec_set(c, 7, bid))

# Update the module interned-data lookup table, reversed entry list, and next data ID counter.
def xa_air_l_st_set_data(st, data_tbl, data_rev, data_id):
    c = st[4]
    return xa_air_l_st_with_cold(st, [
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

# Mark the current function as having a self-tail-call back-edge so its target block gets `loop-header`.
def xa_air_l_st_set_loophdr(st):
    c = st[4]
    return xa_air_l_st_with_cold(st, vec_set(c, 9, True))

# Update the active `with-arena` nesting depth in the lowering state.
def xa_air_l_st_set_adepth(st, ad):
    c = st[4]
    return xa_air_l_st_with_cold(st, vec_set(c, 10, ad))

# Replace the active lexical `catch-return` handler stack in the lowering state.
def xa_air_l_st_set_cstack(st, cs):
    c = st[4]
    return xa_air_l_st_with_cold(st, vec_set(c, 11, cs))

# Bitwise-OR a required capability bitmask into the current function's observed capability set.
def xa_air_l_st_add_cap(st, cap_bit):
    c = st[4]
    if al_num_eq((c[12] & cap_bit), cap_bit):
        return st
    else:
        return xa_air_l_st_with_cold(st, vec_set(c, 12, (c[12] | cap_bit)))

# Configure per-function lowering options: immutable module-wide pure-closure mode, entry-function flag, `setq` set,
# and root function name.
def xa_air_l_st_set_opts(st, pure_clo_p, is_main_p, setq_names, root_fn):
    c = st[4]
    return xa_air_l_st_with_cold(st, [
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

# Set the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`.
def xa_air_l_st_set_fbip(st, fbip_vars):
    c = st[4]
    return xa_air_l_st_with_cold(st, vec_set(c, 25, fbip_vars))

# Update the SSA mutable-variable threading state (key order, key-to-SSA map, and key counter).
def xa_air_l_st_set_mut(st, mut_keys, mut_vals, mut_id):
    c = st[4]
    return xa_air_l_st_with_cold(st, [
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

# Update module-wide function signatures, lambda counter, and lifted lambda list.
def xa_air_l_st_set_lam(st, fn_sigs, lam_id, lifted_fns):
    c = st[4]
    return xa_air_l_st_with_cold(st, [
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

# Construct a fresh per-function lowering state for a lifted `lambda` while sharing module data and
# lambda counters.
def xa_air_l_st_mk_lam(st, lam_name, arity, retcnt, fn_sigs0, rguards, self_tgt, pguards, nlam_id, sq, root0, used0):
    c = st[4]
    return [
        0,
        None,
        None,
        None,
        [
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
            {},
            0,
            root0,
            None,
            c[26]
        ]
    ]

# Restore the enclosing function's lowering state after compiling a lambda, merging back data,
# signatures, and lifted lambdas.
def xa_air_l_st_restore_lam(st, st_end, fn_sigs1, nlifted):
    c = st[4]
    return xa_air_l_st_with_cold(st, [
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

# Zero-allocation decimal string for SSA indices 64..127 (binary dispatch into static RO-data).
# local
def xa_air_l_num_str_hi(vid: int) -> str:
    if (vid < 96):
        if (vid < 80):
            if (vid < 72):
                __xar_case_k = vid
                if al_equal(__xar_case_k, 64):
                    return "64"
                elif al_equal(__xar_case_k, 65):
                    return "65"
                elif al_equal(__xar_case_k, 66):
                    return "66"
                elif al_equal(__xar_case_k, 67):
                    return "67"
                elif al_equal(__xar_case_k, 68):
                    return "68"
                elif al_equal(__xar_case_k, 69):
                    return "69"
                elif al_equal(__xar_case_k, 70):
                    return "70"
                else:
                    return "71"
            else:
                __xar_case_k = vid
                if al_equal(__xar_case_k, 72):
                    return "72"
                elif al_equal(__xar_case_k, 73):
                    return "73"
                elif al_equal(__xar_case_k, 74):
                    return "74"
                elif al_equal(__xar_case_k, 75):
                    return "75"
                elif al_equal(__xar_case_k, 76):
                    return "76"
                elif al_equal(__xar_case_k, 77):
                    return "77"
                elif al_equal(__xar_case_k, 78):
                    return "78"
                else:
                    return "79"
        elif (vid < 88):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 80):
                return "80"
            elif al_equal(__xar_case_k, 81):
                return "81"
            elif al_equal(__xar_case_k, 82):
                return "82"
            elif al_equal(__xar_case_k, 83):
                return "83"
            elif al_equal(__xar_case_k, 84):
                return "84"
            elif al_equal(__xar_case_k, 85):
                return "85"
            elif al_equal(__xar_case_k, 86):
                return "86"
            else:
                return "87"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 88):
                return "88"
            elif al_equal(__xar_case_k, 89):
                return "89"
            elif al_equal(__xar_case_k, 90):
                return "90"
            elif al_equal(__xar_case_k, 91):
                return "91"
            elif al_equal(__xar_case_k, 92):
                return "92"
            elif al_equal(__xar_case_k, 93):
                return "93"
            elif al_equal(__xar_case_k, 94):
                return "94"
            else:
                return "95"
    elif (vid < 112):
        if (vid < 104):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 96):
                return "96"
            elif al_equal(__xar_case_k, 97):
                return "97"
            elif al_equal(__xar_case_k, 98):
                return "98"
            elif al_equal(__xar_case_k, 99):
                return "99"
            elif al_equal(__xar_case_k, 100):
                return "100"
            elif al_equal(__xar_case_k, 101):
                return "101"
            elif al_equal(__xar_case_k, 102):
                return "102"
            else:
                return "103"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 104):
                return "104"
            elif al_equal(__xar_case_k, 105):
                return "105"
            elif al_equal(__xar_case_k, 106):
                return "106"
            elif al_equal(__xar_case_k, 107):
                return "107"
            elif al_equal(__xar_case_k, 108):
                return "108"
            elif al_equal(__xar_case_k, 109):
                return "109"
            elif al_equal(__xar_case_k, 110):
                return "110"
            else:
                return "111"
    elif (vid < 120):
        __xar_case_k = vid
        if al_equal(__xar_case_k, 112):
            return "112"
        elif al_equal(__xar_case_k, 113):
            return "113"
        elif al_equal(__xar_case_k, 114):
            return "114"
        elif al_equal(__xar_case_k, 115):
            return "115"
        elif al_equal(__xar_case_k, 116):
            return "116"
        elif al_equal(__xar_case_k, 117):
            return "117"
        elif al_equal(__xar_case_k, 118):
            return "118"
        else:
            return "119"
    else:
        __xar_case_k = vid
        if al_equal(__xar_case_k, 120):
            return "120"
        elif al_equal(__xar_case_k, 121):
            return "121"
        elif al_equal(__xar_case_k, 122):
            return "122"
        elif al_equal(__xar_case_k, 123):
            return "123"
        elif al_equal(__xar_case_k, 124):
            return "124"
        elif al_equal(__xar_case_k, 125):
            return "125"
        elif al_equal(__xar_case_k, 126):
            return "126"
        else:
            return "127"

# Zero-allocation decimal string for small SSA indices 0..127 (binary dispatch into static RO-data), else `number-to-string`.
# local
def xa_air_l_num_str(vid: int) -> str:
    if ((vid < 0) or (vid >= 128)):
        return number_to_string(vid)
    elif (vid >= 64):
        return xa_air_l_num_str_hi(vid)
    elif (vid < 32):
        if (vid < 16):
            if (vid < 8):
                __xar_case_k = vid
                if al_equal(__xar_case_k, 0):
                    return "0"
                elif al_equal(__xar_case_k, 1):
                    return "1"
                elif al_equal(__xar_case_k, 2):
                    return "2"
                elif al_equal(__xar_case_k, 3):
                    return "3"
                elif al_equal(__xar_case_k, 4):
                    return "4"
                elif al_equal(__xar_case_k, 5):
                    return "5"
                elif al_equal(__xar_case_k, 6):
                    return "6"
                else:
                    return "7"
            else:
                __xar_case_k = vid
                if al_equal(__xar_case_k, 8):
                    return "8"
                elif al_equal(__xar_case_k, 9):
                    return "9"
                elif al_equal(__xar_case_k, 10):
                    return "10"
                elif al_equal(__xar_case_k, 11):
                    return "11"
                elif al_equal(__xar_case_k, 12):
                    return "12"
                elif al_equal(__xar_case_k, 13):
                    return "13"
                elif al_equal(__xar_case_k, 14):
                    return "14"
                else:
                    return "15"
        elif (vid < 24):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 16):
                return "16"
            elif al_equal(__xar_case_k, 17):
                return "17"
            elif al_equal(__xar_case_k, 18):
                return "18"
            elif al_equal(__xar_case_k, 19):
                return "19"
            elif al_equal(__xar_case_k, 20):
                return "20"
            elif al_equal(__xar_case_k, 21):
                return "21"
            elif al_equal(__xar_case_k, 22):
                return "22"
            else:
                return "23"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 24):
                return "24"
            elif al_equal(__xar_case_k, 25):
                return "25"
            elif al_equal(__xar_case_k, 26):
                return "26"
            elif al_equal(__xar_case_k, 27):
                return "27"
            elif al_equal(__xar_case_k, 28):
                return "28"
            elif al_equal(__xar_case_k, 29):
                return "29"
            elif al_equal(__xar_case_k, 30):
                return "30"
            else:
                return "31"
    elif (vid < 48):
        if (vid < 40):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 32):
                return "32"
            elif al_equal(__xar_case_k, 33):
                return "33"
            elif al_equal(__xar_case_k, 34):
                return "34"
            elif al_equal(__xar_case_k, 35):
                return "35"
            elif al_equal(__xar_case_k, 36):
                return "36"
            elif al_equal(__xar_case_k, 37):
                return "37"
            elif al_equal(__xar_case_k, 38):
                return "38"
            else:
                return "39"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 40):
                return "40"
            elif al_equal(__xar_case_k, 41):
                return "41"
            elif al_equal(__xar_case_k, 42):
                return "42"
            elif al_equal(__xar_case_k, 43):
                return "43"
            elif al_equal(__xar_case_k, 44):
                return "44"
            elif al_equal(__xar_case_k, 45):
                return "45"
            elif al_equal(__xar_case_k, 46):
                return "46"
            else:
                return "47"
    elif (vid < 56):
        __xar_case_k = vid
        if al_equal(__xar_case_k, 48):
            return "48"
        elif al_equal(__xar_case_k, 49):
            return "49"
        elif al_equal(__xar_case_k, 50):
            return "50"
        elif al_equal(__xar_case_k, 51):
            return "51"
        elif al_equal(__xar_case_k, 52):
            return "52"
        elif al_equal(__xar_case_k, 53):
            return "53"
        elif al_equal(__xar_case_k, 54):
            return "54"
        else:
            return "55"
    else:
        __xar_case_k = vid
        if al_equal(__xar_case_k, 56):
            return "56"
        elif al_equal(__xar_case_k, 57):
            return "57"
        elif al_equal(__xar_case_k, 58):
            return "58"
        elif al_equal(__xar_case_k, 59):
            return "59"
        elif al_equal(__xar_case_k, 60):
            return "60"
        elif al_equal(__xar_case_k, 61):
            return "61"
        elif al_equal(__xar_case_k, 62):
            return "62"
        else:
            return "63"

# Scan forward from the value counter until finding a prefixed SSA name absent from the reserved set.
def xa_air_l_fresh_val_loop(pfx, vid, used):
    cand = (pfx + xa_air_l_num_str(vid))
    if ((used is None) or (al_bool((cand in used)) is None)):
        return cons(cand, al_wrap((vid + 1)))
    else:
        return xa_air_l_fresh_val_loop(pfx, al_wrap((vid + 1)), used)

# Allocate a single fresh SSA variable name and advance the lowering state's value counter.
def xa_air_l_fresh_val(pfx, st):
    r = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st))
    return cons(head(r), xa_air_l_st_set_vid_only(st, tail(r)))

# Allocate a sequence of fresh SSA variable names for multi-value destinations or block parameters.
def xa_air_l_fresh_vals_loop(pfx, n, st, acc):
    if (n <= 0):
        return cons(reverse(acc), st)
    else:
        vr = xa_air_l_fresh_val(pfx, st)
        return xa_air_l_fresh_vals_loop(pfx, al_wrap((n - 1)), tail(vr), cons(head(vr), acc))

# Allocate a fresh basic-block label and advance the lowering state's block counter.
def xa_air_l_fresh_blk(pfx, st):
    bid = xa_air_l_st_bid(st)
    nm = (pfx + number_to_string(bid))
    st1 = xa_air_l_st_set_bid(st, al_wrap((bid + 1)))
    return cons(nm, st1)

# Deduplicate a constant payload into module data, returning an existing label on hit or allocating a new entry.
def xa_air_l_intern_data(pfx, kind, key, payload, st):
    tbl = xa_air_l_st_datatbl(st)
    lbl0 = tbl.get(key)
    if (not (lbl0 is None)):
        return cons(lbl0, st)
    else:
        did = xa_air_l_st_dataid(st)
        lbl = (pfx + number_to_string(did))
        ntbl = map_put(tbl, key, lbl)
        ndata = cons([lbl, kind, payload], xa_air_l_st_datarev(st))
        st1 = xa_air_l_st_set_data(st, ntbl, ndata, al_wrap((did + 1)))
        return cons(lbl, st1)

# Push vector elements `i..n-1` onto the bounded-size traversal stack `stk` tail-recursively.
def xa_air_l_small_vec_push(v, i, n, stk):
    if (i >= n):
        return stk
    else:
        return xa_air_l_small_vec_push(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), stk))

# Tail-recursively check whether an S-expression datum (pairs and vectors) contains at most `rem` nodes.
def xa_air_l_small_sexp_p(cur, stk, rem):
    if (rem <= 0):
        return None
    elif pairp(cur):
        return xa_air_l_small_sexp_p(head(cur), cons(tail(cur), stk), al_wrap((rem - 1)))
    elif vecp(cur):
        n = al_len(cur)
        if (n >= rem):
            return None
        elif al_num_eq(n, 0):
            if (stk is None):
                return True
            else:
                return xa_air_l_small_sexp_p(head(stk), tail(stk), al_wrap((rem - 1)))
        else:
            return xa_air_l_small_sexp_p(cur[0], xa_air_l_small_vec_push(cur, 1, n, stk), al_wrap((rem - 1)))
    elif (stk is None):
        return True
    else:
        return xa_air_l_small_sexp_p(head(stk), tail(stk), al_wrap((rem - 1)))

# Encode a capability bitmask into AIR `cap` or `caps` instruction attributes (collapsing mask 6 to `fs`).
def xa_air_l_caps_attrs(mask):
    if al_num_eq(mask, 0):
        return None
    elif al_num_eq(mask, 6):
        return [["cap", "fs"]]
    else:
        names = xa_air_cap_names(mask)
        if (pairp(names) and (tail(names) is None)):
            return [["cap", head(names)]]
        else:
            return [["caps", mask]]

# Open a new basic block with empty instructions, explicit parameters, and attributes.
def xa_air_l_open_blk(bname, bparams, battrs, st):
    return xa_air_l_st_set_blk(st, bname, bparams, None, battrs)

# Append a constructed AIR instruction to the currently open basic block.
def xa_air_l_emit_inst(ins, st):
    return xa_air_l_st_push_inst(st, ins)

# Finalize the open basic block with a terminator, reversing its instructions into program order.
def xa_air_l_close_blk(term, st):
    d = xa_air_l_st_dbg(st)
    fblk = [
        xa_air_l_st_bname(st),
        xa_air_l_st_bparams(st),
        reverse(xa_air_l_st_binsts(st)),
        (term if (d is None) else xa_dws_l_stamp_term(term, d)),
        xa_air_l_st_battrs(st)
    ]
    return xa_air_l_st_add_fblk(st, fblk)

# Emit a single-result AIR instruction with a fresh SSA destination and no attributes.
def xa_air_l_emit1(pfx, ty, op, args, st):
    vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st))
    vn = head(vr)
    ins = xa_air_mk_inst([[vn, ty]], op, args, None, None, None)
    return cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))

# Emit a single-result AIR instruction with a fresh SSA destination and explicit attributes.
def xa_air_l_emit1_attrs(pfx, ty, op, args, attrs, st):
    vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st))
    vn = head(vr)
    ins = xa_air_mk_inst([[vn, ty]], op, args, None, None, attrs)
    return cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))

# Like xa-air-l-emit1, attaching `facts` to the single destination (e.g. a callee's enforced return kind).
def xa_air_l_emit1_facts(pfx, ty, op, args, facts, st):
    vr = xa_air_l_fresh_val_loop(pfx, xa_air_l_st_vid(st), xa_air_l_st_used(st))
    vn = head(vr)
    ins = xa_air_mk_inst([[vn, ty]], op, args, facts, None, None)
    return cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))

# Convert SSA variable names into `(name "val")` instruction destination descriptors.
def xa_air_l_mk_dst_specs(vns, acc):
    if (vns is None):
        return reverse(acc)
    else:
        return xa_air_l_mk_dst_specs(tail(vns), cons([head(vns), "val"], acc))

# Emit a multi-value AIR instruction producing multiple fresh `val` SSA destinations.
def xa_air_l_emit_mv(pfx, n, op, args, attrs, st):
    vr = xa_air_l_fresh_vals_loop(pfx, n, st, None)
    vns = head(vr)
    st1 = tail(vr)
    dsts = xa_air_l_mk_dst_specs(vns, None)
    ins = xa_air_mk_inst(dsts, op, args, None, None, attrs)
    return cons(vns, xa_air_l_emit_inst(ins, st1))

# Emit a zero-result side-effecting AIR instruction (e.g. region enter/exit or store).
def xa_air_l_emit_0(op, args, st):
    return xa_air_l_emit_inst(xa_air_mk_inst(None, op, args, None, None, None), st)

# Intern a string literal in module data and emit an `h.const` referencing its label with `(kind string)` fact and
# `(attr slen N)`, its byte length, which constant-table bounds-check folding (xa-air-opt-kb-fn) reads.
def xa_air_l_emit_str_const(s, st):
    dr = xa_air_l_intern_data("str_", "string", ("S:" + s), s, st)
    vr = xa_air_l_fresh_val_loop("v", xa_air_l_st_vid(tail(dr)), xa_air_l_st_used(tail(dr)))
    ins = xa_air_mk_inst(
        [[head(vr), "val"]],
        "h.const",
        [[sym("imm-data"), head(dr)]],
        [["kind", "string"]],
        None,
        [["slen", al_len(s)]]
    )
    return cons(head(vr), xa_air_l_st_set_vid_inst(tail(dr), tail(vr), ins))

# Emit an `h.const` producing the immediate `nil` value.
def xa_air_l_emit_nil(st):
    return xa_air_l_emit1("v", "val", "h.const", [[sym("imm-nil")]], st)

# Emit an `h.const` producing the immediate `t` value.
def xa_air_l_emit_t(st):
    return xa_air_l_emit1("v", "val", "h.const", [[sym("imm-t")]], st)

# Emit an immediate `h.const` for 61-bit fixnums, or intern wider integers as `bigint` module data.
def xa_air_l_emit_int(n, st):
    if al_truthy(xa_air_l_fixnum_fits(n)):
        r = xa_air_l_emit1("v", "val", "h.const", [[sym("imm-i"), n]], st)
        return cons(head(r), xa_vlin_sv_put_ci(head(r), n, tail(r)))
    else:
        dr = xa_air_l_intern_data("bi_", "bigint", ("B:" + number_to_string(n)), n, st)
        return xa_air_l_emit1_facts("v", "val", "h.const", [[sym("imm-data"), head(dr)]], [["kind", "bigint"]], tail(dr))

# Intern an `f64` constant in module data and emit an `h.const` referencing its label. No `(kind f64)` fact is
# attached: a speculative fixed-offset load inside a branch the optimizer has not yet proven dead would then be
# bounds-checked against the `f64` header window and rejected by `xa-air-verify-mod`.
def xa_air_l_emit_f64(f, st):
    dr = xa_air_l_intern_data("f64_", "f64", ("F:" + f64_to_str(f)), f, st)
    return xa_air_l_emit1("v", "val", "h.const", [[sym("imm-data"), head(dr)]], tail(dr))

# True when element x is a list headed by the reader's `__xa_vec_lit` vector-literal marker.
def xa_air_l_vec_lit_head_p(x) -> bool:
    return ((xa_air_l_sym_eq(head(x), "__xa_vec_lit") if symbolp(head(x)) else None) if pairp(x) else None)

# Push every car of list spine x, then a non-nil improper tail (or embedded `__xa_vec_lit` tail), onto the element worklist.
def xa_air_l_ml_spine_push(x, work):
    if al_truthy(xa_air_l_vec_lit_head_p(x)):
        return cons(x, work)
    elif pairp(x):
        return xa_air_l_ml_spine_push(tail(x), cons(head(x), work))
    elif (x is None):
        return work
    else:
        return cons(x, work)

# Push the elements of vector v from index i onto acc (the result is the element list reversed).
def xa_air_l_ml_vec_rev(v, i: int, acc):
    if (i >= al_len(v)):
        return acc
    else:
        return xa_air_l_ml_vec_rev(v, al_wrap((i + 1)), cons(al_vec_ref(v, i), acc))

# Scan a worklist of element-position values for a `(__xa_vec_lit ...)` form inside pairs or vectors.
def xa_air_l_has_vec_lit_loop(work) -> bool:
    if (work is None):
        return None
    else:
        x = head(work)
        if al_truthy(xa_air_l_vec_lit_head_p(x)):
            return True
        elif pairp(x):
            return xa_air_l_has_vec_lit_loop(xa_air_l_ml_spine_push(x, tail(work)))
        elif vecp(x):
            return xa_air_l_has_vec_lit_loop(xa_air_l_ml_vec_rev(x, 0, tail(work)))
        else:
            return xa_air_l_has_vec_lit_loop(tail(work))

# Turn reversed elements into `(v e)` conversion items in source order ahead of work.
def xa_air_l_ml_push_rev(rev, work):
    if (rev is None):
        return work
    else:
        return xa_air_l_ml_push_rev(tail(rev), cons([sym("v"), head(rev)], work))

# Pop n converted values from vals onto acc (restoring source order); returns (acc . remaining-vals).
def xa_air_l_ml_pop(n: int, vals, acc):
    if (n <= 0):
        return cons(acc, vals)
    else:
        return xa_air_l_ml_pop(al_wrap((n - 1)), tail(vals), cons(head(vals), acc))

# Walk list spine x collecting its cars reversed and their count (stopping before embedded proper `__xa_vec_lit` tails); returns (rev-cars n tail).
def xa_air_l_ml_spine(x, rev, n: int):
    if (pairp(x) and
        (not ((n > 0) and al_truthy(xa_air_l_vec_lit_head_p(x)) and al_truthy(xa_air_proper_list_p(x))))):
        return xa_air_l_ml_spine(tail(x), cons(head(x), rev), al_wrap((n + 1)))
    else:
        return [rev, n, x]

# Iterative post-order rebuild: `(v x)` converts an element, `(w n)` pops n values into a vector and
# `(l n tail?)` pops n cars (after the converted improper tail when tail? is set) into a list.
def xa_air_l_ml_loop(work, vals):
    if (work is None):
        return head(vals)
    else:
        it = head(work)
        rest = tail(work)
        tag = head(it)
        if al_eq(tag, sym("v")):
            x = nth(1, it)
            if (al_truthy(xa_air_l_vec_lit_head_p(x)) and al_truthy(xa_air_proper_list_p(x))):
                return xa_air_l_ml_loop(xa_air_l_ml_push_rev(reverse(tail(x)), cons([sym("w"), xa_list_len(tail(x))], rest)), vals)
            elif pairp(x):
                sp = xa_air_l_ml_spine(x, None, 0)
                tl = nth(2, sp)
                has_tl = al_bool((not (tl is None)))
                rev = (cons(tl, head(sp)) if al_truthy(has_tl) else head(sp))
                return xa_air_l_ml_loop(xa_air_l_ml_push_rev(rev, cons([sym("l"), nth(1, sp), has_tl], rest)), vals)
            elif vecp(x):
                return xa_air_l_ml_loop(xa_air_l_ml_push_rev(xa_air_l_ml_vec_rev(x, 0, None), cons([sym("w"), al_len(x)], rest)), vals)
            else:
                return xa_air_l_ml_loop(rest, cons(x, vals))
        elif al_eq(tag, sym("w")):
            pr = xa_air_l_ml_pop(nth(1, it), vals, None)
            return xa_air_l_ml_loop(rest, cons(xa_air_list_to_vec(head(pr)), tail(pr)))
        else:
            has_tl = nth(2, it)
            tl = (head(vals) if al_truthy(has_tl) else None)
            vals1 = (tail(vals) if al_truthy(has_tl) else vals)
            pr = xa_air_l_ml_pop(nth(1, it), vals1, tl)
            return xa_air_l_ml_loop(rest, cons(head(pr), tail(pr)))

# Materialize every nested `(__xa_vec_lit ...)` form of quoted or vector literal data into a real vector (improper
# pairs preserved) so module data, `--emit-air` text and alien-air-eval agree with native code; marker-free data is
# returned unchanged.
def xa_air_l_materialize_vec_lits(x):
    if al_truthy(xa_air_l_has_vec_lit_loop([x])):
        return xa_air_l_ml_loop([[sym("v"), x]], None)
    else:
        return x

# Emit a quoted cons-list constant keyed by source datum identity `src` (distinct source literals never alias under
# `eq`, while copies sharing one source datum share its label). No `(kind pair)` fact is attached: speculative tag-5
# header reads (`rt_b_at`, `vecp`) inside a branch the optimizer has not yet proven dead would then be bounds-checked
# against the pair window `[-1..15]` and rejected by `xa-air-verify-mod`.
def xa_air_l_emit_pair_data_src(src, p0, st):
    p = xa_air_l_materialize_vec_lits(p0)
    dr = xa_air_l_ident_data("pair_", "pair", src, p, st)
    return xa_air_l_emit1("v", "val", "h.const", [[sym("imm-data"), head(dr)]], tail(dr))

# Emit a constant vector literal keyed by source datum identity `src` (distinct source literals never alias under
# `eq`, while copies sharing one source datum share its label) with `(kind vec)` fact.
def xa_air_l_emit_vec_data_src(src, v0, st):
    v = xa_air_l_materialize_vec_lits(v0)
    dr = xa_air_l_ident_data("vec_", "vec", src, v, st)
    r = xa_air_l_emit1_facts("v", "val", "h.const", [[sym("imm-data"), head(dr)]], [["kind", "vec"]], tail(dr))
    return cons(head(r), xa_vlin_sv_put_vs(head(r), 104, al_len(v), tail(r)))

# Emit a constant vector literal keyed by `v0`'s own object identity.
def xa_air_l_emit_vec_data(v0, st):
    return xa_air_l_emit_vec_data_src(v0, v0, st)

# Emit an `h.const` producing an immediate symbol value.
def xa_air_l_emit_sym(s, st):
    return xa_air_l_emit1("v", "val", "h.const", [[sym("imm-sym"), s]], st)

# Materialize a `b1` condition into a boxed Lisp boolean (`t` or `nil`) using a branch diamond and join block.
def xa_air_l_b1_to_val(cvar, st):
    brt = xa_air_l_fresh_blk("bt_", st)
    bt = head(brt)
    brf = xa_air_l_fresh_blk("bf_", tail(brt))
    bf = head(brf)
    brj = xa_air_l_fresh_blk("bj_", tail(brf))
    bj = head(brj)
    vr = xa_air_l_fresh_val("b_", tail(brj))
    rnm = head(vr)
    st1 = tail(vr)
    term = xa_air_mk_term(
        "br",
        [[sym("var"), cvar], [sym("blk-ref"), bt, None], [sym("blk-ref"), bf, None]],
        None,
        None
    )
    st2 = xa_air_l_close_blk(term, st1)
    st3 = xa_air_l_open_blk(bt, None, None, st2)
    rt = xa_air_l_emit_t(st3)
    st4 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), bj, [[sym("var"), head(rt)]]]], None, None), tail(rt))
    st5 = xa_air_l_open_blk(bf, None, None, st4)
    rf = xa_air_l_emit_nil(st5)
    __th_1 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), bj, [[sym("var"), head(rf)]]]], None, None), tail(rf))
    __th_2 = xa_air_l_open_blk(bj, [[rnm, "val", None]], None, __th_1)
    return cons(rnm, __th_2)

# Normalize a list of SSA values to a target arity by truncating or padding trailing slots with `nil`.
def xa_air_l_pad_vals_loop(vns, target_n, st, acc):
    if (target_n <= 0):
        return cons(reverse(acc), st)
    elif pairp(vns):
        return xa_air_l_pad_vals_loop(tail(vns), al_wrap((target_n - 1)), st, cons(head(vns), acc))
    else:
        nr = xa_air_l_emit_nil(st)
        return xa_air_l_pad_vals_loop(None, al_wrap((target_n - 1)), tail(nr), cons(head(nr), acc))

# Map a canonical lowercase type annotation name (e.g. `i64`, `str`, `fn`) to its AIR runtime guard kind.
def xa_air_l_guard_kind_sym(s):
    low = string_downcase(s)
    if (al_equal(low, "i64") or al_equal(low, "fixnum") or al_equal(low, "fix")):
        return "fix"
    elif (al_equal(low, "int") or al_equal(low, "integer")):
        return "int"
    elif (al_equal(low, "num") or al_equal(low, "number")):
        return "number"
    elif (al_equal(low, "str") or al_equal(low, "string")):
        return "string"
    elif (al_equal(low, "sym") or al_equal(low, "symbol")):
        return "symbol"
    elif (al_equal(low, "vec") or al_equal(low, "vector")):
        return "vec"
    elif al_equal(low, "map"):
        return "map"
    elif al_equal(low, "pair"):
        return "pair"
    elif al_equal(low, "list"):
        return "list"
    elif (al_equal(low, "f64") or al_equal(low, "float")):
        return "f64"
    elif al_equal(low, "pid"):
        return "pid"
    elif al_equal(low, "slice"):
        return "slice"
    elif al_equal(low, "strbuf"):
        return "strbuf"
    elif (al_equal(low, "ext-bytes") or al_equal(low, "mut-bytes")):
        return low
    elif (al_equal(low, "closure") or al_equal(low, "fn") or al_equal(low, "function")):
        return "closure"
    elif (al_equal(low, "f64-vec") or
        al_equal(low, "i64-vec") or
        al_equal(low, "f32-vec") or
        al_equal(low, "i32-vec") or
        al_equal(low, "u8-vec") or
        al_equal(low, "bigint") or
        al_equal(low, "future") or
        al_equal(low, "cell") or
        al_equal(low, "hnode") or
        al_equal(low, "raw-f64-struct") or
        al_equal(low, "raw-i64-struct")):
        return low
    else:
        return None

# Extract an AIR guard kind from a parameter or return type annotation (stripping leading `!` and
# handling compound heads).
def xa_air_l_guard_kind(typ):
    if symbolp(typ):
        s = symbol_to_string(typ)
        if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
            return xa_air_l_guard_kind_sym(al_sub(s, 1, al_len(s)))
        else:
            return xa_air_l_guard_kind_sym(s)
    elif stringp(typ):
        return xa_air_l_guard_kind_sym(typ)
    elif (pairp(typ) and al_truthy(xa_air_proper_list_p(typ)) and symbolp(head(typ))):
        hs = string_downcase(symbol_to_string(head(typ)))
        if al_equal(hs, "pair"):
            return "pair"
        elif al_equal(hs, "list"):
            return "list"
        elif (al_equal(hs, "vec") or al_equal(hs, "vector") or al_equal(hs, "!vec")):
            return "vec"
        elif (al_equal(hs, "map") or al_equal(hs, "!map")):
            return "map"
        elif al_equal(hs, "future"):
            return "future"
        else:
            return None
    else:
        return None

# Check whether a parameter name can serve directly as an AIR SSA identifier without alpha-renaming.
def xa_air_l_valid_ssa_nm_p(nm):
    return (
        stringp(nm) and
        (
            al_bool((al_len(nm) > 0)) and
            (
                al_bool((not al_equal(nm, "t"))) and
                (
                    al_bool((not al_equal(nm, "nil"))) and
                    al_bool((not (xa_air_val_ident_str(string_to_symbol(nm)) is None)))
                )
            )
        )
    )

# Synthesize a collision-free `p_<raw>_<idx>` SSA identifier for a parameter whose source name is not
# valid in AIR.
def xa_air_l_fresh_param_name(raw_nm, idx, seen):
    cand = xa_cat4("p_", raw_nm, "_", number_to_string(idx))
    if (al_truthy(xa_air_l_valid_ssa_nm_p(cand)) and (xa_sb_has_p(cand, seen) is None)):
        return cons(cand, al_wrap((idx + 1)))
    else:
        return xa_air_l_fresh_param_name(raw_nm, al_wrap((idx + 1)), seen)

# Extract an Alien source variable name from a symbol (allowing the empty symbol `||`).
def xa_air_l_var_sym_str(x):
    if symbolp(x):
        return symbol_to_string(x)
    else:
        return None

# Parse a single untyped `x` or typed `(x Type)` parameter form into `(name . guard-kind)`.
def xa_air_l_parse_param(p):
    if symbolp(p):
        nm = xa_air_l_var_sym_str(p)
        if (nm is None):
            return xa_air_err("air-lower: invalid parameter name")
        else:
            return xa_air_ok(cons(nm, None))
    elif (pairp(p) and al_truthy(xa_air_proper_list_p(p)) and (xa_list_len(p) >= 2)):
        nm = xa_air_l_var_sym_str(head(p))
        if (nm is None):
            return xa_air_err("air-lower: invalid typed parameter name")
        else:
            return xa_air_ok(cons(nm, xa_air_l_guard_kind(nth(1, p))))
    else:
        return xa_air_err("air-lower: malformed parameter")

# Validate parameter forms in order, rejecting malformed entries and duplicate names.
def xa_air_l_parse_params_collect(ps, seen, raws_rev):
    if (ps is None):
        return xa_air_ok(cons(reverse(raws_rev), seen))
    else:
        pr = xa_air_l_parse_param(head(ps))
        if al_truthy(xa_air_err_p(pr)):
            return pr
        else:
            nm = head(tail(pr))
            gk = tail(tail(pr))
            if al_truthy(xa_sb_has_p(nm, seen)):
                return xa_air_err(("air-lower: duplicate parameter " + nm))
            else:
                return xa_air_l_parse_params_collect(tail(ps), xa_sb_put(nm, True, seen), cons(cons(nm, gk), raws_rev))

# Assign valid AIR SSA identifiers to parsed parameters while preserving their guard kinds and raw source names.
def xa_air_l_finalize_params_loop(raws, seen, idx, pacc, gacc, rnacc):
    if (raws is None):
        return [reverse(pacc), reverse(gacc), reverse(rnacc)]
    else:
        it = head(raws)
        raw_nm = head(it)
        gk = tail(it)
        if al_truthy(xa_air_l_valid_ssa_nm_p(raw_nm)):
            return xa_air_l_finalize_params_loop(tail(raws), seen, idx, cons([raw_nm, "val", None], pacc), cons(gk, gacc), cons(raw_nm, rnacc))
        else:
            fr = xa_air_l_fresh_param_name(raw_nm, idx, seen)
            ssa_nm = head(fr)
            return xa_air_l_finalize_params_loop(tail(raws), xa_sb_put(ssa_nm, True, seen), tail(fr), cons([ssa_nm, "val", None], pacc), cons(gk, gacc), cons(raw_nm, rnacc))

# Parse a parameter list into `(ssa-params guard-kinds raw-names)` ready for entry block construction.
def xa_air_l_parse_params_full(ps):
    cr = xa_air_l_parse_params_collect(ps, {}, None)
    if al_truthy(xa_air_err_p(cr)):
        return cr
    else:
        raws = head(tail(cr))
        seen = tail(tail(cr))
        return xa_air_ok(xa_air_l_finalize_params_loop(raws, seen, 0, None, None, None))

# Parse a parameter list and return only the `(ssa-params . guard-kinds)` projection.
def xa_air_l_parse_params_loop(ps, seen, acc, gacc):
    fr = xa_air_l_parse_params_full(ps)
    if al_truthy(xa_air_err_p(fr)):
        return fr
    else:
        return xa_air_ok(cons(nth(0, tail(fr)), nth(1, tail(fr))))

# Parse a single `!cap` symbol into its capability bitmask, rejecting removed `!pure` and unknown caps.
def xa_air_l_parse_one_cap(sym_2):
    if (not al_truthy(xa_air_l_bang_sym_p(sym_2))):
        return xa_air_err(("air-lower: invalid capability annotation " + str(sym_2)))
    else:
        raw = symbol_to_string(sym_2)
        low = string_downcase(al_sub(raw, 1, al_len(raw)))
        bit = xa_air_cap_bit(low)
        if al_equal(low, "pure"):
            return xa_air_err("air-lower: !pure is removed; functions are pure by default")
        elif al_num_eq(bit, 0):
            return xa_air_err(("air-lower: unknown capability " + raw))
        else:
            return xa_air_ok(bit)

# Combine a list of `!cap` capability symbols into a bitwise-OR capability mask.
def xa_air_l_parse_cap_list(xs, mask):
    if (xs is None):
        return xa_air_ok(mask)
    else:
        cr = xa_air_l_parse_one_cap(head(xs))
        if al_truthy(xa_air_err_p(cr)):
            return cr
        else:
            return xa_air_l_parse_cap_list(tail(xs), (mask | tail(cr)))

# Parse either a single `!cap` annotation or a non-empty list of capability annotations into a bitmask.
def xa_air_l_parse_caps(c0):
    if symbolp(c0):
        return xa_air_l_parse_one_cap(c0)
    elif (pairp(c0) and al_truthy(xa_air_proper_list_p(c0))):
        if (c0 is None):
            return xa_air_err("air-lower: empty capability list")
        else:
            return xa_air_l_parse_cap_list(c0, 0)
    else:
        return xa_air_err("air-lower: malformed capability spec")

# Drop leading `requires`, `ensures`, and `decreases` contract clauses before lowering a function body.
def xa_air_l_strip_contracts(body):
    if (pairp(body) and pairp(tail(body))):
        hn = xa_air_l_head_name(head(body))
        if (al_equal(hn, "requires") or al_equal(hn, "ensures") or al_equal(hn, "decreases")):
            return xa_air_l_strip_contracts(tail(body))
        else:
            return body
    else:
        return body

# Determine the declared return-value count from a return type (`(values ...)` arity or 1).
def xa_air_l_ret_count_from_type(rawret):
    if (pairp(rawret) and
        al_truthy(xa_air_proper_list_p(rawret)) and
        al_truthy(xa_air_l_sym_eq(head(rawret), "values"))):
        return xa_list_len(tail(rawret))
    else:
        return 1

# Map a list of `(values ...)` return types to guard kinds, returning nil when none require runtime checks.
def xa_air_l_ret_guards_list(ts, has_any, acc):
    if (ts is None):
        if al_truthy(has_any):
            return reverse(acc)
        else:
            return None
    else:
        gk = xa_air_l_guard_kind(head(ts))
        return xa_air_l_ret_guards_list(tail(ts), (has_any if al_truthy(has_any) else al_bool((not (gk is None)))), cons(gk, acc))

# Extract per-slot return guard kinds from a scalar or `(values ...)` return type annotation.
def xa_air_l_ret_guards_from_type(rawret):
    if (pairp(rawret) and
        al_truthy(xa_air_proper_list_p(rawret)) and
        al_truthy(xa_air_l_sym_eq(head(rawret), "values"))):
        return xa_air_l_ret_guards_list(tail(rawret), None, None)
    else:
        gk = xa_air_l_guard_kind(rawret)
        if (gk is None):
            return None
        else:
            return [gk]

# Parse a `let`/`let*` binding (`(x e)`, `((x T) e)`, or `(x !T e)`) into `(name rhs-expr)`.
def xa_air_l_let_bind_name(b):
    if (not pairp(b)):
        return None
    else:
        b1 = tail(b)
        if (not pairp(b1)):
            return None
        else:
            b2 = tail(b1)
            hd = head(b)
            if (b2 is None):
                if symbolp(hd):
                    return [symbol_to_string(hd), head(b1)]
                elif (pairp(hd) and symbolp(head(hd)) and al_truthy(xa_air_proper_list_p(tail(hd)))):
                    return [symbol_to_string(head(hd)), head(b1)]
                else:
                    return None
            elif (pairp(b2) and (tail(b2) is None) and symbolp(hd) and al_truthy(xa_air_l_bang_sym_p(head(b1)))):
                return [symbol_to_string(hd), head(b2)]
            else:
                return None

# Recognize special forms that are lowered structurally rather than called as ordinary functions or `->>` steps.
def xa_air_l_special_form_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "__xa_vec_lit") or
            (
                al_equal(hn, "__xa_uniq") or
                (
                    al_equal(hn, "__xa_while") or
                    (
                        al_equal(hn, "__xa_setq") or
                        (
                            al_equal(hn, "__xa_raw_f64_struct") or
                            (
                                al_equal(hn, "__xa_raw_f64_ref") or
                                (
                                    al_equal(hn, "__xa_raw_i64_struct") or
                                    (
                                        al_equal(hn, "__xa_raw_i64_ref") or
                                        (
                                            al_equal(hn, "__xa_plain_vec_p") or
                                            (
                                                al_equal(hn, "__xa_raw_f64_struct_p") or
                                                (
                                                    al_equal(hn, "__xa_raw_i64_struct_p") or
                                                    (
                                                        al_equal(hn, "__xa_lam_ret") or
                                                        (
                                                            al_equal(hn, "lambda") or
                                                            (
                                                                al_equal(hn, "->>") or
                                                                (
                                                                    al_equal(hn, "progn") or
                                                                    (
                                                                        al_equal(hn, "let") or
                                                                        (
                                                                            al_equal(hn, "let*") or
                                                                            (
                                                                                al_equal(hn, "if") or
                                                                                (
                                                                                    al_equal(hn, "cond") or
                                                                                    (
                                                                                        al_equal(hn, "case") or
                                                                                        (
                                                                                            al_equal(hn, "and") or
                                                                                            (
                                                                                                al_equal(hn, "or") or
                                                                                                (
                                                                                                    al_equal(hn, "values") or
                                                                                                    (
                                                                                                        al_equal(hn, "mv-let") or
                                                                                                        (
                                                                                                            al_equal(hn, "bind") or
                                                                                                            (
                                                                                                                al_equal(hn, "with-arena") or
                                                                                                                (
                                                                                                                    al_equal(hn, "catch-return") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "return-val") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "def") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "def-") or
                                                                                                                                (al_equal(hn, "defun") or (al_equal(hn, "defun-local") or al_equal(hn, "export")))
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Push every expression in a list onto the return-count analysis worklist with the same mode and environment.
def xa_air_l_push_all_mode(exprs, mode, env, in_catch, stk):
    if (exprs is None):
        return stk
    else:
        return xa_air_l_push_all_mode(tail(exprs), mode, env, in_catch, cons([mode, head(exprs), env, in_catch], stk))

# Push a sequential body onto the return-count worklist, analyzing only the tail form in `mode` (and
# non-tail forms when inside `catch-return`).
def xa_air_l_push_seq_mode(exprs, mode, env, in_catch, stk):
    if (exprs is None):
        return stk
    elif (tail(exprs) is None):
        return cons([mode, head(exprs), env, in_catch], stk)
    elif al_truthy(in_catch):
        return xa_air_l_push_seq_mode(tail(exprs), mode, env, in_catch, cons([sym("scan-ret"), head(exprs), env, True], stk))
    else:
        return xa_air_l_push_seq_mode(tail(exprs), mode, env, in_catch, stk)

# Add all names bound by a `let` binding list into a lexical shadowing set.
def xa_air_l_bind_let_names(bs, env):
    if (bs is None):
        return env
    else:
        bn = xa_air_l_let_bind_name(head(bs))
        if (bn is None):
            return xa_air_l_bind_let_names(tail(bs), env)
        else:
            return xa_air_l_bind_let_names(tail(bs), xa_sb_put(head(bn), True, env))

# Add a list of symbol names (e.g. `mv-let`/`bind` targets) into a lexical shadowing set.
def xa_air_l_bind_sym_names(vs, env):
    if (vs is None):
        return env
    else:
        nm = xa_air_l_var_sym_str(head(vs))
        if (nm is None):
            return xa_air_l_bind_sym_names(tail(vs), env)
        else:
            return xa_air_l_bind_sym_names(tail(vs), xa_sb_put(nm, True, env))

# Walk `let`/`let*` bindings for return-count inference, scanning RHS forms inside `catch-return` and
# updating sequential shadowing.
def xa_air_l_push_let_binds(bs, seq_p, mode_rhs, env, in_catch, stk):
    if (bs is None):
        return cons(env, stk)
    else:
        bn = xa_air_l_let_bind_name(head(bs))
        s1 = (
            cons([sym("scan-ret"), nth(1, bn), env, True], stk)
            if (al_truthy(in_catch) and (not (bn is None)))
            else stk
        )
        nenv = (xa_sb_put(head(bn), True, env) if (al_truthy(seq_p) and (not (bn is None))) else env)
        return xa_air_l_push_let_binds(tail(bs), seq_p, mode_rhs, nenv, in_catch, s1)

# Push `cond` test and body expressions onto the return-count inference worklist.
def xa_air_l_push_cond_clauses(cls, mode, env, in_catch, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_l_push_cond_clauses(tail(cls), mode, env, in_catch, stk)
        else:
            tst = head(cl)
            cbdy = tail(cl)
            if (cbdy is None):
                return xa_air_l_push_cond_clauses(tail(cls), mode, env, in_catch, cons([mode, tst, env, in_catch], stk))
            else:
                __th_1 = (cons([sym("scan-ret"), tst, env, True], stk) if al_truthy(in_catch) else stk)
                __th_2 = xa_air_l_push_seq_mode(cbdy, mode, env, in_catch, __th_1)
                return xa_air_l_push_cond_clauses(tail(cls), mode, env, in_catch, __th_2)

# Push `case` clause bodies onto the return-count worklist and track whether any clause has an empty body.
def xa_air_l_push_case_clauses(cls, mode, env, in_catch, stk, has_empty):
    if (cls is None):
        return cons(has_empty, stk)
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_l_push_case_clauses(tail(cls), mode, env, in_catch, stk, has_empty)
        else:
            cbdy = tail(cl)
            if (cbdy is None):
                return xa_air_l_push_case_clauses(tail(cls), mode, env, in_catch, stk, True)
            else:
                return xa_air_l_push_case_clauses(tail(cls), mode, env, in_catch, xa_air_l_push_seq_mode(cbdy, mode, env, in_catch, stk), has_empty)

# Inside `catch-return`, queue non-final `->>` step arguments for `return-val` scanning.
def xa_air_l_push_thread_nonlast(steps, env, stk):
    if ((steps is None) or (tail(steps) is None)):
        return stk
    else:
        s = head(steps)
        s1 = (
            xa_air_l_push_all_mode(tail(s), sym("scan-ret"), env, True, stk)
            if (pairp(s) and al_truthy(xa_air_proper_list_p(s)))
            else stk
        )
        return xa_air_l_push_thread_nonlast(tail(steps), env, s1)

# A negative inferred count describes a function whose actual result arity
# follows its tail callee. Its AIR signature reserves up to eight value lanes.
def xa_air_l_retcnt_capacity(rc):
    if (rc < 0):
        return 8
    else:
        return rc

# Query either the scalar arities used during the module fixpoint or a read-only signature table view.
# The latter avoids projecting the whole module before inferring each lambda or return-val expression.
# local
def xa_air_l_retcnt_get(name, arities):
    if pairp(arities):
        return nth(1, xa_sb_get_val(name, head(arities)))
    else:
        return xa_sb_get_val(name, arities)

# Test membership independently of the result count, preserving catch-return's unknown-callee rules.
# local
def xa_air_l_retcnt_has_p(name, arities):
    return xa_sb_has_p(name, (head(arities) if pairp(arities) else arities))

# Look up the inferred return-value count of a call target, returning -1 for dynamic/higher-order callees.
def xa_air_l_infer_call_retcnt(hn, env, fn_ret_map):
    alias_p = (xa_bi_alias_p(hn) if (not (hn is None)) else None)
    name = (xa_bi_name(hn) if al_truthy(alias_p) else hn)
    lexical_p = (
        (xa_sb_has_p(name, env) if (not (name is None)) else None)
        if (not al_truthy(alias_p))
        else None
    )
    rc = (
        None
        if (al_truthy(alias_p) or al_truthy(lexical_p) or (name is None))
        else xa_air_l_retcnt_get(name, fn_ret_map)
    )
    if (not (rc is None)):
        return rc
    elif ((not al_truthy(lexical_p)) and al_equal(name, "ffi-f64-dot-norm-ptr")):
        return 2
    elif ((name is None) or al_truthy(lexical_p) or al_equal(name, "funcall") or al_equal(name, "apply")):
        return -1
    else:
        return 1

# Infer the return-value count of a call with arguments, resolving unshadowed known-fn/builtin `funcall`/`apply` targets.
def xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map):
    alias_p = (xa_bi_alias_p(hn) if (not (hn is None)) else None)
    name = (xa_bi_name(hn) if al_truthy(alias_p) else hn)
    lexical_p = (
        (xa_sb_has_p(name, env) if (not (name is None)) else None)
        if (not al_truthy(alias_p))
        else None
    )
    rc = (
        None
        if (al_truthy(alias_p) or al_truthy(lexical_p) or (name is None))
        else xa_air_l_retcnt_get(name, fn_ret_map)
    )
    if (not (rc is None)):
        return rc
    elif ((not al_truthy(lexical_p)) and al_equal(name, "ffi-f64-dot-norm-ptr")):
        return 2
    elif ((not al_truthy(lexical_p)) and (al_equal(name, "funcall") or al_equal(name, "apply"))):
        if (pairp(args) and
            symbolp(head(args)) and
            (not (head(args) is None)) and
            (not al_eq(head(args), True))):
            tnm = symbol_to_string(head(args))
            t_alias = xa_bi_alias_p(tnm)
            t_base = (xa_bi_name(tnm) if al_truthy(t_alias) else tnm)
            if (al_equal(t_base, "funcall") or al_equal(t_base, "apply")):
                return -1
            elif ((not al_truthy(t_alias)) and al_truthy(xa_sb_has_p(t_base, env))):
                return -1
            elif ((not al_truthy(t_alias)) and al_truthy(xa_air_l_retcnt_has_p(t_base, fn_ret_map))):
                return xa_air_l_retcnt_get(t_base, fn_ret_map)
            elif al_equal(t_base, "ffi-f64-dot-norm-ptr"):
                return 2
            elif al_truthy(xa_air_l_builtin_sym_p(t_base)):
                return 1
            else:
                return -1
        else:
            return -1
    elif ((name is None) or al_truthy(lexical_p)):
        return -1
    else:
        return 1

# Threaded pipeline arity handling for the return count worklist, resolving the final step call in tail position.
# local
def xa_air_l_infer_retcnt_thread(mode, args, env, in_catch, rem, fn_ret_map, has_mv, max_cnt):
    if (args is None):
        return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
    else:
        init = head(args)
        steps = tail(args)
        if (steps is None):
            return xa_air_l_infer_retcnt_loop(cons([mode, init, env, in_catch], rem), fn_ret_map, has_mv, max_cnt)
        else:
            s1 = (cons([sym("scan-ret"), init, env, True], rem) if al_truthy(in_catch) else rem)
            s2 = (xa_air_l_push_thread_nonlast(steps, env, s1) if al_truthy(in_catch) else s1)
            ls = head(reverse(steps))
            s3 = (
                xa_air_l_push_all_mode(tail(ls), sym("scan-ret"), env, True, s2)
                if (al_truthy(in_catch) and pairp(ls) and al_truthy(xa_air_proper_list_p(ls)))
                else s2
            )
            lhn = (symbol_to_string(ls) if symbolp(ls) else (symbol_to_string(head(ls)) if (pairp(ls) and al_truthy(xa_air_proper_list_p(ls)) and symbolp(head(ls))) else None))
            if (not al_eq(mode, sym("tail"))):
                return xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, max_cnt)
            else:
                rc = xa_air_l_infer_call_retcnt(lhn, env, fn_ret_map)
                if (rc < 0):
                    return -1
                elif al_num_eq(rc, 1):
                    return xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, (1 if (max_cnt < 1) else max_cnt))
                else:
                    return xa_air_l_infer_retcnt_loop(s3, fn_ret_map, True, (rc if (rc > max_cnt) else max_cnt))

# Default call arity handling for the return count worklist, applying catch and tail rules to the resolved call.
# local
def xa_air_l_infer_retcnt_call(mode, args, env, in_catch, hn, rem, fn_ret_map, has_mv, max_cnt):
    s1 = (xa_air_l_push_all_mode(args, sym("scan-ret"), env, True, rem) if al_truthy(in_catch) else rem)
    rc = xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map)
    bn = (xa_bi_name(hn) if al_truthy(xa_bi_alias_p(hn)) else hn)
    if (al_truthy(in_catch) and
        ((rc < 0) or
            al_truthy(xa_air_l_retcnt_has_p(hn, fn_ret_map)) or
            al_equal(bn, "funcall") or
            al_equal(bn, "apply"))):
        return -1
    elif (not al_eq(mode, sym("tail"))):
        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, max_cnt)
    elif (rc < 0):
        return -1
    elif al_num_eq(rc, 1):
        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, (1 if (max_cnt < 1) else max_cnt))
    else:
        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, True, (rc if (rc > max_cnt) else max_cnt))

# Worklist-driven analyzer inferring a function body's return arity (1, N, or -1 for callee-forwarded
# dynamic arity).
def xa_air_l_infer_retcnt_loop(stk, fn_ret_map, has_mv, max_cnt):
    if (stk is None):
        if al_truthy(has_mv):
            return max_cnt
        else:
            return 1
    else:
        it = head(stk)
        rem = tail(stk)
        mode = nth(0, it)
        e = nth(1, it)
        env = nth(2, it)
        in_catch = nth(3, it)
        if (not pairp(e)):
            nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
            return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
        elif (not al_truthy(xa_air_proper_list_p(e))):
            return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
        elif (not symbolp(head(e))):
            if (al_eq(mode, sym("tail")) or al_truthy(in_catch)):
                return -1
            else:
                return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
        else:
            hn = symbol_to_string(head(e))
            args = tail(e)
            if (al_equal(hn, "quote") or al_equal(hn, "lambda") or al_equal(hn, "__xa_vec_lit")):
                nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
            elif (al_equal(hn, "__xa_while") or
                al_equal(hn, "__xa_raw_f64_struct") or
                al_equal(hn, "__xa_raw_f64_ref") or
                al_equal(hn, "__xa_raw_i64_struct") or
                al_equal(hn, "__xa_raw_i64_ref") or
                al_equal(hn, "__xa_plain_vec_p") or
                al_equal(hn, "__xa_raw_f64_struct_p") or
                al_equal(hn, "__xa_raw_i64_struct_p") or
                al_equal(hn, "__xa_lam_ret")):
                s1 = (xa_air_l_push_all_mode(args, sym("scan-ret"), env, True, rem) if al_truthy(in_catch) else rem)
                nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
            elif al_equal(hn, "__xa_setq"):
                s1 = (
                    cons([sym("scan-ret"), nth(1, args), env, True], rem)
                    if (al_truthy(in_catch) and pairp(tail(args)))
                    else rem
                )
                nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
            elif al_equal(hn, "__xa_uniq"):
                if pairp(tail(args)):
                    return xa_air_l_infer_retcnt_loop(cons([mode, nth(1, args), env, in_catch], rem), fn_ret_map, has_mv, max_cnt)
                else:
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
            elif al_equal(hn, "values"):
                s1 = (xa_air_l_push_all_mode(args, sym("scan-ret"), env, True, rem) if al_truthy(in_catch) else rem)
                if al_eq(mode, sym("tail")):
                    nv = xa_list_len(args)
                    return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, True, (nv if (nv > max_cnt) else max_cnt))
                else:
                    return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, max_cnt)
            elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
                if (args is None):
                    nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
                else:
                    return xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(args, mode, env, in_catch, rem), fn_ret_map, has_mv, max_cnt)
            elif al_equal(hn, "catch-return"):
                if al_eq(mode, sym("scan-ret")):
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                elif (args is None):
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, (1 if (max_cnt < 1) else max_cnt))
                else:
                    return xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(args, sym("tail"), env, True, rem), fn_ret_map, has_mv, max_cnt)
            elif al_equal(hn, "return-val"):
                if al_truthy(in_catch):
                    if pairp(args):
                        return xa_air_l_infer_retcnt_loop(cons([sym("tail"), head(args), env, True], rem), fn_ret_map, has_mv, max_cnt)
                    else:
                        return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, (1 if (max_cnt < 1) else max_cnt))
                else:
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                else:
                    seq_p = al_equal(hn, "let*")
                    pr = xa_air_l_push_let_binds(head(args), seq_p, sym("scan-ret"), env, in_catch, rem)
                    nenv = (head(pr) if al_truthy(seq_p) else xa_air_l_bind_let_names(head(args), env))
                    s1 = tail(pr)
                    bdy = tail(args)
                    if (bdy is None):
                        nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
                    else:
                        return xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1), fn_ret_map, has_mv, max_cnt)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((args is None) or (tail(args) is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                else:
                    vars = head(args)
                    prod = nth(1, args)
                    bdy = tail(tail(args))
                    nenv = xa_air_l_bind_sym_names(vars, env)
                    s1 = (cons([sym("scan-ret"), prod, env, True], rem) if al_truthy(in_catch) else rem)
                    if (bdy is None):
                        nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                        return xa_air_l_infer_retcnt_loop(s1, fn_ret_map, has_mv, nc)
                    else:
                        return xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1), fn_ret_map, has_mv, max_cnt)
            elif al_equal(hn, "if"):
                if (tail(args) is None):
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                else:
                    s1 = (cons([sym("scan-ret"), nth(0, args), env, True], rem) if al_truthy(in_catch) else rem)
                    s2 = cons([mode, nth(1, args), env, in_catch], s1)
                    has_els = pairp(tail(tail(args)))
                    s3 = (cons([mode, nth(2, args), env, in_catch], s2) if al_truthy(has_els) else s2)
                    nc = (1 if ((not al_truthy(has_els)) and al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                    return xa_air_l_infer_retcnt_loop(s3, fn_ret_map, has_mv, nc)
            elif al_equal(hn, "cond"):
                if (args is None):
                    nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
                else:
                    return xa_air_l_infer_retcnt_loop(xa_air_l_push_cond_clauses(args, mode, env, in_catch, rem), fn_ret_map, has_mv, max_cnt)
            elif al_equal(hn, "case"):
                if (args is None):
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, max_cnt)
                else:
                    s1 = (cons([sym("scan-ret"), head(args), env, True], rem) if al_truthy(in_catch) else rem)
                    cr = xa_air_l_push_case_clauses(tail(args), mode, env, in_catch, s1, None)
                    nc = (
                        1
                        if (((tail(args) is None) or al_truthy(head(cr))) and al_eq(mode, sym("tail")) and (max_cnt < 1))
                        else max_cnt
                    )
                    return xa_air_l_infer_retcnt_loop(tail(cr), fn_ret_map, has_mv, nc)
            elif (al_equal(hn, "and") or al_equal(hn, "or")):
                if (args is None):
                    nc = (1 if (al_eq(mode, sym("tail")) and (max_cnt < 1)) else max_cnt)
                    return xa_air_l_infer_retcnt_loop(rem, fn_ret_map, has_mv, nc)
                else:
                    return xa_air_l_infer_retcnt_loop(xa_air_l_push_seq_mode(args, mode, env, in_catch, rem), fn_ret_map, has_mv, max_cnt)
            elif (al_equal(hn, "->>") and al_truthy(in_catch) and pairp(tail(args))):
                return -1
            elif al_equal(hn, "->>"):
                return xa_air_l_infer_retcnt_thread(mode, args, env, in_catch, rem, fn_ret_map, has_mv, max_cnt)
            else:
                return xa_air_l_infer_retcnt_call(mode, args, env, in_catch, hn, rem, fn_ret_map, has_mv, max_cnt)

# Seed a lexical shadowing set with parameter names from either string names or `(name ...)` descriptors.
def xa_air_l_seed_param_names_set(params, m):
    if (params is None):
        return m
    else:
        it = head(params)
        return xa_air_l_seed_param_names_set(tail(params), xa_sb_put((it if stringp(it) else nth(0, it)), True, m))

# Infer the return-value arity of a single expression in tail position.
def xa_air_l_infer_expr_retcnt(expr, env, fn_ret_map):
    return xa_air_l_infer_retcnt_loop([[sym("tail"), expr, env, None]], fn_ret_map, None, 0)

# Infer the return-value arity of a function or lambda from its tail body expression and parameter shadowing set.
def xa_air_l_infer_fn_retcnt(body, params, fn_ret_map):
    last_b = head(reverse(body))
    env0 = xa_air_l_seed_param_names_set(params, {})
    return xa_air_l_infer_expr_retcnt(last_b, env0, fn_ret_map)

# Initialize the function return-count map from parsed top-level definition records.
def xa_air_l_fnsigs_to_retmap_defs(defs, m):
    if (defs is None):
        return m
    else:
        d = head(defs)
        return xa_air_l_fnsigs_to_retmap_defs(tail(defs), xa_sb_put(nth(0, d), nth(2, d), m))

# The prefilter must admit every call the fixed-point pass could widen.
def xa_air_l_call_can_mv_p(hn, env, mv_set, fn_ret_map):
    return (
        True
        if (not al_num_eq(xa_air_l_infer_call_retcnt(hn, env, fn_ret_map), 1))
        else (
            (xa_sb_has_p(hn, mv_set) if (not al_truthy(xa_bi_alias_p(hn))) else None)
            if (not (hn is None))
            else None
        )
    )

# Prefilter helper checking whether a call (including `funcall`/`apply` of a candidate callee) may yield multiple values.
def xa_air_l_call_can_mv_p_args(hn, args, env, mv_set, fn_ret_map):
    return (
        True
        if (not al_num_eq(xa_air_l_infer_call_retcnt_args(hn, args, env, fn_ret_map), 1))
        else al_or(
            (
                (xa_sb_has_p(hn, mv_set) if (not al_truthy(xa_bi_alias_p(hn))) else None)
                if (not (hn is None))
                else None
            ),
            lambda: (
                lambda bn:
                    (
                        (
                            (
                                (
                                    lambda tnm:
                                        (xa_sb_has_p(tnm, mv_set) if (not al_truthy(xa_bi_alias_p(tnm))) else None)
                                )(symbol_to_string(head(args)))
                                if symbolp(head(args))
                                else None
                            )
                            if pairp(args)
                            else None
                        )
                        if (al_equal(bn, "funcall") or al_equal(bn, "apply"))
                        else None
                    )
            )((xa_bi_name(hn) if ((not (hn is None)) and al_truthy(xa_bi_alias_p(hn))) else hn))
        )
    )

# Fast prefilter worklist checking whether an expression can return multiple values or forward a dynamic
# multi-value tail call.
def xa_air_l_expr_can_mv_loop(stk, mv_set, fn_ret_map):
    if (stk is None):
        return None
    else:
        it = head(stk)
        rem = tail(stk)
        mode = nth(0, it)
        e = nth(1, it)
        env = nth(2, it)
        in_catch = nth(3, it)
        if ((not pairp(e)) or (not al_truthy(xa_air_proper_list_p(e)))):
            return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
        elif (not symbolp(head(e))):
            return (
                True
                if al_eq(mode, sym("tail"))
                else (in_catch if al_truthy(in_catch) else xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map))
            )
        else:
            hn = symbol_to_string(head(e))
            args = tail(e)
            if (al_equal(hn, "quote") or al_equal(hn, "lambda") or al_equal(hn, "__xa_vec_lit")):
                return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
            elif (al_equal(hn, "__xa_while") or
                al_equal(hn, "__xa_raw_f64_struct") or
                al_equal(hn, "__xa_raw_f64_ref") or
                al_equal(hn, "__xa_raw_i64_struct") or
                al_equal(hn, "__xa_raw_i64_ref") or
                al_equal(hn, "__xa_plain_vec_p") or
                al_equal(hn, "__xa_raw_f64_struct_p") or
                al_equal(hn, "__xa_raw_i64_struct_p") or
                al_equal(hn, "__xa_lam_ret")):
                return xa_air_l_expr_can_mv_loop((xa_air_l_push_all_mode(args, sym("scan-ret"), env, True, rem) if al_truthy(in_catch) else rem), mv_set, fn_ret_map)
            elif al_equal(hn, "__xa_setq"):
                return xa_air_l_expr_can_mv_loop((
                    cons([sym("scan-ret"), nth(1, args), env, True], rem)
                    if (al_truthy(in_catch) and pairp(tail(args)))
                    else rem
                ), mv_set, fn_ret_map)
            elif al_equal(hn, "__xa_uniq"):
                return xa_air_l_expr_can_mv_loop((cons([mode, nth(1, args), env, in_catch], rem) if pairp(tail(args)) else rem), mv_set, fn_ret_map)
            elif al_equal(hn, "values"):
                if (al_eq(mode, sym("tail")) and (not al_num_eq(xa_list_len(args), 1))):
                    return True
                else:
                    return xa_air_l_expr_can_mv_loop((xa_air_l_push_all_mode(args, sym("scan-ret"), env, True, rem) if al_truthy(in_catch) else rem), mv_set, fn_ret_map)
            elif (al_equal(hn, "progn") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "and") or
                al_equal(hn, "or")):
                return xa_air_l_expr_can_mv_loop((rem if (args is None) else xa_air_l_push_seq_mode(args, mode, env, in_catch, rem)), mv_set, fn_ret_map)
            elif al_equal(hn, "catch-return"):
                if (al_eq(mode, sym("scan-ret")) or (args is None)):
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                else:
                    return xa_air_l_expr_can_mv_loop(xa_air_l_push_seq_mode(args, sym("tail"), env, True, rem), mv_set, fn_ret_map)
            elif al_equal(hn, "return-val"):
                return xa_air_l_expr_can_mv_loop((
                    cons([sym("tail"), head(args), env, True], rem)
                    if (al_truthy(in_catch) and pairp(args))
                    else rem
                ), mv_set, fn_ret_map)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                else:
                    seq_p = al_equal(hn, "let*")
                    pr = xa_air_l_push_let_binds(head(args), seq_p, sym("scan-ret"), env, in_catch, rem)
                    nenv = (head(pr) if al_truthy(seq_p) else xa_air_l_bind_let_names(head(args), env))
                    s1 = tail(pr)
                    bdy = tail(args)
                    return xa_air_l_expr_can_mv_loop((s1 if (bdy is None) else xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1)), mv_set, fn_ret_map)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((args is None) or (tail(args) is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                else:
                    nenv = xa_air_l_bind_sym_names(head(args), env)
                    s1 = (cons([sym("scan-ret"), nth(1, args), env, True], rem) if al_truthy(in_catch) else rem)
                    bdy = tail(tail(args))
                    return xa_air_l_expr_can_mv_loop((s1 if (bdy is None) else xa_air_l_push_seq_mode(bdy, mode, nenv, in_catch, s1)), mv_set, fn_ret_map)
            elif al_equal(hn, "if"):
                if (tail(args) is None):
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                else:
                    s1 = (cons([sym("scan-ret"), nth(0, args), env, True], rem) if al_truthy(in_catch) else rem)
                    s2 = cons([mode, nth(1, args), env, in_catch], s1)
                    s3 = (cons([mode, nth(2, args), env, in_catch], s2) if pairp(tail(tail(args))) else s2)
                    return xa_air_l_expr_can_mv_loop(s3, mv_set, fn_ret_map)
            elif al_equal(hn, "cond"):
                return xa_air_l_expr_can_mv_loop((rem if (args is None) else xa_air_l_push_cond_clauses(args, mode, env, in_catch, rem)), mv_set, fn_ret_map)
            elif al_equal(hn, "case"):
                if (args is None):
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                else:
                    s1 = (cons([sym("scan-ret"), head(args), env, True], rem) if al_truthy(in_catch) else rem)
                    cr = xa_air_l_push_case_clauses(tail(args), mode, env, in_catch, s1, None)
                    return xa_air_l_expr_can_mv_loop(tail(cr), mv_set, fn_ret_map)
            elif al_equal(hn, "->>"):
                if (args is None):
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                elif (tail(args) is None):
                    return xa_air_l_expr_can_mv_loop(cons([mode, head(args), env, in_catch], rem), mv_set, fn_ret_map)
                elif al_truthy(in_catch):
                    return True
                elif al_eq(mode, sym("tail")):
                    step = head(reverse(tail(args)))
                    head_2 = (head(step) if pairp(step) else step)
                    lhn = (symbol_to_string(head_2) if symbolp(head_2) else None)
                    return al_or(
                        xa_air_l_call_can_mv_p(lhn, env, mv_set, fn_ret_map),
                        lambda: xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
                    )
                else:
                    return xa_air_l_expr_can_mv_loop(rem, mv_set, fn_ret_map)
            else:
                bn = (xa_bi_name(hn) if al_truthy(xa_bi_alias_p(hn)) else hn)
                return al_or(
                    (
                        xa_air_l_call_can_mv_p_args(hn, args, env, mv_set, fn_ret_map)
                        if al_truthy((in_catch if al_truthy(in_catch) else al_eq(mode, sym("tail"))))
                        else None
                    ),
                    lambda: al_or(
                        (
                            al_or(xa_sb_has_p(hn, fn_ret_map), lambda: (al_equal(bn, "funcall") or al_equal(bn, "apply")))
                            if al_truthy(in_catch)
                            else None
                        ),
                        lambda: xa_air_l_expr_can_mv_loop((xa_air_l_push_all_mode(args, sym("scan-ret"), env, True, rem) if al_truthy(in_catch) else rem), mv_set, fn_ret_map)
                    )
                )

# Collect top-level functions lacking explicit return annotations as candidates for multi-value arity widening.
def xa_air_l_build_mv_cand_set(defs, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        return xa_air_l_build_mv_cand_set(tail(defs), (acc if (al_truthy(nth(5, d)) or al_truthy(nth(8, d))) else xa_sb_put(nth(0, d), True, acc)))

# Last proper element of non-empty list `xs` without reversing.
# local
def xa_air_l_last_car(xs):
    if pairp(tail(xs)):
        return xa_air_l_last_car(tail(xs))
    else:
        return head(xs)

# Filter unannotated definitions down to those whose bodies can potentially return multiple values.
def xa_air_l_filter_mv_defs(defs, mv_set, fn_ret_map, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        is_main = nth(5, d)
        has_ret = nth(8, d)
        if (al_truthy(is_main) or al_truthy(has_ret)):
            return xa_air_l_filter_mv_defs(tail(defs), mv_set, fn_ret_map, acc)
        else:
            b = nth(4, d)
            last_b = (xa_air_l_last_car(b) if pairp(b) else None)
            env0 = xa_air_l_seed_param_names_set(nth(9, d), {})
            keep = xa_air_l_expr_can_mv_loop([[sym("tail"), last_b, env0, None]], mv_set, fn_ret_map)
            return xa_air_l_filter_mv_defs(tail(defs), mv_set, fn_ret_map, (cons(d, acc) if al_truthy(keep) else acc))

# Run one fixpoint pass updating inferred return counts across candidate multi-value definitions.
def xa_air_l_retcnt_fp_pass(defs, fn_ret_map, changed):
    if (defs is None):
        return cons(fn_ret_map, changed)
    else:
        d = head(defs)
        fname = nth(0, d)
        params = nth(9, d)
        body = nth(4, d)
        is_main = nth(5, d)
        has_ret = nth(8, d)
        if (al_truthy(is_main) or al_truthy(has_ret)):
            return xa_air_l_retcnt_fp_pass(tail(defs), fn_ret_map, changed)
        else:
            old_rc = xa_sb_get_val(fname, fn_ret_map)
            new_rc = xa_air_l_infer_fn_retcnt(body, params, fn_ret_map)
            if al_num_eq(old_rc, new_rc):
                return xa_air_l_retcnt_fp_pass(tail(defs), fn_ret_map, changed)
            else:
                return xa_air_l_retcnt_fp_pass(tail(defs), xa_sb_put(fname, new_rc, fn_ret_map), True)

# Iterate return-count inference until fixpoint or the iteration bound is reached.
def xa_air_l_retcnt_fp_loop(defs, fn_ret_map, iters):
    if (iters <= 0):
        return fn_ret_map
    else:
        res = xa_air_l_retcnt_fp_pass(defs, fn_ret_map, None)
        if (tail(res) is None):
            return head(res)
        else:
            return xa_air_l_retcnt_fp_loop(defs, head(res), al_wrap((iters - 1)))

# Write converged return counts back into parsed definition records and the module signature table; a sig's fifth
# element marks callees that return exactly `rc` values on every path (see `xa-air-l-exact-mv-loop`).
def xa_air_l_apply_retcnt_defs(defs, fn_ret_map, exact_m, fn_sigs, acc):
    if (defs is None):
        return [fn_sigs, reverse(acc)]
    else:
        d = head(defs)
        fname = nth(0, d)
        rc = xa_sb_get_val(fname, fn_ret_map)
        ex = xa_sb_get_val(fname, exact_m)
        old_sig = xa_sb_get_val(fname, fn_sigs)
        same = (
            al_bool(al_num_eq(rc, nth(2, d))) and
            (
                al_bool((ex is None)) and
                (
                    pairp(old_sig) and
                    (al_bool((xa_list_len(old_sig) >= 5)) and al_bool((nth(4, old_sig) is None)))
                )
            )
        )
        if al_truthy(same):
            return xa_air_l_apply_retcnt_defs(tail(defs), fn_ret_map, exact_m, fn_sigs, cons(d, acc))
        else:
            return xa_air_l_apply_retcnt_upd(d, fname, rc, ex, tail(defs), fn_ret_map, exact_m, fn_sigs, acc)

# Optional trailing fields of a def record from index `k` on (`kst` at 11, struct guard info at 12), or nil.
def xa_air_l_def_tail(d, k):
    if (d is None):
        return None
    elif (k <= 0):
        return d
    else:
        return xa_air_l_def_tail(tail(d), al_wrap((k - 1)))

# Parse a top-level `def`/`defun` form into a normalized definition record with params, return guards,
# caps, and stripped body.
def xa_air_l_parse_def(form):
    if ((not al_truthy(xa_air_proper_list_p(form))) or (xa_list_len(form) < 4)):
        return xa_air_err("air-lower: malformed def form")
    else:
        fname = xa_air_ident_str(nth(1, form))
        pforms = nth(2, form)
        rest = tail(tail(tail(form)))
        if (fname is None):
            return xa_air_err("air-lower: def name must be non-empty symbol")
        elif (not al_truthy(xa_air_proper_list_p(pforms))):
            return xa_air_err("air-lower: def params must be proper list")
        else:
            pr = xa_air_l_parse_params_full(pforms)
            if al_truthy(xa_air_err_p(pr)):
                return pr
            else:
                pinfo = tail(pr)
                params = nth(0, pinfo)
                pguards = nth(1, pinfo)
                raw_pnames = nth(2, pinfo)
                has_ret = (
                    (pairp(tail(rest)) if al_truthy(xa_air_l_sym_eq(head(rest), "->")) else None)
                    if pairp(rest)
                    else None
                )
                rawret = (nth(1, rest) if al_truthy(has_ret) else None)
                after_ret = (tail(tail(rest)) if al_truthy(has_ret) else rest)
                has_cap = (
                    (
                        al_or(
                            xa_air_l_bang_sym_p(head(after_ret)),
                            lambda: (xa_air_l_bang_sym_p(head(head(after_ret))) if pairp(head(after_ret)) else None)
                        )
                        if pairp(tail(after_ret))
                        else None
                    )
                    if pairp(after_ret)
                    else None
                )
                cr = (xa_air_l_parse_caps(head(after_ret)) if al_truthy(has_cap) else xa_air_ok(0))
                body0 = (tail(after_ret) if al_truthy(has_cap) else after_ret)
                body = xa_air_l_strip_contracts(body0)
                if al_truthy(xa_air_err_p(cr)):
                    return cr
                elif (xa_list_len(params) > 1030):
                    return xa_air_err(("air-lower: Too many function parameters (max 1030) in " + fname))
                elif (body is None):
                    return xa_air_err(("air-lower: empty body in " + fname))
                else:
                    retcnt = (xa_air_l_ret_count_from_type(rawret) if al_truthy(has_ret) else 1)
                    rguards = (xa_air_l_ret_guards_from_type(rawret) if al_truthy(has_ret) else None)
                    if (retcnt > 8):
                        return xa_air_err("values: more than 8 return values not supported")
                    else:
                        return xa_air_ok([fname, params, retcnt, tail(cr), body, None, pguards, rguards, has_ret, raw_pnames])

# Run the multi-value prefilter and fixpoint return-arity inference across all module definitions, then find the
# exact multi-value functions. Imported signatures (`sigs0` entries no local def overrides, e.g. XAO externs whose
# dynamic -1 count is unknown) seed the map so a local tail call to them widens the caller exactly as a funcall does.
def xa_air_l_resolve_retcnts(defs0, sigs0):
    rm0 = xa_air_l_fnsigs_to_retmap_defs(defs0, xa_air_l_fnsigs_to_retmap(sigs0))
    mv_set = xa_air_l_build_mv_cand_set(defs0, {})
    mv_defs = xa_air_l_filter_mv_defs(defs0, mv_set, rm0, None)
    rm1 = (
        rm0
        if (mv_defs is None)
        else xa_air_l_retcnt_fp_loop(mv_defs, rm0, al_wrap((xa_list_len(mv_defs) + 2)))
    )
    ex0 = xa_air_l_exact_cands(mv_defs, rm1, {})
    ex1 = (
        ex0
        if al_num_eq(al_len(ex0), 0)
        else xa_air_l_exact_fp_loop(mv_defs, rm1, sigs0, ex0, al_wrap((xa_list_len(mv_defs) + 2)))
    )
    return xa_air_l_apply_retcnt_defs(defs0, rm1, ex1, sigs0, None)

# Add the stdlib `get-or`/`map-get-or` markers (`xa-air-l-std-getor-mark`) to the `(fn-sigs defs)` scan result;
# unchanged in instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
def xa_air_l_std_getor_apply(sd, cmod):
    if ((not (xa_cmod_trace_fn(cmod) is None)) or
        (not (xa_cmod_xcmprof(cmod) is None)) or
        al_truthy(xa_cmod_contracts_p(cmod))):
        return sd
    else:
        return [xa_air_l_std_getor_mark(nth(1, sd), nth(0, sd), nth(0, sd)), nth(1, sd)]

# True when `body` is the embedded stdlib `get-or`/`map-get-or` body (`src/xa_stdlib_embed.aln`), as written or with
# the front end's `(if (null c) a b)` -> `(if c b a)` normalization applied.
def xa_air_l_std_getor_body_p(body):
    return (
        al_equal(body, [
            [
                sym("if"),
                [sym("mapp"), sym("m")],
                [
                    sym("let"),
                    [[sym("v"), [sym("map-get"), sym("m"), sym("k")]]],
                    [
                        sym("if"),
                        sym("v"),
                        sym("v"),
                        [sym("if"), [sym("map-has"), sym("m"), sym("k")], None, sym("default")]
                    ]
                ],
                [sym("error"), "map-get-or: expected map"]
            ]
        ]) or
        al_equal(body, [
            [
                sym("if"),
                [sym("null"), [sym("mapp"), sym("m")]],
                [sym("error"), "map-get-or: expected map"],
                [
                    sym("let"),
                    [[sym("v"), [sym("map-get"), sym("m"), sym("k")]]],
                    [
                        sym("if"),
                        [sym("null"), sym("v")],
                        [sym("if"), [sym("map-has"), sym("m"), sym("k")], None, sym("default")],
                        sym("v")
                    ]
                ]
            ]
        ])
    )

# True when def record `d` is the unmodified stdlib `get-or`/`map-get-or` and no module function shadows a name its
# body depends on, so a call to it may take the inline HAMT lookup (`xa-air-h2l-emit-get-or`).
def xa_air_l_std_getor_p(d, fn_sigs):
    nm = nth(0, d)
    return (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not (al_truthy(xa_sb_has_p("if", fn_sigs)) or
                                    al_truthy(xa_sb_has_p("let", fn_sigs)) or
                                    al_truthy(xa_sb_has_p("null", fn_sigs)) or
                                    al_truthy(xa_sb_has_p("mapp", fn_sigs)) or
                                    al_truthy(xa_sb_has_p("map-get", fn_sigs)) or
                                    al_truthy(xa_sb_has_p("map-has", fn_sigs)) or
                                    al_truthy(xa_sb_has_p("error", fn_sigs)))))
                                if al_truthy(xa_air_l_std_getor_body_p(nth(4, d)))
                                else None
                            )
                            if al_equal(nth(3, d), 0)
                            else None
                        )
                        if (nth(8, d) is None)
                        else None
                    )
                    if (nth(7, d) is None)
                    else None
                )
                if al_equal(nth(6, d), [None, None, None])
                else None
            )
            if al_equal(nth(9, d), ["m", "k", "default"])
            else None
        )
        if (al_equal(nm, "get-or") or al_equal(nm, "map-get-or"))
        else None
    )

# Signature-table key of the stdlib marker for function `nm` (see `xa-air-l-std-getor-mark`).
def xa_air_l_std_getor_key(nm):
    return ("(std " + (nm + ")"))

# True when `fn-sigs` carries the stdlib `get-or` marker for callee `fname`.
def xa_air_l_std_getor_call_p(fname, fn_sigs):
    sig = xa_sb_get_val(xa_air_l_std_getor_key(fname), fn_sigs)
    return (
        pairp(sig) and
        (al_bool(al_num_eq(xa_list_len(sig), 7)) and al_eq(nth(6, sig), sym("std-getor")))
    )

# Record a marker entry `"(std <name>)"` in `fn-sigs` for each stdlib `get-or`/`map-get-or` def
# `xa-air-l-std-getor-p` accepts. The entry is shaped like a signature (arity -1, one result, tag `std-getor` at
# index 6) so whole-table scans stay valid; an existing entry of that name (a function literally named so) is kept.
def xa_air_l_std_getor_mark(defs, sigs0, acc):
    if (defs is None):
        return acc
    elif (al_truthy(xa_air_l_std_getor_p(head(defs), sigs0)) and
        (not al_truthy(xa_sb_has_p(xa_air_l_std_getor_key(nth(0, head(defs))), acc)))):
        return xa_air_l_std_getor_mark(tail(defs), sigs0, xa_sb_put(
            xa_air_l_std_getor_key(nth(0, head(defs))),
            [-1, 1, 0, None, None, None, sym("std-getor")],
            acc
        ))
    else:
        return xa_air_l_std_getor_mark(tail(defs), sigs0, acc)

# Tail-position worklist: t when every path returns exactly `n` values (non-call tails pad to `n`; tail calls must hit an
# exact local function of count `n`); nil for other user/imported, closure, funcall/apply, `->>` or catch tails.
def xa_air_l_exact_mv_loop(stk, n, fn_ret_map, sigs, exact_m):
    if (stk is None):
        return True
    else:
        it = head(stk)
        rem = tail(stk)
        e = nth(1, it)
        env = nth(2, it)
        if (not pairp(e)):
            return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
        elif ((not al_truthy(xa_air_proper_list_p(e))) or (not symbolp(head(e)))):
            return None
        else:
            hn = symbol_to_string(head(e))
            args = tail(e)
            if (al_equal(hn, "quote") or
                al_equal(hn, "lambda") or
                al_equal(hn, "values") or
                al_equal(hn, "__xa_vec_lit") or
                al_equal(hn, "__xa_while") or
                al_equal(hn, "__xa_setq") or
                al_equal(hn, "__xa_raw_f64_struct") or
                al_equal(hn, "__xa_raw_f64_ref") or
                al_equal(hn, "__xa_raw_i64_struct") or
                al_equal(hn, "__xa_raw_i64_ref") or
                al_equal(hn, "__xa_plain_vec_p") or
                al_equal(hn, "__xa_raw_f64_struct_p") or
                al_equal(hn, "__xa_raw_i64_struct_p") or
                al_equal(hn, "__xa_lam_ret")):
                return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
            elif al_equal(hn, "__xa_uniq"):
                return xa_air_l_exact_mv_loop((cons([sym("tail"), nth(1, args), env, None], rem) if pairp(tail(args)) else rem), n, fn_ret_map, sigs, exact_m)
            elif (al_equal(hn, "catch-return") or al_equal(hn, "return-val") or al_equal(hn, "->>")):
                return None
            elif (al_equal(hn, "progn") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "and") or
                al_equal(hn, "or")):
                return xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(args, sym("tail"), env, None, rem), n, fn_ret_map, sigs, exact_m)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return None
                else:
                    return xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(tail(args), sym("tail"), xa_air_l_bind_let_names(head(args), env), None, rem), n, fn_ret_map, sigs, exact_m)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((args is None) or (tail(args) is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return None
                else:
                    return xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(tail(tail(args)), sym("tail"), xa_air_l_bind_sym_names(head(args), env), None, rem), n, fn_ret_map, sigs, exact_m)
            elif al_equal(hn, "if"):
                s1 = (cons([sym("tail"), nth(1, args), env, None], rem) if pairp(tail(args)) else rem)
                s2 = (
                    cons([sym("tail"), nth(2, args), env, None], s1)
                    if (pairp(tail(args)) and pairp(tail(tail(args))))
                    else s1
                )
                return xa_air_l_exact_mv_loop(s2, n, fn_ret_map, sigs, exact_m)
            elif al_equal(hn, "cond"):
                return xa_air_l_exact_mv_loop(xa_air_l_push_cond_clauses(args, sym("tail"), env, None, rem), n, fn_ret_map, sigs, exact_m)
            elif al_equal(hn, "case"):
                if (args is None):
                    return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
                else:
                    return xa_air_l_exact_mv_loop(tail(xa_air_l_push_case_clauses(tail(args), sym("tail"), env, None, rem, None)), n, fn_ret_map, sigs, exact_m)
            else:
                alias_p = xa_bi_alias_p(hn)
                bn = (xa_bi_name(hn) if al_truthy(alias_p) else hn)
                if ((not al_truthy(alias_p)) and al_truthy(xa_sb_has_p(hn, env))):
                    return None
                elif ((not al_truthy(alias_p)) and
                    (al_truthy(xa_sb_has_p(hn, fn_ret_map)) or al_truthy(xa_sb_has_p(hn, sigs)))):
                    if (al_truthy(xa_sb_get_val(hn, exact_m)) and al_equal(xa_sb_get_val(hn, fn_ret_map), n)):
                        return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)
                    else:
                        return None
                elif (al_equal(bn, "funcall") or al_equal(bn, "apply")):
                    return None
                else:
                    return xa_air_l_exact_mv_loop(rem, n, fn_ret_map, sigs, exact_m)

# Optimistic exact-MV candidates: unannotated non-entry definitions whose inferred return count is >= 2.
def xa_air_l_exact_cands(defs, fn_ret_map, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        rc = xa_sb_get_val(nth(0, d), fn_ret_map)
        return xa_air_l_exact_cands(tail(defs), fn_ret_map, (
            xa_sb_put(nth(0, d), True, acc)
            if (numberp(rc) and (rc >= 2) and (not al_truthy(nth(5, d))) and (not al_truthy(nth(8, d))))
            else acc
        ))

# One pass dropping candidates that have an inexact tail position under the current exact set.
def xa_air_l_exact_fp_pass(defs, fn_ret_map, sigs, exact_m, changed):
    if (defs is None):
        return cons(exact_m, changed)
    else:
        d = head(defs)
        fname = nth(0, d)
        if (not al_truthy(xa_sb_get_val(fname, exact_m))):
            return xa_air_l_exact_fp_pass(tail(defs), fn_ret_map, sigs, exact_m, changed)
        else:
            n = xa_sb_get_val(fname, fn_ret_map)
            env0 = xa_air_l_seed_param_names_set(nth(9, d), {})
            ok = xa_air_l_exact_mv_loop([[sym("tail"), head(reverse(nth(4, d))), env0, None]], n, fn_ret_map, sigs, exact_m)
            if al_truthy(ok):
                return xa_air_l_exact_fp_pass(tail(defs), fn_ret_map, sigs, exact_m, changed)
            else:
                return xa_air_l_exact_fp_pass(tail(defs), fn_ret_map, sigs, xa_sb_put(fname, None, exact_m), True)

# Iterate the exact-MV pass to its greatest fixpoint (a non-converged bound falls back to no exact functions).
def xa_air_l_exact_fp_loop(defs, fn_ret_map, sigs, exact_m, iters):
    if (iters <= 0):
        return {}
    else:
        res = xa_air_l_exact_fp_pass(defs, fn_ret_map, sigs, exact_m, None)
        if (tail(res) is None):
            return head(res)
        else:
            return xa_air_l_exact_fp_loop(defs, fn_ret_map, sigs, head(res), al_wrap((iters - 1)))

# Partition top-level forms into function definitions and top-level statements, synthesizing the entry
# function and resolving return arities.
def xa_air_l_scan_top_loop(forms, fn_sigs, defs_rev, tops_rev, top_fn_name):
    if (forms is None):
        tfn = (top_fn_name if (stringp(top_fn_name) and (al_len(top_fn_name) > 0)) else "xa_main")
        base_res = (xa_air_ok([fn_sigs, reverse(defs_rev)]) if (tops_rev is None) else (xa_air_err(("air-lower: top-level expressions conflict with existing " + (tfn + " definition"))) if al_truthy(xa_sb_has_p(tfn, fn_sigs)) else (
            lambda main_def:
                (
                    lambda nsigs:
                        xa_air_ok([nsigs, reverse(cons(main_def, defs_rev))])
                )(xa_sb_put(tfn, [0, 1, 0], fn_sigs))
        )([tfn, None, 1, 0, reverse(tops_rev), True, None, None, True, None])))
        if al_truthy(xa_air_err_p(base_res)):
            return base_res
        else:
            return xa_air_ok(xa_air_l_resolve_retcnts(nth(1, tail(base_res)), nth(0, tail(base_res))))
    else:
        f = head(forms)
        rem = tail(forms)
        if pairp(f):
            hn = xa_air_l_head_name(f)
            if (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                dr = xa_air_l_parse_def(f)
                if al_truthy(xa_air_err_p(dr)):
                    return dr
                else:
                    d = tail(dr)
                    fnm = nth(0, d)
                    if al_truthy(xa_sb_has_p(fnm, fn_sigs)):
                        return xa_air_err(("air-lower: duplicate function " + fnm))
                    else:
                        nsigs = xa_sb_put(fnm, [xa_list_len(nth(1, d)), nth(2, d), nth(3, d), nth(7, d)], fn_sigs)
                        return xa_air_l_scan_top_loop(rem, nsigs, cons(d, defs_rev), tops_rev, top_fn_name)
            elif al_equal(hn, "extern-c"):
                d = xa_ffi_parse_extern(f)
                anm = xa_ffi_ext_alien_name(d)
                csym = xa_ffi_ext_c_sym(d)
                ps = xa_ffi_ext_params(d)
                rty = xa_ffi_ext_ret(d)
                if al_truthy(xa_sb_has_p(anm, fn_sigs)):
                    return xa_air_err(("air-lower: duplicate function " + anm))
                else:
                    nsigs = xa_sb_put(
                        anm,
                        [xa_ffi_list_len(ps), 1, 512, None, None, None, sym("extern-c"), csym, ps, rty],
                        fn_sigs
                    )
                    return xa_air_l_scan_top_loop(rem, nsigs, defs_rev, tops_rev, top_fn_name)
            elif (al_equal(hn, "export") or
                al_equal(hn, "export-c") or
                al_equal(hn, "module") or
                al_equal(hn, "import") or
                al_equal(hn, "declare")):
                return xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, tops_rev, top_fn_name)
            else:
                return xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, cons(f, tops_rev), top_fn_name)
        else:
            return xa_air_l_scan_top_loop(rem, fn_sigs, defs_rev, cons(f, tops_rev), top_fn_name)

# Verify that every `->>` pipeline step is a callable symbol or proper list and not a special form.
def xa_air_l_validate_thread_steps(steps):
    if (steps is None):
        return xa_air_ok(True)
    else:
        s = head(steps)
        if (symbolp(s) and (not (s is None)) and (not al_eq(s, True))):
            if al_truthy(xa_air_l_special_form_p(symbol_to_string(s))):
                return xa_air_err(("air-lower: special form not allowed as ->> step: " + symbol_to_string(s)))
            else:
                return xa_air_l_validate_thread_steps(tail(steps))
        elif (pairp(s) and al_truthy(xa_air_proper_list_p(s))):
            if (symbolp(head(s)) and al_truthy(xa_air_l_special_form_p(symbol_to_string(head(s))))):
                return xa_air_err(("air-lower: special form not allowed as ->> step: " + symbol_to_string(head(s))))
            else:
                return xa_air_l_validate_thread_steps(tail(steps))
        else:
            return xa_air_err("air-lower: invalid ->> step")

# Lower a `quote` datum into an `h.const` immediate or interned module data reference.
def xa_air_l_quote_eval(qval, st):
    if (qval is None):
        return xa_air_l_emit_nil(st)
    elif al_eq(qval, True):
        return xa_air_l_emit_t(st)
    elif numberp(qval):
        return xa_air_l_emit_int(qval, st)
    elif f64p(qval):
        return xa_air_l_emit_f64(qval, st)
    elif stringp(qval):
        return xa_air_l_emit_str_const(qval, st)
    elif symbolp(qval):
        return xa_air_l_emit_sym(symbol_to_string(qval), st)
    elif vecp(qval):
        return xa_air_l_emit_vec_data_src(qval, qval, st)
    elif pairp(qval):
        if (al_truthy(xa_air_proper_list_p(qval)) and
            symbolp(head(qval)) and
            al_truthy(xa_air_l_sym_eq(head(qval), "__xa_vec_lit"))):
            return xa_air_l_emit_vec_data_src(qval, xa_air_list_to_vec(tail(qval)), st)
        else:
            return xa_air_l_emit_pair_data_src(qval, qval, st)
    else:
        return xa_air_l_emit_nil(st)

# Builtins the lowerer expands inline rather than via a runtime `rt_clo_*` symbol. `fixnump` is the whole list:
# direct calls lower to one `h.is fix` tag test on x86-64 and AArch64, and value-position references synthesize
# a zero-capture pure lambda `(lambda (__xa_fp_x) (__xa_b_fixnump __xa_fp_x))` so `(map fixnump xs)` and
# Phase 19 builtin parity work without adding a runtime template entry.
def xa_air_l_inline_only_builtin_p(bnm):
    return al_equal(bnm, "fixnump")

# Map a single-argument type predicate builtin (e.g. `pairp`, `f64p`) to its AIR `h.is` kind name. `fixnump`
# and the compiler-synthesized `__xa_fixp` (user code cannot name `__xa_` operators) share the one-op `fix`
# tag test, so `fixnump` needs no runtime routine and no x86-64 template entry of its own.
def xa_air_l_pred_kind(hn):
    if al_equal(hn, "pairp"):
        return "pair"
    elif al_equal(hn, "stringp"):
        return "string"
    elif al_equal(hn, "symbolp"):
        return "symbol"
    elif al_equal(hn, "vecp"):
        return "vec"
    elif al_equal(hn, "f64p"):
        return "f64"
    elif al_equal(hn, "mapp"):
        return "map"
    elif al_equal(hn, "pidp"):
        return "pid"
    elif al_equal(hn, "slicep"):
        return "slice"
    elif al_equal(hn, "strbufp"):
        return "strbuf"
    elif al_equal(hn, "ext-bytes-p"):
        return "ext-bytes"
    elif al_equal(hn, "mut-bytes-p"):
        return "mut-bytes"
    elif al_equal(hn, "functionp"):
        return "closure"
    elif al_equal(hn, "i64-vecp"):
        return "i64-vec"
    elif al_equal(hn, "f64-vecp"):
        return "f64-vec"
    elif al_equal(hn, "f32-vecp"):
        return "f32-vec"
    elif al_equal(hn, "i32-vecp"):
        return "i32-vec"
    elif al_equal(hn, "u8-vecp"):
        return "u8-vec"
    elif al_equal(hn, "futurep"):
        return "future"
    elif (al_equal(hn, "fixnump") or al_equal(hn, "__xa_fixp")):
        return "fix"
    else:
        return None

# Map a binary comparison builtin (generic, fixnum, `eq`, `equal`) to its AIR-H `b1`-producing opcode.
def xa_air_l_cmp_op(hn: str):
    if al_equal(hn, "<"):
        return "h.lt"
    elif al_equal(hn, "<="):
        return "h.le"
    elif al_equal(hn, ">"):
        return "h.gt"
    elif (al_equal(hn, ">=") or al_equal(hn, "__xa_contract_nonnegative")):
        return "h.ge"
    elif al_equal(hn, "="):
        return "h.num.eq"
    elif al_equal(hn, "fx<"):
        return "h.fx.lt"
    elif al_equal(hn, "fx<="):
        return "h.fx.le"
    elif al_equal(hn, "fx>"):
        return "h.fx.gt"
    elif al_equal(hn, "fx>="):
        return "h.fx.ge"
    elif al_equal(hn, "fx="):
        return "h.fx.eq"
    elif al_equal(hn, "eq"):
        return "h.eq"
    elif al_equal(hn, "equal"):
        return "h.equal"
    else:
        return None

# Map a unary structural builtin (`car`, `cdr`, `vec-len`, `string-length`) to its AIR-H opcode.
def xa_air_l_unary_h_op(hn: str):
    if al_equal(hn, "car"):
        return "h.car"
    elif al_equal(hn, "cdr"):
        return "h.cdr"
    elif al_equal(hn, "vec-len"):
        return "h.vec.len"
    elif al_equal(hn, "string-length"):
        return "h.str.len"
    else:
        return None

# Expand 2-deep cons accessors (`cadr`, `cddr`, `caar`, `cdar`) into ordered pairs of `h.car`/`h.cdr` opcodes.
def xa_air_l_compound_pair_ops(hn: str):
    if al_equal(hn, "cadr"):
        return cons("h.cdr", "h.car")
    elif al_equal(hn, "cddr"):
        return cons("h.cdr", "h.cdr")
    elif al_equal(hn, "caar"):
        return cons("h.car", "h.car")
    elif al_equal(hn, "cdar"):
        return cons("h.car", "h.cdr")
    else:
        return None

# Map a binary fixnum, pair, vector, string-byte, or map builtin to its AIR-H opcode.
def xa_air_l_binary_h_op(hn: str):
    if al_equal(hn, "fx+"):
        return "h.fx.add"
    elif al_equal(hn, "fx*"):
        return "h.fx.mul"
    elif al_equal(hn, "fx/"):
        return "h.fx.div"
    elif al_equal(hn, "fxmod"):
        return "h.fx.mod"
    elif al_equal(hn, "fxand"):
        return "h.fx.and"
    elif al_equal(hn, "fxor"):
        return "h.fx.or"
    elif al_equal(hn, "fxxor"):
        return "h.fx.xor"
    elif al_equal(hn, "fxshl"):
        return "h.fx.shl"
    elif al_equal(hn, "fxshr"):
        return "h.fx.shr"
    elif al_equal(hn, "cons"):
        return "h.cons"
    elif al_equal(hn, "mod"):
        return "h.mod"
    elif al_equal(hn, "vec-ref"):
        return "h.vec.ref"
    elif (al_equal(hn, "char-code-at") or al_equal(hn, "byte")):
        return "h.str.byte"
    elif (al_equal(hn, "get") or al_equal(hn, "map-get")):
        return "h.map.get"
    else:
        return None

# Map a ternary container update builtin (`vec-set`, `map-put`) to its AIR-H opcode.
def xa_air_l_ternary_h_op(hn):
    if al_equal(hn, "vec-set"):
        return "h.vec.set"
    elif al_equal(hn, "map-put"):
        return "h.map.put"
    else:
        return None

# Map explicit fused arithmetic and binary16 conversions to their pure boxed entry points.
def xa_air_l_w13_fp_builtin(hn):
    if al_equal(hn, "f64-fma"):
        return [3, 3, "rt_b_f64_fma", None]
    elif al_equal(hn, "f32-fma"):
        return [3, 3, "rt_b_f32_fma", None]
    elif al_equal(hn, "f16-bits->f32"):
        return [1, 1, "rt_b_f16_bits_to_f32", None]
    elif al_equal(hn, "f32->f16-bits"):
        return [1, 1, "rt_b_f32_to_f16_bits", None]
    else:
        return None

# Returns `(list min-args max-args rt-name cap-or-nil)` for `ext-bytes-*` and `ffi-ext-bytes-wrap` builtins, else nil.
# local
def xa_air_l_rt_builtin_eb(hn):
    if al_equal(hn, "ffi-ext-bytes-wrap"):
        return [1, 1, "rt_ffi_ext_bytes_wrap", "ffi"]
    elif al_equal(hn, "ext-bytes-from-str"):
        return [1, 1, "rt_ext_bytes_from_str", None]
    elif al_equal(hn, "ext-bytes-len"):
        return [1, 1, "rt_ext_bytes_len", None]
    elif al_equal(hn, "ext-bytes-u8-at"):
        return [2, 2, "rt_ext_bytes_u8_at", None]
    elif al_equal(hn, "ext-bytes-u16-at"):
        return [2, 2, "rt_ext_bytes_u16_at", None]
    elif al_equal(hn, "ext-bytes-u32-at"):
        return [2, 2, "rt_ext_bytes_u32_at", None]
    elif al_equal(hn, "ext-bytes-i64-at"):
        return [2, 2, "rt_ext_bytes_i64_at", None]
    elif al_equal(hn, "ext-bytes-u64-at"):
        return [2, 2, "rt_ext_bytes_u64_at", None]
    elif al_equal(hn, "ext-bytes-slice"):
        return [3, 3, "rt_ext_bytes_slice", None]
    elif al_equal(hn, "ext-bytes-to-str"):
        return [3, 3, "rt_ext_bytes_to_str", None]
    elif al_equal(hn, "ext-bytes-crc32c"):
        return [4, 4, "rt_ext_bytes_crc32c", None]
    elif al_equal(hn, "ext-bytes-eq"):
        return [2, 2, "rt_ext_bytes_eq", None]
    elif al_equal(hn, "ext-bytes-eq-str-at"):
        return [3, 3, "rt_ext_bytes_eq_str_at", None]
    elif al_equal(hn, "ext-bytes-cmp-str-range"):
        return [4, 4, "rt_ext_bytes_cmp_str_range", None]
    elif al_equal(hn, "ext-bytes-f32-dot-at"):
        return [4, 4, "rt_ext_bytes_f32_dot_at", None]
    elif al_equal(hn, "ext-bytes-f32-l2-at"):
        return [4, 4, "rt_ext_bytes_f32_l2_at", None]
    elif al_equal(hn, "ext-bytes-f32-dot-batch"):
        return [9, 9, "rt_b_ext_bytes_f32_dot_batch", None]
    elif al_equal(hn, "ext-bytes-f32-certify-slab"):
        return [5, 5, "rt_b_ext_bytes_f32_certify_slab", None]
    elif al_equal(hn, "ext-bytes-f32-beam-search"):
        return [4, 4, "rt_b_ext_bytes_f32_beam_search", None]
    else:
        return None

# Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `< 109` (`_`..`l`), else nil.
def xa_air_l_rt_builtin_lo(hn):
    if al_equal(hn, "len"):
        return [1, 1, "rt_b_len", None]
    elif al_equal(hn, "length"):
        return [1, 1, "rt_b_length", None]
    elif al_equal(hn, "at"):
        return [2, 2, "rt_b_at", None]
    elif al_equal(hn, "elt"):
        return [2, 2, "rt_b_elt", None]
    elif al_equal(hn, "append"):
        return [0, -1, "rt_b_append", None]
    elif al_equal(hn, "assoc"):
        return [2, 2, "rt_b_assoc", None]
    elif al_equal(hn, "del"):
        return [2, 2, "rt_b_map_del", None]
    elif al_equal(hn, "has"):
        return [2, 2, "rt_b_map_has", None]
    elif al_equal(hn, "apply"):
        return [2, -1, "rt_b_apply", "dyn"]
    elif al_equal(hn, "funcall"):
        return [1, -1, "rt_b_funcall", "dyn"]
    elif al_equal(hn, "char-code"):
        return [1, 1, "rt_b_char_code", None]
    elif al_equal(hn, "int"):
        return [1, 1, "rt_b_int", None]
    elif al_equal(hn, "f64"):
        return [1, 1, "rt_b_f64", None]
    elif al_equal(hn, "f64->int"):
        return [1, 1, "rt_b_f64_to_int", None]
    elif al_equal(hn, "f64->str"):
        return [1, 1, "rt_b_f64_to_str", None]
    elif al_equal(hn, "f64+"):
        return [2, 2, "rt_b_f64_add", None]
    elif al_equal(hn, "f64-"):
        return [2, 2, "rt_b_f64_sub", None]
    elif al_equal(hn, "f64*"):
        return [2, 2, "rt_b_f64_mul", None]
    elif al_equal(hn, "f64/"):
        return [2, 2, "rt_b_f64_div", None]
    elif al_equal(hn, "f64sqrt"):
        return [1, 1, "rt_b_f64_sqrt", None]
    elif al_equal(hn, "f64-floor"):
        return [1, 1, "rt_b_f64_floor", None]
    elif al_equal(hn, "f64-ceil"):
        return [1, 1, "rt_b_f64_ceil", None]
    elif al_equal(hn, "f64-trunc"):
        return [1, 1, "rt_b_f64_trunc", None]
    elif al_equal(hn, "f64<"):
        return [2, 2, "rt_b_f64_lt", None]
    elif al_equal(hn, "f64>"):
        return [2, 2, "rt_b_f64_gt", None]
    elif al_equal(hn, "f64="):
        return [2, 2, "rt_b_f64_eq", None]
    elif al_equal(hn, "format-sexp"):
        return [1, 1, "rt_b_format_sexp", None]
    elif al_equal(hn, "ffi-ptr-add"):
        return [2, 2, "rt_ffi_ptr_add", "ffi"]
    elif al_equal(hn, "ffi-read-bytes"):
        return [2, 2, "rt_ffi_read_bytes", "ffi"]
    elif al_equal(hn, "ffi-write-bytes"):
        return [3, 3, "rt_ffi_write_bytes", "ffi"]
    elif al_equal(hn, "ffi-read-str"):
        return [2, 2, "rt_ffi_read_str", "ffi"]
    elif al_equal(hn, "ffi-read-cstr"):
        return [2, 2, "rt_ffi_read_cstr", "ffi"]
    elif al_equal(hn, "ffi-read-i64"):
        return [2, 2, "rt_ffi_read_i64", "ffi"]
    elif al_equal(hn, "ffi-read-i64-fx"):
        return [2, 2, "rt_ffi_read_i64_fx", "ffi"]
    elif al_equal(hn, "ffi-write-i64"):
        return [3, 3, "rt_ffi_write_i64", "ffi"]
    elif al_equal(hn, "ffi-read-i32"):
        return [2, 2, "rt_ffi_read_i32", "ffi"]
    elif al_equal(hn, "ffi-read-u32"):
        return [2, 2, "rt_ffi_read_u32", "ffi"]
    elif al_equal(hn, "ffi-write-i32"):
        return [3, 3, "rt_ffi_write_i32", "ffi"]
    elif al_equal(hn, "ffi-read-f64"):
        return [2, 2, "rt_ffi_read_f64", "ffi"]
    elif al_equal(hn, "ffi-write-f64"):
        return [3, 3, "rt_ffi_write_f64", "ffi"]
    elif al_equal(hn, "ffi-read-f32"):
        return [2, 2, "rt_ffi_read_f32", "ffi"]
    elif al_equal(hn, "ffi-write-f32"):
        return [3, 3, "rt_ffi_write_f32", "ffi"]
    elif al_equal(hn, "ffi-read-u32-be"):
        return [2, 2, "rt_ffi_read_u32_be", "ffi"]
    elif al_equal(hn, "ffi-write-u32-be"):
        return [3, 3, "rt_ffi_write_u32_be", "ffi"]
    elif al_equal(hn, "ffi-read-u64-be"):
        return [2, 2, "rt_ffi_read_u64_be", "ffi"]
    elif al_equal(hn, "ffi-write-u64-be"):
        return [3, 3, "rt_ffi_write_u64_be", "ffi"]
    elif al_equal(hn, "ffi-alloc-buf"):
        return [1, 1, "rt_ffi_alloc_buf", "ffi"]
    elif al_equal(hn, "ffi-free-buf"):
        return [2, 2, "rt_ffi_free_buf", "ffi"]
    elif al_equal(hn, "ffi-state-get"):
        return [0, 0, "rt_ffi_state_get", "ffi"]
    elif al_equal(hn, "ffi-state-set"):
        return [1, 1, "rt_ffi_state_set", "ffi"]
    elif al_equal(hn, "ffi-handle-new"):
        return [1, 1, "rt_ffi_handle_new", "ffi"]
    elif al_equal(hn, "ffi-handle-get"):
        return [1, 1, "rt_ffi_handle_get", "ffi"]
    elif al_equal(hn, "ffi-handle-set"):
        return [2, 2, "rt_ffi_handle_set", "ffi"]
    elif al_equal(hn, "ffi-handle-take"):
        return [1, 1, "rt_ffi_handle_take", "ffi"]
    elif al_equal(hn, "ffi-handle-put"):
        return [2, 2, "rt_ffi_handle_put", "ffi"]
    elif al_equal(hn, "ffi-handle-poison"):
        return [1, 1, "rt_ffi_handle_poison", "ffi"]
    elif al_equal(hn, "ffi-handle-free"):
        return [1, 1, "rt_ffi_handle_free", "ffi"]
    elif al_equal(hn, "ffi-handle-valid-p"):
        return [1, 1, "rt_ffi_handle_valid_p", "ffi"]
    elif al_equal(hn, "ffi-secret-alloc"):
        return [1, 1, "rt_ffi_secret_alloc", "ffi"]
    elif al_equal(hn, "ffi-zeroize!"):
        return [2, 2, "rt_ffi_zeroize", "ffi"]
    elif al_equal(hn, "ffi-read-u8"):
        return [2, 2, "rt_ffi_read_u8", "ffi"]
    elif al_equal(hn, "ffi-write-u8"):
        return [3, 3, "rt_ffi_write_u8", "ffi"]
    elif al_equal(hn, "ffi-memcpy"):
        return [3, 3, "rt_ffi_memcpy", "ffi"]
    elif al_equal(hn, "ffi-memset"):
        return [3, 3, "rt_ffi_memset", "ffi"]
    elif al_equal(hn, "ffi-find-json-special"):
        return [3, 3, "rt_ffi_find_json_special", "ffi"]
    elif al_equal(hn, "ffi-skip-json-ws"):
        return [3, 3, "rt_ffi_skip_json_ws", "ffi"]
    elif al_equal(hn, "ffi-span-eq"):
        return [3, 3, "rt_ffi_span_eq", "ffi"]
    elif al_equal(hn, "ffi-copy-at"):
        return [5, 5, "rt_ffi_copy_at", "ffi"]
    elif al_equal(hn, "ffi-scan-copy-json-str"):
        return [6, 6, "rt_ffi_scan_copy_json_str", "ffi"]
    elif al_equal(hn, "ffi-parse-i64-to"):
        return [5, 5, "rt_ffi_parse_i64_to", "ffi"]
    elif al_equal(hn, "ffi-parse-f64-to"):
        return [5, 5, "rt_ffi_parse_f64_to", "ffi"]
    elif al_equal(hn, "ffi-memeq"):
        return [5, 5, "rt_ffi_memeq", "ffi"]
    elif al_equal(hn, "ffi-read-leb128-to"):
        return [5, 5, "rt_ffi_read_leb128_to", "ffi"]
    elif al_equal(hn, "ffi-read-zigzag-to"):
        return [5, 5, "rt_ffi_read_zigzag_to", "ffi"]
    elif al_equal(hn, "ffi-read-zigzag-array"):
        return [5, 5, "rt_ffi_read_zigzag_array", "ffi"]
    elif al_equal(hn, "ffi-write-leb128"):
        return [4, 4, "rt_ffi_write_leb128", "ffi"]
    elif al_equal(hn, "ffi-write-zigzag"):
        return [4, 4, "rt_ffi_write_zigzag", "ffi"]
    elif al_equal(hn, "ffi-write-i64-dec"):
        return [4, 4, "rt_ffi_write_i64_dec", "ffi"]
    elif al_equal(hn, "ffi-write-zigzag-from"):
        return [5, 5, "rt_ffi_write_zigzag_from", "ffi"]
    elif al_equal(hn, "ffi-write-zigzag-array"):
        return [5, 5, "rt_ffi_write_zigzag_array", "ffi"]
    elif al_equal(hn, "ffi-read-f64-vec"):
        return [2, 2, "rt_ffi_read_f64_vec", "ffi"]
    elif al_equal(hn, "ffi-read-f64-vec-into!"):
        return [3, 3, "rt_ffi_read_f64_vec_into", "ffi"]
    elif al_equal(hn, "ffi-write-f64-vec"):
        return [3, 3, "rt_ffi_write_f64_vec", "ffi"]
    elif al_equal(hn, "ffi-read-i64-vec"):
        return [2, 2, "rt_ffi_read_i64_vec", "ffi"]
    elif al_equal(hn, "ffi-write-i64-vec"):
        return [3, 3, "rt_ffi_write_i64_vec", "ffi"]
    elif al_equal(hn, "ffi-f64-dot-ptr"):
        return [3, 3, "rt_ffi_f64_dot_ptr", "ffi"]
    elif al_equal(hn, "ffi-f64-dot-norm-ptr"):
        return [3, 3, "rt_ffi_f64_dot_norm_ptr", "ffi"]
    elif al_equal(hn, "cli-args"):
        return [0, 0, "rt_b_cli_args", "io"]
    elif al_equal(hn, "append-file"):
        return [2, 2, "rt_b_append_file", "fs-rw"]
    elif al_equal(hn, "fd-open"):
        return [3, 3, "rt_b_fd_open", "fs-rw"]
    elif al_equal(hn, "fd-close"):
        return [1, 1, "rt_b_fd_close", "fs-rw"]
    elif al_equal(hn, "fd-size"):
        return [1, 1, "rt_b_fd_size", "fs-ro"]
    elif al_equal(hn, "fd-pread"):
        return [3, 3, "rt_b_fd_pread", "fs-ro"]
    elif al_equal(hn, "fd-pwrite"):
        return [3, 3, "rt_b_fd_pwrite", "fs-rw"]
    elif al_equal(hn, "fd-write-append"):
        return [2, 2, "rt_b_fd_write_append", "fs-rw"]
    elif al_equal(hn, "fd-pread-u8"):
        return [3, 3, "rt_b_fd_pread_u8", "fs-ro"]
    elif al_equal(hn, "fd-pwrite-u8"):
        return [5, 5, "rt_b_fd_pwrite_u8", "fs-rw"]
    elif al_equal(hn, "fd-pwrite-u8-slice"):
        return [5, 5, "rt_b_fd_pwrite_u8", "fs-rw"]
    elif al_equal(hn, "crc32c-u8-vec"):
        return [4, 4, "rt_b_crc32c_u8_vec", None]
    elif al_equal(hn, "crc32c-str"):
        return [4, 4, "rt_b_crc32c_str", None]
    elif al_equal(hn, "crc32-ieee-u8-vec"):
        return [4, 4, "rt_b_crc32_ieee_u8_vec", None]
    elif al_equal(hn, "crc32-ieee-str"):
        return [4, 4, "rt_b_crc32_ieee_str", None]
    elif al_equal(hn, "adler32-update"):
        return [4, 4, "rt_b_adler32_update", None]
    elif al_equal(hn, "adler32-combine"):
        return [3, 3, "rt_b_adler32_combine", None]
    elif al_equal(hn, "fd-fdatasync"):
        return [1, 1, "rt_b_fd_fdatasync", "fs-rw"]
    elif al_equal(hn, "fd-ftruncate"):
        return [2, 2, "rt_b_fd_ftruncate", "fs-rw"]
    elif al_equal(hn, "fd-fallocate"):
        return [3, 3, "rt_b_fd_fallocate", "fs-rw"]
    elif al_equal(hn, "fd-fallocate-keep-size"):
        return [3, 3, "rt_b_fd_fallocate_keep_size", "fs-rw"]
    elif al_equal(hn, "fd-fsync-dir"):
        return [1, 1, "rt_b_fd_fsync_dir", "fs-rw"]
    elif al_equal(hn, "fd-flock"):
        return [2, 2, "rt_b_fd_flock", "fs-rw"]
    elif al_equal(hn, "fd-mmap-ro"):
        return [3, 3, "rt_b_fd_mmap_ro", "fs-ro"]
    elif al_equal(hn, "fd-munmap"):
        return [1, 1, "rt_b_fd_munmap", "fs-ro"]
    elif al_equal(hn, "fd-mmap-len"):
        return [1, 1, "rt_b_fd_mmap_len", "fs-ro"]
    elif al_equal(hn, "fd-mmap-read-u8"):
        return [3, 3, "rt_b_fd_mmap_read_u8", "fs-ro"]
    elif al_equal(hn, "fd-mmap-read-i64"):
        return [2, 2, "rt_b_fd_mmap_read_i64", "fs-ro"]
    elif al_equal(hn, "fd-mmap-read-i64-vec"):
        return [3, 3, "rt_b_fd_mmap_read_i64_vec", "fs-ro"]
    elif al_equal(hn, "fd-mmap-read-f64-vec"):
        return [3, 3, "rt_b_fd_mmap_read_f64_vec", "fs-ro"]
    elif al_equal(hn, "fd-mmap-read-i32-vec"):
        return [3, 3, "rt_b_fd_mmap_read_i32_vec", "fs-ro"]
    elif al_equal(hn, "fd-mmap-read-f32-vec"):
        return [3, 3, "rt_b_fd_mmap_read_f32_vec", "fs-ro"]
    elif al_equal(hn, "bytes-crc32c"):
        return [3, 3, "rt_b_bytes_crc32c", None]
    elif al_equal(hn, "bytes-to-i64-vec"):
        return [3, 3, "rt_b_bytes_to_i64_vec", None]
    elif al_equal(hn, "bytes-to-f64-vec"):
        return [3, 3, "rt_b_bytes_to_f64_vec", None]
    elif al_equal(hn, "bytes-to-i32-vec"):
        return [3, 3, "rt_b_bytes_to_i32_vec", None]
    elif al_equal(hn, "bytes-to-f32-vec"):
        return [3, 3, "rt_b_bytes_to_f32_vec", None]
    elif al_equal(hn, "bytes-from-tvec"):
        return [3, 3, "rt_b_bytes_from_tvec", None]
    elif al_equal(hn, "i32-vec-filter-range"):
        return [5, 5, "rt_b_i32_vec_filter_range", None]
    elif al_equal(hn, "f64-vec-filter-sel"):
        return [5, 5, "rt_b_f64_vec_filter_sel", None]
    elif al_equal(hn, "i32-vec-hist"):
        return [4, 4, "rt_b_i32_vec_hist", None]
    elif al_equal(hn, "f64-vec-scatter-add"):
        return [5, 5, "rt_b_f64_vec_scatter_add", None]
    elif al_equal(hn, "i64-vec-radix-part8"):
        return [4, 4, "rt_b_i64_vec_radix_part8", None]
    elif al_equal(hn, "i32-vec-pack-cond"):
        return [7, 7, "rt_b_i32_vec_pack_cond", None]
    elif al_equal(hn, "i64-vec-count-distinct-sel"):
        return [2, 2, "rt_b_i64_vec_count_distinct_sel", None]
    elif al_equal(hn, "i64-vec-hash-sum"):
        return [4, 4, "rt_b_i64_vec_hash_sum", None]
    elif al_equal(hn, "f64-vec-mul-add1"):
        return [3, 3, "rt_b_f64_vec_mul_add1", None]
    elif al_equal(hn, "f64-vec-scatter-add2"):
        return [6, 6, "rt_b_f64_vec_scatter_add2", None]
    elif al_equal(hn, "i32-vec-filter-sel"):
        return [4, 4, "rt_b_i32_vec_filter_sel", None]
    elif al_equal(hn, "f64-vec-dot-sel"):
        return [3, 3, "rt_b_f64_vec_dot_sel", None]
    elif al_equal(hn, "i32-vec-mask-range"):
        return [5, 5, "rt_b_i32_vec_mask_range", None]
    elif al_equal(hn, "f64-vec-mask-filter"):
        return [6, 6, "rt_b_f64_vec_mask_filter", None]
    elif al_equal(hn, "f64-vec-mask-dot"):
        return [4, 4, "rt_b_f64_vec_mask_dot", None]
    elif al_equal(hn, "__xa_b_f64"):
        return [1, 1, "rt_b_f64", None]
    elif al_equal(hn, "__xa_slice_chk"):
        return [3, 3, "rt_slice_chk", None]
    elif al_equal(hn, "__xa_str_range_to_str"):
        return [3, 3, "rt_str_range_to_str", None]
    elif al_equal(hn, "__xa_str_range_to_sym"):
        return [3, 3, "rt_str_range_to_sym", None]
    elif al_equal(hn, "__xa_map_get_str_range"):
        return [4, 4, "rt_map_get_str_range", None]
    elif al_equal(hn, "__xa_str_range_eq"):
        return [4, 4, "rt_str_range_eq", None]
    else:
        return al_or(xa_air_l_rt_builtin_eb(hn), lambda: xa_air_l_w13_fp_builtin(hn))

# Returns `(list min-args max-args rt-name cap-or-nil)` for `mut-bytes-*` builtins, else nil.
# local
def xa_air_l_rt_builtin_mb(hn):
    if al_equal(hn, "mut-bytes-len"):
        return [1, 1, "rt_mut_bytes_len", None]
    elif al_equal(hn, "mut-bytes-u8-at"):
        return [2, 2, "rt_mut_bytes_u8_at", None]
    elif al_equal(hn, "mut-bytes-u16-at"):
        return [2, 2, "rt_mut_bytes_u16_at", None]
    elif al_equal(hn, "mut-bytes-u32-at"):
        return [2, 2, "rt_mut_bytes_u32_at", None]
    elif al_equal(hn, "mut-bytes-i64-at"):
        return [2, 2, "rt_mut_bytes_i64_at", None]
    elif al_equal(hn, "mut-bytes-set-u8!"):
        return [3, 3, "rt_mut_bytes_set_u8", None]
    elif al_equal(hn, "mut-bytes-set-u16!"):
        return [3, 3, "rt_mut_bytes_set_u16", None]
    elif al_equal(hn, "mut-bytes-set-u32!"):
        return [3, 3, "rt_mut_bytes_set_u32", None]
    elif al_equal(hn, "mut-bytes-set-i64!"):
        return [3, 3, "rt_mut_bytes_set_i64", None]
    elif al_equal(hn, "mut-bytes-fill!"):
        return [4, 4, "rt_mut_bytes_fill", None]
    elif al_equal(hn, "mut-bytes-copy-from!"):
        return [5, 5, "rt_mut_bytes_copy_from", None]
    elif al_equal(hn, "mut-bytes-swizzle4!"):
        return [6, 6, "rt_mut_bytes_swizzle4", None]
    elif al_equal(hn, "mut-bytes-color-conv!"):
        return [9, 9, "rt_mut_bytes_color_conv", None]
    elif al_equal(hn, "mut-bytes-png-unfilter-row!"):
        return [9, 9, "rt_mut_bytes_png_unfilter", None]
    elif al_equal(hn, "mut-bytes-yuv420-to-rgba!"):
        return [9, 9, "rt_mut_bytes_yuv420_to_rgba", None]
    else:
        return None

# Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte in `109..114` (`m`..`r`), else nil.
def xa_air_l_rt_builtin_mid(hn):
    if al_truthy(string_eq_at(hn, 0, "mut-bytes-")):
        return xa_air_l_rt_builtin_mb(hn)
    elif al_equal(hn, "nth"):
        return [2, 2, "rt_b_nth", None]
    elif al_equal(hn, "put"):
        return [3, 3, "rt_b_put", None]
    elif al_equal(hn, "reverse"):
        return [1, 1, "rt_b_reverse", None]
    elif al_equal(hn, "member"):
        return [2, 2, "rt_b_member", None]
    elif al_equal(hn, "make-map"):
        return [0, 0, "rt_b_make_map", None]
    elif al_equal(hn, "map-has"):
        return [2, 2, "rt_b_map_has", None]
    elif al_equal(hn, "map-del"):
        return [2, 2, "rt_b_map_del", None]
    elif al_equal(hn, "map-len"):
        return [1, 1, "rt_b_map_len", None]
    elif al_equal(hn, "map-keys"):
        return [1, 1, "rt_b_map_keys", None]
    elif al_equal(hn, "map-from-pairs"):
        return [1, 1, "rt_b_map_from_pairs", None]
    elif al_equal(hn, "map-merge"):
        return [2, 2, "rt_b_map_merge", None]
    elif al_equal(hn, "map-fold"):
        return [3, 3, "rt_b_map_fold", None]
    elif al_equal(hn, "number-to-string"):
        return [1, 1, "rt_b_number_to_string", None]
    elif al_equal(hn, "numberp"):
        return [1, 1, "rt_b_numberp", None]
    elif al_equal(hn, "parse-lisp"):
        return [1, 1, "rt_b_parse_lisp", None]
    elif al_equal(hn, "print"):
        return [0, -1, "rt_b_print", "io"]
    elif al_equal(hn, "print-err"):
        return [0, -1, "rt_b_print_err", "io"]
    elif al_equal(hn, "read-line"):
        return [0, 0, "rt_b_read_line", "io"]
    elif al_equal(hn, "proc-spawn"):
        return [1, 1, "rt_b_proc_spawn", "exec"]
    elif al_equal(hn, "proc-write"):
        return [2, 2, "rt_b_proc_write", "exec"]
    elif al_equal(hn, "proc-read-line"):
        return [1, 1, "rt_b_proc_read_line", "exec"]
    elif al_equal(hn, "proc-wait"):
        return [1, 1, "rt_b_proc_wait", "exec"]
    elif al_equal(hn, "read-file"):
        return [1, 1, "rt_b_read_file", "fs-ro"]
    else:
        return None

# Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `>= 115` (`s`..`z`), else nil.
def xa_air_l_rt_builtin_hi(hn):
    if al_equal(hn, "str"):
        return [1, 1, "rt_b_str", None]
    elif al_equal(hn, "sym"):
        return [1, 1, "rt_b_sym", None]
    elif (al_equal(hn, "sub") or al_equal(hn, "substring")):
        return [3, 3, "rt_b_substring", None]
    elif al_equal(hn, "symbol-to-string"):
        return [1, 1, "rt_b_symbol_to_string", None]
    elif al_equal(hn, "string-downcase"):
        return [1, 1, "rt_b_string_downcase", None]
    elif al_equal(hn, "string-to-symbol"):
        return [1, 1, "rt_b_string_to_symbol", None]
    elif al_equal(hn, "string-to-number"):
        return [1, 1, "rt_b_string_to_number", None]
    elif al_equal(hn, "string-ref"):
        return [2, 2, "rt_b_string_ref", None]
    elif al_equal(hn, "string-find"):
        return [3, 3, "rt_b_string_find", None]
    elif al_equal(hn, "string-eq-at"):
        return [3, 3, "rt_b_string_eq_at", None]
    elif al_equal(hn, "string-join"):
        return [2, 2, "rt_b_string_join", None]
    elif al_equal(hn, "sha256"):
        return [1, 1, "rt_b_sha256", None]
    elif al_equal(hn, "sys-argv"):
        return [0, 0, "rt_b_sys_argv", "io"]
    elif al_equal(hn, "sys-time-ns"):
        return [0, 0, "rt_b_sys_time_ns", "io"]
    elif al_equal(hn, "sys-wall-seconds"):
        return [0, 0, "rt_b_sys_wall_seconds", "io"]
    elif al_equal(hn, "sys-random-bytes"):
        return [1, 1, "rt_b_sys_random_bytes", "fs-ro"]
    elif al_equal(hn, "secret-slot-random"):
        return [1, 1, "rt_b_secret_slot_random", "fs-ro"]
    elif al_equal(hn, "secret-slot-from-ffi"):
        return [2, 2, "rt_b_secret_slot_from_ffi", "ffi"]
    elif al_equal(hn, "sys-fd-read-ptr"):
        return [3, 3, "rt_b_sys_fd_read_ptr", "io+ffi"]
    elif al_equal(hn, "sys-fd-read-exact-ptr"):
        return [3, 3, "rt_b_sys_fd_read_exact_ptr", "io+ffi"]
    elif al_equal(hn, "sys-fd-write-ptr"):
        return [3, 3, "rt_b_sys_fd_write_ptr", "io+ffi"]
    elif al_equal(hn, "sys-fd-read-bytes"):
        return [2, 2, "rt_b_sys_fd_read_bytes", "io+fs-ro"]
    elif al_equal(hn, "sys-fd-write-bytes"):
        return [4, 4, "rt_b_sys_fd_write_bytes", "io+fs-rw"]
    elif al_equal(hn, "write-file"):
        return [2, 2, "rt_b_write_file", "fs-rw"]
    elif al_equal(hn, "write-stdout"):
        return [1, 1, "rt_b_write_stdout", "io"]
    elif al_equal(hn, "xa-try"):
        return [1, 1, "rt_b_xa_try", "try"]
    elif al_equal(hn, "uring-probe"):
        return [0, 0, "rt_b_uring_probe", "fs-ro"]
    elif al_equal(hn, "uring-batch-pwrite-sync"):
        return [4, 4, "rt_b_uring_batch_pwrite_sync", "fs-rw"]
    elif al_equal(hn, "uring-batch-pread-u8"):
        return [3, 3, "rt_b_uring_batch_pread_u8", "fs-ro"]
    elif al_equal(hn, "uring-open"):
        return [1, 1, "rt_b_uring_open", "fs-ro"]
    elif al_equal(hn, "uring-close"):
        return [1, 1, "rt_b_uring_close", "fs-ro"]
    elif al_equal(hn, "uring-ring-pwrite-sync"):
        return [5, 5, "rt_b_uring_ring_pwrite_sync", "fs-rw"]
    elif al_equal(hn, "uring-ring-pread-u8"):
        return [4, 4, "rt_b_uring_ring_pread_u8", "fs-ro"]
    else:
        return None

# Returns `(list min-args max-args rt-name cap-or-nil)` or nil, dispatched by first character before general fallback.
def xa_air_l_rt_builtin(hn):
    c0 = (al_at(hn, 0) if (stringp(hn) and (al_len(hn) > 0)) else 0)
    hit = (xa_air_l_rt_builtin_lo(hn) if (c0 < 109) else (xa_air_l_rt_builtin_mid(hn) if (c0 < 115) else xa_air_l_rt_builtin_hi(hn)))
    if (not (hit is None)):
        return hit
    else:
        bi = xa_builtin_info(hn)
        if (bi is None):
            return None
        else:
            ar = nth(0, bi)
            rt = nth(1, bi)
            rng = xa_builtin_arity_range(hn, ar)
            cap = xa_op_required_cap(hn)
            return [head(rng), tail(rng), rt, cap]

# Left-fold a variadic arithmetic operator over evaluated SSA operands using binary AIR-H instructions.
def xa_air_l_fold_binop_loop(op, acc, vnames, st):
    if (vnames is None):
        return cons(acc, st)
    else:
        r = xa_air_l_emit1("v", "val", op, [[sym("var"), acc], [sym("var"), head(vnames)]], st)
        return xa_air_l_fold_binop_loop(op, head(r), tail(vnames), tail(r))

# Fold the third and later operands of a direct +, - or * call, tagging each step `(attr vfold t)` so its cold path
# (rt_add2_fold / rt_sub2_fold / rt_mul2_fold) raises alien-eval's f64-fold diagnostic for a non-f64 operand.
def xa_air_l_fold_arith_loop(op, acc, vnames, st):
    if (vnames is None):
        return cons(acc, st)
    else:
        r = xa_air_l_emit1_attrs("v", "val", op, [[sym("var"), acc], [sym("var"), head(vnames)]], [["vfold", True]], st)
        return xa_air_l_fold_arith_loop(op, head(r), tail(vnames), tail(r))

# Left-fold a direct 2+ operand +, - or *: the first binary step is a plain AIR-H op (so (+ 1.5 2) still raises
# "Expected integer") and every later step continues the fold through xa-air-l-fold-arith-loop.
def xa_air_l_fold_arith(op, vnames, st):
    r = xa_air_l_emit1("v", "val", op, [[sym("var"), head(vnames)], [sym("var"), head(tail(vnames))]], st)
    return xa_air_l_fold_arith_loop(op, head(r), tail(tail(vnames)), tail(r))

# Right-fold reversed evaluated element SSA values into a linked list via `h.cons` instructions.
def xa_air_l_build_list_loop(rev_vs, tail_v, st):
    if (rev_vs is None):
        return cons(tail_v, st)
    else:
        r = xa_air_l_emit1("p", "val", "h.cons", [[sym("var"), head(rev_vs)], [sym("var"), tail_v]], st)
        return xa_air_l_build_list_loop(tail(rev_vs), head(r), tail(r))

# Sequentially insert evaluated key/value SSA pairs into a map via `h.map.put` instructions.
def xa_air_l_build_map_loop(vs, cur_m, st):
    if (vs is None):
        return cons(cur_m, st)
    else:
        k = head(vs)
        v = nth(1, vs)
        r = xa_air_l_emit1("m", "val", "h.map.put", [[sym("var"), cur_m], [sym("var"), k], [sym("var"), v]], st)
        return xa_air_l_build_map_loop(tail(tail(vs)), head(r), tail(r))

# Validate parallel `let` bindings for syntactic well-formedness and duplicate variable names.
def xa_air_l_check_let_binds(bs, seen):
    if (bs is None):
        return xa_air_ok(True)
    else:
        bn = xa_air_l_let_bind_name(head(bs))
        if (bn is None):
            return xa_air_err("air-lower: malformed let binding")
        else:
            nm = head(bn)
            if al_truthy(xa_sb_has_p(nm, seen)):
                return xa_air_err(("air-lower: duplicate let binding " + nm))
            else:
                return xa_air_l_check_let_binds(tail(bs), xa_sb_put(nm, True, seen))

# Validate `mv-let`/`bind` target variable symbols, rejecting non-symbols and duplicates.
def xa_air_l_check_mv_vars(vars, seen):
    if (vars is None):
        return xa_air_ok(True)
    else:
        v = head(vars)
        if (not symbolp(v)):
            return xa_air_err("air-lower: mv-let/bind target must be symbol")
        else:
            nm = xa_air_l_var_sym_str(v)
            if (nm is None):
                return xa_air_err("air-lower: invalid mv-let/bind variable")
            elif al_truthy(xa_sb_has_p(nm, seen)):
                return xa_air_err(("air-lower: duplicate mv-let/bind variable " + nm))
            else:
                return xa_air_l_check_mv_vars(tail(vars), xa_sb_put(nm, True, seen))

# Resolve an environment entry to its current SSA variable name, dereferencing `(mut key)` slots via state.
def xa_air_l_lookup_var(vh, st):
    if (pairp(vh) and al_eq(head(vh), sym("mut"))):
        return xa_sb_get_val(nth(1, vh), xa_air_l_st_mutvals(st))
    else:
        return vh

# Bind a lexical variable in the environment, allocating a threaded `(mut key)` slot when the name is
# mutated by `__xa_setq`.
def xa_air_l_bind_lex(nm, ssa_var, env, st0):
    st_d = (st0 if (xa_air_l_st_dbg(st0) is None) else xa_dws_l_record_local(st0, nm, ssa_var))
    st = (st_d if (xa_air_l_st_fbip(st_d) is None) else xa_air_l_uniq_bind(st_d, nm, ssa_var))
    sq = xa_air_l_st_setqnames(st)
    if ((sq is None) or (xa_sb_has_p(nm, sq) is None)):
        return cons(xa_sb_put(nm, ssa_var, env), st)
    else:
        mid = xa_air_l_st_mutid(st)
        mkey = (nm + ("@" + number_to_string(mid)))
        nenv = xa_sb_put(nm, [sym("mut"), mkey], env)
        st1 = xa_air_l_st_set_mut(st, xa_append_fast(xa_air_l_st_mutkeys(st), [mkey]), xa_sb_put(mkey, ssa_var, xa_air_l_st_mutvals(st)), al_wrap((mid + 1)))
        return cons(nenv, st1)

# Commit all evaluated parallel `let` bindings into the lexical environment and mutable-variable state.
def xa_air_l_bind_parallel_env_st(pairs, env, st):
    if (pairs is None):
        return cons(env, st)
    else:
        p = head(pairs)
        br = xa_air_l_bind_lex(head(p), tail(p), env, st)
        return xa_air_l_bind_parallel_env_st(tail(pairs), head(br), tail(br))

# Bind `mv-let`/`bind` target variables to produced SSA values, threading mutable slots for `setq`-assigned names.
def xa_air_l_bind_mv_env_st(vars, vnames, env, st):
    if (vars is None):
        return cons(env, st)
    else:
        nm = xa_air_l_var_sym_str(head(vars))
        if (nm is None):
            return xa_air_l_bind_mv_env_st(tail(vars), tail(vnames), env, st)
        else:
            br = xa_air_l_bind_lex(nm, head(vnames), env, st)
            return xa_air_l_bind_mv_env_st(tail(vars), tail(vnames), head(br), tail(br))

# Bind a list of `(name . ssa-var)` pairs directly into an immutable lexical environment.
def xa_air_l_bind_parallel_env(pairs, env):
    if (pairs is None):
        return env
    else:
        p = head(pairs)
        return xa_air_l_bind_parallel_env(tail(pairs), xa_sb_put(head(p), tail(p), env))

# Bind target variable symbols to SSA value names directly into an immutable lexical environment.
def xa_air_l_bind_mv_env(vars, vnames, env):
    if (vars is None):
        return env
    else:
        nm = xa_air_l_var_sym_str(head(vars))
        if (nm is None):
            return xa_air_l_bind_mv_env(tail(vars), tail(vnames), env)
        else:
            return xa_air_l_bind_mv_env(tail(vars), tail(vnames), xa_sb_put(nm, head(vnames), env))

# Collect `(var <ssa>)` branch arguments for an ordered list of active mutable-variable keys.
def xa_air_l_mut_blk_args_keys(mkeys, mvals, acc):
    if (mkeys is None):
        return reverse(acc)
    else:
        mv = xa_sb_get_val(head(mkeys), mvals)
        return xa_air_l_mut_blk_args_keys(tail(mkeys), mvals, cons([sym("var"), ("" if (mv is None) else mv)], acc))

# Collect implicit branch arguments for all currently active mutable variables in state.
def xa_air_l_mut_blk_args(st):
    mkeys = xa_air_l_st_mutkeys(st)
    if (mkeys is None):
        return None
    else:
        return xa_air_l_mut_blk_args_keys(mkeys, xa_air_l_st_mutvals(st), None)

# Rebind active mutable-variable keys to the fresh SSA block parameters of a newly opened block.
def xa_air_l_put_mut_params(mkeys, mpnames, mvals):
    if ((mkeys is None) or (mpnames is None)):
        return mvals
    else:
        return xa_air_l_put_mut_params(tail(mkeys), tail(mpnames), xa_sb_put(head(mkeys), head(mpnames), mvals))

# Open a basic block and append fresh SSA block parameters for all active mutable variables.
def xa_air_l_open_blk_mut(bname, bparams, battrs, st):
    mkeys = xa_air_l_st_mutkeys(st)
    if (mkeys is None):
        return xa_air_l_open_blk(bname, bparams, battrs, st)
    else:
        vr = xa_air_l_fresh_vals_loop("mv_", xa_list_len(mkeys), st, None)
        mpnames = head(vr)
        st1 = tail(vr)
        mparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(mpnames, None), None)
        nmvals = xa_air_l_put_mut_params(mkeys, mpnames, xa_air_l_st_mutvals(st1))
        st2 = xa_air_l_st_set_mut(st1, mkeys, nmvals, xa_air_l_st_mutid(st1))
        return xa_air_l_open_blk(bname, xa_append_fast(bparams, mparams), battrs, st2)

# Build an unconditional `jump` terminator forwarding explicit arguments plus all active
# mutable-variable SSA values.
def xa_air_l_jump_term(target, arg_vars, st):
    vargs = xa_air_l_map_vars(arg_vars, None)
    margs = xa_air_l_mut_blk_args(st)
    return xa_air_mk_term(
        "jump",
        [[sym("blk-ref"), target, (vargs if (margs is None) else xa_append_fast(vargs, margs))]],
        None,
        None
    )

# Build a conditional `br` terminator forwarding all active mutable-variable SSA values along both branches.
def xa_air_l_br_term(cvar, t_blk, f_blk, st):
    margs = xa_air_l_mut_blk_args(st)
    return xa_air_mk_term(
        "br",
        [[sym("var"), cvar], [sym("blk-ref"), t_blk, margs], [sym("blk-ref"), f_blk, margs]],
        None,
        None
    )

# Carry a known-struct proof (see `xa-air-l-sacc-note`) from SSA value `v` to its refinement `nv`.
def xa_air_l_sacc_copy(v, nv, st):
    km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)
    hit = (None if (km is None) else xa_sb_get_val(xa_air_l_sacc_key(v), km))
    if pairp(hit):
        return xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(xa_air_l_sacc_key(nv), hit, km))
    else:
        return st

# Emit an `h.refine` flow-sensitive type narrowing instruction at a branch target and rebind the refined variable
# (the fixnum kind is the bare `fix` fact; every other predicate kind is a `(kind K)` fact). The refinement is the same
# object, so it inherits the variable's ownership and known-struct facts (`xa-air-l-s1-km-copy`): a raw f64/i64 struct
# parameter its own body-wrapping guard refines keeps its unchecked, unboxed field reads.
def xa_air_l_apply_refine(bname, ref_info, env, st):
    if ((not (ref_info is None)) and al_equal(bname, nth(0, ref_info))):
        sym_2 = nth(1, ref_info)
        orig_v = nth(2, ref_info)
        kind = nth(3, ref_info)
        rr = xa_air_l_emit1((sym_2 + "_r"), "val", "h.refine", [[sym("var"), orig_v], [sym("imm-fact"), ("fix" if al_equal(kind, "fix") else ["kind", kind])]], st)
        return cons(
            xa_sb_put(sym_2, head(rr), env),
            xa_air_l_refine_own_copy(sym_2, orig_v, head(rr), xa_air_l_s1_km_copy(orig_v, head(rr), tail(rr)))
        )
    else:
        return cons(env, st)

# Emit `h.check` runtime guards for each non-nil parameter guard slot on a self-tail-call edge so
# recursive iterations enforce declared scalar parameter types identically to function entry. A descriptor
# with no single AIR kind (the `int` union) re-enforces through the same member chain function entry uses.
def xa_air_l_apply_pguards_loop(vnames, pguards, st, acc):
    if ((vnames is None) or (pguards is None)):
        return cons(xa_rev_prepend(acc, vnames), st)
    elif (head(pguards) is None):
        return xa_air_l_apply_pguards_loop(tail(vnames), tail(pguards), st, cons(head(vnames), acc))
    elif stringp(xa_air_l_gk_expand(head(pguards))):
        r = xa_air_l_emit1("pg", "val", "h.check", [[sym("imm-kind"), xa_air_l_gk_expand(head(pguards))], [sym("var"), head(vnames)]], st)
        return xa_air_l_apply_pguards_loop(tail(vnames), tail(pguards), tail(r), cons(head(r), acc))
    else:
        r = xa_air_l_emit_one_retguard_nonopt(head(vnames), xa_air_l_gk_expand(head(pguards)), st)
        return xa_air_l_apply_pguards_loop(tail(vnames), tail(pguards), tail(r), cons(head(r), acc))

# Build a plain conditional `br` terminator without mutable-variable block arguments for local guard checks.
def xa_air_l_emit_br_plain(cvar, t_blk, f_blk):
    return xa_air_mk_term(
        "br",
        [[sym("var"), cvar], [sym("blk-ref"), t_blk, None], [sym("blk-ref"), f_blk, None]],
        None,
        None
    )

# Branch to `bok` iff `v` is a plain tag-5 boxed vector (subtag 104 only, rejecting raw structs 120/152), else `btr`.
# The vec-family test goes through `h.is`, whose own header read is lowered in H->L (so no AIR-H kind window
# applies), and the subtag read is taken through an `h.refine (kind vec)` justified by that test, keeping the
# `-5` offset in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint fact such as `(kind pair)`.
def xa_air_l_emit_plain_vec_guard_br(v, bok, btr, st):
    kr = xa_air_l_emit1("pvk", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), v]], st)
    bh = xa_air_l_fresh_blk("pvh_", tail(kr))
    st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), head(bh), btr), tail(bh))
    st2 = xa_air_l_open_blk(head(bh), None, None, st1)
    vvr = xa_air_l_emit1("pvv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2)
    hdr = xa_air_l_emit1("pvhd", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), -5]], tail(vvr))
    subr = xa_air_l_emit1("pvsb", "i64", "l.and", [[sym("var"), head(hdr)], [sym("imm-i"), 248]], tail(hdr))
    i104 = xa_air_l_emit1("pv104", "b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104]], tail(subr))
    return xa_air_l_close_blk(xa_air_l_emit_br_plain(head(i104), bok, btr), tail(i104))

# Mint a guard's success block, reusing the caller's block when a union member supplies one.
def xa_air_l_guard_ok_blk(pfx, bok0, st):
    if (bok0 is None):
        return xa_air_l_fresh_blk(pfx, st)
    else:
        return cons(bok0, st)

# Mint a guard's failure block: the caller's next-member block for a union member, else a private trap block.
def xa_air_l_guard_fail_blk(pfx, bfail, st):
    if (bfail is None):
        return xa_air_l_fresh_blk(pfx, st)
    else:
        return cons(bfail, st)

# Close a guard emitted in trapping mode by raising `Type error` on the cold failure block and opening the
# success block; a union member (non-nil `bfail`) leaves both blocks to the chain that owns them.
def xa_air_l_finish_guard_blks(bok, btr, bfail, st):
    if (bfail is None):
        __th_1 = st
        __th_2 = xa_air_l_open_blk(btr, None, ["cold"], __th_1)
        __th_3 = xa_air_l_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), "type"]], None, None), __th_2)
        return xa_air_l_open_blk(bok, None, None, __th_3)
    else:
        return st

# Emit a runtime return guard validating a `(tuple ...)` plain boxed vector (subtag 104) of exact length `n`.
# `bok0`/`bfail` are nil for a standalone guard (own success block, trap on failure) and name the chain's
# blocks when this is one member of a `(or ...)` union guard.
def xa_air_l_emit_tup_retguard(v, n, bok0, bfail, st):
    bl = xa_air_l_fresh_blk("tgl_", st)
    okr = xa_air_l_guard_ok_blk("tgok_", bok0, tail(bl))
    trr = xa_air_l_guard_fail_blk("tgtr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    if (n is None):
        __th_1 = xa_air_l_emit_plain_vec_guard_br(v, bok, btr, tail(trr))
        __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
        return cons(v, __th_2)
    else:
        st1 = xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr))
        st2 = xa_air_l_open_blk(head(bl), None, None, st1)
        vvr = xa_air_l_emit1("tgv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2)
        lnr = xa_air_l_emit1("tgln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), 3]], tail(vvr))
        lck = xa_air_l_emit1("tglk", "b1", "l.eq", [[sym("var"), head(lnr)], [sym("imm-i"), n]], tail(lnr))
        __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), bok, btr), tail(lck))
        __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
        return cons(head(vvr), __th_2)

# Emit a runtime return guard validating a Wave-T9B length-indexed typed vector (`f64-vec` .. `u8-vec`) of
# exact length `n`: the AIR kind test, then the element count the header stores at +3. The count load runs on
# the refined value, so its offset stays inside that kind's layout window for `xa-air-verify-mod`.
# `bok0`/`bfail` are nil for a standalone guard and name the chain's blocks inside a `(or ...)` union guard.
def xa_air_l_emit_tvec_retguard(v, kind, n, bok0, bfail, st):
    bl = xa_air_l_fresh_blk("tvl_", st)
    okr = xa_air_l_guard_ok_blk("tvok_", bok0, tail(bl))
    trr = xa_air_l_guard_fail_blk("tvtr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    kr = xa_air_l_emit1("tvk", "b1", "h.is", [[sym("imm-kind"), kind], [sym("var"), v]], tail(trr))
    st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), head(bl), btr), tail(kr))
    st2 = xa_air_l_open_blk(head(bl), None, None, st1)
    vvr = xa_air_l_emit1("tvv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", kind]]], st2)
    lnr = xa_air_l_emit1("tvln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), 3]], tail(vvr))
    lck = xa_air_l_emit1("tvlk", "b1", "l.eq", [[sym("var"), head(lnr)], [sym("imm-i"), n]], tail(lnr))
    __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), bok, btr), tail(lck))
    __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
    return cons(head(vvr), __th_2)

# Emit a runtime guard validating an ADT value: a plain boxed vector whose slot-0 fixnum tag lies in
# `[base, base + nvars)`. Returns the `vec`-refined value so field reads inside the guarded region stay in bounds.
def xa_air_l_emit_adt_retguard(v, base, nvars, bok0, bfail, st):
    bl = xa_air_l_fresh_blk("agl_", st)
    bt = xa_air_l_fresh_blk("agt_", tail(bl))
    blo = xa_air_l_fresh_blk("aglo_", tail(bt))
    bhi = xa_air_l_fresh_blk("aghi_", tail(blo))
    okr = xa_air_l_guard_ok_blk("agok_", bok0, tail(bhi))
    trr = xa_air_l_guard_fail_blk("agtr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    st1 = xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr))
    st2 = xa_air_l_open_blk(head(bl), None, None, st1)
    vvr = xa_air_l_emit1("agv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2)
    lnr = xa_air_l_emit1("agln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), 3]], tail(vvr))
    lck = xa_air_l_emit1("aglk", "b1", "l.ge", [[sym("var"), head(lnr)], [sym("imm-i"), 1]], tail(lnr))
    st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), head(bt), btr), tail(lck))
    st4 = xa_air_l_open_blk(head(bt), None, None, st3)
    t0r = xa_air_l_emit1("agtg", "val", "l.load", [[sym("imm-type"), "val"], [sym("var"), head(vvr)], [sym("imm-i"), 11]], st4)
    fkr = xa_air_l_emit1("agfk", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), head(t0r)]], tail(t0r))
    st5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(fkr), head(blo), btr), tail(fkr))
    st6 = xa_air_l_open_blk(head(blo), None, None, st5)
    tfr = xa_air_l_emit1("agtf", "val", "h.refine", [[sym("var"), head(t0r)], [sym("imm-fact"), "fix"]], st6)
    cbr = xa_air_l_emit_int(base, tail(tfr))
    g1r = xa_air_l_emit1("agg1", "b1", "h.fx.ge", [[sym("var"), head(tfr)], [sym("var"), head(cbr)]], tail(cbr))
    st7 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(g1r), head(bhi), btr), tail(g1r))
    st8 = xa_air_l_open_blk(head(bhi), None, None, st7)
    cer = xa_air_l_emit_int(al_wrap((base + nvars)), st8)
    g2r = xa_air_l_emit1("agg2", "b1", "h.fx.lt", [[sym("var"), head(tfr)], [sym("var"), head(cer)]], tail(cer))
    __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(g2r), bok, btr), tail(g2r))
    __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
    return cons(head(vvr), __th_2)

# Emit a runtime guard validating a boxed (`struct`) or raw (`raw-f64-struct` / `raw-i64-struct`) struct value:
# its kind, its exact field count, and its slot-0 tag symbol. The field reads go through an `h.refine` justified
# by the kind test just branched on, so the header and slot offsets stay in bounds for `xa-air-verify-mod` even
# when `v` still carries a disjoint fact such as `(kind pair)` (a union member sees exactly that).
def xa_air_l_emit_struct_retguard(v, gk, bok0, bfail, st):
    is_boxed = al_eq(head(gk), sym("struct"))
    kstr = ("raw-f64-struct" if al_eq(head(gk), sym("raw-f64-struct")) else ("raw-i64-struct" if al_eq(head(gk), sym("raw-i64-struct")) else "vec"))
    nf = nth(1, gk)
    tsym_str = nth(2, gk)
    bl = xa_air_l_fresh_blk("sgl_", st)
    bt = xa_air_l_fresh_blk("sgt_", tail(bl))
    okr = xa_air_l_guard_ok_blk("sgok_", bok0, tail(bt))
    trr = xa_air_l_guard_fail_blk("sgtr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    st1 = (
        xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr))
        if al_truthy(is_boxed)
        else (
            lambda kr:
                xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), head(bl), btr), tail(kr))
        )(xa_air_l_emit1("sgk", "b1", "h.is", [[sym("imm-kind"), kstr], [sym("var"), v]], tail(trr)))
    )
    st2 = xa_air_l_open_blk(head(bl), None, None, st1)
    vvr = xa_air_l_emit1("sgv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", kstr]]], st2)
    sv = head(vvr)
    raw_p = al_bool((not al_eq(head(gk), sym("struct"))))
    lck = (
        (
            lambda hdr:
                (
                    lambda szr:
                        xa_air_l_emit1("sglk", "b1", "l.eq", [[sym("var"), head(szr)], [sym("imm-i"), al_wrap((8 * al_wrap((nf + 2))))]], tail(szr))
                )(xa_air_l_emit1("sgsz", "i64", "l.shr", [[sym("var"), head(hdr)], [sym("imm-i"), 8]], tail(hdr)))
        )(xa_air_l_emit1("sghd", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), -5]], tail(vvr)))
        if al_truthy(raw_p)
        else (
            lambda lnr:
                xa_air_l_emit1("sglk", "b1", "l.eq", [[sym("var"), head(lnr)], [sym("imm-i"), al_wrap((nf + 1))]], tail(lnr))
        )(xa_air_l_emit1("sgln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), 3]], tail(vvr)))
    )
    st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), head(bt), btr), tail(lck))
    st4 = xa_air_l_open_blk(head(bt), None, None, st3)
    t0r = xa_air_l_emit1("sgt0", "val", "l.load", [[sym("imm-type"), "val"], [sym("var"), sv], [sym("imm-i"), (3 if al_truthy(raw_p) else 11)]], st4)
    tgr = xa_air_l_quote_eval(string_to_symbol(tsym_str), tail(t0r))
    tck = xa_air_l_emit1("sgtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr))
    __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tck), bok, btr), tail(tck))
    __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
    return cons(sv, __th_2)

# Emit one non-optional return-type guard (scalar `h.check`, boxed/raw struct, ADT, `pvec`, `tup`, or `(or ...)`
# union) on `v`; a nested `(opt ...)` descriptor goes back through the nullable wrapper.
def xa_air_l_emit_one_retguard_nonopt(v, gk0, st):
    gk = xa_air_l_gk_expand(gk0)
    if stringp(gk):
        return xa_air_l_emit1("rg", "val", "h.check", [[sym("imm-kind"), gk], [sym("var"), v]], st)
    elif al_truthy(xa_air_l_gk_or_p(gk)):
        return xa_air_l_emit_or_retguard(v, tail(gk), st)
    elif (pairp(gk) and al_eq(head(gk), sym("opt"))):
        return xa_air_l_emit_one_retguard(v, gk, st)
    elif (pairp(gk) and al_eq(head(gk), sym("adt"))):
        return xa_air_l_emit_adt_retguard(v, nth(1, gk), nth(2, gk), None, None, st)
    elif (pairp(gk) and
        (al_eq(head(gk), sym("struct")) or
            al_eq(head(gk), sym("raw-f64-struct")) or
            al_eq(head(gk), sym("raw-i64-struct")))):
        return xa_air_l_emit_struct_retguard(v, gk, None, None, st)
    elif (pairp(gk) and al_eq(head(gk), sym("pvec"))):
        return xa_air_l_emit_pvec_retguard(v, None, None, st)
    elif (pairp(gk) and al_eq(head(gk), sym("tup"))):
        return xa_air_l_emit_tup_retguard(v, nth(1, gk), None, None, st)
    elif al_truthy(xa_air_l_gk_tvec_p(gk)):
        return xa_air_l_emit_tvec_retguard(v, nth(1, gk), nth(2, gk), None, None, st)
    elif al_truthy(xa_air_l_gk_symlit_p(gk)):
        return xa_air_l_emit_symlit_retguard(v, nth(1, gk), None, None, st)
    elif al_truthy(xa_air_l_gk_rec_p(gk)):
        return xa_air_l_emit_rec_retguard(v, nth(2, gk), None, None, st)
    else:
        return cons(v, st)

# True for a Wave-T12 singleton symbol guard descriptor `(symlit "<name>")`. Carrying it as a first-class return
# guard (not a body-wrapping `let`) keeps self and same-guard tail calls in tail position.
def xa_air_l_gk_symlit_p(gk):
    return (pairp(gk) and (al_eq(head(gk), sym("symlit")) and (pairp(tail(gk)) and stringp(nth(1, gk)))))

# Emit a singleton symbol guard: `v` must be `eq` to the interned symbol `nm`, so a wrong symbol and every
# non-symbol fail. `bok0`/`bfail` are nil for a standalone trapping guard and name the chain's blocks when this
# is one member of a `(or ...)` union guard.
def xa_air_l_emit_symlit_retguard(v, nm, bok0, bfail, st):
    okr = xa_air_l_guard_ok_blk("ylok_", bok0, st)
    trr = xa_air_l_guard_fail_blk("yltr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    sr = xa_air_l_emit_sym(nm, tail(trr))
    ck = xa_air_l_emit1("ylk", "b1", "h.eq", [[sym("var"), v], [sym("var"), head(sr)]], tail(sr))
    __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(ck), bok, btr), tail(ck))
    __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
    return cons(v, __th_2)

# True for a Wave-T15 record guard descriptor `(rec "<canon>" "<predicate>")`. Equality of two descriptors compares
# the full canonical shape, so a self or same-record tail call stays a direct tail call.
def xa_air_l_gk_rec_p(gk):
    return (
        pairp(gk) and
        (
            al_eq(head(gk), sym("rec")) and
            (pairp(tail(gk)) and (stringp(nth(1, gk)) and (pairp(tail(tail(gk))) and stringp(nth(2, gk)))))
        )
    )

# Emit a record guard: one call to the unit's pure predicate `pname`, which tests `mapp`, the declared keys and
# field values and closed-record exactness; a nil answer fails. `bok0`/`bfail` are nil for a standalone trapping
# guard and name the chain's blocks inside a `(or ...)` / `(opt ...)` guard.
def xa_air_l_emit_rec_retguard(v, pname, bok0, bfail, st):
    okr = xa_air_l_guard_ok_blk("rcok_", bok0, st)
    trr = xa_air_l_guard_fail_blk("rctr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    cr = xa_air_l_emit1("rcc", "val", "call", [[sym("imm-sym"), pname], [sym("var"), v]], tail(trr))
    nr = xa_air_l_emit1("rcn", "b1", "h.null?", [[sym("var"), head(cr)]], tail(cr))
    __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(nr), btr, bok), tail(nr))
    __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
    return cons(v, __th_2)

# True for a union guard descriptor `(cons 'or members)`: the value must satisfy at least one member.
def xa_air_l_gk_or_p(gk):
    return (pairp(gk) and al_eq(head(gk), sym("or")))

# True for the `int` guard descriptor (spelled `int` or `integer` in source): the Alien integer type, whose
# values are the 61-bit tagged fixnums and the heap BigInts alike, never an `f64`. It is kept as a descriptor
# string rather than an AIR kind because no single header kind covers both representations, so the closed-world
# analysis can still reason about it while `xa-air-l-gk-expand` turns it into a test at every emission site.
def xa_air_l_gk_int_p(gk):
    return (stringp(gk) and (al_equal(gk, "int") or al_equal(gk, "integer")))

# Expand a scalar guard descriptor into one an emitter can lower directly: `int` becomes the `(or fix bigint)`
# union matching `integerp` (a BigInt argument must never trap), `num` the `number` kind matching `numberp`
# (fixnum, BigInt or `f64`), and every other descriptor passes through untouched. Both expansions use only
# kinds `h.is` already lowers, so x86-64 and AArch64, `-O1` and `-O2` enforce the identical test.
def xa_air_l_gk_expand(gk):
    if al_truthy(xa_air_l_gk_int_p(gk)):
        return [sym("or"), "fix", "bigint"]
    elif (stringp(gk) and al_equal(gk, "num")):
        return "number"
    else:
        return gk

# True for the kinds the `int` guard accepts: a tagged fixnum, a heap BigInt, or the union `"int"` (never `f64`).
def xa_air_l_int_kind_p(k):
    return (al_equal(k, "fix") or (al_equal(k, "bigint") or al_equal(k, "int")))

# True for the head symbol of a composite guard descriptor, so a descriptor carried as the cdr of a dotted
# `(cons 'opt inner)` is recognized as the whole inner descriptor and never read as a one-element list.
def xa_air_l_gk_head_p(h):
    return (
        al_eq(h, sym("or")) or
        (
            al_eq(h, sym("opt")) or
            (
                al_eq(h, sym("pvec")) or
                (
                    al_eq(h, sym("tup")) or
                    (
                        al_eq(h, sym("adt")) or
                        (
                            al_eq(h, sym("tvec")) or
                            (
                                al_eq(h, sym("symlit")) or
                                (
                                    al_eq(h, sym("rec")) or
                                    (
                                        al_eq(h, sym("struct")) or
                                        (al_eq(h, sym("raw-f64-struct")) or al_eq(h, sym("raw-i64-struct")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Inner descriptor of a nullable guard descriptor, accepting the canonical `(list 'opt inner)` spelling and the
# dotted `(cons 'opt inner)` one a normalized `(? T)` type carries.
def xa_air_l_gk_opt_inner(gk):
    d = tail(gk)
    if (not pairp(d)):
        return d
    elif al_truthy(xa_air_l_gk_head_p(head(d))):
        return d
    elif (tail(d) is None):
        return head(d)
    else:
        return d

# True for an AIR kind name `h.is` can test (exactly the names `xa-air-h2l-kind-spec` lowers); an unknown name
# would lower to a constant-false test, so a guard naming one is elided instead of rejecting every value.
def xa_air_l_kind_testable_p(k):
    return (stringp(k) and al_bool((not (xa_air_h2l_kind_spec(k) is None))))

# Emit an unconditional jump to `blk`, used when a guard descriptor carries no runtime check.
def xa_air_l_emit_guard_jump(v, blk, st):
    return cons(v, xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), blk, None]], None, None), st))

# Emit a scalar kind test on `v` branching to `bok` or `bfail` (the non-trapping `h.is` form of `h.check`).
def xa_air_l_emit_kind_test_br(v, k, bok, bfail, st):
    if (xa_air_l_kind_testable_p(k) is None):
        return xa_air_l_emit_guard_jump(v, bok, st)
    else:
        kr = xa_air_l_emit1("mgk", "b1", "h.is", [[sym("imm-kind"), k], [sym("var"), v]], st)
        return cons(v, xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kr), bok, bfail), tail(kr)))

# Emit a nullable guard test: `nil` short-circuits to `bok`, any other value must satisfy `inner`.
def xa_air_l_emit_opt_test_br(v, inner, bok, bfail, st):
    knil = xa_air_l_emit1("ogn", "b1", "h.null?", [[sym("var"), v]], st)
    bchk = xa_air_l_fresh_blk("ogc_", tail(knil))
    st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(knil), bok, head(bchk)), tail(bchk))
    return xa_air_l_emit_guard_test_br(v, inner, bok, bfail, xa_air_l_open_blk(head(bchk), None, None, st1))

# Emit one guard descriptor as a test on `v` branching to `bok` (passes) or `bfail` (fails), never trapping:
# the building block union members chain through. An unrecognized descriptor jumps to `bok` (no check).
def xa_air_l_emit_guard_test_br(v, gk0, bok, bfail, st):
    gk = xa_air_l_gk_expand(gk0)
    if al_equal(gk, 1):
        return xa_air_l_emit_kind_test_br(v, "fix", bok, bfail, st)
    elif stringp(gk):
        return xa_air_l_emit_kind_test_br(v, gk, bok, bfail, st)
    elif (not pairp(gk)):
        return xa_air_l_emit_guard_jump(v, bok, st)
    elif al_eq(head(gk), sym("or")):
        return xa_air_l_emit_or_members_br(v, tail(gk), bok, bfail, st)
    elif al_eq(head(gk), sym("opt")):
        return xa_air_l_emit_opt_test_br(v, xa_air_l_gk_opt_inner(gk), bok, bfail, st)
    elif al_eq(head(gk), sym("adt")):
        return xa_air_l_emit_adt_retguard(v, nth(1, gk), nth(2, gk), bok, bfail, st)
    elif (al_eq(head(gk), sym("struct")) or
        al_eq(head(gk), sym("raw-f64-struct")) or
        al_eq(head(gk), sym("raw-i64-struct"))):
        return xa_air_l_emit_struct_retguard(v, gk, bok, bfail, st)
    elif al_eq(head(gk), sym("pvec")):
        return xa_air_l_emit_pvec_retguard(v, bok, bfail, st)
    elif al_eq(head(gk), sym("tup")):
        return xa_air_l_emit_tup_retguard(v, nth(1, gk), bok, bfail, st)
    elif al_eq(head(gk), sym("tvec")):
        return xa_air_l_emit_tvec_retguard(v, nth(1, gk), nth(2, gk), bok, bfail, st)
    elif al_truthy(xa_air_l_gk_symlit_p(gk)):
        return xa_air_l_emit_symlit_retguard(v, nth(1, gk), bok, bfail, st)
    elif al_truthy(xa_air_l_gk_rec_p(gk)):
        return xa_air_l_emit_rec_retguard(v, nth(2, gk), bok, bfail, st)
    else:
        return xa_air_l_emit_guard_jump(v, bok, st)

# Emit a short-circuiting chain of union member tests: the first member that accepts `v` jumps to `bok`, and
# the last member's failure falls through to `bfail`. An empty member list carries no check.
def xa_air_l_emit_or_members_br(v, ms, bok, bfail, st):
    if (ms is None):
        return xa_air_l_emit_guard_jump(v, bok, st)
    elif (tail(ms) is None):
        return xa_air_l_emit_guard_test_br(v, head(ms), bok, bfail, st)
    else:
        bn = xa_air_l_fresh_blk("orn_", st)
        r = xa_air_l_emit_guard_test_br(v, head(ms), bok, head(bn), tail(bn))
        return xa_air_l_emit_or_members_br(v, tail(ms), bok, bfail, xa_air_l_open_blk(head(bn), None, None, tail(r)))

# Emit a refined `(or "fix" "bigint")` (`int`) guard joining `h.refine fix` and `h.refine bigint` into a
# block parameter so H->L multi-pred kind inference proves `"int"` (non-string) without extra runtime checks.
def xa_air_l_emit_int_retguard(v, st):
    bf = xa_air_l_fresh_blk("orfx_", st)
    bn = xa_air_l_fresh_blk("orn_", tail(bf))
    bb = xa_air_l_fresh_blk("orbg_", tail(bn))
    bok = xa_air_l_fresh_blk("orok_", tail(bb))
    btr = xa_air_l_fresh_blk("ortr_", tail(bok))
    vr = xa_air_l_fresh_val("ori_", tail(btr))
    kf = xa_air_l_emit1("mgk", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), v]], tail(vr))
    st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kf), head(bf), head(bn)), tail(kf))
    rf = xa_air_l_emit1("rfx", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), "fix"]], xa_air_l_open_blk(head(bf), None, None, st1))
    st2 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), head(bok), [[sym("var"), head(rf)]]]], None, None), tail(rf))
    kb = xa_air_l_emit1("mgk", "b1", "h.is", [[sym("imm-kind"), "bigint"], [sym("var"), v]], xa_air_l_open_blk(head(bn), None, None, st2))
    st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(kb), head(bb), head(btr)), tail(kb))
    rb = xa_air_l_emit1("rbg", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "bigint"]]], xa_air_l_open_blk(head(bb), None, ["cold"], st3))
    st4 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), head(bok), [[sym("var"), head(rb)]]]], None, None), tail(rb))
    __th_1 = st4
    __th_2 = xa_air_l_open_blk(head(btr), None, ["cold"], __th_1)
    __th_3 = xa_air_l_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), "type"]], None, None), __th_2)
    __th_4 = xa_air_l_open_blk(head(bok), [[head(vr), "val", None]], None, __th_3)
    return cons(head(vr), __th_4)

# Emit a union return guard: `v` must satisfy at least one member descriptor, else it raises `Type error`.
# The result keeps the unrefined value because each member proves a different kind on its own edge.
def xa_air_l_emit_or_retguard(v, ms, st):
    if (al_equal(ms, ["fix", "bigint"]) or al_equal(ms, ["bigint", "fix"])):
        return xa_air_l_emit_int_retguard(v, st)
    else:
        bok = xa_air_l_fresh_blk("orok_", st)
        btr = xa_air_l_fresh_blk("ortr_", tail(bok))
        r = xa_air_l_emit_or_members_br(v, ms, head(bok), head(btr), tail(btr))
        __th_1 = tail(r)
        __th_2 = xa_air_l_open_blk(head(btr), None, ["cold"], __th_1)
        __th_3 = xa_air_l_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), "type"]], None, None), __th_2)
        __th_4 = xa_air_l_open_blk(head(bok), None, None, __th_3)
        return cons(v, __th_4)

# Emit one return-type guard on `v`, handling optional `(? T)` (`(opt inner-gk)`) by short-circuiting `nil`.
def xa_air_l_emit_one_retguard(v, gk, st):
    if (pairp(gk) and al_eq(head(gk), sym("opt"))):
        knil = xa_air_l_emit1("ogn", "b1", "h.null?", [[sym("var"), v]], st)
        bchk = xa_air_l_fresh_blk("ogc_", tail(knil))
        bok = xa_air_l_fresh_blk("ogok_", tail(bchk))
        st1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(knil), head(bok), head(bchk)), tail(bok))
        st2 = xa_air_l_open_blk(head(bchk), None, None, st1)
        ir = xa_air_l_emit_one_retguard_nonopt(v, xa_air_l_gk_opt_inner(gk), st2)
        __th_1 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), head(bok), None]], None, None), tail(ir))
        __th_2 = xa_air_l_open_blk(head(bok), None, None, __th_1)
        return cons(v, __th_2)
    else:
        return xa_air_l_emit_one_retguard_nonopt(v, gk, st)

# Emit a full AIR-H return guard validating all `xa-pvec-ok-p` invariants (N-10) on value `v`:
# 5-slot plain vec tagged `'__pvec`, fixnum `cnt >= 0`, fixnum `shift` in `{5,10,...,60}`,
# 32-slot `tail` vec, and `nil` or 32-slot `root` vec. `bok0`/`bfail` name the chain's blocks when this is
# one member of a `(or ...)` union guard, and are nil for a standalone trapping guard.
def xa_air_l_emit_pvec_retguard(v, bok0, bfail, st):
    bl = xa_air_l_fresh_blk("pvl_", st)
    bt = xa_air_l_fresh_blk("pvt_", tail(bl))
    bc = xa_air_l_fresh_blk("pvc_", tail(bt))
    bcg = xa_air_l_fresh_blk("pvcg_", tail(bc))
    bs = xa_air_l_fresh_blk("pvs_", tail(bcg))
    bsg = xa_air_l_fresh_blk("pvsg_", tail(bs))
    bsl = xa_air_l_fresh_blk("pvsl_", tail(bsg))
    bsm = xa_air_l_fresh_blk("pvsm_", tail(bsl))
    btl = xa_air_l_fresh_blk("pvtl_", tail(bsm))
    btll = xa_air_l_fresh_blk("pvtll_", tail(btl))
    br = xa_air_l_fresh_blk("pvr_", tail(btll))
    brv = xa_air_l_fresh_blk("pvrv_", tail(br))
    brvl = xa_air_l_fresh_blk("pvrvl_", tail(brv))
    okr = xa_air_l_guard_ok_blk("pvok_", bok0, tail(brvl))
    trr = xa_air_l_guard_fail_blk("pvtr_", bfail, tail(okr))
    bok = head(okr)
    btr = head(trr)
    st1 = xa_air_l_emit_plain_vec_guard_br(v, head(bl), btr, tail(trr))
    st2 = xa_air_l_open_blk(head(bl), None, None, st1)
    lnr = xa_air_l_emit1("pvln", "val", "h.vec.len", [[sym("var"), v]], st2)
    c5 = xa_air_l_emit_int(5, tail(lnr))
    lck = xa_air_l_emit1("pvlk", "b1", "h.fx.eq", [[sym("var"), head(lnr)], [sym("var"), head(c5)]], tail(c5))
    st3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(lck), head(bt), btr), tail(lck))
    st4 = xa_air_l_open_blk(head(bt), None, None, st3)
    c0 = xa_air_l_emit_int(0, st4)
    t0r = xa_air_l_emit1("pvt0", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c0)]], tail(c0))
    tgr = xa_air_l_quote_eval(sym("__pvec"), tail(t0r))
    tck = xa_air_l_emit1("pvtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr))
    st5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tck), head(bc), btr), tail(tck))
    st6 = xa_air_l_open_blk(head(bc), None, None, st5)
    c1 = xa_air_l_emit_int(1, st6)
    cntr = xa_air_l_emit1("pvcnt", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c1)]], tail(c1))
    cfix = xa_air_l_emit1("pvcf", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), head(cntr)]], tail(cntr))
    st7 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cfix), head(bcg), btr), tail(cfix))
    st8 = xa_air_l_open_blk(head(bcg), None, None, st7)
    z0 = xa_air_l_emit_int(0, st8)
    cge = xa_air_l_emit1("pvcg", "b1", "h.fx.ge", [[sym("var"), head(cntr)], [sym("var"), head(z0)]], tail(z0))
    st9 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cge), head(bs), btr), tail(cge))
    st10 = xa_air_l_open_blk(head(bs), None, None, st9)
    c2 = xa_air_l_emit_int(2, st10)
    shfr = xa_air_l_emit1("pvshf", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c2)]], tail(c2))
    sfix = xa_air_l_emit1("pvsf", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), head(shfr)]], tail(shfr))
    st11 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(sfix), head(bsg), btr), tail(sfix))
    st12 = xa_air_l_open_blk(head(bsg), None, None, st11)
    k5 = xa_air_l_emit_int(5, st12)
    sge5 = xa_air_l_emit1("pvsg5", "b1", "h.fx.ge", [[sym("var"), head(shfr)], [sym("var"), head(k5)]], tail(k5))
    st13 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(sge5), head(bsl), btr), tail(sge5))
    st14 = xa_air_l_open_blk(head(bsl), None, None, st13)
    k60 = xa_air_l_emit_int(60, st14)
    sle60 = xa_air_l_emit1("pvsl60", "b1", "h.fx.le", [[sym("var"), head(shfr)], [sym("var"), head(k60)]], tail(k60))
    st15 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(sle60), head(bsm), btr), tail(sle60))
    st16 = xa_air_l_open_blk(head(bsm), None, None, st15)
    k60b = xa_air_l_emit_int(60, st16)
    seq60 = xa_air_l_emit1("pvse60", "b1", "h.fx.eq", [[sym("var"), head(shfr)], [sym("var"), head(k60b)]], tail(k60b))
    bmask = xa_air_l_fresh_blk("pvmk_", tail(seq60))
    st17 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(seq60), head(btl), head(bmask)), tail(bmask))
    st18 = xa_air_l_open_blk(head(bmask), None, None, st17)
    km = xa_air_l_emit_int(37191016277640224, st18)
    k1 = xa_air_l_emit_int(1, tail(km))
    shr1 = xa_air_l_emit1("pvshr", "val", "h.fx.shr", [[sym("var"), head(km)], [sym("var"), head(shfr)]], tail(k1))
    and1 = xa_air_l_emit1("pvand", "val", "h.fx.and", [[sym("var"), head(shr1)], [sym("var"), head(k1)]], tail(shr1))
    meq1 = xa_air_l_emit1("pvmeq", "b1", "h.fx.eq", [[sym("var"), head(and1)], [sym("var"), head(k1)]], tail(and1))
    st19 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(meq1), head(btl), btr), tail(meq1))
    st20 = xa_air_l_open_blk(head(btl), None, None, st19)
    c4 = xa_air_l_emit_int(4, st20)
    tlr = xa_air_l_emit1("pvtl", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c4)]], tail(c4))
    tlvec = xa_air_l_emit1("pvtlv", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), head(tlr)]], tail(tlr))
    st21 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tlvec), head(btll), btr), tail(tlvec))
    st22 = xa_air_l_open_blk(head(btll), None, None, st21)
    tlln = xa_air_l_emit1("pvtll", "val", "h.vec.len", [[sym("var"), head(tlr)]], st22)
    k32a = xa_air_l_emit_int(32, tail(tlln))
    tllck = xa_air_l_emit1("pvtlk", "b1", "h.fx.eq", [[sym("var"), head(tlln)], [sym("var"), head(k32a)]], tail(k32a))
    st23 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(tllck), head(br), btr), tail(tllck))
    st24 = xa_air_l_open_blk(head(br), None, None, st23)
    c3 = xa_air_l_emit_int(3, st24)
    rtr = xa_air_l_emit1("pvrt", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c3)]], tail(c3))
    rtnil = xa_air_l_emit1("pvrn", "b1", "h.null?", [[sym("var"), head(rtr)]], tail(rtr))
    st25 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(rtnil), bok, head(brv)), tail(rtnil))
    st26 = xa_air_l_open_blk(head(brv), None, None, st25)
    rtvec = xa_air_l_emit1("pvrv", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), head(rtr)]], st26)
    st27 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(rtvec), head(brvl), btr), tail(rtvec))
    st28 = xa_air_l_open_blk(head(brvl), None, None, st27)
    rtln = xa_air_l_emit1("pvrl", "val", "h.vec.len", [[sym("var"), head(rtr)]], st28)
    k32b = xa_air_l_emit_int(32, tail(rtln))
    rtlck = xa_air_l_emit1("pvrlk", "b1", "h.fx.eq", [[sym("var"), head(rtln)], [sym("var"), head(k32b)]], tail(k32b))
    __th_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(rtlck), bok, btr), tail(rtlck))
    __th_2 = xa_air_l_finish_guard_blks(bok, btr, bfail, __th_1)
    return cons(v, __th_2)

# Emit return type guards for each non-nil guard slot before a function returns.
def xa_air_l_apply_retguards_loop(rvars, rguards, st, acc):
    if ((rvars is None) or (rguards is None)):
        return cons(xa_rev_prepend(acc, rvars), st)
    elif (head(rguards) is None):
        return xa_air_l_apply_retguards_loop(tail(rvars), tail(rguards), st, cons(head(rvars), acc))
    else:
        r = xa_air_l_emit_one_retguard(head(rvars), head(rguards), st)
        return xa_air_l_apply_retguards_loop(tail(rvars), tail(rguards), tail(r), cons(head(r), acc))

# Classify the current function's tail-call return guard for `rt_tail_guard`: nil (var-results, direct tailcall),
# `"any"` (MV truncation only), `"<kind>"` (primitive type guard + truncation, which `(pid M)` normalizes into),
# or `'unsupported` (struct/ADT/`pvec`/tuple/union/MV, all composite checks that need a full post-call guard, and
# any raw `f64` return, whose caller reads an FP register that no tagged-`val` tail callee writes).
def xa_air_l_tail_retguard_kind(st):
    rcnt = xa_air_l_st_retcnt(st)
    rguards = xa_air_l_st_retguards(st)
    if ((rcnt < 0) and (rguards is None)):
        return None
    elif al_equal(xa_air_l_rcc_cur_rty(st), "f64"):
        return sym("unsupported")
    elif al_num_eq(rcnt, 1):
        if (rguards is None):
            return "any"
        elif (tail(rguards) is None):
            g0 = head(rguards)
            if (g0 is None):
                return "any"
            elif al_equal(g0, "strbuf"):
                return sym("unsupported")
            elif al_truthy(xa_air_l_gk_int_p(g0)):
                return sym("unsupported")
            elif stringp(g0):
                return g0
            else:
                return sym("unsupported")
        else:
            return sym("unsupported")
    else:
        return sym("unsupported")

# Extract the static or dynamic (`"call"` / join / handler) result-count metadata carried by a lowered
# value result.
def xa_air_l_result_count(vres):
    count = nth(3, vres)
    if (not (count is None)):
        return count
    elif al_eq(head(vres), sym("ok")):
        return 1
    else:
        return xa_list_len(nth(1, vres))

# Emit `h.catch.exit` on normal or local-return exit from `catch-return`, attaching result-count
# metadata for multi-value handlers.
def xa_air_l_emit_catch_exit(handler, vres, st):
    if (handler is None):
        return xa_air_l_emit_0("h.catch.exit", None, st)
    else:
        count = xa_air_l_result_count(vres)
        args = ([[sym("var"), head(nth(1, vres))]] if al_equal(count, "call") else None)
        attrs = [["catch-result-count", count]]
        return xa_air_l_emit_inst(xa_air_mk_inst(None, "h.catch.exit", args, None, None, attrs), st)

# Coerce a lowered expression result to the caller's expected value arity, or emit return guards and
# close the block with `ret` in tail position.
def xa_air_l_finish_val(vres, in_tail, want_mv, st):
    if (al_eq(head(vres), sym("err")) or al_eq(head(vres), sym("term"))):
        return cons(vres, st)
    elif (in_tail is None):
        tag = head(vres)
        if (al_eq(tag, sym("ok")) and (want_mv > 1)):
            pr = xa_air_l_pad_vals_loop([nth(1, vres)], want_mv, st, None)
            return cons([sym("mv"), head(pr), None, 1], tail(pr))
        elif (al_eq(tag, sym("mv")) and al_num_eq(want_mv, 1)):
            vs = nth(1, vres)
            if pairp(vs):
                return cons([sym("ok"), head(vs)], st)
            else:
                nr = xa_air_l_emit_nil(st)
                return cons([sym("ok"), head(nr)], tail(nr))
        else:
            return cons(vres, st)
    else:
        rcnt = xa_air_l_st_retcnt(st)
        vs = ([nth(1, vres)] if al_eq(head(vres), sym("ok")) else nth(1, vres))
        pr = (cons(vs, st) if (rcnt < 0) else (xa_air_l_pad_vals_loop(vs, rcnt, st, None) if (xa_list_len(vs) < rcnt) else cons(xa_air_l_take_n(vs, rcnt, None), st)))
        rguards = xa_air_l_st_retguards(st)
        gr0 = (pr if (rguards is None) else xa_air_l_apply_retguards_loop(head(pr), rguards, tail(pr), None))
        gr = (
            (
                lambda u:
                    cons([head(u)], tail(u))
            )(xa_air_l_emit1("ur", "f64", "h.f64.unbox", [[sym("var"), head(head(gr0))]], tail(gr0)))
            if (al_num_eq(rcnt, 1) and pairp(head(gr0)) and al_equal(xa_air_l_rcc_cur_rty(tail(gr0)), "f64"))
            else gr0
        )
        rvars = head(gr)
        st1 = tail(gr)
        attrs = (
            (nth(2, vres) if (nth(3, vres) is None) else [["catch-result-count", nth(3, vres)]])
            if (rcnt < 0)
            else None
        )
        term = xa_air_mk_term("ret", xa_air_l_map_vars(rvars, None), None, attrs)
        return cons([sym("term")], xa_air_l_close_blk(term, st1))

# True when every non-nil caller return guard slot is implied by the callee's own (identical) declared guard,
# i.e. a tail call may skip the caller's guard because the callee checks its result itself.
def xa_air_l_ret_guards_covered_p(caller, callee):
    if (caller is None):
        return True
    elif (callee is None):
        return None
    elif ((head(caller) is None) or al_equal(head(caller), head(callee))):
        return xa_air_l_ret_guards_covered_p(tail(caller), tail(callee))
    else:
        return None

# Slow path of `xa-air-l-apply-retcnt-defs`: rebuilds `d` and updates `fn-sigs` when `rc` or `exact-m` changed.
# local
def xa_air_l_apply_retcnt_upd(d, fname, rc, ex, rest, fn_ret_map, exact_m, fn_sigs, acc):
    params = nth(1, d)
    caps = nth(3, d)
    fbip = (nth(10, d) if (xa_list_len(d) > 10) else None)
    nd = (
        d
        if al_num_eq(rc, nth(2, d))
        else xa_append_fast(
            [fname, params, rc, caps, nth(4, d), nth(5, d), nth(6, d), nth(7, d), nth(8, d), nth(9, d), fbip],
            xa_air_l_def_tail(d, 11)
        )
    )
    nsigs = xa_sb_put(fname, [xa_list_len(params), rc, caps, nth(7, d), ex], fn_sigs)
    return xa_air_l_apply_retcnt_defs(rest, fn_ret_map, exact_m, nsigs, cons(nd, acc))

