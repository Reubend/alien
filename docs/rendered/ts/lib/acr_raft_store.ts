// [Alien pure view (ts) | 88 fns, 6 structs | 21 effectful]
// effects: spawn=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as result from "./result";

export namespace acr_raft_store {
  // export: walentry, make-walentry, walentry-term, walentry-index, walentry-tag, walentry-key, walentry-v1, walentry-v2, raftrecovered, make-raftrecovered, raftrecovered-term, raftrecovered-voted-for, raftrecovered-voters, raftrecovered-snap-index, raftrecovered-snap-term, raftrecovered-snap-voters, raftrecovered-snap-kv, raftrecovered-entries, raftrecovered-truncated-tail, raftstorereply, storeack, storerecres, raftstoremsg, storeinitnode, storesavemeta, storeappend, storetruncate, storesavesnap, storeclosenode, storeshutdown, voters-init, voters-has, voters-add, voters-rem, parse-node-id, map-copy-range, map-drop-range, raft-store-node-dir, raft-store-recover-dir, raft-store-actor-start

  /** One serializable Raft log entry stored in wal.bin. */
  export interface WalEntry {
    readonly term: bigint;
    readonly index: bigint;
    readonly tag: string;
    readonly key: string;
    readonly v1: string;
    readonly v2: string;
  }

  /** Full persistent state recovered from a replica's on-disk data directory. */
  export interface RaftRecovered {
    readonly term: bigint;
    readonly votedFor: bigint | null;
    readonly voters: readonly bigint[];
    readonly snapIndex: bigint;
    readonly snapTerm: bigint;
    readonly snapVoters: readonly bigint[];
    readonly snapKv: ReadonlyMap<string, string>;
    readonly entries: readonly WalEntry[];
    readonly truncatedTail: boolean;
  }

  /** Synchronous replies sent by the cluster storage actor back to replicas and router. */
  export type RaftStoreReply = { tag: "StoreAck"; ok: boolean; err: string } | { tag: "StoreRecRes"; res: Result<RaftRecovered, string> };
  export function StoreAck(ok: boolean, err: string): RaftStoreReply { return { tag: "StoreAck", ok, err }; }
  export function StoreRecRes(res: Result<RaftRecovered, string>): RaftStoreReply { return { tag: "StoreRecRes", res }; }

  /** Commands accepted by the per-cluster durable storage actor. */
  export type RaftStoreMsg = { tag: "StoreInitNode"; nodeId: bigint; defaultVoters: readonly bigint[]; replyTo: Pid<RaftStoreReply> } | { tag: "StoreSaveMeta"; nodeId: bigint; term: bigint; votedFor: bigint | null; voters: readonly bigint[]; baseVoters: readonly bigint[]; replyTo: Pid<RaftStoreReply> } | { tag: "StoreAppend"; nodeId: bigint; entries: readonly WalEntry[]; replyTo: Pid<RaftStoreReply> } | { tag: "StoreTruncate"; nodeId: bigint; keepIndex: bigint; replyTo: Pid<RaftStoreReply> } | { tag: "StoreSaveSnap"; nodeId: bigint; term: bigint; votedFor: bigint | null; voters: readonly bigint[]; snapIndex: bigint; snapTerm: bigint; snapVoters: readonly bigint[]; snapKv: ReadonlyMap<string, string>; remEntries: readonly WalEntry[]; replyTo: Pid<RaftStoreReply> } | { tag: "StoreCloseNode"; nodeId: bigint; replyTo: Pid<RaftStoreReply> } | { tag: "StoreShutdown"; replyTo: Pid<RaftStoreReply> };
  export function StoreInitNode(nodeId: bigint, defaultVoters: readonly bigint[], replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreInitNode", nodeId, defaultVoters, replyTo }; }
  export function StoreSaveMeta(nodeId: bigint, term: bigint, votedFor: bigint | null, voters: readonly bigint[], baseVoters: readonly bigint[], replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreSaveMeta", nodeId, term, votedFor, voters, baseVoters, replyTo }; }
  export function StoreAppend(nodeId: bigint, entries: readonly WalEntry[], replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreAppend", nodeId, entries, replyTo }; }
  export function StoreTruncate(nodeId: bigint, keepIndex: bigint, replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreTruncate", nodeId, keepIndex, replyTo }; }
  export function StoreSaveSnap(nodeId: bigint, term: bigint, votedFor: bigint | null, voters: readonly bigint[], snapIndex: bigint, snapTerm: bigint, snapVoters: readonly bigint[], snapKv: ReadonlyMap<string, string>, remEntries: readonly WalEntry[], replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreSaveSnap", nodeId, term, votedFor, voters, snapIndex, snapTerm, snapVoters, snapKv, remEntries, replyTo }; }
  export function StoreCloseNode(nodeId: bigint, replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreCloseNode", nodeId, replyTo }; }
  export function StoreShutdown(replyTo: Pid<RaftStoreReply>): RaftStoreMsg { return { tag: "StoreShutdown", replyTo }; }

  /** Build initial sorted voter list (i ... n-1). */
  // local
  function votersInitLoop(i: bigint, n: bigint, acc: readonly bigint[]): readonly bigint[] {
    if ((i >= n)) {
      return reverse(acc);
    } else {
      return votersInitLoop(al_wrap((i + 1n)), n, cons(i, acc));
    }
  }

  /** Build initial voter list (0 1 ... n-1) for n nodes. */
  export function votersInit(n: bigint): readonly bigint[] {
    return votersInitLoop(0n, n, null);
  }

  /** True when id is present in voter list vs. */
  export function votersHas(vs: readonly bigint[], id: bigint): boolean {
    if ((vs === null)) {
      return null;
    } else if ((head(vs) === id)) {
      return true;
    } else {
      return votersHas(tail(vs), id);
    }
  }

  /** Reverse-prepend an i64 prefix onto tail in O(1) stack. */
  // local
  function revI64Onto(pre: readonly bigint[], tail_2: readonly bigint[]): readonly bigint[] {
    if ((pre === null)) {
      return tail_2;
    } else {
      return revI64Onto(tail(pre), cons(head(pre), tail_2));
    }
  }

  /** Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack). */
  // local
  function votersAddGo(vs: readonly bigint[], id: bigint, pre: readonly bigint[]): readonly bigint[] {
    if ((vs === null)) {
      return revI64Onto(pre, [id]);
    } else if ((head(vs) === id)) {
      return revI64Onto(pre, vs);
    } else if ((id < head(vs))) {
      return revI64Onto(pre, cons(id, vs));
    } else {
      return votersAddGo(tail(vs), id, cons(head(vs), pre));
    }
  }

  /** Insert id into sorted voter list vs without duplicates. */
  export function votersAdd(vs: readonly bigint[], id: bigint): readonly bigint[] {
    return votersAddGo(vs, id, null);
  }

  /** Tail-recursive removal of id from voter list vs (O(1) stack). */
  // local
  function votersRemGo(vs: readonly bigint[], id: bigint, pre: readonly bigint[]): readonly bigint[] {
    if ((vs === null)) {
      return reverse(pre);
    } else if ((head(vs) === id)) {
      return revI64Onto(pre, tail(vs));
    } else {
      return votersRemGo(tail(vs), id, cons(head(vs), pre));
    }
  }

  /** Remove id from voter list vs. */
  export function votersRem(vs: readonly bigint[], id: bigint): readonly bigint[] {
    return votersRemGo(vs, id, null);
  }

  /** Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed. */
  // local
  function parseNodeIdLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
    if ((i >= n)) {
      return acc;
    } else {
      const c = al_at(s, i);
      if (((c >= 48n) && (c <= 57n))) {
        const d = al_wrap((c - 48n));
        if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
          return -1n;
        } else {
          return parseNodeIdLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
        }
      } else {
        return -1n;
      }
    }
  }

  /** Parse node ID from config entry key string, returning -1 if invalid. */
  export function parseNodeId(s: string): bigint {
    if ((al_len(s) === 0n)) {
      return -1n;
    } else {
      return parseNodeIdLoop(s, 0n, al_len(s), 0n);
    }
  }

  /** Encode an unsigned 16-bit integer as 2 big-endian bytes. */
  // local
  function encU16(v: bigint): string {
    return (bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
  }

  /** Encode an unsigned 32-bit integer as 4 big-endian bytes. */
  // local
  function encU32(v: bigint): string {
    return (bytesByte(((v >> 24n) & 255n)) + bytesByte(((v >> 16n) & 255n)) + bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
  }

  /** Encode a 64-bit integer as 8 big-endian bytes. */
  // local
  function encI64(v: bigint): string {
    return (encU32(((v >> 32n) & 4294967295n)) + encU32((v & 4294967295n)));
  }

  /** Decode an unsigned 16-bit big-endian integer at off. */
  // local
  function decU16(s: string, off: bigint): bigint {
    return (al_wrap((al_at(s, off) << 8n)) | al_at(s, al_wrap((off + 1n))));
  }

  /** Decode an unsigned 32-bit big-endian integer at off. */
  // local
  function decU32(s: string, off: bigint): bigint {
    return (al_wrap((al_at(s, off) << 24n)) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 16n)) | (al_wrap((al_at(s, al_wrap((off + 2n))) << 8n)) | al_at(s, al_wrap((off + 3n))))));
  }

  /** Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60. */
  // local
  function decU60(s: string, off: bigint): bigint {
    const hi = decU32(s, off);
    const lo = decU32(s, al_wrap((off + 4n)));
    if ((hi >= 268435456n)) {
      return -1n;
    } else {
      return (al_wrap((hi << 32n)) | lo);
    }
  }

  /** Encode a length-prefixed (u32) byte string. */
  // local
  function encStr(s: string): string {
    return (encU32(al_len(s)) + s);
  }

  /** Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil. */
  // local
  function decStr(s: string, off: bigint, end: bigint): [string, bigint] | null {
    if ((al_wrap((off + 4n)) > end)) {
      return null;
    } else {
      const n = decU32(s, off);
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
  function encI64List(xs: readonly bigint[], acc: readonly string[]): string {
    if ((xs === null)) {
      return bytesConcat(reverse(acc));
    } else {
      return encI64List(tail(xs), cons(encI64(head(xs)), acc));
    }
  }

  /** Encode voter list with count prefix. */
  // local
  function encVoters(vs: readonly bigint[]): string {
    return (encU32(al_len(vs)) + encI64List(vs, null));
  }

  /** Decode count non-negative 60-bit voter IDs starting at off. */
  // local
  function decVotersLoop(s: string, off: bigint, end: bigint, rem: bigint, acc: readonly bigint[]): [readonly bigint[], bigint] | null {
    if ((rem === 0n)) {
      return cons(reverse(acc), off);
    } else if ((al_wrap((off + 8n)) > end)) {
      return null;
    } else {
      const vid = decU60(s, off);
      if ((vid < 0n)) {
        return null;
      } else {
        return decVotersLoop(s, al_wrap((off + 8n)), end, al_wrap((rem - 1n)), cons(vid, acc));
      }
    }
  }

  /** Decode a count-prefixed voter list at off. */
  // local
  function decVoters(s: string, off: bigint, end: bigint): [readonly bigint[], bigint] | null {
    if ((al_wrap((off + 4n)) > end)) {
      return null;
    } else {
      const cnt = decU32(s, off);
      if (((cnt < 0n) || (cnt > 4096n))) {
        return null;
      } else {
        return decVotersLoop(s, al_wrap((off + 4n)), end, cnt, null);
      }
    }
  }

  /** Encode a single WalEntry into binary bytes. */
  // local
  function encWalEntry(e: WalEntry): string {
    const ts = al_str(walentryTag(e));
    return (encI64(walentryTerm(e)) + encI64(walentryIndex(e)) + encU16(al_len(ts)) + ts + encStr(walentryKey(e)) + encStr(walentryV1(e)) + encStr(walentryV2(e)));
  }

  /** Map serialized tag string back to a canonical Raft command symbol, or nil on unknown tags. */
  // local
  function tagFromStr(s: string): string | null {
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
  function decWalEntry(s: string, off: bigint, end: bigint): [WalEntry, bigint] | null {
    if ((al_wrap((off + 18n)) > end)) {
      return null;
    } else {
      const tm = decU60(s, off);
      const idx = decU60(s, al_wrap((off + 8n)));
      const tlen = decU16(s, al_wrap((off + 16n)));
      const tEnd = al_wrap((al_wrap((off + 18n)) + tlen));
      if (((tm < 0n) || (idx < 1n) || (tEnd > end))) {
        return null;
      } else {
        const tag = tagFromStr(al_sub(s, al_wrap((off + 18n)), tEnd));
        if ((tag === null)) {
          return null;
        } else {
          const kr = decStr(s, tEnd, end);
          if ((kr === null)) {
            return null;
          } else {
            const v1r = decStr(s, tail(kr), end);
            if ((v1r === null)) {
              return null;
            } else {
              const v2r = decStr(s, tail(v1r), end);
              if ((v2r === null)) {
                return null;
              } else {
                return cons(makeWalentry(tm, idx, tag, head(kr), head(v1r), head(v2r)), tail(v2r));
              }
            }
          }
        }
      }
    }
  }

  /** Encode a list of WalEntry records. */
  // local
  function encEntriesLoop(es: readonly WalEntry[], acc: readonly string[]): string {
    if ((es === null)) {
      return bytesConcat(reverse(acc));
    } else {
      return encEntriesLoop(tail(es), cons(encWalEntry(head(es)), acc));
    }
  }

  /** Decode rem WalEntry records starting at off. */
  // local
  function decEntriesLoop(s: string, off: bigint, end: bigint, rem: bigint, acc: readonly WalEntry[]): [readonly WalEntry[], bigint] | null {
    if ((rem === 0n)) {
      return cons(reverse(acc), off);
    } else {
      const er = decWalEntry(s, off, end);
      if ((er === null)) {
        return null;
      } else {
        return decEntriesLoop(s, tail(er), end, al_wrap((rem - 1n)), cons(head(er), acc));
      }
    }
  }

  /** Append a 4-byte big-endian CRC32C checksum over payload. */
  // local
  function sealCrc(payload: string): string {
    return (payload + encU32(bytesCrc32c(payload, 0n, al_len(payload))));
  }

  /** Verify trailing 4-byte big-endian CRC32C checksum of blob. */
  // local
  function verifyCrc(blob: string): boolean {
    const n = al_len(blob);
    return (
      al_bool((n >= 4n)) &&
      al_bool((bytesCrc32c(blob, 0n, al_wrap((n - 4n))) === decU32(blob, al_wrap((n - 4n)))))
    );
  }

  /** Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32). */
  // local
  function walInitCrc(): bigint {
    return 1381452850n;
  }

  /** Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body. */
  // local
  function walBodyCrc(prevCrc: bigint, lenBe: string, body: string): bigint {
    const buf = ("RWLF" + encU32(prevCrc) + lenBe + body);
    return bytesCrc32c(buf, 0n, al_len(buf));
  }

  /** Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc). */
  // local
  function frameWalRec(prevCrc: bigint, body: string): [string, bigint] {
    const lbe = encU32(al_len(body));
    const crc = walBodyCrc(prevCrc, lbe, body);
    return cons((lbe + encU32(crc) + body), crc);
  }

  /** Encode hard-state body shared by meta.bin and WAL-META records. */
  // local
  function encMetaBody(term: bigint, votedFor: bigint | null, voters: readonly bigint[]): string {
    return (encI64(term) + bytesByte(((votedFor === null) ? 0n : 1n)) + encI64(((votedFor === null) ? 0n : votedFor)) + encVoters(voters));
  }

  /** Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil. */
  // local
  function decMetaBody(s: string, off: bigint, end: bigint): [bigint, bigint | null, readonly bigint[], bigint] | null {
    if ((al_wrap((off + 17n)) > end)) {
      return null;
    } else {
      const tm = decU60(s, off);
      const hv = al_at(s, al_wrap((off + 8n)));
      const vf = decU60(s, al_wrap((off + 9n)));
      const vr = decVoters(s, al_wrap((off + 17n)), end);
      if (((vr === null) || (tm < 0n) || (hv > 1n) || ((hv === 1n) && (vf < 0n)))) {
        return null;
      } else {
        return [tm, ((hv === 1n) ? vf : null), head(vr), tail(vr)];
      }
    }
  }

  /** Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer. */
  // local
  function encodeMetaFile(term: bigint, votedFor: bigint | null, voters: readonly bigint[], baseVoters: readonly bigint[]): string {
    return sealCrc(("RMT1" + encU32(2n) + encMetaBody(term, votedFor, voters) + encVoters(baseVoters)));
  }

  /** Encode KV map entries into binary bytes. */
  // local
  function encKvLoop(kv: ReadonlyMap<string, string>, ks: readonly string[], acc: readonly string[]): string {
    if ((ks === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const k = head(ks);
      return encKvLoop(kv, tail(ks), cons((encStr(k) + encStr((kv.get(k) ?? null))), acc));
    }
  }

  /** Decode rem KV pairs starting at off into acc. */
  // local
  function decKvLoop(s: string, off: bigint, end: bigint, rem: bigint, acc: ReadonlyMap<string, string>): [ReadonlyMap<string, string>, bigint] | null {
    if ((rem === 0n)) {
      return cons(acc, off);
    } else {
      const kr = decStr(s, off, end);
      if ((kr === null)) {
        return null;
      } else {
        const vr = decStr(s, tail(kr), end);
        if ((vr === null)) {
          return null;
        } else {
          return decKvLoop(s, tail(vr), end, al_wrap((rem - 1n)), mapPut(acc, head(kr), head(vr)));
        }
      }
    }
  }

  /** Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer. */
  // local
  function encodeSnapFile(snapIdx: bigint, snapTerm: bigint, snapVoters: readonly bigint[], kv: ReadonlyMap<string, string>): string {
    const ks = mapKeys(kv);
    return sealCrc(("RSN1" + encI64(snapIdx) + encI64(snapTerm) + encVoters(snapVoters) + encU32(al_len(ks)) + encKvLoop(kv, ks, null)));
  }

  /** Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing. */
  // local
  function walHeader(): string {
    return ("RWL2" + encU32(2n));
  }

  /** Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc). */
  // local
  function encodeWalMeta(prevCrc: bigint, term: bigint, votedFor: bigint | null, voters: readonly bigint[]): [string, bigint] {
    return frameWalRec(prevCrc, (bytesByte(1n) + encMetaBody(term, votedFor, voters)));
  }

  /** Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc). */
  // local
  function encodeWalAppend(prevCrc: bigint, entries: readonly WalEntry[]): [string, bigint] {
    return frameWalRec(prevCrc, (bytesByte(2n) + encU32(al_len(entries)) + encEntriesLoop(entries, null)));
  }

  /** Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc). */
  // local
  function encodeWalTruncate(prevCrc: bigint, keepIndex: bigint): [string, bigint] {
    return frameWalRec(prevCrc, (bytesByte(3n) + encI64(keepIndex)));
  }

  /** Per-node storage subdirectory path "<data-dir>/node-<id>". */
  export function raftStoreNodeDir(dataDir: string, nodeId: bigint): string {
    return (dataDir + "/node-" + al_str(nodeId));
  }

  /** Best-effort create directory path, ignoring EEXIST. */
  // local
  /** @caps (!fs !try) */
  function ensureDir(path: string): boolean {
    const _ = xaTry(
      ((): boolean => {
        return sysMkdir(path);
      })
    );
    return true;
  }

  /** Write all bytes of data to fd at offset off, looping on short writes. */
  // local
  /** @caps !fs */
  function pwriteAll(fd: bigint, data: string, off: bigint): boolean {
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
        return pwriteAll(fd, al_sub(data, w, n), al_wrap((off + w)));
      }
    }
  }

  /**
   * Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
   * truncate back to the pre-write size so partial bytes never remain mid-WAL.
   */
  // local
  /** @caps !fs */
  function appendSync(fd: bigint, data: string): boolean {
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
  /** @caps (!fs !try) */
  function writeAtomic(dir: string, path: string, data: string): Result<boolean, string> {
    const tmp = (path + ".tmp");
    const fd = fdOpen(tmp, 86n, 420n);
    if ((fd < 0n)) {
      return err(("open failed: " + tmp));
    } else {
      const wok = pwriteAll(fd, data, 0n);
      const sok = (al_truthy(wok) ? al_bool((fdFdatasync(fd) >= 0n)) : null);
      const _ = fdClose(fd);
      if ((!al_truthy(sok))) {
        return err(("write/fsync failed: " + tmp));
      } else {
        const rn = xaTry(
          ((): boolean => {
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
  /** @caps (!fs !try) */
  function readOptionalFile(path: string): Result<string | null, string> {
    const fd = fdOpen(path, 64n, 0n);
    if ((fd === -2n)) {
      return ok(null);
    } else if ((fd < 0n)) {
      return err(("open failed (errno=" + al_str(al_wrap((0n - fd))) + "): " + path));
    } else {
      fdClose(fd);
      const r = xaTry(
        ((): string => {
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
  /** @caps !fs */
  function truncateWalFile(walPath: string, validEnd: bigint): Result<boolean, string> {
    const fd = fdOpen(walPath, 70n, 420n);
    if ((fd < 0n)) {
      return err(("open for truncate failed: " + walPath));
    } else {
      const ok1 = (
        (validEnd === 0n)
          ? ((fdFtruncate(fd, 0n) >= 0n) ? pwriteAll(fd, walHeader(), 0n) : null)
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
  export interface ReplayAcc {
    readonly term: bigint;
    readonly votedFor: bigint | null;
    readonly voters: readonly bigint[];
    readonly log: ReadonlyMap<bigint, WalEntry>;
    readonly lastIdx: bigint;
  }

  /** Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs. */
  // local
  function dropAfterKeys(ks: readonly bigint[], m: ReadonlyMap<bigint, WalEntry>, keep: bigint): ReadonlyMap<bigint, WalEntry> {
    if ((ks === null)) {
      return m;
    } else {
      const k = head(ks);
      return dropAfterKeys(tail(ks), ((k > keep) ? mapDel(m, k) : m), keep);
    }
  }

  /**
   * Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
   * Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
   */
  // local
  function dropAfterDense(m: ReadonlyMap<bigint, WalEntry>, idx: bigint, hi: bigint): ReadonlyMap<bigint, WalEntry> {
    if ((idx > hi)) {
      return m;
    } else {
      const m1 = (m.has(idx) ? mapDel(m, idx) : m);
      if ((idx === hi)) {
        return m1;
      } else {
        return dropAfterDense(m1, al_wrap((idx + 1n)), hi);
      }
    }
  }

  /** Drop entries with index > keep from m in O(min(hi - keep, |m|)) time. */
  // local
  function dropAfter(m: ReadonlyMap<bigint, WalEntry>, keep: bigint, hi: bigint): ReadonlyMap<bigint, WalEntry> {
    if ((hi <= keep)) {
      return m;
    } else if (((keep >= 0n) && (al_wrap((hi - keep)) <= al_len(m)))) {
      return dropAfterDense(m, al_wrap((keep + 1n)), hi);
    } else {
      return dropAfterKeys(mapKeys(m), m, keep);
    }
  }

  /** Insert WalEntry list into log map, tracking max index. */
  // local
  function putEntriesLoop(es: readonly WalEntry[], m: ReadonlyMap<bigint, WalEntry>, hi: bigint): [ReadonlyMap<bigint, WalEntry>, bigint] {
    if ((es === null)) {
      return cons(m, hi);
    } else {
      const e = head(es);
      const idx = walentryIndex(e);
      return putEntriesLoop(tail(es), mapPut(m, idx, e), ((idx > hi) ? idx : hi));
    }
  }

  /** Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload. */
  // local
  function applyWalBody(acc: ReplayAcc, body: string): ReplayAcc | null {
    const n = al_len(body);
    if ((n < 1n)) {
      return null;
    } else {
      const typ = al_at(body, 0n);
      if ((typ === 1n)) {
        const mr = decMetaBody(body, 1n, n);
        if (((mr === null) || (!(al_at(mr, 3n) === n)))) {
          return null;
        } else {
          const nt = al_at(mr, 0n);
          const nv = al_at(mr, 1n);
          const nvs = al_at(mr, 2n);
          const ct = replayaccTerm(acc);
          const cv = replayaccVotedFor(acc);
          if ((nt < ct)) {
            return acc;
          } else if ((nt > ct)) {
            return makeReplayacc(nt, nv, nvs, replayaccLog(acc), replayaccLastIdx(acc));
          } else {
            return makeReplayacc(ct, ((cv === null) ? nv : cv), nvs, replayaccLog(acc), replayaccLastIdx(acc));
          }
        }
      } else if ((typ === 2n)) {
        if ((n < 5n)) {
          return null;
        } else {
          const cnt = decU32(body, 1n);
          const er = ((cnt > 1048576n) ? null : decEntriesLoop(body, 5n, n, cnt, null));
          if (((er === null) || (!(tail(er) === n)))) {
            return null;
          } else {
            const ins = putEntriesLoop(head(er), replayaccLog(acc), replayaccLastIdx(acc));
            return replayaccWithLastIdx(replayaccWithLog(acc, ins[0]), ins[1]);
          }
        }
      } else if ((typ === 3n)) {
        if ((!(n === 9n))) {
          return null;
        } else {
          const keep = decU60(body, 1n);
          if ((keep < 0n)) {
            return null;
          } else {
            const m1 = dropAfter(replayaccLog(acc), keep, replayaccLastIdx(acc));
            return replayaccWithLastIdx(
              replayaccWithLog(acc, m1),
              ((keep < replayaccLastIdx(acc)) ? keep : replayaccLastIdx(acc))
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
  function frameHeaderPlausibleP(data: string, pos: bigint, n: bigint): boolean {
    if ((al_wrap((pos + 9n)) > n)) {
      return null;
    } else {
      const b0 = al_at(data, pos);
      const ty = al_at(data, al_wrap((pos + 8n)));
      if (((b0 > 2n) || (ty < 1n) || (ty > 3n))) {
        return null;
      } else {
        const rlen = decU32(data, pos);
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
                    const vcnt = decU32(data, al_wrap((pos + 26n)));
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
                const cnt = decU32(data, al_wrap((pos + 9n)));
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
  function validWalBodyP(body: string): boolean {
    const n = al_len(body);
    if ((n < 1n)) {
      return null;
    } else {
      const typ = al_at(body, 0n);
      if ((typ === 1n)) {
        const mr = decMetaBody(body, 1n, n);
        return (al_bool((!(mr === null))) && al_bool((al_at(mr, 3n) === n)));
      } else if ((typ === 2n)) {
        if ((n < 5n)) {
          return null;
        } else {
          const cnt = decU32(body, 1n);
          const er = ((cnt > 1048576n) ? null : decEntriesLoop(body, 5n, n, cnt, null));
          return (al_bool((!(er === null))) && al_bool((tail(er) === n)));
        }
      } else if ((typ === 3n)) {
        return (al_bool((n === 9n)) && al_bool((decU60(body, 1n) >= 0n)));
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
  function validFrameChainP(data: string, pos: bigint, n: bigint, prevCrc: bigint, frames: bigint, budget: bigint): [string, bigint] {
    if ((pos === n)) {
      return cons(((frames > 0n) ? sym("found") : sym("miss")), budget);
    } else if ((!(al_truthy(frameHeaderPlausibleP(data, pos, n))))) {
      return cons(sym("miss"), budget);
    } else {
      const rlen = decU32(data, pos);
      if ((budget < rlen)) {
        return cons(sym("budget-exhausted"), 0n);
      } else {
        const bstart = al_wrap((pos + 8n));
        const rend = al_wrap((bstart + rlen));
        const rcrc = decU32(data, al_wrap((pos + 4n)));
        const body = al_sub(data, bstart, rend);
        const budget1 = al_wrap((budget - ((rlen > 0n) ? rlen : 1n)));
        if (((walBodyCrc(prevCrc, al_sub(data, pos, al_wrap((pos + 4n))), body) === rcrc) &&
          al_truthy(validWalBodyP(body)))) {
          return validFrameChainP(data, rend, n, rcrc, al_wrap((frames + 1n)), budget1);
        } else {
          return cons(sym("miss"), budget1);
        }
      }
    }
  }

  /** Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n. */
  // local
  function hasValidFrameAfterLoop(data: string, pos: bigint, n: bigint, prevCrc: bigint, crcBudget: bigint, stepsLeft: bigint): string {
    if ((al_wrap((pos + 9n)) > n)) {
      return sym("none");
    } else if (((stepsLeft <= 0n) || (crcBudget <= 0n))) {
      return sym("budget-exhausted");
    } else if ((!(al_truthy(frameHeaderPlausibleP(data, pos, n))))) {
      return hasValidFrameAfterLoop(data, al_wrap((pos + 1n)), n, prevCrc, crcBudget, al_wrap((stepsLeft - 1n)));
    } else {
      const res = validFrameChainP(data, pos, n, prevCrc, 0n, crcBudget);
      if (al_eq(res[0], sym("found"))) {
        return sym("found");
      } else if (al_eq(res[0], sym("budget-exhausted"))) {
        return sym("budget-exhausted");
      } else {
        return hasValidFrameAfterLoop(data, al_wrap((pos + 1n)), n, prevCrc, res[1], al_wrap((stepsLeft - 1n)));
      }
    }
  }

  /**
   * Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
   * Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
   */
  // local
  function hasValidFrameAfter(data: string, pos: bigint, n: bigint, prevCrc: bigint): string {
    return hasValidFrameAfterLoop(data, pos, n, prevCrc, al_wrap((n + 33554432n)), n);
  }

  /** Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget. */
  // local
  function classifyTailScan(data: string, off: bigint, n: bigint, rcrc: bigint, prevCrc: bigint, acc: ReplayAcc, errMsg: string): Result<[ReplayAcc, bigint, boolean, bigint], string> {
    const scan = hasValidFrameAfter(data, al_wrap((off + 1n)), n, rcrc);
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
  function replayWalLoop(data: string, off: bigint, n: bigint, prevCrc: bigint, acc: ReplayAcc): Result<[ReplayAcc, bigint, boolean, bigint], string> {
    if ((off === n)) {
      return ok([acc, off, null, prevCrc]);
    } else if ((al_wrap((n - off)) < 8n)) {
      return ok([acc, off, true, prevCrc]);
    } else {
      const rlen = decU32(data, off);
      const rcrc = decU32(data, al_wrap((off + 4n)));
      const bodyStart = al_wrap((off + 8n));
      if (((rlen <= 0n) || (rlen > 33554432n) || (al_wrap((bodyStart + rlen)) > n))) {
        return classifyTailScan(data, off, n, rcrc, prevCrc, acc, ("corrupted mid-wal frame length at offset " + al_str(off)));
      } else {
        const recEnd = al_wrap((bodyStart + rlen));
        const body = al_sub(data, bodyStart, recEnd);
        const actual = walBodyCrc(prevCrc, al_sub(data, off, al_wrap((off + 4n))), body);
        if ((!(actual === rcrc))) {
          if ((recEnd === n)) {
            return classifyTailScan(data, off, n, rcrc, prevCrc, acc, ("corrupted wal frame crc at offset " + al_str(off)));
          } else {
            return err(("corrupted wal frame crc at offset " + al_str(off)));
          }
        } else {
          const acc1 = applyWalBody(acc, body);
          if ((acc1 === null)) {
            if ((recEnd === n)) {
              return classifyTailScan(data, off, n, rcrc, prevCrc, acc, ("corrupted wal record body at offset " + al_str(off)));
            } else {
              return err(("corrupted wal record body at offset " + al_str(off)));
            }
          } else {
            return replayWalLoop(data, recEnd, n, rcrc, acc1);
          }
        }
      }
    }
  }

  /** Collect map keys strictly greater than snap-idx. */
  // local
  function postSnapKeys(ks: readonly bigint[], snapIdx: bigint, acc: readonly bigint[]): readonly bigint[] {
    if ((ks === null)) {
      return acc;
    } else {
      const k = head(ks);
      return postSnapKeys(tail(ks), snapIdx, ((k > snapIdx) ? cons(k, acc) : acc));
    }
  }

  /** Reverse-append xs onto tail. */
  // local
  function revAppendI64s(xs: readonly bigint[], tail_2: readonly bigint[]): readonly bigint[] {
    if ((xs === null)) {
      return tail_2;
    } else {
      return revAppendI64s(tail(xs), cons(head(xs), tail_2));
    }
  }

  /** Split list xs into two halves (a . b) for O(n log n) merge sort. */
  // local
  function splitI64s(xs: readonly bigint[], a: readonly bigint[], b: readonly bigint[]): [readonly bigint[], readonly bigint[]] {
    if ((xs === null)) {
      return cons(a, b);
    } else {
      return splitI64s(tail(xs), b, cons(head(xs), a));
    }
  }

  /** Merge two ascending i64 lists tail-recursively. */
  // local
  function mergeI64s(a: readonly bigint[], b: readonly bigint[], acc: readonly bigint[]): readonly bigint[] {
    if ((a === null)) {
      return revAppendI64s(acc, b);
    } else if ((b === null)) {
      return revAppendI64s(acc, a);
    } else if ((head(a) <= head(b))) {
      return mergeI64s(tail(a), b, cons(head(a), acc));
    } else {
      return mergeI64s(a, tail(b), cons(head(b), acc));
    }
  }

  /** Sort an i64 list in ascending order in O(n log n). */
  // local
  function sortI64s(xs: readonly bigint[]): readonly bigint[] {
    if (((xs === null) || (tail(xs) === null))) {
      return xs;
    } else {
      const sp = splitI64s(xs, null, null);
      return mergeI64s(sortI64s(sp[0]), sortI64s(sp[1]), null);
    }
  }

  /** Gather WalEntry records for sorted ascending indices ks. */
  // local
  function collectByKeys(m: ReadonlyMap<bigint, WalEntry>, ks: readonly bigint[], acc: readonly WalEntry[]): readonly WalEntry[] {
    if ((ks === null)) {
      return reverse(acc);
    } else {
      return collectByKeys(m, tail(ks), cons((m.get(head(ks)) ?? null), acc));
    }
  }

  /**
   * Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
   * Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
   */
  // local
  function collectPostSnapDense(m: ReadonlyMap<bigint, WalEntry>, idx: bigint, hi: bigint, acc: readonly WalEntry[]): readonly WalEntry[] {
    if ((idx > hi)) {
      return reverse(acc);
    } else {
      const acc1 = (m.has(idx) ? cons((m.get(idx) ?? null), acc) : acc);
      if ((idx === hi)) {
        return reverse(acc1);
      } else {
        return collectPostSnapDense(m, al_wrap((idx + 1n)), hi, acc1);
      }
    }
  }

  /** Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback. */
  // local
  function collectPostSnap(m: ReadonlyMap<bigint, WalEntry>, snapIdx: bigint, hi: bigint): readonly WalEntry[] {
    if (((hi <= snapIdx) || (al_len(m) === 0n))) {
      return null;
    } else if (((snapIdx >= 0n) && (al_wrap((hi - snapIdx)) <= al_wrap((2n * al_len(m)))))) {
      return collectPostSnapDense(m, al_wrap((snapIdx + 1n)), hi, null);
    } else {
      return collectByKeys(m, sortI64s(postSnapKeys(mapKeys(m), snapIdx, null)), null);
    }
  }

  /** Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err. */
  // local
  function decodeSnapFile(blob: string): Result<[bigint, bigint, readonly bigint[], ReadonlyMap<string, string>], string> {
    const n = al_len(blob);
    if (((n < 28n) || (!(al_equal(al_sub(blob, 0n, 4n), "RSN1"))) || (!al_truthy(verifyCrc(blob))))) {
      return err("corrupted snap.bin header or crc");
    } else {
      const end = al_wrap((n - 4n));
      const sidx = decU60(blob, 4n);
      const stm = decU60(blob, 12n);
      const vr = decVoters(blob, 20n, end);
      if (((sidx < 0n) || (stm < 0n) || (vr === null) || (al_wrap((tail(vr) + 4n)) > end))) {
        return err("corrupted snap.bin voters");
      } else {
        const kcnt = decU32(blob, tail(vr));
        const kvr = decKvLoop(blob, al_wrap((tail(vr) + 4n)), end, kcnt, new Map());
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
  function decodeMetaFile(blob: string): Result<[bigint, bigint | null, readonly bigint[], readonly bigint[]], string> {
    const n = al_len(blob);
    if (((n < 29n) || (!(al_equal(al_sub(blob, 0n, 4n), "RMT1"))) || (!al_truthy(verifyCrc(blob))))) {
      return err("corrupted meta.bin header or crc");
    } else {
      const ver = decU32(blob, 4n);
      const end = al_wrap((n - 4n));
      if ((ver === 1n)) {
        const mr = decMetaBody(blob, 8n, end);
        if (((mr === null) || (!(al_at(mr, 3n) === end)))) {
          return err("corrupted meta.bin body");
        } else {
          return ok([al_at(mr, 0n), al_at(mr, 1n), al_at(mr, 2n), null]);
        }
      } else if ((ver === 2n)) {
        const mr = decMetaBody(blob, 8n, end);
        if ((mr === null)) {
          return err("corrupted meta.bin body");
        } else {
          const br = decVoters(blob, al_at(mr, 3n), end);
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
  /** @caps (!fs !try) */
  function recoverDirWithCrc(dir: string, defaultVoters: readonly bigint[]): Result<[RaftRecovered, bigint], string> {
    const sr = readOptionalFile((dir + "/snap.bin"));
    const __xar_m = sr;
    if (false) {
      return err(e);
    }
    if (false) {
      const snapRes = ((sblob === null) ? ok([0n, 0n, defaultVoters, new Map()]) : decodeSnapFile(sblob));
      const __xar_m_2 = snapRes;
      if (false) {
        return err(e);
      }
      if (false) {
        const mr = readOptionalFile((dir + "/meta.bin"));
        const __xar_m_3 = mr;
        if (false) {
          return err(e);
        }
        if (false) {
          const metaRes = ((mblob === null) ? ok([0n, null, al_at(sp0, 2n), al_at(sp0, 2n)]) : decodeMetaFile(mblob));
          const __xar_m_4 = metaRes;
          if (false) {
            return err(e);
          }
          if (false) {
            const baseVs = (((sblob === null) && (!(al_at(mp, 3n) === null))) ? al_at(mp, 3n) : al_at(sp0, 2n));
            const sp = [al_at(sp0, 0n), al_at(sp0, 1n), baseVs, al_at(sp0, 3n)];
            return recoverWalStage(dir, sp, [al_at(mp, 0n), al_at(mp, 1n), al_at(mp, 2n)]);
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
  /** @caps (!fs !try) */
  export function raftStoreRecoverDir(dir: string, defaultVoters: readonly bigint[]): Result<RaftRecovered, string> {
    const __xar_m = recoverDirWithCrc(dir, defaultVoters);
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
  /** @caps (!fs !try) */
  function recoverWalStage(dir: string, sp: [bigint, bigint, readonly bigint[], ReadonlyMap<string, string>], mp: [bigint, bigint | null, readonly bigint[]]): Result<[RaftRecovered, bigint], string> {
    const walPath = (dir + "/wal.bin");
    const wr = readOptionalFile(walPath);
    const acc0 = makeReplayacc(al_at(mp, 0n), al_at(mp, 1n), al_at(mp, 2n), new Map(), al_at(sp, 0n));
    const icrc = walInitCrc();
    const __xar_m = wr;
    if (false) {
      return err(e);
    }
    if (false) {
      if (((wblob === null) || (al_len(wblob) === 0n))) {
        return ok(
          cons(
            makeRaftrecovered(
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
        const __xar_m_2 = truncateWalFile(walPath, 0n);
        if (false) {
          return err(e);
        }
        if (false) {
          return ok(
            cons(
              makeRaftrecovered(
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
      } else if (((!(al_equal(al_sub(wblob, 0n, 4n), "RWL2"))) || (!(decU32(wblob, 4n) === 2n)))) {
        return err("corrupted wal.bin magic header");
      } else {
        const __xar_m_2 = replayWalLoop(wblob, 8n, al_len(wblob), icrc, acc0);
        if (false) {
          return err(e);
        }
        if (false) {
          const acc1 = al_at(res, 0n);
          const validEnd = al_at(res, 1n);
          const truncP = al_at(res, 2n);
          const lastCrc = al_at(res, 3n);
          const trOk = (al_truthy(truncP) ? truncateWalFile(walPath, validEnd) : ok(true));
          const __xar_m_3 = trOk;
          if (false) {
            return err(e);
          }
          if (false) {
            const es = collectPostSnap(replayaccLog(acc1), al_at(sp, 0n), replayaccLastIdx(acc1));
            return ok(
              cons(
                makeRaftrecovered(
                  replayaccTerm(acc1),
                  replayaccVotedFor(acc1),
                  replayaccVoters(acc1),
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
  export interface StoreHandles {
    readonly fds: ReadonlyMap<bigint, bigint>;
    readonly crcs: ReadonlyMap<bigint, bigint>;
  }

  /** Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file. */
  // local
  /** @caps !fs */
  function openWalAppend(dir: string): bigint {
    const wpath = (dir + "/wal.bin");
    const fd = fdOpen(wpath, 102n, 420n);
    if ((fd < 0n)) {
      return -1n;
    } else {
      const sz = fdSize(fd);
      if ((sz === 0n)) {
        if ((al_truthy(appendSync(fd, walHeader())) && (fdFsyncDir(dir) >= 0n))) {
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
  /** @caps !fs */
  function closeNodeHandle(h: StoreHandles, nodeId: bigint): StoreHandles {
    const fds = storehandlesFds(h);
    const crcs = storehandlesCrcs(h);
    if (fds.has(nodeId)) {
      const fd = (fds.get(nodeId) ?? null);
      if ((fd >= 0n)) {
        fdClose(fd);
      } else {
        0n;
      }
      return makeStorehandles(mapDel(fds, nodeId), (crcs.has(nodeId) ? mapDel(crcs, nodeId) : crcs));
    } else {
      return makeStorehandles(fds, (crcs.has(nodeId) ? mapDel(crcs, nodeId) : crcs));
    }
  }

  /** Close all open WAL fds on shutdown. */
  // local
  /** @caps !fs */
  function closeAllFds(fds: ReadonlyMap<bigint, bigint>, ks: readonly bigint[]): boolean {
    if ((ks === null)) {
      return true;
    } else {
      const fd = (fds.get(head(ks)) ?? null);
      if ((fd >= 0n)) {
        fdClose(fd);
      } else {
        0n;
      }
      return closeAllFds(fds, tail(ks));
    }
  }

  /** Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd. */
  // local
  /** @caps (!fs !actors !try) */
  function handleInitNode(dataDir: string, h: StoreHandles, nodeId: bigint, defaultVoters: readonly bigint[], replyTo: Pid<RaftStoreReply>): StoreHandles {
    ensureDir(dataDir);
    const ndir = raftStoreNodeDir(dataDir, nodeId);
    const _ = ensureDir(ndir);
    const h0 = closeNodeHandle(h, nodeId);
    const __xar_m = recoverDirWithCrc(ndir, defaultVoters);
    if (false) {
      send(replyTo, StoreRecRes(err(e)));
      return h0;
    }
    if (false) {
      const rec = head(pr);
      const lastCrc = tail(pr);
      const mpath = (ndir + "/meta.bin");
      const mexist = readOptionalFile(mpath);
      const initMetaRes = (() => {
        const __xar_m_2 = mexist;
        if (false) {
          return err(e);
        }
        if (false) {
          return writeAtomic(ndir, mpath, encodeMetaFile(raftrecoveredTerm(rec), raftrecoveredVotedFor(rec), raftrecoveredVoters(rec), raftrecoveredSnapVoters(rec)));
        }
        if (false) {
          return ok(true);
        }
        return null;
      })();
      const __xar_m_2 = initMetaRes;
      if (false) {
        send(replyTo, StoreRecRes(err(e)));
        return h0;
      }
      if (false) {
        const fd = openWalAppend(ndir);
        if ((fd < 0n)) {
          send(replyTo, StoreRecRes(err(("failed to open wal.bin in " + ndir))));
          return h0;
        } else {
          send(replyTo, StoreRecRes(ok(rec)));
          return makeStorehandles(
            mapPut(storehandlesFds(h0), nodeId, fd),
            mapPut(storehandlesCrcs(h0), nodeId, lastCrc)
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
  /** @caps (!fs !actors !try) */
  function handleSaveSnap(dataDir: string, h: StoreHandles, nodeId: bigint, term: bigint, votedFor: bigint | null, voters: readonly bigint[], sidx: bigint, sterm: bigint, svoters: readonly bigint[], skv: ReadonlyMap<string, string>, rem: readonly WalEntry[], replyTo: Pid<RaftStoreReply>): StoreHandles {
    const ndir = raftStoreNodeDir(dataDir, nodeId);
    const sbytes = encodeSnapFile(sidx, sterm, svoters, skv);
    const __xar_m = writeAtomic(ndir, (ndir + "/snap.bin"), sbytes);
    if (false) {
      send(replyTo, StoreAck(null, e));
      return h;
    }
    if (false) {
      const mbytes = encodeMetaFile(term, votedFor, voters, svoters);
      const __xar_m_2 = writeAtomic(ndir, (ndir + "/meta.bin"), mbytes);
      if (false) {
        send(replyTo, StoreAck(null, e));
        return h;
      }
      if (false) {
        const mfr = encodeWalMeta(walInitCrc(), term, votedFor, voters);
        const afr = ((rem === null) ? cons("", mfr[1]) : encodeWalAppend(mfr[1], rem));
        const wbytes = (walHeader() + mfr[0] + afr[0]);
        const finalCrc = afr[1];
        const __xar_m_3 = writeAtomic(ndir, (ndir + "/wal.bin"), wbytes);
        if (false) {
          send(replyTo, StoreAck(null, e));
          return h;
        }
        if (false) {
          const newFd = openWalAppend(ndir);
          if ((newFd < 0n)) {
            const h0 = closeNodeHandle(h, nodeId);
            send(replyTo, StoreAck(null, "reopen wal failed"));
            return h0;
          } else {
            const h0 = closeNodeHandle(h, nodeId);
            send(replyTo, StoreAck(true, ""));
            return makeStorehandles(
              mapPut(storehandlesFds(h0), nodeId, newFd),
              mapPut(storehandlesCrcs(h0), nodeId, finalCrc)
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
  /** @caps !fs */
  function appendChainedFrame(h: StoreHandles, nid: bigint, fr: [string, bigint]): [boolean, StoreHandles] {
    const fds = storehandlesFds(h);
    const fd = al_map_get_or(fds, nid, -1n);
    const ok = ((fd >= 0n) ? appendSync(fd, fr[0]) : null);
    if (al_truthy(ok)) {
      return cons(true, makeStorehandles(fds, mapPut(storehandlesCrcs(h), nid, fr[1])));
    } else {
      return cons(null, h);
    }
  }

  /** Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster. */
  // local
  /** @caps (!fs !actors !try) */
  function storeActorLoop(dataDir: string, h: StoreHandles): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreInitNode")) {
      const nid = __xar_msg.nodeId;
      const dflt = __xar_msg.defaultVoters;
      const replyTo = __xar_msg.replyTo;
      return storeActorLoop(dataDir, handleInitNode(dataDir, h, nid, dflt, replyTo));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreSaveMeta")) {
      const nid = __xar_msg.nodeId;
      const term = __xar_msg.term;
      const vf = __xar_msg.votedFor;
      const voters = __xar_msg.voters;
      const baseVoters = __xar_msg.baseVoters;
      const replyTo = __xar_msg.replyTo;
      const ndir = raftStoreNodeDir(dataDir, nid);
      const prev = al_map_get_or(storehandlesCrcs(h), nid, walInitCrc());
      const res1 = appendChainedFrame(h, nid, encodeWalMeta(prev, term, vf, voters));
      const ok1 = res1[0];
      const h1 = res1[1];
      const ok2 = (
        al_truthy(ok1)
          ? (() => {
            const __xar_m = writeAtomic(ndir, (ndir + "/meta.bin"), encodeMetaFile(term, vf, voters, baseVoters));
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
      send(replyTo, StoreAck(ok2, (al_truthy(ok2) ? "" : "save-meta failed")));
      return storeActorLoop(dataDir, h1);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreAppend")) {
      const nid = __xar_msg.nodeId;
      const entries = __xar_msg.entries;
      const replyTo = __xar_msg.replyTo;
      if ((entries === null)) {
        send(replyTo, StoreAck(true, ""));
        return storeActorLoop(dataDir, h);
      } else {
        const prev = al_map_get_or(storehandlesCrcs(h), nid, walInitCrc());
        const res = appendChainedFrame(h, nid, encodeWalAppend(prev, entries));
        const ok = res[0];
        send(replyTo, StoreAck(ok, (al_truthy(ok) ? "" : "wal-append failed")));
        return storeActorLoop(dataDir, res[1]);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreTruncate")) {
      const nid = __xar_msg.nodeId;
      const keepIdx = __xar_msg.keepIndex;
      const replyTo = __xar_msg.replyTo;
      const prev = al_map_get_or(storehandlesCrcs(h), nid, walInitCrc());
      const res = appendChainedFrame(h, nid, encodeWalTruncate(prev, keepIdx));
      const ok = res[0];
      send(replyTo, StoreAck(ok, (al_truthy(ok) ? "" : "wal-truncate failed")));
      return storeActorLoop(dataDir, res[1]);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreSaveSnap")) {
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
      return storeActorLoop(dataDir, handleSaveSnap(dataDir, h, nid, term, vf, voters, sidx, sterm, svoters, skv, rem, replyTo));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreCloseNode")) {
      const nid = __xar_msg.nodeId;
      const replyTo = __xar_msg.replyTo;
      const h1 = closeNodeHandle(h, nid);
      send(replyTo, StoreAck(true, ""));
      return storeActorLoop(dataDir, h1);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreShutdown")) {
      const replyTo = __xar_msg.replyTo;
      closeAllFds(storehandlesFds(h), mapKeys(storehandlesFds(h)));
      send(replyTo, StoreAck(true, ""));
      return sym("stopped");
    }
    return null;
  }

  /** Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use. */
  // local
  /** @caps (!fs !actors !try) */
  function dispatchToNode(dataDir: string, workers: ReadonlyMap<bigint, Pid<RaftStoreMsg>>, nid: bigint, msg: RaftStoreMsg): ReadonlyMap<bigint, Pid<RaftStoreMsg>> {
    if (workers.has(nid)) {
      send((workers.get(nid) ?? null), msg);
      return workers;
    } else {
      const w = spawn(storeActorLoop, [dataDir, makeStorehandles(new Map(), new Map())]);
      send(w, msg);
      return mapPut(workers, nid, w);
    }
  }

  /** Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs. */
  // local
  /** @caps !actors */
  function sendShutdownAll(workers: ReadonlyMap<bigint, Pid<RaftStoreMsg>>, keys: readonly bigint[], pend: ReadonlyMap<Pid<RaftStoreMsg>, boolean>): ReadonlyMap<Pid<RaftStoreMsg>, boolean> {
    if ((keys === null)) {
      return pend;
    } else {
      const w = (workers.get(head(keys)) ?? null);
      monitor(w);
      send(w, StoreShutdown(self()));
      return sendShutdownAll(workers, tail(keys), mapPut(pend, w, true));
    }
  }

  /**
   * Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
   * workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
   * per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
   */
  // local
  /** @caps !actors */
  function awaitShutdownAll(pend: ReadonlyMap<Pid<RaftStoreMsg>, boolean>, total: bigint, acks: bigint, ok: boolean): boolean {
    if ((al_len(pend) === 0n)) {
      return (al_truthy(ok) ? al_bool((acks === total)) : null);
    } else {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "StoreAck")) {
          const b = __xar_m.ok;
          return awaitShutdownAll(pend, total, al_wrap((acks + 1n)), (al_truthy(ok) ? b : null));
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (pend.has(p)) {
            return awaitShutdownAll(mapDel(pend, p), total, acks, ok);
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
  /** @caps (!fs !actors !try) */
  function storeDispatchLoop(dataDir: string, workers: ReadonlyMap<bigint, Pid<RaftStoreMsg>>): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreInitNode")) {
      const nid = __xar_msg.nodeId;
      const dflt = __xar_msg.defaultVoters;
      const replyTo = __xar_msg.replyTo;
      return storeDispatchLoop(dataDir, dispatchToNode(dataDir, workers, nid, StoreInitNode(nid, dflt, replyTo)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreSaveMeta")) {
      const nid = __xar_msg.nodeId;
      const term = __xar_msg.term;
      const vf = __xar_msg.votedFor;
      const voters = __xar_msg.voters;
      const baseVoters = __xar_msg.baseVoters;
      const replyTo = __xar_msg.replyTo;
      return storeDispatchLoop(dataDir, dispatchToNode(dataDir, workers, nid, StoreSaveMeta(nid, term, vf, voters, baseVoters, replyTo)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreAppend")) {
      const nid = __xar_msg.nodeId;
      const entries = __xar_msg.entries;
      const replyTo = __xar_msg.replyTo;
      return storeDispatchLoop(dataDir, dispatchToNode(dataDir, workers, nid, StoreAppend(nid, entries, replyTo)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreTruncate")) {
      const nid = __xar_msg.nodeId;
      const keepIdx = __xar_msg.keepIndex;
      const replyTo = __xar_msg.replyTo;
      return storeDispatchLoop(dataDir, dispatchToNode(dataDir, workers, nid, StoreTruncate(nid, keepIdx, replyTo)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreSaveSnap")) {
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
      return storeDispatchLoop(dataDir, dispatchToNode(dataDir, workers, nid, StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, replyTo)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreCloseNode")) {
      const nid = __xar_msg.nodeId;
      const replyTo = __xar_msg.replyTo;
      if (workers.has(nid)) {
        send((workers.get(nid) ?? null), StoreCloseNode(nid, replyTo));
        return storeDispatchLoop(dataDir, workers);
      } else {
        send(replyTo, StoreAck(true, ""));
        return storeDispatchLoop(dataDir, workers);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "StoreShutdown")) {
      const replyTo = __xar_msg.replyTo;
      spawn(
        (() => {
          const pend = sendShutdownAll(workers, mapKeys(workers), new Map());
          const ok = awaitShutdownAll(pend, al_len(pend), 0n, true);
          send(replyTo, StoreAck(ok, (al_truthy(ok) ? "" : "store worker shutdown failed")));
          return sym("stopped");
        }),
        null
      );
      return sym("stopped");
    }
    return null;
  }

  /** Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size. */
  export function mapCopyRange<V>(src: ReadonlyMap<bigint, V>, from: bigint, to_2: bigint, acc: ReadonlyMap<bigint, V>): ReadonlyMap<bigint, V> {
    if ((from > to_2)) {
      return acc;
    } else if (((from < 0n) || (to_2 < 0n) || (al_wrap((to_2 - from)) > al_len(src)))) {
      return al_map_fold(((a: ReadonlyMap<bigint, V>, k: bigint, val: V): ReadonlyMap<bigint, V> => {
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
        return mapCopyRange(src, al_wrap((from + 1n)), to_2, acc1);
      }
    }
  }

  /** Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size. */
  export function mapDropRange<V>(m: ReadonlyMap<bigint, V>, from: bigint, to_2: bigint): ReadonlyMap<bigint, V> {
    if ((from > to_2)) {
      return m;
    } else if (((from < 0n) || (to_2 < 0n) || (al_wrap((to_2 - from)) > al_len(m)))) {
      return al_map_fold(((a: ReadonlyMap<bigint, V>, k: bigint, val: V): ReadonlyMap<bigint, V> => {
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
        return mapDropRange(m1, al_wrap((from + 1n)), to_2);
      }
    }
  }

  /** Spawn the per-cluster durable storage actor rooted at data-dir. */
  /** @caps (!fs !actors !try) */
  export function raftStoreActorStart(dataDir: string): Pid<RaftStoreMsg> {
    ensureDir(dataDir);
    return spawn(storeDispatchLoop, [dataDir, new Map()]);
  }

}

