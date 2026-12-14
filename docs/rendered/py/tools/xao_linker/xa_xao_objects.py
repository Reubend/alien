# [Alien pure view (python) | 258 fns, 0 structs | 42 effectful]
# effects: sys-exec=10, spawn=1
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

type XalStrList = list[str]

type XalIntList = list[int]

type XalVecList = list[list[Any]]

type XalIntMap = dict[str, int]

type XalStrSet = dict[str, bool]

type XalVecMap = dict[str, list[Any]]

type XalIdxIntMap = dict[int, int]

type XalIdxSet = dict[int, bool]

type XalIdxStrMap = dict[int, str]

type XalIdxVecMap = dict[int, list[Any]]

type XalUniqStrSet = dict[str, bool]

type XalUniqIntMap = dict[str, int]

type XalUniqVecMap = dict[str, list[Any]]

type XalUniqAnyMap = dict[str, Any]

type XalOwnerMaskMap = dict[str, tuple[int, int]]

type XalUniqOwnerMaskMap = dict[str, tuple[int, int]]

type XalStrPair = tuple[str, str]

type XalStrIntPair = tuple[str, int]

type XalIntStrPair = tuple[int, str]

type XalIntPair = tuple[int, int]

type XalIdxObjPair = tuple[int, list[Any]]

type XalStrAnyPair = tuple[str, Any]

type XalStrV256 = list[list[str]]

# Evaluate a `(values v err)` producer and keep only its err slot (nil on success), flattening check pyramids.
# macro
def xal_err_of(form):
    return [sym("bind"), [sym("_v#"), sym("e#")], form, sym("e#")]

# Self-test binder: bind each `(var arg)` to the first value of `(producer arg)` in order, returning err-msg as soon
# as a producer reports an error in its second value; body runs only after every producer succeeded.
# macro
def xal_st_let_ok(producer, err_msg, bnds, *body):
    if (bnds is None):
        return [sym("progn"), *body]
    else:
        return [sym("bind"), [head(head(bnds)), sym("e#")], [producer, head(tail(head(bnds)))], [sym("if"), sym("e#"), err_msg, [sym("xal-st-let-ok"), producer, err_msg, tail(bnds), *body]]]

# Bind the next whitespace-separated token bounds of the line slice [p0, end) to each `(start end)` pair in order,
# evaluating fail when a token is missing or an extra token follows; s and end must be plain variables.
# macro
def xal_with_toks(s, p0, end, bnds, fail, *body):
    if (bnds is None):
        return [sym("if"), [sym("fx<"), [sym("xal-skip-ws-l"), s, p0, end], end], fail, [sym("progn"), *body]]
    else:
        return [sym("bind"), [head(head(bnds)), head(tail(head(bnds)))], [sym("xal-next-tok"), s, p0, end], [sym("if"), [sym("fx<"), head(head(bnds)), 0], fail, [sym("xal-with-toks"), s, head(tail(head(bnds))), end, tail(bnds), fail, *body]]]

# Flat multi-value binder: `(xal-binds (((v ...) expr) ...) body...)` nests one `bind` per clause, in order.
# macro
def xal_binds(bnds, *body):
    if (bnds is None):
        return [sym("progn"), *body]
    else:
        return [sym("bind"), head(head(bnds)), head(tail(head(bnds))), [sym("xal-binds"), tail(bnds), *body]]

# Flat sequential binder for error-propagating pipelines. Each clause is `(var expr)` (sequential let, typed
# `((var T) expr)` allowed), `(bind (v ...) expr)` (multi-value), `(bind-ok (v ... err) expr)` (multi-value whose
# last value aborts the chain when non-nil), `(fail-if expr)` (abort with expr's value when non-nil) or
# `(fail-when test err)` (abort with err when test holds); an abort evaluates `(,@on-err err)`.
# macro
def xal_let_chain(on_err, bnds, *body):
    if (bnds is None):
        return [sym("progn"), *body]
    else:
        b = head(bnds)
        rest = tail(bnds)
        if al_eq(head(b), sym("bind-ok")):
            ev = head(reverse(nth(1, b)))
            return [sym("bind"), nth(1, b), nth(2, b), [sym("if"), ev, [*on_err, ev], [sym("xal-let-chain"), on_err, rest, *body]]]
        elif al_eq(head(b), sym("bind")):
            return [sym("bind"), nth(1, b), nth(2, b), [sym("xal-let-chain"), on_err, rest, *body]]
        elif al_eq(head(b), sym("fail-if")):
            return [sym("let"), [[sym("e#"), nth(1, b)]], [sym("if"), sym("e#"), [*on_err, sym("e#")], [sym("xal-let-chain"), on_err, rest, *body]]]
        elif al_eq(head(b), sym("fail-when")):
            return [sym("if"), nth(1, b), [*on_err, nth(2, b)], [sym("xal-let-chain"), on_err, rest, *body]]
        else:
            return [sym("let"), [b], [sym("xal-let-chain"), on_err, rest, *body]]

# Return the smaller of two fixnum integers.
def xal_min2(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

# Tail-recursive accumulator helper counting elements in a list.
def xal_list_len_acc[A](xs: list[A], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return xal_list_len_acc(tail(xs), al_wrap((acc + 1)))

# Compute list length in O(1) stack space.
def xal_list_len[A](xs: list[A]) -> int:
    return xal_list_len_acc(xs, 0)

# Reverse-append a list onto an accumulator in O(n) tail-recursive steps.
def xal_rev_append[A](xs: list[A], acc: list[A]) -> list[A]:
    if (xs is None):
        return acc
    else:
        return xal_rev_append(tail(xs), cons(head(xs), acc))

# Compute the byte padding needed to round offset n up to a multiple of align.
def xal_align_pad(n: int, align: int) -> int:
    rem = (n % align)
    if al_num_eq(rem, 0):
        return 0
    else:
        return al_wrap((align - rem))

# Round a byte offset or size up to the next 4 KiB ELF page boundary.
def xal_page_align_4096(n: int) -> int:
    return (al_wrap((n + 4095)) & -4096)

# Slice bytes [p0, p1) from a binary string, returning empty string when p0 >= p1.
def xal_slice_opt(s: str, p0: int, p1: int) -> str:
    if (p0 >= p1):
        return ""
    else:
        return al_sub(s, p0, p1)

# Repeat a byte chunk cnt times via exponentiation-by-squaring for fast padding generation.
def xal_repeat_chunk(chunk: str, cnt: int, acc: XalStrList) -> str:
    if (cnt <= 0):
        return bytes_concat(acc)
    else:
        nacc = (cons(chunk, acc) if al_num_eq((cnt & 1), 1) else acc)
        nh = (cnt >> 1)
        if (nh <= 0):
            return bytes_concat(nacc)
        else:
            return xal_repeat_chunk((chunk + chunk), nh, nacc)

# Allocate a zero-filled binary string of n bytes using 8-byte word chunks plus tail bytes.
def xal_zeros(n: int) -> str:
    if (n <= 0):
        return ""
    else:
        q = (n >> 3)
        r = (n & 7)
        qstr = (xal_repeat_chunk(bytes_u64(0), q, None) if (q > 0) else "")
        rstr = (xal_repeat_chunk(bytes_byte(0), r, None) if (r > 0) else "")
        if al_num_eq(q, 0):
            return rstr
        elif al_num_eq(r, 0):
            return qstr
        else:
            return (qstr + rstr)

# Generate n bytes of x86-64 single-byte NOP (0x90) instructions for .text alignment padding.
def xal_nops(n: int) -> str:
    if (n <= 0):
        return ""
    else:
        return xal_repeat_chunk(bytes_byte(144), n, None)

# Generate n bytes of 4-byte AArch64 NOP (0xD503201F) instructions for .text alignment padding.
def xal_a64_nops(n: int) -> str:
    if (n <= 0):
        return ""
    elif (not al_num_eq((n & 3), 0)):
        raise RuntimeError("AArch64 NOP padding must be a multiple of 4")
    else:
        return xal_repeat_chunk(bytes_u32(3573751839), (n >> 2), None)

# Tail-recursively convert a list of byte values into a binary string.
def xal_bytes_of_loop(bs: XalIntList, acc: XalStrList) -> str:
    if (bs is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_bytes_of_loop(tail(bs), cons(bytes_byte(head(bs)), acc))

# Pack a list of unsigned byte integers into a binary string.
def xal_bytes_of(bs: XalIntList) -> str:
    return xal_bytes_of_loop(bs, None)

# Sign-extend a 32-bit unsigned integer into a signed fixnum.
def xal_u32_to_i32(u: int) -> int:
    if (u >= 2147483648):
        return al_wrap((u - 4294967296))
    else:
        return u

# Bounds-check a binary slice [pos, pos+rlen) against buffer length and the 256 MiB section cap.
def xal_check_range(buf: str, pos: int, rlen: int, what: str):
    n = al_len(buf)
    if ((pos < 0) or (pos > n) or (rlen < 0) or (rlen > 268435456) or (rlen > al_wrap((n - pos)))):
        raise RuntimeError(("Truncated or malformed binary " + what))
    else:
        return None

# Validate that a decoded XAO7 section length is non-negative and within the 256 MiB cap.
def xal_check_sec_len(v: int, what: str) -> int:
    if ((v < 0) or (v > 268435456)):
        raise RuntimeError(("Invalid or oversized section length: " + what))
    else:
        return v

# Bounds-check and read a little-endian u32 from a binary buffer at pos.
def xal_read_u32_at(buf: str, pos: int) -> int:
    xal_check_range(buf, pos, 4, "u32")
    return bytes_u32_at(buf, pos)

# Bounds-check and read a little-endian u64 from a binary buffer at pos (returns BigInt for values >= 2^60).
def xal_read_u64_at(buf: str, pos: int):
    xal_check_range(buf, pos, 8, "u64")
    return bytes_u64_at(buf, pos)

# Bounds-check and extract a binary slice of length rlen starting at pos.
def xal_read_slice_at(buf: str, pos: int, rlen: int, what: str) -> str:
    xal_check_range(buf, pos, rlen, what)
    return xal_slice_opt(buf, pos, al_wrap((pos + rlen)))

# Decode a length-prefixed string and its next offset, checking both fields against one buffer length.
# local
def xal_read_str_at(buf: str, pos: int):
    n = al_len(buf)
    if ((pos < 0) or (pos > al_wrap((n - 4)))):
        raise RuntimeError("Truncated or malformed binary u32")
    else:
        slen = bytes_u32_at(buf, pos)
        s0 = al_wrap((pos + 4))
        if ((slen > 268435456) or (slen > al_wrap((n - s0)))):
            raise RuntimeError("Truncated or malformed binary string")
        else:
            s1 = al_wrap((s0 + slen))
            return (("" if al_num_eq(slen, 0) else al_sub(buf, s0, s1)), s1)

# 2-level 256-way vector (O(1) lookup, <= 2KB stack for any size!)
# Split up to remaining elements off the front of a list for 256-way vector chunking.
def xal_split_prefix[A](xs: list[A], remaining: int, acc: list[A]):
    if ((xs is None) or (remaining <= 0)):
        return (reverse(acc), xs)
    else:
        return xal_split_prefix(tail(xs), al_wrap((remaining - 1)), cons(head(xs), acc))

# Partition a flat list into 256-element vector blocks to build a bounded-stack 2-level vector.
def xal_v256_chunks[A](xs: list[A], acc: list[list[A]]) -> list[list[A]]:
    if (xs is None):
        return vec(*reverse(acc))
    else:
        blk, rem = xal_split_prefix(xs, 256, None)
        return xal_v256_chunks(rem, cons(vec(*blk), acc))

# Convert a list into a 2-level 256-way vector for O(1) indexed relocation lookup.
def xal_list_to_v256[A](xs: list[A]) -> list[list[A]]:
    if (xs is None):
        return []
    else:
        return xal_v256_chunks(xs, None)

# Bounds-checked O(1) lookup into a 2-level 256-way vector by flat index.
def xal_v256_ref[A](v: list[list[A]], idx: int) -> A:
    hi = (idx >> 8)
    lo = (idx & 255)
    if ((idx < 0) or (hi >= al_len(v))):
        raise RuntimeError("Relocation symbol index out of bounds")
    else:
        blk = al_at(v, hi)
        if (lo >= al_len(blk)):
            raise RuntimeError("Relocation symbol index out of bounds")
        else:
            return al_at(blk, lo)

# String comparison & 100% tail-recursive natural bottom-up merge sort
# Compare bytes from the first nonmatching word or the remaining short suffix.
def xal_str_cmp_byte_loop(a: str, b: str, i: int, lim: int) -> int:
    if (i >= lim):
        return 0
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if al_num_eq(ca, cb):
            return xal_str_cmp_byte_loop(a, b, al_wrap((i + 1)), lim)
        elif (ca < cb):
            return -1
        else:
            return 1

# Skip equal four-byte chunks of shared prefixes without changing byte order on a mismatch.
def xal_str_cmp_loop(a: str, b: str, i: int, lim: int) -> int:
    if ((al_wrap((i + 4)) <= lim) and al_num_eq(bytes_u32_at(a, i), bytes_u32_at(b, i))):
        return xal_str_cmp_loop(a, b, al_wrap((i + 4)), lim)
    else:
        return xal_str_cmp_byte_loop(a, b, i, lim)

# Return true if string a is lexicographically less than string b.
def xal_str_lt_(a: str, b: str) -> bool:
    la = al_len(a)
    lb = al_len(b)
    lim = (la if (la < lb) else lb)
    c = xal_str_cmp_loop(a, b, 0, lim)
    if al_num_eq(c, 0):
        return al_bool((la < lb))
    else:
        return al_bool((c < 0))

# Merge two sorted lists of (string . value) pairs in ascending car order.
def xal_merge_str_car[V](a: list[tuple[str, V]], b: list[tuple[str, V]], acc: list[tuple[str, V]]) -> list[tuple[str, V]]:
    if (a is None):
        return xal_rev_append(acc, b)
    elif (b is None):
        return xal_rev_append(acc, a)
    elif al_truthy(xal_str_lt_(caar(b), caar(a))):
        return xal_merge_str_car(a, tail(b), cons(head(b), acc))
    else:
        return xal_merge_str_car(tail(a), b, cons(head(a), acc))

# Pairwise-merge adjacent sorted runs of (string . value) pairs.
def xal_merge_str_pass[V](runs: list[list[tuple[str, V]]], acc: list[list[tuple[str, V]]]) -> list[list[tuple[str, V]]]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xal_merge_str_pass(tail(tail(runs)), cons(xal_merge_str_car(head(runs), head(tail(runs)), None), acc))

# Extract ascending natural runs from a list of (string . value) pairs for bottom-up merge sort.
def xal_runs_str_car[V](xs: list[tuple[str, V]], cur_rev: list[tuple[str, V]], runs: list[list[tuple[str, V]]]) -> list[list[tuple[str, V]]]:
    if (xs is None):
        return reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    else:
        x = head(xs)
        if ((cur_rev is None) or (not al_truthy(xal_str_lt_(head(x), caar(cur_rev))))):
            return xal_runs_str_car(tail(xs), cons(x, cur_rev), runs)
        else:
            return xal_runs_str_car(tail(xs), [x], cons(reverse(cur_rev), runs))

# Repeatedly merge sorted (string . value) runs until a single sorted list remains.
def xal_msort_str_runs[V](runs: list[list[tuple[str, V]]]) -> list[tuple[str, V]]:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xal_msort_str_runs(xal_merge_str_pass(runs, None))

# Tail-recursively sort an association list by ascending string key for deterministic output.
def xal_sort_by_car_str[V](xs: list[tuple[str, V]]) -> list[tuple[str, V]]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xal_msort_str_runs(xal_runs_str_car(xs, None, None))

# Merge two sorted lists of strings in ascending lexicographical order.
def xal_merge_str_list(a: XalStrList, b: XalStrList, acc: XalStrList) -> XalStrList:
    if (a is None):
        return xal_rev_append(acc, b)
    elif (b is None):
        return xal_rev_append(acc, a)
    elif al_truthy(xal_str_lt_(head(b), head(a))):
        return xal_merge_str_list(a, tail(b), cons(head(b), acc))
    else:
        return xal_merge_str_list(tail(a), b, cons(head(a), acc))

# Pairwise-merge adjacent sorted runs of strings.
def xal_merge_str_list_pass(runs: list[XalStrList], acc: list[XalStrList]) -> list[XalStrList]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xal_merge_str_list_pass(tail(tail(runs)), cons(xal_merge_str_list(head(runs), head(tail(runs)), None), acc))

# Extract ascending natural runs from a string list for bottom-up merge sort.
def xal_runs_str_list(xs: XalStrList, cur_rev: XalStrList, runs: list[XalStrList]) -> list[XalStrList]:
    if (xs is None):
        return reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    else:
        x = head(xs)
        if ((cur_rev is None) or (not al_truthy(xal_str_lt_(x, head(cur_rev))))):
            return xal_runs_str_list(tail(xs), cons(x, cur_rev), runs)
        else:
            return xal_runs_str_list(tail(xs), [x], cons(reverse(cur_rev), runs))

# Repeatedly merge sorted string runs until one sorted list remains.
def xal_msort_str_list_runs(runs: list[XalStrList]) -> XalStrList:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xal_msort_str_list_runs(xal_merge_str_list_pass(runs, None))

# Tail-recursively sort a list of strings lexicographically for canonical cache/table hashing.
def xal_sort_str_list(xs: XalStrList) -> XalStrList:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xal_msort_str_list_runs(xal_runs_str_list(xs, None, None))

# Merge two sorted lists of (fixnum . value) pairs in ascending car order.
def xal_merge_fx_car[V](a: list[tuple[int, V]], b: list[tuple[int, V]], acc: list[tuple[int, V]]) -> list[tuple[int, V]]:
    if (a is None):
        return xal_rev_append(acc, b)
    elif (b is None):
        return xal_rev_append(acc, a)
    elif (caar(b) < caar(a)):
        return xal_merge_fx_car(a, tail(b), cons(head(b), acc))
    else:
        return xal_merge_fx_car(tail(a), b, cons(head(a), acc))

# Pairwise-merge adjacent sorted runs of (fixnum . value) pairs.
def xal_merge_fx_pass[V](runs: list[list[tuple[int, V]]], acc: list[list[tuple[int, V]]]) -> list[list[tuple[int, V]]]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xal_merge_fx_pass(tail(tail(runs)), cons(xal_merge_fx_car(head(runs), head(tail(runs)), None), acc))

# Extract ascending natural runs from a list of (fixnum . value) pairs.
def xal_runs_fx_car[V](xs: list[tuple[int, V]], cur_rev: list[tuple[int, V]], runs: list[list[tuple[int, V]]]) -> list[list[tuple[int, V]]]:
    if (xs is None):
        return reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    else:
        x = head(xs)
        if ((cur_rev is None) or (head(x) >= caar(cur_rev))):
            return xal_runs_fx_car(tail(xs), cons(x, cur_rev), runs)
        else:
            return xal_runs_fx_car(tail(xs), [x], cons(reverse(cur_rev), runs))

# Repeatedly merge sorted (fixnum . value) runs until one sorted list remains.
def xal_msort_fx_runs[V](runs: list[list[tuple[int, V]]]) -> list[tuple[int, V]]:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xal_msort_fx_runs(xal_merge_fx_pass(runs, None))

# Sort relocation or offset pairs in ascending fixnum order for single-pass binary patching.
def xal_sort_by_car_fx[V](xs: list[tuple[int, V]]) -> list[tuple[int, V]]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xal_msort_fx_runs(xal_runs_fx_car(xs, None, None))

# Sort job vectors descending by slot `slot` (for LPT scheduling)
# Merge two descending-sorted lists of vectors keyed by fixnum element at slot.
def xal_merge_vdesc(a: XalVecList, b: XalVecList, slot: int, acc: XalVecList) -> XalVecList:
    if (a is None):
        return xal_rev_append(acc, b)
    elif (b is None):
        return xal_rev_append(acc, a)
    elif (al_at(head(b), slot) > al_at(head(a), slot)):
        return xal_merge_vdesc(a, tail(b), slot, cons(head(b), acc))
    else:
        return xal_merge_vdesc(tail(a), b, slot, cons(head(a), acc))

# Pairwise-merge adjacent descending-sorted vector runs by slot.
def xal_merge_vdesc_pass(runs: list[XalVecList], slot: int, acc: list[XalVecList]) -> list[XalVecList]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xal_merge_vdesc_pass(tail(tail(runs)), slot, cons(xal_merge_vdesc(head(runs), head(tail(runs)), slot, None), acc))

# Extract descending natural runs of job vectors by slot for Longest-Processing-Time scheduling.
def xal_runs_vdesc(xs: XalVecList, slot: int, cur_rev: XalVecList, runs: list[XalVecList]) -> list[XalVecList]:
    if (xs is None):
        return reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    else:
        x = head(xs)
        if ((cur_rev is None) or (al_at(x, slot) <= al_at(head(cur_rev), slot))):
            return xal_runs_vdesc(tail(xs), slot, cons(x, cur_rev), runs)
        else:
            return xal_runs_vdesc(tail(xs), slot, [x], cons(reverse(cur_rev), runs))

# Repeatedly merge descending vector runs until a single sorted list remains.
def xal_msort_vdesc_runs(runs: list[XalVecList], slot: int) -> XalVecList:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xal_msort_vdesc_runs(xal_merge_vdesc_pass(runs, slot, None), slot)

# Sort parallel compile job vectors descending by estimated cost (size) for LPT load balancing.
def xal_sort_vdesc(xs: XalVecList, slot: int) -> XalVecList:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xal_msort_vdesc_runs(xal_runs_vdesc(xs, slot, None, None), slot)

# Path Helpers
# Scan backward from index i to find the last occurrence of byte b, or -1 if absent.
def xal_rfind_byte(s: str, b: int, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), b):
        return i
    else:
        return xal_rfind_byte(s, b, al_wrap((i - 1)))

# Return the parent directory portion of a POSIX path.
def xal_path_dirname(p: str) -> str:
    n = al_len(p)
    idx = xal_rfind_byte(p, 47, al_wrap((n - 1)))
    if (idx < 0):
        return "."
    elif al_num_eq(idx, 0):
        return "/"
    else:
        return al_sub(p, 0, idx)

# Return the final filename component of a POSIX path.
def xal_path_basename(p: str) -> str:
    n = al_len(p)
    idx = xal_rfind_byte(p, 47, al_wrap((n - 1)))
    if (idx < 0):
        return p
    else:
        return al_sub(p, al_wrap((idx + 1)), n)

# Join two path components with a single slash, omitting empty or '.' prefixes.
def xal_path_join(a: str, b: str) -> str:
    la = al_len(a)
    if (al_num_eq(la, 0) or al_equal(a, ".")):
        return b
    elif al_num_eq(al_at(a, al_wrap((la - 1))), 47):
        return (a + b)
    else:
        return (a + "/" + b)

# Strip the trailing '.ext' suffix from a filename when a dot appears after index 0.
def xal_strip_ext(name: str) -> str:
    n = al_len(name)
    idx = xal_rfind_byte(name, 46, al_wrap((n - 1)))
    if (idx > 0):
        return al_sub(name, 0, idx)
    else:
        return name

# Check whether a byte is safe for sanitized cache filenames (alphanumeric, '_', '-', '.').
def xal_is_stem_ok(c: int) -> bool:
    return (
        (al_bool((c >= 48)) and al_bool((c <= 57))) or
        (
            (al_bool((c >= 65)) and al_bool((c <= 90))) or
            (
                (al_bool((c >= 97)) and al_bool((c <= 122))) or
                (al_bool(al_num_eq(c, 95)) or (al_bool(al_num_eq(c, 45)) or al_bool(al_num_eq(c, 46))))
            )
        )
    )

# Collapse runs of unsafe path characters into single underscores to form a safe cache stem.
def xal_safe_stem_loop(s: str, i: int, n: int, in_bad: bool, acc: XalStrList) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        if al_truthy(xal_is_stem_ok(c)):
            return xal_safe_stem_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(c), acc))
        elif al_truthy(in_bad):
            return xal_safe_stem_loop(s, al_wrap((i + 1)), n, True, acc)
        else:
            return xal_safe_stem_loop(s, al_wrap((i + 1)), n, True, cons("_", acc))

# Sanitize a source filename stem for cache artifact naming, using fallback if empty.
def xal_safe_stem(raw: str, fallback: str) -> str:
    res = xal_safe_stem_loop(raw, 0, al_len(raw), None, None)
    if al_num_eq(al_len(res), 0):
        return fallback
    else:
        return res

# Create each missing directory prefix along dir using sys-mkdir.
# !caps: !fs-rw
def xal_mkdir_p_loop(dir: str, pos: int, n: int) -> bool:
    if (pos >= n):
        return sys_mkdir(dir)
    else:
        sl = string_find(dir, "/", pos)
        if (sl < 0):
            return sys_mkdir(dir)
        else:
            if (sl > 0):
                sys_mkdir(al_sub(dir, 0, sl))
            return xal_mkdir_p_loop(dir, al_wrap((sl + 1)), n)

# Ensure a directory and all its parents exist on disk.
# !caps: !fs
def xal_mkdir_p(dir: str) -> bool:
    if (al_equal(dir, "") or al_equal(dir, ".") or al_equal(dir, "/")):
        return True
    else:
        st = sys_stat(dir)
        if (al_truthy(st) and al_truthy(nth(3, st))):
            return True
        else:
            return xal_mkdir_p_loop(dir, 1, al_len(dir))

# Write bytes to a timestamped temp file beside path and atomically rename into place.
# !caps: (!io !fs)
def xal_atomic_write_ts(data: str, path: str, mode: int, tag: str, ts: str) -> bool:
    dir = xal_path_dirname(path)
    base = xal_path_basename(path)
    tmp = xal_path_join(dir, (".tmp_" + tag + "_" + ts + "_" + base))
    xal_mkdir_p(dir)
    bytes_write_file(data, tmp, mode)
    if al_truthy(sys_rename(tmp, path)):
        return True
    else:
        sys_unlink(tmp)
        return None

# Atomically write a file using the current nanosecond clock to disambiguate temp names.
# !caps: (!io !fs)
def xal_atomic_write(data: str, path: str, mode: int, tag: str) -> bool:
    return xal_atomic_write_ts(data, path, mode, tag, str(sys_time_ns()))

# Construct the domain-separated HMAC-SHA256 input binding an artifact's basename and exact bytes.
def xal_mac_msg(path: str, data: str) -> str:
    base = xal_path_basename(path)
    return bytes_concat(["alien-xao-cache-v1\n", str(al_len(base)), ":", base, "\n", data])

# Derive the sidecar HMAC-SHA256 tag path ('<path>.mac') for a cached artifact.
def xal_mac_path(path: str) -> str:
    return (path + ".mac")

# sys-lstat under xa-try: the stat record, nil when the path is missing, or 'err when the probe itself traps
# (EACCES, ENOTDIR, ELOOP, ENAMETOOLONG), so native path walkers fail closed instead of dying with a raw LispError.
# !caps: (!fs-ro !try)
def xal_lstat_or_err(p: str):
    r = xa_try((lambda : sys_lstat(p)))
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return sym("err")

# sys-stat under xa-try that reports an inaccessible path (EACCES, ENOTDIR, ELOOP) like a missing one (nil).
# !caps: (!fs-ro !try)
def xal_stat_quiet(p: str):
    r = xa_try((lambda : sys_stat(p)))
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return None

# sys-lstat under xa-try that reports an inaccessible path like a missing one (nil).
# !caps: (!fs-ro !try)
def xal_lstat_quiet(p: str):
    r = xal_lstat_or_err(p)
    if al_eq(r, sym("err")):
        return None
    else:
        return r

# sys-readlink under xa-try, returning nil when the link cannot be read.
# !caps: (!fs-ro !try)
def xal_readlink_quiet(p: str):
    r = xa_try((lambda : sys_readlink(p)))
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return None

# Test whether a stat record represents a regular file (S_IFREG), excluding directories, FIFOs, sockets, and devices.
def xal_reg_stat_p(st) -> bool:
    return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))

# Read a regular file under xa-try, returning nil if missing, non-regular (dir/FIFO/device), or unreadable.
# !caps: (!fs-ro !try)
def xal_read_regular(path: str):
    st = xal_stat_quiet(path)
    if (not al_truthy(xal_reg_stat_p(st))):
        return None
    else:
        return xal_read_input(path)

# Return data only when mac is the 32-byte HMAC-SHA256 tag of exactly these bytes under key; else nil.
# local
def xal_mac_verified(key: str, path: str, data, mac):
    if (al_truthy(data) and
        al_truthy(mac) and
        al_num_eq(al_len(mac), 32) and
        al_equal(mac, hmac_sha256(key, xal_mac_msg(path, data)))):
        return data
    else:
        return None

# Returns the file bytes only if a valid tag for exactly these bytes exists; else nil.
# !caps: (!fs-ro !try)
def xal_read_authentic(key: str, path: str):
    return xal_mac_verified(key, path, xal_read_regular(path), xal_read_regular(xal_mac_path(path)))

# Verify an artifact's 32-byte HMAC-SHA256 sidecar without !try, returning its bytes or nil on mismatch.
# !caps: !fs-ro
def xal_read_authentic_notry(key: str, path: str):
    return xal_mac_verified(key, path, xal_read_input_notry(path), xal_read_input_notry(xal_mac_path(path)))

# Return true if a cached file exists and passes HMAC-SHA256 authentication under key.
# !caps: (!fs-ro !try)
def xal_authentic_p(key: str, path: str) -> bool:
    return al_bool((not (xal_read_authentic(key, path) is None)))

# Keep the authenticated object bytes for decoding after the entire plan has passed validation.
# !caps: (!fs-ro !try)
def xal_read_plan_objects(key: str, paths: XalStrList, acc: XalStrList):
    if (paths is None):
        return (reverse(acc), True)
    else:
        raw = xal_read_authentic(key, head(paths))
        if (raw is None):
            return (None, None)
        else:
            return xal_read_plan_objects(key, tail(paths), cons(raw, acc))

# Actor worker authenticating plan .xao2 object files in parallel until receiving nil shutdown (catching I/O traps cleanly).
# !caps: (!fs-ro !actors !try)
def xal_plan_obj_worker(parent, key):
    cont = (
        lambda __xar_m:
            (
                None
                if (__xar_m is None)
                else (lambda job: (
                    lambda r:
                        (
                            lambda raw:
                                (send(parent, [sym("ok"), self(), head(job), raw]), True)[-1]
                        )((al_at(r, 1) if al_eq(al_at(r, 0), sym("ok")) else None))
                )(xa_try((lambda : xal_read_authentic_notry(key, tail(job))))))(__xar_m)
            )
    )(recv())
    if al_truthy(cont):
        return xal_plan_obj_worker(parent, key)
    else:
        return None

# Spawn n actor workers for parallel plan-object HMAC authentication.
# !caps: (!fs-ro !actors !try)
def xal_spawn_plan_workers(parent, key, n, acc):
    if (n <= 0):
        return acc
    else:
        return xal_spawn_plan_workers(parent, key, al_wrap((n - 1)), cons(spawn(xal_plan_obj_worker, [parent, key]), acc))

# Coordinator loop feeding indexed plan object paths to workers and collecting authenticated byte buffers.
# !caps: !actors
def xal_plan_pool_loop(rem_jobs, pending, res_map):
    if (pending <= 0):
        return res_map
    else:
        msg = (
            lambda __xar_m:
                (
                    (lambda wpid, idx, raw: [wpid, idx, raw])(__xar_m[1], __xar_m[2], __xar_m[3])
                    if (isinstance(__xar_m, list) and len(__xar_m) == 4 and al_equal(__xar_m[0], sym("ok")) and True and True and True)
                    else None
                )
        )(recv())
        wpid = al_at(msg, 0)
        idx = al_at(msg, 1)
        raw = al_at(msg, 2)
        nmap = map_put(res_map, idx, raw)
        if (rem_jobs is None):
            send(wpid, None)
            return xal_plan_pool_loop(None, al_wrap((pending - 1)), nmap)
        else:
            send(wpid, head(rem_jobs))
            return xal_plan_pool_loop(tail(rem_jobs), pending, nmap)

# Build indexed `(idx . path)` jobs for parallel plan-object authentication.
def xal_mk_idx_path_jobs(paths, idx, acc):
    if (paths is None):
        return reverse(acc)
    else:
        return xal_mk_idx_path_jobs(tail(paths), al_wrap((idx + 1)), cons(cons(idx, head(paths)), acc))

# Reassemble indexed plan-object byte buffers in exact order, returning `(values nil nil)` if any failed auth.
def xal_collect_plan_raws(res_map, i, n, acc):
    if (i >= n):
        return (reverse(acc), True)
    else:
        raw = res_map.get(i)
        if (raw is None):
            return (None, None)
        else:
            return xal_collect_plan_raws(res_map, al_wrap((i + 1)), n, cons(raw, acc))

# Authenticate every plan object. Only dispatch actors when count and byte volume justify copying results.
# local
# !caps: (!fs-ro !actors !try)
def xal_read_plan_objects_par(key: str, paths: XalStrList, workers: int, parallel_work: bool):
    n = xal_list_len(paths)
    if ((not al_truthy(parallel_work)) or (workers <= 1) or (n < 16)):
        return xal_read_plan_objects(key, paths, None)
    else:
        jobs = xal_mk_idx_path_jobs(paths, 0, None)
        nw = xal_min2(workers, n)
        pids = xal_spawn_plan_workers(self(), key, nw, None)
        rem, pend = xal_dispatch_init(pids, jobs, 0)
        res_map = xal_plan_pool_loop(rem, pend, {})
        return xal_collect_plan_raws(res_map, 0, n, None)

# Atomically write a cached artifact and its mode-0600 HMAC-SHA256 sidecar tag.
# !caps: (!io !fs)
def xal_atomic_write_auth_ts(key: str, data: str, path: str, mode: int, tag: str, ts: str) -> bool:
    if al_truthy(xal_atomic_write_ts(data, path, mode, tag, ts)):
        return xal_atomic_write_ts(hmac_sha256(key, xal_mac_msg(path, data)), xal_mac_path(path), 384, (tag + "m"), ts)
    else:
        return None

# Atomically write an authenticated cache artifact and sidecar tag using a fresh timestamp.
# !caps: (!io !fs)
def xal_atomic_write_auth(key: str, data: str, path: str, mode: int, tag: str) -> bool:
    return xal_atomic_write_auth_ts(key, data, path, mode, tag, str(sys_time_ns()))

# Return a POSIX shell snippet setting $me to effective UID via /proc/self/status with /usr/bin/id fallback.
def xal_sh_me_script() -> str:
    return "me=; if [ -r /proc/self/status ]; then while IFS= read -r _sl; do case $_sl in Uid:*) set -- $_sl; me=$3; break;; esac; done < /proc/self/status; fi; [ -n \"$me\" ] || me=$(/usr/bin/id -u); "

# Keep BSD detection and the narrowly allowed, root-owned Apple path aliases in one shell fragment.
# local
def xal_bsd_host_script() -> str:
    return ("xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; " + "os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; [ \"$(/usr/bin/stat -f %u -- \"$1\")\" = 0 ] || return 1; case $(/usr/bin/readlink \"$1\") in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; for _pv in /private \"/private$1\"; do [ -d \"$_pv\" ] && [ ! -L \"$_pv\" ] && [ \"$(/usr/bin/stat -f %u -- \"$_pv\")\" = 0 ] || return 1; done; }; ")

# Translate the linker's three stat formats and absolute utility paths without changing the GNU invocations.
# local
def xal_bsd_stat_script() -> str:
    return ("st() { _fmt=$1; shift; if ! xp_bsd; then /usr/bin/stat -c \"$_fmt\" -- \"$@\"; return; fi; case $_fmt in '%u %a') _fmt='%u @%Mp%Lp';; '%u %a %h') _fmt='%u @%Mp%Lp %l';; '%u %a %h %F') _fmt='%u @%Mp%Lp %l %HT';; *) return 1;; esac; _raw=$(LC_ALL=C /usr/bin/stat -f \"$_fmt\" -- \"$@\") || return 1; printf '%s\\n' \"$_raw\" | /usr/bin/sed -e 's/ @0*\\([0-7]\\)/ \\1/' -e 's/ Regular File$/ regular file/'; }; " + "_mkdir() { if xp_bsd; then /bin/mkdir -p -- \"$1\"; else /usr/bin/mkdir -p -- \"$1\"; fi; }; " + "_key_cat() { if xp_bsd; then /bin/cat -- \"$1\"; else /usr/bin/cat -- \"$1\"; fi; }; " + "_mktemp() { if xp_bsd; then /usr/bin/mktemp \"$@\"; elif [ $# -eq 1 ]; then /usr/bin/mktemp -- \"$1\"; else /usr/bin/mktemp -d -- \"$2\"; fi; }; ")

# Resolve missing paths and symlink chains on BSD while retaining GNU realpath's batched Linux path.
# local
def xal_bsd_realpath_script() -> str:
    return ("_rp_one() ( _todo=$1; _cur=; _hops=0; _nl=$(printf '\\n.'); _nl=${_nl%.}; case $_todo in '') return 1;; /*) ;; *) _cwd=$(pwd -P && printf .) || return 1; _todo=${_cwd%\"$_nl.\"}/$_todo;; esac; " + "while [ -n \"$_todo\" ]; do case $_todo in *\"$_nl\"*) return 1;; esac; _s=${_todo%%/*}; case $_todo in */*) _todo=${_todo#*/};; *) _todo=;; esac; case $_s in ''|.) continue;; ..) _cur=${_cur%/*}; continue;; esac; _next=$_cur/$_s; " + "if [ -L \"$_next\" ]; then _hops=$((_hops+1)); [ \"$_hops\" -le 40 ] || return 1; _link=$(/usr/bin/readlink \"$_next\" && printf .) || return 1; _link=${_link%\"$_nl.\"}; case $_link in '') return 1;; /*) _cur=;; esac; _todo=$_link/$_todo; else _cur=$_next; fi; done; printf '%s\\n' \"${_cur:-/}\"; ); _rp_m() { if ! xp_bsd; then /usr/bin/realpath -m -- \"$@\"; return; fi; for _path do _rp_one \"$_path\" || return 1; done; }; ")

# Select the BSD directory-service checks only on macOS, rejecting ambiguous, nested or shared primary groups.
# local
def xal_bsd_pgsafe_script() -> str:
    return ("pg_bsd() ( unset IFS; set -f; g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; case $gn in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; case $n in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; [ -n \"$g\" ] && [ \"$(/usr/bin/stat -f %g -- \"$1\")\" = \"$g\" ] && [ $((0$2 & 002)) -eq 0 ] || return 1; " + "record=$(/usr/bin/dscl . -read /Groups/\"$gn\") || return 1; printf '%s\\n' \"$record\" | /usr/bin/awk -v g=\"$g\" -v n=\"$n\" '/^[^[:space:]]/ { attr=$1 } /^PrimaryGroupID:/ { gids++; if (NF != 2 || $2 != g) bad=1 } /^GroupMembership:/ { members++; if (NF > 2 || (NF == 2 && $2 != n)) bad=1 } /^(GroupMembers|NestedGroups):/ { if (NF > 1) bad=1 } /^[[:space:]]/ && attr ~ /^(PrimaryGroupID|GroupMembership|GroupMembers|NestedGroups):$/ { bad=1 } END { exit (bad || gids != 1 || members > 1) }' || return 1; " + "members=$(/usr/bin/dscl /Search -read /Groups/\"$gn\" GroupMembership NestedGroups 2>&1) || return 1; printf '%s\\n' \"$members\" | /usr/bin/awk -v n=\"$n\" '$0 == \"GroupMembership:\" || $0 == \"GroupMembership: \" n || $0 == \"No such key: GroupMembership\" { m++; next } $0 == \"NestedGroups:\" || $0 == \"No such key: NestedGroups\" { nested++; next } { bad=1 } END { exit (bad || m != 1 || nested > 1) }' || return 1; " + "for node in . /Search; do for kind in Groups Users; do hits=$(/usr/bin/dscl \"$node\" -search /\"$kind\" PrimaryGroupID \"$g\" 2>&1 && printf .) || return 1; want=$gn; [ \"$kind\" = Groups ] || want=$n; " + "printf '%s\\n' \"$hits\" | /usr/bin/awk -v n=\"$want\" -v g=\"$g\" 'NR == 1 && (\"n\" $1) == (\"n\" n) && $0 ~ /^[^[:blank:]]+[[:blank:]]+PrimaryGroupID = \\($/ { next } NR == 2 && $0 ~ /^[[:blank:]]+[0-9]+$/ && (\"g\" $1) == (\"g\" g) { next } NR == 3 && $0 == \")\" { next } NR == 4 && $0 == \".\" { next } { bad=1 } END { exit (bad || NR != 4) }' || return 1; done; done; ); pg_safe() { if xp_bsd; then pg_bsd \"$@\"; else pgsafe \"$@\"; fi; }; ")

# Return the POSIX shell definition of chk_pfx(), which fails when any prefix of a (logical-$PWD-expanded) path is a symlink.
def xal_chk_pfx_script() -> str:
    return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; "

# Return the POSIX shell definitions of pgdecide() and pgsafe() (single source of truth audited by xat-pg-fixtures-script).
def xal_pgsafe_defs_script() -> str:
    return ("pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; " + "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; " + "")

# Return the POSIX shell guard validating ancestor ownership and non-world/group-writable permissions (with UPG check) using one batched stat call.
def xal_check_ancestors_script():
    return (xal_pgsafe_defs_script() + xal_bsd_pgsafe_script() + "set --; parent=$directory; while :; do if [ -e \"$parent\" ]; then set -- \"$@\" \"$parent\"; fi; [ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; " + "if [ $# -gt 0 ]; then _st=$(st '%u %a' \"$@\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; for _p do _ln=${_st%%\"$_nl\"*}; _st=${_st#*\"$_nl\"}; owner=${_ln%% *}; mode=${_ln#* }; [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; [ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pg_safe \"$_p\" \"$mode\"; done; fi; ")

# Return the shell script that verifies/generates the per-user 0600 XAO HMAC key outside the cache directory.
def xal_cache_secret_script() -> str:
    return ("set -eu; PATH=/usr/bin:/bin; umask 077; " + xal_bsd_host_script() + xal_bsd_stat_script() + xal_bsd_realpath_script() + xal_sh_me_script() + "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; kd=${kf%/*}; kd=${kd:-/}; else kd=${XDG_CONFIG_HOME:-${HOME:?HOME not set}/.config}/alien; kf=$kd/xao-cache.key; fi; case $kf in /*) ;; *) exit 1;; esac; while [ \"${kd%/}\" != \"$kd\" ] && [ \"$kd\" != / ]; do kd=${kd%/}; done; [ ! -L \"$kd\" ]; directory=$(_rp_m \"$kd\"); " + xal_check_ancestors_script() + "if [ -z \"${ALIEN_XAO_KEY_FILE:-}\" ] && [ ! -d \"$directory\" ]; then _mkdir \"$directory\"; fi; kd=$directory; kf=$kd/${kf##*/}; [ -d \"$kd\" ] && [ ! -L \"$kd\" ]; " + "if [ ! -e \"$kf\" ] && [ ! -L \"$kf\" ]; then t=$(_mktemp \"$kd/.key.XXXXXX\"); head -c 32 /dev/urandom | od -An -v -tx1 | tr -d ' \\n' > \"$t\"; { mv -n -- \"$t\" \"$kf\" || true; }; rm -f -- \"$t\"; fi; [ -f \"$kf\" ] && [ ! -L \"$kf\" ]; " + "_ks=$(st '%u %a %h' \"$kd\" \"$kf\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; _l1=${_ks%%\"$_nl\"*}; _l2=${_ks#*\"$_nl\"}; set -- $_l1; [ \"$1\" = \"$me\" ]; [ $((0$2 & 022)) -eq 0 ]; set -- $_l2; [ \"$1\" = \"$me\" ]; [ $((0$2 & 077)) -eq 0 ]; [ \"$3\" = 1 ]; k=$(_key_cat \"$kf\"); [ ${#k} -ge 32 ]; printf '%s\\0%s' \"$kf\" \"$k\"")

# Returns (values secret-or-nil key-path-or-nil err-or-nil)
# Establish or load the private per-user HMAC cache key and return both the secret and its file path.
# !caps: !exec
def xal_resolve_cache_secret_with_path():
    res = sys_exec(["/bin/sh", "-c", xal_cache_secret_script()], "")
    out = head(tail(res))
    nul = (bytes_find_byte(out, 0, 0) if al_num_eq(head(res), 0) else -1)
    if (al_num_eq(head(res), 0) and (nul > 0) and (al_wrap((al_len(out) - al_wrap((nul + 1)))) >= 32)):
        return (al_sub(out, al_wrap((nul + 1)), al_len(out)), al_sub(out, 0, nul), None)
    else:
        return (None, None, ("Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory): " + xal_tail_str(nth(2, res), 300)))

# Verify output ancestor permissions and create a private 0700 staging directory beside the final ELF path.
# !caps: (!fs !exec)
def xal_output_staging(path: str):
    dir = xal_path_dirname(path)
    check = ("set -eu; umask 077; " + xal_bsd_host_script() + xal_bsd_stat_script() + xal_bsd_realpath_script() + "directory=$(_rp_m \"$1\"); " + xal_sh_me_script() + xal_check_ancestors_script() + "[ -d \"$directory\" ] || _mkdir \"$directory\"; _mktemp -d \"$directory/.alien-xao.XXXXXXXX\"")
    res = sys_exec(["/bin/sh", "-c", check, "_", dir], "")
    out = head(tail(res))
    if ((not al_num_eq(head(res), 0)) or (al_len(out) < 2)):
        return (None, "Cannot stage XAO output under an untrusted or inaccessible directory")
    else:
        return (al_sub(out, 0, al_wrap((al_len(out) - 1))), None)

# Remove an empty staging directory via /bin/rmdir (falling back to /bin/rm -rf if files remain).
# !caps: !exec
def xal_rm_empty_stage(dir):
    if (al_truthy(dir) and (al_len(dir) > 0)):
        r = sys_exec(["/bin/rmdir", "--", dir], "")
        if al_num_eq(head(r), 0):
            return None
        else:
            return xal_rm_temp_dir(dir)
    else:
        return None

# Write the ELF64 bytes (mode 0755) into an existing trusted staging dir, rename them beside it and drop the stage.
# local
# !caps: (!fs !exec !try)
def xal_publish_from_staging(data: str, path: str, staging: str) -> bool:
    file = xal_path_join(staging, "elf")
    destination = xal_path_join(xal_path_dirname(staging), xal_path_basename(path))
    written = xa_try((lambda : bytes_write_file(data, file, 493)))
    published = (sys_rename(file, destination) if al_eq(al_at(written, 0), sym("ok")) else None)
    xal_rm_empty_stage(staging)
    return published

# Write the linked ELF64 executable (mode 0755) into a trusted staging dir and atomically rename it into place.
# !caps: (!fs !exec !try)
def xal_publish_elf(data: str, path: str) -> bool:
    staging, err = xal_output_staging(path)
    if al_truthy(err):
        return None
    else:
        return xal_publish_from_staging(data, path, staging)

# Publish a linked ELF64 binary using preflight-verified private dir (zero forks) or pre-created staging dir.
# !caps: (!fs !exec !try)
def xal_publish_elf_with_stage(data, path, stage_info):
    if (stage_info is None):
        return xal_publish_elf(data, path)
    elif al_eq(al_at(stage_info, 0), sym("priv")):
        odir = al_at(stage_info, 1)
        ts = al_at(stage_info, 2)
        base = xal_path_basename(path)
        dest = xal_path_join(odir, base)
        tmp = xal_path_join(odir, (".tmp_elf_" + ts + "_" + al_sub(xal_hash16(base), 0, 8)))
        written = xa_try((lambda : bytes_write_file(data, tmp, 493)))
        if (al_eq(al_at(written, 0), sym("ok")) and al_truthy(sys_rename(tmp, dest))):
            return True
        else:
            sys_unlink(tmp)
            return None
    else:
        return xal_publish_from_staging(data, path, al_at(stage_info, 1))

# Map a 4-bit nibble (0..15) to its lowercase hexadecimal digit string.
def xal_hex_ch(n: int) -> str:
    __xar_case_k = n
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
    elif al_equal(__xar_case_k, 7):
        return "7"
    elif al_equal(__xar_case_k, 8):
        return "8"
    elif al_equal(__xar_case_k, 9):
        return "9"
    elif al_equal(__xar_case_k, 10):
        return "a"
    elif al_equal(__xar_case_k, 11):
        return "b"
    elif al_equal(__xar_case_k, 12):
        return "c"
    elif al_equal(__xar_case_k, 13):
        return "d"
    elif al_equal(__xar_case_k, 14):
        return "e"
    else:
        return "f"

# Pack one byte's two lowercase hex digits into a little-endian 16-bit word.
# local
def xal_hex_pair_word(b: int) -> int:
    digits = "0123456789abcdef"
    hi = al_at(digits, (b >> 4))
    lo = al_at(digits, (b & 15))
    return (hi | al_wrap((lo << 8)))

# Encode pairs of digest bytes with a single string allocation per four hex digits.
# local
def xal_digest_hex_loop(d: str, i: int, n: int, acc: XalStrList) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        a = xal_hex_pair_word(al_at(d, i))
        b = xal_hex_pair_word(al_at(d, al_wrap((i + 1))))
        four = bytes_u32((a | al_wrap((b << 16))))
        return xal_digest_hex_loop(d, al_wrap((i + 2)), n, cons(four, acc))

# Compute the full 64-character lowercase SHA-256 hex digest of a byte string.
def xal_hash16(s: str) -> str:
    return xal_digest_hex_loop(sha256(s), 0, 32, None)

# Return the 8-hex-char prefix of a string's SHA-256 digest for compact artifact naming.
def xal_hash8(s: str) -> str:
    return xal_digest_hex_loop(sha256(s), 0, 4, None)

# SHA-256 over an unambiguous (u64 length-prefixed) encoding of the parts.
def xal_hash16_multi_loop(xs: XalStrList, acc: XalStrList) -> str:
    if (xs is None):
        return xal_hash16(bytes_concat(reverse(acc)))
    else:
        return xal_hash16_multi_loop(tail(xs), cons(head(xs), cons(bytes_u64(al_len(head(xs))), acc)))

# Compute a length-prefixed SHA-256 content identity over a list of byte strings.
def xal_hash16_multi(xs: XalStrList) -> str:
    return xal_hash16_multi_loop(xs, None)

# Hash a string with SHA-256 and return its lowercase hex digest.
def xal_sha256_hex(s: str) -> str:
    return xal_hash16(s)

# Encode a list of strings with '<len>:<bytes>\n' framing for unambiguous multi-part hashing.
def xal_frame_parts_loop(xs: XalStrList, acc: XalStrList) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        x = head(xs)
        return xal_frame_parts_loop(tail(xs), cons("\n", cons(x, cons(":", cons(str(al_len(x)), acc)))))

# Compute an unambiguous SHA-256 hex digest over framed multi-part inputs.
def xal_sha256_multi_hex(xs: XalStrList) -> str:
    return xal_sha256_hex(xal_frame_parts_loop(xs, None))

# Decode one ASCII hex digit byte to 0..15, or -1 if invalid.
def xal_hex_nib(c: int) -> int:
    if ((c >= 48) and (c <= 57)):
        return al_wrap((c - 48))
    elif ((c >= 97) and (c <= 102)):
        return al_wrap((c - 87))
    elif ((c >= 65) and (c <= 70)):
        return al_wrap((c - 55))
    else:
        return -1

# Decode the remaining (<8 hex chars) byte pairs at the end of a hex-encoded XAO1 section.
def xal_hex_dec_tail(s: str, i: int, end: int, acc: XalStrList):
    if (i >= end):
        return (bytes_concat(reverse(acc)), None)
    else:
        hi = xal_hex_nib(al_at(s, i))
        lo = xal_hex_nib(al_at(s, al_wrap((i + 1))))
        if ((hi < 0) or (lo < 0)):
            return (None, "Invalid hex digit")
        else:
            return xal_hex_dec_tail(s, al_wrap((i + 2)), end, cons(bytes_byte((al_wrap((hi << 4)) | lo)), acc))

# Fast-path decode 8 hex digits (4 bytes) per iteration into little-endian u32 chunks.
def xal_hex_dec_u32(s: str, i: int, lim: int, end: int, acc: XalStrList):
    if (i > lim):
        return xal_hex_dec_tail(s, i, end, acc)
    else:
        n0 = xal_hex_nib(al_at(s, i))
        n1 = xal_hex_nib(al_at(s, al_wrap((i + 1))))
        n2 = xal_hex_nib(al_at(s, al_wrap((i + 2))))
        n3 = xal_hex_nib(al_at(s, al_wrap((i + 3))))
        n4 = xal_hex_nib(al_at(s, al_wrap((i + 4))))
        n5 = xal_hex_nib(al_at(s, al_wrap((i + 5))))
        n6 = xal_hex_nib(al_at(s, al_wrap((i + 6))))
        n7 = xal_hex_nib(al_at(s, al_wrap((i + 7))))
        if ((((n0 | n1) | (n2 | n3)) | ((n4 | n5) | (n6 | n7))) < 0):
            return (None, "Invalid hex digit")
        else:
            b0 = (al_wrap((n0 << 4)) | n1)
            b1 = (al_wrap((n2 << 4)) | n3)
            b2 = (al_wrap((n4 << 4)) | n5)
            b3 = (al_wrap((n6 << 4)) | n7)
            w = (b0 | (al_wrap((b1 << 8)) | (al_wrap((b2 << 16)) | al_wrap((b3 << 24)))))
            return xal_hex_dec_u32(s, al_wrap((i + 8)), lim, end, cons(bytes_u32(w), acc))

# Decode an even-length hex slice [start, end) into raw section bytes.
def xal_hex_decode(s: str, start: int, end: int):
    len_2 = al_wrap((end - start))
    if al_num_eq(len_2, 0):
        return ("", None)
    elif (not al_num_eq((len_2 & 1), 0)):
        return (None, "Odd-length hex string")
    else:
        return xal_hex_dec_u32(s, start, al_wrap((end - 8)), end, None)

# Tail-recursively encode raw section bytes into lowercase hexadecimal.
def xal_hex_enc_loop(s: str, i: int, n: int, acc: XalStrList) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        b = al_at(s, i)
        return xal_hex_enc_loop(s, al_wrap((i + 1)), n, cons(xal_hex_ch((b & 15)), cons(xal_hex_ch((b >> 4)), acc)))

# Encode a binary string into lowercase hexadecimal for XAO1 ASCII serialization.
def xal_hex_encode(s: str) -> str:
    return xal_hex_enc_loop(s, 0, al_len(s), None)

# Parse unsigned decimal digits within a slice, guarding against fixnum overflow.
def xal_parse_int_digits(s: str, i: int, end: int, acc: int):
    if (i >= end):
        return (acc, True)
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            if (acc > 100000000000000):
                return (0, None)
            else:
                return xal_parse_int_digits(s, al_wrap((i + 1)), end, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        else:
            return (0, None)

# Parse an optional-sign decimal integer directly from a string slice without allocating substrings.
def xal_parse_int_slice(s: str, start: int, end: int):
    if (start >= end):
        return (0, None)
    elif al_num_eq(al_at(s, start), 45):
        if al_num_eq(al_wrap((start + 1)), end):
            return (0, None)
        else:
            v, ok = xal_parse_int_digits(s, al_wrap((start + 1)), end, 0)
            if al_truthy(ok):
                return (al_wrap((0 - v)), True)
            else:
                return (0, None)
    else:
        return xal_parse_int_digits(s, start, end, 0)

# Parse an unsigned non-negative decimal integer from a string slice (rejecting '-' including '-0').
def xal_parse_uint_slice(s: str, start: int, end: int):
    if (start >= end):
        return (0, None)
    else:
        return xal_parse_int_digits(s, start, end, 0)

# Check that every byte in [i, end) is an ASCII decimal digit.
def xal_all_digits_slice(s: str, i: int, end: int) -> bool:
    if (i >= end):
        return True
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xal_all_digits_slice(s, al_wrap((i + 1)), end)
        else:
            return None

# Test whether slice [start, end) syntactically represents an optional-sign decimal integer.
def xal_is_int_slice(s: str, start: int, end: int) -> bool:
    if (start >= end):
        return None
    elif al_num_eq(al_at(s, start), 45):
        return (xal_all_digits_slice(s, al_wrap((start + 1)), end) if (al_wrap((start + 1)) < end) else None)
    else:
        return xal_all_digits_slice(s, start, end)

# Parse unsigned decimal digits up to the signed 61-bit fixnum maximum for capability/uniqueness masks.
def xal_parse_u60_digits(s: str, i: int, end: int, acc: int):
    if (i >= end):
        return (acc, True)
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return (0, None)
            else:
                return xal_parse_u60_digits(s, al_wrap((i + 1)), end, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return (0, None)

# Parse a non-negative 60-bit mask integer directly from a string slice.
def xal_parse_u60_slice(s: str, start: int, end: int):
    if (start >= end):
        return (0, None)
    else:
        return xal_parse_u60_digits(s, start, end, 0)

# Detect whether obj-id uses the per-unit local symbol prefix ('o..._') separating private symbols from globals.
def xal_obj_has_local_pfx(obj_id: str) -> bool:
    n = al_len(obj_id)
    return (
        al_bool((n >= 3)) and
        (
            al_bool((not al_equal(obj_id, "_runtime"))) and
            (
                al_bool(al_num_eq(al_at(obj_id, 0), 111)) and
                al_bool(al_num_eq(al_at(obj_id, al_wrap((n - 1))), 95))
            )
        )
    )

# Check whether a symbol name ends with '_body' (used to identify internal tail-entry labels).
def xal_body_suffix_p(sym_2: str) -> bool:
    n = al_len(sym_2)
    return (string_eq_at(sym_2, al_wrap((n - 5)), "_body") if (n >= 5) else None)

# Every compiler-emitted public function has a corresponding closure.
# Older XAO1 compilers also emitted tail entries under xfn:*_body.
def xal_body_name_closures(defs: list[XalStrIntPair], acc: XalStrSet) -> XalStrSet:
    if (defs is None):
        return acc
    else:
        sym_2 = head(head(defs))
        return xal_body_name_closures(tail(defs), (
            map_put(acc, sym_2, True)
            if (al_truthy(string_eq_at(sym_2, 0, "xclo:")) and al_truthy(xal_body_suffix_p(sym_2)))
            else acc
        ))

# Test whether a symbol belongs exclusively to this object unit via its obj-id prefix.
def xal_is_private_sym(sym_2: str, obj_id: str, has_pfx: bool) -> bool:
    return (string_eq_at(sym_2, 0, obj_id) if al_truthy(has_pfx) else None)

# Identify unit-private .text labels (xbody:* and unexported xfn:*_body tail entries).
def xal_is_private_text_sym(sym_2: str, body_closures: XalStrSet) -> bool:
    return al_or(
        string_eq_at(sym_2, 0, "xbody:"),
        lambda: (
            (
                al_bool((not (("xclo:" + xal_slice_opt(sym_2, 4, al_len(sym_2))) in body_closures)))
                if al_truthy(xal_body_suffix_p(sym_2))
                else None
            )
            if al_truthy(string_eq_at(sym_2, 0, "xfn:"))
            else None
        )
    )

# Split defs into (global-defs-bin, updated-loc-map) where loc-map[sym] = 0x80000000 | (sec<<29) | off
def xal_split_defs_loop(defs: list[XalStrIntPair], obj_id: str, has_pfx: bool, sec: int, sec_len: int, loc_map: XalIntMap, body_closures, gacc: XalStrList) -> list[Any]:
    if (defs is None):
        return [("" if (gacc is None) else bytes_concat(reverse(gacc))), loc_map]
    else:
        d = head(defs)
        sym_2 = head(d)
        off = tail(d)
        if ((off < 0) or
            (off > sec_len) or
            (off >= 536870912) or
            ((al_num_eq(sec, 1) or al_num_eq(sec, 2)) and al_num_eq(sec_len, 0))):
            raise RuntimeError(("Object " + obj_id + ": def " + sym_2 + " offset " + str(off) + " out of range"))
        elif (al_truthy(xal_is_private_sym(sym_2, obj_id, has_pfx)) or
            (al_num_eq(sec, 0) and al_truthy(xal_is_private_text_sym(sym_2, body_closures)))):
            code = (2147483648 | (al_wrap((sec << 29)) | off))
            return xal_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, map_put(loc_map, sym_2, code), body_closures, gacc)
        else:
            return xal_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, loc_map, body_closures, cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(off), gacc))))

# Partition section definitions into packed global defs binary and a local target-code map.
def xal_split_defs(defs: list[XalStrIntPair], obj_id: str, has_pfx: bool, sec: int, sec_len: int, loc_map: XalIntMap, body_closures):
    r = xal_split_defs_loop(defs, obj_id, has_pfx, sec, sec_len, loc_map, body_closures, None)
    return (al_at(r, 0), al_at(r, 1))

# Split cdata defs into (other-global-defs-bin, xclo-defs-bin, updated-loc-map, local-xclo-map)
def xal_split_cdata_defs_loop(defs: list[XalStrIntPair], obj_id: str, has_pfx: bool, clen: int, loc_map: XalIntMap, xclo_map: XalIntMap, gacc: XalStrList, xacc: XalStrList) -> list[Any]:
    if (defs is None):
        return [
            ("" if (gacc is None) else bytes_concat(reverse(gacc))),
            ("" if (xacc is None) else bytes_concat(reverse(xacc))),
            loc_map,
            xclo_map
        ]
    else:
        d = head(defs)
        sym_2 = head(d)
        off = tail(d)
        if ((off < 0) or (off > clen) or (off >= 536870912) or al_num_eq(clen, 0)):
            raise RuntimeError(("Object " + obj_id + ": CDATA_DEF " + sym_2 + " offset " + str(off) + " out of range"))
        elif al_truthy(xal_is_private_sym(sym_2, obj_id, has_pfx)):
            code = (2147483648 | (1610612736 | off))
            return xal_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, map_put(loc_map, sym_2, code), xclo_map, gacc, xacc)
        elif ((al_len(sym_2) >= 5) and al_truthy(string_eq_at(sym_2, 0, "xclo:"))):
            return xal_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, map_put(xclo_map, sym_2, off), gacc, cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(off), xacc))))
        else:
            return xal_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, xclo_map, cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(off), gacc))), xacc)

# Partition .cdata defs into global defs, deferred xclo:* closure defs, and unit-local offset maps.
def xal_split_cdata_defs(defs: list[XalStrIntPair], meta: list[Any], loc_map: XalIntMap):
    r = xal_split_cdata_defs_loop(defs, al_at(meta, 0), al_at(meta, 1), al_at(meta, 2), loc_map, {}, None, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Resolve relocations against local target codes or intern external symbol names into dense indices.
def xal_intern_rels_loop(rels: list[XalIntStrPair], loc_map: XalIntMap, smap: XalIntMap, srev: XalStrList, cnt: int, out: list[XalIntPair]) -> list[Any]:
    if (rels is None):
        return [reverse(out), smap, srev, cnt]
    else:
        r = head(rels)
        off = head(r)
        sym_2 = tail(r)
        lv = loc_map.get(sym_2)
        if al_truthy(lv):
            return xal_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, lv), out))
        else:
            sv = smap.get(sym_2)
            if al_truthy(sv):
                return xal_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, sv), out))
            else:
                return xal_intern_rels_loop(tail(rels), loc_map, map_put(smap, sym_2, cnt), cons(sym_2, srev), al_wrap((cnt + 1)), cons(cons(off, cnt), out))

# Intern a section's relocations into local target codes and external symbol table indices.
def xal_intern_rels(rels: list[XalIntStrPair], loc_map: XalIntMap, smap: XalIntMap, srev: XalStrList, cnt: int):
    r = xal_intern_rels_loop(rels, loc_map, smap, srev, cnt, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Serialize sorted (offset . target_code) relocation pairs into packed 8-byte binary records.
def xal_pack_rel_pairs_loop(rps: list[XalIntPair], acc: XalStrList) -> str:
    if (rps is None):
        return bytes_concat(reverse(acc))
    else:
        p = head(rps)
        return xal_pack_rel_pairs_loop(tail(rps), cons(bytes_u32(tail(p)), cons(bytes_u32(head(p)), acc)))

# Sort x86-64 relocations by offset and pack them into the XAO7 binary relocation table.
def xal_pack_rel_pairs(rps: list[XalIntPair]) -> str:
    if (rps is None):
        return ""
    else:
        return xal_pack_rel_pairs_loop(xal_sort_by_car_fx(rps), None)

# Pair each AArch64 relocation with its low 29-bit byte offset so sorting ignores the 3-bit kind tag.
def xal_tag_off29[V](rps: list[tuple[int, V]], acc: list[tuple[int, tuple[int, V]]]) -> list[tuple[int, tuple[int, V]]]:
    if (rps is None):
        return reverse(acc)
    else:
        p = head(rps)
        return xal_tag_off29(tail(rps), cons(cons((head(p) & 536870911), p), acc))

# Strip temporary 29-bit sort keys after ordering AArch64 relocations by byte offset.
def xal_untag_rel_pairs[V](tagged: list[tuple[int, V]], acc: list[V]) -> list[V]:
    if (tagged is None):
        return reverse(acc)
    else:
        return xal_untag_rel_pairs(tail(tagged), cons(tail(head(tagged)), acc))

# Sort AArch64 relocations by low-29-bit offset and pack them into the XAO7 relocation table.
def xal_pack_rel_pairs_a64(rps: list[XalIntPair]) -> str:
    if (rps is None):
        return ""
    else:
        return xal_pack_rel_pairs_loop(xal_untag_rel_pairs(xal_sort_by_car_fx(xal_tag_off29(rps, None)), None), None)

# Serialize interned external symbol names into u32-length-prefixed binary records.
def xal_pack_syms_loop(syms: XalStrList, acc: XalStrList) -> str:
    if (syms is None):
        return bytes_concat(reverse(acc))
    else:
        s = head(syms)
        return xal_pack_syms_loop(tail(syms), cons(s, cons(bytes_u32(al_len(s)), acc)))

# Parse an '@cdata+<off>' reference into a validated .cdata byte offset (or nil if sym is not an @cdata+ token).
def xal_parse_cdata_ref(sym_2: str, clen: int, need: int):
    if ((al_len(sym_2) >= 7) and al_truthy(string_eq_at(sym_2, 0, "@cdata+"))):
        off, ok = xal_parse_int_slice(sym_2, 7, al_len(sym_2))
        if (al_truthy(ok) and (off >= 0) and (al_wrap((off + need)) <= clen)):
            return off
        else:
            raise RuntimeError(("Malformed @cdata offset: " + sym_2))
    else:
        return None

# Pack EXPORT entries, replacing local xclo/cstr symbols (and @cdata+<off> refs) with validated direct .cdata offsets.
def xal_pack_exports_loop(exps: XalVecList, loc_map: XalIntMap, xclo_map: XalIntMap, clen: int, acc: XalStrList) -> str:
    if (exps is None):
        return bytes_concat(reverse(acc))
    else:
        e = head(exps)
        fn = al_at(e, 0)
        clo = al_at(e, 1)
        cstr = al_at(e, 2)
        ar = al_at(e, 3)
        a0 = cons(fn, cons(bytes_u32(al_len(fn)), acc))
        xoff0 = xal_parse_cdata_ref(clo, clen, 16)
        xoff = (xclo_map.get(clo) if (xoff0 is None) else xoff0)
        a1 = (cons(clo, cons(bytes_u32(al_len(clo)), cons(bytes_u32(4294967295), a0))) if (xoff is None) else (cons(bytes_u32(xoff), a0) if ((xoff >= 0) and (al_wrap((xoff + 16)) <= clen)) else raise_err(("Malformed EXPORT local closure offset: " + clo))))
        coff0 = xal_parse_cdata_ref(cstr, clen, 8)
        lv = (loc_map.get(cstr) if (coff0 is None) else None)
        if (not (coff0 is None)):
            return xal_pack_exports_loop(tail(exps), loc_map, xclo_map, clen, cons(bytes_u32(ar), cons(bytes_u32(coff0), a1)))
        elif (al_truthy(lv) and al_num_eq(((lv >> 29) & 3), 3)):
            coff = (lv & 536870911)
            if ((coff >= 0) and (al_wrap((coff + 8)) <= clen)):
                return xal_pack_exports_loop(tail(exps), loc_map, xclo_map, clen, cons(bytes_u32(ar), cons(bytes_u32(coff), a1)))
            else:
                raise RuntimeError(("Malformed EXPORT local cstring offset: " + cstr))
        else:
            return xal_pack_exports_loop(tail(exps), loc_map, xclo_map, clen, cons(bytes_u32(ar), cons(cstr, cons(bytes_u32(al_len(cstr)), cons(bytes_u32(4294967295), a1)))))

# Check whether a .text definition list defines '_start', identifying the runtime object.
def xal_has_start_def(defs: list[XalStrIntPair]) -> bool:
    if (defs is None):
        return None
    elif al_equal(caar(defs), "_start"):
        return True
    else:
        return xal_has_start_def(tail(defs))

# Serialize a sorted string->u64 map into packed binary [u32 slen, name, u64 val] entries.
def xal_pack_u64_map_loop(keys: XalStrList, mp: XalIntMap, acc: XalStrList) -> str:
    if (keys is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        k = head(keys)
        return xal_pack_u64_map_loop(tail(keys), mp, cons(bytes_u64(al_map_get_or(mp, k, 0)), cons(k, cons(bytes_u32(al_len(k)), acc))))

# Deterministically pack a uniqueness or capability bitmask map into canonical XAO7 binary form.
def xal_pack_u64_map(mp: XalIntMap) -> str:
    keys = map_keys(mp)
    if (keys is None):
        return ""
    else:
        return xal_pack_u64_map_loop(xal_sort_str_list(keys), mp, None)

# Tail-recursively unpack [u32 slen, name, u64 val] entries into a HAMT map.
def xal_unpack_u64_map_loop(bin: str, pos: int, n: int, mp: XalIntMap) -> XalIntMap:
    if (pos >= n):
        return mp
    else:
        nm, p1 = xal_read_str_at(bin, pos)
        val = xal_read_u64_at(bin, p1)
        return xal_unpack_u64_map_loop(bin, al_wrap((p1 + 8)), n, map_put(mp, nm, val))

# Unpack a binary uniqueness or capability bitmask table from an XAO7 object.
def xal_unpack_u64_map(bin: str) -> XalIntMap:
    if al_num_eq(al_len(bin), 0):
        return {}
    else:
        return xal_unpack_u64_map_loop(bin, 0, al_len(bin), {})

# Build a lookup map from every .cdata label to its local byte offset for compact XAO7 BTBL packing.
def xal_build_cdata_off_map(defs: list[XalStrIntPair], mp: XalIntMap) -> XalIntMap:
    if (defs is None):
        return mp
    else:
        d = head(defs)
        return xal_build_cdata_off_map(tail(defs), map_put(mp, head(d), tail(d)))

# Pack one BTBL closure or cstring field as a direct .cdata u32 offset (rejecting out-of-bounds local defs) or external symbol name.
def xal_pack_btbl_field(sym_2: str, cmap: XalIntMap, clen: int, need: int, acc: XalStrList) -> XalStrList:
    if ((al_len(sym_2) >= 7) and al_truthy(string_eq_at(sym_2, 0, "@cdata+"))):
        off, ok = xal_parse_int_slice(sym_2, 7, al_len(sym_2))
        if (al_truthy(ok) and (off >= 0) and (al_wrap((off + need)) <= clen)):
            return cons(bytes_u32(off), acc)
        else:
            raise RuntimeError(("Malformed BTBL @cdata offset: " + sym_2))
    else:
        off = cmap.get(sym_2)
        if (not (off is None)):
            if ((off >= 0) and (al_wrap((off + need)) <= clen)):
                return cons(bytes_u32(off), acc)
            else:
                raise RuntimeError(("Malformed BTBL local .cdata offset: " + sym_2))
        else:
            return cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(4294967295), acc)))

# Pack BTBL (clo . cstr) pairs into compact XAO7 binary records.
def xal_pack_btbl_loop(btbl: list[XalStrPair], cmap: XalIntMap, clen: int, acc: XalStrList) -> str:
    if (btbl is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        e = head(btbl)
        __th_1 = acc
        __th_2 = xal_pack_btbl_field(head(e), cmap, clen, 16, __th_1)
        __th_3 = xal_pack_btbl_field(tail(e), cmap, clen, 1, __th_2)
        return xal_pack_btbl_loop(tail(btbl), cmap, clen, __th_3)

# Assemble the 25-slot packed XaoObject vector from raw parsed sections, pre-resolving local relocs, exports, and BTBL.
def xal_build_obj_full(obj_id: str, init_sym, is_rt: bool, text_b: str, text_defs: list[XalStrIntPair], text_rel32: list[XalIntStrPair], gdata_b: str, gdata_defs: list[XalStrIntPair], mdata_b: str, mdata_defs: list[XalStrIntPair], cdata_b: str, cdata_defs: list[XalStrIntPair], cdata_rel64: list[XalIntStrPair], exports: XalVecList, is_a64: bool, btbl: list[XalStrPair], user_text_end) -> list[Any]:
    rt = (
        is_rt
        if al_truthy(is_rt)
        else (
            True
            if al_equal(obj_id, "_runtime")
            else (
                True
                if al_equal(obj_id, "rt")
                else (True if al_equal(obj_id, "runtime") else xal_has_start_def(text_defs))
            )
        )
    )
    has_pfx = (xal_obj_has_local_pfx(obj_id) if (not al_truthy(rt)) else None)
    clen = al_len(cdata_b)
    cmap = ({} if (btbl is None) else xal_build_cdata_off_map(cdata_defs, {}))
    return xal_binds((td_bin(lm1)(xal_split_defs(text_defs, obj_id, has_pfx, 0, al_len(text_b), {}, xal_body_name_closures(cdata_defs, {}))))(
        gd_bin(lm2)(xal_split_defs(gdata_defs, obj_id, has_pfx, 1, al_len(gdata_b), lm1, None)),
        md_bin(lm3)(xal_split_defs(mdata_defs, obj_id, has_pfx, 2, al_len(mdata_b), lm2, None)),
        (cd_bin(xc_bin, lm4, xclo_map))(xal_split_cdata_defs(cdata_defs, [obj_id, has_pfx, clen], lm3)),
        (tr_idx(smap1, srev1, cnt1))(xal_intern_rels(text_rel32, lm4, {}, None, 0)),
        (cr_idx(_smap2, srev2, _cnt2))(xal_intern_rels(cdata_rel64, lm4, smap1, srev1, cnt1))
    ), [
        obj_id,
        init_sym,
        rt,
        text_b,
        gdata_b,
        mdata_b,
        cdata_b,
        td_bin,
        gd_bin,
        md_bin,
        cd_bin,
        (xal_pack_rel_pairs_a64(tr_idx) if al_truthy(is_a64) else xal_pack_rel_pairs(tr_idx)),
        xal_pack_rel_pairs(cr_idx),
        ("" if (srev2 is None) else xal_pack_syms_loop(reverse(srev2), None)),
        ("" if (exports is None) else xal_pack_exports_loop(exports, lm4, xclo_map, clen, None)),
        xc_bin,
        "",
        "",
        "",
        "",
        None,
        None,
        (True if al_truthy(is_a64) else None),
        ("" if (btbl is None) else xal_pack_btbl_loop(btbl, cmap, clen, None)),
        user_text_end,
        "",
        ""
    ])

# Assemble a 25-slot packed XaoObject vector with no BTBL or user-text-end metadata.
def xal_build_obj_arch(obj_id: str, init_sym, is_rt: bool, text_b: str, text_defs: list[XalStrIntPair], text_rel32: list[XalIntStrPair], gdata_b: str, gdata_defs: list[XalStrIntPair], mdata_b: str, mdata_defs: list[XalStrIntPair], cdata_b: str, cdata_defs: list[XalStrIntPair], cdata_rel64: list[XalIntStrPair], exports: XalVecList, is_a64: bool) -> list[Any]:
    return xal_build_obj_full(obj_id, init_sym, is_rt, text_b, text_defs, text_rel32, gdata_b, gdata_defs, mdata_b, mdata_defs, cdata_b, cdata_defs, cdata_rel64, exports, is_a64, None, None)

# Assemble an x86-64 XaoObject vector from raw parsed XAO1 sections.
def xal_build_obj(obj_id: str, init_sym, is_rt: bool, text_b: str, text_defs: list[XalStrIntPair], text_rel32: list[XalIntStrPair], gdata_b: str, gdata_defs: list[XalStrIntPair], mdata_b: str, mdata_defs: list[XalStrIntPair], cdata_b: str, cdata_defs: list[XalStrIntPair], cdata_rel64: list[XalIntStrPair], exports: XalVecList) -> list[Any]:
    return xal_build_obj_full(obj_id, init_sym, is_rt, text_b, text_defs, text_rel32, gdata_b, gdata_defs, mdata_b, mdata_defs, cdata_b, cdata_defs, cdata_rel64, exports, None, None, None)

# XAO7 wire section names in header order (the section bytes follow the 92-byte header in the same order).
# local
def xal_xao7_sec_names() -> XalStrList:
    return [
        "obj_id",
        "init_sym",
        "text",
        "gdata",
        "mdata",
        "cdata",
        "text_defs",
        "gdata_defs",
        "mdata_defs",
        "cdata_defs",
        "text_rel32",
        "cdata_rel64",
        "rel_syms",
        "exports",
        "xclo_defs",
        "uexp",
        "uchk",
        "cexp",
        "cchk",
        "btbl"
    ]

# Collect slots [i, end) of v in order in front of tail.
# local
def xal_vec_slots(v: list[Any], i: int, end: int, tail_2) -> list[Any]:
    if (i >= end):
        return tail_2
    else:
        return xal_vec_slots(v, i, al_wrap((end - 1)), cons(al_at(v, al_wrap((end - 1))), tail_2))

# Prepend the u32 length word of every section (in reverse order) to acc.
# local
def xal_u32_lens_rev(xs: XalStrList, acc: XalStrList) -> XalStrList:
    if (xs is None):
        return acc
    else:
        return xal_u32_lens_rev(tail(xs), cons(bytes_u32(al_len(head(xs))), acc))

# XAO2 (wire magic "XAO7" with pre-resolved local relocs, local export clo/cstr offsets, lazy xclo defs, !unique & effect cap tables, arch flag, BTBL & user_text_end)
def xal_encode_xao2(obj: list[Any]) -> str:
    init_sym = al_at(obj, 1)
    is_a64 = al_vec_get_or(obj, 22, None)
    flags = ((1 if al_truthy(al_at(obj, 2)) else 0) | ((2 if al_truthy(init_sym) else 0) | ((4 if al_truthy(al_at(obj, 20)) else 0) | ((8 if al_truthy(al_at(obj, 21)) else 0) | (16 if al_truthy(is_a64) else 0)))))
    secs = cons(
        al_at(obj, 0),
        cons((init_sym if al_truthy(init_sym) else ""), xal_vec_slots(obj, 3, 20, [xal_obj_btbl(obj)]))
    )
    ute = (al_at(obj, 24) if (al_len(obj) > 24) else None)
    ute_u32 = (4294967295 if (ute is None) else ute)
    be = xal_t18c_obj_bexp(obj)
    bc = xal_t18c_obj_bchk(obj)
    is8 = (al_bool((al_len(be) > 0)) or al_bool((al_len(bc) > 0)))
    secs8 = (xal_rev_append(reverse(secs), [be, bc]) if al_truthy(is8) else secs)
    return bytes_concat(
        cons(
            ("XAO8" if al_truthy(is8) else "XAO7"),
            cons(
                bytes_u32(flags),
                xal_rev_append(xal_u32_lens_rev(secs8, None), cons(bytes_u32(ute_u32), secs8))
            )
        )
    )

# Return the next packed BTBL/EXPORT field offset, or -1 for truncated or out-of-bounds data.
def xal_btbl_field_end(bin: str, pos: int, n: int, clen: int, need: int) -> int:
    p1 = al_wrap((pos + 4))
    if (p1 > n):
        return -1
    else:
        off = bytes_u32_at(bin, pos)
        if al_num_eq(off, 4294967295):
            p2 = al_wrap((p1 + 4))
            if (p2 > n):
                return -1
            else:
                slen = bytes_u32_at(bin, p1)
                if ((slen > 268435456) or (slen > al_wrap((n - p2)))):
                    return -1
                else:
                    return al_wrap((p2 + slen))
        elif (al_wrap((off + need)) <= clen):
            return p1
        else:
            return -1

# Validate packed BTBL framing and local .cdata bounds before exposing an XAO7 payload.
def xal_validate_btbl_bin(bin: str, pos: int, n: int, clen: int) -> bool:
    if al_num_eq(pos, n):
        return True
    elif (al_wrap((pos + 8)) > n):
        return None
    else:
        clo = bytes_u32_at(bin, pos)
        name = bytes_u32_at(bin, al_wrap((pos + 4)))
        if ((not al_num_eq(clo, 4294967295)) and (not al_num_eq(name, 4294967295))):
            return (
                (xal_validate_btbl_bin(bin, al_wrap((pos + 8)), n, clen) if (name < clen) else None)
                if (al_wrap((clo + 16)) <= clen)
                else None
            )
        else:
            p1 = xal_btbl_field_end(bin, pos, n, clen, 16)
            if (p1 < 0):
                return None
            else:
                p2 = xal_btbl_field_end(bin, p1, n, clen, 1)
                return (xal_validate_btbl_bin(bin, p2, n, clen) if (p2 >= 0) else None)

# Accept only CAP_CHECKED masks built from defined capability bits (0..9 = 1023) plus optional verified
# effect-poly closure bit 16, which is meaningless without a non-zero capability mask. BigInt-safe range
# guards run first so a forged 64-bit word can never reach `fxand`.
def xal_cchk_mask_valid_p(v) -> bool:
    return (
        al_bool((v >= 0)) and
        (
            al_bool((v <= 131071)) and
            (
                al_bool(al_num_eq((v & 66559), v)) and
                (al_bool(al_num_eq((v & 65536), 0)) or al_bool(((v & 1023) > 0)))
            )
        )
    )

# Walk a packed CAP_CHECKED section ([u32 slen, name, u64 cmask]*) rejecting bad framing, a non-zero mask
# high word, and any mask bit the linker never validated, so a stale or forged .xao2 cannot smuggle one in.
def xal_validate_cchk_bin(bin: str, pos: int, end: int) -> bool:
    if (pos >= end):
        return al_bool(al_num_eq(pos, end))
    elif (al_wrap((pos + 4)) > end):
        return None
    else:
        slen = bytes_u32_at(bin, pos)
        if ((slen > 268435456) or (slen > al_wrap((end - al_wrap((pos + 4)))))):
            return None
        else:
            vpos = al_wrap((al_wrap((pos + 4)) + slen))
            npos = al_wrap((vpos + 8))
            if (npos > end):
                return None
            else:
                return (
                    (
                        xal_validate_cchk_bin(bin, npos, end)
                        if al_truthy(xal_cchk_mask_valid_p(bytes_u32_at(bin, vpos)))
                        else None
                    )
                    if al_num_eq(bytes_u32_at(bin, al_wrap((vpos + 4))), 0)
                    else None
                )

# Bound-check each u32 section length of the XAO7 header from hpos, returning the 21 section start offsets
# p0..p20 (p20 is the end of the last section) as a vector.
# local
def xal_xao7_bounds(raw: str, names: XalStrList, hpos: int, pos: int, acc: XalIntList) -> list[Any]:
    if (names is None):
        return vec(*(reverse(cons(pos, acc))))
    else:
        return xal_xao7_bounds(raw, tail(names), al_wrap((hpos + 4)), al_wrap((pos + xal_check_sec_len(bytes_u32_at(raw, hpos), head(names)))), cons(pos, acc))

# Slice XAO7 sections [i, end) out of raw by their start offsets pv, in order, in front of tail.
# local
def xal_xao7_slices(raw: str, pv: list[Any], i: int, end: int, tail_2) -> list[Any]:
    if (i >= end):
        return tail_2
    else:
        return xal_xao7_slices(raw, pv, i, al_wrap((end - 1)), cons(xal_slice_opt(raw, al_at(pv, al_wrap((end - 1))), al_at(pv, end)), tail_2))

# Validate packed `[u32 off, u32 slen, sym]*` definition table framing and optional max-offset bound (`max-off < 0` skips).
# local
def xal_validate_defs_bin(bin: str, pos: int, end: int, max_off: int) -> bool:
    if (pos >= end):
        return al_bool(al_num_eq(pos, end))
    elif (al_wrap((pos + 8)) > end):
        return None
    else:
        off = bytes_u32_at(bin, pos)
        slen = bytes_u32_at(bin, al_wrap((pos + 4)))
        if (((max_off >= 0) and (off > max_off)) or
            (slen > 268435456) or
            (slen > al_wrap((end - al_wrap((pos + 8)))))):
            return None
        else:
            return xal_validate_defs_bin(bin, al_wrap((al_wrap((pos + 8)) + slen)), end, max_off)

# Validate packed `[u32 slen, sym]*` string table framing (`rel_syms`), returning entry count or -1 if malformed.
# local
def xal_count_syms_bin(bin: str, pos: int, end: int, cnt: int) -> int:
    if (pos >= end):
        if al_num_eq(pos, end):
            return cnt
        else:
            return -1
    elif (al_wrap((pos + 4)) > end):
        return -1
    else:
        slen = bytes_u32_at(bin, pos)
        if ((slen > 268435456) or (slen > al_wrap((end - al_wrap((pos + 4)))))):
            return -1
        else:
            return xal_count_syms_bin(bin, al_wrap((al_wrap((pos + 4)) + slen)), end, al_wrap((cnt + 1)))

# Validate packed EXPORT records (`[u32 fnlen, fn, clo-field, cstr-field, u32 arity]*`) and local .cdata bounds.
# local
def xal_validate_exports_bin(bin: str, pos: int, end: int, clen: int) -> bool:
    if (pos >= end):
        return al_bool(al_num_eq(pos, end))
    elif (al_wrap((pos + 4)) > end):
        return None
    else:
        fnlen = bytes_u32_at(bin, pos)
        if ((fnlen > 268435456) or (fnlen > al_wrap((end - al_wrap((pos + 4)))))):
            return None
        else:
            p1 = al_wrap((al_wrap((pos + 4)) + fnlen))
            p2 = xal_btbl_field_end(bin, p1, end, clen, 16)
            if (p2 < 0):
                return None
            else:
                p3 = xal_btbl_field_end(bin, p2, end, clen, 8)
                return (
                    (
                        xal_validate_exports_bin(bin, al_wrap((p3 + 4)), end, clen)
                        if (al_wrap((p3 + 4)) <= end)
                        else None
                    )
                    if (p3 >= 0)
                    else None
                )

# Validate packed relocation records (`[u32 off, u32 tc]*`): patch site bounds, local section bounds, and ext sym index.
# local
def xal_validate_rels_bin(bin: str, pos: int, end: int, sec_lens: list[int], nsyms: int, is_text: bool, is_a64: bool) -> bool:
    if (pos >= end):
        return al_bool(al_num_eq(pos, end))
    elif (al_wrap((pos + 8)) > end):
        return None
    else:
        raw_off = bytes_u32_at(bin, pos)
        tc = bytes_u32_at(bin, al_wrap((pos + 4)))
        site_ok = ((
            lambda kind:
                (
                    lambda off:
                        (
                            lambda sz:
                                (
                                    al_bool((kind <= 3)) and
                                    (
                                        (al_bool(al_num_eq(kind, 3)) or al_bool(al_num_eq((off & 3), 0))) and
                                        al_bool((al_wrap((off + sz)) <= al_at(sec_lens, 0)))
                                    )
                                )
                        )((8 if (kind >= 2) else 4))
                )((raw_off & 536870911))
        )((raw_off >> 29)) if (al_truthy(is_text) and al_truthy(is_a64)) else (al_bool((al_wrap((raw_off + 4)) <= al_at(sec_lens, 0))) if al_truthy(is_text) else al_bool((al_wrap((raw_off + 8)) <= al_at(sec_lens, 3)))))
        tgt_ok = (
            al_bool(((tc & 536870911) <= al_at(sec_lens, ((tc >> 29) & 3))))
            if (tc >= 2147483648)
            else al_bool((tc < nsyms))
        )
        return (
            (
                xal_validate_rels_bin(bin, al_wrap((pos + 8)), end, sec_lens, nsyms, is_text, is_a64)
                if al_truthy(tgt_ok)
                else None
            )
            if al_truthy(site_ok)
            else None
        )

# Validate packed `[u32 slen, name, u64 val]*` metadata table framing (`uexp`, `uchk`, `cexp`).
# local
def xal_validate_u64_tbl_bin(bin: str, pos: int, end: int) -> bool:
    if (pos >= end):
        return al_bool(al_num_eq(pos, end))
    elif (al_wrap((pos + 4)) > end):
        return None
    else:
        slen = bytes_u32_at(bin, pos)
        if ((slen > 268435456) or (al_wrap((slen + 8)) > al_wrap((end - al_wrap((pos + 4)))))):
            return None
        else:
            return xal_validate_u64_tbl_bin(bin, al_wrap((al_wrap((pos + 12)) + slen)), end)

# Validate XAO7 / XAO8 magic, section lengths, user_text_end, and alignment, and slice a cached binary into a 27-slot
# XaoObject. An `XAO8` object (Wave-T18) carries two more sections, the borrow masks `bexp` / `bchk` (slots 25 and
# 26); an `XAO7` object decodes with both empty.
def xal_decode_xao2(raw: str):
    n = al_len(raw)
    is8 = xal_t18c_xao8_p(raw)
    hdr = (100 if al_truthy(is8) else 92)
    last = (22 if al_truthy(is8) else 20)
    if ((n < hdr) or (not (al_truthy(is8) or al_truthy(string_eq_at(raw, 0, "XAO7"))))):
        raise RuntimeError("Invalid XAO7 magic or truncated header")
    else:
        flags = bytes_u32_at(raw, 4)
        is_a64 = al_bool((not al_num_eq((flags & 16), 0)))
        pv = xal_xao7_bounds(raw, (xal_t18c_xao8_sec_names() if al_truthy(is8) else xal_xao7_sec_names()), 8, hdr, None)
        l_id = al_wrap((al_at(pv, 1) - al_at(pv, 0)))
        l_tb = al_wrap((al_at(pv, 3) - al_at(pv, 2)))
        l_gb = al_wrap((al_at(pv, 4) - al_at(pv, 3)))
        l_mb = al_wrap((al_at(pv, 5) - al_at(pv, 4)))
        l_cb = al_wrap((al_at(pv, 6) - al_at(pv, 5)))
        l_tr = al_wrap((al_at(pv, 11) - al_at(pv, 10)))
        l_cr = al_wrap((al_at(pv, 12) - al_at(pv, 11)))
        ute_raw = bytes_u32_at(raw, al_wrap((hdr - 4)))
        ute = (None if al_num_eq(ute_raw, 4294967295) else ute_raw)
        nsyms = (
            xal_count_syms_bin(raw, al_at(pv, 12), al_at(pv, 13), 0)
            if al_num_eq(al_at(pv, last), n)
            else -1
        )
        sec_lens = [l_tb, l_gb, l_mb, l_cb]
        if (not al_num_eq((flags & -32), 0)):
            raise RuntimeError("Malformed XAO7 flags")
        elif al_num_eq(l_id, 0):
            raise RuntimeError("Malformed XAO7 empty obj_id")
        elif (al_truthy(is_a64) and (not al_num_eq((l_tb & 3), 0))):
            raise RuntimeError("Malformed XAO7 AArch64 .text length (not a multiple of 4)")
        elif ((not al_num_eq((l_tr & 7), 0)) or (not al_num_eq((l_cr & 7), 0))):
            raise RuntimeError("Malformed XAO7 relocation table length")
        elif (not al_num_eq(al_at(pv, last), n)):
            raise RuntimeError("Corrupted XAO7 payload length mismatch")
        elif ((not (ute is None)) and
            ((ute < 0) or (ute > l_tb) or (al_truthy(is_a64) and (not al_num_eq((ute & 3), 0))))):
            raise RuntimeError("Malformed XAO7 user_text_end")
        elif (not ((nsyms >= 0) and
            al_truthy(xal_validate_defs_bin(raw, al_at(pv, 6), al_at(pv, 7), l_tb)) and
            al_truthy(xal_validate_defs_bin(raw, al_at(pv, 7), al_at(pv, 8), l_gb)) and
            al_truthy(xal_validate_defs_bin(raw, al_at(pv, 8), al_at(pv, 9), l_mb)) and
            al_truthy(xal_validate_defs_bin(raw, al_at(pv, 9), al_at(pv, 10), l_cb)) and
            al_truthy(xal_validate_rels_bin(raw, al_at(pv, 10), al_at(pv, 11), sec_lens, nsyms, True, is_a64)) and
            al_truthy(xal_validate_rels_bin(raw, al_at(pv, 11), al_at(pv, 12), sec_lens, nsyms, None, is_a64)) and
            al_truthy(xal_validate_exports_bin(raw, al_at(pv, 13), al_at(pv, 14), l_cb)) and
            al_truthy((
                True
                if al_num_eq(al_at(pv, 14), al_at(pv, 15))
                else (
                    xal_validate_defs_bin(raw, al_at(pv, 14), al_at(pv, 15), al_wrap((l_cb - 16)))
                    if (l_cb >= 16)
                    else None
                )
            )) and
            al_truthy(xal_validate_u64_tbl_bin(raw, al_at(pv, 15), al_at(pv, 16))) and
            al_truthy(xal_validate_u64_tbl_bin(raw, al_at(pv, 16), al_at(pv, 17))) and
            al_truthy(xal_validate_u64_tbl_bin(raw, al_at(pv, 17), al_at(pv, 18))))):
            raise RuntimeError("Malformed XAO7 packed symbol or metadata table")
        elif (not al_truthy(xal_validate_cchk_bin(raw, al_at(pv, 18), al_at(pv, 19)))):
            raise RuntimeError("Malformed XAO7 cchk section")
        elif (not al_truthy(xal_validate_btbl_bin(raw, al_at(pv, 19), al_at(pv, 20), l_cb))):
            raise RuntimeError("Malformed XAO7 btbl section")
        elif (al_truthy(is8) and (not al_truthy(xal_t18c_bor_secs_ok(raw, pv)))):
            raise RuntimeError("Malformed XAO8 borrow-mask section")
        else:
            return (vec(*(cons(
                xal_slice_opt(raw, al_at(pv, 0), al_at(pv, 1)),
                cons(
                    (None if al_num_eq((flags & 2), 0) else xal_slice_opt(raw, al_at(pv, 1), al_at(pv, 2))),
                    cons(
                        al_bool((not al_num_eq((flags & 1), 0))),
                        xal_xao7_slices(raw, pv, 2, 19, [
                            al_bool((not al_num_eq((flags & 4), 0))),
                            al_bool((not al_num_eq((flags & 8), 0))),
                            is_a64,
                            xal_slice_opt(raw, al_at(pv, 19), al_at(pv, 20)),
                            ute,
                            (xal_slice_opt(raw, al_at(pv, 20), al_at(pv, 21)) if al_truthy(is8) else ""),
                            (xal_slice_opt(raw, al_at(pv, 21), al_at(pv, 22)) if al_truthy(is8) else "")
                        ])
                    )
                )
            ))), None)

# Decode an XAO7 binary payload, converting decoder errors into `(values nil err)` instead of raising.
# !caps: !try
def xal_decode_xao2_safe(raw: str):
    r = xa_try((lambda : (lambda o, e: cons(o, e))(*(xal_decode_xao2(raw)))))
    if al_eq(al_at(r, 0), sym("ok")):
        return (head(al_at(r, 1)), tail(al_at(r, 1)))
    else:
        return (None, str(al_at(r, 1)))

# Authenticate a cached .xao2 file via HMAC-SHA256 and decode its XAO7 payload.
# !caps: (!fs-ro !try)
def xal_load_xao2_file(key: str, path: str):
    raw = xal_read_authentic(key, path)
    if (raw is None):
        return (None, ("Missing or unauthenticated XAO2 cache file: " + path))
    else:
        return xal_decode_xao2_safe(raw)

# XAO1 ASCII Serializer (canonical format matching xa_xao_builder)
# Unpack length-prefixed external relocation symbol strings into a 2-level 256-way vector.
def xal_unpack_syms_v256_loop(bin: str, pos: int, n: int, acc: XalStrList) -> XalStrV256:
    if (pos >= n):
        return xal_list_to_v256(reverse(acc))
    else:
        s, npos = xal_read_str_at(bin, pos)
        return xal_unpack_syms_v256_loop(bin, npos, n, cons(s, acc))

# Build an O(1) 256-way symbol lookup vector from an XAO7 object's rel-syms binary.
def xal_unpack_syms_v256(bin: str) -> XalStrV256:
    return xal_unpack_syms_v256_loop(bin, 0, al_len(bin), None)

# XAO1 name escaping (see xa-xao-esc in src/xa_comp_mod_xao.aln): \\ \s \t \n \r for backslash/space/TAB/LF/CR, \e for "".
# Map a special byte (backslash, space, tab, LF, CR) to its XAO1 ASCII escape sequence.
def xal_esc_rep(c: int):
    if al_num_eq(c, 92):
        return "\\\\"
    elif al_num_eq(c, 32):
        return "\\s"
    elif al_num_eq(c, 9):
        return "\\t"
    elif al_num_eq(c, 10):
        return "\\n"
    elif al_num_eq(c, 13):
        return "\\r"
    else:
        return None

# Tail-recursively escape special characters in a symbol name for XAO1 ASCII serialization.
def xal_esc_loop(s: str, i: int, n: int, start: int, acc: XalStrList) -> str:
    if (i >= n):
        return bytes_concat(reverse(cons(al_sub(s, start, n), acc)))
    else:
        r = xal_esc_rep(al_at(s, i))
        if (r is None):
            return xal_esc_loop(s, al_wrap((i + 1)), n, start, acc)
        else:
            return xal_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(r, cons(al_sub(s, start, i), acc)))

# Escape an arbitrary symbol name into a single whitespace-free XAO1 ASCII token (empty -> \e).
def xal_esc(s: str) -> str:
    if al_num_eq(al_len(s), 0):
        return "\\e"
    else:
        return xal_esc_loop(s, 0, al_len(s), 0, None)

# Reverse of xal-esc on text[a,b): returns the name, or nil when the token holds a malformed escape.
def xal_unesc_loop(s: str, i: int, b: int, start: int, acc: XalStrList):
    if (i >= b):
        return bytes_concat(reverse(cons(al_sub(s, start, b), acc)))
    elif (not al_num_eq(al_at(s, i), 92)):
        return xal_unesc_loop(s, al_wrap((i + 1)), b, start, acc)
    elif (al_wrap((i + 1)) >= b):
        return None
    else:
        c = al_at(s, al_wrap((i + 1)))
        rep = ("\\" if al_num_eq(c, 92) else (" " if al_num_eq(c, 115) else ("\t" if al_num_eq(c, 116) else ("\n" if al_num_eq(c, 110) else ("\r" if al_num_eq(c, 114) else None)))))
        if (rep is None):
            return None
        else:
            return xal_unesc_loop(s, al_wrap((i + 2)), b, al_wrap((i + 2)), cons(rep, cons(al_sub(s, start, i), acc)))

# Unescape an XAO1 symbol token slice (decoding \e to empty string), returning nil on malformed escapes.
def xal_unesc_slice(s: str, a: int, b: int):
    if (al_num_eq(al_wrap((b - a)), 2) and
        al_num_eq(al_at(s, a), 92) and
        al_num_eq(al_at(s, al_wrap((a + 1))), 101)):
        return ""
    else:
        return xal_unesc_loop(s, a, b, a, None)

# Serialize packed binary section definitions into XAO1 '<TAG> <sym> <off>' lines.
def xal_ser_defs_loop(tag: str, bin: str, pos: int, n: int, acc: XalStrList) -> XalStrList:
    if (pos >= n):
        return acc
    else:
        off = xal_read_u32_at(bin, pos)
        slen = xal_read_u32_at(bin, al_wrap((pos + 4)))
        s0 = al_wrap((pos + 8))
        sym_2 = xal_read_slice_at(bin, s0, slen, "def sym")
        s1 = al_wrap((s0 + slen))
        ln = bytes_concat([tag, " ", xal_esc(sym_2), " ", str(off), "\n"])
        return xal_ser_defs_loop(tag, bin, s1, n, cons(ln, acc))

# Serialize packed x86-64 relocations into XAO1 '<TAG> <off> <sym>' lines.
def xal_ser_rels_loop(tag: str, bin: str, pos: int, n: int, sv256: XalStrV256, acc: XalStrList) -> XalStrList:
    if (pos >= n):
        return acc
    else:
        off = xal_read_u32_at(bin, pos)
        idx = xal_read_u32_at(bin, al_wrap((pos + 4)))
        sym_2 = xal_v256_ref(sv256, idx)
        ln = bytes_concat([tag, " ", str(off), " ", xal_esc(sym_2), "\n"])
        return xal_ser_rels_loop(tag, bin, al_wrap((pos + 8)), n, sv256, cons(ln, acc))

# Read an EXPORT closure/cstring field as either an external symbol name or '@cdata+<off>'.
def xal_read_exp_field_str(bin: str, pos: int):
    off = xal_read_u32_at(bin, pos)
    if al_num_eq(off, 4294967295):
        return xal_read_str_at(bin, al_wrap((pos + 4)))
    else:
        return (("@cdata+" + str(off)), al_wrap((pos + 4)))

# Serialize packed binary EXPORT records into XAO1 ASCII lines.
def xal_ser_exports_loop(bin: str, pos: int, n: int, acc: XalStrList) -> XalStrList:
    if (pos >= n):
        return acc
    else:
        return xal_binds((fn(p1)(xal_read_str_at(bin, pos)))(
            clo(p2)(xal_read_exp_field_str(bin, p1)),
            cstr(p3)(xal_read_exp_field_str(bin, p2))
        ), (
            lambda ar:
                (
                    lambda ln:
                        xal_ser_exports_loop(bin, al_wrap((p3 + 4)), n, cons(ln, acc))
                )(bytes_concat(["EXPORT ", xal_esc(fn), " ", xal_esc(clo), " ", xal_esc(cstr), " ", str(ar), "\n"]))
        )(xal_u32_to_i32(xal_read_u32_at(bin, p3))))

# Serialize packed binary BTBL records into XAO1 'BTBL <clo> <cstr>' lines.
def xal_ser_btbl_loop(bin: str, pos: int, n: int, acc: XalStrList) -> XalStrList:
    if (pos >= n):
        return acc
    else:
        clo, p1 = xal_read_exp_field_str(bin, pos)
        cstr, p2 = xal_read_exp_field_str(bin, p1)
        ln = bytes_concat(["BTBL ", xal_esc(clo), " ", xal_esc(cstr), "\n"])
        return xal_ser_btbl_loop(bin, p2, n, cons(ln, acc))

# Serialize packed uniqueness/capability u64 mask tables into XAO1 ASCII lines.
def xal_ser_uniq_lines_loop(tag: str, bin: str, pos: int, n: int, acc: XalStrList) -> XalStrList:
    if (pos >= n):
        return acc
    else:
        nm, p1 = xal_read_str_at(bin, pos)
        um = xal_read_u64_at(bin, p1)
        ln = bytes_concat([tag, " ", xal_esc(nm), " ", str(um), "\n"])
        return xal_ser_uniq_lines_loop(tag, bin, al_wrap((p1 + 8)), n, cons(ln, acc))

# Map an AArch64 3-bit relocation kind (0..3) to its XAO1 directive name.
def xal_a64_rel_tag(kind: int) -> str:
    __xar_case_k = kind
    if al_equal(__xar_case_k, 0):
        return "TEXT_REL_A64_CALL26"
    elif al_equal(__xar_case_k, 1):
        return "TEXT_REL_A64_JUMP26"
    elif al_equal(__xar_case_k, 2):
        return "TEXT_REL_A64_ADR21"
    elif al_equal(__xar_case_k, 3):
        return "TEXT_REL_A64_ABS64"
    else:
        raise RuntimeError("Invalid AArch64 relocation kind")

# Serialize packed AArch64 relocations (unpacking kind and 29-bit offset) into XAO1 ASCII lines.
def xal_ser_a64_rels_loop(bin: str, pos: int, n: int, sv256: XalStrV256, acc: XalStrList) -> XalStrList:
    if (pos >= n):
        return acc
    else:
        raw_off = xal_read_u32_at(bin, pos)
        kind = ((raw_off >> 29) & 7)
        off = (raw_off & 536870911)
        idx = xal_read_u32_at(bin, al_wrap((pos + 4)))
        sym_2 = xal_v256_ref(sv256, idx)
        tag = xal_a64_rel_tag(kind)
        ln = bytes_concat([tag, " ", str(off), " ", xal_esc(sym_2), "\n"])
        return xal_ser_a64_rels_loop(bin, al_wrap((pos + 8)), n, sv256, cons(ln, acc))

# Serialize an in-memory XaoObject back into canonical XAO1 ASCII format.
def xal_serialize_xao1(obj: list[Any]) -> str:
    obj_id = al_at(obj, 0)
    init_sym = al_at(obj, 1)
    tb = al_at(obj, 3)
    gb = al_at(obj, 4)
    mb = al_at(obj, 5)
    cb = al_at(obj, 6)
    td = al_at(obj, 7)
    gd = al_at(obj, 8)
    md = al_at(obj, 9)
    cd = al_at(obj, 10)
    tr = al_at(obj, 11)
    cr = al_at(obj, 12)
    sv = xal_unpack_syms_v256(al_at(obj, 13))
    ex = al_at(obj, 14)
    xc = al_at(obj, 15)
    ue = al_at(obj, 16)
    uc = al_at(obj, 17)
    ce = al_at(obj, 18)
    cc = al_at(obj, 19)
    ee = al_at(obj, 20)
    pi = al_at(obj, 21)
    is_a64 = al_vec_get_or(obj, 22, None)
    bt = xal_obj_btbl(obj)
    ute = (al_at(obj, 24) if (al_len(obj) > 24) else None)
    a0 = [("XAO1 " + obj_id + "\n")]
    a0a = (cons("ARCH aarch64\n", a0) if al_truthy(is_a64) else a0)
    a1 = cons(("INIT " + (init_sym if al_truthy(init_sym) else "NONE") + "\n"), a0a)
    a2 = cons(("TEXT_LEN " + str(al_len(tb)) + "\n"), a1)
    a3 = cons(("TEXT_HEX " + xal_hex_encode(tb) + "\n"), a2)
    a4 = xal_ser_defs_loop("TEXT_DEF", td, 0, al_len(td), a3)
    a5 = (
        xal_ser_a64_rels_loop(tr, 0, al_len(tr), sv, a4)
        if al_truthy(is_a64)
        else xal_ser_rels_loop("TEXT_REL32", tr, 0, al_len(tr), sv, a4)
    )
    a6 = cons(("GDATA_LEN " + str(al_len(gb)) + "\n"), a5)
    a7 = cons(("GDATA_HEX " + xal_hex_encode(gb) + "\n"), a6)
    a8 = xal_ser_defs_loop("GDATA_DEF", gd, 0, al_len(gd), a7)
    a9 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xal_ser_defs_loop("MDATA_DEF", md, 0, al_len(md), __th_3)
                        )(cons(("MDATA_HEX " + xal_hex_encode(mb) + "\n"), __th_2))
                )(cons(("MDATA_LEN " + str(al_len(mb)) + "\n"), __th_1))
        )(a8)
        if ((al_len(mb) > 0) or (al_len(md) > 0))
        else a8
    )
    a10 = cons(("CDATA_LEN " + str(al_len(cb)) + "\n"), a9)
    a11 = cons(("CDATA_HEX " + xal_hex_encode(cb) + "\n"), a10)
    a12 = xal_ser_defs_loop("CDATA_DEF", cd, 0, al_len(cd), a11)
    a12b = xal_ser_defs_loop("CDATA_DEF", xc, 0, al_len(xc), a12)
    a13 = xal_ser_rels_loop("CDATA_REL64", cr, 0, al_len(cr), sv, a12b)
    a14 = xal_ser_exports_loop(ex, 0, al_len(ex), a13)
    a14b = xal_ser_btbl_loop(bt, 0, al_len(bt), a14)
    a14t = (a14b if (ute is None) else cons(("USER_TEXT_END " + str(ute) + "\n"), a14b))
    a14u = xal_ser_uniq_lines_loop("UNIQ_EXPORT", ue, 0, al_len(ue), a14t)
    a14c0 = xal_ser_uniq_lines_loop("UNIQ_CHECKED", uc, 0, al_len(uc), a14u)
    a14bx = xal_ser_uniq_lines_loop("UNIQ_BORROW", xal_t18c_obj_bexp(obj), 0, al_len(xal_t18c_obj_bexp(obj)), a14c0)
    a14c = xal_ser_uniq_lines_loop("UNIQ_BORROW_CHECKED", xal_t18c_obj_bchk(obj), 0, al_len(xal_t18c_obj_bchk(obj)), a14bx)
    a14ce = xal_ser_uniq_lines_loop("CAP_EXPORT", ce, 0, al_len(ce), a14c)
    a14cc = xal_ser_uniq_lines_loop("CAP_CHECKED", cc, 0, al_len(cc), a14ce)
    a14ee = (cons("EFF_ESCAPE 1\n", a14cc) if al_truthy(ee) else a14cc)
    __th_1 = (cons("PURE_IND_CALL 1\n", a14ee) if al_truthy(pi) else a14ee)
    __th_2 = cons("END\n", __th_1)
    __th_3 = reverse(__th_2)
    return bytes_concat(__th_3)

# XAO1 ASCII Parser (zero-line-copy fast path using string-find)
# Check whether a byte is horizontal/CR line whitespace inside an XAO1 line (space, tab, CR).
def xal_is_line_ws(c: int) -> bool:
    return (al_bool(al_num_eq(c, 32)) or (al_bool(al_num_eq(c, 9)) or al_bool(al_num_eq(c, 13))))

# Advance past leading horizontal whitespace within an XAO1 line slice.
def xal_skip_ws_l(s: str, i: int, end: int) -> int:
    if ((i < end) and al_truthy(xal_is_line_ws(al_at(s, i)))):
        return xal_skip_ws_l(s, al_wrap((i + 1)), end)
    else:
        return i

# Retreat past trailing horizontal whitespace within an XAO1 line slice.
def xal_trim_ws_r(s: str, start: int, i: int) -> int:
    if ((i > start) and al_truthy(xal_is_line_ws(al_at(s, al_wrap((i - 1)))))):
        return xal_trim_ws_r(s, start, al_wrap((i - 1)))
    else:
        return i

# Scan forward to the next whitespace byte or line end to delimit an XAO1 token.
def xal_scan_nonws(s: str, i: int, end: int) -> int:
    if ((i < end) and (not al_truthy(xal_is_line_ws(al_at(s, i))))):
        return xal_scan_nonws(s, al_wrap((i + 1)), end)
    else:
        return i

# Return the [start, end) bounds of the next whitespace-separated token in an XAO1 line.
def xal_next_tok(s: str, i: int, end: int):
    t0 = xal_skip_ws_l(s, i, end)
    if (t0 >= end):
        return (-1, -1)
    else:
        return (t0, xal_scan_nonws(s, t0, end))

# Parse '<sym> <offset>' arguments from an XAO1 *_DEF directive.
def xal_parse_def_args(s: str, p0: int, end: int):
    return xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (None, 0, None), (
        lambda off, ok:
            (
                lambda nm:
                    ((nm, off, True) if (al_truthy(ok) and al_truthy(nm)) else (None, 0, None))
            )(xal_unesc_slice(s, a0, a1))
    )(*(xal_parse_int_slice(s, b0, b1))))

# Parse '<offset> <sym>' arguments from an XAO1 *_REL* directive.
def xal_parse_rel_args(s: str, p0: int, end: int):
    return xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (0, None, None), (
        lambda off, ok:
            (
                lambda nm:
                    ((off, nm, True) if (al_truthy(ok) and al_truthy(nm)) else (0, None, None))
            )(xal_unesc_slice(s, b0, b1))
    )(*(xal_parse_int_slice(s, a0, a1))))

# Parse '<fn> <clo> <cstr> <arity>' arguments from an XAO1 EXPORT directive.
def xal_parse_exp_args(s: str, p0: int, end: int):
    return xal_with_toks(s, p0, end, a0(a1)(b0(b1), c0(c1), d0(d1)), (None, None), (
        lambda ar, ok:
            (
                lambda n1, n2, n3:
                    (
                        ([n1, n2, n3, ar], True)
                        if (al_truthy(ok) and (ar >= 0) and al_truthy(n1) and al_truthy(n2) and al_truthy(n3))
                        else (None, None)
                    )
            )(xal_unesc_slice(s, a0, a1), xal_unesc_slice(s, b0, b1), xal_unesc_slice(s, c0, c1))
    )(*(xal_parse_int_slice(s, d0, d1))))

# Parse '<clo> <cstr>' arguments from an XAO1 BTBL directive.
def xal_parse_btbl_args(s: str, p0: int, end: int):
    return xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (None, None), (
        lambda n1, n2:
            ((cons(n1, n2), True) if (al_truthy(n1) and al_truthy(n2)) else (None, None))
    )(xal_unesc_slice(s, a0, a1), xal_unesc_slice(s, b0, b1)))

# Validate '@cdata+<off>' and local CDATA_DEF symbol refs in parsed XAO1 EXPORT or BTBL entries against .cdata length.
def xal_check_btbl_field_bounds(sym_2: str, cmap: XalIntMap, clen: int, need: int, obj_id: str, tag: str):
    if ((al_len(sym_2) >= 7) and al_truthy(string_eq_at(sym_2, 0, "@cdata+"))):
        off, ok = xal_parse_int_slice(sym_2, 7, al_len(sym_2))
        if (al_truthy(ok) and (off >= 0) and (al_wrap((off + need)) <= clen)):
            return None
        else:
            return ("Object " + obj_id + ": " + tag + " @cdata offset out of range: " + sym_2)
    else:
        off = cmap.get(sym_2)
        if ((not (off is None)) and ((off < 0) or (al_wrap((off + need)) > clen))):
            return ("Object " + obj_id + ": " + tag + " local symbol offset out of range: " + sym_2)
        else:
            return None

# Validate all parsed XAO1 EXPORT entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
def xal_check_exports_bounds(exps: XalVecList, cmap: XalIntMap, clen: int, obj_id: str):
    if (exps is None):
        return None
    else:
        e = head(exps)
        e1 = xal_check_btbl_field_bounds(al_at(e, 1), cmap, clen, 16, obj_id, "EXPORT")
        if al_truthy(e1):
            return e1
        else:
            e2 = xal_check_btbl_field_bounds(al_at(e, 2), cmap, clen, 8, obj_id, "EXPORT")
            if al_truthy(e2):
                return e2
            else:
                return xal_check_exports_bounds(tail(exps), cmap, clen, obj_id)

# Validate all parsed XAO1 BTBL entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
def xal_check_btbl_bounds(btbl: list[XalStrPair], cmap: XalIntMap, clen: int, obj_id: str):
    if (btbl is None):
        return None
    else:
        e = head(btbl)
        e1 = xal_check_btbl_field_bounds(head(e), cmap, clen, 16, obj_id, "BTBL")
        if al_truthy(e1):
            return e1
        else:
            e2 = xal_check_btbl_field_bounds(tail(e), cmap, clen, 1, obj_id, "BTBL")
            if al_truthy(e2):
                return e2
            else:
                return xal_check_btbl_bounds(tail(btbl), cmap, clen, obj_id)

# Parse '<name> <u60-mask>' arguments from XAO1 UNIQ_* or CAP_* directives.
def xal_parse_uniq_args(s: str, p0: int, end: int):
    return xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (None, 0, None), (
        lambda um, ok:
            (
                lambda nm:
                    ((nm, um, True) if (al_truthy(ok) and al_truthy(nm)) else (None, 0, None))
            )(xal_unesc_slice(s, a0, a1))
    )(*(xal_parse_u60_slice(s, b0, b1))))

# Parse a strict 0/1 boolean flag argument from EFF_ESCAPE or PURE_IND_CALL directives.
def xal_parse_flag_arg(s: str, p0: int, end: int):
    return xal_with_toks(s, p0, end, a0(a1)(), (None, None), (
        lambda v, ok:
            (
                (al_bool(al_num_eq(v, 1)), True)
                if (al_truthy(ok) and (al_num_eq(v, 0) or al_num_eq(v, 1)))
                else (None, None)
            )
    )(*(xal_parse_int_slice(s, a0, a1))))

# Parse state vec (30 slots):
#  0:obj-id 1:init-sym 2:tlen 3:tb 4:tdefs 5:trels
#  6:glen 7:gb 8:gdefs 9:mlen 10:mb 11:mdefs
# 12:clen 13:cb 14:cdefs 15:crels 16:exps 17:uexp-map 18:uchk-map
# 19:cexp-map 20:cchk-map 21:eff-escape 22:pure-ind-call
# 23:is-a64 24:saw-a64-rel 25:saw-x64-rel 26:seen-arch
# 27:btbl 28:user-text-end 29:seen-ute
# Verify every section definition offset is within [0, sec-len] and below the 29-bit local-reloc limit.
def xal_check_defs_bounds(defs: list[XalStrIntPair], sec_len: int, disallow_empty: bool, kind: str, obj_id: str):
    if (defs is None):
        return None
    else:
        d = head(defs)
        sym_2 = head(d)
        off = tail(d)
        if ((off < 0) or
            (off > sec_len) or
            (off >= 536870912) or
            (al_truthy(disallow_empty) and al_num_eq(sec_len, 0))):
            return ("Object " + obj_id + ": " + kind + " " + sym_2 + " offset " + str(off) + " out of range")
        else:
            return xal_check_defs_bounds(tail(defs), sec_len, disallow_empty, kind, obj_id)

# Verify every parsed XAO1 text/cdata relocation offset lies within the section bounds (preventing 32-bit wraparound).
def xal_check_rels_bounds(rels: list[XalIntStrPair], sec_len: int, is_a64: bool, is_cdata: bool, obj_id: str):
    if (rels is None):
        return None
    else:
        r = head(rels)
        raw = head(r)
        kind = ((raw >> 29) if (al_truthy(is_a64) and (not al_truthy(is_cdata))) else 0)
        off = ((raw & 536870911) if (al_truthy(is_a64) and (not al_truthy(is_cdata))) else raw)
        need = (8 if al_truthy(is_cdata) else (8 if (al_truthy(is_a64) and (kind >= 2)) else 4))
        tag = ("CDATA_REL64" if al_truthy(is_cdata) else ("TEXT_REL_A64" if al_truthy(is_a64) else "TEXT_REL32"))
        if ((off < 0) or (al_wrap((off + need)) > sec_len)):
            return ("Object " + obj_id + ": " + tag + " offset out of range")
        else:
            return xal_check_rels_bounds(tail(rels), sec_len, is_a64, is_cdata, obj_id)

# Validate section sizes, arch/reloc consistency, and def/reloc bounds, then build the packed XaoObject.
def xal_xao1_finish(st: list[Any], saw_end: bool):
    obj_id = al_at(st, 0)
    init_sym = al_at(st, 1)
    tlen = al_at(st, 2)
    tb = al_at(st, 3)
    glen = al_at(st, 6)
    gb = al_at(st, 7)
    mlen = al_at(st, 9)
    mb = al_at(st, 10)
    clen = al_at(st, 12)
    cb = al_at(st, 13)
    is_a64 = al_at(st, 23)
    saw_a64_rel = al_at(st, 24)
    saw_x64_rel = al_at(st, 25)
    tdefs = reverse(al_at(st, 4))
    trels = reverse(al_at(st, 5))
    gdefs = reverse(al_at(st, 8))
    mdefs = reverse(al_at(st, 11))
    cdefs = reverse(al_at(st, 14))
    crels = reverse(al_at(st, 15))
    exps = reverse(al_at(st, 16))
    btbl = reverse(al_at(st, 27))
    ute = al_at(st, 28)
    def_err = (
        (
            lambda cmap:
                al_or(
                    xal_check_defs_bounds(tdefs, al_len(tb), None, "TEXT_DEF", obj_id),
                    lambda: al_or(
                        xal_check_defs_bounds(gdefs, al_len(gb), True, "GDATA_DEF", obj_id),
                        lambda: al_or(
                            xal_check_defs_bounds(mdefs, al_len(mb), True, "MDATA_DEF", obj_id),
                            lambda: al_or(
                                xal_check_defs_bounds(cdefs, al_len(cb), True, "CDATA_DEF", obj_id),
                                lambda: al_or(
                                    xal_check_exports_bounds(exps, cmap, al_len(cb), obj_id),
                                    lambda: al_or(
                                        xal_check_btbl_bounds(btbl, cmap, al_len(cb), obj_id),
                                        lambda: al_or(
                                            xal_check_rels_bounds(trels, al_len(tb), is_a64, None, obj_id),
                                            lambda: xal_check_rels_bounds(crels, al_len(cb), is_a64, True, obj_id)
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
        )(({} if ((exps is None) and (btbl is None)) else xal_build_cdata_off_map(cdefs, {})))
        if al_truthy(obj_id)
        else None
    )
    if (obj_id is None):
        return (None, "Missing XAO1 header")
    elif (saw_end is None):
        return (None, ("Object " + obj_id + ": missing END directive"))
    elif ((al_len(tb) > 268435456) or
        (al_len(gb) > 268435456) or
        (al_len(mb) > 268435456) or
        (al_len(cb) > 268435456)):
        return (None, ("Object " + obj_id + ": section exceeds 256 MiB limit"))
    elif ((tlen >= 0) and (not al_num_eq(al_len(tb), tlen))):
        return (None, ("Object " + obj_id + ": TEXT_LEN mismatch"))
    elif (al_truthy(is_a64) and (not al_num_eq((al_len(tb) & 3), 0))):
        return (None, ("Object " + obj_id + ": malformed AArch64 .text length (not a multiple of 4)"))
    elif ((not (ute is None)) and
        ((ute < 0) or (ute > al_len(tb)) or (al_truthy(is_a64) and (not al_num_eq((ute & 3), 0))))):
        return (None, ("Object " + obj_id + ": malformed USER_TEXT_END"))
    elif (al_truthy(is_a64) and al_truthy(saw_x64_rel)):
        return (None, ("Object " + obj_id + ": TEXT_REL32 not valid in ARCH aarch64 object"))
    elif ((not al_truthy(is_a64)) and al_truthy(saw_a64_rel)):
        return (None, ("Object " + obj_id + ": AArch64 text relocations require ARCH aarch64"))
    elif ((glen >= 0) and (not al_num_eq(al_len(gb), glen))):
        return (None, ("Object " + obj_id + ": GDATA_LEN mismatch"))
    elif ((mlen >= 0) and (not al_num_eq(al_len(mb), mlen))):
        return (None, ("Object " + obj_id + ": MDATA_LEN mismatch"))
    elif ((clen >= 0) and (not al_num_eq(al_len(cb), clen))):
        return (None, ("Object " + obj_id + ": CDATA_LEN mismatch"))
    elif al_truthy(def_err):
        return (None, def_err)
    else:
        obj0 = xal_build_obj_full(obj_id, init_sym, None, tb, tdefs, trels, gb, gdefs, mb, mdefs, cb, cdefs, crels, exps, is_a64, btbl, ute)
        obj1 = map_put(map_put(map_put(map_put(map_put(map_put(obj0, 16, xal_pack_u64_map(al_at(st, 17))), 17, xal_pack_u64_map(al_at(st, 18))), 18, xal_pack_u64_map(al_at(st, 19))), 19, xal_pack_u64_map(al_at(st, 20))), 20, al_at(st, 21)), 21, al_at(st, 22))
        return (map_put(map_put(obj1, 25, xal_pack_u64_map(al_at(st, 30))), 26, xal_pack_u64_map(al_at(st, 31))), None)

# Check that a parsed XAO1 *_LEN value succeeded and lies within [0, 256 MiB].
def xal_xao1_sec_len_ok(v: int, ok: bool) -> bool:
    return ((al_bool((v >= 0)) and al_bool((v <= 268435456))) if al_truthy(ok) else None)

# Parse and alignment-check an AArch64 relocation line, packing (kind<<29 | off) into parse state.
def xal_parse_a64_rel_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], kind: int, tag: str):
    off, sym_2, ok = xal_parse_rel_args(text, r0, l1)
    if (al_truthy(ok) and
        (off >= 0) and
        (off < 536870912) and
        (al_num_eq(kind, 3) or al_num_eq((off & 3), 0))):
        packed = (al_wrap((kind << 29)) | off)
        st1 = map_put(st, 5, cons(cons(packed, sym_2), al_at(st, 5)))
        return (map_put(st1, 24, True), None, None)
    else:
        return (None, None, ("Line " + str(lineno) + ": malformed " + tag))

# Reject the current XAO1 line with the standard "Line N: <msg>" parser diagnostic.
# local
def xal_xao1_bad(lineno: int, msg: str):
    return (None, None, ("Line " + str(lineno) + ": " + msg))

# Parse a `<TAG> sym off` definition line, consing (sym . off) onto parse-state list slot.
# local
def xal_xao1_def_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], slot: int, tag: str):
    sym_2, off, ok = xal_parse_def_args(text, r0, l1)
    if al_truthy(ok):
        return (map_put(st, slot, cons(cons(sym_2, off), al_at(st, slot))), None, None)
    else:
        return xal_xao1_bad(lineno, ("malformed " + tag))

# Parse a `<TAG> off sym` x86-64 relocation line (offset within 256 MiB), consing (off . sym) onto slot.
# local
def xal_xao1_rel_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], slot: int, tag: str):
    off, sym_2, ok = xal_parse_rel_args(text, r0, l1)
    if (al_truthy(ok) and (off >= 0) and (off <= 268435456)):
        return (map_put(st, slot, cons(cons(off, sym_2), al_at(st, slot))), None, None)
    else:
        return xal_xao1_bad(lineno, ("malformed " + tag))

# Parse a `<TAG> name mask` !unique/capability line into the map at slot; zero masks are dropped when skip-zero.
# local
def xal_xao1_mask_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], slot: int, tag: str, skip_zero: bool, cap_chk: bool):
    nm, m, ok = xal_parse_uniq_args(text, r0, l1)
    if (not (al_truthy(ok) and ((not al_truthy(cap_chk)) or al_truthy(xal_cchk_mask_valid_p(m))))):
        return xal_xao1_bad(lineno, ("malformed " + tag))
    elif (al_truthy(skip_zero) and (not (m > 0))):
        return (st, None, None)
    else:
        return (map_put(st, slot, map_put(al_at(st, slot), string_downcase(nm), m)), None, None)

# Parse a `<TAG> 0|1` boolean flag line into slot.
# local
def xal_xao1_flag_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], slot: int, tag: str):
    flg, ok = xal_parse_flag_arg(text, r0, l1)
    if al_truthy(ok):
        return (map_put(st, slot, flg), None, None)
    else:
        return xal_xao1_bad(lineno, ("malformed " + tag))

# Parse a `<SEC>_LEN n` declared section length (0..256 MiB) into slot.
# local
def xal_xao1_len_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], slot: int, tag: str):
    v, ok = xal_parse_int_slice(text, r0, l1)
    if al_truthy(xal_xao1_sec_len_ok(v, ok)):
        return (map_put(st, slot, v), None, None)
    else:
        return xal_xao1_bad(lineno, ("bad " + tag))

# Decode a `<SEC>_HEX bytes` section payload (at most 256 MiB of bytes) into slot.
# local
def xal_xao1_hex_line(text: str, r0: int, l1: int, lineno: int, st: list[Any], slot: int, tag: str):
    if (al_wrap((l1 - r0)) > 536870912):
        return xal_xao1_bad(lineno, (tag + " exceeds 256 MiB limit"))
    else:
        b, err = xal_hex_decode(text, r0, l1)
        if al_truthy(err):
            return xal_xao1_bad(lineno, err)
        else:
            return (map_put(st, slot, b), None, None)

# Read the single value token after a one-shot directive, as (values a0 a1 err-msg); err-msg is nil on success.
# local
def xal_xao1_one_tok(text: str, r0: int, l1: int, tag: str):
    a0, a1 = xal_next_tok(text, r0, l1)
    if (a0 < 0):
        return (a0, a1, ("missing " + tag + " value"))
    elif (xal_skip_ws_l(text, a1, l1) >= l1):
        return (a0, a1, None)
    else:
        return (a0, a1, ("malformed " + tag))

# Dispatch and parse a single non-empty XAO1 directive line into the 30-slot parser state vector.
def xal_xao1_line(text: str, l0: int, l1: int, lineno: int, st: list[Any]):
    k0, k1 = xal_next_tok(text, l0, l1)
    tag = al_sub(text, k0, k1)
    r0 = xal_skip_ws_l(text, k1, l1)
    if al_equal(tag, "TEXT_REL32"):
        st2, done, err = xal_xao1_rel_line(text, r0, l1, lineno, st, 5, tag)
        return ((None if al_truthy(err) else map_put(st2, 25, True)), done, err)
    elif al_equal(tag, "TEXT_REL_A64_CALL26"):
        return xal_parse_a64_rel_line(text, r0, l1, lineno, st, 0, tag)
    elif al_equal(tag, "TEXT_REL_A64_JUMP26"):
        return xal_parse_a64_rel_line(text, r0, l1, lineno, st, 1, tag)
    elif al_equal(tag, "TEXT_REL_A64_ADR21"):
        return xal_parse_a64_rel_line(text, r0, l1, lineno, st, 2, tag)
    elif al_equal(tag, "TEXT_REL_A64_ABS64"):
        return xal_parse_a64_rel_line(text, r0, l1, lineno, st, 3, tag)
    elif al_equal(tag, "ARCH"):
        if al_truthy(al_at(st, 26)):
            return xal_xao1_bad(lineno, "Duplicate ARCH directive in XAO1")
        else:
            a0, a1, terr = xal_xao1_one_tok(text, r0, l1, tag)
            arch = ("" if al_truthy(terr) else al_sub(text, a0, a1))
            st1 = map_put(st, 26, True)
            if al_truthy(terr):
                return xal_xao1_bad(lineno, terr)
            elif al_equal(arch, "aarch64"):
                return (map_put(st1, 23, True), None, None)
            elif al_equal(arch, "x86_64"):
                return (map_put(st1, 23, None), None, None)
            else:
                return xal_xao1_bad(lineno, ("unknown ARCH " + arch))
    elif al_equal(tag, "TEXT_DEF"):
        return xal_xao1_def_line(text, r0, l1, lineno, st, 4, tag)
    elif al_equal(tag, "CDATA_DEF"):
        return xal_xao1_def_line(text, r0, l1, lineno, st, 14, tag)
    elif al_equal(tag, "CDATA_REL64"):
        return xal_xao1_rel_line(text, r0, l1, lineno, st, 15, tag)
    elif al_equal(tag, "GDATA_DEF"):
        return xal_xao1_def_line(text, r0, l1, lineno, st, 8, tag)
    elif al_equal(tag, "MDATA_DEF"):
        return xal_xao1_def_line(text, r0, l1, lineno, st, 11, tag)
    elif al_equal(tag, "EXPORT"):
        exp, ok = xal_parse_exp_args(text, r0, l1)
        if al_truthy(ok):
            return (map_put(st, 16, cons(exp, al_at(st, 16))), None, None)
        else:
            return xal_xao1_bad(lineno, "malformed EXPORT")
    elif al_equal(tag, "BTBL"):
        bt, ok = xal_parse_btbl_args(text, r0, l1)
        if al_truthy(ok):
            return (map_put(st, 27, cons(bt, al_at(st, 27))), None, None)
        else:
            return xal_xao1_bad(lineno, "malformed BTBL")
    elif al_equal(tag, "USER_TEXT_END"):
        if al_truthy(al_at(st, 29)):
            return xal_xao1_bad(lineno, "Duplicate USER_TEXT_END directive in XAO1")
        else:
            a0, a1, terr = xal_xao1_one_tok(text, r0, l1, tag)
            if al_truthy(terr):
                return xal_xao1_bad(lineno, terr)
            else:
                v, ok = xal_parse_int_slice(text, a0, a1)
                if al_truthy(xal_xao1_sec_len_ok(v, ok)):
                    return (map_put(map_put(st, 28, v), 29, True), None, None)
                else:
                    return xal_xao1_bad(lineno, "bad USER_TEXT_END")
    elif al_equal(tag, "UNIQ_EXPORT"):
        return xal_xao1_mask_line(text, r0, l1, lineno, st, 17, tag, True, None)
    elif al_equal(tag, "UNIQ_CHECKED"):
        return xal_xao1_mask_line(text, r0, l1, lineno, st, 18, tag, None, None)
    elif al_equal(tag, "UNIQ_BORROW"):
        return xal_xao1_mask_line(text, r0, l1, lineno, st, 30, tag, True, None)
    elif al_equal(tag, "UNIQ_BORROW_CHECKED"):
        return xal_xao1_mask_line(text, r0, l1, lineno, st, 31, tag, None, None)
    elif al_equal(tag, "CAP_EXPORT"):
        return xal_xao1_mask_line(text, r0, l1, lineno, st, 19, tag, True, None)
    elif al_equal(tag, "CAP_CHECKED"):
        return xal_xao1_mask_line(text, r0, l1, lineno, st, 20, tag, None, True)
    elif al_equal(tag, "EFF_ESCAPE"):
        return xal_xao1_flag_line(text, r0, l1, lineno, st, 21, tag)
    elif al_equal(tag, "PURE_IND_CALL"):
        return xal_xao1_flag_line(text, r0, l1, lineno, st, 22, tag)
    elif al_equal(tag, "END"):
        return (st, True, None)
    elif al_equal(tag, "XAO1"):
        if (not (al_at(st, 0) is None)):
            return xal_xao1_bad(lineno, "Duplicate XAO1 directive")
        elif (r0 >= l1):
            return xal_xao1_bad(lineno, "XAO1 missing obj_id")
        else:
            return (map_put(st, 0, al_sub(text, r0, l1)), None, None)
    elif al_equal(tag, "INIT"):
        v = ("" if (r0 >= l1) else al_sub(text, r0, l1))
        return (map_put(st, 1, (None if (al_equal(v, "") or al_equal(v, "NONE")) else v)), None, None)
    elif al_equal(tag, "TEXT_LEN"):
        return xal_xao1_len_line(text, r0, l1, lineno, st, 2, tag)
    elif al_equal(tag, "TEXT_HEX"):
        return xal_xao1_hex_line(text, r0, l1, lineno, st, 3, tag)
    elif al_equal(tag, "GDATA_LEN"):
        return xal_xao1_len_line(text, r0, l1, lineno, st, 6, tag)
    elif al_equal(tag, "GDATA_HEX"):
        return xal_xao1_hex_line(text, r0, l1, lineno, st, 7, tag)
    elif al_equal(tag, "MDATA_LEN"):
        return xal_xao1_len_line(text, r0, l1, lineno, st, 9, tag)
    elif al_equal(tag, "MDATA_HEX"):
        return xal_xao1_hex_line(text, r0, l1, lineno, st, 10, tag)
    elif al_equal(tag, "CDATA_LEN"):
        return xal_xao1_len_line(text, r0, l1, lineno, st, 12, tag)
    elif al_equal(tag, "CDATA_HEX"):
        return xal_xao1_hex_line(text, r0, l1, lineno, st, 13, tag)
    else:
        return xal_xao1_bad(lineno, ("unknown XAO1 directive " + tag))

# Stream through XAO1 text line by line without copying lines until END or EOF.
def xal_parse_xao1_loop(text: str, pos: int, n: int, lineno: int, st: list[Any]):
    if (pos >= n):
        return xal_xao1_finish(st, None)
    else:
        nl = bytes_find_byte(text, pos, 10)
        raw_end = (n if (nl < 0) else nl)
        nxt = (n if (nl < 0) else al_wrap((nl + 1)))
        l0 = xal_skip_ws_l(text, pos, raw_end)
        l1 = xal_trim_ws_r(text, l0, raw_end)
        if (l0 >= l1):
            return xal_parse_xao1_loop(text, nxt, n, al_wrap((lineno + 1)), st)
        else:
            st2, done, err = xal_xao1_line(text, l0, l1, lineno, st)
            if al_truthy(err):
                return (None, err)
            elif al_truthy(done):
                return xal_xao1_finish(st2, True)
            else:
                return xal_parse_xao1_loop(text, nxt, n, al_wrap((lineno + 1)), st2)

# Parse XAO1 ASCII compiler output inside a temporary arena into a packed XaoObject.
def xal_parse_xao1(text: str):
    r = (
        lambda obj, err:
            [obj, err]
    )(*(xal_parse_xao1_loop(text, 0, al_len(text), 1, [
            None,
            None,
            -1,
            "",
            None,
            None,
            -1,
            "",
            None,
            -1,
            "",
            None,
            -1,
            "",
            None,
            None,
            None,
            {},
            {},
            {},
            {},
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            {},
            {}
        ])))
    return (al_at(r, 0), al_at(r, 1))

# Check whether raw bytes start with a valid 64-bit ARM64 Mach-O MH_OBJECT header (0xFEEDFACF, CPU_TYPE_ARM64).
def xal_macho_arm64_valid_p(bs: str) -> bool:
    return (
        stringp(bs) and
        (
            al_bool((al_len(bs) >= 32)) and
            (
                al_bool(al_num_eq(al_at(bs, 0), 207)) and
                (
                    al_bool(al_num_eq(al_at(bs, 1), 250)) and
                    (
                        al_bool(al_num_eq(al_at(bs, 2), 237)) and
                        (
                            al_bool(al_num_eq(al_at(bs, 3), 254)) and
                            (
                                al_bool(al_num_eq(al_at(bs, 4), 12)) and
                                (
                                    al_bool(al_num_eq(al_at(bs, 5), 0)) and
                                    (
                                        al_bool(al_num_eq(al_at(bs, 6), 0)) and
                                        (
                                            al_bool(al_num_eq(al_at(bs, 7), 1)) and
                                            (
                                                al_bool(al_num_eq(al_at(bs, 12), 1)) and
                                                (
                                                    al_bool(al_num_eq(al_at(bs, 13), 0)) and
                                                    (al_bool(al_num_eq(al_at(bs, 14), 0)) and al_bool(al_num_eq(al_at(bs, 15), 0)))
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

# Read a little-endian unsigned 32-bit integer at byte offset `off` inside `bs`.
# local
def xal_u32_le(bs: str, off: int) -> int:
    return (al_at(bs, off) | (al_wrap((al_at(bs, al_wrap((off + 1))) << 8)) | (al_wrap((al_at(bs, al_wrap((off + 2))) << 16)) | al_wrap((al_at(bs, al_wrap((off + 3))) << 24)))))

# Encode a 32-bit unsigned integer `v` as 4 little-endian raw bytes.
# local
def xal_put_u32_le(v: int) -> str:
    return bytes_concat(
        [
            bytes_byte((v & 255)),
            bytes_byte(((v >> 8) & 255)),
            bytes_byte(((v >> 16) & 255)),
            bytes_byte(((v >> 24) & 255))
        ]
    )

# Scan Mach-O 64-bit load commands to locate `LC_SYMTAB` (cmd == 2); returns `(vec symoff nsyms stroff strsize)` or nil.
# local
def xal_macho_find_symtab(bs: str, off: int, rem: int, n: int) -> Any:
    if ((rem <= 0) or (al_wrap((off + 8)) > n)):
        return None
    else:
        cmd = xal_u32_le(bs, off)
        csz = xal_u32_le(bs, al_wrap((off + 4)))
        if (csz < 8):
            return None
        elif (al_num_eq(cmd, 2) and (csz >= 24) and (al_wrap((off + 24)) <= n)):
            return [
                xal_u32_le(bs, al_wrap((off + 8))),
                xal_u32_le(bs, al_wrap((off + 12))),
                xal_u32_le(bs, al_wrap((off + 16))),
                xal_u32_le(bs, al_wrap((off + 20)))
            ]
        else:
            return xal_macho_find_symtab(bs, al_wrap((off + csz)), al_wrap((rem - 1)), n)

# Extract all external defined (`N_SECT | N_EXT`, non-stab, non-private-ext) symbol names from a Mach-O 64-bit symtab,
# deduplicating `strx` offsets and bounding total extracted bytes to O(N) so hostile overlapping strtab bombs cannot OOM.
# local
def xal_macho_collect_ext_syms(bs: str, symoff: int, i: int, nsyms: int, stroff: int, strlim: int, n: int, seen: dict[int, bool], rem: int, acc: XalStrList) -> XalStrList:
    if ((i >= nsyms) or (rem <= 0)):
        return acc
    else:
        eoff = al_wrap((symoff + al_wrap((i * 16))))
        if (al_wrap((eoff + 16)) > n):
            return acc
        else:
            strx = xal_u32_le(bs, eoff)
            ntype = al_at(bs, al_wrap((eoff + 4)))
            if (al_num_eq(ntype, 15) and
                (strx > 0) and
                (not (strx in seen)) and
                (al_wrap((stroff + strx)) < strlim)):
                s0 = al_wrap((stroff + strx))
                nul = bytes_find_byte_in(bs, s0, strlim, 0)
                s1 = (nul if (nul >= s0) else strlim)
                slen = al_wrap((s1 - s0))
                if ((slen <= 0) or (slen > rem)):
                    return xal_macho_collect_ext_syms(bs, symoff, al_wrap((i + 1)), nsyms, stroff, strlim, n, map_put(seen, strx, True), (0 if (slen > rem) else rem), acc)
                else:
                    return xal_macho_collect_ext_syms(bs, symoff, al_wrap((i + 1)), nsyms, stroff, strlim, n, map_put(seen, strx, True), al_wrap((rem - slen)), cons(al_sub(bs, s0, s1), acc))
            else:
                return xal_macho_collect_ext_syms(bs, symoff, al_wrap((i + 1)), nsyms, stroff, strlim, n, seen, rem, acc)

# Tail-recursively deduplicate adjacent repeats from an already-sorted string list.
# local
def xal_dedup_sorted_strs(xs: XalStrList, prev: Any, acc: XalStrList) -> XalStrList:
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (stringp(prev) and al_equal(x, prev)):
            return xal_dedup_sorted_strs(tail(xs), prev, acc)
        else:
            return xal_dedup_sorted_strs(tail(xs), x, cons(x, acc))

# Extract sorted, deduplicated external defined symbol names from a Mach-O 64-bit object file in O(N log N).
# local
def xal_macho_ext_syms(bs: str) -> XalStrList:
    n = al_len(bs)
    ncmds = (xal_u32_le(bs, 16) if (n >= 32) else 0)
    st = xal_macho_find_symtab(bs, 32, ncmds, n)
    if (st is None):
        return None
    else:
        stroff = al_at(st, 2)
        strsize = al_at(st, 3)
        strlim = (
            n
            if ((stroff < 0) or (stroff > n))
            else (lambda e: (e if (e < n) else n))(al_wrap((stroff + strsize)))
        )
        return xal_dedup_sorted_strs(xal_sort_str_list(xal_macho_collect_ext_syms(bs, al_at(st, 0), 0, al_at(st, 1), stroff, strlim, n, {}, al_wrap((al_wrap((n * 2)) + 65536)), None)), None, None)

# Right-pad ASCII string `s` with spaces to exact width `w` for deterministic BSD `ar` headers.
# local
def xal_ar_pad_right(s: str, w: int) -> str:
    n = al_len(s)
    if (n >= w):
        return al_sub(s, 0, w)
    else:
        return xal_ar_pad_right((s + " "), w)

# Encode one BSD `ar` member header + payload (with even-byte padding).
# local
def xal_ar_member(name: str, mode: str, payload: str) -> str:
    sz = al_len(payload)
    hdr = bytes_concat(
        [
            xal_ar_pad_right(name, 16),
            xal_ar_pad_right("0", 12),
            xal_ar_pad_right("0", 6),
            xal_ar_pad_right("0", 6),
            xal_ar_pad_right(mode, 8),
            xal_ar_pad_right(str(sz), 10),
            "`\n"
        ]
    )
    pad = ("\n" if al_num_eq((sz & 1), 1) else "")
    return bytes_concat([hdr, payload, pad])

# Build `(ranlib-entries-rev . strtab-parts-rev . strtab-len)` for sorted external symbols pointing at `member-off`.
# local
def xal_symdef_build_loop(syms: XalStrList, member_off: int, strx: int, rl_acc: XalStrList, st_acc: XalStrList):
    if (syms is None):
        return (bytes_concat(reverse(rl_acc)), bytes_concat(reverse(st_acc)), strx)
    else:
        s = head(syms)
        entry = bytes_concat([xal_put_u32_le(strx), xal_put_u32_le(member_off)])
        s_nul = (s + bytes_byte(0))
        return xal_symdef_build_loop(tail(syms), member_off, al_wrap((strx + al_len(s_nul))), cons(entry, rl_acc), cons(s_nul, st_acc))

# Return `k` zero bytes for 8-byte alignment padding in BSD `__.SYMDEF SORTED` tables and `#1/N` names.
# local
def xal_nul_pad(k: int, acc: XalStrList) -> str:
    if (k <= 0):
        return bytes_concat(acc)
    else:
        return xal_nul_pad(al_wrap((k - 1)), cons(bytes_byte(0), acc))

# Pack a single Mach-O arm64 `.o` object into a real Apple/BSD `ar` archive with a `__.SYMDEF SORTED` TOC
# and 8-byte aligned 64-bit Mach-O member payload (matching `llvm-ar --format=darwin` and Apple `ld64`).
# local
def xal_bsd_ar_pack(obj_name: str, obj_bytes: str) -> str:
    syms = xal_macho_ext_syms(obj_bytes)
    nsyms = al_len(syms)
    rl_bytes = al_wrap((nsyms * 8))
    st_raw_len = xal_symdef_strtab_len(syms, 0)
    st_pad = (al_wrap((8 - (st_raw_len & 7))) & 7)
    st_len = al_wrap((st_raw_len + st_pad))
    toc_body_len = al_wrap((20 + al_wrap((4 + al_wrap((rl_bytes + al_wrap((4 + st_len))))))))
    obj_off = al_wrap((68 + toc_body_len))
    name_len = al_len(obj_name)
    name_min = al_wrap((name_len + 1))
    ext_name_len = al_wrap((name_min + (al_wrap((4 - (name_min & 7))) & 7)))
    ext_name_bytes = (obj_name + xal_nul_pad(al_wrap((ext_name_len - name_len)), None))
    rl_blob, st_blob, _sl = xal_symdef_build_loop(syms, obj_off, 0, None, None)
    toc_name = ("__.SYMDEF SORTED" + xal_nul_pad(4, None))
    toc_body = bytes_concat(
        [
            toc_name,
            xal_put_u32_le(rl_bytes),
            rl_blob,
            xal_put_u32_le(st_len),
            st_blob,
            xal_nul_pad(st_pad, None)
        ]
    )
    m1 = xal_ar_member("#1/20", "0", toc_body)
    m2 = xal_ar_member(("#1/" + str(ext_name_len)), "100644", (ext_name_bytes + obj_bytes))
    return bytes_concat(["!<arch>\n", m1, m2])

# Sum exact NUL-terminated string table bytes across `syms`.
# local
def xal_symdef_strtab_len(syms: XalStrList, acc: int) -> int:
    if (syms is None):
        return acc
    else:
        return xal_symdef_strtab_len(tail(syms), al_wrap((acc + al_wrap((al_len(head(syms)) + 1)))))

# Extract `(mod-names . import-names)` from top-level parsed forms of one source file.
# local
def xal_macho_scan_forms(forms: Any, mods: XalStrList, imps: XalStrList) -> tuple[XalStrList, XalStrList]:
    if (not pairp(forms)):
        return cons(reverse(mods), reverse(imps))
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") and symbolp(head(tail(f)))):
                mn = string_downcase(str(head(tail(f))))
                sub_res = xal_macho_scan_forms(tail(tail(f)), None, None)
                return xal_macho_scan_forms(tail(forms), cons(mn, mods), append(tail(sub_res), imps))
            elif (al_equal(hn, "import") and symbolp(head(tail(f)))):
                return xal_macho_scan_forms(tail(forms), mods, cons(string_downcase(str(head(tail(f)))), imps))
            else:
                return xal_macho_scan_forms(tail(forms), mods, imps)
        else:
            return xal_macho_scan_forms(tail(forms), mods, imps)

# Parse one source string and return `(mod-names . import-names)` for Mach-O dependency ordering.
# local
def xal_macho_file_meta(src: str) -> tuple[XalStrList, XalStrList]:
    pr = try_parse_lisp(src)
    if al_eq(al_at(pr, 0), sym("ok")):
        return xal_macho_scan_forms(al_at(pr, 1), None, None)
    else:
        return cons(None, None)

# Return true when `xs` is a proper list containing only strings.
# local
def xal_macho_str_list_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and stringp(head(xs))):
        return xal_macho_str_list_p(tail(xs))
    else:
        return None

# Read a cached per-module metadata entry `(mod-names . import-names)` from `cache-dir`, or nil on miss/corruption.
# local
# !caps: (!fs-ro !try)
def xal_macho_read_meta_cache(path: str, mkey: str) -> Any:
    raw = xal_read_input(path)
    if ((raw is None) or
        (al_len(raw) < 74) or
        (not al_equal(al_sub(raw, 0, 7), "ALNMM1\n")) or
        (not al_num_eq(al_at(raw, 71), 10))):
        return None
    else:
        csum = al_sub(raw, 7, 71)
        payload = al_sub(raw, 72, al_len(raw))
        want = xal_sha256_hex(("ALNMM1-SUM\n" + mkey + "\n" + payload))
        if (not al_equal(want, csum)):
            return None
        else:
            pr = try_parse_lisp(payload)
            if (al_eq(al_at(pr, 0), sym("ok")) and
                pairp(al_at(pr, 1)) and
                (tail(al_at(pr, 1)) is None) and
                pairp(head(al_at(pr, 1)))):
                rec = head(al_at(pr, 1))
                if (al_truthy(xal_macho_str_list_p(head(rec))) and al_truthy(xal_macho_str_list_p(tail(rec)))):
                    return rec
                else:
                    return None
            else:
                return None

# Atomically write a key-bound per-module metadata cache entry inside `cache-dir` (mode 0600).
# local
# !caps: (!io !fs !try)
def xal_macho_write_meta_cache(path: str, mkey: str, meta: tuple[XalStrList, XalStrList]) -> Any:
    payload = format_sexp(meta)
    csum = xal_sha256_hex(("ALNMM1-SUM\n" + mkey + "\n" + payload))
    body = ("ALNMM1\n" + csum + "\n" + payload)
    tmp = (path + ".tmp." + str(sys_time_ns()))
    wr = xa_try((lambda : (sys_rename(tmp, path) if al_truthy(bytes_write_file(body, tmp, 384)) else None)))
    if (al_eq(al_at(wr, 0), sym("ok")) and al_truthy(al_at(wr, 1))):
        return None
    else:
        xa_try((lambda : sys_unlink(tmp)))
        return None

# Load or parse per-module metadata for every manifest entry, counting genuine parse cache hits and misses.
# local
# !caps: (!io !fs !try)
def xal_macho_load_metas_loop(idx: int, n: int, fvec: list[Any], src_map: Any, comp_key: str, cache_dir: str, metas_acc: list[Any], mod_owner: dict[str, int], hits: int, misses: int):
    if (idx >= n):
        return (vec(*reverse(metas_acc)), mod_owner, hits, misses)
    else:
        fs = al_at(fvec, idx)
        fpath = al_at(fs, 1)
        fhash = al_at(fs, 4)
        mkey = xal_hash16_multi(["macho-meta-v1", comp_key, fhash])
        mpath = xal_path_join(cache_dir, ("mmeta_" + mkey + ".meta"))
        hit = xal_macho_read_meta_cache(mpath, mkey)
        if (not (hit is None)):
            return xal_macho_load_metas_loop(al_wrap((idx + 1)), n, fvec, src_map, comp_key, cache_dir, cons(hit, metas_acc), xal_macho_reg_mods(head(hit), idx, mod_owner), al_wrap((hits + 1)), misses)
        else:
            cached = (src_map.get(idx) if al_truthy(src_map) else None)
            src = (
                cached
                if al_truthy(cached)
                else al_or(xal_read_matching_source(fpath, fhash), lambda: al_or(xal_read_input(fpath), lambda: ""))
            )
            meta = xal_macho_file_meta(src)
            xal_macho_write_meta_cache(mpath, mkey, meta)
            return xal_macho_load_metas_loop(al_wrap((idx + 1)), n, fvec, src_map, comp_key, cache_dir, cons(meta, metas_acc), xal_macho_reg_mods(head(meta), idx, mod_owner), hits, al_wrap((misses + 1)))

# Record every module name in `mnames` as provided by manifest index `idx` inside `mod-owner`.
# local
def xal_macho_reg_mods(mnames: XalStrList, idx: int, mod_owner: dict[str, int]) -> dict[str, int]:
    if (mnames is None):
        return mod_owner
    else:
        return xal_macho_reg_mods(tail(mnames), idx, map_put(mod_owner, head(mnames), idx))

# Resolve import names of index `idx` to manifest dependency indices (order-independent across the whole manifest).
# local
def xal_macho_imp_idxs(imps: XalStrList, self_idx: int, mod_owner: dict[str, int], acc: list[int]) -> list[int]:
    if (imps is None):
        return reverse(acc)
    else:
        owner = mod_owner.get(head(imps))
        if ((not (owner is None)) and (not al_num_eq(owner, self_idx))):
            return xal_macho_imp_idxs(tail(imps), self_idx, mod_owner, cons(owner, acc))
        else:
            return xal_macho_imp_idxs(tail(imps), self_idx, mod_owner, acc)

# Iterative DFS post-order topological sort over all manifest indices so dependencies always precede importers.
# local
def xal_macho_topo_dfs(stack: list[Any], metas: list[Any], mod_owner: dict[str, int], visiting: dict[int, bool], visited: dict[int, bool], order_rev: list[int]) -> tuple[dict[int, bool], list[int]]:
    if (stack is None):
        return cons(visited, order_rev)
    else:
        fr = head(stack)
        rem = tail(stack)
        tag = head(fr)
        idx = tail(fr)
        if al_eq(tag, sym("done")):
            return xal_macho_topo_dfs(rem, metas, mod_owner, map_del(visiting, idx), map_put(visited, idx, True), cons(idx, order_rev))
        elif ((idx in visited) or (idx in visiting)):
            return xal_macho_topo_dfs(rem, metas, mod_owner, visiting, visited, order_rev)
        else:
            deps = xal_macho_imp_idxs(tail(al_at(metas, idx)), idx, mod_owner, None)
            st1 = cons(cons(sym("done"), idx), rem)
            st2 = xal_macho_push_visit(deps, st1)
            return xal_macho_topo_dfs(st2, metas, mod_owner, map_put(visiting, idx, True), visited, order_rev)

# Push `(cons 'visit idx)` frames onto the DFS stack in reverse so dependencies visit in source order.
# local
def xal_macho_push_visit(idxs: list[int], stack: list[Any]) -> list[Any]:
    if (idxs is None):
        return stack
    else:
        return xal_macho_push_visit(tail(idxs), cons(cons(sym("visit"), head(idxs)), stack))

# Compute a complete topological ordering of manifest indices `0..n-1`.
# local
def xal_macho_topo_all(i: int, n: int, metas: list[Any], mod_owner: dict[str, int], visited: dict[int, bool], order_rev: list[int]) -> list[int]:
    if (i >= n):
        return reverse(order_rev)
    elif (i in visited):
        return xal_macho_topo_all(al_wrap((i + 1)), n, metas, mod_owner, visited, order_rev)
    else:
        res = xal_macho_topo_dfs([cons(sym("visit"), i)], metas, mod_owner, {}, visited, order_rev)
        return xal_macho_topo_all(al_wrap((i + 1)), n, metas, mod_owner, head(res), tail(res))

# Map a list of manifest indices `idxs` to their source paths or hashes from `fstats` vector `fvec`.
# local
def xal_macho_idx_field(idxs: list[int], fvec: list[Any], slot: int, acc: XalStrList) -> XalStrList:
    if (idxs is None):
        return reverse(acc)
    else:
        return xal_macho_idx_field(tail(idxs), fvec, slot, cons(al_at(al_at(fvec, head(idxs)), slot), acc))

# Push repeated `flag val` pairs onto `acc` in original list order.
# local
def xal_dbg_push_kv_loop(flag: str, xs: XalStrList, acc: XalStrList) -> XalStrList:
    if (xs is None):
        return reverse(acc)
    else:
        return xal_dbg_push_kv_loop(flag, tail(xs), cons(head(xs), cons(flag, acc)))

# Push repeated `--debug-map OLD=NEW` pairs onto `acc` preserving exact CLI order.
# local
def xal_dbg_push_map_loop(ps: list[XalStrPair], acc: XalStrList) -> XalStrList:
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xal_dbg_push_map_loop(tail(ps), cons((head(p) + "=" + tail(p)), cons("--debug-map", acc)))

# Build `xa-compile-air-obj-cli` `-g` flags (`--debug-comp-dir`, `--debug-src`, `--debug-map`), or nil when `-g` is off.
def xal_dbg_obj_cli_flags(tc_mode: str, cwd: str, dbg_srcs: XalStrList) -> XalStrList:
    if (not al_truthy(xal_dbg_mode_p(tc_mode))):
        return None
    else:
        pmaps = xal_dbg_extract_maps(tc_mode, 0, None)
        s_flags = xal_dbg_push_kv_loop("--debug-src", dbg_srcs, None)
        m_flags = xal_dbg_push_map_loop(pmaps, None)
        return append(["--debug-comp-dir", cwd], append(s_flags, m_flags))

# Build `xa-compile-air-obj-cli` argv for whole-program Mach-O arm64 compilation, forwarding all supported flags.
# local
def xal_macho_obj_argv(comp_bin: str, tc_mode: str, in_flag: str, in_val: str, out_obj: str, cwd: str, dbg_srcs: XalStrList) -> XalStrList:
    b0 = [
        comp_bin,
        "--call",
        "xa-compile-air-obj-cli",
        "--",
        "--target",
        "aarch64-apple-darwin",
        "--out-obj",
        out_obj
    ]
    b1 = (append(b0, ["-O2"]) if al_truthy(xal_o2_mode_p(tc_mode)) else append(b0, ["-O1"]))
    b2 = (append(b1, ["--strict-types"]) if (string_find(tc_mode, "strict", 0) >= 0) else (append(b1, ["--no-typecheck"]) if (string_find(tc_mode, "notc", 0) >= 0) else b1))
    b3 = (append(b2, ["--verify-ir"]) if (string_find(tc_mode, "verify-ir", 0) >= 0) else b2)
    b4 = (
        append(b3, ["--fp-contract=fast"])
        if (string_find(tc_mode, "+fp-contract=fast", 0) >= 0)
        else b3
    )
    lse = xal_a64_lse_dd_flag(tc_mode)
    dp = xal_a64_dp_dd_flag(tc_mode)
    b5 = (append(b4, [lse]) if al_truthy(lse) else b4)
    b6 = (append(b5, [dp]) if al_truthy(dp) else b5)
    dflags = xal_dbg_obj_cli_flags(tc_mode, cwd, dbg_srcs)
    b7 = (append(b6, dflags) if al_truthy(dflags) else b6)
    return append(b7, [in_flag, in_val])

# Join manifest file paths with trailing newlines for temporary ordered compilation manifests.
# local
def xal_macho_man_lines(ps: XalStrList, acc: XalStrList) -> XalStrList:
    if (ps is None):
        return reverse(acc)
    else:
        return xal_macho_man_lines(tail(ps), cons((head(ps) + "\n"), acc))

# Encode a list of strings as a JSON array of quoted strings.
# local
def xal_macho_json_arr(xs: XalStrList, acc: XalStrList) -> str:
    if (xs is None):
        return ("[" + bytes_concat(reverse(acc)) + "]")
    else:
        return xal_macho_json_arr(tail(xs), cons((("" if (acc is None) else ", ") + xal_json_str(head(xs))), acc))

# Derive a safe executable output path for `.darwin-link.json` that never overwrites a `.a` archive.
# local
def xal_macho_exe_out_path(out_path: str) -> str:
    n = al_len(out_path)
    if ((n > 2) and al_equal(al_sub(out_path, al_wrap((n - 2)), n), ".a")):
        return al_sub(out_path, 0, al_wrap((n - 2)))
    else:
        return (out_path + ".out")

# Build deterministic JSON link plan describing the cached Mach-O `.o` object, BSD archive, and Apple `clang` command.
# local
def xal_macho_link_plan_json(out_path: str, obj_path: str, parse_hits: int, parse_misses: int, obj_hit: bool, dbg_p: bool) -> str:
    exe_out = xal_macho_exe_out_path(out_path)
    cmd = ["clang", "-arch", "arm64", "-Wl,-dead_strip", obj_path, "-o", exe_out]
    return bytes_concat(
        [
            "{\n",
            "  \"target\": \"aarch64-apple-darwin\",\n",
            "  \"archive\": ",
            xal_json_str(out_path),
            ",\n",
            "  \"object\": ",
            xal_json_str(obj_path),
            ",\n",
            "  \"exe_out\": ",
            xal_json_str(exe_out),
            ",\n",
            "  \"link_cmd\": ",
            xal_macho_json_arr(cmd, None),
            ",\n",
            "  \"mod_parse_hits\": ",
            str(parse_hits),
            ",\n",
            "  \"mod_parse_misses\": ",
            str(parse_misses),
            ",\n",
            "  \"obj_hit\": ",
            ("true" if al_truthy(obj_hit) else "false"),
            ",\n",
            "  \"debug\": ",
            ("true" if al_truthy(dbg_p) else "false"),
            "\n",
            "}\n"
        ]
    )

# True when running natively on macOS (`uname -s` == "Darwin") so `clang -arch arm64 -Wl,-dead_strip` can link directly.
# local
# !caps: (!exec !try)
def xal_host_darwin_p() -> bool:
    r = xa_try((lambda : sys_exec(["/usr/bin/uname", "-s"], "")))
    return (
        al_eq(al_at(r, 0), sym("ok")) and
        (
            al_bool(al_num_eq(head(al_at(r, 1)), 0)) and
            al_bool((string_find(head(tail(al_at(r, 1))), "Darwin", 0) >= 0))
        )
    )

# Unlink every file path in `paths`, ignoring missing files.
# local
# !caps: (!fs !try)
def xal_macho_unlink_list(paths: XalStrList) -> Any:
    if (paths is None):
        return None
    else:
        xa_try((lambda : sys_unlink(head(paths))))
        return xal_macho_unlink_list(tail(paths))

# Write scanned `src-map` snapshots (or hash-verified reads) into private `stage-dir` so live source edits cannot poison the Mach-O cache.
# local
# !caps: (!fs !try)
def xal_macho_stage_srcs(idxs: list[int], fvec: list[Any], src_map: Any, stage_dir: str, out_i: int, acc: XalStrList):
    if (idxs is None):
        return (reverse(acc), None)
    else:
        midx = head(idxs)
        fs = al_at(fvec, midx)
        p = al_at(fs, 1)
        fhash = al_at(fs, 4)
        cached = (src_map.get(midx) if al_truthy(src_map) else None)
        src = (cached if al_truthy(cached) else xal_read_matching_source(p, fhash))
        if (not stringp(src)):
            return (reverse(acc), ("Source changed or unreadable during Mach-O staging: " + p))
        else:
            stem = xal_safe_stem(xal_strip_ext(xal_path_basename(p)), "mod")
            sp = xal_path_join(stage_dir, ("u" + str(out_i) + "_" + stem + ".aln"))
            if al_truthy(bytes_write_file(src, sp, 384)):
                return xal_macho_stage_srcs(tail(idxs), fvec, src_map, stage_dir, al_wrap((out_i + 1)), cons(sp, acc))
            else:
                return (reverse(acc), ("Cannot write staged Mach-O source snapshot: " + sp))

# Compile or reuse the cached Mach-O arm64 `.o` object using the verified private compiler snapshot
# and private staged copies of the scanned `src-map` bytes (eliminating mid-build TOCTOU).
# local
# !caps: (!io !fs !exec !try)
def xal_macho_ensure_obj(topo_idxs: list[int], fvec: list[Any], ordered_hashes: XalStrList, src_map: Any, compiler: list[Any], tc_mode: str, cache_dir: str):
    comp_key = al_at(compiler, 1)
    dbg_p = xal_dbg_mode_p(tc_mode)
    cwd = (xal_dbg_cwd() if al_truthy(dbg_p) else "")
    abs_paths = (
        xal_dbg_abs_paths(cwd, xal_macho_idx_field(topo_idxs, fvec, 1, None), None)
        if al_truthy(dbg_p)
        else None
    )
    dbg_srcs = (reverse(abs_paths) if al_truthy(dbg_p) else None)
    okey = (
        xal_hash16_multi(cons(
            "macho-obj-dbg-v1",
            cons(
                comp_key,
                cons("aarch64-apple-darwin", cons(tc_mode, cons(cwd, append(abs_paths, ordered_hashes))))
            )
        ))
        if al_truthy(dbg_p)
        else xal_hash16_multi(cons("macho-obj-v2", cons(comp_key, cons("aarch64-apple-darwin", cons(tc_mode, ordered_hashes)))))
    )
    obj_path = xal_path_join(cache_dir, ("macho_" + okey + ".o"))
    sha_path = xal_path_join(cache_dir, ("macho_" + okey + ".sha256"))
    c_obj = xal_read_input(obj_path)
    c_sha = xal_read_input(sha_path)
    hit_p = (
        (
            (
                al_equal(xal_sha256_hex(("MACHO-OBJ-V2\n" + okey + "\n" + c_obj)), c_sha)
                if al_truthy(xal_macho_arm64_valid_p(c_obj))
                else None
            )
            if stringp(c_sha)
            else None
        )
        if stringp(c_obj)
        else None
    )
    if al_truthy(hit_p):
        return (obj_path, c_obj, True, None)
    else:
        snap0 = al_at(compiler, 0)
        comp_bytes = al_vec_get_or(compiler, 7, None)
        comp_bin = (snap0 if (stringp(snap0) and (al_len(snap0) > 0)) else (xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes) if stringp(comp_bytes) else None))
        if (comp_bin is None):
            return (None, None, None, "Cannot materialize private compiler snapshot for Mach-O build")
        else:
            tmp_tag = str(sys_time_ns())
            stage_dir = (obj_path + ".src." + tmp_tag)
            if (not al_truthy(sys_mkdir(stage_dir))):
                return (None, None, None, ("Cannot create private Mach-O source staging directory: " + stage_dir))
            else:
                staged_paths, serr = xal_macho_stage_srcs(topo_idxs, fvec, src_map, stage_dir, 0, None)
                if al_truthy(serr):
                    xal_macho_unlink_list(staged_paths)
                    xal_rm_empty_stage(stage_dir)
                    return (None, None, None, serr)
                else:
                    tmp_obj = (obj_path + ".tmp." + tmp_tag)
                    single_p = (pairp(staged_paths) and al_bool((tail(staged_paths) is None)))
                    tmp_man = (None if al_truthy(single_p) else (obj_path + ".man." + tmp_tag))
                    _wm = (
                        bytes_write_file(bytes_concat(xal_macho_man_lines(staged_paths, None)), tmp_man, 384)
                        if al_truthy(tmp_man)
                        else None
                    )
                    argv = xal_macho_obj_argv(comp_bin, tc_mode, ("--aln-manifest" if al_truthy(tmp_man) else "--file"), (tmp_man if al_truthy(tmp_man) else head(staged_paths)), tmp_obj, cwd, dbg_srcs)
                    ex = sys_exec(argv, "")
                    if al_truthy(tmp_man):
                        sys_unlink(tmp_man)
                    xal_macho_unlink_list(staged_paths)
                    xal_rm_empty_stage(stage_dir)
                    if (not al_num_eq(head(ex), 0)):
                        sys_unlink(tmp_obj)
                        return (None, None, None, ("Mach-O arm64 compile failed: " + nth(2, ex) + head(tail(ex))))
                    else:
                        bs = xal_read_input(tmp_obj)
                        if (not al_truthy(xal_macho_arm64_valid_p(bs))):
                            sys_unlink(tmp_obj)
                            return (None, None, None, "Invalid Mach-O arm64 object emitted")
                        else:
                            dig = xal_sha256_hex(("MACHO-OBJ-V2\n" + okey + "\n" + bs))
                            tmp_sha = (sha_path + ".tmp." + tmp_tag)
                            ch_ok = al_bool(al_num_eq(head(sys_exec(["/bin/chmod", "0600", tmp_obj], "")), 0))
                            pub_ok = (
                                (
                                    (sys_rename(tmp_sha, sha_path) if al_truthy(sys_rename(tmp_obj, obj_path)) else None)
                                    if al_truthy(bytes_write_file(dig, tmp_sha, 384))
                                    else None
                                )
                                if al_truthy(ch_ok)
                                else None
                            )
                            if al_truthy(pub_ok):
                                return (obj_path, bs, None, None)
                            else:
                                xa_try((lambda : sys_unlink(tmp_obj)))
                                xa_try((lambda : sys_unlink(tmp_sha)))
                                return (None, None, None, ("Cannot publish cached Mach-O object: " + obj_path))

# Human-readable label for a link-plan sidecar path based on its target suffix.
# local
def xal_plan_label(plan_p: str) -> str:
    if (string_find(plan_p, ".win64-link.json", 0) >= 0):
        return "Win64 link plan"
    elif (string_find(plan_p, ".ios-link.json", 0) >= 0):
        return "iOS link plan"
    else:
        return "Darwin link plan"

# Validate link-plan sidecar path against symlinks, directories, cache aliasing, and input aliasing.
# local
# !caps: (!fs-ro !exec !try)
def xal_macho_plan_safe_err(plan_p: str, cache_dir: str, key_path: Any, staging_dir: Any, compiler_label: str, manifest_path: str, user_paths: XalStrList) -> Any:
    lbl = xal_plan_label(plan_p)
    if al_truthy(xal_lstat_symlink_p(plan_p)):
        return ("Refusing symlinked " + lbl + " output: " + plan_p)
    elif al_truthy((lambda st: (nth(3, st) if pairp(st) else None))(xal_lstat_or_err(plan_p))):
        return (lbl + " output is a directory: " + plan_p)
    else:
        calias, cerr = xal_output_cache_alias(plan_p, cache_dir, key_path, None, staging_dir)
        if al_truthy(cerr):
            return cerr
        elif al_truthy(calias):
            return calias
        else:
            ialias, ierr = xal_output_input_alias(plan_p, cons(compiler_label, cons(manifest_path, user_paths)))
            if al_truthy(ierr):
                return ierr
            elif al_truthy(ialias):
                return (lbl + " output aliases a build input: " + ialias)
            else:
                return None

# Publish archive `out-path` and sidecar `plan-p` (each by rename) from a private mode-0700 staging directory, or
# from temp names inside the preflight-verified private output directory ('priv, zero forks, like xal-publish-elf-with-stage).
# local
# !caps: (!io !fs !exec !try)
def xal_macho_publish_pair(out_path: str, ar_bytes: str, plan_p: str, plan_json: str, stage_info: Any) -> Any:
    lbl = xal_plan_label(plan_p)
    have_stage = (al_eq(al_at(stage_info, 0), sym("stage")) if al_truthy(stage_info) else None)
    priv = (al_eq(al_at(stage_info, 0), sym("priv")) if al_truthy(stage_info) else None)
    st_res = (cons(al_at(stage_info, 1), None) if al_truthy(have_stage) else (cons(al_at(stage_info, 1), None) if al_truthy(priv) else (lambda d, e: cons(d, e))(*(xal_output_staging(out_path)))))
    staging = head(st_res)
    serr = tail(st_res)
    if al_truthy(serr):
        return serr
    else:
        odir = (staging if al_truthy(priv) else xal_path_dirname(staging))
        ts = str(sys_time_ns())
        ar_tmp = (
            xal_path_join(odir, (".tmp_mar_" + ts + "_" + al_sub(xal_hash16(out_path), 0, 8)))
            if al_truthy(priv)
            else xal_path_join(staging, "archive.a")
        )
        pl_tmp = (
            xal_path_join(odir, (".tmp_mpl_" + ts + "_" + al_sub(xal_hash16(plan_p), 0, 8)))
            if al_truthy(priv)
            else xal_path_join(staging, "plan.json")
        )
        ar_dst = xal_path_join(odir, xal_path_basename(out_path))
        pl_dst = xal_path_join(odir, xal_path_basename(plan_p))
        w_ar = xa_try((lambda : bytes_write_file(ar_bytes, ar_tmp, 420)))
        w_pl = (
            xa_try((lambda : bytes_write_file(plan_json, pl_tmp, 420)))
            if (al_eq(al_at(w_ar, 0), sym("ok")) and al_truthy(al_at(w_ar, 1)))
            else [sym("err"), None]
        )
        err = (("Cannot write archive: " + out_path) if (not (al_eq(al_at(w_ar, 0), sym("ok")) and al_truthy(al_at(w_ar, 1)))) else (("Cannot write " + lbl + ": " + plan_p) if (not (al_eq(al_at(w_pl, 0), sym("ok")) and al_truthy(al_at(w_pl, 1)))) else (("Cannot publish archive: " + out_path) if (not al_truthy(sys_rename(ar_tmp, ar_dst))) else (("Cannot publish " + lbl + ": " + plan_p) if (not al_truthy(sys_rename(pl_tmp, pl_dst))) else None))))
        if al_truthy(err):
            xa_try((lambda : sys_unlink(ar_tmp)))
            xa_try((lambda : sys_unlink(pl_tmp)))
        if (al_truthy(have_stage) or al_truthy(priv)):
            None
        else:
            xal_rm_empty_stage(staging)
        return err

# True when `p` is an absolute path to a regular executable file accessible via `sys-stat`.
# local
# !caps: (!fs-ro !try)
def xal_darwin_exec_file_p(p: str) -> bool:
    return (
        (
            (
                (
                    lambda st:
                        (
                            pairp(st) and
                            (
                                al_bool(al_num_eq((nth(2, st) & 61440), 32768)) and
                                al_bool((not al_num_eq((nth(2, st) & 73), 0)))
                            )
                        )
                )(xal_stat_quiet(p))
                if al_num_eq(al_at(p, 0), 47)
                else None
            )
            if (al_len(p) > 0)
            else None
        )
        if stringp(p)
        else None
    )

# Locate `dsymutil` via absolute executable `$DSYMUTIL`, `/usr/bin/dsymutil`, `/opt/llvm/bin/dsymutil`, or `PATH`, returning `""` if absent.
# local
# !caps: (!fs-ro !exec !try)
def xal_darwin_find_dsymutil() -> str:
    ev = xal_getenv("DSYMUTIL")
    if (stringp(ev) and al_truthy(xal_darwin_exec_file_p(ev))):
        return ev
    elif al_truthy(xal_darwin_exec_file_p("/usr/bin/dsymutil")):
        return "/usr/bin/dsymutil"
    elif al_truthy(xal_darwin_exec_file_p("/opt/llvm/bin/dsymutil")):
        return "/opt/llvm/bin/dsymutil"
    else:
        r = sys_exec(["/bin/sh", "-c", "command -v dsymutil 2>/dev/null || true"], "")
        o0 = (head(tail(r)) if al_num_eq(head(r), 0) else "")
        n = al_len(o0)
        o = (
            al_sub(o0, 0, al_wrap((n - 1)))
            if ((n > 1) and al_num_eq(al_at(o0, al_wrap((n - 1))), 10))
            else o0
        )
        if al_truthy(xal_darwin_exec_file_p(o)):
            return o
        else:
            return ""

# Run `dsymutil` inside the private staging dir, verify success, then publish `<out>` and `<out>.dSYM` safely.
# local
# !caps: (!fs !exec !try)
def xal_darwin_finish_dsym(dsymutil: str, staged_exe: str, staged_dsym: str, staged_obj: str, out_dst: str) -> Any:
    dsym_dst = (out_dst + ".dSYM")
    dx = sys_exec([dsymutil, "-o", staged_dsym, staged_exe], "")
    xa_try((lambda : sys_unlink(staged_obj)))
    if (not al_num_eq(head(dx), 0)):
        return ("dsymutil failed: " + nth(2, dx) + head(tail(dx)))
    elif (xal_stat_quiet(staged_dsym) is None):
        return ("dsymutil did not produce expected bundle: " + dsym_dst)
    elif al_truthy(xal_lstat_symlink_p(out_dst)):
        return ("Refusing symlinked Darwin output: " + out_dst)
    elif al_truthy((lambda ost: (nth(3, ost) if pairp(ost) else None))(xal_lstat_or_err(out_dst))):
        return ("Darwin output is a directory: " + out_dst)
    elif al_truthy(xal_lstat_symlink_p(dsym_dst)):
        return ("Refusing symlinked dSYM output: " + dsym_dst)
    else:
        if pairp(xal_lstat_or_err(dsym_dst)):
            xal_rm_temp_dir(dsym_dst)
        if (not al_truthy(sys_rename(staged_dsym, dsym_dst))):
            return ("Cannot publish dSYM bundle: " + dsym_dst)
        elif (not al_truthy(sys_rename(staged_exe, out_dst))):
            xal_rm_temp_dir(dsym_dst)
            return ("Cannot publish Darwin executable: " + out_dst)
        else:
            return None

# Link a cached `-g` Mach-O arm64 `.o` on macOS inside a private `mkdtemp` staging dir and publish `<out>` + `<out>.dSYM`.
# local
# !caps: (!io !fs !exec !try)
def xal_darwin_link_dbg(out_path: str, obj_bytes: str, stage_info: Any) -> Any:
    dsym_out = (out_path + ".dSYM")
    base = xal_path_basename(out_path)
    dsymutil = xal_darwin_find_dsymutil()
    if (al_equal(base, "") or al_equal(base, ".") or al_equal(base, "..")):
        return ("Invalid Darwin output path: " + out_path)
    elif al_truthy(xal_lstat_symlink_p(out_path)):
        return ("Refusing symlinked Darwin output: " + out_path)
    elif al_truthy(xal_lstat_symlink_p(dsym_out)):
        return ("Refusing symlinked dSYM output: " + dsym_out)
    elif al_equal(dsymutil, ""):
        return "-g direct Darwin linking requires 'dsymutil' to generate <out>.dSYM (install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)"
    else:
        have_stage = (al_eq(al_at(stage_info, 0), sym("stage")) if al_truthy(stage_info) else None)
        st_res = (
            cons(al_at(stage_info, 1), None)
            if al_truthy(have_stage)
            else (lambda d, e: cons(d, e))(*(xal_output_staging(out_path)))
        )
        staging = head(st_res)
        serr = tail(st_res)
        if al_truthy(serr):
            return serr
        else:
            odir = xal_path_dirname(staging)
            ts = str(sys_time_ns())
            staged_obj = xal_path_join(staging, (".tmp_mobj_" + ts + ".o"))
            staged_exe = xal_path_join(staging, base)
            staged_dsym = xal_path_join(staging, (base + ".dSYM"))
            out_dst = xal_path_join(odir, base)
            w_obj = xa_try((lambda : bytes_write_file(obj_bytes, staged_obj, 384)))
            err = (
                ("Cannot stage Mach-O -g object for Darwin link: " + staged_obj)
                if (not (al_eq(al_at(w_obj, 0), sym("ok")) and al_truthy(al_at(w_obj, 1))))
                else (
                    lambda lx:
                        (
                            ("clang arm64 link failed: " + nth(2, lx) + head(tail(lx)))
                            if (not al_num_eq(head(lx), 0))
                            else xal_darwin_finish_dsym(dsymutil, staged_exe, staged_dsym, staged_obj, out_dst)
                        )
                )(sys_exec(["clang", "-arch", "arm64", "-Wl,-dead_strip", staged_obj, "-o", staged_exe], ""))
            )
            if al_truthy(err):
                xal_rm_temp_dir(staging)
            elif al_truthy(have_stage):
                None
            else:
                xal_rm_empty_stage(staging)
            return err

# Link a cached non-debug Mach-O arm64 `.o` on macOS into a private staging dir and atomically rename to `out-path`.
# local
# !caps: (!io !fs !exec !try)
def xal_darwin_link_plain(out_path: str, obj_path: str, stage_info: Any) -> Any:
    base = xal_path_basename(out_path)
    if (al_equal(base, "") or al_equal(base, ".") or al_equal(base, "..")):
        return ("Invalid Darwin output path: " + out_path)
    elif al_truthy(xal_lstat_symlink_p(out_path)):
        return ("Refusing symlinked Darwin output: " + out_path)
    else:
        have_stage = (al_eq(al_at(stage_info, 0), sym("stage")) if al_truthy(stage_info) else None)
        st_res = (
            cons(al_at(stage_info, 1), None)
            if al_truthy(have_stage)
            else (lambda d, e: cons(d, e))(*(xal_output_staging(out_path)))
        )
        staging = head(st_res)
        serr = tail(st_res)
        if al_truthy(serr):
            return serr
        else:
            odir = xal_path_dirname(staging)
            staged_exe = xal_path_join(staging, base)
            out_dst = xal_path_join(odir, base)
            lx = sys_exec(["clang", "-arch", "arm64", "-Wl,-dead_strip", obj_path, "-o", staged_exe], "")
            err = (("clang arm64 link failed: " + nth(2, lx)) if (not al_num_eq(head(lx), 0)) else (("Refusing symlinked Darwin output: " + out_dst) if al_truthy(xal_lstat_symlink_p(out_dst)) else (("Cannot publish Darwin executable: " + out_dst) if (not al_truthy(sys_rename(staged_exe, out_dst))) else None)))
            if al_truthy(err):
                xal_rm_temp_dir(staging)
            elif al_truthy(have_stage):
                None
            else:
                xal_rm_empty_stage(staging)
            return err

# Incremental Mach-O frontend + object cache builder for `--target aarch64-apple-darwin`.
# Caches per-module metadata/parse results + whole-program Mach-O `.o` object, and emits a valid
# Apple/BSD `__.SYMDEF SORTED` `.a` archive + `.darwin-link.json` (or links directly on macOS).
# !caps: (!io !fs !exec !actors !try)
def xal_build_macho_manifest(manifest_path: str, out_path: str, compiler: list[Any], cache_dir: str, wb_pair: XalIntPair, t_tot0: int):
    nw = (xal_default_workers() if (head(wb_pair) <= 0) else head(wb_pair))
    comp_key = al_at(compiler, 1)
    compiler_label = al_at(compiler, 2)
    key_path = al_vec_get_or(compiler, 5, None)
    staging_dir = al_vec_get_or(compiler, 6, None)
    stage_info = al_vec_get_or(compiler, 8, None)
    pre_upaths = al_vec_get_or(compiler, 9, None)
    tc_mode = al_vec_get_or(compiler, 10, "")
    dbg_p = xal_dbg_mode_p(tc_mode)
    acr_m = xal_acr_mode_of(tc_mode)
    t_scan0 = sys_time_ns()
    if (not al_equal(acr_m, "")):
        return xal_fail_staged(
            stage_info,
            "--acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link"
        )
    else:
        user_paths, merr = ((pre_upaths, None) if al_truthy(pre_upaths) else xal_read_manifest(manifest_path))
        if al_truthy(merr):
            return xal_fail_staged(stage_info, merr)
        else:
            is_ar_out = (
                al_bool((al_len(out_path) >= 2)) and
                al_equal(al_sub(out_path, al_wrap((al_len(out_path) - 2)), al_len(out_path)), ".a")
            )
            use_darwin_ld = (al_bool((not al_truthy(is_ar_out))) if al_truthy(xal_host_darwin_p()) else None)
            plan_p = (out_path + ".darwin-link.json")
            plan_err = (
                None
                if al_truthy(use_darwin_ld)
                else xal_macho_plan_safe_err(plan_p, cache_dir, key_path, staging_dir, compiler_label, manifest_path, user_paths)
            )
            if al_truthy(plan_err):
                return xal_fail_staged(stage_info, plan_err)
            else:
                fstats, src_map, ferr = xal_hash_all_sources_with_srcs(user_paths, nw)
                if al_truthy(ferr):
                    return xal_fail_staged(stage_info, ferr)
                else:
                    fvec = vec(*fstats)
                    n_user = al_len(fvec)
                    metas, mod_owner, parse_hits, parse_misses = xal_macho_load_metas_loop(0, n_user, fvec, src_map, comp_key, cache_dir, None, {}, 0, 0)
                    scan_ns = al_wrap((sys_time_ns() - t_scan0))
                    t_comp0 = sys_time_ns()
                    topo_idxs = xal_macho_topo_all(0, n_user, metas, mod_owner, {}, None)
                    ord_hashes = xal_macho_idx_field(topo_idxs, fvec, 4, None)
                    obj_path, obj_bytes, obj_hit, oerr = xal_macho_ensure_obj(topo_idxs, fvec, ord_hashes, src_map, compiler, tc_mode, cache_dir)
                    if al_truthy(oerr):
                        return xal_fail_staged(stage_info, oerr)
                    else:
                        comp_ns = al_wrap((sys_time_ns() - t_comp0))
                        t_lnk0 = sys_time_ns()
                        link_err = (xal_darwin_link_dbg(out_path, obj_bytes, stage_info) if (al_truthy(use_darwin_ld) and al_truthy(dbg_p)) else (xal_darwin_link_plain(out_path, obj_path, stage_info) if al_truthy(use_darwin_ld) else (
                            lambda ar_bytes:
                                (
                                    lambda plan_json:
                                        xal_macho_publish_pair(out_path, ar_bytes, plan_p, plan_json, stage_info)
                                )(xal_macho_link_plan_json(out_path, obj_path, parse_hits, parse_misses, obj_hit, dbg_p))
                        )(xal_bsd_ar_pack("app.o", obj_bytes))))
                        if al_truthy(link_err):
                            return xal_fail_staged(stage_info, link_err)
                        else:
                            lnk_ns = al_wrap((sys_time_ns() - t_lnk0))
                            tot_ns = al_wrap((sys_time_ns() - t_tot0))
                            out_bs = al_or(xal_read_input(out_path), lambda: "")
                            out_sz = al_len(out_bs)
                            xal_cleanup_stage_info(stage_info)
                            return ([
                                out_path,
                                manifest_path,
                                compiler_label,
                                cache_dir,
                                n_user,
                                n_user,
                                None,
                                parse_hits,
                                parse_misses,
                                parse_hits,
                                parse_misses,
                                obj_hit,
                                None,
                                al_wrap((al_wrap((scan_ns + 50000)) // 100000)),
                                al_wrap((al_wrap((comp_ns + 50000)) // 100000)),
                                0,
                                al_wrap((al_wrap((lnk_ns + 50000)) // 100000)),
                                al_wrap((al_wrap((tot_ns + 50000)) // 100000)),
                                out_sz,
                                al_len(obj_bytes),
                                0,
                                0,
                                0,
                                0,
                                0,
                                "aarch64-apple-darwin",
                                ("" if al_truthy(use_darwin_ld) else plan_p)
                            ], None)

