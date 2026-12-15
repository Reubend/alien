// [Alien pure view (js) | 151 fns, 18 structs | 91 effectful]
// effects: spawn=11
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m, k, v) { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m, k) { const out = new Map(m); out.delete(k); return out; }
function cons(a, b) { return [a, b]; }
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_h2

// export: h2transport, h2tcptransport, h2actortransport, h2transportcmd, h2trread, h2trwrite, h2trclose, h2transportreply, h2trreadres, h2trwriteres, h2trcloseres, h2frame, h2framedecoderes, h2frameok, h2frameneedmore, h2frameerr, hpackintres, hpackintok, hpackinterr, hpackctx, hpackdecoderes, hpackok, hpackerr, h2reqmap, h2respmap, h2result, h2ok, h2streamreset, h2goawayerr, h2err, h2client, h2streamhandle, h2server, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, h2streamhandle-stream-id, hpackctx-entries, hpackctx-size, hpackctx-max-size, acr-h2-preface, acr-h2-encode-frame, acr-h2-decode-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, acr-h2-hpack-int-encode, acr-h2-hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-hpack-decode, acr-h2-tcp-transport, acr-h2-make-transport, acr-h2-response, acr-h2-req-method, acr-h2-req-path, acr-h2-req-scheme, acr-h2-req-authority, acr-h2-req-headers, acr-h2-req-body, acr-h2-req-trailers, acr-h2-default-max-body, acr-h2-max-header-list, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, acr-h2-resp-status, acr-h2-resp-headers, acr-h2-resp-body, acr-h2-serve-transport, acr-h2-serve-transport-opts, acr-h2-start, acr-h2-start-opts, acr-h2-serve, acr-h2-port, acr-h2-stop, acr-h2-connect-transport, acr-h2-connect-transport-opts, acr-h2-connect, acr-h2-connect-opts, acr-h2-request, acr-h2-request-timeout, acr-h2-request-async, acr-h2-request-async-within, acr-h2-await, acr-h2-reset-stream, acr-h2-cancel-stream, acr-h2-ping, acr-h2-close

// import acr_net as net

// import acr_supervisor as sup

// import acr_h2_hpack as hp

// import acr_h2_conn

/** Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2). */
/** @typedef {{ tag: "AcrH2__H2TrRead", replyTo: Pid<AcrH2__H2TransportReply>, maxBytes: bigint, timeoutMs: bigint } | { tag: "AcrH2__H2TrWrite", replyTo: Pid<AcrH2__H2TransportReply>, data: string, timeoutMs: bigint } | { tag: "AcrH2__H2TrClose", replyTo: Pid<AcrH2__H2TransportReply> }} AcrH2__H2TransportCmd */
/** @param {Pid<AcrH2__H2TransportReply>} replyTo @param {bigint} maxBytes @param {bigint} timeoutMs @returns {AcrH2__H2TransportCmd} */
function AcrH2__H2TrRead(replyTo, maxBytes, timeoutMs) { return { tag: "AcrH2__H2TrRead", replyTo, maxBytes, timeoutMs }; }
/** @param {Pid<AcrH2__H2TransportReply>} replyTo @param {string} data @param {bigint} timeoutMs @returns {AcrH2__H2TransportCmd} */
function AcrH2__H2TrWrite(replyTo, data, timeoutMs) { return { tag: "AcrH2__H2TrWrite", replyTo, data, timeoutMs }; }
/** @param {Pid<AcrH2__H2TransportReply>} replyTo @returns {AcrH2__H2TransportCmd} */
function AcrH2__H2TrClose(replyTo) { return { tag: "AcrH2__H2TrClose", replyTo }; }

/** Replies from a pluggable custom transport actor. */
/** @typedef {{ tag: "AcrH2__H2TrReadRes", from: Pid<AcrH2__H2TransportCmd>, data: (string | null) } | { tag: "AcrH2__H2TrWriteRes", from: Pid<AcrH2__H2TransportCmd>, wrote: (bigint | null) } | { tag: "AcrH2__H2TrCloseRes", from: Pid<AcrH2__H2TransportCmd>, ok: boolean }} AcrH2__H2TransportReply */
/** @param {Pid<AcrH2__H2TransportCmd>} from @param {(string | null)} data @returns {AcrH2__H2TransportReply} */
function AcrH2__H2TrReadRes(from, data) { return { tag: "AcrH2__H2TrReadRes", from, data }; }
/** @param {Pid<AcrH2__H2TransportCmd>} from @param {(bigint | null)} wrote @returns {AcrH2__H2TransportReply} */
function AcrH2__H2TrWriteRes(from, wrote) { return { tag: "AcrH2__H2TrWriteRes", from, wrote }; }
/** @param {Pid<AcrH2__H2TransportCmd>} from @param {boolean} ok @returns {AcrH2__H2TransportReply} */
function AcrH2__H2TrCloseRes(from, ok) { return { tag: "AcrH2__H2TrCloseRes", from, ok }; }

/** Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2). */
/** @typedef {{ tag: "AcrH2__H2TcpTransport", fd: bigint } | { tag: "AcrH2__H2ActorTransport", reader: Pid<AcrH2__H2TransportCmd>, writer: Pid<AcrH2__H2TransportCmd> }} AcrH2__H2Transport */
/** @param {bigint} fd @returns {AcrH2__H2Transport} */
function AcrH2__H2TcpTransport(fd) { return { tag: "AcrH2__H2TcpTransport", fd }; }
/** @param {Pid<AcrH2__H2TransportCmd>} reader @param {Pid<AcrH2__H2TransportCmd>} writer @returns {AcrH2__H2Transport} */
function AcrH2__H2ActorTransport(reader, writer) { return { tag: "AcrH2__H2ActorTransport", reader, writer }; }

/** Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln). */
/** @typedef {hp.H2frame} AcrH2__H2Frame */

/** Build a decoded frame record from its type, flags, stream ID and payload. */
/** @param {bigint} ftype @param {bigint} flags @param {bigint} streamId @param {string} payload @returns {AcrH2__H2Frame} */
function acr_h2__makeH2frame(ftype, flags, streamId, payload) {
  return hp.makeH2frame(ftype, flags, streamId, payload);
}

/** Frame type byte of a decoded frame. */
/** @param {AcrH2__H2Frame} f @returns {bigint} */
function acr_h2__h2frameFtype(f) {
  return hp.h2frameFtype(f);
}

/** Flags byte of a decoded frame. */
/** @param {AcrH2__H2Frame} f @returns {bigint} */
function acr_h2__h2frameFlags(f) {
  return hp.h2frameFlags(f);
}

/** 31-bit stream identifier of a decoded frame. */
/** @param {AcrH2__H2Frame} f @returns {bigint} */
function acr_h2__h2frameStreamId(f) {
  return hp.h2frameStreamId(f);
}

/** Payload bytes of a decoded frame. */
/** @param {AcrH2__H2Frame} f @returns {string} */
function acr_h2__h2framePayload(f) {
  return hp.h2framePayload(f);
}

/** RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln). */
/** @typedef {hp.Hpackctx} AcrH2__HpackCtx */

/** Dynamic table entries of an HPACK context, newest first. */
/** @param {AcrH2__HpackCtx} c @returns {readonly [string, string][]} */
function acr_h2__hpackctxEntries(c) {
  return hp.hpackctxEntries(c);
}

/** Current RFC 7541 size of the dynamic table in bytes. */
/** @param {AcrH2__HpackCtx} c @returns {bigint} */
function acr_h2__hpackctxSize(c) {
  return hp.hpackctxSize(c);
}

/** Active maximum dynamic table size in bytes. */
/** @param {AcrH2__HpackCtx} c @returns {bigint} */
function acr_h2__hpackctxMaxSize(c) {
  return hp.hpackctxMaxSize(c);
}

/** Result of decoding and validating one RFC 9113 frame from a byte buffer. */
/** @typedef {{ tag: "AcrH2__H2FrameOk", frame: AcrH2__H2Frame, rest: string } | { tag: "AcrH2__H2FrameNeedMore" } | { tag: "AcrH2__H2FrameErr", code: bigint, detail: string }} AcrH2__H2FrameDecodeRes */
/** @param {AcrH2__H2Frame} frame @param {string} rest @returns {AcrH2__H2FrameDecodeRes} */
function AcrH2__H2FrameOk(frame, rest) { return { tag: "AcrH2__H2FrameOk", frame, rest }; }
/** @returns {AcrH2__H2FrameDecodeRes} */
function AcrH2__H2FrameNeedMore() { return { tag: "AcrH2__H2FrameNeedMore" }; }
/** @param {bigint} code @param {string} detail @returns {AcrH2__H2FrameDecodeRes} */
function AcrH2__H2FrameErr(code, detail) { return { tag: "AcrH2__H2FrameErr", code, detail }; }

/** Result of decoding an HPACK prefix-coded integer (value and next byte offset). */
/** @typedef {{ tag: "AcrH2__HpackIntOk", val: bigint, nextPos: bigint } | { tag: "AcrH2__HpackIntErr", detail: string }} AcrH2__HpackIntRes */
/** @param {bigint} val @param {bigint} nextPos @returns {AcrH2__HpackIntRes} */
function AcrH2__HpackIntOk(val, nextPos) { return { tag: "AcrH2__HpackIntOk", val, nextPos }; }
/** @param {string} detail @returns {AcrH2__HpackIntRes} */
function AcrH2__HpackIntErr(detail) { return { tag: "AcrH2__HpackIntErr", detail }; }

/** Result of decoding an HPACK header block. */
/** @typedef {{ tag: "AcrH2__HpackOk", headers: readonly [string, string][], ctx: AcrH2__HpackCtx } | { tag: "AcrH2__HpackErr", detail: string }} AcrH2__HpackDecodeRes */
/** @param {readonly [string, string][]} headers @param {AcrH2__HpackCtx} ctx @returns {AcrH2__HpackDecodeRes} */
function AcrH2__HpackOk(headers, ctx) { return { tag: "AcrH2__HpackOk", headers, ctx }; }
/** @param {string} detail @returns {AcrH2__HpackDecodeRes} */
function AcrH2__HpackErr(detail) { return { tag: "AcrH2__HpackErr", detail }; }

/** HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body. */
/** @typedef {Map<symbol, *>} AcrH2__H2ReqMap */

/** HTTP/2 response record containing :status, :headers, :body. */
/** @typedef {Map<symbol, *>} AcrH2__H2RespMap */

/** Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers. */
/** @typedef {{ tag: "AcrH2__H2Ok", status: bigint, headers: ReadonlyMap<string, string>, body: string, streamId: bigint, trailers: ReadonlyMap<string, string> } | { tag: "AcrH2__H2StreamReset", streamId: bigint, errCode: bigint } | { tag: "AcrH2__H2GoAwayErr", lastStreamId: bigint, errCode: bigint, debug: string } | { tag: "AcrH2__H2Err", detail: string }} AcrH2__H2Result */
/** @param {bigint} status @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} streamId @param {ReadonlyMap<string, string>} trailers @returns {AcrH2__H2Result} */
function AcrH2__H2Ok(status, headers, body, streamId, trailers) { return { tag: "AcrH2__H2Ok", status, headers, body, streamId, trailers }; }
/** @param {bigint} streamId @param {bigint} errCode @returns {AcrH2__H2Result} */
function AcrH2__H2StreamReset(streamId, errCode) { return { tag: "AcrH2__H2StreamReset", streamId, errCode }; }
/** @param {bigint} lastStreamId @param {bigint} errCode @param {string} debug @returns {AcrH2__H2Result} */
function AcrH2__H2GoAwayErr(lastStreamId, errCode, debug) { return { tag: "AcrH2__H2GoAwayErr", lastStreamId, errCode, debug }; }
/** @param {string} detail @returns {AcrH2__H2Result} */
function AcrH2__H2Err(detail) { return { tag: "AcrH2__H2Err", detail }; }

/** Replies sent from the client coordinator actor to callers. */
/** @typedef {{ tag: "AcrH2__H2StreamStarted", from: Pid<AcrH2__H2ClientCmd>, sid: bigint } | { tag: "AcrH2__H2StreamDone", from: Pid<AcrH2__H2ClientCmd>, sid: bigint, res: AcrH2__H2Result } | { tag: "AcrH2__H2PingStarted", from: Pid<AcrH2__H2ClientCmd>, token: bigint } | { tag: "AcrH2__H2PingAns", from: Pid<AcrH2__H2ClientCmd>, token: bigint, opaque: (string | null) } | { tag: "AcrH2__H2ResetAns", from: Pid<AcrH2__H2ClientCmd>, ok: boolean } | { tag: "AcrH2__H2CloseAns", from: Pid<AcrH2__H2ClientCmd>, ok: boolean }} AcrH2__H2ClientReply */
/** @param {Pid<AcrH2__H2ClientCmd>} from @param {bigint} sid @returns {AcrH2__H2ClientReply} */
function AcrH2__H2StreamStarted(from, sid) { return { tag: "AcrH2__H2StreamStarted", from, sid }; }
/** @param {Pid<AcrH2__H2ClientCmd>} from @param {bigint} sid @param {AcrH2__H2Result} res @returns {AcrH2__H2ClientReply} */
function AcrH2__H2StreamDone(from, sid, res) { return { tag: "AcrH2__H2StreamDone", from, sid, res }; }
/** @param {Pid<AcrH2__H2ClientCmd>} from @param {bigint} token @returns {AcrH2__H2ClientReply} */
function AcrH2__H2PingStarted(from, token) { return { tag: "AcrH2__H2PingStarted", from, token }; }
/** @param {Pid<AcrH2__H2ClientCmd>} from @param {bigint} token @param {(string | null)} opaque @returns {AcrH2__H2ClientReply} */
function AcrH2__H2PingAns(from, token, opaque) { return { tag: "AcrH2__H2PingAns", from, token, opaque }; }
/** @param {Pid<AcrH2__H2ClientCmd>} from @param {boolean} ok @returns {AcrH2__H2ClientReply} */
function AcrH2__H2ResetAns(from, ok) { return { tag: "AcrH2__H2ResetAns", from, ok }; }
/** @param {Pid<AcrH2__H2ClientCmd>} from @param {boolean} ok @returns {AcrH2__H2ClientReply} */
function AcrH2__H2CloseAns(from, ok) { return { tag: "AcrH2__H2CloseAns", from, ok }; }

/** Commands, writer events, and incoming frame events handled by the client coordinator actor. */
/** @typedef {{ tag: "AcrH2__H2CliReq", replyTo: Pid<AcrH2__H2ClientReply>, method: string, path: string, headers: ReadonlyMap<string, string>, body: string } | { tag: "AcrH2__H2CliPing", replyTo: Pid<AcrH2__H2ClientReply>, opaque8: string } | { tag: "AcrH2__H2CliPingCancel", token: bigint } | { tag: "AcrH2__H2CliReset", replyTo: Pid<AcrH2__H2ClientReply>, sid: bigint, errCode: bigint } | { tag: "AcrH2__H2CliCancel", sid: bigint } | { tag: "AcrH2__H2CliClose", replyTo: Pid<AcrH2__H2ClientReply> } | { tag: "AcrH2__H2CliWriterEv", sid: bigint, kind: bigint } | { tag: "AcrH2__H2CliCtlAck" } | { tag: "AcrH2__H2CliInFrame", frame: AcrH2__H2Frame } | { tag: "AcrH2__H2CliInErr", code: bigint, detail: string } | { tag: "AcrH2__H2CliInEof" }} AcrH2__H2ClientCmd */
/** @param {Pid<AcrH2__H2ClientReply>} replyTo @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliReq(replyTo, method, path, headers, body) { return { tag: "AcrH2__H2CliReq", replyTo, method, path, headers, body }; }
/** @param {Pid<AcrH2__H2ClientReply>} replyTo @param {string} opaque8 @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliPing(replyTo, opaque8) { return { tag: "AcrH2__H2CliPing", replyTo, opaque8 }; }
/** @param {bigint} token @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliPingCancel(token) { return { tag: "AcrH2__H2CliPingCancel", token }; }
/** @param {Pid<AcrH2__H2ClientReply>} replyTo @param {bigint} sid @param {bigint} errCode @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliReset(replyTo, sid, errCode) { return { tag: "AcrH2__H2CliReset", replyTo, sid, errCode }; }
/** @param {bigint} sid @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliCancel(sid) { return { tag: "AcrH2__H2CliCancel", sid }; }
/** @param {Pid<AcrH2__H2ClientReply>} replyTo @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliClose(replyTo) { return { tag: "AcrH2__H2CliClose", replyTo }; }
/** @param {bigint} sid @param {bigint} kind @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliWriterEv(sid, kind) { return { tag: "AcrH2__H2CliWriterEv", sid, kind }; }
/** @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliCtlAck() { return { tag: "AcrH2__H2CliCtlAck" }; }
/** @param {AcrH2__H2Frame} frame @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliInFrame(frame) { return { tag: "AcrH2__H2CliInFrame", frame }; }
/** @param {bigint} code @param {string} detail @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliInErr(code, detail) { return { tag: "AcrH2__H2CliInErr", code, detail }; }
/** @returns {AcrH2__H2ClientCmd} */
function AcrH2__H2CliInEof() { return { tag: "AcrH2__H2CliInEof" }; }

/** Per-stream client receive assembly state (clen is -1 when no content-length was received). */
class AcrH2__H2CliStream {
  constructor(replyTo, method, status, headers, bodyChunks, recvBytes, clen, recvWin, recvConsumed, headersDone, interim) {
    this.replyTo = replyTo;
    this.method = method;
    this.status = status;
    this.headers = headers;
    this.bodyChunks = bodyChunks;
    this.recvBytes = recvBytes;
    this.clen = clen;
    this.recvWin = recvWin;
    this.recvConsumed = recvConsumed;
    this.headersDone = headersDone;
    this.interim = interim;
    Object.freeze(this);
  }
}

/** A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot. */
class AcrH2__H2CliQueued {
  constructor(sid, replyTo, method, path, headers, body) {
    this.sid = sid;
    this.replyTo = replyTo;
    this.method = method;
    this.path = path;
    this.headers = headers;
    this.body = body;
    Object.freeze(this);
  }
}

/** Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter. */
class AcrH2__H2PingWait {
  constructor(token, replyTo) {
    this.token = token;
    this.replyTo = replyTo;
    Object.freeze(this);
  }
}

/**
 * Complete client coordinator state threaded through its actor loop; ctl-pending counts control
 * replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
 * and rd-consumed counts frames awaiting a reader credit refill.
 */
class AcrH2__H2CliState {
  constructor(writer, reader, authority, scheme, nextSid, lastSent, hpack, streams, queue, pings, pingSeq, contSid, contChunks, contEs, connWin, connConsumed, peerInitWin, peerMaxFrame, peerHdrTbl, peerMaxStreams, gotSettings, goawayRecvd, maxBody, ctlPending, ctlRecv, rdConsumed) {
    this.writer = writer;
    this.reader = reader;
    this.authority = authority;
    this.scheme = scheme;
    this.nextSid = nextSid;
    this.lastSent = lastSent;
    this.hpack = hpack;
    this.streams = streams;
    this.queue = queue;
    this.pings = pings;
    this.pingSeq = pingSeq;
    this.contSid = contSid;
    this.contChunks = contChunks;
    this.contEs = contEs;
    this.connWin = connWin;
    this.connConsumed = connConsumed;
    this.peerInitWin = peerInitWin;
    this.peerMaxFrame = peerMaxFrame;
    this.peerHdrTbl = peerHdrTbl;
    this.peerMaxStreams = peerMaxStreams;
    this.gotSettings = gotSettings;
    this.goawayRecvd = goawayRecvd;
    this.maxBody = maxBody;
    this.ctlPending = ctlPending;
    this.ctlRecv = ctlRecv;
    this.rdConsumed = rdConsumed;
    Object.freeze(this);
  }
}

/** Handle to a multiplexed HTTP/2 client connection. */
class AcrH2__H2Client {
  constructor(coord, authority, scheme) {
    this.coord = coord;
    this.authority = authority;
    this.scheme = scheme;
    Object.freeze(this);
  }
}

/** Handle to an in-flight asynchronous HTTP/2 client stream. */
class AcrH2__H2StreamHandle {
  constructor(streamId, coord) {
    this.streamId = streamId;
    this.coord = coord;
    Object.freeze(this);
  }
}

/** Running multiplexed HTTP/2 server handle. */
class AcrH2__H2Server {
  constructor(lfd, port, mgr) {
    this.lfd = lfd;
    this.port = port;
    this.mgr = mgr;
    Object.freeze(this);
  }
}

/**
 * Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
 * may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
 */
class AcrH2__H2WState {
  constructor(tr, hpack, connWin, peerInitWin, maxFrame, swins, pending, closed, srvOwner, cliOwner, out, rcache) {
    this.tr = tr;
    this.hpack = hpack;
    this.connWin = connWin;
    this.peerInitWin = peerInitWin;
    this.maxFrame = maxFrame;
    this.swins = swins;
    this.pending = pending;
    this.closed = closed;
    this.srvOwner = srvOwner;
    this.cliOwner = cliOwner;
    this.out = out;
    this.rcache = rcache;
    Object.freeze(this);
  }
}

/** Result of one round-robin pass draining pending outbound DATA frames. */
class AcrH2__DrainPassRes {
  constructor(ws, progressed) {
    this.ws = ws;
    this.progressed = progressed;
    Object.freeze(this);
  }
}

/** Return the 24-byte RFC 9113 client connection preface. */
/** @returns {string} */
function acr_h2__acrH2Preface() {
  return hp.acrH2Preface();
}

/** Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID). */
/** @param {bigint} ftype @param {bigint} flags @param {bigint} streamId @param {string} payload @returns {string} */
function acr_h2__acrH2EncodeFrame(ftype, flags, streamId, payload) {
  return hp.acrH2EncodeFrame(ftype, flags, streamId, payload);
}

/** Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size. */
/** @param {string} buf @param {bigint} maxFrameSize @returns {AcrH2__H2FrameDecodeRes} */
function acr_h2__acrH2DecodeFrame(buf, maxFrameSize) {
  const blen = al_len(buf);
  if ((blen < 9n)) {
    return AcrH2__H2FrameNeedMore();
  } else {
    const plen = hp.readU24Be(buf, 0n);
    const ftype = al_at(buf, 3n);
    const flags = al_at(buf, 4n);
    const sid = hp.readU31Be(buf, 5n);
    if ((plen > maxFrameSize)) {
      return AcrH2__H2FrameErr(6n, "frame length exceeds SETTINGS_MAX_FRAME_SIZE");
    } else if ((blen < al_wrap((9n + plen)))) {
      return AcrH2__H2FrameNeedMore();
    } else {
      const payload = al_sub(buf, 9n, al_wrap((9n + plen)));
      const rest = ((blen === al_wrap((9n + plen))) ? "" : al_sub(buf, al_wrap((9n + plen)), blen));
      const frame = acr_h2__makeH2frame(ftype, flags, sid, payload);
      const __xar_t18_tmp933 = hp.validateH2Frame(frame);
      if ((__xar_t18_tmp933 === null)) {
        return AcrH2__H2FrameOk(frame, rest);
      } else {
        const verr = __xar_t18_tmp933;
        return AcrH2__H2FrameErr(head(verr), tail(verr));
      }
    }
  }
}

/** Build a SETTINGS frame from a list of (setting-id . value) pairs. */
/** @param {readonly [bigint, bigint][]} pairs @returns {string} */
function acr_h2__acrH2FrameSettings(pairs) {
  return hp.acrH2FrameSettings(pairs);
}

/** Build an empty SETTINGS ACK frame. */
/** @returns {string} */
function acr_h2__acrH2FrameSettingsAck() {
  return hp.acrH2FrameSettingsAck();
}

/** Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload. */
/** @param {string} opaque8 @param {boolean} ack @returns {string} */
function acr_h2__acrH2FramePing(opaque8, ack) {
  return hp.acrH2FramePing(opaque8, ack);
}

/** Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes. */
/** @param {bigint} lastSid @param {bigint} errCode @param {string} debug @returns {string} */
function acr_h2__acrH2FrameGoaway(lastSid, errCode, debug) {
  return hp.acrH2FrameGoaway(lastSid, errCode, debug);
}

/** Build a RST_STREAM frame for stream-id with a 32-bit error code. */
/** @param {bigint} sid @param {bigint} errCode @returns {string} */
function acr_h2__acrH2FrameRstStream(sid, errCode) {
  return hp.acrH2FrameRstStream(sid, errCode);
}

/** Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment. */
/** @param {bigint} sid @param {bigint} inc @returns {string} */
function acr_h2__acrH2FrameWindowUpdate(sid, inc) {
  return hp.acrH2FrameWindowUpdate(sid, inc);
}

/** Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits. */
/** @param {bigint} val @param {bigint} prefixBits @param {bigint} n @returns {string} */
function acr_h2__acrH2HpackIntEncode(val, prefixBits, n) {
  return hp.acrH2HpackIntEncode(val, prefixBits, n);
}

/** Encode s using RFC 7541 Appendix B Huffman coding. */
/** @param {string} s @returns {string} */
function acr_h2__acrH2HuffmanEncode(s) {
  return hp.acrH2HuffmanEncode(s);
}

/** Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding. */
/** @param {string} s @returns {(string | null)} */
function acr_h2__acrH2HuffmanDecode(s) {
  return hp.acrH2HuffmanDecode(s);
}

/** Construct a fresh HPACK context with the given initial and protocol max dynamic table size. */
/** @param {bigint} maxTableSize @returns {AcrH2__HpackCtx} */
function acr_h2__acrH2HpackNew(maxTableSize) {
  return hp.acrH2HpackNew(maxTableSize);
}

/** Update the HPACK context's active max dynamic table size, evicting entries as needed. */
/** @param {AcrH2__HpackCtx} ctx @param {bigint} newMax @returns {AcrH2__HpackCtx} */
function acr_h2__acrH2HpackSetMaxSize(ctx, newMax) {
  return hp.acrH2HpackSetMaxSize(ctx, newMax);
}

/**
 * Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
 * queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
 */
/** @param {AcrH2__HpackCtx} ctx @param {bigint} protoMax @returns {AcrH2__HpackCtx} */
function acr_h2__acrH2HpackSetProtoMax(ctx, protoMax) {
  return hp.acrH2HpackSetProtoMax(ctx, protoMax);
}

/** Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx). */
/** @param {AcrH2__HpackCtx} ctx @param {readonly [string, string][]} headers @param {boolean} useHuffman @returns {[string, AcrH2__HpackCtx]} */
function acr_h2__acrH2HpackEncode(ctx, headers, useHuffman) {
  return hp.acrH2HpackEncode(ctx, headers, useHuffman);
}

/**
 * Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
 * references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
 * repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
 */
/** @returns {bigint} */
function acr_h2__acrH2MaxHeaderList() {
  return hp.acrH2MaxHeaderList();
}

/** Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos. */
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {AcrH2__HpackIntRes} */
function acr_h2__acrH2HpackIntDecode(s, pos, n) {
  const __xar_m = hp.hpackIntDecode(s, pos, n);
  if (false) {
    return AcrH2__HpackIntOk(v, p);
  }
  if (false) {
    return AcrH2__HpackIntErr(d);
  }
  return null;
}

/** Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr. */
/** @param {AcrH2__HpackCtx} ctx @param {string} block @returns {AcrH2__HpackDecodeRes} */
function acr_h2__acrH2HpackDecode(ctx, block) {
  const __xar_m = hp.hpackDecodeBlock(ctx, block);
  if (false) {
    return AcrH2__HpackOk(hs, c);
  }
  if (false) {
    return AcrH2__HpackErr(d);
  }
  return null;
}

/** Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport. */
/** @param {bigint} fd @returns {AcrH2__H2Transport} */
function acr_h2__acrH2TcpTransport(fd) {
  return AcrH2__H2TcpTransport(fd);
}

/**
 * Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
 * so the underlying descriptor is closed exactly once.
 * The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
 */
// local
/** @param {((a0: bigint, a1: bigint) => (string | null))} rfn @param {((a0: string, a1: bigint) => (bigint | null))} wfn @param {(() => boolean)} cfn @param {boolean} ownsClose @caps (!io !actors !e) @returns {string} */
function acr_h2__h2ClosureTrLoop(rfn, wfn, cfn, ownsClose) {
  const tself = self();
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2TrRead")) {
    const replyTo = __xar_msg.replyTo;
    const maxBytes = __xar_msg.maxBytes;
    const timeoutMs = __xar_msg.timeoutMs;
    send(replyTo, AcrH2__H2TrReadRes(tself, rfn(maxBytes, timeoutMs)));
    return acr_h2__h2ClosureTrLoop(rfn, wfn, cfn, ownsClose);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2TrWrite")) {
    const replyTo = __xar_msg.replyTo;
    const data = __xar_msg.data;
    const timeoutMs = __xar_msg.timeoutMs;
    send(replyTo, AcrH2__H2TrWriteRes(tself, wfn(data, timeoutMs)));
    return acr_h2__h2ClosureTrLoop(rfn, wfn, cfn, ownsClose);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2TrClose")) {
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrH2__H2TrCloseRes(tself, (al_truthy(ownsClose) ? cfn() : true)));
    return sym("closed");
  }
  return null;
}

/** Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2). */
/** @param {((a0: bigint, a1: bigint) => (string | null))} rfn @param {((a0: string, a1: bigint) => (bigint | null))} wfn @param {(() => boolean)} cfn @caps (!io !actors !e) @returns {AcrH2__H2Transport} */
function acr_h2__acrH2MakeTransport(rfn, wfn, cfn) {
  const rActor = spawn(
    (() => {
      return acr_h2__h2ClosureTrLoop(rfn, wfn, cfn, null);
    }),
    null
  );
  const wActor = spawn(
    (() => {
      return acr_h2__h2ClosureTrLoop(rfn, wfn, cfn, true);
    }),
    null
  );
  return AcrH2__H2ActorTransport(rActor, wActor);
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_h2____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums. */
// local
/** @param {bigint} ms @returns {bigint} */
function acr_h2__h2ClampTmo(ms) {
  if ((ms <= 0n)) {
    return 0n;
  } else if ((ms > 86400000n)) {
    return 86400000n;
  } else {
    return ms;
  }
}

/** Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors). */
// local
/** @param {Pid<AcrH2__H2TransportCmd>} writer @param {bigint} slice @param {bigint} rem @caps !actors @returns {(bigint | null)} */
function acr_h2__trAwaitWrite(writer, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2TrWriteRes")) {
        const from = __xar_m.from;
        const wrote = __xar_m.wrote;
        if (al_equal(from, writer)) {
          return cons(true, wrote);
        }
      }
      return null;
    }
  })();
  if (al_truthy(head(got))) {
    return tail(got);
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_h2____acr_rt_pid_alive(writer))) {
    return acr_h2__trAwaitWrite(writer, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2TrWriteRes")) {
        const from = __xar_m.from;
        const wrote = __xar_m.wrote;
        if (al_equal(from, writer)) {
          return wrote;
        }
      }
      return null;
    }
  }
}

/** Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections). */
// local
/** @param {AcrH2__H2Transport} tr @param {bigint} maxBytes @param {bigint} timeoutMs @caps (!io !actors) @returns {(string | null)} */
function acr_h2__transportRead(tr, maxBytes, timeoutMs) {
  const __xar_m = tr;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2TcpTransport")) {
    const fd = __xar_m.fd;
    return net.acrTcpReadOpt(fd, maxBytes, timeoutMs);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2ActorTransport")) {
    const reader = __xar_m.reader;
    const _writer = __xar_m.writer;
    if ((!al_truthy(acr_h2____acr_rt_pid_alive(reader)))) {
      return null;
    } else {
      send(reader, AcrH2__H2TrRead(self(), maxBytes, timeoutMs));
      if ((timeoutMs < 0n)) {
        const __xar_msg = recv(); // recv-match
        if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2TrReadRes")) {
          const from = __xar_msg.from;
          const data = __xar_msg.data;
          if (al_equal(from, reader)) {
            return data;
          }
        }
        if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
          const p = head(tail(__xar_msg));
          if (al_equal(p, reader)) {
            return null;
          }
        }
        return null;
      } else {
        const __xar_msg = recvTimeout(al_wrap((acr_h2__h2ClampTmo(timeoutMs) + 5000n))); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m_2 = __xar_msg[1];
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrH2__H2TrReadRes")) {
            const from = __xar_m_2.from;
            const data = __xar_m_2.data;
            if (al_equal(from, reader)) {
              return data;
            }
          }
          if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
            const p = head(tail(__xar_m_2));
            if (al_equal(p, reader)) {
              return null;
            }
          }
          return null;
        }
      }
    }
  }
  return null;
}

/** Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader. */
// local
/** @param {AcrH2__H2Transport} tr @caps !actors @returns {boolean} */
function acr_h2__transportWatch(tr) {
  const __xar_m = tr;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2ActorTransport")) {
    const reader = __xar_m.reader;
    const _writer = __xar_m.writer;
    monitor(reader);
    return true;
  }
  return null;
}

/** Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited. */
// local
/** @param {AcrH2__H2Transport} tr @param {string} data @param {bigint} timeoutMs @caps (!io !actors) @returns {(bigint | null)} */
function acr_h2__transportWrite(tr, data, timeoutMs) {
  const __xar_m = tr;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2TcpTransport")) {
    const fd = __xar_m.fd;
    return net.acrTcpWriteOpt(fd, data, timeoutMs);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2ActorTransport")) {
    const _reader = __xar_m.reader;
    const writer = __xar_m.writer;
    if ((!al_truthy(acr_h2____acr_rt_pid_alive(writer)))) {
      return null;
    } else {
      send(writer, AcrH2__H2TrWrite(self(), data, timeoutMs));
      return acr_h2__trAwaitWrite(writer, 25n, al_wrap((acr_h2__h2ClampTmo(timeoutMs) + 5000n)));
    }
  }
  return null;
}

/** Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls. */
// local
/** @param {AcrH2__H2Transport} tr @param {bigint} tmoMs @caps (!io !actors) @returns {boolean} */
function acr_h2__transportClose(tr, tmoMs) {
  const __xar_m = tr;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2TcpTransport")) {
    const fd = __xar_m.fd;
    return net.acrTcpClose(fd);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2ActorTransport")) {
    const reader = __xar_m.reader;
    const writer = __xar_m.writer;
    const me = self();
    const wait = ((tmoMs > 0n) ? tmoMs : 0n);
    monitor(writer);
    send(writer, AcrH2__H2TrClose(me));
    const ok = (() => {
      const __xar_msg = recvTimeout(wait); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m_2 = __xar_msg[1];
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrH2__H2TrCloseRes")) {
          const from = __xar_m_2.from;
          const res = __xar_m_2.ok;
          if (al_equal(from, writer)) {
            return res;
          }
        }
        if ((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null))))) {
          const p = head(tail(__xar_m_2));
          if (al_equal(p, writer)) {
            return null;
          }
        }
        return null;
      }
    })();
    send(reader, AcrH2__H2TrClose(me));
    return ok;
  }
  return null;
}

/** Write all bytes of data to tr, returning t on full write or nil on error/EOF. */
// local
/** @param {AcrH2__H2Transport} tr @param {string} data @param {bigint} timeoutMs @caps (!io !actors) @returns {boolean} */
function acr_h2__transportWriteAll(tr, data, timeoutMs) {
  const n = al_len(data);
  if ((n === 0n)) {
    return true;
  } else {
    const __xar_t18_tmp933 = acr_h2__transportWrite(tr, data, timeoutMs);
    if ((__xar_t18_tmp933 === null)) {
      return null;
    } else {
      const wrote = __xar_t18_tmp933;
      if ((wrote <= 0n)) {
        return null;
      } else if ((wrote >= n)) {
        return true;
      } else {
        return acr_h2__transportWriteAll(tr, al_sub(data, wrote, n), timeoutMs);
      }
    }
  }
}

/** Gather short transport reads without recopying the accumulated prefix or unread tail on every read. */
// local
/** @param {AcrH2__H2Transport} tr @param {bigint} rem @param {bigint} timeoutMs @param {readonly string[]} chunks @caps (!io !actors) @returns {H2exactres} */
function acr_h2__transportReadMore(tr, rem, timeoutMs, chunks) {
  const __xar_t18_tmp933 = acr_h2__transportRead(tr, hp.fxMax(4096n, rem), timeoutMs);
  if ((__xar_t18_tmp933 === null)) {
    return h2exacteof();
  } else {
    const chunk = __xar_t18_tmp933;
    const n = al_len(chunk);
    if ((n === 0n)) {
      return h2exacteof();
    } else if ((n < rem)) {
      return acr_h2__transportReadMore(tr, al_wrap((rem - n)), timeoutMs, cons(chunk, chunks));
    } else {
      const last = ((n === rem) ? chunk : al_sub(chunk, 0n, rem));
      return h2exactok(
        ((chunks === null) ? last : bytesConcat(reverse(cons(last, chunks)))),
        ((n === rem) ? "" : chunk),
        ((n === rem) ? 0n : rem)
      );
    }
  }
}

/** Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying. */
// local
/** @param {AcrH2__H2Transport} tr @param {string} buf @param {bigint} off @param {bigint} need @param {bigint} timeoutMs @caps (!io !actors) @returns {H2exactres} */
function acr_h2__transportReadExact(tr, buf, off, need, timeoutMs) {
  const blen = al_len(buf);
  const avail = al_wrap((blen - off));
  if ((need === 0n)) {
    return h2exactok("", buf, off);
  } else if ((avail === need)) {
    return h2exactok(((off === 0n) ? buf : al_sub(buf, off, blen)), "", 0n);
  } else if ((avail > need)) {
    return h2exactok(al_sub(buf, off, al_wrap((off + need))), buf, al_wrap((off + need)));
  } else {
    return acr_h2__transportReadMore(tr, al_wrap((need - avail)), timeoutMs, ((avail === 0n) ? null : [((off === 0n) ? buf : al_sub(buf, off, blen))]));
  }
}

/** Build a typed HTTP/2 response record with :status, :headers, and :body. */
/** @param {bigint} status @param {ReadonlyMap<string, string>} headers @param {string} body @returns {AcrH2__H2RespMap} */
function acr_h2__acrH2Response(status, headers, body) {
  return new Map([[sym(":status"), status], [sym(":headers"), headers], [sym(":body"), body]]);
}

/** Return the :method string from an HTTP/2 request record. */
/** @param {AcrH2__H2ReqMap} req @returns {string} */
function acr_h2__acrH2ReqMethod(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":method")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":method")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const m = __xar_t18_tmp935;
    return m;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :path string from an HTTP/2 request record. */
/** @param {AcrH2__H2ReqMap} req @returns {string} */
function acr_h2__acrH2ReqPath(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":path")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":path")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const p = __xar_t18_tmp935;
    return p;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :scheme string from an HTTP/2 request record. */
/** @param {AcrH2__H2ReqMap} req @returns {string} */
function acr_h2__acrH2ReqScheme(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":scheme")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":scheme")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const s = __xar_t18_tmp935;
    return s;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :authority string from an HTTP/2 request record. */
/** @param {AcrH2__H2ReqMap} req @returns {string} */
function acr_h2__acrH2ReqAuthority(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":authority")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":authority")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const a = __xar_t18_tmp935;
    return a;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :headers map from an HTTP/2 request record. */
/** @param {AcrH2__H2ReqMap} req @returns {ReadonlyMap<string, string>} */
function acr_h2__acrH2ReqHeaders(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":headers")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const h = __xar_t18_tmp935;
    return h;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :body string from an HTTP/2 request record. */
/** @param {AcrH2__H2ReqMap} req @returns {string} */
function acr_h2__acrH2ReqBody(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":body")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":body")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const b = __xar_t18_tmp935;
    return b;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :status code from an HTTP/2 response record. */
/** @param {AcrH2__H2RespMap} resp @returns {bigint} */
function acr_h2__acrH2RespStatus(resp) {
  const __xar_t18_tmp933 = resp;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":status")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":status")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const s = __xar_t18_tmp935;
    return s;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :headers map from an HTTP/2 response record. */
/** @param {AcrH2__H2RespMap} resp @returns {ReadonlyMap<string, string>} */
function acr_h2__acrH2RespHeaders(resp) {
  const __xar_t18_tmp933 = resp;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":headers")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const h = __xar_t18_tmp935;
    return h;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the :body string from an HTTP/2 response record. */
/** @param {AcrH2__H2RespMap} resp @returns {string} */
function acr_h2__acrH2RespBody(resp) {
  const __xar_t18_tmp933 = resp;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":body")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":body")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const b = __xar_t18_tmp935;
    return b;
  } else {
    throw new Error("Match failure");
  }
}

/** Return the request trailer fields (kept apart from :headers so trailers never override them). */
/** @param {AcrH2__H2ReqMap} req @returns {ReadonlyMap<string, string>} */
function acr_h2__acrH2ReqTrailers(req) {
  const __xar_t18_tmp933 = req;
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":trailers")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":trailers")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp934) && al_truthy(__xar_t18_tmp936))) {
    const tr = __xar_t18_tmp935;
    return tr;
  } else {
    throw new Error("Match failure");
  }
}

/** Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body. */
// local
/** @param {string} method @param {string} path @param {string} scheme @param {string} authority @param {ReadonlyMap<string, string>} headers @param {ReadonlyMap<string, string>} trailers @param {string} body @returns {AcrH2__H2ReqMap} */
function acr_h2__makeReqMap(method, path, scheme, authority, headers, trailers, body) {
  return new Map([
    [sym(":method"), method],
    [sym(":path"), path],
    [sym(":scheme"), scheme],
    [sym(":authority"), authority],
    [sym(":headers"), headers],
    [sym(":trailers"), trailers],
    [sym(":body"), body]
  ]);
}

/** Return the default receive body bound (16 MiB) applied by servers and clients. */
/** @returns {bigint} */
function acr_h2__acrH2DefaultMaxBody() {
  return hp.acrH2DefaultMaxBody();
}

/**
 * Aggregate request-body bytes one connection may buffer across all of its streams before the server
 * withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
 */
/** @returns {bigint} */
function acr_h2__acrH2MaxConnBuffer() {
  return hp.acrH2MaxConnBuffer();
}

/**
 * Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
 * has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
 * ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
 */
/** @returns {bigint} */
function acr_h2__acrH2MaxPendingCtl() {
  return hp.acrH2MaxPendingCtl();
}

/**
 * PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
 * flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
 */
/** @returns {bigint} */
function acr_h2__acrH2MaxCtlFrames() {
  return hp.acrH2MaxCtlFrames();
}

/**
 * Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
 * coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
 */
/** @returns {bigint} */
function acr_h2__acrH2ReaderWindow() {
  return hp.acrH2ReaderWindow();
}

/** Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {string} hblock @param {bigint} off @param {boolean} endStream @param {boolean} first @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writeHeaderBlock(ws, sid, hblock, off, endStream, first) {
  const hlen = al_len(hblock);
  const take = hp.fxMin(al_wrap((hlen - off)), acr_h2__h2wstateMaxFrame(ws));
  const isLast = al_bool((al_wrap((off + take)) >= hlen));
  const fEs = ((al_truthy(first) && al_truthy(endStream)) ? 1n : 0n);
  const fEh = (al_truthy(isLast) ? 4n : 0n);
  const seg = (((off === 0n) && al_truthy(isLast)) ? hblock : al_sub(hblock, off, al_wrap((off + take))));
  const ws1 = acr_h2__writerWrite(ws, acr_h2__acrH2EncodeFrame((al_truthy(first) ? 1n : 9n), (fEs | fEh), sid, seg));
  if ((al_truthy(isLast) || al_truthy(acr_h2__h2wstateClosed(ws1)))) {
    return ws1;
  } else {
    return acr_h2__writeHeaderBlock(ws1, sid, hblock, al_wrap((off + take)), endStream, null);
  }
}

/**
 * Queue a coordinator event behind the frames already batched, so it is only reported once they
 * have actually reached the transport.
 */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} ev @returns {AcrH2__H2WState} */
function acr_h2__writerDefer(ws, ev) {
  return acr_h2__h2wstateWithOut(ws, outbufDefer(acr_h2__h2wstateOut(ws), ev));
}

/** Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {bigint} kind @returns {AcrH2__H2WState} */
function acr_h2__writerNotify(ws, sid, kind) {
  return acr_h2__writerDefer(ws, al_wrap((al_wrap((sid * 2n)) + kind)));
}

/** Report that one control reply left the writer, returning its credit to the coordinator. */
// local
/** @param {AcrH2__H2WState} ws @returns {AcrH2__H2WState} */
function acr_h2__writerCtlAck(ws) {
  return acr_h2__writerDefer(ws, -1n);
}

/** Deliver deferred coordinator events in the order they were queued. */
// local
/** @param {AcrH2__H2WState} ws @param {readonly bigint[]} evs @caps !actors @returns {boolean} */
function acr_h2__writerEmitEvs(ws, evs) {
  if ((evs === null)) {
    return true;
  } else {
    const so = acr_h2__h2wstateSrvOwner(ws);
    const co = acr_h2__h2wstateCliOwner(ws);
    const ev = head(evs);
    if ((ev < 0n)) {
      {
        const __xar_t18_tmp933 = so;
        if ((__xar_t18_tmp933 === null)) {
          null;
        } else {
          const s = __xar_t18_tmp933;
          send(s, h2srvctlack());
        }
      }
      const __xar_t18_tmp933 = co;
      if ((__xar_t18_tmp933 === null)) {
        null;
      } else {
        const c = __xar_t18_tmp933;
        send(c, AcrH2__H2CliCtlAck());
      }
    } else {
      {
        const __xar_t18_tmp933 = so;
        if ((__xar_t18_tmp933 === null)) {
          null;
        } else {
          const s = __xar_t18_tmp933;
          send(s, h2srvwriterev(al_wrap(al_div(ev, 2n)), (ev & 1n)));
        }
      }
      const __xar_t18_tmp933 = co;
      if ((__xar_t18_tmp933 === null)) {
        null;
      } else {
        const c = __xar_t18_tmp933;
        send(c, AcrH2__H2CliWriterEv(al_wrap(al_div(ev, 2n)), (ev & 1n)));
      }
    }
    return acr_h2__writerEmitEvs(ws, tail(evs));
  }
}

/**
 * Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
 * deferred events stay queued so every coordinator waiter is still answered.
 */
// local
/** @param {AcrH2__H2WState} ws @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerFail(ws) {
  if (al_truthy(acr_h2__h2wstateClosed(ws))) {
    return ws;
  } else {
    acr_h2__transportClose(acr_h2__h2wstateTr(ws), 5000n);
    return acr_h2__h2wstateWithOut(
      acr_h2__h2wstateWithClosed(
        acr_h2__h2wstateWithPending(acr_h2__h2wstateWithSwins(ws, new Map()), null),
        true
      ),
      outbufDropBytes(acr_h2__h2wstateOut(ws))
    );
  }
}

/**
 * Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
 * release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
 */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} tmo @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerFlush(ws, tmo) {
  const ob = acr_h2__h2wstateOut(ws);
  const ok = al_or(
    acr_h2__h2wstateClosed(ws),
    () => (
      (h2outbufBytes(ob) === 0n)
        ? true
        : acr_h2__transportWriteAll(acr_h2__h2wstateTr(ws), outbufWire(ob), tmo)
    )
  );
  const ws1 = (al_truthy(ok) ? ws : acr_h2__writerFail(ws));
  const evs = h2outbufEvs(ob);
  const so = acr_h2__h2wstateSrvOwner(ws1);
  if (((!(so === null)) && (!(evs === null)) && (acr_h2__h2wstateCliOwner(ws1) === null))) {
    send(so, h2srvwriterevs(reverse(evs)));
  } else {
    acr_h2__writerEmitEvs(ws1, reverse(evs));
  }
  return acr_h2__h2wstateWithOut(ws1, outbufNew());
}

/** Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} tmo @caps (!io !actors) @returns {boolean} */
function acr_h2__writerFlushAndClose(ws, tmo) {
  const ws1 = acr_h2__writerFlush(ws, tmo);
  const flushOk = al_bool((!al_truthy(acr_h2__h2wstateClosed(ws1))));
  const closeOk = (al_truthy(flushOk) ? acr_h2__transportClose(acr_h2__h2wstateTr(ws1), tmo) : null);
  return (al_truthy(flushOk) ? closeOk : null);
}

/** Flush everything still batched, then close the transport. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} tmo @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerClose(ws, tmo) {
  return acr_h2__writerFail(acr_h2__writerFlush(ws, tmo));
}

/**
 * Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
 * for cleartext h2c sockets.
 */
// local
/** @param {AcrH2__H2WState} ws @returns {bigint} */
function acr_h2__writerCap(ws) {
  const __xar_m = acr_h2__h2wstateTr(ws);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2TcpTransport")) {
    const _fd = __xar_m.fd;
    return 65536n;
  }
  return 16384n;
}

/**
 * Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
 * flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
 */
// local
/** @param {AcrH2__H2WState} ws @param {string} wire @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerWrite(ws, wire) {
  if (al_truthy(acr_h2__h2wstateClosed(ws))) {
    return ws;
  } else {
    const cap = acr_h2__writerCap(ws);
    const ws1 = (
      al_truthy(outbufFitsP(acr_h2__h2wstateOut(ws), al_len(wire), cap))
        ? ws
        : acr_h2__writerFlush(ws, 15000n)
    );
    if (al_truthy(acr_h2__h2wstateClosed(ws1))) {
      return ws1;
    } else {
      const ws2 = acr_h2__h2wstateWithOut(ws1, outbufPush(acr_h2__h2wstateOut(ws1), wire));
      if (al_truthy(outbufFullP(acr_h2__h2wstateOut(ws2), cap))) {
        return acr_h2__writerFlush(ws2, 15000n);
      } else {
        return ws2;
      }
    }
  }
}

/** Forget stream sid: drop its send window (so late responses are discarded) and pending DATA. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @returns {AcrH2__H2WState} */
function acr_h2__writerDropStream(ws, sid) {
  return acr_h2__h2wstateWithPending(
    acr_h2__h2wstateWithSwins(ws, mapDel(acr_h2__h2wstateSwins(ws), sid)),
    dropPendingStream(acr_h2__h2wstatePending(ws), sid, null)
  );
}

/** Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream. */
// local
/** @param {AcrH2__H2WState} ws @param {readonly H2pendingdata[]} items @param {readonly H2pendingdata[]} kept @param {boolean} progressed @caps (!io !actors) @returns {AcrH2__DrainPassRes} */
function acr_h2__drainPendingPass(ws, items, kept, progressed) {
  if (al_truthy(acr_h2__h2wstateClosed(ws))) {
    return acr_h2__makeDrainpassres(ws, null);
  } else if ((items === null)) {
    return acr_h2__makeDrainpassres(acr_h2__h2wstateWithPending(ws, reverse(kept)), progressed);
  } else {
    const item = head(items);
    const sid = h2pendingdataSid(item);
    const swins = acr_h2__h2wstateSwins(ws);
    if ((!swins.has(sid))) {
      return acr_h2__drainPendingPass(ws, tail(items), kept, progressed);
    } else {
      const data = h2pendingdataData(item);
      const off = h2pendingdataOff(item);
      const es = h2pendingdataEndStream(item);
      const rem = al_wrap((al_len(data) - off));
      const swin = (swins.get(sid) ?? null);
      const cwin = acr_h2__h2wstateConnWin(ws);
      const avail = hp.fxMin(
        hp.fxMin(cwin, swin),
        hp.fxMin(
          hp.fxMin(acr_h2__h2wstateMaxFrame(ws), rem),
          outbufDataLimit(acr_h2__h2wstateOut(ws), acr_h2__writerCap(ws), rem)
        )
      );
      if ((avail <= 0n)) {
        return acr_h2__drainPendingPass(ws, tail(items), cons(item, kept), progressed);
      } else {
        const noff = al_wrap((off + avail));
        const done = al_bool((noff >= al_len(data)));
        const fin = (al_truthy(done) ? es : null);
        const wire = acr_h2__acrH2EncodeFrame(0n, (al_truthy(fin) ? 1n : 0n), sid, al_sub(data, off, noff));
        const ws1 = acr_h2__writerWrite(ws, wire);
        if (al_truthy(acr_h2__h2wstateClosed(ws1))) {
          return acr_h2__makeDrainpassres(ws1, null);
        } else {
          const ws2 = acr_h2__h2wstateWithConnWin(ws1, al_wrap((cwin - avail)));
          const ws3 = acr_h2__h2wstateWithSwins(
            ws2,
            (al_truthy(fin) ? mapDel(swins, sid) : mapPut(swins, sid, al_wrap((swin - avail))))
          );
          const kept1 = (al_truthy(done) ? kept : cons(makeH2pendingdata(sid, data, noff, es), kept));
          return acr_h2__drainPendingPass((al_truthy(fin) ? acr_h2__writerNotify(ws3, sid, 0n) : ws3), tail(items), kept1, true);
        }
      }
    }
  }
}

/** Repeatedly drain pending outbound DATA until all is sent or flow-control windows block. */
// local
/** @param {AcrH2__H2WState} ws @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__drainPendingAll(ws) {
  if ((al_truthy(acr_h2__h2wstateClosed(ws)) ||
    (acr_h2__h2wstatePending(ws) === null) ||
    (acr_h2__h2wstateConnWin(ws) <= 0n))) {
    return ws;
  } else {
    const r = acr_h2__drainPendingPass(ws, acr_h2__h2wstatePending(ws), null, null);
    if (al_truthy(acr_h2__drainpassresProgressed(r))) {
      return acr_h2__drainPendingAll(acr_h2__drainpassresWs(r));
    } else {
      return acr_h2__drainpassresWs(r);
    }
  }
}

/** Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {string} hblock @param {string} body @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerEmitBlock(ws, sid, hblock, body) {
  const blen = al_len(body);
  const ws1 = acr_h2__writeHeaderBlock(ws, sid, hblock, 0n, al_bool((blen === 0n)), true);
  if (al_truthy(acr_h2__h2wstateClosed(ws1))) {
    return ws1;
  } else if ((blen === 0n)) {
    return acr_h2__h2wstateWithSwins(
      acr_h2__writerNotify(ws1, sid, 0n),
      mapDel(acr_h2__h2wstateSwins(ws1), sid)
    );
  } else {
    const sw = acr_h2__h2wstateSwins(ws1);
    const swin = (sw.has(sid) ? (sw.get(sid) ?? null) : acr_h2__h2wstatePeerInitWin(ws1));
    const cwin = acr_h2__h2wstateConnWin(ws1);
    if (((acr_h2__h2wstatePending(ws1) === null) &&
      (blen <= cwin) &&
      (blen <= swin) &&
      (blen <= acr_h2__h2wstateMaxFrame(ws1)))) {
      const ws2 = acr_h2__writerWrite(ws1, acr_h2__acrH2EncodeFrame(0n, 1n, sid, body));
      if (al_truthy(acr_h2__h2wstateClosed(ws2))) {
        return ws2;
      } else {
        return acr_h2__writerNotify(acr_h2__h2wstateWithSwins(acr_h2__h2wstateWithConnWin(ws2, al_wrap((cwin - blen))), mapDel(sw, sid)), sid, 0n);
      }
    } else {
      return acr_h2__drainPendingAll(acr_h2__h2wstateWithPending(
        acr_h2__h2wstateWithSwins(ws1, (sw.has(sid) ? sw : mapPut(sw, sid, swin))),
        append(acr_h2__h2wstatePending(ws1), [makeH2pendingdata(sid, body, 0n, true)])
      ));
    }
  }
}

/** HPACK-encode and emit a header block for sid with optional body. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {readonly [string, string][]} pseudo @param {ReadonlyMap<string, string>} headers @param {string} body @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerSendHeaders(ws, sid, pseudo, headers, body) {
  const enc = acr_h2__acrH2HpackEncode(acr_h2__h2wstateHpack(ws), append(pseudo, mapToHeaderPairs(headers, mapKeys(headers), null)), true);
  return acr_h2__writerEmitBlock(acr_h2__h2wstateWithHpack(ws, tail(enc)), sid, head(enc), body);
}

/** Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {bigint} st @param {ReadonlyMap<string, string>} headers @param {string} body @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerSendResp(ws, sid, st, headers, body) {
  const res = respHpackEncode(acr_h2__h2wstateHpack(ws), acr_h2__h2wstateRcache(ws), st, headers);
  const ws1 = acr_h2__h2wstateWithRcache(acr_h2__h2wstateWithHpack(ws, al_at(res, 1n)), al_at(res, 2n));
  return acr_h2__writerEmitBlock(ws1, sid, al_at(res, 0n), body);
}

/** HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks. */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {ReadonlyMap<string, string>} headers @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerSendInfo(ws, sid, headers) {
  if ((al_truthy(acr_h2__h2wstateClosed(ws)) || (!acr_h2__h2wstateSwins(ws).has(sid)))) {
    return ws;
  } else {
    const enc = acr_h2__acrH2HpackEncode(acr_h2__h2wstateHpack(ws), cons(cons(":status", "103"), mapToHeaderPairs(headers, mapKeys(headers), null)), true);
    return acr_h2__writeHeaderBlock(acr_h2__h2wstateWithHpack(ws, tail(enc)), sid, head(enc), 0n, null, true);
  }
}

/**
 * Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
 * stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
 */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} sid @param {bigint} inc @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerWindowUpdate(ws, sid, inc) {
  const swins = acr_h2__h2wstateSwins(ws);
  if (al_truthy(acr_h2__h2wstateClosed(ws))) {
    return ws;
  } else if ((sid === 0n)) {
    const nw = al_wrap((acr_h2__h2wstateConnWin(ws) + inc));
    if ((nw > 2147483647n)) {
      return acr_h2__writerClose(acr_h2__writerWrite(ws, acr_h2__acrH2FrameGoaway(0n, 3n, "connection window overflow")), 5000n);
    } else {
      return acr_h2__drainPendingAll(acr_h2__h2wstateWithConnWin(ws, nw));
    }
  } else if ((!swins.has(sid))) {
    return ws;
  } else {
    const nw = al_wrap(((swins.get(sid) ?? null) + inc));
    if ((nw > 2147483647n)) {
      return acr_h2__writerNotify(acr_h2__writerDropStream(acr_h2__writerWrite(ws, acr_h2__acrH2FrameRstStream(sid, 3n)), sid), sid, 1n);
    } else {
      return acr_h2__drainPendingAll(acr_h2__h2wstateWithSwins(ws, mapPut(swins, sid, nw)));
    }
  }
}

/**
 * Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
 * INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
 */
// local
/** @param {AcrH2__H2WState} ws @param {bigint} mf @param {bigint} iw @param {bigint} ht @param {bigint} minHt @param {bigint} peakIw @caps (!io !actors) @returns {AcrH2__H2WState} */
function acr_h2__writerPeerSettings(ws, mf, iw, ht, minHt, peakIw) {
  if (al_truthy(acr_h2__h2wstateClosed(ws))) {
    return ws;
  } else {
    const oldIw = acr_h2__h2wstatePeerInitWin(ws);
    const sw0 = acr_h2__h2wstateSwins(ws);
    const ks = mapKeys(sw0);
    const peakOvf = (
      (peakIw > iw)
        ? (
          (peakIw > oldIw)
            ? streamWinsOverflowP(adjustStreamWins(sw0, ks, al_wrap((peakIw - oldIw))), ks)
            : null
        )
        : null
    );
    const delta = al_wrap((iw - oldIw));
    const sw1 = ((delta === 0n) ? sw0 : adjustStreamWins(sw0, ks, delta));
    const hp1 = acr_h2__acrH2HpackSetProtoMax(acr_h2__acrH2HpackSetProtoMax(acr_h2__h2wstateHpack(ws), minHt), ht);
    const ws1 = acr_h2__makeH2wstate(
      acr_h2__h2wstateTr(ws),
      hp1,
      acr_h2__h2wstateConnWin(ws),
      iw,
      mf,
      sw1,
      acr_h2__h2wstatePending(ws),
      null,
      acr_h2__h2wstateSrvOwner(ws),
      acr_h2__h2wstateCliOwner(ws),
      acr_h2__h2wstateOut(ws),
      null
    );
    if ((al_truthy(peakOvf) || al_truthy(streamWinsOverflowP(sw1, ks)))) {
      return acr_h2__writerClose(acr_h2__writerWrite(ws1, acr_h2__acrH2FrameGoaway(0n, 3n, "initial window size overflow")), 5000n);
    } else {
      return acr_h2__drainPendingAll(ws1);
    }
  }
}

/**
 * Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
 * any write failure closes the transport exactly once so descriptors never leak. Frames from every
 * command already queued are batched and flushed in one write once the mailbox is momentarily empty.
 */
// local
/** @param {AcrH2__H2WState} ws @caps (!io !actors) @returns {string} */
function acr_h2__h2WriterLoop(ws) {
  const __xar_msg = recvTimeout((al_truthy(outbufIdleP(acr_h2__h2wstateOut(ws))) ? 3600000n : 0n)); // recv-match
  if (__xar_msg === null) {
    return acr_h2__h2WriterLoop(acr_h2__writerFlush(ws, 15000n));
  } else {
    const __xar_m = __xar_msg[1];
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerWrite(ws, wire));
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerCtlAck(acr_h2__writerWrite(ws, wire)));
    }
    if (false) {
      if (al_truthy(acr_h2__h2wstateClosed(ws))) {
        return acr_h2__h2WriterLoop(ws);
      } else {
        return acr_h2__h2WriterLoop(acr_h2__h2wstateWithSwins(
          ws,
          mapPut(acr_h2__h2wstateSwins(ws), sid, acr_h2__h2wstatePeerInitWin(ws))
        ));
      }
    }
    if (false) {
      if (al_truthy(acr_h2__h2wstateClosed(ws))) {
        return acr_h2__h2WriterLoop(ws);
      } else {
        return acr_h2__h2WriterLoop(acr_h2__writerSendHeaders(ws, sid, (
          al_equal(method, "CONNECT")
            ? [cons(":method", method), cons(":authority", authority)]
            : [
              cons(":method", method),
              cons(":scheme", scheme),
              cons(":authority", authority),
              cons(":path", path)
            ]
        ), headers, body));
      }
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerSendInfo(ws, sid, headers));
    }
    if (false) {
      if ((al_truthy(acr_h2__h2wstateClosed(ws)) || (!acr_h2__h2wstateSwins(ws).has(sid)))) {
        return acr_h2__h2WriterLoop(ws);
      } else {
        const st = (((status >= 200n) && (status <= 599n)) ? status : 500n);
        return acr_h2__h2WriterLoop(acr_h2__writerSendResp(ws, sid, st, headers, body));
      }
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerWindowUpdate(ws, sid, inc));
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerPeerSettings(ws, newMaxFrame, newInitWin, newHdrTbl, minHt, peakIw));
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerDropStream(ws, sid));
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerDropStream(acr_h2__writerWrite(ws, acr_h2__acrH2FrameRstStream(sid, errCode)), sid));
    }
    if (false) {
      if (acr_h2__h2wstateSwins(ws).has(sid)) {
        return acr_h2__h2WriterLoop(acr_h2__writerDropStream(acr_h2__writerWrite(ws, acr_h2__acrH2FrameRstStream(sid, errCode)), sid));
      } else {
        return acr_h2__h2WriterLoop(ws);
      }
    }
    if (false) {
      return acr_h2__h2WriterLoop(acr_h2__writerWrite(ws, acr_h2__acrH2FrameGoaway(lastSid, errCode, debug)));
    }
    if (false) {
      const ok = acr_h2__writerFlushAndClose(acr_h2__writerWrite(ws, acr_h2__acrH2FrameGoaway(lastSid, errCode, debug)), 3000n);
      writerAckClose(replyTo, ok);
      return sym("closed");
    }
    if (false) {
      acr_h2__writerClose(ws, 3000n);
      writerAck(replyTo);
      return sym("stopped");
    }
    return null;
  }
}

/** Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time. */
// local
/** @param {AcrH2__H2Transport} tr @param {string} buf @param {bigint} off @param {bigint} maxFrame @caps (!io !actors) @returns {Readframeres} */
function acr_h2__readFrameFromTransport(tr, buf, off, maxFrame) {
  const __xar_m = acr_h2__transportReadExact(tr, buf, off, 9n, -1n);
  if (false) {
    return makeReadframeres(sym("eof"), null, 0n, "", "", 0n);
  }
  if (false) {
    const plen = hp.readU24Be(hdr9, 0n);
    const ftype = al_at(hdr9, 3n);
    const flags = al_at(hdr9, 4n);
    const sid = hp.readU31Be(hdr9, 5n);
    if ((plen > maxFrame)) {
      return makeReadframeres(sym("err"), null, 6n, "frame exceeds SETTINGS_MAX_FRAME_SIZE", "", 0n);
    } else {
      const __xar_m_2 = acr_h2__transportReadExact(tr, buf1, off1, plen, -1n);
      if (false) {
        return makeReadframeres(sym("eof"), null, 0n, "", "", 0n);
      }
      if (false) {
        const frame = acr_h2__makeH2frame(ftype, flags, sid, payload);
        const __xar_t18_tmp933 = hp.validateH2Frame(frame);
        if ((__xar_t18_tmp933 === null)) {
          return makeReadframeres(sym("ok"), frame, 0n, "", buf2, off2);
        } else {
          const verr = __xar_t18_tmp933;
          return makeReadframeres(sym("err"), null, head(verr), tail(verr), "", 0n);
        }
      }
      return null;
    }
  }
  return null;
}

/**
 * Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
 * than acr-h2-reader-window ahead of it.
 */
// local
/** @param {AcrH2__H2Transport} tr @param {string} buf @param {bigint} off @param {bigint} maxFrame @param {Pid<AcrH2__H2ClientCmd>} coord @param {bigint} credits @caps (!io !actors) @returns {string} */
function acr_h2__h2CliReaderLoop(tr, buf, off, maxFrame, coord, credits) {
  const cr = readerAwaitCredit(credits);
  if ((cr < 0n)) {
    return sym("stopped");
  } else {
    const r = acr_h2__readFrameFromTransport(tr, buf, off, maxFrame);
    const tag = readframeresTag(r);
    const mframe = readframeresFrame(r);
    if ((al_eq(tag, sym("ok")) && (!(mframe === null)))) {
      send(coord, AcrH2__H2CliInFrame(mframe));
      return acr_h2__h2CliReaderLoop(tr, readframeresRest(r), readframeresOff(r), maxFrame, coord, al_wrap((cr - 1n)));
    } else if (al_eq(tag, sym("err"))) {
      send(coord, AcrH2__H2CliInErr(readframeresErrCode(r), readframeresErrDetail(r)));
      return sym("err");
    } else {
      send(coord, AcrH2__H2CliInEof());
      return sym("eof");
    }
  }
}

/**
 * Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
 * than acr-h2-reader-window ahead of it.
 */
// local
/** @param {AcrH2__H2Transport} tr @param {string} buf @param {bigint} off @param {bigint} maxFrame @param {Pid<H2srvcoordmsg>} coord @param {bigint} credits @caps (!io !actors) @returns {string} */
function acr_h2__h2SrvReaderLoop(tr, buf, off, maxFrame, coord, credits) {
  const cr = readerAwaitCredit(credits);
  if ((cr < 0n)) {
    return sym("stopped");
  } else {
    const r = acr_h2__readFrameFromTransport(tr, buf, off, maxFrame);
    const tag = readframeresTag(r);
    const mframe = readframeresFrame(r);
    if ((al_eq(tag, sym("ok")) && (!(mframe === null)))) {
      send(coord, h2srvinframe(mframe));
      return acr_h2__h2SrvReaderLoop(tr, readframeresRest(r), readframeresOff(r), maxFrame, coord, al_wrap((cr - 1n)));
    } else if (al_eq(tag, sym("err"))) {
      send(coord, h2srvinerr(readframeresErrCode(r), readframeresErrDetail(r)));
      return sym("err");
    } else {
      send(coord, h2srvineof());
      return sym("eof");
    }
  }
}

/**
 * Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
 * H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
 * follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
 * to retire the worker (srv-small-job-p).
 */
// local
/** @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @param {Pid<H2writercmd>} writer @param {Pid<H2srvcoordmsg>} coord @param {bigint} sid @param {AcrH2__H2ReqMap} req @caps (!io !actors !e) @returns {boolean} */
function acr_h2__srvWorkerRun(handler, writer, coord, sid, req) {
  const __xar_t18_tmp933 = handler(req);
  const __xar_t18_tmp934 = (__xar_t18_tmp933 instanceof Map);
  const __xar_t18_tmp935 = (al_truthy(__xar_t18_tmp934) ? ((__xar_t18_tmp933).get(sym(":status")) ?? null) : null);
  const __xar_t18_tmp936 = (
    al_truthy(__xar_t18_tmp934)
      ? ((__xar_t18_tmp935 === null) ? (__xar_t18_tmp933).has(sym(":status")) : true)
      : null
  );
  const __xar_t18_tmp937 = (al_truthy(__xar_t18_tmp934) ? __xar_t18_tmp936 : null);
  const __xar_t18_tmp938 = (al_truthy(__xar_t18_tmp937) ? ((__xar_t18_tmp933).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp939 = (
    al_truthy(__xar_t18_tmp937)
      ? ((__xar_t18_tmp938 === null) ? (__xar_t18_tmp933).has(sym(":headers")) : true)
      : null
  );
  const __xar_t18_tmp940 = (al_truthy(__xar_t18_tmp937) ? __xar_t18_tmp939 : null);
  const __xar_t18_tmp941 = (al_truthy(__xar_t18_tmp940) ? ((__xar_t18_tmp933).get(sym(":body")) ?? null) : null);
  const __xar_t18_tmp942 = (
    al_truthy(__xar_t18_tmp940)
      ? ((__xar_t18_tmp941 === null) ? (__xar_t18_tmp933).has(sym(":body")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp940) && al_truthy(__xar_t18_tmp942))) {
    const status = __xar_t18_tmp935;
    const hdrs = __xar_t18_tmp938;
    const body = __xar_t18_tmp941;
    send(coord, h2srvworkerdone(sid, self(), srvSmallJobP(acr_h2__acrH2ReqBody(req), body)));
    srvSendResp(writer, sid, status, hdrs, body);
    return true;
  } else {
    throw new Error("Match failure");
  }
}

/**
 * Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
 * only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
 * or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
 */
// local
/** @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @param {Pid<H2writercmd>} writer @param {Pid<H2srvcoordmsg>} coord @param {boolean} retiring @caps (!io !actors !e) @returns {string} */
function acr_h2__h2SrvWorkerLoop(handler, writer, coord, retiring) {
  const __xar_msg = recvTimeout((al_truthy(retiring) ? 5000n : 60000n)); // recv-match
  if (__xar_msg === null) {
    if (al_truthy(retiring)) {
      return sym("retired");
    } else {
      send(coord, h2srvworkeridleexit(self()));
      return acr_h2__h2SrvWorkerLoop(handler, writer, coord, true);
    }
  } else {
    const __xar_m = __xar_msg[1];
    if (false) {
      acr_h2__srvWorkerRun(handler, writer, coord, sid, acr_h2__makeReqMap(method, path, scheme, authority, headers, trailers, body));
      if (al_truthy(srvWorkerVerdict(coord, al_wrap((sysTimeNs() + 10000000000n)), 10000n))) {
        return acr_h2__h2SrvWorkerLoop(handler, writer, coord, null);
      } else {
        return sym("stopped");
      }
    }
    if (false) {
      return sym("stopped");
    }
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const p = head(tail(__xar_m));
      if (al_equal(p, coord)) {
        return sym("orphaned");
      }
    }
    return acr_h2__h2SrvWorkerLoop(handler, writer, coord, retiring);
  }
}

/**
 * Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
 * rather than once per stream.
 */
// local
/** @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @param {Pid<H2writercmd>} writer @caps (!io !actors !e) @returns {Pid<H2workermsg>} */
function acr_h2__spawnSrvWorker(handler, writer) {
  const coord = self();
  const w = spawn(
    (() => {
      monitor(coord);
      return acr_h2__h2SrvWorkerLoop(handler, writer, coord, null);
    }),
    null
  );
  monitor(w);
  return w;
}

/**
 * Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
 * mark the handler live.
 */
// local
/** @param {H2srvstate} ss @param {bigint} sid @param {string} method @param {string} path @param {string} scheme @param {string} authority @param {ReadonlyMap<string, string>} headers @param {ReadonlyMap<string, string>} trailers @param {string} body @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {H2srvstate} */
function acr_h2__srvDispatch(ss, sid, method, path, scheme, authority, headers, trailers, body, handler) {
  const w = (() => {
    const __xar_t18_tmp933 = srvWorkerTake(ss);
    if ((__xar_t18_tmp933 === null)) {
      return acr_h2__spawnSrvWorker(handler, h2srvstateWriter(ss));
    } else {
      const pooled = __xar_t18_tmp933;
      return pooled;
    }
  })();
  send(w, h2wkrun(sid, method, path, scheme, authority, headers, trailers, body));
  return h2srvstateWithActive(
    srvDropStream(srvWorkerAssign(ss, w, sid), sid),
    activeSet(h2srvstateActive(ss), sid, 2n)
  );
}

/**
 * Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
 * run), reject malformed headers, and dispatch at once when the request carries no body.
 */
// local
/** @param {H2srvstate} ss @param {bigint} sid @param {readonly [string, string][]} pairs @param {boolean} es @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvOnNewStream(ss, sid, pairs, es, handler) {
  const ss_2 = srvAwaitSlot(ss, 100n);
  const ph = parseHeaderBlock(pairs, 0n);
  const writer = h2srvstateWriter(ss_2);
  if ((al_len(h2srvstateActive(ss_2)) >= h2srvstateMaxStreams(ss_2))) {
    return srvResetStreamChecked(ss_2, sid, 7n);
  } else if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
    return srvResetStreamChecked(ss_2, sid, 1n);
  } else if ((h2parsedheadersClen(ph) > h2srvstateMaxBody(ss_2))) {
    return srvResetStreamChecked(ss_2, sid, 8n);
  } else {
    send(writer, h2wopenstream(sid));
    const ss1 = h2srvstateWithActive(ss_2, activeSet(h2srvstateActive(ss_2), sid, 1n));
    if ((al_truthy(es) && (h2parsedheadersClen(ph) > 0n))) {
      return srvResetStreamChecked(ss1, sid, 1n);
    } else if (al_truthy(es)) {
      return acr_h2__srvDispatch(ss1, sid, h2parsedheadersMethod(ph), h2parsedheadersPath(ph), h2parsedheadersScheme(ph), h2parsedheadersAuthority(ph), h2parsedheadersHeaders(ph), new Map(), "", handler);
    } else {
      return h2srvstateWithStreams(
        ss1,
        mapPut(h2srvstateStreams(ss1), sid, makeH2srvstream(
          h2parsedheadersMethod(ph),
          h2parsedheadersPath(ph),
          h2parsedheadersScheme(ph),
          h2parsedheadersAuthority(ph),
          h2parsedheadersHeaders(ph),
          null,
          0n,
          h2parsedheadersClen(ph),
          65535n,
          0n
        ))
      );
    }
  }
}

/**
 * Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
 * pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
 */
// local
/** @param {H2srvstate} ss @param {bigint} sid @param {readonly [string, string][]} pairs @param {boolean} es @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvOnTrailers(ss, sid, pairs, es, handler) {
  const st = (h2srvstateStreams(ss).get(sid) ?? null);
  const ph = parseHeaderBlock(pairs, 2n);
  if (((!al_truthy(es)) || (!(al_equal(h2parsedheadersErr(ph), ""))))) {
    return srvResetStreamChecked(ss, sid, 1n);
  } else if (((h2srvstreamClen(st) >= 0n) && (!(h2srvstreamClen(st) === h2srvstreamRecvBytes(st))))) {
    return srvResetStreamChecked(ss, sid, 1n);
  } else {
    return acr_h2__srvDispatch(ss, sid, h2srvstreamMethod(st), h2srvstreamPath(st), h2srvstreamScheme(st), h2srvstreamAuthority(st), h2srvstreamHeaders(st), h2parsedheadersHeaders(ph), bytesConcat(reverse(h2srvstreamBodyChunks(st))), handler);
  }
}

/** Decode a complete server header block (keeping HPACK state in sync even for refused streams). */
// local
/** @param {H2srvstate} ss @param {bigint} sid @param {string} hblock @param {boolean} es @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvFinishHeaders(ss, sid, hblock, es, handler) {
  const __xar_m = hp.hpackDecodeBlock(h2srvstateHpack(ss), hblock);
  if (false) {
    return srvGoaway(ss, 9n, detail);
  }
  if (false) {
    const ss1 = h2srvstateWithHpack(ss, hpack1);
    if (h2srvstateStreams(ss1).has(sid)) {
      return acr_h2__srvOnTrailers(ss1, sid, pairs, es, handler);
    } else {
      return acr_h2__srvOnNewStream(ss1, sid, pairs, es, handler);
    }
  }
  return null;
}

/** Handle a CONTINUATION frame while a header block is open on cont-sid. */
// local
/** @param {H2srvstate} ss @param {AcrH2__H2Frame} frame @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvOnContinuation(ss, frame, handler) {
  const contSid = h2srvstateContSid(ss);
  if (((!(acr_h2__h2frameFtype(frame) === 9n)) || (!(acr_h2__h2frameStreamId(frame) === contSid)))) {
    return srvGoaway(ss, 1n, "expected CONTINUATION frame");
  } else {
    const chunks1 = cons(acr_h2__h2framePayload(frame), h2srvstateContChunks(ss));
    const eh = al_bool((!((acr_h2__h2frameFlags(frame) & 4n) === 0n)));
    if (al_truthy(headerBlockTooBig(chunks1))) {
      return srvGoaway(ss, 11n, "header block too large");
    } else if ((!al_truthy(eh))) {
      return h2srvstateWithContChunks(ss, chunks1);
    } else {
      return acr_h2__srvFinishHeaders(srvClearCont(ss), contSid, bytesConcat(reverse(chunks1)), h2srvstateContEs(ss), handler);
    }
  }
}

/** Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers. */
// local
/** @param {H2srvstate} ss @param {AcrH2__H2Frame} frame @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvOnHeaders(ss, frame, handler) {
  const sid = acr_h2__h2frameStreamId(frame);
  const flags = acr_h2__h2frameFlags(frame);
  if (((!h2srvstateStreams(ss).has(sid)) && (((sid & 1n) === 0n) || (sid <= h2srvstateLastSid(ss))))) {
    return srvGoaway(ss, 1n, "invalid client stream ID");
  } else {
    const frag = hp.stripHeadersEnvelope(flags, acr_h2__h2framePayload(frame));
    const es = al_bool((!((flags & 1n) === 0n)));
    const eh = al_bool((!((flags & 4n) === 0n)));
    const isNew = al_bool((!h2srvstateStreams(ss).has(sid)));
    const ss0 = (al_truthy(isNew) ? srvNoteOpen(ss) : ss);
    const ss1 = h2srvstateWithLastSid(ss0, hp.fxMax(sid, h2srvstateLastSid(ss0)));
    if ((!al_truthy(eh))) {
      return h2srvstateWithContEs(h2srvstateWithContChunks(h2srvstateWithContSid(ss1, sid), [frag]), es);
    } else {
      return acr_h2__srvFinishHeaders(ss1, sid, frag, es, handler);
    }
  }
}

/**
 * Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
 * content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
 */
// local
/** @param {H2srvstate} ss @param {AcrH2__H2Frame} frame @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvOnData(ss, frame, handler) {
  const sid = acr_h2__h2frameStreamId(frame);
  const flags = acr_h2__h2frameFlags(frame);
  const payload = acr_h2__h2framePayload(frame);
  const flen = al_len(payload);
  const writer = h2srvstateWriter(ss);
  const connWin = h2srvstateConnWin(ss);
  if ((flen > connWin)) {
    return srvGoaway(ss, 3n, "connection receive window exceeded");
  } else {
    const cwin1 = al_wrap((connWin - flen));
    const ccons1 = al_wrap((h2srvstateConnConsumed(ss) + flen));
    const updC = al_bool((ccons1 >= 16384n));
    const ss1 = h2srvstateWithConnConsumed(
      h2srvstateWithConnWin(ss, (al_truthy(updC) ? al_wrap((cwin1 + ccons1)) : cwin1)),
      (al_truthy(updC) ? 0n : ccons1)
    );
    if (al_truthy(updC)) {
      send(writer, h2wsendraw(acr_h2__acrH2FrameWindowUpdate(0n, ccons1)));
    }
    if (al_truthy(srvIdleP(ss1, sid))) {
      return srvGoaway(ss1, 1n, "DATA on idle stream");
    } else if ((!h2srvstateStreams(ss1).has(sid))) {
      return srvResetStreamChecked(ss1, sid, 5n);
    } else {
      const st = (h2srvstateStreams(ss1).get(sid) ?? null);
      const data = hp.stripDataPadding(flags, payload);
      const dlen = al_len(data);
      const nbytes = al_wrap((h2srvstreamRecvBytes(st) + dlen));
      const nbuffered = al_wrap((h2srvstateBuffered(ss1) + dlen));
      const clen = h2srvstreamClen(st);
      const es = al_bool((!((flags & 1n) === 0n)));
      const chunks1 = ((dlen === 0n) ? h2srvstreamBodyChunks(st) : cons(data, h2srvstreamBodyChunks(st)));
      if ((flen > h2srvstreamRecvWin(st))) {
        return srvResetStreamChecked(ss1, sid, 3n);
      } else if ((nbytes > h2srvstateMaxBody(ss1))) {
        return srvResetStreamChecked(ss1, sid, 8n);
      } else if (((clen >= 0n) && (nbytes > clen))) {
        return srvResetStreamChecked(ss1, sid, 1n);
      } else if ((al_truthy(es) && (clen >= 0n) && (!(nbytes === clen)))) {
        return srvResetStreamChecked(ss1, sid, 1n);
      } else if (al_truthy(es)) {
        return acr_h2__srvDispatch(ss1, sid, h2srvstreamMethod(st), h2srvstreamPath(st), h2srvstreamScheme(st), h2srvstreamAuthority(st), h2srvstreamHeaders(st), new Map(), bytesConcat(reverse(chunks1)), handler);
      } else if ((nbuffered > h2srvstateBufMax(ss1))) {
        return srvResetStreamChecked(ss1, sid, 11n);
      } else {
        const swin1 = al_wrap((h2srvstreamRecvWin(st) - flen));
        const scons1 = al_wrap((h2srvstreamRecvConsumed(st) + flen));
        const updS = al_bool((scons1 >= 16384n));
        const st1 = makeH2srvstream(
          h2srvstreamMethod(st),
          h2srvstreamPath(st),
          h2srvstreamScheme(st),
          h2srvstreamAuthority(st),
          h2srvstreamHeaders(st),
          chunks1,
          nbytes,
          clen,
          (al_truthy(updS) ? al_wrap((swin1 + scons1)) : swin1),
          (al_truthy(updS) ? 0n : scons1)
        );
        if (al_truthy(updS)) {
          send(writer, h2wsendraw(acr_h2__acrH2FrameWindowUpdate(sid, scons1)));
        }
        return h2srvstateWithBuffered(
          h2srvstateWithStreams(ss1, mapPut(h2srvstateStreams(ss1), sid, st1)),
          nbuffered
        );
      }
    }
  }
}

/** Dispatch one validated incoming frame on a server connection; nil ends the connection. */
// local
/** @param {H2srvstate} ss @param {AcrH2__H2Frame} frame @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(H2srvstate | null)} */
function acr_h2__srvOnFrame(ss, frame, handler) {
  const ftype = acr_h2__h2frameFtype(frame);
  const flags = acr_h2__h2frameFlags(frame);
  const sid = acr_h2__h2frameStreamId(frame);
  const payload = acr_h2__h2framePayload(frame);
  const writer = h2srvstateWriter(ss);
  if ((h2srvstateContSid(ss) > 0n)) {
    return acr_h2__srvOnContinuation(ss, frame, handler);
  } else if (((!al_truthy(h2srvstateGotSettings(ss))) && (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
    return srvGoaway(ss, 1n, "first frame must be SETTINGS");
  } else if ((ftype === 9n)) {
    return srvGoaway(ss, 1n, "unexpected CONTINUATION frame");
  } else if ((ftype === 4n)) {
    if ((!((flags & 1n) === 0n))) {
      return ss;
    } else {
      return srvOnSettings(ss, payload);
    }
  } else if ((ftype === 6n)) {
    if (((flags & 1n) === 0n)) {
      return srvSendCtl(ss, acr_h2__acrH2FramePing(payload, true));
    } else {
      return ss;
    }
  } else if ((ftype === 8n)) {
    if ((sid === 0n)) {
      send(writer, h2wwindowupdate(0n, hp.readU31Be(payload, 0n)));
      return ss;
    } else if (al_truthy(srvIdleP(ss, sid))) {
      return srvGoaway(ss, 1n, "WINDOW_UPDATE on idle stream");
    } else if (h2srvstateActive(ss).has(sid)) {
      send(writer, h2wwindowupdate(sid, hp.readU31Be(payload, 0n)));
      return ss;
    } else {
      return ss;
    }
  } else if ((ftype === 3n)) {
    if (al_truthy(srvIdleP(ss, sid))) {
      return srvGoaway(ss, 1n, "RST_STREAM on idle stream");
    } else {
      return srvOnRst(ss, sid);
    }
  } else if ((ftype === 7n)) {
    send(writer, h2wstop(null));
    srvWakeReader(ss);
    return null;
  } else if ((ftype === 5n)) {
    return srvGoaway(ss, 1n, "PUSH_PROMISE from client");
  } else if ((ftype === 1n)) {
    return acr_h2__srvOnHeaders(ss, frame, handler);
  } else if ((ftype === 0n)) {
    return acr_h2__srvOnData(ss, frame, handler);
  } else {
    return ss;
  }
}

/** Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport. */
// local
/** @param {H2srvstate} ss @param {AcrH2__H2Transport} tr @caps (!io !actors) @returns {string} */
function acr_h2__srvStopConnClose(ss, tr) {
  const dl = al_wrap((net.acrMonotonicNs() + 3500000000n));
  const w = h2srvstateWriter(ss);
  const rep = self();
  monitor(w);
  send(w, h2wgoawayandclose(h2srvstateLastSid(ss), 0n, "server stopping", rep));
  const ok = (() => {
    const __xar_msg = recvTimeout(3500n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        if (al_equal(from, w)) {
          return res;
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, w)) {
          return null;
        }
      }
      return null;
    }
  })();
  srvWakeReader(ss);
  srvStopWorkers(ss);
  if (al_truthy(ok)) {
    return sym("stopped");
  } else {
    const rem = al_wrap(al_div(al_wrap((dl - net.acrMonotonicNs())), 1000000n));
    sup.unlink(w);
    sup.exitActor(w, sym("kill"));
    if ((!(al_truthy(acr_h2__transportClose(tr, rem))))) {
      const __xar_m = tr;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2ActorTransport")) {
        const rd = __xar_m.reader;
        const wr = __xar_m.writer;
        sup.exitActor(wr, sym("kill"));
        sup.exitActor(rd, sym("kill"));
        null;
      } else {
        null;
      }
    }
    return sym("timeout");
  }
}

/** Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers. */
// local
/** @param {H2srvstate} ss @param {AcrH2__H2Transport} tr @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {string} */
function acr_h2__h2SrvCoordLoop(ss, tr, handler) {
  const __xar_msg = recv(); // recv-match
  if (false) {
    return acr_h2__srvStopConnClose(ss, tr);
  }
  if (false) {
    send(h2srvstateWriter(ss), h2wstop(null));
    srvWakeReader(ss);
    srvStopWorkers(ss);
    return sym("eof");
  }
  if (false) {
    send(h2srvstateWriter(ss), h2wgoawayandclose(h2srvstateLastSid(ss), code, detail, null));
    srvWakeReader(ss);
    srvStopWorkers(ss);
    return sym("proto-err");
  }
  if (false) {
    const __xar_t18_tmp933 = srvCheckWriterFlood(srvApplyWriterEv(ss, sid, kind));
    if ((__xar_t18_tmp933 === null)) {
      srvStopWorkers(ss);
      return sym("closed");
    } else {
      const r = __xar_t18_tmp933;
      return acr_h2__h2SrvCoordLoop(r, tr, handler);
    }
  }
  if (false) {
    const __xar_t18_tmp933 = srvCheckWriterFlood(srvApplyWriterEvs(ss, evs));
    if ((__xar_t18_tmp933 === null)) {
      srvStopWorkers(ss);
      return sym("closed");
    } else {
      const r = __xar_t18_tmp933;
      return acr_h2__h2SrvCoordLoop(r, tr, handler);
    }
  }
  if (false) {
    return acr_h2__h2SrvCoordLoop(h2srvstateWithCtlPending(ss, hp.fxMax(0n, al_wrap((h2srvstateCtlPending(ss) - 1n)))), tr, handler);
  }
  if (false) {
    return acr_h2__h2SrvCoordLoop(srvWorkerDone(ss, sid, w, reuse), tr, handler);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (h2srvstateWorkers(ss).has(p)) {
      return acr_h2__h2SrvCoordLoop(srvWorkerDown(ss, p), tr, handler);
    }
  }
  if (false) {
    return acr_h2__h2SrvCoordLoop(srvWorkerIdleExit(ss, w), tr, handler);
  }
  if (false) {
    const __xar_t18_tmp933 = acr_h2__srvOnFrame(ss, frame, handler);
    if ((__xar_t18_tmp933 === null)) {
      srvStopWorkers(ss);
      return sym("closed");
    } else {
      const r = __xar_t18_tmp933;
      return acr_h2__h2SrvCoordLoop(srvGrantCredit(r), tr, handler);
    }
  }
  return null;
}

/**
 * Run the HTTP/2 server protocol over a connected transport with explicit receive body and
 * concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
 */
/** @param {AcrH2__H2Transport} tr @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @param {bigint} maxBody @param {bigint} maxStreams @caps (!io !actors !e) @returns {string} */
function acr_h2__acrH2ServeTransportOpts(tr, handler, maxBody, maxStreams) {
  const __xar_m = acr_h2__transportReadExact(tr, "", 0n, 24n, 10000n);
  if (false) {
    acr_h2__transportClose(tr, 5000n);
    return sym("bad-preface");
  }
  if (false) {
    if ((!(al_equal(pref, acr_h2__acrH2Preface())))) {
      acr_h2__transportClose(tr, 5000n);
      return sym("bad-preface");
    } else {
      const initSettings = acr_h2__acrH2FrameSettings([cons(3n, maxStreams), cons(4n, 65535n), cons(5n, 16384n), cons(6n, acr_h2__acrH2MaxHeaderList())]);
      const okW = acr_h2__transportWriteAll(tr, initSettings, 10000n);
      if ((!al_truthy(okW))) {
        acr_h2__transportClose(tr, 5000n);
        return sym("write-err");
      } else {
        const coord = self();
        const writer = spawn(
          (() => {
            return acr_h2__h2WriterLoop(acr_h2__makeH2wstate(
              tr,
              acr_h2__acrH2HpackNew(4096n),
              65535n,
              65535n,
              16384n,
              new Map(),
              null,
              null,
              coord,
              null,
              outbufNew(),
              null
            ));
          }),
          null
        );
        const _lw = sup.link(writer);
        const reader = spawn(
          (() => {
            const __xar_msg = recv(); // recv-match
            if (false) {
              acr_h2__transportWatch(tr);
              return acr_h2__h2SrvReaderLoop(tr, rest, roff, 16384n, coord, n);
            }
            if (false) {
              return sym("stopped");
            }
            return null;
          }),
          null
        );
        const _lr = sup.link(reader);
        const _sr = send(reader, h2rdcredit(acr_h2__acrH2ReaderWindow()));
        return acr_h2__h2SrvCoordLoop(makeH2srvstate(
          writer,
          reader,
          acr_h2__acrH2HpackNew(4096n),
          new Map(),
          new Map(),
          0n,
          null,
          null,
          65535n,
          0n,
          0n,
          65535n,
          16384n,
          4096n,
          null,
          maxBody,
          maxStreams,
          0n,
          hp.fxMax(acr_h2__acrH2MaxConnBuffer(), maxBody),
          0n,
          0n,
          0n,
          new Map(),
          null,
          new Map(),
          0n,
          0n
        ), tr, handler);
      }
    }
  }
  return null;
}

/** Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2). */
/** @param {AcrH2__H2Transport} tr @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {string} */
function acr_h2__acrH2ServeTransport(tr, handler) {
  return acr_h2__acrH2ServeTransportOpts(tr, handler, acr_h2__acrH2DefaultMaxBody(), 128n);
}

/**
 * Server manager actor tracking accepted connections; on stop it drains the accepter before
 * closing the listener so no accepted descriptor is ever orphaned.
 */
// local
/** @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @param {bigint} lfd @param {bigint} maxBody @param {bigint} maxStreams @param {Pid<H2acceptmsg>} acc @param {ReadonlyMap<Pid<H2srvcoordmsg>, boolean>} conns @caps (!io !actors !e) @returns {string} */
function acr_h2__h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, conns) {
  const mself = self();
  const __xar_msg = recv(); // recv-match
  if (false) {
    const cpid = spawn(
      (() => {
        acr_h2__acrH2ServeTransportOpts(acr_h2__acrH2TcpTransport(cfd), handler, maxBody, maxStreams);
        send(mself, h2mgrconndone(self()));
        return sym("done");
      }),
      null
    );
    return acr_h2__h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, mapPut(conns, cpid, true));
  }
  if (false) {
    return acr_h2__h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, mapDel(conns, cpid));
  }
  if (false) {
    return acr_h2__h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, conns);
  }
  if (false) {
    send(acc, h2acceptstop());
    h2SrvMgrDrain();
    net.acrTcpClose(lfd);
    stopAllSrvConns(mapKeys(conns));
    send(replyTo, h2mgrstopped(mself));
    return sym("stopped");
  }
  return null;
}

/** Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams. */
/** @param {bigint} port @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @param {bigint} maxBody @param {bigint} maxStreams @caps (!io !actors !e) @returns {(AcrH2__H2Server | null)} */
function acr_h2__acrH2StartOpts(port, handler, maxBody, maxStreams) {
  const __xar_t18_tmp933 = net.acrTcpListenOpt(port);
  if ((__xar_t18_tmp933 === null)) {
    return null;
  } else {
    const lp = __xar_t18_tmp933;
    const lfd = head(lp);
    const bport = tail(lp);
    const mgr = spawn(
      (() => {
        const mself = self();
        const acc = spawn(
          (() => {
            return h2AcceptLoop(lfd, mself);
          }),
          null
        );
        return acr_h2__h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, new Map());
      }),
      null
    );
    return acr_h2__makeH2server(lfd, bport, mgr);
  }
}

/** Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds. */
/** @param {bigint} port @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(AcrH2__H2Server | null)} */
function acr_h2__acrH2Start(port, handler) {
  return acr_h2__acrH2StartOpts(port, handler, acr_h2__acrH2DefaultMaxBody(), 128n);
}

/** Alias for acr-h2-start matching acr_http/acr_ws naming conventions. */
/** @param {bigint} port @param {((a0: AcrH2__H2ReqMap) => AcrH2__H2RespMap)} handler @caps (!io !actors !e) @returns {(AcrH2__H2Server | null)} */
function acr_h2__acrH2Serve(port, handler) {
  return acr_h2__acrH2Start(port, handler);
}

/** Return the bound TCP port of a running H2Server. */
/** @param {AcrH2__H2Server} srv @returns {bigint} */
function acr_h2__acrH2Port(srv) {
  return acr_h2__h2serverPort(srv);
}

/**
 * Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
 * listener, and notifies active connections before confirming.
 */
/** @param {AcrH2__H2Server} srv @caps (!io !actors) @returns {boolean} */
function acr_h2__acrH2Stop(srv) {
  const me = self();
  const mgr = acr_h2__h2serverMgr(srv);
  send(mgr, h2mgrstop(me));
  const __xar_msg = recvTimeout(10000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if (false) {
      if (al_equal(from, mgr)) {
        return true;
      }
    }
    return null;
  }
}

/** Fail all pending client streams with res. */
// local
/** @param {ReadonlyMap<bigint, AcrH2__H2CliStream>} streams @param {readonly bigint[]} ks @param {Pid<AcrH2__H2ClientCmd>} cself @param {AcrH2__H2Result} res @caps !actors @returns {boolean} */
function acr_h2__failAllCliStreams(streams, ks, cself, res) {
  if ((ks === null)) {
    return true;
  } else {
    const sid = head(ks);
    const st = (streams.get(sid) ?? null);
    send(acr_h2__h2clistreamReplyTo(st), AcrH2__H2StreamDone(cself, sid, res));
    return acr_h2__failAllCliStreams(streams, tail(ks), cself, res);
  }
}

/** Fail all queued (never sent) client requests with res. */
// local
/** @param {readonly AcrH2__H2CliQueued[]} q @param {Pid<AcrH2__H2ClientCmd>} cself @param {AcrH2__H2Result} res @caps !actors @returns {boolean} */
function acr_h2__failCliQueue(q, cself, res) {
  if ((q === null)) {
    return true;
  } else {
    const item = head(q);
    send(
      acr_h2__h2cliqueuedReplyTo(item),
      AcrH2__H2StreamDone(cself, acr_h2__h2cliqueuedSid(item), res)
    );
    return acr_h2__failCliQueue(tail(q), cself, res);
  }
}

/** Fail every live PING waiter with a nil answer. */
// local
/** @param {ReadonlyMap<string, AcrH2__H2PingWait>} waiters @param {readonly string[]} ks @param {Pid<AcrH2__H2ClientCmd>} cself @caps !actors @returns {boolean} */
function acr_h2__failAllPingWaiters(waiters, ks, cself) {
  if ((ks === null)) {
    return true;
  } else {
    const w = (waiters.get(head(ks)) ?? null);
    {
      const __xar_t18_tmp933 = acr_h2__h2pingwaitReplyTo(w);
      if ((__xar_t18_tmp933 === null)) {
        null;
      } else {
        const rt = __xar_t18_tmp933;
        send(rt, AcrH2__H2PingAns(cself, acr_h2__h2pingwaitToken(w), null));
      }
    }
    return acr_h2__failAllPingWaiters(waiters, tail(ks), cself);
  }
}

/** Fail every stream, queued request, and PING waiter of a client connection. */
// local
/** @param {AcrH2__H2CliState} cs @param {AcrH2__H2Result} res @caps !actors @returns {boolean} */
function acr_h2__cliFailEverything(cs, res) {
  const cself = self();
  const streams = acr_h2__h2clistateStreams(cs);
  const pings = acr_h2__h2clistatePings(cs);
  acr_h2__failAllCliStreams(streams, mapKeys(streams), cself, res);
  acr_h2__failCliQueue(acr_h2__h2clistateQueue(cs), cself, res);
  return acr_h2__failAllPingWaiters(pings, mapKeys(pings), cself);
}

/**
 * Tell this connection's reader to exit, so a reader parked on credit never outlives its
 * coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
 */
// local
/** @param {AcrH2__H2CliState} cs @caps !actors @returns {boolean} */
function acr_h2__cliWakeReader(cs) {
  send(acr_h2__h2clistateReader(cs), h2rdstop());
  return true;
}

/** Send a connection error GOAWAY, fail everything, and end the coordinator (nil result). */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} code @param {string} detail @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliFatal(cs, code, detail) {
  send(acr_h2__h2clistateWriter(cs), h2wgoawayandclose(0n, code, detail, null));
  acr_h2__cliWakeReader(cs);
  acr_h2__cliFailEverything(cs, AcrH2__H2Err(detail));
  return null;
}

/**
 * Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
 * acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
 * answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
 */
// local
/** @param {AcrH2__H2CliState} cs @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliCtlReserve(cs) {
  const nrecv = al_wrap((acr_h2__h2clistateCtlRecv(cs) + 1n));
  if (((acr_h2__h2clistateCtlPending(cs) >= acr_h2__acrH2MaxPendingCtl()) ||
    (nrecv > acr_h2__acrH2MaxCtlFrames()))) {
    return acr_h2__cliFatal(cs, 11n, "control frame flood");
  } else {
    return acr_h2__h2clistateWithCtlRecv(
      acr_h2__h2clistateWithCtlPending(cs, al_wrap((acr_h2__h2clistateCtlPending(cs) + 1n))),
      nrecv
    );
  }
}

/** Queue one reserved control reply for the writer. */
// local
/** @param {AcrH2__H2CliState} cs @param {string} wire @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliCtlEmit(cs, wire) {
  send(acr_h2__h2clistateWriter(cs), h2wsendctl(wire));
  return cs;
}

/** Reserve credit for one control reply and queue it. */
// local
/** @param {AcrH2__H2CliState} cs @param {string} wire @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliSendCtl(cs, wire) {
  const __xar_t18_tmp933 = acr_h2__cliCtlReserve(cs);
  if ((__xar_t18_tmp933 === null)) {
    return null;
  } else {
    const res = __xar_t18_tmp933;
    return acr_h2__cliCtlEmit(res, wire);
  }
}

/** Count one consumed frame and refill the reader's credit window in batches. */
// local
/** @param {AcrH2__H2CliState} cs @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliGrantCredit(cs) {
  const n = al_wrap((acr_h2__h2clistateRdConsumed(cs) + 1n));
  if ((n < readerRefill())) {
    return acr_h2__h2clistateWithRdConsumed(cs, n);
  } else {
    send(acr_h2__h2clistateReader(cs), h2rdcredit(n));
    return acr_h2__h2clistateWithRdConsumed(cs, 0n);
  }
}

/** Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams. */
// local
/** @param {AcrH2__H2CliState} cs @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliDispatch(cs) {
  const q = acr_h2__h2clistateQueue(cs);
  const streams = acr_h2__h2clistateStreams(cs);
  if (((q === null) ||
    al_truthy(acr_h2__h2clistateGoawayRecvd(cs)) ||
    (al_len(streams) >= acr_h2__h2clistatePeerMaxStreams(cs)))) {
    return cs;
  } else {
    const item = head(q);
    const sid = acr_h2__h2cliqueuedSid(item);
    const st = acr_h2__makeH2clistream(
      acr_h2__h2cliqueuedReplyTo(item),
      acr_h2__h2cliqueuedMethod(item),
      0n,
      new Map(),
      null,
      0n,
      -1n,
      65535n,
      0n,
      null,
      0n
    );
    send(
      acr_h2__h2clistateWriter(cs),
      h2wsendreq(
        sid,
        acr_h2__h2cliqueuedMethod(item),
        acr_h2__h2cliqueuedPath(item),
        acr_h2__h2clistateScheme(cs),
        acr_h2__h2clistateAuthority(cs),
        acr_h2__h2cliqueuedHeaders(item),
        acr_h2__h2cliqueuedBody(item)
      )
    );
    return acr_h2__cliDispatch(acr_h2__h2clistateWithLastSent(
      acr_h2__h2clistateWithStreams(acr_h2__h2clistateWithQueue(cs, tail(q)), mapPut(streams, sid, st)),
      sid
    ));
  }
}

/** Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot. */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {AcrH2__H2Result} res @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliStreamDone(cs, sid, res) {
  const st = (acr_h2__h2clistateStreams(cs).get(sid) ?? null);
  send(acr_h2__h2clistateWriter(cs), h2wcancelstream(sid));
  send(acr_h2__h2clistreamReplyTo(st), AcrH2__H2StreamDone(self(), sid, res));
  return acr_h2__cliDispatch(acr_h2__h2clistateWithStreams(cs, mapDel(acr_h2__h2clistateStreams(cs), sid)));
}

/** Reset stream sid with err-code and fail its caller with an H2Err detail. */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {bigint} errCode @param {string} detail @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliStreamError(cs, sid, errCode, detail) {
  send(acr_h2__h2clistateWriter(cs), h2wcancelandreset(sid, errCode));
  return acr_h2__cliStreamDone(cs, sid, AcrH2__H2Err(detail));
}

/** Return t when sid is a stream this client never sent (or an even server-initiated ID). */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @returns {boolean} */
function acr_h2__cliIdleP(cs, sid) {
  return (al_bool(((sid & 1n) === 0n)) || al_bool((sid > acr_h2__h2clistateLastSent(cs))));
}

/** HEAD, 204 and 304 cannot carry content, regardless of their advertised length. */
// local
/** @param {AcrH2__H2CliStream} st @returns {boolean} */
function acr_h2__cliBodylessP(st) {
  return (
    al_equal(acr_h2__h2clistreamMethod(st), "HEAD") ||
    (
      al_bool((acr_h2__h2clistreamStatus(st) === 204n)) ||
      al_bool((acr_h2__h2clistreamStatus(st) === 304n))
    )
  );
}

/** Only responses that can carry content must match a declared length. */
// local
/** @param {AcrH2__H2CliStream} st @returns {boolean} */
function acr_h2__cliClenEnforced(st) {
  return (
    al_bool((!al_truthy(acr_h2__cliBodylessP(st)))) &&
    al_bool((acr_h2__h2clistreamClen(st) >= 0n))
  );
}

/**
 * Finish stream sid with H2Ok after verifying the received body against content-length.
 * Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
 */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {AcrH2__H2CliStream} st @param {ReadonlyMap<string, string>} trailers @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliComplete(cs, sid, st, trailers) {
  if ((al_truthy(acr_h2__cliClenEnforced(st)) &&
    (!(acr_h2__h2clistreamClen(st) === acr_h2__h2clistreamRecvBytes(st))))) {
    return acr_h2__cliStreamError(cs, sid, 1n, "content-length mismatch");
  } else {
    send(acr_h2__h2clistateWriter(cs), h2wresetifopen(sid, 8n));
    return acr_h2__cliStreamDone(cs, sid, AcrH2__H2Ok(
      acr_h2__h2clistreamStatus(st),
      acr_h2__h2clistreamHeaders(st),
      bytesConcat(reverse(acr_h2__h2clistreamBodyChunks(st))),
      sid,
      trailers
    ));
  }
}

/** Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it. */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {AcrH2__H2CliStream} st @param {readonly [string, string][]} pairs @param {boolean} es @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliOnResponseHeaders(cs, sid, st, pairs, es) {
  const ph = parseHeaderBlock(pairs, 1n);
  const status = h2parsedheadersStatus(ph);
  if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
    return acr_h2__cliStreamError(cs, sid, 1n, ("malformed response headers: " + h2parsedheadersErr(ph)));
  } else if ((status < 200n)) {
    if ((al_truthy(es) || (status === 101n))) {
      return acr_h2__cliStreamError(cs, sid, 1n, "invalid interim response");
    } else if ((acr_h2__h2clistreamInterim(st) >= 8n)) {
      return acr_h2__cliStreamError(cs, sid, 11n, "too many interim responses");
    } else {
      return acr_h2__h2clistateWithStreams(
        cs,
        mapPut(acr_h2__h2clistateStreams(cs), sid, acr_h2__h2clistreamWithInterim(st, al_wrap((acr_h2__h2clistreamInterim(st) + 1n))))
      );
    }
  } else {
    const st1 = acr_h2__makeH2clistream(
      acr_h2__h2clistreamReplyTo(st),
      acr_h2__h2clistreamMethod(st),
      status,
      h2parsedheadersHeaders(ph),
      acr_h2__h2clistreamBodyChunks(st),
      acr_h2__h2clistreamRecvBytes(st),
      h2parsedheadersClen(ph),
      acr_h2__h2clistreamRecvWin(st),
      acr_h2__h2clistreamRecvConsumed(st),
      true,
      acr_h2__h2clistreamInterim(st)
    );
    if (al_truthy(es)) {
      return acr_h2__cliComplete(cs, sid, st1, new Map());
    } else {
      return acr_h2__h2clistateWithStreams(cs, mapPut(acr_h2__h2clistateStreams(cs), sid, st1));
    }
  }
}

/** Handle trailing HEADERS: they must end the stream and hold no pseudo-headers. */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {AcrH2__H2CliStream} st @param {readonly [string, string][]} pairs @param {boolean} es @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliOnTrailers(cs, sid, st, pairs, es) {
  const ph = parseHeaderBlock(pairs, 2n);
  if ((!al_truthy(es))) {
    return acr_h2__cliStreamError(cs, sid, 1n, "trailers without END_STREAM");
  } else if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
    return acr_h2__cliStreamError(cs, sid, 1n, ("malformed trailers: " + h2parsedheadersErr(ph)));
  } else {
    return acr_h2__cliComplete(cs, sid, st, h2parsedheadersHeaders(ph));
  }
}

/** Decode a complete client header block (HPACK state stays in sync for closed streams too). */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {string} hblock @param {boolean} es @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliFinishHeaders(cs, sid, hblock, es) {
  const __xar_m = hp.hpackDecodeBlock(acr_h2__h2clistateHpack(cs), hblock);
  if (false) {
    return acr_h2__cliFatal(cs, 9n, detail);
  }
  if (false) {
    const cs1 = acr_h2__h2clistateWithHpack(cs, hpack1);
    if ((!acr_h2__h2clistateStreams(cs1).has(sid))) {
      return cs1;
    } else {
      const st = (acr_h2__h2clistateStreams(cs1).get(sid) ?? null);
      if (al_truthy(acr_h2__h2clistreamHeadersDone(st))) {
        return acr_h2__cliOnTrailers(cs1, sid, st, pairs, es);
      } else {
        return acr_h2__cliOnResponseHeaders(cs1, sid, st, pairs, es);
      }
    }
  }
  return null;
}

/** Clear any pending CONTINUATION accumulation. */
// local
/** @param {AcrH2__H2CliState} cs @returns {AcrH2__H2CliState} */
function acr_h2__cliClearCont(cs) {
  return acr_h2__h2clistateWithContEs(
    acr_h2__h2clistateWithContChunks(acr_h2__h2clistateWithContSid(cs, 0n), null),
    null
  );
}

/** Handle a CONTINUATION frame while a header block is open on cont-sid. */
// local
/** @param {AcrH2__H2CliState} cs @param {AcrH2__H2Frame} frame @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliOnContinuation(cs, frame) {
  const contSid = acr_h2__h2clistateContSid(cs);
  if (((!(acr_h2__h2frameFtype(frame) === 9n)) || (!(acr_h2__h2frameStreamId(frame) === contSid)))) {
    return acr_h2__cliFatal(cs, 1n, "expected CONTINUATION frame");
  } else {
    const chunks1 = cons(acr_h2__h2framePayload(frame), acr_h2__h2clistateContChunks(cs));
    const eh = al_bool((!((acr_h2__h2frameFlags(frame) & 4n) === 0n)));
    if (al_truthy(headerBlockTooBig(chunks1))) {
      return acr_h2__cliFatal(cs, 11n, "header block too large");
    } else if ((!al_truthy(eh))) {
      return acr_h2__h2clistateWithContChunks(cs, chunks1);
    } else {
      return acr_h2__cliFinishHeaders(acr_h2__cliClearCont(cs), contSid, bytesConcat(reverse(chunks1)), acr_h2__h2clistateContEs(cs));
    }
  }
}

/** Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM. */
// local
/** @param {AcrH2__H2CliState} cs @param {AcrH2__H2Frame} frame @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliOnData(cs, frame) {
  const sid = acr_h2__h2frameStreamId(frame);
  const flags = acr_h2__h2frameFlags(frame);
  const payload = acr_h2__h2framePayload(frame);
  const flen = al_len(payload);
  const writer = acr_h2__h2clistateWriter(cs);
  const connWin = acr_h2__h2clistateConnWin(cs);
  if ((flen > connWin)) {
    return acr_h2__cliFatal(cs, 3n, "connection receive window exceeded");
  } else {
    const cwin1 = al_wrap((connWin - flen));
    const ccons1 = al_wrap((acr_h2__h2clistateConnConsumed(cs) + flen));
    const updC = al_bool((ccons1 >= 16384n));
    const cs1 = acr_h2__h2clistateWithConnConsumed(
      acr_h2__h2clistateWithConnWin(cs, (al_truthy(updC) ? al_wrap((cwin1 + ccons1)) : cwin1)),
      (al_truthy(updC) ? 0n : ccons1)
    );
    if (al_truthy(updC)) {
      send(writer, h2wsendraw(acr_h2__acrH2FrameWindowUpdate(0n, ccons1)));
    }
    if (al_truthy(acr_h2__cliIdleP(cs1, sid))) {
      return acr_h2__cliFatal(cs1, 1n, "DATA on idle stream");
    } else if ((!acr_h2__h2clistateStreams(cs1).has(sid))) {
      return cs1;
    } else {
      const st = (acr_h2__h2clistateStreams(cs1).get(sid) ?? null);
      const data = hp.stripDataPadding(flags, payload);
      const nbytes = al_wrap((acr_h2__h2clistreamRecvBytes(st) + al_len(data)));
      const es = al_bool((!((flags & 1n) === 0n)));
      const chunks1 = (
        (al_len(data) === 0n)
          ? acr_h2__h2clistreamBodyChunks(st)
          : cons(data, acr_h2__h2clistreamBodyChunks(st))
      );
      const swin1 = al_wrap((acr_h2__h2clistreamRecvWin(st) - flen));
      const scons1 = al_wrap((acr_h2__h2clistreamRecvConsumed(st) + flen));
      const updS = (al_bool((!al_truthy(es))) && al_bool((scons1 >= 16384n)));
      const st1 = acr_h2__makeH2clistream(
        acr_h2__h2clistreamReplyTo(st),
        acr_h2__h2clistreamMethod(st),
        acr_h2__h2clistreamStatus(st),
        acr_h2__h2clistreamHeaders(st),
        chunks1,
        nbytes,
        acr_h2__h2clistreamClen(st),
        (al_truthy(updS) ? al_wrap((swin1 + scons1)) : swin1),
        (al_truthy(updS) ? 0n : scons1),
        true,
        acr_h2__h2clistreamInterim(st)
      );
      if ((!al_truthy(acr_h2__h2clistreamHeadersDone(st)))) {
        return acr_h2__cliStreamError(cs1, sid, 1n, "DATA before response HEADERS");
      } else if ((flen > acr_h2__h2clistreamRecvWin(st))) {
        return acr_h2__cliStreamError(cs1, sid, 3n, "stream flow control error");
      } else if (((al_len(data) > 0n) && al_truthy(acr_h2__cliBodylessP(st)))) {
        return acr_h2__cliStreamError(cs1, sid, 1n, "DATA on bodyless response");
      } else if ((nbytes > acr_h2__h2clistateMaxBody(cs1))) {
        return acr_h2__cliStreamError(cs1, sid, 8n, "response body exceeds max-body");
      } else if ((al_truthy(acr_h2__cliClenEnforced(st)) && (nbytes > acr_h2__h2clistreamClen(st)))) {
        return acr_h2__cliStreamError(cs1, sid, 1n, "content-length mismatch");
      } else if (al_truthy(es)) {
        return acr_h2__cliComplete(cs1, sid, st1, new Map());
      } else {
        if (al_truthy(updS)) {
          send(writer, h2wsendraw(acr_h2__acrH2FrameWindowUpdate(sid, scons1)));
        }
        return acr_h2__h2clistateWithStreams(cs1, mapPut(acr_h2__h2clistateStreams(cs1), sid, st1));
      }
    }
  }
}

/** Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS. */
// local
/** @param {AcrH2__H2CliState} cs @param {string} payload @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliOnSettings(cs, payload) {
  const ht0 = acr_h2__h2clistatePeerHdrTbl(cs);
  const iw0 = acr_h2__h2clistatePeerInitWin(cs);
  const sv = hp.parseSettingsForRole(
    payload,
    0n,
    al_len(payload),
    hp.makeH2settingsvals(
      true,
      0n,
      ht0,
      iw0,
      acr_h2__h2clistatePeerMaxFrame(cs),
      acr_h2__h2clistatePeerMaxStreams(cs),
      ht0,
      iw0
    ),
    true
  );
  if ((!al_truthy(hp.h2settingsvalsOk(sv)))) {
    return acr_h2__cliFatal(cs, hp.h2settingsvalsErrCode(sv), "invalid peer SETTINGS");
  } else {
    const __xar_t18_tmp933 = acr_h2__cliCtlReserve(cs);
    if ((__xar_t18_tmp933 === null)) {
      return null;
    } else {
      const acked = __xar_t18_tmp933;
      const writer = acr_h2__h2clistateWriter(acked);
      send(
        writer,
        h2wpeersettings(
          hp.h2settingsvalsMaxFrame(sv),
          hp.h2settingsvalsInitWin(sv),
          hp.h2settingsvalsHdrTbl(sv),
          hp.h2settingsvalsMinHdrTbl(sv),
          hp.h2settingsvalsPeakInitWin(sv)
        )
      );
      acr_h2__cliCtlEmit(acked, acr_h2__acrH2FrameSettingsAck());
      return acr_h2__cliDispatch(acr_h2__h2clistateWithGotSettings(
        acr_h2__h2clistateWithPeerMaxStreams(
          acr_h2__h2clistateWithPeerHdrTbl(
            acr_h2__h2clistateWithPeerInitWin(
              acr_h2__h2clistateWithPeerMaxFrame(acked, hp.h2settingsvalsMaxFrame(sv)),
              hp.h2settingsvalsInitWin(sv)
            ),
            hp.h2settingsvalsHdrTbl(sv)
          ),
          hp.h2settingsvalsMaxStreams(sv)
        ),
        true
      ));
    }
  }
}

/** Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer. */
// local
/** @param {AcrH2__H2CliState} cs @param {readonly bigint[]} ks @param {bigint} lastSid @param {AcrH2__H2Result} res @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__failStreamsAfterGoaway(cs, ks, lastSid, res) {
  if ((ks === null)) {
    return cs;
  } else {
    const sid = head(ks);
    if ((sid > lastSid)) {
      const st = (acr_h2__h2clistateStreams(cs).get(sid) ?? null);
      send(acr_h2__h2clistateWriter(cs), h2wcancelstream(sid));
      send(acr_h2__h2clistreamReplyTo(st), AcrH2__H2StreamDone(self(), sid, res));
      return acr_h2__failStreamsAfterGoaway(acr_h2__h2clistateWithStreams(cs, mapDel(acr_h2__h2clistateStreams(cs), sid)), tail(ks), lastSid, res);
    } else {
      return acr_h2__failStreamsAfterGoaway(cs, tail(ks), lastSid, res);
    }
  }
}

/** Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open. */
// local
/** @param {AcrH2__H2CliState} cs @param {string} payload @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliOnGoaway(cs, payload) {
  const lsid = hp.readU31Be(payload, 0n);
  const ecode = hp.readU32Be(payload, 4n);
  const dbg = ((al_len(payload) > 8n) ? al_sub(payload, 8n, al_len(payload)) : "");
  const res = AcrH2__H2GoAwayErr(lsid, ecode, dbg);
  const cs1 = acr_h2__failStreamsAfterGoaway(cs, mapKeys(acr_h2__h2clistateStreams(cs)), lsid, res);
  acr_h2__failCliQueue(acr_h2__h2clistateQueue(cs1), self(), res);
  return acr_h2__h2clistateWithGoawayRecvd(acr_h2__h2clistateWithQueue(cs1, null), true);
}

/**
 * Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
 * a PING ACK.
 */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} flags @param {string} payload @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliOnPing(cs, flags, payload) {
  const pings = acr_h2__h2clistatePings(cs);
  if (((flags & 1n) === 0n)) {
    return acr_h2__cliSendCtl(cs, acr_h2__acrH2FramePing(payload, true));
  } else if ((!pings.has(payload))) {
    return cs;
  } else {
    const w = (pings.get(payload) ?? null);
    {
      const __xar_t18_tmp933 = acr_h2__h2pingwaitReplyTo(w);
      if ((__xar_t18_tmp933 === null)) {
        null;
      } else {
        const rt = __xar_t18_tmp933;
        send(rt, AcrH2__H2PingAns(self(), acr_h2__h2pingwaitToken(w), payload));
      }
    }
    return acr_h2__h2clistateWithPings(cs, mapDel(pings, payload));
  }
}

/** Dispatch one validated incoming frame on a client connection; nil ends the connection. */
// local
/** @param {AcrH2__H2CliState} cs @param {AcrH2__H2Frame} frame @caps !actors @returns {(AcrH2__H2CliState | null)} */
function acr_h2__cliOnFrame(cs, frame) {
  const ftype = acr_h2__h2frameFtype(frame);
  const flags = acr_h2__h2frameFlags(frame);
  const sid = acr_h2__h2frameStreamId(frame);
  const payload = acr_h2__h2framePayload(frame);
  const writer = acr_h2__h2clistateWriter(cs);
  if ((acr_h2__h2clistateContSid(cs) > 0n)) {
    return acr_h2__cliOnContinuation(cs, frame);
  } else if (((!al_truthy(acr_h2__h2clistateGotSettings(cs))) &&
    (!((ftype === 4n) && ((flags & 1n) === 0n))))) {
    return acr_h2__cliFatal(cs, 1n, "first server frame must be SETTINGS");
  } else if ((ftype === 9n)) {
    return acr_h2__cliFatal(cs, 1n, "unexpected CONTINUATION frame");
  } else if ((ftype === 4n)) {
    if ((!((flags & 1n) === 0n))) {
      return cs;
    } else {
      return acr_h2__cliOnSettings(cs, payload);
    }
  } else if ((ftype === 6n)) {
    return acr_h2__cliOnPing(cs, flags, payload);
  } else if ((ftype === 8n)) {
    if (((!(sid === 0n)) && al_truthy(acr_h2__cliIdleP(cs, sid)))) {
      return acr_h2__cliFatal(cs, 1n, "WINDOW_UPDATE on idle stream");
    } else {
      send(writer, h2wwindowupdate(sid, hp.readU31Be(payload, 0n)));
      return cs;
    }
  } else if ((ftype === 3n)) {
    if (al_truthy(acr_h2__cliIdleP(cs, sid))) {
      return acr_h2__cliFatal(cs, 1n, "RST_STREAM on idle stream");
    } else if (acr_h2__h2clistateStreams(cs).has(sid)) {
      send(writer, h2wcancelstream(sid));
      return acr_h2__cliStreamDone(cs, sid, AcrH2__H2StreamReset(sid, hp.readU32Be(payload, 0n)));
    } else {
      return cs;
    }
  } else if ((ftype === 7n)) {
    return acr_h2__cliOnGoaway(cs, payload);
  } else if ((ftype === 5n)) {
    return acr_h2__cliFatal(cs, 1n, "PUSH_PROMISE received with ENABLE_PUSH=0");
  } else if ((ftype === 1n)) {
    if (al_truthy(acr_h2__cliIdleP(cs, sid))) {
      return acr_h2__cliFatal(cs, 1n, "HEADERS on idle stream");
    } else {
      const frag = hp.stripHeadersEnvelope(flags, payload);
      const es = al_bool((!((flags & 1n) === 0n)));
      const eh = al_bool((!((flags & 4n) === 0n)));
      if ((!al_truthy(eh))) {
        return acr_h2__h2clistateWithContEs(
          acr_h2__h2clistateWithContChunks(acr_h2__h2clistateWithContSid(cs, sid), [frag]),
          es
        );
      } else {
        return acr_h2__cliFinishHeaders(cs, sid, frag, es);
      }
    }
  } else if ((ftype === 0n)) {
    return acr_h2__cliOnData(cs, frame);
  } else {
    return cs;
  }
}

/** Queue a new request with the next stream ID (sent as soon as a concurrency slot is free). */
// local
/** @param {AcrH2__H2CliState} cs @param {Pid<AcrH2__H2ClientReply>} replyTo @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliOnReq(cs, replyTo, method, path, headers, body) {
  const sid = acr_h2__h2clistateNextSid(cs);
  const cself = self();
  if ((al_truthy(acr_h2__h2clistateGoawayRecvd(cs)) ||
    (sid > 2147483647n) ||
    (al_len(acr_h2__h2clistateQueue(cs)) >= 4096n))) {
    send(replyTo, AcrH2__H2StreamStarted(cself, -1n));
    return cs;
  } else {
    send(replyTo, AcrH2__H2StreamStarted(cself, sid));
    return acr_h2__cliDispatch(acr_h2__h2clistateWithNextSid(
      acr_h2__h2clistateWithQueue(
        cs,
        append(
          acr_h2__h2clistateQueue(cs),
          [acr_h2__makeH2cliqueued(sid, replyTo, method, path, headers, body)]
        )
      ),
      al_wrap((sid + 2n))
    ));
  }
}

/** Return t when q holds a queued request for sid. */
// local
/** @param {readonly AcrH2__H2CliQueued[]} q @param {bigint} sid @returns {boolean} */
function acr_h2__cliQueueHas(q, sid) {
  if ((q === null)) {
    return null;
  } else if ((acr_h2__h2cliqueuedSid(head(q)) === sid)) {
    return true;
  } else {
    return acr_h2__cliQueueHas(tail(q), sid);
  }
}

/** Remove the queued request for sid from q. */
// local
/** @param {readonly AcrH2__H2CliQueued[]} q @param {bigint} sid @param {readonly AcrH2__H2CliQueued[]} acc @returns {readonly AcrH2__H2CliQueued[]} */
function acr_h2__cliQueueRemove(q, sid, acc) {
  if ((q === null)) {
    return reverse(acc);
  } else if ((acr_h2__h2cliqueuedSid(head(q)) === sid)) {
    return acr_h2__cliQueueRemove(tail(q), sid, acc);
  } else {
    return acr_h2__cliQueueRemove(tail(q), sid, cons(head(q), acc));
  }
}

/** Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request. */
// local
/** @param {AcrH2__H2CliState} cs @param {bigint} sid @param {bigint} errCode @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliCancelStream(cs, sid, errCode) {
  if (acr_h2__h2clistateStreams(cs).has(sid)) {
    send(acr_h2__h2clistateWriter(cs), h2wcancelandreset(sid, errCode));
    return acr_h2__cliDispatch(acr_h2__h2clistateWithStreams(cs, mapDel(acr_h2__h2clistateStreams(cs), sid)));
  } else {
    return acr_h2__h2clistateWithQueue(cs, acr_h2__cliQueueRemove(acr_h2__h2clistateQueue(cs), sid, null));
  }
}

/** Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none. */
// local
/** @param {ReadonlyMap<string, AcrH2__H2PingWait>} pings @param {readonly string[]} ks @param {(string | null)} bestK @param {bigint} bestTok @returns {(string | null)} */
function acr_h2__cliOldestStalePing(pings, ks, bestK, bestTok) {
  if ((ks === null)) {
    return bestK;
  } else {
    const k = head(ks);
    const w = (pings.get(k) ?? null);
    const tok = acr_h2__h2pingwaitToken(w);
    if (((acr_h2__h2pingwaitReplyTo(w) === null) && ((bestK === null) || (tok < bestTok)))) {
      return acr_h2__cliOldestStalePing(pings, tail(ks), k, tok);
    } else {
      return acr_h2__cliOldestStalePing(pings, tail(ks), bestK, bestTok);
    }
  }
}

/**
 * Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
 * prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
 * fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
 */
// local
/** @param {AcrH2__H2CliState} cs @param {Pid<AcrH2__H2ClientReply>} replyTo @param {string} opaque8 @caps !actors @returns {AcrH2__H2CliState} */
function acr_h2__cliOnPingReq(cs, replyTo, opaque8) {
  const pings0 = acr_h2__h2clistatePings(cs);
  const cself = self();
  const tok = acr_h2__h2clistatePingSeq(cs);
  const evict = (
    ((!pings0.has(opaque8)) && (al_len(pings0) >= 64n))
      ? acr_h2__cliOldestStalePing(pings0, mapKeys(pings0), null, 0n)
      : null
  );
  const pings = ((evict === null) ? pings0 : mapDel(pings0, evict));
  if ((pings.has(opaque8) || (al_len(pings) >= 64n))) {
    send(replyTo, AcrH2__H2PingStarted(cself, -1n));
    return cs;
  } else {
    send(acr_h2__h2clistateWriter(cs), h2wsendraw(acr_h2__acrH2FramePing(opaque8, null)));
    send(replyTo, AcrH2__H2PingStarted(cself, tok));
    return acr_h2__h2clistateWithPingSeq(
      acr_h2__h2clistateWithPings(cs, mapPut(pings, opaque8, acr_h2__makeH2pingwait(tok, replyTo))),
      al_wrap((tok + 1n))
    );
  }
}

/** Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone. */
// local
/** @param {ReadonlyMap<string, AcrH2__H2PingWait>} pings @param {readonly string[]} ks @param {bigint} tok @returns {ReadonlyMap<string, AcrH2__H2PingWait>} */
function acr_h2__cliPingCancelLoop(pings, ks, tok) {
  if ((ks === null)) {
    return pings;
  } else {
    const w = (pings.get(head(ks)) ?? null);
    if ((acr_h2__h2pingwaitToken(w) === tok)) {
      return mapPut(pings, head(ks), acr_h2__makeH2pingwait(tok, null));
    } else {
      return acr_h2__cliPingCancelLoop(pings, tail(ks), tok);
    }
  }
}

/** Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY. */
// local
/** @param {AcrH2__H2CliState} cs @caps !actors @returns {string} */
function acr_h2__h2CliCoordLoop(cs) {
  const cself = self();
  const writer = acr_h2__h2clistateWriter(cs);
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliReq")) {
    const replyTo = __xar_msg.replyTo;
    const method = __xar_msg.method;
    const path = __xar_msg.path;
    const headers = __xar_msg.headers;
    const body = __xar_msg.body;
    return acr_h2__h2CliCoordLoop(acr_h2__cliOnReq(cs, replyTo, method, path, headers, body));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliPing")) {
    const replyTo = __xar_msg.replyTo;
    const opaque8 = __xar_msg.opaque8;
    return acr_h2__h2CliCoordLoop(acr_h2__cliOnPingReq(cs, replyTo, opaque8));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliPingCancel")) {
    const tok = __xar_msg.token;
    const pings = acr_h2__h2clistatePings(cs);
    return acr_h2__h2CliCoordLoop(acr_h2__h2clistateWithPings(cs, acr_h2__cliPingCancelLoop(pings, mapKeys(pings), tok)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliReset")) {
    const replyTo = __xar_msg.replyTo;
    const sid = __xar_msg.sid;
    const errCode = __xar_msg.errCode;
    const known = (
      acr_h2__h2clistateStreams(cs).has(sid)
        ? true
        : acr_h2__cliQueueHas(acr_h2__h2clistateQueue(cs), sid)
    );
    send(replyTo, AcrH2__H2ResetAns(cself, known));
    return acr_h2__h2CliCoordLoop(acr_h2__cliCancelStream(cs, sid, errCode));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliCancel")) {
    const sid = __xar_msg.sid;
    return acr_h2__h2CliCoordLoop(acr_h2__cliCancelStream(cs, sid, 8n));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliWriterEv")) {
    const sid = __xar_msg.sid;
    const kind = __xar_msg.kind;
    if (((kind === 1n) && acr_h2__h2clistateStreams(cs).has(sid))) {
      return acr_h2__h2CliCoordLoop(acr_h2__cliStreamDone(cs, sid, AcrH2__H2StreamReset(sid, 3n)));
    } else {
      return acr_h2__h2CliCoordLoop(cs);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliCtlAck")) {
    return acr_h2__h2CliCoordLoop(acr_h2__h2clistateWithCtlPending(cs, hp.fxMax(0n, al_wrap((acr_h2__h2clistateCtlPending(cs) - 1n)))));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliClose")) {
    const replyTo = __xar_msg.replyTo;
    monitor(writer);
    send(writer, h2wgoawayandclose(0n, 0n, "client close", null));
    const closedOk = (() => {
      const __xar_msg_2 = recvTimeout(2000n); // recv-match
      if (__xar_msg_2 === null) {
        return null;
      } else {
        const __xar_m = __xar_msg_2[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, writer)) {
            return true;
          }
        }
        return null;
      }
    })();
    acr_h2__cliWakeReader(cs);
    acr_h2__cliFailEverything(cs, AcrH2__H2Err("client closed"));
    send(replyTo, AcrH2__H2CloseAns(cself, closedOk));
    return sym("closed");
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliInEof")) {
    send(writer, h2wstop(null));
    acr_h2__cliWakeReader(cs);
    acr_h2__cliFailEverything(cs, AcrH2__H2Err("connection closed"));
    return sym("eof");
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliInErr")) {
    const code = __xar_msg.code;
    const detail = __xar_msg.detail;
    send(writer, h2wgoawayandclose(0n, code, detail, null));
    acr_h2__cliWakeReader(cs);
    acr_h2__cliFailEverything(cs, AcrH2__H2Err(detail));
    return sym("proto-err");
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH2__H2CliInFrame")) {
    const frame = __xar_msg.frame;
    const __xar_t18_tmp933 = acr_h2__cliOnFrame(cs, frame);
    if ((__xar_t18_tmp933 === null)) {
      return sym("closed");
    } else {
      const r = __xar_t18_tmp933;
      return acr_h2__h2CliCoordLoop(acr_h2__cliGrantCredit(r));
    }
  }
  return null;
}

/**
 * Establish an HTTP/2 client connection over a transport with an explicit response body bound;
 * the coordinator owns its writer (to receive stream lifecycle events) and reader.
 */
/** @param {AcrH2__H2Transport} tr @param {string} authority @param {string} scheme @param {bigint} maxBody @caps (!io !actors) @returns {(AcrH2__H2Client | null)} */
function acr_h2__acrH2ConnectTransportOpts(tr, authority, scheme, maxBody) {
  const initWire = (acr_h2__acrH2Preface() + acr_h2__acrH2FrameSettings([cons(2n, 0n), cons(4n, 65535n), cons(5n, 16384n), cons(6n, acr_h2__acrH2MaxHeaderList())]));
  const ok = acr_h2__transportWriteAll(tr, initWire, 10000n);
  if ((!al_truthy(ok))) {
    acr_h2__transportClose(tr, 5000n);
    return null;
  } else {
    const coord = spawn(
      (() => {
        const cself = self();
        const writer = spawn(
          (() => {
            return acr_h2__h2WriterLoop(acr_h2__makeH2wstate(
              tr,
              acr_h2__acrH2HpackNew(4096n),
              65535n,
              65535n,
              16384n,
              new Map(),
              null,
              null,
              null,
              cself,
              outbufNew(),
              null
            ));
          }),
          null
        );
        const reader = spawn(
          (() => {
            acr_h2__transportWatch(tr);
            return acr_h2__h2CliReaderLoop(tr, "", 0n, 16384n, cself, acr_h2__acrH2ReaderWindow());
          }),
          null
        );
        return acr_h2__h2CliCoordLoop(acr_h2__makeH2clistate(
          writer,
          reader,
          authority,
          scheme,
          1n,
          0n,
          acr_h2__acrH2HpackNew(4096n),
          new Map(),
          null,
          new Map(),
          0n,
          0n,
          null,
          null,
          65535n,
          0n,
          65535n,
          16384n,
          4096n,
          2147483647n,
          null,
          null,
          maxBody,
          0n,
          0n,
          0n
        ));
      }),
      null
    );
    return acr_h2__makeH2client(coord, authority, scheme);
  }
}

/** Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2). */
/** @param {AcrH2__H2Transport} tr @param {string} authority @param {string} scheme @caps (!io !actors) @returns {(AcrH2__H2Client | null)} */
function acr_h2__acrH2ConnectTransport(tr, authority, scheme) {
  return acr_h2__acrH2ConnectTransportOpts(tr, authority, scheme, acr_h2__acrH2DefaultMaxBody());
}

/** Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound. */
/** @param {string} host @param {bigint} port @param {bigint} maxBody @caps (!io !actors) @returns {(AcrH2__H2Client | null)} */
function acr_h2__acrH2ConnectOpts(host, port, maxBody) {
  const __xar_t18_tmp933 = net.acrTcpConnectOpt(host, port, 10000n);
  if ((__xar_t18_tmp933 === null)) {
    return null;
  } else {
    const fd = __xar_t18_tmp933;
    return acr_h2__acrH2ConnectTransportOpts(acr_h2__acrH2TcpTransport(fd), (host + ":" + al_str(port)), "http", maxBody);
  }
}

/** Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP. */
/** @param {string} host @param {bigint} port @caps (!io !actors) @returns {(AcrH2__H2Client | null)} */
function acr_h2__acrH2Connect(host, port) {
  return acr_h2__acrH2ConnectOpts(host, port, acr_h2__acrH2DefaultMaxBody());
}

/** Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit). */
// macro
function acr_h2__defH2CoordAwait(name, extraParams, extraArgs, retTy, pat, guard, okExpr, deadExpr, tmoExpr) {
  return [sym("def-"), name, [[sym("coord"), [sym("pid"), sym("h2clientcmd")]], ...extraParams, [sym("slice"), sym("i64")], [sym("rem"), sym("i64")]], sym("->"), retTy, sym("!actors"), [sym("let*"), [[sym("w"), [sym("cond"), [[sym("fx<="), sym("rem"), 0n], 0n], [[sym("fx<"), sym("rem"), sym("slice")], sym("rem")], [true, sym("slice")]]], [sym("got"), [sym("recv-match"), [pat, sym(":when"), guard, [sym("cons"), true, okExpr]], [[sym(":after"), sym("w")], [sym("cons"), null, tmoExpr]]]]], [sym("cond"), [[sym("car"), sym("got")], [sym("cdr"), sym("got")]], [[sym("fx<="), [sym("fx-"), sym("rem"), sym("w")], 0n], tmoExpr], [[sym("__acr_rt_pid_alive"), sym("coord")], [name, sym("coord"), ...extraArgs, [sym("if"), [sym("fx<"), sym("slice"), 250n], [sym("fx*"), sym("slice"), 2n], 500n], [sym("fx-"), sym("rem"), sym("w")]]], [true, [sym("recv-match"), [pat, sym(":when"), guard, okExpr], [[sym(":after"), 0n], deadExpr]]]]]];
}

acr_h2__defH2CoordAwait(h2AwaitStarted, null, null, i64, AcrH2__H2StreamStarted(from, s), al_equal(from, coord), s, -1n, -1n);

acr_h2__defH2CoordAwait(h2AwaitDone, sid(i64)(), sid(), acr_h2__h2result, AcrH2__H2StreamDone(from, rsid, res), (al_equal(from, coord) && al_bool((rsid === sid))), res, AcrH2__H2Err("connection closed"), AcrH2__H2Err("request timeout"));

acr_h2__defH2CoordAwait(h2AwaitReset, null, null, bool, AcrH2__H2ResetAns(from, ok), al_equal(from, coord), ok, null, null);

acr_h2__defH2CoordAwait(h2AwaitPingTok, null, null, i64, AcrH2__H2PingStarted(from, tk), al_equal(from, coord), tk, -1n, -1n);

acr_h2__defH2CoordAwait(h2AwaitPingAns, tok(i64)(), tok(), P(str), AcrH2__H2PingAns(from, tk, ans), (al_equal(from, coord) && al_bool((tk === tok))), ans, null, null);

/** Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout). */
/** @param {AcrH2__H2Client} client @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @caps !actors @returns {AcrH2__H2StreamHandle} */
function acr_h2__acrH2RequestAsync(client, method, path, headers, body) {
  return acr_h2__acrH2RequestAsyncWithin(client, method, path, headers, body, 10000n);
}

/** acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead. */
/** @param {AcrH2__H2Client} client @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} admitMs @caps !actors @returns {AcrH2__H2StreamHandle} */
function acr_h2__acrH2RequestAsyncWithin(client, method, path, headers, body, admitMs) {
  const coord = acr_h2__h2clientCoord(client);
  if ((!al_truthy(acr_h2____acr_rt_pid_alive(coord)))) {
    return acr_h2__makeH2streamhandle(-1n, coord);
  } else {
    send(coord, AcrH2__H2CliReq(self(), method, path, headers, body));
    return acr_h2__makeH2streamhandle(h2AwaitStarted(coord, 25n, hp.fxMax(admitMs, 0n)), coord);
  }
}

/** Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies. */
/** @param {AcrH2__H2StreamHandle} handle @param {bigint} timeoutMs @caps !actors @returns {AcrH2__H2Result} */
function acr_h2__acrH2Await(handle, timeoutMs) {
  const sid = acr_h2__h2streamhandleStreamId(handle);
  const coord = acr_h2__h2streamhandleCoord(handle);
  if ((sid < 0n)) {
    return AcrH2__H2Err("stream failed to start");
  } else if ((!al_truthy(acr_h2____acr_rt_pid_alive(coord)))) {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return AcrH2__H2Err("connection closed");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2StreamDone")) {
        const from = __xar_m.from;
        const rsid = __xar_m.sid;
        const res = __xar_m.res;
        if ((al_equal(from, coord) && (rsid === sid))) {
          return res;
        }
      }
      return null;
    }
  } else {
    return h2AwaitDone(coord, sid, 25n, hp.fxMax(timeoutMs, 0n));
  }
}

/** Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued). */
/** @param {AcrH2__H2Client} client @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} timeoutMs @caps !actors @returns {AcrH2__H2Result} */
function acr_h2__acrH2RequestTimeout(client, method, path, headers, body, timeoutMs) {
  const h = acr_h2__acrH2RequestAsync(client, method, path, headers, body);
  const r = acr_h2__acrH2Await(h, timeoutMs);
  const __xar_m = r;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2Err")) {
    const d = __xar_m.detail;
    if ((al_equal(d, "request timeout") && (acr_h2__h2streamhandleStreamId(h) >= 0n))) {
      send(acr_h2__h2streamhandleCoord(h), AcrH2__H2CliCancel(acr_h2__h2streamhandleStreamId(h)));
    }
    return r;
  }
  return r;
}

/** Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result. */
/** @param {AcrH2__H2Client} client @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @caps !actors @returns {AcrH2__H2Result} */
function acr_h2__acrH2Request(client, method, path, headers, body) {
  return acr_h2__acrH2RequestTimeout(client, method, path, headers, body, 30000n);
}

/** Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead. */
/** @param {AcrH2__H2Client} client @param {bigint} streamId @param {bigint} errCode @caps !actors @returns {boolean} */
function acr_h2__acrH2ResetStream(client, streamId, errCode) {
  const coord = acr_h2__h2clientCoord(client);
  if ((!al_truthy(acr_h2____acr_rt_pid_alive(coord)))) {
    return null;
  } else {
    send(coord, AcrH2__H2CliReset(self(), streamId, errCode));
    return h2AwaitReset(coord, 25n, 5000n);
  }
}

/** Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer. */
/** @param {AcrH2__H2Client} client @param {bigint} streamId @caps !actors @returns {boolean} */
function acr_h2__acrH2CancelStream(client, streamId) {
  send(acr_h2__h2clientCoord(client), AcrH2__H2CliCancel(streamId));
  return true;
}

/** Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died. */
/** @param {AcrH2__H2Client} client @param {string} opaque8 @param {bigint} timeoutMs @caps !actors @returns {(string | null)} */
function acr_h2__acrH2Ping(client, opaque8, timeoutMs) {
  const coord = acr_h2__h2clientCoord(client);
  if (((!(al_len(opaque8) === 8n)) || (!al_truthy(acr_h2____acr_rt_pid_alive(coord))))) {
    return null;
  } else {
    send(coord, AcrH2__H2CliPing(self(), opaque8));
    const tok = h2AwaitPingTok(coord, 25n, 5000n);
    if ((tok < 0n)) {
      return null;
    } else {
      const ans = h2AwaitPingAns(coord, tok, 25n, hp.fxMax(timeoutMs, 0n));
      if ((ans === null)) {
        send(coord, AcrH2__H2CliPingCancel(tok));
        return null;
      } else {
        return ans;
      }
    }
  }
}

/** Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport. */
/** @param {AcrH2__H2Client} client @caps !actors @returns {boolean} */
function acr_h2__acrH2Close(client) {
  const me = self();
  const coord = acr_h2__h2clientCoord(client);
  if ((!al_truthy(acr_h2____acr_rt_pid_alive(coord)))) {
    return null;
  } else {
    monitor(coord);
    send(coord, AcrH2__H2CliClose(me));
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2__H2CloseAns")) {
        const from = __xar_m.from;
        const ok = __xar_m.ok;
        if (al_equal(from, coord)) {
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
          return ok;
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
  }
}

