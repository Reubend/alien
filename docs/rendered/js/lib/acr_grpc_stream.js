// [Alien pure view (js) | 125 fns, 22 structs | 74 effectful]
// effects: spawn=4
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
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_grpc_stream

// export: grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcfeedres, grpcfeedres-buf, grpcfeedres-msgs, grpcfeedres-err, grpcinput, grpc-input-empty, grpc-input-pending-p, grpc-feed-frames, grpc-msgs-bytes, msgqueue, make-msgqueue, msgqueue-front, msgqueue-back, msgqueue-count, msgqueue-bytes, mq-empty, mq-empty-p, mq-push-one, mq-push-list, mq-pop, mq-peek, mq-to-list, mq-pressure-bytes, mq-max-queued-msgs, grpc-max-conn-buf, grpc-in-buffered, grpc-buf-sub, grpc-tls-link, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-status-name-impl, grpc-code-impl, gs-decode-frame-impl, gs-write-loop-impl, tls-opts-ok-impl, gs-hs-ms-impl, gsreadframe, gsrfok, gsrferr, gsrfeof, gs-read-frame-step, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcclient, make-grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpc-connect-impl, grpc-connect-tls-impl, grpc-call-raw-impl, grpc-call-stream-impl, grpc-call-impl, grpc-rekey-impl, grpc-close-impl, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, gsmgrmsg, gsmgraccept, gsmgracceptordone, gsmgrstop, gspoolmsg, gshsdone, gsacceptack, gsacceptacked, gsmgrreply, gsmgrstopped, gs-tcp-accept-loop, gs-tls-accept-loop

// import acr_net as net

// import acr_h2 as h2

// import acr_h2_hpack as hp

// import acr_h2_conn as h2c

// import acr_tls as tls

// import acr_proto as pb

// import acr_supervisor as sup

// import result

// import acr_grpc_codec as gc

// import acr_grpc_tls as gt

/**
 * An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
 * and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
 */
class AcrGrpcStream__GrpcTlsLink {
  constructor(transport, ctl, cipher, alpn, peerCert) {
    this.transport = transport;
    this.ctl = ctl;
    this.cipher = cipher;
    this.alpn = alpn;
    this.peerCert = peerCert;
    Object.freeze(this);
  }
}

/**
 * Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
 * initial response headers, and trailers.
 */
class AcrGrpcStream__GrpcResponse {
  constructor(status, message, payload, headers, trailers) {
    this.status = status;
    this.message = message;
    this.payload = payload;
    this.headers = headers;
    this.trailers = trailers;
    Object.freeze(this);
  }
}

/** A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2. */
class AcrGrpcStream__GrpcClient {
  constructor(h2, transport, ctl, authority, cipher, alpn, peerCert) {
    this.h2 = h2;
    this.transport = transport;
    this.ctl = ctl;
    this.authority = authority;
    this.cipher = cipher;
    this.alpn = alpn;
    this.peerCert = peerCert;
    Object.freeze(this);
  }
}

/** Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16. */
/** @param {bigint} code @returns {string} */
function acr_grpc_stream__grpcStatusNameImpl(code) {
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
/** @param {readonly string[]} names @param {string} name @param {bigint} i @returns {bigint} */
function acr_grpc_stream__codeIndex(names, name, i) {
  if ((names === null)) {
    return -1n;
  } else if (al_eq(head(names), name)) {
    return i;
  } else {
    return acr_grpc_stream__codeIndex(tail(names), name, al_wrap((i + 1n)));
  }
}

/** Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown. */
/** @param {string} name @returns {bigint} */
function acr_grpc_stream__grpcCodeImpl(name) {
  return acr_grpc_stream__codeIndex([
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
/** @param {string} buf @returns {h2.H2framedecoderes} */
function acr_grpc_stream__gsDecodeFrameImpl(buf) {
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
/** @typedef {{ tag: "AcrGrpcStream__GsRfOk", frame: h2.H2frame, buf: string, off: bigint } | { tag: "AcrGrpcStream__GsRfErr", code: bigint, detail: string } | { tag: "AcrGrpcStream__GsRfEof" }} AcrGrpcStream__GsReadFrame */
/** @param {h2.H2frame} frame @param {string} buf @param {bigint} off @returns {AcrGrpcStream__GsReadFrame} */
function AcrGrpcStream__GsRfOk(frame, buf, off) { return { tag: "AcrGrpcStream__GsRfOk", frame, buf, off }; }
/** @param {bigint} code @param {string} detail @returns {AcrGrpcStream__GsReadFrame} */
function AcrGrpcStream__GsRfErr(code, detail) { return { tag: "AcrGrpcStream__GsRfErr", code, detail }; }
/** @returns {AcrGrpcStream__GsReadFrame} */
function AcrGrpcStream__GsRfEof() { return { tag: "AcrGrpcStream__GsRfEof" }; }

/** Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF. */
// local
/** @param {h2.H2transport} tr @param {readonly string[]} chunks @param {bigint} got @param {bigint} need @caps (!io !actors !try) @returns {(string | null)} */
function acr_grpc_stream__gsGatherAtLeast(tr, chunks, got, need) {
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
      return acr_grpc_stream__gsGatherAtLeast(tr, cons(chunk, chunks), al_wrap((got + al_len(chunk))), need);
    }
  }
}

/**
 * Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
 * compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
 */
/** @param {h2.H2transport} tr @param {string} buf @param {bigint} off @caps (!io !actors !try) @returns {AcrGrpcStream__GsReadFrame} */
function acr_grpc_stream__gsReadFrameStep(tr, buf, off) {
  const blen = al_len(buf);
  const avail = al_wrap((blen - off));
  if ((avail < 9n)) {
    const nb = acr_grpc_stream__gsGatherAtLeast(tr, ((avail === 0n) ? null : [((off === 0n) ? buf : al_sub(buf, off, blen))]), avail, 9n);
    if ((nb === null)) {
      return AcrGrpcStream__GsRfEof();
    } else {
      return acr_grpc_stream__gsReadFrameStep(tr, nb, 0n);
    }
  } else {
    const plen = hp.readU24Be(buf, off);
    const ftype = al_at(buf, al_wrap((off + 3n)));
    const flags = al_at(buf, al_wrap((off + 4n)));
    const sid = hp.readU31Be(buf, al_wrap((off + 5n)));
    if ((plen > 16384n)) {
      return AcrGrpcStream__GsRfErr(6n, "frame length exceeds SETTINGS_MAX_FRAME_SIZE");
    } else {
      const need = al_wrap((9n + plen));
      if ((avail < need)) {
        const nb = acr_grpc_stream__gsGatherAtLeast(tr, [((off === 0n) ? buf : al_sub(buf, off, blen))], avail, need);
        if ((nb === null)) {
          return AcrGrpcStream__GsRfEof();
        } else {
          return acr_grpc_stream__gsReadFrameStep(tr, nb, 0n);
        }
      } else {
        const pstart = al_wrap((off + 9n));
        const next = al_wrap((off + need));
        const payload = ((plen === 0n) ? "" : al_sub(buf, pstart, next));
        const nbuf = ((next === blen) ? "" : buf);
        const noff = ((next === blen) ? 0n : next);
        const frame = h2.makeH2frame(ftype, flags, sid, payload);
        if (((ftype === 8n) && (plen === 4n) && (hp.readU31Be(payload, 0n) === 0n))) {
          return AcrGrpcStream__GsRfOk(frame, nbuf, noff);
        } else {
          const __xar_t18_tmp807 = hp.validateH2Frame(frame);
          if ((__xar_t18_tmp807 === null)) {
            return AcrGrpcStream__GsRfOk(frame, nbuf, noff);
          } else {
            const verr = __xar_t18_tmp807;
            return AcrGrpcStream__GsRfErr(head(verr), tail(verr));
          }
        }
      }
    }
  }
}

/** Write data from off in 256 KiB chunks, each under its own ms budget. */
/** @param {h2.H2transport} tr @param {string} data @param {bigint} off @param {bigint} ms @caps (!io !actors !try) @returns {boolean} */
function acr_grpc_stream__gsWriteLoopImpl(tr, data, off, ms) {
  if ((off >= al_len(data))) {
    return true;
  } else {
    const end = gc.imin(al_len(data), al_wrap((off + 262144n)));
    return (
      al_truthy(gt.trWriteAll(tr, al_sub(data, off, end), ms))
        ? acr_grpc_stream__gsWriteLoopImpl(tr, data, end, ms)
        : null
    );
  }
}

/** True for a TLS option value naming a supported key kind and cipher preference. */
/** @param {string} key @param {string} certDer @param {ReadonlyMap<string, string>} topts @returns {boolean} */
function acr_grpc_stream__tlsOptsOkImpl(key, certDer, topts) {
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
/** @param {ReadonlyMap<string, string>} topts @param {bigint} dflt @returns {bigint} */
function acr_grpc_stream__gsHsMsImpl(topts, dflt) {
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
class AcrGrpcStream__GrpcStreamResponse {
  constructor(status, message, messages, headers, trailers) {
    this.status = status;
    this.message = message;
    this.messages = messages;
    this.headers = headers;
    this.trailers = trailers;
    Object.freeze(this);
  }
}

/** One item received incrementally from a server or client gRPC stream. */
/** @typedef {{ tag: "AcrGrpcStream__GrpcRecvMsg", payload: string } | { tag: "AcrGrpcStream__GrpcRecvEof" } | { tag: "AcrGrpcStream__GrpcRecvErr", code: bigint, detail: string }} AcrGrpcStream__GrpcRecvItem */
/** @param {string} payload @returns {AcrGrpcStream__GrpcRecvItem} */
function AcrGrpcStream__GrpcRecvMsg(payload) { return { tag: "AcrGrpcStream__GrpcRecvMsg", payload }; }
/** @returns {AcrGrpcStream__GrpcRecvItem} */
function AcrGrpcStream__GrpcRecvEof() { return { tag: "AcrGrpcStream__GrpcRecvEof" }; }
/** @param {bigint} code @param {string} detail @returns {AcrGrpcStream__GrpcRecvItem} */
function AcrGrpcStream__GrpcRecvErr(code, detail) { return { tag: "AcrGrpcStream__GrpcRecvErr", code, detail }; }

/** Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches. */
class AcrGrpcStream__GrpcInput {
  constructor(prefix, size, buffered, blocks, tail, tailBytes) {
    this.prefix = prefix;
    this.size = size;
    this.buffered = buffered;
    this.blocks = blocks;
    this.tail = tail;
    this.tailBytes = tailBytes;
    Object.freeze(this);
  }
}

/** Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder. */
class AcrGrpcStream__GrpcFeedRes {
  constructor(buf, msgs, err) {
    this.buf = buf;
    this.msgs = msgs;
    this.err = err;
    Object.freeze(this);
  }
}

/** Sum of byte lengths across a list of decoded messages. */
/** @param {readonly string[]} msgs @param {bigint} acc @returns {bigint} */
function acr_grpc_stream__grpcMsgsBytes(msgs, acc) {
  if ((msgs === null)) {
    return acc;
  } else {
    return acr_grpc_stream__grpcMsgsBytes(tail(msgs), al_wrap((acc + al_len(head(msgs)))));
  }
}

/** O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes. */
class AcrGrpcStream__MsgQueue {
  constructor(front, back, count, bytes) {
    this.front = front;
    this.back = back;
    this.count = count;
    this.bytes = bytes;
    Object.freeze(this);
  }
}

/** Construct an empty MsgQueue. */
/** @returns {AcrGrpcStream__MsgQueue} */
function acr_grpc_stream__mqEmpty() {
  return acr_grpc_stream__makeMsgqueue(null, null, 0n, 0n);
}

/** True when MsgQueue q holds no messages. */
/** @param {AcrGrpcStream__MsgQueue} q @returns {boolean} */
function acr_grpc_stream__mqEmptyP(q) {
  return al_bool((acr_grpc_stream__msgqueueCount(q) === 0n));
}

/** Push one message onto the back of q in O(1). */
/** @param {AcrGrpcStream__MsgQueue} q @param {string} m @returns {AcrGrpcStream__MsgQueue} */
function acr_grpc_stream__mqPushOne(q, m) {
  return acr_grpc_stream__makeMsgqueue(
    acr_grpc_stream__msgqueueFront(q),
    cons(m, acr_grpc_stream__msgqueueBack(q)),
    al_wrap((acr_grpc_stream__msgqueueCount(q) + 1n)),
    al_wrap((acr_grpc_stream__msgqueueBytes(q) + al_len(m)))
  );
}

/** Push a list of newly decoded messages (in chronological order) onto q in O(k). */
/** @param {AcrGrpcStream__MsgQueue} q @param {readonly string[]} ms @returns {AcrGrpcStream__MsgQueue} */
function acr_grpc_stream__mqPushList(q, ms) {
  if ((ms === null)) {
    return q;
  } else {
    return acr_grpc_stream__mqPushList(acr_grpc_stream__mqPushOne(q, head(ms)), tail(ms));
  }
}

/** Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q). */
/** @param {AcrGrpcStream__MsgQueue} q @returns {[(string | null), AcrGrpcStream__MsgQueue]} */
function acr_grpc_stream__mqPop(q) {
  const fr = acr_grpc_stream__msgqueueFront(q);
  const bk = acr_grpc_stream__msgqueueBack(q);
  if ((!(fr === null))) {
    const m = head(fr);
    return cons(
      m,
      acr_grpc_stream__makeMsgqueue(
        tail(fr),
        bk,
        al_wrap((acr_grpc_stream__msgqueueCount(q) - 1n)),
        al_wrap((acr_grpc_stream__msgqueueBytes(q) - al_len(m)))
      )
    );
  } else if ((!(bk === null))) {
    const rev = reverse(bk);
    const m = head(rev);
    return cons(
      m,
      acr_grpc_stream__makeMsgqueue(
        tail(rev),
        null,
        al_wrap((acr_grpc_stream__msgqueueCount(q) - 1n)),
        al_wrap((acr_grpc_stream__msgqueueBytes(q) - al_len(m)))
      )
    );
  } else {
    return cons(null, q);
  }
}

/** Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q). */
/** @param {AcrGrpcStream__MsgQueue} q @returns {[(string | null), AcrGrpcStream__MsgQueue]} */
function acr_grpc_stream__mqPeek(q) {
  const fr = acr_grpc_stream__msgqueueFront(q);
  const bk = acr_grpc_stream__msgqueueBack(q);
  if ((!(fr === null))) {
    return cons(head(fr), q);
  } else if ((!(bk === null))) {
    const rev = reverse(bk);
    return cons(
      head(rev),
      acr_grpc_stream__makeMsgqueue(
        rev,
        null,
        acr_grpc_stream__msgqueueCount(q),
        acr_grpc_stream__msgqueueBytes(q)
      )
    );
  } else {
    return cons(null, q);
  }
}

/** Materialize all queued messages in FIFO order. */
/** @param {AcrGrpcStream__MsgQueue} q @returns {readonly string[]} */
function acr_grpc_stream__mqToList(q) {
  return append(acr_grpc_stream__msgqueueFront(q), reverse(acr_grpc_stream__msgqueueBack(q)));
}

/** Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead. */
/** @param {AcrGrpcStream__MsgQueue} q @returns {bigint} */
function acr_grpc_stream__mqPressureBytes(q) {
  return al_wrap((acr_grpc_stream__msgqueueBytes(q) + al_wrap((acr_grpc_stream__msgqueueCount(q) * 64n))));
}

/** Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld. */
/** @returns {bigint} */
function acr_grpc_stream__mqMaxQueuedMsgs() {
  return 4096n;
}

/** Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2). */
/** @returns {bigint} */
function acr_grpc_stream__grpcMaxConnBuf() {
  return 16777216n;
}

/** Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead). */
/** @param {AcrGrpcStream__GrpcInput} buf @param {AcrGrpcStream__MsgQueue} mq @returns {bigint} */
function acr_grpc_stream__grpcInBuffered(buf, mq) {
  return al_wrap((al_wrap((al_len(acr_grpc_stream__grpcinputPrefix(buf)) + acr_grpc_stream__grpcinputBuffered(buf))) + al_wrap((acr_grpc_stream__msgqueueBytes(mq) + al_wrap((acr_grpc_stream__msgqueueCount(mq) * 64n))))));
}

/** Subtract released bytes from a connection buffer counter, clamping at zero. */
/** @param {bigint} cur @param {bigint} delta @returns {bigint} */
function acr_grpc_stream__grpcBufSub(cur, delta) {
  const n = al_wrap((cur - delta));
  if ((n > 0n)) {
    return n;
  } else {
    return 0n;
  }
}

/** Start at a message boundary with no retained bytes. */
/** @returns {AcrGrpcStream__GrpcInput} */
function acr_grpc_stream__grpcInputEmpty() {
  return acr_grpc_stream__makeGrpcinput("", -1n, 0n, null, null, 0n);
}

/** True for an unfinished prefix or payload (including a parsed prefix with no payload yet). */
/** @param {AcrGrpcStream__GrpcInput} in_ @returns {boolean} */
function acr_grpc_stream__grpcInputPendingP(in_) {
  return (
    al_bool((acr_grpc_stream__grpcinputSize(in_) >= 0n)) ||
    al_bool((al_len(acr_grpc_stream__grpcinputPrefix(in_)) > 0n))
  );
}

/**
 * Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
 * 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
 */
// local
/** @param {AcrGrpcStream__GrpcInput} in_ @param {string} piece @returns {AcrGrpcStream__GrpcInput} */
function acr_grpc_stream__inputPush(in_, piece) {
  const tail_2 = acr_grpc_stream__grpcinputTail(in_);
  const blocks = acr_grpc_stream__grpcinputBlocks(in_);
  const pending = al_wrap((acr_grpc_stream__grpcinputTailBytes(in_) + al_len(piece)));
  const total = al_wrap((acr_grpc_stream__grpcinputBuffered(in_) + al_len(piece)));
  const size = acr_grpc_stream__grpcinputSize(in_);
  if ((pending < 4096n)) {
    return acr_grpc_stream__makeGrpcinput("", size, total, blocks, cons(piece, tail_2), pending);
  } else {
    const block = ((tail_2 === null) ? piece : bytesConcat(reverse(cons(piece, tail_2))));
    return acr_grpc_stream__makeGrpcinput("", size, total, cons(block, blocks), null, 0n);
  }
}

/** Flatten an entire payload once. Unfragmented messages need only the final slice. */
// local
/** @param {AcrGrpcStream__GrpcInput} in_ @param {string} last @returns {string} */
function acr_grpc_stream__inputFinish(in_, last) {
  const blocks = acr_grpc_stream__grpcinputBlocks(in_);
  const tail_2 = acr_grpc_stream__grpcinputTail(in_);
  if (((blocks === null) && (tail_2 === null))) {
    return last;
  } else {
    return bytesConcat(append(reverse(blocks), reverse(cons(last, tail_2))));
  }
}

/** Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments. */
// local
/** @param {AcrGrpcStream__GrpcInput} in_ @param {string} chunk @param {bigint} off @param {bigint} maxRecv @param {readonly string[]} acc @returns {AcrGrpcStream__GrpcFeedRes} */
function acr_grpc_stream__feedLoop(in_, chunk, off, maxRecv, acc) {
  const size = acr_grpc_stream__grpcinputSize(in_);
  const avail = al_wrap((al_len(chunk) - off));
  if ((avail === 0n)) {
    return acr_grpc_stream__makeGrpcfeedres(in_, reverse(acc), null);
  } else if ((size < 0n)) {
    const prefix = acr_grpc_stream__grpcinputPrefix(in_);
    const need = al_wrap((5n - al_len(prefix)));
    if ((avail < need)) {
      return acr_grpc_stream__makeGrpcfeedres(
        acr_grpc_stream__makeGrpcinput(
          (prefix + al_sub(chunk, off, al_len(chunk))),
          -1n,
          0n,
          null,
          null,
          0n
        ),
        reverse(acc),
        null
      );
    } else {
      const end = al_wrap((off + need));
      const buf = ((need === 5n) ? chunk : (prefix + al_sub(chunk, off, end)));
      const start = ((need === 5n) ? off : 0n);
      const mlen = gc.rdU32(buf, al_wrap((start + 1n)));
      if ((!(al_at(buf, start) === 0n))) {
        return acr_grpc_stream__makeGrpcfeedres(
          acr_grpc_stream__grpcInputEmpty(),
          reverse(acc),
          cons(13n, "compressed message without grpc-encoding")
        );
      } else if ((mlen > maxRecv)) {
        return acr_grpc_stream__makeGrpcfeedres(
          acr_grpc_stream__grpcInputEmpty(),
          reverse(acc),
          cons(8n, "message exceeds max receive message size")
        );
      } else if ((mlen === 0n)) {
        return acr_grpc_stream__feedLoop(acr_grpc_stream__grpcInputEmpty(), chunk, end, maxRecv, cons("", acc));
      } else {
        return acr_grpc_stream__feedLoop(acr_grpc_stream__makeGrpcinput("", mlen, 0n, null, null, 0n), chunk, end, maxRecv, acc);
      }
    }
  } else {
    const need = al_wrap((size - acr_grpc_stream__grpcinputBuffered(in_)));
    if ((avail < need)) {
      return acr_grpc_stream__makeGrpcfeedres(
        acr_grpc_stream__inputPush(in_, al_sub(chunk, off, al_len(chunk))),
        reverse(acc),
        null
      );
    } else {
      const end = al_wrap((off + need));
      return acr_grpc_stream__feedLoop(acr_grpc_stream__grpcInputEmpty(), chunk, end, maxRecv, cons(acr_grpc_stream__inputFinish(in_, al_sub(chunk, off, end)), acc));
    }
  }
}

/** Decode all complete messages and reject an unfinished prefix or payload on END_STREAM. */
/** @param {AcrGrpcStream__GrpcInput} buf @param {string} chunk @param {bigint} maxRecv @param {boolean} es @returns {AcrGrpcStream__GrpcFeedRes} */
function acr_grpc_stream__grpcFeedFrames(buf, chunk, maxRecv, es) {
  const r = acr_grpc_stream__feedLoop(buf, chunk, 0n, maxRecv, null);
  if (((acr_grpc_stream__grpcfeedresErr(r) === null) &&
    al_truthy(es) &&
    al_truthy(acr_grpc_stream__grpcInputPendingP(acr_grpc_stream__grpcfeedresBuf(r))))) {
    return acr_grpc_stream__makeGrpcfeedres(
      acr_grpc_stream__grpcInputEmpty(),
      acr_grpc_stream__grpcfeedresMsgs(r),
      cons(13n, "truncated grpc message frame")
    );
  } else {
    return r;
  }
}

/** Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live. */
/** @param {tls.Tlsconnection} conn @caps (!io !actors !try) @returns {(h2.H2transport | null)} */
function acr_grpc_stream__grpcH2TlsTransport(conn) {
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
/** @param {(tls.Tlsconnection | null)} conn @caps (!io !actors !try) @returns {(AcrGrpcStream__GrpcTlsLink | null)} */
function acr_grpc_stream__grpcTlsLink(conn) {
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
      return acr_grpc_stream__makeGrpctlslink(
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
/** @param {bigint} lfd @param {string} certDer @param {string} key @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpcStream__GrpcTlsLink | null)} */
function acr_grpc_stream__grpcH2StartTls(lfd, certDer, key, opts) {
  return acr_grpc_stream__grpcTlsLink(tls.acrTlsAcceptOpts(lfd, certDer, key, mapPut(opts, sym("alpn"), "h2")));
}

/** Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated. */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpcStream__GrpcTlsLink | null)} */
function acr_grpc_stream__grpcH2ConnectTls(host, port, sni, opts) {
  return acr_grpc_stream__grpcTlsLink(tls.acrTlsConnectOpts(host, port, sni, mapPut(opts, sym("alpn"), "h2")));
}

/** Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys). */
/** @param {Pid<gt.Grpctlsctl>} ctl @param {boolean} requestPeer @caps !actors @returns {boolean} */
function acr_grpc_stream__grpcH2TlsRekey(ctl, requestPeer) {
  send(ctl, gt.grpctlskeyupdate(requestPeer));
  return true;
}

/** Build a failed GrpcStreamResponse for paths with neither messages nor metadata. */
// local
/** @param {bigint} code @param {string} detail @returns {AcrGrpcStream__GrpcStreamResponse} */
function acr_grpc_stream__streamErr(code, detail) {
  return acr_grpc_stream__makeGrpcstreamresponse(code, detail, null, new Map(), new Map());
}

/** True when any decoded frame sets the compressed flag. */
// local
/** @param {readonly pb.Grpcframe[]} fs @returns {boolean} */
function acr_grpc_stream__framesCompressed(fs) {
  if ((fs === null)) {
    return null;
  } else if (al_truthy(pb.grpcframeCompressed(head(fs)))) {
    return true;
  } else {
    return acr_grpc_stream__framesCompressed(tail(fs));
  }
}

/** Payloads of decoded frames in order. */
// local
/** @param {readonly pb.Grpcframe[]} fs @param {readonly string[]} acc @returns {readonly string[]} */
function acr_grpc_stream__framePayloads(fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return acr_grpc_stream__framePayloads(tail(fs), cons(pb.grpcframePayload(head(fs)), acc));
  }
}

/** Interpret gRPC status and message framing from an H2Result. */
// local
/** @param {h2.H2result} res @returns {AcrGrpcStream__GrpcStreamResponse} */
function acr_grpc_stream__interpretH2(res) {
  const __xar_m = res;
  if (false) {
    const headers = gc.mdDecode(hdrs);
    const trailers = gc.mdDecode(trl);
    const src = (((al_len(trl) === 0n) && (al_len(body) === 0n)) ? hdrs : trl);
    const code = gc.parseStatus(al_map_get_or(src, "grpc-status", ""));
    const msg = gc.grpcPctDecode(al_map_get_or(src, "grpc-message", ""));
    if (((!(status === 200n)) && ((code < 0n) || (code === 0n)))) {
      return acr_grpc_stream__makeGrpcstreamresponse(
        gc.grpcHttpStatusToCode(status),
        ("HTTP status " + al_str(status)),
        null,
        headers,
        trailers
      );
    } else if (((!(al_truthy(gc.grpcContentTypeP(al_map_get_or(hdrs, "content-type", ""))))) &&
      ((code < 0n) || (code === 0n)))) {
      return acr_grpc_stream__makeGrpcstreamresponse(
        2n,
        "invalid response content-type",
        null,
        headers,
        trailers
      );
    } else if ((code < 0n)) {
      return acr_grpc_stream__makeGrpcstreamresponse(
        13n,
        "missing or malformed grpc-status",
        null,
        headers,
        trailers
      );
    } else {
      const __xar_m_2 = pb.grpcDecodeStream(body);
      if (false) {
        return acr_grpc_stream__makeGrpcstreamresponse(
          13n,
          ("malformed grpc response frame: " + e),
          null,
          headers,
          trailers
        );
      }
      if (false) {
        if (al_truthy(acr_grpc_stream__framesCompressed(frames))) {
          return acr_grpc_stream__makeGrpcstreamresponse(
            13n,
            "compressed message without grpc-encoding",
            null,
            headers,
            trailers
          );
        } else {
          return acr_grpc_stream__makeGrpcstreamresponse(
            code,
            msg,
            acr_grpc_stream__framePayloads(frames, null),
            headers,
            trailers
          );
        }
      }
      return null;
    }
  }
  if (false) {
    return acr_grpc_stream__streamErr(((code === 8n) ? 1n : ((code === 7n) ? 14n : 13n)), ("stream reset (HTTP/2 error " + al_str(code) + ")"));
  }
  if (false) {
    return acr_grpc_stream__streamErr(14n, ("connection GOAWAY (HTTP/2 error " + al_str(code) + ")"));
  }
  if (false) {
    if (al_equal(detail, "request timeout")) {
      return acr_grpc_stream__streamErr(4n, "deadline exceeded");
    } else {
      return acr_grpc_stream__streamErr(14n, detail);
    }
  }
  return null;
}

/** One-shot replies isolate late admission, completion and reset messages from the next call. */
/** @typedef {{ tag: "AcrGrpcStream__GrpcCallDone", from: Pid<AcrGrpcStream__GrpcCallReply>, res: h2.H2result }} AcrGrpcStream__GrpcCallReply */
/** @param {Pid<AcrGrpcStream__GrpcCallReply>} from @param {h2.H2result} res @returns {AcrGrpcStream__GrpcCallReply} */
function AcrGrpcStream__GrpcCallDone(from, res) { return { tag: "AcrGrpcStream__GrpcCallDone", from, res }; }

/** Perform one H2 request bounded by monotonic deadline until, cancelling on timeout. */
// local
/** @param {h2.H2client} client @param {string} path @param {string} body @param {ReadonlyMap<string, string>} md @param {boolean} timeoutP @param {bigint} until @caps (!io !actors) @returns {h2.H2result} */
function acr_grpc_stream__callH2(client, path, body, md, timeoutP, until) {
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
/** @param {Pid<AcrGrpcStream__GrpcCallReply>} proxy @caps !actors @returns {boolean} */
function acr_grpc_stream__callReap(proxy) {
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
/** @param {Pid<AcrGrpcStream__GrpcCallReply>} proxy @caps !actors @returns {h2.H2result} */
function acr_grpc_stream__callWindDown(proxy) {
  const __xar_msg = recvTimeout(2000n); // recv-match
  if (__xar_msg === null) {
    return h2.h2err("request timeout");
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GrpcCallDone")) {
      const from = __xar_m.from;
      const r = __xar_m.res;
      if (al_equal(from, proxy)) {
        acr_grpc_stream__callReap(proxy);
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
/** @param {Pid<AcrGrpcStream__GrpcCallReply>} proxy @param {bigint} until @caps (!io !actors) @returns {h2.H2result} */
function acr_grpc_stream__callAwait(proxy, until) {
  const __xar_msg = recvTimeout(gc.msUntil(until, net.acrMonotonicNs())); // recv-match
  if (__xar_msg === null) {
    return acr_grpc_stream__callWindDown(proxy);
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GrpcCallDone")) {
      const from = __xar_m.from;
      const r = __xar_m.res;
      if (al_equal(from, proxy)) {
        acr_grpc_stream__callReap(proxy);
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
/** @param {Pid<AcrGrpcStream__GrpcCallReply>} me @param {h2.H2client} client @param {string} path @param {string} body @param {ReadonlyMap<string, string>} md @param {boolean} timeoutP @param {bigint} until @caps (!io !actors) @returns {string} */
function acr_grpc_stream__callProxy(me, client, path, body, md, timeoutP, until) {
  const r = acr_grpc_stream__callH2(client, path, body, md, timeoutP, until);
  if ((gc.msUntil(until, net.acrMonotonicNs()) > 0n)) {
    send(me, AcrGrpcStream__GrpcCallDone(self(), r));
  }
  return sym("done");
}

/** Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor. */
/** @param {h2.H2client} client @param {string} path @param {string} body @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpcStream__GrpcStreamResponse} */
function acr_grpc_stream__grpcCallRawImpl(client, path, body, md, timeoutMs) {
  if ((!al_truthy(gc.grpcPathOk(path)))) {
    return acr_grpc_stream__streamErr(3n, "invalid grpc request path");
  } else {
    const wait = ((timeoutMs > 0n) ? gc.imin(timeoutMs, 86400000n) : 3600000n);
    const until = al_wrap((net.acrMonotonicNs() + al_wrap((wait * 1000000n))));
    const me = self();
    const proxy = spawn(acr_grpc_stream__callProxy, [me, client, path, body, md, al_bool((timeoutMs > 0n)), until]);
    monitor(proxy);
    return acr_grpc_stream__interpretH2(acr_grpc_stream__callAwait(proxy, until));
  }
}

/** Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure. */
/** @param {string} host @param {bigint} port @caps (!io !actors) @returns {(AcrGrpcStream__GrpcClient | null)} */
function acr_grpc_stream__grpcConnectImpl(host, port) {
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
      return acr_grpc_stream__makeGrpcclient(c, tr, null, auth, 0n, "", "");
    }
  }
}

/** Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch. */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpcStream__GrpcClient | null)} */
function acr_grpc_stream__grpcConnectTlsImpl(host, port, sni, opts) {
  const link = acr_grpc_stream__grpcH2ConnectTls(host, port, sni, opts);
  if ((link === null)) {
    return null;
  } else {
    const tr = acr_grpc_stream__grpctlslinkTransport(link);
    const auth = (((al_len(sni) > 0n) ? sni : host) + ":" + al_str(port));
    const c = h2.acrH2ConnectTransportOpts(tr, auth, "https", 16777221n);
    if ((c === null)) {
      return null;
    } else {
      return acr_grpc_stream__makeGrpcclient(
        c,
        tr,
        acr_grpc_stream__grpctlslinkCtl(link),
        auth,
        acr_grpc_stream__grpctlslinkCipher(link),
        acr_grpc_stream__grpctlslinkAlpn(link),
        acr_grpc_stream__grpctlslinkPeerCert(link)
      );
    }
  }
}

/** Perform a server-streaming call returning every response message. */
/** @param {AcrGrpcStream__GrpcClient} c @param {string} service @param {string} method @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpcStream__GrpcStreamResponse} */
function acr_grpc_stream__grpcCallStreamImpl(c, service, method, req, md, timeoutMs) {
  const __xar_m = pb.grpcEncodeFrame(null, req);
  if (false) {
    return acr_grpc_stream__streamErr(8n, e);
  }
  if (false) {
    return acr_grpc_stream__grpcCallRawImpl(acr_grpc_stream__grpcclientH2(c), ("/" + service + "/" + method), wire, md, timeoutMs);
  }
  return null;
}

/** Perform a unary call: a successful response must carry exactly one message. */
/** @param {AcrGrpcStream__GrpcClient} c @param {string} service @param {string} method @param {string} req @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpcStream__GrpcResponse} */
function acr_grpc_stream__grpcCallImpl(c, service, method, req, md, timeoutMs) {
  const r = acr_grpc_stream__grpcCallStreamImpl(c, service, method, req, md, timeoutMs);
  const msgs = acr_grpc_stream__grpcstreamresponseMessages(r);
  const hs = acr_grpc_stream__grpcstreamresponseHeaders(r);
  const ts = acr_grpc_stream__grpcstreamresponseTrailers(r);
  if ((!(acr_grpc_stream__grpcstreamresponseStatus(r) === 0n))) {
    return acr_grpc_stream__makeGrpcresponse(
      acr_grpc_stream__grpcstreamresponseStatus(r),
      acr_grpc_stream__grpcstreamresponseMessage(r),
      "",
      hs,
      ts
    );
  } else if ((!(al_len(msgs) === 1n))) {
    return acr_grpc_stream__makeGrpcresponse(
      13n,
      ("unary response must carry exactly one message, got " + al_str(al_len(msgs))),
      "",
      hs,
      ts
    );
  } else {
    return acr_grpc_stream__makeGrpcresponse(
      0n,
      acr_grpc_stream__grpcstreamresponseMessage(r),
      head(msgs),
      hs,
      ts
    );
  }
}

/** Rotate a GrpcClient's TLS sending keys; nil on h2c. */
/** @param {AcrGrpcStream__GrpcClient} c @param {boolean} requestPeer @caps !actors @returns {boolean} */
function acr_grpc_stream__grpcRekeyImpl(c, requestPeer) {
  const ctl = acr_grpc_stream__grpcclientCtl(c);
  if ((ctl === null)) {
    return null;
  } else {
    return acr_grpc_stream__grpcH2TlsRekey(ctl, requestPeer);
  }
}

/** Close a GrpcClient and confirm transport closure within 5 s. */
/** @param {AcrGrpcStream__GrpcClient} c @caps (!io !actors) @returns {boolean} */
function acr_grpc_stream__grpcCloseImpl(c) {
  const __xar_m = acr_grpc_stream__grpcclientTransport(c);
  if (false) {
    return h2.acrH2Close(acr_grpc_stream__grpcclientH2(c));
  }
  if (false) {
    const until = gt.tlsUntil(5000n);
    monitor(writer);
    const ok = h2.acrH2Close(acr_grpc_stream__grpcclientH2(c));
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
/** @typedef {{ tag: "AcrGrpcStream__GcOpenRes", tok: bigint, sid: bigint } | { tag: "AcrGrpcStream__GcBoolRes", tok: bigint, ok: boolean } | { tag: "AcrGrpcStream__GcRecvRes", tok: bigint, item: AcrGrpcStream__GrpcRecvItem } | { tag: "AcrGrpcStream__GcFinishRes", tok: bigint, resp: AcrGrpcStream__GrpcStreamResponse }} AcrGrpcStream__GcReply */
/** @param {bigint} tok @param {bigint} sid @returns {AcrGrpcStream__GcReply} */
function AcrGrpcStream__GcOpenRes(tok, sid) { return { tag: "AcrGrpcStream__GcOpenRes", tok, sid }; }
/** @param {bigint} tok @param {boolean} ok @returns {AcrGrpcStream__GcReply} */
function AcrGrpcStream__GcBoolRes(tok, ok) { return { tag: "AcrGrpcStream__GcBoolRes", tok, ok }; }
/** @param {bigint} tok @param {AcrGrpcStream__GrpcRecvItem} item @returns {AcrGrpcStream__GcReply} */
function AcrGrpcStream__GcRecvRes(tok, item) { return { tag: "AcrGrpcStream__GcRecvRes", tok, item }; }
/** @param {bigint} tok @param {AcrGrpcStream__GrpcStreamResponse} resp @returns {AcrGrpcStream__GcReply} */
function AcrGrpcStream__GcFinishRes(tok, resp) { return { tag: "AcrGrpcStream__GcFinishRes", tok, resp }; }

/** Reader flow-control acknowledgement so the client frame reader delivers one frame at a time. */
/** @typedef {{ tag: "AcrGrpcStream__GcReadNext" }} AcrGrpcStream__GcReadAck */
/** @returns {AcrGrpcStream__GcReadAck} */
function AcrGrpcStream__GcReadNext() { return { tag: "AcrGrpcStream__GcReadNext" }; }

/** Commands accepted by the streaming client connection coordinator actor. */
/** @typedef {{ tag: "AcrGrpcStream__GcInFrame", frame: h2.H2frame } | { tag: "AcrGrpcStream__GcInEnd", code: bigint, detail: string } | { tag: "AcrGrpcStream__GcOpen", path: string, md: ReadonlyMap<string, string>, timeoutMs: bigint, replyTo: Pid<AcrGrpcStream__GcReply>, tok: bigint } | { tag: "AcrGrpcStream__GcSend", sid: bigint, payload: string, replyTo: Pid<AcrGrpcStream__GcReply>, tok: bigint } | { tag: "AcrGrpcStream__GcSendCancel", sid: bigint, tok: bigint } | { tag: "AcrGrpcStream__GcCloseSend", sid: bigint, replyTo: Pid<AcrGrpcStream__GcReply>, tok: bigint } | { tag: "AcrGrpcStream__GcCloseSendCancel", sid: bigint, tok: bigint } | { tag: "AcrGrpcStream__GcRecv", sid: bigint, replyTo: Pid<AcrGrpcStream__GcReply>, tok: bigint } | { tag: "AcrGrpcStream__GcRecvCancel", sid: bigint, tok: bigint } | { tag: "AcrGrpcStream__GcCancel", sid: bigint } | { tag: "AcrGrpcStream__GcFinish", sid: bigint, replyTo: Pid<AcrGrpcStream__GcReply>, tok: bigint } | { tag: "AcrGrpcStream__GcClose", replyTo: Pid<AcrGrpcStream__GcReply>, tok: bigint }} AcrGrpcStream__GcMsg */
/** @param {h2.H2frame} frame @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcInFrame(frame) { return { tag: "AcrGrpcStream__GcInFrame", frame }; }
/** @param {bigint} code @param {string} detail @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcInEnd(code, detail) { return { tag: "AcrGrpcStream__GcInEnd", code, detail }; }
/** @param {string} path @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcOpen(path, md, timeoutMs, replyTo, tok) { return { tag: "AcrGrpcStream__GcOpen", path, md, timeoutMs, replyTo, tok }; }
/** @param {bigint} sid @param {string} payload @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcSend(sid, payload, replyTo, tok) { return { tag: "AcrGrpcStream__GcSend", sid, payload, replyTo, tok }; }
/** @param {bigint} sid @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcSendCancel(sid, tok) { return { tag: "AcrGrpcStream__GcSendCancel", sid, tok }; }
/** @param {bigint} sid @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcCloseSend(sid, replyTo, tok) { return { tag: "AcrGrpcStream__GcCloseSend", sid, replyTo, tok }; }
/** @param {bigint} sid @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcCloseSendCancel(sid, tok) { return { tag: "AcrGrpcStream__GcCloseSendCancel", sid, tok }; }
/** @param {bigint} sid @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcRecv(sid, replyTo, tok) { return { tag: "AcrGrpcStream__GcRecv", sid, replyTo, tok }; }
/** @param {bigint} sid @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcRecvCancel(sid, tok) { return { tag: "AcrGrpcStream__GcRecvCancel", sid, tok }; }
/** @param {bigint} sid @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcCancel(sid) { return { tag: "AcrGrpcStream__GcCancel", sid }; }
/** @param {bigint} sid @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcFinish(sid, replyTo, tok) { return { tag: "AcrGrpcStream__GcFinish", sid, replyTo, tok }; }
/** @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @returns {AcrGrpcStream__GcMsg} */
function AcrGrpcStream__GcClose(replyTo, tok) { return { tag: "AcrGrpcStream__GcClose", replyTo, tok }; }

/** Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams). */
class AcrGrpcStream__GrpcStreamConn {
  constructor(coord, transport, ctl, authority, cipher, alpn, peerCert) {
    this.coord = coord;
    this.transport = transport;
    this.ctl = ctl;
    this.authority = authority;
    this.cipher = cipher;
    this.alpn = alpn;
    this.peerCert = peerCert;
    Object.freeze(this);
  }
}

/** Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn. */
class AcrGrpcStream__GrpcClientStream {
  constructor(coord, sid, deadline) {
    this.coord = coord;
    this.sid = sid;
    this.deadline = deadline;
    Object.freeze(this);
  }
}

/** Per-stream state tracked inside the streaming client connection coordinator. */
class AcrGrpcStream__GcStream {
  constructor(sendWin, out, outOff, outBytes, localClosing, localClosed, recvWin, unacked, headersDone, httpStatus, interim, clen, recvBytes, headers, trailers, inBuf, inMsgs, done, status, message, deadline, sendWaiter, closeWaiter, recvWaiter, finishWaiter) {
    this.sendWin = sendWin;
    this.out = out;
    this.outOff = outOff;
    this.outBytes = outBytes;
    this.localClosing = localClosing;
    this.localClosed = localClosed;
    this.recvWin = recvWin;
    this.unacked = unacked;
    this.headersDone = headersDone;
    this.httpStatus = httpStatus;
    this.interim = interim;
    this.clen = clen;
    this.recvBytes = recvBytes;
    this.headers = headers;
    this.trailers = trailers;
    this.inBuf = inBuf;
    this.inMsgs = inMsgs;
    this.done = done;
    this.status = status;
    this.message = message;
    this.deadline = deadline;
    this.sendWaiter = sendWaiter;
    this.closeWaiter = closeWaiter;
    this.recvWaiter = recvWaiter;
    this.finishWaiter = finishWaiter;
    Object.freeze(this);
  }
}

/** Complete state of a streaming client connection coordinator. */
class AcrGrpcStream__GcConn {
  constructor(tr, scheme, authority, dec, enc, streams, nextSid, contSid, contChunks, contEs, connRecvWin, connUnacked, connSendWin, peerInitWin, peerMaxFrame, peerMaxStreams, goawayIn, gotSettings, ctlRecv, maxRecv, maxSend, wbuf) {
    this.tr = tr;
    this.scheme = scheme;
    this.authority = authority;
    this.dec = dec;
    this.enc = enc;
    this.streams = streams;
    this.nextSid = nextSid;
    this.contSid = contSid;
    this.contChunks = contChunks;
    this.contEs = contEs;
    this.connRecvWin = connRecvWin;
    this.connUnacked = connUnacked;
    this.connSendWin = connSendWin;
    this.peerInitWin = peerInitWin;
    this.peerMaxFrame = peerMaxFrame;
    this.peerMaxStreams = peerMaxStreams;
    this.goawayIn = goawayIn;
    this.gotSettings = gotSettings;
    this.ctlRecv = ctlRecv;
    this.maxRecv = maxRecv;
    this.maxSend = maxSend;
    this.wbuf = wbuf;
    Object.freeze(this);
  }
}

/** Result of one outbound DATA drain pass on the streaming client. */
class AcrGrpcStream__GcPass {
  constructor(st, progressed) {
    this.st = st;
    this.progressed = progressed;
    Object.freeze(this);
  }
}

/** Per-stream initial receive window advertised by the streaming client (1 MiB). */
// local
/** @returns {bigint} */
function acr_grpc_stream__gcStreamWin() {
  return 1048576n;
}

/** Connection receive window advertised by the streaming client (16 MiB). */
// local
/** @returns {bigint} */
function acr_grpc_stream__gcConnWin() {
  return 16777216n;
}

/** Queued outbound bytes per stream above which grpc-client-send blocks for backpressure. */
// local
/** @returns {bigint} */
function acr_grpc_stream__gcSendBound() {
  return 1048576n;
}

/** Append wire bytes to the coordinator's outbound buffer. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {string} wire @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcPush(st, wire) {
  return acr_grpc_stream__gcconnWithWbuf(st, cons(wire, acr_grpc_stream__gcconnWbuf(st)));
}

/** Store an updated per-stream record. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {AcrGrpcStream__GcStream} s @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcPut(st, sid, s) {
  return acr_grpc_stream__gcconnWithStreams(st, mapPut(acr_grpc_stream__gcconnStreams(st), sid, s));
}

/** HPACK-encode header pairs and queue HEADERS/CONTINUATION frames. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {readonly [string, string][]} pairs @param {boolean} es @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcEmitHeaders(st, sid, pairs, es) {
  const enc = h2.acrH2HpackEncode(acr_grpc_stream__gcconnEnc(st), pairs, true);
  return acr_grpc_stream__gcPush(acr_grpc_stream__gcconnWithEnc(st, tail(enc)), gc.headerFrames(sid, head(enc), 0n, acr_grpc_stream__gcconnPeerMaxFrame(st), es, true, null));
}

/** Reply with a boolean result to an optional waiter. */
// local
/** @param {([Pid<AcrGrpcStream__GcReply>, bigint] | null)} w @param {boolean} ok @caps (!actors !try) @returns {boolean} */
function acr_grpc_stream__gcAckBool(w, ok) {
  if ((w === null)) {
    null;
  } else {
    gt.grpcSend(head(w), AcrGrpcStream__GcBoolRes(tail(w), ok));
  }
  return true;
}

/** Reply with a received item to an optional waiter. */
// local
/** @param {([Pid<AcrGrpcStream__GcReply>, bigint] | null)} w @param {AcrGrpcStream__GrpcRecvItem} item @caps (!actors !try) @returns {boolean} */
function acr_grpc_stream__gcAckRecv(w, item) {
  if ((w === null)) {
    null;
  } else {
    gt.grpcSend(head(w), AcrGrpcStream__GcRecvRes(tail(w), item));
  }
  return true;
}

/** Reply with a final GrpcStreamResponse to an optional finish waiter. */
// local
/** @param {([Pid<AcrGrpcStream__GcReply>, bigint] | null)} w @param {AcrGrpcStream__GrpcStreamResponse} resp @caps (!actors !try) @returns {boolean} */
function acr_grpc_stream__gcAckFinish(w, resp) {
  if ((w === null)) {
    null;
  } else {
    gt.grpcSend(head(w), AcrGrpcStream__GcFinishRes(tail(w), resp));
  }
  return true;
}

/** Convert a completed GcStream into its GrpcStreamResponse. */
// local
/** @param {AcrGrpcStream__GcStream} s @returns {AcrGrpcStream__GrpcStreamResponse} */
function acr_grpc_stream__gcStreamResp(s) {
  return acr_grpc_stream__makeGrpcstreamresponse(
    acr_grpc_stream__gcstreamStatus(s),
    acr_grpc_stream__gcstreamMessage(s),
    acr_grpc_stream__mqToList(acr_grpc_stream__gcstreamInMsgs(s)),
    acr_grpc_stream__gcstreamHeaders(s),
    acr_grpc_stream__gcstreamTrailers(s)
  );
}

/** Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {bigint} status @param {string} message @param {ReadonlyMap<string, string>} trailers @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcCompleteStream(st, sid, status, message, trailers) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if (((!ss.has(sid)) || al_truthy(acr_grpc_stream__gcstreamDone((ss.get(sid) ?? null))))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const s1 = acr_grpc_stream__gcstreamWithTrailers(
      acr_grpc_stream__gcstreamWithMessage(
        acr_grpc_stream__gcstreamWithStatus(acr_grpc_stream__gcstreamWithDone(s, true), status),
        message
      ),
      trailers
    );
    acr_grpc_stream__gcAckBool(acr_grpc_stream__gcstreamSendWaiter(s1), null);
    acr_grpc_stream__gcAckBool(acr_grpc_stream__gcstreamCloseWaiter(s1), null);
    const rw = acr_grpc_stream__gcstreamRecvWaiter(s1);
    const mq = acr_grpc_stream__gcstreamInMsgs(s1);
    const s2 = ((rw === null) ? s1 : ((!al_truthy(acr_grpc_stream__mqEmptyP(mq))) ? (() => {
      const pr = acr_grpc_stream__mqPop(mq);
      const m = head(pr);
      if ((!(m === null))) {
        acr_grpc_stream__gcAckRecv(rw, AcrGrpcStream__GrpcRecvMsg(m));
      }
      return acr_grpc_stream__gcstreamWithRecvWaiter(acr_grpc_stream__gcstreamWithInMsgs(s1, tail(pr)), null);
    })() : ((status === 0n) ? (() => {
      acr_grpc_stream__gcAckRecv(rw, AcrGrpcStream__GrpcRecvEof());
      return acr_grpc_stream__gcstreamWithRecvWaiter(s1, null);
    })() : (() => {
      acr_grpc_stream__gcAckRecv(rw, AcrGrpcStream__GrpcRecvErr(status, message));
      return acr_grpc_stream__gcstreamWithRecvWaiter(s1, null);
    })())));
    const fw = acr_grpc_stream__gcstreamFinishWaiter(s2);
    const s3 = acr_grpc_stream__gcstreamWithCloseWaiter(acr_grpc_stream__gcstreamWithSendWaiter(s2, null), null);
    if ((!(fw === null))) {
      acr_grpc_stream__gcAckFinish(fw, acr_grpc_stream__gcStreamResp(s3));
      return acr_grpc_stream__gcconnWithStreams(st, mapDel(ss, sid));
    } else {
      return acr_grpc_stream__gcPut(st, sid, s3);
    }
  }
}

/** Send one outbound DATA frame for stream s when windows permit. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {AcrGrpcStream__GcStream} s @returns {AcrGrpcStream__GcPass} */
function acr_grpc_stream__gcSendOne(st, sid, s) {
  const out = acr_grpc_stream__gcstreamOut(s);
  if ((al_truthy(acr_grpc_stream__mqEmptyP(out)) ||
    al_truthy(acr_grpc_stream__gcstreamDone(s)) ||
    al_truthy(acr_grpc_stream__gcstreamLocalClosed(s)))) {
    return acr_grpc_stream__makeGcpass(st, null);
  } else {
    const pk = acr_grpc_stream__mqPeek(out);
    const head_2 = head(pk);
    const out0 = tail(pk);
    const off = acr_grpc_stream__gcstreamOutOff(s);
    const rem = ((head_2 === null) ? 0n : al_wrap((al_len(head_2) - off)));
    const avail = gc.imin(
      gc.imin(acr_grpc_stream__gcconnConnSendWin(st), acr_grpc_stream__gcstreamSendWin(s)),
      gc.imin(gc.imin(acr_grpc_stream__gcconnPeerMaxFrame(st), 16384n), rem)
    );
    if (((head_2 === null) || (avail <= 0n))) {
      return acr_grpc_stream__makeGcpass(st, null);
    } else {
      const noff = al_wrap((off + avail));
      const done = al_bool((noff >= al_len(head_2)));
      const restOut = (al_truthy(done) ? tail(acr_grpc_stream__mqPop(out0)) : out0);
      const closeNow = (
        al_truthy(acr_grpc_stream__mqEmptyP(restOut))
          ? acr_grpc_stream__gcstreamLocalClosing(s)
          : null
      );
      const s1 = acr_grpc_stream__gcstreamWithLocalClosed(
        acr_grpc_stream__gcstreamWithOutBytes(
          acr_grpc_stream__gcstreamWithOutOff(
            acr_grpc_stream__gcstreamWithOut(
              acr_grpc_stream__gcstreamWithSendWin(s, al_wrap((acr_grpc_stream__gcstreamSendWin(s) - avail))),
              restOut
            ),
            (al_truthy(done) ? 0n : noff)
          ),
          al_wrap((acr_grpc_stream__gcstreamOutBytes(s) - avail))
        ),
        closeNow
      );
      const frame = h2.acrH2EncodeFrame(0n, (al_truthy(closeNow) ? 1n : 0n), sid, al_sub(head_2, off, noff));
      const st1 = acr_grpc_stream__gcPush(acr_grpc_stream__gcconnWithConnSendWin(
        st,
        al_wrap((acr_grpc_stream__gcconnConnSendWin(st) - avail))
      ), frame);
      return acr_grpc_stream__makeGcpass(acr_grpc_stream__gcPut(st1, sid, s1), true);
    }
  }
}

/** Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcStreamTail(st, sid) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const sw = acr_grpc_stream__gcstreamSendWaiter(s);
    const out = acr_grpc_stream__gcstreamOut(s);
    const underBound = (
      al_bool((acr_grpc_stream__mqPressureBytes(out) < acr_grpc_stream__gcSendBound())) &&
      al_bool((acr_grpc_stream__msgqueueCount(out) < acr_grpc_stream__mqMaxQueuedMsgs()))
    );
    const s1 = (
      ((!(sw === null)) && al_truthy(underBound))
        ? (() => {
          acr_grpc_stream__gcAckBool(sw, true);
          return acr_grpc_stream__gcstreamWithSendWaiter(s, null);
        })()
        : s
    );
    const emitEs = (
      al_truthy(acr_grpc_stream__gcstreamLocalClosing(s1))
        ? (
          (!al_truthy(acr_grpc_stream__gcstreamLocalClosed(s1)))
            ? acr_grpc_stream__mqEmptyP(acr_grpc_stream__gcstreamOut(s1))
            : null
        )
        : null
    );
    const st1 = (al_truthy(emitEs) ? acr_grpc_stream__gcPush(st, h2.acrH2EncodeFrame(0n, 1n, sid, "")) : st);
    const s2 = (al_truthy(emitEs) ? acr_grpc_stream__gcstreamWithLocalClosed(s1, true) : s1);
    const cw = acr_grpc_stream__gcstreamCloseWaiter(s2);
    const s3 = (
      ((!(cw === null)) && al_truthy(acr_grpc_stream__gcstreamLocalClosed(s2)))
        ? (() => {
          acr_grpc_stream__gcAckBool(cw, true);
          return acr_grpc_stream__gcstreamWithCloseWaiter(s2, null);
        })()
        : s2
    );
    return acr_grpc_stream__gcPut(st1, sid, s3);
  }
}

/** One round-robin pass draining outbound DATA across all streams. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {readonly bigint[]} sids @param {boolean} progressed @caps (!actors !try) @returns {AcrGrpcStream__GcPass} */
function acr_grpc_stream__gcDrainPass(st, sids, progressed) {
  if ((sids === null)) {
    return acr_grpc_stream__makeGcpass(st, progressed);
  } else {
    const sid = head(sids);
    const ss = acr_grpc_stream__gcconnStreams(st);
    if ((!ss.has(sid))) {
      return acr_grpc_stream__gcDrainPass(st, tail(sids), progressed);
    } else {
      const r = acr_grpc_stream__gcSendOne(st, sid, (ss.get(sid) ?? null));
      const st1 = acr_grpc_stream__gcStreamTail(acr_grpc_stream__gcpassSt(r), sid);
      return acr_grpc_stream__gcDrainPass(st1, tail(sids), (al_truthy(progressed) ? progressed : acr_grpc_stream__gcpassProgressed(r)));
    }
  }
}

/** Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} win0 @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcDrainFrom(st, win0) {
  const r = acr_grpc_stream__gcDrainPass(st, mapKeys(acr_grpc_stream__gcconnStreams(st)), null);
  if ((al_truthy(acr_grpc_stream__gcpassProgressed(r)) &&
    (al_wrap((win0 - acr_grpc_stream__gcconnConnSendWin(acr_grpc_stream__gcpassSt(r)))) < 1048576n))) {
    return acr_grpc_stream__gcDrainFrom(acr_grpc_stream__gcpassSt(r), win0);
  } else {
    return acr_grpc_stream__gcpassSt(r);
  }
}

/** Drain all sendable outbound DATA frames. */
// local
/** @param {AcrGrpcStream__GcConn} st @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcDrain(st) {
  return acr_grpc_stream__gcDrainFrom(st, acr_grpc_stream__gcconnConnSendWin(st));
}

/** Build ordered HTTP/2 request header pairs for opening a client gRPC stream. */
// local
/** @param {string} scheme @param {string} auth @param {string} path @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @returns {readonly [string, string][]} */
function acr_grpc_stream__gcReqPairs(scheme, auth, path, md, timeoutMs) {
  const hdrs = gc.callHeaders(md, timeoutMs);
  const ks = mapKeys(hdrs);
  return append(
    [cons(":method", "POST"), cons(":scheme", scheme), cons(":path", path), cons(":authority", auth)],
    acr_grpc_stream__gcMapPairs(hdrs, ks, null)
  );
}

/** Convert a string map to a list of header pairs. */
// local
/** @param {ReadonlyMap<string, string>} m @param {readonly string[]} ks @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_grpc_stream__gcMapPairs(m, ks, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return acr_grpc_stream__gcMapPairs(m, tail(ks), cons(cons(head(ks), (m.get(head(ks)) ?? null)), acc));
  }
}

/** Count active (non-completed) streams on the connection. */
// local
/** @param {ReadonlyMap<bigint, AcrGrpcStream__GcStream>} ss @param {readonly bigint[]} ks @param {bigint} acc @returns {bigint} */
function acr_grpc_stream__gcActiveCount(ss, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return acr_grpc_stream__gcActiveCount(ss, tail(ks), (
      al_truthy(acr_grpc_stream__gcstreamDone((ss.get(head(ks)) ?? null)))
        ? acc
        : al_wrap((acc + 1n))
    ));
  }
}

/** Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {string} path @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @caps (!io !actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnOpen(st, path, md, timeoutMs, replyTo, tok) {
  const sid = acr_grpc_stream__gcconnNextSid(st);
  if ((al_truthy(acr_grpc_stream__gcconnGoawayIn(st)) ||
    (!al_truthy(gc.grpcPathOk(path))) ||
    (sid > 2147483647n) ||
    (acr_grpc_stream__gcActiveCount(acr_grpc_stream__gcconnStreams(st), mapKeys(acr_grpc_stream__gcconnStreams(st)), 0n) >= acr_grpc_stream__gcconnPeerMaxStreams(st)))) {
    gt.grpcSend(replyTo, AcrGrpcStream__GcOpenRes(tok, -1n));
    return st;
  } else {
    const deadline = (
      (timeoutMs > 0n)
        ? al_wrap((net.acrMonotonicNs() + al_wrap((gc.imin(timeoutMs, 86400000n) * 1000000n))))
        : 0n
    );
    const pairs = acr_grpc_stream__gcReqPairs(acr_grpc_stream__gcconnScheme(st), acr_grpc_stream__gcconnAuthority(st), path, md, timeoutMs);
    const s = acr_grpc_stream__makeGcstream(
      acr_grpc_stream__gcconnPeerInitWin(st),
      acr_grpc_stream__mqEmpty(),
      0n,
      0n,
      null,
      null,
      acr_grpc_stream__gcStreamWin(),
      0n,
      null,
      0n,
      0n,
      -1n,
      0n,
      new Map(),
      new Map(),
      acr_grpc_stream__grpcInputEmpty(),
      acr_grpc_stream__mqEmpty(),
      null,
      0n,
      "",
      deadline,
      null,
      null,
      null,
      null
    );
    const st1 = acr_grpc_stream__gcEmitHeaders(acr_grpc_stream__gcPut(acr_grpc_stream__gcconnWithNextSid(st, al_wrap((sid + 2n))), sid, s), sid, pairs, null);
    gt.grpcSend(replyTo, AcrGrpcStream__GcOpenRes(tok, sid));
    return st1;
  }
}

/** Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {string} payload @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnSend(st, sid, payload, replyTo, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  const w = cons(replyTo, tok);
  if (((!ss.has(sid)) ||
    al_truthy(acr_grpc_stream__gcstreamDone((ss.get(sid) ?? null))) ||
    al_truthy(acr_grpc_stream__gcstreamLocalClosing((ss.get(sid) ?? null))) ||
    al_truthy(acr_grpc_stream__gcstreamLocalClosed((ss.get(sid) ?? null))) ||
    (!(acr_grpc_stream__gcstreamSendWaiter((ss.get(sid) ?? null)) === null)))) {
    acr_grpc_stream__gcAckBool(w, null);
    return st;
  } else if ((al_len(payload) > acr_grpc_stream__gcconnMaxSend(st))) {
    acr_grpc_stream__gcAckBool(w, null);
    return st;
  } else {
    const __xar_m = pb.grpcEncodeFrame(null, payload);
    if (false) {
      acr_grpc_stream__gcAckBool(w, null);
      return st;
    }
    if (false) {
      const s = (ss.get(sid) ?? null);
      const s1 = acr_grpc_stream__gcstreamWithSendWaiter(
        acr_grpc_stream__gcstreamWithOutBytes(
          acr_grpc_stream__gcstreamWithOut(
            s,
            acr_grpc_stream__mqPushOne(acr_grpc_stream__gcstreamOut(s), wire)
          ),
          al_wrap((acr_grpc_stream__gcstreamOutBytes(s) + al_len(wire)))
        ),
        w
      );
      return acr_grpc_stream__gcDrain(acr_grpc_stream__gcPut(st, sid, s1));
    }
    return null;
  }
}

/** Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnCloseSend(st, sid, replyTo, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  const w = cons(replyTo, tok);
  if (((!ss.has(sid)) || al_truthy(acr_grpc_stream__gcstreamDone((ss.get(sid) ?? null))))) {
    acr_grpc_stream__gcAckBool(w, null);
    return st;
  } else if (al_truthy(acr_grpc_stream__gcstreamLocalClosed((ss.get(sid) ?? null)))) {
    acr_grpc_stream__gcAckBool(w, true);
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const s1 = acr_grpc_stream__gcstreamWithCloseWaiter(acr_grpc_stream__gcstreamWithLocalClosing(s, true), w);
    return acr_grpc_stream__gcStreamTail(acr_grpc_stream__gcDrain(acr_grpc_stream__gcPut(st, sid, s1)), sid);
  }
}

/**
 * Credit stream receive window based solely on complete unconsumed queued messages (excluding the
 * in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
 * 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
 */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcCreditStream(st, sid) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const un = acr_grpc_stream__gcstreamUnacked(s);
    const mq = acr_grpc_stream__gcstreamInMsgs(s);
    if (((!al_truthy(acr_grpc_stream__gcstreamDone(s))) &&
      (un >= al_wrap(al_div(acr_grpc_stream__gcStreamWin(), 4n))) &&
      (acr_grpc_stream__mqPressureBytes(mq) < al_wrap(al_div(acr_grpc_stream__gcStreamWin(), 2n))) &&
      (acr_grpc_stream__msgqueueCount(mq) < acr_grpc_stream__mqMaxQueuedMsgs()))) {
      const s1 = acr_grpc_stream__gcstreamWithUnacked(
        acr_grpc_stream__gcstreamWithRecvWin(s, al_wrap((acr_grpc_stream__gcstreamRecvWin(s) + un))),
        0n
      );
      return acr_grpc_stream__gcPush(acr_grpc_stream__gcPut(st, sid, s1), h2.acrH2FrameWindowUpdate(sid, un));
    } else {
      return st;
    }
  }
}

/** Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnRecv(st, sid, replyTo, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  const w = cons(replyTo, tok);
  if ((!ss.has(sid))) {
    acr_grpc_stream__gcAckRecv(w, AcrGrpcStream__GrpcRecvErr(1n, "stream closed"));
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const mq = acr_grpc_stream__gcstreamInMsgs(s);
    if ((!al_truthy(acr_grpc_stream__mqEmptyP(mq)))) {
      const pr = acr_grpc_stream__mqPop(mq);
      const m = head(pr);
      if ((!(m === null))) {
        acr_grpc_stream__gcAckRecv(w, AcrGrpcStream__GrpcRecvMsg(m));
      }
      return acr_grpc_stream__gcCreditStream(acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithInMsgs(s, tail(pr))), sid);
    } else if (al_truthy(acr_grpc_stream__gcstreamDone(s))) {
      if ((acr_grpc_stream__gcstreamStatus(s) === 0n)) {
        acr_grpc_stream__gcAckRecv(w, AcrGrpcStream__GrpcRecvEof());
      } else {
        acr_grpc_stream__gcAckRecv(w, AcrGrpcStream__GrpcRecvErr(acr_grpc_stream__gcstreamStatus(s), acr_grpc_stream__gcstreamMessage(s)));
      }
      return st;
    } else {
      if ((!(acr_grpc_stream__gcstreamRecvWaiter(s) === null))) {
        acr_grpc_stream__gcAckRecv(acr_grpc_stream__gcstreamRecvWaiter(s), AcrGrpcStream__GrpcRecvErr(1n, "superseded recv"));
      }
      return acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithRecvWaiter(s, w));
    }
  }
}

/** Retract a timed-out recv waiter without cancelling the stream. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {bigint} tok @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnRecvCancel(st, sid, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const rw = acr_grpc_stream__gcstreamRecvWaiter(s);
    if (((!(rw === null)) && (tail(rw) === tok))) {
      return acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithRecvWaiter(s, null));
    } else {
      return st;
    }
  }
}

/** Retract a timed-out send waiter so subsequent sends are not wedged. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {bigint} tok @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnSendCancel(st, sid, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const sw = acr_grpc_stream__gcstreamSendWaiter(s);
    if (((!(sw === null)) && (tail(sw) === tok))) {
      return acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithSendWaiter(s, null));
    } else {
      return st;
    }
  }
}

/** Retract a timed-out close-send waiter without wedging the stream. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {bigint} tok @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnCloseSendCancel(st, sid, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const cw = acr_grpc_stream__gcstreamCloseWaiter(s);
    if (((!(cw === null)) && (tail(cw) === tok))) {
      return acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithCloseWaiter(s, null));
    } else {
      return st;
    }
  }
}

/** Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnCancel(st, sid) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  if ((!ss.has(sid))) {
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    const st1 = (
      al_truthy(acr_grpc_stream__gcstreamDone(s))
        ? st
        : acr_grpc_stream__gcPush(st, h2.acrH2FrameRstStream(sid, 8n))
    );
    acr_grpc_stream__gcAckBool(acr_grpc_stream__gcstreamSendWaiter(s), null);
    acr_grpc_stream__gcAckBool(acr_grpc_stream__gcstreamCloseWaiter(s), null);
    acr_grpc_stream__gcAckRecv(acr_grpc_stream__gcstreamRecvWaiter(s), AcrGrpcStream__GrpcRecvErr(1n, "cancelled"));
    acr_grpc_stream__gcAckFinish(acr_grpc_stream__gcstreamFinishWaiter(s), acr_grpc_stream__streamErr(1n, "cancelled"));
    return acr_grpc_stream__gcconnWithStreams(st1, mapDel(acr_grpc_stream__gcconnStreams(st1), sid));
  }
}

/** Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {Pid<AcrGrpcStream__GcReply>} replyTo @param {bigint} tok @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcOnFinish(st, sid, replyTo, tok) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  const w = cons(replyTo, tok);
  if ((!ss.has(sid))) {
    acr_grpc_stream__gcAckFinish(w, acr_grpc_stream__streamErr(1n, "stream closed"));
    return st;
  } else {
    const s = (ss.get(sid) ?? null);
    if (al_truthy(acr_grpc_stream__gcstreamDone(s))) {
      acr_grpc_stream__gcAckFinish(w, acr_grpc_stream__gcStreamResp(s));
      return acr_grpc_stream__gcconnWithStreams(st, mapDel(ss, sid));
    } else {
      return acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithFinishWaiter(s, w));
    }
  }
}

/** True when stream id sid is invalid or still idle on this client connection (even or >= next-sid). */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @returns {boolean} */
function acr_grpc_stream__gcIdleOrBadSidP(st, sid) {
  return (
    al_bool((sid <= 0n)) ||
    (al_bool(((sid & 1n) === 0n)) || al_bool((sid >= acr_grpc_stream__gcconnNextSid(st))))
  );
}

/** Interpret terminal gRPC status from response headers or trailers. */
// local
/** @param {bigint} httpStatus @param {ReadonlyMap<string, string>} hdrs @param {ReadonlyMap<string, string>} trl @param {boolean} trailersOnly @returns {[bigint, string]} */
function acr_grpc_stream__gcResolveStatus(httpStatus, hdrs, trl, trailersOnly) {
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
/** @param {AcrGrpcStream__GcConn} st @param {bigint} code @param {string} detail @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcFatal(st, code, detail) {
  const st1 = acr_grpc_stream__gcPush(st, h2.acrH2FrameGoaway(0n, code, detail));
  acr_grpc_stream__gcFlush(st1);
  acr_grpc_stream__gcClosedLoop(acr_grpc_stream__gcShutdown(st1, detail));
  return null;
}

/** Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames. */
// local
/** @param {AcrGrpcStream__GcConn} st @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcCtlReserve(st) {
  const nrecv = al_wrap((acr_grpc_stream__gcconnCtlRecv(st) + 1n));
  if ((nrecv > h2.acrH2MaxCtlFrames())) {
    return acr_grpc_stream__gcFatal(st, 11n, "control frame flood");
  } else {
    return acr_grpc_stream__gcconnWithCtlRecv(st, nrecv);
  }
}

/** Process a complete decoded HEADERS/CONTINUATION block for client stream sid. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {string} block @param {boolean} es @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcFinishHeaders(st, sid, block, es) {
  const __xar_m = gc.gsHpackDecode(acr_grpc_stream__gcconnDec(st), block, 0n, 0n, 0n, 0n, null);
  if (false) {
    return acr_grpc_stream__gcFatal(st, 9n, detail);
  }
  if (false) {
    const st1 = acr_grpc_stream__gcconnWithDec(st, dec1);
    const ss = acr_grpc_stream__gcconnStreams(st1);
    if (((!ss.has(sid)) || al_truthy(acr_grpc_stream__gcstreamDone((ss.get(sid) ?? null))))) {
      return st1;
    } else {
      const s = (ss.get(sid) ?? null);
      if ((!al_truthy(acr_grpc_stream__gcstreamHeadersDone(s)))) {
        const ph = h2c.parseHeaderBlock(pairs, 1n);
        const perr = h2c.h2parsedheadersErr(ph);
        const hst = h2c.h2parsedheadersStatus(ph);
        const clen = h2c.h2parsedheadersClen(ph);
        const hdrs = gc.mdDecode(h2c.h2parsedheadersHeaders(ph));
        if ((!(al_equal(perr, "")))) {
          return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, ("malformed response headers: " + perr), new Map());
        } else if (((hst >= 100n) && (hst < 200n))) {
          if ((al_truthy(es) || (hst === 101n))) {
            return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "invalid informational response", new Map());
          } else if ((acr_grpc_stream__gcstreamInterim(s) >= 8n)) {
            return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 11n)), sid, 13n, "too many interim responses", new Map());
          } else {
            return acr_grpc_stream__gcPut(st1, sid, acr_grpc_stream__gcstreamWithInterim(s, al_wrap((acr_grpc_stream__gcstreamInterim(s) + 1n))));
          }
        } else if ((al_truthy(es) && (clen > 0n))) {
          return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "content-length mismatch", new Map());
        } else if (al_truthy(es)) {
          const stMsg = acr_grpc_stream__gcResolveStatus(hst, hdrs, new Map(), true);
          const s1 = acr_grpc_stream__gcstreamWithClen(
            acr_grpc_stream__gcstreamWithHeaders(
              acr_grpc_stream__gcstreamWithHttpStatus(acr_grpc_stream__gcstreamWithHeadersDone(s, true), hst),
              hdrs
            ),
            clen
          );
          return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPut(st1, sid, s1), sid, head(stMsg), tail(stMsg), new Map());
        } else {
          return acr_grpc_stream__gcPut(st1, sid, acr_grpc_stream__gcstreamWithClen(
            acr_grpc_stream__gcstreamWithHeaders(
              acr_grpc_stream__gcstreamWithHttpStatus(acr_grpc_stream__gcstreamWithHeadersDone(s, true), hst),
              hdrs
            ),
            clen
          ));
        }
      } else if ((!al_truthy(es))) {
        return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "trailers without END_STREAM", new Map());
      } else if (((acr_grpc_stream__gcstreamClen(s) >= 0n) &&
        (!(acr_grpc_stream__gcstreamRecvBytes(s) === acr_grpc_stream__gcstreamClen(s))))) {
        return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "content-length mismatch", new Map());
      } else {
        const ph = h2c.parseHeaderBlock(pairs, 2n);
        const perr = h2c.h2parsedheadersErr(ph);
        if ((!(al_equal(perr, "")))) {
          return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, ("malformed trailers: " + perr), new Map());
        } else {
          const trl = gc.mdDecode(h2c.h2parsedheadersHeaders(ph));
          const fr = (
            al_truthy(acr_grpc_stream__grpcInputPendingP(acr_grpc_stream__gcstreamInBuf(s)))
              ? cons(13n, "truncated grpc response frame")
              : null
          );
          const stMsg = (
            (!(fr === null))
              ? fr
              : acr_grpc_stream__gcResolveStatus(acr_grpc_stream__gcstreamHttpStatus(s), acr_grpc_stream__gcstreamHeaders(s), trl, null)
          );
          return acr_grpc_stream__gcCompleteStream(st1, sid, head(stMsg), tail(stMsg), trl);
        }
      }
    }
  }
  return null;
}

/** Credit the connection receive window once a quarter of it is consumed. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} n @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcCreditConn(st, n) {
  const un = al_wrap((acr_grpc_stream__gcconnConnUnacked(st) + n));
  if ((un >= al_wrap(al_div(acr_grpc_stream__gcConnWin(), 4n)))) {
    return acr_grpc_stream__gcPush(acr_grpc_stream__gcconnWithConnUnacked(
      acr_grpc_stream__gcconnWithConnRecvWin(st, al_wrap((acr_grpc_stream__gcconnConnRecvWin(st) + un))),
      0n
    ), h2.acrH2FrameWindowUpdate(0n, un));
  } else {
    return acr_grpc_stream__gcconnWithConnUnacked(st, un);
  }
}

/** Handle an incoming DATA frame on client stream sid. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {h2.H2frame} frame @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcOnData(st, frame) {
  const sid = h2.h2frameStreamId(frame);
  const flags = h2.h2frameFlags(frame);
  const payload = h2.h2framePayload(frame);
  const n = al_len(payload);
  const es = al_bool((!((flags & 1n) === 0n)));
  const cwin = al_wrap((acr_grpc_stream__gcconnConnRecvWin(st) - n));
  if (al_truthy(acr_grpc_stream__gcIdleOrBadSidP(st, sid))) {
    return acr_grpc_stream__gcFatal(st, 1n, "DATA on idle or invalid stream");
  } else if ((cwin < 0n)) {
    return acr_grpc_stream__gcFatal(st, 3n, "connection receive window exceeded");
  } else {
    const st0 = acr_grpc_stream__gcCreditConn(acr_grpc_stream__gcconnWithConnRecvWin(st, cwin), n);
    const ss = acr_grpc_stream__gcconnStreams(st0);
    if (((!ss.has(sid)) || al_truthy(acr_grpc_stream__gcstreamDone((ss.get(sid) ?? null))))) {
      return st0;
    } else {
      const s = (ss.get(sid) ?? null);
      const swin = al_wrap((acr_grpc_stream__gcstreamRecvWin(s) - n));
      if ((!al_truthy(acr_grpc_stream__gcstreamHeadersDone(s)))) {
        return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st0, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "DATA before response HEADERS", new Map());
      } else if ((swin < 0n)) {
        return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st0, h2.acrH2FrameRstStream(sid, 3n)), sid, 13n, "stream flow control error", new Map());
      } else {
        const data = gc.stripData(flags, payload);
        const nbytes = al_wrap((acr_grpc_stream__gcstreamRecvBytes(s) + al_len(data)));
        const clen = acr_grpc_stream__gcstreamClen(s);
        if (((clen >= 0n) && ((nbytes > clen) || (al_truthy(es) && (!(nbytes === clen)))))) {
          return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st0, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "content-length mismatch", new Map());
        } else {
          const fr = acr_grpc_stream__grpcFeedFrames(acr_grpc_stream__gcstreamInBuf(s), data, acr_grpc_stream__gcconnMaxRecv(st0), es);
          const ferr = acr_grpc_stream__grpcfeedresErr(fr);
          const mq1 = acr_grpc_stream__mqPushList(acr_grpc_stream__gcstreamInMsgs(s), acr_grpc_stream__grpcfeedresMsgs(fr));
          const rw = acr_grpc_stream__gcstreamRecvWaiter(s);
          const deliver = (al_bool((!(rw === null))) && al_bool((!al_truthy(acr_grpc_stream__mqEmptyP(mq1)))));
          const popRes = (al_truthy(deliver) ? acr_grpc_stream__mqPop(mq1) : cons(null, mq1));
          const popM = head(popRes);
          const remMq = tail(popRes);
          const s1 = acr_grpc_stream__gcstreamWithRecvBytes(
            acr_grpc_stream__gcstreamWithRecvWaiter(
              acr_grpc_stream__gcstreamWithInMsgs(
                acr_grpc_stream__gcstreamWithInBuf(
                  acr_grpc_stream__gcstreamWithUnacked(
                    acr_grpc_stream__gcstreamWithRecvWin(s, swin),
                    al_wrap((acr_grpc_stream__gcstreamUnacked(s) + n))
                  ),
                  acr_grpc_stream__grpcfeedresBuf(fr)
                ),
                remMq
              ),
              (al_truthy(deliver) ? null : rw)
            ),
            nbytes
          );
          const st1 = acr_grpc_stream__gcCreditStream(acr_grpc_stream__gcPut(st0, sid, s1), sid);
          if ((al_truthy(deliver) && (!(popM === null)))) {
            acr_grpc_stream__gcAckRecv(rw, AcrGrpcStream__GrpcRecvMsg(popM));
          }
          if ((!(ferr === null))) {
            return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st1, h2.acrH2FrameRstStream(sid, 8n)), sid, head(ferr), tail(ferr), new Map());
          } else if (al_truthy(es)) {
            const stMsg = acr_grpc_stream__gcResolveStatus(acr_grpc_stream__gcstreamHttpStatus(s1), acr_grpc_stream__gcstreamHeaders(s1), new Map(), al_bool((nbytes === 0n)));
            return acr_grpc_stream__gcCompleteStream(st1, sid, head(stMsg), tail(stMsg), new Map());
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
/** @param {ReadonlyMap<bigint, AcrGrpcStream__GcStream>} ss @param {readonly bigint[]} ks @param {bigint} best @returns {bigint} */
function acr_grpc_stream__gcMaxWin(ss, ks, best) {
  if ((ks === null)) {
    return best;
  } else {
    const s = (ss.get(head(ks)) ?? null);
    if (al_truthy(acr_grpc_stream__gcstreamDone(s))) {
      return acr_grpc_stream__gcMaxWin(ss, tail(ks), best);
    } else {
      const w = acr_grpc_stream__gcstreamSendWin(s);
      return acr_grpc_stream__gcMaxWin(ss, tail(ks), ((w > best) ? w : best));
    }
  }
}

/** Adjust every active stream send window by delta in one linear pass (overflow already checked against peak). */
// local
/** @param {ReadonlyMap<bigint, AcrGrpcStream__GcStream>} ss @param {readonly bigint[]} ks @param {bigint} delta @returns {ReadonlyMap<bigint, AcrGrpcStream__GcStream>} */
function acr_grpc_stream__gcAdjustWins(ss, ks, delta) {
  if ((ks === null)) {
    return ss;
  } else {
    const sid = head(ks);
    const s = (ss.get(sid) ?? null);
    if (al_truthy(acr_grpc_stream__gcstreamDone(s))) {
      return acr_grpc_stream__gcAdjustWins(ss, tail(ks), delta);
    } else {
      return acr_grpc_stream__gcAdjustWins(mapPut(ss, sid, acr_grpc_stream__gcstreamWithSendWin(s, al_wrap((acr_grpc_stream__gcstreamSendWin(s) + delta)))), tail(ks), delta);
    }
  }
}

/** Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st). */
// local
/** @param {AcrGrpcStream__GcConn} st @param {string} p @param {bigint} _off @returns {[bigint, AcrGrpcStream__GcConn]} */
function acr_grpc_stream__gcSettingsLoop(st, p, _off) {
  const ss = acr_grpc_stream__gcconnStreams(st);
  const oldIw = acr_grpc_stream__gcconnPeerInitWin(st);
  const mw = (
    al_truthy(gc.grpcSettingsHasIwsP(p, 0n, al_len(p)))
      ? acr_grpc_stream__gcMaxWin(ss, mapKeys(ss), -4294967296n)
      : -4294967296n
  );
  const res = gc.grpcParseSettings(
    p,
    oldIw,
    mw,
    acr_grpc_stream__gcconnPeerMaxFrame(st),
    acr_grpc_stream__gcconnPeerMaxStreams(st),
    true
  );
  const err = gc.grpcsettingsErr(res);
  if ((!(err === 0n))) {
    return cons(err, st);
  } else {
    const enc0 = acr_grpc_stream__gcconnEnc(st);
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
    const ss1 = ((delta === 0n) ? ss : acr_grpc_stream__gcAdjustWins(ss, mapKeys(ss), delta));
    return cons(
      0n,
      acr_grpc_stream__gcconnWithPeerMaxStreams(
        acr_grpc_stream__gcconnWithPeerMaxFrame(
          acr_grpc_stream__gcconnWithPeerInitWin(
            acr_grpc_stream__gcconnWithStreams(acr_grpc_stream__gcconnWithEnc(st, enc1), ss1),
            iw
          ),
          gc.grpcsettingsMf(res)
        ),
        gc.grpcsettingsMs(res)
      )
    );
  }
}

/** Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {bigint} sid @param {bigint} inc @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcOnWindowUpdate(st, sid, inc) {
  if (((inc === 0n) && (sid === 0n))) {
    return acr_grpc_stream__gcFatal(st, 1n, "zero connection WINDOW_UPDATE");
  } else if ((inc === 0n)) {
    if (acr_grpc_stream__gcconnStreams(st).has(sid)) {
      return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st, h2.acrH2FrameRstStream(sid, 1n)), sid, 13n, "zero stream WINDOW_UPDATE", new Map());
    } else if (((sid >= acr_grpc_stream__gcconnNextSid(st)) || ((sid & 1n) === 0n))) {
      return acr_grpc_stream__gcFatal(st, 1n, "zero WINDOW_UPDATE on idle stream");
    } else {
      return acr_grpc_stream__gcPush(st, h2.acrH2FrameRstStream(sid, 1n));
    }
  } else if ((sid === 0n)) {
    const nw = al_wrap((acr_grpc_stream__gcconnConnSendWin(st) + inc));
    if ((nw > 2147483647n)) {
      return acr_grpc_stream__gcFatal(st, 3n, "connection window overflow");
    } else {
      return acr_grpc_stream__gcDrain(acr_grpc_stream__gcconnWithConnSendWin(st, nw));
    }
  } else if (acr_grpc_stream__gcconnStreams(st).has(sid)) {
    const s = (acr_grpc_stream__gcconnStreams(st).get(sid) ?? null);
    const nw = al_wrap((acr_grpc_stream__gcstreamSendWin(s) + inc));
    if ((nw > 2147483647n)) {
      return acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st, h2.acrH2FrameRstStream(sid, 3n)), sid, 13n, "stream send window overflow", new Map());
    } else {
      return acr_grpc_stream__gcDrain(acr_grpc_stream__gcPut(st, sid, acr_grpc_stream__gcstreamWithSendWin(s, nw)));
    }
  } else if (al_truthy(acr_grpc_stream__gcIdleOrBadSidP(st, sid))) {
    return acr_grpc_stream__gcFatal(st, 1n, "WINDOW_UPDATE on idle or invalid stream");
  } else {
    return st;
  }
}

/** Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {readonly bigint[]} ks @param {bigint} lastSid @param {bigint} code @param {string} detail @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcFailStreams(st, ks, lastSid, code, detail) {
  if ((ks === null)) {
    return st;
  } else {
    const sid = head(ks);
    return acr_grpc_stream__gcFailStreams(((sid > lastSid) ? acr_grpc_stream__gcCompleteStream(st, sid, code, detail, new Map()) : st), tail(ks), lastSid, code, detail);
  }
}

/** Dispatch one incoming HTTP/2 frame on the streaming client connection. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {h2.H2frame} frame @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcOnFrame(st, frame) {
  const ftype = h2.h2frameFtype(frame);
  const flags = h2.h2frameFlags(frame);
  const sid = h2.h2frameStreamId(frame);
  const payload = h2.h2framePayload(frame);
  if ((!(acr_grpc_stream__gcconnContSid(st) === 0n))) {
    if (((!(ftype === 9n)) || (!(sid === acr_grpc_stream__gcconnContSid(st))))) {
      return acr_grpc_stream__gcFatal(st, 1n, "expected CONTINUATION");
    } else {
      const chunks = cons(payload, acr_grpc_stream__gcconnContChunks(st));
      if (((al_len(chunks) > 64n) || (gc.chunksLen(chunks, 0n) > 262144n))) {
        return acr_grpc_stream__gcFatal(st, 11n, "header block too large");
      } else if (((flags & 4n) === 0n)) {
        return acr_grpc_stream__gcconnWithContChunks(st, chunks);
      } else {
        return acr_grpc_stream__gcFinishHeaders(acr_grpc_stream__gcconnWithContEs(
          acr_grpc_stream__gcconnWithContChunks(acr_grpc_stream__gcconnWithContSid(st, 0n), null),
          null
        ), sid, bytesConcat(reverse(chunks)), acr_grpc_stream__gcconnContEs(st));
      }
    }
  } else if (((!al_truthy(acr_grpc_stream__gcconnGotSettings(st))) &&
    (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
    return acr_grpc_stream__gcFatal(st, 1n, "first server frame must be SETTINGS");
  } else if ((ftype === 0n)) {
    return acr_grpc_stream__gcOnData(st, frame);
  } else if ((ftype === 1n)) {
    if (al_truthy(acr_grpc_stream__gcIdleOrBadSidP(st, sid))) {
      return acr_grpc_stream__gcFatal(st, 1n, "HEADERS on idle or invalid stream");
    } else {
      const es = al_bool((!((flags & 1n) === 0n)));
      const eh = al_bool((!((flags & 4n) === 0n)));
      const block = gc.stripHeaders(flags, payload);
      if (al_truthy(eh)) {
        return acr_grpc_stream__gcFinishHeaders(st, sid, block, es);
      } else {
        return acr_grpc_stream__gcconnWithContEs(
          acr_grpc_stream__gcconnWithContChunks(acr_grpc_stream__gcconnWithContSid(st, sid), [block]),
          es
        );
      }
    }
  } else if ((ftype === 3n)) {
    if (al_truthy(acr_grpc_stream__gcIdleOrBadSidP(st, sid))) {
      return acr_grpc_stream__gcFatal(st, 1n, "RST_STREAM on idle or invalid stream");
    } else {
      const ecode = gc.rdU32(payload, 0n);
      return acr_grpc_stream__gcCompleteStream(st, sid, ((ecode === 8n) ? 1n : ((ecode === 7n) ? 14n : ((ecode === 11n) ? 8n : 13n))), ("stream reset (HTTP/2 error " + al_str(ecode) + ")"), new Map());
    }
  } else if ((ftype === 4n)) {
    if ((!((flags & 1n) === 0n))) {
      return st;
    } else {
      const r = acr_grpc_stream__gcSettingsLoop(st, payload, 0n);
      if ((!(head(r) === 0n))) {
        return acr_grpc_stream__gcFatal(st, head(r), "invalid SETTINGS");
      } else {
        const st1 = acr_grpc_stream__gcCtlReserve(acr_grpc_stream__gcconnWithGotSettings(tail(r), true));
        if ((st1 === null)) {
          return null;
        } else {
          return acr_grpc_stream__gcDrain(acr_grpc_stream__gcPush(st1, h2.acrH2FrameSettingsAck()));
        }
      }
    }
  } else if ((ftype === 5n)) {
    return acr_grpc_stream__gcFatal(st, 1n, "PUSH_PROMISE received with ENABLE_PUSH=0");
  } else if ((ftype === 6n)) {
    if ((!((flags & 1n) === 0n))) {
      return st;
    } else {
      const st1 = acr_grpc_stream__gcCtlReserve(st);
      if ((st1 === null)) {
        return null;
      } else {
        return acr_grpc_stream__gcPush(st1, h2.acrH2FramePing(payload, true));
      }
    }
  } else if ((ftype === 7n)) {
    const lsid = (gc.rdU32(payload, 0n) & 2147483647n);
    const ecode = gc.rdU32(payload, 4n);
    return acr_grpc_stream__gcFailStreams(acr_grpc_stream__gcconnWithGoawayIn(st, true), mapKeys(acr_grpc_stream__gcconnStreams(st)), lsid, 14n, ("connection GOAWAY (HTTP/2 error " + al_str(ecode) + ")"));
  } else if ((ftype === 8n)) {
    return acr_grpc_stream__gcOnWindowUpdate(st, sid, (gc.rdU32(payload, 0n) & 2147483647n));
  } else if ((ftype === 9n)) {
    return acr_grpc_stream__gcFatal(st, 1n, "unexpected CONTINUATION");
  } else {
    return st;
  }
}

/** Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL). */
// local
/** @param {AcrGrpcStream__GcConn} st @param {readonly bigint[]} ks @param {bigint} now @caps (!actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcExpireDue(st, ks, now) {
  if ((ks === null)) {
    return st;
  } else {
    const sid = head(ks);
    const s = (acr_grpc_stream__gcconnStreams(st).get(sid) ?? null);
    const d = acr_grpc_stream__gcstreamDeadline(s);
    return acr_grpc_stream__gcExpireDue((
      ((!al_truthy(acr_grpc_stream__gcstreamDone(s))) && (d > 0n) && (d <= now))
        ? acr_grpc_stream__gcCompleteStream(acr_grpc_stream__gcPush(st, h2.acrH2FrameRstStream(sid, 8n)), sid, 4n, "deadline exceeded", new Map())
        : st
    ), tail(ks), now);
  }
}

/** Earliest active stream deadline in ns, or 0 when no active stream has a deadline. */
// local
/** @param {ReadonlyMap<bigint, AcrGrpcStream__GcStream>} ss @param {readonly bigint[]} ks @param {bigint} best @returns {bigint} */
function acr_grpc_stream__gcNextDeadline(ss, ks, best) {
  if ((ks === null)) {
    return best;
  } else {
    const s = (ss.get(head(ks)) ?? null);
    const d = acr_grpc_stream__gcstreamDeadline(s);
    const next = (
      ((!al_truthy(acr_grpc_stream__gcstreamDone(s))) && (d > 0n) && ((best === 0n) || (d < best)))
        ? d
        : best
    );
    return acr_grpc_stream__gcNextDeadline(ss, tail(ks), next);
  }
}

/** Flush buffered outbound frames to the transport. */
// local
/** @param {AcrGrpcStream__GcConn} st @caps (!io !actors !try) @returns {boolean} */
function acr_grpc_stream__gcFlush(st) {
  const wb = acr_grpc_stream__gcconnWbuf(st);
  if ((wb === null)) {
    return true;
  } else {
    return gt.trWriteAll(acr_grpc_stream__gcconnTr(st), bytesConcat(reverse(wb)), 10000n);
  }
}

/** Shutdown transport and mark every unfinished stream failed with UNAVAILABLE. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {string} detail @caps (!io !actors !try) @returns {AcrGrpcStream__GcConn} */
function acr_grpc_stream__gcShutdown(st, detail) {
  gt.trClose(acr_grpc_stream__gcconnTr(st));
  return acr_grpc_stream__gcFailStreams(st, mapKeys(acr_grpc_stream__gcconnStreams(st)), 0n, 14n, detail);
}

/** Serve remaining buffered messages and final responses after transport EOF until closed or empty. */
// local
/** @param {AcrGrpcStream__GcConn} st @caps (!actors !try) @returns {string} */
function acr_grpc_stream__gcClosedLoop(st) {
  if ((al_len(acr_grpc_stream__gcconnStreams(st)) === 0n)) {
    return sym("closed");
  } else {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return sym("closed");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcRecv")) {
        const sid = __xar_m.sid;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return acr_grpc_stream__gcClosedLoop(acr_grpc_stream__gcOnRecv(st, sid, replyTo, tok));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcFinish")) {
        const sid = __xar_m.sid;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return acr_grpc_stream__gcClosedLoop(acr_grpc_stream__gcOnFinish(st, sid, replyTo, tok));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcSend")) {
        const _sid = __xar_m.sid;
        const _p = __xar_m.payload;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        gt.grpcSend(replyTo, AcrGrpcStream__GcBoolRes(tok, null));
        return acr_grpc_stream__gcClosedLoop(st);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcCloseSend")) {
        const _sid = __xar_m.sid;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        gt.grpcSend(replyTo, AcrGrpcStream__GcBoolRes(tok, null));
        return acr_grpc_stream__gcClosedLoop(st);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcOpen")) {
        const _p = __xar_m.path;
        const _m = __xar_m.md;
        const _t = __xar_m.timeoutMs;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        gt.grpcSend(replyTo, AcrGrpcStream__GcOpenRes(tok, -1n));
        return acr_grpc_stream__gcClosedLoop(st);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcCancel")) {
        const sid = __xar_m.sid;
        return acr_grpc_stream__gcClosedLoop(acr_grpc_stream__gcOnCancel(st, sid));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcClose")) {
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        gt.grpcSend(replyTo, AcrGrpcStream__GcBoolRes(tok, true));
        return sym("closed");
      }
      return null;
    }
  }
}

/** Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing). */
// local
/** @param {h2.H2transport} tr @param {string} buf @param {bigint} off @param {Pid<AcrGrpcStream__GcMsg>} coord @caps (!io !actors !try) @returns {string} */
function acr_grpc_stream__gcReaderLoop(tr, buf, off, coord) {
  const __xar_m = acr_grpc_stream__gsReadFrameStep(tr, buf, off);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GsRfOk")) {
    const frame = __xar_m.frame;
    const nbuf = __xar_m.buf;
    const noff = __xar_m.off;
    if ((!(al_truthy(gt.grpcSend(coord, AcrGrpcStream__GcInFrame(frame)))))) {
      return sym("coord-gone");
    } else {
      const __xar_msg = recvTimeout(20000n); // recv-match
      if (__xar_msg === null) {
        return sym("coord-timeout");
      } else {
        const __xar_m_2 = __xar_msg[1];
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrGrpcStream__GcReadNext")) {
          return acr_grpc_stream__gcReaderLoop(tr, nbuf, noff, coord);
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
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GsRfErr")) {
    const code = __xar_m.code;
    const detail = __xar_m.detail;
    gt.grpcSend(coord, AcrGrpcStream__GcInEnd(code, detail));
    return sym("proto-err");
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GsRfEof")) {
    gt.grpcSend(coord, AcrGrpcStream__GcInEnd(0n, "eof"));
    return sym("eof");
  }
  return null;
}

/** Handle one coordinator message, returning updated state or nil when connection closed. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {Pid<AcrGrpcStream__GcReadAck>} reader @param {bigint} until @caps (!io !actors !try) @returns {(AcrGrpcStream__GcConn | null)} */
function acr_grpc_stream__gcHandleMsg(st, reader, until) {
  const waitMs = ((until > 0n) ? gc.msUntil(until, net.acrMonotonicNs()) : 60000n);
  const __xar_msg = recvTimeout(waitMs); // recv-match
  if (__xar_msg === null) {
    return st;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcInFrame")) {
      const frame = __xar_m.frame;
      if (al_truthy(gt.grpcSend(reader, AcrGrpcStream__GcReadNext()))) {
        return acr_grpc_stream__gcOnFrame(st, frame);
      } else {
        acr_grpc_stream__gcShutdown(st, "reader unavailable");
        return null;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcInEnd")) {
      const code = __xar_m.code;
      const detail = __xar_m.detail;
      if ((code === 0n)) {
        const st1 = acr_grpc_stream__gcShutdown(st, detail);
        acr_grpc_stream__gcClosedLoop(st1);
        return null;
      } else {
        return acr_grpc_stream__gcFatal(st, code, detail);
      }
    }
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const p = head(tail(__xar_m));
      if (al_equal(p, reader)) {
        const st1 = acr_grpc_stream__gcShutdown(st, "connection closed");
        acr_grpc_stream__gcClosedLoop(st1);
        return null;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcOpen")) {
      const path = __xar_m.path;
      const md = __xar_m.md;
      const tmo = __xar_m.timeoutMs;
      const replyTo = __xar_m.replyTo;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnOpen(st, path, md, tmo, replyTo, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcSend")) {
      const sid = __xar_m.sid;
      const payload = __xar_m.payload;
      const replyTo = __xar_m.replyTo;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnSend(st, sid, payload, replyTo, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcSendCancel")) {
      const sid = __xar_m.sid;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnSendCancel(st, sid, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcCloseSend")) {
      const sid = __xar_m.sid;
      const replyTo = __xar_m.replyTo;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnCloseSend(st, sid, replyTo, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcCloseSendCancel")) {
      const sid = __xar_m.sid;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnCloseSendCancel(st, sid, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcRecv")) {
      const sid = __xar_m.sid;
      const replyTo = __xar_m.replyTo;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnRecv(st, sid, replyTo, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcRecvCancel")) {
      const sid = __xar_m.sid;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnRecvCancel(st, sid, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcCancel")) {
      const sid = __xar_m.sid;
      return acr_grpc_stream__gcOnCancel(st, sid);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcFinish")) {
      const sid = __xar_m.sid;
      const replyTo = __xar_m.replyTo;
      const tok = __xar_m.tok;
      return acr_grpc_stream__gcOnFinish(st, sid, replyTo, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcClose")) {
      const replyTo = __xar_m.replyTo;
      const tok = __xar_m.tok;
      const st1 = acr_grpc_stream__gcPush(st, h2.acrH2FrameGoaway(0n, 0n, "client close"));
      acr_grpc_stream__gcFlush(st1);
      const ok = gt.trClose(acr_grpc_stream__gcconnTr(st1));
      acr_grpc_stream__gcFailStreams(st1, mapKeys(acr_grpc_stream__gcconnStreams(st1)), 0n, 14n, "client closed");
      gt.grpcSend(replyTo, AcrGrpcStream__GcBoolRes(tok, ok));
      return null;
    }
    return null;
  }
}

/** Main coordinator loop for a streaming gRPC client connection. */
// local
/** @param {AcrGrpcStream__GcConn} st @param {Pid<AcrGrpcStream__GcReadAck>} reader @caps (!io !actors !try) @returns {string} */
function acr_grpc_stream__gcLoop(st, reader) {
  const now = net.acrMonotonicNs();
  const s0 = acr_grpc_stream__gcDrain(acr_grpc_stream__gcExpireDue(st, mapKeys(acr_grpc_stream__gcconnStreams(st)), now));
  if ((!al_truthy(acr_grpc_stream__gcFlush(s0)))) {
    acr_grpc_stream__gcShutdown(s0, "write failed");
    return sym("write-failed");
  } else {
    const s1 = acr_grpc_stream__gcconnWithWbuf(s0, null);
    const until = acr_grpc_stream__gcNextDeadline(acr_grpc_stream__gcconnStreams(s1), mapKeys(acr_grpc_stream__gcconnStreams(s1)), 0n);
    const r = acr_grpc_stream__gcHandleMsg(s1, reader, until);
    if ((r === null)) {
      return sym("closed");
    } else {
      return acr_grpc_stream__gcLoop(r, reader);
    }
  }
}

/** Start a streaming client coordinator over transport tr. */
// local
/** @param {h2.H2transport} tr @param {(Pid<gt.Grpctlsctl> | null)} ctl @param {string} scheme @param {string} auth @param {bigint} cipher @param {string} alpn @param {string} peerCert @param {bigint} maxRecv @param {bigint} maxSend @caps (!io !actors !try) @returns {(AcrGrpcStream__GrpcStreamConn | null)} */
function acr_grpc_stream__gcStartConn(tr, ctl, scheme, auth, cipher, alpn, peerCert, maxRecv, maxSend) {
  const initWire = (h2.acrH2Preface() + h2.acrH2FrameSettings([cons(2n, 0n), cons(4n, acr_grpc_stream__gcStreamWin()), cons(5n, 16384n), cons(6n, 65536n)]) + h2.acrH2FrameWindowUpdate(0n, al_wrap((acr_grpc_stream__gcConnWin() - 65535n))));
  const mr = ((maxRecv > 0n) ? gc.imin(maxRecv, 16777216n) : 4194304n);
  const ms = ((maxSend > 0n) ? gc.imin(maxSend, 16777216n) : 4194304n);
  if ((!(al_truthy(gt.trWriteAll(tr, initWire, 10000n))))) {
    gt.trClose(tr);
    return null;
  } else {
    const coord = spawn(
      (() => {
        const me = self();
        const reader = spawn(
          (() => {
            monitor(me);
            gt.trWatch(tr);
            return acr_grpc_stream__gcReaderLoop(tr, "", 0n, me);
          }),
          null
        );
        const st = acr_grpc_stream__makeGcconn(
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
          acr_grpc_stream__gcConnWin(),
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
        return acr_grpc_stream__gcLoop(st, reader);
      }),
      null
    );
    return acr_grpc_stream__makeGrpcstreamconn(coord, tr, ctl, auth, cipher, alpn, peerCert);
  }
}

/** Connect a cleartext h2c streaming gRPC client with explicit message size bounds. */
/** @param {string} host @param {bigint} port @param {bigint} maxRecv @param {bigint} maxSend @caps (!io !actors !try) @returns {(AcrGrpcStream__GrpcStreamConn | null)} */
function acr_grpc_stream__grpcStreamConnectOpts(host, port, maxRecv, maxSend) {
  const fd = net.acrTcpConnectOpt(host, port, 10000n);
  if ((fd === null)) {
    return null;
  } else {
    return acr_grpc_stream__gcStartConn(h2.h2tcptransport(fd), null, "http", (host + ":" + al_str(port)), 0n, "", "", maxRecv, maxSend);
  }
}

/** Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds. */
/** @param {string} host @param {bigint} port @caps (!io !actors !try) @returns {(AcrGrpcStream__GrpcStreamConn | null)} */
function acr_grpc_stream__grpcStreamConnect(host, port) {
  return acr_grpc_stream__grpcStreamConnectOpts(host, port, 4194304n, 4194304n);
}

/** Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds. */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @param {bigint} maxRecv @param {bigint} maxSend @caps (!io !fs-ro !actors !try) @returns {(AcrGrpcStream__GrpcStreamConn | null)} */
function acr_grpc_stream__grpcStreamConnectTlsOpts(host, port, sni, opts, maxRecv, maxSend) {
  const link = acr_grpc_stream__grpcH2ConnectTls(host, port, sni, opts);
  if ((link === null)) {
    return null;
  } else {
    const auth = (((al_len(sni) > 0n) ? sni : host) + ":" + al_str(port));
    return acr_grpc_stream__gcStartConn(acr_grpc_stream__grpctlslinkTransport(link), acr_grpc_stream__grpctlslinkCtl(link), "https", auth, acr_grpc_stream__grpctlslinkCipher(link), acr_grpc_stream__grpctlslinkAlpn(link), acr_grpc_stream__grpctlslinkPeerCert(link), maxRecv, maxSend);
  }
}

/** Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds. */
/** @param {string} host @param {bigint} port @param {string} sni @param {ReadonlyMap<string, string>} opts @caps (!io !fs-ro !actors !try) @returns {(AcrGrpcStream__GrpcStreamConn | null)} */
function acr_grpc_stream__grpcStreamConnectTls(host, port, sni, opts) {
  return acr_grpc_stream__grpcStreamConnectTlsOpts(host, port, sni, opts, 4194304n, 4194304n);
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_grpc_stream____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors). */
// local
/** @param {Pid<AcrGrpcStream__GcMsg>} coord @param {bigint} tok @param {bigint} slice @param {bigint} rem @caps !actors @returns {(AcrGrpcStream__GcReply | null)} */
function acr_grpc_stream__awaitGcReply(coord, tok, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcOpenRes")) {
        const t0 = __xar_m.tok;
        const s = __xar_m.sid;
        if ((t0 === tok)) {
          return AcrGrpcStream__GcOpenRes(t0, s);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcBoolRes")) {
        const t0 = __xar_m.tok;
        const ok = __xar_m.ok;
        if ((t0 === tok)) {
          return AcrGrpcStream__GcBoolRes(t0, ok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcRecvRes")) {
        const t0 = __xar_m.tok;
        const item = __xar_m.item;
        if ((t0 === tok)) {
          return AcrGrpcStream__GcRecvRes(t0, item);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcFinishRes")) {
        const t0 = __xar_m.tok;
        const resp = __xar_m.resp;
        if ((t0 === tok)) {
          return AcrGrpcStream__GcFinishRes(t0, resp);
        }
      }
      return null;
    }
  })();
  if ((!(got === null))) {
    return got;
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))) {
    return acr_grpc_stream__awaitGcReply(coord, tok, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    return acr_grpc_stream__awaitGcReply(coord, tok, 0n, 0n);
  }
}

/** Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid. */
// local
/** @param {AcrGrpcStream__GrpcStreamConn} conn @param {string} service @param {string} method @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrGrpcStream__GrpcClientStream | null)} */
function acr_grpc_stream__openStreamImpl(conn, service, method, md, timeoutMs) {
  const coord = acr_grpc_stream__grpcstreamconnCoord(conn);
  if ((!al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)))) {
    return null;
  } else {
    const path = ("/" + service + "/" + method);
    const tok = net.acrMonotonicNs();
    const deadline = ((timeoutMs > 0n) ? al_wrap((tok + al_wrap((gc.imin(timeoutMs, 86400000n) * 1000000n)))) : 0n);
    const me = self();
    send(coord, AcrGrpcStream__GcOpen(path, md, timeoutMs, me, tok));
    const sid = (() => {
      const __xar_m = acr_grpc_stream__awaitGcReply(coord, tok, 25n, 10000n);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcOpenRes")) {
        const s = __xar_m.sid;
        return s;
      }
      return -1n;
    })();
    if ((sid < 0n)) {
      return null;
    } else {
      return acr_grpc_stream__makeGrpcclientstream(coord, sid, deadline);
    }
  }
}

/** Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened. */
/** @param {AcrGrpcStream__GrpcStreamConn} conn @param {string} service @param {string} method @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrGrpcStream__GrpcClientStream | null)} */
function acr_grpc_stream__grpcOpenBidi(conn, service, method, md, timeoutMs) {
  return acr_grpc_stream__openStreamImpl(conn, service, method, md, timeoutMs);
}

/** Open a client-streaming RPC on conn; returns nil if the stream cannot be opened. */
/** @param {AcrGrpcStream__GrpcStreamConn} conn @param {string} service @param {string} method @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrGrpcStream__GrpcClientStream | null)} */
function acr_grpc_stream__grpcOpenClientStream(conn, service, method, md, timeoutMs) {
  return acr_grpc_stream__openStreamImpl(conn, service, method, md, timeoutMs);
}

/** Remaining wait budget in ms for a client stream operation (clamped to cap-ms). */
// local
/** @param {AcrGrpcStream__GrpcClientStream} cs @param {bigint} capMs @caps !io @returns {bigint} */
function acr_grpc_stream__streamWaitMs(cs, capMs) {
  const d = acr_grpc_stream__grpcclientstreamDeadline(cs);
  if ((d > 0n)) {
    return gc.imin(capMs, al_wrap((gc.msUntil(d, net.acrMonotonicNs()) + 2000n)));
  } else {
    return capMs;
  }
}

/** Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed. */
/** @param {AcrGrpcStream__GrpcClientStream} cs @param {string} payload @caps (!io !actors) @returns {boolean} */
function acr_grpc_stream__grpcClientSend(cs, payload) {
  const coord = acr_grpc_stream__grpcclientstreamCoord(cs);
  if ((!al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)))) {
    return null;
  } else {
    const sid = acr_grpc_stream__grpcclientstreamSid(cs);
    const tok = net.acrMonotonicNs();
    const me = self();
    const wait = acr_grpc_stream__streamWaitMs(cs, 60000n);
    send(coord, AcrGrpcStream__GcSend(sid, payload, me, tok));
    const __xar_m = acr_grpc_stream__awaitGcReply(coord, tok, 25n, wait);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcBoolRes")) {
      const ok = __xar_m.ok;
      return ok;
    }
    if (al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))) {
      send(coord, AcrGrpcStream__GcSendCancel(sid, tok));
    }
    return null;
  }
}

/** Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages. */
/** @param {AcrGrpcStream__GrpcClientStream} cs @caps (!io !actors) @returns {boolean} */
function acr_grpc_stream__grpcClientCloseSend(cs) {
  const coord = acr_grpc_stream__grpcclientstreamCoord(cs);
  if ((!al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)))) {
    return null;
  } else {
    const sid = acr_grpc_stream__grpcclientstreamSid(cs);
    const tok = net.acrMonotonicNs();
    const me = self();
    const wait = acr_grpc_stream__streamWaitMs(cs, 30000n);
    send(coord, AcrGrpcStream__GcCloseSend(sid, me, tok));
    const __xar_m = acr_grpc_stream__awaitGcReply(coord, tok, 25n, wait);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcBoolRes")) {
      const ok = __xar_m.ok;
      return ok;
    }
    if (al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))) {
      send(coord, AcrGrpcStream__GcCloseSendCancel(sid, tok));
    }
    return null;
  }
}

/** Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms. */
/** @param {AcrGrpcStream__GrpcClientStream} cs @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpcStream__GrpcRecvItem} */
function acr_grpc_stream__grpcClientRecvTimeout(cs, timeoutMs) {
  const coord = acr_grpc_stream__grpcclientstreamCoord(cs);
  if ((!al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)))) {
    return AcrGrpcStream__GrpcRecvErr(14n, "connection closed");
  } else {
    const sid = acr_grpc_stream__grpcclientstreamSid(cs);
    const tok = net.acrMonotonicNs();
    const me = self();
    const wait = ((timeoutMs > 0n) ? timeoutMs : acr_grpc_stream__streamWaitMs(cs, 60000n));
    send(coord, AcrGrpcStream__GcRecv(sid, me, tok));
    const __xar_m = acr_grpc_stream__awaitGcReply(coord, tok, 25n, wait);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcRecvRes")) {
      const item = __xar_m.item;
      return item;
    }
    if (al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))) {
      send(coord, AcrGrpcStream__GcRecvCancel(sid, tok));
      return AcrGrpcStream__GrpcRecvErr(4n, "recv timeout");
    } else {
      return AcrGrpcStream__GrpcRecvErr(14n, "connection closed");
    }
  }
}

/** Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline. */
/** @param {AcrGrpcStream__GrpcClientStream} cs @caps (!io !actors) @returns {AcrGrpcStream__GrpcRecvItem} */
function acr_grpc_stream__grpcClientRecv(cs) {
  return acr_grpc_stream__grpcClientRecvTimeout(cs, 0n);
}

/** Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL). */
/** @param {AcrGrpcStream__GrpcClientStream} cs @caps !actors @returns {boolean} */
function acr_grpc_stream__grpcClientCancel(cs) {
  send(
    acr_grpc_stream__grpcclientstreamCoord(cs),
    AcrGrpcStream__GcCancel(acr_grpc_stream__grpcclientstreamSid(cs))
  );
  return true;
}

/** Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages. */
/** @param {AcrGrpcStream__GrpcClientStream} cs @caps (!io !actors) @returns {AcrGrpcStream__GrpcStreamResponse} */
function acr_grpc_stream__grpcClientFinish(cs) {
  const coord = acr_grpc_stream__grpcclientstreamCoord(cs);
  if ((!al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord)))) {
    return acr_grpc_stream__streamErr(14n, "connection closed");
  } else {
    const tok = net.acrMonotonicNs();
    const me = self();
    const wait = acr_grpc_stream__streamWaitMs(cs, 60000n);
    send(coord, AcrGrpcStream__GcFinish(acr_grpc_stream__grpcclientstreamSid(cs), me, tok));
    const __xar_m = acr_grpc_stream__awaitGcReply(coord, tok, 25n, wait);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcFinishRes")) {
      const resp = __xar_m.resp;
      return resp;
    }
    if (al_truthy(acr_grpc_stream____acr_rt_pid_alive(coord))) {
      return acr_grpc_stream__streamErr(4n, "deadline exceeded");
    } else {
      return acr_grpc_stream__streamErr(14n, "connection closed");
    }
  }
}

/** Rotate TLS sending keys on a streaming client connection; nil on h2c. */
/** @param {AcrGrpcStream__GrpcStreamConn} conn @param {boolean} requestPeer @caps !actors @returns {boolean} */
function acr_grpc_stream__grpcStreamRekey(conn, requestPeer) {
  const ctl = acr_grpc_stream__grpcstreamconnCtl(conn);
  if ((ctl === null)) {
    return null;
  } else {
    return acr_grpc_stream__grpcH2TlsRekey(ctl, requestPeer);
  }
}

/** Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure. */
/** @param {AcrGrpcStream__GrpcStreamConn} conn @caps (!io !actors !try) @returns {boolean} */
function acr_grpc_stream__grpcStreamClose(conn) {
  const coord = acr_grpc_stream__grpcstreamconnCoord(conn);
  const tok = net.acrMonotonicNs();
  const me = self();
  monitor(coord);
  {
    const __xar_m = acr_grpc_stream__grpcstreamconnTransport(conn);
    if (false) {
      null;
    } else if (false) {
      monitor(writer);
    }
  }
  send(coord, AcrGrpcStream__GcClose(me, tok));
  const ok = (() => {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GcBoolRes")) {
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
  const __xar_m = acr_grpc_stream__grpcstreamconnTransport(conn);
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
/** @typedef {{ tag: "AcrGrpcStream__GsMgrAccept", tr: h2.H2transport, peerCert: string, acceptor: Pid<AcrGrpcStream__GsAcceptAck>, deadline: bigint } | { tag: "AcrGrpcStream__GsMgrAcceptorDone" } | { tag: "AcrGrpcStream__GsMgrStop", replyTo: Pid<AcrGrpcStream__GsMgrReply> }} AcrGrpcStream__GsMgrMsg */
/** @param {h2.H2transport} tr @param {string} peerCert @param {Pid<AcrGrpcStream__GsAcceptAck>} acceptor @param {bigint} deadline @returns {AcrGrpcStream__GsMgrMsg} */
function AcrGrpcStream__GsMgrAccept(tr, peerCert, acceptor, deadline) { return { tag: "AcrGrpcStream__GsMgrAccept", tr, peerCert, acceptor, deadline }; }
/** @returns {AcrGrpcStream__GsMgrMsg} */
function AcrGrpcStream__GsMgrAcceptorDone() { return { tag: "AcrGrpcStream__GsMgrAcceptorDone" }; }
/** @param {Pid<AcrGrpcStream__GsMgrReply>} replyTo @returns {AcrGrpcStream__GsMgrMsg} */
function AcrGrpcStream__GsMgrStop(replyTo) { return { tag: "AcrGrpcStream__GsMgrStop", replyTo }; }

/** Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close. */
/** @typedef {{ tag: "AcrGrpcStream__GsHsDone", acceptor: Pid<AcrGrpcStream__GsAcceptAck> }} AcrGrpcStream__GsPoolMsg */
/** @param {Pid<AcrGrpcStream__GsAcceptAck>} acceptor @returns {AcrGrpcStream__GsPoolMsg} */
function AcrGrpcStream__GsHsDone(acceptor) { return { tag: "AcrGrpcStream__GsHsDone", acceptor }; }

/** Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout. */
/** @typedef {{ tag: "AcrGrpcStream__GsAcceptAcked", deadline: bigint, owned: boolean }} AcrGrpcStream__GsAcceptAck */
/** @param {bigint} deadline @param {boolean} owned @returns {AcrGrpcStream__GsAcceptAck} */
function AcrGrpcStream__GsAcceptAcked(deadline, owned) { return { tag: "AcrGrpcStream__GsAcceptAcked", deadline, owned }; }

/** Reply from the server manager once shutdown completed. */
/** @typedef {{ tag: "AcrGrpcStream__GsMgrStopped", ok: boolean }} AcrGrpcStream__GsMgrReply */
/** @param {boolean} ok @returns {AcrGrpcStream__GsMgrReply} */
function AcrGrpcStream__GsMgrStopped(ok) { return { tag: "AcrGrpcStream__GsMgrStopped", ok }; }

/** In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns. */
/** @typedef {ReadonlyMap<Pid<AcrGrpcStream__GsAcceptAck>, bigint>} AcrGrpcStream__GsHs */

/** Transfer a transport only after acknowledged admission; otherwise close it here. */
// local
/** @param {Pid<AcrGrpcStream__GsMgrMsg>} mgr @param {h2.H2transport} tr @param {string} pc @caps (!io !actors !try) @returns {boolean} */
function acr_grpc_stream__gsHandoff(mgr, tr, pc) {
  const deadline = al_wrap((net.acrMonotonicNs() + 1000000000n));
  if ((al_truthy(gt.grpcSend(mgr, AcrGrpcStream__GsMgrAccept(tr, pc, self(), deadline))) &&
    al_truthy((() => {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcStream__GsAcceptAcked")) {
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
/** @param {bigint} fd @param {tls.Tlsservercfg} cfg @param {bigint} tmo @param {Pid<AcrGrpcStream__GsMgrMsg>} mgr @param {Pid<AcrGrpcStream__GsPoolMsg>} lp @caps (!io !fs-ro !actors !try) @returns {string} */
function acr_grpc_stream__gsTlsHsOne(fd, cfg, tmo, mgr, lp) {
  const link = acr_grpc_stream__grpcTlsLink(tls.acrTlsAcceptFdOpts(fd, cfg, tmo));
  const me = self();
  gt.grpcSend(lp, AcrGrpcStream__GsHsDone(me));
  if ((link === null)) {
    return sym("failed");
  } else {
    acr_grpc_stream__gsHandoff(mgr, acr_grpc_stream__grpctlslinkTransport(link), acr_grpc_stream__grpctlslinkPeerCert(link));
    return sym("accepted");
  }
}

/** Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors. */
// local
/** @param {AcrGrpcStream__GsHs} hs @caps (!io !actors) @returns {AcrGrpcStream__GsHs} */
function acr_grpc_stream__gsHsReap(hs) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return hs;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GsHsDone")) {
      const a = __xar_m.acceptor;
      return acr_grpc_stream__gsHsReap(mapDel(hs, a));
    }
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const a = head(tail(__xar_m));
      if (hs.has(a)) {
        net.acrTcpClose((hs.get(a) ?? null));
      }
      return acr_grpc_stream__gsHsReap(mapDel(hs, a));
    }
    return null;
  }
}

/** Close every in-flight handshake socket so a stopping server never waits for slow clients. */
// local
/** @param {AcrGrpcStream__GsHs} hs @param {readonly Pid<AcrGrpcStream__GsAcceptAck>[]} ks @caps !io @returns {boolean} */
function acr_grpc_stream__gsHsCancel(hs, ks) {
  if ((ks === null)) {
    return true;
  } else {
    net.acrTcpClose((hs.get(head(ks)) ?? null));
    return acr_grpc_stream__gsHsCancel(hs, tail(ks));
  }
}

/** Wait (bounded by until) for cancelled handshake actors to report or exit. */
// local
/** @param {AcrGrpcStream__GsHs} hs @param {bigint} until @caps (!io !actors) @returns {boolean} */
function acr_grpc_stream__gsHsDrain(hs, until) {
  const left = gc.msUntil(until, net.acrMonotonicNs());
  if (((al_len(hs) === 0n) || (left === 0n))) {
    return al_bool((al_len(hs) === 0n));
  } else {
    const __xar_msg = recvTimeout(left); // recv-match
    if (__xar_msg === null) {
      return acr_grpc_stream__gsHsDrain(hs, until);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcStream__GsHsDone")) {
        const a = __xar_m.acceptor;
        return acr_grpc_stream__gsHsDrain(mapDel(hs, a), until);
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const a = head(tail(__xar_m));
        return acr_grpc_stream__gsHsDrain(mapDel(hs, a), until);
      }
      return null;
    }
  }
}

/** TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256). */
/** @param {bigint} lfd @param {tls.Tlsservercfg} cfg @param {bigint} tmo @param {Pid<AcrGrpcStream__GsMgrMsg>} mgr @param {AcrGrpcStream__GsHs} hs @caps (!io !fs-ro !actors !try) @returns {string} */
function acr_grpc_stream__gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs) {
  const fd = net.acrTcpAcceptOpt(lfd, -1n);
  const hs1 = acr_grpc_stream__gsHsReap(hs);
  if ((!(fd === null))) {
    if ((al_len(hs1) >= 256n)) {
      net.acrTcpClose(fd);
      return acr_grpc_stream__gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs1);
    } else {
      const lp = self();
      const a = spawn(
        (() => {
          monitor(mgr);
          return acr_grpc_stream__gsTlsHsOne(fd, cfg, tmo, mgr, lp);
        }),
        null
      );
      monitor(a);
      return acr_grpc_stream__gsTlsAcceptLoop(lfd, cfg, tmo, mgr, mapPut(hs1, a, fd));
    }
  } else if ((net.acrTcpReadOpt(lfd, 0n, 0n) === null)) {
    acr_grpc_stream__gsHsCancel(hs1, mapKeys(hs1));
    acr_grpc_stream__gsHsDrain(hs1, al_wrap((net.acrMonotonicNs() + 2000000000n)));
    gt.grpcSend(mgr, AcrGrpcStream__GsMgrAcceptorDone());
    return sym("stopped");
  } else {
    {
      const __xar_msg = recvTimeout(20n); // recv-match
      if (__xar_msg === null) {
        null;
      } else {
      }
    }
    return acr_grpc_stream__gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs1);
  }
}

/** Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes. */
/** @param {bigint} lfd @param {Pid<AcrGrpcStream__GsMgrMsg>} mgr @caps (!io !actors !try) @returns {string} */
function acr_grpc_stream__gsTcpAcceptLoop(lfd, mgr) {
  const fd = net.acrTcpAcceptOpt(lfd, -1n);
  if ((!(fd === null))) {
    acr_grpc_stream__gsHandoff(mgr, h2.h2tcptransport(fd), "");
    return acr_grpc_stream__gsTcpAcceptLoop(lfd, mgr);
  } else if ((net.acrTcpReadOpt(lfd, 0n, 0n) === null)) {
    gt.grpcSend(mgr, AcrGrpcStream__GsMgrAcceptorDone());
    return sym("stopped");
  } else {
    {
      const __xar_msg = recvTimeout(20n); // recv-match
      if (__xar_msg === null) {
        null;
      } else {
      }
    }
    return acr_grpc_stream__gsTcpAcceptLoop(lfd, mgr);
  }
}

