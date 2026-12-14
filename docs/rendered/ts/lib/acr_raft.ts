// [Alien pure view (ts) | 157 fns, 15 structs | 90 effectful]
// effects: spawn=11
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as ref from "./acr_ref";

import * as rs from "./acr_raft_store";

import * as rw from "./acr_raft_wire";

import * as result from "./result";

export namespace acr_raft {
  // export: raftcommand, raftlogentry, raftnodestate, raftcluster, raftrole, make-raftlogentry, make-raftnodestate, raftlogentry-term, raftlogentry-index, raftlogentry-cmd, raftnodestate-id, raftnodestate-term, raftnodestate-role, raftnodestate-voted-for, raftnodestate-log, raftnodestate-last-index, raftnodestate-last-term, raftnodestate-commit-index, raftnodestate-last-applied, raftnodestate-snapshot-index, raftnodestate-snapshot-term, raftnodestate-snapshot-kv, raftnodestate-kv, raftnodestate-next-index, raftnodestate-match-index, raftnodestate-alive, raft-role-of, raft-majority, raft-log-up-to-date, raft-term-at, raft-log-length, raft-log-entries, raft-make-node, raft-request-vote, raft-handle-vote-reply, raft-become-leader, raft-client-append, raft-append-entries, raft-handle-append-reply, raft-advance-commit, raft-install-snapshot, raft-handle-snapshot-reply, raft-compact-log, raft-apply-committed, raft-read-ready, raft-cluster-start, raft-start-persistent, raft-kv-put, raft-kv-get, raft-kv-del, raft-kv-cas, raft-kv-put-on, raft-kv-get-on, raft-kv-del-on, raft-kv-cas-on, raft-add-voter, raft-add-voter-on, raft-remove-voter, raft-remove-voter-on, raft-voters, raft-node-voters, raft-partition, raft-heal, raft-kill-node, raft-restart-node, raft-set-chaos, raft-chaos-stats, raft-leader, raft-await-leader, raft-node-state, raft-snapshot, raft-cluster-stop

  /** Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof. */
  export type RaftRole = "follower" | "candidate" | "leader";

  /** Fixed-shape command tuple storing tag, key, expected/current value, and replacement value. */
  export type RaftCommand = [string, string, string, string];

  /** A Raft log record carrying its originating term, absolute index, and state-machine command. */
  export interface RaftLogEntry {
    readonly term: bigint;
    readonly index: bigint;
    readonly cmd: RaftCommand;
  }

  /**
   * Complete persistent and volatile state for one Raft replica. The log is an absolute-index
   * map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
   */
  export interface RaftNodeState {
    readonly id: bigint;
    readonly term: bigint;
    readonly role: RaftRole;
    readonly votedFor: bigint | null;
    readonly log: ReadonlyMap<bigint, RaftLogEntry>;
    readonly lastIndex: bigint;
    readonly lastTerm: bigint;
    readonly commitIndex: bigint;
    readonly lastApplied: bigint;
    readonly snapshotIndex: bigint;
    readonly snapshotTerm: bigint;
    readonly snapshotKv: ReadonlyMap<string, string>;
    readonly kv: ReadonlyMap<string, string>;
    readonly nextIndex: ReadonlyMap<bigint, bigint>;
    readonly matchIndex: ReadonlyMap<bigint, bigint>;
    readonly alive: boolean;
  }

  /** Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted). */
  export type RaftResult = { tag: "ResBool"; ok: boolean } | { tag: "ResVal"; val: string | null } | { tag: "ResNotLeader"; hint: bigint } | { tag: "ResNotReady" } | { tag: "ResLeader"; leaderId: bigint } | { tag: "ResState"; st: RaftNodeState | null } | { tag: "ResVoters"; voters: readonly bigint[] } | { tag: "ResStats"; forwarded: bigint; dropped: bigint; duplicated: bigint; reordered: bigint };
  export function ResBool(ok: boolean): RaftResult { return { tag: "ResBool", ok }; }
  export function ResVal(val: string | null): RaftResult { return { tag: "ResVal", val }; }
  export function ResNotLeader(hint: bigint): RaftResult { return { tag: "ResNotLeader", hint }; }
  export function ResNotReady(): RaftResult { return { tag: "ResNotReady" }; }
  export function ResLeader(leaderId: bigint): RaftResult { return { tag: "ResLeader", leaderId }; }
  export function ResState(st: RaftNodeState | null): RaftResult { return { tag: "ResState", st }; }
  export function ResVoters(voters: readonly bigint[]): RaftResult { return { tag: "ResVoters", voters }; }
  export function ResStats(forwarded: bigint, dropped: bigint, duplicated: bigint, reordered: bigint): RaftResult { return { tag: "ResStats", forwarded, dropped, duplicated, reordered }; }

  /** Reply messages delivered to client actors; every RaftReply carries its request reference. */
  export type RaftReplyControl = { tag: "RaftRefReply"; ref: bigint } | { tag: "RaftReply"; ref: bigint; res: RaftResult };
  export function RaftRefReply(ref: bigint): RaftReplyControl { return { tag: "RaftRefReply", ref }; }
  export function RaftReply(ref: bigint, res: RaftResult): RaftReplyControl { return { tag: "RaftReply", ref, res }; }

  export type RaftReplyMsg = RaftReplyControl | ["raft-write-ok", bigint];

  /** Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums. */
  export type RaftRpc = { tag: "RpcVoteReq"; term: bigint; lastIndex: bigint; lastTerm: bigint } | { tag: "RpcVoteResp"; term: bigint; granted: boolean } | { tag: "RpcAppendReq"; term: bigint; prevIndex: bigint; prevTerm: bigint; entries: readonly RaftLogEntry[]; leaderCommit: bigint; round: bigint } | { tag: "RpcAppendResp"; term: bigint; success: boolean; matchIdx: bigint; round: bigint } | { tag: "RpcSnapReq"; term: bigint; lastIndex: bigint; lastTerm: bigint; kv: ReadonlyMap<string, string>; voters: readonly bigint[]; round: bigint } | { tag: "RpcSnapResp"; term: bigint; success: boolean; lastIndex: bigint; round: bigint };
  export function RpcVoteReq(term: bigint, lastIndex: bigint, lastTerm: bigint): RaftRpc { return { tag: "RpcVoteReq", term, lastIndex, lastTerm }; }
  export function RpcVoteResp(term: bigint, granted: boolean): RaftRpc { return { tag: "RpcVoteResp", term, granted }; }
  export function RpcAppendReq(term: bigint, prevIndex: bigint, prevTerm: bigint, entries: readonly RaftLogEntry[], leaderCommit: bigint, round: bigint): RaftRpc { return { tag: "RpcAppendReq", term, prevIndex, prevTerm, entries, leaderCommit, round }; }
  export function RpcAppendResp(term: bigint, success: boolean, matchIdx: bigint, round: bigint): RaftRpc { return { tag: "RpcAppendResp", term, success, matchIdx, round }; }
  export function RpcSnapReq(term: bigint, lastIndex: bigint, lastTerm: bigint, kv: ReadonlyMap<string, string>, voters: readonly bigint[], round: bigint): RaftRpc { return { tag: "RpcSnapReq", term, lastIndex, lastTerm, kv, voters, round }; }
  export function RpcSnapResp(term: bigint, success: boolean, lastIndex: bigint, round: bigint): RaftRpc { return { tag: "RpcSnapResp", term, success, lastIndex, round }; }

  /** Client commands accepted by a leader replica. */
  export type RaftClientReq = { tag: "ClientWrite"; cmd: RaftCommand } | { tag: "ClientRead"; key: string };
  export function ClientWrite(cmd: RaftCommand): RaftClientReq { return { tag: "ClientWrite", cmd }; }
  export function ClientRead(key: string): RaftClientReq { return { tag: "ClientRead", key }; }

  /** Messages accepted by each autonomous replica actor. */
  export type RaftNodeControl = { tag: "NodeRpc"; from: bigint; rpc: RaftRpc } | { tag: "NodeClient"; replyTo: Pid<RaftReplyMsg>; ref: bigint; req: RaftClientReq } | { tag: "NodeInspect"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "NodeVoters"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "NodeCompact"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "NodeStoreDone"; tok: bigint; rep: rs.Raftstorereply } | { tag: "NodeTick" } | { tag: "NodeCrash"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "NodeRestart"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "NodeStop" };
  export function NodeRpc(from: bigint, rpc: RaftRpc): RaftNodeControl { return { tag: "NodeRpc", from, rpc }; }
  export function NodeClient(replyTo: Pid<RaftReplyMsg>, ref: bigint, req: RaftClientReq): RaftNodeControl { return { tag: "NodeClient", replyTo, ref, req }; }
  export function NodeInspect(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftNodeControl { return { tag: "NodeInspect", replyTo, ref }; }
  export function NodeVoters(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftNodeControl { return { tag: "NodeVoters", replyTo, ref }; }
  export function NodeCompact(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftNodeControl { return { tag: "NodeCompact", replyTo, ref }; }
  export function NodeStoreDone(tok: bigint, rep: rs.Raftstorereply): RaftNodeControl { return { tag: "NodeStoreDone", tok, rep }; }
  export function NodeTick(): RaftNodeControl { return { tag: "NodeTick" }; }
  export function NodeCrash(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftNodeControl { return { tag: "NodeCrash", replyTo, ref }; }
  export function NodeRestart(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftNodeControl { return { tag: "NodeRestart", replyTo, ref }; }
  export function NodeStop(): RaftNodeControl { return { tag: "NodeStop" }; }

  /** Both mailbox hops can carry an inline AppendEntries reply unchanged. */
  export type RaftNodeMsg = RaftNodeControl | rw.Packedappend;

  /** The router holds either format during reordering; this wrapper never goes on the wire. */
  export type RaftTransport = { tag: "TransportRpc"; rpc: RaftRpc } | { tag: "TransportPacked"; packed: rw.Packedappend };
  export function TransportRpc(rpc: RaftRpc): RaftTransport { return { tag: "TransportRpc", rpc }; }
  export function TransportPacked(packed: rw.Packedappend): RaftTransport { return { tag: "TransportPacked", packed }; }

  /** Messages accepted by a replica's private heartbeat ticker actor. */
  export type RaftTickMsg = { tag: "TickStop" };
  export function TickStop(): RaftTickMsg { return { tag: "TickStop" }; }

  /** Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls). */
  export type RaftRouterControl = { tag: "RouterAttach"; nodes: ReadonlyMap<bigint, Pid<RaftNodeMsg>> } | { tag: "RouterRpc"; from: bigint; to: bigint; rpc: RaftRpc } | { tag: "RouterRole"; id: bigint; term: bigint; role: RaftRole } | { tag: "RouterVoters"; voters: readonly bigint[] } | { tag: "RouterNewRef"; replyTo: Pid<RaftReplyMsg> } | { tag: "RouterClient"; replyTo: Pid<RaftReplyMsg>; ref: bigint; target: bigint; req: RaftClientReq } | { tag: "RouterInspect"; replyTo: Pid<RaftReplyMsg>; ref: bigint; id: bigint } | { tag: "RouterNodeVoters"; replyTo: Pid<RaftReplyMsg>; ref: bigint; id: bigint } | { tag: "RouterGetVoters"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "RouterSpawnNode"; replyTo: Pid<RaftReplyMsg>; ref: bigint; id: bigint } | { tag: "RouterLeader"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "RouterPartition"; replyTo: Pid<RaftReplyMsg>; ref: bigint; groupA: readonly bigint[]; groupB: readonly bigint[] } | { tag: "RouterHeal"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "RouterAlive"; replyTo: Pid<RaftReplyMsg>; ref: bigint; id: bigint; alive: boolean } | { tag: "RouterSnapshot"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "RouterChaos"; replyTo: Pid<RaftReplyMsg>; ref: bigint; dropEvery: bigint; dupEvery: bigint; reorderEvery: bigint } | { tag: "RouterStats"; replyTo: Pid<RaftReplyMsg>; ref: bigint } | { tag: "RouterStoreDone"; tok: bigint; ok: boolean } | { tag: "RouterStop"; replyTo: Pid<RaftReplyMsg>; ref: bigint };
  export function RouterAttach(nodes: ReadonlyMap<bigint, Pid<RaftNodeMsg>>): RaftRouterControl { return { tag: "RouterAttach", nodes }; }
  export function RouterRpc(from: bigint, to: bigint, rpc: RaftRpc): RaftRouterControl { return { tag: "RouterRpc", from, to, rpc }; }
  export function RouterRole(id: bigint, term: bigint, role: RaftRole): RaftRouterControl { return { tag: "RouterRole", id, term, role }; }
  export function RouterVoters(voters: readonly bigint[]): RaftRouterControl { return { tag: "RouterVoters", voters }; }
  export function RouterNewRef(replyTo: Pid<RaftReplyMsg>): RaftRouterControl { return { tag: "RouterNewRef", replyTo }; }
  export function RouterClient(replyTo: Pid<RaftReplyMsg>, ref: bigint, target: bigint, req: RaftClientReq): RaftRouterControl { return { tag: "RouterClient", replyTo, ref, target, req }; }
  export function RouterInspect(replyTo: Pid<RaftReplyMsg>, ref: bigint, id: bigint): RaftRouterControl { return { tag: "RouterInspect", replyTo, ref, id }; }
  export function RouterNodeVoters(replyTo: Pid<RaftReplyMsg>, ref: bigint, id: bigint): RaftRouterControl { return { tag: "RouterNodeVoters", replyTo, ref, id }; }
  export function RouterGetVoters(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftRouterControl { return { tag: "RouterGetVoters", replyTo, ref }; }
  export function RouterSpawnNode(replyTo: Pid<RaftReplyMsg>, ref: bigint, id: bigint): RaftRouterControl { return { tag: "RouterSpawnNode", replyTo, ref, id }; }
  export function RouterLeader(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftRouterControl { return { tag: "RouterLeader", replyTo, ref }; }
  export function RouterPartition(replyTo: Pid<RaftReplyMsg>, ref: bigint, groupA: readonly bigint[], groupB: readonly bigint[]): RaftRouterControl { return { tag: "RouterPartition", replyTo, ref, groupA, groupB }; }
  export function RouterHeal(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftRouterControl { return { tag: "RouterHeal", replyTo, ref }; }
  export function RouterAlive(replyTo: Pid<RaftReplyMsg>, ref: bigint, id: bigint, alive: boolean): RaftRouterControl { return { tag: "RouterAlive", replyTo, ref, id, alive }; }
  export function RouterSnapshot(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftRouterControl { return { tag: "RouterSnapshot", replyTo, ref }; }
  export function RouterChaos(replyTo: Pid<RaftReplyMsg>, ref: bigint, dropEvery: bigint, dupEvery: bigint, reorderEvery: bigint): RaftRouterControl { return { tag: "RouterChaos", replyTo, ref, dropEvery, dupEvery, reorderEvery }; }
  export function RouterStats(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftRouterControl { return { tag: "RouterStats", replyTo, ref }; }
  export function RouterStoreDone(tok: bigint, ok: boolean): RaftRouterControl { return { tag: "RouterStoreDone", tok, ok }; }
  export function RouterStop(replyTo: Pid<RaftReplyMsg>, ref: bigint): RaftRouterControl { return { tag: "RouterStop", replyTo, ref }; }

  /** Packed replies carry the two routing ids alongside the reply itself. */
  export type RaftRouterMsg = RaftRouterControl | rw.Packedappend;

  /** Opaque handle to a running Raft transport router and its replica actors. */
  export interface RaftCluster {
    readonly size: bigint;
    readonly router: Pid<RaftRouterMsg>;
  }

  /** A leader-side client write waiting for its log index to commit in the recorded term. */
  export interface RaftPendWrite {
    readonly term: bigint;
    readonly replyTo: Pid<RaftReplyMsg>;
    readonly ref: bigint;
  }

  /** A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later. */
  export interface RaftPendRead {
    readonly round: bigint;
    readonly replyTo: Pid<RaftReplyMsg>;
    readonly ref: bigint;
    readonly key: string;
  }

  /** Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls. */
  export interface RaftNodeRt {
    readonly st: RaftNodeState;
    readonly n: bigint;
    readonly router: Pid<RaftRouterMsg>;
    readonly votes: ReadonlyMap<bigint, boolean>;
    readonly leaderHint: bigint;
    readonly round: bigint;
    readonly acked: ReadonlyMap<bigint, bigint>;
    readonly pendW: ReadonlyMap<bigint, RaftPendWrite>;
    readonly pendR: readonly RaftPendRead[];
    readonly down: boolean;
    readonly idle: bigint;
    readonly leaderIdle: bigint;
    readonly ticker: Pid<RaftTickMsg> | null;
    readonly voters: readonly bigint[];
    readonly snapVoters: readonly bigint[];
    readonly configIndex: bigint;
    readonly store: Pid<rs.Raftstoremsg> | null;
    readonly storeSeq: bigint;
  }

  /** Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos. */
  export interface RaftRouterSt {
    readonly n: bigint;
    readonly nodes: ReadonlyMap<bigint, Pid<RaftNodeMsg>>;
    readonly voters: readonly bigint[];
    readonly initVoters: readonly bigint[];
    readonly store: Pid<rs.Raftstoremsg> | null;
    readonly groups: ReadonlyMap<bigint, bigint>;
    readonly alive: ReadonlyMap<bigint, boolean>;
    readonly terms: ReadonlyMap<bigint, bigint>;
    readonly roles: ReadonlyMap<bigint, RaftRole>;
    readonly cachedLeader: bigint;
    readonly nextRef: bigint;
    readonly dropEvery: bigint;
    readonly dupEvery: bigint;
    readonly reorderEvery: bigint;
    readonly counterOffset: bigint;
    readonly heldFrom: bigint;
    readonly heldTo: bigint;
    readonly held: RaftTransport | null;
    readonly statFwd: bigint;
    readonly statDrop: bigint;
    readonly statDup: bigint;
    readonly statReord: bigint;
  }

  /** Thread a struct through a sequence of (setter-fn value) updates in left-to-right order. */
  // macro
  export function setSt(st: unknown, ...updates: readonly unknown[]): unknown {
    const go = ((self, acc, us) => {
      if ((us === null)) {
        return acc;
      } else {
        return self(self, [head(head(us)), acc, head(tail(head(us)))], tail(us));
      }
    });
    return go(go, st, updates);
  }

  /** Emit a correlated router control RPC allocating ref via new-ref and awaiting reply up to 2000 ms. */
  // macro
  export function rcall(cluster: unknown, msgCtor: unknown, ...args: readonly unknown[]): unknown {
    return [
      sym("let"),
      [[sym("__ref"), [sym("new-ref"), cluster]]],
      [
        sym("router-call"),
        cluster,
        sym("__ref"),
        cons(msgCtor, cons([sym("self")], cons(sym("__ref"), args))),
        2000n
      ]
    ];
  }

  /** Emit a correlated router RPC and extract one RaftResult variant, returning default on nil or mismatch. */
  // macro
  export function rcallAs(cluster: unknown, msgCtor: unknown, args: unknown, default_: unknown, pat: unknown, expr: unknown): unknown {
    return [
      sym("let"),
      [[sym("__res"), cons(sym("rcall"), cons(cluster, cons(msgCtor, args)))]],
      [
        sym("if"),
        [sym("null"), sym("__res")],
        default_,
        [sym("match"), sym("__res"), [pat, expr], [sym("_"), default_]]
      ]
    ];
  }

  /**
   * Deterministic staggered election timeout in ticks (6..6+2(n-1) in-memory, 10..10+4(n-1) persistent), rotated by term.
   * so replicas rarely split votes.
   */
  // local
  function electionTicks(st: RaftNodeState, n: bigint, hasStore: boolean): bigint {
    const slots = ((n > 0n) ? n : 1n);
    const r0 = al_mod((raftnodestateId(st) & 1152921504606846975n), slots);
    const r1 = al_mod((raftnodestateTerm(st) & 1152921504606846975n), slots);
    return al_wrap((rw.minElectionTicksFor(hasStore) + al_wrap((rw.electionStaggerFor(hasStore) * al_mod(al_wrap((r0 + al_wrap((3n * r1)))), slots)))));
  }

  /** Return true when votes form a strict majority of total replicas without 61-bit multiply overflow. */
  export function raftMajority(votes: bigint, total: bigint): boolean {
    return (al_bool((total > 0n)) && al_bool((votes > al_wrap(al_div(total, 2n)))));
  }

  /** Compare candidate and voter log tails using Raft's term-first ordering. */
  export function raftLogUpToDate(candidateTerm: bigint, candidateIndex: bigint, voterTerm: bigint, voterIndex: bigint): boolean {
    return (
      al_bool((candidateTerm > voterTerm)) ||
      (al_bool((candidateTerm === voterTerm)) && al_bool((candidateIndex >= voterIndex)))
    );
  }

  /** Return the term at an absolute index honoring the snapshot boundary, or -1 when absent. */
  export function raftTermAt(st: RaftNodeState, index: bigint): bigint {
    const snap = raftnodestateSnapshotIndex(st);
    if ((index < snap)) {
      return -1n;
    } else if ((index === snap)) {
      return raftnodestateSnapshotTerm(st);
    } else if ((index > raftnodestateLastIndex(st))) {
      return -1n;
    } else if ((index === raftnodestateLastIndex(st))) {
      return raftnodestateLastTerm(st);
    } else {
      const entry = al_map_get_or(raftnodestateLog(st), index, null);
      if ((entry === null)) {
        return -1n;
      } else {
        return raftlogentryTerm(entry);
      }
    }
  }

  /** Count entries retained after the snapshot boundary. */
  export function raftLogLength(st: RaftNodeState): bigint {
    return al_wrap((raftnodestateLastIndex(st) - raftnodestateSnapshotIndex(st)));
  }

  /** Collect retained entries with indices in [from, to] into a chronological list (wrap-safe). */
  // local
  function logRange(m: ReadonlyMap<bigint, RaftLogEntry>, from: bigint, to: bigint, acc: readonly RaftLogEntry[]): readonly RaftLogEntry[] {
    if ((to < from)) {
      return acc;
    } else {
      const e = al_map_get_or(m, to, null);
      const acc1 = ((e === null) ? acc : cons(e, acc));
      if ((to === from)) {
        return acc1;
      } else {
        return logRange(m, from, al_wrap((to - 1n)), acc1);
      }
    }
  }

  /** Return every retained entry of a replica as a chronological list (tests and inspection). */
  export function raftLogEntries(st: RaftNodeState): readonly RaftLogEntry[] {
    const snap = raftnodestateSnapshotIndex(st);
    const last = raftnodestateLastIndex(st);
    if ((last <= snap)) {
      return null;
    } else {
      return logRange(raftnodestateLog(st), al_wrap((snap + 1n)), last, null);
    }
  }

  /** Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1). */
  // local
  function logCopyRange(src: ReadonlyMap<bigint, RaftLogEntry>, from: bigint, to: bigint, acc: ReadonlyMap<bigint, RaftLogEntry>): ReadonlyMap<bigint, RaftLogEntry> {
    if ((from > to)) {
      return acc;
    } else {
      const acc1 = (src.has(from) ? mapPut(acc, from, (src.get(from) ?? null)) : acc);
      if ((from === to)) {
        return acc1;
      } else {
        return logCopyRange(src, al_wrap((from + 1n)), to, acc1);
      }
    }
  }

  /** Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1). */
  // local
  function logDropRange(m: ReadonlyMap<bigint, RaftLogEntry>, from: bigint, to: bigint): ReadonlyMap<bigint, RaftLogEntry> {
    if ((from > to)) {
      return m;
    } else {
      const m1 = (m.has(from) ? mapDel(m, from) : m);
      if ((from === to)) {
        return m1;
      } else {
        return logDropRange(m1, al_wrap((from + 1n)), to);
      }
    }
  }

  /** Change the indexed log and its cached tail together, allocating just one state record. */
  // local
  function stWithLogTail(st: RaftNodeState, log: ReadonlyMap<bigint, RaftLogEntry>, idx: bigint, term: bigint): RaftNodeState {
    return makeRaftnodestate(
      raftnodestateId(st),
      raftnodestateTerm(st),
      raftnodestateRole(st),
      raftnodestateVotedFor(st),
      log,
      idx,
      term,
      raftnodestateCommitIndex(st),
      raftnodestateLastApplied(st),
      raftnodestateSnapshotIndex(st),
      raftnodestateSnapshotTerm(st),
      raftnodestateSnapshotKv(st),
      raftnodestateKv(st),
      raftnodestateNextIndex(st),
      raftnodestateMatchIndex(st),
      raftnodestateAlive(st)
    );
  }

  /** Append one entry at last-index + 1 in O(log n), updating the cached tail index and term. */
  // local
  function stAppend(st: RaftNodeState, e: RaftLogEntry): RaftNodeState {
    const idx = raftlogentryIndex(e);
    return stWithLogTail(st, mapPut(raftnodestateLog(st), idx, e), idx, raftlogentryTerm(e));
  }

  /** Drop every entry after keep-index (conflict truncation), recomputing the cached tail. */
  // local
  function stTruncateAfter(st: RaftNodeState, keepIndex: bigint): RaftNodeState {
    return stWithLogTail(st, logDropRange(raftnodestateLog(st), al_wrap((keepIndex + 1n)), raftnodestateLastIndex(st)), keepIndex, raftTermAt(st, keepIndex));
  }

  /** Insert chronological entries into an indexed log map. */
  // local
  function logIndexList(entries: readonly RaftLogEntry[], acc: ReadonlyMap<bigint, RaftLogEntry>): ReadonlyMap<bigint, RaftLogEntry> {
    if ((entries === null)) {
      return acc;
    } else {
      return logIndexList(tail(entries), mapPut(acc, raftlogentryIndex(head(entries)), head(entries)));
    }
  }

  /** Return the last entry of a chronological list, or nil when empty. */
  // local
  function listLastEntry(entries: readonly RaftLogEntry[]): RaftLogEntry | null {
    if ((entries === null)) {
      return null;
    } else if ((tail(entries) === null)) {
      return head(entries);
    } else {
      return listLastEntry(tail(entries));
    }
  }

  /** Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles. */
  export function raftRoleOf(role: string): RaftRole {
    switch (role) {
      case sym("follower"):
      {
        return sym("follower");
      }
      case sym("candidate"):
      {
        return sym("candidate");
      }
      case sym("leader"):
      {
        return sym("leader");
      }
      default:
      {
        throw new Error(("raft: unknown role: " + al_str(role)));
      }
    }
  }

  /** Build a replica from a chronological entry list and validate the caller's role symbol. */
  export function raftMakeNode(id: bigint, term: bigint, role0: string, votedFor: bigint | null, entries: readonly RaftLogEntry[], commitIndex: bigint, snapIdx: bigint, snapTerm: bigint): RaftNodeState {
    const role = raftRoleOf(role0);
    const last = listLastEntry(entries);
    const lastIndex = ((last === null) ? snapIdx : raftlogentryIndex(last));
    const lastTerm = ((last === null) ? snapTerm : raftlogentryTerm(last));
    return makeRaftnodestate(
      id,
      term,
      role,
      votedFor,
      logIndexList(entries, new Map()),
      lastIndex,
      lastTerm,
      commitIndex,
      snapIdx,
      snapIdx,
      snapTerm,
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      true
    );
  }

  /** Update term, step down to follower, and clear voted-for when rpc-term exceeds current term. */
  // local
  function stepDownIfHigher(st: RaftNodeState, rpcTerm: bigint): RaftNodeState {
    if ((rpcTerm > raftnodestateTerm(st))) {
      return setSt(st, raftnodestateWithTerm(rpcTerm), raftnodestateWithRole(sym("follower")), raftnodestateWithVotedFor(null));
    } else {
      return st;
    }
  }

  /** Transition a replica to follower in its current term without clearing voted-for. */
  // local
  function becomeFollower(st: RaftNodeState): RaftNodeState {
    if (al_eq(raftnodestateRole(st), sym("follower"))) {
      return st;
    } else {
      return raftnodestateWithRole(st, sym("follower"));
    }
  }

  /** Apply one replicated key/value command atomically, returning updated map and CAS status. */
  // local
  function applyCommandRes(kv: ReadonlyMap<string, string>, cmd: RaftCommand): [ReadonlyMap<string, string>, boolean] {
    const tag = al_at(cmd, 0n);
    const key = al_at(cmd, 1n);
    if (al_eq(tag, sym("put"))) {
      return cons(mapPut(kv, key, al_at(cmd, 2n)), true);
    } else if (al_eq(tag, sym("del"))) {
      return cons((kv.has(key) ? mapDel(kv, key) : kv), true);
    } else if (al_eq(tag, sym("cas"))) {
      if ((kv.has(key) && al_equal((kv.get(key) ?? null), al_at(cmd, 2n)))) {
        return cons(mapPut(kv, key, al_at(cmd, 3n)), true);
      } else {
        return cons(kv, null);
      }
    } else {
      return cons(kv, true);
    }
  }

  /** Advance the application cursor and its KV image in one state allocation. */
  // local
  function stWithApplied(st: RaftNodeState, idx: bigint, kv: ReadonlyMap<string, string>): RaftNodeState {
    return makeRaftnodestate(
      raftnodestateId(st),
      raftnodestateTerm(st),
      raftnodestateRole(st),
      raftnodestateVotedFor(st),
      raftnodestateLog(st),
      raftnodestateLastIndex(st),
      raftnodestateLastTerm(st),
      raftnodestateCommitIndex(st),
      idx,
      raftnodestateSnapshotIndex(st),
      raftnodestateSnapshotTerm(st),
      raftnodestateSnapshotKv(st),
      kv,
      raftnodestateNextIndex(st),
      raftnodestateMatchIndex(st),
      raftnodestateAlive(st)
    );
  }

  /** Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed. */
  // local
  function applyCollect(st: RaftNodeState, collect: boolean, results: readonly [bigint, boolean][]): [RaftNodeState, readonly [bigint, boolean][]] {
    const idx = al_wrap((raftnodestateLastApplied(st) + 1n));
    const e = ((idx <= raftnodestateCommitIndex(st)) ? (raftnodestateLog(st).get(idx) ?? null) : null);
    if ((e === null)) {
      return cons(st, results);
    } else {
      const res = applyCommandRes(raftnodestateKv(st), raftlogentryCmd(e));
      return applyCollect(stWithApplied(st, idx, res[0]), collect, (al_truthy(collect) ? cons(cons(idx, res[1]), results) : results));
    }
  }

  /** Advance last-applied up to commit-index, applying newly committed entries to kv. */
  export function raftApplyCommitted(st: RaftNodeState): RaftNodeState {
    return head(applyCollect(st, null, null));
  }

  /** Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules. */
  export function raftRequestVote(st: RaftNodeState, candidate: bigint, term: bigint, lastTerm: bigint, lastIndex: bigint): [RaftNodeState, boolean] {
    if (((term < raftnodestateTerm(st)) ||
      (term < 0n) ||
      (term >= 1152921504606846974n) ||
      (candidate < 0n) ||
      (lastTerm < 0n) ||
      (lastTerm > term) ||
      (lastIndex < 0n) ||
      (lastIndex >= 1152921504606846974n))) {
      return cons(st, null);
    } else {
      const st1 = stepDownIfHigher(st, term);
      const vf = raftnodestateVotedFor(st1);
      const voteOk = (al_bool((vf === null)) || al_bool((vf === candidate)));
      const logOk = raftLogUpToDate(lastTerm, lastIndex, raftnodestateLastTerm(st1), raftnodestateLastIndex(st1));
      const grant = (al_truthy(voteOk) ? logOk : null);
      if (al_truthy(grant)) {
        const voted = raftnodestateWithVotedFor(st1, candidate);
        return cons(((candidate === raftnodestateId(st1)) ? voted : becomeFollower(voted)), true);
      } else {
        return cons(st1, null);
      }
    }
  }

  /** Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote. */
  export function raftHandleVoteReply(st: RaftNodeState, replyTerm: bigint, granted: boolean): [RaftNodeState, boolean] {
    if ((replyTerm >= 1152921504606846974n)) {
      return cons(st, null);
    } else if ((replyTerm > raftnodestateTerm(st))) {
      return cons(stepDownIfHigher(st, replyTerm), null);
    } else {
      return cons(
        st,
        (
          al_truthy(granted)
            ? (
              al_eq(raftnodestateRole(st), sym("candidate")) &&
              al_bool((replyTerm === raftnodestateTerm(st)))
            )
            : null
        )
      );
    }
  }

  /** Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe). */
  export function raftClientAppend(st: RaftNodeState, cmd: RaftCommand): RaftNodeState {
    if ((raftnodestateLastIndex(st) >= 1152921504606846973n)) {
      return st;
    } else {
      const idx = al_wrap((raftnodestateLastIndex(st) + 1n));
      const id = raftnodestateId(st);
      const st1 = stAppend(st, makeRaftlogentry(raftnodestateTerm(st), idx, cmd));
      return raftnodestateWithMatchIndex(
        raftnodestateWithNextIndex(st1, mapPut(raftnodestateNextIndex(st1), id, al_wrap((idx + 1n)))),
        mapPut(raftnodestateMatchIndex(st1), id, idx)
      );
    }
  }

  /**
   * Promote a candidate: reset peer progress and append the current-term no-op entry so the
   * new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
   */
  export function raftBecomeLeader(st: RaftNodeState, n: bigint): RaftNodeState {
    return becomeLeaderVoters(st, rs.votersInit(n));
  }

  /**
   * Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
   * or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
   */
  // local
  function mergeContiguous(st: RaftNodeState, entries: readonly RaftLogEntry[], expectedIndex: bigint, rpcTerm: bigint, prevTerm: bigint): [RaftNodeState, bigint] | null {
    if ((entries === null)) {
      return cons(st, al_wrap((expectedIndex - 1n)));
    } else {
      const e = head(entries);
      const i = raftlogentryIndex(e);
      const et = raftlogentryTerm(e);
      if (((!(i === expectedIndex)) || (et < 0n) || (expectedIndex >= 1152921504606846974n))) {
        return null;
      } else {
        const snap = raftnodestateSnapshotIndex(st);
        const last = raftnodestateLastIndex(st);
        const nextExp = al_wrap((expectedIndex + 1n));
        if ((i < snap)) {
          return mergeContiguous(st, tail(entries), nextExp, rpcTerm, prevTerm);
        } else if (((et > rpcTerm) || (et < prevTerm))) {
          return null;
        } else if ((i === snap)) {
          if ((et === raftnodestateSnapshotTerm(st))) {
            return mergeContiguous(st, tail(entries), nextExp, rpcTerm, et);
          } else {
            return null;
          }
        } else if ((i > al_wrap((last + 1n)))) {
          return null;
        } else if ((i === al_wrap((last + 1n)))) {
          return mergeContiguous(stAppend(st, e), tail(entries), nextExp, rpcTerm, et);
        } else if ((raftTermAt(st, i) === et)) {
          return mergeContiguous(st, tail(entries), nextExp, rpcTerm, et);
        } else if ((i <= raftnodestateCommitIndex(st))) {
          return null;
        } else {
          return mergeContiguous(stAppend(stTruncateAfter(st, al_wrap((i - 1n))), e), tail(entries), nextExp, rpcTerm, et);
        }
      }
    }
  }

  /**
   * Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
   * truncation, and a monotonic commit-index bounded by the last new entry, then apply.
   */
  export function raftAppendEntries(st: RaftNodeState, term: bigint, prevIndex: bigint, prevTerm: bigint, entries: readonly RaftLogEntry[], leaderCommit: bigint): [RaftNodeState, boolean] {
    if (((term < raftnodestateTerm(st)) || (term >= 1152921504606846974n))) {
      return cons(st, null);
    } else {
      const st1 = becomeFollower(stepDownIfHigher(st, term));
      if (((prevIndex < 0n) ||
        (prevIndex >= 1152921504606846974n) ||
        (prevTerm < 0n) ||
        (prevTerm > term) ||
        (prevIndex > raftnodestateLastIndex(st1)))) {
        return cons(st1, null);
      } else if (((prevIndex >= raftnodestateSnapshotIndex(st1)) && (!(raftTermAt(st1, prevIndex) === prevTerm)))) {
        return cons(st1, null);
      } else {
        const res = mergeContiguous(st1, entries, al_wrap((prevIndex + 1n)), term, prevTerm);
        if ((res === null)) {
          return cons(st1, null);
        } else {
          const merged = head(res);
          const lastNew = tail(res);
          const oldCommit = raftnodestateCommitIndex(merged);
          const cand = ((leaderCommit < lastNew) ? leaderCommit : lastNew);
          const newCommit = ((cand > oldCommit) ? cand : oldCommit);
          const st2 = ((newCommit > oldCommit) ? raftnodestateWithCommitIndex(merged, newCommit) : merged);
          return cons(((newCommit > raftnodestateLastApplied(st2)) ? raftApplyCommitted(st2) : st2), true);
        }
      }
    }
  }

  /** Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries. */
  export function raftAdvanceCommit(st: RaftNodeState, n: bigint): RaftNodeState {
    return raftApplyCommitted(advanceCommitVoters(st, rs.votersInit(n), raftnodestateLastIndex(st)));
  }

  /** Handle AppendEntriesReply on a leader and apply any newly committed entries. */
  export function raftHandleAppendReply(st: RaftNodeState, peer: bigint, replyTerm: bigint, success: boolean, matchIdx: bigint, clusterSize: bigint): RaftNodeState {
    return raftApplyCommitted(appendReplyVoters(st, peer, replyTerm, success, matchIdx, rs.votersInit(clusterSize)));
  }

  /**
   * Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
   * retain the log suffix only when the snapshot's last entry matches the local log.
   */
  export function raftInstallSnapshot(st: RaftNodeState, term: bigint, lastIncludedIndex: bigint, lastIncludedTerm: bigint, snapKv: ReadonlyMap<string, string>): [RaftNodeState, boolean] {
    if (((term < raftnodestateTerm(st)) ||
      (term >= 1152921504606846974n) ||
      (lastIncludedIndex <= 0n) ||
      (lastIncludedIndex >= 1152921504606846974n) ||
      (lastIncludedTerm < 0n) ||
      (lastIncludedTerm > term))) {
      return cons(st, null);
    } else {
      const st1 = becomeFollower(stepDownIfHigher(st, term));
      if (((lastIncludedIndex <= raftnodestateCommitIndex(st1)) ||
        (lastIncludedIndex <= raftnodestateSnapshotIndex(st1)))) {
        return cons(st1, true);
      } else {
        const sameEntry = al_bool((raftTermAt(st1, lastIncludedIndex) === lastIncludedTerm));
        const newLog = (
          al_truthy(sameEntry)
            ? (
              (lastIncludedIndex === raftnodestateLastIndex(st1))
                ? new Map()
                : logDropRange(raftnodestateLog(st1), al_wrap((raftnodestateSnapshotIndex(st1) + 1n)), lastIncludedIndex)
            )
            : new Map()
        );
        const lastIndex = (al_truthy(sameEntry) ? raftnodestateLastIndex(st1) : lastIncludedIndex);
        const lastTerm = (al_truthy(sameEntry) ? raftnodestateLastTerm(st1) : lastIncludedTerm);
        return cons(
          makeRaftnodestate(
            raftnodestateId(st1),
            raftnodestateTerm(st1),
            sym("follower"),
            raftnodestateVotedFor(st1),
            newLog,
            lastIndex,
            lastTerm,
            lastIncludedIndex,
            lastIncludedIndex,
            lastIncludedIndex,
            lastIncludedTerm,
            snapKv,
            snapKv,
            raftnodestateNextIndex(st1),
            raftnodestateMatchIndex(st1),
            raftnodestateAlive(st1)
          ),
          true
        );
      }
    }
  }

  /** Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits. */
  export function raftHandleSnapshotReply(st: RaftNodeState, peer: bigint, replyTerm: bigint, success: boolean, snapIndex: bigint, clusterSize: bigint): RaftNodeState {
    return raftApplyCommitted(snapshotReplyVoters(st, peer, replyTerm, success, snapIndex, rs.votersInit(clusterSize)));
  }

  /**
   * Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
   * O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
   */
  export function raftCompactLog(st: RaftNodeState): RaftNodeState {
    const st1 = ((raftnodestateCommitIndex(st) > raftnodestateLastApplied(st)) ? raftApplyCommitted(st) : st);
    const idx = raftnodestateLastApplied(st1);
    const snap = raftnodestateSnapshotIndex(st1);
    const tm = raftTermAt(st1, idx);
    if (((idx <= snap) || (tm < 0n))) {
      return st1;
    } else {
      const last = raftnodestateLastIndex(st1);
      const newLog = ((idx === last) ? new Map() : ((al_wrap((last - idx)) < al_wrap((idx - snap))) ? logCopyRange(raftnodestateLog(st1), al_wrap((idx + 1n)), last, new Map()) : logDropRange(raftnodestateLog(st1), al_wrap((snap + 1n)), idx)));
      return raftnodestateWithSnapshotKv(
        raftnodestateWithSnapshotTerm(
          raftnodestateWithSnapshotIndex(raftnodestateWithLog(st1, newLog), idx),
          tm
        ),
        raftnodestateKv(st1)
      );
    }
  }

  /**
   * ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
   * from its current term, so its commit-index covers every previously committed write.
   */
  export function raftReadReady(st: RaftNodeState): boolean {
    return (
      al_eq(raftnodestateRole(st), sym("leader")) &&
      al_bool((raftTermAt(st, raftnodestateCommitIndex(st)) === raftnodestateTerm(st)))
    );
  }

  /** True when command cmd is a Raft §6 membership configuration entry. */
  // local
  function configCmdP(cmd: RaftCommand): boolean {
    const tag = al_at(cmd, 0n);
    return (al_eq(tag, sym("cfg-add")) || al_eq(tag, sym("cfg-rem")));
  }

  /** Apply one config entry to voter list vs. */
  // local
  function applyCfgCmd(vs: readonly bigint[], cmd: RaftCommand): readonly bigint[] {
    const tag = al_at(cmd, 0n);
    const nid = rs.parseNodeId(al_at(cmd, 1n));
    if ((nid < 0n)) {
      return vs;
    } else if (al_eq(tag, sym("cfg-add"))) {
      return rs.votersAdd(vs, nid);
    } else if (al_eq(tag, sym("cfg-rem"))) {
      return rs.votersRem(vs, nid);
    } else {
      return vs;
    }
  }

  /** Replay configuration changes in chronological order, retaining the latest config index. */
  // local
  function replayConfig(es: readonly RaftLogEntry[], vs: readonly bigint[], cidx: bigint): [readonly bigint[], bigint] {
    if ((es === null)) {
      return cons(vs, cidx);
    } else {
      const e = head(es);
      const cmd = raftlogentryCmd(e);
      if (al_truthy(configCmdP(cmd))) {
        return replayConfig(tail(es), applyCfgCmd(vs, cmd), raftlogentryIndex(e));
      } else {
        return replayConfig(tail(es), vs, cidx);
      }
    }
  }

  /** Recompute active voters and latest config index from snapshot voters and retained log. */
  // local
  function recomputeConfig(snapVoters: readonly bigint[], st: RaftNodeState): [readonly bigint[], bigint] {
    return replayConfig(raftLogEntries(st), snapVoters, 0n);
  }

  /** Convert RaftLogEntry list into WalEntry list for disk persistence. */
  // local
  function entriesToWal(es: readonly RaftLogEntry[], acc: readonly rs.Walentry[]): readonly rs.Walentry[] {
    if ((es === null)) {
      return reverse(acc);
    } else {
      const e = head(es);
      const c = raftlogentryCmd(e);
      return entriesToWal(tail(es), cons(
        rs.makeWalentry(
          raftlogentryTerm(e),
          raftlogentryIndex(e),
          al_at(c, 0n),
          al_at(c, 1n),
          al_at(c, 2n),
          al_at(c, 3n)
        ),
        acc
      ));
    }
  }

  /** Convert recovered WalEntry list into RaftLogEntry list. */
  // local
  function walToEntries(es: readonly rs.Walentry[], acc: readonly RaftLogEntry[]): readonly RaftLogEntry[] {
    if ((es === null)) {
      return reverse(acc);
    } else {
      const e = head(es);
      return walToEntries(tail(es), cons(
        makeRaftlogentry(
          rs.walentryTerm(e),
          rs.walentryIndex(e),
          [rs.walentryTag(e), rs.walentryKey(e), rs.walentryV1(e), rs.walentryV2(e)]
        ),
        acc
      ));
    }
  }

  /** One-shot proxy awaiting one RaftStoreReply and delivering it to a replica actor mailbox. */
  // local
  /** @caps !actors */
  function storeAwaitForward(back: Pid<RaftNodeMsg>, tok: bigint): string {
    const rep = (() => {
      const __xar_msg = recvTimeout(10000n); // recv-match
      if (__xar_msg === null) {
        return rs.storeack(null, "store timeout");
      } else {
        const __xar_m = __xar_msg[1];
        const r = __xar_m;
        return r;
      }
    })();
    send(back, NodeStoreDone(tok, rep));
    return sym("done");
  }

  /** One-shot proxy for StoreInitNode. */
  // local
  /** @caps !actors */
  function proxyInit(store: Pid<rs.Raftstoremsg>, nid: bigint, vs: readonly bigint[], back: Pid<RaftNodeMsg>, tok: bigint): string {
    send(store, rs.storeinitnode(nid, vs, self()));
    return storeAwaitForward(back, tok);
  }

  /** One-shot proxy for StoreSaveMeta. */
  // local
  /** @caps !actors */
  function proxyMeta(store: Pid<rs.Raftstoremsg>, nid: bigint, term: bigint, vf: bigint | null, vs: readonly bigint[], baseVs: readonly bigint[], back: Pid<RaftNodeMsg>, tok: bigint): string {
    send(store, rs.storesavemeta(nid, term, vf, vs, baseVs, self()));
    return storeAwaitForward(back, tok);
  }

  /** One-shot proxy for StoreAppend. */
  // local
  /** @caps !actors */
  function proxyAppend(store: Pid<rs.Raftstoremsg>, nid: bigint, es: readonly rs.Walentry[], back: Pid<RaftNodeMsg>, tok: bigint): string {
    send(store, rs.storeappend(nid, es, self()));
    return storeAwaitForward(back, tok);
  }

  /** One-shot proxy for StoreTruncate. */
  // local
  /** @caps !actors */
  function proxyTrunc(store: Pid<rs.Raftstoremsg>, nid: bigint, keep: bigint, back: Pid<RaftNodeMsg>, tok: bigint): string {
    send(store, rs.storetruncate(nid, keep, self()));
    return storeAwaitForward(back, tok);
  }

  /** One-shot proxy for StoreSaveSnap. */
  // local
  /** @caps !actors */
  function proxySnap(store: Pid<rs.Raftstoremsg>, nid: bigint, term: bigint, vf: bigint | null, vs: readonly bigint[], sidx: bigint, sterm: bigint, svs: readonly bigint[], skv: ReadonlyMap<string, string>, rem: readonly rs.Walentry[], back: Pid<RaftNodeMsg>, tok: bigint): string {
    send(store, rs.storesavesnap(nid, term, vf, vs, sidx, sterm, svs, skv, rem, self()));
    return storeAwaitForward(back, tok);
  }

  /** One-shot proxy for StoreCloseNode. */
  // local
  /** @caps !actors */
  function proxyClose(store: Pid<rs.Raftstoremsg>, nid: bigint, back: Pid<RaftNodeMsg>, tok: bigint): string {
    send(store, rs.storeclosenode(nid, self()));
    return storeAwaitForward(back, tok);
  }

  /** One-shot proxy for StoreShutdown used by the router on cluster stop. */
  // local
  /** @caps !actors */
  function proxyShutdown(store: Pid<rs.Raftstoremsg>, back: Pid<RaftRouterMsg>, tok: bigint): string {
    send(store, rs.storeshutdown(self()));
    const ok = (() => {
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if (false) {
          return b;
        }
        return null;
      }
    })();
    send(back, RouterStoreDone(tok, ok));
    return sym("done");
  }

  /**
   * Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
   * so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
   */
  // local
  /** @caps !actors */
  function drainStaleTicks(rem: bigint): boolean {
    if ((rem <= 0n)) {
      return true;
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return true;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "NodeTick")) {
          return drainStaleTicks(al_wrap((rem - 1n)));
        }
        return null;
      }
    }
  }

  /** Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages. */
  // local
  /** @caps !actors */
  function awaitNodeStore(tok: bigint): rs.Raftstorereply {
    const rep = (() => {
      const __xar_msg = recvTimeout(10000n); // recv-match
      if (__xar_msg === null) {
        return rs.storeack(null, "store reply timeout");
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "NodeStoreDone")) {
          const t0 = __xar_m.tok;
          const rep = __xar_m.rep;
          if ((t0 === tok)) {
            return rep;
          }
        }
        return null;
      }
    })();
    drainStaleTicks(256n);
    return rep;
  }

  /** Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout). */
  // local
  function storeAckOk(rep: rs.Raftstorereply): boolean {
    const __xar_m = rep;
    if (false) {
      return ok;
    }
    return null;
  }

  /** Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok). */
  // local
  /** @caps !actors */
  function persistMeta(rt: RaftNodeRt): [RaftNodeRt, boolean] {
    const store = raftnodertStore(rt);
    if ((store === null)) {
      return cons(rt, true);
    } else {
      const st = raftnodertSt(rt);
      const tok = al_wrap((raftnodertStoreSeq(rt) + 1n));
      spawn(
        proxyMeta,
        [
          store,
          raftnodestateId(st),
          raftnodestateTerm(st),
          raftnodestateVotedFor(st),
          raftnodertVoters(rt),
          raftnodertSnapVoters(rt),
          self(),
          tok
        ]
      );
      return cons(raftnodertWithStoreSeq(rt, tok), storeAckOk(awaitNodeStore(tok)));
    }
  }

  /** Persist appended log entries synchronously; returns (cons rt ok). */
  // local
  /** @caps !actors */
  function persistAppend(rt: RaftNodeRt, es: readonly RaftLogEntry[]): [RaftNodeRt, boolean] {
    const store = raftnodertStore(rt);
    if (((store === null) || (es === null))) {
      return cons(rt, true);
    } else {
      const tok = al_wrap((raftnodertStoreSeq(rt) + 1n));
      spawn(proxyAppend, [store, raftnodestateId(raftnodertSt(rt)), entriesToWal(es, null), self(), tok]);
      return cons(raftnodertWithStoreSeq(rt, tok), storeAckOk(awaitNodeStore(tok)));
    }
  }

  /** Persist a conflict truncation record synchronously; returns (cons rt ok). */
  // local
  /** @caps !actors */
  function persistTruncate(rt: RaftNodeRt, keepIdx: bigint): [RaftNodeRt, boolean] {
    const store = raftnodertStore(rt);
    if ((store === null)) {
      return cons(rt, true);
    } else {
      const tok = al_wrap((raftnodertStoreSeq(rt) + 1n));
      spawn(proxyTrunc, [store, raftnodestateId(raftnodertSt(rt)), keepIdx, self(), tok]);
      return cons(raftnodertWithStoreSeq(rt, tok), storeAckOk(awaitNodeStore(tok)));
    }
  }

  /** Persist snapshot + compacted WAL atomically; returns (cons rt ok). */
  // local
  /** @caps !actors */
  function persistSnap(rt: RaftNodeRt): [RaftNodeRt, boolean] {
    const store = raftnodertStore(rt);
    if ((store === null)) {
      return cons(rt, true);
    } else {
      const st = raftnodertSt(rt);
      const tok = al_wrap((raftnodertStoreSeq(rt) + 1n));
      const rem = entriesToWal(raftLogEntries(st), null);
      spawn(
        proxySnap,
        [
          store,
          raftnodestateId(st),
          raftnodestateTerm(st),
          raftnodestateVotedFor(st),
          raftnodertVoters(rt),
          raftnodestateSnapshotIndex(st),
          raftnodestateSnapshotTerm(st),
          raftnodertSnapVoters(rt),
          raftnodestateSnapshotKv(st),
          rem,
          self(),
          tok
        ]
      );
      return cons(raftnodertWithStoreSeq(rt, tok), storeAckOk(awaitNodeStore(tok)));
    }
  }

  /** Close a replica's WAL descriptor cleanly on crash simulation. */
  // local
  /** @caps !actors */
  function persistClose(rt: RaftNodeRt): RaftNodeRt {
    const store = raftnodertStore(rt);
    if ((store === null)) {
      return rt;
    } else {
      const tok = al_wrap((raftnodertStoreSeq(rt) + 1n));
      spawn(proxyClose, [store, raftnodestateId(raftnodertSt(rt)), self(), tok]);
      awaitNodeStore(tok);
      return raftnodertWithStoreSeq(rt, tok);
    }
  }

  /** Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base. */
  // local
  /** @caps !actors */
  function persistRecover(rt: RaftNodeRt): [RaftNodeRt, boolean] {
    const store = raftnodertStore(rt);
    if ((store === null)) {
      return cons(rt, true);
    } else {
      const st0 = raftnodertSt(rt);
      const nid = raftnodestateId(st0);
      const tok = al_wrap((raftnodertStoreSeq(rt) + 1n));
      const rt0 = raftnodertWithStoreSeq(rt, tok);
      spawn(proxyInit, [store, nid, raftnodertSnapVoters(rt0), self(), tok]);
      const __xar_m = awaitNodeStore(tok);
      if (false) {
        const entries = walToEntries(rs.raftrecoveredEntries(rec), null);
        const sidx = rs.raftrecoveredSnapIndex(rec);
        const sterm = rs.raftrecoveredSnapTerm(rec);
        const skv = rs.raftrecoveredSnapKv(rec);
        const svs = rs.raftrecoveredSnapVoters(rec);
        const last = listLastEntry(entries);
        const lidx = ((last === null) ? sidx : raftlogentryIndex(last));
        const lterm = ((last === null) ? sterm : raftlogentryTerm(last));
        const st1 = makeRaftnodestate(
          nid,
          rs.raftrecoveredTerm(rec),
          sym("follower"),
          rs.raftrecoveredVotedFor(rec),
          logIndexList(entries, new Map()),
          lidx,
          lterm,
          sidx,
          sidx,
          sidx,
          sterm,
          skv,
          skv,
          new Map(),
          new Map(),
          true
        );
        const cfg = recomputeConfig(svs, st1);
        const vs = ((cfg[0] === null) ? rs.raftrecoveredVoters(rec) : cfg[0]);
        const rt1 = setSt(rt0, raftnodertWithSt(st1), raftnodertWithVoters(vs), raftnodertWithSnapVoters(svs), raftnodertWithConfigIndex(cfg[1]), raftnodertWithN(al_len(vs)));
        return cons(rt1, true);
      }
      return cons(rt0, null);
    }
  }

  /** Count voters in vs whose match-index is at least idx (leader counts itself only if in vs). */
  // local
  function countReplicatedVoters(vs: readonly bigint[], idx: bigint, leaderId: bigint, leaderLast: bigint, matchMap: ReadonlyMap<bigint, bigint>, acc: bigint): bigint {
    if ((vs === null)) {
      return acc;
    } else {
      const id = head(vs);
      const mi = ((id === leaderId) ? leaderLast : al_map_get_or(matchMap, id, 0n));
      return countReplicatedVoters(tail(vs), idx, leaderId, leaderLast, matchMap, ((mi >= idx) ? al_wrap((acc + 1n)) : acc));
    }
  }

  /** Scan current-term entries downward from start-idx for the highest majority-replicated index over vs. */
  // local
  function findFigure8CommitVoters(st: RaftNodeState, vs: readonly bigint[], curTerm: bigint, curCommit: bigint, idx: bigint): bigint {
    if ((idx <= curCommit)) {
      return curCommit;
    } else if ((!(raftTermAt(st, idx) === curTerm))) {
      return curCommit;
    } else if (al_truthy(raftMajority(countReplicatedVoters(vs, idx, raftnodestateId(st), raftnodestateLastIndex(st), raftnodestateMatchIndex(st), 0n), al_len(vs)))) {
      return idx;
    } else {
      return findFigure8CommitVoters(st, vs, curTerm, curCommit, al_wrap((idx - 1n)));
    }
  }

  /** Raise a leader's commit-index under Figure 8 using dynamic voter set vs. */
  // local
  function advanceCommitVoters(st: RaftNodeState, vs: readonly bigint[], startIdx: bigint): RaftNodeState {
    const curCommit = raftnodestateCommitIndex(st);
    if (((!(al_eq(raftnodestateRole(st), sym("leader")))) || (startIdx <= curCommit))) {
      return st;
    } else {
      const best = findFigure8CommitVoters(st, vs, raftnodestateTerm(st), curCommit, startIdx);
      if ((best > curCommit)) {
        return raftnodestateWithCommitIndex(st, best);
      } else {
        return st;
      }
    }
  }

  /** Initialize leader next-index and match-index maps for every voter in vs. */
  // local
  function initLeaderMapsVoters(vs: readonly bigint[], nextVal: bigint, ni: ReadonlyMap<bigint, bigint>, mi: ReadonlyMap<bigint, bigint>): [ReadonlyMap<bigint, bigint>, ReadonlyMap<bigint, bigint>] {
    if ((vs === null)) {
      return cons(ni, mi);
    } else {
      return initLeaderMapsVoters(tail(vs), nextVal, mapPut(ni, head(vs), nextVal), mapPut(mi, head(vs), 0n));
    }
  }

  /** Promote candidate to leader over dynamic voter set vs and append current-term no-op. */
  // local
  function becomeLeaderVoters(st: RaftNodeState, vs: readonly bigint[]): RaftNodeState {
    const maps = initLeaderMapsVoters(vs, al_wrap((raftnodestateLastIndex(st) + 1n)), new Map(), new Map());
    const st1 = raftnodestateWithMatchIndex(
      raftnodestateWithNextIndex(raftnodestateWithRole(st, sym("leader")), maps[0]),
      maps[1]
    );
    return raftClientAppend(st1, [sym("noop"), "", "", ""]);
  }

  /** AppendEntriesReply core using dynamic voter set vs. */
  // local
  function appendReplyVoters(st: RaftNodeState, peer: bigint, replyTerm: bigint, success: boolean, matchIdx: bigint, vs: readonly bigint[]): RaftNodeState {
    if ((replyTerm >= 1152921504606846974n)) {
      return st;
    } else if ((replyTerm > raftnodestateTerm(st))) {
      return stepDownIfHigher(st, replyTerm);
    } else if (((!(al_eq(raftnodestateRole(st), sym("leader")))) || (replyTerm < raftnodestateTerm(st)))) {
      return st;
    } else if (al_truthy(success)) {
      const oldMatch = al_map_get_or(raftnodestateMatchIndex(st), peer, 0n);
      const newMatch = ((matchIdx > oldMatch) ? matchIdx : oldMatch);
      const capped = ((newMatch > raftnodestateLastIndex(st)) ? raftnodestateLastIndex(st) : newMatch);
      const st1 = raftnodestateWithMatchIndex(
        raftnodestateWithNextIndex(st, mapPut(raftnodestateNextIndex(st), peer, al_wrap((capped + 1n)))),
        mapPut(raftnodestateMatchIndex(st), peer, capped)
      );
      if (((capped > oldMatch) && (capped > raftnodestateCommitIndex(st1)))) {
        return advanceCommitVoters(st1, vs, capped);
      } else {
        return st1;
      }
    } else {
      const oldNext = al_map_get_or(raftnodestateNextIndex(st), peer, al_wrap((raftnodestateLastIndex(st) + 1n)));
      const floor = al_wrap((al_map_get_or(raftnodestateMatchIndex(st), peer, 0n) + 1n));
      const hinted = ((matchIdx < 0n) ? 1n : ((matchIdx >= 1152921504606846974n) ? 1152921504606846975n : al_wrap((matchIdx + 1n))));
      const dec = ((hinted < al_wrap((oldNext - 1n))) ? hinted : al_wrap((oldNext - 1n)));
      const next = ((dec > floor) ? dec : floor);
      return raftnodestateWithNextIndex(st, mapPut(raftnodestateNextIndex(st), peer, ((next > 1n) ? next : 1n)));
    }
  }

  /** InstallSnapshotReply core using dynamic voter set vs. */
  // local
  function snapshotReplyVoters(st: RaftNodeState, peer: bigint, replyTerm: bigint, success: boolean, snapIndex: bigint, vs: readonly bigint[]): RaftNodeState {
    if ((replyTerm >= 1152921504606846974n)) {
      return st;
    } else if ((replyTerm > raftnodestateTerm(st))) {
      return stepDownIfHigher(st, replyTerm);
    } else if (((!(al_eq(raftnodestateRole(st), sym("leader")))) ||
      (replyTerm < raftnodestateTerm(st)) ||
      (!al_truthy(success)))) {
      return st;
    } else {
      const oldMatch = al_map_get_or(raftnodestateMatchIndex(st), peer, 0n);
      const lastIdx = raftnodestateLastIndex(st);
      const rawMatch = ((snapIndex > oldMatch) ? snapIndex : oldMatch);
      const capped = ((rawMatch < lastIdx) ? rawMatch : lastIdx);
      const st1 = raftnodestateWithMatchIndex(
        raftnodestateWithNextIndex(st, mapPut(raftnodestateNextIndex(st), peer, al_wrap((capped + 1n)))),
        mapPut(raftnodestateMatchIndex(st), peer, capped)
      );
      if (((capped > oldMatch) && (capped > raftnodestateCommitIndex(st1)))) {
        return advanceCommitVoters(st1, vs, capped);
      } else {
        return st1;
      }
    }
  }

  /** Count votes granted by members of vs. */
  // local
  function countVotesVoters(vs: readonly bigint[], votes: ReadonlyMap<bigint, boolean>, acc: bigint): bigint {
    if ((vs === null)) {
      return acc;
    } else {
      return countVotesVoters(tail(vs), votes, (al_truthy(al_map_get_or(votes, head(vs), null)) ? al_wrap((acc + 1n)) : acc));
    }
  }

  /** Build the initial follower state for one replica. */
  // local
  function initialState(id: bigint): RaftNodeState {
    return makeRaftnodestate(
      id,
      0n,
      sym("follower"),
      null,
      new Map(),
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      true
    );
  }

  /** Send one peer RPC through the transport router. */
  // local
  /** @caps !actors */
  function rtSend(rt: RaftNodeRt, to: bigint, rpc: RaftRpc): boolean {
    send(raftnodertRouter(rt), RouterRpc(raftnodestateId(raftnodertSt(rt)), to, rpc));
    return true;
  }

  /** Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer. */
  // local
  function replicateRpc(rt: RaftNodeRt, peer: bigint, round: bigint): RaftRpc {
    const st = raftnodertSt(rt);
    const last = raftnodestateLastIndex(st);
    const rawNi = al_map_get_or(raftnodestateNextIndex(st), peer, al_wrap((last + 1n)));
    const ni = ((rawNi > al_wrap((last + 1n))) ? al_wrap((last + 1n)) : rawNi);
    const snap = raftnodestateSnapshotIndex(st);
    if ((ni <= snap)) {
      return RpcSnapReq(
        raftnodestateTerm(st),
        snap,
        raftnodestateSnapshotTerm(st),
        raftnodestateSnapshotKv(st),
        raftnodertSnapVoters(rt),
        round
      );
    } else {
      const prev = al_wrap((ni - 1n));
      const hi = ((al_wrap((last - prev)) > rw.maxBatch()) ? al_wrap((prev + rw.maxBatch())) : last);
      return RpcAppendReq(
        raftnodestateTerm(st),
        prev,
        raftTermAt(st, prev),
        logRange(raftnodestateLog(st), ni, hi, null),
        raftnodestateCommitIndex(st),
        round
      );
    }
  }

  /**
   * Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
   * their own replies or the next heartbeat instead of getting an overlapping batch per write.
   */
  // local
  /** @caps !actors */
  function broadcastAppendFast(rt: RaftNodeRt, peers: readonly bigint[], fastNi: bigint, fastRpc: RaftRpc, tailOnly: boolean): boolean {
    if ((peers === null)) {
      return true;
    } else {
      const peer = head(peers);
      const st = raftnodertSt(rt);
      if ((peer === raftnodestateId(st))) {
        return broadcastAppendFast(rt, tail(peers), fastNi, fastRpc, tailOnly);
      } else {
        const last = raftnodestateLastIndex(st);
        const rawNi = al_map_get_or(raftnodestateNextIndex(st), peer, al_wrap((last + 1n)));
        const ni = ((rawNi > al_wrap((last + 1n))) ? al_wrap((last + 1n)) : rawNi);
        if ((ni === fastNi)) {
          rtSend(rt, peer, fastRpc);
        } else if (al_truthy(tailOnly)) {
          true;
        } else {
          rtSend(rt, peer, replicateRpc(rt, peer, raftnodertRound(rt)));
        }
        return broadcastAppendFast(rt, tail(peers), fastNi, fastRpc, tailOnly);
      }
    }
  }

  /** Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix. */
  // local
  /** @caps !actors */
  function broadcastAppend(rt: RaftNodeRt, tailOnly: boolean): boolean {
    const st = raftnodertSt(rt);
    const last = raftnodestateLastIndex(st);
    const snap = raftnodestateSnapshotIndex(st);
    const round = raftnodertRound(rt);
    const fastNi = ((last > snap) ? last : al_wrap((last + 1n)));
    const fastRpc = (
      (last > snap)
        ? (() => {
          const prev = al_wrap((last - 1n));
          return RpcAppendReq(
            raftnodestateTerm(st),
            prev,
            raftTermAt(st, prev),
            (() => {
              const entry = (raftnodestateLog(st).get(last) ?? null);
              if ((entry === null)) {
                return null;
              } else {
                return [entry];
              }
            })(),
            raftnodestateCommitIndex(st),
            round
          );
        })()
        : RpcAppendReq(
          raftnodestateTerm(st),
          last,
          raftnodestateLastTerm(st),
          null,
          raftnodestateCommitIndex(st),
          round
        )
    );
    return broadcastAppendFast(rt, raftnodertVoters(rt), fastNi, fastRpc, tailOnly);
  }

  /** Send RequestVote for the candidate's current term to every voter in peers (excluding self). */
  // local
  /** @caps !actors */
  function broadcastVote(rt: RaftNodeRt, peers: readonly bigint[]): boolean {
    if ((peers === null)) {
      return true;
    } else {
      const peer = head(peers);
      const st = raftnodertSt(rt);
      if ((peer === raftnodestateId(st))) {
        return broadcastVote(rt, tail(peers));
      } else {
        rtSend(rt, peer, RpcVoteReq(raftnodestateTerm(st), raftnodestateLastIndex(st), raftnodestateLastTerm(st)));
        return broadcastVote(rt, tail(peers));
      }
    }
  }

  /** Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation). */
  // local
  /** @caps !actors */
  function leaderRound(rt: RaftNodeRt): RaftNodeRt {
    const rt1 = raftnodertWithRound(rt, al_wrap((raftnodertRound(rt) + 1n)));
    broadcastAppend(rt1, null);
    return rt1;
  }

  /** Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate. */
  // local
  /** @caps !actors */
  function maybeWin(rt: RaftNodeRt): RaftNodeRt {
    const st = raftnodertSt(rt);
    const vs = raftnodertVoters(rt);
    if ((al_eq(raftnodestateRole(st), sym("candidate")) &&
      al_truthy(raftMajority(countVotesVoters(vs, raftnodertVotes(rt), 0n), al_len(vs))))) {
      const st1 = becomeLeaderVoters(st, vs);
      const noopEntries = (
        (raftnodestateLastIndex(st1) > raftnodestateLastIndex(st))
          ? [(raftnodestateLog(st1).get(raftnodestateLastIndex(st1)) ?? null)]
          : null
      );
      const rt1 = setSt(rt, raftnodertWithSt(st1), raftnodertWithLeaderHint(raftnodestateId(st)), raftnodertWithLeaderIdle(0n), raftnodertWithAcked(new Map()));
      const pr = persistAppend(rt1, noopEntries);
      if ((!al_truthy(pr[1]))) {
        return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(pr[0]));
      } else {
        const rt2 = pr[0];
        send(raftnodertRouter(rt2), RouterVoters(raftnodertVoters(rt2)));
        return leaderRound(rt2);
      }
    } else {
      return rt;
    }
  }

  /** Election timeout: increment term, vote for self, persist hard state durably, and request votes. */
  // local
  /** @caps !actors */
  function startElection(rt: RaftNodeRt): RaftNodeRt {
    const st = raftnodertSt(rt);
    if ((raftnodestateTerm(st) >= 1152921504606846973n)) {
      return rt;
    } else {
      const id = raftnodestateId(st);
      const st1 = raftnodestateWithVotedFor(
        raftnodestateWithRole(
          raftnodestateWithTerm(st, al_wrap((raftnodestateTerm(st) + 1n))),
          sym("candidate")
        ),
        id
      );
      const pr = persistMeta(raftnodertWithLeaderHint(
        raftnodertWithVotes(raftnodertWithSt(rt, st1), mapPut(new Map(), id, true)),
        -1n
      ));
      if ((!al_truthy(pr[1]))) {
        return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(pr[0]));
      } else {
        const rt1 = pr[0];
        broadcastVote(rt1, raftnodertVoters(rt1));
        return maybeWin(rt1);
      }
    }
  }

  /** Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum. */
  // local
  function noteAck(rt: RaftNodeRt, peer: bigint, round: bigint): RaftNodeRt {
    const acked = raftnodertAcked(rt);
    const rt1 = (
      (round > al_map_get_or(acked, peer, 0n))
        ? raftnodertWithAcked(rt, mapPut(acked, peer, round))
        : rt
    );
    if ((raftnodertLeaderIdle(rt1) === 0n)) {
      return rt1;
    } else {
      const vs = raftnodertVoters(rt1);
      const cnt = countAckedVoters(vs, raftnodestateId(raftnodertSt(rt1)), raftnodertAcked(rt1), round, 0n);
      if (al_truthy(raftMajority(cnt, al_len(vs)))) {
        return raftnodertWithLeaderIdle(rt1, 0n);
      } else {
        return rt1;
      }
    }
  }

  /** Send a compact AppendEntries reply through the ordinary router, with a full-width fallback. */
  // local
  /** @caps !actors */
  function sendAppendReply(rt: RaftNodeRt, to: bigint, ok: boolean, idx: bigint, round: bigint): boolean {
    const st = raftnodertSt(rt);
    const term = raftnodestateTerm(st);
    const packed = rw.packAppend(raftnodestateId(st), to, term, ok, idx, round);
    if ((packed === null)) {
      return rtSend(rt, to, RpcAppendResp(term, ok, idx, round));
    } else {
      send(raftnodertRouter(rt), packed);
      return true;
    }
  }

  /**
   * Maintain the active configuration incrementally for a tail extension. Overwritten log
   * suffixes can roll back membership and are recomputed from the snapshot instead.
   */
  // local
  function configAfterAppend(rt: RaftNodeRt, old: RaftNodeState, st: RaftNodeState, prevIndex: bigint, entries: readonly RaftLogEntry[]): [readonly bigint[], bigint] {
    const oldLast = raftnodestateLastIndex(old);
    const log = raftnodestateLog(st);
    const vs = raftnodertVoters(rt);
    const ci = raftnodertConfigIndex(rt);
    if (al_eq(log, raftnodestateLog(old))) {
      return cons(vs, ci);
    } else if ((prevIndex === oldLast)) {
      return replayConfig(entries, vs, ci);
    } else {
      return recomputeConfig(raftnodertSnapVoters(rt), st);
    }
  }

  /** Locate the first overwritten retained index in an accepted batch; 0 means no truncation. */
  // local
  function firstConflict(old: RaftNodeState, entries: readonly RaftLogEntry[]): bigint {
    if ((entries === null)) {
      return 0n;
    } else {
      const e = head(entries);
      const i = raftlogentryIndex(e);
      if ((i > raftnodestateLastIndex(old))) {
        return 0n;
      } else if (((i > raftnodestateSnapshotIndex(old)) && (!(raftTermAt(old, i) === raftlogentryTerm(e))))) {
        return i;
      } else {
        return firstConflict(old, tail(entries));
      }
    }
  }

  /** Persist hard state and accepted log changes; report success only after every WAL write succeeds. */
  // local
  /** @caps !actors */
  function persistAfterAppend(rt: RaftNodeRt, old: RaftNodeState, st1: RaftNodeState, prevIndex: bigint, entries: readonly RaftLogEntry[], ok: boolean): [RaftNodeRt, boolean] {
    const cfg = configAfterAppend(rt, old, st1, prevIndex, entries);
    const vs1 = cfg[0];
    const store = raftnodertStore(rt);
    const metaChg = (
      al_bool((!(store === null))) &&
      (
        al_bool((!(raftnodestateTerm(old) === raftnodestateTerm(st1)))) ||
        (
          al_bool((!(al_equal(raftnodestateVotedFor(old), raftnodestateVotedFor(st1))))) ||
          al_bool((!(al_equal(raftnodertVoters(rt), vs1))))
        )
      )
    );
    const rt0 = (al_eq(old, st1) ? rt : raftnodertWithSt(rt, st1));
    const rt1 = (
      (al_eq(vs1, raftnodertVoters(rt)) && (cfg[1] === raftnodertConfigIndex(rt)))
        ? rt0
        : setSt(rt0, raftnodertWithVoters(vs1), raftnodertWithConfigIndex(cfg[1]), raftnodertWithN(al_len(vs1)))
    );
    const mpr = (al_truthy(metaChg) ? persistMeta(rt1) : cons(rt1, true));
    if ((!al_truthy(mpr[1]))) {
      return cons(raftnodertWithStoreSeq(rt, raftnodertStoreSeq(mpr[0])), null);
    } else if (((store === null) || (!al_truthy(ok)) || (entries === null))) {
      return mpr;
    } else {
      const rt2 = mpr[0];
      const failRt = (
        al_truthy(metaChg)
          ? raftnodertWithSt(rt, becomeFollower(stepDownIfHigher(old, raftnodestateTerm(st1))))
          : rt
      );
      const oldLast = raftnodestateLastIndex(old);
      const newLast = raftnodestateLastIndex(st1);
      const conflict = ((prevIndex < oldLast) ? firstConflict(old, entries) : 0n);
      const tpr = ((conflict > 0n) ? persistTruncate(rt2, al_wrap((conflict - 1n))) : cons(rt2, true));
      if ((!al_truthy(tpr[1]))) {
        return cons(raftnodertWithStoreSeq(failRt, raftnodertStoreSeq(tpr[0])), null);
      } else {
        const rt3 = tpr[0];
        const appendFrom = ((conflict > 0n) ? conflict : al_wrap((oldLast + 1n)));
        const toWrite = ((appendFrom <= newLast) ? logRange(raftnodestateLog(st1), appendFrom, newLast, null) : null);
        const apr = persistAppend(rt3, toWrite);
        if ((!al_truthy(apr[1]))) {
          return cons(raftnodertWithStoreSeq(failRt, raftnodertStoreSeq(apr[0])), null);
        } else {
          return apr;
        }
      }
    }
  }

  /** Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence. */
  // local
  /** @caps !actors */
  function persistStepdown(rt: RaftNodeRt, st: RaftNodeState, st1: RaftNodeState): RaftNodeRt {
    if ((raftnodestateTerm(st) === raftnodestateTerm(st1))) {
      if (al_eq(st, st1)) {
        return rt;
      } else {
        return raftnodertWithSt(rt, st1);
      }
    } else {
      const pr = persistMeta(raftnodertWithSt(rt, st1));
      if (al_truthy(pr[1])) {
        return pr[0];
      } else {
        return raftnodertWithStoreSeq(raftnodertWithSt(rt, becomeFollower(st)), raftnodertStoreSeq(pr[0]));
      }
    }
  }

  /** Reset election clocks on leader contact, avoiding allocations when nothing changed. */
  // local
  function resetLeaderContact(rt: RaftNodeRt, from: bigint): RaftNodeRt {
    if (((from === raftnodertLeaderHint(rt)) &&
      (raftnodertIdle(rt) === 0n) &&
      (raftnodertLeaderIdle(rt) === 0n))) {
      return rt;
    } else {
      return setSt(rt, raftnodertWithLeaderHint(from), raftnodertWithIdle(0n), raftnodertWithLeaderIdle(0n));
    }
  }

  /**
   * Only replies that make progress or back the cursor up may trigger another send.
   * A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
   */
  // local
  function appendRetryP(old: RaftNodeState, st: RaftNodeState, peer: bigint, ok: boolean): boolean {
    const last = raftnodestateLastIndex(st);
    if (al_truthy(ok)) {
      const mi = al_map_get_or(raftnodestateMatchIndex(st), peer, 0n);
      return (al_bool((mi < last)) && al_bool((mi > al_map_get_or(raftnodestateMatchIndex(old), peer, 0n))));
    } else {
      const defaultNext = al_wrap((last + 1n));
      return al_bool((al_map_get_or(raftnodestateNextIndex(st), peer, defaultNext) < al_map_get_or(raftnodestateNextIndex(old), peer, defaultNext)));
    }
  }

  /** Share the exact same replication, retry and leader-contact logic across both reply formats. */
  // local
  /** @caps !actors */
  function onAppendReply(rt: RaftNodeRt, from: bigint, term: bigint, ok: boolean, idx: bigint, round: bigint): RaftNodeRt {
    const st = raftnodertSt(rt);
    const st1 = appendReplyVoters(st, from, term, ok, idx, raftnodertVoters(rt));
    const rt1 = persistStepdown(rt, st, st1);
    const st2 = raftnodertSt(rt1);
    if (((term === raftnodestateTerm(st)) && al_eq(raftnodestateRole(st2), sym("leader")))) {
      const rt2 = noteAck(rt1, from, round);
      if ((((!al_truthy(ok)) || (idx < raftnodestateLastIndex(st2))) &&
        al_truthy(appendRetryP(st, st2, from, ok)))) {
        rtSend(rt2, from, replicateRpc(rt2, from, raftnodertRound(rt2)));
      } else {
        true;
      }
      return rt2;
    } else {
      return rt1;
    }
  }

  /** Handle one peer RPC or reply asynchronously, enforcing §4.2.3 leader-lease and durable persistence before reply. */
  // local
  /** @caps !actors */
  function nodeHandleRpc(rt: RaftNodeRt, from: bigint, rpc: RaftRpc): RaftNodeRt {
    const st = raftnodertSt(rt);
    const cur = raftnodestateTerm(st);
    const vs = raftnodertVoters(rt);
    const __xar_m = rpc;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RpcVoteReq")) {
      const term = __xar_m.term;
      const lastIndex = __xar_m.lastIndex;
      const lastTerm = __xar_m.lastTerm;
      if ((raftnodertLeaderIdle(rt) < rw.minElectionTicksFor(al_bool((!(raftnodertStore(rt) === null)))))) {
        return rt;
      } else {
        const r = raftRequestVote(st, from, term, lastTerm, lastIndex);
        const st1 = r[0];
        const needM = (
          al_bool((!(raftnodestateTerm(st) === raftnodestateTerm(st1)))) ||
          al_bool((!(al_equal(raftnodestateVotedFor(st), raftnodestateVotedFor(st1)))))
        );
        const pr = (
          al_truthy(needM)
            ? persistMeta(raftnodertWithSt(rt, st1))
            : cons(raftnodertWithSt(rt, st1), true)
        );
        if ((!al_truthy(pr[1]))) {
          return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(pr[0]));
        } else {
          const rt1 = pr[0];
          rtSend(rt1, from, RpcVoteResp(raftnodestateTerm(st1), r[1]));
          if (al_truthy(r[1])) {
            return raftnodertWithIdle(rt1, 0n);
          } else {
            return rt1;
          }
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RpcVoteResp")) {
      const term = __xar_m.term;
      const granted = __xar_m.granted;
      const r = raftHandleVoteReply(st, term, granted);
      const rt1 = persistStepdown(rt, st, r[0]);
      if ((al_truthy(r[1]) && al_eq(raftnodestateRole(raftnodertSt(rt1)), sym("candidate")))) {
        return maybeWin(raftnodertWithVotes(rt1, mapPut(raftnodertVotes(rt1), from, true)));
      } else {
        return rt1;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RpcAppendReq")) {
      const term = __xar_m.term;
      const prevIndex = __xar_m.prevIndex;
      const prevTerm = __xar_m.prevTerm;
      const entries = __xar_m.entries;
      const leaderCommit = __xar_m.leaderCommit;
      const round = __xar_m.round;
      const r = raftAppendEntries(st, term, prevIndex, prevTerm, entries, leaderCommit);
      const st1 = r[0];
      const ok = r[1];
      const matchIdx = (al_truthy(ok) ? al_wrap((prevIndex + al_len(entries))) : raftnodestateLastIndex(st1));
      const pr = persistAfterAppend(rt, st, st1, prevIndex, entries, ok);
      if ((!al_truthy(pr[1]))) {
        return pr[0];
      } else {
        const rt1 = pr[0];
        sendAppendReply(rt1, from, ok, matchIdx, round);
        if ((term >= cur)) {
          return resetLeaderContact(rt1, from);
        } else {
          return rt1;
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RpcAppendResp")) {
      const term = __xar_m.term;
      const success = __xar_m.success;
      const matchIdx = __xar_m.matchIdx;
      const round = __xar_m.round;
      return onAppendReply(rt, from, term, success, matchIdx, round);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RpcSnapReq")) {
      const term = __xar_m.term;
      const lastIndex = __xar_m.lastIndex;
      const lastTerm = __xar_m.lastTerm;
      const kv = __xar_m.kv;
      const snapVs = __xar_m.voters;
      const round = __xar_m.round;
      const r = raftInstallSnapshot(st, term, lastIndex, lastTerm, kv);
      const st1 = r[0];
      const installed = (
        al_truthy(r[1])
          ? al_bool((raftnodestateSnapshotIndex(st1) > raftnodestateSnapshotIndex(st)))
          : null
      );
      const svs1 = (al_truthy(installed) ? snapVs : raftnodertSnapVoters(rt));
      const cfg = recomputeConfig(svs1, st1);
      const rt0 = setSt(rt, raftnodertWithSt(st1), raftnodertWithSnapVoters(svs1), raftnodertWithVoters(cfg[0]), raftnodertWithConfigIndex(cfg[1]), raftnodertWithN(al_len(cfg[0])));
      const pr = (al_truthy(installed) ? persistSnap(rt0) : ((!(raftnodestateTerm(st) === raftnodestateTerm(st1))) ? persistMeta(rt0) : cons(rt0, true)));
      if ((!al_truthy(tail(pr)))) {
        return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(head(pr)));
      } else {
        const rt1 = head(pr);
        rtSend(rt1, from, RpcSnapResp(raftnodestateTerm(st1), r[1], lastIndex, round));
        if ((term >= cur)) {
          return resetLeaderContact(rt1, from);
        } else {
          return rt1;
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RpcSnapResp")) {
      const term = __xar_m.term;
      const success = __xar_m.success;
      const lastIndex = __xar_m.lastIndex;
      const round = __xar_m.round;
      const st1 = snapshotReplyVoters(st, from, term, success, lastIndex, vs);
      const rt1 = persistStepdown(rt, st, st1);
      const st2 = raftnodertSt(rt1);
      const current = (al_bool((term === cur)) && al_eq(raftnodestateRole(st2), sym("leader")));
      if ((!al_truthy(current))) {
        return rt1;
      } else {
        const rt2 = noteAck(rt1, from, round);
        if ((al_map_get_or(raftnodestateMatchIndex(st2), from, 0n) < raftnodestateLastIndex(st2))) {
          rtSend(rt2, from, replicateRpc(rt2, from, raftnodertRound(rt2)));
        } else {
          true;
        }
        return rt2;
      }
    }
    return null;
  }

  /** Handle a Raft §6 single-server dynamic membership change ('cfg-add or 'cfg-rem) on the leader. */
  // local
  /** @caps !actors */
  function handleConfigWrite(rt: RaftNodeRt, replyTo: Pid<RaftReplyMsg>, ref: bigint, cmd: RaftCommand): RaftNodeRt {
    const st = raftnodertSt(rt);
    const tag = al_at(cmd, 0n);
    const nid = rs.parseNodeId(al_at(cmd, 1n));
    const vs = raftnodertVoters(rt);
    if (((raftnodertConfigIndex(rt) > raftnodestateCommitIndex(st)) ||
      (raftnodestateLastIndex(st) >= 1152921504606846973n) ||
      (nid < 0n) ||
      (al_eq(tag, sym("cfg-add")) && al_truthy(rs.votersHas(vs, nid))) ||
      (al_eq(tag, sym("cfg-rem")) && ((!(al_truthy(rs.votersHas(vs, nid)))) || (al_len(vs) <= 1n))))) {
      send(replyTo, RaftReply(ref, ResBool(null)));
      return rt;
    } else {
      const st0 = raftClientAppend(st, cmd);
      const idx = raftnodestateLastIndex(st0);
      const st1 = (
        al_eq(tag, sym("cfg-add"))
          ? raftnodestateWithMatchIndex(
            raftnodestateWithNextIndex(st0, mapPut(raftnodestateNextIndex(st0), nid, al_wrap((idx + 1n)))),
            mapPut(raftnodestateMatchIndex(st0), nid, 0n)
          )
          : st0
      );
      const vs1 = applyCfgCmd(vs, cmd);
      const entry = (raftnodestateLog(st1).get(idx) ?? null);
      const pw = makeRaftpendwrite(raftnodestateTerm(st1), replyTo, ref);
      const rt1 = setSt(rt, raftnodertWithSt(st1), raftnodertWithVoters(vs1), raftnodertWithConfigIndex(idx), raftnodertWithN(al_len(vs1)), raftnodertWithPendW(mapPut(raftnodertPendW(rt), idx, pw)));
      const _hb = ((!(raftnodertStore(rt) === null)) ? broadcastAppend(rt, null) : true);
      const mpr = persistMeta(rt1);
      const apr = (al_truthy(mpr[1]) ? persistAppend(mpr[0], [entry]) : mpr);
      if ((!al_truthy(apr[1]))) {
        send(replyTo, RaftReply(ref, ResBool(null)));
        return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(apr[0]));
      } else {
        const rt2 = apr[0];
        send(raftnodertRouter(rt2), RouterVoters(vs1));
        broadcastAppend(rt2, null);
        return rt2;
      }
    }
  }

  /** Accept a client write, membership change, or ReadIndex read on the leader, or redirect. */
  // local
  /** @caps !actors */
  function nodeHandleClient(rt: RaftNodeRt, replyTo: Pid<RaftReplyMsg>, ref: bigint, req: RaftClientReq): RaftNodeRt {
    const st = raftnodertSt(rt);
    if ((!(al_eq(raftnodestateRole(st), sym("leader"))))) {
      send(replyTo, RaftReply(ref, ResNotLeader(raftnodertLeaderHint(rt))));
      return rt;
    } else {
      const __xar_m = req;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ClientWrite")) {
        const cmd = __xar_m.cmd;
        if ((!al_truthy(raftReadReady(st)))) {
          send(replyTo, RaftReply(ref, ResNotReady()));
          return rt;
        } else if ((raftnodestateLastIndex(st) >= 1152921504606846973n)) {
          send(replyTo, RaftReply(ref, ResBool(null)));
          return rt;
        } else if (al_truthy(configCmdP(cmd))) {
          return handleConfigWrite(rt, replyTo, ref, cmd);
        } else {
          const st1 = raftClientAppend(st, cmd);
          const idx = raftnodestateLastIndex(st1);
          const entry = (raftnodestateLog(st1).get(idx) ?? null);
          const pw = makeRaftpendwrite(raftnodestateTerm(st1), replyTo, ref);
          const pr = persistAppend(raftnodertWithPendW(raftnodertWithSt(rt, st1), mapPut(raftnodertPendW(rt), idx, pw)), [entry]);
          if ((!al_truthy(pr[1]))) {
            send(replyTo, RaftReply(ref, ResBool(null)));
            return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(pr[0]));
          } else {
            const rt1 = pr[0];
            broadcastAppend(rt1, true);
            return rt1;
          }
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ClientRead")) {
        const key = __xar_m.key;
        const round = al_wrap((raftnodertRound(rt) + 1n));
        const pr = makeRaftpendread(round, replyTo, ref, key);
        return leaderRound(raftnodertWithPendR(rt, cons(pr, raftnodertPendR(rt))));
      }
      return null;
    }
  }

  /**
   * Reply to pending writes whose indices were just applied, confirming only entries whose
   * committed term matches the term in which the client's command was appended.
   */
  // local
  /** @caps !actors */
  function answerWrites(rt: RaftNodeRt, results: readonly [bigint, boolean][]): RaftNodeRt {
    if ((results === null)) {
      return rt;
    } else {
      const idx = head(results)[0];
      const ok = head(results)[1];
      const pend = raftnodertPendW(rt);
      const pw = (pend.get(idx) ?? null);
      if ((pw === null)) {
        return answerWrites(rt, tail(results));
      } else {
        send(
          raftpendwriteReplyTo(pw),
          (
            (al_truthy(ok) && (raftTermAt(raftnodertSt(rt), idx) === raftpendwriteTerm(pw)))
              ? cons(sym("raft-write-ok"), raftpendwriteRef(pw))
              : RaftReply(raftpendwriteRef(pw), ResBool(null))
          )
        );
        return answerWrites(raftnodertWithPendW(rt, mapDel(pend, idx)), tail(results));
      }
    }
  }

  /** Report every pending write in keys as not acknowledged (leadership lost or replica crashed). */
  // local
  /** @caps !actors */
  function failWrites(keys: readonly bigint[], pend: ReadonlyMap<bigint, RaftPendWrite>): boolean {
    if ((keys === null)) {
      return true;
    } else {
      const pw = (pend.get(head(keys)) ?? null);
      send(raftpendwriteReplyTo(pw), RaftReply(raftpendwriteRef(pw), ResBool(null)));
      return failWrites(tail(keys), pend);
    }
  }

  /** Report every pending read as unavailable after leadership loss. */
  // local
  /** @caps !actors */
  function failReads(reads: readonly RaftPendRead[]): boolean {
    if ((reads === null)) {
      return true;
    } else {
      const pr = head(reads);
      send(raftpendreadReplyTo(pr), RaftReply(raftpendreadRef(pr), ResVal(null)));
      return failReads(tail(reads));
    }
  }

  /** Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round. */
  // local
  function countAckedVoters(vs: readonly bigint[], selfId: bigint, acked: ReadonlyMap<bigint, bigint>, round: bigint, acc: bigint): bigint {
    if ((vs === null)) {
      return acc;
    } else {
      const id = head(vs);
      return countAckedVoters(tail(vs), selfId, acked, round, (((id === selfId) || (al_map_get_or(acked, id, 0n) >= round)) ? al_wrap((acc + 1n)) : acc));
    }
  }

  /** Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds. */
  // local
  /** @caps !actors */
  function answerReads(rt: RaftNodeRt, reads: readonly RaftPendRead[], keep: readonly RaftPendRead[]): RaftNodeRt {
    if ((reads === null)) {
      return raftnodertWithPendR(rt, keep);
    } else {
      const pr = head(reads);
      const st = raftnodertSt(rt);
      const vs = raftnodertVoters(rt);
      const ready = (
        al_truthy(raftReadReady(st))
          ? raftMajority(countAckedVoters(vs, raftnodestateId(st), raftnodertAcked(rt), raftpendreadRound(pr), 0n), al_len(vs))
          : null
      );
      if (al_truthy(ready)) {
        const kv = raftnodestateKv(st);
        const key = raftpendreadKey(pr);
        send(
          raftpendreadReplyTo(pr),
          RaftReply(raftpendreadRef(pr), ResVal((kv.has(key) ? (kv.get(key) ?? null) : null)))
        );
        return answerReads(rt, tail(reads), keep);
      } else {
        return answerReads(rt, tail(reads), cons(pr, keep));
      }
    }
  }

  /** Announce a term or role change to the router's discovery table. */
  // local
  /** @caps !actors */
  function announce(rt: RaftNodeRt): boolean {
    const st = raftnodertSt(rt);
    send(
      raftnodertRouter(rt),
      RouterRole(raftnodestateId(st), raftnodestateTerm(st), raftnodestateRole(st))
    );
    return true;
  }

  /** Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok). */
  // local
  /** @caps !actors */
  function nodeCompactNow(rt: RaftNodeRt): [RaftNodeRt, boolean] {
    const st0 = raftnodertSt(rt);
    const oldSnap = raftnodestateSnapshotIndex(st0);
    const st1 = raftCompactLog(st0);
    const newSnap = raftnodestateSnapshotIndex(st1);
    if ((newSnap <= oldSnap)) {
      return cons(rt, al_bool((oldSnap > 0n)));
    } else {
      const prefix = logRange(raftnodestateLog(st0), al_wrap((oldSnap + 1n)), newSnap, null);
      const svs1 = head(replayConfig(prefix, raftnodertSnapVoters(rt), 0n));
      const rt1 = raftnodertWithSnapVoters(raftnodertWithSt(rt, st1), svs1);
      const rt2 = ((raftnodertConfigIndex(rt1) <= newSnap) ? raftnodertWithConfigIndex(rt1, 0n) : rt1);
      const pr = persistSnap(rt2);
      if (al_truthy(pr[1])) {
        return pr;
      } else {
        return cons(raftnodertWithStoreSeq(rt, raftnodertStoreSeq(pr[0])), null);
      }
    }
  }

  /**
   * After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
   * answer/fail pending calls, auto-compact, and announce term/role changes.
   */
  // local
  /** @caps !actors */
  function nodeProgress(old: RaftNodeState, rt: RaftNodeRt): RaftNodeRt {
    const st0 = raftnodertSt(rt);
    const vs = raftnodertVoters(rt);
    const st = (
      ((al_len(vs) === 1n) && al_truthy(rs.votersHas(vs, raftnodestateId(st0))))
        ? advanceCommitVoters(st0, vs, raftnodestateLastIndex(st0))
        : st0
    );
    const rt1 = ((raftnodestateCommitIndex(st) > raftnodestateLastApplied(st)) ? (() => {
      const ap = applyCollect(st, al_bool((al_len(raftnodertPendW(rt)) > 0n)), null);
      return answerWrites(raftnodertWithSt(rt, ap[0]), ap[1]);
    })() : (al_eq(st, st0) ? rt : raftnodertWithSt(rt, st)));
    const st1 = raftnodertSt(rt1);
    const selfRemoved = (
      al_eq(raftnodestateRole(st1), sym("leader")) &&
      (
        al_bool((!(al_truthy(rs.votersHas(raftnodertVoters(rt1), raftnodestateId(st1)))))) &&
        al_bool((raftnodestateCommitIndex(st1) >= raftnodertConfigIndex(rt1)))
      )
    );
    const rt1b = (
      al_truthy(selfRemoved)
        ? raftnodertWithSt(rt1, raftnodestateWithRole(st1, sym("follower")))
        : rt1
    );
    const leader = al_eq(raftnodestateRole(raftnodertSt(rt1b)), sym("leader"));
    const rt2 = (al_truthy(leader) ? ((raftnodertPendR(rt1b) === null) ? rt1b : answerReads(rt1b, raftnodertPendR(rt1b), null)) : (((al_len(raftnodertPendW(rt1b)) === 0n) && (raftnodertPendR(rt1b) === null)) ? rt1b : (() => {
      failWrites(mapKeys(raftnodertPendW(rt1b)), raftnodertPendW(rt1b));
      failReads(raftnodertPendR(rt1b));
      return raftnodertWithPendR(raftnodertWithPendW(rt1b, new Map()), null);
    })()));
    const st2 = raftnodertSt(rt2);
    const rt3 = (
      (al_wrap((raftnodestateLastApplied(st2) - raftnodestateSnapshotIndex(st2))) >= rw.compactThreshold())
        ? head(nodeCompactNow(rt2))
        : rt2
    );
    if (((!(raftnodestateTerm(old) === raftnodestateTerm(st2))) ||
      (!(al_eq(raftnodestateRole(old), raftnodestateRole(st2)))))) {
      announce(rt3);
    } else {
      true;
    }
    return rt3;
  }

  /** Crash: drop volatile state, close WAL fd if persistent, and announce follower/down. */
  // local
  /** @caps !actors */
  function nodeCrash(rt: RaftNodeRt): RaftNodeRt {
    const st = raftnodertSt(rt);
    const st1 = raftnodestateWithAlive(raftnodestateWithRole(st, sym("follower")), null);
    const rt1 = persistClose(raftnodertWithDown(
      raftnodertWithPendR(
        raftnodertWithPendW(raftnodertWithVotes(raftnodertWithSt(rt, st1), new Map()), new Map()),
        null
      ),
      true
    ));
    announce(rt1);
    return rt1;
  }

  /**
   * Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
   * Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
   */
  // local
  /** @caps !actors */
  function nodeRestart(rt: RaftNodeRt): [RaftNodeRt, boolean] {
    if ((!(raftnodertStore(rt) === null))) {
      const rr = persistRecover(rt);
      if ((!al_truthy(rr[1]))) {
        return cons(rr[0], null);
      } else {
        const rt1 = setSt(rr[0], raftnodertWithDown(null), raftnodertWithAcked(new Map()), raftnodertWithLeaderHint(-1n), raftnodertWithIdle(0n), raftnodertWithLeaderIdle(rw.minElectionTicksFor(true)));
        announce(rt1);
        return cons(rt1, true);
      }
    } else {
      const st = raftnodertSt(rt);
      const snap = raftnodestateSnapshotIndex(st);
      const st1 = makeRaftnodestate(
        raftnodestateId(st),
        raftnodestateTerm(st),
        sym("follower"),
        raftnodestateVotedFor(st),
        raftnodestateLog(st),
        raftnodestateLastIndex(st),
        raftnodestateLastTerm(st),
        snap,
        snap,
        snap,
        raftnodestateSnapshotTerm(st),
        raftnodestateSnapshotKv(st),
        raftnodestateSnapshotKv(st),
        new Map(),
        new Map(),
        true
      );
      const rt1 = setSt(rt, raftnodertWithSt(st1), raftnodertWithDown(null), raftnodertWithAcked(new Map()), raftnodertWithLeaderHint(-1n), raftnodertWithIdle(0n), raftnodertWithLeaderIdle(rw.minElectionTicks()));
      announce(rt1);
      return cons(rt1, true);
    }
  }

  /** Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent. */
  // local
  /** @caps !actors */
  function nodeTick(rt: RaftNodeRt): RaftNodeRt {
    const st = raftnodertSt(rt);
    const vs = raftnodertVoters(rt);
    const idle = al_wrap((raftnodertIdle(rt) + 1n));
    const lidle0 = raftnodertLeaderIdle(rt);
    const lidle = ((lidle0 < 100n) ? al_wrap((lidle0 + 1n)) : 100n);
    switch (raftnodestateRole(st)) {
      case sym("leader"):
      {
        const rt0 = raftnodertWithLeaderIdle(
          rt,
          (((al_len(vs) === 1n) && al_truthy(rs.votersHas(vs, raftnodestateId(st)))) ? 0n : lidle)
        );
        return leaderRound(rt0);
      }
      case sym("follower"):
      case sym("candidate"):
      {
        const rt0 = raftnodertWithLeaderIdle(rt, lidle);
        if ((!(al_truthy(rs.votersHas(vs, raftnodestateId(st)))))) {
          return rt0;
        } else if ((idle >= electionTicks(st, al_len(vs), al_bool((!(raftnodertStore(rt) === null)))))) {
          return startElection(raftnodertWithIdle(rt0, 0n));
        } else {
          return raftnodertWithIdle(rt0, idle);
        }
      }
      default: {
        return null;
      }
    }
  }

  /** Stop the private ticker actor, if one was started. */
  // local
  /** @caps !actors */
  function stopTicker(rt: RaftNodeRt): string {
    const tk = raftnodertTicker(rt);
    if ((tk === null)) {
      return sym("stopped");
    } else {
      send(tk, TickStop());
      return sym("stopped");
    }
  }

  /** Private ticker actor: sends one NodeTick per period until told to stop. */
  // local
  /** @caps !actors */
  function tickLoop(node: Pid<RaftNodeMsg>): string {
    const __xar_msg = recvTimeout(rw.tickMs()); // recv-match
    if (__xar_msg === null) {
      send(node, NodeTick());
      return tickLoop(node);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TickStop")) {
        return sym("stopped");
      }
      return null;
    }
  }

  /** Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped. */
  // local
  /** @caps !actors */
  function nodeDownLoop(rt: RaftNodeRt): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeRestart")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const rr = nodeRestart(rt);
      send(replyTo, RaftReply(ref_2, ResBool(rr[1])));
      if (al_truthy(rr[1])) {
        return nodeLoop(rr[0]);
      } else {
        return nodeDownLoop(rr[0]);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeInspect")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResState(raftnodertSt(rt))));
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeVoters")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResVoters(raftnodertVoters(rt))));
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeCompact")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResBool(null)));
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeRpc")) {
      return nodeDownLoop(rt);
    }
    if ((isPair(__xar_msg) && true && true)) {
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeClient")) {
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeStoreDone")) {
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeTick")) {
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeCrash")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return nodeDownLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeStop")) {
      return stopTicker(rt);
    }
    return null;
  }

  /** Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection. */
  // local
  /** @caps !actors */
  function nodeLoop(rt: RaftNodeRt): string {
    const old = raftnodertSt(rt);
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeRpc")) {
      const from = __xar_msg.from;
      const rpc = __xar_msg.rpc;
      return nodeLoop(nodeProgress(old, nodeHandleRpc(rt, from, rpc)));
    }
    if ((isPair(__xar_msg) && true && true)) {
      const a = head(__xar_msg);
      const b = tail(__xar_msg);
      if ((al_truthy(fixnump(a)) && al_truthy(fixnump(b)) && (rw.packedTo(a) === raftnodestateId(old)))) {
        return nodeLoop(nodeProgress(old, onAppendReply(rt, rw.packedFrom(a), rw.packedTerm(a), rw.packedOk(a), rw.packedMatch(b), rw.packedRound(b))));
      } else {
        return nodeLoop(rt);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeClient")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const req = __xar_msg.req;
      return nodeLoop(nodeProgress(old, nodeHandleClient(rt, replyTo, ref_2, req)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeInspect")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResState(raftnodertSt(rt))));
      return nodeLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeVoters")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResVoters(raftnodertVoters(rt))));
      return nodeLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeCompact")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const cr = nodeCompactNow(rt);
      send(replyTo, RaftReply(ref_2, ResBool(cr[1])));
      return nodeLoop(cr[0]);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeCrash")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const rt1 = nodeCrash(rt);
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return nodeDownLoop(rt1);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeRestart")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return nodeLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeStoreDone")) {
      return nodeLoop(rt);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeTick")) {
      return nodeLoop(nodeProgress(old, nodeTick(rt)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "NodeStop")) {
      persistClose(rt);
      return stopTicker(rt);
    }
    return null;
  }

  /** Replica actor entry: recover from disk if persistent, start ticker, then enter event loop. */
  // local
  /** @caps !actors */
  function nodeStart(rt: RaftNodeRt): string {
    const rr = persistRecover(rt);
    const rt1 = raftnodertWithTicker(rr[0], spawn(tickLoop, [self()]));
    if (al_truthy(rr[1])) {
      announce(rt1);
      return nodeLoop(rt1);
    } else {
      return nodeDownLoop(raftnodertWithDown(rt1, true));
    }
  }

  /** Spawn one replica actor bound to router with immutable initial config vs and optional storage. */
  // local
  /** @caps !actors @ensures (al_truthy(raftnodecontrol) || al_truthy(rw.packedappend)) */
  function spawnOneNode(id: bigint, vs: readonly bigint[], router: Pid<RaftRouterMsg>, store: Pid<rs.Raftstoremsg> | null): Pid {
    const rt = makeRaftnodert(
      initialState(id),
      al_len(vs),
      router,
      new Map(),
      -1n,
      0n,
      new Map(),
      new Map(),
      null,
      null,
      0n,
      rw.minElectionTicksFor(al_bool((!(store === null)))),
      null,
      vs,
      vs,
      0n,
      store,
      0n
    );
    return spawn(nodeStart, [rt]);
  }

  /** Spawn every initial replica actor bound to the router and return the id -> pid map. */
  // local
  /** @caps !actors */
  function spawnNodes(id: bigint, n: bigint, vs: readonly bigint[], router: Pid<RaftRouterMsg>, store: Pid<rs.Raftstoremsg> | null, nodes: ReadonlyMap<bigint, Pid<RaftNodeMsg>>): ReadonlyMap<bigint, Pid<RaftNodeMsg>> {
    if ((id >= n)) {
      return nodes;
    } else {
      return spawnNodes(al_wrap((id + 1n)), n, vs, router, store, mapPut(nodes, id, spawnOneNode(id, vs, router, store)));
    }
  }

  /** Return true when node id exists in the router and is currently alive. */
  // local
  function routerAliveP(rs: RaftRouterSt, id: bigint): boolean {
    return (
      al_truthy((raftrouterstAlive(rs).get(id) ?? null))
        ? al_bool(raftrouterstNodes(rs).has(id))
        : null
    );
  }

  /** Find the destination of a live link; an empty group map means the cluster is not partitioned. */
  // local
  function routerDestination(rs: RaftRouterSt, a: bigint, b: bigint): Pid<RaftNodeMsg> | null {
    if ((al_truthy(routerAliveP(rs, a)) &&
      al_truthy((raftrouterstAlive(rs).get(b) ?? null)) &&
      al_truthy((() => {
        const groups = raftrouterstGroups(rs);
        return (
          al_bool((al_len(groups) === 0n)) ||
          al_bool((rw.nodeGroup(groups, a) === rw.nodeGroup(groups, b)))
        );
      })()))) {
      return (raftrouterstNodes(rs).get(b) ?? null);
    } else {
      return null;
    }
  }

  /** Count live voters in vs carrying one partition label. */
  // local
  function liveInGroupVoters(rs: RaftRouterSt, vs: readonly bigint[], group: bigint, acc: bigint): bigint {
    if ((vs === null)) {
      return acc;
    } else {
      const id = head(vs);
      return liveInGroupVoters(rs, tail(vs), group, (
        (al_truthy(routerAliveP(rs, id)) && (rw.nodeGroup(raftrouterstGroups(rs), id) === group))
          ? al_wrap((acc + 1n))
          : acc
      ));
    }
  }

  /** Discovery: the highest-term live self-announced leader in voters whose component holds a majority. */
  // local
  function routerBestLeaderVoters(rs: RaftRouterSt, vs: readonly bigint[], best: bigint, bestTerm: bigint): bigint {
    if ((vs === null)) {
      return best;
    } else {
      const id = head(vs);
      const term = al_map_get_or(raftrouterstTerms(rs), id, 0n);
      if ((al_truthy(routerAliveP(rs, id)) &&
        al_eq(al_map_get_or(raftrouterstRoles(rs), id, sym("follower")), sym("leader")) &&
        al_truthy(raftMajority(liveInGroupVoters(rs, raftrouterstVoters(rs), rw.nodeGroup(raftrouterstGroups(rs), id), 0n), al_len(raftrouterstVoters(rs)))) &&
        (term > bestTerm))) {
        return routerBestLeaderVoters(rs, tail(vs), id, term);
      } else {
        return routerBestLeaderVoters(rs, tail(vs), best, bestTerm);
      }
    }
  }

  /** Recompute and cache the discovered majority-backed leader id after topology/role/voter changes. */
  // local
  function routerRefreshLeader(rs: RaftRouterSt): RaftRouterSt {
    return raftrouterstWithCachedLeader(rs, routerBestLeaderVoters(rs, raftrouterstVoters(rs), -1n, -1n));
  }

  /** Send an RPC on a link already checked by the router. */
  // local
  /** @caps !actors */
  function deliverRpc(p: Pid<RaftNodeMsg>, from: bigint, rpc: RaftTransport): boolean {
    {
      const __xar_m = rpc;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TransportPacked")) {
        const packed = __xar_m.packed;
        send(p, packed);
      } else if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "TransportRpc")) {
        const full = __xar_m.rpc;
        send(p, NodeRpc(from, full));
      }
    }
    return true;
  }

  /** Deliver one RPC to a node when the link is currently up. */
  // local
  /** @caps !actors */
  function routerDeliver(rs: RaftRouterSt, from: bigint, to: bigint, rpc: RaftTransport): boolean {
    const p = routerDestination(rs, from, to);
    if ((p === null)) {
      return null;
    } else {
      return deliverRpc(p, from, rpc);
    }
  }

  /** Release a message held back for reordering (it is now delivered after a later message). */
  // local
  /** @caps !actors */
  function releaseHeld(rs: RaftRouterSt): RaftRouterSt {
    const held = raftrouterstHeld(rs);
    if ((held === null)) {
      return rs;
    } else {
      routerDeliver(rs, raftrouterstHeldFrom(rs), raftrouterstHeldTo(rs), held);
      return raftrouterstWithHeld(rs, null);
    }
  }

  /**
   * Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
   * Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
   */
  // local
  /** @caps !actors */
  function routerForward(rs: RaftRouterSt, from: bigint, to: bigint, rpc: RaftTransport): RaftRouterSt {
    const p = routerDestination(rs, from, to);
    if ((p === null)) {
      return raftrouterstWithStatDrop(rs, al_wrap((raftrouterstStatDrop(rs) + 1n)));
    } else if (((raftrouterstDropEvery(rs) === 0n) &&
      (raftrouterstDupEvery(rs) === 0n) &&
      (raftrouterstReorderEvery(rs) === 0n) &&
      (raftrouterstHeld(rs) === null))) {
      deliverRpc(p, from, rpc);
      return raftrouterstWithStatFwd(rs, al_wrap((raftrouterstStatFwd(rs) + 1n)));
    } else {
      const fwd = al_wrap((raftrouterstStatFwd(rs) + 1n));
      const offset = raftrouterstCounterOffset(rs);
      const c = al_wrap((offset + fwd));
      if (al_truthy(rw.chaosHit(raftrouterstDropEvery(rs), c))) {
        return setSt(rs, raftrouterstWithCounterOffset(al_wrap((offset + 1n))), raftrouterstWithStatDrop(al_wrap((raftrouterstStatDrop(rs) + 1n))));
      } else if (al_truthy(rw.chaosHit(raftrouterstDupEvery(rs), c))) {
        routerDeliver(rs, from, to, rpc);
        routerDeliver(rs, from, to, rpc);
        return releaseHeld(setSt(rs, raftrouterstWithStatFwd(fwd), raftrouterstWithStatDup(al_wrap((raftrouterstStatDup(rs) + 1n)))));
      } else if ((al_truthy(rw.chaosHit(raftrouterstReorderEvery(rs), c)) && (raftrouterstHeld(rs) === null))) {
        return setSt(rs, raftrouterstWithCounterOffset(al_wrap((offset + 1n))), raftrouterstWithStatReord(al_wrap((raftrouterstStatReord(rs) + 1n))), raftrouterstWithHeldFrom(from), raftrouterstWithHeldTo(to), raftrouterstWithHeld(rpc));
      } else {
        routerDeliver(rs, from, to, rpc);
        return releaseHeld(raftrouterstWithStatFwd(rs, fwd));
      }
    }
  }

  /** Replace each listed known node's partition label. */
  // local
  function labelGroup(ids: readonly bigint[], label: bigint, groups: ReadonlyMap<bigint, bigint>, nodes: ReadonlyMap<bigint, Pid<RaftNodeMsg>>): ReadonlyMap<bigint, bigint> {
    if ((ids === null)) {
      return groups;
    } else {
      const id = head(ids);
      return labelGroup(tail(ids), label, (nodes.has(id) ? mapPut(groups, id, label) : groups), nodes);
    }
  }

  /** Stop every replica actor in an id list. */
  // local
  /** @caps !actors */
  function stopNodes(ids: readonly bigint[], nodes: ReadonlyMap<bigint, Pid<RaftNodeMsg>>): boolean {
    if ((ids === null)) {
      return true;
    } else {
      send((nodes.get(head(ids)) ?? null), NodeStop());
      return stopNodes(tail(ids), nodes);
    }
  }

  /** Forward a request to a node actor, or reply with the fallback result when it is absent. */
  // local
  /** @caps !actors */
  function routerToNode(rs: RaftRouterSt, id: bigint, msg: RaftNodeMsg, replyTo: Pid<RaftReplyMsg>, ref: bigint, fallback: RaftResult): boolean {
    if (raftrouterstNodes(rs).has(id)) {
      send((raftrouterstNodes(rs).get(id) ?? null), msg);
    } else {
      send(replyTo, RaftReply(ref, fallback));
    }
    return true;
  }

  /** Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config. */
  // local
  /** @caps !actors */
  function routerSpawnNode(rs: RaftRouterSt, id: bigint): RaftRouterSt {
    if (((id < 0n) || raftrouterstNodes(rs).has(id))) {
      return rs;
    } else {
      const p = spawnOneNode(id, raftrouterstInitVoters(rs), self(), raftrouterstStore(rs));
      return setSt(rs, raftrouterstWithNodes(mapPut(raftrouterstNodes(rs), id, p)), raftrouterstWithAlive(mapPut(raftrouterstAlive(rs), id, true)));
    }
  }

  /** Shut down the cluster's storage actor if one is attached. */
  // local
  /** @caps !actors */
  function shutdownStore(store: Pid<rs.Raftstoremsg> | null): boolean {
    if ((store === null)) {
      return true;
    } else {
      spawn(proxyShutdown, [store, self(), 1n]);
      const __xar_msg = recvTimeout(5000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RouterStoreDone")) {
          const ok = __xar_m.ok;
          return ok;
        }
        return null;
      }
    }
  }

  /** Transport router loop: blocks without timers, forwarding peer RPCs and serving controls. */
  // local
  /** @caps !actors */
  function routerLoop(rs: RaftRouterSt): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterRpc")) {
      const from = __xar_msg.from;
      const to = __xar_msg.to;
      const rpc = __xar_msg.rpc;
      return routerLoop(routerForward(rs, from, to, TransportRpc(rpc)));
    }
    if ((isPair(__xar_msg) && true && true)) {
      const a = head(__xar_msg);
      const b = tail(__xar_msg);
      if ((al_truthy(fixnump(a)) && al_truthy(fixnump(b)))) {
        return routerLoop(routerForward(rs, rw.packedFrom(a), rw.packedTo(a), TransportPacked(cons(a, b))));
      } else {
        return routerLoop(rs);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterRole")) {
      const id = __xar_msg.id;
      const term = __xar_msg.term;
      const role = __xar_msg.role;
      return routerLoop(routerRefreshLeader(raftrouterstWithRoles(
        raftrouterstWithTerms(rs, mapPut(raftrouterstTerms(rs), id, term)),
        mapPut(raftrouterstRoles(rs), id, role)
      )));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterVoters")) {
      const vs = __xar_msg.voters;
      return routerLoop(routerRefreshLeader(raftrouterstWithVoters(rs, vs)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterAttach")) {
      const nodes = __xar_msg.nodes;
      return routerLoop(raftrouterstWithNodes(rs, nodes));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterNewRef")) {
      const replyTo = __xar_msg.replyTo;
      send(replyTo, RaftRefReply(raftrouterstNextRef(rs)));
      return routerLoop(raftrouterstWithNextRef(rs, al_wrap((raftrouterstNextRef(rs) + 1n))));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterClient")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const target = __xar_msg.target;
      const req = __xar_msg.req;
      const tgt = ((target >= 0n) ? target : raftrouterstCachedLeader(rs));
      if (al_truthy(routerAliveP(rs, tgt))) {
        routerToNode(rs, tgt, NodeClient(replyTo, ref_2, req), replyTo, ref_2, ResNotLeader(-1n));
      } else {
        send(replyTo, RaftReply(ref_2, ResNotLeader(-1n)));
        true;
      }
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterInspect")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const id = __xar_msg.id;
      routerToNode(rs, id, NodeInspect(replyTo, ref_2), replyTo, ref_2, ResState(null));
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterNodeVoters")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const id = __xar_msg.id;
      routerToNode(rs, id, NodeVoters(replyTo, ref_2), replyTo, ref_2, ResVoters(null));
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterGetVoters")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResVoters(raftrouterstVoters(rs))));
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterSpawnNode")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const id = __xar_msg.id;
      const rs1 = routerSpawnNode(rs, id);
      send(replyTo, RaftReply(ref_2, ResBool(al_bool(raftrouterstNodes(rs1).has(id)))));
      return routerLoop(rs1);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterLeader")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResLeader(raftrouterstCachedLeader(rs))));
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterPartition")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const a = __xar_msg.groupA;
      const b = __xar_msg.groupB;
      const nodes = raftrouterstNodes(rs);
      const g = labelGroup(b, 1n, labelGroup(a, 0n, rw.fillGroupsIds(mapKeys(nodes), 2n, new Map()), nodes), nodes);
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return routerLoop(routerRefreshLeader(raftrouterstWithGroups(rs, g)));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterHeal")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return routerLoop(routerRefreshLeader(raftrouterstWithGroups(rs, new Map())));
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterAlive")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const id = __xar_msg.id;
      const alive = __xar_msg.alive;
      if (raftrouterstNodes(rs).has(id)) {
        const rs1 = routerRefreshLeader(raftrouterstWithAlive(rs, mapPut(raftrouterstAlive(rs), id, alive)));
        send(
          (raftrouterstNodes(rs1).get(id) ?? null),
          (al_truthy(alive) ? NodeRestart(replyTo, ref_2) : NodeCrash(replyTo, ref_2))
        );
        return routerLoop(rs1);
      } else {
        send(replyTo, RaftReply(ref_2, ResBool(null)));
        return routerLoop(rs);
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterSnapshot")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const lid = raftrouterstCachedLeader(rs);
      routerToNode(rs, lid, NodeCompact(replyTo, ref_2), replyTo, ref_2, ResBool(null));
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterChaos")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      const dropEvery = __xar_msg.dropEvery;
      const dupEvery = __xar_msg.dupEvery;
      const reorderEvery = __xar_msg.reorderEvery;
      const rs1 = setSt(rs, raftrouterstWithDropEvery(dropEvery), raftrouterstWithDupEvery(dupEvery), raftrouterstWithReorderEvery(reorderEvery));
      const rs2 = ((reorderEvery > 0n) ? rs1 : releaseHeld(rs1));
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return routerLoop(rs2);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterStats")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      send(
        replyTo,
        RaftReply(
          ref_2,
          ResStats(
            raftrouterstStatFwd(rs),
            raftrouterstStatDrop(rs),
            raftrouterstStatDup(rs),
            raftrouterstStatReord(rs)
          )
        )
      );
      return routerLoop(rs);
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "RouterStop")) {
      const replyTo = __xar_msg.replyTo;
      const ref_2 = __xar_msg.ref;
      stopNodes(mapKeys(raftrouterstNodes(rs)), raftrouterstNodes(rs));
      sleepMs(25n);
      shutdownStore(raftrouterstStore(rs));
      send(replyTo, RaftReply(ref_2, ResBool(true)));
      return sym("stopped");
    }
    return null;
  }

  /** Build the initial router state with every node alive in one component. */
  // local
  function initialRouterSt(n: bigint, store: Pid<rs.Raftstoremsg> | null): RaftRouterSt {
    const vs = rs.votersInit(n);
    return makeRaftrouterst(
      n,
      new Map(),
      vs,
      vs,
      store,
      new Map(),
      aliveAll(0n, n, new Map()),
      new Map(),
      new Map(),
      -1n,
      1n,
      0n,
      0n,
      0n,
      0n,
      -1n,
      -1n,
      null,
      0n,
      0n,
      0n,
      0n
    );
  }

  /** Mark node ids [id, n) alive. */
  // local
  function aliveAll(id: bigint, n: bigint, acc: ReadonlyMap<bigint, boolean>): ReadonlyMap<bigint, boolean> {
    if ((id >= n)) {
      return acc;
    } else {
      return aliveAll(al_wrap((id + 1n)), n, mapPut(acc, id, true));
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

  /** Use a process-local reference on ACR; stock retains the router allocation protocol. */
  // local
  /** @caps !actors */
  function newRef(cluster: RaftCluster): bigint {
    const r = ref.acrMakeRef();
    if ((!(r === null))) {
      return r;
    } else {
      const rt = raftclusterRouter(cluster);
      if ((!al_truthy(__acr_rt_pid_alive(rt)))) {
        return -1n;
      } else {
        send(rt, RouterNewRef(self()));
        const __xar_msg = recvTimeout(2000n); // recv-match
        if (__xar_msg === null) {
          return -1n;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RaftRefReply")) {
            const fallback = __xar_m.ref;
            return fallback;
          }
          return null;
        }
      }
    }
  }

  /** Discard queued replies to older (timed-out) requests so they never answer a later call. */
  // local
  /** @caps !actors */
  function drainStale(ref: bigint): boolean {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RaftReply")) {
        const r = __xar_m.ref;
        if ((r < ref)) {
          return drainStale(ref);
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("raft-write-ok")) && true)) {
        const r = tail(__xar_m);
        if ((al_truthy(fixnump(r)) && (r < ref))) {
          return drainStale(ref);
        }
      }
      return null;
    }
  }

  /** Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors). */
  // local
  /** @caps !actors */
  function awaitReply(router: Pid<RaftRouterMsg>, ref: bigint, slice: bigint, rem: bigint): RaftResult | null {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("raft-write-ok")) && true)) {
          const r = tail(__xar_m);
          if ((al_truthy(fixnump(r)) && (r === ref))) {
            return ResBool(true);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RaftReply")) {
          const r = __xar_m.ref;
          const res = __xar_m.res;
          if ((r === ref)) {
            return res;
          }
        }
        return null;
      }
    })();
    if ((!(got === null))) {
      return got;
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(__acr_rt_pid_alive(router))) {
      return awaitReply(router, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("raft-write-ok")) && true)) {
          const r = tail(__xar_m);
          if ((al_truthy(fixnump(r)) && (r === ref))) {
            return ResBool(true);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RaftReply")) {
          const r = __xar_m.ref;
          const res = __xar_m.res;
          if ((r === ref)) {
            return res;
          }
        }
        return null;
      }
    }
  }

  /** Send one correlated control request to the router and await its typed result; fast-fails if router is dead. */
  // local
  /** @caps !actors */
  function routerCall(cluster: RaftCluster, ref: bigint, msg: RaftRouterMsg, timeoutMs: bigint): RaftResult | null {
    const rt = raftclusterRouter(cluster);
    if (((ref < 0n) || (!al_truthy(__acr_rt_pid_alive(rt))))) {
      return null;
    } else {
      drainStale(ref);
      send(rt, msg);
      return awaitReply(rt, ref, 25n, ((timeoutMs > 0n) ? timeoutMs : 0n));
    }
  }

  /** Sleep for ms milliseconds without consuming any mailbox message. */
  // local
  /** @caps !actors */
  function sleepMs(ms: bigint): boolean {
    const __xar_msg = recvTimeout(ms); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      return null;
    }
  }

  /** Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died. */
  // local
  /** @caps !actors */
  function clientCall(cluster: RaftCluster, target: bigint, req: RaftClientReq, budget: bigint): RaftResult | null {
    const rt = raftclusterRouter(cluster);
    if ((!al_truthy(__acr_rt_pid_alive(rt)))) {
      return null;
    } else {
      const ref_2 = newRef(cluster);
      if ((ref_2 < 0n)) {
        return null;
      } else {
        drainStale(ref_2);
        send(rt, RouterClient(self(), ref_2, target, req));
        const res = awaitReply(rt, ref_2, 25n, ((budget > 0n) ? budget : 0n));
        if ((res === null)) {
          return null;
        } else if (((budget > 20n) &&
          al_truthy((() => {
            const __xar_m = res;
            if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ResNotLeader")) {
              return al_bool((target < 0n));
            }
            if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ResNotReady")) {
              return true;
            }
            return null;
          })()))) {
          sleepMs(15n);
          return clientCall(cluster, target, req, al_wrap((budget - 20n)));
        } else {
          return res;
        }
      }
    }
  }

  /** Extract a boolean outcome; any other result or a timeout is nil (not acknowledged). */
  // local
  function resultBool(res: RaftResult | null): boolean {
    if ((res === null)) {
      return null;
    } else {
      const __xar_m = res;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ResBool")) {
        const ok = __xar_m.ok;
        return ok;
      }
      return null;
    }
  }

  /** Extract a read value; redirects, timeouts and other results are nil. */
  // local
  function resultVal(res: RaftResult | null): string | null {
    if ((res === null)) {
      return null;
    } else {
      const __xar_m = res;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "ResVal")) {
        const v = __xar_m.val;
        return v;
      }
      return null;
    }
  }

  /** Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader. */
  /** @caps !actors */
  export function raftClusterStart(n: bigint): RaftCluster {
    if ((n <= 0n)) {
      throw new Error("raft-cluster-start: n must be positive");
    } else {
      const vs = rs.votersInit(n);
      const router = spawn(routerLoop, [initialRouterSt(n, null)]);
      const nodes = spawnNodes(0n, n, vs, router, null, new Map());
      const cluster = makeRaftcluster(n, router);
      send(router, RouterAttach(nodes));
      raftAwaitLeader(cluster, 3000n);
      return cluster;
    }
  }

  /**
   * Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
   * Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
   */
  /** @caps (!fs !actors !try) */
  export function raftStartPersistent(n: bigint, dataDir: string): RaftCluster {
    if ((n <= 0n)) {
      throw new Error("raft-start-persistent: n must be positive");
    } else {
      const vs = rs.votersInit(n);
      const store = rs.raftStoreActorStart(dataDir);
      const router = spawn(routerLoop, [initialRouterSt(n, store)]);
      const nodes = spawnNodes(0n, n, vs, router, store, new Map());
      const cluster = makeRaftcluster(n, router);
      send(router, RouterAttach(nodes));
      raftAwaitLeader(cluster, 3000n);
      return cluster;
    }
  }

  /** Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed). */
  /** @caps !actors */
  export function raftAddVoter(cluster: RaftCluster, nodeId: bigint, timeoutMs: bigint): boolean {
    if ((!(al_truthy(resultBool(rcall(cluster, routerspawnnode, nodeId)))))) {
      return null;
    } else {
      return resultBool(clientCall(cluster, -1n, ClientWrite([sym("cfg-add"), al_str(nodeId), "", ""]), timeoutMs));
    }
  }

  /** Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes). */
  /** @caps !actors */
  export function raftAddVoterOn(cluster: RaftCluster, targetId: bigint, nodeId: bigint, timeoutMs: bigint): boolean {
    if ((!(al_truthy(resultBool(rcall(cluster, routerspawnnode, nodeId)))))) {
      return null;
    } else {
      return resultBool(clientCall(cluster, targetId, ClientWrite([sym("cfg-add"), al_str(nodeId), "", ""]), timeoutMs));
    }
  }

  /** Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal). */
  /** @caps !actors */
  export function raftRemoveVoter(cluster: RaftCluster, nodeId: bigint, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, -1n, ClientWrite([sym("cfg-rem"), al_str(nodeId), "", ""]), timeoutMs));
  }

  /** Submit a RemoveVoter config change directly to target-id. */
  /** @caps !actors */
  export function raftRemoveVoterOn(cluster: RaftCluster, targetId: bigint, nodeId: bigint, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, targetId, ClientWrite([sym("cfg-rem"), al_str(nodeId), "", ""]), timeoutMs));
  }

  /** Return the cluster's current active voter ID list. */
  /** @caps !actors */
  export function raftVoters(cluster: RaftCluster): readonly bigint[] {
    return rcallAs(cluster, routergetvoters, null, null, ResVoters(vs), vs);
  }

  /** Return one replica's current active voter ID list. */
  /** @caps !actors */
  export function raftNodeVoters(cluster: RaftCluster, nodeId: bigint): readonly bigint[] {
    return rcallAs(cluster, routernodevoters, nodeId(), null, ResVoters(vs), vs);
  }

  /** Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms. */
  /** @caps !actors */
  export function raftKvPut(cluster: RaftCluster, key: string, val: string, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, -1n, ClientWrite([sym("put"), key, val, ""]), timeoutMs));
  }

  /** Put submitted directly to one replica (fails on followers, stale or minority leaders). */
  /** @caps !actors */
  export function raftKvPutOn(cluster: RaftCluster, nodeId: bigint, key: string, val: string, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, nodeId, ClientWrite([sym("put"), key, val, ""]), timeoutMs));
  }

  /** Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable). */
  /** @caps !actors */
  export function raftKvGet(cluster: RaftCluster, key: string, timeoutMs: bigint): string | null {
    return resultVal(clientCall(cluster, -1n, ClientRead(key), timeoutMs));
  }

  /** ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders). */
  /** @caps !actors */
  export function raftKvGetOn(cluster: RaftCluster, nodeId: bigint, key: string, timeoutMs: bigint): string | null {
    return resultVal(clientCall(cluster, nodeId, ClientRead(key), timeoutMs));
  }

  /** Replicated delete via the discovered leader. */
  /** @caps !actors */
  export function raftKvDel(cluster: RaftCluster, key: string, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, -1n, ClientWrite([sym("del"), key, "", ""]), timeoutMs));
  }

  /** Replicated delete submitted directly to one replica. */
  /** @caps !actors */
  export function raftKvDelOn(cluster: RaftCluster, nodeId: bigint, key: string, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, nodeId, ClientWrite([sym("del"), key, "", ""]), timeoutMs));
  }

  /** Atomic compare-and-set through the replicated log (t only when committed and matched). */
  /** @caps !actors */
  export function raftKvCas(cluster: RaftCluster, key: string, expected: string, newVal: string, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, -1n, ClientWrite([sym("cas"), key, expected, newVal]), timeoutMs));
  }

  /** Atomic compare-and-set submitted directly to one replica. */
  /** @caps !actors */
  export function raftKvCasOn(cluster: RaftCluster, nodeId: bigint, key: string, expected: string, newVal: string, timeoutMs: bigint): boolean {
    return resultBool(clientCall(cluster, nodeId, ClientWrite([sym("cas"), key, expected, newVal]), timeoutMs));
  }

  /** Split the transport into group-a, group-b, and a third group of all unlisted nodes. */
  /** @caps !actors */
  export function raftPartition(cluster: RaftCluster, groupA: readonly bigint[], groupB: readonly bigint[]): boolean {
    return resultBool(rcall(cluster, routerpartition, groupA, groupB));
  }

  /** Restore full transport connectivity. */
  /** @caps !actors */
  export function raftHeal(cluster: RaftCluster): boolean {
    return resultBool(rcall(cluster, routerheal));
  }

  /** Crash one replica: it stops participating but keeps persistent state for restart. */
  /** @caps !actors */
  export function raftKillNode(cluster: RaftCluster, id: bigint): boolean {
    return resultBool(rcall(cluster, routeralive, id, null));
  }

  /** Restart one replica; it catches up from AppendEntries or an InstallSnapshot. */
  /** @caps !actors */
  export function raftRestartNode(cluster: RaftCluster, id: bigint): boolean {
    return resultBool(rcall(cluster, routeralive, id, true));
  }

  /** Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off). */
  /** @caps !actors */
  export function raftSetChaos(cluster: RaftCluster, dropEvery: bigint, dupEvery: bigint, reorderEvery: bigint): boolean {
    return resultBool(rcall(cluster, routerchaos, dropEvery, dupEvery, reorderEvery));
  }

  /** Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout. */
  /** @caps !actors */
  export function raftChaosStats(cluster: RaftCluster): [bigint, bigint, bigint, bigint] | null {
    return rcallAs(cluster, routerstats, null, null, ResStats(f, d, u, r), [f, d, u, r]);
  }

  /** Return the discovered majority-backed leader id, or -1 while none is known. */
  /** @caps !actors */
  export function raftLeader(cluster: RaftCluster): bigint {
    return rcallAs(cluster, routerleader, null, -1n, ResLeader(id), id);
  }

  /** Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped. */
  /** @caps !actors */
  export function raftAwaitLeader(cluster: RaftCluster, timeoutMs: bigint): bigint {
    if ((!al_truthy(__acr_rt_pid_alive(raftclusterRouter(cluster))))) {
      return -1n;
    } else {
      const lid = raftLeader(cluster);
      if (((lid >= 0n) ||
        (timeoutMs <= 0n) ||
        (!al_truthy(__acr_rt_pid_alive(raftclusterRouter(cluster)))))) {
        return lid;
      } else {
        sleepMs(10n);
        return raftAwaitLeader(cluster, al_wrap((timeoutMs - 10n)));
      }
    }
  }

  /** Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil. */
  /** @caps !actors */
  export function raftNodeState(cluster: RaftCluster, id: bigint): RaftNodeState | null {
    return rcallAs(cluster, routerinspect, id(), null, ResState(st), st);
  }

  /** Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot. */
  /** @caps !actors */
  export function raftSnapshot(cluster: RaftCluster): boolean {
    return resultBool(rcall(cluster, routersnapshot));
  }

  /** Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once. */
  /** @caps !actors */
  export function raftClusterStop(cluster: RaftCluster): boolean {
    const rt = raftclusterRouter(cluster);
    if ((!al_truthy(__acr_rt_pid_alive(rt)))) {
      return null;
    } else {
      const ref_2 = newRef(cluster);
      if ((ref_2 < 0n)) {
        return null;
      } else {
        drainStale(ref_2);
        monitor(rt);
        send(rt, RouterStop(self(), ref_2));
        const __xar_msg = recvTimeout(2000n); // recv-match
        if (__xar_msg === null) {
          return null;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "RaftReply")) {
            const r = __xar_m.ref;
            const res = __xar_m.res;
            if ((r === ref_2)) {
              {
                const __xar_msg_2 = recvTimeout(2000n); // recv-match
                if (__xar_msg_2 === null) {
                  null;
                } else {
                  const __xar_m_2 = __xar_msg_2[1];
                  if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                    ((p) => al_equal(p, rt))(head(tail(__xar_m_2))))) {
                    const p = head(tail(__xar_m_2));
                    true;
                  }
                }
              }
              return resultBool(res);
            }
          }
          if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
            const p = head(tail(__xar_m));
            if (al_equal(p, rt)) {
              return null;
            }
          }
          return null;
        }
      }
    }
  }

}

