// [Alien pure view (ts) | 96 fns, 16 structs | 31 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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

import * as acr_h2_hpack from "./acr_h2_hpack";

import * as h1x from "./http1_lex";

export namespace acr_h2_conn {
  // export: h2pendingdata, make-h2pendingdata, h2pendingdata-sid, h2pendingdata-data, h2pendingdata-off, h2pendingdata-end-stream, h2writercmd, h2wsendraw, h2wsendctl, h2wopenstream, h2wsendreq, h2wsendresp, h2wwindowupdate, h2wpeersettings, h2wcancelstream, h2wcancelandreset, h2wresetifopen, h2wgoaway, h2wgoawayandclose, h2wstop, h2srvstream, make-h2srvstream, h2srvstream-method, h2srvstream-path, h2srvstream-scheme, h2srvstream-authority, h2srvstream-headers, h2srvstream-body-chunks, h2srvstream-recv-bytes, h2srvstream-clen, h2srvstream-recv-win, h2srvstream-recv-consumed, h2srvcoordmsg, h2srvinframe, h2srvinerr, h2srvineof, h2srvwriterev, h2srvwriterevs, h2srvctlack, h2srvworkerdone, h2srvworkeridleexit, h2srvstopconn, h2readermsg, h2rdcredit, h2rdstop, h2srvstate, make-h2srvstate, h2srvstate-writer, h2srvstate-hpack, h2srvstate-streams, h2srvstate-active, h2srvstate-cont-sid, h2srvstate-cont-chunks, h2srvstate-cont-es, h2srvstate-conn-win, h2srvstate-conn-consumed, h2srvstate-last-sid, h2srvstate-got-settings, h2srvstate-max-body, h2srvstate-max-streams, h2srvstate-buffered, h2srvstate-buf-max, h2srvstate-ctl-pending, h2srvstate-with-hpack, h2srvstate-with-streams, h2srvstate-with-active, h2srvstate-with-cont-sid, h2srvstate-with-cont-chunks, h2srvstate-with-cont-es, h2srvstate-with-conn-win, h2srvstate-with-conn-consumed, h2srvstate-with-last-sid, h2srvstate-with-buffered, h2srvstate-with-ctl-pending, h2srvstate-workers, h2srvstate-idle, h2srvstate-wsid, h2workermsg, h2wkrun, h2wkpooled, h2wkstop, h2srvmgrmsg, h2mgraccept, h2mgraccepterdone, h2mgrconndone, h2mgrstop, h2mgrstopped, h2acceptmsg, h2acceptstop, h2exactres, h2exactok, h2exacteof, h2parsedheaders, h2parsedheaders-err, h2parsedheaders-method, h2parsedheaders-path, h2parsedheaders-scheme, h2parsedheaders-authority, h2parsedheaders-status, h2parsedheaders-headers, h2parsedheaders-clen, readframeres, make-readframeres, readframeres-tag, readframeres-frame, readframeres-err-code, readframeres-err-detail, readframeres-rest, readframeres-off, reader-refill, parse-header-block, map-to-header-pairs, drop-pending-stream, adjust-stream-wins, stream-wins-overflow-p, writer-ack, writer-ack-close, reader-await-credit, header-block-too-big, active-set, active-clear, srv-idle-p, srv-wake-reader, srv-goaway, srv-drop-stream, srv-send-ctl, srv-grant-credit, srv-reset-stream, srv-reset-stream-checked, srv-check-writer-flood, srv-apply-writer-ev, srv-apply-writer-evs, srv-await-slot, srv-clear-cont, srv-on-settings, stop-all-srv-conns, h2-srv-mgr-drain, h2-accept-loop, h2writerack, h2wdone, h2wcloseresult, srv-pool-cap, srv-worker-take, srv-worker-assign, srv-worker-cancel, srv-worker-done, srv-worker-down, srv-worker-idle-exit, srv-stop-workers, srv-worker-verdict, srv-small-job-p, h2srvmgrreply, h2outbuf, h2outbuf-bytes, h2outbuf-evs, outbuf-new, outbuf-push, outbuf-defer, outbuf-drop-bytes, outbuf-wire, outbuf-fits-p, outbuf-full-p, outbuf-idle-p, outbuf-data-limit, h2resphpcache, resp-hpack-encode, h2wsendinfo, srv-send-resp, srv-note-open, srv-on-rst

  /** Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx. */
  export interface H2RespHpCache {
    readonly st: bigint;
    readonly hdrs: ReadonlyMap<string, string>;
    readonly hp: Hpackctx;
    readonly blk: string;
  }

  /** Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window. */
  export interface H2PendingData {
    readonly sid: bigint;
    readonly data: string;
    readonly off: bigint;
    readonly endStream: boolean;
  }

  /**
   * Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
   * write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
   */
  export interface H2OutBuf {
    readonly chunks: readonly string[];
    readonly bytes: bigint;
    readonly frames: bigint;
    readonly evs: readonly bigint[];
  }

  /** Commands accepted by a connection's dedicated writer actor. */
  export type H2WriterCmd = { tag: "H2WSendRaw"; wire: string } | { tag: "H2WSendCtl"; wire: string } | { tag: "H2WOpenStream"; sid: bigint } | { tag: "H2WSendReq"; sid: bigint; method: string; path: string; scheme: string; authority: string; headers: ReadonlyMap<string, string>; body: string } | { tag: "H2WSendResp"; sid: bigint; status: bigint; headers: ReadonlyMap<string, string>; body: string } | { tag: "H2WSendInfo"; sid: bigint; headers: ReadonlyMap<string, string> } | { tag: "H2WWindowUpdate"; sid: bigint; inc: bigint } | { tag: "H2WPeerSettings"; maxFrame: bigint; initWin: bigint; hdrTbl: bigint; minHdrTbl: bigint; peakInitWin: bigint } | { tag: "H2WCancelStream"; sid: bigint } | { tag: "H2WCancelAndReset"; sid: bigint; errCode: bigint } | { tag: "H2WResetIfOpen"; sid: bigint; errCode: bigint } | { tag: "H2WGoAway"; lastSid: bigint; errCode: bigint; debug: string } | { tag: "H2WGoAwayAndClose"; lastSid: bigint; errCode: bigint; debug: string; replyTo: Pid<H2WriterAck> | null } | { tag: "H2WStop"; replyTo: Pid<H2WriterAck> | null };
  export function H2WSendRaw(wire: string): H2WriterCmd { return { tag: "H2WSendRaw", wire }; }
  export function H2WSendCtl(wire: string): H2WriterCmd { return { tag: "H2WSendCtl", wire }; }
  export function H2WOpenStream(sid: bigint): H2WriterCmd { return { tag: "H2WOpenStream", sid }; }
  export function H2WSendReq(sid: bigint, method: string, path: string, scheme: string, authority: string, headers: ReadonlyMap<string, string>, body: string): H2WriterCmd { return { tag: "H2WSendReq", sid, method, path, scheme, authority, headers, body }; }
  export function H2WSendResp(sid: bigint, status: bigint, headers: ReadonlyMap<string, string>, body: string): H2WriterCmd { return { tag: "H2WSendResp", sid, status, headers, body }; }
  export function H2WSendInfo(sid: bigint, headers: ReadonlyMap<string, string>): H2WriterCmd { return { tag: "H2WSendInfo", sid, headers }; }
  export function H2WWindowUpdate(sid: bigint, inc: bigint): H2WriterCmd { return { tag: "H2WWindowUpdate", sid, inc }; }
  export function H2WPeerSettings(maxFrame: bigint, initWin: bigint, hdrTbl: bigint, minHdrTbl: bigint, peakInitWin: bigint): H2WriterCmd { return { tag: "H2WPeerSettings", maxFrame, initWin, hdrTbl, minHdrTbl, peakInitWin }; }
  export function H2WCancelStream(sid: bigint): H2WriterCmd { return { tag: "H2WCancelStream", sid }; }
  export function H2WCancelAndReset(sid: bigint, errCode: bigint): H2WriterCmd { return { tag: "H2WCancelAndReset", sid, errCode }; }
  export function H2WResetIfOpen(sid: bigint, errCode: bigint): H2WriterCmd { return { tag: "H2WResetIfOpen", sid, errCode }; }
  export function H2WGoAway(lastSid: bigint, errCode: bigint, debug: string): H2WriterCmd { return { tag: "H2WGoAway", lastSid, errCode, debug }; }
  export function H2WGoAwayAndClose(lastSid: bigint, errCode: bigint, debug: string, replyTo: Pid<H2WriterAck> | null): H2WriterCmd { return { tag: "H2WGoAwayAndClose", lastSid, errCode, debug, replyTo }; }
  export function H2WStop(replyTo: Pid<H2WriterAck> | null): H2WriterCmd { return { tag: "H2WStop", replyTo }; }

  /** Synchronous completion acknowledgement from the writer actor on shutdown. */
  export type H2WriterAck = { tag: "H2WDone"; from: Pid<H2WriterCmd> } | { tag: "H2WCloseResult"; from: Pid<H2WriterCmd>; ok: boolean };
  export function H2WDone(from: Pid<H2WriterCmd>): H2WriterAck { return { tag: "H2WDone", from }; }
  export function H2WCloseResult(from: Pid<H2WriterCmd>, ok: boolean): H2WriterAck { return { tag: "H2WCloseResult", from, ok }; }

  /** Per-stream server receive assembly state (clen is -1 when no content-length was received). */
  export interface H2SrvStream {
    readonly method: string;
    readonly path: string;
    readonly scheme: string;
    readonly authority: string;
    readonly headers: ReadonlyMap<string, string>;
    readonly bodyChunks: readonly string[];
    readonly recvBytes: bigint;
    readonly clen: bigint;
    readonly recvWin: bigint;
    readonly recvConsumed: bigint;
  }

  /**
   * Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
   * coordinator's verdict on a finished job (pooled for reuse), or exit.
   */
  export type H2WorkerMsg = { tag: "H2WkRun"; sid: bigint; method: string; path: string; scheme: string; authority: string; headers: ReadonlyMap<string, string>; trailers: ReadonlyMap<string, string>; body: string } | { tag: "H2WkPooled" } | { tag: "H2WkStop" };
  export function H2WkRun(sid: bigint, method: string, path: string, scheme: string, authority: string, headers: ReadonlyMap<string, string>, trailers: ReadonlyMap<string, string>, body: string): H2WorkerMsg { return { tag: "H2WkRun", sid, method, path, scheme, authority, headers, trailers, body }; }
  export function H2WkPooled(): H2WorkerMsg { return { tag: "H2WkPooled" }; }
  export function H2WkStop(): H2WorkerMsg { return { tag: "H2WkStop" }; }

  /**
   * Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
   * H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
   * worker); H2SrvWorkerIdleExit asks to retire an idle worker.
   */
  export type H2SrvCoordMsg = { tag: "H2SrvInFrame"; frame: H2frame } | { tag: "H2SrvInErr"; code: bigint; detail: string } | { tag: "H2SrvInEof" } | { tag: "H2SrvWriterEv"; sid: bigint; kind: bigint } | { tag: "H2SrvWriterEvs"; evs: readonly bigint[] } | { tag: "H2SrvCtlAck" } | { tag: "H2SrvWorkerDone"; sid: bigint; w: Pid<H2WorkerMsg>; reuse: boolean } | { tag: "H2SrvWorkerIdleExit"; w: Pid<H2WorkerMsg> } | { tag: "H2SrvStopConn" };
  export function H2SrvInFrame(frame: H2frame): H2SrvCoordMsg { return { tag: "H2SrvInFrame", frame }; }
  export function H2SrvInErr(code: bigint, detail: string): H2SrvCoordMsg { return { tag: "H2SrvInErr", code, detail }; }
  export function H2SrvInEof(): H2SrvCoordMsg { return { tag: "H2SrvInEof" }; }
  export function H2SrvWriterEv(sid: bigint, kind: bigint): H2SrvCoordMsg { return { tag: "H2SrvWriterEv", sid, kind }; }
  export function H2SrvWriterEvs(evs: readonly bigint[]): H2SrvCoordMsg { return { tag: "H2SrvWriterEvs", evs }; }
  export function H2SrvCtlAck(): H2SrvCoordMsg { return { tag: "H2SrvCtlAck" }; }
  export function H2SrvWorkerDone(sid: bigint, w: Pid<H2WorkerMsg>, reuse: boolean): H2SrvCoordMsg { return { tag: "H2SrvWorkerDone", sid, w, reuse }; }
  export function H2SrvWorkerIdleExit(w: Pid<H2WorkerMsg>): H2SrvCoordMsg { return { tag: "H2SrvWorkerIdleExit", w }; }
  export function H2SrvStopConn(): H2SrvCoordMsg { return { tag: "H2SrvStopConn" }; }

  /**
   * Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
   * so a flood cannot grow the coordinator mailbox without limit.
   */
  export type H2ReaderMsg = { tag: "H2RdCredit"; n: bigint } | { tag: "H2RdStop" };
  export function H2RdCredit(n: bigint): H2ReaderMsg { return { tag: "H2RdCredit", n }; }
  export function H2RdStop(): H2ReaderMsg { return { tag: "H2RdStop" }; }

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
  export interface H2SrvState {
    readonly writer: Pid<H2WriterCmd>;
    readonly reader: Pid<H2ReaderMsg>;
    readonly hpack: Hpackctx;
    readonly streams: ReadonlyMap<bigint, H2SrvStream>;
    readonly active: ReadonlyMap<bigint, bigint>;
    readonly contSid: bigint;
    readonly contChunks: readonly string[];
    readonly contEs: boolean;
    readonly connWin: bigint;
    readonly connConsumed: bigint;
    readonly lastSid: bigint;
    readonly peerInitWin: bigint;
    readonly peerMaxFrame: bigint;
    readonly peerHdrTbl: bigint;
    readonly gotSettings: boolean;
    readonly maxBody: bigint;
    readonly maxStreams: bigint;
    readonly buffered: bigint;
    readonly bufMax: bigint;
    readonly ctlPending: bigint;
    readonly ctlRecv: bigint;
    readonly rdConsumed: bigint;
    readonly workers: ReadonlyMap<Pid<H2WorkerMsg>, bigint>;
    readonly idle: readonly Pid<H2WorkerMsg>[];
    readonly wsid: ReadonlyMap<bigint, Pid<H2WorkerMsg>>;
    readonly streamsOpened: bigint;
    readonly rstRecv: bigint;
  }

  /** Messages handled by the server manager / connection tracker actor. */
  export type H2SrvMgrMsg = { tag: "H2MgrAccept"; cfd: bigint } | { tag: "H2MgrAccepterDone" } | { tag: "H2MgrConnDone"; cpid: Pid<H2SrvCoordMsg> } | { tag: "H2MgrStop"; replyTo: Pid<H2SrvMgrReply> };
  export function H2MgrAccept(cfd: bigint): H2SrvMgrMsg { return { tag: "H2MgrAccept", cfd }; }
  export function H2MgrAccepterDone(): H2SrvMgrMsg { return { tag: "H2MgrAccepterDone" }; }
  export function H2MgrConnDone(cpid: Pid<H2SrvCoordMsg>): H2SrvMgrMsg { return { tag: "H2MgrConnDone", cpid }; }
  export function H2MgrStop(replyTo: Pid<H2SrvMgrReply>): H2SrvMgrMsg { return { tag: "H2MgrStop", replyTo }; }

  /** Reply from the server manager confirming shutdown. */
  export type H2SrvMgrReply = { tag: "H2MgrStopped"; from: Pid<H2SrvMgrMsg> };
  export function H2MgrStopped(from: Pid<H2SrvMgrMsg>): H2SrvMgrReply { return { tag: "H2MgrStopped", from }; }

  /** Stop request for the server accept loop actor. */
  export type H2AcceptMsg = { tag: "H2AcceptStop" };
  export function H2AcceptStop(): H2AcceptMsg { return { tag: "H2AcceptStop" }; }

  /** Result of reading exact byte count from a transport with leftover cursor (rest, off). */
  export type H2ExactRes = { tag: "H2ExactOk"; data: string; rest: string; off: bigint } | { tag: "H2ExactEof" };
  export function H2ExactOk(data: string, rest: string, off: bigint): H2ExactRes { return { tag: "H2ExactOk", data, rest, off }; }
  export function H2ExactEof(): H2ExactRes { return { tag: "H2ExactEof" }; }

  /**
   * Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
   * and clen is the declared content-length or -1.
   */
  export interface H2ParsedHeaders {
    readonly err: string;
    readonly method: string;
    readonly path: string;
    readonly scheme: string;
    readonly authority: string;
    readonly status: bigint;
    readonly headers: ReadonlyMap<string, string>;
    readonly clen: bigint;
  }

  /** Result of reading one full validated frame from a transport with leftover cursor (rest, off). */
  export interface ReadFrameRes {
    readonly tag: string;
    readonly frame: H2frame | null;
    readonly errCode: bigint;
    readonly errDetail: string;
    readonly rest: string;
    readonly off: bigint;
  }

  /** Frames a coordinator consumes before granting the reader another batch of credit. */
  export function readerRefill(): bigint {
    return 32n;
  }

  /** Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names. */
  // local
  function lowerTcharP(c: bigint): boolean {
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
  function tokenByteP(c: bigint): boolean {
    return (((c >= 65n) && (c <= 90n)) ? true : lowerTcharP(c));
  }

  /** Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1). */
  // local
  function hdrNameOkLoop(s: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else if (al_truthy(lowerTcharP(al_at(s, i)))) {
      return hdrNameOkLoop(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }

  /** Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix. */
  // local
  function hdrNameOk(name: string): boolean {
    const n = al_len(name);
    if ((n === 0n)) {
      return null;
    } else if ((al_at(name, 0n) === 58n)) {
      return ((n > 1n) ? hdrNameOkLoop(name, 1n, n) : null);
    } else {
      return hdrNameOkLoop(name, 0n, n);
    }
  }

  /** Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only. */
  // local
  function hdrValueOkLoop(s: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      const c = al_at(s, i);
      if (((c === 9n) || ((c >= 32n) && (c <= 126n)) || (c >= 128n))) {
        return hdrValueOkLoop(s, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    }
  }

  /** Return t when s[i..n) consists solely of RFC 9110 token bytes. */
  // local
  function tokenOkLoop(s: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      return (al_truthy(tokenByteP(al_at(s, i))) ? tokenOkLoop(s, al_wrap((i + 1n)), n) : null);
    }
  }

  /** Return t when s is a non-empty RFC 9110 token (for :method). */
  // local
  function tokenOk(s: string): boolean {
    return ((al_len(s) > 0n) ? tokenOkLoop(s, 0n, al_len(s)) : null);
  }

  /** Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes. */
  // local
  function schemeTailOk(s: string, i: bigint, n: bigint): boolean {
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
        return schemeTailOk(s, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    }
  }

  /** Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )). */
  // local
  function schemeOk(s: string): boolean {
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
            ? schemeTailOk(s, 1n, n)
            : null
        )
        : null
    );
  }

  /** Return t when s[i..n) contains no SP or HTAB bytes. */
  // local
  function noWsLoop(s: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      const c = al_at(s, i);
      if (((c === 32n) || (c === 9n))) {
        return null;
      } else {
        return noWsLoop(s, al_wrap((i + 1n)), n);
      }
    }
  }

  /** Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]). */
  // local
  function authorityOk(s: string): boolean {
    return ((al_len(s) > 0n) ? h1x.validHostValueP(s) : null);
  }

  /** Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT). */
  // local
  function hasPortP(a: string): boolean {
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
  function forbiddenTrailerP(k: string): boolean {
    return (al_equal(k, "content-length") || (al_equal(k, "host") || al_equal(k, "te")));
  }

  /** Case-insensitive ASCII byte equality over equal-length strings a and b from index i. */
  // local
  function asciiCiEqLoop(a: string, b: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      const ca = al_at(a, i);
      const cb = al_at(b, i);
      const la = (((ca >= 65n) && (ca <= 90n)) ? al_wrap((ca + 32n)) : ca);
      const lb = (((cb >= 65n) && (cb <= 90n)) ? al_wrap((cb + 32n)) : cb);
      if ((la === lb)) {
        return asciiCiEqLoop(a, b, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    }
  }

  /** Return t when a and b match under ASCII case-insensitive equality. */
  // local
  function asciiCiEq(a: string, b: string): boolean {
    return ((al_len(a) === al_len(b)) ? asciiCiEqLoop(a, b, 0n, al_len(a)) : null);
  }

  /** Return t when scheme is "http" or "https" (ASCII case-insensitive). */
  // local
  function httpSchemeP(scheme: string): boolean {
    return al_or(asciiCiEq(scheme, "http"), () => asciiCiEq(scheme, "https"));
  }

  /** Return t for space or horizontal tab. */
  // local
  function hdrWsP(c: bigint): boolean {
    return (al_bool((c === 32n)) || al_bool((c === 9n)));
  }

  /** Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace. */
  // local
  function hdrValueOk(v: string): boolean {
    const n = al_len(v);
    if ((n === 0n)) {
      return true;
    } else {
      return (
        (!(al_truthy(hdrWsP(al_at(v, 0n)))))
          ? ((!(al_truthy(hdrWsP(al_at(v, al_wrap((n - 1n))))))) ? hdrValueOkLoop(v, 0n, n) : null)
          : null
      );
    }
  }

  /** Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2. */
  // local
  function connSpecificHdrP(k: string): boolean {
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
  function parseStatus(v: string): bigint {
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
  function hdrJoinSep(k: string): string {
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
  function hdrFragAdd(frags: ReadonlyMap<string, readonly string[]>, k: string, v: string): ReadonlyMap<string, readonly string[]> {
    return mapPut(frags, k, cons(v, (frags.has(k) ? (frags.get(k) ?? null) : null)));
  }

  /** Join each field's collected values once with its separator into the regular header map. */
  // local
  function hdrJoinFrags(frags: ReadonlyMap<string, readonly string[]>, keys: readonly string[], hdrs: ReadonlyMap<string, string>): ReadonlyMap<string, string> {
    if ((keys === null)) {
      return hdrs;
    } else {
      const k = head(keys);
      return hdrJoinFrags(frags, tail(keys), mapPut(hdrs, k, stringJoin(reverse((frags.get(k) ?? null)), hdrJoinSep(k))));
    }
  }

  /** Return ph marked malformed with detail. */
  // local
  function phFail(ph: H2ParsedHeaders, detail: string): H2ParsedHeaders {
    return h2parsedheadersWithErr(ph, detail);
  }

  /** Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only). */
  // local
  function phSetReqPseudo(ph: H2ParsedHeaders, k: string, v: string): H2ParsedHeaders {
    if (al_equal(k, ":method")) {
      if (al_truthy(tokenOk(v))) {
        return h2parsedheadersWithMethod(ph, v);
      } else {
        return phFail(ph, "invalid :method");
      }
    } else if (al_equal(k, ":path")) {
      if (((al_len(v) > 0n) && al_truthy(noWsLoop(v, 0n, al_len(v))))) {
        return h2parsedheadersWithPath(ph, v);
      } else {
        return phFail(ph, "invalid :path");
      }
    } else if (al_equal(k, ":scheme")) {
      if (al_truthy(schemeOk(v))) {
        return h2parsedheadersWithScheme(ph, v);
      } else {
        return phFail(ph, "invalid :scheme");
      }
    } else if (al_equal(k, ":authority")) {
      if (al_truthy(authorityOk(v))) {
        return h2parsedheadersWithAuthority(ph, v);
      } else {
        return phFail(ph, "invalid :authority");
      }
    } else {
      return phFail(ph, ("unknown request pseudo-header " + k));
    }
  }

  /** Record one content-length field, rejecting malformed or conflicting duplicates. */
  // local
  function phAddClen(ph: H2ParsedHeaders, v: string): H2ParsedHeaders {
    const n = parseDec(v);
    const old = h2parsedheadersClen(ph);
    if ((n < 0n)) {
      return phFail(ph, "invalid content-length");
    } else if (((old >= 0n) && (!(old === n)))) {
      return phFail(ph, "conflicting content-length");
    } else if ((old >= 0n)) {
      return ph;
    } else {
      return h2parsedheadersWithHeaders(
        h2parsedheadersWithClen(ph, n),
        mapPut(h2parsedheadersHeaders(ph), "content-length", v)
      );
    }
  }

  /** Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers). */
  // local
  function parseHdrLoop(pairs: readonly [string, string][], mode: bigint, seenReg: boolean, seen: ReadonlyMap<string, boolean>, ph: H2ParsedHeaders, frags: ReadonlyMap<string, readonly string[]>): H2ParsedHeaders {
    if ((!(al_equal(h2parsedheadersErr(ph), "")))) {
      return ph;
    } else if ((pairs === null)) {
      return finishParsedHeaders(h2parsedheadersWithHeaders(ph, hdrJoinFrags(frags, mapKeys(frags), h2parsedheadersHeaders(ph))), mode, seen);
    } else {
      const k = head(pairs)[0];
      const v = head(pairs)[1];
      const rest = tail(pairs);
      if ((!al_truthy(hdrNameOk(k)))) {
        return phFail(ph, "invalid header field name");
      } else if ((!al_truthy(hdrValueOk(v)))) {
        return phFail(ph, ("invalid header field value for " + k));
      } else if ((al_at(k, 0n) === 58n)) {
        if (al_truthy(seenReg)) {
          return phFail(ph, "pseudo-header after regular header");
        } else if ((mode === 2n)) {
          return phFail(ph, "pseudo-header in trailers");
        } else if (seen.has(k)) {
          return phFail(ph, ("duplicate pseudo-header " + k));
        } else if ((mode === 1n)) {
          if (al_equal(k, ":status")) {
            return parseHdrLoop(rest, mode, null, mapPut(seen, k, true), h2parsedheadersWithStatus(ph, parseStatus(v)), frags);
          } else {
            return phFail(ph, ("unknown response pseudo-header " + k));
          }
        } else {
          return parseHdrLoop(rest, mode, null, mapPut(seen, k, true), phSetReqPseudo(ph, k, v), frags);
        }
      } else if (al_truthy(connSpecificHdrP(k))) {
        return phFail(ph, ("connection-specific header " + k));
      } else if (((mode === 2n) && al_truthy(forbiddenTrailerP(k)))) {
        return phFail(ph, ("forbidden trailer header " + k));
      } else if (al_equal(k, "te")) {
        if (((!(al_equal(v, "trailers"))) || frags.has("te"))) {
          return phFail(ph, "TE other than single trailers");
        } else {
          return parseHdrLoop(rest, mode, true, seen, ph, hdrFragAdd(frags, k, v));
        }
      } else if (((mode === 0n) && al_equal(k, "host"))) {
        if ((frags.has("host") || (!al_truthy(authorityOk(v))))) {
          return phFail(ph, "duplicate or invalid host header");
        } else {
          return parseHdrLoop(rest, mode, true, seen, ph, hdrFragAdd(frags, k, v));
        }
      } else if (al_equal(k, "content-length")) {
        return parseHdrLoop(rest, mode, true, seen, phAddClen(ph, v), frags);
      } else {
        return parseHdrLoop(rest, mode, true, seen, ph, hdrFragAdd(frags, k, v));
      }
    }
  }

  /** Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed. */
  // local
  function finishParsedHeaders(ph: H2ParsedHeaders, mode: bigint, seen: ReadonlyMap<string, boolean>): H2ParsedHeaders {
    const method = h2parsedheadersMethod(ph);
    const path = h2parsedheadersPath(ph);
    const scheme = h2parsedheadersScheme(ph);
    const auth = h2parsedheadersAuthority(ph);
    const hdrs = h2parsedheadersHeaders(ph);
    const hostV = (hdrs.has("host") ? (hdrs.get("host") ?? null) : "");
    if ((mode === 1n)) {
      const st = h2parsedheadersStatus(ph);
      if ((st < 100n)) {
        return phFail(ph, "missing or invalid :status");
      } else if ((st === 101n)) {
        return phFail(ph, ":status 101 is not allowed in HTTP/2");
      } else if (((h2parsedheadersClen(ph) >= 0n) && ((st < 200n) || (st === 204n)))) {
        return phFail(ph, "content-length forbidden on 1xx/204 response");
      } else {
        return ph;
      }
    } else if ((mode === 2n)) {
      return ph;
    } else if (((!seen.has(":method")) || (al_len(method) === 0n))) {
      return phFail(ph, "missing :method");
    } else if ((seen.has(":authority") && hdrs.has("host") && (!(al_truthy(asciiCiEq(auth, hostV)))))) {
      return phFail(ph, "conflicting :authority and host");
    } else if (al_equal(method, "CONNECT")) {
      if ((seen.has(":scheme") || seen.has(":path") || (!al_truthy(hasPortP(auth))))) {
        return phFail(ph, "malformed CONNECT request");
      } else {
        return ph;
      }
    } else if (((!seen.has(":scheme")) || (!seen.has(":path")))) {
      return phFail(ph, "missing :scheme or :path");
    } else if (((al_len(path) === 0n) || (al_len(scheme) === 0n))) {
      return phFail(ph, "empty :path or :scheme");
    } else if ((al_truthy(httpSchemeP(scheme)) &&
      (!((al_at(path, 0n) === 47n) || (al_equal(method, "OPTIONS") && al_equal(path, "*")))))) {
      return phFail(ph, "invalid :path form for http/https");
    } else {
      return ph;
    }
  }

  /** Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers). */
  export function parseHeaderBlock(pairs: readonly [string, string][], mode: bigint): H2ParsedHeaders {
    return parseHdrLoop(pairs, mode, null, new Map(), makeH2parsedheaders("", "", "", "", "", -1n, new Map(), -1n), new Map());
  }

  /** Split s on LF bytes from i into a reversed list of pieces. */
  // local
  function splitLfLoop(s: string, i: bigint, start: bigint, n: bigint, acc: readonly string[]): readonly string[] {
    if ((i >= n)) {
      return cons(al_sub(s, start, n), acc);
    } else if ((al_at(s, i) === 10n)) {
      return splitLfLoop(s, al_wrap((i + 1n)), al_wrap((i + 1n)), n, cons(al_sub(s, start, i), acc));
    } else {
      return splitLfLoop(s, al_wrap((i + 1n)), start, n, acc);
    }
  }

  /** Append (name . value) pairs for each valid value piece onto acc (reversed order). */
  // local
  function pushHdrValues(name: string, vals: readonly string[], acc: readonly [string, string][]): readonly [string, string][] {
    if ((vals === null)) {
      return acc;
    } else {
      return pushHdrValues(name, tail(vals), (al_truthy(hdrValueOk(head(vals))) ? cons(cons(name, head(vals)), acc) : acc));
    }
  }

  /**
   * Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
   * pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
   * values containing NUL/CR/LF are dropped so handlers can never inject header lines.
   */
  export function mapToHeaderPairs(m: ReadonlyMap<string, string>, keys: readonly string[], acc: readonly [string, string][]): readonly [string, string][] {
    if ((keys === null)) {
      return reverse(acc);
    } else {
      const k = head(keys);
      const kl = stringDowncase(k);
      const v = (m.get(k) ?? null);
      if (((!al_truthy(hdrNameOk(kl))) ||
        (al_at(kl, 0n) === 58n) ||
        al_truthy(connSpecificHdrP(kl)) ||
        (al_equal(kl, "te") && (!(al_equal(v, "trailers")))))) {
        return mapToHeaderPairs(m, tail(keys), acc);
      } else if (al_equal(kl, "set-cookie")) {
        return mapToHeaderPairs(m, tail(keys), pushHdrValues(kl, reverse(splitLfLoop(v, 0n, 0n, al_len(v), null)), acc));
      } else {
        return mapToHeaderPairs(m, tail(keys), pushHdrValues(kl, [v], acc));
      }
    }
  }

  /** Remove all pending outbound DATA entries belonging to stream sid. */
  export function dropPendingStream(xs: readonly H2PendingData[], sid: bigint, acc: readonly H2PendingData[]): readonly H2PendingData[] {
    if ((xs === null)) {
      return reverse(acc);
    } else {
      const p = head(xs);
      if ((h2pendingdataSid(p) === sid)) {
        return dropPendingStream(tail(xs), sid, acc);
      } else {
        return dropPendingStream(tail(xs), sid, cons(p, acc));
      }
    }
  }

  /** Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes. */
  export function adjustStreamWins(swins: ReadonlyMap<bigint, bigint>, ks: readonly bigint[], delta: bigint): ReadonlyMap<bigint, bigint> {
    if ((ks === null)) {
      return swins;
    } else {
      const sid = head(ks);
      return adjustStreamWins(mapPut(swins, sid, al_wrap(((swins.get(sid) ?? null) + delta))), tail(ks), delta);
    }
  }

  /** Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2). */
  export function streamWinsOverflowP(swins: ReadonlyMap<bigint, bigint>, ks: readonly bigint[]): boolean {
    if ((ks === null)) {
      return null;
    } else if (((swins.get(head(ks)) ?? null) > 2147483647n)) {
      return true;
    } else {
      return streamWinsOverflowP(swins, tail(ks));
    }
  }

  /** Reply to an optional shutdown waiter. */
  /** @caps !actors */
  export function writerAck(replyTo: Pid<H2WriterAck> | null): boolean {
    if ((!(replyTo === null))) {
      send(replyTo, H2WDone(self()));
    }
    return true;
  }

  /** Reply with confirmed GOAWAY flush and transport close status to an optional waiter. */
  /** @caps !actors */
  export function writerAckClose(replyTo: Pid<H2WriterAck> | null, ok: boolean): boolean {
    if ((!(replyTo === null))) {
      send(replyTo, H2WCloseResult(self(), ok));
    }
    return true;
  }

  /** Fresh empty writer output batch. */
  export function outbufNew(): H2OutBuf {
    return makeH2outbuf(null, 0n, 0n, null);
  }

  /** Append one encoded frame to the batch, keeping wire order. */
  export function outbufPush(ob: H2OutBuf, wire: string): H2OutBuf {
    return makeH2outbuf(
      cons(wire, h2outbufChunks(ob)),
      al_wrap((h2outbufBytes(ob) + al_len(wire))),
      al_wrap((h2outbufFrames(ob) + 1n)),
      h2outbufEvs(ob)
    );
  }

  /** Defer one coordinator event until the bytes buffered so far have been flushed. */
  export function outbufDefer(ob: H2OutBuf, ev: bigint): H2OutBuf {
    return h2outbufWithEvs(ob, cons(ev, h2outbufEvs(ob)));
  }

  /** Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver. */
  export function outbufDropBytes(ob: H2OutBuf): H2OutBuf {
    return makeH2outbuf(null, 0n, 0n, h2outbufEvs(ob));
  }

  /** Concatenate the batch into the single byte string handed to one transport write. */
  export function outbufWire(ob: H2OutBuf): string {
    const cs = h2outbufChunks(ob);
    if (((!(cs === null)) && (tail(cs) === null))) {
      return head(cs);
    } else {
      return bytesConcat(reverse(cs));
    }
  }

  /** Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame). */
  export function outbufFitsP(ob: H2OutBuf, n: bigint, cap: bigint): boolean {
    const cur = h2outbufBytes(ob);
    return (
      al_bool((cur === 0n)) ||
      (al_bool((n >= 0n)) && (al_bool((cur <= cap)) && al_bool((n <= al_wrap((cap - cur))))))
    );
  }

  /** Return t when the batch reached its byte cap or 64 frames and must be flushed now. */
  export function outbufFullP(ob: H2OutBuf, cap: bigint): boolean {
    return (al_bool((h2outbufBytes(ob) >= cap)) || al_bool((h2outbufFrames(ob) >= 64n)));
  }

  /**
   * Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
   * least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
   * otherwise size a fresh cap-sized frame that flushes the batch first.
   */
  export function outbufDataLimit(ob: H2OutBuf, cap: bigint, rem: bigint): bigint {
    const fill = al_wrap((al_wrap((cap - h2outbufBytes(ob))) - 9n));
    if (((fill >= rem) || (fill >= 1024n))) {
      return fill;
    } else {
      return al_wrap((cap - 9n));
    }
  }

  /** Return t when nothing is buffered and no event awaits a flush. */
  export function outbufIdleP(ob: H2OutBuf): boolean {
    return (al_bool((h2outbufChunks(ob) === null)) && al_bool((h2outbufEvs(ob) === null)));
  }

  /**
   * Block until the coordinator grants more read credit, returning -1 once it tells this reader to
   * stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
   * connection; the timeout is only a last resort for a coordinator that died without one.
   */
  /** @caps !actors */
  export function readerAwaitCredit(credits: bigint): bigint {
    if ((credits > 0n)) {
      return credits;
    } else {
      const __xar_msg = recvTimeout(30000n); // recv-match
      if (__xar_msg === null) {
        return 1n;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2RdCredit")) {
          const n = __xar_m.n;
          return al_wrap((credits + n));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2RdStop")) {
          return -1n;
        }
        return null;
      }
    }
  }

  /** Sum the byte lengths of a list of header block fragments. */
  // local
  function chunksTotalLen(xs: readonly string[], acc: bigint): bigint {
    if ((xs === null)) {
      return acc;
    } else {
      return chunksTotalLen(tail(xs), al_wrap((acc + al_len(head(xs)))));
    }
  }

  /**
   * Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
   * bound that stops CONTINUATION floods from growing memory without limit.
   */
  export function headerBlockTooBig(chunks: readonly string[]): boolean {
    return (al_bool((al_len(chunks) > 64n)) || al_bool((chunksTotalLen(chunks, 0n) > 262144n)));
  }

  /** Set bit in the active-stream bit set for sid. */
  export function activeSet(act: ReadonlyMap<bigint, bigint>, sid: bigint, bit: bigint): ReadonlyMap<bigint, bigint> {
    return mapPut(act, sid, (al_map_get_or(act, sid, 0n) | bit));
  }

  /** Clear bit for sid, dropping the entry once neither the stream nor its handler is live. */
  export function activeClear(act: ReadonlyMap<bigint, bigint>, sid: bigint, bit: bigint): ReadonlyMap<bigint, bigint> {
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
  export function srvIdleP(ss: H2SrvState, sid: bigint): boolean {
    return (al_bool(((sid & 1n) === 0n)) || al_bool((sid > h2srvstateLastSid(ss))));
  }

  /**
   * Tell this connection's reader to exit, so a reader parked on credit never outlives its
   * coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
   */
  /** @caps !actors */
  export function srvWakeReader(ss: H2SrvState): boolean {
    send(h2srvstateReader(ss), H2RdStop());
    return true;
  }

  /** Send a connection error GOAWAY and end the coordinator (nil result). */
  /** @caps !actors */
  export function srvGoaway(ss: H2SrvState, code: bigint, detail: string): H2SrvState | null {
    send(h2srvstateWriter(ss), H2WGoAwayAndClose(h2srvstateLastSid(ss), code, detail, null));
    srvWakeReader(ss);
    return null;
  }

  /** Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget. */
  export function srvDropStream(ss: H2SrvState, sid: bigint): H2SrvState {
    const streams = h2srvstateStreams(ss);
    if ((!streams.has(sid))) {
      return ss;
    } else {
      return h2srvstateWithStreams(
        h2srvstateWithBuffered(
          ss,
          fxMax(0n, al_wrap((h2srvstateBuffered(ss) - h2srvstreamRecvBytes((streams.get(sid) ?? null)))))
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
  /** @caps (!io !actors) */
  function srvLingerDrain(ss: H2SrvState, deadlineNs: bigint): boolean {
    const rem = al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n));
    if ((rem <= 0n)) {
      return true;
    } else {
      const __xar_msg = recvTimeout(rem); // recv-match
      if (__xar_msg === null) {
        return true;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2SrvInFrame")) {
          const _f = __xar_m.frame;
          send(h2srvstateReader(ss), H2RdCredit(1n));
          return srvLingerDrain(ss, deadlineNs);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2SrvInEof")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2SrvInErr")) {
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
  /** @caps (!io !actors) */
  function srvGoawayCalm(ss: H2SrvState, detail: string): H2SrvState | null {
    send(h2srvstateWriter(ss), H2WGoAway(h2srvstateLastSid(ss), 11n, detail));
    srvLingerDrain(ss, al_wrap((sysTimeNs() + 300000000n)));
    send(h2srvstateWriter(ss), H2WStop(null));
    srvWakeReader(ss);
    return null;
  }

  /**
   * Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
   * replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
   * the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
   * connection instead of queueing replies without bound.
   */
  // local
  /** @caps (!io !actors) */
  function srvCtlReserve(ss: H2SrvState): H2SrvState | null {
    const nrecv = al_wrap((h2srvstateCtlRecv(ss) + 1n));
    if (((h2srvstateCtlPending(ss) >= acrH2MaxPendingCtl()) || (nrecv > acrH2MaxCtlFrames()))) {
      return srvGoawayCalm(ss, "control frame flood");
    } else {
      return h2srvstateWithCtlRecv(h2srvstateWithCtlPending(ss, al_wrap((h2srvstateCtlPending(ss) + 1n))), nrecv);
    }
  }

  /** Queue one reserved control reply for the writer. */
  // local
  /** @caps !actors */
  function srvCtlEmit(ss: H2SrvState, wire: string): H2SrvState {
    send(h2srvstateWriter(ss), H2WSendCtl(wire));
    return ss;
  }

  /** Reserve credit for one control reply and queue it. */
  /** @caps (!io !actors) */
  export function srvSendCtl(ss: H2SrvState, wire: string): H2SrvState | null {
    const res = srvCtlReserve(ss);
    if ((res === null)) {
      return null;
    } else {
      return srvCtlEmit(res, wire);
    }
  }

  /**
   * Count one consumed frame and refill the reader's credit window in batches, bounding how far the
   * reader may run ahead of this coordinator.
   */
  /** @caps !actors */
  export function srvGrantCredit(ss: H2SrvState): H2SrvState {
    const n = al_wrap((h2srvstateRdConsumed(ss) + 1n));
    if ((n < readerRefill())) {
      return h2srvstateWithRdConsumed(ss, n);
    } else {
      send(h2srvstateReader(ss), H2RdCredit(n));
      return h2srvstateWithRdConsumed(ss, 0n);
    }
  }

  /** Reset stream sid with err-code and drop its receive state and open bit. */
  /** @caps !actors */
  export function srvResetStream(ss: H2SrvState, sid: bigint, errCode: bigint): H2SrvState {
    send(h2srvstateWriter(ss), H2WCancelAndReset(sid, errCode));
    return h2srvstateWithActive(srvDropStream(ss, sid), activeClear(h2srvstateActive(ss), sid, 1n));
  }

  /** True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000). */
  // local
  function srvRstFloodedP(ss: H2SrvState): boolean {
    return al_bool((h2srvstateRstRecv(ss) > al_wrap(((h2srvstateStreamsOpened(ss) >> 1n) + 1000n))));
  }

  /**
   * Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
   * terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
   */
  // local
  /** @caps (!io !actors) */
  function srvCountRst(ss: H2SrvState): H2SrvState | null {
    const ss1 = h2srvstateWithRstRecv(ss, al_wrap((h2srvstateRstRecv(ss) + 1n)));
    if (al_truthy(srvRstFloodedP(ss1))) {
      return srvGoawayCalm(ss, "rapid reset flood");
    } else {
      return ss1;
    }
  }

  /** Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap. */
  /** @caps (!io !actors) */
  export function srvResetStreamChecked(ss: H2SrvState, sid: bigint, errCode: bigint): H2SrvState | null {
    const __xar_t18_tmp502 = srvCountRst(ss);
    if ((__xar_t18_tmp502 === null)) {
      return null;
    } else {
      const ss1 = __xar_t18_tmp502;
      return srvResetStream(ss1, sid, errCode);
    }
  }

  /** Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap. */
  /** @caps (!io !actors) */
  export function srvCheckWriterFlood(ss: H2SrvState): H2SrvState | null {
    if (al_truthy(srvRstFloodedP(ss))) {
      return srvGoawayCalm(ss, "rapid reset flood");
    } else {
      return ss;
    }
  }

  /** Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset). */
  /** @caps !actors */
  export function srvApplyWriterEv(ss: H2SrvState, sid: bigint, kind: bigint): H2SrvState {
    const ss1 = h2srvstateWithActive(ss, activeClear(h2srvstateActive(ss), sid, 1n));
    if ((kind === 1n)) {
      return h2srvstateWithRstRecv(srvDropStream(ss1, sid), al_wrap((h2srvstateRstRecv(ss1) + 1n)));
    } else {
      return ss1;
    }
  }

  /** Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order. */
  /** @caps !actors */
  export function srvApplyWriterEvs(ss: H2SrvState, evs: readonly bigint[]): H2SrvState {
    if ((evs === null)) {
      return ss;
    } else {
      const ev = head(evs);
      if ((ev < 0n)) {
        return srvApplyWriterEvs(h2srvstateWithCtlPending(ss, fxMax(0n, al_wrap((h2srvstateCtlPending(ss) - 1n)))), tail(evs));
      } else {
        return srvApplyWriterEvs(srvApplyWriterEv(ss, al_wrap(al_div(ev, 2n)), (ev & 1n)), tail(evs));
      }
    }
  }

  /**
   * At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
   * a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
   */
  /** @caps !actors */
  export function srvAwaitSlot(ss: H2SrvState, ms: bigint): H2SrvState {
    if (((al_len(h2srvstateActive(ss)) < h2srvstateMaxStreams(ss)) || (ms <= 0n))) {
      return ss;
    } else {
      const __xar_msg = recvTimeout(ms); // recv-match
      if (__xar_msg === null) {
        return ss;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2SrvWriterEv")) {
          const sid = __xar_m.sid;
          const kind = __xar_m.kind;
          return srvAwaitSlot(srvApplyWriterEv(ss, sid, kind), ms);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2SrvWriterEvs")) {
          const evs = __xar_m.evs;
          return srvAwaitSlot(srvApplyWriterEvs(ss, evs), ms);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2SrvWorkerDone")) {
          const sid = __xar_m.sid;
          const w = __xar_m.w;
          const reuse = __xar_m.reuse;
          return srvAwaitSlot(srvWorkerDone(ss, sid, w, reuse), ms);
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (h2srvstateWorkers(ss).has(p)) {
            return srvAwaitSlot(srvWorkerDown(ss, p), ms);
          }
        }
        return null;
      }
    }
  }

  /** Clear any pending CONTINUATION accumulation. */
  export function srvClearCont(ss: H2SrvState): H2SrvState {
    return h2srvstateWithContEs(h2srvstateWithContChunks(h2srvstateWithContSid(ss, 0n), null), null);
  }

  /** Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting. */
  export function srvNoteOpen(ss: H2SrvState): H2SrvState {
    return h2srvstateWithStreamsOpened(ss, al_wrap((h2srvstateStreamsOpened(ss) + 1n)));
  }

  /**
   * Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
   * (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
   */
  /** @caps (!io !actors) */
  export function srvOnRst(ss: H2SrvState, sid: bigint): H2SrvState | null {
    const __xar_t18_tmp502 = srvCountRst(ss);
    if ((__xar_t18_tmp502 === null)) {
      return null;
    } else {
      const ss1 = __xar_t18_tmp502;
      send(h2srvstateWriter(ss1), H2WCancelStream(sid));
      return srvWorkerCancel(h2srvstateWithActive(srvDropStream(ss1, sid), activeClear(h2srvstateActive(ss1), sid, 1n)), sid);
    }
  }

  /** Handle a non-ACK SETTINGS frame from the client. */
  /** @caps (!io !actors) */
  export function srvOnSettings(ss: H2SrvState, payload: string): H2SrvState | null {
    const ht0 = h2srvstatePeerHdrTbl(ss);
    const iw0 = h2srvstatePeerInitWin(ss);
    const sv = parseSettingsForRole(
      payload,
      0n,
      al_len(payload),
      makeH2settingsvals(true, 0n, ht0, iw0, h2srvstatePeerMaxFrame(ss), 0n, ht0, iw0),
      null
    );
    if ((!al_truthy(h2settingsvalsOk(sv)))) {
      return srvGoaway(ss, h2settingsvalsErrCode(sv), "invalid SETTINGS");
    } else {
      const acked = srvCtlReserve(ss);
      if ((acked === null)) {
        return null;
      } else {
        const writer = h2srvstateWriter(acked);
        send(
          writer,
          H2WPeerSettings(
            h2settingsvalsMaxFrame(sv),
            h2settingsvalsInitWin(sv),
            h2settingsvalsHdrTbl(sv),
            h2settingsvalsMinHdrTbl(sv),
            h2settingsvalsPeakInitWin(sv)
          )
        );
        srvCtlEmit(acked, acrH2FrameSettingsAck());
        return h2srvstateWithGotSettings(
          h2srvstateWithPeerHdrTbl(
            h2srvstateWithPeerInitWin(
              h2srvstateWithPeerMaxFrame(acked, h2settingsvalsMaxFrame(sv)),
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
  /** @caps !actors */
  export function stopAllSrvConns(conns: readonly Pid<H2SrvCoordMsg>[]): boolean {
    if ((conns === null)) {
      return true;
    } else {
      send(head(conns), H2SrvStopConn());
      return stopAllSrvConns(tail(conns));
    }
  }

  /** After asking the accepter to stop, close every descriptor it still hands over until it confirms exit. */
  /** @caps (!io !actors) */
  export function h2SrvMgrDrain(): boolean {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2MgrAccept")) {
        const cfd = __xar_m.cfd;
        net.acrTcpClose(cfd);
        return h2SrvMgrDrain();
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2MgrAccepterDone")) {
        return true;
      }
      return null;
    }
  }

  /**
   * TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
   * accept, and the manager is told when the loop has exited.
   */
  /** @caps (!io !actors) */
  export function h2AcceptLoop(lfd: bigint, mgr: Pid<H2SrvMgrMsg>): string {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      const cfd = net.acrTcpAcceptOpt(lfd, 200n);
      if ((!(cfd === null))) {
        send(mgr, H2MgrAccept(cfd));
      }
      return h2AcceptLoop(lfd, mgr);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2AcceptStop")) {
        send(mgr, H2MgrAccepterDone());
        return sym("stopped");
      }
      return null;
    }
  }

  /** Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending. */
  // local
  function srvRetiredTag(): bigint {
    return -1152921504606846976n;
  }

  /** Idle workers a connection keeps for reuse: at most 32 and never more than max-streams. */
  export function srvPoolCap(ss: H2SrvState): bigint {
    return fxMin(32n, h2srvstateMaxStreams(ss));
  }

  /**
   * Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
   * pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
   * minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
   */
  // local
  function srvReuseMaxBody(): bigint {
    return 65535n;
  }

  /**
   * True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
   * so its worker may be pooled.
   */
  export function srvSmallJobP(reqBody: string, respBody: string): boolean {
    return (
      al_bool((al_len(reqBody) <= srvReuseMaxBody())) &&
      al_bool((al_len(respBody) <= srvReuseMaxBody()))
    );
  }

  /** Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one). */
  export function srvWorkerTake(ss: H2SrvState): Pid<H2WorkerMsg> | null {
    const idle = h2srvstateIdle(ss);
    if ((idle === null)) {
      return null;
    } else {
      return head(idle);
    }
  }

  /** Record worker w (the pooled head or a freshly spawned one) as running stream sid. */
  export function srvWorkerAssign(ss: H2SrvState, w: Pid<H2WorkerMsg>, sid: bigint): H2SrvState {
    const idle = h2srvstateIdle(ss);
    return h2srvstateWithWsid(
      h2srvstateWithWorkers(
        h2srvstateWithIdle(ss, (((!(idle === null)) && al_equal(head(idle), w)) ? tail(idle) : idle)),
        mapPut(h2srvstateWorkers(ss), w, sid)
      ),
      mapPut(h2srvstateWsid(ss), sid, w)
    );
  }

  /**
   * After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
   * runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
   */
  export function srvWorkerCancel(ss: H2SrvState, sid: bigint): H2SrvState {
    const m = h2srvstateWsid(ss);
    if ((!m.has(sid))) {
      return ss;
    } else {
      return h2srvstateWithWsid(
        h2srvstateWithWorkers(ss, mapPut(h2srvstateWorkers(ss), (m.get(sid) ?? null), al_wrap((0n - sid)))),
        mapDel(m, sid)
      );
    }
  }

  /** Tell worker w to exit, keeping it tracked until its down notice arrives. */
  // local
  /** @caps !actors */
  function srvRetireWorker(ss: H2SrvState, w: Pid<H2WorkerMsg>): H2SrvState {
    send(w, H2WkStop());
    return h2srvstateWithWorkers(ss, mapPut(h2srvstateWorkers(ss), w, srvRetiredTag()));
  }

  /** Remove pid p from a worker list. */
  // local
  function removePid(xs: readonly Pid<H2WorkerMsg>[], p: Pid<H2WorkerMsg>, acc: readonly Pid<H2WorkerMsg>[]): readonly Pid<H2WorkerMsg>[] {
    if ((xs === null)) {
      return reverse(acc);
    } else if (al_equal(head(xs), p)) {
      return removePid(tail(xs), p, acc);
    } else {
      return removePid(tail(xs), p, cons(head(xs), acc));
    }
  }

  /**
   * A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
   * bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
   * when the stream was reset, or when the job carried a large body (reuse nil).
   */
  /** @caps !actors */
  export function srvWorkerDone(ss: H2SrvState, sid: bigint, w: Pid<H2WorkerMsg>, reuse: boolean): H2SrvState {
    const workers = h2srvstateWorkers(ss);
    const st = al_map_get_or(workers, w, 0n);
    if ((!((st === sid) || (st === al_wrap((0n - sid)))))) {
      return ss;
    } else {
      const ss1 = h2srvstateWithWsid(
        h2srvstateWithActive(ss, activeClear(h2srvstateActive(ss), sid, 2n)),
        mapDel(h2srvstateWsid(ss), sid)
      );
      if ((al_truthy(reuse) && (st === sid) && (al_len(h2srvstateIdle(ss1)) < srvPoolCap(ss1)))) {
        send(w, H2WkPooled());
        return h2srvstateWithIdle(h2srvstateWithWorkers(ss1, mapPut(workers, w, 0n)), cons(w, h2srvstateIdle(ss1)));
      } else {
        return srvRetireWorker(ss1, w);
      }
    }
  }

  /**
   * A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
   * (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
   * a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
   */
  /** @caps !actors */
  export function srvWorkerDown(ss: H2SrvState, p: Pid<H2WorkerMsg>): H2SrvState {
    const st = (h2srvstateWorkers(ss).get(p) ?? null);
    const ss1 = h2srvstateWithWorkers(ss, mapDel(h2srvstateWorkers(ss), p));
    if ((st === srvRetiredTag())) {
      return ss1;
    } else if ((st === 0n)) {
      return h2srvstateWithIdle(ss1, removePid(h2srvstateIdle(ss1), p, null));
    } else if ((st > 0n)) {
      send(h2srvstateWriter(ss1), H2WResetIfOpen(st, 2n));
      return h2srvstateWithWsid(
        h2srvstateWithActive(ss1, activeClear(h2srvstateActive(ss1), st, 3n)),
        mapDel(h2srvstateWsid(ss1), st)
      );
    } else {
      return h2srvstateWithActive(ss1, activeClear(h2srvstateActive(ss1), al_wrap((0n - st)), 2n));
    }
  }

  /**
   * An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
   * already sent to it wins, and the worker serves that job instead).
   */
  /** @caps !actors */
  export function srvWorkerIdleExit(ss: H2SrvState, w: Pid<H2WorkerMsg>): H2SrvState {
    const workers = h2srvstateWorkers(ss);
    if ((workers.has(w) && ((workers.get(w) ?? null) === 0n))) {
      return srvRetireWorker(h2srvstateWithIdle(ss, removePid(h2srvstateIdle(ss), w, null)), w);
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
  /** @caps (!io !actors) */
  export function srvWorkerVerdict(coord: Pid<H2SrvCoordMsg>, deadlineNs: bigint, remMs: bigint): boolean {
    if ((remMs <= 0n)) {
      return null;
    } else {
      const __xar_msg = recvTimeout(remMs); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2WkPooled")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H2WkStop")) {
          return null;
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, coord)) {
            return null;
          }
        }
        return srvWorkerVerdict(coord, deadlineNs, al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n)));
      }
    }
  }

  /** Send a stop to each worker in ws. */
  // local
  /** @caps !actors */
  function stopWorkerList(ws: readonly Pid<H2WorkerMsg>[]): boolean {
    if ((ws === null)) {
      return true;
    } else {
      send(head(ws), H2WkStop());
      return stopWorkerList(tail(ws));
    }
  }

  /**
   * Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
   * as their handler returns (the closed writer drops their responses).
   */
  /** @caps !actors */
  export function srvStopWorkers(ss: H2SrvState): boolean {
    return stopWorkerList(mapKeys(h2srvstateWorkers(ss)));
  }

  /**
   * Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
   * Returns #(hblock new-hpack new-rcache).
   */
  export function respHpackEncode(hp: Hpackctx, rc: H2RespHpCache | null, st: bigint, headers: ReadonlyMap<string, string>): [string, Hpackctx, H2RespHpCache | null] {
    if (((!(rc === null)) &&
      (h2resphpcacheSt(rc) === st) &&
      al_eq(h2resphpcacheHp(rc), hp) &&
      (al_len(headers) === al_len(h2resphpcacheHdrs(rc))) &&
      al_equal(h2resphpcacheHdrs(rc), headers))) {
      return [h2resphpcacheBlk(rc), hp, rc];
    } else {
      const sts = ((st === 200n) ? "200" : al_str(st));
      const reg = mapToHeaderPairs(headers, mapKeys(headers), null);
      const enc = acrH2HpackEncode(hp, cons(cons(":status", sts), reg), true);
      const hp1 = tail(enc);
      return [head(enc), hp1, (al_eq(hp1, hp) ? makeH2resphpcache(st, headers, hp1, head(enc)) : rc)];
    }
  }

  /**
   * Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
   * :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
   */
  // local
  function respEarlyHintsInfo(st: bigint, headers: ReadonlyMap<string, string>): ReadonlyMap<string, string> | null {
    const v = (headers.get(":early-hints") ?? null);
    if ((stringp(v) && (al_len(v) > 0n) && (st >= 200n) && (st <= 399n) && (!(st === 304n)))) {
      return new Map<any, any>([["link", v]]);
    } else {
      return null;
    }
  }

  /** The final response fields without the reserved :early-hints key (zero copy when it is absent). */
  // local
  function respStripEarlyHints(headers: ReadonlyMap<string, string>): ReadonlyMap<string, string> {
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
  /** @caps !actors */
  export function srvSendResp(writer: Pid<H2WriterCmd>, sid: bigint, status: bigint, headers: ReadonlyMap<string, string>, body: string): boolean {
    {
      const __xar_t18_tmp502 = respEarlyHintsInfo(status, headers);
      if ((__xar_t18_tmp502 === null)) {
        null;
      } else {
        const info = __xar_t18_tmp502;
        send(writer, H2WSendInfo(sid, info));
      }
    }
    send(writer, H2WSendResp(sid, status, respStripEarlyHints(headers), body));
    return true;
  }

}

