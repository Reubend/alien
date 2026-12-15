// [Alien pure view (go) | 112 fns, 16 structs | 64 effectful]
// effects: spawn=3
package acr_observer

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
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
func alList(xs ...any) []any { return xs }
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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alQuasiquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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

// module acr_observer

// export: observer, obsopts, obsprocess, obsevent, obssummary, obssupnode, obsinternals, obscmd, obsreply, wssubcmd, obswsattach, obswsdetach, obsshutdown, obstargetdown, obsack, obsidreply, make-obsopts, obsopts-event-cap, obsopts-allow-kill, obsopts-node-name, obsopts-ws-enabled, obsopts-read-timeout-ms, observer-default-opts, observer-port, observer-ws-port, observer-pid, observer-kill-token, obsprocess-id, obsprocess-pid, obsprocess-name, obsprocess-status, obsprocess-role, obsprocess-tags, obsprocess-msg-count, obsprocess-latency-us, obsprocess-registered-ms, obsprocess-exited-ms, obsprocess-exit-reason, obsevent-seq, obsevent-ts-ms, obsevent-kind, obsevent-pid-id, obsevent-name, obsevent-detail, obsevent-latency-us, obssummary-live, obssummary-dead, obssummary-crashes, obssummary-total-registered, obssummary-total-messages, obssummary-total-events, obssummary-event-count, obssummary-event-cap, obssummary-uptime-ms, obssummary-throughput-per-sec, obssummary-supervisors, obssummary-ws-clients, obssupnode-id, obssupnode-pid, obssupnode-name, obssupnode-strategy, obssupnode-parent-id, obssupnode-children, obssupnode-restarts, obssupnode-health, obsinternals-dead-queue-len, obsinternals-sup-dead-count, obsinternals-sup-dead-queue-len, obsinternals-monitored-count, observer-start, observer-start-opts, observer-start-opts-with-token, observer-stop, observer-register, observer-unregister, observer-record-metric, observer-record-event, observer-processes, observer-process-info, observer-summary, observer-internals, observer-register-supervisor, observer-unregister-supervisor, observer-record-restart, observer-tree, observer-events, obs-json-escape, obs-html-escape

// import acr_http as http

// import acr_ws as ws

// import acr_supervisor as sup

// import acr_observer_http (queryparamres, qpmissing, qpfound, qpduplicate, parse-nonneg-i64, parse-pos-i64, const-time-eq-p, origin-loopback-syntax-p, allowed-origin-p, host-header-ok-p, parse-unique-query-param, json-str, html-escape-str, json-escape-str, bytes-to-hex)

// Configuration options for an ACR observer instance.
// allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
type ObsOpts struct {
	EventCap int64
	AllowKill bool
	NodeName string
	WsEnabled bool
	ReadTimeoutMs int64
}

func makeObsopts(eventCap int64, allowKill bool, nodeName string, wsEnabled bool, readTimeoutMs int64) ObsOpts {
	return ObsOpts{EventCap: eventCap, AllowKill: allowKill, NodeName: nodeName, WsEnabled: wsEnabled, ReadTimeoutMs: readTimeoutMs}
}

// Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors.
type ObsPidKey = string

// Control messages sent from the observer engine to a typed per-target watch/kill proxy actor.
type ObsProxyCmd interface {
	isObsProxyCmd()
}

type ObsProxyArm struct {
	Engine AlPid[ObsCmd]
}

func (ObsProxyArm) isObsProxyCmd() {}

type ObsProxyKill struct{}

func (ObsProxyKill) isObsProxyCmd() {}

type ObsProxyStop struct{}

func (ObsProxyStop) isObsProxyCmd() {}

// One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed.
type ObsProxyAck interface {
	isObsProxyAck()
}

type ObsProxyReady struct {
	Proxy AlPid[ObsProxyCmd]
}

func (ObsProxyReady) isObsProxyAck() {}

// Snapshot record for a tracked actor in the observer registry.
type ObsProcess struct {
	Id int64
	Pid ObsPidKey
	Name string
	Status AlSym
	Role string
	Tags []string
	MsgCount int64
	LatencyUs int64
	RegisteredMs int64
	ExitedMs int64
	ExitReason string
}

func makeObsprocess(id int64, pid ObsPidKey, name string, status AlSym, role string, tags []string, msgCount int64, latencyUs int64, registeredMs int64, exitedMs int64, exitReason string) ObsProcess {
	return ObsProcess{Id: id, Pid: pid, Name: name, Status: status, Role: role, Tags: tags, MsgCount: msgCount, LatencyUs: latencyUs, RegisteredMs: registeredMs, ExitedMs: exitedMs, ExitReason: exitReason}
}

// Single trace or lifecycle event stored in the bounded ring buffer.
type ObsEvent struct {
	Seq int64
	TsMs int64
	Kind string
	PidId int64
	Name string
	Detail string
	LatencyUs int64
}

func makeObsevent(seq int64, tsMs int64, kind string, pidId int64, name string, detail string, latencyUs int64) ObsEvent {
	return ObsEvent{Seq: seq, TsMs: tsMs, Kind: kind, PidId: pidId, Name: name, Detail: detail, LatencyUs: latencyUs}
}

// Aggregate runtime telemetry returned by observer-summary and GET /api/summary.
type ObsSummary struct {
	Live int64
	Dead int64
	Crashes int64
	TotalRegistered int64
	TotalMessages int64
	TotalEvents int64
	EventCount int64
	EventCap int64
	UptimeMs int64
	ThroughputPerSec int64
	Supervisors int64
	WsClients int64
}

func makeObssummary(live int64, dead int64, crashes int64, totalRegistered int64, totalMessages int64, totalEvents int64, eventCount int64, eventCap int64, uptimeMs int64, throughputPerSec int64, supervisors int64, wsClients int64) ObsSummary {
	return ObsSummary{Live: live, Dead: dead, Crashes: crashes, TotalRegistered: totalRegistered, TotalMessages: totalMessages, TotalEvents: totalEvents, EventCount: eventCount, EventCap: eventCap, UptimeMs: uptimeMs, ThroughputPerSec: throughputPerSec, Supervisors: supervisors, WsClients: wsClients}
}

// Tracked supervisor node in the application topology tree.
type ObsSupNode struct {
	Id int64
	Pid ObsPidKey
	Name string
	Strategy string
	ParentId int64
	Children []int64
	Restarts int64
	Health string
}

func makeObssupnode(id int64, pid ObsPidKey, name string, strategy string, parentId int64, children []int64, restarts int64, health string) ObsSupNode {
	return ObsSupNode{Id: id, Pid: pid, Name: name, Strategy: strategy, ParentId: parentId, Children: children, Restarts: restarts, Health: health}
}

// Internal queue and monitor-table telemetry for verifying bounded memory invariants.
type ObsInternals struct {
	DeadQueueLen int64
	SupDeadCount int64
	SupDeadQueueLen int64
	MonitoredCount int64
}

func makeObsinternals(deadQueueLen int64, supDeadCount int64, supDeadQueueLen int64, monitoredCount int64) ObsInternals {
	return ObsInternals{DeadQueueLen: deadQueueLen, SupDeadCount: supDeadCount, SupDeadQueueLen: supDeadQueueLen, MonitoredCount: monitoredCount}
}

// Running observer instance handle returned by observer-start / observer-start-opts. router is the
// stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
type Observer struct {
	Router AlPid[ObsCmd]
	HttpPort int64
	WsPort int64
	HttpSrv http.Httpserverhandle
	WsSrv *ws.Wsserver
	Opts ObsOpts
	KillToken string
}

func makeObserver(router AlPid[ObsCmd], httpPort int64, wsPort int64, httpSrv http.Httpserverhandle, wsSrv *ws.Wsserver, opts ObsOpts, killToken string) Observer {
	return Observer{Router: router, HttpPort: httpPort, WsPort: wsPort, HttpSrv: httpSrv, WsSrv: wsSrv, Opts: opts, KillToken: killToken}
}

// Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap.
type EventRing struct {
	Cap int64
	NextSeq int64
	Slots map[int64]ObsEvent
}

func makeEventring(cap int64, nextSeq int64, slots map[int64]ObsEvent) EventRing {
	return EventRing{Cap: cap, NextSeq: nextSeq, Slots: slots}
}

// Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue.
type DeadQueue struct {
	Procs map[int64]ObsProcess
	P2id map[ObsPidKey]int64
	Head []int64
	Tail []int64
	Count int64
	QLen int64
}

func makeDeadqueue(procs map[int64]ObsProcess, p2id map[ObsPidKey]int64, head []int64, tail []int64, count int64, qLen int64) DeadQueue {
	return DeadQueue{Procs: procs, P2id: p2id, Head: head, Tail: tail, Count: count, QLen: qLen}
}

// Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue.
type SupDeadQueue struct {
	Sups map[int64]ObsSupNode
	Sp2id map[ObsPidKey]int64
	Head []int64
	Tail []int64
	Count int64
	QLen int64
}

func makeSupdeadqueue(sups map[int64]ObsSupNode, sp2id map[ObsPidKey]int64, head []int64, tail []int64, count int64, qLen int64) SupDeadQueue {
	return SupDeadQueue{Sups: sups, Sp2id: sp2id, Head: head, Tail: tail, Count: count, QLen: qLen}
}

// Internal mutable-by-recursion state owned exclusively by the observer engine actor.
type ObsState struct {
	StartNs int64
	Opts ObsOpts
	HttpPort int64
	MyNode int64
	NextId int64
	NextSupId int64
	Procs map[int64]ObsProcess
	PidToId map[ObsPidKey]int64
	Monitored map[ObsPidKey]AlPid[ObsProxyCmd]
	DeadHead []int64
	DeadTail []int64
	DeadCount int64
	DeadQLen int64
	MaxDead int64
	Sups map[int64]ObsSupNode
	SupPidToId map[ObsPidKey]int64
	SupDeadHead []int64
	SupDeadTail []int64
	SupDeadCount int64
	SupDeadQLen int64
	MaxDeadSups int64
	Ring EventRing
	TotalMessages int64
	Crashes int64
	WsSubs map[ObsPidKey]struct{ Head AlPid[WsSubCmd]; Tail int64 }
}

func makeObsstate(startNs int64, opts ObsOpts, httpPort int64, myNode int64, nextId int64, nextSupId int64, procs map[int64]ObsProcess, pidToId map[ObsPidKey]int64, monitored map[ObsPidKey]AlPid[ObsProxyCmd], deadHead []int64, deadTail []int64, deadCount int64, deadQLen int64, maxDead int64, sups map[int64]ObsSupNode, supPidToId map[ObsPidKey]int64, supDeadHead []int64, supDeadTail []int64, supDeadCount int64, supDeadQLen int64, maxDeadSups int64, ring EventRing, totalMessages int64, crashes int64, wsSubs map[ObsPidKey]struct{ Head AlPid[WsSubCmd]; Tail int64 }) ObsState {
	return ObsState{StartNs: startNs, Opts: opts, HttpPort: httpPort, MyNode: myNode, NextId: nextId, NextSupId: nextSupId, Procs: procs, PidToId: pidToId, Monitored: monitored, DeadHead: deadHead, DeadTail: deadTail, DeadCount: deadCount, DeadQLen: deadQLen, MaxDead: maxDead, Sups: sups, SupPidToId: supPidToId, SupDeadHead: supDeadHead, SupDeadTail: supDeadTail, SupDeadCount: supDeadCount, SupDeadQLen: supDeadQLen, MaxDeadSups: maxDeadSups, Ring: ring, TotalMessages: totalMessages, Crashes: crashes, WsSubs: wsSubs}
}

// Messages sent from the observer engine to a per-client WebSocket pusher actor.
type WsSubCmd interface {
	isWsSubCmd()
}

type WsPushJson struct {
	Payload string
}

func (WsPushJson) isWsSubCmd() {}

type WsSubStop struct{}

func (WsSubStop) isWsSubCmd() {}

// Messages accepted by the observer engine actor through its router (each RPC carries a unique
// correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
type ObsCmd interface {
	isObsCmd()
}

type ObsSetHttpPort struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Port int64
}

func (ObsSetHttpPort) isObsCmd() {}

type ObsGetHttpPort struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetHttpPort) isObsCmd() {}

type ObsReg struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Target ObsPidKey
	Proxy AlPid[ObsProxyCmd]
	Name string
	Role string
	Tags []string
}

func (ObsReg) isObsCmd() {}

type ObsUnreg struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Target ObsPidKey
}

func (ObsUnreg) isObsCmd() {}

type ObsMetric struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Target ObsPidKey
	MsgDelta int64
	LatencyUs int64
}

func (ObsMetric) isObsCmd() {}

type ObsRecordEvent struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Kind string
	PidId int64
	Name string
	Detail string
	LatencyUs int64
}

func (ObsRecordEvent) isObsCmd() {}

type ObsGetProcesses struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetProcesses) isObsCmd() {}

type ObsGetProcessInfo struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Target ObsPidKey
}

func (ObsGetProcessInfo) isObsCmd() {}

type ObsGetSummary struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetSummary) isObsCmd() {}

type ObsGetInternals struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetInternals) isObsCmd() {}

type ObsRegSup struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	SupPid ObsPidKey
	Proxy AlPid[ObsProxyCmd]
	Name string
	Strategy string
	ParentId int64
	Children []int64
	Restarts int64
	Health string
}

func (ObsRegSup) isObsCmd() {}

type ObsUnregSup struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	SupPid ObsPidKey
}

func (ObsUnregSup) isObsCmd() {}

type ObsRecordRestart struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	SupId int64
	Detail string
}

func (ObsRecordRestart) isObsCmd() {}

type ObsGetTree struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetTree) isObsCmd() {}

type ObsGetEvents struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetEvents) isObsCmd() {}

type ObsGetSnapshotJson struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetSnapshotJson) isObsCmd() {}

type ObsGetSummaryJson struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetSummaryJson) isObsCmd() {}

type ObsGetProcessesJson struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetProcessesJson) isObsCmd() {}

type ObsGetTreeJson struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetTreeJson) isObsCmd() {}

type ObsGetEventsJson struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetEventsJson) isObsCmd() {}

type ObsKillById struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Id int64
	Origin string
}

func (ObsKillById) isObsCmd() {}

type ObsWsAttach struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
	Sub AlPid[WsSubCmd]
}

func (ObsWsAttach) isObsCmd() {}

type ObsWsAck struct {
	Sub AlPid[WsSubCmd]
}

func (ObsWsAck) isObsCmd() {}

type ObsWsDetach struct {
	Sub AlPid[WsSubCmd]
}

func (ObsWsDetach) isObsCmd() {}

type ObsShutdown struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsShutdown) isObsCmd() {}

type ObsEngineUp struct {
	Engine AlPid[ObsCmd]
}

func (ObsEngineUp) isObsCmd() {}

type ObsPushHttpPort struct {
	Port int64
}

func (ObsPushHttpPort) isObsCmd() {}

type ObsTargetDown struct {
	Target ObsPidKey
	Reason AlSym
}

func (ObsTargetDown) isObsCmd() {}

type ObsGetEngine struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsGetEngine) isObsCmd() {}

type ObsRouterStop struct {
	ReplyTo AlPid[ObsReply]
	Ref int64
}

func (ObsRouterStop) isObsCmd() {}

// Correlated replies sent back from the observer engine actor to callers.
type ObsReply interface {
	isObsReply()
}

type ObsAck struct {
	Ref int64
	Ok bool
}

func (ObsAck) isObsReply() {}

type ObsIdReply struct {
	Ref int64
	Id int64
}

func (ObsIdReply) isObsReply() {}

type ObsProcessesReply struct {
	Ref int64
	Procs []ObsProcess
}

func (ObsProcessesReply) isObsReply() {}

type ObsProcInfoReply struct {
	Ref int64
	Proc *ObsProcess
}

func (ObsProcInfoReply) isObsReply() {}

type ObsSummaryReply struct {
	Ref int64
	Summary ObsSummary
}

func (ObsSummaryReply) isObsReply() {}

type ObsInternalsReply struct {
	Ref int64
	Internals ObsInternals
}

func (ObsInternalsReply) isObsReply() {}

type ObsTreeReply struct {
	Ref int64
	Nodes []ObsSupNode
}

func (ObsTreeReply) isObsReply() {}

type ObsEventsReply struct {
	Ref int64
	Events []ObsEvent
}

func (ObsEventsReply) isObsReply() {}

type ObsJsonReply struct {
	Ref int64
	Json string
}

func (ObsJsonReply) isObsReply() {}

type ObsKillReply struct {
	Ref int64
	Status int64
	Json string
}

func (ObsKillReply) isObsReply() {}

type ObsEngineReply struct {
	Ref int64
	Engine AlPid[ObsCmd]
}

func (ObsEngineReply) isObsReply() {}

// Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings.
func obsJsonEscape(s string) string {
	return jsonEscapeStr(s)
}

// Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection.
func obsHtmlEscape(s string) string {
	return htmlEscapeStr(s)
}

// Join a list of strings with separator sep using O(n) tail recursion.
// local
func joinStrLoop(xs []string, sep string, first bool, acc []string) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		nextAcc := func() any { if alTruthy(first) { return alCons(alHead(xs), acc) }; return alCons(alHead(xs), alCons(sep, acc)) }()
		return joinStrLoop(alTail(xs), sep, nil, nextAcc)
	}
}

// Join string list xs with separator sep.
// local
func joinStr(xs []string, sep string) string {
	return joinStrLoop(xs, sep, true, nil)
}

// Format a symbol or fallback exit reason as a lowercase string.
// local
func reasonToStr(r AlSym) string {
	if alEq(r, alSym("normal")) {
		return "normal"
	} else if alEq(r, alSym("error")) {
		return "error"
	} else if alEq(r, alSym("noproc")) {
		return "noproc"
	} else if alEq(r, alSym("kill")) {
		return "kill"
	} else if alEq(r, alSym("killed")) {
		return "killed"
	} else if alEq(r, alSym("shutdown")) {
		return "shutdown"
	} else {
		return alStr(r)
	}
}

// Return non-negative elapsed milliseconds since start-ns using monotonic clock.
// local
// !caps: !io
func elapsedMs(startNs int64) int64 {
	d := alDiv((sysTimeNs() - startNs), 1000000)
	if (d < 0) {
		return 0
	} else {
		return d
	}
}

// Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy).
// local
// !caps: !fs-ro
func generateKillToken() string {
	raw := ws.acrWsRandBytes(16)
	return bytesToHex(raw)
}

// Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format.
// local
func parsePidParts(s ObsPidKey) struct{ Head int64; Tail int64 } {
	n := alLen(s)
	if ((n < 10) || (!(alEqual(alSub(s, 0, 6), "#<pid:"))) || (!(alAt(s, alWrap((n - 1))) == 62))) {
		return struct{ Head int64; Tail int64 }{Head: -1, Tail: -1}
	} else {
		dot := stringFind(s, ".", 6)
		if ((dot <= 6) || (dot >= alWrap((n - 1)))) {
			return struct{ Head int64; Tail int64 }{Head: -1, Tail: -1}
		} else {
			nodeId := parseNonnegI64(alSub(s, 6, dot))
			localId := parseNonnegI64(alSub(s, alWrap((dot + 1)), alWrap((n - 1))))
			if ((nodeId < 0) || (localId < 0)) {
				return struct{ Head int64; Tail int64 }{Head: -1, Tail: -1}
			} else {
				return struct{ Head int64; Tail int64 }{Head: nodeId, Tail: localId}
			}
		}
	}
}

// Create an empty bounded EventRing with capacity clamped to at least 1.
// local
func makeEmptyRing(cap_2 int64) EventRing {
	return makeEventring(func() any { if (cap_2 < 1) { return 1 }; return cap_2 }(), 1, map[any]any{})
}

// Push a new event into ring, overwriting the oldest slot once capacity is reached.
// local
func ringPush(ring EventRing, tsMs int64, kind string, pidId int64, name string, detail string, latencyUs int64) struct{ Head EventRing; Tail ObsEvent } {
	cap_2 := eventringCap(ring)
	seq := eventringNextSeq(ring)
	slot := alMod(alWrap((seq - 1)), cap_2)
	ev := makeObsevent(seq, tsMs, kind, pidId, name, detail, latencyUs)
	newSlots := alPut(eventringSlots(ring), slot, ev)
	return struct{ Head EventRing; Tail ObsEvent }{Head: makeEventring(cap_2, alWrap((seq + 1)), newSlots), Tail: ev}
}

// Collect retained ring events from seq cur up to end-seq in chronological order.
// local
func ringCollectLoop(slots map[int64]ObsEvent, cap_2 int64, cur int64, endSeq int64, acc []ObsEvent) []ObsEvent {
	if (cur > endSeq) {
		return reverse(acc)
	} else {
		slot := alMod(alWrap((cur - 1)), cap_2)
		if alHas(slots, slot) {
			return ringCollectLoop(slots, cap_2, alWrap((cur + 1)), endSeq, alCons(slots[slot], acc))
		} else {
			return ringCollectLoop(slots, cap_2, alWrap((cur + 1)), endSeq, acc)
		}
	}
}

// Return all retained events in chronological order (oldest retained to newest).
// local
func ringToList(ring EventRing) []ObsEvent {
	cap_2 := eventringCap(ring)
	total := alWrap((eventringNextSeq(ring) - 1))
	cnt := func() any { if (total < cap_2) { return total }; return cap_2 }()
	startSeq := alWrap((alWrap((total - cnt)) + 1))
	if (cnt <= 0) {
		return nil
	} else {
		return ringCollectLoop(eventringSlots(ring), cap_2, startSeq, total, nil)
	}
}

// Return the current number of events stored in ring (<= cap).
// local
func ringCount(ring EventRing) int64 {
	total := alWrap((eventringNextSeq(ring) - 1))
	cap_2 := eventringCap(ring)
	if (total < cap_2) {
		return total
	} else {
		return cap_2
	}
}

// Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order.
// local
func filterLiveDeadIds(procs map[int64]ObsProcess, xs []int64, acc []int64, cnt int64) struct{ Head []int64; Tail int64 } {
	if (xs == nil) {
		return struct{ Head []int64; Tail int64 }{Head: reverse(acc), Tail: cnt}
	} else {
		id := alHead(xs)
		if (alHas(procs, id) && (!(alEq(obsprocessStatus(procs[id]), alSym("alive"))))) {
			return filterLiveDeadIds(procs, alTail(xs), alCons(id, acc), alWrap((cnt + 1)))
		} else {
			return filterLiveDeadIds(procs, alTail(xs), acc, cnt)
		}
	}
}

// Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0.
// local
func compactDeadQueue(procs map[int64]ObsProcess, p2id map[ObsPidKey]int64, head []int64, tail []int64, cnt int64, qLen int64, maxDead int64) DeadQueue {
	if (cnt <= 0) {
		return makeDeadqueue(procs, p2id, nil, nil, 0, 0)
	} else if (qLen <= alWrap((2 * maxDead))) {
		return makeDeadqueue(procs, p2id, head, tail, cnt, qLen)
	} else {
		ordered := append(head, reverse(tail))
		kept := filterLiveDeadIds(procs, ordered, nil, 0)
		return makeDeadqueue(procs, p2id, alHead(kept), nil, alTail(kept), alTail(kept))
	}
}

// Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact.
// local
func evictDeadLoop(procs map[int64]ObsProcess, p2id map[ObsPidKey]int64, head []int64, tail []int64, cnt int64, qLen int64, maxDead int64) DeadQueue {
	if (cnt <= maxDead) {
		return compactDeadQueue(procs, p2id, head, tail, cnt, qLen, maxDead)
	} else if (!(head == nil)) {
		id := alHead(head)
		rest := alTail(head)
		q1 := func() any { if (qLen > 0) { return alWrap((qLen - 1)) }; return 0 }()
		if (alHas(procs, id) && (!(alEq(obsprocessStatus(procs[id]), alSym("alive"))))) {
			p := procs[id]
			pid := obsprocessPid(p)
			procs1 := alDel(procs, id)
			p2id1 := func() any { if (alHas(p2id, pid) && (p2id[pid] == id)) { return alDel(p2id, pid) }; return p2id }()
			return evictDeadLoop(procs1, p2id1, rest, tail, alWrap((cnt - 1)), q1, maxDead)
		} else {
			return evictDeadLoop(procs, p2id, rest, tail, cnt, q1, maxDead)
		}
	} else if (!(tail == nil)) {
		return evictDeadLoop(procs, p2id, reverse(tail), nil, cnt, qLen, maxDead)
	} else {
		return makeDeadqueue(procs, p2id, nil, nil, 0, 0)
	}
}

// Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order.
// local
func filterLiveDeadSupIds(sups map[int64]ObsSupNode, xs []int64, acc []int64, cnt int64) struct{ Head []int64; Tail int64 } {
	if (xs == nil) {
		return struct{ Head []int64; Tail int64 }{Head: reverse(acc), Tail: cnt}
	} else {
		sid := alHead(xs)
		if (alHas(sups, sid) && alEqual(obssupnodeHealth(sups[sid]), "dead")) {
			return filterLiveDeadSupIds(sups, alTail(xs), alCons(sid, acc), alWrap((cnt + 1)))
		} else {
			return filterLiveDeadSupIds(sups, alTail(xs), acc, cnt)
		}
	}
}

// Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0.
// local
func compactDeadSupQueue(sups map[int64]ObsSupNode, sp2id map[ObsPidKey]int64, head []int64, tail []int64, cnt int64, qLen int64, maxDead int64) SupDeadQueue {
	if (cnt <= 0) {
		return makeSupdeadqueue(sups, sp2id, nil, nil, 0, 0)
	} else if (qLen <= alWrap((2 * maxDead))) {
		return makeSupdeadqueue(sups, sp2id, head, tail, cnt, qLen)
	} else {
		ordered := append(head, reverse(tail))
		kept := filterLiveDeadSupIds(sups, ordered, nil, 0)
		return makeSupdeadqueue(sups, sp2id, alHead(kept), nil, alTail(kept), alTail(kept))
	}
}

// Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups.
// local
func evictDeadSupsLoop(sups map[int64]ObsSupNode, sp2id map[ObsPidKey]int64, head []int64, tail []int64, cnt int64, qLen int64, maxDead int64) SupDeadQueue {
	if (cnt <= maxDead) {
		return compactDeadSupQueue(sups, sp2id, head, tail, cnt, qLen, maxDead)
	} else if (!(head == nil)) {
		sid := alHead(head)
		rest := alTail(head)
		q1 := func() any { if (qLen > 0) { return alWrap((qLen - 1)) }; return 0 }()
		if (alHas(sups, sid) && alEqual(obssupnodeHealth(sups[sid]), "dead")) {
			sn := sups[sid]
			spid := obssupnodePid(sn)
			sups1 := alDel(sups, sid)
			sp2id1 := func() any { if (alHas(sp2id, spid) && (sp2id[spid] == sid)) { return alDel(sp2id, spid) }; return sp2id }()
			return evictDeadSupsLoop(sups1, sp2id1, rest, tail, alWrap((cnt - 1)), q1, maxDead)
		} else {
			return evictDeadSupsLoop(sups, sp2id, rest, tail, cnt, q1, maxDead)
		}
	} else if (!(tail == nil)) {
		return evictDeadSupsLoop(sups, sp2id, reverse(tail), nil, cnt, qLen, maxDead)
	} else {
		return makeSupdeadqueue(sups, sp2id, nil, nil, 0, 0)
	}
}

// Split a list of i64 keys into two halves for tail-recursive merge sort.
// local
func splitI64List(xs []int64, a []int64, b []int64) struct{ Head []int64; Tail []int64 } {
	if (xs == nil) {
		return struct{ Head []int64; Tail []int64 }{Head: a, Tail: b}
	} else {
		return splitI64List(alTail(xs), b, alCons(alHead(xs), a))
	}
}

// Merge two ascending lists of i64 into ascending order using tail recursion.
// local
func mergeI64Lists(a []int64, b []int64, acc []int64) []int64 {
	if (a == nil) {
		return append(reverse(acc), b)
	} else if (b == nil) {
		return append(reverse(acc), a)
	} else if (alHead(a) <= alHead(b)) {
		return mergeI64Lists(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return mergeI64Lists(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn.
// local
func sortI64List(xs []int64) []int64 {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		halves := splitI64List(xs, nil, nil)
		return mergeI64Lists(sortI64List(alHead(halves)), sortI64List(alTail(halves)), nil)
	}
}

// Collect processes for sorted ascending IDs from procs map.
// local
func collectProcsByIds(procs map[int64]ObsProcess, ids []int64, acc []ObsProcess) []ObsProcess {
	if (ids == nil) {
		return reverse(acc)
	} else if alHas(procs, alHead(ids)) {
		return collectProcsByIds(procs, alTail(ids), alCons(procs[alHead(ids)], acc))
	} else {
		return collectProcsByIds(procs, alTail(ids), acc)
	}
}

// Return all tracked processes ordered by registration ID.
// local
func stateProcesses(st ObsState) []ObsProcess {
	procs := obsstateProcs(st)
	return collectProcsByIds(procs, sortI64List(mapKeys(procs)), nil)
}

// Collect supervisor nodes for sorted ascending IDs from sups map.
// local
func collectSupsByIds(sups map[int64]ObsSupNode, ids []int64, acc []ObsSupNode) []ObsSupNode {
	if (ids == nil) {
		return reverse(acc)
	} else if alHas(sups, alHead(ids)) {
		return collectSupsByIds(sups, alTail(ids), alCons(sups[alHead(ids)], acc))
	} else {
		return collectSupsByIds(sups, alTail(ids), acc)
	}
}

// Return all tracked supervisor nodes ordered by registration ID.
// local
func stateSupervisors(st ObsState) []ObsSupNode {
	sups := obsstateSups(st)
	return collectSupsByIds(sups, sortI64List(mapKeys(sups)), nil)
}

// Count live and dead processes in procs list as (live . dead).
// local
func countStatusLoop(ps []ObsProcess, live int64, dead int64) struct{ Head int64; Tail int64 } {
	if (ps == nil) {
		return struct{ Head int64; Tail int64 }{Head: live, Tail: dead}
	} else if alEq(obsprocessStatus(alHead(ps)), alSym("alive")) {
		return countStatusLoop(alTail(ps), alWrap((live + 1)), dead)
	} else {
		return countStatusLoop(alTail(ps), live, alWrap((dead + 1)))
	}
}

// Compute an ObsSummary snapshot from current engine state and monotonic elapsed time.
// local
func computeSummary(st ObsState, nowMs int64) ObsSummary {
	ps := stateProcesses(st)
	ld := countStatusLoop(ps, 0, 0)
	live := alHead(ld)
	dead := alTail(ld)
	ring := obsstateRing(st)
	totalEv := alWrap((eventringNextSeq(ring) - 1))
	evCnt := ringCount(ring)
	evCap := eventringCap(ring)
	totalMsgs := obsstateTotalMessages(st)
	tput := func() any { if (nowMs > 0) { return alDiv((totalMsgs * 1000), nowMs) }; return 0 }()
	supCnt := alLen(obsstateSups(st))
	wsCnt := alLen(obsstateWsSubs(st))
	return makeObssummary(
		live,
		dead,
		obsstateCrashes(st),
		alWrap((live + dead)),
		totalMsgs,
		totalEv,
		evCnt,
		evCap,
		nowMs,
		tput,
		supCnt,
		wsCnt,
	)
}

// Serialize a list of strings as a JSON string array.
// local
func jsonStrListLoop(xs []string, acc []string) string {
	if (xs == nil) {
		return alCat("[", joinStr(reverse(acc), ","), "]")
	} else {
		return jsonStrListLoop(alTail(xs), alCons(jsonStr(alHead(xs)), acc))
	}
}

// Build static JSON field prefixes; values must already be JSON-encoded expressions.
// macro
func obsJsonObject(fields ...any) any {
	parts := func(loop any, remaining any, prefix any, acc any) any {
		if (remaining == nil) {
			return reverse(alCons("}", acc))
		} else {
			field := alHead(remaining)
			return loop(
				loop,
				alTail(remaining),
				",",
				alCons(alHead(alTail(field)), alCons(alCat(prefix, "\"", alHead(field), "\":"), acc)),
			)
		}
	}
	if (fields == nil) {
		return "{}"
	} else {
		return alQuasiquote(alList(alSym("bytes-concat"), alList(alSym("list"), alUnquoteSplice(parts(parts, fields, "{", nil)))))
	}
}

// Serialize an ObsSummary record into a JSON object string.
// local
func summaryToJson(s ObsSummary, nodeName string, allowKill bool) string {
	return obsJsonObject(
		"node"(jsonStr(nodeName)),
		"live"(alStr(obssummaryLive(s))),
		"dead"(alStr(obssummaryDead(s))),
		"crashes"(alStr(obssummaryCrashes(s))),
		"total_registered"(alStr(obssummaryTotalRegistered(s))),
		"total_messages"(alStr(obssummaryTotalMessages(s))),
		"total_events"(alStr(obssummaryTotalEvents(s))),
		"event_count"(alStr(obssummaryEventCount(s))),
		"event_cap"(alStr(obssummaryEventCap(s))),
		"uptime_ms"(alStr(obssummaryUptimeMs(s))),
		"throughput_per_sec"(alStr(obssummaryThroughputPerSec(s))),
		"supervisors"(alStr(obssummarySupervisors(s))),
		"ws_clients"(alStr(obssummaryWsClients(s))),
		"allow_kill"(func() any { if alTruthy(allowKill) { return "true" }; return "false" }()),
	)
}

// Serialize one ObsProcess record into a JSON object string with live uptime calculation.
// local
func processToJson(p ObsProcess, nowMs int64) string {
	aliveP := alEq(obsprocessStatus(p), alSym("alive"))
	endMs := func() any { if alTruthy(aliveP) { return nowMs }; return obsprocessExitedMs(p) }()
	up0 := alWrap((endMs - obsprocessRegisteredMs(p)))
	upMs := func() any { if (up0 < 0) { return 0 }; return up0 }()
	return obsJsonObject(
		"id"(alStr(obsprocessId(p))),
		"pid"(jsonStr(alCat("pid#", alStr(obsprocessId(p))))),
		"name"(jsonStr(obsprocessName(p))),
		"status"(jsonStr(func() any { if alTruthy(aliveP) { return "alive" }; return "dead" }())),
		"role"(jsonStr(obsprocessRole(p))),
		"tags"(jsonStrListLoop(obsprocessTags(p), nil)),
		"msg_count"(alStr(obsprocessMsgCount(p))),
		"latency_us"(alStr(obsprocessLatencyUs(p))),
		"uptime_ms"(alStr(upMs)),
		"registered_ms"(alStr(obsprocessRegisteredMs(p))),
		"exited_ms"(alStr(obsprocessExitedMs(p))),
		"exit_reason"(jsonStr(obsprocessExitReason(p))),
	)
}

// Serialize a list of ObsProcess records into a JSON array string.
// local
func processesToJsonLoop(ps []ObsProcess, nowMs int64, acc []string) string {
	if (ps == nil) {
		return alCat("[", joinStr(reverse(acc), ","), "]")
	} else {
		return processesToJsonLoop(alTail(ps), nowMs, alCons(processToJson(alHead(ps), nowMs), acc))
	}
}

// Serialize one ObsEvent record into a JSON object string.
// local
func eventToJson(ev ObsEvent) string {
	return obsJsonObject(
		"seq"(alStr(obseventSeq(ev))),
		"ts_ms"(alStr(obseventTsMs(ev))),
		"kind"(jsonStr(obseventKind(ev))),
		"pid_id"(alStr(obseventPidId(ev))),
		"name"(jsonStr(obseventName(ev))),
		"detail"(jsonStr(obseventDetail(ev))),
		"latency_us"(alStr(obseventLatencyUs(ev))),
	)
}

// Serialize a list of ObsEvent records into a JSON array string.
// local
func eventsToJsonLoop(evs []ObsEvent, acc []string) string {
	if (evs == nil) {
		return alCat("[", joinStr(reverse(acc), ","), "]")
	} else {
		return eventsToJsonLoop(alTail(evs), alCons(eventToJson(alHead(evs)), acc))
	}
}

// Serialize child process references for a supervisor node as JSON objects.
// local
func supChildProcsJson(childIds []int64, procs map[int64]ObsProcess, acc []string) string {
	if (childIds == nil) {
		return alCat("[", joinStr(reverse(acc), ","), "]")
	} else {
		cid := alHead(childIds)
		item := func() any {
			if alHas(procs, cid) {
				p := procs[cid]
				return bytesConcat(
					[]any{
						"{\"id\":",
						alStr(cid),
						",\"name\":",
						jsonStr(obsprocessName(p)),
						",\"status\":",
						jsonStr(func() any { if alEq(obsprocessStatus(p), alSym("alive")) { return "alive" }; return "dead" }()),
						",\"role\":",
						jsonStr(obsprocessRole(p)),
						"}",
					},
				)
			} else {
				return bytesConcat(
					[]any{
						"{\"id\":",
						alStr(cid),
						",\"name\":",
						jsonStr(alCat("actor#", alStr(cid))),
						",\"status\":\"unknown\",\"role\":\"actor\"}",
					},
				)
			}
		}()
		return supChildProcsJson(alTail(childIds), procs, alCons(item, acc))
	}
}

// Filter supervisor nodes whose parent-id equals target-parent.
// local
func filterChildSups(nodes []ObsSupNode, targetParent int64, acc []ObsSupNode) []ObsSupNode {
	if (nodes == nil) {
		return reverse(acc)
	} else {
		n := alHead(nodes)
		if (obssupnodeParentId(n) == targetParent) {
			return filterChildSups(alTail(nodes), targetParent, alCons(n, acc))
		} else {
			return filterChildSups(alTail(nodes), targetParent, acc)
		}
	}
}

// Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety).
// local
func supNodeToJson(node ObsSupNode, allSups []ObsSupNode, procs map[int64]ObsProcess, depth int64) string {
	subSups := func() any { if (depth <= 0) { return nil }; return filterChildSups(allSups, obssupnodeId(node), nil) }()
	subJson := supListToJson(subSups, allSups, procs, alWrap((depth - 1)), nil)
	return bytesConcat(
		[]any{
			"{\"id\":",
			alStr(obssupnodeId(node)),
			",\"pid\":",
			jsonStr(alCat("sup#", alStr(obssupnodeId(node)))),
			",\"name\":",
			jsonStr(obssupnodeName(node)),
			",\"strategy\":",
			jsonStr(obssupnodeStrategy(node)),
			",\"parent_id\":",
			alStr(obssupnodeParentId(node)),
			",\"restarts\":",
			alStr(obssupnodeRestarts(node)),
			",\"health\":",
			jsonStr(obssupnodeHealth(node)),
			",\"children\":",
			supChildProcsJson(obssupnodeChildren(node), procs, nil),
			",\"sub_supervisors\":",
			subJson,
			"}",
		},
	)
}

// Serialize a list of supervisor nodes into a JSON array string.
// local
func supListToJson(nodes []ObsSupNode, allSups []ObsSupNode, procs map[int64]ObsProcess, depth int64, acc []string) string {
	if (nodes == nil) {
		return alCat("[", joinStr(reverse(acc), ","), "]")
	} else {
		return supListToJson(
			alTail(nodes),
			allSups,
			procs,
			depth,
			alCons(supNodeToJson(alHead(nodes), allSups, procs, depth), acc),
		)
	}
}

// Serialize the full supervisor topology starting from root supervisors (parent-id == 0).
// local
func treeToJson(st ObsState) string {
	allSups := stateSupervisors(st)
	roots := filterChildSups(allSups, 0, nil)
	return supListToJson(roots, allSups, obsstateProcs(st), 16, nil)
}

// Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh.
// local
func snapshotToJson(st ObsState, nowMs int64) string {
	opts := obsstateOpts(st)
	sum := computeSummary(st, nowMs)
	ps := stateProcesses(st)
	evs := ringToList(obsstateRing(st))
	return bytesConcat(
		[]any{
			"{\"type\":\"snapshot\",\"summary\":",
			summaryToJson(sum, obsoptsNodeName(opts), obsoptsAllowKill(opts)),
			",\"processes\":",
			processesToJsonLoop(ps, nowMs, nil),
			",\"tree\":",
			treeToJson(st),
			",\"events\":",
			eventsToJsonLoop(evs, nil),
			"}",
		},
	)
}

// Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine.
// local
// !caps: (!actors !try)
func trySendWs(sub AlPid[WsSubCmd], msg WsSubCmd) bool {
	r := xaTry(
		func() bool {
			send(sub, msg)
			return true
		},
	)
	return (vecp(r) && alEq(alAt(r, 0), alSym("ok")))
}

// Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine.
// local
// !caps: (!actors !try)
func trySendReply(replyTo AlPid[ObsReply], rep ObsReply) bool {
	r := xaTry(
		func() bool {
			send(replyTo, rep)
			return true
		},
	)
	return (vecp(r) && alEq(alAt(r, 0), alSym("ok")))
}

// Safely send a command to the observer engine actor, returning nil if send raises.
// local
// !caps: (!actors !try)
func trySendEngine(engine AlPid[ObsCmd], cmd ObsCmd) bool {
	r := xaTry(
		func() bool {
			send(engine, cmd)
			return true
		},
	)
	return (vecp(r) && alEq(alAt(r, 0), alSym("ok")))
}

// Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends.
// local
// !caps: (!actors !try)
func wsBroadcastLoop(keys []ObsPidKey, subs map[ObsPidKey]struct{ Head AlPid[WsSubCmd]; Tail int64 }, payload string) map[ObsPidKey]struct{ Head AlPid[WsSubCmd]; Tail int64 } {
	if (keys == nil) {
		return subs
	} else {
		k := alHead(keys)
		if (!(alHas(subs, k))) {
			return wsBroadcastLoop(alTail(keys), subs, payload)
		} else {
			ent := subs[k]
			sub := alHead(ent)
			inflight := alTail(ent)
			if (inflight >= 64) {
				return wsBroadcastLoop(alTail(keys), subs, payload)
			} else if alTruthy(trySendWs(sub, WsPushJson{Payload: payload})) {
				return wsBroadcastLoop(alTail(keys), alPut(subs, k, alCons(sub, alWrap((inflight + 1)))), payload)
			} else {
				return wsBroadcastLoop(alTail(keys), alDel(subs, k), payload)
			}
		}
	}
}

// Broadcast a newly recorded event to all WS clients, returning the updated subscriber map.
// local
// !caps: (!actors !try)
func broadcastEvent(st ObsState, ev ObsEvent) ObsState {
	subs := obsstateWsSubs(st)
	if (alLen(subs) == 0) {
		return st
	} else {
		subs1 := wsBroadcastLoop(
			mapKeys(subs),
			subs,
			alCat("{\"type\":\"event\",\"event\":", eventToJson(ev), "}"),
		)
		return obsstateWithWsSubs(st, subs1)
	}
}

// Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown.
// local
// !caps: (!actors !try)
func wsStopAllLoop(keys []ObsPidKey, subs map[ObsPidKey]struct{ Head AlPid[WsSubCmd]; Tail int64 }) bool {
	if (keys == nil) {
		return true
	} else {
		if alHas(subs, alHead(keys)) {
			trySendWs(alHead(subs[alHead(keys)]), WsSubStop{})
		}
		return wsStopAllLoop(alTail(keys), subs)
	}
}

// Safely send a control message to a per-target watch/kill proxy actor without crashing the engine.
// local
// !caps: (!actors !try)
func trySendProxy(px AlPid[ObsProxyCmd], cmd ObsProxyCmd) bool {
	r := xaTry(
		func() bool {
			send(px, cmd)
			return true
		},
	)
	return (vecp(r) && alEq(alAt(r, 0), alSym("ok")))
}

// Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request.
// local
// !caps: !actors
func obsProxyArmed[M any](target AlPid[M], engine AlPid[ObsCmd], key ObsPidKey, mref int64) AlSym {
	__xar_msg := alRecv() // recv-match
	if _, ok := __xar_msg.(ObsProxyKill); ok {
		sup.exitActor(target, alSym("kill"))
		return obsProxyArmed(target, engine, key, mref)
	}
	if _, ok := __xar_msg.(ObsProxyStop); ok {
		if (mref > 0) {
			__acr_rt_demonitor(mref)
		}
		return alSym("stopped")
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if (alEqual(p, target) && symbolp(reason)) {
			send(engine, ObsTargetDown{Target: key, Reason: reason})
			return alSym("target-down")
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("exit")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if (alEqual(p, target) && symbolp(reason)) {
			send(engine, ObsTargetDown{Target: key, Reason: reason})
			return alSym("target-down")
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym(":down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) &&
				(alIsPair(alTail(alTail(alTail(__xar_msg)))) &&
					(alTail(alTail(alTail(alTail(__xar_msg)))) == nil))))) {
		_ref := alHead(alTail(__xar_msg))
		_ = _ref
		p := alHead(alTail(alTail(__xar_msg)))
		_ = p
		reason := alHead(alTail(alTail(alTail(__xar_msg))))
		_ = reason
		if (alEqual(p, target) && symbolp(reason)) {
			send(engine, ObsTargetDown{Target: key, Reason: reason})
			return alSym("target-down")
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, engine) {
			if (mref > 0) {
				__acr_rt_demonitor(mref)
			}
			return alSym("engine-down")
		}
	}
	panic("non-exhaustive")
}

// Spawn a typed watcher/kill proxy for caller actor target: installs (monitor target) synchronously before
// returning (preventing 'noproc races on fast exits), then waits selectively for ObsProxyArm/ObsProxyStop so
// any early 'down notice stays queued in the proxy until the engine commits registration.
// local
// !caps: !actors
func spawnTargetProxy[M any](target AlPid[M], router AlPid[ObsCmd], key ObsPidKey) AlPid[ObsProxyCmd] {
	var caller AlPid[ObsProxyAck] = self()
	var px AlPid[ObsProxyCmd] = spawn(
		func() AlSym {
			mr := monitor(target)
			monitor(router)
			send(caller, ObsProxyReady{Proxy: self()})
			mref := func() any { if numberp(mr) { return alWrap((mr + 0)) }; return 0 }()
			__xar_msg := alRecv() // recv-match
			if __xar_v, ok := __xar_msg.(ObsProxyArm); ok {
				engine := __xar_v.Engine
				_ = engine
				monitor(engine)
				return obsProxyArmed(target, engine, key, mref)
			}
			if _, ok := __xar_msg.(ObsProxyStop); ok {
				if (mref > 0) {
					__acr_rt_demonitor(mref)
				}
				return alSym("stopped")
			}
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				p := alHead(alTail(__xar_msg))
				_ = p
				if alEqual(p, router) {
					if (mref > 0) {
						__acr_rt_demonitor(mref)
					}
					return alSym("router-down")
				}
			}
			panic("non-exhaustive")
		},
		nil,
	)
	__xar_msg := alRecvTimeout(5000) // recv-match
	if __xar_msg == nil {
		return px
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(ObsProxyReady); ok {
			p := __xar_v.Proxy
			_ = p
			if alEqual(p, px) {
				return px
			}
		}
		panic("non-exhaustive")
	}
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_demonitor) ref).
// Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
// local
// !caps: !actors
func __acr_rt_demonitor(ref int64) bool {
	_s := self()
	if alTruthy(pidp(_s)) {
		return (ref >= 0)
	} else {
		panic("non-exhaustive")
	}
}

// Return t iff target is still referenced by processes, supervisors, or active WS subscribers.
// local
func targetStillTrackedP(st ObsState, target ObsPidKey) bool {
	return (alHas(obsstatePidToId(st), target) ||
		alHas(obsstateSupPidToId(st), target) ||
		alHas(obsstateWsSubs(st), target))
}

// Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring.
// local
// !caps: (!actors !try)
func ensureMonitored(mon map[ObsPidKey]AlPid[ObsProxyCmd], target ObsPidKey, proxy AlPid[ObsProxyCmd], engine AlPid[ObsCmd]) map[ObsPidKey]AlPid[ObsProxyCmd] {
	if alHas(mon, target) {
		trySendProxy(proxy, ObsProxyStop{})
		return mon
	} else {
		trySendProxy(proxy, ObsProxyArm{Engine: engine})
		return alNarrow[map[ObsPidKey]AlPid[ObsProxyCmd]](alPut(mon, target, proxy))
	}
}

// Release the watch proxy for target cleanly (stops the proxy and removes its map entry).
// local
// !caps: (!actors !try)
func unwatchTarget(mon map[ObsPidKey]AlPid[ObsProxyCmd], target ObsPidKey) map[ObsPidKey]AlPid[ObsProxyCmd] {
	if (!(alHas(mon, target))) {
		return mon
	} else {
		trySendProxy(mon[target], ObsProxyStop{})
		return alNarrow[map[ObsPidKey]AlPid[ObsProxyCmd]](alDel(mon, target))
	}
}

// Stop all active watch proxies on observer engine shutdown.
// local
// !caps: (!actors !try)
func unwatchAllLoop(ks []ObsPidKey, mon map[ObsPidKey]AlPid[ObsProxyCmd]) bool {
	if (ks == nil) {
		return true
	} else {
		if alHas(mon, alHead(ks)) {
			trySendProxy(mon[alHead(ks)], ObsProxyStop{})
		}
		return unwatchAllLoop(alTail(ks), mon)
	}
}

// Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs.
// local
// !caps: (!io !actors !try)
func handleDownNotice(st ObsState, deadPid ObsPidKey, reason AlSym) ObsState {
	nowMs := elapsedMs(obsstateStartNs(st))
	rstr := reasonToStr(reason)
	isCrash := ((!(alEq(reason, alSym("normal")))) && (!(alEq(reason, alSym("shutdown")))))
	mon0 := obsstateMonitored(st)
	mon1 := unwatchTarget(mon0, deadPid)
	subs0 := obsstateWsSubs(st)
	subs1 := func() any { if alHas(subs0, deadPid) { return alDel(subs0, deadPid) }; return subs0 }()
	st0 := obsstateWithMonitored(obsstateWithWsSubs(st, subs1), mon1)
	p2id := obsstatePidToId(st0)
	procs0 := obsstateProcs(st0)
	st1 := func() any {
		if alHas(p2id, deadPid) {
			id := alGet(p2id, deadPid)
			if alHas(procs0, id) {
				p := alGet(procs0, id)
				wasAlive := alEq(obsprocessStatus(p), alSym("alive"))
				if (!alTruthy(wasAlive)) {
					return st0
				} else {
					p2 := makeObsprocess(
						obsprocessId(p),
						obsprocessPid(p),
						obsprocessName(p),
						alSym("dead"),
						obsprocessRole(p),
						obsprocessTags(p),
						obsprocessMsgCount(p),
						obsprocessLatencyUs(p),
						obsprocessRegisteredMs(p),
						nowMs,
						rstr,
					)
					dq := evictDeadLoop(
						alPut(procs0, id, p2),
						p2id,
						obsstateDeadHead(st0),
						alCons(id, obsstateDeadTail(st0)),
						alWrap((obsstateDeadCount(st0) + 1)),
						alWrap((obsstateDeadQLen(st0) + 1)),
						obsstateMaxDead(st0),
					)
					evKind := func() any { if alTruthy(isCrash) { return "crash" }; return "exit" }()
					pr := ringPush(obsstateRing(st0), nowMs, evKind, id, obsprocessName(p), rstr, 0)
					newCrashes := func() any { if alTruthy(isCrash) { return alWrap((obsstateCrashes(st0) + 1)) }; return obsstateCrashes(st0) }()
					nextSt := makeObsstate(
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
						alHead(pr),
						obsstateTotalMessages(st0),
						newCrashes,
						subs1,
					)
					return broadcastEvent(nextSt, alTail(pr))
				}
			} else {
				return st0
			}
		} else {
			return st0
		}
	}()
	sp2id := obsstateSupPidToId(st1)
	sups0 := obsstateSups(st1)
	if alHas(sp2id, deadPid) {
		sid := alGet(sp2id, deadPid)
		if alHas(sups0, sid) {
			sn := alGet(sups0, sid)
			if alEqual(obssupnodeHealth(sn), "dead") {
				return st1
			} else {
				sn2 := obssupnodeWithHealth(sn, "dead")
				sdq := evictDeadSupsLoop(
					alPut(sups0, sid, sn2),
					sp2id,
					obsstateSupDeadHead(st1),
					alCons(sid, obsstateSupDeadTail(st1)),
					alWrap((obsstateSupDeadCount(st1) + 1)),
					alWrap((obsstateSupDeadQLen(st1) + 1)),
					obsstateMaxDeadSups(st1),
				)
				pr := ringPush(
					obsstateRing(st1),
					nowMs,
					func() any { if alTruthy(isCrash) { return "crash" }; return "exit" }(),
					sid,
					obssupnodeName(sn),
					alCat("supervisor:", rstr),
					0,
				)
				nextSt := makeObsstate(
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
					alHead(pr),
					obsstateTotalMessages(st1),
					obsstateCrashes(st1),
					obsstateWsSubs(st1),
				)
				return broadcastEvent(nextSt, alTail(pr))
			}
		} else {
			return st1
		}
	} else {
		return st1
	}
}

// Handle ObsReg: assign/update process entry, deduplicate watches, preserve dead status on re-reg.
// local
// !caps: (!io !actors !try)
func handleReg(st ObsState, replyTo AlPid[ObsReply], ref int64, target ObsPidKey, proxy AlPid[ObsProxyCmd], name string, role string, tags []string) ObsState {
	nowMs := elapsedMs(obsstateStartNs(st))
	p2id := obsstatePidToId(st)
	procs0 := obsstateProcs(st)
	existing := alHas(p2id, target)
	id := func() any { if alTruthy(existing) { return alGet(p2id, target) }; return obsstateNextId(st) }()
	nextId := func() any { if alTruthy(existing) { return obsstateNextId(st) }; return alWrap((id + 1)) }()
	oldP := func() any { if (alTruthy(existing) && alHas(procs0, id)) { return alGet(procs0, id) }; return nil }()
	wasDead := ((!(oldP == nil)) && (!(alEq(obsprocessStatus(oldP), alSym("alive")))))
	proc := func() any {
		if alTruthy(wasDead) {
			return makeObsprocess(
				id,
				target,
				name,
				alSym("dead"),
				role,
				tags,
				obsprocessMsgCount(oldP),
				obsprocessLatencyUs(oldP),
				obsprocessRegisteredMs(oldP),
				obsprocessExitedMs(oldP),
				obsprocessExitReason(oldP),
			)
		} else {
			return makeObsprocess(id, target, name, alSym("alive"), role, tags, 0, 0, nowMs, 0, "")
		}
	}()
	mon1 := func() any {
		if alTruthy(wasDead) {
			trySendProxy(proxy, ObsProxyStop{})
			return obsstateMonitored(st)
		} else {
			return ensureMonitored(obsstateMonitored(st), target, proxy, self())
		}
	}()
	pr := ringPush(obsstateRing(st), nowMs, "register", id, name, role, 0)
	st1 := makeObsstate(
		obsstateStartNs(st),
		obsstateOpts(st),
		obsstateHttpPort(st),
		obsstateMyNode(st),
		nextId,
		obsstateNextSupId(st),
		alPut(procs0, id, proc),
		alPut(p2id, target, id),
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
		alHead(pr),
		obsstateTotalMessages(st),
		obsstateCrashes(st),
		obsstateWsSubs(st),
	)
	nextSt := broadcastEvent(st1, alTail(pr))
	trySendReply(replyTo, ObsIdReply{Ref: ref, Id: id})
	return nextSt
}

// Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused.
// local
// !caps: (!io !actors !try)
func handleUnreg(st ObsState, replyTo AlPid[ObsReply], ref int64, target ObsPidKey) ObsState {
	p2id := obsstatePidToId(st)
	if (!(alHas(p2id, target))) {
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: nil})
		return st
	} else {
		nowMs := elapsedMs(obsstateStartNs(st))
		id := alGet(p2id, target)
		procs0 := obsstateProcs(st)
		hasP := alHas(procs0, id)
		oldP := func() any { if alTruthy(hasP) { return alGet(procs0, id) }; return nil }()
		pname := func() any { if (oldP == nil) { return "" }; return obsprocessName(oldP) }()
		wasDead := ((!(oldP == nil)) && (!(alEq(obsprocessStatus(oldP), alSym("alive")))))
		dc1 := func() any { if (alTruthy(wasDead) && (obsstateDeadCount(st) > 0)) { return alWrap((obsstateDeadCount(st) - 1)) }; return obsstateDeadCount(st) }()
		procs1 := func() any { if alTruthy(hasP) { return alDel(procs0, id) }; return procs0 }()
		p2id1 := alDel(p2id, target)
		dq := compactDeadQueue(
			procs1,
			p2id1,
			obsstateDeadHead(st),
			obsstateDeadTail(st),
			dc1,
			obsstateDeadQLen(st),
			obsstateMaxDead(st),
		)
		stillTracked := (alHas(obsstateSupPidToId(st), target) || alHas(obsstateWsSubs(st), target))
		mon1 := func() any { if alTruthy(stillTracked) { return obsstateMonitored(st) }; return unwatchTarget(obsstateMonitored(st), target) }()
		pr := ringPush(obsstateRing(st), nowMs, "unregister", id, pname, "unregistered", 0)
		st1 := makeObsstate(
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
			alHead(pr),
			obsstateTotalMessages(st),
			obsstateCrashes(st),
			obsstateWsSubs(st),
		)
		nextSt := broadcastEvent(st1, alTail(pr))
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
		return nextSt
	}
}

// Handle ObsMetric: update message count and latency sample for target actor and global counter.
// local
// !caps: (!io !actors !try)
func handleMetric(st ObsState, replyTo AlPid[ObsReply], ref int64, target ObsPidKey, msgDelta int64, latencyUs int64) ObsState {
	p2id := obsstatePidToId(st)
	if (!(alHas(p2id, target))) {
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: nil})
		return st
	} else {
		id := alGet(p2id, target)
		procs0 := obsstateProcs(st)
		if (!(alHas(procs0, id))) {
			trySendReply(replyTo, ObsAck{Ref: ref, Ok: nil})
			return st
		} else {
			p := alGet(procs0, id)
			delta := func() any { if (msgDelta < 0) { return 0 }; return msgDelta }()
			lat := func() any { if (latencyUs < 0) { return 0 }; return latencyUs }()
			p2 := makeObsprocess(
				obsprocessId(p),
				obsprocessPid(p),
				obsprocessName(p),
				obsprocessStatus(p),
				obsprocessRole(p),
				obsprocessTags(p),
				alWrap((obsprocessMsgCount(p) + delta)),
				func() any { if (lat > 0) { return lat }; return obsprocessLatencyUs(p) }(),
				obsprocessRegisteredMs(p),
				obsprocessExitedMs(p),
				obsprocessExitReason(p),
			)
			nextSt := obsstateWithTotalMessages(
				obsstateWithProcs(st, alPut(procs0, id, p2)),
				alWrap((obsstateTotalMessages(st) + delta)),
			)
			trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
			return nextSt
		}
	}
}

// Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer.
// local
// !caps: (!io !actors !try)
func handleRecordEvent(st ObsState, replyTo AlPid[ObsReply], ref int64, kind string, pidId int64, name string, detail string, latencyUs int64) ObsState {
	nowMs := elapsedMs(obsstateStartNs(st))
	pr := ringPush(obsstateRing(st), nowMs, kind, pidId, name, detail, latencyUs)
	nextSt := broadcastEvent(obsstateWithRing(st, alHead(pr)), alTail(pr))
	trySendReply(replyTo, ObsIdReply{Ref: ref, Id: obseventSeq(alTail(pr))})
	return nextSt
}

// Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg.
// local
// !caps: (!io !actors !try)
func handleRegSup(st ObsState, replyTo AlPid[ObsReply], ref int64, supPid ObsPidKey, proxy AlPid[ObsProxyCmd], name string, strategy string, parentId int64, children []int64, restarts int64, health string) ObsState {
	nowMs := elapsedMs(obsstateStartNs(st))
	sp2id := obsstateSupPidToId(st)
	sups0 := obsstateSups(st)
	existing := alHas(sp2id, supPid)
	sid := func() any { if alTruthy(existing) { return alGet(sp2id, supPid) }; return obsstateNextSupId(st) }()
	nextSid := func() any { if alTruthy(existing) { return obsstateNextSupId(st) }; return alWrap((sid + 1)) }()
	oldSn := func() any { if (alTruthy(existing) && alHas(sups0, sid)) { return alGet(sups0, sid) }; return nil }()
	wasDead := ((!(oldSn == nil)) && alEqual(obssupnodeHealth(oldSn), "dead"))
	node := makeObssupnode(
		sid,
		supPid,
		name,
		strategy,
		parentId,
		children,
		restarts,
		func() any { if alTruthy(wasDead) { return "dead" }; return health }(),
	)
	mon1 := func() any {
		if alTruthy(wasDead) {
			trySendProxy(proxy, ObsProxyStop{})
			return obsstateMonitored(st)
		} else {
			return ensureMonitored(obsstateMonitored(st), supPid, proxy, self())
		}
	}()
	pr := ringPush(obsstateRing(st), nowMs, "supervisor", sid, name, strategy, 0)
	st1 := makeObsstate(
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
		alPut(sups0, sid, node),
		alPut(sp2id, supPid, sid),
		obsstateSupDeadHead(st),
		obsstateSupDeadTail(st),
		obsstateSupDeadCount(st),
		obsstateSupDeadQLen(st),
		obsstateMaxDeadSups(st),
		alHead(pr),
		obsstateTotalMessages(st),
		obsstateCrashes(st),
		obsstateWsSubs(st),
	)
	nextSt := broadcastEvent(st1, alTail(pr))
	trySendReply(replyTo, ObsIdReply{Ref: ref, Id: sid})
	return nextSt
}

// Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused.
// local
// !caps: (!io !actors !try)
func handleUnregSup(st ObsState, replyTo AlPid[ObsReply], ref int64, supPid ObsPidKey) ObsState {
	sp2id := obsstateSupPidToId(st)
	if (!(alHas(sp2id, supPid))) {
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: nil})
		return st
	} else {
		nowMs := elapsedMs(obsstateStartNs(st))
		sid := alGet(sp2id, supPid)
		sups0 := obsstateSups(st)
		hasSn := alHas(sups0, sid)
		oldSn := func() any { if alTruthy(hasSn) { return alGet(sups0, sid) }; return nil }()
		sname := func() any { if (oldSn == nil) { return "" }; return obssupnodeName(oldSn) }()
		wasDead := ((!(oldSn == nil)) && alEqual(obssupnodeHealth(oldSn), "dead"))
		sdc1 := func() any { if (alTruthy(wasDead) && (obsstateSupDeadCount(st) > 0)) { return alWrap((obsstateSupDeadCount(st) - 1)) }; return obsstateSupDeadCount(st) }()
		sups1 := func() any { if alTruthy(hasSn) { return alDel(sups0, sid) }; return sups0 }()
		sp2id1 := alDel(sp2id, supPid)
		sdq := compactDeadSupQueue(
			sups1,
			sp2id1,
			obsstateSupDeadHead(st),
			obsstateSupDeadTail(st),
			sdc1,
			obsstateSupDeadQLen(st),
			obsstateMaxDeadSups(st),
		)
		stillTracked := (alHas(obsstatePidToId(st), supPid) || alHas(obsstateWsSubs(st), supPid))
		mon1 := func() any { if alTruthy(stillTracked) { return obsstateMonitored(st) }; return unwatchTarget(obsstateMonitored(st), supPid) }()
		pr := ringPush(obsstateRing(st), nowMs, "unregister-supervisor", sid, sname, "unregistered", 0)
		st1 := makeObsstate(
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
			alHead(pr),
			obsstateTotalMessages(st),
			obsstateCrashes(st),
			obsstateWsSubs(st),
		)
		nextSt := broadcastEvent(st1, alTail(pr))
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
		return nextSt
	}
}

// Handle ObsRecordRestart: increment supervisor restart counter and append a restart event.
// local
// !caps: (!io !actors !try)
func handleRecordRestart(st ObsState, replyTo AlPid[ObsReply], ref int64, supId int64, detail string) ObsState {
	sups0 := obsstateSups(st)
	if (!(alHas(sups0, supId))) {
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: nil})
		return st
	} else {
		nowMs := elapsedMs(obsstateStartNs(st))
		sn := alGet(sups0, supId)
		sn2 := obssupnodeWithRestarts(sn, alWrap((obssupnodeRestarts(sn) + 1)))
		pr := ringPush(obsstateRing(st), nowMs, "restart", supId, obssupnodeName(sn), detail, 0)
		st1 := obsstateWithRing(obsstateWithSups(st, alPut(sups0, supId, sn2)), alHead(pr))
		nextSt := broadcastEvent(st1, alTail(pr))
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
		return nextSt
	}
}

// Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs.
// local
// !caps: (!io !actors !try)
func handleKillById(st ObsState, replyTo AlPid[ObsReply], ref int64, id int64, origin string) ObsState {
	if (!alTruthy(obsoptsAllowKill(obsstateOpts(st)))) {
		trySendReply(
			replyTo,
			ObsKillReply{Ref: ref, Status: 403, Json: "{\"ok\":false,\"error\":\"kill_disabled\"}"},
		)
		return st
	} else if (!(alTruthy(allowedOriginP(origin, obsstateHttpPort(st))))) {
		trySendReply(
			replyTo,
			ObsKillReply{Ref: ref, Status: 403, Json: "{\"ok\":false,\"error\":\"forbidden_origin\"}"},
		)
		return st
	} else if (!(alHas(obsstateProcs(st), id))) {
		trySendReply(
			replyTo,
			ObsKillReply{Ref: ref, Status: 404, Json: "{\"ok\":false,\"error\":\"not_found\"}"},
		)
		return st
	} else {
		p := alGet(obsstateProcs(st), id)
		target := obsprocessPid(p)
		parts := parsePidParts(target)
		dstNode := alHead(parts)
		dstLocal := alTail(parts)
		myNode := obsstateMyNode(st)
		if (!(alEq(obsprocessStatus(p), alSym("alive")))) {
			trySendReply(
				replyTo,
				ObsKillReply{Ref: ref, Status: 409, Json: "{\"ok\":false,\"error\":\"already_dead\"}"},
			)
			return st
		} else if ((dstNode > 0) && (!(dstNode == myNode))) {
			trySendReply(
				replyTo,
				ObsKillReply{Ref: ref, Status: 400, Json: "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"},
			)
			return st
		} else if (dstLocal == 1) {
			trySendReply(
				replyTo,
				ObsKillReply{Ref: ref, Status: 403, Json: "{\"ok\":false,\"error\":\"cannot_kill_main\"}"},
			)
			return st
		} else if alEqual(target, alStr(self())) {
			trySendReply(
				replyTo,
				ObsKillReply{Ref: ref, Status: 403, Json: "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"},
			)
			return st
		} else {
			nowMs := elapsedMs(obsstateStartNs(st))
			mon := obsstateMonitored(st)
			_k := func() any { if alHas(mon, target) { return trySendProxy(alGet(mon, target), ObsProxyKill{}) }; return nil }()
			pr := ringPush(obsstateRing(st), nowMs, "kill", id, obsprocessName(p), "api_kill", 0)
			nextSt := broadcastEvent(obsstateWithRing(st, alHead(pr)), alTail(pr))
			trySendReply(
				replyTo,
				ObsKillReply{Ref: ref, Status: 200, Json: alCat("{\"ok\":true,\"killed_id\":", alStr(id), ",\"name\":", jsonStr(obsprocessName(p)), "}")},
			)
			return nextSt
		}
	}
}

// Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack.
// local
// !caps: (!io !actors !try)
func obsEngineLoop(st ObsState) AlSym {
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if (alTruthy(pidp(p)) && symbolp(reason)) {
			return obsEngineLoop(handleDownNotice(st, alStr(p), reason))
		} else {
			return obsEngineLoop(st)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("exit")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if (alTruthy(pidp(p)) && symbolp(reason)) {
			return obsEngineLoop(handleDownNotice(st, alStr(p), reason))
		} else {
			return obsEngineLoop(st)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym(":down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) &&
				(alIsPair(alTail(alTail(alTail(__xar_msg)))) &&
					(alTail(alTail(alTail(alTail(__xar_msg)))) == nil))))) {
		_ref := alHead(alTail(__xar_msg))
		_ = _ref
		p := alHead(alTail(alTail(__xar_msg)))
		_ = p
		reason := alHead(alTail(alTail(alTail(__xar_msg))))
		_ = reason
		if (alTruthy(pidp(p)) && symbolp(reason)) {
			return obsEngineLoop(handleDownNotice(st, alStr(p), reason))
		} else {
			return obsEngineLoop(st)
		}
	}
	if __xar_v, ok := __xar_msg.(ObsTargetDown); ok {
		target := __xar_v.Target
		_ = target
		reason := __xar_v.Reason
		_ = reason
		return obsEngineLoop(handleDownNotice(st, target, reason))
	}
	if __xar_v, ok := __xar_msg.(ObsSetHttpPort); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		port := __xar_v.Port
		_ = port
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
		return obsEngineLoop(obsstateWithHttpPort(st, port))
	}
	if __xar_v, ok := __xar_msg.(ObsGetHttpPort); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsIdReply{Ref: ref, Id: obsstateHttpPort(st)})
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsReg); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		target := __xar_v.Target
		_ = target
		proxy := __xar_v.Proxy
		_ = proxy
		name := __xar_v.Name
		_ = name
		role := __xar_v.Role
		_ = role
		tags := __xar_v.Tags
		_ = tags
		return obsEngineLoop(handleReg(st, replyTo, ref, target, proxy, name, role, tags))
	}
	if __xar_v, ok := __xar_msg.(ObsUnreg); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		target := __xar_v.Target
		_ = target
		return obsEngineLoop(handleUnreg(st, replyTo, ref, target))
	}
	if __xar_v, ok := __xar_msg.(ObsMetric); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		target := __xar_v.Target
		_ = target
		msgDelta := __xar_v.MsgDelta
		_ = msgDelta
		latencyUs := __xar_v.LatencyUs
		_ = latencyUs
		return obsEngineLoop(handleMetric(st, replyTo, ref, target, msgDelta, latencyUs))
	}
	if __xar_v, ok := __xar_msg.(ObsRecordEvent); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		kind := __xar_v.Kind
		_ = kind
		pidId := __xar_v.PidId
		_ = pidId
		name := __xar_v.Name
		_ = name
		detail := __xar_v.Detail
		_ = detail
		latencyUs := __xar_v.LatencyUs
		_ = latencyUs
		return obsEngineLoop(handleRecordEvent(st, replyTo, ref, kind, pidId, name, detail, latencyUs))
	}
	if __xar_v, ok := __xar_msg.(ObsGetProcesses); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsProcessesReply{Ref: ref, Procs: stateProcesses(st)})
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetProcessInfo); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		target := __xar_v.Target
		_ = target
		{
			p2id := obsstatePidToId(st)
			if alHas(p2id, target) {
				id := alGet(p2id, target)
				trySendReply(
					replyTo,
					ObsProcInfoReply{Ref: ref, Proc: func() any { if alHas(obsstateProcs(st), id) { return alGet(obsstateProcs(st), id) }; return nil }()},
				)
			} else {
				trySendReply(replyTo, ObsProcInfoReply{Ref: ref, Proc: nil})
			}
		}
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetSummary); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		{
			nowMs := elapsedMs(obsstateStartNs(st))
			trySendReply(replyTo, ObsSummaryReply{Ref: ref, Summary: computeSummary(st, nowMs)})
		}
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetInternals); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(
			replyTo,
			ObsInternalsReply{Ref: ref, Internals: makeObsinternals(
				obsstateDeadQLen(st),
				obsstateSupDeadCount(st),
				obsstateSupDeadQLen(st),
				alLen(obsstateMonitored(st)),
			)},
		)
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsRegSup); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		supPid := __xar_v.SupPid
		_ = supPid
		proxy := __xar_v.Proxy
		_ = proxy
		name := __xar_v.Name
		_ = name
		strategy := __xar_v.Strategy
		_ = strategy
		parentId := __xar_v.ParentId
		_ = parentId
		children := __xar_v.Children
		_ = children
		restarts := __xar_v.Restarts
		_ = restarts
		health := __xar_v.Health
		_ = health
		return obsEngineLoop(
			handleRegSup(
				st,
				replyTo,
				ref,
				supPid,
				proxy,
				name,
				strategy,
				parentId,
				children,
				restarts,
				health,
			),
		)
	}
	if __xar_v, ok := __xar_msg.(ObsUnregSup); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		supPid := __xar_v.SupPid
		_ = supPid
		return obsEngineLoop(handleUnregSup(st, replyTo, ref, supPid))
	}
	if __xar_v, ok := __xar_msg.(ObsRecordRestart); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		supId := __xar_v.SupId
		_ = supId
		detail := __xar_v.Detail
		_ = detail
		return obsEngineLoop(handleRecordRestart(st, replyTo, ref, supId, detail))
	}
	if __xar_v, ok := __xar_msg.(ObsGetTree); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsTreeReply{Ref: ref, Nodes: stateSupervisors(st)})
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetEvents); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsEventsReply{Ref: ref, Events: ringToList(obsstateRing(st))})
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetSnapshotJson); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		{
			nowMs := elapsedMs(obsstateStartNs(st))
			trySendReply(replyTo, ObsJsonReply{Ref: ref, Json: snapshotToJson(st, nowMs)})
		}
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetSummaryJson); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		{
			nowMs := elapsedMs(obsstateStartNs(st))
			opts := obsstateOpts(st)
			trySendReply(
				replyTo,
				ObsJsonReply{Ref: ref, Json: summaryToJson(computeSummary(st, nowMs), obsoptsNodeName(opts), obsoptsAllowKill(opts))},
			)
		}
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetProcessesJson); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		{
			nowMs := elapsedMs(obsstateStartNs(st))
			trySendReply(
				replyTo,
				ObsJsonReply{Ref: ref, Json: processesToJsonLoop(stateProcesses(st), nowMs, nil)},
			)
		}
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetTreeJson); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsJsonReply{Ref: ref, Json: treeToJson(st)})
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsGetEventsJson); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(
			replyTo,
			ObsJsonReply{Ref: ref, Json: eventsToJsonLoop(ringToList(obsstateRing(st)), nil)},
		)
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsKillById); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		id := __xar_v.Id
		_ = id
		origin := __xar_v.Origin
		_ = origin
		return obsEngineLoop(handleKillById(st, replyTo, ref, id, origin))
	}
	if __xar_v, ok := __xar_msg.(ObsWsAttach); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		sub := __xar_v.Sub
		_ = sub
		subs0 := obsstateWsSubs(st)
		sk := alStr(sub)
		already := alHas(subs0, sk)
		mon1 := func() any { if alTruthy(already) { return obsstateMonitored(st) }; return ensureMonitored(obsstateMonitored(st), sk, spawnTargetProxy(sub, self(), sk), self()) }()
		subs1 := func() any { if alTruthy(already) { return subs0 }; return alPut(subs0, sk, alCons(sub, 0)) }()
		nextSt := obsstateWithMonitored(obsstateWithWsSubs(st, subs1), mon1)
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
		return obsEngineLoop(nextSt)
	}
	if __xar_v, ok := __xar_msg.(ObsWsAck); ok {
		sub := __xar_v.Sub
		_ = sub
		subs0 := obsstateWsSubs(st)
		sk := alStr(sub)
		if alHas(subs0, sk) {
			ent := alGet(subs0, sk)
			n := alTail(ent)
			return obsEngineLoop(
				obsstateWithWsSubs(
					st,
					alPut(subs0, sk, alCons(alHead(ent), func() any { if (n > 0) { return alWrap((n - 1)) }; return 0 }())),
				),
			)
		} else {
			return obsEngineLoop(st)
		}
	}
	if __xar_v, ok := __xar_msg.(ObsWsDetach); ok {
		sub := __xar_v.Sub
		_ = sub
		subs0 := obsstateWsSubs(st)
		sk := alStr(sub)
		subs1 := func() any { if alHas(subs0, sk) { return alDel(subs0, sk) }; return subs0 }()
		st1 := obsstateWithWsSubs(st, subs1)
		mon1 := func() any { if alTruthy(targetStillTrackedP(st1, sk)) { return obsstateMonitored(st1) }; return unwatchTarget(obsstateMonitored(st1), sk) }()
		return obsEngineLoop(obsstateWithMonitored(st1, mon1))
	}
	if __xar_v, ok := __xar_msg.(ObsPushHttpPort); ok {
		port := __xar_v.Port
		_ = port
		return obsEngineLoop(obsstateWithHttpPort(st, port))
	}
	if __xar_v, ok := __xar_msg.(ObsGetEngine); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsEngineReply{Ref: ref, Engine: self()})
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsRouterStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: nil})
		return obsEngineLoop(st)
	}
	if _, ok := __xar_msg.(ObsEngineUp); ok {
		return obsEngineLoop(st)
	}
	if __xar_v, ok := __xar_msg.(ObsShutdown); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		wsStopAllLoop(mapKeys(obsstateWsSubs(st)), obsstateWsSubs(st))
		unwatchAllLoop(mapKeys(obsstateMonitored(st)), obsstateMonitored(st))
		trySendReply(replyTo, ObsAck{Ref: ref, Ok: true})
		return alSym("shutdown")
	}
	panic("non-exhaustive")
}

// Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
// itself to the router on every (re)start, so only the router ever sees restart handshakes.
// local
// !caps: (!io !actors !try)
func obsEngineEntry(router AlPid[ObsCmd], startNs int64, opts ObsOpts) AlSym {
	_trap := sup.trapExit(true)
	parts := parsePidParts(alStr(self()))
	myNode := func() any { if (alHead(parts) >= 0) { return alHead(parts) }; return 0 }()
	send(router, ObsEngineUp{Engine: self()})
	return obsEngineLoop(
		makeObsstate(
			startNs,
			opts,
			0,
			myNode,
			1,
			1,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
			0,
			0,
			512,
			map[any]any{},
			map[any]any{},
			nil,
			nil,
			0,
			0,
			256,
			makeEmptyRing(obsoptsEventCap(opts)),
			0,
			0,
			map[any]any{},
		),
	)
}

// Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router.
// local
// !caps: (!io !actors !try)
func routerStop(engSup AlPid[sup.Supctl], replyTo AlPid[ObsReply], ref int64) AlSym {
	send(engSup, alCons(alSym("stop"), alCons(self(), nil)))
	ok := func() any {
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("sup-stopped")) &&
				(alIsPair(alTail(__xar_m)) && (alTail(alTail(__xar_m)) == nil))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, engSup) {
					return true
				}
			}
			return nil
		}
	}()
	trySendReply(replyTo, ObsAck{Ref: ref, Ok: ok})
	return alSym("stopped")
}

// Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding.
// local
// !caps: (!io !actors !try)
func routerAdopt(engSup AlPid[sup.Supctl], port int64, engine AlPid[ObsCmd]) AlSym {
	monitor(engine)
	if (port > 0) {
		trySendEngine(engine, ObsPushHttpPort{Port: port})
	}
	return routerLoop(engSup, port, engine)
}

// No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
// leaving every client command queued so it reaches the restarted engine instead of a dead pid.
// local
// !caps: (!io !actors !try)
func routerWait(engSup AlPid[sup.Supctl], port int64) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(ObsEngineUp); ok {
		p := __xar_v.Engine
		_ = p
		return routerAdopt(engSup, port, p)
	}
	if __xar_v, ok := __xar_msg.(ObsRouterStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		return routerStop(engSup, replyTo, ref)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("sup-max-restarts")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) &&
				(alIsPair(alTail(alTail(alTail(__xar_msg)))) &&
					(alTail(alTail(alTail(alTail(__xar_msg)))) == nil))))) {
		return alSym("engine-gone")
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return routerWait(engSup, port)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("sup-ready")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return routerWait(engSup, port)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("child-done")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return routerWait(engSup, port)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("child-restarted")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) &&
				(alIsPair(alTail(alTail(alTail(__xar_msg)))) &&
					(alIsPair(alTail(alTail(alTail(alTail(__xar_msg))))) &&
						(alTail(alTail(alTail(alTail(alTail(__xar_msg))))) == nil)))))) {
		return routerWait(engSup, port)
	}
	panic("non-exhaustive")
}

// Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
// engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
// local
// !caps: (!io !actors !try)
func routerLoop(engSup AlPid[sup.Supctl], port int64, engine AlPid[ObsCmd]) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(ObsEngineUp); ok {
		p := __xar_v.Engine
		_ = p
		return routerAdopt(engSup, port, p)
	}
	if __xar_v, ok := __xar_msg.(ObsRouterStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		return routerStop(engSup, replyTo, ref)
	}
	if __xar_v, ok := __xar_msg.(ObsGetEngine); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		trySendReply(replyTo, ObsEngineReply{Ref: ref, Engine: engine})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsSetHttpPort); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ref := __xar_v.Ref
		_ = ref
		p := __xar_v.Port
		_ = p
		trySendEngine(engine, ObsSetHttpPort{ReplyTo: replyTo, Ref: ref, Port: p})
		return routerLoop(engSup, p, engine)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, engine) {
			return routerWait(engSup, port)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("sup-max-restarts")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) &&
				(alIsPair(alTail(alTail(alTail(__xar_msg)))) &&
					(alTail(alTail(alTail(alTail(__xar_msg)))) == nil))))) {
		return alSym("engine-gone")
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return routerLoop(engSup, port, engine)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("sup-ready")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return routerLoop(engSup, port, engine)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("child-done")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return routerLoop(engSup, port, engine)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("child-restarted")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) &&
				(alIsPair(alTail(alTail(alTail(__xar_msg)))) &&
					(alIsPair(alTail(alTail(alTail(alTail(__xar_msg))))) &&
						(alTail(alTail(alTail(alTail(alTail(__xar_msg))))) == nil)))))) {
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetHttpPort); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetHttpPort{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsReg); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		pk := __xar_v.Target
		_ = pk
		px := __xar_v.Proxy
		_ = px
		nm := __xar_v.Name
		_ = nm
		ro := __xar_v.Role
		_ = ro
		tg := __xar_v.Tags
		_ = tg
		trySendEngine(
			engine,
			ObsReg{ReplyTo: rt, Ref: r, Target: pk, Proxy: px, Name: nm, Role: ro, Tags: tg},
		)
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsUnreg); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		pk := __xar_v.Target
		_ = pk
		trySendEngine(engine, ObsUnreg{ReplyTo: rt, Ref: r, Target: pk})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsMetric); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		pk := __xar_v.Target
		_ = pk
		d := __xar_v.MsgDelta
		_ = d
		l := __xar_v.LatencyUs
		_ = l
		trySendEngine(engine, ObsMetric{ReplyTo: rt, Ref: r, Target: pk, MsgDelta: d, LatencyUs: l})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsRecordEvent); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		k := __xar_v.Kind
		_ = k
		pid := __xar_v.PidId
		_ = pid
		nm := __xar_v.Name
		_ = nm
		det := __xar_v.Detail
		_ = det
		l := __xar_v.LatencyUs
		_ = l
		trySendEngine(
			engine,
			ObsRecordEvent{ReplyTo: rt, Ref: r, Kind: k, PidId: pid, Name: nm, Detail: det, LatencyUs: l},
		)
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetProcesses); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetProcesses{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetProcessInfo); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		pk := __xar_v.Target
		_ = pk
		trySendEngine(engine, ObsGetProcessInfo{ReplyTo: rt, Ref: r, Target: pk})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetSummary); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetSummary{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetInternals); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetInternals{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsRegSup); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		pk := __xar_v.SupPid
		_ = pk
		px := __xar_v.Proxy
		_ = px
		nm := __xar_v.Name
		_ = nm
		st := __xar_v.Strategy
		_ = st
		pid := __xar_v.ParentId
		_ = pid
		ch := __xar_v.Children
		_ = ch
		rs := __xar_v.Restarts
		_ = rs
		hl := __xar_v.Health
		_ = hl
		trySendEngine(
			engine,
			ObsRegSup{ReplyTo: rt, Ref: r, SupPid: pk, Proxy: px, Name: nm, Strategy: st, ParentId: pid, Children: ch, Restarts: rs, Health: hl},
		)
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsUnregSup); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		pk := __xar_v.SupPid
		_ = pk
		trySendEngine(engine, ObsUnregSup{ReplyTo: rt, Ref: r, SupPid: pk})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsRecordRestart); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		sid := __xar_v.SupId
		_ = sid
		det := __xar_v.Detail
		_ = det
		trySendEngine(engine, ObsRecordRestart{ReplyTo: rt, Ref: r, SupId: sid, Detail: det})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetTree); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetTree{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetEvents); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetEvents{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetSnapshotJson); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetSnapshotJson{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetSummaryJson); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetSummaryJson{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetProcessesJson); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetProcessesJson{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetTreeJson); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetTreeJson{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsGetEventsJson); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsGetEventsJson{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsKillById); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		id := __xar_v.Id
		_ = id
		orig := __xar_v.Origin
		_ = orig
		trySendEngine(engine, ObsKillById{ReplyTo: rt, Ref: r, Id: id, Origin: orig})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsWsAttach); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		sub := __xar_v.Sub
		_ = sub
		trySendEngine(engine, ObsWsAttach{ReplyTo: rt, Ref: r, Sub: sub})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsWsAck); ok {
		sub := __xar_v.Sub
		_ = sub
		trySendEngine(engine, ObsWsAck{Sub: sub})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsWsDetach); ok {
		sub := __xar_v.Sub
		_ = sub
		trySendEngine(engine, ObsWsDetach{Sub: sub})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsShutdown); ok {
		rt := __xar_v.ReplyTo
		_ = rt
		r := __xar_v.Ref
		_ = r
		trySendEngine(engine, ObsShutdown{ReplyTo: rt, Ref: r})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsPushHttpPort); ok {
		p := __xar_v.Port
		_ = p
		trySendEngine(engine, ObsPushHttpPort{Port: p})
		return routerLoop(engSup, port, engine)
	}
	if __xar_v, ok := __xar_msg.(ObsTargetDown); ok {
		pk := __xar_v.Target
		_ = pk
		why := __xar_v.Reason
		_ = why
		trySendEngine(engine, ObsTargetDown{Target: pk, Reason: why})
		return routerLoop(engSup, port, engine)
	}
	panic("non-exhaustive")
}

// Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
// announcement reach only the router and never the mailbox of the actor that started the observer.
// local
// !caps: (!io !actors !try)
func obsRouterEntry(startNs int64, opts ObsOpts) AlSym {
	me := self()
	specs := []any{
		sup.acrChildSpec(
			alSym("obs-engine"),
			func() AlSym {
				return obsEngineEntry(me, startNs, opts)
			},
		),
	}
	engSup := sup.startSupervisorTypedOpts(alSym("one-for-one"), specs, 5, 60)
	return routerWait(engSup, 0)
}

// Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC.
// local
// !caps: !io
func nextRpcRef() int64 {
	ns := alMod(sysTimeNs(), 1000000000000000)
	return alWrap((1 + func() any { if (ns < 0) { return alWrap((0 - ns)) }; return ns }()))
}

// Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout.
// local
// !caps: !actors
func awaitObsReplyOpt(ref int64, timeoutMs int64) *ObsReply {
	__xar_msg := alRecvTimeout(timeoutMs) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(ObsAck); ok {
			r := __xar_v.Ref
			_ = r
			ok := __xar_v.Ok
			_ = ok
			if (r == ref) {
				return ObsAck{Ref: r, Ok: ok}
			}
		}
		if __xar_v, ok := __xar_m.(ObsIdReply); ok {
			r := __xar_v.Ref
			_ = r
			id := __xar_v.Id
			_ = id
			if (r == ref) {
				return ObsIdReply{Ref: r, Id: id}
			}
		}
		if __xar_v, ok := __xar_m.(ObsProcessesReply); ok {
			r := __xar_v.Ref
			_ = r
			ps := __xar_v.Procs
			_ = ps
			if (r == ref) {
				return ObsProcessesReply{Ref: r, Procs: ps}
			}
		}
		if __xar_v, ok := __xar_m.(ObsProcInfoReply); ok {
			r := __xar_v.Ref
			_ = r
			p := __xar_v.Proc
			_ = p
			if (r == ref) {
				return ObsProcInfoReply{Ref: r, Proc: p}
			}
		}
		if __xar_v, ok := __xar_m.(ObsSummaryReply); ok {
			r := __xar_v.Ref
			_ = r
			s := __xar_v.Summary
			_ = s
			if (r == ref) {
				return ObsSummaryReply{Ref: r, Summary: s}
			}
		}
		if __xar_v, ok := __xar_m.(ObsInternalsReply); ok {
			r := __xar_v.Ref
			_ = r
			iv := __xar_v.Internals
			_ = iv
			if (r == ref) {
				return ObsInternalsReply{Ref: r, Internals: iv}
			}
		}
		if __xar_v, ok := __xar_m.(ObsTreeReply); ok {
			r := __xar_v.Ref
			_ = r
			ns := __xar_v.Nodes
			_ = ns
			if (r == ref) {
				return ObsTreeReply{Ref: r, Nodes: ns}
			}
		}
		if __xar_v, ok := __xar_m.(ObsEventsReply); ok {
			r := __xar_v.Ref
			_ = r
			evs := __xar_v.Events
			_ = evs
			if (r == ref) {
				return ObsEventsReply{Ref: r, Events: evs}
			}
		}
		if __xar_v, ok := __xar_m.(ObsJsonReply); ok {
			r := __xar_v.Ref
			_ = r
			j := __xar_v.Json
			_ = j
			if (r == ref) {
				return ObsJsonReply{Ref: r, Json: j}
			}
		}
		if __xar_v, ok := __xar_m.(ObsKillReply); ok {
			r := __xar_v.Ref
			_ = r
			st := __xar_v.Status
			_ = st
			j := __xar_v.Json
			_ = j
			if (r == ref) {
				return ObsKillReply{Ref: r, Status: st, Json: j}
			}
		}
		if __xar_v, ok := __xar_m.(ObsEngineReply); ok {
			r := __xar_v.Ref
			_ = r
			e := __xar_v.Engine
			_ = e
			if (r == ref) {
				return ObsEngineReply{Ref: r, Engine: e}
			}
		}
		panic("non-exhaustive")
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

// Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors).
// local
// !caps: !actors
func awaitObsReplyOn(target AlPid[ObsCmd], ref int64, slice int64, rem int64) *ObsReply {
	w := func() any {
		if (rem <= 0) {
			return 0
		} else if (rem < slice) {
			return rem
		} else {
			return slice
		}
	}()
	got := awaitObsReplyOpt(ref, w)
	if (!(got == nil)) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(target)) {
		return awaitObsReplyOn(
			target,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
		)
	} else {
		return awaitObsReplyOpt(ref, 0)
	}
}

// Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target.
// local
// !caps: !actors
func awaitObsReply(target AlPid[ObsCmd], ref int64) ObsReply {
	__xar_t18_tmp762 := awaitObsReplyOn(target, ref, 25, 5000)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
		panic("acr_observer: engine rpc timeout")
	} else {
		rep := __xar_t18_tmp762
		return rep
	}
}

// Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable.
// local
// !caps: (!actors !try)
func rpcJsonOpt(engine AlPid[ObsCmd], ref int64, cmd ObsCmd, timeoutMs int64) *string {
	if ((!alTruthy(__acr_rt_pid_alive(engine))) || (!(alTruthy(trySendEngine(engine, cmd))))) {
		return nil
	} else {
		__xar_t18_tmp762 := awaitObsReplyOn(engine, ref, 25, timeoutMs)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
			return nil
		} else {
			rep := __xar_t18_tmp762
			__xar_m := rep
			if __xar_v, ok := __xar_m.(ObsJsonReply); ok {
				j := __xar_v.Json
				_ = j
				return j
			}
			return nil
		}
	}
}

// Pre-render the fixed table skeleton from trusted literal column labels and a body id.
// macro
func obsDashboardTable(bodyId any, labels ...any) any {
	cells := func(loop any, remaining any, acc any) any {
		if (remaining == nil) {
			return acc
		} else {
			return loop(loop, alTail(remaining), alCat(acc, "<th>", alHead(remaining), "</th>"))
		}
	}
	return alCat(cells(cells, labels, "<table><thead><tr>"), "</tr></thead><tbody id=\"", bodyId, "\"></tbody></table>")
}

// Render the self-contained HTML+CSS+JS Erlang :observer-style dashboard with XSS-safe node name.
// local
func renderDashboardHtml(opts ObsOpts, wsPort int64, killToken string) string {
	safeNode := obsHtmlEscape(obsoptsNodeName(opts))
	killFlag := func() any { if alTruthy(obsoptsAllowKill(opts)) { return "true" }; return "false" }()
	jsToken := jsonStr(func() any { if alTruthy(obsoptsAllowKill(opts)) { return killToken }; return "" }())
	return bytesConcat(
		[]any{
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
			obsDashboardTable(
				"procs",
				"ID",
				"Name",
				"Role",
				"Status",
				"Tags",
				"Msgs",
				"Lat(us)",
				"Uptime(ms)",
				"Exit",
				"Action",
			),
			"<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
			"<h2>Recent Events</h2>",
			obsDashboardTable("events", "Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"),
			"<script>",
			"const WS_PORT=",
			alStr(wsPort),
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
			"</script></body></html>",
		},
	)
}

// Build an HTTP response record with standard security headers and JSON content-type.
// local
func httpJsonResp(status int64, body string) http.Httpresp {
	return http.acrHttpResponse(
		status,
		map[any]any{"content-type": "application/json; charset=utf-8", "cache-control": "no-store"},
		body,
	)
}

// Build an HTML HTTP response record with XSS-safe headers.
// local
func httpHtmlResp(status int64, body string) http.Httpresp {
	return http.acrHttpResponse(
		status,
		map[any]any{"content-type": "text/html; charset=utf-8", "cache-control": "no-store"},
		body,
	)
}

// Extract lowercase HTTP header hname from request record req, returning "" if absent.
// local
func reqHeader(req http.Httpreq, hname string) string {
	__xar_t18_tmp762 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":headers"))) {
		hdrs := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":headers"))
		__xar_t18_tmp762_2 := alGet(hdrs, hname)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762_2) {
			return ""
		} else {
			val := __xar_t18_tmp762_2
			if stringp(val) {
				return val
			} else {
				return ""
			}
		}
	} else {
		panic("Match failure")
	}
}

// Report whether request record req carries header hname at all, so an empty value is told apart from absence.
// local
func reqHasHeader(req http.Httpreq, hname string) bool {
	__xar_t18_tmp762 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":headers"))) {
		hdrs := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":headers"))
		return alHas(hdrs, hname)
	} else {
		panic("Match failure")
	}
}

// Dispatch a read-only JSON RPC to engine, returning 503 cleanly if the engine is stopped/unavailable.
// local
// !caps: (!actors !try)
func httpJsonRpcResp(engine AlPid[ObsCmd], ref int64, cmd ObsCmd) http.Httpresp {
	__xar_t18_tmp762 := rpcJsonOpt(engine, ref, cmd, 1500)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
		return httpJsonResp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
	} else {
		body := __xar_t18_tmp762
		return httpJsonResp(200, body)
	}
}

// Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing.
// local
// !caps: (!io !actors !try)
func handleHttpKill(engine AlPid[ObsCmd], opts ObsOpts, killToken string, query string, origin string, reqTok string) http.Httpresp {
	if (!alTruthy(obsoptsAllowKill(opts))) {
		return httpJsonResp(403, "{\"ok\":false,\"error\":\"kill_disabled\"}")
	} else if (!alTruthy(originLoopbackSyntaxP(origin))) {
		return httpJsonResp(403, "{\"ok\":false,\"error\":\"forbidden_origin\"}")
	} else if (!(alTruthy(constTimeEqP(reqTok, killToken)))) {
		return httpJsonResp(403, "{\"ok\":false,\"error\":\"invalid_token\"}")
	} else {
		__xar_m := parseUniqueQueryParam(query, "pid")
		if false {
			return httpJsonResp(400, "{\"ok\":false,\"error\":\"missing_pid\"}")
		}
		if false {
			return httpJsonResp(400, "{\"ok\":false,\"error\":\"duplicate_pid\"}")
		}
		if false {
			id := parsePosI64(rawId)
			if (id <= 0) {
				return httpJsonResp(400, "{\"ok\":false,\"error\":\"invalid_pid\"}")
			} else {
				ref := nextRpcRef()
				if ((!alTruthy(__acr_rt_pid_alive(engine))) ||
					(!(alTruthy(trySendEngine(engine, ObsKillById{ReplyTo: self(), Ref: ref, Id: id, Origin: origin}))))) {
					return httpJsonResp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
				} else {
					__xar_t18_tmp762 := awaitObsReplyOn(engine, ref, 25, 1500)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
						return httpJsonResp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
					} else {
						rep := __xar_t18_tmp762
						__xar_m_2 := rep
						if __xar_v, ok := __xar_m_2.(ObsKillReply); ok {
							st := __xar_v.Status
							_ = st
							body := __xar_v.Json
							_ = body
							return httpJsonResp(st, body)
						}
						return httpJsonResp(500, "{\"ok\":false,\"error\":\"internal_error\"}")
					}
				}
			}
		}
		panic("non-exhaustive")
	}
}

// Dispatch one observer HTTP request to the dashboard HTML, a JSON API, or the opt-in /api/kill.
// A top-level dispatcher keeps the server's handler a statically effect-checked call, not a dynamic one.
// local
// !caps: (!io !actors !try)
func obsHttpDispatch(engine AlPid[ObsCmd], opts ObsOpts, killToken string, htmlBody string, req http.Httpreq) http.Httpresp {
	if (!(alTruthy(hostHeaderOkP(reqHasHeader(req, "host"), reqHeader(req, "host"))))) {
		return httpJsonResp(403, "{\"ok\":false,\"error\":\"forbidden_host\"}")
	} else {
		__xar_t18_tmp762 := req
		if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":method")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":method")), "GET")) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":path")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":path")), "/"))) {
			return httpHtmlResp(200, htmlBody)
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":method")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":method")), "GET")) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":path")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":path")), "/api/summary"))) {
			ref := nextRpcRef()
			return httpJsonRpcResp(engine, ref, ObsGetSummaryJson{ReplyTo: self(), Ref: ref})
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":method")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":method")), "GET")) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":path")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":path")), "/api/processes"))) {
			ref := nextRpcRef()
			return httpJsonRpcResp(engine, ref, ObsGetProcessesJson{ReplyTo: self(), Ref: ref})
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":method")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":method")), "GET")) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":path")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":path")), "/api/tree"))) {
			ref := nextRpcRef()
			return httpJsonRpcResp(engine, ref, ObsGetTreeJson{ReplyTo: self(), Ref: ref})
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":method")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":method")), "GET")) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":path")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":path")), "/api/events"))) {
			ref := nextRpcRef()
			return httpJsonRpcResp(engine, ref, ObsGetEventsJson{ReplyTo: self(), Ref: ref})
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp762) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":method")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":method")), "POST")) &&
			(func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":path")) &&
				alEqual(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":path")), "/api/kill")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp762, alSym(":query"))) {
			query := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp762, alSym(":query"))
			return handleHttpKill(
				engine,
				opts,
				killToken,
				query,
				reqHeader(req, "origin"),
				reqHeader(req, "x-observer-token"),
			)
		} else {
			return httpJsonResp(404, "{\"error\":\"not_found\"}")
		}
	}
}

// Dedicated per-client WebSocket pusher actor receiving WsPushJson frames and acking backpressure.
// local
// !caps: (!io !fs-ro !actors !try)
func wsPusherLoop(conn ws.Wsconn, engine AlPid[ObsCmd]) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(WsPushJson); ok {
		payload := __xar_v.Payload
		_ = payload
		if alTruthy(ws.acrWsSendText(conn, payload)) {
			trySendEngine(engine, ObsWsAck{Sub: self()})
			return wsPusherLoop(conn, engine)
		} else {
			return alSym("closed")
		}
	}
	if _, ok := __xar_msg.(WsSubStop); ok {
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Handle one decoded incoming WebSocket message from a client, returning t to continue reading.
// local
// !caps: (!io !fs-ro !actors !try)
func wsHandleIncoming(conn ws.Wsconn, engine AlPid[ObsCmd], msg ws.Wsmessage) bool {
	k := ws.wsmessageKind(msg)
	if (alEq(k, alSym("close")) || alEq(k, alSym("error"))) {
		return nil
	} else if alEq(k, alSym("text")) {
		if (alEqual(ws.wsmessageData(msg), "snapshot") || alEqual(ws.wsmessageData(msg), "refresh")) {
			ref := nextRpcRef()
			__xar_t18_tmp762 := rpcJsonOpt(engine, ref, ObsGetSnapshotJson{ReplyTo: self(), Ref: ref}, 1500)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
				return nil
			} else {
				snap := __xar_t18_tmp762
				return ws.acrWsSendText(conn, snap)
			}
		} else {
			return true
		}
	} else {
		return true
	}
}

// Tail-recursive WebSocket client read loop detecting abrupt TCP EOF and pusher exit without spinning.
// local
// !caps: (!io !fs-ro !actors !try)
func wsRecvLoop(conn ws.Wsconn, engine AlPid[ObsCmd], pusher AlPid[WsSubCmd]) AlSym {
	pusherDead := func() any {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, pusher) {
					return true
				}
			}
			return nil
		}
	}()
	if alTruthy(pusherDead) {
		return alSym("pusher-dead")
	} else {
		__xar_t18_tmp762 := ws.acrWsRecvTimeout(conn, 2000)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
			t0 := sysTimeNs()
			probe := ws.acrWsRecvTimeout(conn, 60)
			dtMs := alDiv((sysTimeNs() - t0), 1000000)
			__xar_t18_tmp762_2 := probe
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762_2) {
				if (dtMs < 25) {
					return alSym("eof")
				} else {
					return wsRecvLoop(conn, engine, pusher)
				}
			} else {
				pmsg := __xar_t18_tmp762_2
				if alTruthy(wsHandleIncoming(conn, engine, pmsg)) {
					return wsRecvLoop(conn, engine, pusher)
				} else {
					return alSym("done")
				}
			}
		} else {
			msg := __xar_t18_tmp762
			if alTruthy(wsHandleIncoming(conn, engine, msg)) {
				return wsRecvLoop(conn, engine, pusher)
			} else {
				return alSym("done")
			}
		}
	}
}

// Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable.
// local
// !caps: (!io !actors !try)
func queryEngineHttpPort(engine AlPid[ObsCmd]) int64 {
	ref := nextRpcRef()
	if ((!alTruthy(__acr_rt_pid_alive(engine))) ||
		(!(alTruthy(trySendEngine(engine, ObsGetHttpPort{ReplyTo: self(), Ref: ref}))))) {
		return -1
	} else {
		__xar_t18_tmp762 := awaitObsReplyOn(engine, ref, 25, 1500)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
			return -1
		} else {
			rep := __xar_t18_tmp762
			__xar_m := rep
			if __xar_v, ok := __xar_m.(ObsIdReply); ok {
				p := __xar_v.Id
				_ = p
				return p
			}
			return -1
		}
	}
}

// Serve one WebSocket connection, validating path, loopback Host & Origin before attaching and streaming,
// so a non-browser client omitting Origin still cannot stream through a rebinding (non-loopback) Host.
// A top-level handler keeps the server's callback a statically effect-checked call, not a dynamic one.
// local
// !caps: (!io !fs-ro !actors !try)
func obsWsDispatch(engine AlPid[ObsCmd], conn ws.Wsconn) AlSym {
	path := ws.wsconnPath(conn)
	hdrs := ws.wsconnHeaders(conn)
	origin := alMapGetOr(hdrs, "origin", "")
	httpPort := queryEngineHttpPort(engine)
	if (httpPort < 0) {
		ws.acrWsClose(conn, 1011, "engine unavailable")
		return alSym("unavailable")
	} else if ((!(alEqual(path, "/ws"))) ||
		(!(alTruthy(hostHeaderOkP(alHas(hdrs, "host"), alMapGetOr(hdrs, "host", ""))))) ||
		(!(alTruthy(allowedOriginP(origin, httpPort))))) {
		ws.acrWsClose(conn, 1008, "forbidden host, origin or path")
		return alSym("forbidden")
	} else {
		pusher := spawn(
			func() any {
				return wsPusherLoop(conn, engine)
			},
			nil,
		)
		_mon := monitor(pusher)
		aref := nextRpcRef()
		if (alTruthy(__acr_rt_pid_alive(engine)) &&
			alTruthy(trySendEngine(engine, ObsWsAttach{ReplyTo: self(), Ref: aref, Sub: pusher})) &&
			(!(awaitObsReplyOn(engine, aref, 25, 1500) == nil))) {
			sref := nextRpcRef()
			__xar_t18_tmp762 := rpcJsonOpt(engine, sref, ObsGetSnapshotJson{ReplyTo: self(), Ref: sref}, 1500)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
				_ = nil
			} else {
				snap := __xar_t18_tmp762
				if alTruthy(ws.acrWsSendText(conn, snap)) {
					wsRecvLoop(conn, engine, pusher)
				}
			}
		}
		trySendEngine(engine, ObsWsDetach{Sub: pusher})
		trySendWs(pusher, WsSubStop{})
		ws.acrWsClose(conn, 1000, "bye")
		return alSym("ok")
	}
}

// Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled.
func observerDefaultOpts() ObsOpts {
	return makeObsopts(256, nil, "alien-acr", true, 5000)
}

// Return the bound HTTP TCP port of a running observer.
func observerPort(o Observer) int64 {
	return observerHttpPort(o)
}

// Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled).
func observerWsPort(o Observer) int64 {
	__xar_m := o
	if __xar_v, ok := __xar_m.(Observer); ok {
		wp := __xar_v.WsPort
		_ = wp
		return wp
	}
	panic("non-exhaustive")
}

// Return the active X-Observer-Token secret (empty string when allow-kill is disabled).
func observerKillToken(o Observer) string {
	__xar_m := o
	if __xar_v, ok := __xar_m.(Observer); ok {
		tok := __xar_v.KillToken
		_ = tok
		return tok
	}
	panic("non-exhaustive")
}

// Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
// stable router handle itself when no engine answers within 2 s (both reach the current engine).
// !caps: (!io !actors)
func observerPid(o Observer) AlPid[ObsCmd] {
	router := observerRouter(o)
	if (!alTruthy(__acr_rt_pid_alive(router))) {
		return router
	} else {
		ref := nextRpcRef()
		send(router, ObsGetEngine{ReplyTo: self(), Ref: ref})
		__xar_t18_tmp762 := awaitObsReplyOn(router, ref, 25, 2000)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
			return router
		} else {
			rep := __xar_t18_tmp762
			__xar_m := rep
			if __xar_v, ok := __xar_m.(ObsEngineReply); ok {
				e := __xar_v.Engine
				_ = e
				return e
			}
			return router
		}
	}
}

// Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms.
// local
// !caps: (!io !actors !try)
func stopRouter(router AlPid[ObsCmd]) bool {
	if (!alTruthy(__acr_rt_pid_alive(router))) {
		return nil
	} else {
		ref := nextRpcRef()
		if (!(alTruthy(trySendEngine(router, ObsRouterStop{ReplyTo: self(), Ref: ref})))) {
			return nil
		} else {
			__xar_t18_tmp762 := awaitObsReplyOn(router, ref, 25, 6000)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
				return nil
			} else {
				rep := __xar_t18_tmp762
				__xar_m := rep
				if __xar_v, ok := __xar_m.(ObsAck); ok {
					ok := __xar_v.Ok
					_ = ok
					return ok
				}
				return nil
			}
		}
	}
}

// Start a supervised observer with explicit kill-token; fails closed on invalid port or empty token when allow-kill is t.
// The HTTP/WS handlers and the handle hold the stable router, so they keep working across engine restarts.
// !caps: (!io !fs-ro !actors !try)
func observerStartOptsWithToken(port int64, opts ObsOpts, killToken string) *Observer {
	if ((port < 0) || (port > 65535)) {
		return nil
	} else if (alTruthy(obsoptsAllowKill(opts)) && (alLen(killToken) <= 0)) {
		return nil
	} else {
		activeToken := func() any { if alTruthy(obsoptsAllowKill(opts)) { return killToken }; return "" }()
		startNs := sysTimeNs()
		me := self()
		var router AlPid[ObsCmd] = spawn(
			func() any {
				return obsRouterEntry(startNs, opts)
			},
			nil,
		)
		eref := nextRpcRef()
		_ask := trySendEngine(router, ObsGetEngine{ReplyTo: me, Ref: eref})
		eng := awaitObsReplyOpt(eref, 5000)
		if (eng == nil) {
			stopRouter(router)
			return nil
		} else {
			wsSrv := func() any {
				if alTruthy(obsoptsWsEnabled(opts)) {
					return ws.acrWsServeOpts(
						0,
						func(conn ws.Wsconn) AlSym {
							return obsWsDispatch(router, conn)
						},
						ws.acrWsDefaultOpts(),
					)
				} else {
					return nil
				}
			}()
			wport := func() any {
				__xar_t18_tmp762 := wsSrv
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
					return 0
				} else {
					w := __xar_t18_tmp762
					return ws.acrWsPort(w)
				}
			}()
			htmlBody := renderDashboardHtml(opts, wport, activeToken)
			httpSrv := http.acrHttpStart(
				port,
				func(req http.Httpreq) http.Httpresp {
					return obsHttpDispatch(router, opts, activeToken, htmlBody, req)
				},
				func() any {
					var hopts http.Httpstartopts = map[any]any{alSym(":read-timeout-ms"): obsoptsReadTimeoutMs(opts)}
					return hopts
				}(),
			)
			__xar_t18_tmp762 := httpSrv
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
				sref := nextRpcRef()
				{
					__xar_t18_tmp762_2 := wsSrv
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762_2) {
						_ = nil
					} else {
						w := __xar_t18_tmp762_2
						ws.acrWsStop(w)
					}
				}
				trySendEngine(router, ObsShutdown{ReplyTo: me, Ref: sref})
				awaitObsReplyOpt(sref, 1500)
				stopRouter(router)
				return nil
			} else {
				srv := __xar_t18_tmp762
				boundPort := http.acrHttpPort(srv)
				pref := nextRpcRef()
				send(router, ObsSetHttpPort{ReplyTo: me, Ref: pref, Port: boundPort})
				awaitObsReplyOpt(pref, 2000)
				return makeObserver(router, boundPort, wport, srv, wsSrv, opts, activeToken)
			}
		}
	}
}

// Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t.
// !caps: (!io !fs-ro !actors !try)
func observerStartOpts(port int64, opts ObsOpts) *Observer {
	if ((port < 0) || (port > 65535)) {
		return nil
	} else {
		tok := func() any { if alTruthy(obsoptsAllowKill(opts)) { return generateKillToken() }; return "" }()
		return observerStartOptsWithToken(port, opts, tok)
	}
}

// Start a supervised observer on port (0 for ephemeral) with default fail-closed options.
// !caps: (!io !fs-ro !actors !try)
func observerStart(port int64) *Observer {
	return observerStartOpts(port, observerDefaultOpts())
}

// Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router.
// !caps: (!io !actors !try)
func observerStop(o Observer) bool {
	me := self()
	wsSrv := observerWsSrv(o)
	router := observerRouter(o)
	sref := nextRpcRef()
	http.acrHttpStop(observerHttpSrv(o))
	{
		__xar_t18_tmp762 := wsSrv
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp762) {
			_ = nil
		} else {
			w := __xar_t18_tmp762
			ws.acrWsStop(w)
		}
	}
	if (!alTruthy(__acr_rt_pid_alive(router))) {
		return nil
	} else {
		trySendEngine(router, ObsShutdown{ReplyTo: me, Ref: sref})
		awaitObsReplyOn(router, sref, 25, 1500)
		return stopRouter(router)
	}
}

// Send a typed observer request and extract its reply payload, with a per-call fallback.
// macro
func obsCall(engine any, command any, args any, reply any, fallback any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("eng#"), engine}, []any{alSym("ref#"), []any{alSym("next-rpc-ref")}}},
		[]any{
			alSym("if"),
			[]any{alSym("not"), []any{alSym("__acr_rt_pid_alive"), alSym("eng#")}},
			[]any{alSym("error"), "acr_observer: engine rpc timeout"},
			[]any{
				alSym("progn"),
				[]any{
					alSym("send"),
					alSym("eng#"),
					alCons(command, alCons([]any{alSym("self")}, alCons(alSym("ref#"), args))),
				},
				[]any{
					alSym("match"),
					[]any{alSym("await-obs-reply"), alSym("eng#"), alSym("ref#")},
					[]any{[]any{reply, alSym("_"), alSym("value#")}, alSym("value#")},
					[]any{alSym("_"), fallback},
				},
			},
		},
	}
}

// Register actor target with name, role, and tags; automatically monitors target for DOWN notices.
// Returns the assigned stable integer process ID.
// !caps: (!io !actors)
func observerRegister[M any](o Observer, target AlPid[M], name string, role string, tags []string) int64 {
	router := observerRouter(o)
	if (!alTruthy(__acr_rt_pid_alive(router))) {
		panic("acr_observer: engine rpc timeout")
	} else {
		key := alStr(target)
		proxy := spawnTargetProxy(target, router, key)
		return obsCall(router, obsreg, key(proxy, name, role, tags), obsidreply, 0)
	}
}

// Remove actor target from the observer registry and log an unregister event.
// !caps: (!io !actors)
func observerUnregister[M any](o Observer, target AlPid[M]) bool {
	return obsCall(observerRouter(o), obsunreg, alStr(target)(), obsack, nil)
}

// Record message count delta and optional latency sample (microseconds) for target actor.
// !caps: (!io !actors)
func observerRecordMetric[M any](o Observer, target AlPid[M], msgDelta int64, latencyUs int64) bool {
	return obsCall(observerRouter(o), obsmetric, alStr(target)(msgDelta, latencyUs), obsack, nil)
}

// Append a custom trace or latency event to the bounded ring buffer, returning its sequence number.
// !caps: (!io !actors)
func observerRecordEvent(o Observer, kind string, pidId int64, name string, detail string, latencyUs int64) int64 {
	return obsCall(observerRouter(o), obsrecordevent, kind(pidId, name, detail, latencyUs), obsidreply, 0)
}

// Return all currently tracked process records ordered by registration ID.
// !caps: (!io !actors)
func observerProcesses(o Observer) []ObsProcess {
	return obsCall(observerRouter(o), obsgetprocesses, nil, obsprocessesreply, nil)
}

// Return the tracked ObsProcess record for target actor, or nil if not registered.
// !caps: (!io !actors)
func observerProcessInfo[M any](o Observer, target AlPid[M]) *ObsProcess {
	return obsCall(observerRouter(o), obsgetprocessinfo, alStr(target)(), obsprocinforeply, nil)
}

// Return aggregate live/dead/crash/throughput/ring-buffer summary metrics.
// !caps: (!io !actors)
func observerSummary(o Observer) ObsSummary {
	return obsCall(
		observerRouter(o),
		obsgetsummary,
		nil,
		obssummaryreply,
		makeObssummary(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
	)
}

// Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants.
// !caps: (!io !actors)
func observerInternals(o Observer) ObsInternals {
	return obsCall(
		observerRouter(o),
		obsgetinternals,
		nil,
		obsinternalsreply,
		makeObsinternals(0, 0, 0, 0),
	)
}

// Register or update a supervisor node in the topology tree and monitor its pid.
// Returns the assigned supervisor ID.
// !caps: (!io !actors)
func observerRegisterSupervisor[M any](o Observer, supPid AlPid[M], name string, strategy string, parentId int64, children []int64, restarts int64, health string) int64 {
	router := observerRouter(o)
	if (!alTruthy(__acr_rt_pid_alive(router))) {
		panic("acr_observer: engine rpc timeout")
	} else {
		key := alStr(supPid)
		proxy := spawnTargetProxy(supPid, router, key)
		return obsCall(
			router,
			obsregsup,
			key(proxy, name, strategy, parentId, children, restarts, health),
			obsidreply,
			0,
		)
	}
}

// Remove supervisor node sup-pid from the observer topology registry.
// !caps: (!io !actors)
func observerUnregisterSupervisor[M any](o Observer, supPid AlPid[M]) bool {
	return obsCall(observerRouter(o), obsunregsup, alStr(supPid)(), obsack, nil)
}

// Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer.
// !caps: (!io !actors)
func observerRecordRestart(o Observer, supId int64, detail string) bool {
	return obsCall(observerRouter(o), obsrecordrestart, supId(detail), obsack, nil)
}

// Return all registered supervisor nodes ordered by supervisor ID.
// !caps: (!io !actors)
func observerTree(o Observer) []ObsSupNode {
	return obsCall(observerRouter(o), obsgettree, nil, obstreereply, nil)
}

// Return the latest retained events from the bounded ring buffer in chronological order.
// !caps: (!io !actors)
func observerEvents(o Observer) []ObsEvent {
	return obsCall(observerRouter(o), obsgetevents, nil, obseventsreply, nil)
}

