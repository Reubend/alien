// [Alien pure view (js) | 112 fns, 17 structs | 70 effectful]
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

// module acr_http_pool

// export: httppoolopts, make-httppoolopts, httppoolopts-max-conns-per-origin, httppoolopts-max-idle-ms, httppoolopts-request-timeout-ms, httppoolopts-max-concurrent-streams, httppoolopts-tls-opts, httppoolresp, make-httppoolresp, httppoolresp-status, httppoolresp-headers, httppoolresp-body, httppoolresp-reused, httppoolresp-resumed, httppoolresp-protocol, httppoolstats, make-httppoolstats, httppoolstats-requests, httppoolstats-connects, httppoolstats-reuses, httppoolstats-stale-retries, httppoolstats-idle-evictions, httppoolstats-psk-resumptions, httppoolstats-psk-tickets-cached, httppoolstats-h2-conns-opened, httppoolstats-h2-streams-muxed, httppoolstats-idle-conns, httppoolstats-active-conns, httppool, httppooldial, make-httppooldial, httppooldial-dial-ip, httppooldial-authority, httppooldial-partition-key, httppooldial-tls-opts, httppooldial-max-response-bytes, http-pool-default-opts, http-pool-new, http-pool-request, http-pool-request-opts, http-pool-dial, http-pool-dial-error, http-pool-request-pinned, http-pool-stats, http-pool-close, httppoolreqopts, make-httppoolreqopts, httppoolreqopts-p, httppoolreqopts-deadline-ns, httppoolreqopts-max-header-bytes, httppoolreqopts-max-response-bytes, httppoolreqopts-no-reuse, http-pool-req-opts-default, httppoolrespex, make-httppoolrespex, httppoolrespex-p, httppoolrespex-status, httppoolrespex-header-list, httppoolrespex-head-bytes, httppoolrespex-body, httppoolerr, poolerrinvalid, poolerrtrust, poolerrconnect, poolerrtlsorconnect, poolerrreset0, poolerrreset, poolerrtimeout, poolerrheadtoolarge, poolerrbodytoolarge, poolerrprotocol, poolerrbusy, poolerrclosed, http-pool-request-pinned-ex

// import result as res

// import acr_net as net

// import acr_tls as tls

// import acr_tls_asn1 as asn1

// import acr_tls_psk as psk

// import acr_http_parse as hp

// import acr_http_client as hc

// import acr_h2 as h2

// import acr_grpc_tls as gt

/** Heterogeneous response map value type returned by acr_http_client readers. */
/** @typedef {(bigint | string | ReadonlyMap<string, string>)} AcrHttpPool__RespVal */

/** Pool configuration bounds and default TLS client options. */
class AcrHttpPool__HttpPoolOpts {
  constructor(maxConnsPerOrigin, maxIdleMs, requestTimeoutMs, maxConcurrentStreams, tlsOpts) {
    this.maxConnsPerOrigin = maxConnsPerOrigin;
    this.maxIdleMs = maxIdleMs;
    this.requestTimeoutMs = requestTimeoutMs;
    this.maxConcurrentStreams = maxConcurrentStreams;
    this.tlsOpts = tlsOpts;
    Object.freeze(this);
  }
}

/** Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry. */
class AcrHttpPool__HttpPoolResp {
  constructor(status, headers, body, reused, resumed, protocol) {
    this.status = status;
    this.headers = headers;
    this.body = body;
    this.reused = reused;
    this.resumed = resumed;
    this.protocol = protocol;
    Object.freeze(this);
  }
}

/**
 * Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
 * Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
 * pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
 */
class AcrHttpPool__HttpPoolDial {
  constructor(dialIp, authority, partitionKey, tlsOpts, maxResponseBytes) {
    this.dialIp = dialIp;
    this.authority = authority;
    this.partitionKey = partitionKey;
    this.tlsOpts = tlsOpts;
    this.maxResponseBytes = maxResponseBytes;
    Object.freeze(this);
  }
}

/** Aggregate runtime statistics snapshot returned by http-pool-stats. */
class AcrHttpPool__HttpPoolStats {
  constructor(requests, connects, reuses, staleRetries, idleEvictions, pskResumptions, pskTicketsCached, h2ConnsOpened, h2StreamsMuxed, idleConns, activeConns) {
    this.requests = requests;
    this.connects = connects;
    this.reuses = reuses;
    this.staleRetries = staleRetries;
    this.idleEvictions = idleEvictions;
    this.pskResumptions = pskResumptions;
    this.pskTicketsCached = pskTicketsCached;
    this.h2ConnsOpened = h2ConnsOpened;
    this.h2StreamsMuxed = h2StreamsMuxed;
    this.idleConns = idleConns;
    this.activeConns = activeConns;
    Object.freeze(this);
  }
}

/** Monotonic checkout token allocator messages. */
/** @typedef {{ tag: "AcrHttpPool__TokVal", tok: bigint }} AcrHttpPool__TokReply */
/** @param {bigint} tok @returns {AcrHttpPool__TokReply} */
function AcrHttpPool__TokVal(tok) { return { tag: "AcrHttpPool__TokVal", tok }; }

/** @typedef {{ tag: "AcrHttpPool__TokNext", replyTo: Pid<AcrHttpPool__TokReply> } | { tag: "AcrHttpPool__TokStop" }} AcrHttpPool__TokCmd */
/** @param {Pid<AcrHttpPool__TokReply>} replyTo @returns {AcrHttpPool__TokCmd} */
function AcrHttpPool__TokNext(replyTo) { return { tag: "AcrHttpPool__TokNext", replyTo }; }
/** @returns {AcrHttpPool__TokCmd} */
function AcrHttpPool__TokStop() { return { tag: "AcrHttpPool__TokStop" }; }

/** Opaque handle to an actor-supervised connection pool. */
class AcrHttpPool__HttpPool {
  constructor(coord, tokGen, opts) {
    this.coord = coord;
    this.tokGen = tokGen;
    this.opts = opts;
    Object.freeze(this);
  }
}

/** Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn. */
/** @returns {AcrHttpPool__HttpPoolOpts} */
function acr_http_pool__httpPoolDefaultOpts() {
  return acr_http_pool__makeHttppoolopts(8n, 30000n, 10000n, 100n, new Map());
}

/** Clamp positive option value into [lo, hi], substituting dflt when non-positive. */
// local
/** @param {bigint} v @param {bigint} dflt @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_http_pool__clampPos(v, dflt, lo, hi) {
  const x = ((v > 0n) ? v : dflt);
  if ((x < lo)) {
    return lo;
  } else if ((x > hi)) {
    return hi;
  } else {
    return x;
  }
}

/** Normalize user pool options into safe operational bounds. */
// local
/** @param {AcrHttpPool__HttpPoolOpts} o @returns {AcrHttpPool__HttpPoolOpts} */
function acr_http_pool__normOpts(o) {
  return acr_http_pool__makeHttppoolopts(
    acr_http_pool__clampPos(acr_http_pool__httppooloptsMaxConnsPerOrigin(o), 8n, 1n, 256n),
    acr_http_pool__clampPos(acr_http_pool__httppooloptsMaxIdleMs(o), 30000n, 10n, 86400000n),
    acr_http_pool__clampPos(acr_http_pool__httppooloptsRequestTimeoutMs(o), 10000n, 50n, 86400000n),
    acr_http_pool__clampPos(acr_http_pool__httppooloptsMaxConcurrentStreams(o), 100n, 1n, 1024n),
    acr_http_pool__httppooloptsTlsOpts(o)
  );
}

/** Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives. */
// local
/** @param {bigint} seq @param {Pid<AcrHttpPool__PoolCmd>} coord @caps !actors @returns {string} */
function acr_http_pool__tokGenLoop(seq, coord) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrHttpPool__TokNext")) {
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrHttpPool__TokVal(seq));
    return acr_http_pool__tokGenLoop(al_wrap((seq + 1n)), coord);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrHttpPool__TokStop")) {
    return sym("stopped");
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (al_equal(p, coord)) {
      return sym("stopped");
    }
  }
  return null;
}

/** Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped. */
// local
/** @param {AcrHttpPool__HttpPool} pool @caps !actors @returns {bigint} */
function acr_http_pool__nextTok(pool) {
  const me = self();
  send(acr_http_pool__httppoolTokGen(pool), AcrHttpPool__TokNext(me));
  const __xar_msg = recvTimeout(2000n); // recv-match
  if (__xar_msg === null) {
    return -1n;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__TokVal")) {
      const t0 = __xar_m.tok;
      return t0;
    }
    return null;
  }
}

/**
 * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
 * (no monitor): whether a local pid names a live actor.
 */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_http_pool____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Compare two ASCII/UTF-8 strings lexicographically by byte value. */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} na @param {bigint} nb @returns {boolean} */
function acr_http_pool__strLtLoop(a, b, i, na, nb) {
  if (((i >= na) && (i >= nb))) {
    return null;
  } else if ((i >= na)) {
    return true;
  } else if ((i >= nb)) {
    return null;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return acr_http_pool__strLtLoop(a, b, al_wrap((i + 1n)), na, nb);
  }
}

/** Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack. */
// local
/** @param {readonly [string, string][]} pre @param {readonly [string, string][]} tail_2 @returns {readonly [string, string][]} */
function acr_http_pool__revSymOnto(pre, tail_2) {
  if ((pre === null)) {
    return tail_2;
  } else {
    return acr_http_pool__revSymOnto(tail(pre), cons(head(pre), tail_2));
  }
}

/** Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack). */
// local
/** @param {[string, string]} item @param {readonly [string, string][]} xs @param {readonly [string, string][]} pre @returns {readonly [string, string][]} */
function acr_http_pool__insertSymKeyLoop(item, xs, pre) {
  if ((xs === null)) {
    return acr_http_pool__revSymOnto(pre, [item]);
  } else if (al_truthy(acr_http_pool__strLtLoop(item[0], head(xs)[0], 0n, al_len(item[0]), al_len(head(xs)[0])))) {
    return acr_http_pool__revSymOnto(pre, cons(item, xs));
  } else {
    return acr_http_pool__insertSymKeyLoop(item, tail(xs), cons(head(xs), pre));
  }
}

/** Insert (cons key-str sym) into a sorted list ascending by key-str. */
// local
/** @param {[string, string]} item @param {readonly [string, string][]} xs @returns {readonly [string, string][]} */
function acr_http_pool__insertSymKey(item, xs) {
  return acr_http_pool__insertSymKeyLoop(item, xs, null);
}

/** Sort symbol keys deterministically by their string names. */
// local
/** @param {readonly string[]} ks @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_http_pool__sortSymKeys(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return acr_http_pool__sortSymKeys(tail(ks), acr_http_pool__insertSymKey(cons(al_str(k), k), acc));
  }
}

/** Hash every sorted TLS security option key/value pair into acc. */
// local
/** @param {ReadonlyMap<string, string>} m @param {readonly [string, string][]} ks @param {readonly string[]} acc @returns {readonly string[]} */
function acr_http_pool__hashTlsOptsLoop(m, ks, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = tail(head(ks));
    const ks0 = head(head(ks));
    const v = (m.get(k) ?? null);
    return acr_http_pool__hashTlsOptsLoop(m, tail(ks), cons((sha256(ks0) + sha256(v)), acc));
  }
}

/**
 * Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
 * options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
 */
// local
/** @param {string} scheme @param {string} host @param {bigint} port @param {ReadonlyMap<string, string>} topts @param {string} alpn @returns {string} */
function acr_http_pool__tlsScopeDigest(scheme, host, port, topts, alpn) {
  const sni = al_map_get_or(topts, sym("sni"), host);
  const insec = (
    al_equal(al_map_get_or(topts, sym("insecure-skip-verify"), "false"), "true")
      ? "true"
      : "false"
  );
  const m0 = mapDel(mapDel(topts, sym("session-ticket")), sym("timeout-ms"));
  const m1 = mapPut(mapPut(mapPut(m0, sym("sni"), sni), sym("alpn"), alpn), sym("insecure-skip-verify"), insec);
  const sorted = acr_http_pool__sortSymKeys(mapKeys(m1), null);
  const hdr = ("alien-http-pool-tls-scope-v1" + sha256(scheme) + sha256(host) + sha256(al_str(port)));
  const parts = acr_http_pool__hashTlsOptsLoop(m1, sorted, [hdr]);
  return sha256(bytesConcat(parts));
}

/** Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest. */
// local
/** @param {string} scheme @param {string} host @param {bigint} port @param {ReadonlyMap<string, string>} topts @returns {string} */
function acr_http_pool__originKeyFor(scheme, host, port, topts) {
  if (al_equal(scheme, "https")) {
    return ("https://" + host + ":" + al_str(port) + "#" + acr_http_pool__tlsScopeDigest("https", host, port, topts, "http/1.1"));
  } else if (al_equal(scheme, "h2")) {
    return ("h2://" + host + ":" + al_str(port) + "#" + acr_http_pool__tlsScopeDigest("h2", host, port, topts, "h2"));
  } else {
    return (scheme + "://" + host + ":" + al_str(port));
  }
}

/** True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_pool__visibleP(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (((al_at(s, i) <= 32n) || (al_at(s, i) === 127n))) {
    return null;
  } else {
    return acr_http_pool__visibleP(s, al_wrap((i + 1n)), n);
  }
}

/** Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent. */
// local
/** @param {ReadonlyMap<string, string>} hdrs @param {readonly string[]} ks @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function acr_http_pool__stripHostHeaders(hdrs, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return acr_http_pool__stripHostHeaders(hdrs, tail(ks), (
      al_equal(hp.httpAsciiLower(hp.httpTrimOws(k)), "host")
        ? acc
        : mapPut(acc, k, (hdrs.get(k) ?? null))
    ));
  }
}

/**
 * Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
 * caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
 */
// local
/** @param {ReadonlyMap<string, string>} headers @param {readonly string[]} keys @returns {boolean} */
function acr_http_pool__poolH1HeadersSafeP(headers, keys) {
  if ((keys === null)) {
    return true;
  } else {
    const name = hp.httpAsciiLower(hp.httpTrimOws(head(keys)));
    return (
      (!(al_equal(name, "transfer-encoding") ||
        al_equal(name, "content-length") ||
        al_equal(name, "connection")))
        ? acr_http_pool__poolH1HeadersSafeP(headers, tail(keys))
        : null
    );
  }
}

/**
 * Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
 * for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
 */
// local
/** @param {string} scheme @param {string} ip @param {bigint} port @param {string} auth @param {string} part @param {ReadonlyMap<string, string>} topts @param {bigint} cap @returns {string} */
function acr_http_pool__dialOriginKey(scheme, ip, port, auth, part, topts, cap) {
  const tlsD = (al_equal(scheme, "https") ? acr_http_pool__tlsScopeDigest("https", ip, port, topts, "http/1.1") : (al_equal(scheme, "h2") ? acr_http_pool__tlsScopeDigest("h2", ip, port, topts, "h2") : ""));
  return ("dial:" + scheme + "://" + ip + ":" + al_str(port) + "#" + sha256(
    bytesConcat(
      [
        "alien-http-pool-dial-v1",
        sha256(scheme),
        sha256(ip),
        sha256(al_str(port)),
        sha256(auth),
        sha256(part),
        sha256(tlsD),
        sha256(al_str(cap))
      ]
    )
  ));
}

/** One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline. */
/** @typedef {{ tag: "AcrHttpPool__IdleTcp", fd: bigint, expiresNs: bigint } | { tag: "AcrHttpPool__IdleTls", conn: tls.Tlsconnection, expiresNs: bigint }} AcrHttpPool__IdleConn */
/** @param {bigint} fd @param {bigint} expiresNs @returns {AcrHttpPool__IdleConn} */
function AcrHttpPool__IdleTcp(fd, expiresNs) { return { tag: "AcrHttpPool__IdleTcp", fd, expiresNs }; }
/** @param {tls.Tlsconnection} conn @param {bigint} expiresNs @returns {AcrHttpPool__IdleConn} */
function AcrHttpPool__IdleTls(conn, expiresNs) { return { tag: "AcrHttpPool__IdleTls", conn, expiresNs }; }

/** One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts). */
class AcrHttpPool__H2Slot {
  constructor(id, client, inFlight, lastUsedNs, draining) {
    this.id = id;
    this.client = client;
    this.inFlight = inFlight;
    this.lastUsedNs = lastUsedNs;
    this.draining = draining;
    Object.freeze(this);
  }
}

/** A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs. */
/** @typedef {{ tag: "AcrHttpPool__LeaseH1", origin: string, handle: (bigint | null) } | { tag: "AcrHttpPool__LeaseH2Conn", origin: string } | { tag: "AcrHttpPool__LeaseH2Stream", origin: string, slotId: bigint }} AcrHttpPool__PoolLease */
/** @param {string} origin @param {(bigint | null)} handle @returns {AcrHttpPool__PoolLease} */
function AcrHttpPool__LeaseH1(origin, handle) { return { tag: "AcrHttpPool__LeaseH1", origin, handle }; }
/** @param {string} origin @returns {AcrHttpPool__PoolLease} */
function AcrHttpPool__LeaseH2Conn(origin) { return { tag: "AcrHttpPool__LeaseH2Conn", origin }; }
/** @param {string} origin @param {bigint} slotId @returns {AcrHttpPool__PoolLease} */
function AcrHttpPool__LeaseH2Stream(origin, slotId) { return { tag: "AcrHttpPool__LeaseH2Stream", origin, slotId }; }

/** Replies sent from the pool coordinator to caller actors. */
/** @typedef {{ tag: "AcrHttpPool__CheckoutTcp", tok: bigint, fd: bigint } | { tag: "AcrHttpPool__CheckoutTls", tok: bigint, conn: tls.Tlsconnection, ticket: string } | { tag: "AcrHttpPool__CheckoutFresh", tok: bigint, ticket: string } | { tag: "AcrHttpPool__H1Opened", tok: bigint, conn: (hp.Dlsrc | null) } | { tag: "AcrHttpPool__CheckoutH2Use", tok: bigint, slotId: bigint, client: h2.H2client, reused: boolean } | { tag: "AcrHttpPool__CheckoutH2Connect", tok: bigint, ticket: string } | { tag: "AcrHttpPool__CheckoutDenied", tok: bigint, reason: string } | { tag: "AcrHttpPool__PoolCancelAck", tok: bigint } | { tag: "AcrHttpPool__PoolStatsRes", tok: bigint, stats: AcrHttpPool__HttpPoolStats } | { tag: "AcrHttpPool__PoolAck", tok: bigint, ok: boolean }} AcrHttpPool__PoolReply */
/** @param {bigint} tok @param {bigint} fd @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__CheckoutTcp(tok, fd) { return { tag: "AcrHttpPool__CheckoutTcp", tok, fd }; }
/** @param {bigint} tok @param {tls.Tlsconnection} conn @param {string} ticket @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__CheckoutTls(tok, conn, ticket) { return { tag: "AcrHttpPool__CheckoutTls", tok, conn, ticket }; }
/** @param {bigint} tok @param {string} ticket @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__CheckoutFresh(tok, ticket) { return { tag: "AcrHttpPool__CheckoutFresh", tok, ticket }; }
/** @param {bigint} tok @param {(hp.Dlsrc | null)} conn @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__H1Opened(tok, conn) { return { tag: "AcrHttpPool__H1Opened", tok, conn }; }
/** @param {bigint} tok @param {bigint} slotId @param {h2.H2client} client @param {boolean} reused @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__CheckoutH2Use(tok, slotId, client, reused) { return { tag: "AcrHttpPool__CheckoutH2Use", tok, slotId, client, reused }; }
/** @param {bigint} tok @param {string} ticket @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__CheckoutH2Connect(tok, ticket) { return { tag: "AcrHttpPool__CheckoutH2Connect", tok, ticket }; }
/** @param {bigint} tok @param {string} reason @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__CheckoutDenied(tok, reason) { return { tag: "AcrHttpPool__CheckoutDenied", tok, reason }; }
/** @param {bigint} tok @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__PoolCancelAck(tok) { return { tag: "AcrHttpPool__PoolCancelAck", tok }; }
/** @param {bigint} tok @param {AcrHttpPool__HttpPoolStats} stats @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__PoolStatsRes(tok, stats) { return { tag: "AcrHttpPool__PoolStatsRes", tok, stats }; }
/** @param {bigint} tok @param {boolean} ok @returns {AcrHttpPool__PoolReply} */
function AcrHttpPool__PoolAck(tok, ok) { return { tag: "AcrHttpPool__PoolAck", tok, ok }; }

/** Commands accepted by the pool coordinator actor. */
/** @typedef {{ tag: "AcrHttpPool__PoolCheckout", origin: string, h2P: boolean, replyTo: Pid<AcrHttpPool__PoolReply>, tok: bigint } | { tag: "AcrHttpPool__PoolWaitCancel", origin: string, h2P: boolean, replyTo: Pid<AcrHttpPool__PoolReply>, tok: bigint } | { tag: "AcrHttpPool__PoolH1Opened", holder: Pid<AcrHttpPool__PoolReply>, tok: bigint, conn: (hp.Dlsrc | null) } | { tag: "AcrHttpPool__PoolReleaseH1", origin: string, conn: (AcrHttpPool__IdleConn | null), connected: boolean, resumed: boolean, staleRetry: boolean, ticket: string, holder: Pid<AcrHttpPool__PoolReply>, tok: bigint } | { tag: "AcrHttpPool__PoolH2Register", origin: string, client: (h2.H2client | null), resumed: boolean, ticket: string, replyTo: Pid<AcrHttpPool__PoolReply>, connTok: bigint, regTok: bigint } | { tag: "AcrHttpPool__PoolH2Done", origin: string, slotId: bigint, health: string, staleRetry: boolean, holder: Pid<AcrHttpPool__PoolReply>, tok: bigint } | { tag: "AcrHttpPool__PoolStatsReq", replyTo: Pid<AcrHttpPool__PoolReply>, tok: bigint } | { tag: "AcrHttpPool__PoolClose", replyTo: Pid<AcrHttpPool__PoolReply>, tok: bigint }} AcrHttpPool__PoolCmd */
/** @param {string} origin @param {boolean} h2P @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolCheckout(origin, h2P, replyTo, tok) { return { tag: "AcrHttpPool__PoolCheckout", origin, h2P, replyTo, tok }; }
/** @param {string} origin @param {boolean} h2P @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolWaitCancel(origin, h2P, replyTo, tok) { return { tag: "AcrHttpPool__PoolWaitCancel", origin, h2P, replyTo, tok }; }
/** @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {(hp.Dlsrc | null)} conn @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolH1Opened(holder, tok, conn) { return { tag: "AcrHttpPool__PoolH1Opened", holder, tok, conn }; }
/** @param {string} origin @param {(AcrHttpPool__IdleConn | null)} conn @param {boolean} connected @param {boolean} resumed @param {boolean} staleRetry @param {string} ticket @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolReleaseH1(origin, conn, connected, resumed, staleRetry, ticket, holder, tok) { return { tag: "AcrHttpPool__PoolReleaseH1", origin, conn, connected, resumed, staleRetry, ticket, holder, tok }; }
/** @param {string} origin @param {(h2.H2client | null)} client @param {boolean} resumed @param {string} ticket @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} connTok @param {bigint} regTok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolH2Register(origin, client, resumed, ticket, replyTo, connTok, regTok) { return { tag: "AcrHttpPool__PoolH2Register", origin, client, resumed, ticket, replyTo, connTok, regTok }; }
/** @param {string} origin @param {bigint} slotId @param {string} health @param {boolean} staleRetry @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolH2Done(origin, slotId, health, staleRetry, holder, tok) { return { tag: "AcrHttpPool__PoolH2Done", origin, slotId, health, staleRetry, holder, tok }; }
/** @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolStatsReq(replyTo, tok) { return { tag: "AcrHttpPool__PoolStatsReq", replyTo, tok }; }
/** @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @returns {AcrHttpPool__PoolCmd} */
function AcrHttpPool__PoolClose(replyTo, tok) { return { tag: "AcrHttpPool__PoolClose", replyTo, tok }; }

/** Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters. */
class AcrHttpPool__OriginSt {
  constructor(idle, active, waiters, h2Slots, h2Connecting, h2Waiters, ticket) {
    this.idle = idle;
    this.active = active;
    this.waiters = waiters;
    this.h2Slots = h2Slots;
    this.h2Connecting = h2Connecting;
    this.h2Waiters = h2Waiters;
    this.ticket = ticket;
    Object.freeze(this);
  }
}

/** Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state. */
class AcrHttpPool__PoolSt {
  constructor(opts, origins, leases, monitored, closing, closeWaiters, nextH2Id, requests, connects, reuses, staleRetries, idleEvictions, pskResumptions, h2ConnsOpened, h2StreamsMuxed) {
    this.opts = opts;
    this.origins = origins;
    this.leases = leases;
    this.monitored = monitored;
    this.closing = closing;
    this.closeWaiters = closeWaiters;
    this.nextH2Id = nextH2Id;
    this.requests = requests;
    this.connects = connects;
    this.reuses = reuses;
    this.staleRetries = staleRetries;
    this.idleEvictions = idleEvictions;
    this.pskResumptions = pskResumptions;
    this.h2ConnsOpened = h2ConnsOpened;
    this.h2StreamsMuxed = h2StreamsMuxed;
    Object.freeze(this);
  }
}

/** Empty per-origin state record. */
// local
/** @returns {AcrHttpPool__OriginSt} */
function acr_http_pool__emptyOrigin() {
  return acr_http_pool__makeOriginst(null, 0n, null, null, 0n, null, "");
}

/** True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset. */
// local
/** @param {string} method @returns {boolean} */
function acr_http_pool__idempotentMethodP(method) {
  return (
    al_equal(method, "GET") ||
    (al_equal(method, "HEAD") || (al_equal(method, "PUT") || al_equal(method, "DELETE")))
  );
}

/** Remaining milliseconds until deadline-ns (0 when expired). */
// local
/** @param {bigint} deadlineNs @caps !io @returns {bigint} */
function acr_http_pool__msLeft(deadlineNs) {
  const rem = al_wrap((deadlineNs - net.acrMonotonicNs()));
  if ((rem <= 0n)) {
    return 0n;
  } else {
    return al_wrap(al_div(al_wrap((rem + 999999n)), 1000000n));
  }
}

/** Safe send ignoring full/dead mailboxes on cleanup or cancel paths. */
// local
/** @template M @param {Pid<M>} to_2 @param {M} msg @caps (!actors !try) @returns {boolean} */
function acr_http_pool__safeSend(to_2, msg) {
  const r = xaTry(
    (() => {
      send(to_2, msg);
      return true;
    })
  );
  return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
}

/** Close one IdleConn (plain TCP fd or TLSConnection) cleanly. */
// local
/** @param {AcrHttpPool__IdleConn} c @caps (!io !try) @returns {boolean} */
function acr_http_pool__closeIdleConn(c) {
  const __xar_m = c;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTcp")) {
    const fd = __xar_m.fd;
    return net.acrTcpClose(fd);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTls")) {
    const conn = __xar_m.conn;
    const _ = xaTry(
      (() => {
        return tls.acrTlsClose(conn);
      })
    );
    return true;
  }
  return null;
}

/** Close one H2Client asynchronously so the coordinator never blocks on transport teardown. */
// local
/** @param {h2.H2client} cli @caps (!io !actors !try) @returns {boolean} */
function acr_http_pool__closeH2Async(cli) {
  spawn(
    (() => {
      xaTry(
        (() => {
          return h2.acrH2Close(cli);
        })
      );
      return sym("closed");
    }),
    null
  );
  return true;
}

/** Extract the stable transport handle without relying on an old TLS epoch to close it. */
// local
/** @param {hp.Dlsrc} s @returns {bigint} */
function acr_http_pool__srcHandle(s) {
  const __xar_m = s;
  if (false) {
    return fd;
  }
  if (false) {
    const __xar_m_2 = tc;
    if (false) {
      return fd;
    }
    return null;
  }
  return null;
}

/** The handle remains safe to close after another path closes the same generation. */
// local
/** @param {AcrHttpPool__IdleConn} c @returns {bigint} */
function acr_http_pool__idleHandle(c) {
  const __xar_m = c;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTcp")) {
    const fd = __xar_m.fd;
    return fd;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTls")) {
    const tc = __xar_m.conn;
    return acr_http_pool__srcHandle(hp.dltls(tc));
  }
  return null;
}

/** Expiry timestamp in ns of an IdleConn. */
// local
/** @param {AcrHttpPool__IdleConn} c @returns {bigint} */
function acr_http_pool__idleExpires(c) {
  const __xar_m = c;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTcp")) {
    const exp = __xar_m.expiresNs;
    return exp;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTls")) {
    const exp = __xar_m.expiresNs;
    return exp;
  }
  return null;
}

/** Close every IdleConn in xs and return the count closed. */
// local
/** @param {readonly AcrHttpPool__IdleConn[]} xs @param {bigint} acc @caps (!io !try) @returns {bigint} */
function acr_http_pool__closeIdleList(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    acr_http_pool__closeIdleConn(head(xs));
    return acr_http_pool__closeIdleList(tail(xs), al_wrap((acc + 1n)));
  }
}

/** Partition idle entries into unexpired (kept in order) and expired (closed immediately). */
// local
/** @param {readonly AcrHttpPool__IdleConn[]} xs @param {bigint} now @param {readonly AcrHttpPool__IdleConn[]} keep @param {bigint} evicted @caps (!io !try) @returns {[readonly AcrHttpPool__IdleConn[], bigint]} */
function acr_http_pool__pruneIdleList(xs, now, keep, evicted) {
  if ((xs === null)) {
    return cons(reverse(keep), evicted);
  } else {
    const c = head(xs);
    if ((acr_http_pool__idleExpires(c) <= now)) {
      acr_http_pool__closeIdleConn(c);
      return acr_http_pool__pruneIdleList(tail(xs), now, keep, al_wrap((evicted + 1n)));
    } else {
      return acr_http_pool__pruneIdleList(tail(xs), now, cons(c, keep), evicted);
    }
  }
}

/** Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted). */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} slots @param {bigint} now @param {bigint} idleNs @param {readonly AcrHttpPool__H2Slot[]} keep @param {bigint} evicted @caps (!io !actors !try) @returns {[readonly AcrHttpPool__H2Slot[], bigint]} */
function acr_http_pool__pruneH2Slots(slots, now, idleNs, keep, evicted) {
  if ((slots === null)) {
    return cons(reverse(keep), evicted);
  } else {
    const s = head(slots);
    if (((acr_http_pool__h2slotInFlight(s) === 0n) &&
      (al_truthy(acr_http_pool__h2slotDraining(s)) ||
        (al_wrap((acr_http_pool__h2slotLastUsedNs(s) + idleNs)) <= now)))) {
      acr_http_pool__closeH2Async(acr_http_pool__h2slotClient(s));
      return acr_http_pool__pruneH2Slots(tail(slots), now, idleNs, keep, al_wrap((evicted + 1n)));
    } else {
      return acr_http_pool__pruneH2Slots(tail(slots), now, idleNs, cons(s, keep), evicted);
    }
  }
}

/** No outstanding work can depend on an origin once its leases and waiters are gone. */
// local
/** @param {AcrHttpPool__OriginSt} o @returns {boolean} */
function acr_http_pool__originQuiescentP(o) {
  return (
    (acr_http_pool__originstActive(o) === 0n)
      ? (
        (acr_http_pool__originstH2Connecting(o) === 0n)
          ? (
            (acr_http_pool__originstWaiters(o) === null)
              ? (
                (acr_http_pool__originstH2Waiters(o) === null)
                  ? acr_http_pool__h2SlotsIdleP(acr_http_pool__originstH2Slots(o))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Do not evict an H2 origin while any multiplexed stream still uses it. */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} xs @returns {boolean} */
function acr_http_pool__h2SlotsIdleP(xs) {
  return (
    (xs === null)
      ? true
      : (
        (acr_http_pool__h2slotInFlight(head(xs)) === 0n)
          ? acr_http_pool__h2SlotsIdleP(tail(xs))
          : null
      )
  );
}

/** Evict expired connections and tickets, then drop origins with no remaining state. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {readonly string[]} ks @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__pruneAllOrigins(st, ks, now) {
  if ((ks === null)) {
    return st;
  } else {
    const k = head(ks);
    const o = (acr_http_pool__poolstOrigins(st).get(k) ?? null);
    const idleNs = al_wrap((acr_http_pool__httppooloptsMaxIdleMs(acr_http_pool__poolstOpts(st)) * 1000000n));
    const pr1 = acr_http_pool__pruneIdleList(acr_http_pool__originstIdle(o), now, null, 0n);
    const pr2 = acr_http_pool__pruneH2Slots(acr_http_pool__originstH2Slots(o), now, idleNs, null, 0n);
    const ticket = acr_http_pool__freshTicketOrEmpty(acr_http_pool__originstTicket(o));
    const o1 = acr_http_pool__originstWithTicket(
      acr_http_pool__originstWithH2Slots(acr_http_pool__originstWithIdle(o, head(pr1)), head(pr2)),
      ticket
    );
    const ev = al_wrap((tail(pr1) + tail(pr2)));
    const empty = (
      (head(pr1) === null)
        ? (
          (head(pr2) === null)
            ? (al_equal(ticket, "") ? acr_http_pool__originQuiescentP(o1) : null)
            : null
        )
        : null
    );
    const origins = acr_http_pool__poolstOrigins(st);
    const st1 = acr_http_pool__poolstWithIdleEvictions(
      acr_http_pool__poolstWithOrigins(
        st,
        (al_truthy(empty) ? mapDel(origins, k) : mapPut(origins, k, o1))
      ),
      al_wrap((acr_http_pool__poolstIdleEvictions(st) + ev))
    );
    return acr_http_pool__pruneAllOrigins(st1, tail(ks), now);
  }
}

/** Bound retained origin keys, including those holding only idle sockets or TLS tickets. */
// local
/** @returns {bigint} */
function acr_http_pool__maxOrigins() {
  return 256n;
}

/** Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {readonly string[]} ks @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__evictOrigin(st, ks) {
  if ((ks === null)) {
    return st;
  } else {
    const os = acr_http_pool__poolstOrigins(st);
    const k = head(ks);
    const o = (os.get(k) ?? null);
    if ((!al_truthy(acr_http_pool__originQuiescentP(o)))) {
      return acr_http_pool__evictOrigin(st, tail(ks));
    } else {
      const h1 = acr_http_pool__closeIdleList(acr_http_pool__originstIdle(o), 0n);
      const h2_2 = acr_http_pool__originstH2Slots(o);
      acr_http_pool__drainH2SlotsOnClose(h2_2, null);
      return acr_http_pool__poolstWithIdleEvictions(
        acr_http_pool__poolstWithOrigins(st, mapDel(os, k)),
        al_wrap((acr_http_pool__poolstIdleEvictions(st) + al_wrap((h1 + al_len(h2_2)))))
      );
    }
  }
}

/** Earliest idle expiry timestamp across a single H1 idle list. */
// local
/** @param {readonly AcrHttpPool__IdleConn[]} xs @param {bigint} best @returns {bigint} */
function acr_http_pool__minIdleExp(xs, best) {
  if ((xs === null)) {
    return best;
  } else {
    const e = acr_http_pool__idleExpires(head(xs));
    return acr_http_pool__minIdleExp(tail(xs), (((best === 0n) || (e < best)) ? e : best));
  }
}

/** Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots. */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} slots @param {bigint} idleNs @param {bigint} best @returns {bigint} */
function acr_http_pool__minH2Exp(slots, idleNs, best) {
  if ((slots === null)) {
    return best;
  } else {
    const s = head(slots);
    if ((acr_http_pool__h2slotInFlight(s) === 0n)) {
      const e = al_wrap((acr_http_pool__h2slotLastUsedNs(s) + idleNs));
      return acr_http_pool__minH2Exp(tail(slots), idleNs, (((best === 0n) || (e < best)) ? e : best));
    } else {
      return acr_http_pool__minH2Exp(tail(slots), idleNs, best);
    }
  }
}

/** Earliest idle expiry timestamp across all origins (0 when no idle connections exist). */
// local
/** @param {ReadonlyMap<string, AcrHttpPool__OriginSt>} origins @param {readonly string[]} ks @param {bigint} idleNs @param {bigint} best @returns {bigint} */
function acr_http_pool__nextEvictNs(origins, ks, idleNs, best) {
  if ((ks === null)) {
    return best;
  } else {
    const o = (origins.get(head(ks)) ?? null);
    const b1 = acr_http_pool__minIdleExp(acr_http_pool__originstIdle(o), best);
    const b2 = acr_http_pool__minH2Exp(acr_http_pool__originstH2Slots(o), idleNs, b1);
    return acr_http_pool__nextEvictNs(origins, tail(ks), idleNs, b2);
  }
}

/** Remove a waiter matching both reply-to pid and tok from a waiter queue. */
// local
/** @param {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} ws @param {Pid<AcrHttpPool__PoolReply>} who @param {bigint} tok @param {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} acc @returns {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} */
function acr_http_pool__dropWaiter(ws, who, tok, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else if ((al_equal(head(head(ws)), who) && (tail(head(ws)) === tok))) {
    return acr_http_pool__dropWaiter(tail(ws), who, tok, acc);
  } else {
    return acr_http_pool__dropWaiter(tail(ws), who, tok, cons(head(ws), acc));
  }
}

/** Remove every waiter belonging to exited actor who from a waiter queue. */
// local
/** @param {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} ws @param {Pid<AcrHttpPool__PoolReply>} who @param {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} acc @returns {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} */
function acr_http_pool__dropWaitersOf(ws, who, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(ws)), who)) {
    return acr_http_pool__dropWaitersOf(tail(ws), who, acc);
  } else {
    return acr_http_pool__dropWaitersOf(tail(ws), who, cons(head(ws), acc));
  }
}

/** Reply CheckoutDenied to every waiting actor in ws. */
// local
/** @param {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} ws @param {string} reason @caps (!actors !try) @returns {boolean} */
function acr_http_pool__failWaiters(ws, reason) {
  if ((ws === null)) {
    return true;
  } else {
    acr_http_pool__safeSend(head(head(ws)), AcrHttpPool__CheckoutDenied(tail(head(ws)), reason));
    return acr_http_pool__failWaiters(tail(ws), reason);
  }
}

/** Reply PoolAck to every pending PoolClose caller. */
// local
/** @param {readonly [Pid<AcrHttpPool__PoolReply>, bigint][]} ws @param {boolean} ok @caps (!actors !try) @returns {boolean} */
function acr_http_pool__ackCloseWaiters(ws, ok) {
  if ((ws === null)) {
    return true;
  } else {
    acr_http_pool__safeSend(head(head(ws)), AcrHttpPool__PoolAck(tail(head(ws)), ok));
    return acr_http_pool__ackCloseWaiters(tail(ws), ok);
  }
}

/** Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose. */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} slots @param {readonly AcrHttpPool__H2Slot[]} keep @caps (!io !actors !try) @returns {readonly AcrHttpPool__H2Slot[]} */
function acr_http_pool__drainH2SlotsOnClose(slots, keep) {
  if ((slots === null)) {
    return reverse(keep);
  } else {
    const s = head(slots);
    if ((acr_http_pool__h2slotInFlight(s) === 0n)) {
      acr_http_pool__closeH2Async(acr_http_pool__h2slotClient(s));
      return acr_http_pool__drainH2SlotsOnClose(tail(slots), keep);
    } else {
      return acr_http_pool__drainH2SlotsOnClose(tail(slots), cons(acr_http_pool__h2slotWithDraining(s, true), keep));
    }
  }
}

/** Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters. */
// local
/** @param {ReadonlyMap<string, AcrHttpPool__OriginSt>} origins @param {readonly string[]} ks @caps (!io !actors !try) @returns {ReadonlyMap<string, AcrHttpPool__OriginSt>} */
function acr_http_pool__beginCloseOrigins(origins, ks) {
  if ((ks === null)) {
    return origins;
  } else {
    const k = head(ks);
    const o = (origins.get(k) ?? null);
    acr_http_pool__closeIdleList(acr_http_pool__originstIdle(o), 0n);
    acr_http_pool__failWaiters(acr_http_pool__originstWaiters(o), "pool closed");
    acr_http_pool__failWaiters(acr_http_pool__originstH2Waiters(o), "pool closed");
    const remH2 = acr_http_pool__drainH2SlotsOnClose(acr_http_pool__originstH2Slots(o), null);
    const o1 = acr_http_pool__originstWithH2Waiters(
      acr_http_pool__originstWithH2Slots(
        acr_http_pool__originstWithWaiters(acr_http_pool__originstWithIdle(o, null), null),
        remH2
      ),
      null
    );
    return acr_http_pool__beginCloseOrigins(mapPut(origins, k, o1), tail(ks));
  }
}

/** True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins. */
// local
/** @param {ReadonlyMap<string, AcrHttpPool__OriginSt>} origins @param {readonly string[]} ks @returns {boolean} */
function acr_http_pool__originsDrainedP(origins, ks) {
  if ((ks === null)) {
    return true;
  } else {
    const o = (origins.get(head(ks)) ?? null);
    if (((acr_http_pool__originstActive(o) > 0n) ||
      (acr_http_pool__originstH2Connecting(o) > 0n) ||
      (!(acr_http_pool__originstH2Slots(o) === null)))) {
      return null;
    } else {
      return acr_http_pool__originsDrainedP(origins, tail(ks));
    }
  }
}

/** Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {AcrHttpPool__PoolLease} lease @caps !actors @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__trackLease(st, holder, tok, lease) {
  const ls = acr_http_pool__poolstLeases(st);
  const hm = al_map_get_or(ls, holder, null);
  const mon = acr_http_pool__poolstMonitored(st);
  const st0 = (
    mon.has(holder)
      ? st
      : (() => {
        monitor(holder);
        return acr_http_pool__poolstWithMonitored(st, mapPut(mon, holder, true));
      })()
  );
  return acr_http_pool__poolstWithLeases(
    st0,
    mapPut(ls, holder, mapPut(((hm === null) ? new Map() : hm), tok, lease))
  );
}

/** Look up the lease before accepting a socket from a fresh connector or releasing a handle. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @returns {(AcrHttpPool__PoolLease | null)} */
function acr_http_pool__holderLease(st, holder, tok) {
  const hm = al_map_get_or(acr_http_pool__poolstLeases(st), holder, null);
  if ((hm === null)) {
    return null;
  } else {
    return al_map_get_or(hm, tok, null);
  }
}

/** Remove a holder's lease for tok; returns (cons updated-st found-bool). */
// local
/** @param {AcrHttpPool__PoolSt} st @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @returns {[AcrHttpPool__PoolSt, boolean]} */
function acr_http_pool__untrackLease(st, holder, tok) {
  const ls = acr_http_pool__poolstLeases(st);
  const hm = al_map_get_or(ls, holder, null);
  if (((hm === null) || (!hm.has(tok)))) {
    return cons(st, null);
  } else {
    const hm1 = mapDel(hm, tok);
    const ls1 = ((al_len(hm1) === 0n) ? mapDel(ls, holder) : mapPut(ls, holder, hm1));
    return cons(acr_http_pool__poolstWithLeases(st, ls1), true);
  }
}

/** Aggregate idle/active/ticket counts across origins for http-pool-stats. */
// local
/** @param {ReadonlyMap<string, AcrHttpPool__OriginSt>} origins @param {readonly string[]} ks @param {bigint} idleC @param {bigint} actC @param {bigint} tktC @returns {[bigint, bigint, bigint]} */
function acr_http_pool__sumOriginCounts(origins, ks, idleC, actC, tktC) {
  if ((ks === null)) {
    return [idleC, actC, tktC];
  } else {
    const o = (origins.get(head(ks)) ?? null);
    const ic = al_wrap((idleC + al_len(acr_http_pool__originstIdle(o))));
    const ac = al_wrap((actC + al_wrap((acr_http_pool__originstActive(o) + al_len(acr_http_pool__originstH2Slots(o))))));
    const tc = ((al_len(acr_http_pool__originstTicket(o)) > 0n) ? al_wrap((tktC + 1n)) : tktC);
    return acr_http_pool__sumOriginCounts(origins, tail(ks), ic, ac, tc);
  }
}

/** Build an HttpPoolStats snapshot from current coordinator state. */
// local
/** @param {AcrHttpPool__PoolSt} st @returns {AcrHttpPool__HttpPoolStats} */
function acr_http_pool__buildStats(st) {
  const c = acr_http_pool__sumOriginCounts(acr_http_pool__poolstOrigins(st), mapKeys(acr_http_pool__poolstOrigins(st)), 0n, 0n, 0n);
  return acr_http_pool__makeHttppoolstats(
    acr_http_pool__poolstRequests(st),
    acr_http_pool__poolstConnects(st),
    acr_http_pool__poolstReuses(st),
    acr_http_pool__poolstStaleRetries(st),
    acr_http_pool__poolstIdleEvictions(st),
    acr_http_pool__poolstPskResumptions(st),
    al_at(c, 2n),
    acr_http_pool__poolstH2ConnsOpened(st),
    acr_http_pool__poolstH2StreamsMuxed(st),
    al_at(c, 0n),
    al_at(c, 1n)
  );
}

/** Count non-draining H2 slots for an origin. */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} slots @param {bigint} acc @returns {bigint} */
function acr_http_pool__h2LiveSlotCount(slots, acc) {
  if ((slots === null)) {
    return acc;
  } else {
    return acr_http_pool__h2LiveSlotCount(tail(slots), (al_truthy(acr_http_pool__h2slotDraining(head(slots))) ? acc : al_wrap((acc + 1n))));
  }
}

/** Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots). */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} slots @param {bigint} maxS @param {bigint} now @param {readonly AcrHttpPool__H2Slot[]} acc @returns {[(AcrHttpPool__H2Slot | null), readonly AcrHttpPool__H2Slot[]]} */
function acr_http_pool__h2AcquireSlot(slots, maxS, now, acc) {
  if ((slots === null)) {
    return cons(null, reverse(acc));
  } else {
    const s = head(slots);
    if (((!al_truthy(acr_http_pool__h2slotDraining(s))) && (acr_http_pool__h2slotInFlight(s) < maxS))) {
      const s1 = acr_http_pool__h2slotWithLastUsedNs(
        acr_http_pool__h2slotWithInFlight(s, al_wrap((acr_http_pool__h2slotInFlight(s) + 1n))),
        now
      );
      return cons(s1, append(reverse(acc), cons(s1, tail(slots))));
    } else {
      return acr_http_pool__h2AcquireSlot(tail(slots), maxS, now, cons(s, acc));
    }
  }
}

/** Transfer a checked-out connection without dropping the coordinator's closeable reference. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {(AcrHttpPool__IdleConn | null)} c @param {string} ticket @caps (!actors !try) @returns {[AcrHttpPool__PoolSt, boolean]} */
function acr_http_pool__grantH1(st, origin, holder, tok, c, ticket) {
  const next = acr_http_pool__trackLease(st, holder, tok, AcrHttpPool__LeaseH1(origin, ((c === null) ? null : acr_http_pool__idleHandle(c))));
  const ok = (
    al_truthy(acr_http_pool____acr_rt_pid_alive(holder))
      ? (() => {
        const __xar_m = c;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTcp")) {
          const fd = __xar_m.fd;
          return acr_http_pool__safeSend(holder, AcrHttpPool__CheckoutTcp(tok, fd));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__IdleTls")) {
          const tc = __xar_m.conn;
          return acr_http_pool__safeSend(holder, AcrHttpPool__CheckoutTls(tok, tc, ticket));
        }
        return acr_http_pool__safeSend(holder, AcrHttpPool__CheckoutFresh(tok, ticket));
      })()
      : null
  );
  return cons(next, ok);
}

/** Abandon an undelivered grant; close the handle before freeing the slot. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {(bigint | null)} handle @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__abandonH1(st, origin, holder, tok, handle) {
  if ((handle === null)) {
    null;
  } else {
    net.acrTcpClose(handle);
  }
  return acr_http_pool__releaseH1Core(head(acr_http_pool__untrackLease(st, holder, tok)), origin, null);
}

/** Handle an HTTP/1.1 or HTTPS checkout request for origin. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordCheckoutH1(st, origin, replyTo, tok, now) {
  if (al_truthy(acr_http_pool__poolstClosing(st))) {
    acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutDenied(tok, "pool closed"));
    return st;
  } else {
    const o0 = al_map_get_or(acr_http_pool__poolstOrigins(st), origin, acr_http_pool__emptyOrigin());
    const pr = acr_http_pool__pruneIdleList(acr_http_pool__originstIdle(o0), now, null, 0n);
    const o = acr_http_pool__originstWithIdle(o0, head(pr));
    const st0 = acr_http_pool__poolstWithIdleEvictions(
      acr_http_pool__poolstWithRequests(st, al_wrap((acr_http_pool__poolstRequests(st) + 1n))),
      al_wrap((acr_http_pool__poolstIdleEvictions(st) + tail(pr)))
    );
    const idle = acr_http_pool__originstIdle(o);
    const maxC = acr_http_pool__httppooloptsMaxConnsPerOrigin(acr_http_pool__poolstOpts(st0));
    if ((!(idle === null))) {
      const c = head(idle);
      const o1 = acr_http_pool__originstWithActive(
        acr_http_pool__originstWithIdle(o, tail(idle)),
        al_wrap((acr_http_pool__originstActive(o) + 1n))
      );
      const st1 = acr_http_pool__poolstWithReuses(
        acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1)),
        al_wrap((acr_http_pool__poolstReuses(st0) + 1n))
      );
      const g = acr_http_pool__grantH1(st1, origin, replyTo, tok, c, acr_http_pool__originstTicket(o));
      if (al_truthy(tail(g))) {
        return head(g);
      } else {
        return acr_http_pool__abandonH1(head(g), origin, replyTo, tok, acr_http_pool__idleHandle(c));
      }
    } else if ((acr_http_pool__originstActive(o) < maxC)) {
      const o1 = acr_http_pool__originstWithActive(o, al_wrap((acr_http_pool__originstActive(o) + 1n)));
      const st1 = acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1));
      const g = acr_http_pool__grantH1(st1, origin, replyTo, tok, null, acr_http_pool__originstTicket(o));
      if (al_truthy(tail(g))) {
        return head(g);
      } else {
        return acr_http_pool__abandonH1(head(g), origin, replyTo, tok, null);
      }
    } else if (al_truthy(acr_http_pool____acr_rt_pid_alive(replyTo))) {
      const o1 = acr_http_pool__originstWithWaiters(
        o,
        append(acr_http_pool__originstWaiters(o), [cons(replyTo, tok)])
      );
      return acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1));
    } else {
      return st0;
    }
  }
}

/** Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @param {bigint} now @caps (!actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordCheckoutH2(st, origin, replyTo, tok, now) {
  if (al_truthy(acr_http_pool__poolstClosing(st))) {
    acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutDenied(tok, "pool closed"));
    return st;
  } else {
    const o = al_map_get_or(acr_http_pool__poolstOrigins(st), origin, acr_http_pool__emptyOrigin());
    const st0 = acr_http_pool__poolstWithRequests(st, al_wrap((acr_http_pool__poolstRequests(st) + 1n)));
    const maxC = acr_http_pool__httppooloptsMaxConnsPerOrigin(acr_http_pool__poolstOpts(st0));
    const maxS = acr_http_pool__httppooloptsMaxConcurrentStreams(acr_http_pool__poolstOpts(st0));
    const liveCnt = acr_http_pool__h2LiveSlotCount(acr_http_pool__originstH2Slots(o), 0n);
    const acq = acr_http_pool__h2AcquireSlot(acr_http_pool__originstH2Slots(o), maxS, now, null);
    const slot = head(acq);
    if ((!al_truthy(acr_http_pool____acr_rt_pid_alive(replyTo)))) {
      return st0;
    } else if ((!(slot === null))) {
      if (al_truthy(acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutH2Use(
        tok,
        acr_http_pool__h2slotId(slot),
        acr_http_pool__h2slotClient(slot),
        true
      )))) {
        return acr_http_pool__trackLease(acr_http_pool__poolstWithH2StreamsMuxed(
          acr_http_pool__poolstWithReuses(
            acr_http_pool__poolstWithOrigins(
              st0,
              mapPut(acr_http_pool__poolstOrigins(st0), origin, acr_http_pool__originstWithH2Slots(o, tail(acq)))
            ),
            al_wrap((acr_http_pool__poolstReuses(st0) + 1n))
          ),
          al_wrap((acr_http_pool__poolstH2StreamsMuxed(st0) + 1n))
        ), replyTo, tok, AcrHttpPool__LeaseH2Stream(origin, acr_http_pool__h2slotId(slot)));
      } else {
        return st0;
      }
    } else if (((liveCnt === 0n) && (acr_http_pool__originstH2Connecting(o) > 0n))) {
      const o1 = acr_http_pool__originstWithH2Waiters(
        o,
        append(acr_http_pool__originstH2Waiters(o), [cons(replyTo, tok)])
      );
      return acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1));
    } else if ((al_wrap((liveCnt + acr_http_pool__originstH2Connecting(o))) < maxC)) {
      if (al_truthy(acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutH2Connect(tok, acr_http_pool__originstTicket(o))))) {
        const o1 = acr_http_pool__originstWithH2Connecting(o, al_wrap((acr_http_pool__originstH2Connecting(o) + 1n)));
        return acr_http_pool__trackLease(acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1)), replyTo, tok, AcrHttpPool__LeaseH2Conn(origin));
      } else {
        return st0;
      }
    } else {
      const o1 = acr_http_pool__originstWithH2Waiters(
        o,
        append(acr_http_pool__originstH2Waiters(o), [cons(replyTo, tok)])
      );
      return acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1));
    }
  }
}

/** Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {AcrHttpPool__OriginSt} o @param {bigint} now @caps (!actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__h2WakeWaiters(st, origin, o, now) {
  const ws = acr_http_pool__originstH2Waiters(o);
  if (((ws === null) || al_truthy(acr_http_pool__poolstClosing(st)))) {
    return acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o));
  } else {
    const w = head(ws);
    const maxS = acr_http_pool__httppooloptsMaxConcurrentStreams(acr_http_pool__poolstOpts(st));
    const maxC = acr_http_pool__httppooloptsMaxConnsPerOrigin(acr_http_pool__poolstOpts(st));
    const liveCnt = acr_http_pool__h2LiveSlotCount(acr_http_pool__originstH2Slots(o), 0n);
    const acq = acr_http_pool__h2AcquireSlot(acr_http_pool__originstH2Slots(o), maxS, now, null);
    const slot = head(acq);
    if ((!al_truthy(acr_http_pool____acr_rt_pid_alive(head(w))))) {
      return acr_http_pool__h2WakeWaiters(st, origin, acr_http_pool__originstWithH2Waiters(o, tail(ws)), now);
    } else if ((!(slot === null))) {
      if (al_truthy(acr_http_pool__safeSend(head(w), AcrHttpPool__CheckoutH2Use(
        tail(w),
        acr_http_pool__h2slotId(slot),
        acr_http_pool__h2slotClient(slot),
        true
      )))) {
        const o1 = acr_http_pool__originstWithH2Waiters(acr_http_pool__originstWithH2Slots(o, tail(acq)), tail(ws));
        const st1 = acr_http_pool__trackLease(acr_http_pool__poolstWithH2StreamsMuxed(
          acr_http_pool__poolstWithReuses(st, al_wrap((acr_http_pool__poolstReuses(st) + 1n))),
          al_wrap((acr_http_pool__poolstH2StreamsMuxed(st) + 1n))
        ), head(w), tail(w), AcrHttpPool__LeaseH2Stream(origin, acr_http_pool__h2slotId(slot)));
        return acr_http_pool__h2WakeWaiters(st1, origin, o1, now);
      } else {
        return acr_http_pool__h2WakeWaiters(st, origin, acr_http_pool__originstWithH2Waiters(o, tail(ws)), now);
      }
    } else if (((acr_http_pool__originstH2Connecting(o) === 0n) && (liveCnt < maxC))) {
      if (al_truthy(acr_http_pool__safeSend(head(w), AcrHttpPool__CheckoutH2Connect(tail(w), acr_http_pool__originstTicket(o))))) {
        const o1 = acr_http_pool__originstWithH2Connecting(acr_http_pool__originstWithH2Waiters(o, tail(ws)), 1n);
        return acr_http_pool__trackLease(acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o1)), head(w), tail(w), AcrHttpPool__LeaseH2Conn(origin));
      } else {
        return acr_http_pool__h2WakeWaiters(st, origin, acr_http_pool__originstWithH2Waiters(o, tail(ws)), now);
      }
    } else {
      return acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o));
    }
  }
}

/** Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing). */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {(AcrHttpPool__IdleConn | null)} conn @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__releaseH1Core(st, origin, conn) {
  const o1 = al_map_get_or(acr_http_pool__poolstOrigins(st), origin, acr_http_pool__emptyOrigin());
  const ws = acr_http_pool__originstWaiters(o1);
  if (al_truthy(acr_http_pool__poolstClosing(st))) {
    if ((!(conn === null))) {
      acr_http_pool__closeIdleConn(conn);
    }
    const act = (
      (acr_http_pool__originstActive(o1) > 0n)
        ? al_wrap((acr_http_pool__originstActive(o1) - 1n))
        : 0n
    );
    const o2 = acr_http_pool__originstWithActive(o1, act);
    return acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o2));
  } else if ((!(ws === null))) {
    const w = head(ws);
    const o2 = acr_http_pool__originstWithWaiters(o1, tail(ws));
    const st1 = acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o2));
    const st2 = (
      (conn === null)
        ? st1
        : acr_http_pool__poolstWithReuses(st1, al_wrap((acr_http_pool__poolstReuses(st1) + 1n)))
    );
    const g = acr_http_pool__grantH1(st2, origin, head(w), tail(w), conn, acr_http_pool__originstTicket(o2));
    if (al_truthy(tail(g))) {
      return head(g);
    } else {
      if ((conn === null)) {
        null;
      } else {
        net.acrTcpClose(acr_http_pool__idleHandle(conn));
      }
      return acr_http_pool__releaseH1Core(head(acr_http_pool__untrackLease(head(g), head(w), tail(w))), origin, null);
    }
  } else {
    const act = (
      (acr_http_pool__originstActive(o1) > 0n)
        ? al_wrap((acr_http_pool__originstActive(o1) - 1n))
        : 0n
    );
    const idle1 = (
      (conn === null)
        ? acr_http_pool__originstIdle(o1)
        : cons(conn, acr_http_pool__originstIdle(o1))
    );
    const o2 = acr_http_pool__originstWithActive(acr_http_pool__originstWithIdle(o1, idle1), act);
    return acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o2));
  }
}

/** Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {(AcrHttpPool__IdleConn | null)} conn @param {boolean} connected @param {boolean} resumed @param {boolean} staleRetry @param {string} ticket @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordReleaseH1(st, origin, conn, connected, resumed, staleRetry, ticket, holder, tok) {
  const lease = acr_http_pool__holderLease(st, holder, tok);
  const st0 = head(acr_http_pool__untrackLease(st, holder, tok));
  if ((lease === null)) {
    if ((!(conn === null))) {
      acr_http_pool__closeIdleConn(conn);
    }
    return st0;
  } else {
    const o0 = al_map_get_or(acr_http_pool__poolstOrigins(st0), origin, acr_http_pool__emptyOrigin());
    const o1 = ((al_len(ticket) > 0n) ? acr_http_pool__originstWithTicket(o0, ticket) : o0);
    const st1 = acr_http_pool__poolstWithPskResumptions(
      acr_http_pool__poolstWithStaleRetries(
        acr_http_pool__poolstWithConnects(
          acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1)),
          (
            al_truthy(connected)
              ? al_wrap((acr_http_pool__poolstConnects(st0) + 1n))
              : acr_http_pool__poolstConnects(st0)
          )
        ),
        (
          al_truthy(staleRetry)
            ? al_wrap((acr_http_pool__poolstStaleRetries(st0) + 1n))
            : acr_http_pool__poolstStaleRetries(st0)
        )
      ),
      (
        al_truthy(resumed)
          ? al_wrap((acr_http_pool__poolstPskResumptions(st0) + 1n))
          : acr_http_pool__poolstPskResumptions(st0)
      )
    );
    {
      const __xar_m = lease;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__LeaseH1")) {
        const fd = __xar_m.handle;
        if (((conn === null) && (!(fd === null)))) {
          net.acrTcpClose(fd);
        }
      } else {
        null;
      }
    }
    return acr_http_pool__releaseH1Core(st1, origin, conn);
  }
}

/** Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {(hp.Dlsrc | null)} src @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordH1Opened(st, holder, tok, src) {
  const fd = ((src === null) ? null : acr_http_pool__srcHandle(src));
  const __xar_m = acr_http_pool__holderLease(st, holder, tok);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__LeaseH1")) {
    const origin = __xar_m.origin;
    const prev = __xar_m.handle;
    if ((prev === null)) {
      null;
    } else {
      net.acrTcpClose(prev);
    }
    const next = acr_http_pool__trackLease(st, holder, tok, AcrHttpPool__LeaseH1(origin, fd));
    if ((al_truthy(acr_http_pool____acr_rt_pid_alive(holder)) &&
      al_truthy(acr_http_pool__safeSend(holder, AcrHttpPool__H1Opened(tok, src))))) {
      return next;
    } else {
      return acr_http_pool__abandonH1(next, origin, holder, tok, fd);
    }
  }
  if ((fd === null)) {
    null;
  } else {
    net.acrTcpClose(fd);
  }
  return st;
}

/** Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {(h2.H2client | null)} client @param {boolean} resumed @param {string} ticket @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} connTok @param {bigint} regTok @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordH2Register(st, origin, client, resumed, ticket, replyTo, connTok, regTok, now) {
  const ur = acr_http_pool__untrackLease(st, replyTo, connTok);
  const st0 = head(ur);
  const hadLease = tail(ur);
  if (((!al_truthy(hadLease)) || al_truthy(acr_http_pool__poolstClosing(st0)))) {
    const o0 = al_map_get_or(acr_http_pool__poolstOrigins(st0), origin, acr_http_pool__emptyOrigin());
    const o1 = (
      al_truthy(hadLease)
        ? acr_http_pool__originstWithH2Connecting(
          o0,
          (
            (acr_http_pool__originstH2Connecting(o0) > 0n)
              ? al_wrap((acr_http_pool__originstH2Connecting(o0) - 1n))
              : 0n
          )
        )
        : o0
    );
    if ((!(client === null))) {
      acr_http_pool__closeH2Async(client);
    }
    acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutDenied(regTok, "pool closed"));
    if (al_truthy(hadLease)) {
      return acr_http_pool__poolstWithOrigins(st0, mapPut(acr_http_pool__poolstOrigins(st0), origin, o1));
    } else {
      return st0;
    }
  } else {
    const o0 = al_map_get_or(acr_http_pool__poolstOrigins(st0), origin, acr_http_pool__emptyOrigin());
    const o1 = acr_http_pool__originstWithH2Connecting(
      ((al_len(ticket) > 0n) ? acr_http_pool__originstWithTicket(o0, ticket) : o0),
      (
        (acr_http_pool__originstH2Connecting(o0) > 0n)
          ? al_wrap((acr_http_pool__originstH2Connecting(o0) - 1n))
          : 0n
      )
    );
    if ((client === null)) {
      acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutDenied(regTok, "h2 connect failed"));
      return acr_http_pool__h2WakeWaiters(st0, origin, o1, now);
    } else {
      const sid = acr_http_pool__poolstNextH2Id(st0);
      const delivered = (
        al_truthy(acr_http_pool____acr_rt_pid_alive(replyTo))
          ? acr_http_pool__safeSend(replyTo, AcrHttpPool__CheckoutH2Use(regTok, sid, client, null))
          : null
      );
      const slot = acr_http_pool__makeH2slot(sid, client, (al_truthy(delivered) ? 1n : 0n), now, null);
      const o2 = acr_http_pool__originstWithH2Slots(o1, cons(slot, acr_http_pool__originstH2Slots(o1)));
      const stBase = acr_http_pool__poolstWithH2ConnsOpened(
        acr_http_pool__poolstWithPskResumptions(
          acr_http_pool__poolstWithConnects(
            acr_http_pool__poolstWithNextH2Id(st0, al_wrap((sid + 1n))),
            al_wrap((acr_http_pool__poolstConnects(st0) + 1n))
          ),
          (
            al_truthy(resumed)
              ? al_wrap((acr_http_pool__poolstPskResumptions(st0) + 1n))
              : acr_http_pool__poolstPskResumptions(st0)
          )
        ),
        al_wrap((acr_http_pool__poolstH2ConnsOpened(st0) + 1n))
      );
      const st1 = (
        al_truthy(delivered)
          ? acr_http_pool__trackLease(acr_http_pool__poolstWithH2StreamsMuxed(
            stBase,
            al_wrap((acr_http_pool__poolstH2StreamsMuxed(stBase) + 1n))
          ), replyTo, regTok, AcrHttpPool__LeaseH2Stream(origin, sid))
          : stBase
      );
      return acr_http_pool__h2WakeWaiters(st1, origin, o2, now);
    }
  }
}

/**
 * Update, drain, or evict an H2Slot when one multiplexed stream finishes.
 * health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
 */
// local
/** @param {readonly AcrHttpPool__H2Slot[]} slots @param {bigint} slotId @param {string} health @param {boolean} closing @param {bigint} now @param {readonly AcrHttpPool__H2Slot[]} acc @returns {[(h2.H2client | null), readonly AcrHttpPool__H2Slot[]]} */
function acr_http_pool__h2ReleaseSlot(slots, slotId, health, closing, now, acc) {
  if ((slots === null)) {
    return cons(null, reverse(acc));
  } else {
    const s = head(slots);
    if ((!(acr_http_pool__h2slotId(s) === slotId))) {
      return acr_http_pool__h2ReleaseSlot(tail(slots), slotId, health, closing, now, cons(s, acc));
    } else if (al_eq(health, sym("dead"))) {
      return cons(acr_http_pool__h2slotClient(s), append(reverse(acc), tail(slots)));
    } else {
      const inf = (
        (acr_http_pool__h2slotInFlight(s) > 0n)
          ? al_wrap((acr_http_pool__h2slotInFlight(s) - 1n))
          : 0n
      );
      const dr = (
        al_truthy(closing)
          ? closing
          : (al_eq(health, sym("drain")) ? true : acr_http_pool__h2slotDraining(s))
      );
      if ((al_truthy(dr) && (inf === 0n))) {
        return cons(acr_http_pool__h2slotClient(s), append(reverse(acc), tail(slots)));
      } else {
        const s1 = acr_http_pool__h2slotWithDraining(
          acr_http_pool__h2slotWithLastUsedNs(acr_http_pool__h2slotWithInFlight(s, inf), now),
          dr
        );
        return cons(null, append(reverse(acc), cons(s1, tail(slots))));
      }
    }
  }
}

/** Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation). */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {bigint} slotId @param {string} health @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__releaseH2Core(st, origin, slotId, health, now) {
  const o = al_map_get_or(acr_http_pool__poolstOrigins(st), origin, acr_http_pool__emptyOrigin());
  const res_2 = acr_http_pool__h2ReleaseSlot(acr_http_pool__originstH2Slots(o), slotId, health, acr_http_pool__poolstClosing(st), now, null);
  const deadCli = head(res_2);
  const o1 = acr_http_pool__originstWithH2Slots(o, tail(res_2));
  if ((!(deadCli === null))) {
    acr_http_pool__closeH2Async(deadCli);
  }
  return acr_http_pool__h2WakeWaiters(st, origin, o1, now);
}

/** Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {bigint} slotId @param {string} health @param {boolean} staleRetry @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordH2Done(st, origin, slotId, health, staleRetry, holder, tok, now) {
  const ur = acr_http_pool__untrackLease(st, holder, tok);
  const st0 = head(ur);
  if ((!al_truthy(tail(ur)))) {
    return st0;
  } else {
    const st1 = (
      al_truthy(staleRetry)
        ? acr_http_pool__poolstWithStaleRetries(st0, al_wrap((acr_http_pool__poolstStaleRetries(st0) + 1n)))
        : st0
    );
    return acr_http_pool__releaseH2Core(st1, origin, slotId, health, now);
  }
}

/** Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {boolean} h2P @param {Pid<AcrHttpPool__PoolReply>} who @param {bigint} tok @caps (!actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordCancelWait(st, origin, h2P, who, tok) {
  const st1 = (
    (!acr_http_pool__poolstOrigins(st).has(origin))
      ? st
      : (() => {
        const o = (acr_http_pool__poolstOrigins(st).get(origin) ?? null);
        const o1 = (
          al_truthy(h2P)
            ? acr_http_pool__originstWithH2Waiters(
              o,
              acr_http_pool__dropWaiter(acr_http_pool__originstH2Waiters(o), who, tok, null)
            )
            : acr_http_pool__originstWithWaiters(
              o,
              acr_http_pool__dropWaiter(acr_http_pool__originstWaiters(o), who, tok, null)
            )
        );
        return acr_http_pool__poolstWithOrigins(st, mapPut(acr_http_pool__poolstOrigins(st), origin, o1));
      })()
  );
  acr_http_pool__safeSend(who, AcrHttpPool__PoolCancelAck(tok));
  return st1;
}

/** Remove exited actor who from all origin waiter queues. */
// local
/** @param {ReadonlyMap<string, AcrHttpPool__OriginSt>} origins @param {readonly string[]} ks @param {Pid<AcrHttpPool__PoolReply>} who @returns {ReadonlyMap<string, AcrHttpPool__OriginSt>} */
function acr_http_pool__purgeWaitersAll(origins, ks, who) {
  if ((ks === null)) {
    return origins;
  } else {
    const k = head(ks);
    const o = (origins.get(k) ?? null);
    const o1 = acr_http_pool__originstWithH2Waiters(
      acr_http_pool__originstWithWaiters(
        o,
        acr_http_pool__dropWaitersOf(acr_http_pool__originstWaiters(o), who, null)
      ),
      acr_http_pool__dropWaitersOf(acr_http_pool__originstH2Waiters(o), who, null)
    );
    return acr_http_pool__purgeWaitersAll(mapPut(origins, k, o1), tail(ks), who);
  }
}

/** Reclaim every active lease held by a crashed/killed caller actor. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {ReadonlyMap<bigint, AcrHttpPool__PoolLease>} hm @param {readonly bigint[]} ks @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__reclaimLeasesLoop(st, hm, ks, now) {
  if ((ks === null)) {
    return st;
  } else {
    const st1 = (() => {
      const __xar_m = (hm.get(head(ks)) ?? null);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__LeaseH1")) {
        const origin = __xar_m.origin;
        const fd = __xar_m.handle;
        if ((fd === null)) {
          null;
        } else {
          net.acrTcpClose(fd);
        }
        return acr_http_pool__releaseH1Core(st, origin, null);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__LeaseH2Conn")) {
        const origin = __xar_m.origin;
        const o0 = al_map_get_or(acr_http_pool__poolstOrigins(st), origin, acr_http_pool__emptyOrigin());
        const o1 = acr_http_pool__originstWithH2Connecting(
          o0,
          (
            (acr_http_pool__originstH2Connecting(o0) > 0n)
              ? al_wrap((acr_http_pool__originstH2Connecting(o0) - 1n))
              : 0n
          )
        );
        return acr_http_pool__h2WakeWaiters(st, origin, o1, now);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__LeaseH2Stream")) {
        const origin = __xar_m.origin;
        const sid = __xar_m.slotId;
        return acr_http_pool__releaseH2Core(st, origin, sid, sym("ok"), now);
      }
      return null;
    })();
    return acr_http_pool__reclaimLeasesLoop(st1, hm, tail(ks), now);
  }
}

/** Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {Pid<AcrHttpPool__PoolReply>} who @param {bigint} now @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordHolderDown(st, who, now) {
  const ls = acr_http_pool__poolstLeases(st);
  const hm = al_map_get_or(ls, who, null);
  const mon = acr_http_pool__poolstMonitored(st);
  const mon1 = (mon.has(who) ? mapDel(mon, who) : mon);
  const origins1 = acr_http_pool__purgeWaitersAll(acr_http_pool__poolstOrigins(st), mapKeys(acr_http_pool__poolstOrigins(st)), who);
  const st0 = acr_http_pool__poolstWithMonitored(
    acr_http_pool__poolstWithOrigins(
      acr_http_pool__poolstWithLeases(st, ((hm === null) ? ls : mapDel(ls, who))),
      origins1
    ),
    mon1
  );
  if ((hm === null)) {
    return st0;
  } else {
    return acr_http_pool__reclaimLeasesLoop(st0, hm, mapKeys(hm), now);
  }
}

/** Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {Pid<AcrHttpPool__PoolReply>} replyTo @param {bigint} tok @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordBeginClose(st, replyTo, tok) {
  const origins1 = acr_http_pool__beginCloseOrigins(acr_http_pool__poolstOrigins(st), mapKeys(acr_http_pool__poolstOrigins(st)));
  const st1 = acr_http_pool__poolstWithCloseWaiters(
    acr_http_pool__poolstWithClosing(acr_http_pool__poolstWithOrigins(st, origins1), true),
    cons(cons(replyTo, tok), acr_http_pool__poolstCloseWaiters(st))
  );
  return st1;
}

/** Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work. */
// local
/** @param {AcrHttpPool__PoolSt} st @param {string} origin @param {boolean} h2P @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @caps (!io !actors !try) @returns {AcrHttpPool__PoolSt} */
function acr_http_pool__coordCheckout(st, origin, h2P, holder, tok) {
  const os = acr_http_pool__poolstOrigins(st);
  const full = (al_bool((!os.has(origin))) && al_bool((al_len(os) >= acr_http_pool__maxOrigins())));
  const s = (
    (al_truthy(full) && (!al_truthy(acr_http_pool__poolstClosing(st))))
      ? acr_http_pool__evictOrigin(st, mapKeys(os))
      : st
  );
  if (al_truthy(acr_http_pool__poolstClosing(s))) {
    acr_http_pool__safeSend(holder, AcrHttpPool__CheckoutDenied(tok, "pool closed"));
    return s;
  } else if ((al_truthy(full) && (al_len(acr_http_pool__poolstOrigins(s)) >= acr_http_pool__maxOrigins()))) {
    acr_http_pool__safeSend(holder, AcrHttpPool__CheckoutDenied(tok, "origin capacity"));
    return s;
  } else if (al_truthy(h2P)) {
    return acr_http_pool__coordCheckoutH2(s, origin, holder, tok, net.acrMonotonicNs());
  } else {
    return acr_http_pool__coordCheckoutH1(s, origin, holder, tok, net.acrMonotonicNs());
  }
}

/** Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close. */
// local
/** @param {AcrHttpPool__PoolSt} st @caps (!io !actors !try) @returns {string} */
function acr_http_pool__poolCoordLoop(st) {
  if ((al_truthy(acr_http_pool__poolstClosing(st)) &&
    al_truthy(acr_http_pool__originsDrainedP(acr_http_pool__poolstOrigins(st), mapKeys(acr_http_pool__poolstOrigins(st)))))) {
    acr_http_pool__ackCloseWaiters(acr_http_pool__poolstCloseWaiters(st), true);
    return sym("closed");
  } else {
    const now = net.acrMonotonicNs();
    const idleNs = al_wrap((acr_http_pool__httppooloptsMaxIdleMs(acr_http_pool__poolstOpts(st)) * 1000000n));
    const st0 = (
      al_truthy(acr_http_pool__poolstClosing(st))
        ? st
        : acr_http_pool__pruneAllOrigins(st, mapKeys(acr_http_pool__poolstOrigins(st)), now)
    );
    const nxt = (
      al_truthy(acr_http_pool__poolstClosing(st0))
        ? 0n
        : acr_http_pool__nextEvictNs(acr_http_pool__poolstOrigins(st0), mapKeys(acr_http_pool__poolstOrigins(st0)), idleNs, 0n)
    );
    const waitMs = (
      (nxt === 0n)
        ? 60000n
        : (() => {
          const diff = al_wrap((nxt - now));
          return acr_http_pool__clampPos(al_wrap((al_wrap(al_div(diff, 1000000n)) + 1n)), 1n, 1n, 60000n);
        })()
    );
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      return acr_http_pool__poolCoordLoop(st0);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolCheckout")) {
        const origin = __xar_m.origin;
        const h2P = __xar_m.h2P;
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordCheckout(st0, origin, h2P, replyTo, tok));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolH1Opened")) {
        const holder = __xar_m.holder;
        const tok = __xar_m.tok;
        const src = __xar_m.conn;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordH1Opened(st0, holder, tok, src));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolWaitCancel")) {
        const origin = __xar_m.origin;
        const h2P = __xar_m.h2P;
        const who = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordCancelWait(st0, origin, h2P, who, tok));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolReleaseH1")) {
        const origin = __xar_m.origin;
        const conn = __xar_m.conn;
        const connected = __xar_m.connected;
        const resumed = __xar_m.resumed;
        const staleRetry = __xar_m.staleRetry;
        const ticket = __xar_m.ticket;
        const holder = __xar_m.holder;
        const tok = __xar_m.tok;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordReleaseH1(st0, origin, conn, connected, resumed, staleRetry, ticket, holder, tok));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolH2Register")) {
        const origin = __xar_m.origin;
        const client = __xar_m.client;
        const resumed = __xar_m.resumed;
        const ticket = __xar_m.ticket;
        const replyTo = __xar_m.replyTo;
        const connTok = __xar_m.connTok;
        const regTok = __xar_m.regTok;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordH2Register(st0, origin, client, resumed, ticket, replyTo, connTok, regTok, net.acrMonotonicNs()));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolH2Done")) {
        const origin = __xar_m.origin;
        const slotId = __xar_m.slotId;
        const health = __xar_m.health;
        const staleRetry = __xar_m.staleRetry;
        const holder = __xar_m.holder;
        const tok = __xar_m.tok;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordH2Done(st0, origin, slotId, health, staleRetry, holder, tok, net.acrMonotonicNs()));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolStatsReq")) {
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        const st1 = (
          al_truthy(acr_http_pool__poolstClosing(st0))
            ? st0
            : acr_http_pool__pruneAllOrigins(st0, mapKeys(acr_http_pool__poolstOrigins(st0)), net.acrMonotonicNs())
        );
        acr_http_pool__safeSend(replyTo, AcrHttpPool__PoolStatsRes(tok, acr_http_pool__buildStats(st1)));
        return acr_http_pool__poolCoordLoop(st1);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolClose")) {
        const replyTo = __xar_m.replyTo;
        const tok = __xar_m.tok;
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordBeginClose(st0, replyTo, tok));
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        return acr_http_pool__poolCoordLoop(acr_http_pool__coordHolderDown(st0, p, net.acrMonotonicNs()));
      }
      return null;
    }
  }
}

/** Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ". */
// local
/** @param {readonly [string, string][]} hl @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function acr_http_pool__exHeadersToMap(hl, acc) {
  if ((hl === null)) {
    return acc;
  } else {
    const k = hp.httpAsciiLower(head(head(hl)));
    const v = tail(head(hl));
    return acr_http_pool__exHeadersToMap(tail(hl), mapPut(acc, k, (acc.has(k) ? ((acc.get(k) ?? null) + ", " + v) : v)));
  }
}

/** Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record. */
// local
/** @param {hc.Httprespex} rp @param {boolean} reused @param {boolean} resumed @returns {AcrHttpPool__HttpPoolResp} */
function acr_http_pool__respExToStruct(rp, reused, resumed) {
  return acr_http_pool__makeHttppoolresp(
    hc.httprespexStatus(rp),
    acr_http_pool__exHeadersToMap(hc.httprespexHeaderList(rp), new Map()),
    hc.httprespexBody(rp),
    reused,
    resumed,
    "http/1.1"
  );
}

/** Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "". */
// local
/** @param {string} ticket @caps !io @returns {string} */
function acr_http_pool__freshTicketOrEmpty(ticket) {
  if ((al_len(ticket) <= 36n)) {
    return "";
  } else {
    const now0 = asn1.x509NowSeconds();
    const body = al_sub(ticket, 32n, al_len(ticket));
    const d0 = ((now0 < 0n) ? null : psk.tlsPskDecodeClientTicket(body, now0));
    const d1 = (
      ((d0 === null) && (now0 >= 0n))
        ? psk.tlsPskDecodeClientTicket(body, al_wrap((now0 + 1n)))
        : d0
    );
    if (((!(d1 === null)) &&
      al_truthy(psk.tlsPskClientFreshP(d1, ((d0 === null) ? al_wrap((now0 + 1n)) : now0))))) {
      return ticket;
    } else {
      return "";
    }
  }
}

/** Overlay keys from src onto dst. */
// local
/** @param {ReadonlyMap<string, string>} dst @param {ReadonlyMap<string, string>} src @param {readonly string[]} ks @returns {ReadonlyMap<string, string>} */
function acr_http_pool__mergeSymMap(dst, src, ks) {
  if ((ks === null)) {
    return dst;
  } else {
    return acr_http_pool__mergeSymMap(mapPut(dst, head(ks), (src.get(head(ks)) ?? null)), src, tail(ks));
  }
}

/**
 * Merge caller TLS options with optional validated PSK ticket and ALPN override.
 * Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
 */
// local
/** @param {ReadonlyMap<string, string>} base @param {(ReadonlyMap<string, string> | null)} override @param {string} ticket @param {string} alpn @caps !io @returns {ReadonlyMap<string, string>} */
function acr_http_pool__buildTlsOpts(base, override, ticket, alpn) {
  const m0 = mapDel(((override === null) ? base : acr_http_pool__mergeSymMap(base, override, mapKeys(override))), sym("ephemeral-seed"));
  const m1 = ((al_len(alpn) > 0n) ? mapPut(m0, sym("alpn"), alpn) : m0);
  const tkt = acr_http_pool__freshTicketOrEmpty(ticket);
  if ((al_len(tkt) > 0n)) {
    return mapPut(m1, sym("session-ticket"), tkt);
  } else {
    return m1;
  }
}

/** Release an H1 connection back to coord, closing it locally if coord is unreachable. */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {(AcrHttpPool__IdleConn | null)} conn @param {boolean} connected @param {boolean} resumed @param {boolean} staleRetry @param {string} ticket @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !actors !try) @returns {boolean} */
function acr_http_pool__sendReleaseH1(coord, origin, conn, connected, resumed, staleRetry, ticket, me, tok) {
  if (al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolReleaseH1(origin, conn, connected, resumed, staleRetry, ticket, me, tok)))) {
    return true;
  } else {
    if ((!(conn === null))) {
      acr_http_pool__closeIdleConn(conn);
    }
    return null;
  }
}

/**
 * Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
 * Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
 */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {string} host @param {bigint} port @param {(ReadonlyMap<string, string> | null)} topts @param {bigint} dl @caps (!io !fs-ro !actors !try) @returns {boolean} */
function acr_http_pool__openH1Worker(coord, holder, tok, host, port, topts, dl) {
  const ms = acr_http_pool__msLeft(dl);
  const src = ((ms <= 0n) ? null : ((topts === null) ? (() => {
    const fd = net.acrTcpConnectOpt(host, port, ms);
    if ((fd === null)) {
      return null;
    } else {
      return hp.dlfd(fd);
    }
  })() : (() => {
    const c = hc.tlsConnectSafe(
      host,
      port,
      al_map_get_or(topts, sym("sni"), host),
      mapPut(topts, sym("timeout-ms"), al_str(ms))
    );
    if ((c === null)) {
      return null;
    } else {
      return hp.dltls(c);
    }
  })()));
  if ((al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolH1Opened(holder, tok, src))) &&
    al_truthy(acr_http_pool____acr_rt_pid_alive(coord)))) {
    return true;
  } else if ((src === null)) {
    return null;
  } else {
    return net.acrTcpClose(acr_http_pool__srcHandle(src));
  }
}

/** Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox. */
// local
/** @param {bigint} tok @caps !actors @returns {boolean} */
function acr_http_pool__drainH1Open(tok) {
  const __xar_msg = recvTimeout(2000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__H1Opened")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        return acr_http_pool__drainH1Open(tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolCancelAck")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        return true;
      }
    }
    return null;
  }
}

/** Wait for a registered fresh connection within the exchange deadline. */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {Pid<AcrHttpPool__PoolReply>} holder @param {bigint} tok @param {string} host @param {bigint} port @param {(ReadonlyMap<string, string> | null)} topts @param {bigint} dl @caps (!io !fs-ro !actors !try) @returns {(hp.Dlsrc | null)} */
function acr_http_pool__openH1(coord, origin, holder, tok, host, port, topts, dl) {
  if ((acr_http_pool__msLeft(dl) <= 0n)) {
    return null;
  } else {
    spawn(acr_http_pool__openH1Worker, [coord, holder, tok, host, port, topts, dl]);
    const left = acr_http_pool__msLeft(dl);
    const __xar_msg = recvTimeout(left); // recv-match
    if (__xar_msg === null) {
      acr_http_pool__sendReleaseH1(coord, origin, null, null, null, null, "", holder, tok);
      if ((al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolWaitCancel(origin, null, holder, tok))) &&
        al_truthy(acr_http_pool____acr_rt_pid_alive(coord)))) {
        acr_http_pool__drainH1Open(tok);
      }
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__H1Opened")) {
        const t0 = __xar_m.tok;
        const src = __xar_m.conn;
        if ((t0 === tok)) {
          return src;
        }
      }
      return null;
    }
  }
}

/**
 * Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
 * Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
 */
// local
/** @param {bigint} fd @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {boolean} reused @caps !io @returns {[(AcrHttpPool__HttpPoolResp | null), boolean, boolean]} */
function acr_http_pool__exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap, reused) {
  if ((acr_http_pool__msLeft(deadlineNs) <= 0n)) {
    return [null, null, null];
  } else {
    const wire = hc.formatHttpRequestWire(host, port, method, path, headers, body, true);
    const r = acr_http_pool__exchangeEx(hp.dlfd(fd), wire, method, deadlineNs, 65536n, cap);
    const rp = hc.httpreadexResp(r);
    const tg = hc.httpreadexTag(r);
    if ((!(rp === null))) {
      return [acr_http_pool__respExToStruct(rp, reused, null), hc.httprespexKeepAlive(rp), null];
    } else {
      return [
        null,
        null,
        (
          al_truthy(reused)
            ? (
              al_eq(tg, sym("closed")) ||
              (al_eq(tg, sym("reset0")) && al_bool((acr_http_pool__msLeft(deadlineNs) > 5n)))
            )
            : null
        )
      ];
    }
  }
}

/**
 * Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
 * Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
 */
// local
/** @param {tls.Tlsconnection} conn @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {boolean} reused @param {boolean} resumed @caps !io @returns {[(AcrHttpPool__HttpPoolResp | null), boolean, tls.Tlsconnection, string, boolean]} */
function acr_http_pool__exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap, reused, resumed) {
  if ((acr_http_pool__msLeft(deadlineNs) <= 0n)) {
    return [null, null, conn, "", null];
  } else {
    const wire = hc.formatHttpRequestWire(host, port, method, path, headers, body, true);
    const r = acr_http_pool__exchangeEx(hp.dltls(conn), wire, method, deadlineNs, 65536n, cap);
    const rp = hc.httpreadexResp(r);
    const tg = hc.httpreadexTag(r);
    const c3 = (() => {
      const __xar_m = hc.httpreadexSrc(r);
      if (false) {
        return c;
      }
      return conn;
    })();
    const tkt = tls.acrTlsTakeTicket(c3);
    if ((!(rp === null))) {
      return [acr_http_pool__respExToStruct(rp, reused, resumed), hc.httprespexKeepAlive(rp), c3, tkt, null];
    } else {
      return [
        null,
        null,
        c3,
        tkt,
        (
          al_truthy(reused)
            ? (
              al_eq(tg, sym("closed")) ||
              (al_eq(tg, sym("reset0")) && al_bool((acr_http_pool__msLeft(deadlineNs) > 5n)))
            )
            : null
        )
      ];
    }
  }
}

/** Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool. */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {bigint} idleNs @param {boolean} staleRetry @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__runFreshHttp(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, staleRetry, me, tok) {
  const __xar_m = acr_http_pool__openH1(coord, origin, me, tok, host, port, null, deadlineNs);
  if (false) {
    const ex = acr_http_pool__exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap, null);
    const resp = al_at(ex, 0n);
    const ka = al_at(ex, 1n);
    const ret = (
      ((!(resp === null)) && al_truthy(ka))
        ? AcrHttpPool__IdleTcp(fd, al_wrap((net.acrMonotonicNs() + idleNs)))
        : null
    );
    if ((ret === null)) {
      net.acrTcpClose(fd);
    }
    acr_http_pool__sendReleaseH1(coord, origin, ret, true, null, staleRetry, "", me, tok);
    return resp;
  }
  acr_http_pool__sendReleaseH1(coord, origin, null, null, null, staleRetry, "", me, tok);
  return null;
}

/** Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release. */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {bigint} idleNs @param {ReadonlyMap<string, string>} topts @param {string} ticket @param {boolean} staleRetry @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__runFreshHttps(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, topts, ticket, staleRetry, me, tok) {
  const __xar_m = acr_http_pool__openH1(coord, origin, me, tok, host, port, acr_http_pool__buildTlsOpts(topts, null, ticket, "http/1.1"), deadlineNs);
  if (false) {
    const resumed = tls.acrTlsResumed(conn);
    const ex = acr_http_pool__exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap, null, resumed);
    const resp = al_at(ex, 0n);
    const ka = al_at(ex, 1n);
    const c3 = al_at(ex, 2n);
    const tkt = al_at(ex, 3n);
    const ret = (
      ((!(resp === null)) && al_truthy(ka))
        ? AcrHttpPool__IdleTls(c3, al_wrap((net.acrMonotonicNs() + idleNs)))
        : null
    );
    if ((ret === null)) {
      xaTry(
        (() => {
          return tls.acrTlsClose(c3);
        })
      );
    }
    acr_http_pool__sendReleaseH1(coord, origin, ret, true, resumed, staleRetry, tkt, me, tok);
    return resp;
  }
  acr_http_pool__sendReleaseH1(coord, origin, null, null, null, staleRetry, "", me, tok);
  return null;
}

/** Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly. */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {bigint} idleNs @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !actors !try) @returns {boolean} */
function acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok) {
  const __xar_msg = recvTimeout(2000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolCancelAck")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        return true;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTcp")) {
      const t0 = __xar_m.tok;
      const fd = __xar_m.fd;
      if ((t0 === tok)) {
        acr_http_pool__sendReleaseH1(coord, origin, AcrHttpPool__IdleTcp(fd, al_wrap((net.acrMonotonicNs() + idleNs))), null, null, null, "", me, tok);
        return acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTls")) {
      const t0 = __xar_m.tok;
      const c = __xar_m.conn;
      const tkt = __xar_m.ticket;
      if ((t0 === tok)) {
        acr_http_pool__sendReleaseH1(coord, origin, AcrHttpPool__IdleTls(c, al_wrap((net.acrMonotonicNs() + idleNs))), null, null, null, tkt, me, tok);
        return acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutFresh")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        acr_http_pool__sendReleaseH1(coord, origin, null, null, null, null, "", me, tok);
        return acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutDenied")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        return acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok);
      }
    }
    return null;
  }
}

/** Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset. */
// local
/** @param {AcrHttpPool__HttpPool} pool @param {string} origin @param {boolean} httpsP @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {ReadonlyMap<string, string>} topts @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__execH1(pool, origin, httpsP, host, port, method, path, headers, body, deadlineNs, cap, topts) {
  const coord = acr_http_pool__httppoolCoord(pool);
  const idleNs = al_wrap((acr_http_pool__httppooloptsMaxIdleMs(acr_http_pool__httppoolOpts(pool)) * 1000000n));
  const tok = acr_http_pool__nextTok(pool);
  const wMs = acr_http_pool__msLeft(deadlineNs);
  const me = self();
  if (((tok < 0n) ||
    (wMs <= 0n) ||
    (!(al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolCheckout(origin, null, me, tok))))))) {
    return null;
  } else {
    const co = (() => {
      const __xar_msg = recvTimeout(wMs); // recv-match
      if (__xar_msg === null) {
        acr_http_pool__safeSend(coord, AcrHttpPool__PoolWaitCancel(origin, null, me, tok));
        acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok);
        return AcrHttpPool__CheckoutDenied(tok, "checkout timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTcp")) {
          const t0 = __xar_m.tok;
          const fd = __xar_m.fd;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutTcp(t0, fd);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTls")) {
          const t0 = __xar_m.tok;
          const c = __xar_m.conn;
          const tkt = __xar_m.ticket;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutTls(t0, c, tkt);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutFresh")) {
          const t0 = __xar_m.tok;
          const tkt = __xar_m.ticket;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutFresh(t0, tkt);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutDenied")) {
          const t0 = __xar_m.tok;
          const r = __xar_m.reason;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutDenied(t0, r);
          }
        }
        return null;
      }
    })();
    const __xar_m = co;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutFresh")) {
      const tkt = __xar_m.ticket;
      if (al_truthy(httpsP)) {
        return acr_http_pool__runFreshHttps(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, topts, tkt, null, me, tok);
      } else {
        return acr_http_pool__runFreshHttp(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, null, me, tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTcp")) {
      const fd = __xar_m.fd;
      const ex = acr_http_pool__exchangeHttp(fd, host, port, method, path, headers, body, deadlineNs, cap, true);
      const resp = al_at(ex, 0n);
      const ka = al_at(ex, 1n);
      const stale = al_at(ex, 2n);
      if ((!(resp === null))) {
        const ret = (al_truthy(ka) ? AcrHttpPool__IdleTcp(fd, al_wrap((net.acrMonotonicNs() + idleNs))) : null);
        if ((ret === null)) {
          net.acrTcpClose(fd);
        }
        acr_http_pool__sendReleaseH1(coord, origin, ret, null, null, null, "", me, tok);
        return resp;
      } else if ((al_truthy(stale) &&
        al_truthy(acr_http_pool__idempotentMethodP(method)) &&
        (acr_http_pool__msLeft(deadlineNs) > 0n))) {
        net.acrTcpClose(fd);
        return acr_http_pool__runFreshHttp(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, true, me, tok);
      } else {
        net.acrTcpClose(fd);
        acr_http_pool__sendReleaseH1(coord, origin, null, null, null, null, "", me, tok);
        return null;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTls")) {
      const conn = __xar_m.conn;
      const cachedTkt = __xar_m.ticket;
      const ex = acr_http_pool__exchangeHttps(conn, host, port, method, path, headers, body, deadlineNs, cap, true, null);
      const resp = al_at(ex, 0n);
      const ka = al_at(ex, 1n);
      const c3 = al_at(ex, 2n);
      const tkt = al_at(ex, 3n);
      const stale = al_at(ex, 4n);
      const bestTkt = ((al_len(tkt) > 0n) ? tkt : cachedTkt);
      if ((!(resp === null))) {
        const ret = (al_truthy(ka) ? AcrHttpPool__IdleTls(c3, al_wrap((net.acrMonotonicNs() + idleNs))) : null);
        if ((ret === null)) {
          xaTry(
            (() => {
              return tls.acrTlsClose(c3);
            })
          );
        }
        acr_http_pool__sendReleaseH1(coord, origin, ret, null, null, null, bestTkt, me, tok);
        return resp;
      } else if ((al_truthy(stale) &&
        al_truthy(acr_http_pool__idempotentMethodP(method)) &&
        (acr_http_pool__msLeft(deadlineNs) > 0n))) {
        xaTry(
          (() => {
            return tls.acrTlsClose(c3);
          })
        );
        return acr_http_pool__runFreshHttps(coord, origin, host, port, method, path, headers, body, deadlineNs, cap, idleNs, topts, bestTkt, true, me, tok);
      } else {
        xaTry(
          (() => {
            return tls.acrTlsClose(c3);
          })
        );
        acr_http_pool__sendReleaseH1(coord, origin, null, null, null, null, bestTkt, me, tok);
        return null;
      }
    }
    return null;
  }
}

/**
 * Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
 * RFC 9113 :authority (else host:port for h2c, sni:port for h2).
 */
// local
/** @param {boolean} tlsP @param {string} host @param {string} auth @param {bigint} port @param {ReadonlyMap<string, string>} topts @param {string} ticket @param {bigint} deadlineNs @param {bigint} cap @caps (!io !fs-ro !actors !try) @returns {[(h2.H2client | null), boolean, string]} */
function acr_http_pool__connectH2One(tlsP, host, auth, port, topts, ticket, deadlineNs, cap) {
  const cMs = acr_http_pool__msLeft(deadlineNs);
  if ((cMs <= 0n)) {
    return [null, null, ""];
  } else if ((!al_truthy(tlsP))) {
    const fd = net.acrTcpConnectOpt(host, port, cMs);
    if ((fd === null)) {
      return [null, null, ""];
    } else {
      return [
        h2.acrH2ConnectTransportOpts(
          h2.acrH2TcpTransport(fd),
          ((al_len(auth) > 0n) ? auth : (host + ":" + al_str(port))),
          "http",
          cap
        ),
        null,
        ""
      ];
    }
  } else {
    const sni = al_map_get_or(topts, sym("sni"), host);
    const copts0 = acr_http_pool__buildTlsOpts(topts, null, ticket, "h2");
    const copts = mapPut(copts0, sym("timeout-ms"), al_str(cMs));
    const conn = hc.tlsConnectSafe(host, port, sni, copts);
    if ((conn === null)) {
      return [null, null, ""];
    } else if ((!(al_equal(tls.acrTlsAlpn(conn), "h2")))) {
      xaTry(
        (() => {
          return tls.acrTlsClose(conn);
        })
      );
      return [null, null, ""];
    } else {
      const resumed = tls.acrTlsResumed(conn);
      const tkt = tls.acrTlsTakeTicket(conn);
      const sp = gt.tlsSplit(conn);
      if ((sp === null)) {
        xaTry(
          (() => {
            return tls.acrTlsClose(conn);
          })
        );
        return [null, resumed, tkt];
      } else {
        const a1 = ((al_len(auth) > 0n) ? auth : (((al_len(sni) > 0n) ? sni : host) + ":" + al_str(port)));
        const cli = h2.acrH2ConnectTransportOpts(head(sp), a1, "https", cap);
        return [cli, resumed, tkt];
      }
    }
  }
}

/** Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly. */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !actors !try) @returns {boolean} */
function acr_http_pool__drainCancelH2(coord, origin, me, tok) {
  const __xar_msg = recvTimeout(2000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolCancelAck")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        return true;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutH2Use")) {
      const t0 = __xar_m.tok;
      const sid = __xar_m.slotId;
      if ((t0 === tok)) {
        acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, sid, sym("ok"), null, me, tok));
        return acr_http_pool__drainCancelH2(coord, origin, me, tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutH2Connect")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Register(origin, null, null, "", me, tok, tok));
        return acr_http_pool__drainCancelH2(coord, origin, me, tok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutDenied")) {
      const t0 = __xar_m.tok;
      if ((t0 === tok)) {
        return acr_http_pool__drainCancelH2(coord, origin, me, tok);
      }
    }
    return null;
  }
}

/** Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain. */
// local
/** @param {AcrHttpPool__HttpPool} pool @param {string} origin @param {boolean} tlsP @param {string} host @param {string} auth @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {ReadonlyMap<string, string>} topts @param {boolean} canRetry @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, canRetry) {
  const coord = acr_http_pool__httppoolCoord(pool);
  const tok = acr_http_pool__nextTok(pool);
  const wMs = acr_http_pool__msLeft(deadlineNs);
  const me = self();
  if (((tok < 0n) ||
    (wMs <= 0n) ||
    (!(al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolCheckout(origin, true, me, tok))))))) {
    return null;
  } else {
    const co = (() => {
      const __xar_msg = recvTimeout(wMs); // recv-match
      if (__xar_msg === null) {
        acr_http_pool__safeSend(coord, AcrHttpPool__PoolWaitCancel(origin, true, me, tok));
        acr_http_pool__drainCancelH2(coord, origin, me, tok);
        return AcrHttpPool__CheckoutDenied(tok, "checkout timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutH2Use")) {
          const t0 = __xar_m.tok;
          const sid = __xar_m.slotId;
          const cli = __xar_m.client;
          const reused = __xar_m.reused;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutH2Use(t0, sid, cli, reused);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutH2Connect")) {
          const t0 = __xar_m.tok;
          const tkt = __xar_m.ticket;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutH2Connect(t0, tkt);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutDenied")) {
          const t0 = __xar_m.tok;
          const r = __xar_m.reason;
          if ((t0 === tok)) {
            return AcrHttpPool__CheckoutDenied(t0, r);
          }
        }
        return null;
      }
    })();
    const __xar_m = co;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutH2Connect")) {
      const tkt = __xar_m.ticket;
      const cr = acr_http_pool__connectH2One(tlsP, host, auth, port, topts, tkt, deadlineNs, cap);
      const cli = al_at(cr, 0n);
      const resumed = al_at(cr, 1n);
      const tkt1 = al_at(cr, 2n);
      const tok2 = acr_http_pool__nextTok(pool);
      const rMs = acr_http_pool__msLeft(deadlineNs);
      if ((tok2 < 0n)) {
        if ((!(cli === null))) {
          acr_http_pool__closeH2Async(cli);
        }
        acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Register(origin, null, null, "", me, tok, 0n));
        return null;
      } else if ((!(al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Register(origin, cli, resumed, tkt1, me, tok, tok2)))))) {
        if ((!(cli === null))) {
          acr_http_pool__closeH2Async(cli);
        }
        return null;
      } else {
        const reg = (() => {
          const __xar_msg = recvTimeout(((rMs > 0n) ? rMs : 500n)); // recv-match
          if (__xar_msg === null) {
            acr_http_pool__safeSend(coord, AcrHttpPool__PoolWaitCancel(origin, true, me, tok2));
            acr_http_pool__drainCancelH2(coord, origin, me, tok2);
            return AcrHttpPool__CheckoutDenied(tok2, "register timeout");
          } else {
            const __xar_m_2 = __xar_msg[1];
            if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpPool__CheckoutH2Use")) {
              const t0 = __xar_m_2.tok;
              const sid = __xar_m_2.slotId;
              const c0 = __xar_m_2.client;
              const reused = __xar_m_2.reused;
              if ((t0 === tok2)) {
                return AcrHttpPool__CheckoutH2Use(t0, sid, c0, reused);
              }
            }
            if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpPool__CheckoutDenied")) {
              const t0 = __xar_m_2.tok;
              const r = __xar_m_2.reason;
              if ((t0 === tok2)) {
                return AcrHttpPool__CheckoutDenied(t0, r);
              }
            }
            return null;
          }
        })();
        const __xar_m_2 = reg;
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpPool__CheckoutH2Use")) {
          const sid = __xar_m_2.slotId;
          const c0 = __xar_m_2.client;
          const reused = __xar_m_2.reused;
          return acr_http_pool__runH2OnSlot(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, sid, c0, reused, resumed, canRetry, me, tok2);
        }
        return null;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutH2Use")) {
      const sid = __xar_m.slotId;
      const cli = __xar_m.client;
      const reused = __xar_m.reused;
      return acr_http_pool__runH2OnSlot(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, sid, cli, reused, null, canRetry, me, tok);
    }
    return null;
  }
}

/** Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout. */
// local
/** @param {h2.H2client} cli @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @caps (!io !actors) @returns {h2.H2result} */
function acr_http_pool__h2RequestUntil(cli, method, path, headers, body, deadlineNs) {
  const aMs = acr_http_pool__msLeft(deadlineNs);
  if ((aMs <= 0n)) {
    return h2.h2err("request timeout");
  } else {
    const h = h2.acrH2RequestAsyncWithin(cli, method, path, headers, body, aMs);
    const sid = h2.h2streamhandleStreamId(h);
    if ((sid < 0n)) {
      return h2.h2err("stream failed to start");
    } else {
      const rMs = acr_http_pool__msLeft(deadlineNs);
      const r = ((rMs <= 0n) ? h2.h2err("request timeout") : h2.acrH2Await(h, rMs));
      const __xar_m = r;
      if (false) {
        if (al_equal(d, "request timeout")) {
          h2.acrH2CancelStream(cli, sid);
        }
        return r;
      }
      return r;
    }
  }
}

/**
 * Execute one HTTP/2 stream on a checked-out H2Slot:
 *   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
 *   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
 *   - fatal transport/protocol errors evict & close immediately ('dead)
 */
// local
/** @param {AcrHttpPool__HttpPool} pool @param {string} origin @param {boolean} tlsP @param {string} host @param {string} auth @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} deadlineNs @param {bigint} cap @param {ReadonlyMap<string, string>} topts @param {bigint} slotId @param {h2.H2client} cli @param {boolean} reused @param {boolean} resumed @param {boolean} canRetry @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__runH2OnSlot(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, slotId, cli, reused, resumed, canRetry, me, tok) {
  const coord = acr_http_pool__httppoolCoord(pool);
  const res_2 = acr_http_pool__h2RequestUntil(cli, method, path, headers, body, deadlineNs);
  const __xar_m = res_2;
  if (false) {
    acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, slotId, sym("ok"), null, me, tok));
    return acr_http_pool__makeHttppoolresp(status, hdrs, rbody, reused, resumed, "h2");
  }
  if (false) {
    acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, slotId, sym("ok"), null, me, tok));
    return null;
  }
  if (false) {
    const retry = (
      al_truthy(canRetry)
        ? (
          al_truthy(reused)
            ? (
              al_truthy(acr_http_pool__idempotentMethodP(method))
                ? al_bool((acr_http_pool__msLeft(deadlineNs) > 0n))
                : null
            )
            : null
        )
        : null
    );
    acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, slotId, sym("drain"), retry, me, tok));
    if (al_truthy(retry)) {
      return acr_http_pool__execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, null);
    } else {
      return null;
    }
  }
  if (false) {
    if ((al_equal(detail, "request timeout") || al_equal(detail, "response body exceeds max-body"))) {
      acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, slotId, sym("ok"), null, me, tok));
      return null;
    } else if (al_equal(detail, "stream failed to start")) {
      const retry = (al_truthy(canRetry) ? al_bool((acr_http_pool__msLeft(deadlineNs) > 0n)) : null);
      acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, slotId, sym("drain"), retry, me, tok));
      if (al_truthy(retry)) {
        return acr_http_pool__execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, null);
      } else {
        return null;
      }
    } else {
      const retry = (
        al_truthy(canRetry)
          ? (
            al_truthy(reused)
              ? (
                al_truthy(acr_http_pool__idempotentMethodP(method))
                  ? al_bool((acr_http_pool__msLeft(deadlineNs) > 0n))
                  : null
              )
              : null
          )
          : null
      );
      acr_http_pool__safeSend(coord, AcrHttpPool__PoolH2Done(origin, slotId, sym("dead"), retry, me, tok));
      if (al_truthy(retry)) {
        return acr_http_pool__execH2(pool, origin, tlsP, host, auth, port, method, path, headers, body, deadlineNs, cap, topts, null);
      } else {
        return null;
      }
    }
  }
  return null;
}

/** Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool. */
/** @param {AcrHttpPool__HttpPoolOpts} opts @caps (!io !actors !try) @returns {AcrHttpPool__HttpPool} */
function acr_http_pool__httpPoolNew(opts) {
  const o = acr_http_pool__normOpts(opts);
  const st = acr_http_pool__makePoolst(
    o,
    new Map(),
    new Map(),
    new Map(),
    null,
    null,
    1n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n
  );
  const coord = spawn(acr_http_pool__poolCoordLoop, [st]);
  const tgen = spawn(
    (() => {
      monitor(coord);
      return acr_http_pool__tokGenLoop(1n, coord);
    }),
    null
  );
  return acr_http_pool__makeHttppool(coord, tgen, o);
}

/**
 * Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
 * host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
 */
// local
/** @param {AcrHttpPool__HttpPool} pool @param {string} scheme @param {string} origin @param {string} host @param {string} auth @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} timeoutMs @param {ReadonlyMap<string, string>} topts @param {bigint} cap @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__poolDispatch(pool, scheme, origin, host, auth, port, method, path, headers, body, timeoutMs, topts, cap) {
  const reqPath = ((al_len(path) > 0n) ? path : "/");
  const tmo = acr_http_pool__clampPos(timeoutMs, acr_http_pool__httppooloptsRequestTimeoutMs(acr_http_pool__httppoolOpts(pool)), 1n, 86400000n);
  const deadlineNs = al_wrap((net.acrMonotonicNs() + al_wrap((tmo * 1000000n))));
  if ((!(al_truthy(hp.httpTokenRangeP(method, 0n, al_len(method))) &&
    al_truthy(hp.wireAtomP(reqPath)) &&
    al_truthy(hp.wireAtomP(host)) &&
    (port > 0n)))) {
    return null;
  } else if (al_equal(scheme, "http")) {
    if (al_truthy(acr_http_pool__poolH1HeadersSafeP(headers, mapKeys(headers)))) {
      return acr_http_pool__execH1(pool, origin, null, host, port, method, reqPath, headers, body, deadlineNs, cap, topts);
    } else {
      return null;
    }
  } else if (al_equal(scheme, "https")) {
    if (al_truthy(acr_http_pool__poolH1HeadersSafeP(headers, mapKeys(headers)))) {
      return acr_http_pool__execH1(pool, origin, true, host, port, method, reqPath, headers, body, deadlineNs, cap, topts);
    } else {
      return null;
    }
  } else if (al_equal(scheme, "h2c")) {
    return acr_http_pool__execH2(pool, origin, null, host, auth, port, method, reqPath, headers, body, deadlineNs, cap, topts, true);
  } else if (al_equal(scheme, "h2")) {
    return acr_http_pool__execH2(pool, origin, true, host, auth, port, method, reqPath, headers, body, deadlineNs, cap, topts, true);
  } else {
    return null;
  }
}

/**
 * Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
 * Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
 */
/** @param {AcrHttpPool__HttpPool} pool @param {string} scheme @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} timeoutMs @param {(ReadonlyMap<string, string> | null)} tlsOverride @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__httpPoolRequestOpts(pool, scheme, host, port, method, path, headers, body, timeoutMs, tlsOverride) {
  const base = acr_http_pool__httppooloptsTlsOpts(acr_http_pool__httppoolOpts(pool));
  const hasSeed = (
    al_bool(base.has(sym("ephemeral-seed"))) ||
    (al_bool((!(tlsOverride === null))) && al_bool(tlsOverride.has(sym("ephemeral-seed"))))
  );
  if ((al_truthy(hasSeed) && (al_equal(scheme, "https") || al_equal(scheme, "h2")))) {
    return null;
  } else {
    const topts = acr_http_pool__buildTlsOpts(base, tlsOverride, "", "");
    return acr_http_pool__poolDispatch(pool, scheme, acr_http_pool__originKeyFor(scheme, host, port, topts), host, "", port, method, path, headers, body, timeoutMs, topts, 16777216n);
  }
}

/** Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics). */
/** @param {string} dialIp @param {string} authority @param {string} partitionKey @param {ReadonlyMap<string, string>} tlsOpts @returns {AcrHttpPool__HttpPoolDial} */
function acr_http_pool__httpPoolDial(dialIp, authority, partitionKey, tlsOpts) {
  return acr_http_pool__makeHttppooldial(dialIp, authority, partitionKey, tlsOpts, 0n);
}

/**
 * Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
 * authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
 * 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
 * 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
 */
/** @param {AcrHttpPool__HttpPool} pool @param {string} scheme @param {AcrHttpPool__HttpPoolDial} d @param {bigint} port @caps !io @returns {string} */
function acr_http_pool__httpPoolDialError(pool, scheme, d, port) {
  const ip = acr_http_pool__httppooldialDialIp(d);
  const asp = hc.httpAuthoritySplit(acr_http_pool__httppooldialAuthority(d));
  const ah = head(asp);
  const pk = acr_http_pool__httppooldialPartitionKey(d);
  const to_2 = acr_http_pool__buildTlsOpts(acr_http_pool__httppooloptsTlsOpts(acr_http_pool__httppoolOpts(pool)), acr_http_pool__httppooldialTlsOpts(d), "", "");
  const pin = al_map_get_or(to_2, sym("pin"), "");
  if ((!(al_equal(scheme, "http") ||
    al_equal(scheme, "https") ||
    al_equal(scheme, "h2c") ||
    al_equal(scheme, "h2")))) {
    return "ERR_POOL_SCHEME";
  } else if ((!((port > 0n) && (port <= 65535n)))) {
    return "ERR_POOL_PORT";
  } else if ((!al_truthy(hc.httpIpv4LiteralP(ip)))) {
    return "ERR_POOL_DIAL_IP";
  } else if ((al_equal(ah, "") || (!((tail(asp) === 0n) || (tail(asp) === port))))) {
    return "ERR_POOL_AUTHORITY";
  } else if ((!((al_len(pk) <= 2048n) && al_truthy(acr_http_pool__visibleP(pk, 0n, al_len(pk)))))) {
    return "ERR_POOL_PARTITION";
  } else if ((acr_http_pool__httppooldialMaxResponseBytes(d) < 0n)) {
    return "ERR_POOL_LIMIT";
  } else if ((al_equal(scheme, "http") || al_equal(scheme, "h2c"))) {
    return "";
  } else if ((acr_http_pool__httppooloptsTlsOpts(acr_http_pool__httppoolOpts(pool)).has(sym("ephemeral-seed")) ||
    acr_http_pool__httppooldialTlsOpts(d).has(sym("ephemeral-seed")))) {
    return "ERR_POOL_TLS_SEED";
  } else if (((al_at(acr_http_pool__httppooldialAuthority(d), 0n) === 91n) ||
    (!(al_equal(al_map_get_or(to_2, sym("sni"), ah), ah))))) {
    return "ERR_POOL_SNI";
  } else if ((!(al_equal(al_map_get_or(to_2, sym("insecure-skip-verify"), "false"), "false")))) {
    return "ERR_POOL_TLS_INSECURE";
  } else if ((!((al_len(pin) === 32n) ||
    (al_equal(pin, "") && (al_len(al_map_get_or(to_2, sym("ca-pem"), "")) > 0n))))) {
    return "ERR_POOL_TLS_TRUST";
  } else {
    return "";
  }
}

/**
 * DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
 * HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
 * H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
 * distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
 * on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
 * max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
 */
/** @param {AcrHttpPool__HttpPool} pool @param {string} scheme @param {AcrHttpPool__HttpPoolDial} d @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {bigint} timeoutMs @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__httpPoolRequestPinned(pool, scheme, d, port, method, path, headers, body, timeoutMs) {
  if ((!(al_equal(acr_http_pool__httpPoolDialError(pool, scheme, d, port), "")))) {
    return null;
  } else {
    const auth = acr_http_pool__httppooldialAuthority(d);
    const ip = acr_http_pool__httppooldialDialIp(d);
    const to_2 = mapDel(acr_http_pool__buildTlsOpts(acr_http_pool__httppooloptsTlsOpts(acr_http_pool__httppoolOpts(pool)), acr_http_pool__httppooldialTlsOpts(d), "", ""), sym("session-ticket"));
    const topts = mapPut(to_2, sym("sni"), head(hc.httpAuthoritySplit(auth)));
    const h1P = (al_equal(scheme, "http") || al_equal(scheme, "https"));
    const hdrs0 = acr_http_pool__stripHostHeaders(headers, mapKeys(headers), new Map());
    const cap0 = acr_http_pool__httppooldialMaxResponseBytes(d);
    const cap = (((cap0 > 0n) && (cap0 < 16777216n)) ? cap0 : 16777216n);
    const origin = acr_http_pool__dialOriginKey(scheme, ip, port, auth, acr_http_pool__httppooldialPartitionKey(d), topts, cap);
    return acr_http_pool__poolDispatch(pool, scheme, origin, ip, (al_truthy(h1P) ? "" : auth), port, method, path, (al_truthy(h1P) ? mapPut(hdrs0, "Host", auth) : hdrs0), body, timeoutMs, topts, cap);
  }
}

/** Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options. */
/** @param {AcrHttpPool__HttpPool} pool @param {string} scheme @param {string} host @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @caps (!io !fs-ro !actors !try) @returns {(AcrHttpPool__HttpPoolResp | null)} */
function acr_http_pool__httpPoolRequest(pool, scheme, host, port, method, path, headers, body) {
  return acr_http_pool__httpPoolRequestOpts(pool, scheme, host, port, method, path, headers, body, 0n, null);
}

/** Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first). */
/** @param {AcrHttpPool__HttpPool} pool @caps (!io !actors) @returns {AcrHttpPool__HttpPoolStats} */
function acr_http_pool__httpPoolStats(pool) {
  const coord = acr_http_pool__httppoolCoord(pool);
  const tok = acr_http_pool__nextTok(pool);
  const me = self();
  if ((tok < 0n)) {
    return acr_http_pool__makeHttppoolstats(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n);
  } else {
    send(coord, AcrHttpPool__PoolStatsReq(me, tok));
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return acr_http_pool__makeHttppoolstats(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolStatsRes")) {
        const t0 = __xar_m.tok;
        const st = __xar_m.stats;
        if ((t0 === tok)) {
          return st;
        }
      }
      return null;
    }
  }
}

/**
 * Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
 * and stop the pool coordinator.
 */
/** @param {AcrHttpPool__HttpPool} pool @caps (!io !actors) @returns {boolean} */
function acr_http_pool__httpPoolClose(pool) {
  const coord = acr_http_pool__httppoolCoord(pool);
  const tok = acr_http_pool__nextTok(pool);
  const me = self();
  monitor(coord);
  if ((tok < 0n)) {
    return true;
  } else {
    send(coord, AcrHttpPool__PoolClose(me, tok));
    const ok = (() => {
      const __xar_msg = recvTimeout(10000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__PoolAck")) {
          const t0 = __xar_m.tok;
          const ok0 = __xar_m.ok;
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
            return ok0;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, coord)) {
            return true;
          }
        }
        return null;
      }
    })();
    send(acr_http_pool__httppoolTokGen(pool), AcrHttpPool__TokStop());
    return ok;
  }
}

/**
 * Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
 * (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
 */
class AcrHttpPool__HttpPoolReqOpts {
  constructor(deadlineNs, maxHeaderBytes, maxResponseBytes, noReuse) {
    this.deadlineNs = deadlineNs;
    this.maxHeaderBytes = maxHeaderBytes;
    this.maxResponseBytes = maxResponseBytes;
    this.noReuse = noReuse;
    Object.freeze(this);
  }
}

/** Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body. */
class AcrHttpPool__HttpPoolRespEx {
  constructor(status, headerList, headBytes, body) {
    this.status = status;
    this.headerList = headerList;
    this.headBytes = headBytes;
    this.body = body;
    Object.freeze(this);
  }
}

/**
 * Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
 * TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
 * arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
 */
/** @typedef {{ tag: "AcrHttpPool__PoolErrInvalid", why: string } | { tag: "AcrHttpPool__PoolErrTrust" } | { tag: "AcrHttpPool__PoolErrConnect" } | { tag: "AcrHttpPool__PoolErrTlsOrConnect" } | { tag: "AcrHttpPool__PoolErrReset0" } | { tag: "AcrHttpPool__PoolErrReset" } | { tag: "AcrHttpPool__PoolErrTimeout" } | { tag: "AcrHttpPool__PoolErrHeadTooLarge" } | { tag: "AcrHttpPool__PoolErrBodyTooLarge" } | { tag: "AcrHttpPool__PoolErrProtocol", why: string } | { tag: "AcrHttpPool__PoolErrBusy" } | { tag: "AcrHttpPool__PoolErrClosed" }} AcrHttpPool__HttpPoolErr */
/** @param {string} why @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrInvalid(why) { return { tag: "AcrHttpPool__PoolErrInvalid", why }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrTrust() { return { tag: "AcrHttpPool__PoolErrTrust" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrConnect() { return { tag: "AcrHttpPool__PoolErrConnect" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrTlsOrConnect() { return { tag: "AcrHttpPool__PoolErrTlsOrConnect" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrReset0() { return { tag: "AcrHttpPool__PoolErrReset0" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrReset() { return { tag: "AcrHttpPool__PoolErrReset" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrTimeout() { return { tag: "AcrHttpPool__PoolErrTimeout" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrHeadTooLarge() { return { tag: "AcrHttpPool__PoolErrHeadTooLarge" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrBodyTooLarge() { return { tag: "AcrHttpPool__PoolErrBodyTooLarge" }; }
/** @param {string} why @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrProtocol(why) { return { tag: "AcrHttpPool__PoolErrProtocol", why }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrBusy() { return { tag: "AcrHttpPool__PoolErrBusy" }; }
/** @returns {AcrHttpPool__HttpPoolErr} */
function AcrHttpPool__PoolErrClosed() { return { tag: "AcrHttpPool__PoolErrClosed" }; }

/**
 * Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
 * 16 MiB body cap, reuse allowed.
 */
/** @param {bigint} timeoutMs @caps !io @returns {AcrHttpPool__HttpPoolReqOpts} */
function acr_http_pool__httpPoolReqOptsDefault(timeoutMs) {
  return acr_http_pool__makeHttppoolreqopts(
    al_wrap((net.acrMonotonicNs() + al_wrap((acr_http_pool__clampPos(timeoutMs, 10000n, 1n, 86400000n) * 1000000n)))),
    65536n,
    16777216n,
    null
  );
}

/** HttpPoolErr of a failed -ex read outcome. */
// local
/** @param {hc.Httpreadex} r @returns {AcrHttpPool__HttpPoolErr} */
function acr_http_pool__readErr(r) {
  const tg = hc.httpreadexTag(r);
  if (al_eq(tg, sym("timeout"))) {
    return AcrHttpPool__PoolErrTimeout();
  } else if (al_eq(tg, sym("head-too-large"))) {
    return AcrHttpPool__PoolErrHeadTooLarge();
  } else if (al_eq(tg, sym("body-too-large"))) {
    return AcrHttpPool__PoolErrBodyTooLarge();
  } else if (al_eq(tg, sym("closed"))) {
    return AcrHttpPool__PoolErrClosed();
  } else if (al_eq(tg, sym("reset0"))) {
    return AcrHttpPool__PoolErrReset0();
  } else if (al_eq(tg, sym("reset"))) {
    return AcrHttpPool__PoolErrReset();
  } else {
    return AcrHttpPool__PoolErrProtocol(hc.httpreadexWhy(r));
  }
}

/** Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent. */
// local
/** @param {bigint} fd @param {string} wire @param {bigint} i @param {bigint} dl @caps !io @returns {boolean} */
function acr_http_pool__writeSlicesDl(fd, wire, i, dl) {
  if ((i >= al_len(wire))) {
    return true;
  } else {
    const left = acr_http_pool__msLeft(dl);
    const j = ((al_wrap((i + 16384n)) < al_len(wire)) ? al_wrap((i + 16384n)) : al_len(wire));
    const nw = ((left <= 0n) ? null : net.acrTcpWriteOpt(fd, al_sub(wire, i, j), left));
    if (((!(nw === null)) && (nw === al_wrap((j - i))))) {
      return acr_http_pool__writeSlicesDl(fd, wire, j, dl);
    } else {
      return null;
    }
  }
}

/** Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout. */
// local
/** @param {hp.Dlsrc} src @param {bigint} dl @caps !io @returns {hc.Httpreadex} */
function acr_http_pool__writeFail(src, dl) {
  return hc.makeHttpreadex(
    ((acr_http_pool__msLeft(dl) <= 0n) ? sym("timeout") : sym("reset0")),
    "write failed",
    null,
    "",
    src
  );
}

/** One request and response on src before dl. */
// local
/** @param {hp.Dlsrc} src @param {string} wire @param {string} method @param {bigint} dl @param {bigint} mh @param {bigint} mb @caps !io @returns {hc.Httpreadex} */
function acr_http_pool__exchangeEx(src, wire, method, dl, mh, mb) {
  const __xar_m = src;
  if (false) {
    if (al_truthy(acr_http_pool__writeSlicesDl(fd, wire, 0n, dl))) {
      return hc.readHttpResponseEx(src, "", method, dl, mh, mb);
    } else {
      return acr_http_pool__writeFail(src, dl);
    }
  }
  if (false) {
    const c2 = tls.acrTlsWriteDeadline(c, wire, dl);
    if ((c2 === null)) {
      return acr_http_pool__writeFail(src, dl);
    } else {
      return hc.tlsReadHttpResponseEx(c2, "", method, dl, mh, mb);
    }
  }
  return null;
}

/** Close the connection of src (TLS close_notify best effort). */
// local
/** @param {hp.Dlsrc} src @caps (!io !try) @returns {boolean} */
function acr_http_pool__closeSrc(src) {
  const __xar_m = src;
  if (false) {
    return net.acrTcpClose(fd);
  }
  if (false) {
    const _ = xaTry(
      (() => {
        return tls.acrTlsClose(c);
      })
    );
    return true;
  }
  return null;
}

/** Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket). */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {hp.Dlsrc} src @param {boolean} keep @param {boolean} connected @param {boolean} resumed @param {string} tkt @param {bigint} idleNs @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !actors !try) @returns {boolean} */
function acr_http_pool__releaseEx(coord, origin, src, keep, connected, resumed, tkt, idleNs, me, tok) {
  const exp = al_wrap((net.acrMonotonicNs() + idleNs));
  const ic = (
    al_truthy(keep)
      ? (() => {
        const __xar_m = src;
        if (false) {
          return AcrHttpPool__IdleTcp(fd, exp);
        }
        if (false) {
          return AcrHttpPool__IdleTls(c, exp);
        }
        return null;
      })()
      : null
  );
  if ((ic === null)) {
    acr_http_pool__closeSrc(src);
  }
  return acr_http_pool__sendReleaseH1(coord, origin, ic, connected, resumed, null, tkt, me, tok);
}

/**
 * Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
 * no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
 */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {hc.Httpreadex} r @param {boolean} reuse @param {boolean} connected @param {boolean} resumed @param {string} tkt0 @param {bigint} idleNs @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !actors !try) @returns {res.Result<AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr>} */
function acr_http_pool__finishEx(coord, origin, r, reuse, connected, resumed, tkt0, idleNs, me, tok) {
  const src = hc.httpreadexSrc(r);
  const rp = hc.httpreadexResp(r);
  const tkt = (
    (!al_truthy(reuse))
      ? ""
      : (() => {
        const __xar_m = src;
        if (false) {
          const t1 = tls.acrTlsTakeTicket(c);
          if ((al_len(t1) > 0n)) {
            return t1;
          } else {
            return tkt0;
          }
        }
        return tkt0;
      })()
  );
  acr_http_pool__releaseEx(coord, origin, src, (al_truthy(reuse) ? ((!(rp === null)) ? hc.httprespexKeepAlive(rp) : null) : null), connected, resumed, tkt, idleNs, me, tok);
  if ((rp === null)) {
    return res.err(acr_http_pool__readErr(r));
  } else {
    return res.ok(
      acr_http_pool__makeHttppoolrespex(
        hc.httprespexStatus(rp),
        hc.httprespexHeaderList(rp),
        hc.httprespexHeadBytes(rp),
        hc.httprespexBody(rp)
      )
    );
  }
}

/**
 * Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
 * connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
 * request never offers a cached PSK ticket.
 */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {boolean} httpsP @param {string} ip @param {bigint} port @param {ReadonlyMap<string, string>} topts @param {string} tkt @param {string} wire @param {string} method @param {AcrHttpPool__HttpPoolReqOpts} o @param {bigint} mb @param {bigint} idleNs @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !fs-ro !actors !try) @returns {res.Result<AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr>} */
function acr_http_pool__freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok) {
  const dl = acr_http_pool__httppoolreqoptsDeadlineNs(o);
  const expired = al_bool((acr_http_pool__msLeft(dl) <= 0n));
  const mh = acr_http_pool__httppoolreqoptsMaxHeaderBytes(o);
  const top = (
    al_truthy(httpsP)
      ? acr_http_pool__buildTlsOpts(topts, null, (al_truthy(acr_http_pool__httppoolreqoptsNoReuse(o)) ? "" : tkt), "http/1.1")
      : null
  );
  const tlsDl = al_wrap((net.acrMonotonicNs() + 15000000000n));
  const dialDl = ((al_truthy(httpsP) && (tlsDl < dl)) ? tlsDl : dl);
  const src = acr_http_pool__openH1(coord, origin, me, tok, ip, port, top, dialDl);
  if ((src === null)) {
    acr_http_pool__sendReleaseH1(coord, origin, null, null, null, null, "", me, tok);
    return res.err((al_truthy(expired) ? AcrHttpPool__PoolErrTimeout() : (al_truthy(httpsP) ? AcrHttpPool__PoolErrTlsOrConnect() : ((acr_http_pool__msLeft(dl) <= 0n) ? AcrHttpPool__PoolErrTimeout() : AcrHttpPool__PoolErrConnect()))));
  } else {
    return acr_http_pool__finishEx(coord, origin, acr_http_pool__exchangeEx(src, wire, method, dl, mh, mb), al_bool((!al_truthy(acr_http_pool__httppoolreqoptsNoReuse(o)))), true, (() => {
      const __xar_m = src;
      if (false) {
        return tls.acrTlsResumed(c);
      }
      return null;
    })(), "", idleNs, me, tok);
  }
}

/**
 * Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
 * on a fresh connection under the same deadline and checkout slot.
 */
// local
/** @param {Pid<AcrHttpPool__PoolCmd>} coord @param {string} origin @param {boolean} httpsP @param {string} ip @param {bigint} port @param {ReadonlyMap<string, string>} topts @param {string} tkt @param {hp.Dlsrc} src @param {string} wire @param {string} method @param {AcrHttpPool__HttpPoolReqOpts} o @param {bigint} mb @param {bigint} idleNs @param {Pid<AcrHttpPool__PoolReply>} me @param {bigint} tok @caps (!io !fs-ro !actors !try) @returns {res.Result<AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr>} */
function acr_http_pool__reusedEx(coord, origin, httpsP, ip, port, topts, tkt, src, wire, method, o, mb, idleNs, me, tok) {
  const dl = acr_http_pool__httppoolreqoptsDeadlineNs(o);
  const r = acr_http_pool__exchangeEx(src, wire, method, dl, acr_http_pool__httppoolreqoptsMaxHeaderBytes(o), mb);
  const tg = hc.httpreadexTag(r);
  if (((al_eq(tg, sym("closed")) || al_eq(tg, sym("reset0"))) &&
    al_truthy(acr_http_pool__idempotentMethodP(method)) &&
    (acr_http_pool__msLeft(dl) > 0n))) {
    acr_http_pool__closeSrc(hc.httpreadexSrc(r));
    return acr_http_pool__freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok);
  } else {
    return acr_http_pool__finishEx(coord, origin, r, true, null, null, tkt, idleNs, me, tok);
  }
}

/**
 * Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
 * A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
 */
// local
/** @param {AcrHttpPool__HttpPool} pool @param {string} origin @param {boolean} httpsP @param {string} ip @param {bigint} port @param {ReadonlyMap<string, string>} topts @param {string} wire @param {string} method @param {AcrHttpPool__HttpPoolReqOpts} o @param {bigint} mb @caps (!io !fs-ro !actors !try) @returns {res.Result<AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr>} */
function acr_http_pool__pinnedExRun(pool, origin, httpsP, ip, port, topts, wire, method, o, mb) {
  const coord = acr_http_pool__httppoolCoord(pool);
  const idleNs = al_wrap((acr_http_pool__httppooloptsMaxIdleMs(acr_http_pool__httppoolOpts(pool)) * 1000000n));
  const live = (
    al_truthy(acr_http_pool____acr_rt_pid_alive(acr_http_pool__httppoolTokGen(pool)))
      ? acr_http_pool____acr_rt_pid_alive(coord)
      : null
  );
  const tok = (al_truthy(live) ? acr_http_pool__nextTok(pool) : -1n);
  const wMs = acr_http_pool__msLeft(acr_http_pool__httppoolreqoptsDeadlineNs(o));
  const me = self();
  if (((tok < 0n) ||
    (wMs <= 0n) ||
    (!(al_truthy(acr_http_pool__safeSend(coord, AcrHttpPool__PoolCheckout(origin, null, me, tok))))))) {
    return res.err((((tok < 0n) || (wMs > 0n)) ? AcrHttpPool__PoolErrClosed() : AcrHttpPool__PoolErrTimeout()));
  } else {
    const __xar_m = (() => {
  const __xar_msg = recvTimeout(wMs); // recv-match
  if (__xar_msg === null) {
    acr_http_pool__safeSend(coord, AcrHttpPool__PoolWaitCancel(origin, null, me, tok));
    acr_http_pool__drainCancelH1(coord, origin, idleNs, me, tok);
    return AcrHttpPool__CheckoutDenied(tok, "checkout timeout");
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTcp")) {
      const t0 = __xar_m.tok;
      const fd = __xar_m.fd;
      if ((t0 === tok)) {
        return AcrHttpPool__CheckoutTcp(t0, fd);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTls")) {
      const t0 = __xar_m.tok;
      const c = __xar_m.conn;
      const tkt = __xar_m.ticket;
      if ((t0 === tok)) {
        return AcrHttpPool__CheckoutTls(t0, c, tkt);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutFresh")) {
      const t0 = __xar_m.tok;
      const tkt = __xar_m.ticket;
      if ((t0 === tok)) {
        return AcrHttpPool__CheckoutFresh(t0, tkt);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutDenied")) {
      const t0 = __xar_m.tok;
      const r = __xar_m.reason;
      if ((t0 === tok)) {
        return AcrHttpPool__CheckoutDenied(t0, r);
      }
    }
    return null;
  }
})();
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutFresh")) {
      const tkt = __xar_m.ticket;
      return acr_http_pool__freshEx(coord, origin, httpsP, ip, port, topts, tkt, wire, method, o, mb, idleNs, me, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTcp")) {
      const fd = __xar_m.fd;
      return acr_http_pool__reusedEx(coord, origin, httpsP, ip, port, topts, "", hp.dlfd(fd), wire, method, o, mb, idleNs, me, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutTls")) {
      const c = __xar_m.conn;
      const tkt = __xar_m.ticket;
      return acr_http_pool__reusedEx(coord, origin, httpsP, ip, port, topts, tkt, hp.dltls(c), wire, method, o, mb, idleNs, me, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpPool__CheckoutDenied")) {
      const r = __xar_m.reason;
      return res.err((al_equal(r, "checkout timeout") ? AcrHttpPool__PoolErrTimeout() : (al_equal(r, "origin capacity") ? AcrHttpPool__PoolErrBusy() : AcrHttpPool__PoolErrClosed())));
    }
    return res.err(AcrHttpPool__PoolErrClosed());
  }
}

/**
 * http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
 * "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
 * TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
 * With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
 */
/** @param {AcrHttpPool__HttpPool} pool @param {string} scheme @param {AcrHttpPool__HttpPoolDial} d @param {bigint} port @param {string} method @param {string} path @param {ReadonlyMap<string, string>} headers @param {string} body @param {AcrHttpPool__HttpPoolReqOpts} o @caps (!io !fs-ro !actors !try) @returns {res.Result<AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr>} */
function acr_http_pool__httpPoolRequestPinnedEx(pool, scheme, d, port, method, path, headers, body, o) {
  const code = acr_http_pool__httpPoolDialError(pool, scheme, d, port);
  const reqPath = ((al_len(path) > 0n) ? path : "/");
  const mh = acr_http_pool__httppoolreqoptsMaxHeaderBytes(o);
  const mb0 = acr_http_pool__httppoolreqoptsMaxResponseBytes(o);
  const cap0 = acr_http_pool__httppooldialMaxResponseBytes(d);
  const mb = (() => {
    const a = ((mb0 > 0n) ? mb0 : 16777216n);
    if (((cap0 > 0n) && (cap0 < a))) {
      return cap0;
    } else {
      return a;
    }
  })();
  if ((al_equal(code, "ERR_POOL_SNI") ||
    al_equal(code, "ERR_POOL_TLS_INSECURE") ||
    al_equal(code, "ERR_POOL_TLS_TRUST"))) {
    return res.err(AcrHttpPool__PoolErrTrust());
  } else if ((!(al_equal(code, "")))) {
    return res.err(AcrHttpPool__PoolErrInvalid(code));
  } else if ((!(al_equal(scheme, "http") || al_equal(scheme, "https")))) {
    return res.err(AcrHttpPool__PoolErrInvalid("ERR_POOL_SCHEME"));
  } else if ((!(al_truthy(hp.httpTokenRangeP(method, 0n, al_len(method))) &&
    (!(al_equal(method, "CONNECT"))) &&
    al_truthy(hp.wireAtomP(reqPath)) &&
    al_truthy(acr_http_pool__poolH1HeadersSafeP(headers, mapKeys(headers)))))) {
    return res.err(AcrHttpPool__PoolErrInvalid("ERR_POOL_REQUEST"));
  } else if (((mh < 64n) || (mh > 1048576n) || (mb0 < 0n) || (mb0 > 1073741824n) || (mb > 1073741824n))) {
    return res.err(AcrHttpPool__PoolErrInvalid("ERR_POOL_LIMIT"));
  } else if ((acr_http_pool__msLeft(acr_http_pool__httppoolreqoptsDeadlineNs(o)) <= 0n)) {
    return res.err(AcrHttpPool__PoolErrTimeout());
  } else {
    const auth = acr_http_pool__httppooldialAuthority(d);
    const ip = acr_http_pool__httppooldialDialIp(d);
    const to_2 = mapDel(acr_http_pool__buildTlsOpts(acr_http_pool__httppooloptsTlsOpts(acr_http_pool__httppoolOpts(pool)), acr_http_pool__httppooldialTlsOpts(d), "", ""), sym("session-ticket"));
    const topts = mapPut(to_2, sym("sni"), head(hc.httpAuthoritySplit(auth)));
    const nr = acr_http_pool__httppoolreqoptsNoReuse(o);
    const origin = (acr_http_pool__dialOriginKey(scheme, ip, port, auth, acr_http_pool__httppooldialPartitionKey(d), topts, mb) + (al_truthy(nr) ? "#no-reuse" : "#ex"));
    const wire = hc.formatHttpRequestWire(
      ip,
      port,
      method,
      reqPath,
      mapPut(acr_http_pool__stripHostHeaders(headers, mapKeys(headers), new Map()), "Host", auth),
      body,
      al_bool((!al_truthy(nr)))
    );
    return acr_http_pool__pinnedExRun(pool, origin, al_equal(scheme, "https"), ip, port, topts, wire, method, o, mb);
  }
}

