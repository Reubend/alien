# [Alien pure view (python) | 193 fns, 0 structs | 0 effectful]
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Key of AIR position `(bid, idx)`.
# local
def xav_a64_csp_pk(bid: int, idx: int) -> int:
    return al_wrap((al_wrap((al_wrap((bid + 1)) * 65536)) + al_wrap((idx + 1))))

# True when `call.clo` instruction `pi` (val-ty `vt`) takes the two-path lowering of xa-be-a64-emit-call-clo-ex: at
# most 8 arguments after the closure, at most one destination and only GPR arguments.
# local
def xav_a64_csp_clo_two_p(pi: list[Any], vt: dict[Any, Any]) -> bool:
    args = (tail(nth(2, pi)) if pairp(nth(2, pi)) else None)
    return (
        (
            xav_list_fold(
                (lambda ok, a: (
                    (
                        lambda ty:
                            al_bool((not al_truthy(member(ty, ["f64", "f32", "vec"]))))
                    )((al_map_get_or(vt, str(a), "val") if symbolp(a) else "val"))
                    if al_truthy(ok)
                    else None
                )),
                True,
                args
            )
            if (xav_list_len(nth(0, pi)) <= 1)
            else None
        )
        if (xav_list_len(args) <= 8)
        else None
    )

# Expected hot path of AIR instruction `pi`: "fast" for a two-path `call.clo`, else "main".
# local
def xav_a64_csp_hot_path(pi: Any, vt: dict[Any, Any]) -> str:
    if (pairp(pi) and al_equal(nth(1, pi), "call.clo") and al_truthy(xav_a64_csp_clo_two_p(pi, vt))):
        return "fast"
    else:
        return "main"

# Total number of AIR positions (instructions and terminators) of `af`.
# local
def xav_a64_csp_npos(af: list[Any]) -> int:
    return xav_list_fold((lambda acc, b: al_wrap((acc + al_wrap((al_len(al_at(b, 6)) + 1))))), 0, al_at(af, 1))

# Walk of A-CSP-0 over the imap entries `es` in order: `(values err S0 hot-map cold-map)`. The ranges are contiguous from
# the first start to `n` (hot, cold and duplicate ranges may interleave: a pass can place out-of-line code between hot
# blocks or copy a block's code elsewhere); each AIR position has one hot range on its lowering's hot path, each
# block's hot ranges come in instruction order from 0 to its terminator as one group among the hot ranges, each cold
# range has an owner with a hot range (or the prologue, `(-1 -1)`), at most one per owner, on `slow` exactly for a
# two-path `call.clo`, and any number of duplicate ranges may name a hot position (xav-a64-csp-dup-ent-err; `dg` maps
# `(bid . K)` to the next position of copy `K`). `cur` is
# `(bid . next-idx)` of the open hot block, `seen` the finished blocks; the duplicate ranges are kept in the cold map
# under xav-a64-csp-dup-key.
# local
def xav_a64_csp_imap_walk(es: list[Any], af: list[Any], n: int, cur: Any, seen: dict[Any, Any], s0: int, pe: int, hm: dict[Any, Any], cm: dict[Any, Any], k: int, dg: dict[Any, Any]) -> tuple[str | None, int, dict[Any, Any], dict[Any, Any]]:
    if (es is None):
        if (not al_num_eq(pe, n)):
            return ("imap ranges do not reach the end of the function", s0, hm, cm)
        elif (not al_num_eq(k, xav_a64_csp_npos(af))):
            return ("imap does not hold one hot range per AIR instruction", s0, hm, cm)
        elif (pairp(cur) and
            (not al_num_eq(tail(cur), al_wrap((al_len(al_at(al_at(al_at(af, 10), head(cur)), 6)) + 1))))):
            return (("imap block " + str(head(cur)) + " ends before its terminator"), s0, hm, cm)
        else:
            return xav_a64_csp_cold_owners_err(af, hm, cm, s0)
    else:
        e = head(es)
        path = xav_a64_csp_path(nth(2, e))
        cold = (al_equal(path, "slow") or al_equal(path, "rt-cold"))
        dup = al_equal(path, "dup")
        pro = al_equal(path, "pro")
        err = (("imap range out of order: " + str(e)) if (not ((nth(3, e) <= nth(4, e)) and (nth(4, e) <= n))) else (("imap ranges leave a gap or overlap at " + str(e)) if ((pe >= 0) and (not al_num_eq(nth(3, e), pe))) else (xav_a64_csp_cold_ent_err(af, e, cm) if al_truthy(cold) else (xav_a64_csp_dup_ent_err(af, e, dg) if al_truthy(dup) else ((
            None
            if (al_num_eq(nth(0, e), -1) and al_num_eq(nth(1, e), -1) and (nth(3, e) < nth(4, e)))
            else ("malformed imap prologue range: " + str(e))
        ) if al_truthy(pro) else xav_a64_csp_hot_ent_err(af, e, cur, seen))))))
        if (not (err is None)):
            return (err, s0, hm, cm)
        elif al_truthy(pro):
            return xav_a64_csp_imap_walk(tail(es), af, n, cur, seen, (nth(3, e) if (s0 < 0) else s0), nth(4, e), hm, map_put(cm, al_wrap((-1099511627776 - nth(3, e))), [nth(3, e), nth(4, e)]), k, dg)
        elif al_truthy(cold):
            return xav_a64_csp_imap_walk(tail(es), af, n, cur, seen, (nth(3, e) if (s0 < 0) else s0), nth(4, e), hm, (
                lambda ck:
                    map_put(cm, ck, [nth(3, e), nth(4, e), nth(2, e)])
            )((
                    al_wrap((-2199023255552 - nth(3, e)))
                    if (al_num_eq(nth(0, e), -1) and al_num_eq(nth(1, e), -1))
                    else xav_a64_csp_pk(nth(0, e), nth(1, e))
                )), k, dg)
        elif al_truthy(dup):
            return xav_a64_csp_imap_walk(tail(es), af, n, cur, seen, (nth(3, e) if (s0 < 0) else s0), nth(4, e), hm, (
                lambda dk:
                    map_put(cm, dk, cons([nth(3, e), nth(4, e), nth(1, nth(2, e))], al_map_get_or(cm, dk, None)))
            )(xav_a64_csp_dup_key(nth(0, e), nth(1, e))), k, map_put(dg, cons(nth(0, e), nth(1, nth(2, e))), al_wrap((nth(1, e) + 1))))
        else:
            newb = (al_bool((cur is None)) or al_bool((not al_num_eq(head(cur), nth(0, e)))))
            return xav_a64_csp_imap_walk(tail(es), af, n, cons(nth(0, e), al_wrap((nth(1, e) + 1))), (map_put(seen, head(cur), True) if (al_truthy(newb) and pairp(cur)) else seen), (nth(3, e) if (s0 < 0) else s0), nth(4, e), map_put(hm, xav_a64_csp_pk(nth(0, e), nth(1, e)), [nth(3, e), nth(4, e), nth(2, e)]), cm, al_wrap((k + 1)), dg)

# Cold-map key of the duplicate ranges `((s e K) ...)` of AIR position `(bid, idx)` (negative: no cold range key).
# local
def xav_a64_csp_dup_key(bid: int, idx: int) -> int:
    return al_wrap((-1 - xav_a64_csp_pk(bid, idx)))

# Diagnostic for the duplicate imap entry `e` = `(bid idx (dup K) s e)`, or nil: an AIR position on the lowering's
# `main` hot path (no two-path `call.clo`). A duplicate carries no call (xav-a64-csp-dup-call-err) and no def anchor
# (its owner path `dup` matches none), so its code only moves and computes words; the edges leaving it rename like its
# position's (xav-a64-csp-edge-ren).
# local
def xav_a64_csp_dup_ent_err(af: list[Any], e: list[Any], dg: dict[Any, Any]) -> str | None:
    pi = xav_a64_csp_air_ins(af, nth(0, e), nth(1, e))
    if (pi is None):
        return ("imap names no AIR instruction: " + str(e))
    elif (not al_equal(xav_a64_csp_hot_path(pi, al_at(af, 3)), "main")):
        return ("imap duplicate of a two-path instruction: " + str(e))
    else:
        return None

# Diagnostic for the hot imap entry `e` under the open block `cur` and the finished blocks `seen`, or nil.
# local
def xav_a64_csp_hot_ent_err(af: list[Any], e: list[Any], cur, seen: dict[Any, Any]) -> str | None:
    bid = nth(0, e)
    idx = nth(1, e)
    pi = xav_a64_csp_air_ins(af, bid, idx)
    newb = (al_bool((cur is None)) or al_bool((not al_num_eq(head(cur), bid))))
    if (pi is None):
        return ("imap names no AIR instruction: " + str(e))
    elif (not al_equal(xav_a64_csp_path(nth(2, e)), xav_a64_csp_hot_path(pi, al_at(af, 3)))):
        return ("imap hot path of " + str(e) + " is not the lowering path of " + nth(1, pi))
    elif (al_truthy(newb) and
        pairp(cur) and
        (not al_num_eq(tail(cur), al_wrap((al_len(al_at(al_at(al_at(af, 10), head(cur)), 6)) + 1))))):
        return ("imap block " + str(head(cur)) + " ends before its terminator")
    elif (al_truthy(newb) and (bid in seen)):
        return ("imap block " + str(bid) + " is not contiguous")
    elif (not al_num_eq(idx, (0 if al_truthy(newb) else tail(cur)))):
        return ("imap ranges of block " + str(bid) + " are not in AIR order at " + str(e))
    else:
        return None

# Diagnostic for the cold imap entry `e` (cold ranges so far `cm`), or nil: a non-empty range, at most one per owner, on
# the `slow` path exactly for a two-path `call.clo`.
# local
def xav_a64_csp_cold_ent_err(af: list[Any], e: list[Any], cm: dict[Any, Any]) -> str | None:
    pi = xav_a64_csp_air_ins(af, nth(0, e), nth(1, e))
    two = (
        (xav_a64_csp_clo_two_p(pi, al_at(af, 3)) if al_equal(nth(1, pi), "call.clo") else None)
        if pairp(pi)
        else None
    )
    if (not (nth(3, e) < nth(4, e))):
        return ("imap cold range is empty: " + str(e))
    elif ((not (al_num_eq(nth(0, e), -1) and al_num_eq(nth(1, e), -1))) and
        (xav_a64_csp_pk(nth(0, e), nth(1, e)) in cm)):
        return ("imap owner has two cold ranges: " + str(e))
    elif (not al_eq(al_equal(xav_a64_csp_path(nth(2, e)), "slow"), two)):
        return ("imap cold path of " + str(e) + " does not match its lowering")
    else:
        return None

# Final A-CSP-0 walk result: every cold range's owner has a hot range (or is the prologue).
# local
def xav_a64_csp_cold_owners_err(af: list[Any], hm: dict[Any, Any], cm: dict[Any, Any], s0: int) -> tuple[str | None, int, dict[Any, Any], dict[Any, Any]]:
    bad = al_map_fold((lambda acc, key, r: (
        acc
        if ((not (acc is None)) or (key < 0) or (key in hm) or al_num_eq(key, xav_a64_csp_pk(-1, -1)))
        else ("imap cold range has no owner: " + str(r))
    )), None, cm)
    return (bad, s0, hm, cm)

# Map `label -> defining index` of `v`.
# local
def xav_a64_csp_lbl_map(v: list[Any], i: int, n: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    elif al_eq(head(al_at(v, i)), sym("lbl")):
        return xav_a64_csp_lbl_map(v, al_wrap((i + 1)), n, map_put(m, xav_i1(al_at(v, i)), i))
    else:
        return xav_a64_csp_lbl_map(v, al_wrap((i + 1)), n, m)

# Diagnostic for a cold range `(s e)` of owner hot range `(hs he)`: its first instruction is a label targeted from the
# owner's hot range and from nowhere outside the two ranges, and it ends in `b` back into the owner's hot range (or a
# direct AIR successor block of its owner when jump-threading folded a trivial jump), or in a noreturn trap (`brk #0`),
# or (`falls-p`) falls through into a duplicate of code after its owner.
# True when v[j, e) contains only straight-line non-branching non-label ops (and calls only to noreturn traps).
# local
def xav_a64_csp_pure_trap_p(v: list[Any], j: int, e: int) -> bool:
    if (j >= e):
        return True
    else:
        ins = al_at(v, j)
        if (al_eq(head(ins), sym("lbl")) or
            al_eq(head(ins), sym("ret")) or
            al_eq(head(ins), sym("br")) or
            al_eq(head(ins), sym("blr")) or
            al_truthy(xav_a64_csp_br_p(ins))):
            return None
        elif (al_eq(head(ins), sym("bl")) and (not al_truthy(xav_a64_trap_lbl_p(xav_i1(ins))))):
            return None
        else:
            return xav_a64_csp_pure_trap_p(v, al_wrap((j + 1)), e)

# local
def xav_a64_csp_cold_shape_err(af: list[Any], v: list[Any], s: int, e: int, hs: int, he: int, lm: dict[Any, Any], falls_p: bool, ok: int, hm: dict[Any, Any]) -> str | None:
    l0 = al_at(v, s)
    lbl = (xav_i1(l0) if al_eq(head(l0), sym("lbl")) else None)
    last = al_at(v, al_wrap((e - 1)))
    tgt = xav_a64_csp_br_tgt(last)
    ti = (-1 if (tgt is None) else al_map_get_or(lm, tgt, -1))
    refs = xav_a64_csp_lbl_refs(v, 0, al_len(v), lbl, None)
    if (lbl is None):
        return ("@" + str(s) + ": cold range does not begin with a label")
    elif (not al_truthy(xav_list_fold(
        (lambda acc, j: (acc if al_truthy(acc) else (al_bool((j >= hs)) and al_bool((j < he))))),
        None,
        refs
    ))):
        return ("@" + str(s) + ": cold range is not entered from its owner's hot range")
    elif ((not (al_eq(head(last), sym("brk")) and
            (al_wrap((e - s)) <= 7) and
            al_truthy(xav_a64_csp_pure_trap_p(v, al_wrap((s + 1)), al_wrap((e - 1)))))) and
        (not al_truthy(xav_list_fold(
            (lambda ok2, j: (
                ((al_bool((j >= hs)) and al_bool((j < he))) or (al_bool((j >= s)) and al_bool((j < e))))
                if al_truthy(ok2)
                else None
            )),
            True,
            refs
        )))):
        return ("@" + str(s) + ": cold range is entered from outside its owner")
    elif al_eq(head(last), sym("brk")):
        return None
    elif (al_truthy(member(head(last), [sym("b"), sym("b-far")])) and (ti >= hs) and (ti < he)):
        return None
    elif (al_truthy(member(head(last), [sym("b"), sym("b-far")])) and
        (ti >= 0) and
        al_truthy(xav_a64_csp_cold_rejoin_succ_p(af, v, hm, ti, ok))):
        return None
    elif (al_truthy(falls_p) and (not al_truthy(xav_a64_csp_br_p(last)))):
        return None
    else:
        return ("@" + str(al_wrap((e - 1))) + ": cold range neither rejoins its owner's hot range nor ends in a noreturn trap")

# True when branch target index `ti` is at the start (ignoring leading labels) of a direct AIR successor block of the
# owner block encoded in `ok`.
# local
def xav_a64_csp_cold_rejoin_succ_p(af: list[Any], v: list[Any], hm: dict[Any, Any], ti: int, ok: int) -> bool:
    ob = al_wrap(((ok >> 16) - 1))
    if ((ob < 0) or (ob >= al_at(af, 6))):
        return None
    else:
        return xav_list_fold(
            (lambda hit, e: (
                True
                if al_truthy(hit)
                else (
                    lambda h:
                        (
                            (
                                (xav_a64_csp_nocode_p(v, nth(0, h), ti) if (ti <= nth(1, h)) else None)
                                if (ti >= nth(0, h))
                                else None
                            )
                            if pairp(h)
                            else None
                        )
                )(al_map_get_or(hm, xav_a64_csp_pk(head(e), 0), None))
            )),
            None,
            al_at(al_at(af, 7), ob)
        )

# Diagnostic for a prologue-owned cold range v[s, e) (stack-guard, fuel and shrink-wrap stub code), or nil: it holds
# no call other than a noreturn trap.
# local
def xav_a64_csp_stub_err(v: list[Any], s: int, e: int) -> str | None:
    if (s >= e):
        return None
    elif (al_truthy(member(head(al_at(v, s)), [sym("bl"), sym("blr")])) and
        (not (al_truthy(xav_a64_csp_noreturn_p(xav_i1(al_at(v, s)))) and
            (al_wrap((s + 1)) < e) and
            al_eq(head(al_at(v, al_wrap((s + 1)))), sym("brk"))))):
        return ("@" + str(s) + ": call in a prologue-owned cold range")
    else:
        return xav_a64_csp_stub_err(v, al_wrap((s + 1)), e)

# Indices of the branches of v[i, n) targeting `lbl`, on `acc`.
# local
def xav_a64_csp_lbl_refs(v: list[Any], i: int, n: int, lbl: Any, acc: list[Any]) -> list[Any]:
    if ((i >= n) or (lbl is None)):
        return acc
    elif al_equal(xav_a64_csp_br_tgt(al_at(v, i)), lbl):
        return xav_a64_csp_lbl_refs(v, al_wrap((i + 1)), n, lbl, cons(i, acc))
    else:
        return xav_a64_csp_lbl_refs(v, al_wrap((i + 1)), n, lbl, acc)

# Owner vector of `n` instructions: `(vec bid idx path cold-p)` for every index of a hot, cold or duplicate range, nil in
# the prologue region and a `(pro)` range.
# local
def xav_a64_csp_owners(es: list[Any], n: int) -> list[Any]:
    return xav_a64_csp_range_vec(reverse(
        xav_list_fold(
            (lambda a, e: cons(
                [
                    nth(3, e),
                    nth(4, e),
                    (
                        None
                        if al_equal(xav_a64_csp_path(nth(2, e)), "pro")
                        else [
                            nth(0, e),
                            nth(1, e),
                            xav_a64_csp_path(nth(2, e)),
                            member(xav_a64_csp_path(nth(2, e)), ["slow", "rt-cold"])
                        ]
                    )
                ],
                a
            )),
            None,
            es
        )
    ), n)

# `k` nils on `acc`.
# local
def xav_a64_csp_nils(k: int, acc: list[Any]) -> list[Any]:
    if (k <= 0):
        return acc
    else:
        return xav_a64_csp_nils(al_wrap((k - 1)), cons(None, acc))

# Vector of `n` entries holding `o` at every index of each `(s e o)` of the ascending disjoint ranges `rs`, nil
# elsewhere (built as one list, linear in `n`).
# local
def xav_a64_csp_range_vec(rs: list[Any], n: int) -> list[Any]:
    return vec(*(xav_a64_csp_range_list(reverse(rs), n, None)))

# Entries [0, p) of xav-a64-csp-range-vec for the descending ranges `rs`, onto `acc`.
# local
def xav_a64_csp_range_list(rs: list[Any], p: int, acc: list[Any]) -> list[Any]:
    if (rs is None):
        return xav_a64_csp_reps(al_wrap((p - 0)), None, acc)
    else:
        r = head(rs)
        s = nth(0, r)
        e = (nth(1, r) if (nth(1, r) < p) else p)
        return xav_a64_csp_range_list(tail(rs), (s if (s < p) else p), xav_a64_csp_reps(al_wrap((e - (s if (s < e) else e))), nth(2, r), xav_a64_csp_reps(al_wrap((p - e)), None, acc)))

# `k` copies of `x` on `acc`.
# local
def xav_a64_csp_reps(k: int, x, acc: list[Any]) -> list[Any]:
    if (k <= 0):
        return acc
    else:
        return xav_a64_csp_reps(al_wrap((k - 1)), x, cons(x, acc))

# A-CSP-0 imap check of entry ranges `es` against `af`: `(values err bind)` with
# `bind = (vec owners hot-map cold-map S0 H)` (S0 the body start, H the hot end).
# local
def xav_a64_csp_imap_check(es: list[Any], af: list[Any], v: list[Any]) -> tuple[str | None, Any]:
    n = al_len(v)
    e1, s0, hm, cm0 = xav_a64_csp_imap_walk(es, af, n, None, {}, -1, -1, {}, {}, 0, {})
    if (not (e1 is None)):
        return (e1, None)
    else:
        cm = al_map_fold((lambda m, k, r: (m if ((k < 0) and (k > -2199023255552)) else map_put(m, k, r))), {}, cm0)
        dm = al_map_fold((lambda m, k, r: (map_put(m, al_wrap((-1 - k)), r) if ((k < 0) and (k > -1099511627776)) else m)), {}, cm0)
        pm = xav_a64_csp_pro_map(v, 0, n, None, -1, -1)
        e5 = al_map_fold((lambda acc, k, r: (
            acc
            if ((not (acc is None)) or (k > -1099511627776) or (k <= -2199023255552))
            else xav_a64_csp_pro_rng_err(v, pm, nth(0, r), nth(1, r))
        )), None, cm0)
        ds = al_map_fold((lambda m, k, rs: xav_list_fold((lambda m2, r: map_put(m2, nth(0, r), k)), m, rs)), {}, dm)
        lm = xav_a64_csp_lbl_map(v, 0, n, {})
        e3 = al_map_fold((lambda acc, k, r: (acc if (not (acc is None)) else (xav_a64_csp_stub_err(v, nth(0, r), nth(1, r)) if ((k <= -2199023255552) or al_num_eq(k, xav_a64_csp_pk(-1, -1))) else (
            lambda hr:
                xav_a64_csp_cold_shape_err(af, v, nth(0, r), nth(1, r), nth(0, hr), nth(1, hr), lm, xav_a64_csp_dup_falls_p(af, ds, nth(1, r), k), k, hm)
        )(al_map_get_or(hm, k, [0, s0, "main"]))))), None, cm)
        e4 = al_map_fold((lambda acc, k, rs: (
            xav_list_fold(
                (lambda a, r: (a if (not (a is None)) else (xav_a64_csp_dup_call_err(v, nth(0, r), nth(1, r)) if al_truthy(xav_a64_csp_dup_call_err(v, nth(0, r), nth(1, r))) else xav_a64_csp_dup_shape_err(v, nth(0, r), nth(1, r), al_map_get_or(hm, k, None))))),
                None,
                rs
            )
            if (acc is None)
            else acc
        )), None, dm)
        if (not (e5 is None)):
            return (e5, None)
        elif (not (e3 is None)):
            return (e3, None)
        elif (not (e4 is None)):
            return (e4, None)
        elif al_truthy(al_map_fold((lambda acc, k, r: (
            acc
            if al_truthy(acc)
            else (al_equal(xav_a64_csp_path(nth(2, r)), "fast") and al_bool((not (k in cm))))
        )), None, hm)):
            return ("imap: a two-path call.clo has no slow cold range", None)
        else:
            return (None, [xav_a64_csp_owners(es, n), hm, cm, s0, n, dm])

# Diagnostic for a `(pro)` range v[s, e), or nil: code of no AIR owner (the frame push of a shrink-wrapped path into
# the body, glue a pass placed in a shrink-wrapped prefix) holding no call. It binds no def anchor and renames on no
# edge (its values are fresh words), while every token rule (stores, clobbers, frame words) still checks it.
# local
def xav_a64_csp_pro_rng_err(v: list[Any], pm: list[Any], s: int, e: int) -> str | None:
    if al_truthy(xav_a64_csp_pro_rng_ok_p(v, s, e)):
        return None
    else:
        return ("@" + str(s) + ": imap prologue range holds a call")

# True when v[j, e) holds no call.
# local
def xav_a64_csp_pro_rng_ok_p(v: list[Any], j: int, e: int) -> bool:
    if (j >= e):
        return True
    elif al_truthy(member(head(al_at(v, j)), [sym("bl"), sym("blr")])):
        return None
    else:
        return xav_a64_csp_pro_rng_ok_p(v, al_wrap((j + 1)), e)

# True when index `e` (the end of a cold range of owner key `ok`) starts a duplicate range (`ds`: start -> position key)
# of a later position of the owner's block or of a direct AIR successor block of the owner's block.
# local
def xav_a64_csp_dup_falls_p(af: list[Any], ds: dict[Any, Any], e: int, ok: int) -> bool:
    dk = al_map_get_or(ds, e, -1)
    if (dk < 0):
        return None
    else:
        ob = al_wrap(((ok >> 16) - 1))
        db = al_wrap(((dk >> 16) - 1))
        return (
            (al_bool(al_num_eq(db, ob)) and al_bool(((dk & 65535) > (ok & 65535)))) or
            (
                al_bool((ob >= 0)) and
                (al_bool((ob < al_at(af, 6))) and pairp(xav_a64_csp_alist(db, al_at(al_at(af, 7), ob))))
            )
        )

# Diagnostic for the duplicate range v[s, e) of a position with hot range `h` = `(hs he path)`, or nil: its
# instructions but labels, branches and register moves have, in order, the opcodes of the first ones of the hot range
# (a copy of the start of the position's code: registers may be renamed and moved, branches retargeted, inverted or
# added), and a duplicate holding a branch copies some computation (its edges are its position's).
# local
def xav_a64_csp_dup_shape_err(v: list[Any], s: int, e: int, h) -> str | None:
    d = reverse(xav_a64_csp_ops_of(v, s, e, None))
    m = (reverse(xav_a64_csp_ops_of(v, nth(0, h), nth(1, h), None)) if pairp(h) else None)
    if (pairp(h) and
        al_truthy(xav_a64_csp_prefix_p(d, m)) and
        (pairp(d) or (not al_truthy(xav_a64_csp_has_br_p(v, s, e))))):
        return None
    else:
        return ("@" + str(s) + ": duplicate range is no copy of its instruction's hot range")

# True when list `a` is a prefix of list `b` (`equal` elements).
# local
def xav_a64_csp_prefix_p(a: list[Any], b: list[Any]) -> bool:
    if (a is None):
        return True
    elif (b is None):
        return None
    elif al_equal(head(a), head(b)):
        return xav_a64_csp_prefix_p(tail(a), tail(b))
    else:
        return None

# True when v[s, e) holds a branch.
# local
def xav_a64_csp_has_br_p(v: list[Any], s: int, e: int) -> bool:
    if (s >= e):
        return None
    elif al_truthy(xav_a64_csp_br_p(al_at(v, s))):
        return True
    else:
        return xav_a64_csp_has_br_p(v, al_wrap((s + 1)), e)

# Opcodes of v[s, e) but labels, branches and register moves, in order (reversed on `acc`).
# local
def xav_a64_csp_ops_of(v: list[Any], s: int, e: int, acc: list[Any]) -> list[Any]:
    if (s >= e):
        return acc
    elif (al_truthy(member(head(al_at(v, s)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd"), sym("v-mov")])) or
        al_truthy(xav_a64_csp_br_p(al_at(v, s)))):
        return xav_a64_csp_ops_of(v, al_wrap((s + 1)), e, acc)
    else:
        return xav_a64_csp_ops_of(v, al_wrap((s + 1)), e, cons(head(al_at(v, s)), acc))

# Diagnostic for a call in the duplicate range v[s, e), or nil (a copy of a call would break the call bijection).
# local
def xav_a64_csp_dup_call_err(v: list[Any], s: int, e: int) -> str | None:
    if (s >= e):
        return None
    elif al_truthy(member(head(al_at(v, s)), [sym("bl"), sym("blr")])):
        return ("@" + str(s) + ": call in a duplicate range")
    else:
        return xav_a64_csp_dup_call_err(v, al_wrap((s + 1)), e)

# Index after the stage-slot scrub that follows `bl rt_b_error` at `k - 1`: `movz x16, #7`, X stores of x16 to frame
# words (single, pair, or the far-offset `sub x17, x29, #k` address and its store).
# local
def xav_a64_csp_scrub_end(v: list[Any], k: int, n: int) -> int:
    if (k >= n):
        return k
    else:
        ins = al_at(v, k)
        if al_equal(ins, [sym("movz"), 16, 7, 0]):
            return xav_a64_csp_scrub_end(v, al_wrap((k + 1)), n)
        elif (al_truthy(member(head(ins), [sym("stur-x"), sym("str-x")])) and
            al_equal(xav_i1(ins), 16) and
            al_equal(xav_i2(ins), 29)):
            return xav_a64_csp_scrub_end(v, al_wrap((k + 1)), n)
        elif (al_eq(head(ins), sym("stp-off")) and
            al_equal(xav_i1(ins), 16) and
            al_equal(xav_i2(ins), 16) and
            al_equal(xav_i3(ins), 29)):
            return xav_a64_csp_scrub_end(v, al_wrap((k + 1)), n)
        elif (al_truthy(member(head(ins), [sym("sub-i"), sym("sub-i12")])) and
            al_equal(xav_i1(ins), 17) and
            al_equal(xav_i2(ins), 29) and
            (al_wrap((k + 1)) < n) and
            al_truthy((
                lambda nx:
                    (
                        (al_equal(xav_i1(nx), 16) and al_equal(xav_i2(nx), 17))
                        if al_truthy(member(head(nx), [sym("stur-x"), sym("str-x")]))
                        else None
                    )
            )(al_at(v, al_wrap((k + 1)))))):
            return xav_a64_csp_scrub_end(v, al_wrap((k + 2)), n)
        else:
            return k

# True when the instructions after a `bl rt_b_error` at `k - 1` are the stage scrub and the exact forwarding epilogue
# of xa-be-a64-emit-mv-fwd-epilogue: `ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker forward
# `ldr x16, [x29]` / `str x16, [x28, #224]`, `L:` and straight-line code to `ret` (no call, trap, branch or label).
# local
def xav_a64_csp_fwd_p(v: list[Any], k: int, n: int) -> bool:
    j = xav_a64_csp_scrub_end(v, k, n)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xav_a64_csp_ret_ahead_p(v, al_wrap((j + 6)), n)
                                    if al_equal(al_at(v, al_wrap((j + 5))), [sym("lbl"), xav_i2(al_at(v, al_wrap((j + 2))))])
                                    else None
                                )
                                if al_equal(al_at(v, al_wrap((j + 4))), [sym("str-x"), 16, 28, 224])
                                else None
                            )
                            if al_equal(al_at(v, al_wrap((j + 3))), [sym("ldr-x"), 16, 29, 0])
                            else None
                        )
                        if al_equal(xav_i1(al_at(v, al_wrap((j + 2)))), "ne")
                        else None
                    )
                    if al_eq(head(al_at(v, al_wrap((j + 2)))), sym("bcond"))
                    else None
                )
                if al_equal(al_at(v, al_wrap((j + 1))), [sym("cmp-r"), 16, 29])
                else None
            )
            if al_equal(al_at(v, j), [sym("ldr-x"), 16, 28, 224])
            else None
        )
        if (al_wrap((j + 5)) < n)
        else None
    )

# True when v[i, ...) reaches `ret` through straight-line code with no call, trap, branch or label.
# local
def xav_a64_csp_ret_ahead_p(v: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_eq(head(al_at(v, i)), sym("ret")):
        return True
    elif al_truthy(xav_a64_csp_cut_p(al_at(v, i))):
        return None
    else:
        return xav_a64_csp_ret_ahead_p(v, al_wrap((i + 1)), n)

# Expected `(origin-text . sp)` of the call at `k`, re-derived from its machine shape.
def xav_a64_csp_origin(v: list[Any], k: int, n: int) -> Any:
    ins = al_at(v, k)
    tgt = xav_i1(ins)
    if al_eq(head(ins), sym("blr")):
        return cons("(icall)", 1)
    elif (al_truthy(xav_a64_csp_noreturn_p(tgt)) and
        (al_wrap((k + 1)) < n) and
        al_eq(head(al_at(v, al_wrap((k + 1)))), sym("brk"))):
        return cons("(rt trap)", 0)
    elif (al_equal(tgt, "rt_b_error") and al_truthy(xav_a64_csp_fwd_p(v, al_wrap((k + 1)), n))):
        return cons("(rt trap-user)", 0)
    elif al_equal(tgt, "rt_alloc"):
        return cons("(rt alloc)", 1)
    elif stringp(tgt):
        return cons(("(call \"" + tgt + "\")"), 1)
    else:
        return cons("(icall)", 1)

# Canonical text of a parsed origin form.
# local
def xav_a64_csp_origin_text(o: Any) -> str:
    h = xav_a64_csp_head(o)
    if (al_equal(h, "call") and al_num_eq(xav_list_len(o), 2) and stringp(nth(1, o))):
        return ("(call \"" + nth(1, o) + "\")")
    elif (al_equal(h, "rt") and al_num_eq(xav_list_len(o), 2)):
        return ("(rt " + xav_a64_csp_atom(nth(1, o)) + ")")
    elif (al_equal(h, "icall") and al_num_eq(xav_list_len(o), 1)):
        return "(icall)"
    else:
        return ("?" + str(o))

# Map `idx -> record` of call records, or a diagnostic for a duplicate index.
# local
def xav_a64_csp_calls_map(recs: Any, m: dict[Any, Any]) -> Any:
    if (recs is None):
        return m
    elif (nth(0, head(recs)) in m):
        return ("duplicate call record at " + str(nth(0, head(recs))))
    else:
        return xav_a64_csp_calls_map(tail(recs), map_put(m, nth(0, head(recs)), head(recs)))

# Diagnostic for the machine call `m` at `j` claimed as path `path` of AIR call `pi`, or nil: `call` / `call.u` is a
# `bl` to the callee's entry label, `call.rt` a `bl` to its runtime routine, `call.clo` `bl rt_call_clo` on its slow
# path and a `blr` or `bl rt_call_clo` on its hot path, `call.ext*` any `bl` / `blr`.
# local
def xav_a64_csp_air_tgt_err(prep: list[Any], pi: list[Any], m: list[Any], path: str, j: int) -> str | None:
    op = nth(1, pi)
    c = xav_a64_csp_callee(nth(2, pi))
    lbl = al_map_get_or(al_at(prep, 5), c, None)
    ok = ((
        al_eq(head(m), sym("bl")) and
        (
            stringp(xav_i1(m)) and
            (
                (al_bool((lbl is None)) or al_equal(xav_i1(m), lbl)) and
                al_bool((not al_truthy(xav_str_starts_with_p(xav_i1(m), "rt_"))))
            )
        )
    ) if al_truthy(member(op, ["call", "call.u"])) else ((al_eq(head(m), sym("bl")) and al_equal(xav_i1(m), c)) if al_equal(op, "call.rt") else ((
        (al_eq(head(m), sym("bl")) and al_equal(xav_i1(m), "rt_call_clo"))
        if al_equal(path, "slow")
        else (
            al_eq(head(m), sym("blr")) or
            (al_eq(head(m), sym("bl")) and al_equal(xav_i1(m), "rt_call_clo"))
        )
    ) if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")) else (True if al_truthy(member(op, ["call.ext", "call.ext.raw"])) else None))))
    if al_truthy(ok):
        return None
    else:
        return ("@" + str(j) + ": " + str(head(m)) + " " + str(xav_i1(m)) + " is not the " + path + " call of AIR " + op + " " + c)

# Diagnostic for an `(air BLK IDX PATH)` record `rec` of the call at `j` (owner vector `ov`), or nil.
# local
def xav_a64_csp_air_rec_err(prep: list[Any], af: Any, v: list[Any], j: int, rec: list[Any], ov: list[Any]) -> str | None:
    o = nth(1, rec)
    ok_shape = (
        (
            (
                al_bool((not al_equal(xav_a64_csp_path(nth(3, o)), "")))
                if al_truthy(fixnump(nth(2, o)))
                else None
            )
            if al_truthy(fixnump(nth(1, o)))
            else None
        )
        if al_num_eq(xav_list_len(o), 4)
        else None
    )
    path = (xav_a64_csp_path(nth(3, o)) if al_truthy(ok_shape) else "")
    pi = (xav_a64_csp_air_ins(af, nth(1, o), nth(2, o)) if (al_truthy(ok_shape) and vecp(af)) else None)
    ow = al_at(ov, j)
    if (not vecp(af)):
        return ("@" + str(j) + ": (air ...) call origin in a dump without AIR-L")
    elif (not al_truthy(ok_shape)):
        return ("@" + str(j) + ": malformed (air BLK IDX PATH) origin")
    elif (pi is None):
        return ("@" + str(j) + ": call origin names no AIR instruction")
    elif (not al_truthy(xav_a64_csp_call_op_p(nth(1, pi)))):
        return ("@" + str(j) + ": call origin names AIR " + nth(1, pi) + ", which is no call")
    elif ((not al_eq(ow, sym("any"))) and
        (not (vecp(ow) and
            al_num_eq(al_at(ow, 0), nth(1, o)) and
            al_num_eq(al_at(ow, 1), nth(2, o)) and
            al_equal(al_at(ow, 2), path)))):
        return ("@" + str(j) + ": call lies outside the " + path + " range of its AIR call")
    elif (not (xav_a64_csp_air_tgt_err(prep, pi, al_at(v, j), path, j) is None)):
        return xav_a64_csp_air_tgt_err(prep, pi, al_at(v, j), path, j)
    elif (not al_num_eq(nth(2, rec), xav_a64_csp_air_sp(prep, pi))):
        return ("@" + str(j) + ": recorded safepoint bit " + str(nth(2, rec)) + " differs from the recomputed " + str(xav_a64_csp_air_sp(prep, pi)))
    else:
        return None

# True when `v[j+1, min(j+8, n))` holds `(bl "rt_tail_guard_chk")` (the slow path of a guarded `tailcall.clo`).
# local
def xav_a64_csp_tail_guard_chk_p(v: list[Any], j: int, n: int, k: int) -> bool:
    if ((j >= n) or (k <= 0)):
        return None
    elif (al_eq(head(al_at(v, j)), sym("bl")) and al_equal(xav_i1(al_at(v, j)), "rt_tail_guard_chk")):
        return True
    else:
        return xav_a64_csp_tail_guard_chk_p(v, al_wrap((j + 1)), n, al_wrap((k - 1)))

# Diagnostic for a backend-origin record `rec` of the call at `j`, or nil: its origin and safepoint bit are the ones
# its machine shape re-derives; with AIR-L, `(rt trap-user)` belongs to the hot range of a `trap user` terminator and
# the machine call of an AIR call may not carry a backend origin.
# local
def xav_a64_csp_rt_rec_err(prep: list[Any], af: Any, v: list[Any], j: int, n: int, rec: list[Any], ov: list[Any]) -> str | None:
    exp = xav_a64_csp_origin(v, j, n)
    txt = xav_a64_csp_origin_text(nth(1, rec))
    ow = (al_at(ov, j) if vecp(af) else None)
    pi = (xav_a64_csp_air_ins(af, al_at(ow, 0), al_at(ow, 1)) if vecp(ow) else None)
    op = (nth(1, pi) if pairp(pi) else "")
    if (not al_equal(txt, head(exp))):
        return ("@" + str(j) + ": call origin " + txt + " does not match its machine shape " + head(exp))
    elif (not al_num_eq(nth(2, rec), tail(exp))):
        return ("@" + str(j) + ": recorded safepoint bit " + str(nth(2, rec)) + " differs from the recomputed " + str(tail(exp)))
    elif (not vecp(af)):
        return None
    elif (al_equal(txt, "(rt trap-user)") and
        vecp(ow) and
        (not (al_equal(op, "trap") and
            al_equal(xav_a64_csp_callee(nth(2, pi)), "user") and
            (not al_truthy(al_at(ow, 3)))))):
        return ("@" + str(j) + ": (rt trap-user) call outside the hot range of a trap user terminator")
    elif (pairp(pi) and
        al_truthy(xav_a64_csp_call_op_p(op)) and
        (xav_a64_csp_air_tgt_err(prep, pi, al_at(v, j), al_at(ow, 2), j) is None) and
        (not (al_equal(txt, "(call \"rt_call_clo\")") and
            al_truthy(xav_a64_csp_tail_guard_chk_p(v, al_wrap((j + 1)), n, 8))))):
        return ("@" + str(j) + ": the machine call of AIR " + op + " carries the backend origin " + txt)
    elif (al_truthy(xav_str_starts_with_p(txt, "(call ")) and
        (not al_truthy(xav_str_starts_with_p(txt, "(call \"rt_"))) and
        vecp(ow)):
        return ("@" + str(j) + ": direct call " + txt + " has no AIR origin")
    else:
        return None

# A-CSP-1 over v[i, n): every `bl`/`blr` has its record (AIR or backend origin checked) and no record names any other
# instruction; returns `(values err bound)` with `bound` mapping an AIR position key to its `(j . path)` calls.
# local
def xav_a64_csp_calls_loop(prep: list[Any], af: Any, v: list[Any], i: int, n: int, cm: dict[Any, Any], ov: list[Any], k: int, bound: dict[Any, Any]) -> tuple[str | None, dict[Any, Any]]:
    if (i >= n):
        return ((None if al_num_eq(k, al_len(cm)) else "call record names an instruction that is no bl or blr"), bound)
    else:
        op = head(al_at(v, i))
        if (not (al_eq(op, sym("bl")) or al_eq(op, sym("blr")))):
            return xav_a64_csp_calls_loop(prep, af, v, al_wrap((i + 1)), n, cm, ov, k, bound)
        else:
            rec = al_map_get_or(cm, i, None)
            air_p = (pairp(rec) and al_equal(xav_a64_csp_head(nth(1, rec)), "air"))
            err = (("@" + str(i) + ": " + str(op) + " has no call record (expected " + head(xav_a64_csp_origin(v, i, n)) + ")") if (rec is None) else (xav_a64_csp_air_rec_err(prep, af, v, i, rec, ov) if al_truthy(air_p) else xav_a64_csp_rt_rec_err(prep, af, v, i, n, rec, ov)))
            key = (xav_a64_csp_pk(nth(1, nth(1, rec)), nth(2, nth(1, rec))) if al_truthy(air_p) else 0)
            path = (xav_a64_csp_path(nth(3, nth(1, rec))) if al_truthy(air_p) else "")
            prev = al_map_get_or(bound, key, None)
            if (not (err is None)):
                return (err, bound)
            elif (al_truthy(air_p) and pairp(xav_a64_csp_alist_v(path, prev))):
                return (("@" + str(i) + ": second " + path + " call record of one AIR call"), bound)
            else:
                return xav_a64_csp_calls_loop(prep, af, v, al_wrap((i + 1)), n, cm, ov, al_wrap((k + 1)), (map_put(bound, key, cons(cons(i, path), prev)) if al_truthy(air_p) else bound))

# Entry of `(j . path)` list `xs` whose path is `p`, or nil.
# local
def xav_a64_csp_alist_v(p: str, xs: Any) -> Any:
    if (xs is None):
        return None
    elif al_equal(tail(head(xs)), p):
        return head(xs)
    else:
        return xav_a64_csp_alist_v(p, tail(xs))

# End of block `bi`'s terminator hot range (its last position `ni`), or `dflt`.
# local
def xav_a64_csp_blk_end(hm: dict[Any, Any], bi: int, ni: int, dflt: int) -> int:
    h = al_map_get_or(hm, xav_a64_csp_pk(bi, ni), None)
    if pairp(h):
        return nth(1, h)
    else:
        return dflt

# True when the hot range `(s e)` holds a sibling tail call (`b` / `b-far` to a function label).
# local
def xav_a64_csp_tail_in_p(v: list[Any], s: int, e: int) -> bool:
    if (s >= e):
        return None
    elif (al_truthy(member(head(al_at(v, s)), [sym("b"), sym("b-far")])) and
        stringp(xav_i1(al_at(v, s))) and
        (not al_truthy(xav_str_starts_with_p(xav_i1(al_at(v, s)), ".L")))):
        return True
    else:
        return xav_a64_csp_tail_in_p(v, al_wrap((s + 1)), e)

# Bijection rest of A-CSP-1: every eligible AIR call with a non-empty hot range has its machine call on every path its
# lowering requires (a sibling tail call excused), from block `bi`.
# local
def xav_a64_csp_missing_calls(prep: list[Any], af: list[Any], v: list[Any], hm: dict[Any, Any], cm_cold: dict[Any, Any], bound: dict[Any, Any], bi: int) -> str | None:
    if (bi >= al_at(af, 6)):
        return None
    else:
        b = al_at(al_at(af, 10), bi)
        err = xav_a64_csp_missing_blk(prep, af, v, hm, cm_cold, bound, bi, al_at(b, 6), 0)
        if (not (err is None)):
            return err
        else:
            return xav_a64_csp_missing_calls(prep, af, v, hm, cm_cold, bound, al_wrap((bi + 1)))

# xav-a64-csp-missing-calls over the instructions iv[i, ...) of block `bi`.
# local
def xav_a64_csp_missing_blk(prep: list[Any], af: list[Any], v: list[Any], hm: dict[Any, Any], cm_cold: dict[Any, Any], bound: dict[Any, Any], bi: int, iv: list[Any], i: int) -> str | None:
    if (i >= al_len(iv)):
        return None
    else:
        pi = al_at(iv, i)
        key = xav_a64_csp_pk(bi, i)
        hr = al_map_get_or(hm, key, None)
        bs = al_map_get_or(bound, key, None)
        hp = xav_a64_csp_hot_path(pi, al_at(af, 3))
        miss = (None if (not al_truthy(xav_a64_csp_eligible_p(prep, af, bi, i))) else (None if ((hr is None) or (nth(0, hr) >= nth(1, hr))) else (hp if ((xav_a64_csp_alist_v(hp, bs) is None) and
            (not al_truthy(xav_a64_csp_tail_in_p(v, nth(0, hr), xav_a64_csp_blk_end(hm, bi, al_len(iv), nth(1, hr)))))) else ("slow" if (al_equal(hp, "fast") and (xav_a64_csp_alist_v("slow", bs) is None)) else None))))
        if (miss is None):
            return xav_a64_csp_missing_blk(prep, af, v, hm, cm_cold, bound, bi, iv, al_wrap((i + 1)))
        else:
            return ("AIR " + nth(1, pi) + " at (" + str(bi) + " " + str(i) + ") has no " + miss + " call record")

# True when `x` is a proven tag-000 word (`tag0`, `(f0 . ns)`, fixnum constant with low 3 bits clear, `csel` of two
# tag-000 words, or a value token whose names all map to `tag0` in `gcs`).
# local
def xav_a64_csp_tag0_p(x, gcs: dict[Any, Any]) -> bool:
    if al_eq(x, sym("tag0")):
        return True
    elif (not pairp(x)):
        return None
    elif al_eq(head(x), sym("f0")):
        return True
    elif al_eq(head(x), sym("k")):
        return al_bool(al_num_eq((tail(x) & 7), 0))
    elif al_eq(head(x), sym("csel")):
        return (xav_a64_csp_tag0_p(nth(2, x), gcs) if al_truthy(xav_a64_csp_tag0_p(nth(1, x), gcs)) else None)
    elif al_truthy(member(head(x), [sym("v"), sym("w")])):
        ns = xav_a64_csp_tnames(x)
        return (
            (
                xav_list_fold(
                    (lambda acc, nm: (
                        al_bool((not al_truthy(member(al_map_get_or(gcs, nm, None), [True, sym("b1")]))))
                        if al_truthy(acc)
                        else None
                    )),
                    True,
                    ns
                )
                if al_truthy(xav_list_fold(
                    (lambda acc, nm: (acc if al_truthy(acc) else al_eq(al_map_get_or(gcs, nm, None), sym("tag0")))),
                    None,
                    ns
                ))
                else None
            )
            if pairp(ns)
            else None
        )
    else:
        return None

# Step pure tag-000-preserving bitwise/multiply-add ops (`orr-r`, `eor-r`, `and-r`, `madd`, `msub`, `neg-r`, `lslv`)
# into `tag0` when operands mathematically guarantee low 3 bits == 000 and none holds a pointer-bearing token, else nil.
# local
def xav_a64_csp_step_tag0(st: list[Any], ins: list[Any], d: Any, vt, gcs: dict[Any, Any]) -> Any:
    op = head(ins)
    a = xav_a64_csp_gtok(st, xav_i2(ins), None)
    b = (cons(sym("k"), 0) if al_eq(op, sym("neg-r")) else xav_a64_csp_gtok(st, xav_i3(ins), None))
    if (al_truthy(xav_a64_csp_frame_tok_p(a)) or
        al_truthy(xav_a64_csp_frame_tok_p(b)) or
        al_truthy(xav_a64_csp_tc_tok_p(a)) or
        al_truthy(xav_a64_csp_tc_tok_p(b)) or
        al_truthy(xav_a64_csp_ptr_src_p(a, vt, gcs)) or
        al_truthy(xav_a64_csp_ptr_src_p(b, vt, gcs))):
        return None
    elif al_truthy(member(op, [sym("orr-r"), sym("eor-r")])):
        if (al_truthy(xav_a64_csp_tag0_p(a, gcs)) and al_truthy(xav_a64_csp_tag0_p(b, gcs))):
            return xav_a64_csp_gset(st, d, sym("tag0"))
        else:
            return None
    elif al_eq(op, sym("and-r")):
        if (al_truthy(xav_a64_csp_tag0_p(a, gcs)) or al_truthy(xav_a64_csp_tag0_p(b, gcs))):
            return xav_a64_csp_gset(st, d, sym("tag0"))
        else:
            return None
    elif al_truthy(member(op, [sym("neg-r"), sym("lslv")])):
        if al_truthy(xav_a64_csp_tag0_p(a, gcs)):
            return xav_a64_csp_gset(st, d, sym("tag0"))
        else:
            return None
    elif al_truthy(member(op, [sym("madd"), sym("msub")])):
        c = xav_a64_csp_gtok(st, xav_i4(ins), None)
        if ((not al_truthy(xav_a64_csp_frame_tok_p(c))) and
            (not al_truthy(xav_a64_csp_tc_tok_p(c))) and
            (not al_truthy(xav_a64_csp_ptr_src_p(c, vt, gcs))) and
            al_truthy(xav_a64_csp_tag0_p(c, gcs)) and
            (al_truthy(xav_a64_csp_tag0_p(a, gcs)) or al_truthy(xav_a64_csp_tag0_p(b, gcs)))):
            return xav_a64_csp_gset(st, d, sym("tag0"))
        else:
            return None
    else:
        return None

# Propagate edge-renamed SSA names from `dst` back to `src` when predecessor block `p` ends with `(mov-rr dst src)`
# (right before fallthrough or branch): both registers hold the exact same machine word on exit from `p`.
# local
def xav_a64_csp_edge_mov_sync(st: list[Any], v: list[Any], cfg: list[Any], p: int) -> list[Any]:
    ps = al_at(al_at(cfg, 0), p)
    pe = al_at(al_at(cfg, 1), p)
    k = (
        al_wrap((pe - 2))
        if ((pe > ps) and al_truthy(xav_a64_csp_br_p(al_at(v, al_wrap((pe - 1))))))
        else al_wrap((pe - 1))
    )
    ins = (al_at(v, k) if (k >= ps) else None)
    if (pairp(ins) and
        al_eq(head(ins), sym("mov-rr")) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_truthy(fixnump(xav_i2(ins)))):
        dst = xav_i1(ins)
        src = xav_i2(ins)
        if ((dst >= 0) and (dst < 31) and (src >= 0) and (src < 31) and (not al_num_eq(dst, src))):
            dt = al_at(st, dst)
            srct = al_at(st, src)
            if (pairp(xav_a64_csp_tnames(dt)) and
                (not (al_truthy(xav_a64_csp_frame_tok_p(srct)) or
                    al_eq(srct, sym("clob")) or
                    al_eq(srct, sym("stale"))))):
                return map_put(st, src, xav_list_fold((lambda t1, nm: xav_a64_csp_tok_add(t1, nm)), srct, xav_a64_csp_tnames(dt)))
            else:
                return st
        else:
            return st
    else:
        return st

# Refine GPR `r` in `st` to a proven tag-000 word: named tokens upgrade losslessly to `(f0 . ns)` across every GPR
# and stack slot holding the exact same token, unnamed non-frame non-clob/stale tokens become `tag0`.
# local
def xav_a64_csp_refine_tag0(st: list[Any], r: int, gcs: dict[Any, Any]) -> list[Any]:
    if ((r < 0) or (r >= 31)):
        return st
    else:
        cur = al_at(st, r)
        if (al_truthy(xav_a64_csp_frame_tok_p(cur)) or al_eq(cur, sym("clob")) or al_eq(cur, sym("stale"))):
            return st
        elif pairp(xav_a64_csp_tnames(cur)):
            nw = cons(sym("f0"), tail(cur))
            s1 = xav_a64_csp_st_map_regs(st, 0, (lambda x: (nw if al_equal(x, cur) else x)))
            sm = al_at(s1, 64)
            sm1 = al_map_fold((lambda m, k, v: (map_put(m, k, nw) if al_equal(v, cur) else m)), sm, sm)
            return map_put(s1, 64, sm1)
        elif al_truthy(xav_a64_csp_tag0_p(cur, gcs)):
            return st
        else:
            return map_put(st, r, sym("tag0"))

# True when none of the SSA names in `cur` are live-in to AIR block `bid` (checked via `ax` slot 10 `li` and slot 3 `eqv`).
# local
def xav_a64_csp_tok_dead_at_p(cur, ax: list[Any], bid: int) -> bool:
    li = al_at(ax, 10)
    eqv = al_at(ax, 3)
    ns = xav_a64_csp_tnames(cur)
    if (ns is None):
        return True
    elif ((li is None) or (bid < 0) or (bid >= al_len(li))):
        return None
    else:
        lv = al_at(li, bid)
        return al_bool((not al_truthy(al_map_fold((lambda hit, nm, _v: (hit if al_truthy(hit) else al_bool((not (member(xav_a64_csp_root(eqv, nm, 16), ns) is None))))), None, lv))))

# Add in-block post-call availability watches for block `bid` instructions `iv[p, ni)` after call at `(j, idx)`:
# for every operand whose canonical root `rt` is in `want`, watch `rt` at `xav-a64-csp-use-point`.
# local
def xav_a64_csp_blk_watches(iv: list[Any], p: int, ni: int, hm: dict[Any, Any], bid: int, idx: int, j: int, al: dict[Any, Any], want: dict[Any, Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (p >= ni):
        return m
    else:
        hr = al_map_get_or(hm, xav_a64_csp_pk(bid, p), None)
        wp = (xav_a64_csp_use_point(hm, bid, p, idx, j, nth(0, hr)) if pairp(hr) else -1)
        m1 = (
            xav_list_fold(
                (lambda m2, nm: (
                    lambda rt:
                        (map_put(m2, wp, cons([sym("avail"), rt], al_map_get_or(m2, wp, None))) if (rt in want) else m2)
                )(xav_a64_csp_root(al, nm, 16))),
                m,
                xav_a64_csp_uses(al_at(iv, p), None)
            )
            if (pairp(hr) and (wp > j))
            else m
        )
        return xav_a64_csp_blk_watches(iv, al_wrap((p + 1)), ni, hm, bid, idx, j, al, want, m1)

# Slot of a parameter location name: register `0..63` via xav-a64-csp-loc-slot, or GC frame slot `"g-OFF"` (`OFF >= 16`,
# 8-byte aligned) returning `-OFF`, else `-1`.
# local
def xav_a64_csp_param_loc_slot(s: str) -> int:
    r = xav_a64_csp_loc_slot(s)
    if (r >= 0):
        return r
    elif ((al_len(s) >= 4) and al_equal(al_sub(s, 0, 2), "g-")):
        ds = al_sub(s, 2, al_len(s))
        if al_truthy(xav_a64_csp_digits_p(ds, 0)):
            off = al_int(ds)
            if ((off >= 16) and al_num_eq((off & 7), 0)):
                return al_wrap((0 - off))
            else:
                return -1
        else:
            return -1
    else:
        return -1

# True when `ins` is a closure-env capture load `(ldur-x 16 base off)` from the entry closure pointer `(e . 9)` at a
# valid GC-traced closure-env slot offset (`off >= 36` and `(off - 36) % 8 == 0`).
# local
def xav_a64_csp_clo_env_load_p(st: list[Any], ins: list[Any]) -> bool:
    return (
        (
            (
                (
                    (
                        al_bool((xav_i3(ins) >= 36)) and
                        (
                            al_bool(al_num_eq((al_wrap((xav_i3(ins) - 36)) & 7), 0)) and
                            al_equal(xav_a64_csp_gtok(st, xav_i2(ins), None), cons(sym("e"), 9))
                        )
                    )
                    if al_truthy(fixnump(xav_i3(ins)))
                    else None
                )
                if al_truthy(fixnump(xav_i2(ins)))
                else None
            )
            if al_equal(xav_i1(ins), 16)
            else None
        )
        if al_eq(head(ins), sym("ldur-x"))
        else None
    )

# True when runtime helper `sym` is in the exact allowlist of routines whose declared return type in `src/xa_air_rt*.aln`
# is `(val)` in `x0` (excludes raw `i64`/`f64`/`ptr`/`void` helpers such as `rt_b_i64_bit_raw`, `rt_b_f64_vec_sum_u`,
# `rt_b_f64_vec_dot_u`, `rt_b_error`, and `rt_alloc`).
# local
def xav_a64_csp_rt_val_ret_p(sym_2) -> bool:
    return (
        stringp(sym_2) and
        al_bool((not (member(
            sym_2,
            [
                "rt_add2",
                "rt_alloc_clo",
                "rt_b_add",
                "rt_b_adler32_combine",
                "rt_b_adler32_update",
                "rt_b_append",
                "rt_b_append_file",
                "rt_b_apply",
                "rt_b_assoc",
                "rt_b_at",
                "rt_b_bits_to_f64",
                "rt_b_bytes_aes128_cbc_mac",
                "rt_b_bytes_aes128_ctr32be",
                "rt_b_bytes_aes128_ecb_block",
                "rt_b_bytes_aes128_ecb_decrypt_block",
                "rt_b_bytes_aes128_gcm_open",
                "rt_b_bytes_aes128_gcm_seal",
                "rt_b_bytes_aes256_ecb_block",
                "rt_b_bytes_aes256_ecb_decrypt_block",
                "rt_b_bytes_aes256_gcm_open",
                "rt_b_bytes_aes256_gcm_seal",
                "rt_b_bytes_ascii_downcase",
                "rt_b_bytes_ascii_upcase",
                "rt_b_bytes_byte",
                "rt_b_bytes_chacha20_poly1305_open",
                "rt_b_bytes_chacha20_poly1305_seal",
                "rt_b_bytes_concat",
                "rt_b_bytes_crc32c",
                "rt_b_bytes_f32_at",
                "rt_b_bytes_f64_at",
                "rt_b_bytes_f64be_at",
                "rt_b_bytes_find_byte",
                "rt_b_bytes_find_byte_in",
                "rt_b_bytes_find_html_special",
                "rt_b_bytes_find_json_special",
                "rt_b_bytes_find_non_ascii",
                "rt_b_bytes_from_tvec",
                "rt_b_bytes_i64_at",
                "rt_b_bytes_keccak_absorb",
                "rt_b_bytes_keccak_f1600",
                "rt_b_bytes_keccak_f1600_4x",
                "rt_b_bytes_keccak_sponge",
                "rt_b_bytes_keccak_xof4x",
                "rt_b_bytes_patch_u32",
                "rt_b_bytes_scan_atom",
                "rt_b_bytes_sha256_from_midstate",
                "rt_b_bytes_sha256_midstate",
                "rt_b_bytes_sha256_slice",
                "rt_b_bytes_sha384",
                "rt_b_bytes_sha512",
                "rt_b_bytes_skip_json_ws",
                "rt_b_bytes_skip_ws",
                "rt_b_bytes_to_f32_vec",
                "rt_b_bytes_to_f64_vec",
                "rt_b_bytes_to_i32_vec",
                "rt_b_bytes_to_i64_vec",
                "rt_b_bytes_u16_at",
                "rt_b_bytes_u16be_at",
                "rt_b_bytes_u32",
                "rt_b_bytes_u32_at",
                "rt_b_bytes_u32be_at",
                "rt_b_bytes_u56_at",
                "rt_b_bytes_u64",
                "rt_b_bytes_u64_at",
                "rt_b_bytes_write_file",
                "rt_b_bytes_xxh32",
                "rt_b_bytes_xxh64",
                "rt_b_bytes_xxh64_low",
                "rt_b_caar",
                "rt_b_cadr",
                "rt_b_car",
                "rt_b_cdar",
                "rt_b_cddr",
                "rt_b_cdr",
                "rt_b_char_code",
                "rt_b_char_code_at",
                "rt_b_cli_args",
                "rt_b_cons",
                "rt_b_crc32_ieee_str",
                "rt_b_crc32_ieee_u8_vec",
                "rt_b_crc32c_str",
                "rt_b_crc32c_u8_vec",
                "rt_b_elt",
                "rt_b_eq",
                "rt_b_equal",
                "rt_b_f32_beam_search",
                "rt_b_f32_beam_step",
                "rt_b_f32_vec_add",
                "rt_b_f32_vec_dot",
                "rt_b_f32_vec_dot_at",
                "rt_b_f32_vec_dot_batch",
                "rt_b_f32_vec_dot_rows",
                "rt_b_f32_vec_from_list",
                "rt_b_f32_vec_len",
                "rt_b_f32_vec_make",
                "rt_b_f32_vec_ref",
                "rt_b_f32_vec_rng_select",
                "rt_b_f32_vec_scale",
                "rt_b_f32_vec_set",
                "rt_b_f32_vec_sum",
                "rt_b_f32_vecp",
                "rt_b_f64",
                "rt_b_f64_i64",
                "rt_b_f64_add",
                "rt_b_f64_beam_merge",
                "rt_b_f64_beam_pop",
                "rt_b_f64_beam_reset",
                "rt_b_f64_beam_sort",
                "rt_b_f64_div",
                "rt_b_f64_eq",
                "rt_b_f64_gt",
                "rt_b_f64_lt",
                "rt_b_f64_mul",
                "rt_b_f64_sqrt",
                "rt_b_f64_floor",
                "rt_b_f64_ceil",
                "rt_b_f64_trunc",
                "rt_b_f64_sub",
                "rt_b_f64_to_bits",
                "rt_b_f64_to_int",
                "rt_b_f64_to_str",
                "rt_b_f64_vec_add",
                "rt_b_f64_vec_axpy",
                "rt_b_f64_vec_axpy_u",
                "rt_b_f64_vec_dot",
                "rt_b_f64_vec_dot_sel",
                "rt_b_f64_vec_filter_sel",
                "rt_b_f64_vec_from_list",
                "rt_b_f64_vec_len",
                "rt_b_f64_vec_make",
                "rt_b_f64_vec_mask_dot",
                "rt_b_f64_vec_mask_filter",
                "rt_b_f64_vec_mul",
                "rt_b_f64_vec_mul_add1",
                "rt_b_f64_vec_ref",
                "rt_b_f64_vec_scale",
                "rt_b_f64_vec_scale_u",
                "rt_b_f64_vec_scatter_add",
                "rt_b_f64_vec_scatter_add2",
                "rt_b_f64_vec_set",
                "rt_b_f64_vec_sum",
                "rt_b_f64_vecp",
                "rt_b_f64p",
                "rt_b_fd_close",
                "rt_b_fd_fallocate",
                "rt_b_fd_fallocate_keep_size",
                "rt_b_fd_fdatasync",
                "rt_b_fd_flock",
                "rt_b_fd_fsync_dir",
                "rt_b_fd_ftruncate",
                "rt_b_fd_mmap_len",
                "rt_b_fd_mmap_read_f32_vec",
                "rt_b_fd_mmap_read_f64_vec",
                "rt_b_fd_mmap_read_i32_vec",
                "rt_b_fd_mmap_read_i64",
                "rt_b_fd_mmap_read_i64_vec",
                "rt_b_fd_mmap_read_u8",
                "rt_b_fd_mmap_ro",
                "rt_b_fd_munmap",
                "rt_b_fd_open",
                "rt_b_fd_pread",
                "rt_b_fd_pread_u8",
                "rt_b_fd_pwrite",
                "rt_b_fd_pwrite_u8",
                "rt_b_fd_size",
                "rt_b_fd_write_append",
                "rt_b_force",
                "rt_b_format_program",
                "rt_b_format_sexp",
                "rt_b_funcall",
                "rt_b_functionp",
                "rt_b_future",
                "rt_b_futurep",
                "rt_b_fx_add",
                "rt_b_fx_div",
                "rt_b_fx_eq",
                "rt_b_fx_ge",
                "rt_b_fx_gt",
                "rt_b_fx_le",
                "rt_b_fx_lt",
                "rt_b_fx_mod",
                "rt_b_fx_mul",
                "rt_b_fx_sub",
                "rt_b_fx_sub_v",
                "rt_b_fxand",
                "rt_b_fxmulhi",
                "rt_b_fxor",
                "rt_b_fxshl",
                "rt_b_fxshr",
                "rt_b_fxxor",
                "rt_b_ge",
                "rt_b_gt",
                "rt_b_hmac_sha256",
                "rt_b_i32_vec_add",
                "rt_b_i32_vec_dot",
                "rt_b_i32_vec_filter_range",
                "rt_b_i32_vec_filter_sel",
                "rt_b_i32_vec_from_list",
                "rt_b_i32_vec_hist",
                "rt_b_i32_vec_len",
                "rt_b_i32_vec_make",
                "rt_b_i32_vec_mask_range",
                "rt_b_i32_vec_pack_cond",
                "rt_b_i32_vec_ref",
                "rt_b_i32_vec_set",
                "rt_b_i32_vec_sum",
                "rt_b_i32_vecp",
                "rt_b_i64_clz",
                "rt_b_i64_ctz",
                "rt_b_i64_popcnt",
                "rt_b_i64_vec_count_distinct_sel",
                "rt_b_i64_vec_ecc",
                "rt_b_i64_vec_from_list",
                "rt_b_i64_vec_hash_sum",
                "rt_b_i64_vec_len",
                "rt_b_i64_vec_make",
                "rt_b_i64_vec_ntt",
                "rt_b_i64_vec_pqmul",
                "rt_b_i64_vec_radix_part8",
                "rt_b_i64_vec_ref",
                "rt_b_i64_vec_set",
                "rt_b_i64_vec_sum",
                "rt_b_i64_vecp",
                "rt_b_int",
                "rt_b_le",
                "rt_b_len",
                "rt_b_length",
                "rt_b_list",
                "rt_b_list_to_vec",
                "rt_b_lt",
                "rt_b_make_map",
                "rt_b_make_pid",
                "rt_b_map_del",
                "rt_b_map_fold",
                "rt_b_map_from_pairs",
                "rt_b_map_get",
                "rt_b_map_get_id_sub",
                "rt_b_map_get_raw",
                "rt_b_map_get_str_sub",
                "rt_b_map_get_sym_raw",
                "rt_b_map_has",
                "rt_b_map_has_raw",
                "rt_b_map_has_sym_raw",
                "rt_b_map_keys",
                "rt_b_map_len",
                "rt_b_map_merge",
                "rt_b_map_new",
                "rt_b_map_put",
                "rt_b_mapp",
                "rt_b_member",
                "rt_b_mmap_file",
                "rt_b_monitor",
                "rt_b_mul",
                "rt_b_node_connect",
                "rt_b_node_listen",
                "rt_b_not",
                "rt_b_nth",
                "rt_b_null",
                "rt_b_num_eq",
                "rt_b_number_to_string",
                "rt_b_numberp",
                "rt_b_pairp",
                "rt_b_par_run",
                "rt_b_parse_lisp",
                "rt_b_pfold",
                "rt_b_pidp",
                "rt_b_pmap",
                "rt_b_pmap_vec",
                "rt_b_print",
                "rt_b_print_err",
                "rt_b_print_str",
                "rt_b_print_err_str",
                "rt_b_proc_read_line",
                "rt_b_proc_spawn",
                "rt_b_proc_wait",
                "rt_b_proc_write",
                "rt_b_put",
                "rt_b_read_file",
                "rt_b_read_line",
                "rt_b_recv",
                "rt_b_recv_deadline",
                "rt_b_recv_mbox_raw",
                "rt_b_recv_stash_put",
                "rt_b_recv_stash_take",
                "rt_b_recv_timeout",
                "rt_b_reverse",
                "rt_b_secret_slot_tls13_open",
                "rt_b_secret_slot_tls13_seal",
                "rt_b_self",
                "rt_b_send",
                "rt_b_sha256",
                "rt_b_shm_ring_attach",
                "rt_b_shm_ring_call",
                "rt_b_shm_ring_close",
                "rt_b_slice",
                "rt_b_slice_eq",
                "rt_b_slice_len",
                "rt_b_slice_ref",
                "rt_b_slice_to_string",
                "rt_b_slice_to_symbol",
                "rt_b_slicep",
                "rt_b_spawn",
                "rt_b_str",
                "rt_b_strbuf_clear",
                "rt_b_strbuf_len",
                "rt_b_strbuf_new",
                "rt_b_strbuf_push_backref",
                "rt_b_strbuf_push_byte",
                "rt_b_strbuf_push_f32",
                "rt_b_strbuf_push_f64",
                "rt_b_strbuf_push_i64",
                "rt_b_strbuf_push_slice",
                "rt_b_strbuf_push_str",
                "rt_b_strbuf_push_u16",
                "rt_b_strbuf_push_u32",
                "rt_b_strbuf_push_u56",
                "rt_b_strbuf_push_u64",
                "rt_b_strbuf_to_str",
                "rt_b_strbufp",
                "rt_b_string_append",
                "rt_b_string_downcase",
                "rt_b_string_eq_at",
                "rt_b_string_find",
                "rt_b_string_join",
                "rt_b_string_length",
                "rt_b_string_ref",
                "rt_b_string_to_number",
                "rt_b_string_to_symbol",
                "rt_b_stringp",
                "rt_b_sub",
                "rt_b_substring",
                "rt_b_sym",
                "rt_b_symbol_to_string",
                "rt_b_symbolp",
                "rt_b_sys_argv",
                "rt_b_sys_exec",
                "rt_b_sys_fd_read_bytes",
                "rt_b_sys_fd_read_exact_ptr",
                "rt_b_sys_fd_read_ptr",
                "rt_b_sys_fd_write_bytes",
                "rt_b_sys_fd_write_ptr",
                "rt_b_sys_getcwd",
                "rt_b_sys_lstat",
                "rt_b_sys_mkdir",
                "rt_b_sys_random_bytes",
                "rt_b_sys_readdir",
                "rt_b_sys_readlink",
                "rt_b_sys_rename",
                "rt_b_sys_stat",
                "rt_b_sys_time_ns",
                "rt_b_sys_unlink",
                "rt_b_sys_wall_seconds",
                "rt_b_u64",
                "rt_b_u64_to_i64",
                "rt_b_u64_not",
                "rt_b_u64_bswap",
                "rt_b_u64_add",
                "rt_b_u64_sub",
                "rt_b_u64_mul",
                "rt_b_u64_mulhi",
                "rt_b_u64_div",
                "rt_b_u64_rem",
                "rt_b_u64_add_carry",
                "rt_b_u64_sub_borrow",
                "rt_b_u64_and",
                "rt_b_u64_or",
                "rt_b_u64_xor",
                "rt_b_u64_shl",
                "rt_b_u64_shr",
                "rt_b_u64_sar",
                "rt_b_u64_rotl",
                "rt_b_u64_rotr",
                "rt_b_u64_eq",
                "rt_b_u64_lt",
                "rt_b_u64_le",
                "rt_b_u64_gt",
                "rt_b_u64_ge",
                "rt_w1d_u64_to_val",
                "rt_w1d_i64_to_val",
                "rt_b_u8_vec_adc_rows",
                "rt_b_u8_vec_copy_str",
                "rt_b_u8_vec_find",
                "rt_b_u8_vec_from_list",
                "rt_b_u8_vec_hamming_rows",
                "rt_b_u8_vec_len",
                "rt_b_u8_vec_make",
                "rt_b_u8_vec_ref",
                "rt_b_u8_vec_set",
                "rt_b_u8_vec_sum",
                "rt_b_u8_vec_u16_at",
                "rt_b_u8_vec_u32_at",
                "rt_b_u8_vec_u56_at",
                "rt_b_u8_vecp",
                "rt_b_unix_accept",
                "rt_b_unix_close",
                "rt_b_unix_connect",
                "rt_b_unix_listen",
                "rt_b_unix_read_line",
                "rt_b_unix_read_line_bounded",
                "rt_b_unix_write",
                "rt_b_unix_write_bounded",
                "rt_b_uring_batch_pread_u8",
                "rt_b_uring_batch_pwrite_sync",
                "rt_b_uring_close",
                "rt_b_uring_open",
                "rt_b_uring_probe",
                "rt_b_uring_ring_pread_u8",
                "rt_b_uring_ring_pwrite_sync",
                "rt_b_vec",
                "rt_b_vec_len",
                "rt_b_vec_make",
                "rt_b_vec_ref",
                "rt_b_vec_set",
                "rt_b_vecp",
                "rt_b_vecx_append",
                "rt_b_vecx_drop",
                "rt_b_vecx_push",
                "rt_b_vecx_sub",
                "rt_b_vecx_tail",
                "rt_b_vecx_take",
                "rt_b_write_elf_raw",
                "rt_b_write_file",
                "rt_b_write_stdout",
                "rt_b_xa_jit_call",
                "rt_b_xa_jit_sandbox",
                "rt_b_xa_jit_sandbox_isolated",
                "rt_b_xa_jit_sandbox_stats",
                "rt_b_xa_try",
                "rt_call_clo",
                "rt_div2",
                "rt_ext_bytes_cmp_str_range",
                "rt_ext_bytes_crc32c",
                "rt_ext_bytes_eq",
                "rt_ext_bytes_eq_str_at",
                "rt_ext_bytes_len",
                "rt_ext_bytes_u16_at",
                "rt_ext_bytes_u32_at",
                "rt_ext_bytes_u8_at",
                "rt_i64_to_val",
                "rt_mod2",
                "rt_mul2",
                "rt_mut_bytes_color_conv",
                "rt_mut_bytes_copy_from",
                "rt_mut_bytes_fill",
                "rt_mut_bytes_len",
                "rt_mut_bytes_png_unfilter",
                "rt_mut_bytes_set_i64",
                "rt_mut_bytes_set_u16",
                "rt_mut_bytes_set_u32",
                "rt_mut_bytes_set_u8",
                "rt_mut_bytes_swizzle4",
                "rt_mut_bytes_u16_at",
                "rt_mut_bytes_u32_at",
                "rt_mut_bytes_u8_at",
                "rt_mut_bytes_yuv420_to_rgba",
                "rt_neg",
                "rt_sub2"
            ]
        ) is None)))
    )

# True when `r` is caller-saved (`< 19`) and every SSA name in `ns` is also held in a root register (`x19..x22`) of `st`
# (so refining `r` to constant nil/t cannot lose any live root).
# local
def xav_a64_csp_held_elsewhere_p(st: list[Any], r: int, ns: list[Any]) -> bool:
    return (
        xav_list_fold(
            (lambda ok, nm: (xav_a64_csp_reg_has_other_p(st, 19, 23, -1, nm) if al_truthy(ok) else None)),
            True,
            ns
        )
        if (r < 19)
        else None
    )

# True when any GPR in `[i, e)` other than `skip` holds SSA name `nm`.
# local
def xav_a64_csp_reg_has_other_p(st: list[Any], i: int, e: int, skip: int, nm) -> bool:
    if (i >= e):
        return None
    elif ((not al_num_eq(i, skip)) and al_truthy(xav_a64_csp_tok_has_p(al_at(st, i), nm))):
        return True
    else:
        return xav_a64_csp_reg_has_other_p(st, al_wrap((i + 1)), e, skip, nm)

# True when machine block `b` is a short edge-store/trampoline block (`<= 3` instructions ending in unconditional `b`).
# local
def xav_a64_csp_edge_blk_p(v: list[Any], cfg: list[Any], b: int) -> bool:
    bs = al_at(al_at(cfg, 0), b)
    be = al_at(al_at(cfg, 1), b)
    return (
        al_bool((be > bs)) and
        (al_bool((al_wrap((be - bs)) <= 3)) and al_eq(head(al_at(v, al_wrap((be - 1)))), sym("b")))
    )

# Refine GPR `r` in `st` to constant `(k . k)` along a proven equality edge when `r` is not a frame address or
# clobbered/stale, and either `r` is unnamed/non-GC-safe or (`edge-p` and `r < 19`) `k` is nil/t (`7`/`15`) and
# `r`'s SSA names are dead at `bid` or still held in a root register.
# local
def xav_a64_csp_refine_const(st: list[Any], r: int, k: int, ax: list[Any], bid: int, edge_p: bool) -> list[Any]:
    if ((r < 0) or (r >= 31)):
        return st
    else:
        cur = al_at(st, r)
        gcs = al_at(ax, 8)
        if (al_truthy(xav_a64_csp_frame_tok_p(cur)) or al_eq(cur, sym("clob")) or al_eq(cur, sym("stale"))):
            return st
        elif (not al_truthy(xav_a64_csp_gc_safe_p(cur, gcs))):
            return map_put(st, r, cons(sym("k"), k))
        elif (al_truthy(edge_p) and
            (r < 19) and
            (al_num_eq(k, 7) or al_num_eq(k, 15)) and
            (al_truthy(xav_a64_csp_tok_dead_at_p(cur, ax, bid)) or
                al_truthy(xav_a64_csp_held_elsewhere_p(st, r, xav_a64_csp_tnames(cur))))):
            return map_put(st, r, cons(sym("k"), k))
        else:
            return st

# Refine a register (and both inputs of a preceding `orr-r`, skipping pure stores) on a proven zero-tag (`(r & 7) == 0`) edge.
# local
def xav_a64_csp_refine_tag0_pair(st: list[Any], v: list[Any], ps: int, idx: int, r: int, gcs: dict[Any, Any]) -> list[Any]:
    s1 = xav_a64_csp_refine_tag0(st, r, gcs)
    j0 = (
        al_wrap((idx - 2))
        if ((idx > al_wrap((ps + 1))) and
            al_truthy(member(head(al_at(v, al_wrap((idx - 1)))), [sym("stur-x"), sym("str-x"), sym("stp-off")])))
        else al_wrap((idx - 1))
    )
    if (j0 >= ps):
        p2 = al_at(v, j0)
        if (al_eq(head(p2), sym("orr-r")) and
            al_equal(xav_i1(p2), r) and
            al_truthy(fixnump(xav_i2(p2))) and
            al_truthy(fixnump(xav_i3(p2)))):
            return xav_a64_csp_refine_tag0(xav_a64_csp_refine_tag0(s1, xav_i2(p2), gcs), xav_i3(p2), gcs)
        else:
            return s1
    else:
        return s1

# Target AIR block id of `b` (or of its single unconditional `(b L)` target when `b` is a 1-instruction trampoline).
# local
def xav_a64_csp_tramp_bid(v: list[Any], cfg: list[Any], ax: list[Any], b: int, bid: int) -> int:
    bs = al_at(al_at(cfg, 0), b)
    be = al_at(al_at(cfg, 1), b)
    su = al_at(al_at(cfg, 3), b)
    if (al_num_eq(al_wrap((be - bs)), 1) and
        al_eq(head(al_at(v, bs)), sym("b")) and
        pairp(su) and
        (tail(su) is None)):
        s2 = al_at(al_at(cfg, 0), head(su))
        tw = al_at(al_at(ax, 2), s2)
        if vecp(tw):
            return al_at(tw, 0)
        else:
            return bid
    else:
        return bid

# Path-sensitive constant and tag-000 refinement on CFG edge `p -> b` from predecessor `p`'s terminating branch:
# `cbz`/`cbnz` proves `r == 0` on the zero edge (and `(src & 7) == 0` after `and-bm r src 0 2`); `cmp-i r K` +
# `bcond eq/ne` proves `r == K` on the equal edge; `tst-bm r 0 2` + `bcond eq/ne` proves `(r & 7) == 0` on the
# zero-tag edge (and both inputs of a preceding `orr-r`).
# local
def xav_a64_csp_edge_refine(st: list[Any], v: list[Any], cfg: list[Any], p: int, b: int, ax: list[Any], bid: int) -> list[Any]:
    ps = al_at(al_at(cfg, 0), p)
    pe = al_at(al_at(cfg, 1), p)
    bs = al_at(al_at(cfg, 0), b)
    li = (al_at(v, al_wrap((pe - 1))) if (pe > ps) else None)
    op = (head(li) if pairp(li) else None)
    tgt = (xav_a64_csp_br_tgt(li) if pairp(li) else None)
    blbl = (xav_i1(al_at(v, bs)) if al_eq(head(al_at(v, bs)), sym("lbl")) else None)
    taken = (al_bool((not (tgt is None))) and (al_bool((not (blbl is None))) and al_equal(tgt, blbl)))
    fall = al_bool(al_num_eq(b, al_wrap((p + 1))))
    bid2 = xav_a64_csp_tramp_bid(v, cfg, ax, b, bid)
    gcs = al_at(ax, 8)
    if ((li is None) or (al_truthy(taken) and al_truthy(fall))):
        return st
    elif (((al_eq(op, sym("cbz")) and al_truthy(taken)) or (al_eq(op, sym("cbnz")) and al_truthy(fall))) and
        al_truthy(fixnump(xav_i1(li)))):
        r = xav_i1(li)
        s1 = xav_a64_csp_refine_const(st, r, 0, ax, bid2, xav_a64_csp_edge_blk_p(v, cfg, b))
        if (al_wrap((pe - 1)) > ps):
            prev = al_at(v, al_wrap((pe - 2)))
            if (al_eq(head(prev), sym("and-bm")) and
                al_equal(xav_i1(prev), r) and
                al_truthy(fixnump(xav_i2(prev))) and
                al_equal(xav_i3(prev), 0) and
                al_equal(xav_i4(prev), 2)):
                return xav_a64_csp_refine_tag0_pair(s1, v, ps, al_wrap((pe - 2)), xav_i2(prev), gcs)
            else:
                return s1
        else:
            return s1
    elif (al_eq(op, sym("bcond")) and (al_wrap((pe - 1)) > ps)):
        prev = al_at(v, al_wrap((pe - 2)))
        cc = xav_i1(li)
        if (al_eq(head(prev), sym("cmp-i")) and
            al_truthy(fixnump(xav_i1(prev))) and
            al_truthy(fixnump(xav_i2(prev))) and
            ((al_truthy(taken) and al_equal(cc, "eq")) or (al_truthy(fall) and al_equal(cc, "ne")))):
            r = xav_i1(prev)
            k = xav_i2(prev)
            s1 = xav_a64_csp_refine_const(st, r, k, ax, bid2, xav_a64_csp_edge_blk_p(v, cfg, b))
            if (al_num_eq(k, 0) and (al_wrap((pe - 2)) > ps)):
                p2 = al_at(v, al_wrap((pe - 3)))
                if (al_eq(head(p2), sym("and-bm")) and
                    al_equal(xav_i1(p2), r) and
                    al_truthy(fixnump(xav_i2(p2))) and
                    al_equal(xav_i3(p2), 0) and
                    al_equal(xav_i4(p2), 2)):
                    return xav_a64_csp_refine_tag0_pair(s1, v, ps, al_wrap((pe - 3)), xav_i2(p2), gcs)
                else:
                    return s1
            else:
                return s1
        elif (al_eq(head(prev), sym("tst-bm")) and
            al_truthy(fixnump(xav_i1(prev))) and
            al_equal(xav_i2(prev), 0) and
            al_equal(xav_i3(prev), 2) and
            ((al_truthy(taken) and al_equal(cc, "eq")) or (al_truthy(fall) and al_equal(cc, "ne")))):
            return xav_a64_csp_refine_tag0_pair(st, v, ps, al_wrap((pe - 2)), xav_i1(prev), gcs)
        else:
            return st
    else:
        return st

# True when AIR block `bid` is a pure trap block (terminator is `trap`).
# local
def xav_a64_csp_trap_blk_p(af: list[Any], bid: int) -> bool:
    b = al_at(al_at(af, 10), bid)
    term = al_at(b, 4)
    return (pairp(term) and al_equal(nth(1, term), "trap"))

# Find the single source variable of `(l.eq (l.and (l.val.bits X) (i 7)) (i 0))` defining `cond-nm` in block `b`, or nil.
# local
def xav_a64_csp_fix_guard_var(b: list[Any], cond_nm: str, want_op: str) -> Any:
    defs = xav_list_fold(
        (lambda m, pi: (
            map_put(m, head(head(nth(0, pi))), pi)
            if (pairp(nth(0, pi)) and pairp(head(nth(0, pi))))
            else m
        )),
        {},
        al_at(b, 3)
    )
    p1 = al_map_get_or(defs, cond_nm, None)
    if (pairp(p1) and
        al_equal(nth(1, p1), want_op) and
        al_num_eq(xav_list_len(nth(2, p1)), 2) and
        symbolp(nth(0, nth(2, p1))) and
        al_equal(nth(1, nth(2, p1)), [sym("i"), 0])):
        p2 = al_map_get_or(defs, str(nth(0, nth(2, p1))), None)
        if (pairp(p2) and
            al_equal(nth(1, p2), "l.and") and
            al_num_eq(xav_list_len(nth(2, p2)), 2) and
            symbolp(nth(0, nth(2, p2))) and
            al_equal(nth(1, nth(2, p2)), [sym("i"), 7])):
            p3 = al_map_get_or(defs, str(nth(0, nth(2, p2))), None)
            if (pairp(p3) and
                al_equal(nth(1, p3), "l.val.bits") and
                al_num_eq(xav_list_len(nth(2, p3)), 1) and
                symbolp(nth(0, nth(2, p3)))):
                return str(nth(0, nth(2, p3)))
            else:
                return str(nth(0, nth(2, p2)))
        else:
            return None
    else:
        return None

# Walk the straight-line dominator guard chain from block `bid` (at most `fuel` steps) and mark every value proven
# `(X & 7) == 0` by a trap guard as `b1` (pointer-free fixnum) in `m`.
# local
def xav_a64_csp_entry_fix_names(af: list[Any], eqv: dict[Any, Any], bid: int, fuel: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if ((fuel <= 0) or (bid < 0) or (bid >= al_at(af, 6))):
        return m
    else:
        b = al_at(al_at(af, 10), bid)
        term = al_at(b, 4)
        es = al_at(al_at(af, 7), bid)
        if (pairp(term) and
            al_equal(nth(1, term), "br") and
            al_num_eq(xav_list_len(es), 2) and
            pairp(nth(2, term)) and
            symbolp(nth(0, nth(2, term)))):
            t0 = head(nth(0, es))
            t1 = head(nth(1, es))
            cn = str(nth(0, nth(2, term)))
            if (al_truthy(xav_a64_csp_trap_blk_p(af, t1)) and (not al_truthy(xav_a64_csp_trap_blk_p(af, t0)))):
                v = xav_a64_csp_fix_guard_var(b, cn, "l.eq")
                return xav_a64_csp_entry_fix_names(af, eqv, t0, al_wrap((fuel - 1)), (map_put(m, xav_a64_csp_root(eqv, v, 16), sym("tag0")) if stringp(v) else m))
            elif (al_truthy(xav_a64_csp_trap_blk_p(af, t0)) and (not al_truthy(xav_a64_csp_trap_blk_p(af, t1)))):
                v = xav_a64_csp_fix_guard_var(b, cn, "l.ne")
                return xav_a64_csp_entry_fix_names(af, eqv, t1, al_wrap((fuel - 1)), (map_put(m, xav_a64_csp_root(eqv, v, 16), sym("tag0")) if stringp(v) else m))
            else:
                return m
        else:
            return m

# Token of `(csel rd rn rm cc)` from operand tokens `a` and `b` (depth-1 `csel` token only when at least one operand
# carries a value name, else `tjoin` so loop fixpoints cannot oscillate).
# local
def xav_a64_csp_csel_tok(a, b, gcs: dict[Any, Any]) -> Any:
    if (al_truthy(xav_a64_csp_frame_tok_p(a)) or al_truthy(xav_a64_csp_frame_tok_p(b))):
        return sym("fpu")
    elif (al_truthy(xav_a64_csp_tc_tok_p(a)) or al_truthy(xav_a64_csp_tc_tok_p(b))):
        return sym("tcu")
    elif (al_eq(a, sym("clob")) or al_eq(b, sym("clob"))):
        return sym("clob")
    elif (al_eq(a, sym("stale")) or al_eq(b, sym("stale"))):
        return sym("stale")
    elif al_equal(a, b):
        return a
    elif ((pairp(a) and al_eq(head(a), sym("csel"))) or (pairp(b) and al_eq(head(b), sym("csel")))):
        return xav_a64_csp_tjoin(a, b, gcs)
    elif (pairp(xav_a64_csp_tnames(a)) or pairp(xav_a64_csp_tnames(b))):
        return [sym("csel"), a, b]
    else:
        return xav_a64_csp_tjoin(a, b, gcs)

# Def-map entries for `dup` ranges (and shrink-wrapped loop-header copies of `[4, pp)`) that copy a single-result
# `l.load (type val)` instruction: the copied `ldur-x`/`ldr-x` defines a weak token of the AIR load's destination so
# joins with the hot path preserve GC-safety.
# local
def xav_a64_csp_dup_val_defs(af: list[Any], v: list[Any], ov: list[Any], eqv: dict[Any, Any], dm: dict[Any, Any], j: int, n: int) -> dict[Any, Any]:
    dm1 = xav_a64_csp_dup_val_defs_loop(af, v, ov, eqv, dm, j, n)
    return xav_a64_csp_sw_val_defs(af, v, dm1, n)

# Loop of xav-a64-csp-dup-val-defs over `dup` ranges in v[j, n).
# local
def xav_a64_csp_dup_val_defs_loop(af: list[Any], v: list[Any], ov: list[Any], eqv: dict[Any, Any], dm: dict[Any, Any], j: int, n: int) -> dict[Any, Any]:
    if (j >= n):
        return dm
    else:
        ow = al_at(ov, j)
        ins = al_at(v, j)
        pi = (
            xav_a64_csp_air_ins(af, al_at(ow, 0), al_at(ow, 1))
            if (vecp(ow) and
                al_equal(al_at(ow, 2), "dup") and
                al_truthy(member(head(ins), [sym("ldur-x"), sym("ldr-x")])))
            else None
        )
        return xav_a64_csp_dup_val_defs_loop(af, v, ov, eqv, (
            (
                lambda rt:
                    map_put(dm, j, [cons(cons(sym("w"), rt), cons(xav_i1(ins), None))])
            )(xav_a64_csp_root(eqv, head(head(nth(0, pi))), 16))
            if (pairp(pi) and
                al_equal(nth(1, pi), "l.load") and
                pairp(nth(0, pi)) and
                (tail(nth(0, pi)) is None) and
                al_equal(tail(head(nth(0, pi))), "val") and
                al_truthy(fixnump(xav_i1(ins))) and
                (xav_i1(ins) >= 0) and
                (xav_i1(ins) < 31) and
                (not (j in dm)))
            else dm
        ), al_wrap((j + 1)), n)

# Index of the first `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
# local
def xav_a64_csp_find_push(v: list[Any], i: int, n: int) -> int:
    if (i >= n):
        return -1
    elif al_equal(al_at(v, i), [sym("stp-pre"), 29, 30, 31, -2]):
        return i
    else:
        return xav_a64_csp_find_push(v, al_wrap((i + 1)), n)

# Index of the first unconditional `(b L)` in v[i, hi), or -1.
# local
def xav_a64_csp_find_b(v: list[Any], i: int, hi: int) -> int:
    if (i >= hi):
        return -1
    elif al_eq(head(al_at(v, i)), sym("b")):
        return i
    else:
        return xav_a64_csp_find_b(v, al_wrap((i + 1)), hi)

# Index of `(lbl L)` in v[i, n), or -1.
# local
def xav_a64_csp_find_lbl(v: list[Any], i: int, n: int, lbl) -> int:
    if (i >= n):
        return -1
    elif (al_eq(head(al_at(v, i)), sym("lbl")) and al_equal(xav_i1(al_at(v, i)), lbl)):
        return i
    else:
        return xav_a64_csp_find_lbl(v, al_wrap((i + 1)), n, lbl)

# Map `offset -> val-root-name` for every `val`-anchored `(ldur-x r base off)` in the shrink-wrap prefix v[i, pp).
# local
def xav_a64_csp_sw_prefix_loads(af: list[Any], v: list[Any], dm: dict[Any, Any], i: int, pp: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= pp):
        return m
    else:
        ins = al_at(v, i)
        ws = al_map_get_or(dm, i, None)
        vt = al_at(af, 3)
        return xav_a64_csp_sw_prefix_loads(af, v, dm, al_wrap((i + 1)), pp, (
            map_put(m, xav_i3(ins), tail(head(head(ws))))
            if (al_eq(head(ins), sym("ldur-x")) and
                al_truthy(fixnump(xav_i3(ins))) and
                pairp(ws) and
                pairp(head(head(ws))) and
                al_equal(al_map_get_or(vt, tail(head(head(ws))), ""), "val"))
            else m
        ))

# Bind unanchored `(ldur-x r base off)` instructions in a shrink-wrapped loop header v[i, ji) whose offset matches a
# `val`-anchored load in `[4, pp)` (the loop header is a shrink-wrap copy of `[4, pp)` jumping into `join_lbl`).
# local
def xav_a64_csp_sw_hdr_loads(v: list[Any], om: dict[Any, Any], dm: dict[Any, Any], i: int, ji: int) -> dict[Any, Any]:
    if (i >= ji):
        return dm
    else:
        ins = al_at(v, i)
        rt = (
            al_map_get_or(om, xav_i3(ins), None)
            if (al_eq(head(ins), sym("ldur-x")) and
                al_truthy(fixnump(xav_i3(ins))) and
                (not (i in dm)) and
                al_truthy(fixnump(xav_i1(ins))) and
                (xav_i1(ins) >= 0) and
                (xav_i1(ins) < 31))
            else None
        )
        return xav_a64_csp_sw_hdr_loads(v, om, (map_put(dm, i, [cons(cons(sym("w"), rt), cons(xav_i1(ins), None))]) if stringp(rt) else dm), al_wrap((i + 1)), ji)

# Add weak `val` defs symmetrically between the shrink-wrap prefix `[4, pp)` and loop-header copy `[bi+1, ji)`.
# local
def xav_a64_csp_sw_val_defs(af: list[Any], v: list[Any], dm: dict[Any, Any], n: int) -> dict[Any, Any]:
    pp = xav_a64_csp_find_push(v, 0, n)
    if (pp <= 4):
        return dm
    else:
        bi = xav_a64_csp_find_b(v, pp, (al_wrap((pp + 100)) if (al_wrap((pp + 100)) < n) else n))
        ji = (xav_a64_csp_find_lbl(v, al_wrap((bi + 1)), n, xav_i1(al_at(v, bi))) if (bi >= 0) else -1)
        if ((bi >= 0) and (ji > al_wrap((bi + 1))) and (al_wrap((ji - bi)) < 256)):
            om1 = xav_a64_csp_sw_prefix_loads(af, v, dm, 4, pp, {})
            om2 = xav_a64_csp_sw_prefix_loads(af, v, dm, al_wrap((bi + 1)), ji, {})
            dm1 = (xav_a64_csp_sw_hdr_loads(v, om1, dm, al_wrap((bi + 1)), ji) if (al_len(om1) > 0) else dm)
            if (al_len(om2) > 0):
                return xav_a64_csp_sw_hdr_loads(v, om2, dm1, 4, pp)
            else:
                return dm1
        else:
            return dm

# Collect all rename chains from block `x` to `bid` (both direct edges and paths through codeless/0-inst blocks):
# fast path when `x` has a direct edge to `bid` (instant `nil` when `bid` has no params; 1-hop codeless check else),
# else BFS up to 16 visits.
# local
def xav_a64_csp_edge_paths(ax: list[Any], x: int, bid: int) -> Any:
    af = al_at(ax, 0)
    es = al_at(al_at(af, 7), x)
    hit = xav_a64_csp_alist(bid, es)
    bps = al_at(al_at(al_at(af, 10), bid), 2)
    if (pairp(hit) and (bps is None)):
        return [None]
    elif pairp(hit):
        d1 = [xav_a64_csp_edges_ren(ax, es, bid)]
        found = xav_list_fold(
            (lambda acc, e2: (
                lambda u:
                    (
                        acc
                        if (al_num_eq(u, bid) or
                            (not (al_truthy(xav_a64_csp_codeless_p(ax, u, 0)) or
                                al_num_eq(al_len(al_at(al_at(al_at(af, 10), u), 6)), 0))))
                        else (
                            lambda es2:
                                (
                                    cons([xav_a64_csp_edges_ren(ax, es, u), xav_a64_csp_edges_ren(ax, es2, bid)], acc)
                                    if pairp(xav_a64_csp_alist(bid, es2))
                                    else acc
                                )
                        )(al_at(al_at(af, 7), u))
                    )
            )(head(e2))),
            [d1],
            es
        )
        if (tail(found) is None):
            return d1
        else:
            return [xav_a64_csp_merge_ren_chains(found, None)]
    else:
        found0 = xav_a64_csp_edge_bfs_all(ax, bid, [x], None, map_put({}, x, cons(-1, None)), 0, None, None)
        found = (
            xav_a64_csp_edge_bfs_all(ax, bid, [x], None, map_put({}, x, cons(-1, None)), 0, None, True)
            if (found0 is None)
            else found0
        )
        if (found is None):
            return sym("none")
        elif (tail(found) is None):
            return head(found)
        else:
            return [xav_a64_csp_merge_ren_chains(found, None)]

# True when AIR block `u` is a pure branch-only block (only pure comparison/bit-test/const ops and `br`/`jump`
# terminator) that jump-threading can legally skip on an edge.
# local
def xav_a64_csp_pure_br_blk_p(af: list[Any], u: int) -> bool:
    b = al_at(al_at(af, 10), u)
    term = al_at(b, 4)
    return (
        (
            xav_list_fold(
                (lambda ok, pi: (
                    member(
                        nth(1, pi),
                        [
                            "l.val.bits",
                            "l.fix.word",
                            "l.and",
                            "l.or",
                            "l.xor",
                            "l.eq",
                            "l.ne",
                            "l.lt",
                            "l.le",
                            "l.gt",
                            "l.ge",
                            "l.ult",
                            "l.ule",
                            "l.ugt",
                            "l.uge",
                            "h.is",
                            "h.const"
                        ]
                    )
                    if al_truthy(ok)
                    else None
                )),
                True,
                al_at(b, 3)
            )
            if al_truthy(member(nth(1, term), ["br", "jump"]))
            else None
        )
        if pairp(term)
        else None
    )

# BFS collecting all paths from `cur` to `bid` through codeless (or when `br-ok`, pure branch-only) blocks onto `acc`.
# local
def xav_a64_csp_edge_bfs_all(ax: list[Any], bid: int, cur: list[Any], nxt: list[Any], par: dict[Any, Any], k: int, acc: list[Any], br_ok: bool) -> list[Any]:
    if ((cur is None) and (nxt is None)):
        return acc
    elif (cur is None):
        return xav_a64_csp_edge_bfs_all(ax, bid, reverse(nxt), None, par, k, acc, br_ok)
    elif (k > (8 if al_truthy(br_ok) else 16)):
        return acc
    else:
        af = al_at(ax, 0)
        u = head(cur)
        es = al_at(al_at(af, 7), u)
        hit = xav_a64_csp_alist(bid, es)
        acc1 = (
            cons(xav_a64_csp_edge_chain(ax, par, u, [xav_a64_csp_edges_ren(ax, es, bid)]), acc)
            if pairp(hit)
            else acc
        )
        r = xav_list_fold(
            (lambda a, e2: (
                lambda v2:
                    (
                        a
                        if (al_num_eq(v2, bid) or
                            (v2 in head(a)) or
                            (not (al_truthy(xav_a64_csp_codeless_p(ax, v2, 0)) or
                                al_num_eq(al_len(al_at(al_at(al_at(af, 10), v2), 6)), 0) or
                                (al_truthy(br_ok) and
                                    pairp(al_at(al_at(al_at(af, 10), v2), 2)) and
                                    al_truthy(xav_a64_csp_pure_br_blk_p(af, v2))))))
                        else cons(map_put(head(a), v2, cons(u, tail(e2))), cons(v2, tail(a)))
                    )
            )(head(e2))),
            cons(par, nxt),
            es
        )
        return xav_a64_csp_edge_bfs_all(ax, bid, tail(cur), tail(r), head(r), al_wrap((k + 1)), acc1, br_ok)

# Merge multiple rename chains into one rename alist (keeping both slot-specific and spilled-param pairs, plus
# `(slot (sel . specs) . to)` carrying the exact edge-argument specs for each slot-bound parameter).
# local
def xav_a64_csp_merge_ren_chains(chains: list[Any], acc: list[Any]) -> list[Any]:
    if (chains is None):
        return xav_a64_csp_add_sel_pairs(acc)
    else:
        last_al = head(reverse(head(chains)))
        return xav_a64_csp_merge_ren_chains(tail(chains), append(last_al, acc))

# Attach `(slot (sel . specs) . (w . tp))` to rename alist `al` for each `(slot . tp)` with slot-bound incoming edge
# arguments, where `specs` lists only the exact `(v . fa)` names and `(k . kw)` constants passed to `tp` across `al`.
# local
def xav_a64_csp_add_sel_pairs(al: list[Any]) -> list[Any]:
    km = xav_list_fold(
        (lambda m, pr: (
            (lambda tp: map_put(m, tp, cons(head(pr), al_map_get_or(m, tp, None))))(tail(tail(pr)))
            if ((not al_truthy(fixnump(head(pr)))) and
                pairp(head(pr)) and
                al_eq(head(head(pr)), sym("k")) and
                pairp(tail(pr)))
            else m
        )),
        {},
        al
    )
    sm = xav_list_fold(
        (lambda m, pr: (
            (
                lambda k:
                    (
                        lambda cur:
                            map_put(m, k, [nth(0, cur), nth(1, cur), cons(head(tail(pr)), nth(2, cur))])
                    )(al_map_get_or(m, k, [head(pr), tail(tail(tail(pr))), None]))
            )((str(head(pr)) + ":" + tail(tail(tail(pr)))))
            if (al_truthy(fixnump(head(pr))) and
                pairp(head(tail(pr))) and
                al_eq(head(head(tail(pr))), sym("v")) and
                pairp(tail(tail(pr))))
            else m
        )),
        {},
        al
    )
    return al_map_fold((lambda acc, _k, ent: (
        lambda specs:
            (
                cons(cons(nth(0, ent), cons(cons(sym("sel"), specs), cons(sym("w"), nth(1, ent)))), acc)
                if pairp(specs)
                else acc
            )
    )(append(nth(2, ent), al_map_get_or(km, nth(1, ent), None)))), al, sm)

# True when `x` is a `(csel op1 op2)` whose two operands each match an edge argument spec in `specs`
# (`(v . nm)` by token name or `(k . kw)` by exact constant).
# local
def xav_a64_csp_sel_match_p(x, specs: list[Any], gcs: dict[Any, Any]) -> bool:
    return (
        (
            (
                xav_a64_csp_sel_op_ok_p(nth(2, x), specs, gcs)
                if al_truthy(xav_a64_csp_sel_op_ok_p(nth(1, x), specs, gcs))
                else None
            )
            if al_eq(head(x), sym("csel"))
            else None
        )
        if pairp(x)
        else None
    )

# True when operand token `op` matches some `(v . nm)` or `(k . kw)` spec in `specs` (`tag0` matches only `tag0` specs).
# local
def xav_a64_csp_sel_op_ok_p(op, specs: list[Any], gcs: dict[Any, Any]) -> bool:
    if (specs is None):
        return None
    elif (al_eq(head(head(specs)), sym("v")) and
        (al_truthy(xav_a64_csp_tok_has_p(op, tail(head(specs)))) or
            (al_eq(op, sym("tag0")) and al_eq(al_map_get_or(gcs, tail(head(specs)), None), sym("tag0"))))):
        return True
    elif (al_eq(head(head(specs)), sym("k")) and al_equal(op, head(specs))):
        return True
    else:
        return xav_a64_csp_sel_op_ok_p(op, tail(specs), gcs)

# True when token `x` is a derived-pointer token (`dp` or `(dp . N)`).
# local
def xav_a64_csp_dp_tok_p(x) -> bool:
    return (al_eq(x, sym("dp")) or (pairp(x) and al_eq(head(x), sym("dp"))))

# True when token `x` can hold a GC-managed heap pointer (or a pointer derived from one).
# local
def xav_a64_csp_ptr_src_p(x, vt, gcs: dict[Any, Any]) -> bool:
    if (al_eq(x, sym("gcok")) or al_eq(x, sym("eroot")) or al_truthy(xav_a64_csp_dp_tok_p(x))):
        return True
    elif (pairp(x) and al_eq(head(x), sym("e")) and (tail(x) >= 19) and (tail(x) <= 22)):
        return True
    elif (pairp(x) and al_eq(head(x), sym("csel"))):
        return al_or(
            xav_a64_csp_ptr_src_p(nth(1, x), vt, gcs),
            lambda: xav_a64_csp_ptr_src_p(nth(2, x), vt, gcs)
        )
    elif (pairp(xav_a64_csp_tnames(x)) and (not al_eq(head(x), sym("f0")))):
        if mapp(vt):
            return xav_list_fold(
                (lambda acc, nm: (
                    lambda g:
                        (
                            acc
                            if al_truthy(acc)
                            else (
                                al_eq(g, True) or
                                (
                                    al_equal(al_map_get_or(vt, nm, "val"), "val") and
                                    al_bool((not al_truthy(member(g, [sym("b1"), sym("tag0")]))))
                                )
                            )
                        )
                )(al_map_get_or(gcs, nm, None))),
                None,
                xav_a64_csp_tnames(x)
            )
        else:
            return al_bool((not al_truthy(xav_a64_csp_fxk_p(x, gcs))))
    else:
        return None

# True when joining `x` with an unknown/non-GC-safe token must preserve pointer staleness as `dp`.
# local
def xav_a64_csp_dp_join_p(x, gcs: dict[Any, Any]) -> bool:
    if (al_eq(x, sym("gcok")) or al_eq(x, sym("eroot")) or al_truthy(xav_a64_csp_dp_tok_p(x))):
        return True
    elif (pairp(x) and al_eq(head(x), sym("e")) and (tail(x) >= 19) and (tail(x) <= 22)):
        return True
    elif (pairp(x) and al_eq(head(x), sym("csel"))):
        return al_or(xav_a64_csp_dp_join_p(nth(1, x), gcs), lambda: xav_a64_csp_dp_join_p(nth(2, x), gcs))
    elif pairp(xav_a64_csp_tnames(x)):
        return (
            xav_list_fold(
                (lambda acc, nm: (acc if al_truthy(acc) else al_eq(al_map_get_or(gcs, nm, None), True))),
                None,
                xav_a64_csp_tnames(x)
            )
            if (not al_eq(head(x), sym("f0")))
            else None
        )
    else:
        return None

# True when any GPR in bitmask `m` (from `r`) holds a pointer-bearing token in `st`.
# local
def xav_a64_csp_mask_ptr_p(st: list[Any], m: int, r: int, vt, gcs: dict[Any, Any]) -> bool:
    if ((r >= 31) or al_num_eq(m, 0)):
        return None
    elif ((not al_num_eq((m & xav_bit(r)), 0)) and
        al_truthy(xav_a64_csp_ptr_src_p(al_at(st, r), vt, gcs))):
        return True
    else:
        return xav_a64_csp_mask_ptr_p(st, m, al_wrap((r + 1)), vt, gcs)

# True when any FP/SIMD register in bitmask `m` (from `r`) holds a pointer-bearing or stale token in `st`.
# local
def xav_a64_csp_fp_mask_ptr_p(st: list[Any], m: int, r: int, vt, gcs: dict[Any, Any]) -> bool:
    if ((r >= 32) or al_num_eq(m, 0)):
        return None
    elif ((not al_num_eq((m & xav_bit(r)), 0)) and
        al_truthy((
            lambda t1:
                (True if al_eq(t1, sym("stale")) else xav_a64_csp_ptr_src_p(t1, vt, gcs))
        )(al_at(st, al_wrap((32 + r)))))):
        return True
    else:
        return xav_a64_csp_fp_mask_ptr_p(st, m, al_wrap((r + 1)), vt, gcs)

# Token a Q store writes into each word: a vector constant keeps it, stale stays stale, pointer-bearing words become
# derived pointers `(dp . N)`, else fresh.
# local
def xav_a64_csp_qtok(q, fr, vt, gcs: dict[Any, Any]) -> Any:
    if (pairp(q) and al_eq(head(q), sym("k"))):
        return q
    elif al_eq(q, sym("stale")):
        return sym("stale")
    elif al_truthy(xav_a64_csp_ptr_src_p(q, vt, gcs)):
        return cons(sym("dp"), tail(fr))
    else:
        return fr

# Token kind (`stale`, `dp`, or nil) for a non-8B frame load of bytes [lo, hi) overlapping tracked 8B words in `fm`.
# local
def xav_a64_csp_load_ov_tok(fm: dict[Any, Any], lo: int, hi: int, vt, gcs: dict[Any, Any]) -> Any:
    return al_map_fold((lambda acc, k, t1: (sym("stale") if al_eq(acc, sym("stale")) else ((sym("stale") if al_eq(t1, sym("stale")) else (sym("dp") if al_truthy(xav_a64_csp_ptr_src_p(t1, vt, gcs)) else acc)) if ((k < hi) and (al_wrap((k + 8)) > lo)) else acc))), None, fm)

# State after load `ins` at `j` through a frame base of offset `o`: 8-byte X and D loads copy their word's token;
# non-8B frame loads overlapping a stale or pointer-bearing tracked frame word propagate `stale` or `(dp . j)`, else fresh.
# local
def xav_a64_csp_step_load(st: list[Any], ins: list[Any], j: int, o: int, cx: list[Any]) -> list[Any]:
    op = head(ins)
    ls = xav_a64_csp_load_span(ins)
    w = al_wrap((o + head(tail(ls))))
    wt = (lambda k: al_map_get_or(al_at(st, 64), k, ([sym("f"), j, 0] if (k >= 16) else al_at(st, 65))))
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")):
        return xav_a64_csp_gset(st, xav_i1(ins), wt(w))
    elif al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-d")):
        return map_put(st, al_wrap((32 + xav_i1(ins))), wt(w))
    elif al_equal(__xar_case_k, sym("ldp-off")):
        return xav_a64_csp_gset(xav_a64_csp_gset(st, xav_i1(ins), wt(w)), xav_i2(ins), wt(al_wrap((w + 8))))
    elif al_equal(__xar_case_k, sym("ldp-d-off")):
        return map_put(map_put(st, al_wrap((32 + xav_i1(ins))), wt(w)), al_wrap((32 + xav_i2(ins))), wt(al_wrap((w + 8))))
    else:
        wm = xav_a64_gpr_write_mask(ins)
        fm = xav_a64_fp_dest_mask(ins)
        ov = xav_a64_csp_load_ov_tok(al_at(st, 64), w, al_wrap((w + tail(tail(ls)))), al_at(cx, 2), al_at(cx, 6))
        if al_eq(ov, sym("stale")):
            return xav_a64_csp_fresh_loop(
                xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, sym("stale")),
                fm,
                0,
                32,
                32,
                sym("stale")
            )
        else:
            return xav_a64_csp_write_fresh(st, wm, fm, j, 0, al_eq(ov, sym("dp")))

# True when `ins` provably extracts only small non-pointer scalar bits (low <=8-bit mask/bitfield, `clz`, or `crc32c*`).
# local
def xav_a64_csp_non_ptr_op_p(ins: list[Any]) -> bool:
    op = head(ins)
    if al_truthy(member(op, [sym("clz"), sym("crc32cb"), sym("crc32ch"), sym("crc32cw"), sym("crc32cx")])):
        return True
    elif al_truthy(member(op, [sym("and-bm"), sym("and-bm0")])):
        return (
            (
                (al_bool((xav_i4(ins) >= 0)) and al_bool((xav_i4(ins) <= 7)))
                if al_truthy(fixnump(xav_i4(ins)))
                else None
            )
            if al_equal(xav_i3(ins), 0)
            else None
        )
    elif al_truthy(member(op, [sym("ubfm"), sym("sbfm")])):
        return (
            (
                (al_bool((xav_i3(ins) <= xav_i4(ins))) and al_bool((al_wrap((xav_i4(ins) - xav_i3(ins))) <= 7)))
                if al_truthy(fixnump(xav_i4(ins)))
                else None
            )
            if al_truthy(fixnump(xav_i3(ins)))
            else None
        )
    else:
        return None

# Stale any explicit ALU-derived pointer `(dp . N)` in root registers `[r, e)` at a safepoint.
# local
def xav_a64_csp_stale_dp_regs(st: list[Any], r: int, e: int) -> list[Any]:
    if (r >= e):
        return st
    elif (pairp(al_at(st, r)) and al_eq(head(al_at(st, r)), sym("dp"))):
        return xav_a64_csp_stale_dp_regs(map_put(st, r, sym("stale")), al_wrap((r + 1)), e)
    else:
        return xav_a64_csp_stale_dp_regs(st, al_wrap((r + 1)), e)

# True when token `x` can hold a GC-managed heap pointer that becomes stale if kept outside roots/GC slots across a
# safepoint (`gcok`, entry root `(e . 19..22)`, a derived pointer `dp`/`(dp . N)`, a `val` token, or a `csel` with any
# such operand).
# local
def xav_a64_csp_stale_tok_p(x, vt: dict[Any, Any], raw: dict[Any, Any]) -> bool:
    if (al_eq(x, sym("gcok")) or al_eq(x, sym("eroot")) or al_truthy(xav_a64_csp_dp_tok_p(x))):
        return True
    elif (pairp(x) and al_eq(head(x), sym("e")) and (tail(x) >= 19) and (tail(x) <= 22)):
        return True
    elif (pairp(x) and al_eq(head(x), sym("csel"))):
        return al_or(
            xav_a64_csp_stale_tok_p(nth(1, x), vt, raw),
            lambda: xav_a64_csp_stale_tok_p(nth(2, x), vt, raw)
        )
    else:
        return xav_a64_csp_val_tok_p(x, vt, raw)

# Map of label ids defined inside `v[k, ce)` to their instruction index, so cold-tail exit reachability resolves
# internal forward and backward branches.
# local
def xav_a64_csp_cold_lbls(v: list[Any], k: int, ce: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (k >= ce):
        return m
    elif al_eq(head(al_at(v, k)), sym("lbl")):
        return xav_a64_csp_cold_lbls(v, al_wrap((k + 1)), ce, map_put(m, xav_i1(al_at(v, k)), k))
    else:
        return xav_a64_csp_cold_lbls(v, al_wrap((k + 1)), ce, m)

# Worklist reachability over cold tail `v[j+1, ce)` after a cold safepoint: attaches an `avail` watch for `res-live`
# at every reachable exiting branch (`b`/`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` outside `[j+1, ce)`), `ret`, `br`, and on
# fallthrough past `ce - 1`, following internal branches in `il` in either direction.
# local
def xav_a64_csp_cold_exits(v: list[Any], ce: int, il: dict[Any, Any], wl: list[Any], vis: dict[Any, Any], res_live: list[Any], w: dict[Any, Any]) -> dict[Any, Any]:
    if (wl is None):
        return w
    else:
        k = head(wl)
        rest = tail(wl)
        if (k >= ce):
            wk = al_wrap((-2 - al_wrap((ce - 1))))
            return xav_a64_csp_cold_exits(v, ce, il, rest, map_put(vis, ce, True), res_live, (
                w
                if (ce in vis)
                else map_put(w, wk, cons(cons(sym("avail"), res_live), al_map_get_or(w, wk, None)))
            ))
        elif (k in vis):
            return xav_a64_csp_cold_exits(v, ce, il, rest, vis, res_live, w)
        else:
            ins = al_at(v, k)
            op = head(ins)
            vis1 = map_put(vis, k, True)
            if al_eq(op, sym("brk")):
                return xav_a64_csp_cold_exits(v, ce, il, rest, vis1, res_live, w)
            elif al_truthy(member(op, [sym("ret"), sym("br")])):
                return xav_a64_csp_cold_exits(v, ce, il, rest, vis1, res_live, map_put(w, k, cons(cons(sym("avail"), res_live), al_map_get_or(w, k, None))))
            elif al_truthy(xav_a64_csp_br_p(ins)):
                tgt = xav_a64_csp_br_tgt(ins)
                int_p = (al_bool((not (tgt is None))) and al_bool((tgt in il)))
                wl1 = (cons(il.get(tgt), rest) if al_truthy(int_p) else rest)
                wl2 = (wl1 if al_truthy(xav_a64_csp_uncond_p(ins)) else cons(al_wrap((k + 1)), wl1))
                w1 = (
                    w
                    if al_truthy(int_p)
                    else map_put(w, k, cons(cons(sym("avail"), res_live), al_map_get_or(w, k, None)))
                )
                return xav_a64_csp_cold_exits(v, ce, il, wl2, vis1, res_live, w1)
            else:
                return xav_a64_csp_cold_exits(v, ce, il, cons(al_wrap((k + 1)), rest), vis1, res_live, w)

# Add cold-tail rejoin `avail` watches when safepoint `j` lies inside cold range `(cs ce)` of `(bid, idx)`: every live
# value in `lc` (plus any live result of `res`) must still be held at every exit/rejoin reachable from `j` in `(j, ce)`.
# local
def xav_a64_csp_cold_watch(v: list[Any], cm_cold: dict[Any, Any], bid: int, idx: int, j: int, lc: list[Any], res: list[Any], lco: list[Any], iv: list[Any], ni: int, al: dict[Any, Any], w: dict[Any, Any]) -> dict[Any, Any]:
    cr = al_map_get_or(cm_cold, xav_a64_csp_pk(bid, idx), None)
    if (not (pairp(cr) and (j >= nth(0, cr)) and (j < nth(1, cr)))):
        return w
    else:
        ce = nth(1, cr)
        res_live = xav_list_fold(
            (lambda acc, r: (
                cons(r, acc)
                if (al_truthy(member(r, lco)) or
                    al_truthy(xav_a64_csp_used_in_blk_p(iv, al_wrap((idx + 1)), ni, al, r)))
                else acc
            )),
            lc,
            res
        )
        if (res_live is None):
            return w
        else:
            return xav_a64_csp_cold_exits(v, ce, xav_a64_csp_cold_lbls(v, al_wrap((j + 1)), ce, {}), [al_wrap((j + 1))], {}, res_live, w)

# True when canonical root `rt` is read by some AIR instruction in `iv[p, ni)`.
# local
def xav_a64_csp_used_in_blk_p(iv: list[Any], p: int, ni: int, al: dict[Any, Any], rt: str) -> bool:
    if (p >= ni):
        return None
    elif al_truthy(xav_list_fold(
        (lambda hit, nm: (hit if al_truthy(hit) else al_equal(xav_a64_csp_root(al, nm, 16), rt))),
        None,
        xav_a64_csp_uses(al_at(iv, p), None)
    )):
        return True
    else:
        return xav_a64_csp_used_in_blk_p(iv, al_wrap((p + 1)), ni, al, rt)

# True when `specs` contains any `(k . _)` constant edge-argument spec.
# local
def xav_a64_csp_specs_has_k_p(specs: list[Any]) -> bool:
    if (specs is None):
        return None
    elif (pairp(head(specs)) and al_eq(head(head(specs)), sym("k"))):
        return True
    else:
        return xav_a64_csp_specs_has_k_p(tail(specs))

# True when `csel` operand `op` is a definite wrong operand for `specs`: a constant `(k . _)` or a non-`tag0` GC `val`
# token that does not match any spec in `specs` (ignores imprecise join tokens and `i64`/`tag0` shrink-wrap aliases).
# local
def xav_a64_csp_def_wrong_sel_op_p(op, specs: list[Any], gcs: dict[Any, Any]) -> bool:
    return (
        al_bool((not al_truthy(xav_a64_csp_sel_op_ok_p(op, specs, gcs))))
        if al_truthy((
            True
            if (pairp(op) and al_eq(head(op), sym("k")))
            else (
                (
                    al_bool((not al_truthy(xav_a64_csp_tag0_p(op, gcs))))
                    if al_truthy(xav_a64_csp_gc_safe_p(op, gcs))
                    else None
                )
                if pairp(xav_a64_csp_tnames(op))
                else None
            )
        ))
        else None
    )

# True when some pure-variable `(sl (sel . specs) . _)` entry in `ch` proves `tok` = `(csel op1 op2)` has a definite
# wrong operand (constant or non-`tag0` `val` not in `specs`).
# local
def xav_a64_csp_chain_wrong_sel_p(sl: int, tok, ch: list[Any], gcs: dict[Any, Any]) -> bool:
    if (ch is None):
        return None
    elif al_truthy(xav_a64_csp_pairs_wrong_sel_p(sl, tok, head(ch), gcs)):
        return True
    else:
        return xav_a64_csp_chain_wrong_sel_p(sl, tok, tail(ch), gcs)

# True when `pairs` has a pure-variable `(sl (sel . specs) . (w . tp))` entry (where `tp` is a heap-pointer `val` in
# `gcs`, not `tag0`/`b1`, and `specs` has no `(k . _)`) that proves `tok` = `(csel op1 op2)` has a definite wrong operand.
# local
def xav_a64_csp_pairs_wrong_sel_p(sl: int, tok, pairs: list[Any], gcs: dict[Any, Any]) -> bool:
    if (pairs is None):
        return None
    elif (al_truthy(fixnump(head(head(pairs)))) and
        al_num_eq(head(head(pairs)), sl) and
        pairp(head(tail(head(pairs)))) and
        al_eq(head(head(tail(head(pairs)))), sym("sel")) and
        pairp(tail(tail(head(pairs)))) and
        al_eq(al_map_get_or(gcs, tail(tail(tail(head(pairs)))), None), True) and
        al_truthy((
            lambda specs:
                (
                    (
                        al_or(
                            xav_a64_csp_def_wrong_sel_op_p(nth(1, tok), specs, gcs),
                            lambda: xav_a64_csp_def_wrong_sel_op_p(nth(2, tok), specs, gcs)
                        )
                        if (not al_truthy(xav_a64_csp_sel_match_p(tok, specs, gcs)))
                        else None
                    )
                    if (not al_truthy(xav_a64_csp_specs_has_k_p(specs)))
                    else None
                )
        )(tail(head(tail(head(pairs))))))):
        return True
    else:
        return xav_a64_csp_pairs_wrong_sel_p(sl, tok, tail(pairs), gcs)

# Clobber register `sl` in `r0` when `ins` is `(csel sl ...)` for a pure-variable heap-`val` `(sl (sel . specs) . (w . tp))`
# merge edge in `ch` and pre-rename `o1[sl]` holds a `(csel ...)` with a definite wrong operand.
# local
def xav_a64_csp_bad_sel_clob_ins(o1: list[Any], r0: list[Any], ins, ch: list[Any], gcs: dict[Any, Any]) -> list[Any]:
    if (pairp(ins) and
        al_eq(head(ins), sym("csel")) and
        al_truthy(fixnump(xav_i1(ins))) and
        (xav_i1(ins) >= 0) and
        (xav_i1(ins) < 31)):
        sl = xav_i1(ins)
        tok = al_at(o1, sl)
        if (pairp(tok) and
            al_eq(head(tok), sym("csel")) and
            al_truthy(xav_a64_csp_chain_wrong_sel_p(sl, tok, ch, gcs))):
            return map_put(r0, sl, sym("clob"))
        else:
            return r0
    else:
        return r0

# Clobber register `sl` in `r0` if predecessor `p`'s last non-branch instruction is a wrong-operand `(csel sl ...)` for
# a pure-variable heap-`val` merge edge in `ch`.
# local
def xav_a64_csp_bad_sel_clob(o1: list[Any], r0: list[Any], v: list[Any], cfg: list[Any], p: int, ch: list[Any], gcs: dict[Any, Any]) -> list[Any]:
    ps = al_at(al_at(cfg, 0), p)
    pe = al_at(al_at(cfg, 1), p)
    k = (
        al_wrap((pe - 2))
        if ((pe > ps) and al_truthy(xav_a64_csp_br_p(al_at(v, al_wrap((pe - 1))))))
        else al_wrap((pe - 1))
    )
    if (k >= ps):
        return xav_a64_csp_bad_sel_clob_ins(o1, r0, al_at(v, k), ch, gcs)
    else:
        return r0

# Propagate known constant machine words from `cm` to block parameters whose incoming edge arguments all resolve to the
# exact same fixnum constant `K` (2 sweeps via prebuilt incoming-edge map).
# local
def xav_a64_csp_const_phis(af: list[Any], cm: dict[Any, Any]) -> dict[Any, Any]:
    pm = xav_a64_csp_in_edges_map(al_at(af, 7), 0, al_at(af, 6), {})
    return xav_a64_csp_const_phis_sweep(af, pm, xav_a64_csp_const_phis_sweep(af, pm, cm, 0, al_at(af, 6)), 0, al_at(af, 6))

# One sweep of xav-a64-csp-const-phis over blocks `[bi, nb)`.
# local
def xav_a64_csp_const_phis_sweep(af: list[Any], pm: dict[Any, Any], cm: dict[Any, Any], bi: int, nb: int) -> dict[Any, Any]:
    if (bi >= nb):
        return cm
    else:
        ps = al_at(al_at(al_at(af, 10), bi), 2)
        ies = al_map_get_or(pm, bi, None)
        return xav_a64_csp_const_phis_sweep(af, pm, (cm if ((ps is None) or (ies is None)) else xav_a64_csp_const_blk_phis(ies, cm, ps, 0)), al_wrap((bi + 1)), nb)

# Check each block parameter of `ps` at index `pi` against incoming edge-arg lists `ies`: if all non-self incoming args
# map to the same fixnum constant `K` in `cm`, bind the parameter to `K` in `cm`.
# local
def xav_a64_csp_const_blk_phis(ies: list[Any], cm: dict[Any, Any], ps: list[Any], pi: int) -> dict[Any, Any]:
    if (ps is None):
        return cm
    else:
        pnm = head(head(ps))
        cm1 = (
            cm
            if (pnm in cm)
            else (
                lambda kw:
                    (map_put(cm, pnm, kw) if al_truthy(fixnump(kw)) else cm)
            )(xav_list_fold(
                    (lambda acc, as_: (
                        sym("bad")
                        if al_eq(acc, sym("bad"))
                        else (
                            lambda a:
                                (
                                    lambda an:
                                        (
                                            lambda v:
                                                (acc if al_equal(an, pnm) else (sym("bad") if (not al_truthy(fixnump(v))) else (v if al_eq(acc, sym("none")) else (acc if al_num_eq(acc, v) else sym("bad")))))
                                        )((al_map_get_or(cm, an, None) if symbolp(a) else None))
                                )((str(a) if symbolp(a) else ""))
                        )((nth(pi, as_) if (pairp(as_) and (pi < xav_list_len(as_))) else None))
                    )),
                    sym("none"),
                    ies
                ))
        )
        return xav_a64_csp_const_blk_phis(ies, cm1, tail(ps), al_wrap((pi + 1)))

# Exact tagged machine word of a constant AIR instruction `pi` (`(h.const (i N))` -> `N << 3`, `nil` -> `7`, `t` ->
# `15`), or `t` for any other constant.
# local
def xav_a64_csp_const_word(pi: list[Any]) -> Any:
    if (al_equal(nth(1, pi), "h.const") and pairp(nth(2, pi))):
        arg = nth(0, nth(2, pi))
        if (pairp(arg) and al_equal(xav_a64_csp_head(arg), "i") and al_truthy(fixnump(nth(1, arg)))):
            return al_wrap((nth(1, arg) << 3))
        elif (arg is None):
            return 7
        elif al_eq(arg, True):
            return 15
        else:
            return True
    else:
        return True

# True when AIR instruction `pi` produces a tag-000 word (`(l.shl _ (i k))` with `k >= 3`, or `(l.and _ (i -8))`).
# local
def xav_a64_csp_air_tag0_p(pi: list[Any]) -> bool:
    op = nth(1, pi)
    args = nth(2, pi)
    return (
        (
            (
                (
                    (
                        (
                            (al_equal(op, "l.shl") and al_bool((nth(1, nth(1, args)) >= 3))) or
                            (al_equal(op, "l.and") and al_bool(al_num_eq((nth(1, nth(1, args)) & 7), 0)))
                        )
                        if al_truthy(fixnump(nth(1, nth(1, args))))
                        else None
                    )
                    if al_equal(xav_a64_csp_head(nth(1, args)), "i")
                    else None
                )
                if pairp(nth(1, args))
                else None
            )
            if al_num_eq(xav_list_len(args), 2)
            else None
        )
        if pairp(args)
        else None
    )

# Propagate tag-000 (`b1`) through pure integer arithmetic and block parameters (phis whose non-self incoming args are
# all tag-000) in `af`, `rounds` sweeps.
# local
def xav_a64_csp_tag0_prop(af: list[Any], eqv: dict[Any, Any], m: dict[Any, Any], rounds: int) -> dict[Any, Any]:
    pm = xav_a64_csp_in_edges_map(al_at(af, 7), 0, al_at(af, 6), {})
    return xav_a64_csp_tag0_prop_loop(af, eqv, pm, m, rounds)

# Build map `target-bid -> list of incoming edge-arg lists` in O(nb + E).
# local
def xav_a64_csp_in_edges_map(succs: list[Any], u: int, nb: int, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (u >= nb):
        return pm
    else:
        return xav_a64_csp_in_edges_map(succs, al_wrap((u + 1)), nb, xav_list_fold(
            (lambda m, e: map_put(m, head(e), cons(tail(e), al_map_get_or(m, head(e), None)))),
            pm,
            al_at(succs, u)
        ))

# Sweep loop of xav-a64-csp-tag0-prop with prebuilt incoming-edge map `pm`.
# local
def xav_a64_csp_tag0_prop_loop(af: list[Any], eqv: dict[Any, Any], pm: dict[Any, Any], m: dict[Any, Any], rounds: int) -> dict[Any, Any]:
    if (rounds <= 0):
        return m
    else:
        m1 = xav_list_fold(
            (lambda acc, b: xav_list_fold(
                (lambda m2, pi: (
                    map_put(m2, xav_a64_csp_root(eqv, head(head(nth(0, pi))), 16), sym("tag0"))
                    if (pairp(nth(0, pi)) and
                        pairp(head(nth(0, pi))) and
                        al_truthy(xav_a64_csp_air_tag0_op_p(pi, eqv, m2)))
                    else m2
                )),
                acc,
                al_at(b, 3)
            )),
            m,
            al_at(af, 1)
        )
        m2 = xav_a64_csp_tag0_phis(af, eqv, pm, m1, 0, al_at(af, 6))
        return xav_a64_csp_tag0_prop_loop(af, eqv, pm, m2, al_wrap((rounds - 1)))

# Mark every block parameter of blocks `[bi, nb)` in `af` whose incoming edge arguments (ignoring self-edges) are all
# proven tag-000 under `eqv` and `m` as `b1`.
# local
def xav_a64_csp_tag0_phis(af: list[Any], eqv: dict[Any, Any], pm: dict[Any, Any], m: dict[Any, Any], bi: int, nb: int) -> dict[Any, Any]:
    if (bi >= nb):
        return m
    else:
        ps = al_at(al_at(al_at(af, 10), bi), 2)
        ies = al_map_get_or(pm, bi, None)
        return xav_a64_csp_tag0_phis(af, eqv, pm, (m if ((ps is None) or (ies is None)) else xav_a64_csp_tag0_blk_phis(eqv, ies, m, ps, 0)), al_wrap((bi + 1)), nb)

# Check each block parameter at index `pi` against incoming edge-arg lists `ies` and mark its canonical root as `b1`
# when all non-self incoming args are tag-000.
# local
def xav_a64_csp_tag0_blk_phis(eqv: dict[Any, Any], ies: list[Any], m: dict[Any, Any], ps: list[Any], pi: int) -> dict[Any, Any]:
    if (ps is None):
        return m
    else:
        pnm = xav_a64_csp_root(eqv, head(head(ps)), 16)
        m1 = (
            m
            if al_eq(al_map_get_or(m, pnm, None), sym("tag0"))
            else (
                lambda ok:
                    (map_put(m, pnm, sym("tag0")) if al_truthy(ok) else m)
            )(xav_list_fold(
                    (lambda acc, as_: (
                        None
                        if (not al_truthy(acc))
                        else (
                            lambda a:
                                (
                                    lambda ar:
                                        (True if (symbolp(a) and al_equal(ar, pnm)) else xav_a64_csp_arg_tag0_p(a, eqv, m))
                                )((xav_a64_csp_root(eqv, str(a), 16) if symbolp(a) else ""))
                        )((nth(pi, as_) if (pairp(as_) and (pi < xav_list_len(as_))) else None))
                    )),
                    True,
                    ies
                ))
        )
        return xav_a64_csp_tag0_blk_phis(eqv, ies, m1, tail(ps), al_wrap((pi + 1)))

# True when AIR operand `a` is proven tag-000 under `eqv` and `m` (an `(i k)` multiple of 8, or a `tag0`-marked var).
# local
def xav_a64_csp_arg_tag0_p(a, eqv: dict[Any, Any], m: dict[Any, Any]) -> bool:
    if (pairp(a) and al_equal(xav_a64_csp_head(a), "i") and al_truthy(fixnump(nth(1, a)))):
        return al_bool(al_num_eq((nth(1, a) & 7), 0))
    elif symbolp(a):
        return al_eq(al_map_get_or(m, xav_a64_csp_root(eqv, str(a), 16), None), sym("tag0"))
    else:
        return None

# True when AIR instruction `pi` produces a tag-000 word given known tag-000 map `m`.
# local
def xav_a64_csp_air_tag0_op_p(pi: list[Any], eqv: dict[Any, Any], m: dict[Any, Any]) -> bool:
    op = nth(1, pi)
    args = nth(2, pi)
    if al_truthy(xav_a64_csp_air_tag0_p(pi)):
        return True
    elif (not (pairp(args) and al_num_eq(xav_list_len(args), 2))):
        return None
    elif al_truthy(member(op, ["l.add", "l.sub", "l.add.ovf", "l.sub.ovf", "l.or", "l.xor"])):
        return (
            xav_a64_csp_arg_tag0_p(nth(1, args), eqv, m)
            if al_truthy(xav_a64_csp_arg_tag0_p(nth(0, args), eqv, m))
            else None
        )
    elif al_equal(op, "l.mul"):
        return al_or(
            xav_a64_csp_arg_tag0_p(nth(0, args), eqv, m),
            lambda: xav_a64_csp_arg_tag0_p(nth(1, args), eqv, m)
        )
    else:
        return None

# If block `b` has a single AIR predecessor `p` (from `af[7]`) that has a direct edge to `bid`, return `p -> bid`'s
# rename chain, else nil (handles a peephole hoisting an instruction from `b` ahead of `p`'s branch to `bid`).
# local
def xav_a64_csp_pred_edge_ren(ax: list[Any], b: int, bid: int) -> list[Any]:
    if al_num_eq(b, bid):
        return None
    else:
        af = al_at(ax, 0)
        nb = al_at(af, 6)
        ps = xav_a64_csp_air_preds(al_at(af, 7), b, 0, nb, None)
        if (pairp(ps) and (tail(ps) is None)):
            es = al_at(al_at(af, 7), head(ps))
            if pairp(xav_a64_csp_alist(bid, es)):
                return [xav_a64_csp_edges_ren(ax, es, bid)]
            else:
                return None
        else:
            return None

# AIR predecessor block ids of `target` in `succs[i, nb)`, onto `acc`.
# local
def xav_a64_csp_air_preds(succs: list[Any], target: int, i: int, nb: int, acc: list[Any]) -> list[Any]:
    if (i >= nb):
        return acc
    elif pairp(xav_a64_csp_alist(target, al_at(succs, i))):
        return xav_a64_csp_air_preds(succs, target, al_wrap((i + 1)), nb, cons(i, acc))
    else:
        return xav_a64_csp_air_preds(succs, target, al_wrap((i + 1)), nb, acc)

# True when `(str-x 16 31 0)` at `j` is the backend's 6-instruction far-offset scratch-save sequence
# `(sub-i 31 31 16); (str-x 16 31 0); (sub-i/sub-i12 16 29 ...); (str-x _ 16 0); (ldr-x 16 31 0); (add-i 31 31 16)`.
# local
def xav_a64_csp_far_x16_save_p(v: list[Any], j: int) -> bool:
    n = al_len(v)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_equal(xav_i2(al_at(v, al_wrap((j + 2)))), 16) and
                                        (
                                            al_equal(al_at(v, al_wrap((j + 3))), [sym("ldr-x"), 16, 31, 0]) and
                                            al_equal(al_at(v, al_wrap((j + 4))), [sym("add-i"), 31, 31, 16])
                                        )
                                    )
                                    if al_truthy(member(
                                        head(al_at(v, al_wrap((j + 2)))),
                                        [
                                            sym("str-x"),
                                            sym("stur-x"),
                                            sym("str-d"),
                                            sym("stur-d"),
                                            sym("str-w"),
                                            sym("stur-w"),
                                            sym("str-b"),
                                            sym("stur-b"),
                                            sym("str-h"),
                                            sym("stur-h")
                                        ]
                                    ))
                                    else None
                                )
                                if al_equal(xav_i2(al_at(v, al_wrap((j + 1)))), 29)
                                else None
                            )
                            if al_equal(xav_i1(al_at(v, al_wrap((j + 1)))), 16)
                            else None
                        )
                        if al_truthy(member(head(al_at(v, al_wrap((j + 1)))), [sym("sub-i"), sym("sub-i12")]))
                        else None
                    )
                    if al_equal(al_at(v, j), [sym("str-x"), 16, 31, 0])
                    else None
                )
                if al_equal(al_at(v, al_wrap((j - 1))), [sym("sub-i"), 31, 31, 16])
                else None
            )
            if (al_wrap((j + 4)) < n)
            else None
        )
        if (j > 0)
        else None
    )

# True when `(ldr-x 16 31 0)` at `j` is the matching scratch reload of xav-a64-csp-far-x16-save-p.
# local
def xav_a64_csp_far_x16_reload_p(v: list[Any], j: int) -> bool:
    return (xav_a64_csp_far_x16_save_p(v, al_wrap((j - 3))) if (j >= 3) else None)

# State after a load `ins` at `j` through an unknown-offset frame base `fpu`: never propagates `fpu` to the loaded
# word; propagates `stale` if any tracked frame slot (< 1000000) is stale, `(dp . j)` if any is pointer-bearing, else fresh.
# local
def xav_a64_csp_step_fpu_load(st: list[Any], ins: list[Any], j: int, cx: list[Any]) -> list[Any]:
    wm = xav_a64_gpr_write_mask(ins)
    fm_d = xav_a64_fp_dest_mask(ins)
    ov = al_map_fold((lambda acc, k, t1: (acc if (al_eq(acc, sym("stale")) or (k >= 1000000)) else (sym("stale") if al_eq(t1, sym("stale")) else (sym("dp") if al_truthy(xav_a64_csp_ptr_src_p(t1, al_at(cx, 2), al_at(cx, 6))) else acc)))), None, al_at(st, 64))
    if al_eq(ov, sym("stale")):
        return xav_a64_csp_fresh_loop(
            xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, sym("stale")),
            fm_d,
            0,
            32,
            32,
            sym("stale")
        )
    else:
        return xav_a64_csp_write_fresh(st, wm, fm_d, j, 0, al_eq(ov, sym("dp")))

# `'clob` or `'stale` if any 8-byte TC extra-argument word overlapping `[lo, hi)` holds it, else nil.
# local
def xav_a64_csp_tc_ov_tok(fm: dict[Any, Any], lo: int, hi: int, def__2) -> Any:
    if (lo >= hi):
        return None
    else:
        k = xav_a64_csp_tc_key((lo & -8))
        t1 = (al_map_get_or(fm, k, def__2) if (k >= 0) else None)
        rest = xav_a64_csp_tc_ov_tok(fm, al_wrap(((lo & -8) + 8)), hi, def__2)
        if (al_eq(t1, sym("clob")) or al_eq(rest, sym("clob"))):
            return sym("clob")
        elif (al_eq(t1, sym("stale")) or al_eq(rest, sym("stale"))):
            return sym("stale")
        else:
            return None

# State after a load `ins` at `j` from the thread-context extra-argument area `[x28 + 512 .. 8704)`: reads tracked TC
# words or the post-call TC default at key 1000000 (`stale` / `clob` after a call, `unk` before).
# local
def xav_a64_csp_step_tc_load(st: list[Any], ins: list[Any], j: int, lo: int, hi: int) -> list[Any]:
    op = head(ins)
    fm = al_at(st, 64)
    def__2 = al_map_get_or(fm, 1000000, sym("unk"))
    k = xav_a64_csp_tc_key(lo)
    if (al_truthy(member(op, [sym("ldr-x"), sym("ldur-x"), sym("ldar-x"), sym("ldaxr-x")])) and
        (k >= 0)):
        return xav_a64_csp_gset(st, xav_i1(ins), al_map_get_or(fm, k, def__2))
    elif (al_truthy(member(op, [sym("ldr-d"), sym("ldur-d")])) and (k >= 0)):
        return map_put(st, al_wrap((32 + xav_i1(ins))), al_map_get_or(fm, k, def__2))
    elif (al_eq(op, sym("ldp-off")) and (k >= 0)):
        return xav_a64_csp_gset(
            xav_a64_csp_gset(st, xav_i1(ins), al_map_get_or(fm, k, def__2)),
            xav_i2(ins),
            al_map_get_or(fm, al_wrap((k + 8)), def__2)
        )
    elif (al_eq(op, sym("ldp-d-off")) and (k >= 0)):
        return map_put(map_put(st, al_wrap((32 + xav_i1(ins))), al_map_get_or(fm, k, def__2)), al_wrap((32 + xav_i2(ins))), al_map_get_or(fm, al_wrap((k + 8)), def__2))
    else:
        wm = xav_a64_gpr_write_mask(ins)
        fm_d = xav_a64_fp_dest_mask(ins)
        ov = xav_a64_csp_tc_ov_tok(fm, lo, hi, def__2)
        if al_truthy(member(ov, [sym("clob"), sym("stale")])):
            return xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, ov), fm_d, 0, 32, 32, ov)
        else:
            return xav_a64_csp_write_fresh(st, wm, fm_d, j, 0, None)

# True for a thread-context address token `(tc . OFF)` or `tcu`.
# local
def xav_a64_csp_tc_tok_p(x) -> bool:
    return (al_eq(x, sym("tcu")) or (pairp(x) and al_eq(head(x), sym("tc"))))

# True when a GPR of mask `m` (from `r`) holds a thread-context address token.
# local
def xav_a64_csp_mask_tc_p(st: list[Any], m: int, r: int) -> bool:
    if (r >= 31):
        return None
    elif ((not al_num_eq((m & xav_bit(r)), 0)) and al_truthy(xav_a64_csp_tc_tok_p(al_at(st, r)))):
        return True
    else:
        return xav_a64_csp_mask_tc_p(st, m, al_wrap((r + 1)))

# True when register `r` (`sp-p`: 31 is sp, else xzr) or its token in `st` is a frame, stack, or TC address.
# local
def xav_a64_csp_addr_reg_p(st: list[Any], r: Any, sp_p: bool) -> bool:
    return (
        (
            True
            if al_num_eq(r, 29)
            else (
                True
                if al_num_eq(r, 28)
                else al_or(
                    (al_bool(al_num_eq(r, 31)) if al_truthy(sp_p) else None),
                    lambda: (
                        lambda t1:
                            al_or(xav_a64_csp_frame_tok_p(t1), lambda: xav_a64_csp_tc_tok_p(t1))
                    )(xav_a64_csp_gtok(st, r, sp_p))
                )
            )
        )
        if al_truthy(fixnump(r))
        else None
    )

# Diagnostic when a register-offset (`ldr-r*`/`str-r*`) or atomic store (`stlr-*`/`stlxr-*`/LSE) instruction uses a
# frame, stack, or thread-context address register, or nil.
# local
def xav_a64_csp_dyn_addr_err(st: list[Any], ins: list[Any], j: int) -> str | None:
    di = xav_a64_dyn_index(ins)
    dsb = xav_a64_dyn_store_base(ins)
    if ((di >= 0) and
        (al_truthy(xav_a64_csp_addr_reg_p(st, xav_i2(ins), True)) or
            al_truthy(xav_a64_csp_addr_reg_p(st, di, None)))):
        return ("@" + str(j) + ": register-offset memory access through frame/stack/TC")
    elif ((dsb >= 0) and (di < 0) and al_truthy(xav_a64_csp_addr_reg_p(st, dsb, True))):
        return ("@" + str(j) + ": atomic store through frame/stack/TC")
    else:
        return None

# Drop tracked TC extra-argument keys in `[512, 8704)` whose 8-byte word overlaps `[lo, hi)`.
# local
def xav_a64_csp_tc_drop_ov(fm: dict[Any, Any], lo: int, hi: int) -> dict[Any, Any]:
    if (lo >= hi):
        return fm
    else:
        k = xav_a64_csp_tc_key((lo & -8))
        return xav_a64_csp_tc_drop_ov((map_del(fm, k) if ((k >= 0) and (k in fm)) else fm), al_wrap(((lo & -8) + 8)), hi)

# State after a store `ins` to the thread-context extra-argument area `[x28 + lo .. hi)` overlapping `[512, 8704)`:
# tracks 8-byte X/D words (single and pair) and drops overlapped TC keys on partial or other stores.
# local
def xav_a64_csp_step_tc_store(st: list[Any], ins: list[Any], lo: int, hi: int) -> list[Any]:
    op = head(ins)
    fm = al_at(st, 64)
    k = xav_a64_csp_tc_key(lo)
    k2 = xav_a64_csp_tc_key(al_wrap((lo + 8)))
    return map_put(st, 64, (map_put(fm, k, xav_a64_csp_gtok(st, xav_i1(ins), None)) if (al_truthy(member(op, [sym("str-x"), sym("stur-x")])) and (k >= 0)) else (map_put(fm, k, al_at(st, al_wrap((32 + xav_i1(ins))))) if (al_truthy(member(op, [sym("str-d"), sym("stur-d")])) and (k >= 0)) else ((
        lambda m1:
            (map_put(m1, k2, xav_a64_csp_gtok(st, xav_i2(ins), None)) if (k2 >= 0) else m1)
    )(map_put(fm, k, xav_a64_csp_gtok(st, xav_i1(ins), None))) if (al_eq(op, sym("stp-off")) and (k >= 0)) else ((
        lambda m1:
            (map_put(m1, k2, al_at(st, al_wrap((32 + xav_i2(ins))))) if (k2 >= 0) else m1)
    )(map_put(fm, k, al_at(st, al_wrap((32 + xav_i1(ins)))))) if (al_eq(op, sym("stp-d-off")) and (k >= 0)) else xav_a64_csp_tc_drop_ov(fm, lo, hi))))))

# State after a load `ins` at `j` through an unknown-offset TC base `tcu`: propagates `clob`/`stale` if the post-call
# TC default or any tracked TC word (`>= 1000000`) holds it, else fresh.
# local
def xav_a64_csp_step_tcu_load(st: list[Any], ins: list[Any], j: int) -> list[Any]:
    wm = xav_a64_gpr_write_mask(ins)
    fm_d = xav_a64_fp_dest_mask(ins)
    ov = al_map_fold((lambda acc, k, t1: (acc if (al_eq(acc, sym("clob")) or (k < 1000000)) else (sym("clob") if al_eq(t1, sym("clob")) else (sym("stale") if al_eq(t1, sym("stale")) else acc)))), None, al_at(st, 64))
    if al_truthy(member(ov, [sym("clob"), sym("stale")])):
        return xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, ov), fm_d, 0, 32, 32, ov)
    else:
        return xav_a64_csp_write_fresh(st, wm, fm_d, j, 0, None)

# Memory and generic instructions of xav-a64-csp-step-raw: frame stores and loads through a frame address base, the
# 8-byte words of the thread-context extra-argument area (`[x28 + 512 ..]`, kept in the frame map under
# xav-a64-csp-tc-key until a call), register-offset and unknown-base frame/TC accesses, any other write fresh.
# local
def xav_a64_csp_step_mem(st: list[Any], ins: list[Any], j: int, cx: list[Any]) -> list[Any]:
    ss = xav_a64_csp_store_span(ins)
    ls = (None if pairp(ss) else xav_a64_csp_load_span(ins))
    bt = (xav_a64_csp_gtok(st, head(ss), True) if pairp(ss) else (xav_a64_csp_gtok(st, head(ls), True) if pairp(ls) else None))
    fo = (tail(bt) if (pairp(bt) and al_eq(head(bt), sym("f"))) else None)
    tco = (tail(bt) if (pairp(bt) and al_eq(head(bt), sym("tc"))) else (0 if ((pairp(ss) and al_equal(head(ss), 28)) or (pairp(ls) and al_equal(head(ls), 28))) else None))
    di = xav_a64_dyn_index(ins)
    if ((di >= 0) and
        (al_truthy(xav_a64_csp_addr_reg_p(st, xav_i2(ins), True)) or
            al_truthy(xav_a64_csp_addr_reg_p(st, di, None)))):
        return xav_a64_csp_fresh_loop(
            xav_a64_csp_fresh_loop(st, xav_a64_gpr_write_mask(ins), 0, 31, 0, sym("stale")),
            xav_a64_fp_dest_mask(ins),
            0,
            32,
            32,
            sym("stale")
        )
    elif (pairp(ss) and al_truthy(fixnump(fo))):
        return xav_a64_csp_step_store(st, ins, j, fo, cx)
    elif (pairp(ss) and
        al_truthy(fixnump(tco)) and
        (al_wrap((tco + head(tail(ss)))) < 8704) and
        (al_wrap((tco + tail(tail(ss)))) > 512)):
        return xav_a64_csp_step_tc_store(st, ins, al_wrap((tco + head(tail(ss)))), al_wrap((tco + tail(tail(ss)))))
    elif (pairp(ls) and
        al_truthy(fixnump(tco)) and
        (al_wrap((tco + head(tail(ls)))) < 8704) and
        (al_wrap((tco + al_wrap((head(tail(ls)) + tail(tail(ls)))))) > 512)):
        return xav_a64_csp_step_tc_load(st, ins, j, al_wrap((tco + head(tail(ls)))), al_wrap((tco + al_wrap((head(tail(ls)) + tail(tail(ls)))))))
    elif pairp(ss):
        if (al_eq(bt, sym("fpu")) and (not al_equal(ins, [sym("str-x"), 16, 31, 0]))):
            return map_put(st, 64, {})
        else:
            return st
    elif (pairp(ls) and al_truthy(fixnump(fo))):
        return xav_a64_csp_step_load(st, ins, j, fo, cx)
    elif (pairp(ls) and al_eq(bt, sym("fpu"))):
        return xav_a64_csp_step_fpu_load(st, ins, j, cx)
    elif (pairp(ls) and al_eq(bt, sym("tcu"))):
        return xav_a64_csp_step_tcu_load(st, ins, j)
    elif al_truthy(xav_a64_csp_clo_env_load_p(st, ins)):
        return xav_a64_csp_gset(st, xav_i1(ins), sym("gcok"))
    else:
        src = xav_a64_gpr_val_read_mask(ins)
        fsrc = xav_a64_fp_src_mask(ins)
        return xav_a64_csp_write_fresh(
            st,
            xav_a64_gpr_write_mask(ins),
            xav_a64_fp_dest_mask(ins),
            j,
            (0 if pairp(ls) else src),
            (
                al_or(
                    xav_a64_csp_mask_ptr_p(st, src, 0, al_at(cx, 2), al_at(cx, 6)),
                    lambda: xav_a64_csp_fp_mask_ptr_p(st, fsrc, 0, al_at(cx, 2), al_at(cx, 6))
                )
                if (not al_truthy(xav_a64_csp_non_ptr_op_p(ins)))
                else None
            )
        )

# State after `stp-pre rt1 rt2 base imm`: canonical frame prologue `(stp-pre 29 30 31 -2)` resets the frame map,
# keeping TC words; any other `stp-pre` computes `new-base = tadd(base, imm*8)`, records the stored pair into the
# frame map (for `(f . o)`), drops the frame map on `fpu`, or tracks TC extra-arg words for `(tc . o)` / `x28`, then
# writes `new-base` back into `base`.
# local
def xav_a64_csp_step_stp_pre(st: list[Any], ins: list[Any]) -> list[Any]:
    if al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]):
        return map_put(map_put(map_put(st, 31, sym("unk")), 64, xav_a64_csp_tc_words(al_at(st, 64))), 65, sym("undef"))
    else:
        base = xav_i3(ins)
        off = al_wrap((8 * xav_i4(ins)))
        nb = xav_a64_csp_tadd(xav_a64_csp_gtok(st, base, True), off, sym("unk"))
        t1 = xav_a64_csp_gtok(st, xav_i1(ins), None)
        t2 = xav_a64_csp_gtok(st, xav_i2(ins), None)
        tco = (tail(nb) if (pairp(nb) and al_eq(head(nb), sym("tc"))) else (off if al_equal(base, 28) else None))
        s1 = ((
            lambda lo:
                map_put(st, 64, xav_a64_csp_fm_store(
                    al_at(st, 64),
                    lo,
                    al_wrap((lo + 16)),
                    [cons(lo, t1), cons(al_wrap((lo + 8)), t2)]
                ))
        )(tail(nb)) if (pairp(nb) and al_eq(head(nb), sym("f"))) else (map_put(st, 64, {}) if al_eq(nb, sym("fpu")) else ((
            lambda fm:
                (
                    lambda k1:
                        (
                            lambda k2:
                                (
                                    lambda m1:
                                        map_put(st, 64, (map_put(m1, k2, t2) if (k2 >= 0) else m1))
                                )((map_put(fm, k1, t1) if (k1 >= 0) else fm))
                        )(xav_a64_csp_tc_key(al_wrap((tco + 8))))
                )(xav_a64_csp_tc_key(tco))
        )(al_at(st, 64)) if (al_truthy(fixnump(tco)) and (tco < 8704) and (al_wrap((tco + 16)) > 512)) else st)))
        if al_equal(base, 31):
            return map_put(s1, 31, nb)
        elif (al_truthy(fixnump(base)) and (base >= 0) and (base < 31)):
            return xav_a64_csp_gset(s1, base, nb)
        else:
            return s1

# State after `ldp-post rt1 rt2 base imm`: canonical epilogue `(ldp-post 29 30 31 2)` resets the frame map, keeping TC
# words; any other `ldp-post` reads `base` before writeback, loads `rt1`/`rt2` from the tracked frame/TC words (or via
# `fpu`/`tcu` load semantics so post-safepoint pops propagate `stale`/`clob`), and writes `tadd(base, imm*8)` to `base`.
# local
def xav_a64_csp_step_ldp_post(st: list[Any], ins: list[Any], j: int, cx: list[Any]) -> list[Any]:
    if al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]):
        return map_put(map_put(map_put(map_put(map_put(st, 29, cons(sym("f"), 0)), 30, cons(sym("i"), j)), 31, sym("unk")), 64, xav_a64_csp_tc_words(al_at(st, 64))), 65, sym("unk"))
    else:
        base = xav_i3(ins)
        off = al_wrap((8 * xav_i4(ins)))
        b = xav_a64_csp_gtok(st, base, True)
        nb = xav_a64_csp_tadd(b, off, sym("unk"))
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        tco = (tail(b) if (pairp(b) and al_eq(head(b), sym("tc"))) else (0 if al_equal(base, 28) else None))
        s1 = ((
            lambda w, fm, def__2:
                xav_a64_csp_gset(
                    xav_a64_csp_gset(st, r1, al_map_get_or(fm, w, def__2)),
                    r2,
                    al_map_get_or(fm, al_wrap((w + 8)), def__2)
                )
        )(tail(b), al_at(st, 64), al_at(st, 65)) if (pairp(b) and al_eq(head(b), sym("f"))) else (xav_a64_csp_step_fpu_load(st, ins, j, cx) if al_eq(b, sym("fpu")) else ((
            lambda fm:
                (
                    lambda def__2:
                        (
                            lambda k1:
                                (
                                    lambda k2:
                                        xav_a64_csp_gset(
                                            xav_a64_csp_gset(st, r1, (al_map_get_or(fm, k1, def__2) if (k1 >= 0) else cons(sym("i"), j))),
                                            r2,
                                            (al_map_get_or(fm, k2, def__2) if (k2 >= 0) else cons(sym("i"), j))
                                        )
                                )(xav_a64_csp_tc_key(al_wrap((tco + 8))))
                        )(xav_a64_csp_tc_key(tco))
                )(al_map_get_or(fm, 1000000, sym("unk")))
        )(al_at(st, 64)) if (al_truthy(fixnump(tco)) and (tco < 8704) and (al_wrap((tco + 16)) > 512)) else (xav_a64_csp_step_tcu_load(st, ins, j) if al_eq(b, sym("tcu")) else (xav_a64_csp_step_fpu_load(st, ins, j, cx) if al_equal(base, 31) else xav_a64_csp_write_fresh(st, xav_a64_gpr_write_mask(ins), 0, j, 0, None))))))
        if al_equal(base, 31):
            return map_put(s1, 31, nb)
        elif (al_truthy(fixnump(base)) and (base >= 0) and (base < 31)):
            return xav_a64_csp_gset(s1, base, nb)
        else:
            return s1

# Diagnostic for non-canonical `stp-pre` / `ldp-post` through an unknown-offset frame (`fpu`) or TC (`tcu`) base, or
# a non-canonical `ldp-post` reading an uninitialized frame slot below `x29`, or nil.
# local
def xav_a64_csp_pp_err(st: list[Any], ins: list[Any], j: int, nn: int) -> str | None:
    op = head(ins)
    if (al_eq(op, sym("stp-pre")) and (not al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]))):
        nb = xav_a64_csp_tadd(xav_a64_csp_gtok(st, xav_i3(ins), True), al_wrap((8 * xav_i4(ins))), sym("unk"))
        if al_eq(nb, sym("fpu")):
            return ("@" + str(j) + ": store through an x29-derived register of unknown offset")
        elif al_eq(nb, sym("tcu")):
            return ("@" + str(j) + ": store through a thread-context register of unknown offset")
        else:
            return None
    elif (al_eq(op, sym("ldp-post")) and (not al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]))):
        b = xav_a64_csp_gtok(st, xav_i3(ins), True)
        if (al_eq(b, sym("fpu")) and (not al_equal(ins, [sym("ldp-post"), 9, 30, 31, 2]))):
            return ("@" + str(j) + ": load through an x29-derived register of unknown offset")
        elif al_eq(b, sym("tcu")):
            return ("@" + str(j) + ": load through a thread-context register of unknown offset")
        elif (pairp(b) and
            al_eq(head(b), sym("f")) and
            (tail(b) < 0) and
            (al_eq(al_map_get_or(al_at(st, 64), tail(b), al_at(st, 65)), sym("undef")) or
                ((al_wrap((tail(b) + 8)) < 0) and
                    al_eq(al_map_get_or(al_at(st, 64), al_wrap((tail(b) + 8)), al_at(st, 65)), sym("undef"))))):
            return ("@" + str(j) + ": load of " + ("a GC" if al_truthy(xav_a64_csp_in_fp_p(tail(b), nn)) else "a raw") + " frame slot [x29 - " + str(al_wrap((0 - tail(b)))) + "] that no store on some path to it writes")
        else:
            return None
    else:
        return None

# Scan `imap[i+1..min(n,i+6))` for `(movz 1 K 0) ... (bl "rt_alloc_clo")` with no intervening write to `x0`/`x1`;
# returns exact closure arity `K >= 0`, or `-1` (wildcard) if the allocation arity is not statically known.
def xav_a64_sa_alloc_clo_arity(imap: list[Any], i: int, n: int, ar: int) -> int:
    if (i >= n):
        return -1
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_eq(op, sym("bl")) and al_equal(xav_i1(ins), "rt_alloc_clo")):
            return ar
        elif (al_eq(op, sym("movz")) and
            al_equal(xav_i1(ins), 1) and
            al_equal(xav_i3(ins), 0) and
            al_truthy(fixnump(xav_i2(ins)))):
            return xav_a64_sa_alloc_clo_arity(imap, al_wrap((i + 1)), n, xav_i2(ins))
        elif (al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("ret")) or
            (not al_num_eq((xav_a64_gpr_write_mask(ins) & 3), 0))):
            return -1
        else:
            return xav_a64_sa_alloc_clo_arity(imap, al_wrap((i + 1)), n, ar)

# Scan backward up to 16 instructions before an indirect call (`blr`, closure tail `br`, or closure `rt_tail_guard`)
# for the compiler's arity guard `(ldur-x 17 _ 12) (cmp-i 17 K) (bcond "ne" _)` (stopping on any label or call);
# returns exact arity `K >= 0`, or `-1` (unknown -> full `clo-stin` union).
def xav_a64_sa_ind_call_arity(imap: list[Any], j: int, lim: int) -> int:
    if (j < al_wrap((lim + 2))):
        return -1
    else:
        ins = al_at(imap, j)
        if (al_eq(head(ins), sym("bcond")) and al_equal(xav_i1(ins), "ne")):
            p1 = al_at(imap, al_wrap((j - 1)))
            p2 = al_at(imap, al_wrap((j - 2)))
            if (al_eq(head(p1), sym("cmp-i")) and
                al_equal(xav_i1(p1), 17) and
                al_truthy(fixnump(xav_i2(p1))) and
                (xav_i2(p1) >= 0) and
                al_eq(head(p2), sym("ldur-x")) and
                al_equal(xav_i1(p2), 17) and
                al_equal(xav_i3(p2), 12)):
                return xav_i2(p1)
            else:
                return xav_a64_sa_ind_call_arity(imap, al_wrap((j - 1)), lim)
        elif (al_eq(head(ins), sym("lbl")) or al_eq(head(ins), sym("bl")) or al_eq(head(ins), sym("blr"))):
            return -1
        else:
            return xav_a64_sa_ind_call_arity(imap, al_wrap((j - 1)), lim)

# Return the effective `clo-stin` mask for an indirect call of proven arity `ar` (`>= 0`: exact arity `ar` plus wildcard
# `-1` closures; `< 0`: fail-closed union `clo-stin` across all arities).
def xav_a64_sa_cstin_for(clo_stin: int, clo_astin: XaiIntIntMap, ar: int) -> int:
    if (ar < 0):
        return clo_stin
    else:
        return (al_map_get_or(clo_astin, ar, 0) | al_map_get_or(clo_astin, -1, 0))

# Merge closure arity `ar` into `ataken[fn]` (`-1` on conflict / wildcard).
def xav_a64_sa_ataken_put(ataken: dict[Any, Any], fn: str, ar: int) -> dict[Any, Any]:
    if (not (fn in ataken)):
        return map_put(ataken, fn, ar)
    elif al_num_eq(ataken.get(fn), ar):
        return ataken
    else:
        return map_put(ataken, fn, -1)

# Return 2 if block `b` traps (`brk` / `rt_err_*` / `rt_b_error`), 1 if it returns constant `7` (`nil`), else 0.
# local
def xav_a64_sa_blk_ret7_kind(imap: list[Any], i: int, e: int, has7: bool) -> int:
    if (i >= e):
        return 0
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if al_eq(op, sym("ret")):
            if al_truthy(has7):
                return 1
            else:
                return 0
        elif (al_eq(op, sym("brk")) or
            (al_eq(op, sym("bl")) and stringp(xav_i1(ins)) and al_truthy(xav_a64_trap_lbl_p(xav_i1(ins))))):
            return 2
        elif (al_eq(op, sym("movz")) and
            al_equal(xav_i1(ins), 0) and
            al_equal(xav_i2(ins), 7) and
            al_equal(xav_i3(ins), 0)):
            return xav_a64_sa_blk_ret7_kind(imap, al_wrap((i + 1)), e, True)
        elif (al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz"))):
            return 0
        else:
            return xav_a64_sa_blk_ret7_kind(imap, al_wrap((i + 1)), e, (has7 if al_num_eq((xav_a64_gpr_write_mask(ins) & 1), 0) else None))

# Scan `imap[j..lim]` backward for `(movz sr lo 0)` / `(movz sr lo 0) + (movk sr hi 1)` defining register `sr` with no
# intervening write to `sr` or call; returns the exact 48-bit constant or `-281474976710657`.
def xav_a64_sa_find_k48(imap: list[Any], j: int, lim: int, sr: int) -> int:
    if (j < lim):
        return -281474976710657
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if (al_eq(op, sym("movz")) and al_equal(xav_i1(ins), sr) and (xav_i3(ins) <= 2)):
            return al_wrap((xav_i2(ins) << (al_wrap((xav_i3(ins) * 16)) & 63)))
        elif (al_eq(op, sym("movk")) and al_equal(xav_i1(ins), sr) and (xav_i3(ins) <= 2) and (j > lim)):
            p = al_at(imap, al_wrap((j - 1)))
            if (al_eq(head(p), sym("movz")) and al_equal(xav_i1(p), sr) and (xav_i3(p) <= 2)):
                lo = al_wrap((xav_i2(p) << (al_wrap((xav_i3(p) * 16)) & 63)))
                hw = xav_i3(ins)
                return ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63))))
            else:
                return -281474976710657
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            (not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_a64_reg_bit(sr, None)), 0))):
            return -281474976710657
        else:
            return xav_a64_sa_find_k48(imap, al_wrap((j - 1)), lim, sr)

# Return 2 if block `b` traps on `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
# local
def xav_a64_sa_t5_pred_blk_kind(imap: list[Any], bmap: list[Any], l2b: dict[Any, Any], b: int) -> int:
    br = al_at(bmap, b)
    s = head(br)
    e = tail(br)
    i0 = al_wrap((e - 1))
    if (i0 < al_wrap((s + 2))):
        return 0
    else:
        b0 = al_at(imap, i0)
        p1 = al_at(imap, al_wrap((i0 - 1)))
        p2 = al_at(imap, al_wrap((i0 - 2)))
        if (al_eq(head(b0), sym("bcond")) and
            al_equal(xav_i1(b0), "ne") and
            al_eq(head(p1), sym("cmp-i")) and
            al_equal(xav_i2(p1), 5) and
            al_eq(head(p2), sym("and-bm")) and
            al_equal(xav_i1(p2), xav_i1(p1)) and
            al_equal(xav_i2(p2), 0) and
            al_equal(xav_i3(p2), 0) and
            al_equal(xav_i4(p2), 2) and
            al_truthy(xav_a64_sa_no_x0_wr_p(imap, s, al_wrap((i0 - 2))))):
            k = xav_lbl_key(xav_i2(b0))
            if (k in l2b):
                nbr = al_at(bmap, l2b.get(k))
                return xav_a64_sa_blk_ret7_kind(imap, head(nbr), tail(nbr), None)
            else:
                return 0
        else:
            return 0

# Return 2 if `cfg` unconditionally traps when `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
def xav_a64_sa_t5_pred_kind(cfg: list[Any]) -> int:
    if ((not pairp(cfg)) or (nth(2, cfg) < 2)):
        return 0
    else:
        imap = nth(0, cfg)
        bmap = nth(1, cfg)
        l2b = nth(3, cfg)
        k0 = xav_a64_sa_t5_pred_blk_kind(imap, bmap, l2b, 0)
        if (not al_num_eq(k0, 0)):
            return k0
        else:
            br0 = al_at(bmap, 0)
            e0 = tail(br0)
            l0 = al_at(imap, al_wrap((e0 - 1)))
            if ((nth(2, cfg) >= 3) and
                al_eq(head(l0), sym("bcond")) and
                al_equal(xav_i2(l0), "rt_sb_stack_err") and
                al_truthy(xav_a64_sa_no_x0_wr_p(imap, head(br0), e0))):
                return xav_a64_sa_t5_pred_blk_kind(imap, bmap, l2b, 1)
            else:
                return 0

# True when `imap[i..e)` contains no write to `x0` and no call.
# local
def xav_a64_sa_no_x0_wr_p(imap: list[Any], i: int, e: int) -> bool:
    if (i >= e):
        return True
    else:
        ins = al_at(imap, i)
        if (al_eq(head(ins), sym("bl")) or
            al_eq(head(ins), sym("blr")) or
            (not al_num_eq((xav_a64_gpr_write_mask(ins) & 1), 0))):
            return None
        else:
            return xav_a64_sa_no_x0_wr_p(imap, al_wrap((i + 1)), e)

# Scan `imap[j..lim]` backward before `(bl pred)` to find the register `r` copied into `x0` (`mov-rr 0 r`) or from
# `x0` (`mov-rr r 0`) with no intervening write to `x0` or `r`, or `-1`.
def xav_a64_t5_pred_arg_reg(imap: list[Any], j: int, lim: int, wr_m: int) -> int:
    if (j < lim):
        return -1
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if (al_eq(op, sym("mov-rr")) and
            al_equal(xav_i1(ins), 0) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) < 30) and
            al_num_eq((wr_m & xav_bit(xav_i2(ins))), 0)):
            return xav_i2(ins)
        elif (al_eq(op, sym("mov-rr")) and
            al_equal(xav_i2(ins), 0) and
            al_truthy(fixnump(xav_i1(ins))) and
            (xav_i1(ins) >= 0) and
            (xav_i1(ins) < 30) and
            al_num_eq((wr_m & xav_bit(xav_i1(ins))), 0)):
            return xav_i1(ins)
        elif (al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            (not al_num_eq((xav_a64_gpr_write_mask(ins) & 1), 0))):
            return -1
        else:
            return xav_a64_t5_pred_arg_reg(imap, al_wrap((j - 1)), lim, (wr_m | (xav_a64_gpr_write_mask(ins) & 1073741823)))

# True when a stack load `ins` overlaps a stack word carrying `hi`-only static taint (`eslots` bit 16).
def xav_a64_load_reads_hi_p(ins: list[Any], st: list[Any]) -> bool:
    op = head(ins)
    w = xav_a64_load_width(op)
    if (al_num_eq(w, 0) or al_num_eq(al_len(al_at(st, 23)), 0) or (xav_a64_dyn_index(ins) >= 0)):
        return None
    else:
        b = (
            xav_i3(ins)
            if (al_eq(op, sym("ldp-off")) or
                al_eq(op, sym("ldp-post")) or
                al_eq(op, sym("ldp-d-off")) or
                al_eq(op, sym("ldp-q-off")))
            else xav_i2(ins)
        )
        is_stk, boff = xav_a64_stk_base_off(b, st)
        return (
            (
                lambda lo:
                    xav_a64_word_bit_overlap_p(al_at(st, 23), lo, al_wrap((lo + w)), 16)
            )(al_wrap((boff + xav_a64_load_off(ins))))
            if al_truthy(is_stk)
            else None
        )

# Fold the keys of word map `src` (one of `a`/`b`) into `acc` at a CFG join: a bit in `and-m` holds only when it holds
# on both edges (a missing key reads 0), every other bit when it holds on either edge; zero values are dropped. Each
# key's result depends on that key alone, so the unordered zero-allocation map-fold replaces a sorted key list.
def xav_a64_word_merge(src: XaiIntIntMap, a: XaiIntIntMap, b: XaiIntIntMap, and_m: int, acc: XaiIntIntMap) -> XaiIntIntMap:
    return al_map_fold((lambda m, k, _v: (
        lambda va:
            (
                lambda vb:
                    (
                        lambda v:
                            ((map_del(m, k) if (k in m) else m) if al_num_eq(v, 0) else (m if al_num_eq(al_map_get_or(m, k, -1), v) else map_put(m, k, v)))
                    )((((va & vb) & and_m) | ((va | vb) & (and_m ^ 31))))
            )(al_map_get_or(b, k, 0))
    )(al_map_get_or(a, k, 0))), acc, src)

# Merge closure provenance at a CFG join: eligible registers and eligible stack words must hold on both edges, while a
# forged or static-address-tainted word on either edge stays so.
def xav_a64_elig_merge(a: list[Any], b: list[Any]) -> tuple[int, XaiIntIntMap, XaiIntIntMap]:
    ea = al_at(a, 23)
    eb = al_at(b, 23)
    ta = al_at(a, 24)
    tb = al_at(b, 24)
    return ((al_at(a, 22) & al_at(b, 22)), (
        ea
        if al_eq(ea, eb)
        else xav_a64_word_merge(eb, ea, eb, 1, xav_a64_word_merge(ea, ea, eb, 1, ea))
    ), (
        ta
        if al_eq(ta, tb)
        else xav_a64_word_merge(tb, ta, tb, 16, xav_a64_word_merge(ta, ta, tb, 16, ta))
    ))

# Re-mark each 8-byte word in `[w, ehi)` overwritten by a store spanning `[elo, ehi)` (`m` has the overlapped keys
# removed, `old` is the map before the store, `dsa` whether the stored data is tainted): a whole word written by GPR
# `src` takes its eligibility and taint (preserving `hi`-only taint in bit 16 on `es-p` stack words), a whole FP/SIMD
# word only `dsa`, and a partial write keeps old taint + `dsa` + old stack-word bits 4,8,16.
def xav_a64_word_mark_loop(ins: list[Any], m: XaiIntIntMap, old: XaiIntIntMap, w: int, elo: int, ehi: int, em: int, sa_raw: int, dsa: bool, es_p: bool) -> XaiIntIntMap:
    if (w >= ehi):
        return m
    else:
        whole = (al_bool((elo <= w)) and al_bool((ehi >= al_wrap((w + 8)))))
        src = (xav_a64_word_src(ins, w, elo) if al_truthy(whole) else -1)
        fpw = (xav_a64_fp_store_op_p(head(ins)) if al_truthy(whole) else None)
        e = xav_a64_elig_reg_p(src, em)
        sa_lo = (sa_raw & 1073741823)
        sa_hi = (sa_raw >> 30)
        sa_all = (sa_lo | sa_hi)
        s_lo = ((
            al_bool((src < 30)) and
            al_bool((not al_num_eq(((sa_lo if al_truthy(es_p) else sa_all) & xav_bit(src)), 0)))
        ) if (src >= 0) else (dsa if al_truthy(fpw) else (True if al_num_eq((al_map_get_or(old, w, 0) & 2), 2) else dsa)))
        s_hi = (
            ((al_bool((src < 30)) and al_bool((not al_num_eq((sa_hi & xav_bit(src)), 0)))) if (src >= 0) else (None if al_truthy(fpw) else al_bool((not al_num_eq((al_map_get_or(old, w, 0) & 16), 0)))))
            if al_truthy(es_p)
            else None
        )
        v = (((1 if al_eq(e, es_p) else 0) | ((2 if al_truthy(s_lo) else 0) | (16 if al_truthy(s_hi) else 0))) | (0 if al_truthy(whole) else (al_map_get_or(old, w, 0) & 12)))
        return xav_a64_word_mark_loop(ins, (m if al_num_eq(v, 0) else map_put(m, w, v)), old, al_wrap((w + 8)), elo, ehi, em, sa_raw, dsa, es_p)

# True when `op` stores an FP/SIMD register (its words are never eligible; their taint comes from `fsa-m`).
def xav_a64_fp_store_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
        return True
    else:
        return None

# Advance the eligible stack-slot set `eslots` and the forged TC-word set `tcf` across one store, call or sp change:
# stores re-mark every word they overlap (xav-a64-word-mark-loop), while a call (the callee's frame) and raising sp
# release the stack words below sp (xav-a64-del-below: no longer eligible, still tainted); a call with `csa` bit 40
# (`tc-out`) marks sentinel `-16` in `tcf` so subsequent reloads from TC extra-arg words stay static-address tainted.
def xav_a64_step_words(ins: list[Any], st: list[Any], nsp: int, csa: int, tco_p: bool) -> tuple[XaiIntIntMap, XaiIntIntMap]:
    op = head(ins)
    es = al_at(st, 23)
    tcf = al_at(st, 24)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        if ((nsp > al_at(st, 0)) and (al_len(es) > 0)):
            return (xav_a64_del_below(es, nsp), tcf)
        else:
            return (es, tcf)
    else:
        em = al_at(st, 22)
        is_st, base, lo, hi = xav_a64_store_span(ins)
        is_stk, boff = (xav_a64_stk_base_off(base, st) if al_truthy(is_st) else (None, 0))
        is_tc, toff = (
    xav_a64_tc_base_off(base, al_at(st, 14))
    if (al_truthy(is_st) and (not al_truthy(is_stk)))
    else (None, 0)
)
        sa_raw = al_at(st, 25)
        sa = ((sa_raw & 1073741823) | (sa_raw >> 30))
        dsa = (
            al_bool((not al_num_eq((al_at(st, 28) & (xav_a64_vbit(xav_i1(ins)) | (
                xav_a64_vbit(xav_i2(ins))
                if (al_eq(op, sym("stp-d-off")) or al_eq(op, sym("stp-q-off")))
                else 0
            ))), 0)))
            if al_truthy(xav_a64_fp_store_op_p(op))
            else xav_a64_store_data_sa_p(ins, sa)
        )
        es1 = (
            (
                lambda elo, ehi:
                    xav_a64_word_mark_loop(ins, xav_a64_del_overlap(es, elo, ehi), es, (elo & -8), elo, ehi, em, sa_raw, dsa, True)
            )(al_wrap((boff + lo)), al_wrap((boff + hi)))
            if al_truthy(is_stk)
            else es
        )
        tcf0 = (
            (
                lambda elo:
                    (
                        lambda ehi:
                            (
                                lambda m0:
                                    (
                                        map_put(m0, elo, (al_map_get_or(m0, elo, 0) | 16))
                                        if (al_truthy(tco_p) and
                                            (not al_truthy(dsa)) and
                                            (elo >= 512) and
                                            (elo < 768) and
                                            al_num_eq((elo & 7), 0) and
                                            al_num_eq(ehi, al_wrap((elo + 8))))
                                        else m0
                                    )
                            )(xav_a64_word_mark_loop(ins, xav_a64_del_overlap(tcf, elo, ehi), tcf, (elo & -8), elo, ehi, em, sa_raw, dsa, None))
                    )(al_wrap((toff + hi)))
            )(al_wrap((toff + lo)))
            if al_truthy(is_tc)
            else tcf
        )
        tcf1 = (
            map_put(xav_a64_tcf_clr_ovr(tcf0), -16, 2)
            if ((al_eq(op, sym("bl")) or al_eq(op, sym("blr"))) and (not al_num_eq((csa & 1099511627776), 0)))
            else tcf0
        )
        lim = (al_at(st, 0) if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))) else (nsp if (nsp > al_at(st, 0)) else 1))
        return ((es1 if ((lim > 0) or al_num_eq(al_len(es1), 0)) else xav_a64_del_below(es1, lim)), tcf1)

# Accumulate return summary at `ret` from `(p0, p1, fp0, fp1, fph, tc, x0k, x0-nt5, x1-nt5)` for GPR lanes in `ret-m`
# into 8-vec `acc`; sets `gen` bit 41 (`may-t5`) / bit 42 (`x1-may-t5`) when `x0`/`x1` carries generated static taint
# not proven `(x & 7) != 5`.
def xav_a64_sa_acc_ret(p0: int, p1: int, fp0: int, fp1: int, fph: int, tc, x0k: int, x0_nt5: bool, x1_nt5: bool, ret_m: int, acc: list[Any]) -> list[Any]:
    gen0a = al_at(acc, 0)
    gen0b = (
        (gen0a | 2199023255552)
        if ((not al_num_eq((ret_m & 1), 0)) and
            (not al_num_eq((p0 & 1024), 0)) and
            (not al_truthy(x0_nt5)))
        else gen0a
    )
    gen0 = (
        (gen0b | 4398046511104)
        if ((not al_num_eq((ret_m & 2), 0)) and
            (not al_num_eq(((p0 >> 12) & 1024), 0)) and
            (not al_truthy(x1_nt5)))
        else gen0b
    )
    g00 = al_at(acc, 1)
    g10 = al_at(acc, 2)
    f00 = al_at(acc, 3)
    f10 = al_at(acc, 4)
    meta0 = al_at(acc, 5)
    ek0 = al_at(acc, 6)
    tco = xav_a64_sa_tc_out(tc)
    mv_used = (
        al_bool((not al_num_eq((tco & 2048), 0))) or
        (
            al_bool((not al_num_eq((p0 & 576601524159907840), 0))) or
            (
                al_bool((not al_num_eq((p1 & 34368129024), 0))) or
                (
                    al_bool((not al_num_eq((fp0 & 576601524159907840), 0))) or
                    al_bool((not al_num_eq((fp1 & 140771856484352), 0)))
                )
            )
        )
    )
    tcr0 = ((al_at(acc, 7) | 4294967296) if al_truthy(mv_used) else al_at(acc, 7))
    ek1 = (
        xav_a64_sa_errk_join(ek0, x0k)
        if ((not al_num_eq((ret_m & 2), 0)) and (not al_num_eq(((p0 >> 12) & 1024), 0)))
        else ek0
    )
    gn1, g01, g11 = (
    (gen0, g00, g10)
    if al_num_eq((ret_m & 1), 0)
    else xav_a64_sa_acc_gpr(0, (p0 & 4095), gen0, g00, g10)
)
    gn2, g02, g12 = (
    (gn1, g01, g11)
    if al_num_eq((ret_m & 2), 0)
    else xav_a64_sa_acc_gpr(1, ((p0 >> 12) & 4095), gn1, g01, g11)
)
    gn3, g03, g13 = (
    (gn2, g02, g12)
    if al_num_eq((ret_m & 4), 0)
    else xav_a64_sa_acc_gpr(2, ((p0 >> 24) & 4095), gn2, g02, g12)
)
    gn4, g04, g14 = (
    (gn3, g03, g13)
    if al_num_eq((ret_m & 8), 0)
    else xav_a64_sa_acc_gpr(3, ((p0 >> 36) & 4095), gn3, g03, g13)
)
    gn5, g05, g15 = (
    (gn4, g04, g14)
    if al_num_eq((ret_m & 16), 0)
    else xav_a64_sa_acc_gpr(4, ((p0 >> 48) & 4095), gn4, g04, g14)
)
    gn6, g06, g16 = (
    (gn5, g05, g15)
    if al_num_eq((ret_m & 32), 0)
    else xav_a64_sa_acc_gpr(5, (p1 & 4095), gn5, g05, g15)
)
    gn7, g07, g17 = (
    (gn6, g06, g16)
    if al_num_eq((ret_m & 64), 0)
    else xav_a64_sa_acc_gpr(6, ((p1 >> 12) & 4095), gn6, g06, g16)
)
    gn8, g08, g18 = (
    (gn7, g07, g17)
    if al_num_eq((ret_m & 128), 0)
    else xav_a64_sa_acc_gpr(7, ((p1 >> 24) & 4095), gn7, g07, g17)
)
    if (al_num_eq(fp0, 0) and al_num_eq(fp1, 0) and al_num_eq(fph, 0)):
        gn18 = (gn8 if al_num_eq((tco & 1024), 0) else (gn8 | 1099511627776))
        meta1 = (meta0 if al_num_eq((tco & 1023), 0) else (meta0 | al_wrap(((tco & 1023) << 10))))
        return [gn18, g08, g18, f00, f10, meta1, ek1, tcr0]
    else:
        gn9, f01, f11 = xav_a64_sa_acc_fp(0, (fp0 & 4095), gn8, f00, f10)
        gn10, f02, f12 = xav_a64_sa_acc_fp(1, ((fp0 >> 12) & 4095), gn9, f01, f11)
        gn11, f03, f13 = xav_a64_sa_acc_fp(2, ((fp0 >> 24) & 4095), gn10, f02, f12)
        gn12, f04, f14 = xav_a64_sa_acc_fp(3, ((fp0 >> 36) & 4095), gn11, f03, f13)
        gn13, f05, f15 = xav_a64_sa_acc_fp(4, ((fp0 >> 48) & 4095), gn12, f04, f14)
        gn14, f06, f16 = xav_a64_sa_acc_fp(5, (fp1 & 4095), gn13, f05, f15)
        gn15, f07, f17 = xav_a64_sa_acc_fp(6, ((fp1 >> 12) & 4095), gn14, f06, f16)
        gn16, f08, f18 = xav_a64_sa_acc_fp(7, ((fp1 >> 24) & 4095), gn15, f07, f17)
        fg = (fph & 65535)
        fi = (fph >> 16)
        up = ((fp1 >> 36) & 4095)
        gn17 = (
            (gn16 | al_wrap((fg << 24)))
            if ((not al_num_eq(fg, 0)) and (not al_num_eq((up & 1024), 0)))
            else gn16
        )
        gn18 = (gn17 if al_num_eq((tco & 1024), 0) else (gn17 | 1099511627776))
        fhi_pt = ((0 if al_num_eq(fg, 0) else (up & 1023)) | (0 if al_num_eq(fi, 0) else 256))
        fhi_m = ((0 if al_num_eq((up & 1023), 0) else fg) | fi)
        meta1 = (meta0 | (al_wrap(((tco & 1023) << 10)) | (al_wrap((fhi_pt << 20)) | al_wrap((fhi_m << 30)))))
        return [gn18, g08, g18, f08, f18, meta1, ek1, tcr0]

# Resolve summary `(values is-user sv rt-pm)` for direct target `tgt` (handling `rt_tail_guard`, `rt_*`, and arity-scoped
# `clo-gen`/`clo-stin`).
def xav_a64_sa_resolve_tgt(tgt, sums: dict[Any, Any], clo_gen: int, clo_stin: int, clo_astin: XaiIntIntMap, imap, idx: int) -> tuple[bool, Any, int]:
    ar = ((
        lambda k:
            (k if (k >= 0) else -1)
    )(xav_a64_sa_find_movz(
            imap,
            al_wrap((idx - 1)),
            (al_wrap((idx - 8)) if (al_wrap((idx - 8)) > 0) else 0),
            1
        )) if (vecp(imap) and al_equal(tgt, "rt_call_clo")) else ((
        lambda k:
            (al_wrap((k - 1)) if (k >= 1) else -1)
    )(xav_a64_sa_find_movz(
            imap,
            al_wrap((idx - 1)),
            (al_wrap((idx - 8)) if (al_wrap((idx - 8)) > 0) else 0),
            0
        )) if (vecp(imap) and al_equal(tgt, "rt_b_funcall")) else (xav_a64_sa_ind_call_arity(imap, al_wrap((idx - 1)), (al_wrap((idx - 16)) if (al_wrap((idx - 16)) > 0) else 0)) if (vecp(imap) and al_equal(tgt, "rt_tail_guard")) else -1)))
    cs = xav_a64_sa_cstin_for(clo_stin, clo_astin, ar)
    ind_sv = [clo_gen, 0, 0, 0, 0, cs, -281474976710657, (0 if al_num_eq((cs & 512), 0) else 8589934591)]
    if (not stringp(tgt)):
        return (None, ind_sv, 0)
    elif (al_equal(tgt, "rt_call_clo") or al_equal(tgt, "rt_b_funcall") or al_equal(tgt, "rt_b_apply")):
        return (None, ind_sv, 0)
    elif al_equal(tgt, "rt_tail_guard"):
        tg = (
            xav_a64_blk_reg_src(imap, al_wrap((idx - 1)), 10, 256, True)
            if (vecp(imap) and (idx > 0))
            else None
        )
        if stringp(tg):
            if al_truthy(xav_str_starts_with_p(tg, "rt_")):
                if (al_equal(tg, "rt_call_clo") or al_equal(tg, "rt_b_funcall") or al_equal(tg, "rt_b_apply")):
                    return (None, ind_sv, 0)
                else:
                    return (None, None, xav_a64_rt_sa_pass_mask(tg))
            else:
                return (True, al_map_get_or(sums, tg, None), 0)
        else:
            return (None, ind_sv, 0)
    elif al_truthy(xav_str_starts_with_p(tgt, "rt_")):
        return (None, None, xav_a64_rt_sa_pass_mask(tgt))
    else:
        return (True, al_map_get_or(sums, tgt, None), 0)

# Pick the first register in `(0..7)` that carries a 48-bit constant on the side(s) required by `want-a`/`want-b` and
# differs from the other edge (when `both-p`, require both edges to hold distinct 48-bit constants).
# local
def xav_a64_disc_pick_reg(ca: XaiIntIntMap, cb: XaiIntIntMap, r: int, want_a: bool, want_b: bool, both_p: bool) -> tuple[int, bool, bool]:
    if (r > 7):
        return (-1, None, None)
    else:
        ha = (xav_a64_k48_p(ca.get(r)) if (r in ca) else None)
        hb = (xav_a64_k48_p(cb.get(r)) if (r in cb) else None)
        if (al_truthy((
                (hb if al_truthy(ha) else None)
                if al_truthy(both_p)
                else al_or((ha if al_truthy(want_a) else None), lambda: (hb if al_truthy(want_b) else None))
            )) and
            (not (al_truthy(ha) and al_truthy(hb) and al_num_eq(ca.get(r), cb.get(r))))):
            return (r, ha, hb)
        else:
            return xav_a64_disc_pick_reg(ca, cb, al_wrap((r + 1)), want_a, want_b, both_p)

# Remove all discriminant-correlation keys (`100..104`) from `consts` map `c`.
def xav_a64_del_disc_consts(c: XaiIntIntMap) -> XaiIntIntMap:
    c0 = (map_del(c, 100) if (100 in c) else c)
    c1 = (map_del(c0, 101) if (101 in c0) else c0)
    c2 = (map_del(c1, 102) if (102 in c1) else c1)
    c3 = (map_del(c2, 103) if (103 in c2) else c2)
    if (104 in c3):
        return map_del(c3, 104)
    else:
        return c3

# Record or preserve diamond discriminant correlation `(100 -> k-err, 101 -> tgt, 102 -> dreg, optional 103 -> sw)` in
# `consts`: `tgt < 0` or `sw < 0` names a unique `eslots` word and `tgt > 0` names a 30-bit GPR `sa-m` mask whose taint
# holds only when `dreg == k-err`.
def xav_a64_merge_disc_consts(c0: XaiIntIntMap, ca: XaiIntIntMap, cb: XaiIntIntMap, ea: XaiIntIntMap, eb: XaiIntIntMap, saa: int, sab: int) -> XaiIntIntMap:
    if (al_num_eq(al_len(ca), 0) and al_num_eq(al_len(cb), 0)):
        return c0
    else:
        c1 = xav_a64_del_disc_consts(c0)
        sa_a = ((saa & 1073741823) | (saa >> 30))
        sa_b = ((sab & 1073741823) | (sab >> 30))
        ka = xav_a64_merge_disc_keep(c1, ca, cb, eb, sa_b)
        kb = (xav_a64_merge_disc_keep(c1, cb, ca, ea, sa_a) if (ka is None) else None)
        if (not (ka is None)):
            return ka
        elif (not (kb is None)):
            return kb
        else:
            wa = xav_a64_disc_uniq_slot(ea, eb)
            wb = xav_a64_disc_uniq_slot(eb, ea)
            ra = (sa_a & (sa_b ^ 1073741823))
            rb = (sa_b & (sa_a ^ 1073741823))
            need_a = (
                (al_bool((wa < 0)) and al_bool(al_num_eq(wb, 0))) or
                (al_bool((ra > 0)) and al_bool(al_num_eq(rb, 0)))
            )
            need_b = (
                (al_bool((wb < 0)) and al_bool(al_num_eq(wa, 0))) or
                (al_bool((rb > 0)) and al_bool(al_num_eq(ra, 0)))
            )
            if ((not al_truthy(need_a)) and (not al_truthy(need_b))):
                return c1
            else:
                dr0, ha0, hb0 = xav_a64_disc_pick_reg(ca, cb, 0, need_a, need_b, True)
                dr, ha, hb = ((dr0, ha0, hb0) if (dr0 >= 0) else xav_a64_disc_pick_reg(ca, cb, 0, need_a, need_b, None))
                if (dr < 0):
                    return c1
                elif (al_truthy(ha) and (wa < 0) and al_num_eq(wb, 0)):
                    return map_put(map_put(map_put(c1, 100, ca.get(dr)), 101, wa), 102, dr)
                elif (al_truthy(hb) and (wb < 0) and al_num_eq(wa, 0)):
                    return map_put(map_put(map_put(c1, 100, cb.get(dr)), 101, wb), 102, dr)
                elif (al_truthy(ha) and (ra > 0) and al_num_eq(rb, 0)):
                    return map_put(map_put(map_put(c1, 100, ca.get(dr)), 101, ra), 102, dr)
                elif (al_truthy(hb) and (rb > 0) and al_num_eq(ra, 0)):
                    return map_put(map_put(map_put(c1, 100, cb.get(dr)), 101, rb), 102, dr)
                else:
                    return c1

# Invalidate `(100 -> k-err, 101 -> tgt, 102 -> dreg, 103 -> sw, 104 -> dmask)` in `consts` when all discriminant copies
# are written (tracking `mov-rr` copies of `dreg` in `104`), a tracked GPR in `tgt > 0` is written (preserving `mov-rr`/
# `csel` aliases and recording frame spills into `103`), or `sp`/a store invalidates `tgt < 0` or `103`.
def xav_a64_inval_disc_consts(c: XaiIntIntMap, ins: list[Any], st: list[Any], wmask: int, nsp: int) -> XaiIntIntMap:
    w = c.get(101)
    dr = al_map_get_or(c, 102, 0)
    dm0 = al_map_get_or(c, 104, xav_bit(dr))
    op = head(ins)
    mv_ok = (
        (
            (
                (
                    al_bool((xav_i1(ins) >= 0)) and
                    (al_bool((xav_i1(ins) < 30)) and (al_bool((xav_i2(ins) >= 0)) and al_bool((xav_i2(ins) < 30))))
                )
                if al_truthy(fixnump(xav_i2(ins)))
                else None
            )
            if al_truthy(fixnump(xav_i1(ins)))
            else None
        )
        if al_eq(op, sym("mov-rr"))
        else None
    )
    dm = (
        (dm0 | xav_bit(xav_i1(ins)))
        if (al_truthy(mv_ok) and (not al_num_eq((dm0 & xav_bit(xav_i2(ins))), 0)))
        else (dm0 & (wmask ^ 1073741823))
    )
    if al_num_eq(dm, 0):
        return xav_a64_del_disc_consts(c)
    else:
        dr1 = (dr if (not al_num_eq((dm & xav_bit(dr)), 0)) else xav_a64_first_bit(dm, 0))
        c0a = (c if al_num_eq(dr1, dr) else map_put(c, 102, dr1))
        c0 = (map_put(c0a, 104, dm) if (not al_num_eq(dm, xav_bit(dr1))) else (map_del(c0a, 104) if (104 in c0a) else c0a))
        c1 = (
            map_del(c0, 103)
            if ((103 in c0) and
                al_truthy((
                    lambda sw:
                        (
                            True
                            if (nsp > sw)
                            else (
                                lambda is_st, base, lo, hi:
                                    (
                                        (
                                            lambda is_stk, boff:
                                                (
                                                    (al_bool((al_wrap((boff + lo)) < al_wrap((sw + 8)))) and al_bool((al_wrap((boff + hi)) > sw)))
                                                    if al_truthy(is_stk)
                                                    else None
                                                )
                                        )(*(xav_a64_stk_base_off(base, st)))
                                        if al_truthy(is_st)
                                        else None
                                    )
                            )(*(xav_a64_store_span(ins)))
                        )
                )(c0.get(103))))
            else c0
        )
        c2 = (
            map_put(c1, 103, al_wrap((al_at(st, 3) + xav_i3(ins))))
            if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
                (w > 0) and
                al_truthy(al_at(st, 1)) and
                al_equal(xav_i2(ins), 29) and
                al_truthy(fixnump(xav_i3(ins))) and
                (xav_i3(ins) < 0) and
                al_truthy(fixnump(xav_i1(ins))) and
                (xav_i1(ins) >= 0) and
                (xav_i1(ins) < 30) and
                (not al_num_eq((w & xav_bit(xav_i1(ins))), 0)))
            else c1
        )
        if (al_truthy(mv_ok) and (w > 0) and (not al_num_eq((w & xav_bit(xav_i2(ins))), 0))):
            return map_put(c2, 101, (w | xav_bit(xav_i1(ins))))
        elif (al_eq(op, sym("csel")) and
            (w > 0) and
            al_truthy(fixnump(xav_i1(ins))) and
            al_truthy(fixnump(xav_i2(ins))) and
            al_truthy(fixnump(xav_i3(ins))) and
            (xav_i1(ins) >= 0) and
            (xav_i1(ins) < 30) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) < 30) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) < 30) and
            al_truthy((
                lambda sa:
                    (
                        (
                            al_bool((not al_num_eq((w & xav_bit(xav_i2(ins))), 0))) and
                            al_bool(al_num_eq((sa & xav_bit(xav_i3(ins))), 0))
                        ) or
                        (
                            al_bool((not al_num_eq((w & xav_bit(xav_i3(ins))), 0))) and
                            al_bool(al_num_eq((sa & xav_bit(xav_i2(ins))), 0))
                        )
                    )
            )(((al_at(st, 25) & 1073741823) | (al_at(st, 25) >> 30))))):
            return map_put(c2, 101, (w | xav_bit(xav_i1(ins))))
        elif (w > 0):
            if al_num_eq((wmask & w), 0):
                return c2
            else:
                nw = (w & (wmask ^ 1073741823))
                if (nw > 0):
                    return map_put(c2, 101, nw)
                elif (103 in c2):
                    return map_put(map_del(c2, 103), 101, c2.get(103))
                else:
                    return xav_a64_del_disc_consts(c2)
        elif ((nsp > w) or
            al_truthy((
                lambda is_st, base, lo, hi:
                    (
                        (
                            lambda is_stk, boff:
                                (
                                    (al_bool((al_wrap((boff + lo)) < al_wrap((w + 8)))) and al_bool((al_wrap((boff + hi)) > w)))
                                    if al_truthy(is_stk)
                                    else None
                                )
                        )(*(xav_a64_stk_base_off(base, st)))
                        if al_truthy(is_st)
                        else None
                    )
            )(*(xav_a64_store_span(ins))))):
            return xav_a64_del_disc_consts(c2)
        else:
            return c2

# Drop both `sa-m` halves for every register in `rm` and clear `eslots` bit 2 on `slot-w` (when `< 0`) on `st`.
def xav_a64_st_drop_sa_mask(st: list[Any], rm: int, slot_w: int) -> list[Any]:
    sa = al_at(st, 25)
    m = (rm & 1073741823)
    k = (m ^ 1073741823)
    ns = (
        sa
        if (al_num_eq(sa, 0) or al_num_eq(m, 0))
        else ((sa & k) | al_wrap((((sa >> 30) & k) << 30)))
    )
    es = al_at(st, 23)
    ov = (al_map_get_or(es, slot_w, 0) if (slot_w < 0) else 0)
    clr_es = al_bool((not al_num_eq((ov & 18), 0)))
    if (al_num_eq(ns, sa) and (not al_truthy(clr_es))):
        return st
    else:
        st1 = map_put(xav_a64_st_clone(st), 25, ns)
        nv = (ov & 13)
        es1 = (
            (map_del(es, slot_w) if al_num_eq(nv, 0) else map_put(es, slot_w, nv))
            if al_truthy(clr_es)
            else es
        )
        return map_put(st1, 23, es1)

# Scan backwards from `j` down to `lim` for the last `(bl tgt)` before a `cmp-r 0 rc` branch without any intervening
# write to `x0` or `blr`; returns the `bl` index or -1.
# local
def xav_a64_sa_disc_find_bl(imap: list[Any], j: int, lim: int) -> int:
    if (j < lim):
        return -1
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if al_eq(op, sym("bl")):
            return j
        elif (al_eq(op, sym("blr")) or (not al_num_eq((xav_a64_gpr_write_mask(ins) & 1), 0))):
            return -1
        else:
            return xav_a64_sa_disc_find_bl(imap, al_wrap((j - 1)), lim)

# Walk forward `imap[p..end)` after a discriminant-checked `(bl tgt)`, tracking `smask` (registers holding only `tgt`'s
# `x1` return lane or clean constants), `cmask` (clean constants), and optional `x29` spill offset `soff < 0`.
def xav_a64_sa_disc_fwd(imap: list[Any], p: int, end: int, smask: int, cmask: int, soff: int) -> tuple[int, int]:
    if ((p >= end) or (al_num_eq(smask, 0) and al_num_eq(soff, 0))):
        return (smask, soff)
    else:
        ins = al_at(imap, p)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")):
            d = xav_i1(ins)
            b = (xav_bit(d) if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)) else 0)
            return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & (b ^ 1073741823)), (cmask | b), soff)
        elif al_equal(__xar_case_k, sym("mov-rr")):
            d = xav_i1(ins)
            sr = xav_i2(ins)
            b = (xav_bit(d) if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)) else 0)
            sb = (xav_bit(sr) if (al_truthy(fixnump(sr)) and (sr >= 0) and (sr < 30)) else 0)
            k = (b ^ 1073741823)
            if (not al_num_eq((smask & sb), 0)):
                return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask | b), (cmask & k), soff)
            elif (not al_num_eq((cmask & sb), 0)):
                return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask | b), soff)
            else:
                return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask & k), soff)
        elif al_equal(__xar_case_k, sym("csel")):
            d = xav_i1(ins)
            a = xav_i2(ins)
            c = xav_i3(ins)
            b = (xav_bit(d) if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)) else 0)
            ab = (xav_bit(a) if (al_truthy(fixnump(a)) and (a >= 0) and (a < 30)) else 0)
            cb = (xav_bit(c) if (al_truthy(fixnump(c)) and (c >= 0) and (c < 30)) else 0)
            k = (b ^ 1073741823)
            as_ = al_bool((not al_num_eq((smask & ab), 0)))
            ac = al_bool((not al_num_eq((cmask & ab), 0)))
            cs = al_bool((not al_num_eq((smask & cb), 0)))
            cc = al_bool((not al_num_eq((cmask & cb), 0)))
            if ((al_truthy(as_) and al_truthy(cs)) or
                (al_truthy(as_) and al_truthy(cc)) or
                (al_truthy(cs) and al_truthy(ac))):
                return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask | b), (cmask & k), soff)
            elif (al_truthy(ac) and al_truthy(cc)):
                return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask | b), soff)
            else:
                return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask & k), soff)
        elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")):
            r = xav_i1(ins)
            b = xav_i2(ins)
            o = xav_i3(ins)
            rb = (xav_bit(r) if (al_truthy(fixnump(r)) and (r >= 0) and (r < 30)) else 0)
            ns = (o if (al_equal(b, 29) and (o < 0) and (not al_num_eq((smask & rb), 0))) else (0 if (al_equal(b, 29) and al_num_eq(o, soff)) else soff))
            return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, smask, cmask, ns)
        else:
            k = ((xav_a64_gpr_write_mask(ins) & 1073741823) ^ 1073741823)
            return xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask & k), soff)

# When `imap[s..e)` ends in `(cmp-r 0 rc) (bcond "eq"/"ne" _)` testing `x0 == k-test` against either a diamond
# discriminant `(100 -> k-err, 101 -> w)` or a same-block `(bl tgt)` whose summary proves `x1` has generated static
# taint only at `x0 == k-err != k-test` (with bit 25 `x1-gen-only` set), return `(values reg-mask slot-w)` to clear.
def xav_a64_sa_disc_clear(imap: list[Any], s: int, i0: int, st: list[Any], sums: dict[Any, Any]) -> tuple[int, int]:
    if (i0 < al_wrap((s + 2))):
        return (0, 0)
    else:
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        if (not al_eq(head(ins1), sym("cmp-r"))):
            return (0, 0)
        else:
            a = xav_i1(ins1)
            b = xav_i2(ins1)
            consts = al_at(st, 13)
            dm_dr = (
                al_map_get_or(consts, 104, xav_bit(al_map_get_or(consts, 102, 0)))
                if ((100 in consts) and (101 in consts))
                else 0
            )
            a_dr = (
                (
                    al_bool((a >= 0)) and
                    (al_bool((a < 30)) and al_bool((not al_num_eq((dm_dr & xav_bit(a)), 0))))
                )
                if al_truthy(fixnump(a))
                else None
            )
            b_dr = (
                (
                    al_bool((b >= 0)) and
                    (al_bool((b < 30)) and al_bool((not al_num_eq((dm_dr & xav_bit(b)), 0))))
                )
                if al_truthy(fixnump(b))
                else None
            )
            rc = (b if al_truthy(a_dr) else (a if al_truthy(b_dr) else (b if al_equal(a, 0) else (a if al_equal(b, 0) else -1))))
            if ((rc < 0) or (not (rc in consts)) or (not al_truthy(xav_a64_k48_p(consts.get(rc))))):
                return (0, 0)
            else:
                k_test = consts.get(rc)
                from_c = (
                    (
                        (
                            al_bool((not al_num_eq(consts.get(100), k_test)))
                            if al_truthy((a_dr if al_truthy(a_dr) else b_dr))
                            else None
                        )
                        if (101 in consts)
                        else None
                    )
                    if (100 in consts)
                    else None
                )
                t1 = (consts.get(101) if al_truthy(from_c) else 0)
                rm0 = (t1 if (al_truthy(from_c) and (t1 > 0)) else 0)
                so0 = (t1 if (al_truthy(from_c) and (t1 < 0)) else (consts.get(103) if (al_truthy(from_c) and (103 in consts)) else 0))
                if (al_num_eq(al_at(st, 25), 0) and al_num_eq(al_len(al_at(st, 23)), 0)):
                    return (0, 0)
                else:
                    lim = (al_wrap((i0 - 18)) if (al_wrap((i0 - 18)) > s) else s)
                    bi = xav_a64_sa_disc_find_bl(imap, al_wrap((i0 - 2)), lim)
                    tgt = (xav_i1(al_at(imap, bi)) if (bi >= 0) else None)
                    sv = (al_map_get_or(sums, tgt, None) if stringp(tgt) else None)
                    if (vecp(sv) and
                        (al_len(sv) >= 7) and
                        al_truthy(xav_a64_k48_p(al_at(sv, 6))) and
                        (not al_num_eq(al_at(sv, 6), k_test)) and
                        (not al_num_eq((al_at(st, 20) & 33554432), 0))):
                        rm, soff = xav_a64_sa_disc_fwd(imap, al_wrap((bi + 1)), al_wrap((i0 - 1)), 2, 0, 0)
                        return ((rm0 | rm), (al_wrap((al_at(st, 3) + soff)) if (al_truthy(al_at(st, 1)) and (soff < 0)) else so0))
                    else:
                        return (rm0, so0)

# If `imap[j]` (or `imap[j-2]` across a single `cmp-i`/`bcond` guard with no intervening write to `r` or `[x29+off]`)
# is `(ldur-x r 29 off)` / `(ldr-x r 29 off)` with `off < 0` and `st` is framed, drop `hi`-only taint (bit 16) -- or
# both bits (`18`) when `both-p` -- from the corresponding `eslots` word `fpo + off`.
def xav_a64_st_drop_slot_from_ld(st: list[Any], imap: list[Any], j: int, r: int, both_p: bool) -> list[Any]:
    if ((not al_truthy(al_at(st, 1))) or (j < 0) or (r < 0) or (r >= 30)):
        return st
    else:
        ins0 = al_at(imap, j)
        ins = (ins0 if ((al_eq(head(ins0), sym("ldur-x")) or al_eq(head(ins0), sym("ldr-x"))) and
            al_equal(xav_i1(ins0), r) and
            al_equal(xav_i2(ins0), 29)) else (al_at(imap, al_wrap((j - 2))) if ((j >= 2) and
            al_eq(head(ins0), sym("bcond")) and
            al_eq(head(al_at(imap, al_wrap((j - 1)))), sym("cmp-i"))) else ins0))
        if ((al_eq(head(ins), sym("ldur-x")) or al_eq(head(ins), sym("ldr-x"))) and
            al_equal(xav_i1(ins), r) and
            al_equal(xav_i2(ins), 29) and
            al_truthy(fixnump(xav_i3(ins))) and
            (xav_i3(ins) < 0)):
            w = al_wrap((al_at(st, 3) + xav_i3(ins)))
            es = al_at(st, 23)
            ov = al_map_get_or(es, w, 0)
            clr = (18 if al_truthy(both_p) else 16)
            if al_num_eq((ov & clr), 0):
                return st
            else:
                nv = (ov & (clr ^ 31))
                return map_put(xav_a64_st_clone(st), 23, (map_del(es, w) if al_num_eq(nv, 0) else map_put(es, w, nv)))
        else:
            return st

# Drop each spilled `4000+off` consts marker whose `x29` word `[off, off + 8)` store `ins` may overwrite (any span on a
# stack base, every key on a frame pointer of unknown offset), skipping in O(1) when no `4000` spill sentinel is present.
def xav_a64_consts_slot_inval(c: XaiIntIntMap, ins: list[Any], st: list[Any]) -> XaiIntIntMap:
    if (not (4000 in c)):
        return c
    else:
        is_st, base, lo, hi = xav_a64_store_span(ins)
        if (not al_truthy(is_st)):
            return c
        else:
            is_stk, boff = xav_a64_stk_base_off(base, st)
            fpo = al_at(st, 3)
            alo = al_wrap((boff + lo))
            ahi = al_wrap((boff + hi))
            all = (
                (xav_a64_frame_ptr_reg_p(base, st) if (base < 31) else None)
                if (not al_truthy(is_stk))
                else None
            )
            if ((not al_truthy(is_stk)) and (not al_truthy(all))):
                return c
            else:
                return al_map_fold((lambda m, k, _v: (
                    map_del(m, k)
                    if ((k >= 3000) and
                        (k < 4000) and
                        (al_truthy(all) or
                            ((al_wrap((fpo + al_wrap((k - 4000)))) < ahi) and (al_wrap((fpo + al_wrap((k - 3992)))) > alo))))
                    else m
                )), c, c)

# Track MV `:ok`/`:err` discriminant keys (`100..101`) and `rt_alloc_clo` exact target markers after `bl`, `cset`
# unsigned-bound flags (`5000`), static-closure markers on `adr-lbl-add`, and `4000+off` frame spills/reloads.
def xav_a64_step_consts_extra(op: str, ins: list[Any], st: list[Any], ctx: list[Any], csa: int, nconsts1: XaiIntIntMap, idx: int) -> XaiIntIntMap:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bl")):
        if (al_equal(xav_i1(ins), "rt_alloc_clo") and (idx > 0) and vecp(al_at(ctx, 3))):
            cl = xav_a64_blk_reg_src(al_at(ctx, 3), al_wrap((idx - 1)), 0, 256, True)
            if (stringp(cl) and (cl in al_at(ctx, 2))):
                sv = al_map_get_or(al_at(al_at(ctx, 9), 0), cl, None)
                sm = (0 if (sv is None) else (al_at(sv, 5) & 1023))
                return map_put(nconsts1, 0, al_wrap((-281474976711000 - sm)))
            else:
                return nconsts1
        elif (stringp(xav_i1(ins)) and (not al_num_eq((csa & 2199023255552), 0))):
            sv = al_map_get_or(al_at(al_at(ctx, 9), 0), xav_i1(ins), None)
            if (vecp(sv) and (al_len(sv) >= 7) and al_truthy(xav_a64_k48_p(al_at(sv, 6)))):
                return map_put(map_put(xav_a64_del_disc_consts(nconsts1), 100, al_at(sv, 6)), 101, 2)
            else:
                return nconsts1
        else:
            return nconsts1
    elif al_equal(__xar_case_k, sym("csel")):
        return xav_a64_csel_disc_consts(ins, st, ctx, nconsts1, idx)
    elif al_equal(__xar_case_k, sym("cset")):
        d = xav_i1(ins)
        cc = xav_i2(ins)
        if (al_truthy(fixnump(d)) and
            (d >= 0) and
            (d < 30) and
            (al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")) and
            (idx > 0) and
            vecp(al_at(ctx, 3))):
            p1 = al_at(al_at(ctx, 3), al_wrap((idx - 1)))
            if (al_eq(head(p1), sym("cmp-i")) and
                al_truthy(fixnump(xav_i1(p1))) and
                (xav_i1(p1) >= 0) and
                (xav_i1(p1) < 30) and
                (not al_num_eq(xav_i1(p1), d)) and
                al_truthy(fixnump(xav_i2(p1))) and
                (xav_i2(p1) >= 1) and
                (xav_i2(p1) < 4096)):
                return map_put(map_put(nconsts1, al_wrap((5000 + d)), (al_wrap((xav_i1(p1) << 12)) | xav_i2(p1))), 5030, 1)
            else:
                return nconsts1
        else:
            return nconsts1
    elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")):
        if ((al_len(al_at(st, 13)) > 0) and
            al_equal(xav_i2(ins), 29) and
            al_truthy(fixnump(xav_i3(ins))) and
            (xav_i3(ins) < 0) and
            (xav_i3(ins) >= -1000) and
            al_truthy(fixnump(xav_i1(ins))) and
            (xav_i1(ins) >= 0) and
            (xav_i1(ins) < 30)):
            k = al_wrap((4000 + xav_i3(ins)))
            v = al_map_get_or(al_at(st, 13), xav_i1(ins), 0)
            if al_truthy(xav_a64_ro_mark_p(v)):
                return map_put(map_put(nconsts1, k, v), 4000, 1)
            elif (k in nconsts1):
                return map_del(nconsts1, k)
            else:
                return nconsts1
        else:
            return nconsts1
    elif al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")):
        if ((4000 in nconsts1) and
            al_equal(xav_i2(ins), 29) and
            al_truthy(fixnump(xav_i3(ins))) and
            (xav_i3(ins) < 0) and
            (xav_i3(ins) >= -1000) and
            al_truthy(fixnump(xav_i1(ins))) and
            (xav_i1(ins) >= 0) and
            (xav_i1(ins) < 30) and
            (al_wrap((4000 + xav_i3(ins))) in nconsts1)):
            return map_put(nconsts1, xav_i1(ins), nconsts1.get(al_wrap((4000 + xav_i3(ins)))))
        else:
            return nconsts1
    elif al_equal(__xar_case_k, sym("stp-off")):
        if ((al_len(al_at(st, 13)) > 0) and
            al_equal(xav_i3(ins), 29) and
            al_truthy(fixnump(xav_i4(ins))) and
            (xav_i4(ins) < 0) and
            (xav_i4(ins) >= -125)):
            o1 = al_wrap((8 * xav_i4(ins)))
            o2 = al_wrap((o1 + 8))
            k1 = al_wrap((4000 + o1))
            k2 = al_wrap((4000 + o2))
            r1 = xav_i1(ins)
            r2 = xav_i2(ins)
            v1 = (
                al_map_get_or(al_at(st, 13), r1, 0)
                if (al_truthy(fixnump(r1)) and (r1 >= 0) and (r1 < 30))
                else 0
            )
            v2 = (
                al_map_get_or(al_at(st, 13), r2, 0)
                if (al_truthy(fixnump(r2)) and (r2 >= 0) and (r2 < 30))
                else 0
            )
            m1 = (map_put(map_put(nconsts1, k1, v1), 4000, 1) if al_truthy(xav_a64_ro_mark_p(v1)) else (map_del(nconsts1, k1) if (k1 in nconsts1) else nconsts1))
            if al_truthy(xav_a64_ro_mark_p(v2)):
                return map_put(map_put(m1, k2, v2), 4000, 1)
            elif (k2 in m1):
                return map_del(m1, k2)
            else:
                return m1
        else:
            return nconsts1
    elif al_equal(__xar_case_k, sym("ldp-off")):
        if ((al_len(nconsts1) > 0) and
            al_equal(xav_i3(ins), 29) and
            al_truthy(fixnump(xav_i4(ins))) and
            (xav_i4(ins) < 0) and
            (xav_i4(ins) >= -125)):
            o1 = al_wrap((8 * xav_i4(ins)))
            o2 = al_wrap((o1 + 8))
            k1 = al_wrap((4000 + o1))
            k2 = al_wrap((4000 + o2))
            r1 = xav_i1(ins)
            r2 = xav_i2(ins)
            m1 = (
                map_put(nconsts1, r1, nconsts1.get(k1))
                if (al_truthy(fixnump(r1)) and (r1 >= 0) and (r1 < 30) and (k1 in nconsts1))
                else nconsts1
            )
            if (al_truthy(fixnump(r2)) and (r2 >= 0) and (r2 < 30) and (k2 in m1)):
                return map_put(m1, r2, m1.get(k2))
            else:
                return m1
        else:
            return nconsts1
    elif al_equal(__xar_case_k, sym("adr-lbl-add")):
        if (al_equal(xav_i3(ins), 4) and
            al_truthy(fixnump(xav_i1(ins))) and
            (xav_i1(ins) >= 0) and
            (xav_i1(ins) < 30) and
            stringp(xav_i2(ins)) and
            al_truthy(xav_sclo_lbl_p(xav_i2(ins)))):
            ls = xav_sclo_code_lbls(xav_i2(ins))
            fe = al_at(ctx, 5)
            sums = al_at(al_at(ctx, 9), 0)
            ok = (
                xav_list_fold((lambda a, f: (a if al_truthy(a) else al_bool((f in fe)))), None, ls)
                if pairp(ls)
                else None
            )
            if (not al_truthy(ok)):
                return nconsts1
            else:
                sm = xav_list_fold(
                    (lambda m, f: (lambda sv: (m if (sv is None) else (m | (al_at(sv, 5) & 1023))))(al_map_get_or(sums, f, None))),
                    0,
                    ls
                )
                return map_put(nconsts1, xav_i1(ins), al_wrap((-281474976711000 - sm)))
        else:
            return nconsts1
    else:
        return nconsts1

# Insert block id `b` into ascending deduplicated list `q` (O(1) on 1-2 element diamond frontiers, zero HAMT overhead).
def xav_a64_sa_ins_blk(b: int, q: list[Any]) -> list[Any]:
    if (q is None):
        return [b]
    elif al_num_eq(b, head(q)):
        return q
    elif (b < head(q)):
        return cons(b, q)
    else:
        return cons(head(q), xav_a64_sa_ins_blk(b, tail(q)))

# Test whether GPR `r` (`0..28`) has its unboxed `nt5` bit (bits `30..58` of `tcm`) set.
def xav_a64_tcm_nt5_p(tcm: int, r: int) -> bool:
    return (
        al_bool((r >= 0)) and
        (al_bool((r < 29)) and al_bool((not al_num_eq(((tcm >> 30) & xav_bit(r)), 0))))
    )

# Set or clear GPR `r`'s `nt5` bit (`30+r`) in packed `tcm` without altering low 30 TC-derived bits.
def xav_a64_tcm_set_nt5(tcm: int, r: int, on: bool) -> int:
    if ((r < 0) or (r >= 29)):
        return tcm
    else:
        b = al_wrap((1 << (al_wrap((30 + r)) & 63)))
        if al_truthy(on):
            return (tcm | b)
        else:
            return (tcm & (b ^ 576460752303423487))

# Compute 5-bit non-zero lane mask of a 60-bit packed 5x12-bit provenance word `w` in O(1) without loops.
# local
def xav_a64_p5_nz(w: int) -> int:
    if al_num_eq(w, 0):
        return 0
    else:
        return ((0 if al_num_eq((w & 4095), 0) else 1) | ((0 if al_num_eq((w & 16773120), 0) else 2) | ((0 if al_num_eq((w & 68702699520), 0) else 4) | ((0 if al_num_eq((w & 281406257233920), 0) else 8) | (0 if al_num_eq((w & 1152640029630136320), 0) else 16)))))

# Compute 29-bit mask of GPRs `0..28` with non-zero provenance in packed summary state `sv` in O(1).
# local
def xav_a64_sa_nz29(sv: list[Any], _r: int, _acc: int) -> int:
    return (xav_a64_p5_nz(al_at(sv, 0)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 1)) << 5)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 2)) << 10)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 3)) << 15)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 4)) << 20)) | al_wrap(((xav_a64_p5_nz(al_at(sv, 5)) & 15) << 25)))))))

# Join packed `tcm` (`bits 0..29` = OR of TC-derived GPRs; `bits 30..58` = `nt5` intersection with clean-reg vacuity).
def xav_a64_tcm_join(ov: list[Any], sv: list[Any]) -> int:
    ta = al_at(ov, 10)
    tb = al_at(sv, 10)
    tlo = ((ta & 1073741823) | (tb & 1073741823))
    na = (ta >> 30)
    nb = (tb >> 30)
    if al_num_eq(na, nb):
        return (tlo | al_wrap((na << 30)))
    else:
        nza = xav_a64_sa_nz29(ov, 0, 0)
        nzb = xav_a64_sa_nz29(sv, 0, 0)
        nj = ((na | (nza ^ 536870911)) & (nb | (nzb ^ 536870911)))
        return (tlo | al_wrap((nj << 30)))

# Update `sp-off` across `movk d imm hw` (maintaining 48-bit `x1` constant in key `390`).
def xav_a64_sa_movk_spoff(ins: list[Any], d, sp_off):
    so0 = (None if (sp_off is None) else xav_a64_spoff_del(sp_off, d))
    if (al_equal(d, 1) and (not (sp_off is None)) and (390 in sp_off) and (xav_i3(ins) <= 2)):
        ok = sp_off.get(390)
        hw = xav_i3(ins)
        lo = (ok & 281474976710655)
        nk = ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63))))
        return map_put(({} if (so0 is None) else so0), 390, nk)
    else:
        return so0

# Compute updated `nt5` bit for `d` on a 2-source ALU/csel op (preserving `nt5` on `csel` when both operands are clean
# or `nt5`), returning updated packed `tcm`.
def xav_a64_sa_csel_tcm(op: str, d: int, s1, s2, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, nt: int) -> int:
    on = (
        (
            (
                True
                if al_num_eq(xav_a64_p_get(s2, p0, p1, p2, p3, p4, p5), 0)
                else (xav_a64_tcm_nt5_p(nt, s2) if al_truthy(fixnump(s2)) else None)
            )
            if al_truthy((
                True
                if al_num_eq(xav_a64_p_get(s1, p0, p1, p2, p3, p4, p5), 0)
                else (xav_a64_tcm_nt5_p(nt, s1) if al_truthy(fixnump(s1)) else None)
            ))
            else None
        )
        if al_eq(op, sym("csel"))
        else None
    )
    return xav_a64_tcm_set_nt5(nt, d, on)

# Update `tcm` across a 1-source ALU op (`mov-rr`, `and-bm`, `add-i`, etc.), preserving low TC bits and high `nt5` bits.
def xav_a64_sa_alu1_tcm(op: str, ins: list[Any], d: int, sr, v: int, is_bm: bool, tcm: int) -> int:
    db = xav_bit(d)
    k = (db ^ 2147483647)
    sb = (xav_bit(sr) if (al_truthy(fixnump(sr)) and (sr >= 0) and (sr < 31)) else 0)
    nt0 = (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
    nt1 = (
        (nt0 | db)
        if ((not al_num_eq(((tcm & 1073741823) & sb), 0)) and (not al_truthy(is_bm)))
        else nt0
    )
    return xav_a64_tcm_set_nt5(nt1, d, al_or(
        (
            (xav_a64_tcm_nt5_p(tcm, sr) if al_truthy(fixnump(sr)) else None)
            if al_eq(op, sym("mov-rr"))
            else None
        ),
        lambda: (
            (al_eq(op, sym("and-bm")) and (al_equal(xav_i3(ins), 61) and al_equal(xav_i4(ins), 60))) or
            al_bool(al_num_eq(v, 0))
        )
    ))

# Refine `sp-off` after a 1-source ALU op: record 48-bit `x1` constant on `mov-rr 1 sr`.
def xav_a64_sa_alu1_spoff(op: str, imap: list[Any], i: int, d, sr, so1a):
    if (al_eq(op, sym("mov-rr")) and
        al_equal(d, 1) and
        al_truthy(fixnump(sr)) and
        (sr >= 0) and
        (sr < 30)):
        k1 = xav_a64_sa_find_k48(imap, al_wrap((i - 1)), (al_wrap((i - 12)) if (al_wrap((i - 12)) > 0) else 0), sr)
        if al_truthy(xav_a64_k48_p(k1)):
            return map_put(({} if (so1a is None) else so1a), 390, k1)
        else:
            return so1a
    else:
        return so1a

# Advance the AArch64 unwritten stack byte set (state slot 32, entry-SP-relative ascending disjoint ranges via `xav-us-*`):
# lowering sp adds newly allocated bytes as unwritten, raising sp drops freed bytes, `stp-pre` writes `[nsp, nsp+16)`
# (except the frame-record and catch-top spills, which stay protected separately) and any own-frame store cuts its span.
def xav_a64_step_us(ins: list[Any], st: list[Any], nsp: int):
    op = head(ins)
    old_sp = al_at(st, 0)
    u0 = al_at(st, 32)
    if (al_eq(op, sym("stp-pre")) and al_num_eq(xav_i3(ins), 31)):
        u1 = (xav_us_add(u0, al_wrap((nsp + 16)), old_sp, None) if (al_wrap((nsp + 16)) < old_sp) else u0)
        if (al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) or
            al_equal(ins, [sym("stp-pre"), 9, 30, 31, -2])):
            return u1
        else:
            return xav_us_cut(u1, nsp, al_wrap((nsp + 16)))
    elif (nsp < old_sp):
        return xav_us_add(u0, nsp, old_sp, None)
    elif (nsp > old_sp):
        return xav_us_drop_below(u0, nsp)
    elif (u0 is None):
        return None
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
            _s, base, lo, hi = xav_a64_store_span(ins)
            is_stk, boff = xav_a64_stk_base_off(base, st)
            if al_truthy(is_stk):
                return xav_us_cut(u0, al_wrap((boff + lo)), al_wrap((boff + hi)))
            else:
                return u0
        else:
            return u0

# Update `sp-off` across `ldp-off r1 r2 29 off` for spilled `4000+off` (`xstr_*` / `xba_dfk_*`) markers.
def xav_a64_sa_ldp_spoff(op: str, ins: list[Any], so0: Any, sp_off: Any):
    if (al_eq(op, sym("ldp-off")) and
        (not (sp_off is None)) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins))) and
        (xav_i4(ins) < 0) and
        (xav_i4(ins) >= -125)):
        o1 = al_wrap((8 * xav_i4(ins)))
        o2 = al_wrap((o1 + 8))
        k1 = al_wrap((4000 + o1))
        k2 = al_wrap((4000 + o2))
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        s1 = (
            map_put(({} if (so0 is None) else so0), al_wrap((300 + r1)), sp_off.get(k1))
            if (al_truthy(fixnump(r1)) and (r1 >= 0) and (r1 < 30) and (k1 in sp_off))
            else so0
        )
        if (al_truthy(fixnump(r2)) and (r2 >= 0) and (r2 < 30) and (k2 in sp_off)):
            return map_put(({} if (s1 is None) else s1), al_wrap((300 + r2)), sp_off.get(k2))
        else:
            return s1
    else:
        return so0

# Update `(values sp-off spm tcm)` across a single-register load `(ldur-x/ldr-x/...)` into `d` from `(b, off)`,
# preserving `100+d` alias slots (only when `has-wr`), `4000+off` `xstr_*` spills, and `380` `may-t5 == 0` spills.
def xav_a64_sa_ld_spoff(op: str, ins: list[Any], d: int, off: int, sp_off, spm1a: int, tcm1a: int, has_wr: bool) -> tuple[Any, int, int]:
    is_x = ((al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) and al_equal(xav_i2(ins), 29))
    so0 = (None if (sp_off is None) else xav_a64_spoff_del(sp_off, d))
    so1a = (
        map_put(({} if (so0 is None) else so0), al_wrap((100 + d)), off)
        if (al_truthy(has_wr) and al_truthy(is_x) and (d < 19) and (off < 0))
        else so0
    )
    so1 = (
        map_put(({} if (so1a is None) else so1a), al_wrap((300 + d)), sp_off.get(al_wrap((4000 + off))))
        if (al_truthy(is_x) and
            (off < 0) and
            (off >= -1000) and
            (not (sp_off is None)) and
            (al_wrap((4000 + off)) in sp_off))
        else so1a
    )
    hit380 = (
        (
            al_bool((not (sp_off is None))) and
            (al_bool((380 in sp_off)) and al_bool(al_num_eq(off, sp_off.get(380))))
        )
        if al_truthy(is_x)
        else None
    )
    tcm1 = xav_a64_tcm_set_nt5(tcm1a, d, hit380)
    spm1 = ((spm1a | 8796093022208) if (al_truthy(hit380) and al_num_eq(d, 0)) else ((spm1a | 17592186044416) if (al_truthy(hit380) and al_num_eq(d, 1)) else spm1a))
    return (so1, spm1, tcm1)

# Update `tcm[30..58]` across `(ldp-off/ldp-post r1 r2 b imm)`, clearing overwritten `r1`/`r2` bits and restoring `380`.
def xav_a64_sa_ldp_tcm(op: str, r1: int, r2: int, b: int, off: int, sp_off, tcm0: int) -> int:
    t1 = xav_a64_tcm_set_nt5(xav_a64_tcm_set_nt5(tcm0, r1, None), r2, None)
    if (al_eq(op, sym("ldp-off")) and al_equal(b, 29) and (not (sp_off is None)) and (380 in sp_off)):
        if al_num_eq(sp_off.get(380), off):
            return xav_a64_tcm_set_nt5(t1, r1, True)
        elif al_num_eq(sp_off.get(380), al_wrap((off + 8))):
            return xav_a64_tcm_set_nt5(t1, r2, True)
        else:
            return t1
    else:
        return t1

# Scan backward from `j` down to `s` (stopping at any label, call, or write to `x1`) to find a spill `(stur-x 1 29 off)`
# matching `off < 0` so a `:ok`/`:err` MV-discriminant clearing `x1` also clears its spilled frame copy.
def xav_a64_sa_find_x1_spill(imap: list[Any], s: int, j: int) -> int:
    if (j < s):
        return 0
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
            al_equal(xav_i1(ins), 1) and
            al_equal(xav_i2(ins), 29) and
            al_truthy(fixnump(xav_i3(ins))) and
            (xav_i3(ins) < 0)):
            return xav_i3(ins)
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("ret"))):
            return 0
        elif (not al_num_eq((xav_a64_gpr_write_mask(ins) & 2), 0)):
            return 0
        else:
            return xav_a64_sa_find_x1_spill(imap, s, al_wrap((j - 1)))

# Apply callee summary `sv` (returns, FP, TC-out, store sinks) to caller's provenance state, or runtime field-reader mask
# `rt-pm`; when `staged-p` holds (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`), GPR args come from `sp-staged`.
def xav_a64_sa_call_effect(sv, rt_pm: int, p0: int, p1: int, fp0: int, fp1: int, fph: int, tc, staged_p: bool, sp_staged: int, tc_probe: int) -> tuple[int, int, int, int, int, Any, int, int]:
    d815 = (fp1 & 1152640029630136320)
    if (not al_num_eq(rt_pm, 0)):
        return (xav_a64_sa_apply_dep(rt_pm, p0, p1, 0, 0), 0, 0, d815, 0, tc, 0, 0)
    elif (sv is None):
        return (0, 0, 0, d815, 0, tc, 0, 0)
    else:
        afp = xav_a64_fp_caller_union(fp0, fp1, fph)
        tr_raw = (al_at(sv, 7) if (al_len(sv) >= 8) else 8589934591)
        tcrd = ((tr_raw & 8589934591) | al_wrap((((tr_raw >> 51) & 255) << 51)))
        tsink = xav_a64_sa_tsink_mask(tr_raw)
        atc, ptcr = xav_a64_sa_tc_arg_for(tc, tcrd, 0, 0, tc_probe)
        atc_st, _ps = ((atc, ptcr) if al_num_eq(tsink, tcrd) else xav_a64_sa_tc_arg_for(tc, tsink, 0, 0, tc_probe))
        gen = al_at(sv, 0)
        g0 = al_at(sv, 1)
        g1 = al_at(sv, 2)
        f0 = al_at(sv, 3)
        f1 = al_at(sv, 4)
        meta = al_at(sv, 5)
        r0 = ((0 if al_num_eq((gen & 1), 0) else 1024) | xav_a64_sa_apply_dep((g0 & 1023), p0, p1, afp, atc))
        r1 = ((0 if al_num_eq((gen & 2), 0) else 1024) | xav_a64_sa_apply_dep(((g0 >> 10) & 1023), p0, p1, afp, atc))
        r2 = ((0 if al_num_eq((gen & 4), 0) else 1024) | xav_a64_sa_apply_dep(((g0 >> 20) & 1023), p0, p1, afp, atc))
        r3 = ((0 if al_num_eq((gen & 8), 0) else 1024) | xav_a64_sa_apply_dep(((g0 >> 30) & 1023), p0, p1, afp, atc))
        r4 = ((0 if al_num_eq((gen & 16), 0) else 1024) | xav_a64_sa_apply_dep((g1 & 1023), p0, p1, afp, atc))
        r5 = ((0 if al_num_eq((gen & 32), 0) else 1024) | xav_a64_sa_apply_dep(((g1 >> 10) & 1023), p0, p1, afp, atc))
        r6 = ((0 if al_num_eq((gen & 64), 0) else 1024) | xav_a64_sa_apply_dep(((g1 >> 20) & 1023), p0, p1, afp, atc))
        r7 = ((0 if al_num_eq((gen & 128), 0) else 1024) | xav_a64_sa_apply_dep(((g1 >> 30) & 1023), p0, p1, afp, atc))
        np0 = (r0 | (al_wrap((r1 << 12)) | (al_wrap((r2 << 24)) | (al_wrap((r3 << 36)) | al_wrap((r4 << 48))))))
        np1 = (r5 | (al_wrap((r6 << 12)) | al_wrap((r7 << 24))))
        d0 = ((0 if al_num_eq((gen & 256), 0) else 1024) | xav_a64_sa_apply_dep((f0 & 1023), p0, p1, afp, atc))
        d1 = ((0 if al_num_eq((gen & 512), 0) else 1024) | xav_a64_sa_apply_dep(((f0 >> 10) & 1023), p0, p1, afp, atc))
        d2 = ((0 if al_num_eq((gen & 1024), 0) else 1024) | xav_a64_sa_apply_dep(((f0 >> 20) & 1023), p0, p1, afp, atc))
        d3 = ((0 if al_num_eq((gen & 2048), 0) else 1024) | xav_a64_sa_apply_dep(((f0 >> 30) & 1023), p0, p1, afp, atc))
        d4 = ((0 if al_num_eq((gen & 4096), 0) else 1024) | xav_a64_sa_apply_dep((f1 & 1023), p0, p1, afp, atc))
        d5 = ((0 if al_num_eq((gen & 8192), 0) else 1024) | xav_a64_sa_apply_dep(((f1 >> 10) & 1023), p0, p1, afp, atc))
        d6 = ((0 if al_num_eq((gen & 16384), 0) else 1024) | xav_a64_sa_apply_dep(((f1 >> 20) & 1023), p0, p1, afp, atc))
        d7 = ((0 if al_num_eq((gen & 32768), 0) else 1024) | xav_a64_sa_apply_dep(((f1 >> 30) & 1023), p0, p1, afp, atc))
        nfp0 = (d0 | (al_wrap((d1 << 12)) | (al_wrap((d2 << 24)) | (al_wrap((d3 << 36)) | al_wrap((d4 << 48))))))
        fhi_g = ((gen >> 24) & 65535)
        fhi_m = ((meta >> 30) & 65535)
        fhi_p = xav_a64_sa_apply_dep(((meta >> 20) & 1023), p0, p1, afp, atc)
        fhi_v = ((0 if al_num_eq(fhi_g, 0) else 1024) | fhi_p)
        nfph = (fhi_g | (0 if al_num_eq(fhi_p, 0) else fhi_m))
        nfp1 = (d5 | (al_wrap((d6 << 12)) | (al_wrap((d7 << 24)) | (al_wrap((fhi_v << 36)) | d815))))
        tcv = ((0 if al_num_eq((gen & 1099511627776), 0) else 1024) | xav_a64_sa_apply_dep(((meta >> 10) & 1023), p0, p1, afp, atc))
        ntc = xav_a64_sa_tc_or_unk(tc, tcv)
        m10 = (meta & 1023)
        nstin0 = (
            (sp_staged | xav_a64_sa_apply_dep((m10 & 768), 0, 0, afp, atc_st))
            if al_truthy(staged_p)
            else xav_a64_sa_apply_dep(m10, p0, p1, afp, atc_st)
        )
        nstin = ((nstin0 & 1023) | (0 if al_num_eq((nstin0 & 2048), 0) else 512))
        ptcr1 = (ptcr if al_num_eq((nstin0 & 2048), 0) else (ptcr | 4294967296))
        return (np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr1)

# Remove `r` (its literal marker `300+r`, upper bound `500+r`, `cset` flag `5000`, and any `100+r` / `100+k -> r` alias)
# from `sp-off`.
def xav_a64_spoff_del(so, r: int):
    if (so is None):
        return None
    else:
        s0a = (map_del(so, al_wrap((300 + r))) if (al_wrap((300 + r)) in so) else so)
        s0b0 = (map_del(s0a, al_wrap((500 + r))) if (al_wrap((500 + r)) in s0a) else s0a)
        s0b1 = (
            s0b0
            if (not (5030 in s0b0))
            else al_map_fold((lambda m, k, v: (
                map_del(m, k)
                if ((k >= 5000) and
                    (k < 5030) and
                    (al_num_eq(r, al_wrap((k - 5000))) or al_num_eq(r, ((v >> 12) & 31))))
                else m
            )), s0b0, s0b0)
        )
        s0b = ((map_del(s0b1, 390) if (390 in s0b1) else s0b1) if al_num_eq(r, 1) else s0b1)
        s0c = (
            (
                lambda rm, rb:
                    (map_del(map_del((map_del(s0b, 393) if (393 in s0b) else s0b), 391), 392) if al_num_eq(r, al_map_get_or(s0b, 393, 1)) else ((
                        lambda rm1:
                            (
                                map_del(map_del((map_del(s0b, 393) if (393 in s0b) else s0b), 391), 392)
                                if al_num_eq(rm1, 0)
                                else map_put(s0b, 392, rm1)
                            )
                    )((rm & (rb ^ 1073741823))) if (not al_num_eq((rm & rb), 0)) else s0b))
            )(s0b.get(392), xav_bit(r))
            if ((391 in s0b) and (392 in s0b))
            else s0b
        )
        s1 = (map_del(s0c, r) if (r in s0c) else s0c)
        s2 = (map_del(s1, al_wrap((100 + r))) if ((r < 19) and (al_wrap((100 + r)) in s1)) else s1)
        s3 = (map_del((map_del(s2, 200) if (200 in s2) else s2), 201) if al_num_eq(r, 0) else s2)
        s4 = (
            al_map_fold((lambda m, k, v: (map_del(m, k) if ((k >= 100) and (k < 119) and al_num_eq(v, r)) else m)), s3, s3)
            if ((r >= 19) and (r <= 25))
            else s3
        )
        if al_num_eq(al_len(s4), 0):
            return None
        else:
            return s4

# Drop `sp-off` alias keys (`100..200`) and spilled-marker keys (`3000..3999`, encoding `4000+off`) whose `x29` word
# overlaps `[lo, hi)` (or every such key when `drop-all` is set for an unknown-offset frame alias).
def xav_a64_spoff_inval_slot(so, lo: int, hi: int, drop_all: bool):
    if (so is None):
        return None
    else:
        s1 = al_map_fold((lambda m, k, v: (map_del(m, k) if ((k >= 3000) and
            (k < 4000) and
            (al_truthy(drop_all) or ((al_wrap((k - 4000)) < hi) and (al_wrap((k - 3992)) > lo)))) else (map_del(m, k) if ((k >= 100) and
            (k < 210) and
            (v < 0) and
            (al_truthy(drop_all) or ((v < hi) and (al_wrap((v + 8)) > lo)))) else m))), so, so)
        if al_num_eq(al_len(s1), 0):
            return None
        else:
            return s1

# Remove all registers in 30-bit mask `wm` (and caller-saved `100..118`/`200` on calls) from `sp-off`.
def xav_a64_spoff_del_mask(so, wm: int):
    if ((so is None) or al_num_eq(wm, 0)):
        return so
    else:
        r = xav_a64_first_bit(wm, 0)
        return xav_a64_spoff_del_mask(xav_a64_spoff_del(so, r), (wm & al_wrap((wm - 1))))

# Join two `sp-off` maps: exact agreement on offsets/markers and `max` on `500..529` unsigned upper bounds.
def xav_a64_spoff_join(a, b):
    if al_eq(a, b):
        return a
    elif ((a is None) or (b is None)):
        return None
    else:
        m = al_map_fold((lambda acc, k, v: (
            acc
            if (not (k in b))
            else (
                lambda vb:
                    (map_put(acc, k, v) if al_num_eq(vb, v) else (map_put(acc, k, (v if (v > vb) else vb)) if ((k >= 500) and (k < 530) and (v < 2147483648) and (vb < 2147483648)) else acc))
            )(b.get(k))
        )), {}, a)
        if al_num_eq(al_len(m), 0):
            return None
        else:
            return m

# Extract the effective TC store-sink mask from summary slot `tr` (using probed `tsink[0..7]` when bit 41 is set,
# probed `tsink[8..15]` when bit 50 is set, preserving high slot count `hi-n` in bits 51..58, and falling back otherwise).
def xav_a64_sa_tsink_mask(tr: int) -> int:
    lo = (((tr >> 33) & 255) if (not al_num_eq((tr & 2199023255552), 0)) else (tr & 255))
    hi = (
        al_wrap((((tr >> 42) & 255) << 8))
        if (not al_num_eq((tr & 1125899906842624), 0))
        else (tr & 65280)
    )
    hn = al_wrap((((tr >> 51) & 255) << 51))
    return (lo | (hi | (hn | (tr & 8589869056))))

# Update `sp-off` across generic `stp-off` frame-slot spills for `380` (`may-t5 == 0` slot), only recording `380` when
# the spilled register actually carries `gen` (bit 10) AND `nt5` in `tcm`.
def xav_a64_sa_generic_spoff(op: str, ins: list[Any], sp_off, tcm: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int):
    if (al_eq(op, sym("stp-off")) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins))) and
        (xav_i4(ins) < 0)):
        o1 = al_wrap((8 * xav_i4(ins)))
        o2 = al_wrap((o1 + 8))
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        k2 = (
            (
                al_bool((not al_num_eq((xav_a64_p_get(r2, p0, p1, p2, p3, p4, p5) & 1024), 0)))
                if al_truthy(xav_a64_tcm_nt5_p(tcm, r2))
                else None
            )
            if al_truthy(fixnump(r2))
            else None
        )
        k1 = (
            (
                al_bool((not al_num_eq((xav_a64_p_get(r1, p0, p1, p2, p3, p4, p5) & 1024), 0)))
                if al_truthy(xav_a64_tcm_nt5_p(tcm, r1))
                else None
            )
            if al_truthy(fixnump(r1))
            else None
        )
        if al_truthy(k2):
            return map_put(({} if (sp_off is None) else sp_off), 380, o2)
        elif al_truthy(k1):
            return map_put(({} if (sp_off is None) else sp_off), 380, o1)
        elif ((not (sp_off is None)) and
            (380 in sp_off) and
            (al_num_eq(sp_off.get(380), o1) or al_num_eq(sp_off.get(380), o2))):
            return map_del(sp_off, 380)
        else:
            return sp_off
    else:
        return sp_off

# When `eq-p` holds after `(cmp-i r k)` with `0 <= r < 30` and `0 <= k < 4096`, `r` equals small integer `k` and cannot
# hold any static label or pointer: clear `r`'s provenance and set `tcm`'s unboxed `nt5` bit `30+r`.
def xav_a64_sa_eq_small_clear(st: list[Any], imap: list[Any], s: int, i0: int, eq_p: bool) -> list[Any]:
    if ((not al_truthy(eq_p)) or (i0 < al_wrap((s + 1)))):
        return st
    else:
        p1 = al_at(imap, al_wrap((i0 - 1)))
        if (al_eq(head(p1), sym("cmp-i")) and
            al_truthy(fixnump(xav_i1(p1))) and
            (xav_i1(p1) >= 0) and
            (xav_i1(p1) < 30) and
            al_truthy(fixnump(xav_i2(p1))) and
            (xav_i2(p1) >= 0) and
            (xav_i2(p1) < 4096)):
            r = xav_i1(p1)
            if (al_num_eq(xav_a64_p_get(r, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), al_at(st, 4), al_at(st, 5)), 0) and
                al_truthy(xav_a64_tcm_nt5_p(al_at(st, 10), r))):
                return st
            else:
                q0, q1, q2, q3, q4, q5 = xav_a64_p_set(
    r,
    0,
    al_at(st, 0),
    al_at(st, 1),
    al_at(st, 2),
    al_at(st, 3),
    al_at(st, 4),
    al_at(st, 5)
)
                return [
                    q0,
                    q1,
                    q2,
                    q3,
                    q4,
                    q5,
                    al_at(st, 6),
                    al_at(st, 7),
                    al_at(st, 8),
                    al_at(st, 9),
                    xav_a64_tcm_set_nt5(al_at(st, 10), r, True),
                    al_at(st, 11),
                    al_at(st, 12),
                    al_at(st, 13),
                    al_at(st, 14),
                    al_at(st, 15),
                    al_at(st, 16)
                ]
        else:
            return st

# Check whether every caller GPR `0..7` carrying `gen` (bit 10) into callee `dep0` (`0..1023`) has `nt5` set in `tcm`
# (and neither FP nor TC `gen` enters `dep0`), so a callee with `may-t15 == 0` preserves `may-t15 == 0` on its result.
def xav_a64_sa_in_nt5_p(dep0: int, p0: int, p1: int, fp0: int, fp1: int, fph: int, tc, tcm: int) -> bool:
    if (((not al_num_eq((dep0 & 256), 0)) and
            (not al_num_eq((xav_a64_fp_caller_union(fp0, fp1, fph) & 1024), 0))) or
        ((not al_num_eq((dep0 & 512), 0)) and (not al_num_eq((xav_a64_sa_tc_out(tc) & 1024), 0)))):
        return None
    else:
        d8 = (dep0 & 255)
        nm = (tcm >> 30)
        if al_num_eq(d8, 0):
            return True
        else:
            return (
                (
                    al_bool(al_num_eq((d8 & 1), 0)) or
                    (al_bool(al_num_eq((p0 & 1024), 0)) or al_bool((not al_num_eq((nm & 1), 0))))
                ) and
                (
                    (
                        al_bool(al_num_eq((d8 & 2), 0)) or
                        (al_bool(al_num_eq(((p0 >> 12) & 1024), 0)) or al_bool((not al_num_eq((nm & 2), 0))))
                    ) and
                    (
                        (
                            al_bool(al_num_eq((d8 & 4), 0)) or
                            (al_bool(al_num_eq(((p0 >> 24) & 1024), 0)) or al_bool((not al_num_eq((nm & 4), 0))))
                        ) and
                        (
                            (
                                al_bool(al_num_eq((d8 & 8), 0)) or
                                (al_bool(al_num_eq(((p0 >> 36) & 1024), 0)) or al_bool((not al_num_eq((nm & 8), 0))))
                            ) and
                            (
                                (
                                    al_bool(al_num_eq((d8 & 16), 0)) or
                                    (al_bool(al_num_eq(((p0 >> 48) & 1024), 0)) or al_bool((not al_num_eq((nm & 16), 0))))
                                ) and
                                (
                                    (
                                        al_bool(al_num_eq((d8 & 32), 0)) or
                                        (al_bool(al_num_eq((p1 & 1024), 0)) or al_bool((not al_num_eq((nm & 32), 0))))
                                    ) and
                                    (
                                        (
                                            al_bool(al_num_eq((d8 & 64), 0)) or
                                            (al_bool(al_num_eq(((p1 >> 12) & 1024), 0)) or al_bool((not al_num_eq((nm & 64), 0))))
                                        ) and
                                        (
                                            al_bool(al_num_eq((d8 & 128), 0)) or
                                            (al_bool(al_num_eq(((p1 >> 24) & 1024), 0)) or al_bool((not al_num_eq((nm & 128), 0))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )

# Compute 30-bit mask of GPRs `0..29` whose bit 10 (`gen`) is set in packed summary state `sv`.
# local
def xav_a64_sa_gen30(sv: list[Any], r: int, acc: int) -> int:
    if (r >= 30):
        return acc
    else:
        v = xav_a64_p_get(r, al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), al_at(sv, 3), al_at(sv, 4), al_at(sv, 5))
        return xav_a64_sa_gen30(sv, al_wrap((r + 1)), (acc if al_num_eq((v & 1024), 0) else (acc | xav_bit(r))))

# Compute preserved `392` mask for `(k, rm, dr)` from one side against the other side's `(g-oth, h0-oth, x0-oth, h1-oth, x1-oth, p1-oth, so-oth)`.
# local
def xav_a64_sa_x1d_keep(k: int, rm: int, dr: int, g_oth: int, h0_oth: bool, x0_oth: int, h1_oth: bool, p1_oth: bool, so_oth) -> int:
    if al_truthy((
        (al_bool(al_num_eq(x0_oth, k)) if al_truthy(h0_oth) else None)
        if al_num_eq(dr, 0)
        else (
            (al_bool(al_num_eq(so_oth.get(390), k)) if al_truthy(h1_oth) else None)
            if al_num_eq(dr, 1)
            else None
        )
    )):
        return rm
    elif (al_truthy(p1_oth) and
        al_num_eq(so_oth.get(391), k) and
        al_num_eq(al_map_get_or(so_oth, 393, 1), dr)):
        return (rm & (so_oth.get(392) | (g_oth ^ 1073741823)))
    else:
        return (rm & (g_oth ^ 1073741823))

# Preserve or create `x0`/`x1`-discriminant diamond correlation `(391 -> k-err, 392 -> gen-rm, 393 -> dreg)` in
# `sp-off` across a summary CFG join of `ov` and `sv` (`soj` = key-wise join; a triple whose `393` disagreed is dropped).
def xav_a64_sa_merge_x1d(soj, soa, sob, ov: list[Any], sv: list[Any]):
    so0 = (
        (
            lambda m:
                (None if al_num_eq(al_len(m), 0) else m)
        )(map_del((map_del(soj, 391) if (391 in soj) else soj), 392))
        if ((not (soj is None)) and (392 in soj) and (not (393 in soj)))
        else soj
    )
    h0a = xav_a64_k48_p(al_at(ov, 16))
    h0b = xav_a64_k48_p(al_at(sv, 16))
    h1a = (al_bool((not (soa is None))) and al_bool((390 in soa)))
    h1b = (al_bool((not (sob is None))) and al_bool((390 in sob)))
    p1a = (al_bool((not (soa is None))) and (al_bool((391 in soa)) and al_bool((392 in soa))))
    p1b = (al_bool((not (sob is None))) and (al_bool((391 in sob)) and al_bool((392 in sob))))
    if ((not (al_truthy(h0a) or
            al_truthy(h0b) or
            al_truthy(h1a) or
            al_truthy(h1b) or
            al_truthy(p1a) or
            al_truthy(p1b))) or
        (al_truthy(h0a) and al_truthy(h0b) and al_num_eq(al_at(ov, 16), al_at(sv, 16)))):
        return so0
    else:
        ga = xav_a64_sa_gen30(ov, 0, 0)
        gb = xav_a64_sa_gen30(sv, 0, 0)
        ra = (ga & (gb ^ 1073741823))
        rb = (gb & (ga ^ 1073741823))
        ka = (
            (
                lambda k:
                    (
                        lambda dr:
                            (
                                lambda rm:
                                    xav_a64_sa_x1d_keep(k, rm, dr, gb, h0b, al_at(sv, 16), h1b, p1b, sob)
                            )((
                                    (soa.get(392) | ga)
                                    if (al_num_eq(dr, 0) and al_truthy(h0a) and al_num_eq(al_at(ov, 16), k))
                                    else soa.get(392)
                                ))
                    )(al_map_get_or(soa, 393, 1))
            )(soa.get(391))
            if al_truthy(p1a)
            else 0
        )
        kb = (
            (
                lambda k:
                    (
                        lambda dr:
                            (
                                lambda rm:
                                    xav_a64_sa_x1d_keep(k, rm, dr, ga, h0a, al_at(ov, 16), h1a, p1a, soa)
                            )((
                                    (sob.get(392) | gb)
                                    if (al_num_eq(dr, 0) and al_truthy(h0b) and al_num_eq(al_at(sv, 16), k))
                                    else sob.get(392)
                                ))
                    )(al_map_get_or(sob, 393, 1))
            )(sob.get(391))
            if (al_truthy(p1b) and al_num_eq(ka, 0))
            else 0
        )
        base = ({} if (so0 is None) else so0)
        if (ka > 0):
            return map_put(map_put(map_put(base, 391, soa.get(391)), 392, ka), 393, al_map_get_or(soa, 393, 1))
        elif (kb > 0):
            return map_put(map_put(map_put(base, 391, sob.get(391)), 392, kb), 393, al_map_get_or(sob, 393, 1))
        elif (al_truthy(h0a) and
            (ra > 0) and
            ((not al_truthy(h0b)) or al_num_eq(rb, 0) or (not al_num_eq((ra & 2), 0)))):
            return map_put(map_put(map_put(base, 391, al_at(ov, 16)), 392, ra), 393, 0)
        elif (al_truthy(h0b) and (rb > 0)):
            return map_put(map_put(map_put(base, 391, al_at(sv, 16)), 392, rb), 393, 0)
        elif (al_truthy(h0a) and (ra > 0)):
            return map_put(map_put(map_put(base, 391, al_at(ov, 16)), 392, ra), 393, 0)
        elif (al_truthy(h1a) and (ra > 0) and al_num_eq(rb, 0)):
            return map_put(map_put(map_put(base, 391, soa.get(390)), 392, ra), 393, 1)
        elif (al_truthy(h1b) and (rb > 0) and al_num_eq(ra, 0)):
            return map_put(map_put(map_put(base, 391, sob.get(390)), 392, rb), 393, 1)
        else:
            return so0

# Drop ONLY the high half (`clo-gen`, bits 30..59) of `sa-m` for register `r` (0..29) on `st`, keeping low `sa-m` intact.
def xav_a64_st_drop_hi(st: list[Any], r: int) -> list[Any]:
    if ((r < 0) or (r >= 30)):
        return st
    else:
        sa = al_at(st, 25)
        b = xav_bit(al_wrap((r + 30)))
        if al_num_eq((sa & b), 0):
            return st
        else:
            return map_put(xav_a64_st_clone(st), 25, (sa & (b ^ 1152921504606846975)))

# When `imap[s..i0]` ends in `(and-bm t r 0 2) (cmp-i t k) (bcond "eq"/"ne" _)` testing `(r & 7) == k`, return
# `(values r k)`; else `(values -1 -1)`.
# Scan backward up to 4 instructions from `j` (stopping at any label, call, or write to `tr`/`src`) to find
# `(and-bm tr src 0 2)` feeding `(cmp-i tr k) (bcond ...)`.
# local
def xav_a64_find_tag_and(imap: list[Any], s: int, j: int, tr: int, rem: int) -> int:
    if ((j < s) or (rem < 0)):
        return -1
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if (al_eq(op, sym("and-bm")) and
            al_equal(xav_i1(ins), tr) and
            al_equal(xav_i3(ins), 0) and
            al_equal(xav_i4(ins), 2) and
            al_truthy(fixnump(xav_i2(ins)))):
            return xav_i2(ins)
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("ret"))):
            return -1
        elif (not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(tr)), 0)):
            return -1
        else:
            sr = xav_a64_find_tag_and(imap, s, al_wrap((j - 1)), tr, al_wrap((rem - 1)))
            if ((sr >= 0) and al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(sr)), 0)):
                return sr
            else:
                return -1

# If `(at imap i0)` is a `bcond` preceded by `(cmp-i tr k)` whose `tr` comes from `(and-bm tr src 0 2)` within 4
# straight-line instructions (allowing fallthrough `bcond` with no intervening `lbl`, call, or write to `tr`/`src`),
# return `(values src k)`, else `(values -1 -1)`.
def xav_a64_tag_test_info(imap: list[Any], s: int, i0: int) -> tuple[int, int]:
    if (i0 < al_wrap((s + 1))):
        return (-1, -1)
    else:
        p1 = al_at(imap, al_wrap((i0 - 1)))
        if (al_eq(head(p1), sym("cmp-i")) and
            al_truthy(fixnump(xav_i1(p1))) and
            (xav_i1(p1) >= 0) and
            (xav_i1(p1) < 30) and
            al_truthy(fixnump(xav_i2(p1)))):
            sr = xav_a64_find_tag_and(imap, 0, al_wrap((i0 - 2)), xav_i1(p1), 4)
            if (sr >= 0):
                return (sr, xav_i2(p1))
            else:
                return (-1, -1)
        else:
            return (-1, -1)

# Per-register `sa-m` (both halves) reload transfer for `ldp-off` / `ldp-post` so taint on one 8-byte stack/TC word
# never smears onto its pair neighbor and `eslots` bit 16 restores into `hi` half.
def xav_a64_step_sa_ldp(ins: list[Any], st: list[Any], sa0: int, sa: int, hi0: int, hi: int, w30: int) -> int:
    op = head(ins)
    b = xav_i3(ins)
    bb = (xav_bit(b) if ((b >= 0) and (b < 30)) else 0)
    nhi_b = ((hi0 | w30) if (not al_num_eq((bb & hi), 0)) else hi0)
    if (not al_num_eq((bb & sa), 0)):
        return ((sa0 | w30) | al_wrap((nhi_b << 30)))
    else:
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        m1 = (xav_bit(r1) if ((r1 >= 0) and (r1 < 30)) else 0)
        m2 = (xav_bit(r2) if ((r2 >= 0) and (r2 < 30)) else 0)
        off = (al_wrap((8 * xav_i4(ins))) if al_eq(op, sym("ldp-off")) else 0)
        is_stk, boff = xav_a64_stk_base_off(b, st)
        if al_truthy(is_stk):
            lo = al_wrap((boff + off))
            es = al_at(st, 23)
            s1 = (True if (lo < al_at(st, 0)) else xav_a64_word_bit_overlap_p(es, lo, al_wrap((lo + 8)), 2))
            s2 = (
                True
                if (al_wrap((lo + 8)) < al_at(st, 0))
                else xav_a64_word_bit_overlap_p(es, al_wrap((lo + 8)), al_wrap((lo + 16)), 2)
            )
            h1 = xav_a64_word_bit_overlap_p(es, lo, al_wrap((lo + 8)), 16)
            h2 = xav_a64_word_bit_overlap_p(es, al_wrap((lo + 8)), al_wrap((lo + 16)), 16)
            return ((sa0 | ((m1 if al_truthy(s1) else 0) | (m2 if al_truthy(s2) else 0))) | al_wrap(((nhi_b | ((m1 if al_truthy(h1) else 0) | (m2 if al_truthy(h2) else 0))) << 30)))
        else:
            is_tc, toff = xav_a64_tc_base_off(b, al_at(st, 14))
            if al_truthy(is_tc):
                lo = al_wrap((toff + off))
                tcf = al_at(st, 24)
                sent = al_bool((-16 in tcf))
                s1 = al_or(
                    xav_a64_word_bit_overlap_p(tcf, lo, al_wrap((lo + 8)), 2),
                    lambda: (xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + 8))) if al_truthy(sent) else None)
                )
                s2 = al_or(
                    xav_a64_word_bit_overlap_p(tcf, al_wrap((lo + 8)), al_wrap((lo + 16)), 2),
                    lambda: (xav_a64_tc_wr_overlap_p(al_wrap((lo + 8)), al_wrap((lo + 16))) if al_truthy(sent) else None)
                )
                return ((sa0 | ((m1 if al_truthy(s1) else 0) | (m2 if al_truthy(s2) else 0))) | al_wrap((nhi_b << 30)))
            else:
                return (sa0 | al_wrap((nhi_b << 30)))

# Evaluate a precomputed 6-element summary `sv` at a call site with caller's 10-bit `sa` input mask `in10` in O(1),
# returning packed 41-bit `(g-ret-8 | (f-ret-32 << 8) | (tc-out << 40))`.
# local
def xav_a64_sa_eval_sum(sv: list[Any], in10: int) -> int:
    gen = al_at(sv, 0)
    if al_num_eq(in10, 0):
        return gen
    else:
        g0 = al_at(sv, 1)
        g1 = al_at(sv, 2)
        f0 = al_at(sv, 3)
        f1 = al_at(sv, 4)
        meta = al_at(sv, 5)
        gr = ((0 if al_num_eq(((g0 & 1023) & in10), 0) else 1) | ((0 if al_num_eq((((g0 >> 10) & 1023) & in10), 0) else 2) | ((0 if al_num_eq((((g0 >> 20) & 1023) & in10), 0) else 4) | ((0 if al_num_eq((((g0 >> 30) & 1023) & in10), 0) else 8) | ((0 if al_num_eq(((g1 & 1023) & in10), 0) else 16) | ((0 if al_num_eq((((g1 >> 10) & 1023) & in10), 0) else 32) | ((0 if al_num_eq((((g1 >> 20) & 1023) & in10), 0) else 64) | (0 if al_num_eq((((g1 >> 30) & 1023) & in10), 0) else 128))))))))
        fr0 = ((0 if al_num_eq(((f0 & 1023) & in10), 0) else 1) | ((0 if al_num_eq((((f0 >> 10) & 1023) & in10), 0) else 2) | ((0 if al_num_eq((((f0 >> 20) & 1023) & in10), 0) else 4) | ((0 if al_num_eq((((f0 >> 30) & 1023) & in10), 0) else 8) | ((0 if al_num_eq(((f1 & 1023) & in10), 0) else 16) | ((0 if al_num_eq((((f1 >> 10) & 1023) & in10), 0) else 32) | ((0 if al_num_eq((((f1 >> 20) & 1023) & in10), 0) else 64) | (0 if al_num_eq((((f1 >> 30) & 1023) & in10), 0) else 128))))))))
        fhi = (0 if al_num_eq((((meta >> 20) & 1023) & in10), 0) else al_wrap((((meta >> 30) & 65535) << 16)))
        tco = (0 if al_num_eq((((meta >> 10) & 1023) & in10), 0) else 1099511627776)
        return (gen | (gr | (al_wrap(((fr0 | fhi) << 8)) | tco)))

