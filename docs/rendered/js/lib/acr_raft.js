// [Alien pure view (js) | 157 fns, 15 structs | 90 effectful]
// effects: spawn=11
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
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_raft

// export: raftcommand, raftlogentry, raftnodestate, raftcluster, raftrole, make-raftlogentry, make-raftnodestate, raftlogentry-term, raftlogentry-index, raftlogentry-cmd, raftnodestate-id, raftnodestate-term, raftnodestate-role, raftnodestate-voted-for, raftnodestate-log, raftnodestate-last-index, raftnodestate-last-term, raftnodestate-commit-index, raftnodestate-last-applied, raftnodestate-snapshot-index, raftnodestate-snapshot-term, raftnodestate-snapshot-kv, raftnodestate-kv, raftnodestate-next-index, raftnodestate-match-index, raftnodestate-alive, raft-role-of, raft-majority, raft-log-up-to-date, raft-term-at, raft-log-length, raft-log-entries, raft-make-node, raft-request-vote, raft-handle-vote-reply, raft-become-leader, raft-client-append, raft-append-entries, raft-handle-append-reply, raft-advance-commit, raft-install-snapshot, raft-handle-snapshot-reply, raft-compact-log, raft-apply-committed, raft-read-ready, raft-cluster-start, raft-start-persistent, raft-kv-put, raft-kv-get, raft-kv-del, raft-kv-cas, raft-kv-put-on, raft-kv-get-on, raft-kv-del-on, raft-kv-cas-on, raft-add-voter, raft-add-voter-on, raft-remove-voter, raft-remove-voter-on, raft-voters, raft-node-voters, raft-partition, raft-heal, raft-kill-node, raft-restart-node, raft-set-chaos, raft-chaos-stats, raft-leader, raft-await-leader, raft-node-state, raft-snapshot, raft-cluster-stop

// import acr_ref as ref

// import acr_raft_store as rs

// import acr_raft_wire as rw

// import result

/** Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof. */
/** @typedef {("follower" | "candidate" | "leader")} AcrRaft__RaftRole */

/** Fixed-shape command tuple storing tag, key, expected/current value, and replacement value. */
/** @typedef {[string, string, string, string]} AcrRaft__RaftCommand */

/** A Raft log record carrying its originating term, absolute index, and state-machine command. */
class AcrRaft__RaftLogEntry {
  constructor(term, index, cmd) {
    this.term = term;
    this.index = index;
    this.cmd = cmd;
    Object.freeze(this);
  }
}

/**
 * Complete persistent and volatile state for one Raft replica. The log is an absolute-index
 * map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
 */
class AcrRaft__RaftNodeState {
  constructor(id, term, role, votedFor, log, lastIndex, lastTerm, commitIndex, lastApplied, snapshotIndex, snapshotTerm, snapshotKv, kv, nextIndex, matchIndex, alive) {
    this.id = id;
    this.term = term;
    this.role = role;
    this.votedFor = votedFor;
    this.log = log;
    this.lastIndex = lastIndex;
    this.lastTerm = lastTerm;
    this.commitIndex = commitIndex;
    this.lastApplied = lastApplied;
    this.snapshotIndex = snapshotIndex;
    this.snapshotTerm = snapshotTerm;
    this.snapshotKv = snapshotKv;
    this.kv = kv;
    this.nextIndex = nextIndex;
    this.matchIndex = matchIndex;
    this.alive = alive;
    Object.freeze(this);
  }
}

/** Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted). */
/** @typedef {{ tag: "AcrRaft__ResBool", ok: boolean } | { tag: "AcrRaft__ResVal", val: (string | null) } | { tag: "AcrRaft__ResNotLeader", hint: bigint } | { tag: "AcrRaft__ResNotReady" } | { tag: "AcrRaft__ResLeader", leaderId: bigint } | { tag: "AcrRaft__ResState", st: (AcrRaft__RaftNodeState | null) } | { tag: "AcrRaft__ResVoters", voters: readonly bigint[] } | { tag: "AcrRaft__ResStats", forwarded: bigint, dropped: bigint, duplicated: bigint, reordered: bigint }} AcrRaft__RaftResult */
/** @param {boolean} ok @returns {AcrRaft__RaftResult} */
function AcrRaft__ResBool(ok) { return { tag: "AcrRaft__ResBool", ok }; }
/** @param {(string | null)} val @returns {AcrRaft__RaftResult} */
function AcrRaft__ResVal(val) { return { tag: "AcrRaft__ResVal", val }; }
/** @param {bigint} hint @returns {AcrRaft__RaftResult} */
function AcrRaft__ResNotLeader(hint) { return { tag: "AcrRaft__ResNotLeader", hint }; }
/** @returns {AcrRaft__RaftResult} */
function AcrRaft__ResNotReady() { return { tag: "AcrRaft__ResNotReady" }; }
/** @param {bigint} leaderId @returns {AcrRaft__RaftResult} */
function AcrRaft__ResLeader(leaderId) { return { tag: "AcrRaft__ResLeader", leaderId }; }
/** @param {(AcrRaft__RaftNodeState | null)} st @returns {AcrRaft__RaftResult} */
function AcrRaft__ResState(st) { return { tag: "AcrRaft__ResState", st }; }
/** @param {readonly bigint[]} voters @returns {AcrRaft__RaftResult} */
function AcrRaft__ResVoters(voters) { return { tag: "AcrRaft__ResVoters", voters }; }
/** @param {bigint} forwarded @param {bigint} dropped @param {bigint} duplicated @param {bigint} reordered @returns {AcrRaft__RaftResult} */
function AcrRaft__ResStats(forwarded, dropped, duplicated, reordered) { return { tag: "AcrRaft__ResStats", forwarded, dropped, duplicated, reordered }; }

/** Reply messages delivered to client actors; every RaftReply carries its request reference. */
/** @typedef {{ tag: "AcrRaft__RaftRefReply", ref: bigint } | { tag: "AcrRaft__RaftReply", ref: bigint, res: AcrRaft__RaftResult }} AcrRaft__RaftReplyControl */
/** @param {bigint} ref @returns {AcrRaft__RaftReplyControl} */
function AcrRaft__RaftRefReply(ref) { return { tag: "AcrRaft__RaftRefReply", ref }; }
/** @param {bigint} ref @param {AcrRaft__RaftResult} res @returns {AcrRaft__RaftReplyControl} */
function AcrRaft__RaftReply(ref, res) { return { tag: "AcrRaft__RaftReply", ref, res }; }

/** @typedef {(AcrRaft__RaftReplyControl | ["raft-write-ok", bigint])} AcrRaft__RaftReplyMsg */

/** Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums. */
/** @typedef {{ tag: "AcrRaft__RpcVoteReq", term: bigint, lastIndex: bigint, lastTerm: bigint } | { tag: "AcrRaft__RpcVoteResp", term: bigint, granted: boolean } | { tag: "AcrRaft__RpcAppendReq", term: bigint, prevIndex: bigint, prevTerm: bigint, entries: readonly AcrRaft__RaftLogEntry[], leaderCommit: bigint, round: bigint } | { tag: "AcrRaft__RpcAppendResp", term: bigint, success: boolean, matchIdx: bigint, round: bigint } | { tag: "AcrRaft__RpcSnapReq", term: bigint, lastIndex: bigint, lastTerm: bigint, kv: ReadonlyMap<string, string>, voters: readonly bigint[], round: bigint } | { tag: "AcrRaft__RpcSnapResp", term: bigint, success: boolean, lastIndex: bigint, round: bigint }} AcrRaft__RaftRpc */
/** @param {bigint} term @param {bigint} lastIndex @param {bigint} lastTerm @returns {AcrRaft__RaftRpc} */
function AcrRaft__RpcVoteReq(term, lastIndex, lastTerm) { return { tag: "AcrRaft__RpcVoteReq", term, lastIndex, lastTerm }; }
/** @param {bigint} term @param {boolean} granted @returns {AcrRaft__RaftRpc} */
function AcrRaft__RpcVoteResp(term, granted) { return { tag: "AcrRaft__RpcVoteResp", term, granted }; }
/** @param {bigint} term @param {bigint} prevIndex @param {bigint} prevTerm @param {readonly AcrRaft__RaftLogEntry[]} entries @param {bigint} leaderCommit @param {bigint} round @returns {AcrRaft__RaftRpc} */
function AcrRaft__RpcAppendReq(term, prevIndex, prevTerm, entries, leaderCommit, round) { return { tag: "AcrRaft__RpcAppendReq", term, prevIndex, prevTerm, entries, leaderCommit, round }; }
/** @param {bigint} term @param {boolean} success @param {bigint} matchIdx @param {bigint} round @returns {AcrRaft__RaftRpc} */
function AcrRaft__RpcAppendResp(term, success, matchIdx, round) { return { tag: "AcrRaft__RpcAppendResp", term, success, matchIdx, round }; }
/** @param {bigint} term @param {bigint} lastIndex @param {bigint} lastTerm @param {ReadonlyMap<string, string>} kv @param {readonly bigint[]} voters @param {bigint} round @returns {AcrRaft__RaftRpc} */
function AcrRaft__RpcSnapReq(term, lastIndex, lastTerm, kv, voters, round) { return { tag: "AcrRaft__RpcSnapReq", term, lastIndex, lastTerm, kv, voters, round }; }
/** @param {bigint} term @param {boolean} success @param {bigint} lastIndex @param {bigint} round @returns {AcrRaft__RaftRpc} */
function AcrRaft__RpcSnapResp(term, success, lastIndex, round) { return { tag: "AcrRaft__RpcSnapResp", term, success, lastIndex, round }; }

/** Client commands accepted by a leader replica. */
/** @typedef {{ tag: "AcrRaft__ClientWrite", cmd: AcrRaft__RaftCommand } | { tag: "AcrRaft__ClientRead", key: string }} AcrRaft__RaftClientReq */
/** @param {AcrRaft__RaftCommand} cmd @returns {AcrRaft__RaftClientReq} */
function AcrRaft__ClientWrite(cmd) { return { tag: "AcrRaft__ClientWrite", cmd }; }
/** @param {string} key @returns {AcrRaft__RaftClientReq} */
function AcrRaft__ClientRead(key) { return { tag: "AcrRaft__ClientRead", key }; }

/** Messages accepted by each autonomous replica actor. */
/** @typedef {{ tag: "AcrRaft__NodeRpc", from: bigint, rpc: AcrRaft__RaftRpc } | { tag: "AcrRaft__NodeClient", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, req: AcrRaft__RaftClientReq } | { tag: "AcrRaft__NodeInspect", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__NodeVoters", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__NodeCompact", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__NodeStoreDone", tok: bigint, rep: rs.Raftstorereply } | { tag: "AcrRaft__NodeTick" } | { tag: "AcrRaft__NodeCrash", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__NodeRestart", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__NodeStop" }} AcrRaft__RaftNodeControl */
/** @param {bigint} from @param {AcrRaft__RaftRpc} rpc @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeRpc(from, rpc) { return { tag: "AcrRaft__NodeRpc", from, rpc }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {AcrRaft__RaftClientReq} req @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeClient(replyTo, ref, req) { return { tag: "AcrRaft__NodeClient", replyTo, ref, req }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeInspect(replyTo, ref) { return { tag: "AcrRaft__NodeInspect", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeVoters(replyTo, ref) { return { tag: "AcrRaft__NodeVoters", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeCompact(replyTo, ref) { return { tag: "AcrRaft__NodeCompact", replyTo, ref }; }
/** @param {bigint} tok @param {rs.Raftstorereply} rep @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeStoreDone(tok, rep) { return { tag: "AcrRaft__NodeStoreDone", tok, rep }; }
/** @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeTick() { return { tag: "AcrRaft__NodeTick" }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeCrash(replyTo, ref) { return { tag: "AcrRaft__NodeCrash", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeRestart(replyTo, ref) { return { tag: "AcrRaft__NodeRestart", replyTo, ref }; }
/** @returns {AcrRaft__RaftNodeControl} */
function AcrRaft__NodeStop() { return { tag: "AcrRaft__NodeStop" }; }

/** Both mailbox hops can carry an inline AppendEntries reply unchanged. */
/** @typedef {(AcrRaft__RaftNodeControl | rw.Packedappend)} AcrRaft__RaftNodeMsg */

/** The router holds either format during reordering; this wrapper never goes on the wire. */
/** @typedef {{ tag: "AcrRaft__TransportRpc", rpc: AcrRaft__RaftRpc } | { tag: "AcrRaft__TransportPacked", packed: rw.Packedappend }} AcrRaft__RaftTransport */
/** @param {AcrRaft__RaftRpc} rpc @returns {AcrRaft__RaftTransport} */
function AcrRaft__TransportRpc(rpc) { return { tag: "AcrRaft__TransportRpc", rpc }; }
/** @param {rw.Packedappend} packed @returns {AcrRaft__RaftTransport} */
function AcrRaft__TransportPacked(packed) { return { tag: "AcrRaft__TransportPacked", packed }; }

/** Messages accepted by a replica's private heartbeat ticker actor. */
/** @typedef {{ tag: "AcrRaft__TickStop" }} AcrRaft__RaftTickMsg */
/** @returns {AcrRaft__RaftTickMsg} */
function AcrRaft__TickStop() { return { tag: "AcrRaft__TickStop" }; }

/** Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls). */
/** @typedef {{ tag: "AcrRaft__RouterAttach", nodes: ReadonlyMap<bigint, Pid<AcrRaft__RaftNodeMsg>> } | { tag: "AcrRaft__RouterRpc", from: bigint, to: bigint, rpc: AcrRaft__RaftRpc } | { tag: "AcrRaft__RouterRole", id: bigint, term: bigint, role: AcrRaft__RaftRole } | { tag: "AcrRaft__RouterVoters", voters: readonly bigint[] } | { tag: "AcrRaft__RouterNewRef", replyTo: Pid<AcrRaft__RaftReplyMsg> } | { tag: "AcrRaft__RouterClient", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, target: bigint, req: AcrRaft__RaftClientReq } | { tag: "AcrRaft__RouterInspect", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, id: bigint } | { tag: "AcrRaft__RouterNodeVoters", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, id: bigint } | { tag: "AcrRaft__RouterGetVoters", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__RouterSpawnNode", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, id: bigint } | { tag: "AcrRaft__RouterLeader", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__RouterPartition", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, groupA: readonly bigint[], groupB: readonly bigint[] } | { tag: "AcrRaft__RouterHeal", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__RouterAlive", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, id: bigint, alive: boolean } | { tag: "AcrRaft__RouterSnapshot", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__RouterChaos", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint, dropEvery: bigint, dupEvery: bigint, reorderEvery: bigint } | { tag: "AcrRaft__RouterStats", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint } | { tag: "AcrRaft__RouterStoreDone", tok: bigint, ok: boolean } | { tag: "AcrRaft__RouterStop", replyTo: Pid<AcrRaft__RaftReplyMsg>, ref: bigint }} AcrRaft__RaftRouterControl */
/** @param {ReadonlyMap<bigint, Pid<AcrRaft__RaftNodeMsg>>} nodes @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterAttach(nodes) { return { tag: "AcrRaft__RouterAttach", nodes }; }
/** @param {bigint} from @param {bigint} to @param {AcrRaft__RaftRpc} rpc @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterRpc(from, to, rpc) { return { tag: "AcrRaft__RouterRpc", from, to, rpc }; }
/** @param {bigint} id @param {bigint} term @param {AcrRaft__RaftRole} role @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterRole(id, term, role) { return { tag: "AcrRaft__RouterRole", id, term, role }; }
/** @param {readonly bigint[]} voters @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterVoters(voters) { return { tag: "AcrRaft__RouterVoters", voters }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterNewRef(replyTo) { return { tag: "AcrRaft__RouterNewRef", replyTo }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {bigint} target @param {AcrRaft__RaftClientReq} req @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterClient(replyTo, ref, target, req) { return { tag: "AcrRaft__RouterClient", replyTo, ref, target, req }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {bigint} id @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterInspect(replyTo, ref, id) { return { tag: "AcrRaft__RouterInspect", replyTo, ref, id }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {bigint} id @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterNodeVoters(replyTo, ref, id) { return { tag: "AcrRaft__RouterNodeVoters", replyTo, ref, id }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterGetVoters(replyTo, ref) { return { tag: "AcrRaft__RouterGetVoters", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {bigint} id @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterSpawnNode(replyTo, ref, id) { return { tag: "AcrRaft__RouterSpawnNode", replyTo, ref, id }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterLeader(replyTo, ref) { return { tag: "AcrRaft__RouterLeader", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {readonly bigint[]} groupA @param {readonly bigint[]} groupB @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterPartition(replyTo, ref, groupA, groupB) { return { tag: "AcrRaft__RouterPartition", replyTo, ref, groupA, groupB }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterHeal(replyTo, ref) { return { tag: "AcrRaft__RouterHeal", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {bigint} id @param {boolean} alive @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterAlive(replyTo, ref, id, alive) { return { tag: "AcrRaft__RouterAlive", replyTo, ref, id, alive }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterSnapshot(replyTo, ref) { return { tag: "AcrRaft__RouterSnapshot", replyTo, ref }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {bigint} dropEvery @param {bigint} dupEvery @param {bigint} reorderEvery @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterChaos(replyTo, ref, dropEvery, dupEvery, reorderEvery) { return { tag: "AcrRaft__RouterChaos", replyTo, ref, dropEvery, dupEvery, reorderEvery }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterStats(replyTo, ref) { return { tag: "AcrRaft__RouterStats", replyTo, ref }; }
/** @param {bigint} tok @param {boolean} ok @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterStoreDone(tok, ok) { return { tag: "AcrRaft__RouterStoreDone", tok, ok }; }
/** @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @returns {AcrRaft__RaftRouterControl} */
function AcrRaft__RouterStop(replyTo, ref) { return { tag: "AcrRaft__RouterStop", replyTo, ref }; }

/** Packed replies carry the two routing ids alongside the reply itself. */
/** @typedef {(AcrRaft__RaftRouterControl | rw.Packedappend)} AcrRaft__RaftRouterMsg */

/** Opaque handle to a running Raft transport router and its replica actors. */
class AcrRaft__RaftCluster {
  constructor(size, router) {
    this.size = size;
    this.router = router;
    Object.freeze(this);
  }
}

/** A leader-side client write waiting for its log index to commit in the recorded term. */
class AcrRaft__RaftPendWrite {
  constructor(term, replyTo, ref) {
    this.term = term;
    this.replyTo = replyTo;
    this.ref = ref;
    Object.freeze(this);
  }
}

/** A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later. */
class AcrRaft__RaftPendRead {
  constructor(round, replyTo, ref, key) {
    this.round = round;
    this.replyTo = replyTo;
    this.ref = ref;
    this.key = key;
    Object.freeze(this);
  }
}

/** Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls. */
class AcrRaft__RaftNodeRt {
  constructor(st, n, router, votes, leaderHint, round, acked, pendW, pendR, down, idle, leaderIdle, ticker, voters, snapVoters, configIndex, store, storeSeq) {
    this.st = st;
    this.n = n;
    this.router = router;
    this.votes = votes;
    this.leaderHint = leaderHint;
    this.round = round;
    this.acked = acked;
    this.pendW = pendW;
    this.pendR = pendR;
    this.down = down;
    this.idle = idle;
    this.leaderIdle = leaderIdle;
    this.ticker = ticker;
    this.voters = voters;
    this.snapVoters = snapVoters;
    this.configIndex = configIndex;
    this.store = store;
    this.storeSeq = storeSeq;
    Object.freeze(this);
  }
}

/** Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos. */
class AcrRaft__RaftRouterSt {
  constructor(n, nodes, voters, initVoters, store, groups, alive, terms, roles, cachedLeader, nextRef, dropEvery, dupEvery, reorderEvery, counterOffset, heldFrom, heldTo, held, statFwd, statDrop, statDup, statReord) {
    this.n = n;
    this.nodes = nodes;
    this.voters = voters;
    this.initVoters = initVoters;
    this.store = store;
    this.groups = groups;
    this.alive = alive;
    this.terms = terms;
    this.roles = roles;
    this.cachedLeader = cachedLeader;
    this.nextRef = nextRef;
    this.dropEvery = dropEvery;
    this.dupEvery = dupEvery;
    this.reorderEvery = reorderEvery;
    this.counterOffset = counterOffset;
    this.heldFrom = heldFrom;
    this.heldTo = heldTo;
    this.held = held;
    this.statFwd = statFwd;
    this.statDrop = statDrop;
    this.statDup = statDup;
    this.statReord = statReord;
    Object.freeze(this);
  }
}

/** Thread a struct through a sequence of (setter-fn value) updates in left-to-right order. */
// macro
function acr_raft__setSt(st, ...updates) {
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
function acr_raft__rcall(cluster, msgCtor, ...args) {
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
function acr_raft__rcallAs(cluster, msgCtor, args, default_, pat, expr) {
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
/** @param {AcrRaft__RaftNodeState} st @param {bigint} n @param {boolean} hasStore @returns {bigint} */
function acr_raft__electionTicks(st, n, hasStore) {
  const slots = ((n > 0n) ? n : 1n);
  const r0 = al_mod((acr_raft__raftnodestateId(st) & 1152921504606846975n), slots);
  const r1 = al_mod((acr_raft__raftnodestateTerm(st) & 1152921504606846975n), slots);
  return al_wrap((rw.minElectionTicksFor(hasStore) + al_wrap((rw.electionStaggerFor(hasStore) * al_mod(al_wrap((r0 + al_wrap((3n * r1)))), slots)))));
}

/** Return true when votes form a strict majority of total replicas without 61-bit multiply overflow. */
/** @param {bigint} votes @param {bigint} total @returns {boolean} */
function acr_raft__raftMajority(votes, total) {
  return (al_bool((total > 0n)) && al_bool((votes > al_wrap(al_div(total, 2n)))));
}

/** Compare candidate and voter log tails using Raft's term-first ordering. */
/** @param {bigint} candidateTerm @param {bigint} candidateIndex @param {bigint} voterTerm @param {bigint} voterIndex @returns {boolean} */
function acr_raft__raftLogUpToDate(candidateTerm, candidateIndex, voterTerm, voterIndex) {
  return (
    al_bool((candidateTerm > voterTerm)) ||
    (al_bool((candidateTerm === voterTerm)) && al_bool((candidateIndex >= voterIndex)))
  );
}

/** Return the term at an absolute index honoring the snapshot boundary, or -1 when absent. */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} index @returns {bigint} */
function acr_raft__raftTermAt(st, index) {
  const snap = acr_raft__raftnodestateSnapshotIndex(st);
  if ((index < snap)) {
    return -1n;
  } else if ((index === snap)) {
    return acr_raft__raftnodestateSnapshotTerm(st);
  } else if ((index > acr_raft__raftnodestateLastIndex(st))) {
    return -1n;
  } else if ((index === acr_raft__raftnodestateLastIndex(st))) {
    return acr_raft__raftnodestateLastTerm(st);
  } else {
    const entry = al_map_get_or(acr_raft__raftnodestateLog(st), index, null);
    if ((entry === null)) {
      return -1n;
    } else {
      return acr_raft__raftlogentryTerm(entry);
    }
  }
}

/** Count entries retained after the snapshot boundary. */
/** @param {AcrRaft__RaftNodeState} st @returns {bigint} */
function acr_raft__raftLogLength(st) {
  return al_wrap((acr_raft__raftnodestateLastIndex(st) - acr_raft__raftnodestateSnapshotIndex(st)));
}

/** Collect retained entries with indices in [from, to] into a chronological list (wrap-safe). */
// local
/** @param {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} m @param {bigint} from @param {bigint} to @param {readonly AcrRaft__RaftLogEntry[]} acc @returns {readonly AcrRaft__RaftLogEntry[]} */
function acr_raft__logRange(m, from, to, acc) {
  if ((to < from)) {
    return acc;
  } else {
    const e = al_map_get_or(m, to, null);
    const acc1 = ((e === null) ? acc : cons(e, acc));
    if ((to === from)) {
      return acc1;
    } else {
      return acr_raft__logRange(m, from, al_wrap((to - 1n)), acc1);
    }
  }
}

/** Return every retained entry of a replica as a chronological list (tests and inspection). */
/** @param {AcrRaft__RaftNodeState} st @returns {readonly AcrRaft__RaftLogEntry[]} */
function acr_raft__raftLogEntries(st) {
  const snap = acr_raft__raftnodestateSnapshotIndex(st);
  const last = acr_raft__raftnodestateLastIndex(st);
  if ((last <= snap)) {
    return null;
  } else {
    return acr_raft__logRange(acr_raft__raftnodestateLog(st), al_wrap((snap + 1n)), last, null);
  }
}

/** Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1). */
// local
/** @param {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} src @param {bigint} from @param {bigint} to @param {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} acc @returns {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} */
function acr_raft__logCopyRange(src, from, to, acc) {
  if ((from > to)) {
    return acc;
  } else {
    const acc1 = (src.has(from) ? mapPut(acc, from, (src.get(from) ?? null)) : acc);
    if ((from === to)) {
      return acc1;
    } else {
      return acr_raft__logCopyRange(src, al_wrap((from + 1n)), to, acc1);
    }
  }
}

/** Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1). */
// local
/** @param {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} m @param {bigint} from @param {bigint} to @returns {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} */
function acr_raft__logDropRange(m, from, to) {
  if ((from > to)) {
    return m;
  } else {
    const m1 = (m.has(from) ? mapDel(m, from) : m);
    if ((from === to)) {
      return m1;
    } else {
      return acr_raft__logDropRange(m1, al_wrap((from + 1n)), to);
    }
  }
}

/** Change the indexed log and its cached tail together, allocating just one state record. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} log @param {bigint} idx @param {bigint} term @returns {AcrRaft__RaftNodeState} */
function acr_raft__stWithLogTail(st, log, idx, term) {
  return acr_raft__makeRaftnodestate(
    acr_raft__raftnodestateId(st),
    acr_raft__raftnodestateTerm(st),
    acr_raft__raftnodestateRole(st),
    acr_raft__raftnodestateVotedFor(st),
    log,
    idx,
    term,
    acr_raft__raftnodestateCommitIndex(st),
    acr_raft__raftnodestateLastApplied(st),
    acr_raft__raftnodestateSnapshotIndex(st),
    acr_raft__raftnodestateSnapshotTerm(st),
    acr_raft__raftnodestateSnapshotKv(st),
    acr_raft__raftnodestateKv(st),
    acr_raft__raftnodestateNextIndex(st),
    acr_raft__raftnodestateMatchIndex(st),
    acr_raft__raftnodestateAlive(st)
  );
}

/** Append one entry at last-index + 1 in O(log n), updating the cached tail index and term. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {AcrRaft__RaftLogEntry} e @returns {AcrRaft__RaftNodeState} */
function acr_raft__stAppend(st, e) {
  const idx = acr_raft__raftlogentryIndex(e);
  return acr_raft__stWithLogTail(st, mapPut(acr_raft__raftnodestateLog(st), idx, e), idx, acr_raft__raftlogentryTerm(e));
}

/** Drop every entry after keep-index (conflict truncation), recomputing the cached tail. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {bigint} keepIndex @returns {AcrRaft__RaftNodeState} */
function acr_raft__stTruncateAfter(st, keepIndex) {
  return acr_raft__stWithLogTail(st, acr_raft__logDropRange(acr_raft__raftnodestateLog(st), al_wrap((keepIndex + 1n)), acr_raft__raftnodestateLastIndex(st)), keepIndex, acr_raft__raftTermAt(st, keepIndex));
}

/** Insert chronological entries into an indexed log map. */
// local
/** @param {readonly AcrRaft__RaftLogEntry[]} entries @param {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} acc @returns {ReadonlyMap<bigint, AcrRaft__RaftLogEntry>} */
function acr_raft__logIndexList(entries, acc) {
  if ((entries === null)) {
    return acc;
  } else {
    return acr_raft__logIndexList(tail(entries), mapPut(acc, acr_raft__raftlogentryIndex(head(entries)), head(entries)));
  }
}

/** Return the last entry of a chronological list, or nil when empty. */
// local
/** @param {readonly AcrRaft__RaftLogEntry[]} entries @returns {(AcrRaft__RaftLogEntry | null)} */
function acr_raft__listLastEntry(entries) {
  if ((entries === null)) {
    return null;
  } else if ((tail(entries) === null)) {
    return head(entries);
  } else {
    return acr_raft__listLastEntry(tail(entries));
  }
}

/** Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles. */
/** @param {string} role @returns {AcrRaft__RaftRole} */
function acr_raft__raftRoleOf(role) {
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
/** @param {bigint} id @param {bigint} term @param {string} role0 @param {(bigint | null)} votedFor @param {readonly AcrRaft__RaftLogEntry[]} entries @param {bigint} commitIndex @param {bigint} snapIdx @param {bigint} snapTerm @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftMakeNode(id, term, role0, votedFor, entries, commitIndex, snapIdx, snapTerm) {
  const role = acr_raft__raftRoleOf(role0);
  const last = acr_raft__listLastEntry(entries);
  const lastIndex = ((last === null) ? snapIdx : acr_raft__raftlogentryIndex(last));
  const lastTerm = ((last === null) ? snapTerm : acr_raft__raftlogentryTerm(last));
  return acr_raft__makeRaftnodestate(
    id,
    term,
    role,
    votedFor,
    acr_raft__logIndexList(entries, new Map()),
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
/** @param {AcrRaft__RaftNodeState} st @param {bigint} rpcTerm @returns {AcrRaft__RaftNodeState} */
function acr_raft__stepDownIfHigher(st, rpcTerm) {
  if ((rpcTerm > acr_raft__raftnodestateTerm(st))) {
    return acr_raft__setSt(st, acr_raft__raftnodestateWithTerm(rpcTerm), acr_raft__raftnodestateWithRole(sym("follower")), acr_raft__raftnodestateWithVotedFor(null));
  } else {
    return st;
  }
}

/** Transition a replica to follower in its current term without clearing voted-for. */
// local
/** @param {AcrRaft__RaftNodeState} st @returns {AcrRaft__RaftNodeState} */
function acr_raft__becomeFollower(st) {
  if (al_eq(acr_raft__raftnodestateRole(st), sym("follower"))) {
    return st;
  } else {
    return acr_raft__raftnodestateWithRole(st, sym("follower"));
  }
}

/** Apply one replicated key/value command atomically, returning updated map and CAS status. */
// local
/** @param {ReadonlyMap<string, string>} kv @param {AcrRaft__RaftCommand} cmd @returns {[ReadonlyMap<string, string>, boolean]} */
function acr_raft__applyCommandRes(kv, cmd) {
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
/** @param {AcrRaft__RaftNodeState} st @param {bigint} idx @param {ReadonlyMap<string, string>} kv @returns {AcrRaft__RaftNodeState} */
function acr_raft__stWithApplied(st, idx, kv) {
  return acr_raft__makeRaftnodestate(
    acr_raft__raftnodestateId(st),
    acr_raft__raftnodestateTerm(st),
    acr_raft__raftnodestateRole(st),
    acr_raft__raftnodestateVotedFor(st),
    acr_raft__raftnodestateLog(st),
    acr_raft__raftnodestateLastIndex(st),
    acr_raft__raftnodestateLastTerm(st),
    acr_raft__raftnodestateCommitIndex(st),
    idx,
    acr_raft__raftnodestateSnapshotIndex(st),
    acr_raft__raftnodestateSnapshotTerm(st),
    acr_raft__raftnodestateSnapshotKv(st),
    kv,
    acr_raft__raftnodestateNextIndex(st),
    acr_raft__raftnodestateMatchIndex(st),
    acr_raft__raftnodestateAlive(st)
  );
}

/** Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {boolean} collect @param {readonly [bigint, boolean][]} results @returns {[AcrRaft__RaftNodeState, readonly [bigint, boolean][]]} */
function acr_raft__applyCollect(st, collect, results) {
  const idx = al_wrap((acr_raft__raftnodestateLastApplied(st) + 1n));
  const e = (
    (idx <= acr_raft__raftnodestateCommitIndex(st))
      ? (acr_raft__raftnodestateLog(st).get(idx) ?? null)
      : null
  );
  if ((e === null)) {
    return cons(st, results);
  } else {
    const res = acr_raft__applyCommandRes(acr_raft__raftnodestateKv(st), acr_raft__raftlogentryCmd(e));
    return acr_raft__applyCollect(acr_raft__stWithApplied(st, idx, head(res)), collect, (al_truthy(collect) ? cons(cons(idx, tail(res)), results) : results));
  }
}

/** Advance last-applied up to commit-index, applying newly committed entries to kv. */
/** @param {AcrRaft__RaftNodeState} st @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftApplyCommitted(st) {
  return head(acr_raft__applyCollect(st, null, null));
}

/** Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules. */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} candidate @param {bigint} term @param {bigint} lastTerm @param {bigint} lastIndex @returns {[AcrRaft__RaftNodeState, boolean]} */
function acr_raft__raftRequestVote(st, candidate, term, lastTerm, lastIndex) {
  if (((term < acr_raft__raftnodestateTerm(st)) ||
    (term < 0n) ||
    (term >= 1152921504606846974n) ||
    (candidate < 0n) ||
    (lastTerm < 0n) ||
    (lastTerm > term) ||
    (lastIndex < 0n) ||
    (lastIndex >= 1152921504606846974n))) {
    return cons(st, null);
  } else {
    const st1 = acr_raft__stepDownIfHigher(st, term);
    const vf = acr_raft__raftnodestateVotedFor(st1);
    const voteOk = (al_bool((vf === null)) || al_bool((vf === candidate)));
    const logOk = acr_raft__raftLogUpToDate(lastTerm, lastIndex, acr_raft__raftnodestateLastTerm(st1), acr_raft__raftnodestateLastIndex(st1));
    const grant = (al_truthy(voteOk) ? logOk : null);
    if (al_truthy(grant)) {
      const voted = acr_raft__raftnodestateWithVotedFor(st1, candidate);
      return cons(
        ((candidate === acr_raft__raftnodestateId(st1)) ? voted : acr_raft__becomeFollower(voted)),
        true
      );
    } else {
      return cons(st1, null);
    }
  }
}

/** Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote. */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} replyTerm @param {boolean} granted @returns {[AcrRaft__RaftNodeState, boolean]} */
function acr_raft__raftHandleVoteReply(st, replyTerm, granted) {
  if ((replyTerm >= 1152921504606846974n)) {
    return cons(st, null);
  } else if ((replyTerm > acr_raft__raftnodestateTerm(st))) {
    return cons(acr_raft__stepDownIfHigher(st, replyTerm), null);
  } else {
    return cons(
      st,
      (
        al_truthy(granted)
          ? (
            al_eq(acr_raft__raftnodestateRole(st), sym("candidate")) &&
            al_bool((replyTerm === acr_raft__raftnodestateTerm(st)))
          )
          : null
      )
    );
  }
}

/** Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe). */
/** @param {AcrRaft__RaftNodeState} st @param {AcrRaft__RaftCommand} cmd @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftClientAppend(st, cmd) {
  if ((acr_raft__raftnodestateLastIndex(st) >= 1152921504606846973n)) {
    return st;
  } else {
    const idx = al_wrap((acr_raft__raftnodestateLastIndex(st) + 1n));
    const id = acr_raft__raftnodestateId(st);
    const st1 = acr_raft__stAppend(st, acr_raft__makeRaftlogentry(acr_raft__raftnodestateTerm(st), idx, cmd));
    return acr_raft__raftnodestateWithMatchIndex(
      acr_raft__raftnodestateWithNextIndex(
        st1,
        mapPut(acr_raft__raftnodestateNextIndex(st1), id, al_wrap((idx + 1n)))
      ),
      mapPut(acr_raft__raftnodestateMatchIndex(st1), id, idx)
    );
  }
}

/**
 * Promote a candidate: reset peer progress and append the current-term no-op entry so the
 * new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
 */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} n @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftBecomeLeader(st, n) {
  return acr_raft__becomeLeaderVoters(st, rs.votersInit(n));
}

/**
 * Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
 * or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
 */
// local
/** @param {AcrRaft__RaftNodeState} st @param {readonly AcrRaft__RaftLogEntry[]} entries @param {bigint} expectedIndex @param {bigint} rpcTerm @param {bigint} prevTerm @returns {([AcrRaft__RaftNodeState, bigint] | null)} */
function acr_raft__mergeContiguous(st, entries, expectedIndex, rpcTerm, prevTerm) {
  if ((entries === null)) {
    return cons(st, al_wrap((expectedIndex - 1n)));
  } else {
    const e = head(entries);
    const i = acr_raft__raftlogentryIndex(e);
    const et = acr_raft__raftlogentryTerm(e);
    if (((!(i === expectedIndex)) || (et < 0n) || (expectedIndex >= 1152921504606846974n))) {
      return null;
    } else {
      const snap = acr_raft__raftnodestateSnapshotIndex(st);
      const last = acr_raft__raftnodestateLastIndex(st);
      const nextExp = al_wrap((expectedIndex + 1n));
      if ((i < snap)) {
        return acr_raft__mergeContiguous(st, tail(entries), nextExp, rpcTerm, prevTerm);
      } else if (((et > rpcTerm) || (et < prevTerm))) {
        return null;
      } else if ((i === snap)) {
        if ((et === acr_raft__raftnodestateSnapshotTerm(st))) {
          return acr_raft__mergeContiguous(st, tail(entries), nextExp, rpcTerm, et);
        } else {
          return null;
        }
      } else if ((i > al_wrap((last + 1n)))) {
        return null;
      } else if ((i === al_wrap((last + 1n)))) {
        return acr_raft__mergeContiguous(acr_raft__stAppend(st, e), tail(entries), nextExp, rpcTerm, et);
      } else if ((acr_raft__raftTermAt(st, i) === et)) {
        return acr_raft__mergeContiguous(st, tail(entries), nextExp, rpcTerm, et);
      } else if ((i <= acr_raft__raftnodestateCommitIndex(st))) {
        return null;
      } else {
        return acr_raft__mergeContiguous(acr_raft__stAppend(acr_raft__stTruncateAfter(st, al_wrap((i - 1n))), e), tail(entries), nextExp, rpcTerm, et);
      }
    }
  }
}

/**
 * Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
 * truncation, and a monotonic commit-index bounded by the last new entry, then apply.
 */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} term @param {bigint} prevIndex @param {bigint} prevTerm @param {readonly AcrRaft__RaftLogEntry[]} entries @param {bigint} leaderCommit @returns {[AcrRaft__RaftNodeState, boolean]} */
function acr_raft__raftAppendEntries(st, term, prevIndex, prevTerm, entries, leaderCommit) {
  if (((term < acr_raft__raftnodestateTerm(st)) || (term >= 1152921504606846974n))) {
    return cons(st, null);
  } else {
    const st1 = acr_raft__becomeFollower(acr_raft__stepDownIfHigher(st, term));
    if (((prevIndex < 0n) ||
      (prevIndex >= 1152921504606846974n) ||
      (prevTerm < 0n) ||
      (prevTerm > term) ||
      (prevIndex > acr_raft__raftnodestateLastIndex(st1)))) {
      return cons(st1, null);
    } else if (((prevIndex >= acr_raft__raftnodestateSnapshotIndex(st1)) &&
      (!(acr_raft__raftTermAt(st1, prevIndex) === prevTerm)))) {
      return cons(st1, null);
    } else {
      const res = acr_raft__mergeContiguous(st1, entries, al_wrap((prevIndex + 1n)), term, prevTerm);
      if ((res === null)) {
        return cons(st1, null);
      } else {
        const merged = head(res);
        const lastNew = tail(res);
        const oldCommit = acr_raft__raftnodestateCommitIndex(merged);
        const cand = ((leaderCommit < lastNew) ? leaderCommit : lastNew);
        const newCommit = ((cand > oldCommit) ? cand : oldCommit);
        const st2 = ((newCommit > oldCommit) ? acr_raft__raftnodestateWithCommitIndex(merged, newCommit) : merged);
        return cons(
          (
            (newCommit > acr_raft__raftnodestateLastApplied(st2))
              ? acr_raft__raftApplyCommitted(st2)
              : st2
          ),
          true
        );
      }
    }
  }
}

/** Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries. */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} n @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftAdvanceCommit(st, n) {
  return acr_raft__raftApplyCommitted(acr_raft__advanceCommitVoters(st, rs.votersInit(n), acr_raft__raftnodestateLastIndex(st)));
}

/** Handle AppendEntriesReply on a leader and apply any newly committed entries. */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} peer @param {bigint} replyTerm @param {boolean} success @param {bigint} matchIdx @param {bigint} clusterSize @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftHandleAppendReply(st, peer, replyTerm, success, matchIdx, clusterSize) {
  return acr_raft__raftApplyCommitted(acr_raft__appendReplyVoters(st, peer, replyTerm, success, matchIdx, rs.votersInit(clusterSize)));
}

/**
 * Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
 * retain the log suffix only when the snapshot's last entry matches the local log.
 */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} term @param {bigint} lastIncludedIndex @param {bigint} lastIncludedTerm @param {ReadonlyMap<string, string>} snapKv @returns {[AcrRaft__RaftNodeState, boolean]} */
function acr_raft__raftInstallSnapshot(st, term, lastIncludedIndex, lastIncludedTerm, snapKv) {
  if (((term < acr_raft__raftnodestateTerm(st)) ||
    (term >= 1152921504606846974n) ||
    (lastIncludedIndex <= 0n) ||
    (lastIncludedIndex >= 1152921504606846974n) ||
    (lastIncludedTerm < 0n) ||
    (lastIncludedTerm > term))) {
    return cons(st, null);
  } else {
    const st1 = acr_raft__becomeFollower(acr_raft__stepDownIfHigher(st, term));
    if (((lastIncludedIndex <= acr_raft__raftnodestateCommitIndex(st1)) ||
      (lastIncludedIndex <= acr_raft__raftnodestateSnapshotIndex(st1)))) {
      return cons(st1, true);
    } else {
      const sameEntry = al_bool((acr_raft__raftTermAt(st1, lastIncludedIndex) === lastIncludedTerm));
      const newLog = (
        al_truthy(sameEntry)
          ? (
            (lastIncludedIndex === acr_raft__raftnodestateLastIndex(st1))
              ? new Map()
              : acr_raft__logDropRange(acr_raft__raftnodestateLog(st1), al_wrap((acr_raft__raftnodestateSnapshotIndex(st1) + 1n)), lastIncludedIndex)
          )
          : new Map()
      );
      const lastIndex = (al_truthy(sameEntry) ? acr_raft__raftnodestateLastIndex(st1) : lastIncludedIndex);
      const lastTerm = (al_truthy(sameEntry) ? acr_raft__raftnodestateLastTerm(st1) : lastIncludedTerm);
      return cons(
        acr_raft__makeRaftnodestate(
          acr_raft__raftnodestateId(st1),
          acr_raft__raftnodestateTerm(st1),
          sym("follower"),
          acr_raft__raftnodestateVotedFor(st1),
          newLog,
          lastIndex,
          lastTerm,
          lastIncludedIndex,
          lastIncludedIndex,
          lastIncludedIndex,
          lastIncludedTerm,
          snapKv,
          snapKv,
          acr_raft__raftnodestateNextIndex(st1),
          acr_raft__raftnodestateMatchIndex(st1),
          acr_raft__raftnodestateAlive(st1)
        ),
        true
      );
    }
  }
}

/** Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits. */
/** @param {AcrRaft__RaftNodeState} st @param {bigint} peer @param {bigint} replyTerm @param {boolean} success @param {bigint} snapIndex @param {bigint} clusterSize @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftHandleSnapshotReply(st, peer, replyTerm, success, snapIndex, clusterSize) {
  return acr_raft__raftApplyCommitted(acr_raft__snapshotReplyVoters(st, peer, replyTerm, success, snapIndex, rs.votersInit(clusterSize)));
}

/**
 * Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
 * O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
 */
/** @param {AcrRaft__RaftNodeState} st @returns {AcrRaft__RaftNodeState} */
function acr_raft__raftCompactLog(st) {
  const st1 = (
    (acr_raft__raftnodestateCommitIndex(st) > acr_raft__raftnodestateLastApplied(st))
      ? acr_raft__raftApplyCommitted(st)
      : st
  );
  const idx = acr_raft__raftnodestateLastApplied(st1);
  const snap = acr_raft__raftnodestateSnapshotIndex(st1);
  const tm = acr_raft__raftTermAt(st1, idx);
  if (((idx <= snap) || (tm < 0n))) {
    return st1;
  } else {
    const last = acr_raft__raftnodestateLastIndex(st1);
    const newLog = ((idx === last) ? new Map() : ((al_wrap((last - idx)) < al_wrap((idx - snap))) ? acr_raft__logCopyRange(acr_raft__raftnodestateLog(st1), al_wrap((idx + 1n)), last, new Map()) : acr_raft__logDropRange(acr_raft__raftnodestateLog(st1), al_wrap((snap + 1n)), idx)));
    return acr_raft__raftnodestateWithSnapshotKv(
      acr_raft__raftnodestateWithSnapshotTerm(
        acr_raft__raftnodestateWithSnapshotIndex(acr_raft__raftnodestateWithLog(st1, newLog), idx),
        tm
      ),
      acr_raft__raftnodestateKv(st1)
    );
  }
}

/**
 * ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
 * from its current term, so its commit-index covers every previously committed write.
 */
/** @param {AcrRaft__RaftNodeState} st @returns {boolean} */
function acr_raft__raftReadReady(st) {
  return (
    al_eq(acr_raft__raftnodestateRole(st), sym("leader")) &&
    al_bool((acr_raft__raftTermAt(st, acr_raft__raftnodestateCommitIndex(st)) === acr_raft__raftnodestateTerm(st)))
  );
}

/** True when command cmd is a Raft §6 membership configuration entry. */
// local
/** @param {AcrRaft__RaftCommand} cmd @returns {boolean} */
function acr_raft__configCmdP(cmd) {
  const tag = al_at(cmd, 0n);
  return (al_eq(tag, sym("cfg-add")) || al_eq(tag, sym("cfg-rem")));
}

/** Apply one config entry to voter list vs. */
// local
/** @param {readonly bigint[]} vs @param {AcrRaft__RaftCommand} cmd @returns {readonly bigint[]} */
function acr_raft__applyCfgCmd(vs, cmd) {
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
/** @param {readonly AcrRaft__RaftLogEntry[]} es @param {readonly bigint[]} vs @param {bigint} cidx @returns {[readonly bigint[], bigint]} */
function acr_raft__replayConfig(es, vs, cidx) {
  if ((es === null)) {
    return cons(vs, cidx);
  } else {
    const e = head(es);
    const cmd = acr_raft__raftlogentryCmd(e);
    if (al_truthy(acr_raft__configCmdP(cmd))) {
      return acr_raft__replayConfig(tail(es), acr_raft__applyCfgCmd(vs, cmd), acr_raft__raftlogentryIndex(e));
    } else {
      return acr_raft__replayConfig(tail(es), vs, cidx);
    }
  }
}

/** Recompute active voters and latest config index from snapshot voters and retained log. */
// local
/** @param {readonly bigint[]} snapVoters @param {AcrRaft__RaftNodeState} st @returns {[readonly bigint[], bigint]} */
function acr_raft__recomputeConfig(snapVoters, st) {
  return acr_raft__replayConfig(acr_raft__raftLogEntries(st), snapVoters, 0n);
}

/** Convert RaftLogEntry list into WalEntry list for disk persistence. */
// local
/** @param {readonly AcrRaft__RaftLogEntry[]} es @param {readonly rs.Walentry[]} acc @returns {readonly rs.Walentry[]} */
function acr_raft__entriesToWal(es, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    const c = acr_raft__raftlogentryCmd(e);
    return acr_raft__entriesToWal(tail(es), cons(
      rs.makeWalentry(
        acr_raft__raftlogentryTerm(e),
        acr_raft__raftlogentryIndex(e),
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
/** @param {readonly rs.Walentry[]} es @param {readonly AcrRaft__RaftLogEntry[]} acc @returns {readonly AcrRaft__RaftLogEntry[]} */
function acr_raft__walToEntries(es, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    return acr_raft__walToEntries(tail(es), cons(
      acr_raft__makeRaftlogentry(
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
/** @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__storeAwaitForward(back, tok) {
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
  send(back, AcrRaft__NodeStoreDone(tok, rep));
  return sym("done");
}

/** One-shot proxy for StoreInitNode. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {bigint} nid @param {readonly bigint[]} vs @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxyInit(store, nid, vs, back, tok) {
  send(store, rs.storeinitnode(nid, vs, self()));
  return acr_raft__storeAwaitForward(back, tok);
}

/** One-shot proxy for StoreSaveMeta. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {bigint} nid @param {bigint} term @param {(bigint | null)} vf @param {readonly bigint[]} vs @param {readonly bigint[]} baseVs @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxyMeta(store, nid, term, vf, vs, baseVs, back, tok) {
  send(store, rs.storesavemeta(nid, term, vf, vs, baseVs, self()));
  return acr_raft__storeAwaitForward(back, tok);
}

/** One-shot proxy for StoreAppend. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {bigint} nid @param {readonly rs.Walentry[]} es @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxyAppend(store, nid, es, back, tok) {
  send(store, rs.storeappend(nid, es, self()));
  return acr_raft__storeAwaitForward(back, tok);
}

/** One-shot proxy for StoreTruncate. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {bigint} nid @param {bigint} keep @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxyTrunc(store, nid, keep, back, tok) {
  send(store, rs.storetruncate(nid, keep, self()));
  return acr_raft__storeAwaitForward(back, tok);
}

/** One-shot proxy for StoreSaveSnap. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {bigint} nid @param {bigint} term @param {(bigint | null)} vf @param {readonly bigint[]} vs @param {bigint} sidx @param {bigint} sterm @param {readonly bigint[]} svs @param {ReadonlyMap<string, string>} skv @param {readonly rs.Walentry[]} rem @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxySnap(store, nid, term, vf, vs, sidx, sterm, svs, skv, rem, back, tok) {
  send(store, rs.storesavesnap(nid, term, vf, vs, sidx, sterm, svs, skv, rem, self()));
  return acr_raft__storeAwaitForward(back, tok);
}

/** One-shot proxy for StoreCloseNode. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {bigint} nid @param {Pid<AcrRaft__RaftNodeMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxyClose(store, nid, back, tok) {
  send(store, rs.storeclosenode(nid, self()));
  return acr_raft__storeAwaitForward(back, tok);
}

/** One-shot proxy for StoreShutdown used by the router on cluster stop. */
// local
/** @param {Pid<rs.Raftstoremsg>} store @param {Pid<AcrRaft__RaftRouterMsg>} back @param {bigint} tok @caps !actors @returns {string} */
function acr_raft__proxyShutdown(store, back, tok) {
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
  send(back, AcrRaft__RouterStoreDone(tok, ok));
  return sym("done");
}

/**
 * Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
 * so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
 */
// local
/** @param {bigint} rem @caps !actors @returns {boolean} */
function acr_raft__drainStaleTicks(rem) {
  if ((rem <= 0n)) {
    return true;
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__NodeTick")) {
        return acr_raft__drainStaleTicks(al_wrap((rem - 1n)));
      }
      return null;
    }
  }
}

/** Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages. */
// local
/** @param {bigint} tok @caps !actors @returns {rs.Raftstorereply} */
function acr_raft__awaitNodeStore(tok) {
  const rep = (() => {
    const __xar_msg = recvTimeout(10000n); // recv-match
    if (__xar_msg === null) {
      return rs.storeack(null, "store reply timeout");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__NodeStoreDone")) {
        const t0 = __xar_m.tok;
        const rep = __xar_m.rep;
        if ((t0 === tok)) {
          return rep;
        }
      }
      return null;
    }
  })();
  acr_raft__drainStaleTicks(256n);
  return rep;
}

/** Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout). */
// local
/** @param {rs.Raftstorereply} rep @returns {boolean} */
function acr_raft__storeAckOk(rep) {
  const __xar_m = rep;
  if (false) {
    return ok;
  }
  return null;
}

/** Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__persistMeta(rt) {
  const store = acr_raft__raftnodertStore(rt);
  if ((store === null)) {
    return cons(rt, true);
  } else {
    const st = acr_raft__raftnodertSt(rt);
    const tok = al_wrap((acr_raft__raftnodertStoreSeq(rt) + 1n));
    spawn(
      acr_raft__proxyMeta,
      [
        store,
        acr_raft__raftnodestateId(st),
        acr_raft__raftnodestateTerm(st),
        acr_raft__raftnodestateVotedFor(st),
        acr_raft__raftnodertVoters(rt),
        acr_raft__raftnodertSnapVoters(rt),
        self(),
        tok
      ]
    );
    return cons(acr_raft__raftnodertWithStoreSeq(rt, tok), acr_raft__storeAckOk(acr_raft__awaitNodeStore(tok)));
  }
}

/** Persist appended log entries synchronously; returns (cons rt ok). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {readonly AcrRaft__RaftLogEntry[]} es @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__persistAppend(rt, es) {
  const store = acr_raft__raftnodertStore(rt);
  if (((store === null) || (es === null))) {
    return cons(rt, true);
  } else {
    const tok = al_wrap((acr_raft__raftnodertStoreSeq(rt) + 1n));
    spawn(
      acr_raft__proxyAppend,
      [
        store,
        acr_raft__raftnodestateId(acr_raft__raftnodertSt(rt)),
        acr_raft__entriesToWal(es, null),
        self(),
        tok
      ]
    );
    return cons(acr_raft__raftnodertWithStoreSeq(rt, tok), acr_raft__storeAckOk(acr_raft__awaitNodeStore(tok)));
  }
}

/** Persist a conflict truncation record synchronously; returns (cons rt ok). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} keepIdx @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__persistTruncate(rt, keepIdx) {
  const store = acr_raft__raftnodertStore(rt);
  if ((store === null)) {
    return cons(rt, true);
  } else {
    const tok = al_wrap((acr_raft__raftnodertStoreSeq(rt) + 1n));
    spawn(
      acr_raft__proxyTrunc,
      [store, acr_raft__raftnodestateId(acr_raft__raftnodertSt(rt)), keepIdx, self(), tok]
    );
    return cons(acr_raft__raftnodertWithStoreSeq(rt, tok), acr_raft__storeAckOk(acr_raft__awaitNodeStore(tok)));
  }
}

/** Persist snapshot + compacted WAL atomically; returns (cons rt ok). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__persistSnap(rt) {
  const store = acr_raft__raftnodertStore(rt);
  if ((store === null)) {
    return cons(rt, true);
  } else {
    const st = acr_raft__raftnodertSt(rt);
    const tok = al_wrap((acr_raft__raftnodertStoreSeq(rt) + 1n));
    const rem = acr_raft__entriesToWal(acr_raft__raftLogEntries(st), null);
    spawn(
      acr_raft__proxySnap,
      [
        store,
        acr_raft__raftnodestateId(st),
        acr_raft__raftnodestateTerm(st),
        acr_raft__raftnodestateVotedFor(st),
        acr_raft__raftnodertVoters(rt),
        acr_raft__raftnodestateSnapshotIndex(st),
        acr_raft__raftnodestateSnapshotTerm(st),
        acr_raft__raftnodertSnapVoters(rt),
        acr_raft__raftnodestateSnapshotKv(st),
        rem,
        self(),
        tok
      ]
    );
    return cons(acr_raft__raftnodertWithStoreSeq(rt, tok), acr_raft__storeAckOk(acr_raft__awaitNodeStore(tok)));
  }
}

/** Close a replica's WAL descriptor cleanly on crash simulation. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__persistClose(rt) {
  const store = acr_raft__raftnodertStore(rt);
  if ((store === null)) {
    return rt;
  } else {
    const tok = al_wrap((acr_raft__raftnodertStoreSeq(rt) + 1n));
    spawn(
      acr_raft__proxyClose,
      [store, acr_raft__raftnodestateId(acr_raft__raftnodertSt(rt)), self(), tok]
    );
    acr_raft__awaitNodeStore(tok);
    return acr_raft__raftnodertWithStoreSeq(rt, tok);
  }
}

/** Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__persistRecover(rt) {
  const store = acr_raft__raftnodertStore(rt);
  if ((store === null)) {
    return cons(rt, true);
  } else {
    const st0 = acr_raft__raftnodertSt(rt);
    const nid = acr_raft__raftnodestateId(st0);
    const tok = al_wrap((acr_raft__raftnodertStoreSeq(rt) + 1n));
    const rt0 = acr_raft__raftnodertWithStoreSeq(rt, tok);
    spawn(acr_raft__proxyInit, [store, nid, acr_raft__raftnodertSnapVoters(rt0), self(), tok]);
    const __xar_m = acr_raft__awaitNodeStore(tok);
    if (false) {
      const entries = acr_raft__walToEntries(rs.raftrecoveredEntries(rec), null);
      const sidx = rs.raftrecoveredSnapIndex(rec);
      const sterm = rs.raftrecoveredSnapTerm(rec);
      const skv = rs.raftrecoveredSnapKv(rec);
      const svs = rs.raftrecoveredSnapVoters(rec);
      const last = acr_raft__listLastEntry(entries);
      const lidx = ((last === null) ? sidx : acr_raft__raftlogentryIndex(last));
      const lterm = ((last === null) ? sterm : acr_raft__raftlogentryTerm(last));
      const st1 = acr_raft__makeRaftnodestate(
        nid,
        rs.raftrecoveredTerm(rec),
        sym("follower"),
        rs.raftrecoveredVotedFor(rec),
        acr_raft__logIndexList(entries, new Map()),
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
      const cfg = acr_raft__recomputeConfig(svs, st1);
      const vs = ((head(cfg) === null) ? rs.raftrecoveredVoters(rec) : head(cfg));
      const rt1 = acr_raft__setSt(rt0, acr_raft__raftnodertWithSt(st1), acr_raft__raftnodertWithVoters(vs), acr_raft__raftnodertWithSnapVoters(svs), acr_raft__raftnodertWithConfigIndex(tail(cfg)), acr_raft__raftnodertWithN(al_len(vs)));
      return cons(rt1, true);
    }
    return cons(rt0, null);
  }
}

/** Count voters in vs whose match-index is at least idx (leader counts itself only if in vs). */
// local
/** @param {readonly bigint[]} vs @param {bigint} idx @param {bigint} leaderId @param {bigint} leaderLast @param {ReadonlyMap<bigint, bigint>} matchMap @param {bigint} acc @returns {bigint} */
function acr_raft__countReplicatedVoters(vs, idx, leaderId, leaderLast, matchMap, acc) {
  if ((vs === null)) {
    return acc;
  } else {
    const id = head(vs);
    const mi = ((id === leaderId) ? leaderLast : al_map_get_or(matchMap, id, 0n));
    return acr_raft__countReplicatedVoters(tail(vs), idx, leaderId, leaderLast, matchMap, ((mi >= idx) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Scan current-term entries downward from start-idx for the highest majority-replicated index over vs. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {readonly bigint[]} vs @param {bigint} curTerm @param {bigint} curCommit @param {bigint} idx @returns {bigint} */
function acr_raft__findFigure8CommitVoters(st, vs, curTerm, curCommit, idx) {
  if ((idx <= curCommit)) {
    return curCommit;
  } else if ((!(acr_raft__raftTermAt(st, idx) === curTerm))) {
    return curCommit;
  } else if (al_truthy(acr_raft__raftMajority(acr_raft__countReplicatedVoters(vs, idx, acr_raft__raftnodestateId(st), acr_raft__raftnodestateLastIndex(st), acr_raft__raftnodestateMatchIndex(st), 0n), al_len(vs)))) {
    return idx;
  } else {
    return acr_raft__findFigure8CommitVoters(st, vs, curTerm, curCommit, al_wrap((idx - 1n)));
  }
}

/** Raise a leader's commit-index under Figure 8 using dynamic voter set vs. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {readonly bigint[]} vs @param {bigint} startIdx @returns {AcrRaft__RaftNodeState} */
function acr_raft__advanceCommitVoters(st, vs, startIdx) {
  const curCommit = acr_raft__raftnodestateCommitIndex(st);
  if (((!(al_eq(acr_raft__raftnodestateRole(st), sym("leader")))) || (startIdx <= curCommit))) {
    return st;
  } else {
    const best = acr_raft__findFigure8CommitVoters(st, vs, acr_raft__raftnodestateTerm(st), curCommit, startIdx);
    if ((best > curCommit)) {
      return acr_raft__raftnodestateWithCommitIndex(st, best);
    } else {
      return st;
    }
  }
}

/** Initialize leader next-index and match-index maps for every voter in vs. */
// local
/** @param {readonly bigint[]} vs @param {bigint} nextVal @param {ReadonlyMap<bigint, bigint>} ni @param {ReadonlyMap<bigint, bigint>} mi @returns {[ReadonlyMap<bigint, bigint>, ReadonlyMap<bigint, bigint>]} */
function acr_raft__initLeaderMapsVoters(vs, nextVal, ni, mi) {
  if ((vs === null)) {
    return cons(ni, mi);
  } else {
    return acr_raft__initLeaderMapsVoters(tail(vs), nextVal, mapPut(ni, head(vs), nextVal), mapPut(mi, head(vs), 0n));
  }
}

/** Promote candidate to leader over dynamic voter set vs and append current-term no-op. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {readonly bigint[]} vs @returns {AcrRaft__RaftNodeState} */
function acr_raft__becomeLeaderVoters(st, vs) {
  const maps = acr_raft__initLeaderMapsVoters(vs, al_wrap((acr_raft__raftnodestateLastIndex(st) + 1n)), new Map(), new Map());
  const st1 = acr_raft__raftnodestateWithMatchIndex(
    acr_raft__raftnodestateWithNextIndex(acr_raft__raftnodestateWithRole(st, sym("leader")), head(maps)),
    tail(maps)
  );
  return acr_raft__raftClientAppend(st1, [sym("noop"), "", "", ""]);
}

/** AppendEntriesReply core using dynamic voter set vs. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {bigint} peer @param {bigint} replyTerm @param {boolean} success @param {bigint} matchIdx @param {readonly bigint[]} vs @returns {AcrRaft__RaftNodeState} */
function acr_raft__appendReplyVoters(st, peer, replyTerm, success, matchIdx, vs) {
  if ((replyTerm >= 1152921504606846974n)) {
    return st;
  } else if ((replyTerm > acr_raft__raftnodestateTerm(st))) {
    return acr_raft__stepDownIfHigher(st, replyTerm);
  } else if (((!(al_eq(acr_raft__raftnodestateRole(st), sym("leader")))) ||
    (replyTerm < acr_raft__raftnodestateTerm(st)))) {
    return st;
  } else if (al_truthy(success)) {
    const oldMatch = al_map_get_or(acr_raft__raftnodestateMatchIndex(st), peer, 0n);
    const newMatch = ((matchIdx > oldMatch) ? matchIdx : oldMatch);
    const capped = (
      (newMatch > acr_raft__raftnodestateLastIndex(st))
        ? acr_raft__raftnodestateLastIndex(st)
        : newMatch
    );
    const st1 = acr_raft__raftnodestateWithMatchIndex(
      acr_raft__raftnodestateWithNextIndex(
        st,
        mapPut(acr_raft__raftnodestateNextIndex(st), peer, al_wrap((capped + 1n)))
      ),
      mapPut(acr_raft__raftnodestateMatchIndex(st), peer, capped)
    );
    if (((capped > oldMatch) && (capped > acr_raft__raftnodestateCommitIndex(st1)))) {
      return acr_raft__advanceCommitVoters(st1, vs, capped);
    } else {
      return st1;
    }
  } else {
    const oldNext = al_map_get_or(acr_raft__raftnodestateNextIndex(st), peer, al_wrap((acr_raft__raftnodestateLastIndex(st) + 1n)));
    const floor = al_wrap((al_map_get_or(acr_raft__raftnodestateMatchIndex(st), peer, 0n) + 1n));
    const hinted = ((matchIdx < 0n) ? 1n : ((matchIdx >= 1152921504606846974n) ? 1152921504606846975n : al_wrap((matchIdx + 1n))));
    const dec = ((hinted < al_wrap((oldNext - 1n))) ? hinted : al_wrap((oldNext - 1n)));
    const next = ((dec > floor) ? dec : floor);
    return acr_raft__raftnodestateWithNextIndex(
      st,
      mapPut(acr_raft__raftnodestateNextIndex(st), peer, ((next > 1n) ? next : 1n))
    );
  }
}

/** InstallSnapshotReply core using dynamic voter set vs. */
// local
/** @param {AcrRaft__RaftNodeState} st @param {bigint} peer @param {bigint} replyTerm @param {boolean} success @param {bigint} snapIndex @param {readonly bigint[]} vs @returns {AcrRaft__RaftNodeState} */
function acr_raft__snapshotReplyVoters(st, peer, replyTerm, success, snapIndex, vs) {
  if ((replyTerm >= 1152921504606846974n)) {
    return st;
  } else if ((replyTerm > acr_raft__raftnodestateTerm(st))) {
    return acr_raft__stepDownIfHigher(st, replyTerm);
  } else if (((!(al_eq(acr_raft__raftnodestateRole(st), sym("leader")))) ||
    (replyTerm < acr_raft__raftnodestateTerm(st)) ||
    (!al_truthy(success)))) {
    return st;
  } else {
    const oldMatch = al_map_get_or(acr_raft__raftnodestateMatchIndex(st), peer, 0n);
    const lastIdx = acr_raft__raftnodestateLastIndex(st);
    const rawMatch = ((snapIndex > oldMatch) ? snapIndex : oldMatch);
    const capped = ((rawMatch < lastIdx) ? rawMatch : lastIdx);
    const st1 = acr_raft__raftnodestateWithMatchIndex(
      acr_raft__raftnodestateWithNextIndex(
        st,
        mapPut(acr_raft__raftnodestateNextIndex(st), peer, al_wrap((capped + 1n)))
      ),
      mapPut(acr_raft__raftnodestateMatchIndex(st), peer, capped)
    );
    if (((capped > oldMatch) && (capped > acr_raft__raftnodestateCommitIndex(st1)))) {
      return acr_raft__advanceCommitVoters(st1, vs, capped);
    } else {
      return st1;
    }
  }
}

/** Count votes granted by members of vs. */
// local
/** @param {readonly bigint[]} vs @param {ReadonlyMap<bigint, boolean>} votes @param {bigint} acc @returns {bigint} */
function acr_raft__countVotesVoters(vs, votes, acc) {
  if ((vs === null)) {
    return acc;
  } else {
    return acr_raft__countVotesVoters(tail(vs), votes, (al_truthy(al_map_get_or(votes, head(vs), null)) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Build the initial follower state for one replica. */
// local
/** @param {bigint} id @returns {AcrRaft__RaftNodeState} */
function acr_raft__initialState(id) {
  return acr_raft__makeRaftnodestate(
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
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} to @param {AcrRaft__RaftRpc} rpc @caps !actors @returns {boolean} */
function acr_raft__rtSend(rt, to, rpc) {
  send(
    acr_raft__raftnodertRouter(rt),
    AcrRaft__RouterRpc(acr_raft__raftnodestateId(acr_raft__raftnodertSt(rt)), to, rpc)
  );
  return true;
}

/** Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} peer @param {bigint} round @returns {AcrRaft__RaftRpc} */
function acr_raft__replicateRpc(rt, peer, round) {
  const st = acr_raft__raftnodertSt(rt);
  const last = acr_raft__raftnodestateLastIndex(st);
  const rawNi = al_map_get_or(acr_raft__raftnodestateNextIndex(st), peer, al_wrap((last + 1n)));
  const ni = ((rawNi > al_wrap((last + 1n))) ? al_wrap((last + 1n)) : rawNi);
  const snap = acr_raft__raftnodestateSnapshotIndex(st);
  if ((ni <= snap)) {
    return AcrRaft__RpcSnapReq(
      acr_raft__raftnodestateTerm(st),
      snap,
      acr_raft__raftnodestateSnapshotTerm(st),
      acr_raft__raftnodestateSnapshotKv(st),
      acr_raft__raftnodertSnapVoters(rt),
      round
    );
  } else {
    const prev = al_wrap((ni - 1n));
    const hi = ((al_wrap((last - prev)) > rw.maxBatch()) ? al_wrap((prev + rw.maxBatch())) : last);
    return AcrRaft__RpcAppendReq(
      acr_raft__raftnodestateTerm(st),
      prev,
      acr_raft__raftTermAt(st, prev),
      acr_raft__logRange(acr_raft__raftnodestateLog(st), ni, hi, null),
      acr_raft__raftnodestateCommitIndex(st),
      round
    );
  }
}

/**
 * Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
 * their own replies or the next heartbeat instead of getting an overlapping batch per write.
 */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {readonly bigint[]} peers @param {bigint} fastNi @param {AcrRaft__RaftRpc} fastRpc @param {boolean} tailOnly @caps !actors @returns {boolean} */
function acr_raft__broadcastAppendFast(rt, peers, fastNi, fastRpc, tailOnly) {
  if ((peers === null)) {
    return true;
  } else {
    const peer = head(peers);
    const st = acr_raft__raftnodertSt(rt);
    if ((peer === acr_raft__raftnodestateId(st))) {
      return acr_raft__broadcastAppendFast(rt, tail(peers), fastNi, fastRpc, tailOnly);
    } else {
      const last = acr_raft__raftnodestateLastIndex(st);
      const rawNi = al_map_get_or(acr_raft__raftnodestateNextIndex(st), peer, al_wrap((last + 1n)));
      const ni = ((rawNi > al_wrap((last + 1n))) ? al_wrap((last + 1n)) : rawNi);
      if ((ni === fastNi)) {
        acr_raft__rtSend(rt, peer, fastRpc);
      } else if (al_truthy(tailOnly)) {
        true;
      } else {
        acr_raft__rtSend(rt, peer, acr_raft__replicateRpc(rt, peer, acr_raft__raftnodertRound(rt)));
      }
      return acr_raft__broadcastAppendFast(rt, tail(peers), fastNi, fastRpc, tailOnly);
    }
  }
}

/** Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {boolean} tailOnly @caps !actors @returns {boolean} */
function acr_raft__broadcastAppend(rt, tailOnly) {
  const st = acr_raft__raftnodertSt(rt);
  const last = acr_raft__raftnodestateLastIndex(st);
  const snap = acr_raft__raftnodestateSnapshotIndex(st);
  const round = acr_raft__raftnodertRound(rt);
  const fastNi = ((last > snap) ? last : al_wrap((last + 1n)));
  const fastRpc = (
    (last > snap)
      ? (() => {
        const prev = al_wrap((last - 1n));
        return AcrRaft__RpcAppendReq(
          acr_raft__raftnodestateTerm(st),
          prev,
          acr_raft__raftTermAt(st, prev),
          (() => {
            const entry = (acr_raft__raftnodestateLog(st).get(last) ?? null);
            if ((entry === null)) {
              return null;
            } else {
              return [entry];
            }
          })(),
          acr_raft__raftnodestateCommitIndex(st),
          round
        );
      })()
      : AcrRaft__RpcAppendReq(
        acr_raft__raftnodestateTerm(st),
        last,
        acr_raft__raftnodestateLastTerm(st),
        null,
        acr_raft__raftnodestateCommitIndex(st),
        round
      )
  );
  return acr_raft__broadcastAppendFast(rt, acr_raft__raftnodertVoters(rt), fastNi, fastRpc, tailOnly);
}

/** Send RequestVote for the candidate's current term to every voter in peers (excluding self). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {readonly bigint[]} peers @caps !actors @returns {boolean} */
function acr_raft__broadcastVote(rt, peers) {
  if ((peers === null)) {
    return true;
  } else {
    const peer = head(peers);
    const st = acr_raft__raftnodertSt(rt);
    if ((peer === acr_raft__raftnodestateId(st))) {
      return acr_raft__broadcastVote(rt, tail(peers));
    } else {
      acr_raft__rtSend(rt, peer, AcrRaft__RpcVoteReq(
        acr_raft__raftnodestateTerm(st),
        acr_raft__raftnodestateLastIndex(st),
        acr_raft__raftnodestateLastTerm(st)
      ));
      return acr_raft__broadcastVote(rt, tail(peers));
    }
  }
}

/** Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__leaderRound(rt) {
  const rt1 = acr_raft__raftnodertWithRound(rt, al_wrap((acr_raft__raftnodertRound(rt) + 1n)));
  acr_raft__broadcastAppend(rt1, null);
  return rt1;
}

/** Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__maybeWin(rt) {
  const st = acr_raft__raftnodertSt(rt);
  const vs = acr_raft__raftnodertVoters(rt);
  if ((al_eq(acr_raft__raftnodestateRole(st), sym("candidate")) &&
    al_truthy(acr_raft__raftMajority(acr_raft__countVotesVoters(vs, acr_raft__raftnodertVotes(rt), 0n), al_len(vs))))) {
    const st1 = acr_raft__becomeLeaderVoters(st, vs);
    const noopEntries = (
      (acr_raft__raftnodestateLastIndex(st1) > acr_raft__raftnodestateLastIndex(st))
        ? [(acr_raft__raftnodestateLog(st1).get(acr_raft__raftnodestateLastIndex(st1)) ?? null)]
        : null
    );
    const rt1 = acr_raft__setSt(rt, acr_raft__raftnodertWithSt(st1), acr_raft__raftnodertWithLeaderHint(acr_raft__raftnodestateId(st)), acr_raft__raftnodertWithLeaderIdle(0n), acr_raft__raftnodertWithAcked(new Map()));
    const pr = acr_raft__persistAppend(rt1, noopEntries);
    if ((!al_truthy(tail(pr)))) {
      return acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(pr)));
    } else {
      const rt2 = head(pr);
      send(acr_raft__raftnodertRouter(rt2), AcrRaft__RouterVoters(acr_raft__raftnodertVoters(rt2)));
      return acr_raft__leaderRound(rt2);
    }
  } else {
    return rt;
  }
}

/** Election timeout: increment term, vote for self, persist hard state durably, and request votes. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__startElection(rt) {
  const st = acr_raft__raftnodertSt(rt);
  if ((acr_raft__raftnodestateTerm(st) >= 1152921504606846973n)) {
    return rt;
  } else {
    const id = acr_raft__raftnodestateId(st);
    const st1 = acr_raft__raftnodestateWithVotedFor(
      acr_raft__raftnodestateWithRole(
        acr_raft__raftnodestateWithTerm(st, al_wrap((acr_raft__raftnodestateTerm(st) + 1n))),
        sym("candidate")
      ),
      id
    );
    const pr = acr_raft__persistMeta(acr_raft__raftnodertWithLeaderHint(
      acr_raft__raftnodertWithVotes(acr_raft__raftnodertWithSt(rt, st1), mapPut(new Map(), id, true)),
      -1n
    ));
    if ((!al_truthy(tail(pr)))) {
      return acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(pr)));
    } else {
      const rt1 = head(pr);
      acr_raft__broadcastVote(rt1, acr_raft__raftnodertVoters(rt1));
      return acr_raft__maybeWin(rt1);
    }
  }
}

/** Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} peer @param {bigint} round @returns {AcrRaft__RaftNodeRt} */
function acr_raft__noteAck(rt, peer, round) {
  const acked = acr_raft__raftnodertAcked(rt);
  const rt1 = (
    (round > al_map_get_or(acked, peer, 0n))
      ? acr_raft__raftnodertWithAcked(rt, mapPut(acked, peer, round))
      : rt
  );
  if ((acr_raft__raftnodertLeaderIdle(rt1) === 0n)) {
    return rt1;
  } else {
    const vs = acr_raft__raftnodertVoters(rt1);
    const cnt = acr_raft__countAckedVoters(vs, acr_raft__raftnodestateId(acr_raft__raftnodertSt(rt1)), acr_raft__raftnodertAcked(rt1), round, 0n);
    if (al_truthy(acr_raft__raftMajority(cnt, al_len(vs)))) {
      return acr_raft__raftnodertWithLeaderIdle(rt1, 0n);
    } else {
      return rt1;
    }
  }
}

/** Send a compact AppendEntries reply through the ordinary router, with a full-width fallback. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} to @param {boolean} ok @param {bigint} idx @param {bigint} round @caps !actors @returns {boolean} */
function acr_raft__sendAppendReply(rt, to, ok, idx, round) {
  const st = acr_raft__raftnodertSt(rt);
  const term = acr_raft__raftnodestateTerm(st);
  const packed = rw.packAppend(acr_raft__raftnodestateId(st), to, term, ok, idx, round);
  if ((packed === null)) {
    return acr_raft__rtSend(rt, to, AcrRaft__RpcAppendResp(term, ok, idx, round));
  } else {
    send(acr_raft__raftnodertRouter(rt), packed);
    return true;
  }
}

/**
 * Maintain the active configuration incrementally for a tail extension. Overwritten log
 * suffixes can roll back membership and are recomputed from the snapshot instead.
 */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {AcrRaft__RaftNodeState} old @param {AcrRaft__RaftNodeState} st @param {bigint} prevIndex @param {readonly AcrRaft__RaftLogEntry[]} entries @returns {[readonly bigint[], bigint]} */
function acr_raft__configAfterAppend(rt, old, st, prevIndex, entries) {
  const oldLast = acr_raft__raftnodestateLastIndex(old);
  const log = acr_raft__raftnodestateLog(st);
  const vs = acr_raft__raftnodertVoters(rt);
  const ci = acr_raft__raftnodertConfigIndex(rt);
  if (al_eq(log, acr_raft__raftnodestateLog(old))) {
    return cons(vs, ci);
  } else if ((prevIndex === oldLast)) {
    return acr_raft__replayConfig(entries, vs, ci);
  } else {
    return acr_raft__recomputeConfig(acr_raft__raftnodertSnapVoters(rt), st);
  }
}

/** Locate the first overwritten retained index in an accepted batch; 0 means no truncation. */
// local
/** @param {AcrRaft__RaftNodeState} old @param {readonly AcrRaft__RaftLogEntry[]} entries @returns {bigint} */
function acr_raft__firstConflict(old, entries) {
  if ((entries === null)) {
    return 0n;
  } else {
    const e = head(entries);
    const i = acr_raft__raftlogentryIndex(e);
    if ((i > acr_raft__raftnodestateLastIndex(old))) {
      return 0n;
    } else if (((i > acr_raft__raftnodestateSnapshotIndex(old)) &&
      (!(acr_raft__raftTermAt(old, i) === acr_raft__raftlogentryTerm(e))))) {
      return i;
    } else {
      return acr_raft__firstConflict(old, tail(entries));
    }
  }
}

/** Persist hard state and accepted log changes; report success only after every WAL write succeeds. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {AcrRaft__RaftNodeState} old @param {AcrRaft__RaftNodeState} st1 @param {bigint} prevIndex @param {readonly AcrRaft__RaftLogEntry[]} entries @param {boolean} ok @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__persistAfterAppend(rt, old, st1, prevIndex, entries, ok) {
  const cfg = acr_raft__configAfterAppend(rt, old, st1, prevIndex, entries);
  const vs1 = head(cfg);
  const store = acr_raft__raftnodertStore(rt);
  const metaChg = (
    al_bool((!(store === null))) &&
    (
      al_bool((!(acr_raft__raftnodestateTerm(old) === acr_raft__raftnodestateTerm(st1)))) ||
      (
        al_bool((!(al_equal(acr_raft__raftnodestateVotedFor(old), acr_raft__raftnodestateVotedFor(st1))))) ||
        al_bool((!(al_equal(acr_raft__raftnodertVoters(rt), vs1))))
      )
    )
  );
  const rt0 = (al_eq(old, st1) ? rt : acr_raft__raftnodertWithSt(rt, st1));
  const rt1 = (
    (al_eq(vs1, acr_raft__raftnodertVoters(rt)) &&
      (tail(cfg) === acr_raft__raftnodertConfigIndex(rt)))
      ? rt0
      : acr_raft__setSt(rt0, acr_raft__raftnodertWithVoters(vs1), acr_raft__raftnodertWithConfigIndex(tail(cfg)), acr_raft__raftnodertWithN(al_len(vs1)))
  );
  const mpr = (al_truthy(metaChg) ? acr_raft__persistMeta(rt1) : cons(rt1, true));
  if ((!al_truthy(tail(mpr)))) {
    return cons(acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(mpr))), null);
  } else if (((store === null) || (!al_truthy(ok)) || (entries === null))) {
    return mpr;
  } else {
    const rt2 = head(mpr);
    const failRt = (
      al_truthy(metaChg)
        ? acr_raft__raftnodertWithSt(
          rt,
          acr_raft__becomeFollower(acr_raft__stepDownIfHigher(old, acr_raft__raftnodestateTerm(st1)))
        )
        : rt
    );
    const oldLast = acr_raft__raftnodestateLastIndex(old);
    const newLast = acr_raft__raftnodestateLastIndex(st1);
    const conflict = ((prevIndex < oldLast) ? acr_raft__firstConflict(old, entries) : 0n);
    const tpr = ((conflict > 0n) ? acr_raft__persistTruncate(rt2, al_wrap((conflict - 1n))) : cons(rt2, true));
    if ((!al_truthy(tail(tpr)))) {
      return cons(acr_raft__raftnodertWithStoreSeq(failRt, acr_raft__raftnodertStoreSeq(head(tpr))), null);
    } else {
      const rt3 = head(tpr);
      const appendFrom = ((conflict > 0n) ? conflict : al_wrap((oldLast + 1n)));
      const toWrite = (
        (appendFrom <= newLast)
          ? acr_raft__logRange(acr_raft__raftnodestateLog(st1), appendFrom, newLast, null)
          : null
      );
      const apr = acr_raft__persistAppend(rt3, toWrite);
      if ((!al_truthy(tail(apr)))) {
        return cons(acr_raft__raftnodertWithStoreSeq(failRt, acr_raft__raftnodertStoreSeq(head(apr))), null);
      } else {
        return apr;
      }
    }
  }
}

/** Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {AcrRaft__RaftNodeState} st @param {AcrRaft__RaftNodeState} st1 @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__persistStepdown(rt, st, st1) {
  if ((acr_raft__raftnodestateTerm(st) === acr_raft__raftnodestateTerm(st1))) {
    if (al_eq(st, st1)) {
      return rt;
    } else {
      return acr_raft__raftnodertWithSt(rt, st1);
    }
  } else {
    const pr = acr_raft__persistMeta(acr_raft__raftnodertWithSt(rt, st1));
    if (al_truthy(tail(pr))) {
      return head(pr);
    } else {
      return acr_raft__raftnodertWithStoreSeq(
        acr_raft__raftnodertWithSt(rt, acr_raft__becomeFollower(st)),
        acr_raft__raftnodertStoreSeq(head(pr))
      );
    }
  }
}

/** Reset election clocks on leader contact, avoiding allocations when nothing changed. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} from @returns {AcrRaft__RaftNodeRt} */
function acr_raft__resetLeaderContact(rt, from) {
  if (((from === acr_raft__raftnodertLeaderHint(rt)) &&
    (acr_raft__raftnodertIdle(rt) === 0n) &&
    (acr_raft__raftnodertLeaderIdle(rt) === 0n))) {
    return rt;
  } else {
    return acr_raft__setSt(rt, acr_raft__raftnodertWithLeaderHint(from), acr_raft__raftnodertWithIdle(0n), acr_raft__raftnodertWithLeaderIdle(0n));
  }
}

/**
 * Only replies that make progress or back the cursor up may trigger another send.
 * A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
 */
// local
/** @param {AcrRaft__RaftNodeState} old @param {AcrRaft__RaftNodeState} st @param {bigint} peer @param {boolean} ok @returns {boolean} */
function acr_raft__appendRetryP(old, st, peer, ok) {
  const last = acr_raft__raftnodestateLastIndex(st);
  if (al_truthy(ok)) {
    const mi = al_map_get_or(acr_raft__raftnodestateMatchIndex(st), peer, 0n);
    return (
      al_bool((mi < last)) &&
      al_bool((mi > al_map_get_or(acr_raft__raftnodestateMatchIndex(old), peer, 0n)))
    );
  } else {
    const defaultNext = al_wrap((last + 1n));
    return al_bool((al_map_get_or(acr_raft__raftnodestateNextIndex(st), peer, defaultNext) < al_map_get_or(acr_raft__raftnodestateNextIndex(old), peer, defaultNext)));
  }
}

/** Share the exact same replication, retry and leader-contact logic across both reply formats. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} from @param {bigint} term @param {boolean} ok @param {bigint} idx @param {bigint} round @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__onAppendReply(rt, from, term, ok, idx, round) {
  const st = acr_raft__raftnodertSt(rt);
  const st1 = acr_raft__appendReplyVoters(st, from, term, ok, idx, acr_raft__raftnodertVoters(rt));
  const rt1 = acr_raft__persistStepdown(rt, st, st1);
  const st2 = acr_raft__raftnodertSt(rt1);
  if (((term === acr_raft__raftnodestateTerm(st)) &&
    al_eq(acr_raft__raftnodestateRole(st2), sym("leader")))) {
    const rt2 = acr_raft__noteAck(rt1, from, round);
    if ((((!al_truthy(ok)) || (idx < acr_raft__raftnodestateLastIndex(st2))) &&
      al_truthy(acr_raft__appendRetryP(st, st2, from, ok)))) {
      acr_raft__rtSend(rt2, from, acr_raft__replicateRpc(rt2, from, acr_raft__raftnodertRound(rt2)));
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
/** @param {AcrRaft__RaftNodeRt} rt @param {bigint} from @param {AcrRaft__RaftRpc} rpc @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__nodeHandleRpc(rt, from, rpc) {
  const st = acr_raft__raftnodertSt(rt);
  const cur = acr_raft__raftnodestateTerm(st);
  const vs = acr_raft__raftnodertVoters(rt);
  const __xar_m = rpc;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RpcVoteReq")) {
    const term = __xar_m.term;
    const lastIndex = __xar_m.lastIndex;
    const lastTerm = __xar_m.lastTerm;
    if ((acr_raft__raftnodertLeaderIdle(rt) < rw.minElectionTicksFor(al_bool((!(acr_raft__raftnodertStore(rt) === null)))))) {
      return rt;
    } else {
      const r = acr_raft__raftRequestVote(st, from, term, lastTerm, lastIndex);
      const st1 = head(r);
      const needM = (
        al_bool((!(acr_raft__raftnodestateTerm(st) === acr_raft__raftnodestateTerm(st1)))) ||
        al_bool((!(al_equal(acr_raft__raftnodestateVotedFor(st), acr_raft__raftnodestateVotedFor(st1)))))
      );
      const pr = (
        al_truthy(needM)
          ? acr_raft__persistMeta(acr_raft__raftnodertWithSt(rt, st1))
          : cons(acr_raft__raftnodertWithSt(rt, st1), true)
      );
      if ((!al_truthy(tail(pr)))) {
        return acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(pr)));
      } else {
        const rt1 = head(pr);
        acr_raft__rtSend(rt1, from, AcrRaft__RpcVoteResp(acr_raft__raftnodestateTerm(st1), tail(r)));
        if (al_truthy(tail(r))) {
          return acr_raft__raftnodertWithIdle(rt1, 0n);
        } else {
          return rt1;
        }
      }
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RpcVoteResp")) {
    const term = __xar_m.term;
    const granted = __xar_m.granted;
    const r = acr_raft__raftHandleVoteReply(st, term, granted);
    const rt1 = acr_raft__persistStepdown(rt, st, head(r));
    if ((al_truthy(tail(r)) &&
      al_eq(acr_raft__raftnodestateRole(acr_raft__raftnodertSt(rt1)), sym("candidate")))) {
      return acr_raft__maybeWin(acr_raft__raftnodertWithVotes(rt1, mapPut(acr_raft__raftnodertVotes(rt1), from, true)));
    } else {
      return rt1;
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RpcAppendReq")) {
    const term = __xar_m.term;
    const prevIndex = __xar_m.prevIndex;
    const prevTerm = __xar_m.prevTerm;
    const entries = __xar_m.entries;
    const leaderCommit = __xar_m.leaderCommit;
    const round = __xar_m.round;
    const r = acr_raft__raftAppendEntries(st, term, prevIndex, prevTerm, entries, leaderCommit);
    const st1 = head(r);
    const ok = tail(r);
    const matchIdx = (al_truthy(ok) ? al_wrap((prevIndex + al_len(entries))) : acr_raft__raftnodestateLastIndex(st1));
    const pr = acr_raft__persistAfterAppend(rt, st, st1, prevIndex, entries, ok);
    if ((!al_truthy(tail(pr)))) {
      return head(pr);
    } else {
      const rt1 = head(pr);
      acr_raft__sendAppendReply(rt1, from, ok, matchIdx, round);
      if ((term >= cur)) {
        return acr_raft__resetLeaderContact(rt1, from);
      } else {
        return rt1;
      }
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RpcAppendResp")) {
    const term = __xar_m.term;
    const success = __xar_m.success;
    const matchIdx = __xar_m.matchIdx;
    const round = __xar_m.round;
    return acr_raft__onAppendReply(rt, from, term, success, matchIdx, round);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RpcSnapReq")) {
    const term = __xar_m.term;
    const lastIndex = __xar_m.lastIndex;
    const lastTerm = __xar_m.lastTerm;
    const kv = __xar_m.kv;
    const snapVs = __xar_m.voters;
    const round = __xar_m.round;
    const r = acr_raft__raftInstallSnapshot(st, term, lastIndex, lastTerm, kv);
    const st1 = head(r);
    const installed = (
      al_truthy(tail(r))
        ? al_bool((acr_raft__raftnodestateSnapshotIndex(st1) > acr_raft__raftnodestateSnapshotIndex(st)))
        : null
    );
    const svs1 = (al_truthy(installed) ? snapVs : acr_raft__raftnodertSnapVoters(rt));
    const cfg = acr_raft__recomputeConfig(svs1, st1);
    const rt0 = acr_raft__setSt(rt, acr_raft__raftnodertWithSt(st1), acr_raft__raftnodertWithSnapVoters(svs1), acr_raft__raftnodertWithVoters(head(cfg)), acr_raft__raftnodertWithConfigIndex(tail(cfg)), acr_raft__raftnodertWithN(al_len(head(cfg))));
    const pr = (al_truthy(installed) ? acr_raft__persistSnap(rt0) : ((!(acr_raft__raftnodestateTerm(st) === acr_raft__raftnodestateTerm(st1))) ? acr_raft__persistMeta(rt0) : cons(rt0, true)));
    if ((!al_truthy(tail(pr)))) {
      return acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(pr)));
    } else {
      const rt1 = head(pr);
      acr_raft__rtSend(rt1, from, AcrRaft__RpcSnapResp(acr_raft__raftnodestateTerm(st1), tail(r), lastIndex, round));
      if ((term >= cur)) {
        return acr_raft__resetLeaderContact(rt1, from);
      } else {
        return rt1;
      }
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RpcSnapResp")) {
    const term = __xar_m.term;
    const success = __xar_m.success;
    const lastIndex = __xar_m.lastIndex;
    const round = __xar_m.round;
    const st1 = acr_raft__snapshotReplyVoters(st, from, term, success, lastIndex, vs);
    const rt1 = acr_raft__persistStepdown(rt, st, st1);
    const st2 = acr_raft__raftnodertSt(rt1);
    const current = (al_bool((term === cur)) && al_eq(acr_raft__raftnodestateRole(st2), sym("leader")));
    if ((!al_truthy(current))) {
      return rt1;
    } else {
      const rt2 = acr_raft__noteAck(rt1, from, round);
      if ((al_map_get_or(acr_raft__raftnodestateMatchIndex(st2), from, 0n) < acr_raft__raftnodestateLastIndex(st2))) {
        acr_raft__rtSend(rt2, from, acr_raft__replicateRpc(rt2, from, acr_raft__raftnodertRound(rt2)));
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
/** @param {AcrRaft__RaftNodeRt} rt @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {AcrRaft__RaftCommand} cmd @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__handleConfigWrite(rt, replyTo, ref, cmd) {
  const st = acr_raft__raftnodertSt(rt);
  const tag = al_at(cmd, 0n);
  const nid = rs.parseNodeId(al_at(cmd, 1n));
  const vs = acr_raft__raftnodertVoters(rt);
  if (((acr_raft__raftnodertConfigIndex(rt) > acr_raft__raftnodestateCommitIndex(st)) ||
    (acr_raft__raftnodestateLastIndex(st) >= 1152921504606846973n) ||
    (nid < 0n) ||
    (al_eq(tag, sym("cfg-add")) && al_truthy(rs.votersHas(vs, nid))) ||
    (al_eq(tag, sym("cfg-rem")) && ((!(al_truthy(rs.votersHas(vs, nid)))) || (al_len(vs) <= 1n))))) {
    send(replyTo, AcrRaft__RaftReply(ref, AcrRaft__ResBool(null)));
    return rt;
  } else {
    const st0 = acr_raft__raftClientAppend(st, cmd);
    const idx = acr_raft__raftnodestateLastIndex(st0);
    const st1 = (
      al_eq(tag, sym("cfg-add"))
        ? acr_raft__raftnodestateWithMatchIndex(
          acr_raft__raftnodestateWithNextIndex(
            st0,
            mapPut(acr_raft__raftnodestateNextIndex(st0), nid, al_wrap((idx + 1n)))
          ),
          mapPut(acr_raft__raftnodestateMatchIndex(st0), nid, 0n)
        )
        : st0
    );
    const vs1 = acr_raft__applyCfgCmd(vs, cmd);
    const entry = (acr_raft__raftnodestateLog(st1).get(idx) ?? null);
    const pw = acr_raft__makeRaftpendwrite(acr_raft__raftnodestateTerm(st1), replyTo, ref);
    const rt1 = acr_raft__setSt(rt, acr_raft__raftnodertWithSt(st1), acr_raft__raftnodertWithVoters(vs1), acr_raft__raftnodertWithConfigIndex(idx), acr_raft__raftnodertWithN(al_len(vs1)), acr_raft__raftnodertWithPendW(mapPut(acr_raft__raftnodertPendW(rt), idx, pw)));
    const _hb = ((!(acr_raft__raftnodertStore(rt) === null)) ? acr_raft__broadcastAppend(rt, null) : true);
    const mpr = acr_raft__persistMeta(rt1);
    const apr = (al_truthy(tail(mpr)) ? acr_raft__persistAppend(head(mpr), [entry]) : mpr);
    if ((!al_truthy(tail(apr)))) {
      send(replyTo, AcrRaft__RaftReply(ref, AcrRaft__ResBool(null)));
      return acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(apr)));
    } else {
      const rt2 = head(apr);
      send(acr_raft__raftnodertRouter(rt2), AcrRaft__RouterVoters(vs1));
      acr_raft__broadcastAppend(rt2, null);
      return rt2;
    }
  }
}

/** Accept a client write, membership change, or ReadIndex read on the leader, or redirect. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {AcrRaft__RaftClientReq} req @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__nodeHandleClient(rt, replyTo, ref, req) {
  const st = acr_raft__raftnodertSt(rt);
  if ((!(al_eq(acr_raft__raftnodestateRole(st), sym("leader"))))) {
    send(replyTo, AcrRaft__RaftReply(ref, AcrRaft__ResNotLeader(acr_raft__raftnodertLeaderHint(rt))));
    return rt;
  } else {
    const __xar_m = req;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__ClientWrite")) {
      const cmd = __xar_m.cmd;
      if ((!al_truthy(acr_raft__raftReadReady(st)))) {
        send(replyTo, AcrRaft__RaftReply(ref, AcrRaft__ResNotReady()));
        return rt;
      } else if ((acr_raft__raftnodestateLastIndex(st) >= 1152921504606846973n)) {
        send(replyTo, AcrRaft__RaftReply(ref, AcrRaft__ResBool(null)));
        return rt;
      } else if (al_truthy(acr_raft__configCmdP(cmd))) {
        return acr_raft__handleConfigWrite(rt, replyTo, ref, cmd);
      } else {
        const st1 = acr_raft__raftClientAppend(st, cmd);
        const idx = acr_raft__raftnodestateLastIndex(st1);
        const entry = (acr_raft__raftnodestateLog(st1).get(idx) ?? null);
        const pw = acr_raft__makeRaftpendwrite(acr_raft__raftnodestateTerm(st1), replyTo, ref);
        const pr = acr_raft__persistAppend(acr_raft__raftnodertWithPendW(
          acr_raft__raftnodertWithSt(rt, st1),
          mapPut(acr_raft__raftnodertPendW(rt), idx, pw)
        ), [entry]);
        if ((!al_truthy(tail(pr)))) {
          send(replyTo, AcrRaft__RaftReply(ref, AcrRaft__ResBool(null)));
          return acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(pr)));
        } else {
          const rt1 = head(pr);
          acr_raft__broadcastAppend(rt1, true);
          return rt1;
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__ClientRead")) {
      const key = __xar_m.key;
      const round = al_wrap((acr_raft__raftnodertRound(rt) + 1n));
      const pr = acr_raft__makeRaftpendread(round, replyTo, ref, key);
      return acr_raft__leaderRound(acr_raft__raftnodertWithPendR(rt, cons(pr, acr_raft__raftnodertPendR(rt))));
    }
    return null;
  }
}

/**
 * Reply to pending writes whose indices were just applied, confirming only entries whose
 * committed term matches the term in which the client's command was appended.
 */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {readonly [bigint, boolean][]} results @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__answerWrites(rt, results) {
  if ((results === null)) {
    return rt;
  } else {
    const idx = head(head(results));
    const ok = tail(head(results));
    const pend = acr_raft__raftnodertPendW(rt);
    const pw = (pend.get(idx) ?? null);
    if ((pw === null)) {
      return acr_raft__answerWrites(rt, tail(results));
    } else {
      send(
        acr_raft__raftpendwriteReplyTo(pw),
        (
          (al_truthy(ok) &&
            (acr_raft__raftTermAt(acr_raft__raftnodertSt(rt), idx) === acr_raft__raftpendwriteTerm(pw)))
            ? cons(sym("raft-write-ok"), acr_raft__raftpendwriteRef(pw))
            : AcrRaft__RaftReply(acr_raft__raftpendwriteRef(pw), AcrRaft__ResBool(null))
        )
      );
      return acr_raft__answerWrites(acr_raft__raftnodertWithPendW(rt, mapDel(pend, idx)), tail(results));
    }
  }
}

/** Report every pending write in keys as not acknowledged (leadership lost or replica crashed). */
// local
/** @param {readonly bigint[]} keys @param {ReadonlyMap<bigint, AcrRaft__RaftPendWrite>} pend @caps !actors @returns {boolean} */
function acr_raft__failWrites(keys, pend) {
  if ((keys === null)) {
    return true;
  } else {
    const pw = (pend.get(head(keys)) ?? null);
    send(
      acr_raft__raftpendwriteReplyTo(pw),
      AcrRaft__RaftReply(acr_raft__raftpendwriteRef(pw), AcrRaft__ResBool(null))
    );
    return acr_raft__failWrites(tail(keys), pend);
  }
}

/** Report every pending read as unavailable after leadership loss. */
// local
/** @param {readonly AcrRaft__RaftPendRead[]} reads @caps !actors @returns {boolean} */
function acr_raft__failReads(reads) {
  if ((reads === null)) {
    return true;
  } else {
    const pr = head(reads);
    send(
      acr_raft__raftpendreadReplyTo(pr),
      AcrRaft__RaftReply(acr_raft__raftpendreadRef(pr), AcrRaft__ResVal(null))
    );
    return acr_raft__failReads(tail(reads));
  }
}

/** Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round. */
// local
/** @param {readonly bigint[]} vs @param {bigint} selfId @param {ReadonlyMap<bigint, bigint>} acked @param {bigint} round @param {bigint} acc @returns {bigint} */
function acr_raft__countAckedVoters(vs, selfId, acked, round, acc) {
  if ((vs === null)) {
    return acc;
  } else {
    const id = head(vs);
    return acr_raft__countAckedVoters(tail(vs), selfId, acked, round, (((id === selfId) || (al_map_get_or(acked, id, 0n) >= round)) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @param {readonly AcrRaft__RaftPendRead[]} reads @param {readonly AcrRaft__RaftPendRead[]} keep @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__answerReads(rt, reads, keep) {
  if ((reads === null)) {
    return acr_raft__raftnodertWithPendR(rt, keep);
  } else {
    const pr = head(reads);
    const st = acr_raft__raftnodertSt(rt);
    const vs = acr_raft__raftnodertVoters(rt);
    const ready = (
      al_truthy(acr_raft__raftReadReady(st))
        ? acr_raft__raftMajority(acr_raft__countAckedVoters(vs, acr_raft__raftnodestateId(st), acr_raft__raftnodertAcked(rt), acr_raft__raftpendreadRound(pr), 0n), al_len(vs))
        : null
    );
    if (al_truthy(ready)) {
      const kv = acr_raft__raftnodestateKv(st);
      const key = acr_raft__raftpendreadKey(pr);
      send(
        acr_raft__raftpendreadReplyTo(pr),
        AcrRaft__RaftReply(
          acr_raft__raftpendreadRef(pr),
          AcrRaft__ResVal((kv.has(key) ? (kv.get(key) ?? null) : null))
        )
      );
      return acr_raft__answerReads(rt, tail(reads), keep);
    } else {
      return acr_raft__answerReads(rt, tail(reads), cons(pr, keep));
    }
  }
}

/** Announce a term or role change to the router's discovery table. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {boolean} */
function acr_raft__announce(rt) {
  const st = acr_raft__raftnodertSt(rt);
  send(
    acr_raft__raftnodertRouter(rt),
    AcrRaft__RouterRole(
      acr_raft__raftnodestateId(st),
      acr_raft__raftnodestateTerm(st),
      acr_raft__raftnodestateRole(st)
    )
  );
  return true;
}

/** Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok). */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__nodeCompactNow(rt) {
  const st0 = acr_raft__raftnodertSt(rt);
  const oldSnap = acr_raft__raftnodestateSnapshotIndex(st0);
  const st1 = acr_raft__raftCompactLog(st0);
  const newSnap = acr_raft__raftnodestateSnapshotIndex(st1);
  if ((newSnap <= oldSnap)) {
    return cons(rt, al_bool((oldSnap > 0n)));
  } else {
    const prefix = acr_raft__logRange(acr_raft__raftnodestateLog(st0), al_wrap((oldSnap + 1n)), newSnap, null);
    const svs1 = head(acr_raft__replayConfig(prefix, acr_raft__raftnodertSnapVoters(rt), 0n));
    const rt1 = acr_raft__raftnodertWithSnapVoters(acr_raft__raftnodertWithSt(rt, st1), svs1);
    const rt2 = (
      (acr_raft__raftnodertConfigIndex(rt1) <= newSnap)
        ? acr_raft__raftnodertWithConfigIndex(rt1, 0n)
        : rt1
    );
    const pr = acr_raft__persistSnap(rt2);
    if (al_truthy(tail(pr))) {
      return pr;
    } else {
      return cons(acr_raft__raftnodertWithStoreSeq(rt, acr_raft__raftnodertStoreSeq(head(pr))), null);
    }
  }
}

/**
 * After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
 * answer/fail pending calls, auto-compact, and announce term/role changes.
 */
// local
/** @param {AcrRaft__RaftNodeState} old @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__nodeProgress(old, rt) {
  const st0 = acr_raft__raftnodertSt(rt);
  const vs = acr_raft__raftnodertVoters(rt);
  const st = (
    ((al_len(vs) === 1n) && al_truthy(rs.votersHas(vs, acr_raft__raftnodestateId(st0))))
      ? acr_raft__advanceCommitVoters(st0, vs, acr_raft__raftnodestateLastIndex(st0))
      : st0
  );
  const rt1 = ((acr_raft__raftnodestateCommitIndex(st) > acr_raft__raftnodestateLastApplied(st)) ? (() => {
    const ap = acr_raft__applyCollect(st, al_bool((al_len(acr_raft__raftnodertPendW(rt)) > 0n)), null);
    return acr_raft__answerWrites(acr_raft__raftnodertWithSt(rt, head(ap)), tail(ap));
  })() : (al_eq(st, st0) ? rt : acr_raft__raftnodertWithSt(rt, st)));
  const st1 = acr_raft__raftnodertSt(rt1);
  const selfRemoved = (
    al_eq(acr_raft__raftnodestateRole(st1), sym("leader")) &&
    (
      al_bool((!(al_truthy(rs.votersHas(acr_raft__raftnodertVoters(rt1), acr_raft__raftnodestateId(st1)))))) &&
      al_bool((acr_raft__raftnodestateCommitIndex(st1) >= acr_raft__raftnodertConfigIndex(rt1)))
    )
  );
  const rt1b = (
    al_truthy(selfRemoved)
      ? acr_raft__raftnodertWithSt(rt1, acr_raft__raftnodestateWithRole(st1, sym("follower")))
      : rt1
  );
  const leader = al_eq(acr_raft__raftnodestateRole(acr_raft__raftnodertSt(rt1b)), sym("leader"));
  const rt2 = (al_truthy(leader) ? (
    (acr_raft__raftnodertPendR(rt1b) === null)
      ? rt1b
      : acr_raft__answerReads(rt1b, acr_raft__raftnodertPendR(rt1b), null)
  ) : (((al_len(acr_raft__raftnodertPendW(rt1b)) === 0n) && (acr_raft__raftnodertPendR(rt1b) === null)) ? rt1b : (() => {
    acr_raft__failWrites(mapKeys(acr_raft__raftnodertPendW(rt1b)), acr_raft__raftnodertPendW(rt1b));
    acr_raft__failReads(acr_raft__raftnodertPendR(rt1b));
    return acr_raft__raftnodertWithPendR(acr_raft__raftnodertWithPendW(rt1b, new Map()), null);
  })()));
  const st2 = acr_raft__raftnodertSt(rt2);
  const rt3 = (
    (al_wrap((acr_raft__raftnodestateLastApplied(st2) - acr_raft__raftnodestateSnapshotIndex(st2))) >= rw.compactThreshold())
      ? head(acr_raft__nodeCompactNow(rt2))
      : rt2
  );
  if (((!(acr_raft__raftnodestateTerm(old) === acr_raft__raftnodestateTerm(st2))) ||
    (!(al_eq(acr_raft__raftnodestateRole(old), acr_raft__raftnodestateRole(st2)))))) {
    acr_raft__announce(rt3);
  } else {
    true;
  }
  return rt3;
}

/** Crash: drop volatile state, close WAL fd if persistent, and announce follower/down. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__nodeCrash(rt) {
  const st = acr_raft__raftnodertSt(rt);
  const st1 = acr_raft__raftnodestateWithAlive(acr_raft__raftnodestateWithRole(st, sym("follower")), null);
  const rt1 = acr_raft__persistClose(acr_raft__raftnodertWithDown(
    acr_raft__raftnodertWithPendR(
      acr_raft__raftnodertWithPendW(
        acr_raft__raftnodertWithVotes(acr_raft__raftnodertWithSt(rt, st1), new Map()),
        new Map()
      ),
      null
    ),
    true
  ));
  acr_raft__announce(rt1);
  return rt1;
}

/**
 * Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
 * Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
 */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {[AcrRaft__RaftNodeRt, boolean]} */
function acr_raft__nodeRestart(rt) {
  if ((!(acr_raft__raftnodertStore(rt) === null))) {
    const rr = acr_raft__persistRecover(rt);
    if ((!al_truthy(tail(rr)))) {
      return cons(head(rr), null);
    } else {
      const rt1 = acr_raft__setSt(head(rr), acr_raft__raftnodertWithDown(null), acr_raft__raftnodertWithAcked(new Map()), acr_raft__raftnodertWithLeaderHint(-1n), acr_raft__raftnodertWithIdle(0n), acr_raft__raftnodertWithLeaderIdle(rw.minElectionTicksFor(true)));
      acr_raft__announce(rt1);
      return cons(rt1, true);
    }
  } else {
    const st = acr_raft__raftnodertSt(rt);
    const snap = acr_raft__raftnodestateSnapshotIndex(st);
    const st1 = acr_raft__makeRaftnodestate(
      acr_raft__raftnodestateId(st),
      acr_raft__raftnodestateTerm(st),
      sym("follower"),
      acr_raft__raftnodestateVotedFor(st),
      acr_raft__raftnodestateLog(st),
      acr_raft__raftnodestateLastIndex(st),
      acr_raft__raftnodestateLastTerm(st),
      snap,
      snap,
      snap,
      acr_raft__raftnodestateSnapshotTerm(st),
      acr_raft__raftnodestateSnapshotKv(st),
      acr_raft__raftnodestateSnapshotKv(st),
      new Map(),
      new Map(),
      true
    );
    const rt1 = acr_raft__setSt(rt, acr_raft__raftnodertWithSt(st1), acr_raft__raftnodertWithDown(null), acr_raft__raftnodertWithAcked(new Map()), acr_raft__raftnodertWithLeaderHint(-1n), acr_raft__raftnodertWithIdle(0n), acr_raft__raftnodertWithLeaderIdle(rw.minElectionTicks()));
    acr_raft__announce(rt1);
    return cons(rt1, true);
  }
}

/** Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {AcrRaft__RaftNodeRt} */
function acr_raft__nodeTick(rt) {
  const st = acr_raft__raftnodertSt(rt);
  const vs = acr_raft__raftnodertVoters(rt);
  const idle = al_wrap((acr_raft__raftnodertIdle(rt) + 1n));
  const lidle0 = acr_raft__raftnodertLeaderIdle(rt);
  const lidle = ((lidle0 < 100n) ? al_wrap((lidle0 + 1n)) : 100n);
  switch (acr_raft__raftnodestateRole(st)) {
    case sym("leader"):
    {
      const rt0 = acr_raft__raftnodertWithLeaderIdle(
        rt,
        (
          ((al_len(vs) === 1n) && al_truthy(rs.votersHas(vs, acr_raft__raftnodestateId(st))))
            ? 0n
            : lidle
        )
      );
      return acr_raft__leaderRound(rt0);
    }
    case sym("follower"):
    case sym("candidate"):
    {
      const rt0 = acr_raft__raftnodertWithLeaderIdle(rt, lidle);
      if ((!(al_truthy(rs.votersHas(vs, acr_raft__raftnodestateId(st)))))) {
        return rt0;
      } else if ((idle >= acr_raft__electionTicks(st, al_len(vs), al_bool((!(acr_raft__raftnodertStore(rt) === null)))))) {
        return acr_raft__startElection(acr_raft__raftnodertWithIdle(rt0, 0n));
      } else {
        return acr_raft__raftnodertWithIdle(rt0, idle);
      }
    }
    default: {
      return null;
    }
  }
}

/** Stop the private ticker actor, if one was started. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {string} */
function acr_raft__stopTicker(rt) {
  const tk = acr_raft__raftnodertTicker(rt);
  if ((tk === null)) {
    return sym("stopped");
  } else {
    send(tk, AcrRaft__TickStop());
    return sym("stopped");
  }
}

/** Private ticker actor: sends one NodeTick per period until told to stop. */
// local
/** @param {Pid<AcrRaft__RaftNodeMsg>} node @caps !actors @returns {string} */
function acr_raft__tickLoop(node) {
  const __xar_msg = recvTimeout(rw.tickMs()); // recv-match
  if (__xar_msg === null) {
    send(node, AcrRaft__NodeTick());
    return acr_raft__tickLoop(node);
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__TickStop")) {
      return sym("stopped");
    }
    return null;
  }
}

/** Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {string} */
function acr_raft__nodeDownLoop(rt) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeRestart")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const rr = acr_raft__nodeRestart(rt);
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(tail(rr))));
    if (al_truthy(tail(rr))) {
      return acr_raft__nodeLoop(head(rr));
    } else {
      return acr_raft__nodeDownLoop(head(rr));
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeInspect")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResState(acr_raft__raftnodertSt(rt))));
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeVoters")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResVoters(acr_raft__raftnodertVoters(rt))));
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeCompact")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(null)));
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeRpc")) {
    return acr_raft__nodeDownLoop(rt);
  }
  if ((isPair(__xar_msg) && true && true)) {
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeClient")) {
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeStoreDone")) {
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeTick")) {
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeCrash")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return acr_raft__nodeDownLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeStop")) {
    return acr_raft__stopTicker(rt);
  }
  return null;
}

/** Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {string} */
function acr_raft__nodeLoop(rt) {
  const old = acr_raft__raftnodertSt(rt);
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeRpc")) {
    const from = __xar_msg.from;
    const rpc = __xar_msg.rpc;
    return acr_raft__nodeLoop(acr_raft__nodeProgress(old, acr_raft__nodeHandleRpc(rt, from, rpc)));
  }
  if ((isPair(__xar_msg) && true && true)) {
    const a = head(__xar_msg);
    const b = tail(__xar_msg);
    if ((al_truthy(fixnump(a)) &&
      al_truthy(fixnump(b)) &&
      (rw.packedTo(a) === acr_raft__raftnodestateId(old)))) {
      return acr_raft__nodeLoop(acr_raft__nodeProgress(old, acr_raft__onAppendReply(rt, rw.packedFrom(a), rw.packedTerm(a), rw.packedOk(a), rw.packedMatch(b), rw.packedRound(b))));
    } else {
      return acr_raft__nodeLoop(rt);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeClient")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const req = __xar_msg.req;
    return acr_raft__nodeLoop(acr_raft__nodeProgress(old, acr_raft__nodeHandleClient(rt, replyTo, ref_2, req)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeInspect")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResState(acr_raft__raftnodertSt(rt))));
    return acr_raft__nodeLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeVoters")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResVoters(acr_raft__raftnodertVoters(rt))));
    return acr_raft__nodeLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeCompact")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const cr = acr_raft__nodeCompactNow(rt);
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(tail(cr))));
    return acr_raft__nodeLoop(head(cr));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeCrash")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const rt1 = acr_raft__nodeCrash(rt);
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return acr_raft__nodeDownLoop(rt1);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeRestart")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return acr_raft__nodeLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeStoreDone")) {
    return acr_raft__nodeLoop(rt);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeTick")) {
    return acr_raft__nodeLoop(acr_raft__nodeProgress(old, acr_raft__nodeTick(rt)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__NodeStop")) {
    acr_raft__persistClose(rt);
    return acr_raft__stopTicker(rt);
  }
  return null;
}

/** Replica actor entry: recover from disk if persistent, start ticker, then enter event loop. */
// local
/** @param {AcrRaft__RaftNodeRt} rt @caps !actors @returns {string} */
function acr_raft__nodeStart(rt) {
  const rr = acr_raft__persistRecover(rt);
  const rt1 = acr_raft__raftnodertWithTicker(head(rr), spawn(acr_raft__tickLoop, [self()]));
  if (al_truthy(tail(rr))) {
    acr_raft__announce(rt1);
    return acr_raft__nodeLoop(rt1);
  } else {
    return acr_raft__nodeDownLoop(acr_raft__raftnodertWithDown(rt1, true));
  }
}

/** Spawn one replica actor bound to router with immutable initial config vs and optional storage. */
// local
/** @param {bigint} id @param {readonly bigint[]} vs @param {Pid<AcrRaft__RaftRouterMsg>} router @param {(Pid<rs.Raftstoremsg> | null)} store @caps !actors @ensures (al_truthy(acr_raft__raftnodecontrol) || al_truthy(rw.packedappend)) @returns {Pid} */
function acr_raft__spawnOneNode(id, vs, router, store) {
  const rt = acr_raft__makeRaftnodert(
    acr_raft__initialState(id),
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
  return spawn(acr_raft__nodeStart, [rt]);
}

/** Spawn every initial replica actor bound to the router and return the id -> pid map. */
// local
/** @param {bigint} id @param {bigint} n @param {readonly bigint[]} vs @param {Pid<AcrRaft__RaftRouterMsg>} router @param {(Pid<rs.Raftstoremsg> | null)} store @param {ReadonlyMap<bigint, Pid<AcrRaft__RaftNodeMsg>>} nodes @caps !actors @returns {ReadonlyMap<bigint, Pid<AcrRaft__RaftNodeMsg>>} */
function acr_raft__spawnNodes(id, n, vs, router, store, nodes) {
  if ((id >= n)) {
    return nodes;
  } else {
    return acr_raft__spawnNodes(al_wrap((id + 1n)), n, vs, router, store, mapPut(nodes, id, acr_raft__spawnOneNode(id, vs, router, store)));
  }
}

/** Return true when node id exists in the router and is currently alive. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {bigint} id @returns {boolean} */
function acr_raft__routerAliveP(rs, id) {
  return (
    al_truthy((acr_raft__raftrouterstAlive(rs).get(id) ?? null))
      ? al_bool(acr_raft__raftrouterstNodes(rs).has(id))
      : null
  );
}

/** Find the destination of a live link; an empty group map means the cluster is not partitioned. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {bigint} a @param {bigint} b @returns {(Pid<AcrRaft__RaftNodeMsg> | null)} */
function acr_raft__routerDestination(rs, a, b) {
  if ((al_truthy(acr_raft__routerAliveP(rs, a)) &&
    al_truthy((acr_raft__raftrouterstAlive(rs).get(b) ?? null)) &&
    al_truthy((() => {
      const groups = acr_raft__raftrouterstGroups(rs);
      return (
        al_bool((al_len(groups) === 0n)) ||
        al_bool((rw.nodeGroup(groups, a) === rw.nodeGroup(groups, b)))
      );
    })()))) {
    return (acr_raft__raftrouterstNodes(rs).get(b) ?? null);
  } else {
    return null;
  }
}

/** Count live voters in vs carrying one partition label. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {readonly bigint[]} vs @param {bigint} group @param {bigint} acc @returns {bigint} */
function acr_raft__liveInGroupVoters(rs, vs, group, acc) {
  if ((vs === null)) {
    return acc;
  } else {
    const id = head(vs);
    return acr_raft__liveInGroupVoters(rs, tail(vs), group, (
      (al_truthy(acr_raft__routerAliveP(rs, id)) &&
        (rw.nodeGroup(acr_raft__raftrouterstGroups(rs), id) === group))
        ? al_wrap((acc + 1n))
        : acc
    ));
  }
}

/** Discovery: the highest-term live self-announced leader in voters whose component holds a majority. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {readonly bigint[]} vs @param {bigint} best @param {bigint} bestTerm @returns {bigint} */
function acr_raft__routerBestLeaderVoters(rs, vs, best, bestTerm) {
  if ((vs === null)) {
    return best;
  } else {
    const id = head(vs);
    const term = al_map_get_or(acr_raft__raftrouterstTerms(rs), id, 0n);
    if ((al_truthy(acr_raft__routerAliveP(rs, id)) &&
      al_eq(al_map_get_or(acr_raft__raftrouterstRoles(rs), id, sym("follower")), sym("leader")) &&
      al_truthy(acr_raft__raftMajority(acr_raft__liveInGroupVoters(rs, acr_raft__raftrouterstVoters(rs), rw.nodeGroup(acr_raft__raftrouterstGroups(rs), id), 0n), al_len(acr_raft__raftrouterstVoters(rs)))) &&
      (term > bestTerm))) {
      return acr_raft__routerBestLeaderVoters(rs, tail(vs), id, term);
    } else {
      return acr_raft__routerBestLeaderVoters(rs, tail(vs), best, bestTerm);
    }
  }
}

/** Recompute and cache the discovered majority-backed leader id after topology/role/voter changes. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @returns {AcrRaft__RaftRouterSt} */
function acr_raft__routerRefreshLeader(rs) {
  return acr_raft__raftrouterstWithCachedLeader(
    rs,
    acr_raft__routerBestLeaderVoters(rs, acr_raft__raftrouterstVoters(rs), -1n, -1n)
  );
}

/** Send an RPC on a link already checked by the router. */
// local
/** @param {Pid<AcrRaft__RaftNodeMsg>} p @param {bigint} from @param {AcrRaft__RaftTransport} rpc @caps !actors @returns {boolean} */
function acr_raft__deliverRpc(p, from, rpc) {
  {
    const __xar_m = rpc;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__TransportPacked")) {
      const packed = __xar_m.packed;
      send(p, packed);
    } else if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__TransportRpc")) {
      const full = __xar_m.rpc;
      send(p, AcrRaft__NodeRpc(from, full));
    }
  }
  return true;
}

/** Deliver one RPC to a node when the link is currently up. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {bigint} from @param {bigint} to @param {AcrRaft__RaftTransport} rpc @caps !actors @returns {boolean} */
function acr_raft__routerDeliver(rs, from, to, rpc) {
  const p = acr_raft__routerDestination(rs, from, to);
  if ((p === null)) {
    return null;
  } else {
    return acr_raft__deliverRpc(p, from, rpc);
  }
}

/** Release a message held back for reordering (it is now delivered after a later message). */
// local
/** @param {AcrRaft__RaftRouterSt} rs @caps !actors @returns {AcrRaft__RaftRouterSt} */
function acr_raft__releaseHeld(rs) {
  const held = acr_raft__raftrouterstHeld(rs);
  if ((held === null)) {
    return rs;
  } else {
    acr_raft__routerDeliver(rs, acr_raft__raftrouterstHeldFrom(rs), acr_raft__raftrouterstHeldTo(rs), held);
    return acr_raft__raftrouterstWithHeld(rs, null);
  }
}

/**
 * Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
 * Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
 */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {bigint} from @param {bigint} to @param {AcrRaft__RaftTransport} rpc @caps !actors @returns {AcrRaft__RaftRouterSt} */
function acr_raft__routerForward(rs, from, to, rpc) {
  const p = acr_raft__routerDestination(rs, from, to);
  if ((p === null)) {
    return acr_raft__raftrouterstWithStatDrop(rs, al_wrap((acr_raft__raftrouterstStatDrop(rs) + 1n)));
  } else if (((acr_raft__raftrouterstDropEvery(rs) === 0n) &&
    (acr_raft__raftrouterstDupEvery(rs) === 0n) &&
    (acr_raft__raftrouterstReorderEvery(rs) === 0n) &&
    (acr_raft__raftrouterstHeld(rs) === null))) {
    acr_raft__deliverRpc(p, from, rpc);
    return acr_raft__raftrouterstWithStatFwd(rs, al_wrap((acr_raft__raftrouterstStatFwd(rs) + 1n)));
  } else {
    const fwd = al_wrap((acr_raft__raftrouterstStatFwd(rs) + 1n));
    const offset = acr_raft__raftrouterstCounterOffset(rs);
    const c = al_wrap((offset + fwd));
    if (al_truthy(rw.chaosHit(acr_raft__raftrouterstDropEvery(rs), c))) {
      return acr_raft__setSt(rs, acr_raft__raftrouterstWithCounterOffset(al_wrap((offset + 1n))), acr_raft__raftrouterstWithStatDrop(al_wrap((acr_raft__raftrouterstStatDrop(rs) + 1n))));
    } else if (al_truthy(rw.chaosHit(acr_raft__raftrouterstDupEvery(rs), c))) {
      acr_raft__routerDeliver(rs, from, to, rpc);
      acr_raft__routerDeliver(rs, from, to, rpc);
      return acr_raft__releaseHeld(acr_raft__setSt(rs, acr_raft__raftrouterstWithStatFwd(fwd), acr_raft__raftrouterstWithStatDup(al_wrap((acr_raft__raftrouterstStatDup(rs) + 1n)))));
    } else if ((al_truthy(rw.chaosHit(acr_raft__raftrouterstReorderEvery(rs), c)) &&
      (acr_raft__raftrouterstHeld(rs) === null))) {
      return acr_raft__setSt(rs, acr_raft__raftrouterstWithCounterOffset(al_wrap((offset + 1n))), acr_raft__raftrouterstWithStatReord(al_wrap((acr_raft__raftrouterstStatReord(rs) + 1n))), acr_raft__raftrouterstWithHeldFrom(from), acr_raft__raftrouterstWithHeldTo(to), acr_raft__raftrouterstWithHeld(rpc));
    } else {
      acr_raft__routerDeliver(rs, from, to, rpc);
      return acr_raft__releaseHeld(acr_raft__raftrouterstWithStatFwd(rs, fwd));
    }
  }
}

/** Replace each listed known node's partition label. */
// local
/** @param {readonly bigint[]} ids @param {bigint} label @param {ReadonlyMap<bigint, bigint>} groups @param {ReadonlyMap<bigint, Pid<AcrRaft__RaftNodeMsg>>} nodes @returns {ReadonlyMap<bigint, bigint>} */
function acr_raft__labelGroup(ids, label, groups, nodes) {
  if ((ids === null)) {
    return groups;
  } else {
    const id = head(ids);
    return acr_raft__labelGroup(tail(ids), label, (nodes.has(id) ? mapPut(groups, id, label) : groups), nodes);
  }
}

/** Stop every replica actor in an id list. */
// local
/** @param {readonly bigint[]} ids @param {ReadonlyMap<bigint, Pid<AcrRaft__RaftNodeMsg>>} nodes @caps !actors @returns {boolean} */
function acr_raft__stopNodes(ids, nodes) {
  if ((ids === null)) {
    return true;
  } else {
    send((nodes.get(head(ids)) ?? null), AcrRaft__NodeStop());
    return acr_raft__stopNodes(tail(ids), nodes);
  }
}

/** Forward a request to a node actor, or reply with the fallback result when it is absent. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {bigint} id @param {AcrRaft__RaftNodeMsg} msg @param {Pid<AcrRaft__RaftReplyMsg>} replyTo @param {bigint} ref @param {AcrRaft__RaftResult} fallback @caps !actors @returns {boolean} */
function acr_raft__routerToNode(rs, id, msg, replyTo, ref, fallback) {
  if (acr_raft__raftrouterstNodes(rs).has(id)) {
    send((acr_raft__raftrouterstNodes(rs).get(id) ?? null), msg);
  } else {
    send(replyTo, AcrRaft__RaftReply(ref, fallback));
  }
  return true;
}

/** Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @param {bigint} id @caps !actors @returns {AcrRaft__RaftRouterSt} */
function acr_raft__routerSpawnNode(rs, id) {
  if (((id < 0n) || acr_raft__raftrouterstNodes(rs).has(id))) {
    return rs;
  } else {
    const p = acr_raft__spawnOneNode(id, acr_raft__raftrouterstInitVoters(rs), self(), acr_raft__raftrouterstStore(rs));
    return acr_raft__setSt(rs, acr_raft__raftrouterstWithNodes(mapPut(acr_raft__raftrouterstNodes(rs), id, p)), acr_raft__raftrouterstWithAlive(mapPut(acr_raft__raftrouterstAlive(rs), id, true)));
  }
}

/** Shut down the cluster's storage actor if one is attached. */
// local
/** @param {(Pid<rs.Raftstoremsg> | null)} store @caps !actors @returns {boolean} */
function acr_raft__shutdownStore(store) {
  if ((store === null)) {
    return true;
  } else {
    spawn(acr_raft__proxyShutdown, [store, self(), 1n]);
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RouterStoreDone")) {
        const ok = __xar_m.ok;
        return ok;
      }
      return null;
    }
  }
}

/** Transport router loop: blocks without timers, forwarding peer RPCs and serving controls. */
// local
/** @param {AcrRaft__RaftRouterSt} rs @caps !actors @returns {string} */
function acr_raft__routerLoop(rs) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterRpc")) {
    const from = __xar_msg.from;
    const to = __xar_msg.to;
    const rpc = __xar_msg.rpc;
    return acr_raft__routerLoop(acr_raft__routerForward(rs, from, to, AcrRaft__TransportRpc(rpc)));
  }
  if ((isPair(__xar_msg) && true && true)) {
    const a = head(__xar_msg);
    const b = tail(__xar_msg);
    if ((al_truthy(fixnump(a)) && al_truthy(fixnump(b)))) {
      return acr_raft__routerLoop(acr_raft__routerForward(rs, rw.packedFrom(a), rw.packedTo(a), AcrRaft__TransportPacked(cons(a, b))));
    } else {
      return acr_raft__routerLoop(rs);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterRole")) {
    const id = __xar_msg.id;
    const term = __xar_msg.term;
    const role = __xar_msg.role;
    return acr_raft__routerLoop(acr_raft__routerRefreshLeader(acr_raft__raftrouterstWithRoles(
      acr_raft__raftrouterstWithTerms(rs, mapPut(acr_raft__raftrouterstTerms(rs), id, term)),
      mapPut(acr_raft__raftrouterstRoles(rs), id, role)
    )));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterVoters")) {
    const vs = __xar_msg.voters;
    return acr_raft__routerLoop(acr_raft__routerRefreshLeader(acr_raft__raftrouterstWithVoters(rs, vs)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterAttach")) {
    const nodes = __xar_msg.nodes;
    return acr_raft__routerLoop(acr_raft__raftrouterstWithNodes(rs, nodes));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterNewRef")) {
    const replyTo = __xar_msg.replyTo;
    send(replyTo, AcrRaft__RaftRefReply(acr_raft__raftrouterstNextRef(rs)));
    return acr_raft__routerLoop(acr_raft__raftrouterstWithNextRef(rs, al_wrap((acr_raft__raftrouterstNextRef(rs) + 1n))));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterClient")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const target = __xar_msg.target;
    const req = __xar_msg.req;
    const tgt = ((target >= 0n) ? target : acr_raft__raftrouterstCachedLeader(rs));
    if (al_truthy(acr_raft__routerAliveP(rs, tgt))) {
      acr_raft__routerToNode(rs, tgt, AcrRaft__NodeClient(replyTo, ref_2, req), replyTo, ref_2, AcrRaft__ResNotLeader(-1n));
    } else {
      send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResNotLeader(-1n)));
      true;
    }
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterInspect")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const id = __xar_msg.id;
    acr_raft__routerToNode(rs, id, AcrRaft__NodeInspect(replyTo, ref_2), replyTo, ref_2, AcrRaft__ResState(null));
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterNodeVoters")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const id = __xar_msg.id;
    acr_raft__routerToNode(rs, id, AcrRaft__NodeVoters(replyTo, ref_2), replyTo, ref_2, AcrRaft__ResVoters(null));
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterGetVoters")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResVoters(acr_raft__raftrouterstVoters(rs))));
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterSpawnNode")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const id = __xar_msg.id;
    const rs1 = acr_raft__routerSpawnNode(rs, id);
    send(
      replyTo,
      AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(al_bool(acr_raft__raftrouterstNodes(rs1).has(id))))
    );
    return acr_raft__routerLoop(rs1);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterLeader")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResLeader(acr_raft__raftrouterstCachedLeader(rs))));
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterPartition")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const a = __xar_msg.groupA;
    const b = __xar_msg.groupB;
    const nodes = acr_raft__raftrouterstNodes(rs);
    const g = acr_raft__labelGroup(b, 1n, acr_raft__labelGroup(a, 0n, rw.fillGroupsIds(mapKeys(nodes), 2n, new Map()), nodes), nodes);
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return acr_raft__routerLoop(acr_raft__routerRefreshLeader(acr_raft__raftrouterstWithGroups(rs, g)));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterHeal")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return acr_raft__routerLoop(acr_raft__routerRefreshLeader(acr_raft__raftrouterstWithGroups(rs, new Map())));
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterAlive")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const id = __xar_msg.id;
    const alive = __xar_msg.alive;
    if (acr_raft__raftrouterstNodes(rs).has(id)) {
      const rs1 = acr_raft__routerRefreshLeader(acr_raft__raftrouterstWithAlive(rs, mapPut(acr_raft__raftrouterstAlive(rs), id, alive)));
      send(
        (acr_raft__raftrouterstNodes(rs1).get(id) ?? null),
        (al_truthy(alive) ? AcrRaft__NodeRestart(replyTo, ref_2) : AcrRaft__NodeCrash(replyTo, ref_2))
      );
      return acr_raft__routerLoop(rs1);
    } else {
      send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(null)));
      return acr_raft__routerLoop(rs);
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterSnapshot")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const lid = acr_raft__raftrouterstCachedLeader(rs);
    acr_raft__routerToNode(rs, lid, AcrRaft__NodeCompact(replyTo, ref_2), replyTo, ref_2, AcrRaft__ResBool(null));
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterChaos")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    const dropEvery = __xar_msg.dropEvery;
    const dupEvery = __xar_msg.dupEvery;
    const reorderEvery = __xar_msg.reorderEvery;
    const rs1 = acr_raft__setSt(rs, acr_raft__raftrouterstWithDropEvery(dropEvery), acr_raft__raftrouterstWithDupEvery(dupEvery), acr_raft__raftrouterstWithReorderEvery(reorderEvery));
    const rs2 = ((reorderEvery > 0n) ? rs1 : acr_raft__releaseHeld(rs1));
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return acr_raft__routerLoop(rs2);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterStats")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    send(
      replyTo,
      AcrRaft__RaftReply(
        ref_2,
        AcrRaft__ResStats(
          acr_raft__raftrouterstStatFwd(rs),
          acr_raft__raftrouterstStatDrop(rs),
          acr_raft__raftrouterstStatDup(rs),
          acr_raft__raftrouterstStatReord(rs)
        )
      )
    );
    return acr_raft__routerLoop(rs);
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrRaft__RouterStop")) {
    const replyTo = __xar_msg.replyTo;
    const ref_2 = __xar_msg.ref;
    acr_raft__stopNodes(mapKeys(acr_raft__raftrouterstNodes(rs)), acr_raft__raftrouterstNodes(rs));
    acr_raft__sleepMs(25n);
    acr_raft__shutdownStore(acr_raft__raftrouterstStore(rs));
    send(replyTo, AcrRaft__RaftReply(ref_2, AcrRaft__ResBool(true)));
    return sym("stopped");
  }
  return null;
}

/** Build the initial router state with every node alive in one component. */
// local
/** @param {bigint} n @param {(Pid<rs.Raftstoremsg> | null)} store @returns {AcrRaft__RaftRouterSt} */
function acr_raft__initialRouterSt(n, store) {
  const vs = rs.votersInit(n);
  return acr_raft__makeRaftrouterst(
    n,
    new Map(),
    vs,
    vs,
    store,
    new Map(),
    acr_raft__aliveAll(0n, n, new Map()),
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
/** @param {bigint} id @param {bigint} n @param {ReadonlyMap<bigint, boolean>} acc @returns {ReadonlyMap<bigint, boolean>} */
function acr_raft__aliveAll(id, n, acc) {
  if ((id >= n)) {
    return acc;
  } else {
    return acr_raft__aliveAll(al_wrap((id + 1n)), n, mapPut(acc, id, true));
  }
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_raft____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Use a process-local reference on ACR; stock retains the router allocation protocol. */
// local
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {bigint} */
function acr_raft__newRef(cluster) {
  const r = ref.acrMakeRef();
  if ((!(r === null))) {
    return r;
  } else {
    const rt = acr_raft__raftclusterRouter(cluster);
    if ((!al_truthy(acr_raft____acr_rt_pid_alive(rt)))) {
      return -1n;
    } else {
      send(rt, AcrRaft__RouterNewRef(self()));
      const __xar_msg = recvTimeout(2000n); // recv-match
      if (__xar_msg === null) {
        return -1n;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RaftRefReply")) {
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
/** @param {bigint} ref @caps !actors @returns {boolean} */
function acr_raft__drainStale(ref) {
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RaftReply")) {
      const r = __xar_m.ref;
      if ((r < ref)) {
        return acr_raft__drainStale(ref);
      }
    }
    if ((isPair(__xar_m) && (head(__xar_m) === sym("raft-write-ok")) && true)) {
      const r = tail(__xar_m);
      if ((al_truthy(fixnump(r)) && (r < ref))) {
        return acr_raft__drainStale(ref);
      }
    }
    return null;
  }
}

/** Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors). */
// local
/** @param {Pid<AcrRaft__RaftRouterMsg>} router @param {bigint} ref @param {bigint} slice @param {bigint} rem @caps !actors @returns {(AcrRaft__RaftResult | null)} */
function acr_raft__awaitReply(router, ref, slice, rem) {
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
          return AcrRaft__ResBool(true);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RaftReply")) {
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
  } else if (al_truthy(acr_raft____acr_rt_pid_alive(router))) {
    return acr_raft__awaitReply(router, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("raft-write-ok")) && true)) {
        const r = tail(__xar_m);
        if ((al_truthy(fixnump(r)) && (r === ref))) {
          return AcrRaft__ResBool(true);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RaftReply")) {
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
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} ref @param {AcrRaft__RaftRouterMsg} msg @param {bigint} timeoutMs @caps !actors @returns {(AcrRaft__RaftResult | null)} */
function acr_raft__routerCall(cluster, ref, msg, timeoutMs) {
  const rt = acr_raft__raftclusterRouter(cluster);
  if (((ref < 0n) || (!al_truthy(acr_raft____acr_rt_pid_alive(rt))))) {
    return null;
  } else {
    acr_raft__drainStale(ref);
    send(rt, msg);
    return acr_raft__awaitReply(rt, ref, 25n, ((timeoutMs > 0n) ? timeoutMs : 0n));
  }
}

/** Sleep for ms milliseconds without consuming any mailbox message. */
// local
/** @param {bigint} ms @caps !actors @returns {boolean} */
function acr_raft__sleepMs(ms) {
  const __xar_msg = recvTimeout(ms); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    return null;
  }
}

/** Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died. */
// local
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} target @param {AcrRaft__RaftClientReq} req @param {bigint} budget @caps !actors @returns {(AcrRaft__RaftResult | null)} */
function acr_raft__clientCall(cluster, target, req, budget) {
  const rt = acr_raft__raftclusterRouter(cluster);
  if ((!al_truthy(acr_raft____acr_rt_pid_alive(rt)))) {
    return null;
  } else {
    const ref_2 = acr_raft__newRef(cluster);
    if ((ref_2 < 0n)) {
      return null;
    } else {
      acr_raft__drainStale(ref_2);
      send(rt, AcrRaft__RouterClient(self(), ref_2, target, req));
      const res = acr_raft__awaitReply(rt, ref_2, 25n, ((budget > 0n) ? budget : 0n));
      if ((res === null)) {
        return null;
      } else if (((budget > 20n) &&
        al_truthy((() => {
          const __xar_m = res;
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__ResNotLeader")) {
            return al_bool((target < 0n));
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__ResNotReady")) {
            return true;
          }
          return null;
        })()))) {
        acr_raft__sleepMs(15n);
        return acr_raft__clientCall(cluster, target, req, al_wrap((budget - 20n)));
      } else {
        return res;
      }
    }
  }
}

/** Extract a boolean outcome; any other result or a timeout is nil (not acknowledged). */
// local
/** @param {(AcrRaft__RaftResult | null)} res @returns {boolean} */
function acr_raft__resultBool(res) {
  if ((res === null)) {
    return null;
  } else {
    const __xar_m = res;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__ResBool")) {
      const ok = __xar_m.ok;
      return ok;
    }
    return null;
  }
}

/** Extract a read value; redirects, timeouts and other results are nil. */
// local
/** @param {(AcrRaft__RaftResult | null)} res @returns {(string | null)} */
function acr_raft__resultVal(res) {
  if ((res === null)) {
    return null;
  } else {
    const __xar_m = res;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__ResVal")) {
      const v = __xar_m.val;
      return v;
    }
    return null;
  }
}

/** Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader. */
/** @param {bigint} n @caps !actors @returns {AcrRaft__RaftCluster} */
function acr_raft__raftClusterStart(n) {
  if ((n <= 0n)) {
    throw new Error("raft-cluster-start: n must be positive");
  } else {
    const vs = rs.votersInit(n);
    const router = spawn(acr_raft__routerLoop, [acr_raft__initialRouterSt(n, null)]);
    const nodes = acr_raft__spawnNodes(0n, n, vs, router, null, new Map());
    const cluster = acr_raft__makeRaftcluster(n, router);
    send(router, AcrRaft__RouterAttach(nodes));
    acr_raft__raftAwaitLeader(cluster, 3000n);
    return cluster;
  }
}

/**
 * Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
 * Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
 */
/** @param {bigint} n @param {string} dataDir @caps (!fs !actors !try) @returns {AcrRaft__RaftCluster} */
function acr_raft__raftStartPersistent(n, dataDir) {
  if ((n <= 0n)) {
    throw new Error("raft-start-persistent: n must be positive");
  } else {
    const vs = rs.votersInit(n);
    const store = rs.raftStoreActorStart(dataDir);
    const router = spawn(acr_raft__routerLoop, [acr_raft__initialRouterSt(n, store)]);
    const nodes = acr_raft__spawnNodes(0n, n, vs, router, store, new Map());
    const cluster = acr_raft__makeRaftcluster(n, router);
    send(router, AcrRaft__RouterAttach(nodes));
    acr_raft__raftAwaitLeader(cluster, 3000n);
    return cluster;
  }
}

/** Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed). */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftAddVoter(cluster, nodeId, timeoutMs) {
  if ((!(al_truthy(acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routerspawnnode, nodeId)))))) {
    return null;
  } else {
    return acr_raft__resultBool(acr_raft__clientCall(cluster, -1n, AcrRaft__ClientWrite([sym("cfg-add"), al_str(nodeId), "", ""]), timeoutMs));
  }
}

/** Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes). */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} targetId @param {bigint} nodeId @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftAddVoterOn(cluster, targetId, nodeId, timeoutMs) {
  if ((!(al_truthy(acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routerspawnnode, nodeId)))))) {
    return null;
  } else {
    return acr_raft__resultBool(acr_raft__clientCall(cluster, targetId, AcrRaft__ClientWrite([sym("cfg-add"), al_str(nodeId), "", ""]), timeoutMs));
  }
}

/** Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal). */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftRemoveVoter(cluster, nodeId, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, -1n, AcrRaft__ClientWrite([sym("cfg-rem"), al_str(nodeId), "", ""]), timeoutMs));
}

/** Submit a RemoveVoter config change directly to target-id. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} targetId @param {bigint} nodeId @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftRemoveVoterOn(cluster, targetId, nodeId, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, targetId, AcrRaft__ClientWrite([sym("cfg-rem"), al_str(nodeId), "", ""]), timeoutMs));
}

/** Return the cluster's current active voter ID list. */
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {readonly bigint[]} */
function acr_raft__raftVoters(cluster) {
  return acr_raft__rcallAs(cluster, acr_raft__routergetvoters, null, null, AcrRaft__ResVoters(vs), vs);
}

/** Return one replica's current active voter ID list. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @caps !actors @returns {readonly bigint[]} */
function acr_raft__raftNodeVoters(cluster, nodeId) {
  return acr_raft__rcallAs(cluster, acr_raft__routernodevoters, nodeId(), null, AcrRaft__ResVoters(vs), vs);
}

/** Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms. */
/** @param {AcrRaft__RaftCluster} cluster @param {string} key @param {string} val @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftKvPut(cluster, key, val, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, -1n, AcrRaft__ClientWrite([sym("put"), key, val, ""]), timeoutMs));
}

/** Put submitted directly to one replica (fails on followers, stale or minority leaders). */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @param {string} key @param {string} val @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftKvPutOn(cluster, nodeId, key, val, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, nodeId, AcrRaft__ClientWrite([sym("put"), key, val, ""]), timeoutMs));
}

/** Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable). */
/** @param {AcrRaft__RaftCluster} cluster @param {string} key @param {bigint} timeoutMs @caps !actors @returns {(string | null)} */
function acr_raft__raftKvGet(cluster, key, timeoutMs) {
  return acr_raft__resultVal(acr_raft__clientCall(cluster, -1n, AcrRaft__ClientRead(key), timeoutMs));
}

/** ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders). */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @param {string} key @param {bigint} timeoutMs @caps !actors @returns {(string | null)} */
function acr_raft__raftKvGetOn(cluster, nodeId, key, timeoutMs) {
  return acr_raft__resultVal(acr_raft__clientCall(cluster, nodeId, AcrRaft__ClientRead(key), timeoutMs));
}

/** Replicated delete via the discovered leader. */
/** @param {AcrRaft__RaftCluster} cluster @param {string} key @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftKvDel(cluster, key, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, -1n, AcrRaft__ClientWrite([sym("del"), key, "", ""]), timeoutMs));
}

/** Replicated delete submitted directly to one replica. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @param {string} key @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftKvDelOn(cluster, nodeId, key, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, nodeId, AcrRaft__ClientWrite([sym("del"), key, "", ""]), timeoutMs));
}

/** Atomic compare-and-set through the replicated log (t only when committed and matched). */
/** @param {AcrRaft__RaftCluster} cluster @param {string} key @param {string} expected @param {string} newVal @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftKvCas(cluster, key, expected, newVal, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, -1n, AcrRaft__ClientWrite([sym("cas"), key, expected, newVal]), timeoutMs));
}

/** Atomic compare-and-set submitted directly to one replica. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} nodeId @param {string} key @param {string} expected @param {string} newVal @param {bigint} timeoutMs @caps !actors @returns {boolean} */
function acr_raft__raftKvCasOn(cluster, nodeId, key, expected, newVal, timeoutMs) {
  return acr_raft__resultBool(acr_raft__clientCall(cluster, nodeId, AcrRaft__ClientWrite([sym("cas"), key, expected, newVal]), timeoutMs));
}

/** Split the transport into group-a, group-b, and a third group of all unlisted nodes. */
/** @param {AcrRaft__RaftCluster} cluster @param {readonly bigint[]} groupA @param {readonly bigint[]} groupB @caps !actors @returns {boolean} */
function acr_raft__raftPartition(cluster, groupA, groupB) {
  return acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routerpartition, groupA, groupB));
}

/** Restore full transport connectivity. */
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {boolean} */
function acr_raft__raftHeal(cluster) {
  return acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routerheal));
}

/** Crash one replica: it stops participating but keeps persistent state for restart. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} id @caps !actors @returns {boolean} */
function acr_raft__raftKillNode(cluster, id) {
  return acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routeralive, id, null));
}

/** Restart one replica; it catches up from AppendEntries or an InstallSnapshot. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} id @caps !actors @returns {boolean} */
function acr_raft__raftRestartNode(cluster, id) {
  return acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routeralive, id, true));
}

/** Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off). */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} dropEvery @param {bigint} dupEvery @param {bigint} reorderEvery @caps !actors @returns {boolean} */
function acr_raft__raftSetChaos(cluster, dropEvery, dupEvery, reorderEvery) {
  return acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routerchaos, dropEvery, dupEvery, reorderEvery));
}

/** Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout. */
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {([bigint, bigint, bigint, bigint] | null)} */
function acr_raft__raftChaosStats(cluster) {
  return acr_raft__rcallAs(cluster, acr_raft__routerstats, null, null, AcrRaft__ResStats(f, d, u, r), [f, d, u, r]);
}

/** Return the discovered majority-backed leader id, or -1 while none is known. */
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {bigint} */
function acr_raft__raftLeader(cluster) {
  return acr_raft__rcallAs(cluster, acr_raft__routerleader, null, -1n, AcrRaft__ResLeader(id), id);
}

/** Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} timeoutMs @caps !actors @returns {bigint} */
function acr_raft__raftAwaitLeader(cluster, timeoutMs) {
  if ((!al_truthy(acr_raft____acr_rt_pid_alive(acr_raft__raftclusterRouter(cluster))))) {
    return -1n;
  } else {
    const lid = acr_raft__raftLeader(cluster);
    if (((lid >= 0n) ||
      (timeoutMs <= 0n) ||
      (!al_truthy(acr_raft____acr_rt_pid_alive(acr_raft__raftclusterRouter(cluster)))))) {
      return lid;
    } else {
      acr_raft__sleepMs(10n);
      return acr_raft__raftAwaitLeader(cluster, al_wrap((timeoutMs - 10n)));
    }
  }
}

/** Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil. */
/** @param {AcrRaft__RaftCluster} cluster @param {bigint} id @caps !actors @returns {(AcrRaft__RaftNodeState | null)} */
function acr_raft__raftNodeState(cluster, id) {
  return acr_raft__rcallAs(cluster, acr_raft__routerinspect, id(), null, AcrRaft__ResState(st), st);
}

/** Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot. */
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {boolean} */
function acr_raft__raftSnapshot(cluster) {
  return acr_raft__resultBool(acr_raft__rcall(cluster, acr_raft__routersnapshot));
}

/** Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once. */
/** @param {AcrRaft__RaftCluster} cluster @caps !actors @returns {boolean} */
function acr_raft__raftClusterStop(cluster) {
  const rt = acr_raft__raftclusterRouter(cluster);
  if ((!al_truthy(acr_raft____acr_rt_pid_alive(rt)))) {
    return null;
  } else {
    const ref_2 = acr_raft__newRef(cluster);
    if ((ref_2 < 0n)) {
      return null;
    } else {
      acr_raft__drainStale(ref_2);
      monitor(rt);
      send(rt, AcrRaft__RouterStop(self(), ref_2));
      const __xar_msg = recvTimeout(2000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrRaft__RaftReply")) {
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
            return acr_raft__resultBool(res);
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

