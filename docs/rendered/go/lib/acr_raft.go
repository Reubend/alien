// [Alien pure view (go) | 157 fns, 15 structs | 90 effectful]
// effects: spawn=11
package acr_raft

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// module acr_raft

// export: raftcommand, raftlogentry, raftnodestate, raftcluster, raftrole, make-raftlogentry, make-raftnodestate, raftlogentry-term, raftlogentry-index, raftlogentry-cmd, raftnodestate-id, raftnodestate-term, raftnodestate-role, raftnodestate-voted-for, raftnodestate-log, raftnodestate-last-index, raftnodestate-last-term, raftnodestate-commit-index, raftnodestate-last-applied, raftnodestate-snapshot-index, raftnodestate-snapshot-term, raftnodestate-snapshot-kv, raftnodestate-kv, raftnodestate-next-index, raftnodestate-match-index, raftnodestate-alive, raft-role-of, raft-majority, raft-log-up-to-date, raft-term-at, raft-log-length, raft-log-entries, raft-make-node, raft-request-vote, raft-handle-vote-reply, raft-become-leader, raft-client-append, raft-append-entries, raft-handle-append-reply, raft-advance-commit, raft-install-snapshot, raft-handle-snapshot-reply, raft-compact-log, raft-apply-committed, raft-read-ready, raft-cluster-start, raft-start-persistent, raft-kv-put, raft-kv-get, raft-kv-del, raft-kv-cas, raft-kv-put-on, raft-kv-get-on, raft-kv-del-on, raft-kv-cas-on, raft-add-voter, raft-add-voter-on, raft-remove-voter, raft-remove-voter-on, raft-voters, raft-node-voters, raft-partition, raft-heal, raft-kill-node, raft-restart-node, raft-set-chaos, raft-chaos-stats, raft-leader, raft-await-leader, raft-node-state, raft-snapshot, raft-cluster-stop

// import acr_ref as ref

// import acr_raft_store as rs

// import acr_raft_wire as rw

// import result

// Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof.
type RaftRole = AlSym /* 'follower | 'candidate | 'leader */

// Fixed-shape command tuple storing tag, key, expected/current value, and replacement value.
type RaftCommand = []any

// A Raft log record carrying its originating term, absolute index, and state-machine command.
type RaftLogEntry struct {
	Term int64
	Index int64
	Cmd RaftCommand
}

func makeRaftlogentry(term int64, index int64, cmd RaftCommand) RaftLogEntry {
	return RaftLogEntry{Term: term, Index: index, Cmd: cmd}
}

// Complete persistent and volatile state for one Raft replica. The log is an absolute-index
// map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
type RaftNodeState struct {
	Id int64
	Term int64
	Role RaftRole
	VotedFor *int64
	Log map[int64]RaftLogEntry
	LastIndex int64
	LastTerm int64
	CommitIndex int64
	LastApplied int64
	SnapshotIndex int64
	SnapshotTerm int64
	SnapshotKv map[string]string
	Kv map[string]string
	NextIndex map[int64]int64
	MatchIndex map[int64]int64
	Alive bool
}

func makeRaftnodestate(id int64, term int64, role RaftRole, votedFor *int64, log map[int64]RaftLogEntry, lastIndex int64, lastTerm int64, commitIndex int64, lastApplied int64, snapshotIndex int64, snapshotTerm int64, snapshotKv map[string]string, kv map[string]string, nextIndex map[int64]int64, matchIndex map[int64]int64, alive bool) RaftNodeState {
	return RaftNodeState{Id: id, Term: term, Role: role, VotedFor: votedFor, Log: log, LastIndex: lastIndex, LastTerm: lastTerm, CommitIndex: commitIndex, LastApplied: lastApplied, SnapshotIndex: snapshotIndex, SnapshotTerm: snapshotTerm, SnapshotKv: snapshotKv, Kv: kv, NextIndex: nextIndex, MatchIndex: matchIndex, Alive: alive}
}

// Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted).
type RaftResult interface {
	isRaftResult()
}

type ResBool struct {
	Ok bool
}

func (ResBool) isRaftResult() {}

type ResVal struct {
	Val *string
}

func (ResVal) isRaftResult() {}

type ResNotLeader struct {
	Hint int64
}

func (ResNotLeader) isRaftResult() {}

type ResNotReady struct{}

func (ResNotReady) isRaftResult() {}

type ResLeader struct {
	LeaderId int64
}

func (ResLeader) isRaftResult() {}

type ResState struct {
	St *RaftNodeState
}

func (ResState) isRaftResult() {}

type ResVoters struct {
	Voters []int64
}

func (ResVoters) isRaftResult() {}

type ResStats struct {
	Forwarded int64
	Dropped int64
	Duplicated int64
	Reordered int64
}

func (ResStats) isRaftResult() {}

// Reply messages delivered to client actors; every RaftReply carries its request reference.
type RaftReplyControl interface {
	isRaftReplyControl()
}

type RaftRefReply struct {
	Ref int64
}

func (RaftRefReply) isRaftReplyControl() {}

type RaftReply struct {
	Ref int64
	Res RaftResult
}

func (RaftReply) isRaftReplyControl() {}

type RaftReplyMsg = any /* RaftReplyControl | struct{ Head AlSym; Tail int64 } */

// Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums.
type RaftRpc interface {
	isRaftRpc()
}

type RpcVoteReq struct {
	Term int64
	LastIndex int64
	LastTerm int64
}

func (RpcVoteReq) isRaftRpc() {}

type RpcVoteResp struct {
	Term int64
	Granted bool
}

func (RpcVoteResp) isRaftRpc() {}

type RpcAppendReq struct {
	Term int64
	PrevIndex int64
	PrevTerm int64
	Entries []RaftLogEntry
	LeaderCommit int64
	Round int64
}

func (RpcAppendReq) isRaftRpc() {}

type RpcAppendResp struct {
	Term int64
	Success bool
	MatchIdx int64
	Round int64
}

func (RpcAppendResp) isRaftRpc() {}

type RpcSnapReq struct {
	Term int64
	LastIndex int64
	LastTerm int64
	Kv map[string]string
	Voters []int64
	Round int64
}

func (RpcSnapReq) isRaftRpc() {}

type RpcSnapResp struct {
	Term int64
	Success bool
	LastIndex int64
	Round int64
}

func (RpcSnapResp) isRaftRpc() {}

// Client commands accepted by a leader replica.
type RaftClientReq interface {
	isRaftClientReq()
}

type ClientWrite struct {
	Cmd RaftCommand
}

func (ClientWrite) isRaftClientReq() {}

type ClientRead struct {
	Key string
}

func (ClientRead) isRaftClientReq() {}

// Messages accepted by each autonomous replica actor.
type RaftNodeControl interface {
	isRaftNodeControl()
}

type NodeRpc struct {
	From int64
	Rpc RaftRpc
}

func (NodeRpc) isRaftNodeControl() {}

type NodeClient struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Req RaftClientReq
}

func (NodeClient) isRaftNodeControl() {}

type NodeInspect struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (NodeInspect) isRaftNodeControl() {}

type NodeVoters struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (NodeVoters) isRaftNodeControl() {}

type NodeCompact struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (NodeCompact) isRaftNodeControl() {}

type NodeStoreDone struct {
	Tok int64
	Rep rs.Raftstorereply
}

func (NodeStoreDone) isRaftNodeControl() {}

type NodeTick struct{}

func (NodeTick) isRaftNodeControl() {}

type NodeCrash struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (NodeCrash) isRaftNodeControl() {}

type NodeRestart struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (NodeRestart) isRaftNodeControl() {}

type NodeStop struct{}

func (NodeStop) isRaftNodeControl() {}

// Both mailbox hops can carry an inline AppendEntries reply unchanged.
type RaftNodeMsg = any /* RaftNodeControl | rw.Packedappend */

// The router holds either format during reordering; this wrapper never goes on the wire.
type RaftTransport interface {
	isRaftTransport()
}

type TransportRpc struct {
	Rpc RaftRpc
}

func (TransportRpc) isRaftTransport() {}

type TransportPacked struct {
	Packed rw.Packedappend
}

func (TransportPacked) isRaftTransport() {}

// Messages accepted by a replica's private heartbeat ticker actor.
type RaftTickMsg interface {
	isRaftTickMsg()
}

type TickStop struct{}

func (TickStop) isRaftTickMsg() {}

// Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls).
type RaftRouterControl interface {
	isRaftRouterControl()
}

type RouterAttach struct {
	Nodes map[int64]AlPid[RaftNodeMsg]
}

func (RouterAttach) isRaftRouterControl() {}

type RouterRpc struct {
	From int64
	To int64
	Rpc RaftRpc
}

func (RouterRpc) isRaftRouterControl() {}

type RouterRole struct {
	Id int64
	Term int64
	Role RaftRole
}

func (RouterRole) isRaftRouterControl() {}

type RouterVoters struct {
	Voters []int64
}

func (RouterVoters) isRaftRouterControl() {}

type RouterNewRef struct {
	ReplyTo AlPid[RaftReplyMsg]
}

func (RouterNewRef) isRaftRouterControl() {}

type RouterClient struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Target int64
	Req RaftClientReq
}

func (RouterClient) isRaftRouterControl() {}

type RouterInspect struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Id int64
}

func (RouterInspect) isRaftRouterControl() {}

type RouterNodeVoters struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Id int64
}

func (RouterNodeVoters) isRaftRouterControl() {}

type RouterGetVoters struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (RouterGetVoters) isRaftRouterControl() {}

type RouterSpawnNode struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Id int64
}

func (RouterSpawnNode) isRaftRouterControl() {}

type RouterLeader struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (RouterLeader) isRaftRouterControl() {}

type RouterPartition struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	GroupA []int64
	GroupB []int64
}

func (RouterPartition) isRaftRouterControl() {}

type RouterHeal struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (RouterHeal) isRaftRouterControl() {}

type RouterAlive struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Id int64
	Alive bool
}

func (RouterAlive) isRaftRouterControl() {}

type RouterSnapshot struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (RouterSnapshot) isRaftRouterControl() {}

type RouterChaos struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	DropEvery int64
	DupEvery int64
	ReorderEvery int64
}

func (RouterChaos) isRaftRouterControl() {}

type RouterStats struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (RouterStats) isRaftRouterControl() {}

type RouterStoreDone struct {
	Tok int64
	Ok bool
}

func (RouterStoreDone) isRaftRouterControl() {}

type RouterStop struct {
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func (RouterStop) isRaftRouterControl() {}

// Packed replies carry the two routing ids alongside the reply itself.
type RaftRouterMsg = any /* RaftRouterControl | rw.Packedappend */

// Opaque handle to a running Raft transport router and its replica actors.
type RaftCluster struct {
	Size int64
	Router AlPid[RaftRouterMsg]
}

func makeRaftcluster(size int64, router AlPid[RaftRouterMsg]) RaftCluster {
	return RaftCluster{Size: size, Router: router}
}

// A leader-side client write waiting for its log index to commit in the recorded term.
type RaftPendWrite struct {
	Term int64
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
}

func makeRaftpendwrite(term int64, replyTo AlPid[RaftReplyMsg], ref int64) RaftPendWrite {
	return RaftPendWrite{Term: term, ReplyTo: replyTo, Ref: ref}
}

// A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later.
type RaftPendRead struct {
	Round int64
	ReplyTo AlPid[RaftReplyMsg]
	Ref int64
	Key string
}

func makeRaftpendread(round int64, replyTo AlPid[RaftReplyMsg], ref int64, key string) RaftPendRead {
	return RaftPendRead{Round: round, ReplyTo: replyTo, Ref: ref, Key: key}
}

// Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls.
type RaftNodeRt struct {
	St RaftNodeState
	N int64
	Router AlPid[RaftRouterMsg]
	Votes map[int64]bool
	LeaderHint int64
	Round int64
	Acked map[int64]int64
	PendW map[int64]RaftPendWrite
	PendR []RaftPendRead
	Down bool
	Idle int64
	LeaderIdle int64
	Ticker *AlPid[RaftTickMsg]
	Voters []int64
	SnapVoters []int64
	ConfigIndex int64
	Store *AlPid[rs.Raftstoremsg]
	StoreSeq int64
}

func makeRaftnodert(st RaftNodeState, n int64, router AlPid[RaftRouterMsg], votes map[int64]bool, leaderHint int64, round int64, acked map[int64]int64, pendW map[int64]RaftPendWrite, pendR []RaftPendRead, down bool, idle int64, leaderIdle int64, ticker *AlPid[RaftTickMsg], voters []int64, snapVoters []int64, configIndex int64, store *AlPid[rs.Raftstoremsg], storeSeq int64) RaftNodeRt {
	return RaftNodeRt{St: st, N: n, Router: router, Votes: votes, LeaderHint: leaderHint, Round: round, Acked: acked, PendW: pendW, PendR: pendR, Down: down, Idle: idle, LeaderIdle: leaderIdle, Ticker: ticker, Voters: voters, SnapVoters: snapVoters, ConfigIndex: configIndex, Store: store, StoreSeq: storeSeq}
}

// Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos.
type RaftRouterSt struct {
	N int64
	Nodes map[int64]AlPid[RaftNodeMsg]
	Voters []int64
	InitVoters []int64
	Store *AlPid[rs.Raftstoremsg]
	Groups map[int64]int64
	Alive map[int64]bool
	Terms map[int64]int64
	Roles map[int64]RaftRole
	CachedLeader int64
	NextRef int64
	DropEvery int64
	DupEvery int64
	ReorderEvery int64
	CounterOffset int64
	HeldFrom int64
	HeldTo int64
	Held *RaftTransport
	StatFwd int64
	StatDrop int64
	StatDup int64
	StatReord int64
}

func makeRaftrouterst(n int64, nodes map[int64]AlPid[RaftNodeMsg], voters []int64, initVoters []int64, store *AlPid[rs.Raftstoremsg], groups map[int64]int64, alive map[int64]bool, terms map[int64]int64, roles map[int64]RaftRole, cachedLeader int64, nextRef int64, dropEvery int64, dupEvery int64, reorderEvery int64, counterOffset int64, heldFrom int64, heldTo int64, held *RaftTransport, statFwd int64, statDrop int64, statDup int64, statReord int64) RaftRouterSt {
	return RaftRouterSt{N: n, Nodes: nodes, Voters: voters, InitVoters: initVoters, Store: store, Groups: groups, Alive: alive, Terms: terms, Roles: roles, CachedLeader: cachedLeader, NextRef: nextRef, DropEvery: dropEvery, DupEvery: dupEvery, ReorderEvery: reorderEvery, CounterOffset: counterOffset, HeldFrom: heldFrom, HeldTo: heldTo, Held: held, StatFwd: statFwd, StatDrop: statDrop, StatDup: statDup, StatReord: statReord}
}

// Thread a struct through a sequence of (setter-fn value) updates in left-to-right order.
// macro
func setSt(st any, updates ...any) any {
	go_ := func(self any, acc any, us any) any {
		if (us == nil) {
			return acc
		} else {
			return self(self, []any{alHead(alHead(us)), acc, alHead(alTail(alHead(us)))}, alTail(us))
		}
	}
	return go_(go_, st, updates)
}

// Emit a correlated router control RPC allocating ref via new-ref and awaiting reply up to 2000 ms.
// macro
func rcall(cluster any, msgCtor any, args ...any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("__ref"), []any{alSym("new-ref"), cluster}}},
		[]any{
			alSym("router-call"),
			cluster,
			alSym("__ref"),
			alCons(msgCtor, alCons([]any{alSym("self")}, alCons(alSym("__ref"), args))),
			2000,
		},
	}
}

// Emit a correlated router RPC and extract one RaftResult variant, returning default on nil or mismatch.
// macro
func rcallAs(cluster any, msgCtor any, args any, default_ any, pat any, expr any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("__res"), alCons(alSym("rcall"), alCons(cluster, alCons(msgCtor, args)))}},
		[]any{
			alSym("if"),
			[]any{alSym("null"), alSym("__res")},
			default_,
			[]any{alSym("match"), alSym("__res"), []any{pat, expr}, []any{alSym("_"), default_}},
		},
	}
}

// Deterministic staggered election timeout in ticks (6..6+2(n-1) in-memory, 10..10+4(n-1) persistent), rotated by term.
// so replicas rarely split votes.
// local
func electionTicks(st RaftNodeState, n int64, hasStore bool) int64 {
	slots := func() any { if (n > 0) { return n }; return 1 }()
	r0 := alMod((raftnodestateId(st) & 1152921504606846975), slots)
	r1 := alMod((raftnodestateTerm(st) & 1152921504606846975), slots)
	return alWrap((rw.minElectionTicksFor(hasStore) + alWrap((rw.electionStaggerFor(hasStore) * alMod(alWrap((r0 + alWrap((3 * r1)))), slots)))))
}

// Return true when votes form a strict majority of total replicas without 61-bit multiply overflow.
func raftMajority(votes int64, total int64) bool {
	return ((total > 0) && (votes > alWrap(alDiv(total, 2))))
}

// Compare candidate and voter log tails using Raft's term-first ordering.
func raftLogUpToDate(candidateTerm int64, candidateIndex int64, voterTerm int64, voterIndex int64) bool {
	return ((candidateTerm > voterTerm) ||
		((candidateTerm == voterTerm) && (candidateIndex >= voterIndex)))
}

// Return the term at an absolute index honoring the snapshot boundary, or -1 when absent.
func raftTermAt(st RaftNodeState, index int64) int64 {
	snap := raftnodestateSnapshotIndex(st)
	if (index < snap) {
		return -1
	} else if (index == snap) {
		return raftnodestateSnapshotTerm(st)
	} else if (index > raftnodestateLastIndex(st)) {
		return -1
	} else if (index == raftnodestateLastIndex(st)) {
		return raftnodestateLastTerm(st)
	} else {
		entry := alMapGetOr(raftnodestateLog(st), index, nil)
		if (entry == nil) {
			return -1
		} else {
			return raftlogentryTerm(entry)
		}
	}
}

// Count entries retained after the snapshot boundary.
func raftLogLength(st RaftNodeState) int64 {
	return alWrap((raftnodestateLastIndex(st) - raftnodestateSnapshotIndex(st)))
}

// Collect retained entries with indices in [from, to] into a chronological list (wrap-safe).
// local
func logRange(m map[int64]RaftLogEntry, from int64, to int64, acc []RaftLogEntry) []RaftLogEntry {
	if (to < from) {
		return acc
	} else {
		e := alMapGetOr(m, to, nil)
		acc1 := func() any { if (e == nil) { return acc }; return alCons(e, acc) }()
		if (to == from) {
			return acc1
		} else {
			return logRange(m, from, alWrap((to - 1)), acc1)
		}
	}
}

// Return every retained entry of a replica as a chronological list (tests and inspection).
func raftLogEntries(st RaftNodeState) []RaftLogEntry {
	snap := raftnodestateSnapshotIndex(st)
	last := raftnodestateLastIndex(st)
	if (last <= snap) {
		return nil
	} else {
		return logRange(raftnodestateLog(st), alWrap((snap + 1)), last, nil)
	}
}

// Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1).
// local
func logCopyRange(src map[int64]RaftLogEntry, from int64, to int64, acc map[int64]RaftLogEntry) map[int64]RaftLogEntry {
	if (from > to) {
		return acc
	} else {
		acc1 := func() any { if alHas(src, from) { return alPut(acc, from, src[from]) }; return acc }()
		if (from == to) {
			return acc1
		} else {
			return logCopyRange(src, alWrap((from + 1)), to, acc1)
		}
	}
}

// Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1).
// local
func logDropRange(m map[int64]RaftLogEntry, from int64, to int64) map[int64]RaftLogEntry {
	if (from > to) {
		return m
	} else {
		m1 := func() any { if alHas(m, from) { return alDel(m, from) }; return m }()
		if (from == to) {
			return m1
		} else {
			return logDropRange(m1, alWrap((from + 1)), to)
		}
	}
}

// Change the indexed log and its cached tail together, allocating just one state record.
// local
func stWithLogTail(st RaftNodeState, log map[int64]RaftLogEntry, idx int64, term int64) RaftNodeState {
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
		raftnodestateAlive(st),
	)
}

// Append one entry at last-index + 1 in O(log n), updating the cached tail index and term.
// local
func stAppend(st RaftNodeState, e RaftLogEntry) RaftNodeState {
	idx := raftlogentryIndex(e)
	return stWithLogTail(st, alPut(raftnodestateLog(st), idx, e), idx, raftlogentryTerm(e))
}

// Drop every entry after keep-index (conflict truncation), recomputing the cached tail.
// local
func stTruncateAfter(st RaftNodeState, keepIndex int64) RaftNodeState {
	return stWithLogTail(
		st,
		logDropRange(raftnodestateLog(st), alWrap((keepIndex + 1)), raftnodestateLastIndex(st)),
		keepIndex,
		raftTermAt(st, keepIndex),
	)
}

// Insert chronological entries into an indexed log map.
// local
func logIndexList(entries []RaftLogEntry, acc map[int64]RaftLogEntry) map[int64]RaftLogEntry {
	if (entries == nil) {
		return acc
	} else {
		return logIndexList(alTail(entries), alPut(acc, raftlogentryIndex(alHead(entries)), alHead(entries)))
	}
}

// Return the last entry of a chronological list, or nil when empty.
// local
func listLastEntry(entries []RaftLogEntry) *RaftLogEntry {
	if (entries == nil) {
		return nil
	} else if (alTail(entries) == nil) {
		return alSliceHeadOpt(entries)
	} else {
		return listLastEntry(alTail(entries))
	}
}

// Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles.
func raftRoleOf(role AlSym) RaftRole {
	__xar_case_k := role
	switch __xar_case_k {
	case alSym("follower"):
		return alSym("follower")
	case alSym("candidate"):
		return alSym("candidate")
	case alSym("leader"):
		return alSym("leader")
	default:
		panic(alCat("raft: unknown role: ", alStr(role)))
	}
}

// Build a replica from a chronological entry list and validate the caller's role symbol.
func raftMakeNode(id int64, term int64, role0 AlSym, votedFor *int64, entries []RaftLogEntry, commitIndex int64, snapIdx int64, snapTerm int64) RaftNodeState {
	role := raftRoleOf(role0)
	last := listLastEntry(entries)
	lastIndex := func() any { if (last == nil) { return snapIdx }; return raftlogentryIndex(last) }()
	lastTerm := func() any { if (last == nil) { return snapTerm }; return raftlogentryTerm(last) }()
	return makeRaftnodestate(
		id,
		term,
		role,
		votedFor,
		logIndexList(entries, map[any]any{}),
		lastIndex,
		lastTerm,
		commitIndex,
		snapIdx,
		snapIdx,
		snapTerm,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		true,
	)
}

// Update term, step down to follower, and clear voted-for when rpc-term exceeds current term.
// local
func stepDownIfHigher(st RaftNodeState, rpcTerm int64) RaftNodeState {
	if (rpcTerm > raftnodestateTerm(st)) {
		return setSt(
			st,
			raftnodestateWithTerm(rpcTerm),
			raftnodestateWithRole(alSym("follower")),
			raftnodestateWithVotedFor(nil),
		)
	} else {
		return st
	}
}

// Transition a replica to follower in its current term without clearing voted-for.
// local
func becomeFollower(st RaftNodeState) RaftNodeState {
	if alEq(raftnodestateRole(st), alSym("follower")) {
		return st
	} else {
		return raftnodestateWithRole(st, alSym("follower"))
	}
}

// Apply one replicated key/value command atomically, returning updated map and CAS status.
// local
func applyCommandRes(kv map[string]string, cmd RaftCommand) struct{ Head map[string]string; Tail bool } {
	tag := alAt(cmd, 0)
	key := alAt(cmd, 1)
	if alEq(tag, alSym("put")) {
		return struct{ Head map[string]string; Tail bool }{Head: alPut(kv, key, alAt(cmd, 2)), Tail: true}
	} else if alEq(tag, alSym("del")) {
		return struct{ Head map[string]string; Tail bool }{Head: func() any { if alHas(kv, key) { return alDel(kv, key) }; return kv }(), Tail: true}
	} else if alEq(tag, alSym("cas")) {
		if (alHas(kv, key) && alEqual(kv[key], alAt(cmd, 2))) {
			return struct{ Head map[string]string; Tail bool }{Head: alPut(kv, key, alAt(cmd, 3)), Tail: true}
		} else {
			return struct{ Head map[string]string; Tail bool }{Head: kv, Tail: nil}
		}
	} else {
		return struct{ Head map[string]string; Tail bool }{Head: kv, Tail: true}
	}
}

// Advance the application cursor and its KV image in one state allocation.
// local
func stWithApplied(st RaftNodeState, idx int64, kv map[string]string) RaftNodeState {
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
		raftnodestateAlive(st),
	)
}

// Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed.
// local
func applyCollect(st RaftNodeState, collect bool, results []struct{ Head int64; Tail bool }) struct{ Head RaftNodeState; Tail []struct{ Head int64; Tail bool } } {
	idx := alWrap((raftnodestateLastApplied(st) + 1))
	e := func() any { if (idx <= raftnodestateCommitIndex(st)) { return alGet(raftnodestateLog(st), idx) }; return nil }()
	if (e == nil) {
		return struct{ Head RaftNodeState; Tail []struct{ Head int64; Tail bool } }{Head: st, Tail: results}
	} else {
		res := applyCommandRes(raftnodestateKv(st), raftlogentryCmd(e))
		return applyCollect(
			stWithApplied(st, idx, alHead(res)),
			collect,
			func() any { if alTruthy(collect) { return alCons(alCons(idx, alTail(res)), results) }; return results }(),
		)
	}
}

// Advance last-applied up to commit-index, applying newly committed entries to kv.
func raftApplyCommitted(st RaftNodeState) RaftNodeState {
	return alHead(applyCollect(st, nil, nil))
}

// Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules.
func raftRequestVote(st RaftNodeState, candidate int64, term int64, lastTerm int64, lastIndex int64) struct{ Head RaftNodeState; Tail bool } {
	if ((term < raftnodestateTerm(st)) ||
		(term < 0) ||
		(term >= 1152921504606846974) ||
		(candidate < 0) ||
		(lastTerm < 0) ||
		(lastTerm > term) ||
		(lastIndex < 0) ||
		(lastIndex >= 1152921504606846974)) {
		return struct{ Head RaftNodeState; Tail bool }{Head: st, Tail: nil}
	} else {
		st1 := stepDownIfHigher(st, term)
		vf := raftnodestateVotedFor(st1)
		voteOk := ((vf == nil) || (vf == candidate))
		logOk := raftLogUpToDate(lastTerm, lastIndex, raftnodestateLastTerm(st1), raftnodestateLastIndex(st1))
		grant := alAnd(voteOk, func() any { return logOk })
		if alTruthy(grant) {
			voted := raftnodestateWithVotedFor(st1, candidate)
			return struct{ Head RaftNodeState; Tail bool }{Head: func() any { if (candidate == raftnodestateId(st1)) { return voted }; return becomeFollower(voted) }(), Tail: true}
		} else {
			return struct{ Head RaftNodeState; Tail bool }{Head: st1, Tail: nil}
		}
	}
}

// Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote.
func raftHandleVoteReply(st RaftNodeState, replyTerm int64, granted bool) struct{ Head RaftNodeState; Tail bool } {
	if (replyTerm >= 1152921504606846974) {
		return struct{ Head RaftNodeState; Tail bool }{Head: st, Tail: nil}
	} else if (replyTerm > raftnodestateTerm(st)) {
		return struct{ Head RaftNodeState; Tail bool }{Head: stepDownIfHigher(st, replyTerm), Tail: nil}
	} else {
		return struct{ Head RaftNodeState; Tail bool }{Head: st, Tail: alAnd(
			granted,
			func() any {
				return (alEq(raftnodestateRole(st), alSym("candidate")) && (replyTerm == raftnodestateTerm(st)))
			},
		)}
	}
}

// Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe).
func raftClientAppend(st RaftNodeState, cmd RaftCommand) RaftNodeState {
	if (raftnodestateLastIndex(st) >= 1152921504606846973) {
		return st
	} else {
		idx := alWrap((raftnodestateLastIndex(st) + 1))
		id := raftnodestateId(st)
		st1 := stAppend(st, makeRaftlogentry(raftnodestateTerm(st), idx, cmd))
		return raftnodestateWithMatchIndex(
			raftnodestateWithNextIndex(st1, alPut(raftnodestateNextIndex(st1), id, alWrap((idx + 1)))),
			alPut(raftnodestateMatchIndex(st1), id, idx),
		)
	}
}

// Promote a candidate: reset peer progress and append the current-term no-op entry so the
// new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
func raftBecomeLeader(st RaftNodeState, n int64) RaftNodeState {
	return becomeLeaderVoters(st, rs.votersInit(n))
}

// Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
// or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
// local
func mergeContiguous(st RaftNodeState, entries []RaftLogEntry, expectedIndex int64, rpcTerm int64, prevTerm int64) *struct{ Head RaftNodeState; Tail int64 } {
	if (entries == nil) {
		return alCons(st, alWrap((expectedIndex - 1)))
	} else {
		e := alHead(entries)
		i := raftlogentryIndex(e)
		et := raftlogentryTerm(e)
		if ((!(i == expectedIndex)) || (et < 0) || (expectedIndex >= 1152921504606846974)) {
			return nil
		} else {
			snap := raftnodestateSnapshotIndex(st)
			last := raftnodestateLastIndex(st)
			nextExp := alWrap((expectedIndex + 1))
			if (i < snap) {
				return mergeContiguous(st, alTail(entries), nextExp, rpcTerm, prevTerm)
			} else if ((et > rpcTerm) || (et < prevTerm)) {
				return nil
			} else if (i == snap) {
				if (et == raftnodestateSnapshotTerm(st)) {
					return mergeContiguous(st, alTail(entries), nextExp, rpcTerm, et)
				} else {
					panic("non-exhaustive")
				}
			} else if (i > alWrap((last + 1))) {
				return nil
			} else if (i == alWrap((last + 1))) {
				return mergeContiguous(stAppend(st, e), alTail(entries), nextExp, rpcTerm, et)
			} else if (raftTermAt(st, i) == et) {
				return mergeContiguous(st, alTail(entries), nextExp, rpcTerm, et)
			} else if (i <= raftnodestateCommitIndex(st)) {
				return nil
			} else {
				return mergeContiguous(
					stAppend(stTruncateAfter(st, alWrap((i - 1))), e),
					alTail(entries),
					nextExp,
					rpcTerm,
					et,
				)
			}
		}
	}
}

// Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
// truncation, and a monotonic commit-index bounded by the last new entry, then apply.
func raftAppendEntries(st RaftNodeState, term int64, prevIndex int64, prevTerm int64, entries []RaftLogEntry, leaderCommit int64) struct{ Head RaftNodeState; Tail bool } {
	if ((term < raftnodestateTerm(st)) || (term >= 1152921504606846974)) {
		return struct{ Head RaftNodeState; Tail bool }{Head: st, Tail: nil}
	} else {
		st1 := becomeFollower(stepDownIfHigher(st, term))
		if ((prevIndex < 0) ||
			(prevIndex >= 1152921504606846974) ||
			(prevTerm < 0) ||
			(prevTerm > term) ||
			(prevIndex > raftnodestateLastIndex(st1))) {
			return struct{ Head RaftNodeState; Tail bool }{Head: st1, Tail: nil}
		} else if ((prevIndex >= raftnodestateSnapshotIndex(st1)) && (!(raftTermAt(st1, prevIndex) == prevTerm))) {
			return struct{ Head RaftNodeState; Tail bool }{Head: st1, Tail: nil}
		} else {
			res := mergeContiguous(st1, entries, alWrap((prevIndex + 1)), term, prevTerm)
			if (res == nil) {
				return struct{ Head RaftNodeState; Tail bool }{Head: st1, Tail: nil}
			} else {
				merged := alHead(res)
				lastNew := alTail(res)
				oldCommit := raftnodestateCommitIndex(merged)
				cand := func() any { if (leaderCommit < lastNew) { return leaderCommit }; return lastNew }()
				newCommit := func() any { if (cand > oldCommit) { return cand }; return oldCommit }()
				st2 := func() any { if (newCommit > oldCommit) { return raftnodestateWithCommitIndex(merged, newCommit) }; return merged }()
				return struct{ Head RaftNodeState; Tail bool }{Head: func() any { if (newCommit > raftnodestateLastApplied(st2)) { return raftApplyCommitted(st2) }; return st2 }(), Tail: true}
			}
		}
	}
}

// Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries.
func raftAdvanceCommit(st RaftNodeState, n int64) RaftNodeState {
	return raftApplyCommitted(advanceCommitVoters(st, rs.votersInit(n), raftnodestateLastIndex(st)))
}

// Handle AppendEntriesReply on a leader and apply any newly committed entries.
func raftHandleAppendReply(st RaftNodeState, peer int64, replyTerm int64, success bool, matchIdx int64, clusterSize int64) RaftNodeState {
	return raftApplyCommitted(appendReplyVoters(st, peer, replyTerm, success, matchIdx, rs.votersInit(clusterSize)))
}

// Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
// retain the log suffix only when the snapshot's last entry matches the local log.
func raftInstallSnapshot(st RaftNodeState, term int64, lastIncludedIndex int64, lastIncludedTerm int64, snapKv map[string]string) struct{ Head RaftNodeState; Tail bool } {
	if ((term < raftnodestateTerm(st)) ||
		(term >= 1152921504606846974) ||
		(lastIncludedIndex <= 0) ||
		(lastIncludedIndex >= 1152921504606846974) ||
		(lastIncludedTerm < 0) ||
		(lastIncludedTerm > term)) {
		return struct{ Head RaftNodeState; Tail bool }{Head: st, Tail: nil}
	} else {
		st1 := becomeFollower(stepDownIfHigher(st, term))
		if ((lastIncludedIndex <= raftnodestateCommitIndex(st1)) ||
			(lastIncludedIndex <= raftnodestateSnapshotIndex(st1))) {
			return struct{ Head RaftNodeState; Tail bool }{Head: st1, Tail: true}
		} else {
			sameEntry := (raftTermAt(st1, lastIncludedIndex) == lastIncludedTerm)
			newLog := func() any {
				if alTruthy(sameEntry) {
					if (lastIncludedIndex == raftnodestateLastIndex(st1)) {
						return map[any]any{}
					} else {
						return logDropRange(
							raftnodestateLog(st1),
							alWrap((raftnodestateSnapshotIndex(st1) + 1)),
							lastIncludedIndex,
						)
					}
				} else {
					return map[any]any{}
				}
			}()
			lastIndex := func() any { if alTruthy(sameEntry) { return raftnodestateLastIndex(st1) }; return lastIncludedIndex }()
			lastTerm := func() any { if alTruthy(sameEntry) { return raftnodestateLastTerm(st1) }; return lastIncludedTerm }()
			return struct{ Head RaftNodeState; Tail bool }{Head: makeRaftnodestate(
				raftnodestateId(st1),
				raftnodestateTerm(st1),
				alSym("follower"),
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
				raftnodestateAlive(st1),
			), Tail: true}
		}
	}
}

// Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits.
func raftHandleSnapshotReply(st RaftNodeState, peer int64, replyTerm int64, success bool, snapIndex int64, clusterSize int64) RaftNodeState {
	return raftApplyCommitted(snapshotReplyVoters(st, peer, replyTerm, success, snapIndex, rs.votersInit(clusterSize)))
}

// Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
// O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
func raftCompactLog(st RaftNodeState) RaftNodeState {
	st1 := func() any { if (raftnodestateCommitIndex(st) > raftnodestateLastApplied(st)) { return raftApplyCommitted(st) }; return st }()
	idx := raftnodestateLastApplied(st1)
	snap := raftnodestateSnapshotIndex(st1)
	tm := raftTermAt(st1, idx)
	if ((idx <= snap) || (tm < 0)) {
		return st1
	} else {
		last := raftnodestateLastIndex(st1)
		newLog := func() any {
			if (idx == last) {
				return map[any]any{}
			} else if (alWrap((last - idx)) < alWrap((idx - snap))) {
				return logCopyRange(raftnodestateLog(st1), alWrap((idx + 1)), last, map[any]any{})
			} else {
				return logDropRange(raftnodestateLog(st1), alWrap((snap + 1)), idx)
			}
		}()
		return raftnodestateWithSnapshotKv(
			raftnodestateWithSnapshotTerm(
				raftnodestateWithSnapshotIndex(raftnodestateWithLog(st1, newLog), idx),
				tm,
			),
			raftnodestateKv(st1),
		)
	}
}

// ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
// from its current term, so its commit-index covers every previously committed write.
func raftReadReady(st RaftNodeState) bool {
	return (alEq(raftnodestateRole(st), alSym("leader")) &&
		(raftTermAt(st, raftnodestateCommitIndex(st)) == raftnodestateTerm(st)))
}

// True when command cmd is a Raft §6 membership configuration entry.
// local
func configCmdP(cmd RaftCommand) bool {
	tag := alAt(cmd, 0)
	return (alEq(tag, alSym("cfg-add")) || alEq(tag, alSym("cfg-rem")))
}

// Apply one config entry to voter list vs.
// local
func applyCfgCmd(vs []int64, cmd RaftCommand) []int64 {
	tag := alAt(cmd, 0)
	nid := rs.parseNodeId(alAt(cmd, 1))
	if (nid < 0) {
		return vs
	} else if alEq(tag, alSym("cfg-add")) {
		return rs.votersAdd(vs, nid)
	} else if alEq(tag, alSym("cfg-rem")) {
		return rs.votersRem(vs, nid)
	} else {
		return vs
	}
}

// Replay configuration changes in chronological order, retaining the latest config index.
// local
func replayConfig(es []RaftLogEntry, vs []int64, cidx int64) struct{ Head []int64; Tail int64 } {
	if (es == nil) {
		return struct{ Head []int64; Tail int64 }{Head: vs, Tail: cidx}
	} else {
		e := alHead(es)
		cmd := raftlogentryCmd(e)
		if alTruthy(configCmdP(cmd)) {
			return replayConfig(alTail(es), applyCfgCmd(vs, cmd), raftlogentryIndex(e))
		} else {
			return replayConfig(alTail(es), vs, cidx)
		}
	}
}

// Recompute active voters and latest config index from snapshot voters and retained log.
// local
func recomputeConfig(snapVoters []int64, st RaftNodeState) struct{ Head []int64; Tail int64 } {
	return replayConfig(raftLogEntries(st), snapVoters, 0)
}

// Convert RaftLogEntry list into WalEntry list for disk persistence.
// local
func entriesToWal(es []RaftLogEntry, acc []rs.Walentry) []rs.Walentry {
	if (es == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		c := raftlogentryCmd(e)
		return entriesToWal(
			alTail(es),
			alCons(rs.makeWalentry(
				raftlogentryTerm(e),
				raftlogentryIndex(e),
				alAt(c, 0),
				alAt(c, 1),
				alAt(c, 2),
				alAt(c, 3),
			), acc),
		)
	}
}

// Convert recovered WalEntry list into RaftLogEntry list.
// local
func walToEntries(es []rs.Walentry, acc []RaftLogEntry) []RaftLogEntry {
	if (es == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		return walToEntries(
			alTail(es),
			alCons(makeRaftlogentry(
				rs.walentryTerm(e),
				rs.walentryIndex(e),
				[]any{rs.walentryTag(e), rs.walentryKey(e), rs.walentryV1(e), rs.walentryV2(e)},
			), acc),
		)
	}
}

// One-shot proxy awaiting one RaftStoreReply and delivering it to a replica actor mailbox.
// local
// !caps: !actors
func storeAwaitForward(back AlPid[RaftNodeMsg], tok int64) AlSym {
	rep := func() any {
		__xar_msg := alRecvTimeout(10000) // recv-match
		if __xar_msg == nil {
			return rs.storeack(nil, "store timeout")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			r := __xar_m
			_ = r
			return r
		}
	}()
	send(back, NodeStoreDone{Tok: tok, Rep: rep})
	return alSym("done")
}

// One-shot proxy for StoreInitNode.
// local
// !caps: !actors
func proxyInit(store AlPid[rs.Raftstoremsg], nid int64, vs []int64, back AlPid[RaftNodeMsg], tok int64) AlSym {
	send(store, rs.storeinitnode(nid, vs, self()))
	return storeAwaitForward(back, tok)
}

// One-shot proxy for StoreSaveMeta.
// local
// !caps: !actors
func proxyMeta(store AlPid[rs.Raftstoremsg], nid int64, term int64, vf *int64, vs []int64, baseVs []int64, back AlPid[RaftNodeMsg], tok int64) AlSym {
	send(store, rs.storesavemeta(nid, term, vf, vs, baseVs, self()))
	return storeAwaitForward(back, tok)
}

// One-shot proxy for StoreAppend.
// local
// !caps: !actors
func proxyAppend(store AlPid[rs.Raftstoremsg], nid int64, es []rs.Walentry, back AlPid[RaftNodeMsg], tok int64) AlSym {
	send(store, rs.storeappend(nid, es, self()))
	return storeAwaitForward(back, tok)
}

// One-shot proxy for StoreTruncate.
// local
// !caps: !actors
func proxyTrunc(store AlPid[rs.Raftstoremsg], nid int64, keep int64, back AlPid[RaftNodeMsg], tok int64) AlSym {
	send(store, rs.storetruncate(nid, keep, self()))
	return storeAwaitForward(back, tok)
}

// One-shot proxy for StoreSaveSnap.
// local
// !caps: !actors
func proxySnap(store AlPid[rs.Raftstoremsg], nid int64, term int64, vf *int64, vs []int64, sidx int64, sterm int64, svs []int64, skv map[string]string, rem []rs.Walentry, back AlPid[RaftNodeMsg], tok int64) AlSym {
	send(store, rs.storesavesnap(nid, term, vf, vs, sidx, sterm, svs, skv, rem, self()))
	return storeAwaitForward(back, tok)
}

// One-shot proxy for StoreCloseNode.
// local
// !caps: !actors
func proxyClose(store AlPid[rs.Raftstoremsg], nid int64, back AlPid[RaftNodeMsg], tok int64) AlSym {
	send(store, rs.storeclosenode(nid, self()))
	return storeAwaitForward(back, tok)
}

// One-shot proxy for StoreShutdown used by the router on cluster stop.
// local
// !caps: !actors
func proxyShutdown(store AlPid[rs.Raftstoremsg], back AlPid[RaftRouterMsg], tok int64) AlSym {
	send(store, rs.storeshutdown(self()))
	ok := func() any {
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if false {
				return b
			}
			return nil
		}
	}()
	send(back, RouterStoreDone{Tok: tok, Ok: ok})
	return alSym("done")
}

// Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
// so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
// local
// !caps: !actors
func drainStaleTicks(rem int64) bool {
	if (rem <= 0) {
		return true
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return true
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(NodeTick); ok {
				return drainStaleTicks(alWrap((rem - 1)))
			}
			panic("non-exhaustive")
		}
	}
}

// Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages.
// local
// !caps: !actors
func awaitNodeStore(tok int64) rs.Raftstorereply {
	rep := func() any {
		__xar_msg := alRecvTimeout(10000) // recv-match
		if __xar_msg == nil {
			return rs.storeack(nil, "store reply timeout")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(NodeStoreDone); ok {
				t0 := __xar_v.Tok
				_ = t0
				rep := __xar_v.Rep
				_ = rep
				if (t0 == tok) {
					return rep
				}
			}
			return nil
		}
	}()
	drainStaleTicks(256)
	return rep
}

// Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout).
// local
func storeAckOk(rep rs.Raftstorereply) bool {
	_ = rep
	if false {
		return ok
	}
	return nil
}

// Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok).
// local
// !caps: !actors
func persistMeta(rt RaftNodeRt) struct{ Head RaftNodeRt; Tail bool } {
	store := raftnodertStore(rt)
	if (store == nil) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt, Tail: true}
	} else {
		st := raftnodertSt(rt)
		tok := alWrap((raftnodertStoreSeq(rt) + 1))
		spawn(
			proxyMeta,
			[]any{
				store,
				raftnodestateId(st),
				raftnodestateTerm(st),
				raftnodestateVotedFor(st),
				raftnodertVoters(rt),
				raftnodertSnapVoters(rt),
				self(),
				tok,
			},
		)
		return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(rt, tok), Tail: storeAckOk(awaitNodeStore(tok))}
	}
}

// Persist appended log entries synchronously; returns (cons rt ok).
// local
// !caps: !actors
func persistAppend(rt RaftNodeRt, es []RaftLogEntry) struct{ Head RaftNodeRt; Tail bool } {
	store := raftnodertStore(rt)
	if ((store == nil) || (es == nil)) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt, Tail: true}
	} else {
		tok := alWrap((raftnodertStoreSeq(rt) + 1))
		spawn(
			proxyAppend,
			[]any{store, raftnodestateId(raftnodertSt(rt)), entriesToWal(es, nil), self(), tok},
		)
		return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(rt, tok), Tail: storeAckOk(awaitNodeStore(tok))}
	}
}

// Persist a conflict truncation record synchronously; returns (cons rt ok).
// local
// !caps: !actors
func persistTruncate(rt RaftNodeRt, keepIdx int64) struct{ Head RaftNodeRt; Tail bool } {
	store := raftnodertStore(rt)
	if (store == nil) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt, Tail: true}
	} else {
		tok := alWrap((raftnodertStoreSeq(rt) + 1))
		spawn(proxyTrunc, []any{store, raftnodestateId(raftnodertSt(rt)), keepIdx, self(), tok})
		return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(rt, tok), Tail: storeAckOk(awaitNodeStore(tok))}
	}
}

// Persist snapshot + compacted WAL atomically; returns (cons rt ok).
// local
// !caps: !actors
func persistSnap(rt RaftNodeRt) struct{ Head RaftNodeRt; Tail bool } {
	store := raftnodertStore(rt)
	if (store == nil) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt, Tail: true}
	} else {
		st := raftnodertSt(rt)
		tok := alWrap((raftnodertStoreSeq(rt) + 1))
		rem := entriesToWal(raftLogEntries(st), nil)
		spawn(
			proxySnap,
			[]any{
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
				tok,
			},
		)
		return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(rt, tok), Tail: storeAckOk(awaitNodeStore(tok))}
	}
}

// Close a replica's WAL descriptor cleanly on crash simulation.
// local
// !caps: !actors
func persistClose(rt RaftNodeRt) RaftNodeRt {
	store := raftnodertStore(rt)
	if (store == nil) {
		return rt
	} else {
		tok := alWrap((raftnodertStoreSeq(rt) + 1))
		spawn(proxyClose, []any{store, raftnodestateId(raftnodertSt(rt)), self(), tok})
		awaitNodeStore(tok)
		return raftnodertWithStoreSeq(rt, tok)
	}
}

// Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base.
// local
// !caps: !actors
func persistRecover(rt RaftNodeRt) struct{ Head RaftNodeRt; Tail bool } {
	store := raftnodertStore(rt)
	if (store == nil) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt, Tail: true}
	} else {
		st0 := raftnodertSt(rt)
		nid := raftnodestateId(st0)
		tok := alWrap((raftnodertStoreSeq(rt) + 1))
		rt0 := raftnodertWithStoreSeq(rt, tok)
		spawn(proxyInit, []any{store, nid, raftnodertSnapVoters(rt0), self(), tok})
		_ = awaitNodeStore(tok)
		if false {
			entries := walToEntries(rs.raftrecoveredEntries(rec), nil)
			sidx := rs.raftrecoveredSnapIndex(rec)
			sterm := rs.raftrecoveredSnapTerm(rec)
			skv := rs.raftrecoveredSnapKv(rec)
			svs := rs.raftrecoveredSnapVoters(rec)
			last := listLastEntry(entries)
			lidx := func() any { if (last == nil) { return sidx }; return raftlogentryIndex(last) }()
			lterm := func() any { if (last == nil) { return sterm }; return raftlogentryTerm(last) }()
			st1 := makeRaftnodestate(
				nid,
				rs.raftrecoveredTerm(rec),
				alSym("follower"),
				rs.raftrecoveredVotedFor(rec),
				logIndexList(entries, map[any]any{}),
				lidx,
				lterm,
				sidx,
				sidx,
				sidx,
				sterm,
				skv,
				skv,
				map[any]any{},
				map[any]any{},
				true,
			)
			cfg := recomputeConfig(svs, st1)
			vs := func() any { if (alHead(cfg) == nil) { return rs.raftrecoveredVoters(rec) }; return alHead(cfg) }()
			rt1 := setSt(
				rt0,
				raftnodertWithSt(st1),
				raftnodertWithVoters(vs),
				raftnodertWithSnapVoters(svs),
				raftnodertWithConfigIndex(alTail(cfg)),
				raftnodertWithN(alLen(vs)),
			)
			return struct{ Head RaftNodeRt; Tail bool }{Head: rt1, Tail: true}
		}
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt0, Tail: nil}
	}
}

// Count voters in vs whose match-index is at least idx (leader counts itself only if in vs).
// local
func countReplicatedVoters(vs []int64, idx int64, leaderId int64, leaderLast int64, matchMap map[int64]int64, acc int64) int64 {
	if (vs == nil) {
		return acc
	} else {
		id := alHead(vs)
		mi := func() any { if (id == leaderId) { return leaderLast }; return alMapGetOr(matchMap, id, 0) }()
		return countReplicatedVoters(
			alTail(vs),
			idx,
			leaderId,
			leaderLast,
			matchMap,
			func() any { if (mi >= idx) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Scan current-term entries downward from start-idx for the highest majority-replicated index over vs.
// local
func findFigure8CommitVoters(st RaftNodeState, vs []int64, curTerm int64, curCommit int64, idx int64) int64 {
	if (idx <= curCommit) {
		return curCommit
	} else if (!(raftTermAt(st, idx) == curTerm)) {
		return curCommit
	} else if alTruthy(raftMajority(
		countReplicatedVoters(
			vs,
			idx,
			raftnodestateId(st),
			raftnodestateLastIndex(st),
			raftnodestateMatchIndex(st),
			0,
		),
		alLen(vs),
	)) {
		return idx
	} else {
		return findFigure8CommitVoters(st, vs, curTerm, curCommit, alWrap((idx - 1)))
	}
}

// Raise a leader's commit-index under Figure 8 using dynamic voter set vs.
// local
func advanceCommitVoters(st RaftNodeState, vs []int64, startIdx int64) RaftNodeState {
	curCommit := raftnodestateCommitIndex(st)
	if ((!(alEq(raftnodestateRole(st), alSym("leader")))) || (startIdx <= curCommit)) {
		return st
	} else {
		best := findFigure8CommitVoters(st, vs, raftnodestateTerm(st), curCommit, startIdx)
		if (best > curCommit) {
			return raftnodestateWithCommitIndex(st, best)
		} else {
			return st
		}
	}
}

// Initialize leader next-index and match-index maps for every voter in vs.
// local
func initLeaderMapsVoters(vs []int64, nextVal int64, ni map[int64]int64, mi map[int64]int64) struct{ Head map[int64]int64; Tail map[int64]int64 } {
	if (vs == nil) {
		return struct{ Head map[int64]int64; Tail map[int64]int64 }{Head: ni, Tail: mi}
	} else {
		return initLeaderMapsVoters(
			alTail(vs),
			nextVal,
			alPut(ni, alHead(vs), nextVal),
			alPut(mi, alHead(vs), 0),
		)
	}
}

// Promote candidate to leader over dynamic voter set vs and append current-term no-op.
// local
func becomeLeaderVoters(st RaftNodeState, vs []int64) RaftNodeState {
	maps := initLeaderMapsVoters(vs, alWrap((raftnodestateLastIndex(st) + 1)), map[any]any{}, map[any]any{})
	st1 := raftnodestateWithMatchIndex(
		raftnodestateWithNextIndex(raftnodestateWithRole(st, alSym("leader")), alHead(maps)),
		alTail(maps),
	)
	return raftClientAppend(st1, []any{alSym("noop"), "", "", ""})
}

// AppendEntriesReply core using dynamic voter set vs.
// local
func appendReplyVoters(st RaftNodeState, peer int64, replyTerm int64, success bool, matchIdx int64, vs []int64) RaftNodeState {
	if (replyTerm >= 1152921504606846974) {
		return st
	} else if (replyTerm > raftnodestateTerm(st)) {
		return stepDownIfHigher(st, replyTerm)
	} else if ((!(alEq(raftnodestateRole(st), alSym("leader")))) || (replyTerm < raftnodestateTerm(st))) {
		return st
	} else if alTruthy(success) {
		oldMatch := alMapGetOr(raftnodestateMatchIndex(st), peer, 0)
		newMatch := func() any { if (matchIdx > oldMatch) { return matchIdx }; return oldMatch }()
		capped := func() any { if (newMatch > raftnodestateLastIndex(st)) { return raftnodestateLastIndex(st) }; return newMatch }()
		st1 := raftnodestateWithMatchIndex(
			raftnodestateWithNextIndex(st, alPut(raftnodestateNextIndex(st), peer, alWrap((capped + 1)))),
			alPut(raftnodestateMatchIndex(st), peer, capped),
		)
		if ((capped > oldMatch) && (capped > raftnodestateCommitIndex(st1))) {
			return advanceCommitVoters(st1, vs, capped)
		} else {
			return st1
		}
	} else {
		oldNext := alMapGetOr(raftnodestateNextIndex(st), peer, alWrap((raftnodestateLastIndex(st) + 1)))
		floor := alWrap((alMapGetOr(raftnodestateMatchIndex(st), peer, 0) + 1))
		hinted := func() any {
			if (matchIdx < 0) {
				return 1
			} else if (matchIdx >= 1152921504606846974) {
				return 1152921504606846975
			} else {
				return alWrap((matchIdx + 1))
			}
		}()
		dec := func() any { if (hinted < alWrap((oldNext - 1))) { return hinted }; return alWrap((oldNext - 1)) }()
		next := func() any { if (dec > floor) { return dec }; return floor }()
		return raftnodestateWithNextIndex(
			st,
			alPut(raftnodestateNextIndex(st), peer, func() any { if (next > 1) { return next }; return 1 }()),
		)
	}
}

// InstallSnapshotReply core using dynamic voter set vs.
// local
func snapshotReplyVoters(st RaftNodeState, peer int64, replyTerm int64, success bool, snapIndex int64, vs []int64) RaftNodeState {
	if (replyTerm >= 1152921504606846974) {
		return st
	} else if (replyTerm > raftnodestateTerm(st)) {
		return stepDownIfHigher(st, replyTerm)
	} else if ((!(alEq(raftnodestateRole(st), alSym("leader")))) ||
		(replyTerm < raftnodestateTerm(st)) ||
		(!alTruthy(success))) {
		return st
	} else {
		oldMatch := alMapGetOr(raftnodestateMatchIndex(st), peer, 0)
		lastIdx := raftnodestateLastIndex(st)
		rawMatch := func() any { if (snapIndex > oldMatch) { return snapIndex }; return oldMatch }()
		capped := func() any { if (rawMatch < lastIdx) { return rawMatch }; return lastIdx }()
		st1 := raftnodestateWithMatchIndex(
			raftnodestateWithNextIndex(st, alPut(raftnodestateNextIndex(st), peer, alWrap((capped + 1)))),
			alPut(raftnodestateMatchIndex(st), peer, capped),
		)
		if ((capped > oldMatch) && (capped > raftnodestateCommitIndex(st1))) {
			return advanceCommitVoters(st1, vs, capped)
		} else {
			return st1
		}
	}
}

// Count votes granted by members of vs.
// local
func countVotesVoters(vs []int64, votes map[int64]bool, acc int64) int64 {
	if (vs == nil) {
		return acc
	} else {
		return countVotesVoters(
			alTail(vs),
			votes,
			func() any { if alTruthy(alMapGetOr(votes, alHead(vs), nil)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Build the initial follower state for one replica.
// local
func initialState(id int64) RaftNodeState {
	return makeRaftnodestate(
		id,
		0,
		alSym("follower"),
		nil,
		map[any]any{},
		0,
		0,
		0,
		0,
		0,
		0,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		true,
	)
}

// Send one peer RPC through the transport router.
// local
// !caps: !actors
func rtSend(rt RaftNodeRt, to int64, rpc RaftRpc) bool {
	send(raftnodertRouter(rt), RouterRpc{From: raftnodestateId(raftnodertSt(rt)), To: to, Rpc: rpc})
	return true
}

// Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer.
// local
func replicateRpc(rt RaftNodeRt, peer int64, round int64) RaftRpc {
	st := raftnodertSt(rt)
	last := raftnodestateLastIndex(st)
	rawNi := alMapGetOr(raftnodestateNextIndex(st), peer, alWrap((last + 1)))
	ni := func() any { if (rawNi > alWrap((last + 1))) { return alWrap((last + 1)) }; return rawNi }()
	snap := raftnodestateSnapshotIndex(st)
	if (ni <= snap) {
		return RpcSnapReq{Term: raftnodestateTerm(st), LastIndex: snap, LastTerm: raftnodestateSnapshotTerm(st), Kv: raftnodestateSnapshotKv(st), Voters: raftnodertSnapVoters(rt), Round: round}
	} else {
		prev := alWrap((ni - 1))
		hi := func() any { if (alWrap((last - prev)) > rw.maxBatch()) { return alWrap((prev + rw.maxBatch())) }; return last }()
		return RpcAppendReq{Term: raftnodestateTerm(st), PrevIndex: prev, PrevTerm: raftTermAt(st, prev), Entries: logRange(raftnodestateLog(st), ni, hi, nil), LeaderCommit: raftnodestateCommitIndex(st), Round: round}
	}
}

// Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
// their own replies or the next heartbeat instead of getting an overlapping batch per write.
// local
// !caps: !actors
func broadcastAppendFast(rt RaftNodeRt, peers []int64, fastNi int64, fastRpc RaftRpc, tailOnly bool) bool {
	if (peers == nil) {
		return true
	} else {
		peer := alHead(peers)
		st := raftnodertSt(rt)
		if (peer == raftnodestateId(st)) {
			return broadcastAppendFast(rt, alTail(peers), fastNi, fastRpc, tailOnly)
		} else {
			last := raftnodestateLastIndex(st)
			rawNi := alMapGetOr(raftnodestateNextIndex(st), peer, alWrap((last + 1)))
			ni := func() any { if (rawNi > alWrap((last + 1))) { return alWrap((last + 1)) }; return rawNi }()
			if (ni == fastNi) {
				rtSend(rt, peer, fastRpc)
			} else if alTruthy(tailOnly) {
				_ = true
			} else {
				rtSend(rt, peer, replicateRpc(rt, peer, raftnodertRound(rt)))
			}
			return broadcastAppendFast(rt, alTail(peers), fastNi, fastRpc, tailOnly)
		}
	}
}

// Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix.
// local
// !caps: !actors
func broadcastAppend(rt RaftNodeRt, tailOnly bool) bool {
	st := raftnodertSt(rt)
	last := raftnodestateLastIndex(st)
	snap := raftnodestateSnapshotIndex(st)
	round := raftnodertRound(rt)
	fastNi := func() any { if (last > snap) { return last }; return alWrap((last + 1)) }()
	fastRpc := func() any {
		if (last > snap) {
			prev := alWrap((last - 1))
			return RpcAppendReq{Term: raftnodestateTerm(st), PrevIndex: prev, PrevTerm: raftTermAt(st, prev), Entries: func() any {
				entry := alGet(raftnodestateLog(st), last)
				if (entry == nil) {
					return nil
				} else {
					return []any{entry}
				}
			}(), LeaderCommit: raftnodestateCommitIndex(st), Round: round}
		} else {
			return RpcAppendReq{Term: raftnodestateTerm(st), PrevIndex: last, PrevTerm: raftnodestateLastTerm(st), Entries: nil, LeaderCommit: raftnodestateCommitIndex(st), Round: round}
		}
	}()
	return broadcastAppendFast(rt, raftnodertVoters(rt), fastNi, fastRpc, tailOnly)
}

// Send RequestVote for the candidate's current term to every voter in peers (excluding self).
// local
// !caps: !actors
func broadcastVote(rt RaftNodeRt, peers []int64) bool {
	if (peers == nil) {
		return true
	} else {
		peer := alHead(peers)
		st := raftnodertSt(rt)
		if (peer == raftnodestateId(st)) {
			return broadcastVote(rt, alTail(peers))
		} else {
			rtSend(
				rt,
				peer,
				RpcVoteReq{Term: raftnodestateTerm(st), LastIndex: raftnodestateLastIndex(st), LastTerm: raftnodestateLastTerm(st)},
			)
			return broadcastVote(rt, alTail(peers))
		}
	}
}

// Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation).
// local
// !caps: !actors
func leaderRound(rt RaftNodeRt) RaftNodeRt {
	rt1 := raftnodertWithRound(rt, alWrap((raftnodertRound(rt) + 1)))
	broadcastAppend(rt1, nil)
	return rt1
}

// Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate.
// local
// !caps: !actors
func maybeWin(rt RaftNodeRt) RaftNodeRt {
	st := raftnodertSt(rt)
	vs := raftnodertVoters(rt)
	if (alEq(raftnodestateRole(st), alSym("candidate")) &&
		alTruthy(raftMajority(countVotesVoters(vs, raftnodertVotes(rt), 0), alLen(vs)))) {
		st1 := becomeLeaderVoters(st, vs)
		noopEntries := func() any { if (raftnodestateLastIndex(st1) > raftnodestateLastIndex(st)) { return []any{alGet(raftnodestateLog(st1), raftnodestateLastIndex(st1))} }; return nil }()
		rt1 := setSt(
			rt,
			raftnodertWithSt(st1),
			raftnodertWithLeaderHint(raftnodestateId(st)),
			raftnodertWithLeaderIdle(0),
			raftnodertWithAcked(map[any]any{}),
		)
		pr := persistAppend(rt1, noopEntries)
		if (!alTruthy(alTail(pr))) {
			return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(pr)))
		} else {
			rt2 := alHead(pr)
			send(raftnodertRouter(rt2), RouterVoters{Voters: raftnodertVoters(rt2)})
			return leaderRound(rt2)
		}
	} else {
		return rt
	}
}

// Election timeout: increment term, vote for self, persist hard state durably, and request votes.
// local
// !caps: !actors
func startElection(rt RaftNodeRt) RaftNodeRt {
	st := raftnodertSt(rt)
	if (raftnodestateTerm(st) >= 1152921504606846973) {
		return rt
	} else {
		id := raftnodestateId(st)
		st1 := raftnodestateWithVotedFor(
			raftnodestateWithRole(
				raftnodestateWithTerm(st, alWrap((raftnodestateTerm(st) + 1))),
				alSym("candidate"),
			),
			id,
		)
		pr := persistMeta(
			raftnodertWithLeaderHint(
				raftnodertWithVotes(raftnodertWithSt(rt, st1), alPut(map[any]any{}, id, true)),
				-1,
			),
		)
		if (!alTruthy(alTail(pr))) {
			return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(pr)))
		} else {
			rt1 := alHead(pr)
			broadcastVote(rt1, raftnodertVoters(rt1))
			return maybeWin(rt1)
		}
	}
}

// Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum.
// local
func noteAck(rt RaftNodeRt, peer int64, round int64) RaftNodeRt {
	acked := raftnodertAcked(rt)
	rt1 := func() any { if (round > alMapGetOr(acked, peer, 0)) { return raftnodertWithAcked(rt, alPut(acked, peer, round)) }; return rt }()
	if (raftnodertLeaderIdle(rt1) == 0) {
		return rt1
	} else {
		vs := raftnodertVoters(rt1)
		cnt := countAckedVoters(vs, raftnodestateId(raftnodertSt(rt1)), raftnodertAcked(rt1), round, 0)
		if alTruthy(raftMajority(cnt, alLen(vs))) {
			return raftnodertWithLeaderIdle(rt1, 0)
		} else {
			return rt1
		}
	}
}

// Send a compact AppendEntries reply through the ordinary router, with a full-width fallback.
// local
// !caps: !actors
func sendAppendReply(rt RaftNodeRt, to int64, ok bool, idx int64, round int64) bool {
	st := raftnodertSt(rt)
	term := raftnodestateTerm(st)
	packed := rw.packAppend(raftnodestateId(st), to, term, ok, idx, round)
	if (packed == nil) {
		return rtSend(rt, to, RpcAppendResp{Term: term, Success: ok, MatchIdx: idx, Round: round})
	} else {
		send(raftnodertRouter(rt), packed)
		return true
	}
}

// Maintain the active configuration incrementally for a tail extension. Overwritten log
// suffixes can roll back membership and are recomputed from the snapshot instead.
// local
func configAfterAppend(rt RaftNodeRt, old RaftNodeState, st RaftNodeState, prevIndex int64, entries []RaftLogEntry) struct{ Head []int64; Tail int64 } {
	oldLast := raftnodestateLastIndex(old)
	log := raftnodestateLog(st)
	vs := raftnodertVoters(rt)
	ci := raftnodertConfigIndex(rt)
	if alEq(log, raftnodestateLog(old)) {
		return struct{ Head []int64; Tail int64 }{Head: vs, Tail: ci}
	} else if (prevIndex == oldLast) {
		return replayConfig(entries, vs, ci)
	} else {
		return recomputeConfig(raftnodertSnapVoters(rt), st)
	}
}

// Locate the first overwritten retained index in an accepted batch; 0 means no truncation.
// local
func firstConflict(old RaftNodeState, entries []RaftLogEntry) int64 {
	if (entries == nil) {
		return 0
	} else {
		e := alHead(entries)
		i := raftlogentryIndex(e)
		if (i > raftnodestateLastIndex(old)) {
			return 0
		} else if ((i > raftnodestateSnapshotIndex(old)) && (!(raftTermAt(old, i) == raftlogentryTerm(e)))) {
			return i
		} else {
			return firstConflict(old, alTail(entries))
		}
	}
}

// Persist hard state and accepted log changes; report success only after every WAL write succeeds.
// local
// !caps: !actors
func persistAfterAppend(rt RaftNodeRt, old RaftNodeState, st1 RaftNodeState, prevIndex int64, entries []RaftLogEntry, ok bool) struct{ Head RaftNodeRt; Tail bool } {
	cfg := configAfterAppend(rt, old, st1, prevIndex, entries)
	vs1 := alHead(cfg)
	store := raftnodertStore(rt)
	metaChg := ((!(store == nil)) &&
		((!(raftnodestateTerm(old) == raftnodestateTerm(st1))) ||
			(!(alEqual(raftnodestateVotedFor(old), raftnodestateVotedFor(st1)))) ||
			(!(alEqual(raftnodertVoters(rt), vs1)))))
	rt0 := func() any { if alEq(old, st1) { return rt }; return raftnodertWithSt(rt, st1) }()
	rt1 := func() any {
		if (alEq(vs1, raftnodertVoters(rt)) && (alTail(cfg) == raftnodertConfigIndex(rt))) {
			return rt0
		} else {
			return setSt(
				rt0,
				raftnodertWithVoters(vs1),
				raftnodertWithConfigIndex(alTail(cfg)),
				raftnodertWithN(alLen(vs1)),
			)
		}
	}()
	mpr := func() any { if alTruthy(metaChg) { return persistMeta(rt1) }; return alCons(rt1, true) }()
	if (!alTruthy(alTail(mpr))) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(mpr))), Tail: nil}
	} else if ((store == nil) || (!alTruthy(ok)) || (entries == nil)) {
		return mpr
	} else {
		rt2 := alHead(mpr)
		failRt := func() any { if alTruthy(metaChg) { return raftnodertWithSt(rt, becomeFollower(stepDownIfHigher(old, raftnodestateTerm(st1)))) }; return rt }()
		oldLast := raftnodestateLastIndex(old)
		newLast := raftnodestateLastIndex(st1)
		conflict := func() any { if (prevIndex < oldLast) { return firstConflict(old, entries) }; return 0 }()
		tpr := func() any { if (conflict > 0) { return persistTruncate(rt2, alWrap((conflict - 1))) }; return alCons(rt2, true) }()
		if (!alTruthy(alTail(tpr))) {
			return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(failRt, raftnodertStoreSeq(alHead(tpr))), Tail: nil}
		} else {
			rt3 := alHead(tpr)
			appendFrom := func() any { if (conflict > 0) { return conflict }; return alWrap((oldLast + 1)) }()
			toWrite := func() any { if (appendFrom <= newLast) { return logRange(raftnodestateLog(st1), appendFrom, newLast, nil) }; return nil }()
			apr := persistAppend(rt3, toWrite)
			if (!alTruthy(alTail(apr))) {
				return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(failRt, raftnodertStoreSeq(alHead(apr))), Tail: nil}
			} else {
				return apr
			}
		}
	}
}

// Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence.
// local
// !caps: !actors
func persistStepdown(rt RaftNodeRt, st RaftNodeState, st1 RaftNodeState) RaftNodeRt {
	if (raftnodestateTerm(st) == raftnodestateTerm(st1)) {
		if alEq(st, st1) {
			return rt
		} else {
			return raftnodertWithSt(rt, st1)
		}
	} else {
		pr := persistMeta(raftnodertWithSt(rt, st1))
		if alTruthy(alTail(pr)) {
			return alHead(pr)
		} else {
			return raftnodertWithStoreSeq(raftnodertWithSt(rt, becomeFollower(st)), raftnodertStoreSeq(alHead(pr)))
		}
	}
}

// Reset election clocks on leader contact, avoiding allocations when nothing changed.
// local
func resetLeaderContact(rt RaftNodeRt, from int64) RaftNodeRt {
	if ((from == raftnodertLeaderHint(rt)) &&
		(raftnodertIdle(rt) == 0) &&
		(raftnodertLeaderIdle(rt) == 0)) {
		return rt
	} else {
		return setSt(rt, raftnodertWithLeaderHint(from), raftnodertWithIdle(0), raftnodertWithLeaderIdle(0))
	}
}

// Only replies that make progress or back the cursor up may trigger another send.
// A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
// local
func appendRetryP(old RaftNodeState, st RaftNodeState, peer int64, ok bool) bool {
	last := raftnodestateLastIndex(st)
	if alTruthy(ok) {
		mi := alMapGetOr(raftnodestateMatchIndex(st), peer, 0)
		return ((mi < last) && (mi > alMapGetOr(raftnodestateMatchIndex(old), peer, 0)))
	} else {
		defaultNext := alWrap((last + 1))
		return (alMapGetOr(raftnodestateNextIndex(st), peer, defaultNext) < alMapGetOr(raftnodestateNextIndex(old), peer, defaultNext))
	}
}

// Share the exact same replication, retry and leader-contact logic across both reply formats.
// local
// !caps: !actors
func onAppendReply(rt RaftNodeRt, from int64, term int64, ok bool, idx int64, round int64) RaftNodeRt {
	st := raftnodertSt(rt)
	st1 := appendReplyVoters(st, from, term, ok, idx, raftnodertVoters(rt))
	rt1 := persistStepdown(rt, st, st1)
	st2 := raftnodertSt(rt1)
	if ((term == raftnodestateTerm(st)) && alEq(raftnodestateRole(st2), alSym("leader"))) {
		rt2 := noteAck(rt1, from, round)
		if (((!alTruthy(ok)) || (idx < raftnodestateLastIndex(st2))) &&
			alTruthy(appendRetryP(st, st2, from, ok))) {
			rtSend(rt2, from, replicateRpc(rt2, from, raftnodertRound(rt2)))
		} else {
			_ = true
		}
		return rt2
	} else {
		return rt1
	}
}

// Handle one peer RPC or reply asynchronously, enforcing §4.2.3 leader-lease and durable persistence before reply.
// local
// !caps: !actors
func nodeHandleRpc(rt RaftNodeRt, from int64, rpc RaftRpc) RaftNodeRt {
	st := raftnodertSt(rt)
	cur := raftnodestateTerm(st)
	vs := raftnodertVoters(rt)
	__xar_m := rpc
	if __xar_v, ok := __xar_m.(RpcVoteReq); ok {
		term := __xar_v.Term
		_ = term
		lastIndex := __xar_v.LastIndex
		_ = lastIndex
		lastTerm := __xar_v.LastTerm
		_ = lastTerm
		if (raftnodertLeaderIdle(rt) < rw.minElectionTicksFor((!(raftnodertStore(rt) == nil)))) {
			return rt
		} else {
			r := raftRequestVote(st, from, term, lastTerm, lastIndex)
			st1 := alHead(r)
			needM := ((!(raftnodestateTerm(st) == raftnodestateTerm(st1))) ||
				(!(alEqual(raftnodestateVotedFor(st), raftnodestateVotedFor(st1)))))
			pr := func() any { if alTruthy(needM) { return persistMeta(raftnodertWithSt(rt, st1)) }; return alCons(raftnodertWithSt(rt, st1), true) }()
			if (!alTruthy(alTail(pr))) {
				return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(pr)))
			} else {
				rt1 := alHead(pr)
				rtSend(rt1, from, RpcVoteResp{Term: raftnodestateTerm(st1), Granted: alTail(r)})
				if alTruthy(alTail(r)) {
					return raftnodertWithIdle(rt1, 0)
				} else {
					return rt1
				}
			}
		}
	}
	if __xar_v, ok := __xar_m.(RpcVoteResp); ok {
		term := __xar_v.Term
		_ = term
		granted := __xar_v.Granted
		_ = granted
		r := raftHandleVoteReply(st, term, granted)
		rt1 := persistStepdown(rt, st, alHead(r))
		if (alTruthy(alTail(r)) && alEq(raftnodestateRole(raftnodertSt(rt1)), alSym("candidate"))) {
			return maybeWin(raftnodertWithVotes(rt1, alPut(raftnodertVotes(rt1), from, true)))
		} else {
			return rt1
		}
	}
	if __xar_v, ok := __xar_m.(RpcAppendReq); ok {
		term := __xar_v.Term
		_ = term
		prevIndex := __xar_v.PrevIndex
		_ = prevIndex
		prevTerm := __xar_v.PrevTerm
		_ = prevTerm
		entries := __xar_v.Entries
		_ = entries
		leaderCommit := __xar_v.LeaderCommit
		_ = leaderCommit
		round := __xar_v.Round
		_ = round
		r := raftAppendEntries(st, term, prevIndex, prevTerm, entries, leaderCommit)
		st1 := alHead(r)
		ok := alTail(r)
		matchIdx := func() any { if alTruthy(ok) { return alWrap((prevIndex + alLen(entries))) }; return raftnodestateLastIndex(st1) }()
		pr := persistAfterAppend(rt, st, st1, prevIndex, entries, ok)
		if (!alTruthy(alTail(pr))) {
			return alHead(pr)
		} else {
			rt1 := alHead(pr)
			sendAppendReply(rt1, from, ok, matchIdx, round)
			if (term >= cur) {
				return resetLeaderContact(rt1, from)
			} else {
				return rt1
			}
		}
	}
	if __xar_v, ok := __xar_m.(RpcAppendResp); ok {
		term := __xar_v.Term
		_ = term
		success := __xar_v.Success
		_ = success
		matchIdx := __xar_v.MatchIdx
		_ = matchIdx
		round := __xar_v.Round
		_ = round
		return onAppendReply(rt, from, term, success, matchIdx, round)
	}
	if __xar_v, ok := __xar_m.(RpcSnapReq); ok {
		term := __xar_v.Term
		_ = term
		lastIndex := __xar_v.LastIndex
		_ = lastIndex
		lastTerm := __xar_v.LastTerm
		_ = lastTerm
		kv := __xar_v.Kv
		_ = kv
		snapVs := __xar_v.Voters
		_ = snapVs
		round := __xar_v.Round
		_ = round
		r := raftInstallSnapshot(st, term, lastIndex, lastTerm, kv)
		st1 := alHead(r)
		installed := alAnd(
			alTail(r),
			func() any {
				return (raftnodestateSnapshotIndex(st1) > raftnodestateSnapshotIndex(st))
			},
		)
		svs1 := func() any { if alTruthy(installed) { return snapVs }; return raftnodertSnapVoters(rt) }()
		cfg := recomputeConfig(svs1, st1)
		rt0 := setSt(
			rt,
			raftnodertWithSt(st1),
			raftnodertWithSnapVoters(svs1),
			raftnodertWithVoters(alHead(cfg)),
			raftnodertWithConfigIndex(alTail(cfg)),
			raftnodertWithN(alLen(alHead(cfg))),
		)
		pr := func() any {
			if alTruthy(installed) {
				return persistSnap(rt0)
			} else if (!(raftnodestateTerm(st) == raftnodestateTerm(st1))) {
				return persistMeta(rt0)
			} else {
				return alCons(rt0, true)
			}
		}()
		if (!alTruthy(alTail(pr))) {
			return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(pr)))
		} else {
			rt1 := alHead(pr)
			rtSend(
				rt1,
				from,
				RpcSnapResp{Term: raftnodestateTerm(st1), Success: alTail(r), LastIndex: lastIndex, Round: round},
			)
			if (term >= cur) {
				return resetLeaderContact(rt1, from)
			} else {
				return rt1
			}
		}
	}
	if __xar_v, ok := __xar_m.(RpcSnapResp); ok {
		term := __xar_v.Term
		_ = term
		success := __xar_v.Success
		_ = success
		lastIndex := __xar_v.LastIndex
		_ = lastIndex
		round := __xar_v.Round
		_ = round
		st1 := snapshotReplyVoters(st, from, term, success, lastIndex, vs)
		rt1 := persistStepdown(rt, st, st1)
		st2 := raftnodertSt(rt1)
		current := ((term == cur) && alEq(raftnodestateRole(st2), alSym("leader")))
		if (!alTruthy(current)) {
			return rt1
		} else {
			rt2 := noteAck(rt1, from, round)
			if (alMapGetOr(raftnodestateMatchIndex(st2), from, 0) < raftnodestateLastIndex(st2)) {
				rtSend(rt2, from, replicateRpc(rt2, from, raftnodertRound(rt2)))
			} else {
				_ = true
			}
			return rt2
		}
	}
	panic("non-exhaustive")
}

// Handle a Raft §6 single-server dynamic membership change ('cfg-add or 'cfg-rem) on the leader.
// local
// !caps: !actors
func handleConfigWrite(rt RaftNodeRt, replyTo AlPid[RaftReplyMsg], ref int64, cmd RaftCommand) RaftNodeRt {
	st := raftnodertSt(rt)
	tag := alAt(cmd, 0)
	nid := rs.parseNodeId(alAt(cmd, 1))
	vs := raftnodertVoters(rt)
	if ((raftnodertConfigIndex(rt) > raftnodestateCommitIndex(st)) ||
		(raftnodestateLastIndex(st) >= 1152921504606846973) ||
		(nid < 0) ||
		(alEq(tag, alSym("cfg-add")) && alTruthy(rs.votersHas(vs, nid))) ||
		(alEq(tag, alSym("cfg-rem")) && ((!(alTruthy(rs.votersHas(vs, nid)))) || (alLen(vs) <= 1)))) {
		send(replyTo, RaftReply{Ref: ref, Res: ResBool{Ok: nil}})
		return rt
	} else {
		st0 := raftClientAppend(st, cmd)
		idx := raftnodestateLastIndex(st0)
		st1 := func() any {
			if alEq(tag, alSym("cfg-add")) {
				return raftnodestateWithMatchIndex(
					raftnodestateWithNextIndex(st0, alPut(raftnodestateNextIndex(st0), nid, alWrap((idx + 1)))),
					alPut(raftnodestateMatchIndex(st0), nid, 0),
				)
			} else {
				return st0
			}
		}()
		vs1 := applyCfgCmd(vs, cmd)
		entry := alGet(raftnodestateLog(st1), idx)
		pw := makeRaftpendwrite(raftnodestateTerm(st1), replyTo, ref)
		rt1 := setSt(
			rt,
			raftnodertWithSt(st1),
			raftnodertWithVoters(vs1),
			raftnodertWithConfigIndex(idx),
			raftnodertWithN(alLen(vs1)),
			raftnodertWithPendW(alPut(raftnodertPendW(rt), idx, pw)),
		)
		_hb := func() any { if (!(raftnodertStore(rt) == nil)) { return broadcastAppend(rt, nil) }; return true }()
		mpr := persistMeta(rt1)
		apr := func() any { if alTruthy(alTail(mpr)) { return persistAppend(alHead(mpr), []any{entry}) }; return mpr }()
		if (!alTruthy(alTail(apr))) {
			send(replyTo, RaftReply{Ref: ref, Res: ResBool{Ok: nil}})
			return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(apr)))
		} else {
			rt2 := alHead(apr)
			send(raftnodertRouter(rt2), RouterVoters{Voters: vs1})
			broadcastAppend(rt2, nil)
			return rt2
		}
	}
}

// Accept a client write, membership change, or ReadIndex read on the leader, or redirect.
// local
// !caps: !actors
func nodeHandleClient(rt RaftNodeRt, replyTo AlPid[RaftReplyMsg], ref int64, req RaftClientReq) RaftNodeRt {
	st := raftnodertSt(rt)
	if (!(alEq(raftnodestateRole(st), alSym("leader")))) {
		send(replyTo, RaftReply{Ref: ref, Res: ResNotLeader{Hint: raftnodertLeaderHint(rt)}})
		return rt
	} else {
		__xar_m := req
		if __xar_v, ok := __xar_m.(ClientWrite); ok {
			cmd := __xar_v.Cmd
			_ = cmd
			if (!alTruthy(raftReadReady(st))) {
				send(replyTo, RaftReply{Ref: ref, Res: ResNotReady{}})
				return rt
			} else if (raftnodestateLastIndex(st) >= 1152921504606846973) {
				send(replyTo, RaftReply{Ref: ref, Res: ResBool{Ok: nil}})
				return rt
			} else if alTruthy(configCmdP(cmd)) {
				return handleConfigWrite(rt, replyTo, ref, cmd)
			} else {
				st1 := raftClientAppend(st, cmd)
				idx := raftnodestateLastIndex(st1)
				entry := alGet(raftnodestateLog(st1), idx)
				pw := makeRaftpendwrite(raftnodestateTerm(st1), replyTo, ref)
				pr := persistAppend(
					raftnodertWithPendW(raftnodertWithSt(rt, st1), alPut(raftnodertPendW(rt), idx, pw)),
					[]any{entry},
				)
				if (!alTruthy(alTail(pr))) {
					send(replyTo, RaftReply{Ref: ref, Res: ResBool{Ok: nil}})
					return raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(pr)))
				} else {
					rt1 := alHead(pr)
					broadcastAppend(rt1, true)
					return rt1
				}
			}
		}
		if __xar_v, ok := __xar_m.(ClientRead); ok {
			key := __xar_v.Key
			_ = key
			round := alWrap((raftnodertRound(rt) + 1))
			pr := makeRaftpendread(round, replyTo, ref, key)
			return leaderRound(raftnodertWithPendR(rt, alCons(pr, raftnodertPendR(rt))))
		}
		panic("non-exhaustive")
	}
}

// Reply to pending writes whose indices were just applied, confirming only entries whose
// committed term matches the term in which the client's command was appended.
// local
// !caps: !actors
func answerWrites(rt RaftNodeRt, results []struct{ Head int64; Tail bool }) RaftNodeRt {
	if (results == nil) {
		return rt
	} else {
		idx := alHead(alHead(results))
		ok := alTail(alHead(results))
		pend := raftnodertPendW(rt)
		pw := alGet(pend, idx)
		if (pw == nil) {
			return answerWrites(rt, alTail(results))
		} else {
			send(
				raftpendwriteReplyTo(pw),
				func() any { if (alTruthy(ok) && (raftTermAt(raftnodertSt(rt), idx) == raftpendwriteTerm(pw))) { return alCons(alSym("raft-write-ok"), raftpendwriteRef(pw)) }; return RaftReply{Ref: raftpendwriteRef(pw), Res: ResBool{Ok: nil}} }(),
			)
			return answerWrites(raftnodertWithPendW(rt, alDel(pend, idx)), alTail(results))
		}
	}
}

// Report every pending write in keys as not acknowledged (leadership lost or replica crashed).
// local
// !caps: !actors
func failWrites(keys []int64, pend map[int64]RaftPendWrite) bool {
	if (keys == nil) {
		return true
	} else {
		pw := pend[alHead(keys)]
		send(raftpendwriteReplyTo(pw), RaftReply{Ref: raftpendwriteRef(pw), Res: ResBool{Ok: nil}})
		return failWrites(alTail(keys), pend)
	}
}

// Report every pending read as unavailable after leadership loss.
// local
// !caps: !actors
func failReads(reads []RaftPendRead) bool {
	if (reads == nil) {
		return true
	} else {
		pr := alHead(reads)
		send(raftpendreadReplyTo(pr), RaftReply{Ref: raftpendreadRef(pr), Res: ResVal{Val: nil}})
		return failReads(alTail(reads))
	}
}

// Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round.
// local
func countAckedVoters(vs []int64, selfId int64, acked map[int64]int64, round int64, acc int64) int64 {
	if (vs == nil) {
		return acc
	} else {
		id := alHead(vs)
		return countAckedVoters(
			alTail(vs),
			selfId,
			acked,
			round,
			func() any { if ((id == selfId) || (alMapGetOr(acked, id, 0) >= round)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds.
// local
// !caps: !actors
func answerReads(rt RaftNodeRt, reads []RaftPendRead, keep []RaftPendRead) RaftNodeRt {
	if (reads == nil) {
		return raftnodertWithPendR(rt, keep)
	} else {
		pr := alHead(reads)
		st := raftnodertSt(rt)
		vs := raftnodertVoters(rt)
		ready := alAnd(
			raftReadReady(st),
			func() any {
				return raftMajority(
					countAckedVoters(vs, raftnodestateId(st), raftnodertAcked(rt), raftpendreadRound(pr), 0),
					alLen(vs),
				)
			},
		)
		if alTruthy(ready) {
			kv := raftnodestateKv(st)
			key := raftpendreadKey(pr)
			send(
				raftpendreadReplyTo(pr),
				RaftReply{Ref: raftpendreadRef(pr), Res: ResVal{Val: func() any { if alHas(kv, key) { return alGet(kv, key) }; return nil }()}},
			)
			return answerReads(rt, alTail(reads), keep)
		} else {
			return answerReads(rt, alTail(reads), alCons(pr, keep))
		}
	}
}

// Announce a term or role change to the router's discovery table.
// local
// !caps: !actors
func announce(rt RaftNodeRt) bool {
	st := raftnodertSt(rt)
	send(
		raftnodertRouter(rt),
		RouterRole{Id: raftnodestateId(st), Term: raftnodestateTerm(st), Role: raftnodestateRole(st)},
	)
	return true
}

// Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok).
// local
// !caps: !actors
func nodeCompactNow(rt RaftNodeRt) struct{ Head RaftNodeRt; Tail bool } {
	st0 := raftnodertSt(rt)
	oldSnap := raftnodestateSnapshotIndex(st0)
	st1 := raftCompactLog(st0)
	newSnap := raftnodestateSnapshotIndex(st1)
	if (newSnap <= oldSnap) {
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt, Tail: (oldSnap > 0)}
	} else {
		prefix := logRange(raftnodestateLog(st0), alWrap((oldSnap + 1)), newSnap, nil)
		svs1 := alHead(replayConfig(prefix, raftnodertSnapVoters(rt), 0))
		rt1 := raftnodertWithSnapVoters(raftnodertWithSt(rt, st1), svs1)
		rt2 := func() any { if (raftnodertConfigIndex(rt1) <= newSnap) { return raftnodertWithConfigIndex(rt1, 0) }; return rt1 }()
		pr := persistSnap(rt2)
		if alTruthy(alTail(pr)) {
			return pr
		} else {
			return struct{ Head RaftNodeRt; Tail bool }{Head: raftnodertWithStoreSeq(rt, raftnodertStoreSeq(alHead(pr))), Tail: nil}
		}
	}
}

// After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
// answer/fail pending calls, auto-compact, and announce term/role changes.
// local
// !caps: !actors
func nodeProgress(old RaftNodeState, rt RaftNodeRt) RaftNodeRt {
	st0 := raftnodertSt(rt)
	vs := raftnodertVoters(rt)
	st := func() any { if ((alLen(vs) == 1) && alTruthy(rs.votersHas(vs, raftnodestateId(st0)))) { return advanceCommitVoters(st0, vs, raftnodestateLastIndex(st0)) }; return st0 }()
	rt1 := func() any {
		if (raftnodestateCommitIndex(st) > raftnodestateLastApplied(st)) {
			ap := applyCollect(st, (alLen(raftnodertPendW(rt)) > 0), nil)
			return answerWrites(raftnodertWithSt(rt, alHead(ap)), alTail(ap))
		} else if alEq(st, st0) {
			return rt
		} else {
			return raftnodertWithSt(rt, st)
		}
	}()
	st1 := raftnodertSt(rt1)
	selfRemoved := (alEq(raftnodestateRole(st1), alSym("leader")) &&
		(!(alTruthy(rs.votersHas(raftnodertVoters(rt1), raftnodestateId(st1))))) &&
		(raftnodestateCommitIndex(st1) >= raftnodertConfigIndex(rt1)))
	rt1b := func() any { if alTruthy(selfRemoved) { return raftnodertWithSt(rt1, raftnodestateWithRole(st1, alSym("follower"))) }; return rt1 }()
	leader := alEq(raftnodestateRole(raftnodertSt(rt1b)), alSym("leader"))
	rt2 := func() any {
		if alTruthy(leader) {
			if (raftnodertPendR(rt1b) == nil) {
				return rt1b
			} else {
				return answerReads(rt1b, raftnodertPendR(rt1b), nil)
			}
		} else if ((alLen(raftnodertPendW(rt1b)) == 0) && (raftnodertPendR(rt1b) == nil)) {
			return rt1b
		} else {
			failWrites(mapKeys(raftnodertPendW(rt1b)), raftnodertPendW(rt1b))
			failReads(raftnodertPendR(rt1b))
			return raftnodertWithPendR(raftnodertWithPendW(rt1b, map[any]any{}), nil)
		}
	}()
	st2 := raftnodertSt(rt2)
	rt3 := func() any { if (alWrap((raftnodestateLastApplied(st2) - raftnodestateSnapshotIndex(st2))) >= rw.compactThreshold()) { return alHead(nodeCompactNow(rt2)) }; return rt2 }()
	if ((!(raftnodestateTerm(old) == raftnodestateTerm(st2))) ||
		(!(alEq(raftnodestateRole(old), raftnodestateRole(st2))))) {
		announce(rt3)
	} else {
		_ = true
	}
	return rt3
}

// Crash: drop volatile state, close WAL fd if persistent, and announce follower/down.
// local
// !caps: !actors
func nodeCrash(rt RaftNodeRt) RaftNodeRt {
	st := raftnodertSt(rt)
	st1 := raftnodestateWithAlive(raftnodestateWithRole(st, alSym("follower")), nil)
	rt1 := persistClose(
		raftnodertWithDown(
			raftnodertWithPendR(
				raftnodertWithPendW(
					raftnodertWithVotes(raftnodertWithSt(rt, st1), map[any]any{}),
					map[any]any{},
				),
				nil,
			),
			true,
		),
	)
	announce(rt1)
	return rt1
}

// Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
// Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
// local
// !caps: !actors
func nodeRestart(rt RaftNodeRt) struct{ Head RaftNodeRt; Tail bool } {
	if (!(raftnodertStore(rt) == nil)) {
		rr := persistRecover(rt)
		if (!alTruthy(alTail(rr))) {
			return struct{ Head RaftNodeRt; Tail bool }{Head: alHead(rr), Tail: nil}
		} else {
			rt1 := setSt(
				alHead(rr),
				raftnodertWithDown(nil),
				raftnodertWithAcked(map[any]any{}),
				raftnodertWithLeaderHint(-1),
				raftnodertWithIdle(0),
				raftnodertWithLeaderIdle(rw.minElectionTicksFor(true)),
			)
			announce(rt1)
			return struct{ Head RaftNodeRt; Tail bool }{Head: rt1, Tail: true}
		}
	} else {
		st := raftnodertSt(rt)
		snap := raftnodestateSnapshotIndex(st)
		st1 := makeRaftnodestate(
			raftnodestateId(st),
			raftnodestateTerm(st),
			alSym("follower"),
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
			map[any]any{},
			map[any]any{},
			true,
		)
		rt1 := setSt(
			rt,
			raftnodertWithSt(st1),
			raftnodertWithDown(nil),
			raftnodertWithAcked(map[any]any{}),
			raftnodertWithLeaderHint(-1),
			raftnodertWithIdle(0),
			raftnodertWithLeaderIdle(rw.minElectionTicks()),
		)
		announce(rt1)
		return struct{ Head RaftNodeRt; Tail bool }{Head: rt1, Tail: true}
	}
}

// Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent.
// local
// !caps: !actors
func nodeTick(rt RaftNodeRt) RaftNodeRt {
	st := raftnodertSt(rt)
	vs := raftnodertVoters(rt)
	idle := alWrap((raftnodertIdle(rt) + 1))
	lidle0 := raftnodertLeaderIdle(rt)
	lidle := func() any { if (lidle0 < 100) { return alWrap((lidle0 + 1)) }; return 100 }()
	__xar_case_k := raftnodestateRole(st)
	switch __xar_case_k {
	case alSym("leader"):
		rt0 := raftnodertWithLeaderIdle(
			rt,
			func() any { if ((alLen(vs) == 1) && alTruthy(rs.votersHas(vs, raftnodestateId(st)))) { return 0 }; return lidle }(),
		)
		return leaderRound(rt0)
	case alSym("follower"), alSym("candidate"):
		rt0 := raftnodertWithLeaderIdle(rt, lidle)
		if (!(alTruthy(rs.votersHas(vs, raftnodestateId(st))))) {
			return rt0
		} else if (idle >= electionTicks(st, alLen(vs), (!(raftnodertStore(rt) == nil)))) {
			return startElection(raftnodertWithIdle(rt0, 0))
		} else {
			return raftnodertWithIdle(rt0, idle)
		}
	default:
		panic("non-exhaustive")
	}
}

// Stop the private ticker actor, if one was started.
// local
// !caps: !actors
func stopTicker(rt RaftNodeRt) AlSym {
	tk := raftnodertTicker(rt)
	if (tk == nil) {
		return alSym("stopped")
	} else {
		send(tk, TickStop{})
		return alSym("stopped")
	}
}

// Private ticker actor: sends one NodeTick per period until told to stop.
// local
// !caps: !actors
func tickLoop(node AlPid[RaftNodeMsg]) AlSym {
	__xar_msg := alRecvTimeout(rw.tickMs()) // recv-match
	if __xar_msg == nil {
		send(node, NodeTick{})
		return tickLoop(node)
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if _, ok := __xar_m.(TickStop); ok {
			return alSym("stopped")
		}
		panic("non-exhaustive")
	}
}

// Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped.
// local
// !caps: !actors
func nodeDownLoop(rt RaftNodeRt) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(NodeRestart); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		rr := nodeRestart(rt)
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: alTail(rr)}})
		if alTruthy(alTail(rr)) {
			return nodeLoop(alHead(rr))
		} else {
			return nodeDownLoop(alHead(rr))
		}
	}
	if __xar_v, ok := __xar_msg.(NodeInspect); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResState{St: raftnodertSt(rt)}})
		return nodeDownLoop(rt)
	}
	if __xar_v, ok := __xar_msg.(NodeVoters); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResVoters{Voters: raftnodertVoters(rt)}})
		return nodeDownLoop(rt)
	}
	if __xar_v, ok := __xar_msg.(NodeCompact); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: nil}})
		return nodeDownLoop(rt)
	}
	if _, ok := __xar_msg.(NodeRpc); ok {
		return nodeDownLoop(rt)
	}
	if (alIsPair(__xar_msg) && true && true) {
		return nodeDownLoop(rt)
	}
	if _, ok := __xar_msg.(NodeClient); ok {
		return nodeDownLoop(rt)
	}
	if _, ok := __xar_msg.(NodeStoreDone); ok {
		return nodeDownLoop(rt)
	}
	if _, ok := __xar_msg.(NodeTick); ok {
		return nodeDownLoop(rt)
	}
	if __xar_v, ok := __xar_msg.(NodeCrash); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return nodeDownLoop(rt)
	}
	if _, ok := __xar_msg.(NodeStop); ok {
		return stopTicker(rt)
	}
	panic("non-exhaustive")
}

// Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection.
// local
// !caps: !actors
func nodeLoop(rt RaftNodeRt) AlSym {
	old := raftnodertSt(rt)
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(NodeRpc); ok {
		from := __xar_v.From
		_ = from
		rpc := __xar_v.Rpc
		_ = rpc
		return nodeLoop(nodeProgress(old, nodeHandleRpc(rt, from, rpc)))
	}
	if (alIsPair(__xar_msg) && true && true) {
		a := alHead(__xar_msg)
		_ = a
		b := alTail(__xar_msg)
		_ = b
		if (alTruthy(fixnump(a)) && alTruthy(fixnump(b)) && (rw.packedTo(a) == raftnodestateId(old))) {
			return nodeLoop(
				nodeProgress(
					old,
					onAppendReply(
						rt,
						rw.packedFrom(a),
						rw.packedTerm(a),
						rw.packedOk(a),
						rw.packedMatch(b),
						rw.packedRound(b),
					),
				),
			)
		} else {
			return nodeLoop(rt)
		}
	}
	if __xar_v, ok := __xar_msg.(NodeClient); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		req := __xar_v.Req
		_ = req
		return nodeLoop(nodeProgress(old, nodeHandleClient(rt, replyTo, ref_2, req)))
	}
	if __xar_v, ok := __xar_msg.(NodeInspect); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResState{St: raftnodertSt(rt)}})
		return nodeLoop(rt)
	}
	if __xar_v, ok := __xar_msg.(NodeVoters); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResVoters{Voters: raftnodertVoters(rt)}})
		return nodeLoop(rt)
	}
	if __xar_v, ok := __xar_msg.(NodeCompact); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		cr := nodeCompactNow(rt)
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: alTail(cr)}})
		return nodeLoop(alHead(cr))
	}
	if __xar_v, ok := __xar_msg.(NodeCrash); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		rt1 := nodeCrash(rt)
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return nodeDownLoop(rt1)
	}
	if __xar_v, ok := __xar_msg.(NodeRestart); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return nodeLoop(rt)
	}
	if _, ok := __xar_msg.(NodeStoreDone); ok {
		return nodeLoop(rt)
	}
	if _, ok := __xar_msg.(NodeTick); ok {
		return nodeLoop(nodeProgress(old, nodeTick(rt)))
	}
	if _, ok := __xar_msg.(NodeStop); ok {
		persistClose(rt)
		return stopTicker(rt)
	}
	panic("non-exhaustive")
}

// Replica actor entry: recover from disk if persistent, start ticker, then enter event loop.
// local
// !caps: !actors
func nodeStart(rt RaftNodeRt) AlSym {
	rr := persistRecover(rt)
	rt1 := raftnodertWithTicker(alHead(rr), spawn(tickLoop, []any{self()}))
	if alTruthy(alTail(rr)) {
		announce(rt1)
		return nodeLoop(rt1)
	} else {
		return nodeDownLoop(raftnodertWithDown(rt1, true))
	}
}

// Spawn one replica actor bound to router with immutable initial config vs and optional storage.
// local
// !caps: !actors
func spawnOneNode(id int64, vs []int64, router AlPid[RaftRouterMsg], store *AlPid[rs.Raftstoremsg]) AlPid[any] {
	result_2 := func() AlPid[any] {
		rt := makeRaftnodert(
			initialState(id),
			alLen(vs),
			router,
			map[any]any{},
			-1,
			0,
			map[any]any{},
			map[any]any{},
			nil,
			nil,
			0,
			rw.minElectionTicksFor((!(store == nil))),
			nil,
			vs,
			vs,
			0,
			store,
			0,
		)
		return spawn(nodeStart, []any{rt})
	}()
	alAssert((alTruthy(raftnodecontrol) || alTruthy(rw.packedappend)), "ensures")
	return result_2
}

// Spawn every initial replica actor bound to the router and return the id -> pid map.
// local
// !caps: !actors
func spawnNodes(id int64, n int64, vs []int64, router AlPid[RaftRouterMsg], store *AlPid[rs.Raftstoremsg], nodes map[int64]AlPid[RaftNodeMsg]) map[int64]AlPid[RaftNodeMsg] {
	if (id >= n) {
		return nodes
	} else {
		return spawnNodes(
			alWrap((id + 1)),
			n,
			vs,
			router,
			store,
			alPut(nodes, id, spawnOneNode(id, vs, router, store)),
		)
	}
}

// Return true when node id exists in the router and is currently alive.
// local
func routerAliveP(rs RaftRouterSt, id int64) bool {
	return (alTruthy(alGet(raftrouterstAlive(rs), id)) && alHas(raftrouterstNodes(rs), id))
}

// Find the destination of a live link; an empty group map means the cluster is not partitioned.
// local
func routerDestination(rs RaftRouterSt, a int64, b int64) *AlPid[RaftNodeMsg] {
	if (alTruthy(routerAliveP(rs, a)) &&
		alTruthy(alGet(raftrouterstAlive(rs), b)) &&
		alTruthy(func() any {
			groups := raftrouterstGroups(rs)
			return ((alLen(groups) == 0) || (rw.nodeGroup(groups, a) == rw.nodeGroup(groups, b)))
		}())) {
		return alNarrow[*AlPid[RaftNodeMsg]](alGet(raftrouterstNodes(rs), b))
	} else {
		panic("non-exhaustive")
	}
}

// Count live voters in vs carrying one partition label.
// local
func liveInGroupVoters(rs RaftRouterSt, vs []int64, group int64, acc int64) int64 {
	if (vs == nil) {
		return acc
	} else {
		id := alHead(vs)
		return liveInGroupVoters(
			rs,
			alTail(vs),
			group,
			func() any { if (alTruthy(routerAliveP(rs, id)) && (rw.nodeGroup(raftrouterstGroups(rs), id) == group)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Discovery: the highest-term live self-announced leader in voters whose component holds a majority.
// local
func routerBestLeaderVoters(rs RaftRouterSt, vs []int64, best int64, bestTerm int64) int64 {
	if (vs == nil) {
		return best
	} else {
		id := alHead(vs)
		term := alMapGetOr(raftrouterstTerms(rs), id, 0)
		if (alTruthy(routerAliveP(rs, id)) &&
			alEq(alMapGetOr(raftrouterstRoles(rs), id, alSym("follower")), alSym("leader")) &&
			alTruthy(raftMajority(
				liveInGroupVoters(rs, raftrouterstVoters(rs), rw.nodeGroup(raftrouterstGroups(rs), id), 0),
				alLen(raftrouterstVoters(rs)),
			)) &&
			(term > bestTerm)) {
			return routerBestLeaderVoters(rs, alTail(vs), id, term)
		} else {
			return routerBestLeaderVoters(rs, alTail(vs), best, bestTerm)
		}
	}
}

// Recompute and cache the discovered majority-backed leader id after topology/role/voter changes.
// local
func routerRefreshLeader(rs RaftRouterSt) RaftRouterSt {
	return raftrouterstWithCachedLeader(rs, routerBestLeaderVoters(rs, raftrouterstVoters(rs), -1, -1))
}

// Send an RPC on a link already checked by the router.
// local
// !caps: !actors
func deliverRpc(p AlPid[RaftNodeMsg], from int64, rpc RaftTransport) bool {
	{
		__xar_m := rpc
		if func() bool { _, ok := __xar_m.(TransportPacked); return ok }() {
			packed := __xar_m.(TransportPacked).Packed
			_ = packed
			send(p, packed)
		} else if func() bool { _, ok := __xar_m.(TransportRpc); return ok }() {
			full := __xar_m.(TransportRpc).Rpc
			_ = full
			send(p, NodeRpc{From: from, Rpc: full})
		}
	}
	return true
}

// Deliver one RPC to a node when the link is currently up.
// local
// !caps: !actors
func routerDeliver(rs RaftRouterSt, from int64, to int64, rpc RaftTransport) bool {
	p := routerDestination(rs, from, to)
	if (p == nil) {
		return nil
	} else {
		return deliverRpc(p, from, rpc)
	}
}

// Release a message held back for reordering (it is now delivered after a later message).
// local
// !caps: !actors
func releaseHeld(rs RaftRouterSt) RaftRouterSt {
	held := raftrouterstHeld(rs)
	if (held == nil) {
		return rs
	} else {
		routerDeliver(rs, raftrouterstHeldFrom(rs), raftrouterstHeldTo(rs), held)
		return raftrouterstWithHeld(rs, nil)
	}
}

// Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
// Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
// local
// !caps: !actors
func routerForward(rs RaftRouterSt, from int64, to int64, rpc RaftTransport) RaftRouterSt {
	p := routerDestination(rs, from, to)
	if (p == nil) {
		return raftrouterstWithStatDrop(rs, alWrap((raftrouterstStatDrop(rs) + 1)))
	} else if ((raftrouterstDropEvery(rs) == 0) &&
		(raftrouterstDupEvery(rs) == 0) &&
		(raftrouterstReorderEvery(rs) == 0) &&
		(raftrouterstHeld(rs) == nil)) {
		deliverRpc(p, from, rpc)
		return raftrouterstWithStatFwd(rs, alWrap((raftrouterstStatFwd(rs) + 1)))
	} else {
		fwd := alWrap((raftrouterstStatFwd(rs) + 1))
		offset := raftrouterstCounterOffset(rs)
		c := alWrap((offset + fwd))
		if alTruthy(rw.chaosHit(raftrouterstDropEvery(rs), c)) {
			return setSt(
				rs,
				raftrouterstWithCounterOffset(alWrap((offset + 1))),
				raftrouterstWithStatDrop(alWrap((raftrouterstStatDrop(rs) + 1))),
			)
		} else if alTruthy(rw.chaosHit(raftrouterstDupEvery(rs), c)) {
			routerDeliver(rs, from, to, rpc)
			routerDeliver(rs, from, to, rpc)
			return releaseHeld(
				setSt(
					rs,
					raftrouterstWithStatFwd(fwd),
					raftrouterstWithStatDup(alWrap((raftrouterstStatDup(rs) + 1))),
				),
			)
		} else if (alTruthy(rw.chaosHit(raftrouterstReorderEvery(rs), c)) && (raftrouterstHeld(rs) == nil)) {
			return setSt(
				rs,
				raftrouterstWithCounterOffset(alWrap((offset + 1))),
				raftrouterstWithStatReord(alWrap((raftrouterstStatReord(rs) + 1))),
				raftrouterstWithHeldFrom(from),
				raftrouterstWithHeldTo(to),
				raftrouterstWithHeld(rpc),
			)
		} else {
			routerDeliver(rs, from, to, rpc)
			return releaseHeld(raftrouterstWithStatFwd(rs, fwd))
		}
	}
}

// Replace each listed known node's partition label.
// local
func labelGroup(ids []int64, label int64, groups map[int64]int64, nodes map[int64]AlPid[RaftNodeMsg]) map[int64]int64 {
	if (ids == nil) {
		return groups
	} else {
		id := alHead(ids)
		return labelGroup(
			alTail(ids),
			label,
			func() any { if alHas(nodes, id) { return alPut(groups, id, label) }; return groups }(),
			nodes,
		)
	}
}

// Stop every replica actor in an id list.
// local
// !caps: !actors
func stopNodes(ids []int64, nodes map[int64]AlPid[RaftNodeMsg]) bool {
	if (ids == nil) {
		return true
	} else {
		send(nodes[alHead(ids)], NodeStop{})
		return stopNodes(alTail(ids), nodes)
	}
}

// Forward a request to a node actor, or reply with the fallback result when it is absent.
// local
// !caps: !actors
func routerToNode(rs RaftRouterSt, id int64, msg RaftNodeMsg, replyTo AlPid[RaftReplyMsg], ref int64, fallback RaftResult) bool {
	if alHas(raftrouterstNodes(rs), id) {
		send(alGet(raftrouterstNodes(rs), id), msg)
	} else {
		send(replyTo, RaftReply{Ref: ref, Res: fallback})
	}
	return true
}

// Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config.
// local
// !caps: !actors
func routerSpawnNode(rs RaftRouterSt, id int64) RaftRouterSt {
	if ((id < 0) || alHas(raftrouterstNodes(rs), id)) {
		return rs
	} else {
		p := spawnOneNode(id, raftrouterstInitVoters(rs), self(), raftrouterstStore(rs))
		return setSt(
			rs,
			raftrouterstWithNodes(alPut(raftrouterstNodes(rs), id, p)),
			raftrouterstWithAlive(alPut(raftrouterstAlive(rs), id, true)),
		)
	}
}

// Shut down the cluster's storage actor if one is attached.
// local
// !caps: !actors
func shutdownStore(store *AlPid[rs.Raftstoremsg]) bool {
	if (store == nil) {
		return true
	} else {
		spawn(proxyShutdown, []any{store, self(), 1})
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RouterStoreDone); ok {
				ok := __xar_v.Ok
				_ = ok
				return ok
			}
			panic("non-exhaustive")
		}
	}
}

// Transport router loop: blocks without timers, forwarding peer RPCs and serving controls.
// local
// !caps: !actors
func routerLoop(rs RaftRouterSt) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(RouterRpc); ok {
		from := __xar_v.From
		_ = from
		to := __xar_v.To
		_ = to
		rpc := __xar_v.Rpc
		_ = rpc
		return routerLoop(routerForward(rs, from, to, TransportRpc{Rpc: rpc}))
	}
	if (alIsPair(__xar_msg) && true && true) {
		a := alHead(__xar_msg)
		_ = a
		b := alTail(__xar_msg)
		_ = b
		if (alTruthy(fixnump(a)) && alTruthy(fixnump(b))) {
			return routerLoop(routerForward(rs, rw.packedFrom(a), rw.packedTo(a), TransportPacked{Packed: alCons(a, b)}))
		} else {
			return routerLoop(rs)
		}
	}
	if __xar_v, ok := __xar_msg.(RouterRole); ok {
		id := __xar_v.Id
		_ = id
		term := __xar_v.Term
		_ = term
		role := __xar_v.Role
		_ = role
		return routerLoop(
			routerRefreshLeader(
				raftrouterstWithRoles(
					raftrouterstWithTerms(rs, alPut(raftrouterstTerms(rs), id, term)),
					alPut(raftrouterstRoles(rs), id, role),
				),
			),
		)
	}
	if __xar_v, ok := __xar_msg.(RouterVoters); ok {
		vs := __xar_v.Voters
		_ = vs
		return routerLoop(routerRefreshLeader(raftrouterstWithVoters(rs, vs)))
	}
	if __xar_v, ok := __xar_msg.(RouterAttach); ok {
		nodes := __xar_v.Nodes
		_ = nodes
		return routerLoop(raftrouterstWithNodes(rs, nodes))
	}
	if __xar_v, ok := __xar_msg.(RouterNewRef); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, RaftRefReply{Ref: raftrouterstNextRef(rs)})
		return routerLoop(raftrouterstWithNextRef(rs, alWrap((raftrouterstNextRef(rs) + 1))))
	}
	if __xar_v, ok := __xar_msg.(RouterClient); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		target := __xar_v.Target
		_ = target
		req := __xar_v.Req
		_ = req
		tgt := func() any { if (target >= 0) { return target }; return raftrouterstCachedLeader(rs) }()
		if alTruthy(routerAliveP(rs, tgt)) {
			routerToNode(
				rs,
				tgt,
				NodeClient{ReplyTo: replyTo, Ref: ref_2, Req: req},
				replyTo,
				ref_2,
				ResNotLeader{Hint: -1},
			)
		} else {
			send(replyTo, RaftReply{Ref: ref_2, Res: ResNotLeader{Hint: -1}})
			_ = true
		}
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterInspect); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		id := __xar_v.Id
		_ = id
		routerToNode(
			rs,
			id,
			NodeInspect{ReplyTo: replyTo, Ref: ref_2},
			replyTo,
			ref_2,
			ResState{St: nil},
		)
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterNodeVoters); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		id := __xar_v.Id
		_ = id
		routerToNode(
			rs,
			id,
			NodeVoters{ReplyTo: replyTo, Ref: ref_2},
			replyTo,
			ref_2,
			ResVoters{Voters: nil},
		)
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterGetVoters); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResVoters{Voters: raftrouterstVoters(rs)}})
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterSpawnNode); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		id := __xar_v.Id
		_ = id
		rs1 := routerSpawnNode(rs, id)
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: alHas(raftrouterstNodes(rs1), id)}})
		return routerLoop(rs1)
	}
	if __xar_v, ok := __xar_msg.(RouterLeader); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResLeader{LeaderId: raftrouterstCachedLeader(rs)}})
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterPartition); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		a := __xar_v.GroupA
		_ = a
		b := __xar_v.GroupB
		_ = b
		nodes := raftrouterstNodes(rs)
		g := labelGroup(
			b,
			1,
			labelGroup(a, 0, rw.fillGroupsIds(mapKeys(nodes), 2, map[any]any{}), nodes),
			nodes,
		)
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return routerLoop(routerRefreshLeader(raftrouterstWithGroups(rs, g)))
	}
	if __xar_v, ok := __xar_msg.(RouterHeal); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return routerLoop(routerRefreshLeader(raftrouterstWithGroups(rs, map[any]any{})))
	}
	if __xar_v, ok := __xar_msg.(RouterAlive); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		id := __xar_v.Id
		_ = id
		alive := __xar_v.Alive
		_ = alive
		if alHas(raftrouterstNodes(rs), id) {
			rs1 := routerRefreshLeader(raftrouterstWithAlive(rs, alPut(raftrouterstAlive(rs), id, alive)))
			send(
				alGet(raftrouterstNodes(rs1), id),
				func() any { if alTruthy(alive) { return NodeRestart{ReplyTo: replyTo, Ref: ref_2} }; return NodeCrash{ReplyTo: replyTo, Ref: ref_2} }(),
			)
			return routerLoop(rs1)
		} else {
			send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: nil}})
			return routerLoop(rs)
		}
	}
	if __xar_v, ok := __xar_msg.(RouterSnapshot); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		lid := raftrouterstCachedLeader(rs)
		routerToNode(
			rs,
			lid,
			NodeCompact{ReplyTo: replyTo, Ref: ref_2},
			replyTo,
			ref_2,
			ResBool{Ok: nil},
		)
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterChaos); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		dropEvery := __xar_v.DropEvery
		_ = dropEvery
		dupEvery := __xar_v.DupEvery
		_ = dupEvery
		reorderEvery := __xar_v.ReorderEvery
		_ = reorderEvery
		rs1 := setSt(
			rs,
			raftrouterstWithDropEvery(dropEvery),
			raftrouterstWithDupEvery(dupEvery),
			raftrouterstWithReorderEvery(reorderEvery),
		)
		rs2 := func() any { if (reorderEvery > 0) { return rs1 }; return releaseHeld(rs1) }()
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return routerLoop(rs2)
	}
	if __xar_v, ok := __xar_msg.(RouterStats); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(
			replyTo,
			RaftReply{Ref: ref_2, Res: ResStats{Forwarded: raftrouterstStatFwd(rs), Dropped: raftrouterstStatDrop(rs), Duplicated: raftrouterstStatDup(rs), Reordered: raftrouterstStatReord(rs)}},
		)
		return routerLoop(rs)
	}
	if __xar_v, ok := __xar_msg.(RouterStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref_2 := __xar_v.Ref
		_ = ref_2
		stopNodes(mapKeys(raftrouterstNodes(rs)), raftrouterstNodes(rs))
		sleepMs(25)
		shutdownStore(raftrouterstStore(rs))
		send(replyTo, RaftReply{Ref: ref_2, Res: ResBool{Ok: true}})
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Build the initial router state with every node alive in one component.
// local
func initialRouterSt(n int64, store *AlPid[rs.Raftstoremsg]) RaftRouterSt {
	vs := rs.votersInit(n)
	return makeRaftrouterst(
		n,
		map[any]any{},
		vs,
		vs,
		store,
		map[any]any{},
		aliveAll(0, n, map[any]any{}),
		map[any]any{},
		map[any]any{},
		-1,
		1,
		0,
		0,
		0,
		0,
		-1,
		-1,
		nil,
		0,
		0,
		0,
		0,
	)
}

// Mark node ids [id, n) alive.
// local
func aliveAll(id int64, n int64, acc map[int64]bool) map[int64]bool {
	if (id >= n) {
		return acc
	} else {
		return aliveAll(alWrap((id + 1)), n, alPut(acc, id, true))
	}
}

// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// !caps: !actors
func __acr_rt_pid_alive[M any](p AlPid[M]) bool {
	_s := self()
	if alEq(p, _s) {
		return true
	} else {
		return pidp(p)
	}
}

// Use a process-local reference on ACR; stock retains the router allocation protocol.
// local
// !caps: !actors
func newRef(cluster RaftCluster) int64 {
	r := ref.acrMakeRef()
	if (!(r == nil)) {
		return r
	} else {
		rt := raftclusterRouter(cluster)
		if (!alTruthy(__acr_rt_pid_alive(rt))) {
			return -1
		} else {
			send(rt, RouterNewRef{ReplyTo: self()})
			__xar_msg := alRecvTimeout(2000) // recv-match
			if __xar_msg == nil {
				return -1
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(RaftRefReply); ok {
					fallback := __xar_v.Ref
					_ = fallback
					return fallback
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Discard queued replies to older (timed-out) requests so they never answer a later call.
// local
// !caps: !actors
func drainStale(ref int64) bool {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(RaftReply); ok {
			r := __xar_v.Ref
			_ = r
			if (r < ref) {
				return drainStale(ref)
			}
		}
		if (alIsPair(__xar_m) && (alHead(__xar_m) == alSym("raft-write-ok")) && true) {
			r := alTail(__xar_m)
			_ = r
			if (alTruthy(fixnump(r)) && (r < ref)) {
				return drainStale(ref)
			}
		}
		panic("non-exhaustive")
	}
}

// Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors).
// local
// !caps: !actors
func awaitReply(router AlPid[RaftRouterMsg], ref int64, slice int64, rem int64) *RaftResult {
	w := func() any {
		if (rem <= 0) {
			return 0
		} else if (rem < slice) {
			return rem
		} else {
			return slice
		}
	}()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) && (alHead(__xar_m) == alSym("raft-write-ok")) && true) {
				r := alTail(__xar_m)
				_ = r
				if (alTruthy(fixnump(r)) && (r == ref)) {
					return ResBool{Ok: true}
				}
			}
			if __xar_v, ok := __xar_m.(RaftReply); ok {
				r := __xar_v.Ref
				_ = r
				res := __xar_v.Res
				_ = res
				if (r == ref) {
					return res
				}
			}
			return nil
		}
	}()
	if (!(got == nil)) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(router)) {
		return awaitReply(
			router,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) && (alHead(__xar_m) == alSym("raft-write-ok")) && true) {
				r := alTail(__xar_m)
				_ = r
				if (alTruthy(fixnump(r)) && (r == ref)) {
					return ResBool{Ok: true}
				}
			}
			if __xar_v, ok := __xar_m.(RaftReply); ok {
				r := __xar_v.Ref
				_ = r
				res := __xar_v.Res
				_ = res
				if (r == ref) {
					return res
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Send one correlated control request to the router and await its typed result; fast-fails if router is dead.
// local
// !caps: !actors
func routerCall(cluster RaftCluster, ref int64, msg RaftRouterMsg, timeoutMs int64) *RaftResult {
	rt := raftclusterRouter(cluster)
	if ((ref < 0) || (!alTruthy(__acr_rt_pid_alive(rt)))) {
		return nil
	} else {
		drainStale(ref)
		send(rt, msg)
		return awaitReply(rt, ref, 25, func() any { if (timeoutMs > 0) { return timeoutMs }; return 0 }())
	}
}

// Sleep for ms milliseconds without consuming any mailbox message.
// local
// !caps: !actors
func sleepMs(ms int64) bool {
	__xar_msg := alRecvTimeout(ms) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		panic("non-exhaustive")
	}
}

// Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died.
// local
// !caps: !actors
func clientCall(cluster RaftCluster, target int64, req RaftClientReq, budget int64) *RaftResult {
	rt := raftclusterRouter(cluster)
	if (!alTruthy(__acr_rt_pid_alive(rt))) {
		return nil
	} else {
		ref_2 := newRef(cluster)
		if (ref_2 < 0) {
			return nil
		} else {
			drainStale(ref_2)
			send(rt, RouterClient{ReplyTo: self(), Ref: ref_2, Target: target, Req: req})
			res := awaitReply(rt, ref_2, 25, func() any { if (budget > 0) { return budget }; return 0 }())
			if (res == nil) {
				return nil
			} else if ((budget > 20) &&
				alTruthy(func() any {
					__xar_m := res
					if _, ok := __xar_m.(ResNotLeader); ok {
						return (target < 0)
					}
					if _, ok := __xar_m.(ResNotReady); ok {
						return true
					}
					return nil
				}())) {
				sleepMs(15)
				return clientCall(cluster, target, req, alWrap((budget - 20)))
			} else {
				return res
			}
		}
	}
}

// Extract a boolean outcome; any other result or a timeout is nil (not acknowledged).
// local
func resultBool(res *RaftResult) bool {
	if (res == nil) {
		return nil
	} else {
		__xar_m := res
		if __xar_v, ok := __xar_m.(ResBool); ok {
			ok := __xar_v.Ok
			_ = ok
			return ok
		}
		return nil
	}
}

// Extract a read value; redirects, timeouts and other results are nil.
// local
func resultVal(res *RaftResult) *string {
	if (res == nil) {
		return nil
	} else {
		__xar_m := res
		if __xar_v, ok := __xar_m.(ResVal); ok {
			v := __xar_v.Val
			_ = v
			return v
		}
		return nil
	}
}

// Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader.
// !caps: !actors
func raftClusterStart(n int64) RaftCluster {
	if (n <= 0) {
		panic("raft-cluster-start: n must be positive")
	} else {
		vs := rs.votersInit(n)
		router := spawn(routerLoop, []any{initialRouterSt(n, nil)})
		nodes := spawnNodes(0, n, vs, router, nil, map[any]any{})
		cluster := makeRaftcluster(n, router)
		send(router, RouterAttach{Nodes: nodes})
		raftAwaitLeader(cluster, 3000)
		return cluster
	}
}

// Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
// Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
// !caps: (!fs !actors !try)
func raftStartPersistent(n int64, dataDir string) RaftCluster {
	if (n <= 0) {
		panic("raft-start-persistent: n must be positive")
	} else {
		vs := rs.votersInit(n)
		store := rs.raftStoreActorStart(dataDir)
		router := spawn(routerLoop, []any{initialRouterSt(n, store)})
		nodes := spawnNodes(0, n, vs, router, store, map[any]any{})
		cluster := makeRaftcluster(n, router)
		send(router, RouterAttach{Nodes: nodes})
		raftAwaitLeader(cluster, 3000)
		return cluster
	}
}

// Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed).
// !caps: !actors
func raftAddVoter(cluster RaftCluster, nodeId int64, timeoutMs int64) bool {
	if (!(alTruthy(resultBool(rcall(cluster, routerspawnnode, nodeId))))) {
		return nil
	} else {
		return resultBool(
			clientCall(
				cluster,
				-1,
				ClientWrite{Cmd: []any{alSym("cfg-add"), alStr(nodeId), "", ""}},
				timeoutMs,
			),
		)
	}
}

// Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes).
// !caps: !actors
func raftAddVoterOn(cluster RaftCluster, targetId int64, nodeId int64, timeoutMs int64) bool {
	if (!(alTruthy(resultBool(rcall(cluster, routerspawnnode, nodeId))))) {
		return nil
	} else {
		return resultBool(
			clientCall(
				cluster,
				targetId,
				ClientWrite{Cmd: []any{alSym("cfg-add"), alStr(nodeId), "", ""}},
				timeoutMs,
			),
		)
	}
}

// Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal).
// !caps: !actors
func raftRemoveVoter(cluster RaftCluster, nodeId int64, timeoutMs int64) bool {
	return resultBool(
		clientCall(
			cluster,
			-1,
			ClientWrite{Cmd: []any{alSym("cfg-rem"), alStr(nodeId), "", ""}},
			timeoutMs,
		),
	)
}

// Submit a RemoveVoter config change directly to target-id.
// !caps: !actors
func raftRemoveVoterOn(cluster RaftCluster, targetId int64, nodeId int64, timeoutMs int64) bool {
	return resultBool(
		clientCall(
			cluster,
			targetId,
			ClientWrite{Cmd: []any{alSym("cfg-rem"), alStr(nodeId), "", ""}},
			timeoutMs,
		),
	)
}

// Return the cluster's current active voter ID list.
// !caps: !actors
func raftVoters(cluster RaftCluster) []int64 {
	return rcallAs(cluster, routergetvoters, nil, nil, ResVoters{Voters: vs}, vs)
}

// Return one replica's current active voter ID list.
// !caps: !actors
func raftNodeVoters(cluster RaftCluster, nodeId int64) []int64 {
	return rcallAs(cluster, routernodevoters, nodeId(), nil, ResVoters{Voters: vs}, vs)
}

// Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms.
// !caps: !actors
func raftKvPut(cluster RaftCluster, key string, val string, timeoutMs int64) bool {
	return resultBool(clientCall(cluster, -1, ClientWrite{Cmd: []any{alSym("put"), key, val, ""}}, timeoutMs))
}

// Put submitted directly to one replica (fails on followers, stale or minority leaders).
// !caps: !actors
func raftKvPutOn(cluster RaftCluster, nodeId int64, key string, val string, timeoutMs int64) bool {
	return resultBool(clientCall(cluster, nodeId, ClientWrite{Cmd: []any{alSym("put"), key, val, ""}}, timeoutMs))
}

// Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable).
// !caps: !actors
func raftKvGet(cluster RaftCluster, key string, timeoutMs int64) *string {
	return resultVal(clientCall(cluster, -1, ClientRead{Key: key}, timeoutMs))
}

// ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders).
// !caps: !actors
func raftKvGetOn(cluster RaftCluster, nodeId int64, key string, timeoutMs int64) *string {
	return resultVal(clientCall(cluster, nodeId, ClientRead{Key: key}, timeoutMs))
}

// Replicated delete via the discovered leader.
// !caps: !actors
func raftKvDel(cluster RaftCluster, key string, timeoutMs int64) bool {
	return resultBool(clientCall(cluster, -1, ClientWrite{Cmd: []any{alSym("del"), key, "", ""}}, timeoutMs))
}

// Replicated delete submitted directly to one replica.
// !caps: !actors
func raftKvDelOn(cluster RaftCluster, nodeId int64, key string, timeoutMs int64) bool {
	return resultBool(clientCall(cluster, nodeId, ClientWrite{Cmd: []any{alSym("del"), key, "", ""}}, timeoutMs))
}

// Atomic compare-and-set through the replicated log (t only when committed and matched).
// !caps: !actors
func raftKvCas(cluster RaftCluster, key string, expected string, newVal string, timeoutMs int64) bool {
	return resultBool(clientCall(cluster, -1, ClientWrite{Cmd: []any{alSym("cas"), key, expected, newVal}}, timeoutMs))
}

// Atomic compare-and-set submitted directly to one replica.
// !caps: !actors
func raftKvCasOn(cluster RaftCluster, nodeId int64, key string, expected string, newVal string, timeoutMs int64) bool {
	return resultBool(
		clientCall(
			cluster,
			nodeId,
			ClientWrite{Cmd: []any{alSym("cas"), key, expected, newVal}},
			timeoutMs,
		),
	)
}

// Split the transport into group-a, group-b, and a third group of all unlisted nodes.
// !caps: !actors
func raftPartition(cluster RaftCluster, groupA []int64, groupB []int64) bool {
	return resultBool(rcall(cluster, routerpartition, groupA, groupB))
}

// Restore full transport connectivity.
// !caps: !actors
func raftHeal(cluster RaftCluster) bool {
	return resultBool(rcall(cluster, routerheal))
}

// Crash one replica: it stops participating but keeps persistent state for restart.
// !caps: !actors
func raftKillNode(cluster RaftCluster, id int64) bool {
	return resultBool(rcall(cluster, routeralive, id, nil))
}

// Restart one replica; it catches up from AppendEntries or an InstallSnapshot.
// !caps: !actors
func raftRestartNode(cluster RaftCluster, id int64) bool {
	return resultBool(rcall(cluster, routeralive, id, true))
}

// Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off).
// !caps: !actors
func raftSetChaos(cluster RaftCluster, dropEvery int64, dupEvery int64, reorderEvery int64) bool {
	return resultBool(rcall(cluster, routerchaos, dropEvery, dupEvery, reorderEvery))
}

// Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout.
// !caps: !actors
func raftChaosStats(cluster RaftCluster) *[]any {
	return rcallAs(
		cluster,
		routerstats,
		nil,
		nil,
		ResStats{Forwarded: f, Dropped: d, Duplicated: u, Reordered: r},
		[]any{f, d, u, r},
	)
}

// Return the discovered majority-backed leader id, or -1 while none is known.
// !caps: !actors
func raftLeader(cluster RaftCluster) int64 {
	return rcallAs(cluster, routerleader, nil, -1, ResLeader{LeaderId: id}, id)
}

// Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped.
// !caps: !actors
func raftAwaitLeader(cluster RaftCluster, timeoutMs int64) int64 {
	if (!alTruthy(__acr_rt_pid_alive(raftclusterRouter(cluster)))) {
		return -1
	} else {
		lid := raftLeader(cluster)
		if ((lid >= 0) || (timeoutMs <= 0) || (!alTruthy(__acr_rt_pid_alive(raftclusterRouter(cluster))))) {
			return lid
		} else {
			sleepMs(10)
			return raftAwaitLeader(cluster, alWrap((timeoutMs - 10)))
		}
	}
}

// Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil.
// !caps: !actors
func raftNodeState(cluster RaftCluster, id int64) *RaftNodeState {
	return rcallAs(cluster, routerinspect, id(), nil, ResState{St: st}, st)
}

// Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot.
// !caps: !actors
func raftSnapshot(cluster RaftCluster) bool {
	return resultBool(rcall(cluster, routersnapshot))
}

// Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once.
// !caps: !actors
func raftClusterStop(cluster RaftCluster) bool {
	rt := raftclusterRouter(cluster)
	if (!alTruthy(__acr_rt_pid_alive(rt))) {
		return nil
	} else {
		ref_2 := newRef(cluster)
		if (ref_2 < 0) {
			return nil
		} else {
			drainStale(ref_2)
			monitor(rt)
			send(rt, RouterStop{ReplyTo: self(), Ref: ref_2})
			__xar_msg := alRecvTimeout(2000) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(RaftReply); ok {
					r := __xar_v.Ref
					_ = r
					res := __xar_v.Res
					_ = res
					if (r == ref_2) {
						{
							__xar_msg_2 := alRecvTimeout(2000) // recv-match
							if __xar_msg_2 == nil {
								_ = nil
							} else {
								__xar_m_2 := alAt(__xar_msg_2, 1)
								if ((alIsPair(__xar_m_2) &&
										(alHead(__xar_m_2) == alSym("down")) &&
										(alIsPair(alTail(__xar_m_2)) &&
											(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
									func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, rt) }()) {
									p := alHead(alTail(__xar_m_2))
									_ = p
									_ = true
								}
							}
						}
						return resultBool(res)
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, rt) {
						return nil
					}
				}
				panic("non-exhaustive")
			}
		}
	}
}

