// [Alien pure view (js) | 29 fns, 7 structs | 16 effectful]
// effects: spawn=2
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_grpc_health

// export: grpc-health-unknown, grpc-health-serving, grpc-health-not-serving, grpc-health-service-unknown, grpc-health-status-name, grpc-health-encode-req, grpc-health-decode-req, grpc-health-encode-resp, grpc-health-decode-resp, grpchealth, grpchealthcheckres, make-grpchealthcheckres, grpchealthcheckres-grpc-status, grpchealthcheckres-serving-status, grpchealthcheckres-message, grpc-health-new, grpc-health-set, grpc-health-del, grpc-health-get, grpc-health-stop, grpc-health-mount, grpc-health-check

// import acr_proto as pb

// import common_util as _cu

// import acr_grpc as grpc

// import result

/** HealthCheckResponse.ServingStatus UNKNOWN (0). */
/** @returns {bigint} */
function acr_grpc_health__grpcHealthUnknown() {
  return 0n;
}

/** HealthCheckResponse.ServingStatus SERVING (1). */
/** @returns {bigint} */
function acr_grpc_health__grpcHealthServing() {
  return 1n;
}

/** HealthCheckResponse.ServingStatus NOT_SERVING (2). */
/** @returns {bigint} */
function acr_grpc_health__grpcHealthNotServing() {
  return 2n;
}

/** HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3). */
/** @returns {bigint} */
function acr_grpc_health__grpcHealthServiceUnknown() {
  return 3n;
}

/** Canonical enum name of a ServingStatus code. */
/** @param {bigint} status @returns {string} */
function acr_grpc_health__grpcHealthStatusName(status) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_health__utf8ValidLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const b0 = al_at(s, i);
    if ((b0 <= 127n)) {
      return acr_grpc_health__utf8ValidLoop(s, al_wrap((i + 1n)), n);
    } else if (((b0 >= 194n) && (b0 <= 223n))) {
      return (
        (al_wrap((i + 2n)) <= n)
          ? (
            al_truthy(_cu.utf8ContP(al_at(s, al_wrap((i + 1n)))))
              ? acr_grpc_health__utf8ValidLoop(s, al_wrap((i + 2n)), n)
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
                    ? acr_grpc_health__utf8ValidLoop(s, al_wrap((i + 3n)), n)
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
                        ? acr_grpc_health__utf8ValidLoop(s, al_wrap((i + 4n)), n)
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
/** @param {readonly pb.Protofield[]} fields @param {bigint} num @param {(pb.Protofield | null)} best @returns {(pb.Protofield | null)} */
function acr_grpc_health__findLastField(fields, num, best) {
  if ((fields === null)) {
    return best;
  } else {
    const f = head(fields);
    return acr_grpc_health__findLastField(tail(fields), num, ((pb.protofieldNum(f) === num) ? f : best));
  }
}

/** Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8. */
// local
/** @param {string} s @param {bigint} cut @returns {bigint} */
function acr_grpc_health__utf8TruncPos(s, cut) {
  if (((cut <= 0n) || (!(al_truthy(_cu.utf8ContP(al_at(s, cut))))))) {
    return cut;
  } else {
    return acr_grpc_health__utf8TruncPos(s, al_wrap((cut - 1n)));
  }
}

/** Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes. */
// local
/** @param {string} svc @returns {string} */
function acr_grpc_health__safeEchoService(svc) {
  if ((al_len(svc) <= 128n)) {
    return svc;
  } else {
    return (al_sub(svc, 0n, acr_grpc_health__utf8TruncPos(svc, 125n)) + "...");
  }
}

/** Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string). */
/** @param {string} service @returns {string} */
function acr_grpc_health__grpcHealthEncodeReq(service) {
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
/** @param {string} wire @returns {Result<string, string>} */
function acr_grpc_health__grpcHealthDecodeReq(wire) {
  if ((al_len(wire) === 0n)) {
    return ok("");
  } else {
    const __xar_m = pb.protoDecodeMessage(wire);
    if (false) {
      return err(("invalid HealthCheckRequest: " + e));
    }
    if (false) {
      const f = acr_grpc_health__findLastField(fields, 1n, null);
      if ((f === null)) {
        return ok("");
      } else {
        const __xar_m_2 = pb.protofieldVal(f);
        if (false) {
          if (al_truthy(acr_grpc_health__utf8ValidLoop(s, 0n, al_len(s)))) {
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
/** @param {bigint} status @returns {string} */
function acr_grpc_health__grpcHealthEncodeResp(status) {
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
/** @param {string} wire @returns {Result<bigint, string>} */
function acr_grpc_health__grpcHealthDecodeResp(wire) {
  if ((al_len(wire) === 0n)) {
    return ok(0n);
  } else {
    const __xar_m = pb.protoDecodeMessage(wire);
    if (false) {
      return err(("invalid HealthCheckResponse: " + e));
    }
    if (false) {
      const f = acr_grpc_health__findLastField(fields, 1n, null);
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
/** @typedef {{ tag: "AcrGrpcHealth__HTokVal", tok: bigint }} AcrGrpcHealth__HTokReply */
/** @param {bigint} tok @returns {AcrGrpcHealth__HTokReply} */
function AcrGrpcHealth__HTokVal(tok) { return { tag: "AcrGrpcHealth__HTokVal", tok }; }

/** @typedef {{ tag: "AcrGrpcHealth__HTokNext", replyTo: Pid<AcrGrpcHealth__HTokReply> } | { tag: "AcrGrpcHealth__HTokStop" }} AcrGrpcHealth__HTokCmd */
/** @param {Pid<AcrGrpcHealth__HTokReply>} replyTo @returns {AcrGrpcHealth__HTokCmd} */
function AcrGrpcHealth__HTokNext(replyTo) { return { tag: "AcrGrpcHealth__HTokNext", replyTo }; }
/** @returns {AcrGrpcHealth__HTokCmd} */
function AcrGrpcHealth__HTokStop() { return { tag: "AcrGrpcHealth__HTokStop" }; }

/** Replies returned by the health registry actor. */
/** @typedef {{ tag: "AcrGrpcHealth__HealthVal", tok: bigint, found: boolean, status: bigint } | { tag: "AcrGrpcHealth__HealthAck", tok: bigint, ok: boolean }} AcrGrpcHealth__HealthReply */
/** @param {bigint} tok @param {boolean} found @param {bigint} status @returns {AcrGrpcHealth__HealthReply} */
function AcrGrpcHealth__HealthVal(tok, found, status) { return { tag: "AcrGrpcHealth__HealthVal", tok, found, status }; }
/** @param {bigint} tok @param {boolean} ok @returns {AcrGrpcHealth__HealthReply} */
function AcrGrpcHealth__HealthAck(tok, ok) { return { tag: "AcrGrpcHealth__HealthAck", tok, ok }; }

/** Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable. */
/** @typedef {{ tag: "AcrGrpcHealth__HealthFound", status: bigint } | { tag: "AcrGrpcHealth__HealthNotFound" } | { tag: "AcrGrpcHealth__HealthUnavailable" }} AcrGrpcHealth__HealthLookupRes */
/** @param {bigint} status @returns {AcrGrpcHealth__HealthLookupRes} */
function AcrGrpcHealth__HealthFound(status) { return { tag: "AcrGrpcHealth__HealthFound", status }; }
/** @returns {AcrGrpcHealth__HealthLookupRes} */
function AcrGrpcHealth__HealthNotFound() { return { tag: "AcrGrpcHealth__HealthNotFound" }; }
/** @returns {AcrGrpcHealth__HealthLookupRes} */
function AcrGrpcHealth__HealthUnavailable() { return { tag: "AcrGrpcHealth__HealthUnavailable" }; }

/** Commands accepted by the health registry actor. */
/** @typedef {{ tag: "AcrGrpcHealth__HealthSet", tok: bigint, service: string, status: bigint, replyTo: Pid<AcrGrpcHealth__HealthReply> } | { tag: "AcrGrpcHealth__HealthDel", tok: bigint, service: string, replyTo: Pid<AcrGrpcHealth__HealthReply> } | { tag: "AcrGrpcHealth__HealthLookup", tok: bigint, service: string, replyTo: Pid<AcrGrpcHealth__HealthReply> } | { tag: "AcrGrpcHealth__HealthStop", tok: bigint, replyTo: Pid<AcrGrpcHealth__HealthReply> }} AcrGrpcHealth__HealthCmd */
/** @param {bigint} tok @param {string} service @param {bigint} status @param {Pid<AcrGrpcHealth__HealthReply>} replyTo @returns {AcrGrpcHealth__HealthCmd} */
function AcrGrpcHealth__HealthSet(tok, service, status, replyTo) { return { tag: "AcrGrpcHealth__HealthSet", tok, service, status, replyTo }; }
/** @param {bigint} tok @param {string} service @param {Pid<AcrGrpcHealth__HealthReply>} replyTo @returns {AcrGrpcHealth__HealthCmd} */
function AcrGrpcHealth__HealthDel(tok, service, replyTo) { return { tag: "AcrGrpcHealth__HealthDel", tok, service, replyTo }; }
/** @param {bigint} tok @param {string} service @param {Pid<AcrGrpcHealth__HealthReply>} replyTo @returns {AcrGrpcHealth__HealthCmd} */
function AcrGrpcHealth__HealthLookup(tok, service, replyTo) { return { tag: "AcrGrpcHealth__HealthLookup", tok, service, replyTo }; }
/** @param {bigint} tok @param {Pid<AcrGrpcHealth__HealthReply>} replyTo @returns {AcrGrpcHealth__HealthCmd} */
function AcrGrpcHealth__HealthStop(tok, replyTo) { return { tag: "AcrGrpcHealth__HealthStop", tok, replyTo }; }

/** Handle to a running concurrency-safe gRPC health registry actor. */
class AcrGrpcHealth__GrpcHealth {
  constructor(pid, tokGen) {
    this.pid = pid;
    this.tokGen = tokGen;
    Object.freeze(this);
  }
}

/** Client result of a grpc.health.v1.Health/Check call. */
class AcrGrpcHealth__GrpcHealthCheckRes {
  constructor(grpcStatus, servingStatus, message) {
    this.grpcStatus = grpcStatus;
    this.servingStatus = servingStatus;
    this.message = message;
    Object.freeze(this);
  }
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_grpc_health____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives. */
// local
/** @param {bigint} seq @param {Pid<AcrGrpcHealth__HealthCmd>} hp @caps !actors @returns {string} */
function acr_grpc_health__htokLoop(seq, hp) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcHealth__HTokNext")) {
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrGrpcHealth__HTokVal(seq));
    return acr_grpc_health__htokLoop(al_wrap((seq + 1n)), hp);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcHealth__HTokStop")) {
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
/** @param {Pid<AcrGrpcHealth__HTokCmd>} tg @param {bigint} slice @param {bigint} rem @caps !actors @returns {bigint} */
function acr_grpc_health__awaitHtok(tg, slice, rem) {
  const w = ((rem < slice) ? rem : slice);
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return -1n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HTokVal")) {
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
  } else if (al_truthy(acr_grpc_health____acr_rt_pid_alive(tg))) {
    return acr_grpc_health__awaitHtok(tg, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return -1n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HTokVal")) {
        const t0 = __xar_m.tok;
        return t0;
      }
      return null;
    }
  }
}

/** Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped. */
// local
/** @param {AcrGrpcHealth__GrpcHealth} h @caps !actors @returns {bigint} */
function acr_grpc_health__nextHealthTok(h) {
  const tg = acr_grpc_health__grpchealthTokGen(h);
  if ((!al_truthy(acr_grpc_health____acr_rt_pid_alive(tg)))) {
    return -1n;
  } else {
    const me = self();
    send(tg, AcrGrpcHealth__HTokNext(me));
    return acr_grpc_health__awaitHtok(tg, 25n, 2000n);
  }
}

/** Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors). */
// local
/** @param {Pid<AcrGrpcHealth__HealthCmd>} hp @param {bigint} tok @param {bigint} slice @param {bigint} rem @caps !actors @returns {boolean} */
function acr_grpc_health__awaitHealthAck(hp, tok, slice, rem) {
  const w = ((rem < slice) ? rem : slice);
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, null);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthAck")) {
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
  } else if (al_truthy(acr_grpc_health____acr_rt_pid_alive(hp))) {
    return acr_grpc_health__awaitHealthAck(hp, tok, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthAck")) {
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
/** @param {Pid<AcrGrpcHealth__HealthCmd>} hp @param {bigint} tok @param {bigint} slice @param {bigint} rem @caps !actors @returns {AcrGrpcHealth__HealthLookupRes} */
function acr_grpc_health__awaitHealthVal(hp, tok, slice, rem) {
  const w = ((rem < slice) ? rem : slice);
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, AcrGrpcHealth__HealthUnavailable());
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthVal")) {
        const t0 = __xar_m.tok;
        const found = __xar_m.found;
        const st = __xar_m.status;
        if ((t0 === tok)) {
          return cons(true, (al_truthy(found) ? AcrGrpcHealth__HealthFound(st) : AcrGrpcHealth__HealthNotFound()));
        }
      }
      return null;
    }
  })();
  if (al_truthy(head(got))) {
    return tail(got);
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return AcrGrpcHealth__HealthUnavailable();
  } else if (al_truthy(acr_grpc_health____acr_rt_pid_alive(hp))) {
    return acr_grpc_health__awaitHealthVal(hp, tok, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return AcrGrpcHealth__HealthUnavailable();
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthVal")) {
        const t0 = __xar_m.tok;
        const found = __xar_m.found;
        const st = __xar_m.status;
        if ((t0 === tok)) {
          if (al_truthy(found)) {
            return AcrGrpcHealth__HealthFound(st);
          } else {
            return AcrGrpcHealth__HealthNotFound();
          }
        }
      }
      return null;
    }
  }
}

/** Registry actor loop owning the service -> ServingStatus map. */
// local
/** @param {ReadonlyMap<string, bigint>} tab @caps !actors @returns {string} */
function acr_grpc_health__healthActorLoop(tab) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcHealth__HealthSet")) {
    const tok = __xar_msg.tok;
    const svc = __xar_msg.service;
    const st = __xar_msg.status;
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrGrpcHealth__HealthAck(tok, true));
    return acr_grpc_health__healthActorLoop(mapPut(tab, svc, st));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcHealth__HealthDel")) {
    const tok = __xar_msg.tok;
    const svc = __xar_msg.service;
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrGrpcHealth__HealthAck(tok, true));
    return acr_grpc_health__healthActorLoop(mapDel(tab, svc));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcHealth__HealthLookup")) {
    const tok = __xar_msg.tok;
    const svc = __xar_msg.service;
    const replyTo = __xar_msg.replyTo;
    if (tab.has(svc)) {
      send(replyTo, AcrGrpcHealth__HealthVal(tok, true, (tab.get(svc) ?? null)));
    } else {
      send(replyTo, AcrGrpcHealth__HealthVal(tok, null, 3n));
    }
    return acr_grpc_health__healthActorLoop(tab);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrGrpcHealth__HealthStop")) {
    const tok = __xar_msg.tok;
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrGrpcHealth__HealthAck(tok, true));
    return sym("stopped");
  }
  return null;
}

/** Create a new actor-backed health registry with overall server health ("") set to SERVING. */
/** @caps !actors @returns {AcrGrpcHealth__GrpcHealth} */
function acr_grpc_health__grpcHealthNew() {
  const p = spawn(acr_grpc_health__healthActorLoop, [mapPut(new Map(), "", 1n)]);
  const tg = spawn(
    (() => {
      monitor(p);
      return acr_grpc_health__htokLoop(1n, p);
    }),
    null
  );
  return acr_grpc_health__makeGrpchealth(p, tg);
}

/** Set the serving status for service ("" for overall server health); returns t on acknowledgement. */
/** @param {AcrGrpcHealth__GrpcHealth} h @param {string} service @param {bigint} status @caps !actors @returns {boolean} */
function acr_grpc_health__grpcHealthSet(h, service, status) {
  const hp = acr_grpc_health__grpchealthPid(h);
  if ((!al_truthy(acr_grpc_health____acr_rt_pid_alive(hp)))) {
    return null;
  } else {
    const me = self();
    const tok = acr_grpc_health__nextHealthTok(h);
    if ((tok < 0n)) {
      return null;
    } else {
      send(hp, AcrGrpcHealth__HealthSet(tok, service, status, me));
      return acr_grpc_health__awaitHealthAck(hp, tok, 25n, 5000n);
    }
  }
}

/** Remove service from the health registry (subsequent checks report unknown service). */
/** @param {AcrGrpcHealth__GrpcHealth} h @param {string} service @caps !actors @returns {boolean} */
function acr_grpc_health__grpcHealthDel(h, service) {
  const hp = acr_grpc_health__grpchealthPid(h);
  if ((!al_truthy(acr_grpc_health____acr_rt_pid_alive(hp)))) {
    return null;
  } else {
    const me = self();
    const tok = acr_grpc_health__nextHealthTok(h);
    if ((tok < 0n)) {
      return null;
    } else {
      send(hp, AcrGrpcHealth__HealthDel(tok, service, me));
      return acr_grpc_health__awaitHealthAck(hp, tok, 25n, 5000n);
    }
  }
}

/** Look up service status with correlation token, distinguishing absent from timeout/unavailable. */
// local
/** @param {AcrGrpcHealth__GrpcHealth} h @param {string} service @caps !actors @returns {AcrGrpcHealth__HealthLookupRes} */
function acr_grpc_health__healthLookup(h, service) {
  const hp = acr_grpc_health__grpchealthPid(h);
  if ((!al_truthy(acr_grpc_health____acr_rt_pid_alive(hp)))) {
    return AcrGrpcHealth__HealthUnavailable();
  } else {
    const me = self();
    const tok = acr_grpc_health__nextHealthTok(h);
    if ((tok < 0n)) {
      return AcrGrpcHealth__HealthUnavailable();
    } else {
      send(hp, AcrGrpcHealth__HealthLookup(tok, service, me));
      return acr_grpc_health__awaitHealthVal(hp, tok, 25n, 5000n);
    }
  }
}

/** Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable). */
/** @param {AcrGrpcHealth__GrpcHealth} h @param {string} service @caps !actors @returns {bigint} */
function acr_grpc_health__grpcHealthGet(h, service) {
  const __xar_m = acr_grpc_health__healthLookup(h, service);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthFound")) {
    const st = __xar_m.status;
    return st;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthNotFound")) {
    return 3n;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthUnavailable")) {
    return 0n;
  }
  return null;
}

/** Stop the token generator actor synchronously if still alive, consuming its DOWN notice. */
// local
/** @param {Pid<AcrGrpcHealth__HTokCmd>} tg @caps !actors @returns {boolean} */
function acr_grpc_health__stopHtok(tg) {
  if ((!al_truthy(acr_grpc_health____acr_rt_pid_alive(tg)))) {
    return true;
  } else {
    monitor(tg);
    send(tg, AcrGrpcHealth__HTokStop());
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
/** @param {AcrGrpcHealth__GrpcHealth} h @caps !actors @returns {boolean} */
function acr_grpc_health__grpcHealthStop(h) {
  const me = self();
  const hp = acr_grpc_health__grpchealthPid(h);
  const tg = acr_grpc_health__grpchealthTokGen(h);
  if ((!al_truthy(acr_grpc_health____acr_rt_pid_alive(hp)))) {
    acr_grpc_health__stopHtok(tg);
    return true;
  } else {
    const tok0 = acr_grpc_health__nextHealthTok(h);
    const tok = ((tok0 < 0n) ? 0n : tok0);
    monitor(hp);
    send(hp, AcrGrpcHealth__HealthStop(tok, me));
    const ok = (() => {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrGrpcHealth__HealthAck")) {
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
    acr_grpc_health__stopHtok(tg);
    return ok;
  }
}

/** Mount /grpc.health.v1.Health/Check onto routes backed by health registry h. */
/** @param {grpc.Grpcroutesof} routes @param {AcrGrpcHealth__GrpcHealth} h @caps (!actors !e) @ensures al_truthy(Bangactors(Bange)) @returns {grpc.Grpcroutesof} */
function acr_grpc_health__grpcHealthMount(routes, h) {
  return grpc.grpcRouteUnary(
    routes,
    "grpc.health.v1.Health",
    "Check",
    ((req, _md) => {
      const __xar_m = acr_grpc_health__grpcHealthDecodeReq(req);
      if (false) {
        return grpc.grpcError(grpc.grpcInvalidArgument(), e);
      }
      if (false) {
        const __xar_m_2 = acr_grpc_health__healthLookup(h, svc);
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrGrpcHealth__HealthFound")) {
          const st = __xar_m_2.status;
          return grpc.grpcOk(acr_grpc_health__grpcHealthEncodeResp(st));
        }
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrGrpcHealth__HealthNotFound")) {
          return grpc.grpcError(grpc.grpcNotFound(), ("unknown service: " + acr_grpc_health__safeEchoService(svc)));
        }
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrGrpcHealth__HealthUnavailable")) {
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
/** @param {grpc.Grpcclient} c @param {string} service @param {bigint} timeoutMs @caps (!io !actors) @returns {AcrGrpcHealth__GrpcHealthCheckRes} */
function acr_grpc_health__grpcHealthCheck(c, service, timeoutMs) {
  const resp = grpc.grpcCall(
    c,
    "grpc.health.v1.Health",
    "Check",
    acr_grpc_health__grpcHealthEncodeReq(service),
    new Map(),
    timeoutMs
  );
  const gst = grpc.grpcresponseStatus(resp);
  const gmsg = grpc.grpcresponseMessage(resp);
  if ((gst === grpc.grpcNotFound())) {
    return acr_grpc_health__makeGrpchealthcheckres(gst, 3n, gmsg);
  } else if ((!(gst === 0n))) {
    return acr_grpc_health__makeGrpchealthcheckres(gst, 0n, gmsg);
  } else {
    const __xar_m = acr_grpc_health__grpcHealthDecodeResp(grpc.grpcresponsePayload(resp));
    if (false) {
      return acr_grpc_health__makeGrpchealthcheckres(0n, st, "");
    }
    if (false) {
      return acr_grpc_health__makeGrpchealthcheckres(grpc.grpcInternal(), 0n, e);
    }
    return null;
  }
}

