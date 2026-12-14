// [Alien pure view (go) | 29 fns, 7 structs | 16 effectful]
// effects: spawn=2
package acr_grpc_health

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

// module acr_grpc_health

// export: grpc-health-unknown, grpc-health-serving, grpc-health-not-serving, grpc-health-service-unknown, grpc-health-status-name, grpc-health-encode-req, grpc-health-decode-req, grpc-health-encode-resp, grpc-health-decode-resp, grpchealth, grpchealthcheckres, make-grpchealthcheckres, grpchealthcheckres-grpc-status, grpchealthcheckres-serving-status, grpchealthcheckres-message, grpc-health-new, grpc-health-set, grpc-health-del, grpc-health-get, grpc-health-stop, grpc-health-mount, grpc-health-check

// import acr_proto as pb

// import common_util as _cu

// import acr_grpc as grpc

// import result

// HealthCheckResponse.ServingStatus UNKNOWN (0).
func grpcHealthUnknown() int64 {
	return 0
}

// HealthCheckResponse.ServingStatus SERVING (1).
func grpcHealthServing() int64 {
	return 1
}

// HealthCheckResponse.ServingStatus NOT_SERVING (2).
func grpcHealthNotServing() int64 {
	return 2
}

// HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3).
func grpcHealthServiceUnknown() int64 {
	return 3
}

// Canonical enum name of a ServingStatus code.
func grpcHealthStatusName(status int64) string {
	if (status == 0) {
		return "UNKNOWN"
	} else if (status == 1) {
		return "SERVING"
	} else if (status == 2) {
		return "NOT_SERVING"
	} else if (status == 3) {
		return "SERVICE_UNKNOWN"
	} else {
		return alCat("STATUS_", alStr(status))
	}
}

// Validate RFC 3629 UTF-8 encoding of string s over [i, n), rejecting overlongs and surrogates.
// local
func utf8ValidLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		b0 := alAt(s, i)
		if (b0 <= 127) {
			return utf8ValidLoop(s, alWrap((i + 1)), n)
		} else if ((b0 >= 194) && (b0 <= 223)) {
			return ((alWrap((i + 2)) <= n) &&
				alTruthy(_cu.utf8ContP(alAt(s, alWrap((i + 1))))) &&
				alTruthy(utf8ValidLoop(s, alWrap((i + 2)), n)))
		} else if ((b0 >= 224) && (b0 <= 239)) {
			return ((alWrap((i + 3)) <= n) &&
				alTruthy(func() any {
					b1 := alAt(s, alWrap((i + 1)))
					b2 := alAt(s, alWrap((i + 2)))
					return alAnd(
						_cu.utf8ContP(b2),
						func() any {
							return alAnd(
								func() any {
									if (b0 == 224) {
										return ((b1 >= 160) && (b1 <= 191))
									} else if (b0 == 237) {
										return ((b1 >= 128) && (b1 <= 159))
									} else {
										return _cu.utf8ContP(b1)
									}
								}(),
								func() any {
									return utf8ValidLoop(s, alWrap((i + 3)), n)
								},
							)
						},
					)
				}()))
		} else if ((b0 >= 240) && (b0 <= 244)) {
			return ((alWrap((i + 4)) <= n) &&
				alTruthy(func() any {
					b1 := alAt(s, alWrap((i + 1)))
					b2 := alAt(s, alWrap((i + 2)))
					b3 := alAt(s, alWrap((i + 3)))
					return alAnd(
						_cu.utf8ContP(b2),
						func() any {
							return alAnd(
								_cu.utf8ContP(b3),
								func() any {
									return alAnd(
										func() any {
											if (b0 == 240) {
												return ((b1 >= 144) && (b1 <= 191))
											} else if (b0 == 244) {
												return ((b1 >= 128) && (b1 <= 143))
											} else {
												return _cu.utf8ContP(b1)
											}
										}(),
										func() any {
											return utf8ValidLoop(s, alWrap((i + 4)), n)
										},
									)
								},
							)
						},
					)
				}()))
		} else {
			return nil
		}
	}
}

// Find the LAST occurrence of field number num in fields (proto3 scalar last-wins semantics).
// local
func findLastField(fields []pb.Protofield, num int64, best *pb.Protofield) *pb.Protofield {
	if (fields == nil) {
		return best
	} else {
		f := alHead(fields)
		return findLastField(
			alTail(fields),
			num,
			func() any { if (pb.protofieldNum(f) == num) { return f }; return best }(),
		)
	}
}

// Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8.
// local
func utf8TruncPos(s string, cut int64) int64 {
	if ((cut <= 0) || (!(alTruthy(_cu.utf8ContP(alAt(s, cut)))))) {
		return cut
	} else {
		return utf8TruncPos(s, alWrap((cut - 1)))
	}
}

// Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes.
// local
func safeEchoService(svc string) string {
	if (alLen(svc) <= 128) {
		return svc
	} else {
		return alCat(alSub(svc, 0, utf8TruncPos(svc, 125)), "...")
	}
}

// Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string).
func grpcHealthEncodeReq(service string) string {
	if (alLen(service) == 0) {
		return ""
	} else {
		_ = pb.protoFieldString(1, service)
		if false {
			return w
		}
		if false {
			panic(alCat("grpc-health-encode-req: ", e))
		}
		panic("non-exhaustive")
	}
}

// Decode HealthCheckRequest { string service = 1; } with proto3 last-wins and UTF-8 validation.
func grpcHealthDecodeReq(wire string) Result[string, string] {
	if (alLen(wire) == 0) {
		return ok("")
	} else {
		_ = pb.protoDecodeMessage(wire)
		if false {
			return err(alCat("invalid HealthCheckRequest: ", e))
		}
		if false {
			f := findLastField(fields, 1, nil)
			if (f == nil) {
				return ok("")
			} else {
				_ = pb.protofieldVal(f)
				if false {
					if alTruthy(utf8ValidLoop(s, 0, alLen(s))) {
						return ok(s)
					} else {
						return err("HealthCheckRequest.service is not valid UTF-8")
					}
				}
				return err("HealthCheckRequest.service must be length-delimited string")
			}
		}
		panic("non-exhaustive")
	}
}

// Encode HealthCheckResponse { ServingStatus status = 1; } (proto3 omits default 0 = UNKNOWN).
func grpcHealthEncodeResp(status int64) string {
	if (status == 0) {
		return ""
	} else {
		_ = pb.protoFieldVarint(1, status)
		if false {
			return w
		}
		if false {
			panic(alCat("grpc-health-encode-resp: ", e))
		}
		panic("non-exhaustive")
	}
}

// Decode HealthCheckResponse { ServingStatus status = 1; } with proto3 last-wins semantics.
func grpcHealthDecodeResp(wire string) Result[int64, string] {
	if (alLen(wire) == 0) {
		return ok(0)
	} else {
		_ = pb.protoDecodeMessage(wire)
		if false {
			return err(alCat("invalid HealthCheckResponse: ", e))
		}
		if false {
			f := findLastField(fields, 1, nil)
			if (f == nil) {
				return ok(0)
			} else {
				_ = pb.protofieldVal(f)
				if false {
					return pb.protoU64ToI64(u)
				}
				return err("HealthCheckResponse.status must be varint")
			}
		}
		panic("non-exhaustive")
	}
}

// Monotonic token generator messages for correlating health registry replies.
type HTokReply interface {
	isHTokReply()
}

type HTokVal struct {
	Tok int64
}

func (HTokVal) isHTokReply() {}

type HTokCmd interface {
	isHTokCmd()
}

type HTokNext struct {
	ReplyTo AlPid[HTokReply]
}

func (HTokNext) isHTokCmd() {}

type HTokStop struct{}

func (HTokStop) isHTokCmd() {}

// Replies returned by the health registry actor.
type HealthReply interface {
	isHealthReply()
}

type HealthVal struct {
	Tok int64
	Found bool
	Status int64
}

func (HealthVal) isHealthReply() {}

type HealthAck struct {
	Tok int64
	Ok bool
}

func (HealthAck) isHealthReply() {}

// Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable.
type HealthLookupRes interface {
	isHealthLookupRes()
}

type HealthFound struct {
	Status int64
}

func (HealthFound) isHealthLookupRes() {}

type HealthNotFound struct{}

func (HealthNotFound) isHealthLookupRes() {}

type HealthUnavailable struct{}

func (HealthUnavailable) isHealthLookupRes() {}

// Commands accepted by the health registry actor.
type HealthCmd interface {
	isHealthCmd()
}

type HealthSet struct {
	Tok int64
	Service string
	Status int64
	ReplyTo AlPid[HealthReply]
}

func (HealthSet) isHealthCmd() {}

type HealthDel struct {
	Tok int64
	Service string
	ReplyTo AlPid[HealthReply]
}

func (HealthDel) isHealthCmd() {}

type HealthLookup struct {
	Tok int64
	Service string
	ReplyTo AlPid[HealthReply]
}

func (HealthLookup) isHealthCmd() {}

type HealthStop struct {
	Tok int64
	ReplyTo AlPid[HealthReply]
}

func (HealthStop) isHealthCmd() {}

// Handle to a running concurrency-safe gRPC health registry actor.
type GrpcHealth struct {
	Pid AlPid[HealthCmd]
	TokGen AlPid[HTokCmd]
}

func makeGrpchealth(pid AlPid[HealthCmd], tokGen AlPid[HTokCmd]) GrpcHealth {
	return GrpcHealth{Pid: pid, TokGen: tokGen}
}

// Client result of a grpc.health.v1.Health/Check call.
type GrpcHealthCheckRes struct {
	GrpcStatus int64
	ServingStatus int64
	Message string
}

func makeGrpchealthcheckres(grpcStatus int64, servingStatus int64, message string) GrpcHealthCheckRes {
	return GrpcHealthCheckRes{GrpcStatus: grpcStatus, ServingStatus: servingStatus, Message: message}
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

// Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives.
// local
// !caps: !actors
func htokLoop(seq int64, hp AlPid[HealthCmd]) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(HTokNext); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, HTokVal{Tok: seq})
		return htokLoop(alWrap((seq + 1)), hp)
	}
	if _, ok := __xar_msg.(HTokStop); ok {
		return alSym("stopped")
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, hp) {
			return alSym("stopped")
		}
	}
	panic("non-exhaustive")
}

// Wait up to rem-ms for an HTokVal reply, checking tok-gen liveness on short slices so a stopped registry never stalls.
// local
// !caps: !actors
func awaitHtok(tg AlPid[HTokCmd], slice int64, rem int64) int64 {
	w := func() any { if (rem < slice) { return rem }; return slice }()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return -1
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HTokVal); ok {
				t0 := __xar_v.Tok
				_ = t0
				return t0
			}
			return nil
		}
	}()
	if (got >= 0) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return -1
	} else if alTruthy(__acr_rt_pid_alive(tg)) {
		return awaitHtok(
			tg,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return -1
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HTokVal); ok {
				t0 := __xar_v.Tok
				_ = t0
				return t0
			}
			panic("non-exhaustive")
		}
	}
}

// Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped.
// local
// !caps: !actors
func nextHealthTok(h GrpcHealth) int64 {
	tg := grpchealthTokGen(h)
	if (!alTruthy(__acr_rt_pid_alive(tg))) {
		return -1
	} else {
		var me AlPid[HTokReply] = self()
		send(tg, HTokNext{ReplyTo: me})
		return awaitHtok(tg, 25, 2000)
	}
}

// Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors).
// local
// !caps: !actors
func awaitHealthAck(hp AlPid[HealthCmd], tok int64, slice int64, rem int64) bool {
	w := func() any { if (rem < slice) { return rem }; return slice }()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return alCons(nil, nil)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HealthAck); ok {
				t0 := __xar_v.Tok
				_ = t0
				ok := __xar_v.Ok
				_ = ok
				if (t0 == tok) {
					return alCons(true, ok)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(hp)) {
		return awaitHealthAck(
			hp,
			tok,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HealthAck); ok {
				t0 := __xar_v.Tok
				_ = t0
				ok := __xar_v.Ok
				_ = ok
				if (t0 == tok) {
					return ok
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Wait up to rem-ms for HealthVal(tok), fast-failing if hp dies mid-request (zero leaked monitors).
// local
// !caps: !actors
func awaitHealthVal(hp AlPid[HealthCmd], tok int64, slice int64, rem int64) HealthLookupRes {
	w := func() any { if (rem < slice) { return rem }; return slice }()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return alCons(nil, HealthUnavailable{})
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HealthVal); ok {
				t0 := __xar_v.Tok
				_ = t0
				found := __xar_v.Found
				_ = found
				st := __xar_v.Status
				_ = st
				if (t0 == tok) {
					return alCons(true, func() any { if alTruthy(found) { return HealthFound{Status: st} }; return HealthNotFound{} }())
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return HealthUnavailable{}
	} else if alTruthy(__acr_rt_pid_alive(hp)) {
		return awaitHealthVal(
			hp,
			tok,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return HealthUnavailable{}
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HealthVal); ok {
				t0 := __xar_v.Tok
				_ = t0
				found := __xar_v.Found
				_ = found
				st := __xar_v.Status
				_ = st
				if (t0 == tok) {
					if alTruthy(found) {
						return HealthFound{Status: st}
					} else {
						return HealthNotFound{}
					}
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Registry actor loop owning the service -> ServingStatus map.
// local
// !caps: !actors
func healthActorLoop(tab map[string]int64) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(HealthSet); ok {
		tok := __xar_v.Tok
		_ = tok
		svc := __xar_v.Service
		_ = svc
		st := __xar_v.Status
		_ = st
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, HealthAck{Tok: tok, Ok: true})
		return healthActorLoop(alPut(tab, svc, st))
	}
	if __xar_v, ok := __xar_msg.(HealthDel); ok {
		tok := __xar_v.Tok
		_ = tok
		svc := __xar_v.Service
		_ = svc
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, HealthAck{Tok: tok, Ok: true})
		return healthActorLoop(alDel(tab, svc))
	}
	if __xar_v, ok := __xar_msg.(HealthLookup); ok {
		tok := __xar_v.Tok
		_ = tok
		svc := __xar_v.Service
		_ = svc
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		if alHas(tab, svc) {
			send(replyTo, HealthVal{Tok: tok, Found: true, Status: tab[svc]})
		} else {
			send(replyTo, HealthVal{Tok: tok, Found: nil, Status: 3})
		}
		return healthActorLoop(tab)
	}
	if __xar_v, ok := __xar_msg.(HealthStop); ok {
		tok := __xar_v.Tok
		_ = tok
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, HealthAck{Tok: tok, Ok: true})
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Create a new actor-backed health registry with overall server health ("") set to SERVING.
// !caps: !actors
func grpcHealthNew() GrpcHealth {
	p := spawn(healthActorLoop, []any{alPut(map[any]any{}, "", 1)})
	tg := spawn(
		func() any {
			monitor(p)
			return htokLoop(1, p)
		},
		nil,
	)
	return makeGrpchealth(p, tg)
}

// Set the serving status for service ("" for overall server health); returns t on acknowledgement.
// !caps: !actors
func grpcHealthSet(h GrpcHealth, service string, status int64) bool {
	hp := grpchealthPid(h)
	if (!alTruthy(__acr_rt_pid_alive(hp))) {
		return nil
	} else {
		var me AlPid[HealthReply] = self()
		tok := nextHealthTok(h)
		if (tok < 0) {
			return nil
		} else {
			send(hp, HealthSet{Tok: tok, Service: service, Status: status, ReplyTo: me})
			return awaitHealthAck(hp, tok, 25, 5000)
		}
	}
}

// Remove service from the health registry (subsequent checks report unknown service).
// !caps: !actors
func grpcHealthDel(h GrpcHealth, service string) bool {
	hp := grpchealthPid(h)
	if (!alTruthy(__acr_rt_pid_alive(hp))) {
		return nil
	} else {
		var me AlPid[HealthReply] = self()
		tok := nextHealthTok(h)
		if (tok < 0) {
			return nil
		} else {
			send(hp, HealthDel{Tok: tok, Service: service, ReplyTo: me})
			return awaitHealthAck(hp, tok, 25, 5000)
		}
	}
}

// Look up service status with correlation token, distinguishing absent from timeout/unavailable.
// local
// !caps: !actors
func healthLookup(h GrpcHealth, service string) HealthLookupRes {
	hp := grpchealthPid(h)
	if (!alTruthy(__acr_rt_pid_alive(hp))) {
		return HealthUnavailable{}
	} else {
		var me AlPid[HealthReply] = self()
		tok := nextHealthTok(h)
		if (tok < 0) {
			return HealthUnavailable{}
		} else {
			send(hp, HealthLookup{Tok: tok, Service: service, ReplyTo: me})
			return awaitHealthVal(hp, tok, 25, 5000)
		}
	}
}

// Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable).
// !caps: !actors
func grpcHealthGet(h GrpcHealth, service string) int64 {
	__xar_m := healthLookup(h, service)
	if __xar_v, ok := __xar_m.(HealthFound); ok {
		st := __xar_v.Status
		_ = st
		return st
	}
	if _, ok := __xar_m.(HealthNotFound); ok {
		return 3
	}
	if _, ok := __xar_m.(HealthUnavailable); ok {
		return 0
	}
	panic("non-exhaustive")
}

// Stop the token generator actor synchronously if still alive, consuming its DOWN notice.
// local
// !caps: !actors
func stopHtok(tg AlPid[HTokCmd]) bool {
	if (!alTruthy(__acr_rt_pid_alive(tg))) {
		return true
	} else {
		monitor(tg)
		send(tg, HTokStop{})
		__xar_msg := alRecvTimeout(2000) // recv-match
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
				if alEqual(p, tg) {
					return true
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Stop the health registry actor cleanly and idempotently, consuming all DOWN notices with zero stale mail.
// !caps: !actors
func grpcHealthStop(h GrpcHealth) bool {
	var me AlPid[HealthReply] = self()
	hp := grpchealthPid(h)
	tg := grpchealthTokGen(h)
	if (!alTruthy(__acr_rt_pid_alive(hp))) {
		stopHtok(tg)
		return true
	} else {
		tok0 := nextHealthTok(h)
		tok := func() any { if (tok0 < 0) { return 0 }; return tok0 }()
		monitor(hp)
		send(hp, HealthStop{Tok: tok, ReplyTo: me})
		ok := func() any {
			__xar_msg := alRecvTimeout(5000) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(HealthAck); ok {
					t0 := __xar_v.Tok
					_ = t0
					ok0 := __xar_v.Ok
					_ = ok0
					if (t0 == tok) {
						{
							__xar_msg_2 := alRecvTimeout(5000) // recv-match
							if __xar_msg_2 == nil {
								_ = nil
							} else {
								__xar_m_2 := alAt(__xar_msg_2, 1)
								if ((alIsPair(__xar_m_2) &&
										(alHead(__xar_m_2) == alSym("down")) &&
										(alIsPair(alTail(__xar_m_2)) &&
											(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
									func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, hp) }()) {
									p := alHead(alTail(__xar_m_2))
									_ = p
									_ = true
								}
							}
						}
						return ok0
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, hp) {
						return true
					}
				}
				return nil
			}
		}()
		stopHtok(tg)
		return ok
	}
}

// Mount /grpc.health.v1.Health/Check onto routes backed by health registry h.
// !caps: (!actors !e)
func grpcHealthMount(routes grpc.Grpcroutesof, h GrpcHealth) grpc.Grpcroutesof {
	result_2 := grpc.grpcRouteUnary(
	routes,
	"grpc.health.v1.Health",
	"Check",
	func(req string, _md map[string]string) grpc.Grpcreply {
		__xar_m := grpcHealthDecodeReq(req)
		if false {
			return grpc.grpcError(grpc.grpcInvalidArgument(), e)
		}
		if false {
			__xar_m_2 := healthLookup(h, svc)
			if __xar_v, ok := __xar_m_2.(HealthFound); ok {
				st := __xar_v.Status
				_ = st
				return grpc.grpcOk(grpcHealthEncodeResp(st))
			}
			if _, ok := __xar_m_2.(HealthNotFound); ok {
				return grpc.grpcError(grpc.grpcNotFound(), alCat("unknown service: ", safeEchoService(svc)))
			}
			if _, ok := __xar_m_2.(HealthUnavailable); ok {
				return grpc.grpcError(grpc.grpcUnavailable(), "health registry unavailable")
			}
			panic("non-exhaustive")
		}
		panic("non-exhaustive")
	},
)
	alAssert(alTruthy(Bangactors(Bange)), "ensures")
	return result_2
}

// Call /grpc.health.v1.Health/Check for service on client c with timeout-ms.
// Maps GRPC-NOT-FOUND cleanly to GRPC-HEALTH-SERVICE-UNKNOWN in serving-status.
// !caps: (!io !actors)
func grpcHealthCheck(c grpc.Grpcclient, service string, timeoutMs int64) GrpcHealthCheckRes {
	resp := grpc.grpcCall(
		c,
		"grpc.health.v1.Health",
		"Check",
		grpcHealthEncodeReq(service),
		map[any]any{},
		timeoutMs,
	)
	gst := grpc.grpcresponseStatus(resp)
	gmsg := grpc.grpcresponseMessage(resp)
	if (gst == grpc.grpcNotFound()) {
		return makeGrpchealthcheckres(gst, 3, gmsg)
	} else if (!(gst == 0)) {
		return makeGrpchealthcheckres(gst, 0, gmsg)
	} else {
		_ = grpcHealthDecodeResp(grpc.grpcresponsePayload(resp))
		if false {
			return makeGrpchealthcheckres(0, st, "")
		}
		if false {
			return makeGrpchealthcheckres(grpc.grpcInternal(), 0, e)
		}
		panic("non-exhaustive")
	}
}

