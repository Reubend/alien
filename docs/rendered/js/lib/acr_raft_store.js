// [Alien pure view (js) | 88 fns, 6 structs | 21 effectful]
// effects: spawn=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_raft_store

// export: walentry, make-walentry, walentry-term, walentry-index, walentry-tag, walentry-key, walentry-v1, walentry-v2, raftrecovered, make-raftrecovered, raftrecovered-term, raftrecovered-voted-for, raftrecovered-voters, raftrecovered-snap-index, raftrecovered-snap-term, raftrecovered-snap-voters, raftrecovered-snap-kv, raftrecovered-entries, raftrecovered-truncated-tail, raftstorereply, storeack, storerecres, raftstoremsg, storeinitnode, storesavemeta, storeappend, storetruncate, storesavesnap, storeclosenode, storeshutdown, voters-init, voters-has, voters-add, voters-rem, parse-node-id, map-copy-range, map-drop-range, raft-store-node-dir, raft-store-recover-dir, raft-store-actor-start

// import result

/** One serializable Raft log entry stored in wal.bin. */
class AcrRaftStore__WalEntry {
  constructor(term, index, tag, key, v1, v2) {
    this.term = term;
    this.index = index;
    this.tag = tag;
    this.key = key;
    this.v1 = v1;
    this.v2 = v2;
    Object.freeze(this);
  }
}

/** Full persistent state recovered from a replica's on-disk data directory. */
class AcrRaftStore__RaftRecovered {
  constructor(term, votedFor, voters, snapIndex, snapTerm, snapVoters, snapKv, entries, truncatedTail) {
    this.term = term;
    this.votedFor = votedFor;
    this.voters = voters;
    this.snapIndex = snapIndex;
    this.snapTerm = snapTerm;
    this.snapVoters = snapVoters;
    this.snapKv = snapKv;
    this.entries = entries;
    this.truncatedTail = truncatedTail;
    Object.freeze(this);
  }
}

/** Synchronous replies sent by the cluster storage actor back to replicas and router. */
/** @typedef {{ tag: "AcrRaftStore__StoreAck", ok: boolean, err: string } | { tag: "AcrRaftStore__StoreRecRes", res: Result<AcrRaftStore__RaftRecovered, string> }} AcrRaftStore__RaftStoreReply */
/** @param {boolean} ok @param {string} err @returns {AcrRaftStore__RaftStoreReply} */
function AcrRaftStore__StoreAck(ok, err) { return { tag: "AcrRaftStore__StoreAck", ok, err }; }
/** @param {Result<AcrRaftStore__RaftRecovered, string>} res @returns {AcrRaftStore__RaftStoreReply} */
function AcrRaftStore__StoreRecRes(res) { return { tag: "AcrRaftStore__StoreRecRes", res }; }

/** Commands accepted by the per-cluster durable storage actor. */
/** @typedef {{ tag: "AcrRaftStore__StoreInitNode", nodeId: bigint, defaultVoters: readonly bigint[], replyTo: Pid<AcrRaftStore__RaftStoreReply> } | { tag: "AcrRaftStore__StoreSaveMeta", nodeId: bigint, term: bigint, votedFor: (bigint | null), voters: readonly bigint[], baseVoters: readonly bigint[], replyTo: Pid<AcrRaftStore__RaftStoreReply> } | { tag: "AcrRaftStore__StoreAppend", nodeId: bigint, entries: readonly AcrRaftStore__WalEntry[], replyTo: Pid<AcrRaftStore__RaftStoreReply> } | { tag: "AcrRaftStore__StoreTruncate", nodeId: bigint, keepIndex: bigint, replyTo: Pid<AcrRaftStore__RaftStoreReply> } | { tag: "AcrRaftStore__StoreSaveSnap", nodeId: bigint, term: bigint, votedFor: (bigint | null), voters: readonly bigint[], snapIndex: bigint, snapTerm: bigint, snapVoters: readonly bigint[], snapKv: ReadonlyMap<string, string>, remEntries: readonly AcrRaftStore__WalEntry[], replyTo: Pid<AcrRaftStore__RaftStoreReply> } | { tag: "AcrRaftStore__StoreCloseNode", nodeId: bigint, replyTo: Pid<AcrRaftStore__RaftStoreReply> } | { tag: "AcrRaftStore__StoreShutdown", replyTo: Pid<AcrRaftStore__RaftStoreReply> }} AcrRaftStore__RaftStoreMsg */
/** @param {bigint} nodeId @param {readonly bigint[]} defaultVoters @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreInitNode(nodeId, defaultVoters, replyTo) { return { tag: "AcrRaftStore__StoreInitNode", nodeId, defaultVoters, replyTo }; }
/** @param {bigint} nodeId @param {bigint} term @param {(bigint | null)} votedFor @param {readonly bigint[]} voters @param {readonly bigint[]} baseVoters @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreSaveMeta(nodeId, term, votedFor, voters, baseVoters, replyTo) { return { tag: "AcrRaftStore__StoreSaveMeta", nodeId, term, votedFor, voters, baseVoters, replyTo }; }
/** @param {bigint} nodeId @param {readonly AcrRaftStore__WalEntry[]} entries @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreAppend(nodeId, entries, replyTo) { return { tag: "AcrRaftStore__StoreAppend", nodeId, entries, replyTo }; }
/** @param {bigint} nodeId @param {bigint} keepIndex @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreTruncate(nodeId, keepIndex, replyTo) { return { tag: "AcrRaftStore__StoreTruncate", nodeId, keepIndex, replyTo }; }
/** @param {bigint} nodeId @param {bigint} term @param {(bigint | null)} votedFor @param {readonly bigint[]} voters @param {bigint} snapIndex @param {bigint} snapTerm @param {readonly bigint[]} snapVoters @param {ReadonlyMap<string, string>} snapKv @param {readonly AcrRaftStore__WalEntry[]} remEntries @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreSaveSnap(nodeId, term, votedFor, voters, snapIndex, snapTerm, snapVoters, snapKv, remEntries, replyTo) { return { tag: "AcrRaftStore__StoreSaveSnap", nodeId, term, votedFor, voters, snapIndex, snapTerm, snapVoters, snapKv, remEntries, replyTo }; }
/** @param {bigint} nodeId @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreCloseNode(nodeId, replyTo) { return { tag: "AcrRaftStore__StoreCloseNode", nodeId, replyTo }; }
/** @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @returns {AcrRaftStore__RaftStoreMsg} */
function AcrRaftStore__StoreShutdown(replyTo) { return { tag: "AcrRaftStore__StoreShutdown", replyTo }; }

/** Build initial sorted voter list (i ... n-1). */
// local
/** @param {bigint} i @param {bigint} n @param {readonly bigint[]} acc @returns {readonly bigint[]} */
function acr_raft_store__votersInitLoop(i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return acr_raft_store__votersInitLoop(al_wrap((i + 1n)), n, cons(i, acc));
  }
}

/** Build initial voter list (0 1 ... n-1) for n nodes. */
/** @param {bigint} n @returns {readonly bigint[]} */
function acr_raft_store__votersInit(n) {
  return acr_raft_store__votersInitLoop(0n, n, null);
}

/** True when id is present in voter list vs. */
/** @param {readonly bigint[]} vs @param {bigint} id @returns {boolean} */
function acr_raft_store__votersHas(vs, id) {
  if ((vs === null)) {
    return null;
  } else if ((head(vs) === id)) {
    return true;
  } else {
    return acr_raft_store__votersHas(tail(vs), id);
  }
}

/** Reverse-prepend an i64 prefix onto tail in O(1) stack. */
// local
/** @param {readonly bigint[]} pre @param {readonly bigint[]} tail_2 @returns {readonly bigint[]} */
function acr_raft_store__revI64Onto(pre, tail_2) {
  if ((pre === null)) {
    return tail_2;
  } else {
    return acr_raft_store__revI64Onto(tail(pre), cons(head(pre), tail_2));
  }
}

/** Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack). */
// local
/** @param {readonly bigint[]} vs @param {bigint} id @param {readonly bigint[]} pre @returns {readonly bigint[]} */
function acr_raft_store__votersAddGo(vs, id, pre) {
  if ((vs === null)) {
    return acr_raft_store__revI64Onto(pre, [id]);
  } else if ((head(vs) === id)) {
    return acr_raft_store__revI64Onto(pre, vs);
  } else if ((id < head(vs))) {
    return acr_raft_store__revI64Onto(pre, cons(id, vs));
  } else {
    return acr_raft_store__votersAddGo(tail(vs), id, cons(head(vs), pre));
  }
}

/** Insert id into sorted voter list vs without duplicates. */
/** @param {readonly bigint[]} vs @param {bigint} id @returns {readonly bigint[]} */
function acr_raft_store__votersAdd(vs, id) {
  return acr_raft_store__votersAddGo(vs, id, null);
}

/** Tail-recursive removal of id from voter list vs (O(1) stack). */
// local
/** @param {readonly bigint[]} vs @param {bigint} id @param {readonly bigint[]} pre @returns {readonly bigint[]} */
function acr_raft_store__votersRemGo(vs, id, pre) {
  if ((vs === null)) {
    return reverse(pre);
  } else if ((head(vs) === id)) {
    return acr_raft_store__revI64Onto(pre, tail(vs));
  } else {
    return acr_raft_store__votersRemGo(tail(vs), id, cons(head(vs), pre));
  }
}

/** Remove id from voter list vs. */
/** @param {readonly bigint[]} vs @param {bigint} id @returns {readonly bigint[]} */
function acr_raft_store__votersRem(vs, id) {
  return acr_raft_store__votersRemGo(vs, id, null);
}

/** Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function acr_raft_store__parseNodeIdLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return -1n;
      } else {
        return acr_raft_store__parseNodeIdLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return -1n;
    }
  }
}

/** Parse node ID from config entry key string, returning -1 if invalid. */
/** @param {string} s @returns {bigint} */
function acr_raft_store__parseNodeId(s) {
  if ((al_len(s) === 0n)) {
    return -1n;
  } else {
    return acr_raft_store__parseNodeIdLoop(s, 0n, al_len(s), 0n);
  }
}

/** Encode an unsigned 16-bit integer as 2 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_raft_store__encU16(v) {
  return (bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Encode an unsigned 32-bit integer as 4 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_raft_store__encU32(v) {
  return (bytesByte(((v >> 24n) & 255n)) + bytesByte(((v >> 16n) & 255n)) + bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Encode a 64-bit integer as 8 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_raft_store__encI64(v) {
  return (acr_raft_store__encU32(((v >> 32n) & 4294967295n)) + acr_raft_store__encU32((v & 4294967295n)));
}

/** Decode an unsigned 16-bit big-endian integer at off. */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_raft_store__decU16(s, off) {
  return (al_wrap((al_at(s, off) << 8n)) | al_at(s, al_wrap((off + 1n))));
}

/** Decode an unsigned 32-bit big-endian integer at off. */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_raft_store__decU32(s, off) {
  return (al_wrap((al_at(s, off) << 24n)) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 16n)) | (al_wrap((al_at(s, al_wrap((off + 2n))) << 8n)) | al_at(s, al_wrap((off + 3n))))));
}

/** Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60. */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_raft_store__decU60(s, off) {
  const hi = acr_raft_store__decU32(s, off);
  const lo = acr_raft_store__decU32(s, al_wrap((off + 4n)));
  if ((hi >= 268435456n)) {
    return -1n;
  } else {
    return (al_wrap((hi << 32n)) | lo);
  }
}

/** Encode a length-prefixed (u32) byte string. */
// local
/** @param {string} s @returns {string} */
function acr_raft_store__encStr(s) {
  return (acr_raft_store__encU32(al_len(s)) + s);
}

/** Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @returns {([string, bigint] | null)} */
function acr_raft_store__decStr(s, off, end) {
  if ((al_wrap((off + 4n)) > end)) {
    return null;
  } else {
    const n = acr_raft_store__decU32(s, off);
    const s0 = al_wrap((off + 4n));
    const s1 = al_wrap((s0 + n));
    if (((n < 0n) || (s1 > end))) {
      return null;
    } else {
      return cons(al_sub(s, s0, s1), s1);
    }
  }
}

/** Encode a list of i64 voter IDs with a leading u32 count. */
// local
/** @param {readonly bigint[]} xs @param {readonly string[]} acc @returns {string} */
function acr_raft_store__encI64List(xs, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return acr_raft_store__encI64List(tail(xs), cons(acr_raft_store__encI64(head(xs)), acc));
  }
}

/** Encode voter list with count prefix. */
// local
/** @param {readonly bigint[]} vs @returns {string} */
function acr_raft_store__encVoters(vs) {
  return (acr_raft_store__encU32(al_len(vs)) + acr_raft_store__encI64List(vs, null));
}

/** Decode count non-negative 60-bit voter IDs starting at off. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @param {bigint} rem @param {readonly bigint[]} acc @returns {([readonly bigint[], bigint] | null)} */
function acr_raft_store__decVotersLoop(s, off, end, rem, acc) {
  if ((rem === 0n)) {
    return cons(reverse(acc), off);
  } else if ((al_wrap((off + 8n)) > end)) {
    return null;
  } else {
    const vid = acr_raft_store__decU60(s, off);
    if ((vid < 0n)) {
      return null;
    } else {
      return acr_raft_store__decVotersLoop(s, al_wrap((off + 8n)), end, al_wrap((rem - 1n)), cons(vid, acc));
    }
  }
}

/** Decode a count-prefixed voter list at off. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @returns {([readonly bigint[], bigint] | null)} */
function acr_raft_store__decVoters(s, off, end) {
  if ((al_wrap((off + 4n)) > end)) {
    return null;
  } else {
    const cnt = acr_raft_store__decU32(s, off);
    if (((cnt < 0n) || (cnt > 4096n))) {
      return null;
    } else {
      return acr_raft_store__decVotersLoop(s, al_wrap((off + 4n)), end, cnt, null);
    }
  }
}

/** Encode a single WalEntry into binary bytes. */
// local
/** @param {AcrRaftStore__WalEntry} e @returns {string} */
function acr_raft_store__encWalEntry(e) {
  const ts = al_str(acr_raft_store__walentryTag(e));
  return (acr_raft_store__encI64(acr_raft_store__walentryTerm(e)) + acr_raft_store__encI64(acr_raft_store__walentryIndex(e)) + acr_raft_store__encU16(al_len(ts)) + ts + acr_raft_store__encStr(acr_raft_store__walentryKey(e)) + acr_raft_store__encStr(acr_raft_store__walentryV1(e)) + acr_raft_store__encStr(acr_raft_store__walentryV2(e)));
}

/** Map serialized tag string back to a canonical Raft command symbol, or nil on unknown tags. */
// local
/** @param {string} s @returns {(string | null)} */
function acr_raft_store__tagFromStr(s) {
  if (al_equal(s, "put")) {
    return sym("put");
  } else if (al_equal(s, "del")) {
    return sym("del");
  } else if (al_equal(s, "cas")) {
    return sym("cas");
  } else if (al_equal(s, "noop")) {
    return sym("noop");
  } else if (al_equal(s, "cfg-add")) {
    return sym("cfg-add");
  } else if (al_equal(s, "cfg-rem")) {
    return sym("cfg-rem");
  } else {
    return null;
  }
}

/** Decode one WalEntry at off within [off, end), enforcing non-negative term, index >= 1, and known command tag. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @returns {([AcrRaftStore__WalEntry, bigint] | null)} */
function acr_raft_store__decWalEntry(s, off, end) {
  if ((al_wrap((off + 18n)) > end)) {
    return null;
  } else {
    const tm = acr_raft_store__decU60(s, off);
    const idx = acr_raft_store__decU60(s, al_wrap((off + 8n)));
    const tlen = acr_raft_store__decU16(s, al_wrap((off + 16n)));
    const tEnd = al_wrap((al_wrap((off + 18n)) + tlen));
    if (((tm < 0n) || (idx < 1n) || (tEnd > end))) {
      return null;
    } else {
      const tag = acr_raft_store__tagFromStr(al_sub(s, al_wrap((off + 18n)), tEnd));
      if ((tag === null)) {
        return null;
      } else {
        const kr = acr_raft_store__decStr(s, tEnd, end);
        if ((kr === null)) {
          return null;
        } else {
          const v1r = acr_raft_store__decStr(s, tail(kr), end);
          if ((v1r === null)) {
            return null;
          } else {
            const v2r = acr_raft_store__decStr(s, tail(v1r), end);
            if ((v2r === null)) {
              return null;
            } else {
              return cons(acr_raft_store__makeWalentry(tm, idx, tag, head(kr), head(v1r), head(v2r)), tail(v2r));
            }
          }
        }
      }
    }
  }
}

/** Encode a list of WalEntry records. */
// local
/** @param {readonly AcrRaftStore__WalEntry[]} es @param {readonly string[]} acc @returns {string} */
function acr_raft_store__encEntriesLoop(es, acc) {
  if ((es === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return acr_raft_store__encEntriesLoop(tail(es), cons(acr_raft_store__encWalEntry(head(es)), acc));
  }
}

/** Decode rem WalEntry records starting at off. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @param {bigint} rem @param {readonly AcrRaftStore__WalEntry[]} acc @returns {([readonly AcrRaftStore__WalEntry[], bigint] | null)} */
function acr_raft_store__decEntriesLoop(s, off, end, rem, acc) {
  if ((rem === 0n)) {
    return cons(reverse(acc), off);
  } else {
    const er = acr_raft_store__decWalEntry(s, off, end);
    if ((er === null)) {
      return null;
    } else {
      return acr_raft_store__decEntriesLoop(s, tail(er), end, al_wrap((rem - 1n)), cons(head(er), acc));
    }
  }
}

/** Append a 4-byte big-endian CRC32C checksum over payload. */
// local
/** @param {string} payload @returns {string} */
function acr_raft_store__sealCrc(payload) {
  return (payload + acr_raft_store__encU32(bytesCrc32c(payload, 0n, al_len(payload))));
}

/** Verify trailing 4-byte big-endian CRC32C checksum of blob. */
// local
/** @param {string} blob @returns {boolean} */
function acr_raft_store__verifyCrc(blob) {
  const n = al_len(blob);
  return (
    al_bool((n >= 4n)) &&
    al_bool((bytesCrc32c(blob, 0n, al_wrap((n - 4n))) === acr_raft_store__decU32(blob, al_wrap((n - 4n)))))
  );
}

/** Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32). */
// local
/** @returns {bigint} */
function acr_raft_store__walInitCrc() {
  return 1381452850n;
}

/** Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body. */
// local
/** @param {bigint} prevCrc @param {string} lenBe @param {string} body @returns {bigint} */
function acr_raft_store__walBodyCrc(prevCrc, lenBe, body) {
  const buf = ("RWLF" + acr_raft_store__encU32(prevCrc) + lenBe + body);
  return bytesCrc32c(buf, 0n, al_len(buf));
}

/** Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc). */
// local
/** @param {bigint} prevCrc @param {string} body @returns {[string, bigint]} */
function acr_raft_store__frameWalRec(prevCrc, body) {
  const lbe = acr_raft_store__encU32(al_len(body));
  const crc = acr_raft_store__walBodyCrc(prevCrc, lbe, body);
  return cons((lbe + acr_raft_store__encU32(crc) + body), crc);
}

/** Encode hard-state body shared by meta.bin and WAL-META records. */
// local
/** @param {bigint} term @param {(bigint | null)} votedFor @param {readonly bigint[]} voters @returns {string} */
function acr_raft_store__encMetaBody(term, votedFor, voters) {
  return (acr_raft_store__encI64(term) + bytesByte(((votedFor === null) ? 0n : 1n)) + acr_raft_store__encI64(((votedFor === null) ? 0n : votedFor)) + acr_raft_store__encVoters(voters));
}

/** Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @returns {([bigint, (bigint | null), readonly bigint[], bigint] | null)} */
function acr_raft_store__decMetaBody(s, off, end) {
  if ((al_wrap((off + 17n)) > end)) {
    return null;
  } else {
    const tm = acr_raft_store__decU60(s, off);
    const hv = al_at(s, al_wrap((off + 8n)));
    const vf = acr_raft_store__decU60(s, al_wrap((off + 9n)));
    const vr = acr_raft_store__decVoters(s, al_wrap((off + 17n)), end);
    if (((vr === null) || (tm < 0n) || (hv > 1n) || ((hv === 1n) && (vf < 0n)))) {
      return null;
    } else {
      return [tm, ((hv === 1n) ? vf : null), head(vr), tail(vr)];
    }
  }
}

/** Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer. */
// local
/** @param {bigint} term @param {(bigint | null)} votedFor @param {readonly bigint[]} voters @param {readonly bigint[]} baseVoters @returns {string} */
function acr_raft_store__encodeMetaFile(term, votedFor, voters, baseVoters) {
  return acr_raft_store__sealCrc(("RMT1" + acr_raft_store__encU32(2n) + acr_raft_store__encMetaBody(term, votedFor, voters) + acr_raft_store__encVoters(baseVoters)));
}

/** Encode KV map entries into binary bytes. */
// local
/** @param {ReadonlyMap<string, string>} kv @param {readonly string[]} ks @param {readonly string[]} acc @returns {string} */
function acr_raft_store__encKvLoop(kv, ks, acc) {
  if ((ks === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const k = head(ks);
    return acr_raft_store__encKvLoop(kv, tail(ks), cons((acr_raft_store__encStr(k) + acr_raft_store__encStr((kv.get(k) ?? null))), acc));
  }
}

/** Decode rem KV pairs starting at off into acc. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @param {bigint} rem @param {ReadonlyMap<string, string>} acc @returns {([ReadonlyMap<string, string>, bigint] | null)} */
function acr_raft_store__decKvLoop(s, off, end, rem, acc) {
  if ((rem === 0n)) {
    return cons(acc, off);
  } else {
    const kr = acr_raft_store__decStr(s, off, end);
    if ((kr === null)) {
      return null;
    } else {
      const vr = acr_raft_store__decStr(s, tail(kr), end);
      if ((vr === null)) {
        return null;
      } else {
        return acr_raft_store__decKvLoop(s, tail(vr), end, al_wrap((rem - 1n)), mapPut(acc, head(kr), head(vr)));
      }
    }
  }
}

/** Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer. */
// local
/** @param {bigint} snapIdx @param {bigint} snapTerm @param {readonly bigint[]} snapVoters @param {ReadonlyMap<string, string>} kv @returns {string} */
function acr_raft_store__encodeSnapFile(snapIdx, snapTerm, snapVoters, kv) {
  const ks = mapKeys(kv);
  return acr_raft_store__sealCrc(("RSN1" + acr_raft_store__encI64(snapIdx) + acr_raft_store__encI64(snapTerm) + acr_raft_store__encVoters(snapVoters) + acr_raft_store__encU32(al_len(ks)) + acr_raft_store__encKvLoop(kv, ks, null)));
}

/** Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing. */
// local
/** @returns {string} */
function acr_raft_store__walHeader() {
  return ("RWL2" + acr_raft_store__encU32(2n));
}

/** Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc). */
// local
/** @param {bigint} prevCrc @param {bigint} term @param {(bigint | null)} votedFor @param {readonly bigint[]} voters @returns {[string, bigint]} */
function acr_raft_store__encodeWalMeta(prevCrc, term, votedFor, voters) {
  return acr_raft_store__frameWalRec(prevCrc, (bytesByte(1n) + acr_raft_store__encMetaBody(term, votedFor, voters)));
}

/** Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc). */
// local
/** @param {bigint} prevCrc @param {readonly AcrRaftStore__WalEntry[]} entries @returns {[string, bigint]} */
function acr_raft_store__encodeWalAppend(prevCrc, entries) {
  return acr_raft_store__frameWalRec(prevCrc, (bytesByte(2n) + acr_raft_store__encU32(al_len(entries)) + acr_raft_store__encEntriesLoop(entries, null)));
}

/** Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc). */
// local
/** @param {bigint} prevCrc @param {bigint} keepIndex @returns {[string, bigint]} */
function acr_raft_store__encodeWalTruncate(prevCrc, keepIndex) {
  return acr_raft_store__frameWalRec(prevCrc, (bytesByte(3n) + acr_raft_store__encI64(keepIndex)));
}

/** Per-node storage subdirectory path "<data-dir>/node-<id>". */
/** @param {string} dataDir @param {bigint} nodeId @returns {string} */
function acr_raft_store__raftStoreNodeDir(dataDir, nodeId) {
  return (dataDir + "/node-" + al_str(nodeId));
}

/** Best-effort create directory path, ignoring EEXIST. */
// local
/** @param {string} path @caps (!fs !try) @returns {boolean} */
function acr_raft_store__ensureDir(path) {
  const _ = xaTry(
    (() => {
      return sysMkdir(path);
    })
  );
  return true;
}

/** Write all bytes of data to fd at offset off, looping on short writes. */
// local
/** @param {bigint} fd @param {string} data @param {bigint} off @caps !fs @returns {boolean} */
function acr_raft_store__pwriteAll(fd, data, off) {
  const n = al_len(data);
  if ((n === 0n)) {
    return true;
  } else {
    const w = fdPwrite(fd, data, off);
    if ((w <= 0n)) {
      return null;
    } else if ((w === n)) {
      return true;
    } else {
      return acr_raft_store__pwriteAll(fd, al_sub(data, w, n), al_wrap((off + w)));
    }
  }
}

/**
 * Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
 * truncate back to the pre-write size so partial bytes never remain mid-WAL.
 */
// local
/** @param {bigint} fd @param {string} data @caps !fs @returns {boolean} */
function acr_raft_store__appendSync(fd, data) {
  const n = al_len(data);
  if ((n === 0n)) {
    return true;
  } else {
    const preSz = fdSize(fd);
    if ((preSz < 0n)) {
      return null;
    } else {
      const w = fdWriteAppend(fd, data);
      if (((w === n) && (fdFdatasync(fd) >= 0n))) {
        return true;
      } else {
        fdFtruncate(fd, preSz);
        fdFdatasync(fd);
        return null;
      }
    }
  }
}

/** Atomically write data to path via temp file -> pwrite -> fdatasync -> rename -> fsync-dir. */
// local
/** @param {string} dir @param {string} path @param {string} data @caps (!fs !try) @returns {Result<boolean, string>} */
function acr_raft_store__writeAtomic(dir, path, data) {
  const tmp = (path + ".tmp");
  const fd = fdOpen(tmp, 86n, 420n);
  if ((fd < 0n)) {
    return err(("open failed: " + tmp));
  } else {
    const wok = acr_raft_store__pwriteAll(fd, data, 0n);
    const sok = (al_truthy(wok) ? al_bool((fdFdatasync(fd) >= 0n)) : null);
    const _ = fdClose(fd);
    if ((!al_truthy(sok))) {
      return err(("write/fsync failed: " + tmp));
    } else {
      const rn = xaTry(
        (() => {
          return sysRename(tmp, path);
        })
      );
      if ((vecp(rn) && al_eq(al_at(rn, 0n), sym("ok")) && al_truthy(al_at(rn, 1n)))) {
        if ((fdFsyncDir(dir) >= 0n)) {
          return ok(true);
        } else {
          return err(("fsync-dir failed: " + dir));
        }
      } else {
        return err(("rename failed: " + tmp + " -> " + path));
      }
    }
  }
}

/** Read entire regular file if it exists: only ENOENT (-2) yields (Ok nil); EACCES/EIO/etc fail loudly. */
// local
/** @param {string} path @caps (!fs !try) @returns {Result<(string | null), string>} */
function acr_raft_store__readOptionalFile(path) {
  const fd = fdOpen(path, 64n, 0n);
  if ((fd === -2n)) {
    return ok(null);
  } else if ((fd < 0n)) {
    return err(("open failed (errno=" + al_str(al_wrap((0n - fd))) + "): " + path));
  } else {
    fdClose(fd);
    const r = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
      return ok(al_at(r, 1n));
    } else {
      return err(("read failed: " + path));
    }
  }
}

/** Truncate wal.bin at valid-end bytes and fdatasync so torn trailing bytes are removed cleanly. */
// local
/** @param {string} walPath @param {bigint} validEnd @caps !fs @returns {Result<boolean, string>} */
function acr_raft_store__truncateWalFile(walPath, validEnd) {
  const fd = fdOpen(walPath, 70n, 420n);
  if ((fd < 0n)) {
    return err(("open for truncate failed: " + walPath));
  } else {
    const ok1 = (
      (validEnd === 0n)
        ? (
          (fdFtruncate(fd, 0n) >= 0n)
            ? acr_raft_store__pwriteAll(fd, acr_raft_store__walHeader(), 0n)
            : null
        )
        : al_bool((fdFtruncate(fd, validEnd) >= 0n))
    );
    const ok2 = (al_truthy(ok1) ? al_bool((fdFdatasync(fd) >= 0n)) : null);
    const _ = fdClose(fd);
    if (al_truthy(ok2)) {
      return ok(true);
    } else {
      return err(("truncate/fsync failed: " + walPath));
    }
  }
}

/** Internal mutable replay accumulator threaded through WAL frames. */
class AcrRaftStore__ReplayAcc {
  constructor(term, votedFor, voters, log, lastIdx) {
    this.term = term;
    this.votedFor = votedFor;
    this.voters = voters;
    this.log = log;
    this.lastIdx = lastIdx;
    Object.freeze(this);
  }
}

/** Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs. */
// local
/** @param {readonly bigint[]} ks @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {bigint} keep @returns {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} */
function acr_raft_store__dropAfterKeys(ks, m, keep) {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    return acr_raft_store__dropAfterKeys(tail(ks), ((k > keep) ? mapDel(m, k) : m), keep);
  }
}

/**
 * Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
 * Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
 */
// local
/** @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {bigint} idx @param {bigint} hi @returns {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} */
function acr_raft_store__dropAfterDense(m, idx, hi) {
  if ((idx > hi)) {
    return m;
  } else {
    const m1 = (m.has(idx) ? mapDel(m, idx) : m);
    if ((idx === hi)) {
      return m1;
    } else {
      return acr_raft_store__dropAfterDense(m1, al_wrap((idx + 1n)), hi);
    }
  }
}

/** Drop entries with index > keep from m in O(min(hi - keep, |m|)) time. */
// local
/** @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {bigint} keep @param {bigint} hi @returns {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} */
function acr_raft_store__dropAfter(m, keep, hi) {
  if ((hi <= keep)) {
    return m;
  } else if (((keep >= 0n) && (al_wrap((hi - keep)) <= al_len(m)))) {
    return acr_raft_store__dropAfterDense(m, al_wrap((keep + 1n)), hi);
  } else {
    return acr_raft_store__dropAfterKeys(mapKeys(m), m, keep);
  }
}

/** Insert WalEntry list into log map, tracking max index. */
// local
/** @param {readonly AcrRaftStore__WalEntry[]} es @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {bigint} hi @returns {[ReadonlyMap<bigint, AcrRaftStore__WalEntry>, bigint]} */
function acr_raft_store__putEntriesLoop(es, m, hi) {
  if ((es === null)) {
    return cons(m, hi);
  } else {
    const e = head(es);
    const idx = acr_raft_store__walentryIndex(e);
    return acr_raft_store__putEntriesLoop(tail(es), mapPut(m, idx, e), ((idx > hi) ? idx : hi));
  }
}

/** Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload. */
// local
/** @param {AcrRaftStore__ReplayAcc} acc @param {string} body @returns {(AcrRaftStore__ReplayAcc | null)} */
function acr_raft_store__applyWalBody(acc, body) {
  const n = al_len(body);
  if ((n < 1n)) {
    return null;
  } else {
    const typ = al_at(body, 0n);
    if ((typ === 1n)) {
      const mr = acr_raft_store__decMetaBody(body, 1n, n);
      if (((mr === null) || (!(al_at(mr, 3n) === n)))) {
        return null;
      } else {
        const nt = al_at(mr, 0n);
        const nv = al_at(mr, 1n);
        const nvs = al_at(mr, 2n);
        const ct = acr_raft_store__replayaccTerm(acc);
        const cv = acr_raft_store__replayaccVotedFor(acc);
        if ((nt < ct)) {
          return acc;
        } else if ((nt > ct)) {
          return acr_raft_store__makeReplayacc(
            nt,
            nv,
            nvs,
            acr_raft_store__replayaccLog(acc),
            acr_raft_store__replayaccLastIdx(acc)
          );
        } else {
          return acr_raft_store__makeReplayacc(
            ct,
            ((cv === null) ? nv : cv),
            nvs,
            acr_raft_store__replayaccLog(acc),
            acr_raft_store__replayaccLastIdx(acc)
          );
        }
      }
    } else if ((typ === 2n)) {
      if ((n < 5n)) {
        return null;
      } else {
        const cnt = acr_raft_store__decU32(body, 1n);
        const er = ((cnt > 1048576n) ? null : acr_raft_store__decEntriesLoop(body, 5n, n, cnt, null));
        if (((er === null) || (!(tail(er) === n)))) {
          return null;
        } else {
          const ins = acr_raft_store__putEntriesLoop(head(er), acr_raft_store__replayaccLog(acc), acr_raft_store__replayaccLastIdx(acc));
          return acr_raft_store__replayaccWithLastIdx(acr_raft_store__replayaccWithLog(acc, head(ins)), tail(ins));
        }
      }
    } else if ((typ === 3n)) {
      if ((!(n === 9n))) {
        return null;
      } else {
        const keep = acr_raft_store__decU60(body, 1n);
        if ((keep < 0n)) {
          return null;
        } else {
          const m1 = acr_raft_store__dropAfter(acr_raft_store__replayaccLog(acc), keep, acr_raft_store__replayaccLastIdx(acc));
          return acr_raft_store__replayaccWithLastIdx(
            acr_raft_store__replayaccWithLog(acc, m1),
            ((keep < acr_raft_store__replayaccLastIdx(acc)) ? keep : acr_raft_store__replayaccLastIdx(acc))
          );
        }
      }
    } else {
      return null;
    }
  }
}

/** O(1) structural pre-filter checking whether data at pos can begin a valid WAL frame within [pos, n). */
// local
/** @param {string} data @param {bigint} pos @param {bigint} n @returns {boolean} */
function acr_raft_store__frameHeaderPlausibleP(data, pos, n) {
  if ((al_wrap((pos + 9n)) > n)) {
    return null;
  } else {
    const b0 = al_at(data, pos);
    const ty = al_at(data, al_wrap((pos + 8n)));
    if (((b0 > 2n) || (ty < 1n) || (ty > 3n))) {
      return null;
    } else {
      const rlen = acr_raft_store__decU32(data, pos);
      const rend = al_wrap((al_wrap((pos + 8n)) + rlen));
      if (((rlen < 1n) || (rlen > 33554432n) || (rend > n))) {
        return null;
      } else if ((ty === 3n)) {
        return al_bool((rlen === 9n));
      } else if ((ty === 1n)) {
        return (
          (rlen >= 22n)
            ? (
              (al_at(data, al_wrap((pos + 17n))) <= 1n)
                ? (() => {
                  const vcnt = acr_raft_store__decU32(data, al_wrap((pos + 26n)));
                  return (
                    al_bool((vcnt >= 0n)) &&
                    (al_bool((vcnt <= 4096n)) && al_bool((rlen === al_wrap((22n + al_wrap((vcnt * 8n)))))))
                  );
                })()
                : null
            )
            : null
        );
      } else {
        return (
          (rlen >= 5n)
            ? (() => {
              const cnt = acr_raft_store__decU32(data, al_wrap((pos + 9n)));
              return (
                (cnt >= 0n)
                  ? (
                    (cnt <= 1048576n)
                      ? (
                        (cnt === 0n)
                          ? al_bool((rlen === 5n))
                          : al_bool((rlen >= al_wrap((5n + al_wrap((cnt * 30n))))))
                      )
                      : null
                  )
                  : null
              );
            })()
            : null
        );
      }
    }
  }
}

/** True when body is a structurally well-formed WAL record payload (type 1, 2, or 3). */
// local
/** @param {string} body @returns {boolean} */
function acr_raft_store__validWalBodyP(body) {
  const n = al_len(body);
  if ((n < 1n)) {
    return null;
  } else {
    const typ = al_at(body, 0n);
    if ((typ === 1n)) {
      const mr = acr_raft_store__decMetaBody(body, 1n, n);
      return (al_bool((!(mr === null))) && al_bool((al_at(mr, 3n) === n)));
    } else if ((typ === 2n)) {
      if ((n < 5n)) {
        return null;
      } else {
        const cnt = acr_raft_store__decU32(body, 1n);
        const er = ((cnt > 1048576n) ? null : acr_raft_store__decEntriesLoop(body, 5n, n, cnt, null));
        return (al_bool((!(er === null))) && al_bool((tail(er) === n)));
      }
    } else if ((typ === 3n)) {
      return (al_bool((n === 9n)) && al_bool((acr_raft_store__decU60(body, 1n) >= 0n)));
    } else {
      return null;
    }
  }
}

/**
 * Verify a contiguous chain of chained-CRC, structurally valid WAL frames from pos to exact EOF n.
 * Returns (cons status remaining-crc-budget) where status is 'found, 'miss, or 'budget-exhausted.
 */
// local
/** @param {string} data @param {bigint} pos @param {bigint} n @param {bigint} prevCrc @param {bigint} frames @param {bigint} budget @returns {[string, bigint]} */
function acr_raft_store__validFrameChainP(data, pos, n, prevCrc, frames, budget) {
  if ((pos === n)) {
    return cons(((frames > 0n) ? sym("found") : sym("miss")), budget);
  } else if ((!(al_truthy(acr_raft_store__frameHeaderPlausibleP(data, pos, n))))) {
    return cons(sym("miss"), budget);
  } else {
    const rlen = acr_raft_store__decU32(data, pos);
    if ((budget < rlen)) {
      return cons(sym("budget-exhausted"), 0n);
    } else {
      const bstart = al_wrap((pos + 8n));
      const rend = al_wrap((bstart + rlen));
      const rcrc = acr_raft_store__decU32(data, al_wrap((pos + 4n)));
      const body = al_sub(data, bstart, rend);
      const budget1 = al_wrap((budget - ((rlen > 0n) ? rlen : 1n)));
      if (((acr_raft_store__walBodyCrc(prevCrc, al_sub(data, pos, al_wrap((pos + 4n))), body) === rcrc) &&
        al_truthy(acr_raft_store__validWalBodyP(body)))) {
        return acr_raft_store__validFrameChainP(data, rend, n, rcrc, al_wrap((frames + 1n)), budget1);
      } else {
        return cons(sym("miss"), budget1);
      }
    }
  }
}

/** Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n. */
// local
/** @param {string} data @param {bigint} pos @param {bigint} n @param {bigint} prevCrc @param {bigint} crcBudget @param {bigint} stepsLeft @returns {string} */
function acr_raft_store__hasValidFrameAfterLoop(data, pos, n, prevCrc, crcBudget, stepsLeft) {
  if ((al_wrap((pos + 9n)) > n)) {
    return sym("none");
  } else if (((stepsLeft <= 0n) || (crcBudget <= 0n))) {
    return sym("budget-exhausted");
  } else if ((!(al_truthy(acr_raft_store__frameHeaderPlausibleP(data, pos, n))))) {
    return acr_raft_store__hasValidFrameAfterLoop(data, al_wrap((pos + 1n)), n, prevCrc, crcBudget, al_wrap((stepsLeft - 1n)));
  } else {
    const res = acr_raft_store__validFrameChainP(data, pos, n, prevCrc, 0n, crcBudget);
    if (al_eq(head(res), sym("found"))) {
      return sym("found");
    } else if (al_eq(head(res), sym("budget-exhausted"))) {
      return sym("budget-exhausted");
    } else {
      return acr_raft_store__hasValidFrameAfterLoop(data, al_wrap((pos + 1n)), n, prevCrc, tail(res), al_wrap((stepsLeft - 1n)));
    }
  }
}

/**
 * Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
 * Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
 */
// local
/** @param {string} data @param {bigint} pos @param {bigint} n @param {bigint} prevCrc @returns {string} */
function acr_raft_store__hasValidFrameAfter(data, pos, n, prevCrc) {
  return acr_raft_store__hasValidFrameAfterLoop(data, pos, n, prevCrc, al_wrap((n + 33554432n)), n);
}

/** Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget. */
// local
/** @param {string} data @param {bigint} off @param {bigint} n @param {bigint} rcrc @param {bigint} prevCrc @param {AcrRaftStore__ReplayAcc} acc @param {string} errMsg @returns {Result<[AcrRaftStore__ReplayAcc, bigint, boolean, bigint], string>} */
function acr_raft_store__classifyTailScan(data, off, n, rcrc, prevCrc, acc, errMsg) {
  const scan = acr_raft_store__hasValidFrameAfter(data, al_wrap((off + 1n)), n, rcrc);
  if (al_eq(scan, sym("found"))) {
    return err(errMsg);
  } else if (al_eq(scan, sym("budget-exhausted"))) {
    return err("wal recovery scan budget exhausted");
  } else {
    return ok([acc, off, true, prevCrc]);
  }
}

/** Replay WAL frames from off; returns (Ok #(acc valid-end truncated-p last-crc)) or (Err msg). */
// local
/** @param {string} data @param {bigint} off @param {bigint} n @param {bigint} prevCrc @param {AcrRaftStore__ReplayAcc} acc @returns {Result<[AcrRaftStore__ReplayAcc, bigint, boolean, bigint], string>} */
function acr_raft_store__replayWalLoop(data, off, n, prevCrc, acc) {
  if ((off === n)) {
    return ok([acc, off, null, prevCrc]);
  } else if ((al_wrap((n - off)) < 8n)) {
    return ok([acc, off, true, prevCrc]);
  } else {
    const rlen = acr_raft_store__decU32(data, off);
    const rcrc = acr_raft_store__decU32(data, al_wrap((off + 4n)));
    const bodyStart = al_wrap((off + 8n));
    if (((rlen <= 0n) || (rlen > 33554432n) || (al_wrap((bodyStart + rlen)) > n))) {
      return acr_raft_store__classifyTailScan(data, off, n, rcrc, prevCrc, acc, ("corrupted mid-wal frame length at offset " + al_str(off)));
    } else {
      const recEnd = al_wrap((bodyStart + rlen));
      const body = al_sub(data, bodyStart, recEnd);
      const actual = acr_raft_store__walBodyCrc(prevCrc, al_sub(data, off, al_wrap((off + 4n))), body);
      if ((!(actual === rcrc))) {
        if ((recEnd === n)) {
          return acr_raft_store__classifyTailScan(data, off, n, rcrc, prevCrc, acc, ("corrupted wal frame crc at offset " + al_str(off)));
        } else {
          return err(("corrupted wal frame crc at offset " + al_str(off)));
        }
      } else {
        const acc1 = acr_raft_store__applyWalBody(acc, body);
        if ((acc1 === null)) {
          if ((recEnd === n)) {
            return acr_raft_store__classifyTailScan(data, off, n, rcrc, prevCrc, acc, ("corrupted wal record body at offset " + al_str(off)));
          } else {
            return err(("corrupted wal record body at offset " + al_str(off)));
          }
        } else {
          return acr_raft_store__replayWalLoop(data, recEnd, n, rcrc, acc1);
        }
      }
    }
  }
}

/** Collect map keys strictly greater than snap-idx. */
// local
/** @param {readonly bigint[]} ks @param {bigint} snapIdx @param {readonly bigint[]} acc @returns {readonly bigint[]} */
function acr_raft_store__postSnapKeys(ks, snapIdx, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return acr_raft_store__postSnapKeys(tail(ks), snapIdx, ((k > snapIdx) ? cons(k, acc) : acc));
  }
}

/** Reverse-append xs onto tail. */
// local
/** @param {readonly bigint[]} xs @param {readonly bigint[]} tail_2 @returns {readonly bigint[]} */
function acr_raft_store__revAppendI64s(xs, tail_2) {
  if ((xs === null)) {
    return tail_2;
  } else {
    return acr_raft_store__revAppendI64s(tail(xs), cons(head(xs), tail_2));
  }
}

/** Split list xs into two halves (a . b) for O(n log n) merge sort. */
// local
/** @param {readonly bigint[]} xs @param {readonly bigint[]} a @param {readonly bigint[]} b @returns {[readonly bigint[], readonly bigint[]]} */
function acr_raft_store__splitI64s(xs, a, b) {
  if ((xs === null)) {
    return cons(a, b);
  } else {
    return acr_raft_store__splitI64s(tail(xs), b, cons(head(xs), a));
  }
}

/** Merge two ascending i64 lists tail-recursively. */
// local
/** @param {readonly bigint[]} a @param {readonly bigint[]} b @param {readonly bigint[]} acc @returns {readonly bigint[]} */
function acr_raft_store__mergeI64s(a, b, acc) {
  if ((a === null)) {
    return acr_raft_store__revAppendI64s(acc, b);
  } else if ((b === null)) {
    return acr_raft_store__revAppendI64s(acc, a);
  } else if ((head(a) <= head(b))) {
    return acr_raft_store__mergeI64s(tail(a), b, cons(head(a), acc));
  } else {
    return acr_raft_store__mergeI64s(a, tail(b), cons(head(b), acc));
  }
}

/** Sort an i64 list in ascending order in O(n log n). */
// local
/** @param {readonly bigint[]} xs @returns {readonly bigint[]} */
function acr_raft_store__sortI64s(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    const sp = acr_raft_store__splitI64s(xs, null, null);
    return acr_raft_store__mergeI64s(acr_raft_store__sortI64s(head(sp)), acr_raft_store__sortI64s(tail(sp)), null);
  }
}

/** Gather WalEntry records for sorted ascending indices ks. */
// local
/** @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {readonly bigint[]} ks @param {readonly AcrRaftStore__WalEntry[]} acc @returns {readonly AcrRaftStore__WalEntry[]} */
function acr_raft_store__collectByKeys(m, ks, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return acr_raft_store__collectByKeys(m, tail(ks), cons((m.get(head(ks)) ?? null), acc));
  }
}

/**
 * Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
 * Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
 */
// local
/** @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {bigint} idx @param {bigint} hi @param {readonly AcrRaftStore__WalEntry[]} acc @returns {readonly AcrRaftStore__WalEntry[]} */
function acr_raft_store__collectPostSnapDense(m, idx, hi, acc) {
  if ((idx > hi)) {
    return reverse(acc);
  } else {
    const acc1 = (m.has(idx) ? cons((m.get(idx) ?? null), acc) : acc);
    if ((idx === hi)) {
      return reverse(acc1);
    } else {
      return acr_raft_store__collectPostSnapDense(m, al_wrap((idx + 1n)), hi, acc1);
    }
  }
}

/** Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback. */
// local
/** @param {ReadonlyMap<bigint, AcrRaftStore__WalEntry>} m @param {bigint} snapIdx @param {bigint} hi @returns {readonly AcrRaftStore__WalEntry[]} */
function acr_raft_store__collectPostSnap(m, snapIdx, hi) {
  if (((hi <= snapIdx) || (al_len(m) === 0n))) {
    return null;
  } else if (((snapIdx >= 0n) && (al_wrap((hi - snapIdx)) <= al_wrap((2n * al_len(m)))))) {
    return acr_raft_store__collectPostSnapDense(m, al_wrap((snapIdx + 1n)), hi, null);
  } else {
    return acr_raft_store__collectByKeys(m, acr_raft_store__sortI64s(acr_raft_store__postSnapKeys(mapKeys(m), snapIdx, null)), null);
  }
}

/** Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err. */
// local
/** @param {string} blob @returns {Result<[bigint, bigint, readonly bigint[], ReadonlyMap<string, string>], string>} */
function acr_raft_store__decodeSnapFile(blob) {
  const n = al_len(blob);
  if (((n < 28n) ||
    (!(al_equal(al_sub(blob, 0n, 4n), "RSN1"))) ||
    (!al_truthy(acr_raft_store__verifyCrc(blob))))) {
    return err("corrupted snap.bin header or crc");
  } else {
    const end = al_wrap((n - 4n));
    const sidx = acr_raft_store__decU60(blob, 4n);
    const stm = acr_raft_store__decU60(blob, 12n);
    const vr = acr_raft_store__decVoters(blob, 20n, end);
    if (((sidx < 0n) || (stm < 0n) || (vr === null) || (al_wrap((tail(vr) + 4n)) > end))) {
      return err("corrupted snap.bin voters");
    } else {
      const kcnt = acr_raft_store__decU32(blob, tail(vr));
      const kvr = acr_raft_store__decKvLoop(blob, al_wrap((tail(vr) + 4n)), end, kcnt, new Map());
      if (((kvr === null) || (!(tail(kvr) === end)))) {
        return err("corrupted snap.bin kv payload");
      } else {
        return ok([sidx, stm, head(vr), head(kvr)]);
      }
    }
  }
}

/** Decode meta.bin bytes (v1 or v2 with immutable base-voters) into #(term voted-for voters base-voters) or Err. */
// local
/** @param {string} blob @returns {Result<[bigint, (bigint | null), readonly bigint[], readonly bigint[]], string>} */
function acr_raft_store__decodeMetaFile(blob) {
  const n = al_len(blob);
  if (((n < 29n) ||
    (!(al_equal(al_sub(blob, 0n, 4n), "RMT1"))) ||
    (!al_truthy(acr_raft_store__verifyCrc(blob))))) {
    return err("corrupted meta.bin header or crc");
  } else {
    const ver = acr_raft_store__decU32(blob, 4n);
    const end = al_wrap((n - 4n));
    if ((ver === 1n)) {
      const mr = acr_raft_store__decMetaBody(blob, 8n, end);
      if (((mr === null) || (!(al_at(mr, 3n) === end)))) {
        return err("corrupted meta.bin body");
      } else {
        return ok([al_at(mr, 0n), al_at(mr, 1n), al_at(mr, 2n), null]);
      }
    } else if ((ver === 2n)) {
      const mr = acr_raft_store__decMetaBody(blob, 8n, end);
      if ((mr === null)) {
        return err("corrupted meta.bin body");
      } else {
        const br = acr_raft_store__decVoters(blob, al_at(mr, 3n), end);
        if (((br === null) || (!(tail(br) === end)))) {
          return err("corrupted meta.bin base-voters");
        } else {
          return ok([al_at(mr, 0n), al_at(mr, 1n), al_at(mr, 2n), head(br)]);
        }
      }
    } else {
      return err("unsupported meta.bin version");
    }
  }
}

/** Internal recovery helper returning (Ok (cons RaftRecovered last-wal-crc)) or (Err msg). */
// local
/** @param {string} dir @param {readonly bigint[]} defaultVoters @caps (!fs !try) @returns {Result<[AcrRaftStore__RaftRecovered, bigint], string>} */
function acr_raft_store__recoverDirWithCrc(dir, defaultVoters) {
  const sr = acr_raft_store__readOptionalFile((dir + "/snap.bin"));
  const __xar_m = sr;
  if (false) {
    return err(e);
  }
  if (false) {
    const snapRes = (
      (sblob === null)
        ? ok([0n, 0n, defaultVoters, new Map()])
        : acr_raft_store__decodeSnapFile(sblob)
    );
    const __xar_m_2 = snapRes;
    if (false) {
      return err(e);
    }
    if (false) {
      const mr = acr_raft_store__readOptionalFile((dir + "/meta.bin"));
      const __xar_m_3 = mr;
      if (false) {
        return err(e);
      }
      if (false) {
        const metaRes = (
          (mblob === null)
            ? ok([0n, null, al_at(sp0, 2n), al_at(sp0, 2n)])
            : acr_raft_store__decodeMetaFile(mblob)
        );
        const __xar_m_4 = metaRes;
        if (false) {
          return err(e);
        }
        if (false) {
          const baseVs = (((sblob === null) && (!(al_at(mp, 3n) === null))) ? al_at(mp, 3n) : al_at(sp0, 2n));
          const sp = [al_at(sp0, 0n), al_at(sp0, 1n), baseVs, al_at(sp0, 3n)];
          return acr_raft_store__recoverWalStage(dir, sp, [al_at(mp, 0n), al_at(mp, 1n), al_at(mp, 2n)]);
        }
        return null;
      }
      return null;
    }
    return null;
  }
  return null;
}

/** Replay snapshot + metadata + WAL from dir, truncating any torn tail and rejecting mid-file corruption. */
/** @param {string} dir @param {readonly bigint[]} defaultVoters @caps (!fs !try) @returns {Result<AcrRaftStore__RaftRecovered, string>} */
function acr_raft_store__raftStoreRecoverDir(dir, defaultVoters) {
  const __xar_m = acr_raft_store__recoverDirWithCrc(dir, defaultVoters);
  if (false) {
    return err(e);
  }
  if (false) {
    return ok(head(pr));
  }
  return null;
}

/** Stage 2 of recovery: replay wal.bin on top of decoded snapshot sp and metadata mp, returning last CRC. */
// local
/** @param {string} dir @param {[bigint, bigint, readonly bigint[], ReadonlyMap<string, string>]} sp @param {[bigint, (bigint | null), readonly bigint[]]} mp @caps (!fs !try) @returns {Result<[AcrRaftStore__RaftRecovered, bigint], string>} */
function acr_raft_store__recoverWalStage(dir, sp, mp) {
  const walPath = (dir + "/wal.bin");
  const wr = acr_raft_store__readOptionalFile(walPath);
  const acc0 = acr_raft_store__makeReplayacc(al_at(mp, 0n), al_at(mp, 1n), al_at(mp, 2n), new Map(), al_at(sp, 0n));
  const icrc = acr_raft_store__walInitCrc();
  const __xar_m = wr;
  if (false) {
    return err(e);
  }
  if (false) {
    if (((wblob === null) || (al_len(wblob) === 0n))) {
      return ok(
        cons(
          acr_raft_store__makeRaftrecovered(
            al_at(mp, 0n),
            al_at(mp, 1n),
            al_at(mp, 2n),
            al_at(sp, 0n),
            al_at(sp, 1n),
            al_at(sp, 2n),
            al_at(sp, 3n),
            null,
            null
          ),
          icrc
        )
      );
    } else if ((al_len(wblob) < 8n)) {
      const __xar_m_2 = acr_raft_store__truncateWalFile(walPath, 0n);
      if (false) {
        return err(e);
      }
      if (false) {
        return ok(
          cons(
            acr_raft_store__makeRaftrecovered(
              al_at(mp, 0n),
              al_at(mp, 1n),
              al_at(mp, 2n),
              al_at(sp, 0n),
              al_at(sp, 1n),
              al_at(sp, 2n),
              al_at(sp, 3n),
              null,
              true
            ),
            icrc
          )
        );
      }
      return null;
    } else if (((!(al_equal(al_sub(wblob, 0n, 4n), "RWL2"))) || (!(acr_raft_store__decU32(wblob, 4n) === 2n)))) {
      return err("corrupted wal.bin magic header");
    } else {
      const __xar_m_2 = acr_raft_store__replayWalLoop(wblob, 8n, al_len(wblob), icrc, acc0);
      if (false) {
        return err(e);
      }
      if (false) {
        const acc1 = al_at(res, 0n);
        const validEnd = al_at(res, 1n);
        const truncP = al_at(res, 2n);
        const lastCrc = al_at(res, 3n);
        const trOk = (al_truthy(truncP) ? acr_raft_store__truncateWalFile(walPath, validEnd) : ok(true));
        const __xar_m_3 = trOk;
        if (false) {
          return err(e);
        }
        if (false) {
          const es = acr_raft_store__collectPostSnap(acr_raft_store__replayaccLog(acc1), al_at(sp, 0n), acr_raft_store__replayaccLastIdx(acc1));
          return ok(
            cons(
              acr_raft_store__makeRaftrecovered(
                acr_raft_store__replayaccTerm(acc1),
                acr_raft_store__replayaccVotedFor(acc1),
                acr_raft_store__replayaccVoters(acc1),
                al_at(sp, 0n),
                al_at(sp, 1n),
                al_at(sp, 2n),
                al_at(sp, 3n),
                es,
                truncP
              ),
              lastCrc
            )
          );
        }
        return null;
      }
      return null;
    }
  }
  return null;
}

/** Per-cluster open WAL descriptors and latest chained-CRC per node. */
class AcrRaftStore__StoreHandles {
  constructor(fds, crcs) {
    this.fds = fds;
    this.crcs = crcs;
    Object.freeze(this);
  }
}

/** Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file. */
// local
/** @param {string} dir @caps !fs @returns {bigint} */
function acr_raft_store__openWalAppend(dir) {
  const wpath = (dir + "/wal.bin");
  const fd = fdOpen(wpath, 102n, 420n);
  if ((fd < 0n)) {
    return -1n;
  } else {
    const sz = fdSize(fd);
    if ((sz === 0n)) {
      if ((al_truthy(acr_raft_store__appendSync(fd, acr_raft_store__walHeader())) &&
        (fdFsyncDir(dir) >= 0n))) {
        return fd;
      } else {
        fdClose(fd);
        return -1n;
      }
    } else {
      return fd;
    }
  }
}

/** Close an open WAL fd and drop its cached chain CRC for node-id if present. */
// local
/** @param {AcrRaftStore__StoreHandles} h @param {bigint} nodeId @caps !fs @returns {AcrRaftStore__StoreHandles} */
function acr_raft_store__closeNodeHandle(h, nodeId) {
  const fds = acr_raft_store__storehandlesFds(h);
  const crcs = acr_raft_store__storehandlesCrcs(h);
  if (fds.has(nodeId)) {
    const fd = (fds.get(nodeId) ?? null);
    if ((fd >= 0n)) {
      fdClose(fd);
    } else {
      0n;
    }
    return acr_raft_store__makeStorehandles(
      mapDel(fds, nodeId),
      (crcs.has(nodeId) ? mapDel(crcs, nodeId) : crcs)
    );
  } else {
    return acr_raft_store__makeStorehandles(fds, (crcs.has(nodeId) ? mapDel(crcs, nodeId) : crcs));
  }
}

/** Close all open WAL fds on shutdown. */
// local
/** @param {ReadonlyMap<bigint, bigint>} fds @param {readonly bigint[]} ks @caps !fs @returns {boolean} */
function acr_raft_store__closeAllFds(fds, ks) {
  if ((ks === null)) {
    return true;
  } else {
    const fd = (fds.get(head(ks)) ?? null);
    if ((fd >= 0n)) {
      fdClose(fd);
    } else {
      0n;
    }
    return acr_raft_store__closeAllFds(fds, tail(ks));
  }
}

/** Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd. */
// local
/** @param {string} dataDir @param {AcrRaftStore__StoreHandles} h @param {bigint} nodeId @param {readonly bigint[]} defaultVoters @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @caps (!fs !actors !try) @returns {AcrRaftStore__StoreHandles} */
function acr_raft_store__handleInitNode(dataDir, h, nodeId, defaultVoters, replyTo) {
  acr_raft_store__ensureDir(dataDir);
  const ndir = acr_raft_store__raftStoreNodeDir(dataDir, nodeId);
  const _ = acr_raft_store__ensureDir(ndir);
  const h0 = acr_raft_store__closeNodeHandle(h, nodeId);
  const __xar_m = acr_raft_store__recoverDirWithCrc(ndir, defaultVoters);
  if (false) {
    send(replyTo, AcrRaftStore__StoreRecRes(err(e)));
    return h0;
  }
  if (false) {
    const rec = head(pr);
    const lastCrc = tail(pr);
    const mpath = (ndir + "/meta.bin");
    const mexist = acr_raft_store__readOptionalFile(mpath);
    const initMetaRes = (() => {
      const __xar_m_2 = mexist;
      if (false) {
        return err(e);
      }
      if (false) {
        return acr_raft_store__writeAtomic(ndir, mpath, acr_raft_store__encodeMetaFile(acr_raft_store__raftrecoveredTerm(rec), acr_raft_store__raftrecoveredVotedFor(rec), acr_raft_store__raftrecoveredVoters(rec), acr_raft_store__raftrecoveredSnapVoters(rec)));
      }
      if (false) {
        return ok(true);
      }
      return null;
    })();
    const __xar_m_2 = initMetaRes;
    if (false) {
      send(replyTo, AcrRaftStore__StoreRecRes(err(e)));
      return h0;
    }
    if (false) {
      const fd = acr_raft_store__openWalAppend(ndir);
      if ((fd < 0n)) {
        send(replyTo, AcrRaftStore__StoreRecRes(err(("failed to open wal.bin in " + ndir))));
        return h0;
      } else {
        send(replyTo, AcrRaftStore__StoreRecRes(ok(rec)));
        return acr_raft_store__makeStorehandles(
          mapPut(acr_raft_store__storehandlesFds(h0), nodeId, fd),
          mapPut(acr_raft_store__storehandlesCrcs(h0), nodeId, lastCrc)
        );
      }
    }
    return null;
  }
  return null;
}

/**
 * Handle StoreSaveSnap: atomic snap.bin + atomic meta.bin + atomic compacted wal.bin rewrite.
 * Keeps the old WAL fd and chain CRC intact until the replacement wal.bin is atomically renamed and reopened.
 */
// local
/** @param {string} dataDir @param {AcrRaftStore__StoreHandles} h @param {bigint} nodeId @param {bigint} term @param {(bigint | null)} votedFor @param {readonly bigint[]} voters @param {bigint} sidx @param {bigint} sterm @param {readonly bigint[]} svoters @param {ReadonlyMap<string, string>} skv @param {readonly AcrRaftStore__WalEntry[]} rem @param {Pid<AcrRaftStore__RaftStoreReply>} replyTo @caps (!fs !actors !try) @returns {AcrRaftStore__StoreHandles} */
function acr_raft_store__handleSaveSnap(dataDir, h, nodeId, term, votedFor, voters, sidx, sterm, svoters, skv, rem, replyTo) {
  const ndir = acr_raft_store__raftStoreNodeDir(dataDir, nodeId);
  const sbytes = acr_raft_store__encodeSnapFile(sidx, sterm, svoters, skv);
  const __xar_m = acr_raft_store__writeAtomic(ndir, (ndir + "/snap.bin"), sbytes);
  if (false) {
    send(replyTo, AcrRaftStore__StoreAck(null, e));
    return h;
  }
  if (false) {
    const mbytes = acr_raft_store__encodeMetaFile(term, votedFor, voters, svoters);
    const __xar_m_2 = acr_raft_store__writeAtomic(ndir, (ndir + "/meta.bin"), mbytes);
    if (false) {
      send(replyTo, AcrRaftStore__StoreAck(null, e));
      return h;
    }
    if (false) {
      const mfr = acr_raft_store__encodeWalMeta(acr_raft_store__walInitCrc(), term, votedFor, voters);
      const afr = ((rem === null) ? cons("", tail(mfr)) : acr_raft_store__encodeWalAppend(tail(mfr), rem));
      const wbytes = (acr_raft_store__walHeader() + head(mfr) + head(afr));
      const finalCrc = tail(afr);
      const __xar_m_3 = acr_raft_store__writeAtomic(ndir, (ndir + "/wal.bin"), wbytes);
      if (false) {
        send(replyTo, AcrRaftStore__StoreAck(null, e));
        return h;
      }
      if (false) {
        const newFd = acr_raft_store__openWalAppend(ndir);
        if ((newFd < 0n)) {
          const h0 = acr_raft_store__closeNodeHandle(h, nodeId);
          send(replyTo, AcrRaftStore__StoreAck(null, "reopen wal failed"));
          return h0;
        } else {
          const h0 = acr_raft_store__closeNodeHandle(h, nodeId);
          send(replyTo, AcrRaftStore__StoreAck(true, ""));
          return acr_raft_store__makeStorehandles(
            mapPut(acr_raft_store__storehandlesFds(h0), nodeId, newFd),
            mapPut(acr_raft_store__storehandlesCrcs(h0), nodeId, finalCrc)
          );
        }
      }
      return null;
    }
    return null;
  }
  return null;
}

/** Append one pre-encoded chained WAL frame for nid, updating its chain CRC iff append-sync succeeds. */
// local
/** @param {AcrRaftStore__StoreHandles} h @param {bigint} nid @param {[string, bigint]} fr @caps !fs @returns {[boolean, AcrRaftStore__StoreHandles]} */
function acr_raft_store__appendChainedFrame(h, nid, fr) {
  const fds = acr_raft_store__storehandlesFds(h);
  const fd = al_map_get_or(fds, nid, -1n);
  const ok = ((fd >= 0n) ? acr_raft_store__appendSync(fd, fr[0]) : null);
  if (al_truthy(ok)) {
    return cons(
      true,
      acr_raft_store__makeStorehandles(fds, mapPut(acr_raft_store__storehandlesCrcs(h), nid, fr[1]))
    );
  } else {
    return cons(null, h);
  }
}

/** Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster. */
// local
/** @param {string} dataDir @param {AcrRaftStore__StoreHandles} h @caps (!fs !actors !try) @returns {string} */
function acr_raft_store__storeActorLoop(dataDir, h) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreInitNode")) {
    const nid = __xar_msg.nodeId;
    const dflt = __xar_msg.defaultVoters;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeActorLoop(dataDir, acr_raft_store__handleInitNode(dataDir, h, nid, dflt, replyTo));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreSaveMeta")) {
    const nid = __xar_msg.nodeId;
    const term = __xar_msg.term;
    const vf = __xar_msg.votedFor;
    const voters = __xar_msg.voters;
    const baseVoters = __xar_msg.baseVoters;
    const replyTo = __xar_msg.replyTo;
    const ndir = acr_raft_store__raftStoreNodeDir(dataDir, nid);
    const prev = al_map_get_or(acr_raft_store__storehandlesCrcs(h), nid, acr_raft_store__walInitCrc());
    const res1 = acr_raft_store__appendChainedFrame(h, nid, acr_raft_store__encodeWalMeta(prev, term, vf, voters));
    const ok1 = head(res1);
    const h1 = tail(res1);
    const ok2 = (
      al_truthy(ok1)
        ? (() => {
          const __xar_m = acr_raft_store__writeAtomic(ndir, (ndir + "/meta.bin"), acr_raft_store__encodeMetaFile(term, vf, voters, baseVoters));
          if (false) {
            return true;
          }
          if (false) {
            return null;
          }
          return null;
        })()
        : null
    );
    send(replyTo, AcrRaftStore__StoreAck(ok2, (al_truthy(ok2) ? "" : "save-meta failed")));
    return acr_raft_store__storeActorLoop(dataDir, h1);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreAppend")) {
    const nid = __xar_msg.nodeId;
    const entries = __xar_msg.entries;
    const replyTo = __xar_msg.replyTo;
    if ((entries === null)) {
      send(replyTo, AcrRaftStore__StoreAck(true, ""));
      return acr_raft_store__storeActorLoop(dataDir, h);
    } else {
      const prev = al_map_get_or(acr_raft_store__storehandlesCrcs(h), nid, acr_raft_store__walInitCrc());
      const res = acr_raft_store__appendChainedFrame(h, nid, acr_raft_store__encodeWalAppend(prev, entries));
      const ok = head(res);
      send(replyTo, AcrRaftStore__StoreAck(ok, (al_truthy(ok) ? "" : "wal-append failed")));
      return acr_raft_store__storeActorLoop(dataDir, tail(res));
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreTruncate")) {
    const nid = __xar_msg.nodeId;
    const keepIdx = __xar_msg.keepIndex;
    const replyTo = __xar_msg.replyTo;
    const prev = al_map_get_or(acr_raft_store__storehandlesCrcs(h), nid, acr_raft_store__walInitCrc());
    const res = acr_raft_store__appendChainedFrame(h, nid, acr_raft_store__encodeWalTruncate(prev, keepIdx));
    const ok = head(res);
    send(replyTo, AcrRaftStore__StoreAck(ok, (al_truthy(ok) ? "" : "wal-truncate failed")));
    return acr_raft_store__storeActorLoop(dataDir, tail(res));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreSaveSnap")) {
    const nid = __xar_msg.nodeId;
    const term = __xar_msg.term;
    const vf = __xar_msg.votedFor;
    const voters = __xar_msg.voters;
    const sidx = __xar_msg.snapIndex;
    const sterm = __xar_msg.snapTerm;
    const svoters = __xar_msg.snapVoters;
    const skv = __xar_msg.snapKv;
    const rem = __xar_msg.remEntries;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeActorLoop(dataDir, acr_raft_store__handleSaveSnap(dataDir, h, nid, term, vf, voters, sidx, sterm, svoters, skv, rem, replyTo));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreCloseNode")) {
    const nid = __xar_msg.nodeId;
    const replyTo = __xar_msg.replyTo;
    const h1 = acr_raft_store__closeNodeHandle(h, nid);
    send(replyTo, AcrRaftStore__StoreAck(true, ""));
    return acr_raft_store__storeActorLoop(dataDir, h1);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreShutdown")) {
    const replyTo = __xar_msg.replyTo;
    acr_raft_store__closeAllFds(acr_raft_store__storehandlesFds(h), mapKeys(acr_raft_store__storehandlesFds(h)));
    send(replyTo, AcrRaftStore__StoreAck(true, ""));
    return sym("stopped");
  }
  return null;
}

/** Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use. */
// local
/** @param {string} dataDir @param {ReadonlyMap<bigint, Pid<AcrRaftStore__RaftStoreMsg>>} workers @param {bigint} nid @param {AcrRaftStore__RaftStoreMsg} msg @caps (!fs !actors !try) @returns {ReadonlyMap<bigint, Pid<AcrRaftStore__RaftStoreMsg>>} */
function acr_raft_store__dispatchToNode(dataDir, workers, nid, msg) {
  if (workers.has(nid)) {
    send((workers.get(nid) ?? null), msg);
    return workers;
  } else {
    const w = spawn(
      acr_raft_store__storeActorLoop,
      [dataDir, acr_raft_store__makeStorehandles(new Map(), new Map())]
    );
    send(w, msg);
    return mapPut(workers, nid, w);
  }
}

/** Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs. */
// local
/** @param {ReadonlyMap<bigint, Pid<AcrRaftStore__RaftStoreMsg>>} workers @param {readonly bigint[]} keys @param {ReadonlyMap<Pid<AcrRaftStore__RaftStoreMsg>, boolean>} pend @caps !actors @returns {ReadonlyMap<Pid<AcrRaftStore__RaftStoreMsg>, boolean>} */
function acr_raft_store__sendShutdownAll(workers, keys, pend) {
  if ((keys === null)) {
    return pend;
  } else {
    const w = (workers.get(head(keys)) ?? null);
    monitor(w);
    send(w, AcrRaftStore__StoreShutdown(self()));
    return acr_raft_store__sendShutdownAll(workers, tail(keys), mapPut(pend, w, true));
  }
}

/**
 * Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
 * workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
 * per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
 */
// local
/** @param {ReadonlyMap<Pid<AcrRaftStore__RaftStoreMsg>, boolean>} pend @param {bigint} total @param {bigint} acks @param {boolean} ok @caps !actors @returns {boolean} */
function acr_raft_store__awaitShutdownAll(pend, total, acks, ok) {
  if ((al_len(pend) === 0n)) {
    return (al_truthy(ok) ? al_bool((acks === total)) : null);
  } else {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaftStore__StoreAck")) {
        const b = __xar_m.ok;
        return acr_raft_store__awaitShutdownAll(pend, total, al_wrap((acks + 1n)), (al_truthy(ok) ? b : null));
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (pend.has(p)) {
          return acr_raft_store__awaitShutdownAll(mapDel(pend, p), total, acks, ok);
        }
      }
      return null;
    }
  }
}

/**
 * Dispatcher actor routing each replica's disk operations to its own per-node storage worker so
 * independent replicas execute WAL/meta/snapshot fsyncs concurrently without cross-node serialization.
 */
// local
/** @param {string} dataDir @param {ReadonlyMap<bigint, Pid<AcrRaftStore__RaftStoreMsg>>} workers @caps (!fs !actors !try) @returns {string} */
function acr_raft_store__storeDispatchLoop(dataDir, workers) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreInitNode")) {
    const nid = __xar_msg.nodeId;
    const dflt = __xar_msg.defaultVoters;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeDispatchLoop(dataDir, acr_raft_store__dispatchToNode(dataDir, workers, nid, AcrRaftStore__StoreInitNode(nid, dflt, replyTo)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreSaveMeta")) {
    const nid = __xar_msg.nodeId;
    const term = __xar_msg.term;
    const vf = __xar_msg.votedFor;
    const voters = __xar_msg.voters;
    const baseVoters = __xar_msg.baseVoters;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeDispatchLoop(dataDir, acr_raft_store__dispatchToNode(dataDir, workers, nid, AcrRaftStore__StoreSaveMeta(nid, term, vf, voters, baseVoters, replyTo)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreAppend")) {
    const nid = __xar_msg.nodeId;
    const entries = __xar_msg.entries;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeDispatchLoop(dataDir, acr_raft_store__dispatchToNode(dataDir, workers, nid, AcrRaftStore__StoreAppend(nid, entries, replyTo)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreTruncate")) {
    const nid = __xar_msg.nodeId;
    const keepIdx = __xar_msg.keepIndex;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeDispatchLoop(dataDir, acr_raft_store__dispatchToNode(dataDir, workers, nid, AcrRaftStore__StoreTruncate(nid, keepIdx, replyTo)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreSaveSnap")) {
    const nid = __xar_msg.nodeId;
    const term = __xar_msg.term;
    const vf = __xar_msg.votedFor;
    const voters = __xar_msg.voters;
    const sidx = __xar_msg.snapIndex;
    const sterm = __xar_msg.snapTerm;
    const svoters = __xar_msg.snapVoters;
    const skv = __xar_msg.snapKv;
    const rem = __xar_msg.remEntries;
    const replyTo = __xar_msg.replyTo;
    return acr_raft_store__storeDispatchLoop(dataDir, acr_raft_store__dispatchToNode(dataDir, workers, nid, AcrRaftStore__StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, replyTo)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreCloseNode")) {
    const nid = __xar_msg.nodeId;
    const replyTo = __xar_msg.replyTo;
    if (workers.has(nid)) {
      send((workers.get(nid) ?? null), AcrRaftStore__StoreCloseNode(nid, replyTo));
      return acr_raft_store__storeDispatchLoop(dataDir, workers);
    } else {
      send(replyTo, AcrRaftStore__StoreAck(true, ""));
      return acr_raft_store__storeDispatchLoop(dataDir, workers);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaftStore__StoreShutdown")) {
    const replyTo = __xar_msg.replyTo;
    spawn(
      (() => {
        const pend = acr_raft_store__sendShutdownAll(workers, mapKeys(workers), new Map());
        const ok = acr_raft_store__awaitShutdownAll(pend, al_len(pend), 0n, true);
        send(replyTo, AcrRaftStore__StoreAck(ok, (al_truthy(ok) ? "" : "store worker shutdown failed")));
        return sym("stopped");
      }),
      null
    );
    return sym("stopped");
  }
  return null;
}

/** Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size. */
/** @template V @param {ReadonlyMap<bigint, V>} src @param {bigint} from @param {bigint} to_2 @param {ReadonlyMap<bigint, V>} acc @returns {ReadonlyMap<bigint, V>} */
function acr_raft_store__mapCopyRange(src, from, to_2, acc) {
  if ((from > to_2)) {
    return acc;
  } else if (((from < 0n) || (to_2 < 0n) || (al_wrap((to_2 - from)) > al_len(src)))) {
    return al_map_fold(((a, k, val) => {
      if (((k >= from) && (k <= to_2))) {
        return mapPut(a, k, val);
      } else {
        return a;
      }
    }), acc, src);
  } else {
    const acc1 = (src.has(from) ? mapPut(acc, from, (src.get(from) ?? null)) : acc);
    if ((from === to_2)) {
      return acc1;
    } else {
      return acr_raft_store__mapCopyRange(src, al_wrap((from + 1n)), to_2, acc1);
    }
  }
}

/** Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size. */
/** @template V @param {ReadonlyMap<bigint, V>} m @param {bigint} from @param {bigint} to_2 @returns {ReadonlyMap<bigint, V>} */
function acr_raft_store__mapDropRange(m, from, to_2) {
  if ((from > to_2)) {
    return m;
  } else if (((from < 0n) || (to_2 < 0n) || (al_wrap((to_2 - from)) > al_len(m)))) {
    return al_map_fold(((a, k, val) => {
      if (((k >= from) && (k <= to_2))) {
        return a;
      } else {
        return mapPut(a, k, val);
      }
    }), new Map(), m);
  } else {
    const m1 = (m.has(from) ? mapDel(m, from) : m);
    if ((from === to_2)) {
      return m1;
    } else {
      return acr_raft_store__mapDropRange(m1, al_wrap((from + 1n)), to_2);
    }
  }
}

/** Spawn the per-cluster durable storage actor rooted at data-dir. */
/** @param {string} dataDir @caps (!fs !actors !try) @returns {Pid<AcrRaftStore__RaftStoreMsg>} */
function acr_raft_store__raftStoreActorStart(dataDir) {
  acr_raft_store__ensureDir(dataDir);
  return spawn(acr_raft_store__storeDispatchLoop, [dataDir, new Map()]);
}

