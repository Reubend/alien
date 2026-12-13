# [Alien pure view (python) | 235 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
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

# State vector: 6-slot hot (vec vid insts-rev fblks-rev bid blk-hdr cold) + 15-slot cold
# Hot slots:
#  0: next-vid       1: cur-binsts-rev  2: fblks-rev       3: next-bid
#  4: blk-hdr (nil or (vec bname bparams battrs))           5: cold (15 slots)
# Cold slots:
#  0: used-vals      1: used-blks       2: subst           3: cur-src
#  4: kind-map       5: data-kind-map   6: f64-unbox-map   7: elide-box-set
#  8: trap-type (nil or (cons bid src))
#  9: vector shape facts (nil or 9-slot vec, see xa-air-h2l-vs-*)
# 10: block-local `h.f64.unbox` results (used only in their defining block; renamed instead of copied)
# 11: structurally tag-0 fixnum values (xa-air-h2l-note-fxw)
# 12: u64-unbox-map (boxed `val` -> raw unboxed `i64` SSA vreg)
# 13: elide-u64-set (u64-producing destinations whose `val` boxing is elided)
# 14: o2-p (non-nil for `-O2` non-compact functions enabling heavy inline HAMT lowerings)
def xa_air_h2l_mk_st(used_vals, used_blks, subst):
    return [
        0,
        None,
        None,
        0,
        None,
        [used_vals, used_blks, subst, None, {}, {}, {}, {}, None, None, None, {}, {}, {}, None]
    ]

# Read the next SSA value counter for fresh `l_*` AIR-L virtual registers.
def xa_air_h2l_st_vid(st):
    return st[0]

# Read the reversed instruction list accumulated in the currently open AIR-L block.
def xa_air_h2l_st_insts(st):
    return st[1]

# Read the reversed list of finalized raw AIR-L basic blocks for the current function.
def xa_air_h2l_st_fblks(st):
    return st[2]

# Read the next basic-block counter for fresh `lb_*` AIR-L block labels.
def xa_air_h2l_st_bid(st):
    return st[3]

# Read the set of pre-existing SSA value names in the function that fresh `l_*` names must skip.
def xa_air_h2l_st_uvals(st):
    return st[5][0]

# Read the set of pre-existing basic-block labels in the function that fresh `lb_*` names must skip.
def xa_air_h2l_st_ublks(st):
    return st[5][1]

# Read the variable substitution map collapsing eliminated `h.refine`/`h.check` results to their source
# SSA values.
def xa_air_h2l_st_subst(st):
    return st[5][2]

# Read the source-location metadata attached to the AIR-H instruction currently being lowered.
def xa_air_h2l_st_src(st):
    return st[5][3]

# Read the SSA value-to-kind map used to elide redundant tag checks during H->L lowering.
def xa_air_h2l_st_kmap(st):
    return st[5][4]

# Read the module data-label-to-kind map used to infer constant kinds from `imm-data` operands.
def xa_air_h2l_st_dkmap(st):
    return st[5][5]

# Read the per-block map from boxed `val` f64 destinations to their live unboxed `f64` SSA counterparts.
def xa_air_h2l_st_f64map(st):
    return st[5][6]

# Read the set of f64-producing SSA destinations whose heap box allocation can be elided safely.
def xa_air_h2l_st_elidebox(st):
    return st[5][7]

# Read the shared per-function trap-block alist `(kind bid . src)`, or `'no-share` inside arena/catch regions.
def xa_air_h2l_st_traptype(st):
    return st[5][8]

# Rebuild the hot 6-slot H->L state vector with a replacement cold state vector.
def xa_air_h2l_st_with_cold(st, ncold):
    return [st[0], st[1], st[2], st[3], st[4], ncold]

# Advance the hot `l_*` SSA value counter in the H->L state.
def xa_air_h2l_st_set_vid(st, vid):
    return [vid, st[1], st[2], st[3], st[4], st[5]]

# Atomically advance the `l_*` SSA value counter and prepend an emitted AIR-L instruction.
def xa_air_h2l_st_set_vid_inst(st, vid, ins):
    return [vid, cons(ins, st[1]), st[2], st[3], st[4], st[5]]

# Prepend a lowered AIR-L instruction onto the currently open block's reversed instruction list.
def xa_air_h2l_st_push_inst(st, ins):
    return vec_set(st, 1, cons(ins, st[1]))

# Update the next `lb_*` basic-block ID counter in the hot H->L state.
def xa_air_h2l_st_set_bid(st, bid):
    return [st[0], st[1], st[2], bid, st[4], st[5]]

# Replace the currently open AIR-L block header and instruction list.
def xa_air_h2l_st_set_blk(st, bname, bparams, binsts, battrs):
    hdr = (
        None
        if ((bname is None) and (bparams is None) and (battrs is None))
        else [bname, bparams, battrs]
    )
    return [st[0], binsts, st[2], st[3], hdr, st[5]]

# Append a closed raw AIR-L block to the finished list and clear the open block header and instructions.
def xa_air_h2l_st_add_fblk(st, fblk):
    return [st[0], None, cons(fblk, st[2]), st[3], None, st[5]]

# Set the current source-location tag propagated to all AIR-L instructions emitted for the active H instruction.
def xa_air_h2l_st_set_src(st, src):
    c = st[5]
    if al_eq(c[3], src):
        return st
    else:
        return xa_air_h2l_st_with_cold(st, vec_set(c, 3, src))

# Install the precomputed SSA `kind-map` and module `data-kind-map` into the H->L state.
def xa_air_h2l_st_set_kinds(st, kind_map, data_map):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, [
        c[0],
        c[1],
        c[2],
        c[3],
        kind_map,
        data_map,
        c[6],
        c[7],
        c[8],
        c[9],
        c[10],
        c[11],
        c[12],
        c[13],
        c[14]
    ])

# Read the function-wide boxed-to-unboxed `u64` raw `i64` tracking map.
def xa_air_h2l_st_u64map(st):
    return st[5][12]

# Replace the boxed-to-unboxed `u64` raw `i64` tracking map.
def xa_air_h2l_st_set_u64map(st, u64map):
    c = st[5]
    if al_eq(c[12], u64map):
        return st
    else:
        return xa_air_h2l_st_with_cold(st, vec_set(c, 12, u64map))

# Read the precomputed set of u64 destinations whose `val` boxing can be elided.
def xa_air_h2l_st_elideu64(st):
    return st[5][13]

# Install the precomputed set of u64 destinations whose `val` boxing can be elided.
def xa_air_h2l_st_set_elideu64(st, m):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, vec_set(c, 13, m))

# Read whether heavy `-O2` inline H->L lowerings (e.g. fixnum/short-string HAMT map-get) are enabled.
def xa_air_h2l_st_o2_p(st):
    return st[5][14]

# Enable or disable heavy `-O2` inline H->L lowerings for the current function.
def xa_air_h2l_st_set_o2(st, o2_p):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, vec_set(c, 14, o2_p))

# Replace the function-wide boxed-to-unboxed `f64` tracking map (entries valid wherever `def-blk[dst]` dominates under SSA).
def xa_air_h2l_st_set_f64map(st, f64map):
    c = st[5]
    if al_eq(c[6], f64map):
        return st
    else:
        return xa_air_h2l_st_with_cold(st, vec_set(c, 6, f64map))

# Install the precomputed set of f64 destinations whose heap boxing can be elided.
def xa_air_h2l_st_set_elidebox(st, elidebox):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, vec_set(c, 7, elidebox))

# Update the shared trap-block registry (or set `'no-share` for functions containing regions).
def xa_air_h2l_st_set_traptype(st, tt):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, vec_set(c, 8, tt))

# Read the set of block-local `h.f64.unbox` results.
def xa_air_h2l_st_localf(st):
    return st[5][10]

# Install the set of block-local `h.f64.unbox` results.
def xa_air_h2l_st_set_localf(st, m):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, vec_set(c, 10, m))

# Replace the substitution map (block-local renames are added and dropped around one block).
def xa_air_h2l_st_set_subst(st, subst):
    c = st[5]
    if al_eq(c[2], subst):
        return st
    else:
        return xa_air_h2l_st_with_cold(st, vec_set(c, 2, subst))

# Read the per-function vector shape facts (`xa-air-h2l-vs-analyze`), or nil when disabled.
def xa_air_h2l_st_vs(st):
    return st[5][9]

# Replace the vector shape facts.
def xa_air_h2l_st_set_vs(st, vs):
    c = st[5]
    return xa_air_h2l_st_with_cold(st, vec_set(c, 9, vs))

# Read the set of values whose lowering made them fixnums by construction (xa-air-h2l-note-fxw).
def xa_air_h2l_st_fxw(st):
    return st[5][11]

# True when instruction `ins` defines `w` with its low 3 bits zero by construction: a left shift by 3 or more, or an
# `l.and` or `l.mul` with an immediate multiple of 8. alien-ir-verify proves the same results fixnums (GC-root rule
# R1) from the machine code alone, without the compiler's facts.
def xa_air_h2l_tag0_def_p(ins, w):
    ds = xa_air_inst_dsts(ins)
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda a0, a1:
                                    ((
                                        (
                                            al_bool(((xa_air_v_op_arg1(a1) & 63) >= 3))
                                            if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a1)))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(a1), sym("imm-i"))
                                        else None
                                    ) if al_equal(op, "l.shl") else ((
                                        (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and al_bool(al_num_eq((xa_air_v_op_arg1(a1) % 8), 0))) or
                                        (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and al_bool(al_num_eq((xa_air_v_op_arg1(a0) % 8), 0)))
                                    ) if (al_equal(op, "l.and") or al_equal(op, "l.mul")) else None))
                            )(head(args), nth(1, args))
                            if pairp(tail(args))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if al_equal(str(xa_air_v_dst_type(head(ds))), "i64")
                    else None
                )
                if al_equal(xa_air_v_dst_name(head(ds)), w)
                else None
            )
            if (tail(ds) is None)
            else None
        )
        if pairp(ds)
        else None
    )

# Before `dname` is defined by `(l.fix.word w)`, record it as a fixnum by construction when the instruction emitted
# just before defines `w` that way (xa-air-h2l-tag0-def-p), as the inline word, byte and shift lowerings do; returns
# the state. A product keeps such a value as its tagged factor (xa-air-h2l-mul-untag-b-p).
def xa_air_h2l_note_fxw(dname, op, args, st):
    if (al_equal(op, "l.fix.word") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        pairp(xa_air_h2l_st_insts(st)) and
        al_truthy(xa_air_h2l_tag0_def_p(head(xa_air_h2l_st_insts(st)), xa_air_v_op_arg1(head(args))))):
        c = st[5]
        return xa_air_h2l_st_with_cold(st, vec_set(c, 11, map_put(c[11], dname, True)))
    else:
        return st

# True when operand `opnd` of a fixnum product carries a tag witness alien-ir-verify sees in the machine code: this
# lowering tag-checks it (`fix` nil: not statically proven) or it is a fixnum by construction (xa-air-h2l-note-fxw).
def xa_air_h2l_mul_witness_p(opnd, fix, st):
    return (
        al_bool((not al_truthy(fix))) or
        (
            al_eq(xa_air_v_op_tag(opnd), sym("var")) and
            al_bool((xa_air_v_op_arg1(opnd) in xa_air_h2l_st_fxw(st)))
        )
    )

# True when a product of two variable fixnums untags its second operand instead of its first. `(w >> 3) * v` is
# tag-correct only when `v` is a fixnum, so the tagged factor must be the operand with a visible witness whenever
# only one has one. Untagging a fixnum by construction (`x << 3`) lets strength reduction fold `(x << 3) >> 3` to
# the raw `x`, leaving a raw times a fact-trusted factor that alien-ir-verify cannot prove a fixnum (R1) when the
# product is live across a GC call, such as the cold call of an inline `bytes-u64-at`.
def xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st):
    return (
        xa_air_h2l_mul_witness_p(a_op, a_fix, st)
        if (not al_truthy(xa_air_h2l_mul_witness_p(b_op, b_fix, st)))
        else None
    )

# Defining instruction of SSA var `vn` in `fn` (its first destination is `vn`), or nil for a block parameter.
def xa_air_l_r1w_def(vn, fn):
    blocks = xa_air_fn_blocks(fn)
    ve = xa_air_v_val_entry(vn, xa_air_fn_valtbl(fn))
    b = (-1 if (ve is None) else nth(3, ve))
    i = (-1 if (ve is None) else nth(4, ve))
    if ((not numberp(b)) or (not numberp(i)) or (b < 0) or (i < 0) or (b >= xa_air_v_nblks(blocks))):
        return None
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b))
        d = (xa_air_v_inst_at(insts, i) if (i < xa_air_v_ninsts(insts)) else None)
        ds = (None if (d is None) else xa_air_inst_dsts(d))
        if (pairp(ds) and al_equal(xa_air_v_dst_name(head(ds)), vn)):
            return d
        else:
            return None

# True when `ins` may reach a safepoint or a call: a call, an allocation, a barrier store (`l.store.wb`, whose
# remembered-set slow path is a call) or any AIR-H op.
def xa_air_l_r1w_call_ins_p(ins):
    o = str(xa_air_inst_op(ins))
    return al_or(
        xa_air_v_any_call_op_p(o),
        lambda: al_or(
            string_eq_at(o, 0, "l.alloc"),
            lambda: (True if al_equal(o, "l.store.wb") else string_eq_at(o, 0, "h."))
        )
    )

# True when an instruction of `insts[i..n)` satisfies xa-air-l-r1w-call-ins-p.
def xa_air_l_r1w_calls_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_l_r1w_call_ins_p(al_vec_ref(insts, i))):
        return True
    else:
        return xa_air_l_r1w_calls_p(insts, al_wrap((i + 1)), n)

# Block names a terminator's operands `args` target (`blk-ref` operands and the targets of `sw-arm` operands).
def xa_air_l_r1w_targets(args, acc):
    if (args is None):
        return acc
    elif al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")):
        return xa_air_l_r1w_targets(tail(args), cons(xa_air_v_op_arg1(head(args)), acc))
    elif al_eq(xa_air_v_op_tag(head(args)), sym("sw-arm")):
        return xa_air_l_r1w_targets(tail(args), cons(xa_air_v_op_arg1(nth(2, head(args))), acc))
    else:
        return xa_air_l_r1w_targets(tail(args), acc)

# xa-air-l-r1w-preds entries for edges from block `b` to the names `ts` using in-place `!map`.
# !unique: m: !map, -> !map
def xa_air_l_r1w_preds_add(ts, b, m: dict[Any, Any]) -> dict[Any, Any]:
    if (ts is None):
        return m
    else:
        e = m.get(head(ts))
        return xa_air_l_r1w_preds_add(tail(ts), b, map_put(m, head(ts), (cons(1, b) if (e is None) else cons(al_wrap((head(e) + 1)), b))))

# Names of the handler blocks `h.catch.enter` instructions of `insts[i..n)` name (implicit unwind edges).
def xa_air_l_r1w_catch_targets(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_l_r1w_catch_targets(insts, al_wrap((i + 1)), n, (
            xa_air_l_r1w_targets(xa_air_inst_args(ins), acc)
            if al_equal(str(xa_air_inst_op(ins)), "h.catch.enter")
            else acc
        ))

# Map from block name to `(edge-count . last-predecessor-index)` over `blocks[b..nb)`: terminator edges, the implicit
# edges of `h.catch.enter` handlers, and (seeded by xa-air-l-r1w-fn) the function entry into block 0.
# !unique: m: !map, -> !map
def xa_air_l_r1w_preds(blocks, b, nb, m: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        insts = xa_air_blk_insts(blk)
        ts = (xa_air_l_r1w_targets(xa_air_term_args(tm), None) if (not (tm is None)) else None)
        return xa_air_l_r1w_preds(blocks, al_wrap((b + 1)), nb, xa_air_l_r1w_preds_add(xa_air_l_r1w_catch_targets(insts, 0, al_len(insts), ts), b, m))

# True when SSA var `vn` is defined before position `j` of block `b` with no instruction that may call in between
# (xa-air-l-r1w-call-ins-p): in `b` itself, or in one of up to `k` unique predecessors reached through call-free blocks.
def xa_air_l_r1w_local_p(vn, b, j, fn, preds, k):
    blocks = xa_air_fn_blocks(fn)
    ve = xa_air_v_val_entry(vn, xa_air_fn_valtbl(fn))
    db = (-1 if (ve is None) else nth(3, ve))
    di = (-1 if (ve is None) else nth(4, ve))
    insts = xa_air_blk_insts(al_vec_ref(blocks, b))
    here = (numberp(db) and al_bool(al_num_eq(db, b)))
    if (not numberp(di)):
        return None
    elif al_truthy(xa_air_l_r1w_calls_p(insts, (al_wrap((di + 1)) if al_truthy(here) else 0), j)):
        return None
    elif al_truthy(here):
        return al_bool((di < j))
    elif (k <= 0):
        return None
    else:
        e = preds.get(xa_air_blk_name(al_vec_ref(blocks, b)))
        return (
            (
                (
                    xa_air_l_r1w_local_p(vn, tail(e), al_len(xa_air_blk_insts(al_vec_ref(blocks, tail(e)))), fn, preds, al_wrap((k - 1)))
                    if (tail(e) >= 0)
                    else None
                )
                if al_num_eq(head(e), 1)
                else None
            )
            if (not (e is None))
            else None
        )

# True when product factor `op` of the multiply at `insts[j]` of block `b` is a fixnum word alien-ir-verify proves
# whatever the register allocation: a constant multiple of 8, or an i64 left shift by 3 or more or `l.and` / `l.mul`
# by a multiple of 8 defined with no call before the multiply (xa-air-l-r1w-local-p; the proof then survives every
# move, spill and reload).
def xa_air_l_r1w_built_p(op, b, j, fn, preds):
    if al_eq(xa_air_v_op_tag(op), sym("imm-i")):
        n = xa_air_v_op_arg1(op)
        return (numberp(n) and (al_bool((not f64p(n))) and al_bool(al_num_eq((n % 8), 0))))
    elif al_eq(xa_air_v_op_tag(op), sym("var")):
        d = xa_air_l_r1w_def(xa_air_v_op_arg1(op), fn)
        return (
            (
                xa_air_l_r1w_local_p(xa_air_v_op_arg1(op), b, j, fn, preds, 4)
                if al_truthy(xa_air_h2l_tag0_def_p(d, xa_air_v_op_arg1(op)))
                else None
            )
            if (not (d is None))
            else None
        )
    else:
        return None

# True when `insts[j]` (an `l.mul`) is followed by an `l.mulh` / `l.umulh` of the same operands, which the x86-64
# backend fuses into a one-operand multiply that carries no fixnum proof.
def xa_air_l_r1w_mulh_next_p(insts, j):
    return (
        (
            lambda nx:
                (
                    al_equal(xa_air_inst_args(nx), xa_air_inst_args(al_vec_ref(insts, j)))
                    if al_truthy(xa_air_l_r1w_eq2(str(xa_air_inst_op(nx)), "l.mulh", "l.umulh"))
                    else None
                )
        )(al_vec_ref(insts, al_wrap((j + 1))))
        if (al_wrap((j + 1)) < al_len(insts))
        else None
    )

# True when string `s` equals `a` or `b`.
def xa_air_l_r1w_eq2(s, a, b):
    return (al_equal(s, a) or al_equal(s, b))

# True when the `l.mul` / `l.mul.ovf` at `insts[j]` of block `b` has a register-allocation-proof fixnum factor
# (xa-air-l-r1w-built-p) and no fused high multiply (xa-air-l-r1w-mulh-next-p): its product is a proven fixnum.
def xa_air_l_r1w_mul_ok_p(insts, j, b, fn, preds):
    a = xa_air_inst_args(al_vec_ref(insts, j))
    return (
        (
            (
                al_or(
                    xa_air_l_r1w_built_p(nth(0, a), b, j, fn, preds),
                    lambda: xa_air_l_r1w_built_p(nth(1, a), b, j, fn, preds)
                )
                if (not al_truthy(xa_air_l_r1w_mulh_next_p(insts, j)))
                else None
            )
            if pairp(tail(a))
            else None
        )
        if pairp(a)
        else None
    )

# True when operand `op` is a var in the tainted set `tm`.
def xa_air_l_r1w_tainted_op_p(op, tm):
    return (al_eq(xa_air_v_op_tag(op), sym("var")) and al_bool((xa_air_v_op_arg1(op) in tm)))

# True when some operand of `args` is tainted (xa-air-l-r1w-tainted-op-p).
def xa_air_l_r1w_any_tainted_p(args, tm):
    if (args is None):
        return None
    elif al_truthy(xa_air_l_r1w_tainted_op_p(head(args), tm)):
        return True
    else:
        return xa_air_l_r1w_any_tainted_p(tail(args), tm)

# True when `ins` re-establishes a fixnum proof whatever its inputs: an `l.and` with an immediate multiple of 8 or a
# left shift by an immediate 3 or more.
def xa_air_l_r1w_clears_p(ins):
    op = str(xa_air_inst_op(ins))
    a = xa_air_inst_args(ins)
    return (
        (
            (
                lambda c:
                    (
                        (
                            (
                                (
                                    True
                                    if (al_equal(op, "l.and") and al_num_eq((xa_air_v_op_arg1(c) % 8), 0))
                                    else (
                                        (
                                            al_bool(((xa_air_v_op_arg1(c) & 63) >= 3))
                                            if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(c)))
                                            else None
                                        )
                                        if al_equal(op, "l.shl")
                                        else None
                                    )
                                )
                                if (not f64p(xa_air_v_op_arg1(c)))
                                else None
                            )
                            if numberp(xa_air_v_op_arg1(c))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(c), sym("imm-i"))
                        else None
                    )
            )(nth(1, a))
            if pairp(tail(a))
            else None
        )
        if pairp(a)
        else None
    )

# True when the first destination of `ins` is tainted by it, given the tainted set `tm`: an unproven product
# (xa-air-l-r1w-mul-ok-p) or an `i64` op other than a proof-restoring one (xa-air-l-r1w-clears-p) with a tainted
# operand. A tainted value may be a raw word to alien-ir-verify.
def xa_air_l_r1w_taints_p(insts, j, b, fn, preds, tm):
    ins = al_vec_ref(insts, j)
    ds = xa_air_inst_dsts(ins)
    op = str(xa_air_inst_op(ins))
    return (
        (
            (al_bool((not al_truthy(xa_air_l_r1w_mul_ok_p(insts, j, b, fn, preds)))) if al_truthy(xa_air_l_r1w_eq2(op, "l.mul", "l.mul.ovf")) else (None if al_truthy(xa_air_l_r1w_clears_p(ins)) else (xa_air_l_r1w_any_tainted_p(xa_air_inst_args(ins), tm) if al_truthy(string_eq_at(op, 0, "l.")) else None)))
            if al_equal(str(xa_air_v_dst_type(head(ds))), "i64")
            else None
        )
        if pairp(ds)
        else None
    )

# Tainted set `tm` after the instructions `insts[j..n)` of block `b`.
def xa_air_l_r1w_taint_insts(insts, j, n, b, fn, preds, tm):
    if (j >= n):
        return tm
    else:
        return xa_air_l_r1w_taint_insts(insts, al_wrap((j + 1)), n, b, fn, preds, (
            map_put(tm, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(insts, j)))), True)
            if al_truthy(xa_air_l_r1w_taints_p(insts, j, b, fn, preds, tm))
            else tm
        ))

# Tainted set `tm` after marking each `i64` block parameter of `params` whose incoming argument in `vals` is tainted.
def xa_air_l_r1w_taint_params(params, vals, tm):
    if ((params is None) or (vals is None)):
        return tm
    else:
        return xa_air_l_r1w_taint_params(tail(params), tail(vals), (
            map_put(tm, xa_air_v_param_name(head(params)), True)
            if (al_equal(str(xa_air_v_param_type(head(params))), "i64") and
                al_truthy(xa_air_l_r1w_tainted_op_p(head(vals), tm)))
            else tm
        ))

# Tainted set `tm` after the edge arguments of terminator operands `args` (`blk-ref` and `sw-arm` targets).
def xa_air_l_r1w_taint_edges(args, fn, tm):
    if (args is None):
        return tm
    else:
        a = head(args)
        br = (a if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) else (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else None))
        bi = (None if (br is None) else xa_air_fn_blkidx(fn).get(xa_air_v_op_arg1(br)))
        return xa_air_l_r1w_taint_edges(tail(args), fn, (
            xa_air_l_r1w_taint_params(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(fn), bi)), nth(2, br), tm)
            if numberp(bi)
            else tm
        ))

# One pass of the taint analysis over `blocks[b..nb)`.
def xa_air_l_r1w_taint_blks(blocks, b, nb, fn, preds, tm):
    if (b >= nb):
        return tm
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm1 = xa_air_l_r1w_taint_insts(insts, 0, al_len(insts), b, fn, preds, tm)
        term = xa_air_blk_term(blk)
        return xa_air_l_r1w_taint_blks(blocks, al_wrap((b + 1)), nb, fn, preds, (xa_air_l_r1w_taint_edges(xa_air_term_args(term), fn, tm1) if (not (term is None)) else tm1))

# Fixpoint of xa-air-l-r1w-taint-blks from `tm` (the set only grows, so it ends within the number of values).
def xa_air_l_r1w_taint_fix(blocks, nb, fn, preds, tm):
    tm1 = xa_air_l_r1w_taint_blks(blocks, 0, nb, fn, preds, tm)
    if al_num_eq(al_len(tm1), al_len(tm)):
        return tm1
    else:
        return xa_air_l_r1w_taint_fix(blocks, nb, fn, preds, tm1)

# `attrs` without its `tag0` entries.
def xa_air_l_r1w_drop_tag0(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), "tag0")):
        return xa_air_l_r1w_drop_tag0(tail(attrs), acc)
    else:
        return xa_air_l_r1w_drop_tag0(tail(attrs), cons(head(attrs), acc))

# True when `ins` is an `l.fix.word` carrying `tag0` whose operand is tainted in `tm`.
def xa_air_l_r1w_strip_p(ins, tm):
    return (
        (
            (
                xa_air_l_r1w_tainted_op_p(head(xa_air_inst_args(ins)), tm)
                if pairp(xa_air_inst_args(ins))
                else None
            )
            if al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))
            else None
        )
        if al_equal(str(xa_air_inst_op(ins)), "l.fix.word")
        else None
    )

# Instructions of one block with the `tag0` of every tainted `l.fix.word` dropped, or nil when none is.
def xa_air_l_r1w_insts(insts, i, n, tm, acc, chg):
    if (i >= n):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        if al_truthy(xa_air_l_r1w_strip_p(ins, tm)):
            return xa_air_l_r1w_insts(insts, al_wrap((i + 1)), n, tm, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_inst_args(ins),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(ins), None)
                ),
                acc
            ), True)
        else:
            return xa_air_l_r1w_insts(insts, al_wrap((i + 1)), n, tm, cons(ins, acc), chg)

# Blocks `blocks[b..)` rewritten by xa-air-l-r1w-insts onto `acc`, with `chg` true once any block changed.
def xa_air_l_r1w_blks(blocks, b, nb, tm, acc, chg):
    if (b >= nb):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_l_r1w_insts(insts, 0, al_len(insts), tm, None, None)
        return xa_air_l_r1w_blks(blocks, al_wrap((b + 1)), nb, tm, cons(
            (
                blk
                if (ni is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ni,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            ),
            acc
        ), (chg if al_truthy(chg) else al_bool((not (ni is None)))))

# Scan `insts[i..n)` for R1W necessity bitmask: bit 1 `l.mul`/`l.mul.ovf` seed, bit 2 `l.fix.word` sink.
# local
def xa_air_l_r1w_need_insts(insts, i: int, n: int, mask: int) -> int:
    if ((i >= n) or al_num_eq(mask, 3)):
        return mask
    else:
        ins = al_vec_ref(insts, i)
        o0 = (ins[2] if vecp(ins) else xa_air_inst_op(ins))
        op = (o0 if stringp(o0) else str(o0))
        m1 = ((mask | 1) if (al_equal(op, "l.mul") or al_equal(op, "l.mul.ovf")) else ((mask | 2) if al_equal(op, "l.fix.word") else mask))
        return xa_air_l_r1w_need_insts(insts, al_wrap((i + 1)), n, m1)

# True when `blocks[b..nb)` contains both an `l.mul`/`l.mul.ovf` taint source and an `l.fix.word` target.
# local
def xa_air_l_r1w_needs_p(blocks, b: int, nb: int, mask: int) -> bool:
    if al_num_eq(mask, 3):
        return True
    elif (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_l_r1w_needs_p(blocks, al_wrap((b + 1)), nb, xa_air_l_r1w_need_insts(insts, 0, al_len(insts), mask))

# GC-root rule R1 legalization of a function's final AIR-L, run by both backends before instruction selection.
# Products whose fixnum proof alien-ir-verify might not see after register allocation (no constant or call-free
# built factor, xa-air-l-r1w-mul-ok-p) taint every `i64` value computed from them up to a proof-restoring mask or
# shift, through block parameters too; each `l.fix.word` of a tainted value loses `tag0`, so the backend masks it.
def xa_air_l_r1w_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    if (al_num_eq(nb, 0) or (not al_truthy(xa_air_l_r1w_needs_p(blocks, 0, nb, 0)))):
        return fn
    else:
        preds0: dict[Any, Any] = map_put({}, xa_air_blk_name(blocks[0]), cons(1, -1))  # !unique
        preds = xa_air_l_r1w_preds(blocks, 0, nb, preds0)
        tm = xa_air_l_r1w_taint_fix(blocks, nb, fn, preds, {})
        nbs = (None if al_num_eq(al_len(tm), 0) else xa_air_l_r1w_blks(blocks, 0, nb, tm, None, None))
        if (nbs is None):
            return fn
        else:
            return xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                nbs,
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_air_fn_attrs(fn)
            )

# Zero-allocation static RO-data `"l_64".."l_127"` lookup via binary dispatch.
# local
def xa_air_h2l_l_name_hi(vid: int) -> str:
    if (vid < 96):
        if (vid < 80):
            if (vid < 72):
                __xar_case_k = vid
                if al_equal(__xar_case_k, 64):
                    return "l_64"
                elif al_equal(__xar_case_k, 65):
                    return "l_65"
                elif al_equal(__xar_case_k, 66):
                    return "l_66"
                elif al_equal(__xar_case_k, 67):
                    return "l_67"
                elif al_equal(__xar_case_k, 68):
                    return "l_68"
                elif al_equal(__xar_case_k, 69):
                    return "l_69"
                elif al_equal(__xar_case_k, 70):
                    return "l_70"
                else:
                    return "l_71"
            else:
                __xar_case_k = vid
                if al_equal(__xar_case_k, 72):
                    return "l_72"
                elif al_equal(__xar_case_k, 73):
                    return "l_73"
                elif al_equal(__xar_case_k, 74):
                    return "l_74"
                elif al_equal(__xar_case_k, 75):
                    return "l_75"
                elif al_equal(__xar_case_k, 76):
                    return "l_76"
                elif al_equal(__xar_case_k, 77):
                    return "l_77"
                elif al_equal(__xar_case_k, 78):
                    return "l_78"
                else:
                    return "l_79"
        elif (vid < 88):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 80):
                return "l_80"
            elif al_equal(__xar_case_k, 81):
                return "l_81"
            elif al_equal(__xar_case_k, 82):
                return "l_82"
            elif al_equal(__xar_case_k, 83):
                return "l_83"
            elif al_equal(__xar_case_k, 84):
                return "l_84"
            elif al_equal(__xar_case_k, 85):
                return "l_85"
            elif al_equal(__xar_case_k, 86):
                return "l_86"
            else:
                return "l_87"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 88):
                return "l_88"
            elif al_equal(__xar_case_k, 89):
                return "l_89"
            elif al_equal(__xar_case_k, 90):
                return "l_90"
            elif al_equal(__xar_case_k, 91):
                return "l_91"
            elif al_equal(__xar_case_k, 92):
                return "l_92"
            elif al_equal(__xar_case_k, 93):
                return "l_93"
            elif al_equal(__xar_case_k, 94):
                return "l_94"
            else:
                return "l_95"
    elif (vid < 112):
        if (vid < 104):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 96):
                return "l_96"
            elif al_equal(__xar_case_k, 97):
                return "l_97"
            elif al_equal(__xar_case_k, 98):
                return "l_98"
            elif al_equal(__xar_case_k, 99):
                return "l_99"
            elif al_equal(__xar_case_k, 100):
                return "l_100"
            elif al_equal(__xar_case_k, 101):
                return "l_101"
            elif al_equal(__xar_case_k, 102):
                return "l_102"
            else:
                return "l_103"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 104):
                return "l_104"
            elif al_equal(__xar_case_k, 105):
                return "l_105"
            elif al_equal(__xar_case_k, 106):
                return "l_106"
            elif al_equal(__xar_case_k, 107):
                return "l_107"
            elif al_equal(__xar_case_k, 108):
                return "l_108"
            elif al_equal(__xar_case_k, 109):
                return "l_109"
            elif al_equal(__xar_case_k, 110):
                return "l_110"
            else:
                return "l_111"
    elif (vid < 120):
        __xar_case_k = vid
        if al_equal(__xar_case_k, 112):
            return "l_112"
        elif al_equal(__xar_case_k, 113):
            return "l_113"
        elif al_equal(__xar_case_k, 114):
            return "l_114"
        elif al_equal(__xar_case_k, 115):
            return "l_115"
        elif al_equal(__xar_case_k, 116):
            return "l_116"
        elif al_equal(__xar_case_k, 117):
            return "l_117"
        elif al_equal(__xar_case_k, 118):
            return "l_118"
        else:
            return "l_119"
    else:
        __xar_case_k = vid
        if al_equal(__xar_case_k, 120):
            return "l_120"
        elif al_equal(__xar_case_k, 121):
            return "l_121"
        elif al_equal(__xar_case_k, 122):
            return "l_122"
        elif al_equal(__xar_case_k, 123):
            return "l_123"
        elif al_equal(__xar_case_k, 124):
            return "l_124"
        elif al_equal(__xar_case_k, 125):
            return "l_125"
        elif al_equal(__xar_case_k, 126):
            return "l_126"
        else:
            return "l_127"

# Zero-allocation static RO-data `"l_0".."l_127"` lookup via binary dispatch, else `cat` + `number-to-string`.
# local
def xa_air_h2l_l_name(vid: int) -> str:
    if ((vid < 0) or (vid >= 128)):
        return ("l_" + number_to_string(vid))
    elif (vid >= 64):
        return xa_air_h2l_l_name_hi(vid)
    elif (vid < 32):
        if (vid < 16):
            if (vid < 8):
                __xar_case_k = vid
                if al_equal(__xar_case_k, 0):
                    return "l_0"
                elif al_equal(__xar_case_k, 1):
                    return "l_1"
                elif al_equal(__xar_case_k, 2):
                    return "l_2"
                elif al_equal(__xar_case_k, 3):
                    return "l_3"
                elif al_equal(__xar_case_k, 4):
                    return "l_4"
                elif al_equal(__xar_case_k, 5):
                    return "l_5"
                elif al_equal(__xar_case_k, 6):
                    return "l_6"
                else:
                    return "l_7"
            else:
                __xar_case_k = vid
                if al_equal(__xar_case_k, 8):
                    return "l_8"
                elif al_equal(__xar_case_k, 9):
                    return "l_9"
                elif al_equal(__xar_case_k, 10):
                    return "l_10"
                elif al_equal(__xar_case_k, 11):
                    return "l_11"
                elif al_equal(__xar_case_k, 12):
                    return "l_12"
                elif al_equal(__xar_case_k, 13):
                    return "l_13"
                elif al_equal(__xar_case_k, 14):
                    return "l_14"
                else:
                    return "l_15"
        elif (vid < 24):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 16):
                return "l_16"
            elif al_equal(__xar_case_k, 17):
                return "l_17"
            elif al_equal(__xar_case_k, 18):
                return "l_18"
            elif al_equal(__xar_case_k, 19):
                return "l_19"
            elif al_equal(__xar_case_k, 20):
                return "l_20"
            elif al_equal(__xar_case_k, 21):
                return "l_21"
            elif al_equal(__xar_case_k, 22):
                return "l_22"
            else:
                return "l_23"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 24):
                return "l_24"
            elif al_equal(__xar_case_k, 25):
                return "l_25"
            elif al_equal(__xar_case_k, 26):
                return "l_26"
            elif al_equal(__xar_case_k, 27):
                return "l_27"
            elif al_equal(__xar_case_k, 28):
                return "l_28"
            elif al_equal(__xar_case_k, 29):
                return "l_29"
            elif al_equal(__xar_case_k, 30):
                return "l_30"
            else:
                return "l_31"
    elif (vid < 48):
        if (vid < 40):
            __xar_case_k = vid
            if al_equal(__xar_case_k, 32):
                return "l_32"
            elif al_equal(__xar_case_k, 33):
                return "l_33"
            elif al_equal(__xar_case_k, 34):
                return "l_34"
            elif al_equal(__xar_case_k, 35):
                return "l_35"
            elif al_equal(__xar_case_k, 36):
                return "l_36"
            elif al_equal(__xar_case_k, 37):
                return "l_37"
            elif al_equal(__xar_case_k, 38):
                return "l_38"
            else:
                return "l_39"
        else:
            __xar_case_k = vid
            if al_equal(__xar_case_k, 40):
                return "l_40"
            elif al_equal(__xar_case_k, 41):
                return "l_41"
            elif al_equal(__xar_case_k, 42):
                return "l_42"
            elif al_equal(__xar_case_k, 43):
                return "l_43"
            elif al_equal(__xar_case_k, 44):
                return "l_44"
            elif al_equal(__xar_case_k, 45):
                return "l_45"
            elif al_equal(__xar_case_k, 46):
                return "l_46"
            else:
                return "l_47"
    elif (vid < 56):
        __xar_case_k = vid
        if al_equal(__xar_case_k, 48):
            return "l_48"
        elif al_equal(__xar_case_k, 49):
            return "l_49"
        elif al_equal(__xar_case_k, 50):
            return "l_50"
        elif al_equal(__xar_case_k, 51):
            return "l_51"
        elif al_equal(__xar_case_k, 52):
            return "l_52"
        elif al_equal(__xar_case_k, 53):
            return "l_53"
        elif al_equal(__xar_case_k, 54):
            return "l_54"
        else:
            return "l_55"
    else:
        __xar_case_k = vid
        if al_equal(__xar_case_k, 56):
            return "l_56"
        elif al_equal(__xar_case_k, 57):
            return "l_57"
        elif al_equal(__xar_case_k, 58):
            return "l_58"
        elif al_equal(__xar_case_k, 59):
            return "l_59"
        elif al_equal(__xar_case_k, 60):
            return "l_60"
        elif al_equal(__xar_case_k, 61):
            return "l_61"
        elif al_equal(__xar_case_k, 62):
            return "l_62"
        else:
            return "l_63"

# Scan forward from `vid` until `"l_<vid>"` is absent from `used`, returning `(name . next-vid)`.
# local
def xa_air_h2l_fresh_l_loop(vid: int, used):
    cand = xa_air_h2l_l_name(vid)
    if (al_bool((cand in used)) is None):
        return cons(cand, al_wrap((vid + 1)))
    else:
        return xa_air_h2l_fresh_l_loop(al_wrap((vid + 1)), used)

# Allocate a fresh `l_*` SSA variable name avoiding all pre-existing value names in the function.
def xa_air_h2l_fresh_val(st):
    vid = xa_air_h2l_st_vid(st)
    uv = xa_air_h2l_st_uvals(st)
    if (uv is None):
        return cons(xa_air_h2l_l_name(vid), xa_air_h2l_st_set_vid(st, al_wrap((vid + 1))))
    else:
        r = xa_air_h2l_fresh_l_loop(vid, uv)
        return cons(head(r), xa_air_h2l_st_set_vid(st, tail(r)))

# Allocate a fresh `lb_*` basic-block label avoiding all pre-existing block labels in the function.
def xa_air_h2l_fresh_blk(st):
    r = xa_air_l_fresh_val_loop("lb_", xa_air_h2l_st_bid(st), xa_air_h2l_st_ublks(st))
    return cons(head(r), xa_air_h2l_st_set_bid(st, tail(r)))

# Look up an existing shared trap block entry by trap kind in the function's trap alist.
def xa_air_h2l_trap_find(kind, lst):
    if (lst is None):
        return None
    elif al_equal(head(head(lst)), kind):
        return head(lst)
    else:
        return xa_air_h2l_trap_find(kind, tail(lst))

# Shared per-function trap blocks, one per trap kind (an alist of (kind bid . src)); 'no-share inside regions.
def xa_air_h2l_ensure_type_trap_blk(kind, src, st):
    cur = xa_air_h2l_st_traptype(st)
    ent = (xa_air_h2l_trap_find(kind, cur) if pairp(cur) else None)
    if pairp(ent):
        return cons(head(tail(ent)), st)
    elif al_eq(cur, sym("no-share")):
        return xa_air_h2l_fresh_blk(st)
    else:
        brt = xa_air_h2l_fresh_blk(st)
        tblk = head(brt)
        return cons(tblk, xa_air_h2l_st_set_traptype(tail(brt), cons(cons(kind, cons(tblk, src)), cur)))

# Emit a local cold trap block immediately when trap-block sharing is disabled (`'no-share`); no-op when shared.
def xa_air_h2l_finish_local_trap_blk(kind, tblk, src, st):
    if al_eq(xa_air_h2l_st_traptype(st), sym("no-share")):
        return xa_air_h2l_emit_trap_blk(tblk, kind, src, st)
    else:
        return st

# Trap block carrying the offending value (kind "i64": typed-i64 guard failure needs the value's type for the message).
# Always emitted locally (the value is only in scope here), right after the branch that targets it.
def xa_air_h2l_emit_trap_blk_val(bname, trap_kind, vop, src, st):
    __th_1 = st
    __th_2 = xa_air_h2l_open_blk(bname, None, ["cold"], __th_1)
    return xa_air_h2l_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), trap_kind], vop], src, None), __th_2)

# Open an AIR-L basic block with empty instructions, explicit parameters, and attributes.
def xa_air_h2l_open_blk(bname, bparams, battrs, st):
    return xa_air_h2l_st_set_blk(st, bname, bparams, None, battrs)

# Append a pre-constructed AIR-L instruction to the currently open block.
def xa_air_h2l_emit_inst(ins, st):
    return xa_air_h2l_st_push_inst(st, ins)

# Specialize 1-arg `tailcall.rt rt_b_print` / `rt_b_print_err` on a proven `"string"` argument to `rt_b_print*_str`.
# local
def xa_air_h2l_spec_print_term(term, kmap):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "tailcall.rt")):
        args = xa_air_term_args(term)
        if (pairp(args) and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) and
            al_truthy((
                lambda cn:
                    (al_equal(cn, "rt_b_print") or al_equal(cn, "rt_b_print_err"))
            )(str(xa_air_v_op_arg1(nth(0, args))))) and
            al_truthy(xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "string"))):
            cn = (
                "rt_b_print_str"
                if al_equal(str(xa_air_v_op_arg1(nth(0, args))), "rt_b_print")
                else "rt_b_print_err_str"
            )
            return xa_air_mk_term(
                "tailcall.rt",
                [[sym("imm-sym"), cn], nth(1, args)],
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        else:
            return term
    else:
        return term

# Record a raw block in lowering order, unpacking the shared header only once; for cold B3 error-sink blocks
# carrying unboxed `f64` values in `f64map`, materializes `rt_f64_box` immediately before each audited sink use.
def xa_air_h2l_close_blk(term, st):
    term_2 = xa_air_h2l_spec_print_term(term, xa_air_h2l_st_kmap(st))
    hdr = st[4]
    insts0 = reverse(xa_air_h2l_st_insts(st))
    battrs = (None if (hdr is None) else hdr[2])
    f64m = xa_air_h2l_st_f64map(st)
    b3_p = (
        (
            (xa_air_h2l_b3_sink_term_p(term_2) if al_truthy(xa_air_v_has_attr_p(battrs, "cold")) else None)
            if (al_len(f64m) > 0)
            else None
        )
        if (not (f64m is None))
        else None
    )
    rw = (
        xa_air_h2l_b3_box_at_sink_l(insts0, term_2, f64m, st)
        if al_truthy(b3_p)
        else [insts0, term_2, st]
    )
    fblk = (
        [None, None, nth(0, rw), nth(1, rw), None]
        if (hdr is None)
        else [hdr[0], hdr[1], nth(0, rw), nth(1, rw), battrs]
    )
    return xa_air_h2l_st_add_fblk(nth(2, rw), fblk)

# Emit an AIR-L instruction carrying the current source location and empty fact list.
def xa_air_h2l_emit(dsts, op, args, attrs, st):
    return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, op, args, None, xa_air_h2l_st_src(st), attrs), st)

# Emit an AIR-L instruction preserving explicit type/aliasing facts and attributes.
def xa_air_h2l_emit_facts(dsts, op, args, facts, attrs, st):
    return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, op, args, facts, xa_air_h2l_st_src(st), attrs), st)

# Emit a single-destination AIR-L instruction writing into an already-named SSA variable (noting a fixnum built by
# construction, xa-air-h2l-note-fxw).
def xa_air_h2l_emit_dst(dname, ty, op, args, attrs, st):
    return xa_air_h2l_emit([[dname, ty]], op, args, attrs, xa_air_h2l_note_fxw(dname, op, args, st))

# Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with no attributes.
def xa_air_h2l_emit_fresh(ty, op, args, st):
    vid = xa_air_h2l_st_vid(st)
    uv = xa_air_h2l_st_uvals(st)
    if (uv is None):
        vn = xa_air_h2l_l_name(vid)
        ins = xa_air_mk_inst([[vn, ty]], op, args, None, xa_air_h2l_st_src(st), None)
        return cons(vn, xa_air_h2l_st_set_vid_inst(st, al_wrap((vid + 1)), ins))
    else:
        vr = xa_air_h2l_fresh_l_loop(vid, uv)
        vn = head(vr)
        ins = xa_air_mk_inst([[vn, ty]], op, args, None, xa_air_h2l_st_src(st), None)
        return cons(vn, xa_air_h2l_st_set_vid_inst(st, tail(vr), ins))

# Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with explicit attributes.
def xa_air_h2l_emit_fresh_attrs(ty, op, args, attrs, st):
    vid = xa_air_h2l_st_vid(st)
    uv = xa_air_h2l_st_uvals(st)
    if (uv is None):
        vn = xa_air_h2l_l_name(vid)
        ins = xa_air_mk_inst([[vn, ty]], op, args, None, xa_air_h2l_st_src(st), attrs)
        return cons(vn, xa_air_h2l_st_set_vid_inst(st, al_wrap((vid + 1)), ins))
    else:
        vr = xa_air_h2l_fresh_l_loop(vid, uv)
        vn = head(vr)
        ins = xa_air_mk_inst([[vn, ty]], op, args, None, xa_air_h2l_st_src(st), attrs)
        return cons(vn, xa_air_h2l_st_set_vid_inst(st, tail(vr), ins))

# Construct an unconditional AIR-L `jump` terminator forwarding SSA variable arguments.
def xa_air_h2l_jump_term(target, arg_vars, src):
    return xa_air_mk_term("jump", [[sym("blk-ref"), target, xa_air_l_map_vars(arg_vars, None)]], src, None)

# Construct a conditional AIR-L `br` terminator forwarding branch arguments to both target blocks.
def xa_air_h2l_br_term(cond_v, t_blk, t_args, f_blk, f_args, src):
    return xa_air_mk_term(
        "br",
        [
            [sym("var"), cond_v],
            [sym("blk-ref"), t_blk, xa_air_l_map_vars(t_args, None)],
            [sym("blk-ref"), f_blk, xa_air_l_map_vars(f_args, None)]
        ],
        src,
        None
    )

# Emit a standalone cold basic block terminating immediately with `(trap <kind>)`.
def xa_air_h2l_emit_trap_blk(bname, trap_kind, src, st):
    __th_1 = st
    __th_2 = xa_air_h2l_open_blk(bname, None, ["cold"], __th_1)
    return xa_air_h2l_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), trap_kind]], src, None), __th_2)

# True when every element in `[i, n)` of static vector datum `v` is an inline 61-bit fixnum (never BigInt/f64/heap).
def xa_air_h2l_all_fix_vec_p(v, i, n):
    if (i >= n):
        return True
    else:
        e = al_vec_ref(v, i)
        if (numberp(e) and
            (f64p(e) is None) and
            (e >= -1152921504606846976) and
            (e <= 1152921504606846975)):
            return xa_air_h2l_all_fix_vec_p(v, al_wrap((i + 1)), n)
        else:
            return None

# Fact / kind helpers for H->L
# Map each module data label to its runtime kind string (`string`, `f64`, `vec`, `pair`, `bigint`); a string
# payload of at most 32 bytes is also kept under "$s:<label>" for `xa-air-h2l-short-str-const`, an `f64`
# payload under "$f:<label>" for `xa-air-h2l-f64-const-raw`, and a plain subtag-104 `vec` literal's exact
# length under "$vl:<label>" (plus "$vf:<label>" = t when every element is a fixnum).
def xa_air_h2l_build_data_kinds(data, acc):
    if (data is None):
        return acc
    else:
        d = head(data)
        return xa_air_h2l_build_data_kinds(tail(data), (
            (
                lambda k:
                    (
                        lambda pl_p:
                            (
                                lambda acc1:
                                    (xa_sb_put(("$s:" + nth(0, d)), nth(2, d), acc1) if (al_equal(k, "string") and al_truthy(pl_p) and stringp(nth(2, d)) and (al_len(nth(2, d)) <= 32)) else (xa_sb_put(("$f:" + nth(0, d)), nth(2, d), acc1) if (al_equal(k, "f64") and al_truthy(pl_p) and f64p(nth(2, d))) else ((
                                        lambda v:
                                            (
                                                lambda vn:
                                                    (
                                                        lambda acc2:
                                                            (
                                                                xa_sb_put(("$vf:" + nth(0, d)), True, acc2)
                                                                if al_truthy(xa_air_h2l_all_fix_vec_p(v, 0, vn))
                                                                else acc2
                                                            )
                                                    )(xa_sb_put(("$vl:" + nth(0, d)), vn, acc1))
                                            )(al_len(v))
                                    )(nth(2, d)) if (al_equal(k, "vec") and al_truthy(pl_p) and vecp(nth(2, d))) else ((
                                        lambda nv:
                                            (
                                                lambda u64:
                                                    (
                                                        lambda i64v:
                                                            (
                                                                lambda acc2:
                                                                    (
                                                                        xa_sb_put(("$u:" + nth(0, d)), True, acc2)
                                                                        if ((nv >= 0) and (nv < 18446744073709551616))
                                                                        else acc2
                                                                    )
                                                            )(xa_sb_put(("$i:" + nth(0, d)), i64v, acc1))
                                                    )(((u64 - 18446744073709551616) if (u64 >= 9223372036854775808) else u64))
                                            )((nv % 18446744073709551616))
                                    )(nth(2, d)) if (al_equal(k, "bigint") and al_truthy(pl_p) and numberp(nth(2, d)) and (f64p(nth(2, d)) is None)) else acc1))))
                            )(xa_sb_put(nth(0, d), k, acc))
                    )(pairp(tail(tail(d))))
            )(str(nth(1, d)))
            if (pairp(d) and pairp(tail(d)) and stringp(nth(0, d)))
            else acc
        ))

# Extract the first recognized runtime kind name from an AIR fact list (`"pair"`, `("kind" "pair")`, or the
# fixnum fact `"fix"`, which maps to kind "fix").
def xa_air_h2l_extract_fact_kind(facts):
    if (facts is None):
        return None
    else:
        f = head(facts)
        if stringp(f):
            if (al_equal(f, "fix") or (not (xa_air_kind_info(f) is None))):
                return f
            else:
                return xa_air_h2l_extract_fact_kind(tail(facts))
        elif (pairp(f) and al_equal(str(head(f)), "kind") and pairp(tail(f))):
            return str(nth(1, f))
        else:
            return xa_air_h2l_extract_fact_kind(tail(facts))

# Check whether a variable operand is recorded as having `target-kind` in the function's kind map.
def xa_air_h2l_op_is_kind_p(orig_op, kind_map, target_kind):
    return (
        al_eq(xa_air_v_op_tag(orig_op), sym("var")) and
        al_equal(xa_sb_get_val(xa_air_v_op_arg1(orig_op), kind_map), target_kind)
    )

# Normalize short kind aliases (`str`/`sym`/`clo`/`struct`) before kind-disjointness checks.
def xa_air_h2l_norm_kind(k):
    if al_equal(k, "str"):
        return "string"
    elif al_equal(k, "sym"):
        return "symbol"
    elif al_equal(k, "clo"):
        return "closure"
    elif al_equal(k, "struct"):
        return "vec"
    else:
        return k

# Return the known static kind string of a variable operand from `kind-map` or the verifier fact chain, else nil.
def xa_air_h2l_op_known_kind(op, kind_map, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(op)
        km = xa_sb_get_val(vn, kind_map)
        if stringp(km):
            return km
        elif ((valtbl is None) or (blocks is None)):
            return None
        else:
            kf = xa_air_v_chain_get_fact_loop(vn, "kind", valtbl, blocks, {}, 0)
            if (kf is None):
                return None
            else:
                return str(tail(kf))

# Test whether a value statically known to have kind `known` (or nil if unknown) can possibly match `target`.
def xa_air_h2l_kind_may_be_p(known, target):
    if (known is None):
        return True
    else:
        kk = xa_air_h2l_norm_kind(known)
        tk = xa_air_h2l_norm_kind(target)
        if al_equal(kk, tk):
            return True
        elif al_equal(tk, "vec"):
            return (al_equal(kk, "raw-f64-struct") or al_equal(kk, "raw-i64-struct"))
        elif (al_equal(tk, "raw-f64-struct") or al_equal(tk, "raw-i64-struct")):
            return al_equal(kk, "vec")
        elif al_equal(tk, "pair"):
            return al_equal(kk, "list")
        elif al_equal(tk, "nil"):
            return al_equal(kk, "list")
        elif al_equal(tk, "list"):
            return (al_equal(kk, "pair") or al_equal(kk, "nil"))
        elif al_equal(tk, "number"):
            return (
                al_equal(kk, "fix") or
                (al_equal(kk, "bigint") or (al_equal(kk, "int") or al_equal(kk, "f64")))
            )
        elif (al_equal(tk, "fix") or al_equal(tk, "bigint")):
            return (al_equal(kk, "number") or al_equal(kk, "int"))
        elif al_equal(tk, "f64"):
            return al_equal(kk, "number")
        elif al_equal(tk, "int"):
            return (al_equal(kk, "fix") or (al_equal(kk, "bigint") or al_equal(kk, "number")))
        else:
            return None

# Test whether `op` can possibly have runtime kind `target`, avoiding dead tagged loads on conflicting `(kind ...)` facts.
def xa_air_h2l_op_may_be_kind_p(op, kind_map, valtbl, blocks, target):
    return xa_air_h2l_kind_may_be_p(xa_air_h2l_op_known_kind(op, kind_map, valtbl, blocks), target)

# True for `at` on a receiver proven to be an i32/u8 vector or a string: every element or byte code it returns is a
# fixnum (any other outcome traps), so arithmetic and index uses of the result need no tag test.
def xa_air_h2l_at_fix_p(rtn, args, kind_map):
    return (
        (
            (
                (
                    lambda k:
                        (
                            al_equal(k, "i32-vec") or
                            (al_equal(k, "u8-vec") or (al_equal(k, "string") or al_equal(k, "str")))
                        )
                )(xa_sb_get_val(xa_air_v_op_arg1(nth(1, args)), kind_map))
                if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                else None
            )
            if al_num_eq(xa_list_len(args), 3)
            else None
        )
        if al_equal(rtn, "rt_b_at")
        else None
    )

# Infer the static runtime kind produced by an AIR-H instruction from its facts, opcode, constant
# payload, or runtime callee.
def xa_air_h2l_inst_kind(op, args, facts, kind_map, data_map):
    fk = xa_air_h2l_extract_fact_kind(facts)
    if (not (fk is None)):
        return fk
    elif al_equal(op, "h.const"):
        if (args is None):
            return None
        else:
            tg = xa_air_v_op_tag(head(args))
            if al_eq(tg, sym("imm-i")):
                return "fix"
            elif al_eq(tg, sym("imm-nil")):
                return "nil"
            elif al_eq(tg, sym("imm-sym")):
                return "symbol"
            elif al_eq(tg, sym("imm-str")):
                return "string"
            elif al_eq(tg, sym("imm-data")):
                return xa_sb_get_val(str(xa_air_v_op_arg1(head(args))), data_map)
            else:
                return None
    elif al_equal(op, "l.fix.word"):
        return "fix"
    elif al_truthy(string_eq_at(op, 0, "l.")):
        return None
    elif al_equal(op, "h.refine"):
        f1 = (xa_air_v_op_arg1(nth(1, args)) if pairp(tail(args)) else None)
        rk = (None if (f1 is None) else xa_air_h2l_extract_fact_kind([f1]))
        if (not (rk is None)):
            return rk
        elif (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
            return xa_sb_get_val(xa_air_v_op_arg1(head(args)), kind_map)
        else:
            return None
    elif al_equal(op, "h.check"):
        if pairp(args):
            return str(xa_air_v_op_arg1(head(args)))
        else:
            return None
    elif al_equal(op, "h.cons"):
        return "pair"
    elif al_equal(op, "h.vec.new"):
        return "vec"
    elif al_equal(op, "h.f64.box"):
        return "f64"
    elif (al_equal(op, "h.map.put") or al_equal(op, "h.map.put.reuse")):
        return "map"
    elif ((al_truthy(string_eq_at(op, 0, "h.fx.")) and
            ((not (xa_air_h2l_fx_bin_l_op(op) is None)) or
                al_equal(op, "h.fx.mul") or
                al_equal(op, "h.fx.shl") or
                al_equal(op, "h.fx.shr") or
                al_equal(op, "h.fx.div") or
                al_equal(op, "h.fx.mod"))) or
        al_equal(op, "h.vec.len") or
        al_equal(op, "h.str.len") or
        al_equal(op, "h.str.byte")):
        return "fix"
    elif al_equal(op, "call.rt"):
        rtn = (
            str(xa_air_v_op_arg1(nth(0, args)))
            if (pairp(args) and al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")))
            else None
        )
        if (al_equal(rtn, "rt_b_f64_add") or
            al_equal(rtn, "rt_b_f64_sub") or
            al_equal(rtn, "rt_b_f64_mul") or
            al_equal(rtn, "rt_b_f64_div") or
            al_equal(rtn, "rt_b_f64_fma") or
            al_equal(rtn, "rt_b_f32_fma") or
            al_equal(rtn, "rt_b_f64_sqrt") or
            al_equal(rtn, "rt_b_f64_floor") or
            al_equal(rtn, "rt_b_f64_ceil") or
            al_equal(rtn, "rt_b_f64_trunc") or
            al_equal(rtn, "rt_b_f64") or
            al_equal(rtn, "rt_b_f64_i64")):
            return "f64"
        elif (al_equal(rtn, "rt_b_make_map") or
            al_equal(rtn, "rt_b_map_put") or
            al_equal(rtn, "rt_fbip_map_put") or
            al_equal(rtn, "rt_b_map_from_pairs") or
            al_equal(rtn, "rt_b_map_merge") or
            al_equal(rtn, "rt_b_map_del")):
            return "map"
        elif (al_equal(rtn, "rt_b_sym") or
            al_equal(rtn, "rt_b_string_to_symbol") or
            al_equal(rtn, "rt_str_range_to_sym")):
            return "symbol"
        elif (al_equal(rtn, "rt_b_f64_to_str") or
            al_equal(rtn, "rt_b_str") or
            al_equal(rtn, "rt_str_append2") or
            al_equal(rtn, "rt_b_string_append") or
            al_equal(rtn, "rt_b_number_to_string") or
            al_equal(rtn, "rt_b_symbol_to_string") or
            al_equal(rtn, "rt_b_mmap_file") or
            al_equal(rtn, "rt_b_read_file") or
            al_equal(rtn, "rt_b_bytes_concat") or
            al_equal(rtn, "rt_b_strbuf_to_str") or
            al_equal(rtn, "rt_b_print_str") or
            al_equal(rtn, "rt_b_print_err_str")):
            return "string"
        elif (al_equal(rtn, "rt_b_vec") or al_equal(rtn, "rt_b_vec_set") or al_equal(rtn, "rt_fbip_vec_set")):
            return "vec"
        elif (al_equal(rtn, "rt_b_f64_vec_ref") or
            al_equal(rtn, "rt_b_f32_vec_ref") or
            al_equal(rtn, "rt_ext_bytes_f32_dot_at") or
            al_equal(rtn, "rt_ext_bytes_f32_l2_at") or
            al_equal(rtn, "rt_ffi_read_f64") or
            al_equal(rtn, "rt_ffi_read_f32") or
            al_equal(rtn, "rt_ffi_f64_dot_ptr") or
            (al_equal(rtn, "rt_b_at") and
                al_num_eq(xa_list_len(args), 3) and
                (al_truthy(xa_air_h2l_op_is_kind_p(nth(1, args), kind_map, "f64-vec")) or
                    al_truthy(xa_air_h2l_op_is_kind_p(nth(1, args), kind_map, "f32-vec"))))):
            return "f64"
        elif (al_equal(rtn, "rt_b_i64_vec_make") or
            al_equal(rtn, "rt_b_i64_vec_from_list") or
            al_equal(rtn, "rt_b_i64_vec_set") or
            al_equal(rtn, "rt_fbip_i64_vec_set") or
            al_truthy(xa_word_ntt_rt_p(rtn)) or
            al_equal(rtn, "rt_b_fd_mmap_read_i64_vec") or
            al_equal(rtn, "rt_b_bytes_to_i64_vec") or
            al_equal(rtn, "rt_b_i32_vec_hist")):
            return "i64-vec"
        elif (al_equal(rtn, "rt_b_f64_vec_from_list") or
            al_equal(rtn, "rt_b_f64_vec_set") or
            al_equal(rtn, "rt_fbip_f64_vec_set") or
            al_equal(rtn, "rt_b_fd_mmap_read_f64_vec") or
            al_equal(rtn, "rt_b_bytes_to_f64_vec") or
            al_equal(rtn, "rt_b_f64_vec_scatter_add") or
            al_equal(rtn, "rt_b_f64_vec_mul_add1")):
            return "f64-vec"
        elif (al_equal(rtn, "rt_b_i32_vec_make") or
            al_equal(rtn, "rt_b_i32_vec_from_list") or
            al_equal(rtn, "rt_b_i32_vec_set") or
            al_equal(rtn, "rt_fbip_i32_vec_set") or
            al_equal(rtn, "rt_b_fd_mmap_read_i32_vec") or
            al_equal(rtn, "rt_b_bytes_to_i32_vec") or
            al_equal(rtn, "rt_b_i32_vec_filter_range") or
            al_equal(rtn, "rt_b_f64_vec_filter_sel") or
            al_equal(rtn, "rt_b_i32_vec_pack_cond") or
            al_equal(rtn, "rt_b_i32_vec_filter_sel")):
            return "i32-vec"
        elif (al_equal(rtn, "rt_b_f32_vec_make") or
            al_equal(rtn, "rt_b_f32_vec_from_list") or
            al_equal(rtn, "rt_b_f32_vec_set") or
            al_equal(rtn, "rt_fbip_f32_vec_set") or
            al_equal(rtn, "rt_b_fd_mmap_read_f32_vec") or
            al_equal(rtn, "rt_b_bytes_to_f32_vec")):
            return "f32-vec"
        elif (al_equal(rtn, "rt_b_u8_vec_make") or
            al_equal(rtn, "rt_b_u8_vec_from_list") or
            al_equal(rtn, "rt_b_u8_vec_set") or
            al_equal(rtn, "rt_fbip_u8_vec_set") or
            al_equal(rtn, "rt_b_fd_mmap_read_u8") or
            al_equal(rtn, "rt_b_i32_vec_mask_range") or
            al_equal(rtn, "rt_b_f64_vec_mask_filter")):
            return "u8-vec"
        elif (al_equal(rtn, "rt_ext_bytes_from_str") or
            al_equal(rtn, "rt_ext_bytes_slice") or
            al_equal(rtn, "rt_ffi_ext_bytes_wrap")):
            return "ext-bytes"
        elif (al_equal(rtn, "rt_mut_bytes_set_u8") or
            al_equal(rtn, "rt_mut_bytes_set_u16") or
            al_equal(rtn, "rt_mut_bytes_set_u32") or
            al_equal(rtn, "rt_mut_bytes_set_i64") or
            al_equal(rtn, "rt_mut_bytes_fill") or
            al_equal(rtn, "rt_mut_bytes_copy_from") or
            al_equal(rtn, "rt_mut_bytes_swizzle4") or
            al_equal(rtn, "rt_mut_bytes_color_conv") or
            al_equal(rtn, "rt_mut_bytes_png_unfilter") or
            al_equal(rtn, "rt_mut_bytes_yuv420_to_rgba")):
            return "mut-bytes"
        elif al_equal(rtn, "rt_ext_bytes_to_str"):
            return "string"
        elif (al_equal(rtn, "rt_ext_bytes_len") or
            al_equal(rtn, "rt_ext_bytes_u8_at") or
            al_equal(rtn, "rt_ext_bytes_u16_at") or
            al_equal(rtn, "rt_ext_bytes_u32_at") or
            al_equal(rtn, "rt_ext_bytes_crc32c") or
            al_equal(rtn, "rt_ext_bytes_cmp_str_range") or
            al_equal(rtn, "rt_mut_bytes_len") or
            al_equal(rtn, "rt_mut_bytes_u8_at") or
            al_equal(rtn, "rt_mut_bytes_u16_at") or
            al_equal(rtn, "rt_mut_bytes_u32_at")):
            return "fix"
        elif (al_equal(rtn, "rt_b_i64_vec_ref") or
            al_equal(rtn, "rt_i64_to_val") or
            al_equal(rtn, "rt_u64_to_val") or
            al_equal(rtn, "rt_b_f64_to_int") or
            al_equal(rtn, "rt_b_int") or
            al_equal(rtn, "rt_ffi_i64_to_val") or
            al_equal(rtn, "rt_ffi_u64_to_val") or
            al_equal(rtn, "rt_ffi_read_i64") or
            al_equal(rtn, "rt_ffi_read_i32") or
            al_equal(rtn, "rt_ffi_read_u32") or
            al_equal(rtn, "rt_ffi_read_u8") or
            al_equal(rtn, "rt_ffi_read_u32_be") or
            al_equal(rtn, "rt_ffi_read_u64_be")):
            return "int"
        elif (al_equal(rtn, "rt_add2") or
            al_equal(rtn, "rt_sub2") or
            al_equal(rtn, "rt_mul2") or
            al_equal(rtn, "rt_div2") or
            al_equal(rtn, "rt_mod2") or
            al_equal(rtn, "rt_neg")):
            return "number"
        elif al_equal(rtn, "rt_b_future"):
            return "future"
        elif (al_equal(rtn, "rt_b_len") or
            al_equal(rtn, "rt_b_length") or
            al_equal(rtn, "rt_b_i64_vec_len") or
            al_equal(rtn, "rt_b_f64_vec_len") or
            al_equal(rtn, "rt_b_i32_vec_len") or
            al_equal(rtn, "rt_b_f32_vec_len") or
            al_equal(rtn, "rt_b_u8_vec_len") or
            al_equal(rtn, "rt_b_i32_vec_ref") or
            al_equal(rtn, "rt_b_u8_vec_ref") or
            al_equal(rtn, "rt_b_vec_len") or
            al_equal(rtn, "rt_b_string_length") or
            al_equal(rtn, "rt_b_bytes_skip_ws") or
            al_equal(rtn, "rt_b_bytes_scan_atom") or
            al_equal(rtn, "rt_b_bytes_find_byte") or
            al_truthy(xa_word_rt_fix_p(rtn)) or
            al_equal(rtn, "rt_b_bytes_crc32c") or
            al_equal(rtn, "rt_b_i64_vec_count_distinct_sel") or
            al_equal(rtn, "rt_b_bytes_find_byte_in") or
            al_equal(rtn, "rt_b_bytes_find_json_special") or
            al_equal(rtn, "rt_b_bytes_find_html_special") or
            al_equal(rtn, "rt_b_bytes_skip_json_ws") or
            al_equal(rtn, "rt_b_strbuf_len") or
            al_truthy(xa_air_h2l_at_fix_p(rtn, args, kind_map))):
            return "fix"
        else:
            return xa_word_rt_kind(rtn)
    else:
        return None

# True when an `h.refine` re-proves a heap kind contradicting the static kind its input already carries, so
# collapsing the refinement into that input would strip the justification a guarded header or field read at a
# negative offset needs to pass `xa-air-verify-mod` on the AIR-L module. Such a refinement is lowered as a
# real AIR-L instruction (both backend kits emit it as a move) instead of being substituted away.
def xa_air_h2l_refine_narrows_p(args, kind_map):
    if ((not pairp(args)) or
        (not pairp(tail(args))) or
        (not al_eq(xa_air_v_op_tag(head(args)), sym("var")))):
        return None
    else:
        f1 = xa_air_v_op_arg1(nth(1, args))
        rk = (None if (f1 is None) else xa_air_h2l_extract_fact_kind([f1]))
        pk = xa_sb_get_val(xa_air_v_op_arg1(head(args)), kind_map)
        return (
            al_bool((not (rk is None))) and
            (al_bool((not (pk is None))) and al_bool((not al_equal(rk, pk))))
        )

# Kind classification for h.is / h.check
# Classify an AIR kind name into its low-level representation test: exact word (`nil`), 3-bit low tag,
# heap header subtag list, `list`, or `number`.
def xa_air_h2l_kind_spec(k):
    if al_equal(k, "nil"):
        return cons(sym("word"), 7)
    elif al_equal(k, "fix"):
        return cons(sym("tag"), 0)
    elif al_equal(k, "pair"):
        return cons(sym("tag"), 1)
    elif (al_equal(k, "string") or al_equal(k, "str")):
        return cons(sym("tag"), 2)
    elif (al_equal(k, "symbol") or al_equal(k, "sym")):
        return cons(sym("tag"), 3)
    elif (al_equal(k, "closure") or al_equal(k, "clo")):
        return cons(sym("tag"), 4)
    elif al_equal(k, "bigint"):
        return cons(sym("tag"), 6)
    elif al_equal(k, "number"):
        return cons(sym("number"), None)
    elif al_equal(k, "list"):
        return cons(sym("list"), None)
    elif al_equal(k, "cell"):
        return cons(sym("subtags"), [40])
    elif al_equal(k, "f64-vec"):
        return cons(sym("subtags"), [56])
    elif al_equal(k, "ext-bytes"):
        return cons(sym("subtags"), [64])
    elif al_equal(k, "mut-bytes"):
        return cons(sym("subtags"), [96])
    elif al_equal(k, "pid"):
        return cons(sym("subtags"), [72])
    elif al_equal(k, "f32-vec"):
        return cons(sym("subtags"), [88])
    elif (al_equal(k, "vec") or al_equal(k, "struct")):
        return cons(sym("subtags"), [104, 120, 152])
    elif al_equal(k, "raw-f64-struct"):
        return cons(sym("subtags"), [120])
    elif al_equal(k, "i64-vec"):
        return cons(sym("subtags"), [136])
    elif al_equal(k, "raw-i64-struct"):
        return cons(sym("subtags"), [152])
    elif al_equal(k, "map"):
        return cons(sym("subtags"), [168])
    elif al_equal(k, "future"):
        return cons(sym("subtags"), [176])
    elif al_equal(k, "i32-vec"):
        return cons(sym("subtags"), [184])
    elif al_equal(k, "slice"):
        return cons(sym("subtags"), [200])
    elif al_equal(k, "strbuf"):
        return cons(sym("subtags"), [208])
    elif al_equal(k, "f64"):
        return cons(sym("subtags"), [216])
    elif al_equal(k, "hnode"):
        return cons(sym("subtags"), [232])
    elif al_equal(k, "u8-vec"):
        return cons(sym("subtags"), [248])
    else:
        return None

# Refine a value on the edge where its 3-bit pointer tag was just proven to be 5, so the header read at `-5`
# stays inside the window `xa-air-verify-mod` checks even when the value still carries a disjoint static kind
# fact. A union member guard reaches exactly that: `(or f64 str)` tests the `f64` subtag on a value the
# compiler already knows is a string. Non-variable operands carry no facts and pass through unchanged.
def xa_air_h2l_refine_tag5(x_op, st):
    if (not al_eq(xa_air_v_op_tag(x_op), sym("var"))):
        return cons(x_op, st)
    else:
        rr = xa_air_h2l_emit_fresh("val", "h.refine", [x_op, [sym("imm-fact"), ["tag", 5]]], st)
        return cons([sym("var"), head(rr)], tail(rr))

# Emit a short-circuiting chain of `l.eq` branches checking an object's masked header subtag against one
# or more valid subtag codes.
def xa_air_h2l_emit_subtag_loop(subv, subtags, jblk, src, st):
    st1 = head(subtags)
    rem = tail(subtags)
    if (rem is None):
        cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), subv], [sym("imm-i"), st1]], st)
        st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))
        return st2
    else:
        cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), subv], [sym("imm-i"), st1]], st)
        brn = xa_air_h2l_fresh_blk(tail(cr))
        nblk = head(brn)
        __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), jblk, [head(cr)], nblk, None, src), tail(brn))
        __th_2 = xa_air_h2l_open_blk(nblk, None, None, __th_1)
        return xa_air_h2l_emit_subtag_loop(subv, rem, jblk, src, __th_2)

# Choose the destination `b1` SSA variable name for a multi-block `h.is` join block (reusing `dst-opt`
# or allocating fresh).
def xa_air_h2l_emit_is_join_res(dst_opt, st):
    if (dst_opt is None):
        return xa_air_h2l_fresh_val(st)
    else:
        return cons(dst_opt, st)

# Lower an `h.is` / `h.check` runtime kind test into AIR-L low-tag, word, or tag-5 header subtag comparisons.
def xa_air_h2l_emit_is(kind, x_op, dst_opt, st):
    spec = xa_air_h2l_kind_spec(kind)
    known = xa_air_h2l_op_known_kind(x_op, xa_air_h2l_st_kmap(st), None, None)
    src = xa_air_h2l_st_src(st)
    if ((spec is None) or (not al_truthy(xa_air_h2l_kind_may_be_p(known, kind)))):
        if (dst_opt is None):
            return xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 1]], st)
        else:
            return cons(
                dst_opt,
                xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 1]], None, st)
            )
    elif (al_eq(head(spec), sym("number")) and
        (al_equal(known, "fix") or
            al_equal(known, "bigint") or
            al_equal(known, "f64") or
            al_equal(known, "number"))):
        if (dst_opt is None):
            return xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 0]], st)
        else:
            return cons(
                dst_opt,
                xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 0]], None, st)
            )
    else:
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
        wv = head(wr)
        st1 = tail(wr)
        if al_eq(head(spec), sym("word")):
            if (dst_opt is None):
                return xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), wv], [sym("imm-i"), tail(spec)]], st1)
            else:
                return cons(
                    dst_opt,
                    xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", [[sym("var"), wv], [sym("imm-i"), tail(spec)]], None, st1)
                )
        elif al_eq(head(spec), sym("tag")):
            tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7]], st1)
            tv = head(tr)
            st2 = tail(tr)
            if (dst_opt is None):
                return xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), tv], [sym("imm-i"), tail(spec)]], st2)
            else:
                return cons(
                    dst_opt,
                    xa_air_h2l_emit_dst(dst_opt, "b1", "l.eq", [[sym("var"), tv], [sym("imm-i"), tail(spec)]], None, st2)
                )
        elif al_eq(head(spec), sym("list")):
            nr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), wv], [sym("imm-i"), 7]], st1)
            is_nil = head(nr)
            brp = xa_air_h2l_fresh_blk(tail(nr))
            pblk = head(brp)
            brj = xa_air_h2l_fresh_blk(tail(brp))
            jblk = head(brj)
            st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is_nil, jblk, [is_nil], pblk, None, src), tail(brj))
            st3 = xa_air_h2l_open_blk(pblk, None, None, st2)
            tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7]], st3)
            pr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 1]], tail(tr))
            st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(pr)], src), tail(pr))
            rr = xa_air_h2l_emit_is_join_res(dst_opt, st4)
            rv = head(rr)
            return cons(rv, xa_air_h2l_open_blk(jblk, [[rv, "b1", None]], None, tail(rr)))
        elif al_eq(head(spec), sym("subtags")):
            tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7]], st1)
            t5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 5]], tail(tr))
            is_t5 = head(t5r)
            brh = xa_air_h2l_fresh_blk(tail(t5r))
            hblk = head(brh)
            brj = xa_air_h2l_fresh_blk(tail(brh))
            jblk = head(brj)
            st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is_t5, hblk, None, jblk, [is_t5], src), tail(brj))
            st3 = xa_air_h2l_open_blk(hblk, None, None, st2)
            rfr = xa_air_h2l_refine_tag5(x_op, st3)
            hr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], head(rfr), [sym("imm-i"), -5]], tail(rfr))
            sr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 248]], tail(hr))
            st4 = xa_air_h2l_emit_subtag_loop(head(sr), tail(spec), jblk, src, tail(sr))
            rr = xa_air_h2l_emit_is_join_res(dst_opt, st4)
            rv = head(rr)
            return cons(rv, xa_air_h2l_open_blk(jblk, [[rv, "b1", None]], None, tail(rr)))
        else:
            tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7]], st1)
            tg = head(tr)
            fr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 0]], tail(tr))
            is_fix = head(fr)
            brb = xa_air_h2l_fresh_blk(tail(fr))
            bblk = head(brb)
            br5 = xa_air_h2l_fresh_blk(tail(brb))
            t5blk = head(br5)
            brh = xa_air_h2l_fresh_blk(tail(br5))
            hblk = head(brh)
            brj = xa_air_h2l_fresh_blk(tail(brh))
            jblk = head(brj)
            st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is_fix, jblk, [is_fix], bblk, None, src), tail(brj))
            st3 = xa_air_h2l_open_blk(bblk, None, None, st2)
            bir = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 6]], st3)
            st4 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bir), jblk, [head(bir)], t5blk, None, src), tail(bir))
            st5 = xa_air_h2l_open_blk(t5blk, None, None, st4)
            t5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 5]], st5)
            st6 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(t5r), hblk, None, jblk, [head(t5r)], src), tail(t5r))
            st7 = xa_air_h2l_open_blk(hblk, None, None, st6)
            rfr = xa_air_h2l_refine_tag5(x_op, st7)
            hr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], head(rfr), [sym("imm-i"), -5]], tail(rfr))
            sr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 248]], tail(hr))
            f64r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(sr)], [sym("imm-i"), 216]], tail(sr))
            st8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(f64r)], src), tail(f64r))
            rr = xa_air_h2l_emit_is_join_res(dst_opt, st8)
            rv = head(rr)
            return cons(rv, xa_air_h2l_open_blk(jblk, [[rv, "b1", None]], None, tail(rr)))

# Constant fixnum, known-fixnum, and power-of-2 helpers
# Resolve an SSA operand back to its compile-time 61-bit fixnum immediate `(t . n)` if defined by
# `h.const`, else nil.
def xa_air_h2l_const_fixnum(opnd, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
        if (ve is None):
            return None
        else:
            def_site = tail(tail(tail(ve)))
            def_inst = tail(def_site)
            op0 = head(tail(def_inst))
            if (not al_equal((op0 if stringp(op0) else str(op0)), "h.const")):
                return None
            else:
                b = head(def_site)
                i = head(def_inst)
                if ((b >= 0) and (b < al_len(blocks)) and (i >= 0)):
                    insts = xa_air_blk_insts(al_vec_ref(blocks, b))
                    if (i < al_len(insts)):
                        inst = al_vec_ref(insts, i)
                        iargs = (inst[3] if vecp(inst) else xa_air_inst_args(inst))
                        if (pairp(iargs) and al_eq(xa_air_v_op_tag(head(iargs)), sym("imm-i"))):
                            n = xa_air_v_op_arg1(head(iargs))
                            if (numberp(n) and (not f64p(n)) and al_truthy(xa_air_l_fixnum_fits(n))):
                                return cons(True, n)
                            else:
                                return None
                        else:
                            return None
                    else:
                        return None
                else:
                    return None

# Check whether an operand is statically known to hold a tagged fixnum via immediate, `fix` fact chain,
# or `h.const`.
def xa_air_h2l_op_known_fix_p(opnd, valtbl, blocks):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        return xa_air_l_fixnum_fits(xa_air_v_op_arg1(opnd))
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(opnd)
        return al_or(
            xa_air_v_chain_has_fact_loop(vn, "fix", valtbl, blocks, {}, 0),
            lambda: al_bool((not (xa_air_h2l_const_fixnum(opnd, valtbl, blocks) is None)))
        )
    else:
        return None

# Check whether an SSA operand is directly produced by `h.vec.new` (guaranteeing standard boxed vector
# layout, subtag 104).
def xa_air_h2l_known_vec_new_p(opnd, valtbl):
    return (
        (
            lambda ve:
                (al_bool((not (ve is None))) and al_equal(str(nth(5, ve)), "h.vec.new"))
        )(xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl))
        if al_eq(xa_air_v_op_tag(opnd), sym("var"))
        else None
    )

# Repeatedly divide by 2 to find the exponent `k` (<= 59) of a power-of-two integer, or return -1.
def xa_air_h2l_pow2_exp_loop(n, k: int) -> int:
    if (k > 59):
        return -1
    elif al_num_eq(n, 1):
        return k
    elif (not al_num_eq((n % 2), 0)):
        return -1
    else:
        return xa_air_h2l_pow2_exp_loop(al_div(n, 2), al_wrap((k + 1)))

# Return `k >= 1` when `n` is a positive integer power of two (`2^k`), or -1 otherwise.
def xa_air_h2l_pow2_exp(n) -> int:
    if ((not numberp(n)) or f64p(n) or (n <= 1)):
        return -1
    else:
        return xa_air_h2l_pow2_exp_loop(n, 0)

# Compute `2^k` iteratively for building power-of-two modulo bitmasks.
def xa_air_h2l_pow2_val_loop(k: int, acc):
    if (k <= 0):
        return acc
    else:
        return xa_air_h2l_pow2_val_loop(al_wrap((k - 1)), (acc * 2))

# Extract a tagged fixnum operand's 64-bit bit pattern (folded to `n * 8` when constant, or via `l.val.bits`).
def xa_air_h2l_fx_unbox(opnd, cnst, st):
    if (not (cnst is None)):
        return cons([sym("imm-i"), (tail(cnst) * 8)], st)
    else:
        r = xa_air_h2l_emit_fresh("i64", "l.val.bits", [opnd], st)
        return cons([sym("var"), head(r)], tail(r))

# Emit the minimal low-3-bit tag-zero check covering only operands not statically proven to be fixnums.
def xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, st):
    if (al_truthy(a_fix) and al_truthy(b_fix)):
        return cons(None, st)
    elif al_truthy(a_fix):
        andr = xa_air_h2l_emit_fresh("i64", "l.and", [wb_op, [sym("imm-i"), 7]], st)
        okr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0]], tail(andr))
        return cons(head(okr), tail(okr))
    elif al_truthy(b_fix):
        andr = xa_air_h2l_emit_fresh("i64", "l.and", [wa_op, [sym("imm-i"), 7]], st)
        okr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0]], tail(andr))
        return cons(head(okr), tail(okr))
    else:
        orr = xa_air_h2l_emit_fresh("i64", "l.or", [wa_op, wb_op], st)
        andr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(orr)], [sym("imm-i"), 7]], tail(orr))
        okr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0]], tail(andr))
        return cons(head(okr), tail(okr))

# Fixnum guard + op lowering for h.fx.*
# Unbox two `h.fx.*` operands and emit a branch to an `int` type-trap block if either operand lacks a
# static fixnum proof.
def xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st):
    src = xa_air_h2l_st_src(st)
    ar = xa_air_h2l_fx_unbox(a_op, a_const, st)
    wa_op = head(ar)
    br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar))
    wb_op = head(br)
    cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, tail(br))
    ok_v = head(cr)
    st1 = tail(cr)
    if (ok_v is None):
        return [wa_op, wb_op, st1]
    else:
        bro = xa_air_h2l_fresh_blk(st1)
        oblk = head(bro)
        brt = xa_air_h2l_ensure_type_trap_blk("int", src, tail(bro))
        tblk = head(brt)
        __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, oblk, None, tblk, None, src), tail(brt))
        __th_2 = xa_air_h2l_finish_local_trap_blk("int", tblk, src, __th_1)
        __th_3 = xa_air_h2l_open_blk(oblk, None, None, __th_2)
        return [wa_op, wb_op, __th_3]

# Map fixnum arithmetic/bitwise AIR-H opcodes whose tagged-word representations operate directly (`add`,
# `sub`, `and`, `or`, `xor`) to AIR-L ops.
def xa_air_h2l_fx_bin_l_op(op):
    if al_equal(op, "h.fx.add"):
        return "l.add"
    elif al_equal(op, "h.fx.sub"):
        return "l.sub"
    elif al_equal(op, "h.fx.and"):
        return "l.and"
    elif al_equal(op, "h.fx.or"):
        return "l.or"
    elif al_equal(op, "h.fx.xor"):
        return "l.xor"
    else:
        return None

# Map fixnum comparison AIR-H opcodes (`h.fx.eq`/`lt`/`le`/`gt`/`ge`) to signed AIR-L integer comparisons.
def xa_air_h2l_fx_cmp_l_op(op):
    if al_equal(op, "h.fx.eq"):
        return "l.eq"
    elif al_equal(op, "h.fx.lt"):
        return "l.lt"
    elif al_equal(op, "h.fx.le"):
        return "l.le"
    elif al_equal(op, "h.fx.gt"):
        return "l.gt"
    elif al_equal(op, "h.fx.ge"):
        return "l.ge"
    else:
        return None

# Emit strength-reduced floored division (`sar k` + mask `-8`) or modulo (`and (2^k - 1)*8`) on tagged
# fixnum words for power-of-two divisors.
def xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, k, dst_opt, attrs, st):
    rr = (
        (
            lambda sr:
                xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(sr)], [sym("imm-i"), -8]], tail(sr))
        )(xa_air_h2l_emit_fresh("i64", "l.sar", [wa_op, [sym("imm-i"), k]], st))
        if al_truthy(is_div)
        else (
            lambda mask:
                xa_air_h2l_emit_fresh("i64", "l.and", [wa_op, [sym("imm-i"), mask]], st)
        )(((xa_air_h2l_pow2_val_loop(k, 1) - 1) * 8))
    )
    fattrs = (attrs if al_truthy(xa_air_v_has_attr_p(attrs, "tag0")) else cons(["tag0", True], attrs))
    if (dst_opt is None):
        return xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[sym("var"), head(rr)]], fattrs, tail(rr))
    else:
        return xa_air_h2l_emit_dst(dst_opt, "val", "l.fix.word", [[sym("var"), head(rr)]], fattrs, tail(rr))

# Produce -1 when the truncated remainder must be adjusted for a variable divisor, else 0.
# A fixnum remainder cannot be INT64_MIN: xor/sub can select rem or -rem before testing its sign.
def xa_air_h2l_floor_adjust_mask(rem, bu_op, st):
    sign = xa_air_h2l_emit_fresh("i64", "l.sar", [bu_op, [sym("imm-i"), 63]], st)
    sop = [sym("var"), head(sign)]
    flip = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), rem], sop], tail(sign))
    dir = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(flip)], sop], tail(flip))
    return xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(dir)], [sym("imm-i"), 63]], tail(dir))

# Branch-free floor fix for a constant divisor d != 0: m = (d > 0 ? rem : -rem) >> 63 is -1 iff rem's sign opposes d
# (|rem| < |d|, no overflow); the floored result is q + m or rem + (m & d). Returns (i64-var . st).
def xa_air_h2l_floor_adjust_const(is_div, q, rem, d, st):
    tr = (
        cons(rem, st)
        if (d > 0)
        else xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("imm-i"), 0], [sym("var"), rem]], st)
    )
    mr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(tr)], [sym("imm-i"), 63]], tail(tr))
    if al_truthy(is_div):
        return xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), q], [sym("var"), head(mr)]], tail(mr))
    else:
        ar = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(mr)], [sym("imm-i"), d]], tail(mr))
        return xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), rem], [sym("var"), head(ar)]], tail(ar))

# Lower general fixnum floored division or modulo using signed `l.sdiv`/`l.srem` with branchless
# sign-mismatch floor adjustment.
def xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, dst_opt, attrs, st):
    aur = (
        cons([sym("imm-i"), tail(a_const)], st)
        if (not (a_const is None))
        else (
            lambda r:
                cons([sym("var"), head(r)], tail(r))
        )(xa_air_h2l_emit_fresh("i64", "l.sar", [wa_op, [sym("imm-i"), 3]], st))
    )
    au_op = head(aur)
    bur = (
        cons([sym("imm-i"), tail(b_const)], tail(aur))
        if (not (b_const is None))
        else (
            lambda r:
                cons([sym("var"), head(r)], tail(r))
        )(xa_air_h2l_emit_fresh("i64", "l.sar", [wb_op, [sym("imm-i"), 3]], tail(aur)))
    )
    bu_op = head(bur)
    qrr = (
        (
            lambda qr:
                (
                    lambda qv:
                        (
                            lambda pr:
                                (
                                    lambda rr:
                                        [qv, head(rr), tail(rr)]
                                )(xa_air_h2l_emit_fresh("i64", "l.sub", [au_op, [sym("var"), head(pr)]], tail(pr)))
                        )(xa_air_h2l_emit_fresh("i64", "l.mul", [[sym("var"), qv], bu_op], tail(qr)))
                )(head(qr))
        )(xa_air_h2l_emit_fresh("i64", "l.sdiv", [au_op, bu_op], tail(bur)))
        if al_truthy(is_div)
        else (
            lambda rr:
                [None, head(rr), tail(rr)]
        )(xa_air_h2l_emit_fresh("i64", "l.srem", [au_op, bu_op], tail(bur)))
    )
    q = nth(0, qrr)
    rem = nth(1, qrr)
    selr = (
        xa_air_h2l_floor_adjust_const(is_div, q, rem, tail(b_const), nth(2, qrr))
        if ((not (b_const is None)) and (not al_num_eq(tail(b_const), 0)))
        else (
            lambda mr:
                (
                    lambda mask:
                        (
                            xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), q], mask], tail(mr))
                            if al_truthy(is_div)
                            else (
                                lambda ar:
                                    xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), rem], [sym("var"), head(ar)]], tail(ar))
                            )(xa_air_h2l_emit_fresh("i64", "l.and", [mask, bu_op], tail(mr)))
                        )
                )([sym("var"), head(mr)])
        )(xa_air_h2l_floor_adjust_mask(rem, bu_op, nth(2, qrr)))
    )
    shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(selr)], [sym("imm-i"), 3]], tail(selr))
    fattrs = (attrs if al_truthy(xa_air_v_has_attr_p(attrs, "tag0")) else cons(["tag0", True], attrs))
    if (dst_opt is None):
        return xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[sym("var"), head(shr)]], fattrs, tail(shr))
    else:
        return xa_air_h2l_emit_dst(dst_opt, "val", "l.fix.word", [[sym("var"), head(shr)]], fattrs, tail(shr))

# Lower `h.fx.div`/`h.fx.mod` with a zero-divisor `div0` trap check (skipped for non-zero constants) and
# power-of-two fast path.
def xa_air_h2l_emit_fx_divmod(is_div, wa_op, wb_op, a_const, b_const, dst, attrs, st):
    src = xa_air_h2l_st_src(st)
    nb = (None if (b_const is None) else tail(b_const))
    p2k = (-1 if (nb is None) else xa_air_h2l_pow2_exp(nb))
    is_pow2_fast = ((is_div if al_truthy(is_div) else al_bool((p2k <= 28))) if (p2k >= 1) else None)
    st_body = (
        st
        if ((not (nb is None)) and (not al_num_eq(nb, 0)))
        else (
            lambda nzr:
                (
                    lambda brd:
                        (
                            lambda dblk:
                                (
                                    lambda br0:
                                        (
                                            lambda zblk:
                                                (
                                                    lambda __th_1:
                                                        (
                                                            lambda __th_2:
                                                                xa_air_h2l_open_blk(dblk, None, None, __th_2)
                                                        )(xa_air_h2l_emit_trap_blk(zblk, "div0", src, __th_1))
                                                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nzr), dblk, None, zblk, None, src), tail(br0)))
                                        )(head(br0))
                                )(xa_air_h2l_fresh_blk(tail(brd)))
                        )(head(brd))
                )(xa_air_h2l_fresh_blk(tail(nzr)))
        )(xa_air_h2l_emit_fresh("b1", "l.ne", [wb_op, [sym("imm-i"), 0]], st))
    )
    if al_truthy(is_pow2_fast):
        return xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, dst, attrs, st_body)
    else:
        return xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, dst, attrs, st_body)

# Split a positive integer into `(s . q)` with `n = 2^s * q` and `q` odd.
def xa_air_h2l_odd_split(n, s: int):
    if al_num_eq((n % 2), 0):
        return xa_air_h2l_odd_split(al_div(n, 2), al_wrap((s + 1)))
    else:
        return cons(s, n)

# One Newton step `x * (2 - q*x) mod 2^64` per call (operands kept non-negative), doubling the correct low
# bits of the inverse of odd `q`; the seed `q` is right to 3 bits, so 5 steps reach 64.
def xa_air_h2l_u64_inv_loop(q, x, k: int):
    if (k <= 0):
        return x
    else:
        w = 18446744073709551616
        qx = ((q * x) % w)
        f = (((w + 2) - qx) % w)
        return xa_air_h2l_u64_inv_loop(q, ((x * f) % w), al_wrap((k - 1)))

# The inverse of odd `q` modulo 2^64, in signed i64 form for an `imm-i` operand.
def xa_air_h2l_u64_inv(q):
    x = xa_air_h2l_u64_inv_loop(q, q, 5)
    if (x >= 9223372036854775808):
        return (x - 18446744073709551616)
    else:
        return x

# `(x . d)` when operand `m` (unsubstituted, so it still names the dividend's `h.fx.mod`) is the result of
# `(h.fx.mod x C)` for a variable dividend `x` (after substitution) and a constant C whose |C| = d has an odd
# factor of at least 3 (powers of two keep their cheaper mask lowering), else nil.
def xa_air_h2l_fxmod_def(m_orig, m_op, valtbl, blocks, subst):
    if ((not al_eq(xa_air_v_op_tag(m_orig), sym("var"))) or (not al_equal(m_orig, m_op))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(m_orig), valtbl)
        if ((ve is None) or
            (not al_equal(str(nth(5, ve)), "h.fx.mod")) or
            (nth(3, ve) < 0) or
            (nth(4, ve) < 0)):
            return None
        else:
            iargs = xa_air_inst_args(xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve)))
            if (not (pairp(iargs) and pairp(tail(iargs)))):
                return None
            else:
                c = xa_air_h2l_const_fixnum(head(tail(iargs)), valtbl, blocks)
                cv = (0 if (c is None) else tail(c))
                d = ((0 - cv) if (cv < 0) else cv)
                x = head(xa_air_h2l_subst_ops([head(iargs)], subst))
                if ((d > 2) and al_eq(xa_air_v_op_tag(x), sym("var")) and (tail(xa_air_h2l_odd_split(d, 0)) > 1)):
                    return cons(x, d)
                else:
                    return None

# `(x . d)` when an `h.fx.eq` compares a qualifying `(h.fx.mod x C)` result (xa-air-h2l-fxmod-def) with the
# constant 0, on either side, else nil.
def xa_air_h2l_fx_eq0_mod(orig_args, args, a_const, b_const, valtbl, blocks, subst):
    if (not (pairp(args) and pairp(tail(args)) and pairp(orig_args) and pairp(tail(orig_args)))):
        return None
    elif ((not (b_const is None)) and al_num_eq(tail(b_const), 0) and (a_const is None)):
        return xa_air_h2l_fxmod_def(head(orig_args), head(args), valtbl, blocks, subst)
    elif ((not (a_const is None)) and al_num_eq(tail(a_const), 0) and (b_const is None)):
        return xa_air_h2l_fxmod_def(head(tail(orig_args)), head(tail(args)), valtbl, blocks, subst)
    else:
        return None

# Lower `(fx= (fxmod x C) 0)` to a multiply divisibility test on the dividend (the `h.fx.mod`, which dominates the
# compare, already checked x's fixnum tag; its value goes dead when the compare was its only use). With |C| = d =
# 2^s * q, q odd: x' = x + K*d (K*d = ceil(2^60/d)*d) is a non-negative u64 below 2^62 and d | x iff d | x', and
# d | x' iff rotr64(x' * q^-1 mod 2^64, s) <=u floor((2^64 - 1) / d).
def xa_air_h2l_emit_fx_divisible(x, d, dst, st):
    sq = xa_air_h2l_odd_split(d, 0)
    s = head(sq)
    kd = (al_div((1152921504606846975 + d), d) * d)
    xb = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x], st)
    xu = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(xb)], [sym("imm-i"), 3]], tail(xb))
    xp = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), head(xu)], [sym("imm-i"), kd]], tail(xu))
    pr = xa_air_h2l_emit_fresh("i64", "l.mul", [[sym("var"), head(xp)], [sym("imm-i"), xa_air_h2l_u64_inv(tail(sq))]], tail(xp))
    rr = (
        pr
        if al_num_eq(s, 0)
        else (
            lambda lo:
                (
                    lambda hi:
                        xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(lo)], [sym("var"), head(hi)]], tail(hi))
                )(xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(pr)], [sym("imm-i"), al_wrap((64 - s))]], tail(lo)))
        )(xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(pr)], [sym("imm-i"), s]], tail(pr)))
    )
    return xa_air_h2l_emit_dst(dst, "b1", "l.ule", [[sym("var"), head(rr)], [sym("imm-i"), al_div(18446744073709551615, d)]], None, tail(rr))

# Lower any `h.fx.*` arithmetic, bitwise, shift, comparison, or divmod instruction into guarded AIR-L
# integer operations. A product of two variables untags the operand without a visible tag witness
# (xa-air-h2l-mul-untag-b-p), so its tagged factor is the checked or by-construction one.
def xa_air_h2l_emit_fx(op, a_op, b_op, dst, attrs, a_fix, b_fix, a_const, b_const, st):
    gr = xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st)
    wa_op = nth(0, gr)
    wb_op = nth(1, gr)
    st1 = nth(2, gr)
    binop = xa_air_h2l_fx_bin_l_op(op)
    cmpop = xa_air_h2l_fx_cmp_l_op(op)
    t0_attrs = (attrs if al_truthy(xa_air_v_has_attr_p(attrs, "tag0")) else cons(["tag0", True], attrs))
    if (not (binop is None)):
        rr = xa_air_h2l_emit_fresh("i64", binop, [wa_op, wb_op], st1)
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0_attrs, tail(rr))
    elif (not (cmpop is None)):
        return xa_air_h2l_emit_dst(dst, "b1", cmpop, [wa_op, wb_op], attrs, st1)
    elif al_equal(op, "h.fx.mul"):
        rr = ((
            lambda sr:
                xa_air_h2l_emit_fresh("i64", "l.mul", [[sym("imm-i"), (tail(a_const) * 8)], [sym("var"), head(sr)]], tail(sr))
        )(xa_air_h2l_emit_fresh("i64", "l.sar", [wb_op, [sym("imm-i"), 3]], st1)) if ((not (a_const is None)) and al_truthy(xa_air_h2l_mul_untag_p(wb_op, tail(a_const), b_fix))) else (xa_air_h2l_emit_fresh("i64", "l.mul", [[sym("imm-i"), tail(a_const)], wb_op], st1) if (not (a_const is None)) else ((
            lambda sr:
                xa_air_h2l_emit_fresh("i64", "l.mul", [[sym("var"), head(sr)], [sym("imm-i"), (tail(b_const) * 8)]], tail(sr))
        )(xa_air_h2l_emit_fresh("i64", "l.sar", [wa_op, [sym("imm-i"), 3]], st1)) if ((not (b_const is None)) and al_truthy(xa_air_h2l_mul_untag_p(wa_op, tail(b_const), a_fix))) else (xa_air_h2l_emit_fresh("i64", "l.mul", [wa_op, [sym("imm-i"), tail(b_const)]], st1) if (not (b_const is None)) else (
            lambda sw:
                (
                    lambda ur:
                        xa_air_h2l_emit_fresh("i64", "l.mul", [[sym("var"), head(ur)], (wa_op if al_truthy(sw) else wb_op)], tail(ur))
                )(xa_air_h2l_emit_fresh("i64", "l.sar", [(wb_op if al_truthy(sw) else wa_op), [sym("imm-i"), 3]], st1))
        )(xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st1))))))
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0_attrs, tail(rr))
    elif al_equal(op, "h.fx.shl"):
        sr = (
            cons([sym("imm-i"), tail(b_const)], st1)
            if (not (b_const is None))
            else (
                lambda r:
                    cons([sym("var"), head(r)], tail(r))
            )(xa_air_h2l_emit_fresh("i64", "l.sar", [wb_op, [sym("imm-i"), 3]], st1))
        )
        rr = xa_air_h2l_emit_fresh("i64", "l.shl", [wa_op, head(sr)], tail(sr))
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0_attrs, tail(rr))
    elif al_equal(op, "h.fx.shr"):
        aur = (
            cons([sym("imm-i"), tail(a_const)], st1)
            if (not (a_const is None))
            else (
                lambda r:
                    cons([sym("var"), head(r)], tail(r))
            )(xa_air_h2l_emit_fresh("i64", "l.sar", [wa_op, [sym("imm-i"), 3]], st1))
        )
        sr = (
            cons([sym("imm-i"), tail(b_const)], tail(aur))
            if (not (b_const is None))
            else (
                lambda r:
                    cons([sym("var"), head(r)], tail(r))
            )(xa_air_h2l_emit_fresh("i64", "l.sar", [wb_op, [sym("imm-i"), 3]], tail(aur)))
        )
        rur = xa_air_h2l_emit_fresh("i64", "l.sar", [head(aur), head(sr)], tail(sr))
        rr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(rur)], [sym("imm-i"), 3]], tail(rur))
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(rr)]], t0_attrs, tail(rr))
    else:
        return xa_air_h2l_emit_fx_divmod(al_equal(op, "h.fx.div"), wa_op, wb_op, a_const, b_const, dst, attrs, st1)

# Generic arithmetic (h.add / h.sub / h.mul) and comparisons (h.lt / h.le / h.gt / h.ge / h.num.eq)
# Map generic `h.add`/`h.sub`/`h.mul` to `(overflow-l-op runtime-fallback is-mul)` descriptors.
def xa_air_h2l_gen_arith_info(op):
    if al_equal(op, "h.add"):
        return ["l.add.ovf", "rt_add2", None]
    elif al_equal(op, "h.sub"):
        return ["l.sub.ovf", "rt_sub2", None]
    elif al_equal(op, "h.mul"):
        return ["l.mul.ovf", "rt_mul2", True]
    else:
        return None

# Like xa-air-h2l-gen-arith-info, but a later step of a direct n-ary fold (`(attr vfold t)`) falls back to the
# rt_*2_fold routine, which raises the f64-fold diagnostic when the accumulator is f64 and the operand is not.
def xa_air_h2l_gen_arith_info_attrs(op, attrs):
    if (not al_truthy(xa_air_v_has_attr_p(attrs, "vfold"))):
        return xa_air_h2l_gen_arith_info(op)
    elif al_equal(op, "h.add"):
        return ["l.add.ovf", "rt_add2_fold", None]
    elif al_equal(op, "h.sub"):
        return ["l.sub.ovf", "rt_sub2_fold", None]
    elif al_equal(op, "h.mul"):
        return ["l.mul.ovf", "rt_mul2_fold", True]
    else:
        return None

# Map generic numeric comparisons (`h.lt`/`le`/`gt`/`ge`/`h.num.eq`) to `(l-cmp-op runtime-fallback)` descriptors.
def xa_air_h2l_gen_cmp_info(op):
    if al_equal(op, "h.lt"):
        return ["l.lt", "rt_b_lt"]
    elif al_equal(op, "h.le"):
        return ["l.le", "rt_b_le"]
    elif al_equal(op, "h.gt"):
        return ["l.gt", "rt_b_gt"]
    elif al_equal(op, "h.ge"):
        return ["l.ge", "rt_b_ge"]
    elif al_equal(op, "h.num.eq"):
        return ["l.eq", "rt_b_num_eq"]
    else:
        return None

# True when a generic `h.mul` fast path by fixnum constant `c` must untag its variable operand `w-op` first. The
# tagged word times the untagged `c` is tag-correct only for a proven fixnum, and a fact-trusted operand (`trusted`:
# no tag check was emitted, as for a typed call result or a closed-world `def-` parameter) carries no proof that
# alien-ir-verify can see, so its product would be raw (R1) whenever it stays live across a GC call.
def xa_air_h2l_mul_untag_p(w_op, c, trusted):
    return (
        (al_eq(head(w_op), sym("var")) and al_bool((not al_num_eq((c % 8), 0))))
        if al_truthy(trusted)
        else None
    )

# Emit the fixnum fast-path overflow-checked arithmetic op (`l.add/sub/mul.ovf`) branching to the slow
# path on signed overflow. A constant multiplier against a fact-trusted operand (xa-air-h2l-mul-untag-p) multiplies
# `(w >> 3)` by the tagged constant `8c` like the variable-multiplier path: the same product and overflow flag for
# every fixnum `w`, with the low 3 bits zero whatever `w` holds, so the result is a fixnum word by construction.
def xa_air_h2l_emit_gen_arith_body(ovf_op, is_mul, wa_op, wb_op, a_const, b_const, trusted, oblk, sblk, src, st):
    lr = ([wa_op, wb_op, st] if (not al_truthy(is_mul)) else ((
        lambda sr:
            [[sym("imm-i"), (tail(a_const) * 8)], [sym("var"), head(sr)], tail(sr)]
    )(xa_air_h2l_emit_fresh("i64", "l.sar", [wb_op, [sym("imm-i"), 3]], st)) if ((not (a_const is None)) and al_truthy(xa_air_h2l_mul_untag_p(wb_op, tail(a_const), trusted))) else ([[sym("imm-i"), tail(a_const)], wb_op, st] if (not (a_const is None)) else ((
        lambda sr:
            [[sym("var"), head(sr)], [sym("imm-i"), (tail(b_const) * 8)], tail(sr)]
    )(xa_air_h2l_emit_fresh("i64", "l.sar", [wa_op, [sym("imm-i"), 3]], st)) if ((not (b_const is None)) and al_truthy(xa_air_h2l_mul_untag_p(wa_op, tail(b_const), trusted))) else ([wa_op, [sym("imm-i"), tail(b_const)], st] if (not (b_const is None)) else (
        lambda sr:
            [[sym("var"), head(sr)], wb_op, tail(sr)]
    )(xa_air_h2l_emit_fresh("i64", "l.sar", [wa_op, [sym("imm-i"), 3]], st)))))))
    lhs = nth(0, lr)
    rhs = nth(1, lr)
    st1 = nth(2, lr)
    rwr = xa_air_h2l_fresh_val(st1)
    rw = head(rwr)
    ovfr = xa_air_h2l_fresh_val(tail(rwr))
    ovf = head(ovfr)
    __th_1 = xa_air_h2l_emit([[rw, "i64"], [ovf, "b1"]], ovf_op, [lhs, rhs], None, tail(ovfr))
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ovf, sblk, None, oblk, None, src), __th_1)
    return cons(rw, __th_2)

# Lower generic `h.add`/`h.sub`/`h.mul` into an inline fixnum fast path with overflow check and cold
# runtime fallback (`rt_add2`/`sub2`/`mul2`). A product of two variables passes its operands swapped when only the
# first has a visible tag witness (xa-air-h2l-mul-untag-b-p), so the body untags the other one.
def xa_air_h2l_emit_gen_arith(info, a_op, b_op, dst, a_fix, b_fix, a_const, b_const, st):
    ovf_op = nth(0, info)
    rt_lbl = nth(1, info)
    is_mul = nth(2, info)
    src = xa_air_h2l_st_src(st)
    ar = xa_air_h2l_fx_unbox(a_op, a_const, st)
    wa_op = head(ar)
    br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar))
    wb_op = head(br)
    cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, tail(br))
    ok_v = head(cr)
    st1 = tail(cr)
    bro = xa_air_h2l_fresh_blk(st1)
    oblk = head(bro)
    brs = xa_air_h2l_fresh_blk(tail(bro))
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    st2 = (
        tail(brj)
        if (ok_v is None)
        else (
            lambda brf:
                (
                    lambda fblk:
                        (
                            lambda s0:
                                xa_air_h2l_open_blk(fblk, None, None, s0)
                        )(xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, fblk, None, sblk, None, src), tail(brf)))
                )(head(brf))
        )(xa_air_h2l_fresh_blk(tail(brj)))
    )
    sw = (
        (
            (xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st2) if (b_const is None) else None)
            if (a_const is None)
            else None
        )
        if al_truthy(is_mul)
        else None
    )
    bdr = xa_air_h2l_emit_gen_arith_body(ovf_op, is_mul, (wb_op if al_truthy(sw) else wa_op), (wa_op if al_truthy(sw) else wb_op), a_const, b_const, al_bool((ok_v is None)), oblk, sblk, src, st2)
    rw = head(bdr)
    st5 = tail(bdr)
    st6 = xa_air_h2l_open_blk(oblk, None, None, st5)
    fvr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[sym("var"), rw]], [["tag0", True]], st6)
    st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fvr)], src), tail(fvr))
    st8 = xa_air_h2l_open_blk(sblk, None, ["cold"], st7)
    svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rt_lbl], a_op, b_op], st8)
    st9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st9)

# Lower generic numeric comparisons into an inline fixnum comparison fast path with cold runtime
# fallback for bignums/f64.
def xa_air_h2l_emit_gen_cmp(info, a_op, b_op, dst, a_fix, b_fix, a_const, b_const, st):
    lcmp = nth(0, info)
    rt_lbl = nth(1, info)
    src = xa_air_h2l_st_src(st)
    ar = xa_air_h2l_fx_unbox(a_op, a_const, st)
    wa_op = head(ar)
    br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar))
    wb_op = head(br)
    cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, tail(br))
    ok_v = head(cr)
    st1 = tail(cr)
    if (ok_v is None):
        return xa_air_h2l_emit_dst(dst, "b1", lcmp, [wa_op, wb_op], None, st1)
    else:
        brf = xa_air_h2l_fresh_blk(st1)
        fblk = head(brf)
        brs = xa_air_h2l_fresh_blk(tail(brf))
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, fblk, None, sblk, None, src), tail(brj))
        st3 = xa_air_h2l_open_blk(fblk, None, None, st2)
        fcr = xa_air_h2l_emit_fresh("b1", lcmp, [wa_op, wb_op], st3)
        st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fcr)], src), tail(fcr))
        st5 = xa_air_h2l_open_blk(sblk, None, ["cold"], st4)
        srr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rt_lbl], a_op, b_op], st5)
        swr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(srr)]], tail(srr))
        scr = xa_air_h2l_emit_fresh("b1", "l.ne", [[sym("var"), head(swr)], [sym("imm-i"), 7]], tail(swr))
        st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(scr)], src), tail(scr))
        return xa_air_h2l_open_blk(jblk, [[dst, "b1", None]], None, st6)

# Emit the chained fast-path guards (fixnum tags, non-zero divisor, and `INT_MIN / -1` overflow) routing
# edge cases to the runtime fallback.
def xa_air_h2l_emit_gen_divmod_guards(wa_op, wb_op, a_fix, b_fix, a_const, nb, need_tag, need_nz, need_ovf, fblk, sblk, src, st):
    st1 = (
        st
        if (not al_truthy(need_tag))
        else (
            lambda cr:
                (
                    lambda ok_v:
                        (
                            (
                                lambda br:
                                    (
                                        lambda nxblk:
                                            (
                                                lambda s0:
                                                    xa_air_h2l_open_blk(nxblk, None, None, s0)
                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, nxblk, None, sblk, None, src), tail(br)))
                                    )(head(br))
                            )(xa_air_h2l_fresh_blk(tail(cr)))
                            if (al_truthy(need_nz) or al_truthy(need_ovf))
                            else xa_air_h2l_close_blk(xa_air_h2l_br_term(ok_v, fblk, None, sblk, None, src), tail(cr))
                        )
                )(head(cr))
        )(xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, st))
    )
    st2 = (
        st1
        if (not al_truthy(need_nz))
        else (
            lambda nzr:
                (
                    (
                        lambda br:
                            (
                                lambda ovblk:
                                    (
                                        lambda s0:
                                            xa_air_h2l_open_blk(ovblk, None, None, s0)
                                    )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nzr), ovblk, None, sblk, None, src), tail(br)))
                            )(head(br))
                    )(xa_air_h2l_fresh_blk(tail(nzr)))
                    if al_truthy(need_ovf)
                    else xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nzr), fblk, None, sblk, None, src), tail(nzr))
                )
        )(xa_air_h2l_emit_fresh("b1", "l.ne", [wb_op, [sym("imm-i"), 0]], st1))
    )
    if (not al_truthy(need_ovf)):
        return st2
    elif ((not (nb is None)) and al_num_eq(nb, -1)):
        nminr = xa_air_h2l_emit_fresh("b1", "l.ne", [wa_op, [sym("imm-i"), -9223372036854775808]], st2)
        return xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nminr), fblk, None, sblk, None, src), tail(nminr))
    else:
        ism1r = xa_air_h2l_emit_fresh("b1", "l.eq", [wb_op, [sym("imm-i"), -8]], st2)
        brm = xa_air_h2l_fresh_blk(tail(ism1r))
        m1blk = head(brm)
        s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ism1r), m1blk, None, fblk, None, src), tail(brm))
        s1 = xa_air_h2l_open_blk(m1blk, None, ["cold"], s0)
        nminr = xa_air_h2l_emit_fresh("b1", "l.ne", [wa_op, [sym("imm-i"), -9223372036854775808]], s1)
        return xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nminr), fblk, None, sblk, None, src), tail(nminr))

# Lower generic `h.div`/`h.mod` using power-of-two or floored fixnum fast paths with cold
# `rt_div2`/`rt_mod2` fallback for bignums, zero, or overflow.
def xa_air_h2l_emit_gen_divmod(is_div, a_op, b_op, dst, a_fix, b_fix, a_const, b_const, st):
    src = xa_air_h2l_st_src(st)
    rt_lbl = ("rt_div2" if al_truthy(is_div) else "rt_mod2")
    nb = (None if (b_const is None) else tail(b_const))
    p2k = (-1 if (nb is None) else xa_air_h2l_pow2_exp(nb))
    is_pow2_fast = ((is_div if al_truthy(is_div) else al_bool((p2k <= 28))) if (p2k >= 1) else None)
    if ((not (nb is None)) and al_num_eq(nb, 0)):
        return xa_air_h2l_emit_dst(dst, "val", "call.rt", [[sym("imm-sym"), rt_lbl], a_op, b_op], None, st)
    elif al_truthy(is_pow2_fast):
        ar = xa_air_h2l_fx_unbox(a_op, a_const, st)
        wa_op = head(ar)
        st1 = tail(ar)
        if al_truthy(a_fix):
            return xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, dst, None, st1)
        else:
            andr = xa_air_h2l_emit_fresh("i64", "l.and", [wa_op, [sym("imm-i"), 7]], st1)
            fxr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(andr)], [sym("imm-i"), 0]], tail(andr))
            brf = xa_air_h2l_fresh_blk(tail(fxr))
            fblk = head(brf)
            brs = xa_air_h2l_fresh_blk(tail(brf))
            sblk = head(brs)
            brj = xa_air_h2l_fresh_blk(tail(brs))
            jblk = head(brj)
            st2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(fxr), fblk, None, sblk, None, src), tail(brj))
            st3 = xa_air_h2l_open_blk(fblk, None, None, st2)
            rr = xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, None, None, st3)
            st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(rr)], src), tail(rr))
            st5 = xa_air_h2l_open_blk(sblk, None, ["cold"], st4)
            svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rt_lbl], a_op, b_op], st5)
            st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
            return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st6)
    else:
        ar = xa_air_h2l_fx_unbox(a_op, a_const, st)
        wa_op = head(ar)
        br = xa_air_h2l_fx_unbox(b_op, b_const, tail(ar))
        wb_op = head(br)
        st1 = tail(br)
        need_tag = al_bool((not (al_truthy(a_fix) and al_truthy(b_fix))))
        need_nz = al_bool((nb is None))
        need_ovf = (
            (al_bool((nb is None)) or al_bool(al_num_eq(nb, -1))) and
            (al_bool((a_const is None)) or al_bool(al_num_eq(tail(a_const), -1152921504606846976)))
        )
        if ((not al_truthy(need_tag)) and (not al_truthy(need_nz)) and (not al_truthy(need_ovf))):
            return xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, dst, None, st1)
        else:
            brf = xa_air_h2l_fresh_blk(st1)
            fblk = head(brf)
            brs = xa_air_h2l_fresh_blk(tail(brf))
            sblk = head(brs)
            brj = xa_air_h2l_fresh_blk(tail(brs))
            jblk = head(brj)
            st2 = xa_air_h2l_emit_gen_divmod_guards(wa_op, wb_op, a_fix, b_fix, a_const, nb, need_tag, need_nz, need_ovf, fblk, sblk, src, tail(brj))
            st3 = xa_air_h2l_open_blk(fblk, None, None, st2)
            rr = xa_air_h2l_emit_floored_divmod_body(is_div, wa_op, wb_op, a_const, b_const, None, None, st3)
            st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(rr)], src), tail(rr))
            st5 = xa_air_h2l_open_blk(sblk, None, ["cold"], st4)
            svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rt_lbl], a_op, b_op], st5)
            st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
            return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st6)

# True when terminator `tm` is a B3 cold-sink terminator (`trap`, `unreachable`, or audited `tailcall.rt`).
def xa_air_h2l_b3_sink_term_p(tm):
    top = str(xa_air_term_op(tm))
    targs = xa_air_term_args(tm)
    if (al_equal(top, "trap") or al_equal(top, "unreachable")):
        return True
    elif (al_equal(top, "tailcall.rt") and
        pairp(targs) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
        return xa_air_dual_b3_sink_p(str(xa_air_v_op_arg1(head(targs))))
    else:
        return None

# Emit AIR-L `call.rt rt_f64_box` immediately before each audited B3 sink operand whose var is mapped in `f64map`.
def xa_air_h2l_b3_box_args_l(args, f64map, st, pre, acc):
    if (args is None):
        return [pre, reverse(acc), st]
    else:
        op = head(args)
        if (al_eq(xa_air_v_op_tag(op), sym("var")) and (xa_air_v_op_arg1(op) in f64map)):
            rawv = f64map.get(xa_air_v_op_arg1(op))
            fr = xa_air_h2l_fresh_val(st)
            bnm = head(fr)
            bins = xa_air_mk_inst(
                [[bnm, "val"]],
                "call.rt",
                [[sym("imm-sym"), "rt_f64_box"], [sym("var"), rawv]],
                None,
                None,
                None
            )
            return xa_air_h2l_b3_box_args_l(tail(args), f64map, tail(fr), cons(bins, pre), cons([sym("var"), bnm], acc))
        else:
            return xa_air_h2l_b3_box_args_l(tail(args), f64map, st, pre, cons(op, acc))

# Rewrite an AIR-L instruction list `insts` in a cold B3 sink block, placing `rt_f64_box` directly before audited sinks.
def xa_air_h2l_b3_rw_insts_l(insts, f64map, st, acc):
    if (insts is None):
        return cons(reverse(acc), st)
    else:
        ins = head(insts)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        is_sink = (
            (
                (
                    xa_air_dual_b3_sink_p(str(xa_air_v_op_arg1(head(args))))
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
        if (not al_truthy(is_sink)):
            return xa_air_h2l_b3_rw_insts_l(tail(insts), f64map, st, cons(ins, acc))
        else:
            br = xa_air_h2l_b3_box_args_l(tail(args), f64map, st, None, None)
            nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                cons(head(args), nth(1, br)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            acc1 = (acc if (nth(0, br) is None) else xa_append_fast(nth(0, br), acc))
            return xa_air_h2l_b3_rw_insts_l(tail(insts), f64map, nth(2, br), cons(nins, acc1))

# Materialize AIR-L `rt_f64_box` directly before audited B3 sink instructions/terminators in a cold block.
def xa_air_h2l_b3_box_at_sink_l(insts, tm, f64map, st):
    ir = xa_air_h2l_b3_rw_insts_l(insts, f64map, st, None)
    top = str(xa_air_term_op(tm))
    targs = xa_air_term_args(tm)
    is_tsink = al_or(
        (
            (
                (
                    xa_air_dual_b3_sink_p(str(xa_air_v_op_arg1(head(targs))))
                    if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))
                    else None
                )
                if pairp(targs)
                else None
            )
            if al_equal(top, "tailcall.rt")
            else None
        ),
        lambda: (al_equal(top, "trap") and (pairp(targs) and pairp(tail(targs))))
    )
    if (not al_truthy(is_tsink)):
        return [head(ir), tm, tail(ir)]
    else:
        br = xa_air_h2l_b3_box_args_l(tail(targs), f64map, tail(ir), None, None)
        ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            cons(head(targs), nth(1, br)),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
        ninsts = (head(ir) if (nth(0, br) is None) else xa_append_fast(head(ir), reverse(nth(0, br))))
        return [ninsts, ntm, nth(2, br)]

# True when block `blk` is a cold block ending in `trap`, `unreachable`, or a `tailcall.rt` to an audited B3 sink.
def xa_air_h2l_b3_sink_blk_p(blk):
    return (
        xa_air_h2l_b3_sink_term_p(xa_air_blk_term(blk))
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))
        else None
    )

# Emit `h.f64.box` immediately before each audited B3 sink operand in `args` whose var is in `f64-set`.
def xa_air_h2l_b3_box_args(args, f64_set, uid, pre, acc):
    if (args is None):
        return [pre, reverse(acc), uid]
    else:
        op = head(args)
        if (al_eq(xa_air_v_op_tag(op), sym("var")) and (xa_air_v_op_arg1(op) in f64_set)):
            bnm = ("__b3_box_" + str(uid))
            bins = xa_air_mk_inst([[bnm, "val"]], "h.f64.box", [op], None, None, None)
            return xa_air_h2l_b3_box_args(tail(args), f64_set, al_wrap((uid + 1)), cons(bins, pre), cons([sym("var"), bnm], acc))
        else:
            return xa_air_h2l_b3_box_args(tail(args), f64_set, uid, pre, cons(op, acc))

# Rewrite instructions of cold sink block `insts` to materialize `h.f64.box` directly before audited `call.rt` sinks.
def xa_air_h2l_b3_rw_insts(insts, i, n, f64_set, uid, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), uid)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        is_sink = (
            (
                (
                    xa_air_dual_b3_sink_p(str(xa_air_v_op_arg1(head(args))))
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
        if (not al_truthy(is_sink)):
            return xa_air_h2l_b3_rw_insts(insts, al_wrap((i + 1)), n, f64_set, uid, cons(ins, acc))
        else:
            br = xa_air_h2l_b3_box_args(tail(args), f64_set, uid, None, None)
            nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                cons(head(args), nth(1, br)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            acc1 = (acc if (nth(0, br) is None) else xa_append_fast(nth(0, br), acc))
            return xa_air_h2l_b3_rw_insts(insts, al_wrap((i + 1)), n, f64_set, nth(2, br), cons(nins, acc1))

# Materialize `h.f64.box` immediately before each audited B3 sink use in cold block `blk` (never lifted to block entry).
def xa_air_h2l_b3_box_at_sink(blk, f64_set):
    if (not al_truthy(xa_air_h2l_b3_sink_blk_p(blk))):
        return blk
    else:
        insts = xa_air_blk_insts(blk)
        ir = xa_air_h2l_b3_rw_insts(insts, 0, al_len(insts), f64_set, 0, None)
        tm = xa_air_blk_term(blk)
        top = str(xa_air_term_op(tm))
        targs = xa_air_term_args(tm)
        is_tsink = (
            (
                (
                    xa_air_dual_b3_sink_p(str(xa_air_v_op_arg1(head(targs))))
                    if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))
                    else None
                )
                if pairp(targs)
                else None
            )
            if al_equal(top, "tailcall.rt")
            else None
        )
        if (not al_truthy(is_tsink)):
            return xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ir),
                tm,
                xa_air_blk_attrs(blk)
            )
        else:
            br = xa_air_h2l_b3_box_args(tail(targs), f64_set, tail(ir), None, None)
            ntm = xa_air_mk_term(
                xa_air_term_op(tm),
                cons(head(targs), nth(1, br)),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            ninsts = (
                head(ir)
                if (nth(0, br) is None)
                else xa_air_list_to_vec(xa_append_fast(xa_air_w13b_vec_to_list(head(ir), 0, al_len(head(ir)), None), reverse(nth(0, br))))
            )
            return xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                ntm,
                xa_air_blk_attrs(blk)
            )

# True when `l.load` instruction `d` reads root `r` at an immediate offset.
def xa_air_wproof_load_of_p(fi, d, r):
    as_ = xa_air_inst_args(d)
    return (
        al_equal(str(xa_air_inst_op(d)), "l.load") and
        (
            al_bool(al_num_eq(xa_list_len(as_), 3)) and
            (
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                al_equal(xa_air_h2l_vs_root(nth(1, as_), fi[3]), r)
            )
        )
    )

# Atoms on root `r` that dominating guard success edges establish at the site before instruction `i` of block `b`:
# walking `b`'s dominator chain, every block entered only through the true edge of a guard whose witness origins
# reach the site kill-free.
def xa_air_wproof_guard_atoms(fi, lvl, r, c, b, i, steps, acc):
    if ((not numberp(c)) or (c < 0) or (steps <= 0)):
        return acc
    else:
        ps = fi[5].get(c)
        p = (head(ps) if (pairp(ps) and (tail(ps) is None)) else -1)
        term = (None if (p < 0) else xa_air_blk_term(al_vec_ref(fi[1], p)))
        targs = (None if (term is None) else xa_air_term_args(term))
        tr = (
            xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], c)))
            if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
            else None
        )
        as_ = (xa_air_wproof_cond_atoms(fi, nth(0, targs), r, True) if al_eq(tr, True) else None)
        ok = (xa_air_wproof_ops_kf_p(fi, lvl, [nth(0, targs)], b, i) if pairp(as_) else None)
        d = fi[7].get(c)
        return xa_air_wproof_guard_atoms(fi, lvl, r, (-1 if (al_num_eq(c, 0) or (d is None) or al_num_eq(d, c)) else d), b, i, al_wrap((steps - 1)), (xa_air_wproof_atoms_union(acc, as_) if al_truthy(ok) else acc))

# Facts `acc` plus, for each argument root of `roots` (position `j` on), its raw `shape` atom set: the W1 atoms of a
# constructor that reaches the site kill-free and the W2 guard atoms, kept when they name a struct symbol.
def xa_air_wproof_shape_raw(fi, roots, lvl, b, i, j, acc):
    if (roots is None):
        return acc
    else:
        r = head(roots)
        oa = (xa_air_wproof_obj_atoms(fi, r) if stringp(r) else None)
        w1 = (
            oa
            if (pairp(oa) and al_truthy(xa_air_wproof_ops_kf_p(fi, lvl, [[sym("var"), r]], b, i)))
            else None
        )
        as_ = (xa_air_wproof_guard_atoms(fi, lvl, r, b, b, i, 64, w1) if stringp(r) else None)
        return xa_air_wproof_shape_raw(fi, tail(roots), lvl, b, i, al_wrap((j + 1)), (
            cons(cons(j, cons("shape", cons("*", as_))), acc)
            if stringp(xa_air_wproof_atom_tail(as_, "w:"))
            else acc
        ))

# `shape` facts of `needs` (`(J . ("shape" S ATOM ...))`) whose atoms one `shape` fact of `have` at the same position
# contains, consed onto `acc`.
def xa_air_wproof_shape_up(needs, have, acc):
    if (needs is None):
        return acc
    elif (al_truthy(xa_air_wproof_shape_p(tail(head(needs)))) and
        al_truthy(xa_air_wproof_has_atoms_p(head(needs), have))):
        return xa_air_wproof_shape_up(tail(needs), have, cons(head(needs), acc))
    else:
        return xa_air_wproof_shape_up(tail(needs), have, acc)

# True when a `shape` fact of `have` at the position of `nd` contains every atom of `nd`.
def xa_air_wproof_has_atoms_p(nd, have):
    if (have is None):
        return None
    elif (pairp(head(have)) and
        al_equal(head(head(have)), head(nd)) and
        al_truthy(xa_air_wproof_shape_p(tail(head(have)))) and
        al_truthy(xa_air_wproof_atoms_sub_p(tail(tail(tail(nd))), tail(tail(tail(head(have))))))):
        return True
    else:
        return xa_air_wproof_has_atoms_p(nd, tail(have))

# True when AIR-H function `fn` loads a struct symbol constant (`h.const (sym __struct_...)`), the only functions
# whose guards can need a `shape` fact.
def xa_air_wproof_struct_fn_p(fn):
    return xa_air_wproof_struct_blks_p(xa_air_fn_blocks(fn), 0)

# Scan of blocks `b..` for xa-air-wproof-struct-fn-p.
def xa_air_wproof_struct_blks_p(blocks, b):
    if (b >= al_len(blocks)):
        return None
    elif al_truthy(xa_air_wproof_struct_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0)):
        return True
    else:
        return xa_air_wproof_struct_blks_p(blocks, al_wrap((b + 1)))

# Scan of instructions `i..` for a struct symbol constant.
def xa_air_wproof_struct_insts_p(insts, i):
    if (i >= al_len(insts)):
        return None
    elif al_truthy((
        lambda x:
            (
                lambda a:
                    (
                        (
                            string_eq_at(str(xa_air_v_op_arg1(a)), 0, "__struct_")
                            if al_eq(xa_air_v_op_tag(a), sym("imm-sym"))
                            else None
                        )
                        if al_equal(str(xa_air_inst_op(x)), "h.const")
                        else None
                    )
            )(head(xa_air_inst_args(x)))
    )(al_vec_ref(insts, i))):
        return True
    else:
        return xa_air_wproof_struct_insts_p(insts, al_wrap((i + 1)))

# Map from each function of `fns` whose struct guards test a parameter to its `shape` needs.
def xa_air_wproof_needs_map(fns, acc):
    if (fns is None):
        return acc
    else:
        ns = (
            xa_air_wproof_shape_needs(head(fns))
            if al_truthy(xa_air_wproof_struct_fn_p(head(fns)))
            else None
        )
        return xa_air_wproof_needs_map(tail(fns), (acc if (ns is None) else map_put(acc, xa_air_fn_name(head(fns)), ns)))

# `shape` facts `(J . ("shape" S ATOM ...))` the struct guards of AIR-H function `fn` test on its parameters: per
# parameter, the atoms of every guard branch the entry reaches kill-free, when they include a struct symbol word.
def xa_air_wproof_shape_needs(fn):
    return xa_air_wproof_needs_ps(xa_air_wproof_h_info(fn), xa_air_fn_params(fn), 0, None)

# Needs of the parameters `ps` (position `j` on).
def xa_air_wproof_needs_ps(fi, ps, j, acc):
    if (ps is None):
        return reverse(acc)
    else:
        as_ = xa_air_wproof_tested_atoms(fi, xa_air_v_param_name(head(ps)), 0, al_len(fi[1]), None)
        sy = xa_air_wproof_atom_sym(as_)
        return xa_air_wproof_needs_ps(fi, tail(ps), al_wrap((j + 1)), (acc if (sy is None) else cons(cons(j, cons("shape", cons(sy, as_))), acc)))

# Struct symbol of the first `w:O:s:S` atom of `as` that names a `__struct_` symbol, else nil.
def xa_air_wproof_atom_sym(as_):
    if (as_ is None):
        return None
    elif (al_truthy(string_eq_at(head(as_), 0, "w:")) and
        (string_find(head(as_), ":s:__struct_", 0) >= 0)):
        return al_sub(head(as_), al_wrap((string_find(head(as_), ":s:", 0) + 3)), al_len(head(as_)))
    else:
        return xa_air_wproof_atom_sym(tail(as_))

# Atoms on root `r` of the `br` guards of blocks `c..nb-1` that the entry reaches kill-free.
def xa_air_wproof_tested_atoms(fi, r, c, nb, acc):
    if (c >= nb):
        return acc
    else:
        term = xa_air_blk_term(al_vec_ref(fi[1], c))
        targs = (None if (term is None) else xa_air_term_args(term))
        as_ = (
            xa_air_wproof_cond_atoms(fi, nth(0, targs), r, None)
            if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
            else None
        )
        return xa_air_wproof_tested_atoms(fi, r, al_wrap((c + 1)), nb, (
            xa_air_wproof_atoms_union(acc, as_)
            if (pairp(as_) and al_truthy(xa_air_wproof_kf_p(fi, {}, 0, -1, c, -1)))
            else acc
        ))

# Shared guard elision (C3), also called by hook B for `__air_lam_<name>_f64`: in an AIR-H `(wproof-body twin ...)`
# twin, every struct guard whose atoms a kill-free certified `shape` entry fact of the tested parameter contains is
# folded to its success edge; any other function and a scanned (certificate-free) definition come back unchanged.
def xa_air_l_worker_drop_guards(fn):
    efs = (
        xa_air_wproof_shape_efs(xa_air_wproof_twin_facts(fn), None)
        if (pairp(fn) and al_eq(head(fn), sym("air-fn")))
        else None
    )
    if (efs is None):
        return fn
    else:
        fi = xa_air_wproof_h_info(fn)
        r = xa_air_wproof_fold_blks(fi, xa_air_fn_params(fn), efs, 0, None, None)
        if (tail(r) is None):
            return fn
        else:
            return xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_list_to_vec(head(r)),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_air_fn_attrs(fn)
            )

# `shape` facts of the entry list `efs`.
def xa_air_wproof_shape_efs(efs, acc):
    if (efs is None):
        return reverse(acc)
    elif (pairp(head(efs)) and al_truthy(xa_air_wproof_shape_p(tail(head(efs))))):
        return xa_air_wproof_shape_efs(tail(efs), cons(head(efs), acc))
    else:
        return xa_air_wproof_shape_efs(tail(efs), acc)

# `(blocks . changed)` of blocks `b..` with the certified guard branches folded.
def xa_air_wproof_fold_blks(fi, ps, efs, b, acc, ch):
    if (b >= al_len(fi[1])):
        return cons(reverse(acc), ch)
    else:
        blk = al_vec_ref(fi[1], b)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        fold = (
            (
                (
                    (
                        xa_air_wproof_kf_p(fi, {}, 0, -1, b, -1)
                        if al_truthy(xa_air_wproof_fold_p(fi, ps, efs, nth(0, targs)))
                        else None
                    )
                    if al_num_eq(xa_list_len(targs), 3)
                    else None
                )
                if al_equal(str(xa_air_term_op(term)), "br")
                else None
            )
            if (not (term is None))
            else None
        )
        return xa_air_wproof_fold_blks(fi, ps, efs, al_wrap((b + 1)), cons(
            (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_wproof_drop_is(xa_air_blk_insts(blk), nth(0, targs), fi[1]),
                    xa_air_mk_term("jump", [nth(1, targs)], xa_air_term_src(term), xa_air_term_attrs(term)),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(fold)
                else blk
            ),
            acc
        ), (ch if al_truthy(ch) else fold))

# Instructions `insts` without the `h.is` that defines the folded condition `c-op` when nothing else of `blocks` uses
# it (H2L lowers an `h.is` value to branches that the AIR-L cleanup would otherwise keep alive).
def xa_air_wproof_drop_is(insts, c_op, blocks):
    c = (xa_air_v_op_arg1(c_op) if al_eq(xa_air_v_op_tag(c_op), sym("var")) else None)
    k = (-1 if (c is None) else xa_air_wproof_dst_idx(insts, 0, c))
    if ((k < 0) or
        (not al_equal(str(xa_air_inst_op(al_vec_ref(insts, k))), "h.is")) or
        (xa_air_wproof_var_uses(blocks, 0, c, 0) > 1)):
        return insts
    else:
        return xa_air_list_to_vec(xa_air_wproof_vec_drop(insts, k, 0, None))

# Elements of `v` from `i` without index `k`, as a list.
def xa_air_wproof_vec_drop(v, k, i, acc):
    if (i >= al_len(v)):
        return reverse(acc)
    elif al_num_eq(i, k):
        return xa_air_wproof_vec_drop(v, k, al_wrap((i + 1)), acc)
    else:
        return xa_air_wproof_vec_drop(v, k, al_wrap((i + 1)), cons(al_vec_ref(v, i), acc))

# Number of operand occurrences of variable `c` in the instructions and terminators of blocks `b..` (from `n`).
def xa_air_wproof_var_uses(blocks, b, c, n):
    if (b >= al_len(blocks)):
        return n
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        ts = (None if (term is None) else xa_air_term_args(term))
        return xa_air_wproof_var_uses(blocks, al_wrap((b + 1)), c, xa_air_wproof_tree_uses([ts, xa_air_wproof_triples_insts(xa_air_blk_insts(blk), 0, None)], c, 100000, n))

# Occurrences of the operand `(var c)` in the tree worklist `stk` (at most `k` nodes), added to `n`.
def xa_air_wproof_tree_uses(stk, c, k, n):
    if ((stk is None) or (k <= 0)):
        return n
    elif (pairp(head(stk)) and
        al_eq(head(head(stk)), sym("var")) and
        pairp(tail(head(stk))) and
        al_equal(nth(1, head(stk)), c)):
        return xa_air_wproof_tree_uses(tail(stk), c, al_wrap((k - 1)), al_wrap((n + 1)))
    elif pairp(head(stk)):
        return xa_air_wproof_tree_uses(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), c, al_wrap((k - 1)), n)
    else:
        return xa_air_wproof_tree_uses(tail(stk), c, al_wrap((k - 1)), n)

# True when condition `c-op` tests atoms of one entry parameter that its `shape` fact of `efs` contains.
def xa_air_wproof_fold_p(fi, ps, efs, c_op):
    if (efs is None):
        return None
    elif al_truthy((
        lambda j:
            (
                lambda as_:
                    (xa_air_wproof_atoms_sub_p(as_, tail(tail(tail(head(efs))))) if pairp(as_) else None)
            )((
                    xa_air_wproof_cond_atoms(fi, c_op, xa_air_v_param_name(nth(j, ps)), None)
                    if (j < xa_list_len(ps))
                    else None
                ))
    )(head(head(efs)))):
        return True
    else:
        return xa_air_wproof_fold_p(fi, ps, tail(efs), c_op)

# True when the AST worklist `stk` holds both a length read (`len`, `vec-len`, `*-vec-len`) and a W1/W2 source
# (`=`, `*-vec-make`), the shape of every site the certifier can accept.
def xa_air_wproof_ast_scan(stk, l, w, steps):
    if (al_truthy(l) and al_truthy(w)):
        return True
    elif ((stk is None) or (steps <= 0)):
        return None
    elif pairp(head(stk)):
        return xa_air_wproof_ast_scan(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), l, w, al_wrap((steps - 1)))
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        s = symbol_to_string(head(stk))
        return xa_air_wproof_ast_scan(tail(stk), (
            l
            if al_truthy(l)
            else (
                True
                if al_equal(s, "len")
                else (True if al_equal(s, "vec-len") else xa_air_wproof_ends_p(s, "-vec-len"))
            )
        ), (w if al_truthy(w) else (True if al_equal(s, "=") else xa_air_wproof_ends_p(s, "-vec-make"))), al_wrap((steps - 1)))
    else:
        return xa_air_wproof_ast_scan(tail(stk), l, w, al_wrap((steps - 1)))

# True when the AST worklist `stk` calls a struct constructor (a `make-*` symbol), the W1 source of a `shape` fact.
def xa_air_wproof_ast_mk_p(stk, steps):
    if ((stk is None) or (steps <= 0)):
        return None
    elif pairp(head(stk)):
        return xa_air_wproof_ast_mk_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), al_wrap((steps - 1)))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(string_eq_at(symbol_to_string(head(stk)), 0, "make-"))):
        return True
    else:
        return xa_air_wproof_ast_mk_p(tail(stk), al_wrap((steps - 1)))

# True when string `s` ends with `sfx`.
def xa_air_wproof_ends_p(s, sfx):
    return (
        string_eq_at(s, al_wrap((al_len(s) - al_len(sfx))), sfx)
        if (al_len(s) >= al_len(sfx))
        else None
    )

# True when some definition named in `names` has a body the scan accepts, or calls a struct constructor (`make-*`,
# a `shape` W1 source).
def xa_air_wproof_ast_defs_p(names, funs):
    if (names is None):
        return None
    else:
        h = xa_sb_get(head(names), funs)
        if (pairp(h) and
            pairp(tail(h)) and
            (al_truthy(xa_air_wproof_ast_scan([nth(3, tail(h))], None, None, 200000)) or
                al_truthy(xa_air_wproof_ast_mk_p([nth(3, tail(h))], 200000)))):
            return True
        else:
            return xa_air_wproof_ast_defs_p(tail(names), funs)

# Sound over-approximation of "may carry W13-C proposals" that keeps certificate-blind chunk-local workers off: an
# `-O2` module (twins are `loop-opt` kernels only) with an inter-procedural `bcetbl`, or a definition that both reads
# a length and compares or constructs one. A false answer can only lose the optimization, never fold a guard.
def xa_air_wproof_module_proposals_p(cmod):
    return (
        (
            True
            if (not (xa_lintbl_bce(xa_cmod_lintbl(cmod)) is None))
            else xa_air_wproof_ast_defs_p(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod))
        )
        if al_truthy(xa_cmod_o2_p(cmod))
        else None
    )

# In-place `!map` predecessor accumulator matching `xa-air-v-add-preds` semantics with zero HAMT node copies.
# !unique: preds_m: !map, -> !map
def xa_air_opt_add_preds_u(b: int, succs, preds_m: dict[Any, Any]) -> dict[Any, Any]:
    if (succs is None):
        return preds_m
    else:
        s = head(succs)
        return xa_air_opt_add_preds_u(b, tail(succs), map_put(preds_m, s, cons(b, preds_m.get(s))))

# In-place `!map` incoming-edge accumulator matching `xa-air-v-add-in-edges` semantics with zero HAMT node copies.
# !unique: in_edges_m: !map, -> !map
def xa_air_opt_add_in_edges_u(b: int, edges, in_edges_m: dict[Any, Any]) -> dict[Any, Any]:
    if (edges is None):
        return in_edges_m
    else:
        e = head(edges)
        s = head(e)
        return xa_air_opt_add_in_edges_u(b, tail(edges), map_put(in_edges_m, s, cons(cons(b, tail(e)), in_edges_m.get(s))))

# True when any candidate in `cand-map` has >= 2 return values (the only case `xa-air-opt-h-inline-post-slot-facts`
# queries `fn-fix-m`).
def xa_air_opt_h_mv_cands_p(ks, cand_map) -> bool:
    if (ks is None):
        return None
    elif al_truthy((
        lambda fn:
            (al_bool((not (fn is None))) and pairp(tail(xa_air_fn_rets(fn))))
    )(cand_map.get(head(ks)))):
        return True
    else:
        return xa_air_opt_h_mv_cands_p(tail(ks), cand_map)

# Filters `funcs` to multi-return functions (`nrets >= 2`); tailcalls match return arity so 1-return functions never
# affect multi-return slot fixpoint results.
def xa_air_opt_h_filter_mv_fns(funcs, acc):
    if (funcs is None):
        return reverse(acc)
    else:
        fn = head(funcs)
        return xa_air_opt_h_filter_mv_fns(tail(funcs), (cons(fn, acc) if pairp(tail(xa_air_fn_rets(fn))) else acc))

# Populates dense predecessor vector `pv` from `preds-m` over `0..nb-1`.
# local
# !unique: pv: !vec, -> !vec
def xa_air_opt_idom_pv_loop(preds_m, b: int, nb: int, pv: list[Any]) -> list[Any]:
    if (b >= nb):
        return pv
    else:
        return xa_air_opt_idom_pv_loop(preds_m, al_wrap((b + 1)), nb, vec_set(pv, b, preds_m.get(b)))

# Single-function `!i64-vec` CHK dominator pass (state-machine arms keep `idv` uniquely owned without borrows).
# Modes: `0` intersect, `1` merge remaining preds, `2` find first processed pred, `3` next RPO block (single-pred fast path).
# local
# !unique: idv: !i64-vec, -> !i64-vec
def xa_air_opt_idom_d_step(mode: int, rpo, pv: list[Any], nb: int, b: int, ps, cur: int, f1: int, f2: int, idv: list[int], rnv: list[int]) -> list[int]:
    if al_num_eq(mode, 0):
        if al_num_eq(f1, f2):
            return xa_air_opt_idom_d_step(1, rpo, pv, nb, b, ps, f1, 0, 0, idv, rnv)
        elif (al_vec_ref(rnv, f1) > al_vec_ref(rnv, f2)):
            return xa_air_opt_idom_d_step(0, rpo, pv, nb, b, ps, cur, al_vec_ref(idv, f1), f2, idv, rnv)
        else:
            return xa_air_opt_idom_d_step(0, rpo, pv, nb, b, ps, cur, f1, al_vec_ref(idv, f2), idv, rnv)
    elif al_num_eq(mode, 1):
        if (ps is None):
            if al_num_eq(al_vec_ref(idv, b), cur):
                return xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, idv, rnv)
            else:
                return xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, i64_vec_set(i64_vec_set(idv, b, cur), nb, 1), rnv)
        else:
            p = head(ps)
            if (al_vec_ref(idv, p) < 0):
                return xa_air_opt_idom_d_step(1, rpo, pv, nb, b, tail(ps), cur, 0, 0, idv, rnv)
            else:
                return xa_air_opt_idom_d_step(0, rpo, pv, nb, b, tail(ps), cur, p, cur, idv, rnv)
    elif al_num_eq(mode, 2):
        if (ps is None):
            return xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, idv, rnv)
        elif (al_vec_ref(idv, head(ps)) >= 0):
            return xa_air_opt_idom_d_step(1, rpo, pv, nb, b, tail(ps), head(ps), 0, 0, idv, rnv)
        else:
            return xa_air_opt_idom_d_step(2, rpo, pv, nb, b, tail(ps), 0, 0, 0, idv, rnv)
    elif (rpo is None):
        return idv
    else:
        nb0 = head(rpo)
        ps0 = (None if al_num_eq(nb0, 0) else al_vec_ref(pv, nb0))
        if (ps0 is None):
            return xa_air_opt_idom_d_step(3, tail(rpo), pv, nb, 0, None, 0, 0, 0, idv, rnv)
        elif (tail(ps0) is None):
            p0 = head(ps0)
            if ((al_vec_ref(idv, p0) < 0) or al_num_eq(al_vec_ref(idv, nb0), p0)):
                return xa_air_opt_idom_d_step(3, tail(rpo), pv, nb, 0, None, 0, 0, 0, idv, rnv)
            else:
                return xa_air_opt_idom_d_step(3, tail(rpo), pv, nb, 0, None, 0, 0, 0, i64_vec_set(i64_vec_set(idv, nb0, p0), nb, 1), rnv)
        else:
            return xa_air_opt_idom_d_step(2, tail(rpo), pv, nb, nb0, ps0, 0, 0, 0, idv, rnv)

# Converges dense CHK dominators in place over `idv[0..nb)` (slot `nb` is the per-sweep changed flag).
# local
# !unique: idv: !i64-vec, -> !i64-vec
def xa_air_opt_idom_d_fix(rpo, pv: list[Any], nb: int, idv: list[int], rnv: list[int]) -> list[int]:
    v1: list[int] = xa_air_opt_idom_d_step(3, rpo, pv, nb, 0, None, 0, 0, 0, i64_vec_set(idv, nb, 0), rnv)  # !unique
    if al_num_eq(al_vec_ref(v1, nb), 0):
        return v1
    else:
        return xa_air_opt_idom_d_fix(rpo, pv, nb, v1, rnv)

# Materializes converged dense `idv` into a `!map` (`b -> idom(b)`) once at the end of dominator computation.
# local
# !unique: m: !map, -> !map
def xa_air_opt_idom_d_tomap(rpo, idv, m: dict[Any, Any]) -> dict[Any, Any]:
    if (rpo is None):
        return m
    else:
        b = head(rpo)
        d = al_vec_ref(idv, b)
        return xa_air_opt_idom_d_tomap(tail(rpo), idv, (map_put(m, b, d) if (d >= 0) else m))

# Computes the exact Cooper-Harvey-Kennedy immediate-dominator map using dense `!i64-vec` tables for `nb <= dense-cap`.
# !unique: -> !map
def xa_air_opt_idom_dense(rpo, preds_m, nb: int, rnv) -> dict[Any, Any]:
    if (rpo is None):
        return {}
    elif ((tail(rpo) is None) and al_num_eq(head(rpo), 0)):
        return map_put({}, 0, 0)
    else:
        pv = xa_air_opt_idom_pv_loop(preds_m, 0, nb, xa_air_mk_vec_fill(nb, None))
        idv: list[int] = xa_air_opt_idom_d_fix(rpo, pv, nb, i64_vec_set(([-1] * (al_wrap((nb + 1)))), 0, 0), rnv)  # !unique
        return xa_air_opt_idom_d_tomap(rpo, idv, {})

# True when every successor in `ss` has strictly greater RPO rank than `ru`.
# local
def xa_air_wproof_dag_succs_p(ss, ru: int, rnv: list[int]) -> bool:
    if (ss is None):
        return True
    elif (al_vec_ref(rnv, head(ss)) <= ru):
        return None
    else:
        return xa_air_wproof_dag_succs_p(tail(ss), ru, rnv)

# True when the reachable subgraph of `sm` is a DAG under RPO rank vector `rnv`.
def xa_air_wproof_dag_p(sm: list[Any], rnv: list[int], b: int, nb: int) -> bool:
    if (b >= nb):
        return True
    else:
        ru = al_vec_ref(rnv, b)
        if ((ru >= 0) and (not al_truthy(xa_air_wproof_dag_succs_p(al_vec_ref(sm, b), ru, rnv)))):
            return None
        else:
            return xa_air_wproof_dag_p(sm, rnv, al_wrap((b + 1)), nb)

# Analysis record of an AIR-H function with optional RPO and dominators plus slot 11 DAG RPO rank vector.
def xa_air_wproof_h_info_opts(fn, need_rpo, need_idom):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    subst = xa_air_wproof_subst_of(fn)
    lenof = xa_air_wproof_scan_lenof_blks(blocks, 0, nb, valtbl, subst, {})
    blkidx = xa_air_fn_blkidx(fn)
    if (nb > xa_air_opt_dense_cap()):
        cr = xa_air_opt_blks_cfg_rpo(blocks, blkidx)
        preds = nth(2, nth(0, cr))
        return [
            fn,
            blocks,
            valtbl,
            subst,
            lenof,
            preds,
            nth(1, cr),
            nth(3, cr),
            -1,
            {},
            xa_air_wproof_succs_v(preds, 0, nb, xa_air_mk_vec_fill(nb, None)),
            None
        ]
    else:
        has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb)
        sp = xa_air_opt_pri_loop(blocks, al_wrap((nb - 1)), blkidx, has_hnd, None, {})
        preds = tail(sp)
        sm = head(sp)
        rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, sm)
        rnv = xa_air_opt_rpo_rank(rpo, nb)
        idom = (xa_air_opt_idom_dense(rpo, preds, nb, rnv) if al_truthy(need_idom) else None)
        dag_rnv = (rnv if al_truthy(xa_air_wproof_dag_p(sm, rnv, 0, nb)) else None)
        return [
            fn,
            blocks,
            valtbl,
            subst,
            lenof,
            preds,
            (rpo if al_truthy(need_rpo) else None),
            idom,
            -1,
            {},
            sm,
            dag_rnv
        ]

# Collect `!map` of function names that load a `__struct_*` constant.
# !unique: acc: !map, -> !map
def xa_air_wproof_struct_set(fns, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        return xa_air_wproof_struct_set(tail(fns), (map_put(acc, xa_air_fn_name(fn), True) if al_truthy(xa_air_wproof_struct_fn_p(fn)) else acc))

# Role bitmask over `insts[i..n)`: bit 1 call to `names`, bit 2 len-src, bit 4 shape-src, bit 8 call to `sfs-m`/clo.
# local
def xa_air_wproof_role_insts(insts, i: int, n: int, names, sfs_m, has_st, mask: int) -> int:
    if ((i >= n) or al_num_eq(mask, (15 if al_truthy(has_st) else 3))):
        return mask
    else:
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        op0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
        op = (op0 if stringp(op0) else str(op0))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        if al_num_eq(c0, 99):
            args = (ins[3] if al_truthy(isv) else xa_air_inst_args(ins))
            is_dir = (al_equal(op, "call") or al_equal(op, "call.u"))
            is_clo = (al_bool((not al_truthy(is_dir))) and al_equal(op, "call.clo"))
            cn = (xa_air_v_callee_name(args) if al_truthy(is_dir) else None)
            m1 = (
                (mask | 1)
                if ((not al_num_eq((mask & 1), 0)) or
                    al_truthy(is_clo) or
                    (stringp(cn) and al_truthy(xa_sb_has_p(cn, names))))
                else mask
            )
            m2 = (
                (m1 | 2)
                if (al_num_eq((m1 & 2), 0) and
                    (not al_truthy(is_dir)) and
                    (not al_truthy(is_clo)) and
                    al_equal(op, "call.rt") and
                    pairp(args) and
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                    al_truthy(xa_air_wproof_make_rt_p(str(xa_air_v_op_arg1(head(args))))))
                else m1
            )
            m4 = (
                (m2 | 8)
                if (al_truthy(has_st) and
                    al_num_eq((m2 & 8), 0) and
                    (al_truthy(is_clo) or (stringp(cn) and (cn in sfs_m))))
                else m2
            )
            return xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, m4)
        elif al_num_eq(c0, 104):
            m2 = (
                (mask | 2)
                if (al_num_eq((mask & 2), 0) and (al_equal(op, "h.num.eq") or al_equal(op, "h.vec.new")))
                else mask
            )
            m3 = (
                (m2 | 4)
                if (al_truthy(has_st) and
                    al_num_eq((m2 & 4), 0) and
                    (al_equal(op, "h.is") or
                        al_equal(op, "h.fx.eq") or
                        al_equal(op, "h.eq") or
                        al_equal(op, "h.vec.new")))
                else m2
            )
            return xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, m3)
        elif (al_truthy(has_st) and
            al_num_eq(c0, 108) and
            al_num_eq((mask & 4), 0) and
            (al_equal(op, "l.tag") or al_equal(op, "l.eq"))):
            return xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, (mask | 4))
        else:
            return xa_air_wproof_role_insts(insts, al_wrap((i + 1)), n, names, sfs_m, has_st, mask)

# Role bitmask over blocks `b..nb-1` for Stage-A selective finalization.
# local
def xa_air_wproof_role_blks(blocks, b: int, nb: int, names, sfs_m, has_st, mask: int) -> int:
    if ((b >= nb) or al_num_eq(mask, (15 if al_truthy(has_st) else 3))):
        return mask
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(term)))
        is_dir = (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
        cn = (xa_air_v_callee_name(xa_air_term_args(term)) if al_truthy(is_dir) else None)
        is_clo = al_equal(top, "tailcall.clo")
        m0 = (
            (mask | 1)
            if ((not al_num_eq((mask & 1), 0)) or
                al_truthy(is_clo) or
                (stringp(cn) and al_truthy(xa_sb_has_p(cn, names))))
            else mask
        )
        m1 = (
            (m0 | 8)
            if (al_truthy(has_st) and
                al_num_eq((m0 & 8), 0) and
                (al_truthy(is_clo) or (stringp(cn) and (cn in sfs_m))))
            else m0
        )
        insts = xa_air_blk_insts(blk)
        return xa_air_wproof_role_blks(blocks, al_wrap((b + 1)), nb, names, sfs_m, has_st, xa_air_wproof_role_insts(insts, 0, al_len(insts), names, sfs_m, has_st, m1))

# Partition `fns` into `(list stage-a-fns wcaller-names sfunc-names)` for Stage-A selective wproof finalization.
def xa_air_wproof_stage_a_split(fns, names, sfs_m, has_st, stg, wcs, sfs):
    if (fns is None):
        return [reverse(stg), reverse(wcs), reverse(sfs)]
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        blks = xa_air_fn_blocks(fn)
        role = xa_air_wproof_role_blks(blks, 0, al_len(blks), names, sfs_m, has_st, 0)
        is_wc = (
            (al_bool((not al_num_eq((role & 1), 0))) and al_bool((not al_num_eq((role & 2), 0)))) or
            (al_bool((not al_num_eq((role & 8), 0))) and al_bool((not al_num_eq((role & 4), 0))))
        )
        is_sf = (al_bool((nm in sfs_m)) if al_truthy(has_st) else None)
        return xa_air_wproof_stage_a_split(tail(fns), names, sfs_m, has_st, (cons(fn, stg) if (al_truthy(is_wc) or al_truthy(is_sf)) else stg), (cons(nm, wcs) if al_truthy(is_wc) else wcs), (cons(nm, sfs) if al_truthy(is_sf) else sfs))

# True when `insts[i..)` holds a direct `call` or a `call.clo` that AIR-H opt may devirtualize into `call`.
# local
def xa_air_wproof_has_call_or_clo_p(insts, i: int) -> bool:
    if (i >= al_len(insts)):
        return None
    else:
        o0 = xa_air_inst_op(al_vec_ref(insts, i))
        o = (o0 if stringp(o0) else str(o0))
        if (al_equal(o, "call") or al_equal(o, "call.clo")):
            return True
        else:
            return xa_air_wproof_has_call_or_clo_p(insts, al_wrap((i + 1)))

# True when `blocks[b..)` holds a `loop-header`, a direct `call`, or a devirtualizable `call.clo`.
def xa_air_wproof_has_loop_or_clo_p(blocks, b: int) -> bool:
    if (b >= al_len(blocks)):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header")):
        return True
    elif al_truthy(xa_air_wproof_has_call_or_clo_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0)):
        return True
    else:
        return xa_air_wproof_has_loop_or_clo_p(blocks, al_wrap((b + 1)))

# Map functions of `fns` by name into `!map` `acc`.
# !unique: acc: !map, -> !map
def xa_air_wproof_fn_map_u(fns, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (fns is None):
        return acc
    else:
        return xa_air_wproof_fn_map_u(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))

# Add functions of `fns` by name into persistent map `acc`.
def xa_air_wproof_fn_map_add(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_wproof_fn_map_add(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))

# Collect functions named in `ks` from `fm` that are not yet in `fin-m`, have a free twin name in `fm`, and may satisfy `loop-kernel-p`.
def xa_air_wproof_pick_cands(ks, fm, fin_m, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        fn = (None if ((k in fin_m) or (xa_air_wproof_twin_name(k) in fm)) else fm.get(k))
        return xa_air_wproof_pick_cands(tail(ks), fm, fin_m, (
            cons(fn, acc)
            if ((not (fn is None)) and
                al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")) and
                al_truthy(xa_air_wproof_has_loop_or_clo_p(xa_air_fn_blocks(fn), 0)))
            else acc
        ))

# Drop keys of `ks` whose twin name is already taken in module map `fm0`.
def xa_air_wproof_free_keys(ks, fm0, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_air_wproof_free_keys(tail(ks), fm0, (acc if (xa_air_wproof_twin_name(head(ks)) in fm0) else cons(head(ks), acc)))

# Replace every function in `fns` whose name appears in `fin-m` with its finalized record, preserving order.
def xa_air_wproof_merge_final(fns, fin_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        hit = fin_m.get(xa_air_fn_name(fn))
        return xa_air_wproof_merge_final(tail(fns), fin_m, cons((fn if (hit is None) else hit), acc))

# Collect functions in `fns` not yet finalized in `fin-m`, preserving order.
def xa_air_wproof_unfinalized(fns, fin_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        return xa_air_wproof_unfinalized(tail(fns), fin_m, (acc if (xa_air_fn_name(fn) in fin_m) else cons(fn, acc)))

# Look up each name in `ks` inside `fin-m`, preserving order.
def xa_air_wproof_lookup_fns(ks, fin_m, acc):
    if (ks is None):
        return reverse(acc)
    else:
        fn = fin_m.get(head(ks))
        return xa_air_wproof_lookup_fns(tail(ks), fin_m, (acc if (fn is None) else cons(fn, acc)))

# Extend cached site list `sl-m` (caller -> t) with any twin in `tw` not yet analyzed, returning list `sl`.
def xa_air_wproof_sl_add_twins(ks, fm, nm, sl_m, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (k in sl_m):
            return xa_air_wproof_sl_add_twins(tail(ks), fm, nm, sl_m, acc)
        else:
            fn = fm.get(k)
            return xa_air_wproof_sl_add_twins(tail(ks), fm, nm, map_put(sl_m, k, True), (acc if (fn is None) else cons(cons(k, xa_air_wproof_fn_sites(fn, fm, nm)), acc)))

# Build `(name -> t)` set of callers already present in site list `sl`.
# !unique: m: !map, -> !map
def xa_air_wproof_sl_keys(sl, m: dict[Any, Any]) -> dict[Any, Any]:
    if (sl is None):
        return m
    else:
        return xa_air_wproof_sl_keys(tail(sl), map_put(m, head(head(sl)), True))

# Distribute `fns` across `nw` load-balanced buckets weighted by block count using uniquely owned `!i64-vec` / `!vec`;
# `i < nw` scans for the lightest bucket `bi` with weight `bv`, `i = nw` assigns `(car fns)` to `bi` and advances.
# local
# !unique: loads: !i64-vec, bkts: !vec
def xa_air_wproof_lpt_pack(fns, nw: int, i: int, bi: int, bv: int, dk, loads: list[int], bkts: list[Any]):
    if (fns is None):
        return xa_air_wproof_lpt_wrap(bkts, 0, nw, dk, None)
    elif (i < nw):
        v = al_vec_ref(loads, i)
        if (v < bv):
            return xa_air_wproof_lpt_pack(fns, nw, al_wrap((i + 1)), i, v, dk, loads, bkts)
        else:
            return xa_air_wproof_lpt_pack(fns, nw, al_wrap((i + 1)), bi, bv, dk, loads, bkts)
    else:
        fn = head(fns)
        w = al_wrap((al_len(xa_air_fn_blocks(fn)) + 1))
        loads1: list[int] = i64_vec_set(loads, bi, al_wrap((al_vec_ref(loads, bi) + w)))  # !unique
        bkts1: list[Any] = vec_set(bkts, bi, cons(fn, al_vec_ref(bkts, bi)))  # !unique
        rest = tail(fns)
        if (rest is None):
            return xa_air_wproof_lpt_wrap(bkts1, 0, nw, dk, None)
        else:
            return xa_air_wproof_lpt_pack(rest, nw, 1, 0, loads1[0], dk, loads1, bkts1)

# Wrap non-empty LPT buckets `bkts[i..nw)` into a task vector of `(fns . dk)` pairs.
# local
def xa_air_wproof_lpt_wrap(bkts, i: int, nw: int, dk, acc):
    if (i >= nw):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = al_vec_ref(bkts, i)
        return xa_air_wproof_lpt_wrap(bkts, al_wrap((i + 1)), nw, dk, (acc if (b is None) else cons(cons(b, dk), acc)))

# Insert finalized function lists from worker result vector `res[i..n)` into map `acc`.
# local
def xa_air_wproof_merge_map_res(res, i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_wproof_merge_map_res(res, al_wrap((i + 1)), n, xa_air_wproof_fn_map_add(al_vec_ref(res, i), acc))

# Finalize `fns` in parallel using up to 16 load-balanced buckets and merge results into `acc` (unordered map insert).
def xa_air_wproof_final_h_map(fns, dk, acc):
    n = xa_list_len(fns)
    if (n < 24):
        return xa_air_wproof_fn_map_add(xa_air_wproof_final_loop(fns, dk, None), acc)
    else:
        nw = (16 if (n >= 128) else 8)
        tasks = xa_air_wproof_lpt_pack(fns, nw, 1, 0, 0, dk, ([0] * nw), (
            [None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None]
            if al_num_eq(nw, 16)
            else [None, None, None, None, None, None, None, None]
        ))
        res = pmap_vec(xa_air_wproof_final_chunk, tasks)
        return xa_air_wproof_merge_map_res(res, 0, al_len(res), acc)

# Collect twin names in `ks` absent from `sfs-m` whose entry facts in `tw` carry a `shape` fact (W3-propagated shape twins).
# local
# !unique: acc: !map, -> !map
def xa_air_wproof_tw_extra_shape(ks, tw, sfs_m, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_air_wproof_tw_extra_shape(tail(ks), tw, sfs_m, (
            map_put(acc, k, True)
            if ((not (k in sfs_m)) and al_truthy(xa_air_wproof_any_shape_p(tw.get(k))))
            else acc
        ))

# Append site lists for finalized callers in `fns` not yet in `sl-m` that witness a shape fact for a W3 non-`sfs-m` twin in `tsh`.
# local
def xa_air_wproof_sl_add_sh_loop(fns, fm, nm, tsh, sl_m, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        k = xa_air_fn_name(fn)
        if (k in sl_m):
            return xa_air_wproof_sl_add_sh_loop(tail(fns), fm, nm, tsh, sl_m, acc)
        else:
            blks = xa_air_fn_blocks(fn)
            role = xa_air_wproof_role_blks(blks, 0, al_len(blks), fm, tsh, True, 0)
            return xa_air_wproof_sl_add_sh_loop(tail(fns), fm, nm, tsh, sl_m, (
                cons(cons(k, xa_air_wproof_fn_sites(fn, fm, nm)), acc)
                if ((not al_num_eq((role & 4), 0)) and (not al_num_eq((role & 8), 0)))
                else acc
            ))

# Extend `sl` with any non-`wcs` shape-witness callers of W3 twins that gained a `shape` entry fact without being in `sfs-m`.
def xa_air_wproof_sl_add_extra_shape(fns, fm, nm, tw, sfs_m, sl):
    tsh = xa_air_wproof_tw_extra_shape(map_keys(tw), tw, sfs_m, {})
    if al_num_eq(al_len(tsh), 0):
        return sl
    else:
        return xa_air_wproof_sl_add_sh_loop(fns, fm, nm, tsh, xa_air_wproof_sl_keys(sl, {}), sl)

# True when SSA name `nm` starts with `"l_"` (may collide with H2L fresh names).
# local
def xa_air_h2l_l_pfx_p(nm) -> bool:
    return (
        stringp(nm) and
        (
            al_bool((al_len(nm) >= 2)) and
            (al_bool(al_num_eq(al_at(nm, 0), 108)) and al_bool(al_num_eq(al_at(nm, 1), 95)))
        )
    )

# True when any destination in `dsts` starts with `"l_"`.
# local
def xa_air_h2l_dsts_l_pfx_p(dsts) -> bool:
    if (dsts is None):
        return None
    elif al_truthy(xa_air_h2l_l_pfx_p(head(head(dsts)))):
        return True
    else:
        return xa_air_h2l_dsts_l_pfx_p(tail(dsts))

# Fused in-place `!map` H2L metadata seeder over `blocks[0..nb)` (plus `fparams`): populates `subst` and `localf`
# via `!map` with zero HAMT spine copies and tracks `has-f64` (bit 1), `has-claim` (bit 2), and `has-l-pfx` (bit 4).
# !unique: subst: !map, localf: !map
def xa_air_h2l_seed_blks_u(blocks, b: int, nb: int, bparams, insts, i: int, ni: int, subst: dict[Any, Any], kind_map, sites, localf: dict[Any, Any], flags: int, data_map):
    if pairp(bparams):
        p = head(bparams)
        pn = head(p)
        pf = nth(2, p)
        pk = xa_air_h2l_extract_fact_kind(pf)
        f1 = ((flags | 1) if (al_num_eq((flags & 1), 0) and al_equal(pk, "f64")) else flags)
        f2 = (
            (f1 | 2)
            if (al_num_eq((f1 & 2), 0) and pairp(pf) and al_truthy(xa_air_wproof_facts_claim_p(pf)))
            else f1
        )
        f3 = ((f2 | 4) if (al_num_eq((f2 & 4), 0) and al_truthy(xa_air_h2l_l_pfx_p(pn))) else f2)
        return xa_air_h2l_seed_blks_u(blocks, b, nb, tail(bparams), insts, i, ni, subst, (kind_map if (pk is None) else map_put(kind_map, pn, pk)), sites, localf, f3, data_map)
    elif (i < ni):
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        dsts = (ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins))
        facts = (ins[4] if al_truthy(isv) else xa_air_inst_facts(ins))
        f0 = (
            (flags | 2)
            if (al_num_eq((flags & 2), 0) and pairp(facts) and al_truthy(xa_air_wproof_facts_claim_p(facts)))
            else flags
        )
        if ((dsts is None) or (not (tail(dsts) is None))):
            fl = (
                (f0 | 4)
                if (pairp(dsts) and al_num_eq((f0 & 4), 0) and al_truthy(xa_air_h2l_dsts_l_pfx_p(dsts)))
                else f0
            )
            return xa_air_h2l_seed_blks_u(blocks, b, nb, None, insts, al_wrap((i + 1)), ni, subst, kind_map, sites, localf, fl, data_map)
        else:
            dnm = head(head(dsts))
            op0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
            op = (op0 if stringp(op0) else str(op0))
            args = (ins[3] if al_truthy(isv) else xa_air_inst_args(ins))
            ns: dict[Any, Any] = ((
                subst
                if al_truthy(xa_air_h2l_refine_narrows_p(args, kind_map))
                else map_put(subst, dnm, xa_air_v_op_arg1(head(args)))
            ) if (al_equal(op, "h.refine") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (map_put(subst, dnm, xa_air_v_op_arg1(nth(1, args))) if (al_equal(op, "h.check") and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) else subst))  # !unique
            ik = xa_air_h2l_inst_kind(op, args, facts, kind_map, data_map)
            nkm = (kind_map if (ik is None) else map_put(kind_map, dnm, ik))
            is_unb = al_equal(op, "h.f64.unbox")
            nl: dict[Any, Any] = (map_put(localf, dnm, al_wrap((b - 1))) if al_truthy(is_unb) else localf)  # !unique
            is_fs = xa_air_h2l_f64_site_p(op, args)
            nsites = (cons(cons(al_wrap((b - 1)), ins), sites) if al_truthy(is_fs) else sites)
            f1 = (
                (f0 | 1)
                if (al_num_eq((f0 & 1), 0) and (al_truthy(is_fs) or al_truthy(is_unb) or al_equal(ik, "f64")))
                else f0
            )
            f2 = (
                (f1 | 4)
                if (al_num_eq((f1 & 4), 0) and
                    (al_len(dnm) >= 2) and
                    al_num_eq(al_at(dnm, 0), 108) and
                    al_num_eq(al_at(dnm, 1), 95))
                else f1
            )
            return xa_air_h2l_seed_blks_u(blocks, b, nb, None, insts, al_wrap((i + 1)), ni, ns, nkm, nsites, nl, f2, data_map)
    elif (b >= nb):
        return [
            subst,
            kind_map,
            sites,
            localf,
            al_bool((not al_num_eq((flags & 1), 0))),
            al_bool((not al_num_eq((flags & 2), 0))),
            al_bool((not al_num_eq((flags & 4), 0)))
        ]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        return xa_air_h2l_seed_blks_u(blocks, al_wrap((b + 1)), nb, xa_air_blk_params(blk), iv, 0, al_len(iv), subst, kind_map, sites, localf, flags, data_map)

# In-place `!map` terminator edge recorder matching `xa-air-h2l-rec-edge-args`.
# local
# !unique: emap: !map, -> !map
def xa_air_h2l_rec_edge_u(ops, b: int, emap: dict[Any, Any]) -> dict[Any, Any]:
    if (ops is None):
        return emap
    else:
        opnd = head(ops)
        if al_eq(xa_air_v_op_tag(opnd), sym("blk-ref")):
            tname = nth(1, opnd)
            return xa_air_h2l_rec_edge_u(tail(ops), b, map_put(emap, tname, cons(cons(b, nth(2, opnd)), emap.get(tname))))
        elif (pairp(opnd) and al_eq(head(opnd), sym("sw-arm"))):
            return xa_air_h2l_rec_edge_u(cons(nth(2, opnd), tail(ops)), b, emap)
        else:
            return xa_air_h2l_rec_edge_u(tail(ops), b, emap)

# In-place `!map` instruction block-ref collector matching `xa-air-h2l-mark-inst-blkrefs`.
# local
# !unique: acc: !map, -> !map
def xa_air_h2l_mark_refs_u(ops, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ops is None):
        return acc
    else:
        o = head(ops)
        tag = (head(o) if pairp(o) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_h2l_mark_refs_u(tail(ops), map_put(acc, head(tail(o)), True))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_h2l_mark_refs_u(cons(nth(2, o), tail(ops)), acc)
        else:
            return xa_air_h2l_mark_refs_u(tail(ops), acc)

# Fused in-place `!map` H2L metadata scanner collecting `((emap . irefs) region cls)` with zero HAMT spine copies.
# !unique: emap: !map, irefs: !map
def xa_air_h2l_scan_meta_u(blocks, b: int, nb: int, insts, i: int, ni: int, subst, valtbl, emap: dict[Any, Any], irefs: dict[Any, Any], region, cls):
    if (i < ni):
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        op0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
        op = (op0 if stringp(op0) else str(op0))
        args = (ins[3] if al_truthy(isv) else xa_air_inst_args(ins))
        next_refs: dict[Any, Any] = xa_air_h2l_mark_refs_u(args, irefs)  # !unique
        next_region = (
            region
            if al_truthy(region)
            else (
                al_equal(op, "h.arena.enter") or
                (
                    al_equal(op, "h.arena.exit") or
                    (al_equal(op, "h.catch.enter") or al_equal(op, "h.catch.exit"))
                )
            )
        )
        next_cls = (sym("none") if (al_truthy(next_region) or (al_len(next_refs) > 0)) else (cls if al_eq(cls, sym("fbip")) else (sym("fbip") if al_truthy(xa_air_h2l_vs_fbip_p(op, args)) else (sym("ok") if (al_eq(cls, sym("none")) and
            ((not (xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks) is None)) or
                (not (xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks) is None)))) else cls))))
        return xa_air_h2l_scan_meta_u(blocks, b, nb, insts, al_wrap((i + 1)), ni, subst, valtbl, emap, next_refs, next_region, next_cls)
    elif (b >= nb):
        return [cons(emap, irefs), region, cls]
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        iv = xa_air_blk_insts(blk)
        nemap: dict[Any, Any] = (emap if (term is None) else xa_air_h2l_rec_edge_u(xa_air_term_args(term), b, emap))  # !unique
        return xa_air_h2l_scan_meta_u(blocks, al_wrap((b + 1)), nb, iv, 0, al_len(iv), subst, valtbl, nemap, irefs, (region if al_truthy(region) else xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")), cls)

# Clamped fixnum interval constructor `[-10^15, 10^15]` (always safe from 61-bit fixnum overflow).
# local
def xa_air_r2_mk_iv(lo: int, hi: int):
    if (numberp(lo) and
        numberp(hi) and
        (lo <= hi) and
        (lo >= -1000000000000000) and
        (hi <= 1000000000000000)):
        return cons(lo, hi)
    else:
        return None

# Intersect two half-open signed intervals `(lo . hi)` where `nil` means unbounded (`-inf` or `+inf`).
# Returns `nil` when empty (`lo > hi`); never fabricates finite bounds on unbounded endpoints.
# local
def xa_air_r2_iv_inter(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        alo = head(a)
        ahi = tail(a)
        blo = head(b)
        bhi = tail(b)
        lo = (blo if (alo is None) else (alo if (blo is None) else (alo if (alo > blo) else blo)))
        hi = (bhi if (ahi is None) else (ahi if (bhi is None) else (ahi if (ahi < bhi) else bhi)))
        if ((not (lo is None)) and (not (hi is None)) and (lo > hi)):
            return None
        else:
            return cons(lo, hi)

# Interval of operand `opnd` under `rng-m` (or nil).
# local
def xa_air_r2_op_iv(opnd, rng_m):
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        if al_truthy(xa_air_s3_fixnum_p(k)):
            return xa_air_r2_mk_iv(k, k)
        else:
            return None
    elif al_eq(xa_air_v_op_tag(opnd), sym("var")):
        return rng_m.get(xa_air_v_op_arg1(opnd))
    else:
        return None

# local
def xa_air_r2_iv_bnd_p(iv):
    return (
        al_bool((not (iv is None))) and
        (al_bool((not (head(iv) is None))) and al_bool((not (tail(iv) is None))))
    )

# Exact interval for a single `i64` instruction under `rng-m` and `vt`.
# local
def xa_air_r2_inst_iv(op, as_, rng_m, vt):
    na = xa_list_len(as_)
    if (al_equal(op, "l.sext") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        ty = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        if al_equal(ty, "i32"):
            return cons(-2147483648, 2147483647)
        elif al_equal(ty, "i16"):
            return cons(-32768, 32767)
        elif al_equal(ty, "i8"):
            return cons(-128, 127)
        else:
            return None
    elif (al_equal(op, "l.zext") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        ty = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        if al_equal(ty, "i32"):
            return cons(0, 4294967295)
        elif al_equal(ty, "i16"):
            return cons(0, 65535)
        elif al_equal(ty, "i8"):
            return cons(0, 255)
        elif al_equal(ty, "b1"):
            return cons(0, 1)
        else:
            return None
    elif (al_equal(op, "l.val.bits") and
        al_num_eq(na, 1) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
        vn = xa_air_v_op_arg1(nth(0, as_))
        fs = xa_air_v_val_facts(vn, vt)
        rg = (xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_opt_tags_has_p(fs, "fix")) else None)
        if ((not (rg is None)) and
            al_truthy(xa_air_s3_fixnum_p(head(rg))) and
            al_truthy(xa_air_s3_fixnum_p(tail(rg))) and
            (head(rg) >= -1000000000000) and
            (tail(rg) <= 1000000000000)):
            return cons((head(rg) * 8), (tail(rg) * 8))
        else:
            return None
    elif (al_equal(op, "l.and") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        if ((k >= 0) and (k <= 1000000000000000)):
            return cons(0, k)
        else:
            return None
    elif ((al_equal(op, "l.rem") or al_equal(op, "l.urem")) and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        d = xa_air_v_op_arg1(nth(1, as_))
        ia = xa_air_r2_op_iv(nth(0, as_), rng_m)
        if ((d >= 1) and (d <= 1073741823)):
            if (al_equal(op, "l.urem") or
                ((not (ia is None)) and (not (head(ia) is None)) and (head(ia) >= 0))):
                return cons(0, al_wrap((d - 1)))
            else:
                return cons(al_wrap((1 - d)), al_wrap((d - 1)))
        else:
            return None
    elif (al_equal(op, "l.shl") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        ia = xa_air_r2_op_iv(nth(0, as_), rng_m)
        if (al_truthy(xa_air_r2_iv_bnd_p(ia)) and
            (k >= 1) and
            (k <= 10) and
            (head(ia) >= -100000000000) and
            (tail(ia) <= 100000000000)):
            return xa_air_r2_mk_iv(al_wrap((head(ia) << (k & 63))), al_wrap((tail(ia) << (k & 63))))
        else:
            return None
    elif (al_equal(op, "l.sar") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        ia = xa_air_r2_op_iv(nth(0, as_), rng_m)
        if (al_truthy(xa_air_r2_iv_bnd_p(ia)) and (k >= 1) and (k <= 30)):
            return cons(xa_air_dp_sar_exact(head(ia), k), xa_air_dp_sar_exact(tail(ia), k))
        elif ((k >= 33) and (k <= 62)):
            h = al_wrap((1 << (al_wrap((63 - k)) & 63)))
            return cons(al_wrap((0 - h)), al_wrap((h - 1)))
        else:
            return None
    elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(na, 2)):
        ia = xa_air_r2_op_iv(nth(0, as_), rng_m)
        ib = xa_air_r2_op_iv(nth(1, as_), rng_m)
        if ((not al_truthy(xa_air_r2_iv_bnd_p(ia))) or
            (not al_truthy(xa_air_r2_iv_bnd_p(ib))) or
            (head(ia) < -100000000000000) or
            (tail(ia) > 100000000000000) or
            (head(ib) < -100000000000000) or
            (tail(ib) > 100000000000000)):
            return None
        elif al_equal(op, "l.add"):
            return xa_air_r2_mk_iv((head(ia) + head(ib)), (tail(ia) + tail(ib)))
        else:
            return xa_air_r2_mk_iv((head(ia) - tail(ib)), (tail(ia) - head(ib)))
    elif (al_equal(op, "l.select") and al_num_eq(na, 3)):
        ia = xa_air_r2_op_iv(nth(1, as_), rng_m)
        ib = xa_air_r2_op_iv(nth(2, as_), rng_m)
        if ((not al_truthy(xa_air_r2_iv_bnd_p(ia))) or (not al_truthy(xa_air_r2_iv_bnd_p(ib)))):
            return None
        else:
            return cons(
                (head(ia) if (head(ia) < head(ib)) else head(ib)),
                (tail(ia) if (tail(ia) > tail(ib)) else tail(ib))
            )
    else:
        return None

# Build canonical upper-bound key for `(l.ult x L)` when `L < 2^56` is guaranteed (`len-m` var or small const).
# local
def xa_air_r2_ult_key(lim, len_m):
    if (al_eq(xa_air_v_op_tag(lim), sym("var")) and (xa_air_v_op_arg1(lim) in len_m)):
        return ("v:" + xa_air_v_op_arg1(lim))
    elif (al_eq(xa_air_v_op_tag(lim), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lim))) and
        (xa_air_v_op_arg1(lim) > 0) and
        (xa_air_v_op_arg1(lim) < 72057594037927936)):
        return ("i:" + number_to_string(xa_air_v_op_arg1(lim)))
    else:
        return None

# Extract `(base . k)` for `v = (l.add base (i k))` with `0 <= k <= 64`, else `(v . 0)`.
# local
def xa_air_r2_base_off(v, def_m):
    ins = def_m.get(v)
    if ((not (ins is None)) and al_equal(str(xa_air_inst_op(ins)), "l.add")):
        as_ = xa_air_inst_args(ins)
        if (al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 64)):
            return cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        else:
            return cons(v, 0)
    else:
        return cons(v, 0)

# Record `(l.ult v L)` into `(rng-m ult-m win-m)`. Uses half-open `(0 . nil)` when `L` is var or `> 10^15`.
# local
def xa_air_r2_add_ult(v, lim, len_m, def_m, rng_m, ult_m, win_m):
    lk = xa_air_r2_ult_key(lim, len_m)
    if (lk is None):
        return [rng_m, ult_m, win_m]
    else:
        k_hi = (
            (lambda kv: (al_wrap((kv - 1)) if (kv <= 1000000000000000) else None))(xa_air_v_op_arg1(lim))
            if al_eq(xa_air_v_op_tag(lim), sym("imm-i"))
            else None
        )
        iv1 = xa_air_r2_iv_inter(rng_m.get(v), cons(0, k_hi))
        rm1 = (rng_m if (iv1 is None) else map_put(rng_m, v, iv1))
        um1 = map_put(ult_m, (v + ":" + lk), True)
        bo = xa_air_r2_base_off(v, def_m)
        wk = (head(bo) + ":" + lk)
        dk = tail(bo)
        old = win_m.get(wk)
        wm1 = (map_put(win_m, wk, cons(dk, dk)) if (old is None) else map_put(win_m, wk, cons((dk if (dk < head(old)) else head(old)), (dk if (dk > tail(old)) else tail(old)))))
        return [rm1, um1, wm1]

# Refine `(rng-m ult-m win-m)` across a single-predecessor conditional branch edge `p -> b` using exact half-open intervals.
# local
def xa_air_r2_refine_edge(pblk, bname, len_m, def_m, st):
    rm = nth(0, st)
    um = nth(1, st)
    wm = nth(2, st)
    tm = xa_air_blk_term(pblk)
    if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return st
    else:
        tas = xa_air_term_args(tm)
        if ((xa_list_len(tas) < 3) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return st
        else:
            tnm = str(xa_air_v_op_arg1(nth(1, tas)))
            fnm = str(xa_air_v_op_arg1(nth(2, tas)))
            if al_equal(tnm, fnm):
                return st
            else:
                is_t = al_equal(tnm, bname)
                is_f = al_equal(fnm, bname)
                cins = (def_m.get(xa_air_v_op_arg1(nth(0, tas))) if (al_truthy(is_t) or al_truthy(is_f)) else None)
                cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
                cas = (None if (cins is None) else xa_air_inst_args(cins))
                if (not al_num_eq(xa_list_len(cas), 2)):
                    return st
                elif (al_truthy(is_t) and al_equal(cop, "l.ult") and al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))):
                    return xa_air_r2_add_ult(xa_air_v_op_arg1(nth(0, cas)), nth(1, cas), len_m, def_m, rm, um, wm)
                elif (al_truthy(is_f) and al_equal(cop, "l.ult") and al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))):
                    vx = xa_air_v_op_arg1(nth(0, cas))
                    lim = nth(1, cas)
                    ivx = rm.get(vx)
                    lk = xa_air_r2_ult_key(lim, len_m)
                    if ((not (lk is None)) and (not (ivx is None)) and (not (head(ivx) is None)) and (head(ivx) >= 0)):
                        um1 = map_put(um, ("ge:" + (vx + (":" + lk))), True)
                        rm1 = (
                            (
                                lambda ni:
                                    (rm if (ni is None) else map_put(rm, vx, ni))
                            )(xa_air_r2_iv_inter(ivx, cons(xa_air_v_op_arg1(lim), None)))
                            if al_eq(xa_air_v_op_tag(lim), sym("imm-i"))
                            else rm
                        )
                        return [rm1, um1, wm]
                    else:
                        return st
                elif (al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                    (xa_air_v_op_arg1(nth(1, cas)) >= -100000000000000) and
                    (xa_air_v_op_arg1(nth(1, cas)) <= 100000000000000)):
                    x = xa_air_v_op_arg1(nth(0, cas))
                    k = xa_air_v_op_arg1(nth(1, cas))
                    eff = (cons(k, None) if ((al_truthy(is_t) and al_equal(cop, "l.ge")) or (al_truthy(is_f) and al_equal(cop, "l.lt"))) else (cons((k + 1), None) if ((al_truthy(is_t) and al_equal(cop, "l.gt")) or (al_truthy(is_f) and al_equal(cop, "l.le"))) else (cons(None, k) if ((al_truthy(is_t) and al_equal(cop, "l.le")) or (al_truthy(is_f) and al_equal(cop, "l.gt"))) else (cons(None, (k - 1)) if ((al_truthy(is_t) and al_equal(cop, "l.lt")) or (al_truthy(is_f) and al_equal(cop, "l.ge"))) else None))))
                    ni = (None if (eff is None) else xa_air_r2_iv_inter(rm.get(x), eff))
                    if (ni is None):
                        return st
                    else:
                        return [map_put(rm, x, ni), um, wm]
                else:
                    return st

# Evaluate a `b1` comparison under `(rm um wm)` with half-open `nil` endpoints; returns `1`, `0`, or `-1` (unknown).
# local
def xa_air_r2_eval_cmp(op, as_, rm, um, wm, len_m, def_m) -> int:
    if (not al_num_eq(xa_list_len(as_), 2)):
        return -1
    else:
        a = nth(0, as_)
        b = nth(1, as_)
        if al_equal(op, "l.ult"):
            ia = xa_air_r2_op_iv(a, rm)
            lk = xa_air_r2_ult_key(b, len_m)
            if (al_truthy(xa_air_r2_iv_bnd_p(ia)) and
                al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(b))) and
                (xa_air_v_op_arg1(b) > 0) and
                (head(ia) >= 0) and
                (tail(ia) < xa_air_v_op_arg1(b))):
                return 1
            elif ((not (lk is None)) and al_eq(xa_air_v_op_tag(a), sym("var"))):
                vx = xa_air_v_op_arg1(a)
                if ((vx + ":" + lk) in um):
                    return 1
                else:
                    ai = def_m.get(vx)
                    ge_false = (
                        (
                            (
                                (
                                    lambda x0, x1:
                                        (
                                            (
                                                al_equal(x1, b) and
                                                (
                                                    al_eq(xa_air_v_op_tag(x0), sym("var")) and
                                                    al_bool((("ge:" + (xa_air_v_op_arg1(x0) + (":" + lk))) in um))
                                                )
                                            ) or
                                            (
                                                al_equal(x0, b) and
                                                (
                                                    al_eq(xa_air_v_op_tag(x1), sym("var")) and
                                                    al_bool((("ge:" + (xa_air_v_op_arg1(x1) + (":" + lk))) in um))
                                                )
                                            )
                                        )
                                )(nth(0, xa_air_inst_args(ai)), nth(1, xa_air_inst_args(ai)))
                                if al_num_eq(xa_list_len(xa_air_inst_args(ai)), 2)
                                else None
                            )
                            if al_equal(str(xa_air_inst_op(ai)), "l.add")
                            else None
                        )
                        if (not (ai is None))
                        else None
                    )
                    if al_truthy(ge_false):
                        return 0
                    else:
                        bo = xa_air_r2_base_off(vx, def_m)
                        w = wm.get((head(bo) + ":" + lk))
                        if ((not (w is None)) and al_num_eq(head(w), 0) and (tail(bo) >= 0) and (tail(bo) <= tail(w))):
                            return 1
                        else:
                            return -1
            else:
                return -1
        elif (al_equal(op, "l.lt") or al_equal(op, "l.le") or al_equal(op, "l.gt") or al_equal(op, "l.ge")):
            ia = xa_air_r2_op_iv(a, rm)
            ib = xa_air_r2_op_iv(b, rm)
            if ((ia is None) or (ib is None)):
                return -1
            else:
                l0 = head(ia)
                h0 = tail(ia)
                l1 = head(ib)
                h1 = tail(ib)
                if al_equal(op, "l.lt"):
                    if ((not (h0 is None)) and (not (l1 is None)) and (h0 < l1)):
                        return 1
                    elif ((not (l0 is None)) and (not (h1 is None)) and (l0 >= h1)):
                        return 0
                    else:
                        return -1
                elif al_equal(op, "l.le"):
                    if ((not (h0 is None)) and (not (l1 is None)) and (h0 <= l1)):
                        return 1
                    elif ((not (l0 is None)) and (not (h1 is None)) and (l0 > h1)):
                        return 0
                    else:
                        return -1
                elif al_equal(op, "l.gt"):
                    if ((not (l0 is None)) and (not (h1 is None)) and (l0 > h1)):
                        return 1
                    elif ((not (h0 is None)) and (not (l1 is None)) and (h0 <= l1)):
                        return 0
                    else:
                        return -1
                else:
                    if ((not (l0 is None)) and (not (h1 is None)) and (l0 >= h1)):
                        return 1
                    elif ((not (h0 is None)) and (not (l1 is None)) and (h0 < l1)):
                        return 0
                    else:
                        return -1
        else:
            return -1

# Rewrite instructions of one block under `(rm um wm)`, updating `rm` with freshly defined intervals.
# local
def xa_air_r2_dom_insts(insts: list[Any], i: int, n: int, rm, um, wm, len_m, def_m, vt, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), rm, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dty = (str(xa_air_v_dst_type(head(ds))) if al_truthy(one) else "")
        ev = (
            xa_air_r2_eval_cmp(op, as_, rm, um, wm, len_m, def_m)
            if (al_truthy(one) and al_equal(dty, "b1"))
            else -1
        )
        if (ev >= 0):
            nins = xa_air_mk_inst(
                ds,
                "l.eq",
                (
                    [[sym("imm-i"), 0], [sym("imm-i"), 0]]
                    if al_num_eq(ev, 1)
                    else [[sym("imm-i"), 0], [sym("imm-i"), 1]]
                ),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r2_dom_insts(insts, al_wrap((i + 1)), n, rm, um, wm, len_m, def_m, vt, cons(nins, acc), True)
        else:
            iv = (xa_air_r2_inst_iv(op, as_, rm, vt) if (al_truthy(one) and al_equal(dty, "i64")) else None)
            rm1 = (rm if (iv is None) else map_put(rm, xa_air_v_dst_name(head(ds)), iv))
            return xa_air_r2_dom_insts(insts, al_wrap((i + 1)), n, rm1, um, wm, len_m, def_m, vt, cons(ins, acc), chg)

# Multi-predecessor `l.ult` parameter intersection (covers Python-style negative-index wrap joins `els_1 + lb_3 -> lb_2(p0)`):
# if `b` has 1 `i64` param `p0`, is not a loop-header/handler, and EVERY incoming edge `p -> b` comes from the true branch
# of `(br (l.ult a_j L) (blk-ref b (a_j)) _)` with the exact same upper bound `L` (`len-m` or small const), then `p0 <u L`!
# local
def xa_air_r2_edge_ult_lim(pblk, bnm, def_m, len_m):
    tm = xa_air_blk_term(pblk)
    if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        tas = xa_air_term_args(tm)
        if ((xa_list_len(tas) < 3) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_equal(str(xa_air_v_op_arg1(nth(1, tas))), bnm)) or
            (al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                al_equal(str(xa_air_v_op_arg1(nth(2, tas))), bnm))):
            return None
        else:
            eargs = nth(2, nth(1, tas))
            ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            cas = (
                xa_air_inst_args(ci)
                if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
                else None
            )
            if (pairp(eargs) and
                (tail(eargs) is None) and
                al_num_eq(xa_list_len(cas), 2) and
                al_equal(head(eargs), nth(0, cas)) and
                (not (xa_air_r2_ult_key(nth(1, cas), len_m) is None))):
                return nth(1, cas)
            else:
                return None

# local
def xa_air_r2_all_preds_ult(ps, blocks, bnm, def_m, len_m, lim):
    if (ps is None):
        return lim
    else:
        l1 = xa_air_r2_edge_ult_lim(al_vec_ref(blocks, head(ps)), bnm, def_m, len_m)
        if (l1 is None):
            return None
        elif (lim is None):
            return xa_air_r2_all_preds_ult(tail(ps), blocks, bnm, def_m, len_m, l1)
        elif al_equal(l1, lim):
            return xa_air_r2_all_preds_ult(tail(ps), blocks, bnm, def_m, len_m, lim)
        else:
            return None

# local
def xa_air_r2_refine_multi(blk, b: int, blocks, preds_m, def_m, len_m, st):
    bps = xa_air_blk_params(blk)
    ps = preds_m.get(b)
    if ((ps is None) or
        (not pairp(bps)) or
        pairp(tail(bps)) or
        (not al_equal(str(xa_air_v_param_type(head(bps))), "i64")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))):
        return st
    else:
        lim = xa_air_r2_all_preds_ult(ps, blocks, str(xa_air_blk_name(blk)), def_m, len_m, None)
        if (lim is None):
            return st
        else:
            return xa_air_r2_add_ult(xa_air_v_param_name(head(bps)), lim, len_m, def_m, nth(0, st), nth(1, st), nth(2, st))

# RPO dominator walk for post-PTW bounds-check & interval folding (resets on handlers & instruction-edge targets).
# local
def xa_air_r2_dom_walk(rpo, blocks, idom, pred_cnt, preds_m, inst_tgts, len_m, def_m, vt, ex_m, edits, chg):
    if (rpo is None):
        return cons(edits, chg)
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        is_h = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
            lambda: al_bool((str(xa_air_blk_name(blk)) in inst_tgts))
        )
        pid = (None if (al_num_eq(b, 0) or al_truthy(is_h)) else idom.get(b))
        pst = (
            [{}, {}, {}]
            if (pid is None)
            else (lambda s: ([{}, {}, {}] if (s is None) else s))(ex_m.get(pid))
        )
        st0 = (xa_air_r2_refine_edge(al_vec_ref(blocks, pid), str(xa_air_blk_name(blk)), len_m, def_m, pst) if ((not (pid is None)) and al_equal(pred_cnt.get(b), 1)) else (xa_air_r2_refine_multi(blk, b, blocks, preds_m, def_m, len_m, pst) if ((not (pid is None)) and (not al_truthy(is_h))) else pst))
        insts = xa_air_blk_insts(blk)
        ir = xa_air_r2_dom_insts(insts, 0, al_len(insts), nth(0, st0), nth(1, st0), nth(2, st0), len_m, def_m, vt, None, None)
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(nth(2, ir))
            else edits
        )
        ex1 = map_put(ex_m, b, [nth(1, ir), nth(1, st0), nth(2, st0)])
        return xa_air_r2_dom_walk(tail(rpo), blocks, idom, pred_cnt, preds_m, inst_tgts, len_m, def_m, vt, ex1, ed1, (chg if al_truthy(chg) else nth(2, ir)))

# Public entry R2-B1: Post-PTW dominator BCE + multi-pred wrap-join BCE + window-interior BCE + s32/non-neg interval folding.
def xa_air_opt_r2_post_dom_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 2):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blocks, blkidx)
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
            pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
            preds_m = xa_air_r2u_preds(blocks, 0, nb, blkidx, {})
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            wr = xa_air_r2_dom_walk(nth(1, pri), blocks, nth(2, pri), pred_cnt, preds_m, inst_tgts, len_m, nth(0, sc), vt, {}, {}, None)
            if (not al_truthy(tail(wr))):
                return fn
            else:
                nblks = xa_air_r2_apply_edits(blocks, 0, nb, head(wr), None)
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks))

def xa_air_r2_apply_edits(blocks: list[Any], b: int, nb: int, edits, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r2_apply_edits(blocks, al_wrap((b + 1)), nb, edits, cons((edits.get(b) if (b in edits) else al_vec_ref(blocks, b)), acc))

# R2-B2: Hoist metadata-free constant `(l.trunc (type i8|i16|i32) (imm-i K))` from single-preheader loop bodies into preheader.
# local
def xa_air_r2_ch_strip(insts: list[Any], i: int, n: int, kept, hoisted):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(kept)), reverse(hoisted))
    else:
        ins = al_vec_ref(insts, i)
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dty = (str(xa_air_v_dst_type(head(ds))) if (pairp(ds) and (tail(ds) is None)) else "")
        if (al_equal(str(xa_air_inst_op(ins)), "l.trunc") and
            al_num_eq(xa_list_len(as_), 2) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            (al_equal(dty, "i8") or al_equal(dty, "i16") or al_equal(dty, "i32")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            return xa_air_r2_ch_strip(insts, al_wrap((i + 1)), n, kept, cons(ins, hoisted))
        else:
            return xa_air_r2_ch_strip(insts, al_wrap((i + 1)), n, cons(ins, kept), hoisted)

# local
def xa_air_r2_ch_scan(blocks: list[Any], b: int, nb: int, idom, pre_m, edits, app_m, chg):
    if (b >= nb):
        return [edits, app_m, chg]
    else:
        pid = idom.get(b)
        pre = (None if (pid is None) else pre_m.get(pid))
        if (pre is None):
            return xa_air_r2_ch_scan(blocks, al_wrap((b + 1)), nb, idom, pre_m, edits, app_m, chg)
        else:
            blk = al_vec_ref(blocks, b)
            r = xa_air_r2_ch_strip(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), None, None)
            if (tail(r) is None):
                return xa_air_r2_ch_scan(blocks, al_wrap((b + 1)), nb, idom, pre_m, edits, app_m, chg)
            else:
                nbk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                return xa_air_r2_ch_scan(blocks, al_wrap((b + 1)), nb, idom, pre_m, map_put(edits, b, nbk), map_put(app_m, pre, xa_append_fast(app_m.get(pre), tail(r))), True)

# local
def xa_air_r2_ch_pre_map(blocks: list[Any], b: int, nb: int, idom, inst_tgts, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        bn = str(xa_air_blk_name(blk))
        ok = (
            (
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                    al_bool((not (bn in inst_tgts)))
                )
                if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))
                else None
            )
            if (b > 0)
            else None
        )
        pb = (idom.get(b) if al_truthy(ok) else None)
        ptm = (None if (pb is None) else xa_air_blk_term(al_vec_ref(blocks, pb)))
        p_ok = (
            al_bool((not (ptm is None))) and
            (
                al_equal(str(xa_air_term_op(ptm)), "jump") and
                (
                    pairp(xa_air_term_args(ptm)) and
                    al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(ptm)))), bn)
                )
            )
        )
        return xa_air_r2_ch_pre_map(blocks, al_wrap((b + 1)), nb, idom, inst_tgts, (map_put(m, b, pb) if al_truthy(p_ok) else m))

def xa_air_opt_r2_const_hoist_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            idom = nth(2, xa_air_opt_blks_pri(blocks, blkidx))
            pre_m = xa_air_r2_ch_pre_map(blocks, 1, nb, idom, xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {}), {})
            if al_num_eq(al_len(pre_m), 0):
                return fn
            else:
                r = xa_air_r2_ch_scan(blocks, 1, nb, idom, pre_m, {}, {}, None)
                if (not al_truthy(nth(2, r))):
                    return fn
                else:
                    return xa_air_opt_rebuild_fn(fn, xa_air_r2_ch_apply(blocks, 0, nb, nth(0, r), nth(1, r), None))

# local
def xa_air_r2_ch_apply(blocks: list[Any], b: int, nb: int, edits, app_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b0 = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        ex = app_m.get(b)
        b1 = (
            b0
            if (ex is None)
            else xa_air_mk_blk(
                b,
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), None)),
                        ex
                    )
                ),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        )
        return xa_air_r2_ch_apply(blocks, al_wrap((b + 1)), nb, edits, app_m, cons(b1, acc))

