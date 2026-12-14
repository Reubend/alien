# [Alien pure view (python) | 314 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Integer key of instruction `i` of block `b` in the per-function action maps.
def xa_air_sroa_key(b, i):
    return al_wrap((al_wrap((b * 1048576)) + i))

# Variable name of a `(var name)` operand, or nil for any other operand.
def xa_air_sroa_vname(op):
    if (pairp(op) and al_eq(head(op), sym("var"))):
        return nth(1, op)
    else:
        return None

# Fixnum payload of an `(imm-i k)` operand, or nil (also for a 64-bit literal outside the fixnum range, so constant
# folding never feeds a BigInt to the `fx*` ops).
def xa_air_sroa_imm_int(op):
    if (pairp(op) and
        al_eq(head(op), sym("imm-i")) and
        numberp(nth(1, op)) and
        (not f64p(nth(1, op))) and
        al_truthy(xa_air_l_fixnum_fits(nth(1, op)))):
        return nth(1, op)
    else:
        return None

# Type string of an `(imm-type T)` operand, or nil.
def xa_air_sroa_imm_type(op):
    if (pairp(op) and al_eq(head(op), sym("imm-type"))):
        return str(nth(1, op))
    else:
        return None

# Single destination name of an instruction, or nil when it has none or several.
def xa_air_sroa_dst1(ins):
    dsts = xa_air_inst_dsts(ins)
    if (pairp(dsts) and (tail(dsts) is None)):
        return xa_air_v_dst_name(head(dsts))
    else:
        return None

# True when a field operand of AIR type `ty` can stand in for a read: a variable, or an immediate one instruction
# rematerializes (`h.const` for `val`, `l.add k 0` for `i64`).
def xa_air_sroa_op_ok_p(op, ty):
    tag = (head(op) if pairp(op) else None)
    if al_eq(tag, sym("var")):
        return True
    elif al_equal(ty, "i64"):
        return al_eq(tag, sym("imm-i"))
    elif al_equal(ty, "val"):
        return (
            al_eq(tag, sym("imm-i")) or
            (al_eq(tag, sym("imm-nil")) or (al_eq(tag, sym("imm-t")) or al_eq(tag, sym("imm-sym"))))
        )
    else:
        return None

# Root record of one candidate: (kind tag hdr slots elems ptr def-key del-keys). `slots` maps a tagged byte offset to
# `(type . operand)`, `elems` holds the pair fields `(car cdr)`, `ptr` names the raw allocation (or nil), `def-key`
# keys the defining instruction and `del-keys` the allocation and its initializing stores.
def xa_air_sroa_mk_root(kind, tag, hdr, slots, elems, ptr, def_key, del_keys):
    return [kind, tag, hdr, slots, elems, ptr, def_key, del_keys]

# Kind name of a root record.
def xa_air_sroa_r_kind(r):
    return nth(0, r)

# Pointer tag of a root record.
def xa_air_sroa_r_tag(r):
    return nth(1, r)

# Header word of a root record (nil for a pair).
def xa_air_sroa_r_hdr(r):
    return nth(2, r)

# Tagged-offset slot map of a root record.
def xa_air_sroa_r_slots(r):
    return nth(3, r)

# Pair fields `(car cdr)` of a root record.
def xa_air_sroa_r_elems(r):
    return nth(4, r)

# Header kind name of a scalar-replaceable raw allocation (raw i64/f64 struct or boxed vector), or nil.
def xa_air_sroa_hdr_kind(hdr):
    k = (hdr & 255)
    if al_num_eq(k, 152):
        return "raw-i64-struct"
    elif al_num_eq(k, 120):
        return "raw-f64-struct"
    elif al_num_eq(k, 104):
        return "vec"
    else:
        return None

# Static result of an `h.is` / `h.check` kind test on a root ('yes, 'no, or nil when undecided), evaluated exactly as
# H-to-L lowers the test (`xa-air-h2l-kind-spec`): a pair has pointer tag 1, every other root pointer tag 5 and the
# header subtag of its kind (so `vec` also holds for a raw struct), and a fresh record is never nil or a number.
def xa_air_sroa_kind_test(r, k):
    spec = xa_air_h2l_kind_spec(k)
    tag = xa_air_sroa_r_tag(r)
    hdr = xa_air_sroa_r_hdr(r)
    sub = (None if (hdr is None) else (hdr & 248))
    if (spec is None):
        return None
    elif al_eq(head(spec), sym("word")):
        return sym("no")
    elif al_eq(head(spec), sym("tag")):
        if al_equal(tail(spec), tag):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(head(spec), sym("subtags")):
        if (al_equal(tag, 5) and (not (sub is None)) and al_truthy(xa_air_sroa_int_in_p(sub, tail(spec)))):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(head(spec), sym("number")):
        return sym("no")
    elif al_eq(head(spec), sym("list")):
        if al_equal(tag, 1):
            return sym("yes")
        else:
            return sym("no")
    else:
        return None

# Static truth of an `h.refine` / `h.check` fact on a root: kind and pointer-tag facts are decided, any other fact is not.
def xa_air_sroa_fact_test(r, f):
    if (pairp(f) and al_equal(head(f), "kind")):
        return xa_air_sroa_kind_test(r, nth(1, f))
    elif (pairp(f) and al_equal(head(f), "tag")):
        if al_equal(nth(1, f), xa_air_sroa_r_tag(r)):
            return sym("yes")
        else:
            return sym("no")
    else:
        return None

# Adds one to `cnt[name]` for each `(var name)` of `ops` (block-reference arguments included) that `keys` holds.
def xa_air_sroa_count_refs(ops, keys, cnt):
    if (ops is None):
        return cnt
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("var")):
            nm = nth(1, op)
            c = cnt.get(nm)
            return xa_air_sroa_count_refs(tail(ops), keys, (map_put(cnt, nm, al_wrap(((0 if (c is None) else c) + 1))) if (nm in keys) else cnt))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_count_refs(xa_append_fast(nth(2, op), tail(ops)), keys, cnt)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_count_refs(cons(nth(2, op), tail(ops)), keys, cnt)
        else:
            return xa_air_sroa_count_refs(tail(ops), keys, cnt)

# Pass A over one block: indexes `l.alloc` results as `name -> (blk idx size hdr)`.
def xa_air_sroa_scan_allocs(insts, i, n, b, allocs):
    if (i >= n):
        return allocs
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        d0 = xa_air_sroa_dst1(ins)
        ok = (
            al_bool((not (d0 is None))) and
            (
                al_equal(str(xa_air_inst_op(ins)), "l.alloc") and
                (
                    al_bool(al_num_eq(xa_list_len(args), 2)) and
                    (
                        al_bool((not (xa_air_sroa_imm_int(nth(0, args)) is None))) and
                        al_bool((not (xa_air_sroa_imm_int(nth(1, args)) is None)))
                    )
                )
            )
        )
        return xa_air_sroa_scan_allocs(insts, al_wrap((i + 1)), n, b, (
            map_put(allocs, d0, [b, i, xa_air_sroa_imm_int(nth(0, args)), xa_air_sroa_imm_int(nth(1, args))])
            if al_truthy(ok)
            else allocs
        ))

# Pass B over one block: for every `l.alloc` pointer, records its `l.store`s `(b i type off val)` and `l.tag`s
# `(b i dst tag)` and counts every reference. Returns `(stores tags refs)`.
def xa_air_sroa_scan_ptr_uses(insts, i, n, b, allocs, st):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        p = (
            xa_air_sroa_vname((head(args) if al_equal(op, "l.tag") else nth(1, args)))
            if pairp(args)
            else None
        )
        hit = (al_bool((not (p is None))) and al_bool((p in allocs)))
        refs = xa_air_sroa_count_refs(args, allocs, nth(2, st))
        stores = (
            map_put(nth(0, st), p, cons(
                [b, i, xa_air_sroa_imm_type(nth(0, args)), xa_air_sroa_imm_int(nth(2, args)), nth(3, args)],
                (nth(0, st)).get(p)
            ))
            if (al_truthy(hit) and
                al_equal(op, "l.store") and
                al_num_eq(xa_list_len(args), 4) and
                (not (xa_air_sroa_imm_type(nth(0, args)) is None)) and
                (not (xa_air_sroa_imm_int(nth(2, args)) is None)))
            else nth(0, st)
        )
        tags = (
            map_put(nth(1, st), p, cons([b, i, xa_air_sroa_dst1(ins), xa_air_sroa_imm_int(nth(1, args))], (nth(1, st)).get(p)))
            if (al_truthy(hit) and
                al_equal(op, "l.tag") and
                al_num_eq(xa_list_len(args), 2) and
                (not (xa_air_sroa_dst1(ins) is None)) and
                (not (xa_air_sroa_imm_int(nth(1, args)) is None)))
            else nth(1, st)
        )
        return xa_air_sroa_scan_ptr_uses(insts, al_wrap((i + 1)), n, b, allocs, [stores, tags, refs])

# Folds a raw allocation's stores into a tagged-offset slot map plus the keys to delete, or nil when a store is not an
# 8-byte aligned in-bounds i64/val/f64 field write between the allocation `ai` and the tag `ti` of block `ab`, writes a
# slot twice, or stores a value no read can rematerialize.
def xa_air_sroa_store_slots(sts, ab, ai, ti, size, tag, slots, dels):
    if (sts is None):
        return cons(slots, dels)
    else:
        s = head(sts)
        ty = nth(2, s)
        off = nth(3, s)
        key = al_wrap((off - tag))
        if (al_num_eq(nth(0, s), ab) and
            (nth(1, s) > ai) and
            (nth(1, s) < ti) and
            (al_equal(ty, "i64") or al_equal(ty, "val") or al_equal(ty, "f64")) and
            (off >= 8) and
            (al_wrap((off + 8)) <= size) and
            al_num_eq((off % 8), 0) and
            (not (key in slots)) and
            al_truthy(xa_air_sroa_op_ok_p(nth(4, s), ty))):
            return xa_air_sroa_store_slots(tail(sts), ab, ai, ti, size, tag, map_put(slots, key, cons(ty, nth(4, s))), cons(xa_air_sroa_key(nth(0, s), nth(1, s)), dels))
        else:
            return None

# Root record `(name . record)` of one tagged raw allocation, or nil when its tag, header, stores or reference count
# (every reference must be one of its own initializing stores or its single `l.tag`) disqualify it.
def xa_air_sroa_alloc_root(p, ainfo, stores, tags, refs):
    tg = tags.get(p)
    sts = stores.get(p)
    nref = refs.get(p)
    ab = nth(0, ainfo)
    ai = nth(1, ainfo)
    size = nth(2, ainfo)
    hdr = nth(3, ainfo)
    kind = xa_air_sroa_hdr_kind(hdr)
    if (pairp(tg) and
        (tail(tg) is None) and
        (not (kind is None)) and
        al_num_eq(nth(3, head(tg)), 5) and
        al_num_eq(nth(0, head(tg)), ab) and
        al_num_eq(al_wrap((hdr // 256)), size) and
        (not (nref is None)) and
        al_num_eq(nref, al_wrap((xa_list_len(sts) + 1)))):
        sr = xa_air_sroa_store_slots(sts, ab, ai, nth(1, head(tg)), size, 5, {}, None)
        if (sr is None):
            return None
        else:
            return cons(
                nth(2, head(tg)),
                xa_air_sroa_mk_root(kind, 5, hdr, head(sr), None, p, xa_air_sroa_key(ab, nth(1, head(tg))), cons(xa_air_sroa_key(ab, ai), tail(sr)))
            )
    else:
        return None

# Element slots of an `h.vec.new` root (element k at tagged offset 11+8k), or nil when an element cannot be read back.
def xa_air_sroa_vec_slots(args, k, slots):
    if (args is None):
        return slots
    elif (not al_truthy(xa_air_sroa_op_ok_p(head(args), "val"))):
        return None
    else:
        return xa_air_sroa_vec_slots(tail(args), al_wrap((k + 1)), map_put(slots, al_wrap((11 + al_wrap((k * 8)))), cons("val", head(args))))

# Root record of a fresh composite value instruction (`h.vec.new` boxed vector or `h.cons` pair), or nil.
def xa_air_sroa_value_root(op, args, key):
    if (al_equal(op, "h.cons") and
        al_num_eq(xa_list_len(args), 2) and
        al_truthy(xa_air_sroa_op_ok_p(nth(0, args), "val")) and
        al_truthy(xa_air_sroa_op_ok_p(nth(1, args), "val"))):
        return xa_air_sroa_mk_root("pair", 1, None, {}, args, None, key, None)
    elif (al_equal(op, "h.vec.new") and pairp(args)):
        n = xa_list_len(args)
        slots = xa_air_sroa_vec_slots(args, 0, map_put({}, 3, cons("i64", [sym("imm-i"), n])))
        if (slots is None):
            return None
        else:
            return xa_air_sroa_mk_root("vec", 5, al_wrap((al_wrap((al_wrap((16 + al_wrap((n * 8)))) * 256)) + 104)), slots, None, None, key, None)
    else:
        return None

# Pass C over one block: collects composite value roots, the `h.refine` / `h.check` forwarding pairs `(dst . src)` and
# `h.const` integer and symbol constants. Returns `(roots names fwds)`.
def xa_air_sroa_scan_values(insts, i, n, b, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        d0 = xa_air_sroa_dst1(ins)
        r = (None if (d0 is None) else xa_air_sroa_value_root(op, args, xa_air_sroa_key(b, i)))
        src = (None if (d0 is None) else (xa_air_sroa_vname(head(args)) if al_equal(op, "h.refine") else (xa_air_sroa_vname(nth(1, args)) if al_equal(op, "h.check") else None)))
        return xa_air_sroa_scan_values(insts, al_wrap((i + 1)), n, b, [
            (nth(0, acc) if (r is None) else map_put(nth(0, acc), d0, r)),
            (nth(1, acc) if (r is None) else cons(d0, nth(1, acc))),
            (nth(2, acc) if (src is None) else cons(cons(d0, src), nth(2, acc)))
        ])

# Adds the raw allocation roots of `ps` (allocation pointer names) to `(roots names fwds)`.
def xa_air_sroa_add_alloc_roots(ps, allocs, st, acc):
    if (ps is None):
        return acc
    else:
        pr = xa_air_sroa_alloc_root(head(ps), allocs.get(head(ps)), nth(0, st), nth(1, st), nth(2, st))
        return xa_air_sroa_add_alloc_roots(tail(ps), allocs, st, (
            acc
            if (pr is None)
            else [map_put(nth(0, acc), head(pr), tail(pr)), cons(head(pr), nth(1, acc)), nth(2, acc)]
        ))

# Discovery pass C over all blocks: composite value roots and forwarding pairs. Returns `(roots names fwds)`.
def xa_air_sroa_values_loop(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_values_loop(blocks, al_wrap((b + 1)), nb, xa_air_sroa_scan_values(insts, 0, al_len(insts), b, acc))

# Discovery pass B over all blocks (terminators included in the reference counts). Returns `(stores tags refs)`.
def xa_air_sroa_ptr_loop(blocks, b, nb, allocs, st):
    if (b >= nb):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        st1 = xa_air_sroa_scan_ptr_uses(insts, 0, al_len(insts), b, allocs, st)
        refs = xa_air_sroa_count_refs(xa_air_term_args(xa_air_blk_term(blk)), allocs, nth(2, st1))
        return xa_air_sroa_ptr_loop(blocks, al_wrap((b + 1)), nb, allocs, [nth(0, st1), nth(1, st1), refs])

# Collects the `l.alloc` pointers of all blocks as `name -> (blk idx size hdr)`.
def xa_air_sroa_allocs_loop(blocks, b, nb, allocs):
    if (b >= nb):
        return allocs
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_allocs_loop(blocks, al_wrap((b + 1)), nb, xa_air_sroa_scan_allocs(insts, 0, al_len(insts), b, allocs))

# Runs candidate discovery over a function's blocks. Returns `(roots names fwds)`.
def xa_air_sroa_discover(blocks, nb):
    acc = xa_air_sroa_values_loop(blocks, 0, nb, [{}, None, None])
    allocs = xa_air_sroa_allocs_loop(blocks, 0, nb, {})
    if al_num_eq(al_len(allocs), 0):
        return acc
    else:
        st = xa_air_sroa_ptr_loop(blocks, 0, nb, allocs, [{}, {}, {}])
        return xa_air_sroa_add_alloc_roots(map_keys(nth(1, st)), allocs, st, acc)

# Records every block-reference target of `ops` (and its argument list) into `inc` (name -> list of arg lists).
def xa_air_sroa_edges(ops, inc):
    if (ops is None):
        return inc
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_edges(tail(ops), map_put(inc, nth(1, op), cons(nth(2, op), inc.get(nth(1, op)))))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_edges(cons(nth(2, op), tail(ops)), inc)
        else:
            return xa_air_sroa_edges(tail(ops), inc)

# Marks block-reference targets of instruction operands (handlers) as ineligible for parameter aliasing.
def xa_air_sroa_inst_targets(insts, i, n, badt):
    if (i >= n):
        return badt
    else:
        return xa_air_sroa_inst_targets(insts, al_wrap((i + 1)), n, xa_air_sroa_mark_edge_targets(xa_air_inst_args(al_vec_ref(insts, i)), badt))

# Adds every block-reference target name of `ops` to the set `badt`.
def xa_air_sroa_mark_edge_targets(ops, badt):
    if (ops is None):
        return badt
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_mark_edge_targets(tail(ops), map_put(badt, nth(1, op), True))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_mark_edge_targets(cons(nth(2, op), tail(ops)), badt)
        else:
            return xa_air_sroa_mark_edge_targets(tail(ops), badt)

# Builds `(inc . badt)`: the terminator edges into each block and the blocks whose parameters may not alias (entry,
# handler blocks and instruction-level targets).
def xa_air_sroa_cfg_loop(blocks, b, nb, inc, badt):
    if (b >= nb):
        return cons(inc, badt)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        badt1 = (
            map_put(badt, xa_air_blk_name(blk), True)
            if (al_num_eq(b, 0) or al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
            else badt
        )
        return xa_air_sroa_cfg_loop(blocks, al_wrap((b + 1)), nb, xa_air_sroa_edges(xa_air_term_args(xa_air_blk_term(blk)), inc), xa_air_sroa_inst_targets(insts, 0, al_len(insts), badt1))

# Forwards aliases through `h.refine` / `h.check` pairs. Returns `(alias . changed)`.
def xa_air_sroa_alias_fwds(fwds, alias, chg):
    if (fwds is None):
        return cons(alias, chg)
    else:
        f = head(fwds)
        r = alias.get(tail(f))
        if ((r is None) or (head(f) in alias)):
            return xa_air_sroa_alias_fwds(tail(fwds), alias, chg)
        else:
            return xa_air_sroa_alias_fwds(tail(fwds), map_put(alias, head(f), r), True)

# Common root of argument `j` over every incoming argument list, or nil when one is missing or not an alias of it.
def xa_air_sroa_common_root(arglists, j, alias, root):
    if (arglists is None):
        return root
    else:
        nm = xa_air_sroa_vname(nth(j, head(arglists)))
        r = (None if (nm is None) else alias.get(nm))
        if ((r is None) or ((not (root is None)) and (not al_equal(r, root)))):
            return None
        else:
            return xa_air_sroa_common_root(tail(arglists), j, alias, r)

# Aliases each parameter of one block whose incoming arguments all alias one root; records it in `pmap`
# (name -> (block . index)). Returns `(alias pmap changed)`.
def xa_air_sroa_alias_bparams(ps, j, bname, arglists, nps, alias, pmap, chg):
    if (ps is None):
        return [alias, pmap, chg]
    else:
        nm = xa_air_v_param_name(head(ps))
        r = (
            None
            if ((nm in alias) or (arglists is None))
            else xa_air_sroa_common_root(arglists, j, alias, None)
        )
        lens_ok = xa_air_sroa_arg_lens_p(arglists, nps)
        if ((not (r is None)) and al_truthy(lens_ok)):
            return xa_air_sroa_alias_bparams(tail(ps), al_wrap((j + 1)), bname, arglists, nps, map_put(alias, nm, r), map_put(pmap, nm, cons(bname, j)), True)
        else:
            return xa_air_sroa_alias_bparams(tail(ps), al_wrap((j + 1)), bname, arglists, nps, alias, pmap, chg)

# True when every incoming argument list has exactly `n` entries.
def xa_air_sroa_arg_lens_p(arglists, n):
    if (arglists is None):
        return True
    elif (not al_num_eq(xa_list_len(head(arglists)), n)):
        return None
    else:
        return xa_air_sroa_arg_lens_p(tail(arglists), n)

# One parameter-aliasing sweep over all eligible blocks. Returns `(alias pmap changed)`.
def xa_air_sroa_alias_blocks(blocks, b, nb, inc, badt, alias, pmap, chg):
    if (b >= nb):
        return [alias, pmap, chg]
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        ps = xa_air_blk_params(blk)
        if ((ps is None) or (bname in badt)):
            return xa_air_sroa_alias_blocks(blocks, al_wrap((b + 1)), nb, inc, badt, alias, pmap, chg)
        else:
            r = xa_air_sroa_alias_bparams(ps, 0, bname, inc.get(bname), xa_list_len(ps), alias, pmap, chg)
            return xa_air_sroa_alias_blocks(blocks, al_wrap((b + 1)), nb, inc, badt, nth(0, r), nth(1, r), nth(2, r))

# Alias fixpoint over forwarding instructions and block parameters (bounded by `fuel` sweeps).
# Returns `(alias . pmap)`, `alias` mapping every alias name (roots included) to its root name.
def xa_air_sroa_alias_fix(blocks, inc, badt, fwds, alias, pmap, fuel: int):
    fr = xa_air_sroa_alias_fwds(fwds, alias, None)
    br = xa_air_sroa_alias_blocks(blocks, 0, al_len(blocks), inc, badt, head(fr), pmap, None)
    if ((fuel > 0) and (al_truthy(tail(fr)) or al_truthy(nth(2, br)))):
        return xa_air_sroa_alias_fix(blocks, inc, badt, fwds, nth(0, br), nth(1, br), al_wrap((fuel - 1)))
    else:
        return cons(nth(0, br), nth(1, br))

# Seeds the alias map with each root naming itself.
def xa_air_sroa_seed_alias(names, alias):
    if (names is None):
        return alias
    else:
        return xa_air_sroa_seed_alias(tail(names), map_put(alias, head(names), head(names)))

# Active root record of an operand (an alias of a root in `good`), or nil.
def xa_air_sroa_op_root(op, ctx, good):
    nm = xa_air_sroa_vname(op)
    rn = (None if (nm is None) else (nth(1, ctx)).get(nm))
    if ((not (rn is None)) and (rn in good)):
        return (nth(0, ctx)).get(rn)
    else:
        return None

# Known i64 integer of an operand (`imm-i` or a propagated i64 constant), or nil.
def xa_air_sroa_ci_of(op, ci):
    k = xa_air_sroa_imm_int(op)
    if (not (k is None)):
        return k
    else:
        nm = xa_air_sroa_vname(op)
        if (nm is None):
            return None
        else:
            return ci.get(nm)

# Known val constant of an operand as `(i . k)` or `(s . name)`, or nil.
def xa_air_sroa_cv_of(op, cv):
    tag = (head(op) if pairp(op) else None)
    if al_eq(tag, sym("imm-i")):
        if (xa_air_sroa_imm_int(op) is None):
            return None
        else:
            return cons(sym("i"), nth(1, op))
    elif al_eq(tag, sym("imm-sym")):
        return cons(sym("s"), str(nth(1, op)))
    elif al_eq(tag, sym("var")):
        return cv.get(nth(1, op))
    else:
        return None

# Exact 2^k for k >= 0 (uses BigInt `*` so shifts >= 60 never wrap 61-bit fixnums).
def xa_air_sroa_pow2(k: int, acc):
    if (k <= 0):
        return acc
    else:
        return xa_air_sroa_pow2(al_wrap((k - 1)), (acc * 2))

# Folds an `l.shr` / `l.and` of a non-negative known 61-bit i64 fixnum by an immediate shift/mask, or nil.
def xa_air_sroa_fold_i64(op, args, ci):
    a = xa_air_sroa_ci_of(nth(0, args), ci)
    k = xa_air_sroa_imm_int(nth(1, args))
    if ((a is None) or (k is None) or (a < 0) or (k < 0)):
        return None
    elif (al_equal(op, "l.shr") and (k < 64)):
        if (k >= 60):
            return 0
        else:
            return (a >> (k & 63))
    elif al_equal(op, "l.and"):
        return (a & k)
    else:
        return None

# Folds an integer comparison of two non-negative known i64 operands to 'true / 'false, or nil.
def xa_air_sroa_fold_cmp(op, args, ci):
    a = xa_air_sroa_ci_of(nth(0, args), ci)
    b = xa_air_sroa_ci_of(nth(1, args), ci)
    if ((a is None) or (b is None) or (a < 0) or (b < 0)):
        return None
    else:
        r = (al_bool(al_num_eq(a, b)) if al_equal(op, "l.eq") else (al_bool((not al_num_eq(a, b))) if al_equal(op, "l.ne") else (al_bool((a >= b)) if (al_equal(op, "l.uge") or al_equal(op, "l.ge")) else (al_bool((a > b)) if (al_equal(op, "l.ugt") or al_equal(op, "l.gt")) else (al_bool((a <= b)) if (al_equal(op, "l.ule") or al_equal(op, "l.le")) else (al_bool((a < b)) if (al_equal(op, "l.ult") or al_equal(op, "l.lt")) else sym("none")))))))
        if al_eq(r, sym("none")):
            return None
        elif al_truthy(r):
            return sym("true")
        else:
            return sym("false")

# Folds a fixnum comparison or identity test of two known val constants to 'true / 'false, or nil.
def xa_air_sroa_fold_vcmp(op, args, cv):
    a = xa_air_sroa_cv_of(nth(0, args), cv)
    b = xa_air_sroa_cv_of(nth(1, args), cv)
    if ((a is None) or (b is None)):
        return None
    elif al_equal(op, "h.eq"):
        if (al_eq(head(a), head(b)) and al_equal(tail(a), tail(b))):
            return sym("true")
        else:
            return sym("false")
    elif (not (al_eq(head(a), sym("i")) and al_eq(head(b), sym("i")))):
        return None
    elif al_equal(op, "h.fx.eq"):
        if al_num_eq(tail(a), tail(b)):
            return sym("true")
        else:
            return sym("false")
    elif al_equal(op, "h.fx.lt"):
        if (tail(a) < tail(b)):
            return sym("true")
        else:
            return sym("false")
    elif al_equal(op, "h.fx.le"):
        if (tail(a) <= tail(b)):
            return sym("true")
        else:
            return sym("false")
    elif al_equal(op, "h.fx.gt"):
        if (tail(a) > tail(b)):
            return sym("true")
        else:
            return sym("false")
    elif al_equal(op, "h.fx.ge"):
        if (tail(a) >= tail(b)):
            return sym("true")
        else:
            return sym("false")
    else:
        return None

# Field operand a read of root `r` yields, or nil: `l.load` (type `ty`, tagged offset), `h.car` / `h.cdr`, or
# `h.vec.ref` with a known non-negative index. A header read is resolved separately.
def xa_air_sroa_field_op(r, op, args, ci, cv):
    if al_equal(op, "l.load"):
        ty = xa_air_sroa_imm_type(nth(0, args))
        off = xa_air_sroa_imm_int(nth(2, args))
        s = (
            None
            if ((ty is None) or (off is None) or (not al_num_eq(xa_list_len(args), 3)))
            else xa_air_sroa_r_slots(r).get(off)
        )
        if (pairp(s) and al_equal(head(s), ty)):
            return tail(s)
        else:
            return None
    elif (al_equal(op, "h.car") and al_equal(xa_air_sroa_r_kind(r), "pair")):
        return nth(0, xa_air_sroa_r_elems(r))
    elif (al_equal(op, "h.cdr") and al_equal(xa_air_sroa_r_kind(r), "pair")):
        return nth(1, xa_air_sroa_r_elems(r))
    elif (al_equal(op, "h.vec.ref") and
        al_equal(xa_air_sroa_r_kind(r), "vec") and
        al_num_eq(xa_list_len(args), 2)):
        kc = xa_air_sroa_cv_of(nth(1, args), cv)
        k = (tail(kc) if (pairp(kc) and al_eq(head(kc), sym("i"))) else None)
        s = (
            None
            if ((k is None) or (k < 0))
            else xa_air_sroa_r_slots(r).get(al_wrap((11 + al_wrap((k * 8)))))
        )
        if (pairp(s) and al_equal(head(s), "val")):
            return tail(s)
        else:
            return None
    else:
        return None

# True when an `l.load` of root `r` reads its header word.
def xa_air_sroa_hdr_load_p(r, args):
    return (
        al_bool((not (xa_air_sroa_r_hdr(r) is None))) and
        (
            al_bool(al_num_eq(xa_list_len(args), 3)) and
            (
                al_equal(xa_air_sroa_imm_type(nth(0, args)), "i64") and
                al_equal(xa_air_sroa_imm_int(nth(2, args)), al_wrap((0 - xa_air_sroa_r_tag(r))))
            )
        )
    )

# Vector length of an active vector root, from its length slot, or nil.
def xa_air_sroa_vec_len(r):
    s = xa_air_sroa_r_slots(r).get(3)
    if (al_equal(xa_air_sroa_r_kind(r), "vec") and pairp(s) and al_equal(head(s), "i64")):
        return xa_air_sroa_imm_int(tail(s))
    else:
        return None

# Records the constant facts one instruction defines given the active roots: header and field reads, kind tests,
# vector lengths and the comparisons over them. Returns `(ci cv cb)`.
def xa_air_sroa_const_inst(ins, ctx, good, cs):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    d0 = xa_air_sroa_dst1(ins)
    ci = nth(0, cs)
    cv = nth(1, cs)
    cb = nth(2, cs)
    r0 = (xa_air_sroa_op_root(head(args), ctx, good) if pairp(args) else None)
    r1 = (xa_air_sroa_op_root(nth(1, args), ctx, good) if (pairp(args) and pairp(tail(args))) else None)
    if ((d0 is None) or (d0 in ci) or (d0 in cv) or (d0 in cb)):
        return cs
    elif al_equal(op, "h.const"):
        c = xa_air_sroa_cv_of(head(args), cv)
        if (c is None):
            return cs
        else:
            return [ci, map_put(cv, d0, c), cb]
    elif ((not (r1 is None)) and al_equal(op, "l.load") and al_truthy(xa_air_sroa_hdr_load_p(r1, args))):
        return [map_put(ci, d0, xa_air_sroa_r_hdr(r1)), cv, cb]
    elif ((not (r1 is None)) and al_equal(op, "l.load")):
        f = xa_air_sroa_field_op(r1, op, args, ci, cv)
        ty = xa_air_sroa_imm_type(nth(0, args))
        if (f is None):
            return cs
        elif al_equal(ty, "i64"):
            k = xa_air_sroa_ci_of(f, ci)
            if (k is None):
                return cs
            else:
                return [map_put(ci, d0, k), cv, cb]
        elif al_equal(ty, "val"):
            c = xa_air_sroa_cv_of(f, cv)
            if (c is None):
                return cs
            else:
                return [ci, map_put(cv, d0, c), cb]
        else:
            return cs
    elif ((not (r1 is None)) and
        al_equal(op, "h.is") and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))):
        k = xa_air_sroa_kind_test(r1, str(nth(1, head(args))))
        if (k is None):
            return cs
        else:
            return [ci, cv, map_put(cb, d0, (sym("true") if al_eq(k, sym("yes")) else sym("false")))]
    elif ((not (r0 is None)) and al_equal(op, "h.null?")):
        return [ci, cv, map_put(cb, d0, sym("false"))]
    elif ((not (r0 is None)) and al_equal(op, "h.vec.len")):
        n = xa_air_sroa_vec_len(r0)
        if (n is None):
            return cs
        else:
            return [ci, map_put(cv, d0, cons(sym("i"), n)), cb]
    elif ((not (r0 is None)) and
        (al_equal(op, "h.car") or al_equal(op, "h.cdr") or al_equal(op, "h.vec.ref"))):
        f = xa_air_sroa_field_op(r0, op, args, ci, cv)
        c = (None if (f is None) else xa_air_sroa_cv_of(f, cv))
        if (c is None):
            return cs
        else:
            return [ci, map_put(cv, d0, c), cb]
    elif (al_equal(op, "l.shr") or al_equal(op, "l.and")):
        k = xa_air_sroa_fold_i64(op, args, ci)
        if (k is None):
            return cs
        else:
            return [map_put(ci, d0, k), cv, cb]
    elif ((al_len(op) > 2) and al_equal(al_sub(op, 0, 2), "l.") and al_num_eq(xa_list_len(args), 2)):
        t1 = xa_air_sroa_fold_cmp(op, args, ci)
        if (t1 is None):
            return cs
        else:
            return [ci, cv, map_put(cb, d0, t1)]
    elif ((al_len(op) > 2) and al_equal(al_sub(op, 0, 2), "h.") and al_num_eq(xa_list_len(args), 2)):
        t1 = xa_air_sroa_fold_vcmp(op, args, cv)
        if (t1 is None):
            return cs
        else:
            return [ci, cv, map_put(cb, d0, t1)]
    else:
        return cs

# Constant sweep over one block's instructions.
def xa_air_sroa_const_insts(insts, i, n, ctx, good, cs):
    if (i >= n):
        return cs
    else:
        return xa_air_sroa_const_insts(insts, al_wrap((i + 1)), n, ctx, good, xa_air_sroa_const_inst(al_vec_ref(insts, i), ctx, good, cs))

# Constant sweeps over all blocks, repeated (bounded by `fuel`) until no new fact appears. Returns `(ci cv cb)`.
def xa_air_sroa_consts(blocks, b, nb, ctx, good, cs, fuel: int, n0: int):
    if (b >= nb):
        n1 = al_wrap((al_len(nth(0, cs)) + al_wrap((al_len(nth(1, cs)) + al_len(nth(2, cs))))))
        if ((fuel > 0) and (not al_num_eq(n1, n0))):
            return xa_air_sroa_consts(blocks, 0, nb, ctx, good, cs, al_wrap((fuel - 1)), n1)
        else:
            return cs
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_consts(blocks, al_wrap((b + 1)), nb, ctx, good, xa_air_sroa_const_insts(insts, 0, al_len(insts), ctx, good, cs), fuel, n0)

# Successor block names of one block under the decided branches of `cb` (instruction-level targets included).
def xa_air_sroa_succ_names(blk, cb):
    term = xa_air_opt_cfold_term(xa_air_blk_term(blk), cb)
    insts = xa_air_blk_insts(blk)
    return xa_air_sroa_inst_succs(insts, 0, al_len(insts), xa_air_sroa_edge_names(xa_air_term_args(term), None))

# Appends the instruction-level block-reference targets of `insts` to `acc`.
def xa_air_sroa_inst_succs(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_sroa_inst_succs(insts, al_wrap((i + 1)), n, xa_air_sroa_edge_names(xa_air_inst_args(al_vec_ref(insts, i)), acc))

# Prepends the block-reference target names of `ops` to `acc`.
def xa_air_sroa_edge_names(ops, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_edge_names(tail(ops), cons(nth(1, op), acc))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_edge_names(cons(nth(2, op), tail(ops)), acc)
        else:
            return xa_air_sroa_edge_names(tail(ops), acc)

# Worklist reachability from the entry block over decided edges. Returns the set of reachable block names.
def xa_air_sroa_reach(work, blocks, blkidx, cb, seen):
    if (work is None):
        return seen
    else:
        nm = head(work)
        if (nm in seen):
            return xa_air_sroa_reach(tail(work), blocks, blkidx, cb, seen)
        else:
            bi = blkidx.get(nm)
            if (bi is None):
                return xa_air_sroa_reach(tail(work), blocks, blkidx, cb, seen)
            else:
                return xa_air_sroa_reach(xa_append_fast(xa_air_sroa_succ_names(al_vec_ref(blocks, bi), cb), tail(work)), blocks, blkidx, cb, map_put(seen, nm, True))

# Positions of the operands of `args` that alias an active root, as a list of `(pos . root-name)`. An alias nested in
# a `blk-ref` or `sw-arm` operand (an `h.case` target argument) gets position -1, which no use action accepts.
def xa_air_sroa_alias_args(args, j, ctx, good, acc):
    if (args is None):
        return acc
    else:
        op = head(args)
        tag = (head(op) if pairp(op) else None)
        nm = xa_air_sroa_vname(op)
        rn = (None if (nm is None) else (nth(1, ctx)).get(nm))
        return xa_air_sroa_alias_args(tail(args), al_wrap((j + 1)), ctx, good, (xa_air_sroa_alias_nested([op], ctx, good, acc) if (al_eq(tag, sym("blk-ref")) or al_eq(tag, sym("sw-arm"))) else (cons(cons(j, rn), acc) if ((not (rn is None)) and (rn in good)) else acc)))

# Worklist walk of nested `blk-ref` / `sw-arm` operands: every active alias found is recorded at position -1.
def xa_air_sroa_alias_nested(ops, ctx, good, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        nm = xa_air_sroa_vname(op)
        rn = (None if (nm is None) else (nth(1, ctx)).get(nm))
        if al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_alias_nested(xa_append_fast(nth(2, op), tail(ops)), ctx, good, acc)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_alias_nested(cons(nth(2, op), tail(ops)), ctx, good, acc)
        elif ((not (rn is None)) and (rn in good)):
            return xa_air_sroa_alias_nested(tail(ops), ctx, good, cons(cons(-1, rn), acc))
        else:
            return xa_air_sroa_alias_nested(tail(ops), ctx, good, acc)

# Marks every root of a `(pos . root)` list bad.
def xa_air_sroa_mark_bad(hits, bad):
    if (hits is None):
        return bad
    else:
        return xa_air_sroa_mark_bad(tail(hits), map_put(bad, tail(head(hits)), True))

# Rewrite action for one use of root `r` at operand `pos` of instruction `ins`, or nil when the use escapes:
# 'del (a decided forwarding check whose result `alias` maps to the same root `rn`), `(rep inst)` or
# `(val dst type operand)` for a field read.
def xa_air_sroa_use_action(r, rn, pos, ins, cs, alias):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    src = xa_air_inst_src(ins)
    ci = nth(0, cs)
    cv = nth(1, cs)
    if (pos < 0):
        return None
    elif (not (pairp(dsts) and (tail(dsts) is None))):
        return None
    elif ((al_equal(op, "h.refine") or al_equal(op, "h.check")) and
        (not al_equal(alias.get(xa_air_v_dst_name(head(dsts))), rn))):
        return None
    elif (al_equal(op, "h.refine") and
        al_num_eq(pos, 0) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-fact"))):
        if al_eq(xa_air_sroa_fact_test(r, nth(1, nth(1, args))), sym("yes")):
            return sym("del")
        else:
            return None
    elif (al_equal(op, "h.check") and
        al_num_eq(pos, 1) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))):
        if al_eq(xa_air_sroa_kind_test(r, str(nth(1, head(args)))), sym("yes")):
            return sym("del")
        else:
            return None
    elif (al_equal(op, "h.is") and
        al_num_eq(pos, 1) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))):
        k = xa_air_sroa_kind_test(r, str(nth(1, head(args))))
        if (k is None):
            return None
        else:
            return [sym("rep"), xa_air_opt_h_b1_fold_inst(dsts, src, None, al_eq(k, sym("yes")))]
    elif (al_equal(op, "h.null?") and al_num_eq(pos, 0)):
        return [sym("rep"), xa_air_opt_h_b1_fold_inst(dsts, src, None, None)]
    elif (al_equal(op, "l.load") and al_num_eq(pos, 1) and al_truthy(xa_air_sroa_hdr_load_p(r, args))):
        return [
            sym("rep"),
            xa_air_mk_inst(
                dsts,
                "l.add",
                [[sym("imm-i"), xa_air_sroa_r_hdr(r)], [sym("imm-i"), 0]],
                None,
                src,
                None
            )
        ]
    elif (al_equal(op, "h.vec.len") and al_num_eq(pos, 0) and (not (xa_air_sroa_vec_len(r) is None))):
        c = [sym("imm-i"), xa_air_sroa_vec_len(r)]
        return [sym("rep"), xa_air_mk_inst(dsts, "h.const", [c], ["fix"], src, None)]
    elif ((al_equal(op, "l.load") and al_num_eq(pos, 1)) or
        (al_num_eq(pos, 0) and
            (al_equal(op, "h.car") or al_equal(op, "h.cdr") or al_equal(op, "h.vec.ref")))):
        f = xa_air_sroa_field_op(r, op, args, ci, cv)
        ty = (xa_air_sroa_imm_type(nth(0, args)) if al_equal(op, "l.load") else "val")
        if (f is None):
            return None
        else:
            return [sym("val"), xa_air_v_dst_name(head(dsts)), ty, f]
    else:
        return None

# Classifies the instructions of one reachable block. Returns `(bad acts)`, `acts` mapping a root name to its list of
# `(key . action)`.
def xa_air_sroa_classify_insts(insts, i, n, b, ctx, good, cs, bad, acts):
    if (i >= n):
        return [bad, acts]
    else:
        ins = al_vec_ref(insts, i)
        hits = xa_air_sroa_alias_args(xa_air_inst_args(ins), 0, ctx, good, None)
        if (hits is None):
            return xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, bad, acts)
        elif pairp(tail(hits)):
            return xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, xa_air_sroa_mark_bad(hits, bad), acts)
        else:
            rn = tail(head(hits))
            a = xa_air_sroa_use_action((nth(0, ctx)).get(rn), rn, head(head(hits)), ins, cs, nth(1, ctx))
            if (a is None):
                return xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, map_put(bad, rn, True), acts)
            else:
                return xa_air_sroa_classify_insts(insts, al_wrap((i + 1)), n, b, ctx, good, cs, bad, map_put(acts, rn, cons(cons(xa_air_sroa_key(b, i), a), acts.get(rn))))

# Checks the block-reference arguments of a reachable terminator: an active alias may only flow into a parameter that
# aliases the same root. Returns the updated bad set.
def xa_air_sroa_classify_edge(bname, args, j, ctx, good, bad):
    if (args is None):
        return bad
    else:
        nm = xa_air_sroa_vname(head(args))
        rn = (None if (nm is None) else (nth(1, ctx)).get(nm))
        pn = xa_air_sroa_param_name_at(ctx, bname, j)
        ok = (
            True
            if (rn is None)
            else (
                True
                if (not (rn in good))
                else (
                    True
                    if ((not (pn is None)) and (pn in nth(4, ctx)) and al_equal((nth(1, ctx)).get(pn), rn))
                    else xa_air_sroa_grp_edge_p(ctx, good, pn, rn)
                )
            )
        )
        return xa_air_sroa_classify_edge(bname, tail(args), al_wrap((j + 1)), ctx, good, (bad if al_truthy(ok) else map_put(bad, rn, True)))

# True when root `rn` may flow into active phi-group parameter `pn`: a parameter or feeding root of the same group.
def xa_air_sroa_grp_edge_p(ctx, good, pn, rn):
    gid = (None if (pn is None) else (nth(6, ctx)).get(pn))
    return (
        (
            (
                True
                if al_equal((nth(6, ctx)).get(rn), gid)
                else xa_air_sroa_int_in_p(gid, (nth(7, ctx)).get(rn))
            )
            if (pn in good)
            else None
        )
        if (not (gid is None))
        else None
    )

# Name of parameter `j` of block `bname`, or nil.
def xa_air_sroa_param_name_at(ctx, bname, j):
    bi = (nth(3, ctx)).get(bname)
    if (bi is None):
        return None
    else:
        p = nth(j, xa_air_blk_params(al_vec_ref(nth(2, ctx), bi)))
        if (p is None):
            return None
        else:
            return xa_air_v_param_name(p)

# Checks all operands of a reachable terminator (decided branches folded first): a direct alias operand escapes.
def xa_air_sroa_classify_term(ops, ctx, good, bad):
    if (ops is None):
        return bad
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_classify_term(tail(ops), ctx, good, xa_air_sroa_classify_edge(nth(1, op), nth(2, op), 0, ctx, good, bad))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_classify_term(cons(nth(2, op), tail(ops)), ctx, good, bad)
        else:
            return xa_air_sroa_classify_term(tail(ops), ctx, good, xa_air_sroa_mark_bad(xa_air_sroa_alias_args([op], 0, ctx, good, None), bad))

# Classifies every reachable block. Returns `(bad acts)`.
def xa_air_sroa_classify(blocks, b, nb, ctx, good, cs, reach, bad, acts):
    if (b >= nb):
        return [bad, acts]
    else:
        blk = al_vec_ref(blocks, b)
        if (not (xa_air_blk_name(blk) in reach)):
            return xa_air_sroa_classify(blocks, al_wrap((b + 1)), nb, ctx, good, cs, reach, bad, acts)
        else:
            insts = xa_air_blk_insts(blk)
            r = xa_air_sroa_classify_insts(insts, 0, al_len(insts), b, ctx, good, cs, bad, acts)
            term = xa_air_opt_cfold_term(xa_air_blk_term(blk), nth(2, cs))
            bad2 = xa_air_sroa_classify_term(xa_air_term_args(term), ctx, good, nth(0, r))
            return xa_air_sroa_classify(blocks, al_wrap((b + 1)), nb, ctx, good, cs, reach, bad2, nth(1, r))

# Removes the roots of `names` that `bad` holds from the active set. Returns `(good . removed-any)`.
def xa_air_sroa_drop_bad(names, bad, good, chg):
    if (names is None):
        return cons(good, chg)
    elif ((head(names) in bad) and (head(names) in good)):
        return xa_air_sroa_drop_bad(tail(names), bad, map_del(good, head(names)), True)
    else:
        return xa_air_sroa_drop_bad(tail(names), bad, good, chg)

# Shrinks the active root set to a fixed point: constant facts and reachability come from the active roots only, and a
# root with an escaping use in a reachable block leaves the set. Returns `(good cs reach acts)`.
def xa_air_sroa_solve(ctx, good, fuel: int):
    blocks = nth(2, ctx)
    nb = al_len(blocks)
    cs = xa_air_sroa_consts(blocks, 0, nb, ctx, good, [{}, {}, {}], 6, 0)
    reach = xa_air_sroa_reach([xa_air_blk_name(blocks[0])], blocks, nth(3, ctx), nth(2, cs), {})
    cr = xa_air_sroa_classify(blocks, 0, nb, ctx, good, cs, reach, {}, {})
    dr = xa_air_sroa_drop_bad(nth(5, ctx), nth(0, cr), good, None)
    gp = xa_air_sroa_grp_prop(map_keys(nth(8, ctx)), nth(8, ctx), head(dr), None)
    chg = al_or(tail(dr), lambda: tail(gp))
    if (al_truthy(chg) and (fuel > 0) and (al_len(head(gp)) > 0)):
        return xa_air_sroa_solve(ctx, head(gp), al_wrap((fuel - 1)))
    else:
        return [({} if al_truthy(chg) else good), cs, reach, nth(1, cr)]

# Drops every parameter of a phi group that has a parameter or feeding root outside the active set. Returns
# `(good . removed-any)`.
def xa_air_sroa_grp_prop(gids, gmem, good, chg):
    if (gids is None):
        return cons(good, chg)
    else:
        m = gmem.get(head(gids))
        dead = (
            al_bool((not al_truthy(xa_air_sroa_all_in_p(head(m), good)))) or
            al_bool((not al_truthy(xa_air_sroa_all_in_p(tail(m), good))))
        )
        live = xa_air_sroa_any_in_p(head(m), good)
        if (al_truthy(dead) and al_truthy(live)):
            return xa_air_sroa_grp_prop(tail(gids), gmem, xa_air_sroa_del_all(head(m), good), True)
        else:
            return xa_air_sroa_grp_prop(tail(gids), gmem, good, chg)

# True when the set `s` holds every name of `xs`.
def xa_air_sroa_all_in_p(xs, s):
    if (xs is None):
        return True
    elif (not (head(xs) in s)):
        return None
    else:
        return xa_air_sroa_all_in_p(tail(xs), s)

# True when the set `s` holds some name of `xs`.
def xa_air_sroa_any_in_p(xs, s):
    if (xs is None):
        return None
    elif (head(xs) in s):
        return True
    else:
        return xa_air_sroa_any_in_p(tail(xs), s)

# Removes every name of `xs` from the set `s`.
def xa_air_sroa_del_all(xs, s):
    if (xs is None):
        return s
    else:
        return xa_air_sroa_del_all(tail(xs), (map_del(s, head(xs)) if (head(xs) in s) else s))

# Builds the rewrite tables of the surviving roots: `(act subst dead drop)` with `act` (key -> action), `subst`
# (field read dst -> variable), `dead` (alias names) and `drop` (block name -> dropped parameter indices).
def xa_air_sroa_plan(names, ctx, good, acts, tbl):
    if (names is None):
        return tbl
    else:
        rn = head(names)
        if (not (rn in good)):
            return xa_air_sroa_plan(tail(names), ctx, good, acts, tbl)
        else:
            r = (nth(0, ctx)).get(rn)
            act0 = xa_air_sroa_plan_dels(cons(nth(6, r), nth(7, r)), nth(0, tbl))
            st = xa_air_sroa_plan_acts(acts.get(rn), act0, nth(1, tbl))
            return xa_air_sroa_plan(tail(names), ctx, good, acts, [head(st), tail(st), nth(2, tbl), nth(3, tbl)])

# Marks the defining, allocation and store instruction keys of a surviving root for deletion.
def xa_air_sroa_plan_dels(keys, act):
    if (keys is None):
        return act
    elif (head(keys) is None):
        return xa_air_sroa_plan_dels(tail(keys), act)
    else:
        return xa_air_sroa_plan_dels(tail(keys), map_put(act, head(keys), sym("del")))

# Adds one root's use actions to `act`, routing variable field reads into `subst`. Returns `(act . subst)`.
def xa_air_sroa_plan_acts(as_, act, subst):
    if (as_ is None):
        return cons(act, subst)
    else:
        k = head(head(as_))
        a = tail(head(as_))
        if (pairp(a) and al_eq(head(a), sym("val")) and al_eq(xa_air_v_op_tag(nth(3, a)), sym("var"))):
            return xa_air_sroa_plan_acts(tail(as_), map_put(act, k, sym("del")), map_put(subst, nth(1, a), nth(3, a)))
        else:
            return xa_air_sroa_plan_acts(tail(as_), map_put(act, k, a), subst)

# Collects the dead alias names and dropped block parameters of the surviving roots by walking the alias names.
def xa_air_sroa_plan_aliases(anames, ctx, good, dead, drop):
    if (anames is None):
        return cons(dead, drop)
    else:
        nm = head(anames)
        rn = (nth(1, ctx)).get(nm)
        pp = (nth(4, ctx)).get(nm)
        if (not (rn in good)):
            return xa_air_sroa_plan_aliases(tail(anames), ctx, good, dead, drop)
        else:
            return xa_air_sroa_plan_aliases(tail(anames), ctx, good, map_put(dead, nm, True), (drop if (pp is None) else map_put(drop, head(pp), cons(tail(pp), drop.get(head(pp))))))

# Resolves an operand through the substitution map (bounded chain walk).
def xa_air_sroa_resolve(op, subst, fuel: int):
    nm = xa_air_sroa_vname(op)
    rep = (None if (nm is None) else subst.get(nm))
    if ((rep is None) or (fuel <= 0)):
        return op
    else:
        return xa_air_sroa_resolve(rep, subst, al_wrap((fuel - 1)))

# True when integer `j` occurs in list `xs`.
def xa_air_sroa_int_in_p(j, xs):
    if (xs is None):
        return None
    elif al_num_eq(head(xs), j):
        return True
    else:
        return xa_air_sroa_int_in_p(j, tail(xs))

# Substitutes operands under the plan `tbl`, dropping or expanding the arguments of removed or split parameters.
def xa_air_sroa_subst_ops(ops, tbl, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        return xa_air_sroa_subst_ops(tail(ops), tbl, cons(
            (xa_air_sroa_resolve(op, nth(1, tbl), 64) if al_eq(tag, sym("var")) else (xa_air_sroa_subst_blk_ref(op, tbl) if al_eq(tag, sym("blk-ref")) else ([sym("sw-arm"), nth(1, op), xa_air_sroa_subst_blk_ref(nth(2, op), tbl)] if (al_eq(tag, sym("sw-arm")) and al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) else op))),
            acc
        ))

# Block reference with the arguments of its target's removed parameters dropped, split ones expanded, rest substituted.
def xa_air_sroa_subst_blk_ref(op, tbl):
    return [
        sym("blk-ref"),
        nth(1, op),
        xa_air_sroa_drop_args(nth(2, op), 0, (nth(3, tbl)).get(nth(1, op)), (nth(4, tbl)).get(nth(1, op)), tbl, None)
    ]

# Block-reference argument list without the dropped indices `dj`, split indices `sp` expanded, the rest substituted.
def xa_air_sroa_drop_args(args, j, dj, sp, tbl, acc):
    se = (None if (args is None) else xa_air_sroa_assq(j, sp))
    if (args is None):
        return reverse(acc)
    elif al_truthy(xa_air_sroa_int_in_p(j, dj)):
        return xa_air_sroa_drop_args(tail(args), al_wrap((j + 1)), dj, sp, tbl, acc)
    elif (not (se is None)):
        return xa_air_sroa_drop_args(tail(args), al_wrap((j + 1)), dj, sp, tbl, xa_air_sroa_expand(head(args), tail(se), tbl, acc))
    else:
        return xa_air_sroa_drop_args(tail(args), al_wrap((j + 1)), dj, sp, tbl, cons(xa_air_sroa_resolve(head(args), nth(1, tbl), 64), acc))

# Entry `(j . specs)` of a split list, or nil.
def xa_air_sroa_assq(j, sp):
    if (sp is None):
        return None
    elif al_num_eq(head(head(sp)), j):
        return head(sp)
    else:
        return xa_air_sroa_assq(j, tail(sp))

# Pushes the field operands (spec order) of the root an argument into a split parameter aliases onto `acc`.
def xa_air_sroa_expand(op, specs, tbl, acc):
    if (specs is None):
        return acc
    else:
        ctx = nth(5, tbl)
        r = (nth(0, ctx)).get((nth(1, ctx)).get(xa_air_sroa_vname(op)))
        k = nth(0, head(specs))
        f = (nth(0, xa_air_sroa_r_elems(r)) if al_num_eq(k, -1) else (nth(1, xa_air_sroa_r_elems(r)) if al_num_eq(k, -2) else tail(xa_air_sroa_r_slots(r).get(k))))
        return xa_air_sroa_expand(op, tail(specs), tbl, cons(xa_air_sroa_resolve(f, nth(1, tbl), 64), acc))

# Facts with `len-of` references renamed through `subst` and dropped when they name a dead alias or a non-variable.
def xa_air_sroa_facts(facts, subst, dead, acc):
    if (facts is None):
        return reverse(acc)
    else:
        f = head(facts)
        if (pairp(f) and al_equal(head(f), "len-of") and pairp(tail(f))):
            rep = xa_air_sroa_resolve([sym("var"), nth(1, f)], subst, 64)
            return xa_air_sroa_facts(tail(facts), subst, dead, (
                acc
                if ((not al_eq(head(rep), sym("var"))) or (nth(1, rep) in dead))
                else cons(["len-of", nth(1, rep)], acc)
            ))
        else:
            return xa_air_sroa_facts(tail(facts), subst, dead, cons(f, acc))

# Materializes a non-variable field operand read into `dst` of type `ty` (`h.const` or `l.add k 0`).
def xa_air_sroa_remat(dst, ty, op, src):
    if al_equal(ty, "i64"):
        return xa_air_mk_inst([[dst, "i64"]], "l.add", [op, [sym("imm-i"), 0]], None, src, None)
    else:
        return xa_air_mk_inst([[dst, "val"]], "h.const", [op], None, src, None)

# Rewrites one block's instructions under the plan. Returns the new instruction list (reversed in `acc`).
def xa_air_sroa_rw_insts(insts, i, n, b, tbl, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        a = (nth(0, tbl)).get(xa_air_sroa_key(b, i))
        subst = nth(1, tbl)
        if al_eq(a, sym("del")):
            return xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, acc)
        elif (pairp(a) and al_eq(head(a), sym("rep"))):
            return xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, cons(nth(1, a), acc))
        elif (pairp(a) and al_eq(head(a), sym("val"))):
            return xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, cons(
                xa_air_sroa_remat(nth(1, a), nth(2, a), xa_air_sroa_resolve(nth(3, a), subst, 64), xa_air_inst_src(ins)),
                acc
            ))
        else:
            return xa_air_sroa_rw_insts(insts, al_wrap((i + 1)), n, b, tbl, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_sroa_subst_ops(xa_air_inst_args(ins), tbl, None),
                    xa_air_sroa_facts(xa_air_inst_facts(ins), subst, nth(2, tbl), None),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))

# Block parameters without the dropped indices, split ones replaced by their field parameters, the `len-of` facts of
# the rest renamed like instruction facts.
def xa_air_sroa_rw_params(ps, j, dj, sp, tbl, acc):
    if (ps is None):
        return reverse(acc)
    elif al_truthy(xa_air_sroa_int_in_p(j, dj)):
        return xa_air_sroa_rw_params(tail(ps), al_wrap((j + 1)), dj, sp, tbl, acc)
    elif (not (xa_air_sroa_assq(j, sp) is None)):
        return xa_air_sroa_rw_params(tail(ps), al_wrap((j + 1)), dj, sp, tbl, xa_air_sroa_spec_params(tail(xa_air_sroa_assq(j, sp)), acc))
    else:
        p = head(ps)
        return xa_air_sroa_rw_params(tail(ps), al_wrap((j + 1)), dj, sp, tbl, cons(
            (
                [nth(0, p), nth(1, p), xa_air_sroa_facts(nth(2, p), nth(1, tbl), nth(2, tbl), None)]
                if (pairp(tail(p)) and pairp(tail(tail(p))))
                else p
            ),
            acc
        ))

# Rewrites every reachable block (decided branches become jumps) and drops the unreachable ones.
def xa_air_sroa_rw_blocks(blocks, b, nb, reach, cb, tbl, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        if (not (bname in reach)):
            return xa_air_sroa_rw_blocks(blocks, al_wrap((b + 1)), nb, reach, cb, tbl, acc)
        else:
            insts = xa_air_blk_insts(blk)
            term = xa_air_opt_cfold_term(xa_air_blk_term(blk), cb)
            nterm = xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_sroa_subst_ops(xa_air_term_args(term), tbl, None),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
            nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                bname,
                xa_air_sroa_rw_params(xa_air_blk_params(blk), 0, (nth(3, tbl)).get(bname), (nth(4, tbl)).get(bname), tbl, None),
                xa_air_list_to_vec(xa_air_sroa_rw_insts(insts, 0, al_len(insts), b, tbl, None)),
                nterm,
                xa_air_blk_attrs(blk)
            )
            return xa_air_sroa_rw_blocks(blocks, al_wrap((b + 1)), nb, reach, cb, tbl, cons(nblk, acc))

# Block-name index of a block vector, rebuilt here because an inliner may leave the function's own index stale.
def xa_air_sroa_blkidx(blocks, b, nb, idx):
    if (b >= nb):
        return idx
    else:
        return xa_air_sroa_blkidx(blocks, al_wrap((b + 1)), nb, map_put(idx, xa_air_blk_name(al_vec_ref(blocks, b)), b))

# Initial active set: every discovered root.
def xa_air_sroa_all_good(names, good):
    if (names is None):
        return good
    else:
        return xa_air_sroa_all_good(tail(names), map_put(good, head(names), True))

# One SROA round over a function, retried on a loop-versioned copy when nothing changes (extending the guard tails of
# this pass invocation only when `tails-ok`). Returns `fn` itself when no root survives.
def xa_air_sroa_round(fn, tails_ok):
    r = xa_air_sroa_round_core(fn)
    if al_eq(r, fn):
        return xa_air_sroa_version_try(fn, tails_ok)
    else:
        return r

# One SROA round without loop versioning: discovery, aliasing, loop-carried phi groups, the escape fixed point and
# the rewrite. Returns `fn` itself when no root survives.
def xa_air_sroa_round_core(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    disc = xa_air_sroa_discover(blocks, nb)
    names = nth(1, disc)
    if (names is None):
        return fn
    else:
        cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, {}, {})
        af0 = xa_air_sroa_alias_fix(blocks, head(cfg), tail(cfg), nth(2, disc), xa_air_sroa_seed_alias(names, {}), {}, 8)
        gx = xa_air_sroa_gx(blocks, nb, cfg, head(af0), disc)
        af = (
            af0
            if (nth(5, gx) is None)
            else xa_air_sroa_alias_fix(blocks, head(cfg), tail(cfg), nth(2, disc), xa_air_sroa_seed_alias(nth(1, gx), {}), {}, 8)
        )
        blkidx = xa_air_sroa_blkidx(blocks, 0, nb, {})
        ctx = [nth(0, gx), head(af), blocks, blkidx, tail(af), nth(1, gx), nth(2, gx), nth(3, gx), nth(4, gx)]
        sv = xa_air_sroa_solve(ctx, xa_air_sroa_all_good(nth(1, gx), {}), al_wrap((2 * al_wrap((xa_list_len(nth(1, gx)) + 1)))))
        if al_num_eq(al_len(nth(0, sv)), 0):
            return fn
        else:
            return xa_air_sroa_apply(fn, blocks, nb, ctx, af, gx, sv)

# Rewrites `fn` under the solved active set `sv`: deletions, field substitutions, dropped and split parameters.
def xa_air_sroa_apply(fn, blocks, nb, ctx, af, gx, sv):
    good = nth(0, sv)
    t0 = xa_air_sroa_plan(nth(5, ctx), ctx, good, nth(3, sv), [{}, {}, {}, {}])
    dd = xa_air_sroa_plan_aliases(map_keys(head(af)), ctx, good, {}, {})
    tbl = [nth(0, t0), nth(1, t0), head(dd), tail(dd), xa_air_sroa_plan_split(nth(5, gx), good, {}), ctx]
    return xa_air_opt_rebuild_fn(
        fn,
        xa_air_sroa_rw_blocks(blocks, 0, nb, nth(2, sv), nth(2, nth(1, sv)), tbl, None)
    )

# Split table of the surviving group parameters `(p bname j specs)`: block name -> list of `(j . specs)`.
def xa_air_sroa_plan_split(ps, good, spl):
    if (ps is None):
        return spl
    else:
        e = head(ps)
        return xa_air_sroa_plan_split(tail(ps), good, (
            map_put(spl, nth(1, e), cons(cons(nth(2, e), nth(3, e)), spl.get(nth(1, e))))
            if (nth(0, e) in good)
            else spl
        ))

# Field parameters `(name type)` of one split parameter's specs `((slot type name) ...)`, pushed onto `acc`.
def xa_air_sroa_spec_params(specs, acc):
    if (specs is None):
        return acc
    else:
        return xa_air_sroa_spec_params(tail(specs), cons([nth(2, head(specs)), nth(1, head(specs)), None], acc))

# Records the `h.const` symbol or fixnum operand of each destination of one block's instructions into `cvm`.
def xa_air_sroa_cv_insts(insts, i, n, cvm):
    if (i >= n):
        return cvm
    else:
        ins = al_vec_ref(insts, i)
        d0 = xa_air_sroa_dst1(ins)
        args = xa_air_inst_args(ins)
        a0 = (head(args) if pairp(args) else None)
        ok = (
            al_bool((not (d0 is None))) and
            (
                al_equal(str(xa_air_inst_op(ins)), "h.const") and
                (
                    pairp(a0) and
                    (al_eq(head(a0), sym("imm-sym")) or al_bool((not (xa_air_sroa_imm_int(a0) is None))))
                )
            )
        )
        return xa_air_sroa_cv_insts(insts, al_wrap((i + 1)), n, (map_put(cvm, d0, a0) if al_truthy(ok) else cvm))

# Symbol and fixnum constants of every `h.const` destination of a function.
def xa_air_sroa_cv_scan(blocks, b, nb, cvm):
    if (b >= nb):
        return cvm
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_cv_scan(blocks, al_wrap((b + 1)), nb, xa_air_sroa_cv_insts(insts, 0, al_len(insts), cvm))

# Constant immediate a field operand stands for (a symbol or fixnum immediate, or an `h.const` of one), or nil.
def xa_air_sroa_op_const(op, cvm):
    tag = (head(op) if pairp(op) else None)
    if al_eq(tag, sym("var")):
        return cvm.get(nth(1, op))
    elif al_eq(tag, sym("imm-sym")):
        return op
    elif (not (xa_air_sroa_imm_int(op) is None)):
        return op
    else:
        return None

# Adds the names one block defines (parameters and destinations) to the set `s`.
def xa_air_sroa_defs_insts(insts, i, n, s):
    if (i >= n):
        return s
    else:
        return xa_air_sroa_defs_insts(insts, al_wrap((i + 1)), n, xa_air_sroa_defs_dsts(xa_air_inst_dsts(al_vec_ref(insts, i)), s))

# Adds the destination names of `ds` (or block parameters) to the set `s`.
def xa_air_sroa_defs_dsts(ds, s):
    if (ds is None):
        return s
    else:
        return xa_air_sroa_defs_dsts(tail(ds), map_put(s, nth(0, head(ds)), True))

# Every SSA name the blocks define (rebuilt here because an inliner may leave the value table stale).
def xa_air_sroa_defnames(blocks, b, nb, s):
    if (b >= nb):
        return s
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        return xa_air_sroa_defnames(blocks, al_wrap((b + 1)), nb, xa_air_sroa_defs_insts(insts, 0, al_len(insts), xa_air_sroa_defs_dsts(xa_air_blk_params(blk), s)))

# Adds the terminator edges of `ops` leaving block `b` to `inc` as `target -> list of (b . args)`.
def xa_air_sroa_inc_edges(ops, b, inc):
    if (ops is None):
        return inc
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_inc_edges(tail(ops), b, map_put(inc, nth(1, op), cons(cons(b, nth(2, op)), inc.get(nth(1, op)))))
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_inc_edges(cons(nth(2, op), tail(ops)), b, inc)
        else:
            return xa_air_sroa_inc_edges(tail(ops), b, inc)

# Terminator edges into every block with their source block index.
def xa_air_sroa_inc_src(blocks, b, nb, inc):
    if (b >= nb):
        return inc
    else:
        return xa_air_sroa_inc_src(blocks, al_wrap((b + 1)), nb, xa_air_sroa_inc_edges(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, b))), b, inc))

# True when every incoming edge `(src . args)` of `es` carries exactly `n` arguments.
def xa_air_sroa_src_lens_p(es, n):
    if (es is None):
        return True
    elif (not al_num_eq(xa_list_len(tail(head(es))), n)):
        return None
    else:
        return xa_air_sroa_src_lens_p(tail(es), n)

# Adds the unaliased `val` parameters of one block to the candidates `cand` (name -> (block . index)).
def xa_air_sroa_gc_params(ps, j, bname, alias, cand):
    if (ps is None):
        return cand
    else:
        nm = xa_air_v_param_name(head(ps))
        return xa_air_sroa_gc_params(tail(ps), al_wrap((j + 1)), bname, alias, (
            map_put(cand, nm, cons(bname, j))
            if (al_equal(str(xa_air_v_param_type(head(ps))), "val") and (not (nm in alias)))
            else cand
        ))

# Candidate phi parameters: unaliased `val` parameters of blocks eligible for aliasing with uniform incoming edges.
def xa_air_sroa_gc_blocks(blocks, b, nb, inc, badt, alias, cand):
    if (b >= nb):
        return cand
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        ps = xa_air_blk_params(blk)
        es = inc.get(bname)
        return xa_air_sroa_gc_blocks(blocks, al_wrap((b + 1)), nb, inc, badt, alias, (
            cand
            if ((ps is None) or
                (es is None) or
                (bname in badt) or
                (not al_truthy(xa_air_sroa_src_lens_p(es, xa_list_len(ps)))))
            else xa_air_sroa_gc_params(ps, 0, bname, alias, cand)
        ))

# Class of an incoming argument of a candidate: 'param (a candidate), 'root (an alias of a discovered root), 'ext (a
# variable passed by a source block of the set `ext-ok`, or by any block when it is `t`), or nil.
def xa_air_sroa_arg_class(op, src, alias, roots, cand, ext_ok):
    nm = xa_air_sroa_vname(op)
    if (nm is None):
        return None
    elif (nm in cand):
        return sym("param")
    elif ((nm in alias) and (alias.get(nm) in roots)):
        return sym("root")
    elif ((not (ext_ok is None)) and (al_eq(ext_ok, True) or (src in ext_ok))):
        return sym("ext")
    else:
        return None

# True when argument `j` of every incoming edge of `es` classifies.
def xa_air_sroa_gc_args_ok(es, j, alias, roots, cand, ext_ok):
    if (es is None):
        return True
    elif (xa_air_sroa_arg_class(nth(j, tail(head(es))), head(head(es)), alias, roots, cand, ext_ok) is None):
        return None
    else:
        return xa_air_sroa_gc_args_ok(tail(es), j, alias, roots, cand, ext_ok)

# One greatest-fixed-point sweep dropping candidates with an unclassifiable incoming argument. Returns (cand . changed).
def xa_air_sroa_gc_sweep(names, inc, alias, roots, cand, ext_ok, chg):
    if (names is None):
        return cons(cand, chg)
    else:
        pj = cand.get(head(names))
        if ((pj is None) or
            al_truthy(xa_air_sroa_gc_args_ok(inc.get(head(pj)), tail(pj), alias, roots, cand, ext_ok))):
            return xa_air_sroa_gc_sweep(tail(names), inc, alias, roots, cand, ext_ok, chg)
        else:
            return xa_air_sroa_gc_sweep(tail(names), inc, alias, roots, map_del(cand, head(names)), ext_ok, True)

# Coinductive candidate set: sweeps until stable, or no candidate when `fuel` runs out first.
def xa_air_sroa_gc_fix(names, inc, alias, roots, cand, ext_ok, fuel: int):
    r = xa_air_sroa_gc_sweep(names, inc, alias, roots, cand, ext_ok, None)
    if (not al_truthy(tail(r))):
        return head(r)
    elif (fuel > 0):
        return xa_air_sroa_gc_fix(names, inc, alias, roots, head(r), ext_ok, al_wrap((fuel - 1)))
    else:
        return {}

# Appends `(p . q)` for every incoming argument `j` of `es` that names a candidate `q`.
def xa_air_sroa_gc_pairs_es(es, j, p, cand, acc):
    if (es is None):
        return acc
    else:
        q = xa_air_sroa_vname(nth(j, tail(head(es))))
        return xa_air_sroa_gc_pairs_es(tail(es), j, p, cand, (cons(cons(p, q), acc) if ((not (q is None)) and (q in cand)) else acc))

# Parameter flow pairs `(p . q)`: candidate `q` passed into candidate `p`.
def xa_air_sroa_gc_pairs(names, inc, cand, acc):
    if (names is None):
        return acc
    else:
        pj = cand.get(head(names))
        return xa_air_sroa_gc_pairs(tail(names), inc, cand, (
            acc
            if (pj is None)
            else xa_air_sroa_gc_pairs_es(inc.get(head(pj)), tail(pj), head(names), cand, acc)
        ))

# Initial component labels: the k-th name gets label k.
def xa_air_sroa_lab_init(names, k: int, lab):
    if (names is None):
        return lab
    else:
        return xa_air_sroa_lab_init(tail(names), al_wrap((k + 1)), map_put(lab, head(names), k))

# One label sweep: both ends of each pair take the smaller label. Returns (lab . changed).
def xa_air_sroa_lab_sweep(pairs, lab, chg):
    if (pairs is None):
        return cons(lab, chg)
    else:
        p = head(head(pairs))
        q = tail(head(pairs))
        a = lab.get(p)
        b = lab.get(q)
        if al_num_eq(a, b):
            return xa_air_sroa_lab_sweep(tail(pairs), lab, chg)
        elif (a < b):
            return xa_air_sroa_lab_sweep(tail(pairs), map_put(lab, q, a), True)
        else:
            return xa_air_sroa_lab_sweep(tail(pairs), map_put(lab, p, b), True)

# Connected-component labels of the flow pairs (bounded sweeps; an unconverged split only forms smaller groups).
def xa_air_sroa_lab_fix(pairs, lab, fuel: int):
    r = xa_air_sroa_lab_sweep(pairs, lab, None)
    if (al_truthy(tail(r)) and (fuel > 0)):
        return xa_air_sroa_lab_fix(pairs, head(r), al_wrap((fuel - 1)))
    else:
        return head(r)

# Surviving candidates grouped by label: label -> list of names.
def xa_air_sroa_lab_groups(names, lab, cand, acc):
    if (names is None):
        return acc
    elif (not (head(names) in cand)):
        return xa_air_sroa_lab_groups(tail(names), lab, cand, acc)
    else:
        l = lab.get(head(names))
        return xa_air_sroa_lab_groups(tail(names), lab, cand, map_put(acc, l, cons(head(names), acc.get(l))))

# Feeding roots of argument `j` of the edges `es` (a set) and whether an entry value feeds it. Returns (fs . ext).
def xa_air_sroa_gf_es(es, j, alias, roots, cand, fs, ext):
    if (es is None):
        return cons(fs, ext)
    else:
        op = nth(j, tail(head(es)))
        cl = xa_air_sroa_arg_class(op, head(head(es)), alias, roots, cand, True)
        return xa_air_sroa_gf_es(tail(es), j, alias, roots, cand, (map_put(fs, alias.get(xa_air_sroa_vname(op)), True) if al_eq(cl, sym("root")) else fs), (ext if al_truthy(ext) else al_eq(cl, sym("ext"))))

# Feeding roots and entry-value flag of the parameters `ps` of one group. Returns (fs . ext).
def xa_air_sroa_gf(ps, inc, alias, roots, cand, acc):
    if (ps is None):
        return acc
    else:
        pj = cand.get(head(ps))
        return xa_air_sroa_gf(tail(ps), inc, alias, roots, cand, xa_air_sroa_gf_es(inc.get(head(pj)), tail(pj), alias, roots, cand, head(acc), tail(acc)))

# True when every slot of `keys` has the same type in slot maps `a` and `b`.
def xa_air_sroa_slots_match(keys, a, b):
    if (keys is None):
        return True
    elif (not ((head(keys) in b) and al_equal(head(a.get(head(keys))), head(b.get(head(keys)))))):
        return None
    else:
        return xa_air_sroa_slots_match(tail(keys), a, b)

# True when every feeding root of `fs` has the kind, pointer tag, header and slot layout of `r0`.
def xa_air_sroa_shapes_ok(fs, roots, r0):
    if (fs is None):
        return True
    else:
        r = roots.get(head(fs))
        return (
            (
                (
                    (
                        (
                            xa_air_sroa_shapes_ok(tail(fs), roots, r0)
                            if al_truthy(xa_air_sroa_slots_match(map_keys(xa_air_sroa_r_slots(r0)), xa_air_sroa_r_slots(r0), xa_air_sroa_r_slots(r)))
                            else None
                        )
                        if al_num_eq(al_len(xa_air_sroa_r_slots(r)), al_len(xa_air_sroa_r_slots(r0)))
                        else None
                    )
                    if al_equal(xa_air_sroa_r_hdr(r), xa_air_sroa_r_hdr(r0))
                    else None
                )
                if al_equal(xa_air_sroa_r_tag(r), xa_air_sroa_r_tag(r0))
                else None
            )
            if al_equal(xa_air_sroa_r_kind(r), xa_air_sroa_r_kind(r0))
            else None
        )

# Constant of slot `k` agreed on by every feeding root of `fs`, or nil.
def xa_air_sroa_slot_const(fs, roots, k, cvm, c):
    if (fs is None):
        return c
    else:
        x = xa_air_sroa_op_const(tail(xa_air_sroa_r_slots(roots.get(head(fs))).get(k)), cvm)
        if ((x is None) or ((not (c is None)) and (not al_equal(x, c)))):
            return None
        else:
            return xa_air_sroa_slot_const(tail(fs), roots, k, cvm, x)

# Splits the slots of the group shape into `(consts . fields)`: consts maps a slot to `(type . immediate)`, fields lists
# the varying `(slot . type)` in slot order.
def xa_air_sroa_slot_split(keys, r0, fs, roots, cvm, consts, fields):
    if (keys is None):
        return cons(consts, reverse(fields))
    else:
        k = head(keys)
        ty = head(xa_air_sroa_r_slots(r0).get(k))
        c = xa_air_sroa_slot_const(fs, roots, k, cvm, None)
        if (c is None):
            return xa_air_sroa_slot_split(tail(keys), r0, fs, roots, cvm, consts, cons(cons(k, ty), fields))
        else:
            return xa_air_sroa_slot_split(tail(keys), r0, fs, roots, cvm, map_put(consts, k, cons(ty, c)), fields)

# True when block `bname` lies on a CFG cycle (it is reachable from one of its successors).
def xa_air_sroa_on_cycle_p(bname, blocks, blkidx):
    bi = blkidx.get(bname)
    return (
        al_bool((not (bi is None))) and
        al_bool((bname in xa_air_sroa_reach(xa_air_sroa_succ_names(al_vec_ref(blocks, bi), {}), blocks, blkidx, {}, {})))
    )

# True when some parameter of `ps` belongs to a block on a CFG cycle (the group is loop-carried).
def xa_air_sroa_loop_grp_p(ps, cand, blocks, blkidx):
    if (ps is None):
        return None
    elif al_truthy(xa_air_sroa_on_cycle_p(head(cand.get(head(ps))), blocks, blkidx)):
        return True
    else:
        return xa_air_sroa_loop_grp_p(tail(ps), cand, blocks, blkidx)

# One phi group `(ps fs fields consts r0 ext)` from a component `ps`, or nil without a uniformly shaped feeding root,
# or with an entry value feeding it unless `ext-ok` and the group is loop-carried (only a loop can version on its
# shape). A group every edge feeds with fresh roots may be acyclic: an `if` or `match` whose arms each build the record.
def xa_air_sroa_mk_group(ps, bx, inc, alias, roots, cand, cvm, ext_ok):
    fe = xa_air_sroa_gf(ps, inc, alias, roots, cand, cons({}, None))
    fs = map_keys(head(fe))
    r0 = (None if (fs is None) else roots.get(head(fs)))
    if ((r0 is None) or
        (al_truthy(tail(fe)) and (not al_truthy(ext_ok))) or
        (not al_truthy(xa_air_sroa_shapes_ok(fs, roots, r0))) or
        (al_truthy(tail(fe)) and (not al_truthy(xa_air_sroa_loop_grp_p(ps, cand, head(bx), tail(bx)))))):
        return None
    else:
        sp = (
            cons({}, [cons(-1, "val"), cons(-2, "val")])
            if al_equal(xa_air_sroa_r_kind(r0), "pair")
            else xa_air_sroa_slot_split(map_keys(xa_air_sroa_r_slots(r0)), r0, fs, roots, cvm, {}, None)
        )
        if (xa_list_len(tail(sp)) > 16):
            return None
        else:
            return [ps, fs, tail(sp), head(sp), r0, tail(fe)]

# Builds the groups of every component label of `labs`.
def xa_air_sroa_mk_groups(labs, gm, bx, inc, alias, roots, cand, cvm, ext_ok, acc):
    if (labs is None):
        return acc
    else:
        g = xa_air_sroa_mk_group(gm.get(head(labs)), bx, inc, alias, roots, cand, cvm, ext_ok)
        return xa_air_sroa_mk_groups(tail(labs), gm, bx, inc, alias, roots, cand, cvm, ext_ok, (acc if (g is None) else cons(g, acc)))

# Phi groups of a function: candidate parameters every incoming edge feeds with a root alias or another candidate
# (greatest fixed point), split into connected components. Returns `(cand . groups)`.
def xa_air_sroa_groups(blocks, nb, inc, badt, alias, roots, cvm, ext_ok):
    cand0 = xa_air_sroa_gc_blocks(blocks, 0, nb, inc, badt, alias, {})
    names = map_keys(cand0)
    n = al_wrap((xa_list_len(names) + 1))
    if (names is None):
        return cons(cand0, None)
    else:
        cand = xa_air_sroa_gc_fix(names, inc, alias, roots, cand0, ext_ok, n)
        pairs = xa_air_sroa_gc_pairs(names, inc, cand, None)
        lab = xa_air_sroa_lab_fix(pairs, xa_air_sroa_lab_init(names, 0, {}), n)
        gm = xa_air_sroa_lab_groups(names, lab, cand, {})
        return cons(
            cand,
            xa_air_sroa_mk_groups(map_keys(gm), gm, cons(blocks, xa_air_sroa_blkidx(blocks, 0, nb, {})), inc, alias, roots, cand, cvm, ext_ok, None)
        )

# Field specs `((slot type name) ...)` of group parameter `p` with fresh names. Returns (specs . taken).
def xa_air_sroa_fnames(fields, p, vt, taken, k: int, acc):
    if (fields is None):
        return cons(reverse(acc), taken)
    else:
        nm = xa_air_opt_licm_fresh(p, "_sr", k, vt, taken)
        return xa_air_sroa_fnames(tail(fields), p, vt, map_put(taken, nm, True), al_wrap((k + 1)), cons([head(head(fields)), tail(head(fields)), nm], acc))

# Slot map of a group parameter's root record: the constants plus one field variable per spec.
def xa_air_sroa_spec_slots(specs, slots):
    if (specs is None):
        return slots
    else:
        return xa_air_sroa_spec_slots(tail(specs), map_put(slots, nth(0, head(specs)), cons(nth(1, head(specs)), [sym("var"), nth(2, head(specs))])))

# Root record of a group parameter: the group shape read through its field variables (no defining instruction).
def xa_air_sroa_pseudo_root(r0, consts, specs):
    if al_equal(xa_air_sroa_r_kind(r0), "pair"):
        return xa_air_sroa_mk_root("pair", 1, None, {}, [[sym("var"), nth(2, nth(0, specs))], [sym("var"), nth(2, nth(1, specs))]], None, None, None)
    else:
        return xa_air_sroa_mk_root(xa_air_sroa_r_kind(r0), xa_air_sroa_r_tag(r0), xa_air_sroa_r_hdr(r0), xa_air_sroa_spec_slots(specs, consts), None, None, None, None)

# Adds the parameters of group `g` (number `gid`) to the extension `(roots names gmap gfeed gmem psplit taken)`.
def xa_air_sroa_gx_params(ps, g, gid, cand, vt, gx):
    if (ps is None):
        return gx
    else:
        p = head(ps)
        fr = xa_air_sroa_fnames(nth(2, g), p, vt, nth(6, gx), 0, None)
        pj = cand.get(p)
        return xa_air_sroa_gx_params(tail(ps), g, gid, cand, vt, [
            map_put(nth(0, gx), p, xa_air_sroa_pseudo_root(nth(4, g), nth(3, g), head(fr))),
            cons(p, nth(1, gx)),
            map_put(nth(2, gx), p, gid),
            nth(3, gx),
            nth(4, gx),
            cons([p, head(pj), tail(pj), head(fr)], nth(5, gx)),
            tail(fr)
        ])

# Records group `gid` as a group of each feeding root of `fs`.
def xa_air_sroa_gx_feed(fs, gid, gfeed):
    if (fs is None):
        return gfeed
    else:
        return xa_air_sroa_gx_feed(tail(fs), gid, map_put(gfeed, head(fs), cons(gid, gfeed.get(head(fs)))))

# Adds every group of `gs` to the extension.
def xa_air_sroa_gx_loop(gs, gid: int, cand, vt, gx):
    if (gs is None):
        return gx
    else:
        g = head(gs)
        gx1 = xa_air_sroa_gx_params(nth(0, g), g, gid, cand, vt, gx)
        return xa_air_sroa_gx_loop(tail(gs), al_wrap((gid + 1)), cand, vt, [
            nth(0, gx1),
            nth(1, gx1),
            nth(2, gx1),
            xa_air_sroa_gx_feed(nth(1, g), gid, nth(3, gx1)),
            map_put(nth(4, gx1), gid, cons(nth(0, g), nth(1, g))),
            nth(5, gx1),
            nth(6, gx1)
        ])

# Phi-group extension of the discovered roots: `(roots names gmap gfeed gmem psplit taken)`, where group parameters
# become roots of their own read through fresh field variables.
def xa_air_sroa_gx(blocks, nb, cfg, alias, disc):
    gr = xa_air_sroa_groups(blocks, nb, xa_air_sroa_inc_src(blocks, 0, nb, {}), tail(cfg), alias, nth(0, disc), xa_air_sroa_cv_scan(blocks, 0, nb, {}), None)
    gx0 = [nth(0, disc), nth(1, disc), {}, {}, {}, None, {}]
    if (tail(gr) is None):
        return gx0
    else:
        return xa_air_sroa_gx_loop(tail(gr), 0, head(gr), xa_air_sroa_defnames(blocks, 0, nb, {}), gx0)

# Gives a function whose entry block is a loop header a fresh parameter-passing entry block (`fn` when it is not).
def xa_air_sroa_entry_split(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    inc = head(xa_air_sroa_cfg_loop(blocks, 0, nb, {}, {}))
    if (not (xa_air_blk_name(blocks[0]) in inc)):
        return fn
    else:
        return xa_air_opt_rebuild_fn(
            fn,
            xa_air_list_to_vec(
                xa_air_opt_licm_entry_pre(
                    xa_air_opt_licm_vec_to_list(blocks, al_wrap((nb - 1)), None),
                    None,
                    xa_air_sroa_blkidx(blocks, 0, nb, {}),
                    xa_air_sroa_defnames(blocks, 0, nb, {})
                )
            )
        )

# Versioned group parameters of the groups `gs` fed by an entry value: block name -> (index -> group).
def xa_air_sroa_vp_map(gs, cand, vp):
    if (gs is None):
        return vp
    else:
        return xa_air_sroa_vp_map(tail(gs), cand, (
            xa_air_sroa_vp_params(nth(0, head(gs)), head(gs), cand, vp)
            if al_truthy(nth(5, head(gs)))
            else vp
        ))

# Adds each parameter of group `g` to the versioning map.
def xa_air_sroa_vp_params(ps, g, cand, vp):
    if (ps is None):
        return vp
    else:
        pj = cand.get(head(ps))
        m = vp.get(head(pj))
        return xa_air_sroa_vp_params(tail(ps), g, cand, map_put(vp, head(pj), map_put(({} if (m is None) else m), tail(pj), g)))

# Versioning plan `(vp alias roots tails)` of a function, or nil when no group needs a guard or the function has
# handlers or instruction-level block targets. Unknown values may enter from the entry block or from the
# tail of an earlier version guard (`tails`: block index -> failure edge).
def xa_air_sroa_vplan(fn, tails_ok):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    disc = xa_air_sroa_discover(blocks, nb)
    cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, {}, {})
    if ((nth(1, disc) is None) or (not al_num_eq(al_len(tail(cfg)), 1))):
        return None
    else:
        af = xa_air_sroa_alias_fix(blocks, head(cfg), tail(cfg), nth(2, disc), xa_air_sroa_seed_alias(nth(1, disc), {}), {}, 8)
        inc = xa_air_sroa_inc_src(blocks, 0, nb, {})
        tails = (xa_air_sroa_vg_tails(blocks, 1, nb, inc, {}) if al_truthy(tails_ok) else {})
        gr = xa_air_sroa_groups(blocks, nb, inc, tail(cfg), head(af), nth(0, disc), xa_air_sroa_cv_scan(blocks, 0, nb, {}), map_put(tails, 0, True))
        vp = xa_air_sroa_vp_map(tail(gr), head(gr), {})
        if al_num_eq(al_len(vp), 0):
            return None
        else:
            return [vp, head(af), nth(0, disc), tails]

# True when every instruction of `insts` is a side-effect-free guard or copy operation of a version guard chain.
def xa_air_sroa_vg_pure_p(insts, i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        return (
            xa_air_sroa_vg_pure_p(insts, al_wrap((i + 1)), n)
            if (al_equal(op, "l.load") or
                al_equal(op, "h.refine") or
                al_equal(op, "h.is") or
                al_equal(op, "h.const") or
                al_equal(op, "h.car") or
                al_equal(op, "h.cdr") or
                al_equal(op, "l.eq") or
                al_equal(op, "h.eq") or
                al_equal(op, "l.alloc") or
                al_equal(op, "l.store") or
                al_equal(op, "l.tag") or
                al_equal(op, "h.cons") or
                al_equal(op, "h.vec.new") or
                al_equal(op, "l.add"))
            else None
        )

# Failure edge of a version guard tail: block `b` named `sroa_vg*` ending in a jump, with one predecessor ending in a
# guard `br` to it, both holding only guard and copy instructions. Returns the failure edge or nil.
def xa_air_sroa_vg_tail(blocks, b, inc):
    blk = al_vec_ref(blocks, b)
    bn = xa_air_blk_name(blk)
    es = inc.get(bn)
    pb = (al_vec_ref(blocks, head(head(es))) if (pairp(es) and (tail(es) is None)) else None)
    pt = (None if (pb is None) else xa_air_blk_term(pb))
    pa = (None if (pt is None) else xa_air_term_args(pt))
    if ((al_len(bn) > 7) and
        al_equal(al_sub(bn, 0, 7), "sroa_vg") and
        al_equal(str(xa_air_term_op(xa_air_blk_term(blk))), "jump") and
        (not (pt is None)) and
        al_equal(str(xa_air_term_op(pt)), "br") and
        al_num_eq(xa_list_len(pa), 3) and
        al_equal(nth(1, nth(1, pa)), bn) and
        al_eq(xa_air_v_op_tag(nth(2, pa)), sym("blk-ref")) and
        (not al_equal(nth(1, nth(2, pa)), bn)) and
        al_truthy(xa_air_sroa_vg_pure_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)))) and
        al_truthy(xa_air_sroa_vg_pure_p(xa_air_blk_insts(pb), 0, al_len(xa_air_blk_insts(pb))))):
        return nth(2, pa)
    else:
        return None

# Version guard tails of blocks `b`..: block index -> failure edge.
def xa_air_sroa_vg_tails(blocks, b, nb, inc, acc):
    if (b >= nb):
        return acc
    else:
        f = xa_air_sroa_vg_tail(blocks, b, inc)
        return xa_air_sroa_vg_tails(blocks, al_wrap((b + 1)), nb, inc, (acc if (f is None) else map_put(acc, b, f)))

# Second chance for a function the plain round left unchanged: versions its loops whose phi groups an unknown entry
# value also feeds, kept only when SROA then replaces every guard-built copy.
def xa_air_sroa_version_try(fn, tails_ok):
    d = xa_air_sroa_discover(xa_air_fn_blocks(fn), al_len(xa_air_fn_blocks(fn)))
    if (nth(1, d) is None):
        return fn
    else:
        fn1 = xa_air_sroa_entry_split(fn)
        vx = xa_air_sroa_vplan(fn1, tails_ok)
        if (vx is None):
            return fn
        else:
            b1 = xa_air_fn_blocks(fn1)
            full = xa_air_sroa_ve_any_p(xa_air_term_args(xa_air_blk_term(b1[0])), vx)
            vr = (xa_air_sroa_chain_extend(fn1, vx) if (not al_truthy(full)) else (xa_air_sroa_version(fn1, vx) if (xa_air_sroa_n_insts(b1, 0, al_len(b1), 0) <= 400) else None))
            r = (fn if (vr is None) else xa_air_sroa_round_core(head(vr)))
            bs = xa_air_fn_blocks(r)
            if ((not (vr is None)) and
                (not al_eq(r, head(vr))) and
                (not al_truthy(xa_air_sroa_any_in_p(tail(vr), xa_air_sroa_defnames(bs, 0, al_len(bs), {}))))):
                return r
            else:
                return fn

# Names an instruction list defines, pushed onto `acc`.
def xa_air_sroa_insts_defs(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_sroa_insts_defs(insts, al_wrap((i + 1)), n, xa_air_sroa_dst_names(xa_air_inst_dsts(al_vec_ref(insts, i)), acc))

# Destination (or parameter) names of `ds`, pushed onto `acc`.
def xa_air_sroa_dst_names(ds, acc):
    if (ds is None):
        return acc
    else:
        return xa_air_sroa_dst_names(tail(ds), cons(nth(0, head(ds)), acc))

# Renaming map entries `name -> (var fresh)` for the names `ns`. Returns (vm . taken).
def xa_air_sroa_cl_names(ns, vt, vm, taken):
    if (ns is None):
        return cons(vm, taken)
    else:
        nn = xa_air_opt_licm_fresh(head(ns), "_ov", 0, vt, taken)
        return xa_air_sroa_cl_names(tail(ns), vt, map_put(vm, head(ns), [sym("var"), nn]), map_put(taken, nn, True))

# Clone maps of blocks `b`.. (block and SSA names to fresh `_ov` names). Returns (vm bm bi taken).
def xa_air_sroa_cl_maps(blocks, b, nb, vt, bi, vm, bm, taken):
    if (b >= nb):
        return [vm, bm, bi, taken]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        bn = xa_air_opt_licm_fresh_blk((xa_air_blk_name(blk) + "_ov"), 0, bi)
        r = xa_air_sroa_cl_names(xa_air_sroa_insts_defs(insts, 0, al_len(insts), xa_air_sroa_dst_names(xa_air_blk_params(blk), None)), vt, vm, taken)
        return xa_air_sroa_cl_maps(blocks, al_wrap((b + 1)), nb, vt, map_put(bi, bn, True), head(r), map_put(bm, xa_air_blk_name(blk), bn), tail(r))

# Variable operands renamed through `vm`.
def xa_air_sroa_cl_vars(ops, vm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        r = (vm.get(nth(1, head(ops))) if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) else None)
        return xa_air_sroa_cl_vars(tail(ops), vm, cons((head(ops) if (r is None) else r), acc))

# Block reference retargeted through `bm` with renamed arguments.
def xa_air_sroa_cl_ref(op, vm, bm):
    n = bm.get(nth(1, op))
    return [sym("blk-ref"), (nth(1, op) if (n is None) else n), xa_air_sroa_cl_vars(nth(2, op), vm, None)]

# Operands renamed through the clone maps (block references and switch arms included).
def xa_air_sroa_cl_ops(ops, vm, bm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        return xa_air_sroa_cl_ops(tail(ops), vm, bm, cons(
            (head(xa_air_sroa_cl_vars([op], vm, None)) if al_eq(tag, sym("var")) else (xa_air_sroa_cl_ref(op, vm, bm) if al_eq(tag, sym("blk-ref")) else ([sym("sw-arm"), nth(1, op), xa_air_sroa_cl_ref(nth(2, op), vm, bm)] if (al_eq(tag, sym("sw-arm")) and al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) else op))),
            acc
        ))

# Renamed destinations or parameters: the name from `vm`, the type and the facts (`len-of` renamed) kept.
def xa_air_sroa_cl_dsts(ds, vm, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        nn = nth(1, vm.get(nth(0, d)))
        rest = (
            [nth(1, d), xa_air_sroa_facts(nth(2, d), vm, {}, None)]
            if (pairp(tail(d)) and pairp(tail(tail(d))))
            else tail(d)
        )
        return xa_air_sroa_cl_dsts(tail(ds), vm, cons(cons(nn, rest), acc))

# Renamed copy of an instruction vector.
def xa_air_sroa_cl_insts(insts, i, n, vm, bm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_sroa_cl_insts(insts, al_wrap((i + 1)), n, vm, bm, cons(
            xa_air_mk_inst(
                xa_air_sroa_cl_dsts(xa_air_inst_dsts(ins), vm, None),
                xa_air_inst_op(ins),
                xa_air_sroa_cl_ops(xa_air_inst_args(ins), vm, bm, None),
                xa_air_sroa_facts(xa_air_inst_facts(ins), vm, {}, None),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# Renamed copies of blocks `b`.. (the original loop version a failed entry guard runs).
def xa_air_sroa_cl_blocks(blocks, b, nb, vm, bm, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        insts = xa_air_blk_insts(blk)
        return xa_air_sroa_cl_blocks(blocks, al_wrap((b + 1)), nb, vm, bm, cons(
            xa_air_mk_blk(
                -1,
                bm.get(xa_air_blk_name(blk)),
                xa_air_sroa_cl_dsts(xa_air_blk_params(blk), vm, None),
                xa_air_sroa_cl_insts(insts, 0, al_len(insts), vm, bm, None),
                xa_air_mk_term(
                    xa_air_term_op(term),
                    xa_air_sroa_cl_ops(xa_air_term_args(term), vm, bm, None),
                    xa_air_term_src(term),
                    xa_air_term_attrs(term)
                ),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Guard builder state `(vt taken bi cnt blocks records cur-name cur-insts)`: fresh SSA name `<base><n>`.
def xa_air_sroa_vg_fresh(base, st):
    nm = xa_air_opt_licm_fresh(base, "", nth(3, st), nth(0, st), nth(1, st))
    return cons(
        nm,
        [
            nth(0, st),
            map_put(nth(1, st), nm, True),
            nth(2, st),
            al_wrap((nth(3, st) + 1)),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st)
        ]
    )

# Fresh guard block name; returns (name . st).
def xa_air_sroa_vg_fresh_blk(st):
    nm = xa_air_opt_licm_fresh_blk("sroa_vg", nth(3, st), nth(2, st))
    return cons(
        nm,
        [
            nth(0, st),
            nth(1, st),
            map_put(nth(2, st), nm, True),
            al_wrap((nth(3, st) + 1)),
            nth(4, st),
            nth(5, st),
            nth(6, st),
            nth(7, st)
        ]
    )

# Appends an instruction to the current guard block.
def xa_air_sroa_vg_emit(ins, st):
    return [
        nth(0, st),
        nth(1, st),
        nth(2, st),
        nth(3, st),
        nth(4, st),
        nth(5, st),
        nth(6, st),
        cons(ins, nth(7, st))
    ]

# Emits `(= (<fresh> ty) (op args...))`; returns (var . st).
def xa_air_sroa_vg_def(base, ty, op, args, st):
    nr = xa_air_sroa_vg_fresh(base, st)
    return cons(
        [sym("var"), head(nr)],
        xa_air_sroa_vg_emit(xa_air_mk_inst([[head(nr), ty]], op, args, None, None, None), tail(nr))
    )

# Ends the current guard block with `term` and opens block `next` (nil for none).
def xa_air_sroa_vg_close(term, next, st):
    blk = xa_air_mk_blk(-1, nth(6, st), None, xa_air_list_to_vec(reverse(nth(7, st))), term, None)
    return [nth(0, st), nth(1, st), nth(2, st), nth(3, st), cons(blk, nth(4, st)), nth(5, st), next, None]

# Ends the current guard block with `br cnd next fail` and continues in a fresh block `next`.
def xa_air_sroa_vg_br(cnd, fail, st):
    nr = xa_air_sroa_vg_fresh_blk(st)
    return xa_air_sroa_vg_close(xa_air_mk_term("br", [cnd, [sym("blk-ref"), head(nr), None], fail], None, None), head(nr), tail(nr))

# Emits one equality check per constant slot of `keys` on the refined entry value `ur`, failing to `fail`.
def xa_air_sroa_vg_consts(keys, consts, ur, fail, st):
    if (keys is None):
        return st
    else:
        c = consts.get(head(keys))
        ty = head(c)
        x = xa_air_sroa_vg_def("sroa_vf", ty, "l.load", [[sym("imm-type"), ty], ur, [sym("imm-i"), head(keys)]], st)
        e = (
            (
                lambda y:
                    xa_air_sroa_vg_def("sroa_vk", "b1", "h.eq", [head(x), head(y)], tail(y))
            )(xa_air_sroa_vg_def("sroa_vc", "val", "h.const", [tail(c)], tail(x)))
            if al_equal(ty, "val")
            else xa_air_sroa_vg_def("sroa_vk", "b1", "l.eq", [head(x), tail(c)], tail(x))
        )
        return xa_air_sroa_vg_consts(tail(keys), consts, ur, fail, xa_air_sroa_vg_br(head(e), fail, tail(e)))

# Loads the varying fields of the refined entry value `ur`. Returns (slot -> (type . var) . st).
def xa_air_sroa_vg_loads(fields, ur, st, vals):
    if (fields is None):
        return cons(vals, st)
    else:
        k = head(head(fields))
        ty = tail(head(fields))
        x = xa_air_sroa_vg_def("sroa_vf", ty, "l.load", [[sym("imm-type"), ty], ur, [sym("imm-i"), k]], st)
        return xa_air_sroa_vg_loads(tail(fields), ur, tail(x), map_put(vals, k, cons(ty, head(x))))

# Operand `(type . op)` of slot `k` for the copy: a loaded field, an `h.const` of a `val` constant or the immediate.
def xa_air_sroa_vg_slot_op(k, vals, consts, st):
    v = vals.get(k)
    c = consts.get(k)
    if (not (v is None)):
        return cons(v, st)
    elif al_equal(head(c), "val"):
        r = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", [tail(c)], st)
        return cons(cons("val", head(r)), tail(r))
    else:
        return cons(c, st)

# Emits the initializing stores of a raw copy `p` for the slots `keys`.
def xa_air_sroa_vg_stores(keys, p, vals, consts, st):
    if (keys is None):
        return st
    else:
        o = xa_air_sroa_vg_slot_op(head(keys), vals, consts, st)
        return xa_air_sroa_vg_stores(tail(keys), p, vals, consts, xa_air_sroa_vg_emit(xa_air_mk_inst(
            None,
            "l.store",
            [[sym("imm-type"), head(head(o))], p, [sym("imm-i"), al_wrap((head(keys) + 5))], tail(head(o))],
            None,
            None,
            None
        ), tail(o)))

# Emits the elements `k`.. of a boxed vector copy and the `h.vec.new`. Returns (var . st).
def xa_air_sroa_vg_vec(n, k, vals, consts, st, acc):
    if (k >= n):
        return xa_air_sroa_vg_def("sroa_vr", "val", "h.vec.new", reverse(acc), st)
    else:
        o = xa_air_sroa_vg_slot_op(al_wrap((11 + al_wrap((k * 8)))), vals, consts, st)
        return xa_air_sroa_vg_vec(n, al_wrap((k + 1)), vals, consts, tail(o), cons(tail(head(o)), acc))

# Emits a fresh record of group `g`'s shape holding the fields of the refined entry value `ur`. Returns (var . st).
def xa_air_sroa_vg_build(ur, g, st):
    r0 = nth(4, g)
    ld = xa_air_sroa_vg_loads(nth(2, g), ur, st, {})
    if (nth(5, r0) is None):
        return xa_air_sroa_vg_vec(xa_air_sroa_vec_len(r0), 0, head(ld), nth(3, g), tail(ld), None)
    else:
        hdr = xa_air_sroa_r_hdr(r0)
        p = xa_air_sroa_vg_def("sroa_vp", "ptr", "l.alloc", [[sym("imm-i"), al_wrap((hdr // 256))], [sym("imm-i"), hdr]], tail(ld))
        s1 = xa_air_sroa_vg_stores(map_keys(xa_air_sroa_r_slots(r0)), head(p), head(ld), nth(3, g), tail(p))
        return xa_air_sroa_vg_def("sroa_vr", "val", "l.tag", [head(p), [sym("imm-i"), 5]], s1)

# Emits the guard and copy of entry value `u` for group `g`: kind and exact header tests, constant slot checks, field
# loads and a fresh record of the group shape, any failed test jumping to `fail`. Returns (var . st).
def xa_air_sroa_vg_ext(u, g, fail, st):
    r0 = nth(4, g)
    k = xa_air_sroa_r_kind(r0)
    c1 = xa_air_sroa_vg_def("sroa_vk", "b1", "h.is", [[sym("imm-kind"), k], u], st)
    ur = xa_air_sroa_vg_def("sroa_vu", "val", "h.refine", [u, [sym("imm-fact"), ["kind", k]]], xa_air_sroa_vg_br(head(c1), fail, tail(c1)))
    if al_equal(k, "pair"):
        a = xa_air_sroa_vg_def("sroa_vf", "val", "h.car", [head(ur)], tail(ur))
        d = xa_air_sroa_vg_def("sroa_vf", "val", "h.cdr", [head(ur)], tail(a))
        return xa_air_sroa_vg_def("sroa_vr", "val", "h.cons", [head(a), head(d)], tail(d))
    else:
        h = xa_air_sroa_vg_def("sroa_vh", "i64", "l.load", [[sym("imm-type"), "i64"], head(ur), [sym("imm-i"), al_wrap((0 - xa_air_sroa_r_tag(r0)))]], tail(ur))
        c2 = xa_air_sroa_vg_def("sroa_vk", "b1", "l.eq", [head(h), [sym("imm-i"), xa_air_sroa_r_hdr(r0)]], tail(h))
        s3 = xa_air_sroa_vg_consts(map_keys(nth(3, g)), nth(3, g), head(ur), fail, xa_air_sroa_vg_br(head(c2), fail, tail(c2)))
        return xa_air_sroa_vg_build(head(ur), g, s3)

# Entry-value positions `(j . group)` of one entry edge: versioned parameters fed a variable that aliases no root.
def xa_air_sroa_ve_exts(args, j: int, gm, vx, acc):
    if (args is None):
        return reverse(acc)
    else:
        g = (None if (gm is None) else gm.get(j))
        nm = xa_air_sroa_vname(head(args))
        ext = (
            al_bool((not (g is None))) and
            (
                al_bool((not (nm is None))) and
                al_bool((not ((nm in nth(1, vx)) and ((nth(1, vx)).get(nm) in nth(2, vx)))))
            )
        )
        return xa_air_sroa_ve_exts(tail(args), al_wrap((j + 1)), gm, vx, (cons(cons(j, g), acc) if al_truthy(ext) else acc))

# Guards and copies every entry value of `ex`. Returns (index -> copy var . st), recording the copies in `st`.
def xa_air_sroa_vg_exts(ex, args, fail, st, subs):
    if (ex is None):
        return cons(subs, st)
    else:
        j = head(head(ex))
        r = xa_air_sroa_vg_ext(nth(j, args), tail(head(ex)), fail, st)
        s1 = tail(r)
        return xa_air_sroa_vg_exts(tail(ex), args, fail, [
            nth(0, s1),
            nth(1, s1),
            nth(2, s1),
            nth(3, s1),
            nth(4, s1),
            cons(nth(1, head(r)), nth(5, s1)),
            nth(6, s1),
            nth(7, s1)
        ], map_put(subs, j, head(r)))

# Edge arguments with the guarded positions replaced by their copies.
def xa_air_sroa_ve_subargs(args, j: int, subs, acc):
    if (args is None):
        return reverse(acc)
    else:
        r = subs.get(j)
        return xa_air_sroa_ve_subargs(tail(args), al_wrap((j + 1)), subs, cons((head(args) if (r is None) else r), acc))

# Routes one edge through a guard chain when it feeds an unknown value to a versioned parameter: success copies the
# value and continues into the loop, failure takes `bm` (a fixed edge, or the clone of the target under the map `bm`).
# Returns (edge . st).
def xa_air_sroa_ve_edge(ref, vx, bm, st):
    ex = xa_air_sroa_ve_exts(nth(2, ref), 0, (nth(0, vx)).get(nth(1, ref)), vx, None)
    if (ex is None):
        return cons(ref, st)
    else:
        nr = xa_air_sroa_vg_fresh_blk(st)
        s0 = tail(nr)
        s1 = [nth(0, s0), nth(1, s0), nth(2, s0), nth(3, s0), nth(4, s0), nth(5, s0), head(nr), None]
        gr = xa_air_sroa_vg_exts(ex, nth(2, ref), ([sym("blk-ref"), bm.get(nth(1, ref)), nth(2, ref)] if mapp(bm) else bm), s1, {})
        jt = xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), nth(1, ref), xa_air_sroa_ve_subargs(nth(2, ref), 0, head(gr), None)]],
            None,
            None
        )
        return cons([sym("blk-ref"), head(nr), None], xa_air_sroa_vg_close(jt, None, tail(gr)))

# Rewrites the entry terminator operands edge by edge. Returns (ops . st).
def xa_air_sroa_ve_ops(ops, vx, bm, st, acc):
    if (ops is None):
        return cons(reverse(acc), st)
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("blk-ref")):
            r = xa_air_sroa_ve_edge(op, vx, bm, st)
            return xa_air_sroa_ve_ops(tail(ops), vx, bm, tail(r), cons(head(r), acc))
        elif (al_eq(tag, sym("sw-arm")) and al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))):
            r = xa_air_sroa_ve_edge(nth(2, op), vx, bm, st)
            return xa_air_sroa_ve_ops(tail(ops), vx, bm, tail(r), cons([sym("sw-arm"), nth(1, op), head(r)], acc))
        else:
            return xa_air_sroa_ve_ops(tail(ops), vx, bm, st, cons(op, acc))

# True when some edge of `ops` feeds an unknown value to a versioned parameter.
def xa_air_sroa_ve_any_p(ops, vx):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        pairp(xa_air_sroa_ve_exts(nth(2, head(ops)), 0, (nth(0, vx)).get(nth(1, head(ops))), vx, None))):
        return True
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_sroa_ve_any_p(cons(nth(2, head(ops)), tail(ops)), vx)
    else:
        return xa_air_sroa_ve_any_p(tail(ops), vx)

# Extends the guard tails of an already versioned function: each tail edge feeding unknown values (fields an earlier
# copy loaded) to versioned parameters gets its own guard chain failing to the tail's failure edge. Returns
# (fn . copy-names).
def xa_air_sroa_chain_extend(fn, vx):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    st0 = [
        xa_air_sroa_defnames(blocks, 0, nb, {}),
        {},
        xa_air_sroa_blkidx(blocks, 0, nb, {}),
        0,
        None,
        None,
        None,
        None
    ]
    r = xa_air_sroa_ce_blocks(blocks, 0, nb, vx, st0, None)
    return cons(
        xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_append_fast(head(r), reverse(nth(4, tail(r)))))),
        nth(5, tail(r))
    )

# Blocks with every guard tail terminator routed through new guard chains. Returns (blocks . st).
def xa_air_sroa_ce_blocks(blocks, b, nb, vx, st, acc):
    if (b >= nb):
        return cons(reverse(acc), st)
    else:
        blk = al_vec_ref(blocks, b)
        f = (nth(3, vx)).get(b)
        term = xa_air_blk_term(blk)
        er = (None if (f is None) else xa_air_sroa_ve_ops(xa_air_term_args(term), vx, f, st, None))
        return xa_air_sroa_ce_blocks(blocks, al_wrap((b + 1)), nb, vx, (st if (er is None) else tail(er)), cons(
            (
                blk
                if (er is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_mk_term(xa_air_term_op(term), head(er), xa_air_term_src(term), xa_air_term_attrs(term)),
                    xa_air_blk_attrs(blk)
                )
            ),
            acc
        ))

# Loop-versioned copy of `fn` under plan `vx`: the entry block, its guard chains, the blocks to optimize and a renamed
# original copy behind every failed guard. Returns (fn . copy-names).
def xa_air_sroa_version(fn, vx):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_sroa_defnames(blocks, 0, nb, {})
    cm = xa_air_sroa_cl_maps(blocks, 1, nb, vt, xa_air_sroa_blkidx(blocks, 0, nb, {}), {}, {}, {})
    e = blocks[0]
    term = xa_air_blk_term(e)
    er = xa_air_sroa_ve_ops(xa_air_term_args(term), vx, nth(1, cm), [vt, nth(3, cm), nth(2, cm), 0, None, None, None, None], None)
    ne = xa_air_mk_blk(
        0,
        xa_air_blk_name(e),
        xa_air_blk_params(e),
        xa_air_blk_insts(e),
        xa_air_mk_term(xa_air_term_op(term), head(er), xa_air_term_src(term), xa_air_term_attrs(term)),
        xa_air_blk_attrs(e)
    )
    ob = xa_air_sroa_cl_blocks(blocks, 1, nb, nth(0, cm), nth(1, cm), None)
    body = tail(xa_air_opt_licm_vec_to_list(blocks, al_wrap((nb - 1)), None))
    return cons(
        xa_air_opt_rebuild_fn(
            fn,
            xa_air_list_to_vec(cons(ne, xa_append_fast(body, xa_append_fast(reverse(nth(4, tail(er))), ob))))
        ),
        nth(5, tail(er))
    )

# Name -> function index of a module's functions.
def xa_air_sroa_fn_map(fns, m):
    if (fns is None):
        return m
    else:
        return xa_air_sroa_fn_map(tail(fns), map_put(m, xa_air_fn_name(head(fns)), head(fns)))

# True when every attribute of a closure call site is semantic-free for a direct call: `pure`, `cap` (the inliner checks
# the callee's capabilities) or a `ret-guard` of `any`.
def xa_air_sroa_clo_attrs_ok(attrs):
    if (attrs is None):
        return True
    elif (not pairp(head(attrs))):
        return None
    elif (al_equal(head(head(attrs)), "pure") or al_equal(head(head(attrs)), "cap")):
        return xa_air_sroa_clo_attrs_ok(tail(attrs))
    elif (al_equal(head(head(attrs)), "ret-guard") and al_equal(nth(1, head(attrs)), "any")):
        return xa_air_sroa_clo_attrs_ok(tail(attrs))
    else:
        return None

# True when every parameter spec of `ps` has type `val`.
def xa_air_sroa_all_val_p(ps):
    if (ps is None):
        return True
    elif (not al_equal(str(xa_air_v_param_type(head(ps))), "val")):
        return None
    else:
        return xa_air_sroa_all_val_p(tail(ps))

# True when `fn` can stand behind a devirtualized closure: one `val` result, `val` parameters, no instrumentation or
# special entry attribute and no variadic result.
def xa_air_sroa_lam_ok_p(fn):
    return (
        (
            (
                (
                    al_bool(al_num_eq(xa_list_len(xa_air_blk_params(xa_air_fn_blocks(fn)[0])), xa_list_len(xa_air_fn_params(fn))))
                    if al_truthy(xa_air_sroa_all_val_p(xa_air_fn_params(fn)))
                    else None
                )
                if (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))
                else None
            )
            if al_equal(xa_air_fn_rets(fn), ["val"])
            else None
        )
        if (not (fn is None))
        else None
    )

# Collects `l.clo.self` results of one block's instructions into the set `s`.
def xa_air_sroa_self_insts(insts, i, n, s):
    if (i >= n):
        return s
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_sroa_self_insts(insts, al_wrap((i + 1)), n, (
            map_put(s, xa_air_sroa_dst1(ins), True)
            if (al_equal(str(xa_air_inst_op(ins)), "l.clo.self") and (not (xa_air_sroa_dst1(ins) is None)))
            else s
        ))

# Environment rewrite of one block of a lambda: capture loads become cap parameters (`subst`), `l.clo.self` and those
# loads are deleted (`dels`). Returns `(subst dels)` or nil when the closure itself is used any other way.
def xa_air_sroa_env_insts(insts, i, n, b, selfs, ncaps, cps, st):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        hit = al_bool((al_len(xa_air_sroa_count_refs(args, selfs, {})) > 0))
        off = (xa_air_sroa_imm_int(nth(2, args)) if al_num_eq(xa_list_len(args), 3) else None)
        k = (-1 if (off is None) else al_wrap((al_wrap((off - 36)) // 8)))
        cap_p = (
            (
                al_equal(op, "l.load") and
                (
                    al_equal(xa_air_sroa_imm_type(head(args)), "val") and
                    (
                        al_bool((xa_air_sroa_vname(nth(1, args)) in selfs)) and
                        (
                            al_bool((not (off is None))) and
                            (
                                al_bool((off >= 36)) and
                                (
                                    al_bool(al_num_eq((al_wrap((off - 36)) % 8), 0)) and
                                    (al_bool((k < ncaps)) and al_bool((not (xa_air_sroa_dst1(ins) is None))))
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(hit)
            else None
        )
        if al_equal(op, "l.clo.self"):
            return xa_air_sroa_env_insts(insts, al_wrap((i + 1)), n, b, selfs, ncaps, cps, [nth(0, st), map_put(nth(1, st), xa_air_sroa_key(b, i), True)])
        elif (not al_truthy(hit)):
            return xa_air_sroa_env_insts(insts, al_wrap((i + 1)), n, b, selfs, ncaps, cps, st)
        elif al_truthy(cap_p):
            return xa_air_sroa_env_insts(insts, al_wrap((i + 1)), n, b, selfs, ncaps, cps, [
                map_put(nth(0, st), xa_air_sroa_dst1(ins), [sym("var"), nth(k, cps)]),
                map_put(nth(1, st), xa_air_sroa_key(b, i), True)
            ])
        else:
            return None

# Environment rewrite over every block of a lambda (terminators may not use the closure). Returns `(subst dels)` or nil.
def xa_air_sroa_env_blocks(blocks, b, nb, selfs, ncaps, cps, st):
    if ((st is None) or (b >= nb)):
        return st
    elif (al_len(xa_air_sroa_count_refs(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, b))), selfs, {})) > 0):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_env_blocks(blocks, al_wrap((b + 1)), nb, selfs, ncaps, cps, xa_air_sroa_env_insts(insts, 0, al_len(insts), b, selfs, ncaps, cps, st))

# Instructions of one block without the keys of `dels`.
def xa_air_sroa_keep_insts(insts, i, n, b, dels, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_sroa_keep_insts(insts, al_wrap((i + 1)), n, b, dels, (acc if (xa_air_sroa_key(b, i) in dels) else cons(al_vec_ref(insts, i), acc)))

# Blocks without the deleted instructions; the entry block gets `pre` prepended to its parameters.
def xa_air_sroa_env_rebuild(blocks, b, nb, dels, pre, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        return xa_air_sroa_env_rebuild(blocks, al_wrap((b + 1)), nb, dels, pre, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                (xa_append_fast(pre, xa_air_blk_params(blk)) if al_num_eq(b, 0) else xa_air_blk_params(blk)),
                xa_air_sroa_keep_insts(insts, 0, al_len(insts), b, dels, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Fresh parameter specs `(name val nil)` for `n` captured values.
def xa_air_sroa_cap_params(n, k: int, vt, taken, acc):
    if (k >= n):
        return reverse(acc)
    else:
        nm = xa_air_opt_licm_fresh("sroa_cap", "", k, vt, taken)
        return xa_air_sroa_cap_params(n, al_wrap((k + 1)), vt, map_put(taken, nm, True), cons([nm, "val", None], acc))

# Builds the function `name` taking `pre` (fresh parameter specs) before the parameters of `fn`, over `blocks`.
def xa_air_sroa_mk_like(fn, name, pre, blocks):
    return xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            name,
            xa_append_fast(pre, xa_air_fn_params(fn)),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            blocks,
            {},
            None,
            {},
            xa_air_fn_attrs(fn)
        ),
        blocks
    )

# Environment-unpacked copy `name` of lambda `fn` for `ncaps` captures: the captures become leading parameters and every
# capture load reads them, or nil when the lambda uses its closure any other way.
def xa_air_sroa_env_fn(fn, ncaps, name):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    selfs = xa_air_sroa_self_scan(blocks, 0, nb, {})
    vt = xa_air_sroa_defnames(blocks, 0, nb, {})
    pre = xa_air_sroa_cap_params(ncaps, 0, vt, {}, None)
    cps = xa_air_sroa_dst_names(reverse(pre), None)
    st = xa_air_sroa_env_blocks(blocks, 0, nb, selfs, ncaps, cps, [{}, {}])
    if (st is None):
        return None
    else:
        bs = xa_air_sroa_env_rebuild(blocks, 0, nb, nth(1, st), pre, None)
        return xa_air_sroa_mk_like(fn, name, pre, xa_air_opt_apply_subst_blks(bs, 0, nb, nth(0, st), None))

# `l.clo.self` results of every block.
def xa_air_sroa_self_scan(blocks, b, nb, s):
    if (b >= nb):
        return s
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_self_scan(blocks, al_wrap((b + 1)), nb, xa_air_sroa_self_insts(insts, 0, al_len(insts), s))

# Data kinds under which an unpacked lambda or specialized higher-order function is checked as an inline candidate.
def xa_air_sroa_clo_kinds(dk):
    return map_put(map_put(dk, sym("rt-ok"), True), sym("trap-ok"), True)

# Fresh module-unique name `<base>__sroa_env<k>`.
def xa_air_sroa_clo_name(base, fm, pend, k: int):
    nm = (base + ("__sroa_env" + number_to_string(k)))
    if ((nm in fm) or (nm in pend)):
        return xa_air_sroa_clo_name(base, fm, pend, al_wrap((k + 1)))
    else:
        return nm

# Local closure roots of one block: `name -> (target nparams caps)` for each `h.clo.new` of a known lambda.
def xa_air_sroa_clo_insts(insts, i, n, fm, roots):
    if (i >= n):
        return roots
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        d0 = xa_air_sroa_dst1(ins)
        tgt = (
            fm.get(str(nth(1, head(args))))
            if ((not (d0 is None)) and
                al_equal(str(xa_air_inst_op(ins)), "h.clo.new") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        ok = (
            (
                (
                    al_bool((not al_truthy(xa_air_v_is_consuming_p(ins)))) and
                    al_bool((not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))))
                )
                if al_truthy(xa_air_sroa_lam_ok_p(tgt))
                else None
            )
            if (not (tgt is None))
            else None
        )
        return xa_air_sroa_clo_insts(insts, al_wrap((i + 1)), n, fm, (
            map_put(roots, d0, [xa_air_fn_name(tgt), xa_list_len(xa_air_fn_params(tgt)), tail(args)])
            if al_truthy(ok)
            else roots
        ))

# Local closure roots of a function.
def xa_air_sroa_clo_roots(blocks, b, nb, fm, roots):
    if (b >= nb):
        return roots
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_clo_roots(blocks, al_wrap((b + 1)), nb, fm, xa_air_sroa_clo_insts(insts, 0, al_len(insts), fm, roots))

# Aliases each parameter of the components `labs` fed by exactly one closure root. Returns (alias . pmap).
def xa_air_sroa_clo_alias_grps(labs, gm, inc, alias, roots, cand, pmap):
    if (labs is None):
        return cons(alias, pmap)
    else:
        ps = gm.get(head(labs))
        fe = xa_air_sroa_gf(ps, inc, alias, roots, cand, cons({}, None))
        fs = map_keys(head(fe))
        if (pairp(fs) and (tail(fs) is None) and (not al_truthy(tail(fe)))):
            return xa_air_sroa_clo_alias_grps(tail(labs), gm, inc, xa_air_sroa_clo_alias_ps(ps, head(fs), alias), roots, cand, xa_air_sroa_clo_pmap(ps, cand, pmap))
        else:
            return xa_air_sroa_clo_alias_grps(tail(labs), gm, inc, alias, roots, cand, pmap)

# Maps every name of `ps` to root `rn`.
def xa_air_sroa_clo_alias_ps(ps, rn, alias):
    if (ps is None):
        return alias
    else:
        return xa_air_sroa_clo_alias_ps(tail(ps), rn, map_put(alias, head(ps), rn))

# Records the `(block . index)` of every parameter of `ps`.
def xa_air_sroa_clo_pmap(ps, cand, pmap):
    if (ps is None):
        return pmap
    else:
        return xa_air_sroa_clo_pmap(tail(ps), cand, map_put(pmap, head(ps), cand.get(head(ps))))

# Aliases of the closure roots through block parameters every edge feeds with one closure (greatest fixed point, so a
# closure carried unchanged around a loop stays known). Returns (alias . pmap).
def xa_air_sroa_clo_alias(blocks, nb, badt, roots):
    alias = xa_air_sroa_seed_alias(map_keys(roots), {})
    inc = xa_air_sroa_inc_src(blocks, 0, nb, {})
    cand0 = xa_air_sroa_gc_blocks(blocks, 0, nb, inc, badt, alias, {})
    names = map_keys(cand0)
    n = al_wrap((xa_list_len(names) + 1))
    if (names is None):
        return cons(alias, {})
    else:
        cand = xa_air_sroa_gc_fix(names, inc, alias, roots, cand0, None, n)
        pairs = xa_air_sroa_gc_pairs(names, inc, cand, None)
        gm = xa_air_sroa_lab_groups(names, xa_air_sroa_lab_fix(pairs, xa_air_sroa_lab_init(names, 0, {}), n), cand, {})
        return xa_air_sroa_clo_alias_grps(map_keys(gm), gm, inc, alias, roots, cand, {})

# Site of a closure use at operand `pos` of instruction `ins`, or nil when it escapes: 'fc (`rt_b_funcall`), 'clo
# (`call.clo`) with the target's arity, or `(hof . name)` (the closure passed to a known function).
def xa_air_sroa_clo_site(ins, pos, info, fm, fname):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    one = (
        pairp(dsts) and
        (al_bool((tail(dsts) is None)) and al_equal(str(xa_air_v_dst_type(head(dsts))), "val"))
    )
    aok = xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins))
    n = xa_list_len(args)
    if (not (al_truthy(one) and al_truthy(aok))):
        return None
    elif (al_equal(op, "call.rt") and
        al_num_eq(pos, 1) and
        al_equal(xa_air_v_callee_name(args), "rt_b_funcall") and
        al_num_eq(al_wrap((n - 2)), nth(1, info))):
        return sym("fc")
    elif (al_equal(op, "call.clo") and al_num_eq(pos, 0) and al_num_eq(al_wrap((n - 1)), nth(1, info))):
        return sym("clo")
    elif (al_equal(op, "call") and
        (pos >= 1) and
        (xa_air_inst_attrs(ins) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        (xa_air_v_callee_name(args) in fm) and
        (not al_equal(xa_air_v_callee_name(args), fname))):
        return [sym("hof"), xa_air_v_callee_name(args), pos]
    else:
        return None

# Classifies the closure uses of one block's instructions. Returns `(bad sites)`, sites mapping a root to `(key . site)`.
def xa_air_sroa_clo_cls_insts(insts, i, n, b, cctx, st):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        good = nth(0, cctx)
        hits = xa_air_sroa_alias_args(xa_air_inst_args(ins), 0, nth(4, cctx), good, None)
        rn = (tail(head(hits)) if (pairp(hits) and (tail(hits) is None)) else None)
        s = (
            None
            if (rn is None)
            else xa_air_sroa_clo_site(ins, head(head(hits)), good.get(rn), nth(2, cctx), nth(3, cctx))
        )
        return xa_air_sroa_clo_cls_insts(insts, al_wrap((i + 1)), n, b, cctx, (st if (hits is None) else ([xa_air_sroa_mark_bad(hits, nth(0, st)), nth(1, st)] if (s is None) else [nth(0, st), map_put(nth(1, st), rn, cons(cons(xa_air_sroa_key(b, i), s), (nth(1, st)).get(rn)))])))

# Classifies a terminator: a `tailcall.clo` of a closure with matching arity is a 'tail site (keyed -1-b); other
# operands escape unless they are edges into a parameter aliasing the same closure.
def xa_air_sroa_clo_cls_term(term, b, cctx, st):
    args = xa_air_term_args(term)
    good = nth(0, cctx)
    hits = xa_air_sroa_alias_args(args, 0, nth(4, cctx), good, None)
    rn = (
        tail(head(hits))
        if (pairp(hits) and (tail(hits) is None) and al_num_eq(head(head(hits)), 0))
        else None
    )
    if ((not (rn is None)) and
        al_equal(str(xa_air_term_op(term)), "tailcall.clo") and
        al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(term))) and
        al_num_eq(al_wrap((xa_list_len(args) - 1)), nth(1, good.get(rn)))):
        return [
            nth(0, st),
            map_put(nth(1, st), rn, cons(cons(al_wrap((-1 - b)), sym("tail")), (nth(1, st)).get(rn)))
        ]
    else:
        return [xa_air_sroa_classify_term(args, nth(4, cctx), good, nth(0, st)), nth(1, st)]

# Classifies the closure uses of every block. Returns `(bad sites)`.
def xa_air_sroa_clo_cls(blocks, b, nb, cctx, st):
    if (b >= nb):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        s1 = xa_air_sroa_clo_cls_insts(insts, 0, al_len(insts), b, cctx, st)
        return xa_air_sroa_clo_cls(blocks, al_wrap((b + 1)), nb, cctx, xa_air_sroa_clo_cls_term(xa_air_blk_term(blk), b, cctx, s1))

# Closure analysis of a function: `(roots alias pmap bad sites)` for the closure roots `roots`.
def xa_air_sroa_clo_analyze(fn, roots, fm):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, {}, {})
    ap = xa_air_sroa_clo_alias(blocks, nb, tail(cfg), roots)
    ectx = [None, head(ap), blocks, xa_air_sroa_blkidx(blocks, 0, nb, {}), tail(ap), None, {}, {}, {}]
    cl = xa_air_sroa_clo_cls(blocks, 0, nb, [roots, head(ap), fm, xa_air_fn_name(fn), ectx], [{}, {}])
    return [roots, head(ap), tail(ap), nth(0, cl), nth(1, cl)]

# First closure root of `rns` free of escapes with at least one site, or nil.
def xa_air_sroa_clo_pick(rns, an):
    if (rns is None):
        return None
    elif ((not (head(rns) in nth(3, an))) and pairp((nth(4, an)).get(head(rns)))):
        return head(rns)
    else:
        return xa_air_sroa_clo_pick(tail(rns), an)

# First higher-order site `(key . (hof . name))` among `sites`, or nil.
def xa_air_sroa_clo_hof_site(sites):
    if (sites is None):
        return None
    elif pairp(tail(head(sites))):
        return head(sites)
    else:
        return xa_air_sroa_clo_hof_site(tail(sites))

# Instruction at key `key` of a block vector.
def xa_air_sroa_inst_at(blocks, key):
    return al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_wrap((key // 1048576)))), (key % 1048576))

# List `xs` without its element at index `k`.
def xa_air_sroa_drop_nth(xs, k: int, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(k, 0):
        return xa_append_fast(reverse(acc), tail(xs))
    else:
        return xa_air_sroa_drop_nth(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Variable operands of parameter specs.
def xa_air_sroa_param_vars(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_sroa_param_vars(tail(ps), cons([sym("var"), nth(0, head(ps))], acc))

# Direct call of a devirtualized closure site: `(call (sym tgt) caps... rest...)` with the site's results and facts.
def xa_air_sroa_clo_call(ins, tgt, caps, rest):
    return xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "call",
        cons([sym("imm-sym"), tgt], xa_append_fast(caps, rest)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        None
    )

# Instruction replacements of the direct sites `sites` (key -> inst) for target `tgt` and captured operands `caps`.
def xa_air_sroa_clo_reps(sites, blocks, tgt, caps, reps):
    if (sites is None):
        return reps
    else:
        k = head(head(sites))
        s = tail(head(sites))
        ins = (None if (k < 0) else xa_air_sroa_inst_at(blocks, k))
        args = (None if (ins is None) else xa_air_inst_args(ins))
        return xa_air_sroa_clo_reps(tail(sites), blocks, tgt, caps, (map_put(reps, k, xa_air_sroa_clo_call(ins, tgt, caps, tail(tail(args)))) if al_eq(s, sym("fc")) else (map_put(reps, k, xa_air_sroa_clo_call(ins, tgt, caps, tail(args))) if al_eq(s, sym("clo")) else reps)))

# Terminator replacements of the tail sites (block -> (extra-inst . term)): a direct `tailcall` when `spec`, else a
# direct call returning its result. Returns (treps . taken).
def xa_air_sroa_clo_treps(sites, blocks, tgt, caps, spec, vt, taken, treps):
    if (sites is None):
        return cons(treps, taken)
    else:
        k = head(head(sites))
        b = al_wrap((-1 - k))
        term = (xa_air_blk_term(al_vec_ref(blocks, b)) if (k < 0) else None)
        rest = (None if (term is None) else tail(xa_air_term_args(term)))
        cargs = cons([sym("imm-sym"), tgt], xa_append_fast(caps, rest))
        nm = (
            None
            if ((term is None) or al_truthy(spec))
            else xa_air_opt_licm_fresh("sroa_ct", "", b, vt, taken)
        )
        return xa_air_sroa_clo_treps(tail(sites), blocks, tgt, caps, spec, vt, (taken if (nm is None) else map_put(taken, nm, True)), (treps if (term is None) else (map_put(treps, b, cons(None, xa_air_mk_term("tailcall", cargs, xa_air_term_src(term), None))) if al_truthy(spec) else map_put(treps, b, cons(
            xa_air_mk_inst([[nm, "val"]], "call", cargs, None, xa_air_term_src(term), None),
            xa_air_mk_term("ret", [[sym("var"), nm]], xa_air_term_src(term), None)
        )))))

# Dropped alias parameters of closure root `rn`: block name -> indices.
def xa_air_sroa_clo_drop(ps, alias, pmap, rn, drop):
    if (ps is None):
        return drop
    else:
        pj = pmap.get(head(ps))
        return xa_air_sroa_clo_drop(tail(ps), alias, pmap, rn, (
            map_put(drop, head(pj), cons(tail(pj), drop.get(head(pj))))
            if al_equal(alias.get(head(ps)), rn)
            else drop
        ))

# Instructions of one block under the replacements `reps`, reversed onto `acc`.
def xa_air_sroa_clo_rw_insts(insts, i, n, b, reps, acc):
    if (i >= n):
        return acc
    else:
        r = reps.get(xa_air_sroa_key(b, i))
        return xa_air_sroa_clo_rw_insts(insts, al_wrap((i + 1)), n, b, reps, cons((al_vec_ref(insts, i) if (r is None) else r), acc))

# Rewrites every block for closure devirtualization: replaced instructions and terminators, alias parameters and
# their edge arguments dropped.
def xa_air_sroa_clo_rw(blocks, b, nb, reps, treps, drop, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        tr = treps.get(b)
        tbl = [{}, {}, {}, drop, {}, None]
        ri = xa_air_sroa_clo_rw_insts(insts, 0, al_len(insts), b, reps, None)
        t0 = xa_air_blk_term(blk)
        term = (
            xa_air_mk_term(
                xa_air_term_op(t0),
                xa_air_sroa_subst_ops(xa_air_term_args(t0), tbl, None),
                xa_air_term_src(t0),
                xa_air_term_attrs(t0)
            )
            if (tr is None)
            else tail(tr)
        )
        return xa_air_sroa_clo_rw(blocks, al_wrap((b + 1)), nb, reps, treps, drop, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                bname,
                xa_air_sroa_rw_params(xa_air_blk_params(blk), 0, drop.get(bname), None, tbl, None),
                xa_air_list_to_vec(reverse((cons(head(tr), ri) if ((not (tr is None)) and (not (head(tr) is None))) else ri))),
                term,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Devirtualized blocks of closure root `rn` under analysis `an`: every site calls `tgt` with `caps` directly (tail sites
# as a direct tailcall when `spec`), alias parameters dropped, plus the extra dropped parameters `drop0`.
def xa_air_sroa_clo_apply(blocks, an, rn, tgt, caps, spec, drop0):
    sites = (nth(4, an)).get(rn)
    nb = al_len(blocks)
    tr = xa_air_sroa_clo_treps(sites, blocks, tgt, caps, spec, xa_air_sroa_defnames(blocks, 0, nb, {}), {}, {})
    return xa_air_sroa_clo_rw(blocks, 0, nb, xa_air_sroa_clo_reps(sites, blocks, tgt, caps, {}), head(tr), xa_air_sroa_clo_drop(map_keys(nth(2, an)), nth(1, an), nth(2, an), rn, drop0), None)

# True when no block of `blocks` ends in a direct or unknown tail call.
def xa_air_sroa_no_tail_p(blocks, b: int, nb: int):
    if (b >= nb):
        return True
    elif al_truthy((
        lambda op:
            (al_equal(op, "tailcall") or (al_equal(op, "tailcall.u") or al_equal(op, "tailcall.clo")))
    )(str(xa_air_term_op(xa_air_blk_term(al_vec_ref(blocks, b)))))):
        return None
    else:
        return xa_air_sroa_no_tail_p(blocks, al_wrap((b + 1)), nb)

# True when a site list holds a tail site.
def xa_air_sroa_has_tail_p(sites):
    if (sites is None):
        return None
    elif al_eq(tail(head(sites)), sym("tail")):
        return True
    else:
        return xa_air_sroa_has_tail_p(tail(sites))

# Specialization `name` of higher-order function `h` for a closure passed as its parameter `idx`: the parameter becomes
# leading capture parameters and every call of it a direct call of `tgt`. Nil when `h` uses the closure otherwise.
def xa_air_sroa_hof_spec(h, idx, tgt, nparams, ncaps, name, fm):
    blocks = xa_air_fn_blocks(h)
    nb = al_len(blocks)
    e = blocks[0]
    p = nth(idx, xa_air_blk_params(e))
    v = (None if (p is None) else xa_air_v_param_name(p))
    roots = ({} if (v is None) else map_put({}, v, [tgt, nparams, None]))
    an = (
        None
        if ((v is None) or (not al_truthy(xa_air_sroa_lam_ok_p(h))))
        else xa_air_sroa_clo_analyze(h, roots, fm)
    )
    sites = (None if (an is None) else (nth(4, an)).get(v))
    if ((an is None) or
        (v in nth(3, an)) or
        (sites is None) or
        (not (xa_air_sroa_clo_hof_site(sites) is None))):
        return None
    else:
        pre = xa_air_sroa_cap_params(ncaps, 0, xa_air_sroa_defnames(blocks, 0, nb, {}), {}, None)
        bs = xa_air_sroa_clo_apply(blocks, an, v, tgt, xa_air_sroa_param_vars(pre, None), True, map_put({}, xa_air_blk_name(e), [idx]))
        bs2 = xa_air_sroa_env_rebuild(bs, 0, nb, {}, pre, None)
        return xa_air_opt_rebuild_fn(
            xa_air_mk_fn(
                name,
                xa_append_fast(pre, xa_air_sroa_drop_nth(xa_air_fn_params(h), idx, None)),
                xa_air_fn_rets(h),
                xa_air_fn_effects(h),
                xa_air_fn_caps(h),
                bs2,
                {},
                None,
                {},
                xa_air_fn_attrs(h)
            ),
            bs2
        )

# True when an operand list names one of the functions of `pend` by symbol.
def xa_air_sroa_names_pend_p(ops, pend):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("imm-sym")) and (str(nth(1, head(ops))) in pend)):
        return True
    else:
        return xa_air_sroa_names_pend_p(tail(ops), pend)

# True when some instruction of `insts` names a function of `pend`.
def xa_air_sroa_insts_pend_p(insts, i: int, n: int, pend):
    if (i >= n):
        return None
    elif al_truthy(xa_air_sroa_names_pend_p(xa_air_inst_args(al_vec_ref(insts, i)), pend)):
        return True
    else:
        return xa_air_sroa_insts_pend_p(insts, al_wrap((i + 1)), n, pend)

# True when some block still refers to a function of `pend` (an unpacked lambda the inliner did not splice).
def xa_air_sroa_refs_pend_p(blocks, b: int, nb: int, pend):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        return al_or(
            xa_air_sroa_insts_pend_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pend),
            lambda: al_or(
                xa_air_sroa_names_pend_p(xa_air_term_args(xa_air_blk_term(blk)), pend),
                lambda: xa_air_sroa_refs_pend_p(blocks, al_wrap((b + 1)), nb, pend)
            )
        )

# Instructions of one block without the unused `h.clo.new` of the devirtualized closures `names`.
def xa_air_sroa_dead_clo_insts(insts, i: int, n: int, names, uses, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        d0 = xa_air_sroa_dst1(ins)
        dead = (
            al_bool((not (d0 is None))) and
            (
                al_bool((d0 in names)) and
                (al_equal(str(xa_air_inst_op(ins)), "h.clo.new") and al_bool((not (d0 in uses))))
            )
        )
        return xa_air_sroa_dead_clo_insts(insts, al_wrap((i + 1)), n, names, uses, (acc if al_truthy(dead) else cons(ins, acc)))

# Blocks without the unused allocations of the devirtualized closures.
def xa_air_sroa_dead_clo_blks(blocks, b: int, nb: int, names, uses, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        return xa_air_sroa_dead_clo_blks(blocks, al_wrap((b + 1)), nb, names, uses, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_sroa_dead_clo_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), names, uses, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Devirtualizes the higher-order site `site` of closure `rn` (unpacked lambda `ename`): the callee is specialized for
# the closure and inlined. Returns the new function, or nil when specialization or inlining fails.
def xa_air_sroa_clo_hof(fn, an, rn, site, ename, fm, dk, pend):
    info = (nth(0, an)).get(rn)
    hname = nth(1, tail(site))
    pos = nth(2, tail(site))
    sname = xa_air_sroa_clo_name(hname, fm, pend, 0)
    hc = xa_air_sroa_hof_spec(fm.get(hname), al_wrap((pos - 1)), ename, nth(1, info), xa_list_len(nth(2, info)), sname, fm)
    if ((hc is None) or
        (not al_truthy(xa_air_opt_h_inline_callee_ok_p(hc, xa_air_sroa_clo_kinds(dk))))):
        return None
    else:
        blocks = xa_air_fn_blocks(fn)
        ins = xa_air_sroa_inst_at(blocks, head(site))
        call = xa_air_sroa_clo_call(ins, sname, nth(2, info), xa_air_sroa_drop_nth(tail(xa_air_inst_args(ins)), al_wrap((pos - 1)), None))
        bs = xa_air_sroa_clo_rw(blocks, 0, al_len(blocks), map_put({}, head(site), call), {}, {}, None)
        fn2 = xa_air_opt_h_inline_fn(xa_air_opt_rebuild_fn(fn, bs), map_put({}, sname, hc), {})
        b2 = xa_air_fn_blocks(fn2)
        if al_truthy(xa_air_sroa_refs_pend_p(b2, 0, al_len(b2), map_put({}, sname, True))):
            return None
        else:
            return fn2

# One devirtualization step for closure `rn`: its unpacked lambda `ef` replaces either one higher-order site
# (specialized and inlined) or every direct site. Returns the new function, or nil when the step is not possible.
def xa_air_sroa_clo_step(fn, an, rn, ef, fm, dk, pend):
    sites = (nth(4, an)).get(rn)
    hs = xa_air_sroa_clo_hof_site(sites)
    ename = xa_air_fn_name(ef)
    eb = xa_air_fn_blocks(ef)
    if (not al_truthy(xa_air_opt_h_inline_callee_ok_p(ef, xa_air_sroa_clo_kinds(dk)))):
        return None
    elif (al_truthy(xa_air_sroa_has_tail_p(sites)) and
        (not al_truthy(xa_air_sroa_no_tail_p(eb, 0, al_len(eb))))):
        return None
    elif (not (hs is None)):
        return xa_air_sroa_clo_hof(fn, an, rn, hs, ename, fm, dk, pend)
    else:
        return xa_air_opt_rebuild_fn(
            fn,
            xa_air_sroa_clo_apply(xa_air_fn_blocks(fn), an, rn, ename, nth(2, (nth(0, an)).get(rn)), None, {})
        )

# Devirtualizes the local closures of `fn` one step at a time (bounded by `fuel`; closures in `skip` failed). Returns
# `(fn pend names)`: the unpacked lambdas still to inline and the devirtualized closure names.
def xa_air_sroa_clo_iter(fn, fm, dk, pend, names, skip, fuel: int):
    blocks = xa_air_fn_blocks(fn)
    roots = xa_air_sroa_del_all(map_keys(skip), xa_air_sroa_clo_roots(blocks, 0, al_len(blocks), fm, {}))
    an = (None if al_num_eq(al_len(roots), 0) else xa_air_sroa_clo_analyze(fn, roots, fm))
    rn = (None if (an is None) else xa_air_sroa_clo_pick(map_keys(roots), an))
    if ((rn is None) or (fuel <= 0)):
        return [fn, pend, names]
    else:
        info = roots.get(rn)
        ename = xa_air_sroa_clo_name(nth(0, info), fm, pend, 0)
        ef = xa_air_sroa_env_fn(fm.get(nth(0, info)), xa_list_len(nth(2, info)), ename)
        fn2 = (None if (ef is None) else xa_air_sroa_clo_step(fn, an, rn, ef, fm, dk, pend))
        if (fn2 is None):
            return xa_air_sroa_clo_iter(fn, fm, dk, pend, names, map_put(skip, rn, True), al_wrap((fuel - 1)))
        else:
            return xa_air_sroa_clo_iter(fn2, fm, dk, map_put(pend, ename, ef), map_put(names, rn, True), skip, al_wrap((fuel - 1)))

# Devirtualizes the escape-free local closures of one `-O2` (`loop-opt`) function: every unpacked lambda is inlined and
# the dead closure allocations dropped, or `fn` is returned unchanged when any unpacked call would remain.
def xa_air_sroa_clo_fn(fn, fm, dk):
    if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        roots = xa_air_sroa_clo_roots(blocks, 0, al_len(blocks), fm, {})
        if al_num_eq(al_len(roots), 0):
            return fn
        else:
            r = xa_air_sroa_clo_iter(fn, fm, dk, {}, {}, {}, 8)
            if al_num_eq(al_len(nth(1, r)), 0):
                return fn
            else:
                fn2 = xa_air_opt_h_inline_fn(nth(0, r), nth(1, r), {})
                b2 = xa_air_fn_blocks(fn2)
                nb = al_len(b2)
                if al_truthy(xa_air_sroa_refs_pend_p(b2, 0, nb, nth(1, r))):
                    return fn
                else:
                    return xa_air_opt_rebuild_fn(
                        fn2,
                        xa_air_sroa_dead_clo_blks(b2, 0, nb, nth(2, r), xa_air_opt_count_uses_blks(b2, 0, nb, {}), None)
                    )

# Applies `xa-air-sroa-clo-fn` across `fs`, preserving the list identity `orig` when nothing changes.
def xa_air_sroa_clo_fns_loop(fs, orig, fm, dk, acc, chg):
    if (fs is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        nf = xa_air_sroa_clo_fn(head(fs), fm, dk)
        return xa_air_sroa_clo_fns_loop(tail(fs), orig, fm, dk, cons(nf, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nf, head(fs))))))

# Module entry of closure devirtualization, run before the AIR-H inliner: escape-free local closures of `-O2` functions
# become direct inlined calls of their lambdas (captures passed as values), and their allocations disappear.
def xa_air_sroa_clo_fns(fns, dk):
    return xa_air_opt_par_sroa_clo_fns(fns, dk)

# Repeats SROA rounds (bounded by `fuel`) so a record that only escaped into another record's fields (`Point` inside
# `Rect`) is replaced once its container is gone. Guard tails become extensible once this invocation versions a
# function that had none, so no other pass can have retargeted their failure edges.
def xa_air_sroa_fn_loop(fn, fuel: int, tails_ok):
    if (fuel <= 0):
        return fn
    else:
        r = xa_air_sroa_round(fn, tails_ok)
        if al_eq(r, fn):
            return fn
        else:
            return xa_air_sroa_fn_loop(r, al_wrap((fuel - 1)), (
                tails_ok
                if al_truthy(tails_ok)
                else (xa_air_sroa_has_vg_p(r) if (not al_truthy(xa_air_sroa_has_vg_p(fn))) else None)
            ))

# True when some block of `fn` is a loop-version guard block (`sroa_vg*`).
def xa_air_sroa_has_vg_p(fn):
    bi = xa_air_sroa_blkidx(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), {})
    return xa_air_sroa_vg_name_in_p(map_keys(bi))

# True when some name of `ns` starts with `sroa_vg`.
def xa_air_sroa_vg_name_in_p(ns):
    if (ns is None):
        return None
    elif ((al_len(head(ns)) > 7) and al_equal(al_sub(head(ns), 0, 7), "sroa_vg")):
        return True
    else:
        return xa_air_sroa_vg_name_in_p(tail(ns))

# Public per-function entry without module data kinds: scalar-replaces non-escaping fresh records of `-O2`
# (`loop-opt`) functions and forwards their `f64` boxes (`xa-air-opt-sroa-fn-dk`), returning other functions unchanged.
def xa_air_opt_sroa_fn(fn):
    return xa_air_opt_sroa_fn_dk(fn, None)

# Data-kind table for a multi-block inline candidate. An `-O2` (`loop-opt`) user callee is marked `rt-ok`, admitting
# the boxing and checked-read slow paths of its inlined struct reads (`xa-air-opt-sroa-inl-rt-p`). It is also marked
# `trap-ok`, so the AIR-H inliner clones its `trap` exits as the x86-64 M4b inliner does, when those exits are all
# `cold` (typed-parameter unboxing), the callee returns a record it allocates (a constructor or wrapper whose record
# SROA can then replace in the caller), or it is tiny (at most 40 instructions: a guarded struct consumer such as a
# point sum). Larger callees with error exits stay out of line, so hot callers keep their inline budget. Generated
# struct accessors and updaters (`__xa_sv` first parameter) keep their out-of-line cold error path, and runtime
# routines (no `loop-opt`) keep the stricter rule.
def xa_air_opt_sroa_inl_kinds(fn, data_kinds):
    p0 = head(xa_air_fn_params(fn))
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))) or
        (pairp(p0) and al_equal(str(xa_air_v_param_name(p0)), "__xa_sv"))):
        return data_kinds
    elif (al_truthy(xa_air_sroa_traps_cold_p(blocks, 0, nb)) or
        al_truthy(xa_air_sroa_returns_fresh_p(blocks, 0, nb)) or
        (xa_air_sroa_n_insts(blocks, 0, nb, 0) <= 40)):
        return map_put(map_put(data_kinds, sym("rt-ok"), True), sym("trap-ok"), True)
    else:
        return map_put(data_kinds, sym("rt-ok"), True)

# Total instruction count of a block vector.
def xa_air_sroa_n_insts(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_sroa_n_insts(blocks, al_wrap((b + 1)), nb, al_wrap((acc + al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))))

# True when every block ending in `trap` is marked `cold`.
def xa_air_sroa_traps_cold_p(blocks, b, nb):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        if ((not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "trap") and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))):
            return None
        else:
            return xa_air_sroa_traps_cold_p(blocks, al_wrap((b + 1)), nb)

# True when some block returns a record it allocates itself (`l.tag`, `h.vec.new` or `h.cons` result).
def xa_air_sroa_returns_fresh_p(blocks, b, nb):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        v = (
            xa_air_sroa_vname(head(xa_air_term_args(term)))
            if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "ret"))
            else None
        )
        insts = xa_air_blk_insts(blk)
        if ((not (v is None)) and al_truthy(xa_air_sroa_defined_fresh_p(insts, 0, al_len(insts), v))):
            return True
        else:
            return xa_air_sroa_returns_fresh_p(blocks, al_wrap((b + 1)), nb)

# True when `insts` define `v` by a fresh-record instruction.
def xa_air_sroa_defined_fresh_p(insts, i, n, v):
    if (i >= n):
        return None
    elif al_equal(xa_air_sroa_dst1(al_vec_ref(insts, i)), v):
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        return (al_equal(op, "l.tag") or (al_equal(op, "h.vec.new") or al_equal(op, "h.cons")))
    else:
        return xa_air_sroa_defined_fresh_p(insts, al_wrap((i + 1)), n, v)

# Runtime routines an AIR-H inline candidate may call: the leaf FFI whitelist, plus, for an `-O2` callee (`rt-ok`),
# the scalar boxing/unboxing and checked-read slow paths of typed struct constructors and accessors.
def xa_air_opt_sroa_inl_rt_p(rt_name, data_kinds):
    return al_or(
        xa_air_opt_h_inline_leaf_rt_p(rt_name),
        lambda: (
            al_or(
                xa_word_rt_bitop_p(rt_name),
                lambda: al_or(
                    xa_word_rt_fix_p(rt_name),
                    lambda: al_or(
                        xa_word_u64_rt_p(rt_name),
                        lambda: (
                            al_equal(rt_name, "rt_val_to_raw_i64") or
                            (
                                al_equal(rt_name, "rt_i64_to_val") or
                                (
                                    al_equal(rt_name, "rt_b_vec_ref") or
                                    (
                                        al_equal(rt_name, "rt_b_f64") or
                                        (
                                            al_equal(rt_name, "rt_b_f64_i64") or
                                            (
                                                al_equal(rt_name, "rt_f64_from_i64_u") or
                                                (
                                                    al_equal(rt_name, "rt_b_f64_add") or
                                                    (
                                                        al_equal(rt_name, "rt_b_f64_sub") or
                                                        (
                                                            al_equal(rt_name, "rt_b_f64_mul") or
                                                            (
                                                                al_equal(rt_name, "rt_b_f64_div") or
                                                                (
                                                                    al_equal(rt_name, "rt_b_f64_lt") or
                                                                    (
                                                                        al_equal(rt_name, "rt_b_f64_gt") or
                                                                        (
                                                                            al_equal(rt_name, "rt_b_f64_eq") or
                                                                            (
                                                                                al_equal(rt_name, "rt_b_f64_sqrt") or
                                                                                (
                                                                                    al_equal(rt_name, "rt_b_f64_floor") or
                                                                                    (
                                                                                        al_equal(rt_name, "rt_b_f64_ceil") or
                                                                                        (
                                                                                            al_equal(rt_name, "rt_b_f64_trunc") or
                                                                                            (
                                                                                                al_equal(rt_name, "rt_b_f64_to_int") or
                                                                                                (
                                                                                                    al_equal(rt_name, "rt_b_f64_to_bits") or
                                                                                                    (
                                                                                                        al_equal(rt_name, "rt_b_bits_to_f64") or
                                                                                                        (
                                                                                                            al_equal(rt_name, "rt_b_f64_vec_ref") or
                                                                                                            (
                                                                                                                al_equal(rt_name, "rt_b_f32_vec_ref") or
                                                                                                                (
                                                                                                                    al_equal(rt_name, "rt_b_i64_vec_ref") or
                                                                                                                    (
                                                                                                                        al_equal(rt_name, "rt_b_i32_vec_ref") or
                                                                                                                        (
                                                                                                                            al_equal(rt_name, "rt_b_u8_vec_ref") or
                                                                                                                            (
                                                                                                                                al_equal(rt_name, "rt_fbip_i64_vec_set") or
                                                                                                                                (
                                                                                                                                    al_equal(rt_name, "rt_fbip_f64_vec_set") or
                                                                                                                                    (
                                                                                                                                        al_equal(rt_name, "rt_fbip_i32_vec_set") or
                                                                                                                                        (al_equal(rt_name, "rt_fbip_f32_vec_set") or al_equal(rt_name, "rt_fbip_u8_vec_set"))
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if (not (data_kinds.get(sym("rt-ok")) is None))
            else None
        )
    )

# Per-function `-O2` entry with the module data kinds `dk` (or nil): SROA rounds, then f64 box forwarding, on
# `loop-opt` functions; other functions (the runtime, `-O1` code) are returned unchanged.
def xa_air_opt_sroa_fn_dk(fn, dk):
    if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")):
        return xa_air_sroa_bx_fn(xa_air_sroa_fn_loop(fn, 6, None), dk)
    else:
        return fn

# Optimizes an isolated function (after `-O2` SROA and f64 box forwarding with the module data kinds `dk`, the
# H-to-L data-kind table its caller lowers with). A `loop-opt` function whose cleaned-up CFG then threads a constant
# tag dispatch (`xa-air-sroa-tt-clean`) runs SROA, box forwarding and the AIR-H pipeline once more on the result.
def xa_air_opt_h_fn_dk(fn, dk):
    return xa_air_opt_h_fn_dk_lit(fn, dk, None)

# `xa-air-opt-h-fn-dk` with the module's literal vectors `literals` for AIR-H constant folding (the module optimizer
# `xa-air-opt-h-mod-opts`, so `--emit-air-l` shows the code native lowering emits). A function the W13-C certifier
# already finalized (`h-final`) is returned unchanged, so the certified AIR-H text is exactly what H2L lowers.
def xa_air_opt_h_fn_dk_lit(fn, dk, literals):
    if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final")):
        return fn
    else:
        h1 = xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(fn, dk), literals)
        if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(h1), "loop-opt"))):
            return h1
        else:
            t1 = xa_air_sroa_tt_clean(h1)
            if al_eq(t1, h1):
                return h1
            else:
                return xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(t1, dk), literals)

# Self-test fixture functions, part 1: a raw struct read through a join, its cold slow path and its header check (all
# replaced), the same struct returned (kept), the same struct in a function without `loop-opt` (untouched), and a
# `vec` kind test on a raw struct (true, as H-to-L lowers it).
def xa_air_sroa_st_src_a():
    alloc = ("      (= (s val) (h.const (sym __struct_pt)))\n      (= (p ptr) (l.alloc (i 32) (i 8344)))\n" + "      (l.store (type val) p (i 8) s)\n      (l.store (type i64) p (i 16) a)\n" + "      (l.store (type i64) p (i 24) b)\n      (= (r val) (l.tag p (i 5)))\n")
    reads = ("    (block j ((q val))\n      (= (k b1) (h.is (kind raw-i64-struct) q))\n      (br k ok slow))\n" + "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n" + "      (= (h i64) (l.load (type i64) q2 (i -5)))\n      (= (sz i64) (l.shr h (i 8)))\n" + "      (= (big b1) (l.uge sz (i 32)))\n      (br big rd slow))\n" + "    (block rd ()\n      (= (x i64) (l.load (type i64) q2 (i 11)))\n" + "      (= (y i64) (l.load (type i64) q2 (i 19)))\n      (= (z i64) (l.add x y))\n" + "      (= (zv val) (l.fix.word z))\n      (ret zv))\n" + "    (block slow ()\n      (= (one val) (h.const (i 1)))\n" + "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e)))\n")
    return ("  (func sroa_raw ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64))\n" + alloc + "      (jump j r))\n" + reads + "  (func sroa_noattr ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((a i64) (b i64))\n" + alloc + "      (jump j r))\n" + reads + "  (func sroa_ret ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64))\n" + alloc + "      (ret r)))\n" + "  (func sroa_vecp ((a i64) (b i64) (y val) (n val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64) (y val) (n val))\n" + alloc + "      (= (kv b1) (h.is (kind vec) r))\n      (br kv yes no))\n" + "    (block yes ()\n      (ret y))\n    (block no ()\n      (ret n)))\n")

# Self-test fixture functions, part 2: a pair forwarded through a block parameter (replaced), two pairs merged at a join
# (replaced: an acyclic phi group) and returned from it (kept), a pair compared by identity (kept), and a tuple read by
# constant index and length (replaced).
def xa_air_sroa_st_src_b():
    return ("  (func sroa_pair ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (jump j c))\n" + "    (block j ((d val))\n      (= (x val) (h.cdr d))\n      (ret x)))\n" + "  (func sroa_merge ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n" + "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n" + "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n" + "    (block j ((d val))\n      (= (x val) (h.car d))\n      (ret x)))\n" + "  (func sroa_merge_esc ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n" + "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n" + "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n" + "    (block j ((d val))\n      (ret d)))\n" + "  (func sroa_eq ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (= (e b1) (h.eq c c))\n" + "      (br e y n))\n    (block y ()\n      (= (x val) (h.car c))\n      (ret x))\n" + "    (block n ()\n      (ret b)))\n" + "  (func sroa_vec ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val))\n      (= (s val) (h.const (sym __struct_gp)))\n" + "      (= (v val) (h.vec.new s a b))\n      (= (n val) (h.vec.len v))\n      (= (k val) (h.const (i 3)))\n" + "      (= (ok b1) (h.fx.eq n k))\n      (br ok rd bad))\n" + "    (block rd ()\n      (= (i2 val) (h.const (i 2)))\n      (= (x val) (h.vec.ref v i2))\n      (ret x))\n" + "    (block bad ()\n      (ret v)))\n")

# Self-test fixture functions, part 3: a pair passed as an `h.case` target argument (kept: the nested block reference
# is an escape) and a raw struct holding a non-fixnum 64-bit literal compared by `l.eq` (replaced, never folded).
def xa_air_sroa_st_src_c():
    return ("  (func sroa_case ((a val) (b val) (x val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val) (b val) (x val))\n      (= (c val) (h.cons a b))\n" + "      (h.case x (((i 1) (t1 c))) (default (t1 c)))\n      (jump (t1 c)))\n" + "    (block t1 ((p val))\n      (= (y val) (h.car p))\n      (ret y)))\n" + "  (func sroa_big ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a i64) (b i64))\n      (= (s val) (h.const (sym __struct_pt)))\n" + "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n" + "      (l.store (type i64) p (i 16) (i 4611686018427387904))\n      (l.store (type i64) p (i 24) b)\n" + "      (= (r val) (l.tag p (i 5)))\n      (= (x i64) (l.load (type i64) r (i 11)))\n" + "      (= (e b1) (l.eq x (i 4611686018427387904)))\n      (br e y n))\n" + "    (block y ()\n      (= (av val) (l.fix.word a))\n      (ret av))\n" + "    (block n ()\n      (= (bv val) (l.fix.word b))\n      (ret bv))))\n")

# Self-test fixture text allocating a raw `pt` struct `r<sfx>` from `x<sfx>` and `y<sfx>`.
def xa_air_sroa_st_pt(sfx):
    return ("      (= (s" + sfx + " val) (h.const (sym __struct_pt)))\n      (= (p" + sfx + " ptr) (l.alloc (i 32) (i 8344)))\n" + "      (l.store (type val) p" + sfx + " (i 8) s" + sfx + ")\n      (l.store (type i64) p" + sfx + " (i 16) x" + sfx + ")\n" + "      (l.store (type i64) p" + sfx + " (i 24) y" + sfx + ")\n      (= (r" + sfx + " val) (l.tag p" + sfx + " (i 5)))\n")

# Self-test fixture functions, part 4: loop-carried phi groups. A raw `pt` struct and a pair accumulator (replaced), the
# pair returned at loop exit (kept), two struct shapes merged around the loop (kept) and an unknown entry struct
# (loop-versioned: only the original copy behind the failed guard allocates).
def xa_air_sroa_st_src_d():
    pt = xa_air_sroa_st_pt("1")
    pt0 = xa_air_sroa_st_pt("0")
    hd = ("    (block hd ((q val) (k i64))\n      (= (kq b1) (h.is (kind raw-i64-struct) q))\n      (br kq ok slow))\n" + "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n" + "      (= (x i64) (l.load (type i64) q2 (i 11)))\n      (= (y i64) (l.load (type i64) q2 (i 19)))\n" + "      (= (c b1) (l.lt k n))\n      (br c bd ex))\n" + "    (block slow ()\n      (= (one val) (h.const (i 1)))\n" + "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e))\n" + "    (block ex ()\n      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv))\n" + "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y k))\n")
    attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    cons_hd = ("    (block hd ((p val) (k i64))\n      (= (x val) (h.car p))\n      (= (y val) (h.cdr p))\n" + "      (= (z b1) (l.eq k (i 0)))\n      (br z ex bd))\n" + "    (block bd ()\n      (= (c1 val) (h.cons y x))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump hd c1 k1))\n")
    return ("  (func phi_pt ((a i64) (n i64)) -> (val)\n" + attrs + "    (block entry ((a i64) (n i64))\n" + "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n" + pt0 + "      (jump hd r0 (i 0)))\n" + hd + pt + "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n" + "  (func phi_mixed ((a i64) (n i64)) -> (val)\n" + attrs + "    (block entry ((a i64) (n i64))\n" + "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n" + pt0 + "      (jump hd r0 (i 0)))\n" + hd + "      (= (p2 ptr) (l.alloc (i 24) (i 6296)))\n      (l.store (type val) p2 (i 8) s0)\n" + "      (l.store (type i64) p2 (i 16) y1)\n      (= (r2 val) (l.tag p2 (i 5)))\n" + "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r2 k1)))\n" + "  (func phi_ver ((q0 val) (n i64)) -> (val)\n" + attrs + "    (block entry ((q0 val) (n i64))\n      (jump hd q0 (i 0)))\n" + hd + pt + "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n" + "  (func phi_cons ((a val) (b val) (n i64)) -> (val)\n" + attrs + "    (block entry ((a val) (b val) (n i64))\n" + "      (= (c val) (h.cons a b))\n      (jump hd c n))\n" + cons_hd + "    (block ex ()\n      (ret x)))\n" + "  (func phi_esc ((a val) (b val) (n i64)) -> (val)\n" + attrs + "    (block entry ((a val) (b val) (n i64))\n" + "      (= (c val) (h.cons a b))\n      (jump hd c n))\n" + cons_hd + "    (block ex ()\n      (ret p)))\n")

# Self-test fixture functions, part 5: local closures. Called through `rt_b_funcall`, through `call.clo` in a loop, by a
# tail call and through a known higher-order function (all devirtualized and inlined), returned or stored (kept), and
# in a function without `loop-opt` (untouched).
def xa_air_sroa_st_src_e():
    attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    return ("  (func clo_lam ((x val)) -> (val)\n    (attrs (effects read trap))\n    (block entry ((x val))\n" + "      (= (s val) (l.clo.self))\n      (= (cp val) (l.load (type val) s (i 36)))\n" + "      (= (y val) (h.fx.add x cp))\n      (ret y)))\n" + "  (func clo_ap ((f val) (x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((f val) (x val))\n      (= (r val) (call.rt (sym rt_b_funcall) f x))\n      (ret r)))\n" + "  (func clo_fc ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n" + "  (func clo_noattr ((a val) (k val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n" + "  (func clo_loop ((a val) (k val) (n i64)) -> (val)\n" + attrs + "    (block entry ((a val) (k val) (n i64))\n" + "      (jump hd a (i 0)))\n    (block hd ((acc val) (i i64))\n      (= (z b1) (l.lt i n))\n      (br z bd ex))\n" + "    (block bd ()\n      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c acc) (attr pure t))\n" + "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd r i1))\n    (block ex ()\n      (ret acc)))\n" + "  (func clo_tail ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (tailcall.clo c a (attr pure t))))\n" + "  (func clo_hof ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call (sym clo_ap) c a))\n      (ret r)))\n" + "  (func clo_esc ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret c)))\n" + "  (func clo_st ((a val) (k val)) -> (val)\n" + attrs + "    (block entry ((a val) (k val))\n" + "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c a) (attr pure t))\n      (= (p val) (h.cons r c))\n" + "      (ret p)))\n")

# Number of instructions with opcode `op` over all blocks of a function.
def xa_air_sroa_st_count(blocks, b, nb, op, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_sroa_st_count(blocks, al_wrap((b + 1)), nb, op, xa_air_sroa_st_count_insts(insts, 0, al_len(insts), op, acc))

# Instruction walk of `xa-air-sroa-st-count`.
def xa_air_sroa_st_count_insts(insts, i, n, op, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_sroa_st_count_insts(insts, al_wrap((i + 1)), n, op, (al_wrap((acc + 1)) if al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), op) else acc))

# Count of opcode `op` in function `fname` of module `m` (-1 when the function is missing).
def xa_air_sroa_st_n(m, fname, op):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    if (fn is None):
        return -1
    else:
        bs = xa_air_fn_blocks(fn)
        return xa_air_sroa_st_count(bs, 0, al_len(bs), op, 0)

# True when function `fname` of module `m` has a block named `bname`.
def xa_air_sroa_st_blk_p(m, fname, bname):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    return (
        al_bool((not (fn is None))) and
        al_bool((bname in xa_air_sroa_blkidx(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), {})))
    )

# Applies `xa-air-opt-sroa-fn` to every function of a module.
def xa_air_sroa_st_map(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_sroa_st_map(tail(fns), cons(xa_air_opt_sroa_fn(head(fns)), acc))

# Runs the SROA self-test: replaced fixtures lose their allocations and dead slow paths, escaping ones keep them, a
# function without `loop-opt` is untouched, and the rewritten module passes the AIR verifier; the box-forwarding checks
# (`xa-air-sroa-bx-selftest`) run first. Returns nil on success or the failing check names.
def xa_air_sroa_selftest():
    pr = xa_air_parse_str(("(air-module st_sroa\n" + (xa_air_sroa_st_src_a() + (xa_air_sroa_st_src_b() + (xa_air_sroa_st_src_d() + (xa_air_sroa_st_src_e() + xa_air_sroa_st_src_c()))))))
    if al_truthy(xa_air_err_p(pr)):
        return [("sroa-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        fns = xa_air_sroa_st_map(xa_air_sroa_clo_fns(xa_air_mod_funcs(m0), {}), None)
        m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), fns, xa_air_mod_attrs(m0))
        v0 = xa_air_verify_mod(m0)
        v1 = xa_air_verify_mod(m)
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "sroa-fixture-verify"),
                xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "sroa-out-verify"),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_raw", "l.alloc"), 0)),
                    "sroa-raw-alloc-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_raw", "l.store"), 0)),
                    "sroa-raw-stores-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_raw", "call.rt"), 0)),
                    "sroa-raw-slow-path-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_raw", "l.load"), 0)),
                    "sroa-raw-loads-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "sroa_noattr"), xa_air_opt_licm_st_find_fn(m0, "sroa_noattr")),
                    "sroa-no-attr-untouched"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_ret", "l.alloc"), 1)),
                    "sroa-returned-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (
                            al_bool((not al_truthy(xa_air_sroa_st_blk_p(m, "sroa_vecp", "no"))))
                            if al_truthy(xa_air_sroa_st_blk_p(m, "sroa_vecp", "yes"))
                            else None
                        )
                        if al_num_eq(xa_air_sroa_st_n(m, "sroa_vecp", "l.alloc"), 0)
                        else None
                    ),
                    "sroa-raw-struct-is-vec"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_pair", "h.cons"), 0)),
                    "sroa-pair-param-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_merge", "h.cons"), 0)),
                    "sroa-merged-pairs-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_merge_esc", "h.cons"), 2)),
                    "sroa-merged-returned-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_eq", "h.cons"), 1)),
                    "sroa-identity-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_vec", "h.vec.new"), 0)),
                    "sroa-tuple-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "sroa_case", "h.cons"), 1)),
                    "sroa-hcase-arg-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (
                            (
                                xa_air_sroa_st_blk_p(m, "sroa_big", "n")
                                if al_truthy(xa_air_sroa_st_blk_p(m, "sroa_big", "y"))
                                else None
                            )
                            if al_num_eq(xa_air_sroa_st_n(m, "sroa_big", "l.eq"), 1)
                            else None
                        )
                        if al_num_eq(xa_air_sroa_st_n(m, "sroa_big", "l.alloc"), 0)
                        else None
                    ),
                    "sroa-big-imm-not-folded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_pt", "l.alloc"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_pt", "call.rt"), 0))
                    ),
                    "sroa-phi-pt-loop-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_cons", "h.cons"), 0)),
                    "sroa-phi-cons-loop-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_esc", "h.cons"), 2)),
                    "sroa-phi-escaping-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_mixed", "l.alloc"), 2)),
                    "sroa-phi-mixed-shape-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_ver", "l.alloc"), 1)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "phi_ver", "h.is"), 2))
                    ),
                    "sroa-phi-entry-versioned"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_fc", "h.clo.new"), 0)) and
                        (
                            al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_fc", "call.rt"), 0)) and
                            al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_fc", "h.fx.add"), 1))
                        )
                    ),
                    "sroa-clo-funcall-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_loop", "h.clo.new"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_loop", "call.clo"), 0))
                    ),
                    "sroa-clo-loop-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_tail", "h.clo.new"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_tail", "h.fx.add"), 1))
                    ),
                    "sroa-clo-tail-devirt"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_hof", "h.clo.new"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_hof", "call"), 0))
                    ),
                    "sroa-clo-hof-devirt"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_noattr", "h.clo.new"), 1)),
                    "sroa-clo-no-attr-untouched"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_esc", "h.clo.new"), 1)),
                    "sroa-clo-returned-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "clo_st", "h.clo.new"), 1)),
                    "sroa-clo-stored-kept"
                )
            ],
            reverse(xa_air_sroa_bx_selftest())
        )

# Opcode string of an AIR-L instruction.
# local
def xa_air_bsw_op(ins):
    o = xa_air_inst_op(ins)
    if stringp(o):
        return o
    else:
        return str(o)

# Single destination SSA name of an instruction when its type is `want` (or any when `want` is nil), else nil.
# local
def xa_air_bsw_dst(ins, want):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and
        (tail(ds) is None) and
        ((want is None) or al_equal(str(xa_air_v_dst_type(head(ds))), want))):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# SSA variable name of operand `o`, or nil.
# local
def xa_air_bsw_var(o):
    if (pairp(o) and al_eq(xa_air_v_op_tag(o), sym("var"))):
        return xa_air_v_op_arg1(o)
    else:
        return None

# Integer immediate value of operand `o` (non-f64), or nil.
# local
def xa_air_bsw_imm(o):
    if (pairp(o) and
        al_eq(xa_air_v_op_tag(o), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(o)) and
        (not f64p(xa_air_v_op_arg1(o)))):
        return xa_air_v_op_arg1(o)
    else:
        return None

# Map `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
# local
def xa_air_bsw_and_vk(ins):
    if (not al_equal(xa_air_bsw_op(ins), "l.and")):
        return None
    else:
        as_ = xa_air_inst_args(ins)
        v0 = (xa_air_bsw_var(nth(0, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        v1 = (xa_air_bsw_var(nth(1, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        k0 = (xa_air_bsw_imm(nth(0, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        k1 = (xa_air_bsw_imm(nth(1, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        if ((not (v0 is None)) and (not (k1 is None))):
            return cons(v0, k1)
        elif ((not (v1 is None)) and (not (k0 is None))):
            return cons(v1, k0)
        else:
            return None

# `(var . k)` for `(l.shl|l.shr|l.sar v k)` matching predicate `sh-ok` (0=shl, 1=shr/sar), else nil.
# local
def xa_air_bsw_sh_vk(ins, dir):
    op = xa_air_bsw_op(ins)
    if (not al_truthy((
        al_equal(op, "l.shl")
        if al_num_eq(dir, 0)
        else (al_equal(op, "l.shr") or al_equal(op, "l.sar"))
    ))):
        return None
    else:
        as_ = xa_air_inst_args(ins)
        v = (xa_air_bsw_var(nth(0, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        k = (xa_air_bsw_imm(nth(1, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        if ((not (v is None)) and (not (k is None))):
            return cons(v, k)
        else:
            return None

# Type string of SSA operand `o`, checking newly emitted `defs` before `valtbl`.
# local
def xa_air_bsw_op_ty(o, defs, valtbl):
    vn = xa_air_bsw_var(o)
    di = (None if (vn is None) else defs.get(vn))
    if (not (di is None)):
        return str(xa_air_v_dst_type(head(xa_air_inst_dsts(di))))
    else:
        return str(xa_air_v_op_type(o, valtbl))

# True when SSA name `vn` is provably bounded unsigned in `[0, lim]` (bits above `lim` are zero).
# local
def xa_air_bsw_ubound_p(vn, lim, defs, valtbl):
    ins = defs.get(vn)
    if (ins is None):
        return None
    else:
        op = xa_air_bsw_op(ins)
        as_ = xa_air_inst_args(ins)
        if al_equal(op, "l.and"):
            vk = xa_air_bsw_and_vk(ins)
            return (al_bool((not (vk is None))) and (al_bool((tail(vk) >= 0)) and al_bool((tail(vk) <= lim))))
        elif (al_equal(op, "l.zext") and al_num_eq(xa_list_len(as_), 2)):
            st = xa_air_bsw_op_ty(nth(1, as_), defs, valtbl)
            return (
                (al_equal(st, "i8") and al_bool((lim >= 255))) or
                (
                    (al_equal(st, "i16") and al_bool((lim >= 65535))) or
                    (al_equal(st, "i32") and al_bool((lim >= 4294967295)))
                )
            )
        elif (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(xa_air_bsw_imm(nth(1, as_)), 3) and
            (not (xa_air_bsw_var(nth(0, as_)) is None))):
            return xa_air_bsw_ubound_p(xa_air_bsw_var(nth(0, as_)), (lim >> 3), defs, valtbl)
        else:
            return None

# Unwrap `(l.val.bits (l.fix.word (attr tag0 t) w))` to SSA name `w`, else return `vn`.
# local
def xa_air_bsw_peel_bits(vn, defs):
    di = defs.get(vn)
    if ((not (di is None)) and
        al_equal(xa_air_bsw_op(di), "l.val.bits") and
        pairp(xa_air_inst_args(di))):
        fv = xa_air_bsw_var(head(xa_air_inst_args(di)))
        fi = (None if (fv is None) else defs.get(fv))
        if ((not (fi is None)) and
            al_equal(xa_air_bsw_op(fi), "l.fix.word") and
            al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(fi), "tag0")) and
            pairp(xa_air_inst_args(fi)) and
            (not (xa_air_bsw_var(head(xa_air_inst_args(fi))) is None))):
            return xa_air_bsw_var(head(xa_air_inst_args(fi)))
        else:
            return vn
    else:
        return vn

# Classify a shifted+masked byte-extraction leaf `vn` into `(x-var . (kind . lane-bit))` for bswap32/bswap16
# (kind 32=raw32, 35=tagged32, 16=raw16, 19=tagged16), or nil.
# local
def xa_air_bsw_leaf(vn, defs, valtbl):
    ins = defs.get(vn)
    if (ins is None):
        return None
    else:
        ak = xa_air_bsw_and_vk(ins)
        sl = xa_air_bsw_sh_vk(ins, 0)
        sr = xa_air_bsw_sh_vk(ins, 1)
        if (not (sl is None)):
            d1 = defs.get(head(sl))
            a1 = (None if (d1 is None) else xa_air_bsw_and_vk(d1))
            k = tail(sl)
            m = (-1 if (a1 is None) else tail(a1))
            if (a1 is None):
                return None
            elif (al_num_eq(k, 24) and al_equal(m, 255)):
                return cons(head(a1), cons(32, 1))
            elif (al_num_eq(k, 8) and al_equal(m, 65280)):
                return cons(head(a1), cons(32, 2))
            elif (al_num_eq(k, 24) and al_equal(m, 2040)):
                return cons(head(a1), cons(35, 1))
            elif (al_num_eq(k, 8) and al_equal(m, 522240)):
                return cons(head(a1), cons(35, 2))
            elif (al_num_eq(k, 8) and al_equal(m, 255)):
                return cons(head(a1), cons(16, 1))
            elif (al_num_eq(k, 8) and al_equal(m, 2040)):
                return cons(head(a1), cons(19, 1))
            else:
                return None
        elif (not (sr is None)):
            d1 = defs.get(head(sr))
            a1 = (None if (d1 is None) else xa_air_bsw_and_vk(d1))
            k = tail(sr)
            m = (-1 if (a1 is None) else tail(a1))
            if ((not (a1 is None)) and al_num_eq(k, 8) and al_equal(m, 16711680)):
                return cons(head(a1), cons(32, 4))
            elif ((not (a1 is None)) and al_num_eq(k, 24) and al_equal(m, 4278190080)):
                return cons(head(a1), cons(32, 8))
            elif ((not (a1 is None)) and al_num_eq(k, 8) and al_equal(m, 133693440)):
                return cons(head(a1), cons(35, 4))
            elif ((not (a1 is None)) and al_num_eq(k, 24) and al_equal(m, 34225520640)):
                return cons(head(a1), cons(35, 8))
            elif ((not (a1 is None)) and al_num_eq(k, 8) and al_equal(m, 65280)):
                return cons(head(a1), cons(16, 2))
            elif ((not (a1 is None)) and al_num_eq(k, 8) and al_equal(m, 522240)):
                return cons(head(a1), cons(19, 2))
            elif (al_num_eq(k, 24) and al_truthy(xa_air_bsw_ubound_p(head(sr), 4294967295, defs, valtbl))):
                return cons(head(sr), cons(32, 8))
            elif (al_num_eq(k, 8) and al_truthy(xa_air_bsw_ubound_p(head(sr), 65535, defs, valtbl))):
                return cons(head(sr), cons(16, 2))
            else:
                return None
        elif (not (ak is None)):
            d1 = defs.get(head(ak))
            s0 = (None if (d1 is None) else xa_air_bsw_sh_vk(d1, 0))
            s1 = (None if (d1 is None) else xa_air_bsw_sh_vk(d1, 1))
            m = tail(ak)
            if ((not (s0 is None)) and al_num_eq(tail(s0), 24) and al_equal(m, 4278190080)):
                return cons(head(s0), cons(32, 1))
            elif ((not (s0 is None)) and al_num_eq(tail(s0), 8) and al_equal(m, 16711680)):
                return cons(head(s0), cons(32, 2))
            elif ((not (s0 is None)) and al_num_eq(tail(s0), 24) and al_equal(m, 34225520640)):
                return cons(head(s0), cons(35, 1))
            elif ((not (s0 is None)) and al_num_eq(tail(s0), 8) and al_equal(m, 133693440)):
                return cons(head(s0), cons(35, 2))
            elif ((not (s0 is None)) and al_num_eq(tail(s0), 8) and al_equal(m, 65280)):
                return cons(head(s0), cons(16, 1))
            elif ((not (s0 is None)) and al_num_eq(tail(s0), 8) and al_equal(m, 522240)):
                return cons(head(s0), cons(19, 1))
            elif ((not (s1 is None)) and al_num_eq(tail(s1), 8) and al_equal(m, 65280)):
                return cons(head(s1), cons(32, 4))
            elif ((not (s1 is None)) and al_num_eq(tail(s1), 24) and al_equal(m, 255)):
                return cons(head(s1), cons(32, 8))
            elif ((not (s1 is None)) and al_num_eq(tail(s1), 8) and al_equal(m, 522240)):
                return cons(head(s1), cons(35, 4))
            elif ((not (s1 is None)) and al_num_eq(tail(s1), 24) and al_equal(m, 2040)):
                return cons(head(s1), cons(35, 8))
            elif ((not (s1 is None)) and al_num_eq(tail(s1), 8) and al_equal(m, 255)):
                return cons(head(s1), cons(16, 2))
            elif ((not (s1 is None)) and al_num_eq(tail(s1), 8) and al_equal(m, 2040)):
                return cons(head(s1), cons(19, 2))
            elif ((not (s1 is None)) and
                al_num_eq(tail(s1), 24) and
                al_equal(m, -8) and
                al_truthy(xa_air_bsw_ubound_p(head(s1), 34359738360, defs, valtbl))):
                return cons(head(s1), cons(35, 8))
            elif ((not (s1 is None)) and
                al_num_eq(tail(s1), 8) and
                al_equal(m, -8) and
                al_truthy(xa_air_bsw_ubound_p(head(s1), 524280, defs, valtbl))):
                return cons(head(s1), cons(19, 2))
            else:
                return None
        else:
            return None

# Flatten an `l.or`/`l.xor` tree (worklist `wl`) into up to 4 leaf variable names, or nil if deeper/non-var.
# local
def xa_air_bsw_flat(wl, defs, acc, n: int):
    if (n > 4):
        return None
    elif (wl is None):
        return acc
    else:
        vn = xa_air_bsw_var(head(wl))
        ins = (None if (vn is None) else defs.get(vn))
        op = ("" if (ins is None) else xa_air_bsw_op(ins))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if (vn is None):
            return None
        elif ((al_equal(op, "l.or") or al_equal(op, "l.xor")) and al_num_eq(xa_list_len(as_), 2)):
            return xa_air_bsw_flat(cons(nth(0, as_), cons(nth(1, as_), tail(wl))), defs, acc, n)
        else:
            return xa_air_bsw_flat(tail(wl), defs, cons(vn, acc), al_wrap((n + 1)))

# Match flattened leaves `ls` as one complete bswap32 (4 lanes) or bswap16 (2 lanes) over one `x`: `(x . kind)` or nil.
# local
def xa_air_bsw_check_leaves(ls, defs, valtbl, x, kd: int, mask: int):
    if (ls is None):
        if (((al_num_eq(kd, 32) or al_num_eq(kd, 35)) and al_num_eq(mask, 15)) or
            ((al_num_eq(kd, 16) or al_num_eq(kd, 19)) and al_num_eq(mask, 3))):
            return cons(x, kd)
        else:
            return None
    else:
        lf = xa_air_bsw_leaf(head(ls), defs, valtbl)
        if (lf is None):
            return None
        else:
            lx = head(lf)
            lk = head(tail(lf))
            lb = tail(tail(lf))
            if (((not (x is None)) and (not al_equal(lx, x))) or
                ((kd > 0) and (not al_num_eq(lk, kd))) or
                (not al_num_eq((mask & lb), 0))):
                return None
            else:
                return xa_air_bsw_check_leaves(tail(ls), defs, valtbl, lx, lk, (mask | lb))

# Fresh SSA name `bsw_<n>` absent from `valtbl`, returning `(name . next-id)`.
# local
def xa_air_bsw_fresh(nid: int, valtbl):
    nm = ("bsw_" + str(nid))
    if (nm in valtbl):
        return xa_air_bsw_fresh(al_wrap((nid + 1)), valtbl)
    else:
        return cons(nm, al_wrap((nid + 1)))

# Emit the `l.bswap` instruction sequence replacing SWAR root `dst` (`(x . kd)`): `(rev-insts . next-id)`.
# local
def xa_air_bsw_emit(dst, x, kd: int, src, nid: int, valtbl):
    tag_p = (al_bool(al_num_eq(kd, 35)) or al_bool(al_num_eq(kd, 19)))
    mty = ("i32" if (al_num_eq(kd, 32) or al_num_eq(kd, 35)) else "i16")
    r0 = (xa_air_bsw_fresh(nid, valtbl) if al_truthy(tag_p) else cons(x, nid))
    r1 = xa_air_bsw_fresh(tail(r0), valtbl)
    r2 = xa_air_bsw_fresh(tail(r1), valtbl)
    r3 = (xa_air_bsw_fresh(tail(r2), valtbl) if al_truthy(tag_p) else cons(dst, tail(r2)))
    i_sar = (
        [xa_air_mk_inst([[head(r0), "i64"]], "l.sar", [[sym("var"), x], [sym("imm-i"), 3]], None, src, None)]
        if al_truthy(tag_p)
        else None
    )
    i_tr = xa_air_mk_inst(
        [[head(r1), mty]],
        "l.trunc",
        [[sym("imm-type"), mty], [sym("var"), head(r0)]],
        None,
        src,
        None
    )
    i_bs = xa_air_mk_inst([[head(r2), mty]], "l.bswap", [[sym("var"), head(r1)]], None, src, None)
    i_zx = xa_air_mk_inst(
        [[head(r3), "i64"]],
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(r2)]],
        None,
        src,
        None
    )
    i_sh = (
        [
            xa_air_mk_inst(
                [[dst, "i64"]],
                "l.shl",
                [[sym("var"), head(r3)], [sym("imm-i"), 3]],
                None,
                src,
                None
            )
        ]
        if al_truthy(tag_p)
        else None
    )
    return cons(append(reverse(i_sh), cons(i_zx, cons(i_bs, cons(i_tr, i_sar)))), tail(r3))

# Collect single-dst `i64`/`i32`/`i16` instruction definitions across all blocks and detect any `l.or`/`l.xor` candidate.
# local
def xa_air_bsw_scan_blks(blocks: list[Any], b: int, nb: int, defs, has_cand):
    if (b >= nb):
        return cons(defs, has_cand)
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_bsw_scan_insts(insts, 0, al_len(insts), defs, has_cand)
        return xa_air_bsw_scan_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r))

# Scan one block's instructions for `xa-air-bsw-scan-blks`.
# local
def xa_air_bsw_scan_insts(insts: list[Any], i: int, n: int, defs, has_cand):
    if (i >= n):
        return cons(defs, has_cand)
    else:
        ins = al_vec_ref(insts, i)
        d = xa_air_bsw_dst(ins, None)
        op = xa_air_bsw_op(ins)
        return xa_air_bsw_scan_insts(insts, al_wrap((i + 1)), n, (defs if (d is None) else map_put(defs, d, ins)), (
            has_cand
            if al_truthy(has_cand)
            else (
                al_bool((not (d is None))) and
                (
                    al_equal(op, "l.or") or
                    (al_equal(op, "l.xor") or (al_equal(op, "l.trunc") or al_equal(op, "l.sar")))
                )
            )
        ))

# Rewrite SWAR bswap32/bswap16 trees and narrow `(sar (shl (zext x) 3) 3)` / `(trunc (zext x))` round-trips in one block.
# local
def xa_air_bsw_rw_insts(insts: list[Any], i: int, n: int, defs, valtbl, nid: int, sub, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), defs, nid, sub, chg]
    else:
        ins0 = al_vec_ref(insts, i)
        ins = (ins0 if al_num_eq(al_len(sub), 0) else xa_air_opt_subst_inst(ins0, sub))
        op = xa_air_bsw_op(ins)
        as_ = xa_air_inst_args(ins)
        d = xa_air_bsw_dst(ins, None)
        dty = ("" if (d is None) else str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))))
        if ((not (d is None)) and
            al_equal(dty, "i64") and
            (al_equal(op, "l.or") or al_equal(op, "l.xor")) and
            al_num_eq(xa_list_len(as_), 2)):
            ls = xa_air_bsw_flat(as_, defs, None, 0)
            m = (
                None
                if ((ls is None) or (not (al_num_eq(xa_list_len(ls), 4) or al_num_eq(xa_list_len(ls), 2))))
                else xa_air_bsw_check_leaves(ls, defs, valtbl, None, 0, 0)
            )
            if (m is None):
                return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, map_put(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (chg if al_truthy(chg) else al_bool((not al_eq(ins, ins0)))))
            else:
                em = xa_air_bsw_emit(d, head(m), tail(m), xa_air_inst_src(ins), nid, valtbl)
                d1 = xa_air_bsw_put_list(head(em), defs)
                return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, d1, valtbl, tail(em), sub, xa_append_fast(head(em), acc), True)
        elif ((not (d is None)) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(xa_air_bsw_imm(nth(1, as_)), 3) and
            (not (xa_air_bsw_var(nth(0, as_)) is None))):
            di = defs.get(xa_air_bsw_peel_bits(xa_air_bsw_var(nth(0, as_)), defs))
            sh = (None if (di is None) else xa_air_bsw_sh_vk(di, 0))
            zv = (head(sh) if ((not (sh is None)) and al_num_eq(tail(sh), 3)) else None)
            zi = (None if (zv is None) else defs.get(zv))
            if ((not (zi is None)) and
                al_equal(xa_air_bsw_op(zi), "l.zext") and
                al_truthy(xa_air_bsw_ubound_p(zv, 4294967295, defs, valtbl))):
                return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, defs, valtbl, nid, map_put(sub, d, [sym("var"), zv]), acc, True)
            else:
                return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, map_put(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (chg if al_truthy(chg) else al_bool((not al_eq(ins, ins0)))))
        elif ((not (d is None)) and
            al_equal(op, "l.trunc") and
            al_num_eq(xa_list_len(as_), 2) and
            (not (xa_air_bsw_var(nth(1, as_)) is None))):
            zi = defs.get(xa_air_bsw_var(nth(1, as_)))
            zas = (
                xa_air_inst_args(zi)
                if ((not (zi is None)) and al_equal(xa_air_bsw_op(zi), "l.zext"))
                else None
            )
            xv = (xa_air_bsw_var(nth(1, zas)) if (pairp(zas) and al_num_eq(xa_list_len(zas), 2)) else None)
            xdi = (None if (xv is None) else defs.get(xv))
            xty = ("" if (xv is None) else (str(xa_air_v_dst_type(head(xa_air_inst_dsts(xdi)))) if (not (xdi is None)) else str(xa_air_v_op_type([sym("var"), xv], valtbl))))
            if ((not (xv is None)) and al_equal(xty, dty)):
                return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, defs, valtbl, nid, map_put(sub, d, [sym("var"), xv]), acc, True)
            else:
                return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, map_put(defs, d, ins), valtbl, nid, sub, cons(ins, acc), (chg if al_truthy(chg) else al_bool((not al_eq(ins, ins0)))))
        else:
            return xa_air_bsw_rw_insts(insts, al_wrap((i + 1)), n, (defs if (d is None) else map_put(defs, d, ins)), valtbl, nid, sub, cons(ins, acc), (chg if al_truthy(chg) else al_bool((not al_eq(ins, ins0)))))

# Add instructions in list `xs` into `defs` by their single destination name.
# local
def xa_air_bsw_put_list(xs, defs):
    if (xs is None):
        return defs
    else:
        d = xa_air_bsw_dst(head(xs), None)
        return xa_air_bsw_put_list(tail(xs), (defs if (d is None) else map_put(defs, d, head(xs))))

# Rewrite all blocks of `blocks` in order for `xa-air-opt-l-bswap-fn`.
# local
def xa_air_bsw_rw_blks(blocks: list[Any], b: int, nb: int, defs, valtbl, nid: int, sub, acc, chg):
    if (b >= nb):
        return [reverse(acc), sub, chg]
    else:
        blk = al_vec_ref(blocks, b)
        r = xa_air_bsw_rw_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), defs, valtbl, nid, sub, None, None)
        ni = nth(0, r)
        tm0 = xa_air_blk_term(blk)
        tm = (
            tm0
            if ((tm0 is None) or al_num_eq(al_len(nth(3, r)), 0))
            else xa_air_opt_subst_term(tm0, nth(3, r))
        )
        bchg = al_or(nth(4, r), lambda: al_bool((not al_eq(tm, tm0))))
        nbk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                tm,
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        return xa_air_bsw_rw_blks(blocks, al_wrap((b + 1)), nb, nth(1, r), valtbl, nth(2, r), nth(3, r), cons(nbk, acc), (chg if al_truthy(chg) else bchg))

# Recognize tagged/untagged SWAR bswap32 and bswap16 byte-reversal trees into `l.bswap` and fold narrow round-trips.
def xa_air_opt_l_bswap_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if al_num_eq(nb, 0):
        return fn
    else:
        sc = xa_air_bsw_scan_blks(blocks, 0, nb, {}, None)
        if (not al_truthy(tail(sc))):
            return fn
        else:
            valtbl = xa_air_fn_valtbl(fn)
            r = xa_air_bsw_rw_blks(blocks, 0, nb, head(sc), valtbl, 0, {}, None, None)
            if (not al_truthy(nth(2, r))):
                return fn
            else:
                bv0 = xa_air_list_to_vec(nth(0, r))
                bv = (
                    bv0
                    if al_num_eq(al_len(nth(1, r)), 0)
                    else xa_air_opt_apply_subst_blks(bv0, 0, nb, nth(1, r), None)
                )
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, bv))

# Keep GC-/call-invariant dom-prop `ptr-m` keys across calls and merges (incl. immutable length & `ult` facts).
def xa_air_opt_dp_keep_ptr_inv2(ptr_m):
    return al_map_fold((lambda out, k, v: (
        map_put(out, k, v)
        if (stringp(k) and
            (((al_len(k) >= 5) and
                    (al_truthy(string_eq_at(k, 0, "s104:")) or
                        al_truthy(string_eq_at(k, 0, "shl3:")) or
                        al_truthy(string_eq_at(k, 0, "ub8v:")))) or
                ((al_len(k) >= 4) and
                    (al_truthy(string_eq_at(k, 0, "ref:")) or
                        al_truthy(string_eq_at(k, 0, "ls3:")) or
                        al_truthy(string_eq_at(k, 0, "lb8:")) or
                        al_truthy(string_eq_at(k, 0, "lbv:")) or
                        al_truthy(string_eq_at(k, 0, "ubv:")))) or
                ((al_len(k) >= 3) and
                    (al_truthy(string_eq_at(k, 0, "lv:")) or
                        al_truthy(string_eq_at(k, 0, "lb:")) or
                        al_truthy(string_eq_at(k, 0, "ul:")) or
                        al_truthy(string_eq_at(k, 0, "um:")) or
                        al_truthy(string_eq_at(k, 0, "ak:"))))))
        else out
    )), {}, ptr_m)

# Track immutable string/packed-vec length (`lv:`/`ls3:`/`lb:`/`lb8:`/`lbv:`), derived bounds (`ubv:`/`ub8v:`), and `ak:`.
def xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, ptr_m):
    if (al_equal(dty, "val") and
        al_equal(op, "l.fix.word") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        h = ptr_m.get(("lb8:" + xa_air_v_op_arg1(head(args))))
        if (h is None):
            return ptr_m
        else:
            return map_put(ptr_m, ("lbv:" + d0), h)
    elif (not al_equal(dty, "i64")):
        return ptr_m
    elif (al_equal(op, "l.load") and
        pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))):
        v = xa_air_v_op_arg1(head(tail(args)))
        rv = xa_air_opt_dp_ref_get(v, ptr_m)
        off = xa_air_v_op_arg1(nth(2, args))
        if (al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl)) or
            (al_equal(off, 3) and ((("s104:" + v) in ptr_m) or (("s104:" + rv) in ptr_m)))):
            return map_put(map_put(ptr_m, ("lv:" + d0), rv), ("lb:" + d0), cons(rv, 0))
        else:
            return ptr_m
    elif (al_equal(op, "l.val.bits") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        h = ptr_m.get(("lbv:" + xa_air_v_op_arg1(head(args))))
        if (h is None):
            return ptr_m
        else:
            return map_put(ptr_m, ("lb8:" + d0), h)
    elif (al_equal(op, "l.shl") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_equal(head(tail(args)), [sym("imm-i"), 3])):
        rv = ptr_m.get(("lv:" + xa_air_v_op_arg1(head(args))))
        if (rv is None):
            return ptr_m
        else:
            return map_put(map_put(ptr_m, ("ls3:" + d0), rv), ("lb8:" + d0), cons(rv, 0))
    elif (al_equal(op, "l.sar") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_equal(head(tail(args)), [sym("imm-i"), 3])):
        u = ptr_m.get(("ub8v:" + xa_air_v_op_arg1(head(args))))
        if (u is None):
            return ptr_m
        else:
            return map_put(ptr_m, ("ubv:" + d0), u)
    elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and pairp(args) and pairp(tail(args))):
        a0 = head(args)
        a1 = head(tail(args))
        sub_p = al_equal(op, "l.sub")
        v0 = (cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) if ((not al_truthy(sub_p)) and
            al_eq(xa_air_v_op_tag(a1), sym("var")) and
            al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) else None))
        if ((v0 is None) or
            (not al_truthy(xa_air_opt_kb_word_p(tail(v0)))) or
            al_num_eq(tail(v0), -9223372036854775808)):
            return ptr_m
        else:
            bn = head(v0)
            d = ((0 - tail(v0)) if al_truthy(sub_p) else tail(v0))
            p1 = (map_put(ptr_m, ("ak:" + d0), cons(bn, d)) if ((d >= 1) and (d <= 64)) else ptr_m)
            lv = ptr_m.get(("lv:" + bn))
            ls3 = ptr_m.get(("ls3:" + bn))
            ub = ptr_m.get(("ubv:" + bn))
            p2 = (
                map_put(p1, ("lb:" + d0), cons(lv, (0 - d)))
                if ((not (lv is None)) and (d >= -64) and (d <= 0))
                else p1
            )
            p3 = (
                map_put(p2, ("lb8:" + d0), cons(ls3, al_div((0 - d), 8)))
                if ((not (ls3 is None)) and (d >= -512) and (d <= 0) and al_num_eq((d % 8), 0))
                else p2
            )
            if ((not (ub is None)) and (d >= 1) and (d < tail(ub))):
                return map_put(p3, ("ubv:" + d0), cons(head(ub), (tail(ub) - d)))
            else:
                return p3
    else:
        return ptr_m

# True when `(l.ult a0 a1)` is mathematically guaranteed by dominating `ul:`/`um:` or derived-bound `ubv:` in `ptr-m`.
def xa_air_opt_dp_eval_rel_ult(a0, a1, ptr_m):
    return (
        (
            (
                (
                    lambda ia, lb:
                        (
                            True
                            if (("ul:" + (ia + (":" + lb))) in ptr_m)
                            else al_or(
                                (
                                    lambda lv, ub:
                                        (
                                            al_bool((not (lv is None))) and
                                            (al_bool((not (ub is None))) and (al_equal(lv, head(ub)) and al_bool((tail(ub) >= 1))))
                                        )
                                )(ptr_m.get(("lv:" + lb)), ptr_m.get(("ubv:" + ia))),
                                lambda: (
                                    lambda ak:
                                        (
                                            (
                                                lambda mk:
                                                    (numberp(mk) and al_bool((tail(ak) <= mk)))
                                            )(ptr_m.get(("um:" + (head(ak) + (":" + lb)))))
                                            if (not (ak is None))
                                            else None
                                        )
                                )(ptr_m.get(("ak:" + ia)))
                            )
                        )
                )(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))
                if al_eq(xa_air_v_op_tag(a1), sym("var"))
                else None
            )
            if al_eq(xa_air_v_op_tag(a0), sym("var"))
            else None
        )
        if (al_len(ptr_m) > 0)
        else None
    )

# True when `blocks` contains a `call.rt` to `rt_fbip_*_vec_set` (skip unboxing before PTW rewrites vector sets).
# local
def xa_air_uiv2_has_fbip_vec_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_cs_has_fbip_p(iv, 0, al_len(iv))):
            return True
        else:
            return xa_air_uiv2_has_fbip_vec_p(blocks, al_wrap((b + 1)), nb)

# Collect all incoming `(pred-bid . arg-op)` edges targeting `(hname, pos)` across `blocks`.
def xa_air_uiv2_edges(blocks: list[Any], b: int, nb: int, hname, pos: int, acc):
    if (b >= nb):
        return acc
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        return xa_air_uiv2_edges(blocks, al_wrap((b + 1)), nb, hname, pos, xa_air_uiv2_edges_ops(tas, b, hname, pos, acc))

# Appends `(b . arg)` entries from terminator operands `ops` targeting `(hname, pos)`.
# local
def xa_air_uiv2_edges_ops(ops, b: int, hname, pos: int, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(op)), hname)):
            ea = xa_air_v_op_arg2(op)
            return xa_air_uiv2_edges_ops(tail(ops), b, hname, pos, (cons(cons(b, nth(pos, ea)), acc) if (pos < xa_list_len(ea)) else acc))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_uiv2_edges_ops(cons(nth(2, op), tail(ops)), b, hname, pos, acc)
        else:
            return xa_air_uiv2_edges_ops(tail(ops), b, hname, pos, acc)

# True when `vbits` (result of `l.val.bits p`) feeds `l.sar 3`, `l.add`/`l.sub`, or signed/eq comparison in `bks`.
# local
def xa_air_uiv2_vbits_pays_p(vbits, bks, blocks: list[Any]):
    if (bks is None):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(bks)))
        if al_truthy(xa_air_uiv2_vbits_pays_is(iv, 0, al_len(iv), vbits)):
            return True
        else:
            return xa_air_uiv2_vbits_pays_p(vbits, tail(bks), blocks)

# Checks whether `vbits` feeds an untaggable shift, add/sub, or comparison inside instruction vector `iv`.
# local
def xa_air_uiv2_vbits_pays_is(iv: list[Any], i: int, n: int, vbits):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        hit = (
            pairp(as_) and
            (
                pairp(tail(as_)) and
                (
                    (
                        al_equal(op, "l.sar") and
                        (al_equal(nth(0, as_), [sym("var"), vbits]) and al_equal(nth(1, as_), [sym("imm-i"), 3]))
                    ) or
                    (
                        (
                            (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
                            (al_equal(nth(0, as_), [sym("var"), vbits]) or al_equal(nth(1, as_), [sym("var"), vbits]))
                        ) or
                        (
                            (
                                al_equal(op, "l.eq") or
                                (
                                    al_equal(op, "l.ne") or
                                    (
                                        al_equal(op, "l.lt") or
                                        (al_equal(op, "l.le") or (al_equal(op, "l.gt") or al_equal(op, "l.ge")))
                                    )
                                )
                            ) and
                            (al_equal(nth(0, as_), [sym("var"), vbits]) or al_equal(nth(1, as_), [sym("var"), vbits]))
                        )
                    )
                )
            )
        )
        if al_truthy(hit):
            return True
        else:
            return xa_air_uiv2_vbits_pays_is(iv, al_wrap((i + 1)), n, vbits)

# Check `p`'s uses across `blocks`: rejects hot-loop non-`l.val.bits` uses (except edges to `cand-pos-m` of `hname`).
# Returns `(has-any-vbits . has-val-use-anywhere)` or nil.
# local
def xa_air_uiv2_chk_uses(p, hbid: int, hname, pos: int, body_set, blocks: list[Any], b: int, nb: int, cand_pos_m, has_vb, any_val):
    if (b >= nb):
        return cons(has_vb, any_val)
    else:
        blk = al_vec_ref(blocks, b)
        in_lp = al_bool((b in body_set))
        cold_p = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
            lambda: xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold")
        )
        iv = xa_air_blk_insts(blk)
        ir = xa_air_uiv2_chk_is(iv, 0, al_len(iv), p, in_lp, cold_p, has_vb, any_val)
        if (ir is None):
            return None
        else:
            tm = xa_air_blk_term(blk)
            tas = (None if (tm is None) else xa_air_term_args(tm))
            tr = xa_air_uiv2_chk_tm(tas, p, hname, pos, in_lp, cold_p, cand_pos_m, tail(ir))
            if (tr is None):
                return None
            else:
                return xa_air_uiv2_chk_uses(p, hbid, hname, pos, body_set, blocks, al_wrap((b + 1)), nb, cand_pos_m, head(ir), tail(tr))

# Validates uses of `p` inside one block's instructions, rejecting hot-loop non-`l.val.bits` and pinned uses.
# local
def xa_air_uiv2_chk_is(iv: list[Any], i: int, n: int, p, in_lp, cold_p, has_vb, any_val):
    if (i >= n):
        return cons(has_vb, any_val)
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_uiv2_ops_has_p(as_, p))):
            return xa_air_uiv2_chk_is(iv, al_wrap((i + 1)), n, p, in_lp, cold_p, has_vb, any_val)
        elif al_truthy(xa_air_r1_pinned_inst_p(ins)):
            return None
        elif (al_equal(op, "l.val.bits") and
            pairp(as_) and
            (tail(as_) is None) and
            al_equal(head(as_), [sym("var"), p])):
            return xa_air_uiv2_chk_is(iv, al_wrap((i + 1)), n, p, in_lp, cold_p, True, any_val)
        elif (al_truthy(in_lp) and (not al_truthy(cold_p))):
            return None
        else:
            return xa_air_uiv2_chk_is(iv, al_wrap((i + 1)), n, p, in_lp, cold_p, has_vb, True)

# Validates uses of `p` inside one block's terminator, allowing self/partner header edges and exit uses.
# local
def xa_air_uiv2_chk_tm(ops, p, hname, pos: int, in_lp, cold_p, cand_pos_m, any_val):
    if (ops is None):
        return cons(True, any_val)
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(op)), hname)):
            er = xa_air_uiv2_chk_bref(xa_air_v_op_arg2(op), 0, p, pos, in_lp, cold_p, cand_pos_m, any_val)
            if (er is None):
                return None
            else:
                return xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, tail(er))
        elif al_eq(tg, sym("blk-ref")):
            if al_truthy(xa_air_uiv2_ops_has_p(xa_air_v_op_arg2(op), p)):
                if (al_truthy(in_lp) and (not al_truthy(cold_p))):
                    return None
                else:
                    return xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, True)
            else:
                return xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_uiv2_chk_tm(cons(nth(2, op), tail(ops)), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val)
        elif (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(op), p)):
            if (al_truthy(in_lp) and (not al_truthy(cold_p))):
                return None
            else:
                return xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, True)
        else:
            return xa_air_uiv2_chk_tm(tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val)

# Checks header-edge argument list `ea` for direct uses of `p` targeting non-candidate slots.
# local
def xa_air_uiv2_chk_bref(ea, j: int, p, pos: int, in_lp, cold_p, cand_pos_m, any_val):
    if (ea is None):
        return cons(True, any_val)
    else:
        a = head(ea)
        if (not (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), p))):
            return xa_air_uiv2_chk_bref(tail(ea), al_wrap((j + 1)), p, pos, in_lp, cold_p, cand_pos_m, any_val)
        elif (al_num_eq(j, pos) or (j in cand_pos_m)):
            return xa_air_uiv2_chk_bref(tail(ea), al_wrap((j + 1)), p, pos, in_lp, cold_p, cand_pos_m, any_val)
        elif (al_truthy(in_lp) and (not al_truthy(cold_p))):
            return None
        else:
            return xa_air_uiv2_chk_bref(tail(ea), al_wrap((j + 1)), p, pos, in_lp, cold_p, cand_pos_m, True)

# Tail-recursively returns true when operand list `ops` references SSA variable `v`.
# local
def xa_air_uiv2_ops_has_p(ops, v):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and al_equal(xa_air_v_op_arg1(head(ops)), v)):
        return True
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")):
        return xa_air_uiv2_ops_has_p(xa_append_fast(xa_air_v_op_arg2(head(ops)), tail(ops)), v)
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_uiv2_ops_has_p(cons(nth(2, head(ops)), tail(ops)), v)
    else:
        return xa_air_uiv2_ops_has_p(tail(ops), v)

# Extracts `(src-bid . arg[pos])` pairs from precomputed `xa-air-sroa-inc-src` edge list in O(deg_in).
def xa_air_sroa_inc_pos(es, pos: int, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        return xa_air_sroa_inc_pos(tail(es), pos, (cons(cons(head(e), nth(pos, tail(e))), acc) if (pos < xa_list_len(tail(e))) else acc))

# Select all profitable `val (fix)` params of header `hbid` (recording proven `fit60` range flag in element 3).
# local
def xa_air_uiv2_pick_params(ps, j: int, hbid: int, hname, body_set, all_ks, blocks, nb, valtbl, frefs, cand_m, inc_m, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pfs = xa_air_v_param_facts(p)
        ok0 = (
            (
                (
                    al_bool((not (pn in frefs))) and
                    (al_bool((not (("uiv2_" + pn) in valtbl))) and al_bool((not (("uiv2s_" + pn) in valtbl))))
                )
                if al_truthy(xa_air_v_has_fact_p(pfs, "fix"))
                else None
            )
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        eds = (xa_air_sroa_inc_pos(inc_m.get(hname), j, None) if al_truthy(ok0) else None)
        ok1 = (
            ((xa_air_uiv2_eds_vars_p(eds) if pairp(tail(eds)) else None) if pairp(eds) else None)
            if al_truthy(ok0)
            else None
        )
        ur = (
            xa_air_uiv2_chk_uses(pn, hbid, hname, j, body_set, blocks, 0, nb, cand_m, None, None)
            if al_truthy(ok1)
            else None
        )
        vb_nm = (
            xa_air_uiv2_find_vbits_body(all_ks, blocks, pn)
            if (pairp(ur) and al_truthy(head(ur)))
            else None
        )
        pays = (xa_air_uiv2_vbits_pays_p(vb_nm, all_ks, blocks) if (not (vb_nm is None)) else None)
        rg = (xa_air_opt_kb_param_rng(pfs) if al_truthy(pays) else None)
        f60 = (
            pairp(rg) and
            (al_bool((head(rg) >= -288230376151711744)) and al_bool((tail(rg) <= 288230376151711743)))
        )
        return xa_air_uiv2_pick_params(tail(ps), al_wrap((j + 1)), hbid, hname, body_set, all_ks, blocks, nb, valtbl, frefs, cand_m, inc_m, (cons([j, pn, tail(ur), f60], acc) if al_truthy(pays) else acc))

# Returns true when every incoming edge argument in `eds` is a `'var` operand.
# local
def xa_air_uiv2_eds_vars_p(eds):
    if (eds is None):
        return True
    elif (not al_eq(xa_air_v_op_tag(tail(head(eds))), sym("var"))):
        return None
    else:
        return xa_air_uiv2_eds_vars_p(tail(eds))

# Finds the first `(l.val.bits p)` destination name across blocks `bks`.
# local
def xa_air_uiv2_find_vbits_body(bks, blocks: list[Any], p):
    if (bks is None):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(bks)))
        r = xa_air_uiv_find_vbits(iv, 0, al_len(iv), p)
        if (not (r is None)):
            return r
        else:
            return xa_air_uiv2_find_vbits_body(tail(bks), blocks, p)

# Collects parameter slot indices of eligible `val (fix)` header params not referenced in facts.
# local
def xa_air_uiv2_cand_pos(ps, j: int, frefs, valtbl, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        ok = (
            (
                (
                    al_bool((not (pn in frefs))) and
                    (al_bool((not (("uiv2_" + pn) in valtbl))) and al_bool((not (("uiv2s_" + pn) in valtbl))))
                )
                if al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"))
                else None
            )
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        return xa_air_uiv2_cand_pos(tail(ps), al_wrap((j + 1)), frefs, valtbl, (map_put(m, j, True) if al_truthy(ok) else m))

# Rewrites all incoming edges targeting `hname` to pass untagged `i64` values and records edge pre-insts.
# local
def xa_air_uiv2_rw_edges(blocks: list[Any], b: int, nb: int, hname, sel_pos, sel_nm, valtbl, idom, tid: int, add_m, tm_m):
    if (b >= nb):
        return [add_m, tm_m, tid]
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_air_uiv2_rw_edges(blocks, al_wrap((b + 1)), nb, hname, sel_pos, sel_nm, valtbl, idom, tid, add_m, tm_m)
        else:
            r = xa_air_uiv2_rw_tops(xa_air_term_args(tm), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, None, None, None)
            return xa_air_uiv2_rw_edges(blocks, al_wrap((b + 1)), nb, hname, sel_pos, sel_nm, valtbl, idom, nth(2, r), (add_m if (nth(1, r) is None) else map_put(add_m, b, reverse(nth(1, r)))), (
                map_put(tm_m, b, xa_air_mk_term(xa_air_term_op(tm), nth(0, r), xa_air_term_src(tm), xa_air_term_attrs(tm)))
                if al_truthy(nth(3, r))
                else tm_m
            ))

# Rewrites one `blk-ref` targeting `hname`, emitting edge untag instructions into `adds`.
# local
def xa_air_uiv2_rw_bref(op, b: int, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid: int, adds):
    if (al_eq(xa_air_v_op_tag(op), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(op)), hname)):
        r = xa_air_uiv2_rw_ea(xa_air_v_op_arg2(op), 0, b, sel_pos, sel_nm, valtbl, blocks, idom, tid, None, adds)
        return [[sym("blk-ref"), xa_air_v_op_arg1(op), nth(0, r)], nth(1, r), nth(2, r), True]
    else:
        return [op, adds, tid, None]

# Rewrites all `blk-ref` and `sw-arm` terminator operands targeting `hname` for block `b`.
# local
def xa_air_uiv2_rw_tops(ops, b: int, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid: int, acc, adds, chg):
    if (ops is None):
        return [reverse(acc), adds, tid, chg]
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            r = xa_air_uiv2_rw_bref(op, b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, adds)
            return xa_air_uiv2_rw_tops(tail(ops), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, nth(2, r), cons(nth(0, r), acc), nth(1, r), (chg if al_truthy(chg) else nth(3, r)))
        elif al_eq(tg, sym("sw-arm")):
            r = xa_air_uiv2_rw_bref(nth(2, op), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, adds)
            return xa_air_uiv2_rw_tops(tail(ops), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, nth(2, r), cons([sym("sw-arm"), nth(1, op), nth(0, r)], acc), nth(1, r), (chg if al_truthy(chg) else nth(3, r)))
        else:
            return xa_air_uiv2_rw_tops(tail(ops), b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons(op, acc), adds, chg)

# Rewrites one edge's argument list, bypassing `(l.fix.word w)` when dominating `b` or reusing existing `l.sar 3`.
# local
def xa_air_uiv2_rw_ea(ea, j: int, b: int, sel_pos, sel_nm, valtbl, blocks, idom, tid: int, acc, adds):
    if (ea is None):
        return [reverse(acc), adds, tid]
    else:
        a = head(ea)
        sp = sel_pos.get(j)
        if (sp is None):
            return xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons(a, acc), adds)
        else:
            av = xa_air_v_op_arg1(a)
            hit_u = sel_nm.get(av)
            if (not (hit_u is None)):
                return xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons([sym("var"), hit_u], acc), adds)
            else:
                iv = xa_air_blk_insts(al_vec_ref(blocks, b))
                ni = al_len(iv)
                fw = xa_air_uiv2_fixword_src(av, b, valtbl, blocks, idom)
                vb = (
                    (xa_air_uiv_find_vbits(iv, 0, ni, av) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
                    if (fw is None)
                    else fw
                )
                hs = (None if (vb is None) else xa_air_uiv2_find_sar3(iv, 0, ni, vb))
                if (not (hs is None)):
                    return xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tid, cons([sym("var"), hs], acc), adds)
                elif (not (vb is None)):
                    fr = xa_air_opt_fresh_var("uiv2e_", tid, valtbl)
                    un = head(fr)
                    i1 = xa_air_mk_inst([[un, "i64"]], "l.sar", [[sym("var"), vb], [sym("imm-i"), 3]], None, None, None)
                    return xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tail(fr), cons([sym("var"), un], acc), cons(i1, adds))
                else:
                    fr1 = xa_air_opt_fresh_var("uiv2b_", tid, valtbl)
                    bn = head(fr1)
                    fr2 = xa_air_opt_fresh_var("uiv2e_", tail(fr1), valtbl)
                    un = head(fr2)
                    i1 = xa_air_mk_inst([[bn, "i64"]], "l.val.bits", [a], None, None, None)
                    i2 = xa_air_mk_inst([[un, "i64"]], "l.sar", [[sym("var"), bn], [sym("imm-i"), 3]], None, None, None)
                    return xa_air_uiv2_rw_ea(tail(ea), al_wrap((j + 1)), b, sel_pos, sel_nm, valtbl, blocks, idom, tail(fr2), cons([sym("var"), un], acc), cons(i2, cons(i1, adds)))

# Rewrite header params, prepend `l.shl`, drop `(l.val.bits p)` into `subst`, materialize `val` re-tags ONLY inside
# exit/cold blocks that actually use `p` directly (never in the hot loop header!), and hoist invariant `l.val.bits(fix)` in `H`.
# local
def xa_air_uiv2_apply_hdr(fn, blocks: list[Any], hbid: int, hname, body_ks, sel, valtbl, idom, f60_m):
    nb = al_len(blocks)
    sm = xa_air_uiv2_build_sel(sel, {}, {}, {}, None, f60_m)
    sel_pos = nth(0, sm)
    sel_nm = nth(1, sm)
    shl_by_p = nth(2, sm)
    prep = nth(3, sm)
    f60_1 = nth(4, sm)
    er = xa_air_uiv2_rw_edges(blocks, 0, nb, hname, sel_pos, sel_nm, valtbl, idom, 0, {}, {})
    add_m0 = nth(0, er)
    tm_m = nth(1, er)
    tid0 = nth(2, er)
    pre_b = idom.get(hbid)
    hiv = xa_air_blk_insts(al_vec_ref(blocks, hbid))
    hr = (
        xa_air_uiv2_hoist_inv_fix(hiv, 0, al_len(hiv), pre_b, hbid, valtbl, idom, shl_by_p, tid0, None, {}, {})
        if ((not (body_ks is None)) and (not (pre_b is None)) and (not al_num_eq(pre_b, hbid)))
        else [None, {}, {}, tid0]
    )
    add_m = (
        add_m0
        if (nth(0, hr) is None)
        else map_put(add_m0, pre_b, xa_append_fast(add_m0.get(pre_b), reverse(nth(0, hr))))
    )
    br = xa_air_uiv2_rw_blks(blocks, 0, nb, hbid, sel_pos, sel_nm, shl_by_p, prep, add_m, tm_m, valtbl, nth(3, hr), nth(1, hr), None)
    bv0 = head(br)
    sub = tail(br)
    bv = (bv0 if al_num_eq(al_len(sub), 0) else xa_air_opt_apply_subst_blks(bv0, 0, nb, sub, None))
    return cons(xa_air_opt_rebuild_fn_bi(fn, bv, xa_air_fn_blkidx(fn)), f60_1)

# Hoists loop-invariant `(l.val.bits q)` (`q` a dominating `val (fix)`) from `H` to `pre-b` for cmp untagging.
# local
def xa_air_uiv2_hoist_inv_fix(iv: list[Any], i: int, n: int, pre_b: int, hbid: int, valtbl, idom, shl_by_p, tid: int, adds, sub, qseen):
    if (i >= n):
        return [adds, sub, qseen, tid]
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        ok = (
            al_equal(op, "l.val.bits") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        pairp(as_) and
                        (
                            al_bool((tail(as_) is None)) and
                            (
                                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                                al_bool((not (xa_air_v_op_arg1(head(as_)) in shl_by_p)))
                            )
                        )
                    )
                )
            )
        )
        if (not al_truthy(ok)):
            return xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tid, adds, sub, qseen)
        else:
            qn = xa_air_v_op_arg1(head(as_))
            dn = xa_air_v_dst_name(head(ds))
            prev = qseen.get(qn)
            if (not (prev is None)):
                return xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tid, adds, map_put(sub, dn, [sym("var"), prev]), qseen)
            else:
                qfs = xa_air_v_val_facts(qn, valtbl)
                qe = xa_air_v_val_entry(qn, valtbl)
                qdef = (nth(3, qe) if pairp(qe) else None)
                inv = (
                    (
                        (xa_air_v_dom_p(qdef, pre_b, idom) if (not al_num_eq(qdef, hbid)) else None)
                        if numberp(qdef)
                        else None
                    )
                    if al_truthy(xa_air_v_has_fact_p(qfs, "fix"))
                    else None
                )
                if (not al_truthy(inv)):
                    return xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tid, adds, sub, qseen)
                else:
                    f1 = xa_air_opt_fresh_var("uiv2ib_", tid, valtbl)
                    bn = head(f1)
                    f2 = xa_air_opt_fresh_var("uiv2iu_", tail(f1), valtbl)
                    un = head(f2)
                    f3 = xa_air_opt_fresh_var("uiv2is_", tail(f2), valtbl)
                    sn = head(f3)
                    i1 = xa_air_mk_inst([[bn, "i64"]], "l.val.bits", [[sym("var"), qn]], None, None, None)
                    i2 = xa_air_mk_inst([[un, "i64"]], "l.sar", [[sym("var"), bn], [sym("imm-i"), 3]], None, None, None)
                    i3 = xa_air_mk_inst([[sn, "i64"]], "l.shl", [[sym("var"), un], [sym("imm-i"), 3]], None, None, None)
                    return xa_air_uiv2_hoist_inv_fix(iv, al_wrap((i + 1)), n, pre_b, hbid, valtbl, idom, shl_by_p, tail(f3), cons(i3, cons(i2, cons(i1, adds))), map_put(sub, dn, [sym("var"), sn]), map_put(qseen, qn, sn))

# Builds parameter-rewrite tables, header `l.shl` pre-instructions, and proven `fit60` seeds for `sel`.
# local
def xa_air_uiv2_build_sel(sel, pos_m, nm_m, shl_m, prep, f60_m):
    if (sel is None):
        return [pos_m, nm_m, shl_m, reverse(prep), f60_m]
    else:
        it = head(sel)
        pos = nth(0, it)
        pn = nth(1, it)
        is60 = nth(3, it)
        un = ("uiv2_" + pn)
        sn = ("uiv2s_" + pn)
        i1 = xa_air_mk_inst([[sn, "i64"]], "l.shl", [[sym("var"), un], [sym("imm-i"), 3]], None, None, None)
        return xa_air_uiv2_build_sel(tail(sel), map_put(pos_m, pos, cons(pn, un)), map_put(nm_m, pn, un), map_put(shl_m, pn, sn), cons(i1, prep), (map_put(f60_m, un, True) if al_truthy(is60) else f60_m))

# Replaces selected `val (fix)` parameters in header parameter list `ps` with unboxed `i64` params.
# local
def xa_air_uiv2_rw_ps(ps, j: int, sel_pos, acc):
    if (ps is None):
        return reverse(acc)
    else:
        sp = sel_pos.get(j)
        return xa_air_uiv2_rw_ps(tail(ps), al_wrap((j + 1)), sel_pos, cons((head(ps) if (sp is None) else [tail(sp), "i64", None]), acc))

# Insert `adds` at end of `insts`, keeping any trailing `b1` compare at the very end for x86-64 `cmp; jcc` fusion.
# local
def xa_air_uiv2_append_adds(insts, adds):
    if ((adds is None) or (insts is None)):
        return xa_append_fast(insts, adds)
    else:
        rev = reverse(insts)
        last = head(rev)
        ds = xa_air_inst_dsts(last)
        if (pairp(ds) and (tail(ds) is None) and al_equal(str(xa_air_v_dst_type(head(ds))), "b1")):
            return xa_append_fast(reverse(tail(rev)), xa_append_fast(adds, [last]))
        else:
            return xa_append_fast(insts, adds)

# Materialize `(l.fix.word (l.shl uiv2_p 3))` locally at the top of an exit/cold block `b` for each unboxed `p` used there.
# local
def xa_air_uiv2_blk_mat(pks, sel_nm, insts, tm, valtbl, tid: int, prep, lsub):
    if (pks is None):
        return [reverse(prep), lsub, tid]
    else:
        pn = head(pks)
        used = al_or(
            xa_air_uiv2_ilist_has_p(insts, pn),
            lambda: (xa_air_uiv2_ops_has_p(xa_air_term_args(tm), pn) if (not (tm is None)) else None)
        )
        if (not al_truthy(used)):
            return xa_air_uiv2_blk_mat(tail(pks), sel_nm, insts, tm, valtbl, tid, prep, lsub)
        else:
            un = sel_nm.get(pn)
            f1 = xa_air_opt_fresh_var("uiv2xs_", tid, valtbl)
            sn = head(f1)
            f2 = xa_air_opt_fresh_var("uiv2xv_", tail(f1), valtbl)
            vn = head(f2)
            i1 = xa_air_mk_inst([[sn, "i64"]], "l.shl", [[sym("var"), un], [sym("imm-i"), 3]], None, None, None)
            i2 = xa_air_mk_inst([[vn, "val"]], "l.fix.word", [[sym("var"), sn]], None, None, [["tag0", True]])
            return xa_air_uiv2_blk_mat(tail(pks), sel_nm, insts, tm, valtbl, tail(f2), cons(i2, cons(i1, prep)), map_put(lsub, pn, [sym("var"), vn]))

# Returns true when any instruction in list `insts` references SSA variable `v`.
# local
def xa_air_uiv2_ilist_has_p(insts, v):
    if (insts is None):
        return None
    elif al_truthy(xa_air_uiv2_ops_has_p(xa_air_inst_args(head(insts)), v)):
        return True
    else:
        return xa_air_uiv2_ilist_has_p(tail(insts), v)

# Applies local substitution map `lsub` to every instruction in list `insts`.
# local
def xa_air_uiv2_subst_ilist(insts, lsub, acc):
    if (insts is None):
        return reverse(acc)
    else:
        return xa_air_uiv2_subst_ilist(tail(insts), lsub, cons(xa_air_opt_subst_inst(head(insts), lsub), acc))

# Rewrites all blocks with unboxed header params, stripped `l.val.bits`, edge adds, and exit re-tags.
# local
def xa_air_uiv2_rw_blks(blocks: list[Any], b: int, nb: int, hbid: int, sel_pos, sel_nm, shl_by_p, prep, add_m, tm_m, valtbl, tid: int, sub, acc):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), sub)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        ir = xa_air_uiv2_strip_vbits(iv, 0, al_len(iv), shl_by_p, sub, None)
        insts0 = head(ir)
        sub1 = tail(ir)
        ntm0 = (tm_m.get(b) if (b in tm_m) else xa_air_blk_term(blk))
        mr = xa_air_uiv2_blk_mat(map_keys(sel_nm), sel_nm, insts0, ntm0, valtbl, tid, None, {})
        mprep = nth(0, mr)
        lsub = nth(1, mr)
        tid1 = nth(2, mr)
        insts0b = (
            insts0
            if al_num_eq(al_len(lsub), 0)
            else xa_air_r1_prepend_list(mprep, xa_air_uiv2_subst_ilist(insts0, lsub, None))
        )
        ntm = (ntm0 if al_num_eq(al_len(lsub), 0) else xa_air_opt_subst_term(ntm0, lsub))
        insts1 = (xa_air_r1_prepend_list(prep, insts0b) if al_num_eq(b, hbid) else insts0b)
        adds = add_m.get(b)
        insts2 = (insts1 if (adds is None) else xa_air_uiv2_append_adds(insts1, adds))
        nbp = (
            xa_air_uiv2_rw_ps(xa_air_blk_params(blk), 0, sel_pos, None)
            if al_num_eq(b, hbid)
            else xa_air_blk_params(blk)
        )
        return xa_air_uiv2_rw_blks(blocks, al_wrap((b + 1)), nb, hbid, sel_pos, sel_nm, shl_by_p, prep, add_m, tm_m, valtbl, tid1, sub1, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, xa_air_list_to_vec(insts2), ntm, xa_air_blk_attrs(blk)),
            acc
        ))

# Drops `(l.val.bits p)` instructions for unboxed params and records their replacements in `sub`.
# local
def xa_air_uiv2_strip_vbits(iv: list[Any], i: int, n: int, shl_by_p, sub, acc):
    if (i >= n):
        return cons(reverse(acc), sub)
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        hit = (
            shl_by_p.get(xa_air_v_op_arg1(head(as_)))
            if (al_equal(op, "l.val.bits") and
                (not (dn is None)) and
                pairp(as_) and
                (tail(as_) is None) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            else None
        )
        if (not (hit is None)):
            return xa_air_uiv2_strip_vbits(iv, al_wrap((i + 1)), n, shl_by_p, map_put(sub, dn, [sym("var"), hit]), acc)
        elif ((not (dn is None)) and (dn in sub)):
            return xa_air_uiv2_strip_vbits(iv, al_wrap((i + 1)), n, shl_by_p, sub, acc)
        else:
            return xa_air_uiv2_strip_vbits(iv, al_wrap((i + 1)), n, shl_by_p, sub, cons(ins, acc))

# Check whether a non-loop join block param `p` (`val`) has ALL incoming edges from `(l.fix.word w)` dominating each pred
# and ALL uses across `fn` strictly `(l.val.bits p)` (proving `p` is `fix` even when `bw` omitted `(facts fix)`).
# local
def xa_air_uiv2_join_eds_fw_p(eds, blocks, valtbl, idom):
    if (eds is None):
        return True
    elif (not al_eq(xa_air_v_op_tag(tail(head(eds))), sym("var"))):
        return None
    elif (xa_air_uiv2_fixword_src(xa_air_v_op_arg1(tail(head(eds))), head(head(eds)), valtbl, blocks, idom) is None):
        return None
    else:
        return xa_air_uiv2_join_eds_fw_p(tail(eds), blocks, valtbl, idom)

# Picks non-loop `val` join parameters fed strictly by `l.fix.word` and consumed strictly by `l.val.bits`.
# local
def xa_air_uiv2_pick_join(ps, j: int, jbid: int, jname, all_ks, blocks, nb, valtbl, idom, frefs, inc_m, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        ok0 = (
            al_equal(str(xa_air_v_param_type(p)), "val") and
            (
                al_bool((not (pn in frefs))) and
                (al_bool((not (("uiv2_" + pn) in valtbl))) and al_bool((not (("uiv2s_" + pn) in valtbl))))
            )
        )
        eds = (xa_air_sroa_inc_pos(inc_m.get(jname), j, None) if al_truthy(ok0) else None)
        ok1 = (
            (
                (xa_air_uiv2_join_eds_fw_p(eds, blocks, valtbl, idom) if pairp(tail(eds)) else None)
                if pairp(eds)
                else None
            )
            if al_truthy(ok0)
            else None
        )
        ur = (
            xa_air_uiv2_chk_uses(pn, jbid, jname, j, {}, blocks, 0, nb, {}, None, None)
            if al_truthy(ok1)
            else None
        )
        ok2 = ((al_bool((not al_truthy(tail(ur)))) if al_truthy(head(ur)) else None) if pairp(ur) else None)
        return xa_air_uiv2_pick_join(tail(ps), al_wrap((j + 1)), jbid, jname, all_ks, blocks, nb, valtbl, idom, frefs, inc_m, (cons([j, pn, None, None], acc) if al_truthy(ok2) else acc))

# True when any non-cold block in `bks` contains a GC-capable call (skip `uiv2` when a hot call forces raw-`i64` spills).
# local
def xa_air_uiv2_body_hot_gc_p(bks, blocks: list[Any]):
    if (bks is None):
        return None
    else:
        blk = al_vec_ref(blocks, head(bks))
        ba = xa_air_blk_attrs(blk)
        cold = al_or(xa_air_v_has_attr_p(ba, "cold"), lambda: xa_air_v_has_attr_p(ba, "pwf-cold"))
        iv = xa_air_blk_insts(blk)
        if ((not al_truthy(cold)) and al_truthy(xa_air_uiv2_iv_gc_p(iv, 0, al_len(iv)))):
            return True
        else:
            return xa_air_uiv2_body_hot_gc_p(tail(bks), blocks)

# Scans one block's instructions for any GC-capable call (`call`, `call.u`, `call.clo`, or GC `call.rt`; excludes `nogc` and `rt_w1d_vec_writable`).
# local
def xa_air_uiv2_iv_gc_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        is_call = (
            al_equal(op, "call") or
            (al_equal(op, "call.u") or (al_equal(op, "call.clo") or al_equal(op, "call.rt")))
        )
        nogc_rt = (
            al_or(
                xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)),
                lambda: (
                    pairp(as_) and
                    (
                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                        al_equal(str(xa_air_v_op_arg1(head(as_))), "rt_w1d_vec_writable")
                    )
                )
            )
            if al_equal(op, "call.rt")
            else None
        )
        if (al_truthy(is_call) and (not al_truthy(nogc_rt))):
            return True
        else:
            return xa_air_uiv2_iv_gc_p(iv, al_wrap((i + 1)), n)

# Iterates `xa-air-uiv2-pick-params` to a fixpoint so partner-slot chains (p0 -> p1 -> p2) close cleanly.
# local
def xa_air_uiv2_pick_fix(bps, h: int, bn, body_set, all_ks, blocks, nb: int, valtbl, frefs, cm, only_pos: int, inc_m):
    if al_num_eq(al_len(cm), 0):
        return None
    else:
        sel = xa_air_uiv2_filter_pos(xa_air_uiv2_pick_params(bps, 0, h, bn, body_set, all_ks, blocks, nb, valtbl, frefs, cm, inc_m, None), only_pos)
        cm1 = xa_air_uiv2_sel_pos_set(sel, {})
        if ((sel is None) or al_num_eq(al_len(cm1), al_len(cm))):
            return sel
        else:
            return xa_air_uiv2_pick_fix(bps, h, bn, body_set, all_ks, blocks, nb, valtbl, frefs, cm1, only_pos, inc_m)

# Finds the first eligible loop header or fixnum join block in `rpo` and unboxes its selected params.
# local
def xa_air_uiv2_try_rpo(fn, rpo, all_ks, blocks: list[Any], preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos: int, f60_m, inc_m):
    if (rpo is None):
        return None
    else:
        h = head(rpo)
        blk = al_vec_ref(blocks, h)
        bn = str(xa_air_blk_name(blk))
        bes = be_m.get(h)
        bps = xa_air_blk_params(blk)
        is_hdr = (
            (
                (
                    (
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                            al_bool((not (bn in inst_tgts)))
                        )
                        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))
                        else None
                    )
                    if pairp(bps)
                    else None
                )
                if pairp(bes)
                else None
            )
            if (h > 0)
            else None
        )
        is_join = (
            al_bool((not al_truthy(is_hdr))) and
            (
                al_bool((only_pos < 0)) and
                (
                    al_bool((h > 0)) and
                    (
                        al_bool((bes is None)) and
                        (
                            pairp(bps) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                                al_bool((not (bn in inst_tgts)))
                            )
                        )
                    )
                )
            )
        )
        if al_truthy(is_hdr):
            body_set = xa_air_cs_loop_bfs(bes, h, preds_m, map_put({}, h, True))
            body_ks = map_keys(body_set)
            hot_gc = xa_air_uiv2_body_hot_gc_p(body_ks, blocks)
            cm0 = ({} if al_truthy(hot_gc) else (map_put({}, only_pos, True) if (only_pos >= 0) else xa_air_uiv2_cand_pos(bps, 0, frefs, valtbl, {})))
            sel = xa_air_uiv2_pick_fix(bps, h, bn, body_set, all_ks, blocks, al_len(blocks), valtbl, frefs, cm0, only_pos, inc_m)
            if (sel is None):
                return xa_air_uiv2_try_rpo(fn, tail(rpo), all_ks, blocks, preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos, f60_m, inc_m)
            else:
                return xa_air_uiv2_apply_hdr(fn, blocks, h, bn, body_ks, sel, valtbl, idom, f60_m)
        elif al_truthy(is_join):
            sel = xa_air_uiv2_pick_join(bps, 0, h, bn, all_ks, blocks, al_len(blocks), valtbl, idom, frefs, inc_m, None)
            if (sel is None):
                return xa_air_uiv2_try_rpo(fn, tail(rpo), all_ks, blocks, preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos, f60_m, inc_m)
            else:
                return xa_air_uiv2_apply_hdr(fn, blocks, h, bn, None, sel, valtbl, idom, f60_m)
        else:
            return xa_air_uiv2_try_rpo(fn, tail(rpo), all_ks, blocks, preds_m, idom, be_m, valtbl, frefs, inst_tgts, only_pos, f60_m, inc_m)

# Filters selected parameter list `sel` to a single slot `only-pos` when non-negative.
# local
def xa_air_uiv2_filter_pos(sel, only_pos: int):
    if (only_pos < 0):
        return sel
    elif (sel is None):
        return None
    elif al_num_eq(nth(0, head(sel)), only_pos):
        return [head(sel)]
    else:
        return xa_air_uiv2_filter_pos(tail(sel), only_pos)

# Builds a slot-index set from selected parameter tuples `sel`.
# local
def xa_air_uiv2_sel_pos_set(sel, m):
    if (sel is None):
        return m
    else:
        return xa_air_uiv2_sel_pos_set(tail(sel), map_put(m, nth(0, head(sel)), True))

# Runs up to `rem` unboxing rounds across eligible loop headers and fixnum joins, accumulating `f60-m`.
# local
def xa_air_uiv2_rounds(fn, rem: int, only_pos: int, f60_m):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((rem <= 0) or
        (nb < 3) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return cons(fn, f60_m)
    else:
        blkidx = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks)):
            return cons(fn, f60_m)
        else:
            be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, {})
            frefs = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            inc_m = xa_air_sroa_inc_src(blocks, 0, nb, {})
            hit = xa_air_uiv2_try_rpo(fn, rpo, rpo, blocks, preds_m, idom, be_m, xa_air_fn_valtbl(fn), frefs, it, only_pos, f60_m, inc_m)
            if (hit is None):
                return cons(fn, f60_m)
            else:
                return xa_air_uiv2_rounds(head(hit), al_wrap((rem - 1)), only_pos, tail(hit))

# Generalized `-O2` `val (fix)` loop-header + fixnum-join unboxing returning `(new-fn . f60-seed)`.
def xa_air_opt_uiv2_fn_ex(fn):
    return xa_air_uiv2_rounds(fn, 10, -1, {})

# Unboxes a single `val (fix)` loop-header parameter slot `pos`, returning `(new-fn . f60-seed)`.
def xa_air_opt_uiv2_one_fn_ex(fn, pos: int, f60_m):
    return xa_air_uiv2_rounds(fn, 1, pos, f60_m)

