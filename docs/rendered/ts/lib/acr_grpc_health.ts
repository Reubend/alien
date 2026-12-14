// [Alien pure view (ts) | 29 fns, 7 structs | 16 effectful]
// effects: spawn=2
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as pb from "./acr_proto";

import * as _cu from "./common_util";

import * as grpc from "./acr_grpc";

import * as result from "./result";

export namespace acr_grpc_health {
  // export: grpc-health-unknown, grpc-health-serving, grpc-health-not-serving, grpc-health-service-unknown, grpc-health-status-name, grpc-health-encode-req, grpc-health-decode-req, grpc-health-encode-resp, grpc-health-decode-resp, grpchealth, grpchealthcheckres, make-grpchealthcheckres, grpchealthcheckres-grpc-status, grpchealthcheckres-serving-status, grpchealthcheckres-message, grpc-health-new, grpc-health-set, grpc-health-del, grpc-health-get, grpc-health-stop, grpc-health-mount, grpc-health-check

  /** HealthCheckResponse.ServingStatus UNKNOWN (0). */
  export function grpcHealthUnknown(): bigint {
    return 0n;
  }

  /** HealthCheckResponse.ServingStatus SERVING (1). */
  export function grpcHealthServing(): bigint {
    return 1n;
  }

  /** HealthCheckResponse.ServingStatus NOT_SERVING (2). */
  export function grpcHealthNotServing(): bigint {
    return 2n;
  }

  /** HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3). */
  export function grpcHealthServiceUnknown(): bigint {
    return 3n;
  }

  /** Canonical enum name of a ServingStatus code. */
  export function grpcHealthStatusName(status: bigint): string {
    if ((status === 0n)) {
      return "UNKNOWN";
    } else if ((status === 1n)) {
      return "SERVING";
    } else if ((status === 2n)) {
      return "NOT_SERVING";
    } else if ((status === 3n)) {
      return "SERVICE_UNKNOWN";
    } else {
      return ("STATUS_" + al_str(status));
    }
  }

  /** Validate RFC 3629 UTF-8 encoding of string s over [i, n), rejecting overlongs and surrogates. */
  // local
  function utf8ValidLoop(s: string, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      const b0 = al_at(s, i);
      if ((b0 <= 127n)) {
        return utf8ValidLoop(s, al_wrap((i + 1n)), n);
      } else if (((b0 >= 194n) && (b0 <= 223n))) {
        return (
          (al_wrap((i + 2n)) <= n)
            ? (
              al_truthy(_cu.utf8ContP(al_at(s, al_wrap((i + 1n)))))
                ? utf8ValidLoop(s, al_wrap((i + 2n)), n)
                : null
            )
            : null
        );
      } else if (((b0 >= 224n) && (b0 <= 239n))) {
        return (
          (al_wrap((i + 3n)) <= n)
            ? (() => {
              const b1 = al_at(s, al_wrap((i + 1n)));
              const b2 = al_at(s, al_wrap((i + 2n)));
              return (
                al_truthy(_cu.utf8ContP(b2))
                  ? (
                    al_truthy(((b0 === 224n) ? (al_bool((b1 >= 160n)) && al_bool((b1 <= 191n))) : ((b0 === 237n) ? (al_bool((b1 >= 128n)) && al_bool((b1 <= 159n))) : _cu.utf8ContP(b1))))
                      ? utf8ValidLoop(s, al_wrap((i + 3n)), n)
                      : null
                  )
                  : null
              );
            })()
            : null
        );
      } else if (((b0 >= 240n) && (b0 <= 244n))) {
        return (
          (al_wrap((i + 4n)) <= n)
            ? (() => {
              const b1 = al_at(s, al_wrap((i + 1n)));
              const b2 = al_at(s, al_wrap((i + 2n)));
              const b3 = al_at(s, al_wrap((i + 3n)));
              return (
                al_truthy(_cu.utf8ContP(b2))
                  ? (
                    al_truthy(_cu.utf8ContP(b3))
                      ? (
                        al_truthy(((b0 === 240n) ? (al_bool((b1 >= 144n)) && al_bool((b1 <= 191n))) : ((b0 === 244n) ? (al_bool((b1 >= 128n)) && al_bool((b1 <= 143n))) : _cu.utf8ContP(b1))))
                          ? utf8ValidLoop(s, al_wrap((i + 4n)), n)
                          : null
                      )
                      : null
                  )
                  : null
              );
            })()
            : null
        );
      } else {
        return null;
      }
    }
  }

  /** Find the LAST occurrence of field number num in fields (proto3 scalar last-wins semantics). */
  // local
  function findLastField(fields: readonly pb.Protofield[], num: bigint, best: pb.Protofield | null): pb.Protofield | null {
    if ((fields === null)) {
      return best;
    } else {
      const f = head(fields);
      return findLastField(tail(fields), num, ((pb.protofieldNum(f) === num) ? f : best));
    }
  }

  /** Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8. */
  // local
  function utf8TruncPos(s: string, cut: bigint): bigint {
    if (((cut <= 0n) || (!(al_truthy(_cu.utf8ContP(al_at(s, cut))))))) {
      return cut;
    } else {
      return utf8TruncPos(s, al_wrap((cut - 1n)));
    }
  }

  /** Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes. */
  // local
  function safeEchoService(svc: string): string {
    if ((al_len(svc) <= 128n)) {
      return svc;
    } else {
      return (al_sub(svc, 0n, utf8TruncPos(svc, 125n)) + "...");
    }
  }

  /** Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string). */
  export function grpcHealthEncodeReq(service: string): string {
    if ((al_len(service) === 0n)) {
      return "";
    } else {
      const __xar_m = pb.protoFieldString(1n, service);
      if (false) {
        return w;
      }
      if (false) {
        throw new Error(("grpc-health-encode-req: " + e));
      }
      return null;
    }
  }

  /** Decode HealthCheckRequest { string service = 1; } with proto3 last-wins and UTF-8 validation. */
  export function grpcHealthDecodeReq(wire: string): Result<string, string> {
    if ((al_len(wire) === 0n)) {
      return ok("");
    } else {
      const __xar_m = pb.protoDecodeMessage(wire);
      if (false) {
        return err(("invalid HealthCheckRequest: " + e));
      }
      if (false) {
        const f = findLastField(fields, 1n, null);
        if ((f === null)) {
          return ok("");
        } else {
          const __xar_m_2 = pb.protofieldVal(f);
          if (false) {
            if (al_truthy(utf8ValidLoop(s, 0n, al_len(s)))) {
              return ok(s);
            } else {
              return err("HealthCheckRequest.service is not valid UTF-8");
            }
          }
          return err("HealthCheckRequest.service must be length-delimited string");
        }
      }
      return null;
    }
  }

  /** Encode HealthCheckResponse { ServingStatus status = 1; } (proto3 omits default 0 = UNKNOWN). */
  export function grpcHealthEncodeResp(status: bigint): string {
    if ((status === 0n)) {
      return "";
    } else {
      const __xar_m = pb.protoFieldVarint(1n, status);
      if (false) {
        return w;
      }
      if (false) {
        throw new Error(("grpc-health-encode-resp: " + e));
      }
      return null;
    }
  }

  /** Decode HealthCheckResponse { ServingStatus status = 1; } with proto3 last-wins semantics. */
  export function grpcHealthDecodeResp(wire: string): Result<bigint, string> {
    if ((al_len(wire) === 0n)) {
      return ok(0n);
    } else {
      const __xar_m = pb.protoDecodeMessage(wire);
      if (false) {
        return err(("invalid HealthCheckResponse: " + e));
      }
      if (false) {
        const f = findLastField(fields, 1n, null);
        if ((f === null)) {
          return ok(0n);
        } else {
          const __xar_m_2 = pb.protofieldVal(f);
          if (false) {
            return pb.protoU64ToI64(u);
          }
          return err("HealthCheckResponse.status must be varint");
        }
      }
      return null;
    }
  }

  /** Monotonic token generator messages for correlating health registry replies. */
  export type HTokReply = { tag: "HTokVal"; tok: bigint };
  export function HTokVal(tok: bigint): HTokReply { return { tag: "HTokVal", tok }; }

  export type HTokCmd = { tag: "HTokNext"; replyTo: Pid<HTokReply> } | { tag: "HTokStop" };
  export function HTokNext(replyTo: Pid<HTokReply>): HTokCmd { return { tag: "HTokNext", replyTo }; }
  export function HTokStop(): HTokCmd { return { tag: "HTokStop" }; }

  /** Replies returned by the health registry actor. */
  export type HealthReply = { tag: "HealthVal"; tok: bigint; found: boolean; status: bigint } | { tag: "HealthAck"; tok: bigint; ok: boolean };
  export function HealthVal(tok: bigint, found: boolean, status: bigint): HealthReply { return { tag: "HealthVal", tok, found, status }; }
  export function HealthAck(tok: bigint, ok: boolean): HealthReply { return { tag: "HealthAck", tok, ok }; }

  /** Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable. */
  export type HealthLookupRes = { tag: "HealthFound"; status: bigint } | { tag: "HealthNotFound" } | { tag: "HealthUnavailable" };
  export function HealthFound(status: bigint): HealthLookupRes { return { tag: "HealthFound", status }; }
  export function HealthNotFound(): HealthLookupRes { return { tag: "HealthNotFound" }; }
  export function HealthUnavailable(): HealthLookupRes { return { tag: "HealthUnavailable" }; }

  /** Commands accepted by the health registry actor. */
  export type HealthCmd = { tag: "HealthSet"; tok: bigint; service: string; status: bigint; replyTo: Pid<HealthReply> } | { tag: "HealthDel"; tok: bigint; service: string; replyTo: Pid<HealthReply> } | { tag: "HealthLookup"; tok: bigint; service: string; replyTo: Pid<HealthReply> } | { tag: "HealthStop"; tok: bigint; replyTo: Pid<HealthReply> };
  export function HealthSet(tok: bigint, service: string, status: bigint, replyTo: Pid<HealthReply>): HealthCmd { return { tag: "HealthSet", tok, service, status, replyTo }; }
  export function HealthDel(tok: bigint, service: string, replyTo: Pid<HealthReply>): HealthCmd { return { tag: "HealthDel", tok, service, replyTo }; }
  export function HealthLookup(tok: bigint, service: string, replyTo: Pid<HealthReply>): HealthCmd { return { tag: "HealthLookup", tok, service, replyTo }; }
  export function HealthStop(tok: bigint, replyTo: Pid<HealthReply>): HealthCmd { return { tag: "HealthStop", tok, replyTo }; }

  /** Handle to a running concurrency-safe gRPC health registry actor. */
  export interface GrpcHealth {
    readonly pid: Pid<HealthCmd>;
    readonly tokGen: Pid<HTokCmd>;
  }

  /** Client result of a grpc.health.v1.Health/Check call. */
  export interface GrpcHealthCheckRes {
    readonly grpcStatus: bigint;
    readonly servingStatus: bigint;
    readonly message: string;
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

  /** Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives. */
  // local
  /** @caps !actors */
  function htokLoop(seq: bigint, hp: Pid<HealthCmd>): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "HTokNext")) {
      const replyTo = __xar_msg.replyTo;
      send(replyTo, HTokVal(seq));
      return htokLoop(al_wrap((seq + 1n)), hp);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "HTokStop")) {
      return sym("stopped");
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, hp)) {
        return sym("stopped");
      }
    }
    return null;
  }

  /** Wait up to rem-ms for an HTokVal reply, checking tok-gen liveness on short slices so a stopped registry never stalls. */
  // local
  /** @caps !actors */
  function awaitHtok(tg: Pid<HTokCmd>, slice: bigint, rem: bigint): bigint {
    const w = ((rem < slice) ? rem : slice);
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return -1n;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HTokVal")) {
          const t0 = __xar_m.tok;
          return t0;
        }
        return null;
      }
    })();
    if ((got >= 0n)) {
      return got;
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return -1n;
    } else if (al_truthy(__acr_rt_pid_alive(tg))) {
      return awaitHtok(tg, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return -1n;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HTokVal")) {
          const t0 = __xar_m.tok;
          return t0;
        }
        return null;
      }
    }
  }

  /** Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped. */
  // local
  /** @caps !actors */
  function nextHealthTok(h: GrpcHealth): bigint {
    const tg = grpchealthTokGen(h);
    if ((!al_truthy(__acr_rt_pid_alive(tg)))) {
      return -1n;
    } else {
      const me: Pid<HTokReply> = self();
      send(tg, HTokNext(me));
      return awaitHtok(tg, 25n, 2000n);
    }
  }

  /** Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors). */
  // local
  /** @caps !actors */
  function awaitHealthAck(hp: Pid<HealthCmd>, tok: bigint, slice: bigint, rem: bigint): boolean {
    const w = ((rem < slice) ? rem : slice);
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, null);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthAck")) {
          const t0 = __xar_m.tok;
          const ok = __xar_m.ok;
          if ((t0 === tok)) {
            return cons(true, ok);
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(__acr_rt_pid_alive(hp))) {
      return awaitHealthAck(hp, tok, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthAck")) {
          const t0 = __xar_m.tok;
          const ok = __xar_m.ok;
          if ((t0 === tok)) {
            return ok;
          }
        }
        return null;
      }
    }
  }

  /** Wait up to rem-ms for HealthVal(tok), fast-failing if hp dies mid-request (zero leaked monitors). */
  // local
  /** @caps !actors */
  function awaitHealthVal(hp: Pid<HealthCmd>, tok: bigint, slice: bigint, rem: bigint): HealthLookupRes {
    const w = ((rem < slice) ? rem : slice);
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, HealthUnavailable());
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthVal")) {
          const t0 = __xar_m.tok;
          const found = __xar_m.found;
          const st = __xar_m.status;
          if ((t0 === tok)) {
            return cons(true, (al_truthy(found) ? HealthFound(st) : HealthNotFound()));
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return HealthUnavailable();
    } else if (al_truthy(__acr_rt_pid_alive(hp))) {
      return awaitHealthVal(hp, tok, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return HealthUnavailable();
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthVal")) {
          const t0 = __xar_m.tok;
          const found = __xar_m.found;
          const st = __xar_m.status;
          if ((t0 === tok)) {
            if (al_truthy(found)) {
              return HealthFound(st);
            } else {
              return HealthNotFound();
            }
          }
        }
        return null;
      }
    }
  }

  /** Registry actor loop owning the service -> ServingStatus map. */
  // local
  /** @caps !actors */
  function healthActorLoop(tab: ReadonlyMap<string, bigint>): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "HealthSet")) {
      const tok = __xar_msg.tok;
      const svc = __xar_msg.service;
      const st = __xar_msg.status;
      const replyTo = __xar_msg.replyTo;
      send(replyTo, HealthAck(tok, true));
      return healthActorLoop(mapPut(tab, svc, st));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "HealthDel")) {
      const tok = __xar_msg.tok;
      const svc = __xar_msg.service;
      const replyTo = __xar_msg.replyTo;
      send(replyTo, HealthAck(tok, true));
      return healthActorLoop(mapDel(tab, svc));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "HealthLookup")) {
      const tok = __xar_msg.tok;
      const svc = __xar_msg.service;
      const replyTo = __xar_msg.replyTo;
      if (tab.has(svc)) {
        send(replyTo, HealthVal(tok, true, (tab.get(svc) ?? null)));
      } else {
        send(replyTo, HealthVal(tok, null, 3n));
      }
      return healthActorLoop(tab);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "HealthStop")) {
      const tok = __xar_msg.tok;
      const replyTo = __xar_msg.replyTo;
      send(replyTo, HealthAck(tok, true));
      return sym("stopped");
    }
    return null;
  }

  /** Create a new actor-backed health registry with overall server health ("") set to SERVING. */
  /** @caps !actors */
  export function grpcHealthNew(): GrpcHealth {
    const p = spawn(healthActorLoop, [mapPut(new Map(), "", 1n)]);
    const tg = spawn(
      (() => {
        monitor(p);
        return htokLoop(1n, p);
      }),
      null
    );
    return makeGrpchealth(p, tg);
  }

  /** Set the serving status for service ("" for overall server health); returns t on acknowledgement. */
  /** @caps !actors */
  export function grpcHealthSet(h: GrpcHealth, service: string, status: bigint): boolean {
    const hp = grpchealthPid(h);
    if ((!al_truthy(__acr_rt_pid_alive(hp)))) {
      return null;
    } else {
      const me: Pid<HealthReply> = self();
      const tok = nextHealthTok(h);
      if ((tok < 0n)) {
        return null;
      } else {
        send(hp, HealthSet(tok, service, status, me));
        return awaitHealthAck(hp, tok, 25n, 5000n);
      }
    }
  }

  /** Remove service from the health registry (subsequent checks report unknown service). */
  /** @caps !actors */
  export function grpcHealthDel(h: GrpcHealth, service: string): boolean {
    const hp = grpchealthPid(h);
    if ((!al_truthy(__acr_rt_pid_alive(hp)))) {
      return null;
    } else {
      const me: Pid<HealthReply> = self();
      const tok = nextHealthTok(h);
      if ((tok < 0n)) {
        return null;
      } else {
        send(hp, HealthDel(tok, service, me));
        return awaitHealthAck(hp, tok, 25n, 5000n);
      }
    }
  }

  /** Look up service status with correlation token, distinguishing absent from timeout/unavailable. */
  // local
  /** @caps !actors */
  function healthLookup(h: GrpcHealth, service: string): HealthLookupRes {
    const hp = grpchealthPid(h);
    if ((!al_truthy(__acr_rt_pid_alive(hp)))) {
      return HealthUnavailable();
    } else {
      const me: Pid<HealthReply> = self();
      const tok = nextHealthTok(h);
      if ((tok < 0n)) {
        return HealthUnavailable();
      } else {
        send(hp, HealthLookup(tok, service, me));
        return awaitHealthVal(hp, tok, 25n, 5000n);
      }
    }
  }

  /** Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable). */
  /** @caps !actors */
  export function grpcHealthGet(h: GrpcHealth, service: string): bigint {
    const __xar_m = healthLookup(h, service);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthFound")) {
      const st = __xar_m.status;
      return st;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthNotFound")) {
      return 3n;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthUnavailable")) {
      return 0n;
    }
    return null;
  }

  /** Stop the token generator actor synchronously if still alive, consuming its DOWN notice. */
  // local
  /** @caps !actors */
  function stopHtok(tg: Pid<HTokCmd>): boolean {
    if ((!al_truthy(__acr_rt_pid_alive(tg)))) {
      return true;
    } else {
      monitor(tg);
      send(tg, HTokStop());
      const __xar_msg = recvTimeout(2000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, tg)) {
            return true;
          }
        }
        return null;
      }
    }
  }

  /** Stop the health registry actor cleanly and idempotently, consuming all DOWN notices with zero stale mail. */
  /** @caps !actors */
  export function grpcHealthStop(h: GrpcHealth): boolean {
    const me: Pid<HealthReply> = self();
    const hp = grpchealthPid(h);
    const tg = grpchealthTokGen(h);
    if ((!al_truthy(__acr_rt_pid_alive(hp)))) {
      stopHtok(tg);
      return true;
    } else {
      const tok0 = nextHealthTok(h);
      const tok = ((tok0 < 0n) ? 0n : tok0);
      monitor(hp);
      send(hp, HealthStop(tok, me));
      const ok = (() => {
        const __xar_msg = recvTimeout(5000n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HealthAck")) {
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
                    ((p) => al_equal(p, hp))(head(tail(__xar_m_2))))) {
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
            if (al_equal(p, hp)) {
              return true;
            }
          }
          return null;
        }
      })();
      stopHtok(tg);
      return ok;
    }
  }

  /** Mount /grpc.health.v1.Health/Check onto routes backed by health registry h. */
  /** @caps (!actors !e) @ensures al_truthy(Bangactors(Bange)) */
  export function grpcHealthMount(routes: grpc.Grpcroutesof, h: GrpcHealth): grpc.Grpcroutesof {
    return grpc.grpcRouteUnary(
      routes,
      "grpc.health.v1.Health",
      "Check",
      ((req: string, _md: ReadonlyMap<string, string>): grpc.Grpcreply => {
        const __xar_m = grpcHealthDecodeReq(req);
        if (false) {
          return grpc.grpcError(grpc.grpcInvalidArgument(), e);
        }
        if (false) {
          const __xar_m_2 = healthLookup(h, svc);
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HealthFound")) {
            const st = __xar_m_2.status;
            return grpc.grpcOk(grpcHealthEncodeResp(st));
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HealthNotFound")) {
            return grpc.grpcError(grpc.grpcNotFound(), ("unknown service: " + safeEchoService(svc)));
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HealthUnavailable")) {
            return grpc.grpcError(grpc.grpcUnavailable(), "health registry unavailable");
          }
          return null;
        }
        return null;
      })
    );
  }

  /**
   * Call /grpc.health.v1.Health/Check for service on client c with timeout-ms.
   * Maps GRPC-NOT-FOUND cleanly to GRPC-HEALTH-SERVICE-UNKNOWN in serving-status.
   */
  /** @caps (!io !actors) */
  export function grpcHealthCheck(c: grpc.Grpcclient, service: string, timeoutMs: bigint): GrpcHealthCheckRes {
    const resp = grpc.grpcCall(
      c,
      "grpc.health.v1.Health",
      "Check",
      grpcHealthEncodeReq(service),
      new Map(),
      timeoutMs
    );
    const gst = grpc.grpcresponseStatus(resp);
    const gmsg = grpc.grpcresponseMessage(resp);
    if ((gst === grpc.grpcNotFound())) {
      return makeGrpchealthcheckres(gst, 3n, gmsg);
    } else if ((!(gst === 0n))) {
      return makeGrpchealthcheckres(gst, 0n, gmsg);
    } else {
      const __xar_m = grpcHealthDecodeResp(grpc.grpcresponsePayload(resp));
      if (false) {
        return makeGrpchealthcheckres(0n, st, "");
      }
      if (false) {
        return makeGrpchealthcheckres(grpc.grpcInternal(), 0n, e);
      }
      return null;
    }
  }

}

