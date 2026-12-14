// [Alien pure view (js) | 96 fns, 16 structs | 31 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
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

// module acr_h2_conn

// export: h2pendingdata, make-h2pendingdata, h2pendingdata-sid, h2pendingdata-data, h2pendingdata-off, h2pendingdata-end-stream, h2writercmd, h2wsendraw, h2wsendctl, h2wopenstream, h2wsendreq, h2wsendresp, h2wwindowupdate, h2wpeersettings, h2wcancelstream, h2wcancelandreset, h2wresetifopen, h2wgoaway, h2wgoawayandclose, h2wstop, h2srvstream, make-h2srvstream, h2srvstream-method, h2srvstream-path, h2srvstream-scheme, h2srvstream-authority, h2srvstream-headers, h2srvstream-body-chunks, h2srvstream-recv-bytes, h2srvstream-clen, h2srvstream-recv-win, h2srvstream-recv-consumed, h2srvcoordmsg, h2srvinframe, h2srvinerr, h2srvineof, h2srvwriterev, h2srvwriterevs, h2srvctlack, h2srvworkerdone, h2srvworkeridleexit, h2srvstopconn, h2readermsg, h2rdcredit, h2rdstop, h2srvstate, make-h2srvstate, h2srvstate-writer, h2srvstate-hpack, h2srvstate-streams, h2srvstate-active, h2srvstate-cont-sid, h2srvstate-cont-chunks, h2srvstate-cont-es, h2srvstate-conn-win, h2srvstate-conn-consumed, h2srvstate-last-sid, h2srvstate-got-settings, h2srvstate-max-body, h2srvstate-max-streams, h2srvstate-buffered, h2srvstate-buf-max, h2srvstate-ctl-pending, h2srvstate-with-hpack, h2srvstate-with-streams, h2srvstate-with-active, h2srvstate-with-cont-sid, h2srvstate-with-cont-chunks, h2srvstate-with-cont-es, h2srvstate-with-conn-win, h2srvstate-with-conn-consumed, h2srvstate-with-last-sid, h2srvstate-with-buffered, h2srvstate-with-ctl-pending, h2srvstate-workers, h2srvstate-idle, h2srvstate-wsid, h2workermsg, h2wkrun, h2wkpooled, h2wkstop, h2srvmgrmsg, h2mgraccept, h2mgraccepterdone, h2mgrconndone, h2mgrstop, h2mgrstopped, h2acceptmsg, h2acceptstop, h2exactres, h2exactok, h2exacteof, h2parsedheaders, h2parsedheaders-err, h2parsedheaders-method, h2parsedheaders-path, h2parsedheaders-scheme, h2parsedheaders-authority, h2parsedheaders-status, h2parsedheaders-headers, h2parsedheaders-clen, readframeres, make-readframeres, readframeres-tag, readframeres-frame, readframeres-err-code, readframeres-err-detail, readframeres-rest, readframeres-off, reader-refill, parse-header-block, map-to-header-pairs, drop-pending-stream, adjust-stream-wins, stream-wins-overflow-p, writer-ack, writer-ack-close, reader-await-credit, header-block-too-big, active-set, active-clear, srv-idle-p, srv-wake-reader, srv-goaway, srv-drop-stream, srv-send-ctl, srv-grant-credit, srv-reset-stream, srv-reset-stream-checked, srv-check-writer-flood, srv-apply-writer-ev, srv-apply-writer-evs, srv-await-slot, srv-clear-cont, srv-on-settings, stop-all-srv-conns, h2-srv-mgr-drain, h2-accept-loop, h2writerack, h2wdone, h2wcloseresult, srv-pool-cap, srv-worker-take, srv-worker-assign, srv-worker-cancel, srv-worker-done, srv-worker-down, srv-worker-idle-exit, srv-stop-workers, srv-worker-verdict, srv-small-job-p, h2srvmgrreply, h2outbuf, h2outbuf-bytes, h2outbuf-evs, outbuf-new, outbuf-push, outbuf-defer, outbuf-drop-bytes, outbuf-wire, outbuf-fits-p, outbuf-full-p, outbuf-idle-p, outbuf-data-limit, h2resphpcache, resp-hpack-encode, h2wsendinfo, srv-send-resp, srv-note-open, srv-on-rst

// import acr_net as net

// import acr_h2_hpack

// import http1_lex as h1x

/** Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx. */
class AcrH2Conn__H2RespHpCache {
  constructor(st, hdrs, hp, blk) {
    this.st = st;
    this.hdrs = hdrs;
    this.hp = hp;
    this.blk = blk;
    Object.freeze(this);
  }
}

/** Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window. */
class AcrH2Conn__H2PendingData {
  constructor(sid, data, off, endStream) {
    this.sid = sid;
    this.data = data;
    this.off = off;
    this.endStream = endStream;
    Object.freeze(this);
  }
}

/**
 * Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
 * write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
 */
class AcrH2Conn__H2OutBuf {
  constructor(chunks, bytes, frames, evs) {
    this.chunks = chunks;
    this.bytes = bytes;
    this.frames = frames;
    this.evs = evs;
    Object.freeze(this);
  }
}

/** Commands accepted by a connection's dedicated writer actor. */
/** @typedef {{ tag: "AcrH2Conn__H2WSendRaw", wire: string } | { tag: "AcrH2Conn__H2WSendCtl", wire: string } | { tag: "AcrH2Conn__H2WOpenStream", sid: bigint } | { tag: "AcrH2Conn__H2WSendReq", sid: bigint, method: string, path: string, scheme: string, authority: string, headers: ReadonlyMap<string, string>, body: string } | { tag: "AcrH2Conn__H2WSendResp", sid: bigint, status: bigint, headers: ReadonlyMap<string, string>, body: string } | { tag: "AcrH2Conn__H2WSendInfo", sid: bigint, headers: ReadonlyMap<string, string> } | { tag: "AcrH2Conn__H2WWindowUpdate", sid: bigint, inc: bigint } | { tag: "AcrH2Conn__H2WPeerSettings", maxFrame: bigint, initWin: bigint, hdrTbl: bigint, minHdrTbl: bigint, peakInitWin: bigint } | { tag: "AcrH2Conn__H2WCancelStream", sid: bigint } | { tag: "AcrH2Conn__H2WCancelAndReset", sid: bigint, errCode: bigint } | { tag: "AcrH2Conn__H2WResetIfOpen", sid: bigint, errCode: bigint } | { tag: "AcrH2Conn__H2WGoAway", lastSid: bigint, errCode: bigint, debug: string } | { tag: "AcrH2Conn__H2WGoAwayAndClose", lastSid: bigint, errCode: bigint, debug: string, replyTo: (Pid<AcrH2Conn__H2WriterAck> | null) } | { tag: "AcrH2Conn__H2WStop", replyTo: (Pid<AcrH2Conn__H2WriterAck> | null) }} AcrH2Conn__H2WriterCmd */
/** @param {string} wire @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WSendRaw(wire) { return { tag: "AcrH2Conn__H2WSendRaw", wire }; }
/** @param {string} wire @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WSendCtl(wire) { return { tag: "AcrH2Conn__H2WSendCtl", wire }; }
/** @param {bigint} sid @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WOpenStream(sid) { return { tag: "AcrH2Conn__H2WOpenStream", sid }; }
/** @param {bigint} sid @param {string} method @param {string} path @param {string} scheme @param {string} authority @param {ReadonlyMap<string, string>} headers @param {string} body @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WSendReq(sid, method, path, scheme, authority, headers, body) { return { tag: "AcrH2Conn__H2WSendReq", sid, method, path, scheme, authority, headers, body }; }
/** @param {bigint} sid @param {bigint} status @param {ReadonlyMap<string, string>} headers @param {string} body @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WSendResp(sid, status, headers, body) { return { tag: "AcrH2Conn__H2WSendResp", sid, status, headers, body }; }
/** @param {bigint} sid @param {ReadonlyMap<string, string>} headers @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WSendInfo(sid, headers) { return { tag: "AcrH2Conn__H2WSendInfo", sid, headers }; }
/** @param {bigint} sid @param {bigint} inc @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WWindowUpdate(sid, inc) { return { tag: "AcrH2Conn__H2WWindowUpdate", sid, inc }; }
/** @param {bigint} maxFrame @param {bigint} initWin @param {bigint} hdrTbl @param {bigint} minHdrTbl @param {bigint} peakInitWin @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WPeerSettings(maxFrame, initWin, hdrTbl, minHdrTbl, peakInitWin) { return { tag: "AcrH2Conn__H2WPeerSettings", maxFrame, initWin, hdrTbl, minHdrTbl, peakInitWin }; }
/** @param {bigint} sid @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WCancelStream(sid) { return { tag: "AcrH2Conn__H2WCancelStream", sid }; }
/** @param {bigint} sid @param {bigint} errCode @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WCancelAndReset(sid, errCode) { return { tag: "AcrH2Conn__H2WCancelAndReset", sid, errCode }; }
/** @param {bigint} sid @param {bigint} errCode @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WResetIfOpen(sid, errCode) { return { tag: "AcrH2Conn__H2WResetIfOpen", sid, errCode }; }
/** @param {bigint} lastSid @param {bigint} errCode @param {string} debug @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WGoAway(lastSid, errCode, debug) { return { tag: "AcrH2Conn__H2WGoAway", lastSid, errCode, debug }; }
/** @param {bigint} lastSid @param {bigint} errCode @param {string} debug @param {(Pid<AcrH2Conn__H2WriterAck> | null)} replyTo @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WGoAwayAndClose(lastSid, errCode, debug, replyTo) { return { tag: "AcrH2Conn__H2WGoAwayAndClose", lastSid, errCode, debug, replyTo }; }
/** @param {(Pid<AcrH2Conn__H2WriterAck> | null)} replyTo @returns {AcrH2Conn__H2WriterCmd} */
function AcrH2Conn__H2WStop(replyTo) { return { tag: "AcrH2Conn__H2WStop", replyTo }; }

/** Synchronous completion acknowledgement from the writer actor on shutdown. */
/** @typedef {{ tag: "AcrH2Conn__H2WDone", from: Pid<AcrH2Conn__H2WriterCmd> } | { tag: "AcrH2Conn__H2WCloseResult", from: Pid<AcrH2Conn__H2WriterCmd>, ok: boolean }} AcrH2Conn__H2WriterAck */
/** @param {Pid<AcrH2Conn__H2WriterCmd>} from @returns {AcrH2Conn__H2WriterAck} */
function AcrH2Conn__H2WDone(from) { return { tag: "AcrH2Conn__H2WDone", from }; }
/** @param {Pid<AcrH2Conn__H2WriterCmd>} from @param {boolean} ok @returns {AcrH2Conn__H2WriterAck} */
function AcrH2Conn__H2WCloseResult(from, ok) { return { tag: "AcrH2Conn__H2WCloseResult", from, ok }; }

/** Per-stream server receive assembly state (clen is -1 when no content-length was received). */
class AcrH2Conn__H2SrvStream {
  constructor(method, path, scheme, authority, headers, bodyChunks, recvBytes, clen, recvWin, recvConsumed) {
    this.method = method;
    this.path = path;
    this.scheme = scheme;
    this.authority = authority;
    this.headers = headers;
    this.bodyChunks = bodyChunks;
    this.recvBytes = recvBytes;
    this.clen = clen;
    this.recvWin = recvWin;
    this.recvConsumed = recvConsumed;
    Object.freeze(this);
  }
}

/**
 * Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
 * coordinator's verdict on a finished job (pooled for reuse), or exit.
 */
/** @typedef {{ tag: "AcrH2Conn__H2WkRun", sid: bigint, method: string, path: string, scheme: string, authority: string, headers: ReadonlyMap<string, string>, trailers: ReadonlyMap<string, string>, body: string } | { tag: "AcrH2Conn__H2WkPooled" } | { tag: "AcrH2Conn__H2WkStop" }} AcrH2Conn__H2WorkerMsg */
/** @param {bigint} sid @param {string} method @param {string} path @param {string} scheme @param {string} authority @param {ReadonlyMap<string, string>} headers @param {ReadonlyMap<string, string>} trailers @param {string} body @returns {AcrH2Conn__H2WorkerMsg} */
function AcrH2Conn__H2WkRun(sid, method, path, scheme, authority, headers, trailers, body) { return { tag: "AcrH2Conn__H2WkRun", sid, method, path, scheme, authority, headers, trailers, body }; }
/** @returns {AcrH2Conn__H2WorkerMsg} */
function AcrH2Conn__H2WkPooled() { return { tag: "AcrH2Conn__H2WkPooled" }; }
/** @returns {AcrH2Conn__H2WorkerMsg} */
function AcrH2Conn__H2WkStop() { return { tag: "AcrH2Conn__H2WkStop" }; }

/**
 * Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
 * H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
 * worker); H2SrvWorkerIdleExit asks to retire an idle worker.
 */
/** @typedef {{ tag: "AcrH2Conn__H2SrvInFrame", frame: H2frame } | { tag: "AcrH2Conn__H2SrvInErr", code: bigint, detail: string } | { tag: "AcrH2Conn__H2SrvInEof" } | { tag: "AcrH2Conn__H2SrvWriterEv", sid: bigint, kind: bigint } | { tag: "AcrH2Conn__H2SrvWriterEvs", evs: readonly bigint[] } | { tag: "AcrH2Conn__H2SrvCtlAck" } | { tag: "AcrH2Conn__H2SrvWorkerDone", sid: bigint, w: Pid<AcrH2Conn__H2WorkerMsg>, reuse: boolean } | { tag: "AcrH2Conn__H2SrvWorkerIdleExit", w: Pid<AcrH2Conn__H2WorkerMsg> } | { tag: "AcrH2Conn__H2SrvStopConn" }} AcrH2Conn__H2SrvCoordMsg */
/** @param {H2frame} frame @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvInFrame(frame) { return { tag: "AcrH2Conn__H2SrvInFrame", frame }; }
/** @param {bigint} code @param {string} detail @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvInErr(code, detail) { return { tag: "AcrH2Conn__H2SrvInErr", code, detail }; }
/** @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvInEof() { return { tag: "AcrH2Conn__H2SrvInEof" }; }
/** @param {bigint} sid @param {bigint} kind @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvWriterEv(sid, kind) { return { tag: "AcrH2Conn__H2SrvWriterEv", sid, kind }; }
/** @param {readonly bigint[]} evs @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvWriterEvs(evs) { return { tag: "AcrH2Conn__H2SrvWriterEvs", evs }; }
/** @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvCtlAck() { return { tag: "AcrH2Conn__H2SrvCtlAck" }; }
/** @param {bigint} sid @param {Pid<AcrH2Conn__H2WorkerMsg>} w @param {boolean} reuse @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvWorkerDone(sid, w, reuse) { return { tag: "AcrH2Conn__H2SrvWorkerDone", sid, w, reuse }; }
/** @param {Pid<AcrH2Conn__H2WorkerMsg>} w @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvWorkerIdleExit(w) { return { tag: "AcrH2Conn__H2SrvWorkerIdleExit", w }; }
/** @returns {AcrH2Conn__H2SrvCoordMsg} */
function AcrH2Conn__H2SrvStopConn() { return { tag: "AcrH2Conn__H2SrvStopConn" }; }

/**
 * Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
 * so a flood cannot grow the coordinator mailbox without limit.
 */
/** @typedef {{ tag: "AcrH2Conn__H2RdCredit", n: bigint } | { tag: "AcrH2Conn__H2RdStop" }} AcrH2Conn__H2ReaderMsg */
/** @param {bigint} n @returns {AcrH2Conn__H2ReaderMsg} */
function AcrH2Conn__H2RdCredit(n) { return { tag: "AcrH2Conn__H2RdCredit", n }; }
/** @returns {AcrH2Conn__H2ReaderMsg} */
function AcrH2Conn__H2RdStop() { return { tag: "AcrH2Conn__H2RdStop" }; }

/**
 * Complete server connection coordinator state; active maps a stream ID to a bit set
 * (1 = stream open until its response ends or it is reset, 2 = handler still running). buffered is
 * the total request-body bytes held across live streams (bounded by buf-max), ctl-pending counts
 * control replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames
 * received on this connection, and rd-consumed counts frames awaiting a reader credit refill.
 * workers maps each live monitored handler worker to its state (0 idle, sid > 0 running stream sid,
 * -sid still running stream sid after the client reset it, srv-retired-tag stopping), idle lists
 * the pooled idle workers, and wsid maps a running stream to its worker.
 */
class AcrH2Conn__H2SrvState {
  constructor(writer, reader, hpack, streams, active, contSid, contChunks, contEs, connWin, connConsumed, lastSid, peerInitWin, peerMaxFrame, peerHdrTbl, gotSettings, maxBody, maxStreams, buffered, bufMax, ctlPending, ctlRecv, rdConsumed, workers, idle, wsid, streamsOpened, rstRecv) {
    this.writer = writer;
    this.reader = reader;
    this.hpack = hpack;
    this.streams = streams;
    this.active = active;
    this.contSid = contSid;
    this.contChunks = contChunks;
    this.contEs = contEs;
    this.connWin = connWin;
    this.connConsumed = connConsumed;
    this.lastSid = lastSid;
    this.peerInitWin = peerInitWin;
    this.peerMaxFrame = peerMaxFrame;
    this.peerHdrTbl = peerHdrTbl;
    this.gotSettings = gotSettings;
    this.maxBody = maxBody;
    this.maxStreams = maxStreams;
    this.buffered = buffered;
    this.bufMax = bufMax;
    this.ctlPending = ctlPending;
    this.ctlRecv = ctlRecv;
    this.rdConsumed = rdConsumed;
    this.workers = workers;
    this.idle = idle;
    this.wsid = wsid;
    this.streamsOpened = streamsOpened;
    this.rstRecv = rstRecv;
    Object.freeze(this);
  }
}

/** Messages handled by the server manager / connection tracker actor. */
/** @typedef {{ tag: "AcrH2Conn__H2MgrAccept", cfd: bigint } | { tag: "AcrH2Conn__H2MgrAccepterDone" } | { tag: "AcrH2Conn__H2MgrConnDone", cpid: Pid<AcrH2Conn__H2SrvCoordMsg> } | { tag: "AcrH2Conn__H2MgrStop", replyTo: Pid<AcrH2Conn__H2SrvMgrReply> }} AcrH2Conn__H2SrvMgrMsg */
/** @param {bigint} cfd @returns {AcrH2Conn__H2SrvMgrMsg} */
function AcrH2Conn__H2MgrAccept(cfd) { return { tag: "AcrH2Conn__H2MgrAccept", cfd }; }
/** @returns {AcrH2Conn__H2SrvMgrMsg} */
function AcrH2Conn__H2MgrAccepterDone() { return { tag: "AcrH2Conn__H2MgrAccepterDone" }; }
/** @param {Pid<AcrH2Conn__H2SrvCoordMsg>} cpid @returns {AcrH2Conn__H2SrvMgrMsg} */
function AcrH2Conn__H2MgrConnDone(cpid) { return { tag: "AcrH2Conn__H2MgrConnDone", cpid }; }
/** @param {Pid<AcrH2Conn__H2SrvMgrReply>} replyTo @returns {AcrH2Conn__H2SrvMgrMsg} */
function AcrH2Conn__H2MgrStop(replyTo) { return { tag: "AcrH2Conn__H2MgrStop", replyTo }; }

/** Reply from the server manager confirming shutdown. */
/** @typedef {{ tag: "AcrH2Conn__H2MgrStopped", from: Pid<AcrH2Conn__H2SrvMgrMsg> }} AcrH2Conn__H2SrvMgrReply */
/** @param {Pid<AcrH2Conn__H2SrvMgrMsg>} from @returns {AcrH2Conn__H2SrvMgrReply} */
function AcrH2Conn__H2MgrStopped(from) { return { tag: "AcrH2Conn__H2MgrStopped", from }; }

/** Stop request for the server accept loop actor. */
/** @typedef {{ tag: "AcrH2Conn__H2AcceptStop" }} AcrH2Conn__H2AcceptMsg */
/** @returns {AcrH2Conn__H2AcceptMsg} */
function AcrH2Conn__H2AcceptStop() { return { tag: "AcrH2Conn__H2AcceptStop" }; }

/** Result of reading exact byte count from a transport with leftover cursor (rest, off). */
/** @typedef {{ tag: "AcrH2Conn__H2ExactOk", data: string, rest: string, off: bigint } | { tag: "AcrH2Conn__H2ExactEof" }} AcrH2Conn__H2ExactRes */
/** @param {string} data @param {string} rest @param {bigint} off @returns {AcrH2Conn__H2ExactRes} */
function AcrH2Conn__H2ExactOk(data, rest, off) { return { tag: "AcrH2Conn__H2ExactOk", data, rest, off }; }
/** @returns {AcrH2Conn__H2ExactRes} */
function AcrH2Conn__H2ExactEof() { return { tag: "AcrH2Conn__H2ExactEof" }; }

/**
 * Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
 * and clen is the declared content-length or -1.
 */
class AcrH2Conn__H2ParsedHeaders {
  constructor(err, method, path, scheme, authority, status, headers, clen) {
    this.err = err;
    this.method = method;
    this.path = path;
    this.scheme = scheme;
    this.authority = authority;
    this.status = status;
    this.headers = headers;
    this.clen = clen;
    Object.freeze(this);
  }
}

/** Result of reading one full validated frame from a transport with leftover cursor (rest, off). */
class AcrH2Conn__ReadFrameRes {
  constructor(tag, frame, errCode, errDetail, rest, off) {
    this.tag = tag;
    this.frame = frame;
    this.errCode = errCode;
    this.errDetail = errDetail;
    this.rest = rest;
    this.off = off;
    Object.freeze(this);
  }
}

/** Frames a coordinator consumes before granting the reader another batch of credit. */
/** @returns {bigint} */
function acr_h2_conn__readerRefill() {
  return 32n;
}

/** Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names. */
// local
/** @param {bigint} c @returns {boolean} */
function acr_h2_conn__lowerTcharP(c) {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
      (
        al_bool((c === 45n)) ||
        (
          al_bool((c === 95n)) ||
          (
            al_bool((c === 46n)) ||
            (
              al_bool((c === 33n)) ||
              (
                al_bool((c === 35n)) ||
                (
                  al_bool((c === 36n)) ||
                  (
                    al_bool((c === 37n)) ||
                    (
                      al_bool((c === 38n)) ||
                      (
                        al_bool((c === 39n)) ||
                        (
                          al_bool((c === 42n)) ||
                          (
                            al_bool((c === 43n)) ||
                            (
                              al_bool((c === 94n)) ||
                              (al_bool((c === 96n)) || (al_bool((c === 124n)) || al_bool((c === 126n))))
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
    )
  );
}

/** Return t when c is any RFC 9110 tchar byte (including uppercase ASCII letters for :method). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_h2_conn__tokenByteP(c) {
  return (((c >= 65n) && (c <= 90n)) ? true : acr_h2_conn__lowerTcharP(c));
}

/** Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_h2_conn__hdrNameOkLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(acr_h2_conn__lowerTcharP(al_at(s, i)))) {
    return acr_h2_conn__hdrNameOkLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix. */
// local
/** @param {string} name @returns {boolean} */
function acr_h2_conn__hdrNameOk(name) {
  const n = al_len(name);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(name, 0n) === 58n)) {
    return ((n > 1n) ? acr_h2_conn__hdrNameOkLoop(name, 1n, n) : null);
  } else {
    return acr_h2_conn__hdrNameOkLoop(name, 0n, n);
  }
}

/** Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_h2_conn__hdrValueOkLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c === 9n) || ((c >= 32n) && (c <= 126n)) || (c >= 128n))) {
      return acr_h2_conn__hdrValueOkLoop(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Return t when s[i..n) consists solely of RFC 9110 token bytes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_h2_conn__tokenOkLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    return (
      al_truthy(acr_h2_conn__tokenByteP(al_at(s, i)))
        ? acr_h2_conn__tokenOkLoop(s, al_wrap((i + 1n)), n)
        : null
    );
  }
}

/** Return t when s is a non-empty RFC 9110 token (for :method). */
// local
/** @param {string} s @returns {boolean} */
function acr_h2_conn__tokenOk(s) {
  return ((al_len(s) > 0n) ? acr_h2_conn__tokenOkLoop(s, 0n, al_len(s)) : null);
}

/** Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_h2_conn__schemeTailOk(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((((c >= 65n) && (c <= 90n)) ||
      ((c >= 97n) && (c <= 122n)) ||
      ((c >= 48n) && (c <= 57n)) ||
      (c === 43n) ||
      (c === 45n) ||
      (c === 46n))) {
      return acr_h2_conn__schemeTailOk(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )). */
// local
/** @param {string} s @returns {boolean} */
function acr_h2_conn__schemeOk(s) {
  const n = al_len(s);
  return (
    (n > 0n)
      ? (
        al_truthy((() => {
          const c0 = al_at(s, 0n);
          return (
            (al_bool((c0 >= 65n)) && al_bool((c0 <= 90n))) ||
            (al_bool((c0 >= 97n)) && al_bool((c0 <= 122n)))
          );
        })())
          ? acr_h2_conn__schemeTailOk(s, 1n, n)
          : null
      )
      : null
  );
}

/** Return t when s[i..n) contains no SP or HTAB bytes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_h2_conn__noWsLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 9n))) {
      return null;
    } else {
      return acr_h2_conn__noWsLoop(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]). */
// local
/** @param {string} s @returns {boolean} */
function acr_h2_conn__authorityOk(s) {
  return ((al_len(s) > 0n) ? h1x.validHostValueP(s) : null);
}

/** Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT). */
// local
/** @param {string} a @returns {boolean} */
function acr_h2_conn__hasPortP(a) {
  const n = al_len(a);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(a, 0n) === 91n)) {
    const rb = bytesFindByte(a, 1n, 93n);
    return (
      al_bool((rb > 1n)) &&
      (al_bool((al_wrap((rb + 2n)) < n)) && al_bool((al_at(a, al_wrap((rb + 1n))) === 58n)))
    );
  } else {
    return al_bool((bytesFindByte(a, 0n, 58n) > 0n));
  }
}

/** Return t for message-framing/routing fields forbidden in trailers (RFC 9110 Section 6.5.1). */
// local
/** @param {string} k @returns {boolean} */
function acr_h2_conn__forbiddenTrailerP(k) {
  return (al_equal(k, "content-length") || (al_equal(k, "host") || al_equal(k, "te")));
}

/** Case-insensitive ASCII byte equality over equal-length strings a and b from index i. */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_h2_conn__asciiCiEqLoop(a, b, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    const la = (((ca >= 65n) && (ca <= 90n)) ? al_wrap((ca + 32n)) : ca);
    const lb = (((cb >= 65n) && (cb <= 90n)) ? al_wrap((cb + 32n)) : cb);
    if ((la === lb)) {
      return acr_h2_conn__asciiCiEqLoop(a, b, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Return t when a and b match under ASCII case-insensitive equality. */
// local
/** @param {string} a @param {string} b @returns {boolean} */
function acr_h2_conn__asciiCiEq(a, b) {
  return ((al_len(a) === al_len(b)) ? acr_h2_conn__asciiCiEqLoop(a, b, 0n, al_len(a)) : null);
}

/** Return t when scheme is "http" or "https" (ASCII case-insensitive). */
// local
/** @param {string} scheme @returns {boolean} */
function acr_h2_conn__httpSchemeP(scheme) {
  return al_or(acr_h2_conn__asciiCiEq(scheme, "http"), () => acr_h2_conn__asciiCiEq(scheme, "https"));
}

/** Return t for space or horizontal tab. */
// local
/** @param {bigint} c @returns {boolean} */
function acr_h2_conn__hdrWsP(c) {
  return (al_bool((c === 32n)) || al_bool((c === 9n)));
}

/** Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace. */
// local
/** @param {string} v @returns {boolean} */
function acr_h2_conn__hdrValueOk(v) {
  const n = al_len(v);
  if ((n === 0n)) {
    return true;
  } else {
    return (
      (!(al_truthy(acr_h2_conn__hdrWsP(al_at(v, 0n)))))
        ? (
          (!(al_truthy(acr_h2_conn__hdrWsP(al_at(v, al_wrap((n - 1n)))))))
            ? acr_h2_conn__hdrValueOkLoop(v, 0n, n)
            : null
        )
        : null
    );
  }
}

/** Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2. */
// local
/** @param {string} k @returns {boolean} */
function acr_h2_conn__connSpecificHdrP(k) {
  return (
    al_equal(k, "connection") ||
    (
      al_equal(k, "transfer-encoding") ||
      (al_equal(k, "keep-alive") || (al_equal(k, "proxy-connection") || al_equal(k, "upgrade")))
    )
  );
}

/** Parse a 3-digit :status value into 100..599, or -1 when malformed. */
// local
/** @param {string} v @returns {bigint} */
function acr_h2_conn__parseStatus(v) {
  if ((!(al_len(v) === 3n))) {
    return -1n;
  } else {
    const n = parseDec(v);
    if (((n >= 100n) && (n <= 599n))) {
      return n;
    } else {
      return -1n;
    }
  }
}

/**
 * Separator for a repeated regular field: cookie joins with "; " (RFC 9113 Section 8.2.3), set-cookie
 * joins with LF (never valid inside a value, so the split is lossless), and others join with ", ".
 */
// local
/** @param {string} k @returns {string} */
function acr_h2_conn__hdrJoinSep(k) {
  if (al_equal(k, "cookie")) {
    return "; ";
  } else if (al_equal(k, "set-cookie")) {
    return "\n";
  } else {
    return ", ";
  }
}

/** Record one regular field value, newest first, so repeated fields are joined once (linear time). */
// local
/** @param {ReadonlyMap<string, readonly string[]>} frags @param {string} k @param {string} v @returns {ReadonlyMap<string, readonly string[]>} */
function acr_h2_conn__hdrFragAdd(frags, k, v) {
  return mapPut(frags, k, cons(v, (frags.has(k) ? (frags.get(k) ?? null) : null)));
}

/** Join each field's collected values once with its separator into the regular header map. */
// local
/** @param {ReadonlyMap<string, readonly string[]>} frags @param {readonly string[]} keys @param {ReadonlyMap<string, string>} hdrs @returns {ReadonlyMap<string, string>} */
function acr_h2_conn__hdrJoinFrags(frags, keys, hdrs) {
  if ((keys === null)) {
    return hdrs;
  } else {
    const k = head(keys);
    return acr_h2_conn__hdrJoinFrags(frags, tail(keys), mapPut(hdrs, k, stringJoin(reverse((frags.get(k) ?? null)), acr_h2_conn__hdrJoinSep(k))));
  }
}

/** Return ph marked malformed with detail. */
// local
/** @param {AcrH2Conn__H2ParsedHeaders} ph @param {string} detail @returns {AcrH2Conn__H2ParsedHeaders} */
function acr_h2_conn__phFail(ph, detail) {
  return acr_h2_conn__h2parsedheadersWithErr(ph, detail);
}

/** Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only). */
// local
/** @param {AcrH2Conn__H2ParsedHeaders} ph @param {string} k @param {string} v @returns {AcrH2Conn__H2ParsedHeaders} */
function acr_h2_conn__phSetReqPseudo(ph, k, v) {
  if (al_equal(k, ":method")) {
    if (al_truthy(acr_h2_conn__tokenOk(v))) {
      return acr_h2_conn__h2parsedheadersWithMethod(ph, v);
    } else {
      return acr_h2_conn__phFail(ph, "invalid :method");
    }
  } else if (al_equal(k, ":path")) {
    if (((al_len(v) > 0n) && al_truthy(acr_h2_conn__noWsLoop(v, 0n, al_len(v))))) {
      return acr_h2_conn__h2parsedheadersWithPath(ph, v);
    } else {
      return acr_h2_conn__phFail(ph, "invalid :path");
    }
  } else if (al_equal(k, ":scheme")) {
    if (al_truthy(acr_h2_conn__schemeOk(v))) {
      return acr_h2_conn__h2parsedheadersWithScheme(ph, v);
    } else {
      return acr_h2_conn__phFail(ph, "invalid :scheme");
    }
  } else if (al_equal(k, ":authority")) {
    if (al_truthy(acr_h2_conn__authorityOk(v))) {
      return acr_h2_conn__h2parsedheadersWithAuthority(ph, v);
    } else {
      return acr_h2_conn__phFail(ph, "invalid :authority");
    }
  } else {
    return acr_h2_conn__phFail(ph, ("unknown request pseudo-header " + k));
  }
}

/** Record one content-length field, rejecting malformed or conflicting duplicates. */
// local
/** @param {AcrH2Conn__H2ParsedHeaders} ph @param {string} v @returns {AcrH2Conn__H2ParsedHeaders} */
function acr_h2_conn__phAddClen(ph, v) {
  const n = parseDec(v);
  const old = acr_h2_conn__h2parsedheadersClen(ph);
  if ((n < 0n)) {
    return acr_h2_conn__phFail(ph, "invalid content-length");
  } else if (((old >= 0n) && (!(old === n)))) {
    return acr_h2_conn__phFail(ph, "conflicting content-length");
  } else if ((old >= 0n)) {
    return ph;
  } else {
    return acr_h2_conn__h2parsedheadersWithHeaders(
      acr_h2_conn__h2parsedheadersWithClen(ph, n),
      mapPut(acr_h2_conn__h2parsedheadersHeaders(ph), "content-length", v)
    );
  }
}

/** Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers). */
// local
/** @param {readonly [string, string][]} pairs @param {bigint} mode @param {boolean} seenReg @param {ReadonlyMap<string, boolean>} seen @param {AcrH2Conn__H2ParsedHeaders} ph @param {ReadonlyMap<string, readonly string[]>} frags @returns {AcrH2Conn__H2ParsedHeaders} */
function acr_h2_conn__parseHdrLoop(pairs, mode, seenReg, seen, ph, frags) {
  if ((!(al_equal(acr_h2_conn__h2parsedheadersErr(ph), "")))) {
    return ph;
  } else if ((pairs === null)) {
    return acr_h2_conn__finishParsedHeaders(acr_h2_conn__h2parsedheadersWithHeaders(
      ph,
      acr_h2_conn__hdrJoinFrags(frags, mapKeys(frags), acr_h2_conn__h2parsedheadersHeaders(ph))
    ), mode, seen);
  } else {
    const k = head(head(pairs));
    const v = tail(head(pairs));
    const rest = tail(pairs);
    if ((!al_truthy(acr_h2_conn__hdrNameOk(k)))) {
      return acr_h2_conn__phFail(ph, "invalid header field name");
    } else if ((!al_truthy(acr_h2_conn__hdrValueOk(v)))) {
      return acr_h2_conn__phFail(ph, ("invalid header field value for " + k));
    } else if ((al_at(k, 0n) === 58n)) {
      if (al_truthy(seenReg)) {
        return acr_h2_conn__phFail(ph, "pseudo-header after regular header");
      } else if ((mode === 2n)) {
        return acr_h2_conn__phFail(ph, "pseudo-header in trailers");
      } else if (seen.has(k)) {
        return acr_h2_conn__phFail(ph, ("duplicate pseudo-header " + k));
      } else if ((mode === 1n)) {
        if (al_equal(k, ":status")) {
          return acr_h2_conn__parseHdrLoop(rest, mode, null, mapPut(seen, k, true), acr_h2_conn__h2parsedheadersWithStatus(ph, acr_h2_conn__parseStatus(v)), frags);
        } else {
          return acr_h2_conn__phFail(ph, ("unknown response pseudo-header " + k));
        }
      } else {
        return acr_h2_conn__parseHdrLoop(rest, mode, null, mapPut(seen, k, true), acr_h2_conn__phSetReqPseudo(ph, k, v), frags);
      }
    } else if (al_truthy(acr_h2_conn__connSpecificHdrP(k))) {
      return acr_h2_conn__phFail(ph, ("connection-specific header " + k));
    } else if (((mode === 2n) && al_truthy(acr_h2_conn__forbiddenTrailerP(k)))) {
      return acr_h2_conn__phFail(ph, ("forbidden trailer header " + k));
    } else if (al_equal(k, "te")) {
      if (((!(al_equal(v, "trailers"))) || frags.has("te"))) {
        return acr_h2_conn__phFail(ph, "TE other than single trailers");
      } else {
        return acr_h2_conn__parseHdrLoop(rest, mode, true, seen, ph, acr_h2_conn__hdrFragAdd(frags, k, v));
      }
    } else if (((mode === 0n) && al_equal(k, "host"))) {
      if ((frags.has("host") || (!al_truthy(acr_h2_conn__authorityOk(v))))) {
        return acr_h2_conn__phFail(ph, "duplicate or invalid host header");
      } else {
        return acr_h2_conn__parseHdrLoop(rest, mode, true, seen, ph, acr_h2_conn__hdrFragAdd(frags, k, v));
      }
    } else if (al_equal(k, "content-length")) {
      return acr_h2_conn__parseHdrLoop(rest, mode, true, seen, acr_h2_conn__phAddClen(ph, v), frags);
    } else {
      return acr_h2_conn__parseHdrLoop(rest, mode, true, seen, ph, acr_h2_conn__hdrFragAdd(frags, k, v));
    }
  }
}

/** Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed. */
// local
/** @param {AcrH2Conn__H2ParsedHeaders} ph @param {bigint} mode @param {ReadonlyMap<string, boolean>} seen @returns {AcrH2Conn__H2ParsedHeaders} */
function acr_h2_conn__finishParsedHeaders(ph, mode, seen) {
  const method = acr_h2_conn__h2parsedheadersMethod(ph);
  const path = acr_h2_conn__h2parsedheadersPath(ph);
  const scheme = acr_h2_conn__h2parsedheadersScheme(ph);
  const auth = acr_h2_conn__h2parsedheadersAuthority(ph);
  const hdrs = acr_h2_conn__h2parsedheadersHeaders(ph);
  const hostV = (hdrs.has("host") ? (hdrs.get("host") ?? null) : "");
  if ((mode === 1n)) {
    const st = acr_h2_conn__h2parsedheadersStatus(ph);
    if ((st < 100n)) {
      return acr_h2_conn__phFail(ph, "missing or invalid :status");
    } else if ((st === 101n)) {
      return acr_h2_conn__phFail(ph, ":status 101 is not allowed in HTTP/2");
    } else if (((acr_h2_conn__h2parsedheadersClen(ph) >= 0n) && ((st < 200n) || (st === 204n)))) {
      return acr_h2_conn__phFail(ph, "content-length forbidden on 1xx/204 response");
    } else {
      return ph;
    }
  } else if ((mode === 2n)) {
    return ph;
  } else if (((!seen.has(":method")) || (al_len(method) === 0n))) {
    return acr_h2_conn__phFail(ph, "missing :method");
  } else if ((seen.has(":authority") &&
    hdrs.has("host") &&
    (!(al_truthy(acr_h2_conn__asciiCiEq(auth, hostV)))))) {
    return acr_h2_conn__phFail(ph, "conflicting :authority and host");
  } else if (al_equal(method, "CONNECT")) {
    if ((seen.has(":scheme") || seen.has(":path") || (!al_truthy(acr_h2_conn__hasPortP(auth))))) {
      return acr_h2_conn__phFail(ph, "malformed CONNECT request");
    } else {
      return ph;
    }
  } else if (((!seen.has(":scheme")) || (!seen.has(":path")))) {
    return acr_h2_conn__phFail(ph, "missing :scheme or :path");
  } else if (((al_len(path) === 0n) || (al_len(scheme) === 0n))) {
    return acr_h2_conn__phFail(ph, "empty :path or :scheme");
  } else if ((al_truthy(acr_h2_conn__httpSchemeP(scheme)) &&
    (!((al_at(path, 0n) === 47n) || (al_equal(method, "OPTIONS") && al_equal(path, "*")))))) {
    return acr_h2_conn__phFail(ph, "invalid :path form for http/https");
  } else {
    return ph;
  }
}

/** Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers). */
/** @param {readonly [string, string][]} pairs @param {bigint} mode @returns {AcrH2Conn__H2ParsedHeaders} */
function acr_h2_conn__parseHeaderBlock(pairs, mode) {
  return acr_h2_conn__parseHdrLoop(pairs, mode, null, new Map(), acr_h2_conn__makeH2parsedheaders("", "", "", "", "", -1n, new Map(), -1n), new Map());
}

/** Split s on LF bytes from i into a reversed list of pieces. */
// local
/** @param {string} s @param {bigint} i @param {bigint} start @param {bigint} n @param {readonly string[]} acc @returns {readonly string[]} */
function acr_h2_conn__splitLfLoop(s, i, start, n, acc) {
  if ((i >= n)) {
    return cons(al_sub(s, start, n), acc);
  } else if ((al_at(s, i) === 10n)) {
    return acr_h2_conn__splitLfLoop(s, al_wrap((i + 1n)), al_wrap((i + 1n)), n, cons(al_sub(s, start, i), acc));
  } else {
    return acr_h2_conn__splitLfLoop(s, al_wrap((i + 1n)), start, n, acc);
  }
}

/** Append (name . value) pairs for each valid value piece onto acc (reversed order). */
// local
/** @param {string} name @param {readonly string[]} vals @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_h2_conn__pushHdrValues(name, vals, acc) {
  if ((vals === null)) {
    return acc;
  } else {
    return acr_h2_conn__pushHdrValues(name, tail(vals), (al_truthy(acr_h2_conn__hdrValueOk(head(vals))) ? cons(cons(name, head(vals)), acc) : acc));
  }
}

/**
 * Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
 * pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
 * values containing NUL/CR/LF are dropped so handlers can never inject header lines.
 */
/** @param {ReadonlyMap<string, string>} m @param {readonly string[]} keys @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_h2_conn__mapToHeaderPairs(m, keys, acc) {
  if ((keys === null)) {
    return reverse(acc);
  } else {
    const k = head(keys);
    const kl = stringDowncase(k);
    const v = (m.get(k) ?? null);
    if (((!al_truthy(acr_h2_conn__hdrNameOk(kl))) ||
      (al_at(kl, 0n) === 58n) ||
      al_truthy(acr_h2_conn__connSpecificHdrP(kl)) ||
      (al_equal(kl, "te") && (!(al_equal(v, "trailers")))))) {
      return acr_h2_conn__mapToHeaderPairs(m, tail(keys), acc);
    } else if (al_equal(kl, "set-cookie")) {
      return acr_h2_conn__mapToHeaderPairs(m, tail(keys), acr_h2_conn__pushHdrValues(kl, reverse(acr_h2_conn__splitLfLoop(v, 0n, 0n, al_len(v), null)), acc));
    } else {
      return acr_h2_conn__mapToHeaderPairs(m, tail(keys), acr_h2_conn__pushHdrValues(kl, [v], acc));
    }
  }
}

/** Remove all pending outbound DATA entries belonging to stream sid. */
/** @param {readonly AcrH2Conn__H2PendingData[]} xs @param {bigint} sid @param {readonly AcrH2Conn__H2PendingData[]} acc @returns {readonly AcrH2Conn__H2PendingData[]} */
function acr_h2_conn__dropPendingStream(xs, sid, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const p = head(xs);
    if ((acr_h2_conn__h2pendingdataSid(p) === sid)) {
      return acr_h2_conn__dropPendingStream(tail(xs), sid, acc);
    } else {
      return acr_h2_conn__dropPendingStream(tail(xs), sid, cons(p, acc));
    }
  }
}

/** Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes. */
/** @param {ReadonlyMap<bigint, bigint>} swins @param {readonly bigint[]} ks @param {bigint} delta @returns {ReadonlyMap<bigint, bigint>} */
function acr_h2_conn__adjustStreamWins(swins, ks, delta) {
  if ((ks === null)) {
    return swins;
  } else {
    const sid = head(ks);
    return acr_h2_conn__adjustStreamWins(mapPut(swins, sid, al_wrap(((swins.get(sid) ?? null) + delta))), tail(ks), delta);
  }
}

/** Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2). */
/** @param {ReadonlyMap<bigint, bigint>} swins @param {readonly bigint[]} ks @returns {boolean} */
function acr_h2_conn__streamWinsOverflowP(swins, ks) {
  if ((ks === null)) {
    return null;
  } else if (((swins.get(head(ks)) ?? null) > 2147483647n)) {
    return true;
  } else {
    return acr_h2_conn__streamWinsOverflowP(swins, tail(ks));
  }
}

/** Reply to an optional shutdown waiter. */
/** @param {(Pid<AcrH2Conn__H2WriterAck> | null)} replyTo @caps !actors @returns {boolean} */
function acr_h2_conn__writerAck(replyTo) {
  if ((!(replyTo === null))) {
    send(replyTo, AcrH2Conn__H2WDone(self()));
  }
  return true;
}

/** Reply with confirmed GOAWAY flush and transport close status to an optional waiter. */
/** @param {(Pid<AcrH2Conn__H2WriterAck> | null)} replyTo @param {boolean} ok @caps !actors @returns {boolean} */
function acr_h2_conn__writerAckClose(replyTo, ok) {
  if ((!(replyTo === null))) {
    send(replyTo, AcrH2Conn__H2WCloseResult(self(), ok));
  }
  return true;
}

/** Fresh empty writer output batch. */
/** @returns {AcrH2Conn__H2OutBuf} */
function acr_h2_conn__outbufNew() {
  return acr_h2_conn__makeH2outbuf(null, 0n, 0n, null);
}

/** Append one encoded frame to the batch, keeping wire order. */
/** @param {AcrH2Conn__H2OutBuf} ob @param {string} wire @returns {AcrH2Conn__H2OutBuf} */
function acr_h2_conn__outbufPush(ob, wire) {
  return acr_h2_conn__makeH2outbuf(
    cons(wire, acr_h2_conn__h2outbufChunks(ob)),
    al_wrap((acr_h2_conn__h2outbufBytes(ob) + al_len(wire))),
    al_wrap((acr_h2_conn__h2outbufFrames(ob) + 1n)),
    acr_h2_conn__h2outbufEvs(ob)
  );
}

/** Defer one coordinator event until the bytes buffered so far have been flushed. */
/** @param {AcrH2Conn__H2OutBuf} ob @param {bigint} ev @returns {AcrH2Conn__H2OutBuf} */
function acr_h2_conn__outbufDefer(ob, ev) {
  return acr_h2_conn__h2outbufWithEvs(ob, cons(ev, acr_h2_conn__h2outbufEvs(ob)));
}

/** Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver. */
/** @param {AcrH2Conn__H2OutBuf} ob @returns {AcrH2Conn__H2OutBuf} */
function acr_h2_conn__outbufDropBytes(ob) {
  return acr_h2_conn__makeH2outbuf(null, 0n, 0n, acr_h2_conn__h2outbufEvs(ob));
}

/** Concatenate the batch into the single byte string handed to one transport write. */
/** @param {AcrH2Conn__H2OutBuf} ob @returns {string} */
function acr_h2_conn__outbufWire(ob) {
  const cs = acr_h2_conn__h2outbufChunks(ob);
  if (((!(cs === null)) && (tail(cs) === null))) {
    return head(cs);
  } else {
    return bytesConcat(reverse(cs));
  }
}

/** Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame). */
/** @param {AcrH2Conn__H2OutBuf} ob @param {bigint} n @param {bigint} cap @returns {boolean} */
function acr_h2_conn__outbufFitsP(ob, n, cap) {
  const cur = acr_h2_conn__h2outbufBytes(ob);
  return (
    al_bool((cur === 0n)) ||
    (al_bool((n >= 0n)) && (al_bool((cur <= cap)) && al_bool((n <= al_wrap((cap - cur))))))
  );
}

/** Return t when the batch reached its byte cap or 64 frames and must be flushed now. */
/** @param {AcrH2Conn__H2OutBuf} ob @param {bigint} cap @returns {boolean} */
function acr_h2_conn__outbufFullP(ob, cap) {
  return (
    al_bool((acr_h2_conn__h2outbufBytes(ob) >= cap)) ||
    al_bool((acr_h2_conn__h2outbufFrames(ob) >= 64n))
  );
}

/**
 * Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
 * least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
 * otherwise size a fresh cap-sized frame that flushes the batch first.
 */
/** @param {AcrH2Conn__H2OutBuf} ob @param {bigint} cap @param {bigint} rem @returns {bigint} */
function acr_h2_conn__outbufDataLimit(ob, cap, rem) {
  const fill = al_wrap((al_wrap((cap - acr_h2_conn__h2outbufBytes(ob))) - 9n));
  if (((fill >= rem) || (fill >= 1024n))) {
    return fill;
  } else {
    return al_wrap((cap - 9n));
  }
}

/** Return t when nothing is buffered and no event awaits a flush. */
/** @param {AcrH2Conn__H2OutBuf} ob @returns {boolean} */
function acr_h2_conn__outbufIdleP(ob) {
  return (
    al_bool((acr_h2_conn__h2outbufChunks(ob) === null)) &&
    al_bool((acr_h2_conn__h2outbufEvs(ob) === null))
  );
}

/**
 * Block until the coordinator grants more read credit, returning -1 once it tells this reader to
 * stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
 * connection; the timeout is only a last resort for a coordinator that died without one.
 */
/** @param {bigint} credits @caps !actors @returns {bigint} */
function acr_h2_conn__readerAwaitCredit(credits) {
  if ((credits > 0n)) {
    return credits;
  } else {
    const __xar_msg = recvTimeout(30000n); // recv-match
    if (__xar_msg === null) {
      return 1n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2RdCredit")) {
        const n = __xar_m.n;
        return al_wrap((credits + n));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2RdStop")) {
        return -1n;
      }
      return null;
    }
  }
}

/** Sum the byte lengths of a list of header block fragments. */
// local
/** @param {readonly string[]} xs @param {bigint} acc @returns {bigint} */
function acr_h2_conn__chunksTotalLen(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_h2_conn__chunksTotalLen(tail(xs), al_wrap((acc + al_len(head(xs)))));
  }
}

/**
 * Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
 * bound that stops CONTINUATION floods from growing memory without limit.
 */
/** @param {readonly string[]} chunks @returns {boolean} */
function acr_h2_conn__headerBlockTooBig(chunks) {
  return (
    al_bool((al_len(chunks) > 64n)) ||
    al_bool((acr_h2_conn__chunksTotalLen(chunks, 0n) > 262144n))
  );
}

/** Set bit in the active-stream bit set for sid. */
/** @param {ReadonlyMap<bigint, bigint>} act @param {bigint} sid @param {bigint} bit @returns {ReadonlyMap<bigint, bigint>} */
function acr_h2_conn__activeSet(act, sid, bit) {
  return mapPut(act, sid, (al_map_get_or(act, sid, 0n) | bit));
}

/** Clear bit for sid, dropping the entry once neither the stream nor its handler is live. */
/** @param {ReadonlyMap<bigint, bigint>} act @param {bigint} sid @param {bigint} bit @returns {ReadonlyMap<bigint, bigint>} */
function acr_h2_conn__activeClear(act, sid, bit) {
  if ((!act.has(sid))) {
    return act;
  } else {
    const nv = ((act.get(sid) ?? null) & al_wrap((3n - bit)));
    if ((nv === 0n)) {
      return mapDel(act, sid);
    } else {
      return mapPut(act, sid, nv);
    }
  }
}

/** Return t when sid names a stream the client has not opened yet (or an even server-push ID). */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @returns {boolean} */
function acr_h2_conn__srvIdleP(ss, sid) {
  return (al_bool(((sid & 1n) === 0n)) || al_bool((sid > acr_h2_conn__h2srvstateLastSid(ss))));
}

/**
 * Tell this connection's reader to exit, so a reader parked on credit never outlives its
 * coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
 */
/** @param {AcrH2Conn__H2SrvState} ss @caps !actors @returns {boolean} */
function acr_h2_conn__srvWakeReader(ss) {
  send(acr_h2_conn__h2srvstateReader(ss), AcrH2Conn__H2RdStop());
  return true;
}

/** Send a connection error GOAWAY and end the coordinator (nil result). */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} code @param {string} detail @caps !actors @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvGoaway(ss, code, detail) {
  send(
    acr_h2_conn__h2srvstateWriter(ss),
    AcrH2Conn__H2WGoAwayAndClose(acr_h2_conn__h2srvstateLastSid(ss), code, detail, null)
  );
  acr_h2_conn__srvWakeReader(ss);
  return null;
}

/** Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget. */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvDropStream(ss, sid) {
  const streams = acr_h2_conn__h2srvstateStreams(ss);
  if ((!streams.has(sid))) {
    return ss;
  } else {
    return acr_h2_conn__h2srvstateWithStreams(
      acr_h2_conn__h2srvstateWithBuffered(
        ss,
        fxMax(
          0n,
          al_wrap((acr_h2_conn__h2srvstateBuffered(ss) - acr_h2_conn__h2srvstreamRecvBytes((streams.get(sid) ?? null))))
        )
      ),
      mapDel(streams, sid)
    );
  }
}

/**
 * Discard incoming frames, keeping the reader credited, until deadline-ns. A socket closed while the
 * peer still has frames in flight is reset, which would discard the GOAWAY the peer must read, so a
 * flooding peer is drained briefly (and its frames thrown away) before the connection goes down.
 */
// local
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} deadlineNs @caps (!io !actors) @returns {boolean} */
function acr_h2_conn__srvLingerDrain(ss, deadlineNs) {
  const rem = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
  if ((rem <= 0n)) {
    return true;
  } else {
    const __xar_msg = recvTimeout(rem); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2SrvInFrame")) {
        const _f = __xar_m.frame;
        send(acr_h2_conn__h2srvstateReader(ss), AcrH2Conn__H2RdCredit(1n));
        return acr_h2_conn__srvLingerDrain(ss, deadlineNs);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2SrvInEof")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2SrvInErr")) {
        const _code = __xar_m.code;
        const _detail = __xar_m.detail;
        return true;
      }
      return null;
    }
  }
}

/**
 * Answer an excessive-load peer with GOAWAY ENHANCE_YOUR_CALM, let it drain for a grace period so it
 * actually receives that frame, then close. Ends the coordinator (nil result).
 */
// local
/** @param {AcrH2Conn__H2SrvState} ss @param {string} detail @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvGoawayCalm(ss, detail) {
  send(
    acr_h2_conn__h2srvstateWriter(ss),
    AcrH2Conn__H2WGoAway(acr_h2_conn__h2srvstateLastSid(ss), 11n, detail)
  );
  acr_h2_conn__srvLingerDrain(ss, al_wrap((sysTimeNs() + 300000000n)));
  send(acr_h2_conn__h2srvstateWriter(ss), AcrH2Conn__H2WStop(null));
  acr_h2_conn__srvWakeReader(ss);
  return null;
}

/**
 * Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
 * replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
 * the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
 * connection instead of queueing replies without bound.
 */
// local
/** @param {AcrH2Conn__H2SrvState} ss @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvCtlReserve(ss) {
  const nrecv = al_wrap((acr_h2_conn__h2srvstateCtlRecv(ss) + 1n));
  if (((acr_h2_conn__h2srvstateCtlPending(ss) >= acrH2MaxPendingCtl()) ||
    (nrecv > acrH2MaxCtlFrames()))) {
    return acr_h2_conn__srvGoawayCalm(ss, "control frame flood");
  } else {
    return acr_h2_conn__h2srvstateWithCtlRecv(
      acr_h2_conn__h2srvstateWithCtlPending(ss, al_wrap((acr_h2_conn__h2srvstateCtlPending(ss) + 1n))),
      nrecv
    );
  }
}

/** Queue one reserved control reply for the writer. */
// local
/** @param {AcrH2Conn__H2SrvState} ss @param {string} wire @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvCtlEmit(ss, wire) {
  send(acr_h2_conn__h2srvstateWriter(ss), AcrH2Conn__H2WSendCtl(wire));
  return ss;
}

/** Reserve credit for one control reply and queue it. */
/** @param {AcrH2Conn__H2SrvState} ss @param {string} wire @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvSendCtl(ss, wire) {
  const res = acr_h2_conn__srvCtlReserve(ss);
  if ((res === null)) {
    return null;
  } else {
    return acr_h2_conn__srvCtlEmit(res, wire);
  }
}

/**
 * Count one consumed frame and refill the reader's credit window in batches, bounding how far the
 * reader may run ahead of this coordinator.
 */
/** @param {AcrH2Conn__H2SrvState} ss @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvGrantCredit(ss) {
  const n = al_wrap((acr_h2_conn__h2srvstateRdConsumed(ss) + 1n));
  if ((n < acr_h2_conn__readerRefill())) {
    return acr_h2_conn__h2srvstateWithRdConsumed(ss, n);
  } else {
    send(acr_h2_conn__h2srvstateReader(ss), AcrH2Conn__H2RdCredit(n));
    return acr_h2_conn__h2srvstateWithRdConsumed(ss, 0n);
  }
}

/** Reset stream sid with err-code and drop its receive state and open bit. */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @param {bigint} errCode @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvResetStream(ss, sid, errCode) {
  send(acr_h2_conn__h2srvstateWriter(ss), AcrH2Conn__H2WCancelAndReset(sid, errCode));
  return acr_h2_conn__h2srvstateWithActive(
    acr_h2_conn__srvDropStream(ss, sid),
    acr_h2_conn__activeClear(acr_h2_conn__h2srvstateActive(ss), sid, 1n)
  );
}

/** True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000). */
// local
/** @param {AcrH2Conn__H2SrvState} ss @returns {boolean} */
function acr_h2_conn__srvRstFloodedP(ss) {
  return al_bool((acr_h2_conn__h2srvstateRstRecv(ss) > al_wrap(((acr_h2_conn__h2srvstateStreamsOpened(ss) >> 1n) + 1000n))));
}

/**
 * Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
 * terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
 */
// local
/** @param {AcrH2Conn__H2SrvState} ss @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvCountRst(ss) {
  const ss1 = acr_h2_conn__h2srvstateWithRstRecv(ss, al_wrap((acr_h2_conn__h2srvstateRstRecv(ss) + 1n)));
  if (al_truthy(acr_h2_conn__srvRstFloodedP(ss1))) {
    return acr_h2_conn__srvGoawayCalm(ss, "rapid reset flood");
  } else {
    return ss1;
  }
}

/** Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap. */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @param {bigint} errCode @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvResetStreamChecked(ss, sid, errCode) {
  const __xar_t18_tmp502 = acr_h2_conn__srvCountRst(ss);
  if ((__xar_t18_tmp502 === null)) {
    return null;
  } else {
    const ss1 = __xar_t18_tmp502;
    return acr_h2_conn__srvResetStream(ss1, sid, errCode);
  }
}

/** Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap. */
/** @param {AcrH2Conn__H2SrvState} ss @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvCheckWriterFlood(ss) {
  if (al_truthy(acr_h2_conn__srvRstFloodedP(ss))) {
    return acr_h2_conn__srvGoawayCalm(ss, "rapid reset flood");
  } else {
    return ss;
  }
}

/** Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset). */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @param {bigint} kind @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvApplyWriterEv(ss, sid, kind) {
  const ss1 = acr_h2_conn__h2srvstateWithActive(
    ss,
    acr_h2_conn__activeClear(acr_h2_conn__h2srvstateActive(ss), sid, 1n)
  );
  if ((kind === 1n)) {
    return acr_h2_conn__h2srvstateWithRstRecv(
      acr_h2_conn__srvDropStream(ss1, sid),
      al_wrap((acr_h2_conn__h2srvstateRstRecv(ss1) + 1n))
    );
  } else {
    return ss1;
  }
}

/** Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order. */
/** @param {AcrH2Conn__H2SrvState} ss @param {readonly bigint[]} evs @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvApplyWriterEvs(ss, evs) {
  if ((evs === null)) {
    return ss;
  } else {
    const ev = head(evs);
    if ((ev < 0n)) {
      return acr_h2_conn__srvApplyWriterEvs(acr_h2_conn__h2srvstateWithCtlPending(
        ss,
        fxMax(0n, al_wrap((acr_h2_conn__h2srvstateCtlPending(ss) - 1n)))
      ), tail(evs));
    } else {
      return acr_h2_conn__srvApplyWriterEvs(acr_h2_conn__srvApplyWriterEv(ss, al_wrap(al_div(ev, 2n)), (ev & 1n)), tail(evs));
    }
  }
}

/**
 * At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
 * a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
 */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} ms @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvAwaitSlot(ss, ms) {
  if (((al_len(acr_h2_conn__h2srvstateActive(ss)) < acr_h2_conn__h2srvstateMaxStreams(ss)) ||
    (ms <= 0n))) {
    return ss;
  } else {
    const __xar_msg = recvTimeout(ms); // recv-match
    if (__xar_msg === null) {
      return ss;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2SrvWriterEv")) {
        const sid = __xar_m.sid;
        const kind = __xar_m.kind;
        return acr_h2_conn__srvAwaitSlot(acr_h2_conn__srvApplyWriterEv(ss, sid, kind), ms);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2SrvWriterEvs")) {
        const evs = __xar_m.evs;
        return acr_h2_conn__srvAwaitSlot(acr_h2_conn__srvApplyWriterEvs(ss, evs), ms);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2SrvWorkerDone")) {
        const sid = __xar_m.sid;
        const w = __xar_m.w;
        const reuse = __xar_m.reuse;
        return acr_h2_conn__srvAwaitSlot(acr_h2_conn__srvWorkerDone(ss, sid, w, reuse), ms);
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (acr_h2_conn__h2srvstateWorkers(ss).has(p)) {
          return acr_h2_conn__srvAwaitSlot(acr_h2_conn__srvWorkerDown(ss, p), ms);
        }
      }
      return null;
    }
  }
}

/** Clear any pending CONTINUATION accumulation. */
/** @param {AcrH2Conn__H2SrvState} ss @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvClearCont(ss) {
  return acr_h2_conn__h2srvstateWithContEs(
    acr_h2_conn__h2srvstateWithContChunks(acr_h2_conn__h2srvstateWithContSid(ss, 0n), null),
    null
  );
}

/** Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting. */
/** @param {AcrH2Conn__H2SrvState} ss @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvNoteOpen(ss) {
  return acr_h2_conn__h2srvstateWithStreamsOpened(
    ss,
    al_wrap((acr_h2_conn__h2srvstateStreamsOpened(ss) + 1n))
  );
}

/**
 * Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
 * (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
 */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvOnRst(ss, sid) {
  const __xar_t18_tmp502 = acr_h2_conn__srvCountRst(ss);
  if ((__xar_t18_tmp502 === null)) {
    return null;
  } else {
    const ss1 = __xar_t18_tmp502;
    send(acr_h2_conn__h2srvstateWriter(ss1), AcrH2Conn__H2WCancelStream(sid));
    return acr_h2_conn__srvWorkerCancel(acr_h2_conn__h2srvstateWithActive(
      acr_h2_conn__srvDropStream(ss1, sid),
      acr_h2_conn__activeClear(acr_h2_conn__h2srvstateActive(ss1), sid, 1n)
    ), sid);
  }
}

/** Handle a non-ACK SETTINGS frame from the client. */
/** @param {AcrH2Conn__H2SrvState} ss @param {string} payload @caps (!io !actors) @returns {(AcrH2Conn__H2SrvState | null)} */
function acr_h2_conn__srvOnSettings(ss, payload) {
  const ht0 = acr_h2_conn__h2srvstatePeerHdrTbl(ss);
  const iw0 = acr_h2_conn__h2srvstatePeerInitWin(ss);
  const sv = parseSettingsForRole(
    payload,
    0n,
    al_len(payload),
    makeH2settingsvals(true, 0n, ht0, iw0, acr_h2_conn__h2srvstatePeerMaxFrame(ss), 0n, ht0, iw0),
    null
  );
  if ((!al_truthy(h2settingsvalsOk(sv)))) {
    return acr_h2_conn__srvGoaway(ss, h2settingsvalsErrCode(sv), "invalid SETTINGS");
  } else {
    const acked = acr_h2_conn__srvCtlReserve(ss);
    if ((acked === null)) {
      return null;
    } else {
      const writer = acr_h2_conn__h2srvstateWriter(acked);
      send(
        writer,
        AcrH2Conn__H2WPeerSettings(
          h2settingsvalsMaxFrame(sv),
          h2settingsvalsInitWin(sv),
          h2settingsvalsHdrTbl(sv),
          h2settingsvalsMinHdrTbl(sv),
          h2settingsvalsPeakInitWin(sv)
        )
      );
      acr_h2_conn__srvCtlEmit(acked, acrH2FrameSettingsAck());
      return acr_h2_conn__h2srvstateWithGotSettings(
        acr_h2_conn__h2srvstateWithPeerHdrTbl(
          acr_h2_conn__h2srvstateWithPeerInitWin(
            acr_h2_conn__h2srvstateWithPeerMaxFrame(acked, h2settingsvalsMaxFrame(sv)),
            h2settingsvalsInitWin(sv)
          ),
          h2settingsvalsHdrTbl(sv)
        ),
        true
      );
    }
  }
}

/** Notify all active server connection coordinators to stop gracefully. */
/** @param {readonly Pid<AcrH2Conn__H2SrvCoordMsg>[]} conns @caps !actors @returns {boolean} */
function acr_h2_conn__stopAllSrvConns(conns) {
  if ((conns === null)) {
    return true;
  } else {
    send(head(conns), AcrH2Conn__H2SrvStopConn());
    return acr_h2_conn__stopAllSrvConns(tail(conns));
  }
}

/** After asking the accepter to stop, close every descriptor it still hands over until it confirms exit. */
/** @caps (!io !actors) @returns {boolean} */
function acr_h2_conn__h2SrvMgrDrain() {
  const __xar_msg = recvTimeout(5000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2MgrAccept")) {
      const cfd = __xar_m.cfd;
      net.acrTcpClose(cfd);
      return acr_h2_conn__h2SrvMgrDrain();
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2MgrAccepterDone")) {
      return true;
    }
    return null;
  }
}

/**
 * TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
 * accept, and the manager is told when the loop has exited.
 */
/** @param {bigint} lfd @param {Pid<AcrH2Conn__H2SrvMgrMsg>} mgr @caps (!io !actors) @returns {string} */
function acr_h2_conn__h2AcceptLoop(lfd, mgr) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    const cfd = net.acrTcpAcceptOpt(lfd, 200n);
    if ((!(cfd === null))) {
      send(mgr, AcrH2Conn__H2MgrAccept(cfd));
    }
    return acr_h2_conn__h2AcceptLoop(lfd, mgr);
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2AcceptStop")) {
      send(mgr, AcrH2Conn__H2MgrAccepterDone());
      return sym("stopped");
    }
    return null;
  }
}

/** Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending. */
// local
/** @returns {bigint} */
function acr_h2_conn__srvRetiredTag() {
  return -1152921504606846976n;
}

/** Idle workers a connection keeps for reuse: at most 32 and never more than max-streams. */
/** @param {AcrH2Conn__H2SrvState} ss @returns {bigint} */
function acr_h2_conn__srvPoolCap(ss) {
  return fxMin(32n, acr_h2_conn__h2srvstateMaxStreams(ss));
}

/**
 * Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
 * pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
 * minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
 */
// local
/** @returns {bigint} */
function acr_h2_conn__srvReuseMaxBody() {
  return 65535n;
}

/**
 * True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
 * so its worker may be pooled.
 */
/** @param {string} reqBody @param {string} respBody @returns {boolean} */
function acr_h2_conn__srvSmallJobP(reqBody, respBody) {
  return (
    al_bool((al_len(reqBody) <= acr_h2_conn__srvReuseMaxBody())) &&
    al_bool((al_len(respBody) <= acr_h2_conn__srvReuseMaxBody()))
  );
}

/** Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one). */
/** @param {AcrH2Conn__H2SrvState} ss @returns {(Pid<AcrH2Conn__H2WorkerMsg> | null)} */
function acr_h2_conn__srvWorkerTake(ss) {
  const idle = acr_h2_conn__h2srvstateIdle(ss);
  if ((idle === null)) {
    return null;
  } else {
    return head(idle);
  }
}

/** Record worker w (the pooled head or a freshly spawned one) as running stream sid. */
/** @param {AcrH2Conn__H2SrvState} ss @param {Pid<AcrH2Conn__H2WorkerMsg>} w @param {bigint} sid @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvWorkerAssign(ss, w, sid) {
  const idle = acr_h2_conn__h2srvstateIdle(ss);
  return acr_h2_conn__h2srvstateWithWsid(
    acr_h2_conn__h2srvstateWithWorkers(
      acr_h2_conn__h2srvstateWithIdle(
        ss,
        (((!(idle === null)) && al_equal(head(idle), w)) ? tail(idle) : idle)
      ),
      mapPut(acr_h2_conn__h2srvstateWorkers(ss), w, sid)
    ),
    mapPut(acr_h2_conn__h2srvstateWsid(ss), sid, w)
  );
}

/**
 * After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
 * runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
 */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvWorkerCancel(ss, sid) {
  const m = acr_h2_conn__h2srvstateWsid(ss);
  if ((!m.has(sid))) {
    return ss;
  } else {
    return acr_h2_conn__h2srvstateWithWsid(
      acr_h2_conn__h2srvstateWithWorkers(
        ss,
        mapPut(acr_h2_conn__h2srvstateWorkers(ss), (m.get(sid) ?? null), al_wrap((0n - sid)))
      ),
      mapDel(m, sid)
    );
  }
}

/** Tell worker w to exit, keeping it tracked until its down notice arrives. */
// local
/** @param {AcrH2Conn__H2SrvState} ss @param {Pid<AcrH2Conn__H2WorkerMsg>} w @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvRetireWorker(ss, w) {
  send(w, AcrH2Conn__H2WkStop());
  return acr_h2_conn__h2srvstateWithWorkers(
    ss,
    mapPut(acr_h2_conn__h2srvstateWorkers(ss), w, acr_h2_conn__srvRetiredTag())
  );
}

/** Remove pid p from a worker list. */
// local
/** @param {readonly Pid<AcrH2Conn__H2WorkerMsg>[]} xs @param {Pid<AcrH2Conn__H2WorkerMsg>} p @param {readonly Pid<AcrH2Conn__H2WorkerMsg>[]} acc @returns {readonly Pid<AcrH2Conn__H2WorkerMsg>[]} */
function acr_h2_conn__removePid(xs, p, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), p)) {
    return acr_h2_conn__removePid(tail(xs), p, acc);
  } else {
    return acr_h2_conn__removePid(tail(xs), p, cons(head(xs), acc));
  }
}

/**
 * A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
 * bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
 * when the stream was reset, or when the job carried a large body (reuse nil).
 */
/** @param {AcrH2Conn__H2SrvState} ss @param {bigint} sid @param {Pid<AcrH2Conn__H2WorkerMsg>} w @param {boolean} reuse @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvWorkerDone(ss, sid, w, reuse) {
  const workers = acr_h2_conn__h2srvstateWorkers(ss);
  const st = al_map_get_or(workers, w, 0n);
  if ((!((st === sid) || (st === al_wrap((0n - sid)))))) {
    return ss;
  } else {
    const ss1 = acr_h2_conn__h2srvstateWithWsid(
      acr_h2_conn__h2srvstateWithActive(
        ss,
        acr_h2_conn__activeClear(acr_h2_conn__h2srvstateActive(ss), sid, 2n)
      ),
      mapDel(acr_h2_conn__h2srvstateWsid(ss), sid)
    );
    if ((al_truthy(reuse) &&
      (st === sid) &&
      (al_len(acr_h2_conn__h2srvstateIdle(ss1)) < acr_h2_conn__srvPoolCap(ss1)))) {
      send(w, AcrH2Conn__H2WkPooled());
      return acr_h2_conn__h2srvstateWithIdle(
        acr_h2_conn__h2srvstateWithWorkers(ss1, mapPut(workers, w, 0n)),
        cons(w, acr_h2_conn__h2srvstateIdle(ss1))
      );
    } else {
      return acr_h2_conn__srvRetireWorker(ss1, w);
    }
  }
}

/**
 * A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
 * (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
 * a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
 */
/** @param {AcrH2Conn__H2SrvState} ss @param {Pid<AcrH2Conn__H2WorkerMsg>} p @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvWorkerDown(ss, p) {
  const st = (acr_h2_conn__h2srvstateWorkers(ss).get(p) ?? null);
  const ss1 = acr_h2_conn__h2srvstateWithWorkers(ss, mapDel(acr_h2_conn__h2srvstateWorkers(ss), p));
  if ((st === acr_h2_conn__srvRetiredTag())) {
    return ss1;
  } else if ((st === 0n)) {
    return acr_h2_conn__h2srvstateWithIdle(
      ss1,
      acr_h2_conn__removePid(acr_h2_conn__h2srvstateIdle(ss1), p, null)
    );
  } else if ((st > 0n)) {
    send(acr_h2_conn__h2srvstateWriter(ss1), AcrH2Conn__H2WResetIfOpen(st, 2n));
    return acr_h2_conn__h2srvstateWithWsid(
      acr_h2_conn__h2srvstateWithActive(
        ss1,
        acr_h2_conn__activeClear(acr_h2_conn__h2srvstateActive(ss1), st, 3n)
      ),
      mapDel(acr_h2_conn__h2srvstateWsid(ss1), st)
    );
  } else {
    return acr_h2_conn__h2srvstateWithActive(
      ss1,
      acr_h2_conn__activeClear(acr_h2_conn__h2srvstateActive(ss1), al_wrap((0n - st)), 2n)
    );
  }
}

/**
 * An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
 * already sent to it wins, and the worker serves that job instead).
 */
/** @param {AcrH2Conn__H2SrvState} ss @param {Pid<AcrH2Conn__H2WorkerMsg>} w @caps !actors @returns {AcrH2Conn__H2SrvState} */
function acr_h2_conn__srvWorkerIdleExit(ss, w) {
  const workers = acr_h2_conn__h2srvstateWorkers(ss);
  if ((workers.has(w) && ((workers.get(w) ?? null) === 0n))) {
    return acr_h2_conn__srvRetireWorker(acr_h2_conn__h2srvstateWithIdle(
      ss,
      acr_h2_conn__removePid(acr_h2_conn__h2srvstateIdle(ss), w, null)
    ), w);
  } else {
    return ss;
  }
}

/**
 * After reporting a finished job, wait for the coordinator's verdict: t once pooled, nil to exit (told to
 * stop, coordinator gone, or no verdict by deadline-ns because the coordinator loop ended while the handler
 * swallowed its stop). Stray messages, such as a handler's leftovers, are dropped so no job inherits them.
 * rem-ms is the wait left until deadline-ns, which the caller derives on entry, so stray messages never
 * extend the deadline.
 */
/** @param {Pid<AcrH2Conn__H2SrvCoordMsg>} coord @param {bigint} deadlineNs @param {bigint} remMs @caps (!io !actors) @returns {boolean} */
function acr_h2_conn__srvWorkerVerdict(coord, deadlineNs, remMs) {
  if ((remMs <= 0n)) {
    return null;
  } else {
    const __xar_msg = recvTimeout(remMs); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2WkPooled")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Conn__H2WkStop")) {
        return null;
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, coord)) {
          return null;
        }
      }
      return acr_h2_conn__srvWorkerVerdict(coord, deadlineNs, al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n)));
    }
  }
}

/** Send a stop to each worker in ws. */
// local
/** @param {readonly Pid<AcrH2Conn__H2WorkerMsg>[]} ws @caps !actors @returns {boolean} */
function acr_h2_conn__stopWorkerList(ws) {
  if ((ws === null)) {
    return true;
  } else {
    send(head(ws), AcrH2Conn__H2WkStop());
    return acr_h2_conn__stopWorkerList(tail(ws));
  }
}

/**
 * Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
 * as their handler returns (the closed writer drops their responses).
 */
/** @param {AcrH2Conn__H2SrvState} ss @caps !actors @returns {boolean} */
function acr_h2_conn__srvStopWorkers(ss) {
  return acr_h2_conn__stopWorkerList(mapKeys(acr_h2_conn__h2srvstateWorkers(ss)));
}

/**
 * Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
 * Returns #(hblock new-hpack new-rcache).
 */
/** @param {Hpackctx} hp @param {(AcrH2Conn__H2RespHpCache | null)} rc @param {bigint} st @param {ReadonlyMap<string, string>} headers @returns {[string, Hpackctx, (AcrH2Conn__H2RespHpCache | null)]} */
function acr_h2_conn__respHpackEncode(hp, rc, st, headers) {
  if (((!(rc === null)) &&
    (acr_h2_conn__h2resphpcacheSt(rc) === st) &&
    al_eq(acr_h2_conn__h2resphpcacheHp(rc), hp) &&
    (al_len(headers) === al_len(acr_h2_conn__h2resphpcacheHdrs(rc))) &&
    al_equal(acr_h2_conn__h2resphpcacheHdrs(rc), headers))) {
    return [acr_h2_conn__h2resphpcacheBlk(rc), hp, rc];
  } else {
    const sts = ((st === 200n) ? "200" : al_str(st));
    const reg = acr_h2_conn__mapToHeaderPairs(headers, mapKeys(headers), null);
    const enc = acrH2HpackEncode(hp, cons(cons(":status", sts), reg), true);
    const hp1 = tail(enc);
    return [
      head(enc),
      hp1,
      (al_eq(hp1, hp) ? acr_h2_conn__makeH2resphpcache(st, headers, hp1, head(enc)) : rc)
    ];
  }
}

/**
 * Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
 * :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
 */
// local
/** @param {bigint} st @param {ReadonlyMap<string, string>} headers @returns {(ReadonlyMap<string, string> | null)} */
function acr_h2_conn__respEarlyHintsInfo(st, headers) {
  const v = (headers.get(":early-hints") ?? null);
  if ((stringp(v) && (al_len(v) > 0n) && (st >= 200n) && (st <= 399n) && (!(st === 304n)))) {
    return new Map([["link", v]]);
  } else {
    return null;
  }
}

/** The final response fields without the reserved :early-hints key (zero copy when it is absent). */
// local
/** @param {ReadonlyMap<string, string>} headers @returns {ReadonlyMap<string, string>} */
function acr_h2_conn__respStripEarlyHints(headers) {
  if (headers.has(":early-hints")) {
    return mapDel(headers, ":early-hints");
  } else {
    return headers;
  }
}

/**
 * Queue a handler response on the writer: the interim 103 Early Hints HEADERS frame first when requested
 * (no END_STREAM), then the final HEADERS and DATA.
 */
/** @param {Pid<AcrH2Conn__H2WriterCmd>} writer @param {bigint} sid @param {bigint} status @param {ReadonlyMap<string, string>} headers @param {string} body @caps !actors @returns {boolean} */
function acr_h2_conn__srvSendResp(writer, sid, status, headers, body) {
  {
    const __xar_t18_tmp502 = acr_h2_conn__respEarlyHintsInfo(status, headers);
    if ((__xar_t18_tmp502 === null)) {
      null;
    } else {
      const info = __xar_t18_tmp502;
      send(writer, AcrH2Conn__H2WSendInfo(sid, info));
    }
  }
  send(writer, AcrH2Conn__H2WSendResp(sid, status, acr_h2_conn__respStripEarlyHints(headers), body));
  return true;
}

