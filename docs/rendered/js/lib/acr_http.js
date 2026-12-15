// [Alien pure view (js) | 111 fns, 7 structs | 90 effectful]
// effects: spawn=6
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

// module acr_http

// export: httpreq, httpsendfilereq, httpresp, httpstreamhandle, httpstreamdone, httphandlerout, httpserverhandle, httpstartopts, httpclientresp, tlsgatecmd, acr-http-start, acr-http-listen, acr-http-serve, acr-http-serve-multi, acr-http-stop, acr-http-port, acr-http-response, acr-http-json, acr-http-text, acr-http-stream-start, acr-http-stream-chunk, acr-http-stream-end, acr-http-send-file, acr-http-router, acr-http-router-typed, acr-http-route, acr-http-route-prefix, route, acr-http-request, acr-http-get, acr-http-post, acr-http-pool-start, acr-http-pool-request, acr-http-pool-stats, acr-http-pool-stop, httppoolcmd, httpssession, acr-https-serve, acr-https-serve-opts, acr-https-serve-routes, acr-https-serve-routes-opts, acr-https-fetch-pinned, acr-https-connect-pinned, acr-https-session-request, acr-https-session-close

// import acr_net as net

// import acr_supervisor as sup

// import acr_tls as tls

// import acr_http_parse

// import acr_http_client as hc

/**
 * Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
 * request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
 * ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
 */
/** @typedef {{ tag: "AcrHttp__TlsGateClaim", replyTo: Pid<AcrHttp__TlsGateAns>, epoch: bigint, nonce: bigint, conn: tls.Tlsconnection, wire: string, ka: boolean } | { tag: "AcrHttp__TlsGateWrite", replyTo: Pid<AcrHttp__TlsGateAns>, sid: bigint, nonce: bigint, wire: string, finish: boolean } | { tag: "AcrHttp__TlsGateClose", replyTo: Pid<AcrHttp__TlsGateAns>, epoch: bigint, nonce: bigint }} AcrHttp__TlsGateCmd */
/** @param {Pid<AcrHttp__TlsGateAns>} replyTo @param {bigint} epoch @param {bigint} nonce @param {tls.Tlsconnection} conn @param {string} wire @param {boolean} ka @returns {AcrHttp__TlsGateCmd} */
function AcrHttp__TlsGateClaim(replyTo, epoch, nonce, conn, wire, ka) { return { tag: "AcrHttp__TlsGateClaim", replyTo, epoch, nonce, conn, wire, ka }; }
/** @param {Pid<AcrHttp__TlsGateAns>} replyTo @param {bigint} sid @param {bigint} nonce @param {string} wire @param {boolean} finish @returns {AcrHttp__TlsGateCmd} */
function AcrHttp__TlsGateWrite(replyTo, sid, nonce, wire, finish) { return { tag: "AcrHttp__TlsGateWrite", replyTo, sid, nonce, wire, finish }; }
/** @param {Pid<AcrHttp__TlsGateAns>} replyTo @param {bigint} epoch @param {bigint} nonce @returns {AcrHttp__TlsGateCmd} */
function AcrHttp__TlsGateClose(replyTo, epoch, nonce) { return { tag: "AcrHttp__TlsGateClose", replyTo, epoch, nonce }; }

/**
 * Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
 * current), 'done (finished: continue with conn) or 'abort (close without another record).
 */
/** @typedef {{ tag: "AcrHttp__TlsGateReply", from: Pid<AcrHttp__TlsGateCmd>, key: bigint, nonce: bigint, outcome: string, conn: (tls.Tlsconnection | null), ka: boolean }} AcrHttp__TlsGateAns */
/** @param {Pid<AcrHttp__TlsGateCmd>} from @param {bigint} key @param {bigint} nonce @param {string} outcome @param {(tls.Tlsconnection | null)} conn @param {boolean} ka @returns {AcrHttp__TlsGateAns} */
function AcrHttp__TlsGateReply(from, key, nonce, outcome, conn, ka) { return { tag: "AcrHttp__TlsGateReply", from, key, nonce, outcome, conn, ka }; }

/** A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout. */
/** @typedef {[string, (tls.Tlsconnection | null), boolean]} AcrHttp__GateRes */

/**
 * Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
 * kills it, so it never sends a module message through this handle. The marker names that empty protocol and
 * closes the reaper alias chain; no value of it is built or sent.
 */
/** @typedef {{ tag: "AcrHttp__HttpConnUnmodelled" }} AcrHttp__HttpConnMsg */
/** @returns {AcrHttp__HttpConnMsg} */
function AcrHttp__HttpConnUnmodelled() { return { tag: "AcrHttp__HttpConnUnmodelled" }; }

/**
 * Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
 * acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
 * socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
 */
/** @typedef {readonly (string | bigint | Pid<AcrHttp__HttpConnMsg> | Pid<sup.Supnotice> | sup.Suppid)[]} AcrHttp__HttpsReaperMsg */

/**
 * Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
 * list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
 * and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
 * closed-union element type.
 */
/** @typedef {(bigint | readonly (string | bigint | Pid<AcrHttp__HttpConnMsg> | Pid<sup.Supnotice> | sup.Suppid)[])} AcrHttp__HttpReaperMsg */

/** The manager transfers idle sockets; callers perform all connect/write/read operations. */
/** @typedef {{ tag: "AcrHttp__HttpPoolCheckout", replyTo: Pid<AcrHttp__HttpPoolReply>, nonce: bigint, key: string, deadline: bigint } | { tag: "AcrHttp__HttpPoolClaim", replyTo: Pid<AcrHttp__HttpPoolReply>, claimNonce: bigint } | { tag: "AcrHttp__HttpPoolRelease", replyTo: Pid<AcrHttp__HttpPoolReply>, claimNonce: bigint } | { tag: "AcrHttp__HttpPoolCheckin", replyTo: Pid<AcrHttp__HttpPoolReply>, nonce: bigint, key: string, fd: (bigint | null), hit: boolean, miss: boolean } | { tag: "AcrHttp__HttpPoolStats", replyTo: Pid<AcrHttp__HttpPoolReply>, nonce: bigint } | { tag: "AcrHttp__HttpPoolStop", replyTo: Pid<AcrHttp__HttpPoolReply>, nonce: bigint }} AcrHttp__HttpPoolCmd */
/** @param {Pid<AcrHttp__HttpPoolReply>} replyTo @param {bigint} nonce @param {string} key @param {bigint} deadline @returns {AcrHttp__HttpPoolCmd} */
function AcrHttp__HttpPoolCheckout(replyTo, nonce, key, deadline) { return { tag: "AcrHttp__HttpPoolCheckout", replyTo, nonce, key, deadline }; }
/** @param {Pid<AcrHttp__HttpPoolReply>} replyTo @param {bigint} claimNonce @returns {AcrHttp__HttpPoolCmd} */
function AcrHttp__HttpPoolClaim(replyTo, claimNonce) { return { tag: "AcrHttp__HttpPoolClaim", replyTo, claimNonce }; }
/** @param {Pid<AcrHttp__HttpPoolReply>} replyTo @param {bigint} claimNonce @returns {AcrHttp__HttpPoolCmd} */
function AcrHttp__HttpPoolRelease(replyTo, claimNonce) { return { tag: "AcrHttp__HttpPoolRelease", replyTo, claimNonce }; }
/** @param {Pid<AcrHttp__HttpPoolReply>} replyTo @param {bigint} nonce @param {string} key @param {(bigint | null)} fd @param {boolean} hit @param {boolean} miss @returns {AcrHttp__HttpPoolCmd} */
function AcrHttp__HttpPoolCheckin(replyTo, nonce, key, fd, hit, miss) { return { tag: "AcrHttp__HttpPoolCheckin", replyTo, nonce, key, fd, hit, miss }; }
/** @param {Pid<AcrHttp__HttpPoolReply>} replyTo @param {bigint} nonce @returns {AcrHttp__HttpPoolCmd} */
function AcrHttp__HttpPoolStats(replyTo, nonce) { return { tag: "AcrHttp__HttpPoolStats", replyTo, nonce }; }
/** @param {Pid<AcrHttp__HttpPoolReply>} replyTo @param {bigint} nonce @returns {AcrHttp__HttpPoolCmd} */
function AcrHttp__HttpPoolStop(replyTo, nonce) { return { tag: "AcrHttp__HttpPoolStop", replyTo, nonce }; }

/** Re-export parsed client response record from acr_http_client. */
/** @typedef {hc.Httpclientresp} AcrHttp__HttpClientResp */

/** HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings). */
/** @typedef {Map<symbol, *>} AcrHttp__HttpReq */

/** Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map). */
/** @typedef {Map<symbol, *>} AcrHttp__HttpStreamReq */

/** Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps). */
/** @typedef {Map<symbol, *>} AcrHttp__HttpSendFileReq */

/** Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text. */
/** @typedef {Map<symbol, *>} AcrHttp__HttpResp */

/** Active chunked/SSE stream handle returned by acr-http-stream-start. */
/** @typedef {Map<symbol, *>} AcrHttp__HttpStreamHandle */

/** Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file. */
/** @typedef {Map<symbol, *>} AcrHttp__HttpStreamDone */

/** Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker. */
/** @typedef {(AcrHttp__HttpResp | AcrHttp__HttpStreamDone)} AcrHttp__HttpHandlerOut */

/** Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*. */
/** @typedef {Map<symbol, *>} AcrHttp__HttpServerHandle */

/** Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts. */
/** @typedef {Map<symbol, *>} AcrHttp__HttpStartOpts */

/** Replies are correlated with the pool PID so independent pools can share a caller mailbox. */
/** @typedef {{ tag: "AcrHttp__HttpPoolSocket", from: Pid<AcrHttp__HttpPoolCmd>, nonce: bigint, claimNonce: bigint, fd: (bigint | null) } | { tag: "AcrHttp__HttpPoolReturned", from: Pid<AcrHttp__HttpPoolCmd>, nonce: bigint } | { tag: "AcrHttp__HttpPoolCounts", from: Pid<AcrHttp__HttpPoolCmd>, nonce: bigint, counts: ReadonlyMap<string, bigint> } | { tag: "AcrHttp__HttpPoolStopped", from: Pid<AcrHttp__HttpPoolCmd>, nonce: bigint }} AcrHttp__HttpPoolReply */
/** @param {Pid<AcrHttp__HttpPoolCmd>} from @param {bigint} nonce @param {bigint} claimNonce @param {(bigint | null)} fd @returns {AcrHttp__HttpPoolReply} */
function AcrHttp__HttpPoolSocket(from, nonce, claimNonce, fd) { return { tag: "AcrHttp__HttpPoolSocket", from, nonce, claimNonce, fd }; }
/** @param {Pid<AcrHttp__HttpPoolCmd>} from @param {bigint} nonce @returns {AcrHttp__HttpPoolReply} */
function AcrHttp__HttpPoolReturned(from, nonce) { return { tag: "AcrHttp__HttpPoolReturned", from, nonce }; }
/** @param {Pid<AcrHttp__HttpPoolCmd>} from @param {bigint} nonce @param {ReadonlyMap<string, bigint>} counts @returns {AcrHttp__HttpPoolReply} */
function AcrHttp__HttpPoolCounts(from, nonce, counts) { return { tag: "AcrHttp__HttpPoolCounts", from, nonce, counts }; }
/** @param {Pid<AcrHttp__HttpPoolCmd>} from @param {bigint} nonce @returns {AcrHttp__HttpPoolReply} */
function AcrHttp__HttpPoolStopped(from, nonce) { return { tag: "AcrHttp__HttpPoolStopped", from, nonce }; }

/** Persistent keep-alive pinned HTTPS client session (thread latest returned value per request). */
class AcrHttp__HttpsSession {
  constructor(conn, host, port, buf) {
    this.conn = conn;
    this.host = host;
    this.port = port;
    this.buf = buf;
    Object.freeze(this);
  }
}

/**
 * Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
 * The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
 */
// local
/** @param {tls.Tlsconnection} conn @returns {bigint} */
function acr_http__tlsConnFd(conn) {
  const __xar_m = conn;
  if (false) {
    return fd;
  }
  return null;
}

/** Builds an HTTP response record with :status, :headers, and :body fields. */
/** @param {bigint} status @param {(Httprespheaders | null)} headers @param {string} body @returns {AcrHttp__HttpResp} */
function acr_http__acrHttpResponse(status, headers, body) {
  return new Map([
    [sym(":status"), status],
    [sym(":headers"), ((headers === null) ? new Map() : headers)],
    [sym(":body"), (stringp(body) ? body : "")]
  ]);
}

/** Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8. */
/** @param {bigint} status @param {string} body @returns {AcrHttp__HttpResp} */
function acr_http__acrHttpJson(status, body) {
  return acr_http__acrHttpResponse(status, new Map([["content-type", "application/json; charset=utf-8"]]), body);
}

/** Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8. */
/** @param {bigint} status @param {string} body @returns {AcrHttp__HttpResp} */
function acr_http__acrHttpText(status, body) {
  return acr_http__acrHttpResponse(status, new Map([["content-type", "text/plain; charset=utf-8"]]), body);
}

/** Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms). */
// local
/** @param {bigint} fd @param {bigint} maxBytes @param {bigint} timeoutMs @caps !io @returns {(string | null)} */
function acr_http____acr_rt_tcp_read(fd, maxBytes, timeoutMs) {
  const _t = sysTimeNs();
  if (((_t === 0n) || (fd < 0n) || (maxBytes < 0n) || (timeoutMs < -1n))) {
    return null;
  } else {
    return "";
  }
}

/** Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms). */
// local
/** @param {bigint} fd @param {string} data @param {bigint} timeoutMs @caps !io @returns {(bigint | null)} */
function acr_http____acr_rt_tcp_write(fd, data, timeoutMs) {
  const _t = sysTimeNs();
  if (((_t === 0n) || (fd < 0n) || (!stringp(data)) || (timeoutMs < -1n))) {
    return null;
  } else {
    return 0n;
  }
}

/** Writes an already framed response, checking that no partial write is reported as success. */
// local
/** @param {bigint} fd @param {string} wire @param {bigint} timeoutMs @caps !io @returns {boolean} */
function acr_http__writeHttpWire(fd, wire, timeoutMs) {
  const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, wire, timeoutMs);
  if ((__xar_t18_tmp697 === null)) {
    return null;
  } else {
    const nw = __xar_t18_tmp697;
    return al_bool((nw === al_len(wire)));
  }
}

/** Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields. */
// local
/** @param {bigint} fd @param {bigint} status @param {Httprespheaders} hdrs @param {string} body @param {boolean} keepAlive @param {bigint} timeoutMs @param {boolean} headP @caps !io @returns {boolean} */
function acr_http__writeHttpResponseParts(fd, status, hdrs, body, keepAlive, timeoutMs, headP) {
  return acr_http__writeHttpWire(fd, formatHttpResponseParts(status, hdrs, body, keepAlive, headP), timeoutMs);
}

/** Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write. */
// local
/** @param {bigint} fd @param {AcrHttp__HttpResp} resp @param {boolean} keepAlive @param {bigint} timeoutMs @param {boolean} headP @caps !io @returns {boolean} */
function acr_http__writeHttpResponse(fd, resp, keepAlive, timeoutMs, headP) {
  const __xar_t18_tmp697 = resp;
  const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
  const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":status")) ?? null) : null);
  const __xar_t18_tmp700 = (
    al_truthy(__xar_t18_tmp698)
      ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":status")) : true)
      : null
  );
  const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
  const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp703 = (
    al_truthy(__xar_t18_tmp701)
      ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":headers")) : true)
      : null
  );
  const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
  const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":body")) ?? null) : null);
  const __xar_t18_tmp706 = (
    al_truthy(__xar_t18_tmp704)
      ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":body")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp704) && al_truthy(__xar_t18_tmp706))) {
    const status = __xar_t18_tmp699;
    const hdrs = __xar_t18_tmp702;
    const body = __xar_t18_tmp705;
    return acr_http__writeHttpResponseParts(fd, status, hdrs, body, keepAlive, timeoutMs, headP);
  } else {
    throw new Error("Match failure");
  }
}

/** Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields. */
// local
/** @param {tls.Tlsconnection} conn @param {bigint} status @param {Httprespheaders} hdrs @param {string} body @param {boolean} keepAlive @param {boolean} headP @caps !io @returns {(tls.Tlsconnection | null)} */
function acr_http__tlsWriteHttpResponseParts(conn, status, hdrs, body, keepAlive, headP) {
  const wire = formatHttpResponseParts(status, hdrs, body, keepAlive, headP);
  return tls.acrTlsWrite(conn, wire);
}

/** Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil. */
// local
/** @param {tls.Tlsconnection} conn @param {AcrHttp__HttpResp} resp @param {boolean} keepAlive @param {boolean} headP @caps !io @returns {(tls.Tlsconnection | null)} */
function acr_http__tlsWriteHttpResponse(conn, resp, keepAlive, headP) {
  const __xar_t18_tmp697 = resp;
  const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
  const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":status")) ?? null) : null);
  const __xar_t18_tmp700 = (
    al_truthy(__xar_t18_tmp698)
      ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":status")) : true)
      : null
  );
  const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
  const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp703 = (
    al_truthy(__xar_t18_tmp701)
      ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":headers")) : true)
      : null
  );
  const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
  const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":body")) ?? null) : null);
  const __xar_t18_tmp706 = (
    al_truthy(__xar_t18_tmp704)
      ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":body")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp704) && al_truthy(__xar_t18_tmp706))) {
    const status = __xar_t18_tmp699;
    const hdrs = __xar_t18_tmp702;
    const body = __xar_t18_tmp705;
    return acr_http__tlsWriteHttpResponseParts(conn, status, hdrs, body, keepAlive, headP);
  } else {
    throw new Error("Match failure");
  }
}

/**
 * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
 * local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
 * never eliminates the direct call site.
 */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_http____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/**
 * Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
 * mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
 * one Claim per epoch, and Close tells the connection actor whether its own state is still current.
 * st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
 */
// local
/** @param {Pid<AcrHttp__TlsGateAns>} owner @param {bigint} epoch @param {string} st @param {(tls.Tlsconnection | null)} conn @param {boolean} ka @param {boolean} used @caps (!io !actors) @returns {string} */
function acr_http__tlsGateLoop(owner, epoch, st, conn, ka, used) {
  const me = self();
  if ((!al_truthy(acr_http____acr_rt_pid_alive(owner)))) {
    return acr_http__tlsGateOwnerDown(me, used);
  } else {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrHttp__TlsGateClaim")) {
      const r = __xar_msg.replyTo;
      const e = __xar_msg.epoch;
      const n = __xar_msg.nonce;
      const c = __xar_msg.conn;
      const wire = __xar_msg.wire;
      const k = __xar_msg.ka;
      if ((al_eq(st, sym("idle")) && (e === epoch) && al_equal(r, owner))) {
        const c2 = tls.acrTlsWrite(c, wire);
        send(r, AcrHttp__TlsGateReply(me, e, n, ((c2 === null) ? sym("fail") : sym("ok")), null, null));
        return acr_http__tlsGateLoop(owner, epoch, ((c2 === null) ? sym("dead") : sym("open")), c2, k, true);
      } else {
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("fail"), null, null));
        return acr_http__tlsGateLoop(owner, epoch, st, conn, ka, used);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrHttp__TlsGateWrite")) {
      const r = __xar_msg.replyTo;
      const sid = __xar_msg.sid;
      const n = __xar_msg.nonce;
      const wire = __xar_msg.wire;
      const fin = __xar_msg.finish;
      if ((al_eq(st, sym("open")) && (sid === epoch) && (!(conn === null)))) {
        const c2 = ((al_len(wire) === 0n) ? conn : tls.acrTlsWrite(conn, wire));
        send(r, AcrHttp__TlsGateReply(me, sid, n, ((c2 === null) ? sym("fail") : sym("ok")), null, null));
        return acr_http__tlsGateLoop(owner, epoch, ((c2 === null) ? sym("dead") : (al_truthy(fin) ? sym("done") : sym("open"))), c2, ka, used);
      } else {
        send(r, AcrHttp__TlsGateReply(me, sid, n, sym("fail"), null, null));
        return acr_http__tlsGateLoop(owner, epoch, st, conn, ka, used);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrHttp__TlsGateClose")) {
      const r = __xar_msg.replyTo;
      const e = __xar_msg.epoch;
      const n = __xar_msg.nonce;
      if ((!(al_equal(r, owner) && (e === epoch)))) {
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("abort"), null, null));
        return acr_http__tlsGateLoop(owner, epoch, st, conn, ka, used);
      } else if (al_eq(st, sym("idle"))) {
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("free"), null, null));
        return acr_http__tlsGateLoop(owner, al_wrap((epoch + 1n)), sym("idle"), null, null, used);
      } else if (al_eq(st, sym("done"))) {
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("done"), conn, ka));
        return acr_http__tlsGateLoop(owner, al_wrap((epoch + 1n)), sym("idle"), null, null, used);
      } else {
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("abort"), null, null));
        return acr_http__tlsGateLoop(owner, epoch, sym("dead"), null, null, used);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, owner)) {
        return acr_http__tlsGateOwnerDown(me, used);
      }
    }
    return acr_http__tlsGateLoop(owner, epoch, st, conn, ka, used);
  }
}

/**
 * The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
 * its handles); one that streamed lingers 500 ms first.
 */
// local
/** @param {Pid<AcrHttp__TlsGateCmd>} me @param {boolean} used @caps (!io !actors) @returns {string} */
function acr_http__tlsGateOwnerDown(me, used) {
  if (al_truthy(used)) {
    return acr_http__tlsGateLinger(me, al_wrap((sysTimeNs() + 500000000n)));
  } else {
    return sym("owner-down");
  }
}

/**
 * Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
 * deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
 * the gate dead through the runtime's liveness check.
 */
// local
/** @param {Pid<AcrHttp__TlsGateCmd>} me @param {bigint} deadlineNs @caps (!io !actors) @returns {string} */
function acr_http__tlsGateLinger(me, deadlineNs) {
  const leftMs = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
  if ((leftMs <= 0n)) {
    return sym("owner-down");
  } else {
    const __xar_msg = recvTimeout(leftMs); // recv-match
    if (__xar_msg === null) {
      return sym("owner-down");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__TlsGateWrite")) {
        const r = __xar_m.replyTo;
        const sid = __xar_m.sid;
        const n = __xar_m.nonce;
        const _w = __xar_m.wire;
        const _f = __xar_m.finish;
        send(r, AcrHttp__TlsGateReply(me, sid, n, sym("fail"), null, null));
        return acr_http__tlsGateLinger(me, deadlineNs);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__TlsGateClaim")) {
        const r = __xar_m.replyTo;
        const e = __xar_m.epoch;
        const n = __xar_m.nonce;
        const _c = __xar_m.conn;
        const _w = __xar_m.wire;
        const _k = __xar_m.ka;
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("fail"), null, null));
        return acr_http__tlsGateLinger(me, deadlineNs);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__TlsGateClose")) {
        const r = __xar_m.replyTo;
        const e = __xar_m.epoch;
        const n = __xar_m.nonce;
        send(r, AcrHttp__TlsGateReply(me, e, n, sym("abort"), null, null));
        return acr_http__tlsGateLinger(me, deadlineNs);
      }
      return acr_http__tlsGateLinger(me, deadlineNs);
    }
  }
}

/** Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed). */
// local
/** @param {Pid<AcrHttp__TlsGateAns>} owner @caps (!io !actors) @returns {Pid<AcrHttp__TlsGateCmd>} */
function acr_http__tlsGateSpawn(owner) {
  return spawn(
    (() => {
      monitor(owner);
      return acr_http__tlsGateLoop(owner, 1n, sym("idle"), null, null, null);
    }),
    null
  );
}

/** Build a GateRes; the typed signature carries the tuple type out of recv-match clauses. */
// local
/** @param {string} outcome @param {(tls.Tlsconnection | null)} conn @param {boolean} ka @returns {AcrHttp__GateRes} */
function acr_http__gateRes(outcome, conn, ka) {
  return [outcome, conn, ka];
}

/**
 * Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
 * the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
 */
// local
/** @param {Pid<AcrHttp__TlsGateCmd>} gate @param {bigint} key @param {bigint} nonce @param {bigint} sliceMs @param {bigint} deadlineNs @caps (!io !actors) @returns {AcrHttp__GateRes} */
function acr_http__tlsGateAwait(gate, key, nonce, sliceMs, deadlineNs) {
  const leftMs = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
  const last = al_bool((leftMs <= sliceMs));
  const waitMs = ((!al_truthy(last)) ? sliceMs : ((leftMs > 0n) ? leftMs : 0n));
  const res = (() => {
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      return acr_http__gateRes((al_truthy(last) ? sym("timeout") : sym("slow")), null, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__TlsGateReply")) {
        const from = __xar_m.from;
        const k = __xar_m.key;
        const n = __xar_m.nonce;
        const outcome = __xar_m.outcome;
        const conn = __xar_m.conn;
        const ka = __xar_m.ka;
        if ((al_equal(from, gate) && (k === key) && (n === nonce))) {
          return acr_http__gateRes(outcome, conn, ka);
        }
      }
      return null;
    }
  })();
  if ((!(al_eq(al_at(res, 0n), sym("slow"))))) {
    return res;
  } else if (al_truthy(acr_http____acr_rt_pid_alive(gate))) {
    return acr_http__tlsGateAwait(gate, key, nonce, ((sliceMs < 500n) ? al_wrap((sliceMs * 2n)) : 1000n), deadlineNs);
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return acr_http__gateRes(sym("gone"), null, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__TlsGateReply")) {
        const from = __xar_m.from;
        const k = __xar_m.key;
        const n = __xar_m.nonce;
        const outcome = __xar_m.outcome;
        const conn = __xar_m.conn;
        const ka = __xar_m.ka;
        if ((al_equal(from, gate) && (k === key) && (n === nonce))) {
          return acr_http__gateRes(outcome, conn, ka);
        }
      }
      return null;
    }
  }
}

/**
 * Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
 * already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
 * blocked gate write at once, then collects that late reply.
 */
// local
/** @param {Pid<AcrHttp__TlsGateCmd>} gate @param {AcrHttp__TlsGateCmd} cmd @param {bigint} key @param {bigint} nonce @param {bigint} waitMs @param {bigint} rawFd @caps (!io !actors) @returns {AcrHttp__GateRes} */
function acr_http__tlsGateRequest(gate, cmd, key, nonce, waitMs, rawFd) {
  if ((!al_truthy(acr_http____acr_rt_pid_alive(gate)))) {
    return acr_http__gateRes(sym("gone"), null, null);
  } else {
    const ms = ((waitMs > 86400000n) ? 86400000n : ((waitMs < 1n) ? 1n : waitMs));
    const _s = send(gate, cmd);
    const res = acr_http__tlsGateAwait(gate, key, nonce, 1n, al_wrap((sysTimeNs() + al_wrap((ms * 1000000n)))));
    if (al_eq(al_at(res, 0n), sym("timeout"))) {
      net.acrTcpClose(rawFd);
      acr_http__tlsGateAwait(gate, key, nonce, 1n, al_wrap((sysTimeNs() + 1000000000n)));
      return res;
    } else {
      return res;
    }
  }
}

/**
 * Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
 * connection actor or any other actor, returning whether the gate encrypted and sent it.
 */
// local
/** @param {AcrHttp__HttpStreamHandle} st @param {string} wire @param {boolean} finish @caps (!io !actors) @returns {boolean} */
function acr_http__tlsGateCall(st, wire, finish) {
  const __xar_t18_tmp697 = st;
  const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
  const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":tls-gate")) ?? null) : null);
  const __xar_t18_tmp700 = (
    al_truthy(__xar_t18_tmp698)
      ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":tls-gate")) : true)
      : null
  );
  const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
  const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":tls-sid")) ?? null) : null);
  const __xar_t18_tmp703 = (
    al_truthy(__xar_t18_tmp701)
      ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":tls-sid")) : true)
      : null
  );
  const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
  const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":tls-fd")) ?? null) : null);
  const __xar_t18_tmp706 = (
    al_truthy(__xar_t18_tmp704)
      ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":tls-fd")) : true)
      : null
  );
  const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
  const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":timeout-ms")) ?? null) : null);
  const __xar_t18_tmp709 = (
    al_truthy(__xar_t18_tmp707)
      ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":timeout-ms")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp707) && al_truthy(__xar_t18_tmp709))) {
    const gate = __xar_t18_tmp699;
    const sid = __xar_t18_tmp702;
    const rawFd = __xar_t18_tmp705;
    const tmo = __xar_t18_tmp708;
    const me = self();
    const nonce = sysTimeNs();
    const res = acr_http__tlsGateRequest(gate, AcrHttp__TlsGateWrite(me, sid, nonce, wire, finish), sid, nonce, ((tmo > 0n) ? tmo : 15000n), rawFd);
    return al_eq(al_at(res, 0n), sym("ok"));
  } else {
    return null;
  }
}

/**
 * Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
 * Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
 * only the connection actor may start, with the unmodified current request record (anything else is refused
 * without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
 * RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
 * connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
 */
/** @template K, U @param {AcrHttp__HttpStreamReq} rq @param {bigint} status0 @param {(ReadonlyMap<K, U> | null)} headers @caps (!io !actors) @returns {AcrHttp__HttpStreamHandle} */
function acr_http__acrHttpStreamStart(rq, status0, headers) {
  const __xar_t18_tmp697 = rq;
  const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
  const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
  const __xar_t18_tmp700 = (
    al_truthy(__xar_t18_tmp698)
      ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
      : null
  );
  const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
  const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
  const __xar_t18_tmp703 = (
    al_truthy(__xar_t18_tmp701)
      ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
      : null
  );
  const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
  const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":version")) ?? null) : null);
  const __xar_t18_tmp706 = (
    al_truthy(__xar_t18_tmp704)
      ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":version")) : true)
      : null
  );
  const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
  const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
  const __xar_t18_tmp709 = (
    al_truthy(__xar_t18_tmp707)
      ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
      : null
  );
  const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp707) ? __xar_t18_tmp709 : null);
  const __xar_t18_tmp711 = (
    al_truthy(__xar_t18_tmp710)
      ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
      : null
  );
  const __xar_t18_tmp712 = (
    al_truthy(__xar_t18_tmp710)
      ? ((__xar_t18_tmp711 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp710) && al_truthy(__xar_t18_tmp712))) {
    const fd = __xar_t18_tmp699;
    const method = __xar_t18_tmp702;
    const version = __xar_t18_tmp705;
    const reqKa = __xar_t18_tmp708;
    const tmo = __xar_t18_tmp711;
    const status = validHttpStatus(status0);
    const noBody = al_or(statusNoBodyP(status), () => al_equal(method, "HEAD"));
    const raw = (al_bool((!al_truthy(noBody))) && al_equal(version, "HTTP/1.0"));
    const ka = (al_truthy(statusInterimP(status)) ? null : reqKa);
    const hdrs = ((headers === null) ? new Map() : headers);
    const kaEff = (
      al_truthy(ka)
        ? (al_bool((!al_truthy(raw))) && al_bool((!al_truthy(headersClosesConnP(hdrs)))))
        : null
    );
    const wire = streamHeadWire(status, hdrs, noBody, raw, kaEff);
    const __xar_t18_tmp697_2 = rq;
    const __xar_t18_tmp698_2 = (__xar_t18_tmp697_2 instanceof Map);
    const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-conn")) ?? null) : null);
    const __xar_t18_tmp700_2 = (
      al_truthy(__xar_t18_tmp698_2)
        ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-conn")) : true)
        : null
    );
    const __xar_t18_tmp701_2 = (al_truthy(__xar_t18_tmp698_2) ? __xar_t18_tmp700_2 : null);
    const __xar_t18_tmp702_2 = (al_truthy(__xar_t18_tmp701_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-owner")) ?? null) : null);
    const __xar_t18_tmp703_2 = (
      al_truthy(__xar_t18_tmp701_2)
        ? ((__xar_t18_tmp702_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-owner")) : true)
        : null
    );
    const __xar_t18_tmp704_2 = (al_truthy(__xar_t18_tmp701_2) ? __xar_t18_tmp703_2 : null);
    const __xar_t18_tmp705_2 = (al_truthy(__xar_t18_tmp704_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-gate")) ?? null) : null);
    const __xar_t18_tmp706_2 = (
      al_truthy(__xar_t18_tmp704_2)
        ? ((__xar_t18_tmp705_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-gate")) : true)
        : null
    );
    const __xar_t18_tmp707_2 = (al_truthy(__xar_t18_tmp704_2) ? __xar_t18_tmp706_2 : null);
    const __xar_t18_tmp708_2 = (al_truthy(__xar_t18_tmp707_2) ? ((__xar_t18_tmp697_2).get(sym(":tls-epoch")) ?? null) : null);
    const __xar_t18_tmp709_2 = (
      al_truthy(__xar_t18_tmp707_2)
        ? ((__xar_t18_tmp708_2 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-epoch")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp707_2) && al_truthy(__xar_t18_tmp709_2))) {
      const tlsConn = __xar_t18_tmp699_2;
      const owner = __xar_t18_tmp702_2;
      const gate = __xar_t18_tmp705_2;
      const epoch = __xar_t18_tmp708_2;
      const me = self();
      if (al_equal(me, owner)) {
        const rawFd = acr_http__tlsConnFd(tlsConn);
        const nonce = sysTimeNs();
        const res = acr_http__tlsGateRequest(gate, AcrHttp__TlsGateClaim(me, epoch, nonce, tlsConn, wire, kaEff), epoch, nonce, ((tmo > 0n) ? tmo : 15000n), rawFd);
        return new Map([
          [sym(":fd"), fd],
          [sym(":keep-alive"), kaEff],
          [sym(":timeout-ms"), tmo],
          [sym(":ok"), al_eq(al_at(res, 0n), sym("ok"))],
          [sym(":no-body"), noBody],
          [sym(":raw"), raw],
          [sym(":tls-gate"), gate],
          [sym(":tls-sid"), epoch],
          [sym(":tls-fd"), rawFd],
          [sym(":tls-starter"), me]
        ]);
      } else {
        return new Map([
          [sym(":fd"), fd],
          [sym(":keep-alive"), null],
          [sym(":timeout-ms"), tmo],
          [sym(":ok"), null],
          [sym(":no-body"), noBody],
          [sym(":raw"), null]
        ]);
      }
    } else {
      const __xar_t18_tmp698_3 = (__xar_t18_tmp697_2 instanceof Map);
      const __xar_t18_tmp699_3 = (al_truthy(__xar_t18_tmp698_3) ? ((__xar_t18_tmp697_2).get(sym(":tls-conn")) ?? null) : null);
      const __xar_t18_tmp700_3 = (
        al_truthy(__xar_t18_tmp698_3)
          ? ((__xar_t18_tmp699_3 === null) ? (__xar_t18_tmp697_2).has(sym(":tls-conn")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp698_3) && al_truthy(__xar_t18_tmp700_3))) {
        return new Map([
          [sym(":fd"), fd],
          [sym(":keep-alive"), null],
          [sym(":timeout-ms"), tmo],
          [sym(":ok"), null],
          [sym(":no-body"), noBody],
          [sym(":raw"), null]
        ]);
      } else {
        const ok = (() => {
          const __xar_t18_tmp697_3 = net.acrTcpWriteOpt(fd, wire, tmo);
          if ((__xar_t18_tmp697_3 === null)) {
            return null;
          } else {
            const nw = __xar_t18_tmp697_3;
            return al_bool((nw === al_len(wire)));
          }
        })();
        return new Map([
          [sym(":fd"), fd],
          [sym(":keep-alive"), kaEff],
          [sym(":timeout-ms"), tmo],
          [sym(":ok"), ok],
          [sym(":no-body"), noBody],
          [sym(":raw"), raw]
        ]);
      }
    }
  } else {
    throw new Error("Match failure");
  }
}

/**
 * Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
 * handle st (HTTP or HTTPS), returning t on success.
 */
/** @param {AcrHttp__HttpStreamHandle} st @param {string} data @caps (!io !actors) @returns {boolean} */
function acr_http__acrHttpStreamChunk(st, data) {
  const __xar_t18_tmp697 = st;
  const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
  const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":ok")) ?? null) : null);
  const __xar_t18_tmp700 = (
    al_truthy(__xar_t18_tmp698)
      ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":ok")) : true)
      : null
  );
  const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
  const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":no-body")) ?? null) : null);
  const __xar_t18_tmp703 = (
    al_truthy(__xar_t18_tmp701)
      ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":no-body")) : true)
      : null
  );
  const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
  const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
  const __xar_t18_tmp706 = (
    al_truthy(__xar_t18_tmp704)
      ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
      : null
  );
  const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
  const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":timeout-ms")) ?? null) : null);
  const __xar_t18_tmp709 = (
    al_truthy(__xar_t18_tmp707)
      ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":timeout-ms")) : true)
      : null
  );
  const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp707) ? __xar_t18_tmp709 : null);
  const __xar_t18_tmp711 = (al_truthy(__xar_t18_tmp710) ? ((__xar_t18_tmp697).get(sym(":raw")) ?? null) : null);
  const __xar_t18_tmp712 = (
    al_truthy(__xar_t18_tmp710)
      ? ((__xar_t18_tmp711 === null) ? (__xar_t18_tmp697).has(sym(":raw")) : true)
      : null
  );
  const __xar_t18_tmp713 = (al_truthy(__xar_t18_tmp710) ? __xar_t18_tmp712 : null);
  const __xar_t18_tmp714 = (al_truthy(__xar_t18_tmp713) ? ((__xar_t18_tmp697).get(sym(":tls-gate")) ?? null) : null);
  const __xar_t18_tmp715 = (
    al_truthy(__xar_t18_tmp713)
      ? ((__xar_t18_tmp714 === null) ? (__xar_t18_tmp697).has(sym(":tls-gate")) : true)
      : null
  );
  if (al_truthy(__xar_t18_tmp713)) {
    const ok = __xar_t18_tmp699;
    const noBody = __xar_t18_tmp702;
    const fd = __xar_t18_tmp705;
    const tmo = __xar_t18_tmp708;
    const raw = __xar_t18_tmp711;
    const gate = __xar_t18_tmp714;
    if ((!al_truthy(ok))) {
      return null;
    } else if ((al_truthy(noBody) || (al_len(data) === 0n))) {
      return true;
    } else {
      const frame = (al_truthy(raw) ? data : (intToHex(al_len(data)) + "\r\n" + data + "\r\n"));
      const __xar_t18_tmp697_2 = gate;
      if ((__xar_t18_tmp697_2 === null)) {
        const __xar_t18_tmp697_3 = net.acrTcpWriteOpt(fd, frame, tmo);
        if ((__xar_t18_tmp697_3 === null)) {
          return null;
        } else {
          const nw = __xar_t18_tmp697_3;
          return al_bool((nw === al_len(frame)));
        }
      } else {
        return acr_http__tlsGateCall(st, frame, null);
      }
    }
  } else {
    throw new Error("Match failure");
  }
}

/**
 * Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
 * returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
 */
/** @param {AcrHttp__HttpStreamHandle} st @caps (!io !actors) @returns {AcrHttp__HttpStreamDone} */
function acr_http__acrHttpStreamEnd(st) {
  const __xar_t18_tmp697 = st;
  const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
  const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":ok")) ?? null) : null);
  const __xar_t18_tmp700 = (
    al_truthy(__xar_t18_tmp698)
      ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":ok")) : true)
      : null
  );
  const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
  const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
  const __xar_t18_tmp703 = (
    al_truthy(__xar_t18_tmp701)
      ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
      : null
  );
  const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
  const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":no-body")) ?? null) : null);
  const __xar_t18_tmp706 = (
    al_truthy(__xar_t18_tmp704)
      ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":no-body")) : true)
      : null
  );
  const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
  const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":raw")) ?? null) : null);
  const __xar_t18_tmp709 = (
    al_truthy(__xar_t18_tmp707)
      ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":raw")) : true)
      : null
  );
  const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp707) ? __xar_t18_tmp709 : null);
  const __xar_t18_tmp711 = (al_truthy(__xar_t18_tmp710) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
  const __xar_t18_tmp712 = (
    al_truthy(__xar_t18_tmp710)
      ? ((__xar_t18_tmp711 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
      : null
  );
  const __xar_t18_tmp713 = (al_truthy(__xar_t18_tmp710) ? __xar_t18_tmp712 : null);
  const __xar_t18_tmp714 = (al_truthy(__xar_t18_tmp713) ? ((__xar_t18_tmp697).get(sym(":timeout-ms")) ?? null) : null);
  const __xar_t18_tmp715 = (
    al_truthy(__xar_t18_tmp713)
      ? ((__xar_t18_tmp714 === null) ? (__xar_t18_tmp697).has(sym(":timeout-ms")) : true)
      : null
  );
  const __xar_t18_tmp716 = (al_truthy(__xar_t18_tmp713) ? __xar_t18_tmp715 : null);
  const __xar_t18_tmp717 = (al_truthy(__xar_t18_tmp716) ? ((__xar_t18_tmp697).get(sym(":tls-gate")) ?? null) : null);
  const __xar_t18_tmp718 = (
    al_truthy(__xar_t18_tmp716)
      ? ((__xar_t18_tmp717 === null) ? (__xar_t18_tmp697).has(sym(":tls-gate")) : true)
      : null
  );
  if (al_truthy(__xar_t18_tmp716)) {
    const ok = __xar_t18_tmp699;
    const ka = __xar_t18_tmp702;
    const noBody = __xar_t18_tmp705;
    const raw = __xar_t18_tmp708;
    const fd = __xar_t18_tmp711;
    const tmo = __xar_t18_tmp714;
    const gate = __xar_t18_tmp717;
    if ((!al_truthy(ok))) {
      return new Map([[sym(":streamed"), true], [sym(":keep-alive"), null], [sym(":ok"), null]]);
    } else if ((!(gate === null))) {
      const wroteOk = acr_http__tlsGateCall(st, ((al_truthy(noBody) || al_truthy(raw)) ? "" : "0\r\n\r\n"), true);
      return new Map([
        [sym(":streamed"), true],
        [sym(":keep-alive"), (al_truthy(wroteOk) ? ka : null)],
        [sym(":ok"), wroteOk]
      ]);
    } else if ((al_truthy(noBody) || al_truthy(raw))) {
      return new Map([[sym(":streamed"), true], [sym(":keep-alive"), ka], [sym(":ok"), true]]);
    } else {
      const wroteOk = (() => {
        const __xar_t18_tmp697_2 = net.acrTcpWriteOpt(fd, "0\r\n\r\n", tmo);
        if ((__xar_t18_tmp697_2 === null)) {
          return null;
        } else {
          const nw = __xar_t18_tmp697_2;
          return al_bool((nw === 5n));
        }
      })();
      return new Map([
        [sym(":streamed"), true],
        [sym(":keep-alive"), (al_truthy(wroteOk) ? ka : null)],
        [sym(":ok"), wroteOk]
      ]);
    }
  } else {
    throw new Error("Match failure");
  }
}

/** Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404. */
// local
/** @template K, U @param {bigint} status @param {ReadonlyMap<K, U>} hdrs @param {boolean} closes @param {string} path @caps (!fs-ro !try) @returns {AcrHttp__HttpHandlerOut} */
function acr_http__sendFileReadFallback(status, hdrs, closes, path) {
  const rd = xaTry(
    (() => {
      return readFile(path);
    })
  );
  const hdrsTls = copyStrHeaders(
    hdrs,
    mapKeys(hdrs),
    (al_truthy(closes) ? new Map([["connection", "close"]]) : new Map())
  );
  if ((vecp(rd) && al_eq(al_at(rd, 0n), sym("ok")) && stringp(al_at(rd, 1n)))) {
    return acr_http__acrHttpResponse(status, hdrsTls, al_at(rd, 1n));
  } else {
    return acr_http__acrHttpText(404n, "Not Found");
  }
}

/** Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd. */
// local
/** @template K, U @param {bigint} fd @param {string} method @param {boolean} reqKa @param {bigint} tmo @param {bigint} status @param {ReadonlyMap<K, U>} hdrs @param {boolean} closes @param {string} path @param {bigint} size @caps (!io !fs-ro !actors) @returns {AcrHttp__HttpHandlerOut} */
function acr_http__sendFileZeroCopy(fd, method, reqKa, tmo, status, hdrs, closes, path, size) {
  const bodyless = al_or(statusNoBodyP(status), () => al_equal(method, "HEAD"));
  const ka = (al_truthy(statusInterimP(status)) ? null : reqKa);
  const kaEff = (al_truthy(ka) ? al_bool((!al_truthy(closes))) : null);
  const ft = formatHeadersTracked(
    hdrs,
    mapKeys(hdrs),
    [formatStatusLine(status)],
    null,
    null,
    null,
    null,
    true,
    true
  );
  const h1 = al_at(ft, 0n);
  const h2 = (al_truthy(statusNoBodyP(status)) ? h1 : cons(("content-length: " + al_str(size) + "\r\n"), h1));
  const h3 = cons((al_truthy(kaEff) ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2);
  const wire = bytesConcat(reverse(cons("\r\n", h3)));
  const bodyCnt = (al_truthy(bodyless) ? 0n : size);
  if (((bodyCnt + al_len(wire)) > 1152921504606846975n)) {
    return acr_http__acrHttpText(500n, "Internal Server Error");
  } else {
    const __xar_t18_tmp697 = net.acrNetSendfileStatus(fd, wire, path, 0n, bodyCnt, tmo);
    if ((__xar_t18_tmp697 === null)) {
      return new Map([[sym(":streamed"), true], [sym(":keep-alive"), null], [sym(":ok"), null]]);
    } else {
      const nw = __xar_t18_tmp697;
      if ((nw < 0n)) {
        return acr_http__acrHttpText(404n, "Not Found");
      } else {
        const ok = al_bool((nw === al_wrap((al_len(wire) + bodyCnt))));
        return new Map([
          [sym(":streamed"), true],
          [sym(":keep-alive"), (al_truthy(ok) ? kaEff : null)],
          [sym(":ok"), ok]
        ]);
      }
    }
  }
}

/**
 * Serves regular file path as a complete response from inside a handler. Handler Content-Length,
 * Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
 * if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
 * non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
 * HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
 * path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
 */
/** @template K, U @param {AcrHttp__HttpSendFileReq} rq @param {bigint} status0 @param {(ReadonlyMap<K, U> | null)} headers @param {string} path @caps (!io !actors !fs-ro !try) @returns {AcrHttp__HttpHandlerOut} */
function acr_http__acrHttpSendFile(rq, status0, headers, path) {
  const status = validHttpStatus(status0);
  const st = sysStat(path);
  const hdrs0 = ((headers === null) ? new Map() : headers);
  const closes = headersClosesConnP(hdrs0);
  const hdrs = stripFramingLoop(hdrs0, mapKeys(hdrs0));
  if (((st === null) || (!((nth(2n, st) & 61440n) === 32768n)))) {
    return acr_http__acrHttpText(404n, "Not Found");
  } else if ((head(st) > 1152921504606846975n)) {
    return acr_http__acrHttpText(500n, "Internal Server Error");
  } else {
    const __xar_t18_tmp697 = rq;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":tls-conn")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":tls-conn")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp698) && al_truthy(__xar_t18_tmp700))) {
      return acr_http__sendFileReadFallback(status, hdrs, closes, path);
    } else {
      const __xar_t18_tmp698_2 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697).get(sym(":fd")) ?? null) : null);
      const __xar_t18_tmp700_2 = (
        al_truthy(__xar_t18_tmp698_2)
          ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697).has(sym(":fd")) : true)
          : null
      );
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698_2) ? __xar_t18_tmp700_2 : null);
      const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
      const __xar_t18_tmp703 = (
        al_truthy(__xar_t18_tmp701)
          ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
          : null
      );
      const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
      const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
      const __xar_t18_tmp706 = (
        al_truthy(__xar_t18_tmp704)
          ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
          : null
      );
      const __xar_t18_tmp707 = (
        al_truthy(__xar_t18_tmp704)
          ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
          : null
      );
      const __xar_t18_tmp708 = (
        al_truthy(__xar_t18_tmp704)
          ? ((__xar_t18_tmp707 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp704)) {
        const __xar_t18_tmp709 = (al_truthy(__xar_t18_tmp706) ? __xar_t18_tmp705 : null);
        const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp708) ? __xar_t18_tmp707 : 15000n);
        const fd = __xar_t18_tmp699_2;
        const method = __xar_t18_tmp702;
        const reqKa = __xar_t18_tmp709;
        const tmo = __xar_t18_tmp710;
        return acr_http__sendFileZeroCopy(fd, method, reqKa, tmo, status, hdrs, closes, path, head(st));
      } else {
        return acr_http__sendFileReadFallback(status, hdrs, closes, path);
      }
    }
  }
}

/** Checks whether route method matches request method ("*" matches any method). */
// local
/** @param {string} routeMethod @param {string} reqMethod @returns {boolean} */
function acr_http__routeMethodOkP(routeMethod, reqMethod) {
  return (al_equal(routeMethod, "*") || al_equal(routeMethod, reqMethod));
}

/**
 * One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
 * The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
 */
class AcrHttp__Route {
  constructor(method, path, prefix, handler) {
    this.method = method;
    this.path = path;
    this.prefix = prefix;
    this.handler = handler;
    Object.freeze(this);
  }
}

/** Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method). */
/** @param {string} method @param {string} path @param {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} handler @caps !e @returns {AcrHttp__Route} */
function acr_http__acrHttpRoute(method, path, handler) {
  return acr_http__makeRoute(method, path, null, handler);
}

/** Builds a prefix route matching every request path that starts with path. */
/** @param {string} method @param {string} path @param {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} handler @caps !e @returns {AcrHttp__Route} */
function acr_http__acrHttpRoutePrefix(method, path, handler) {
  return acr_http__makeRoute(method, path, true, handler);
}

/** The rank lets earlier prefix and wildcard routes retain precedence over an exact hit. */
/** @typedef {ReadonlyMap<string, ReadonlyMap<string, bigint>>} AcrHttp__ExactRoutes */

/**
 * Index exact routes once, retaining the first declaration for each method/path pair.
 * Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
 */
// local
/** @param {readonly AcrHttp__Route[]} routes @param {bigint} rank @param {AcrHttp__ExactRoutes} exact @param {readonly bigint[]} dynamic @caps !e @returns {[AcrHttp__ExactRoutes, readonly bigint[]]} */
function acr_http__indexRoutes(routes, rank, exact, dynamic) {
  if ((routes === null)) {
    return cons(exact, reverse(dynamic));
  } else {
    const r = head(routes);
    const method = acr_http__routeMethod(r);
    const path = acr_http__routePath(r);
    if ((al_truthy(acr_http__routePrefix(r)) || al_equal(method, "*"))) {
      return acr_http__indexRoutes(tail(routes), al_wrap((rank + 1n)), exact, cons(rank, dynamic));
    } else {
      const paths = (() => {
        const __xar_t18_tmp697 = (exact.get(method) ?? null);
        if ((__xar_t18_tmp697 === null)) {
          return new Map();
        } else {
          const old = __xar_t18_tmp697;
          return old;
        }
      })();
      return acr_http__indexRoutes(tail(routes), al_wrap((rank + 1n)), (paths.has(path) ? exact : mapPut(exact, method, mapPut(paths, path, rank))), dynamic);
    }
  }
}

/**
 * The request fields a router reads. A router checks only these: the route handler it calls checks the request
 * as its own declaration demands, so a request is not checked twice on every call.
 */
/** @typedef {Map<symbol, *>} AcrHttp__RouteReq */

/**
 * Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
 * request to the handler unchecked here (see RouteReq).
 */
// local
/** @param {readonly AcrHttp__Route[]} routes @param {readonly bigint[]} dynamic @param {AcrHttp__RouteReq} req @param {string} method @param {string} path @param {(bigint | null)} exact @caps (!io !actors !e) @returns {AcrHttp__HttpHandlerOut} */
function acr_http__routeDispatchLoop(routes, dynamic, req, method, path, exact) {
  if (((dynamic === null) || ((!(exact === null)) && (head(dynamic) >= exact)))) {
    if ((exact === null)) {
      return acr_http__acrHttpText(404n, "Not Found");
    } else {
      return (acr_http__routeHandler(al_at(routes, exact)))(((0n === 1n) ? sym("req") : req));
    }
  } else {
    const r = al_at(routes, head(dynamic));
    if ((al_truthy(acr_http__routeMethodOkP(acr_http__routeMethod(r), method)) &&
      al_truthy((
        al_truthy(acr_http__routePrefix(r))
          ? startsWithP(path, acr_http__routePath(r))
          : al_equal(path, acr_http__routePath(r))
      )))) {
      return acr_http__routeHandler(r)(((0n === 1n) ? sym("req") : req));
    } else {
      return acr_http__routeDispatchLoop(routes, tail(dynamic), req, method, path, exact);
    }
  }
}

/**
 * Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
 * result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
 * second runtime check on every request, and they check only the RouteReq fields of the request.
 */
/** @param {readonly AcrHttp__Route[]} routes @caps (!io !actors !e) @returns {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} */
function acr_http__acrHttpRouterTyped(routes) {
  if (((!(routes === null)) &&
    (tail(routes) === null) &&
    (!al_truthy(acr_http__routePrefix(head(routes)))))) {
    const r = head(routes);
    const method = httpInternMethod(acr_http__routeMethod(r));
    const path = acr_http__routePath(r);
    const action = acr_http__routeHandler(r);
    const anyMethod = al_equal(method, "*");
    return ((req) => {
      const m = (req.get(sym(":method")) ?? null);
      const p = (req.get(sym(":path")) ?? null);
      if (((al_truthy(anyMethod) || al_eq(method, m) || al_equal(method, m)) &&
        (al_eq(path, p) || al_equal(path, p)))) {
        return action(((0n === 1n) ? sym("req") : req));
      } else {
        return acr_http__acrHttpText(404n, "Not Found");
      }
    });
  } else {
    const table = acr_http__indexRoutes(routes, 0n, new Map(), null);
    const exact = head(table);
    const dynamic = tail(table);
    const entries = vec(...routes);
    return ((req) => {
      const __xar_t18_tmp697 = req;
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
          : null
      );
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
      const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":path")) ?? null) : null);
      const __xar_t18_tmp703 = (
        al_truthy(__xar_t18_tmp701)
          ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":path")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp701) && al_truthy(__xar_t18_tmp703))) {
        const method = __xar_t18_tmp699;
        const path = __xar_t18_tmp702;
        const hit = (() => {
          const __xar_t18_tmp697_2 = (exact.get(method) ?? null);
          if ((__xar_t18_tmp697_2 === null)) {
            return null;
          } else {
            const byPath = __xar_t18_tmp697_2;
            return (byPath.get(path) ?? null);
          }
        })();
        return acr_http__routeDispatchLoop(entries, dynamic, req, method, path, hit);
      } else {
        throw new Error("Match failure");
      }
    });
  }
}

/**
 * Route table built from a legacy untyped route list: its handlers publish no effects, so the
 * table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
 */
/** @typedef {AcrHttp__Route} AcrHttp__LegacyRoute */

/** Keeps a legacy route's method/path typed: a non-string field can never match a request. */
// local
/** @template A @param {A} field @returns {string} */
function acr_http__routeFieldStr(field) {
  if (stringp(field)) {
    return al_str(field);
  } else {
    return "";
  }
}

/** Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary. */
// local
/** @param {Httprespheaders} h @returns {Httprespheaders} */
function acr_http__coerceRespHdrs(h) {
  return h;
}

/**
 * Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
 * :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
 */
// local
/** @template V @param {ReadonlyMap<string, V>} res @returns {AcrHttp__HttpHandlerOut} */
function acr_http__normalizeHandlerMap(res) {
  if ((res.has(sym(":streamed")) && (!((res.get(sym(":streamed")) ?? null) === null)))) {
    return new Map([
      [sym(":streamed"), true],
      [sym(":keep-alive"), (
        al_bool(res.has(sym(":keep-alive"))) &&
        al_bool((!((res.get(sym(":keep-alive")) ?? null) === null)))
      )],
      [sym(":ok"), (res.has(sym(":ok")) ? al_bool((!((res.get(sym(":ok")) ?? null) === null))) : true)]
    ]);
  } else {
    const s0 = (res.has(sym(":status")) ? (res.get(sym(":status")) ?? null) : 200n);
    const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
    const h0 = (res.has(sym(":headers")) ? (res.get(sym(":headers")) ?? null) : null);
    const hdrs = (mapp(h0) ? acr_http__coerceRespHdrs(h0) : new Map());
    const b0 = (res.has(sym(":body")) ? (res.get(sym(":body")) ?? null) : "");
    const body = (stringp(b0) ? b0 : "");
    return new Map([[sym(":status"), status], [sym(":headers"), hdrs], [sym(":body"), body]]);
  }
}

/**
 * True when a legacy handler's map already is a normalized buffered response: exactly the three fields
 * :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
 */
// local
/** @template V @param {ReadonlyMap<string, V>} res @returns {boolean} */
function acr_http__normalizedRespP(res) {
  const st = (res.get(sym(":status")) ?? null);
  return (
    (al_len(res) === 3n)
      ? (
        al_truthy(fixnump(st))
          ? (
            al_bool((st >= 100n)) &&
            (
              al_bool((st <= 999n)) &&
              (mapp((res.get(sym(":headers")) ?? null)) && stringp((res.get(sym(":body")) ?? null)))
            )
          )
          : null
      )
      : null
  );
}

/** Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record. */
// local
/** @param {AcrHttp__HttpResp} r @returns {AcrHttp__HttpResp} */
function acr_http__asHttpResp(r) {
  return r;
}

/** Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut. */
// local
/** @template H @param {H} handler @caps !dyn @returns {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} */
function acr_http__wrapLegacyHandler(handler) {
  return ((req) => {
    const out = ((0n === 1n) ? sym("fn") : handler)(((0n === 1n) ? sym("req") : req));
    const res = ((0n === 1n) ? sym("res") : out);
    if ((!mapp(res))) {
      return acr_http__acrHttpText(500n, "Invalid Handler Response");
    } else if (al_truthy(acr_http__normalizedRespP(res))) {
      return out;
    } else {
      return acr_http__normalizeHandlerMap(res);
    }
  });
}

/**
 * Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
 * normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
 */
// local
/** @template R @param {R} route0 @caps !dyn @returns {(AcrHttp__LegacyRoute | null)} */
function acr_http__legacyRoute(route0) {
  const route = ((0n === 1n) ? sym("route") : route0);
  if ((!pairp(route))) {
    return null;
  } else if (al_eq(head(route), sym("prefix"))) {
    return acr_http__makeRoute(
      acr_http__routeFieldStr(nth(1n, route)),
      acr_http__routeFieldStr(nth(2n, route)),
      true,
      acr_http__wrapLegacyHandler(nth(3n, route))
    );
  } else {
    const pattern = acr_http__routeFieldStr(nth(1n, route));
    const n = al_len(pattern);
    if (((n > 0n) && (al_at(pattern, al_wrap((n - 1n))) === 42n))) {
      return acr_http__makeRoute(
        acr_http__routeFieldStr(nth(0n, route)),
        al_sub(pattern, 0n, al_wrap((n - 1n))),
        true,
        acr_http__wrapLegacyHandler(nth(2n, route))
      );
    } else {
      return acr_http__makeRoute(
        acr_http__routeFieldStr(nth(0n, route)),
        pattern,
        null,
        acr_http__wrapLegacyHandler(nth(2n, route))
      );
    }
  }
}

/** Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries. */
// local
/** @template R @param {readonly R[]} routes @param {readonly AcrHttp__LegacyRoute[]} acc @caps !dyn @returns {readonly AcrHttp__LegacyRoute[]} */
function acr_http__legacyRoutes(routes, acc) {
  if ((routes === null)) {
    return reverse(acc);
  } else {
    const rt = acr_http__legacyRoute(head(routes));
    return acr_http__legacyRoutes(tail(routes), ((rt === null) ? acc : cons(rt, acc)));
  }
}

/** Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares. */
// local
/** @template H @param {string} method @param {bigint} plen @param {bigint} w0 @param {bigint} off1 @param {bigint} w1 @param {H} handler @caps !dyn @returns {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} */
function acr_http__legacySingleExact48(method, plen, w0, off1, w1, handler) {
  return ((req) => {
    if ((!mapp(req))) {
      return acr_http__acrHttpText(404n, "Not Found");
    } else {
      const m = (req.get(sym(":method")) ?? null);
      const p = (req.get(sym(":path")) ?? null);
      if (((al_eq(method, m) || al_equal(method, m)) &&
        stringp(p) &&
        al_eq(al_len(p), plen) &&
        al_eq(bytesU32At(p, 0n), w0) &&
        al_eq(bytesU32At(p, off1), w1))) {
        const out = ((0n === 1n) ? sym("fn") : handler)(((0n === 1n) ? sym("req") : req));
        const res = ((0n === 1n) ? sym("res") : out);
        if ((!mapp(res))) {
          return acr_http__acrHttpText(500n, "Invalid Handler Response");
        } else if ((al_eq(al_len(res), 3n) &&
          al_truthy((() => {
            const st = (res.get(sym(":status")) ?? null);
            return (al_truthy(fixnump(st)) ? (al_bool((st >= 100n)) && al_bool((st <= 999n))) : null);
          })()) &&
          mapp((res.get(sym(":headers")) ?? null)) &&
          stringp((res.get(sym(":body")) ?? null)))) {
          return out;
        } else {
          return acr_http__normalizeHandlerMap(res);
        }
      } else {
        return acr_http__acrHttpText(404n, "Not Found");
      }
    }
  });
}

/**
 * Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
 * typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
 */
// local
/** @template H @param {string} method0 @param {string} path @param {H} handler @caps !dyn @returns {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} */
function acr_http__legacySingleExactRouter(method0, path, handler) {
  const method = httpInternMethod(method0);
  const anyMethod = al_equal(method, "*");
  const plen = al_len(path);
  if (((!al_truthy(anyMethod)) && (plen >= 4n) && (plen <= 8n))) {
    return acr_http__legacySingleExact48(method, plen, bytesU32At(path, 0n), al_wrap((plen - 4n)), bytesU32At(path, al_wrap((plen - 4n))), handler);
  } else {
    return ((req) => {
      if ((!mapp(req))) {
        return acr_http__acrHttpText(404n, "Not Found");
      } else {
        const m = (req.get(sym(":method")) ?? null);
        const p = (req.get(sym(":path")) ?? null);
        if (((al_truthy(anyMethod) || al_eq(method, m) || al_equal(method, m)) &&
          stringp(p) &&
          (al_eq(path, p) || al_equal(path, p)))) {
          const out = ((0n === 1n) ? sym("fn") : handler)(((0n === 1n) ? sym("req") : req));
          const res = ((0n === 1n) ? sym("res") : out);
          if ((!mapp(res))) {
            return acr_http__acrHttpText(500n, "Invalid Handler Response");
          } else if (al_truthy(acr_http__normalizedRespP(res))) {
            return out;
          } else {
            return acr_http__normalizeHandlerMap(res);
          }
        } else {
          return acr_http__acrHttpText(404n, "Not Found");
        }
      }
    });
  }
}

/**
 * Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
 * Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
 */
/** @template R @param {readonly R[]} routes @caps (!io !actors !dyn) @returns {((a0: AcrHttp__HttpReq) => AcrHttp__HttpHandlerOut)} */
function acr_http__acrHttpRouter(routes) {
  if (((!(routes === null)) && (tail(routes) === null))) {
    const r0 = ((0n === 1n) ? sym("route") : head(routes));
    if ((pairp(r0) && (!(al_eq(head(r0), sym("prefix")))))) {
      const pat = acr_http__routeFieldStr(nth(1n, r0));
      const n = al_len(pat);
      if (((n > 0n) && (al_at(pat, al_wrap((n - 1n))) === 42n))) {
        return acr_http__acrHttpRouterTyped(acr_http__legacyRoutes(routes, null));
      } else {
        return acr_http__legacySingleExactRouter(acr_http__routeFieldStr(nth(0n, r0)), pat, nth(2n, r0));
      }
    } else {
      return acr_http__acrHttpRouterTyped(acr_http__legacyRoutes(routes, null));
    }
  } else {
    return acr_http__acrHttpRouterTyped(acr_http__legacyRoutes(routes, null));
  }
}

/**
 * Invokes the handler on every request, including cache hits, and reports whether to read again. The request
 * type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
 * second record check here; the handler checks it as its own declaration demands.
 */
// local
/** @template V, Q @param {bigint} fd @param {((a0: Q) => ReadonlyMap<string, V>)} handler @param {Q} req @param {boolean} ka @param {boolean} headP @param {bigint} wrTmo @caps (!io !actors !e) @returns {boolean} */
function acr_http__serveTcpRequest(fd, handler, req, ka, headP, wrTmo) {
  return acr_http__serveResponse(fd, handler(req), ka, headP, wrTmo);
}

/**
 * Writes one handler response and reports whether to read again.
 * An informational response ends the connection: it cannot be followed by another final response.
 */
// local
/** @template V @param {bigint} fd @param {ReadonlyMap<string, V>} resp @param {boolean} ka @param {boolean} headP @param {bigint} wrTmo @caps !io @returns {boolean} */
function acr_http__serveResponse(fd, resp, ka, headP, wrTmo) {
  if ((!mapp(resp))) {
    acr_http__writeHttpResponse(fd, acr_http__acrHttpText(500n, "Invalid Handler Response"), null, wrTmo, null);
    return null;
  } else if ((resp.has(sym(":streamed")) && (!((resp.get(sym(":streamed")) ?? null) === null)))) {
    return (
      al_truthy(ka)
        ? (
          al_bool(resp.has(sym(":keep-alive"))) &&
          al_bool((!((resp.get(sym(":keep-alive")) ?? null) === null)))
        )
        : null
    );
  } else {
    const s0 = (resp.has(sym(":status")) ? (resp.get(sym(":status")) ?? null) : 200n);
    const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
    const line = ((status === 200n) ? "HTTP/1.1 200 OK\r\n" : ((status === 404n) ? "HTTP/1.1 404 Not Found\r\n" : null));
    const h0 = (resp.has(sym(":headers")) ? (resp.get(sym(":headers")) ?? null) : null);
    const hdrs = (mapp(h0) ? acr_http__coerceRespHdrs(h0) : new Map());
    const typeLine = (
      ((!(line === null)) && (al_len(hdrs) === 1n))
        ? canonicalContentTypeLine((hdrs.get("content-type") ?? null))
        : null
    );
    const b0 = (resp.has(sym(":body")) ? (resp.get(sym(":body")) ?? null) : "");
    const body = (stringp(b0) ? b0 : "");
    if (((!(typeLine === null)) && (!(line === null)))) {
      const conn = (al_truthy(ka) ? "connection: keep-alive\r\n\r\n" : "connection: close\r\n\r\n");
      const wire = formatSimpleResponse(line, typeLine, conn, (al_truthy(headP) ? "" : body), al_len(body), null);
      return (al_truthy(acr_http__writeHttpWire(fd, wire, wrTmo)) ? ka : null);
    } else {
      const keep = (
        al_truthy(ka)
          ? (al_bool((!al_truthy(statusInterimP(status)))) && al_bool((!al_truthy(hdrsClosesConnP(hdrs)))))
          : null
      );
      return (
        al_truthy(acr_http__writeHttpResponseParts(fd, status, hdrs, body, keep, wrTmo, headP))
          ? keep
          : null
      );
    }
  }
}

/**
 * Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
 * resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
 */
/** @typedef {[bigint, string, (string | null), string, bigint, boolean, (Httprespheaders | null), (AcrHttp__HttpResp | null)]} AcrHttp__WireCache */

/** Start each connection with no response to reuse. */
// local
/** @returns {AcrHttp__WireCache} */
function acr_http__emptyWireCache() {
  return [0n, "", null, "", 0n, null, null, null];
}

/** Inspect a fresh response header map only when it is not the cached single-entry map. */
// local
/** @template H @param {H} headers0 @param {AcrHttp__WireCache} cache @returns {(string | null)} */
function acr_http__repeatContentType(headers0, cache) {
  const headers = ((0n === 1n) ? sym("headers") : headers0);
  const ch = al_at(cache, 6n);
  if (((!(ch === null)) && al_eq(headers, ch))) {
    return al_at(cache, 2n);
  } else if ((mapp(headers) && (al_len(headers) === 1n))) {
    const ct = (headers.get("content-type") ?? null);
    if (stringp(ct)) {
      return ct;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo. */
// local
/** @template V @param {bigint} fd @param {ReadonlyMap<string, V>} resp @param {boolean} headP @param {bigint} wrTmo @param {AcrHttp__WireCache} cache @caps !io @returns {(AcrHttp__WireCache | null)} */
function acr_http__serveKeepAliveMiss(fd, resp, headP, wrTmo, cache) {
  if (((!mapp(resp)) || (!((resp.get(sym(":streamed")) ?? null) === null)))) {
    if (al_truthy(acr_http__serveResponse(fd, resp, true, headP, wrTmo))) {
      return cache;
    } else {
      return null;
    }
  } else {
    return acr_http__serveFreshKeepAlive(fd, resp, headP, wrTmo, cache);
  }
}

/**
 * Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
 * when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
 * nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
 * nil, so each is looked up once.
 */
// local
/** @template V, Q @param {bigint} fd @param {((a0: Q) => ReadonlyMap<string, V>)} handler @param {Q} req @param {boolean} headP @param {bigint} wrTmo @param {AcrHttp__WireCache} cache @caps (!io !actors !e) @returns {(AcrHttp__WireCache | null)} */
function acr_http__serveKeepAlive(fd, handler, req, headP, wrTmo, cache) {
  const resp = handler(req);
  if ((al_eq(resp, al_at(cache, 7n)) && (!(resp === null)) && al_eq(headP, al_at(cache, 5n)))) {
    const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, al_at(cache, 3n), wrTmo);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const nw = __xar_t18_tmp697;
      if ((nw === al_at(cache, 4n))) {
        return cache;
      } else {
        return null;
      }
    }
  } else {
    return acr_http__serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
  }
}

/** serve-keep-alive for a buffered response map that is not the cached response object. */
// local
/** @template V @param {bigint} fd @param {ReadonlyMap<string, V>} resp @param {boolean} headP @param {bigint} wrTmo @param {AcrHttp__WireCache} cache @caps !io @returns {(AcrHttp__WireCache | null)} */
function acr_http__serveFreshKeepAlive(fd, resp, headP, wrTmo, cache) {
  const s0 = (resp.get(sym(":status")) ?? null);
  const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
  const hdrs0 = (resp.get(sym(":headers")) ?? null);
  const b0 = (resp.get(sym(":body")) ?? null);
  const body0 = (stringp(b0) ? b0 : "");
  const ct = acr_http__repeatContentType(hdrs0, cache);
  if (((!(ct === null)) &&
    (status === al_at(cache, 0n)) &&
    al_eq(body0, al_at(cache, 1n)) &&
    al_eq(ct, al_at(cache, 2n)) &&
    al_eq(headP, al_at(cache, 5n)))) {
    const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, al_at(cache, 3n), wrTmo);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const nw = __xar_t18_tmp697;
      if ((nw === al_at(cache, 4n))) {
        return cache;
      } else {
        return null;
      }
    }
  } else {
    const line = ((status === 200n) ? "HTTP/1.1 200 OK\r\n" : ((status === 404n) ? "HTTP/1.1 404 Not Found\r\n" : null));
    const typeLine = (((!(line === null)) && (!(ct === null))) ? canonicalContentTypeLine(ct) : null);
    if (((!(line === null)) && (!(typeLine === null)) && stringp(ct))) {
      const wire = formatSimpleResponse(
        line,
        typeLine,
        "connection: keep-alive\r\n\r\n",
        (al_truthy(headP) ? "" : body0),
        al_len(body0),
        null
      );
      if (al_truthy(acr_http__writeHttpWire(fd, wire, wrTmo))) {
        return [
          ((status === 200n) ? 200n : 404n),
          body0,
          ct,
          wire,
          al_len(wire),
          headP,
          (mapp(hdrs0) ? acr_http__coerceRespHdrs(hdrs0) : null),
          (
            al_truthy(acr_http__normalizedRespP(resp))
              ? acr_http__asHttpResp(((0n === 1n) ? sym("resp") : resp))
              : null
          )
        ];
      } else {
        return null;
      }
    } else if (al_truthy(acr_http__serveResponse(fd, resp, true, headP, wrTmo))) {
      return cache;
    } else {
      return null;
    }
  }
}

/** Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check. */
// local
/** @param {bigint} w @returns {boolean} */
function acr_http__visNospWord7P(w) {
  const high = 36170086419038336n;
  return (
    al_bool(((w & high) === 0n)) &&
    (
      al_bool(((al_wrap(((w | high) - 9325100404908321n)) & high) === high)) &&
      al_bool(((al_wrap((w + 282578800148737n)) & high) === 0n))
    )
  );
}

/** Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow). */
// local
/** @param {bigint} w @returns {boolean} */
function acr_http__visWord7P(w) {
  const high = 36170086419038336n;
  return (
    al_bool(((w & high) === 0n)) &&
    (
      al_bool(((al_wrap(((w | high) - 9042521604759584n)) & high) === high)) &&
      al_bool(((al_wrap((w + 282578800148737n)) & high) === 0n))
    )
  );
}

/** Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop. */
// local
/** @template V, U, R @param {bigint} fd @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} remReqs @param {string} nwire @param {ReadonlyMap<string, U>} nreq @param {Httpheaders} nhdrs @param {Deltamemo} memo @param {boolean} headP @param {bigint} want @param {bigint} rdTmo @param {bigint} wrTmo @param {AcrHttp__WireCache} cache @param {string} cwire @param {bigint} cwlen @param {R} cresp @caps (!io !actors !e) @returns {string} */
function acr_http__connServeDeltaEnter(fd, handler, cfg, remReqs, nwire, nreq, nhdrs, memo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp) {
  const resp = handler(((0n === 1n) ? sym("req") : nreq));
  const wlen = al_len(nwire);
  const suflen = al_at(memo, 3n);
  const wel = al_wrap((wlen - suflen));
  const wtail7 = ((wel >= 7n) ? bytesU56At(nwire, al_wrap((wel - 7n))) : -1n);
  if (((!(cresp === null)) && al_eq(resp, cresp))) {
    const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wrTmo);
    if ((__xar_t18_tmp697 === null)) {
      return sym("done");
    } else {
      const nw = __xar_t18_tmp697;
      if ((nw === cwlen)) {
        return acr_http__connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0n), al_at(memo, 1n), al_at(memo, 2n), suflen, al_at(memo, 4n), headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
      } else {
        return sym("done");
      }
    }
  } else {
    const __xar_t18_tmp697 = acr_http__serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
    if ((__xar_t18_tmp697 === null)) {
      return sym("done");
    } else {
      const nc = __xar_t18_tmp697;
      return acr_http__connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0n), al_at(memo, 1n), al_at(memo, 2n), suflen, al_at(memo, 4n), headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
    }
  }
}

/** Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs. */
// local
/** @param {string} chunk @param {bigint} vlo0 @param {bigint} nel @returns {(string | null)} */
function acr_http__memoExtractSlow(chunk, vlo0, nel) {
  const vl = al_wrap((nel - vlo0));
  if ((!(al_truthy(((vl <= 0n) ? true : (((vl >= 8n) && (vl <= 14n)) ? (
    (al_truthy(acr_http__visWord7P(bytesU56At(chunk, vlo0))) &&
      al_truthy(acr_http__visWord7P(bytesU56At(chunk, al_wrap((nel - 7n))))))
      ? true
      : httpNoCtlP(chunk, vlo0, nel)
  ) : (((vl <= 7n) &&
    (nel >= 7n) &&
    al_truthy(acr_http__visWord7P(bytesU56At(chunk, al_wrap((nel - 7n)))))) ? true : httpNoCtlP(chunk, vlo0, nel)))))))) {
    return null;
  } else {
    const v1 = al_wrap((vlo0 + 1n));
    const vlo = (
      ((vlo0 < nel) && (al_at(chunk, vlo0) <= 32n))
        ? (
          ((al_at(chunk, vlo0) === 32n) && (v1 < nel) && (al_at(chunk, v1) > 32n))
            ? v1
            : httpTrimLeft(chunk, vlo0, nel)
        )
        : vlo0
    );
    const vhi = (
      ((nel > vlo) && (al_at(chunk, al_wrap((nel - 1n))) <= 32n))
        ? httpTrimRight(chunk, vlo, nel)
        : nel
    );
    if ((vlo < vhi)) {
      return al_sub(chunk, vlo, vhi);
    } else {
      return "";
    }
  }
}

/**
 * Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
 * large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
 */
// local
/** @template V, U, R @param {bigint} fd @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} remReqs @param {string} wire @param {bigint} wlen @param {bigint} wtail7 @param {ReadonlyMap<string, U>} req @param {Httpheaders} hdrs @param {string} pre @param {string} suf @param {bigint} vlo0 @param {bigint} suflen @param {string} key @param {boolean} headP @param {bigint} want @param {bigint} rdTmo @param {bigint} wrTmo @param {AcrHttp__WireCache} cache @param {string} cwire @param {bigint} cwlen @param {R} cresp @caps (!io !actors !e) @returns {string} */
function acr_http__connServeMemo(fd, handler, cfg, remReqs, wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp) {
  const chunk = acr_http____acr_rt_tcp_read(fd, want, rdTmo);
  if ((!stringp(chunk))) {
    return sym("timeout");
  } else {
    const cn = al_len(chunk);
    const nel = al_wrap((cn - suflen));
    if ((cn === 0n)) {
      return sym("eof");
    } else if ((remReqs <= 1n)) {
      return acr_http__connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
    } else if (((cn > 256n) ||
      (nel < vlo0) ||
      (!(al_truthy(stringEqAt(chunk, nel, suf)))) ||
      (!(al_truthy(stringEqAt(chunk, 0n, pre)))))) {
      const [st, nreq, nhdrs, nmemo] = tryDeltaStep(chunk, wire, req, hdrs, key);
      if (((st === 2n) && (!(nmemo === null)))) {
        return acr_http__connServeDeltaEnter(fd, handler, cfg, remReqs, chunk, nreq, nhdrs, nmemo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
      } else {
        return acr_http__connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
      }
    } else {
      const hasT7 = al_bool((nel >= 7n));
      const tail7 = (al_truthy(hasT7) ? bytesU56At(chunk, al_wrap((nel - 7n))) : -1n);
      const sameVal = (
        (cn === wlen)
          ? (
            (vlo0 === nel)
              ? true
              : (
                al_truthy((
                  (al_truthy(hasT7) && (wtail7 >= 0n))
                    ? al_bool((tail7 === wtail7))
                    : al_bool((al_at(chunk, al_wrap((nel - 1n))) === al_at(wire, al_wrap((nel - 1n)))))
                ))
                  ? al_bool((httpCommonPrefixLen(chunk, wire, vlo0, nel) === nel))
                  : null
              )
          )
          : null
      );
      if (al_truthy(sameVal)) {
        const resp = handler(((0n === 1n) ? sym("req") : req));
        if (((!(cresp === null)) && al_eq(resp, cresp))) {
          const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wrTmo);
          if ((__xar_t18_tmp697 === null)) {
            return sym("done");
          } else {
            const nw = __xar_t18_tmp697;
            if ((nw === cwlen)) {
              return acr_http__connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
            } else {
              return sym("done");
            }
          }
        } else {
          const __xar_t18_tmp697 = acr_http__serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
          if ((__xar_t18_tmp697 === null)) {
            return sym("done");
          } else {
            const nc = __xar_t18_tmp697;
            return acr_http__connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
          }
        }
      } else {
        const vl = al_wrap((nel - vlo0));
        const val = (((vl >= 8n) &&
          (vl <= 14n) &&
          al_truthy(hasT7) &&
          al_truthy(acr_http__visNospWord7P(bytesU56At(chunk, vlo0))) &&
          al_truthy(acr_http__visNospWord7P(tail7))) ? al_sub(chunk, vlo0, nel) : (((vl > 0n) && (vl <= 7n) && al_truthy(hasT7) && al_truthy(acr_http__visNospWord7P(tail7))) ? al_sub(chunk, vlo0, nel) : acr_http__memoExtractSlow(chunk, vlo0, nel)));
        if ((val === null)) {
          const [st, nreq, nhdrs, nmemo] = tryDeltaStep(chunk, wire, req, hdrs, key);
          if (((st === 2n) && (!(nmemo === null)))) {
            return acr_http__connServeDeltaEnter(fd, handler, cfg, remReqs, chunk, nreq, nhdrs, nmemo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
          } else {
            return acr_http__connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
          }
        } else {
          const nhdrs = mapPut(hdrs, key, val);
          const nreq = mapPut(req, sym(":headers"), ((0n === 1n) ? (req.get(sym(":headers")) ?? null) : nhdrs));
          const resp = handler(((0n === 1n) ? sym("req") : nreq));
          if (((!(cresp === null)) && al_eq(resp, cresp))) {
            const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wrTmo);
            if ((__xar_t18_tmp697 === null)) {
              return sym("done");
            } else {
              const nw = __xar_t18_tmp697;
              if ((nw === cwlen)) {
                return acr_http__connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
              } else {
                return sym("done");
              }
            }
          } else {
            const __xar_t18_tmp697 = acr_http__serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
            if ((__xar_t18_tmp697 === null)) {
              return sym("done");
            } else {
              const nc = __xar_t18_tmp697;
              return acr_http__connServeMemo(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
            }
          }
        }
      }
    }
  }
}

/**
 * Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
 * header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
 */
// local
/** @template V, U, R @param {bigint} fd @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} remReqs @param {string} wire @param {bigint} wlen @param {ReadonlyMap<string, U>} req @param {Httpheaders} hdrs @param {boolean} headP @param {bigint} want @param {bigint} rdTmo @param {bigint} wrTmo @param {AcrHttp__WireCache} cache @param {string} cwire @param {bigint} cwlen @param {R} cresp @caps (!io !actors !e) @returns {string} */
function acr_http__connServeExact(fd, handler, cfg, remReqs, wire, wlen, req, hdrs, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp) {
  const chunk = acr_http____acr_rt_tcp_read(fd, want, rdTmo);
  if ((!stringp(chunk))) {
    return sym("timeout");
  } else {
    const cn = al_len(chunk);
    if ((cn === 0n)) {
      return sym("eof");
    } else if ((remReqs <= 1n)) {
      return acr_http__connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
    } else if (((!(cn === wlen)) || (!(al_truthy(stringEqAt(chunk, 0n, wire)))))) {
      const [st, nreq, nhdrs, nmemo] = tryDeltaStep(chunk, wire, req, hdrs, "");
      if (((st === 2n) && (!(nmemo === null)))) {
        return acr_http__connServeDeltaEnter(fd, handler, cfg, remReqs, chunk, nreq, nhdrs, nmemo, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
      } else {
        return acr_http__connServeLoop(fd, chunk, 0n, handler, cfg, remReqs, cache, makePrevReq(((0n === 1n) ? sym("req") : req), wire));
      }
    } else {
      const resp = handler(((0n === 1n) ? sym("req") : req));
      if (((!(cresp === null)) && al_eq(resp, cresp))) {
        const __xar_t18_tmp697 = acr_http____acr_rt_tcp_write(fd, cwire, wrTmo);
        if ((__xar_t18_tmp697 === null)) {
          return sym("done");
        } else {
          const nw = __xar_t18_tmp697;
          if ((nw === cwlen)) {
            return acr_http__connServeExact(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, req, hdrs, headP, want, rdTmo, wrTmo, cache, cwire, cwlen, cresp);
          } else {
            return sym("done");
          }
        }
      } else {
        const __xar_t18_tmp697 = acr_http__serveKeepAliveMiss(fd, resp, headP, wrTmo, cache);
        if ((__xar_t18_tmp697 === null)) {
          return sym("done");
        } else {
          const nc = __xar_t18_tmp697;
          return acr_http__connServeExact(fd, handler, cfg, al_wrap((remReqs - 1n)), wire, wlen, req, hdrs, headP, want, rdTmo, wrTmo, nc, al_at(nc, 3n), al_at(nc, 4n), (al_eq(headP, al_at(nc, 5n)) ? al_at(nc, 7n) : null));
        }
      }
    }
  }
}

/**
 * Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
 * on the connection, the template of the next request record (no-prev-req before the first).
 */
// local
/** @template V @param {bigint} fd @param {string} buf @param {bigint} start @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} remReqs @param {AcrHttp__WireCache} cache @param {Tcpreq} prev @caps (!io !actors !e) @returns {string} */
function acr_http__connServeLoop(fd, buf, start, handler, cfg, remReqs, cache, prev) {
  if ((remReqs <= 0n)) {
    return sym("max-requests");
  } else {
    const __xar_t18_tmp697 = cfg;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":read-timeout-ms")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":read-timeout-ms")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
        : null
    );
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp697).get(sym(":max-header-bytes")) ?? null)
        : null
    );
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":max-header-bytes")) : true)
        : null
    );
    const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
    const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":max-body-bytes")) ?? null) : null);
    const __xar_t18_tmp709 = (
      al_truthy(__xar_t18_tmp707)
        ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":max-body-bytes")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp707) && al_truthy(__xar_t18_tmp709))) {
      const rdTmo = __xar_t18_tmp699;
      const wrTmo = __xar_t18_tmp702;
      const maxHdr = __xar_t18_tmp705;
      const maxBody = __xar_t18_tmp708;
      const rr = readHttpRequestFrom(fd, buf, start, rdTmo, maxHdr, maxBody, wrTmo, prev);
      const req0 = al_at(rr, 2n);
      if (((!(al_eq(al_at(rr, 0n), sym("ok")))) || (req0 === null))) {
        const tag = al_at(rr, 0n);
        if (al_eq(tag, sym("too-large"))) {
          acr_http__writeHttpResponse(fd, acr_http__acrHttpText(431n, "Request Header Fields Too Large"), null, wrTmo, null);
        } else if (al_eq(tag, sym("body-too-large"))) {
          acr_http__writeHttpResponse(fd, acr_http__acrHttpText(413n, "Content Too Large"), null, wrTmo, null);
        } else if (al_eq(tag, sym("bad-request"))) {
          acr_http__writeHttpResponse(fd, acr_http__acrHttpText(400n, "Bad Request"), null, wrTmo, null);
        } else {
          null;
        }
        return tag;
      } else {
        const __xar_t18_tmp697_2 = req0;
        const __xar_t18_tmp698_2 = (__xar_t18_tmp697_2 instanceof Map);
        const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697_2).get(sym(":keep-alive")) ?? null) : null);
        const __xar_t18_tmp700_2 = (
          al_truthy(__xar_t18_tmp698_2)
            ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697_2).has(sym(":keep-alive")) : true)
            : null
        );
        const __xar_t18_tmp701_2 = (al_truthy(__xar_t18_tmp698_2) ? __xar_t18_tmp700_2 : null);
        const __xar_t18_tmp702_2 = (al_truthy(__xar_t18_tmp701_2) ? ((__xar_t18_tmp697_2).get(sym(":method")) ?? null) : null);
        const __xar_t18_tmp703_2 = (
          al_truthy(__xar_t18_tmp701_2)
            ? ((__xar_t18_tmp702_2 === null) ? (__xar_t18_tmp697_2).has(sym(":method")) : true)
            : null
        );
        const __xar_t18_tmp704_2 = (al_truthy(__xar_t18_tmp701_2) ? __xar_t18_tmp703_2 : null);
        const __xar_t18_tmp705_2 = (al_truthy(__xar_t18_tmp704_2) ? ((__xar_t18_tmp697_2).get(sym(":headers")) ?? null) : null);
        const __xar_t18_tmp706_2 = (
          al_truthy(__xar_t18_tmp704_2)
            ? ((__xar_t18_tmp705_2 === null) ? (__xar_t18_tmp697_2).has(sym(":headers")) : true)
            : null
        );
        if ((al_truthy(__xar_t18_tmp704_2) && al_truthy(__xar_t18_tmp706_2))) {
          const reqKa = __xar_t18_tmp699_2;
          const method = __xar_t18_tmp702_2;
          const hdrs = __xar_t18_tmp705_2;
          const nextBuf = al_at(rr, 3n);
          const nextStart = al_at(rr, 4n);
          const ka = (al_truthy(reqKa) ? al_bool((remReqs > 1n)) : null);
          const req = (al_eq(reqKa, ka) ? req0 : mapPut(req0, sym(":keep-alive"), ka));
          const headP = al_equal(method, "HEAD");
          if ((!al_truthy(ka))) {
            acr_http__serveTcpRequest(fd, handler, req, null, headP, wrTmo);
            return sym("done");
          } else {
            const __xar_t18_tmp697_3 = acr_http__serveKeepAlive(fd, handler, req, headP, wrTmo, cache);
            if ((__xar_t18_tmp697_3 === null)) {
              return sym("done");
            } else {
              const next = __xar_t18_tmp697_3;
              if (al_truthy(al_at(rr, 5n))) {
                const lim = al_wrap((maxHdr + 4n));
                return acr_http__connServeExact(fd, handler, cfg, al_wrap((remReqs - 1n)), nextBuf, al_len(nextBuf), req, hdrs, headP, ((lim < 4096n) ? lim : 4096n), rdTmo, wrTmo, next, al_at(next, 3n), al_at(next, 4n), (al_eq(headP, al_at(next, 5n)) ? al_at(next, 7n) : null));
              } else {
                return acr_http__connServeLoop(fd, nextBuf, nextStart, handler, cfg, al_wrap((remReqs - 1n)), next, rr);
              }
            }
          }
        } else {
          throw new Error("Match failure");
        }
      }
    } else {
      throw new Error("Match failure");
    }
  }
}

/**
 * RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
 * response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
 * some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
 * is graceful. Returns nil only when that budget ran out.
 */
// local
/** @param {bigint} fd @param {bigint} firstMs @caps !io @returns {boolean} */
function acr_http__lingerDrain(fd, firstMs) {
  const first = net.acrTcpReadOpt(fd, 65536n, firstMs);
  if (((first === null) || (al_len(first) === 0n))) {
    return true;
  } else {
    return acr_http__lingerDrainLoop(fd, al_wrap((sysTimeNs() + 1000000000n)));
  }
}

/** Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns. */
// local
/** @param {bigint} fd @param {bigint} deadlineNs @caps !io @returns {boolean} */
function acr_http__lingerDrainLoop(fd, deadlineNs) {
  const leftMs = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
  if ((leftMs <= 0n)) {
    return null;
  } else {
    const chunk = net.acrTcpReadOpt(fd, 65536n, ((leftMs < 100n) ? leftMs : 100n));
    if (((chunk === null) || (al_len(chunk) === 0n))) {
      return true;
    } else {
      return acr_http__lingerDrainLoop(fd, deadlineNs);
    }
  }
}

/**
 * Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
 * per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
 * and notifies reaper before exiting.
 */
// local
/** @template V @param {bigint} fd @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {Pid<AcrHttp__HttpReaperMsg>} reaper @caps (!io !actors !e) @returns {string} */
function acr_http__connActor(fd, handler, cfg, reaper) {
  {
    const tag = acr_http__connServeLoop(fd, "", 0n, handler, cfg, (cfg.get(sym(":max-keep-alive-requests")) ?? null), acr_http__emptyWireCache(), noPrevReq());
    if ((al_eq(tag, sym("eof")) || al_eq(tag, sym("eof-partial")))) {
      null;
    } else if ((al_eq(tag, sym("too-large")) ||
      al_eq(tag, sym("body-too-large")) ||
      al_eq(tag, sym("bad-request")))) {
      acr_http__lingerDrain(fd, 20n);
    } else {
      acr_http__lingerDrain(fd, 0n);
    }
  }
  net.acrTcpClose(fd);
  send(reaper, cons(sym("closed"), cons(self(), null)));
  return sym("ok");
}

/** Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown. */
// local
/** @template M @param {ReadonlyMap<Pid<M>, bigint>} active @param {readonly Pid<M>[]} pids @caps (!io !actors) @returns {boolean} */
function acr_http__reaperKillAll(active, pids) {
  if ((pids === null)) {
    return true;
  } else {
    const cpid = head(pids);
    const cfd = (active.get(cpid) ?? null);
    if ((cfd >= 0n)) {
      net.acrTcpClose(cfd);
    }
    sup.exitActor(cpid, sym("kill"));
    return acr_http__reaperKillAll(active, tail(pids));
  }
}

/** Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets. */
// local
/** @param {ReadonlyMap<Pid<AcrHttp__HttpConnMsg>, bigint>} active @param {bigint} deadlineNs @caps (!io !actors) @returns {boolean} */
function acr_http__reaperAwaitDowns(active, deadlineNs) {
  if ((al_len(active) === 0n)) {
    return true;
  } else {
    const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
    if ((remMs <= 0n)) {
      return null;
    } else {
      const __xar_t18_tmp697 = recvTimeout(remMs);
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const got = __xar_t18_tmp697;
        const msg = tail(got);
        if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
          const cpid = nth(1n, msg);
          return acr_http__reaperAwaitDowns(((al_truthy(pidp(cpid)) && active.has(cpid)) ? mapDel(active, cpid) : active), deadlineNs);
        } else if ((numberp(msg) && (!f64p(msg)))) {
          net.acrTcpClose(msg);
          return acr_http__reaperAwaitDowns(active, deadlineNs);
        } else if ((pairp(msg) && al_eq(head(msg), sym("accept")))) {
          net.acrTcpClose(nth(1n, msg));
          return acr_http__reaperAwaitDowns(active, deadlineNs);
        } else {
          return acr_http__reaperAwaitDowns(active, deadlineNs);
        }
      }
    }
  }
}

/**
 * Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
 * that a concurrent stop's own drain request is answered at once (this drain has just covered it).
 */
// local
/** @template H @param {readonly H[]} held @caps !actors @returns {boolean} */
function acr_http__reaperDrainFinish(held) {
  if ((held === null)) {
    return true;
  } else {
    const msg = ((0n === 1n) ? sym("held") : head(held));
    if ((pairp(msg) && al_eq(head(msg), sym("drain")))) {
      send(nth(2n, msg), [sym("reaper-drained"), self()]);
    } else {
      send(self(), msg);
    }
    return acr_http__reaperDrainFinish(tail(held));
  }
}

/**
 * Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
 * 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
 * twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
 * exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
 * Returns the updated active map.
 */
// local
/** @template M, A, H @param {ReadonlyMap<Pid<M>, bigint>} active @param {bigint} pending @param {readonly A[]} acked @param {bigint} deadlineNs @param {readonly H[]} held @caps (!io !actors) @returns {ReadonlyMap<Pid<M>, bigint>} */
function acr_http__reaperDrain(active, pending, acked, deadlineNs, held) {
  const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
  if (((pending <= 0n) || (remMs <= 0n))) {
    acr_http__reaperDrainFinish(reverse(held));
    return active;
  } else {
    const got = recvTimeout(remMs);
    if ((got === null)) {
      acr_http__reaperDrainFinish(reverse(held));
      return active;
    } else {
      const msg = tail(got);
      if ((numberp(msg) && (!f64p(msg)))) {
        net.acrTcpClose(msg);
        return acr_http__reaperDrain(active, pending, acked, deadlineNs, held);
      } else if ((pairp(msg) && (al_eq(head(msg), sym("accept")) || al_eq(head(msg), sym("accept-fd"))))) {
        net.acrTcpClose(nth(1n, msg));
        return acr_http__reaperDrain(active, pending, acked, deadlineNs, held);
      } else if ((pairp(msg) && al_eq(head(msg), sym("drained")))) {
        const from = nth(1n, msg);
        if (al_truthy(member(from, acked))) {
          return acr_http__reaperDrain(active, pending, acked, deadlineNs, held);
        } else {
          return acr_http__reaperDrain(active, al_wrap((pending - 1n)), cons(from, acked), deadlineNs, held);
        }
      } else if ((pairp(msg) && al_eq(head(msg), sym("closed")))) {
        const cpid = nth(1n, msg);
        return acr_http__reaperDrain((active.has(cpid) ? mapDel(active, cpid) : active), pending, acked, deadlineNs, held);
      } else if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
        const cpid = nth(1n, msg);
        if (active.has(cpid)) {
          const cfd = (active.get(cpid) ?? null);
          if (((!(al_eq(nth(2n, msg), sym("normal")))) && (cfd >= 0n))) {
            net.acrTcpClose(cfd);
          }
          return acr_http__reaperDrain(mapDel(active, cpid), pending, acked, deadlineNs, held);
        } else {
          return acr_http__reaperDrain(active, pending, acked, deadlineNs, held);
        }
      } else {
        return acr_http__reaperDrain(active, pending, acked, deadlineNs, cons(msg, held));
      }
    }
  }
}

/** Waits for the acceptor drain only once per reaper. */
// local
/** @param {ReadonlyMap<Pid<AcrHttp__HttpConnMsg>, bigint>} active @param {bigint} n @param {boolean} drained @caps (!io !actors) @returns {ReadonlyMap<Pid<AcrHttp__HttpConnMsg>, bigint>} */
function acr_http__reaperStartDrain(active, n, drained) {
  if (al_truthy(drained)) {
    return active;
  } else {
    return acr_http__reaperDrain(active, n, null, (sysTimeNs() + 3000000000n), null);
  }
}

/** Spawns connection actors and closes their sockets if they crash. */
// local
/** @template V @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {Pid<AcrHttp__HttpReaperMsg>} reaperSelf @param {ReadonlyMap<Pid<AcrHttp__HttpConnMsg>, bigint>} active @param {boolean} drained @caps (!io !actors !e) @returns {string} */
function acr_http__connReaperLoop(handler, cfg, reaperSelf, active, drained) {
  const msg = recv();
  if (((numberp(msg) && (!f64p(msg))) || (pairp(msg) && al_eq(head(msg), sym("accept"))))) {
    const cfd = (pairp(msg) ? nth(1n, msg) : msg);
    if (al_truthy(drained)) {
      net.acrTcpClose(cfd);
      return acr_http__connReaperLoop(handler, cfg, reaperSelf, active, true);
    } else {
      const cpid = spawn(
        (() => {
          return acr_http__connActor(cfd, handler, cfg, reaperSelf);
        }),
        null
      );
      monitor(cpid);
      return acr_http__connReaperLoop(handler, cfg, reaperSelf, mapPut(active, cpid, cfd), null);
    }
  } else if ((pairp(msg) && al_eq(head(msg), sym("closed")))) {
    const cpid = nth(1n, msg);
    const nextActive = (active.has(cpid) ? mapDel(active, cpid) : active);
    return acr_http__connReaperLoop(handler, cfg, reaperSelf, nextActive, drained);
  } else if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
    const cpid = nth(1n, msg);
    const reason = nth(2n, msg);
    if (active.has(cpid)) {
      if ((!(al_eq(reason, sym("normal"))))) {
        net.acrTcpClose((active.get(cpid) ?? null));
      }
      return acr_http__connReaperLoop(handler, cfg, reaperSelf, mapDel(active, cpid), drained);
    } else {
      return acr_http__connReaperLoop(handler, cfg, reaperSelf, active, drained);
    }
  } else if ((pairp(msg) && al_eq(head(msg), sym("drain")))) {
    const next = acr_http__reaperStartDrain(active, nth(1n, msg), drained);
    send(nth(2n, msg), [sym("reaper-drained"), reaperSelf]);
    return acr_http__connReaperLoop(handler, cfg, reaperSelf, next, true);
  } else if ((pairp(msg) && al_eq(head(msg), sym("stop")))) {
    acr_http__reaperKillAll(active, mapKeys(active));
    acr_http__reaperAwaitDowns(active, (sysTimeNs() + 2000000000n));
    send(nth(1n, msg), [sym("reaper-stopped"), reaperSelf]);
    return sym("stopped");
  } else {
    return acr_http__connReaperLoop(handler, cfg, reaperSelf, active, drained);
  }
}

/**
 * True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
 * A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
 */
// local
/** @param {bigint} lfd @caps !io @returns {boolean} */
function acr_http__listenerClosedP(lfd) {
  return al_bool((net.acrTcpReadOpt(lfd, 0n, 0n) === null));
}

/** A drained acceptor holds no socket and only waits for the supervisor to terminate it. */
// local
/** @caps !actors @returns {string} */
function acr_http__acceptorPark() {
  const _m = recv();
  return acr_http__acceptorPark();
}

/**
 * Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
 * once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
 * the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
 */
// local
/** @param {bigint} lfd @param {Pid<AcrHttp__HttpReaperMsg>} reaper @param {bigint} pollMs @caps (!io !actors) @returns {string} */
function acr_http__acceptLoopActor(lfd, reaper, pollMs) {
  const __xar_t18_tmp697 = net.acrTcpAcceptOpt(lfd, pollMs);
  if ((__xar_t18_tmp697 === null)) {
    if (al_truthy(acr_http__listenerClosedP(lfd))) {
      send(reaper, cons(sym("drained"), cons(self(), null)));
      return acr_http__acceptorPark();
    } else {
      return acr_http__acceptLoopActor(lfd, reaper, pollMs);
    }
  } else {
    const cfd = __xar_t18_tmp697;
    send(reaper, cfd);
    return acr_http__acceptLoopActor(lfd, reaper, pollMs);
  }
}

/** Closes every listener acquired by this server, including partial groups on bind failure. */
// local
/** @param {readonly bigint[]} listeners @caps !io @returns {boolean} */
function acr_http__closeHttpListeners(listeners) {
  if ((listeners === null)) {
    return true;
  } else {
    net.acrTcpClose(head(listeners));
    return acr_http__closeHttpListeners(tail(listeners));
  }
}

/** Binds the rest of a reuseport group to the first socket's address and actual port. */
// local
/** @param {bigint} port @param {bigint} remaining @param {readonly bigint[]} listeners @caps !io @returns {readonly bigint[]} */
function acr_http__bindHttpListeners(port, remaining, listeners) {
  if ((remaining <= 0n)) {
    return reverse(listeners);
  } else {
    const __xar_t18_tmp697 = net.acrTcpListenReuseportOpt(port);
    if ((__xar_t18_tmp697 === null)) {
      acr_http__closeHttpListeners(listeners);
      return null;
    } else {
      const lp = __xar_t18_tmp697;
      return acr_http__bindHttpListeners(port, al_wrap((remaining - 1n)), cons(head(lp), listeners));
    }
  }
}

/** Repeats a shared listener for concurrent accept actors without binding the port again. */
// local
/** @param {bigint} fd @param {bigint} n @returns {readonly bigint[]} */
function acr_http__httpSharedListeners(fd, n) {
  if ((n <= 0n)) {
    return null;
  } else {
    return cons(fd, acr_http__httpSharedListeners(fd, al_wrap((n - 1n))));
  }
}

/**
 * Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
 * distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
 * Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
 */
// local
/** @param {readonly bigint[]} listeners @param {Pid<AcrHttp__HttpReaperMsg>} reaper @param {bigint} pollMs @param {bigint} idx @caps (!io !actors !e) @ensures al_truthy(sup.childspec(sym, sym, Bange)) @returns {readonly unknown[]} */
function acr_http__httpListenerSpecs(listeners, reaper, pollMs, idx) {
  if ((listeners === null)) {
    return null;
  } else {
    return cons(
      sup.acrChildSpec(
        stringToSymbol(("http-listener-" + al_str(idx))),
        (() => {
          return acr_http__acceptLoopActor(head(listeners), reaper, pollMs);
        })
      ),
      acr_http__httpListenerSpecs(tail(listeners), reaper, pollMs, al_wrap((idx + 1n)))
    );
  }
}

/** Build an HttpCfg record from optional startup options. */
// local
/** @param {(AcrHttp__HttpStartOpts | null)} opts @returns {Httpcfg} */
function acr_http__buildHttpCfg(opts) {
  const __xar_t18_tmp697 = opts;
  if ((__xar_t18_tmp697 === null)) {
    return new Map([
      [sym(":read-timeout-ms"), 15000n],
      [sym(":write-timeout-ms"), 15000n],
      [sym(":max-header-bytes"), 65536n],
      [sym(":max-body-bytes"), 16777216n],
      [sym(":max-keep-alive-requests"), 1000n]
    ]);
  } else {
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":read-timeout-ms")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":read-timeout-ms")) : true)
        : null
    );
    const __xar_t18_tmp701 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp697).get(sym(":write-timeout-ms")) ?? null)
        : null
    );
    const __xar_t18_tmp702 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp701 === null) ? (__xar_t18_tmp697).has(sym(":write-timeout-ms")) : true)
        : null
    );
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp697).get(sym(":max-header-bytes")) ?? null)
        : null
    );
    const __xar_t18_tmp704 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp703 === null) ? (__xar_t18_tmp697).has(sym(":max-header-bytes")) : true)
        : null
    );
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":max-body-bytes")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":max-body-bytes")) : true)
        : null
    );
    const __xar_t18_tmp707 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp697).get(sym(":max-keep-alive-requests")) ?? null)
        : null
    );
    const __xar_t18_tmp708 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp707 === null) ? (__xar_t18_tmp697).has(sym(":max-keep-alive-requests")) : true)
        : null
    );
    if (al_truthy(__xar_t18_tmp698)) {
      const __xar_t18_tmp709 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : 15000n);
      const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp702) ? __xar_t18_tmp701 : 15000n);
      const __xar_t18_tmp711 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp703 : 65536n);
      const __xar_t18_tmp712 = (al_truthy(__xar_t18_tmp706) ? __xar_t18_tmp705 : 16777216n);
      const __xar_t18_tmp713 = (al_truthy(__xar_t18_tmp708) ? __xar_t18_tmp707 : 1000n);
      const rd = __xar_t18_tmp709;
      const wr = __xar_t18_tmp710;
      const mh = __xar_t18_tmp711;
      const mb = __xar_t18_tmp712;
      const mk = __xar_t18_tmp713;
      return new Map([
        [sym(":read-timeout-ms"), rd],
        [sym(":write-timeout-ms"), wr],
        [sym(":max-header-bytes"), mh],
        [sym(":max-body-bytes"), mb],
        [sym(":max-keep-alive-requests"), mk]
      ]);
    } else {
      throw new Error("Match failure");
    }
  }
}

/** Acquires all listeners before starting actors, returning nil if any bind fails. */
// local
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {(AcrHttp__HttpStartOpts | null)} opts @param {bigint} n @param {boolean} reuseport @caps (!io !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__httpStartImpl(port, handler, opts, n, reuseport) {
  const __xar_t18_tmp697 = (al_truthy(reuseport) ? net.acrTcpListenReuseportOpt(port) : net.acrTcpListenOpt(port));
  if ((__xar_t18_tmp697 === null)) {
    return null;
  } else {
    const lp = __xar_t18_tmp697;
    const lfd = head(lp);
    const boundPort = tail(lp);
    const listeners = (
      al_truthy(reuseport)
        ? acr_http__bindHttpListeners(((port < 0n) ? al_wrap((0n - boundPort)) : boundPort), al_wrap((n - 1n)), [lfd])
        : [lfd]
    );
    const acceptListeners = (al_truthy(reuseport) ? listeners : acr_http__httpSharedListeners(lfd, n));
    if ((listeners === null)) {
      return null;
    } else {
      const cfg = acr_http__buildHttpCfg(opts);
      const pollMs = (() => {
        const __xar_t18_tmp697_2 = opts;
        const __xar_t18_tmp698 = (__xar_t18_tmp697_2 instanceof Map);
        const __xar_t18_tmp699 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp697_2).get(sym(":accept-poll-ms")) ?? null)
            : null
        );
        const __xar_t18_tmp700 = (
          al_truthy(__xar_t18_tmp698)
            ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697_2).has(sym(":accept-poll-ms")) : true)
            : null
        );
        if (al_truthy(__xar_t18_tmp698)) {
          const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : 200n);
          const p = __xar_t18_tmp701;
          return p;
        } else {
          return 200n;
        }
      })();
      const reaper = spawn(
        (() => {
          return acr_http__connReaperLoop(handler, cfg, self(), new Map(), null);
        }),
        null
      );
      const specs = acr_http__httpListenerSpecs(acceptListeners, reaper, pollMs, 0n);
      const supPid = sup.startSupervisorTypedOpts(sym("one-for-one"), specs, 100n, 60n);
      const handle = new Map([
        [sym(":lfd"), lfd],
        [sym(":listeners"), listeners],
        [sym(":port"), boundPort],
        [sym(":sup"), supPid],
        [sym(":reaper"), reaper],
        [sym(":acceptors"), al_len(acceptListeners)]
      ]);
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        acr_http__acrHttpStop(handle);
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("sup-ready")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, supPid)) {
            return handle;
          }
        }
        return null;
      }
    }
  }
}

/**
 * Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
 * :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
 */
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {(AcrHttp__HttpStartOpts | null)} opts @caps (!io !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpStart(port, handler, opts) {
  const defN = ((port < 0n) ? 1n : 4n);
  const __xar_t18_tmp697 = opts;
  if ((__xar_t18_tmp697 === null)) {
    return acr_http__httpStartImpl(port, handler, opts, defN, null);
  } else {
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":acceptors")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":acceptors")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":reuseport")) ?? null) : null);
    const __xar_t18_tmp702 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp701 === null) ? (__xar_t18_tmp697).has(sym(":reuseport")) : true)
        : null
    );
    if (al_truthy(__xar_t18_tmp698)) {
      const __xar_t18_tmp703 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : defN);
      const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp702) ? __xar_t18_tmp701 : null);
      const n = __xar_t18_tmp703;
      const reuseport = __xar_t18_tmp704;
      return acr_http__httpStartImpl(port, handler, opts, ((n < 1n) ? 1n : ((n > 16n) ? 16n : n)), reuseport);
    } else {
      throw new Error("Match failure");
    }
  }
}

/** Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record. */
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @caps (!io !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpListen(port, handler) {
  return acr_http__acrHttpStart(port, handler, new Map());
}

/** Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options. */
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @caps (!io !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpServe(port, handler) {
  return acr_http__acrHttpStart(port, handler, new Map());
}

/** Returns the bound TCP port number of a running HTTP server handle. */
/** @param {(AcrHttp__HttpServerHandle | null)} handle @returns {bigint} */
function acr_http__acrHttpPort(handle) {
  const __xar_t18_tmp697 = handle;
  if ((__xar_t18_tmp697 === null)) {
    throw new Error("acr-http-port: nil server handle");
  } else {
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":port")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":port")) : true)
        : null
    );
    if ((al_truthy(__xar_t18_tmp698) && al_truthy(__xar_t18_tmp700))) {
      const port = __xar_t18_tmp699;
      return port;
    } else {
      throw new Error("Match failure");
    }
  }
}

/** Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox. */
// local
/** @template P @param {string} tag @param {P} from @caps !actors @returns {boolean} */
function acr_http__stopDrainReply(tag, from) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((isPair(__xar_m) && true && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null)))) {
      const k = head(__xar_m);
      const pid = head(tail(__xar_m));
      if ((al_eq(k, tag) && al_equal(pid, from))) {
        return true;
      }
    }
    return null;
  }
}

/** Awaits the monitored child rather than its optional protocol acknowledgement. */
// local
/** @template P @param {P} child @caps !actors @returns {boolean} */
function acr_http__stopAwaitDown(child) {
  const __xar_msg = recvTimeout(5000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const pid = head(tail(__xar_m));
      if (al_equal(pid, child)) {
        return true;
      }
    }
    return null;
  }
}

/** Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts. */
/** @param {(AcrHttp__HttpServerHandle | null)} handle @caps (!io !actors) @returns {boolean} */
function acr_http__acrHttpStop(handle) {
  const __xar_t18_tmp697 = handle;
  if ((__xar_t18_tmp697 === null)) {
    return null;
  } else {
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":sup")) ?? null) : null);
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":sup")) : true)
        : null
    );
    const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
    const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":lfd")) ?? null) : null);
    const __xar_t18_tmp703 = (
      al_truthy(__xar_t18_tmp701)
        ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":lfd")) : true)
        : null
    );
    const __xar_t18_tmp704 = (al_truthy(__xar_t18_tmp701) ? __xar_t18_tmp703 : null);
    const __xar_t18_tmp705 = (al_truthy(__xar_t18_tmp704) ? ((__xar_t18_tmp697).get(sym(":reaper")) ?? null) : null);
    const __xar_t18_tmp706 = (
      al_truthy(__xar_t18_tmp704)
        ? ((__xar_t18_tmp705 === null) ? (__xar_t18_tmp697).has(sym(":reaper")) : true)
        : null
    );
    const __xar_t18_tmp707 = (al_truthy(__xar_t18_tmp704) ? __xar_t18_tmp706 : null);
    const __xar_t18_tmp708 = (al_truthy(__xar_t18_tmp707) ? ((__xar_t18_tmp697).get(sym(":acceptors")) ?? null) : null);
    const __xar_t18_tmp709 = (
      al_truthy(__xar_t18_tmp707)
        ? ((__xar_t18_tmp708 === null) ? (__xar_t18_tmp697).has(sym(":acceptors")) : true)
        : null
    );
    if (al_truthy(__xar_t18_tmp707)) {
      const __xar_t18_tmp710 = (al_truthy(__xar_t18_tmp709) ? __xar_t18_tmp708 : 1n);
      const supPid = __xar_t18_tmp699;
      const lfd = __xar_t18_tmp702;
      const reaper = __xar_t18_tmp705;
      const acceptors = __xar_t18_tmp710;
      const me = self();
      monitor(reaper);
      send(reaper, cons(sym("drain"), cons(acceptors, cons(me, null))));
      {
        const __xar_t18_tmp697_2 = handle;
        const __xar_t18_tmp698_2 = (__xar_t18_tmp697_2 instanceof Map);
        const __xar_t18_tmp699_2 = (al_truthy(__xar_t18_tmp698_2) ? ((__xar_t18_tmp697_2).get(sym(":listeners")) ?? null) : null);
        const __xar_t18_tmp700_2 = (
          al_truthy(__xar_t18_tmp698_2)
            ? ((__xar_t18_tmp699_2 === null) ? (__xar_t18_tmp697_2).has(sym(":listeners")) : true)
            : null
        );
        if ((al_truthy(__xar_t18_tmp698_2) && al_truthy(__xar_t18_tmp700_2))) {
          const ls = __xar_t18_tmp699_2;
          acr_http__closeHttpListeners(ls);
        } else {
          net.acrTcpClose(lfd);
        }
      }
      const reaperDead = (() => {
        const __xar_msg = recvTimeout(5000n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((isPair(__xar_m) && (head(__xar_m) === sym("reaper-drained")) && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null)))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, reaper)) {
              return null;
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, reaper)) {
              return true;
            }
          }
          return null;
        }
      })();
      monitor(supPid);
      send(supPid, cons(sym("stop"), cons(me, null)));
      acr_http__stopAwaitDown(supPid);
      acr_http__stopDrainReply(sym("sup-stopped"), supPid);
      if (al_truthy(reaperDead)) {
        null;
      } else {
        send(reaper, cons(sym("stop"), cons(me, null)));
        acr_http__stopAwaitDown(reaper);
        acr_http__stopDrainReply(sym("reaper-stopped"), reaper);
      }
      acr_http__stopDrainReply(sym("reaper-drained"), reaper);
      return true;
    } else {
      throw new Error("Match failure");
    }
  }
}

/** Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding. */
// local
/** @param {AcrHttp__HttpReq} req @param {boolean} ka @param {Pid<AcrHttp__TlsGateAns>} owner @param {Pid<AcrHttp__TlsGateCmd>} gate @param {bigint} epoch @returns {AcrHttp__HttpReq} */
function acr_http__httpsBindReq(req, ka, owner, gate, epoch) {
  const r1 = (al_eq((req.get(sym(":keep-alive")) ?? null), ka) ? req : mapPut(req, sym(":keep-alive"), ka));
  return mapPut(mapPut(mapPut(r1, sym(":tls-owner"), owner), sym(":tls-gate"), gate), sym(":tls-epoch"), epoch);
}

/**
 * Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
 * connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
 * gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
 */
// local
/** @template V @param {tls.Tlsconnection} conn @param {string} buf @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} remReqs @param {(Pid<AcrHttp__TlsGateCmd> | null)} gate0 @param {bigint} epoch @caps (!io !actors !e) @returns {(tls.Tlsconnection | null)} */
function acr_http__httpsConnServeLoop(conn, buf, handler, cfg, remReqs, gate0, epoch) {
  if ((remReqs <= 0n)) {
    return conn;
  } else {
    const rr = tlsReadHttpRequest(conn, buf, cfg);
    const req0 = al_at(rr, 2n);
    const c1 = al_at(rr, 4n);
    if (((!(al_eq(al_at(rr, 0n), sym("ok")))) || (req0 === null))) {
      const tag = al_at(rr, 0n);
      if (al_eq(tag, sym("too-large"))) {
        return acr_http__tlsWriteHttpResponse(c1, acr_http__acrHttpText(431n, "Request Header Fields Too Large"), null, null);
      } else if (al_eq(tag, sym("body-too-large"))) {
        return acr_http__tlsWriteHttpResponse(c1, acr_http__acrHttpText(413n, "Content Too Large"), null, null);
      } else if (al_eq(tag, sym("bad-request"))) {
        return acr_http__tlsWriteHttpResponse(c1, acr_http__acrHttpText(400n, "Bad Request"), null, null);
      } else {
        return c1;
      }
    } else {
      const __xar_t18_tmp697 = req0;
      const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
      const __xar_t18_tmp699 = (al_truthy(__xar_t18_tmp698) ? ((__xar_t18_tmp697).get(sym(":keep-alive")) ?? null) : null);
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":keep-alive")) : true)
          : null
      );
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp698) ? __xar_t18_tmp700 : null);
      const __xar_t18_tmp702 = (al_truthy(__xar_t18_tmp701) ? ((__xar_t18_tmp697).get(sym(":method")) ?? null) : null);
      const __xar_t18_tmp703 = (
        al_truthy(__xar_t18_tmp701)
          ? ((__xar_t18_tmp702 === null) ? (__xar_t18_tmp697).has(sym(":method")) : true)
          : null
      );
      if ((al_truthy(__xar_t18_tmp701) && al_truthy(__xar_t18_tmp703))) {
        const reqKa = __xar_t18_tmp699;
        const method = __xar_t18_tmp702;
        const me = self();
        const gate = (() => {
          const __xar_t18_tmp697_2 = gate0;
          if ((__xar_t18_tmp697_2 === null)) {
            return acr_http__tlsGateSpawn(me);
          } else {
            const g = __xar_t18_tmp697_2;
            return g;
          }
        })();
        const nextBuf = al_at(rr, 3n);
        const ka = (al_truthy(reqKa) ? al_bool((remReqs > 1n)) : null);
        const req = acr_http__httpsBindReq(req0, ka, me, gate, epoch);
        const headP = al_equal(method, "HEAD");
        const resp = handler(req);
        const tmo = (cfg.get(sym(":write-timeout-ms")) ?? null);
        const nonce = sysTimeNs();
        const closed = acr_http__tlsGateRequest(gate, AcrHttp__TlsGateClose(me, epoch, nonce), epoch, nonce, ((tmo > 0n) ? tmo : 15000n), acr_http__tlsConnFd(c1));
        const outcome = al_at(closed, 0n);
        if (al_eq(outcome, sym("done"))) {
          const __xar_t18_tmp697_2 = al_at(closed, 1n);
          if ((__xar_t18_tmp697_2 === null)) {
            return null;
          } else {
            const cf = __xar_t18_tmp697_2;
            if ((al_truthy(ka) &&
              al_truthy(al_at(closed, 2n)) &&
              mapp(resp) &&
              resp.has(sym(":streamed")) &&
              (!((resp.get(sym(":streamed")) ?? null) === null)) &&
              resp.has(sym(":keep-alive")) &&
              (!((resp.get(sym(":keep-alive")) ?? null) === null)))) {
              return acr_http__httpsConnServeLoop(cf, nextBuf, handler, cfg, al_wrap((remReqs - 1n)), gate, al_wrap((epoch + 1n)));
            } else {
              return cf;
            }
          }
        } else if ((!(al_eq(outcome, sym("free"))))) {
          return null;
        } else if ((!mapp(resp))) {
          return acr_http__tlsWriteHttpResponse(c1, acr_http__acrHttpText(500n, "Invalid Handler Response"), null, null);
        } else if ((resp.has(sym(":streamed")) && (!((resp.get(sym(":streamed")) ?? null) === null)))) {
          return null;
        } else {
          const s0 = (resp.has(sym(":status")) ? (resp.get(sym(":status")) ?? null) : 200n);
          const status = ((al_truthy(fixnump(s0)) && (s0 >= 100n) && (s0 <= 999n)) ? s0 : 200n);
          const h0 = (resp.has(sym(":headers")) ? (resp.get(sym(":headers")) ?? null) : null);
          const hdrs = (mapp(h0) ? acr_http__coerceRespHdrs(h0) : new Map());
          const b0 = (resp.has(sym(":body")) ? (resp.get(sym(":body")) ?? null) : "");
          const body = (stringp(b0) ? b0 : "");
          const ka2 = (
            al_truthy(ka)
              ? (al_bool((!al_truthy(statusInterimP(status)))) && al_bool((!al_truthy(hdrsClosesConnP(hdrs)))))
              : null
          );
          const __xar_t18_tmp697_2 = acr_http__tlsWriteHttpResponseParts(c1, status, hdrs, body, ka2, headP);
          if ((__xar_t18_tmp697_2 === null)) {
            return null;
          } else {
            const c2 = __xar_t18_tmp697_2;
            if (al_truthy(ka2)) {
              return acr_http__httpsConnServeLoop(c2, nextBuf, handler, cfg, al_wrap((remReqs - 1n)), gate, al_wrap((epoch + 1n)));
            } else {
              return c2;
            }
          }
        }
      } else {
        throw new Error("Match failure");
      }
    }
  }
}

/**
 * Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
 * already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
 * keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
 */
// local
/** @template V @param {bigint} cfd @param {(tls.Tlsservercfg | null)} tcfg @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} hsTmo @param {Pid<AcrHttp__HttpsReaperMsg>} reaper @caps (!io !fs-ro !actors !e) @returns {string} */
function acr_http__httpsConnActor(cfd, tcfg, handler, cfg, hsTmo, reaper) {
  const __xar_t18_tmp697 = (() => {
    const __xar_t18_tmp697 = tcfg;
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const tc = __xar_t18_tmp697;
      return tls.acrTlsAcceptFdOpts(cfd, tc, hsTmo);
    }
  })();
  if ((__xar_t18_tmp697 === null)) {
    net.acrTcpClose(cfd);
    send(reaper, cons(sym("closed"), cons(self(), null)));
    return sym("bad-handshake");
  } else {
    const conn = __xar_t18_tmp697;
    {
      const __xar_t18_tmp697_2 = acr_http__httpsConnServeLoop(conn, "", handler, cfg, (cfg.get(sym(":max-keep-alive-requests")) ?? null), null, 1n);
      if ((__xar_t18_tmp697_2 === null)) {
        null;
      } else {
        const finalConn = __xar_t18_tmp697_2;
        tls.acrTlsCloseNotify(finalConn);
        acr_http__lingerDrain(cfd, 20n);
      }
    }
    net.acrTcpClose(cfd);
    send(reaper, cons(sym("closed"), cons(self(), null)));
    return sym("ok");
  }
}

/** Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets. */
// local
/** @param {ReadonlyMap<Pid<AcrHttp__HttpConnMsg>, bigint>} active @param {bigint} deadlineNs @caps (!io !actors) @returns {boolean} */
function acr_http__httpsReaperAwaitDowns(active, deadlineNs) {
  if ((al_len(active) === 0n)) {
    return true;
  } else {
    const remMs = al_div((deadlineNs - sysTimeNs()), 1000000n);
    if ((remMs <= 0n)) {
      return null;
    } else {
      const __xar_t18_tmp697 = recvTimeout(remMs);
      if ((__xar_t18_tmp697 === null)) {
        return null;
      } else {
        const got = __xar_t18_tmp697;
        const msg = tail(got);
        if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
          const cpid = nth(1n, msg);
          return acr_http__httpsReaperAwaitDowns(((al_truthy(pidp(cpid)) && active.has(cpid)) ? mapDel(active, cpid) : active), deadlineNs);
        } else if ((pairp(msg) && al_eq(head(msg), sym("accept-fd")))) {
          net.acrTcpClose(nth(1n, msg));
          return acr_http__httpsReaperAwaitDowns(active, deadlineNs);
        } else {
          return acr_http__httpsReaperAwaitDowns(active, deadlineNs);
        }
      }
    }
  }
}

/**
 * Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
 * so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
 */
// local
/** @template V @param {(tls.Tlsservercfg | null)} tcfg @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {Httpcfg} cfg @param {bigint} hsTmo @param {Pid<AcrHttp__HttpsReaperMsg>} reaperSelf @param {ReadonlyMap<Pid<AcrHttp__HttpConnMsg>, bigint>} active @param {boolean} drained @caps (!io !fs-ro !actors !e) @returns {string} */
function acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained) {
  const msg = recv();
  if ((pairp(msg) && al_eq(head(msg), sym("accept-fd")))) {
    const cfd = nth(1n, msg);
    if (al_truthy(drained)) {
      net.acrTcpClose(cfd);
      return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained);
    } else {
      const cpid = spawn(
        (() => {
          return acr_http__httpsConnActor(cfd, tcfg, handler, cfg, hsTmo, reaperSelf);
        }),
        null
      );
      monitor(cpid);
      return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, mapPut(active, cpid, cfd), drained);
    }
  } else if ((pairp(msg) && al_eq(head(msg), sym("closed")))) {
    const cpid = nth(1n, msg);
    const nextActive = (active.has(cpid) ? mapDel(active, cpid) : active);
    return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, nextActive, drained);
  } else if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
    const cpid = nth(1n, msg);
    const reason = nth(2n, msg);
    if (active.has(cpid)) {
      if ((!(al_eq(reason, sym("normal"))))) {
        net.acrTcpClose((active.get(cpid) ?? null));
      }
      return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, mapDel(active, cpid), drained);
    } else {
      return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained);
    }
  } else if ((pairp(msg) && al_eq(head(msg), sym("drain")))) {
    const next = acr_http__reaperStartDrain(active, nth(1n, msg), drained);
    send(nth(2n, msg), [sym("reaper-drained"), reaperSelf]);
    return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, next, true);
  } else if ((pairp(msg) && al_eq(head(msg), sym("stop")))) {
    acr_http__reaperKillAll(active, mapKeys(active));
    acr_http__httpsReaperAwaitDowns(active, (sysTimeNs() + 2000000000n));
    send(nth(1n, msg), [sym("reaper-stopped"), reaperSelf]);
    return sym("stopped");
  } else {
    return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained);
  }
}

/**
 * Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
 * happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
 * cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
 */
// local
/** @param {bigint} lfd @param {Pid<AcrHttp__HttpsReaperMsg>} reaper @param {bigint} pollMs @caps (!io !actors) @returns {string} */
function acr_http__httpsAcceptLoopActor(lfd, reaper, pollMs) {
  const __xar_t18_tmp697 = net.acrTcpAcceptOpt(lfd, pollMs);
  if ((__xar_t18_tmp697 === null)) {
    if (al_truthy(acr_http__listenerClosedP(lfd))) {
      send(reaper, cons(sym("drained"), cons(self(), null)));
      return acr_http__acceptorPark();
    } else {
      return acr_http__httpsAcceptLoopActor(lfd, reaper, pollMs);
    }
  } else {
    const cfd = __xar_t18_tmp697;
    send(reaper, cons(sym("accept-fd"), cons(cfd, null)));
    return acr_http__httpsAcceptLoopActor(lfd, reaper, pollMs);
  }
}

/** Bind and supervise HTTPS once the shared TLS configuration has been validated. */
// local
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {tls.Tlsservercfg} tcfg @param {(AcrHttp__HttpStartOpts | null)} opts @caps (!io !fs-ro !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__httpsStartImpl(port, handler, tcfg, opts) {
  const __xar_t18_tmp697 = net.acrTcpListenOpt(port);
  if ((__xar_t18_tmp697 === null)) {
    return null;
  } else {
    const lp = __xar_t18_tmp697;
    const lfd = head(lp);
    const boundPort = tail(lp);
    const cfg = acr_http__buildHttpCfg(opts);
    const rdTmo = (cfg.get(sym(":read-timeout-ms")) ?? null);
    const hsTmo = (() => {
      const __xar_t18_tmp697_2 = opts;
      const __xar_t18_tmp698 = (__xar_t18_tmp697_2 instanceof Map);
      const __xar_t18_tmp699 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp697_2).get(sym(":handshake-timeout-ms")) ?? null)
          : null
      );
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697_2).has(sym(":handshake-timeout-ms")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp698)) {
        const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : rdTmo);
        const h = __xar_t18_tmp701;
        return h;
      } else {
        return rdTmo;
      }
    })();
    const pollMs = (() => {
      const __xar_t18_tmp697_2 = opts;
      const __xar_t18_tmp698 = (__xar_t18_tmp697_2 instanceof Map);
      const __xar_t18_tmp699 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp697_2).get(sym(":accept-poll-ms")) ?? null)
          : null
      );
      const __xar_t18_tmp700 = (
        al_truthy(__xar_t18_tmp698)
          ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697_2).has(sym(":accept-poll-ms")) : true)
          : null
      );
      if (al_truthy(__xar_t18_tmp698)) {
        const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : 200n);
        const p = __xar_t18_tmp701;
        return p;
      } else {
        return 200n;
      }
    })();
    const reaper = spawn(
      (() => {
        return acr_http__httpsReaperLoop(tcfg, handler, cfg, hsTmo, self(), new Map(), null);
      }),
      null
    );
    const specs = [
      sup.acrChildSpec(
        sym("https-listener"),
        (() => {
          return acr_http__httpsAcceptLoopActor(lfd, reaper, pollMs);
        })
      )
    ];
    const supPid = sup.startSupervisorTypedOpts(sym("one-for-one"), specs, 100n, 60n);
    const _ready = (() => {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return sym("timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("sup-ready")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, supPid)) {
            return sym("ok");
          }
        }
        return null;
      }
    })();
    return new Map([
      [sym(":lfd"), lfd],
      [sym(":port"), boundPort],
      [sym(":sup"), supPid],
      [sym(":reaper"), reaper],
      [sym(":acceptors"), 1n]
    ]);
  }
}

/**
 * Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
 * Returned server handle works with acr-http-port and acr-http-stop.
 */
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {string} certDer @param {string} privSeed @param {(AcrHttp__HttpStartOpts | null)} opts @caps (!io !fs-ro !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpsServeOpts(port, handler, certDer, privSeed, opts) {
  const tickets = (() => {
    const __xar_t18_tmp697 = opts;
    const __xar_t18_tmp698 = (__xar_t18_tmp697 instanceof Map);
    const __xar_t18_tmp699 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp697).get(sym(":tls-session-tickets")) ?? null)
        : null
    );
    const __xar_t18_tmp700 = (
      al_truthy(__xar_t18_tmp698)
        ? ((__xar_t18_tmp699 === null) ? (__xar_t18_tmp697).has(sym(":tls-session-tickets")) : true)
        : null
    );
    if (al_truthy(__xar_t18_tmp698)) {
      const __xar_t18_tmp701 = (al_truthy(__xar_t18_tmp700) ? __xar_t18_tmp699 : null);
      const enabled = __xar_t18_tmp701;
      return enabled;
    } else {
      return null;
    }
  })();
  const topts = (al_truthy(tickets) ? new Map([[sym("session-tickets"), "true"]]) : new Map());
  const __xar_t18_tmp697 = tls.acrTlsServerCfgOpts(certDer, privSeed, topts);
  if ((__xar_t18_tmp697 === null)) {
    return null;
  } else {
    const tcfg = __xar_t18_tmp697;
    return acr_http__httpsStartImpl(port, handler, tcfg, opts);
  }
}

/** Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options. */
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {string} certDer @param {string} privSeed @caps (!io !fs-ro !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpsServe(port, handler, certDer, privSeed) {
  return acr_http__acrHttpsServeOpts(port, handler, certDer, privSeed, new Map());
}

/** Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options. */
/** @template E @param {bigint} port @param {readonly E[]} routes @param {string} certDer @param {string} privSeed @param {(AcrHttp__HttpStartOpts | null)} opts @caps (!io !fs-ro !actors !dyn) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpsServeRoutesOpts(port, routes, certDer, privSeed, opts) {
  return acr_http__acrHttpsServeOpts(port, acr_http__acrHttpRouter(routes), certDer, privSeed, opts);
}

/** Starts a supervised HTTPS server dispatching routes via acr-http-router with default options. */
/** @template E @param {bigint} port @param {readonly E[]} routes @param {string} certDer @param {string} privSeed @caps (!io !fs-ro !actors !dyn) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpsServeRoutes(port, routes, certDer, privSeed) {
  return acr_http__acrHttpsServeOpts(port, acr_http__acrHttpRouter(routes), certDer, privSeed, new Map());
}

/**
 * Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
 * Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
 * Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
 * so caller-supplied strings can never inject extra header lines or a second pipelined request.
 */
/** @template K, U @param {string} host @param {bigint} port @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps !io @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__acrHttpRequest(host, port, method, path, headers, body, timeoutMs) {
  return hc.httpRequestImpl(host, port, method, path, headers, body, timeoutMs);
}

/** Convenience HTTP/1.1 GET client returning response record or nil on error. */
/** @param {string} host @param {bigint} port @param {string} path @caps !io @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__acrHttpGet(host, port, path) {
  return acr_http__acrHttpRequest(host, port, "GET", path, new Map(), "", 10000n);
}

/** Convenience HTTP/1.1 POST client returning response record or nil on error. */
/** @template K, U @param {string} host @param {bigint} port @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @caps !io @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__acrHttpPost(host, port, path, headers, body) {
  return acr_http__acrHttpRequest(host, port, "POST", path, headers, body, 10000n);
}

/**
 * Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
 * Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
 */
/** @template K, U @param {string} host @param {bigint} port @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {string} expectedPub @param {bigint} timeoutMs @caps (!io !fs-ro) @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__acrHttpsFetchPinned(host, port, method, path, headers, body, expectedPub, timeoutMs) {
  return hc.httpsFetchPinnedImpl(host, port, method, path, headers, body, expectedPub, timeoutMs);
}

/** Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port. */
/** @param {string} host @param {bigint} port @param {string} expectedPub @param {bigint} timeoutMs @caps (!io !fs-ro) @returns {(AcrHttp__HttpsSession | null)} */
function acr_http__acrHttpsConnectPinned(host, port, expectedPub, timeoutMs) {
  if ((!(al_truthy(wireAtomP(host)) && (al_len(expectedPub) === 32n)))) {
    return null;
  } else {
    const __xar_t18_tmp697 = tls.acrTlsConnectPinned(host, port, expectedPub, timeoutMs);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const conn = __xar_t18_tmp697;
      return acr_http__makeHttpssession(conn, host, port, "");
    }
  }
}

/**
 * Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
 * Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
 */
// local
/** @template K, U @param {AcrHttp__HttpsSession} sess @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps !io @returns {([AcrHttp__HttpsSession, AcrHttp__HttpClientResp] | null)} */
function acr_http__httpsSessionRequestImpl(sess, method, path, headers, body, timeoutMs) {
  const reqPath = ((stringp(path) && (al_len(path) > 0n)) ? path : "/");
  if ((!(stringp(method) &&
    al_truthy(httpTokenRangeP(method, 0n, al_len(method))) &&
    al_truthy(wireAtomP(reqPath))))) {
    tls.acrTlsClose(acr_http__httpssessionConn(sess));
    return null;
  } else {
    const conn = acr_http__httpssessionConn(sess);
    const host = acr_http__httpssessionHost(sess);
    const port = acr_http__httpssessionPort(sess);
    const buf = acr_http__httpssessionBuf(sess);
    const wire = hc.formatHttpRequestWire(host, port, method, reqPath, headers, body, true);
    const __xar_t18_tmp697 = tls.acrTlsWrite(conn, wire);
    if ((__xar_t18_tmp697 === null)) {
      return null;
    } else {
      const c2 = __xar_t18_tmp697;
      const rr = hc.tlsReadHttpResponseLoop(c2, buf, method, timeoutMs, 16n);
      const resp = al_at(rr, 1n);
      if ((al_eq(al_at(rr, 0n), sym("ok")) && (!(resp === null)))) {
        return cons(acr_http__makeHttpssession(al_at(rr, 3n), host, port, al_at(rr, 2n)), resp);
      } else {
        tls.acrTlsClose(al_at(rr, 3n));
        return null;
      }
    }
  }
}

/**
 * Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
 * Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
 */
/** @template K, U @param {AcrHttp__HttpsSession} sess @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps !io @returns {([AcrHttp__HttpsSession, AcrHttp__HttpClientResp] | null)} */
function acr_http__acrHttpsSessionRequest(sess, method, path, headers, body, timeoutMs) {
  return acr_http__httpsSessionRequestImpl(sess, method, path, headers, body, timeoutMs);
}

/** Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify. */
/** @param {AcrHttp__HttpsSession} sess @caps !io @returns {boolean} */
function acr_http__acrHttpsSessionClose(sess) {
  return tls.acrTlsClose(acr_http__httpssessionConn(sess));
}

/** Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address. */
/** @template V @param {bigint} port @param {((a0: AcrHttp__HttpReq) => ReadonlyMap<string, V>)} handler @param {bigint} nAcceptors @param {(AcrHttp__HttpStartOpts | null)} opts @caps (!io !actors !e) @returns {(AcrHttp__HttpServerHandle | null)} */
function acr_http__acrHttpServeMulti(port, handler, nAcceptors, opts) {
  return acr_http__httpStartImpl(port, handler, opts, ((nAcceptors < 1n) ? 1n : ((nAcceptors > 16n) ? 16n : nAcceptors)), true);
}

/**
 * Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
 * Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
 */
/** @typedef {ReadonlyMap<Pid<AcrHttp__HttpPoolReply>, [bigint, bigint, bigint]>} AcrHttp__HttpPoolPending */

/**
 * Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
 * Checkout reconciliation, explicit release and graceful stop still close immediately.
 */
// local
/** @param {AcrHttp__HttpPoolPending} pending @param {readonly Pid<AcrHttp__HttpPoolReply>[]} keys @param {bigint} now @param {boolean} stop @caps !io @returns {AcrHttp__HttpPoolPending} */
function acr_http__poolExpirePending(pending, keys, now, stop) {
  if ((keys === null)) {
    return pending;
  } else {
    const entry = (pending.get(head(keys)) ?? null);
    if ((al_truthy(stop) || (al_wrap((al_at(entry, 1n) + 30000000000n)) <= now))) {
      net.acrTcpClose(al_at(entry, 0n));
      return acr_http__poolExpirePending(mapDel(pending, head(keys)), tail(keys), now, stop);
    } else {
      return acr_http__poolExpirePending(pending, tail(keys), now, stop);
    }
  }
}

/**
 * Only manages idle ownership and statistics; no connect/read/write can stall other callers.
 * Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
 * full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
 */
// local
/** @param {bigint} limit @param {bigint} idleNs @param {hc.Httppoolidle} oldIdle @param {AcrHttp__HttpPoolPending} oldPending @param {bigint} hits @param {bigint} misses @param {bigint} sweepCnt @param {bigint} seq @caps (!io !actors) @returns {string} */
function acr_http__poolActorLoop(limit, idleNs, oldIdle, oldPending, hits, misses, sweepCnt, seq) {
  const got = recvTimeout(1000n);
  const now = net.acrMonotonicNs();
  const sweepDue = (al_bool((got === null)) || al_bool((sweepCnt >= 63n)));
  const nextSweep = (al_truthy(sweepDue) ? 0n : al_wrap((sweepCnt + 1n)));
  const idle = (
    (al_truthy(sweepDue) && (al_len(oldIdle) > 0n))
      ? hc.poolExpireIdle(oldIdle, mapKeys(oldIdle), now, null)
      : oldIdle
  );
  const pending = (
    (al_truthy(sweepDue) && (al_len(oldPending) > 0n))
      ? acr_http__poolExpirePending(oldPending, mapKeys(oldPending), now, null)
      : oldPending
  );
  const __xar_m = ((got === null) ? null : tail(got));
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolCheckout")) {
    const replyTo = __xar_m.replyTo;
    const nonce = __xar_m.nonce;
    const key = __xar_m.key;
    const deadline = __xar_m.deadline;
    const entries = al_map_get_or(idle, key, null);
    const popped = (((entries === null) || (now >= deadline)) ? cons(null, entries) : hc.poolPopLive(entries, now));
    const cached = head(popped);
    const remEntries = tail(popped);
    const rest = ((entries === null) ? idle : ((remEntries === null) ? mapDel(idle, key) : (((cached === null) && (now >= deadline)) ? idle : mapPut(idle, key, remEntries))));
    const prevPend = al_map_get_or(pending, replyTo, null);
    const pending1 = (
      (prevPend === null)
        ? pending
        : (() => {
          net.acrTcpClose(al_at(prevPend, 0n));
          return mapDel(pending, replyTo);
        })()
    );
    const nextSeq = ((cached === null) ? seq : al_wrap((seq + 1n)));
    const nextPending = ((cached === null) ? pending1 : mapPut(pending1, replyTo, [cached, deadline, nextSeq]));
    send(replyTo, AcrHttp__HttpPoolSocket(self(), nonce, ((cached === null) ? 0n : nextSeq), cached));
    return acr_http__poolActorLoop(limit, idleNs, rest, nextPending, hits, misses, nextSweep, nextSeq);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolClaim")) {
    const replyTo = __xar_m.replyTo;
    const claimNonce = __xar_m.claimNonce;
    const cur = al_map_get_or(pending, replyTo, null);
    return acr_http__poolActorLoop(limit, idleNs, idle, (((!(cur === null)) && (al_at(cur, 2n) === claimNonce)) ? mapDel(pending, replyTo) : pending), hits, misses, nextSweep, seq);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolRelease")) {
    const replyTo = __xar_m.replyTo;
    const claimNonce = __xar_m.claimNonce;
    const cur = al_map_get_or(pending, replyTo, null);
    if (((!(cur === null)) && (al_at(cur, 2n) === claimNonce))) {
      net.acrTcpClose(al_at(cur, 0n));
      return acr_http__poolActorLoop(limit, idleNs, idle, mapDel(pending, replyTo), hits, misses, nextSweep, seq);
    } else {
      return acr_http__poolActorLoop(limit, idleNs, idle, pending, hits, misses, nextSweep, seq);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolCheckin")) {
    const replyTo = __xar_m.replyTo;
    const nonce = __xar_m.nonce;
    const key = __xar_m.key;
    const fd = __xar_m.fd;
    const hit = __xar_m.hit;
    const miss = __xar_m.miss;
    const entries = al_map_get_or(idle, key, null);
    const live = (
      ((!(fd === null)) && (idleNs > 0n) && (al_len(entries) >= limit))
        ? hc.poolExpireEntries(entries, now, null)
        : entries
    );
    const retain = (al_bool((!(fd === null))) && (al_bool((idleNs > 0n)) && al_bool((al_len(live) < limit))));
    const nextIdle = (al_truthy(retain) ? ((fd === null) ? idle : mapPut(idle, key, cons(cons(fd, al_wrap((now + idleNs))), live))) : (((!(entries === null)) && (live === null)) ? mapDel(idle, key) : (((!(entries === null)) && (al_len(live) < al_len(entries))) ? mapPut(idle, key, live) : idle)));
    if (((!(fd === null)) && (!al_truthy(retain)))) {
      net.acrTcpClose(fd);
    }
    send(replyTo, AcrHttp__HttpPoolReturned(self(), nonce));
    return acr_http__poolActorLoop(limit, idleNs, nextIdle, pending, (al_truthy(hit) ? al_wrap((hits + 1n)) : hits), (al_truthy(miss) ? al_wrap((misses + 1n)) : misses), nextSweep, seq);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolStats")) {
    const replyTo = __xar_m.replyTo;
    const nonce = __xar_m.nonce;
    const sIdle = (
      ((!al_truthy(sweepDue)) && (al_len(idle) > 0n))
        ? hc.poolExpireIdle(idle, mapKeys(idle), now, null)
        : idle
    );
    const sPending = (
      ((!al_truthy(sweepDue)) && (al_len(pending) > 0n))
        ? acr_http__poolExpirePending(pending, mapKeys(pending), now, null)
        : pending
    );
    send(
      replyTo,
      AcrHttp__HttpPoolCounts(
        self(),
        nonce,
        new Map([
          [sym("hits"), hits],
          [sym("misses"), misses],
          [sym("idle"), hc.poolIdleCount(sIdle, mapKeys(sIdle))]
        ])
      )
    );
    return acr_http__poolActorLoop(limit, idleNs, sIdle, sPending, hits, misses, 0n, seq);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolStop")) {
    const replyTo = __xar_m.replyTo;
    const nonce = __xar_m.nonce;
    hc.poolExpireIdle(idle, mapKeys(idle), now, true);
    acr_http__poolExpirePending(pending, mapKeys(pending), now, true);
    send(replyTo, AcrHttp__HttpPoolStopped(self(), nonce));
    return sym("stopped");
  }
  return acr_http__poolActorLoop(limit, idleNs, idle, pending, hits, misses, nextSweep, seq);
}

/** Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors). */
// local
/** @param {Pid<AcrHttp__HttpPoolCmd>} pool @param {bigint} nonce @param {bigint} slice @param {bigint} rem @caps !actors @returns {(AcrHttp__HttpPoolReply | null)} */
function acr_http__poolAwaitReply(pool, nonce, slice, rem) {
  const w = ((rem < slice) ? rem : slice);
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolSocket")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        const cn = __xar_m.claimNonce;
        const fd = __xar_m.fd;
        if ((al_equal(from, pool) && (tag === nonce))) {
          return AcrHttp__HttpPoolSocket(from, tag, cn, fd);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolReturned")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        if ((al_equal(from, pool) && (tag === nonce))) {
          return AcrHttp__HttpPoolReturned(from, tag);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolCounts")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        const c = __xar_m.counts;
        if ((al_equal(from, pool) && (tag === nonce))) {
          return AcrHttp__HttpPoolCounts(from, tag, c);
        }
      }
      return null;
    }
  })();
  if ((!(got === null))) {
    return got;
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_http____acr_rt_pid_alive(pool))) {
    return acr_http__poolAwaitReply(pool, nonce, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolSocket")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        const cn = __xar_m.claimNonce;
        const fd = __xar_m.fd;
        if ((al_equal(from, pool) && (tag === nonce))) {
          return AcrHttp__HttpPoolSocket(from, tag, cn, fd);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolReturned")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        if ((al_equal(from, pool) && (tag === nonce))) {
          return AcrHttp__HttpPoolReturned(from, tag);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolCounts")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        const c = __xar_m.counts;
        if ((al_equal(from, pool) && (tag === nonce))) {
          return AcrHttp__HttpPoolCounts(from, tag, c);
        }
      }
      return null;
    }
  }
}

/** Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS. */
// local
/** @param {Pid<AcrHttp__HttpPoolCmd>} pool @param {string} key @param {(bigint | null)} cached @param {string} host @param {bigint} port @param {string} method @param {string} wire @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__poolCallerExchange(pool, key, cached, host, port, method, wire, timeoutMs) {
  const clean = (al_bool((!(cached === null))) && al_bool((net.acrTcpReadOpt(cached, 1n, 0n) === null)));
  const fd = (
    al_truthy(clean)
      ? cached
      : (() => {
        if ((!(cached === null))) {
          net.acrTcpClose(cached);
        }
        return net.acrTcpConnectOpt(host, port, timeoutMs);
      })()
  );
  const first = ((fd === null) ? [null, null, null] : hc.poolExchange(fd, wire, method, timeoutMs));
  const retry = (
    al_truthy(clean)
      ? (
        (al_bool((!(al_truthy(al_at(first, 2n))))) || al_bool((al_at(first, 0n) === null))) &&
        (al_equal(method, "GET") || (al_equal(method, "HEAD") || al_equal(method, "OPTIONS")))
      )
      : null
  );
  const fresh = (
    al_truthy(retry)
      ? (() => {
        if ((!(fd === null))) {
          net.acrTcpClose(fd);
        }
        return net.acrTcpConnectOpt(host, port, timeoutMs);
      })()
      : fd
  );
  const result = (
    al_truthy(retry)
      ? ((fresh === null) ? [null, null, null] : hc.poolExchange(fresh, wire, method, timeoutMs))
      : first
  );
  const retain = ((!(fresh === null)) ? al_at(result, 1n) : null);
  const hit = (
    al_truthy(clean)
      ? (al_truthy(al_at(first, 2n)) ? al_bool((!(al_at(first, 0n) === null))) : null)
      : null
  );
  if (((!(fresh === null)) && (!al_truthy(retain)))) {
    net.acrTcpClose(fresh);
  }
  if ((!al_truthy(acr_http____acr_rt_pid_alive(pool)))) {
    if ((al_truthy(retain) && (!(fresh === null)))) {
      net.acrTcpClose(fresh);
    }
  } else {
    const nonce = net.acrMonotonicNs();
    send(
      pool,
      AcrHttp__HttpPoolCheckin(
        self(),
        nonce,
        key,
        (al_truthy(retain) ? fresh : null),
        hit,
        ((!al_truthy(clean)) ? true : retry)
      )
    );
    if (((acr_http__poolAwaitReply(pool, nonce, 25n, 2000n) === null) &&
      al_truthy(retain) &&
      (!(fresh === null)))) {
      net.acrTcpClose(fresh);
    }
  }
  return al_at(result, 0n);
}

/** Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently. */
/** @param {bigint} maxIdlePerHost @param {bigint} idleTimeoutMs @caps (!io !actors) @returns {Pid<AcrHttp__HttpPoolCmd>} */
function acr_http__acrHttpPoolStart(maxIdlePerHost, idleTimeoutMs) {
  const idleMs = (((maxIdlePerHost <= 0n) || (idleTimeoutMs < 0n)) ? 0n : ((idleTimeoutMs > 86400000n) ? 86400000n : idleTimeoutMs));
  return spawn(
    (() => {
      return acr_http__poolActorLoop(maxIdlePerHost, al_wrap((idleMs * 1000000n)), new Map(), new Map(), 0n, 0n, 0n, 0n);
    }),
    null
  );
}

/** Validates framing, checks out an idle socket, then performs TCP I/O in the caller. */
// local
/** @template K, U @param {Pid<AcrHttp__HttpPoolCmd>} pool @param {string} host @param {bigint} port @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__poolRequestImpl(pool, host, port, method, path, headers, body, timeoutMs) {
  const reqPath = ((al_len(path) > 0n) ? path : "/");
  if (((!al_truthy(acr_http____acr_rt_pid_alive(pool))) ||
    (!(al_truthy(httpTokenRangeP(method, 0n, al_len(method))) &&
      al_truthy(wireAtomP(reqPath)) &&
      al_truthy(wireAtomP(host)) &&
      ((headers === null) || al_truthy(hc.poolHeadersSafeP(headers, mapKeys(headers)))))))) {
    return null;
  } else {
    const wire = hc.formatHttpRequestWire(host, port, method, reqPath, headers, body, true);
    const nonce = net.acrMonotonicNs();
    const key = (host + ":" + al_str(port));
    const ioMs = ((timeoutMs < 0n) ? 15000n : ((timeoutMs > 86400000n) ? 86400000n : timeoutMs));
    const deadline = al_wrap((nonce + 2000000000n));
    send(pool, AcrHttp__HttpPoolCheckout(self(), nonce, key, deadline));
    const rep = acr_http__poolAwaitReply(pool, nonce, 25n, 2000n);
    if ((rep === null)) {
      return null;
    } else {
      const __xar_m = rep;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolSocket")) {
        const claimNonce = __xar_m.claimNonce;
        const fd = __xar_m.fd;
        if ((net.acrMonotonicNs() >= al_wrap((deadline - 50000000n)))) {
          if ((!(fd === null))) {
            send(pool, AcrHttp__HttpPoolRelease(self(), claimNonce));
          }
          return null;
        } else {
          if ((!(fd === null))) {
            send(pool, AcrHttp__HttpPoolClaim(self(), claimNonce));
          }
          return acr_http__poolCallerExchange(pool, key, fd, host, port, method, wire, ioMs);
        }
      }
      return null;
    }
  }
}

/** Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers. */
/** @template K, U @param {Pid<AcrHttp__HttpPoolCmd>} pool @param {string} host @param {bigint} port @param {string} method @param {string} path @param {(ReadonlyMap<K, U> | null)} headers @param {string} body @param {bigint} timeoutMs @caps (!io !actors) @returns {(AcrHttp__HttpClientResp | null)} */
function acr_http__acrHttpPoolRequest(pool, host, port, method, path, headers, body, timeoutMs) {
  return acr_http__poolRequestImpl(pool, host, port, method, path, headers, body, timeoutMs);
}

/** Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped). */
/** @param {Pid<AcrHttp__HttpPoolCmd>} pool @caps (!io !actors) @returns {ReadonlyMap<string, bigint>} */
function acr_http__acrHttpPoolStats(pool) {
  if ((!al_truthy(acr_http____acr_rt_pid_alive(pool)))) {
    return new Map([[sym("hits"), 0n], [sym("misses"), 0n], [sym("idle"), 0n]]);
  } else {
    const nonce = sysTimeNs();
    send(pool, AcrHttp__HttpPoolStats(self(), nonce));
    const rep = acr_http__poolAwaitReply(pool, nonce, 25n, 2000n);
    if ((rep === null)) {
      return new Map([[sym("hits"), 0n], [sym("misses"), 0n], [sym("idle"), 0n]]);
    } else {
      const __xar_m = rep;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolCounts")) {
        const counts = __xar_m.counts;
        return counts;
      }
      return new Map([[sym("hits"), 0n], [sym("misses"), 0n], [sym("idle"), 0n]]);
    }
  }
}

/** Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail). */
/** @param {Pid<AcrHttp__HttpPoolCmd>} pool @caps (!io !actors) @returns {boolean} */
function acr_http__acrHttpPoolStop(pool) {
  if ((!al_truthy(acr_http____acr_rt_pid_alive(pool)))) {
    return null;
  } else {
    const nonce = sysTimeNs();
    monitor(pool);
    send(pool, AcrHttp__HttpPoolStop(self(), nonce));
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttp__HttpPoolStopped")) {
        const from = __xar_m.from;
        const tag = __xar_m.nonce;
        if ((al_equal(from, pool) && (tag === nonce))) {
          {
            const __xar_msg_2 = recvTimeout(2000n); // recv-match
            if (__xar_msg_2 === null) {
              null;
            } else {
              const __xar_m_2 = __xar_msg_2[1];
              if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                ((p) => al_equal(p, pool))(head(tail(__xar_m_2))))) {
                const p = head(tail(__xar_m_2));
                true;
              }
            }
          }
          return true;
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, pool)) {
          return null;
        }
      }
      return null;
    }
  }
}

