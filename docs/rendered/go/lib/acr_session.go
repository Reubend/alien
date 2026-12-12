// [Alien pure view (go) | 40 fns, 13 structs | 30 effectful]
// effects: spawn=5
package acr_session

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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }

// module acr_session

// export: sessionclosed, make-sessionclosed, sessionclosed-p, sessionclosed-reason, sessionreply, make-sessionreply, sessionreply-p, sessionreply-value, sessionresult, replychan, session-spawn, session-spawn-bounded, session-close, session-call, sessionwire, sessionpeer, session-send, session-recv, select, offer, offer-p, offer-right, session-select, session-offer, boundedchan, boundedreceiver, bounded-chan-new, bounded-chan-send, bounded-chan-recv, bounded-chan-close, protocol, protocolstep, protocolend, protocolsend, protocolrecv, protocoloffer, protocolselect, protocol-dual, protocol-compatible-p, protocol-deadlock-free-p

// In-band terminal result for an abandoned, crashed or closed session.
type SessionClosed struct {
	Reason AlSym
}

func makeSessionclosed(reason AlSym) SessionClosed {
	return SessionClosed{Reason: reason}
}

// A success wrapper distinguishes even a nil payload from abandonment.
type SessionReply[A any] struct {
	Value A
}

func makeSessionreply[A any](value A) SessionReply[A] {
	return SessionReply[A]{Value: value}
}

// Result of a reply or receive, including peer failure.
type SessionResult[A any] = any /* SessionReply[A] | SessionClosed */

// Per-call wire envelope. The fresh worker pid is the correlation key.
type ReplyFrame[A any] interface {
	isReplyFrame()
}

type SessionAnswer[A any] struct {
	From AlPid[AlSym]
	Result SessionResult[A]
}

func (SessionAnswer[A]) isReplyFrame() {}

// A private-to-the-call, typed destination for the worker's single reply.
type ReplyChan[A any] = AlPid[ReplyFrame[A]]

// Wire protocol for a credited binary conversation (excluding runtime DOWN notices).
type SessionWire[A any] interface {
	isSessionWire()
}

type SessionData[A any] struct {
	From AlPid[AlSym]
	Value A
}

func (SessionData[A]) isSessionWire() {}

type Select[A any] struct {
	From AlPid[AlSym]
	Right bool
}

func (Select[A]) isSessionWire() {}

type SessionAck[A any] struct {
	From AlPid[AlSym]
	Count int64
}

func (SessionAck[A]) isSessionWire() {}

type SessionPending[A any] struct {
	From AlPid[AlSym]
	Count int64
}

func (SessionPending[A]) isSessionWire() {}

type SessionPeerDown[A any] struct {
	From AlPid[AlSym]
	Reason AlSym
}

func (SessionPeerDown[A]) isSessionWire() {}

// The accepted arm of an external choice.
type Offer struct {
	Right bool
}

func makeOffer(right bool) Offer {
	return Offer{Right: right}
}

// The two wire types are fixed together so data receives infer the payload
// from the endpoint, not from an unrelated caller-chosen return annotation.
// gate is an endpoint-local sentinel actor retired synchronously the instant
// this endpoint consumes its peer's terminal DOWN, cleanly separating an
// already-consumed DOWN from one still in flight in rt_acr_reap_actor.
type SessionPeer[Incoming any, Outgoing any] struct {
	Local AlPid[SessionWire[Incoming]]
	Remote AlPid[SessionWire[Outgoing]]
	RemoteId AlPid[AlSym]
	Capacity int64
	Gate AlPid[AlSym]
}

func makeSessionpeer[Incoming any, Outgoing any](local AlPid[SessionWire[Incoming]], remote AlPid[SessionWire[Outgoing]], remoteId AlPid[AlSym], capacity int64, gate AlPid[AlSym]) SessionPeer[Incoming, Outgoing] {
	return SessionPeer[Incoming, Outgoing]{Local: local, Remote: remote, RemoteId: remoteId, Capacity: capacity, Gate: gate}
}

// Endpoint-local sentinel actor: exits on 'close (when its owning endpoint consumes
// peer DOWN) or when its owner exits, leaving zero leaked actors or stale mail.
// local
// !caps: !actors
func sessionGateLoop(owner AlPid[AlSym]) bool {
	__xar_msg := alRecv() // recv-match
	if (__xar_msg == alSym("close")) {
		return true
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		if alEqual(from, owner) {
			return true
		}
	}
	panic("non-exhaustive")
}

// Spawn a sentinel gate actor bound to owner's lifetime.
// local
// !caps: !actors
func sessionSpawnGate(owner AlPid[AlSym]) AlPid[AlSym] {
	return spawn(
		func() any {
			monitor(owner)
			return sessionGateLoop(owner)
		},
		nil,
	)
}

// Discard any unread mail in an exiting worker's private mailbox before retiring its gate
// so ALIEN_ACR_MAX_MBOX=4 always has headroom for the gate's DOWN notice.
// local
// !caps: !actors
func sessionDrainAll() bool {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		__xar_m := alAt(__xar_msg, 1)
		return sessionDrainAll()
	}
}

// Synchronously retire gate and consume its DOWN so (__acr_rt_pid_alive gate) is guaranteed
// nil before returning and zero stale notices or live-actor slots remain.
// local
// !caps: !actors
func sessionRetireGate(gate AlPid[AlSym]) bool {
	if (!alTruthy(__acr_rt_pid_alive(gate))) {
		return true
	} else {
		monitor(gate)
		send(gate, alSym("close"))
		awaitDown(gate)
		return true
	}
}

// Start a local typed worker with an explicit per-lane credit window.
// Each endpoint monitors its peer; call session-close or receive DOWN to finish cleanly.
// !caps: (!actors !e)
func sessionSpawnBounded[Incoming any, Outgoing any, Ignored any](capacity int64, worker func(SessionPeer[Outgoing, Incoming]) Ignored) SessionPeer[Incoming, Outgoing] {
	if (capacity <= 0) {
		panic("session-spawn-bounded: capacity must be positive")
	} else {
		var ownerId AlPid[AlSym] = self()
		var owner AlPid[SessionWire[Incoming]] = self()
		ownerGate := sessionSpawnGate(ownerId)
		rawPeer := spawn(
			func() any {
				monitor(owner)
				var local AlPid[SessionWire[Outgoing]] = self()
				var localId AlPid[AlSym] = self()
				peerGate := sessionSpawnGate(localId)
				send(local, SessionAck{From: ownerId, Count: capacity})
				worker(makeSessionpeer(local, owner, ownerId, capacity, peerGate))
				sessionDrainAll()
				return sessionRetireGate(peerGate)
			},
			nil,
		)
		var peerId AlPid[AlSym] = rawPeer
		var peer AlPid[SessionWire[Outgoing]] = rawPeer
		monitor(peer)
		send(owner, SessionAck{From: peerId, Count: capacity})
		return makeSessionpeer(owner, peer, peerId, capacity, ownerGate)
	}
}

// Start a local typed worker with a default credit window of 2 per lane
// (safe under ALIEN_ACR_MAX_MBOX=4).
// !caps: (!actors !e)
func sessionSpawn[Incoming any, Outgoing any, Ignored any](worker func(SessionPeer[Outgoing, Incoming]) Ignored) SessionPeer[Incoming, Outgoing] {
	return sessionSpawnBounded(2, worker)
}

// Consume the worker's terminal notification so successful calls leave no DOWN behind.
// local
// !caps: !actors
func awaitDown[M any](peer AlPid[M]) AlSym {
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(from, peer) {
			return reason
		}
	}
	panic("non-exhaustive")
}

// Run a call in a fresh, gated worker. Returning nil abandons the reply;
// returning a result publishes it once, before the worker exits. Crashes
// and normal abandonment need no timeout or cooperation from the worker.
// !caps: (!actors !e)
func sessionCall[Req any, Res any](handler func(Req) *SessionResult[Res], request Req) SessionResult[Res] {
	var replyTo ReplyChan[Res] = self()
	var worker AlPid[AlSym] = spawn(
		func() any {
			monitor(replyTo)
			__xar_msg := alRecv() // recv-match
			if (__xar_msg == alSym("start")) {
				result := handler(request)
				if (result == nil) {
					return nil
				} else {
					return send(replyTo, SessionAnswer{From: self(), Result: result})
				}
			}
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				from := alHead(alTail(__xar_msg))
				_ = from
				if alEqual(from, replyTo) {
					return nil
				}
			}
			return nil
		},
		nil,
	)
	monitor(worker)
	send(worker, alSym("start"))
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(SessionAnswer); ok {
		from := __xar_v.From
		_ = from
		result := __xar_v.Result
		_ = result
		if alEqual(from, worker) {
			awaitDown(worker)
			return result
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(from, worker) {
			return makeSessionclosed(reason)
		}
	}
	panic("non-exhaustive")
}

// Drain any queued credit acks and local pending credit counters from peer without blocking.
// local
// !caps: !actors
func sessionDrainAcks[M any](peer AlPid[M]) bool {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(SessionAck); ok {
			from := __xar_v.From
			_ = from
			if alEqual(from, peer) {
				return sessionDrainAcks(peer)
			}
		}
		if __xar_v, ok := __xar_m.(SessionPending); ok {
			from := __xar_v.From
			_ = from
			if alEqual(from, peer) {
				return sessionDrainAcks(peer)
			}
		}
		panic("non-exhaustive")
	}
}

// Pop any local unacknowledged receive count for peer without blocking.
// local
// !caps: !actors
func sessionPopPending[M any](peer AlPid[M]) int64 {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return 0
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(SessionPending); ok {
			from := __xar_v.From
			_ = from
			count := __xar_v.Count
			_ = count
			if alEqual(from, peer) {
				return count
			}
		}
		panic("non-exhaustive")
	}
}

// Batch returned credits by the lane capacity so at most one SessionAck is ever in flight per lane
// and endpoint mailbox occupancy never exceeds capacity + 2 (so capacity 2 fits ALIEN_ACR_MAX_MBOX=4).
// local
// !caps: !actors
func sessionReturnCredit[A any, B any](owner AlPid[SessionWire[A]], peer AlPid[SessionWire[B]], peerId AlPid[AlSym], cap_2 int64) bool {
	if (cap_2 <= 1) {
		send(peer, SessionAck{From: self(), Count: 1})
		return true
	} else {
		n := alWrap((sessionPopPending(peer) + 1))
		if (n >= cap_2) {
			send(peer, SessionAck{From: self(), Count: n})
			return true
		} else {
			send(owner, SessionPending{From: peerId, Count: n})
			return true
		}
	}
}

// Spend one outgoing credit before sending a frame; record peer DOWN if observed, and fail
// immediately if this endpoint's gate is already retired (peer DOWN already consumed).
// local
// !caps: !actors
func sessionSpend[A any, B any](endpoint SessionPeer[A, B]) bool {
	owner := sessionpeerLocal(endpoint)
	peer := sessionpeerRemote(endpoint)
	gate := sessionpeerGate(endpoint)
	if ((!(alEqual(self(), owner))) || (!alTruthy(__acr_rt_pid_alive(gate)))) {
		return nil
	} else {
		dead := func() any {
			__xar_msg := alRecvTimeout(0) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(SessionPeerDown); ok {
					from := __xar_v.From
					_ = from
					reason := __xar_v.Reason
					_ = reason
					if alEqual(from, peer) {
						send(owner, SessionPeerDown{From: from, Reason: reason})
						return true
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					from := alHead(alTail(__xar_m))
					_ = from
					reason := alHead(alTail(alTail(__xar_m)))
					_ = reason
					if alEqual(from, peer) {
						sessionDrainAcks(peer)
						send(owner, SessionPeerDown{From: from, Reason: reason})
						return true
					}
				}
				return nil
			}
		}()
		if alTruthy(dead) {
			return nil
		} else {
			__xar_msg := alRecv() // recv-match
			if __xar_v, ok := __xar_msg.(SessionAck); ok {
				from := __xar_v.From
				_ = from
				count := __xar_v.Count
				_ = count
				if alEqual(from, peer) {
					if (count > 1) {
						send(owner, SessionAck{From: from, Count: alWrap((count - 1))})
					}
					return true
				}
			}
			if __xar_v, ok := __xar_msg.(SessionPeerDown); ok {
				from := __xar_v.From
				_ = from
				reason := __xar_v.Reason
				_ = reason
				if alEqual(from, peer) {
					send(owner, SessionPeerDown{From: from, Reason: reason})
					return nil
				}
			}
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				from := alHead(alTail(__xar_msg))
				_ = from
				reason := alHead(alTail(alTail(__xar_msg)))
				_ = reason
				if alEqual(from, peer) {
					sessionDrainAcks(peer)
					send(owner, SessionPeerDown{From: from, Reason: reason})
					return nil
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Send a credited typed data step to the peer in a local session.
// !caps: !actors
func sessionSend[A any, B any](endpoint SessionPeer[A, B], value B) bool {
	if alTruthy(sessionSpend(endpoint)) {
		send(sessionpeerRemote(endpoint), SessionData{From: self(), Value: value})
		return true
	} else {
		panic("non-exhaustive")
	}
}

// Receive the next frame from a monitored peer, returning batched credit. A choice
// in a data step is an error, rather than a message to skip past.
// !caps: !actors
func sessionRecv[A any, B any](endpoint SessionPeer[A, B]) SessionResult[A] {
	owner := sessionpeerLocal(endpoint)
	peer := sessionpeerRemote(endpoint)
	peerId := sessionpeerRemoteId(endpoint)
	cap_2 := sessionpeerCapacity(endpoint)
	gate := sessionpeerGate(endpoint)
	if (!(alEqual(self(), owner))) {
		return makeSessionclosed(alSym("not-owner"))
	} else if (!alTruthy(__acr_rt_pid_alive(gate))) {
		return makeSessionclosed(alSym("closed"))
	} else {
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(SessionData); ok {
			from := __xar_v.From
			_ = from
			value := __xar_v.Value
			_ = value
			if alEqual(from, peer) {
				sessionReturnCredit(owner, peer, peerId, cap_2)
				return makeSessionreply(value)
			}
		}
		if __xar_v, ok := __xar_msg.(Select); ok {
			from := __xar_v.From
			_ = from
			if alEqual(from, peer) {
				sessionReturnCredit(owner, peer, peerId, cap_2)
				return makeSessionclosed(alSym("protocol"))
			}
		}
		if __xar_v, ok := __xar_msg.(SessionPeerDown); ok {
			from := __xar_v.From
			_ = from
			reason := __xar_v.Reason
			_ = reason
			if alEqual(from, peer) {
				sessionDrainAcks(peer)
				sessionRetireGate(gate)
				return makeSessionclosed(reason)
			}
		}
		if (alIsPair(__xar_msg) &&
			(alHead(__xar_msg) == alSym("down")) &&
			(alIsPair(alTail(__xar_msg)) &&
				(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
			from := alHead(alTail(__xar_msg))
			_ = from
			reason := alHead(alTail(alTail(__xar_msg)))
			_ = reason
			if alEqual(from, peer) {
				sessionDrainAcks(peer)
				sessionRetireGate(gate)
				return makeSessionclosed(reason)
			}
		}
		panic("non-exhaustive")
	}
}

// Choose the next branch (nil left, t right) for both session participants.
// !caps: !actors
func sessionSelect[A any, B any](endpoint SessionPeer[A, B], right bool) bool {
	if alTruthy(sessionSpend(endpoint)) {
		send(sessionpeerRemote(endpoint), Select{From: self(), Right: right})
		return true
	} else {
		panic("non-exhaustive")
	}
}

// Accept the peer's choice, returning batched credit, or report a wrong step or peer exit.
// !caps: !actors
func sessionOffer[A any, B any](endpoint SessionPeer[A, B]) any /* Offer | SessionClosed */ {
	owner := sessionpeerLocal(endpoint)
	peer := sessionpeerRemote(endpoint)
	peerId := sessionpeerRemoteId(endpoint)
	cap_2 := sessionpeerCapacity(endpoint)
	gate := sessionpeerGate(endpoint)
	if (!(alEqual(self(), owner))) {
		return makeSessionclosed(alSym("not-owner"))
	} else if (!alTruthy(__acr_rt_pid_alive(gate))) {
		return makeSessionclosed(alSym("closed"))
	} else {
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(Select); ok {
			from := __xar_v.From
			_ = from
			right := __xar_v.Right
			_ = right
			if alEqual(from, peer) {
				sessionReturnCredit(owner, peer, peerId, cap_2)
				return makeOffer(right)
			}
		}
		if __xar_v, ok := __xar_msg.(SessionData); ok {
			from := __xar_v.From
			_ = from
			if alEqual(from, peer) {
				sessionReturnCredit(owner, peer, peerId, cap_2)
				return makeSessionclosed(alSym("protocol"))
			}
		}
		if __xar_v, ok := __xar_msg.(SessionPeerDown); ok {
			from := __xar_v.From
			_ = from
			reason := __xar_v.Reason
			_ = reason
			if alEqual(from, peer) {
				sessionDrainAcks(peer)
				sessionRetireGate(gate)
				return makeSessionclosed(reason)
			}
		}
		if (alIsPair(__xar_msg) &&
			(alHead(__xar_msg) == alSym("down")) &&
			(alIsPair(alTail(__xar_msg)) &&
				(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
			from := alHead(alTail(__xar_msg))
			_ = from
			reason := alHead(alTail(alTail(__xar_msg)))
			_ = reason
			if alEqual(from, peer) {
				sessionDrainAcks(peer)
				sessionRetireGate(gate)
				return makeSessionclosed(reason)
			}
		}
		panic("non-exhaustive")
	}
}

// Drain remaining peer frames and credits until the peer's terminal DOWN arrives,
// then retire the endpoint gate so subsequent calls return SessionClosed 'closed immediately.
// local
// !caps: !actors
func sessionJoinPeer[M any](peer AlPid[M], gate AlPid[AlSym]) any /* bool | SessionClosed */ {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(SessionPeerDown); ok {
		from := __xar_v.From
		_ = from
		reason := __xar_v.Reason
		_ = reason
		if alEqual(from, peer) {
			sessionDrainAcks(peer)
			sessionRetireGate(gate)
			if alEq(reason, alSym("normal")) {
				return true
			} else {
				return makeSessionclosed(reason)
			}
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(from, peer) {
			sessionDrainAcks(peer)
			sessionRetireGate(gate)
			if alEq(reason, alSym("normal")) {
				return true
			} else {
				return makeSessionclosed(reason)
			}
		}
	}
	if __xar_v, ok := __xar_msg.(SessionAck); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, peer) {
			return sessionJoinPeer(peer, gate)
		}
	}
	if __xar_v, ok := __xar_msg.(SessionPending); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, peer) {
			return sessionJoinPeer(peer, gate)
		}
	}
	if __xar_v, ok := __xar_msg.(SessionData); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, peer) {
			return sessionJoinPeer(peer, gate)
		}
	}
	if __xar_v, ok := __xar_msg.(Select); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, peer) {
			return sessionJoinPeer(peer, gate)
		}
	}
	panic("non-exhaustive")
}

// Finish a local session cleanly when the owner ends on send/select, draining
// remaining credits and consuming the peer's DOWN notice with zero stale messages.
// !caps: !actors
func sessionClose[A any, B any](endpoint SessionPeer[A, B]) any /* bool | SessionClosed */ {
	peer := sessionpeerRemote(endpoint)
	gate := sessionpeerGate(endpoint)
	if (!(alEqual(self(), sessionpeerLocal(endpoint)))) {
		return makeSessionclosed(alSym("not-owner"))
	} else if (!alTruthy(__acr_rt_pid_alive(gate))) {
		return makeSessionclosed(alSym("closed"))
	} else {
		return sessionJoinPeer(peer, gate)
	}
}

// The private consumer inbox holds only credited data, EOF, producer abort, and local batch count.
type BoundedFrame[A any] interface {
	isBoundedFrame()
}

type BoundedItem[A any] struct {
	Value A
}

func (BoundedItem[A]) isBoundedFrame() {}

type BoundedEnd[A any] struct{}

func (BoundedEnd[A]) isBoundedFrame() {}

type BoundedAbort[A any] struct {
	Reason AlSym
}

func (BoundedAbort[A]) isBoundedFrame() {}

type BoundedPending[A any] struct {
	Count int64
}

func (BoundedPending[A]) isBoundedFrame() {}

// Single-shot acknowledgement from the coordinator to the producer, also used once as its start-up notice.
type ChanReply interface {
	isChanReply()
}

type ChanAck struct {
	From AlPid[AlSym]
	Result any /* bool | SessionClosed */
}

func (ChanAck) isChanReply() {}

// Pending producer payload parked at the coordinator while credits == 0 (supports nil payloads).
type PendingSend[A any] interface {
	isPendingSend()
}

type NoPendingSend[A any] struct{}

func (NoPendingSend[A]) isPendingSend() {}

type HasPendingSend[A any] struct {
	Value A
}

func (HasPendingSend[A]) isPendingSend() {}

// Messages delivered to the per-channel credit and atomic handoff coordinator.
type ChanCtrlMsg[A any] interface {
	isChanCtrlMsg()
}

type ChanSendReq[A any] struct {
	Reply AlPid[ChanReply]
	Value A
}

func (ChanSendReq[A]) isChanCtrlMsg() {}

type ChanCloseReq[A any] struct {
	Reply AlPid[ChanReply]
}

func (ChanCloseReq[A]) isChanCtrlMsg() {}

type ChanCredit[A any] struct {
	From AlPid[AlSym]
	Count int64
}

func (ChanCredit[A]) isChanCtrlMsg() {}

type ChanDrained[A any] struct {
	From AlPid[AlSym]
}

func (ChanDrained[A]) isChanCtrlMsg() {}

// An actor-local SPSC writer backed by a monitored credit and handoff coordinator.
type BoundedChan[A any] struct {
	Owner AlPid[ChanReply]
	Ctrl AlPid[ChanCtrlMsg[A]]
	Capacity int64
}

func makeBoundedchan[A any](owner AlPid[ChanReply], ctrl AlPid[ChanCtrlMsg[A]], capacity int64) BoundedChan[A] {
	return BoundedChan[A]{Owner: owner, Ctrl: ctrl, Capacity: capacity}
}

// The read capability belongs to the private consumer worker.
type BoundedReceiver[A any] struct {
	Reader AlPid[BoundedFrame[A]]
	Ctrl AlPid[ChanCtrlMsg[A]]
	Batch int64
}

func makeBoundedreceiver[A any](reader AlPid[BoundedFrame[A]], ctrl AlPid[ChanCtrlMsg[A]], batch int64) BoundedReceiver[A] {
	return BoundedReceiver[A]{Reader: reader, Ctrl: ctrl, Batch: batch}
}

// Return t iff the coordinator holds an unacknowledged producer send waiting for credit.
// local
func pendingSendP[A any](ps PendingSend[A]) bool {
	__xar_m := ps
	if _, ok := __xar_m.(HasPendingSend[A]); ok {
		return true
	}
	if _, ok := __xar_m.(NoPendingSend[A]); ok {
		return nil
	}
	panic("non-exhaustive")
}

// After the producer exits without completing EOF, wait until a free slot is guaranteed (via credit
// return if sent is nil), deliver BoundedAbort once, and exit once the consumer exits.
// local
// !caps: !actors
func chanCtrlOwnerDead[A any](worker AlPid[BoundedFrame[A]], reason AlSym, sent bool) bool {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(ChanCredit); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, worker) {
			if alTruthy(sent) {
				return chanCtrlOwnerDead(worker, reason, true)
			} else {
				send(worker, BoundedAbort{Reason: reason})
				return chanCtrlOwnerDead(worker, reason, true)
			}
		}
	}
	if __xar_v, ok := __xar_msg.(ChanDrained); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, worker) {
			return chanCtrlOwnerDead(worker, reason, true)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		if alEqual(from, worker) {
			return true
		}
	}
	panic("non-exhaustive")
}

// After the consumer dies before close, answer further sends immediately with SessionClosed;
// answer the producer's close the same way and exit, or exit once the producer terminates.
// local
// !caps: !actors
func chanCtrlDead(owner AlPid[ChanReply], reason AlSym) bool {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(ChanSendReq); ok {
		reply := __xar_v.Reply
		_ = reply
		send(reply, ChanAck{From: self(), Result: makeSessionclosed(reason)})
		return chanCtrlDead(owner, reason)
	}
	if __xar_v, ok := __xar_msg.(ChanCloseReq); ok {
		reply := __xar_v.Reply
		_ = reply
		send(reply, ChanAck{From: self(), Result: makeSessionclosed(reason)})
		return true
	}
	if _, ok := __xar_msg.(ChanCredit); ok {
		return chanCtrlDead(owner, reason)
	}
	if _, ok := __xar_msg.(ChanDrained); ok {
		return chanCtrlDead(owner, reason)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		if alEqual(from, owner) {
			return true
		}
	}
	panic("non-exhaustive")
}

// Wait for consumer exit after BoundedEnd has already been delivered atomically by the coordinator, then
// answer the close and exit. If the producer dies first, the consumer already has BoundedEnd and exits cleanly.
// local
// !caps: !actors
func chanCtrlJoining[A any](owner AlPid[ChanReply], worker AlPid[BoundedFrame[A]], drained bool) bool {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(ChanCredit); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, worker) {
			return chanCtrlJoining(owner, worker, drained)
		}
	}
	if __xar_v, ok := __xar_msg.(ChanDrained); ok {
		from := __xar_v.From
		_ = from
		if alEqual(from, worker) {
			return chanCtrlJoining(owner, worker, true)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(from, worker) {
			if (alTruthy(drained) && alEq(reason, alSym("normal"))) {
				send(owner, ChanAck{From: self(), Result: true})
			} else {
				send(owner, ChanAck{From: self(), Result: makeSessionclosed(reason)})
			}
			return true
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		if alEqual(from, owner) {
			return true
		}
	}
	panic("non-exhaustive")
}

// Receive the next control or lifecycle event for the bounded channel coordinator.
// local
// !caps: !actors
func chanCtrlRecv[A any](owner AlPid[ChanReply], worker AlPid[BoundedFrame[A]], credits int64, pendingSend PendingSend[A], waitingClose bool) bool {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(ChanSendReq); ok {
		reply := __xar_v.Reply
		_ = reply
		value := __xar_v.Value
		_ = value
		if (credits > 0) {
			send(worker, BoundedItem{Value: value})
			send(reply, ChanAck{From: self(), Result: true})
			return chanCtrlLoop(owner, worker, alWrap((credits - 1)), NoPendingSend[A]{}, nil)
		} else {
			return chanCtrlLoop(owner, worker, credits, HasPendingSend[A]{Value: value}, nil)
		}
	}
	if __xar_v, ok := __xar_msg.(ChanCloseReq); ok {
		_reply := __xar_v.Reply
		_ = _reply
		if (credits > 0) {
			send(worker, BoundedEnd{})
			return chanCtrlJoining(owner, worker, nil)
		} else {
			return chanCtrlLoop(owner, worker, credits, NoPendingSend[A]{}, true)
		}
	}
	if __xar_v, ok := __xar_msg.(ChanCredit); ok {
		from := __xar_v.From
		_ = from
		count := __xar_v.Count
		_ = count
		if alEqual(from, worker) {
			return chanCtrlLoop(owner, worker, alWrap((credits + count)), pendingSend, waitingClose)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(from, worker) {
			if alTruthy(waitingClose) {
				send(owner, ChanAck{From: self(), Result: makeSessionclosed(reason)})
				return true
			} else if alTruthy(pendingSendP(pendingSend)) {
				send(owner, ChanAck{From: self(), Result: makeSessionclosed(reason)})
				return chanCtrlDead(owner, reason)
			} else {
				return chanCtrlDead(owner, reason)
			}
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		from := alHead(alTail(__xar_msg))
		_ = from
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(from, owner) {
			if (credits > 0) {
				send(worker, BoundedAbort{Reason: reason})
				return chanCtrlOwnerDead(worker, reason, true)
			} else {
				return chanCtrlOwnerDead(worker, reason, nil)
			}
		}
	}
	panic("non-exhaustive")
}

// Coordinate bounded channel credits and atomic frame/EOF handoff so credits never leak when a
// producer raises or dies, consumer mailboxes never exceed capacity, and neither side is orphaned.
// local
// !caps: !actors
func chanCtrlLoop[A any](owner AlPid[ChanReply], worker AlPid[BoundedFrame[A]], credits int64, pendingSend PendingSend[A], waitingClose bool) bool {
	__xar_m := pendingSend
	if __xar_v, ok := __xar_m.(HasPendingSend[A]); ok {
		value := __xar_v.Value
		_ = value
		if (credits > 0) {
			send(worker, BoundedItem{Value: value})
			send(owner, ChanAck{From: self(), Result: true})
			return chanCtrlLoop(owner, worker, alWrap((credits - 1)), NoPendingSend[A]{}, nil)
		} else {
			return chanCtrlRecv(owner, worker, credits, pendingSend, nil)
		}
	}
	if _, ok := __xar_m.(NoPendingSend[A]); ok {
		if (alTruthy(waitingClose) && (credits > 0)) {
			send(worker, BoundedEnd{})
			return chanCtrlJoining(owner, worker, nil)
		} else {
			return chanCtrlRecv(owner, worker, credits, pendingSend, waitingClose)
		}
	}
	panic("non-exhaustive")
}

// Start a credit coordinator that spawns and monitors the private consumer itself and then reports ready, so
// neither actor can be orphaned: a producer that dies at any point leaves the coordinator to abort the consumer,
// and a failed consumer spawn ends the coordinator, which this call raises as an error. Consumer credit returns
// are batched at ceil(capacity/2) so at most 2 credit messages can be in flight, preserving mailbox headroom
// for DOWN even when capacity == ALIEN_ACR_MAX_MBOX.
// !caps: (!actors !e)
func boundedChanNew[A any, Ignored any](capacity int64, consume func(BoundedReceiver[A]) Ignored) BoundedChan[A] {
	if (capacity <= 0) {
		panic("bounded-chan-new: capacity must be positive")
	} else {
		var owner AlPid[ChanReply] = self()
		batch := alWrap((alWrap(alDiv(capacity, 2)) + (capacity & 1)))
		var ctrl AlPid[ChanCtrlMsg[A]] = spawn(
			func() any {
				monitor(owner)
				var me AlPid[ChanCtrlMsg[A]] = self()
				rawWorker := spawn(
					func() any {
						var reader AlPid[BoundedFrame[A]] = self()
						return consume(makeBoundedreceiver(reader, me, batch))
					},
					nil,
				)
				var worker AlPid[BoundedFrame[A]] = rawWorker
				monitor(worker)
				send(owner, ChanAck{From: self(), Result: true})
				return chanCtrlLoop(owner, worker, capacity, NoPendingSend[A]{}, nil)
			},
			nil,
		)
		monitor(ctrl)
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(ChanAck); ok {
			from := __xar_v.From
			_ = from
			if alEqual(from, ctrl) {
				return makeBoundedchan(owner, ctrl, capacity)
			}
		}
		if (alIsPair(__xar_msg) &&
			(alHead(__xar_msg) == alSym("down")) &&
			(alIsPair(alTail(__xar_msg)) &&
				(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
			from := alHead(alTail(__xar_msg))
			_ = from
			reason := alHead(alTail(alTail(__xar_msg)))
			_ = reason
			if alEqual(from, ctrl) {
				panic(alCat("bounded-chan-new: coordinator exited before start: ", alStr(reason)))
			}
		}
		panic("non-exhaustive")
	}
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p).
// Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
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

// Answer an operation on a coordinator that has exited. A finished close already consumed its DOWN; the DOWN
// of a coordinator that crashed or was killed is consumed here once it has arrived, reporting its reason.
// local
// !caps: !actors
func chanExitedResult[M any](ctrl AlPid[M]) SessionClosed {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return makeSessionclosed(alSym("closed"))
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			from := alHead(alTail(__xar_m))
			_ = from
			reason := alHead(alTail(alTail(__xar_m)))
			_ = reason
			if alEqual(from, ctrl) {
				return makeSessionclosed(reason)
			}
		}
		panic("non-exhaustive")
	}
}

// Atomically enqueue an item through the coordinator, blocking only when no credit is available.
// Sends after SessionClosed or after close return SessionClosed immediately without blocking.
// !caps: !actors
func boundedChanSend[A any](ch BoundedChan[A], value A) any /* bool | SessionClosed */ {
	owner := boundedchanOwner(ch)
	ctrl := boundedchanCtrl(ch)
	if (!(alEqual(self(), owner))) {
		return makeSessionclosed(alSym("not-owner"))
	} else if (!alTruthy(__acr_rt_pid_alive(ctrl))) {
		return chanExitedResult(ctrl)
	} else {
		send(ctrl, ChanSendReq{Reply: owner, Value: value})
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(ChanAck); ok {
			from := __xar_v.From
			_ = from
			result := __xar_v.Result
			_ = result
			if alEqual(from, ctrl) {
				return result
			}
		}
		if (alIsPair(__xar_msg) &&
			(alHead(__xar_msg) == alSym("down")) &&
			(alIsPair(alTail(__xar_msg)) &&
				(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
			from := alHead(alTail(__xar_msg))
			_ = from
			reason := alHead(alTail(alTail(__xar_msg)))
			_ = reason
			if alEqual(from, ctrl) {
				return makeSessionclosed(reason)
			}
		}
		panic("non-exhaustive")
	}
}

// Pop any local batched credit count without blocking.
// local
// !caps: !actors
func boundedPopPending() int64 {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return 0
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(BoundedPending); ok {
			count := __xar_v.Count
			_ = count
			return count
		}
		panic("non-exhaustive")
	}
}

// Consume the next item in FIFO order, batching credit returns so at most
// two credit messages can be in flight at once. EOF and producer abort are final.
// !caps: !actors
func boundedChanRecv[A any](receiver BoundedReceiver[A]) SessionResult[A] {
	reader := boundedreceiverReader(receiver)
	ctrl := boundedreceiverCtrl(receiver)
	batch := boundedreceiverBatch(receiver)
	if (!(alEqual(self(), reader))) {
		return makeSessionclosed(alSym("not-owner"))
	} else {
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(BoundedItem); ok {
			value := __xar_v.Value
			_ = value
			if (batch <= 1) {
				send(ctrl, ChanCredit{From: self(), Count: 1})
			} else {
				n := alWrap((boundedPopPending() + 1))
				if (n >= batch) {
					send(ctrl, ChanCredit{From: self(), Count: n})
				} else {
					send(reader, BoundedPending{Count: n})
				}
			}
			return makeSessionreply(value)
		}
		if _, ok := __xar_msg.(BoundedEnd); ok {
			boundedPopPending()
			send(ctrl, ChanDrained{From: self()})
			return makeSessionclosed(alSym("closed"))
		}
		if __xar_v, ok := __xar_msg.(BoundedAbort); ok {
			reason := __xar_v.Reason
			_ = reason
			boundedPopPending()
			return makeSessionclosed(reason)
		}
		panic("non-exhaustive")
	}
}

// Atomically send credited EOF through the coordinator, join the consumer, and consume the coordinator's
// DOWN, so a finished close leaves no actor behind even in a long-lived producer. Closes or sends after
// close or SessionClosed return SessionClosed immediately without blocking.
// !caps: !actors
func boundedChanClose[A any](ch BoundedChan[A]) any /* bool | SessionClosed */ {
	owner := boundedchanOwner(ch)
	ctrl := boundedchanCtrl(ch)
	if (!(alEqual(self(), owner))) {
		return makeSessionclosed(alSym("not-owner"))
	} else if (!alTruthy(__acr_rt_pid_alive(ctrl))) {
		return chanExitedResult(ctrl)
	} else {
		send(ctrl, ChanCloseReq{Reply: owner})
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(ChanAck); ok {
			from := __xar_v.From
			_ = from
			res := __xar_v.Result
			_ = res
			if alEqual(from, ctrl) {
				awaitDown(ctrl)
				return res
			}
		}
		if (alIsPair(__xar_msg) &&
			(alHead(__xar_msg) == alSym("down")) &&
			(alIsPair(alTail(__xar_msg)) &&
				(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
			from := alHead(alTail(__xar_msg))
			_ = from
			reason := alHead(alTail(alTail(__xar_msg)))
			_ = reason
			if alEqual(from, ctrl) {
				return makeSessionclosed(reason)
			}
		}
		panic("non-exhaustive")
	}
}

// Finite graph node. Payload labels are application-level type names;
// choice edge order is significant (left then right).
type ProtocolStep interface {
	isProtocolStep()
}

type ProtocolEnd struct{}

func (ProtocolEnd) isProtocolStep() {}

type ProtocolSend struct {
	Label AlSym
	Next int64
}

func (ProtocolSend) isProtocolStep() {}

type ProtocolRecv struct {
	Label AlSym
	Next int64
}

func (ProtocolRecv) isProtocolStep() {}

type ProtocolOffer struct {
	Left int64
	Right int64
}

func (ProtocolOffer) isProtocolStep() {}

type ProtocolSelect struct {
	Left int64
	Right int64
}

func (ProtocolSelect) isProtocolStep() {}

// Node zero is the initial state; edges are zero-based indices, including back edges.
type Protocol = []ProtocolStep

// Swap node directions without changing the graph topology or labels.
// local
func dualStep(step ProtocolStep) ProtocolStep {
	__xar_m := step
	if _, ok := __xar_m.(ProtocolEnd); ok {
		return step
	}
	if __xar_v, ok := __xar_m.(ProtocolSend); ok {
		label := __xar_v.Label
		_ = label
		next := __xar_v.Next
		_ = next
		return ProtocolRecv{Label: label, Next: next}
	}
	if __xar_v, ok := __xar_m.(ProtocolRecv); ok {
		label := __xar_v.Label
		_ = label
		next := __xar_v.Next
		_ = next
		return ProtocolSend{Label: label, Next: next}
	}
	if __xar_v, ok := __xar_m.(ProtocolOffer); ok {
		left := __xar_v.Left
		_ = left
		right := __xar_v.Right
		_ = right
		return ProtocolSelect{Left: left, Right: right}
	}
	if __xar_v, ok := __xar_m.(ProtocolSelect); ok {
		left := __xar_v.Left
		_ = left
		right := __xar_v.Right
		_ = right
		return ProtocolOffer{Left: left, Right: right}
	}
	panic("non-exhaustive")
}

// Build the vector of dual nodes in original index order without apply-arity limits.
// local
func dualNodes(p Protocol, i int64, n int64, acc Protocol) Protocol {
	if (i >= n) {
		return acc
	} else {
		return dualNodes(p, alWrap((i + 1)), n, alPut(acc, i, dualStep(alAt(p, i))))
	}
}

// Construct the dual finite automaton, leaving malformed edges for validation.
func protocolDual(p Protocol) Protocol {
	return dualNodes(p, 0, alLen(p), p)
}

// Check that a state reference is valid before indexing.
// local
func validIndex(i int64, n int64) bool {
	return ((i >= 0) && (i < n))
}

// Reject malformed edges, even in unreachable states.
// local
func validNodes(p Protocol, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		return (alTruthy(func() any {
				__xar_m := alAt(p, i)
				if _, ok := __xar_m.(ProtocolEnd); ok {
					return true
				}
				if __xar_v, ok := __xar_m.(ProtocolSend); ok {
					next := __xar_v.Next
					_ = next
					return validIndex(next, n)
				}
				if __xar_v, ok := __xar_m.(ProtocolRecv); ok {
					next := __xar_v.Next
					_ = next
					return validIndex(next, n)
				}
				if __xar_v, ok := __xar_m.(ProtocolOffer); ok {
					l := __xar_v.Left
					_ = l
					r := __xar_v.Right
					_ = r
					return alAnd(validIndex(l, n), func() any { return validIndex(r, n) })
				}
				if __xar_v, ok := __xar_m.(ProtocolSelect); ok {
					l := __xar_v.Left
					_ = l
					r := __xar_v.Right
					_ = r
					return alAnd(validIndex(l, n), func() any { return validIndex(r, n) })
				}
				return nil
			}()) &&
			alTruthy(validNodes(p, alWrap((i + 1)), n)))
	}
}

// Compare one pair of node heads and enqueue their continuations.
// Nil is an empty worklist, not a mismatch, so mismatch uses a symbol.
// local
func dualEdges(a ProtocolStep, b ProtocolStep, todo []struct{ Head int64; Tail int64 }) any /* AlSym | []struct{ Head int64; Tail int64 } */ {
	__xar_m := alCons(a, b)
	if (alIsPair(__xar_m) && func() bool { _, ok := alHead(__xar_m).(ProtocolEnd); return ok }() && func() bool { _, ok := alTail(__xar_m).(ProtocolEnd); return ok }()) {
		return todo
	}
	if (alIsPair(__xar_m) && func() bool { _, ok := alHead(__xar_m).(ProtocolSend); return ok }() && func() bool { _, ok := alTail(__xar_m).(ProtocolRecv); return ok }()) {
		l := alHead(__xar_m).(ProtocolSend).Label
		_ = l
		n := alHead(__xar_m).(ProtocolSend).Next
		_ = n
		r := alTail(__xar_m).(ProtocolRecv).Label
		_ = r
		m := alTail(__xar_m).(ProtocolRecv).Next
		_ = m
		if alEq(l, r) {
			return alCons(alCons(n, m), todo)
		} else {
			return alSym("mismatch")
		}
	}
	if (alIsPair(__xar_m) && func() bool { _, ok := alHead(__xar_m).(ProtocolRecv); return ok }() && func() bool { _, ok := alTail(__xar_m).(ProtocolSend); return ok }()) {
		l := alHead(__xar_m).(ProtocolRecv).Label
		_ = l
		n := alHead(__xar_m).(ProtocolRecv).Next
		_ = n
		r := alTail(__xar_m).(ProtocolSend).Label
		_ = r
		m := alTail(__xar_m).(ProtocolSend).Next
		_ = m
		if alEq(l, r) {
			return alCons(alCons(n, m), todo)
		} else {
			return alSym("mismatch")
		}
	}
	if (alIsPair(__xar_m) && func() bool { _, ok := alHead(__xar_m).(ProtocolOffer); return ok }() && func() bool { _, ok := alTail(__xar_m).(ProtocolSelect); return ok }()) {
		l := alHead(__xar_m).(ProtocolOffer).Left
		_ = l
		r := alHead(__xar_m).(ProtocolOffer).Right
		_ = r
		m := alTail(__xar_m).(ProtocolSelect).Left
		_ = m
		n := alTail(__xar_m).(ProtocolSelect).Right
		_ = n
		return alCons(alCons(l, m), alCons(alCons(r, n), todo))
	}
	if (alIsPair(__xar_m) && func() bool { _, ok := alHead(__xar_m).(ProtocolSelect); return ok }() && func() bool { _, ok := alTail(__xar_m).(ProtocolOffer); return ok }()) {
		l := alHead(__xar_m).(ProtocolSelect).Left
		_ = l
		r := alHead(__xar_m).(ProtocolSelect).Right
		_ = r
		m := alTail(__xar_m).(ProtocolOffer).Left
		_ = m
		n := alTail(__xar_m).(ProtocolOffer).Right
		_ = n
		return alCons(alCons(l, m), alCons(alCons(r, n), todo))
	}
	return alSym("mismatch")
}

// Explore the product only once per pair; cycles and different node numbering are allowed.
// local
func dualWork(a Protocol, b Protocol, todo []struct{ Head int64; Tail int64 }, seen map[int64]map[int64]bool) bool {
	if (todo == nil) {
		return true
	} else {
		edge := alHead(todo)
		i := alHead(edge)
		j := alTail(edge)
		var row map[int64]bool = alMapGetOr(seen, i, map[any]any{})
		if alHas(row, j) {
			return dualWork(a, b, alTail(todo), seen)
		} else {
			next := dualEdges(alAt(a, i), alAt(b, j), alTail(todo))
			if symbolp(next) {
				return nil
			} else {
				return dualWork(a, b, next, alPut(seen, i, alPut(row, j, true)))
			}
		}
	}
}

// Validate both graphs and check exact duality at their initial states.
func protocolCompatibleP(a Protocol, b Protocol) bool {
	na := alLen(a)
	nb := alLen(b)
	return ((na > 0) &&
		(nb > 0) &&
		alTruthy(validNodes(a, 0, na)) &&
		alTruthy(validNodes(b, 0, nb)) &&
		alTruthy(dualWork(a, b, []any{alCons(0, 0)}, map[any]any{})))
}

// Exact duals with positive credit capacity can step until end under credited
// session lanes (session-spawn-bounded). This checks descriptors, not callbacks.
func protocolDeadlockFreeP(a Protocol, b Protocol, capacity int64) bool {
	return ((capacity > 0) && alTruthy(protocolCompatibleP(a, b)))
}

