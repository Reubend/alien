// [Alien pure view (js) | 40 fns, 13 structs | 30 effectful]
// effects: spawn=5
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

// module acr_session

// export: sessionclosed, make-sessionclosed, sessionclosed-p, sessionclosed-reason, sessionreply, make-sessionreply, sessionreply-p, sessionreply-value, sessionresult, replychan, session-spawn, session-spawn-bounded, session-close, session-call, sessionwire, sessionpeer, session-send, session-recv, select, offer, offer-p, offer-right, session-select, session-offer, boundedchan, boundedreceiver, bounded-chan-new, bounded-chan-send, bounded-chan-recv, bounded-chan-close, protocol, protocolstep, protocolend, protocolsend, protocolrecv, protocoloffer, protocolselect, protocol-dual, protocol-compatible-p, protocol-deadlock-free-p

/** In-band terminal result for an abandoned, crashed or closed session. */
class AcrSession__SessionClosed {
  constructor(reason) {
    this.reason = reason;
    Object.freeze(this);
  }
}

/** A success wrapper distinguishes even a nil payload from abandonment. */
/** @template A */
class AcrSession__SessionReply {
  constructor(value) {
    this.value = value;
    Object.freeze(this);
  }
}

/** Result of a reply or receive, including peer failure. */
/** @template A @typedef {(AcrSession__SessionReply<A> | AcrSession__SessionClosed)} AcrSession__SessionResult */

/** Per-call wire envelope. The fresh worker pid is the correlation key. */
/** @template A @typedef {{ tag: "AcrSession__SessionAnswer", from: Pid<string>, result: AcrSession__SessionResult<A> }} AcrSession__ReplyFrame */
/** @param {Pid<string>} from @param {AcrSession__SessionResult<A>} result @template A @returns {AcrSession__ReplyFrame<A>} */
function AcrSession__SessionAnswer(from, result) { return { tag: "AcrSession__SessionAnswer", from, result }; }

/** A private-to-the-call, typed destination for the worker's single reply. */
/** @template A @typedef {Pid<AcrSession__ReplyFrame<A>>} AcrSession__ReplyChan */

/** Wire protocol for a credited binary conversation (excluding runtime DOWN notices). */
/** @template A @typedef {{ tag: "AcrSession__SessionData", from: Pid<string>, value: A } | { tag: "AcrSession__Select", from: Pid<string>, right: boolean } | { tag: "AcrSession__SessionAck", from: Pid<string>, count: bigint } | { tag: "AcrSession__SessionPending", from: Pid<string>, count: bigint } | { tag: "AcrSession__SessionPeerDown", from: Pid<string>, reason: string }} AcrSession__SessionWire */
/** @param {Pid<string>} from @param {A} value @template A @returns {AcrSession__SessionWire<A>} */
function AcrSession__SessionData(from, value) { return { tag: "AcrSession__SessionData", from, value }; }
/** @param {Pid<string>} from @param {boolean} right @template A @returns {AcrSession__SessionWire<A>} */
function AcrSession__Select(from, right) { return { tag: "AcrSession__Select", from, right }; }
/** @param {Pid<string>} from @param {bigint} count @template A @returns {AcrSession__SessionWire<A>} */
function AcrSession__SessionAck(from, count) { return { tag: "AcrSession__SessionAck", from, count }; }
/** @param {Pid<string>} from @param {bigint} count @template A @returns {AcrSession__SessionWire<A>} */
function AcrSession__SessionPending(from, count) { return { tag: "AcrSession__SessionPending", from, count }; }
/** @param {Pid<string>} from @param {string} reason @template A @returns {AcrSession__SessionWire<A>} */
function AcrSession__SessionPeerDown(from, reason) { return { tag: "AcrSession__SessionPeerDown", from, reason }; }

/** The accepted arm of an external choice. */
class AcrSession__Offer {
  constructor(right) {
    this.right = right;
    Object.freeze(this);
  }
}

/**
 * The two wire types are fixed together so data receives infer the payload
 * from the endpoint, not from an unrelated caller-chosen return annotation.
 * gate is an endpoint-local sentinel actor retired synchronously the instant
 * this endpoint consumes its peer's terminal DOWN, cleanly separating an
 * already-consumed DOWN from one still in flight in rt_acr_reap_actor.
 */
/** @template Incoming, Outgoing */
class AcrSession__SessionPeer {
  constructor(local, remote, remoteId, capacity, gate) {
    this.local = local;
    this.remote = remote;
    this.remoteId = remoteId;
    this.capacity = capacity;
    this.gate = gate;
    Object.freeze(this);
  }
}

/**
 * Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
 * peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
 */
// local
/** @param {Pid<string>} owner @caps !actors @returns {boolean} */
function acr_session__sessionGateLoop(owner) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg === sym("close"))) {
    return true;
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    if (al_equal(from, owner)) {
      return true;
    }
  }
  return null;
}

/** Spawn a sentinel gate actor bound to owner's lifetime. */
// local
/** @param {Pid<string>} owner @caps !actors @returns {Pid<string>} */
function acr_session__sessionSpawnGate(owner) {
  return spawn(
    (() => {
      monitor(owner);
      return acr_session__sessionGateLoop(owner);
    }),
    null
  );
}

/**
 * Discard any unread mail in an exiting worker's private mailbox before retiring its gate
 * so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
 */
// local
/** @caps !actors @returns {boolean} */
function acr_session__sessionDrainAll() {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    const __xar_m = __xar_msg[1];
    return acr_session__sessionDrainAll();
  }
}

/**
 * Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
 * nil before returning and zero stale notices or live-actor slots remain.
 */
// local
/** @param {Pid<string>} gate @caps !actors @returns {boolean} */
function acr_session__sessionRetireGate(gate) {
  if ((!al_truthy(acr_session____acr_rt_pid_alive(gate)))) {
    return true;
  } else {
    monitor(gate);
    send(gate, sym("close"));
    acr_session__awaitDown(gate);
    return true;
  }
}

/**
 * Start a local typed worker with an explicit per-lane credit window.
 * Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
 */
/** @template Incoming, Outgoing, Ignored @param {bigint} capacity @param {((a0: AcrSession__SessionPeer<Outgoing, Incoming>) => Ignored)} worker @caps (!actors !e) @returns {AcrSession__SessionPeer<Incoming, Outgoing>} */
function acr_session__sessionSpawnBounded(capacity, worker) {
  if ((capacity <= 0n)) {
    throw new Error("session-spawn-bounded: capacity must be positive");
  } else {
    const ownerId = self();
    const owner = self();
    const ownerGate = acr_session__sessionSpawnGate(ownerId);
    const rawPeer = spawn(
      (() => {
        monitor(owner);
        const local = self();
        const localId = self();
        const peerGate = acr_session__sessionSpawnGate(localId);
        send(local, AcrSession__SessionAck(ownerId, capacity));
        worker(acr_session__makeSessionpeer(local, owner, ownerId, capacity, peerGate));
        acr_session__sessionDrainAll();
        return acr_session__sessionRetireGate(peerGate);
      }),
      null
    );
    const peerId = rawPeer;
    const peer = rawPeer;
    monitor(peer);
    send(owner, AcrSession__SessionAck(peerId, capacity));
    return acr_session__makeSessionpeer(owner, peer, peerId, capacity, ownerGate);
  }
}

/**
 * Start a local typed worker with a default credit window of 2 per lane
 * (safe under ALIEN_ACR_MAX_MBOX=4).
 */
/** @template Incoming, Outgoing, Ignored @param {((a0: AcrSession__SessionPeer<Outgoing, Incoming>) => Ignored)} worker @caps (!actors !e) @returns {AcrSession__SessionPeer<Incoming, Outgoing>} */
function acr_session__sessionSpawn(worker) {
  return acr_session__sessionSpawnBounded(2n, worker);
}

/** Consume the worker's terminal notification so successful calls leave no DOWN behind. */
// local
/** @template M @param {Pid<M>} peer @caps !actors @returns {string} */
function acr_session__awaitDown(peer) {
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(from, peer)) {
      return reason;
    }
  }
  return null;
}

/**
 * Run a call in a fresh, gated worker. Returning nil abandons the reply;
 * returning a result publishes it once, before the worker exits. Crashes
 * and normal abandonment need no timeout or cooperation from the worker.
 */
/** @template Req, Res @param {((a0: Req) => (AcrSession__SessionResult<Res> | null))} handler @param {Req} request @caps (!actors !e) @returns {AcrSession__SessionResult<Res>} */
function acr_session__sessionCall(handler, request) {
  const replyTo = self();
  const worker = spawn(
    (() => {
      monitor(replyTo);
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg === sym("start"))) {
        const result = handler(request);
        if ((result === null)) {
          return null;
        } else {
          return send(replyTo, AcrSession__SessionAnswer(self(), result));
        }
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const from = head(tail(__xar_msg));
        if (al_equal(from, replyTo)) {
          return null;
        }
      }
      return null;
    }),
    null
  );
  monitor(worker);
  send(worker, sym("start"));
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionAnswer")) {
    const from = __xar_msg.from;
    const result = __xar_msg.result;
    if (al_equal(from, worker)) {
      acr_session__awaitDown(worker);
      return result;
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(from, worker)) {
      return acr_session__makeSessionclosed(reason);
    }
  }
  return null;
}

/** Drain any queued credit acks and local pending credit counters from peer without blocking. */
// local
/** @template M @param {Pid<M>} peer @caps !actors @returns {boolean} */
function acr_session__sessionDrainAcks(peer) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__SessionAck")) {
      const from = __xar_m.from;
      if (al_equal(from, peer)) {
        return acr_session__sessionDrainAcks(peer);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__SessionPending")) {
      const from = __xar_m.from;
      if (al_equal(from, peer)) {
        return acr_session__sessionDrainAcks(peer);
      }
    }
    return null;
  }
}

/** Pop any local unacknowledged receive count for peer without blocking. */
// local
/** @template M @param {Pid<M>} peer @caps !actors @returns {bigint} */
function acr_session__sessionPopPending(peer) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return 0n;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__SessionPending")) {
      const from = __xar_m.from;
      const count = __xar_m.count;
      if (al_equal(from, peer)) {
        return count;
      }
    }
    return null;
  }
}

/**
 * Batch returned credits by the lane capacity so at most one SessionAck is ever in flight per lane
 * and endpoint mailbox occupancy never exceeds capacity + 2 (so capacity 2 fits ALIEN_ACR_MAX_MBOX=4).
 */
// local
/** @template A, B @param {Pid<AcrSession__SessionWire<A>>} owner @param {Pid<AcrSession__SessionWire<B>>} peer @param {Pid<string>} peerId @param {bigint} cap @caps !actors @returns {boolean} */
function acr_session__sessionReturnCredit(owner, peer, peerId, cap) {
  if ((cap <= 1n)) {
    send(peer, AcrSession__SessionAck(self(), 1n));
    return true;
  } else {
    const n = al_wrap((acr_session__sessionPopPending(peer) + 1n));
    if ((n >= cap)) {
      send(peer, AcrSession__SessionAck(self(), n));
      return true;
    } else {
      send(owner, AcrSession__SessionPending(peerId, n));
      return true;
    }
  }
}

/**
 * Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
 * immediately if this endpoint's gate is already retired (peer DOWN already consumed).
 */
// local
/** @template A, B @param {AcrSession__SessionPeer<A, B>} endpoint @caps !actors @returns {boolean} */
function acr_session__sessionSpend(endpoint) {
  const owner = acr_session__sessionpeerLocal(endpoint);
  const peer = acr_session__sessionpeerRemote(endpoint);
  const gate = acr_session__sessionpeerGate(endpoint);
  if (((!(al_equal(self(), owner))) || (!al_truthy(acr_session____acr_rt_pid_alive(gate))))) {
    return null;
  } else {
    const dead = (() => {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__SessionPeerDown")) {
          const from = __xar_m.from;
          const reason = __xar_m.reason;
          if (al_equal(from, peer)) {
            send(owner, AcrSession__SessionPeerDown(from, reason));
            return true;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const from = head(tail(__xar_m));
          const reason = head(tail(tail(__xar_m)));
          if (al_equal(from, peer)) {
            acr_session__sessionDrainAcks(peer);
            send(owner, AcrSession__SessionPeerDown(from, reason));
            return true;
          }
        }
        return null;
      }
    })();
    if (al_truthy(dead)) {
      return null;
    } else {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionAck")) {
        const from = __xar_msg.from;
        const count = __xar_msg.count;
        if (al_equal(from, peer)) {
          if ((count > 1n)) {
            send(owner, AcrSession__SessionAck(from, al_wrap((count - 1n))));
          }
          return true;
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionPeerDown")) {
        const from = __xar_msg.from;
        const reason = __xar_msg.reason;
        if (al_equal(from, peer)) {
          send(owner, AcrSession__SessionPeerDown(from, reason));
          return null;
        }
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const from = head(tail(__xar_msg));
        const reason = head(tail(tail(__xar_msg)));
        if (al_equal(from, peer)) {
          acr_session__sessionDrainAcks(peer);
          send(owner, AcrSession__SessionPeerDown(from, reason));
          return null;
        }
      }
      return null;
    }
  }
}

/** Send a credited typed data step to the peer in a local session. */
/** @template A, B @param {AcrSession__SessionPeer<A, B>} endpoint @param {B} value @caps !actors @returns {boolean} */
function acr_session__sessionSend(endpoint, value) {
  if (al_truthy(acr_session__sessionSpend(endpoint))) {
    send(acr_session__sessionpeerRemote(endpoint), AcrSession__SessionData(self(), value));
    return true;
  } else {
    return null;
  }
}

/**
 * Receive the next frame from a monitored peer, returning batched credit. A choice
 * in a data step is an error, rather than a message to skip past.
 */
/** @template A, B @param {AcrSession__SessionPeer<A, B>} endpoint @caps !actors @returns {AcrSession__SessionResult<A>} */
function acr_session__sessionRecv(endpoint) {
  const owner = acr_session__sessionpeerLocal(endpoint);
  const peer = acr_session__sessionpeerRemote(endpoint);
  const peerId = acr_session__sessionpeerRemoteId(endpoint);
  const cap = acr_session__sessionpeerCapacity(endpoint);
  const gate = acr_session__sessionpeerGate(endpoint);
  if ((!(al_equal(self(), owner)))) {
    return acr_session__makeSessionclosed(sym("not-owner"));
  } else if ((!al_truthy(acr_session____acr_rt_pid_alive(gate)))) {
    return acr_session__makeSessionclosed(sym("closed"));
  } else {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionData")) {
      const from = __xar_msg.from;
      const value = __xar_msg.value;
      if (al_equal(from, peer)) {
        acr_session__sessionReturnCredit(owner, peer, peerId, cap);
        return acr_session__makeSessionreply(value);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__Select")) {
      const from = __xar_msg.from;
      if (al_equal(from, peer)) {
        acr_session__sessionReturnCredit(owner, peer, peerId, cap);
        return acr_session__makeSessionclosed(sym("protocol"));
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionPeerDown")) {
      const from = __xar_msg.from;
      const reason = __xar_msg.reason;
      if (al_equal(from, peer)) {
        acr_session__sessionDrainAcks(peer);
        acr_session__sessionRetireGate(gate);
        return acr_session__makeSessionclosed(reason);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, peer)) {
        acr_session__sessionDrainAcks(peer);
        acr_session__sessionRetireGate(gate);
        return acr_session__makeSessionclosed(reason);
      }
    }
    return null;
  }
}

/** Choose the next branch (nil left, t right) for both session participants. */
/** @template A, B @param {AcrSession__SessionPeer<A, B>} endpoint @param {boolean} right @caps !actors @returns {boolean} */
function acr_session__sessionSelect(endpoint, right) {
  if (al_truthy(acr_session__sessionSpend(endpoint))) {
    send(acr_session__sessionpeerRemote(endpoint), AcrSession__Select(self(), right));
    return true;
  } else {
    return null;
  }
}

/** Accept the peer's choice, returning batched credit, or report a wrong step or peer exit. */
/** @template A, B @param {AcrSession__SessionPeer<A, B>} endpoint @caps !actors @returns {(AcrSession__Offer | AcrSession__SessionClosed)} */
function acr_session__sessionOffer(endpoint) {
  const owner = acr_session__sessionpeerLocal(endpoint);
  const peer = acr_session__sessionpeerRemote(endpoint);
  const peerId = acr_session__sessionpeerRemoteId(endpoint);
  const cap = acr_session__sessionpeerCapacity(endpoint);
  const gate = acr_session__sessionpeerGate(endpoint);
  if ((!(al_equal(self(), owner)))) {
    return acr_session__makeSessionclosed(sym("not-owner"));
  } else if ((!al_truthy(acr_session____acr_rt_pid_alive(gate)))) {
    return acr_session__makeSessionclosed(sym("closed"));
  } else {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__Select")) {
      const from = __xar_msg.from;
      const right = __xar_msg.right;
      if (al_equal(from, peer)) {
        acr_session__sessionReturnCredit(owner, peer, peerId, cap);
        return acr_session__makeOffer(right);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionData")) {
      const from = __xar_msg.from;
      if (al_equal(from, peer)) {
        acr_session__sessionReturnCredit(owner, peer, peerId, cap);
        return acr_session__makeSessionclosed(sym("protocol"));
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionPeerDown")) {
      const from = __xar_msg.from;
      const reason = __xar_msg.reason;
      if (al_equal(from, peer)) {
        acr_session__sessionDrainAcks(peer);
        acr_session__sessionRetireGate(gate);
        return acr_session__makeSessionclosed(reason);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, peer)) {
        acr_session__sessionDrainAcks(peer);
        acr_session__sessionRetireGate(gate);
        return acr_session__makeSessionclosed(reason);
      }
    }
    return null;
  }
}

/**
 * Drain remaining peer frames and credits until the peer's terminal DOWN arrives,
 * then retire the endpoint gate so subsequent calls return SessionClosed 'closed immediately.
 */
// local
/** @template M @param {Pid<M>} peer @param {Pid<string>} gate @caps !actors @returns {(boolean | AcrSession__SessionClosed)} */
function acr_session__sessionJoinPeer(peer, gate) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionPeerDown")) {
    const from = __xar_msg.from;
    const reason = __xar_msg.reason;
    if (al_equal(from, peer)) {
      acr_session__sessionDrainAcks(peer);
      acr_session__sessionRetireGate(gate);
      if (al_eq(reason, sym("normal"))) {
        return true;
      } else {
        return acr_session__makeSessionclosed(reason);
      }
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(from, peer)) {
      acr_session__sessionDrainAcks(peer);
      acr_session__sessionRetireGate(gate);
      if (al_eq(reason, sym("normal"))) {
        return true;
      } else {
        return acr_session__makeSessionclosed(reason);
      }
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionAck")) {
    const from = __xar_msg.from;
    if (al_equal(from, peer)) {
      return acr_session__sessionJoinPeer(peer, gate);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionPending")) {
    const from = __xar_msg.from;
    if (al_equal(from, peer)) {
      return acr_session__sessionJoinPeer(peer, gate);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__SessionData")) {
    const from = __xar_msg.from;
    if (al_equal(from, peer)) {
      return acr_session__sessionJoinPeer(peer, gate);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__Select")) {
    const from = __xar_msg.from;
    if (al_equal(from, peer)) {
      return acr_session__sessionJoinPeer(peer, gate);
    }
  }
  return null;
}

/**
 * Finish a local session cleanly when the owner ends on send/select, draining
 * remaining credits and consuming the peer's DOWN notice with zero stale messages.
 */
/** @template A, B @param {AcrSession__SessionPeer<A, B>} endpoint @caps !actors @returns {(boolean | AcrSession__SessionClosed)} */
function acr_session__sessionClose(endpoint) {
  const peer = acr_session__sessionpeerRemote(endpoint);
  const gate = acr_session__sessionpeerGate(endpoint);
  if ((!(al_equal(self(), acr_session__sessionpeerLocal(endpoint))))) {
    return acr_session__makeSessionclosed(sym("not-owner"));
  } else if ((!al_truthy(acr_session____acr_rt_pid_alive(gate)))) {
    return acr_session__makeSessionclosed(sym("closed"));
  } else {
    return acr_session__sessionJoinPeer(peer, gate);
  }
}

/** The private consumer inbox holds only credited data, EOF, producer abort, and local batch count. */
/** @template A @typedef {{ tag: "AcrSession__BoundedItem", value: A } | { tag: "AcrSession__BoundedEnd" } | { tag: "AcrSession__BoundedAbort", reason: string } | { tag: "AcrSession__BoundedPending", count: bigint }} AcrSession__BoundedFrame */
/** @param {A} value @template A @returns {AcrSession__BoundedFrame<A>} */
function AcrSession__BoundedItem(value) { return { tag: "AcrSession__BoundedItem", value }; }
/** @template A @returns {AcrSession__BoundedFrame<A>} */
function AcrSession__BoundedEnd() { return { tag: "AcrSession__BoundedEnd" }; }
/** @param {string} reason @template A @returns {AcrSession__BoundedFrame<A>} */
function AcrSession__BoundedAbort(reason) { return { tag: "AcrSession__BoundedAbort", reason }; }
/** @param {bigint} count @template A @returns {AcrSession__BoundedFrame<A>} */
function AcrSession__BoundedPending(count) { return { tag: "AcrSession__BoundedPending", count }; }

/** Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice. */
/** @typedef {{ tag: "AcrSession__ChanAck", from: Pid<string>, result: (boolean | AcrSession__SessionClosed) }} AcrSession__ChanReply */
/** @param {Pid<string>} from @param {(boolean | AcrSession__SessionClosed)} result @returns {AcrSession__ChanReply} */
function AcrSession__ChanAck(from, result) { return { tag: "AcrSession__ChanAck", from, result }; }

/** Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads). */
/** @template A @typedef {{ tag: "AcrSession__NoPendingSend" } | { tag: "AcrSession__HasPendingSend", value: A }} AcrSession__PendingSend */
/** @template A @returns {AcrSession__PendingSend<A>} */
function AcrSession__NoPendingSend() { return { tag: "AcrSession__NoPendingSend" }; }
/** @param {A} value @template A @returns {AcrSession__PendingSend<A>} */
function AcrSession__HasPendingSend(value) { return { tag: "AcrSession__HasPendingSend", value }; }

/** Messages delivered to the per-channel credit and atomic handoff coordinator. */
/** @template A @typedef {{ tag: "AcrSession__ChanSendReq", reply: Pid<AcrSession__ChanReply>, value: A } | { tag: "AcrSession__ChanCloseReq", reply: Pid<AcrSession__ChanReply> } | { tag: "AcrSession__ChanCredit", from: Pid<string>, count: bigint } | { tag: "AcrSession__ChanDrained", from: Pid<string> }} AcrSession__ChanCtrlMsg */
/** @param {Pid<AcrSession__ChanReply>} reply @param {A} value @template A @returns {AcrSession__ChanCtrlMsg<A>} */
function AcrSession__ChanSendReq(reply, value) { return { tag: "AcrSession__ChanSendReq", reply, value }; }
/** @param {Pid<AcrSession__ChanReply>} reply @template A @returns {AcrSession__ChanCtrlMsg<A>} */
function AcrSession__ChanCloseReq(reply) { return { tag: "AcrSession__ChanCloseReq", reply }; }
/** @param {Pid<string>} from @param {bigint} count @template A @returns {AcrSession__ChanCtrlMsg<A>} */
function AcrSession__ChanCredit(from, count) { return { tag: "AcrSession__ChanCredit", from, count }; }
/** @param {Pid<string>} from @template A @returns {AcrSession__ChanCtrlMsg<A>} */
function AcrSession__ChanDrained(from) { return { tag: "AcrSession__ChanDrained", from }; }

/** An actor-local SPSC writer backed by a monitored credit and handoff coordinator. */
/** @template A */
class AcrSession__BoundedChan {
  constructor(owner, ctrl, capacity) {
    this.owner = owner;
    this.ctrl = ctrl;
    this.capacity = capacity;
    Object.freeze(this);
  }
}

/** The read capability belongs to the private consumer worker. */
/** @template A */
class AcrSession__BoundedReceiver {
  constructor(reader, ctrl, batch) {
    this.reader = reader;
    this.ctrl = ctrl;
    this.batch = batch;
    Object.freeze(this);
  }
}

/** Return t iff the coordinator holds an unacknowledged producer send waiting for credit. */
// local
/** @template A @param {AcrSession__PendingSend<A>} ps @returns {boolean} */
function acr_session__pendingSendP(ps) {
  const __xar_m = ps;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__HasPendingSend")) {
    return true;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__NoPendingSend")) {
    return null;
  }
  return null;
}

/**
 * After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
 * return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
 */
// local
/** @template A @param {Pid<AcrSession__BoundedFrame<A>>} worker @param {string} reason @param {boolean} sent @caps !actors @returns {boolean} */
function acr_session__chanCtrlOwnerDead(worker, reason, sent) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanCredit")) {
    const from = __xar_msg.from;
    if (al_equal(from, worker)) {
      if (al_truthy(sent)) {
        return acr_session__chanCtrlOwnerDead(worker, reason, true);
      } else {
        send(worker, AcrSession__BoundedAbort(reason));
        return acr_session__chanCtrlOwnerDead(worker, reason, true);
      }
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanDrained")) {
    const from = __xar_msg.from;
    if (al_equal(from, worker)) {
      return acr_session__chanCtrlOwnerDead(worker, reason, true);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    if (al_equal(from, worker)) {
      return true;
    }
  }
  return null;
}

/**
 * After the consumer dies before close, answer further sends immediately with SessionClosed;
 * answer the producer's close the same way and exit, or exit once the producer terminates.
 */
// local
/** @param {Pid<AcrSession__ChanReply>} owner @param {string} reason @caps !actors @returns {boolean} */
function acr_session__chanCtrlDead(owner, reason) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanSendReq")) {
    const reply = __xar_msg.reply;
    send(reply, AcrSession__ChanAck(self(), acr_session__makeSessionclosed(reason)));
    return acr_session__chanCtrlDead(owner, reason);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanCloseReq")) {
    const reply = __xar_msg.reply;
    send(reply, AcrSession__ChanAck(self(), acr_session__makeSessionclosed(reason)));
    return true;
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanCredit")) {
    return acr_session__chanCtrlDead(owner, reason);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanDrained")) {
    return acr_session__chanCtrlDead(owner, reason);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    if (al_equal(from, owner)) {
      return true;
    }
  }
  return null;
}

/**
 * Wait for consumer exit after BoundedEnd has already been delivered atomically by the coordinator, then
 * answer the close and exit. If the producer dies first, the consumer already has BoundedEnd and exits cleanly.
 */
// local
/** @template A @param {Pid<AcrSession__ChanReply>} owner @param {Pid<AcrSession__BoundedFrame<A>>} worker @param {boolean} drained @caps !actors @returns {boolean} */
function acr_session__chanCtrlJoining(owner, worker, drained) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanCredit")) {
    const from = __xar_msg.from;
    if (al_equal(from, worker)) {
      return acr_session__chanCtrlJoining(owner, worker, drained);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanDrained")) {
    const from = __xar_msg.from;
    if (al_equal(from, worker)) {
      return acr_session__chanCtrlJoining(owner, worker, true);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(from, worker)) {
      if ((al_truthy(drained) && al_eq(reason, sym("normal")))) {
        send(owner, AcrSession__ChanAck(self(), true));
      } else {
        send(owner, AcrSession__ChanAck(self(), acr_session__makeSessionclosed(reason)));
      }
      return true;
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    if (al_equal(from, owner)) {
      return true;
    }
  }
  return null;
}

/** Receive the next control or lifecycle event for the bounded channel coordinator. */
// local
/** @template A @param {Pid<AcrSession__ChanReply>} owner @param {Pid<AcrSession__BoundedFrame<A>>} worker @param {bigint} credits @param {AcrSession__PendingSend<A>} pendingSend @param {boolean} waitingClose @caps !actors @returns {boolean} */
function acr_session__chanCtrlRecv(owner, worker, credits, pendingSend, waitingClose) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanSendReq")) {
    const reply = __xar_msg.reply;
    const value = __xar_msg.value;
    if ((credits > 0n)) {
      send(worker, AcrSession__BoundedItem(value));
      send(reply, AcrSession__ChanAck(self(), true));
      return acr_session__chanCtrlLoop(owner, worker, al_wrap((credits - 1n)), AcrSession__NoPendingSend(), null);
    } else {
      return acr_session__chanCtrlLoop(owner, worker, credits, AcrSession__HasPendingSend(value), null);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanCloseReq")) {
    const _reply = __xar_msg.reply;
    if ((credits > 0n)) {
      send(worker, AcrSession__BoundedEnd());
      return acr_session__chanCtrlJoining(owner, worker, null);
    } else {
      return acr_session__chanCtrlLoop(owner, worker, credits, AcrSession__NoPendingSend(), true);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanCredit")) {
    const from = __xar_msg.from;
    const count = __xar_msg.count;
    if (al_equal(from, worker)) {
      return acr_session__chanCtrlLoop(owner, worker, al_wrap((credits + count)), pendingSend, waitingClose);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(from, worker)) {
      if (al_truthy(waitingClose)) {
        send(owner, AcrSession__ChanAck(self(), acr_session__makeSessionclosed(reason)));
        return true;
      } else if (al_truthy(acr_session__pendingSendP(pendingSend))) {
        send(owner, AcrSession__ChanAck(self(), acr_session__makeSessionclosed(reason)));
        return acr_session__chanCtrlDead(owner, reason);
      } else {
        return acr_session__chanCtrlDead(owner, reason);
      }
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const from = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if (al_equal(from, owner)) {
      if ((credits > 0n)) {
        send(worker, AcrSession__BoundedAbort(reason));
        return acr_session__chanCtrlOwnerDead(worker, reason, true);
      } else {
        return acr_session__chanCtrlOwnerDead(worker, reason, null);
      }
    }
  }
  return null;
}

/**
 * Coordinate bounded channel credits and atomic frame/EOF handoff so credits never leak when a
 * producer raises or dies, consumer mailboxes never exceed capacity, and neither side is orphaned.
 */
// local
/** @template A @param {Pid<AcrSession__ChanReply>} owner @param {Pid<AcrSession__BoundedFrame<A>>} worker @param {bigint} credits @param {AcrSession__PendingSend<A>} pendingSend @param {boolean} waitingClose @caps !actors @returns {boolean} */
function acr_session__chanCtrlLoop(owner, worker, credits, pendingSend, waitingClose) {
  const __xar_m = pendingSend;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__HasPendingSend")) {
    const value = __xar_m.value;
    if ((credits > 0n)) {
      send(worker, AcrSession__BoundedItem(value));
      send(owner, AcrSession__ChanAck(self(), true));
      return acr_session__chanCtrlLoop(owner, worker, al_wrap((credits - 1n)), AcrSession__NoPendingSend(), null);
    } else {
      return acr_session__chanCtrlRecv(owner, worker, credits, pendingSend, null);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__NoPendingSend")) {
    if ((al_truthy(waitingClose) && (credits > 0n))) {
      send(worker, AcrSession__BoundedEnd());
      return acr_session__chanCtrlJoining(owner, worker, null);
    } else {
      return acr_session__chanCtrlRecv(owner, worker, credits, pendingSend, waitingClose);
    }
  }
  return null;
}

/**
 * Start a credit coordinator that spawns and monitors the private consumer itself and then reports ready, so
 * neither actor can be orphaned: a producer that dies at any point leaves the coordinator to abort the consumer,
 * and a failed consumer spawn ends the coordinator, which this call raises as an error. Consumer credit returns
 * are batched at ceil(capacity/2) so at most 2 credit messages can be in flight, preserving mailbox headroom
 * for DOWN even when capacity == ALIEN_ACR_MAX_MBOX.
 */
/** @template A, Ignored @param {bigint} capacity @param {((a0: AcrSession__BoundedReceiver<A>) => Ignored)} consume @caps (!actors !e) @returns {AcrSession__BoundedChan<A>} */
function acr_session__boundedChanNew(capacity, consume) {
  if ((capacity <= 0n)) {
    throw new Error("bounded-chan-new: capacity must be positive");
  } else {
    const owner = self();
    const batch = al_wrap((al_wrap(al_div(capacity, 2n)) + (capacity & 1n)));
    const ctrl = spawn(
      (() => {
        monitor(owner);
        const me = self();
        const rawWorker = spawn(
          (() => {
            const reader = self();
            return consume(acr_session__makeBoundedreceiver(reader, me, batch));
          }),
          null
        );
        const worker = rawWorker;
        monitor(worker);
        send(owner, AcrSession__ChanAck(self(), true));
        return acr_session__chanCtrlLoop(owner, worker, capacity, AcrSession__NoPendingSend(), null);
      }),
      null
    );
    monitor(ctrl);
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanAck")) {
      const from = __xar_msg.from;
      if (al_equal(from, ctrl)) {
        return acr_session__makeBoundedchan(owner, ctrl, capacity);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, ctrl)) {
        throw new Error(("bounded-chan-new: coordinator exited before start: " + al_str(reason)));
      }
    }
    return null;
  }
}

/**
 * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p).
 * Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
 */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_session____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/**
 * Answer an operation on a coordinator that has exited. A finished close already consumed its DOWN; the DOWN
 * of a coordinator that crashed or was killed is consumed here once it has arrived, reporting its reason.
 */
// local
/** @template M @param {Pid<M>} ctrl @caps !actors @returns {AcrSession__SessionClosed} */
function acr_session__chanExitedResult(ctrl) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return acr_session__makeSessionclosed(sym("closed"));
  } else {
    const __xar_m = __xar_msg[1];
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const from = head(tail(__xar_m));
      const reason = head(tail(tail(__xar_m)));
      if (al_equal(from, ctrl)) {
        return acr_session__makeSessionclosed(reason);
      }
    }
    return null;
  }
}

/**
 * Atomically enqueue an item through the coordinator, blocking only when no credit is available.
 * Sends after SessionClosed or after close return SessionClosed immediately without blocking.
 */
/** @template A @param {AcrSession__BoundedChan<A>} ch @param {A} value @caps !actors @returns {(boolean | AcrSession__SessionClosed)} */
function acr_session__boundedChanSend(ch, value) {
  const owner = acr_session__boundedchanOwner(ch);
  const ctrl = acr_session__boundedchanCtrl(ch);
  if ((!(al_equal(self(), owner)))) {
    return acr_session__makeSessionclosed(sym("not-owner"));
  } else if ((!al_truthy(acr_session____acr_rt_pid_alive(ctrl)))) {
    return acr_session__chanExitedResult(ctrl);
  } else {
    send(ctrl, AcrSession__ChanSendReq(owner, value));
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanAck")) {
      const from = __xar_msg.from;
      const result = __xar_msg.result;
      if (al_equal(from, ctrl)) {
        return result;
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, ctrl)) {
        return acr_session__makeSessionclosed(reason);
      }
    }
    return null;
  }
}

/** Pop any local batched credit count without blocking. */
// local
/** @caps !actors @returns {bigint} */
function acr_session__boundedPopPending() {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return 0n;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__BoundedPending")) {
      const count = __xar_m.count;
      return count;
    }
    return null;
  }
}

/**
 * Consume the next item in FIFO order, batching credit returns so at most
 * two credit messages can be in flight at once. EOF and producer abort are final.
 */
/** @template A @param {AcrSession__BoundedReceiver<A>} receiver @caps !actors @returns {AcrSession__SessionResult<A>} */
function acr_session__boundedChanRecv(receiver) {
  const reader = acr_session__boundedreceiverReader(receiver);
  const ctrl = acr_session__boundedreceiverCtrl(receiver);
  const batch = acr_session__boundedreceiverBatch(receiver);
  if ((!(al_equal(self(), reader)))) {
    return acr_session__makeSessionclosed(sym("not-owner"));
  } else {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__BoundedItem")) {
      const value = __xar_msg.value;
      if ((batch <= 1n)) {
        send(ctrl, AcrSession__ChanCredit(self(), 1n));
      } else {
        const n = al_wrap((acr_session__boundedPopPending() + 1n));
        if ((n >= batch)) {
          send(ctrl, AcrSession__ChanCredit(self(), n));
        } else {
          send(reader, AcrSession__BoundedPending(n));
        }
      }
      return acr_session__makeSessionreply(value);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__BoundedEnd")) {
      acr_session__boundedPopPending();
      send(ctrl, AcrSession__ChanDrained(self()));
      return acr_session__makeSessionclosed(sym("closed"));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__BoundedAbort")) {
      const reason = __xar_msg.reason;
      acr_session__boundedPopPending();
      return acr_session__makeSessionclosed(reason);
    }
    return null;
  }
}

/**
 * Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
 * DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
 * close or SessionClosed return SessionClosed immediately without blocking.
 */
/** @template A @param {AcrSession__BoundedChan<A>} ch @caps !actors @returns {(boolean | AcrSession__SessionClosed)} */
function acr_session__boundedChanClose(ch) {
  const owner = acr_session__boundedchanOwner(ch);
  const ctrl = acr_session__boundedchanCtrl(ch);
  if ((!(al_equal(self(), owner)))) {
    return acr_session__makeSessionclosed(sym("not-owner"));
  } else if ((!al_truthy(acr_session____acr_rt_pid_alive(ctrl)))) {
    return acr_session__chanExitedResult(ctrl);
  } else {
    send(ctrl, AcrSession__ChanCloseReq(owner));
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrSession__ChanAck")) {
      const from = __xar_msg.from;
      const res = __xar_msg.result;
      if (al_equal(from, ctrl)) {
        acr_session__awaitDown(ctrl);
        return res;
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, ctrl)) {
        return acr_session__makeSessionclosed(reason);
      }
    }
    return null;
  }
}

/**
 * Finite graph node. Payload labels are application-level type names;
 * choice edge order is significant (left then right).
 */
/** @typedef {{ tag: "AcrSession__ProtocolEnd" } | { tag: "AcrSession__ProtocolSend", label: string, next: bigint } | { tag: "AcrSession__ProtocolRecv", label: string, next: bigint } | { tag: "AcrSession__ProtocolOffer", left: bigint, right: bigint } | { tag: "AcrSession__ProtocolSelect", left: bigint, right: bigint }} AcrSession__ProtocolStep */
/** @returns {AcrSession__ProtocolStep} */
function AcrSession__ProtocolEnd() { return { tag: "AcrSession__ProtocolEnd" }; }
/** @param {string} label @param {bigint} next @returns {AcrSession__ProtocolStep} */
function AcrSession__ProtocolSend(label, next) { return { tag: "AcrSession__ProtocolSend", label, next }; }
/** @param {string} label @param {bigint} next @returns {AcrSession__ProtocolStep} */
function AcrSession__ProtocolRecv(label, next) { return { tag: "AcrSession__ProtocolRecv", label, next }; }
/** @param {bigint} left @param {bigint} right @returns {AcrSession__ProtocolStep} */
function AcrSession__ProtocolOffer(left, right) { return { tag: "AcrSession__ProtocolOffer", left, right }; }
/** @param {bigint} left @param {bigint} right @returns {AcrSession__ProtocolStep} */
function AcrSession__ProtocolSelect(left, right) { return { tag: "AcrSession__ProtocolSelect", left, right }; }

/** Node zero is the initial state; edges are zero-based indices, including back edges. */
/** @typedef {readonly AcrSession__ProtocolStep[]} AcrSession__Protocol */

/** Swap node directions without changing the graph topology or labels. */
// local
/** @param {AcrSession__ProtocolStep} step @returns {AcrSession__ProtocolStep} */
function acr_session__dualStep(step) {
  const __xar_m = step;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolEnd")) {
    return step;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolSend")) {
    const label = __xar_m.label;
    const next = __xar_m.next;
    return AcrSession__ProtocolRecv(label, next);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolRecv")) {
    const label = __xar_m.label;
    const next = __xar_m.next;
    return AcrSession__ProtocolSend(label, next);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolOffer")) {
    const left = __xar_m.left;
    const right = __xar_m.right;
    return AcrSession__ProtocolSelect(left, right);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolSelect")) {
    const left = __xar_m.left;
    const right = __xar_m.right;
    return AcrSession__ProtocolOffer(left, right);
  }
  return null;
}

/** Build the vector of dual nodes in original index order without apply-arity limits. */
// local
/** @param {AcrSession__Protocol} p @param {bigint} i @param {bigint} n @param {AcrSession__Protocol} acc @returns {AcrSession__Protocol} */
function acr_session__dualNodes(p, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    return acr_session__dualNodes(p, al_wrap((i + 1n)), n, mapPut(acc, i, acr_session__dualStep(al_at(p, i))));
  }
}

/** Construct the dual finite automaton, leaving malformed edges for validation. */
/** @param {AcrSession__Protocol} p @returns {AcrSession__Protocol} */
function acr_session__protocolDual(p) {
  return acr_session__dualNodes(p, 0n, al_len(p), p);
}

/** Check that a state reference is valid before indexing. */
// local
/** @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_session__validIndex(i, n) {
  return (al_bool((i >= 0n)) && al_bool((i < n)));
}

/** Reject malformed edges, even in unreachable states. */
// local
/** @param {AcrSession__Protocol} p @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_session__validNodes(p, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    return (
      al_truthy((() => {
        const __xar_m = al_at(p, i);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolEnd")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolSend")) {
          const next = __xar_m.next;
          return acr_session__validIndex(next, n);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolRecv")) {
          const next = __xar_m.next;
          return acr_session__validIndex(next, n);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolOffer")) {
          const l = __xar_m.left;
          const r = __xar_m.right;
          return (al_truthy(acr_session__validIndex(l, n)) ? acr_session__validIndex(r, n) : null);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrSession__ProtocolSelect")) {
          const l = __xar_m.left;
          const r = __xar_m.right;
          return (al_truthy(acr_session__validIndex(l, n)) ? acr_session__validIndex(r, n) : null);
        }
        return null;
      })())
        ? acr_session__validNodes(p, al_wrap((i + 1n)), n)
        : null
    );
  }
}

/**
 * Compare one pair of node heads and enqueue their continuations.
 * Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
 */
// local
/** @param {AcrSession__ProtocolStep} a @param {AcrSession__ProtocolStep} b @param {readonly [bigint, bigint][]} todo @returns {(string | readonly [bigint, bigint][])} */
function acr_session__dualEdges(a, b, todo) {
  const __xar_m = cons(a, b);
  if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "AcrSession__ProtocolEnd") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "AcrSession__ProtocolEnd"))) {
    return todo;
  }
  if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "AcrSession__ProtocolSend") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "AcrSession__ProtocolRecv"))) {
    const l = head(__xar_m).label;
    const n = head(__xar_m).next;
    const r = tail(__xar_m).label;
    const m = tail(__xar_m).next;
    if (al_eq(l, r)) {
      return cons(cons(n, m), todo);
    } else {
      return sym("mismatch");
    }
  }
  if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "AcrSession__ProtocolRecv") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "AcrSession__ProtocolSend"))) {
    const l = head(__xar_m).label;
    const n = head(__xar_m).next;
    const r = tail(__xar_m).label;
    const m = tail(__xar_m).next;
    if (al_eq(l, r)) {
      return cons(cons(n, m), todo);
    } else {
      return sym("mismatch");
    }
  }
  if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "AcrSession__ProtocolOffer") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "AcrSession__ProtocolSelect"))) {
    const l = head(__xar_m).left;
    const r = head(__xar_m).right;
    const m = tail(__xar_m).left;
    const n = tail(__xar_m).right;
    return cons(cons(l, m), cons(cons(r, n), todo));
  }
  if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "AcrSession__ProtocolSelect") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "AcrSession__ProtocolOffer"))) {
    const l = head(__xar_m).left;
    const r = head(__xar_m).right;
    const m = tail(__xar_m).left;
    const n = tail(__xar_m).right;
    return cons(cons(l, m), cons(cons(r, n), todo));
  }
  return sym("mismatch");
}

/** Explore the product only once per pair; cycles and different node numbering are allowed. */
// local
/** @param {AcrSession__Protocol} a @param {AcrSession__Protocol} b @param {readonly [bigint, bigint][]} todo @param {ReadonlyMap<bigint, ReadonlyMap<bigint, boolean>>} seen @returns {boolean} */
function acr_session__dualWork(a, b, todo, seen) {
  if ((todo === null)) {
    return true;
  } else {
    const edge = head(todo);
    const i = head(edge);
    const j = tail(edge);
    const row = al_map_get_or(seen, i, new Map());
    if (row.has(j)) {
      return acr_session__dualWork(a, b, tail(todo), seen);
    } else {
      const next = acr_session__dualEdges(al_at(a, i), al_at(b, j), tail(todo));
      if (symbolp(next)) {
        return null;
      } else {
        return acr_session__dualWork(a, b, next, mapPut(seen, i, mapPut(row, j, true)));
      }
    }
  }
}

/** Validate both graphs and check exact duality at their initial states. */
/** @param {AcrSession__Protocol} a @param {AcrSession__Protocol} b @returns {boolean} */
function acr_session__protocolCompatibleP(a, b) {
  const na = al_len(a);
  const nb = al_len(b);
  return (
    (na > 0n)
      ? (
        (nb > 0n)
          ? (
            al_truthy(acr_session__validNodes(a, 0n, na))
              ? (
                al_truthy(acr_session__validNodes(b, 0n, nb))
                  ? acr_session__dualWork(a, b, [cons(0n, 0n)], new Map())
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Exact duals with positive credit capacity can step until end under credited
 * session lanes (session-spawn-bounded). This checks descriptors, not callbacks.
 */
/** @param {AcrSession__Protocol} a @param {AcrSession__Protocol} b @param {bigint} capacity @returns {boolean} */
function acr_session__protocolDeadlockFreeP(a, b, capacity) {
  return ((capacity > 0n) ? acr_session__protocolCompatibleP(a, b) : null);
}

