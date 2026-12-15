// [Alien pure view (ts) | 112 fns, 16 structs | 64 effectful]
// effects: spawn=3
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as http from "./acr_http";

import * as ws from "./acr_ws";

import * as sup from "./acr_supervisor";

import { queryparamres, qpmissing, qpfound, qpduplicate, parseNonnegI64, parsePosI64, constTimeEqP, originLoopbackSyntaxP, allowedOriginP, hostHeaderOkP, parseUniqueQueryParam, jsonStr, htmlEscapeStr, jsonEscapeStr, bytesToHex } from "./acr_observer_http";

export namespace acr_observer {
  // export: observer, obsopts, obsprocess, obsevent, obssummary, obssupnode, obsinternals, obscmd, obsreply, wssubcmd, obswsattach, obswsdetach, obsshutdown, obstargetdown, obsack, obsidreply, make-obsopts, obsopts-event-cap, obsopts-allow-kill, obsopts-node-name, obsopts-ws-enabled, obsopts-read-timeout-ms, observer-default-opts, observer-port, observer-ws-port, observer-pid, observer-kill-token, obsprocess-id, obsprocess-pid, obsprocess-name, obsprocess-status, obsprocess-role, obsprocess-tags, obsprocess-msg-count, obsprocess-latency-us, obsprocess-registered-ms, obsprocess-exited-ms, obsprocess-exit-reason, obsevent-seq, obsevent-ts-ms, obsevent-kind, obsevent-pid-id, obsevent-name, obsevent-detail, obsevent-latency-us, obssummary-live, obssummary-dead, obssummary-crashes, obssummary-total-registered, obssummary-total-messages, obssummary-total-events, obssummary-event-count, obssummary-event-cap, obssummary-uptime-ms, obssummary-throughput-per-sec, obssummary-supervisors, obssummary-ws-clients, obssupnode-id, obssupnode-pid, obssupnode-name, obssupnode-strategy, obssupnode-parent-id, obssupnode-children, obssupnode-restarts, obssupnode-health, obsinternals-dead-queue-len, obsinternals-sup-dead-count, obsinternals-sup-dead-queue-len, obsinternals-monitored-count, observer-start, observer-start-opts, observer-start-opts-with-token, observer-stop, observer-register, observer-unregister, observer-record-metric, observer-record-event, observer-processes, observer-process-info, observer-summary, observer-internals, observer-register-supervisor, observer-unregister-supervisor, observer-record-restart, observer-tree, observer-events, obs-json-escape, obs-html-escape

  /**
   * Configuration options for an ACR observer instance.
   * allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
   */
  export interface ObsOpts {
    readonly eventCap: bigint;
    readonly allowKill: boolean;
    readonly nodeName: string;
    readonly wsEnabled: boolean;
    readonly readTimeoutMs: bigint;
  }

  /** Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors. */
  export type ObsPidKey = string;

  /** Control messages sent from the observer engine to a typed per-target watch/kill proxy actor. */
  export type ObsProxyCmd = { tag: "ObsProxyArm"; engine: Pid<ObsCmd> } | { tag: "ObsProxyKill" } | { tag: "ObsProxyStop" };
  export function ObsProxyArm(engine: Pid<ObsCmd>): ObsProxyCmd { return { tag: "ObsProxyArm", engine }; }
  export function ObsProxyKill(): ObsProxyCmd { return { tag: "ObsProxyKill" }; }
  export function ObsProxyStop(): ObsProxyCmd { return { tag: "ObsProxyStop" }; }

  /** One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed. */
  export type ObsProxyAck = { tag: "ObsProxyReady"; proxy: Pid<ObsProxyCmd> };
  export function ObsProxyReady(proxy: Pid<ObsProxyCmd>): ObsProxyAck { return { tag: "ObsProxyReady", proxy }; }

  /** Snapshot record for a tracked actor in the observer registry. */
  export interface ObsProcess {
    readonly id: bigint;
    readonly pid: ObsPidKey;
    readonly name: string;
    readonly status: string;
    readonly role: string;
    readonly tags: readonly string[];
    readonly msgCount: bigint;
    readonly latencyUs: bigint;
    readonly registeredMs: bigint;
    readonly exitedMs: bigint;
    readonly exitReason: string;
  }

  /** Single trace or lifecycle event stored in the bounded ring buffer. */
  export interface ObsEvent {
    readonly seq: bigint;
    readonly tsMs: bigint;
    readonly kind: string;
    readonly pidId: bigint;
    readonly name: string;
    readonly detail: string;
    readonly latencyUs: bigint;
  }

  /** Aggregate runtime telemetry returned by observer-summary and GET /api/summary. */
  export interface ObsSummary {
    readonly live: bigint;
    readonly dead: bigint;
    readonly crashes: bigint;
    readonly totalRegistered: bigint;
    readonly totalMessages: bigint;
    readonly totalEvents: bigint;
    readonly eventCount: bigint;
    readonly eventCap: bigint;
    readonly uptimeMs: bigint;
    readonly throughputPerSec: bigint;
    readonly supervisors: bigint;
    readonly wsClients: bigint;
  }

  /** Tracked supervisor node in the application topology tree. */
  export interface ObsSupNode {
    readonly id: bigint;
    readonly pid: ObsPidKey;
    readonly name: string;
    readonly strategy: string;
    readonly parentId: bigint;
    readonly children: readonly bigint[];
    readonly restarts: bigint;
    readonly health: string;
  }

  /** Internal queue and monitor-table telemetry for verifying bounded memory invariants. */
  export interface ObsInternals {
    readonly deadQueueLen: bigint;
    readonly supDeadCount: bigint;
    readonly supDeadQueueLen: bigint;
    readonly monitoredCount: bigint;
  }

  /**
   * Running observer instance handle returned by observer-start / observer-start-opts. router is the
   * stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
   */
  export interface Observer {
    readonly router: Pid<ObsCmd>;
    readonly httpPort: bigint;
    readonly wsPort: bigint;
    readonly httpSrv: http.Httpserverhandle;
    readonly wsSrv: ws.Wsserver | null;
    readonly opts: ObsOpts;
    readonly killToken: string;
  }

  /** Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap. */
  export interface EventRing {
    readonly cap: bigint;
    readonly nextSeq: bigint;
    readonly slots: ReadonlyMap<bigint, ObsEvent>;
  }

  /** Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue. */
  export interface DeadQueue {
    readonly procs: ReadonlyMap<bigint, ObsProcess>;
    readonly p2id: ReadonlyMap<ObsPidKey, bigint>;
    readonly head: readonly bigint[];
    readonly tail: readonly bigint[];
    readonly count: bigint;
    readonly qLen: bigint;
  }

  /** Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue. */
  export interface SupDeadQueue {
    readonly sups: ReadonlyMap<bigint, ObsSupNode>;
    readonly sp2id: ReadonlyMap<ObsPidKey, bigint>;
    readonly head: readonly bigint[];
    readonly tail: readonly bigint[];
    readonly count: bigint;
    readonly qLen: bigint;
  }

  /** Internal mutable-by-recursion state owned exclusively by the observer engine actor. */
  export interface ObsState {
    readonly startNs: bigint;
    readonly opts: ObsOpts;
    readonly httpPort: bigint;
    readonly myNode: bigint;
    readonly nextId: bigint;
    readonly nextSupId: bigint;
    readonly procs: ReadonlyMap<bigint, ObsProcess>;
    readonly pidToId: ReadonlyMap<ObsPidKey, bigint>;
    readonly monitored: ReadonlyMap<ObsPidKey, Pid<ObsProxyCmd>>;
    readonly deadHead: readonly bigint[];
    readonly deadTail: readonly bigint[];
    readonly deadCount: bigint;
    readonly deadQLen: bigint;
    readonly maxDead: bigint;
    readonly sups: ReadonlyMap<bigint, ObsSupNode>;
    readonly supPidToId: ReadonlyMap<ObsPidKey, bigint>;
    readonly supDeadHead: readonly bigint[];
    readonly supDeadTail: readonly bigint[];
    readonly supDeadCount: bigint;
    readonly supDeadQLen: bigint;
    readonly maxDeadSups: bigint;
    readonly ring: EventRing;
    readonly totalMessages: bigint;
    readonly crashes: bigint;
    readonly wsSubs: ReadonlyMap<ObsPidKey, [Pid<WsSubCmd>, bigint]>;
  }

  /** Messages sent from the observer engine to a per-client WebSocket pusher actor. */
  export type WsSubCmd = { tag: "WsPushJson"; payload: string } | { tag: "WsSubStop" };
  export function WsPushJson(payload: string): WsSubCmd { return { tag: "WsPushJson", payload }; }
  export function WsSubStop(): WsSubCmd { return { tag: "WsSubStop" }; }

  /**
   * Messages accepted by the observer engine actor through its router (each RPC carries a unique
   * correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
   */
  export type ObsCmd = { tag: "ObsSetHttpPort"; replyTo: Pid<ObsReply>; ref: bigint; port: bigint } | { tag: "ObsGetHttpPort"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsReg"; replyTo: Pid<ObsReply>; ref: bigint; target: ObsPidKey; proxy: Pid<ObsProxyCmd>; name: string; role: string; tags: readonly string[] } | { tag: "ObsUnreg"; replyTo: Pid<ObsReply>; ref: bigint; target: ObsPidKey } | { tag: "ObsMetric"; replyTo: Pid<ObsReply>; ref: bigint; target: ObsPidKey; msgDelta: bigint; latencyUs: bigint } | { tag: "ObsRecordEvent"; replyTo: Pid<ObsReply>; ref: bigint; kind: string; pidId: bigint; name: string; detail: string; latencyUs: bigint } | { tag: "ObsGetProcesses"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetProcessInfo"; replyTo: Pid<ObsReply>; ref: bigint; target: ObsPidKey } | { tag: "ObsGetSummary"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetInternals"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsRegSup"; replyTo: Pid<ObsReply>; ref: bigint; supPid: ObsPidKey; proxy: Pid<ObsProxyCmd>; name: string; strategy: string; parentId: bigint; children: readonly bigint[]; restarts: bigint; health: string } | { tag: "ObsUnregSup"; replyTo: Pid<ObsReply>; ref: bigint; supPid: ObsPidKey } | { tag: "ObsRecordRestart"; replyTo: Pid<ObsReply>; ref: bigint; supId: bigint; detail: string } | { tag: "ObsGetTree"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetEvents"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetSnapshotJson"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetSummaryJson"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetProcessesJson"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetTreeJson"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsGetEventsJson"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsKillById"; replyTo: Pid<ObsReply>; ref: bigint; id: bigint; origin: string } | { tag: "ObsWsAttach"; replyTo: Pid<ObsReply>; ref: bigint; sub: Pid<WsSubCmd> } | { tag: "ObsWsAck"; sub: Pid<WsSubCmd> } | { tag: "ObsWsDetach"; sub: Pid<WsSubCmd> } | { tag: "ObsShutdown"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsEngineUp"; engine: Pid<ObsCmd> } | { tag: "ObsPushHttpPort"; port: bigint } | { tag: "ObsTargetDown"; target: ObsPidKey; reason: string } | { tag: "ObsGetEngine"; replyTo: Pid<ObsReply>; ref: bigint } | { tag: "ObsRouterStop"; replyTo: Pid<ObsReply>; ref: bigint };
  export function ObsSetHttpPort(replyTo: Pid<ObsReply>, ref: bigint, port: bigint): ObsCmd { return { tag: "ObsSetHttpPort", replyTo, ref, port }; }
  export function ObsGetHttpPort(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetHttpPort", replyTo, ref }; }
  export function ObsReg(replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey, proxy: Pid<ObsProxyCmd>, name: string, role: string, tags: readonly string[]): ObsCmd { return { tag: "ObsReg", replyTo, ref, target, proxy, name, role, tags }; }
  export function ObsUnreg(replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey): ObsCmd { return { tag: "ObsUnreg", replyTo, ref, target }; }
  export function ObsMetric(replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey, msgDelta: bigint, latencyUs: bigint): ObsCmd { return { tag: "ObsMetric", replyTo, ref, target, msgDelta, latencyUs }; }
  export function ObsRecordEvent(replyTo: Pid<ObsReply>, ref: bigint, kind: string, pidId: bigint, name: string, detail: string, latencyUs: bigint): ObsCmd { return { tag: "ObsRecordEvent", replyTo, ref, kind, pidId, name, detail, latencyUs }; }
  export function ObsGetProcesses(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetProcesses", replyTo, ref }; }
  export function ObsGetProcessInfo(replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey): ObsCmd { return { tag: "ObsGetProcessInfo", replyTo, ref, target }; }
  export function ObsGetSummary(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetSummary", replyTo, ref }; }
  export function ObsGetInternals(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetInternals", replyTo, ref }; }
  export function ObsRegSup(replyTo: Pid<ObsReply>, ref: bigint, supPid: ObsPidKey, proxy: Pid<ObsProxyCmd>, name: string, strategy: string, parentId: bigint, children: readonly bigint[], restarts: bigint, health: string): ObsCmd { return { tag: "ObsRegSup", replyTo, ref, supPid, proxy, name, strategy, parentId, children, restarts, health }; }
  export function ObsUnregSup(replyTo: Pid<ObsReply>, ref: bigint, supPid: ObsPidKey): ObsCmd { return { tag: "ObsUnregSup", replyTo, ref, supPid }; }
  export function ObsRecordRestart(replyTo: Pid<ObsReply>, ref: bigint, supId: bigint, detail: string): ObsCmd { return { tag: "ObsRecordRestart", replyTo, ref, supId, detail }; }
  export function ObsGetTree(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetTree", replyTo, ref }; }
  export function ObsGetEvents(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetEvents", replyTo, ref }; }
  export function ObsGetSnapshotJson(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetSnapshotJson", replyTo, ref }; }
  export function ObsGetSummaryJson(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetSummaryJson", replyTo, ref }; }
  export function ObsGetProcessesJson(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetProcessesJson", replyTo, ref }; }
  export function ObsGetTreeJson(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetTreeJson", replyTo, ref }; }
  export function ObsGetEventsJson(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetEventsJson", replyTo, ref }; }
  export function ObsKillById(replyTo: Pid<ObsReply>, ref: bigint, id: bigint, origin: string): ObsCmd { return { tag: "ObsKillById", replyTo, ref, id, origin }; }
  export function ObsWsAttach(replyTo: Pid<ObsReply>, ref: bigint, sub: Pid<WsSubCmd>): ObsCmd { return { tag: "ObsWsAttach", replyTo, ref, sub }; }
  export function ObsWsAck(sub: Pid<WsSubCmd>): ObsCmd { return { tag: "ObsWsAck", sub }; }
  export function ObsWsDetach(sub: Pid<WsSubCmd>): ObsCmd { return { tag: "ObsWsDetach", sub }; }
  export function ObsShutdown(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsShutdown", replyTo, ref }; }
  export function ObsEngineUp(engine: Pid<ObsCmd>): ObsCmd { return { tag: "ObsEngineUp", engine }; }
  export function ObsPushHttpPort(port: bigint): ObsCmd { return { tag: "ObsPushHttpPort", port }; }
  export function ObsTargetDown(target: ObsPidKey, reason: string): ObsCmd { return { tag: "ObsTargetDown", target, reason }; }
  export function ObsGetEngine(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsGetEngine", replyTo, ref }; }
  export function ObsRouterStop(replyTo: Pid<ObsReply>, ref: bigint): ObsCmd { return { tag: "ObsRouterStop", replyTo, ref }; }

  /** Correlated replies sent back from the observer engine actor to callers. */
  export type ObsReply = { tag: "ObsAck"; ref: bigint; ok: boolean } | { tag: "ObsIdReply"; ref: bigint; id: bigint } | { tag: "ObsProcessesReply"; ref: bigint; procs: readonly ObsProcess[] } | { tag: "ObsProcInfoReply"; ref: bigint; proc: ObsProcess | null } | { tag: "ObsSummaryReply"; ref: bigint; summary: ObsSummary } | { tag: "ObsInternalsReply"; ref: bigint; internals: ObsInternals } | { tag: "ObsTreeReply"; ref: bigint; nodes: readonly ObsSupNode[] } | { tag: "ObsEventsReply"; ref: bigint; events: readonly ObsEvent[] } | { tag: "ObsJsonReply"; ref: bigint; json: string } | { tag: "ObsKillReply"; ref: bigint; status: bigint; json: string } | { tag: "ObsEngineReply"; ref: bigint; engine: Pid<ObsCmd> };
  export function ObsAck(ref: bigint, ok: boolean): ObsReply { return { tag: "ObsAck", ref, ok }; }
  export function ObsIdReply(ref: bigint, id: bigint): ObsReply { return { tag: "ObsIdReply", ref, id }; }
  export function ObsProcessesReply(ref: bigint, procs: readonly ObsProcess[]): ObsReply { return { tag: "ObsProcessesReply", ref, procs }; }
  export function ObsProcInfoReply(ref: bigint, proc: ObsProcess | null): ObsReply { return { tag: "ObsProcInfoReply", ref, proc }; }
  export function ObsSummaryReply(ref: bigint, summary: ObsSummary): ObsReply { return { tag: "ObsSummaryReply", ref, summary }; }
  export function ObsInternalsReply(ref: bigint, internals: ObsInternals): ObsReply { return { tag: "ObsInternalsReply", ref, internals }; }
  export function ObsTreeReply(ref: bigint, nodes: readonly ObsSupNode[]): ObsReply { return { tag: "ObsTreeReply", ref, nodes }; }
  export function ObsEventsReply(ref: bigint, events: readonly ObsEvent[]): ObsReply { return { tag: "ObsEventsReply", ref, events }; }
  export function ObsJsonReply(ref: bigint, json: string): ObsReply { return { tag: "ObsJsonReply", ref, json }; }
  export function ObsKillReply(ref: bigint, status: bigint, json: string): ObsReply { return { tag: "ObsKillReply", ref, status, json }; }
  export function ObsEngineReply(ref: bigint, engine: Pid<ObsCmd>): ObsReply { return { tag: "ObsEngineReply", ref, engine }; }

  /** Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings. */
  export function obsJsonEscape(s: string): string {
    return jsonEscapeStr(s);
  }

  /** Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection. */
  export function obsHtmlEscape(s: string): string {
    return htmlEscapeStr(s);
  }

  /** Join a list of strings with separator sep using O(n) tail recursion. */
  // local
  function joinStrLoop(xs: readonly string[], sep: string, first: boolean, acc: readonly string[]): string {
    if ((xs === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const nextAcc = (al_truthy(first) ? cons(head(xs), acc) : cons(head(xs), cons(sep, acc)));
      return joinStrLoop(tail(xs), sep, null, nextAcc);
    }
  }

  /** Join string list xs with separator sep. */
  // local
  function joinStr(xs: readonly string[], sep: string): string {
    return joinStrLoop(xs, sep, true, null);
  }

  /** Format a symbol or fallback exit reason as a lowercase string. */
  // local
  function reasonToStr(r: string): string {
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
  /** @caps !io */
  function elapsedMs(startNs: bigint): bigint {
    const d = al_div((sysTimeNs() - startNs), 1000000n);
    if ((d < 0n)) {
      return 0n;
    } else {
      return d;
    }
  }

  /** Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy). */
  // local
  /** @caps !fs-ro */
  function generateKillToken(): string {
    const raw = ws.acrWsRandBytes(16n);
    return bytesToHex(raw);
  }

  /** Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format. */
  // local
  function parsePidParts(s: ObsPidKey): [bigint, bigint] {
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
  function makeEmptyRing(cap: bigint): EventRing {
    return makeEventring(((cap < 1n) ? 1n : cap), 1n, new Map());
  }

  /** Push a new event into ring, overwriting the oldest slot once capacity is reached. */
  // local
  function ringPush(ring: EventRing, tsMs: bigint, kind: string, pidId: bigint, name: string, detail: string, latencyUs: bigint): [EventRing, ObsEvent] {
    const cap = eventringCap(ring);
    const seq = eventringNextSeq(ring);
    const slot = al_mod(al_wrap((seq - 1n)), cap);
    const ev = makeObsevent(seq, tsMs, kind, pidId, name, detail, latencyUs);
    const newSlots = mapPut(eventringSlots(ring), slot, ev);
    return cons(makeEventring(cap, al_wrap((seq + 1n)), newSlots), ev);
  }

  /** Collect retained ring events from seq cur up to end-seq in chronological order. */
  // local
  function ringCollectLoop(slots: ReadonlyMap<bigint, ObsEvent>, cap: bigint, cur: bigint, endSeq: bigint, acc: readonly ObsEvent[]): readonly ObsEvent[] {
    if ((cur > endSeq)) {
      return reverse(acc);
    } else {
      const slot = al_mod(al_wrap((cur - 1n)), cap);
      if (slots.has(slot)) {
        return ringCollectLoop(slots, cap, al_wrap((cur + 1n)), endSeq, cons((slots.get(slot) ?? null), acc));
      } else {
        return ringCollectLoop(slots, cap, al_wrap((cur + 1n)), endSeq, acc);
      }
    }
  }

  /** Return all retained events in chronological order (oldest retained to newest). */
  // local
  function ringToList(ring: EventRing): readonly ObsEvent[] {
    const cap = eventringCap(ring);
    const total = al_wrap((eventringNextSeq(ring) - 1n));
    const cnt = ((total < cap) ? total : cap);
    const startSeq = al_wrap((al_wrap((total - cnt)) + 1n));
    if ((cnt <= 0n)) {
      return null;
    } else {
      return ringCollectLoop(eventringSlots(ring), cap, startSeq, total, null);
    }
  }

  /** Return the current number of events stored in ring (<= cap). */
  // local
  function ringCount(ring: EventRing): bigint {
    const total = al_wrap((eventringNextSeq(ring) - 1n));
    const cap = eventringCap(ring);
    if ((total < cap)) {
      return total;
    } else {
      return cap;
    }
  }

  /** Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order. */
  // local
  function filterLiveDeadIds(procs: ReadonlyMap<bigint, ObsProcess>, xs: readonly bigint[], acc: readonly bigint[], cnt: bigint): [readonly bigint[], bigint] {
    if ((xs === null)) {
      return cons(reverse(acc), cnt);
    } else {
      const id = head(xs);
      if ((procs.has(id) && (!(al_eq(obsprocessStatus((procs.get(id) ?? null)), sym("alive")))))) {
        return filterLiveDeadIds(procs, tail(xs), cons(id, acc), al_wrap((cnt + 1n)));
      } else {
        return filterLiveDeadIds(procs, tail(xs), acc, cnt);
      }
    }
  }

  /** Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0. */
  // local
  function compactDeadQueue(procs: ReadonlyMap<bigint, ObsProcess>, p2id: ReadonlyMap<ObsPidKey, bigint>, head_2: readonly bigint[], tail_2: readonly bigint[], cnt: bigint, qLen: bigint, maxDead: bigint): DeadQueue {
    if ((cnt <= 0n)) {
      return makeDeadqueue(procs, p2id, null, null, 0n, 0n);
    } else if ((qLen <= al_wrap((2n * maxDead)))) {
      return makeDeadqueue(procs, p2id, head_2, tail_2, cnt, qLen);
    } else {
      const ordered = append(head_2, reverse(tail_2));
      const kept = filterLiveDeadIds(procs, ordered, null, 0n);
      return makeDeadqueue(procs, p2id, kept[0], null, kept[1], kept[1]);
    }
  }

  /** Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact. */
  // local
  function evictDeadLoop(procs: ReadonlyMap<bigint, ObsProcess>, p2id: ReadonlyMap<ObsPidKey, bigint>, head_2: readonly bigint[], tail_2: readonly bigint[], cnt: bigint, qLen: bigint, maxDead: bigint): DeadQueue {
    if ((cnt <= maxDead)) {
      return compactDeadQueue(procs, p2id, head_2, tail_2, cnt, qLen, maxDead);
    } else if ((!(head_2 === null))) {
      const id = head(head_2);
      const rest = tail(head_2);
      const q1 = ((qLen > 0n) ? al_wrap((qLen - 1n)) : 0n);
      if ((procs.has(id) && (!(al_eq(obsprocessStatus((procs.get(id) ?? null)), sym("alive")))))) {
        const p = (procs.get(id) ?? null);
        const pid = obsprocessPid(p);
        const procs1 = mapDel(procs, id);
        const p2id1 = ((p2id.has(pid) && ((p2id.get(pid) ?? null) === id)) ? mapDel(p2id, pid) : p2id);
        return evictDeadLoop(procs1, p2id1, rest, tail_2, al_wrap((cnt - 1n)), q1, maxDead);
      } else {
        return evictDeadLoop(procs, p2id, rest, tail_2, cnt, q1, maxDead);
      }
    } else if ((!(tail_2 === null))) {
      return evictDeadLoop(procs, p2id, reverse(tail_2), null, cnt, qLen, maxDead);
    } else {
      return makeDeadqueue(procs, p2id, null, null, 0n, 0n);
    }
  }

  /** Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order. */
  // local
  function filterLiveDeadSupIds(sups: ReadonlyMap<bigint, ObsSupNode>, xs: readonly bigint[], acc: readonly bigint[], cnt: bigint): [readonly bigint[], bigint] {
    if ((xs === null)) {
      return cons(reverse(acc), cnt);
    } else {
      const sid = head(xs);
      if ((sups.has(sid) && al_equal(obssupnodeHealth((sups.get(sid) ?? null)), "dead"))) {
        return filterLiveDeadSupIds(sups, tail(xs), cons(sid, acc), al_wrap((cnt + 1n)));
      } else {
        return filterLiveDeadSupIds(sups, tail(xs), acc, cnt);
      }
    }
  }

  /** Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0. */
  // local
  function compactDeadSupQueue(sups: ReadonlyMap<bigint, ObsSupNode>, sp2id: ReadonlyMap<ObsPidKey, bigint>, head_2: readonly bigint[], tail_2: readonly bigint[], cnt: bigint, qLen: bigint, maxDead: bigint): SupDeadQueue {
    if ((cnt <= 0n)) {
      return makeSupdeadqueue(sups, sp2id, null, null, 0n, 0n);
    } else if ((qLen <= al_wrap((2n * maxDead)))) {
      return makeSupdeadqueue(sups, sp2id, head_2, tail_2, cnt, qLen);
    } else {
      const ordered = append(head_2, reverse(tail_2));
      const kept = filterLiveDeadSupIds(sups, ordered, null, 0n);
      return makeSupdeadqueue(sups, sp2id, kept[0], null, kept[1], kept[1]);
    }
  }

  /** Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups. */
  // local
  function evictDeadSupsLoop(sups: ReadonlyMap<bigint, ObsSupNode>, sp2id: ReadonlyMap<ObsPidKey, bigint>, head_2: readonly bigint[], tail_2: readonly bigint[], cnt: bigint, qLen: bigint, maxDead: bigint): SupDeadQueue {
    if ((cnt <= maxDead)) {
      return compactDeadSupQueue(sups, sp2id, head_2, tail_2, cnt, qLen, maxDead);
    } else if ((!(head_2 === null))) {
      const sid = head(head_2);
      const rest = tail(head_2);
      const q1 = ((qLen > 0n) ? al_wrap((qLen - 1n)) : 0n);
      if ((sups.has(sid) && al_equal(obssupnodeHealth((sups.get(sid) ?? null)), "dead"))) {
        const sn = (sups.get(sid) ?? null);
        const spid = obssupnodePid(sn);
        const sups1 = mapDel(sups, sid);
        const sp2id1 = ((sp2id.has(spid) && ((sp2id.get(spid) ?? null) === sid)) ? mapDel(sp2id, spid) : sp2id);
        return evictDeadSupsLoop(sups1, sp2id1, rest, tail_2, al_wrap((cnt - 1n)), q1, maxDead);
      } else {
        return evictDeadSupsLoop(sups, sp2id, rest, tail_2, cnt, q1, maxDead);
      }
    } else if ((!(tail_2 === null))) {
      return evictDeadSupsLoop(sups, sp2id, reverse(tail_2), null, cnt, qLen, maxDead);
    } else {
      return makeSupdeadqueue(sups, sp2id, null, null, 0n, 0n);
    }
  }

  /** Split a list of i64 keys into two halves for tail-recursive merge sort. */
  // local
  function splitI64List(xs: readonly bigint[], a: readonly bigint[], b: readonly bigint[]): [readonly bigint[], readonly bigint[]] {
    if ((xs === null)) {
      return cons(a, b);
    } else {
      return splitI64List(tail(xs), b, cons(head(xs), a));
    }
  }

  /** Merge two ascending lists of i64 into ascending order using tail recursion. */
  // local
  function mergeI64Lists(a: readonly bigint[], b: readonly bigint[], acc: readonly bigint[]): readonly bigint[] {
    if ((a === null)) {
      return append(reverse(acc), b);
    } else if ((b === null)) {
      return append(reverse(acc), a);
    } else if ((head(a) <= head(b))) {
      return mergeI64Lists(tail(a), b, cons(head(a), acc));
    } else {
      return mergeI64Lists(a, tail(b), cons(head(b), acc));
    }
  }

  /** Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn. */
  // local
  function sortI64List(xs: readonly bigint[]): readonly bigint[] {
    if (((xs === null) || (tail(xs) === null))) {
      return xs;
    } else {
      const halves = splitI64List(xs, null, null);
      return mergeI64Lists(sortI64List(halves[0]), sortI64List(halves[1]), null);
    }
  }

  /** Collect processes for sorted ascending IDs from procs map. */
  // local
  function collectProcsByIds(procs: ReadonlyMap<bigint, ObsProcess>, ids: readonly bigint[], acc: readonly ObsProcess[]): readonly ObsProcess[] {
    if ((ids === null)) {
      return reverse(acc);
    } else if (procs.has(head(ids))) {
      return collectProcsByIds(procs, tail(ids), cons((procs.get(head(ids)) ?? null), acc));
    } else {
      return collectProcsByIds(procs, tail(ids), acc);
    }
  }

  /** Return all tracked processes ordered by registration ID. */
  // local
  function stateProcesses(st: ObsState): readonly ObsProcess[] {
    const procs = obsstateProcs(st);
    return collectProcsByIds(procs, sortI64List(mapKeys(procs)), null);
  }

  /** Collect supervisor nodes for sorted ascending IDs from sups map. */
  // local
  function collectSupsByIds(sups: ReadonlyMap<bigint, ObsSupNode>, ids: readonly bigint[], acc: readonly ObsSupNode[]): readonly ObsSupNode[] {
    if ((ids === null)) {
      return reverse(acc);
    } else if (sups.has(head(ids))) {
      return collectSupsByIds(sups, tail(ids), cons((sups.get(head(ids)) ?? null), acc));
    } else {
      return collectSupsByIds(sups, tail(ids), acc);
    }
  }

  /** Return all tracked supervisor nodes ordered by registration ID. */
  // local
  function stateSupervisors(st: ObsState): readonly ObsSupNode[] {
    const sups = obsstateSups(st);
    return collectSupsByIds(sups, sortI64List(mapKeys(sups)), null);
  }

  /** Count live and dead processes in procs list as (live . dead). */
  // local
  function countStatusLoop(ps: readonly ObsProcess[], live: bigint, dead: bigint): [bigint, bigint] {
    if ((ps === null)) {
      return cons(live, dead);
    } else if (al_eq(obsprocessStatus(head(ps)), sym("alive"))) {
      return countStatusLoop(tail(ps), al_wrap((live + 1n)), dead);
    } else {
      return countStatusLoop(tail(ps), live, al_wrap((dead + 1n)));
    }
  }

  /** Compute an ObsSummary snapshot from current engine state and monotonic elapsed time. */
  // local
  function computeSummary(st: ObsState, nowMs: bigint): ObsSummary {
    const ps = stateProcesses(st);
    const ld = countStatusLoop(ps, 0n, 0n);
    const live = ld[0];
    const dead = ld[1];
    const ring = obsstateRing(st);
    const totalEv = al_wrap((eventringNextSeq(ring) - 1n));
    const evCnt = ringCount(ring);
    const evCap = eventringCap(ring);
    const totalMsgs = obsstateTotalMessages(st);
    const tput = ((nowMs > 0n) ? al_div((totalMsgs * 1000n), nowMs) : 0n);
    const supCnt = al_len(obsstateSups(st));
    const wsCnt = al_len(obsstateWsSubs(st));
    return makeObssummary(
      live,
      dead,
      obsstateCrashes(st),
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
  function jsonStrListLoop(xs: readonly string[], acc: readonly string[]): string {
    if ((xs === null)) {
      return ("[" + joinStr(reverse(acc), ",") + "]");
    } else {
      return jsonStrListLoop(tail(xs), cons(jsonStr(head(xs)), acc));
    }
  }

  /** Build static JSON field prefixes; values must already be JSON-encoded expressions. */
  // macro
  export function obsJsonObject(...fields: readonly unknown[]): unknown {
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
  function summaryToJson(s: ObsSummary, nodeName: string, allowKill: boolean): string {
    return obsJsonObject("node"(jsonStr(nodeName)), "live"(al_str(obssummaryLive(s))), "dead"(al_str(obssummaryDead(s))), "crashes"(al_str(obssummaryCrashes(s))), "total_registered"(al_str(obssummaryTotalRegistered(s))), "total_messages"(al_str(obssummaryTotalMessages(s))), "total_events"(al_str(obssummaryTotalEvents(s))), "event_count"(al_str(obssummaryEventCount(s))), "event_cap"(al_str(obssummaryEventCap(s))), "uptime_ms"(al_str(obssummaryUptimeMs(s))), "throughput_per_sec"(al_str(obssummaryThroughputPerSec(s))), "supervisors"(al_str(obssummarySupervisors(s))), "ws_clients"(al_str(obssummaryWsClients(s))), "allow_kill"((al_truthy(allowKill) ? "true" : "false")));
  }

  /** Serialize one ObsProcess record into a JSON object string with live uptime calculation. */
  // local
  function processToJson(p: ObsProcess, nowMs: bigint): string {
    const aliveP = al_eq(obsprocessStatus(p), sym("alive"));
    const endMs = (al_truthy(aliveP) ? nowMs : obsprocessExitedMs(p));
    const up0 = al_wrap((endMs - obsprocessRegisteredMs(p)));
    const upMs = ((up0 < 0n) ? 0n : up0);
    return obsJsonObject("id"(al_str(obsprocessId(p))), "pid"(jsonStr(("pid#" + al_str(obsprocessId(p))))), "name"(jsonStr(obsprocessName(p))), "status"(jsonStr((al_truthy(aliveP) ? "alive" : "dead"))), "role"(jsonStr(obsprocessRole(p))), "tags"(jsonStrListLoop(obsprocessTags(p), null)), "msg_count"(al_str(obsprocessMsgCount(p))), "latency_us"(al_str(obsprocessLatencyUs(p))), "uptime_ms"(al_str(upMs)), "registered_ms"(al_str(obsprocessRegisteredMs(p))), "exited_ms"(al_str(obsprocessExitedMs(p))), "exit_reason"(jsonStr(obsprocessExitReason(p))));
  }

  /** Serialize a list of ObsProcess records into a JSON array string. */
  // local
  function processesToJsonLoop(ps: readonly ObsProcess[], nowMs: bigint, acc: readonly string[]): string {
    if ((ps === null)) {
      return ("[" + joinStr(reverse(acc), ",") + "]");
    } else {
      return processesToJsonLoop(tail(ps), nowMs, cons(processToJson(head(ps), nowMs), acc));
    }
  }

  /** Serialize one ObsEvent record into a JSON object string. */
  // local
  function eventToJson(ev: ObsEvent): string {
    return obsJsonObject("seq"(al_str(obseventSeq(ev))), "ts_ms"(al_str(obseventTsMs(ev))), "kind"(jsonStr(obseventKind(ev))), "pid_id"(al_str(obseventPidId(ev))), "name"(jsonStr(obseventName(ev))), "detail"(jsonStr(obseventDetail(ev))), "latency_us"(al_str(obseventLatencyUs(ev))));
  }

  /** Serialize a list of ObsEvent records into a JSON array string. */
  // local
  function eventsToJsonLoop(evs: readonly ObsEvent[], acc: readonly string[]): string {
    if ((evs === null)) {
      return ("[" + joinStr(reverse(acc), ",") + "]");
    } else {
      return eventsToJsonLoop(tail(evs), cons(eventToJson(head(evs)), acc));
    }
  }

  /** Serialize child process references for a supervisor node as JSON objects. */
  // local
  function supChildProcsJson(childIds: readonly bigint[], procs: ReadonlyMap<bigint, ObsProcess>, acc: readonly string[]): string {
    if ((childIds === null)) {
      return ("[" + joinStr(reverse(acc), ",") + "]");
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
                jsonStr(obsprocessName(p)),
                ",\"status\":",
                jsonStr((al_eq(obsprocessStatus(p), sym("alive")) ? "alive" : "dead")),
                ",\"role\":",
                jsonStr(obsprocessRole(p)),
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
      return supChildProcsJson(tail(childIds), procs, cons(item, acc));
    }
  }

  /** Filter supervisor nodes whose parent-id equals target-parent. */
  // local
  function filterChildSups(nodes: readonly ObsSupNode[], targetParent: bigint, acc: readonly ObsSupNode[]): readonly ObsSupNode[] {
    if ((nodes === null)) {
      return reverse(acc);
    } else {
      const n = head(nodes);
      if ((obssupnodeParentId(n) === targetParent)) {
        return filterChildSups(tail(nodes), targetParent, cons(n, acc));
      } else {
        return filterChildSups(tail(nodes), targetParent, acc);
      }
    }
  }

  /** Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety). */
  // local
  function supNodeToJson(node: ObsSupNode, allSups: readonly ObsSupNode[], procs: ReadonlyMap<bigint, ObsProcess>, depth: bigint): string {
    const subSups = ((depth <= 0n) ? null : filterChildSups(allSups, obssupnodeId(node), null));
    const subJson = supListToJson(subSups, allSups, procs, al_wrap((depth - 1n)), null);
    return bytesConcat(
      [
        "{\"id\":",
        al_str(obssupnodeId(node)),
        ",\"pid\":",
        jsonStr(("sup#" + al_str(obssupnodeId(node)))),
        ",\"name\":",
        jsonStr(obssupnodeName(node)),
        ",\"strategy\":",
        jsonStr(obssupnodeStrategy(node)),
        ",\"parent_id\":",
        al_str(obssupnodeParentId(node)),
        ",\"restarts\":",
        al_str(obssupnodeRestarts(node)),
        ",\"health\":",
        jsonStr(obssupnodeHealth(node)),
        ",\"children\":",
        supChildProcsJson(obssupnodeChildren(node), procs, null),
        ",\"sub_supervisors\":",
        subJson,
        "}"
      ]
    );
  }

  /** Serialize a list of supervisor nodes into a JSON array string. */
  // local
  function supListToJson(nodes: readonly ObsSupNode[], allSups: readonly ObsSupNode[], procs: ReadonlyMap<bigint, ObsProcess>, depth: bigint, acc: readonly string[]): string {
    if ((nodes === null)) {
      return ("[" + joinStr(reverse(acc), ",") + "]");
    } else {
      return supListToJson(tail(nodes), allSups, procs, depth, cons(supNodeToJson(head(nodes), allSups, procs, depth), acc));
    }
  }

  /** Serialize the full supervisor topology starting from root supervisors (parent-id == 0). */
  // local
  function treeToJson(st: ObsState): string {
    const allSups = stateSupervisors(st);
    const roots = filterChildSups(allSups, 0n, null);
    return supListToJson(roots, allSups, obsstateProcs(st), 16n, null);
  }

  /** Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh. */
  // local
  function snapshotToJson(st: ObsState, nowMs: bigint): string {
    const opts = obsstateOpts(st);
    const sum_2 = computeSummary(st, nowMs);
    const ps = stateProcesses(st);
    const evs = ringToList(obsstateRing(st));
    return bytesConcat(
      [
        "{\"type\":\"snapshot\",\"summary\":",
        summaryToJson(sum_2, obsoptsNodeName(opts), obsoptsAllowKill(opts)),
        ",\"processes\":",
        processesToJsonLoop(ps, nowMs, null),
        ",\"tree\":",
        treeToJson(st),
        ",\"events\":",
        eventsToJsonLoop(evs, null),
        "}"
      ]
    );
  }

  /** Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine. */
  // local
  /** @caps (!actors !try) */
  function trySendWs(sub: Pid<WsSubCmd>, msg: WsSubCmd): boolean {
    const r = xaTry(
      ((): boolean => {
        send(sub, msg);
        return true;
      })
    );
    return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
  }

  /** Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine. */
  // local
  /** @caps (!actors !try) */
  function trySendReply(replyTo: Pid<ObsReply>, rep: ObsReply): boolean {
    const r = xaTry(
      ((): boolean => {
        send(replyTo, rep);
        return true;
      })
    );
    return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
  }

  /** Safely send a command to the observer engine actor, returning nil if send raises. */
  // local
  /** @caps (!actors !try) */
  function trySendEngine(engine: Pid<ObsCmd>, cmd: ObsCmd): boolean {
    const r = xaTry(
      ((): boolean => {
        send(engine, cmd);
        return true;
      })
    );
    return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
  }

  /** Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends. */
  // local
  /** @caps (!actors !try) */
  function wsBroadcastLoop(keys: readonly ObsPidKey[], subs: ReadonlyMap<ObsPidKey, [Pid<WsSubCmd>, bigint]>, payload: string): ReadonlyMap<ObsPidKey, [Pid<WsSubCmd>, bigint]> {
    if ((keys === null)) {
      return subs;
    } else {
      const k = head(keys);
      if ((!subs.has(k))) {
        return wsBroadcastLoop(tail(keys), subs, payload);
      } else {
        const ent = (subs.get(k) ?? null);
        const sub = head(ent);
        const inflight = tail(ent);
        if ((inflight >= 64n)) {
          return wsBroadcastLoop(tail(keys), subs, payload);
        } else if (al_truthy(trySendWs(sub, WsPushJson(payload)))) {
          return wsBroadcastLoop(tail(keys), mapPut(subs, k, cons(sub, al_wrap((inflight + 1n)))), payload);
        } else {
          return wsBroadcastLoop(tail(keys), mapDel(subs, k), payload);
        }
      }
    }
  }

  /** Broadcast a newly recorded event to all WS clients, returning the updated subscriber map. */
  // local
  /** @caps (!actors !try) */
  function broadcastEvent(st: ObsState, ev: ObsEvent): ObsState {
    const subs = obsstateWsSubs(st);
    if ((al_len(subs) === 0n)) {
      return st;
    } else {
      const subs1 = wsBroadcastLoop(mapKeys(subs), subs, ("{\"type\":\"event\",\"event\":" + eventToJson(ev) + "}"));
      return obsstateWithWsSubs(st, subs1);
    }
  }

  /** Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown. */
  // local
  /** @caps (!actors !try) */
  function wsStopAllLoop(keys: readonly ObsPidKey[], subs: ReadonlyMap<ObsPidKey, [Pid<WsSubCmd>, bigint]>): boolean {
    if ((keys === null)) {
      return true;
    } else {
      if (subs.has(head(keys))) {
        trySendWs(head((subs.get(head(keys)) ?? null)), WsSubStop());
      }
      return wsStopAllLoop(tail(keys), subs);
    }
  }

  /** Safely send a control message to a per-target watch/kill proxy actor without crashing the engine. */
  // local
  /** @caps (!actors !try) */
  function trySendProxy(px: Pid<ObsProxyCmd>, cmd: ObsProxyCmd): boolean {
    const r = xaTry(
      ((): boolean => {
        send(px, cmd);
        return true;
      })
    );
    return (vecp(r) && al_eq(al_at(r, 0n), sym("ok")));
  }

  /** Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request. */
  // local
  /** @caps !actors */
  function obsProxyArmed<M>(target: Pid<M>, engine: Pid<ObsCmd>, key: ObsPidKey, mref: bigint): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsProxyKill")) {
      sup.exitActor(target, sym("kill"));
      return obsProxyArmed(target, engine, key, mref);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsProxyStop")) {
      if ((mref > 0n)) {
        __acr_rt_demonitor(mref);
      }
      return sym("stopped");
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if ((al_equal(p, target) && symbolp(reason))) {
        send(engine, ObsTargetDown(key, reason));
        return sym("target-down");
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("exit")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if ((al_equal(p, target) && symbolp(reason))) {
        send(engine, ObsTargetDown(key, reason));
        return sym("target-down");
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym(":down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
      const _ref = head(tail(__xar_msg));
      const p = head(tail(tail(__xar_msg)));
      const reason = head(tail(tail(tail(__xar_msg))));
      if ((al_equal(p, target) && symbolp(reason))) {
        send(engine, ObsTargetDown(key, reason));
        return sym("target-down");
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, engine)) {
        if ((mref > 0n)) {
          __acr_rt_demonitor(mref);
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
  /** @caps !actors */
  function spawnTargetProxy<M>(target: Pid<M>, router: Pid<ObsCmd>, key: ObsPidKey): Pid<ObsProxyCmd> {
    const caller: Pid<ObsProxyAck> = self();
    const px: Pid<ObsProxyCmd> = spawn(
      ((): string => {
        const mr = monitor(target);
        monitor(router);
        send(caller, ObsProxyReady(self()));
        const mref = (numberp(mr) ? al_wrap((mr + 0n)) : 0n);
        const __xar_msg = recv(); // recv-match
        if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsProxyArm")) {
          const engine = __xar_msg.engine;
          monitor(engine);
          return obsProxyArmed(target, engine, key, mref);
        }
        if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsProxyStop")) {
          if ((mref > 0n)) {
            __acr_rt_demonitor(mref);
          }
          return sym("stopped");
        }
        if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
          const p = head(tail(__xar_msg));
          if (al_equal(p, router)) {
            if ((mref > 0n)) {
              __acr_rt_demonitor(mref);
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
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsProxyReady")) {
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
  /** @caps !actors */
  function __acr_rt_demonitor(ref: bigint): boolean {
    const _s = self();
    if (al_truthy(pidp(_s))) {
      return al_bool((ref >= 0n));
    } else {
      return null;
    }
  }

  /** Return t iff target is still referenced by processes, supervisors, or active WS subscribers. */
  // local
  function targetStillTrackedP(st: ObsState, target: ObsPidKey): boolean {
    return (
      al_bool(obsstatePidToId(st).has(target)) ||
      (al_bool(obsstateSupPidToId(st).has(target)) || al_bool(obsstateWsSubs(st).has(target)))
    );
  }

  /** Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring. */
  // local
  /** @caps (!actors !try) */
  function ensureMonitored(mon: ReadonlyMap<ObsPidKey, Pid<ObsProxyCmd>>, target: ObsPidKey, proxy: Pid<ObsProxyCmd>, engine: Pid<ObsCmd>): ReadonlyMap<ObsPidKey, Pid<ObsProxyCmd>> {
    if (mon.has(target)) {
      trySendProxy(proxy, ObsProxyStop());
      return mon;
    } else {
      trySendProxy(proxy, ObsProxyArm(engine));
      return mapPut(mon, target, proxy);
    }
  }

  /** Release the watch proxy for target cleanly (stops the proxy and removes its map entry). */
  // local
  /** @caps (!actors !try) */
  function unwatchTarget(mon: ReadonlyMap<ObsPidKey, Pid<ObsProxyCmd>>, target: ObsPidKey): ReadonlyMap<ObsPidKey, Pid<ObsProxyCmd>> {
    if ((!mon.has(target))) {
      return mon;
    } else {
      trySendProxy((mon.get(target) ?? null), ObsProxyStop());
      return mapDel(mon, target);
    }
  }

  /** Stop all active watch proxies on observer engine shutdown. */
  // local
  /** @caps (!actors !try) */
  function unwatchAllLoop(ks: readonly ObsPidKey[], mon: ReadonlyMap<ObsPidKey, Pid<ObsProxyCmd>>): boolean {
    if ((ks === null)) {
      return true;
    } else {
      if (mon.has(head(ks))) {
        trySendProxy((mon.get(head(ks)) ?? null), ObsProxyStop());
      }
      return unwatchAllLoop(tail(ks), mon);
    }
  }

  /** Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs. */
  // local
  /** @caps (!io !actors !try) */
  function handleDownNotice(st: ObsState, deadPid: ObsPidKey, reason: string): ObsState {
    const nowMs = elapsedMs(obsstateStartNs(st));
    const rstr = reasonToStr(reason);
    const isCrash = (al_bool((!(al_eq(reason, sym("normal"))))) && al_bool((!(al_eq(reason, sym("shutdown"))))));
    const mon0 = obsstateMonitored(st);
    const mon1 = unwatchTarget(mon0, deadPid);
    const subs0 = obsstateWsSubs(st);
    const subs1 = (subs0.has(deadPid) ? mapDel(subs0, deadPid) : subs0);
    const st0 = obsstateWithMonitored(obsstateWithWsSubs(st, subs1), mon1);
    const p2id = obsstatePidToId(st0);
    const procs0 = obsstateProcs(st0);
    const st1 = (
      p2id.has(deadPid)
        ? (() => {
          const id = (p2id.get(deadPid) ?? null);
          if (procs0.has(id)) {
            const p = (procs0.get(id) ?? null);
            const wasAlive = al_eq(obsprocessStatus(p), sym("alive"));
            if ((!al_truthy(wasAlive))) {
              return st0;
            } else {
              const p2 = makeObsprocess(
                obsprocessId(p),
                obsprocessPid(p),
                obsprocessName(p),
                sym("dead"),
                obsprocessRole(p),
                obsprocessTags(p),
                obsprocessMsgCount(p),
                obsprocessLatencyUs(p),
                obsprocessRegisteredMs(p),
                nowMs,
                rstr
              );
              const dq = evictDeadLoop(mapPut(procs0, id, p2), p2id, obsstateDeadHead(st0), cons(id, obsstateDeadTail(st0)), al_wrap((obsstateDeadCount(st0) + 1n)), al_wrap((obsstateDeadQLen(st0) + 1n)), obsstateMaxDead(st0));
              const evKind = (al_truthy(isCrash) ? "crash" : "exit");
              const pr = ringPush(obsstateRing(st0), nowMs, evKind, id, obsprocessName(p), rstr, 0n);
              const newCrashes = (al_truthy(isCrash) ? al_wrap((obsstateCrashes(st0) + 1n)) : obsstateCrashes(st0));
              const nextSt = makeObsstate(
                obsstateStartNs(st0),
                obsstateOpts(st0),
                obsstateHttpPort(st0),
                obsstateMyNode(st0),
                obsstateNextId(st0),
                obsstateNextSupId(st0),
                deadqueueProcs(dq),
                deadqueueP2id(dq),
                mon1,
                deadqueueHead(dq),
                deadqueueTail(dq),
                deadqueueCount(dq),
                deadqueueQLen(dq),
                obsstateMaxDead(st0),
                obsstateSups(st0),
                obsstateSupPidToId(st0),
                obsstateSupDeadHead(st0),
                obsstateSupDeadTail(st0),
                obsstateSupDeadCount(st0),
                obsstateSupDeadQLen(st0),
                obsstateMaxDeadSups(st0),
                pr[0],
                obsstateTotalMessages(st0),
                newCrashes,
                subs1
              );
              return broadcastEvent(nextSt, pr[1]);
            }
          } else {
            return st0;
          }
        })()
        : st0
    );
    const sp2id = obsstateSupPidToId(st1);
    const sups0 = obsstateSups(st1);
    if (sp2id.has(deadPid)) {
      const sid = (sp2id.get(deadPid) ?? null);
      if (sups0.has(sid)) {
        const sn = (sups0.get(sid) ?? null);
        if (al_equal(obssupnodeHealth(sn), "dead")) {
          return st1;
        } else {
          const sn2 = obssupnodeWithHealth(sn, "dead");
          const sdq = evictDeadSupsLoop(mapPut(sups0, sid, sn2), sp2id, obsstateSupDeadHead(st1), cons(sid, obsstateSupDeadTail(st1)), al_wrap((obsstateSupDeadCount(st1) + 1n)), al_wrap((obsstateSupDeadQLen(st1) + 1n)), obsstateMaxDeadSups(st1));
          const pr = ringPush(obsstateRing(st1), nowMs, (al_truthy(isCrash) ? "crash" : "exit"), sid, obssupnodeName(sn), ("supervisor:" + rstr), 0n);
          const nextSt = makeObsstate(
            obsstateStartNs(st1),
            obsstateOpts(st1),
            obsstateHttpPort(st1),
            obsstateMyNode(st1),
            obsstateNextId(st1),
            obsstateNextSupId(st1),
            obsstateProcs(st1),
            obsstatePidToId(st1),
            obsstateMonitored(st1),
            obsstateDeadHead(st1),
            obsstateDeadTail(st1),
            obsstateDeadCount(st1),
            obsstateDeadQLen(st1),
            obsstateMaxDead(st1),
            supdeadqueueSups(sdq),
            supdeadqueueSp2id(sdq),
            supdeadqueueHead(sdq),
            supdeadqueueTail(sdq),
            supdeadqueueCount(sdq),
            supdeadqueueQLen(sdq),
            obsstateMaxDeadSups(st1),
            pr[0],
            obsstateTotalMessages(st1),
            obsstateCrashes(st1),
            obsstateWsSubs(st1)
          );
          return broadcastEvent(nextSt, pr[1]);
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
  /** @caps (!io !actors !try) */
  function handleReg(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey, proxy: Pid<ObsProxyCmd>, name: string, role: string, tags: readonly string[]): ObsState {
    const nowMs = elapsedMs(obsstateStartNs(st));
    const p2id = obsstatePidToId(st);
    const procs0 = obsstateProcs(st);
    const existing = al_bool(p2id.has(target));
    const id = (al_truthy(existing) ? (p2id.get(target) ?? null) : obsstateNextId(st));
    const nextId = (al_truthy(existing) ? obsstateNextId(st) : al_wrap((id + 1n)));
    const oldP = ((al_truthy(existing) && procs0.has(id)) ? (procs0.get(id) ?? null) : null);
    const wasDead = (al_bool((!(oldP === null))) && al_bool((!(al_eq(obsprocessStatus(oldP), sym("alive"))))));
    const proc = (
      al_truthy(wasDead)
        ? makeObsprocess(
          id,
          target,
          name,
          sym("dead"),
          role,
          tags,
          obsprocessMsgCount(oldP),
          obsprocessLatencyUs(oldP),
          obsprocessRegisteredMs(oldP),
          obsprocessExitedMs(oldP),
          obsprocessExitReason(oldP)
        )
        : makeObsprocess(id, target, name, sym("alive"), role, tags, 0n, 0n, nowMs, 0n, "")
    );
    const mon1 = (
      al_truthy(wasDead)
        ? (() => {
          trySendProxy(proxy, ObsProxyStop());
          return obsstateMonitored(st);
        })()
        : ensureMonitored(obsstateMonitored(st), target, proxy, self())
    );
    const pr = ringPush(obsstateRing(st), nowMs, "register", id, name, role, 0n);
    const st1 = makeObsstate(
      obsstateStartNs(st),
      obsstateOpts(st),
      obsstateHttpPort(st),
      obsstateMyNode(st),
      nextId,
      obsstateNextSupId(st),
      mapPut(procs0, id, proc),
      mapPut(p2id, target, id),
      mon1,
      obsstateDeadHead(st),
      obsstateDeadTail(st),
      obsstateDeadCount(st),
      obsstateDeadQLen(st),
      obsstateMaxDead(st),
      obsstateSups(st),
      obsstateSupPidToId(st),
      obsstateSupDeadHead(st),
      obsstateSupDeadTail(st),
      obsstateSupDeadCount(st),
      obsstateSupDeadQLen(st),
      obsstateMaxDeadSups(st),
      pr[0],
      obsstateTotalMessages(st),
      obsstateCrashes(st),
      obsstateWsSubs(st)
    );
    const nextSt = broadcastEvent(st1, pr[1]);
    trySendReply(replyTo, ObsIdReply(ref, id));
    return nextSt;
  }

  /** Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused. */
  // local
  /** @caps (!io !actors !try) */
  function handleUnreg(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey): ObsState {
    const p2id = obsstatePidToId(st);
    if ((!p2id.has(target))) {
      trySendReply(replyTo, ObsAck(ref, null));
      return st;
    } else {
      const nowMs = elapsedMs(obsstateStartNs(st));
      const id = (p2id.get(target) ?? null);
      const procs0 = obsstateProcs(st);
      const hasP = al_bool(procs0.has(id));
      const oldP = (al_truthy(hasP) ? (procs0.get(id) ?? null) : null);
      const pname = ((oldP === null) ? "" : obsprocessName(oldP));
      const wasDead = (al_bool((!(oldP === null))) && al_bool((!(al_eq(obsprocessStatus(oldP), sym("alive"))))));
      const dc1 = (
        (al_truthy(wasDead) && (obsstateDeadCount(st) > 0n))
          ? al_wrap((obsstateDeadCount(st) - 1n))
          : obsstateDeadCount(st)
      );
      const procs1 = (al_truthy(hasP) ? mapDel(procs0, id) : procs0);
      const p2id1 = mapDel(p2id, target);
      const dq = compactDeadQueue(procs1, p2id1, obsstateDeadHead(st), obsstateDeadTail(st), dc1, obsstateDeadQLen(st), obsstateMaxDead(st));
      const stillTracked = (al_bool(obsstateSupPidToId(st).has(target)) || al_bool(obsstateWsSubs(st).has(target)));
      const mon1 = (al_truthy(stillTracked) ? obsstateMonitored(st) : unwatchTarget(obsstateMonitored(st), target));
      const pr = ringPush(obsstateRing(st), nowMs, "unregister", id, pname, "unregistered", 0n);
      const st1 = makeObsstate(
        obsstateStartNs(st),
        obsstateOpts(st),
        obsstateHttpPort(st),
        obsstateMyNode(st),
        obsstateNextId(st),
        obsstateNextSupId(st),
        deadqueueProcs(dq),
        deadqueueP2id(dq),
        mon1,
        deadqueueHead(dq),
        deadqueueTail(dq),
        deadqueueCount(dq),
        deadqueueQLen(dq),
        obsstateMaxDead(st),
        obsstateSups(st),
        obsstateSupPidToId(st),
        obsstateSupDeadHead(st),
        obsstateSupDeadTail(st),
        obsstateSupDeadCount(st),
        obsstateSupDeadQLen(st),
        obsstateMaxDeadSups(st),
        pr[0],
        obsstateTotalMessages(st),
        obsstateCrashes(st),
        obsstateWsSubs(st)
      );
      const nextSt = broadcastEvent(st1, pr[1]);
      trySendReply(replyTo, ObsAck(ref, true));
      return nextSt;
    }
  }

  /** Handle ObsMetric: update message count and latency sample for target actor and global counter. */
  // local
  /** @caps (!io !actors !try) */
  function handleMetric(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, target: ObsPidKey, msgDelta: bigint, latencyUs: bigint): ObsState {
    const p2id = obsstatePidToId(st);
    if ((!p2id.has(target))) {
      trySendReply(replyTo, ObsAck(ref, null));
      return st;
    } else {
      const id = (p2id.get(target) ?? null);
      const procs0 = obsstateProcs(st);
      if ((!procs0.has(id))) {
        trySendReply(replyTo, ObsAck(ref, null));
        return st;
      } else {
        const p = (procs0.get(id) ?? null);
        const delta = ((msgDelta < 0n) ? 0n : msgDelta);
        const lat = ((latencyUs < 0n) ? 0n : latencyUs);
        const p2 = makeObsprocess(
          obsprocessId(p),
          obsprocessPid(p),
          obsprocessName(p),
          obsprocessStatus(p),
          obsprocessRole(p),
          obsprocessTags(p),
          al_wrap((obsprocessMsgCount(p) + delta)),
          ((lat > 0n) ? lat : obsprocessLatencyUs(p)),
          obsprocessRegisteredMs(p),
          obsprocessExitedMs(p),
          obsprocessExitReason(p)
        );
        const nextSt = obsstateWithTotalMessages(
          obsstateWithProcs(st, mapPut(procs0, id, p2)),
          al_wrap((obsstateTotalMessages(st) + delta))
        );
        trySendReply(replyTo, ObsAck(ref, true));
        return nextSt;
      }
    }
  }

  /** Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer. */
  // local
  /** @caps (!io !actors !try) */
  function handleRecordEvent(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, kind: string, pidId: bigint, name: string, detail: string, latencyUs: bigint): ObsState {
    const nowMs = elapsedMs(obsstateStartNs(st));
    const pr = ringPush(obsstateRing(st), nowMs, kind, pidId, name, detail, latencyUs);
    const nextSt = broadcastEvent(obsstateWithRing(st, pr[0]), pr[1]);
    trySendReply(replyTo, ObsIdReply(ref, obseventSeq(pr[1])));
    return nextSt;
  }

  /** Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg. */
  // local
  /** @caps (!io !actors !try) */
  function handleRegSup(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, supPid: ObsPidKey, proxy: Pid<ObsProxyCmd>, name: string, strategy: string, parentId: bigint, children: readonly bigint[], restarts: bigint, health: string): ObsState {
    const nowMs = elapsedMs(obsstateStartNs(st));
    const sp2id = obsstateSupPidToId(st);
    const sups0 = obsstateSups(st);
    const existing = al_bool(sp2id.has(supPid));
    const sid = (al_truthy(existing) ? (sp2id.get(supPid) ?? null) : obsstateNextSupId(st));
    const nextSid = (al_truthy(existing) ? obsstateNextSupId(st) : al_wrap((sid + 1n)));
    const oldSn = ((al_truthy(existing) && sups0.has(sid)) ? (sups0.get(sid) ?? null) : null);
    const wasDead = (al_bool((!(oldSn === null))) && al_equal(obssupnodeHealth(oldSn), "dead"));
    const node = makeObssupnode(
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
          trySendProxy(proxy, ObsProxyStop());
          return obsstateMonitored(st);
        })()
        : ensureMonitored(obsstateMonitored(st), supPid, proxy, self())
    );
    const pr = ringPush(obsstateRing(st), nowMs, "supervisor", sid, name, strategy, 0n);
    const st1 = makeObsstate(
      obsstateStartNs(st),
      obsstateOpts(st),
      obsstateHttpPort(st),
      obsstateMyNode(st),
      obsstateNextId(st),
      nextSid,
      obsstateProcs(st),
      obsstatePidToId(st),
      mon1,
      obsstateDeadHead(st),
      obsstateDeadTail(st),
      obsstateDeadCount(st),
      obsstateDeadQLen(st),
      obsstateMaxDead(st),
      mapPut(sups0, sid, node),
      mapPut(sp2id, supPid, sid),
      obsstateSupDeadHead(st),
      obsstateSupDeadTail(st),
      obsstateSupDeadCount(st),
      obsstateSupDeadQLen(st),
      obsstateMaxDeadSups(st),
      pr[0],
      obsstateTotalMessages(st),
      obsstateCrashes(st),
      obsstateWsSubs(st)
    );
    const nextSt = broadcastEvent(st1, pr[1]);
    trySendReply(replyTo, ObsIdReply(ref, sid));
    return nextSt;
  }

  /** Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused. */
  // local
  /** @caps (!io !actors !try) */
  function handleUnregSup(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, supPid: ObsPidKey): ObsState {
    const sp2id = obsstateSupPidToId(st);
    if ((!sp2id.has(supPid))) {
      trySendReply(replyTo, ObsAck(ref, null));
      return st;
    } else {
      const nowMs = elapsedMs(obsstateStartNs(st));
      const sid = (sp2id.get(supPid) ?? null);
      const sups0 = obsstateSups(st);
      const hasSn = al_bool(sups0.has(sid));
      const oldSn = (al_truthy(hasSn) ? (sups0.get(sid) ?? null) : null);
      const sname = ((oldSn === null) ? "" : obssupnodeName(oldSn));
      const wasDead = (al_bool((!(oldSn === null))) && al_equal(obssupnodeHealth(oldSn), "dead"));
      const sdc1 = (
        (al_truthy(wasDead) && (obsstateSupDeadCount(st) > 0n))
          ? al_wrap((obsstateSupDeadCount(st) - 1n))
          : obsstateSupDeadCount(st)
      );
      const sups1 = (al_truthy(hasSn) ? mapDel(sups0, sid) : sups0);
      const sp2id1 = mapDel(sp2id, supPid);
      const sdq = compactDeadSupQueue(sups1, sp2id1, obsstateSupDeadHead(st), obsstateSupDeadTail(st), sdc1, obsstateSupDeadQLen(st), obsstateMaxDeadSups(st));
      const stillTracked = (al_bool(obsstatePidToId(st).has(supPid)) || al_bool(obsstateWsSubs(st).has(supPid)));
      const mon1 = (al_truthy(stillTracked) ? obsstateMonitored(st) : unwatchTarget(obsstateMonitored(st), supPid));
      const pr = ringPush(obsstateRing(st), nowMs, "unregister-supervisor", sid, sname, "unregistered", 0n);
      const st1 = makeObsstate(
        obsstateStartNs(st),
        obsstateOpts(st),
        obsstateHttpPort(st),
        obsstateMyNode(st),
        obsstateNextId(st),
        obsstateNextSupId(st),
        obsstateProcs(st),
        obsstatePidToId(st),
        mon1,
        obsstateDeadHead(st),
        obsstateDeadTail(st),
        obsstateDeadCount(st),
        obsstateDeadQLen(st),
        obsstateMaxDead(st),
        supdeadqueueSups(sdq),
        supdeadqueueSp2id(sdq),
        supdeadqueueHead(sdq),
        supdeadqueueTail(sdq),
        supdeadqueueCount(sdq),
        supdeadqueueQLen(sdq),
        obsstateMaxDeadSups(st),
        pr[0],
        obsstateTotalMessages(st),
        obsstateCrashes(st),
        obsstateWsSubs(st)
      );
      const nextSt = broadcastEvent(st1, pr[1]);
      trySendReply(replyTo, ObsAck(ref, true));
      return nextSt;
    }
  }

  /** Handle ObsRecordRestart: increment supervisor restart counter and append a restart event. */
  // local
  /** @caps (!io !actors !try) */
  function handleRecordRestart(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, supId: bigint, detail: string): ObsState {
    const sups0 = obsstateSups(st);
    if ((!sups0.has(supId))) {
      trySendReply(replyTo, ObsAck(ref, null));
      return st;
    } else {
      const nowMs = elapsedMs(obsstateStartNs(st));
      const sn = (sups0.get(supId) ?? null);
      const sn2 = obssupnodeWithRestarts(sn, al_wrap((obssupnodeRestarts(sn) + 1n)));
      const pr = ringPush(obsstateRing(st), nowMs, "restart", supId, obssupnodeName(sn), detail, 0n);
      const st1 = obsstateWithRing(obsstateWithSups(st, mapPut(sups0, supId, sn2)), pr[0]);
      const nextSt = broadcastEvent(st1, pr[1]);
      trySendReply(replyTo, ObsAck(ref, true));
      return nextSt;
    }
  }

  /** Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs. */
  // local
  /** @caps (!io !actors !try) */
  function handleKillById(st: ObsState, replyTo: Pid<ObsReply>, ref: bigint, id: bigint, origin: string): ObsState {
    if ((!al_truthy(obsoptsAllowKill(obsstateOpts(st))))) {
      trySendReply(replyTo, ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"kill_disabled\"}"));
      return st;
    } else if ((!(al_truthy(allowedOriginP(origin, obsstateHttpPort(st)))))) {
      trySendReply(replyTo, ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"forbidden_origin\"}"));
      return st;
    } else if ((!obsstateProcs(st).has(id))) {
      trySendReply(replyTo, ObsKillReply(ref, 404n, "{\"ok\":false,\"error\":\"not_found\"}"));
      return st;
    } else {
      const p = (obsstateProcs(st).get(id) ?? null);
      const target = obsprocessPid(p);
      const parts = parsePidParts(target);
      const dstNode = parts[0];
      const dstLocal = parts[1];
      const myNode = obsstateMyNode(st);
      if ((!(al_eq(obsprocessStatus(p), sym("alive"))))) {
        trySendReply(replyTo, ObsKillReply(ref, 409n, "{\"ok\":false,\"error\":\"already_dead\"}"));
        return st;
      } else if (((dstNode > 0n) && (!(dstNode === myNode)))) {
        trySendReply(replyTo, ObsKillReply(ref, 400n, "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"));
        return st;
      } else if ((dstLocal === 1n)) {
        trySendReply(replyTo, ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"cannot_kill_main\"}"));
        return st;
      } else if (al_equal(target, al_str(self()))) {
        trySendReply(replyTo, ObsKillReply(ref, 403n, "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"));
        return st;
      } else {
        const nowMs = elapsedMs(obsstateStartNs(st));
        const mon = obsstateMonitored(st);
        const _k = (mon.has(target) ? trySendProxy((mon.get(target) ?? null), ObsProxyKill()) : null);
        const pr = ringPush(obsstateRing(st), nowMs, "kill", id, obsprocessName(p), "api_kill", 0n);
        const nextSt = broadcastEvent(obsstateWithRing(st, pr[0]), pr[1]);
        trySendReply(replyTo, ObsKillReply(
          ref,
          200n,
          ("{\"ok\":true,\"killed_id\":" + al_str(id) + ",\"name\":" + jsonStr(obsprocessName(p)) + "}")
        ));
        return nextSt;
      }
    }
  }

  /** Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack. */
  // local
  /** @caps (!io !actors !try) */
  function obsEngineLoop(st: ObsState): string {
    const __xar_msg = recv(); // recv-match
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if ((al_truthy(pidp(p)) && symbolp(reason))) {
        return obsEngineLoop(handleDownNotice(st, al_str(p), reason));
      } else {
        return obsEngineLoop(st);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("exit")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      const reason = head(tail(tail(__xar_msg)));
      if ((al_truthy(pidp(p)) && symbolp(reason))) {
        return obsEngineLoop(handleDownNotice(st, al_str(p), reason));
      } else {
        return obsEngineLoop(st);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym(":down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
      const _ref = head(tail(__xar_msg));
      const p = head(tail(tail(__xar_msg)));
      const reason = head(tail(tail(tail(__xar_msg))));
      if ((al_truthy(pidp(p)) && symbolp(reason))) {
        return obsEngineLoop(handleDownNotice(st, al_str(p), reason));
      } else {
        return obsEngineLoop(st);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsTargetDown")) {
      const target = __xar_msg.target;
      const reason = __xar_msg.reason;
      return obsEngineLoop(handleDownNotice(st, target, reason));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsSetHttpPort")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const port = __xar_msg.port;
      trySendReply(replyTo, ObsAck(ref, true));
      return obsEngineLoop(obsstateWithHttpPort(st, port));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetHttpPort")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsIdReply(ref, obsstateHttpPort(st)));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsReg")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const target = __xar_msg.target;
      const proxy = __xar_msg.proxy;
      const name = __xar_msg.name;
      const role = __xar_msg.role;
      const tags = __xar_msg.tags;
      return obsEngineLoop(handleReg(st, replyTo, ref, target, proxy, name, role, tags));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsUnreg")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const target = __xar_msg.target;
      return obsEngineLoop(handleUnreg(st, replyTo, ref, target));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsMetric")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const target = __xar_msg.target;
      const msgDelta = __xar_msg.msgDelta;
      const latencyUs = __xar_msg.latencyUs;
      return obsEngineLoop(handleMetric(st, replyTo, ref, target, msgDelta, latencyUs));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRecordEvent")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const kind = __xar_msg.kind;
      const pidId = __xar_msg.pidId;
      const name = __xar_msg.name;
      const detail = __xar_msg.detail;
      const latencyUs = __xar_msg.latencyUs;
      return obsEngineLoop(handleRecordEvent(st, replyTo, ref, kind, pidId, name, detail, latencyUs));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetProcesses")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsProcessesReply(ref, stateProcesses(st)));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetProcessInfo")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const target = __xar_msg.target;
      {
        const p2id = obsstatePidToId(st);
        if (p2id.has(target)) {
          const id = (p2id.get(target) ?? null);
          trySendReply(replyTo, ObsProcInfoReply(ref, (obsstateProcs(st).has(id) ? (obsstateProcs(st).get(id) ?? null) : null)));
        } else {
          trySendReply(replyTo, ObsProcInfoReply(ref, null));
        }
      }
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetSummary")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      {
        const nowMs = elapsedMs(obsstateStartNs(st));
        trySendReply(replyTo, ObsSummaryReply(ref, computeSummary(st, nowMs)));
      }
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetInternals")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsInternalsReply(
        ref,
        makeObsinternals(
          obsstateDeadQLen(st),
          obsstateSupDeadCount(st),
          obsstateSupDeadQLen(st),
          al_len(obsstateMonitored(st))
        )
      ));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRegSup")) {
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
      return obsEngineLoop(handleRegSup(st, replyTo, ref, supPid, proxy, name, strategy, parentId, children, restarts, health));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsUnregSup")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const supPid = __xar_msg.supPid;
      return obsEngineLoop(handleUnregSup(st, replyTo, ref, supPid));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRecordRestart")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const supId = __xar_msg.supId;
      const detail = __xar_msg.detail;
      return obsEngineLoop(handleRecordRestart(st, replyTo, ref, supId, detail));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetTree")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsTreeReply(ref, stateSupervisors(st)));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetEvents")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsEventsReply(ref, ringToList(obsstateRing(st))));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetSnapshotJson")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      {
        const nowMs = elapsedMs(obsstateStartNs(st));
        trySendReply(replyTo, ObsJsonReply(ref, snapshotToJson(st, nowMs)));
      }
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetSummaryJson")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      {
        const nowMs = elapsedMs(obsstateStartNs(st));
        const opts = obsstateOpts(st);
        trySendReply(replyTo, ObsJsonReply(
          ref,
          summaryToJson(computeSummary(st, nowMs), obsoptsNodeName(opts), obsoptsAllowKill(opts))
        ));
      }
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetProcessesJson")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      {
        const nowMs = elapsedMs(obsstateStartNs(st));
        trySendReply(replyTo, ObsJsonReply(ref, processesToJsonLoop(stateProcesses(st), nowMs, null)));
      }
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetTreeJson")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsJsonReply(ref, treeToJson(st)));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetEventsJson")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsJsonReply(ref, eventsToJsonLoop(ringToList(obsstateRing(st)), null)));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsKillById")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const id = __xar_msg.id;
      const origin = __xar_msg.origin;
      return obsEngineLoop(handleKillById(st, replyTo, ref, id, origin));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsWsAttach")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const sub = __xar_msg.sub;
      const subs0 = obsstateWsSubs(st);
      const sk = al_str(sub);
      const already = al_bool(subs0.has(sk));
      const mon1 = (
        al_truthy(already)
          ? obsstateMonitored(st)
          : ensureMonitored(obsstateMonitored(st), sk, spawnTargetProxy(sub, self(), sk), self())
      );
      const subs1 = (al_truthy(already) ? subs0 : mapPut(subs0, sk, cons(sub, 0n)));
      const nextSt = obsstateWithMonitored(obsstateWithWsSubs(st, subs1), mon1);
      trySendReply(replyTo, ObsAck(ref, true));
      return obsEngineLoop(nextSt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsWsAck")) {
      const sub = __xar_msg.sub;
      const subs0 = obsstateWsSubs(st);
      const sk = al_str(sub);
      if (subs0.has(sk)) {
        const ent = (subs0.get(sk) ?? null);
        const n = tail(ent);
        return obsEngineLoop(obsstateWithWsSubs(st, mapPut(subs0, sk, cons(head(ent), ((n > 0n) ? al_wrap((n - 1n)) : 0n)))));
      } else {
        return obsEngineLoop(st);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsWsDetach")) {
      const sub = __xar_msg.sub;
      const subs0 = obsstateWsSubs(st);
      const sk = al_str(sub);
      const subs1 = (subs0.has(sk) ? mapDel(subs0, sk) : subs0);
      const st1 = obsstateWithWsSubs(st, subs1);
      const mon1 = (
        al_truthy(targetStillTrackedP(st1, sk))
          ? obsstateMonitored(st1)
          : unwatchTarget(obsstateMonitored(st1), sk)
      );
      return obsEngineLoop(obsstateWithMonitored(st1, mon1));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsPushHttpPort")) {
      const port = __xar_msg.port;
      return obsEngineLoop(obsstateWithHttpPort(st, port));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetEngine")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsEngineReply(ref, self()));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRouterStop")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsAck(ref, null));
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsEngineUp")) {
      return obsEngineLoop(st);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsShutdown")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      wsStopAllLoop(mapKeys(obsstateWsSubs(st)), obsstateWsSubs(st));
      unwatchAllLoop(mapKeys(obsstateMonitored(st)), obsstateMonitored(st));
      trySendReply(replyTo, ObsAck(ref, true));
      return sym("shutdown");
    }
    return null;
  }

  /**
   * Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
   * itself to the router on every (re)start, so only the router ever sees restart handshakes.
   */
  // local
  /** @caps (!io !actors !try) */
  function obsEngineEntry(router: Pid<ObsCmd>, startNs: bigint, opts: ObsOpts): string {
    const _trap = sup.trapExit(true);
    const parts = parsePidParts(al_str(self()));
    const myNode = ((parts[0] >= 0n) ? parts[0] : 0n);
    send(router, ObsEngineUp(self()));
    return obsEngineLoop(makeObsstate(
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
      makeEmptyRing(obsoptsEventCap(opts)),
      0n,
      0n,
      new Map()
    ));
  }

  /** Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router. */
  // local
  /** @caps (!io !actors !try) */
  function routerStop(engSup: Pid<sup.Supctl>, replyTo: Pid<ObsReply>, ref: bigint): string {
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
    trySendReply(replyTo, ObsAck(ref, ok));
    return sym("stopped");
  }

  /** Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding. */
  // local
  /** @caps (!io !actors !try) */
  function routerAdopt(engSup: Pid<sup.Supctl>, port: bigint, engine: Pid<ObsCmd>): string {
    monitor(engine);
    if ((port > 0n)) {
      trySendEngine(engine, ObsPushHttpPort(port));
    }
    return routerLoop(engSup, port, engine);
  }

  /**
   * No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
   * leaving every client command queued so it reaches the restarted engine instead of a dead pid.
   */
  // local
  /** @caps (!io !actors !try) */
  function routerWait(engSup: Pid<sup.Supctl>, port: bigint): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsEngineUp")) {
      const p = __xar_msg.engine;
      return routerAdopt(engSup, port, p);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRouterStop")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      return routerStop(engSup, replyTo, ref);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-max-restarts")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
      return sym("engine-gone");
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return routerWait(engSup, port);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-ready")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return routerWait(engSup, port);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-done")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return routerWait(engSup, port);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-restarted")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (isPair(tail(tail(tail(tail(__xar_msg))))) && true && (tail(tail(tail(tail(tail(__xar_msg))))) === null))))))) {
      return routerWait(engSup, port);
    }
    return null;
  }

  /**
   * Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
   * engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
   */
  // local
  /** @caps (!io !actors !try) */
  function routerLoop(engSup: Pid<sup.Supctl>, port: bigint, engine: Pid<ObsCmd>): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsEngineUp")) {
      const p = __xar_msg.engine;
      return routerAdopt(engSup, port, p);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRouterStop")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      return routerStop(engSup, replyTo, ref);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetEngine")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      trySendReply(replyTo, ObsEngineReply(ref, engine));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsSetHttpPort")) {
      const replyTo = __xar_msg.replyTo;
      const ref = __xar_msg.ref;
      const p = __xar_msg.port;
      trySendEngine(engine, ObsSetHttpPort(replyTo, ref, p));
      return routerLoop(engSup, p, engine);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, engine)) {
        return routerWait(engSup, port);
      }
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-max-restarts")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (tail(tail(tail(tail(__xar_msg)))) === null)))))) {
      return sym("engine-gone");
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return routerLoop(engSup, port, engine);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("sup-ready")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return routerLoop(engSup, port, engine);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-done")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      return routerLoop(engSup, port, engine);
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("child-restarted")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (isPair(tail(tail(tail(__xar_msg)))) && true && (isPair(tail(tail(tail(tail(__xar_msg))))) && true && (tail(tail(tail(tail(tail(__xar_msg))))) === null))))))) {
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetHttpPort")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetHttpPort(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsReg")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const pk = __xar_msg.target;
      const px = __xar_msg.proxy;
      const nm = __xar_msg.name;
      const ro = __xar_msg.role;
      const tg = __xar_msg.tags;
      trySendEngine(engine, ObsReg(rt, r, pk, px, nm, ro, tg));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsUnreg")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const pk = __xar_msg.target;
      trySendEngine(engine, ObsUnreg(rt, r, pk));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsMetric")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const pk = __xar_msg.target;
      const d = __xar_msg.msgDelta;
      const l = __xar_msg.latencyUs;
      trySendEngine(engine, ObsMetric(rt, r, pk, d, l));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRecordEvent")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const k = __xar_msg.kind;
      const pid = __xar_msg.pidId;
      const nm = __xar_msg.name;
      const det = __xar_msg.detail;
      const l = __xar_msg.latencyUs;
      trySendEngine(engine, ObsRecordEvent(rt, r, k, pid, nm, det, l));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetProcesses")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetProcesses(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetProcessInfo")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const pk = __xar_msg.target;
      trySendEngine(engine, ObsGetProcessInfo(rt, r, pk));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetSummary")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetSummary(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetInternals")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetInternals(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRegSup")) {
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
      trySendEngine(engine, ObsRegSup(rt, r, pk, px, nm, st, pid, ch, rs, hl));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsUnregSup")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const pk = __xar_msg.supPid;
      trySendEngine(engine, ObsUnregSup(rt, r, pk));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsRecordRestart")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const sid = __xar_msg.supId;
      const det = __xar_msg.detail;
      trySendEngine(engine, ObsRecordRestart(rt, r, sid, det));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetTree")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetTree(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetEvents")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetEvents(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetSnapshotJson")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetSnapshotJson(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetSummaryJson")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetSummaryJson(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetProcessesJson")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetProcessesJson(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetTreeJson")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetTreeJson(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsGetEventsJson")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsGetEventsJson(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsKillById")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const id = __xar_msg.id;
      const orig = __xar_msg.origin;
      trySendEngine(engine, ObsKillById(rt, r, id, orig));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsWsAttach")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      const sub = __xar_msg.sub;
      trySendEngine(engine, ObsWsAttach(rt, r, sub));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsWsAck")) {
      const sub = __xar_msg.sub;
      trySendEngine(engine, ObsWsAck(sub));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsWsDetach")) {
      const sub = __xar_msg.sub;
      trySendEngine(engine, ObsWsDetach(sub));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsShutdown")) {
      const rt = __xar_msg.replyTo;
      const r = __xar_msg.ref;
      trySendEngine(engine, ObsShutdown(rt, r));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsPushHttpPort")) {
      const p = __xar_msg.port;
      trySendEngine(engine, ObsPushHttpPort(p));
      return routerLoop(engSup, port, engine);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "ObsTargetDown")) {
      const pk = __xar_msg.target;
      const why = __xar_msg.reason;
      trySendEngine(engine, ObsTargetDown(pk, why));
      return routerLoop(engSup, port, engine);
    }
    return null;
  }

  /**
   * Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
   * announcement reach only the router and never the mailbox of the actor that started the observer.
   */
  // local
  /** @caps (!io !actors !try) */
  function obsRouterEntry(startNs: bigint, opts: ObsOpts): string {
    const me = self();
    const specs = [
      sup.acrChildSpec(
        sym("obs-engine"),
        ((): string => {
          return obsEngineEntry(me, startNs, opts);
        })
      )
    ];
    const engSup = sup.startSupervisorTypedOpts(sym("one-for-one"), specs, 5n, 60n);
    return routerWait(engSup, 0n);
  }

  /** Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC. */
  // local
  /** @caps !io */
  function nextRpcRef(): bigint {
    const ns = al_mod(sysTimeNs(), 1000000000000000n);
    return al_wrap((1n + ((ns < 0n) ? al_wrap((0n - ns)) : ns)));
  }

  /** Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout. */
  // local
  /** @caps !actors */
  function awaitObsReplyOpt(ref: bigint, timeoutMs: bigint): ObsReply | null {
    const __xar_msg = recvTimeout(timeoutMs); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsAck")) {
        const r = __xar_m.ref;
        const ok = __xar_m.ok;
        if ((r === ref)) {
          return ObsAck(r, ok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsIdReply")) {
        const r = __xar_m.ref;
        const id = __xar_m.id;
        if ((r === ref)) {
          return ObsIdReply(r, id);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsProcessesReply")) {
        const r = __xar_m.ref;
        const ps = __xar_m.procs;
        if ((r === ref)) {
          return ObsProcessesReply(r, ps);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsProcInfoReply")) {
        const r = __xar_m.ref;
        const p = __xar_m.proc;
        if ((r === ref)) {
          return ObsProcInfoReply(r, p);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsSummaryReply")) {
        const r = __xar_m.ref;
        const s = __xar_m.summary;
        if ((r === ref)) {
          return ObsSummaryReply(r, s);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsInternalsReply")) {
        const r = __xar_m.ref;
        const iv = __xar_m.internals;
        if ((r === ref)) {
          return ObsInternalsReply(r, iv);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsTreeReply")) {
        const r = __xar_m.ref;
        const ns = __xar_m.nodes;
        if ((r === ref)) {
          return ObsTreeReply(r, ns);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsEventsReply")) {
        const r = __xar_m.ref;
        const evs = __xar_m.events;
        if ((r === ref)) {
          return ObsEventsReply(r, evs);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsJsonReply")) {
        const r = __xar_m.ref;
        const j = __xar_m.json;
        if ((r === ref)) {
          return ObsJsonReply(r, j);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsKillReply")) {
        const r = __xar_m.ref;
        const st = __xar_m.status;
        const j = __xar_m.json;
        if ((r === ref)) {
          return ObsKillReply(r, st, j);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsEngineReply")) {
        const r = __xar_m.ref;
        const e = __xar_m.engine;
        if ((r === ref)) {
          return ObsEngineReply(r, e);
        }
      }
      return null;
    }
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

  /** Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors). */
  // local
  /** @caps !actors */
  function awaitObsReplyOn(target: Pid<ObsCmd>, ref: bigint, slice: bigint, rem: bigint): ObsReply | null {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = awaitObsReplyOpt(ref, w);
    if ((!(got === null))) {
      return got;
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(__acr_rt_pid_alive(target))) {
      return awaitObsReplyOn(target, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      return awaitObsReplyOpt(ref, 0n);
    }
  }

  /** Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target. */
  // local
  /** @caps !actors */
  function awaitObsReply(target: Pid<ObsCmd>, ref: bigint): ObsReply {
    const __xar_t18_tmp762 = awaitObsReplyOn(target, ref, 25n, 5000n);
    if ((__xar_t18_tmp762 === null)) {
      throw new Error("acr_observer: engine rpc timeout");
    } else {
      const rep = __xar_t18_tmp762;
      return rep;
    }
  }

  /** Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable. */
  // local
  /** @caps (!actors !try) */
  function rpcJsonOpt(engine: Pid<ObsCmd>, ref: bigint, cmd: ObsCmd, timeoutMs: bigint): string | null {
    if (((!al_truthy(__acr_rt_pid_alive(engine))) || (!(al_truthy(trySendEngine(engine, cmd)))))) {
      return null;
    } else {
      const __xar_t18_tmp762 = awaitObsReplyOn(engine, ref, 25n, timeoutMs);
      if ((__xar_t18_tmp762 === null)) {
        return null;
      } else {
        const rep = __xar_t18_tmp762;
        const __xar_m = rep;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsJsonReply")) {
          const j = __xar_m.json;
          return j;
        }
        return null;
      }
    }
  }

  /** Pre-render the fixed table skeleton from trusted literal column labels and a body id. */
  // macro
  export function obsDashboardTable(bodyId: unknown, ...labels: readonly unknown[]): unknown {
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
  function renderDashboardHtml(opts: ObsOpts, wsPort: bigint, killToken: string): string {
    const safeNode = obsHtmlEscape(obsoptsNodeName(opts));
    const killFlag = (al_truthy(obsoptsAllowKill(opts)) ? "true" : "false");
    const jsToken = jsonStr((al_truthy(obsoptsAllowKill(opts)) ? killToken : ""));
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
        obsDashboardTable("procs", "ID", "Name", "Role", "Status", "Tags", "Msgs", "Lat(us)", "Uptime(ms)", "Exit", "Action"),
        "<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
        "<h2>Recent Events</h2>",
        obsDashboardTable("events", "Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"),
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
  function httpJsonResp(status: bigint, body: string): http.Httpresp {
    return http.acrHttpResponse(
      status,
      new Map<any, any>([
        ["content-type", "application/json; charset=utf-8"],
        ["cache-control", "no-store"]
      ]),
      body
    );
  }

  /** Build an HTML HTTP response record with XSS-safe headers. */
  // local
  function httpHtmlResp(status: bigint, body: string): http.Httpresp {
    return http.acrHttpResponse(
      status,
      new Map<any, any>([["content-type", "text/html; charset=utf-8"], ["cache-control", "no-store"]]),
      body
    );
  }

  /** Extract lowercase HTTP header hname from request record req, returning "" if absent. */
  // local
  function reqHeader(req: http.Httpreq, hname: string): string {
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
  function reqHasHeader(req: http.Httpreq, hname: string): boolean {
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
  /** @caps (!actors !try) */
  function httpJsonRpcResp(engine: Pid<ObsCmd>, ref: bigint, cmd: ObsCmd): http.Httpresp {
    const __xar_t18_tmp762 = rpcJsonOpt(engine, ref, cmd, 1500n);
    if ((__xar_t18_tmp762 === null)) {
      return httpJsonResp(503n, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
    } else {
      const body = __xar_t18_tmp762;
      return httpJsonResp(200n, body);
    }
  }

  /** Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing. */
  // local
  /** @caps (!io !actors !try) */
  function handleHttpKill(engine: Pid<ObsCmd>, opts: ObsOpts, killToken: string, query: string, origin: string, reqTok: string): http.Httpresp {
    if ((!al_truthy(obsoptsAllowKill(opts)))) {
      return httpJsonResp(403n, "{\"ok\":false,\"error\":\"kill_disabled\"}");
    } else if ((!al_truthy(originLoopbackSyntaxP(origin)))) {
      return httpJsonResp(403n, "{\"ok\":false,\"error\":\"forbidden_origin\"}");
    } else if ((!(al_truthy(constTimeEqP(reqTok, killToken))))) {
      return httpJsonResp(403n, "{\"ok\":false,\"error\":\"invalid_token\"}");
    } else {
      const __xar_m = parseUniqueQueryParam(query, "pid");
      if (false) {
        return httpJsonResp(400n, "{\"ok\":false,\"error\":\"missing_pid\"}");
      }
      if (false) {
        return httpJsonResp(400n, "{\"ok\":false,\"error\":\"duplicate_pid\"}");
      }
      if (false) {
        const id = parsePosI64(rawId);
        if ((id <= 0n)) {
          return httpJsonResp(400n, "{\"ok\":false,\"error\":\"invalid_pid\"}");
        } else {
          const ref = nextRpcRef();
          if (((!al_truthy(__acr_rt_pid_alive(engine))) ||
            (!(al_truthy(trySendEngine(engine, ObsKillById(self(), ref, id, origin))))))) {
            return httpJsonResp(503n, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
          } else {
            const __xar_t18_tmp762 = awaitObsReplyOn(engine, ref, 25n, 1500n);
            if ((__xar_t18_tmp762 === null)) {
              return httpJsonResp(503n, "{\"ok\":false,\"error\":\"engine_unavailable\"}");
            } else {
              const rep = __xar_t18_tmp762;
              const __xar_m_2 = rep;
              if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "ObsKillReply")) {
                const st = __xar_m_2.status;
                const body = __xar_m_2.json;
                return httpJsonResp(st, body);
              }
              return httpJsonResp(500n, "{\"ok\":false,\"error\":\"internal_error\"}");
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
  /** @caps (!io !actors !try) */
  function obsHttpDispatch(engine: Pid<ObsCmd>, opts: ObsOpts, killToken: string, htmlBody: string, req: http.Httpreq): http.Httpresp {
    if ((!(al_truthy(hostHeaderOkP(reqHasHeader(req, "host"), reqHeader(req, "host")))))) {
      return httpJsonResp(403n, "{\"ok\":false,\"error\":\"forbidden_host\"}");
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
        return httpHtmlResp(200n, htmlBody);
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
          const ref = nextRpcRef();
          return httpJsonRpcResp(engine, ref, ObsGetSummaryJson(self(), ref));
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
            const ref = nextRpcRef();
            return httpJsonRpcResp(engine, ref, ObsGetProcessesJson(self(), ref));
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
              const ref = nextRpcRef();
              return httpJsonRpcResp(engine, ref, ObsGetTreeJson(self(), ref));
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
                const ref = nextRpcRef();
                return httpJsonRpcResp(engine, ref, ObsGetEventsJson(self(), ref));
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
                  return handleHttpKill(engine, opts, killToken, query, reqHeader(req, "origin"), reqHeader(req, "x-observer-token"));
                } else {
                  return httpJsonResp(404n, "{\"error\":\"not_found\"}");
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
  /** @caps (!io !fs-ro !actors !try) */
  function wsPusherLoop(conn: ws.Wsconn, engine: Pid<ObsCmd>): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsPushJson")) {
      const payload = __xar_msg.payload;
      if (al_truthy(ws.acrWsSendText(conn, payload))) {
        trySendEngine(engine, ObsWsAck(self()));
        return wsPusherLoop(conn, engine);
      } else {
        return sym("closed");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "WsSubStop")) {
      return sym("stopped");
    }
    return null;
  }

  /** Handle one decoded incoming WebSocket message from a client, returning t to continue reading. */
  // local
  /** @caps (!io !fs-ro !actors !try) */
  function wsHandleIncoming(conn: ws.Wsconn, engine: Pid<ObsCmd>, msg: ws.Wsmessage): boolean {
    const k = ws.wsmessageKind(msg);
    if ((al_eq(k, sym("close")) || al_eq(k, sym("error")))) {
      return null;
    } else if (al_eq(k, sym("text"))) {
      if ((al_equal(ws.wsmessageData(msg), "snapshot") || al_equal(ws.wsmessageData(msg), "refresh"))) {
        const ref = nextRpcRef();
        const __xar_t18_tmp762 = rpcJsonOpt(engine, ref, ObsGetSnapshotJson(self(), ref), 1500n);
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
  /** @caps (!io !fs-ro !actors !try) */
  function wsRecvLoop(conn: ws.Wsconn, engine: Pid<ObsCmd>, pusher: Pid<WsSubCmd>): string {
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
            return wsRecvLoop(conn, engine, pusher);
          }
        } else {
          const pmsg = __xar_t18_tmp762_2;
          if (al_truthy(wsHandleIncoming(conn, engine, pmsg))) {
            return wsRecvLoop(conn, engine, pusher);
          } else {
            return sym("done");
          }
        }
      } else {
        const msg = __xar_t18_tmp762;
        if (al_truthy(wsHandleIncoming(conn, engine, msg))) {
          return wsRecvLoop(conn, engine, pusher);
        } else {
          return sym("done");
        }
      }
    }
  }

  /** Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable. */
  // local
  /** @caps (!io !actors !try) */
  function queryEngineHttpPort(engine: Pid<ObsCmd>): bigint {
    const ref = nextRpcRef();
    if (((!al_truthy(__acr_rt_pid_alive(engine))) ||
      (!(al_truthy(trySendEngine(engine, ObsGetHttpPort(self(), ref))))))) {
      return -1n;
    } else {
      const __xar_t18_tmp762 = awaitObsReplyOn(engine, ref, 25n, 1500n);
      if ((__xar_t18_tmp762 === null)) {
        return -1n;
      } else {
        const rep = __xar_t18_tmp762;
        const __xar_m = rep;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsIdReply")) {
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
  /** @caps (!io !fs-ro !actors !try) */
  function obsWsDispatch(engine: Pid<ObsCmd>, conn: ws.Wsconn): string {
    const path = ws.wsconnPath(conn);
    const hdrs = ws.wsconnHeaders(conn);
    const origin = al_map_get_or(hdrs, "origin", "");
    const httpPort = queryEngineHttpPort(engine);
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
          return wsPusherLoop(conn, engine);
        }),
        null
      );
      const _mon = monitor(pusher);
      const aref = nextRpcRef();
      if ((al_truthy(__acr_rt_pid_alive(engine)) &&
        al_truthy(trySendEngine(engine, ObsWsAttach(self(), aref, pusher))) &&
        (!(awaitObsReplyOn(engine, aref, 25n, 1500n) === null)))) {
        const sref = nextRpcRef();
        const __xar_t18_tmp762 = rpcJsonOpt(engine, sref, ObsGetSnapshotJson(self(), sref), 1500n);
        if ((__xar_t18_tmp762 === null)) {
          null;
        } else {
          const snap = __xar_t18_tmp762;
          if (al_truthy(ws.acrWsSendText(conn, snap))) {
            wsRecvLoop(conn, engine, pusher);
          }
        }
      }
      trySendEngine(engine, ObsWsDetach(pusher));
      trySendWs(pusher, WsSubStop());
      ws.acrWsClose(conn, 1000n, "bye");
      return sym("ok");
    }
  }

  /** Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled. */
  export function observerDefaultOpts(): ObsOpts {
    return makeObsopts(256n, null, "alien-acr", true, 5000n);
  }

  /** Return the bound HTTP TCP port of a running observer. */
  export function observerPort(o: Observer): bigint {
    return observerHttpPort(o);
  }

  /** Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled). */
  export function observerWsPort(o: Observer): bigint {
    const __xar_m = o;
    if (isStruct(__xar_m, "Observer")) {
      const wp = __xar_m.wsPort;
      return wp;
    }
    return null;
  }

  /** Return the active X-Observer-Token secret (empty string when allow-kill is disabled). */
  export function observerKillToken(o: Observer): string {
    const __xar_m = o;
    if (isStruct(__xar_m, "Observer")) {
      const tok = __xar_m.killToken;
      return tok;
    }
    return null;
  }

  /**
   * Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
   * stable router handle itself when no engine answers within 2 s (both reach the current engine).
   */
  /** @caps (!io !actors) */
  export function observerPid(o: Observer): Pid<ObsCmd> {
    const router = observerRouter(o);
    if ((!al_truthy(__acr_rt_pid_alive(router)))) {
      return router;
    } else {
      const ref = nextRpcRef();
      send(router, ObsGetEngine(self(), ref));
      const __xar_t18_tmp762 = awaitObsReplyOn(router, ref, 25n, 2000n);
      if ((__xar_t18_tmp762 === null)) {
        return router;
      } else {
        const rep = __xar_t18_tmp762;
        const __xar_m = rep;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsEngineReply")) {
          const e = __xar_m.engine;
          return e;
        }
        return router;
      }
    }
  }

  /** Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms. */
  // local
  /** @caps (!io !actors !try) */
  function stopRouter(router: Pid<ObsCmd>): boolean {
    if ((!al_truthy(__acr_rt_pid_alive(router)))) {
      return null;
    } else {
      const ref = nextRpcRef();
      if ((!(al_truthy(trySendEngine(router, ObsRouterStop(self(), ref)))))) {
        return null;
      } else {
        const __xar_t18_tmp762 = awaitObsReplyOn(router, ref, 25n, 6000n);
        if ((__xar_t18_tmp762 === null)) {
          return null;
        } else {
          const rep = __xar_t18_tmp762;
          const __xar_m = rep;
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ObsAck")) {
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
  /** @caps (!io !fs-ro !actors !try) */
  export function observerStartOptsWithToken(port: bigint, opts: ObsOpts, killToken: string): Observer | null {
    if (((port < 0n) || (port > 65535n))) {
      return null;
    } else if ((al_truthy(obsoptsAllowKill(opts)) && (al_len(killToken) <= 0n))) {
      return null;
    } else {
      const activeToken = (al_truthy(obsoptsAllowKill(opts)) ? killToken : "");
      const startNs = sysTimeNs();
      const me = self();
      const router: Pid<ObsCmd> = spawn(
        (() => {
          return obsRouterEntry(startNs, opts);
        }),
        null
      );
      const eref = nextRpcRef();
      const _ask = trySendEngine(router, ObsGetEngine(me, eref));
      const eng = awaitObsReplyOpt(eref, 5000n);
      if ((eng === null)) {
        stopRouter(router);
        return null;
      } else {
        const wsSrv = (
          al_truthy(obsoptsWsEnabled(opts))
            ? ws.acrWsServeOpts(
              0n,
              ((conn: ws.Wsconn): string => {
                return obsWsDispatch(router, conn);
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
        const htmlBody = renderDashboardHtml(opts, wport, activeToken);
        const httpSrv = http.acrHttpStart(
          port,
          ((req: http.Httpreq): http.Httpresp => {
            return obsHttpDispatch(router, opts, activeToken, htmlBody, req);
          }),
          (() => {
            const hopts: http.Httpstartopts = new Map<any, any>([[sym(":read-timeout-ms"), obsoptsReadTimeoutMs(opts)]]);
            return hopts;
          })()
        );
        const __xar_t18_tmp762 = httpSrv;
        if ((__xar_t18_tmp762 === null)) {
          const sref = nextRpcRef();
          {
            const __xar_t18_tmp762_2 = wsSrv;
            if ((__xar_t18_tmp762_2 === null)) {
              null;
            } else {
              const w = __xar_t18_tmp762_2;
              ws.acrWsStop(w);
            }
          }
          trySendEngine(router, ObsShutdown(me, sref));
          awaitObsReplyOpt(sref, 1500n);
          stopRouter(router);
          return null;
        } else {
          const srv = __xar_t18_tmp762;
          const boundPort = http.acrHttpPort(srv);
          const pref = nextRpcRef();
          send(router, ObsSetHttpPort(me, pref, boundPort));
          awaitObsReplyOpt(pref, 2000n);
          return makeObserver(router, boundPort, wport, srv, wsSrv, opts, activeToken);
        }
      }
    }
  }

  /** Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t. */
  /** @caps (!io !fs-ro !actors !try) */
  export function observerStartOpts(port: bigint, opts: ObsOpts): Observer | null {
    if (((port < 0n) || (port > 65535n))) {
      return null;
    } else {
      const tok = (al_truthy(obsoptsAllowKill(opts)) ? generateKillToken() : "");
      return observerStartOptsWithToken(port, opts, tok);
    }
  }

  /** Start a supervised observer on port (0 for ephemeral) with default fail-closed options. */
  /** @caps (!io !fs-ro !actors !try) */
  export function observerStart(port: bigint): Observer | null {
    return observerStartOpts(port, observerDefaultOpts());
  }

  /** Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router. */
  /** @caps (!io !actors !try) */
  export function observerStop(o: Observer): boolean {
    const me = self();
    const wsSrv = observerWsSrv(o);
    const router = observerRouter(o);
    const sref = nextRpcRef();
    http.acrHttpStop(observerHttpSrv(o));
    {
      const __xar_t18_tmp762 = wsSrv;
      if ((__xar_t18_tmp762 === null)) {
        null;
      } else {
        const w = __xar_t18_tmp762;
        ws.acrWsStop(w);
      }
    }
    if ((!al_truthy(__acr_rt_pid_alive(router)))) {
      return null;
    } else {
      trySendEngine(router, ObsShutdown(me, sref));
      awaitObsReplyOn(router, sref, 25n, 1500n);
      return stopRouter(router);
    }
  }

  /** Send a typed observer request and extract its reply payload, with a per-call fallback. */
  // macro
  export function obsCall(engine: unknown, command: unknown, args: unknown, reply: unknown, fallback: unknown): unknown {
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
  /** @caps (!io !actors) */
  export function observerRegister<M>(o: Observer, target: Pid<M>, name: string, role: string, tags: readonly string[]): bigint {
    const router = observerRouter(o);
    if ((!al_truthy(__acr_rt_pid_alive(router)))) {
      throw new Error("acr_observer: engine rpc timeout");
    } else {
      const key = al_str(target);
      const proxy = spawnTargetProxy(target, router, key);
      return obsCall(router, obsreg, key(proxy, name, role, tags), obsidreply, 0n);
    }
  }

  /** Remove actor target from the observer registry and log an unregister event. */
  /** @caps (!io !actors) */
  export function observerUnregister<M>(o: Observer, target: Pid<M>): boolean {
    return obsCall(observerRouter(o), obsunreg, al_str(target)(), obsack, null);
  }

  /** Record message count delta and optional latency sample (microseconds) for target actor. */
  /** @caps (!io !actors) */
  export function observerRecordMetric<M>(o: Observer, target: Pid<M>, msgDelta: bigint, latencyUs: bigint): boolean {
    return obsCall(observerRouter(o), obsmetric, al_str(target)(msgDelta, latencyUs), obsack, null);
  }

  /** Append a custom trace or latency event to the bounded ring buffer, returning its sequence number. */
  /** @caps (!io !actors) */
  export function observerRecordEvent(o: Observer, kind: string, pidId: bigint, name: string, detail: string, latencyUs: bigint): bigint {
    return obsCall(observerRouter(o), obsrecordevent, kind(pidId, name, detail, latencyUs), obsidreply, 0n);
  }

  /** Return all currently tracked process records ordered by registration ID. */
  /** @caps (!io !actors) */
  export function observerProcesses(o: Observer): readonly ObsProcess[] {
    return obsCall(observerRouter(o), obsgetprocesses, null, obsprocessesreply, null);
  }

  /** Return the tracked ObsProcess record for target actor, or nil if not registered. */
  /** @caps (!io !actors) */
  export function observerProcessInfo<M>(o: Observer, target: Pid<M>): ObsProcess | null {
    return obsCall(observerRouter(o), obsgetprocessinfo, al_str(target)(), obsprocinforeply, null);
  }

  /** Return aggregate live/dead/crash/throughput/ring-buffer summary metrics. */
  /** @caps (!io !actors) */
  export function observerSummary(o: Observer): ObsSummary {
    return obsCall(observerRouter(o), obsgetsummary, null, obssummaryreply, makeObssummary(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n));
  }

  /** Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants. */
  /** @caps (!io !actors) */
  export function observerInternals(o: Observer): ObsInternals {
    return obsCall(observerRouter(o), obsgetinternals, null, obsinternalsreply, makeObsinternals(0n, 0n, 0n, 0n));
  }

  /**
   * Register or update a supervisor node in the topology tree and monitor its pid.
   * Returns the assigned supervisor ID.
   */
  /** @caps (!io !actors) */
  export function observerRegisterSupervisor<M>(o: Observer, supPid: Pid<M>, name: string, strategy: string, parentId: bigint, children: readonly bigint[], restarts: bigint, health: string): bigint {
    const router = observerRouter(o);
    if ((!al_truthy(__acr_rt_pid_alive(router)))) {
      throw new Error("acr_observer: engine rpc timeout");
    } else {
      const key = al_str(supPid);
      const proxy = spawnTargetProxy(supPid, router, key);
      return obsCall(router, obsregsup, key(proxy, name, strategy, parentId, children, restarts, health), obsidreply, 0n);
    }
  }

  /** Remove supervisor node sup-pid from the observer topology registry. */
  /** @caps (!io !actors) */
  export function observerUnregisterSupervisor<M>(o: Observer, supPid: Pid<M>): boolean {
    return obsCall(observerRouter(o), obsunregsup, al_str(supPid)(), obsack, null);
  }

  /** Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer. */
  /** @caps (!io !actors) */
  export function observerRecordRestart(o: Observer, supId: bigint, detail: string): boolean {
    return obsCall(observerRouter(o), obsrecordrestart, supId(detail), obsack, null);
  }

  /** Return all registered supervisor nodes ordered by supervisor ID. */
  /** @caps (!io !actors) */
  export function observerTree(o: Observer): readonly ObsSupNode[] {
    return obsCall(observerRouter(o), obsgettree, null, obstreereply, null);
  }

  /** Return the latest retained events from the bounded ring buffer in chronological order. */
  /** @caps (!io !actors) */
  export function observerEvents(o: Observer): readonly ObsEvent[] {
    return obsCall(observerRouter(o), obsgetevents, null, obseventsreply, null);
  }

}

