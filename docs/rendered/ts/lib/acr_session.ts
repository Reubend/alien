// [Alien pure view (ts) | 40 fns, 13 structs | 30 effectful]
// effects: spawn=5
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

export namespace acr_session {
  // export: sessionclosed, make-sessionclosed, sessionclosed-p, sessionclosed-reason, sessionreply, make-sessionreply, sessionreply-p, sessionreply-value, sessionresult, replychan, session-spawn, session-spawn-bounded, session-close, session-call, sessionwire, sessionpeer, session-send, session-recv, select, offer, offer-p, offer-right, session-select, session-offer, boundedchan, boundedreceiver, bounded-chan-new, bounded-chan-send, bounded-chan-recv, bounded-chan-close, protocol, protocolstep, protocolend, protocolsend, protocolrecv, protocoloffer, protocolselect, protocol-dual, protocol-compatible-p, protocol-deadlock-free-p

  /** In-band terminal result for an abandoned, crashed or closed session. */
  export interface SessionClosed {
    readonly reason: string;
  }

  /** A success wrapper distinguishes even a nil payload from abandonment. */
  export interface SessionReply<A> {
    readonly value: A;
  }

  /** Result of a reply or receive, including peer failure. */
  export type SessionResult<A> = SessionReply<A> | SessionClosed;

  /** Per-call wire envelope. The fresh worker pid is the correlation key. */
  export type ReplyFrame<A> = { tag: "SessionAnswer"; from: Pid<string>; result: SessionResult<A> };
  export function SessionAnswer<A>(from: Pid<string>, result: SessionResult<A>): ReplyFrame<A> { return { tag: "SessionAnswer", from, result }; }

  /** A private-to-the-call, typed destination for the worker's single reply. */
  export type ReplyChan<A> = Pid<ReplyFrame<A>>;

  /** Wire protocol for a credited binary conversation (excluding runtime DOWN notices). */
  export type SessionWire<A> = { tag: "SessionData"; from: Pid<string>; value: A } | { tag: "Select"; from: Pid<string>; right: boolean } | { tag: "SessionAck"; from: Pid<string>; count: bigint } | { tag: "SessionPending"; from: Pid<string>; count: bigint } | { tag: "SessionPeerDown"; from: Pid<string>; reason: string };
  export function SessionData<A>(from: Pid<string>, value: A): SessionWire<A> { return { tag: "SessionData", from, value }; }
  export function Select<A>(from: Pid<string>, right: boolean): SessionWire<A> { return { tag: "Select", from, right }; }
  export function SessionAck<A>(from: Pid<string>, count: bigint): SessionWire<A> { return { tag: "SessionAck", from, count }; }
  export function SessionPending<A>(from: Pid<string>, count: bigint): SessionWire<A> { return { tag: "SessionPending", from, count }; }
  export function SessionPeerDown<A>(from: Pid<string>, reason: string): SessionWire<A> { return { tag: "SessionPeerDown", from, reason }; }

  /** The accepted arm of an external choice. */
  export interface Offer {
    readonly right: boolean;
  }

  /**
   * The two wire types are fixed together so data receives infer the payload
   * from the endpoint, not from an unrelated caller-chosen return annotation.
   * gate is an endpoint-local sentinel actor retired synchronously the instant
   * this endpoint consumes its peer's terminal DOWN, cleanly separating an
   * already-consumed DOWN from one still in flight in rt_acr_reap_actor.
   */
  export interface SessionPeer<Incoming, Outgoing> {
    readonly local: Pid<SessionWire<Incoming>>;
    readonly remote: Pid<SessionWire<Outgoing>>;
    readonly remoteId: Pid<string>;
    readonly capacity: bigint;
    readonly gate: Pid<string>;
  }

  /**
   * Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
   * peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
   */
  // local
  /** @caps !actors */
  function sessionGateLoop(owner: Pid<string>): boolean {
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
  /** @caps !actors */
  function sessionSpawnGate(owner: Pid<string>): Pid<string> {
    return spawn(
      (() => {
        monitor(owner);
        return sessionGateLoop(owner);
      }),
      null
    );
  }

  /**
   * Discard any unread mail in an exiting worker's private mailbox before retiring its gate
   * so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
   */
  // local
  /** @caps !actors */
  function sessionDrainAll(): boolean {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      return sessionDrainAll();
    }
  }

  /**
   * Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
   * nil before returning and zero stale notices or live-actor slots remain.
   */
  // local
  /** @caps !actors */
  function sessionRetireGate(gate: Pid<string>): boolean {
    if ((!al_truthy(__acr_rt_pid_alive(gate)))) {
      return true;
    } else {
      monitor(gate);
      send(gate, sym("close"));
      awaitDown(gate);
      return true;
    }
  }

  /**
   * Start a local typed worker with an explicit per-lane credit window.
   * Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
   */
  /** @caps (!actors !e) */
  export function sessionSpawnBounded<Incoming, Outgoing, Ignored>(capacity: bigint, worker: ((a0: SessionPeer<Outgoing, Incoming>) => Ignored)): SessionPeer<Incoming, Outgoing> {
    if ((capacity <= 0n)) {
      throw new Error("session-spawn-bounded: capacity must be positive");
    } else {
      const ownerId: Pid<string> = self();
      const owner: Pid<SessionWire<Incoming>> = self();
      const ownerGate = sessionSpawnGate(ownerId);
      const rawPeer = spawn(
        (() => {
          monitor(owner);
          const local: Pid<SessionWire<Outgoing>> = self();
          const localId: Pid<string> = self();
          const peerGate = sessionSpawnGate(localId);
          send(local, SessionAck(ownerId, capacity));
          worker(makeSessionpeer(local, owner, ownerId, capacity, peerGate));
          sessionDrainAll();
          return sessionRetireGate(peerGate);
        }),
        null
      );
      const peerId: Pid<string> = rawPeer;
      const peer: Pid<SessionWire<Outgoing>> = rawPeer;
      monitor(peer);
      send(owner, SessionAck(peerId, capacity));
      return makeSessionpeer(owner, peer, peerId, capacity, ownerGate);
    }
  }

  /**
   * Start a local typed worker with a default credit window of 2 per lane
   * (safe under ALIEN_ACR_MAX_MBOX=4).
   */
  /** @caps (!actors !e) */
  export function sessionSpawn<Incoming, Outgoing, Ignored>(worker: ((a0: SessionPeer<Outgoing, Incoming>) => Ignored)): SessionPeer<Incoming, Outgoing> {
    return sessionSpawnBounded(2n, worker);
  }

  /** Consume the worker's terminal notification so successful calls leave no DOWN behind. */
  // local
  /** @caps !actors */
  function awaitDown<M>(peer: Pid<M>): string {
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
  /** @caps (!actors !e) */
  export function sessionCall<Req, Res>(handler: ((a0: Req) => SessionResult<Res> | null), request: Req): SessionResult<Res> {
    const replyTo: ReplyChan<Res> = self();
    const worker: Pid<string> = spawn(
      (() => {
        monitor(replyTo);
        const __xar_msg = recv(); // recv-match
        if ((__xar_msg === sym("start"))) {
          const result = handler(request);
          if ((result === null)) {
            return null;
          } else {
            return send(replyTo, SessionAnswer(self(), result));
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
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionAnswer")) {
      const from = __xar_msg.from;
      const result = __xar_msg.result;
      if (al_equal(from, worker)) {
        awaitDown(worker);
        return result;
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, worker)) {
        return makeSessionclosed(reason);
      }
    }
    return null;
  }

  /** Drain any queued credit acks and local pending credit counters from peer without blocking. */
  // local
  /** @caps !actors */
  function sessionDrainAcks<M>(peer: Pid<M>): boolean {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SessionAck")) {
        const from = __xar_m.from;
        if (al_equal(from, peer)) {
          return sessionDrainAcks(peer);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SessionPending")) {
        const from = __xar_m.from;
        if (al_equal(from, peer)) {
          return sessionDrainAcks(peer);
        }
      }
      return null;
    }
  }

  /** Pop any local unacknowledged receive count for peer without blocking. */
  // local
  /** @caps !actors */
  function sessionPopPending<M>(peer: Pid<M>): bigint {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return 0n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SessionPending")) {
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
  /** @caps !actors */
  function sessionReturnCredit<A, B>(owner: Pid<SessionWire<A>>, peer: Pid<SessionWire<B>>, peerId: Pid<string>, cap: bigint): boolean {
    if ((cap <= 1n)) {
      send(peer, SessionAck(self(), 1n));
      return true;
    } else {
      const n = al_wrap((sessionPopPending(peer) + 1n));
      if ((n >= cap)) {
        send(peer, SessionAck(self(), n));
        return true;
      } else {
        send(owner, SessionPending(peerId, n));
        return true;
      }
    }
  }

  /**
   * Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
   * immediately if this endpoint's gate is already retired (peer DOWN already consumed).
   */
  // local
  /** @caps !actors */
  function sessionSpend<A, B>(endpoint: SessionPeer<A, B>): boolean {
    const owner = sessionpeerLocal(endpoint);
    const peer = sessionpeerRemote(endpoint);
    const gate = sessionpeerGate(endpoint);
    if (((!(al_equal(self(), owner))) || (!al_truthy(__acr_rt_pid_alive(gate))))) {
      return null;
    } else {
      const dead = (() => {
        const __xar_msg = recvTimeout(0n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SessionPeerDown")) {
            const from = __xar_m.from;
            const reason = __xar_m.reason;
            if (al_equal(from, peer)) {
              send(owner, SessionPeerDown(from, reason));
              return true;
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const from = head(tail(__xar_m));
            const reason = head(tail(tail(__xar_m)));
            if (al_equal(from, peer)) {
              sessionDrainAcks(peer);
              send(owner, SessionPeerDown(from, reason));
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
        if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionAck")) {
          const from = __xar_msg.from;
          const count = __xar_msg.count;
          if (al_equal(from, peer)) {
            if ((count > 1n)) {
              send(owner, SessionAck(from, al_wrap((count - 1n))));
            }
            return true;
          }
        }
        if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionPeerDown")) {
          const from = __xar_msg.from;
          const reason = __xar_msg.reason;
          if (al_equal(from, peer)) {
            send(owner, SessionPeerDown(from, reason));
            return null;
          }
        }
        if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
          const from = head(tail(__xar_msg));
          const reason = head(tail(tail(__xar_msg)));
          if (al_equal(from, peer)) {
            sessionDrainAcks(peer);
            send(owner, SessionPeerDown(from, reason));
            return null;
          }
        }
        return null;
      }
    }
  }

  /** Send a credited typed data step to the peer in a local session. */
  /** @caps !actors */
  export function sessionSend<A, B>(endpoint: SessionPeer<A, B>, value: B): boolean {
    if (al_truthy(sessionSpend(endpoint))) {
      send(sessionpeerRemote(endpoint), SessionData(self(), value));
      return true;
    } else {
      return null;
    }
  }

  /**
   * Receive the next frame from a monitored peer, returning batched credit. A choice
   * in a data step is an error, rather than a message to skip past.
   */
  /** @caps !actors */
  export function sessionRecv<A, B>(endpoint: SessionPeer<A, B>): SessionResult<A> {
    const owner = sessionpeerLocal(endpoint);
    const peer = sessionpeerRemote(endpoint);
    const peerId = sessionpeerRemoteId(endpoint);
    const cap = sessionpeerCapacity(endpoint);
    const gate = sessionpeerGate(endpoint);
    if ((!(al_equal(self(), owner)))) {
      return makeSessionclosed(sym("not-owner"));
    } else if ((!al_truthy(__acr_rt_pid_alive(gate)))) {
      return makeSessionclosed(sym("closed"));
    } else {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionData")) {
        const from = __xar_msg.from;
        const value = __xar_msg.value;
        if (al_equal(from, peer)) {
          sessionReturnCredit(owner, peer, peerId, cap);
          return makeSessionreply(value);
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "Select")) {
        const from = __xar_msg.from;
        if (al_equal(from, peer)) {
          sessionReturnCredit(owner, peer, peerId, cap);
          return makeSessionclosed(sym("protocol"));
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionPeerDown")) {
        const from = __xar_msg.from;
        const reason = __xar_msg.reason;
        if (al_equal(from, peer)) {
          sessionDrainAcks(peer);
          sessionRetireGate(gate);
          return makeSessionclosed(reason);
        }
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const from = head(tail(__xar_msg));
        const reason = head(tail(tail(__xar_msg)));
        if (al_equal(from, peer)) {
          sessionDrainAcks(peer);
          sessionRetireGate(gate);
          return makeSessionclosed(reason);
        }
      }
      return null;
    }
  }

  /** Choose the next branch (nil left, t right) for both session participants. */
  /** @caps !actors */
  export function sessionSelect<A, B>(endpoint: SessionPeer<A, B>, right: boolean): boolean {
    if (al_truthy(sessionSpend(endpoint))) {
      send(sessionpeerRemote(endpoint), Select(self(), right));
      return true;
    } else {
      return null;
    }
  }

  /** Accept the peer's choice, returning batched credit, or report a wrong step or peer exit. */
  /** @caps !actors */
  export function sessionOffer<A, B>(endpoint: SessionPeer<A, B>): Offer | SessionClosed {
    const owner = sessionpeerLocal(endpoint);
    const peer = sessionpeerRemote(endpoint);
    const peerId = sessionpeerRemoteId(endpoint);
    const cap = sessionpeerCapacity(endpoint);
    const gate = sessionpeerGate(endpoint);
    if ((!(al_equal(self(), owner)))) {
      return makeSessionclosed(sym("not-owner"));
    } else if ((!al_truthy(__acr_rt_pid_alive(gate)))) {
      return makeSessionclosed(sym("closed"));
    } else {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "Select")) {
        const from = __xar_msg.from;
        const right = __xar_msg.right;
        if (al_equal(from, peer)) {
          sessionReturnCredit(owner, peer, peerId, cap);
          return makeOffer(right);
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionData")) {
        const from = __xar_msg.from;
        if (al_equal(from, peer)) {
          sessionReturnCredit(owner, peer, peerId, cap);
          return makeSessionclosed(sym("protocol"));
        }
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionPeerDown")) {
        const from = __xar_msg.from;
        const reason = __xar_msg.reason;
        if (al_equal(from, peer)) {
          sessionDrainAcks(peer);
          sessionRetireGate(gate);
          return makeSessionclosed(reason);
        }
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const from = head(tail(__xar_msg));
        const reason = head(tail(tail(__xar_msg)));
        if (al_equal(from, peer)) {
          sessionDrainAcks(peer);
          sessionRetireGate(gate);
          return makeSessionclosed(reason);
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
  /** @caps !actors */
  function sessionJoinPeer<M>(peer: Pid<M>, gate: Pid<string>): boolean | SessionClosed {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionPeerDown")) {
      const from = __xar_msg.from;
      const reason = __xar_msg.reason;
      if (al_equal(from, peer)) {
        sessionDrainAcks(peer);
        sessionRetireGate(gate);
        if (al_eq(reason, sym("normal"))) {
          return true;
        } else {
          return makeSessionclosed(reason);
        }
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, peer)) {
        sessionDrainAcks(peer);
        sessionRetireGate(gate);
        if (al_eq(reason, sym("normal"))) {
          return true;
        } else {
          return makeSessionclosed(reason);
        }
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionAck")) {
      const from = __xar_msg.from;
      if (al_equal(from, peer)) {
        return sessionJoinPeer(peer, gate);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionPending")) {
      const from = __xar_msg.from;
      if (al_equal(from, peer)) {
        return sessionJoinPeer(peer, gate);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "SessionData")) {
      const from = __xar_msg.from;
      if (al_equal(from, peer)) {
        return sessionJoinPeer(peer, gate);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "Select")) {
      const from = __xar_msg.from;
      if (al_equal(from, peer)) {
        return sessionJoinPeer(peer, gate);
      }
    }
    return null;
  }

  /**
   * Finish a local session cleanly when the owner ends on send/select, draining
   * remaining credits and consuming the peer's DOWN notice with zero stale messages.
   */
  /** @caps !actors */
  export function sessionClose<A, B>(endpoint: SessionPeer<A, B>): boolean | SessionClosed {
    const peer = sessionpeerRemote(endpoint);
    const gate = sessionpeerGate(endpoint);
    if ((!(al_equal(self(), sessionpeerLocal(endpoint))))) {
      return makeSessionclosed(sym("not-owner"));
    } else if ((!al_truthy(__acr_rt_pid_alive(gate)))) {
      return makeSessionclosed(sym("closed"));
    } else {
      return sessionJoinPeer(peer, gate);
    }
  }

  /** The private consumer inbox holds only credited data, EOF, producer abort, and local batch count. */
  export type BoundedFrame<A> = { tag: "BoundedItem"; value: A } | { tag: "BoundedEnd" } | { tag: "BoundedAbort"; reason: string } | { tag: "BoundedPending"; count: bigint };
  export function BoundedItem<A>(value: A): BoundedFrame<A> { return { tag: "BoundedItem", value }; }
  export function BoundedEnd<A>(): BoundedFrame<A> { return { tag: "BoundedEnd" }; }
  export function BoundedAbort<A>(reason: string): BoundedFrame<A> { return { tag: "BoundedAbort", reason }; }
  export function BoundedPending<A>(count: bigint): BoundedFrame<A> { return { tag: "BoundedPending", count }; }

  /** Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice. */
  export type ChanReply = { tag: "ChanAck"; from: Pid<string>; result: boolean | SessionClosed };
  export function ChanAck(from: Pid<string>, result: boolean | SessionClosed): ChanReply { return { tag: "ChanAck", from, result }; }

  /** Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads). */
  export type PendingSend<A> = { tag: "NoPendingSend" } | { tag: "HasPendingSend"; value: A };
  export function NoPendingSend<A>(): PendingSend<A> { return { tag: "NoPendingSend" }; }
  export function HasPendingSend<A>(value: A): PendingSend<A> { return { tag: "HasPendingSend", value }; }

  /** Messages delivered to the per-channel credit and atomic handoff coordinator. */
  export type ChanCtrlMsg<A> = { tag: "ChanSendReq"; reply: Pid<ChanReply>; value: A } | { tag: "ChanCloseReq"; reply: Pid<ChanReply> } | { tag: "ChanCredit"; from: Pid<string>; count: bigint } | { tag: "ChanDrained"; from: Pid<string> };
  export function ChanSendReq<A>(reply: Pid<ChanReply>, value: A): ChanCtrlMsg<A> { return { tag: "ChanSendReq", reply, value }; }
  export function ChanCloseReq<A>(reply: Pid<ChanReply>): ChanCtrlMsg<A> { return { tag: "ChanCloseReq", reply }; }
  export function ChanCredit<A>(from: Pid<string>, count: bigint): ChanCtrlMsg<A> { return { tag: "ChanCredit", from, count }; }
  export function ChanDrained<A>(from: Pid<string>): ChanCtrlMsg<A> { return { tag: "ChanDrained", from }; }

  /** An actor-local SPSC writer backed by a monitored credit and handoff coordinator. */
  export interface BoundedChan<A> {
    readonly owner: Pid<ChanReply>;
    readonly ctrl: Pid<ChanCtrlMsg<A>>;
    readonly capacity: bigint;
  }

  /** The read capability belongs to the private consumer worker. */
  export interface BoundedReceiver<A> {
    readonly reader: Pid<BoundedFrame<A>>;
    readonly ctrl: Pid<ChanCtrlMsg<A>>;
    readonly batch: bigint;
  }

  /** Return t iff the coordinator holds an unacknowledged producer send waiting for credit. */
  // local
  function pendingSendP<A>(ps: PendingSend<A>): boolean {
    const __xar_m = ps;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HasPendingSend")) {
      return true;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "NoPendingSend")) {
      return null;
    }
    return null;
  }

  /**
   * After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
   * return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
   */
  // local
  /** @caps !actors */
  function chanCtrlOwnerDead<A>(worker: Pid<BoundedFrame<A>>, reason: string, sent: boolean): boolean {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanCredit")) {
      const from = __xar_msg.from;
      if (al_equal(from, worker)) {
        if (al_truthy(sent)) {
          return chanCtrlOwnerDead(worker, reason, true);
        } else {
          send(worker, BoundedAbort(reason));
          return chanCtrlOwnerDead(worker, reason, true);
        }
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanDrained")) {
      const from = __xar_msg.from;
      if (al_equal(from, worker)) {
        return chanCtrlOwnerDead(worker, reason, true);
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
  /** @caps !actors */
  function chanCtrlDead(owner: Pid<ChanReply>, reason: string): boolean {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanSendReq")) {
      const reply = __xar_msg.reply;
      send(reply, ChanAck(self(), makeSessionclosed(reason)));
      return chanCtrlDead(owner, reason);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanCloseReq")) {
      const reply = __xar_msg.reply;
      send(reply, ChanAck(self(), makeSessionclosed(reason)));
      return true;
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanCredit")) {
      return chanCtrlDead(owner, reason);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanDrained")) {
      return chanCtrlDead(owner, reason);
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
  /** @caps !actors */
  function chanCtrlJoining<A>(owner: Pid<ChanReply>, worker: Pid<BoundedFrame<A>>, drained: boolean): boolean {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanCredit")) {
      const from = __xar_msg.from;
      if (al_equal(from, worker)) {
        return chanCtrlJoining(owner, worker, drained);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanDrained")) {
      const from = __xar_msg.from;
      if (al_equal(from, worker)) {
        return chanCtrlJoining(owner, worker, true);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, worker)) {
        if ((al_truthy(drained) && al_eq(reason, sym("normal")))) {
          send(owner, ChanAck(self(), true));
        } else {
          send(owner, ChanAck(self(), makeSessionclosed(reason)));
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
  /** @caps !actors */
  function chanCtrlRecv<A>(owner: Pid<ChanReply>, worker: Pid<BoundedFrame<A>>, credits: bigint, pendingSend: PendingSend<A>, waitingClose: boolean): boolean {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanSendReq")) {
      const reply = __xar_msg.reply;
      const value = __xar_msg.value;
      if ((credits > 0n)) {
        send(worker, BoundedItem(value));
        send(reply, ChanAck(self(), true));
        return chanCtrlLoop(owner, worker, al_wrap((credits - 1n)), NoPendingSend(), null);
      } else {
        return chanCtrlLoop(owner, worker, credits, HasPendingSend(value), null);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanCloseReq")) {
      const _reply = __xar_msg.reply;
      if ((credits > 0n)) {
        send(worker, BoundedEnd());
        return chanCtrlJoining(owner, worker, null);
      } else {
        return chanCtrlLoop(owner, worker, credits, NoPendingSend(), true);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanCredit")) {
      const from = __xar_msg.from;
      const count = __xar_msg.count;
      if (al_equal(from, worker)) {
        return chanCtrlLoop(owner, worker, al_wrap((credits + count)), pendingSend, waitingClose);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, worker)) {
        if (al_truthy(waitingClose)) {
          send(owner, ChanAck(self(), makeSessionclosed(reason)));
          return true;
        } else if (al_truthy(pendingSendP(pendingSend))) {
          send(owner, ChanAck(self(), makeSessionclosed(reason)));
          return chanCtrlDead(owner, reason);
        } else {
          return chanCtrlDead(owner, reason);
        }
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const from = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if (al_equal(from, owner)) {
        if ((credits > 0n)) {
          send(worker, BoundedAbort(reason));
          return chanCtrlOwnerDead(worker, reason, true);
        } else {
          return chanCtrlOwnerDead(worker, reason, null);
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
  /** @caps !actors */
  function chanCtrlLoop<A>(owner: Pid<ChanReply>, worker: Pid<BoundedFrame<A>>, credits: bigint, pendingSend: PendingSend<A>, waitingClose: boolean): boolean {
    const __xar_m = pendingSend;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HasPendingSend")) {
      const value = __xar_m.value;
      if ((credits > 0n)) {
        send(worker, BoundedItem(value));
        send(owner, ChanAck(self(), true));
        return chanCtrlLoop(owner, worker, al_wrap((credits - 1n)), NoPendingSend(), null);
      } else {
        return chanCtrlRecv(owner, worker, credits, pendingSend, null);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "NoPendingSend")) {
      if ((al_truthy(waitingClose) && (credits > 0n))) {
        send(worker, BoundedEnd());
        return chanCtrlJoining(owner, worker, null);
      } else {
        return chanCtrlRecv(owner, worker, credits, pendingSend, waitingClose);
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
  /** @caps (!actors !e) */
  export function boundedChanNew<A, Ignored>(capacity: bigint, consume: ((a0: BoundedReceiver<A>) => Ignored)): BoundedChan<A> {
    if ((capacity <= 0n)) {
      throw new Error("bounded-chan-new: capacity must be positive");
    } else {
      const owner: Pid<ChanReply> = self();
      const batch = al_wrap((al_wrap(al_div(capacity, 2n)) + (capacity & 1n)));
      const ctrl: Pid<ChanCtrlMsg<A>> = spawn(
        (() => {
          monitor(owner);
          const me: Pid<ChanCtrlMsg<A>> = self();
          const rawWorker = spawn(
            (() => {
              const reader: Pid<BoundedFrame<A>> = self();
              return consume(makeBoundedreceiver(reader, me, batch));
            }),
            null
          );
          const worker: Pid<BoundedFrame<A>> = rawWorker;
          monitor(worker);
          send(owner, ChanAck(self(), true));
          return chanCtrlLoop(owner, worker, capacity, NoPendingSend(), null);
        }),
        null
      );
      monitor(ctrl);
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanAck")) {
        const from = __xar_msg.from;
        if (al_equal(from, ctrl)) {
          return makeBoundedchan(owner, ctrl, capacity);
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
  /** @caps !actors */
  function __acr_rt_pid_alive<M>(p: Pid<M>): boolean {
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
  /** @caps !actors */
  function chanExitedResult<M>(ctrl: Pid<M>): SessionClosed {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return makeSessionclosed(sym("closed"));
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const from = head(tail(__xar_m));
        const reason = head(tail(tail(__xar_m)));
        if (al_equal(from, ctrl)) {
          return makeSessionclosed(reason);
        }
      }
      return null;
    }
  }

  /**
   * Atomically enqueue an item through the coordinator, blocking only when no credit is available.
   * Sends after SessionClosed or after close return SessionClosed immediately without blocking.
   */
  /** @caps !actors */
  export function boundedChanSend<A>(ch: BoundedChan<A>, value: A): boolean | SessionClosed {
    const owner = boundedchanOwner(ch);
    const ctrl = boundedchanCtrl(ch);
    if ((!(al_equal(self(), owner)))) {
      return makeSessionclosed(sym("not-owner"));
    } else if ((!al_truthy(__acr_rt_pid_alive(ctrl)))) {
      return chanExitedResult(ctrl);
    } else {
      send(ctrl, ChanSendReq(owner, value));
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanAck")) {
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
          return makeSessionclosed(reason);
        }
      }
      return null;
    }
  }

  /** Pop any local batched credit count without blocking. */
  // local
  /** @caps !actors */
  function boundedPopPending(): bigint {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return 0n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "BoundedPending")) {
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
  /** @caps !actors */
  export function boundedChanRecv<A>(receiver: BoundedReceiver<A>): SessionResult<A> {
    const reader = boundedreceiverReader(receiver);
    const ctrl = boundedreceiverCtrl(receiver);
    const batch = boundedreceiverBatch(receiver);
    if ((!(al_equal(self(), reader)))) {
      return makeSessionclosed(sym("not-owner"));
    } else {
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "BoundedItem")) {
        const value = __xar_msg.value;
        if ((batch <= 1n)) {
          send(ctrl, ChanCredit(self(), 1n));
        } else {
          const n = al_wrap((boundedPopPending() + 1n));
          if ((n >= batch)) {
            send(ctrl, ChanCredit(self(), n));
          } else {
            send(reader, BoundedPending(n));
          }
        }
        return makeSessionreply(value);
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "BoundedEnd")) {
        boundedPopPending();
        send(ctrl, ChanDrained(self()));
        return makeSessionclosed(sym("closed"));
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "BoundedAbort")) {
        const reason = __xar_msg.reason;
        boundedPopPending();
        return makeSessionclosed(reason);
      }
      return null;
    }
  }

  /**
   * Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
   * DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
   * close or SessionClosed return SessionClosed immediately without blocking.
   */
  /** @caps !actors */
  export function boundedChanClose<A>(ch: BoundedChan<A>): boolean | SessionClosed {
    const owner = boundedchanOwner(ch);
    const ctrl = boundedchanCtrl(ch);
    if ((!(al_equal(self(), owner)))) {
      return makeSessionclosed(sym("not-owner"));
    } else if ((!al_truthy(__acr_rt_pid_alive(ctrl)))) {
      return chanExitedResult(ctrl);
    } else {
      send(ctrl, ChanCloseReq(owner));
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ChanAck")) {
        const from = __xar_msg.from;
        const res = __xar_msg.result;
        if (al_equal(from, ctrl)) {
          awaitDown(ctrl);
          return res;
        }
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const from = head(tail(__xar_msg));
        const reason = head(tail(tail(__xar_msg)));
        if (al_equal(from, ctrl)) {
          return makeSessionclosed(reason);
        }
      }
      return null;
    }
  }

  /**
   * Finite graph node. Payload labels are application-level type names;
   * choice edge order is significant (left then right).
   */
  export type ProtocolStep = { tag: "ProtocolEnd" } | { tag: "ProtocolSend"; label: string; next: bigint } | { tag: "ProtocolRecv"; label: string; next: bigint } | { tag: "ProtocolOffer"; left: bigint; right: bigint } | { tag: "ProtocolSelect"; left: bigint; right: bigint };
  export function ProtocolEnd(): ProtocolStep { return { tag: "ProtocolEnd" }; }
  export function ProtocolSend(label: string, next: bigint): ProtocolStep { return { tag: "ProtocolSend", label, next }; }
  export function ProtocolRecv(label: string, next: bigint): ProtocolStep { return { tag: "ProtocolRecv", label, next }; }
  export function ProtocolOffer(left: bigint, right: bigint): ProtocolStep { return { tag: "ProtocolOffer", left, right }; }
  export function ProtocolSelect(left: bigint, right: bigint): ProtocolStep { return { tag: "ProtocolSelect", left, right }; }

  /** Node zero is the initial state; edges are zero-based indices, including back edges. */
  export type Protocol = readonly ProtocolStep[];

  /** Swap node directions without changing the graph topology or labels. */
  // local
  function dualStep(step: ProtocolStep): ProtocolStep {
    const __xar_m = step;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolEnd")) {
      return step;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolSend")) {
      const label = __xar_m.label;
      const next = __xar_m.next;
      return ProtocolRecv(label, next);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolRecv")) {
      const label = __xar_m.label;
      const next = __xar_m.next;
      return ProtocolSend(label, next);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolOffer")) {
      const left = __xar_m.left;
      const right = __xar_m.right;
      return ProtocolSelect(left, right);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolSelect")) {
      const left = __xar_m.left;
      const right = __xar_m.right;
      return ProtocolOffer(left, right);
    }
    return null;
  }

  /** Build the vector of dual nodes in original index order without apply-arity limits. */
  // local
  function dualNodes(p: Protocol, i: bigint, n: bigint, acc: Protocol): Protocol {
    if ((i >= n)) {
      return acc;
    } else {
      return dualNodes(p, al_wrap((i + 1n)), n, mapPut(acc, i, dualStep(al_at(p, i))));
    }
  }

  /** Construct the dual finite automaton, leaving malformed edges for validation. */
  export function protocolDual(p: Protocol): Protocol {
    return dualNodes(p, 0n, al_len(p), p);
  }

  /** Check that a state reference is valid before indexing. */
  // local
  function validIndex(i: bigint, n: bigint): boolean {
    return (al_bool((i >= 0n)) && al_bool((i < n)));
  }

  /** Reject malformed edges, even in unreachable states. */
  // local
  function validNodes(p: Protocol, i: bigint, n: bigint): boolean {
    if ((i >= n)) {
      return true;
    } else {
      return (
        al_truthy((() => {
          const __xar_m = al_at(p, i);
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolEnd")) {
            return true;
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolSend")) {
            const next = __xar_m.next;
            return validIndex(next, n);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolRecv")) {
            const next = __xar_m.next;
            return validIndex(next, n);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolOffer")) {
            const l = __xar_m.left;
            const r = __xar_m.right;
            return (al_truthy(validIndex(l, n)) ? validIndex(r, n) : null);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ProtocolSelect")) {
            const l = __xar_m.left;
            const r = __xar_m.right;
            return (al_truthy(validIndex(l, n)) ? validIndex(r, n) : null);
          }
          return null;
        })())
          ? validNodes(p, al_wrap((i + 1n)), n)
          : null
      );
    }
  }

  /**
   * Compare one pair of node heads and enqueue their continuations.
   * Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
   */
  // local
  function dualEdges(a: ProtocolStep, b: ProtocolStep, todo: readonly [bigint, bigint][]): string | readonly [bigint, bigint][] {
    const __xar_m = cons(a, b);
    if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "ProtocolEnd") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "ProtocolEnd"))) {
      return todo;
    }
    if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "ProtocolSend") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "ProtocolRecv"))) {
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
    if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "ProtocolRecv") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "ProtocolSend"))) {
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
    if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "ProtocolOffer") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "ProtocolSelect"))) {
      const l = head(__xar_m).left;
      const r = head(__xar_m).right;
      const m = tail(__xar_m).left;
      const n = tail(__xar_m).right;
      return cons(cons(l, m), cons(cons(r, n), todo));
    }
    if ((isPair(__xar_m) && (head(__xar_m) !== null && typeof head(__xar_m) === "object" && head(__xar_m).tag === "ProtocolSelect") && (tail(__xar_m) !== null && typeof tail(__xar_m) === "object" && tail(__xar_m).tag === "ProtocolOffer"))) {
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
  function dualWork(a: Protocol, b: Protocol, todo: readonly [bigint, bigint][], seen: ReadonlyMap<bigint, ReadonlyMap<bigint, boolean>>): boolean {
    if ((todo === null)) {
      return true;
    } else {
      const edge = head(todo);
      const i = edge[0];
      const j = edge[1];
      const row: ReadonlyMap<bigint, boolean> = al_map_get_or(seen, i, new Map());
      if (row.has(j)) {
        return dualWork(a, b, tail(todo), seen);
      } else {
        const next = dualEdges(al_at(a, i), al_at(b, j), tail(todo));
        if (symbolp(next)) {
          return null;
        } else {
          return dualWork(a, b, next, mapPut(seen, i, mapPut(row, j, true)));
        }
      }
    }
  }

  /** Validate both graphs and check exact duality at their initial states. */
  export function protocolCompatibleP(a: Protocol, b: Protocol): boolean {
    const na = al_len(a);
    const nb = al_len(b);
    return (
      (na > 0n)
        ? (
          (nb > 0n)
            ? (
              al_truthy(validNodes(a, 0n, na))
                ? (al_truthy(validNodes(b, 0n, nb)) ? dualWork(a, b, [cons(0n, 0n)], new Map()) : null)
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
  export function protocolDeadlockFreeP(a: Protocol, b: Protocol, capacity: bigint): boolean {
    return ((capacity > 0n) ? protocolCompatibleP(a, b) : null);
  }

}

