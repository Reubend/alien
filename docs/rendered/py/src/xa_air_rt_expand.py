# [Alien pure view (python) | 247 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Returns true if form x is a proper list of exact length n.
def xa_air_rt_s_form_p(x, n):
    return (
        (al_bool(al_num_eq(xa_list_len(x), n)) if al_truthy(xa_air_proper_list_p(x)) else None)
        if pairp(x)
        else None
    )

# Validates a typed Alien-S identifier symbol, rejecting empty, nil/t, and reserved xa-s- names.
def xa_air_rt_s_name(x):
    if (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        s = symbol_to_string(x)
        if al_num_eq(al_len(s), 0):
            raise RuntimeError("Alien-S: empty identifier")
        elif ((al_len(s) >= 5) and al_equal(al_sub(s, 0, 5), "xa-s-")):
            raise RuntimeError("Alien-S: names beginning with xa-s- are reserved")
        else:
            return s
    else:
        raise RuntimeError("Alien-S: expected an identifier")

# Looks up an identifier in the typed Alien-S lexical environment or fails on unbound names.
def xa_air_rt_s_binding(x, env):
    nm = xa_air_rt_s_name(x)
    entry = xa_sb_get(nm, env)
    if (entry is None):
        raise RuntimeError(("Alien-S: unbound name " + nm))
    else:
        return tail(entry)

# Resolves a borrowed byte-slice parameter binding, rejecting scalar i64 locals.
def xa_air_rt_s_slice(x, env):
    b = xa_air_rt_s_binding(x, env)
    if pairp(b):
        return b
    else:
        raise RuntimeError("Alien-S: expected a (slice u8) parameter")

# Resolve a writable (slice u8 mut) parameter binding, rejecting read-only slices and scalars.
def xa_air_rt_s_mut_slice(x, env):
    b = xa_air_rt_s_binding(x, env)
    if (pairp(b) and al_truthy(nth(2, b))):
        return b
    else:
        raise RuntimeError("Alien-S: put! requires a (slice u8 mut) parameter")

# Parses typed Alien-S parameters into the lexical env, flattened 64-bit ABI params, and hoisted ptr binds.
def xa_air_rt_s_params(ps, env, abi_rev, ptr_rev):
    if (ps is None):
        return [env, reverse(abi_rev), reverse(ptr_rev)]
    else:
        p = head(ps)
        valid = (
            True
            if al_truthy(xa_air_rt_s_form_p(p, 2))
            else raise_err("Alien-S: expected (name type) parameter")
        )
        nm = xa_air_rt_s_name(head(p))
        ty = nth(1, p)
        if (not (xa_sb_get(nm, env) is None)):
            raise RuntimeError(("Alien-S: duplicate parameter " + nm))
        elif al_eq(ty, sym("i64")):
            return xa_air_rt_s_params(tail(ps), xa_sb_put(nm, sym("i64"), env), cons(p, abi_rev), ptr_rev)
        elif (al_equal(ty, [sym("slice"), sym("u8")]) or al_equal(ty, [sym("slice"), sym("u8"), sym("mut")])):
            base = string_to_symbol(("xa-s-base-" + nm))
            len_2 = string_to_symbol(("xa-s-len-" + nm))
            ptr = string_to_symbol(("xa-s-ptr-" + nm))
            mut = al_equal(ty, [sym("slice"), sym("u8"), sym("mut")])
            return xa_air_rt_s_params(tail(ps), xa_sb_put(nm, [ptr, len_2, mut, base], env), cons([len_2, sym("i64")], cons([base, sym("i64")], abi_rev)), cons([ptr, sym("ptr"), [sym("i64->ptr"), base]], ptr_rev))
        else:
            raise RuntimeError("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")

# Atom naming the constant zero in bounds facts.
def xa_air_rt_s_zero():
    return "xa-s-zero"

# Returns true if k is an integer with |k| < 2^31, the only constants bounds facts carry.
def xa_air_rt_s_small_p(k):
    return (
        numberp(k) and
        (al_bool((not f64p(k))) and (al_bool((k >= -2147483648)) and al_bool((k <= 2147483647))))
    )

# Records the tightest fact per pair. Bounds relative to zero may describe the entire signed range.
def xa_air_rt_s_fact_add(fs, a, b, c):
    if (not (al_truthy(xa_air_rt_s_small_p(c)) or
        ((al_equal(a, xa_air_rt_s_zero()) or al_equal(b, xa_air_rt_s_zero())) and
            (c >= -9223372036854775808) and
            (c <= 9223372036854775808)))):
        return fs
    elif (al_equal(a, b) and (c >= 0)):
        return fs
    else:
        return xa_air_rt_s_fact_add_loop(fs, fs, a, b, c, None)

# Scans for an existing (a b c') fact: keeps fs when c' <= c, replaces it when c is tighter, else prepends.
def xa_air_rt_s_fact_add_loop(fs, xs, a, b, c, acc):
    if (xs is None):
        return cons([a, b, c], fs)
    elif (al_equal(nth(0, head(xs)), a) and al_equal(nth(1, head(xs)), b)):
        if (nth(2, head(xs)) <= c):
            return fs
        else:
            return xa_rev_prepend(acc, cons([a, b, c], tail(xs)))
    else:
        return xa_air_rt_s_fact_add_loop(fs, tail(xs), a, b, c, cons(head(xs), acc))

# Records every fact of xs into fs.
def xa_air_rt_s_fact_add_all(fs, xs):
    if (xs is None):
        return fs
    else:
        return xa_air_rt_s_fact_add_all(xa_air_rt_s_fact_add(fs, nth(0, head(xs)), nth(1, head(xs)), nth(2, head(xs))), tail(xs))

# One Bellman-Ford pass: each fact (a b c) relaxes edge b -> a with weight c; returns (changed . dist).
def xa_air_rt_s_relax(cs, dist, changed):
    if (cs is None):
        return cons(changed, dist)
    else:
        c = head(cs)
        db = xa_sb_get_val(nth(1, c), dist)
        if (db is None):
            return xa_air_rt_s_relax(tail(cs), dist, changed)
        else:
            nd = (db + nth(2, c))
            da = xa_sb_get_val(nth(0, c), dist)
            if ((da is None) or (nd < da)):
                return xa_air_rt_s_relax(tail(cs), xa_sb_put(nth(0, c), nd, dist), True)
            else:
                return xa_air_rt_s_relax(tail(cs), dist, changed)

# Repeats relaxation passes until stable; returns nil if a pass still changes after the bound (contradictory facts).
def xa_air_rt_s_dists_loop(fs, dist, rounds):
    r = xa_air_rt_s_relax(fs, dist, None)
    if (head(r) is None):
        return tail(r)
    elif (rounds <= 0):
        return None
    else:
        return xa_air_rt_s_dists_loop(fs, tail(r), al_wrap((rounds - 1)))

# Maps each atom x reachable from src to the tightest c with x - src <= c, or nil when the facts contradict.
def xa_air_rt_s_dists(fs, src):
    return xa_air_rt_s_dists_loop(fs, xa_sb_put(src, 0, {}), xa_list_len(fs))

# Returns the tightest derivable c with a - b <= c, or nil when unbounded or contradictory.
def xa_air_rt_s_bound(fs, a, b):
    if al_equal(a, b):
        return 0
    else:
        d = xa_air_rt_s_dists(fs, b)
        if (d is None):
            return None
        else:
            return xa_sb_get_val(a, d)

# Returns true if fs holds a direct fact (a b c') with c' <= c (the common one-step case, no path search).
def xa_air_rt_s_direct_p(fs, a, b, c):
    if (fs is None):
        return None
    elif (al_equal(nth(0, head(fs)), a) and al_equal(nth(1, head(fs)), b) and (nth(2, head(fs)) <= c)):
        return True
    else:
        return xa_air_rt_s_direct_p(tail(fs), a, b, c)

# Returns true if a - b <= c follows from fs.
def xa_air_rt_s_prove(fs, a, b, c):
    if al_truthy(xa_air_rt_s_direct_p(fs, a, b, c)):
        return True
    else:
        k = xa_air_rt_s_bound(fs, a, b)
        return (al_bool((not (k is None))) and al_bool((k <= c)))

# Reverses every fact edge, so distances from x give bounds of x - y instead of y - x.
def xa_air_rt_s_rev(fs, acc):
    if (fs is None):
        return acc
    else:
        return xa_air_rt_s_rev(tail(fs), cons([nth(1, head(fs)), nth(0, head(fs)), nth(2, head(fs))], acc))

# Collects the distinct atoms mentioned by fs onto acc.
def xa_air_rt_s_atoms(fs, acc):
    if (fs is None):
        return acc
    else:
        a = nth(0, head(fs))
        b = nth(1, head(fs))
        acc1 = (acc if al_truthy(xa_air_rt_in_list_p(a, acc)) else cons(a, acc))
        return xa_air_rt_s_atoms(tail(fs), (acc1 if al_truthy(xa_air_rt_in_list_p(b, acc1)) else cons(b, acc1)))

# Adds edge (atom src 0) for every atom, giving one source that reaches the whole fact graph.
def xa_air_rt_s_src_edges(atoms, src, acc):
    if (atoms is None):
        return acc
    else:
        return xa_air_rt_s_src_edges(tail(atoms), src, cons([head(atoms), src, 0], acc))

# Returns true unless fs is contradictory (a negative cycle, i.e. an unreachable program point).
def xa_air_rt_s_feasible_p(fs):
    return al_bool((not (xa_air_rt_s_dists(xa_air_rt_s_src_edges(xa_air_rt_s_atoms(fs, None), "xa-s-src", fs), "xa-s-src") is None)))

# Splits fs around atom x into (ins outs rest): ins are (u x c) facts and outs are (x v c) facts. A self-loop
# (x x c) (c < 0: contradictory facts, an unreachable point) moves to rest as (zero zero c), keeping the
# contradiction without mentioning x.
def xa_air_rt_s_split(fs, x, ins, outs, rest):
    if (fs is None):
        return [ins, outs, rest]
    elif (al_equal(nth(0, head(fs)), x) and al_equal(nth(1, head(fs)), x)):
        return xa_air_rt_s_split(tail(fs), x, ins, outs, cons([xa_air_rt_s_zero(), xa_air_rt_s_zero(), nth(2, head(fs))], rest))
    elif al_equal(nth(1, head(fs)), x):
        return xa_air_rt_s_split(tail(fs), x, cons(head(fs), ins), outs, rest)
    elif al_equal(nth(0, head(fs)), x):
        return xa_air_rt_s_split(tail(fs), x, ins, cons(head(fs), outs), rest)
    else:
        return xa_air_rt_s_split(tail(fs), x, ins, outs, cons(head(fs), rest))

# Combines one (u x c1) fact with every (x v c2) fact into u - v <= c1 + c2.
def xa_air_rt_s_elim_pair(in_, outs, fs):
    if (outs is None):
        return fs
    else:
        return xa_air_rt_s_elim_pair(in_, tail(outs), xa_air_rt_s_fact_add(fs, nth(0, in_), nth(1, head(outs)), (nth(2, in_) + nth(2, head(outs)))))

# Combines every (u x c1) fact with every (x v c2) fact.
def xa_air_rt_s_elim_ins(ins, outs, fs):
    if (ins is None):
        return fs
    else:
        return xa_air_rt_s_elim_ins(tail(ins), outs, xa_air_rt_s_elim_pair(head(ins), outs, fs))

# True when string s[i..end-1] consists of one or more ASCII digits.
def xa_air_rt_s_digits_p(s, i, end):
    if (i >= end):
        return True
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xa_air_rt_s_digits_p(s, al_wrap((i + 1)), end)
        else:
            return None

# True when atom a is a derived `xa-s-sar-<k>-<len-nm>` atom for slice length atom `len-nm`.
def xa_air_rt_s_sar_of_len_p(a, len_nm):
    slen = (1 + al_len(len_nm))
    alen = al_len(a)
    return (
        (
            (
                xa_air_rt_s_digits_p(a, 9, (alen - slen))
                if al_equal(al_sub(a, (alen - slen), alen), ("-" + len_nm))
                else None
            )
            if al_equal(al_sub(a, 0, 9), "xa-s-sar-")
            else None
        )
        if (alen > (9 + slen))
        else None
    )

# Collects all derived `xa-s-sar-<k>-<len-nm>` atoms present in `atoms`.
def xa_air_rt_s_sar_atoms_for(atoms, len_nm, acc):
    if (atoms is None):
        return acc
    else:
        a = head(atoms)
        return xa_air_rt_s_sar_atoms_for(tail(atoms), len_nm, (cons(a, acc) if al_truthy(xa_air_rt_s_sar_of_len_p(a, len_nm)) else acc))

# Forgets a single atom x while keeping every implied fact between other atoms (Fourier-Motzkin elimination).
def xa_air_rt_s_elim_one(fs, x):
    sp = xa_air_rt_s_split(fs, x, None, None, None)
    return xa_air_rt_s_elim_ins(nth(0, sp), nth(1, sp), nth(2, sp))

# Eliminates each atom in xs using single-atom Fourier-Motzkin elimination.
def xa_air_rt_s_elim_ones(fs, xs):
    if (xs is None):
        return fs
    else:
        return xa_air_rt_s_elim_ones(xa_air_rt_s_elim_one(fs, head(xs)), tail(xs))

# Forgets derived MMIO base-alignment atoms (`xa-s-al4-<len-nm>`, `xa-s-al8-<len-nm>`) for slice length `len-nm`.
def xa_air_rt_s_elim_mmio_align(fs, len_nm):
    return xa_air_rt_s_elim_ones(fs, [("xa-s-al4-" + len_nm), ("xa-s-al8-" + len_nm)])

# Forgets atom x (and any derived `xa-s-sar-*-<x>` and MMIO-alignment atoms when x is a slice length), keeping implied facts.
def xa_air_rt_s_elim(fs, x):
    fs1 = xa_air_rt_s_elim_one(fs, x)
    if ((al_len(x) >= 9) and al_equal(al_sub(x, 0, 9), "xa-s-len-")):
        return xa_air_rt_s_elim_mmio_align(xa_air_rt_s_elim_ones(fs1, xa_air_rt_s_sar_atoms_for(xa_air_rt_s_atoms(fs1, None), x, None)), x)
    else:
        return fs1

# Eliminates every atom named in xs.
def xa_air_rt_s_elim_all(fs, xs):
    if (xs is None):
        return fs
    else:
        return xa_air_rt_s_elim_all(xa_air_rt_s_elim(fs, head(xs)), tail(xs))

# Rewrites facts for x := x + k: (x b c) becomes (x b c+k) and (a x c) becomes (a x c-k); a self-loop
# (x x c) is unchanged by the shift.
def xa_air_rt_s_shift(fs, x, k, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        a = nth(0, f)
        b = nth(1, f)
        c = nth(2, f)
        return xa_air_rt_s_shift(tail(fs), x, k, (xa_air_rt_s_fact_add(acc, a, b, c) if (al_equal(a, x) and al_equal(b, x)) else (xa_air_rt_s_fact_add(acc, a, b, (c + k)) if al_equal(a, x) else (xa_air_rt_s_fact_add(acc, a, b, (c - k)) if al_equal(b, x) else xa_air_rt_s_fact_add(acc, a, b, c)))))

# Returns the larger of two bounds.
def xa_air_rt_s_max(a, b):
    if (a > b):
        return a
    else:
        return b

# Adds the join of both paths' bounds of each a - src (a in atoms) to acc.
def xa_air_rt_s_join_dst(atoms, src, d1, d2, acc):
    if (atoms is None):
        return acc
    else:
        a = head(atoms)
        e1 = (None if ((d1 is None) or al_equal(a, src)) else xa_sb_get_val(a, d1))
        e2 = (None if ((d2 is None) or al_equal(a, src)) else xa_sb_get_val(a, d2))
        return xa_air_rt_s_join_dst(tail(atoms), src, d1, d2, (
            acc
            if ((e1 is None) or (e2 is None))
            else xa_air_rt_s_fact_add(acc, a, src, xa_air_rt_s_max(e1, e2))
        ))

# Adds joined bounds for every source atom in srcs.
def xa_air_rt_s_join_src(srcs, atoms, f1, f2, acc):
    if (srcs is None):
        return acc
    else:
        b = head(srcs)
        return xa_air_rt_s_join_src(tail(srcs), atoms, f1, f2, xa_air_rt_s_join_dst(atoms, b, xa_air_rt_s_dists(f1, b), xa_air_rt_s_dists(f2, b), acc))

# Keeps the atoms of xs that also occur in ys.
def xa_air_rt_s_common(xs, ys, acc):
    if (xs is None):
        return acc
    elif al_truthy(xa_air_rt_in_list_p(head(xs), ys)):
        return xa_air_rt_s_common(tail(xs), ys, cons(head(xs), acc))
    else:
        return xa_air_rt_s_common(tail(xs), ys, acc)

# Facts holding after either of two paths: every bound derivable on both, at the weaker constant
# (only atoms mentioned on both paths can be bounded on both; a contradictory path contributes nothing).
def xa_air_rt_s_join(f1, f2):
    if al_equal(f1, f2):
        return f1
    elif (not al_truthy(xa_air_rt_s_feasible_p(f1))):
        return f2
    elif (not al_truthy(xa_air_rt_s_feasible_p(f2))):
        return f1
    else:
        atoms = xa_air_rt_s_common(xa_air_rt_s_atoms(f1, None), xa_air_rt_s_atoms(f2, None), None)
        return xa_air_rt_s_join_src(atoms, atoms, f1, f2, None)

# Joins a list of break-point fact sets into fs.
def xa_air_rt_s_join_all(fss, fs):
    if (fss is None):
        return fs
    else:
        return xa_air_rt_s_join_all(tail(fss), xa_air_rt_s_join(head(fss), fs))

# Returns true if the source expression x mentions any symbol in names.
def xa_air_rt_s_mentions_p(stk, names):
    if (stk is None):
        return None
    elif symbolp(head(stk)):
        if al_truthy(xa_air_rt_in_list_p(head(stk), names)):
            return True
        else:
            return xa_air_rt_s_mentions_p(tail(stk), names)
    elif pairp(head(stk)):
        return xa_air_rt_s_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names)
    else:
        return xa_air_rt_s_mentions_p(tail(stk), names)

# Collects the names assigned by set! anywhere in a statement worklist (conservatively ignoring shadowing).
def xa_air_rt_s_assigned(stk, acc):
    if (stk is None):
        return acc
    elif (not pairp(head(stk))):
        return xa_air_rt_s_assigned(tail(stk), acc)
    elif (al_eq(head(head(stk)), sym("set!")) and pairp(tail(head(stk))) and symbolp(nth(1, head(stk)))):
        nm = symbol_to_string(nth(1, head(stk)))
        return xa_air_rt_s_assigned(tail(stk), (acc if al_truthy(xa_air_rt_in_list_p(nm, acc)) else cons(nm, acc)))
    else:
        return xa_air_rt_s_assigned(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)

# Returns true if atom p plus constant k stays in i64 range: some fact bounds p away from the end k moves toward.
# Against zero the bound itself must leave room (k > 0: p <= e needs e <= INT64_MAX - k; k < 0: p >= -e needs
# e <= 2^63 + k); against another atom y (itself in i64 range) it must keep a margin of |k|.
def xa_air_rt_s_room_p(fs, p, k):
    if (al_equal(p, xa_air_rt_s_zero()) or al_num_eq(k, 0)):
        return True
    elif ((al_len(p) >= 9) and
        al_equal(al_sub(p, 0, 9), "xa-s-sar-") and
        al_truthy(xa_air_rt_s_small_p(k))):
        return True
    elif (k > 0):
        return xa_air_rt_s_room_keys(xa_air_rt_s_atoms(fs, None), xa_air_rt_s_dists(xa_air_rt_s_rev(fs, None), p), p, (0 - k), (9223372036854775807 - k))
    else:
        return xa_air_rt_s_room_keys(xa_air_rt_s_atoms(fs, None), xa_air_rt_s_dists(fs, p), p, k, (9223372036854775808 + k))

# Scans atoms ks for zero bounded by at most zcap in distance map d, or another non-p atom bounded by at most lim.
def xa_air_rt_s_room_keys(ks, d, p, lim, zcap):
    if ((ks is None) or (d is None)):
        return None
    else:
        e = (None if al_equal(head(ks), p) else xa_sb_get_val(head(ks), d))
        if (e is None):
            return xa_air_rt_s_room_keys(tail(ks), d, p, lim, zcap)
        elif al_equal(head(ks), xa_air_rt_s_zero()):
            if (e <= zcap):
                return True
            else:
                return xa_air_rt_s_room_keys(tail(ks), d, p, lim, zcap)
        elif (e <= lim):
            return True
        else:
            return xa_air_rt_s_room_keys(tail(ks), d, p, lim, zcap)

# Collects the symbols occurring anywhere in the forms of worklist stk onto acc.
def xa_air_rt_s_syms(stk, acc):
    if (stk is None):
        return acc
    elif symbolp(head(stk)):
        return xa_air_rt_s_syms(tail(stk), (
            acc
            if ((head(stk) is None) or al_truthy(xa_air_rt_in_list_p(head(stk), acc)))
            else cons(head(stk), acc)
        ))
    elif pairp(head(stk)):
        return xa_air_rt_s_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    else:
        return xa_air_rt_s_syms(tail(stk), acc)

# Collects the symbols of the forms in stk that can carry an index-relevant value onto acc: subforms headed by
# slice/field loads yield loaded data, so neither their slice nor their index symbols count.
def xa_air_rt_s_flow_syms(stk, acc):
    if (stk is None):
        return acc
    elif symbolp(head(stk)):
        return xa_air_rt_s_flow_syms(tail(stk), (
            acc
            if ((head(stk) is None) or al_truthy(xa_air_rt_in_list_p(head(stk), acc)))
            else cons(head(stk), acc)
        ))
    elif (pairp(head(stk)) and
        al_truthy(xa_air_rt_in_list_p(
            head(head(stk)),
            [
                sym("at"),
                sym("at-unchecked"),
                sym("load-u16"),
                sym("load-u32"),
                sym("load-u64"),
                sym("field-get")
            ]
        ))):
        return xa_air_rt_s_flow_syms(tail(stk), acc)
    elif pairp(head(stk)):
        return xa_air_rt_s_flow_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    else:
        return xa_air_rt_s_flow_syms(tail(stk), acc)

# Collects locals and slice lengths that can affect an index through a linear alias or a bounded ALU op.
def xa_air_rt_s_value_syms(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        if symbolp(x):
            return xa_air_rt_s_value_syms(tail(stk), (acc if ((x is None) or al_truthy(xa_air_rt_in_list_p(x, acc))) else cons(x, acc)))
        elif (al_truthy(xa_air_rt_s_form_p(x, 2)) and al_eq(head(x), sym("len"))):
            return xa_air_rt_s_value_syms(cons(nth(1, x), tail(stk)), acc)
        elif (al_truthy(xa_air_rt_s_form_p(x, 3)) and
            al_truthy(xa_air_rt_in_list_p(
                head(x),
                [sym("+"), sym("-"), sym("*"), sym("bit-and"), sym("shr"), sym("shl"), sym("sar")]
            ))):
            return xa_air_rt_s_value_syms(cons(nth(1, x), cons(nth(2, x), tail(stk))), acc)
        elif (al_truthy(xa_air_rt_s_form_p(x, 4)) and al_eq(head(x), sym("if"))):
            return xa_air_rt_s_value_syms(cons(nth(2, x), cons(nth(3, x), tail(stk))), acc)
        else:
            return xa_air_rt_s_value_syms(tail(stk), acc)

# Adds the symbols of xs missing from rel; returns (changed . rel).
def xa_air_rt_s_rel_add(xs, rel, changed):
    if (xs is None):
        return cons(changed, rel)
    elif al_truthy(xa_air_rt_in_list_p(head(xs), rel)):
        return xa_air_rt_s_rel_add(tail(xs), rel, changed)
    else:
        return xa_air_rt_s_rel_add(tail(xs), cons(head(xs), rel), True)

# Returns true if any symbol of xs is in rel.
def xa_air_rt_s_rel_any_p(xs, rel):
    if (xs is None):
        return None
    elif al_truthy(xa_air_rt_in_list_p(head(xs), rel)):
        return True
    else:
        return xa_air_rt_s_rel_any_p(tail(xs), rel)

# Relevance flows both ways across one assignment or binding of name x to e: a relevant x makes the symbols
# e may alias relevant, and a relevant one of them makes x relevant (x may alias it). Returns (changed . rel).
def xa_air_rt_s_rel_flow(x, e, rel, changed):
    xs = xa_air_rt_s_value_syms([e], None)
    if al_truthy(xa_air_rt_in_list_p(x, rel)):
        return xa_air_rt_s_rel_add(xs, rel, changed)
    elif al_truthy(xa_air_rt_s_rel_any_p(xs, rel)):
        return xa_air_rt_s_rel_add([x], rel, changed)
    else:
        return cons(changed, rel)

# Applies the relevance flow rule to every (name i64 init) binding of a let/let* list.
def xa_air_rt_s_rel_binds(bs, rel, changed):
    if (not pairp(bs)):
        return cons(changed, rel)
    elif (al_truthy(xa_air_rt_s_form_p(head(bs), 3)) and symbolp(head(head(bs)))):
        r = xa_air_rt_s_rel_flow(head(head(bs)), nth(2, head(bs)), rel, changed)
        return xa_air_rt_s_rel_binds(tail(bs), tail(r), head(r))
    else:
        return xa_air_rt_s_rel_binds(tail(bs), rel, changed)

# Returns `(list v)` if `while` form `f` has a constant-bound `(while (<|<= v HI) ... (set! v (+ v STEP)))` shape.
# local
def xa_air_rt_s_const_loop_var(f):
    c = nth(1, f)
    body = tail(tail(f))
    if (al_truthy(xa_air_rt_s_form_p(c, 3)) and
        (al_eq(head(c), sym("<")) or al_eq(head(c), sym("<="))) and
        symbolp(nth(1, c)) and
        pairp(body) and
        pairp(tail(body)) and
        al_truthy((
            lambda hi:
                (
                    (numberp(hi) and al_bool((not f64p(hi)))) or
                    (pairp(hi) and (al_eq(head(hi), sym("sizeof")) or al_eq(head(hi), sym("offsetof"))))
                )
        )(nth(2, c)))):
        v = nth(1, c)
        last = tail(xa_air_rt_s_split_last(body, None))
        if (al_truthy(xa_air_rt_s_form_p(last, 3)) and
            al_eq(head(last), sym("set!")) and
            al_eq(nth(1, last), v) and
            al_truthy(xa_air_rt_s_form_p(nth(2, last), 3)) and
            al_eq(head(nth(2, last)), sym("+")) and
            al_eq(nth(1, nth(2, last)), v) and
            numberp(nth(2, nth(2, last))) and
            (not f64p(nth(2, nth(2, last)))) and
            (nth(2, nth(2, last)) >= 1)):
            return [v]
        else:
            return None
    else:
        return None

# One relevance pass over a worklist of source forms: index operands of slice/field loads and stores are relevant;
# relevance flows both ways across assignments and bindings and to every symbol of a comparison that mentions a
# relevant one, plus counters of constant-bound loops eligible for unrolling. Returns (changed . rel).
def xa_air_rt_s_rel_pass(stk, rel, changed):
    if (stk is None):
        return cons(changed, rel)
    else:
        f = head(stk)
        if (not (pairp(f) and al_truthy(xa_air_proper_list_p(f)))):
            return xa_air_rt_s_rel_pass(tail(stk), rel, changed)
        else:
            op = head(f)
            n = xa_list_len(f)
            r = (xa_air_rt_s_rel_add(xa_air_rt_s_syms([nth(2, f)], None), rel, changed) if (al_truthy(xa_air_rt_in_list_p(
                    op,
                    [
                        sym("at"),
                        sym("load-u16"),
                        sym("load-u32"),
                        sym("load-u64"),
                        sym("put!"),
                        sym("put-u16!"),
                        sym("put-u32!"),
                        sym("put-u64!"),
                        sym("mmio-load-u8"),
                        sym("mmio-load-u16"),
                        sym("mmio-load-u32"),
                        sym("mmio-load-u64"),
                        sym("mmio-put-u8!"),
                        sym("mmio-put-u16!"),
                        sym("mmio-put-u32!"),
                        sym("mmio-put-u64!"),
                        sym("atomic-load-acq-u64"),
                        sym("atomic-store-rel-u64!"),
                        sym("atomic-cas-u64!"),
                        sym("atomic-xadd-u64!")
                    ]
                )) and
                (n >= 3)) else (xa_air_rt_s_rel_add(xa_air_rt_s_syms([nth(4, f)], None), rel, changed) if ((al_eq(op, sym("field-get")) or al_eq(op, sym("field-put!"))) and (n >= 5)) else (xa_air_rt_s_rel_flow(nth(1, f), nth(2, f), rel, changed) if (al_eq(op, sym("set!")) and al_num_eq(n, 3) and symbolp(nth(1, f))) else (xa_air_rt_s_rel_binds(nth(1, f), rel, changed) if ((al_eq(op, sym("let")) or al_eq(op, sym("let*"))) and (n >= 2)) else ((
                lambda cv:
                    (cons(changed, rel) if (cv is None) else xa_air_rt_s_rel_add(cv, rel, changed))
            )(xa_air_rt_s_const_loop_var(f)) if (al_eq(op, sym("while")) and (n >= 3)) else ((
                lambda xs:
                    (
                        xa_air_rt_s_rel_add(xs, rel, changed)
                        if al_truthy(xa_air_rt_s_rel_any_p(xs, rel))
                        else cons(changed, rel)
                    )
            )(xa_air_rt_s_flow_syms(tail(f), None)) if (al_num_eq(n, 3) and
                al_truthy(xa_air_rt_in_list_p(
                    op,
                    [
                        sym("<"),
                        sym("<="),
                        sym(">"),
                        sym(">="),
                        sym("="),
                        sym("!="),
                        sym("u<"),
                        sym("u<="),
                        sym("u>"),
                        sym("u>=")
                    ]
                ))) else cons(changed, rel)))))))
            return xa_air_rt_s_rel_pass(xa_append_fast((f if pairp(op) else tail(f)), tail(stk)), tail(r), head(r))

# Repeats relevance passes over the body until no symbol is added.
def xa_air_rt_s_rel_fix(body, rel):
    r = xa_air_rt_s_rel_pass(body, rel, None)
    if al_truthy(head(r)):
        return xa_air_rt_s_rel_fix(body, tail(r))
    else:
        return tail(r)

# Map of locals that can matter to a bounds proof (by name, flow-insensitively), seeded with the slice
# parameter names so locals tied to a length count; facts about other locals are never recorded, which keeps
# the fact graph small and only ever loses precision.
def xa_air_rt_s_relevant(body, seeds):
    return xa_air_rt_s_rel_map(xa_air_rt_s_rel_fix(body, seeds), {})

# Symbols of the slice parameters in a typed parameter list (the relevance seeds).
def xa_air_rt_s_slice_syms(ps, acc):
    if (not pairp(ps)):
        return acc
    elif (al_truthy(xa_air_rt_s_form_p(head(ps), 2)) and
        pairp(nth(1, head(ps))) and
        symbolp(head(head(ps)))):
        return xa_air_rt_s_slice_syms(tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_air_rt_s_slice_syms(tail(ps), acc)

# Converts a symbol list into a name-string set.
def xa_air_rt_s_rel_map(syms, m):
    if (syms is None):
        return m
    else:
        return xa_air_rt_s_rel_map(tail(syms), xa_sb_put(symbol_to_string(head(syms)), True, m))

# Returns true if fact atom a may carry facts: zero, slice lengths, sar-scaled lengths, and relevant locals.
def xa_air_rt_s_rel_p(a, env):
    rel = xa_sb_get_val("xa-s-rel", env)
    return (
        True
        if (rel is None)
        else (
            True
            if al_equal(a, xa_air_rt_s_zero())
            else (
                True
                if ((al_len(a) >= 9) and al_equal(al_sub(a, 0, 9), "xa-s-len-"))
                else (True if ((al_len(a) >= 9) and al_equal(al_sub(a, 0, 9), "xa-s-sar-")) else xa_sb_has_p(a, rel))
            )
        )
    )

# Returns k when x is an integer literal usable as a bounds-fact constant (|k| < 2^31), else nil.
def xa_air_rt_s_small_lit(x):
    if (numberp(x) and (not f64p(x)) and al_truthy(xa_air_rt_s_small_p(x))):
        return x
    else:
        return None

# Resolves a compile-time `(sizeof S)` or `(offsetof S f)` constant against env's struct-layout table, or nil.
def xa_air_rt_s_const_form(x, env):
    stbl = xa_sb_get_val("xa-s-structs", env)
    if ((stbl is None) or (not pairp(x))):
        return None
    elif (al_truthy(xa_air_rt_s_form_p(x, 2)) and al_eq(head(x), sym("sizeof")) and symbolp(nth(1, x))):
        se = xa_sb_get(symbol_to_string(nth(1, x)), stbl)
        if (se is None):
            return None
        else:
            return nth(0, tail(se))
    elif (al_truthy(xa_air_rt_s_form_p(x, 3)) and
        al_eq(head(x), sym("offsetof")) and
        symbolp(nth(1, x)) and
        symbolp(nth(2, x))):
        se = xa_sb_get(symbol_to_string(nth(1, x)), stbl)
        if (se is None):
            return None
        else:
            fe = xa_sb_get(symbol_to_string(nth(2, x)), nth(2, tail(se)))
            if (fe is None):
                return None
            else:
                return nth(0, tail(fe))
    else:
        return None

# Returns k when x is an integer literal or struct sizeof/offsetof constant with |k| < 2^31, else nil.
def xa_air_rt_s_small_lit_env(x, env):
    k = xa_air_rt_s_small_lit(x)
    if (not (k is None)):
        return k
    else:
        ck = xa_air_rt_s_const_form(x, env)
        if ((not (ck is None)) and al_truthy(xa_air_rt_s_small_p(ck))):
            return ck
        else:
            return None

# Canonical fact atom name for `(sar (len s) k)` given shift k and slice length atom `len-nm`.
def xa_air_rt_s_sar_atom(k, len_nm):
    return ("xa-s-sar-" + (number_to_string(k) + ("-" + len_nm)))

# Resolves the innermost term of a constant chain: an i64 local, `(len s)`, `(sar (len s) k)`, or a literal/const.
def xa_air_rt_s_lin_atom(x, env):
    k = xa_air_rt_s_small_lit_env(x, env)
    if (not (k is None)):
        return cons(xa_air_rt_s_zero(), k)
    elif symbolp(x):
        e = (None if (x is None) else xa_sb_get(symbol_to_string(x), env))
        if ((not (e is None)) and al_eq(tail(e), sym("i64"))):
            return cons(symbol_to_string(x), 0)
        else:
            return None
    elif (al_truthy(xa_air_rt_s_form_p(x, 2)) and al_eq(head(x), sym("len")) and symbolp(nth(1, x))):
        e = (None if (nth(1, x) is None) else xa_sb_get(symbol_to_string(nth(1, x)), env))
        if ((not (e is None)) and pairp(tail(e))):
            return cons(symbol_to_string(nth(1, tail(e))), 0)
        else:
            return None
    elif (al_truthy(xa_air_rt_s_form_p(x, 3)) and
        al_eq(head(x), sym("sar")) and
        al_truthy(xa_air_rt_s_form_p(nth(1, x), 2)) and
        al_eq(head(nth(1, x)), sym("len")) and
        symbolp(nth(1, nth(1, x)))):
        sh = xa_air_rt_s_small_lit_env(nth(2, x), env)
        e = (None if (nth(1, nth(1, x)) is None) else xa_sb_get(symbol_to_string(nth(1, nth(1, x))), env))
        if ((not (sh is None)) and (sh >= 1) and (sh <= 30) and (not (e is None)) and pairp(tail(e))):
            return cons(xa_air_rt_s_sar_atom(sh, symbol_to_string(nth(1, tail(e)))), 0)
        else:
            return None
    else:
        return None

# Peels `(+ e k)`, `(+ k e)` and `(- e k)` layers off x, pushing each constant (outermost last) onto ks.
# Returns (innermost-term . constants innermost-first).
def xa_air_rt_s_lin_peel(x, env, ks):
    if (al_truthy(xa_air_rt_s_form_p(x, 3)) and (al_eq(head(x), sym("+")) or al_eq(head(x), sym("-")))):
        kr = xa_air_rt_s_small_lit_env(nth(2, x), env)
        kl = (xa_air_rt_s_small_lit_env(nth(1, x), env) if al_eq(head(x), sym("+")) else None)
        if (not (kr is None)):
            return xa_air_rt_s_lin_peel(nth(1, x), env, cons((kr if al_eq(head(x), sym("+")) else (0 - kr)), ks))
        elif (not (kl is None)):
            return xa_air_rt_s_lin_peel(nth(2, x), env, cons(kl, ks))
        else:
            return cons(x, ks)
    else:
        return cons(x, ks)

# Adds the peeled constants innermost-first, requiring each partial sum atom + k to stay in i64 range.
def xa_air_rt_s_lin_sum(fs, p, k, ks):
    if (ks is None):
        return cons(p, k)
    else:
        k1 = (k + head(ks))
        if (al_truthy(xa_air_rt_s_small_p(k1)) and al_truthy(xa_air_rt_s_room_p(fs, p, k1))):
            return xa_air_rt_s_lin_sum(fs, p, k1, tail(ks))
        else:
            return None

# Returns (atom . k) when expression x equals atom + k without wrapping, or nil when x is not such a linear term.
def xa_air_rt_s_lin(x, env, fs):
    pk = xa_air_rt_s_lin_peel(x, env, None)
    base = xa_air_rt_s_lin_atom(head(pk), env)
    if (base is None):
        return None
    else:
        return xa_air_rt_s_lin_sum(fs, head(base), tail(base), tail(pk))

# Records lin(a) - lin(b) <= c when both sides are linear terms.
def xa_air_rt_s_fact_lin(fs, la, lb, c):
    if ((la is None) or (lb is None)):
        return fs
    else:
        return xa_air_rt_s_fact_add(fs, head(la), head(lb), ((c - tail(la)) + tail(lb)))

# Linear term of x when its atom may carry facts (see xa-air-rt-s-rel-p), else nil.
def xa_air_rt_s_rel_lin(x, env, fs):
    l = xa_air_rt_s_lin(x, env, fs)
    if ((not (l is None)) and al_truthy(xa_air_rt_s_rel_p(head(l), env))):
        return l
    else:
        return None

# Returns true if linear term l is provably >= 0.
def xa_air_rt_s_nonneg_p(fs, l):
    return (xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), head(l), tail(l)) if (not (l is None)) else None)

# Adds the facts implied by comparison `(op a b)` evaluating to pol.
def xa_air_rt_s_cmp_facts(op, a, b, pol, env, fs):
    if al_eq(op, sym(">")):
        return xa_air_rt_s_cmp_facts_lin(sym("<"), b, a, pol, env, fs)
    elif al_eq(op, sym(">=")):
        return xa_air_rt_s_cmp_facts_lin(sym("<="), b, a, pol, env, fs)
    elif al_eq(op, sym("u>")):
        return xa_air_rt_s_cmp_facts_lin(sym("u<"), b, a, pol, env, fs)
    elif al_eq(op, sym("u>=")):
        return xa_air_rt_s_cmp_facts_lin(sym("u<="), b, a, pol, env, fs)
    else:
        return xa_air_rt_s_cmp_facts_lin(op, a, b, pol, env, fs)

# Adds the facts of a normalized comparison (op is <, <=, =, !=, u< or u<=) evaluating to pol.
def xa_air_rt_s_cmp_facts_lin(op, a, b, pol, env, fs):
    fa = xa_air_rt_s_after_read(a, env, fs, fs)
    fs_2 = xa_air_rt_s_after_read(b, env, fs, fa)
    la = xa_air_rt_s_rel_lin(a, env, fs_2)
    lb = xa_air_rt_s_rel_lin(b, env, fs_2)
    z = cons(xa_air_rt_s_zero(), 0)
    if al_eq(op, sym("<")):
        if al_truthy(pol):
            return xa_air_rt_s_fact_lin(fs_2, la, lb, -1)
        else:
            return xa_air_rt_s_fact_lin(fs_2, lb, la, 0)
    elif al_eq(op, sym("<=")):
        if al_truthy(pol):
            return xa_air_rt_s_fact_lin(fs_2, la, lb, 0)
        else:
            return xa_air_rt_s_fact_lin(fs_2, lb, la, -1)
    elif ((al_eq(op, sym("=")) and al_truthy(pol)) or (al_eq(op, sym("!=")) and (not al_truthy(pol)))):
        return xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(fs_2, la, lb, 0), lb, la, 0)
    elif (al_eq(op, sym("u<")) or al_eq(op, sym("u<="))):
        strict = (-1 if al_eq(op, sym("u<")) else 0)
        if (al_truthy(pol) and al_truthy(xa_air_rt_s_nonneg_p(fs_2, lb))):
            return xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(fs_2, z, la, 0), la, lb, strict)
        elif ((not al_truthy(pol)) and al_truthy(xa_air_rt_s_nonneg_p(fs_2, la))):
            return xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(fs_2, z, lb, 0), lb, la, (-1 - strict))
        else:
            return fs_2
    else:
        return fs_2

# Adds the facts implied by bool condition c evaluating to pol (and/or/not follow short-circuit order).
def xa_air_rt_s_cond_facts(c, pol, env, fs):
    if (not (pairp(c) and al_truthy(xa_air_proper_list_p(c)))):
        return fs
    else:
        op = head(c)
        n = xa_list_len(c)
        if (al_eq(op, sym("not")) and al_num_eq(n, 2)):
            return xa_air_rt_s_cond_facts(nth(1, c), al_bool((not al_truthy(pol))), env, fs)
        elif al_eq(op, sym("and")):
            if al_truthy(pol):
                return xa_air_rt_s_conj_facts(tail(c), True, env, fs)
            else:
                return fs
        elif al_eq(op, sym("or")):
            if al_truthy(pol):
                return fs
            else:
                return xa_air_rt_s_conj_facts(tail(c), None, env, fs)
        elif (al_num_eq(n, 3) and
            al_truthy(xa_air_rt_in_list_p(
                op,
                [
                    sym("<"),
                    sym("<="),
                    sym(">"),
                    sym(">="),
                    sym("="),
                    sym("!="),
                    sym("u<"),
                    sym("u<="),
                    sym("u>"),
                    sym("u>=")
                ]
            ))):
            return xa_air_rt_s_cmp_facts(op, nth(1, c), nth(2, c), pol, env, fs)
        else:
            return fs

# Adds the facts of every operand of an and (pol true) or or (pol false) in evaluation order.
def xa_air_rt_s_conj_facts(cs, pol, env, fs):
    if (cs is None):
        return fs
    else:
        return xa_air_rt_s_conj_facts(tail(cs), pol, env, xa_air_rt_s_cond_facts(head(cs), pol, env, fs))

# Facts after local x takes the value of an if-expression: the join of both arms under their conditions.
def xa_air_rt_s_assign_if(fs, x, e, env):
    return xa_air_rt_s_join(xa_air_rt_s_assign(xa_air_rt_s_cond_facts(nth(1, e), True, env, fs), x, nth(2, e), env), xa_air_rt_s_assign(xa_air_rt_s_cond_facts(nth(1, e), None, env, fs), x, nth(3, e), env))

# Returns the absolute upper bound of a linear expression, if known against zero.
def xa_air_rt_s_upper(e, env, fs):
    l = xa_air_rt_s_lin(e, env, fs)
    hi = (None if (l is None) else xa_air_rt_s_bound(fs, head(l), xa_air_rt_s_zero()))
    if (hi is None):
        return None
    else:
        return (hi + tail(l))

# A nonnegative AND operand bounds the result above and clears its sign bit.
def xa_air_rt_s_mask_upper(e, env, fs):
    c = xa_air_rt_s_const_form(e, env)
    k = (e if numberp(e) else c)
    hi = (xa_air_rt_s_upper(e, env, fs) if (k is None) else k)
    if ((not (hi is None)) and
        (hi >= 0) and
        ((not (k is None)) or al_truthy(xa_air_rt_s_nonneg_p(fs, xa_air_rt_s_lin(e, env, fs))))):
        return hi
    else:
        return None

# Bounds directly recognizable unsigned loads, logical shifts, and nonnegative linear expressions.
def xa_air_rt_s_upper_atom(e, env, fs):
    span = xa_air_rt_s_read_span(e, env)
    if (not (span is None)):
        w = nth(3, span)
        if (w < 8):
            return (xa_air_h2l_pow2_val_loop((8 * w), 1) - 1)
        else:
            return None
    elif (al_truthy(xa_air_rt_s_form_p(e, 3)) and al_eq(head(e), sym("shr"))):
        k = nth(2, e)
        n = ((((k % 64) + 64) % 64) if numberp(k) else 0)
        if (n > 0):
            return (xa_air_h2l_pow2_val_loop((64 - n), 1) - 1)
        else:
            return None
    else:
        return xa_air_rt_s_mask_upper(e, env, fs)

# Combines two bounds, rejecting additions and multiplications that can wrap into the signed range.
def xa_air_rt_s_upper_merge(op, a, b):
    if al_eq(op, sym("bit-and")):
        if (a is None):
            return b
        elif (b is None):
            return a
        elif (a < b):
            return a
        else:
            return b
    elif ((a is None) or (b is None)):
        return None
    else:
        hi = ((a * b) if al_eq(op, sym("*")) else (a + b))
        if (hi <= 9223372036854775807):
            return hi
        else:
            return None

# Evaluates bounds in postorder using an explicit stack, keeping Stage-0 recursion tail-only.
def xa_air_rt_s_upper_loop(work, vals, env, fs):
    if (work is None):
        return head(vals)
    else:
        op = head(head(work))
        rest = tail(work)
        if al_eq(op, sym("expr")):
            e = nth(1, head(work))
            bin = (head(e) if al_truthy(xa_air_rt_s_form_p(e, 3)) else None)
            if al_truthy(xa_air_rt_in_list_p(bin, [sym("bit-and"), sym("+"), sym("*")])):
                return xa_air_rt_s_upper_loop(cons([sym("expr"), nth(1, e)], cons([sym("expr"), nth(2, e)], cons([bin], rest))), vals, env, fs)
            elif (al_eq(bin, sym("shl")) and
                al_truthy((
                    lambda k0:
                        (
                            lambda k:
                                (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 0)) and al_bool((k <= 62)))))
                        )((k0 if numberp(k0) else xa_air_rt_s_const_form(k0, env)))
                )(nth(2, e)))):
                k0 = nth(2, e)
                k = (k0 if numberp(k0) else xa_air_rt_s_const_form(k0, env))
                return xa_air_rt_s_upper_loop(cons([sym("expr"), nth(1, e)], cons([sym("shl-k"), k], rest)), vals, env, fs)
            else:
                return xa_air_rt_s_upper_loop(rest, cons(xa_air_rt_s_upper_atom(e, env, fs), vals), env, fs)
        elif al_eq(op, sym("shl-k")):
            a = head(vals)
            k = nth(1, head(work))
            hi = (None if (a is None) else (a * xa_air_h2l_pow2_val_loop(k, 1)))
            return xa_air_rt_s_upper_loop(rest, cons((hi if ((not (hi is None)) and (hi <= 9223372036854775807)) else None), tail(vals)), env, fs)
        else:
            return xa_air_rt_s_upper_loop(rest, cons(xa_air_rt_s_upper_merge(op, head(vals), nth(1, vals)), tail(tail(vals))), env, fs)

# Returns an absolute upper bound for a nonnegative expression, or nil when it cannot be proved.
def xa_air_rt_s_unsigned_upper(e, env, fs):
    return xa_air_rt_s_upper_loop([[sym("expr"), e]], None, env, fs)

# Returns exponent k (1..30) when c == 2^k, or nil otherwise.
def xa_air_rt_s_pow2_shift(c):
    if (numberp(c) and (not f64p(c)) and (c >= 2) and (c <= 1073741824)):
        k = xa_air_opt_u64_pow2_exp(c)
        if ((k >= 1) and (k <= 30)):
            return k
        else:
            return None
    else:
        return None

# Recognizes a power-of-two scaled expression `(* base 2^k)`, `(* 2^k base)`, or `(shl base k)` for 1 <= k <= 30.
def xa_air_rt_s_scale_expr(e, env):
    if (not al_truthy(xa_air_rt_s_form_p(e, 3))):
        return None
    else:
        op = head(e)
        if al_eq(op, sym("shl")):
            k = xa_air_rt_s_small_lit_env(nth(2, e), env)
            if ((not (k is None)) and (k >= 1) and (k <= 30)):
                return cons(nth(1, e), k)
            else:
                return None
        elif al_eq(op, sym("*")):
            kr = xa_air_rt_s_pow2_shift(xa_air_rt_s_small_lit_env(nth(2, e), env))
            kl = xa_air_rt_s_pow2_shift(xa_air_rt_s_small_lit_env(nth(1, e), env))
            if (not (kr is None)):
                return cons(nth(1, e), kr)
            elif (not (kl is None)):
                return cons(nth(2, e), kl)
            else:
                return None
        else:
            return None

# Given linear term lb >= 0 and shift k (1..30), proves margin c*2^k when fs shows lb <= sar(len, k) - c (c >= 1).
# Since floor(len / 2^k) >= lb + c >= 1 and len <= INT64_MAX, lb * 2^k cannot wrap and satisfies 0 <= lb*2^k <= len - margin.
def xa_air_rt_s_sar_margin(fs, lb, sar_atom, k):
    if (not al_truthy(xa_air_rt_s_nonneg_p(fs, lb))):
        return None
    else:
        ub = xa_air_rt_s_bound(fs, head(lb), sar_atom)
        if (ub is None):
            return None
        else:
            d = (ub + tail(lb))
            if (d >= 0):
                return None
            else:
                c = (0 - d)
                stride = xa_air_h2l_pow2_val_loop(k, 1)
                m = (c * stride)
                if al_truthy(xa_air_rt_s_small_p(m)):
                    return m
                else:
                    return stride

# Collects (len-name . margin) bounds implied by `e = base * 2^k` against every `xa-s-sar-k-<len>` atom in fs.
def xa_air_rt_s_sar_bounds_loop(atoms, pfx, plen, fs, lb, k, acc):
    if (atoms is None):
        return acc
    else:
        a = head(atoms)
        if ((al_len(a) > plen) and al_equal(al_sub(a, 0, plen), pfx)):
            m = xa_air_rt_s_sar_margin(fs, lb, a, k)
            return xa_air_rt_s_sar_bounds_loop(tail(atoms), pfx, plen, fs, lb, k, (acc if (m is None) else cons(cons(al_sub(a, plen, al_len(a)), m), acc)))
        else:
            return xa_air_rt_s_sar_bounds_loop(tail(atoms), pfx, plen, fs, lb, k, acc)

# Adds proven `(0 <= x <= len - margin)` and `(len >= margin)` facts for every `(len . margin)` pair in bs.
def xa_air_rt_s_sar_add_bounds(fs, x, bs):
    if (bs is None):
        return fs
    else:
        len_nm = head(head(bs))
        m = tail(head(bs))
        fs1 = xa_air_rt_s_fact_add(fs, xa_air_rt_s_zero(), x, 0)
        fs2 = xa_air_rt_s_fact_add(fs1, x, len_nm, (0 - m))
        fs3 = xa_air_rt_s_fact_add(fs2, xa_air_rt_s_zero(), len_nm, (0 - m))
        return xa_air_rt_s_sar_add_bounds(fs3, x, tail(bs))

# Derives slice-relative bounds when local x is assigned a power-of-two multiple of a `sar(len, k)`-bounded index.
def xa_air_rt_s_sar_bounds(fs, e, env):
    sc = xa_air_rt_s_scale_expr(e, env)
    if (sc is None):
        return None
    else:
        lb = xa_air_rt_s_lin(head(sc), env, fs)
        k = tail(sc)
        pfx = ("xa-s-sar-" + (number_to_string(k) + "-"))
        if al_truthy(xa_air_rt_s_nonneg_p(fs, lb)):
            return xa_air_rt_s_sar_bounds_loop(xa_air_rt_s_atoms(fs, None), pfx, al_len(pfx), fs, lb, k, None)
        else:
            return None

# Checks that every partial constant offset sum stays inside `[0, max-disp]`, preventing intermediate i64 wraparound.
def xa_air_rt_s_disp_safe_p(ks, cur, max_disp):
    if (ks is None):
        return True
    else:
        s = (cur + head(ks))
        if ((s >= 0) and (s <= max_disp)):
            return xa_air_rt_s_disp_safe_p(tail(ks), s, max_disp)
        else:
            return None

# Proves direct scaled index `(* base 2^k) + disp` in bounds for slice length `n` and span `w` from `sar(len, k)` facts.
def xa_air_rt_s_scaled_inbounds_p(idx, n, w, env, fs):
    pk = xa_air_rt_s_lin_peel(idx, env, None)
    sc = xa_air_rt_s_scale_expr(head(pk), env)
    if (sc is None):
        return None
    else:
        lb = xa_air_rt_s_lin(head(sc), env, fs)
        k = tail(sc)
        sar_atom = xa_air_rt_s_sar_atom(k, n)
        margin = (None if (lb is None) else xa_air_rt_s_sar_margin(fs, lb, sar_atom, k))
        return (
            (xa_air_rt_s_disp_safe_p(tail(pk), 0, (margin - w)) if (margin >= w) else None)
            if (not (margin is None))
            else None
        )

# Facts after local x takes the value of e: use linear relations first, then sar-scaled and nonnegative intervals.
def xa_air_rt_s_assign(fs, x, e, env):
    if (not al_truthy(xa_air_rt_s_rel_p(x, env))):
        return xa_air_rt_s_elim(fs, x)
    elif (al_truthy(xa_air_rt_s_form_p(e, 4)) and al_eq(head(e), sym("if"))):
        return xa_air_rt_s_assign_if(fs, x, e, env)
    else:
        l = xa_air_rt_s_rel_lin(e, env, fs)
        sbs = (xa_air_rt_s_sar_bounds(fs, e, env) if (l is None) else None)
        next = xa_air_rt_s_sar_add_bounds(xa_air_rt_s_assign_lin(fs, x, l), x, sbs)
        hi = (xa_air_rt_s_unsigned_upper(e, env, fs) if (l is None) else None)
        if (hi is None):
            return next
        else:
            return xa_air_rt_s_fact_add(xa_air_rt_s_fact_add(next, xa_air_rt_s_zero(), x, 0), x, xa_air_rt_s_zero(), hi)

# Facts after local x takes the value lin l = (atom . k) (or an unknown value when l is nil).
def xa_air_rt_s_assign_lin(fs, x, l):
    if (l is None):
        return xa_air_rt_s_elim(fs, x)
    elif al_equal(head(l), x):
        return xa_air_rt_s_shift(fs, x, tail(l), None)
    else:
        fs1 = xa_air_rt_s_elim(fs, x)
        return xa_air_rt_s_fact_add(xa_air_rt_s_fact_add(fs1, x, head(l), tail(l)), head(l), x, (0 - tail(l)))

# Selects residual guards. A proven minimum length permits one unsigned index comparison for wide accesses.
def xa_air_rt_s_check_mode(idx, sl, w, env, fs):
    l = xa_air_rt_s_lin(idx, env, fs)
    n = symbol_to_string(nth(1, sl))
    lo = xa_air_rt_s_nonneg_p(fs, l)
    hi = (xa_air_rt_s_prove(fs, head(l), n, (0 - (tail(l) + w))) if (not (l is None)) else None)
    if ((al_truthy(lo) and al_truthy(hi)) or
        al_truthy(xa_air_rt_s_scaled_inbounds_p(idx, n, w, env, fs))):
        return sym("none")
    elif al_truthy(hi):
        return sym("neg")
    elif ((w > 1) and al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), n, (0 - w)))):
        return sym("range")
    elif (al_truthy(lo) and (w > 1) and al_truthy(xa_air_rt_s_small_top_p(fs, l, w))):
        return sym("bounded")
    elif al_truthy(lo):
        return sym("end")
    else:
        return sym("both")

# True when linear term l has a derivable upper bound that keeps `l + w` far from i64 overflow, so the single
# guard `len < idx + w` is exact for a nonnegative index ("bounded" check mode).
def xa_air_rt_s_small_top_p(fs, l, w):
    u = xa_air_rt_s_bound(fs, head(l), xa_air_rt_s_zero())
    return (al_bool((not (u is None))) and al_bool(((u + (tail(l) + w)) <= 4611686018427387904)))

# Keeps the facts of cands that still follow from fs.
def xa_air_rt_s_provable(fs, cands, acc):
    if (cands is None):
        return reverse(acc)
    else:
        c = head(cands)
        return xa_air_rt_s_provable(fs, tail(cands), (cons(c, acc) if al_truthy(xa_air_rt_s_prove(fs, nth(0, c), nth(1, c), nth(2, c))) else acc))

# Adds candidate invariants relating assigned local x to every atom y the loop leaves unchanged.
def xa_air_rt_s_cands_ys(ys, x, dfw, dbw, assigned, acc):
    if (ys is None):
        return acc
    else:
        y = head(ys)
        ef = (
            None
            if ((dfw is None) or al_truthy(xa_air_rt_in_list_p(y, assigned)))
            else xa_sb_get_val(y, dfw)
        )
        eb = (
            None
            if ((dbw is None) or al_truthy(xa_air_rt_in_list_p(y, assigned)))
            else xa_sb_get_val(y, dbw)
        )
        acc1 = (acc if (ef is None) else xa_air_rt_s_fact_add(acc, y, x, ef))
        return xa_air_rt_s_cands_ys(tail(ys), x, dfw, dbw, assigned, (acc1 if (eb is None) else xa_air_rt_s_fact_add(acc1, x, y, eb)))

# Candidate loop invariants: every bound between an assigned local and an atom the loop leaves unchanged.
def xa_air_rt_s_loop_cands(xs, fs, assigned, acc):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        return xa_air_rt_s_loop_cands(tail(xs), fs, assigned, xa_air_rt_s_cands_ys(xa_air_rt_s_atoms(fs, None), x, xa_air_rt_s_dists(fs, x), xa_air_rt_s_dists(xa_air_rt_s_rev(fs, None), x), assigned, acc))

# Drops facts about names from the break-point fact sets recorded since old (they leave a let scope).
def xa_air_rt_s_brk_elim(brk, old, names, acc):
    if (al_eq(brk, old) or (not pairp(brk))):
        return xa_rev_prepend(acc, brk)
    else:
        return xa_air_rt_s_brk_elim(tail(brk), old, names, cons(xa_air_rt_s_elim_all(head(brk), names), acc))

# Typechecks and expands a typed Alien-S expression, enforcing that its inferred type equals want.
def xa_air_rt_s_expr(x, want, env, fs):
    typed = xa_air_rt_s_expr_type(x, env, fs)
    actual = head(typed)
    if al_eq(actual, want):
        return tail(typed)
    else:
        raise RuntimeError(("Alien-S: expected " + symbol_to_string(want) + ", got " + symbol_to_string(actual)))

# Expands and/or operands in order, each under the facts its evaluation implies (and: earlier true, or: earlier false).
def xa_air_rt_s_bool_args(xs, pol, env, fs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        e = xa_air_rt_s_expr(head(xs), sym("bool"), env, fs)
        return xa_air_rt_s_bool_args(tail(xs), pol, env, xa_air_rt_s_cond_facts(head(xs), pol, env, fs), cons(e, acc))

# Infers type ('i64 or 'bool) and expands a whitelisted typed Alien-S expression into routine-DSL form.
def xa_air_rt_s_expr_type(x, env, fs):
    if (numberp(x) and (not f64p(x))):
        if ((x < -9223372036854775808) or (x > 9223372036854775807)):
            raise RuntimeError("Alien-S: i64 literal out of range")
        else:
            return cons(sym("i64"), x)
    elif symbolp(x):
        if al_eq(xa_air_rt_s_binding(x, env), sym("i64")):
            return cons(sym("i64"), x)
        else:
            raise RuntimeError("Alien-S: a slice isn't a scalar; use len or at")
    elif (pairp(x) and al_truthy(xa_air_proper_list_p(x))):
        op = head(x)
        if (al_eq(op, sym("len")) and al_truthy(xa_air_rt_s_form_p(x, 2))):
            return cons(sym("i64"), nth(1, xa_air_rt_s_slice(nth(1, x), env)))
        elif (al_eq(op, sym("at")) and al_truthy(xa_air_rt_s_form_p(x, 3))):
            sl = xa_air_rt_s_slice(nth(1, x), env)
            idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            mode = xa_air_rt_s_check_mode(nth(2, x), sl, 1, env, fs)
            return cons(
                sym("i64"),
                (
                    xa_air_rt_s_emit_elided_load(1, 0, sl, nth(2, x), idx, env, fs)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-byte-at"), mode, head(sl), nth(1, sl), idx]
                )
            )
        elif (al_eq(op, sym("at-unchecked")) and al_truthy(xa_air_rt_s_form_p(x, 3))):
            sl = xa_air_rt_s_slice(nth(1, x), env)
            idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            return cons(sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), head(sl), idx]])
        elif (al_eq(op, sym("load-u64")) and al_truthy(xa_air_rt_s_form_p(x, 3))):
            sl = xa_air_rt_s_slice(nth(1, x), env)
            idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            mode = xa_air_rt_s_check_mode(nth(2, x), sl, 8, env, fs)
            return cons(
                sym("i64"),
                (
                    xa_air_rt_s_emit_elided_load(8, 0, sl, nth(2, x), idx, env, fs)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-load-u64"), mode, head(sl), nth(1, sl), idx]
                )
            )
        elif ((al_eq(op, sym("load-u16")) or al_eq(op, sym("load-u32"))) and
            al_truthy(xa_air_rt_s_form_p(x, 3))):
            w = (2 if al_eq(op, sym("load-u16")) else 4)
            sl = xa_air_rt_s_slice(nth(1, x), env)
            idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            mode = xa_air_rt_s_check_mode(nth(2, x), sl, w, env, fs)
            return cons(
                sym("i64"),
                (
                    xa_air_rt_s_emit_elided_load(w, 0, sl, nth(2, x), idx, env, fs)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-load-w"), w, 0, mode, head(sl), nth(1, sl), idx]
                )
            )
        elif (al_truthy(xa_air_rt_in_list_p(
                op,
                [sym("mmio-load-u8"), sym("mmio-load-u16"), sym("mmio-load-u32"), sym("mmio-load-u64")]
            )) and
            al_truthy(xa_air_rt_s_form_p(x, 3))):
            return cons(sym("i64"), xa_air_rt_s_mmio_form(x, env, fs, None))
        elif al_truthy(xa_air_rt_s_isa_expr_p(op)):
            return cons(sym("i64"), xa_air_rt_s_expand_isa_expr(x, env, fs))
        elif ((al_eq(op, sym("atomic-load-acq-u64")) and al_truthy(xa_air_rt_s_form_p(x, 3))) or
            (al_eq(op, sym("atomic-xadd-u64!")) and al_truthy(xa_air_rt_s_form_p(x, 4))) or
            (al_eq(op, sym("atomic-cas-u64!")) and al_truthy(xa_air_rt_s_form_p(x, 5)))):
            return cons(sym("i64"), xa_air_rt_s_atomic_form(x, env, fs))
        elif (al_eq(op, sym("sizeof")) and al_truthy(xa_air_rt_s_form_p(x, 2))):
            return cons(sym("i64"), nth(0, xa_air_rt_s_lookup_struct(nth(1, x), env)))
        elif (al_eq(op, sym("offsetof")) and al_truthy(xa_air_rt_s_form_p(x, 3))):
            return cons(sym("i64"), nth(0, xa_air_rt_s_lookup_field(nth(1, x), nth(2, x), env)))
        elif (al_eq(op, sym("field-get")) and al_truthy(xa_air_rt_s_form_p(x, 5))):
            fld = xa_air_rt_s_lookup_field(nth(1, x), nth(2, x), env)
            off = nth(0, fld)
            w = nth(1, fld)
            sl = xa_air_rt_s_slice(nth(3, x), env)
            idx = xa_air_rt_s_expr(nth(4, x), sym("i64"), env, fs)
            mode = xa_air_rt_s_check_mode(nth(4, x), sl, (off + w), env, fs)
            return cons(
                sym("i64"),
                (
                    xa_air_rt_s_emit_elided_load(w, off, sl, nth(4, x), idx, env, fs)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-load-w"), w, off, mode, head(sl), nth(1, sl), idx]
                )
            )
        elif (al_eq(op, sym("call-leaf")) and (xa_list_len(x) >= 2)):
            return cons(sym("i64"), xa_air_rt_s_expand_call_leaf(nth(1, x), tail(tail(x)), env, fs))
        elif (al_truthy(xa_air_rt_s_unop_p(op)) and al_truthy(xa_air_rt_s_form_p(x, 2))):
            _isr = (
                raise_err("Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves")
                if (al_eq(op, sym("popcnt")) and al_truthy(xa_sb_get_val("xa-s-isr", env)))
                else True
            )
            e = xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs)
            return cons(sym("i64"), ([sym("xor"), e, -1] if al_eq(op, sym("bit-not")) else [op, e]))
        elif (al_eq(op, sym("if")) and
            al_truthy(xa_air_rt_s_form_p(x, 4)) and
            (not (xa_air_rt_s_bl_if(nth(1, x), nth(2, x), nth(3, x), env, fs) is None))):
            return cons(sym("i64"), xa_air_rt_s_bl_if(nth(1, x), nth(2, x), nth(3, x), env, fs))
        elif (al_eq(op, sym("if")) and al_truthy(xa_air_rt_s_form_p(x, 4))):
            c = xa_air_rt_s_expr(nth(1, x), sym("bool"), env, fs)
            a = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, xa_air_rt_s_cond_facts(nth(1, x), True, env, fs))
            b = xa_air_rt_s_expr(nth(3, x), sym("i64"), env, xa_air_rt_s_cond_facts(nth(1, x), None, env, fs))
            return cons(
                sym("i64"),
                (
                    [sym("select"), c, a, b]
                    if ((not (xa_sb_get("xa-s-fns", env) is None)) and
                        al_truthy(xa_air_rt_s_bl_cond_p(nth(1, x), env)) and
                        ((al_truthy(xa_air_rt_s_form_p(nth(2, x), 3)) and
                                al_eq(head(nth(2, x)), sym("-")) and
                                al_equal(nth(1, nth(2, x)), 0) and
                                symbolp(nth(3, x)) and
                                al_eq(nth(2, nth(2, x)), nth(3, x))) or
                            (al_truthy(xa_air_rt_s_form_p(nth(3, x), 3)) and
                                al_eq(head(nth(3, x)), sym("-")) and
                                al_equal(nth(1, nth(3, x)), 0) and
                                symbolp(nth(2, x)) and
                                al_eq(nth(2, nth(3, x)), nth(2, x)))))
                    else xa_air_rt_s_if_value(c, a, b)
                )
            )
        elif ((al_eq(op, sym("and")) or al_eq(op, sym("or"))) and (xa_list_len(x) >= 2)):
            return cons(sym("bool"), cons(op, xa_air_rt_s_bool_args(tail(x), al_eq(op, sym("and")), env, fs, None)))
        elif (al_eq(op, sym("not")) and al_truthy(xa_air_rt_s_form_p(x, 2))):
            return cons(sym("bool"), [sym("not"), xa_air_rt_s_expr(nth(1, x), sym("bool"), env, fs)])
        elif (al_truthy(xa_air_rt_s_form_p(x, 3)) and al_truthy(xa_air_rt_s_binop_p(op))):
            math = xa_air_rt_in_list_p(
                op,
                [
                    sym("+"),
                    sym("-"),
                    sym("*"),
                    sym("umulh"),
                    sym("mulh"),
                    sym("bit-and"),
                    sym("bit-or"),
                    sym("bit-xor")
                ]
            )
            a = xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs)
            b = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            return cons((sym("i64") if al_truthy(math) else sym("bool")), [xa_air_rt_s_binop_target(op), a, b])
        elif (al_truthy(xa_air_rt_s_form_p(x, 3)) and al_truthy(xa_air_rt_s_shift_p(op))):
            a = xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs)
            b = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            return cons(sym("i64"), xa_air_rt_s_shift_expr(op, a, b))
        else:
            raise RuntimeError("Alien-S: unsupported expression or wrong operand count")
    else:
        raise RuntimeError("Alien-S: expected an i64 expression")

# Returns true if op is a whitelisted total 64-bit unary ALU operator.
def xa_air_rt_s_unop_p(op):
    return xa_air_rt_in_list_p(
        op,
        [
            sym("ctz"),
            sym("clz"),
            sym("popcnt"),
            sym("popcnt-swar"),
            sym("bswap64"),
            sym("neg"),
            sym("bit-not")
        ]
    )

# Returns true if op is a whitelisted binary arithmetic, bitwise, or signed/unsigned comparison operator.
def xa_air_rt_s_binop_p(op):
    return xa_air_rt_in_list_p(
        op,
        [
            sym("+"),
            sym("-"),
            sym("*"),
            sym("umulh"),
            sym("mulh"),
            sym("bit-and"),
            sym("bit-or"),
            sym("bit-xor"),
            sym("="),
            sym("!="),
            sym("<"),
            sym("<="),
            sym(">"),
            sym(">="),
            sym("u<"),
            sym("u<="),
            sym("u>"),
            sym("u>=")
        ]
    )

# Map a typed Alien-S binary operator symbol to the underlying routine-DSL operator.
def xa_air_rt_s_binop_target(op):
    if al_eq(op, sym("bit-and")):
        return sym("and")
    elif al_eq(op, sym("bit-or")):
        return sym("or")
    elif al_eq(op, sym("bit-xor")):
        return sym("xor")
    elif al_eq(op, sym("=")):
        return sym("==")
    else:
        return op

# Return true if op is one of the 64-bit i64 shift operators (shl, shr, sar).
def xa_air_rt_s_shift_p(op):
    return xa_air_rt_in_list_p(op, [sym("shl"), sym("shr"), sym("sar")])

# Fold constant left shifts to the signed i64 bit pattern; other shifts keep AIR's modulo-64 semantics.
def xa_air_rt_s_shift_expr(op, a, b):
    n = ((((b % 64) + 64) % 64) if numberp(b) else b)
    if (al_eq(op, sym("shl")) and numberp(a) and numberp(n)):
        u = ((((a * xa_air_h2l_pow2_val_loop(n, 1)) % 18446744073709551616) + 18446744073709551616) % 18446744073709551616)
        return xa_air_opt_i64_wrap(u)
    else:
        return [op, a, n]

# Materialize a single-bit mask from a boolean without branching. All other conditional arms stay lazy.
def xa_air_rt_s_if_value(c, a, b):
    if (numberp(a) and numberp(b)):
        flip = al_bool(al_num_eq(a, 0))
        bit = (b if al_truthy(flip) else a)
        z = (a if al_truthy(flip) else b)
        k = xa_air_opt_u64_pow2_exp(xa_air_opt_u64_wrap(bit))
        if (al_num_eq(z, 0) and al_num_eq(bit, 1)):
            return [sym("zext"), sym("i64"), ([sym("not"), c] if al_truthy(flip) else c)]
        elif (al_num_eq(z, 0) and (k >= 0)):
            return [sym("shl"), [sym("zext"), sym("i64"), ([sym("not"), c] if al_truthy(flip) else c)], k]
        else:
            return [sym("if"), c, a, b]
    else:
        return [sym("if"), c, a, b]

# Finds the tightest strictly smaller exact-equality local `root` in `fs` with `atom == root + d` (`d > 0`)
# such that `0 <= base-k + d <= max-off`; returns `(root . (+ base-k d))` or `(atom . base-k)`.
def xa_air_rt_s_eq_root(fs, cur, atom, base_k, max_off, env, best_r, best_d):
    if (cur is None):
        if (best_r is None):
            return cons(atom, base_k)
        else:
            return cons(best_r, (base_k + best_d))
    else:
        f = head(cur)
        a = nth(0, f)
        b = nth(1, f)
        d = nth(2, f)
        if (al_equal(a, atom) and
            (not al_equal(b, atom)) and
            (d > best_d) and
            al_eq(xa_sb_get_val(b, env), sym("i64")) and
            ((base_k + d) >= 0) and
            ((base_k + d) <= max_off) and
            al_truthy(xa_air_rt_s_direct_p(fs, b, atom, (0 - d)))):
            return xa_air_rt_s_eq_root(fs, tail(cur), atom, base_k, max_off, env, b, d)
        else:
            return xa_air_rt_s_eq_root(fs, tail(cur), atom, base_k, max_off, env, best_r, best_d)

# Splits a proven-in-bounds index expression into `('const . k)` or `(base-sym . off)` (with `0 <= off <= 65544 - w`),
# canonicalizing linear offsets and exact equality aliases so nearby accesses share one `l.ptr.add` base pointer.
def xa_air_rt_s_split_base_off(idx_src, extra_off, w, env, fs):
    l = xa_air_rt_s_lin(idx_src, env, fs)
    if (l is None):
        return None
    else:
        atom = head(l)
        k = (tail(l) + extra_off)
        max_off = (65544 - w)
        if al_equal(atom, xa_air_rt_s_zero()):
            if ((k >= 0) and ((k + w) <= 2147483647)):
                return cons(sym("const"), k)
            else:
                return None
        elif al_eq(xa_sb_get_val(atom, env), sym("i64")):
            rr = xa_air_rt_s_eq_root(fs, fs, atom, k, max_off, env, None, 0)
            if ((tail(rr) >= 0) and (tail(rr) <= max_off)):
                return cons(string_to_symbol(head(rr)), tail(rr))
            else:
                return None
        else:
            return None

# Maps byte width 1/2/4/8 to its Alien-S v2 memory type symbol (`i8`/`i16`/`i32`/`i64`).
def xa_air_rt_s_mem_sym(w):
    if al_num_eq(w, 1):
        return sym("i8")
    elif al_num_eq(w, 2):
        return sym("i16")
    elif al_num_eq(w, 4):
        return sym("i32")
    else:
        return sym("i64")

# Maximum unsigned value for sub-64-bit store widths 1/2/4, or -1 for u64.
def xa_air_rt_s_vmax(w):
    if al_num_eq(w, 1):
        return 255
    elif al_num_eq(w, 2):
        return 65535
    elif al_num_eq(w, 4):
        return 4294967295
    else:
        return -1

# Single-node non-recursive check that expression `e` lies in `[0, vmax]` (literals, narrow reads, linear bounds).
def xa_air_rt_s_val_atom_in_range_p(e, vmax, env, fs):
    if (numberp(e) and (not f64p(e))):
        return (al_bool((e >= 0)) and al_bool((e <= vmax)))
    elif (not (xa_air_rt_s_read_span(e, env) is None)):
        rw = nth(3, xa_air_rt_s_read_span(e, env))
        return (al_bool((rw < 8)) and al_bool(((xa_air_h2l_pow2_val_loop((8 * rw), 1) - 1) <= vmax)))
    else:
        l = xa_air_rt_s_lin(e, env, fs)
        hi = (xa_air_rt_s_upper(e, env, fs) if al_truthy(xa_air_rt_s_nonneg_p(fs, l)) else None)
        return (al_bool((not (hi is None))) and al_bool((hi <= vmax)))

# Tail-recursive worklist proving every `(expr vmax fs)` obligation in `stk` lies in `[0, vmax]` (`vmax = 2^k - 1`).
def xa_air_rt_s_val_range_loop(stk, env, fuel):
    if (stk is None):
        return True
    elif (fuel <= 0):
        return None
    else:
        it = head(stk)
        rest = tail(stk)
        e = nth(0, it)
        vmax = nth(1, it)
        fs = nth(2, it)
        if (vmax < 0):
            return None
        elif al_truthy(xa_air_rt_s_val_atom_in_range_p(e, vmax, env, fs)):
            return xa_air_rt_s_val_range_loop(rest, env, al_wrap((fuel - 1)))
        elif (al_truthy(xa_air_rt_s_form_p(e, 3)) and al_eq(head(e), sym("bit-and"))):
            if (al_truthy(xa_air_rt_s_val_atom_in_range_p(nth(1, e), vmax, env, fs)) or
                al_truthy(xa_air_rt_s_val_atom_in_range_p(nth(2, e), vmax, env, fs))):
                return xa_air_rt_s_val_range_loop(rest, env, al_wrap((fuel - 1)))
            else:
                return xa_air_rt_s_val_range_loop(cons([nth(2, e), vmax, fs], rest), env, al_wrap((fuel - 1)))
        elif (al_truthy(xa_air_rt_s_form_p(e, 3)) and
            (al_eq(head(e), sym("bit-or")) or al_eq(head(e), sym("bit-xor")))):
            return xa_air_rt_s_val_range_loop(cons([nth(1, e), vmax, fs], cons([nth(2, e), vmax, fs], rest)), env, al_wrap((fuel - 1)))
        elif (al_truthy(xa_air_rt_s_form_p(e, 3)) and
            al_eq(head(e), sym("shr")) and
            numberp(nth(2, e)) and
            (not f64p(nth(2, e)))):
            n = (((nth(2, e) % 64) + 64) % 64)
            if ((n > 0) and ((xa_air_h2l_pow2_val_loop((64 - n), 1) - 1) <= vmax)):
                return xa_air_rt_s_val_range_loop(rest, env, al_wrap((fuel - 1)))
            elif ((n > 0) and (n <= 30)):
                hi = (((vmax + 1) * xa_air_h2l_pow2_val_loop(n, 1)) - 1)
                return xa_air_rt_s_val_range_loop(cons([nth(1, e), (9223372036854775807 if (hi > 9223372036854775807) else hi), fs], rest), env, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_truthy(xa_air_rt_s_form_p(e, 4)) and al_eq(head(e), sym("if"))):
            return xa_air_rt_s_val_range_loop(cons(
                [nth(2, e), vmax, xa_air_rt_s_cond_facts(nth(1, e), True, env, fs)],
                cons([nth(3, e), vmax, xa_air_rt_s_cond_facts(nth(1, e), None, env, fs)], rest)
            ), env, al_wrap((fuel - 1)))
        else:
            return None

# True when expression `e` is statically proven to lie in `[0, vmax]` (with `vmax = 2^k - 1`), eliding `l.ugt`.
def xa_air_rt_s_val_in_range_p(e, vmax, env, fs, fuel):
    return xa_air_rt_s_val_range_loop([[e, vmax, fs]], env, al_wrap((fuel * 4)))

# Emits a proven-in-bounds slice load, sharing `ptr+` base pointers across offsets and direct displacements for constants.
def xa_air_rt_s_emit_elided_load(w, extra_off, sl, idx_src, idx, env, fs):
    ptr = head(sl)
    slen = nth(1, sl)
    ms = xa_air_rt_s_mem_sym(w)
    sp = xa_air_rt_s_split_base_off(idx_src, extra_off, w, env, fs)
    if ((not (sp is None)) and al_eq(head(sp), sym("const"))):
        ld = [sym("load"), ms, ptr, tail(sp)]
        if al_num_eq(w, 8):
            return ld
        else:
            return [sym("zext"), sym("i64"), ld]
    elif (al_num_eq(w, 8) and al_num_eq(extra_off, 0)):
        return [sym("load"), sym("i64"), ptr, idx]
    elif ((not (sp is None)) and (tail(sp) > 0)):
        return [sym("xa-s-load-w"), w, tail(sp), sym("none"), ptr, slen, head(sp)]
    elif ((not (sp is None)) and (al_num_eq(w, 2) or al_num_eq(w, 4))):
        return [sym("zext"), sym("i64"), [sym("load"), ms, [sym("ptr+"), ptr, head(sp)], 0]]
    elif al_num_eq(extra_off, 0):
        if al_num_eq(w, 8):
            return [sym("load"), sym("i64"), ptr, idx]
        elif al_num_eq(w, 1):
            return [sym("zext"), sym("i64"), [sym("load"), sym("i8"), ptr, idx]]
        else:
            return [sym("xa-s-load-w"), w, 0, sym("none"), ptr, slen, idx]
    else:
        return [sym("xa-s-load-w"), w, extra_off, sym("none"), ptr, slen, idx]

# Emits a proven-in-bounds slice store, sharing `ptr+` base pointers and dropping `l.ugt` when value range is proven.
def xa_air_rt_s_emit_elided_store(w, extra_off, sl, idx_src, idx, val_src, val, env, fs):
    ptr = head(sl)
    slen = nth(1, sl)
    ms = xa_air_rt_s_mem_sym(w)
    vmax = xa_air_rt_s_vmax(w)
    lit_ok = (
        al_bool((vmax >= 0)) and
        (
            numberp(val) and
            (al_bool((not f64p(val))) and (al_bool((val >= 0)) and al_bool((val <= vmax))))
        )
    )
    val_ok = (
        True
        if al_num_eq(w, 8)
        else (lit_ok if al_truthy(lit_ok) else xa_air_rt_s_val_in_range_p(val_src, vmax, env, fs, 8))
    )
    sp = xa_air_rt_s_split_base_off(idx_src, extra_off, w, env, fs)
    vform = (val if al_num_eq(w, 8) else [sym("trunc"), ms, val])
    if (al_truthy(val_ok) and (not (sp is None)) and al_eq(head(sp), sym("const"))):
        return [sym("store"), ms, ptr, tail(sp), vform]
    elif ((not (sp is None)) and al_eq(head(sp), sym("const"))):
        if al_num_eq(w, 1):
            return [sym("xa-s-byte-put"), sym("none"), ptr, slen, tail(sp), val]
        else:
            return [sym("xa-s-put-w"), w, 0, sym("none"), ptr, slen, tail(sp), val]
    elif ((al_num_eq(w, 8) or al_truthy(lit_ok)) and (not (sp is None)) and (tail(sp) > 0)):
        return [sym("xa-s-put-w"), w, tail(sp), sym("none"), ptr, slen, head(sp), val]
    elif (al_truthy(val_ok) and
        (not (sp is None)) and
        ((tail(sp) > 0) or al_num_eq(w, 2) or al_num_eq(w, 4))):
        return [sym("store"), ms, [sym("ptr+"), ptr, head(sp)], tail(sp), vform]
    elif (al_truthy(val_ok) and al_num_eq(extra_off, 0) and (al_num_eq(w, 1) or al_num_eq(w, 8))):
        return [sym("store"), ms, ptr, idx, vform]
    elif ((not (sp is None)) and (tail(sp) > 0)):
        return [sym("xa-s-put-w"), w, tail(sp), sym("none"), ptr, slen, head(sp), val]
    elif (al_num_eq(w, 1) and al_num_eq(extra_off, 0)):
        return [sym("xa-s-byte-put"), sym("none"), ptr, slen, idx, val]
    else:
        return [sym("xa-s-put-w"), w, extra_off, sym("none"), ptr, slen, idx, val]

# Records proven natural base alignment (`2`, `4`, or `8` bytes) for slice `sl` only when `idx` is an integer literal
# divisible by `w` (`idx mod w == 0`, so `(base | idx) & (w-1) == 0` / `(base + idx) & (w-1) == 0` strictly implies `base mod w == 0`).
def xa_air_rt_s_add_mmio_align(sl, idx, w, fs):
    if ((w >= 2) and numberp(idx) and (not f64p(idx)) and al_num_eq((idx % w), 0)):
        n = symbol_to_string(nth(1, sl))
        z = xa_air_rt_s_zero()
        fs1 = xa_air_rt_s_fact_add(fs, ("xa-s-al2-" + n), z, 0)
        fs2 = (xa_air_rt_s_fact_add(fs1, ("xa-s-al4-" + n), z, 0) if (w >= 4) else fs1)
        if al_num_eq(w, 8):
            return xa_air_rt_s_fact_add(fs2, ("xa-s-al8-" + n), z, 0)
        else:
            return fs2
    else:
        return fs

# True when `fs` already proves slice `sl` is naturally `w`-byte aligned and `idx` is an aligned constant offset.
def xa_air_rt_s_mmio_aligned_p(sl, idx, w, fs):
    return (
        True
        if al_num_eq(w, 1)
        else (
            (
                (
                    xa_air_rt_s_direct_p(fs, (("xa-s-al8-" if al_num_eq(w, 8) else ("xa-s-al4-" if al_num_eq(w, 4) else "xa-s-al2-")) + symbol_to_string(nth(1, sl))), xa_air_rt_s_zero(), 0)
                    if al_num_eq((idx % w), 0)
                    else None
                )
                if (not f64p(idx))
                else None
            )
            if numberp(idx)
            else None
        )
    )

# Describes a checked read as (slice index span width), or nil for a different expression.
def xa_air_rt_s_read_span(e, env):
    if (not pairp(e)):
        return None
    elif al_truthy(xa_air_rt_s_form_p(e, 3)):
        op = head(e)
        if al_eq(op, sym("at")):
            return [nth(1, e), nth(2, e), 1, 1]
        elif al_eq(op, sym("load-u16")):
            return [nth(1, e), nth(2, e), 2, 2]
        elif al_eq(op, sym("load-u32")):
            return [nth(1, e), nth(2, e), 4, 4]
        elif al_eq(op, sym("load-u64")):
            return [nth(1, e), nth(2, e), 8, 8]
        elif al_eq(op, sym("mmio-load-u8")):
            return [nth(1, e), nth(2, e), 1, 1]
        elif al_eq(op, sym("mmio-load-u16")):
            return [nth(1, e), nth(2, e), 2, 2]
        elif al_eq(op, sym("mmio-load-u32")):
            return [nth(1, e), nth(2, e), 4, 4]
        elif al_eq(op, sym("mmio-load-u64")):
            return [nth(1, e), nth(2, e), 8, 8]
        elif al_eq(op, sym("atomic-load-acq-u64")):
            return [nth(1, e), nth(2, e), 8, 8]
        else:
            return None
    elif (al_eq(head(e), sym("atomic-xadd-u64!")) and al_truthy(xa_air_rt_s_form_p(e, 4))):
        return [nth(1, e), nth(2, e), 8, 8]
    elif (al_eq(head(e), sym("atomic-cas-u64!")) and al_truthy(xa_air_rt_s_form_p(e, 5))):
        return [nth(1, e), nth(2, e), 8, 8]
    elif (al_eq(head(e), sym("field-get")) and al_truthy(xa_air_rt_s_form_p(e, 5))):
        fld = xa_air_rt_s_lookup_field(nth(1, e), nth(2, e), env)
        return [nth(3, e), nth(4, e), (nth(0, fld) + nth(1, fld)), nth(1, fld)]
    else:
        return None

# Learns the minimum length and index bounds on the continuation of a checked access.
# Linearization uses entry facts; the caller ensures neither operand is shadowed in fs.
def xa_air_rt_s_after_access(sl, index, span, env, entry, fs):
    n = symbol_to_string(nth(1, sl))
    z = xa_air_rt_s_zero()
    idx = xa_air_rt_s_rel_lin(index, env, entry)
    next = xa_air_rt_s_fact_add(fs, z, n, (0 - span))
    if (idx is None):
        return next
    else:
        return xa_air_rt_s_fact_add(xa_air_rt_s_fact_add(next, z, head(idx), tail(idx)), head(idx), n, (0 - (tail(idx) + span)))

# Worklist walk learning bounds and MMIO alignment from strictly evaluated checked reads (never into if/and/or).
def xa_air_rt_s_after_read_loop(stk, env, entry, fs):
    if (stk is None):
        return fs
    else:
        e = head(stk)
        rest = tail(stk)
        span = xa_air_rt_s_read_span(e, env)
        if (not (span is None)):
            sl = xa_air_rt_s_slice(head(span), env)
            op = head(e)
            fs1 = xa_air_rt_s_after_access(sl, nth(1, span), nth(2, span), env, entry, fs)
            fs2 = (xa_air_rt_s_add_mmio_align(sl, nth(1, span), 2, fs1) if al_eq(op, sym("mmio-load-u16")) else (xa_air_rt_s_add_mmio_align(sl, nth(1, span), 4, fs1) if al_eq(op, sym("mmio-load-u32")) else (xa_air_rt_s_add_mmio_align(sl, nth(1, span), 8, fs1) if (al_eq(op, sym("mmio-load-u64")) or
                al_eq(op, sym("atomic-load-acq-u64")) or
                al_eq(op, sym("atomic-xadd-u64!")) or
                al_eq(op, sym("atomic-cas-u64!"))) else fs1)))
            return xa_air_rt_s_after_read_loop(cons(nth(1, span), rest), env, entry, fs2)
        elif (pairp(e) and al_truthy(xa_air_proper_list_p(e))):
            op = head(e)
            n = xa_list_len(e)
            if (al_num_eq(n, 2) and al_truthy(xa_air_rt_s_unop_p(op))):
                return xa_air_rt_s_after_read_loop(cons(nth(1, e), rest), env, entry, fs)
            elif (al_num_eq(n, 3) and (al_truthy(xa_air_rt_s_binop_p(op)) or al_truthy(xa_air_rt_s_shift_p(op)))):
                return xa_air_rt_s_after_read_loop(cons(nth(1, e), cons(nth(2, e), rest)), env, entry, fs)
            else:
                return xa_air_rt_s_after_read_loop(rest, env, entry, fs)
        else:
            return xa_air_rt_s_after_read_loop(rest, env, entry, fs)

# Learn from strictly evaluated checked reads (and MMIO alignment), never from unchecked or conditional subexpressions.
def xa_air_rt_s_after_read(e, env, entry, fs):
    return xa_air_rt_s_after_read_loop([e], env, entry, fs)

# Expands sequential let* scalar bindings left-to-right, returning (bindings env facts names).
def xa_air_rt_s_bindings(bs, env, fs, acc, names):
    if (bs is None):
        return [reverse(acc), env, fs, names]
    else:
        b = head(bs)
        valid = (
            True
            if (al_truthy(xa_air_rt_s_form_p(b, 3)) and al_eq(nth(1, b), sym("i64")))
            else raise_err("Alien-S: expected (name i64 initializer)")
        )
        nm = xa_air_rt_s_name(head(b))
        e = nth(2, b)
        init = xa_air_rt_s_expr(e, sym("i64"), env, fs)
        return xa_air_rt_s_bindings(tail(bs), xa_sb_put(nm, sym("i64"), env), xa_air_rt_s_assign(xa_air_rt_s_after_read(e, env, fs, fs), nm, e, env), cons([head(b), sym("i64"), init], acc), cons(nm, names))

# Expand parallel let bindings in outer-env, rejecting duplicate names in the same binding list.
# Initializers expand under the entry facts fs0 (they read the outer scope); fs accumulates the bindings.
# Returns (bindings body-env facts names); an initializer naming an earlier sibling records no facts.
def xa_air_rt_s_let_bindings(bs, outer_env, body_env, fs0, fs, seen, acc, syms):
    if (bs is None):
        return [reverse(acc), body_env, fs, xa_air_rt_s_sym_names(syms, None)]
    else:
        b = head(bs)
        valid = (
            True
            if (al_truthy(xa_air_rt_s_form_p(b, 3)) and al_eq(nth(1, b), sym("i64")))
            else raise_err("Alien-S: expected (name i64 initializer)")
        )
        nm = xa_air_rt_s_name(head(b))
        dup = (True if (xa_sb_get(nm, seen) is None) else raise_err(("Alien-S: duplicate let binding " + nm)))
        e = nth(2, b)
        init = xa_air_rt_s_expr(e, sym("i64"), outer_env, fs0)
        fs1 = (
            xa_air_rt_s_elim(fs, nm)
            if al_truthy(xa_air_rt_s_mentions_p([e], syms))
            else xa_air_rt_s_assign(xa_air_rt_s_after_read(e, outer_env, fs0, fs), nm, e, outer_env)
        )
        return xa_air_rt_s_let_bindings(tail(bs), outer_env, xa_sb_put(nm, sym("i64"), body_env), fs0, fs1, xa_sb_put(nm, True, seen), cons([head(b), sym("i64"), init], acc), cons(head(b), syms))

# Converts bound symbols to their name strings.
def xa_air_rt_s_sym_names(syms, acc):
    if (syms is None):
        return acc
    else:
        return xa_air_rt_s_sym_names(tail(syms), cons(symbol_to_string(head(syms)), acc))

# Expands statements in order, threading facts; returns (stmts facts exits brk).
# After a statement that never falls through, the rest is unreachable and keeps the earlier facts.
def xa_air_rt_s_stmts(xs, env, fs, brk, acc, exits):
    if (xs is None):
        return [reverse(acc), fs, exits, brk]
    else:
        ys = xa_air_rt_s_bl_ret_pair(xs, env)
        r = xa_air_rt_s_stmt(head(ys), env, fs, brk)
        return xa_air_rt_s_stmts(tail(ys), env, (fs if al_truthy(nth(2, r)) else nth(1, r)), nth(3, r), cons(nth(0, r), acc), (exits if al_truthy(exits) else nth(2, r)))

# Expands a let/let* body and leaves its scope: facts about the bound names are forgotten (also at breaks inside).
def xa_air_rt_s_scope(head_2, b, body, brk):
    r = xa_air_rt_s_stmts(body, nth(1, b), nth(2, b), brk, None, None)
    names = nth(3, b)
    return [
        cons(head_2, cons(nth(0, b), nth(0, r))),
        xa_air_rt_s_elim_all(nth(1, r), names),
        nth(2, r),
        xa_air_rt_s_brk_elim(nth(3, r), brk, names, None)
    ]

# Expands one if arm as a single statement, returning (stmt facts exits brk) like xa-air-rt-s-stmt.
def xa_air_rt_s_arm(x, env, fs, brk):
    r = xa_air_rt_s_stmts([x], env, fs, brk, None, None)
    return [head(nth(0, r)), nth(1, r), nth(2, r), nth(3, r)]

# Returns `(i-sym k bound-form bound-atom)` when `c` is `(<=|< (+ i K) bound)` (or `(+ K i)`) with `1 <= K <= 4096`
# and loop-invariant `i64` `bound` (local symbol or `(len s)`), else `nil`.
# local
def xa_air_rt_s_match_add_cmp(c, env, assigned):
    if (not (al_truthy(xa_air_rt_s_form_p(c, 3)) and
        (al_eq(head(c), sym("<=")) or al_eq(head(c), sym("<"))) and
        al_truthy(xa_air_rt_s_form_p(nth(1, c), 3)) and
        al_eq(head(nth(1, c)), sym("+")))):
        return None
    else:
        lhs = nth(1, c)
        rhs = nth(2, c)
        a = nth(1, lhs)
        b = nth(2, lhs)
        ik = (cons(a, b) if (symbolp(a) and
            al_eq(xa_air_rt_s_binding(a, env), sym("i64")) and
            numberp(b) and
            (not f64p(b)) and
            (b >= 1) and
            (b <= 4096)) else (cons(b, a) if (symbolp(b) and
            al_eq(xa_air_rt_s_binding(b, env), sym("i64")) and
            numberp(a) and
            (not f64p(a)) and
            (a >= 1) and
            (a <= 4096)) else None))
        if (ik is None):
            return None
        else:
            bat = (symbol_to_string(rhs) if (symbolp(rhs) and
                al_eq(xa_air_rt_s_binding(rhs, env), sym("i64")) and
                (not al_truthy(xa_air_rt_in_list_p(symbol_to_string(rhs), assigned)))) else ((
                lambda e:
                    (symbol_to_string(nth(1, tail(e))) if ((not (e is None)) and pairp(tail(e))) else None)
            )(xa_sb_get(symbol_to_string(nth(1, rhs)), env)) if (al_truthy(xa_air_rt_s_form_p(rhs, 2)) and
                al_eq(head(rhs), sym("len")) and
                symbolp(nth(1, rhs))) else None))
            if (bat is None):
                return None
            else:
                return [head(ik), tail(ik), rhs, bat]

# Rewrites `(<=|< (+ i K) bound)` to `(<=|< i (- bound K))` when `fs` proves neither `i + K` nor `bound - K` wraps.
# local
def xa_air_rt_s_rewrite_add_cmp(c, env, fs, assigned):
    m = xa_air_rt_s_match_add_cmp(c, env, assigned)
    if ((not (m is None)) and
        al_truthy(xa_air_rt_s_room_p(fs, symbol_to_string(nth(0, m)), nth(1, m))) and
        al_truthy(xa_air_rt_s_room_p(fs, nth(3, m), (0 - nth(1, m))))):
        return [head(c), nth(0, m), [sym("-"), nth(2, m), nth(1, m)]]
    else:
        return c

# Expands a while loop: candidate invariants that fail at the end of the body are dropped and the body re-expanded.
def xa_air_rt_s_while_fix(x, env, base, cands, brk, assigned):
    head_2 = xa_air_rt_s_fact_add_all(base, cands)
    c0 = xa_air_rt_s_rewrite_add_cmp(xa_air_rt_s_fold_and(nth(1, x), env, head_2), env, head_2, assigned)
    c = xa_air_rt_s_expr(c0, sym("bool"), env, head_2)
    r = xa_air_rt_s_stmts(tail(tail(x)), env, xa_air_rt_s_cond_facts(nth(1, x), True, env, head_2), None, None, None)
    kept = (cands if al_truthy(nth(2, r)) else xa_air_rt_s_provable(nth(1, r), cands, None))
    if (xa_list_len(kept) < xa_list_len(cands)):
        return xa_air_rt_s_while_fix(x, env, base, kept, brk, assigned)
    else:
        return [
            cons(sym("while"), cons(c, nth(0, r))),
            xa_air_rt_s_join_all(nth(3, r), xa_air_rt_s_cond_facts(nth(1, x), None, env, head_2)),
            None,
            brk
        ]

# Expands a checked aligned 64-bit atomic slice op (`atomic-load-acq-u64`, `atomic-store-rel-u64!`,
# `atomic-cas-u64!`, `atomic-xadd-u64!`), reusing BCE bounds mode and proven 8-byte alignment facts from `fs`.
def xa_air_rt_s_atomic_form(x, env, fs):
    op = head(x)
    is_ld = al_eq(op, sym("atomic-load-acq-u64"))
    sl = (
        xa_air_rt_s_slice(nth(1, x), env)
        if al_truthy(is_ld)
        else xa_air_rt_s_mut_slice(nth(1, x), env)
    )
    mode = xa_air_rt_s_check_mode(nth(2, x), sl, 8, env, fs)
    idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
    al_p = xa_air_rt_s_mmio_aligned_p(sl, idx, 8, fs)
    tag = cons(al_p, mode)
    base_args = [tag, head(sl), nth(1, sl), nth(3, sl), idx]
    if al_truthy(is_ld):
        if (al_truthy(al_p) and al_eq(mode, sym("none"))):
            return [sym("load-acq"), sym("i64"), head(sl), idx]
        else:
            return cons(sym("xa-s-atomic-load"), base_args)
    elif al_eq(op, sym("atomic-store-rel-u64!")):
        val = xa_air_rt_s_expr(nth(3, x), sym("i64"), env, fs)
        if (al_truthy(al_p) and al_eq(mode, sym("none"))):
            return [sym("store-rel"), sym("i64"), head(sl), idx, val]
        else:
            return cons(sym("xa-s-atomic-store"), append(base_args, [val]))
    elif al_eq(op, sym("atomic-xadd-u64!")):
        delta = xa_air_rt_s_expr(nth(3, x), sym("i64"), env, fs)
        if (al_truthy(al_p) and al_eq(mode, sym("none"))):
            return [sym("xadd"), sym("i64"), head(sl), idx, delta]
        else:
            return cons(sym("xa-s-atomic-xadd"), append(base_args, [delta]))
    else:
        exp = xa_air_rt_s_expr(nth(3, x), sym("i64"), env, fs)
        des = xa_air_rt_s_expr(nth(4, x), sym("i64"), env, fs)
        return cons(sym("xa-s-atomic-cas"), append(base_args, [exp, des]))

# Keeps the slice's raw ABI base for alignment and selects residual bounds mode from `fs`.
# Emits a direct volatile load when bounds and natural base+offset alignment are already proven in `fs`.
def xa_air_rt_s_mmio_form(x, env, fs, write_p):
    op = head(x)
    w = (1 if (al_eq(op, sym("mmio-load-u8")) or al_eq(op, sym("mmio-put-u8!"))) else (2 if (al_eq(op, sym("mmio-load-u16")) or al_eq(op, sym("mmio-put-u16!"))) else (4 if (al_eq(op, sym("mmio-load-u32")) or al_eq(op, sym("mmio-put-u32!"))) else 8)))
    sl = (
        xa_air_rt_s_mut_slice(nth(1, x), env)
        if al_truthy(write_p)
        else xa_air_rt_s_slice(nth(1, x), env)
    )
    mode = xa_air_rt_s_check_mode(nth(2, x), sl, w, env, fs)
    idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
    args = [cons(w, mode), head(sl), nth(1, sl), nth(3, sl), idx]
    if al_truthy(write_p):
        return cons(sym("xa-s-mmio-put"), append(args, [xa_air_rt_s_expr(nth(3, x), sym("i64"), env, fs)]))
    elif (al_eq(mode, sym("none")) and al_truthy(xa_air_rt_s_mmio_aligned_p(sl, idx, w, fs))):
        if al_num_eq(w, 8):
            return [sym("load-vol"), sym("i64"), head(sl), idx]
        else:
            return [sym("zext"), sym("i64"), [sym("load-vol"), xa_air_rt_s_mem_sym(w), head(sl), idx]]
    else:
        return cons(sym("xa-s-mmio-load"), args)

# Typechecks and expands one statement; returns (stmt facts exits brk), where brk lists break-point facts
# of the innermost while (or is 'none outside loops) and exits is true when control never falls through.
def xa_air_rt_s_stmt(x, env, fs, brk):
    if (not (pairp(x) and al_truthy(xa_air_proper_list_p(x)))):
        raise RuntimeError("Alien-S: expected a statement")
    else:
        op = head(x)
        n = xa_list_len(x)
        if (al_eq(op, sym("return")) and al_num_eq(n, 2)):
            return [[sym("ret"), xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs)], fs, True, brk]
        elif (al_eq(op, sym("set!")) and al_num_eq(n, 3)):
            v = nth(1, x)
            if al_eq(xa_air_rt_s_binding(v, env), sym("i64")):
                return [
                    [sym("set!"), v, xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)],
                    xa_air_rt_s_assign(xa_air_rt_s_after_read(nth(2, x), env, fs, fs), symbol_to_string(v), nth(2, x), env),
                    None,
                    brk
                ]
            else:
                raise RuntimeError("Alien-S: slice parameters cannot be assigned")
        elif (al_eq(op, sym("put!")) and al_num_eq(n, 4)):
            sl = xa_air_rt_s_mut_slice(nth(1, x), env)
            idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            fs1 = xa_air_rt_s_after_read(nth(2, x), env, fs, fs)
            val = xa_air_rt_s_expr(nth(3, x), sym("i64"), env, fs1)
            fs2 = xa_air_rt_s_after_read(nth(3, x), env, fs1, fs1)
            mode = xa_air_rt_s_check_mode(nth(2, x), sl, 1, env, fs1)
            return [
                (
                    xa_air_rt_s_emit_elided_store(1, 0, sl, nth(2, x), idx, nth(3, x), val, env, fs1)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-byte-put"), mode, head(sl), nth(1, sl), idx, val]
                ),
                xa_air_rt_s_after_access(sl, nth(2, x), 1, env, fs2, fs2),
                None,
                brk
            ]
        elif ((al_eq(op, sym("put-u16!")) or al_eq(op, sym("put-u32!")) or al_eq(op, sym("put-u64!"))) and
            al_num_eq(n, 4)):
            w = (2 if al_eq(op, sym("put-u16!")) else (4 if al_eq(op, sym("put-u32!")) else 8))
            sl = xa_air_rt_s_mut_slice(nth(1, x), env)
            idx = xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
            fs1 = xa_air_rt_s_after_read(nth(2, x), env, fs, fs)
            val = xa_air_rt_s_expr(nth(3, x), sym("i64"), env, fs1)
            fs2 = xa_air_rt_s_after_read(nth(3, x), env, fs1, fs1)
            mode = xa_air_rt_s_check_mode(nth(2, x), sl, w, env, fs1)
            return [
                (
                    xa_air_rt_s_emit_elided_store(w, 0, sl, nth(2, x), idx, nth(3, x), val, env, fs1)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-put-w"), w, 0, mode, head(sl), nth(1, sl), idx, val]
                ),
                xa_air_rt_s_after_access(sl, nth(2, x), w, env, fs2, fs2),
                None,
                brk
            ]
        elif (al_truthy(xa_air_rt_in_list_p(
                op,
                [sym("mmio-put-u8!"), sym("mmio-put-u16!"), sym("mmio-put-u32!"), sym("mmio-put-u64!")]
            )) and
            al_num_eq(n, 4)):
            w = (1 if al_eq(op, sym("mmio-put-u8!")) else (2 if al_eq(op, sym("mmio-put-u16!")) else (4 if al_eq(op, sym("mmio-put-u32!")) else 8)))
            sl = xa_air_rt_s_mut_slice(nth(1, x), env)
            return [
                xa_air_rt_s_mmio_form(x, env, fs, True),
                xa_air_rt_s_add_mmio_align(sl, nth(2, x), w, xa_air_rt_s_after_access(sl, nth(2, x), w, env, fs, fs)),
                None,
                brk
            ]
        elif al_truthy(xa_air_rt_s_isa_stmt_p(op)):
            return [xa_air_rt_s_expand_isa_stmt(x, env, fs), fs, None, brk]
        elif (al_eq(op, sym("let-mv")) and (n >= 4) and al_truthy(xa_air_proper_list_p(nth(1, x)))):
            return xa_air_rt_s_expand_let_mv(x, env, fs, brk)
        elif (((al_eq(op, sym("atomic-store-rel-u64!")) or al_eq(op, sym("atomic-xadd-u64!"))) and
                al_num_eq(n, 4)) or
            (al_eq(op, sym("atomic-cas-u64!")) and al_num_eq(n, 5))):
            sl = xa_air_rt_s_mut_slice(nth(1, x), env)
            return [
                xa_air_rt_s_atomic_form(x, env, fs),
                xa_air_rt_s_add_mmio_align(sl, nth(2, x), 8, xa_air_rt_s_after_access(sl, nth(2, x), 8, env, fs, fs)),
                None,
                brk
            ]
        elif (al_num_eq(n, 1) and
            al_truthy(xa_air_rt_in_list_p(op, [sym("fence-acq"), sym("fence-rel"), sym("fence-seq")]))):
            return [
                [
                    sym("fence"),
                    (sym("io-acq") if al_eq(op, sym("fence-acq")) else (sym("io-rel") if al_eq(op, sym("fence-rel")) else sym("io-seq")))
                ],
                fs,
                None,
                brk
            ]
        elif (al_eq(op, sym("field-put!")) and al_num_eq(n, 6)):
            fld = xa_air_rt_s_lookup_field(nth(1, x), nth(2, x), env)
            off = nth(0, fld)
            w = nth(1, fld)
            sl = xa_air_rt_s_mut_slice(nth(3, x), env)
            idx = xa_air_rt_s_expr(nth(4, x), sym("i64"), env, fs)
            fs1 = xa_air_rt_s_after_read(nth(4, x), env, fs, fs)
            val = xa_air_rt_s_expr(nth(5, x), sym("i64"), env, fs1)
            fs2 = xa_air_rt_s_after_read(nth(5, x), env, fs1, fs1)
            mode = xa_air_rt_s_check_mode(nth(4, x), sl, (off + w), env, fs1)
            return [
                (
                    xa_air_rt_s_emit_elided_store(w, off, sl, nth(4, x), idx, nth(5, x), val, env, fs1)
                    if al_eq(mode, sym("none"))
                    else [sym("xa-s-put-w"), w, off, mode, head(sl), nth(1, sl), idx, val]
                ),
                xa_air_rt_s_after_access(sl, nth(4, x), (off + w), env, fs2, fs2),
                None,
                brk
            ]
        elif (al_eq(op, sym("break")) and al_num_eq(n, 1)):
            if al_eq(brk, sym("none")):
                raise RuntimeError("Alien-S: break outside while")
            else:
                return [[sym("break")], fs, True, cons(fs, brk)]
        elif (al_eq(op, sym("let")) and (n >= 3) and al_truthy(xa_air_proper_list_p(nth(1, x)))):
            return xa_air_rt_s_scope(sym("let"), xa_air_rt_s_let_bindings(nth(1, x), env, env, fs, fs, {}, None, None), tail(tail(x)), brk)
        elif (al_eq(op, sym("let*")) and (n >= 3) and al_truthy(xa_air_proper_list_p(nth(1, x)))):
            return xa_air_rt_s_scope(sym("let*"), xa_air_rt_s_bindings(nth(1, x), env, fs, None, None), tail(tail(x)), brk)
        elif (al_eq(op, sym("if")) and (al_num_eq(n, 3) or al_num_eq(n, 4))):
            c = xa_air_rt_s_expr(xa_air_rt_s_fold_cond(nth(1, x), env, fs), sym("bool"), env, fs)
            rt = xa_air_rt_s_arm(nth(2, x), env, xa_air_rt_s_cond_facts(nth(1, x), True, env, fs), brk)
            fe = xa_air_rt_s_cond_facts(nth(1, x), None, env, fs)
            re = (
                xa_air_rt_s_arm(nth(3, x), env, fe, nth(3, rt))
                if al_num_eq(n, 4)
                else [None, fe, None, nth(3, rt)]
            )
            ext = nth(2, rt)
            exe = nth(2, re)
            return [
                xa_air_rt_s_emit_if_fused(c, nth(0, rt), nth(0, re), al_bool(al_num_eq(n, 4))),
                (fs if (al_truthy(ext) and al_truthy(exe)) else (nth(1, re) if al_truthy(ext) else (nth(1, rt) if al_truthy(exe) else xa_air_rt_s_join(nth(1, rt), nth(1, re))))),
                (exe if al_truthy(ext) else None),
                nth(3, re)
            ]
        elif (al_eq(op, sym("while")) and (n >= 3)):
            return xa_air_rt_s_while(x, env, fs, brk)
        elif al_eq(op, sym("progn")):
            r = xa_air_rt_s_stmts(tail(x), env, fs, brk, None, None)
            return [cons(sym("progn"), nth(0, r)), nth(1, r), nth(2, r), nth(3, r)]
        else:
            raise RuntimeError("Alien-S: unsupported statement or wrong operand count")

# True when x is an integer literal in the i64 range (the only literals xa-air-rt-s-expr-type accepts).
def xa_air_rt_s_i64_lit_p(x):
    return (
        numberp(x) and
        (
            al_bool((not f64p(x))) and
            (al_bool((x >= -9223372036854775808)) and al_bool((x <= 9223372036854775807)))
        )
    )

# True when x is an integer literal or an i64 local: an operand that costs nothing to evaluate and cannot trap.
def xa_air_rt_s_bl_atom_p(x, env):
    if numberp(x):
        return xa_air_rt_s_i64_lit_p(x)
    elif (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        e = xa_sb_get(symbol_to_string(x), env)
        return (al_bool((not (e is None))) and al_eq(tail(e), sym("i64")))
    else:
        return None

# True when x is an atom or one total ALU operation over atoms (no slice access or call, so evaluating it never traps).
def xa_air_rt_s_bl_term_p(x, env):
    if al_truthy(xa_air_rt_s_bl_atom_p(x, env)):
        return True
    elif (al_truthy(xa_air_rt_s_form_p(x, 2)) and al_truthy(xa_air_rt_s_unop_p(head(x)))):
        return xa_air_rt_s_bl_atom_p(nth(1, x), env)
    elif (al_truthy(xa_air_rt_s_form_p(x, 3)) and
        (al_truthy(xa_air_rt_in_list_p(
                head(x),
                [sym("+"), sym("-"), sym("*"), sym("bit-and"), sym("bit-or"), sym("bit-xor")]
            )) or
            al_truthy(xa_air_rt_s_shift_p(head(x))))):
        return (
            xa_air_rt_s_bl_atom_p(nth(2, x), env)
            if al_truthy(xa_air_rt_s_bl_atom_p(nth(1, x), env))
            else None
        )
    else:
        return None

# Worklist check for xa-air-rt-s-bl-cond-p: k counts the comparisons seen so far (at most 4 are eager).
def xa_air_rt_s_bl_cond_loop(stk, env, k):
    if (k > 4):
        return None
    elif (stk is None):
        return True
    else:
        c = head(stk)
        if (not (pairp(c) and al_truthy(xa_air_proper_list_p(c)))):
            return None
        elif (al_eq(head(c), sym("not")) and al_truthy(xa_air_rt_s_form_p(c, 2))):
            return xa_air_rt_s_bl_cond_loop(cons(nth(1, c), tail(stk)), env, k)
        elif ((al_eq(head(c), sym("and")) or al_eq(head(c), sym("or"))) and (xa_list_len(c) >= 2)):
            return xa_air_rt_s_bl_cond_loop(xa_append_fast(tail(c), tail(stk)), env, k)
        elif (al_truthy(xa_air_rt_s_form_p(c, 3)) and
            al_truthy(xa_air_rt_in_list_p(
                head(c),
                [
                    sym("<"),
                    sym("<="),
                    sym(">"),
                    sym(">="),
                    sym("="),
                    sym("!="),
                    sym("u<"),
                    sym("u<="),
                    sym("u>"),
                    sym("u>=")
                ]
            ))):
            return (
                (
                    xa_air_rt_s_bl_cond_loop(tail(stk), env, al_wrap((k + 1)))
                    if al_truthy(xa_air_rt_s_bl_term_p(nth(2, c), env))
                    else None
                )
                if al_truthy(xa_air_rt_s_bl_term_p(nth(1, c), env))
                else None
            )
        else:
            return None

# True when condition c is at most 4 comparisons of trap-free terms joined by and/or/not, so evaluating all of it
# eagerly (no short circuit) has the same result and no effect.
def xa_air_rt_s_bl_cond_p(c, env):
    return xa_air_rt_s_bl_cond_loop([c], env, 0)

# The comparison that holds exactly when `(op a b)` does not.
def xa_air_rt_s_neg_cmp(op):
    if al_eq(op, sym("<")):
        return sym(">=")
    elif al_eq(op, sym(">=")):
        return sym("<")
    elif al_eq(op, sym(">")):
        return sym("<=")
    elif al_eq(op, sym("<=")):
        return sym(">")
    elif al_eq(op, sym("=")):
        return sym("!=")
    elif al_eq(op, sym("!=")):
        return sym("=")
    elif al_eq(op, sym("u<")):
        return sym("u>=")
    elif al_eq(op, sym("u>=")):
        return sym("u<")
    elif al_eq(op, sym("u>")):
        return sym("u<=")
    else:
        return sym("u>")

# Expands an eager condition (xa-air-rt-s-bl-cond-p) to an i64 that is 1 when c evaluates to pol and 0 otherwise:
# each comparison (negated for pol false) becomes a zext bit and and/or become bitwise and/or (De Morgan).
def xa_air_rt_s_bl_bits(c, pol, env, fs):
    op = head(c)
    if al_eq(op, sym("not")):
        return xa_air_rt_s_bl_bits(nth(1, c), al_bool((not al_truthy(pol))), env, fs)
    elif (al_eq(op, sym("and")) or al_eq(op, sym("or"))):
        bits = xa_air_rt_s_bl_bits_args(tail(c), pol, env, fs, None)
        return xa_air_rt_s_bl_fold((sym("and") if al_eq(al_eq(op, sym("and")), pol) else sym("or")), head(bits), tail(bits))
    else:
        return [
            sym("zext"),
            sym("i64"),
            xa_air_rt_s_expr((c if al_truthy(pol) else [xa_air_rt_s_neg_cmp(op), nth(1, c), nth(2, c)]), sym("bool"), env, fs)
        ]

# Folds expanded 0/1 operands into nested binary bitwise `(op (op a b) c)` forms (a single operand is itself).
def xa_air_rt_s_bl_fold(op, acc, xs):
    if (xs is None):
        return acc
    else:
        return xa_air_rt_s_bl_fold(op, [op, acc, head(xs)], tail(xs))

# Expands each operand of an eager and/or with xa-air-rt-s-bl-bits.
def xa_air_rt_s_bl_bits_args(xs, pol, env, fs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_rt_s_bl_bits_args(tail(xs), pol, env, fs, cons(xa_air_rt_s_bl_bits(head(xs), pol, env, fs), acc))

# Branch-free `(if c a b)` for eager `c`: handles `{0, 2^k}` on all leaves, and `{-1, 1}` / 3-way `(-1, 1, 0)` on module leaves.
def xa_air_rt_s_bl_if(c, a, b, env, fs):
    if (not al_truthy(xa_air_rt_s_bl_cond_p(c, env))):
        return None
    elif ((not (xa_sb_get("xa-s-fns", env) is None)) and
        al_equal(a, -1) and
        al_truthy(xa_air_rt_s_form_p(c, 3)) and
        al_eq(head(c), sym("<")) and
        al_truthy(xa_air_rt_s_form_p(b, 4)) and
        al_eq(head(b), sym("if")) and
        al_equal(nth(2, b), 1) and
        al_equal(nth(3, b), 0) and
        al_truthy(xa_air_rt_s_form_p(nth(1, b), 3)) and
        al_eq(head(nth(1, b)), sym(">")) and
        al_equal(nth(1, c), nth(1, nth(1, b))) and
        al_equal(nth(2, c), nth(2, nth(1, b)))):
        return [sym("-"), xa_air_rt_s_bl_bits(nth(1, b), True, env, fs), xa_air_rt_s_bl_bits(c, True, env, fs)]
    elif (not (al_truthy(xa_air_rt_s_i64_lit_p(a)) and
        al_truthy(xa_air_rt_s_i64_lit_p(b)) and
        (not al_num_eq(a, b)))):
        return None
    elif (al_num_eq(a, 0) or al_num_eq(b, 0)):
        pol = al_bool((not al_num_eq(a, 0)))
        bit = (a if al_truthy(pol) else b)
        k = xa_air_opt_u64_pow2_exp(xa_air_opt_u64_wrap(bit))
        if al_num_eq(bit, 1):
            return xa_air_rt_s_bl_bits(c, pol, env, fs)
        elif (k >= 0):
            return [sym("shl"), xa_air_rt_s_bl_bits(c, pol, env, fs), k]
        else:
            return None
    elif ((not (xa_sb_get("xa-s-fns", env) is None)) and
        ((al_num_eq(a, -1) and al_num_eq(b, 1)) or (al_num_eq(a, 1) and al_num_eq(b, -1)))):
        return [sym("-"), [sym("shl"), xa_air_rt_s_bl_bits(c, al_bool(al_num_eq(a, 1)), env, fs), 1], 1]
    else:
        return None

# Rewrites `(if c (return a))` followed by `(return b)`, for integer literals a/b, into `(return (if c a b))`, which
# xa-air-rt-s-bl-if can then expand branch-free; other statement lists are returned unchanged.
def xa_air_rt_s_bl_ret_pair(xs, env):
    s1 = head(xs)
    s2 = (head(tail(xs)) if pairp(tail(xs)) else None)
    if (al_truthy(xa_air_rt_s_form_p(s1, 3)) and
        al_eq(head(s1), sym("if")) and
        al_truthy(xa_air_rt_s_form_p(nth(2, s1), 2)) and
        al_eq(head(nth(2, s1)), sym("return")) and
        al_truthy(xa_air_rt_s_form_p(s2, 2)) and
        al_eq(head(s2), sym("return")) and
        al_truthy(xa_air_rt_s_i64_lit_p(nth(1, nth(2, s1)))) and
        al_truthy(xa_air_rt_s_i64_lit_p(nth(1, s2))) and
        al_truthy(xa_air_rt_s_bl_cond_p(nth(1, s1), env))):
        return cons([sym("return"), [sym("if"), nth(1, s1), nth(1, nth(2, s1)), nth(1, s2)]], tail(tail(xs)))
    else:
        return xs

# True when facts fs prove that eager condition c holds: assuming its negation leaves the facts contradictory.
def xa_air_rt_s_proven_p(c, env, fs):
    return (
        al_bool((not al_truthy(xa_air_rt_s_feasible_p(xa_air_rt_s_cond_facts(c, None, env, fs)))))
        if al_truthy(xa_air_rt_s_bl_cond_p(c, env))
        else None
    )

# Drops the operands of a top-level `and` that the facts (plus the earlier operands) already prove, keeping at
# least the last operand; c is unchanged when it is not an `and`. The result evaluates the same under fs.
def xa_air_rt_s_fold_and(c, env, fs):
    if (pairp(c) and
        al_eq(head(c), sym("and")) and
        al_truthy(xa_air_proper_list_p(c)) and
        (xa_list_len(c) >= 3)):
        kept = xa_air_rt_s_fold_and_loop(tail(c), env, fs, None)
        if (kept is None):
            return head(reverse(tail(c)))
        elif (tail(kept) is None):
            return head(kept)
        else:
            return cons(sym("and"), kept)
    else:
        return c

# Keeps each operand of xs not proven by fs, threading every operand's facts left to right.
def xa_air_rt_s_fold_and_loop(xs, env, fs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_rt_s_fold_and_loop(tail(xs), env, xa_air_rt_s_cond_facts(head(xs), True, env, fs), (acc if al_truthy(xa_air_rt_s_proven_p(head(xs), env, fs)) else cons(head(xs), acc)))

# Counts the residual bounds guards (accesses with a mode other than none) in an expanded statement worklist.
def xa_air_rt_s_guard_count(stk, k):
    if (stk is None):
        return k
    elif (not pairp(head(stk))):
        return xa_air_rt_s_guard_count(tail(stk), k)
    else:
        f = head(stk)
        hd = head(f)
        mode = (nth(1, f) if (al_truthy(xa_air_rt_in_list_p(hd, [sym("xa-s-byte-at"), sym("xa-s-load-u64"), sym("xa-s-byte-put")])) and
            pairp(tail(f))) else (nth(3, f) if (al_truthy(xa_air_rt_in_list_p(hd, [sym("xa-s-load-w"), sym("xa-s-put-w")])) and
            (xa_list_len(f) >= 4)) else (tail(nth(1, f)) if (al_truthy(xa_air_rt_in_list_p(
                hd,
                [
                    sym("xa-s-mmio-load"),
                    sym("xa-s-mmio-put"),
                    sym("xa-s-atomic-load"),
                    sym("xa-s-atomic-store"),
                    sym("xa-s-atomic-cas"),
                    sym("xa-s-atomic-xadd")
                ]
            )) and
            pairp(tail(f)) and
            pairp(nth(1, f))) else sym("none"))))
        return xa_air_rt_s_guard_count(cons(head(f), cons(tail(f), tail(stk))), (k if al_eq(mode, sym("none")) else al_wrap((k + 1))))

# True when `sym` is proven equal to any symbol in `xs` under bounds facts `fs`.
# local
def xa_air_rt_s_sym_eq_any_p(sym_2, xs, fs):
    if (xs is None):
        return None
    elif al_truthy(xa_air_rt_s_sym_eq_p(sym_2, head(xs), fs)):
        return True
    else:
        return xa_air_rt_s_sym_eq_any_p(sym_2, tail(xs), fs)

# True when atom `nm` is already proven to lie in `[0, 2^62 - 1]` under `fs`.
# local
def xa_air_rt_s_len_in_range_p(fs, nm):
    return (
        xa_air_rt_s_prove(fs, nm, xa_air_rt_s_zero(), 4611686018427387903)
        if al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), nm, 0))
        else None
    )

# Length atoms (xa-s-len-NAME symbols) of the slices loop x mentions whose length fs does not prove in `[0, 2^62 - 1]`.
def xa_air_rt_s_loop_lens(syms, env, fs, acc):
    if (syms is None):
        return acc
    else:
        e = xa_sb_get(symbol_to_string(head(syms)), env)
        ln = (nth(1, tail(e)) if ((not (e is None)) and pairp(tail(e))) else None)
        return xa_air_rt_s_loop_lens(tail(syms), env, fs, (
            acc
            if ((ln is None) or
                al_truthy(xa_air_rt_s_sym_eq_any_p(ln, acc, fs)) or
                al_truthy(xa_air_rt_s_len_in_range_p(fs, symbol_to_string(ln))))
            else cons(ln, acc)
        ))

# Also appends loop-invariant `bound` symbol of `(<=|< (+ i K) bound)` to `lens` when not proven in `[0, 2^62 - 1]`.
# local
def xa_air_rt_s_add_cond_bound(c, env, fs, assigned, lens):
    m = xa_air_rt_s_match_add_cmp(c, env, assigned)
    if ((not (m is None)) and
        symbolp(nth(2, m)) and
        (not al_truthy(xa_air_rt_s_sym_eq_any_p(nth(2, m), lens, fs))) and
        (not al_truthy(xa_air_rt_s_len_in_range_p(fs, nth(3, m))))):
        return cons(nth(2, m), lens)
    else:
        return lens

# Adds `0 <= s <= 2^62 - 1` (`4611686018427387903`) for every symbol in `lens` to `fs`.
def xa_air_rt_s_nonneg_lens(lens, fs):
    if (lens is None):
        return fs
    else:
        nm = symbol_to_string(head(lens))
        z = xa_air_rt_s_zero()
        fs1 = xa_air_rt_s_fact_add(fs, z, nm, 0)
        fs2 = xa_air_rt_s_fact_add(fs1, nm, z, 4611686018427387903)
        return xa_air_rt_s_nonneg_lens(tail(lens), fs2)

# Folds a non-empty symbol list into nested routine-DSL bitwise `(or ...)` expressions.
# local
def xa_air_rt_s_or_syms(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_rt_s_or_syms(tail(xs), [sym("or"), acc, head(xs)])

# Routine-DSL test that some symbol in `lens` lies outside `[0, 2^62 - 1]` (`(!= (shr (or l1 ...) 62) 0)`).
def xa_air_rt_s_lens_test(lens):
    return [sym("!="), [sym("shr"), xa_air_rt_s_or_syms(tail(lens), head(lens)), 62], 0]

# True when `rhs` is `(+ v step)` or `(+ step v)` matching `k` (`k == 0` accepts any literal `1..4096`; `k > 0` requires exact `k`).
# local
def xa_air_rt_s_step_rhs_p(v, rhs, k):
    return (
        (
            (
                lambda c:
                    (
                        (
                            ((al_bool((c >= 1)) and al_bool((c <= 4096))) if al_num_eq(k, 0) else al_equal(c, k))
                            if (not f64p(c))
                            else None
                        )
                        if numberp(c)
                        else None
                    )
            )((nth(2, rhs) if al_eq(nth(1, rhs), v) else (nth(1, rhs) if al_eq(nth(2, rhs), v) else None)))
            if al_eq(head(rhs), sym("+"))
            else None
        )
        if al_truthy(xa_air_rt_s_form_p(rhs, 3))
        else None
    )

# Worklist check: returns `t` when `v` has >= 1 `set!` in `stk` and every `set!` matches `xa-air-rt-s-step-rhs-p` with `k`.
# local
def xa_air_rt_s_step_walk(stk, v, k, seen):
    if (stk is None):
        return seen
    elif (not pairp(head(stk))):
        return xa_air_rt_s_step_walk(tail(stk), v, k, seen)
    else:
        f = head(stk)
        if (al_eq(head(f), sym("set!")) and pairp(tail(f)) and al_eq(nth(1, f), v)):
            if (al_truthy(xa_air_rt_s_form_p(f, 3)) and al_truthy(xa_air_rt_s_step_rhs_p(v, nth(2, f), k))):
                return xa_air_rt_s_step_walk(tail(stk), v, k, True)
            else:
                return None
        elif ((al_eq(head(f), sym("let")) or al_eq(head(f), sym("let*"))) and
            pairp(tail(f)) and
            al_truthy(xa_air_rt_s_binds_sym_p(nth(1, f), v))):
            return None
        else:
            return xa_air_rt_s_step_walk(cons(head(f), cons(tail(f), tail(stk))), v, k, seen)

# Collects relevant monotonically-incremented `i64` IVs in `assigned` not yet proven `>= 0` in `fs`.
# local
def xa_air_rt_s_mono_ivs(assigned, body, env, fs, acc):
    if (assigned is None):
        return reverse(acc)
    else:
        nm = head(assigned)
        sym_2 = string_to_symbol(nm)
        e = xa_sb_get(nm, env)
        ok = (
            (
                (
                    (
                        xa_air_rt_s_step_walk(body, sym_2, 0, None)
                        if (not al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), nm, 0)))
                        else None
                    )
                    if al_truthy(xa_air_rt_s_rel_p(nm, env))
                    else None
                )
                if al_eq(tail(e), sym("i64"))
                else None
            )
            if (not (e is None))
            else None
        )
        return xa_air_rt_s_mono_ivs(tail(assigned), body, env, fs, (cons(sym_2, acc) if al_truthy(ok) else acc))

# Adds `0 <= v` for each IV symbol in `ivs` to `fs`.
# local
def xa_air_rt_s_nonneg_ivs(ivs, fs):
    if (ivs is None):
        return fs
    else:
        return xa_air_rt_s_nonneg_ivs(tail(ivs), xa_air_rt_s_fact_add(fs, xa_air_rt_s_zero(), symbol_to_string(head(ivs)), 0))

# Routine-DSL test that some IV in `ivs` is negative (`(< (or v1 ...) 0)`).
# local
def xa_air_rt_s_ivs_test(ivs):
    return [sym("<"), xa_air_rt_s_or_syms(tail(ivs), head(ivs)), 0]

# True when x is an integer literal or a symbol the loop never assigns (names in assigned).
def xa_air_rt_s_inv_atom_p(x, assigned):
    if numberp(x):
        return al_bool((not f64p(x)))
    elif (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        return al_bool((not al_truthy(xa_air_rt_in_list_p(symbol_to_string(x), assigned))))
    else:
        return None

# True when routine-DSL x is a total i64 ALU operation of two loop-invariant atoms, at least one a symbol. `and`/`or`
# are never hoisted: in a loop test they may be the boolean short-circuit forms rather than bitwise ops.
def xa_air_rt_s_inv_p(x, assigned):
    return (
        (
            (
                (
                    al_bool((not (numberp(nth(1, x)) and numberp(nth(2, x)))))
                    if al_truthy(xa_air_rt_s_inv_atom_p(nth(2, x), assigned))
                    else None
                )
                if al_truthy(xa_air_rt_s_inv_atom_p(nth(1, x), assigned))
                else None
            )
            if al_truthy(xa_air_rt_in_list_p(
                head(x),
                [sym("+"), sym("-"), sym("*"), sym("shl"), sym("shr"), sym("sar"), sym("xor")]
            ))
            else None
        )
        if al_truthy(xa_air_rt_s_form_p(x, 3))
        else None
    )

# Replaces each loop-invariant term (xa-air-rt-s-inv-p) of routine-DSL form x by a fresh local named pfx + K;
# st is (next-K . reversed let bindings). Returns (x' . st').
def xa_air_rt_s_inv_term(x, assigned, pfx, st):
    if al_truthy(xa_air_rt_s_inv_p(x, assigned)):
        nm = string_to_symbol((pfx + str(head(st))))
        return cons(nm, cons(al_wrap((head(st) + 1)), cons([nm, sym("i64"), x], tail(st))))
    elif (pairp(x) and al_truthy(xa_air_proper_list_p(x))):
        r = xa_air_rt_s_inv_args(tail(x), assigned, pfx, st, None)
        return cons(cons(head(x), head(r)), tail(r))
    else:
        return cons(x, st)

# Applies xa-air-rt-s-inv-term to each operand of a routine-DSL form.
def xa_air_rt_s_inv_args(xs, assigned, pfx, st, acc):
    if (xs is None):
        return cons(reverse(acc), st)
    else:
        r = xa_air_rt_s_inv_term(head(xs), assigned, pfx, st)
        return xa_air_rt_s_inv_args(tail(xs), assigned, pfx, tail(r), cons(head(r), acc))

# Inverts an expanded `(while c body...)` to bottom-tested form when `fs` proves eager condition `src-c` holds on
# entry and `body` contains no `continue`, eliminating the initial jump and redundant entry test.
# local
def xa_air_rt_s_invert_proven(stmt, src_c, env, fs):
    if (pairp(stmt) and
        al_eq(head(stmt), sym("while")) and
        (not al_equal(nth(1, stmt), [sym("=="), 1, 1])) and
        al_truthy(xa_air_rt_s_feasible_p(fs)) and
        al_truthy(xa_air_rt_s_proven_p(src_c, env, fs)) and
        (not al_truthy(xa_air_rt_s_has_continue_p(tail(tail(stmt)))))):
        return cons(
            sym("while"),
            cons(
                [sym("=="), 1, 1],
                append(tail(tail(stmt)), [[sym("if"), [sym("not"), nth(1, stmt)], [sym("break")]]])
            )
        )
    else:
        return stmt

# Hoists the loop-invariant total ALU terms of an expanded `(while c body...)` test into a `let` around the loop, so
# they are computed once (operands never change in the loop and the operations cannot trap). The locals are named
# xa-s-inv-<loop depth>-<k>, so a nested loop's hoisted names never shadow an enclosing loop's.
def xa_air_rt_s_hoist_while(stmt, assigned, depth):
    r = xa_air_rt_s_inv_term(nth(1, stmt), assigned, ("xa-s-inv-" + str(depth) + "-"), cons(0, None))
    if (tail(tail(r)) is None):
        return stmt
    else:
        return [sym("let"), reverse(tail(tail(r))), cons(sym("while"), cons(head(r), tail(tail(stmt))))]

# Hoists invariant loop test terms and inverts the loop to bottom-tested form when entry facts prove `src-c`.
# local
def xa_air_rt_s_hoist_and_invert(stmt, src_c, env, fs, assigned, depth):
    r = xa_air_rt_s_inv_term(nth(1, stmt), assigned, ("xa-s-inv-" + str(depth) + "-"), cons(0, None))
    w1 = xa_air_rt_s_invert_proven(cons(sym("while"), cons(head(r), tail(tail(stmt)))), src_c, env, fs)
    if (tail(tail(r)) is None):
        return w1
    else:
        return [sym("let"), reverse(tail(tail(r))), w1]

# Splits non-empty list `xs` into `(prefix . last)` (tail-recursive for Stage-0).
def xa_air_rt_s_split_last(xs, acc):
    if (tail(xs) is None):
        return cons(reverse(acc), head(xs))
    else:
        return xa_air_rt_s_split_last(tail(xs), cons(head(xs), acc))

# True when any binding in `bs` declares symbol `v` or names `v` as its type.
# local
def xa_air_rt_s_binds_sym_p(bs, v):
    if (not pairp(bs)):
        return None
    elif (pairp(head(bs)) and
        (al_eq(head(head(bs)), v) or (pairp(tail(head(bs))) and al_eq(nth(1, head(bs)), v)))):
        return True
    else:
        return xa_air_rt_s_binds_sym_p(tail(bs), v)

# Checks that worklist `wl` has <= `lim` nodes and no disallowed ops (mutating/shadowing `v`, loops, exits, calls,
# MMIO, quoted data, or `v` appearing in a non-expression struct/field/slice name slot).
# local
def xa_air_rt_s_unroll_body_ok_p(wl, v, lim: int):
    if (lim < 0):
        return None
    elif (wl is None):
        return True
    else:
        f = head(wl)
        if (f is None):
            return xa_air_rt_s_unroll_body_ok_p(tail(wl), v, lim)
        elif (not pairp(f)):
            return xa_air_rt_s_unroll_body_ok_p(tail(wl), v, al_wrap((lim - 1)))
        else:
            hd = head(f)
            if al_eq(hd, v):
                return None
            elif al_truthy(xa_air_rt_in_list_p(
                hd,
                [
                    sym("while"),
                    sym("break"),
                    sym("continue"),
                    sym("return"),
                    sym("call-leaf"),
                    sym("quote"),
                    sym("quasiquote"),
                    sym("let-mv"),
                    sym("mmio-load-u8"),
                    sym("mmio-load-u16"),
                    sym("mmio-load-u32"),
                    sym("mmio-load-u64"),
                    sym("mmio-put-u8!"),
                    sym("mmio-put-u16!"),
                    sym("mmio-put-u32!"),
                    sym("mmio-put-u64!"),
                    sym("fence-acq"),
                    sym("fence-rel"),
                    sym("fence-seq"),
                    sym("x64-in8"),
                    sym("x64-in16"),
                    sym("x64-in32"),
                    sym("x64-out8!"),
                    sym("x64-out16!"),
                    sym("x64-out32!"),
                    sym("x64-rdmsr"),
                    sym("x64-wrmsr!"),
                    sym("x64-cpuid"),
                    sym("x64-rdtsc"),
                    sym("x64-rdrand"),
                    sym("x64-rdseed"),
                    sym("x64-hlt"),
                    sym("a64-mrs"),
                    sym("a64-msr!"),
                    sym("a64-rndr"),
                    sym("a64-rndrrs"),
                    sym("a64-hvc0"),
                    sym("a64-smc0"),
                    sym("a64-wfi"),
                    sym("a64-dc-cvac"),
                    sym("a64-dc-civac"),
                    sym("a64-dc-ivac"),
                    sym("a64-ic-ivau"),
                    sym("a64-dsb-sy"),
                    sym("a64-dsb-ish"),
                    sym("a64-dsb-ishst"),
                    sym("a64-isb")
                ]
            )):
                return None
            elif (al_eq(hd, sym("set!")) and pairp(tail(f)) and al_eq(nth(1, f), v)):
                return None
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*"))) and
                pairp(tail(f)) and
                al_truthy(xa_air_rt_s_binds_sym_p(nth(1, f), v))):
                return None
            elif ((al_eq(hd, sym("field-get")) or al_eq(hd, sym("field-put!"))) and
                (xa_list_len(f) >= 4) and
                (al_eq(nth(1, f), v) or al_eq(nth(2, f), v) or al_eq(nth(3, f), v))):
                return None
            elif (al_truthy(xa_air_rt_in_list_p(
                    hd,
                    [
                        sym("sizeof"),
                        sym("offsetof"),
                        sym("len"),
                        sym("at"),
                        sym("at-unchecked"),
                        sym("load-u16"),
                        sym("load-u32"),
                        sym("load-u64"),
                        sym("put!"),
                        sym("put-u16!"),
                        sym("put-u32!"),
                        sym("put-u64!"),
                        sym("atomic-load-acq-u64"),
                        sym("atomic-store-rel-u64!"),
                        sym("atomic-xadd-u64!"),
                        sym("atomic-cas-u64!")
                    ]
                )) and
                pairp(tail(f)) and
                al_eq(nth(1, f), v)):
                return None
            elif pairp(hd):
                return xa_air_rt_s_unroll_body_ok_p(cons(hd, xa_append_fast(tail(f), tail(wl))), v, al_wrap((lim - 1)))
            else:
                return xa_air_rt_s_unroll_body_ok_p(xa_append_fast(tail(f), tail(wl)), v, al_wrap((lim - 1)))

# Number of leading non-expression list items (operator + non-expr name/binder slots) preserved verbatim by `subst`.
# local
def xa_air_rt_s_subst_keep_n(hd):
    if (al_eq(hd, sym("field-get")) or al_eq(hd, sym("field-put!"))):
        return 4
    elif al_eq(hd, sym("set!")):
        return 2
    elif al_truthy(xa_air_rt_in_list_p(
        hd,
        [
            sym("len"),
            sym("at"),
            sym("at-unchecked"),
            sym("load-u16"),
            sym("load-u32"),
            sym("load-u64"),
            sym("put!"),
            sym("put-u16!"),
            sym("put-u32!"),
            sym("put-u64!"),
            sym("atomic-load-acq-u64"),
            sym("atomic-store-rel-u64!"),
            sym("atomic-xadd-u64!"),
            sym("atomic-cas-u64!")
        ]
    )):
        return 2
    else:
        return 1

# Pushes `('lit . elem)` for the first `keep` items of `xs` and `('down . elem)` for the remaining expression items.
# local
def xa_air_rt_s_push_form(xs, keep: int, rest):
    return xa_obj_wasm_bs(reverse(xa_air_rt_s_tag_form(xs, keep, None)), rest)

# Tags the first `keep` elements of `xs` as `'lit` (non-expression positions) and the rest as `'down` (expressions).
# local
def xa_air_rt_s_tag_form(xs, keep: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_rt_s_tag_form(tail(xs), al_wrap((keep - 1)), cons(cons((sym("lit") if (keep > 0) else sym("down")), head(xs)), acc))

# Pushes `let`/`let*` bindings `(name [ty] init)` so `name`/`ty` stay `'lit` and `init` substitutes as `'down`.
# local
def xa_air_rt_s_push_binds(binds, rest):
    return xa_air_rt_s_push_binds_rev(reverse(binds), cons(cons(sym("up"), xa_list_len(binds)), rest))

# Reversed helper for `xa-air-rt-s-push-binds`.
# local
def xa_air_rt_s_push_binds_rev(rbs, rest):
    if (rbs is None):
        return rest
    else:
        b = head(rbs)
        return xa_air_rt_s_push_binds_rev(tail(rbs), (
            (
                lambda n:
                    xa_air_rt_s_push_form(b, (2 if (n >= 3) else 1), cons(cons(sym("up"), n), rest))
            )(xa_list_len(b))
            if (pairp(b) and pairp(tail(b)))
            else cons(cons(sym("lit"), b), rest)
        ))

# Expression-position-only substitution of `v -> k` inside a statement list (skips quotes, binders, and name slots).
# local
def xa_air_rt_s_subst_sym_stk(stmts, v, k):
    w0 = xa_obj_wasm_bs(reverse(xa_air_rt_s_tag_form(stmts, 0, None)), [cons(sym("up"), xa_list_len(stmts))])
    return xa_air_rt_s_subst_stk_loop(w0, None, v, k)

# Stack machine for `xa-air-rt-s-subst-sym-stk`: `work` entries are `('down . node)`, `('lit . node)`, or `('up . n)`.
# local
def xa_air_rt_s_subst_stk_loop(work, vals, v, k):
    if (work is None):
        return head(vals)
    else:
        item = head(work)
        rest = tail(work)
        if al_eq(head(item), sym("up")):
            r = xa_air_rt_s_pop_n(vals, tail(item), None)
            return xa_air_rt_s_subst_stk_loop(rest, cons(head(r), tail(r)), v, k)
        elif al_eq(head(item), sym("lit")):
            return xa_air_rt_s_subst_stk_loop(rest, cons(tail(item), vals), v, k)
        else:
            nd = tail(item)
            if al_eq(nd, v):
                return xa_air_rt_s_subst_stk_loop(rest, cons(k, vals), v, k)
            elif (not pairp(nd)):
                return xa_air_rt_s_subst_stk_loop(rest, cons(nd, vals), v, k)
            elif al_truthy(xa_air_rt_in_list_p(head(nd), [sym("quote"), sym("quasiquote"), sym("sizeof"), sym("offsetof")])):
                return xa_air_rt_s_subst_stk_loop(rest, cons(nd, vals), v, k)
            elif ((al_eq(head(nd), sym("let")) or al_eq(head(nd), sym("let*"))) and
                pairp(tail(nd)) and
                pairp(nth(1, nd))):
                w_body = xa_air_rt_s_push_form(tail(tail(nd)), 0, cons(cons(sym("up"), xa_list_len(nd)), rest))
                w_bnd = xa_air_rt_s_push_binds(nth(1, nd), w_body)
                return xa_air_rt_s_subst_stk_loop(cons(cons(sym("lit"), head(nd)), w_bnd), vals, v, k)
            else:
                w1 = xa_air_rt_s_push_form(nd, xa_air_rt_s_subst_keep_n(head(nd)), cons(cons(sym("up"), xa_list_len(nd)), rest))
                return xa_air_rt_s_subst_stk_loop(w1, vals, v, k)

# Pops `n` values from `vals` into a list in order, returning `(list . remaining-vals)`.
# local
def xa_air_rt_s_pop_n(vals, n: int, acc):
    if (n <= 0):
        return cons(acc, vals)
    else:
        return xa_air_rt_s_pop_n(tail(vals), al_wrap((n - 1)), cons(head(vals), acc))

# Computes `f^n(u)` over GF(2) where `f(x) = (x >> 1) ^ (if (x & 1) == 1 then c else 0)` for non-negative `u, c`.
# local
def xa_air_rt_s_gf2_pow(u, c, n: int):
    if (n <= 0):
        return u
    else:
        odd = al_bool(al_num_eq((u % 2), 1))
        h = al_div(u, 2)
        return xa_air_rt_s_gf2_pow(((h ^ c) if al_truthy(odd) else h), c, al_wrap((n - 1)))

# Builds the list of bit-masked GF(2) terms `(bit-and (sar (shl acc (63 - b)) 63) f^n(2^b))` for `b = 0..n-1`.
# local
def xa_air_rt_s_gf2_terms(acc, c, b: int, n: int, out):
    if (b >= n):
        return reverse(out)
    else:
        mb = xa_air_rt_s_gf2_pow(xa_air_h2l_pow2_val_loop(b, 1), c, n)
        term = (
            None
            if al_num_eq(mb, 0)
            else [sym("bit-and"), [sym("sar"), [sym("shl"), acc, al_wrap((63 - b))], 63], mb]
        )
        return xa_air_rt_s_gf2_terms(acc, c, al_wrap((b + 1)), n, (out if (term is None) else cons(term, out)))

# Folds expression list `xs` into a left-associative `bit-xor` chain onto `acc`.
# local
def xa_air_rt_s_xor_chain(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_rt_s_xor_chain(tail(xs), [sym("bit-xor"), acc, head(xs)])

# Splits `xs` into alternating even/odd lists `(evens . odds)` for low-register 2-accumulator XOR reduction.
# local
def xa_air_rt_s_split_eo(xs, ev, od):
    if (xs is None):
        return cons(reverse(ev), reverse(od))
    elif (tail(xs) is None):
        return cons(reverse(cons(head(xs), ev)), reverse(od))
    else:
        return xa_air_rt_s_split_eo(tail(tail(xs)), cons(head(xs), ev), cons(nth(1, xs), od))

# Reduces `xs` into a 2-accumulator `bit-xor` tree (halves serial depth while keeping at most 2 live temps).
# local
def xa_air_rt_s_xor_tree(xs):
    sp = xa_air_rt_s_split_eo(xs, None, None)
    ev = head(sp)
    od = tail(sp)
    if (od is None):
        return xa_air_rt_s_xor_chain(tail(ev), head(ev))
    else:
        return [
            sym("bit-xor"),
            xa_air_rt_s_xor_chain(tail(ev), head(ev)),
            xa_air_rt_s_xor_chain(tail(od), head(od))
        ]

# True when `e` matches `(- 0 (bit-and acc 1))` or `(- 0 (bit-and 1 acc))`.
# local
def xa_air_rt_s_bit0_mask_p(e, acc):
    return (
        (
            (
                (
                    (
                        al_eq(head(nth(2, e)), sym("bit-and")) and
                        (
                            (al_eq(nth(1, nth(2, e)), acc) and al_equal(nth(2, nth(2, e)), 1)) or
                            (al_equal(nth(1, nth(2, e)), 1) and al_eq(nth(2, nth(2, e)), acc))
                        )
                    )
                    if al_truthy(xa_air_rt_s_form_p(nth(2, e), 3))
                    else None
                )
                if al_equal(nth(1, e), 0)
                else None
            )
            if al_eq(head(e), sym("-"))
            else None
        )
        if al_truthy(xa_air_rt_s_form_p(e, 3))
        else None
    )

# Matches `(bit-and C (- 0 (bit-and acc 1)))` (either operand order) for non-negative constant `C < 2^60`; returns `C` or `nil`.
# local
def xa_air_rt_s_lfsr_poly(e, acc):
    if (not (al_truthy(xa_air_rt_s_form_p(e, 3)) and al_eq(head(e), sym("bit-and")))):
        return None
    else:
        a = nth(1, e)
        b = nth(2, e)
        if (numberp(a) and
            (not f64p(a)) and
            (a >= 1) and
            (a <= 1152921504606846975) and
            al_truthy(xa_air_rt_s_bit0_mask_p(b, acc))):
            return a
        elif (numberp(b) and
            (not f64p(b)) and
            (b >= 1) and
            (b <= 1152921504606846975) and
            al_truthy(xa_air_rt_s_bit0_mask_p(a, acc))):
            return b
        else:
            return None

# Matches a 1-bit shift-xor LFSR/CRC step `(set! acc (bit-xor (shr acc 1) (bit-and C (- 0 (bit-and acc 1)))))`
# (either `bit-xor` operand order) where `acc != v` and `1 <= C < 2^60`; returns `(acc . C)` or `nil`.
# local
def xa_air_rt_s_match_lfsr(prefix, v):
    if ((prefix is None) or (not (tail(prefix) is None))):
        return None
    else:
        s = head(prefix)
        if (not (al_truthy(xa_air_rt_s_form_p(s, 3)) and
            al_eq(head(s), sym("set!")) and
            symbolp(nth(1, s)) and
            (not al_eq(nth(1, s), v)) and
            al_truthy(xa_air_rt_s_form_p(nth(2, s), 3)) and
            al_eq(head(nth(2, s)), sym("bit-xor")))):
            return None
        else:
            acc = nth(1, s)
            x = nth(2, s)
            a = nth(1, x)
            b = nth(2, x)
            sa = (
                (al_eq(head(a), sym("shr")) and (al_eq(nth(1, a), acc) and al_equal(nth(2, a), 1)))
                if al_truthy(xa_air_rt_s_form_p(a, 3))
                else None
            )
            sb = (
                (al_eq(head(b), sym("shr")) and (al_eq(nth(1, b), acc) and al_equal(nth(2, b), 1)))
                if al_truthy(xa_air_rt_s_form_p(b, 3))
                else None
            )
            poly = (xa_air_rt_s_lfsr_poly(b, acc) if al_truthy(sa) else (xa_air_rt_s_lfsr_poly(a, acc) if al_truthy(sb) else None))
            if (poly is None):
                return None
            else:
                return cons(acc, poly)

# Builds a single parallel GF(2) `n`-bit (`2 <= n <= 8`) linear-composed LFSR/CRC step followed by `(set! v endv)`.
# local
def xa_air_rt_s_lfsr_unroll(acc, c, ntrips: int, v, endv):
    terms = cons([sym("shr"), acc, ntrips], xa_air_rt_s_gf2_terms(acc, c, 0, ntrips, None))
    step = [sym("set!"), acc, xa_air_rt_s_xor_tree(terms)]
    return [step, [sym("set!"), v, endv]]

# Builds the `N`-iteration unrolled statement list for `v = lo, lo+step, ..., lo+(n-1)*step` followed by `(set! v end)`.
# local
def xa_air_rt_s_unroll_build(prefix, v, cur: int, step: int, rem: int, acc):
    if (rem <= 0):
        return xa_append_fast(reverse(acc), [[sym("set!"), v, cur]])
    else:
        return xa_air_rt_s_unroll_build(prefix, v, (cur + step), step, al_wrap((rem - 1)), xa_rev_prepend(xa_air_rt_s_subst_sym_stk(prefix, v, cur), acc))

# Fully unrolls a tiny constant-trip-count (2..8 iters) `(while (<|<= v HI) prefix... (set! v (+ v STEP)))`
# when `fs` proves `v == LO` on entry and `prefix` is small, `v`/`HI` are unmutated, and `prefix` is exit/call/MMIO-free.
# local
def xa_air_rt_s_try_unroll_const(x, env, fs, brk):
    c = nth(1, x)
    body = tail(tail(x))
    if (not (al_truthy(xa_air_rt_s_form_p(c, 3)) and
        (al_eq(head(c), sym("<")) or al_eq(head(c), sym("<="))) and
        symbolp(nth(1, c)) and
        al_eq(xa_air_rt_s_binding(nth(1, c), env), sym("i64")) and
        pairp(body) and
        pairp(tail(body)) and
        al_truthy(xa_air_rt_s_feasible_p(fs)))):
        return None
    else:
        v = nth(1, c)
        vn = symbol_to_string(v)
        z = xa_air_rt_s_zero()
        hi = (
            nth(2, c)
            if (numberp(nth(2, c)) and (not f64p(nth(2, c))))
            else xa_air_rt_s_const_form(nth(2, c), env)
        )
        hi_v = xa_air_rt_s_bound(fs, vn, z)
        lo_neg = xa_air_rt_s_bound(fs, z, vn)
        lo = (
            hi_v
            if ((not (hi_v is None)) and (not (lo_neg is None)) and al_num_eq(hi_v, (0 - lo_neg)))
            else None
        )
        sp = xa_air_rt_s_split_last(body, None)
        prefix = head(sp)
        last = tail(sp)
        step = (
            nth(2, nth(2, last))
            if (al_truthy(xa_air_rt_s_form_p(last, 3)) and
                al_eq(head(last), sym("set!")) and
                al_eq(nth(1, last), v) and
                al_truthy(xa_air_rt_s_form_p(nth(2, last), 3)) and
                al_eq(head(nth(2, last)), sym("+")) and
                al_eq(nth(1, nth(2, last)), v) and
                numberp(nth(2, nth(2, last))) and
                (not f64p(nth(2, nth(2, last)))))
            else None
        )
        if (not ((not (lo is None)) and
            (not (hi is None)) and
            (not (step is None)) and
            (step >= 1) and
            (step <= 4096))):
            return None
        else:
            inc_p = al_eq(head(c), sym("<="))
            lim = (hi if al_truthy(inc_p) else (hi - 1))
            ntrips = (0 if (lo > lim) else (al_div((lim - lo), step) + 1))
            endv = (lo + (ntrips * step))
            p_asgn = xa_air_rt_s_assigned(prefix, None)
            if ((ntrips >= 2) and
                (ntrips <= 8) and
                (endv <= 2147483647) and
                (endv >= -2147483648) and
                (not al_truthy(xa_air_rt_in_list_p(vn, p_asgn))) and
                (not al_truthy(xa_air_rt_s_mentions_p([nth(2, c)], xa_air_rt_s_assigned(body, None)))) and
                al_truthy(xa_air_rt_s_unroll_body_ok_p(prefix, v, 80))):
                lfsr = xa_air_rt_s_match_lfsr(prefix, v)
                unrolled = (
                    xa_air_rt_s_unroll_build(prefix, v, lo, step, ntrips, None)
                    if (lfsr is None)
                    else xa_air_rt_s_lfsr_unroll(head(lfsr), tail(lfsr), ntrips, v, endv)
                )
                r = xa_air_rt_s_stmts(unrolled, env, fs, brk, None, None)
                return [cons(sym("progn"), nth(0, r)), nth(1, r), nth(2, r), nth(3, r)]
            else:
                return None

# True when expression worklist `stk` strictly evaluates a checked slice access at index `iv` with span >= `min-w`
# (never descending into short-circuit/conditional `if`/`and`/`or` subexpressions).
# local
def xa_air_rt_s_expr_strict_hit_p(stk, iv, min_w, env):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rest = tail(stk)
        sp = xa_air_rt_s_read_span(e, env)
        if ((not (sp is None)) and al_eq(nth(1, sp), iv) and (nth(2, sp) >= min_w)):
            return True
        elif (not (sp is None)):
            return xa_air_rt_s_expr_strict_hit_p(cons(nth(1, sp), rest), iv, min_w, env)
        elif (pairp(e) and al_truthy(xa_air_proper_list_p(e))):
            op = head(e)
            n = xa_list_len(e)
            if (al_num_eq(n, 2) and al_truthy(xa_air_rt_s_unop_p(op))):
                return xa_air_rt_s_expr_strict_hit_p(cons(nth(1, e), rest), iv, min_w, env)
            elif (al_num_eq(n, 3) and (al_truthy(xa_air_rt_s_binop_p(op)) or al_truthy(xa_air_rt_s_shift_p(op)))):
                return xa_air_rt_s_expr_strict_hit_p(cons(nth(1, e), cons(nth(2, e), rest)), iv, min_w, env)
            else:
                return xa_air_rt_s_expr_strict_hit_p(rest, iv, min_w, env)
        else:
            return xa_air_rt_s_expr_strict_hit_p(rest, iv, min_w, env)

# True when expression worklist `wl` has <= `lim` nodes and uses ONLY the strict positive allowlist of pure
# side-effect-free Typed Alien-S operators (no calls, writes, MMIO, atomics, fences, or ISA intrinsics).
# local
def xa_air_rt_s_ro_small_p(wl, lim: int):
    if (lim < 0):
        return None
    elif (wl is None):
        return True
    elif (not pairp(head(wl))):
        return xa_air_rt_s_ro_small_p(tail(wl), al_wrap((lim - 1)))
    else:
        hd = head(head(wl))
        if (symbolp(hd) and
            al_truthy(xa_air_rt_in_list_p(
                hd,
                [
                    sym("+"),
                    sym("-"),
                    sym("*"),
                    sym("umulh"),
                    sym("mulh"),
                    sym("bit-and"),
                    sym("bit-or"),
                    sym("bit-xor"),
                    sym("shl"),
                    sym("shr"),
                    sym("sar"),
                    sym("ctz"),
                    sym("clz"),
                    sym("popcnt"),
                    sym("popcnt-swar"),
                    sym("bswap64"),
                    sym("neg"),
                    sym("bit-not"),
                    sym("="),
                    sym("!="),
                    sym("<"),
                    sym("<="),
                    sym(">"),
                    sym(">="),
                    sym("u<"),
                    sym("u<="),
                    sym("u>"),
                    sym("u>="),
                    sym("and"),
                    sym("or"),
                    sym("not"),
                    sym("if"),
                    sym("len"),
                    sym("at"),
                    sym("at-unchecked"),
                    sym("load-u16"),
                    sym("load-u32"),
                    sym("load-u64"),
                    sym("field-get"),
                    sym("sizeof"),
                    sym("offsetof")
                ]
            ))):
            return xa_air_rt_s_ro_small_p(xa_append_fast(tail(head(wl)), tail(wl)), al_wrap((lim - 1)))
        else:
            return None

# True when every `(name ty init)` binding in `bs` does not shadow `iv` and has a pure `init` within `lim` nodes.
# local
def xa_air_rt_s_ro_binds_p(bs, iv, lim: int):
    if (bs is None):
        return True
    elif (pairp(bs) and
        al_truthy(xa_air_rt_s_form_p(head(bs), 3)) and
        symbolp(head(head(bs))) and
        (not al_eq(head(head(bs)), iv)) and
        al_truthy(xa_air_rt_s_ro_small_p([nth(2, head(bs))], lim))):
        return xa_air_rt_s_ro_binds_p(tail(bs), iv, lim)
    else:
        return None

# Checks `let`/`let*` binding initializers strictly for a checked access at `iv` (`span >= min-w`), stopping
# immediately if any initializer is not strictly pure or shadows `iv`. Returns `'hit`, `'stop`, or `'cont`.
# local
def xa_air_rt_s_binds_strict_hit(bs, iv, min_w, env):
    if (not pairp(bs)):
        return sym("cont")
    elif (al_truthy(xa_air_rt_s_form_p(head(bs), 3)) and symbolp(head(head(bs)))):
        init = nth(2, head(bs))
        if (not al_truthy(xa_air_rt_s_ro_small_p([init], 64))):
            return sym("stop")
        elif al_truthy(xa_air_rt_s_expr_strict_hit_p([init], iv, min_w, env)):
            return sym("hit")
        elif al_eq(head(head(bs)), iv):
            return sym("stop")
        else:
            return xa_air_rt_s_binds_strict_hit(tail(bs), iv, min_w, env)
    else:
        return sym("stop")

# True when statement list `xs` unconditionally evaluates a checked slice access at `iv` (`span >= min-w`)
# before any observable side effect (writes, calls, MMIO, atomics, ISA), control-flow branch/exit, or `iv` mutation.
# local
def xa_air_rt_s_strict_access_p(xs, iv, min_w, env):
    if (not pairp(xs)):
        return None
    else:
        s = head(xs)
        if (not (pairp(s) and al_truthy(xa_air_proper_list_p(s)))):
            return None
        else:
            op = head(s)
            n = xa_list_len(s)
            if ((al_eq(op, sym("let")) or al_eq(op, sym("let*"))) and (n >= 3)):
                br = xa_air_rt_s_binds_strict_hit(nth(1, s), iv, min_w, env)
                if al_eq(br, sym("hit")):
                    return True
                elif al_eq(br, sym("stop")):
                    return None
                else:
                    return xa_air_rt_s_strict_access_p(tail(tail(s)), iv, min_w, env)
            elif (al_eq(op, sym("set!")) and al_num_eq(n, 3)):
                rhs = nth(2, s)
                if (not al_truthy(xa_air_rt_s_ro_small_p([rhs], 64))):
                    return None
                elif al_truthy(xa_air_rt_s_expr_strict_hit_p([rhs], iv, min_w, env)):
                    return True
                elif al_eq(nth(1, s), iv):
                    return None
                else:
                    return xa_air_rt_s_strict_access_p(tail(xs), iv, min_w, env)
            elif (al_eq(op, sym("if")) and (al_num_eq(n, 3) or al_num_eq(n, 4))):
                return (
                    xa_air_rt_s_expr_strict_hit_p([nth(1, s)], iv, min_w, env)
                    if al_truthy(xa_air_rt_s_ro_small_p([nth(1, s)], 64))
                    else None
                )
            elif (al_eq(op, sym("return")) and al_num_eq(n, 2)):
                return (
                    xa_air_rt_s_expr_strict_hit_p([nth(1, s)], iv, min_w, env)
                    if al_truthy(xa_air_rt_s_ro_small_p([nth(1, s)], 64))
                    else None
                )
            elif (al_truthy(xa_air_rt_in_list_p(op, [sym("put!"), sym("put-u16!"), sym("put-u32!"), sym("put-u64!")])) and
                al_num_eq(n, 4)):
                w = (1 if al_eq(op, sym("put!")) else (2 if al_eq(op, sym("put-u16!")) else (4 if al_eq(op, sym("put-u32!")) else 8)))
                return (
                    (
                        True
                        if (al_eq(nth(2, s), iv) and (w >= min_w))
                        else xa_air_rt_s_expr_strict_hit_p([nth(2, s), nth(3, s)], iv, min_w, env)
                    )
                    if al_truthy(xa_air_rt_s_ro_small_p([nth(2, s), nth(3, s)], 64))
                    else None
                )
            elif al_eq(op, sym("progn")):
                return xa_air_rt_s_strict_access_p(xa_append_fast(tail(s), tail(xs)), iv, min_w, env)
            else:
                return None

# Shared 2x stride-`2*k` bottom-tested loop builder; returns `(cons inv2 bot2)` when zero guards remain, else `nil`.
# local
def xa_air_rt_s_u2_build(i_sym, k, b_form, b_atom, brk_step, env2, fs, assigned, depth):
    k2 = al_wrap((k * 2))
    step1 = xa_air_rt_s_subst_sym_stk(brk_step, i_sym, [sym("+"), i_sym, k])
    u2_body = xa_append_fast(brk_step, xa_append_fast(step1, [[sym("set!"), i_sym, [sym("+"), i_sym, k2]]]))
    x_u2 = cons(sym("while"), cons([sym("<="), i_sym, [sym("-"), b_form, k2]], u2_body))
    fs_u2 = xa_air_rt_s_fact_add(fs, xa_air_rt_s_zero(), b_atom, (0 - k2))
    r_u2 = xa_air_rt_s_while_fix(x_u2, env2, xa_air_rt_s_elim_all(fs_u2, assigned), xa_air_rt_s_loop_cands(assigned, fs_u2, assigned, None), None, assigned)
    if (not al_num_eq(xa_air_rt_s_guard_count([head(r_u2)], 0), 0)):
        return None
    else:
        inv2 = string_to_symbol(("xa-s-inv2-" + str(depth) + "-0"))
        return cons(
            inv2,
            cons(
                sym("while"),
                cons(
                    [sym("=="), 1, 1],
                    append(tail(tail(head(r_u2))), [[sym("if"), [sym(">"), i_sym, inv2], [sym("break")]]])
                )
            )
        )

# True when statement `s` unconditionally exits via `return` or `break` (directly or as the tail of `let`/`let*`/`progn`).
# local
def xa_air_rt_s_exit_stmt_p(s):
    if (not (pairp(s) and al_truthy(xa_air_proper_list_p(s)))):
        return None
    elif (al_eq(head(s), sym("return")) or al_eq(head(s), sym("break"))):
        return True
    elif ((al_eq(head(s), sym("let")) or al_eq(head(s), sym("let*"))) and (xa_list_len(s) >= 3)):
        return xa_air_rt_s_exit_stmt_p(tail(xa_air_rt_s_split_last(tail(tail(s)), None)))
    elif (al_eq(head(s), sym("progn")) and pairp(tail(s))):
        return xa_air_rt_s_exit_stmt_p(tail(xa_air_rt_s_split_last(tail(s), None)))
    else:
        return None

# Rewrites a read-only single-statement early-exit scan `body` ending literally in `(set! i (+ i k))` (or `(+ k i)`)
# into `(cons direct-p rewritten-step)`, or `nil` when ineligible.
# local
def xa_air_rt_s_scan_to_break(body, i_sym, k):
    sp = xa_air_rt_s_split_last(body, None)
    prefix = head(sp)
    last = tail(sp)
    step_ok = (
        (
            (
                (
                    (
                        al_eq(head(nth(2, last)), sym("+")) and
                        (
                            (al_eq(nth(1, nth(2, last)), i_sym) and al_equal(nth(2, nth(2, last)), k)) or
                            (al_equal(nth(1, nth(2, last)), k) and al_eq(nth(2, nth(2, last)), i_sym))
                        )
                    )
                    if al_truthy(xa_air_rt_s_form_p(nth(2, last), 3))
                    else None
                )
                if al_eq(nth(1, last), i_sym)
                else None
            )
            if al_eq(head(last), sym("set!"))
            else None
        )
        if al_truthy(xa_air_rt_s_form_p(last, 3))
        else None
    )
    if ((not al_truthy(step_ok)) or (prefix is None) or (not (tail(prefix) is None))):
        return None
    else:
        s = head(prefix)
        if (al_truthy(xa_air_rt_s_form_p(s, 3)) and
            al_eq(head(s), sym("if")) and
            al_truthy(xa_air_rt_s_exit_stmt_p(nth(2, s))) and
            al_truthy(xa_air_rt_s_ro_small_p([nth(1, s)], 30))):
            lit_ret = (
                (xa_air_rt_s_i64_lit_p(nth(1, nth(2, s))) if al_eq(head(nth(2, s)), sym("return")) else None)
                if al_truthy(xa_air_rt_s_form_p(nth(2, s), 2))
                else None
            )
            return cons(lit_ret, [[sym("if"), nth(1, s), (nth(2, s) if al_truthy(lit_ret) else [sym("break")])]])
        elif (pairp(s) and
            (al_eq(head(s), sym("let*")) or al_eq(head(s), sym("let"))) and
            al_num_eq(xa_list_len(s), 3) and
            al_truthy(xa_air_rt_s_form_p(nth(2, s), 3)) and
            al_eq(head(nth(2, s)), sym("if")) and
            al_truthy(xa_air_rt_s_exit_stmt_p(nth(2, nth(2, s)))) and
            al_truthy(xa_air_rt_s_ro_binds_p(nth(1, s), i_sym, 30)) and
            al_truthy(xa_air_rt_s_ro_small_p([nth(1, nth(2, s))], 25))):
            return cons(None, [[head(s), nth(1, s), [sym("if"), nth(1, nth(2, s)), [sym("break")]]]])
        else:
            return None

# Builds a 2x-unrolled stride-`2*k` pre-loop before the 1x cleanup when `body` is a small read-only early-exit scan
# ending strictly in `(set! i (+ i k))` and `i` is the sole loop-mutated local, else `nil`.
# local
def xa_air_rt_s_try_unroll_2x(i_sym, k, b_form, b_exp, b_atom, body, env, env2, fs, assigned, depth, r1):
    sb = (
        xa_air_rt_s_scan_to_break(body, i_sym, k)
        if ((not (xa_sb_get("xa-s-fns", env) is None)) and
            al_equal(assigned, [symbol_to_string(i_sym)]) and
            pairp(body) and
            pairp(tail(body)))
        else None
    )
    if (sb is None):
        return None
    else:
        ub = xa_air_rt_s_u2_build(i_sym, k, b_form, b_atom, tail(sb), env2, fs, assigned, depth)
        if (ub is None):
            return None
        else:
            inv2 = head(ub)
            bot2 = tail(ub)
            k2 = al_wrap((k * 2))
            inv1 = string_to_symbol(("xa-s-inv-" + str(depth) + "-0"))
            wrap_e = [sym("+"), i_sym, k]
            r1_body = tail(tail(head(r1)))
            tail1 = (
                [sym("if"), [sym("<="), i_sym, inv1], cons(sym("progn"), r1_body)]
                if al_truthy(head(sb))
                else cons(sym("while"), cons([sym("<="), i_sym, inv1], r1_body))
            )
            u2_if = [sym("if"), [sym(">="), b_exp, k2], [sym("let"), [[inv2, sym("i64"), [sym("-"), inv1, k]]], bot2]]
            return [
                sym("if"),
                [sym(">="), b_exp, k],
                [
                    sym("let"),
                    [[inv1, sym("i64"), [sym("-"), b_exp, k]]],
                    u2_if,
                    tail1,
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), i_sym, inv1], [sym("<"), wrap_e, 0]],
                        [sym("trap"), sym("bounds")]
                    ]
                ]
            ]

# Theorem 1: zero-slow-loop lowering for `(while (<= (+ i K) bound) body...)` when `i == 0` on entry, exact step `K`,
# no `continue`, strict checked slice access of span >= `K` at `i`, and `fs + (K <= bound)` elides every guard.
# local
def xa_air_rt_s_try_zero_slow_add(x, env, env2, fs, assigned, depth, brk):
    c = nth(1, x)
    body = tail(tail(x))
    if (not ((not (xa_sb_get("xa-s-fns", env) is None)) and
        al_truthy(xa_air_rt_s_form_p(c, 3)) and
        al_eq(head(c), sym("<=")) and
        (not al_truthy(xa_air_rt_s_has_continue_p(body))))):
        return None
    else:
        m = xa_air_rt_s_match_add_cmp(c, env, assigned)
        if (m is None):
            return None
        else:
            i_sym = nth(0, m)
            k = nth(1, m)
            b_form = nth(2, m)
            b_atom = nth(3, m)
            i_nm = symbol_to_string(i_sym)
            z = xa_air_rt_s_zero()
            if (not (al_truthy(xa_air_rt_s_prove(fs, z, i_nm, 0)) and
                al_truthy(xa_air_rt_s_prove(fs, i_nm, z, 0)) and
                al_truthy(xa_air_rt_s_step_walk(body, i_sym, k, None)) and
                al_truthy(xa_air_rt_s_strict_access_p(body, i_sym, k, env)))):
                return None
            else:
                fs_f = xa_air_rt_s_fact_add(fs, z, b_atom, (0 - k))
                x_inv = cons(sym("while"), cons([sym("<="), i_sym, [sym("-"), b_form, k]], body))
                cands = xa_air_rt_s_loop_cands(assigned, fs_f, assigned, None)
                base = xa_air_rt_s_elim_all(fs_f, assigned)
                r2 = xa_air_rt_s_while_fix(x_inv, env2, base, cands, brk, assigned)
                if (not al_num_eq(xa_air_rt_s_guard_count([head(r2)], 0), 0)):
                    return None
                else:
                    b_exp = xa_air_rt_s_expr(b_form, sym("i64"), env, fs)
                    u2 = xa_air_rt_s_try_unroll_2x(i_sym, k, b_form, b_exp, b_atom, body, env, env2, fs, assigned, depth, r2)
                    if (not (u2 is None)):
                        return [u2, xa_air_rt_s_join(fs, nth(1, r2)), None, brk]
                    else:
                        inv_sym = string_to_symbol(("xa-s-inv-" + str(depth) + "-0"))
                        wrap_e = [sym("+"), i_sym, k]
                        exit_chk = [
                            sym("if"),
                            [sym(">"), i_sym, inv_sym],
                            [sym("progn"), [sym("if"), [sym("<"), wrap_e, 0], [sym("trap"), sym("bounds")]], [sym("break")]]
                        ]
                        bot_loop = cons(sym("while"), cons([sym("=="), 1, 1], append(tail(tail(head(r2))), [exit_chk])))
                        stmt = [
                            sym("if"),
                            [sym(">="), b_exp, k],
                            [sym("let"), [[inv_sym, sym("i64"), [sym("-"), b_exp, k]]], bot_loop]
                        ]
                        return [stmt, xa_air_rt_s_join(fs, nth(1, r2)), None, brk]

# Theorem 2: zero-slow-loop lowering for `(while (<|<= i bound) body...)` with single monotonic IV `i` not proven `>= 0`
# on entry, no `continue`, strict checked slice access at `i`, and `fs + (0 <= i)` eliding every guard in `body`.
# Emits `(if (<|<= i bound) (progn (if (< i 0) (trap bounds)) (while 1 fast-body (if (not-op i bound) (break)))))`.
# local
def xa_air_rt_s_try_zero_slow_iv(x, env, fs, ivs, r2, depth, assigned, brk):
    c = nth(1, x)
    body = tail(tail(x))
    if (not ((not (xa_sb_get("xa-s-fns", env) is None)) and
        pairp(ivs) and
        (tail(ivs) is None) and
        al_truthy(xa_air_rt_s_form_p(c, 3)) and
        (al_eq(head(c), sym("<")) or al_eq(head(c), sym("<="))) and
        al_eq(nth(1, c), head(ivs)) and
        (not al_truthy(xa_air_rt_s_has_continue_p(body))) and
        al_truthy(xa_air_rt_s_strict_access_p(body, head(ivs), 1, env)))):
        return None
    else:
        i_sym = head(ivs)
        b_exp = xa_air_rt_s_expr(nth(2, c), sym("i64"), env, fs)
        c_exp = [head(c), i_sym, b_exp]
        neg_c = [(sym(">=") if al_eq(head(c), sym("<")) else sym(">")), i_sym, b_exp]
        bot_loop = cons(
            sym("while"),
            cons([sym("=="), 1, 1], append(tail(tail(head(r2))), [[sym("if"), neg_c, [sym("break")]]]))
        )
        stmt = [
            sym("if"),
            c_exp,
            [sym("progn"), [sym("if"), [sym("<"), i_sym, 0], [sym("trap"), sym("bounds")]], bot_loop]
        ]
        return [stmt, xa_air_rt_s_join(xa_air_rt_s_cond_facts(c, None, env, fs), nth(1, r2)), None, brk]

# Tries one versioning fact set `fs-cand` for loop `x`; returns `(list r-cand guard-count)`.
# local
def xa_air_rt_s_try_ver(x, env2, fs_cand, assigned, brk):
    rc = xa_air_rt_s_while_fix(x, env2, xa_air_rt_s_elim_all(fs_cand, assigned), xa_air_rt_s_loop_cands(assigned, fs_cand, assigned, None), brk, assigned)
    return [rc, xa_air_rt_s_guard_count([head(rc)], 0)]

# Selects and emits the cleanest versioned loop (preferring zero-slow-loop, IV-only, lens-only, then combined) or `r1`.
# local
def xa_air_rt_s_while_version(x, env, env2, fs, assigned, depth, brk, r1, g1, lens, ivs):
    zs_add = xa_air_rt_s_try_zero_slow_add(x, env, env2, fs, assigned, depth, brk)
    if (not (zs_add is None)):
        return zs_add
    else:
        try_iv = (
            None
            if (ivs is None)
            else xa_air_rt_s_try_ver(x, env2, xa_air_rt_s_nonneg_ivs(ivs, fs), assigned, brk)
        )
        g_iv = (g1 if (try_iv is None) else nth(1, try_iv))
        zs_iv = (
            xa_air_rt_s_try_zero_slow_iv(x, env, fs, ivs, nth(0, try_iv), depth, assigned, brk)
            if ((not (try_iv is None)) and al_num_eq(g_iv, 0))
            else None
        )
        if (not (zs_iv is None)):
            return zs_iv
        else:
            try_ln = (
                None
                if (al_num_eq(g_iv, 0) or (lens is None))
                else xa_air_rt_s_try_ver(x, env2, xa_air_rt_s_nonneg_lens(lens, fs), assigned, brk)
            )
            g_ln = (g1 if (try_ln is None) else nth(1, try_ln))
            try_b = (
                None
                if (al_num_eq(g_iv, 0) or al_num_eq(g_ln, 0) or (ivs is None) or (lens is None))
                else xa_air_rt_s_try_ver(x, env2, xa_air_rt_s_nonneg_ivs(ivs, xa_air_rt_s_nonneg_lens(lens, fs)), assigned, brk)
            )
            g_b = (g1 if (try_b is None) else nth(1, try_b))
            if ((not (try_iv is None)) and (g_iv < g1) and (g_iv <= g_ln) and (g_iv <= g_b)):
                r2 = nth(0, try_iv)
                return [
                    [
                        sym("if"),
                        xa_air_rt_s_ivs_test(ivs),
                        xa_air_rt_s_hoist_while(head(r1), assigned, depth),
                        xa_air_rt_s_hoist_while(head(r2), assigned, depth)
                    ],
                    xa_air_rt_s_join(nth(1, r2), nth(1, r1)),
                    None,
                    brk
                ]
            elif ((not (try_ln is None)) and (g_ln < g1) and (g_ln <= g_b)):
                r2 = nth(0, try_ln)
                return [
                    xa_air_rt_s_emit_versioned(lens, head(r1), head(r2), fs, depth, assigned),
                    xa_air_rt_s_join(nth(1, r2), nth(1, r1)),
                    None,
                    brk
                ]
            elif ((not (try_b is None)) and (g_b < g1)):
                r2 = nth(0, try_b)
                return [
                    [
                        sym("if"),
                        [sym("or"), xa_air_rt_s_lens_test(lens), xa_air_rt_s_ivs_test(ivs)],
                        xa_air_rt_s_hoist_while(head(r1), assigned, depth),
                        xa_air_rt_s_hoist_while(head(r2), assigned, depth)
                    ],
                    xa_air_rt_s_join(nth(1, r2), nth(1, r1)),
                    None,
                    brk
                ]
            else:
                return [
                    xa_air_rt_s_hoist_and_invert(head(r1), nth(1, x), env, fs, assigned, depth),
                    nth(1, r1),
                    nth(2, r1),
                    nth(3, r1)
                ]

# 2x-unrolls an already-proven zero-guard counted stride-8 scan `(while (<|<= i bound) ... (set! i (+ i 8)))`
# on module leaves using `inv2 = bound - 16` (`bound >= 16`, so `i + 16 <= bound` never wraps even at `INT64_MAX`).
# local
def xa_air_rt_s_try_unroll_2x_g0(x, env, env2, fs, assigned, depth, r1):
    c = nth(1, x)
    body = tail(tail(x))
    sb = (
        xa_air_rt_s_scan_to_break(body, nth(1, c), 8)
        if ((not (xa_sb_get("xa-s-fns", env) is None)) and
            (xa_sb_get("xa-s-nover", env) is None) and
            al_truthy(xa_air_rt_s_form_p(c, 3)) and
            (al_eq(head(c), sym("<")) or al_eq(head(c), sym("<="))) and
            symbolp(nth(1, c)) and
            symbolp(nth(2, c)) and
            al_equal(assigned, [symbol_to_string(nth(1, c))]) and
            (not al_truthy(xa_air_rt_in_list_p(symbol_to_string(nth(2, c)), assigned))) and
            al_eq(xa_air_rt_s_binding(nth(1, c), env), sym("i64")) and
            al_eq(xa_air_rt_s_binding(nth(2, c), env), sym("i64")) and
            al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), symbol_to_string(nth(1, c)), 0)) and
            (not al_truthy(xa_air_rt_s_has_continue_p(body))) and
            pairp(body) and
            pairp(tail(body)) and
            al_truthy(xa_air_rt_s_step_walk(body, nth(1, c), 8, None)))
        else None
    )
    if (sb is None):
        return None
    else:
        i_sym = nth(1, c)
        b_sym = nth(2, c)
        ub = xa_air_rt_s_u2_build(i_sym, 8, b_sym, symbol_to_string(b_sym), tail(sb), env2, fs, assigned, depth)
        if (ub is None):
            return None
        else:
            return [
                sym("progn"),
                [
                    sym("if"),
                    [sym(">="), b_sym, 16],
                    [
                        sym("let"),
                        [[head(ub), sym("i64"), [sym("-"), b_sym, 16]]],
                        [sym("if"), [sym("<="), i_sym, head(ub)], tail(ub)]
                    ]
                ],
                xa_air_rt_s_hoist_while(head(r1), assigned, depth)
            ]

# Expands a while loop, unrolling tiny constant-trip loops or hoisting invariant test terms and versioning lengths/IVs.
def xa_air_rt_s_while(x, env, fs, brk):
    ur = xa_air_rt_s_try_unroll_const(x, env, fs, brk)
    if (not (ur is None)):
        return ur
    else:
        assigned = xa_air_rt_s_assigned(tail(tail(x)), None)
        d0 = xa_sb_get_val("xa-s-depth", env)
        depth = (0 if (d0 is None) else d0)
        env2 = xa_sb_put("xa-s-depth", al_wrap((depth + 1)), xa_sb_put("xa-s-nover", True, env))
        r1 = xa_air_rt_s_while_fix(x, env2, xa_air_rt_s_elim_all(fs, assigned), xa_air_rt_s_loop_cands(assigned, fs, assigned, None), brk, assigned)
        g1 = xa_air_rt_s_guard_count([head(r1)], 0)
        u2g0 = (
            xa_air_rt_s_try_unroll_2x_g0(x, env, env2, fs, assigned, depth, r1)
            if al_num_eq(g1, 0)
            else None
        )
        if (not (u2g0 is None)):
            return [u2g0, nth(1, r1), nth(2, r1), nth(3, r1)]
        else:
            can_ver = (al_bool((g1 > 0)) and al_bool((xa_sb_get("xa-s-nover", env) is None)))
            lens0 = (
                xa_air_rt_s_loop_lens(xa_air_rt_s_syms([x], None), env, fs, None)
                if al_truthy(can_ver)
                else None
            )
            lens = (None if (lens0 is None) else xa_air_rt_s_add_cond_bound(nth(1, x), env, fs, assigned, lens0))
            ivs = (xa_air_rt_s_mono_ivs(assigned, tail(tail(x)), env, fs, None) if al_truthy(can_ver) else None)
            if ((lens is None) and (ivs is None)):
                return [
                    xa_air_rt_s_hoist_and_invert(head(r1), nth(1, x), env, fs, assigned, depth),
                    nth(1, r1),
                    nth(2, r1),
                    nth(3, r1)
                ]
            else:
                return xa_air_rt_s_while_version(x, env, env2, fs, assigned, depth, brk, r1, g1, lens, ivs)

# Looks up a declared struct-layout descriptor `(size align field-map)` in env or fails with an error.
def xa_air_rt_s_lookup_struct(sname, env):
    nm = xa_air_rt_s_name(sname)
    stbl = xa_sb_get_val("xa-s-structs", env)
    e = (None if (stbl is None) else xa_sb_get(nm, stbl))
    if (e is None):
        raise RuntimeError(("Alien-S: unknown struct-layout " + nm))
    else:
        return tail(e)

# Looks up a field descriptor `(offset width)` inside a declared struct-layout or fails with an error.
def xa_air_rt_s_lookup_field(sname, fname, env):
    sd = xa_air_rt_s_lookup_struct(sname, env)
    fnm = xa_air_rt_s_name(fname)
    fe = xa_sb_get(fnm, nth(2, sd))
    if (fe is None):
        raise RuntimeError(("Alien-S: unknown field " + fnm + " in struct-layout " + xa_air_rt_s_name(sname)))
    else:
        return tail(fe)

# Returns the byte width of a supported struct-layout field type (`u8`/`u16`/`u32`/`u64`/`i64`) or errors.
def xa_air_rt_s_field_width(ty):
    if al_eq(ty, sym("u8")):
        return 1
    elif al_eq(ty, sym("u16")):
        return 2
    elif al_eq(ty, sym("u32")):
        return 4
    elif (al_eq(ty, sym("u64")) or al_eq(ty, sym("i64"))):
        return 8
    else:
        raise RuntimeError("Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")

# Rounds non-negative byte offset up to the next multiple of power-of-two alignment `align`.
def xa_air_rt_s_align_up(off, align):
    rem = (off % align)
    if al_num_eq(rem, 0):
        return off
    else:
        return (off + (align - rem))

# Parses struct-layout fields into `(total-size max-align field-map)`, enforcing natural or packed alignment.
def xa_air_rt_s_parse_fields(fs, packed_p, off, maxa, fmap):
    if (fs is None):
        tot = (off if al_truthy(packed_p) else xa_air_rt_s_align_up(off, maxa))
        if (tot > 65536):
            raise RuntimeError("Alien-S: struct-layout exceeds 65536-byte limit")
        else:
            return [tot, maxa, fmap]
    else:
        f = head(fs)
        ok = (
            True
            if al_truthy(xa_air_rt_s_form_p(f, 2))
            else raise_err("Alien-S: expected (field type) in struct-layout")
        )
        fnm = xa_air_rt_s_name(head(f))
        dup = (
            True
            if (xa_sb_get(fnm, fmap) is None)
            else raise_err(("Alien-S: duplicate struct field " + fnm))
        )
        w = xa_air_rt_s_field_width(nth(1, f))
        fa = (1 if al_truthy(packed_p) else w)
        aoff = xa_air_rt_s_align_up(off, fa)
        nmaxa = (fa if (fa > maxa) else maxa)
        return xa_air_rt_s_parse_fields(tail(fs), packed_p, (aoff + w), nmaxa, xa_sb_put(fnm, [aoff, w], fmap))

# Parses one `(struct-layout [:packed] Name (field ty) ...)` form and inserts it into `stbl`.
def xa_air_rt_s_parse_struct(form, stbl):
    rest = tail(form)
    packed_p = (pairp(rest) and (symbolp(head(rest)) and al_equal(symbol_to_string(head(rest)), ":packed")))
    after = (tail(rest) if al_truthy(packed_p) else rest)
    if (not (pairp(after) and pairp(tail(after)))):
        raise RuntimeError("Alien-S: expected (struct-layout [:packed] Name (field ty) ...)")
    else:
        snm = xa_air_rt_s_name(head(after))
        dup = (
            True
            if (xa_sb_get(snm, stbl) is None)
            else raise_err(("Alien-S: duplicate struct-layout " + snm))
        )
        desc = xa_air_rt_s_parse_fields(tail(after), packed_p, 0, 1, {})
        return xa_sb_put(snm, desc, stbl)

# Returns true if `s` starts with prefix `pfx`.
def xa_air_rt_s_pfx_p(s, pfx):
    n = al_len(pfx)
    return (al_bool((al_len(s) >= n)) and al_equal(al_sub(s, 0, n), pfx))

# Validates a module-level typed Alien-S leaf name, rejecting reserved runtime and assembler namespaces.
def xa_air_rt_s_mod_fn_name(x):
    nm = xa_air_rt_s_name(x)
    if (al_truthy(xa_air_rt_s_pfx_p(nm, "rt_")) or
        al_truthy(xa_air_rt_s_pfx_p(nm, "_")) or
        al_truthy(xa_air_rt_s_pfx_p(nm, "xa_")) or
        al_truthy(xa_air_rt_s_pfx_p(nm, "m4b_")) or
        al_truthy(xa_air_rt_s_pfx_p(nm, "acr_")) or
        al_truthy(xa_air_rt_s_pfx_p(nm, "xfn_")) or
        al_truthy(xa_air_rt_s_pfx_p(nm, "alien_")) or
        al_equal(nm, "main")):
        raise RuntimeError(("Alien-S: reserved leaf name " + nm))
    else:
        return nm

# Extracts parameter kinds (`i64`, `slice-ro`, `slice-mut`) and flattened ABI word count for a leaf signature.
def xa_air_rt_s_param_kinds(ps, kinds_rev, nwords):
    if (ps is None):
        if (nwords > 6):
            raise RuntimeError("Alien-S: leaf exceeds 6 flattened ABI parameter words")
        else:
            return reverse(kinds_rev)
    else:
        p = head(ps)
        ok = (
            True
            if al_truthy(xa_air_rt_s_form_p(p, 2))
            else raise_err("Alien-S: expected (name type) parameter")
        )
        ty = nth(1, p)
        if al_eq(ty, sym("i64")):
            return xa_air_rt_s_param_kinds(tail(ps), cons(sym("i64"), kinds_rev), al_wrap((nwords + 1)))
        elif al_equal(ty, [sym("slice"), sym("u8")]):
            return xa_air_rt_s_param_kinds(tail(ps), cons(sym("slice-ro"), kinds_rev), al_wrap((nwords + 2)))
        elif al_equal(ty, [sym("slice"), sym("u8"), sym("mut")]):
            return xa_air_rt_s_param_kinds(tail(ps), cons(sym("slice-mut"), kinds_rev), al_wrap((nwords + 2)))
        else:
            raise RuntimeError("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")

# Typechecks and lowers arguments for `(call-leaf callee arg...)`, checking slice mutability and double-mut lint.
def xa_air_rt_s_call_args(args, kinds, env, fs, seen_sl, acc):
    if ((args is None) and (kinds is None)):
        return reverse(acc)
    elif ((args is None) or (kinds is None)):
        raise RuntimeError("Alien-S: call-leaf argument count mismatch")
    else:
        a = head(args)
        k = head(kinds)
        if al_eq(k, sym("i64")):
            return xa_air_rt_s_call_args(tail(args), tail(kinds), env, fs, seen_sl, cons(xa_air_rt_s_expr(a, sym("i64"), env, fs), acc))
        elif (al_eq(k, sym("slice-ro")) or al_eq(k, sym("slice-mut"))):
            sl = (xa_air_rt_s_mut_slice(a, env) if al_eq(k, sym("slice-mut")) else xa_air_rt_s_slice(a, env))
            snm = xa_air_rt_s_name(a)
            prev = xa_sb_get(snm, seen_sl)
            is_mut = al_eq(k, sym("slice-mut"))
            alias_ok = (
                raise_err(("Alien-S: call-leaf passes same slice twice with mutable access: " + snm))
                if ((not (prev is None)) and (al_truthy(is_mut) or al_truthy(tail(prev))))
                else True
            )
            seen1 = xa_sb_put(
                snm,
                (is_mut if al_truthy(is_mut) else (tail(prev) if (not (prev is None)) else None)),
                seen_sl
            )
            return xa_air_rt_s_call_args(tail(args), tail(kinds), env, fs, seen1, cons(nth(1, sl), cons(nth(3, sl), acc)))
        else:
            raise RuntimeError("Alien-S: internal invalid call-leaf parameter kind")

# Parses optional `(attrs isr)` immediately after `-> i64` on a Typed Alien-S `def`, returning `(isr-p . body-stmts)`.
def xa_air_rt_s_parse_def_attrs(tail_2):
    if (pairp(tail_2) and
        pairp(head(tail_2)) and
        al_truthy(xa_air_proper_list_p(head(tail_2))) and
        al_eq(head(head(tail_2)), sym("attrs"))):
        as_ = tail(head(tail_2))
        body = tail(tail_2)
        _body = (True if pairp(body) else raise_err("Alien-S: missing body statements after (attrs ...)"))
        return cons(xa_air_rt_s_check_def_attrs(as_, None), body)
    else:
        return cons(None, tail_2)

# Validates Typed Alien-S leaf attributes (currently only `isr`) and returns true when `isr` is present.
def xa_air_rt_s_check_def_attrs(as_, isr_p):
    if (as_ is None):
        return isr_p
    else:
        a = head(as_)
        if al_eq(a, sym("isr")):
            return xa_air_rt_s_check_def_attrs(tail(as_), True)
        else:
            raise RuntimeError(("Alien-S: unsupported leaf attribute " + format_sexp(a)))

# Selects a sync-bearing call only when the checked module graph marks the callee as doing I/O.
# Enforces that `(attrs isr)` leaves may only call other `(attrs isr)` leaves.
def xa_air_rt_s_expand_call_leaf(callee, args, env, fs):
    cnm = xa_air_rt_s_name(callee)
    ftbl = xa_sb_get_val("xa-s-fns", env)
    e = (None if (ftbl is None) else xa_sb_get(cnm, ftbl))
    if (e is None):
        raise RuntimeError(("Alien-S: unknown call-leaf callee " + cnm))
    else:
        info = tail(e)
        callee_isr = head(info)
        kinds = tail(info)
        _isr = (
            raise_err(("Alien-S: ISR leaf cannot call non-ISR leaf " + cnm))
            if (al_truthy(xa_sb_get_val("xa-s-isr", env)) and (not al_truthy(callee_isr)))
            else True
        )
        syncs = xa_sb_get_val("xa-s-syncs", env)
        op = (
            sym("xa-s-call-leaf-sync")
            if al_eq(xa_sb_get_val(cnm, syncs), sym("sync"))
            else sym("xa-s-call-leaf")
        )
        return cons(op, cons(cnm, xa_air_rt_s_call_args(args, kinds, env, fs, {}, None)))

# Identifies the Typed Alien-S operations that introduce hardware I/O, ISA, or atomic synchronization.
def xa_air_rt_s_io_op_p(op):
    return (
        True
        if al_eq(op, sym("fence-acq"))
        else (
            True
            if al_eq(op, sym("fence-rel"))
            else (
                True
                if al_eq(op, sym("fence-seq"))
                else (
                    True
                    if al_eq(op, sym("mmio-load-u8"))
                    else (
                        True
                        if al_eq(op, sym("mmio-load-u16"))
                        else (
                            True
                            if al_eq(op, sym("mmio-load-u32"))
                            else (
                                True
                                if al_eq(op, sym("mmio-load-u64"))
                                else (
                                    True
                                    if al_eq(op, sym("mmio-put-u8!"))
                                    else (
                                        True
                                        if al_eq(op, sym("mmio-put-u16!"))
                                        else (
                                            True
                                            if al_eq(op, sym("mmio-put-u32!"))
                                            else (
                                                True
                                                if al_eq(op, sym("mmio-put-u64!"))
                                                else (
                                                    True
                                                    if al_eq(op, sym("atomic-load-acq-u64"))
                                                    else (
                                                        True
                                                        if al_eq(op, sym("atomic-store-rel-u64!"))
                                                        else (
                                                            True
                                                            if al_eq(op, sym("atomic-cas-u64!"))
                                                            else (
                                                                True
                                                                if al_eq(op, sym("atomic-xadd-u64!"))
                                                                else al_or(
                                                                    xa_air_rt_s_isa_expr_p(op),
                                                                    lambda: al_or(xa_air_rt_s_isa_stmt_p(op), lambda: xa_air_rt_s_isa_mv_p(op))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Pushes let initializers, not bindings themselves: a variable name is not an operator.
def xa_air_rt_s_push_inits(bindings, stk):
    if (not pairp(bindings)):
        return stk
    else:
        b = head(bindings)
        return xa_air_rt_s_push_inits(tail(bindings), (
            cons(nth(2, b), stk)
            if (pairp(b) and al_truthy(xa_air_proper_list_p(b)) and al_num_eq(xa_list_len(b), 3))
            else stk
        ))

# Collects dependencies as (distinct-callees . direct-sync) from expression and statement nodes.
def xa_air_rt_s_collect_deps(stk, callees, sync):
    if (stk is None):
        return cons(callees, sync)
    else:
        x = head(stk)
        rest = tail(stk)
        if (not (pairp(x) and al_truthy(xa_air_proper_list_p(x)))):
            return xa_air_rt_s_collect_deps(rest, callees, sync)
        else:
            op = head(x)
            args = tail(x)
            if ((al_eq(op, sym("let")) or al_eq(op, sym("let*"))) and pairp(args)):
                return xa_air_rt_s_collect_deps(xa_air_rt_s_push_inits(head(args), xa_append_fast(tail(args), rest)), callees, sync)
            elif (al_eq(op, sym("let-mv")) and pairp(args) and pairp(tail(args))):
                return xa_air_rt_s_collect_deps(xa_append_fast(tail(args), rest), callees, sync)
            elif (al_eq(op, sym("call-leaf")) and pairp(args) and symbolp(head(args))):
                nm = symbol_to_string(head(args))
                cs = (callees if al_truthy(xa_air_rt_in_list_p(nm, callees)) else cons(nm, callees))
                return xa_air_rt_s_collect_deps(xa_append_fast(tail(args), rest), cs, sync)
            else:
                tail_2 = xa_append_fast(args, rest)
                todo = (cons(op, tail_2) if pairp(op) else tail_2)
                return xa_air_rt_s_collect_deps(todo, callees, (sync if al_truthy(sync) else xa_air_rt_s_io_op_p(op)))

# Queries already-completed callees in dependency order to propagate synchronization transitively.
def xa_air_rt_s_sync_callee_p(callees, state):
    if (callees is None):
        return None
    elif al_eq(xa_sb_get_val(head(callees), state), sym("sync")):
        return True
    else:
        return xa_air_rt_s_sync_callee_p(tail(callees), state)

# Checks the leaf graph for cycles and finalizes each callee's synchronization effect before its callers.
def xa_air_rt_s_dag_dfs(stk, edges, state):
    if (stk is None):
        return state
    else:
        top = head(stk)
        kind = head(top)
        nm = tail(top)
        mark = xa_sb_get_val(nm, state)
        if al_eq(kind, sym("done")):
            dep = xa_sb_get_val(nm, edges)
            sync = (al_or(tail(dep), lambda: xa_air_rt_s_sync_callee_p(head(dep), state)) if pairp(dep) else None)
            return xa_air_rt_s_dag_dfs(tail(stk), edges, xa_sb_put(nm, (sym("sync") if al_truthy(sync) else sym("nosync")), state))
        elif al_eq(mark, sym("gray")):
            raise RuntimeError(("Alien-S: recursive call-leaf cycle involving " + nm))
        elif (not (mark is None)):
            return xa_air_rt_s_dag_dfs(tail(stk), edges, state)
        else:
            dep = xa_sb_get_val(nm, edges)
            return xa_air_rt_s_dag_dfs(xa_air_rt_s_push_visits((head(dep) if pairp(dep) else None), cons(cons(sym("done"), nm), tail(stk))), edges, xa_sb_put(nm, sym("gray"), state))

# Pushes `(visit . callee)` entries onto the DFS worklist.
def xa_air_rt_s_push_visits(cs, stk):
    if (cs is None):
        return stk
    else:
        return xa_air_rt_s_push_visits(tail(cs), cons(cons(sym("visit"), head(cs)), stk))

# Checks every leaf and returns the finalized name-to-sync-mark map.
def xa_air_rt_s_check_dag(names, edges, state):
    if (names is None):
        return state
    else:
        return xa_air_rt_s_check_dag(tail(names), edges, xa_air_rt_s_dag_dfs([cons(sym("visit"), head(names))], edges, state))

# Scans a typed Alien-S module's forms into `(structs fns edges def-forms def-names)`.
def xa_air_rt_s_scan_mod(forms, stbl, ftbl, edges, defs, names):
    if (forms is None):
        return [stbl, ftbl, edges, reverse(defs), reverse(names)]
    else:
        f = head(forms)
        if (not (pairp(f) and al_truthy(xa_air_proper_list_p(f)))):
            raise RuntimeError("Alien-S: expected (struct-layout ...) or (def ...) in module")
        elif al_eq(head(f), sym("struct-layout")):
            return xa_air_rt_s_scan_mod(tail(forms), xa_air_rt_s_parse_struct(f, stbl), ftbl, edges, defs, names)
        elif (al_eq(head(f), sym("def")) and
            (xa_list_len(f) >= 6) and
            al_truthy(xa_air_proper_list_p(nth(2, f))) and
            al_eq(nth(3, f), sym("->")) and
            al_eq(nth(4, f), sym("i64"))):
            nm = xa_air_rt_s_mod_fn_name(nth(1, f))
            dup = (True if (xa_sb_get(nm, ftbl) is None) else raise_err(("Alien-S: duplicate leaf def " + nm)))
            kinds = xa_air_rt_s_param_kinds(nth(2, f), None, 0)
            ap = xa_air_rt_s_parse_def_attrs(tail(tail(tail(tail(tail(f))))))
            isr_p = head(ap)
            src = tail(ap)
            dep = xa_air_rt_s_collect_deps(src, None, None)
            return xa_air_rt_s_scan_mod(tail(forms), stbl, xa_sb_put(nm, cons(isr_p, kinds), ftbl), xa_sb_put(nm, dep, edges), cons(f, defs), cons(nm, names))
        else:
            raise RuntimeError("Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...) in module")

# Expands a typed Alien-S leaf with explicit struct-layout and sibling-leaf tables into a noguard routine form.
def xa_air_rt_s_expand_in(form, stbl, ftbl, syncs):
    if (not (pairp(form) and
        al_truthy(xa_air_proper_list_p(form)) and
        (xa_list_len(form) >= 6) and
        al_eq(head(form), sym("def")) and
        al_truthy(xa_air_proper_list_p(nth(2, form))) and
        al_eq(nth(3, form), sym("->")) and
        al_eq(nth(4, form), sym("i64")))):
        raise RuntimeError("Alien-S: expected (def name (params...) -> i64 statements...)")
    else:
        name = xa_air_rt_s_name(nth(1, form))
        p = xa_air_rt_s_params(nth(2, form), {}, None, None)
        ap = xa_air_rt_s_parse_def_attrs(tail(tail(tail(tail(tail(form))))))
        isr_p = head(ap)
        src = tail(ap)
        env0 = xa_sb_put(
            "xa-s-rel",
            xa_air_rt_s_relevant(src, xa_air_rt_s_slice_syms(nth(2, form), None)),
            nth(0, p)
        )
        env1 = (env0 if (stbl is None) else xa_sb_put("xa-s-structs", stbl, env0))
        env2 = (env1 if (ftbl is None) else xa_sb_put("xa-s-syncs", syncs, xa_sb_put("xa-s-fns", ftbl, env1)))
        env = (xa_sb_put("xa-s-isr", True, env2) if al_truthy(isr_p) else env2)
        body = nth(0, xa_air_rt_s_stmts(src, env, None, sym("none"), None, None))
        ptrs = nth(2, p)
        stmts = (body if (ptrs is None) else [cons(sym("let"), cons(ptrs, body))])
        rattrs = ([sym("attrs"), sym("noguard"), sym("no-tc"), sym("isr")] if al_truthy(isr_p) else ([sym("attrs"), sym("noguard")] if (ftbl is None) else [sym("attrs"), sym("noguard"), sym("no-tc")]))
        return append([sym("routine"), name, nth(1, p), sym("->"), [sym("i64")], rattrs], stmts)

# Expands a single standalone typed Alien-S leaf `(def name (params...) -> i64 stmts...)` into a noguard routine form.
def xa_air_rt_s_expand(form):
    return xa_air_rt_s_expand_in(form, None, None, None)

# Expands all def forms in a scanned module into routine ASTs in declaration order.
def xa_air_rt_s_expand_defs(defs, stbl, ftbl, syncs, acc):
    if (defs is None):
        return reverse(acc)
    else:
        return xa_air_rt_s_expand_defs(tail(defs), stbl, ftbl, syncs, cons(xa_air_rt_s_expand_in(head(defs), stbl, ftbl, syncs), acc))

# Expands a typed Alien-S module containing `(struct-layout ...)` and `(def ...)` leaves into noguard routines.
def xa_air_rt_s_expand_mod(forms):
    sc = xa_air_rt_s_scan_mod(forms, {}, {}, {}, None, None)
    stbl = nth(0, sc)
    ftbl = nth(1, sc)
    edges = nth(2, sc)
    defs = nth(3, sc)
    names = nth(4, sc)
    syncs = xa_air_rt_s_check_dag(names, edges, {})
    return xa_air_rt_s_expand_defs(defs, stbl, ftbl, syncs, None)

# Returns `(e . K)` (`0 <= K <= 2147483647`) matching signed upper-bound on `i64` local `e` (`hi-p` = `t`: `>`/`>=`; `nil`: `<=`/`<`).
# local
def xa_air_rt_s_urange_k(c, env, hi_p):
    if (not al_truthy(xa_air_rt_s_form_p(c, 3))):
        return None
    else:
        op = head(c)
        a = nth(1, c)
        b = nth(2, c)
        s1 = (sym(">") if al_truthy(hi_p) else sym("<="))
        s2 = (sym("<") if al_truthy(hi_p) else sym(">="))
        w1 = (sym(">=") if al_truthy(hi_p) else sym("<"))
        w2 = (sym("<=") if al_truthy(hi_p) else sym(">"))
        p = (cons(a, b) if (al_eq(op, s1) or al_eq(op, w1)) else (cons(b, a) if (al_eq(op, s2) or al_eq(op, w2)) else None))
        adj = (1 if (al_eq(op, w1) or al_eq(op, w2)) else 0)
        if ((not (p is None)) and
            symbolp(head(p)) and
            numberp(tail(p)) and
            (not f64p(tail(p))) and
            (tail(p) >= adj) and
            (tail(p) <= (2147483647 + adj)) and
            al_eq(xa_air_rt_s_binding(head(p), env), sym("i64"))):
            return cons(head(p), (tail(p) - adj))
        else:
            return None

# Returns local `i64` symbol `e` when `c` is `(< e 0)`/`(> 0 e)` (`or-p` true) or `(>= e 0)`/`(<= 0 e)` (`or-p` nil).
# local
def xa_air_rt_s_zero_cmp_sym(c, env, or_p):
    o1 = (sym("<") if al_truthy(or_p) else sym(">="))
    o2 = (sym(">") if al_truthy(or_p) else sym("<="))
    if (not al_truthy(xa_air_rt_s_form_p(c, 3))):
        return None
    else:
        s = (nth(1, c) if (al_eq(head(c), o1) and al_equal(nth(2, c), 0)) else (nth(2, c) if (al_eq(head(c), o2) and al_equal(nth(1, c), 0)) else None))
        if (symbolp(s) and al_eq(xa_air_rt_s_binding(s, env), sym("i64"))):
            return s
        else:
            return None

# Fuses adjacent 1-bit-differing `(!= e C1)`+`(!= e C2)` (`and`) or `(= e C1)`+`(= e C2)` (`or`) on `i64` local `e`.
# local
def xa_air_rt_s_fuse_1bit(c1, c2, env, or_p):
    op = (sym("=") if al_truthy(or_p) else sym("!="))
    if (al_truthy(xa_air_rt_s_form_p(c1, 3)) and
        al_truthy(xa_air_rt_s_form_p(c2, 3)) and
        al_eq(head(c1), op) and
        al_eq(head(c2), op) and
        symbolp(nth(1, c1)) and
        al_eq(nth(1, c1), nth(1, c2)) and
        al_eq(xa_air_rt_s_binding(nth(1, c1), env), sym("i64")) and
        numberp(nth(2, c1)) and
        (not f64p(nth(2, c1))) and
        numberp(nth(2, c2)) and
        (not f64p(nth(2, c2))) and
        (nth(2, c1) >= 0) and
        (nth(2, c1) <= 2147483647) and
        (nth(2, c2) >= 0) and
        (nth(2, c2) <= 2147483647)):
        d = (nth(2, c1) ^ nth(2, c2))
        if ((d > 0) and al_num_eq((d & al_wrap((d - 1))), 0)):
            return [op, [sym("bit-and"), nth(1, c1), [sym("bit-not"), d]], (nth(2, c1) & nth(2, c2))]
        else:
            return None
    else:
        return None

# Fuses adjacent signed zero+bound comparisons or 1-bit-differing constant equalities in `or`/`and`.
# Bit-exact for all 64-bit signed `e` (including `INT64_MIN` and `-1`) when `0 <= K <= 2^31 - 1`.
# local
def xa_air_rt_s_fuse_urange(cs, env, or_p, acc):
    join_op = (sym("or") if al_truthy(or_p) else sym("and"))
    uop = (sym("u>") if al_truthy(or_p) else sym("u<="))
    if (cs is None):
        r = reverse(acc)
        if (tail(r) is None):
            return head(r)
        else:
            return cons(join_op, r)
    elif (tail(cs) is None):
        return xa_air_rt_s_fuse_urange(None, env, or_p, cons(head(cs), acc))
    else:
        c1 = head(cs)
        c2 = head(tail(cs))
        b1 = xa_air_rt_s_fuse_1bit(c1, c2, env, or_p)
        s1 = (xa_air_rt_s_zero_cmp_sym(c1, env, or_p) if (b1 is None) else None)
        p2 = (None if (s1 is None) else xa_air_rt_s_urange_k(c2, env, or_p))
        s2 = (xa_air_rt_s_zero_cmp_sym(c2, env, or_p) if ((b1 is None) and (p2 is None)) else None)
        p1 = (None if (s2 is None) else xa_air_rt_s_urange_k(c1, env, or_p))
        if (not (b1 is None)):
            return xa_air_rt_s_fuse_urange(tail(tail(cs)), env, or_p, cons(b1, acc))
        elif ((not (s1 is None)) and (not (p2 is None)) and al_eq(s1, head(p2))):
            return xa_air_rt_s_fuse_urange(tail(tail(cs)), env, or_p, cons([uop, s1, tail(p2)], acc))
        elif ((not (s2 is None)) and (not (p1 is None)) and al_eq(s2, head(p1))):
            return xa_air_rt_s_fuse_urange(tail(tail(cs)), env, or_p, cons([uop, s2, tail(p1)], acc))
        else:
            return xa_air_rt_s_fuse_urange(tail(cs), env, or_p, cons(c1, acc))

# Drops operands of a top-level `and` proven true (or `or` proven false) by `fs`, fuses signed range checks on pure
# `i64` locals into unsigned `(u> e K)` / `(u<= e K)`, and simplifies `(>=|< a (+ b 1))` when `b + 1` cannot overflow.
def xa_air_rt_s_fold_cond(c, env, fs):
    if (pairp(c) and al_eq(head(c), sym("and")) and pairp(tail(c))):
        c1 = xa_air_rt_s_fold_and(c, env, fs)
        if (pairp(c1) and al_eq(head(c1), sym("and")) and pairp(tail(c1))):
            return xa_air_rt_s_fuse_urange(tail(c1), env, None, None)
        else:
            return c1
    elif (pairp(c) and al_eq(head(c), sym("or")) and pairp(tail(c))):
        c1 = xa_air_rt_s_fold_or_loop(tail(c), env, fs, None)
        if (pairp(c1) and al_eq(head(c1), sym("or")) and pairp(tail(c1))):
            return xa_air_rt_s_fuse_urange(tail(c1), env, True, None)
        else:
            return c1
    elif (al_truthy(xa_air_rt_s_form_p(c, 3)) and
        (al_eq(head(c), sym(">=")) or al_eq(head(c), sym("<"))) and
        al_truthy(xa_air_rt_s_form_p(nth(2, c), 3)) and
        al_eq(head(nth(2, c)), sym("+")) and
        symbolp(nth(1, nth(2, c))) and
        al_equal(nth(2, nth(2, c)), 1) and
        al_truthy(xa_air_rt_s_prove(fs, symbol_to_string(nth(1, nth(2, c))), xa_air_rt_s_zero(), 4294967295))):
        return [(sym(">") if al_eq(head(c), sym(">=")) else sym("<=")), nth(1, c), nth(1, nth(2, c))]
    else:
        return c

# Walks `or` operands, skipping any proven false under `fs` and assuming each kept operand false for the rest.
def xa_air_rt_s_fold_or_loop(cs, env, fs, acc):
    if (cs is None):
        if (tail(acc) is None):
            return head(acc)
        else:
            return cons(sym("or"), reverse(acc))
    elif ((tail(cs) is None) and (acc is None)):
        return head(cs)
    elif al_truthy(xa_air_rt_s_proven_p([sym("not"), head(cs)], env, fs)):
        return xa_air_rt_s_fold_or_loop(tail(cs), env, fs, acc)
    else:
        return xa_air_rt_s_fold_or_loop(tail(cs), env, xa_air_rt_s_cond_facts(head(cs), None, env, fs), cons(head(cs), acc))

# Combines `(or (< a 0) (< b K) rest...)` (`a`, `b` symbols, `1 <= K <= 4096`) into a single sign test
# `(< (or (or a b) (- b K)) 0)`, sharing `xa-s-lim-0 = (- b K)` when `rest` checks `(> off (- b K))`.
# Exact for all 64-bit signed `(a, b)` including `INT64_MIN`.
def xa_air_rt_s_emit_if_fused(c, then_s, else_s, has_else):
    if (pairp(c) and al_eq(head(c), sym("or")) and pairp(tail(c)) and pairp(tail(tail(c)))):
        c1 = nth(1, c)
        c2 = nth(2, c)
        rest = tail(tail(tail(c)))
        if (al_truthy(xa_air_rt_s_form_p(c1, 3)) and
            al_eq(head(c1), sym("<")) and
            symbolp(nth(1, c1)) and
            al_equal(nth(2, c1), 0) and
            al_truthy(xa_air_rt_s_form_p(c2, 3)) and
            al_eq(head(c2), sym("<")) and
            symbolp(nth(1, c2)) and
            al_truthy((
                lambda k:
                    (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 1)) and al_bool((k <= 4096)))))
            )(nth(2, c2)))):
            a = nth(1, c1)
            b = nth(1, c2)
            k = nth(2, c2)
            if (pairp(rest) and
                (tail(rest) is None) and
                al_truthy(xa_air_rt_s_form_p(head(rest), 3)) and
                al_eq(head(head(rest)), sym(">")) and
                al_equal(nth(2, head(rest)), [sym("-"), b, k])):
                lim = sym("xa-s-lim-0")
                nc = [sym("or"), [sym("<"), [sym("or"), [sym("or"), a, b], lim], 0], [sym(">"), nth(1, head(rest)), lim]]
                return [
                    sym("let"),
                    [[lim, sym("i64"), [sym("-"), b, k]]],
                    ([sym("if"), nc, then_s, else_s] if al_truthy(has_else) else [sym("if"), nc, then_s])
                ]
            else:
                s_test = [sym("<"), [sym("or"), [sym("or"), a, b], [sym("-"), b, k]], 0]
                nc = (s_test if (rest is None) else cons(sym("or"), cons(s_test, rest)))
                if al_truthy(has_else):
                    return [sym("if"), nc, then_s, else_s]
                else:
                    return [sym("if"), nc, then_s]
        elif al_truthy(has_else):
            return [sym("if"), c, then_s, else_s]
        else:
            return [sym("if"), c, then_s]
    elif al_truthy(has_else):
        return [sym("if"), c, then_s, else_s]
    else:
        return [sym("if"), c, then_s]

# True when worklist `wl` contains a `(continue)` outside any nested `while` loop (tail-recursive for Stage-0).
def xa_air_rt_s_has_continue_p(wl):
    if (not pairp(wl)):
        return None
    else:
        f = head(wl)
        if (pairp(f) and al_eq(head(f), sym("continue"))):
            return True
        elif (pairp(f) and al_eq(head(f), sym("while"))):
            return xa_air_rt_s_has_continue_p(tail(wl))
        elif pairp(f):
            return xa_air_rt_s_has_continue_p(cons(head(f), cons(tail(f), tail(wl))))
        else:
            return xa_air_rt_s_has_continue_p(tail(wl))

# True when symbol `a` is proven equal to symbol `b` in bounds facts `fs` (or syntactically identical).
def xa_air_rt_s_sym_eq_p(a, b, fs):
    return (
        True
        if al_eq(a, b)
        else (
            (
                (
                    lambda an, bn:
                        (xa_air_rt_s_prove(fs, bn, an, 0) if al_truthy(xa_air_rt_s_prove(fs, an, bn, 0)) else None)
                )(symbol_to_string(a), symbol_to_string(b))
                if symbolp(b)
                else None
            )
            if symbolp(a)
            else None
        )
    )

# Inverts a versioned fast loop `(while (<= v (- bound K)) body...)` into a single range guard plus bottom-tested loop
# `(if (lens-test lens) slow (if (>= bound K) (let ((inv (- bound K))) (while 1 body... (if (> v inv) (break))))))`
# whenever `v` is proven 0 on entry, `1 <= K <= 4096`, `bound` is invariant and non-wrapping for `bound - K`, and `body` has no `continue`.
def xa_air_rt_s_try_invert_versioned(lens, slow_hoisted, fast_stmt, fs, depth, assigned):
    if ((lens is None) or (not pairp(fast_stmt)) or (not al_eq(head(fast_stmt), sym("while")))):
        return None
    else:
        cond_e = nth(1, fast_stmt)
        body = tail(tail(fast_stmt))
        if (al_truthy(xa_air_rt_s_form_p(cond_e, 3)) and
            al_eq(head(cond_e), sym("<=")) and
            symbolp(nth(1, cond_e)) and
            al_truthy(xa_air_rt_s_form_p(nth(2, cond_e), 3)) and
            al_eq(head(nth(2, cond_e)), sym("-")) and
            symbolp(nth(1, nth(2, cond_e))) and
            (not al_truthy(xa_air_rt_in_list_p(symbol_to_string(nth(1, nth(2, cond_e))), assigned))) and
            al_truthy((
                lambda k, bs:
                    (
                        (
                            (
                                (
                                    al_or(
                                        xa_air_rt_s_sym_eq_any_p(bs, lens, fs),
                                        lambda: xa_air_rt_s_room_p(fs, symbol_to_string(bs), (0 - k))
                                    )
                                    if (k <= 4096)
                                    else None
                                )
                                if (k >= 1)
                                else None
                            )
                            if (not f64p(k))
                            else None
                        )
                        if numberp(k)
                        else None
                    )
            )(nth(2, nth(2, cond_e)), nth(1, nth(2, cond_e)))) and
            al_truthy((
                lambda vn:
                    (
                        xa_air_rt_s_prove(fs, vn, xa_air_rt_s_zero(), 0)
                        if al_truthy(xa_air_rt_s_prove(fs, xa_air_rt_s_zero(), vn, 0))
                        else None
                    )
            )(symbol_to_string(nth(1, cond_e)))) and
            (not al_truthy(xa_air_rt_s_has_continue_p(body)))):
            v_sym = nth(1, cond_e)
            bound_sym = nth(1, nth(2, cond_e))
            k = nth(2, nth(2, cond_e))
            inv_sym = string_to_symbol(("xa-s-inv-" + str(depth) + "-0"))
            bot_loop = cons(
                sym("while"),
                cons([sym("=="), 1, 1], append(body, [[sym("if"), [sym(">"), v_sym, inv_sym], [sym("break")]]]))
            )
            return [
                sym("if"),
                xa_air_rt_s_lens_test(lens),
                slow_hoisted,
                [
                    sym("if"),
                    [sym(">="), bound_sym, k],
                    [sym("let"), [[inv_sym, sym("i64"), [sym("-"), bound_sym, k]]], bot_loop]
                ]
            ]
        else:
            return None

# Emit a versioned while loop, preferring bottom-tested single-guard inversion when eligible.
def xa_air_rt_s_emit_versioned(lens, slow, fast, fs, depth, assigned):
    slow_h = xa_air_rt_s_hoist_while(slow, assigned, depth)
    inv = xa_air_rt_s_try_invert_versioned(lens, slow_h, fast, fs, depth, assigned)
    if (not (inv is None)):
        return inv
    else:
        return [sym("if"), xa_air_rt_s_lens_test(lens), slow_h, xa_air_rt_s_hoist_while(fast, assigned, depth)]

# True when `op` is a single-value Typed Alien-S ISA expression intrinsic.
def xa_air_rt_s_isa_expr_p(op):
    return xa_air_rt_in_list_p(
        op,
        [
            sym("x64-in8"),
            sym("x64-in16"),
            sym("x64-in32"),
            sym("x64-rdmsr"),
            sym("x64-rdtsc"),
            sym("a64-mrs")
        ]
    )

# True when `op` is a void Typed Alien-S ISA statement intrinsic.
def xa_air_rt_s_isa_stmt_p(op):
    return xa_air_rt_in_list_p(
        op,
        [
            sym("x64-out8!"),
            sym("x64-out16!"),
            sym("x64-out32!"),
            sym("x64-wrmsr!"),
            sym("x64-hlt"),
            sym("a64-msr!"),
            sym("a64-wfi"),
            sym("a64-dc-cvac"),
            sym("a64-dc-civac"),
            sym("a64-dc-ivac"),
            sym("a64-ic-ivau"),
            sym("a64-dsb-sy"),
            sym("a64-dsb-ish"),
            sym("a64-dsb-ishst"),
            sym("a64-isb")
        ]
    )

# True when `op` is a multi-value Typed Alien-S ISA intrinsic bound via `let-mv`.
def xa_air_rt_s_isa_mv_p(op):
    return xa_air_rt_in_list_p(
        op,
        [
            sym("x64-cpuid"),
            sym("x64-rdrand"),
            sym("x64-rdseed"),
            sym("a64-rndr"),
            sym("a64-rndrrs"),
            sym("a64-hvc0"),
            sym("a64-smc0")
        ]
    )

# Validates an allowlisted AArch64 system register symbol for read (`"r"`) or write (`"w"`) access.
# local
def xa_air_rt_s_chk_sysreg(sym_2, dir):
    ok_sym = (
        True
        if (symbolp(sym_2) and (not (sym_2 is None)))
        else raise_err("Alien-S: a64-mrs/a64-msr! expects a system register symbol")
    )
    nm = symbol_to_string(sym_2)
    info = xa_air_a64_sysreg_info(nm)
    if (info is None):
        raise RuntimeError(("Alien-S: disallowed or unknown AArch64 sysreg " + nm))
    elif (al_equal(dir, "r") and al_equal(nth(1, info), "wo")):
        raise RuntimeError(("Alien-S: cannot read write-only AArch64 sysreg " + nm))
    elif (al_equal(dir, "w") and al_equal(nth(1, info), "ro")):
        raise RuntimeError(("Alien-S: cannot write read-only AArch64 sysreg " + nm))
    else:
        return nm

# Expands a list of `i64` ISA arguments left-to-right.
# local
def xa_air_rt_s_isa_args(xs, env, fs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_rt_s_isa_args(tail(xs), env, fs, cons(xa_air_rt_s_expr(head(xs), sym("i64"), env, fs), acc))

# Expands a single-value Typed Alien-S ISA expression into an Alien-S v2 `(isa ...)` form.
def xa_air_rt_s_expand_isa_expr(x, env, fs):
    op = head(x)
    n = xa_list_len(x)
    if (al_eq(op, sym("a64-mrs")) and al_num_eq(n, 2)):
        return [sym("isa"), "a64-mrs", xa_air_rt_s_chk_sysreg(nth(1, x), "r")]
    elif (al_eq(op, sym("x64-rdtsc")) and al_num_eq(n, 1)):
        return [sym("isa"), "x64-rdtsc"]
    elif (al_truthy(xa_air_rt_in_list_p(op, [sym("x64-in8"), sym("x64-in16"), sym("x64-in32"), sym("x64-rdmsr")])) and
        al_num_eq(n, 2)):
        return [sym("isa"), symbol_to_string(op), xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs)]
    else:
        raise RuntimeError(("Alien-S: wrong operand count for ISA intrinsic " + symbol_to_string(op)))

# Expands a void Typed Alien-S ISA statement into an Alien-S v2 `(isa-void ...)` form.
def xa_air_rt_s_expand_isa_stmt(x, env, fs):
    op = head(x)
    n = xa_list_len(x)
    if (al_eq(op, sym("a64-msr!")) and al_num_eq(n, 3)):
        return [
            sym("isa-void"),
            "a64-msr",
            xa_air_rt_s_chk_sysreg(nth(1, x), "w"),
            xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
        ]
    elif (al_truthy(xa_air_rt_in_list_p(
            op,
            [
                sym("x64-hlt"),
                sym("a64-wfi"),
                sym("a64-dsb-sy"),
                sym("a64-dsb-ish"),
                sym("a64-dsb-ishst"),
                sym("a64-isb")
            ]
        )) and
        al_num_eq(n, 1)):
        return [sym("isa-void"), symbol_to_string(op)]
    elif (al_truthy(xa_air_rt_in_list_p(
            op,
            [sym("a64-dc-cvac"), sym("a64-dc-civac"), sym("a64-dc-ivac"), sym("a64-ic-ivau")]
        )) and
        al_num_eq(n, 2)):
        return [sym("isa-void"), symbol_to_string(op), xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs)]
    elif (al_truthy(xa_air_rt_in_list_p(op, [sym("x64-out8!"), sym("x64-out16!"), sym("x64-out32!"), sym("x64-wrmsr!")])) and
        al_num_eq(n, 3)):
        kind = ("x64-out8" if al_eq(op, sym("x64-out8!")) else ("x64-out16" if al_eq(op, sym("x64-out16!")) else ("x64-out32" if al_eq(op, sym("x64-out32!")) else "x64-wrmsr")))
        return [
            sym("isa-void"),
            kind,
            xa_air_rt_s_expr(nth(1, x), sym("i64"), env, fs),
            xa_air_rt_s_expr(nth(2, x), sym("i64"), env, fs)
        ]
    else:
        raise RuntimeError(("Alien-S: wrong operand count for ISA statement " + symbol_to_string(op)))

# Validates `(let-mv ((name i64) ...) ...)` binding slots, returning `(bindings body-env facts names)`.
# local
def xa_air_rt_s_mv_binds(bs, env, fs, seen, acc, names):
    if (bs is None):
        return [reverse(acc), env, fs, names]
    else:
        b = head(bs)
        _ok = (
            True
            if (al_truthy(xa_air_rt_s_form_p(b, 2)) and al_eq(nth(1, b), sym("i64")))
            else raise_err("Alien-S: let-mv binding must be (name i64)")
        )
        nm = xa_air_rt_s_name(head(b))
        _dup = (
            True
            if (xa_sb_get(nm, seen) is None)
            else raise_err(("Alien-S: duplicate let-mv binding " + nm))
        )
        return xa_air_rt_s_mv_binds(tail(bs), xa_sb_put(nm, sym("i64"), env), xa_air_rt_s_elim(fs, nm), xa_sb_put(nm, True, seen), cons([head(b), sym("i64")], acc), cons(nm, names))

# Expands `(let-mv ((name i64) ...) <mv-isa-form> body...)` into Alien-S v2 `let-mv` over `(isa ...)`.
def xa_air_rt_s_expand_let_mv(x, env, fs, brk):
    bs_raw = nth(1, x)
    mve = nth(2, x)
    body = tail(tail(tail(x)))
    _ok = (
        True
        if (pairp(mve) and
            al_truthy(xa_air_proper_list_p(mve)) and
            al_truthy(xa_air_rt_s_isa_mv_p(head(mve))))
        else raise_err("Alien-S: let-mv expects a multi-value ISA intrinsic")
    )
    kind = symbol_to_string(head(mve))
    info = xa_air_isa_info(kind)
    nargs = nth(1, info)
    ndsts = nth(2, info)
    _aok = (
        True
        if al_num_eq(xa_list_len(tail(mve)), nargs)
        else raise_err(("Alien-S: wrong operand count for " + kind))
    )
    _dok = (
        True
        if al_num_eq(xa_list_len(bs_raw), ndsts)
        else raise_err(("Alien-S: wrong let-mv binding count for " + kind))
    )
    eargs = xa_air_rt_s_isa_args(tail(mve), env, fs, None)
    b = xa_air_rt_s_mv_binds(bs_raw, env, fs, {}, None, None)
    r = xa_air_rt_s_stmts(body, nth(1, b), nth(2, b), brk, None, None)
    names = nth(3, b)
    return [
        cons(sym("let-mv"), cons(nth(0, b), cons(cons(sym("isa"), cons(kind, eargs)), nth(0, r)))),
        xa_air_rt_s_elim_all(nth(1, r), names),
        nth(2, r),
        xa_air_rt_s_brk_elim(nth(3, r), brk, names, None)
    ]

