# [Alien pure view (python) | 88 fns, 6 structs | 21 effectful]
# effects: spawn=3
from __future__ import annotations
from dataclasses import dataclass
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_raft_store

# export: walentry, make-walentry, walentry-term, walentry-index, walentry-tag, walentry-key, walentry-v1, walentry-v2, raftrecovered, make-raftrecovered, raftrecovered-term, raftrecovered-voted-for, raftrecovered-voters, raftrecovered-snap-index, raftrecovered-snap-term, raftrecovered-snap-voters, raftrecovered-snap-kv, raftrecovered-entries, raftrecovered-truncated-tail, raftstorereply, storeack, storerecres, raftstoremsg, storeinitnode, storesavemeta, storeappend, storetruncate, storesavesnap, storeclosenode, storeshutdown, voters-init, voters-has, voters-add, voters-rem, parse-node-id, map-copy-range, map-drop-range, raft-store-node-dir, raft-store-recover-dir, raft-store-actor-start

import result

# One serializable Raft log entry stored in wal.bin.
@dataclass(frozen=True)
class AcrRaftStore__WalEntry:
    term: int
    index: int
    tag: str
    key: str
    v1: str
    v2: str

# Full persistent state recovered from a replica's on-disk data directory.
@dataclass(frozen=True)
class AcrRaftStore__RaftRecovered:
    term: int
    voted_for: int | None
    voters: list[int]
    snap_index: int
    snap_term: int
    snap_voters: list[int]
    snap_kv: dict[str, str]
    entries: list[AcrRaftStore__WalEntry]
    truncated_tail: bool

# Synchronous replies sent by the cluster storage actor back to replicas and router.
@dataclass(frozen=True)
class AcrRaftStore__StoreAck:
    ok: bool
    err: str

@dataclass(frozen=True)
class AcrRaftStore__StoreRecRes:
    res: Result[AcrRaftStore__RaftRecovered, str]

AcrRaftStore__RaftStoreReply = AcrRaftStore__StoreAck | AcrRaftStore__StoreRecRes

# Commands accepted by the per-cluster durable storage actor.
@dataclass(frozen=True)
class AcrRaftStore__StoreInitNode:
    node_id: int
    default_voters: list[int]
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

@dataclass(frozen=True)
class AcrRaftStore__StoreSaveMeta:
    node_id: int
    term: int
    voted_for: int | None
    voters: list[int]
    base_voters: list[int]
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

@dataclass(frozen=True)
class AcrRaftStore__StoreAppend:
    node_id: int
    entries: list[AcrRaftStore__WalEntry]
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

@dataclass(frozen=True)
class AcrRaftStore__StoreTruncate:
    node_id: int
    keep_index: int
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

@dataclass(frozen=True)
class AcrRaftStore__StoreSaveSnap:
    node_id: int
    term: int
    voted_for: int | None
    voters: list[int]
    snap_index: int
    snap_term: int
    snap_voters: list[int]
    snap_kv: dict[str, str]
    rem_entries: list[AcrRaftStore__WalEntry]
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

@dataclass(frozen=True)
class AcrRaftStore__StoreCloseNode:
    node_id: int
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

@dataclass(frozen=True)
class AcrRaftStore__StoreShutdown:
    reply_to: Pid[AcrRaftStore__RaftStoreReply]

AcrRaftStore__RaftStoreMsg = AcrRaftStore__StoreInitNode | AcrRaftStore__StoreSaveMeta | AcrRaftStore__StoreAppend | AcrRaftStore__StoreTruncate | AcrRaftStore__StoreSaveSnap | AcrRaftStore__StoreCloseNode | AcrRaftStore__StoreShutdown

# Build initial sorted voter list (i ... n-1).
# local
def acr_raft_store__voters_init_loop(i: int, n: int, acc: list[int]) -> list[int]:
    if (i >= n):
        return reverse(acc)
    else:
        return acr_raft_store__voters_init_loop(al_wrap((i + 1)), n, cons(i, acc))

# Build initial voter list (0 1 ... n-1) for n nodes.
def acr_raft_store__voters_init(n: int) -> list[int]:
    return acr_raft_store__voters_init_loop(0, n, None)

# True when id is present in voter list vs.
def acr_raft_store__voters_has(vs: list[int], id: int) -> bool:
    if (vs is None):
        return None
    elif al_num_eq(head(vs), id):
        return True
    else:
        return acr_raft_store__voters_has(tail(vs), id)

# Reverse-prepend an i64 prefix onto tail in O(1) stack.
# local
def acr_raft_store__rev_i64_onto(pre: list[int], tail_2: list[int]) -> list[int]:
    if (pre is None):
        return tail_2
    else:
        return acr_raft_store__rev_i64_onto(tail(pre), cons(head(pre), tail_2))

# Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack).
# local
def acr_raft_store__voters_add_go(vs: list[int], id: int, pre: list[int]) -> list[int]:
    if (vs is None):
        return acr_raft_store__rev_i64_onto(pre, [id])
    elif al_num_eq(head(vs), id):
        return acr_raft_store__rev_i64_onto(pre, vs)
    elif (id < head(vs)):
        return acr_raft_store__rev_i64_onto(pre, cons(id, vs))
    else:
        return acr_raft_store__voters_add_go(tail(vs), id, cons(head(vs), pre))

# Insert id into sorted voter list vs without duplicates.
def acr_raft_store__voters_add(vs: list[int], id: int) -> list[int]:
    return acr_raft_store__voters_add_go(vs, id, None)

# Tail-recursive removal of id from voter list vs (O(1) stack).
# local
def acr_raft_store__voters_rem_go(vs: list[int], id: int, pre: list[int]) -> list[int]:
    if (vs is None):
        return reverse(pre)
    elif al_num_eq(head(vs), id):
        return acr_raft_store__rev_i64_onto(pre, tail(vs))
    else:
        return acr_raft_store__voters_rem_go(tail(vs), id, cons(head(vs), pre))

# Remove id from voter list vs.
def acr_raft_store__voters_rem(vs: list[int], id: int) -> list[int]:
    return acr_raft_store__voters_rem_go(vs, id, None)

# Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed.
# local
def acr_raft_store__parse_node_id_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return -1
            else:
                return acr_raft_store__parse_node_id_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return -1

# Parse node ID from config entry key string, returning -1 if invalid.
def acr_raft_store__parse_node_id(s: str) -> int:
    if al_num_eq(al_len(s), 0):
        return -1
    else:
        return acr_raft_store__parse_node_id_loop(s, 0, al_len(s), 0)

# Encode an unsigned 16-bit integer as 2 big-endian bytes.
# local
def acr_raft_store__enc_u16(v: int) -> str:
    return (bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Encode an unsigned 32-bit integer as 4 big-endian bytes.
# local
def acr_raft_store__enc_u32(v: int) -> str:
    return (bytes_byte(((v >> 24) & 255)) + bytes_byte(((v >> 16) & 255)) + bytes_byte(((v >> 8) & 255)) + bytes_byte((v & 255)))

# Encode a 64-bit integer as 8 big-endian bytes.
# local
def acr_raft_store__enc_i64(v: int) -> str:
    return (acr_raft_store__enc_u32(((v >> 32) & 4294967295)) + acr_raft_store__enc_u32((v & 4294967295)))

# Decode an unsigned 16-bit big-endian integer at off.
# local
def acr_raft_store__dec_u16(s: str, off: int) -> int:
    return (al_wrap((al_at(s, off) << 8)) | al_at(s, al_wrap((off + 1))))

# Decode an unsigned 32-bit big-endian integer at off.
# local
def acr_raft_store__dec_u32(s: str, off: int) -> int:
    return (al_wrap((al_at(s, off) << 24)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 16)) | (al_wrap((al_at(s, al_wrap((off + 2))) << 8)) | al_at(s, al_wrap((off + 3))))))

# Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60.
# local
def acr_raft_store__dec_u60(s: str, off: int) -> int:
    hi = acr_raft_store__dec_u32(s, off)
    lo = acr_raft_store__dec_u32(s, al_wrap((off + 4)))
    if (hi >= 268435456):
        return -1
    else:
        return (al_wrap((hi << 32)) | lo)

# Encode a length-prefixed (u32) byte string.
# local
def acr_raft_store__enc_str(s: str) -> str:
    return (acr_raft_store__enc_u32(al_len(s)) + s)

# Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil.
# local
def acr_raft_store__dec_str(s: str, off: int, end: int) -> tuple[str, int] | None:
    if (al_wrap((off + 4)) > end):
        return None
    else:
        n = acr_raft_store__dec_u32(s, off)
        s0 = al_wrap((off + 4))
        s1 = al_wrap((s0 + n))
        if ((n < 0) or (s1 > end)):
            return None
        else:
            return cons(al_sub(s, s0, s1), s1)

# Encode a list of i64 voter IDs with a leading u32 count.
# local
def acr_raft_store__enc_i64_list(xs: list[int], acc: list[str]) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        return acr_raft_store__enc_i64_list(tail(xs), cons(acr_raft_store__enc_i64(head(xs)), acc))

# Encode voter list with count prefix.
# local
def acr_raft_store__enc_voters(vs: list[int]) -> str:
    return (acr_raft_store__enc_u32(al_len(vs)) + acr_raft_store__enc_i64_list(vs, None))

# Decode count non-negative 60-bit voter IDs starting at off.
# local
def acr_raft_store__dec_voters_loop(s: str, off: int, end: int, rem: int, acc: list[int]) -> tuple[list[int], int] | None:
    if al_num_eq(rem, 0):
        return cons(reverse(acc), off)
    elif (al_wrap((off + 8)) > end):
        return None
    else:
        vid = acr_raft_store__dec_u60(s, off)
        if (vid < 0):
            return None
        else:
            return acr_raft_store__dec_voters_loop(s, al_wrap((off + 8)), end, al_wrap((rem - 1)), cons(vid, acc))

# Decode a count-prefixed voter list at off.
# local
def acr_raft_store__dec_voters(s: str, off: int, end: int) -> tuple[list[int], int] | None:
    if (al_wrap((off + 4)) > end):
        return None
    else:
        cnt = acr_raft_store__dec_u32(s, off)
        if ((cnt < 0) or (cnt > 4096)):
            return None
        else:
            return acr_raft_store__dec_voters_loop(s, al_wrap((off + 4)), end, cnt, None)

# Encode a single WalEntry into binary bytes.
# local
def acr_raft_store__enc_wal_entry(e: AcrRaftStore__WalEntry) -> str:
    ts = str(acr_raft_store__walentry_tag(e))
    return (acr_raft_store__enc_i64(acr_raft_store__walentry_term(e)) + acr_raft_store__enc_i64(acr_raft_store__walentry_index(e)) + acr_raft_store__enc_u16(al_len(ts)) + ts + acr_raft_store__enc_str(acr_raft_store__walentry_key(e)) + acr_raft_store__enc_str(acr_raft_store__walentry_v1(e)) + acr_raft_store__enc_str(acr_raft_store__walentry_v2(e)))

# Map serialized tag string back to a canonical Raft command symbol.
# local
def acr_raft_store__tag_from_str(s: str) -> str:
    if al_equal(s, "put"):
        return sym("put")
    elif al_equal(s, "del"):
        return sym("del")
    elif al_equal(s, "cas"):
        return sym("cas")
    elif al_equal(s, "noop"):
        return sym("noop")
    elif al_equal(s, "cfg-add"):
        return sym("cfg-add")
    elif al_equal(s, "cfg-rem"):
        return sym("cfg-rem")
    else:
        return string_to_symbol(s)

# Decode one WalEntry at off within [off, end), enforcing non-negative term and index >= 1.
# local
def acr_raft_store__dec_wal_entry(s: str, off: int, end: int) -> tuple[AcrRaftStore__WalEntry, int] | None:
    if (al_wrap((off + 18)) > end):
        return None
    else:
        tm = acr_raft_store__dec_u60(s, off)
        idx = acr_raft_store__dec_u60(s, al_wrap((off + 8)))
        tlen = acr_raft_store__dec_u16(s, al_wrap((off + 16)))
        t_end = al_wrap((al_wrap((off + 18)) + tlen))
        if ((tm < 0) or (idx < 1) or (t_end > end)):
            return None
        else:
            kr = acr_raft_store__dec_str(s, t_end, end)
            if (kr is None):
                return None
            else:
                v1r = acr_raft_store__dec_str(s, tail(kr), end)
                if (v1r is None):
                    return None
                else:
                    v2r = acr_raft_store__dec_str(s, tail(v1r), end)
                    if (v2r is None):
                        return None
                    else:
                        return cons(
                            acr_raft_store__make_walentry(
                                tm,
                                idx,
                                acr_raft_store__tag_from_str(al_sub(s, al_wrap((off + 18)), t_end)),
                                head(kr),
                                head(v1r),
                                head(v2r)
                            ),
                            tail(v2r)
                        )

# Encode a list of WalEntry records.
# local
def acr_raft_store__enc_entries_loop(es: list[AcrRaftStore__WalEntry], acc: list[str]) -> str:
    if (es is None):
        return bytes_concat(reverse(acc))
    else:
        return acr_raft_store__enc_entries_loop(tail(es), cons(acr_raft_store__enc_wal_entry(head(es)), acc))

# Decode rem WalEntry records starting at off.
# local
def acr_raft_store__dec_entries_loop(s: str, off: int, end: int, rem: int, acc: list[AcrRaftStore__WalEntry]) -> tuple[list[AcrRaftStore__WalEntry], int] | None:
    if al_num_eq(rem, 0):
        return cons(reverse(acc), off)
    else:
        er = acr_raft_store__dec_wal_entry(s, off, end)
        if (er is None):
            return None
        else:
            return acr_raft_store__dec_entries_loop(s, tail(er), end, al_wrap((rem - 1)), cons(head(er), acc))

# Append a 4-byte big-endian CRC32C checksum over payload.
# local
def acr_raft_store__seal_crc(payload: str) -> str:
    return (payload + acr_raft_store__enc_u32(bytes_crc32c(payload, 0, al_len(payload))))

# Verify trailing 4-byte big-endian CRC32C checksum of blob.
# local
def acr_raft_store__verify_crc(blob: str) -> bool:
    n = al_len(blob)
    return (
        al_bool((n >= 4)) and
        al_bool(al_num_eq(bytes_crc32c(blob, 0, al_wrap((n - 4))), acr_raft_store__dec_u32(blob, al_wrap((n - 4)))))
    )

# Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32).
# local
def acr_raft_store__wal_init_crc() -> int:
    return 1381452850

# Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body.
# local
def acr_raft_store__wal_body_crc(prev_crc: int, len_be: str, body: str) -> int:
    buf = ("RWLF" + acr_raft_store__enc_u32(prev_crc) + len_be + body)
    return bytes_crc32c(buf, 0, al_len(buf))

# Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc).
# local
def acr_raft_store__frame_wal_rec(prev_crc: int, body: str) -> tuple[str, int]:
    lbe = acr_raft_store__enc_u32(al_len(body))
    crc = acr_raft_store__wal_body_crc(prev_crc, lbe, body)
    return cons((lbe + acr_raft_store__enc_u32(crc) + body), crc)

# Encode hard-state body shared by meta.bin and WAL-META records.
# local
def acr_raft_store__enc_meta_body(term: int, voted_for: int | None, voters: list[int]) -> str:
    return (acr_raft_store__enc_i64(term) + bytes_byte((0 if (voted_for is None) else 1)) + acr_raft_store__enc_i64((0 if (voted_for is None) else voted_for)) + acr_raft_store__enc_voters(voters))

# Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil.
# local
def acr_raft_store__dec_meta_body(s: str, off: int, end: int) -> tuple[int, int | None, list[int], int] | None:
    if (al_wrap((off + 17)) > end):
        return None
    else:
        tm = acr_raft_store__dec_u60(s, off)
        hv = al_at(s, al_wrap((off + 8)))
        vf = acr_raft_store__dec_u60(s, al_wrap((off + 9)))
        vr = acr_raft_store__dec_voters(s, al_wrap((off + 17)), end)
        if ((vr is None) or (tm < 0) or (hv > 1) or (al_num_eq(hv, 1) and (vf < 0))):
            return None
        else:
            return [tm, (vf if al_num_eq(hv, 1) else None), head(vr), tail(vr)]

# Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer.
# local
def acr_raft_store__encode_meta_file(term: int, voted_for: int | None, voters: list[int], base_voters: list[int]) -> str:
    return acr_raft_store__seal_crc(("RMT1" + acr_raft_store__enc_u32(2) + acr_raft_store__enc_meta_body(term, voted_for, voters) + acr_raft_store__enc_voters(base_voters)))

# Encode KV map entries into binary bytes.
# local
def acr_raft_store__enc_kv_loop(kv: dict[str, str], ks: list[str], acc: list[str]) -> str:
    if (ks is None):
        return bytes_concat(reverse(acc))
    else:
        k = head(ks)
        return acr_raft_store__enc_kv_loop(kv, tail(ks), cons((acr_raft_store__enc_str(k) + acr_raft_store__enc_str(kv.get(k))), acc))

# Decode rem KV pairs starting at off into acc.
# local
def acr_raft_store__dec_kv_loop(s: str, off: int, end: int, rem: int, acc: dict[str, str]) -> tuple[dict[str, str], int] | None:
    if al_num_eq(rem, 0):
        return cons(acc, off)
    else:
        kr = acr_raft_store__dec_str(s, off, end)
        if (kr is None):
            return None
        else:
            vr = acr_raft_store__dec_str(s, tail(kr), end)
            if (vr is None):
                return None
            else:
                return acr_raft_store__dec_kv_loop(s, tail(vr), end, al_wrap((rem - 1)), map_put(acc, head(kr), head(vr)))

# Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer.
# local
def acr_raft_store__encode_snap_file(snap_idx: int, snap_term: int, snap_voters: list[int], kv: dict[str, str]) -> str:
    ks = map_keys(kv)
    return acr_raft_store__seal_crc(("RSN1" + acr_raft_store__enc_i64(snap_idx) + acr_raft_store__enc_i64(snap_term) + acr_raft_store__enc_voters(snap_voters) + acr_raft_store__enc_u32(al_len(ks)) + acr_raft_store__enc_kv_loop(kv, ks, None)))

# Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing.
# local
def acr_raft_store__wal_header() -> str:
    return ("RWL2" + acr_raft_store__enc_u32(2))

# Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc).
# local
def acr_raft_store__encode_wal_meta(prev_crc: int, term: int, voted_for: int | None, voters: list[int]) -> tuple[str, int]:
    return acr_raft_store__frame_wal_rec(prev_crc, (bytes_byte(1) + acr_raft_store__enc_meta_body(term, voted_for, voters)))

# Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc).
# local
def acr_raft_store__encode_wal_append(prev_crc: int, entries: list[AcrRaftStore__WalEntry]) -> tuple[str, int]:
    return acr_raft_store__frame_wal_rec(prev_crc, (bytes_byte(2) + acr_raft_store__enc_u32(al_len(entries)) + acr_raft_store__enc_entries_loop(entries, None)))

# Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc).
# local
def acr_raft_store__encode_wal_truncate(prev_crc: int, keep_index: int) -> tuple[str, int]:
    return acr_raft_store__frame_wal_rec(prev_crc, (bytes_byte(3) + acr_raft_store__enc_i64(keep_index)))

# Per-node storage subdirectory path "<data-dir>/node-<id>".
def acr_raft_store__raft_store_node_dir(data_dir: str, node_id: int) -> str:
    return (data_dir + "/node-" + str(node_id))

# Best-effort create directory path, ignoring EEXIST.
# local
# !caps: (!fs !try)
def acr_raft_store__ensure_dir(path: str) -> bool:
    _ = xa_try((lambda : sys_mkdir(path)))
    return True

# Write all bytes of data to fd at offset off, looping on short writes.
# local
# !caps: !fs
def acr_raft_store__pwrite_all(fd: int, data: str, off: int) -> bool:
    n = al_len(data)
    if al_num_eq(n, 0):
        return True
    else:
        w = fd_pwrite(fd, data, off)
        if (w <= 0):
            return None
        elif al_num_eq(w, n):
            return True
        else:
            return acr_raft_store__pwrite_all(fd, al_sub(data, w, n), al_wrap((off + w)))

# Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
# truncate back to the pre-write size so partial bytes never remain mid-WAL.
# local
# !caps: !fs
def acr_raft_store__append_sync(fd: int, data: str) -> bool:
    n = al_len(data)
    if al_num_eq(n, 0):
        return True
    else:
        pre_sz = fd_size(fd)
        if (pre_sz < 0):
            return None
        else:
            w = fd_write_append(fd, data)
            if (al_num_eq(w, n) and (fd_fdatasync(fd) >= 0)):
                return True
            else:
                fd_ftruncate(fd, pre_sz)
                fd_fdatasync(fd)
                return None

# Atomically write data to path via temp file -> pwrite -> fdatasync -> rename -> fsync-dir.
# local
# !caps: (!fs !try)
def acr_raft_store__write_atomic(dir: str, path: str, data: str) -> Result[bool, str]:
    tmp = (path + ".tmp")
    fd = fd_open(tmp, 86, 420)
    if (fd < 0):
        return err(("open failed: " + tmp))
    else:
        wok = acr_raft_store__pwrite_all(fd, data, 0)
        sok = (al_bool((fd_fdatasync(fd) >= 0)) if al_truthy(wok) else None)
        _ = fd_close(fd)
        if (not al_truthy(sok)):
            return err(("write/fsync failed: " + tmp))
        else:
            rn = xa_try((lambda : sys_rename(tmp, path)))
            if (vecp(rn) and al_eq(al_at(rn, 0), sym("ok")) and al_truthy(al_at(rn, 1))):
                if (fd_fsync_dir(dir) >= 0):
                    return ok(True)
                else:
                    return err(("fsync-dir failed: " + dir))
            else:
                return err(("rename failed: " + tmp + " -> " + path))

# Read entire regular file if it exists: only ENOENT (-2) yields (Ok nil); EACCES/EIO/etc fail loudly.
# local
# !caps: (!fs !try)
def acr_raft_store__read_optional_file(path: str) -> Result[str | None, str]:
    fd = fd_open(path, 64, 0)
    if al_num_eq(fd, -2):
        return ok(None)
    elif (fd < 0):
        return err(("open failed (errno=" + str(al_wrap((0 - fd))) + "): " + path))
    else:
        fd_close(fd)
        r = xa_try((lambda : read_file(path)))
        if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
            return ok(al_at(r, 1))
        else:
            return err(("read failed: " + path))

# Truncate wal.bin at valid-end bytes and fdatasync so torn trailing bytes are removed cleanly.
# local
# !caps: !fs
def acr_raft_store__truncate_wal_file(wal_path: str, valid_end: int) -> Result[bool, str]:
    fd = fd_open(wal_path, 70, 420)
    if (fd < 0):
        return err(("open for truncate failed: " + wal_path))
    else:
        ok1 = (
            (
                acr_raft_store__pwrite_all(fd, acr_raft_store__wal_header(), 0)
                if (fd_ftruncate(fd, 0) >= 0)
                else None
            )
            if al_num_eq(valid_end, 0)
            else al_bool((fd_ftruncate(fd, valid_end) >= 0))
        )
        ok2 = (al_bool((fd_fdatasync(fd) >= 0)) if al_truthy(ok1) else None)
        _ = fd_close(fd)
        if al_truthy(ok2):
            return ok(True)
        else:
            return err(("truncate/fsync failed: " + wal_path))

# Internal mutable replay accumulator threaded through WAL frames.
@dataclass(frozen=True)
class AcrRaftStore__ReplayAcc:
    term: int
    voted_for: int | None
    voters: list[int]
    log: dict[int, AcrRaftStore__WalEntry]
    last_idx: int

# Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs.
# local
def acr_raft_store__drop_after_keys(ks: list[int], m: dict[int, AcrRaftStore__WalEntry], keep: int) -> dict[int, AcrRaftStore__WalEntry]:
    if (ks is None):
        return m
    else:
        k = head(ks)
        return acr_raft_store__drop_after_keys(tail(ks), (map_del(m, k) if (k > keep) else m), keep)

# Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
# Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
# local
def acr_raft_store__drop_after_dense(m: dict[int, AcrRaftStore__WalEntry], idx: int, hi: int) -> dict[int, AcrRaftStore__WalEntry]:
    if (idx > hi):
        return m
    else:
        m1 = (map_del(m, idx) if (idx in m) else m)
        if al_num_eq(idx, hi):
            return m1
        else:
            return acr_raft_store__drop_after_dense(m1, al_wrap((idx + 1)), hi)

# Drop entries with index > keep from m in O(min(hi - keep, |m|)) time.
# local
def acr_raft_store__drop_after(m: dict[int, AcrRaftStore__WalEntry], keep: int, hi: int) -> dict[int, AcrRaftStore__WalEntry]:
    if (hi <= keep):
        return m
    elif ((keep >= 0) and (al_wrap((hi - keep)) <= al_len(m))):
        return acr_raft_store__drop_after_dense(m, al_wrap((keep + 1)), hi)
    else:
        return acr_raft_store__drop_after_keys(map_keys(m), m, keep)

# Insert WalEntry list into log map, tracking max index.
# local
def acr_raft_store__put_entries_loop(es: list[AcrRaftStore__WalEntry], m: dict[int, AcrRaftStore__WalEntry], hi: int) -> tuple[dict[int, AcrRaftStore__WalEntry], int]:
    if (es is None):
        return cons(m, hi)
    else:
        e = head(es)
        idx = acr_raft_store__walentry_index(e)
        return acr_raft_store__put_entries_loop(tail(es), map_put(m, idx, e), (idx if (idx > hi) else hi))

# Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload.
# local
def acr_raft_store__apply_wal_body(acc: AcrRaftStore__ReplayAcc, body: str) -> AcrRaftStore__ReplayAcc | None:
    n = al_len(body)
    if (n < 1):
        return None
    else:
        typ = al_at(body, 0)
        if al_num_eq(typ, 1):
            mr = acr_raft_store__dec_meta_body(body, 1, n)
            if ((mr is None) or (not al_num_eq(al_at(mr, 3), n))):
                return None
            else:
                nt = al_at(mr, 0)
                nv = al_at(mr, 1)
                nvs = al_at(mr, 2)
                ct = acr_raft_store__replayacc_term(acc)
                cv = acr_raft_store__replayacc_voted_for(acc)
                if (nt < ct):
                    return acc
                elif (nt > ct):
                    return acr_raft_store__make_replayacc(
                        nt,
                        nv,
                        nvs,
                        acr_raft_store__replayacc_log(acc),
                        acr_raft_store__replayacc_last_idx(acc)
                    )
                else:
                    return acr_raft_store__make_replayacc(
                        ct,
                        (nv if (cv is None) else cv),
                        nvs,
                        acr_raft_store__replayacc_log(acc),
                        acr_raft_store__replayacc_last_idx(acc)
                    )
        elif al_num_eq(typ, 2):
            if (n < 5):
                return None
            else:
                cnt = acr_raft_store__dec_u32(body, 1)
                er = (None if (cnt > 1048576) else acr_raft_store__dec_entries_loop(body, 5, n, cnt, None))
                if ((er is None) or (not al_num_eq(tail(er), n))):
                    return None
                else:
                    ins = acr_raft_store__put_entries_loop(head(er), acr_raft_store__replayacc_log(acc), acr_raft_store__replayacc_last_idx(acc))
                    return acr_raft_store__replayacc_with_last_idx(
                        acr_raft_store__replayacc_with_log(acc, head(ins)),
                        tail(ins)
                    )
        elif al_num_eq(typ, 3):
            if (not al_num_eq(n, 9)):
                return None
            else:
                keep = acr_raft_store__dec_u60(body, 1)
                if (keep < 0):
                    return None
                else:
                    m1 = acr_raft_store__drop_after(acr_raft_store__replayacc_log(acc), keep, acr_raft_store__replayacc_last_idx(acc))
                    return acr_raft_store__replayacc_with_last_idx(
                        acr_raft_store__replayacc_with_log(acc, m1),
                        (
                            keep
                            if (keep < acr_raft_store__replayacc_last_idx(acc))
                            else acr_raft_store__replayacc_last_idx(acc)
                        )
                    )
        else:
            return None

# O(1) structural pre-filter checking whether data at pos can begin a valid WAL frame within [pos, n).
# local
def acr_raft_store__frame_header_plausible_p(data: str, pos: int, n: int) -> bool:
    if (al_wrap((pos + 9)) > n):
        return None
    else:
        b0 = al_at(data, pos)
        ty = al_at(data, al_wrap((pos + 8)))
        if ((b0 > 2) or (ty < 1) or (ty > 3)):
            return None
        else:
            rlen = acr_raft_store__dec_u32(data, pos)
            rend = al_wrap((al_wrap((pos + 8)) + rlen))
            if ((rlen < 1) or (rlen > 33554432) or (rend > n)):
                return None
            elif al_num_eq(ty, 3):
                return al_bool(al_num_eq(rlen, 9))
            elif al_num_eq(ty, 1):
                return (
                    (
                        (
                            lambda vcnt:
                                (
                                    al_bool((vcnt >= 0)) and
                                    (al_bool((vcnt <= 4096)) and al_bool(al_num_eq(rlen, al_wrap((22 + al_wrap((vcnt * 8)))))))
                                )
                        )(acr_raft_store__dec_u32(data, al_wrap((pos + 26))))
                        if (al_at(data, al_wrap((pos + 17))) <= 1)
                        else None
                    )
                    if (rlen >= 22)
                    else None
                )
            else:
                return (
                    (
                        lambda cnt:
                            (
                                (
                                    (
                                        al_bool(al_num_eq(rlen, 5))
                                        if al_num_eq(cnt, 0)
                                        else al_bool((rlen >= al_wrap((5 + al_wrap((cnt * 30))))))
                                    )
                                    if (cnt <= 1048576)
                                    else None
                                )
                                if (cnt >= 0)
                                else None
                            )
                    )(acr_raft_store__dec_u32(data, al_wrap((pos + 9))))
                    if (rlen >= 5)
                    else None
                )

# True when body is a structurally well-formed WAL record payload (type 1, 2, or 3).
# local
def acr_raft_store__valid_wal_body_p(body: str) -> bool:
    n = al_len(body)
    if (n < 1):
        return None
    else:
        typ = al_at(body, 0)
        if al_num_eq(typ, 1):
            mr = acr_raft_store__dec_meta_body(body, 1, n)
            return (al_bool((not (mr is None))) and al_bool(al_num_eq(al_at(mr, 3), n)))
        elif al_num_eq(typ, 2):
            if (n < 5):
                return None
            else:
                cnt = acr_raft_store__dec_u32(body, 1)
                er = (None if (cnt > 1048576) else acr_raft_store__dec_entries_loop(body, 5, n, cnt, None))
                return (al_bool((not (er is None))) and al_bool(al_num_eq(tail(er), n)))
        elif al_num_eq(typ, 3):
            return (al_bool(al_num_eq(n, 9)) and al_bool((acr_raft_store__dec_u60(body, 1) >= 0)))
        else:
            return None

# Verify a contiguous chain of chained-CRC, structurally valid WAL frames from pos to exact EOF n.
# Returns (cons status remaining-crc-budget) where status is 'found, 'miss, or 'budget-exhausted.
# local
def acr_raft_store__valid_frame_chain_p(data: str, pos: int, n: int, prev_crc: int, frames: int, budget: int) -> tuple[str, int]:
    if al_num_eq(pos, n):
        return cons((sym("found") if (frames > 0) else sym("miss")), budget)
    elif (not al_truthy(acr_raft_store__frame_header_plausible_p(data, pos, n))):
        return cons(sym("miss"), budget)
    else:
        rlen = acr_raft_store__dec_u32(data, pos)
        if (budget < rlen):
            return cons(sym("budget-exhausted"), 0)
        else:
            bstart = al_wrap((pos + 8))
            rend = al_wrap((bstart + rlen))
            rcrc = acr_raft_store__dec_u32(data, al_wrap((pos + 4)))
            body = al_sub(data, bstart, rend)
            budget1 = al_wrap((budget - (rlen if (rlen > 0) else 1)))
            if (al_num_eq(acr_raft_store__wal_body_crc(prev_crc, al_sub(data, pos, al_wrap((pos + 4))), body), rcrc) and
                al_truthy(acr_raft_store__valid_wal_body_p(body))):
                return acr_raft_store__valid_frame_chain_p(data, rend, n, rcrc, al_wrap((frames + 1)), budget1)
            else:
                return cons(sym("miss"), budget1)

# Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n.
# local
def acr_raft_store__has_valid_frame_after_loop(data: str, pos: int, n: int, prev_crc: int, crc_budget: int, steps_left: int) -> str:
    if (al_wrap((pos + 9)) > n):
        return sym("none")
    elif ((steps_left <= 0) or (crc_budget <= 0)):
        return sym("budget-exhausted")
    elif (not al_truthy(acr_raft_store__frame_header_plausible_p(data, pos, n))):
        return acr_raft_store__has_valid_frame_after_loop(data, al_wrap((pos + 1)), n, prev_crc, crc_budget, al_wrap((steps_left - 1)))
    else:
        res = acr_raft_store__valid_frame_chain_p(data, pos, n, prev_crc, 0, crc_budget)
        if al_eq(head(res), sym("found")):
            return sym("found")
        elif al_eq(head(res), sym("budget-exhausted")):
            return sym("budget-exhausted")
        else:
            return acr_raft_store__has_valid_frame_after_loop(data, al_wrap((pos + 1)), n, prev_crc, tail(res), al_wrap((steps_left - 1)))

# Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
# Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
# local
def acr_raft_store__has_valid_frame_after(data: str, pos: int, n: int, prev_crc: int) -> str:
    return acr_raft_store__has_valid_frame_after_loop(data, pos, n, prev_crc, al_wrap((n + 33554432)), n)

# Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget.
# local
def acr_raft_store__classify_tail_scan(data: str, off: int, n: int, rcrc: int, prev_crc: int, acc: AcrRaftStore__ReplayAcc, err_msg: str) -> Result[tuple[AcrRaftStore__ReplayAcc, int, bool, int], str]:
    scan = acr_raft_store__has_valid_frame_after(data, al_wrap((off + 1)), n, rcrc)
    if al_eq(scan, sym("found")):
        return err(err_msg)
    elif al_eq(scan, sym("budget-exhausted")):
        return err("wal recovery scan budget exhausted")
    else:
        return ok([acc, off, True, prev_crc])

# Replay WAL frames from off; returns (Ok #(acc valid-end truncated-p last-crc)) or (Err msg).
# local
def acr_raft_store__replay_wal_loop(data: str, off: int, n: int, prev_crc: int, acc: AcrRaftStore__ReplayAcc) -> Result[tuple[AcrRaftStore__ReplayAcc, int, bool, int], str]:
    if al_num_eq(off, n):
        return ok([acc, off, None, prev_crc])
    elif (al_wrap((n - off)) < 8):
        return ok([acc, off, True, prev_crc])
    else:
        rlen = acr_raft_store__dec_u32(data, off)
        rcrc = acr_raft_store__dec_u32(data, al_wrap((off + 4)))
        body_start = al_wrap((off + 8))
        if ((rlen <= 0) or (rlen > 33554432) or (al_wrap((body_start + rlen)) > n)):
            return acr_raft_store__classify_tail_scan(data, off, n, rcrc, prev_crc, acc, ("corrupted mid-wal frame length at offset " + str(off)))
        else:
            rec_end = al_wrap((body_start + rlen))
            body = al_sub(data, body_start, rec_end)
            actual = acr_raft_store__wal_body_crc(prev_crc, al_sub(data, off, al_wrap((off + 4))), body)
            if (not al_num_eq(actual, rcrc)):
                if al_num_eq(rec_end, n):
                    return acr_raft_store__classify_tail_scan(data, off, n, rcrc, prev_crc, acc, ("corrupted wal frame crc at offset " + str(off)))
                else:
                    return err(("corrupted wal frame crc at offset " + str(off)))
            else:
                acc1 = acr_raft_store__apply_wal_body(acc, body)
                if (acc1 is None):
                    if al_num_eq(rec_end, n):
                        return acr_raft_store__classify_tail_scan(data, off, n, rcrc, prev_crc, acc, ("corrupted wal record body at offset " + str(off)))
                    else:
                        return err(("corrupted wal record body at offset " + str(off)))
                else:
                    return acr_raft_store__replay_wal_loop(data, rec_end, n, rcrc, acc1)

# Collect map keys strictly greater than snap-idx.
# local
def acr_raft_store__post_snap_keys(ks: list[int], snap_idx: int, acc: list[int]) -> list[int]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return acr_raft_store__post_snap_keys(tail(ks), snap_idx, (cons(k, acc) if (k > snap_idx) else acc))

# Reverse-append xs onto tail.
# local
def acr_raft_store__rev_append_i64s(xs: list[int], tail_2: list[int]) -> list[int]:
    if (xs is None):
        return tail_2
    else:
        return acr_raft_store__rev_append_i64s(tail(xs), cons(head(xs), tail_2))

# Split list xs into two halves (a . b) for O(n log n) merge sort.
# local
def acr_raft_store__split_i64s(xs: list[int], a: list[int], b: list[int]) -> tuple[list[int], list[int]]:
    if (xs is None):
        return cons(a, b)
    else:
        return acr_raft_store__split_i64s(tail(xs), b, cons(head(xs), a))

# Merge two ascending i64 lists tail-recursively.
# local
def acr_raft_store__merge_i64s(a: list[int], b: list[int], acc: list[int]) -> list[int]:
    if (a is None):
        return acr_raft_store__rev_append_i64s(acc, b)
    elif (b is None):
        return acr_raft_store__rev_append_i64s(acc, a)
    elif (head(a) <= head(b)):
        return acr_raft_store__merge_i64s(tail(a), b, cons(head(a), acc))
    else:
        return acr_raft_store__merge_i64s(a, tail(b), cons(head(b), acc))

# Sort an i64 list in ascending order in O(n log n).
# local
def acr_raft_store__sort_i64s(xs: list[int]) -> list[int]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        sp = acr_raft_store__split_i64s(xs, None, None)
        return acr_raft_store__merge_i64s(acr_raft_store__sort_i64s(head(sp)), acr_raft_store__sort_i64s(tail(sp)), None)

# Gather WalEntry records for sorted ascending indices ks.
# local
def acr_raft_store__collect_by_keys(m: dict[int, AcrRaftStore__WalEntry], ks: list[int], acc: list[AcrRaftStore__WalEntry]) -> list[AcrRaftStore__WalEntry]:
    if (ks is None):
        return reverse(acc)
    else:
        return acr_raft_store__collect_by_keys(m, tail(ks), cons(m.get(head(ks)), acc))

# Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
# Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
# local
def acr_raft_store__collect_post_snap_dense(m: dict[int, AcrRaftStore__WalEntry], idx: int, hi: int, acc: list[AcrRaftStore__WalEntry]) -> list[AcrRaftStore__WalEntry]:
    if (idx > hi):
        return reverse(acc)
    else:
        acc1 = (cons(m.get(idx), acc) if (idx in m) else acc)
        if al_num_eq(idx, hi):
            return reverse(acc1)
        else:
            return acr_raft_store__collect_post_snap_dense(m, al_wrap((idx + 1)), hi, acc1)

# Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback.
# local
def acr_raft_store__collect_post_snap(m: dict[int, AcrRaftStore__WalEntry], snap_idx: int, hi: int) -> list[AcrRaftStore__WalEntry]:
    if ((hi <= snap_idx) or al_num_eq(al_len(m), 0)):
        return None
    elif ((snap_idx >= 0) and (al_wrap((hi - snap_idx)) <= al_wrap((2 * al_len(m))))):
        return acr_raft_store__collect_post_snap_dense(m, al_wrap((snap_idx + 1)), hi, None)
    else:
        return acr_raft_store__collect_by_keys(m, acr_raft_store__sort_i64s(acr_raft_store__post_snap_keys(map_keys(m), snap_idx, None)), None)

# Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err.
# local
def acr_raft_store__decode_snap_file(blob: str) -> Result[tuple[int, int, list[int], dict[str, str]], str]:
    n = al_len(blob)
    if ((n < 28) or
        (not al_equal(al_sub(blob, 0, 4), "RSN1")) or
        (not al_truthy(acr_raft_store__verify_crc(blob)))):
        return err("corrupted snap.bin header or crc")
    else:
        end = al_wrap((n - 4))
        sidx = acr_raft_store__dec_u60(blob, 4)
        stm = acr_raft_store__dec_u60(blob, 12)
        vr = acr_raft_store__dec_voters(blob, 20, end)
        if ((sidx < 0) or (stm < 0) or (vr is None) or (al_wrap((tail(vr) + 4)) > end)):
            return err("corrupted snap.bin voters")
        else:
            kcnt = acr_raft_store__dec_u32(blob, tail(vr))
            kvr = acr_raft_store__dec_kv_loop(blob, al_wrap((tail(vr) + 4)), end, kcnt, {})
            if ((kvr is None) or (not al_num_eq(tail(kvr), end))):
                return err("corrupted snap.bin kv payload")
            else:
                return ok([sidx, stm, head(vr), head(kvr)])

# Decode meta.bin bytes (v1 or v2 with immutable base-voters) into #(term voted-for voters base-voters) or Err.
# local
def acr_raft_store__decode_meta_file(blob: str) -> Result[tuple[int, int | None, list[int], list[int]], str]:
    n = al_len(blob)
    if ((n < 29) or
        (not al_equal(al_sub(blob, 0, 4), "RMT1")) or
        (not al_truthy(acr_raft_store__verify_crc(blob)))):
        return err("corrupted meta.bin header or crc")
    else:
        ver = acr_raft_store__dec_u32(blob, 4)
        end = al_wrap((n - 4))
        if al_num_eq(ver, 1):
            mr = acr_raft_store__dec_meta_body(blob, 8, end)
            if ((mr is None) or (not al_num_eq(al_at(mr, 3), end))):
                return err("corrupted meta.bin body")
            else:
                return ok([al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), None])
        elif al_num_eq(ver, 2):
            mr = acr_raft_store__dec_meta_body(blob, 8, end)
            if (mr is None):
                return err("corrupted meta.bin body")
            else:
                br = acr_raft_store__dec_voters(blob, al_at(mr, 3), end)
                if ((br is None) or (not al_num_eq(tail(br), end))):
                    return err("corrupted meta.bin base-voters")
                else:
                    return ok([al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), head(br)])
        else:
            return err("unsupported meta.bin version")

# Internal recovery helper returning (Ok (cons RaftRecovered last-wal-crc)) or (Err msg).
# local
# !caps: (!fs !try)
def acr_raft_store__recover_dir_with_crc(dir: str, default_voters: list[int]) -> Result[tuple[AcrRaftStore__RaftRecovered, int], str]:
    sr = acr_raft_store__read_optional_file((dir + "/snap.bin"))
    __xar_m = sr
    if False:
        return err(e)
    elif False:
        snap_res = (ok([0, 0, default_voters, {}]) if (sblob is None) else acr_raft_store__decode_snap_file(sblob))
        __xar_m_2 = snap_res
        if False:
            return err(e)
        elif False:
            mr = acr_raft_store__read_optional_file((dir + "/meta.bin"))
            __xar_m_3 = mr
            if False:
                return err(e)
            elif False:
                meta_res = (
                    ok([0, None, al_at(sp0, 2), al_at(sp0, 2)])
                    if (mblob is None)
                    else acr_raft_store__decode_meta_file(mblob)
                )
                __xar_m_4 = meta_res
                if False:
                    return err(e)
                elif False:
                    base_vs = (al_at(mp, 3) if ((sblob is None) and (not (al_at(mp, 3) is None))) else al_at(sp0, 2))
                    sp = [al_at(sp0, 0), al_at(sp0, 1), base_vs, al_at(sp0, 3)]
                    return acr_raft_store__recover_wal_stage(dir, sp, [al_at(mp, 0), al_at(mp, 1), al_at(mp, 2)])
                else:
                    return None
            else:
                return None
        else:
            return None
    else:
        return None

# Replay snapshot + metadata + WAL from dir, truncating any torn tail and rejecting mid-file corruption.
# !caps: (!fs !try)
def acr_raft_store__raft_store_recover_dir(dir: str, default_voters: list[int]) -> Result[AcrRaftStore__RaftRecovered, str]:
    __xar_m = acr_raft_store__recover_dir_with_crc(dir, default_voters)
    if False:
        return err(e)
    elif False:
        return ok(head(pr))
    else:
        return None

# Stage 2 of recovery: replay wal.bin on top of decoded snapshot sp and metadata mp, returning last CRC.
# local
# !caps: (!fs !try)
def acr_raft_store__recover_wal_stage(dir: str, sp: tuple[int, int, list[int], dict[str, str]], mp: tuple[int, int | None, list[int]]) -> Result[tuple[AcrRaftStore__RaftRecovered, int], str]:
    wal_path = (dir + "/wal.bin")
    wr = acr_raft_store__read_optional_file(wal_path)
    acc0 = acr_raft_store__make_replayacc(al_at(mp, 0), al_at(mp, 1), al_at(mp, 2), {}, al_at(sp, 0))
    icrc = acr_raft_store__wal_init_crc()
    __xar_m = wr
    if False:
        return err(e)
    elif False:
        if ((wblob is None) or al_num_eq(al_len(wblob), 0)):
            return ok(
                cons(
                    acr_raft_store__make_raftrecovered(
                        al_at(mp, 0),
                        al_at(mp, 1),
                        al_at(mp, 2),
                        al_at(sp, 0),
                        al_at(sp, 1),
                        al_at(sp, 2),
                        al_at(sp, 3),
                        None,
                        None
                    ),
                    icrc
                )
            )
        elif (al_len(wblob) < 8):
            __xar_m_2 = acr_raft_store__truncate_wal_file(wal_path, 0)
            if False:
                return err(e)
            elif False:
                return ok(
                    cons(
                        acr_raft_store__make_raftrecovered(
                            al_at(mp, 0),
                            al_at(mp, 1),
                            al_at(mp, 2),
                            al_at(sp, 0),
                            al_at(sp, 1),
                            al_at(sp, 2),
                            al_at(sp, 3),
                            None,
                            True
                        ),
                        icrc
                    )
                )
            else:
                return None
        elif ((not al_equal(al_sub(wblob, 0, 4), "RWL2")) or
            (not al_num_eq(acr_raft_store__dec_u32(wblob, 4), 2))):
            return err("corrupted wal.bin magic header")
        else:
            __xar_m_2 = acr_raft_store__replay_wal_loop(wblob, 8, al_len(wblob), icrc, acc0)
            if False:
                return err(e)
            elif False:
                acc1 = al_at(res, 0)
                valid_end = al_at(res, 1)
                trunc_p = al_at(res, 2)
                last_crc = al_at(res, 3)
                tr_ok = (acr_raft_store__truncate_wal_file(wal_path, valid_end) if al_truthy(trunc_p) else ok(True))
                __xar_m_3 = tr_ok
                if False:
                    return err(e)
                elif False:
                    es = acr_raft_store__collect_post_snap(acr_raft_store__replayacc_log(acc1), al_at(sp, 0), acr_raft_store__replayacc_last_idx(acc1))
                    return ok(
                        cons(
                            acr_raft_store__make_raftrecovered(
                                acr_raft_store__replayacc_term(acc1),
                                acr_raft_store__replayacc_voted_for(acc1),
                                acr_raft_store__replayacc_voters(acc1),
                                al_at(sp, 0),
                                al_at(sp, 1),
                                al_at(sp, 2),
                                al_at(sp, 3),
                                es,
                                trunc_p
                            ),
                            last_crc
                        )
                    )
                else:
                    return None
            else:
                return None
    else:
        return None

# Per-cluster open WAL descriptors and latest chained-CRC per node.
@dataclass(frozen=True)
class AcrRaftStore__StoreHandles:
    fds: dict[int, int]
    crcs: dict[int, int]

# Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file.
# local
# !caps: !fs
def acr_raft_store__open_wal_append(dir: str) -> int:
    wpath = (dir + "/wal.bin")
    fd = fd_open(wpath, 102, 420)
    if (fd < 0):
        return -1
    else:
        sz = fd_size(fd)
        if al_num_eq(sz, 0):
            if (al_truthy(acr_raft_store__append_sync(fd, acr_raft_store__wal_header())) and
                (fd_fsync_dir(dir) >= 0)):
                return fd
            else:
                fd_close(fd)
                return -1
        else:
            return fd

# Close an open WAL fd and drop its cached chain CRC for node-id if present.
# local
# !caps: !fs
def acr_raft_store__close_node_handle(h: AcrRaftStore__StoreHandles, node_id: int) -> AcrRaftStore__StoreHandles:
    fds = acr_raft_store__storehandles_fds(h)
    crcs = acr_raft_store__storehandles_crcs(h)
    if (node_id in fds):
        fd = fds.get(node_id)
        if (fd >= 0):
            fd_close(fd)
        else:
            0
        return acr_raft_store__make_storehandles(
            map_del(fds, node_id),
            (map_del(crcs, node_id) if (node_id in crcs) else crcs)
        )
    else:
        return acr_raft_store__make_storehandles(fds, (map_del(crcs, node_id) if (node_id in crcs) else crcs))

# Close all open WAL fds on shutdown.
# local
# !caps: !fs
def acr_raft_store__close_all_fds(fds: dict[int, int], ks: list[int]) -> bool:
    if (ks is None):
        return True
    else:
        fd = fds.get(head(ks))
        if (fd >= 0):
            fd_close(fd)
        else:
            0
        return acr_raft_store__close_all_fds(fds, tail(ks))

# Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd.
# local
# !caps: (!fs !actors !try)
def acr_raft_store__handle_init_node(data_dir: str, h: AcrRaftStore__StoreHandles, node_id: int, default_voters: list[int], reply_to: Pid[AcrRaftStore__RaftStoreReply]) -> AcrRaftStore__StoreHandles:
    acr_raft_store__ensure_dir(data_dir)
    ndir = acr_raft_store__raft_store_node_dir(data_dir, node_id)
    _ = acr_raft_store__ensure_dir(ndir)
    h0 = acr_raft_store__close_node_handle(h, node_id)
    __xar_m = acr_raft_store__recover_dir_with_crc(ndir, default_voters)
    if False:
        send(reply_to, AcrRaftStore__StoreRecRes(err(e)))
        return h0
    elif False:
        rec = head(pr)
        last_crc = tail(pr)
        mpath = (ndir + "/meta.bin")
        mexist = acr_raft_store__read_optional_file(mpath)
        init_meta_res = (lambda __xar_m_2: (
            err(e)
            if False
            else (
                acr_raft_store__write_atomic(ndir, mpath, acr_raft_store__encode_meta_file(acr_raft_store__raftrecovered_term(rec), acr_raft_store__raftrecovered_voted_for(rec), acr_raft_store__raftrecovered_voters(rec), acr_raft_store__raftrecovered_snap_voters(rec)))
                if False
                else (ok(True) if False else None)
            )
        ))(mexist)
        __xar_m_2 = init_meta_res
        if False:
            send(reply_to, AcrRaftStore__StoreRecRes(err(e)))
            return h0
        elif False:
            fd = acr_raft_store__open_wal_append(ndir)
            if (fd < 0):
                send(reply_to, AcrRaftStore__StoreRecRes(err(("failed to open wal.bin in " + ndir))))
                return h0
            else:
                send(reply_to, AcrRaftStore__StoreRecRes(ok(rec)))
                return acr_raft_store__make_storehandles(
                    map_put(acr_raft_store__storehandles_fds(h0), node_id, fd),
                    map_put(acr_raft_store__storehandles_crcs(h0), node_id, last_crc)
                )
        else:
            return None
    else:
        return None

# Handle StoreSaveSnap: atomic snap.bin + atomic meta.bin + atomic compacted wal.bin rewrite.
# Keeps the old WAL fd and chain CRC intact until the replacement wal.bin is atomically renamed and reopened.
# local
# !caps: (!fs !actors !try)
def acr_raft_store__handle_save_snap(data_dir: str, h: AcrRaftStore__StoreHandles, node_id: int, term: int, voted_for: int | None, voters: list[int], sidx: int, sterm: int, svoters: list[int], skv: dict[str, str], rem: list[AcrRaftStore__WalEntry], reply_to: Pid[AcrRaftStore__RaftStoreReply]) -> AcrRaftStore__StoreHandles:
    ndir = acr_raft_store__raft_store_node_dir(data_dir, node_id)
    sbytes = acr_raft_store__encode_snap_file(sidx, sterm, svoters, skv)
    __xar_m = acr_raft_store__write_atomic(ndir, (ndir + "/snap.bin"), sbytes)
    if False:
        send(reply_to, AcrRaftStore__StoreAck(None, e))
        return h
    elif False:
        mbytes = acr_raft_store__encode_meta_file(term, voted_for, voters, svoters)
        __xar_m_2 = acr_raft_store__write_atomic(ndir, (ndir + "/meta.bin"), mbytes)
        if False:
            send(reply_to, AcrRaftStore__StoreAck(None, e))
            return h
        elif False:
            mfr = acr_raft_store__encode_wal_meta(acr_raft_store__wal_init_crc(), term, voted_for, voters)
            afr = (cons("", tail(mfr)) if (rem is None) else acr_raft_store__encode_wal_append(tail(mfr), rem))
            wbytes = (acr_raft_store__wal_header() + head(mfr) + head(afr))
            final_crc = tail(afr)
            __xar_m_3 = acr_raft_store__write_atomic(ndir, (ndir + "/wal.bin"), wbytes)
            if False:
                send(reply_to, AcrRaftStore__StoreAck(None, e))
                return h
            elif False:
                new_fd = acr_raft_store__open_wal_append(ndir)
                if (new_fd < 0):
                    h0 = acr_raft_store__close_node_handle(h, node_id)
                    send(reply_to, AcrRaftStore__StoreAck(None, "reopen wal failed"))
                    return h0
                else:
                    h0 = acr_raft_store__close_node_handle(h, node_id)
                    send(reply_to, AcrRaftStore__StoreAck(True, ""))
                    return acr_raft_store__make_storehandles(
                        map_put(acr_raft_store__storehandles_fds(h0), node_id, new_fd),
                        map_put(acr_raft_store__storehandles_crcs(h0), node_id, final_crc)
                    )
            else:
                return None
        else:
            return None
    else:
        return None

# Append one pre-encoded chained WAL frame for nid, updating its chain CRC iff append-sync succeeds.
# local
# !caps: !fs
def acr_raft_store__append_chained_frame(h: AcrRaftStore__StoreHandles, nid: int, fr: tuple[str, int]) -> tuple[bool, AcrRaftStore__StoreHandles]:
    fds = acr_raft_store__storehandles_fds(h)
    fd = al_map_get_or(fds, nid, -1)
    ok = (acr_raft_store__append_sync(fd, fr[0]) if (fd >= 0) else None)
    if al_truthy(ok):
        return cons(
            True,
            acr_raft_store__make_storehandles(fds, map_put(acr_raft_store__storehandles_crcs(h), nid, fr[1]))
        )
    else:
        return cons(None, h)

# Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster.
# local
# !caps: (!fs !actors !try)
def acr_raft_store__store_actor_loop(data_dir: str, h: AcrRaftStore__StoreHandles) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRaftStore__StoreInitNode(nid, dflt, reply_to):
            return acr_raft_store__store_actor_loop(data_dir, acr_raft_store__handle_init_node(data_dir, h, nid, dflt, reply_to))
        case AcrRaftStore__StoreSaveMeta(nid, term, vf, voters, base_voters, reply_to):
            ndir = acr_raft_store__raft_store_node_dir(data_dir, nid)
            prev = al_map_get_or(acr_raft_store__storehandles_crcs(h), nid, acr_raft_store__wal_init_crc())
            res1 = acr_raft_store__append_chained_frame(h, nid, acr_raft_store__encode_wal_meta(prev, term, vf, voters))
            ok1 = head(res1)
            h1 = tail(res1)
            ok2 = (
                (lambda __xar_m: (True if False else (None if False else None)))(acr_raft_store__write_atomic(ndir, (ndir + "/meta.bin"), acr_raft_store__encode_meta_file(term, vf, voters, base_voters)))
                if al_truthy(ok1)
                else None
            )
            send(reply_to, AcrRaftStore__StoreAck(ok2, ("" if al_truthy(ok2) else "save-meta failed")))
            return acr_raft_store__store_actor_loop(data_dir, h1)
        case AcrRaftStore__StoreAppend(nid, entries, reply_to):
            if (entries is None):
                send(reply_to, AcrRaftStore__StoreAck(True, ""))
                return acr_raft_store__store_actor_loop(data_dir, h)
            else:
                prev = al_map_get_or(acr_raft_store__storehandles_crcs(h), nid, acr_raft_store__wal_init_crc())
                res = acr_raft_store__append_chained_frame(h, nid, acr_raft_store__encode_wal_append(prev, entries))
                ok = head(res)
                send(reply_to, AcrRaftStore__StoreAck(ok, ("" if al_truthy(ok) else "wal-append failed")))
                return acr_raft_store__store_actor_loop(data_dir, tail(res))
        case AcrRaftStore__StoreTruncate(nid, keep_idx, reply_to):
            prev = al_map_get_or(acr_raft_store__storehandles_crcs(h), nid, acr_raft_store__wal_init_crc())
            res = acr_raft_store__append_chained_frame(h, nid, acr_raft_store__encode_wal_truncate(prev, keep_idx))
            ok = head(res)
            send(reply_to, AcrRaftStore__StoreAck(ok, ("" if al_truthy(ok) else "wal-truncate failed")))
            return acr_raft_store__store_actor_loop(data_dir, tail(res))
        case AcrRaftStore__StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to):
            return acr_raft_store__store_actor_loop(data_dir, acr_raft_store__handle_save_snap(data_dir, h, nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to))
        case AcrRaftStore__StoreCloseNode(nid, reply_to):
            h1 = acr_raft_store__close_node_handle(h, nid)
            send(reply_to, AcrRaftStore__StoreAck(True, ""))
            return acr_raft_store__store_actor_loop(data_dir, h1)
        case AcrRaftStore__StoreShutdown(reply_to):
            acr_raft_store__close_all_fds(acr_raft_store__storehandles_fds(h), map_keys(acr_raft_store__storehandles_fds(h)))
            send(reply_to, AcrRaftStore__StoreAck(True, ""))
            return sym("stopped")

# Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use.
# local
# !caps: (!fs !actors !try)
def acr_raft_store__dispatch_to_node(data_dir: str, workers: dict[int, Pid[AcrRaftStore__RaftStoreMsg]], nid: int, msg: AcrRaftStore__RaftStoreMsg) -> dict[int, Pid[AcrRaftStore__RaftStoreMsg]]:
    if (nid in workers):
        send(workers.get(nid), msg)
        return workers
    else:
        w = spawn(acr_raft_store__store_actor_loop, [data_dir, acr_raft_store__make_storehandles({}, {})])
        send(w, msg)
        return map_put(workers, nid, w)

# Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs.
# local
# !caps: !actors
def acr_raft_store__send_shutdown_all(workers: dict[int, Pid[AcrRaftStore__RaftStoreMsg]], keys: list[int], pend: dict[Pid[AcrRaftStore__RaftStoreMsg], bool]) -> dict[Pid[AcrRaftStore__RaftStoreMsg], bool]:
    if (keys is None):
        return pend
    else:
        w = workers.get(head(keys))
        monitor(w)
        send(w, AcrRaftStore__StoreShutdown(self()))
        return acr_raft_store__send_shutdown_all(workers, tail(keys), map_put(pend, w, True))

# Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
# workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
# per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
# local
# !caps: !actors
def acr_raft_store__await_shutdown_all(pend: dict[Pid[AcrRaftStore__RaftStoreMsg], bool], total: int, acks: int, ok: bool) -> bool:
    if al_num_eq(al_len(pend), 0):
        return (al_bool(al_num_eq(acks, total)) if al_truthy(ok) else None)
    else:
        __xar_msg = recv_timeout(5000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRaftStore__StoreAck(b, _):
                    return acr_raft_store__await_shutdown_all(pend, total, al_wrap((acks + 1)), (b if al_truthy(ok) else None))
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and (p in pend)):
                    return acr_raft_store__await_shutdown_all(map_del(pend, p), total, acks, ok)

# Dispatcher actor routing each replica's disk operations to its own per-node storage worker so
# independent replicas execute WAL/meta/snapshot fsyncs concurrently without cross-node serialization.
# local
# !caps: (!fs !actors !try)
def acr_raft_store__store_dispatch_loop(data_dir: str, workers: dict[int, Pid[AcrRaftStore__RaftStoreMsg]]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRaftStore__StoreInitNode(nid, dflt, reply_to):
            return acr_raft_store__store_dispatch_loop(data_dir, acr_raft_store__dispatch_to_node(data_dir, workers, nid, AcrRaftStore__StoreInitNode(nid, dflt, reply_to)))
        case AcrRaftStore__StoreSaveMeta(nid, term, vf, voters, base_voters, reply_to):
            return acr_raft_store__store_dispatch_loop(data_dir, acr_raft_store__dispatch_to_node(data_dir, workers, nid, AcrRaftStore__StoreSaveMeta(nid, term, vf, voters, base_voters, reply_to)))
        case AcrRaftStore__StoreAppend(nid, entries, reply_to):
            return acr_raft_store__store_dispatch_loop(data_dir, acr_raft_store__dispatch_to_node(data_dir, workers, nid, AcrRaftStore__StoreAppend(nid, entries, reply_to)))
        case AcrRaftStore__StoreTruncate(nid, keep_idx, reply_to):
            return acr_raft_store__store_dispatch_loop(data_dir, acr_raft_store__dispatch_to_node(data_dir, workers, nid, AcrRaftStore__StoreTruncate(nid, keep_idx, reply_to)))
        case AcrRaftStore__StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to):
            return acr_raft_store__store_dispatch_loop(data_dir, acr_raft_store__dispatch_to_node(data_dir, workers, nid, AcrRaftStore__StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to)))
        case AcrRaftStore__StoreCloseNode(nid, reply_to):
            if (nid in workers):
                send(workers.get(nid), AcrRaftStore__StoreCloseNode(nid, reply_to))
                return acr_raft_store__store_dispatch_loop(data_dir, workers)
            else:
                send(reply_to, AcrRaftStore__StoreAck(True, ""))
                return acr_raft_store__store_dispatch_loop(data_dir, workers)
        case AcrRaftStore__StoreShutdown(reply_to):
            spawn(
                (lambda : (
                    lambda pend:
                        (
                            lambda ok:
                                (send(
                                    reply_to,
                                    AcrRaftStore__StoreAck(ok, ("" if al_truthy(ok) else "store worker shutdown failed"))
                                ), sym("stopped"))[-1]
                        )(acr_raft_store__await_shutdown_all(pend, al_len(pend), 0, True))
                )(acr_raft_store__send_shutdown_all(workers, map_keys(workers), {}))),
                None
            )
            return sym("stopped")

# Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size.
def acr_raft_store__map_copy_range[V](src: dict[int, V], from_: int, to: int, acc: dict[int, V]) -> dict[int, V]:
    if (from_ > to):
        return acc
    elif ((from_ < 0) or (to < 0) or (al_wrap((to - from_)) > al_len(src))):
        return al_map_fold((lambda a, k, val: (map_put(a, k, val) if ((k >= from_) and (k <= to)) else a)), acc, src)
    else:
        acc1 = (map_put(acc, from_, src.get(from_)) if (from_ in src) else acc)
        if al_num_eq(from_, to):
            return acc1
        else:
            return acr_raft_store__map_copy_range(src, al_wrap((from_ + 1)), to, acc1)

# Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size.
def acr_raft_store__map_drop_range[V](m: dict[int, V], from_: int, to: int) -> dict[int, V]:
    if (from_ > to):
        return m
    elif ((from_ < 0) or (to < 0) or (al_wrap((to - from_)) > al_len(m))):
        return al_map_fold((lambda a, k, val: (a if ((k >= from_) and (k <= to)) else map_put(a, k, val))), {}, m)
    else:
        m1 = (map_del(m, from_) if (from_ in m) else m)
        if al_num_eq(from_, to):
            return m1
        else:
            return acr_raft_store__map_drop_range(m1, al_wrap((from_ + 1)), to)

# Spawn the per-cluster durable storage actor rooted at data-dir.
# !caps: (!fs !actors !try)
def acr_raft_store__raft_store_actor_start(data_dir: str) -> Pid[AcrRaftStore__RaftStoreMsg]:
    acr_raft_store__ensure_dir(data_dir)
    return spawn(acr_raft_store__store_dispatch_loop, [data_dir, {}])

