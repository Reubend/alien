// [Alien pure view (js) | 112 fns, 16 structs | 64 effectful]
// effects: spawn=3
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
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_observer

// export: observer, obsopts, obsprocess, obsevent, obssummary, obssupnode, obsinternals, obscmd, obsreply, wssubcmd, obswsattach, obswsdetach, obsshutdown, obstargetdown, obsack, obsidreply, make-obsopts, obsopts-event-cap, obsopts-allow-kill, obsopts-node-name, obsopts-ws-enabled, obsopts-read-timeout-ms, observer-default-opts, observer-port, observer-ws-port, observer-pid, observer-kill-token, obsprocess-id, obsprocess-pid, obsprocess-name, obsprocess-status, obsprocess-role, obsprocess-tags, obsprocess-msg-count, obsprocess-latency-us, obsprocess-registered-ms, obsprocess-exited-ms, obsprocess-exit-reason, obsevent-seq, obsevent-ts-ms, obsevent-kind, obsevent-pid-id, obsevent-name, obsevent-detail, obsevent-latency-us, obssummary-live, obssummary-dead, obssummary-crashes, obssummary-total-registered, obssummary-total-messages, obssummary-total-events, obssummary-event-count, obssummary-event-cap, obssummary-uptime-ms, obssummary-throughput-per-sec, obssummary-supervisors, obssummary-ws-clients, obssupnode-id, obssupnode-pid, obssupnode-name, obssupnode-strategy, obssupnode-parent-id, obssupnode-children, obssupnode-restarts, obssupnode-health, obsinternals-dead-queue-len, obsinternals-sup-dead-count, obsinternals-sup-dead-queue-len, obsinternals-monitored-count, observer-start, observer-start-opts, observer-start-opts-with-token, observer-stop, observer-register, observer-unregister, observer-record-metric, observer-record-event, observer-processes, observer-process-info, observer-summary, observer-internals, observer-register-supervisor, observer-unregister-supervisor, observer-record-restart, observer-tree, observer-events, obs-json-escape, obs-html-escape

// import acr_http as http

// import acr_ws as ws

// import acr_supervisor as sup

// import acr_observer_http (queryparamres, qpmissing, qpfound, qpduplicate, parseNonnegI64, parsePosI64, constTimeEqP, originLoopbackSyntaxP, allowedOriginP, hostHeaderOkP, parseUniqueQueryParam, jsonStr, htmlEscapeStr, jsonEscapeStr, bytesToHex)

/**
 * Configuration options for an ACR observer instance.
 * allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
 */
class AcrObserver__ObsOpts {
  constructor(eventCap, allowKill, nodeName, wsEnabled, readTimeoutMs) {
    this.eventCap = eventCap;
    this.allowKill = allowKill;
    this.nodeName = nodeName;
    this.wsEnabled = wsEnabled;
    this.readTimeoutMs = readTimeoutMs;
    Object.freeze(this);
  }
}

/** Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors. */
/** @typedef {string} AcrObserver__ObsPidKey */

/** Control messages sent from the observer engine to a typed per-target watch/kill proxy actor. */
/** @typedef {{ tag: "AcrObserver__ObsProxyArm", engine: Pid<AcrObserver__ObsCmd> } | { tag: "AcrObserver__ObsProxyKill" } | { tag: "AcrObserver__ObsProxyStop" }} AcrObserver__ObsProxyCmd */
/** @param {Pid<AcrObserver__ObsCmd>} engine @returns {AcrObserver__ObsProxyCmd} */
function AcrObserver__ObsProxyArm(engine) { return { tag: "AcrObserver__ObsProxyArm", engine }; }
/** @returns {AcrObserver__ObsProxyCmd} */
function AcrObserver__ObsProxyKill() { return { tag: "AcrObserver__ObsProxyKill" }; }
/** @returns {AcrObserver__ObsProxyCmd} */
function AcrObserver__ObsProxyStop() { return { tag: "AcrObserver__ObsProxyStop" }; }

/** One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed. */
/** @typedef {{ tag: "AcrObserver__ObsProxyReady", proxy: Pid<AcrObserver__ObsProxyCmd> }} AcrObserver__ObsProxyAck */
/** @param {Pid<AcrObserver__ObsProxyCmd>} proxy @returns {AcrObserver__ObsProxyAck} */
function AcrObserver__ObsProxyReady(proxy) { return { tag: "AcrObserver__ObsProxyReady", proxy }; }

/** Snapshot record for a tracked actor in the observer registry. */
class AcrObserver__ObsProcess {
  constructor(id, pid, name, status, role, tags, msgCount, latencyUs, registeredMs, exitedMs, exitReason) {
    this.id = id;
    this.pid = pid;
    this.name = name;
    this.status = status;
    this.role = role;
    this.tags = tags;
    this.msgCount = msgCount;
    this.latencyUs = latencyUs;
    this.registeredMs = registeredMs;
    this.exitedMs = exitedMs;
    this.exitReason = exitReason;
    Object.freeze(this);
  }
}

/** Single trace or lifecycle event stored in the bounded ring buffer. */
class AcrObserver__ObsEvent {
  constructor(seq, tsMs, kind, pidId, name, detail, latencyUs) {
    this.seq = seq;
    this.tsMs = tsMs;
    this.kind = kind;
    this.pidId = pidId;
    this.name = name;
    this.detail = detail;
    this.latencyUs = latencyUs;
    Object.freeze(this);
  }
}

/** Aggregate runtime telemetry returned by observer-summary and GET /api/summary. */
class AcrObserver__ObsSummary {
  constructor(live, dead, crashes, totalRegistered, totalMessages, totalEvents, eventCount, eventCap, uptimeMs, throughputPerSec, supervisors, wsClients) {
    this.live = live;
    this.dead = dead;
    this.crashes = crashes;
    this.totalRegistered = totalRegistered;
    this.totalMessages = totalMessages;
    this.totalEvents = totalEvents;
    this.eventCount = eventCount;
    this.eventCap = eventCap;
    this.uptimeMs = uptimeMs;
    this.throughputPerSec = throughputPerSec;
    this.supervisors = supervisors;
    this.wsClients = wsClients;
    Object.freeze(this);
  }
}

/** Tracked supervisor node in the application topology tree. */
class AcrObserver__ObsSupNode {
  constructor(id, pid, name, strategy, parentId, children, restarts, health) {
    this.id = id;
    this.pid = pid;
    this.name = name;
    this.strategy = strategy;
    this.parentId = parentId;
    this.children = children;
    this.restarts = restarts;
    this.health = health;
    Object.freeze(this);
  }
}

/** Internal queue and monitor-table telemetry for verifying bounded memory invariants. */
class AcrObserver__ObsInternals {
  constructor(deadQueueLen, supDeadCount, supDeadQueueLen, monitoredCount) {
    this.deadQueueLen = deadQueueLen;
    this.supDeadCount = supDeadCount;
    this.supDeadQueueLen = supDeadQueueLen;
    this.monitoredCount = monitoredCount;
    Object.freeze(this);
  }
}

/**
 * Running observer instance handle returned by observer-start / observer-start-opts. router is the
 * stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
 */
class AcrObserver__Observer {
  constructor(router, httpPort, wsPort, httpSrv, wsSrv, opts, killToken) {
    this.router = router;
    this.httpPort = httpPort;
    this.wsPort = wsPort;
    this.httpSrv = httpSrv;
    this.wsSrv = wsSrv;
    this.opts = opts;
    this.killToken = killToken;
    Object.freeze(this);
  }
}

/** Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap. */
class AcrObserver__EventRing {
  constructor(cap, nextSeq, slots) {
    this.cap = cap;
    this.nextSeq = nextSeq;
    this.slots = slots;
    Object.freeze(this);
  }
}

/** Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue. */
class AcrObserver__DeadQueue {
  constructor(procs, p2id, head, tail, count, qLen) {
    this.procs = procs;
    this.p2id = p2id;
    this.head = head;
    this.tail = tail;
    this.count = count;
    this.qLen = qLen;
    Object.freeze(this);
  }
}

/** Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue. */
class AcrObserver__SupDeadQueue {
  constructor(sups, sp2id, head, tail, count, qLen) {
    this.sups = sups;
    this.sp2id = sp2id;
    this.head = head;
    this.tail = tail;
    this.count = count;
    this.qLen = qLen;
    Object.freeze(this);
  }
}

/** Internal mutable-by-recursion state owned exclusively by the observer engine actor. */
class AcrObserver__ObsState {
  constructor(startNs, opts, httpPort, myNode, nextId, nextSupId, procs, pidToId, monitored, deadHead, deadTail, deadCount, deadQLen, maxDead, sups, supPidToId, supDeadHead, supDeadTail, supDeadCount, supDeadQLen, maxDeadSups, ring, totalMessages, crashes, wsSubs) {
    this.startNs = startNs;
    this.opts = opts;
    this.httpPort = httpPort;
    this.myNode = myNode;
    this.nextId = nextId;
    this.nextSupId = nextSupId;
    this.procs = procs;
    this.pidToId = pidToId;
    this.monitored = monitored;
    this.deadHead = deadHead;
    this.deadTail = deadTail;
    this.deadCount = deadCount;
    this.deadQLen = deadQLen;
    this.maxDead = maxDead;
    this.sups = sups;
    this.supPidToId = supPidToId;
    this.supDeadHead = supDeadHead;
    this.supDeadTail = supDeadTail;
    this.supDeadCount = supDeadCount;
    this.supDeadQLen = supDeadQLen;
    this.maxDeadSups = maxDeadSups;
    this.ring = ring;
    this.totalMessages = totalMessages;
    this.crashes = crashes;
    this.wsSubs = wsSubs;
    Object.freeze(this);
  }
}

/** Messages sent from the observer engine to a per-client WebSocket pusher actor. */
/** @typedef {{ tag: "AcrObserver__WsPushJson", payload: string } | { tag: "AcrObserver__WsSubStop" }} AcrObserver__WsSubCmd */
/** @param {string} payload @returns {AcrObserver__WsSubCmd} */
function AcrObserver__WsPushJson(payload) { return { tag: "AcrObserver__WsPushJson", payload }; }
/** @returns {AcrObserver__WsSubCmd} */
function AcrObserver__WsSubStop() { return { tag: "AcrObserver__WsSubStop" }; }

/**
 * Messages accepted by the observer engine actor through its router (each RPC carries a unique
 * correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
 */
/** @typedef {{ tag: "AcrObserver__ObsSetHttpPort", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, port: bigint } | { tag: "AcrObserver__ObsGetHttpPort", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsReg", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, target: AcrObserver__ObsPidKey, proxy: Pid<AcrObserver__ObsProxyCmd>, name: string, role: string, tags: readonly string[] } | { tag: "AcrObserver__ObsUnreg", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, target: AcrObserver__ObsPidKey } | { tag: "AcrObserver__ObsMetric", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, target: AcrObserver__ObsPidKey, msgDelta: bigint, latencyUs: bigint } | { tag: "AcrObserver__ObsRecordEvent", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, kind: string, pidId: bigint, name: string, detail: string, latencyUs: bigint } | { tag: "AcrObserver__ObsGetProcesses", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetProcessInfo", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, target: AcrObserver__ObsPidKey } | { tag: "AcrObserver__ObsGetSummary", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetInternals", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsRegSup", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, supPid: AcrObserver__ObsPidKey, proxy: Pid<AcrObserver__ObsProxyCmd>, name: string, strategy: string, parentId: bigint, children: readonly bigint[], restarts: bigint, health: string } | { tag: "AcrObserver__ObsUnregSup", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, supPid: AcrObserver__ObsPidKey } | { tag: "AcrObserver__ObsRecordRestart", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, supId: bigint, detail: string } | { tag: "AcrObserver__ObsGetTree", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetEvents", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetSnapshotJson", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetSummaryJson", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetProcessesJson", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetTreeJson", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsGetEventsJson", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsKillById", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, id: bigint, origin: string } | { tag: "AcrObserver__ObsWsAttach", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint, sub: Pid<AcrObserver__WsSubCmd> } | { tag: "AcrObserver__ObsWsAck", sub: Pid<AcrObserver__WsSubCmd> } | { tag: "AcrObserver__ObsWsDetach", sub: Pid<AcrObserver__WsSubCmd> } | { tag: "AcrObserver__ObsShutdown", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsEngineUp", engine: Pid<AcrObserver__ObsCmd> } | { tag: "AcrObserver__ObsPushHttpPort", port: bigint } | { tag: "AcrObserver__ObsTargetDown", target: AcrObserver__ObsPidKey, reason: string } | { tag: "AcrObserver__ObsGetEngine", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint } | { tag: "AcrObserver__ObsRouterStop", replyTo: Pid<AcrObserver__ObsReply>, ref: bigint }} AcrObserver__ObsCmd */
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {bigint} port @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsSetHttpPort(replyTo, ref, port) { return { tag: "AcrObserver__ObsSetHttpPort", replyTo, ref, port }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetHttpPort(replyTo, ref) { return { tag: "AcrObserver__ObsGetHttpPort", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @param {Pid<AcrObserver__ObsProxyCmd>} proxy @param {string} name @param {string} role @param {readonly string[]} tags @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsReg(replyTo, ref, target, proxy, name, role, tags) { return { tag: "AcrObserver__ObsReg", replyTo, ref, target, proxy, name, role, tags }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsUnreg(replyTo, ref, target) { return { tag: "AcrObserver__ObsUnreg", replyTo, ref, target }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @param {bigint} msgDelta @param {bigint} latencyUs @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsMetric(replyTo, ref, target, msgDelta, latencyUs) { return { tag: "AcrObserver__ObsMetric", replyTo, ref, target, msgDelta, latencyUs }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {string} kind @param {bigint} pidId @param {string} name @param {string} detail @param {bigint} latencyUs @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsRecordEvent(replyTo, ref, kind, pidId, name, detail, latencyUs) { return { tag: "AcrObserver__ObsRecordEvent", replyTo, ref, kind, pidId, name, detail, latencyUs }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetProcesses(replyTo, ref) { return { tag: "AcrObserver__ObsGetProcesses", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetProcessInfo(replyTo, ref, target) { return { tag: "AcrObserver__ObsGetProcessInfo", replyTo, ref, target }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetSummary(replyTo, ref) { return { tag: "AcrObserver__ObsGetSummary", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetInternals(replyTo, ref) { return { tag: "AcrObserver__ObsGetInternals", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} supPid @param {Pid<AcrObserver__ObsProxyCmd>} proxy @param {string} name @param {string} strategy @param {bigint} parentId @param {readonly bigint[]} children @param {bigint} restarts @param {string} health @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsRegSup(replyTo, ref, supPid, proxy, name, strategy, parentId, children, restarts, health) { return { tag: "AcrObserver__ObsRegSup", replyTo, ref, supPid, proxy, name, strategy, parentId, children, restarts, health }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} supPid @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsUnregSup(replyTo, ref, supPid) { return { tag: "AcrObserver__ObsUnregSup", replyTo, ref, supPid }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {bigint} supId @param {string} detail @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsRecordRestart(replyTo, ref, supId, detail) { return { tag: "AcrObserver__ObsRecordRestart", replyTo, ref, supId, detail }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetTree(replyTo, ref) { return { tag: "AcrObserver__ObsGetTree", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetEvents(replyTo, ref) { return { tag: "AcrObserver__ObsGetEvents", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetSnapshotJson(replyTo, ref) { return { tag: "AcrObserver__ObsGetSnapshotJson", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetSummaryJson(replyTo, ref) { return { tag: "AcrObserver__ObsGetSummaryJson", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetProcessesJson(replyTo, ref) { return { tag: "AcrObserver__ObsGetProcessesJson", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetTreeJson(replyTo, ref) { return { tag: "AcrObserver__ObsGetTreeJson", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetEventsJson(replyTo, ref) { return { tag: "AcrObserver__ObsGetEventsJson", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {bigint} id @param {string} origin @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsKillById(replyTo, ref, id, origin) { return { tag: "AcrObserver__ObsKillById", replyTo, ref, id, origin }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {Pid<AcrObserver__WsSubCmd>} sub @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsWsAttach(replyTo, ref, sub) { return { tag: "AcrObserver__ObsWsAttach", replyTo, ref, sub }; }
/** @param {Pid<AcrObserver__WsSubCmd>} sub @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsWsAck(sub) { return { tag: "AcrObserver__ObsWsAck", sub }; }
/** @param {Pid<AcrObserver__WsSubCmd>} sub @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsWsDetach(sub) { return { tag: "AcrObserver__ObsWsDetach", sub }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsShutdown(replyTo, ref) { return { tag: "AcrObserver__ObsShutdown", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsCmd>} engine @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsEngineUp(engine) { return { tag: "AcrObserver__ObsEngineUp", engine }; }
/** @param {bigint} port @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsPushHttpPort(port) { return { tag: "AcrObserver__ObsPushHttpPort", port }; }
/** @param {AcrObserver__ObsPidKey} target @param {string} reason @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsTargetDown(target, reason) { return { tag: "AcrObserver__ObsTargetDown", target, reason }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsGetEngine(replyTo, ref) { return { tag: "AcrObserver__ObsGetEngine", replyTo, ref }; }
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @returns {AcrObserver__ObsCmd} */
function AcrObserver__ObsRouterStop(replyTo, ref) { return { tag: "AcrObserver__ObsRouterStop", replyTo, ref }; }

/** Correlated replies sent back from the observer engine actor to callers. */
/** @typedef {{ tag: "AcrObserver__ObsAck", ref: bigint, ok: boolean } | { tag: "AcrObserver__ObsIdReply", ref: bigint, id: bigint } | { tag: "AcrObserver__ObsProcessesReply", ref: bigint, procs: readonly AcrObserver__ObsProcess[] } | { tag: "AcrObserver__ObsProcInfoReply", ref: bigint, proc: (AcrObserver__ObsProcess | null) } | { tag: "AcrObserver__ObsSummaryReply", ref: bigint, summary: AcrObserver__ObsSummary } | { tag: "AcrObserver__ObsInternalsReply", ref: bigint, internals: AcrObserver__ObsInternals } | { tag: "AcrObserver__ObsTreeReply", ref: bigint, nodes: readonly AcrObserver__ObsSupNode[] } | { tag: "AcrObserver__ObsEventsReply", ref: bigint, events: readonly AcrObserver__ObsEvent[] } | { tag: "AcrObserver__ObsJsonReply", ref: bigint, json: string } | { tag: "AcrObserver__ObsKillReply", ref: bigint, status: bigint, json: string } | { tag: "AcrObserver__ObsEngineReply", ref: bigint, engine: Pid<AcrObserver__ObsCmd> }} AcrObserver__ObsReply */
/** @param {bigint} ref @param {boolean} ok @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsAck(ref, ok) { return { tag: "AcrObserver__ObsAck", ref, ok }; }
/** @param {bigint} ref @param {bigint} id @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsIdReply(ref, id) { return { tag: "AcrObserver__ObsIdReply", ref, id }; }
/** @param {bigint} ref @param {readonly AcrObserver__ObsProcess[]} procs @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsProcessesReply(ref, procs) { return { tag: "AcrObserver__ObsProcessesReply", ref, procs }; }
/** @param {bigint} ref @param {(AcrObserver__ObsProcess | null)} proc @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsProcInfoReply(ref, proc) { return { tag: "AcrObserver__ObsProcInfoReply", ref, proc }; }
/** @param {bigint} ref @param {AcrObserver__ObsSummary} summary @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsSummaryReply(ref, summary) { return { tag: "AcrObserver__ObsSummaryReply", ref, summary }; }
/** @param {bigint} ref @param {AcrObserver__ObsInternals} internals @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsInternalsReply(ref, internals) { return { tag: "AcrObserver__ObsInternalsReply", ref, internals }; }
/** @param {bigint} ref @param {readonly AcrObserver__ObsSupNode[]} nodes @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsTreeReply(ref, nodes) { return { tag: "AcrObserver__ObsTreeReply", ref, nodes }; }
/** @param {bigint} ref @param {readonly AcrObserver__ObsEvent[]} events @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsEventsReply(ref, events) { return { tag: "AcrObserver__ObsEventsReply", ref, events }; }
/** @param {bigint} ref @param {string} json @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsJsonReply(ref, json) { return { tag: "AcrObserver__ObsJsonReply", ref, json }; }
/** @param {bigint} ref @param {bigint} status @param {string} json @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsKillReply(ref, status, json) { return { tag: "AcrObserver__ObsKillReply", ref, status, json }; }
/** @param {bigint} ref @param {Pid<AcrObserver__ObsCmd>} engine @returns {AcrObserver__ObsReply} */
function AcrObserver__ObsEngineReply(ref, engine) { return { tag: "AcrObserver__ObsEngineReply", ref, engine }; }

/** Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings. */
/** @param {string} s @returns {string} */
function acr_observer__obsJsonEscape(s) {
  return jsonEscapeStr(s);
}

/** Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection. */
/** @param {string} s @returns {string} */
function acr_observer__obsHtmlEscape(s) {
  return htmlEscapeStr(s);
}

/** Join a list of strings with separator sep using O(n) tail recursion. */
// local
/** @param {readonly string[]} xs @param {string} sep @param {boolean} first @param {readonly string[]} acc @returns {string} */
function acr_observer__joinStrLoop(xs, sep, first, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const nextAcc = (al_truthy(first) ? cons(head(xs), acc) : cons(head(xs), cons(sep, acc)));
    return acr_observer__joinStrLoop(tail(xs), sep, null, nextAcc);
  }
}

/** Join string list xs with separator sep. */
// local
/** @param {readonly string[]} xs @param {string} sep @returns {string} */
function acr_observer__joinStr(xs, sep) {
  return acr_observer__joinStrLoop(xs, sep, true, null);
}

/** Format a symbol or fallback exit reason as a lowercase string. */
// local
/** @param {string} r @returns {string} */
function acr_observer__reasonToStr(r) {
  if (al_eq(r, sym("normal"))) {
    return "normal";
  } else if (al_eq(r, sym("error"))) {
    return "error";
  } else if (al_eq(r, sym("noproc"))) {
    return "noproc";
  } else if (al_eq(r, sym("kill"))) {
    return "kill";
  } else if (al_eq(r, sym("killed"))) {
    return "killed";
  } else if (al_eq(r, sym("shutdown"))) {
    return "shutdown";
  } else {
    return al_str(r);
  }
}

/** Return non-negative elapsed milliseconds since start-ns using monotonic clock. */
// local
/** @param {bigint} startNs @caps !io @returns {bigint} */
function acr_observer__elapsedMs(startNs) {
  const d = al_div((sysTimeNs() - startNs), 1000000n);
  if ((d < 0n)) {
    return 0n;
  } else {
    return d;
  }
}

/** Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy). */
// local
/** @caps !fs-ro @returns {string} */
function acr_observer__generateKillToken() {
  const raw = ws.acrWsRandBytes(16n);
  return bytesToHex(raw);
}

/** Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format. */
// local
/** @param {AcrObserver__ObsPidKey} s @returns {[bigint, bigint]} */
function acr_observer__parsePidParts(s) {
  const n = al_len(s);
  if (((n < 10n) ||
    (!(al_equal(al_sub(s, 0n, 6n), "#<pid:"))) ||
    (!(al_at(s, al_wrap((n - 1n))) === 62n)))) {
    return cons(-1n, -1n);
  } else {
    const dot = stringFind(s, ".", 6n);
    if (((dot <= 6n) || (dot >= al_wrap((n - 1n))))) {
      return cons(-1n, -1n);
    } else {
      const nodeId = parseNonnegI64(al_sub(s, 6n, dot));
      const localId = parseNonnegI64(al_sub(s, al_wrap((dot + 1n)), al_wrap((n - 1n))));
      if (((nodeId < 0n) || (localId < 0n))) {
        return cons(-1n, -1n);
      } else {
        return cons(nodeId, localId);
      }
    }
  }
}

/** Create an empty bounded EventRing with capacity clamped to at least 1. */
// local
/** @param {bigint} cap @returns {AcrObserver__EventRing} */
function acr_observer__makeEmptyRing(cap) {
  return acr_observer__makeEventring(((cap < 1n) ? 1n : cap), 1n, new Map());
}

/** Push a new event into ring, overwriting the oldest slot once capacity is reached. */
// local
/** @param {AcrObserver__EventRing} ring @param {bigint} tsMs @param {string} kind @param {bigint} pidId @param {string} name @param {string} detail @param {bigint} latencyUs @returns {[AcrObserver__EventRing, AcrObserver__ObsEvent]} */
function acr_observer__ringPush(ring, tsMs, kind, pidId, name, detail, latencyUs) {
  const cap = acr_observer__eventringCap(ring);
  const seq = acr_observer__eventringNextSeq(ring);
  const slot = al_mod(al_wrap((seq - 1n)), cap);
  const ev = acr_observer__makeObsevent(seq, tsMs, kind, pidId, name, detail, latencyUs);
  const newSlots = mapPut(acr_observer__eventringSlots(ring), slot, ev);
  return cons(acr_observer__makeEventring(cap, al_wrap((seq + 1n)), newSlots), ev);
}

/** Collect retained ring events from seq cur up to end-seq in chronological order. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsEvent>} slots @param {bigint} cap @param {bigint} cur @param {bigint} endSeq @param {readonly AcrObserver__ObsEvent[]} acc @returns {readonly AcrObserver__ObsEvent[]} */
function acr_observer__ringCollectLoop(slots, cap, cur, endSeq, acc) {
  if ((cur > endSeq)) {
    return reverse(acc);
  } else {
    const slot = al_mod(al_wrap((cur - 1n)), cap);
    if (slots.has(slot)) {
      return acr_observer__ringCollectLoop(slots, cap, al_wrap((cur + 1n)), endSeq, cons((slots.get(slot) ?? null), acc));
    } else {
      return acr_observer__ringCollectLoop(slots, cap, al_wrap((cur + 1n)), endSeq, acc);
    }
  }
}

/** Return all retained events in chronological order (oldest retained to newest). */
// local
/** @param {AcrObserver__EventRing} ring @returns {readonly AcrObserver__ObsEvent[]} */
function acr_observer__ringToList(ring) {
  const cap = acr_observer__eventringCap(ring);
  const total = al_wrap((acr_observer__eventringNextSeq(ring) - 1n));
  const cnt = ((total < cap) ? total : cap);
  const startSeq = al_wrap((al_wrap((total - cnt)) + 1n));
  if ((cnt <= 0n)) {
    return null;
  } else {
    return acr_observer__ringCollectLoop(acr_observer__eventringSlots(ring), cap, startSeq, total, null);
  }
}

/** Return the current number of events stored in ring (<= cap). */
// local
/** @param {AcrObserver__EventRing} ring @returns {bigint} */
function acr_observer__ringCount(ring) {
  const total = al_wrap((acr_observer__eventringNextSeq(ring) - 1n));
  const cap = acr_observer__eventringCap(ring);
  if ((total < cap)) {
    return total;
  } else {
    return cap;
  }
}

/** Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {readonly bigint[]} xs @param {readonly bigint[]} acc @param {bigint} cnt @returns {[readonly bigint[], bigint]} */
function acr_observer__filterLiveDeadIds(procs, xs, acc, cnt) {
  if ((xs === null)) {
    return cons(reverse(acc), cnt);
  } else {
    const id = head(xs);
    if ((procs.has(id) &&
      (!(al_eq(acr_observer__obsprocessStatus((procs.get(id) ?? null)), sym("alive")))))) {
      return acr_observer__filterLiveDeadIds(procs, tail(xs), cons(id, acc), al_wrap((cnt + 1n)));
    } else {
      return acr_observer__filterLiveDeadIds(procs, tail(xs), acc, cnt);
    }
  }
}

/** Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {ReadonlyMap<AcrObserver__ObsPidKey, bigint>} p2id @param {readonly bigint[]} head_2 @param {readonly bigint[]} tail_2 @param {bigint} cnt @param {bigint} qLen @param {bigint} maxDead @returns {AcrObserver__DeadQueue} */
function acr_observer__compactDeadQueue(procs, p2id, head_2, tail_2, cnt, qLen, maxDead) {
  if ((cnt <= 0n)) {
    return acr_observer__makeDeadqueue(procs, p2id, null, null, 0n, 0n);
  } else if ((qLen <= al_wrap((2n * maxDead)))) {
    return acr_observer__makeDeadqueue(procs, p2id, head_2, tail_2, cnt, qLen);
  } else {
    const ordered = append(head_2, reverse(tail_2));
    const kept = acr_observer__filterLiveDeadIds(procs, ordered, null, 0n);
    return acr_observer__makeDeadqueue(procs, p2id, head(kept), null, tail(kept), tail(kept));
  }
}

/** Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {ReadonlyMap<AcrObserver__ObsPidKey, bigint>} p2id @param {readonly bigint[]} head_2 @param {readonly bigint[]} tail_2 @param {bigint} cnt @param {bigint} qLen @param {bigint} maxDead @returns {AcrObserver__DeadQueue} */
function acr_observer__evictDeadLoop(procs, p2id, head_2, tail_2, cnt, qLen, maxDead) {
  if ((cnt <= maxDead)) {
    return acr_observer__compactDeadQueue(procs, p2id, head_2, tail_2, cnt, qLen, maxDead);
  } else if ((!(head_2 === null))) {
    const id = head(head_2);
    const rest = tail(head_2);
    const q1 = ((qLen > 0n) ? al_wrap((qLen - 1n)) : 0n);
    if ((procs.has(id) &&
      (!(al_eq(acr_observer__obsprocessStatus((procs.get(id) ?? null)), sym("alive")))))) {
      const p = (procs.get(id) ?? null);
      const pid = acr_observer__obsprocessPid(p);
      const procs1 = mapDel(procs, id);
      const p2id1 = ((p2id.has(pid) && ((p2id.get(pid) ?? null) === id)) ? mapDel(p2id, pid) : p2id);
      return acr_observer__evictDeadLoop(procs1, p2id1, rest, tail_2, al_wrap((cnt - 1n)), q1, maxDead);
    } else {
      return acr_observer__evictDeadLoop(procs, p2id, rest, tail_2, cnt, q1, maxDead);
    }
  } else if ((!(tail_2 === null))) {
    return acr_observer__evictDeadLoop(procs, p2id, reverse(tail_2), null, cnt, qLen, maxDead);
  } else {
    return acr_observer__makeDeadqueue(procs, p2id, null, null, 0n, 0n);
  }
}

/** Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsSupNode>} sups @param {readonly bigint[]} xs @param {readonly bigint[]} acc @param {bigint} cnt @returns {[readonly bigint[], bigint]} */
function acr_observer__filterLiveDeadSupIds(sups, xs, acc, cnt) {
  if ((xs === null)) {
    return cons(reverse(acc), cnt);
  } else {
    const sid = head(xs);
    if ((sups.has(sid) && al_equal(acr_observer__obssupnodeHealth((sups.get(sid) ?? null)), "dead"))) {
      return acr_observer__filterLiveDeadSupIds(sups, tail(xs), cons(sid, acc), al_wrap((cnt + 1n)));
    } else {
      return acr_observer__filterLiveDeadSupIds(sups, tail(xs), acc, cnt);
    }
  }
}

/** Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsSupNode>} sups @param {ReadonlyMap<AcrObserver__ObsPidKey, bigint>} sp2id @param {readonly bigint[]} head_2 @param {readonly bigint[]} tail_2 @param {bigint} cnt @param {bigint} qLen @param {bigint} maxDead @returns {AcrObserver__SupDeadQueue} */
function acr_observer__compactDeadSupQueue(sups, sp2id, head_2, tail_2, cnt, qLen, maxDead) {
  if ((cnt <= 0n)) {
    return acr_observer__makeSupdeadqueue(sups, sp2id, null, null, 0n, 0n);
  } else if ((qLen <= al_wrap((2n * maxDead)))) {
    return acr_observer__makeSupdeadqueue(sups, sp2id, head_2, tail_2, cnt, qLen);
  } else {
    const ordered = append(head_2, reverse(tail_2));
    const kept = acr_observer__filterLiveDeadSupIds(sups, ordered, null, 0n);
    return acr_observer__makeSupdeadqueue(sups, sp2id, head(kept), null, tail(kept), tail(kept));
  }
}

/** Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsSupNode>} sups @param {ReadonlyMap<AcrObserver__ObsPidKey, bigint>} sp2id @param {readonly bigint[]} head_2 @param {readonly bigint[]} tail_2 @param {bigint} cnt @param {bigint} qLen @param {bigint} maxDead @returns {AcrObserver__SupDeadQueue} */
function acr_observer__evictDeadSupsLoop(sups, sp2id, head_2, tail_2, cnt, qLen, maxDead) {
  if ((cnt <= maxDead)) {
    return acr_observer__compactDeadSupQueue(sups, sp2id, head_2, tail_2, cnt, qLen, maxDead);
  } else if ((!(head_2 === null))) {
    const sid = head(head_2);
    const rest = tail(head_2);
    const q1 = ((qLen > 0n) ? al_wrap((qLen - 1n)) : 0n);
    if ((sups.has(sid) && al_equal(acr_observer__obssupnodeHealth((sups.get(sid) ?? null)), "dead"))) {
      const sn = (sups.get(sid) ?? null);
      const spid = acr_observer__obssupnodePid(sn);
      const sups1 = mapDel(sups, sid);
      const sp2id1 = ((sp2id.has(spid) && ((sp2id.get(spid) ?? null) === sid)) ? mapDel(sp2id, spid) : sp2id);
      return acr_observer__evictDeadSupsLoop(sups1, sp2id1, rest, tail_2, al_wrap((cnt - 1n)), q1, maxDead);
    } else {
      return acr_observer__evictDeadSupsLoop(sups, sp2id, rest, tail_2, cnt, q1, maxDead);
    }
  } else if ((!(tail_2 === null))) {
    return acr_observer__evictDeadSupsLoop(sups, sp2id, reverse(tail_2), null, cnt, qLen, maxDead);
  } else {
    return acr_observer__makeSupdeadqueue(sups, sp2id, null, null, 0n, 0n);
  }
}

/** Split a list of i64 keys into two halves for tail-recursive merge sort. */
// local
/** @param {readonly bigint[]} xs @param {readonly bigint[]} a @param {readonly bigint[]} b @returns {[readonly bigint[], readonly bigint[]]} */
function acr_observer__splitI64List(xs, a, b) {
  if ((xs === null)) {
    return cons(a, b);
  } else {
    return acr_observer__splitI64List(tail(xs), b, cons(head(xs), a));
  }
}

/** Merge two ascending lists of i64 into ascending order using tail recursion. */
// local
/** @param {readonly bigint[]} a @param {readonly bigint[]} b @param {readonly bigint[]} acc @returns {readonly bigint[]} */
function acr_observer__mergeI64Lists(a, b, acc) {
  if ((a === null)) {
    return append(reverse(acc), b);
  } else if ((b === null)) {
    return append(reverse(acc), a);
  } else if ((head(a) <= head(b))) {
    return acr_observer__mergeI64Lists(tail(a), b, cons(head(a), acc));
  } else {
    return acr_observer__mergeI64Lists(a, tail(b), cons(head(b), acc));
  }
}

/** Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn. */
// local
/** @param {readonly bigint[]} xs @returns {readonly bigint[]} */
function acr_observer__sortI64List(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    const halves = acr_observer__splitI64List(xs, null, null);
    return acr_observer__mergeI64Lists(acr_observer__sortI64List(head(halves)), acr_observer__sortI64List(tail(halves)), null);
  }
}

/** Collect processes for sorted ascending IDs from procs map. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {readonly bigint[]} ids @param {readonly AcrObserver__ObsProcess[]} acc @returns {readonly AcrObserver__ObsProcess[]} */
function acr_observer__collectProcsByIds(procs, ids, acc) {
  if ((ids === null)) {
    return reverse(acc);
  } else if (procs.has(head(ids))) {
    return acr_observer__collectProcsByIds(procs, tail(ids), cons((procs.get(head(ids)) ?? null), acc));
  } else {
    return acr_observer__collectProcsByIds(procs, tail(ids), acc);
  }
}

/** Return all tracked processes ordered by registration ID. */
// local
/** @param {AcrObserver__ObsState} st @returns {readonly AcrObserver__ObsProcess[]} */
function acr_observer__stateProcesses(st) {
  const procs = acr_observer__obsstateProcs(st);
  return acr_observer__collectProcsByIds(procs, acr_observer__sortI64List(mapKeys(procs)), null);
}

/** Collect supervisor nodes for sorted ascending IDs from sups map. */
// local
/** @param {ReadonlyMap<bigint, AcrObserver__ObsSupNode>} sups @param {readonly bigint[]} ids @param {readonly AcrObserver__ObsSupNode[]} acc @returns {readonly AcrObserver__ObsSupNode[]} */
function acr_observer__collectSupsByIds(sups, ids, acc) {
  if ((ids === null)) {
    return reverse(acc);
  } else if (sups.has(head(ids))) {
    return acr_observer__collectSupsByIds(sups, tail(ids), cons((sups.get(head(ids)) ?? null), acc));
  } else {
    return acr_observer__collectSupsByIds(sups, tail(ids), acc);
  }
}

/** Return all tracked supervisor nodes ordered by registration ID. */
// local
/** @param {AcrObserver__ObsState} st @returns {readonly AcrObserver__ObsSupNode[]} */
function acr_observer__stateSupervisors(st) {
  const sups = acr_observer__obsstateSups(st);
  return acr_observer__collectSupsByIds(sups, acr_observer__sortI64List(mapKeys(sups)), null);
}

/** Count live and dead processes in procs list as (live . dead). */
// local
/** @param {readonly AcrObserver__ObsProcess[]} ps @param {bigint} live @param {bigint} dead @returns {[bigint, bigint]} */
function acr_observer__countStatusLoop(ps, live, dead) {
  if ((ps === null)) {
    return cons(live, dead);
  } else if (al_eq(acr_observer__obsprocessStatus(head(ps)), sym("alive"))) {
    return acr_observer__countStatusLoop(tail(ps), al_wrap((live + 1n)), dead);
  } else {
    return acr_observer__countStatusLoop(tail(ps), live, al_wrap((dead + 1n)));
  }
}

/** Compute an ObsSummary snapshot from current engine state and monotonic elapsed time. */
// local
/** @param {AcrObserver__ObsState} st @param {bigint} nowMs @returns {AcrObserver__ObsSummary} */
function acr_observer__computeSummary(st, nowMs) {
  const ps = acr_observer__stateProcesses(st);
  const ld = acr_observer__countStatusLoop(ps, 0n, 0n);
  const live = head(ld);
  const dead = tail(ld);
  const ring = acr_observer__obsstateRing(st);
  const totalEv = al_wrap((acr_observer__eventringNextSeq(ring) - 1n));
  const evCnt = acr_observer__ringCount(ring);
  const evCap = acr_observer__eventringCap(ring);
  const totalMsgs = acr_observer__obsstateTotalMessages(st);
  const tput = ((nowMs > 0n) ? al_div((totalMsgs * 1000n), nowMs) : 0n);
  const supCnt = al_len(acr_observer__obsstateSups(st));
  const wsCnt = al_len(acr_observer__obsstateWsSubs(st));
  return acr_observer__makeObssummary(
    live,
    dead,
    acr_observer__obsstateCrashes(st),
    al_wrap((live + dead)),
    totalMsgs,
    totalEv,
    evCnt,
    evCap,
    nowMs,
    tput,
    supCnt,
    wsCnt
  );
}

/** Serialize a list of strings as a JSON string array. */
// local
/** @param {readonly string[]} xs @param {readonly string[]} acc @returns {string} */
function acr_observer__jsonStrListLoop(xs, acc) {
  if ((xs === null)) {
    return ("[" + acr_observer__joinStr(reverse(acc), ",") + "]");
  } else {
    return acr_observer__jsonStrListLoop(tail(xs), cons(jsonStr(head(xs)), acc));
  }
}

/** Build static JSON field prefixes; values must already be JSON-encoded expressions. */
// macro
function acr_observer__obsJsonObject(...fields) {
  const parts = ((loop, remaining, prefix, acc) => {
    if ((remaining === null)) {
      return reverse(cons("}", acc));
    } else {
      const field = head(remaining);
      return loop(loop, tail(remaining), ",", cons(head(tail(field)), cons((prefix + "\"" + head(field) + "\":"), acc)));
    }
  });
  if ((fields === null)) {
    return "{}";
  } else {
    return [sym("bytes-concat"), [sym("list"), ...(parts(parts, fields, "{", null))]];
  }
}

/** Serialize an ObsSummary record into a JSON object string. */
// local
/** @param {AcrObserver__ObsSummary} s @param {string} nodeName @param {boolean} allowKill @returns {string} */
function acr_observer__summaryToJson(s, nodeName, allowKill) {
  return acr_observer__obsJsonObject("node"(jsonStr(nodeName)), "live"(al_str(acr_observer__obssummaryLive(s))), "dead"(al_str(acr_observer__obssummaryDead(s))), "crashes"(al_str(acr_observer__obssummaryCrashes(s))), "total_registered"(al_str(acr_observer__obssummaryTotalRegistered(s))), "total_messages"(al_str(acr_observer__obssummaryTotalMessages(s))), "total_events"(al_str(acr_observer__obssummaryTotalEvents(s))), "event_count"(al_str(acr_observer__obssummaryEventCount(s))), "event_cap"(al_str(acr_observer__obssummaryEventCap(s))), "uptime_ms"(al_str(acr_observer__obssummaryUptimeMs(s))), "throughput_per_sec"(al_str(acr_observer__obssummaryThroughputPerSec(s))), "supervisors"(al_str(acr_observer__obssummarySupervisors(s))), "ws_clients"(al_str(acr_observer__obssummaryWsClients(s))), "allow_kill"((al_truthy(allowKill) ? "true" : "false")));
}

/** Serialize one ObsProcess record into a JSON object string with live uptime calculation. */
// local
/** @param {AcrObserver__ObsProcess} p @param {bigint} nowMs @returns {string} */
function acr_observer__processToJson(p, nowMs) {
  const aliveP = al_eq(acr_observer__obsprocessStatus(p), sym("alive"));
  const endMs = (al_truthy(aliveP) ? nowMs : acr_observer__obsprocessExitedMs(p));
  const up0 = al_wrap((endMs - acr_observer__obsprocessRegisteredMs(p)));
  const upMs = ((up0 < 0n) ? 0n : up0);
  return acr_observer__obsJsonObject("id"(al_str(acr_observer__obsprocessId(p))), "pid"(jsonStr(("pid#" + al_str(acr_observer__obsprocessId(p))))), "name"(jsonStr(acr_observer__obsprocessName(p))), "status"(jsonStr((al_truthy(aliveP) ? "alive" : "dead"))), "role"(jsonStr(acr_observer__obsprocessRole(p))), "tags"(acr_observer__jsonStrListLoop(acr_observer__obsprocessTags(p), null)), "msg_count"(al_str(acr_observer__obsprocessMsgCount(p))), "latency_us"(al_str(acr_observer__obsprocessLatencyUs(p))), "uptime_ms"(al_str(upMs)), "registered_ms"(al_str(acr_observer__obsprocessRegisteredMs(p))), "exited_ms"(al_str(acr_observer__obsprocessExitedMs(p))), "exit_reason"(jsonStr(acr_observer__obsprocessExitReason(p))));
}

/** Serialize a list of ObsProcess records into a JSON array string. */
// local
/** @param {readonly AcrObserver__ObsProcess[]} ps @param {bigint} nowMs @param {readonly string[]} acc @returns {string} */
function acr_observer__processesToJsonLoop(ps, nowMs, acc) {
  if ((ps === null)) {
    return ("[" + acr_observer__joinStr(reverse(acc), ",") + "]");
  } else {
    return acr_observer__processesToJsonLoop(tail(ps), nowMs, cons(acr_observer__processToJson(head(ps), nowMs), acc));
  }
}

/** Serialize one ObsEvent record into a JSON object string. */
// local
/** @param {AcrObserver__ObsEvent} ev @returns {string} */
function acr_observer__eventToJson(ev) {
  return acr_observer__obsJsonObject("seq"(al_str(acr_observer__obseventSeq(ev))), "ts_ms"(al_str(acr_observer__obseventTsMs(ev))), "kind"(jsonStr(acr_observer__obseventKind(ev))), "pid_id"(al_str(acr_observer__obseventPidId(ev))), "name"(jsonStr(acr_observer__obseventName(ev))), "detail"(jsonStr(acr_observer__obseventDetail(ev))), "latency_us"(al_str(acr_observer__obseventLatencyUs(ev))));
}

/** Serialize a list of ObsEvent records into a JSON array string. */
// local
/** @param {readonly AcrObserver__ObsEvent[]} evs @param {readonly string[]} acc @returns {string} */
function acr_observer__eventsToJsonLoop(evs, acc) {
  if ((evs === null)) {
    return ("[" + acr_observer__joinStr(reverse(acc), ",") + "]");
  } else {
    return acr_observer__eventsToJsonLoop(tail(evs), cons(acr_observer__eventToJson(head(evs)), acc));
  }
}

/** Serialize child process references for a supervisor node as JSON objects. */
// local
/** @param {readonly bigint[]} childIds @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {readonly string[]} acc @returns {string} */
function acr_observer__supChildProcsJson(childIds, procs, acc) {
  if ((childIds === null)) {
    return ("[" + acr_observer__joinStr(reverse(acc), ",") + "]");
  } else {
    const cid = head(childIds);
    const item = (
      procs.has(cid)
        ? (() => {
          const p = (procs.get(cid) ?? null);
          return bytesConcat(
            [
              "{\"id\":",
              al_str(cid),
              ",\"name\":",
              jsonStr(acr_observer__obsprocessName(p)),
              ",\"status\":",
              jsonStr((al_eq(acr_observer__obsprocessStatus(p), sym("alive")) ? "alive" : "dead")),
              ",\"role\":",
              jsonStr(acr_observer__obsprocessRole(p)),
              "}"
            ]
          );
        })()
        : bytesConcat(
          [
            "{\"id\":",
            al_str(cid),
            ",\"name\":",
            jsonStr(("actor#" + al_str(cid))),
            ",\"status\":\"unknown\",\"role\":\"actor\"}"
          ]
        )
    );
    return acr_observer__supChildProcsJson(tail(childIds), procs, cons(item, acc));
  }
}

/** Filter supervisor nodes whose parent-id equals target-parent. */
// local
/** @param {readonly AcrObserver__ObsSupNode[]} nodes @param {bigint} targetParent @param {readonly AcrObserver__ObsSupNode[]} acc @returns {readonly AcrObserver__ObsSupNode[]} */
function acr_observer__filterChildSups(nodes, targetParent, acc) {
  if ((nodes === null)) {
    return reverse(acc);
  } else {
    const n = head(nodes);
    if ((acr_observer__obssupnodeParentId(n) === targetParent)) {
      return acr_observer__filterChildSups(tail(nodes), targetParent, cons(n, acc));
    } else {
      return acr_observer__filterChildSups(tail(nodes), targetParent, acc);
    }
  }
}

/** Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety). */
// local
/** @param {AcrObserver__ObsSupNode} node @param {readonly AcrObserver__ObsSupNode[]} allSups @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {bigint} depth @returns {string} */
function acr_observer__supNodeToJson(node, allSups, procs, depth) {
  const subSups = (
    (depth <= 0n)
      ? null
      : acr_observer__filterChildSups(allSups, acr_observer__obssupnodeId(node), null)
  );
  const subJson = acr_observer__supListToJson(subSups, allSups, procs, al_wrap((depth - 1n)), null);
  return bytesConcat(
    [
      "{\"id\":",
      al_str(acr_observer__obssupnodeId(node)),
      ",\"pid\":",
      jsonStr(("sup#" + al_str(acr_observer__obssupnodeId(node)))),
      ",\"name\":",
      jsonStr(acr_observer__obssupnodeName(node)),
      ",\"strategy\":",
      jsonStr(acr_observer__obssupnodeStrategy(node)),
      ",\"parent_id\":",
      al_str(acr_observer__obssupnodeParentId(node)),
      ",\"restarts\":",
      al_str(acr_observer__obssupnodeRestarts(node)),
      ",\"health\":",
      jsonStr(acr_observer__obssupnodeHealth(node)),
      ",\"children\":",
      acr_observer__supChildProcsJson(acr_observer__obssupnodeChildren(node), procs, null),
      ",\"sub_supervisors\":",
      subJson,
      "}"
    ]
  );
}

/** Serialize a list of supervisor nodes into a JSON array string. */
// local
/** @param {readonly AcrObserver__ObsSupNode[]} nodes @param {readonly AcrObserver__ObsSupNode[]} allSups @param {ReadonlyMap<bigint, AcrObserver__ObsProcess>} procs @param {bigint} depth @param {readonly string[]} acc @returns {string} */
function acr_observer__supListToJson(nodes, allSups, procs, depth, acc) {
  if ((nodes === null)) {
    return ("[" + acr_observer__joinStr(reverse(acc), ",") + "]");
  } else {
    return acr_observer__supListToJson(tail(nodes), allSups, procs, depth, cons(acr_observer__supNodeToJson(head(nodes), allSups, procs, depth), acc));
  }
}

/** Serialize the full supervisor topology starting from root supervisors (parent-id == 0). */
// local
/** @param {AcrObserver__ObsState} st @returns {string} */
function acr_observer__treeToJson(st) {
  const allSups = acr_observer__stateSupervisors(st);
  const roots = acr_observer__filterChildSups(allSups, 0n, null);
  return acr_observer__supListToJson(roots, allSups, acr_observer__obsstateProcs(st), 16n, null);
}

/** Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh. */
// local
/** @param {AcrObserver__ObsState} st @param {bigint} nowMs @returns {string} */
function acr_observer__snapshotToJson(st, nowMs) {
  const opts = acr_observer__obsstateOpts(st);
  const sum_2 = acr_observer__computeSummary(st, nowMs);
  const ps = acr_observer__stateProcesses(st);
  const evs = acr_observer__ringToList(acr_observer__obsstateRing(st));
  return bytesConcat(
    [
      "{\"type\":\"snapshot\",\"summary\":",
      acr_observer__summaryToJson(sum_2, acr_observer__obsoptsNodeName(opts), acr_observer__obsoptsAllowKill(opts)),
      ",\"processes\":",
      acr_observer__processesToJsonLoop(ps, nowMs, null),
      ",\"tree\":",
      acr_observer__treeToJson(st),
      ",\"events\":",
      acr_observer__eventsToJsonLoop(evs, null),
      "}"
    ]
  );
}

/** Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine. */
// local
/** @param {Pid<AcrObserver__WsSubCmd>} sub @param {AcrObserver__WsSubCmd} msg @caps (!actors !try) @returns {boolean} */
function acr_observer__trySendWs(sub, msg) {
  const r = xaTry(
    (() => {
      send(sub, msg);
      return true;
    })
  );
  return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
}

/** Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine. */
// local
/** @param {Pid<AcrObserver__ObsReply>} replyTo @param {AcrObserver__ObsReply} rep @caps (!actors !try) @returns {boolean} */
function acr_observer__trySendReply(replyTo, rep) {
  const r = xaTry(
    (() => {
      send(replyTo, rep);
      return true;
    })
  );
  return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
}

/** Safely send a command to the observer engine actor, returning nil if send raises. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @param {AcrObserver__ObsCmd} cmd @caps (!actors !try) @returns {boolean} */
function acr_observer__trySendEngine(engine, cmd) {
  const r = xaTry(
    (() => {
      send(engine, cmd);
      return true;
    })
  );
  return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
}

/** Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends. */
// local
/** @param {readonly AcrObserver__ObsPidKey[]} keys @param {ReadonlyMap<AcrObserver__ObsPidKey, [Pid<AcrObserver__WsSubCmd>, bigint]>} subs @param {string} payload @caps (!actors !try) @returns {ReadonlyMap<AcrObserver__ObsPidKey, [Pid<AcrObserver__WsSubCmd>, bigint]>} */
function acr_observer__wsBroadcastLoop(keys, subs, payload) {
  if ((keys === null)) {
    return subs;
  } else {
    const k = head(keys);
    if ((!subs.has(k))) {
      return acr_observer__wsBroadcastLoop(tail(keys), subs, payload);
    } else {
      const ent = (subs.get(k) ?? null);
      const sub = head(ent);
      const inflight = tail(ent);
      if ((inflight >= 64n)) {
        return acr_observer__wsBroadcastLoop(tail(keys), subs, payload);
      } else if (al_truthy(acr_observer__trySendWs(sub, AcrObserver__WsPushJson(payload)))) {
        return acr_observer__wsBroadcastLoop(tail(keys), mapPut(subs, k, cons(sub, al_wrap((inflight + 1n)))), payload);
      } else {
        return acr_observer__wsBroadcastLoop(tail(keys), mapDel(subs, k), payload);
      }
    }
  }
}

/** Broadcast a newly recorded event to all WS clients, returning the updated subscriber map. */
// local
/** @param {AcrObserver__ObsState} st @param {AcrObserver__ObsEvent} ev @caps (!actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__broadcastEvent(st, ev) {
  const subs = acr_observer__obsstateWsSubs(st);
  if ((al_len(subs) === 0n)) {
    return st;
  } else {
    const subs1 = acr_observer__wsBroadcastLoop(mapKeys(subs), subs, ("{\"type\":\"event\",\"event\":" + acr_observer__eventToJson(ev) + "}"));
    return acr_observer__obsstateWithWsSubs(st, subs1);
  }
}

/** Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown. */
// local
/** @param {readonly AcrObserver__ObsPidKey[]} keys @param {ReadonlyMap<AcrObserver__ObsPidKey, [Pid<AcrObserver__WsSubCmd>, bigint]>} subs @caps (!actors !try) @returns {boolean} */
function acr_observer__wsStopAllLoop(keys, subs) {
  if ((keys === null)) {
    return true;
  } else {
    if (subs.has(head(keys))) {
      acr_observer__trySendWs(head((subs.get(head(keys)) ?? null)), AcrObserver__WsSubStop());
    }
    return acr_observer__wsStopAllLoop(tail(keys), subs);
  }
}

/** Safely send a control message to a per-target watch/kill proxy actor without crashing the engine. */
// local
/** @param {Pid<AcrObserver__ObsProxyCmd>} px @param {AcrObserver__ObsProxyCmd} cmd @caps (!actors !try) @returns {boolean} */
function acr_observer__trySendProxy(px, cmd) {
  const r = xaTry(
    (() => {
      send(px, cmd);
      return true;
    })
  );
  return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
}

/** Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request. */
// local
/** @template M @param {Pid<M>} target @param {Pid<AcrObserver__ObsCmd>} engine @param {AcrObserver__ObsPidKey} key @param {bigint} mref @caps !actors @returns {string} */
function acr_observer__obsProxyArmed(target, engine, key, mref) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsProxyKill")) {
    sup.exitActor(target, sym("kill"));
    return acr_observer__obsProxyArmed(target, engine, key, mref);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsProxyStop")) {
    if ((mref > 0n)) {
      acr_observer____acr_rt_demonitor(mref);
    }
    return sym("stopped");
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if ((al_equal(p, target) && symbolp(reason))) {
      send(engine, AcrObserver__ObsTargetDown(key, reason));
      return sym("target-down");
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("exit")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if ((al_equal(p, target) && symbolp(reason))) {
      send(engine, AcrObserver__ObsTargetDown(key, reason));
      return sym("target-down");
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym(":down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
    const _ref = head(tail(__xar_msg));
    const p = head(tail(tail(__xar_msg)));
    const reason = head(tail(tail(tail(__xar_msg))));
    if ((al_equal(p, target) && symbolp(reason))) {
      send(engine, AcrObserver__ObsTargetDown(key, reason));
      return sym("target-down");
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (al_equal(p, engine)) {
      if ((mref > 0n)) {
        acr_observer____acr_rt_demonitor(mref);
      }
      return sym("engine-down");
    }
  }
  return null;
}

/**
 * Spawn a typed watcher/kill proxy for caller actor target: installs (monitor target) synchronously before
 * returning (preventing 'noproc races on fast exits), then waits selectively for ObsProxyArm/ObsProxyStop so
 * any early 'down notice stays queued in the proxy until the engine commits registration.
 */
// local
/** @template M @param {Pid<M>} target @param {Pid<AcrObserver__ObsCmd>} router @param {AcrObserver__ObsPidKey} key @caps !actors @returns {Pid<AcrObserver__ObsProxyCmd>} */
function acr_observer__spawnTargetProxy(target, router, key) {
  const caller = self();
  const px = spawn(
    (() => {
      const mr = monitor(target);
      monitor(router);
      send(caller, AcrObserver__ObsProxyReady(self()));
      const mref = (numberp(mr) ? al_wrap((mr + 0n)) : 0n);
      const __xar_msg = recv(); // recv-match
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsProxyArm")) {
        const engine = __xar_msg.engine;
        monitor(engine);
        return acr_observer__obsProxyArmed(target, engine, key, mref);
      }
      if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsProxyStop")) {
        if ((mref > 0n)) {
          acr_observer____acr_rt_demonitor(mref);
        }
        return sym("stopped");
      }
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const p = head(tail(__xar_msg));
        if (al_equal(p, router)) {
          if ((mref > 0n)) {
            acr_observer____acr_rt_demonitor(mref);
          }
          return sym("router-down");
        }
      }
      return null;
    }),
    null
  );
  const __xar_msg = recvTimeout(5000n); // recv-match
  if (__xar_msg === null) {
    return px;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsProxyReady")) {
      const p = __xar_m.proxy;
      if (al_equal(p, px)) {
        return px;
      }
    }
    return null;
  }
}

/**
 * Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_demonitor) ref).
 * Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
 */
// local
/** @param {bigint} ref @caps !actors @returns {boolean} */
function acr_observer____acr_rt_demonitor(ref) {
  const _s = self();
  if (al_truthy(pidp(_s))) {
    return al_bool((ref >= 0n));
  } else {
    return null;
  }
}

/** Return t iff target is still referenced by processes, supervisors, or active WS subscribers. */
// local
/** @param {AcrObserver__ObsState} st @param {AcrObserver__ObsPidKey} target @returns {boolean} */
function acr_observer__targetStillTrackedP(st, target) {
  return (
    al_bool(acr_observer__obsstatePidToId(st).has(target)) ||
    (
      al_bool(acr_observer__obsstateSupPidToId(st).has(target)) ||
      al_bool(acr_observer__obsstateWsSubs(st).has(target))
    )
  );
}

/** Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring. */
// local
/** @param {ReadonlyMap<AcrObserver__ObsPidKey, Pid<AcrObserver__ObsProxyCmd>>} mon @param {AcrObserver__ObsPidKey} target @param {Pid<AcrObserver__ObsProxyCmd>} proxy @param {Pid<AcrObserver__ObsCmd>} engine @caps (!actors !try) @returns {ReadonlyMap<AcrObserver__ObsPidKey, Pid<AcrObserver__ObsProxyCmd>>} */
function acr_observer__ensureMonitored(mon, target, proxy, engine) {
  if (mon.has(target)) {
    acr_observer__trySendProxy(proxy, AcrObserver__ObsProxyStop());
    return mon;
  } else {
    acr_observer__trySendProxy(proxy, AcrObserver__ObsProxyArm(engine));
    return mapPut(mon, target, proxy);
  }
}

/** Release the watch proxy for target cleanly (stops the proxy and removes its map entry). */
// local
/** @param {ReadonlyMap<AcrObserver__ObsPidKey, Pid<AcrObserver__ObsProxyCmd>>} mon @param {AcrObserver__ObsPidKey} target @caps (!actors !try) @returns {ReadonlyMap<AcrObserver__ObsPidKey, Pid<AcrObserver__ObsProxyCmd>>} */
function acr_observer__unwatchTarget(mon, target) {
  if ((!mon.has(target))) {
    return mon;
  } else {
    acr_observer__trySendProxy((mon.get(target) ?? null), AcrObserver__ObsProxyStop());
    return mapDel(mon, target);
  }
}

/** Stop all active watch proxies on observer engine shutdown. */
// local
/** @param {readonly AcrObserver__ObsPidKey[]} ks @param {ReadonlyMap<AcrObserver__ObsPidKey, Pid<AcrObserver__ObsProxyCmd>>} mon @caps (!actors !try) @returns {boolean} */
function acr_observer__unwatchAllLoop(ks, mon) {
  if ((ks === null)) {
    return true;
  } else {
    if (mon.has(head(ks))) {
      acr_observer__trySendProxy((mon.get(head(ks)) ?? null), AcrObserver__ObsProxyStop());
    }
    return acr_observer__unwatchAllLoop(tail(ks), mon);
  }
}

/** Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs. */
// local
/** @param {AcrObserver__ObsState} st @param {AcrObserver__ObsPidKey} deadPid @param {string} reason @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleDownNotice(st, deadPid, reason) {
  const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
  const rstr = acr_observer__reasonToStr(reason);
  const isCrash = (al_bool((!(al_eq(reason, sym("normal"))))) && al_bool((!(al_eq(reason, sym("shutdown"))))));
  const mon0 = acr_observer__obsstateMonitored(st);
  const mon1 = acr_observer__unwatchTarget(mon0, deadPid);
  const subs0 = acr_observer__obsstateWsSubs(st);
  const subs1 = (subs0.has(deadPid) ? mapDel(subs0, deadPid) : subs0);
  const st0 = acr_observer__obsstateWithMonitored(acr_observer__obsstateWithWsSubs(st, subs1), mon1);
  const p2id = acr_observer__obsstatePidToId(st0);
  const procs0 = acr_observer__obsstateProcs(st0);
  const st1 = (
    p2id.has(deadPid)
      ? (() => {
        const id = (p2id.get(deadPid) ?? null);
        if (procs0.has(id)) {
          const p = (procs0.get(id) ?? null);
          const wasAlive = al_eq(acr_observer__obsprocessStatus(p), sym("alive"));
          if ((!al_truthy(wasAlive))) {
            return st0;
          } else {
            const p2 = acr_observer__makeObsprocess(
              acr_observer__obsprocessId(p),
              acr_observer__obsprocessPid(p),
              acr_observer__obsprocessName(p),
              sym("dead"),
              acr_observer__obsprocessRole(p),
              acr_observer__obsprocessTags(p),
              acr_observer__obsprocessMsgCount(p),
              acr_observer__obsprocessLatencyUs(p),
              acr_observer__obsprocessRegisteredMs(p),
              nowMs,
              rstr
            );
            const dq = acr_observer__evictDeadLoop(mapPut(procs0, id, p2), p2id, acr_observer__obsstateDeadHead(st0), cons(id, acr_observer__obsstateDeadTail(st0)), al_wrap((acr_observer__obsstateDeadCount(st0) + 1n)), al_wrap((acr_observer__obsstateDeadQLen(st0) + 1n)), acr_observer__obsstateMaxDead(st0));
            const evKind = (al_truthy(isCrash) ? "crash" : "exit");
            const pr = acr_observer__ringPush(acr_observer__obsstateRing(st0), nowMs, evKind, id, acr_observer__obsprocessName(p), rstr, 0n);
            const newCrashes = (
              al_truthy(isCrash)
                ? al_wrap((acr_observer__obsstateCrashes(st0) + 1n))
                : acr_observer__obsstateCrashes(st0)
            );
            const nextSt = acr_observer__makeObsstate(
              acr_observer__obsstateStartNs(st0),
              acr_observer__obsstateOpts(st0),
              acr_observer__obsstateHttpPort(st0),
              acr_observer__obsstateMyNode(st0),
              acr_observer__obsstateNextId(st0),
              acr_observer__obsstateNextSupId(st0),
              acr_observer__deadqueueProcs(dq),
              acr_observer__deadqueueP2id(dq),
              mon1,
              acr_observer__deadqueueHead(dq),
              acr_observer__deadqueueTail(dq),
              acr_observer__deadqueueCount(dq),
              acr_observer__deadqueueQLen(dq),
              acr_observer__obsstateMaxDead(st0),
              acr_observer__obsstateSups(st0),
              acr_observer__obsstateSupPidToId(st0),
              acr_observer__obsstateSupDeadHead(st0),
              acr_observer__obsstateSupDeadTail(st0),
              acr_observer__obsstateSupDeadCount(st0),
              acr_observer__obsstateSupDeadQLen(st0),
              acr_observer__obsstateMaxDeadSups(st0),
              head(pr),
              acr_observer__obsstateTotalMessages(st0),
              newCrashes,
              subs1
            );
            return acr_observer__broadcastEvent(nextSt, tail(pr));
          }
        } else {
          return st0;
        }
      })()
      : st0
  );
  const sp2id = acr_observer__obsstateSupPidToId(st1);
  const sups0 = acr_observer__obsstateSups(st1);
  if (sp2id.has(deadPid)) {
    const sid = (sp2id.get(deadPid) ?? null);
    if (sups0.has(sid)) {
      const sn = (sups0.get(sid) ?? null);
      if (al_equal(acr_observer__obssupnodeHealth(sn), "dead")) {
        return st1;
      } else {
        const sn2 = acr_observer__obssupnodeWithHealth(sn, "dead");
        const sdq = acr_observer__evictDeadSupsLoop(mapPut(sups0, sid, sn2), sp2id, acr_observer__obsstateSupDeadHead(st1), cons(sid, acr_observer__obsstateSupDeadTail(st1)), al_wrap((acr_observer__obsstateSupDeadCount(st1) + 1n)), al_wrap((acr_observer__obsstateSupDeadQLen(st1) + 1n)), acr_observer__obsstateMaxDeadSups(st1));
        const pr = acr_observer__ringPush(acr_observer__obsstateRing(st1), nowMs, (al_truthy(isCrash) ? "crash" : "exit"), sid, acr_observer__obssupnodeName(sn), ("supervisor:" + rstr), 0n);
        const nextSt = acr_observer__makeObsstate(
          acr_observer__obsstateStartNs(st1),
          acr_observer__obsstateOpts(st1),
          acr_observer__obsstateHttpPort(st1),
          acr_observer__obsstateMyNode(st1),
          acr_observer__obsstateNextId(st1),
          acr_observer__obsstateNextSupId(st1),
          acr_observer__obsstateProcs(st1),
          acr_observer__obsstatePidToId(st1),
          acr_observer__obsstateMonitored(st1),
          acr_observer__obsstateDeadHead(st1),
          acr_observer__obsstateDeadTail(st1),
          acr_observer__obsstateDeadCount(st1),
          acr_observer__obsstateDeadQLen(st1),
          acr_observer__obsstateMaxDead(st1),
          acr_observer__supdeadqueueSups(sdq),
          acr_observer__supdeadqueueSp2id(sdq),
          acr_observer__supdeadqueueHead(sdq),
          acr_observer__supdeadqueueTail(sdq),
          acr_observer__supdeadqueueCount(sdq),
          acr_observer__supdeadqueueQLen(sdq),
          acr_observer__obsstateMaxDeadSups(st1),
          head(pr),
          acr_observer__obsstateTotalMessages(st1),
          acr_observer__obsstateCrashes(st1),
          acr_observer__obsstateWsSubs(st1)
        );
        return acr_observer__broadcastEvent(nextSt, tail(pr));
      }
    } else {
      return st1;
    }
  } else {
    return st1;
  }
}

/** Handle ObsReg: assign/update process entry, deduplicate watches, preserve dead status on re-reg. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @param {Pid<AcrObserver__ObsProxyCmd>} proxy @param {string} name @param {string} role @param {readonly string[]} tags @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleReg(st, replyTo, ref, target, proxy, name, role, tags) {
  const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
  const p2id = acr_observer__obsstatePidToId(st);
  const procs0 = acr_observer__obsstateProcs(st);
  const existing = al_bool(p2id.has(target));
  const id = (al_truthy(existing) ? (p2id.get(target) ?? null) : acr_observer__obsstateNextId(st));
  const nextId = (al_truthy(existing) ? acr_observer__obsstateNextId(st) : al_wrap((id + 1n)));
  const oldP = ((al_truthy(existing) && procs0.has(id)) ? (procs0.get(id) ?? null) : null);
  const wasDead = (
    al_bool((!(oldP === null))) &&
    al_bool((!(al_eq(acr_observer__obsprocessStatus(oldP), sym("alive")))))
  );
  const proc = (
    al_truthy(wasDead)
      ? acr_observer__makeObsprocess(
        id,
        target,
        name,
        sym("dead"),
        role,
        tags,
        acr_observer__obsprocessMsgCount(oldP),
        acr_observer__obsprocessLatencyUs(oldP),
        acr_observer__obsprocessRegisteredMs(oldP),
        acr_observer__obsprocessExitedMs(oldP),
        acr_observer__obsprocessExitReason(oldP)
      )
      : acr_observer__makeObsprocess(id, target, name, sym("alive"), role, tags, 0n, 0n, nowMs, 0n, "")
  );
  const mon1 = (
    al_truthy(wasDead)
      ? (() => {
        acr_observer__trySendProxy(proxy, AcrObserver__ObsProxyStop());
        return acr_observer__obsstateMonitored(st);
      })()
      : acr_observer__ensureMonitored(acr_observer__obsstateMonitored(st), target, proxy, self())
  );
  const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, "register", id, name, role, 0n);
  const st1 = acr_observer__makeObsstate(
    acr_observer__obsstateStartNs(st),
    acr_observer__obsstateOpts(st),
    acr_observer__obsstateHttpPort(st),
    acr_observer__obsstateMyNode(st),
    nextId,
    acr_observer__obsstateNextSupId(st),
    mapPut(procs0, id, proc),
    mapPut(p2id, target, id),
    mon1,
    acr_observer__obsstateDeadHead(st),
    acr_observer__obsstateDeadTail(st),
    acr_observer__obsstateDeadCount(st),
    acr_observer__obsstateDeadQLen(st),
    acr_observer__obsstateMaxDead(st),
    acr_observer__obsstateSups(st),
    acr_observer__obsstateSupPidToId(st),
    acr_observer__obsstateSupDeadHead(st),
    acr_observer__obsstateSupDeadTail(st),
    acr_observer__obsstateSupDeadCount(st),
    acr_observer__obsstateSupDeadQLen(st),
    acr_observer__obsstateMaxDeadSups(st),
    head(pr),
    acr_observer__obsstateTotalMessages(st),
    acr_observer__obsstateCrashes(st),
    acr_observer__obsstateWsSubs(st)
  );
  const nextSt = acr_observer__broadcastEvent(st1, tail(pr));
  acr_observer__trySendReply(replyTo, AcrObserver__ObsIdReply(ref, id));
  return nextSt;
}

/** Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleUnreg(st, replyTo, ref, target) {
  const p2id = acr_observer__obsstatePidToId(st);
  if ((!p2id.has(target))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, null));
    return st;
  } else {
    const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
    const id = (p2id.get(target) ?? null);
    const procs0 = acr_observer__obsstateProcs(st);
    const hasP = al_bool(procs0.has(id));
    const oldP = (al_truthy(hasP) ? (procs0.get(id) ?? null) : null);
    const pname = ((oldP === null) ? "" : acr_observer__obsprocessName(oldP));
    const wasDead = (
      al_bool((!(oldP === null))) &&
      al_bool((!(al_eq(acr_observer__obsprocessStatus(oldP), sym("alive")))))
    );
    const dc1 = (
      (al_truthy(wasDead) && (acr_observer__obsstateDeadCount(st) > 0n))
        ? al_wrap((acr_observer__obsstateDeadCount(st) - 1n))
        : acr_observer__obsstateDeadCount(st)
    );
    const procs1 = (al_truthy(hasP) ? mapDel(procs0, id) : procs0);
    const p2id1 = mapDel(p2id, target);
    const dq = acr_observer__compactDeadQueue(procs1, p2id1, acr_observer__obsstateDeadHead(st), acr_observer__obsstateDeadTail(st), dc1, acr_observer__obsstateDeadQLen(st), acr_observer__obsstateMaxDead(st));
    const stillTracked = (
      al_bool(acr_observer__obsstateSupPidToId(st).has(target)) ||
      al_bool(acr_observer__obsstateWsSubs(st).has(target))
    );
    const mon1 = (
      al_truthy(stillTracked)
        ? acr_observer__obsstateMonitored(st)
        : acr_observer__unwatchTarget(acr_observer__obsstateMonitored(st), target)
    );
    const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, "unregister", id, pname, "unregistered", 0n);
    const st1 = acr_observer__makeObsstate(
      acr_observer__obsstateStartNs(st),
      acr_observer__obsstateOpts(st),
      acr_observer__obsstateHttpPort(st),
      acr_observer__obsstateMyNode(st),
      acr_observer__obsstateNextId(st),
      acr_observer__obsstateNextSupId(st),
      acr_observer__deadqueueProcs(dq),
      acr_observer__deadqueueP2id(dq),
      mon1,
      acr_observer__deadqueueHead(dq),
      acr_observer__deadqueueTail(dq),
      acr_observer__deadqueueCount(dq),
      acr_observer__deadqueueQLen(dq),
      acr_observer__obsstateMaxDead(st),
      acr_observer__obsstateSups(st),
      acr_observer__obsstateSupPidToId(st),
      acr_observer__obsstateSupDeadHead(st),
      acr_observer__obsstateSupDeadTail(st),
      acr_observer__obsstateSupDeadCount(st),
      acr_observer__obsstateSupDeadQLen(st),
      acr_observer__obsstateMaxDeadSups(st),
      head(pr),
      acr_observer__obsstateTotalMessages(st),
      acr_observer__obsstateCrashes(st),
      acr_observer__obsstateWsSubs(st)
    );
    const nextSt = acr_observer__broadcastEvent(st1, tail(pr));
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
    return nextSt;
  }
}

/** Handle ObsMetric: update message count and latency sample for target actor and global counter. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} target @param {bigint} msgDelta @param {bigint} latencyUs @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleMetric(st, replyTo, ref, target, msgDelta, latencyUs) {
  const p2id = acr_observer__obsstatePidToId(st);
  if ((!p2id.has(target))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, null));
    return st;
  } else {
    const id = (p2id.get(target) ?? null);
    const procs0 = acr_observer__obsstateProcs(st);
    if ((!procs0.has(id))) {
      acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, null));
      return st;
    } else {
      const p = (procs0.get(id) ?? null);
      const delta = ((msgDelta < 0n) ? 0n : msgDelta);
      const lat = ((latencyUs < 0n) ? 0n : latencyUs);
      const p2 = acr_observer__makeObsprocess(
        acr_observer__obsprocessId(p),
        acr_observer__obsprocessPid(p),
        acr_observer__obsprocessName(p),
        acr_observer__obsprocessStatus(p),
        acr_observer__obsprocessRole(p),
        acr_observer__obsprocessTags(p),
        al_wrap((acr_observer__obsprocessMsgCount(p) + delta)),
        ((lat > 0n) ? lat : acr_observer__obsprocessLatencyUs(p)),
        acr_observer__obsprocessRegisteredMs(p),
        acr_observer__obsprocessExitedMs(p),
        acr_observer__obsprocessExitReason(p)
      );
      const nextSt = acr_observer__obsstateWithTotalMessages(
        acr_observer__obsstateWithProcs(st, mapPut(procs0, id, p2)),
        al_wrap((acr_observer__obsstateTotalMessages(st) + delta))
      );
      acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
      return nextSt;
    }
  }
}

/** Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {string} kind @param {bigint} pidId @param {string} name @param {string} detail @param {bigint} latencyUs @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleRecordEvent(st, replyTo, ref, kind, pidId, name, detail, latencyUs) {
  const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
  const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, kind, pidId, name, detail, latencyUs);
  const nextSt = acr_observer__broadcastEvent(acr_observer__obsstateWithRing(st, head(pr)), tail(pr));
  acr_observer__trySendReply(replyTo, AcrObserver__ObsIdReply(ref, acr_observer__obseventSeq(tail(pr))));
  return nextSt;
}

/** Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} supPid @param {Pid<AcrObserver__ObsProxyCmd>} proxy @param {string} name @param {string} strategy @param {bigint} parentId @param {readonly bigint[]} children @param {bigint} restarts @param {string} health @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleRegSup(st, replyTo, ref, supPid, proxy, name, strategy, parentId, children, restarts, health) {
  const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
  const sp2id = acr_observer__obsstateSupPidToId(st);
  const sups0 = acr_observer__obsstateSups(st);
  const existing = al_bool(sp2id.has(supPid));
  const sid = (al_truthy(existing) ? (sp2id.get(supPid) ?? null) : acr_observer__obsstateNextSupId(st));
  const nextSid = (al_truthy(existing) ? acr_observer__obsstateNextSupId(st) : al_wrap((sid + 1n)));
  const oldSn = ((al_truthy(existing) && sups0.has(sid)) ? (sups0.get(sid) ?? null) : null);
  const wasDead = (al_bool((!(oldSn === null))) && al_equal(acr_observer__obssupnodeHealth(oldSn), "dead"));
  const node = acr_observer__makeObssupnode(
    sid,
    supPid,
    name,
    strategy,
    parentId,
    children,
    restarts,
    (al_truthy(wasDead) ? "dead" : health)
  );
  const mon1 = (
    al_truthy(wasDead)
      ? (() => {
        acr_observer__trySendProxy(proxy, AcrObserver__ObsProxyStop());
        return acr_observer__obsstateMonitored(st);
      })()
      : acr_observer__ensureMonitored(acr_observer__obsstateMonitored(st), supPid, proxy, self())
  );
  const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, "supervisor", sid, name, strategy, 0n);
  const st1 = acr_observer__makeObsstate(
    acr_observer__obsstateStartNs(st),
    acr_observer__obsstateOpts(st),
    acr_observer__obsstateHttpPort(st),
    acr_observer__obsstateMyNode(st),
    acr_observer__obsstateNextId(st),
    nextSid,
    acr_observer__obsstateProcs(st),
    acr_observer__obsstatePidToId(st),
    mon1,
    acr_observer__obsstateDeadHead(st),
    acr_observer__obsstateDeadTail(st),
    acr_observer__obsstateDeadCount(st),
    acr_observer__obsstateDeadQLen(st),
    acr_observer__obsstateMaxDead(st),
    mapPut(sups0, sid, node),
    mapPut(sp2id, supPid, sid),
    acr_observer__obsstateSupDeadHead(st),
    acr_observer__obsstateSupDeadTail(st),
    acr_observer__obsstateSupDeadCount(st),
    acr_observer__obsstateSupDeadQLen(st),
    acr_observer__obsstateMaxDeadSups(st),
    head(pr),
    acr_observer__obsstateTotalMessages(st),
    acr_observer__obsstateCrashes(st),
    acr_observer__obsstateWsSubs(st)
  );
  const nextSt = acr_observer__broadcastEvent(st1, tail(pr));
  acr_observer__trySendReply(replyTo, AcrObserver__ObsIdReply(ref, sid));
  return nextSt;
}

/** Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {AcrObserver__ObsPidKey} supPid @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleUnregSup(st, replyTo, ref, supPid) {
  const sp2id = acr_observer__obsstateSupPidToId(st);
  if ((!sp2id.has(supPid))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, null));
    return st;
  } else {
    const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
    const sid = (sp2id.get(supPid) ?? null);
    const sups0 = acr_observer__obsstateSups(st);
    const hasSn = al_bool(sups0.has(sid));
    const oldSn = (al_truthy(hasSn) ? (sups0.get(sid) ?? null) : null);
    const sname = ((oldSn === null) ? "" : acr_observer__obssupnodeName(oldSn));
    const wasDead = (al_bool((!(oldSn === null))) && al_equal(acr_observer__obssupnodeHealth(oldSn), "dead"));
    const sdc1 = (
      (al_truthy(wasDead) && (acr_observer__obsstateSupDeadCount(st) > 0n))
        ? al_wrap((acr_observer__obsstateSupDeadCount(st) - 1n))
        : acr_observer__obsstateSupDeadCount(st)
    );
    const sups1 = (al_truthy(hasSn) ? mapDel(sups0, sid) : sups0);
    const sp2id1 = mapDel(sp2id, supPid);
    const sdq = acr_observer__compactDeadSupQueue(sups1, sp2id1, acr_observer__obsstateSupDeadHead(st), acr_observer__obsstateSupDeadTail(st), sdc1, acr_observer__obsstateSupDeadQLen(st), acr_observer__obsstateMaxDeadSups(st));
    const stillTracked = (
      al_bool(acr_observer__obsstatePidToId(st).has(supPid)) ||
      al_bool(acr_observer__obsstateWsSubs(st).has(supPid))
    );
    const mon1 = (
      al_truthy(stillTracked)
        ? acr_observer__obsstateMonitored(st)
        : acr_observer__unwatchTarget(acr_observer__obsstateMonitored(st), supPid)
    );
    const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, "unregister-supervisor", sid, sname, "unregistered", 0n);
    const st1 = acr_observer__makeObsstate(
      acr_observer__obsstateStartNs(st),
      acr_observer__obsstateOpts(st),
      acr_observer__obsstateHttpPort(st),
      acr_observer__obsstateMyNode(st),
      acr_observer__obsstateNextId(st),
      acr_observer__obsstateNextSupId(st),
      acr_observer__obsstateProcs(st),
      acr_observer__obsstatePidToId(st),
      mon1,
      acr_observer__obsstateDeadHead(st),
      acr_observer__obsstateDeadTail(st),
      acr_observer__obsstateDeadCount(st),
      acr_observer__obsstateDeadQLen(st),
      acr_observer__obsstateMaxDead(st),
      acr_observer__supdeadqueueSups(sdq),
      acr_observer__supdeadqueueSp2id(sdq),
      acr_observer__supdeadqueueHead(sdq),
      acr_observer__supdeadqueueTail(sdq),
      acr_observer__supdeadqueueCount(sdq),
      acr_observer__supdeadqueueQLen(sdq),
      acr_observer__obsstateMaxDeadSups(st),
      head(pr),
      acr_observer__obsstateTotalMessages(st),
      acr_observer__obsstateCrashes(st),
      acr_observer__obsstateWsSubs(st)
    );
    const nextSt = acr_observer__broadcastEvent(st1, tail(pr));
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
    return nextSt;
  }
}

/** Handle ObsRecordRestart: increment supervisor restart counter and append a restart event. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {bigint} supId @param {string} detail @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleRecordRestart(st, replyTo, ref, supId, detail) {
  const sups0 = acr_observer__obsstateSups(st);
  if ((!sups0.has(supId))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, null));
    return st;
  } else {
    const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
    const sn = (sups0.get(supId) ?? null);
    const sn2 = acr_observer__obssupnodeWithRestarts(sn, al_wrap((acr_observer__obssupnodeRestarts(sn) + 1n)));
    const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, "restart", supId, acr_observer__obssupnodeName(sn), detail, 0n);
    const st1 = acr_observer__obsstateWithRing(
      acr_observer__obsstateWithSups(st, mapPut(sups0, supId, sn2)),
      head(pr)
    );
    const nextSt = acr_observer__broadcastEvent(st1, tail(pr));
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
    return nextSt;
  }
}

/** Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs. */
// local
/** @param {AcrObserver__ObsState} st @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @param {bigint} id @param {string} origin @caps (!io !actors !try) @returns {AcrObserver__ObsState} */
function acr_observer__handleKillById(st, replyTo, ref, id, origin) {
  if ((!al_truthy(acr_observer__obsoptsAllowKill(acr_observer__obsstateOpts(st))))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"kill_disabled\"}"));
    return st;
  } else if ((!(al_truthy(allowedOriginP(origin, acr_observer__obsstateHttpPort(st)))))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"forbidden_origin\"}"));
    return st;
  } else if ((!acr_observer__obsstateProcs(st).has(id))) {
    acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 404n, "{\"ok\":false,\"error\":\"not_found\"}"));
    return st;
  } else {
    const p = (acr_observer__obsstateProcs(st).get(id) ?? null);
    const target = acr_observer__obsprocessPid(p);
    const parts = acr_observer__parsePidParts(target);
    const dstNode = head(parts);
    const dstLocal = tail(parts);
    const myNode = acr_observer__obsstateMyNode(st);
    if ((!(al_eq(acr_observer__obsprocessStatus(p), sym("alive"))))) {
      acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 409n, "{\"ok\":false,\"error\":\"already_dead\"}"));
      return st;
    } else if (((dstNode > 0n) && (!(dstNode === myNode)))) {
      acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 400n, "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"));
      return st;
    } else if ((dstLocal === 1n)) {
      acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"cannot_kill_main\"}"));
      return st;
    } else if (al_equal(target, al_str(self()))) {
      acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"));
      return st;
    } else {
      const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
      const mon = acr_observer__obsstateMonitored(st);
      const _k = (
        mon.has(target)
          ? acr_observer__trySendProxy((mon.get(target) ?? null), AcrObserver__ObsProxyKill())
          : null
      );
      const pr = acr_observer__ringPush(acr_observer__obsstateRing(st), nowMs, "kill", id, acr_observer__obsprocessName(p), "api_kill", 0n);
      const nextSt = acr_observer__broadcastEvent(acr_observer__obsstateWithRing(st, head(pr)), tail(pr));
      acr_observer__trySendReply(replyTo, AcrObserver__ObsKillReply(
        ref,
        200n,
        ("{\"ok\":true,\"killed_id\":" + al_str(id) + ",\"name\":" + jsonStr(acr_observer__obsprocessName(p)) + "}")
      ));
      return nextSt;
    }
  }
}

/** Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack. */
// local
/** @param {AcrObserver__ObsState} st @caps (!io !actors !try) @returns {string} */
function acr_observer__obsEngineLoop(st) {
  const __xar_msg = recv(); // recv-match
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if ((al_truthy(pidp(p)) && symbolp(reason))) {
      return acr_observer__obsEngineLoop(acr_observer__handleDownNotice(st, al_str(p), reason));
    } else {
      return acr_observer__obsEngineLoop(st);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("exit")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    const reason = head(tail(tail(__xar_msg)));
    if ((al_truthy(pidp(p)) && symbolp(reason))) {
      return acr_observer__obsEngineLoop(acr_observer__handleDownNotice(st, al_str(p), reason));
    } else {
      return acr_observer__obsEngineLoop(st);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym(":down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
    const _ref = head(tail(__xar_msg));
    const p = head(tail(tail(__xar_msg)));
    const reason = head(tail(tail(tail(__xar_msg))));
    if ((al_truthy(pidp(p)) && symbolp(reason))) {
      return acr_observer__obsEngineLoop(acr_observer__handleDownNotice(st, al_str(p), reason));
    } else {
      return acr_observer__obsEngineLoop(st);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsTargetDown")) {
    const target = __xar_msg.target;
    const reason = __xar_msg.reason;
    return acr_observer__obsEngineLoop(acr_observer__handleDownNotice(st, target, reason));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsSetHttpPort")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const port = __xar_msg.port;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
    return acr_observer__obsEngineLoop(acr_observer__obsstateWithHttpPort(st, port));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetHttpPort")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsIdReply(ref, acr_observer__obsstateHttpPort(st)));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsReg")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const target = __xar_msg.target;
    const proxy = __xar_msg.proxy;
    const name = __xar_msg.name;
    const role = __xar_msg.role;
    const tags = __xar_msg.tags;
    return acr_observer__obsEngineLoop(acr_observer__handleReg(st, replyTo, ref, target, proxy, name, role, tags));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsUnreg")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const target = __xar_msg.target;
    return acr_observer__obsEngineLoop(acr_observer__handleUnreg(st, replyTo, ref, target));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsMetric")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const target = __xar_msg.target;
    const msgDelta = __xar_msg.msgDelta;
    const latencyUs = __xar_msg.latencyUs;
    return acr_observer__obsEngineLoop(acr_observer__handleMetric(st, replyTo, ref, target, msgDelta, latencyUs));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRecordEvent")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const kind = __xar_msg.kind;
    const pidId = __xar_msg.pidId;
    const name = __xar_msg.name;
    const detail = __xar_msg.detail;
    const latencyUs = __xar_msg.latencyUs;
    return acr_observer__obsEngineLoop(acr_observer__handleRecordEvent(st, replyTo, ref, kind, pidId, name, detail, latencyUs));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetProcesses")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsProcessesReply(ref, acr_observer__stateProcesses(st)));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetProcessInfo")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const target = __xar_msg.target;
    {
      const p2id = acr_observer__obsstatePidToId(st);
      if (p2id.has(target)) {
        const id = (p2id.get(target) ?? null);
        acr_observer__trySendReply(replyTo, AcrObserver__ObsProcInfoReply(
          ref,
          (
            acr_observer__obsstateProcs(st).has(id)
              ? (acr_observer__obsstateProcs(st).get(id) ?? null)
              : null
          )
        ));
      } else {
        acr_observer__trySendReply(replyTo, AcrObserver__ObsProcInfoReply(ref, null));
      }
    }
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetSummary")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    {
      const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
      acr_observer__trySendReply(replyTo, AcrObserver__ObsSummaryReply(ref, acr_observer__computeSummary(st, nowMs)));
    }
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetInternals")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsInternalsReply(
      ref,
      acr_observer__makeObsinternals(
        acr_observer__obsstateDeadQLen(st),
        acr_observer__obsstateSupDeadCount(st),
        acr_observer__obsstateSupDeadQLen(st),
        al_len(acr_observer__obsstateMonitored(st))
      )
    ));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRegSup")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const supPid = __xar_msg.supPid;
    const proxy = __xar_msg.proxy;
    const name = __xar_msg.name;
    const strategy = __xar_msg.strategy;
    const parentId = __xar_msg.parentId;
    const children = __xar_msg.children;
    const restarts = __xar_msg.restarts;
    const health = __xar_msg.health;
    return acr_observer__obsEngineLoop(acr_observer__handleRegSup(st, replyTo, ref, supPid, proxy, name, strategy, parentId, children, restarts, health));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsUnregSup")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const supPid = __xar_msg.supPid;
    return acr_observer__obsEngineLoop(acr_observer__handleUnregSup(st, replyTo, ref, supPid));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRecordRestart")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const supId = __xar_msg.supId;
    const detail = __xar_msg.detail;
    return acr_observer__obsEngineLoop(acr_observer__handleRecordRestart(st, replyTo, ref, supId, detail));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetTree")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsTreeReply(ref, acr_observer__stateSupervisors(st)));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetEvents")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsEventsReply(ref, acr_observer__ringToList(acr_observer__obsstateRing(st))));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetSnapshotJson")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    {
      const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
      acr_observer__trySendReply(replyTo, AcrObserver__ObsJsonReply(ref, acr_observer__snapshotToJson(st, nowMs)));
    }
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetSummaryJson")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    {
      const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
      const opts = acr_observer__obsstateOpts(st);
      acr_observer__trySendReply(replyTo, AcrObserver__ObsJsonReply(
        ref,
        acr_observer__summaryToJson(acr_observer__computeSummary(st, nowMs), acr_observer__obsoptsNodeName(opts), acr_observer__obsoptsAllowKill(opts))
      ));
    }
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetProcessesJson")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    {
      const nowMs = acr_observer__elapsedMs(acr_observer__obsstateStartNs(st));
      acr_observer__trySendReply(replyTo, AcrObserver__ObsJsonReply(
        ref,
        acr_observer__processesToJsonLoop(acr_observer__stateProcesses(st), nowMs, null)
      ));
    }
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetTreeJson")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsJsonReply(ref, acr_observer__treeToJson(st)));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetEventsJson")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsJsonReply(
      ref,
      acr_observer__eventsToJsonLoop(acr_observer__ringToList(acr_observer__obsstateRing(st)), null)
    ));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsKillById")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const id = __xar_msg.id;
    const origin = __xar_msg.origin;
    return acr_observer__obsEngineLoop(acr_observer__handleKillById(st, replyTo, ref, id, origin));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsWsAttach")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const sub = __xar_msg.sub;
    const subs0 = acr_observer__obsstateWsSubs(st);
    const sk = al_str(sub);
    const already = al_bool(subs0.has(sk));
    const mon1 = (
      al_truthy(already)
        ? acr_observer__obsstateMonitored(st)
        : acr_observer__ensureMonitored(acr_observer__obsstateMonitored(st), sk, acr_observer__spawnTargetProxy(sub, self(), sk), self())
    );
    const subs1 = (al_truthy(already) ? subs0 : mapPut(subs0, sk, cons(sub, 0n)));
    const nextSt = acr_observer__obsstateWithMonitored(acr_observer__obsstateWithWsSubs(st, subs1), mon1);
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
    return acr_observer__obsEngineLoop(nextSt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsWsAck")) {
    const sub = __xar_msg.sub;
    const subs0 = acr_observer__obsstateWsSubs(st);
    const sk = al_str(sub);
    if (subs0.has(sk)) {
      const ent = (subs0.get(sk) ?? null);
      const n = tail(ent);
      return acr_observer__obsEngineLoop(acr_observer__obsstateWithWsSubs(
        st,
        mapPut(subs0, sk, cons(head(ent), ((n > 0n) ? al_wrap((n - 1n)) : 0n)))
      ));
    } else {
      return acr_observer__obsEngineLoop(st);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsWsDetach")) {
    const sub = __xar_msg.sub;
    const subs0 = acr_observer__obsstateWsSubs(st);
    const sk = al_str(sub);
    const subs1 = (subs0.has(sk) ? mapDel(subs0, sk) : subs0);
    const st1 = acr_observer__obsstateWithWsSubs(st, subs1);
    const mon1 = (
      al_truthy(acr_observer__targetStillTrackedP(st1, sk))
        ? acr_observer__obsstateMonitored(st1)
        : acr_observer__unwatchTarget(acr_observer__obsstateMonitored(st1), sk)
    );
    return acr_observer__obsEngineLoop(acr_observer__obsstateWithMonitored(st1, mon1));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsPushHttpPort")) {
    const port = __xar_msg.port;
    return acr_observer__obsEngineLoop(acr_observer__obsstateWithHttpPort(st, port));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetEngine")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsEngineReply(ref, self()));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRouterStop")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, null));
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsEngineUp")) {
    return acr_observer__obsEngineLoop(st);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsShutdown")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__wsStopAllLoop(mapKeys(acr_observer__obsstateWsSubs(st)), acr_observer__obsstateWsSubs(st));
    acr_observer__unwatchAllLoop(mapKeys(acr_observer__obsstateMonitored(st)), acr_observer__obsstateMonitored(st));
    acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, true));
    return sym("shutdown");
  }
  return null;
}

/**
 * Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
 * itself to the router on every (re)start, so only the router ever sees restart handshakes.
 */
// local
/** @param {Pid<AcrObserver__ObsCmd>} router @param {bigint} startNs @param {AcrObserver__ObsOpts} opts @caps (!io !actors !try) @returns {string} */
function acr_observer__obsEngineEntry(router, startNs, opts) {
  const _trap = sup.trapExit(true);
  const parts = acr_observer__parsePidParts(al_str(self()));
  const myNode = ((head(parts) >= 0n) ? head(parts) : 0n);
  send(router, AcrObserver__ObsEngineUp(self()));
  return acr_observer__obsEngineLoop(acr_observer__makeObsstate(
    startNs,
    opts,
    0n,
    myNode,
    1n,
    1n,
    new Map(),
    new Map(),
    new Map(),
    null,
    null,
    0n,
    0n,
    512n,
    new Map(),
    new Map(),
    null,
    null,
    0n,
    0n,
    256n,
    acr_observer__makeEmptyRing(acr_observer__obsoptsEventCap(opts)),
    0n,
    0n,
    new Map()
  ));
}

/** Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router. */
// local
/** @param {Pid<sup.Supctl>} engSup @param {Pid<AcrObserver__ObsReply>} replyTo @param {bigint} ref @caps (!io !actors !try) @returns {string} */
function acr_observer__routerStop(engSup, replyTo, ref) {
  send(engSup, cons(sym("stop"), cons(self(), null)));
  const ok = (() => {
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("sup-stopped")) && (isPair(tail(__xar_m)) && true && (tail(tail(__xar_m)) === null)))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, engSup)) {
          return true;
        }
      }
      return null;
    }
  })();
  acr_observer__trySendReply(replyTo, AcrObserver__ObsAck(ref, ok));
  return sym("stopped");
}

/** Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding. */
// local
/** @param {Pid<sup.Supctl>} engSup @param {bigint} port @param {Pid<AcrObserver__ObsCmd>} engine @caps (!io !actors !try) @returns {string} */
function acr_observer__routerAdopt(engSup, port, engine) {
  monitor(engine);
  if ((port > 0n)) {
    acr_observer__trySendEngine(engine, AcrObserver__ObsPushHttpPort(port));
  }
  return acr_observer__routerLoop(engSup, port, engine);
}

/**
 * No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
 * leaving every client command queued so it reaches the restarted engine instead of a dead pid.
 */
// local
/** @param {Pid<sup.Supctl>} engSup @param {bigint} port @caps (!io !actors !try) @returns {string} */
function acr_observer__routerWait(engSup, port) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsEngineUp")) {
    const p = __xar_msg.engine;
    return acr_observer__routerAdopt(engSup, port, p);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRouterStop")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    return acr_observer__routerStop(engSup, replyTo, ref);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-max-restarts")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
    return sym("engine-gone");
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_observer__routerWait(engSup, port);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-ready")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_observer__routerWait(engSup, port);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-done")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_observer__routerWait(engSup, port);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-restarted")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (isPair(tail(tail(tail(tail(__xar_msg))))) && true && (tail(tail(tail(tail(tail(__xar_msg))))) === null))))))) {
    return acr_observer__routerWait(engSup, port);
  }
  return null;
}

/**
 * Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
 * engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
 */
// local
/** @param {Pid<sup.Supctl>} engSup @param {bigint} port @param {Pid<AcrObserver__ObsCmd>} engine @caps (!io !actors !try) @returns {string} */
function acr_observer__routerLoop(engSup, port, engine) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsEngineUp")) {
    const p = __xar_msg.engine;
    return acr_observer__routerAdopt(engSup, port, p);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRouterStop")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    return acr_observer__routerStop(engSup, replyTo, ref);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetEngine")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    acr_observer__trySendReply(replyTo, AcrObserver__ObsEngineReply(ref, engine));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsSetHttpPort")) {
    const replyTo = __xar_msg.replyTo;
    const ref = __xar_msg.ref;
    const p = __xar_msg.port;
    acr_observer__trySendEngine(engine, AcrObserver__ObsSetHttpPort(replyTo, ref, p));
    return acr_observer__routerLoop(engSup, p, engine);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (al_equal(p, engine)) {
      return acr_observer__routerWait(engSup, port);
    }
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-max-restarts")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
    return sym("engine-gone");
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-ready")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-done")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-restarted")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (isPair(tail(tail(tail(tail(__xar_msg))))) && true && (tail(tail(tail(tail(tail(__xar_msg))))) === null))))))) {
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetHttpPort")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetHttpPort(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsReg")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const pk = __xar_msg.target;
    const px = __xar_msg.proxy;
    const nm = __xar_msg.name;
    const ro = __xar_msg.role;
    const tg = __xar_msg.tags;
    acr_observer__trySendEngine(engine, AcrObserver__ObsReg(rt, r, pk, px, nm, ro, tg));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsUnreg")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const pk = __xar_msg.target;
    acr_observer__trySendEngine(engine, AcrObserver__ObsUnreg(rt, r, pk));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsMetric")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const pk = __xar_msg.target;
    const d = __xar_msg.msgDelta;
    const l = __xar_msg.latencyUs;
    acr_observer__trySendEngine(engine, AcrObserver__ObsMetric(rt, r, pk, d, l));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRecordEvent")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const k = __xar_msg.kind;
    const pid = __xar_msg.pidId;
    const nm = __xar_msg.name;
    const det = __xar_msg.detail;
    const l = __xar_msg.latencyUs;
    acr_observer__trySendEngine(engine, AcrObserver__ObsRecordEvent(rt, r, k, pid, nm, det, l));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetProcesses")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetProcesses(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetProcessInfo")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const pk = __xar_msg.target;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetProcessInfo(rt, r, pk));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetSummary")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetSummary(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetInternals")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetInternals(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRegSup")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const pk = __xar_msg.supPid;
    const px = __xar_msg.proxy;
    const nm = __xar_msg.name;
    const st = __xar_msg.strategy;
    const pid = __xar_msg.parentId;
    const ch = __xar_msg.children;
    const rs = __xar_msg.restarts;
    const hl = __xar_msg.health;
    acr_observer__trySendEngine(engine, AcrObserver__ObsRegSup(rt, r, pk, px, nm, st, pid, ch, rs, hl));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsUnregSup")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const pk = __xar_msg.supPid;
    acr_observer__trySendEngine(engine, AcrObserver__ObsUnregSup(rt, r, pk));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsRecordRestart")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const sid = __xar_msg.supId;
    const det = __xar_msg.detail;
    acr_observer__trySendEngine(engine, AcrObserver__ObsRecordRestart(rt, r, sid, det));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetTree")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetTree(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetEvents")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetEvents(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetSnapshotJson")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetSnapshotJson(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetSummaryJson")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetSummaryJson(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetProcessesJson")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetProcessesJson(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetTreeJson")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetTreeJson(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsGetEventsJson")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsGetEventsJson(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsKillById")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const id = __xar_msg.id;
    const orig = __xar_msg.origin;
    acr_observer__trySendEngine(engine, AcrObserver__ObsKillById(rt, r, id, orig));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsWsAttach")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    const sub = __xar_msg.sub;
    acr_observer__trySendEngine(engine, AcrObserver__ObsWsAttach(rt, r, sub));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsWsAck")) {
    const sub = __xar_msg.sub;
    acr_observer__trySendEngine(engine, AcrObserver__ObsWsAck(sub));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsWsDetach")) {
    const sub = __xar_msg.sub;
    acr_observer__trySendEngine(engine, AcrObserver__ObsWsDetach(sub));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsShutdown")) {
    const rt = __xar_msg.replyTo;
    const r = __xar_msg.ref;
    acr_observer__trySendEngine(engine, AcrObserver__ObsShutdown(rt, r));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsPushHttpPort")) {
    const p = __xar_msg.port;
    acr_observer__trySendEngine(engine, AcrObserver__ObsPushHttpPort(p));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__ObsTargetDown")) {
    const pk = __xar_msg.target;
    const why = __xar_msg.reason;
    acr_observer__trySendEngine(engine, AcrObserver__ObsTargetDown(pk, why));
    return acr_observer__routerLoop(engSup, port, engine);
  }
  return null;
}

/**
 * Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
 * announcement reach only the router and never the mailbox of the actor that started the observer.
 */
// local
/** @param {bigint} startNs @param {AcrObserver__ObsOpts} opts @caps (!io !actors !try) @returns {string} */
function acr_observer__obsRouterEntry(startNs, opts) {
  const me = self();
  const specs = [
    sup.acrChildSpec(
      sym("obs-engine"),
      (() => {
        return acr_observer__obsEngineEntry(me, startNs, opts);
      })
    )
  ];
  const engSup = sup.startSupervisorTypedOpts(sym("one-for-one"), specs, 5n, 60n);
  return acr_observer__routerWait(engSup, 0n);
}

/** Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC. */
// local
/** @caps !io @returns {bigint} */
function acr_observer__nextRpcRef() {
  const ns = al_mod(sysTimeNs(), 1000000000000000n);
  return al_wrap((1n + ((ns < 0n) ? al_wrap((0n - ns)) : ns)));
}

/** Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout. */
// local
/** @param {bigint} ref @param {bigint} timeoutMs @caps !actors @returns {(AcrObserver__ObsReply | null)} */
function acr_observer__awaitObsReplyOpt(ref, timeoutMs) {
  const __xar_msg = recvTimeout(timeoutMs); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsAck")) {
      const r = __xar_m.ref;
      const ok = __xar_m.ok;
      if ((r === ref)) {
        return AcrObserver__ObsAck(r, ok);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsIdReply")) {
      const r = __xar_m.ref;
      const id = __xar_m.id;
      if ((r === ref)) {
        return AcrObserver__ObsIdReply(r, id);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsProcessesReply")) {
      const r = __xar_m.ref;
      const ps = __xar_m.procs;
      if ((r === ref)) {
        return AcrObserver__ObsProcessesReply(r, ps);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsProcInfoReply")) {
      const r = __xar_m.ref;
      const p = __xar_m.proc;
      if ((r === ref)) {
        return AcrObserver__ObsProcInfoReply(r, p);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsSummaryReply")) {
      const r = __xar_m.ref;
      const s = __xar_m.summary;
      if ((r === ref)) {
        return AcrObserver__ObsSummaryReply(r, s);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsInternalsReply")) {
      const r = __xar_m.ref;
      const iv = __xar_m.internals;
      if ((r === ref)) {
        return AcrObserver__ObsInternalsReply(r, iv);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsTreeReply")) {
      const r = __xar_m.ref;
      const ns = __xar_m.nodes;
      if ((r === ref)) {
        return AcrObserver__ObsTreeReply(r, ns);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsEventsReply")) {
      const r = __xar_m.ref;
      const evs = __xar_m.events;
      if ((r === ref)) {
        return AcrObserver__ObsEventsReply(r, evs);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsJsonReply")) {
      const r = __xar_m.ref;
      const j = __xar_m.json;
      if ((r === ref)) {
        return AcrObserver__ObsJsonReply(r, j);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsKillReply")) {
      const r = __xar_m.ref;
      const st = __xar_m.status;
      const j = __xar_m.json;
      if ((r === ref)) {
        return AcrObserver__ObsKillReply(r, st, j);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsEngineReply")) {
      const r = __xar_m.ref;
      const e = __xar_m.engine;
      if ((r === ref)) {
        return AcrObserver__ObsEngineReply(r, e);
      }
    }
    return null;
  }
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_observer____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors). */
// local
/** @param {Pid<AcrObserver__ObsCmd>} target @param {bigint} ref @param {bigint} slice @param {bigint} rem @caps !actors @returns {(AcrObserver__ObsReply | null)} */
function acr_observer__awaitObsReplyOn(target, ref, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = acr_observer__awaitObsReplyOpt(ref, w);
  if ((!(got === null))) {
    return got;
  } else if ((al_wrap((rem - w)) <= 0n)) {
    return null;
  } else if (al_truthy(acr_observer____acr_rt_pid_alive(target))) {
    return acr_observer__awaitObsReplyOn(target, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    return acr_observer__awaitObsReplyOpt(ref, 0n);
  }
}

/** Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} target @param {bigint} ref @caps !actors @returns {AcrObserver__ObsReply} */
function acr_observer__awaitObsReply(target, ref) {
  const __xar_t18_tmp762 = acr_observer__awaitObsReplyOn(target, ref, 25n, 5000n);
  if ((__xar_t18_tmp762 === null)) {
    throw new Error("acr_observer: engine rpc timeout");
  } else {
    const rep = __xar_t18_tmp762;
    return rep;
  }
}

/** Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @param {bigint} ref @param {AcrObserver__ObsCmd} cmd @param {bigint} timeoutMs @caps (!actors !try) @returns {(string | null)} */
function acr_observer__rpcJsonOpt(engine, ref, cmd, timeoutMs) {
  if (((!al_truthy(acr_observer____acr_rt_pid_alive(engine))) ||
    (!(al_truthy(acr_observer__trySendEngine(engine, cmd)))))) {
    return null;
  } else {
    const __xar_t18_tmp762 = acr_observer__awaitObsReplyOn(engine, ref, 25n, timeoutMs);
    if ((__xar_t18_tmp762 === null)) {
      return null;
    } else {
      const rep = __xar_t18_tmp762;
      const __xar_m = rep;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsJsonReply")) {
        const j = __xar_m.json;
        return j;
      }
      return null;
    }
  }
}

/** Pre-render the fixed table skeleton from trusted literal column labels and a body id. */
// macro
function acr_observer__obsDashboardTable(bodyId, ...labels) {
  const cells = ((loop, remaining, acc) => {
    if ((remaining === null)) {
      return acc;
    } else {
      return loop(loop, tail(remaining), (acc + "<th>" + head(remaining) + "</th>"));
    }
  });
  return (cells(cells, labels, "<table><thead><tr>") + "</tr></thead><tbody id=\"" + bodyId + "\"></tbody></table>");
}

/** Render the self-contained HTML+CSS+JS Erlang :observer-style dashboard with XSS-safe node name. */
// local
/** @param {AcrObserver__ObsOpts} opts @param {bigint} wsPort @param {string} killToken @returns {string} */
function acr_observer__renderDashboardHtml(opts, wsPort, killToken) {
  const safeNode = acr_observer__obsHtmlEscape(acr_observer__obsoptsNodeName(opts));
  const killFlag = (al_truthy(acr_observer__obsoptsAllowKill(opts)) ? "true" : "false");
  const jsToken = jsonStr((al_truthy(acr_observer__obsoptsAllowKill(opts)) ? killToken : ""));
  return bytesConcat(
    [
      "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"utf-8\">",
      "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">",
      "<title>Alien ACR Observer - ",
      safeNode,
      "</title>",
      "<style>",
      "body{margin:0;font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;",
      "background:#0f172a;color:#e2e8f0;padding:18px;}",
      "h1{margin:0 0 6px;font-size:20px;color:#38bdf8;}",
      "h2{margin:20px 0 8px;font-size:15px;color:#94a3b8;text-transform:uppercase;letter-spacing:.06em;}",
      ".bar{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px;}",
      ".badge{padding:3px 9px;border-radius:999px;font-size:12px;background:#1e293b;border:1px solid #334155;}",
      ".ok{color:#4ade80;border-color:#166534;background:#052e16;}",
      ".bad{color:#f87171;border-color:#991b1b;background:#450a0a;}",
      ".cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:10px;}",
      ".card{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 12px;}",
      ".card .k{font-size:11px;color:#94a3b8;text-transform:uppercase;}",
      ".card .v{font-size:22px;font-weight:700;margin-top:4px;color:#f8fafc;}",
      "table{width:100%;border-collapse:collapse;background:#1e293b;border-radius:8px;overflow:hidden;font-size:13px;}",
      "th,td{text-align:left;padding:7px 10px;border-bottom:1px solid #334155;}",
      "th{background:#0b1220;color:#94a3b8;font-weight:600;}",
      ".tree{background:#1e293b;border:1px solid #334155;border-radius:8px;padding:10px 14px;font-size:13px;}",
      ".node{margin:4px 0 4px 14px;padding-left:8px;border-left:2px solid #334155;}",
      "button{background:#0284c7;color:#fff;border:0;border-radius:6px;padding:5px 10px;cursor:pointer;font-family:inherit;}",
      "button.kill{background:#dc2626;padding:3px 8px;font-size:12px;}",
      "</style></head><body>",
      "<div class=\"bar\"><div><h1>Alien ACR Observer: ",
      safeNode,
      "</h1></div>",
      "<div><span id=\"conn\" class=\"badge\">Polling</span> ",
      "<button onclick=\"refreshAll()\">Refresh</button></div></div>",
      "<div class=\"cards\" id=\"cards\"></div>",
      "<h2>Processes / Actors</h2>",
      acr_observer__obsDashboardTable("procs", "ID", "Name", "Role", "Status", "Tags", "Msgs", "Lat(us)", "Uptime(ms)", "Exit", "Action"),
      "<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
      "<h2>Recent Events</h2>",
      acr_observer__obsDashboardTable("events", "Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"),
      "<script>",
      "const WS_PORT=",
      al_str(wsPort),
      ";const ALLOW_KILL=",
      killFlag,
      ";const KILL_TOKEN=",
      jsToken,
      ";",
      "function escHtml(s){return String(s==null?'':s).replace(/&/g,'&amp;').replace(/</g,'&lt;')",
      ".replace(/>/g,'&gt;').replace(/\"/g,'&quot;').replace(/'/g,'&#39;');}",
      "function renderSummary(s){",
      "const items=[['Live',s.live],['Dead',s.dead],['Crashes',s.crashes],['Messages',s.total_messages],",
      "['Throughput/s',s.throughput_per_sec],['Uptime(ms)',s.uptime_ms],['Supervisors',s.supervisors],",
      "['Events',s.event_count+'/'+s.event_cap]];",
      "document.getElementById('cards').innerHTML=items.map(([k,v])=>",
      "'<div class=\"card\"><div class=\"k\">'+escHtml(k)+'</div><div class=\"v\">'+escHtml(v)+'</div></div>').join('');}",
      "function renderProcs(ps){",
      "document.getElementById('procs').innerHTML=ps.map(p=>{",
      "const st=p.status==='alive'?'<span class=\"badge ok\">alive</span>':'<span class=\"badge bad\">dead</span>';",
      "const act=(ALLOW_KILL&&p.status==='alive')?",
      "'<button class=\"kill\" onclick=\"killPid('+Number(p.id)+')\">Kill</button>':'-';",
      "return '<tr><td>'+escHtml(p.pid)+'</td><td>'+escHtml(p.name)+'</td><td>'+escHtml(p.role)+'</td>'",
      "+'<td>'+st+'</td><td>'+escHtml((p.tags||[]).join(', '))+'</td><td>'+escHtml(p.msg_count)+'</td>'",
      "+'<td>'+escHtml(p.latency_us)+'</td><td>'+escHtml(p.uptime_ms)+'</td><td>'+escHtml(p.exit_reason)+'</td>'",
      "+'<td>'+act+'</td></tr>';}).join('');}",
      "function renderNode(n){",
      "const kids=(n.children||[]).map(c=>'<div class=\"node\">['+escHtml(c.status)+'] '+escHtml(c.name)",
      "+' ('+escHtml(c.role)+', #'+escHtml(c.id)+')</div>').join('');",
      "const subs=(n.sub_supervisors||[]).map(renderNode).join('');",
      "return '<div class=\"node\"><b>'+escHtml(n.name)+'</b> ('+escHtml(n.strategy)+', restarts='",
      "+escHtml(n.restarts)+', health='+escHtml(n.health)+')'+kids+subs+'</div>';}",
      "function renderTree(t){document.getElementById('tree').innerHTML=t.length?t.map(renderNode).join(''):'<i>No supervisors registered</i>';}",
      "function renderEvents(evs){",
      "document.getElementById('events').innerHTML=evs.slice().reverse().map(e=>",
      "'<tr><td>'+escHtml(e.seq)+'</td><td>'+escHtml(e.ts_ms)+'</td><td>'+escHtml(e.kind)+'</td>'",
      "+'<td>'+escHtml(e.name)+'</td><td>'+escHtml(e.detail)+'</td><td>'+escHtml(e.latency_us)+'</td></tr>').join('');}",
      "async function killPid(id){await fetch('/api/kill?pid='+encodeURIComponent(id),{method:'POST',headers:{'X-Observer-Token':KILL_TOKEN}});refreshAll();}",
      "async function refreshAll(){",
      "const [s,p,t,e]=await Promise.all(['/api/summary','/api/processes','/api/tree','/api/events'].map(u=>fetch(u).then(r=>r.json())));",
      "renderSummary(s);renderProcs(p);renderTree(t);renderEvents(e);}",
      "function connectWs(){if(!WS_PORT)return;try{",
      "const ws=new WebSocket('ws://'+location.hostname+':'+WS_PORT+'/ws');",
      "ws.onopen=()=>{const b=document.getElementById('conn');b.textContent='Live WS';b.className='badge ok';};",
      "ws.onmessage=(m)=>{try{const d=JSON.parse(m.data);if(d.type==='snapshot'){",
      "renderSummary(d.summary);renderProcs(d.processes);renderTree(d.tree);renderEvents(d.events);",
      "}else{refreshAll();}}catch(_){}};",
      "ws.onclose=()=>{const b=document.getElementById('conn');b.textContent='Polling';b.className='badge';};",
      "}catch(_){}}",
      "refreshAll();connectWs();setInterval(refreshAll,2000);",
      "</script></body></html>"
    ]
  );
}

/** Build an HTTP response record with standard security headers and JSON content-type. */
// local
/** @param {bigint} status @param {string} body @returns {http.Httpresp} */
function acr_observer__httpJsonResp(status, body) {
  return http.acrHttpResponse(
    status,
    new Map([["content-type", "application/json; charset=utf-8"], ["cache-control", "no-store"]]),
    body
  );
}

/** Build an HTML HTTP response record with XSS-safe headers. */
// local
/** @param {bigint} status @param {string} body @returns {http.Httpresp} */
function acr_observer__httpHtmlResp(status, body) {
  return http.acrHttpResponse(
    status,
    new Map([["content-type", "text/html; charset=utf-8"], ["cache-control", "no-store"]]),
    body
  );
}

/** Extract lowercase HTTP header hname from request record req, returning "" if absent. */
// local
/** @param {http.Httpreq} req @param {string} hname @returns {string} */
function acr_observer__reqHeader(req, hname) {
  const __xar_t18_tmp762 = req;
  const __xar_t18_tmp763 = (__xar_t18_tmp762 instanceof Map);
  const __xar_t18_tmp764 = (al_truthy(__xar_t18_tmp763) ? ((__xar_t18_tmp762).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp765 = (
    al_truthy(__xar_t18_tmp763)
      ? ((__xar_t18_tmp764 === null) ? (__xar_t18_tmp762).has(sym(":headers")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp763) && al_truthy(__xar_t18_tmp765))) {
    const hdrs = __xar_t18_tmp764;
    const __xar_t18_tmp762_2 = (hdrs.get(hname) ?? null);
    if ((__xar_t18_tmp762_2 === null)) {
      return "";
    } else {
      const val = __xar_t18_tmp762_2;
      if (stringp(val)) {
        return val;
      } else {
        return "";
      }
    }
  } else {
    throw new Error("Match failure");
  }
}

/** Report whether request record req carries header hname at all, so an empty value is told apart from absence. */
// local
/** @param {http.Httpreq} req @param {string} hname @returns {boolean} */
function acr_observer__reqHasHeader(req, hname) {
  const __xar_t18_tmp762 = req;
  const __xar_t18_tmp763 = (__xar_t18_tmp762 instanceof Map);
  const __xar_t18_tmp764 = (al_truthy(__xar_t18_tmp763) ? ((__xar_t18_tmp762).get(sym(":headers")) ?? null) : null);
  const __xar_t18_tmp765 = (
    al_truthy(__xar_t18_tmp763)
      ? ((__xar_t18_tmp764 === null) ? (__xar_t18_tmp762).has(sym(":headers")) : true)
      : null
  );
  if ((al_truthy(__xar_t18_tmp763) && al_truthy(__xar_t18_tmp765))) {
    const hdrs = __xar_t18_tmp764;
    return al_bool(hdrs.has(hname));
  } else {
    throw new Error("Match failure");
  }
}

/** Dispatch a read-only JSON RPC to engine, returning 503 cleanly if the engine is stopped/unavailable. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @param {bigint} ref @param {AcrObserver__ObsCmd} cmd @caps (!actors !try) @returns {http.Httpresp} */
function acr_observer__httpJsonRpcResp(engine, ref, cmd) {
  const __xar_t18_tmp762 = acr_observer__rpcJsonOpt(engine, ref, cmd, 1500n);
  if ((__xar_t18_tmp762 === null)) {
    return acr_observer__httpJsonResp(503n, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
  } else {
    const body = __xar_t18_tmp762;
    return acr_observer__httpJsonResp(200n, body);
  }
}

/** Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @param {AcrObserver__ObsOpts} opts @param {string} killToken @param {string} query @param {string} origin @param {string} reqTok @caps (!io !actors !try) @returns {http.Httpresp} */
function acr_observer__handleHttpKill(engine, opts, killToken, query, origin, reqTok) {
  if ((!al_truthy(acr_observer__obsoptsAllowKill(opts)))) {
    return acr_observer__httpJsonResp(403n, "{\"ok\":false,\"error\":\"kill_disabled\"}");
  } else if ((!al_truthy(originLoopbackSyntaxP(origin)))) {
    return acr_observer__httpJsonResp(403n, "{\"ok\":false,\"error\":\"forbidden_origin\"}");
  } else if ((!(al_truthy(constTimeEqP(reqTok, killToken))))) {
    return acr_observer__httpJsonResp(403n, "{\"ok\":false,\"error\":\"invalid_token\"}");
  } else {
    const __xar_m = parseUniqueQueryParam(query, "pid");
    if (false) {
      return acr_observer__httpJsonResp(400n, "{\"ok\":false,\"error\":\"missing_pid\"}");
    }
    if (false) {
      return acr_observer__httpJsonResp(400n, "{\"ok\":false,\"error\":\"duplicate_pid\"}");
    }
    if (false) {
      const id = parsePosI64(rawId);
      if ((id <= 0n)) {
        return acr_observer__httpJsonResp(400n, "{\"ok\":false,\"error\":\"invalid_pid\"}");
      } else {
        const ref = acr_observer__nextRpcRef();
        if (((!al_truthy(acr_observer____acr_rt_pid_alive(engine))) ||
          (!(al_truthy(acr_observer__trySendEngine(engine, AcrObserver__ObsKillById(self(), ref, id, origin))))))) {
          return acr_observer__httpJsonResp(503n, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
        } else {
          const __xar_t18_tmp762 = acr_observer__awaitObsReplyOn(engine, ref, 25n, 1500n);
          if ((__xar_t18_tmp762 === null)) {
            return acr_observer__httpJsonResp(503n, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
          } else {
            const rep = __xar_t18_tmp762;
            const __xar_m_2 = rep;
            if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrObserver__ObsKillReply")) {
              const st = __xar_m_2.status;
              const body = __xar_m_2.json;
              return acr_observer__httpJsonResp(st, body);
            }
            return acr_observer__httpJsonResp(500n, "{\"ok\":false,\"error\":\"internal_error\"}");
          }
        }
      }
    }
    return null;
  }
}

/**
 * Dispatch one observer HTTP request to the dashboard HTML, a JSON API, or the opt-in /api/kill.
 * A top-level dispatcher keeps the server's handler a statically effect-checked call, not a dynamic one.
 */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @param {AcrObserver__ObsOpts} opts @param {string} killToken @param {string} htmlBody @param {http.Httpreq} req @caps (!io !actors !try) @returns {http.Httpresp} */
function acr_observer__obsHttpDispatch(engine, opts, killToken, htmlBody, req) {
  if ((!(al_truthy(hostHeaderOkP(acr_observer__reqHasHeader(req, "host"), acr_observer__reqHeader(req, "host")))))) {
    return acr_observer__httpJsonResp(403n, "{\"ok\":false,\"error\":\"forbidden_host\"}");
  } else {
    const __xar_t18_tmp762 = req;
    const __xar_t18_tmp763 = (__xar_t18_tmp762 instanceof Map);
    const __xar_t18_tmp764 = (al_truthy(__xar_t18_tmp763) ? ((__xar_t18_tmp762).get(sym(":method")) ?? null) : null);
    const __xar_t18_tmp765 = (
      al_truthy(__xar_t18_tmp763)
        ? ((__xar_t18_tmp764 === null) ? (__xar_t18_tmp762).has(sym(":method")) : true)
        : null
    );
    const __xar_t18_tmp766 = (
      al_truthy((al_truthy(__xar_t18_tmp763) ? __xar_t18_tmp765 : null))
        ? (al_equal(__xar_t18_tmp764, "GET") === true)
        : null
    );
    const __xar_t18_tmp767 = (al_truthy(__xar_t18_tmp766) ? ((__xar_t18_tmp762).get(sym(":path")) ?? null) : null);
    const __xar_t18_tmp768 = (
      al_truthy(__xar_t18_tmp766)
        ? ((__xar_t18_tmp767 === null) ? (__xar_t18_tmp762).has(sym(":path")) : true)
        : null
    );
    if (((al_truthy(__xar_t18_tmp766) && al_truthy(__xar_t18_tmp768)) &&
      (al_equal(__xar_t18_tmp767, "/") === true))) {
      return acr_observer__httpHtmlResp(200n, htmlBody);
    } else {
      const __xar_t18_tmp763_2 = (__xar_t18_tmp762 instanceof Map);
      const __xar_t18_tmp764_2 = (al_truthy(__xar_t18_tmp763_2) ? ((__xar_t18_tmp762).get(sym(":method")) ?? null) : null);
      const __xar_t18_tmp765_2 = (
        al_truthy(__xar_t18_tmp763_2)
          ? ((__xar_t18_tmp764_2 === null) ? (__xar_t18_tmp762).has(sym(":method")) : true)
          : null
      );
      const __xar_t18_tmp766_2 = (
        al_truthy((al_truthy(__xar_t18_tmp763_2) ? __xar_t18_tmp765_2 : null))
          ? (al_equal(__xar_t18_tmp764_2, "GET") === true)
          : null
      );
      const __xar_t18_tmp767_2 = (al_truthy(__xar_t18_tmp766_2) ? ((__xar_t18_tmp762).get(sym(":path")) ?? null) : null);
      const __xar_t18_tmp768_2 = (
        al_truthy(__xar_t18_tmp766_2)
          ? ((__xar_t18_tmp767_2 === null) ? (__xar_t18_tmp762).has(sym(":path")) : true)
          : null
      );
      if (((al_truthy(__xar_t18_tmp766_2) && al_truthy(__xar_t18_tmp768_2)) &&
        (al_equal(__xar_t18_tmp767_2, "/api/summary") === true))) {
        const ref = acr_observer__nextRpcRef();
        return acr_observer__httpJsonRpcResp(engine, ref, AcrObserver__ObsGetSummaryJson(self(), ref));
      } else {
        const __xar_t18_tmp763_3 = (__xar_t18_tmp762 instanceof Map);
        const __xar_t18_tmp764_3 = (al_truthy(__xar_t18_tmp763_3) ? ((__xar_t18_tmp762).get(sym(":method")) ?? null) : null);
        const __xar_t18_tmp765_3 = (
          al_truthy(__xar_t18_tmp763_3)
            ? ((__xar_t18_tmp764_3 === null) ? (__xar_t18_tmp762).has(sym(":method")) : true)
            : null
        );
        const __xar_t18_tmp766_3 = (
          al_truthy((al_truthy(__xar_t18_tmp763_3) ? __xar_t18_tmp765_3 : null))
            ? (al_equal(__xar_t18_tmp764_3, "GET") === true)
            : null
        );
        const __xar_t18_tmp767_3 = (al_truthy(__xar_t18_tmp766_3) ? ((__xar_t18_tmp762).get(sym(":path")) ?? null) : null);
        const __xar_t18_tmp768_3 = (
          al_truthy(__xar_t18_tmp766_3)
            ? ((__xar_t18_tmp767_3 === null) ? (__xar_t18_tmp762).has(sym(":path")) : true)
            : null
        );
        if (((al_truthy(__xar_t18_tmp766_3) && al_truthy(__xar_t18_tmp768_3)) &&
          (al_equal(__xar_t18_tmp767_3, "/api/processes") === true))) {
          const ref = acr_observer__nextRpcRef();
          return acr_observer__httpJsonRpcResp(engine, ref, AcrObserver__ObsGetProcessesJson(self(), ref));
        } else {
          const __xar_t18_tmp763_4 = (__xar_t18_tmp762 instanceof Map);
          const __xar_t18_tmp764_4 = (al_truthy(__xar_t18_tmp763_4) ? ((__xar_t18_tmp762).get(sym(":method")) ?? null) : null);
          const __xar_t18_tmp765_4 = (
            al_truthy(__xar_t18_tmp763_4)
              ? ((__xar_t18_tmp764_4 === null) ? (__xar_t18_tmp762).has(sym(":method")) : true)
              : null
          );
          const __xar_t18_tmp766_4 = (
            al_truthy((al_truthy(__xar_t18_tmp763_4) ? __xar_t18_tmp765_4 : null))
              ? (al_equal(__xar_t18_tmp764_4, "GET") === true)
              : null
          );
          const __xar_t18_tmp767_4 = (al_truthy(__xar_t18_tmp766_4) ? ((__xar_t18_tmp762).get(sym(":path")) ?? null) : null);
          const __xar_t18_tmp768_4 = (
            al_truthy(__xar_t18_tmp766_4)
              ? ((__xar_t18_tmp767_4 === null) ? (__xar_t18_tmp762).has(sym(":path")) : true)
              : null
          );
          if (((al_truthy(__xar_t18_tmp766_4) && al_truthy(__xar_t18_tmp768_4)) &&
            (al_equal(__xar_t18_tmp767_4, "/api/tree") === true))) {
            const ref = acr_observer__nextRpcRef();
            return acr_observer__httpJsonRpcResp(engine, ref, AcrObserver__ObsGetTreeJson(self(), ref));
          } else {
            const __xar_t18_tmp763_5 = (__xar_t18_tmp762 instanceof Map);
            const __xar_t18_tmp764_5 = (al_truthy(__xar_t18_tmp763_5) ? ((__xar_t18_tmp762).get(sym(":method")) ?? null) : null);
            const __xar_t18_tmp765_5 = (
              al_truthy(__xar_t18_tmp763_5)
                ? ((__xar_t18_tmp764_5 === null) ? (__xar_t18_tmp762).has(sym(":method")) : true)
                : null
            );
            const __xar_t18_tmp766_5 = (
              al_truthy((al_truthy(__xar_t18_tmp763_5) ? __xar_t18_tmp765_5 : null))
                ? (al_equal(__xar_t18_tmp764_5, "GET") === true)
                : null
            );
            const __xar_t18_tmp767_5 = (al_truthy(__xar_t18_tmp766_5) ? ((__xar_t18_tmp762).get(sym(":path")) ?? null) : null);
            const __xar_t18_tmp768_5 = (
              al_truthy(__xar_t18_tmp766_5)
                ? ((__xar_t18_tmp767_5 === null) ? (__xar_t18_tmp762).has(sym(":path")) : true)
                : null
            );
            if (((al_truthy(__xar_t18_tmp766_5) && al_truthy(__xar_t18_tmp768_5)) &&
              (al_equal(__xar_t18_tmp767_5, "/api/events") === true))) {
              const ref = acr_observer__nextRpcRef();
              return acr_observer__httpJsonRpcResp(engine, ref, AcrObserver__ObsGetEventsJson(self(), ref));
            } else {
              const __xar_t18_tmp763_6 = (__xar_t18_tmp762 instanceof Map);
              const __xar_t18_tmp764_6 = (al_truthy(__xar_t18_tmp763_6) ? ((__xar_t18_tmp762).get(sym(":method")) ?? null) : null);
              const __xar_t18_tmp765_6 = (
                al_truthy(__xar_t18_tmp763_6)
                  ? ((__xar_t18_tmp764_6 === null) ? (__xar_t18_tmp762).has(sym(":method")) : true)
                  : null
              );
              const __xar_t18_tmp766_6 = (
                al_truthy((al_truthy(__xar_t18_tmp763_6) ? __xar_t18_tmp765_6 : null))
                  ? (al_equal(__xar_t18_tmp764_6, "POST") === true)
                  : null
              );
              const __xar_t18_tmp767_6 = (al_truthy(__xar_t18_tmp766_6) ? ((__xar_t18_tmp762).get(sym(":path")) ?? null) : null);
              const __xar_t18_tmp768_6 = (
                al_truthy(__xar_t18_tmp766_6)
                  ? ((__xar_t18_tmp767_6 === null) ? (__xar_t18_tmp762).has(sym(":path")) : true)
                  : null
              );
              const __xar_t18_tmp769 = (
                al_truthy((al_truthy(__xar_t18_tmp766_6) ? __xar_t18_tmp768_6 : null))
                  ? (al_equal(__xar_t18_tmp767_6, "/api/kill") === true)
                  : null
              );
              const __xar_t18_tmp770 = (al_truthy(__xar_t18_tmp769) ? ((__xar_t18_tmp762).get(sym(":query")) ?? null) : null);
              const __xar_t18_tmp771 = (
                al_truthy(__xar_t18_tmp769)
                  ? ((__xar_t18_tmp770 === null) ? (__xar_t18_tmp762).has(sym(":query")) : true)
                  : null
              );
              if ((al_truthy(__xar_t18_tmp769) && al_truthy(__xar_t18_tmp771))) {
                const query = __xar_t18_tmp770;
                return acr_observer__handleHttpKill(engine, opts, killToken, query, acr_observer__reqHeader(req, "origin"), acr_observer__reqHeader(req, "x-observer-token"));
              } else {
                return acr_observer__httpJsonResp(404n, "{\"error\":\"not_found\"}");
              }
            }
          }
        }
      }
    }
  }
}

/** Dedicated per-client WebSocket pusher actor receiving WsPushJson frames and acking backpressure. */
// local
/** @param {ws.Wsconn} conn @param {Pid<AcrObserver__ObsCmd>} engine @caps (!io !fs-ro !actors !try) @returns {string} */
function acr_observer__wsPusherLoop(conn, engine) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__WsPushJson")) {
    const payload = __xar_msg.payload;
    if (al_truthy(ws.acrWsSendText(conn, payload))) {
      acr_observer__trySendEngine(engine, AcrObserver__ObsWsAck(self()));
      return acr_observer__wsPusherLoop(conn, engine);
    } else {
      return sym("closed");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrObserver__WsSubStop")) {
    return sym("stopped");
  }
  return null;
}

/** Handle one decoded incoming WebSocket message from a client, returning t to continue reading. */
// local
/** @param {ws.Wsconn} conn @param {Pid<AcrObserver__ObsCmd>} engine @param {ws.Wsmessage} msg @caps (!io !fs-ro !actors !try) @returns {boolean} */
function acr_observer__wsHandleIncoming(conn, engine, msg) {
  const k = ws.wsmessageKind(msg);
  if ((al_eq(k, sym("close")) || al_eq(k, sym("error")))) {
    return null;
  } else if (al_eq(k, sym("text"))) {
    if ((al_equal(ws.wsmessageData(msg), "snapshot") || al_equal(ws.wsmessageData(msg), "refresh"))) {
      const ref = acr_observer__nextRpcRef();
      const __xar_t18_tmp762 = acr_observer__rpcJsonOpt(engine, ref, AcrObserver__ObsGetSnapshotJson(self(), ref), 1500n);
      if ((__xar_t18_tmp762 === null)) {
        return null;
      } else {
        const snap = __xar_t18_tmp762;
        return ws.acrWsSendText(conn, snap);
      }
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** Tail-recursive WebSocket client read loop detecting abrupt TCP EOF and pusher exit without spinning. */
// local
/** @param {ws.Wsconn} conn @param {Pid<AcrObserver__ObsCmd>} engine @param {Pid<AcrObserver__WsSubCmd>} pusher @caps (!io !fs-ro !actors !try) @returns {string} */
function acr_observer__wsRecvLoop(conn, engine, pusher) {
  const pusherDead = (() => {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, pusher)) {
          return true;
        }
      }
      return null;
    }
  })();
  if (al_truthy(pusherDead)) {
    return sym("pusher-dead");
  } else {
    const __xar_t18_tmp762 = ws.acrWsRecvTimeout(conn, 2000n);
    if ((__xar_t18_tmp762 === null)) {
      const t0 = sysTimeNs();
      const probe = ws.acrWsRecvTimeout(conn, 60n);
      const dtMs = al_div((sysTimeNs() - t0), 1000000n);
      const __xar_t18_tmp762_2 = probe;
      if ((__xar_t18_tmp762_2 === null)) {
        if ((dtMs < 25n)) {
          return sym("eof");
        } else {
          return acr_observer__wsRecvLoop(conn, engine, pusher);
        }
      } else {
        const pmsg = __xar_t18_tmp762_2;
        if (al_truthy(acr_observer__wsHandleIncoming(conn, engine, pmsg))) {
          return acr_observer__wsRecvLoop(conn, engine, pusher);
        } else {
          return sym("done");
        }
      }
    } else {
      const msg = __xar_t18_tmp762;
      if (al_truthy(acr_observer__wsHandleIncoming(conn, engine, msg))) {
        return acr_observer__wsRecvLoop(conn, engine, pusher);
      } else {
        return sym("done");
      }
    }
  }
}

/** Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @caps (!io !actors !try) @returns {bigint} */
function acr_observer__queryEngineHttpPort(engine) {
  const ref = acr_observer__nextRpcRef();
  if (((!al_truthy(acr_observer____acr_rt_pid_alive(engine))) ||
    (!(al_truthy(acr_observer__trySendEngine(engine, AcrObserver__ObsGetHttpPort(self(), ref))))))) {
    return -1n;
  } else {
    const __xar_t18_tmp762 = acr_observer__awaitObsReplyOn(engine, ref, 25n, 1500n);
    if ((__xar_t18_tmp762 === null)) {
      return -1n;
    } else {
      const rep = __xar_t18_tmp762;
      const __xar_m = rep;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsIdReply")) {
        const p = __xar_m.id;
        return p;
      }
      return -1n;
    }
  }
}

/**
 * Serve one WebSocket connection, validating path, loopback Host & Origin before attaching and streaming,
 * so a non-browser client omitting Origin still cannot stream through a rebinding (non-loopback) Host.
 * A top-level handler keeps the server's callback a statically effect-checked call, not a dynamic one.
 */
// local
/** @param {Pid<AcrObserver__ObsCmd>} engine @param {ws.Wsconn} conn @caps (!io !fs-ro !actors !try) @returns {string} */
function acr_observer__obsWsDispatch(engine, conn) {
  const path = ws.wsconnPath(conn);
  const hdrs = ws.wsconnHeaders(conn);
  const origin = al_map_get_or(hdrs, "origin", "");
  const httpPort = acr_observer__queryEngineHttpPort(engine);
  if ((httpPort < 0n)) {
    ws.acrWsClose(conn, 1011n, "engine unavailable");
    return sym("unavailable");
  } else if (((!(al_equal(path, "/ws"))) ||
    (!(al_truthy(hostHeaderOkP(al_bool(hdrs.has("host")), al_map_get_or(hdrs, "host", ""))))) ||
    (!(al_truthy(allowedOriginP(origin, httpPort)))))) {
    ws.acrWsClose(conn, 1008n, "forbidden host, origin or path");
    return sym("forbidden");
  } else {
    const pusher = spawn(
      (() => {
        return acr_observer__wsPusherLoop(conn, engine);
      }),
      null
    );
    const _mon = monitor(pusher);
    const aref = acr_observer__nextRpcRef();
    if ((al_truthy(acr_observer____acr_rt_pid_alive(engine)) &&
      al_truthy(acr_observer__trySendEngine(engine, AcrObserver__ObsWsAttach(self(), aref, pusher))) &&
      (!(acr_observer__awaitObsReplyOn(engine, aref, 25n, 1500n) === null)))) {
      const sref = acr_observer__nextRpcRef();
      const __xar_t18_tmp762 = acr_observer__rpcJsonOpt(engine, sref, AcrObserver__ObsGetSnapshotJson(self(), sref), 1500n);
      if ((__xar_t18_tmp762 === null)) {
        null;
      } else {
        const snap = __xar_t18_tmp762;
        if (al_truthy(ws.acrWsSendText(conn, snap))) {
          acr_observer__wsRecvLoop(conn, engine, pusher);
        }
      }
    }
    acr_observer__trySendEngine(engine, AcrObserver__ObsWsDetach(pusher));
    acr_observer__trySendWs(pusher, AcrObserver__WsSubStop());
    ws.acrWsClose(conn, 1000n, "bye");
    return sym("ok");
  }
}

/** Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled. */
/** @returns {AcrObserver__ObsOpts} */
function acr_observer__observerDefaultOpts() {
  return acr_observer__makeObsopts(256n, null, "alien-acr", true, 5000n);
}

/** Return the bound HTTP TCP port of a running observer. */
/** @param {AcrObserver__Observer} o @returns {bigint} */
function acr_observer__observerPort(o) {
  return acr_observer__observerHttpPort(o);
}

/** Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled). */
/** @param {AcrObserver__Observer} o @returns {bigint} */
function acr_observer__observerWsPort(o) {
  const __xar_m = o;
  if (isStruct(__xar_m, "AcrObserver__Observer")) {
    const wp = __xar_m.wsPort;
    return wp;
  }
  return null;
}

/** Return the active X-Observer-Token secret (empty string when allow-kill is disabled). */
/** @param {AcrObserver__Observer} o @returns {string} */
function acr_observer__observerKillToken(o) {
  const __xar_m = o;
  if (isStruct(__xar_m, "AcrObserver__Observer")) {
    const tok = __xar_m.killToken;
    return tok;
  }
  return null;
}

/**
 * Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
 * stable router handle itself when no engine answers within 2 s (both reach the current engine).
 */
/** @param {AcrObserver__Observer} o @caps (!io !actors) @returns {Pid<AcrObserver__ObsCmd>} */
function acr_observer__observerPid(o) {
  const router = acr_observer__observerRouter(o);
  if ((!al_truthy(acr_observer____acr_rt_pid_alive(router)))) {
    return router;
  } else {
    const ref = acr_observer__nextRpcRef();
    send(router, AcrObserver__ObsGetEngine(self(), ref));
    const __xar_t18_tmp762 = acr_observer__awaitObsReplyOn(router, ref, 25n, 2000n);
    if ((__xar_t18_tmp762 === null)) {
      return router;
    } else {
      const rep = __xar_t18_tmp762;
      const __xar_m = rep;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsEngineReply")) {
        const e = __xar_m.engine;
        return e;
      }
      return router;
    }
  }
}

/** Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms. */
// local
/** @param {Pid<AcrObserver__ObsCmd>} router @caps (!io !actors !try) @returns {boolean} */
function acr_observer__stopRouter(router) {
  if ((!al_truthy(acr_observer____acr_rt_pid_alive(router)))) {
    return null;
  } else {
    const ref = acr_observer__nextRpcRef();
    if ((!(al_truthy(acr_observer__trySendEngine(router, AcrObserver__ObsRouterStop(self(), ref)))))) {
      return null;
    } else {
      const __xar_t18_tmp762 = acr_observer__awaitObsReplyOn(router, ref, 25n, 6000n);
      if ((__xar_t18_tmp762 === null)) {
        return null;
      } else {
        const rep = __xar_t18_tmp762;
        const __xar_m = rep;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrObserver__ObsAck")) {
          const ok = __xar_m.ok;
          return ok;
        }
        return null;
      }
    }
  }
}

/**
 * Start a supervised observer with explicit kill-token; fails closed on invalid port or empty token when allow-kill is t.
 * The HTTP/WS handlers and the handle hold the stable router, so they keep working across engine restarts.
 */
/** @param {bigint} port @param {AcrObserver__ObsOpts} opts @param {string} killToken @caps (!io !fs-ro !actors !try) @returns {(AcrObserver__Observer | null)} */
function acr_observer__observerStartOptsWithToken(port, opts, killToken) {
  if (((port < 0n) || (port > 65535n))) {
    return null;
  } else if ((al_truthy(acr_observer__obsoptsAllowKill(opts)) && (al_len(killToken) <= 0n))) {
    return null;
  } else {
    const activeToken = (al_truthy(acr_observer__obsoptsAllowKill(opts)) ? killToken : "");
    const startNs = sysTimeNs();
    const me = self();
    const router = spawn(
      (() => {
        return acr_observer__obsRouterEntry(startNs, opts);
      }),
      null
    );
    const eref = acr_observer__nextRpcRef();
    const _ask = acr_observer__trySendEngine(router, AcrObserver__ObsGetEngine(me, eref));
    const eng = acr_observer__awaitObsReplyOpt(eref, 5000n);
    if ((eng === null)) {
      acr_observer__stopRouter(router);
      return null;
    } else {
      const wsSrv = (
        al_truthy(acr_observer__obsoptsWsEnabled(opts))
          ? ws.acrWsServeOpts(
            0n,
            ((conn) => {
              return acr_observer__obsWsDispatch(router, conn);
            }),
            ws.acrWsDefaultOpts()
          )
          : null
      );
      const wport = (() => {
        const __xar_t18_tmp762 = wsSrv;
        if ((__xar_t18_tmp762 === null)) {
          return 0n;
        } else {
          const w = __xar_t18_tmp762;
          return ws.acrWsPort(w);
        }
      })();
      const htmlBody = acr_observer__renderDashboardHtml(opts, wport, activeToken);
      const httpSrv = http.acrHttpStart(
        port,
        ((req) => {
          return acr_observer__obsHttpDispatch(router, opts, activeToken, htmlBody, req);
        }),
        (() => {
          const hopts = new Map([[sym(":read-timeout-ms"), acr_observer__obsoptsReadTimeoutMs(opts)]]);
          return hopts;
        })()
      );
      const __xar_t18_tmp762 = httpSrv;
      if ((__xar_t18_tmp762 === null)) {
        const sref = acr_observer__nextRpcRef();
        {
          const __xar_t18_tmp762_2 = wsSrv;
          if ((__xar_t18_tmp762_2 === null)) {
            null;
          } else {
            const w = __xar_t18_tmp762_2;
            ws.acrWsStop(w);
          }
        }
        acr_observer__trySendEngine(router, AcrObserver__ObsShutdown(me, sref));
        acr_observer__awaitObsReplyOpt(sref, 1500n);
        acr_observer__stopRouter(router);
        return null;
      } else {
        const srv = __xar_t18_tmp762;
        const boundPort = http.acrHttpPort(srv);
        const pref = acr_observer__nextRpcRef();
        send(router, AcrObserver__ObsSetHttpPort(me, pref, boundPort));
        acr_observer__awaitObsReplyOpt(pref, 2000n);
        return acr_observer__makeObserver(router, boundPort, wport, srv, wsSrv, opts, activeToken);
      }
    }
  }
}

/** Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t. */
/** @param {bigint} port @param {AcrObserver__ObsOpts} opts @caps (!io !fs-ro !actors !try) @returns {(AcrObserver__Observer | null)} */
function acr_observer__observerStartOpts(port, opts) {
  if (((port < 0n) || (port > 65535n))) {
    return null;
  } else {
    const tok = (al_truthy(acr_observer__obsoptsAllowKill(opts)) ? acr_observer__generateKillToken() : "");
    return acr_observer__observerStartOptsWithToken(port, opts, tok);
  }
}

/** Start a supervised observer on port (0 for ephemeral) with default fail-closed options. */
/** @param {bigint} port @caps (!io !fs-ro !actors !try) @returns {(AcrObserver__Observer | null)} */
function acr_observer__observerStart(port) {
  return acr_observer__observerStartOpts(port, acr_observer__observerDefaultOpts());
}

/** Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router. */
/** @param {AcrObserver__Observer} o @caps (!io !actors !try) @returns {boolean} */
function acr_observer__observerStop(o) {
  const me = self();
  const wsSrv = acr_observer__observerWsSrv(o);
  const router = acr_observer__observerRouter(o);
  const sref = acr_observer__nextRpcRef();
  http.acrHttpStop(acr_observer__observerHttpSrv(o));
  {
    const __xar_t18_tmp762 = wsSrv;
    if ((__xar_t18_tmp762 === null)) {
      null;
    } else {
      const w = __xar_t18_tmp762;
      ws.acrWsStop(w);
    }
  }
  if ((!al_truthy(acr_observer____acr_rt_pid_alive(router)))) {
    return null;
  } else {
    acr_observer__trySendEngine(router, AcrObserver__ObsShutdown(me, sref));
    acr_observer__awaitObsReplyOn(router, sref, 25n, 1500n);
    return acr_observer__stopRouter(router);
  }
}

/** Send a typed observer request and extract its reply payload, with a per-call fallback. */
// macro
function acr_observer__obsCall(engine, command, args, reply, fallback) {
  return [
    sym("let"),
    [[sym("eng#"), engine], [sym("ref#"), [sym("next-rpc-ref")]]],
    [
      sym("if"),
      [sym("not"), [sym("__acr_rt_pid_alive"), sym("eng#")]],
      [sym("error"), "acr_observer: engine rpc timeout"],
      [
        sym("progn"),
        [sym("send"), sym("eng#"), cons(command, cons([sym("self")], cons(sym("ref#"), args)))],
        [
          sym("match"),
          [sym("await-obs-reply"), sym("eng#"), sym("ref#")],
          [[reply, sym("_"), sym("value#")], sym("value#")],
          [sym("_"), fallback]
        ]
      ]
    ]
  ];
}

/**
 * Register actor target with name, role, and tags; automatically monitors target for DOWN notices.
 * Returns the assigned stable integer process ID.
 */
/** @template M @param {AcrObserver__Observer} o @param {Pid<M>} target @param {string} name @param {string} role @param {readonly string[]} tags @caps (!io !actors) @returns {bigint} */
function acr_observer__observerRegister(o, target, name, role, tags) {
  const router = acr_observer__observerRouter(o);
  if ((!al_truthy(acr_observer____acr_rt_pid_alive(router)))) {
    throw new Error("acr_observer: engine rpc timeout");
  } else {
    const key = al_str(target);
    const proxy = acr_observer__spawnTargetProxy(target, router, key);
    return acr_observer__obsCall(router, acr_observer__obsreg, key(proxy, name, role, tags), acr_observer__obsidreply, 0n);
  }
}

/** Remove actor target from the observer registry and log an unregister event. */
/** @template M @param {AcrObserver__Observer} o @param {Pid<M>} target @caps (!io !actors) @returns {boolean} */
function acr_observer__observerUnregister(o, target) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsunreg, al_str(target)(), acr_observer__obsack, null);
}

/** Record message count delta and optional latency sample (microseconds) for target actor. */
/** @template M @param {AcrObserver__Observer} o @param {Pid<M>} target @param {bigint} msgDelta @param {bigint} latencyUs @caps (!io !actors) @returns {boolean} */
function acr_observer__observerRecordMetric(o, target, msgDelta, latencyUs) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsmetric, al_str(target)(msgDelta, latencyUs), acr_observer__obsack, null);
}

/** Append a custom trace or latency event to the bounded ring buffer, returning its sequence number. */
/** @param {AcrObserver__Observer} o @param {string} kind @param {bigint} pidId @param {string} name @param {string} detail @param {bigint} latencyUs @caps (!io !actors) @returns {bigint} */
function acr_observer__observerRecordEvent(o, kind, pidId, name, detail, latencyUs) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsrecordevent, kind(pidId, name, detail, latencyUs), acr_observer__obsidreply, 0n);
}

/** Return all currently tracked process records ordered by registration ID. */
/** @param {AcrObserver__Observer} o @caps (!io !actors) @returns {readonly AcrObserver__ObsProcess[]} */
function acr_observer__observerProcesses(o) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsgetprocesses, null, acr_observer__obsprocessesreply, null);
}

/** Return the tracked ObsProcess record for target actor, or nil if not registered. */
/** @template M @param {AcrObserver__Observer} o @param {Pid<M>} target @caps (!io !actors) @returns {(AcrObserver__ObsProcess | null)} */
function acr_observer__observerProcessInfo(o, target) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsgetprocessinfo, al_str(target)(), acr_observer__obsprocinforeply, null);
}

/** Return aggregate live/dead/crash/throughput/ring-buffer summary metrics. */
/** @param {AcrObserver__Observer} o @caps (!io !actors) @returns {AcrObserver__ObsSummary} */
function acr_observer__observerSummary(o) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsgetsummary, null, acr_observer__obssummaryreply, acr_observer__makeObssummary(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n));
}

/** Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants. */
/** @param {AcrObserver__Observer} o @caps (!io !actors) @returns {AcrObserver__ObsInternals} */
function acr_observer__observerInternals(o) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsgetinternals, null, acr_observer__obsinternalsreply, acr_observer__makeObsinternals(0n, 0n, 0n, 0n));
}

/**
 * Register or update a supervisor node in the topology tree and monitor its pid.
 * Returns the assigned supervisor ID.
 */
/** @template M @param {AcrObserver__Observer} o @param {Pid<M>} supPid @param {string} name @param {string} strategy @param {bigint} parentId @param {readonly bigint[]} children @param {bigint} restarts @param {string} health @caps (!io !actors) @returns {bigint} */
function acr_observer__observerRegisterSupervisor(o, supPid, name, strategy, parentId, children, restarts, health) {
  const router = acr_observer__observerRouter(o);
  if ((!al_truthy(acr_observer____acr_rt_pid_alive(router)))) {
    throw new Error("acr_observer: engine rpc timeout");
  } else {
    const key = al_str(supPid);
    const proxy = acr_observer__spawnTargetProxy(supPid, router, key);
    return acr_observer__obsCall(router, acr_observer__obsregsup, key(proxy, name, strategy, parentId, children, restarts, health), acr_observer__obsidreply, 0n);
  }
}

/** Remove supervisor node sup-pid from the observer topology registry. */
/** @template M @param {AcrObserver__Observer} o @param {Pid<M>} supPid @caps (!io !actors) @returns {boolean} */
function acr_observer__observerUnregisterSupervisor(o, supPid) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsunregsup, al_str(supPid)(), acr_observer__obsack, null);
}

/** Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer. */
/** @param {AcrObserver__Observer} o @param {bigint} supId @param {string} detail @caps (!io !actors) @returns {boolean} */
function acr_observer__observerRecordRestart(o, supId, detail) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsrecordrestart, supId(detail), acr_observer__obsack, null);
}

/** Return all registered supervisor nodes ordered by supervisor ID. */
/** @param {AcrObserver__Observer} o @caps (!io !actors) @returns {readonly AcrObserver__ObsSupNode[]} */
function acr_observer__observerTree(o) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsgettree, null, acr_observer__obstreereply, null);
}

/** Return the latest retained events from the bounded ring buffer in chronological order. */
/** @param {AcrObserver__Observer} o @caps (!io !actors) @returns {readonly AcrObserver__ObsEvent[]} */
function acr_observer__observerEvents(o) {
  return acr_observer__obsCall(acr_observer__observerRouter(o), acr_observer__obsgetevents, null, acr_observer__obseventsreply, null);
}

