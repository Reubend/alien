// [Alien pure view (ts) | 125 fns, 22 structs | 74 effectful]
// effects: spawn=4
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as net from "./acr_net";

import * as h2 from "./acr_h2";

import * as hp from "./acr_h2_hpack";

import * as h2c from "./acr_h2_conn";

import * as tls from "./acr_tls";

import * as pb from "./acr_proto";

import * as sup from "./acr_supervisor";

import * as result from "./result";

import * as gc from "./acr_grpc_codec";

import * as gt from "./acr_grpc_tls";

export namespace acr_grpc_stream {
  // export: grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcfeedres, grpcfeedres-buf, grpcfeedres-msgs, grpcfeedres-err, grpcinput, grpc-input-empty, grpc-input-pending-p, grpc-feed-frames, grpc-msgs-bytes, msgqueue, make-msgqueue, msgqueue-front, msgqueue-back, msgqueue-count, msgqueue-bytes, mq-empty, mq-empty-p, mq-push-one, mq-push-list, mq-pop, mq-peek, mq-to-list, mq-pressure-bytes, mq-max-queued-msgs, grpc-max-conn-buf, grpc-in-buffered, grpc-buf-sub, grpc-tls-link, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-status-name-impl, grpc-code-impl, gs-decode-frame-impl, gs-write-loop-impl, tls-opts-ok-impl, gs-hs-ms-impl, gsreadframe, gsrfok, gsrferr, gsrfeof, gs-read-frame-step, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcclient, make-grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpc-connect-impl, grpc-connect-tls-impl, grpc-call-raw-impl, grpc-call-stream-impl, grpc-call-impl, grpc-rekey-impl, grpc-close-impl, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, gsmgrmsg, gsmgraccept, gsmgracceptordone, gsmgrstop, gspoolmsg, gshsdone, gsacceptack, gsacceptacked, gsmgrreply, gsmgrstopped, gs-tcp-accept-loop, gs-tls-accept-loop

  /**
   * An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
   * and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
   */
  export interface GrpcTlsLink {
    readonly transport: h2.H2transport;
    readonly ctl: Pid<gt.Grpctlsctl>;
    readonly cipher: bigint;
    readonly alpn: string;
    readonly peerCert: string;
  }

  /**
   * Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
   * initial response headers, and trailers.
   */
  export interface GrpcResponse {
    readonly status: bigint;
    readonly message: string;
    readonly payload: string;
    readonly headers: ReadonlyMap<string, string>;
    readonly trailers: ReadonlyMap<string, string>;
  }

  /** A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2. */
  export interface GrpcClient {
    readonly h2: h2.H2client;
    readonly transport: h2.H2transport;
    readonly ctl: Pid<gt.Grpctlsctl> | null;
    readonly authority: string;
    readonly cipher: bigint;
    readonly alpn: string;
    readonly peerCert: string;
  }

  /** Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16. */
  export function grpcStatusNameImpl(code: bigint): string {
    const names = [
      "OK",
      "CANCELLED",
      "UNKNOWN",
      "INVALID_ARGUMENT",
      "DEADLINE_EXCEEDED",
      "NOT_FOUND",
      "ALREADY_EXISTS",
      "PERMISSION_DENIED",
      "RESOURCE_EXHAUSTED",
      "FAILED_PRECONDITION",
      "ABORTED",
      "OUT_OF_RANGE",
      "UNIMPLEMENTED",
      "INTERNAL",
      "UNAVAILABLE",
      "DATA_LOSS",
      "UNAUTHENTICATED"
    ];
    if (((code >= 0n) && (code <= 16n))) {
      return nth(code, names);
    } else {
      return ("CODE_" + al_str(code));
    }
  }

  /** Position of name in names from i, or -1. */
  // local
  function codeIndex(names: readonly string[], name: string, i: bigint): bigint {
    if ((names === null)) {
      return -1n;
    } else if (al_eq(head(names), name)) {
      return i;
    } else {
      return codeIndex(tail(names), name, al_wrap((i + 1n)));
    }
  }

  /** Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown. */
  export function grpcCodeImpl(name: string): bigint {
    return codeIndex([
      sym("ok"),
      sym("cancelled"),
      sym("unknown"),
      sym("invalid-argument"),
      sym("deadline-exceeded"),
      sym("not-found"),
      sym("already-exists"),
      sym("permission-denied"),
      sym("resource-exhausted"),
      sym("failed-precondition"),
      sym("aborted"),
      sym("out-of-range"),
      sym("unimplemented"),
      sym("internal"),
      sym("unavailable"),
      sym("data-loss"),
      sym("unauthenticated")
    ], name, 0n);
  }

  /** Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation. */
  export function gsDecodeFrameImpl(buf: string): h2.H2framedecoderes {
    if (((al_len(buf) >= 13n) &&
      (al_at(buf, 0n) === 0n) &&
      (gc.rdU16(buf, 1n) === 4n) &&
      (al_at(buf, 3n) === 8n) &&
      ((gc.rdU32(buf, 9n) & 2147483647n) === 0n))) {
      return h2.h2frameok(
        h2.makeH2frame(8n, al_at(buf, 4n), (gc.rdU32(buf, 5n) & 2147483647n), al_sub(buf, 9n, 13n)),
        al_sub(buf, 13n, al_len(buf))
      );
    } else {
      return h2.acrH2DecodeFrame(buf, 16384n);
    }
  }

  /** Result of one O(N) cursor-based HTTP/2 frame read on a gRPC transport (zero per-read or per-frame O(N^2) copy). */
  export type GsReadFrame = { tag: "GsRfOk"; frame: h2.H2frame; buf: string; off: bigint } | { tag: "GsRfErr"; code: bigint; detail: string } | { tag: "GsRfEof" };
  export function GsRfOk(frame: h2.H2frame, buf: string, off: bigint): GsReadFrame { return { tag: "GsRfOk", frame, buf, off }; }
  export function GsRfErr(code: bigint, detail: string): GsReadFrame { return { tag: "GsRfErr", code, detail }; }
  export function GsRfEof(): GsReadFrame { return { tag: "GsRfEof" }; }

  /** Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF. */
  // local
  /** @caps (!io !actors !try) */
  function gsGatherAtLeast(tr: h2.H2transport, chunks: readonly string[], got: bigint, need: bigint): string | null {
    if ((got >= need)) {
      if ((tail(chunks) === null)) {
        return head(chunks);
      } else {
        return bytesConcat(reverse(chunks));
      }
    } else {
      const chunk = gt.trRead(tr, 65536n);
      if (((chunk === null) || (al_len(chunk) === 0n))) {
        return null;
      } else {
        return gsGatherAtLeast(tr, cons(chunk, chunks), al_wrap((got + al_len(chunk))), need);
      }
    }
  }

  /**
   * Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
   * compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
   */
  /** @caps (!io !actors !try) */
  export function gsReadFrameStep(tr: h2.H2transport, buf: string, off: bigint): GsReadFrame {
    const blen = al_len(buf);
    const avail = al_wrap((blen - off));
    if ((avail < 9n)) {
      const nb = gsGatherAtLeast(tr, ((avail === 0n) ? null : [((off === 0n) ? buf : al_sub(buf, off, blen))]), avail, 9n);
      if ((nb === null)) {
        return GsRfEof();
      } else {
        return gsReadFrameStep(tr, nb, 0n);
      }
    } else {
      const plen = hp.readU24Be(buf, off);
      const ftype = al_at(buf, al_wrap((off + 3n)));
      const flags = al_at(buf, al_wrap((off + 4n)));
      const sid = hp.readU31Be(buf, al_wrap((off + 5n)));
      if ((plen > 16384n)) {
        return GsRfErr(6n, "frame length exceeds SETTINGS_MAX_FRAME_SIZE");
      } else {
        const need = al_wrap((9n + plen));
        if ((avail < need)) {
          const nb = gsGatherAtLeast(tr, [((off === 0n) ? buf : al_sub(buf, off, blen))], avail, need);
          if ((nb === null)) {
            return GsRfEof();
          } else {
            return gsReadFrameStep(tr, nb, 0n);
          }
        } else {
          const pstart = al_wrap((off + 9n));
          const next = al_wrap((off + need));
          const payload = ((plen === 0n) ? "" : al_sub(buf, pstart, next));
          const nbuf = ((next === blen) ? "" : buf);
          const noff = ((next === blen) ? 0n : next);
          const frame = h2.makeH2frame(ftype, flags, sid, payload);
          if (((ftype === 8n) && (plen === 4n) && (hp.readU31Be(payload, 0n) === 0n))) {
            return GsRfOk(frame, nbuf, noff);
          } else {
            const __xar_t18_tmp807 = hp.validateH2Frame(frame);
            if ((__xar_t18_tmp807 === null)) {
              return GsRfOk(frame, nbuf, noff);
            } else {
              const verr = __xar_t18_tmp807;
              return GsRfErr(head(verr), tail(verr));
            }
          }
        }
      }
    }
  }

  /** Write data from off in 256 KiB chunks, each under its own ms budget. */
  /** @caps (!io !actors !try) */
  export function gsWriteLoopImpl(tr: h2.H2transport, data: string, off: bigint, ms: bigint): boolean {
    if ((off >= al_len(data))) {
      return true;
    } else {
      const end = gc.imin(al_len(data), al_wrap((off + 262144n)));
      return (
        al_truthy(gt.trWriteAll(tr, al_sub(data, off, end), ms))
          ? gsWriteLoopImpl(tr, data, end, ms)
          : null
      );
    }
  }

  /** True for a TLS option value naming a supported key kind and cipher preference. */
  export function tlsOptsOkImpl(key: string, certDer: string, topts: ReadonlyMap<string, string>): boolean {
    const kk = al_map_get_or(topts, sym("key-kind"), "ed25519");
    const cp = al_map_get_or(topts, sym("cipher-pref"), "");
    return (
      al_bool((al_len(key) === 32n)) &&
      (
        al_bool((al_len(certDer) > 0n)) &&
        (
          (al_equal(kk, "ed25519") || al_equal(kk, "p256")) &&
          (al_equal(cp, "") || (al_equal(cp, "aes128gcm") || al_equal(cp, "chacha20")))
        )
      )
    );
  }

  /** Handshake budget from 'timeout-ms option (1..9 digits) or dflt; -1 if malformed. */
  export function gsHsMsImpl(topts: ReadonlyMap<string, string>, dflt: bigint): bigint {
    const s = al_map_get_or(topts, sym("timeout-ms"), "");
    if ((!topts.has(sym("timeout-ms")))) {
      return dflt;
    } else if (((al_len(s) === 0n) || (al_len(s) > 9n))) {
      return -1n;
    } else {
      return gc.parseDigits(s, 0n, al_len(s), 0n);
    }
  }

  /**
   * Outcome of a streaming or client-streaming call: status code, decoded grpc-message,
   * received messages in order, initial response headers, and trailers.
   */
  export interface GrpcStreamResponse {
    readonly status: bigint;
    readonly message: string;
    readonly messages: readonly string[];
    readonly headers: ReadonlyMap<string, string>;
    readonly trailers: ReadonlyMap<string, string>;
  }

  /** One item received incrementally from a server or client gRPC stream. */
  export type GrpcRecvItem = { tag: "GrpcRecvMsg"; payload: string } | { tag: "GrpcRecvEof" } | { tag: "GrpcRecvErr"; code: bigint; detail: string };
  export function GrpcRecvMsg(payload: string): GrpcRecvItem { return { tag: "GrpcRecvMsg", payload }; }
  export function GrpcRecvEof(): GrpcRecvItem { return { tag: "GrpcRecvEof" }; }
  export function GrpcRecvErr(code: bigint, detail: string): GrpcRecvItem { return { tag: "GrpcRecvErr", code, detail }; }

  /** Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches. */
  export interface GrpcInput {
    readonly prefix: string;
    readonly size: bigint;
    readonly buffered: bigint;
    readonly blocks: readonly string[];
    readonly tail: readonly string[];
    readonly tailBytes: bigint;
  }

  /** Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder. */
  export interface GrpcFeedRes {
    readonly buf: GrpcInput;
    readonly msgs: readonly string[];
    readonly err: [bigint, string] | null;
  }

  /** Sum of byte lengths across a list of decoded messages. */
  export function grpcMsgsBytes(msgs: readonly string[], acc: bigint): bigint {
    if ((msgs === null)) {
      return acc;
    } else {
      return grpcMsgsBytes(tail(msgs), al_wrap((acc + al_len(head(msgs)))));
    }
  }

  /** O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes. */
  export interface MsgQueue {
    readonly front: readonly string[];
    readonly back: readonly string[];
    readonly count: bigint;
    readonly bytes: bigint;
  }

  /** Construct an empty MsgQueue. */
  export function mqEmpty(): MsgQueue {
    return makeMsgqueue(null, null, 0n, 0n);
  }

  /** True when MsgQueue q holds no messages. */
  export function mqEmptyP(q: MsgQueue): boolean {
    return al_bool((msgqueueCount(q) === 0n));
  }

  /** Push one message onto the back of q in O(1). */
  export function mqPushOne(q: MsgQueue, m: string): MsgQueue {
    return makeMsgqueue(
      msgqueueFront(q),
      cons(m, msgqueueBack(q)),
      al_wrap((msgqueueCount(q) + 1n)),
      al_wrap((msgqueueBytes(q) + al_len(m)))
    );
  }

  /** Push a list of newly decoded messages (in chronological order) onto q in O(k). */
  export function mqPushList(q: MsgQueue, ms: readonly string[]): MsgQueue {
    if ((ms === null)) {
      return q;
    } else {
      return mqPushList(mqPushOne(q, head(ms)), tail(ms));
    }
  }

  /** Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q). */
  export function mqPop(q: MsgQueue): [string | null, MsgQueue] {
    const fr = msgqueueFront(q);
    const bk = msgqueueBack(q);
    if ((!(fr === null))) {
      const m = head(fr);
      return cons(
        m,
        makeMsgqueue(
          tail(fr),
          bk,
          al_wrap((msgqueueCount(q) - 1n)),
          al_wrap((msgqueueBytes(q) - al_len(m)))
        )
      );
    } else if ((!(bk === null))) {
      const rev = reverse(bk);
      const m = head(rev);
      return cons(
        m,
        makeMsgqueue(
          tail(rev),
          null,
          al_wrap((msgqueueCount(q) - 1n)),
          al_wrap((msgqueueBytes(q) - al_len(m)))
        )
      );
    } else {
      return cons(null, q);
    }
  }

  /** Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q). */
  export function mqPeek(q: MsgQueue): [string | null, MsgQueue] {
    const fr = msgqueueFront(q);
    const bk = msgqueueBack(q);
    if ((!(fr === null))) {
      return cons(head(fr), q);
    } else if ((!(bk === null))) {
      const rev = reverse(bk);
      return cons(head(rev), makeMsgqueue(rev, null, msgqueueCount(q), msgqueueBytes(q)));
    } else {
      return cons(null, q);
    }
  }

  /** Materialize all queued messages in FIFO order. */
  export function mqToList(q: MsgQueue): readonly string[] {
    return append(msgqueueFront(q), reverse(msgqueueBack(q)));
  }

  /** Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead. */
  export function mqPressureBytes(q: MsgQueue): bigint {
    return al_wrap((msgqueueBytes(q) + al_wrap((msgqueueCount(q) * 64n))));
  }

  /** Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld. */
  export function mqMaxQueuedMsgs(): bigint {
    return 4096n;
  }

  /** Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2). */
  export function grpcMaxConnBuf(): bigint {
    return 16777216n;
  }

  /** Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead). */
  export function grpcInBuffered(buf: GrpcInput, mq: MsgQueue): bigint {
    return al_wrap((al_wrap((al_len(grpcinputPrefix(buf)) + grpcinputBuffered(buf))) + al_wrap((msgqueueBytes(mq) + al_wrap((msgqueueCount(mq) * 64n))))));
  }

  /** Subtract released bytes from a connection buffer counter, clamping at zero. */
  export function grpcBufSub(cur: bigint, delta: bigint): bigint {
    const n = al_wrap((cur - delta));
    if ((n > 0n)) {
      return n;
    } else {
      return 0n;
    }
  }

  /** Start at a message boundary with no retained bytes. */
  export function grpcInputEmpty(): GrpcInput {
    return makeGrpcinput("", -1n, 0n, null, null, 0n);
  }

  /** True for an unfinished prefix or payload (including a parsed prefix with no payload yet). */
  export function grpcInputPendingP(in_: GrpcInput): boolean {
    return (al_bool((grpcinputSize(in_) >= 0n)) || al_bool((al_len(grpcinputPrefix(in_)) > 0n)));
  }

  /**
   * Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
   * 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
   */
  // local
  function inputPush(in_: GrpcInput, piece: string): GrpcInput {
    const tail_2 = grpcinputTail(in_);
    const blocks = grpcinputBlocks(in_);
    const pending = al_wrap((grpcinputTailBytes(in_) + al_len(piece)));
    const total = al_wrap((grpcinputBuffered(in_) + al_len(piece)));
    const size = grpcinputSize(in_);
    if ((pending < 4096n)) {
      return makeGrpcinput("", size, total, blocks, cons(piece, tail_2), pending);
    } else {
      const block = ((tail_2 === null) ? piece : bytesConcat(reverse(cons(piece, tail_2))));
      return makeGrpcinput("", size, total, cons(block, blocks), null, 0n);
    }
  }

  /** Flatten an entire payload once. Unfragmented messages need only the final slice. */
  // local
  function inputFinish(in_: GrpcInput, last: string): string {
    const blocks = grpcinputBlocks(in_);
    const tail_2 = grpcinputTail(in_);
    if (((blocks === null) && (tail_2 === null))) {
      return last;
    } else {
      return bytesConcat(append(reverse(blocks), reverse(cons(last, tail_2))));
    }
  }

  /** Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments. */
  // local
  function feedLoop(in_: GrpcInput, chunk: string, off: bigint, maxRecv: bigint, acc: readonly string[]): GrpcFeedRes {
    const size = grpcinputSize(in_);
    const avail = al_wrap((al_len(chunk) - off));
    if ((avail === 0n)) {
      return makeGrpcfeedres(in_, reverse(acc), null);
    } else if ((size < 0n)) {
      const prefix = grpcinputPrefix(in_);
      const need = al_wrap((5n - al_len(prefix)));
      if ((avail < need)) {
        return makeGrpcfeedres(
          makeGrpcinput((prefix + al_sub(chunk, off, al_len(chunk))), -1n, 0n, null, null, 0n),
          reverse(acc),
          null
        );
      } else {
        const end = al_wrap((off + need));
        const buf = ((need === 5n) ? chunk : (prefix + al_sub(chunk, off, end)));
        const start = ((need === 5n) ? off : 0n);
        const mlen = gc.rdU32(buf, al_wrap((start + 1n)));
        if ((!(al_at(buf, start) === 0n))) {
          return makeGrpcfeedres(
            grpcInputEmpty(),
            reverse(acc),
            cons(13n, "compressed message without grpc-encoding")
          );
        } else if ((mlen > maxRecv)) {
          return makeGrpcfeedres(
            grpcInputEmpty(),
            reverse(acc),
            cons(8n, "message exceeds max receive message size")
          );
        } else if ((mlen === 0n)) {
          return feedLoop(grpcInputEmpty(), chunk, end, maxRecv, cons("", acc));
        } else {
          return feedLoop(makeGrpcinput("", mlen, 0n, null, null, 0n), chunk, end, maxRecv, acc);
        }
      }
    } else {
      const need = al_wrap((size - grpcinputBuffered(in_)));
      if ((avail < need)) {
        return makeGrpcfeedres(inputPush(in_, al_sub(chunk, off, al_len(chunk))), reverse(acc), null);
      } else {
        const end = al_wrap((off + need));
        return feedLoop(grpcInputEmpty(), chunk, end, maxRecv, cons(inputFinish(in_, al_sub(chunk, off, end)), acc));
      }
    }
  }

  /** Decode all complete messages and reject an unfinished prefix or payload on END_STREAM. */
  export function grpcFeedFrames(buf: GrpcInput, chunk: string, maxRecv: bigint, es: boolean): GrpcFeedRes {
    const r = feedLoop(buf, chunk, 0n, maxRecv, null);
    if (((grpcfeedresErr(r) === null) &&
      al_truthy(es) &&
      al_truthy(grpcInputPendingP(grpcfeedresBuf(r))))) {
      return makeGrpcfeedres(grpcInputEmpty(), grpcfeedresMsgs(r), cons(13n, "truncated grpc message frame"));
    } else {
      return r;
    }
  }

  /** Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live. */
  /** @caps (!io !actors !try) */
  export function grpcH2TlsTransport(conn: tls.Tlsconnection): h2.H2transport | null {
    if (al_equal(tls.acrTlsAlpn(conn), "h2")) {
      const sp = gt.tlsSplit(conn);
      if ((sp === null)) {
        return null;
      } else {
        return head(sp);
      }
    } else {
      tls.acrTlsClose(conn);
      return null;
    }
  }

  /** Build a GrpcTlsLink from a handshaken connection, failing closed unless negotiated ALPN is "h2". */
  /** @caps (!io !actors !try) */
  export function grpcTlsLink(conn: tls.Tlsconnection | null): GrpcTlsLink | null {
    if ((conn === null)) {
      return null;
    } else if ((!(al_equal(tls.acrTlsAlpn(conn), "h2")))) {
      tls.acrTlsClose(conn);
      return null;
    } else {
      const sp = gt.tlsSplit(conn);
      if ((sp === null)) {
        return null;
      } else {
        return makeGrpctlslink(
          head(sp),
          tail(sp),
          tls.acrTlsCipher(conn),
          tls.acrTlsAlpn(conn),
          tls.acrTlsPeerCert(conn)
        );
      }
    }
  }

  /** Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2". */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcH2StartTls(lfd: bigint, certDer: string, key: string, opts: ReadonlyMap<string, string>): GrpcTlsLink | null {
    return grpcTlsLink(tls.acrTlsAcceptOpts(lfd, certDer, key, mapPut(opts, sym("alpn"), "h2")));
  }

  /** Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated. */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcH2ConnectTls(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>): GrpcTlsLink | null {
    return grpcTlsLink(tls.acrTlsConnectOpts(host, port, sni, mapPut(opts, sym("alpn"), "h2")));
  }

  /** Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys). */
  /** @caps !actors */
  export function grpcH2TlsRekey(ctl: Pid<gt.Grpctlsctl>, requestPeer: boolean): boolean {
    send(ctl, gt.grpctlskeyupdate(requestPeer));
    return true;
  }

  /** Build a failed GrpcStreamResponse for paths with neither messages nor metadata. */
  // local
  function streamErr(code: bigint, detail: string): GrpcStreamResponse {
    return makeGrpcstreamresponse(code, detail, null, new Map(), new Map());
  }

  /** True when any decoded frame sets the compressed flag. */
  // local
  function framesCompressed(fs: readonly pb.Grpcframe[]): boolean {
    if ((fs === null)) {
      return null;
    } else if (al_truthy(pb.grpcframeCompressed(head(fs)))) {
      return true;
    } else {
      return framesCompressed(tail(fs));
    }
  }

  /** Payloads of decoded frames in order. */
  // local
  function framePayloads(fs: readonly pb.Grpcframe[], acc: readonly string[]): readonly string[] {
    if ((fs === null)) {
      return reverse(acc);
    } else {
      return framePayloads(tail(fs), cons(pb.grpcframePayload(head(fs)), acc));
    }
  }

  /** Interpret gRPC status and message framing from an H2Result. */
  // local
  function interpretH2(res: h2.H2result): GrpcStreamResponse {
    const __xar_m = res;
    if (false) {
      const headers = gc.mdDecode(hdrs);
      const trailers = gc.mdDecode(trl);
      const src = (((al_len(trl) === 0n) && (al_len(body) === 0n)) ? hdrs : trl);
      const code = gc.parseStatus(al_map_get_or(src, "grpc-status", ""));
      const msg = gc.grpcPctDecode(al_map_get_or(src, "grpc-message", ""));
      if (((!(status === 200n)) && ((code < 0n) || (code === 0n)))) {
        return makeGrpcstreamresponse(
          gc.grpcHttpStatusToCode(status),
          ("HTTP status " + al_str(status)),
          null,
          headers,
          trailers
        );
      } else if (((!(al_truthy(gc.grpcContentTypeP(al_map_get_or(hdrs, "content-type", ""))))) &&
        ((code < 0n) || (code === 0n)))) {
        return makeGrpcstreamresponse(2n, "invalid response content-type", null, headers, trailers);
      } else if ((code < 0n)) {
        return makeGrpcstreamresponse(13n, "missing or malformed grpc-status", null, headers, trailers);
      } else {
        const __xar_m_2 = pb.grpcDecodeStream(body);
        if (false) {
          return makeGrpcstreamresponse(13n, ("malformed grpc response frame: " + e), null, headers, trailers);
        }
        if (false) {
          if (al_truthy(framesCompressed(frames))) {
            return makeGrpcstreamresponse(13n, "compressed message without grpc-encoding", null, headers, trailers);
          } else {
            return makeGrpcstreamresponse(code, msg, framePayloads(frames, null), headers, trailers);
          }
        }
        return null;
      }
    }
    if (false) {
      return streamErr(((code === 8n) ? 1n : ((code === 7n) ? 14n : 13n)), ("stream reset (HTTP/2 error " + al_str(code) + ")"));
    }
    if (false) {
      return streamErr(14n, ("connection GOAWAY (HTTP/2 error " + al_str(code) + ")"));
    }
    if (false) {
      if (al_equal(detail, "request timeout")) {
        return streamErr(4n, "deadline exceeded");
      } else {
        return streamErr(14n, detail);
      }
    }
    return null;
  }

  /** One-shot replies isolate late admission, completion and reset messages from the next call. */
  export type GrpcCallReply = { tag: "GrpcCallDone"; from: Pid<GrpcCallReply>; res: h2.H2result };
  export function GrpcCallDone(from: Pid<GrpcCallReply>, res: h2.H2result): GrpcCallReply { return { tag: "GrpcCallDone", from, res }; }

  /** Perform one H2 request bounded by monotonic deadline until, cancelling on timeout. */
  // local
  /** @caps (!io !actors) */
  function callH2(client: h2.H2client, path: string, body: string, md: ReadonlyMap<string, string>, timeoutP: boolean, until: bigint): h2.H2result {
    const left = gc.msUntil(until, net.acrMonotonicNs());
    if ((left === 0n)) {
      return h2.h2err("request timeout");
    } else {
      const handle = h2.acrH2RequestAsyncWithin(
        client,
        "POST",
        path,
        gc.callHeaders(md, (al_truthy(timeoutP) ? left : 0n)),
        body,
        left
      );
      const remaining = gc.msUntil(until, net.acrMonotonicNs());
      const r = ((remaining === 0n) ? h2.h2err("request timeout") : h2.acrH2Await(handle, remaining));
      const sid = h2.h2streamhandleStreamId(handle);
      {
        const __xar_m = r;
        if (false) {
          if ((al_equal(detail, "request timeout") && (sid >= 0n))) {
            h2.acrH2CancelStream(client, sid);
          }
        } else {
          null;
        }
      }
      return r;
    }
  }

  /** Consume the down notice of a proxy that is exiting so no monitor message outlives the call. */
  // local
  /** @caps !actors */
  function callReap(proxy: Pid<GrpcCallReply>): boolean {
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, proxy)) {
          return true;
        }
      }
      return null;
    }
  }

  /** After the caller's deadline, collect the proxy's final reply or normal exit. */
  // local
  /** @caps !actors */
  function callWindDown(proxy: Pid<GrpcCallReply>): h2.H2result {
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return h2.h2err("request timeout");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GrpcCallDone")) {
        const from = __xar_m.from;
        const r = __xar_m.res;
        if (al_equal(from, proxy)) {
          callReap(proxy);
          return r;
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, proxy)) {
          return h2.h2err("request timeout");
        }
      }
      return null;
    }
  }

  /** Wait for the proxy's reply until the deadline, consuming its down notice on every path. */
  // local
  /** @caps (!io !actors) */
  function callAwait(proxy: Pid<GrpcCallReply>, until: bigint): h2.H2result {
    const __xar_msg = recvTimeout(gc.msUntil(until, net.acrMonotonicNs())); // recv-match
    if (__xar_msg === null) {
      return callWindDown(proxy);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GrpcCallDone")) {
        const from = __xar_m.from;
        const r = __xar_m.res;
        if (al_equal(from, proxy)) {
          callReap(proxy);
          return r;
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        const reason = head(tail(tail(__xar_m)));
        if (al_equal(p, proxy)) {
          if (al_eq(reason, sym("normal"))) {
            return h2.h2err("request timeout");
          } else {
            return h2.h2err("request proxy failed");
          }
        }
      }
      return null;
    }
  }

  /** Proxy body of one unary/server-stream call, spawned with plain arguments. */
  // local
  /** @caps (!io !actors) */
  function callProxy(me: Pid<GrpcCallReply>, client: h2.H2client, path: string, body: string, md: ReadonlyMap<string, string>, timeoutP: boolean, until: bigint): string {
    const r = callH2(client, path, body, md, timeoutP, until);
    if ((gc.msUntil(until, net.acrMonotonicNs()) > 0n)) {
      send(me, GrpcCallDone(self(), r));
    }
    return sym("done");
  }

  /** Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor. */
  /** @caps (!io !actors) */
  export function grpcCallRawImpl(client: h2.H2client, path: string, body: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcStreamResponse {
    if ((!al_truthy(gc.grpcPathOk(path)))) {
      return streamErr(3n, "invalid grpc request path");
    } else {
      const wait = ((timeoutMs > 0n) ? gc.imin(timeoutMs, 86400000n) : 3600000n);
      const until = al_wrap((net.acrMonotonicNs() + al_wrap((wait * 1000000n))));
      const me: Pid<GrpcCallReply> = self();
      const proxy: Pid<GrpcCallReply> = spawn(callProxy, [me, client, path, body, md, al_bool((timeoutMs > 0n)), until]);
      monitor(proxy);
      return interpretH2(callAwait(proxy, until));
    }
  }

  /** Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure. */
  /** @caps (!io !actors) */
  export function grpcConnectImpl(host: string, port: bigint): GrpcClient | null {
    const fd = net.acrTcpConnectOpt(host, port, 10000n);
    if ((fd === null)) {
      return null;
    } else {
      const tr = h2.h2tcptransport(fd);
      const auth = (host + ":" + al_str(port));
      const c = h2.acrH2ConnectTransportOpts(tr, auth, "http", 16777221n);
      if ((c === null)) {
        return null;
      } else {
        return makeGrpcclient(c, tr, null, auth, 0n, "", "");
      }
    }
  }

  /** Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch. */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcConnectTlsImpl(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>): GrpcClient | null {
    const link = grpcH2ConnectTls(host, port, sni, opts);
    if ((link === null)) {
      return null;
    } else {
      const tr = grpctlslinkTransport(link);
      const auth = (((al_len(sni) > 0n) ? sni : host) + ":" + al_str(port));
      const c = h2.acrH2ConnectTransportOpts(tr, auth, "https", 16777221n);
      if ((c === null)) {
        return null;
      } else {
        return makeGrpcclient(
          c,
          tr,
          grpctlslinkCtl(link),
          auth,
          grpctlslinkCipher(link),
          grpctlslinkAlpn(link),
          grpctlslinkPeerCert(link)
        );
      }
    }
  }

  /** Perform a server-streaming call returning every response message. */
  /** @caps (!io !actors) */
  export function grpcCallStreamImpl(c: GrpcClient, service: string, method: string, req: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcStreamResponse {
    const __xar_m = pb.grpcEncodeFrame(null, req);
    if (false) {
      return streamErr(8n, e);
    }
    if (false) {
      return grpcCallRawImpl(grpcclientH2(c), ("/" + service + "/" + method), wire, md, timeoutMs);
    }
    return null;
  }

  /** Perform a unary call: a successful response must carry exactly one message. */
  /** @caps (!io !actors) */
  export function grpcCallImpl(c: GrpcClient, service: string, method: string, req: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcResponse {
    const r = grpcCallStreamImpl(c, service, method, req, md, timeoutMs);
    const msgs = grpcstreamresponseMessages(r);
    const hs = grpcstreamresponseHeaders(r);
    const ts = grpcstreamresponseTrailers(r);
    if ((!(grpcstreamresponseStatus(r) === 0n))) {
      return makeGrpcresponse(grpcstreamresponseStatus(r), grpcstreamresponseMessage(r), "", hs, ts);
    } else if ((!(al_len(msgs) === 1n))) {
      return makeGrpcresponse(
        13n,
        ("unary response must carry exactly one message, got " + al_str(al_len(msgs))),
        "",
        hs,
        ts
      );
    } else {
      return makeGrpcresponse(0n, grpcstreamresponseMessage(r), head(msgs), hs, ts);
    }
  }

  /** Rotate a GrpcClient's TLS sending keys; nil on h2c. */
  /** @caps !actors */
  export function grpcRekeyImpl(c: GrpcClient, requestPeer: boolean): boolean {
    const ctl = grpcclientCtl(c);
    if ((ctl === null)) {
      return null;
    } else {
      return grpcH2TlsRekey(ctl, requestPeer);
    }
  }

  /** Close a GrpcClient and confirm transport closure within 5 s. */
  /** @caps (!io !actors) */
  export function grpcCloseImpl(c: GrpcClient): boolean {
    const __xar_m = grpcclientTransport(c);
    if (false) {
      return h2.acrH2Close(grpcclientH2(c));
    }
    if (false) {
      const until = gt.tlsUntil(5000n);
      monitor(writer);
      const ok = h2.acrH2Close(grpcclientH2(c));
      const __xar_msg = recvTimeout(gt.tlsLeft(until)); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m_2 = __xar_msg[1];
        if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
          const p = head(tail(__xar_m_2));
          const reason = head(tail(tail(__xar_m_2)));
          if (al_equal(p, writer)) {
            return (al_truthy(ok) ? al_eq(reason, sym("normal")) : null);
          }
        }
        return null;
      }
    }
    return null;
  }

  /** Replies sent from the streaming client coordinator back to caller actors. */
  export type GcReply = { tag: "GcOpenRes"; tok: bigint; sid: bigint } | { tag: "GcBoolRes"; tok: bigint; ok: boolean } | { tag: "GcRecvRes"; tok: bigint; item: GrpcRecvItem } | { tag: "GcFinishRes"; tok: bigint; resp: GrpcStreamResponse };
  export function GcOpenRes(tok: bigint, sid: bigint): GcReply { return { tag: "GcOpenRes", tok, sid }; }
  export function GcBoolRes(tok: bigint, ok: boolean): GcReply { return { tag: "GcBoolRes", tok, ok }; }
  export function GcRecvRes(tok: bigint, item: GrpcRecvItem): GcReply { return { tag: "GcRecvRes", tok, item }; }
  export function GcFinishRes(tok: bigint, resp: GrpcStreamResponse): GcReply { return { tag: "GcFinishRes", tok, resp }; }

  /** Reader flow-control acknowledgement so the client frame reader delivers one frame at a time. */
  export type GcReadAck = { tag: "GcReadNext" };
  export function GcReadNext(): GcReadAck { return { tag: "GcReadNext" }; }

  /** Commands accepted by the streaming client connection coordinator actor. */
  export type GcMsg = { tag: "GcInFrame"; frame: h2.H2frame } | { tag: "GcInEnd"; code: bigint; detail: string } | { tag: "GcOpen"; path: string; md: ReadonlyMap<string, string>; timeoutMs: bigint; replyTo: Pid<GcReply>; tok: bigint } | { tag: "GcSend"; sid: bigint; payload: string; replyTo: Pid<GcReply>; tok: bigint } | { tag: "GcSendCancel"; sid: bigint; tok: bigint } | { tag: "GcCloseSend"; sid: bigint; replyTo: Pid<GcReply>; tok: bigint } | { tag: "GcCloseSendCancel"; sid: bigint; tok: bigint } | { tag: "GcRecv"; sid: bigint; replyTo: Pid<GcReply>; tok: bigint } | { tag: "GcRecvCancel"; sid: bigint; tok: bigint } | { tag: "GcCancel"; sid: bigint } | { tag: "GcFinish"; sid: bigint; replyTo: Pid<GcReply>; tok: bigint } | { tag: "GcClose"; replyTo: Pid<GcReply>; tok: bigint };
  export function GcInFrame(frame: h2.H2frame): GcMsg { return { tag: "GcInFrame", frame }; }
  export function GcInEnd(code: bigint, detail: string): GcMsg { return { tag: "GcInEnd", code, detail }; }
  export function GcOpen(path: string, md: ReadonlyMap<string, string>, timeoutMs: bigint, replyTo: Pid<GcReply>, tok: bigint): GcMsg { return { tag: "GcOpen", path, md, timeoutMs, replyTo, tok }; }
  export function GcSend(sid: bigint, payload: string, replyTo: Pid<GcReply>, tok: bigint): GcMsg { return { tag: "GcSend", sid, payload, replyTo, tok }; }
  export function GcSendCancel(sid: bigint, tok: bigint): GcMsg { return { tag: "GcSendCancel", sid, tok }; }
  export function GcCloseSend(sid: bigint, replyTo: Pid<GcReply>, tok: bigint): GcMsg { return { tag: "GcCloseSend", sid, replyTo, tok }; }
  export function GcCloseSendCancel(sid: bigint, tok: bigint): GcMsg { return { tag: "GcCloseSendCancel", sid, tok }; }
  export function GcRecv(sid: bigint, replyTo: Pid<GcReply>, tok: bigint): GcMsg { return { tag: "GcRecv", sid, replyTo, tok }; }
  export function GcRecvCancel(sid: bigint, tok: bigint): GcMsg { return { tag: "GcRecvCancel", sid, tok }; }
  export function GcCancel(sid: bigint): GcMsg { return { tag: "GcCancel", sid }; }
  export function GcFinish(sid: bigint, replyTo: Pid<GcReply>, tok: bigint): GcMsg { return { tag: "GcFinish", sid, replyTo, tok }; }
  export function GcClose(replyTo: Pid<GcReply>, tok: bigint): GcMsg { return { tag: "GcClose", replyTo, tok }; }

  /** Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams). */
  export interface GrpcStreamConn {
    readonly coord: Pid<GcMsg>;
    readonly transport: h2.H2transport;
    readonly ctl: Pid<gt.Grpctlsctl> | null;
    readonly authority: string;
    readonly cipher: bigint;
    readonly alpn: string;
    readonly peerCert: string;
  }

  /** Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn. */
  export interface GrpcClientStream {
    readonly coord: Pid<GcMsg>;
    readonly sid: bigint;
    readonly deadline: bigint;
  }

  /** Per-stream state tracked inside the streaming client connection coordinator. */
  export interface GcStream {
    readonly sendWin: bigint;
    readonly out: MsgQueue;
    readonly outOff: bigint;
    readonly outBytes: bigint;
    readonly localClosing: boolean;
    readonly localClosed: boolean;
    readonly recvWin: bigint;
    readonly unacked: bigint;
    readonly headersDone: boolean;
    readonly httpStatus: bigint;
    readonly interim: bigint;
    readonly clen: bigint;
    readonly recvBytes: bigint;
    readonly headers: ReadonlyMap<string, string>;
    readonly trailers: ReadonlyMap<string, string>;
    readonly inBuf: GrpcInput;
    readonly inMsgs: MsgQueue;
    readonly done: boolean;
    readonly status: bigint;
    readonly message: string;
    readonly deadline: bigint;
    readonly sendWaiter: [Pid<GcReply>, bigint] | null;
    readonly closeWaiter: [Pid<GcReply>, bigint] | null;
    readonly recvWaiter: [Pid<GcReply>, bigint] | null;
    readonly finishWaiter: [Pid<GcReply>, bigint] | null;
  }

  /** Complete state of a streaming client connection coordinator. */
  export interface GcConn {
    readonly tr: h2.H2transport;
    readonly scheme: string;
    readonly authority: string;
    readonly dec: h2.Hpackctx;
    readonly enc: h2.Hpackctx;
    readonly streams: ReadonlyMap<bigint, GcStream>;
    readonly nextSid: bigint;
    readonly contSid: bigint;
    readonly contChunks: readonly string[];
    readonly contEs: boolean;
    readonly connRecvWin: bigint;
    readonly connUnacked: bigint;
    readonly connSendWin: bigint;
    readonly peerInitWin: bigint;
    readonly peerMaxFrame: bigint;
    readonly peerMaxStreams: bigint;
    readonly goawayIn: boolean;
    readonly gotSettings: boolean;
    readonly ctlRecv: bigint;
    readonly maxRecv: bigint;
    readonly maxSend: bigint;
    readonly wbuf: readonly string[];
  }

  /** Result of one outbound DATA drain pass on the streaming client. */
  export interface GcPass {
    readonly st: GcConn;
    readonly progressed: boolean;
  }

  /** Per-stream initial receive window advertised by the streaming client (1 MiB). */
  // local
  function gcStreamWin(): bigint {
    return 1048576n;
  }

  /** Connection receive window advertised by the streaming client (16 MiB). */
  // local
  function gcConnWin(): bigint {
    return 16777216n;
  }

  /** Queued outbound bytes per stream above which grpc-client-send blocks for backpressure. */
  // local
  function gcSendBound(): bigint {
    return 1048576n;
  }

  /** Append wire bytes to the coordinator's outbound buffer. */
  // local
  function gcPush(st: GcConn, wire: string): GcConn {
    return gcconnWithWbuf(st, cons(wire, gcconnWbuf(st)));
  }

  /** Store an updated per-stream record. */
  // local
  function gcPut(st: GcConn, sid: bigint, s: GcStream): GcConn {
    return gcconnWithStreams(st, mapPut(gcconnStreams(st), sid, s));
  }

  /** HPACK-encode header pairs and queue HEADERS/CONTINUATION frames. */
  // local
  function gcEmitHeaders(st: GcConn, sid: bigint, pairs: readonly [string, string][], es: boolean): GcConn {
    const enc = h2.acrH2HpackEncode(gcconnEnc(st), pairs, true);
    return gcPush(gcconnWithEnc(st, tail(enc)), gc.headerFrames(sid, head(enc), 0n, gcconnPeerMaxFrame(st), es, true, null));
  }

  /** Reply with a boolean result to an optional waiter. */
  // local
  /** @caps (!actors !try) */
  function gcAckBool(w: [Pid<GcReply>, bigint] | null, ok: boolean): boolean {
    if ((w === null)) {
      null;
    } else {
      gt.grpcSend(head(w), GcBoolRes(tail(w), ok));
    }
    return true;
  }

  /** Reply with a received item to an optional waiter. */
  // local
  /** @caps (!actors !try) */
  function gcAckRecv(w: [Pid<GcReply>, bigint] | null, item: GrpcRecvItem): boolean {
    if ((w === null)) {
      null;
    } else {
      gt.grpcSend(head(w), GcRecvRes(tail(w), item));
    }
    return true;
  }

  /** Reply with a final GrpcStreamResponse to an optional finish waiter. */
  // local
  /** @caps (!actors !try) */
  function gcAckFinish(w: [Pid<GcReply>, bigint] | null, resp: GrpcStreamResponse): boolean {
    if ((w === null)) {
      null;
    } else {
      gt.grpcSend(head(w), GcFinishRes(tail(w), resp));
    }
    return true;
  }

  /** Convert a completed GcStream into its GrpcStreamResponse. */
  // local
  function gcStreamResp(s: GcStream): GrpcStreamResponse {
    return makeGrpcstreamresponse(
      gcstreamStatus(s),
      gcstreamMessage(s),
      mqToList(gcstreamInMsgs(s)),
      gcstreamHeaders(s),
      gcstreamTrailers(s)
    );
  }

  /** Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters. */
  // local
  /** @caps (!actors !try) */
  function gcCompleteStream(st: GcConn, sid: bigint, status: bigint, message: string, trailers: ReadonlyMap<string, string>): GcConn {
    const ss = gcconnStreams(st);
    if (((!ss.has(sid)) || al_truthy(gcstreamDone((ss.get(sid) ?? null))))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const s1 = gcstreamWithTrailers(
        gcstreamWithMessage(gcstreamWithStatus(gcstreamWithDone(s, true), status), message),
        trailers
      );
      gcAckBool(gcstreamSendWaiter(s1), null);
      gcAckBool(gcstreamCloseWaiter(s1), null);
      const rw = gcstreamRecvWaiter(s1);
      const mq = gcstreamInMsgs(s1);
      const s2 = ((rw === null) ? s1 : ((!al_truthy(mqEmptyP(mq))) ? (() => {
        const pr = mqPop(mq);
        const m = pr[0];
        if ((!(m === null))) {
          gcAckRecv(rw, GrpcRecvMsg(m));
        }
        return gcstreamWithRecvWaiter(gcstreamWithInMsgs(s1, pr[1]), null);
      })() : ((status === 0n) ? (() => {
        gcAckRecv(rw, GrpcRecvEof());
        return gcstreamWithRecvWaiter(s1, null);
      })() : (() => {
        gcAckRecv(rw, GrpcRecvErr(status, message));
        return gcstreamWithRecvWaiter(s1, null);
      })())));
      const fw = gcstreamFinishWaiter(s2);
      const s3 = gcstreamWithCloseWaiter(gcstreamWithSendWaiter(s2, null), null);
      if ((!(fw === null))) {
        gcAckFinish(fw, gcStreamResp(s3));
        return gcconnWithStreams(st, mapDel(ss, sid));
      } else {
        return gcPut(st, sid, s3);
      }
    }
  }

  /** Send one outbound DATA frame for stream s when windows permit. */
  // local
  function gcSendOne(st: GcConn, sid: bigint, s: GcStream): GcPass {
    const out = gcstreamOut(s);
    if ((al_truthy(mqEmptyP(out)) || al_truthy(gcstreamDone(s)) || al_truthy(gcstreamLocalClosed(s)))) {
      return makeGcpass(st, null);
    } else {
      const pk = mqPeek(out);
      const head_2 = pk[0];
      const out0 = pk[1];
      const off = gcstreamOutOff(s);
      const rem = ((head_2 === null) ? 0n : al_wrap((al_len(head_2) - off)));
      const avail = gc.imin(
        gc.imin(gcconnConnSendWin(st), gcstreamSendWin(s)),
        gc.imin(gc.imin(gcconnPeerMaxFrame(st), 16384n), rem)
      );
      if (((head_2 === null) || (avail <= 0n))) {
        return makeGcpass(st, null);
      } else {
        const noff = al_wrap((off + avail));
        const done = al_bool((noff >= al_len(head_2)));
        const restOut = (al_truthy(done) ? tail(mqPop(out0)) : out0);
        const closeNow = (al_truthy(mqEmptyP(restOut)) ? gcstreamLocalClosing(s) : null);
        const s1 = gcstreamWithLocalClosed(
          gcstreamWithOutBytes(
            gcstreamWithOutOff(
              gcstreamWithOut(gcstreamWithSendWin(s, al_wrap((gcstreamSendWin(s) - avail))), restOut),
              (al_truthy(done) ? 0n : noff)
            ),
            al_wrap((gcstreamOutBytes(s) - avail))
          ),
          closeNow
        );
        const frame = h2.acrH2EncodeFrame(0n, (al_truthy(closeNow) ? 1n : 0n), sid, al_sub(head_2, off, noff));
        const st1 = gcPush(gcconnWithConnSendWin(st, al_wrap((gcconnConnSendWin(st) - avail))), frame);
        return makeGcpass(gcPut(st1, sid, s1), true);
      }
    }
  }

  /** Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish. */
  // local
  /** @caps (!actors !try) */
  function gcStreamTail(st: GcConn, sid: bigint): GcConn {
    const ss = gcconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const sw = gcstreamSendWaiter(s);
      const out = gcstreamOut(s);
      const underBound = (
        al_bool((mqPressureBytes(out) < gcSendBound())) &&
        al_bool((msgqueueCount(out) < mqMaxQueuedMsgs()))
      );
      const s1 = (
        ((!(sw === null)) && al_truthy(underBound))
          ? (() => {
            gcAckBool(sw, true);
            return gcstreamWithSendWaiter(s, null);
          })()
          : s
      );
      const emitEs = (
        al_truthy(gcstreamLocalClosing(s1))
          ? ((!al_truthy(gcstreamLocalClosed(s1))) ? mqEmptyP(gcstreamOut(s1)) : null)
          : null
      );
      const st1 = (al_truthy(emitEs) ? gcPush(st, h2.acrH2EncodeFrame(0n, 1n, sid, "")) : st);
      const s2 = (al_truthy(emitEs) ? gcstreamWithLocalClosed(s1, true) : s1);
      const cw = gcstreamCloseWaiter(s2);
      const s3 = (
        ((!(cw === null)) && al_truthy(gcstreamLocalClosed(s2)))
          ? (() => {
            gcAckBool(cw, true);
            return gcstreamWithCloseWaiter(s2, null);
          })()
          : s2
      );
      return gcPut(st1, sid, s3);
    }
  }

  /** One round-robin pass draining outbound DATA across all streams. */
  // local
  /** @caps (!actors !try) */
  function gcDrainPass(st: GcConn, sids: readonly bigint[], progressed: boolean): GcPass {
    if ((sids === null)) {
      return makeGcpass(st, progressed);
    } else {
      const sid = head(sids);
      const ss = gcconnStreams(st);
      if ((!ss.has(sid))) {
        return gcDrainPass(st, tail(sids), progressed);
      } else {
        const r = gcSendOne(st, sid, (ss.get(sid) ?? null));
        const st1 = gcStreamTail(gcpassSt(r), sid);
        return gcDrainPass(st1, tail(sids), (al_truthy(progressed) ? progressed : gcpassProgressed(r)));
      }
    }
  }

  /** Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window. */
  // local
  /** @caps (!actors !try) */
  function gcDrainFrom(st: GcConn, win0: bigint): GcConn {
    const r = gcDrainPass(st, mapKeys(gcconnStreams(st)), null);
    if ((al_truthy(gcpassProgressed(r)) &&
      (al_wrap((win0 - gcconnConnSendWin(gcpassSt(r)))) < 1048576n))) {
      return gcDrainFrom(gcpassSt(r), win0);
    } else {
      return gcpassSt(r);
    }
  }

  /** Drain all sendable outbound DATA frames. */
  // local
  /** @caps (!actors !try) */
  function gcDrain(st: GcConn): GcConn {
    return gcDrainFrom(st, gcconnConnSendWin(st));
  }

  /** Build ordered HTTP/2 request header pairs for opening a client gRPC stream. */
  // local
  function gcReqPairs(scheme: string, auth: string, path: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): readonly [string, string][] {
    const hdrs = gc.callHeaders(md, timeoutMs);
    const ks = mapKeys(hdrs);
    return append(
      [cons(":method", "POST"), cons(":scheme", scheme), cons(":path", path), cons(":authority", auth)],
      gcMapPairs(hdrs, ks, null)
    );
  }

  /** Convert a string map to a list of header pairs. */
  // local
  function gcMapPairs(m: ReadonlyMap<string, string>, ks: readonly string[], acc: readonly [string, string][]): readonly [string, string][] {
    if ((ks === null)) {
      return reverse(acc);
    } else {
      return gcMapPairs(m, tail(ks), cons(cons(head(ks), (m.get(head(ks)) ?? null)), acc));
    }
  }

  /** Count active (non-completed) streams on the connection. */
  // local
  function gcActiveCount(ss: ReadonlyMap<bigint, GcStream>, ks: readonly bigint[], acc: bigint): bigint {
    if ((ks === null)) {
      return acc;
    } else {
      return gcActiveCount(ss, tail(ks), (al_truthy(gcstreamDone((ss.get(head(ks)) ?? null))) ? acc : al_wrap((acc + 1n))));
    }
  }

  /** Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM. */
  // local
  /** @caps (!io !actors !try) */
  function gcOnOpen(st: GcConn, path: string, md: ReadonlyMap<string, string>, timeoutMs: bigint, replyTo: Pid<GcReply>, tok: bigint): GcConn {
    const sid = gcconnNextSid(st);
    if ((al_truthy(gcconnGoawayIn(st)) ||
      (!al_truthy(gc.grpcPathOk(path))) ||
      (sid > 2147483647n) ||
      (gcActiveCount(gcconnStreams(st), mapKeys(gcconnStreams(st)), 0n) >= gcconnPeerMaxStreams(st)))) {
      gt.grpcSend(replyTo, GcOpenRes(tok, -1n));
      return st;
    } else {
      const deadline = (
        (timeoutMs > 0n)
          ? al_wrap((net.acrMonotonicNs() + al_wrap((gc.imin(timeoutMs, 86400000n) * 1000000n))))
          : 0n
      );
      const pairs = gcReqPairs(gcconnScheme(st), gcconnAuthority(st), path, md, timeoutMs);
      const s = makeGcstream(
        gcconnPeerInitWin(st),
        mqEmpty(),
        0n,
        0n,
        null,
        null,
        gcStreamWin(),
        0n,
        null,
        0n,
        0n,
        -1n,
        0n,
        new Map(),
        new Map(),
        grpcInputEmpty(),
        mqEmpty(),
        null,
        0n,
        "",
        deadline,
        null,
        null,
        null,
        null
      );
      const st1 = gcEmitHeaders(gcPut(gcconnWithNextSid(st, al_wrap((sid + 2n))), sid, s), sid, pairs, null);
      gt.grpcSend(replyTo, GcOpenRes(tok, sid));
      return st1;
    }
  }

  /** Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain. */
  // local
  /** @caps (!actors !try) */
  function gcOnSend(st: GcConn, sid: bigint, payload: string, replyTo: Pid<GcReply>, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    const w = cons(replyTo, tok);
    if (((!ss.has(sid)) ||
      al_truthy(gcstreamDone((ss.get(sid) ?? null))) ||
      al_truthy(gcstreamLocalClosing((ss.get(sid) ?? null))) ||
      al_truthy(gcstreamLocalClosed((ss.get(sid) ?? null))) ||
      (!(gcstreamSendWaiter((ss.get(sid) ?? null)) === null)))) {
      gcAckBool(w, null);
      return st;
    } else if ((al_len(payload) > gcconnMaxSend(st))) {
      gcAckBool(w, null);
      return st;
    } else {
      const __xar_m = pb.grpcEncodeFrame(null, payload);
      if (false) {
        gcAckBool(w, null);
        return st;
      }
      if (false) {
        const s = (ss.get(sid) ?? null);
        const s1 = gcstreamWithSendWaiter(
          gcstreamWithOutBytes(
            gcstreamWithOut(s, mqPushOne(gcstreamOut(s), wire)),
            al_wrap((gcstreamOutBytes(s) + al_len(wire)))
          ),
          w
        );
        return gcDrain(gcPut(st, sid, s1));
      }
      return null;
    }
  }

  /** Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed. */
  // local
  /** @caps (!actors !try) */
  function gcOnCloseSend(st: GcConn, sid: bigint, replyTo: Pid<GcReply>, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    const w = cons(replyTo, tok);
    if (((!ss.has(sid)) || al_truthy(gcstreamDone((ss.get(sid) ?? null))))) {
      gcAckBool(w, null);
      return st;
    } else if (al_truthy(gcstreamLocalClosed((ss.get(sid) ?? null)))) {
      gcAckBool(w, true);
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const s1 = gcstreamWithCloseWaiter(gcstreamWithLocalClosing(s, true), w);
      return gcStreamTail(gcDrain(gcPut(st, sid, s1)), sid);
    }
  }

  /**
   * Credit stream receive window based solely on complete unconsumed queued messages (excluding the
   * in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
   * 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
   */
  // local
  function gcCreditStream(st: GcConn, sid: bigint): GcConn {
    const ss = gcconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const un = gcstreamUnacked(s);
      const mq = gcstreamInMsgs(s);
      if (((!al_truthy(gcstreamDone(s))) &&
        (un >= al_wrap(al_div(gcStreamWin(), 4n))) &&
        (mqPressureBytes(mq) < al_wrap(al_div(gcStreamWin(), 2n))) &&
        (msgqueueCount(mq) < mqMaxQueuedMsgs()))) {
        const s1 = gcstreamWithUnacked(gcstreamWithRecvWin(s, al_wrap((gcstreamRecvWin(s) + un))), 0n);
        return gcPush(gcPut(st, sid, s1), h2.acrH2FrameWindowUpdate(sid, un));
      } else {
        return st;
      }
    }
  }

  /** Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives. */
  // local
  /** @caps (!actors !try) */
  function gcOnRecv(st: GcConn, sid: bigint, replyTo: Pid<GcReply>, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    const w = cons(replyTo, tok);
    if ((!ss.has(sid))) {
      gcAckRecv(w, GrpcRecvErr(1n, "stream closed"));
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const mq = gcstreamInMsgs(s);
      if ((!al_truthy(mqEmptyP(mq)))) {
        const pr = mqPop(mq);
        const m = pr[0];
        if ((!(m === null))) {
          gcAckRecv(w, GrpcRecvMsg(m));
        }
        return gcCreditStream(gcPut(st, sid, gcstreamWithInMsgs(s, pr[1])), sid);
      } else if (al_truthy(gcstreamDone(s))) {
        if ((gcstreamStatus(s) === 0n)) {
          gcAckRecv(w, GrpcRecvEof());
        } else {
          gcAckRecv(w, GrpcRecvErr(gcstreamStatus(s), gcstreamMessage(s)));
        }
        return st;
      } else {
        if ((!(gcstreamRecvWaiter(s) === null))) {
          gcAckRecv(gcstreamRecvWaiter(s), GrpcRecvErr(1n, "superseded recv"));
        }
        return gcPut(st, sid, gcstreamWithRecvWaiter(s, w));
      }
    }
  }

  /** Retract a timed-out recv waiter without cancelling the stream. */
  // local
  function gcOnRecvCancel(st: GcConn, sid: bigint, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const rw = gcstreamRecvWaiter(s);
      if (((!(rw === null)) && (tail(rw) === tok))) {
        return gcPut(st, sid, gcstreamWithRecvWaiter(s, null));
      } else {
        return st;
      }
    }
  }

  /** Retract a timed-out send waiter so subsequent sends are not wedged. */
  // local
  function gcOnSendCancel(st: GcConn, sid: bigint, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const sw = gcstreamSendWaiter(s);
      if (((!(sw === null)) && (tail(sw) === tok))) {
        return gcPut(st, sid, gcstreamWithSendWaiter(s, null));
      } else {
        return st;
      }
    }
  }

  /** Retract a timed-out close-send waiter without wedging the stream. */
  // local
  function gcOnCloseSendCancel(st: GcConn, sid: bigint, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const cw = gcstreamCloseWaiter(s);
      if (((!(cw === null)) && (tail(cw) === tok))) {
        return gcPut(st, sid, gcstreamWithCloseWaiter(s, null));
      } else {
        return st;
      }
    }
  }

  /** Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately. */
  // local
  /** @caps (!actors !try) */
  function gcOnCancel(st: GcConn, sid: bigint): GcConn {
    const ss = gcconnStreams(st);
    if ((!ss.has(sid))) {
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      const st1 = (al_truthy(gcstreamDone(s)) ? st : gcPush(st, h2.acrH2FrameRstStream(sid, 8n)));
      gcAckBool(gcstreamSendWaiter(s), null);
      gcAckBool(gcstreamCloseWaiter(s), null);
      gcAckRecv(gcstreamRecvWaiter(s), GrpcRecvErr(1n, "cancelled"));
      gcAckFinish(gcstreamFinishWaiter(s), streamErr(1n, "cancelled"));
      return gcconnWithStreams(st1, mapDel(gcconnStreams(st1), sid));
    }
  }

  /** Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait. */
  // local
  /** @caps (!actors !try) */
  function gcOnFinish(st: GcConn, sid: bigint, replyTo: Pid<GcReply>, tok: bigint): GcConn {
    const ss = gcconnStreams(st);
    const w = cons(replyTo, tok);
    if ((!ss.has(sid))) {
      gcAckFinish(w, streamErr(1n, "stream closed"));
      return st;
    } else {
      const s = (ss.get(sid) ?? null);
      if (al_truthy(gcstreamDone(s))) {
        gcAckFinish(w, gcStreamResp(s));
        return gcconnWithStreams(st, mapDel(ss, sid));
      } else {
        return gcPut(st, sid, gcstreamWithFinishWaiter(s, w));
      }
    }
  }

  /** True when stream id sid is invalid or still idle on this client connection (even or >= next-sid). */
  // local
  function gcIdleOrBadSidP(st: GcConn, sid: bigint): boolean {
    return (al_bool((sid <= 0n)) || (al_bool(((sid & 1n) === 0n)) || al_bool((sid >= gcconnNextSid(st)))));
  }

  /** Interpret terminal gRPC status from response headers or trailers. */
  // local
  function gcResolveStatus(httpStatus: bigint, hdrs: ReadonlyMap<string, string>, trl: ReadonlyMap<string, string>, trailersOnly: boolean): [bigint, string] {
    const src = (al_truthy(trailersOnly) ? hdrs : trl);
    const code = gc.parseStatus(al_map_get_or(src, "grpc-status", ""));
    const msg = gc.grpcPctDecode(al_map_get_or(src, "grpc-message", ""));
    if (((!(httpStatus === 200n)) && ((code < 0n) || (code === 0n)))) {
      return cons(gc.grpcHttpStatusToCode(httpStatus), ("HTTP status " + al_str(httpStatus)));
    } else if (((!(al_truthy(gc.grpcContentTypeP(al_map_get_or(hdrs, "content-type", ""))))) &&
      ((code < 0n) || (code === 0n)))) {
      return cons(2n, "invalid response content-type");
    } else if ((code < 0n)) {
      return cons(13n, "missing or malformed grpc-status");
    } else {
      return cons(code, msg);
    }
  }

  /**
   * Send GOAWAY with exact RFC 9113 error code, flush, close transport, fail unfinished streams,
   * and serve pending GcRecv/GcFinish/GcClose calls until all streams are collected.
   */
  // local
  /** @caps (!io !actors !try) */
  function gcFatal(st: GcConn, code: bigint, detail: string): GcConn | null {
    const st1 = gcPush(st, h2.acrH2FrameGoaway(0n, code, detail));
    gcFlush(st1);
    gcClosedLoop(gcShutdown(st1, detail));
    return null;
  }

  /** Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames. */
  // local
  /** @caps (!io !actors !try) */
  function gcCtlReserve(st: GcConn): GcConn | null {
    const nrecv = al_wrap((gcconnCtlRecv(st) + 1n));
    if ((nrecv > h2.acrH2MaxCtlFrames())) {
      return gcFatal(st, 11n, "control frame flood");
    } else {
      return gcconnWithCtlRecv(st, nrecv);
    }
  }

  /** Process a complete decoded HEADERS/CONTINUATION block for client stream sid. */
  // local
  /** @caps (!io !actors !try) */
  function gcFinishHeaders(st: GcConn, sid: bigint, block: string, es: boolean): GcConn | null {
    const __xar_m = gc.gsHpackDecode(gcconnDec(st), block, 0n, 0n, 0n, 0n, null);
    if (false) {
      return gcFatal(st, 9n, detail);
    }
    if (false) {
      const st1 = gcconnWithDec(st, dec1);
      const ss = gcconnStreams(st1);
      if (((!ss.has(sid)) || al_truthy(gcstreamDone((ss.get(sid) ?? null))))) {
        return st1;
      } else {
        const s = (ss.get(sid) ?? null);
        if ((!al_truthy(gcstreamHeadersDone(s)))) {
          const ph = h2c.parseHeaderBlock(pairs, 1n);
          const perr = h2c.h2parsedheadersErr(ph);
          const hst = h2c.h2parsedheadersStatus(ph);
          const clen = h2c.h2parsedheadersClen(ph);
          const hdrs = gc.mdDecode(h2c.h2parsedheadersHeaders(ph));
          if ((!(al_equal(perr, "")))) {
            return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, ("malformed response headers: " + perr), new Map());
          } else if (((hst >= 100n) && (hst < 200n))) {
            if ((al_truthy(es) || (hst === 101n))) {
              return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "invalid informational response", new Map());
            } else if ((gcstreamInterim(s) >= 8n)) {
              return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 11n)), sid, 13n, "too many interim responses", new Map());
            } else {
              return gcPut(st1, sid, gcstreamWithInterim(s, al_wrap((gcstreamInterim(s) + 1n))));
            }
          } else if ((al_truthy(es) && (clen > 0n))) {
            return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "content-length mismatch", new Map());
          } else if (al_truthy(es)) {
            const stMsg = gcResolveStatus(hst, hdrs, new Map(), true);
            const s1 = gcstreamWithClen(
              gcstreamWithHeaders(gcstreamWithHttpStatus(gcstreamWithHeadersDone(s, true), hst), hdrs),
              clen
            );
            return gcCompleteStream(gcPut(st1, sid, s1), sid, stMsg[0], stMsg[1], new Map());
          } else {
            return gcPut(st1, sid, gcstreamWithClen(
              gcstreamWithHeaders(gcstreamWithHttpStatus(gcstreamWithHeadersDone(s, true), hst), hdrs),
              clen
            ));
          }
        } else if ((!al_truthy(es))) {
          return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "trailers without END_STREAM", new Map());
        } else if (((gcstreamClen(s) >= 0n) && (!(gcstreamRecvBytes(s) === gcstreamClen(s))))) {
          return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "content-length mismatch", new Map());
        } else {
          const ph = h2c.parseHeaderBlock(pairs, 2n);
          const perr = h2c.h2parsedheadersErr(ph);
          if ((!(al_equal(perr, "")))) {
            return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, ("malformed trailers: " + perr), new Map());
          } else {
            const trl = gc.mdDecode(h2c.h2parsedheadersHeaders(ph));
            const fr = (
              al_truthy(grpcInputPendingP(gcstreamInBuf(s)))
                ? cons(13n, "truncated grpc response frame")
                : null
            );
            const stMsg = ((!(fr === null)) ? fr : gcResolveStatus(gcstreamHttpStatus(s), gcstreamHeaders(s), trl, null));
            return gcCompleteStream(st1, sid, stMsg[0], stMsg[1], trl);
          }
        }
      }
    }
    return null;
  }

  /** Credit the connection receive window once a quarter of it is consumed. */
  // local
  function gcCreditConn(st: GcConn, n: bigint): GcConn {
    const un = al_wrap((gcconnConnUnacked(st) + n));
    if ((un >= al_wrap(al_div(gcConnWin(), 4n)))) {
      return gcPush(gcconnWithConnUnacked(gcconnWithConnRecvWin(st, al_wrap((gcconnConnRecvWin(st) + un))), 0n), h2.acrH2FrameWindowUpdate(0n, un));
    } else {
      return gcconnWithConnUnacked(st, un);
    }
  }

  /** Handle an incoming DATA frame on client stream sid. */
  // local
  /** @caps (!io !actors !try) */
  function gcOnData(st: GcConn, frame: h2.H2frame): GcConn | null {
    const sid = h2.h2frameStreamId(frame);
    const flags = h2.h2frameFlags(frame);
    const payload = h2.h2framePayload(frame);
    const n = al_len(payload);
    const es = al_bool((!((flags & 1n) === 0n)));
    const cwin = al_wrap((gcconnConnRecvWin(st) - n));
    if (al_truthy(gcIdleOrBadSidP(st, sid))) {
      return gcFatal(st, 1n, "DATA on idle or invalid stream");
    } else if ((cwin < 0n)) {
      return gcFatal(st, 3n, "connection receive window exceeded");
    } else {
      const st0 = gcCreditConn(gcconnWithConnRecvWin(st, cwin), n);
      const ss = gcconnStreams(st0);
      if (((!ss.has(sid)) || al_truthy(gcstreamDone((ss.get(sid) ?? null))))) {
        return st0;
      } else {
        const s = (ss.get(sid) ?? null);
        const swin = al_wrap((gcstreamRecvWin(s) - n));
        if ((!al_truthy(gcstreamHeadersDone(s)))) {
          return gcCompleteStream(gcPush(st0, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "DATA before response HEADERS", new Map());
        } else if ((swin < 0n)) {
          return gcCompleteStream(gcPush(st0, h2.acrH2FrameRstStream(sid, 3n)), sid, 13n, "stream flow control error", new Map());
        } else {
          const data = gc.stripData(flags, payload);
          const nbytes = al_wrap((gcstreamRecvBytes(s) + al_len(data)));
          const clen = gcstreamClen(s);
          if (((clen >= 0n) && ((nbytes > clen) || (al_truthy(es) && (!(nbytes === clen)))))) {
            return gcCompleteStream(gcPush(st0, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "content-length mismatch", new Map());
          } else {
            const fr = grpcFeedFrames(gcstreamInBuf(s), data, gcconnMaxRecv(st0), es);
            const ferr = grpcfeedresErr(fr);
            const mq1 = mqPushList(gcstreamInMsgs(s), grpcfeedresMsgs(fr));
            const rw = gcstreamRecvWaiter(s);
            const deliver = (al_bool((!(rw === null))) && al_bool((!al_truthy(mqEmptyP(mq1)))));
            const popRes = (al_truthy(deliver) ? mqPop(mq1) : cons(null, mq1));
            const popM = popRes[0];
            const remMq = popRes[1];
            const s1 = gcstreamWithRecvBytes(
              gcstreamWithRecvWaiter(
                gcstreamWithInMsgs(
                  gcstreamWithInBuf(
                    gcstreamWithUnacked(gcstreamWithRecvWin(s, swin), al_wrap((gcstreamUnacked(s) + n))),
                    grpcfeedresBuf(fr)
                  ),
                  remMq
                ),
                (al_truthy(deliver) ? null : rw)
              ),
              nbytes
            );
            const st1 = gcCreditStream(gcPut(st0, sid, s1), sid);
            if ((al_truthy(deliver) && (!(popM === null)))) {
              gcAckRecv(rw, GrpcRecvMsg(popM));
            }
            if ((!(ferr === null))) {
              return gcCompleteStream(gcPush(st1, h2.acrH2FrameRstStream(sid, 8n)), sid, head(ferr), tail(ferr), new Map());
            } else if (al_truthy(es)) {
              const stMsg = gcResolveStatus(gcstreamHttpStatus(s1), gcstreamHeaders(s1), new Map(), al_bool((nbytes === 0n)));
              return gcCompleteStream(st1, sid, stMsg[0], stMsg[1], new Map());
            } else {
              return st1;
            }
          }
        }
      }
    }
  }

  /** Maximum send window across active (non-done) client streams (or -2^32 when none are active). */
  // local
  function gcMaxWin(ss: ReadonlyMap<bigint, GcStream>, ks: readonly bigint[], best: bigint): bigint {
    if ((ks === null)) {
      return best;
    } else {
      const s = (ss.get(head(ks)) ?? null);
      if (al_truthy(gcstreamDone(s))) {
        return gcMaxWin(ss, tail(ks), best);
      } else {
        const w = gcstreamSendWin(s);
        return gcMaxWin(ss, tail(ks), ((w > best) ? w : best));
      }
    }
  }

  /** Adjust every active stream send window by delta in one linear pass (overflow already checked against peak). */
  // local
  function gcAdjustWins(ss: ReadonlyMap<bigint, GcStream>, ks: readonly bigint[], delta: bigint): ReadonlyMap<bigint, GcStream> {
    if ((ks === null)) {
      return ss;
    } else {
      const sid = head(ks);
      const s = (ss.get(sid) ?? null);
      if (al_truthy(gcstreamDone(s))) {
        return gcAdjustWins(ss, tail(ks), delta);
      } else {
        return gcAdjustWins(mapPut(ss, sid, gcstreamWithSendWin(s, al_wrap((gcstreamSendWin(s) + delta)))), tail(ks), delta);
      }
    }
  }

  /** Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st). */
  // local
  function gcSettingsLoop(st: GcConn, p: string, _off: bigint): [bigint, GcConn] {
    const ss = gcconnStreams(st);
    const oldIw = gcconnPeerInitWin(st);
    const mw = (
      al_truthy(gc.grpcSettingsHasIwsP(p, 0n, al_len(p)))
        ? gcMaxWin(ss, mapKeys(ss), -4294967296n)
        : -4294967296n
    );
    const res = gc.grpcParseSettings(p, oldIw, mw, gcconnPeerMaxFrame(st), gcconnPeerMaxStreams(st), true);
    const err = gc.grpcsettingsErr(res);
    if ((!(err === 0n))) {
      return cons(err, st);
    } else {
      const enc0 = gcconnEnc(st);
      const enc1 = (
        al_truthy(gc.grpcsettingsHasHt(res))
          ? h2.acrH2HpackSetProtoMax(
            h2.acrH2HpackSetProtoMax(enc0, gc.grpcsettingsMinHt(res)),
            gc.grpcsettingsHt(res)
          )
          : enc0
      );
      const iw = gc.grpcsettingsIw(res);
      const delta = al_wrap((iw - oldIw));
      const ss1 = ((delta === 0n) ? ss : gcAdjustWins(ss, mapKeys(ss), delta));
      return cons(
        0n,
        gcconnWithPeerMaxStreams(
          gcconnWithPeerMaxFrame(
            gcconnWithPeerInitWin(gcconnWithStreams(gcconnWithEnc(st, enc1), ss1), iw),
            gc.grpcsettingsMf(res)
          ),
          gc.grpcsettingsMs(res)
        )
      );
    }
  }

  /** Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules. */
  // local
  /** @caps (!io !actors !try) */
  function gcOnWindowUpdate(st: GcConn, sid: bigint, inc: bigint): GcConn | null {
    if (((inc === 0n) && (sid === 0n))) {
      return gcFatal(st, 1n, "zero connection WINDOW_UPDATE");
    } else if ((inc === 0n)) {
      if (gcconnStreams(st).has(sid)) {
        return gcCompleteStream(gcPush(st, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "zero stream WINDOW_UPDATE", new Map());
      } else if (((sid >= gcconnNextSid(st)) || ((sid & 1n) === 0n))) {
        return gcFatal(st, 1n, "zero WINDOW_UPDATE on idle stream");
      } else {
        return gcPush(st, h2.acrH2FrameRstStream(sid, 1n));
      }
    } else if ((sid === 0n)) {
      const nw = al_wrap((gcconnConnSendWin(st) + inc));
      if ((nw > 2147483647n)) {
        return gcFatal(st, 3n, "connection window overflow");
      } else {
        return gcDrain(gcconnWithConnSendWin(st, nw));
      }
    } else if (gcconnStreams(st).has(sid)) {
      const s = (gcconnStreams(st).get(sid) ?? null);
      const nw = al_wrap((gcstreamSendWin(s) + inc));
      if ((nw > 2147483647n)) {
        return gcCompleteStream(gcPush(st, h2.acrH2FrameRstStream(sid, 3n)), sid, 13n, "stream send window overflow", new Map());
      } else {
        return gcDrain(gcPut(st, sid, gcstreamWithSendWin(s, nw)));
      }
    } else if (al_truthy(gcIdleOrBadSidP(st, sid))) {
      return gcFatal(st, 1n, "WINDOW_UPDATE on idle or invalid stream");
    } else {
      return st;
    }
  }

  /** Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes. */
  // local
  /** @caps (!actors !try) */
  function gcFailStreams(st: GcConn, ks: readonly bigint[], lastSid: bigint, code: bigint, detail: string): GcConn {
    if ((ks === null)) {
      return st;
    } else {
      const sid = head(ks);
      return gcFailStreams(((sid > lastSid) ? gcCompleteStream(st, sid, code, detail, new Map()) : st), tail(ks), lastSid, code, detail);
    }
  }

  /** Dispatch one incoming HTTP/2 frame on the streaming client connection. */
  // local
  /** @caps (!io !actors !try) */
  function gcOnFrame(st: GcConn, frame: h2.H2frame): GcConn | null {
    const ftype = h2.h2frameFtype(frame);
    const flags = h2.h2frameFlags(frame);
    const sid = h2.h2frameStreamId(frame);
    const payload = h2.h2framePayload(frame);
    if ((!(gcconnContSid(st) === 0n))) {
      if (((!(ftype === 9n)) || (!(sid === gcconnContSid(st))))) {
        return gcFatal(st, 1n, "expected CONTINUATION");
      } else {
        const chunks = cons(payload, gcconnContChunks(st));
        if (((al_len(chunks) > 64n) || (gc.chunksLen(chunks, 0n) > 262144n))) {
          return gcFatal(st, 11n, "header block too large");
        } else if (((flags & 4n) === 0n)) {
          return gcconnWithContChunks(st, chunks);
        } else {
          return gcFinishHeaders(gcconnWithContEs(gcconnWithContChunks(gcconnWithContSid(st, 0n), null), null), sid, bytesConcat(reverse(chunks)), gcconnContEs(st));
        }
      }
    } else if (((!al_truthy(gcconnGotSettings(st))) && (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
      return gcFatal(st, 1n, "first server frame must be SETTINGS");
    } else if ((ftype === 0n)) {
      return gcOnData(st, frame);
    } else if ((ftype === 1n)) {
      if (al_truthy(gcIdleOrBadSidP(st, sid))) {
        return gcFatal(st, 1n, "HEADERS on idle or invalid stream");
      } else {
        const es = al_bool((!((flags & 1n) === 0n)));
        const eh = al_bool((!((flags & 4n) === 0n)));
        const block = gc.stripHeaders(flags, payload);
        if (al_truthy(eh)) {
          return gcFinishHeaders(st, sid, block, es);
        } else {
          return gcconnWithContEs(gcconnWithContChunks(gcconnWithContSid(st, sid), [block]), es);
        }
      }
    } else if ((ftype === 3n)) {
      if (al_truthy(gcIdleOrBadSidP(st, sid))) {
        return gcFatal(st, 1n, "RST_STREAM on idle or invalid stream");
      } else {
        const ecode = gc.rdU32(payload, 0n);
        return gcCompleteStream(st, sid, ((ecode === 8n) ? 1n : ((ecode === 7n) ? 14n : ((ecode === 11n) ? 8n : 13n))), ("stream reset (HTTP/2 error " + al_str(ecode) + ")"), new Map());
      }
    } else if ((ftype === 4n)) {
      if ((!((flags & 1n) === 0n))) {
        return st;
      } else {
        const r = gcSettingsLoop(st, payload, 0n);
        if ((!(r[0] === 0n))) {
          return gcFatal(st, r[0], "invalid SETTINGS");
        } else {
          const st1 = gcCtlReserve(gcconnWithGotSettings(r[1], true));
          if ((st1 === null)) {
            return null;
          } else {
            return gcDrain(gcPush(st1, h2.acrH2FrameSettingsAck()));
          }
        }
      }
    } else if ((ftype === 5n)) {
      return gcFatal(st, 1n, "PUSH_PROMISE received with ENABLE_PUSH=0");
    } else if ((ftype === 6n)) {
      if ((!((flags & 1n) === 0n))) {
        return st;
      } else {
        const st1 = gcCtlReserve(st);
        if ((st1 === null)) {
          return null;
        } else {
          return gcPush(st1, h2.acrH2FramePing(payload, true));
        }
      }
    } else if ((ftype === 7n)) {
      const lsid = (gc.rdU32(payload, 0n) & 2147483647n);
      const ecode = gc.rdU32(payload, 4n);
      return gcFailStreams(gcconnWithGoawayIn(st, true), mapKeys(gcconnStreams(st)), lsid, 14n, ("connection GOAWAY (HTTP/2 error " + al_str(ecode) + ")"));
    } else if ((ftype === 8n)) {
      return gcOnWindowUpdate(st, sid, (gc.rdU32(payload, 0n) & 2147483647n));
    } else if ((ftype === 9n)) {
      return gcFatal(st, 1n, "unexpected CONTINUATION");
    } else {
      return st;
    }
  }

  /** Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL). */
  // local
  /** @caps (!actors !try) */
  function gcExpireDue(st: GcConn, ks: readonly bigint[], now: bigint): GcConn {
    if ((ks === null)) {
      return st;
    } else {
      const sid = head(ks);
      const s = (gcconnStreams(st).get(sid) ?? null);
      const d = gcstreamDeadline(s);
      return gcExpireDue((
        ((!al_truthy(gcstreamDone(s))) && (d > 0n) && (d <= now))
          ? gcCompleteStream(gcPush(st, h2.acrH2FrameRstStream(sid, 8n)), sid, 4n, "deadline exceeded", new Map())
          : st
      ), tail(ks), now);
    }
  }

  /** Earliest active stream deadline in ns, or 0 when no active stream has a deadline. */
  // local
  function gcNextDeadline(ss: ReadonlyMap<bigint, GcStream>, ks: readonly bigint[], best: bigint): bigint {
    if ((ks === null)) {
      return best;
    } else {
      const s = (ss.get(head(ks)) ?? null);
      const d = gcstreamDeadline(s);
      const next = (((!al_truthy(gcstreamDone(s))) && (d > 0n) && ((best === 0n) || (d < best))) ? d : best);
      return gcNextDeadline(ss, tail(ks), next);
    }
  }

  /** Flush buffered outbound frames to the transport. */
  // local
  /** @caps (!io !actors !try) */
  function gcFlush(st: GcConn): boolean {
    const wb = gcconnWbuf(st);
    if ((wb === null)) {
      return true;
    } else {
      return gt.trWriteAll(gcconnTr(st), bytesConcat(reverse(wb)), 10000n);
    }
  }

  /** Shutdown transport and mark every unfinished stream failed with UNAVAILABLE. */
  // local
  /** @caps (!io !actors !try) */
  function gcShutdown(st: GcConn, detail: string): GcConn {
    gt.trClose(gcconnTr(st));
    return gcFailStreams(st, mapKeys(gcconnStreams(st)), 0n, 14n, detail);
  }

  /** Serve remaining buffered messages and final responses after transport EOF until closed or empty. */
  // local
  /** @caps (!actors !try) */
  function gcClosedLoop(st: GcConn): string {
    if ((al_len(gcconnStreams(st)) === 0n)) {
      return sym("closed");
    } else {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return sym("closed");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcRecv")) {
          const sid = __xar_m.sid;
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          return gcClosedLoop(gcOnRecv(st, sid, replyTo, tok));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcFinish")) {
          const sid = __xar_m.sid;
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          return gcClosedLoop(gcOnFinish(st, sid, replyTo, tok));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcSend")) {
          const _sid = __xar_m.sid;
          const _p = __xar_m.payload;
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          gt.grpcSend(replyTo, GcBoolRes(tok, null));
          return gcClosedLoop(st);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcCloseSend")) {
          const _sid = __xar_m.sid;
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          gt.grpcSend(replyTo, GcBoolRes(tok, null));
          return gcClosedLoop(st);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcOpen")) {
          const _p = __xar_m.path;
          const _m = __xar_m.md;
          const _t = __xar_m.timeoutMs;
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          gt.grpcSend(replyTo, GcOpenRes(tok, -1n));
          return gcClosedLoop(st);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcCancel")) {
          const sid = __xar_m.sid;
          return gcClosedLoop(gcOnCancel(st, sid));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcClose")) {
          const replyTo = __xar_m.replyTo;
          const tok = __xar_m.tok;
          gt.grpcSend(replyTo, GcBoolRes(tok, true));
          return sym("closed");
        }
        return null;
      }
    }
  }

  /** Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing). */
  // local
  /** @caps (!io !actors !try) */
  function gcReaderLoop(tr: h2.H2transport, buf: string, off: bigint, coord: Pid<GcMsg>): string {
    const __xar_m = gsReadFrameStep(tr, buf, off);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsRfOk")) {
      const frame = __xar_m.frame;
      const nbuf = __xar_m.buf;
      const noff = __xar_m.off;
      if ((!(al_truthy(gt.grpcSend(coord, GcInFrame(frame)))))) {
        return sym("coord-gone");
      } else {
        const __xar_msg = recvTimeout(20000n); // recv-match
        if (__xar_msg === null) {
          return sym("coord-timeout");
        } else {
          const __xar_m_2 = __xar_msg[1];
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "GcReadNext")) {
            return gcReaderLoop(tr, nbuf, noff, coord);
          }
          if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
            const p = head(tail(__xar_m_2));
            if (al_equal(p, coord)) {
              return sym("coord-down");
            }
          }
          return null;
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsRfErr")) {
      const code = __xar_m.code;
      const detail = __xar_m.detail;
      gt.grpcSend(coord, GcInEnd(code, detail));
      return sym("proto-err");
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsRfEof")) {
      gt.grpcSend(coord, GcInEnd(0n, "eof"));
      return sym("eof");
    }
    return null;
  }

  /** Handle one coordinator message, returning updated state or nil when connection closed. */
  // local
  /** @caps (!io !actors !try) */
  function gcHandleMsg(st: GcConn, reader: Pid<GcReadAck>, until: bigint): GcConn | null {
    const waitMs = ((until > 0n) ? gc.msUntil(until, net.acrMonotonicNs()) : 60000n);
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      return st;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcInFrame")) {
        const frame = __xar_m.frame;
        if (al_truthy(gt.grpcSend(reader, GcReadNext()))) {
          return gcOnFrame(st, frame);
        } else {
          gcShutdown(st, "reader unavailable");
          return null;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcInEnd")) {
        const code = __xar_m.code;
        const detail = __xar_m.detail;
        if ((code === 0n)) {
          const st1 = gcShutdown(st, detail);
          gcClosedLoop(st1);
          return null;
        } else {
          return gcFatal(st, code, detail);
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, reader)) {
          const st1 = gcShutdown(st, "connection closed");
          gcClosedLoop(st1);
          return null;
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcOpen")) {
        const path = __xar_m.path;
        const md = __xar_m.md;
        const tmo = __xar_m.timeoutMs;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return gcOnOpen(st, path, md, tmo, replyTo, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcSend")) {
        const sid = __xar_m.sid;
        const payload = __xar_m.payload;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return gcOnSend(st, sid, payload, replyTo, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcSendCancel")) {
        const sid = __xar_m.sid;
        const tok = __xar_m.tok;
        return gcOnSendCancel(st, sid, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcCloseSend")) {
        const sid = __xar_m.sid;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return gcOnCloseSend(st, sid, replyTo, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcCloseSendCancel")) {
        const sid = __xar_m.sid;
        const tok = __xar_m.tok;
        return gcOnCloseSendCancel(st, sid, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcRecv")) {
        const sid = __xar_m.sid;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return gcOnRecv(st, sid, replyTo, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcRecvCancel")) {
        const sid = __xar_m.sid;
        const tok = __xar_m.tok;
        return gcOnRecvCancel(st, sid, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcCancel")) {
        const sid = __xar_m.sid;
        return gcOnCancel(st, sid);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcFinish")) {
        const sid = __xar_m.sid;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return gcOnFinish(st, sid, replyTo, tok);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcClose")) {
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        const st1 = gcPush(st, h2.acrH2FrameGoaway(0n, 0n, "client close"));
        gcFlush(st1);
        const ok = gt.trClose(gcconnTr(st1));
        gcFailStreams(st1, mapKeys(gcconnStreams(st1)), 0n, 14n, "client closed");
        gt.grpcSend(replyTo, GcBoolRes(tok, ok));
        return null;
      }
      return null;
    }
  }

  /** Main coordinator loop for a streaming gRPC client connection. */
  // local
  /** @caps (!io !actors !try) */
  function gcLoop(st: GcConn, reader: Pid<GcReadAck>): string {
    const now = net.acrMonotonicNs();
    const s0 = gcDrain(gcExpireDue(st, mapKeys(gcconnStreams(st)), now));
    if ((!al_truthy(gcFlush(s0)))) {
      gcShutdown(s0, "write failed");
      return sym("write-failed");
    } else {
      const s1 = gcconnWithWbuf(s0, null);
      const until = gcNextDeadline(gcconnStreams(s1), mapKeys(gcconnStreams(s1)), 0n);
      const r = gcHandleMsg(s1, reader, until);
      if ((r === null)) {
        return sym("closed");
      } else {
        return gcLoop(r, reader);
      }
    }
  }

  /** Start a streaming client coordinator over transport tr. */
  // local
  /** @caps (!io !actors !try) */
  function gcStartConn(tr: h2.H2transport, ctl: Pid<gt.Grpctlsctl> | null, scheme: string, auth: string, cipher: bigint, alpn: string, peerCert: string, maxRecv: bigint, maxSend: bigint): GrpcStreamConn | null {
    const initWire = (h2.acrH2Preface() + h2.acrH2FrameSettings([cons(2n, 0n), cons(4n, gcStreamWin()), cons(5n, 16384n), cons(6n, 65536n)]) + h2.acrH2FrameWindowUpdate(0n, al_wrap((gcConnWin() - 65535n))));
    const mr = ((maxRecv > 0n) ? gc.imin(maxRecv, 16777216n) : 4194304n);
    const ms = ((maxSend > 0n) ? gc.imin(maxSend, 16777216n) : 4194304n);
    if ((!(al_truthy(gt.trWriteAll(tr, initWire, 10000n))))) {
      gt.trClose(tr);
      return null;
    } else {
      const coord = spawn(
        (() => {
          const me: Pid<GcMsg> = self();
          const reader: Pid<GcReadAck> = spawn(
            (() => {
              monitor(me);
              gt.trWatch(tr);
              return gcReaderLoop(tr, "", 0n, me);
            }),
            null
          );
          const st = makeGcconn(
            tr,
            scheme,
            auth,
            h2.acrH2HpackNew(4096n),
            h2.acrH2HpackNew(4096n),
            new Map(),
            1n,
            0n,
            null,
            null,
            gcConnWin(),
            0n,
            65535n,
            65535n,
            16384n,
            100n,
            null,
            null,
            0n,
            mr,
            ms,
            null
          );
          monitor(reader);
          return gcLoop(st, reader);
        }),
        null
      );
      return makeGrpcstreamconn(coord, tr, ctl, auth, cipher, alpn, peerCert);
    }
  }

  /** Connect a cleartext h2c streaming gRPC client with explicit message size bounds. */
  /** @caps (!io !actors !try) */
  export function grpcStreamConnectOpts(host: string, port: bigint, maxRecv: bigint, maxSend: bigint): GrpcStreamConn | null {
    const fd = net.acrTcpConnectOpt(host, port, 10000n);
    if ((fd === null)) {
      return null;
    } else {
      return gcStartConn(h2.h2tcptransport(fd), null, "http", (host + ":" + al_str(port)), 0n, "", "", maxRecv, maxSend);
    }
  }

  /** Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds. */
  /** @caps (!io !actors !try) */
  export function grpcStreamConnect(host: string, port: bigint): GrpcStreamConn | null {
    return grpcStreamConnectOpts(host, port, 4194304n, 4194304n);
  }

  /** Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds. */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcStreamConnectTlsOpts(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>, maxRecv: bigint, maxSend: bigint): GrpcStreamConn | null {
    const link = grpcH2ConnectTls(host, port, sni, opts);
    if ((link === null)) {
      return null;
    } else {
      const auth = (((al_len(sni) > 0n) ? sni : host) + ":" + al_str(port));
      return gcStartConn(grpctlslinkTransport(link), grpctlslinkCtl(link), "https", auth, grpctlslinkCipher(link), grpctlslinkAlpn(link), grpctlslinkPeerCert(link), maxRecv, maxSend);
    }
  }

  /** Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds. */
  /** @caps (!io !fs-ro !actors !try) */
  export function grpcStreamConnectTls(host: string, port: bigint, sni: string, opts: ReadonlyMap<string, string>): GrpcStreamConn | null {
    return grpcStreamConnectTlsOpts(host, port, sni, opts, 4194304n, 4194304n);
  }

  /** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
  // local
  /** @caps !actors */
  function __acr_rt_pid_alive<M>(p: Pid<M>): boolean {
    const _s = self();
    if (al_eq(p, _s)) {
      return true;
    } else {
      return pidp(p);
    }
  }

  /** Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors). */
  // local
  /** @caps !actors */
  function awaitGcReply(coord: Pid<GcMsg>, tok: bigint, slice: bigint, rem: bigint): GcReply | null {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcOpenRes")) {
          const t0 = __xar_m.tok;
          const s = __xar_m.sid;
          if ((t0 === tok)) {
            return GcOpenRes(t0, s);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcBoolRes")) {
          const t0 = __xar_m.tok;
          const ok = __xar_m.ok;
          if ((t0 === tok)) {
            return GcBoolRes(t0, ok);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcRecvRes")) {
          const t0 = __xar_m.tok;
          const item = __xar_m.item;
          if ((t0 === tok)) {
            return GcRecvRes(t0, item);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcFinishRes")) {
          const t0 = __xar_m.tok;
          const resp = __xar_m.resp;
          if ((t0 === tok)) {
            return GcFinishRes(t0, resp);
          }
        }
        return null;
      }
    })();
    if ((!(got === null))) {
      return got;
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(__acr_rt_pid_alive(coord))) {
      return awaitGcReply(coord, tok, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      return awaitGcReply(coord, tok, 0n, 0n);
    }
  }

  /** Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid. */
  // local
  /** @caps (!io !actors) */
  function openStreamImpl(conn: GrpcStreamConn, service: string, method: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcClientStream | null {
    const coord = grpcstreamconnCoord(conn);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return null;
    } else {
      const path = ("/" + service + "/" + method);
      const tok = net.acrMonotonicNs();
      const deadline = ((timeoutMs > 0n) ? al_wrap((tok + al_wrap((gc.imin(timeoutMs, 86400000n) * 1000000n)))) : 0n);
      const me: Pid<GcReply> = self();
      send(coord, GcOpen(path, md, timeoutMs, me, tok));
      const sid = (() => {
        const __xar_m = awaitGcReply(coord, tok, 25n, 10000n);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcOpenRes")) {
          const s = __xar_m.sid;
          return s;
        }
        return -1n;
      })();
      if ((sid < 0n)) {
        return null;
      } else {
        return makeGrpcclientstream(coord, sid, deadline);
      }
    }
  }

  /** Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened. */
  /** @caps (!io !actors) */
  export function grpcOpenBidi(conn: GrpcStreamConn, service: string, method: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcClientStream | null {
    return openStreamImpl(conn, service, method, md, timeoutMs);
  }

  /** Open a client-streaming RPC on conn; returns nil if the stream cannot be opened. */
  /** @caps (!io !actors) */
  export function grpcOpenClientStream(conn: GrpcStreamConn, service: string, method: string, md: ReadonlyMap<string, string>, timeoutMs: bigint): GrpcClientStream | null {
    return openStreamImpl(conn, service, method, md, timeoutMs);
  }

  /** Remaining wait budget in ms for a client stream operation (clamped to cap-ms). */
  // local
  /** @caps !io */
  function streamWaitMs(cs: GrpcClientStream, capMs: bigint): bigint {
    const d = grpcclientstreamDeadline(cs);
    if ((d > 0n)) {
      return gc.imin(capMs, al_wrap((gc.msUntil(d, net.acrMonotonicNs()) + 2000n)));
    } else {
      return capMs;
    }
  }

  /** Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed. */
  /** @caps (!io !actors) */
  export function grpcClientSend(cs: GrpcClientStream, payload: string): boolean {
    const coord = grpcclientstreamCoord(cs);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return null;
    } else {
      const sid = grpcclientstreamSid(cs);
      const tok = net.acrMonotonicNs();
      const me: Pid<GcReply> = self();
      const wait = streamWaitMs(cs, 60000n);
      send(coord, GcSend(sid, payload, me, tok));
      const __xar_m = awaitGcReply(coord, tok, 25n, wait);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcBoolRes")) {
        const ok = __xar_m.ok;
        return ok;
      }
      if (al_truthy(__acr_rt_pid_alive(coord))) {
        send(coord, GcSendCancel(sid, tok));
      }
      return null;
    }
  }

  /** Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages. */
  /** @caps (!io !actors) */
  export function grpcClientCloseSend(cs: GrpcClientStream): boolean {
    const coord = grpcclientstreamCoord(cs);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return null;
    } else {
      const sid = grpcclientstreamSid(cs);
      const tok = net.acrMonotonicNs();
      const me: Pid<GcReply> = self();
      const wait = streamWaitMs(cs, 30000n);
      send(coord, GcCloseSend(sid, me, tok));
      const __xar_m = awaitGcReply(coord, tok, 25n, wait);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcBoolRes")) {
        const ok = __xar_m.ok;
        return ok;
      }
      if (al_truthy(__acr_rt_pid_alive(coord))) {
        send(coord, GcCloseSendCancel(sid, tok));
      }
      return null;
    }
  }

  /** Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms. */
  /** @caps (!io !actors) */
  export function grpcClientRecvTimeout(cs: GrpcClientStream, timeoutMs: bigint): GrpcRecvItem {
    const coord = grpcclientstreamCoord(cs);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return GrpcRecvErr(14n, "connection closed");
    } else {
      const sid = grpcclientstreamSid(cs);
      const tok = net.acrMonotonicNs();
      const me: Pid<GcReply> = self();
      const wait = ((timeoutMs > 0n) ? timeoutMs : streamWaitMs(cs, 60000n));
      send(coord, GcRecv(sid, me, tok));
      const __xar_m = awaitGcReply(coord, tok, 25n, wait);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcRecvRes")) {
        const item = __xar_m.item;
        return item;
      }
      if (al_truthy(__acr_rt_pid_alive(coord))) {
        send(coord, GcRecvCancel(sid, tok));
        return GrpcRecvErr(4n, "recv timeout");
      } else {
        return GrpcRecvErr(14n, "connection closed");
      }
    }
  }

  /** Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline. */
  /** @caps (!io !actors) */
  export function grpcClientRecv(cs: GrpcClientStream): GrpcRecvItem {
    return grpcClientRecvTimeout(cs, 0n);
  }

  /** Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL). */
  /** @caps !actors */
  export function grpcClientCancel(cs: GrpcClientStream): boolean {
    send(grpcclientstreamCoord(cs), GcCancel(grpcclientstreamSid(cs)));
    return true;
  }

  /** Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages. */
  /** @caps (!io !actors) */
  export function grpcClientFinish(cs: GrpcClientStream): GrpcStreamResponse {
    const coord = grpcclientstreamCoord(cs);
    if ((!al_truthy(__acr_rt_pid_alive(coord)))) {
      return streamErr(14n, "connection closed");
    } else {
      const tok = net.acrMonotonicNs();
      const me: Pid<GcReply> = self();
      const wait = streamWaitMs(cs, 60000n);
      send(coord, GcFinish(grpcclientstreamSid(cs), me, tok));
      const __xar_m = awaitGcReply(coord, tok, 25n, wait);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcFinishRes")) {
        const resp = __xar_m.resp;
        return resp;
      }
      if (al_truthy(__acr_rt_pid_alive(coord))) {
        return streamErr(4n, "deadline exceeded");
      } else {
        return streamErr(14n, "connection closed");
      }
    }
  }

  /** Rotate TLS sending keys on a streaming client connection; nil on h2c. */
  /** @caps !actors */
  export function grpcStreamRekey(conn: GrpcStreamConn, requestPeer: boolean): boolean {
    const ctl = grpcstreamconnCtl(conn);
    if ((ctl === null)) {
      return null;
    } else {
      return grpcH2TlsRekey(ctl, requestPeer);
    }
  }

  /** Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure. */
  /** @caps (!io !actors !try) */
  export function grpcStreamClose(conn: GrpcStreamConn): boolean {
    const coord = grpcstreamconnCoord(conn);
    const tok = net.acrMonotonicNs();
    const me: Pid<GcReply> = self();
    monitor(coord);
    {
      const __xar_m = grpcstreamconnTransport(conn);
      if (false) {
        null;
      } else if (false) {
        monitor(writer);
      }
    }
    send(coord, GcClose(me, tok));
    const ok = (() => {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GcBoolRes")) {
          const t0 = __xar_m.tok;
          const r = __xar_m.ok;
          if ((t0 === tok)) {
            {
              const __xar_msg_2 = recvTimeout(5000n); // recv-match
              if (__xar_msg_2 === null) {
                null;
              } else {
                const __xar_m_2 = __xar_msg_2[1];
                if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                  ((p) => al_equal(p, coord))(head(tail(__xar_m_2))))) {
                  const p = head(tail(__xar_m_2));
                  true;
                }
              }
            }
            return r;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, coord)) {
            return null;
          }
        }
        return null;
      }
    })();
    const __xar_m = grpcstreamconnTransport(conn);
    if (false) {
      return ok;
    }
    if (false) {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m_2 = __xar_msg[1];
        if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
          const p = head(tail(__xar_m_2));
          const reason = head(tail(tail(__xar_m_2)));
          if (al_equal(p, writer)) {
            return (al_truthy(ok) ? (al_eq(reason, sym("normal")) || al_eq(reason, sym("noproc"))) : null);
          }
        }
        return null;
      }
    }
    return null;
  }

  /** Messages handled by the server manager actor that owns every live connection. */
  export type GsMgrMsg = { tag: "GsMgrAccept"; tr: h2.H2transport; peerCert: string; acceptor: Pid<GsAcceptAck>; deadline: bigint } | { tag: "GsMgrAcceptorDone" } | { tag: "GsMgrStop"; replyTo: Pid<GsMgrReply> };
  export function GsMgrAccept(tr: h2.H2transport, peerCert: string, acceptor: Pid<GsAcceptAck>, deadline: bigint): GsMgrMsg { return { tag: "GsMgrAccept", tr, peerCert, acceptor, deadline }; }
  export function GsMgrAcceptorDone(): GsMgrMsg { return { tag: "GsMgrAcceptorDone" }; }
  export function GsMgrStop(replyTo: Pid<GsMgrReply>): GsMgrMsg { return { tag: "GsMgrStop", replyTo }; }

  /** Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close. */
  export type GsPoolMsg = { tag: "GsHsDone"; acceptor: Pid<GsAcceptAck> };
  export function GsHsDone(acceptor: Pid<GsAcceptAck>): GsPoolMsg { return { tag: "GsHsDone", acceptor }; }

  /** Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout. */
  export type GsAcceptAck = { tag: "GsAcceptAcked"; deadline: bigint; owned: boolean };
  export function GsAcceptAcked(deadline: bigint, owned: boolean): GsAcceptAck { return { tag: "GsAcceptAcked", deadline, owned }; }

  /** Reply from the server manager once shutdown completed. */
  export type GsMgrReply = { tag: "GsMgrStopped"; ok: boolean };
  export function GsMgrStopped(ok: boolean): GsMgrReply { return { tag: "GsMgrStopped", ok }; }

  /** In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns. */
  export type GsHs = ReadonlyMap<Pid<GsAcceptAck>, bigint>;

  /** Transfer a transport only after acknowledged admission; otherwise close it here. */
  // local
  /** @caps (!io !actors !try) */
  function gsHandoff(mgr: Pid<GsMgrMsg>, tr: h2.H2transport, pc: string): boolean {
    const deadline = al_wrap((net.acrMonotonicNs() + 1000000000n));
    if ((al_truthy(gt.grpcSend(mgr, GsMgrAccept(tr, pc, self(), deadline))) &&
      al_truthy((() => {
        const __xar_msg = recv(); // recv-match
        if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "GsAcceptAcked")) {
          const d = __xar_msg.deadline;
          const owned = __xar_msg.owned;
          if ((d === deadline)) {
            return owned;
          }
        }
        if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
          const p = head(tail(__xar_msg));
          if (al_equal(p, mgr)) {
            return null;
          }
        }
        return null;
      })()))) {
      return true;
    } else {
      gt.trClose(tr);
      return null;
    }
  }

  /** One TLS handshake actor: run the parsed server profile (ALPN h2 enforced) on one accepted socket. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function gsTlsHsOne(fd: bigint, cfg: tls.Tlsservercfg, tmo: bigint, mgr: Pid<GsMgrMsg>, lp: Pid<GsPoolMsg>): string {
    const link = grpcTlsLink(tls.acrTlsAcceptFdOpts(fd, cfg, tmo));
    const me: Pid<GsAcceptAck> = self();
    gt.grpcSend(lp, GsHsDone(me));
    if ((link === null)) {
      return sym("failed");
    } else {
      gsHandoff(mgr, grpctlslinkTransport(link), grpctlslinkPeerCert(link));
      return sym("accepted");
    }
  }

  /** Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors. */
  // local
  /** @caps (!io !actors) */
  function gsHsReap(hs: GsHs): GsHs {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return hs;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsHsDone")) {
        const a = __xar_m.acceptor;
        return gsHsReap(mapDel(hs, a));
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const a = head(tail(__xar_m));
        if (hs.has(a)) {
          net.acrTcpClose((hs.get(a) ?? null));
        }
        return gsHsReap(mapDel(hs, a));
      }
      return null;
    }
  }

  /** Close every in-flight handshake socket so a stopping server never waits for slow clients. */
  // local
  /** @caps !io */
  function gsHsCancel(hs: GsHs, ks: readonly Pid<GsAcceptAck>[]): boolean {
    if ((ks === null)) {
      return true;
    } else {
      net.acrTcpClose((hs.get(head(ks)) ?? null));
      return gsHsCancel(hs, tail(ks));
    }
  }

  /** Wait (bounded by until) for cancelled handshake actors to report or exit. */
  // local
  /** @caps (!io !actors) */
  function gsHsDrain(hs: GsHs, until: bigint): boolean {
    const left = gc.msUntil(until, net.acrMonotonicNs());
    if (((al_len(hs) === 0n) || (left === 0n))) {
      return al_bool((al_len(hs) === 0n));
    } else {
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        return gsHsDrain(hs, until);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "GsHsDone")) {
          const a = __xar_m.acceptor;
          return gsHsDrain(mapDel(hs, a), until);
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const a = head(tail(__xar_m));
          return gsHsDrain(mapDel(hs, a), until);
        }
        return null;
      }
    }
  }

  /** TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256). */
  /** @caps (!io !fs-ro !actors !try) */
  export function gsTlsAcceptLoop(lfd: bigint, cfg: tls.Tlsservercfg, tmo: bigint, mgr: Pid<GsMgrMsg>, hs: GsHs): string {
    const fd = net.acrTcpAcceptOpt(lfd, -1n);
    const hs1 = gsHsReap(hs);
    if ((!(fd === null))) {
      if ((al_len(hs1) >= 256n)) {
        net.acrTcpClose(fd);
        return gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs1);
      } else {
        const lp: Pid<GsPoolMsg> = self();
        const a: Pid<GsAcceptAck> = spawn(
          (() => {
            monitor(mgr);
            return gsTlsHsOne(fd, cfg, tmo, mgr, lp);
          }),
          null
        );
        monitor(a);
        return gsTlsAcceptLoop(lfd, cfg, tmo, mgr, mapPut(hs1, a, fd));
      }
    } else if ((net.acrTcpReadOpt(lfd, 0n, 0n) === null)) {
      gsHsCancel(hs1, mapKeys(hs1));
      gsHsDrain(hs1, al_wrap((net.acrMonotonicNs() + 2000000000n)));
      gt.grpcSend(mgr, GsMgrAcceptorDone());
      return sym("stopped");
    } else {
      {
        const __xar_msg = recvTimeout(20n); // recv-match
        if (__xar_msg === null) {
          null;
        } else {
        }
      }
      return gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs1);
    }
  }

  /** Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes. */
  /** @caps (!io !actors !try) */
  export function gsTcpAcceptLoop(lfd: bigint, mgr: Pid<GsMgrMsg>): string {
    const fd = net.acrTcpAcceptOpt(lfd, -1n);
    if ((!(fd === null))) {
      gsHandoff(mgr, h2.h2tcptransport(fd), "");
      return gsTcpAcceptLoop(lfd, mgr);
    } else if ((net.acrTcpReadOpt(lfd, 0n, 0n) === null)) {
      gt.grpcSend(mgr, GsMgrAcceptorDone());
      return sym("stopped");
    } else {
      {
        const __xar_msg = recvTimeout(20n); // recv-match
        if (__xar_msg === null) {
          null;
        } else {
        }
      }
      return gsTcpAcceptLoop(lfd, mgr);
    }
  }

}

