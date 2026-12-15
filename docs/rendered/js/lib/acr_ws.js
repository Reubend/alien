// [Alien pure view (js) | 109 fns, 23 structs | 81 effectful]
// effects: spawn=9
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
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_ws

// export: wsconn, wsmessage, wsserver, wsopts, make-wsopts, wsopts-max-frame-bytes, wsopts-read-timeout-ms, wsopts-write-timeout-ms, wsopts-accept-poll-ms, wsmessage-kind, wsmessage-data, wsmessage-code, wsconn-path, wsconn-headers, wsconn-is-client, wsconn-max-frame-bytes, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, acr-ws-rand-bytes, acr-ws-default-opts, acr-ws-upgrade, acr-ws-serve-opts, acr-ws-serve, acr-ws-port, acr-ws-stop, acr-ws-connect-opts, acr-ws-connect, acr-ws-send-text, acr-ws-send-binary, acr-ws-send-fragment, acr-ws-ping, acr-ws-recv, acr-ws-recv-timeout, acr-ws-close, acr-wss-serve, acr-wss-serve-opts, acr-wss-connect-pinned, acr-wss-connect-ca

// import acr_net as net

// import acr_supervisor as sup

// import acr_tls as tls

// import acr_ws_wire as wire

// import http1_lex as h1x

/**
 * Configuration options for WebSocket servers, upgrades, and clients.
 * max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
 */
class AcrWs__WsOpts {
  constructor(maxFrameBytes, readTimeoutMs, writeTimeoutMs, acceptPollMs) {
    this.maxFrameBytes = maxFrameBytes;
    this.readTimeoutMs = readTimeoutMs;
    this.writeTimeoutMs = writeTimeoutMs;
    this.acceptPollMs = acceptPollMs;
    Object.freeze(this);
  }
}

/**
 * Full-duplex-safe actor-native WebSocket connection handle.
 * Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
 */
class AcrWs__WsConn {
  constructor(fd, isClient, maxFrameBytes, timeoutMs, writer, reader, path, headers) {
    this.fd = fd;
    this.isClient = isClient;
    this.maxFrameBytes = maxFrameBytes;
    this.timeoutMs = timeoutMs;
    this.writer = writer;
    this.reader = reader;
    this.path = path;
    this.headers = headers;
    Object.freeze(this);
  }
}

/**
 * Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
 * kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
 */
class AcrWs__WsMessage {
  constructor(kind, data, code) {
    this.kind = kind;
    this.data = data;
    this.code = code;
    Object.freeze(this);
  }
}

/** Running supervised WebSocket server handle. */
class AcrWs__WsServer {
  constructor(lfd, port, sup, reaper) {
    this.lfd = lfd;
    this.port = port;
    this.sup = sup;
    this.reaper = reaper;
    Object.freeze(this);
  }
}

/** Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors. */
/** @typedef {(AcrWs__WsWriterReply | AcrWs__WsReaderReply)} AcrWs__WsConnReply */

/** Messages sent to a connection's dedicated writer actor. */
/** @typedef {{ tag: "AcrWs__WsWriteFrame", replyTo: Pid<AcrWs__WsWriterReply>, opcode: bigint, fin: boolean, payload: string } | { tag: "AcrWs__WsWriteClose", replyTo: Pid<AcrWs__WsWriterReply>, code: bigint, reason: string, shutdownFd: boolean } | { tag: "AcrWs__WsWriterStop", replyTo: Pid<AcrWs__WsWriterReply> } | { tag: "AcrWs__WsWriteKeyUpdate" }} AcrWs__WsWriterCmd */
/** @param {Pid<AcrWs__WsWriterReply>} replyTo @param {bigint} opcode @param {boolean} fin @param {string} payload @returns {AcrWs__WsWriterCmd} */
function AcrWs__WsWriteFrame(replyTo, opcode, fin, payload) { return { tag: "AcrWs__WsWriteFrame", replyTo, opcode, fin, payload }; }
/** @param {Pid<AcrWs__WsWriterReply>} replyTo @param {bigint} code @param {string} reason @param {boolean} shutdownFd @returns {AcrWs__WsWriterCmd} */
function AcrWs__WsWriteClose(replyTo, code, reason, shutdownFd) { return { tag: "AcrWs__WsWriteClose", replyTo, code, reason, shutdownFd }; }
/** @param {Pid<AcrWs__WsWriterReply>} replyTo @returns {AcrWs__WsWriterCmd} */
function AcrWs__WsWriterStop(replyTo) { return { tag: "AcrWs__WsWriterStop", replyTo }; }
/** @returns {AcrWs__WsWriterCmd} */
function AcrWs__WsWriteKeyUpdate() { return { tag: "AcrWs__WsWriteKeyUpdate" }; }

/** Reply from writer actor confirming whether the frame/close completed, tagged with writer pid. */
/** @typedef {{ tag: "AcrWs__WsWriteAck", from: Pid<AcrWs__WsWriterCmd>, ok: boolean, alreadyClosed: boolean }} AcrWs__WsWriterReply */
/** @param {Pid<AcrWs__WsWriterCmd>} from @param {boolean} ok @param {boolean} alreadyClosed @returns {AcrWs__WsWriterReply} */
function AcrWs__WsWriteAck(from, ok, alreadyClosed) { return { tag: "AcrWs__WsWriteAck", from, ok, alreadyClosed }; }

/**
 * Messages sent to a connection's dedicated reader actor.
 * WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
 */
/** @typedef {{ tag: "AcrWs__WsReadMsg", replyTo: Pid<AcrWs__WsReaderReply>, timeoutMs: bigint } | { tag: "AcrWs__WsReaderDrainClose", replyTo: Pid<AcrWs__WsReaderReply>, timeoutMs: bigint } | { tag: "AcrWs__WsReaderStop", replyTo: Pid<AcrWs__WsReaderReply> } | { tag: "AcrWs__WsReaderPumpData", chunk: string } | { tag: "AcrWs__WsReaderPumpEof" }} AcrWs__WsReaderCmd */
/** @param {Pid<AcrWs__WsReaderReply>} replyTo @param {bigint} timeoutMs @returns {AcrWs__WsReaderCmd} */
function AcrWs__WsReadMsg(replyTo, timeoutMs) { return { tag: "AcrWs__WsReadMsg", replyTo, timeoutMs }; }
/** @param {Pid<AcrWs__WsReaderReply>} replyTo @param {bigint} timeoutMs @returns {AcrWs__WsReaderCmd} */
function AcrWs__WsReaderDrainClose(replyTo, timeoutMs) { return { tag: "AcrWs__WsReaderDrainClose", replyTo, timeoutMs }; }
/** @param {Pid<AcrWs__WsReaderReply>} replyTo @returns {AcrWs__WsReaderCmd} */
function AcrWs__WsReaderStop(replyTo) { return { tag: "AcrWs__WsReaderStop", replyTo }; }
/** @param {string} chunk @returns {AcrWs__WsReaderCmd} */
function AcrWs__WsReaderPumpData(chunk) { return { tag: "AcrWs__WsReaderPumpData", chunk }; }
/** @returns {AcrWs__WsReaderCmd} */
function AcrWs__WsReaderPumpEof() { return { tag: "AcrWs__WsReaderPumpEof" }; }

/**
 * Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
 * Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
 */
/** @typedef {{ tag: "AcrWs__WsReadAns", from: Pid<AcrWs__WsReaderCmd>, msg: (AcrWs__WsMessage | null) }} AcrWs__WsReaderReply */
/** @param {Pid<AcrWs__WsReaderCmd>} from @param {(AcrWs__WsMessage | null)} msg @returns {AcrWs__WsReaderReply} */
function AcrWs__WsReadAns(from, msg) { return { tag: "AcrWs__WsReadAns", from, msg }; }

/** Internal messages handled by the WebSocket server connection reaper actor. */
/** @typedef {{ tag: "AcrWs__WsReaperAccept", cfd: bigint } | { tag: "AcrWs__WsReaperTrack", cpid: Pid<AcrWs__WsConnReply>, writer: Pid<AcrWs__WsWriterCmd>, reader: Pid<AcrWs__WsReaderCmd> } | { tag: "AcrWs__WsReaperClosed", cpid: Pid<AcrWs__WsConnReply> } | { tag: "AcrWs__WsReaperStop", replyTo: Pid<AcrWs__WsReaperReply> }} AcrWs__WsReaperMsg */
/** @param {bigint} cfd @returns {AcrWs__WsReaperMsg} */
function AcrWs__WsReaperAccept(cfd) { return { tag: "AcrWs__WsReaperAccept", cfd }; }
/** @param {Pid<AcrWs__WsConnReply>} cpid @param {Pid<AcrWs__WsWriterCmd>} writer @param {Pid<AcrWs__WsReaderCmd>} reader @returns {AcrWs__WsReaperMsg} */
function AcrWs__WsReaperTrack(cpid, writer, reader) { return { tag: "AcrWs__WsReaperTrack", cpid, writer, reader }; }
/** @param {Pid<AcrWs__WsConnReply>} cpid @returns {AcrWs__WsReaperMsg} */
function AcrWs__WsReaperClosed(cpid) { return { tag: "AcrWs__WsReaperClosed", cpid }; }
/** @param {Pid<AcrWs__WsReaperReply>} replyTo @returns {AcrWs__WsReaperMsg} */
function AcrWs__WsReaperStop(replyTo) { return { tag: "AcrWs__WsReaperStop", replyTo }; }

/** Reply from the reaper actor confirming shutdown, tagged with the reaper pid. */
/** @typedef {{ tag: "AcrWs__WsReaperStopped", from: Pid<AcrWs__WsReaperMsg> }} AcrWs__WsReaperReply */
/** @param {Pid<AcrWs__WsReaperMsg>} from @returns {AcrWs__WsReaperReply} */
function AcrWs__WsReaperStopped(from) { return { tag: "AcrWs__WsReaperStopped", from }; }

/** Tracked resource record for one active server connection actor. */
class AcrWs__WsConnTrack {
  constructor(cfd, writer, reader) {
    this.cfd = cfd;
    this.writer = writer;
    this.reader = reader;
    Object.freeze(this);
  }
}

/**
 * Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
 * tracked handle keeps its own invariant message type.
 */
class AcrWs__WsPendingDowns {
  constructor(conns, writers, readers) {
    this.conns = conns;
    this.writers = writers;
    this.readers = readers;
    Object.freeze(this);
  }
}

/** Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off). */
/** @typedef {{ tag: "AcrWs__WsFrameOk", fin: boolean, rsv: bigint, opcode: bigint, masked: boolean, payload: string, nextBuf: string, nextOff: bigint } | { tag: "AcrWs__WsFrameProtoErr", code: bigint, detail: string, nextBuf: string, nextOff: bigint } | { tag: "AcrWs__WsFrameTimeout", partialBuf: string, partialOff: bigint } | { tag: "AcrWs__WsFrameEof" }} AcrWs__WsFrameRes */
/** @param {boolean} fin @param {bigint} rsv @param {bigint} opcode @param {boolean} masked @param {string} payload @param {string} nextBuf @param {bigint} nextOff @returns {AcrWs__WsFrameRes} */
function AcrWs__WsFrameOk(fin, rsv, opcode, masked, payload, nextBuf, nextOff) { return { tag: "AcrWs__WsFrameOk", fin, rsv, opcode, masked, payload, nextBuf, nextOff }; }
/** @param {bigint} code @param {string} detail @param {string} nextBuf @param {bigint} nextOff @returns {AcrWs__WsFrameRes} */
function AcrWs__WsFrameProtoErr(code, detail, nextBuf, nextOff) { return { tag: "AcrWs__WsFrameProtoErr", code, detail, nextBuf, nextOff }; }
/** @param {string} partialBuf @param {bigint} partialOff @returns {AcrWs__WsFrameRes} */
function AcrWs__WsFrameTimeout(partialBuf, partialOff) { return { tag: "AcrWs__WsFrameTimeout", partialBuf, partialOff }; }
/** @returns {AcrWs__WsFrameRes} */
function AcrWs__WsFrameEof() { return { tag: "AcrWs__WsFrameEof" }; }

/** Result of reading an HTTP Upgrade header block from a socket. */
/** @typedef {{ _tag: "AcrWs__WsHdrOk", block: string, rest: string } | { _tag: "AcrWs__WsHdrErr", tag: string, detail: string }} AcrWs__WsHdrReadRes */
/** @param {string} block @param {string} rest @returns {AcrWs__WsHdrReadRes} */
function AcrWs__WsHdrOk(block, rest) { return { _tag: "AcrWs__WsHdrOk", block, rest }; }
/** @param {string} tag @param {string} detail @returns {AcrWs__WsHdrReadRes} */
function AcrWs__WsHdrErr(tag, detail) { return { _tag: "AcrWs__WsHdrErr", tag, detail }; }

/** Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout. */
/** @typedef {{ tag: "AcrWs__WsExactOk", data: string } | { tag: "AcrWs__WsExactTimeout", partialBuf: string } | { tag: "AcrWs__WsExactErr" }} AcrWs__WsExactRes */
/** @param {string} data @returns {AcrWs__WsExactRes} */
function AcrWs__WsExactOk(data) { return { tag: "AcrWs__WsExactOk", data }; }
/** @param {string} partialBuf @returns {AcrWs__WsExactRes} */
function AcrWs__WsExactTimeout(partialBuf) { return { tag: "AcrWs__WsExactTimeout", partialBuf }; }
/** @returns {AcrWs__WsExactRes} */
function AcrWs__WsExactErr() { return { tag: "AcrWs__WsExactErr" }; }

/** In-progress fragmented message state preserved across ws:// receive timeouts. */
class AcrWs__WsFragState {
  constructor(op, totalLen, parts, count) {
    this.op = op;
    this.totalLen = totalLen;
    this.parts = parts;
    this.count = count;
    Object.freeze(this);
  }
}

/** One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3). */
class AcrWs__WsPongWin {
  constructor(out, pend) {
    this.out = out;
    this.pend = pend;
    Object.freeze(this);
  }
}

/** Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag. */
class AcrWs__WsReadStep {
  constructor(msg, nextBuf, nextOff, frag, pong, terminal) {
    this.msg = msg;
    this.nextBuf = nextBuf;
    this.nextOff = nextOff;
    this.frag = frag;
    this.pong = pong;
    this.terminal = terminal;
    Object.freeze(this);
  }
}

/** Compute the raw 20-byte SHA-1 digest of msg (RFC 3174). */
/** @param {string} msg @returns {string} */
function acr_ws__acrWsSha1(msg) {
  return wire.acrWsSha1(msg);
}

/** Encode raw byte string data using standard RFC 4648 Base64 with '=' padding. */
/** @param {string} data @returns {string} */
function acr_ws__acrWsBase64Encode(data) {
  return wire.acrWsBase64Encode(data);
}

/** Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)). */
/** @param {string} clientKey @returns {string} */
function acr_ws__acrWsAcceptKey(clientKey) {
  return wire.acrWsAcceptKey(clientKey);
}

/** Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576). */
/** @param {bigint} n @caps !fs-ro @returns {string} */
function acr_ws__acrWsRandBytes(n) {
  return wire.acrWsRandBytes(n);
}

/** Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing. */
// local
/** @param {string} s @param {bigint} n @returns {string} */
function acr_ws__wsTail(s, n) {
  const m = al_len(s);
  if ((m <= n)) {
    return s;
  } else {
    return al_sub(s, al_wrap((m - n)), m);
  }
}

/** Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired. */
// local
/** @param {bigint} deadlineNs @caps !io @returns {bigint} */
function acr_ws__wsHdrMsLeft(deadlineNs) {
  if ((deadlineNs < 0n)) {
    return -1n;
  } else {
    return acr_ws__wssMsLeft(deadlineNs);
  }
}

/** Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes. */
// local
/** @param {string} full @param {bigint} idx @param {bigint} maxBytes @returns {AcrWs__WsHdrReadRes} */
function acr_ws__wsHdrSplit(full, idx, maxBytes) {
  if ((idx > maxBytes)) {
    return AcrWs__WsHdrErr(sym("too-large"), "header too large");
  } else {
    const after = al_wrap((idx + 4n));
    const flen = al_len(full);
    return AcrWs__WsHdrOk(al_sub(full, 0n, idx), ((after === flen) ? "" : al_sub(full, after, flen)));
  }
}

/**
 * O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
 * for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
 */
// local
/** @param {bigint} fd @param {readonly string[]} parts @param {bigint} total @param {string} tail_2 @param {bigint} maxBytes @param {bigint} deadlineNs @caps !io @returns {AcrWs__WsHdrReadRes} */
function acr_ws__readHttpHdrGather(fd, parts, total, tail_2, maxBytes, deadlineNs) {
  const ms = acr_ws__wsHdrMsLeft(deadlineNs);
  if ((total >= al_wrap((maxBytes + 4n)))) {
    return AcrWs__WsHdrErr(sym("too-large"), "header too large");
  } else if ((ms === 0n)) {
    return AcrWs__WsHdrErr(sym("timeout"), "header read timeout");
  } else {
    const rem = al_wrap((al_wrap((maxBytes + 4n)) - total));
    const want = ((rem < 4096n) ? rem : 4096n);
    const chunk = net.acrTcpReadOpt(fd, want, ms);
    if ((chunk === null)) {
      return AcrWs__WsHdrErr(sym("timeout"), "header read timeout");
    } else if ((al_len(chunk) === 0n)) {
      return AcrWs__WsHdrErr(sym("eof"), ((total === 0n) ? "unexpected eof" : "unexpected eof in headers"));
    } else {
      const probe = ((al_len(tail_2) === 0n) ? chunk : (tail_2 + chunk));
      const k = stringFind(probe, "\r\n\r\n", 0n);
      const nextParts = cons(chunk, parts);
      const nextTotal = al_wrap((total + al_len(chunk)));
      if ((k >= 0n)) {
        return acr_ws__wsHdrSplit(acr_ws__wsJoinChunks(nextParts), al_wrap((al_wrap((total - al_len(tail_2))) + k)), maxBytes);
      } else {
        return acr_ws__readHttpHdrGather(fd, nextParts, nextTotal, acr_ws__wsTail(probe, 3n), maxBytes, deadlineNs);
      }
    }
  }
}

/**
 * Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
 * like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} maxBytes @param {bigint} timeoutMs @param {bigint} scanFrom @caps !io @returns {AcrWs__WsHdrReadRes} */
function acr_ws__readHttpHdrBlock(fd, buf, maxBytes, timeoutMs, scanFrom) {
  const blen = al_len(buf);
  const idx = ((blen === 0n) ? -1n : stringFind(buf, "\r\n\r\n", scanFrom));
  if ((idx >= 0n)) {
    return acr_ws__wsHdrSplit(buf, idx, maxBytes);
  } else if ((blen >= al_wrap((maxBytes + 4n)))) {
    return AcrWs__WsHdrErr(sym("too-large"), "header too large");
  } else {
    return acr_ws__readHttpHdrGather(fd, ((blen === 0n) ? null : [buf]), blen, acr_ws__wsTail(buf, 3n), maxBytes, acr_ws__wssDeadline(timeoutMs));
  }
}

/** Return an empty ws:// fragmentation state. */
// local
/** @returns {AcrWs__WsFragState} */
function acr_ws__wsEmptyFrag() {
  return acr_ws__makeWsfragstate(0n, 0n, null, 0n);
}

/** Return an idle ws:// auto-Pong credit window with no Pong in flight. */
// local
/** @returns {AcrWs__WsPongWin} */
function acr_ws__wsEmptyPong() {
  return acr_ws__makeWspongwin(null, null);
}

/** Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed. */
// local
/** @param {AcrWs__WsPongWin} pw @param {Pid<AcrWs__WsWriterCmd>} writer @param {boolean} closed @caps !actors @returns {AcrWs__WsPongWin} */
function acr_ws__wsPongAcked(pw, writer, closed) {
  const pending = acr_ws__wspongwinPend(pw);
  if (al_truthy(closed)) {
    return acr_ws__wsEmptyPong();
  } else if ((pending === null)) {
    return acr_ws__makeWspongwin(null, null);
  } else {
    acr_ws__wssPostFrame(writer, 10n, pending);
    return acr_ws__makeWspongwin(true, null);
  }
}

/** Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit. */
// local
/** @param {AcrWs__WsPongWin} pw @param {Pid<AcrWs__WsWriterCmd>} writer @caps !actors @returns {AcrWs__WsPongWin} */
function acr_ws__wsPongDrainAcks(pw, writer) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return pw;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck")) {
      return acr_ws__wsPongDrainAcks(acr_ws__wsPongAcked(pw, writer, null), writer);
    }
    return null;
  }
}

/** Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure. */
// local
/** @param {AcrWs__WsPongWin} pw @param {Pid<AcrWs__WsWriterCmd>} writer @param {string} payload @caps !actors @returns {AcrWs__WsPongWin} */
function acr_ws__wsQueuePong(pw, writer, payload) {
  const pw1 = acr_ws__wsPongDrainAcks(pw, writer);
  if (al_truthy(acr_ws__wspongwinOut(pw1))) {
    return acr_ws__makeWspongwin(true, payload);
  } else {
    acr_ws__wssPostFrame(writer, 10n, payload);
    return acr_ws__makeWspongwin(true, null);
  }
}

/** Join a reversed chunk list into one contiguous byte string. */
// local
/** @param {readonly string[]} chunks @returns {string} */
function acr_ws__wsJoinChunks(chunks) {
  if ((chunks === null)) {
    return "";
  } else if ((tail(chunks) === null)) {
    return head(chunks);
  } else {
    return bytesConcat(reverse(chunks));
  }
}

/** Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns. */
// local
/** @param {bigint} timeoutMs @caps !io @returns {bigint} */
function acr_ws__wsReadDeadline(timeoutMs) {
  if ((timeoutMs < 0n)) {
    return -1n;
  } else if ((timeoutMs === 0n)) {
    return -2n;
  } else {
    return acr_ws__wssDeadline(timeoutMs);
  }
}

/** True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed. */
// local
/** @param {bigint} deadlineNs @caps !io @returns {boolean} */
function acr_ws__wsDeadlineExpiredP(deadlineNs) {
  return (
    al_bool((deadlineNs === -2n)) ||
    (al_bool((deadlineNs >= 0n)) && al_bool((acr_ws__wssMsLeft(deadlineNs) === 0n)))
  );
}

/**
 * Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
 * already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
 */
// local
/** @param {bigint} fd @param {bigint} want @param {bigint} got @param {bigint} deadlineNs @param {readonly string[]} chunks @caps !io @returns {AcrWs__WsExactRes} */
function acr_ws__readAtLeastMore(fd, want, got, deadlineNs, chunks) {
  if ((got >= want)) {
    return AcrWs__WsExactOk(acr_ws__wsJoinChunks(chunks));
  } else {
    const rem = al_wrap((want - got));
    const ask = ((rem < 4096n) ? 4096n : ((rem > 65536n) ? 65536n : rem));
    const ms = ((deadlineNs === -1n) ? -1n : ((deadlineNs === -2n) ? 0n : acr_ws__wssMsLeft(deadlineNs)));
    const chunk = (((deadlineNs >= 0n) && (ms === 0n)) ? null : net.acrTcpReadOpt(fd, ask, ms));
    if ((chunk === null)) {
      return AcrWs__WsExactTimeout(acr_ws__wsJoinChunks(chunks));
    } else if ((al_len(chunk) === 0n)) {
      return AcrWs__WsExactErr();
    } else {
      return acr_ws__readAtLeastMore(fd, want, al_wrap((got + al_len(chunk))), deadlineNs, cons(chunk, chunks));
    }
  }
}

/** Write complete string data to fd within timeout-ms, returning t iff every byte was sent. */
// local
/** @param {bigint} fd @param {string} data @param {bigint} timeoutMs @caps !io @returns {boolean} */
function acr_ws__tcpWriteAll(fd, data, timeoutMs) {
  const nw = net.acrTcpWriteOpt(fd, data, timeoutMs);
  return (al_bool((!(nw === null))) && al_bool((nw === al_len(data))));
}

/**
 * Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
 * advances off in place without copying the unread remainder, compacting only when more bytes are needed.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} off @param {boolean} isClient @param {bigint} maxFrameBytes @param {bigint} deadlineNs @caps !io @returns {AcrWs__WsFrameRes} */
function acr_ws__readOneFrame(fd, buf, off, isClient, maxFrameBytes, deadlineNs) {
  const __xar_m = acr_ws__wssParseFrame(buf, off, isClient, maxFrameBytes);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssParseFrame")) {
    const fin = __xar_m.fin;
    const opcode = __xar_m.opcode;
    const payload = __xar_m.payload;
    const used = __xar_m.used;
    const off1 = al_wrap((off + used));
    const blen = al_len(buf);
    if ((off1 === blen)) {
      return AcrWs__WsFrameOk(fin, 0n, opcode, null, payload, "", 0n);
    } else {
      return AcrWs__WsFrameOk(fin, 0n, opcode, null, payload, buf, off1);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssParseErr")) {
    const code = __xar_m.code;
    const detail = __xar_m.detail;
    return AcrWs__WsFrameProtoErr(code, detail, buf, off);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssParseNeed")) {
    const need = __xar_m.need;
    const blen = al_len(buf);
    const rest = ((off === 0n) ? buf : al_sub(buf, off, blen));
    const rlen = al_len(rest);
    const __xar_m_2 = acr_ws__readAtLeastMore(fd, need, rlen, deadlineNs, ((rlen === 0n) ? null : [rest]));
    if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrWs__WsExactOk")) {
      const buf1 = __xar_m_2.data;
      return acr_ws__readOneFrame(fd, buf1, 0n, isClient, maxFrameBytes, deadlineNs);
    }
    if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrWs__WsExactTimeout")) {
      const partial = __xar_m_2.partialBuf;
      return AcrWs__WsFrameTimeout(partial, 0n);
    }
    if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrWs__WsExactErr")) {
      return AcrWs__WsFrameEof();
    }
    return null;
  }
  return null;
}

/**
 * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
 * registration-free local actor liveness check (no monitor allocation per send/recv).
 */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_ws____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous). */
// local
/** @caps !actors @returns {boolean} */
function acr_ws__wsFlushWriteAcks() {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck")) {
      return acr_ws__wsFlushWriteAcks();
    }
    return null;
  }
}

/**
 * Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
 * crashed writer returns nil promptly instead of stalling for 30 s.
 */
// local
/** @param {Pid<AcrWs__WsWriterCmd>} writer @param {bigint} sliceMs @param {bigint} remMs @caps !actors @returns {boolean} */
function acr_ws__wsAwaitWriteAck(writer, sliceMs, remMs) {
  if ((remMs <= 0n)) {
    return null;
  } else {
    const w = ((remMs < sliceMs) ? remMs : sliceMs);
    const st = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return sym("wait");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck")) {
          const from = __xar_m.from;
          const ok = __xar_m.ok;
          if (al_equal(from, writer)) {
            if (al_truthy(ok)) {
              return sym("ok");
            } else {
              return sym("fail");
            }
          }
        }
        return null;
      }
    })();
    if (al_eq(st, sym("ok"))) {
      return true;
    } else if (al_eq(st, sym("fail"))) {
      return null;
    } else if (al_truthy(acr_ws____acr_rt_pid_alive(writer))) {
      return acr_ws__wsAwaitWriteAck(writer, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 500n), al_wrap((remMs - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck")) {
          const from = __xar_m.from;
          const ok = __xar_m.ok;
          if (al_equal(from, writer)) {
            return ok;
          }
        }
        return null;
      }
    }
  }
}

/** Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead). */
// local
/** @param {Pid<AcrWs__WsWriterCmd>} writer @param {bigint} opcode @param {boolean} fin @param {string} payload @caps !actors @returns {boolean} */
function acr_ws__writerSendFrame(writer, opcode, fin, payload) {
  acr_ws__wsFlushWriteAcks();
  if ((!al_truthy(acr_ws____acr_rt_pid_alive(writer)))) {
    return null;
  } else {
    const me = self();
    send(writer, AcrWs__WsWriteFrame(me, opcode, fin, payload));
    return acr_ws__wsAwaitWriteAck(writer, 50n, 30000n);
  }
}

/** Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd. */
// local
/** @param {bigint} fd @param {boolean} isClient @param {bigint} writeTmo @param {boolean} closeSent @param {boolean} fdClosed @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {string} */
function acr_ws__wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner) {
  const wself = self();
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (((!(owner === null)) && al_equal(p, owner))) {
      if ((al_eq(reason, sym("normal")) && (!al_truthy(fdClosed)))) {
        net.acrTcpClose(fd);
      }
      return sym("owner-down");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteFrame")) {
    const replyTo = __xar_msg.replyTo;
    const opcode = __xar_msg.opcode;
    const fin = __xar_msg.fin;
    const payload = __xar_msg.payload;
    if ((al_truthy(closeSent) || al_truthy(fdClosed))) {
      send(replyTo, AcrWs__WsWriteAck(wself, null, true));
      return acr_ws__wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner);
    } else {
      const mask4 = (al_truthy(isClient) ? acr_ws__acrWsRandBytes(4n) : "");
      const wire_2 = wire.encodeWsFrame(opcode, fin, isClient, mask4, payload);
      const ok = acr_ws__tcpWriteAll(fd, wire_2, writeTmo);
      send(replyTo, AcrWs__WsWriteAck(wself, ok, null));
      return acr_ws__wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteClose")) {
    const replyTo = __xar_msg.replyTo;
    const code = __xar_msg.code;
    const reason = __xar_msg.reason;
    const shutdownFd = __xar_msg.shutdownFd;
    const already = closeSent;
    const ok = (
      (al_truthy(closeSent) || al_truthy(fdClosed))
        ? true
        : (() => {
          const payload = wire.encodeClosePayload(code, reason);
          const mask4 = (al_truthy(isClient) ? acr_ws__acrWsRandBytes(4n) : "");
          const wire_2 = wire.encodeWsFrame(8n, true, isClient, mask4, payload);
          return acr_ws__tcpWriteAll(fd, wire_2, writeTmo);
        })()
    );
    const _cl = ((al_truthy(shutdownFd) && (!al_truthy(fdClosed))) ? net.acrTcpClose(fd) : null);
    const nextClosed = (al_truthy(fdClosed) ? fdClosed : shutdownFd);
    send(replyTo, AcrWs__WsWriteAck(wself, ok, already));
    return acr_ws__wsWriterLoop(fd, isClient, writeTmo, true, nextClosed, owner);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriterStop")) {
    const replyTo = __xar_msg.replyTo;
    if ((!al_truthy(fdClosed))) {
      net.acrTcpClose(fd);
    }
    send(replyTo, AcrWs__WsWriteAck(wself, true, true));
    return sym("stopped");
  }
  return acr_ws__wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner);
}

/**
 * Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
 * Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
 * so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
 * cursor, fragment state, and in-flight Pong state across timeouts.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} off @param {boolean} isClient @param {bigint} maxFrameBytes @param {bigint} deadlineNs @param {Pid<AcrWs__WsWriterCmd>} writer @param {AcrWs__WsFragState} frag @param {AcrWs__WsPongWin} pong @caps (!io !actors) @returns {AcrWs__WsReadStep} */
function acr_ws__wsReadMessageLoop(fd, buf, off, isClient, maxFrameBytes, deadlineNs, writer, frag, pong) {
  const fragOp = acr_ws__wsfragstateOp(frag);
  const fragLen = acr_ws__wsfragstateTotalLen(frag);
  const fragParts = acr_ws__wsfragstateParts(frag);
  const fragCount = acr_ws__wsfragstateCount(frag);
  const __xar_m = acr_ws__readOneFrame(fd, buf, off, isClient, maxFrameBytes, deadlineNs);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsFrameTimeout")) {
    const partialBuf = __xar_m.partialBuf;
    const partialOff = __xar_m.partialOff;
    return acr_ws__makeWsreadstep(null, partialBuf, partialOff, frag, pong, null);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsFrameEof")) {
    return acr_ws__makeWsreadstep(null, "", 0n, acr_ws__wsEmptyFrag(), acr_ws__wsEmptyPong(), true);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsFrameProtoErr")) {
    const code = __xar_m.code;
    const detail = __xar_m.detail;
    const buf1 = __xar_m.nextBuf;
    const off1 = __xar_m.nextOff;
    acr_ws__wssPostClose(writer, code, detail, null);
    return acr_ws__makeWsreadstep(
      acr_ws__makeWsmessage(sym("error"), detail, code),
      buf1,
      off1,
      acr_ws__wsEmptyFrag(),
      acr_ws__wsEmptyPong(),
      true
    );
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsFrameOk")) {
    const fin = __xar_m.fin;
    const _rsv = __xar_m.rsv;
    const opcode = __xar_m.opcode;
    const _masked = __xar_m.masked;
    const payload = __xar_m.payload;
    const buf1 = __xar_m.nextBuf;
    const off1 = __xar_m.nextOff;
    if ((opcode === 9n)) {
      const pong1 = acr_ws__wsQueuePong(pong, writer, payload);
      if (al_truthy(acr_ws__wsDeadlineExpiredP(deadlineNs))) {
        return acr_ws__makeWsreadstep(null, buf1, off1, frag, pong1, null);
      } else {
        return acr_ws__wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag, pong1);
      }
    } else if ((opcode === 10n)) {
      if ((fragOp > 0n)) {
        if (al_truthy(acr_ws__wsDeadlineExpiredP(deadlineNs))) {
          return acr_ws__makeWsreadstep(null, buf1, off1, frag, pong, null);
        } else {
          return acr_ws__wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag, pong);
        }
      } else {
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("pong"), payload, 0n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          pong,
          null
        );
      }
    } else if ((opcode === 8n)) {
      const plen = al_len(payload);
      if ((plen === 0n)) {
        acr_ws__wssPostClose(writer, 0n, "", null);
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("close"), "", 1005n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          acr_ws__wsEmptyPong(),
          true
        );
      } else if ((plen === 1n)) {
        acr_ws__wssPostClose(writer, 1002n, "invalid close payload length", null);
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("error"), "invalid close payload length", 1002n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          acr_ws__wsEmptyPong(),
          true
        );
      } else {
        const code = wire.u16BeAt(payload, 0n);
        const reason = ((plen > 2n) ? al_sub(payload, 2n, plen) : "");
        if ((!al_truthy(wire.wsValidCloseCodeP(code)))) {
          acr_ws__wssPostClose(writer, 1002n, "invalid close status code", null);
          return acr_ws__makeWsreadstep(
            acr_ws__makeWsmessage(sym("error"), "invalid close status code", 1002n),
            buf1,
            off1,
            acr_ws__wsEmptyFrag(),
            acr_ws__wsEmptyPong(),
            true
          );
        } else if ((!al_truthy(wire.wsValidUtf8P(reason)))) {
          acr_ws__wssPostClose(writer, 1007n, "invalid UTF-8 in close reason", null);
          return acr_ws__makeWsreadstep(
            acr_ws__makeWsmessage(sym("error"), "invalid UTF-8 in close reason", 1007n),
            buf1,
            off1,
            acr_ws__wsEmptyFrag(),
            acr_ws__wsEmptyPong(),
            true
          );
        } else {
          acr_ws__wssPostClose(writer, code, reason, null);
          return acr_ws__makeWsreadstep(
            acr_ws__makeWsmessage(sym("close"), reason, code),
            buf1,
            off1,
            acr_ws__wsEmptyFrag(),
            acr_ws__wsEmptyPong(),
            true
          );
        }
      }
    } else if ((opcode === 0n)) {
      if ((fragOp === 0n)) {
        acr_ws__wssPostClose(writer, 1002n, "unexpected continuation frame", null);
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("error"), "unexpected continuation frame", 1002n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          acr_ws__wsEmptyPong(),
          true
        );
      } else if ((al_len(payload) > al_wrap((maxFrameBytes - fragLen)))) {
        acr_ws__wssPostClose(writer, 1009n, "fragmented message exceeds max-frame-bytes", null);
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("error"), "fragmented message exceeds max-frame-bytes", 1009n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          acr_ws__wsEmptyPong(),
          true
        );
      } else if ((fragCount >= acr_ws__wssMaxFragments())) {
        acr_ws__wssPostClose(writer, 1009n, "fragmented message has too many frames", null);
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("error"), "fragmented message has too many frames", 1009n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          acr_ws__wsEmptyPong(),
          true
        );
      } else {
        const parts1 = ((al_len(payload) === 0n) ? fragParts : cons(payload, fragParts));
        const frag1 = acr_ws__makeWsfragstate(
          fragOp,
          al_wrap((fragLen + al_len(payload))),
          parts1,
          al_wrap((fragCount + 1n))
        );
        if (al_truthy(fin)) {
          const full = bytesConcat(reverse(parts1));
          if (((fragOp === 1n) && (!al_truthy(wire.wsValidUtf8P(full))))) {
            acr_ws__wssPostClose(writer, 1007n, "invalid UTF-8 in text message", null);
            return acr_ws__makeWsreadstep(
              acr_ws__makeWsmessage(sym("error"), "invalid UTF-8 in text message", 1007n),
              buf1,
              off1,
              acr_ws__wsEmptyFrag(),
              acr_ws__wsEmptyPong(),
              true
            );
          } else {
            const kind = ((fragOp === 1n) ? sym("text") : sym("binary"));
            return acr_ws__makeWsreadstep(
              acr_ws__makeWsmessage(kind, full, 0n),
              buf1,
              off1,
              acr_ws__wsEmptyFrag(),
              pong,
              null
            );
          }
        } else if (al_truthy(acr_ws__wsDeadlineExpiredP(deadlineNs))) {
          return acr_ws__makeWsreadstep(null, buf1, off1, frag1, pong, null);
        } else {
          return acr_ws__wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag1, pong);
        }
      }
    } else {
      if ((fragOp > 0n)) {
        acr_ws__wssPostClose(writer, 1002n, "data frame interleaved in fragmented message", null);
        return acr_ws__makeWsreadstep(
          acr_ws__makeWsmessage(sym("error"), "data frame interleaved in fragmented message", 1002n),
          buf1,
          off1,
          acr_ws__wsEmptyFrag(),
          acr_ws__wsEmptyPong(),
          true
        );
      } else if (al_truthy(fin)) {
        if (((opcode === 1n) && (!al_truthy(wire.wsValidUtf8P(payload))))) {
          acr_ws__wssPostClose(writer, 1007n, "invalid UTF-8 in text frame", null);
          return acr_ws__makeWsreadstep(
            acr_ws__makeWsmessage(sym("error"), "invalid UTF-8 in text frame", 1007n),
            buf1,
            off1,
            acr_ws__wsEmptyFrag(),
            acr_ws__wsEmptyPong(),
            true
          );
        } else {
          const kind = ((opcode === 1n) ? sym("text") : sym("binary"));
          return acr_ws__makeWsreadstep(
            acr_ws__makeWsmessage(kind, payload, 0n),
            buf1,
            off1,
            acr_ws__wsEmptyFrag(),
            pong,
            null
          );
        }
      } else {
        const frag1 = acr_ws__makeWsfragstate(opcode, al_len(payload), ((al_len(payload) === 0n) ? null : [payload]), 1n);
        if (al_truthy(acr_ws__wsDeadlineExpiredP(deadlineNs))) {
          return acr_ws__makeWsreadstep(null, buf1, off1, frag1, pong, null);
        } else {
          return acr_ws__wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag1, pong);
        }
      }
    }
  }
  return null;
}

/**
 * After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
 * peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} off @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {AcrWs__WsFragState} frag @param {AcrWs__WsPongWin} pong @param {bigint} deadlineNs @caps (!io !actors) @returns {(AcrWs__WsMessage | null)} */
function acr_ws__wsDrainCloseLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, deadlineNs) {
  if ((acr_ws__wsHdrMsLeft(deadlineNs) === 0n)) {
    return null;
  } else {
    const step = acr_ws__wsReadMessageLoop(fd, buf, off, isClient, maxFrameBytes, deadlineNs, writer, frag, pong);
    const msg = acr_ws__wsreadstepMsg(step);
    if (((msg === null) || al_truthy(acr_ws__wsreadstepTerminal(step)))) {
      return msg;
    } else if ((al_eq(acr_ws__wsmessageKind(msg), sym("close")) ||
      al_eq(acr_ws__wsmessageKind(msg), sym("error")))) {
      return msg;
    } else {
      return acr_ws__wsDrainCloseLoop(fd, acr_ws__wsreadstepNextBuf(step), acr_ws__wsreadstepNextOff(step), isClient, maxFrameBytes, writer, acr_ws__wsreadstepFrag(step), acr_ws__wsreadstepPong(step), deadlineNs);
    }
  }
}

/**
 * Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
 * Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} off @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {AcrWs__WsFragState} frag @param {AcrWs__WsPongWin} pong @param {boolean} closed @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !actors) @returns {string} */
function acr_ws__wsReaderLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, closed, owner) {
  const rself = self();
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (((!(owner === null)) && al_equal(p, owner))) {
      return sym("owner-down");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteAck")) {
    return acr_ws__wsReaderLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, acr_ws__wsPongAcked(pong, writer, closed), closed, owner);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReadMsg")) {
    const replyTo = __xar_msg.replyTo;
    const timeoutMs = __xar_msg.timeoutMs;
    if (al_truthy(closed)) {
      send(replyTo, AcrWs__WsReadAns(rself, null));
      return acr_ws__wsReaderLoop(fd, "", 0n, isClient, maxFrameBytes, writer, acr_ws__wsEmptyFrag(), acr_ws__wsEmptyPong(), true, owner);
    } else {
      const step = acr_ws__wsReadMessageLoop(fd, buf, off, isClient, maxFrameBytes, acr_ws__wsReadDeadline(timeoutMs), writer, frag, pong);
      const msg = acr_ws__wsreadstepMsg(step);
      const buf1 = acr_ws__wsreadstepNextBuf(step);
      const off1 = acr_ws__wsreadstepNextOff(step);
      const frag1 = acr_ws__wsreadstepFrag(step);
      const pong1 = acr_ws__wsreadstepPong(step);
      const isTerm = acr_ws__wsreadstepTerminal(step);
      send(replyTo, AcrWs__WsReadAns(rself, msg));
      return acr_ws__wsReaderLoop(fd, (al_truthy(isTerm) ? "" : buf1), (al_truthy(isTerm) ? 0n : off1), isClient, maxFrameBytes, writer, (al_truthy(isTerm) ? acr_ws__wsEmptyFrag() : frag1), (al_truthy(isTerm) ? acr_ws__wsEmptyPong() : pong1), isTerm, owner);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaderDrainClose")) {
    const replyTo = __xar_msg.replyTo;
    const timeoutMs = __xar_msg.timeoutMs;
    if (al_truthy(closed)) {
      send(replyTo, AcrWs__WsReadAns(rself, null));
      return sym("stopped");
    } else {
      const msg = acr_ws__wsDrainCloseLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, acr_ws__wssDeadline(timeoutMs));
      send(replyTo, AcrWs__WsReadAns(rself, msg));
      return sym("stopped");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaderStop")) {
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrWs__WsReadAns(rself, null));
    return sym("stopped");
  }
  return acr_ws__wsReaderLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, closed, owner);
}

/** Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set). */
// local
/** @param {bigint} fd @param {boolean} isClient @param {AcrWs__WsOpts} opts @param {string} leftover @param {string} path @param {ReadonlyMap<string, string>} headers @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {AcrWs__WsConn} */
function acr_ws__wsMakeConn(fd, isClient, opts, leftover, path, headers, owner) {
  const maxFb = acr_ws__wsoptsMaxFrameBytes(opts);
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const wrTmo = acr_ws__wsoptsWriteTimeoutMs(opts);
  const writer = spawn(
    (() => {
      if ((!(owner === null))) {
        monitor(owner);
      }
      return acr_ws__wsWriterLoop(fd, isClient, wrTmo, null, null, owner);
    }),
    null
  );
  const reader = spawn(
    (() => {
      if ((!(owner === null))) {
        monitor(owner);
      }
      return acr_ws__wsReaderLoop(fd, leftover, 0n, isClient, maxFb, writer, acr_ws__wsEmptyFrag(), acr_ws__wsEmptyPong(), null, owner);
    }),
    null
  );
  return acr_ws__makeWsconn(fd, isClient, maxFb, rdTmo, writer, reader, path, headers);
}

/** Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll). */
/** @returns {AcrWs__WsOpts} */
function acr_ws__acrWsDefaultOpts() {
  return acr_ws__makeWsopts(4194304n, 30000n, 15000n, 200n);
}

/** Send an HTTP error response on a failed WebSocket Upgrade handshake. */
// local
/** @param {bigint} fd @param {string} statusLine @param {string} body @param {bigint} tmo @caps !io @returns {boolean} */
function acr_ws__sendUpgradeReject(fd, statusLine, body, tmo) {
  const wire_2 = (statusLine + "Content-Type: text/plain\r\n" + "Content-Length: " + al_str(al_len(body)) + "\r\n" + "Connection: close\r\n\r\n" + body);
  return acr_ws__tcpWriteAll(fd, wire_2, tmo);
}

/** Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path). */
// local
/** @param {string} line @returns {(string | null)} */
function acr_ws__parseWsReqLine(line) {
  const sp1 = bytesFindByte(line, 0n, 32n);
  if ((sp1 <= 0n)) {
    return null;
  } else {
    const sp2 = bytesFindByte(line, al_wrap((sp1 + 1n)), 32n);
    if (((sp2 <= al_wrap((sp1 + 1n))) || (al_wrap((sp2 + 1n)) >= al_len(line)))) {
      return null;
    } else {
      const method = al_sub(line, 0n, sp1);
      const target = al_sub(line, al_wrap((sp1 + 1n)), sp2);
      const ver = al_sub(line, al_wrap((sp2 + 1n)), al_len(line));
      if ((al_equal(method, "GET") && al_equal(ver, "HTTP/1.1") && al_truthy(wire.wireAtomP(target)))) {
        return target;
      } else {
        return null;
      }
    }
  }
}

/** Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port]. */
// local
/** @param {string} host @returns {boolean} */
function acr_ws__wsValidHostP(host) {
  const trimmed = wire.trimOws(host);
  return (
    (al_len(trimmed) > 0n)
      ? (al_equal(trimmed, host) ? h1x.validHostValueP(trimmed) : null)
      : null
  );
}

/**
 * Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
 * framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
 */
// macro
function acr_ws__wsWithReqHead(block, path, hdrs, body) {
  return [sym("let*"), [[sym("blen"), [sym("len"), block]], [sym("first-crlf"), [sym("string-find"), block, "\r\n", 0n]], [sym("rline"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("sub"), block, 0n, sym("first-crlf")], block]], [sym("hdr-start"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("fx+"), sym("first-crlf"), 2n], sym("blen")]], [path, [sym("if"), [sym("wire/head-framing-ok-p"), block], [sym("parse-ws-req-line"), sym("rline")], null]], [hdrs, [sym("if"), [sym("null"), path], null, [sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), [sym("map")]]]]], body];
}

/**
 * Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
 * evaluate body. Shared by the plain-TCP and TLS clients.
 */
// macro
function acr_ws__wsWithRespHead(block, hdrs, body) {
  return [sym("let*"), [[sym("blen"), [sym("len"), block]], [sym("first-crlf"), [sym("string-find"), block, "\r\n", 0n]], [sym("sline"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("sub"), block, 0n, sym("first-crlf")], block]], [sym("hdr-start"), [sym("if"), [sym("fx>="), sym("first-crlf"), 0n], [sym("fx+"), sym("first-crlf"), 2n], sym("blen")]], [hdrs, [sym("if"), [sym("and"), [sym("wire/head-framing-ok-p"), block], [sym("ws-status-101-p"), sym("sline")]], [sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), [sym("map")]], null]]], body];
}

/**
 * True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
 * (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
 */
// local
/** @param {ReadonlyMap<string, string>} hdrs @returns {boolean} */
function acr_ws__wsReqBodyFramingP(hdrs) {
  return (
    al_bool(hdrs.has("transfer-encoding")) ||
    (
      al_bool(hdrs.has("content-length")) &&
      al_bool((!(al_equal((hdrs.get("content-length") ?? null), "0"))))
    )
  );
}

/**
 * Validate the Upgrade request in order: request line, body framing, version, then headers.
 * Run the matching rejection and return nil, or run the success form.
 */
// macro
function acr_ws__wsUpgradeDispatch(path, hdrs, badReq, badVer, badHdrs, ok) {
  return [sym("cond"), [[sym("or"), [sym("null"), path], [sym("null"), hdrs], [sym("ws-req-body-framing-p"), hdrs]], badReq, null], [[sym("not"), [sym("equal"), [sym("get-or"), hdrs, "sec-websocket-version", ""], "13"]], badVer, null], [[sym("not"), [sym("and"), [sym("ws-valid-host-p"), [sym("get-or"), hdrs, "host", ""]], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "upgrade", ""], "websocket"], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "connection", ""], "upgrade"], [sym("wire/ws-valid-client-key-p"), [sym("get-or"), hdrs, "sec-websocket-key", ""]]]], badHdrs, null], [true, ok]];
}

/** The 101 Switching Protocols response wire text carrying the computed accept value. */
// macro
function acr_ws__ws101Wire(accept) {
  return [sym("cat"), "HTTP/1.1 101 Switching Protocols\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Accept: ", accept, "\r\n\r\n"];
}

/** The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals). */
// macro
function acr_ws__wsClientReqWire(reqPath, host, port, wsKey) {
  return [sym("let"), [[sym("host-hdr#"), [sym("if"), [sym("and"), [sym("fx>"), [sym("len"), host], 0n], [sym("fx>="), [sym("bytes-find-byte"), host, 0n, 58n], 0n], [sym("not"), [sym("fx="), [sym("byte"), host, 0n], 91n]]], [sym("cat"), "[", host, "]"], host]]], [sym("cat"), "GET ", reqPath, " HTTP/1.1\r\n", "Host: ", sym("host-hdr#"), ":", [sym("str"), port], "\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Key: ", wsKey, "\r\n", "Sec-WebSocket-Version: 13\r\n\r\n"]];
}

/**
 * t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
 * (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
 * (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
 */
// macro
function acr_ws__wsClientRespOkP(hdrs, expectedAccept) {
  return [sym("and"), [sym("not"), [sym("null"), hdrs]], [sym("not"), [sym("has"), hdrs, "transfer-encoding"]], [sym("not"), [sym("has"), hdrs, "content-length"]], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "upgrade", ""], "websocket"], [sym("wire/header-has-token-ci"), [sym("get-or"), hdrs, "connection", ""], "upgrade"], [sym("not"), [sym("has"), hdrs, "sec-websocket-protocol"]], [sym("not"), [sym("has"), hdrs, "sec-websocket-extensions"]], [sym("wire/bytes-ct-eq"), [sym("get-or"), hdrs, "sec-websocket-accept", ""], expectedAccept]];
}

/** Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner. */
// local
/** @param {bigint} fd @param {AcrWs__WsOpts} opts @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__wsUpgradeImpl(fd, opts, owner) {
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const wrTmo = acr_ws__wsoptsWriteTimeoutMs(opts);
  const __xar_m = acr_ws__readHttpHdrBlock(fd, "", 16384n, rdTmo, 0n);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WsHdrErr")) {
    return null;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WsHdrOk")) {
    const block = __xar_m.block;
    const rest = __xar_m.rest;
    return acr_ws__wsWithReqHead(block, path, hdrs, acr_ws__wsUpgradeDispatch(path, hdrs, acr_ws__sendUpgradeReject(fd, "HTTP/1.1 400 Bad Request\r\n", "Bad WebSocket Upgrade Request", wrTmo), acr_ws__sendUpgradeReject(fd, "HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Unsupported WebSocket Version", wrTmo), acr_ws__sendUpgradeReject(fd, "HTTP/1.1 400 Bad Request\r\n", "Missing or Invalid WebSocket Headers", wrTmo), (() => {
      const accept = acr_ws__acrWsAcceptKey((hdrs.get("sec-websocket-key") ?? null));
      const resp = acr_ws__ws101Wire(accept);
      if ((!(al_truthy(acr_ws__tcpWriteAll(fd, resp, wrTmo))))) {
        return null;
      } else {
        return acr_ws__wsMakeConn(fd, null, opts, rest, path, hdrs, owner);
      }
    })()));
  }
  return null;
}

/**
 * Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
 * Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
 */
/** @param {bigint} fd @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__acrWsUpgrade(fd, opts) {
  return acr_ws__wsUpgradeImpl(fd, opts, null);
}

/** Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase. */
// local
/** @param {string} line @returns {boolean} */
function acr_ws__wsStatus101P(line) {
  const sp1 = bytesFindByte(line, 0n, 32n);
  if ((sp1 <= 0n)) {
    return null;
  } else {
    const ver = al_sub(line, 0n, sp1);
    const sp2 = bytesFindByte(line, al_wrap((sp1 + 1n)), 32n);
    const code = (
      (sp2 >= 0n)
        ? al_sub(line, al_wrap((sp1 + 1n)), sp2)
        : al_sub(line, al_wrap((sp1 + 1n)), al_len(line))
    );
    return (
      al_equal(ver, "HTTP/1.1")
        ? (
          al_equal(code, "101")
            ? ((sp2 < 0n) ? true : h1x.allFieldBytesLoop(line, al_wrap((sp2 + 1n)), al_len(line)))
            : null
        )
        : null
    );
  }
}

/**
 * Connect as a WebSocket client to host:port at path with custom WsOpts.
 * Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
 */
/** @param {string} host @param {bigint} port @param {string} path @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__acrWsConnectOpts(host, port, path, opts) {
  const reqPath = ((al_len(path) > 0n) ? path : "/");
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const wrTmo = acr_ws__wsoptsWriteTimeoutMs(opts);
  if ((!(al_truthy(wire.wireAtomP(host)) && al_truthy(wire.wireAtomP(reqPath))))) {
    return null;
  } else {
    const fd = net.acrTcpConnectOpt(host, port, rdTmo);
    if ((fd === null)) {
      return null;
    } else {
      const nonce16 = acr_ws__acrWsRandBytes(16n);
      const wsKey = acr_ws__acrWsBase64Encode(nonce16);
      const expectedAccept = acr_ws__acrWsAcceptKey(wsKey);
      const req = acr_ws__wsClientReqWire(reqPath, host, port, wsKey);
      if ((!(al_truthy(acr_ws__tcpWriteAll(fd, req, wrTmo))))) {
        net.acrTcpClose(fd);
        return null;
      } else {
        const __xar_m = acr_ws__readHttpHdrBlock(fd, "", 16384n, rdTmo, 0n);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WsHdrErr")) {
          net.acrTcpClose(fd);
          return null;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WsHdrOk")) {
          const block = __xar_m.block;
          const rest = __xar_m.rest;
          return acr_ws__wsWithRespHead(block, hdrs, (
            al_truthy(acr_ws__wsClientRespOkP(hdrs, expectedAccept))
              ? acr_ws__wsMakeConn(fd, true, opts, rest, reqPath, hdrs, null)
              : (() => {
                net.acrTcpClose(fd);
                return null;
              })()
          ));
        }
        return null;
      }
    }
  }
}

/** Connect as a WebSocket client to host:port at path using default WsOpts. */
/** @param {string} host @param {bigint} port @param {string} path @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__acrWsConnect(host, port, path) {
  return acr_ws__acrWsConnectOpts(host, port, path, acr_ws__acrWsDefaultOpts());
}

/** Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success. */
/** @param {AcrWs__WsConn} conn @param {string} text @caps !actors @returns {boolean} */
function acr_ws__acrWsSendText(conn, text) {
  if ((!al_truthy(wire.wsValidUtf8P(text)))) {
    return null;
  } else {
    return acr_ws__writerSendFrame(acr_ws__wsconnWriter(conn), 1n, true, text);
  }
}

/** Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success. */
/** @param {AcrWs__WsConn} conn @param {string} data @caps !actors @returns {boolean} */
function acr_ws__acrWsSendBinary(conn, data) {
  return acr_ws__writerSendFrame(acr_ws__wsconnWriter(conn), 2n, true, data);
}

/** Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag). */
/** @param {AcrWs__WsConn} conn @param {bigint} opcode @param {boolean} fin @param {string} payload @caps !actors @returns {boolean} */
function acr_ws__acrWsSendFragment(conn, opcode, fin, payload) {
  if ((!((opcode === 0n) || (opcode === 1n) || (opcode === 2n)))) {
    return null;
  } else if (((opcode === 1n) && al_truthy(fin) && (!al_truthy(wire.wsValidUtf8P(payload))))) {
    return null;
  } else {
    return acr_ws__writerSendFrame(acr_ws__wsconnWriter(conn), opcode, fin, payload);
  }
}

/** Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success. */
/** @param {AcrWs__WsConn} conn @param {string} payload @caps !actors @returns {boolean} */
function acr_ws__acrWsPing(conn, payload) {
  if ((al_len(payload) > 125n)) {
    return null;
  } else {
    return acr_ws__writerSendFrame(acr_ws__wsconnWriter(conn), 9n, true, payload);
  }
}

/** Discard reader answers left over from an earlier call; receives are synchronous, so none are current. */
// local
/** @caps !actors @returns {boolean} */
function acr_ws__wsFlushReadAnswers() {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReadAns")) {
      return acr_ws__wsFlushReadAnswers();
    }
    return null;
  }
}

/**
 * Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
 * more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
 */
// local
/** @param {Pid<AcrWs__WsReaderCmd>} reader @caps !actors @returns {boolean} */
function acr_ws__wsAbandonReader(reader) {
  monitor(reader);
  sup.exitActor(reader, sym("kill"));
  {
    const __xar_msg = recvTimeout(1000n); // recv-match
    if (__xar_msg === null) {
      null;
    } else {
      const __xar_m = __xar_msg[1];
      if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
        ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
        const p = head(tail(__xar_m));
        true;
      }
    }
  }
  return acr_ws__wsFlushReadAnswers();
}

/** Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs. */
// local
/** @param {Pid<AcrWs__WsReaderCmd>} reader @param {bigint} sliceMs @caps !actors @returns {(AcrWs__WsMessage | null)} */
function acr_ws__wsAwaitReadInf(reader, sliceMs) {
  const got = (() => {
    const __xar_msg = recvTimeout(sliceMs); // recv-match
    if (__xar_msg === null) {
      return cons(null, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReadAns")) {
        const from = __xar_m.from;
        const msg = __xar_m.msg;
        if (al_equal(from, reader)) {
          return cons(true, msg);
        }
      }
      return null;
    }
  })();
  if (al_truthy(head(got))) {
    return tail(got);
  } else if (al_truthy(acr_ws____acr_rt_pid_alive(reader))) {
    return acr_ws__wsAwaitReadInf(reader, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 1000n));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReadAns")) {
        const from = __xar_m.from;
        const msg = __xar_m.msg;
        if (al_equal(from, reader)) {
          return msg;
        }
      }
      return null;
    }
  }
}

/** Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss. */
// local
/** @param {Pid<AcrWs__WsReaderCmd>} reader @param {bigint} sliceMs @param {bigint} remMs @caps !actors @returns {(AcrWs__WsMessage | null)} */
function acr_ws__wsAwaitReadBounded(reader, sliceMs, remMs) {
  if ((remMs <= 0n)) {
    acr_ws__wsAbandonReader(reader);
    return null;
  } else {
    const w = ((remMs < sliceMs) ? remMs : sliceMs);
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReadAns")) {
          const from = __xar_m.from;
          const msg = __xar_m.msg;
          if (al_equal(from, reader)) {
            return cons(true, msg);
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((remMs - w)) <= 0n)) {
      acr_ws__wsAbandonReader(reader);
      return null;
    } else if (al_truthy(acr_ws____acr_rt_pid_alive(reader))) {
      return acr_ws__wsAwaitReadBounded(reader, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 1000n), al_wrap((remMs - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReadAns")) {
          const from = __xar_m.from;
          const msg = __xar_m.msg;
          if (al_equal(from, reader)) {
            return msg;
          }
        }
        return null;
      }
    }
  }
}

/**
 * Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
 * Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
 * other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
 */
/** @param {AcrWs__WsConn} conn @param {bigint} timeoutMs @caps !actors @returns {(AcrWs__WsMessage | null)} */
function acr_ws__acrWsRecvTimeout(conn, timeoutMs) {
  const me = self();
  const reader = acr_ws__wsconnReader(conn);
  acr_ws__wsFlushReadAnswers();
  if ((!al_truthy(acr_ws____acr_rt_pid_alive(reader)))) {
    return null;
  } else {
    send(reader, AcrWs__WsReadMsg(me, timeoutMs));
    if (((timeoutMs < 0n) || (timeoutMs > 1000000000000n))) {
      return acr_ws__wsAwaitReadInf(reader, 50n);
    } else {
      return acr_ws__wsAwaitReadBounded(reader, 50n, al_wrap((timeoutMs + 5000n)));
    }
  }
}

/** Receive the next WebSocket message using the connection's configured read timeout. */
/** @param {AcrWs__WsConn} conn @caps !actors @returns {(AcrWs__WsMessage | null)} */
function acr_ws__acrWsRecv(conn) {
  return acr_ws__acrWsRecvTimeout(conn, acr_ws__wsconnTimeoutMs(conn));
}

/**
 * Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
 * which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
 */
// local
/** @param {AcrWs__WsConn} conn @caps !actors @returns {boolean} */
function acr_ws__wsForceTeardown(conn) {
  const me = self();
  const writer = acr_ws__wsconnWriter(conn);
  const reader = acr_ws__wsconnReader(conn);
  sup.exitActor(reader, sym("kill"));
  send(writer, AcrWs__WsWriterStop(me));
  {
    const __xar_msg = recvTimeout(1000n); // recv-match
    if (__xar_msg === null) {
      null;
    } else {
      const __xar_m = __xar_msg[1];
      if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
        ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
        const p = head(tail(__xar_m));
        true;
      }
    }
  }
  return acr_ws__wsFlushReadAnswers();
}

/**
 * Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
 * stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
 * when the writer could not finish within 5 s (the connection is then torn down forcibly).
 */
/** @param {AcrWs__WsConn} conn @param {bigint} code @param {string} reason @caps !actors @returns {boolean} */
function acr_ws__acrWsClose(conn, code, reason) {
  if (((!al_truthy(wire.wsValidUtf8P(reason))) ||
    ((code <= 0n) && (al_len(reason) > 0n)) ||
    ((code > 0n) && (!al_truthy(wire.wsValidCloseCodeP(code)))))) {
    return null;
  } else {
    const me = self();
    const writer = acr_ws__wsconnWriter(conn);
    const reader = acr_ws__wsconnReader(conn);
    acr_ws__wsFlushReadAnswers();
    acr_ws__wsFlushWriteAcks();
    monitor(writer);
    monitor(reader);
    send(writer, AcrWs__WsWriteClose(me, code, reason, null));
    const wState = (() => {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return sym("timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck")) {
          const from = __xar_m.from;
          const already = __xar_m.alreadyClosed;
          if (al_equal(from, writer)) {
            if (al_truthy(already)) {
              return sym("already");
            } else {
              return sym("sent");
            }
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, writer)) {
            return sym("dead");
          }
        }
        return null;
      }
    })();
    if (al_eq(wState, sym("dead"))) {
      {
        const __xar_msg = recvTimeout(50n); // recv-match
        if (__xar_msg === null) {
          true;
        } else {
          const __xar_m = __xar_msg[1];
          if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
            ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
            const p = head(tail(__xar_m));
            true;
          }
        }
      }
      return true;
    } else if (al_eq(wState, sym("timeout"))) {
      acr_ws__wsForceTeardown(conn);
      return null;
    } else {
      if (al_eq(wState, sym("sent"))) {
        send(reader, AcrWs__WsReaderDrainClose(me, 500n));
      } else {
        send(reader, AcrWs__WsReaderStop(me));
      }
      {
        const answered = (() => {
          const __xar_msg = recvTimeout(1500n); // recv-match
          if (__xar_msg === null) {
            return null;
          } else {
            const __xar_m = __xar_msg[1];
            if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReadAns")) {
              const from = __xar_m.from;
              if (al_equal(from, reader)) {
                return true;
              }
            }
            if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
              const p = head(tail(__xar_m));
              if (al_equal(p, reader)) {
                return true;
              }
            }
            return null;
          }
        })();
        if (al_truthy(answered)) {
          null;
        } else {
          sup.exitActor(reader, sym("kill"));
        }
      }
      send(writer, AcrWs__WsWriterStop(me));
      {
        const __xar_msg = recvTimeout(2000n); // recv-match
        if (__xar_msg === null) {
          null;
        } else {
          const __xar_m = __xar_msg[1];
          if (((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck") &&
            ((from) => al_equal(from, writer))(__xar_m.from))) {
            const from = __xar_m.from;
            true;
          } else if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
            ((p) => al_equal(p, writer))(head(tail(__xar_m))))) {
            const p = head(tail(__xar_m));
            true;
          }
        }
      }
      {
        const __xar_msg = recvTimeout(200n); // recv-match
        if (__xar_msg === null) {
          null;
        } else {
          const __xar_m = __xar_msg[1];
          if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
            ((p) => al_equal(p, writer))(head(tail(__xar_m))))) {
            const p = head(tail(__xar_m));
            true;
          }
        }
      }
      {
        const __xar_msg = recvTimeout(200n); // recv-match
        if (__xar_msg === null) {
          null;
        } else {
          const __xar_m = __xar_msg[1];
          if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
            ((p) => al_equal(p, reader))(head(tail(__xar_m))))) {
            const p = head(tail(__xar_m));
            true;
          }
        }
      }
      acr_ws__wsFlushReadAnswers();
      return true;
    }
  }
}

/** Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up. */
// local
/** @template R @param {bigint} cfd @param {((a0: AcrWs__WsConn) => R)} handler @param {AcrWs__WsOpts} opts @param {Pid<AcrWs__WsReaperMsg>} reaper @caps (!io !fs-ro !actors !e) @returns {string} */
function acr_ws__wsConnActor(cfd, handler, opts, reaper) {
  const conn = acr_ws__wsUpgradeImpl(cfd, opts, self());
  if ((conn === null)) {
    net.acrTcpClose(cfd);
    send(reaper, AcrWs__WsReaperClosed(self()));
    return sym("bad-upgrade");
  } else {
    send(reaper, AcrWs__WsReaperTrack(self(), acr_ws__wsconnWriter(conn), acr_ws__wsconnReader(conn)));
    handler(conn);
    acr_ws__acrWsClose(conn, 1000n, "");
    send(reaper, AcrWs__WsReaperClosed(self()));
    return sym("ok");
  }
}

/** Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes. */
// local
/** @param {AcrWs__WsConnTrack} tr @caps (!io !actors) @returns {boolean} */
function acr_ws__wsReaperCleanup(tr) {
  const w = acr_ws__wsconntrackWriter(tr);
  const r = acr_ws__wsconntrackReader(tr);
  net.acrTcpClose(acr_ws__wsconntrackCfd(tr));
  if ((!(r === null))) {
    sup.exitActor(r, sym("kill"));
  }
  if ((!(w === null))) {
    sup.exitActor(w, sym("kill"));
  }
  return true;
}

/**
 * Close every active connection socket, monitor helper actors, kill all active actors, and return the
 * grouped set of handles still owing a 'down notice.
 */
// local
/** @param {ReadonlyMap<Pid<AcrWs__WsConnReply>, AcrWs__WsConnTrack>} active @param {readonly Pid<AcrWs__WsConnReply>[]} pids @param {AcrWs__WsPendingDowns} pending @caps (!io !actors) @returns {AcrWs__WsPendingDowns} */
function acr_ws__wsReaperKillAll(active, pids, pending) {
  if ((pids === null)) {
    return pending;
  } else {
    const cpid = head(pids);
    const tr = (active.get(cpid) ?? null);
    const w = acr_ws__wsconntrackWriter(tr);
    const r = acr_ws__wsconntrackReader(tr);
    const p1 = acr_ws__makeWspendingdowns(
      mapPut(acr_ws__wspendingdownsConns(pending), cpid, true),
      acr_ws__wspendingdownsWriters(pending),
      acr_ws__wspendingdownsReaders(pending)
    );
    const p2 = (
      (!(r === null))
        ? (() => {
          monitor(r);
          return acr_ws__makeWspendingdowns(
            acr_ws__wspendingdownsConns(p1),
            acr_ws__wspendingdownsWriters(p1),
            mapPut(acr_ws__wspendingdownsReaders(p1), r, true)
          );
        })()
        : p1
    );
    const p3 = (
      (!(w === null))
        ? (() => {
          monitor(w);
          return acr_ws__makeWspendingdowns(
            acr_ws__wspendingdownsConns(p2),
            mapPut(acr_ws__wspendingdownsWriters(p2), w, true),
            acr_ws__wspendingdownsReaders(p2)
          );
        })()
        : p2
    );
    net.acrTcpClose(acr_ws__wsconntrackCfd(tr));
    sup.exitActor(cpid, sym("kill"));
    if ((!(r === null))) {
      sup.exitActor(r, sym("kill"));
    }
    if ((!(w === null))) {
      sup.exitActor(w, sym("kill"));
    }
    return acr_ws__wsReaperKillAll(active, tail(pids), p3);
  }
}

/** Count of killed actors still owing a 'down notice across all three protocol maps. */
// local
/** @param {AcrWs__WsPendingDowns} pending @returns {bigint} */
function acr_ws__wsPendingDownsCount(pending) {
  return al_wrap((al_len(acr_ws__wspendingdownsConns(pending)) + al_wrap((al_len(acr_ws__wspendingdownsWriters(pending)) + al_len(acr_ws__wspendingdownsReaders(pending))))));
}

/** Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals. */
// local
/** @param {AcrWs__WsPendingDowns} pending @param {bigint} deadlineNs @caps (!io !actors) @returns {boolean} */
function acr_ws__wsReaperAwaitDowns(pending, deadlineNs) {
  if ((acr_ws__wsPendingDownsCount(pending) === 0n)) {
    return true;
  } else {
    const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
    if ((remMs <= 0n)) {
      return null;
    } else {
      const __xar_msg = recvTimeout(remMs); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return acr_ws__wsReaperAwaitDowns((
            al_truthy(pidp(p))
              ? (() => {
                const cm = acr_ws__wspendingdownsConns(pending);
                const wm = acr_ws__wspendingdownsWriters(pending);
                const rm = acr_ws__wspendingdownsReaders(pending);
                return acr_ws__makeWspendingdowns(
                  (cm.has(p) ? mapDel(cm, p) : cm),
                  (wm.has(p) ? mapDel(wm, p) : wm),
                  (rm.has(p) ? mapDel(rm, p) : rm)
                );
              })()
              : pending
          ), deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReaperTrack")) {
          const writer = __xar_m.writer;
          const reader = __xar_m.reader;
          monitor(reader);
          monitor(writer);
          sup.exitActor(reader, sym("kill"));
          sup.exitActor(writer, sym("kill"));
          return acr_ws__wsReaperAwaitDowns(acr_ws__makeWspendingdowns(
            acr_ws__wspendingdownsConns(pending),
            mapPut(acr_ws__wspendingdownsWriters(pending), writer, true),
            mapPut(acr_ws__wspendingdownsReaders(pending), reader, true)
          ), deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReaperAccept")) {
          const cfd = __xar_m.cfd;
          net.acrTcpClose(cfd);
          return acr_ws__wsReaperAwaitDowns(pending, deadlineNs);
        }
        return null;
      }
    }
  }
}

/** Connection spawner & crash-cleanup reaper for supervised WebSocket servers. */
// local
/** @template R @param {((a0: AcrWs__WsConn) => R)} handler @param {AcrWs__WsOpts} opts @param {Pid<AcrWs__WsReaperMsg>} reaperSelf @param {ReadonlyMap<Pid<AcrWs__WsConnReply>, AcrWs__WsConnTrack>} active @caps (!io !fs-ro !actors !e) @returns {string} */
function acr_ws__wsReaperLoop(handler, opts, reaperSelf, active) {
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const cpid = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if ((al_truthy(pidp(cpid)) && active.has(cpid))) {
      if ((!(al_eq(reason, sym("normal"))))) {
        acr_ws__wsReaperCleanup((active.get(cpid) ?? null));
      }
      return acr_ws__wsReaperLoop(handler, opts, reaperSelf, mapDel(active, cpid));
    } else {
      return acr_ws__wsReaperLoop(handler, opts, reaperSelf, active);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperAccept")) {
    const cfd = __xar_msg.cfd;
    const cpid = spawn(
      (() => {
        return acr_ws__wsConnActor(cfd, handler, opts, reaperSelf);
      }),
      null
    );
    monitor(cpid);
    return acr_ws__wsReaperLoop(handler, opts, reaperSelf, mapPut(active, cpid, acr_ws__makeWsconntrack(cfd, null, null)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperTrack")) {
    const cpid = __xar_msg.cpid;
    const writer = __xar_msg.writer;
    const reader = __xar_msg.reader;
    if (active.has(cpid)) {
      const tr = (active.get(cpid) ?? null);
      return acr_ws__wsReaperLoop(handler, opts, reaperSelf, mapPut(active, cpid, acr_ws__makeWsconntrack(acr_ws__wsconntrackCfd(tr), writer, reader)));
    } else {
      return acr_ws__wsReaperLoop(handler, opts, reaperSelf, active);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperClosed")) {
    const cpid = __xar_msg.cpid;
    return acr_ws__wsReaperLoop(handler, opts, reaperSelf, (active.has(cpid) ? mapDel(active, cpid) : active));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperStop")) {
    const replyTo = __xar_msg.replyTo;
    {
      const pending = acr_ws__wsReaperKillAll(active, mapKeys(active), acr_ws__makeWspendingdowns(new Map(), new Map(), new Map()));
      acr_ws__wsReaperAwaitDowns(pending, (sysTimeNs() + 2000000000n));
    }
    send(replyTo, AcrWs__WsReaperStopped(reaperSelf));
    return sym("stopped");
  }
  return acr_ws__wsReaperLoop(handler, opts, reaperSelf, active);
}

/** Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper. */
// local
/** @param {bigint} lfd @param {Pid<AcrWs__WsReaperMsg>} reaper @param {bigint} pollMs @caps (!io !actors) @returns {string} */
function acr_ws__wsAcceptLoop(lfd, reaper, pollMs) {
  const cfd = net.acrTcpAcceptOpt(lfd, pollMs);
  if ((!(cfd === null))) {
    send(reaper, AcrWs__WsReaperAccept(cfd));
  }
  return acr_ws__wsAcceptLoop(lfd, reaper, pollMs);
}

/**
 * Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
 * Return the server handle, or nil if the port cannot be bound.
 */
// macro
function acr_ws__wsServeListener(port, opts, child, reaperExpr) {
  return [sym("let"), [[sym("lp"), [sym("net/acr-tcp-listen-opt"), port]]], [sym("if"), [sym("null"), sym("lp")], null, [sym("let*"), [[sym("lfd"), [sym("car"), sym("lp")]], [sym("bound-port"), [sym("cdr"), sym("lp")]], [sym("poll-ms"), [sym("wsopts-accept-poll-ms"), opts]], [sym("reaper"), reaperExpr], [sym("specs"), [sym("list"), [sym("sup/acr-child-spec"), child, [sym("lambda"), null, [sym("ws-accept-loop"), sym("lfd"), sym("reaper"), sym("poll-ms")]]]]], [[sym("sup-pid"), [sym("pid"), sym("sup/supctl")]], [sym("sup/start-supervisor-typed-opts"), [sym("quote"), sym("one-for-one")], sym("specs"), 100n, 60n]], [sym("_ready"), [sym("recv-match"), [[sym("list"), [sym("quote"), sym("sup-ready")], sym("p"), sym("_")], sym(":when"), [sym("equal"), sym("p"), sym("sup-pid")], [sym("quote"), sym("ok")]], [[sym(":after"), 5000n], [sym("quote"), sym("timeout")]]]]], [sym("make-wsserver"), sym("lfd"), sym("bound-port"), sym("sup-pid"), sym("reaper")]]]];
}

/** Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts. */
/** @template R @param {bigint} port @param {((a0: AcrWs__WsConn) => R)} handler @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors !e) @returns {(AcrWs__WsServer | null)} */
function acr_ws__acrWsServeOpts(port, handler, opts) {
  return acr_ws__wsServeListener(port, opts, sym("ws-listener"), spawn(
    (() => {
      return acr_ws__wsReaperLoop(handler, opts, self(), new Map());
    }),
    null
  ));
}

/** Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts. */
/** @template R @param {bigint} port @param {((a0: AcrWs__WsConn) => R)} handler @caps (!io !fs-ro !actors !e) @returns {(AcrWs__WsServer | null)} */
function acr_ws__acrWsServe(port, handler) {
  return acr_ws__acrWsServeOpts(port, handler, acr_ws__acrWsDefaultOpts());
}

/** Return the bound TCP port number of a running WebSocket server. */
/** @param {AcrWs__WsServer} srv @returns {bigint} */
function acr_ws__acrWsPort(srv) {
  return acr_ws__wsserverPort(srv);
}

/** Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper. */
/** @param {AcrWs__WsServer} srv @caps (!io !actors) @returns {boolean} */
function acr_ws__acrWsStop(srv) {
  const supPid = acr_ws__wsserverSup(srv);
  const lfd = acr_ws__wsserverLfd(srv);
  const reaper = acr_ws__wsserverReaper(srv);
  const me = self();
  send(supPid, cons(sym("stop"), cons(me, null)));
  net.acrTcpClose(lfd);
  {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      sym("timeout");
    } else {
      const __xar_m = __xar_msg[1];
      if (((isPair(__xar_m) && (head(__xar_m) === sym("sup-stopped")) && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null))) &&
        ((p) => al_equal(p, supPid))(head(tail(__xar_m))))) {
        const p = head(tail(__xar_m));
        sym("ok");
      }
    }
  }
  send(reaper, AcrWs__WsReaperStop(me));
  {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      sym("timeout");
    } else {
      const __xar_m = __xar_msg[1];
      if (((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReaperStopped") &&
        ((p) => al_equal(p, reaper))(__xar_m.from))) {
        const p = __xar_m.from;
        sym("ok");
      }
    }
  }
  return true;
}

/** Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state. */
/** @typedef {{ _tag: "AcrWs__WssTlsHdrOk", tconn: tls.Tlsconnection, block: string, rest: string } | { _tag: "AcrWs__WssTlsHdrErr", tconn: tls.Tlsconnection, tag: string, detail: string }} AcrWs__WssTlsHdr */
/** @param {tls.Tlsconnection} tconn @param {string} block @param {string} rest @returns {AcrWs__WssTlsHdr} */
function AcrWs__WssTlsHdrOk(tconn, block, rest) { return { _tag: "AcrWs__WssTlsHdrOk", tconn, block, rest }; }
/** @param {tls.Tlsconnection} tconn @param {string} tag @param {string} detail @returns {AcrWs__WssTlsHdr} */
function AcrWs__WssTlsHdrErr(tconn, tag, detail) { return { _tag: "AcrWs__WssTlsHdrErr", tconn, tag, detail }; }

/**
 * Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
 * a complete frame and the bytes it used, or a protocol error with its close code.
 */
/** @typedef {{ tag: "AcrWs__WssParseNeed", need: bigint } | { tag: "AcrWs__WssParseFrame", fin: boolean, opcode: bigint, payload: string, used: bigint } | { tag: "AcrWs__WssParseErr", code: bigint, detail: string }} AcrWs__WssParse */
/** @param {bigint} need @returns {AcrWs__WssParse} */
function AcrWs__WssParseNeed(need) { return { tag: "AcrWs__WssParseNeed", need }; }
/** @param {boolean} fin @param {bigint} opcode @param {string} payload @param {bigint} used @returns {AcrWs__WssParse} */
function AcrWs__WssParseFrame(fin, opcode, payload, used) { return { tag: "AcrWs__WssParseFrame", fin, opcode, payload, used }; }
/** @param {bigint} code @param {string} detail @returns {AcrWs__WssParse} */
function AcrWs__WssParseErr(code, detail) { return { tag: "AcrWs__WssParseErr", code, detail }; }

/** Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks. */
/** @typedef {{ tag: "AcrWs__WssPumpCredit", n: bigint }} AcrWs__WssPumpCmd */
/** @param {bigint} n @returns {AcrWs__WssPumpCmd} */
function AcrWs__WssPumpCredit(n) { return { tag: "AcrWs__WssPumpCredit", n }; }

/**
 * WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
 * count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
 * auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
 */
class AcrWs__WssRd {
  constructor(buf, off, pend, pendLen, need, fragOp, fragLen, fragParts, fragCount, eof, closed, pongOut, pongPend) {
    this.buf = buf;
    this.off = off;
    this.pend = pend;
    this.pendLen = pendLen;
    this.need = need;
    this.fragOp = fragOp;
    this.fragLen = fragLen;
    this.fragParts = fragParts;
    this.fragCount = fragCount;
    this.eof = eof;
    this.closed = closed;
    this.pongOut = pongOut;
    this.pongPend = pongPend;
    Object.freeze(this);
  }
}

/** One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF). */
class AcrWs__WssRdOut {
  constructor(st, msg) {
    this.st = st;
    this.msg = msg;
    Object.freeze(this);
  }
}

/** Extract the underlying TCP socket descriptor from a TLSConnection. */
// local
/** @param {tls.Tlsconnection} conn @returns {bigint} */
function acr_ws__wssTlsFd(conn) {
  const __xar_m = conn;
  if (false) {
    return f;
  }
  return null;
}

/** Write complete plaintext data through TLS, returning the updated connection or nil (socket closed). */
// local
/** @param {tls.Tlsconnection} conn @param {string} data @caps !io @returns {(tls.Tlsconnection | null)} */
function acr_ws__wssTlsWriteAll(conn, data) {
  return tls.acrTlsWrite(conn, data);
}

/** Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired). */
// local
/** @param {bigint} deadlineNs @caps !io @returns {bigint} */
function acr_ws__wssMsLeft(deadlineNs) {
  const left = al_wrap((deadlineNs - sysTimeNs()));
  if ((left <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
  }
}

/** Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout. */
// local
/** @param {bigint} timeoutMs @caps !io @returns {bigint} */
function acr_ws__wssDeadline(timeoutMs) {
  if ((timeoutMs < 0n)) {
    return -1n;
  } else {
    const now = sysTimeNs();
    const maxMs = al_wrap(al_div(al_wrap((1152921504606846975n - now)), 1000000n));
    if ((timeoutMs > maxMs)) {
      return -1n;
    } else {
      return al_wrap((now + al_wrap((timeoutMs * 1000000n))));
    }
  }
}

/** Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes. */
// local
/** @param {tls.Tlsconnection} conn @param {string} full @param {bigint} idx @param {bigint} maxBytes @returns {AcrWs__WssTlsHdr} */
function acr_ws__wssTlsHdrSplit(conn, full, idx, maxBytes) {
  if ((idx > maxBytes)) {
    return AcrWs__WssTlsHdrErr(conn, sym("too-large"), "header too large");
  } else {
    const after = al_wrap((idx + 4n));
    const flen = al_len(full);
    return AcrWs__WssTlsHdrOk(conn, al_sub(full, 0n, idx), ((after === flen) ? "" : al_sub(full, after, flen)));
  }
}

/**
 * O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
 * for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
 */
// local
/** @param {tls.Tlsconnection} conn @param {readonly string[]} parts @param {bigint} total @param {string} tail_2 @param {bigint} maxBytes @param {bigint} deadlineNs @param {bigint} emptyBudget @caps !io @returns {AcrWs__WssTlsHdr} */
function acr_ws__wssTlsHdrGather(conn, parts, total, tail_2, maxBytes, deadlineNs, emptyBudget) {
  if ((total >= al_wrap((maxBytes + 4n)))) {
    return AcrWs__WssTlsHdrErr(conn, sym("too-large"), "header too large");
  } else {
    const ms = acr_ws__wsHdrMsLeft(deadlineNs);
    if ((ms === 0n)) {
      return AcrWs__WssTlsHdrErr(conn, sym("timeout"), "header read timeout");
    } else {
      const rd = tls.acrTlsRead(conn, ms);
      if ((rd === null)) {
        return AcrWs__WssTlsHdrErr(conn, sym("eof"), "tls read failed");
      } else if ((!stringp(tail(rd)))) {
        return AcrWs__WssTlsHdrErr(head(rd), sym("eof"), "unexpected eof in headers");
      } else if ((al_len(tail(rd)) === 0n)) {
        if ((emptyBudget <= 0n)) {
          return AcrWs__WssTlsHdrErr(head(rd), sym("eof"), "empty record flood");
        } else {
          return acr_ws__wssTlsHdrGather(head(rd), parts, total, tail_2, maxBytes, deadlineNs, al_wrap((emptyBudget - 1n)));
        }
      } else {
        const data = tail(rd);
        const probe = ((al_len(tail_2) === 0n) ? data : (tail_2 + data));
        const k = stringFind(probe, "\r\n\r\n", 0n);
        const nextParts = cons(data, parts);
        const nextTotal = al_wrap((total + al_len(data)));
        if ((k >= 0n)) {
          return acr_ws__wssTlsHdrSplit(head(rd), acr_ws__wsJoinChunks(nextParts), al_wrap((al_wrap((total - al_len(tail_2))) + k)), maxBytes);
        } else {
          return acr_ws__wssTlsHdrGather(head(rd), nextParts, nextTotal, acr_ws__wsTail(probe, 3n), maxBytes, deadlineNs, 32n);
        }
      }
    }
  }
}

/**
 * Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
 * A nil TLS read is terminal, so every error returns the latest state for the caller to close.
 */
// local
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} maxBytes @param {bigint} deadlineNs @param {bigint} scanFrom @param {bigint} emptyBudget @caps !io @returns {AcrWs__WssTlsHdr} */
function acr_ws__wssTlsReadHttpHdr(conn, buf, maxBytes, deadlineNs, scanFrom, emptyBudget) {
  const blen = al_len(buf);
  const idx = ((blen === 0n) ? -1n : stringFind(buf, "\r\n\r\n", scanFrom));
  if ((idx >= 0n)) {
    return acr_ws__wssTlsHdrSplit(conn, buf, idx, maxBytes);
  } else if ((blen >= al_wrap((maxBytes + 4n)))) {
    return AcrWs__WssTlsHdrErr(conn, sym("too-large"), "header too large");
  } else {
    return acr_ws__wssTlsHdrGather(conn, ((blen === 0n) ? null : [buf]), blen, acr_ws__wsTail(buf, 3n), maxBytes, deadlineNs, emptyBudget);
  }
}

/**
 * Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
 * Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
 */
// local
/** @param {string} buf @param {bigint} off @param {bigint} n @param {boolean} fin @param {bigint} opcode @param {boolean} masked @param {bigint} hlen @param {bigint} plen @returns {AcrWs__WssParse} */
function acr_ws__wssParseBody(buf, off, n, fin, opcode, masked, hlen, plen) {
  const hdr = al_wrap((hlen + (al_truthy(masked) ? 4n : 0n)));
  const fxMax = 1152921504606846975n;
  if (((n < hdr) || (plen > al_wrap((n - hdr))))) {
    return AcrWs__WssParseNeed(((plen > al_wrap((fxMax - hdr))) ? fxMax : al_wrap((hdr + plen))));
  } else {
    const pstart = al_wrap((off + hdr));
    return AcrWs__WssParseFrame(
      fin,
      opcode,
      (
        al_truthy(masked)
          ? wire.wsUnmask(buf, pstart, plen, al_wrap((off + hlen)))
          : al_sub(buf, pstart, al_wrap((pstart + plen)))
      ),
      al_wrap((hdr + plen))
    );
  }
}

/**
 * Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
 * mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
 */
// local
/** @param {string} buf @param {bigint} off @param {boolean} isClient @param {bigint} maxFrameBytes @returns {AcrWs__WssParse} */
function acr_ws__wssParseFrame(buf, off, isClient, maxFrameBytes) {
  const n = al_wrap((al_len(buf) - off));
  if ((n < 2n)) {
    return AcrWs__WssParseNeed(2n);
  } else {
    const b0 = al_at(buf, off);
    const b1 = al_at(buf, al_wrap((off + 1n)));
    const fin = al_bool((!((b0 & 128n) === 0n)));
    const rsv = (b0 & 112n);
    const opcode = (b0 & 15n);
    const masked = al_bool((!((b1 & 128n) === 0n)));
    const len7 = (b1 & 127n);
    const isCtrl = al_bool((opcode >= 8n));
    const hlen = ((len7 === 126n) ? 4n : ((len7 === 127n) ? 10n : 2n));
    if ((!(rsv === 0n))) {
      return AcrWs__WssParseErr(1002n, "non-zero RSV bits");
    } else if ((!al_truthy(wire.wsValidOpcodeP(opcode)))) {
      return AcrWs__WssParseErr(1002n, "unsupported opcode");
    } else if ((al_truthy(isCtrl) && (!al_truthy(fin)))) {
      return AcrWs__WssParseErr(1002n, "fragmented control frame");
    } else if ((al_truthy(isCtrl) && (len7 > 125n))) {
      return AcrWs__WssParseErr(1002n, "control frame payload > 125");
    } else if (((!al_truthy(isClient)) && (!al_truthy(masked)))) {
      return AcrWs__WssParseErr(1002n, "unmasked client frame");
    } else if ((al_truthy(isClient) && al_truthy(masked))) {
      return AcrWs__WssParseErr(1002n, "masked server frame");
    } else if ((len7 <= 125n)) {
      if ((len7 > maxFrameBytes)) {
        return AcrWs__WssParseErr(1009n, "frame exceeds max-frame-bytes");
      } else {
        return acr_ws__wssParseBody(buf, off, n, fin, opcode, masked, 2n, len7);
      }
    } else if ((n < hlen)) {
      return AcrWs__WssParseNeed(hlen);
    } else if ((len7 === 126n)) {
      const plen = wire.u16BeAt(buf, al_wrap((off + 2n)));
      if ((plen < 126n)) {
        return AcrWs__WssParseErr(1002n, "non-minimal 16-bit payload length");
      } else if ((plen > maxFrameBytes)) {
        return AcrWs__WssParseErr(1009n, "frame exceeds max-frame-bytes");
      } else {
        return acr_ws__wssParseBody(buf, off, n, fin, opcode, masked, 4n, plen);
      }
    } else {
      const hi = wire.u32BeAt(buf, al_wrap((off + 2n)));
      const lo = wire.u32BeAt(buf, al_wrap((off + 6n)));
      const maxHi = (maxFrameBytes >> 32n);
      const maxLo = (maxFrameBytes & 4294967295n);
      if ((!((hi & 2147483648n) === 0n))) {
        return AcrWs__WssParseErr(1002n, "64-bit payload length has MSB set");
      } else if (((hi === 0n) && (lo < 65536n))) {
        return AcrWs__WssParseErr(1002n, "non-minimal 64-bit payload length");
      } else if (((hi > maxHi) || ((hi === maxHi) && (lo > maxLo)))) {
        return AcrWs__WssParseErr(1009n, "frame exceeds max-frame-bytes");
      } else {
        return acr_ws__wssParseBody(buf, off, n, fin, opcode, masked, 10n, (al_wrap((hi << 32n)) | lo));
      }
    }
  }
}

/** Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://. */
// local
/** @returns {bigint} */
function acr_ws__wssMaxFragments() {
  return 65536n;
}

/** Plaintext chunks the pump may forward before it must wait for reader credit. */
// local
/** @returns {bigint} */
function acr_ws__wssPumpWindow() {
  return 16n;
}

/** Fresh reader state holding the plaintext left over from the HTTP upgrade. */
// local
/** @param {string} leftover @returns {AcrWs__WssRd} */
function acr_ws__wssRdInit(leftover) {
  return acr_ws__makeWssrd(leftover, 0n, null, 0n, 2n, 0n, 0n, null, 0n, null, null, null, null);
}

/**
 * Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
 * read from st through its accessor, in declaration order.
 */
// macro
function acr_ws__wssrdCopy(st, ...kvs) {
  const defaults = [
    cons(sym("buf"), [sym("wssrd-buf"), st]),
    cons(sym("off"), [sym("wssrd-off"), st]),
    cons(sym("pend"), [sym("wssrd-pend"), st]),
    cons(sym("pend-len"), [sym("wssrd-pend-len"), st]),
    cons(sym("need"), [sym("wssrd-need"), st]),
    cons(sym("frag-op"), [sym("wssrd-frag-op"), st]),
    cons(sym("frag-len"), [sym("wssrd-frag-len"), st]),
    cons(sym("frag-parts"), [sym("wssrd-frag-parts"), st]),
    cons(sym("frag-count"), [sym("wssrd-frag-count"), st]),
    cons(sym("eof"), [sym("wssrd-eof"), st]),
    cons(sym("closed"), [sym("wssrd-closed"), st]),
    cons(sym("pong-out"), [sym("wssrd-pong-out"), st]),
    cons(sym("pong-pend"), [sym("wssrd-pong-pend"), st])
  ];
  const find = ((self, k, xs) => {
    if ((xs === null)) {
      return null;
    } else if (al_eq(head(xs), k)) {
      return xs;
    } else {
      return self(self, k, tail(tail(xs)));
    }
  });
  const fill = ((self, fields) => {
    if ((fields === null)) {
      return null;
    } else {
      const field = head(fields);
      const hit = find(find, head(field), kvs);
      return cons(((hit === null) ? tail(field) : head(tail(hit))), self(self, tail(fields)));
    }
  });
  return [sym("make-wssrd"), ...(fill(fill, defaults))];
}

/** Copy a reader state with new buffer position, need, and fragment state. */
// local
/** @param {AcrWs__WssRd} st @param {string} buf @param {bigint} off @param {bigint} need @param {bigint} fragOp @param {bigint} fragLen @param {readonly string[]} fragParts @param {bigint} fragCount @returns {AcrWs__WssRd} */
function acr_ws__wssRdWith(st, buf, off, need, fragOp, fragLen, fragParts, fragCount) {
  return acr_ws__wssrdCopy(st, buf, buf, off, off, need, need, fragOp, fragOp, fragLen, fragLen, fragParts, fragParts, fragCount, fragCount);
}

/** Terminal reader state: every buffer released and further reads answered with nil. */
// local
/** @param {AcrWs__WssRd} st @returns {AcrWs__WssRd} */
function acr_ws__wssRdClosed(st) {
  return acr_ws__makeWssrd("", 0n, null, 0n, 2n, 0n, 0n, null, 0n, true, true, null, null);
}

/** Join pending chunks onto the unread tail of buf in one copy. */
// local
/** @param {AcrWs__WssRd} st @returns {AcrWs__WssRd} */
function acr_ws__wssRdCompact(st) {
  const buf = acr_ws__wssrdBuf(st);
  const tail_2 = al_sub(buf, acr_ws__wssrdOff(st), al_len(buf));
  return acr_ws__wssrdCopy(st, buf, bytesConcat(cons(tail_2, reverse(acr_ws__wssrdPend(st)))), off, 0n, pend, null, pendLen, 0n);
}

/** Queue one plaintext chunk from the pump without copying the buffer. */
// local
/** @param {AcrWs__WssRd} st @param {string} chunk @returns {AcrWs__WssRd} */
function acr_ws__wssRdAddChunk(st, chunk) {
  return acr_ws__wssrdCopy(st, pend, cons(chunk, acr_ws__wssrdPend(st)), pendLen, al_wrap((acr_ws__wssrdPendLen(st) + al_len(chunk))));
}

/** Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error). */
// local
/** @param {AcrWs__WssRd} st @returns {AcrWs__WssRd} */
function acr_ws__wssRdSetEof(st) {
  return acr_ws__wssrdCopy(st, eof, true);
}

/** Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload). */
// local
/** @param {AcrWs__WssRd} st @param {boolean} out @param {(string | null)} pending @returns {AcrWs__WssRd} */
function acr_ws__wssRdPong(st, out, pending) {
  return acr_ws__wssrdCopy(st, pongOut, out, pongPend, pending);
}

/**
 * Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
 * stretch a receive past its deadline; the acknowledgement comes back to this reader.
 */
// local
/** @param {Pid<AcrWs__WsWriterCmd>} writer @param {bigint} opcode @param {string} payload @caps !actors @returns {boolean} */
function acr_ws__wssPostFrame(writer, opcode, payload) {
  const me = self();
  return send(writer, AcrWs__WsWriteFrame(me, opcode, true, payload));
}

/**
 * Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
 * latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
 * records on the writer or acknowledgements on this reader.
 */
// local
/** @param {AcrWs__WssRd} st @param {Pid<AcrWs__WsWriterCmd>} writer @param {string} payload @caps !actors @returns {AcrWs__WssRd} */
function acr_ws__wssRdQueuePong(st, writer, payload) {
  if (al_truthy(acr_ws__wssrdPongOut(st))) {
    return acr_ws__wssRdPong(st, true, payload);
  } else {
    acr_ws__wssPostFrame(writer, 10n, payload);
    return acr_ws__wssRdPong(st, true, null);
  }
}

/**
 * A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
 * or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
 */
// local
/** @param {AcrWs__WssRd} st @param {Pid<AcrWs__WsWriterCmd>} writer @caps !actors @returns {AcrWs__WssRd} */
function acr_ws__wssRdPongAcked(st, writer) {
  const pending = acr_ws__wssrdPongPend(st);
  if (al_truthy(acr_ws__wssrdClosed(st))) {
    return st;
  } else if ((pending === null)) {
    return acr_ws__wssRdPong(st, null, null);
  } else {
    acr_ws__wssPostFrame(writer, 10n, pending);
    return acr_ws__wssRdPong(st, true, null);
  }
}

/** Queue a Close frame (at most once per connection) on the writer, optionally closing the transport. */
// local
/** @param {Pid<AcrWs__WsWriterCmd>} writer @param {bigint} code @param {string} reason @param {boolean} shutdown @caps !actors @returns {boolean} */
function acr_ws__wssPostClose(writer, code, reason, shutdown) {
  const me = self();
  return send(writer, AcrWs__WsWriteClose(me, code, reason, shutdown));
}

/** Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message. */
// local
/** @param {Pid<AcrWs__WsWriterCmd>} writer @param {bigint} code @param {string} detail @caps !actors @returns {AcrWs__WssRdOut} */
function acr_ws__wssRdFail(writer, code, detail) {
  acr_ws__wssPostClose(writer, code, detail, null);
  return acr_ws__makeWssrdout(
    acr_ws__wssRdClosed(acr_ws__wssRdInit("")),
    acr_ws__makeWsmessage(sym("error"), detail, code)
  );
}

/** Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish. */
// local
/** @param {Pid<AcrWs__WsWriterCmd>} writer @param {string} payload @caps !actors @returns {AcrWs__WssRdOut} */
function acr_ws__wssRdCloseFrame(writer, payload) {
  const plen = al_len(payload);
  const done = acr_ws__wssRdClosed(acr_ws__wssRdInit(""));
  if ((plen === 0n)) {
    acr_ws__wssPostClose(writer, 0n, "", null);
    return acr_ws__makeWssrdout(done, acr_ws__makeWsmessage(sym("close"), "", 1005n));
  } else if ((plen === 1n)) {
    return acr_ws__wssRdFail(writer, 1002n, "invalid close payload length");
  } else {
    const code = wire.u16BeAt(payload, 0n);
    const reason = ((plen > 2n) ? al_sub(payload, 2n, plen) : "");
    if ((!al_truthy(wire.wsValidCloseCodeP(code)))) {
      return acr_ws__wssRdFail(writer, 1002n, "invalid close status code");
    } else if ((!al_truthy(wire.wsValidUtf8P(reason)))) {
      return acr_ws__wssRdFail(writer, 1007n, "invalid UTF-8 in close reason");
    } else {
      acr_ws__wssPostClose(writer, code, reason, null);
      return acr_ws__makeWssrdout(done, acr_ws__makeWsmessage(sym("close"), reason, code));
    }
  }
}

/** True when a non-negative WSS deadline has elapsed. */
// local
/** @param {bigint} deadlineNs @caps !io @returns {boolean} */
function acr_ws__wssDeadlineExpiredP(deadlineNs) {
  return (al_bool((deadlineNs >= 0n)) && al_bool((acr_ws__wssMsLeft(deadlineNs) === 0n)));
}

/**
 * Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
 * pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
 * writer acknowledgement; on timeout the state is returned with a nil message.
 */
// local
/** @param {AcrWs__WssRd} st @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @param {bigint} deadlineNs @caps (!io !actors) @returns {AcrWs__WssRdOut} */
function acr_ws__wssRdWait(st, isClient, maxFrameBytes, writer, pump, deadlineNs) {
  const ms = ((deadlineNs < 0n) ? -1n : acr_ws__wssMsLeft(deadlineNs));
  if ((ms < 0n)) {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaderPumpData")) {
      const chunk = __xar_msg.chunk;
      if ((pump === null)) {
        null;
      } else {
        send(pump, AcrWs__WssPumpCredit(1n));
      }
      return acr_ws__wssRdNext(acr_ws__wssRdAddChunk(st, chunk), isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaderPumpEof")) {
      return acr_ws__wssRdNext(acr_ws__wssRdSetEof(st), isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteAck")) {
      return acr_ws__wssRdWait(acr_ws__wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
    return null;
  } else {
    const __xar_msg = recvTimeout(ms); // recv-match
    if (__xar_msg === null) {
      return acr_ws__makeWssrdout(st, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReaderPumpData")) {
        const chunk = __xar_m.chunk;
        if ((pump === null)) {
          null;
        } else {
          send(pump, AcrWs__WssPumpCredit(1n));
        }
        return acr_ws__wssRdNext(acr_ws__wssRdAddChunk(st, chunk), isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsReaderPumpEof")) {
        return acr_ws__wssRdNext(acr_ws__wssRdSetEof(st), isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteAck")) {
        return acr_ws__wssRdWait(acr_ws__wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
      return null;
    }
  }
}

/**
 * Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
 * finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
 */
// local
/** @param {AcrWs__WssRd} st @param {boolean} fin @param {bigint} opcode @param {string} payload @param {bigint} used @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @param {bigint} deadlineNs @caps (!io !actors) @returns {AcrWs__WssRdOut} */
function acr_ws__wssRdFrame(st, fin, opcode, payload, used, isClient, maxFrameBytes, writer, pump, deadlineNs) {
  const fragOp = acr_ws__wssrdFragOp(st);
  const fragLen = acr_ws__wssrdFragLen(st);
  const parts = acr_ws__wssrdFragParts(st);
  const fcount = acr_ws__wssrdFragCount(st);
  const buf = acr_ws__wssrdBuf(st);
  const off1 = al_wrap((acr_ws__wssrdOff(st) + used));
  const plen = al_len(payload);
  if ((opcode === 9n)) {
    const st1 = acr_ws__wssRdQueuePong(acr_ws__wssRdWith(st, buf, off1, 2n, fragOp, fragLen, parts, fcount), writer, payload);
    if (al_truthy(acr_ws__wssDeadlineExpiredP(deadlineNs))) {
      return acr_ws__makeWssrdout(st1, null);
    } else {
      return acr_ws__wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
  } else if ((opcode === 10n)) {
    const st1 = acr_ws__wssRdWith(st, buf, off1, 2n, fragOp, fragLen, parts, fcount);
    if ((fragOp > 0n)) {
      if (al_truthy(acr_ws__wssDeadlineExpiredP(deadlineNs))) {
        return acr_ws__makeWssrdout(st1, null);
      } else {
        return acr_ws__wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
    } else {
      return acr_ws__makeWssrdout(st1, acr_ws__makeWsmessage(sym("pong"), payload, 0n));
    }
  } else if ((opcode === 8n)) {
    return acr_ws__wssRdCloseFrame(writer, payload);
  } else if ((opcode === 0n)) {
    if ((fragOp === 0n)) {
      return acr_ws__wssRdFail(writer, 1002n, "unexpected continuation frame");
    } else if ((plen > al_wrap((maxFrameBytes - fragLen)))) {
      return acr_ws__wssRdFail(writer, 1009n, "fragmented message exceeds max-frame-bytes");
    } else if ((fcount >= acr_ws__wssMaxFragments())) {
      return acr_ws__wssRdFail(writer, 1009n, "fragmented message has too many frames");
    } else if (al_truthy(fin)) {
      const full = bytesConcat(reverse(((plen === 0n) ? parts : cons(payload, parts))));
      if (((fragOp === 1n) && (!al_truthy(wire.wsValidUtf8P(full))))) {
        return acr_ws__wssRdFail(writer, 1007n, "invalid UTF-8 in text message");
      } else {
        return acr_ws__makeWssrdout(
          acr_ws__wssRdWith(st, buf, off1, 2n, 0n, 0n, null, 0n),
          acr_ws__makeWsmessage(((fragOp === 1n) ? sym("text") : sym("binary")), full, 0n)
        );
      }
    } else {
      const st1 = acr_ws__wssRdWith(st, buf, off1, 2n, fragOp, al_wrap((fragLen + plen)), ((plen === 0n) ? parts : cons(payload, parts)), al_wrap((fcount + 1n)));
      if (al_truthy(acr_ws__wssDeadlineExpiredP(deadlineNs))) {
        return acr_ws__makeWssrdout(st1, null);
      } else {
        return acr_ws__wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
    }
  } else if ((fragOp > 0n)) {
    return acr_ws__wssRdFail(writer, 1002n, "data frame interleaved in fragmented message");
  } else if (al_truthy(fin)) {
    if (((opcode === 1n) && (!al_truthy(wire.wsValidUtf8P(payload))))) {
      return acr_ws__wssRdFail(writer, 1007n, "invalid UTF-8 in text frame");
    } else {
      return acr_ws__makeWssrdout(
        acr_ws__wssRdWith(st, buf, off1, 2n, 0n, 0n, null, 0n),
        acr_ws__makeWsmessage(((opcode === 1n) ? sym("text") : sym("binary")), payload, 0n)
      );
    }
  } else {
    const st1 = acr_ws__wssRdWith(st, buf, off1, 2n, opcode, plen, ((plen === 0n) ? null : [payload]), 1n);
    if (al_truthy(acr_ws__wssDeadlineExpiredP(deadlineNs))) {
      return acr_ws__makeWssrdout(st1, null);
    } else {
      return acr_ws__wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
  }
}

/**
 * Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
 * Pending chunks are joined only once enough bytes for the next parse step have arrived.
 */
// local
/** @param {AcrWs__WssRd} st @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @param {bigint} deadlineNs @caps (!io !actors) @returns {AcrWs__WssRdOut} */
function acr_ws__wssRdNext(st, isClient, maxFrameBytes, writer, pump, deadlineNs) {
  const avail = al_wrap((al_wrap((al_len(acr_ws__wssrdBuf(st)) - acr_ws__wssrdOff(st))) + acr_ws__wssrdPendLen(st)));
  if (al_truthy(acr_ws__wssrdClosed(st))) {
    return acr_ws__makeWssrdout(st, null);
  } else if (((!(acr_ws__wssrdPend(st) === null)) && (avail >= acr_ws__wssrdNeed(st)))) {
    return acr_ws__wssRdNext(acr_ws__wssRdCompact(st), isClient, maxFrameBytes, writer, pump, deadlineNs);
  } else {
    const __xar_m = acr_ws__wssParseFrame(acr_ws__wssrdBuf(st), acr_ws__wssrdOff(st), isClient, maxFrameBytes);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssParseErr")) {
      const code = __xar_m.code;
      const detail = __xar_m.detail;
      return acr_ws__wssRdFail(writer, code, detail);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssParseFrame")) {
      const fin = __xar_m.fin;
      const opcode = __xar_m.opcode;
      const payload = __xar_m.payload;
      const used = __xar_m.used;
      return acr_ws__wssRdFrame(st, fin, opcode, payload, used, isClient, maxFrameBytes, writer, pump, deadlineNs);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssParseNeed")) {
      const k = __xar_m.need;
      const st1 = acr_ws__wssRdWith(st, acr_ws__wssrdBuf(st), acr_ws__wssrdOff(st), k, acr_ws__wssrdFragOp(st), acr_ws__wssrdFragLen(st), acr_ws__wssrdFragParts(st), acr_ws__wssrdFragCount(st));
      if (((!(acr_ws__wssrdPend(st) === null)) && (avail >= k))) {
        return acr_ws__wssRdNext(acr_ws__wssRdCompact(st1), isClient, maxFrameBytes, writer, pump, deadlineNs);
      } else if (al_truthy(acr_ws__wssrdEof(st))) {
        return acr_ws__makeWssrdout(acr_ws__wssRdClosed(st), null);
      } else {
        return acr_ws__wssRdWait(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
      }
    }
    return null;
  }
}

/**
 * After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
 * peer's Close, a protocol error, EOF, or the shared deadline.
 */
// local
/** @param {AcrWs__WssRd} st @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @param {bigint} deadlineNs @caps (!io !actors) @returns {(AcrWs__WsMessage | null)} */
function acr_ws__wssRdDrain(st, isClient, maxFrameBytes, writer, pump, deadlineNs) {
  const out = acr_ws__wssRdNext(st, isClient, maxFrameBytes, writer, pump, deadlineNs);
  const msg = acr_ws__wssrdoutMsg(out);
  const st1 = acr_ws__wssrdoutSt(out);
  if (((msg === null) || al_truthy(acr_ws__wssrdClosed(st1)))) {
    return msg;
  } else if ((al_eq(acr_ws__wsmessageKind(msg), sym("close")) ||
    al_eq(acr_ws__wsmessageKind(msg), sym("error")))) {
    return msg;
  } else {
    return acr_ws__wssRdDrain(st1, isClient, maxFrameBytes, writer, pump, deadlineNs);
  }
}

/**
 * Collect returned credits without blocking, then block for credit while the window is full; a dead
 * reader never returns credit, but its link then kills the pump.
 */
// local
/** @param {bigint} inflight @caps !actors @returns {bigint} */
function acr_ws__wssPumpCredits(inflight) {
  if ((inflight >= acr_ws__wssPumpWindow())) {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WssPumpCredit")) {
      const n = __xar_msg.n;
      return acr_ws__wssPumpCredits(al_wrap((inflight - n)));
    }
    return null;
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return inflight;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WssPumpCredit")) {
        const n = __xar_m.n;
        return acr_ws__wssPumpCredits(al_wrap((inflight - n)));
      }
      return null;
    }
  }
}

/** Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data. */
// local
/** @param {tls.Tlsconnection} conn @param {Pid<AcrWs__WsReaderCmd>} reader @param {Pid<AcrWs__WsWriterCmd>} writer @param {bigint} inflight @caps (!io !actors) @returns {string} */
function acr_ws__wssPumpLoop(conn, reader, writer, inflight) {
  const credit = acr_ws__wssPumpCredits(inflight);
  const rd = tls.acrTlsReadDuplex(
    conn,
    -1n,
    (() => {
      send(writer, AcrWs__WsWriteKeyUpdate());
      return true;
    })
  );
  if ((rd === null)) {
    send(reader, AcrWs__WsReaderPumpEof());
    return sym("tls-error");
  } else if ((!stringp(tail(rd)))) {
    send(reader, AcrWs__WsReaderPumpEof());
    return sym("close-notify");
  } else {
    const c1 = head(rd);
    const chunk = tail(rd);
    if ((al_len(chunk) === 0n)) {
      return acr_ws__wssPumpLoop(c1, reader, writer, credit);
    } else {
      send(reader, AcrWs__WsReaderPumpData(chunk));
      return acr_ws__wssPumpLoop(c1, reader, writer, al_wrap((credit + 1n)));
    }
  }
}

/** Prioritize already authenticated KeyUpdate requests over a queued application frame. */
// local
/** @param {(tls.Tlsconnection | null)} c @caps (!io !actors) @returns {(tls.Tlsconnection | null)} */
function acr_ws__wssWriteReady(c) {
  if ((c === null)) {
    return null;
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return c;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrWs__WsWriteKeyUpdate")) {
        return acr_ws__wssWriteReady(tls.acrTlsKeyUpdate(c, null));
      }
      return null;
    }
  }
}

/**
 * Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
 * also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
 */
// local
/** @param {(tls.Tlsconnection | null)} conn @param {boolean} isClient @param {boolean} closeSent @param {boolean} connClosed @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {string} */
function acr_ws__wssWriterLoop(conn, isClient, closeSent, connClosed, owner) {
  const wself = self();
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (((!(owner === null)) && al_equal(p, owner))) {
      if ((al_eq(reason, sym("normal")) && (!al_truthy(connClosed)) && (!(conn === null)))) {
        tls.acrTlsClose(conn);
      }
      return sym("owner-down");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteFrame")) {
    const replyTo = __xar_msg.replyTo;
    const opcode = __xar_msg.opcode;
    const fin = __xar_msg.fin;
    const payload = __xar_msg.payload;
    if ((al_truthy(closeSent) || al_truthy(connClosed) || (conn === null))) {
      send(replyTo, AcrWs__WsWriteAck(wself, null, true));
      return acr_ws__wssWriterLoop(conn, isClient, closeSent, connClosed, owner);
    } else {
      const mask4 = (al_truthy(isClient) ? acr_ws__acrWsRandBytes(4n) : "");
      const wire_2 = wire.encodeWsFrame(opcode, fin, isClient, mask4, payload);
      const ready = acr_ws__wssWriteReady(conn);
      const c1 = ((ready === null) ? null : acr_ws__wssTlsWriteAll(ready, wire_2));
      const ok = al_bool((!(c1 === null)));
      send(replyTo, AcrWs__WsWriteAck(wself, ok, null));
      return acr_ws__wssWriterLoop((al_truthy(ok) ? c1 : conn), isClient, closeSent, al_bool((!al_truthy(ok))), owner);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteKeyUpdate")) {
    if ((al_truthy(connClosed) || (conn === null))) {
      return acr_ws__wssWriterLoop(conn, isClient, closeSent, connClosed, owner);
    } else {
      const c1 = tls.acrTlsKeyUpdate(conn, null);
      return acr_ws__wssWriterLoop(((c1 === null) ? conn : c1), isClient, closeSent, al_bool((c1 === null)), owner);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteClose")) {
    const replyTo = __xar_msg.replyTo;
    const code = __xar_msg.code;
    const reason = __xar_msg.reason;
    const shutdownFd = __xar_msg.shutdownFd;
    const already = closeSent;
    const c1 = (
      (al_truthy(closeSent) || al_truthy(connClosed) || (conn === null))
        ? conn
        : (() => {
          const payload = wire.encodeClosePayload(code, reason);
          const mask4 = (al_truthy(isClient) ? acr_ws__acrWsRandBytes(4n) : "");
          const wire_2 = wire.encodeWsFrame(8n, true, isClient, mask4, payload);
          const ready = acr_ws__wssWriteReady(conn);
          if ((ready === null)) {
            return null;
          } else {
            return acr_ws__wssTlsWriteAll(ready, wire_2);
          }
        })()
    );
    const ok = (
      al_truthy(closeSent)
        ? closeSent
        : (al_truthy(connClosed) ? connClosed : (al_bool((conn === null)) || al_bool((!(c1 === null)))))
    );
    const writeFailed = (
      al_bool((!al_truthy(closeSent))) &&
      (al_bool((!al_truthy(connClosed))) && (al_bool((!(conn === null))) && al_bool((c1 === null))))
    );
    const alreadyClosed = (al_truthy(connClosed) ? connClosed : writeFailed);
    const _cl = (
      (al_truthy(shutdownFd) && (!al_truthy(alreadyClosed)) && (!(c1 === null)))
        ? tls.acrTlsClose(c1)
        : null
    );
    const nextClosed = (al_truthy(alreadyClosed) ? alreadyClosed : shutdownFd);
    send(replyTo, AcrWs__WsWriteAck(wself, ok, already));
    return acr_ws__wssWriterLoop(((c1 === null) ? conn : c1), isClient, true, nextClosed, owner);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriterStop")) {
    const replyTo = __xar_msg.replyTo;
    if (((!al_truthy(connClosed)) && (!(conn === null)))) {
      tls.acrTlsClose(conn);
    }
    send(replyTo, AcrWs__WsWriteAck(wself, true, true));
    return sym("stopped");
  }
  return acr_ws__wssWriterLoop(conn, isClient, closeSent, connClosed, owner);
}

/**
 * Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
 * briefly for its 'down so it is gone before the writer closes the socket.
 */
// local
/** @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @caps !actors @returns {boolean} */
function acr_ws__wssStopPump(pump) {
  if ((pump === null)) {
    return true;
  } else {
    sup.unlink(pump);
    monitor(pump);
    sup.exitActor(pump, sym("kill"));
    const __xar_msg = recvTimeout(1000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, pump)) {
          return true;
        }
      }
      return null;
    }
  }
}

/**
 * React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
 * connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
 */
// local
/** @param {boolean} isClient @param {Pid<AcrWs__WsWriterCmd>} writer @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps !actors @returns {boolean} */
function acr_ws__wssRdTerminal(isClient, writer, pump, owner) {
  acr_ws__wssStopPump(pump);
  if ((al_truthy(isClient) && (owner === null))) {
    return acr_ws__wssPostClose(writer, 0n, "", true);
  } else {
    return null;
  }
}

/**
 * Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
 * deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
 */
// local
/** @param {AcrWs__WssRd} st @param {boolean} isClient @param {bigint} maxFrameBytes @param {Pid<AcrWs__WsWriterCmd>} writer @param {(Pid<AcrWs__WssPumpCmd> | null)} pump @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !actors) @returns {string} */
function acr_ws__wssReaderLoop(st, isClient, maxFrameBytes, writer, pump, owner) {
  const rself = self();
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (((!(owner === null)) && al_equal(p, owner))) {
      acr_ws__wssStopPump(pump);
      return sym("owner-down");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReadMsg")) {
    const replyTo = __xar_msg.replyTo;
    const timeoutMs = __xar_msg.timeoutMs;
    const out = acr_ws__wssRdNext(st, isClient, maxFrameBytes, writer, pump, acr_ws__wssDeadline(timeoutMs));
    const st1 = acr_ws__wssrdoutSt(out);
    const nowClosed = (al_truthy(acr_ws__wssrdClosed(st1)) ? al_bool((!al_truthy(acr_ws__wssrdClosed(st)))) : null);
    if (al_truthy(nowClosed)) {
      acr_ws__wssRdTerminal(isClient, writer, pump, owner);
    }
    send(replyTo, AcrWs__WsReadAns(rself, acr_ws__wssrdoutMsg(out)));
    return acr_ws__wssReaderLoop(st1, isClient, maxFrameBytes, writer, (al_truthy(acr_ws__wssrdClosed(st1)) ? null : pump), owner);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaderDrainClose")) {
    const replyTo = __xar_msg.replyTo;
    const timeoutMs = __xar_msg.timeoutMs;
    const msg = (
      al_truthy(acr_ws__wssrdClosed(st))
        ? null
        : acr_ws__wssRdDrain(st, isClient, maxFrameBytes, writer, pump, acr_ws__wssDeadline(timeoutMs))
    );
    acr_ws__wssStopPump(pump);
    send(replyTo, AcrWs__WsReadAns(rself, msg));
    return sym("stopped");
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaderStop")) {
    const replyTo = __xar_msg.replyTo;
    acr_ws__wssStopPump(pump);
    send(replyTo, AcrWs__WsReadAns(rself, null));
    return sym("stopped");
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsWriteAck")) {
    return acr_ws__wssReaderLoop(acr_ws__wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, owner);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_ws__wssReaderLoop(st, isClient, maxFrameBytes, writer, pump, owner);
  }
  return null;
}

/** Give the writer only the sending capability and the linked pump only the receiving capability. */
// local
/** @param {tls.Tlsconnection} tx @param {tls.Tlsconnection} rx @param {boolean} isClient @param {AcrWs__WsOpts} opts @param {string} leftover @param {string} path @param {ReadonlyMap<string, string>} headers @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {AcrWs__WsConn} */
function acr_ws__wssStartOwned(tx, rx, isClient, opts, leftover, path, headers, owner) {
  const maxFb = acr_ws__wsoptsMaxFrameBytes(opts);
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const fd = acr_ws__wssTlsFd(tx);
  const writer = spawn(
    (() => {
      if ((!(owner === null))) {
        monitor(owner);
      }
      return acr_ws__wssWriterLoop(tx, isClient, null, null, owner);
    }),
    null
  );
  const reader = spawn(
    (() => {
      if ((!(owner === null))) {
        monitor(owner);
      }
      const rself = self();
      const pump = spawn(
        (() => {
          const __xar_msg = recv(); // recv-match
          if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WssPumpCredit")) {
            const n = __xar_msg.n;
            return acr_ws__wssPumpLoop(rx, rself, writer, n);
          }
          return null;
        }),
        null
      );
      const _lp = sup.link(pump);
      const _sp = send(pump, AcrWs__WssPumpCredit(0n));
      return acr_ws__wssReaderLoop(acr_ws__wssRdInit(leftover), isClient, maxFb, writer, pump, owner);
    }),
    null
  );
  return acr_ws__makeWsconn(fd, isClient, maxFb, rdTmo, writer, reader, path, headers);
}

/** Consume the upgraded TLS state before starting either actor, never by copying the original handle. */
// local
/** @param {tls.Tlsconnection} conn @param {boolean} isClient @param {AcrWs__WsOpts} opts @param {string} leftover @param {string} path @param {ReadonlyMap<string, string>} headers @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__wssMakeConn(conn, isClient, opts, leftover, path, headers, owner) {
  const owned = tls.acrTlsHandoffDuplex(conn);
  if ((owned === null)) {
    return null;
  } else {
    return acr_ws__wssStartOwned(head(owned), tail(owned), isClient, opts, leftover, path, headers, owner);
  }
}

/**
 * Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
 * one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
 */
// local
/** @param {tls.Tlsconnection} conn @param {string} wire @caps !io @returns {boolean} */
function acr_ws__wssReject(conn, wire) {
  const c1 = acr_ws__wssTlsWriteAll(conn, wire);
  if ((c1 === null)) {
    return null;
  } else {
    return tls.acrTlsClose(c1);
  }
}

/**
 * Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
 * connection is closed here with its latest state and nil returned; the caller must not close it again.
 */
// local
/** @param {tls.Tlsconnection} tlsConn @param {AcrWs__WsOpts} opts @param {(Pid<AcrWs__WsConnReply> | null)} owner @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__wssUpgradeImpl(tlsConn, opts, owner) {
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const __xar_m = acr_ws__wssTlsReadHttpHdr(tlsConn, "", 16384n, acr_ws__wssDeadline(((rdTmo > 0n) ? rdTmo : 15000n)), 0n, 32n);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WssTlsHdrErr")) {
    const c1 = __xar_m.tconn;
    tls.acrTlsClose(c1);
    return null;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WssTlsHdrOk")) {
    const c1 = __xar_m.tconn;
    const block = __xar_m.block;
    const rest = __xar_m.rest;
    return acr_ws__wsWithReqHead(block, path, hdrs, acr_ws__wsUpgradeDispatch(path, hdrs, acr_ws__wssReject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), acr_ws__wssReject(c1, ("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n" + "Content-Length: 0\r\nConnection: close\r\n\r\n")), acr_ws__wssReject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), (() => {
      const accept = acr_ws__acrWsAcceptKey((hdrs.get("sec-websocket-key") ?? null));
      const resp = acr_ws__ws101Wire(accept);
      const c2 = acr_ws__wssTlsWriteAll(c1, resp);
      if ((c2 === null)) {
        return null;
      } else {
        return acr_ws__wssMakeConn(c2, null, opts, rest, path, hdrs, owner);
      }
    })()));
  }
  return null;
}

/**
 * Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
 * TLS connection with its latest state on any failure.
 */
// local
/** @param {tls.Tlsconnection} tlsConn @param {string} host @param {bigint} port @param {string} reqPath @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__wssClientUpgrade(tlsConn, host, port, reqPath, opts) {
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const nonce16 = acr_ws__acrWsRandBytes(16n);
  const wsKey = acr_ws__acrWsBase64Encode(nonce16);
  const expectedAccept = acr_ws__acrWsAcceptKey(wsKey);
  const req = acr_ws__wsClientReqWire(reqPath, host, port, wsKey);
  const c1 = acr_ws__wssTlsWriteAll(tlsConn, req);
  if ((c1 === null)) {
    return null;
  } else {
    const __xar_m = acr_ws__wssTlsReadHttpHdr(c1, "", 16384n, acr_ws__wssDeadline(((rdTmo > 0n) ? rdTmo : 15000n)), 0n, 32n);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WssTlsHdrErr")) {
      const c2 = __xar_m.tconn;
      tls.acrTlsClose(c2);
      return null;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrWs__WssTlsHdrOk")) {
      const c2 = __xar_m.tconn;
      const block = __xar_m.block;
      const rest = __xar_m.rest;
      return acr_ws__wsWithRespHead(block, hdrs, (
        al_truthy(acr_ws__wsClientRespOkP(hdrs, expectedAccept))
          ? acr_ws__wssMakeConn(c2, true, opts, rest, reqPath, hdrs, null)
          : (() => {
            tls.acrTlsClose(c2);
            return null;
          })()
      ));
    }
    return null;
  }
}

/** Connect as a WSS client with Ed25519 public key pinning. */
/** @param {string} host @param {bigint} port @param {string} path @param {string} expectedPub @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__acrWssConnectPinned(host, port, path, expectedPub, opts) {
  const reqPath = ((al_len(path) > 0n) ? path : "/");
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  if ((!(al_truthy(wire.wireAtomP(host)) && al_truthy(wire.wireAtomP(reqPath))))) {
    return null;
  } else {
    const tlsConn = tls.acrTlsConnectPinned(host, port, expectedPub, rdTmo);
    if ((tlsConn === null)) {
      return null;
    } else {
      return acr_ws__wssClientUpgrade(tlsConn, host, port, reqPath, opts);
    }
  }
}

/** Connect as a WSS client with CA-based certificate validation. */
/** @param {string} host @param {bigint} port @param {string} sni @param {string} path @param {string} caPemOrPath @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors) @returns {(AcrWs__WsConn | null)} */
function acr_ws__acrWssConnectCa(host, port, sni, path, caPemOrPath, opts) {
  const reqPath = ((al_len(path) > 0n) ? path : "/");
  if ((!(al_truthy(wire.wireAtomP(host)) && al_truthy(wire.wireAtomP(reqPath))))) {
    return null;
  } else {
    const tlsConn = tls.acrTlsConnectCa(host, port, sni, caPemOrPath);
    if ((tlsConn === null)) {
      return null;
    } else {
      return acr_ws__wssClientUpgrade(tlsConn, host, port, reqPath, opts);
    }
  }
}

/**
 * Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
 * (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
 */
// local
/** @template R @param {bigint} cfd @param {string} certDer @param {string} privSeed @param {((a0: AcrWs__WsConn) => R)} handler @param {AcrWs__WsOpts} opts @param {Pid<AcrWs__WsReaperMsg>} reaper @caps (!io !fs-ro !actors !e) @returns {string} */
function acr_ws__wssConnActor(cfd, certDer, privSeed, handler, opts, reaper) {
  const rdTmo = acr_ws__wsoptsReadTimeoutMs(opts);
  const tlsConn = tls.acrTlsAcceptFd(cfd, certDer, privSeed, ((rdTmo > 0n) ? rdTmo : 15000n));
  if ((tlsConn === null)) {
    send(reaper, AcrWs__WsReaperClosed(self()));
    return sym("bad-handshake");
  } else {
    const wsConn = acr_ws__wssUpgradeImpl(tlsConn, opts, self());
    if ((wsConn === null)) {
      send(reaper, AcrWs__WsReaperClosed(self()));
      return sym("bad-upgrade");
    } else {
      send(
        reaper,
        AcrWs__WsReaperTrack(self(), acr_ws__wsconnWriter(wsConn), acr_ws__wsconnReader(wsConn))
      );
      handler(wsConn);
      acr_ws__acrWsClose(wsConn, 1000n, "");
      send(reaper, AcrWs__WsReaperClosed(self()));
      return sym("ok");
    }
  }
}

/**
 * WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
 * actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
 */
// local
/** @template R @param {string} certDer @param {string} privSeed @param {((a0: AcrWs__WsConn) => R)} handler @param {AcrWs__WsOpts} opts @param {Pid<AcrWs__WsReaperMsg>} reaperSelf @param {ReadonlyMap<Pid<AcrWs__WsConnReply>, AcrWs__WsConnTrack>} active @caps (!io !fs-ro !actors !e) @returns {string} */
function acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active) {
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const cpid = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if ((al_truthy(pidp(cpid)) && active.has(cpid))) {
      if ((!(al_eq(reason, sym("normal"))))) {
        acr_ws__wsReaperCleanup((active.get(cpid) ?? null));
      }
      return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, mapDel(active, cpid));
    } else {
      return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperAccept")) {
    const cfd = __xar_msg.cfd;
    const cpid = spawn(
      (() => {
        return acr_ws__wssConnActor(cfd, certDer, privSeed, handler, opts, reaperSelf);
      }),
      null
    );
    monitor(cpid);
    return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, mapPut(active, cpid, acr_ws__makeWsconntrack(cfd, null, null)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperTrack")) {
    const cpid = __xar_msg.cpid;
    const writer = __xar_msg.writer;
    const reader = __xar_msg.reader;
    if (active.has(cpid)) {
      const tr = (active.get(cpid) ?? null);
      return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, mapPut(active, cpid, acr_ws__makeWsconntrack(acr_ws__wsconntrackCfd(tr), writer, reader)));
    } else {
      return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperClosed")) {
    const cpid = __xar_msg.cpid;
    return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, (active.has(cpid) ? mapDel(active, cpid) : active));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrWs__WsReaperStop")) {
    const replyTo = __xar_msg.replyTo;
    {
      const pending = acr_ws__wsReaperKillAll(active, mapKeys(active), acr_ws__makeWspendingdowns(new Map(), new Map(), new Map()));
      acr_ws__wsReaperAwaitDowns(pending, (sysTimeNs() + 2000000000n));
    }
    send(replyTo, AcrWs__WsReaperStopped(reaperSelf));
    return sym("stopped");
  }
  return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active);
}

/**
 * Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
 * only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
 * by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
 */
/** @template R @param {bigint} port @param {string} certDer @param {string} privSeed @param {((a0: AcrWs__WsConn) => R)} handler @param {AcrWs__WsOpts} opts @caps (!io !fs-ro !actors !e) @returns {(AcrWs__WsServer | null)} */
function acr_ws__acrWssServeOpts(port, certDer, privSeed, handler, opts) {
  return acr_ws__wsServeListener(port, opts, sym("wss-listener"), spawn(
    (() => {
      return acr_ws__wssReaperLoop(certDer, privSeed, handler, opts, self(), new Map());
    }),
    null
  ));
}

/** Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts. */
/** @template R @param {bigint} port @param {string} certDer @param {string} privSeed @param {((a0: AcrWs__WsConn) => R)} handler @caps (!io !fs-ro !actors !e) @returns {(AcrWs__WsServer | null)} */
function acr_ws__acrWssServe(port, certDer, privSeed, handler) {
  return acr_ws__acrWssServeOpts(port, certDer, privSeed, handler, acr_ws__acrWsDefaultOpts());
}

