// [Alien pure view (go) | 108 fns, 14 structs | 50 effectful]
// effects: spawn=3
package acr_redis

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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// module acr_redis

// export: resp-max-depth, resp-max-bulk-len, resp-max-elems, resp-max-line-len, resp-max-push-skip, redis-max-timeout-ms, redis-pool-checkout-ms, respval, respsimple, resperror, respint, respbulk, respnull, respbool, respdouble, respbignum, respbloberror, respverbatim, resparray, respmap, respset, resppush, redisconn, make-redisconn, redisconn-p, redisconn-actor, redisconn-timeout-ms, redisconnmsg, rconncmd, rconnpipeline, rconnclose, rconnshutdown, redisconnreply, rconnvalreply, rconnpipereply, rconnclosereply, redispool, make-redispool, redispool-p, redispool-actor, redispoolmsg, rpoolcheckout, rpoolcheckin, rpooldrop, rpoolcancel, rpoolconnected, rpoolstats, rpoolstop, redispoolreply, rpoolconnreply, rpoolcancelack, rpoolstatsreply, rpoolstopreply, redispoolstats, make-redispoolstats, redispoolstats-p, redispoolstats-idle, redispoolstats-leased, redispoolstats-open, redispoolstats-waiters, redispoolstats-pending, redispoolstats-stopping, resp-encode, resp-encode-cmd, resp-decode-at, resp-decode, redis-connect, redis-cmd, redis-get, redis-set, redis-del, redis-incr, redis-pipeline, redis-close, redis-pool-start, redis-pool-checkout, redis-pool-checkin, redis-pool-drop, redis-pool-cmd, redis-pool-cmd-opts, redis-pool-stats, redis-pool-stop

// import acr_net as net

// import acr_ref as ref

// import result

// Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding.
func respMaxDepth() int64 {
	return 64
}

// Maximum bulk string, blob error, or verbatim string payload length (16 MiB).
func respMaxBulkLen() int64 {
	return 16777216
}

// Maximum element count allowed in a single RESP3 array, map, set, or push.
func respMaxElems() int64 {
	return 65536
}

// Maximum single RESP header/simple line length before CRLF (64 KiB).
func respMaxLineLen() int64 {
	return 65536
}

// Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply.
func respMaxPushSkip() int64 {
	return 4096
}

// Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1.
func redisMaxTimeoutMs() int64 {
	return 3600000
}

// Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request.
func redisPoolCheckoutMs() int64 {
	return 30000
}

// Unified RESP3 and RESP2 value AST supporting all wire types.
type RespVal interface {
	isRespVal()
}

type RespSimple struct {
	Val string
}

func (RespSimple) isRespVal() {}

type RespError struct {
	Val string
}

func (RespError) isRespVal() {}

type RespInt struct {
	Val int64
}

func (RespInt) isRespVal() {}

type RespBulk struct {
	Val string
}

func (RespBulk) isRespVal() {}

type RespNull struct{}

func (RespNull) isRespVal() {}

type RespBool struct {
	Val bool
}

func (RespBool) isRespVal() {}

type RespDouble struct {
	Val float64
}

func (RespDouble) isRespVal() {}

type RespBigNum struct {
	Val string
}

func (RespBigNum) isRespVal() {}

type RespBlobError struct {
	Val string
}

func (RespBlobError) isRespVal() {}

type RespVerbatim struct {
	Enc string
	Val string
}

func (RespVerbatim) isRespVal() {}

type RespArray struct {
	Items []RespVal
}

func (RespArray) isRespVal() {}

type RespMap struct {
	Entries []struct{ Head RespVal; Tail RespVal }
}

func (RespMap) isRespVal() {}

type RespSet struct {
	Items []RespVal
}

func (RespSet) isRespVal() {}

type RespPush struct {
	Items []RespVal
}

func (RespPush) isRespVal() {}

// Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply).
type RedisConnMsg interface {
	isRedisConnMsg()
}

type RConnCmd struct {
	Reply AlPid[RedisConnReply]
	Ref int64
	Args []string
}

func (RConnCmd) isRedisConnMsg() {}

type RConnPipeline struct {
	Reply AlPid[RedisConnReply]
	Ref int64
	Cmds [][]string
}

func (RConnPipeline) isRedisConnMsg() {}

type RConnClose struct {
	Reply AlPid[RedisConnReply]
	Ref int64
}

func (RConnClose) isRedisConnMsg() {}

type RConnShutdown struct{}

func (RConnShutdown) isRedisConnMsg() {}

// Typed response protocol returned by a Redis connection actor.
type RedisConnReply interface {
	isRedisConnReply()
}

type RConnValReply struct {
	Ref int64
	Res Result[RespVal, string]
}

func (RConnValReply) isRedisConnReply() {}

type RConnPipeReply struct {
	Ref int64
	Res Result[[]RespVal, string]
}

func (RConnPipeReply) isRedisConnReply() {}

type RConnCloseReply struct {
	Ref int64
	Ok bool
}

func (RConnCloseReply) isRedisConnReply() {}

// Handle wrapping a live Redis TCP connection actor and its per-request timeout.
type RedisConn struct {
	Actor AlPid[RedisConnMsg]
	TimeoutMs int64
}

func makeRedisconn(actor AlPid[RedisConnMsg], timeoutMs int64) RedisConn {
	return RedisConn{Actor: actor, TimeoutMs: timeoutMs}
}

// Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
// connects), queued waiters, in-flight background connects, and whether the pool is stopping.
type RedisPoolStats struct {
	Idle int64
	Leased int64
	Open int64
	Waiters int64
	Pending int64
	Stopping bool
}

func makeRedispoolstats(idle int64, leased int64, open int64, waiters int64, pending int64, stopping bool) RedisPoolStats {
	return RedisPoolStats{Idle: idle, Leased: leased, Open: open, Waiters: waiters, Pending: pending, Stopping: stopping}
}

// Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
// only by the pool's own background connector actors.
type RedisPoolMsg interface {
	isRedisPoolMsg()
}

type RPoolCheckout struct {
	Reply AlPid[RedisPoolReply]
	Ref int64
}

func (RPoolCheckout) isRedisPoolMsg() {}

type RPoolCheckin struct {
	Conn RedisConn
}

func (RPoolCheckin) isRedisPoolMsg() {}

type RPoolDrop struct {
	Conn RedisConn
}

func (RPoolDrop) isRedisPoolMsg() {}

type RPoolCancel struct {
	Reply AlPid[RedisPoolReply]
	Ref int64
}

func (RPoolCancel) isRedisPoolMsg() {}

type RPoolConnected struct {
	Res Result[RedisConn, string]
}

func (RPoolConnected) isRedisPoolMsg() {}

type RPoolStats struct {
	Reply AlPid[RedisPoolReply]
	Ref int64
}

func (RPoolStats) isRedisPoolMsg() {}

type RPoolStop struct {
	Reply AlPid[RedisPoolReply]
	Ref int64
}

func (RPoolStop) isRedisPoolMsg() {}

// Typed response protocol returned by a Redis connection pool manager actor.
type RedisPoolReply interface {
	isRedisPoolReply()
}

type RPoolConnReply struct {
	Ref int64
	Res Result[RedisConn, string]
}

func (RPoolConnReply) isRedisPoolReply() {}

type RPoolCancelAck struct {
	Ref int64
}

func (RPoolCancelAck) isRedisPoolReply() {}

type RPoolStatsReply struct {
	Ref int64
	Stats RedisPoolStats
}

func (RPoolStatsReply) isRedisPoolReply() {}

type RPoolStopReply struct {
	Ref int64
	Ok bool
}

func (RPoolStopReply) isRedisPoolReply() {}

// Handle wrapping a running Redis connection pool manager actor.
type RedisPool struct {
	Actor AlPid[RedisPoolMsg]
}

func makeRedispool(actor AlPid[RedisPoolMsg]) RedisPool {
	return RedisPool{Actor: actor}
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

// Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
// local
// !caps: (!io !actors)
func freshRef() int64 {
	r := ref.acrMakeRef()
	if (r == nil) {
		return sysTimeNs()
	} else {
		return r
	}
}

// Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations.
// local
func smallIntTable() []string {
	return []any{
		"0",
		"1",
		"2",
		"3",
		"4",
		"5",
		"6",
		"7",
		"8",
		"9",
		"10",
		"11",
		"12",
		"13",
		"14",
		"15",
		"16",
		"17",
		"18",
		"19",
		"20",
		"21",
		"22",
		"23",
		"24",
		"25",
		"26",
		"27",
		"28",
		"29",
		"30",
		"31",
		"32",
		"33",
		"34",
		"35",
		"36",
		"37",
		"38",
		"39",
		"40",
		"41",
		"42",
		"43",
		"44",
		"45",
		"46",
		"47",
		"48",
		"49",
		"50",
		"51",
		"52",
		"53",
		"54",
		"55",
		"56",
		"57",
		"58",
		"59",
		"60",
		"61",
		"62",
		"63",
	}
}

// Format integer n as decimal string, using the zero-alloc constant table for 0..63.
// local
func intStr(n int64) string {
	if ((n >= 0) && (n < 64)) {
		return alVecRef(smallIntTable(), n)
	} else {
		return alStr(n)
	}
}

// Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes.
// local
func lineSafeP(s string) bool {
	return ((alLen(s) <= 65536) && (bytesFindByte(s, 0, 13) < 0) && (bytesFindByte(s, 0, 10) < 0))
}

// Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc.
// local
func pushBlob(prefix string, s string, acc []string) Result[[]string, string] {
	n := alLen(s)
	if (n > 16777216) {
		return err("limit: RESP bulk payload exceeds 16 MiB")
	} else {
		return ok(alCons("\r\n", alCons(s, alCons("\r\n", alCons(intStr(n), alCons(prefix, acc))))))
	}
}

// Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack).
// local
func pushEncItemsRev(rxs []RespVal, depth int64, rest []struct{ Head RespVal; Tail int64 }) []struct{ Head RespVal; Tail int64 } {
	if (rxs == nil) {
		return rest
	} else {
		return pushEncItemsRev(alTail(rxs), depth, alCons(alCons(alHead(rxs), depth), rest))
	}
}

// Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack).
// local
func pushEncPairsRev(rxs []struct{ Head RespVal; Tail RespVal }, depth int64, rest []struct{ Head RespVal; Tail int64 }) []struct{ Head RespVal; Tail int64 } {
	if (rxs == nil) {
		return rest
	} else {
		kv := alHead(rxs)
		return pushEncPairsRev(
			alTail(rxs),
			depth,
			alCons(alCons(alHead(kv), depth), alCons(alCons(alTail(kv), depth), rest)),
		)
	}
}

// Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call).
// local
func encodeStackLoop(work []struct{ Head RespVal; Tail int64 }, acc []string) Result[[]string, string] {
	if (work == nil) {
		return ok(acc)
	} else {
		item := alHead(work)
		v := alHead(item)
		depth := alTail(item)
		tail := alTail(work)
		if (depth > 64) {
			return err("limit: RESP nesting depth exceeds 64")
		} else {
			__xar_m := v
			if __xar_v, ok := __xar_m.(RespSimple); ok {
				s := __xar_v.Val
				_ = s
				if alTruthy(lineSafeP(s)) {
					return encodeStackLoop(tail, alCons("\r\n", alCons(s, alCons("+", acc))))
				} else {
					return err("protocol: CR/LF in RESP simple string")
				}
			}
			if __xar_v, ok := __xar_m.(RespError); ok {
				s := __xar_v.Val
				_ = s
				if alTruthy(lineSafeP(s)) {
					return encodeStackLoop(tail, alCons("\r\n", alCons(s, alCons("-", acc))))
				} else {
					return err("protocol: CR/LF in RESP simple error")
				}
			}
			if __xar_v, ok := __xar_m.(RespInt); ok {
				n := __xar_v.Val
				_ = n
				return encodeStackLoop(tail, alCons("\r\n", alCons(intStr(n), alCons(":", acc))))
			}
			if __xar_v, ok := __xar_m.(RespBulk); ok {
				s := __xar_v.Val
				_ = s
				_ = pushBlob("$", s, acc)
				if false {
					return err(e)
				}
				if false {
					return encodeStackLoop(tail, acc1)
				}
				panic("non-exhaustive")
			}
			if _, ok := __xar_m.(RespNull); ok {
				return encodeStackLoop(tail, alCons("_\r\n", acc))
			}
			if __xar_v, ok := __xar_m.(RespBool); ok {
				b := __xar_v.Val
				_ = b
				return encodeStackLoop(
					tail,
					alCons(func() any { if alTruthy(b) { return "#t\r\n" }; return "#f\r\n" }(), acc),
				)
			}
			if __xar_v, ok := __xar_m.(RespDouble); ok {
				d := __xar_v.Val
				_ = d
				s := alStr(d)
				_ = parseRespDouble(s)
				if false {
					return err("protocol: RESP3 double has no valid wire form")
				}
				if false {
					return encodeStackLoop(tail, alCons("\r\n", alCons(s, alCons(",", acc))))
				}
				panic("non-exhaustive")
			}
			if __xar_v, ok := __xar_m.(RespBigNum); ok {
				s := __xar_v.Val
				_ = s
				if (alTruthy(lineSafeP(s)) && alTruthy(validBignumP(s))) {
					return encodeStackLoop(tail, alCons("\r\n", alCons(s, alCons("(", acc))))
				} else {
					return err("protocol: invalid RESP3 bignum")
				}
			}
			if __xar_v, ok := __xar_m.(RespBlobError); ok {
				s := __xar_v.Val
				_ = s
				_ = pushBlob("!", s, acc)
				if false {
					return err(e)
				}
				if false {
					return encodeStackLoop(tail, acc1)
				}
				panic("non-exhaustive")
			}
			if __xar_v, ok := __xar_m.(RespVerbatim); ok {
				enc := __xar_v.Enc
				_ = enc
				s := __xar_v.Val
				_ = s
				if (!(alLen(enc) == 3)) {
					return err("protocol: RESP3 verbatim encoding must be 3 bytes")
				} else {
					n := alWrap((4 + alLen(s)))
					if (n > 16777216) {
						return err("limit: RESP bulk payload exceeds 16 MiB")
					} else {
						return encodeStackLoop(
							tail,
							alCons("\r\n", alCons(s, alCons(":", alCons(enc, alCons("\r\n", alCons(intStr(n), alCons("=", acc))))))),
						)
					}
				}
			}
			if __xar_v, ok := __xar_m.(RespArray); ok {
				items := __xar_v.Items
				_ = items
				cnt := alLen(items)
				if (cnt > 65536) {
					return err("limit: RESP aggregate exceeds 65536 elements")
				} else {
					return encodeStackLoop(
						pushEncItemsRev(reverse(items), alWrap((depth + 1)), tail),
						alCons("\r\n", alCons(intStr(cnt), alCons("*", acc))),
					)
				}
			}
			if __xar_v, ok := __xar_m.(RespMap); ok {
				entries := __xar_v.Entries
				_ = entries
				cnt := alLen(entries)
				if (cnt > 65536) {
					return err("limit: RESP aggregate exceeds 65536 elements")
				} else {
					return encodeStackLoop(
						pushEncPairsRev(reverse(entries), alWrap((depth + 1)), tail),
						alCons("\r\n", alCons(intStr(cnt), alCons("%", acc))),
					)
				}
			}
			if __xar_v, ok := __xar_m.(RespSet); ok {
				items := __xar_v.Items
				_ = items
				cnt := alLen(items)
				if (cnt > 65536) {
					return err("limit: RESP aggregate exceeds 65536 elements")
				} else {
					return encodeStackLoop(
						pushEncItemsRev(reverse(items), alWrap((depth + 1)), tail),
						alCons("\r\n", alCons(intStr(cnt), alCons("~", acc))),
					)
				}
			}
			if __xar_v, ok := __xar_m.(RespPush); ok {
				items := __xar_v.Items
				_ = items
				cnt := alLen(items)
				if (cnt > 65536) {
					return err("limit: RESP aggregate exceeds 65536 elements")
				} else {
					return encodeStackLoop(
						pushEncItemsRev(reverse(items), alWrap((depth + 1)), tail),
						alCons("\r\n", alCons(intStr(cnt), alCons(">", acc))),
					)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack.
// local
func encodeDepthAcc(v RespVal, depth int64, acc []string) Result[[]string, string] {
	return encodeStackLoop([]any{alCons(v, depth)}, acc)
}

// Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error.
func respEncode(v RespVal) Result[string, string] {
	__xar_m := v
	if __xar_v, ok := __xar_m.(RespSimple); ok {
		s := __xar_v.Val
		_ = s
		if alTruthy(lineSafeP(s)) {
			return ok(alCat("+", s, "\r\n"))
		} else {
			return err("protocol: CR/LF in RESP simple string")
		}
	}
	if __xar_v, ok := __xar_m.(RespError); ok {
		s := __xar_v.Val
		_ = s
		if alTruthy(lineSafeP(s)) {
			return ok(alCat("-", s, "\r\n"))
		} else {
			return err("protocol: CR/LF in RESP simple error")
		}
	}
	if __xar_v, ok := __xar_m.(RespInt); ok {
		n := __xar_v.Val
		_ = n
		return ok(alCat(":", intStr(n), "\r\n"))
	}
	if __xar_v, ok := __xar_m.(RespBulk); ok {
		s := __xar_v.Val
		_ = s
		n := alLen(s)
		if (n > 16777216) {
			return err("limit: RESP bulk payload exceeds 16 MiB")
		} else {
			return ok(alCat("$", intStr(n), "\r\n", s, "\r\n"))
		}
	}
	if _, ok := __xar_m.(RespNull); ok {
		return ok("_\r\n")
	}
	if __xar_v, ok := __xar_m.(RespBool); ok {
		b := __xar_v.Val
		_ = b
		return ok(func() any { if alTruthy(b) { return "#t\r\n" }; return "#f\r\n" }())
	}
	_ = encodeDepthAcc(v, 0, nil)
	if false {
		return err(e)
	}
	if false {
		return ok(bytesConcat(reverse(chunks)))
	}
	panic("non-exhaustive")
}

// Push bulk string argument tokens onto reversed chunk list acc.
// local
func pushCmdArgs(args []string, acc []string) []string {
	if (args == nil) {
		return acc
	} else {
		a := alHead(args)
		return pushCmdArgs(
			alTail(args),
			alCons("\r\n", alCons(a, alCons("\r\n", alCons(intStr(alLen(a)), alCons("$", acc))))),
		)
	}
}

// Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
// which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
func respEncodeCmd(args []string) string {
	if (args == nil) {
		return "*0\r\n"
	} else {
		a0 := alHead(args)
		r1 := alTail(args)
		if (r1 == nil) {
			return alCat("*1\r\n$", intStr(alLen(a0)), "\r\n", a0, "\r\n")
		} else {
			a1 := alHead(r1)
			r2 := alTail(r1)
			if (r2 == nil) {
				return alCat("*2\r\n$", intStr(alLen(a0)), "\r\n", a0, "\r\n$", intStr(alLen(a1)), "\r\n", a1, "\r\n")
			} else {
				a2 := alHead(r2)
				r3 := alTail(r2)
				if (r3 == nil) {
					return alCat("*3\r\n$", intStr(alLen(a0)), "\r\n", a0, "\r\n$", intStr(alLen(a1)), "\r\n", a1, "\r\n$", intStr(alLen(a2)), "\r\n", a2, "\r\n")
				} else {
					a3 := alHead(r3)
					r4 := alTail(r3)
					if (r4 == nil) {
						return alCat("*4\r\n$", intStr(alLen(a0)), "\r\n", a0, "\r\n$", intStr(alLen(a1)), "\r\n", a1, "\r\n$", intStr(alLen(a2)), "\r\n", a2, "\r\n$", intStr(alLen(a3)), "\r\n", a3, "\r\n")
					} else {
						return bytesConcat(reverse(pushCmdArgs(args, alCons("\r\n", alCons(intStr(alLen(args)), []any{"*"})))))
					}
				}
			}
		}
	}
}

// Find the next CRLF starting at pos within limit bytes, rejecting bare CR or LF inside the line.
// Returns >= 0 on found, -1 if incomplete, -2 if line exceeds limit, -3 on bare CR or LF.
// local
func findCrlf(buf string, n int64, pos int64, limit int64) int64 {
	cr := bytesFindByte(buf, pos, 13)
	lf := bytesFindByte(buf, pos, 10)
	if ((lf >= 0) && ((cr < 0) || (lf < cr))) {
		if (alWrap((lf - pos)) > limit) {
			return -2
		} else {
			return -3
		}
	} else if (cr < 0) {
		if (alWrap((n - pos)) > limit) {
			return -2
		} else {
			return -1
		}
	} else if (alWrap((cr - pos)) > limit) {
		return -2
	} else if (alWrap((cr + 1)) >= n) {
		return -1
	} else if (alAt(buf, alWrap((cr + 1))) == 10) {
		return cr
	} else {
		return -3
	}
}

// Strictly parse decimal digits in s[pos..end) by accumulating negative values so -2^60 fits exactly.
// local
func parseStrictIntLoop(s string, pos int64, end int64, neg bool, acc int64) Result[int64, string] {
	if (pos == end) {
		return ok(func() any { if alTruthy(neg) { return acc }; return alWrap((0 - acc)) }())
	} else {
		c := alAt(s, pos)
		if ((c < 48) || (c > 57)) {
			return err("protocol: invalid integer digit in RESP frame")
		} else {
			d := alWrap((c - 48))
			maxLast := func() any { if alTruthy(neg) { return 6 }; return 5 }()
			if ((acc < -115292150460684697) || ((acc == -115292150460684697) && (d > maxLast))) {
				return err("limit: RESP integer overflows 61-bit i64")
			} else {
				return parseStrictIntLoop(s, alWrap((pos + 1)), end, neg, alWrap((alWrap((acc * 10)) - d)))
			}
		}
	}
}

// Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
// (non-empty, optional leading '-' or '+').
// local
func parseStrictIntRange(s string, start int64, end int64) Result[int64, string] {
	if (start >= end) {
		return err("protocol: empty integer in RESP frame")
	} else if (alAt(s, start) == 45) {
		if (alWrap((start + 1)) == end) {
			return err("protocol: lone minus sign in RESP integer")
		} else {
			return parseStrictIntLoop(s, alWrap((start + 1)), end, true, 0)
		}
	} else if (alAt(s, start) == 43) {
		if (alWrap((start + 1)) == end) {
			return err("protocol: lone plus sign in RESP integer")
		} else {
			return parseStrictIntLoop(s, alWrap((start + 1)), end, nil, 0)
		}
	} else {
		return parseStrictIntLoop(s, start, end, nil, 0)
	}
}

// Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
// signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
// local
func parseRespLenRange(s string, start int64, end int64, allowNeg1 bool) Result[int64, string] {
	if (start >= end) {
		return err("protocol: empty length in RESP frame")
	} else if (alTruthy(allowNeg1) &&
		(alWrap((end - start)) == 2) &&
		(alAt(s, start) == 45) &&
		(alAt(s, alWrap((start + 1))) == 49)) {
		return ok(-1)
	} else if (alAt(s, start) == 45) {
		return err("protocol: invalid negative RESP length")
	} else if (alAt(s, start) == 43) {
		return err("protocol: invalid signed RESP length")
	} else {
		return parseStrictIntLoop(s, start, end, nil, 0)
	}
}

// Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits).
// local
func validBignumLoop(s string, pos int64, n int64) bool {
	if (pos == n) {
		return true
	} else {
		c := alAt(s, pos)
		if ((c >= 48) && (c <= 57)) {
			return validBignumLoop(s, alWrap((pos + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Validate a RESP3 BigNumber payload string.
// local
func validBignumP(s string) bool {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if ((alAt(s, 0) == 45) || (alAt(s, 0) == 43)) {
		return ((n > 1) && alTruthy(validBignumLoop(s, 1, n)))
	} else {
		return validBignumLoop(s, 0, n)
	}
}

// Return the index of the first non-digit byte in s at or after pos (n when all digits).
// local
func skipDigits(s string, pos int64, n int64) int64 {
	if ((pos < n) && (alAt(s, pos) >= 48) && (alAt(s, pos) <= 57)) {
		return skipDigits(s, alWrap((pos + 1)), n)
	} else {
		return pos
	}
}

// Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos.
// local
func validDoubleExp(s string, pos int64, n int64) bool {
	if (pos == n) {
		return true
	} else if (!((alAt(s, pos) == 101) || (alAt(s, pos) == 69))) {
		return nil
	} else {
		p1 := alWrap((pos + 1))
		p2 := func() any { if ((p1 < n) && ((alAt(s, p1) == 43) || (alAt(s, p1) == 45))) { return alWrap((p1 + 1)) }; return p1 }()
		p3 := skipDigits(s, p2, n)
		return ((p3 > p2) && (p3 == n))
	}
}

// Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64.
// local
func validDoubleP(s string) bool {
	n := alLen(s)
	p0 := func() any { if ((n > 0) && ((alAt(s, 0) == 45) || (alAt(s, 0) == 43))) { return 1 }; return 0 }()
	p1 := skipDigits(s, p0, n)
	if (p1 == p0) {
		return nil
	} else if ((p1 < n) && (alAt(s, p1) == 46)) {
		p2 := skipDigits(s, alWrap((p1 + 1)), n)
		return ((p2 > alWrap((p1 + 1))) && alTruthy(validDoubleExp(s, p2, n)))
	} else {
		return validDoubleExp(s, p1, n)
	}
}

// Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms).
// local
func parseRespDouble(s string) Result[float64, string] {
	if (alEqual(s, "inf") || alEqual(s, "+inf")) {
		return ok(f64("inf"))
	} else if alEqual(s, "-inf") {
		return ok(f64("-inf"))
	} else if alEqual(s, "nan") {
		return ok(f64("nan"))
	} else if alTruthy(validDoubleP(s)) {
		return ok(f64(s))
	} else {
		return err("protocol: invalid RESP3 double literal")
	}
}

// Decode a length-prefixed bulk payload starting after the header CRLF.
// local
func decodeBulkPayload(buf string, n int64, bodyStart int64, blen int64) Result[struct{ Head string; Tail int64 }, string] {
	if (blen > 16777216) {
		return err("limit: RESP bulk length exceeds 16 MiB")
	} else if (blen < 0) {
		return err("protocol: invalid negative RESP bulk length")
	} else if (alWrap((alWrap((bodyStart + blen)) + 2)) > n) {
		return err("incomplete: bulk payload truncated")
	} else {
		end := alWrap((bodyStart + blen))
		if ((alAt(buf, end) == 13) && (alAt(buf, alWrap((end + 1))) == 10)) {
			return ok(alCons(alSub(buf, bodyStart, end), alWrap((end + 2))))
		} else {
			return err("protocol: missing CRLF after RESP bulk payload")
		}
	}
}

// Unwrap Result bindings sequentially, short-circuiting immediately on Err.
// macro
func letOk(bnds any, body ...any) any {
	go_ := func(self any, bs any) any {
		if (bs == nil) {
			if (alTail(body) == nil) {
				return alHead(body)
			} else {
				return alCons(alSym("progn"), body)
			}
		} else {
			v := alHead(alHead(bs))
			expr := alHead(alTail(alHead(bs)))
			return []any{
				alSym("match"),
				expr,
				[]any{[]any{alSym("err"), alSym("__e")}, []any{alSym("err"), alSym("__e")}},
				[]any{[]any{alSym("ok"), v}, self(self, alTail(bs))},
			}
		}
	}
	return go_(go_, bnds)
}

// Find the header CRLF at lstart, binding cr-var on success or returning the standard RESP header Err.
// macro
func withCrlf(crVar any, buf any, n any, lstart any, body any) any {
	return []any{
		alSym("let"),
		[]any{[]any{crVar, []any{alSym("find-crlf"), buf, n, lstart, 65536}}},
		[]any{
			alSym("cond"),
			[]any{
				[]any{alSym("fx="), crVar, -1},
				[]any{alSym("err"), "incomplete: header line awaiting CRLF"},
			},
			[]any{
				[]any{alSym("fx="), crVar, -2},
				[]any{alSym("err"), "limit: RESP header line exceeds 64 KiB"},
			},
			[]any{
				[]any{alSym("fx="), crVar, -3},
				[]any{alSym("err"), "protocol: bare CR or LF in RESP header line"},
			},
			[]any{true, body},
		},
	}
}

// Emit an inline bounds + CRLF check for a fast-path RESP bulk string slice.
// macro
func decodeBulkSlice(buf any, n any, bstart any, blen any) any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("__bl"), blen},
			[]any{alSym("__bs"), bstart},
			[]any{alSym("__end"), []any{alSym("fx+"), alSym("__bs"), alSym("__bl")}},
		},
		[]any{
			alSym("cond"),
			[]any{
				[]any{alSym("fx>"), []any{alSym("fx+"), alSym("__end"), 2}, n},
				[]any{alSym("err"), "incomplete: bulk payload truncated"},
			},
			[]any{
				[]any{
					alSym("and"),
					[]any{alSym("fx="), []any{alSym("byte"), buf, alSym("__end")}, 13},
					[]any{alSym("fx="), []any{alSym("byte"), buf, []any{alSym("fx+"), alSym("__end"), 1}}, 10},
				},
				[]any{
					alSym("ok"),
					[]any{
						alSym("cons"),
						[]any{alSym("respbulk"), []any{alSym("sub"), buf, alSym("__bs"), alSym("__end")}},
						[]any{alSym("fx+"), alSym("__end"), 2},
					},
				},
			},
			[]any{true, []any{alSym("err"), "protocol: missing CRLF after RESP bulk payload"}},
		},
	}
}

// Explicit continuation frame for O(1)-stack RESP3 aggregate decoding under Wasm32 --wasm-no-tail-call.
// DecSeq kind: 0 = RespArray, 1 = RespSet, 2 = RespPush.
type RespDecFrame interface {
	isRespDecFrame()
}

type DecSeq struct {
	Kind int64
	Rem int64
	Items []RespVal
}

func (DecSeq) isRespDecFrame() {}

type DecMap struct {
	Rem int64
	Key *RespVal
	Entries []struct{ Head RespVal; Tail RespVal }
}

func (DecMap) isRespDecFrame() {}

type DecAttr struct {
	RemVals int64
}

func (DecAttr) isRespDecFrame() {}

// Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push).
// local
func wrapSeqVal(kind int64, items []RespVal) RespVal {
	if (kind == 0) {
		return RespArray{Items: items}
	} else if (kind == 1) {
		return RespSet{Items: items}
	} else {
		return RespPush{Items: items}
	}
}

// Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth).
// local
func deliverRespFrames(val RespVal, frames []RespDecFrame, depth int64) (bool, RespVal, []RespDecFrame, int64) {
	if (frames == nil) {
		return true, val, nil, depth
	} else {
		top := alHead(frames)
		rest := alTail(frames)
		__xar_m := top
		if __xar_v, ok := __xar_m.(DecSeq); ok {
			kind := __xar_v.Kind
			_ = kind
			rem := __xar_v.Rem
			_ = rem
			items := __xar_v.Items
			_ = items
			items1 := alCons(val, items)
			rem1 := alWrap((rem - 1))
			if (rem1 == 0) {
				return deliverRespFrames(wrapSeqVal(kind, reverse(items1)), rest, alWrap((depth - 1)))
			} else {
				return nil, val, alCons(DecSeq{Kind: kind, Rem: rem1, Items: items1}, rest), depth
			}
		}
		if __xar_v, ok := __xar_m.(DecMap); ok {
			rem := __xar_v.Rem
			_ = rem
			key := __xar_v.Key
			_ = key
			entries := __xar_v.Entries
			_ = entries
			if (key == nil) {
				return nil, val, alCons(DecMap{Rem: rem, Key: val, Entries: entries}, rest), depth
			} else {
				entries1 := alCons(alCons(key, val), entries)
				rem1 := alWrap((rem - 1))
				if (rem1 == 0) {
					return deliverRespFrames(RespMap{Entries: reverse(entries1)}, rest, alWrap((depth - 1)))
				} else {
					return nil, val, alCons(DecMap{Rem: rem1, Key: nil, Entries: entries1}, rest), depth
				}
			}
		}
		if __xar_v, ok := __xar_m.(DecAttr); ok {
			remVals := __xar_v.RemVals
			_ = remVals
			if (remVals == 0) {
				return deliverRespFrames(val, rest, alWrap((depth - 1)))
			} else {
				return nil, val, alCons(DecAttr{RemVals: alWrap((remVals - 1))}, rest), depth
			}
		}
		panic("non-exhaustive")
	}
}

// General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits.
// local
func decodeBulkSlow(buf string, n int64, lstart int64) Result[struct{ Head RespVal; Tail int64 }, string] {
	return withCrlf(
		cr,
		buf,
		n,
		lstart,
		letOk(
			(blen(parseRespLenRange(buf, lstart, cr, true)))(),
			func() any {
				if (blen == -1) {
					return ok(alCons(RespNull{}, alWrap((cr + 2))))
				} else {
					return letOk(
						(p(decodeBulkPayload(buf, n, alWrap((cr + 2)), blen)))(),
						ok(alCons(RespBulk{Val: alHead(p)}, alTail(p))),
					)
				}
			}(),
		),
	)
}

// Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
// calling find-crlf or allocating intermediate Result/pair wrappers.
// local
func decodeBulkFast(buf string, n int64, lstart int64) Result[struct{ Head RespVal; Tail int64 }, string] {
	b0 := func() any { if (lstart < n) { return alAt(buf, lstart) }; return -1 }()
	if ((b0 >= 48) && (b0 <= 57) && (alWrap((lstart + 2)) < n)) {
		b1 := alAt(buf, alWrap((lstart + 1)))
		if ((b1 == 13) && (alAt(buf, alWrap((lstart + 2))) == 10)) {
			return decodeBulkSlice(buf, n, alWrap((lstart + 3)), alWrap((b0 - 48)))
		} else if ((b1 >= 48) &&
			(b1 <= 57) &&
			(alWrap((lstart + 3)) < n) &&
			(alAt(buf, alWrap((lstart + 2))) == 13) &&
			(alAt(buf, alWrap((lstart + 3))) == 10)) {
			return decodeBulkSlice(
				buf,
				n,
				alWrap((lstart + 4)),
				alWrap((alWrap((alWrap((b0 - 48)) * 10)) + alWrap((b1 - 48)))),
			)
		} else {
			return decodeBulkSlow(buf, n, lstart)
		}
	} else {
		return decodeBulkSlow(buf, n, lstart)
	}
}

// Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr).
// local
func decodeLeafFrame(prefix int64, buf string, n int64, lstart int64, cr int64, next int64) Result[struct{ Head RespVal; Tail int64 }, string] {
	if (prefix == 43) {
		return ok(alCons(RespSimple{Val: alSub(buf, lstart, cr)}, next))
	} else if (prefix == 58) {
		return letOk((v(parseStrictIntRange(buf, lstart, cr)))(), ok(alCons(RespInt{Val: v}, next)))
	} else if (prefix == 45) {
		return ok(alCons(RespError{Val: alSub(buf, lstart, cr)}, next))
	} else if (prefix == 95) {
		if (cr == lstart) {
			return ok(alCons(RespNull{}, next))
		} else {
			return err("protocol: non-empty RESP3 null frame")
		}
	} else if (prefix == 35) {
		if (alWrap((cr - lstart)) == 1) {
			bc := alAt(buf, lstart)
			if (bc == 116) {
				return ok(alCons(RespBool{Val: true}, next))
			} else if (bc == 102) {
				return ok(alCons(RespBool{Val: nil}, next))
			} else {
				return err("protocol: invalid RESP3 boolean (expected t or f)")
			}
		} else {
			return err("protocol: invalid RESP3 boolean (expected t or f)")
		}
	} else if (prefix == 44) {
		return letOk((d(parseRespDouble(alSub(buf, lstart, cr))))(), ok(alCons(RespDouble{Val: d}, next)))
	} else if (prefix == 40) {
		line := alSub(buf, lstart, cr)
		if alTruthy(validBignumP(line)) {
			return ok(alCons(RespBigNum{Val: line}, next))
		} else {
			return err("protocol: invalid RESP3 bignum")
		}
	} else if (prefix == 33) {
		return letOk(
			(blen(parseRespLenRange(buf, lstart, cr, nil)))(p(decodeBulkPayload(buf, n, next, blen))),
			ok(alCons(RespBlobError{Val: alHead(p)}, alTail(p))),
		)
	} else if (prefix == 61) {
		return letOk(
			(blen(parseRespLenRange(buf, lstart, cr, nil)))(),
			func() any {
				if (blen < 4) {
					return err("protocol: RESP3 verbatim length < 4")
				} else {
					return letOk(
						(p(decodeBulkPayload(buf, n, next, blen)))(),
						func() any {
							body := alHead(p)
							if (!(alAt(body, 3) == 58)) {
								return err("protocol: RESP3 verbatim missing ':' separator")
							} else {
								return ok(alCons(RespVerbatim{Enc: alSub(body, 0, 3), Val: alSub(body, 4, alLen(body))}, alTail(p)))
							}
						}(),
					)
				}
			}(),
		)
	} else {
		return err("protocol: unknown RESP prefix byte")
	}
}

// Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call).
// local
func decodeRespLoop(buf string, n int64, pos int64, depth int64, frames []RespDecFrame) Result[struct{ Head RespVal; Tail int64 }, string] {
	if (depth > 64) {
		return err("limit: RESP nesting depth exceeds 64")
	} else if (pos >= n) {
		return err("incomplete: empty buffer")
	} else {
		prefix := alAt(buf, pos)
		lstart := alWrap((pos + 1))
		if (prefix == 36) {
			return letOk(
				(p(decodeBulkFast(buf, n, lstart)))(),
				func() any {
					done, v, fs, d1 := deliverRespFrames(alHead(p), frames, depth)
					if alTruthy(done) {
						return ok(alCons(v, alTail(p)))
					} else {
						return decodeRespLoop(buf, n, alTail(p), d1, fs)
					}
				}(),
			)
		} else {
			return withCrlf(
				cr,
				buf,
				n,
				lstart,
				func() any {
					next := alWrap((cr + 2))
					if ((prefix == 42) || (prefix == 126) || (prefix == 62)) {
						return letOk(
							(cnt(parseRespLenRange(buf, lstart, cr, (prefix == 42))))(),
							func() any {
								if ((prefix == 42) && (cnt == -1)) {
									done, v, fs, d1 := deliverRespFrames(RespNull{}, frames, depth)
									if alTruthy(done) {
										return ok(alCons(v, next))
									} else {
										return decodeRespLoop(buf, n, next, d1, fs)
									}
								} else if ((cnt < 0) || (cnt > 65536)) {
									return err(
										func() any {
											if (prefix == 42) {
												return "limit: RESP array length out of bounds"
											} else if (prefix == 126) {
												return "limit: RESP3 set length out of bounds"
											} else {
												return "limit: RESP3 push length out of bounds"
											}
										}(),
									)
								} else if (cnt == 0) {
									emptyV := func() any {
										if (prefix == 42) {
											return RespArray{Items: nil}
										} else if (prefix == 126) {
											return RespSet{Items: nil}
										} else {
											return RespPush{Items: nil}
										}
									}()
									done, v, fs, d1 := deliverRespFrames(emptyV, frames, depth)
									if alTruthy(done) {
										return ok(alCons(v, next))
									} else {
										return decodeRespLoop(buf, n, next, d1, fs)
									}
								} else {
									kind := func() any {
										if (prefix == 42) {
											return 0
										} else if (prefix == 126) {
											return 1
										} else {
											return 2
										}
									}()
									return decodeRespLoop(
										buf,
										n,
										next,
										alWrap((depth + 1)),
										alCons(DecSeq{Kind: kind, Rem: cnt, Items: nil}, frames),
									)
								}
							}(),
						)
					} else if (prefix == 37) {
						return letOk(
							(cnt(parseRespLenRange(buf, lstart, cr, nil)))(),
							func() any {
								if ((cnt < 0) || (cnt > 65536)) {
									return err("limit: RESP3 map length out of bounds")
								} else if (cnt == 0) {
									done, v, fs, d1 := deliverRespFrames(RespMap{Entries: nil}, frames, depth)
									if alTruthy(done) {
										return ok(alCons(v, next))
									} else {
										return decodeRespLoop(buf, n, next, d1, fs)
									}
								} else {
									return decodeRespLoop(
										buf,
										n,
										next,
										alWrap((depth + 1)),
										alCons(DecMap{Rem: cnt, Key: nil, Entries: nil}, frames),
									)
								}
							}(),
						)
					} else if (prefix == 124) {
						return letOk(
							(cnt(parseRespLenRange(buf, lstart, cr, nil)))(),
							func() any {
								if ((cnt < 0) || (cnt > 65536)) {
									return err("limit: RESP3 attribute length out of bounds")
								} else {
									return decodeRespLoop(
										buf,
										n,
										next,
										alWrap((depth + 1)),
										alCons(DecAttr{RemVals: alWrap(alShl(cnt, 1))}, frames),
									)
								}
							}(),
						)
					} else {
						return letOk(
							(p(decodeLeafFrame(prefix, buf, n, lstart, cr, next)))(),
							func() any {
								done, v, fs, d1 := deliverRespFrames(alHead(p), frames, depth)
								if alTruthy(done) {
									return ok(alCons(v, alTail(p)))
								} else {
									return decodeRespLoop(buf, n, alTail(p), d1, fs)
								}
							}(),
						)
					}
				}(),
			)
		}
	}
}

// Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack.
// local
func decodeRespDepth(buf string, n int64, pos int64, depth int64) Result[struct{ Head RespVal; Tail int64 }, string] {
	return decodeRespLoop(buf, n, pos, depth, nil)
}

// Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)).
func respDecodeAt(buf string, pos int64) Result[struct{ Head RespVal; Tail int64 }, string] {
	if (pos < 0) {
		return err("protocol: negative decode offset")
	} else {
		return decodeRespDepth(buf, alLen(buf), pos, 0)
	}
}

// Decode a single RESP3/RESP2 frame from buf starting at offset 0.
func respDecode(buf string) Result[RespVal, string] {
	return letOk((p(respDecodeAt(buf, 0)))(), ok(alHead(p)))
}

// Return t iff err starts with "incomplete:" (meaning more TCP bytes are required).
// local
func errIncompleteP(err string) bool {
	return stringEqAt(err, 0, "incomplete:")
}

// Monotonic deadline in nanoseconds timeout-ms from now.
// local
// !caps: !io
func deadlineAfter(timeoutMs int64) int64 {
	return alWrap((sysTimeNs() + alWrap((timeoutMs * 1000000))))
}

// Milliseconds left before deadline (rounded up), or 0 once it has passed.
// local
// !caps: !io
func remainingMs(deadline int64) int64 {
	left := alWrap((deadline - sysTimeNs()))
	if (left <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alDiv(left, 1000000)) + 1))
	}
}

// Write all bytes of data to fd before deadline, returning t on full write.
// local
// !caps: !io
func tcpWriteAll(fd int64, data string, deadline int64) bool {
	tmo := remainingMs(deadline)
	if (tmo <= 0) {
		return nil
	} else {
		w := net.acrTcpWriteOpt(fd, data, tmo)
		return ((!(w == nil)) && (w == alLen(data)))
	}
}

// Join a newest-first chunk list into one buffer with a single copy.
// local
func joinChunks(chunks []string) string {
	if (alTail(chunks) == nil) {
		return alHead(chunks)
	} else {
		return bytesConcat(reverse(chunks))
	}
}

// Incremental O(N) RESP2/RESP3 frame-completion scanner for trickled reads (avoids O(N^2) buffer copy & re-parse).
// status: 0 = need more bytes, 1 = frame complete or malformed (join chunks once and run resp-decode-at).
type RespScan struct {
	Status int64
	Rem int64
	Skip int64
	LineChunks []string
	LineLen int64
	PrevCr bool
}

func makeRespscan(status int64, rem int64, skip int64, lineChunks []string, lineLen int64, prevCr bool) RespScan {
	return RespScan{Status: status, Rem: rem, Skip: skip, LineChunks: lineChunks, LineLen: lineLen, PrevCr: prevCr}
}

// Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at.
// local
func respScanDone() RespScan {
	return makeRespscan(1, 0, 0, nil, 0, nil)
}

// Advance RespScan over one complete CRLF-terminated header line s[lo..hi).
// local
func respScanLineRange(s string, lo int64, hi int64, rem int64) RespScan {
	if (lo >= hi) {
		return respScanDone()
	} else {
		prefix := alAt(s, lo)
		lstart := alWrap((lo + 1))
		if ((prefix == 36) || (prefix == 33) || (prefix == 61)) {
			_ = parseRespLenRange(s, lstart, hi, (prefix == 36))
			if false {
				return respScanDone()
			}
			if false {
				if ((prefix == 36) && (blen == -1)) {
					rem1 := alWrap((rem - 1))
					if (rem1 <= 0) {
						return respScanDone()
					} else {
						return makeRespscan(0, rem1, 0, nil, 0, nil)
					}
				} else if ((blen < 0) || (blen > 16777216)) {
					return respScanDone()
				} else {
					return makeRespscan(0, rem, alWrap((blen + 2)), nil, 0, nil)
				}
			}
			panic("non-exhaustive")
		} else if ((prefix == 42) || (prefix == 126) || (prefix == 62)) {
			_ = parseRespLenRange(s, lstart, hi, (prefix == 42))
			if false {
				return respScanDone()
			}
			if false {
				if ((prefix == 42) && (cnt == -1)) {
					rem1 := alWrap((rem - 1))
					if (rem1 <= 0) {
						return respScanDone()
					} else {
						return makeRespscan(0, rem1, 0, nil, 0, nil)
					}
				} else if ((cnt < 0) || (cnt > 65536)) {
					return respScanDone()
				} else {
					rem1 := alWrap((alWrap((rem - 1)) + cnt))
					if ((rem1 <= 0) || (rem1 > 16842768)) {
						return respScanDone()
					} else {
						return makeRespscan(0, rem1, 0, nil, 0, nil)
					}
				}
			}
			panic("non-exhaustive")
		} else if ((prefix == 37) || (prefix == 124)) {
			_ = parseRespLenRange(s, lstart, hi, nil)
			if false {
				return respScanDone()
			}
			if false {
				if ((cnt < 0) || (cnt > 65536)) {
					return respScanDone()
				} else {
					rem1 := alWrap((func() any { if (prefix == 37) { return alWrap((rem - 1)) }; return rem }() + alWrap(alShl(cnt, 1))))
					if ((rem1 <= 0) || (rem1 > 16842768)) {
						return respScanDone()
					} else {
						return makeRespscan(0, rem1, 0, nil, 0, nil)
					}
				}
			}
			panic("non-exhaustive")
		} else if ((prefix == 43) ||
			(prefix == 45) ||
			(prefix == 58) ||
			(prefix == 95) ||
			(prefix == 35) ||
			(prefix == 44) ||
			(prefix == 40)) {
			rem1 := alWrap((rem - 1))
			if (rem1 <= 0) {
				return respScanDone()
			} else {
				return makeRespscan(0, rem1, 0, nil, 0, nil)
			}
		} else {
			return respScanDone()
		}
	}
}

// Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1).
// local
func respScanChunk(sc RespScan, chunk string, pos int64, n int64) RespScan {
	if ((!(respscanStatus(sc) == 0)) || (pos >= n)) {
		return sc
	} else if (respscanSkip(sc) > 0) {
		avail := alWrap((n - pos))
		sk := respscanSkip(sc)
		if (avail < sk) {
			return respscanWithSkip(sc, alWrap((sk - avail)))
		} else {
			rem1 := alWrap((respscanRem(sc) - 1))
			if (rem1 <= 0) {
				return respScanDone()
			} else {
				return respScanChunk(makeRespscan(0, rem1, 0, nil, 0, nil), chunk, alWrap((pos + sk)), n)
			}
		}
	} else if (alTruthy(respscanPrevCr(sc)) && (alAt(chunk, pos) == 10)) {
		raw := joinChunks(respscanLineChunks(sc))
		rlen := alLen(raw)
		sc1 := respScanLineRange(
			raw,
			0,
			func() any { if (rlen > 0) { return alWrap((rlen - 1)) }; return 0 }(),
			respscanRem(sc),
		)
		return respScanChunk(sc1, chunk, alWrap((pos + 1)), n)
	} else {
		lf := bytesFindByte(chunk, pos, 10)
		lcs := respscanLineChunks(sc)
		llen := respscanLineLen(sc)
		if (lf < 0) {
			nl := alWrap((llen + alWrap((n - pos))))
			if (nl > 65538) {
				return respScanDone()
			} else {
				seg := func() any { if (pos == 0) { return chunk }; return alSub(chunk, pos, n) }()
				return makeRespscan(0, respscanRem(sc), 0, alCons(seg, lcs), nl, (alAt(chunk, alWrap((n - 1))) == 13))
			}
		} else if ((lf > pos) && (alAt(chunk, alWrap((lf - 1))) == 13)) {
			sc1 := func() any {
				if (lcs == nil) {
					return respScanLineRange(chunk, pos, alWrap((lf - 1)), respscanRem(sc))
				} else {
					line := joinChunks(alCons(alSub(chunk, pos, alWrap((lf - 1))), lcs))
					return respScanLineRange(line, 0, alLen(line), respscanRem(sc))
				}
			}()
			return respScanChunk(sc1, chunk, alWrap((lf + 1)), n)
		} else {
			nl := alWrap((llen + alWrap((alWrap((lf + 1)) - pos))))
			if (nl > 65538) {
				return respScanDone()
			} else {
				return respScanChunk(
					makeRespscan(0, respscanRem(sc), 0, alCons(alSub(chunk, pos, alWrap((lf + 1))), lcs), nl, nil),
					chunk,
					alWrap((lf + 1)),
					n,
				)
			}
		}
	}
}

// Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill.
// local
// !caps: !io
func respFillRead(fd int64, chunks []string, total int64, sc RespScan, deadline int64, blocking bool) Result[struct{ Head RespVal; Tail struct{ Head string; Tail int64 } }, string] {
	tmo := func() any { if alTruthy(blocking) { return remainingMs(deadline) }; return 0 }()
	remCap := alWrap((16842768 - total))
	sk := respscanSkip(sc)
	remExact := func() any { if ((sk > 0) && (respscanRem(sc) == 1)) { return sk }; return remCap }()
	want0 := func() any { if (remExact < remCap) { return remExact }; return remCap }()
	want := func() any {
		if (want0 > 65536) {
			return 65536
		} else if (want0 < 1) {
			return 1
		} else {
			return want0
		}
	}()
	if (alTruthy(blocking) && (tmo <= 0)) {
		return err("io: Redis request deadline exceeded")
	} else {
		chunk := net.acrTcpReadOpt(fd, want, tmo)
		if (chunk == nil) {
			if alTruthy(blocking) {
				return err("io: TCP read timeout or error")
			} else {
				return respFillRead(fd, chunks, total, sc, deadline, true)
			}
		} else if (alLen(chunk) == 0) {
			joined := joinChunks(chunks)
			_ = respDecodeAt(joined, 0)
			if false {
				return ok(alCons(alHead(p), alCons(joined, alTail(p))))
			}
			if false {
				if alTruthy(errIncompleteP(e)) {
					return err("io: unexpected EOF from Redis server")
				} else {
					return err(e)
				}
			}
			panic("non-exhaustive")
		} else {
			cn := alLen(chunk)
			sc1 := respScanChunk(sc, chunk, 0, cn)
			return respFill(fd, alCons(chunk, chunks), alWrap((total + cn)), sc1, deadline, nil)
		}
	}
}

// Self-tail-recursive RESP read/decode loop: accumulates trickled chunks without intermediate copies
// or re-parses, joining and invoking resp-decode-at once when RespScan marks the frame complete (O(N)).
// On an incomplete decode after a scanner stop, forces a blocking socket read via resp-fill-read so
// the loop can never spin without I/O progress or bypass deadline.
// local
// !caps: !io
func respFill(fd int64, chunks []string, total int64, sc RespScan, deadline int64, blocking bool) Result[struct{ Head RespVal; Tail struct{ Head string; Tail int64 } }, string] {
	if ((!(respscanStatus(sc) == 0)) || (total >= 16842768)) {
		joined := joinChunks(chunks)
		_ = respDecodeAt(joined, 0)
		if false {
			return ok(alCons(alHead(p), alCons(joined, alTail(p))))
		}
		if false {
			if alTruthy(errIncompleteP(e)) {
				if (total >= 16842768) {
					return err("limit: RESP frame buffer exceeded 16 MiB")
				} else {
					sc2 := respScanChunk(makeRespscan(0, 1, 0, nil, 0, nil), joined, 0, total)
					return respFillRead(fd, []any{joined}, total, sc2, deadline, true)
				}
			} else {
				return err(e)
			}
		}
		panic("non-exhaustive")
	} else {
		return respFillRead(fd, chunks, total, sc, deadline, blocking)
	}
}

// Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
// place without copying; otherwise the unread tail is compacted once and more bytes are read.
// local
// !caps: !io
func readOneResp(fd int64, cur struct{ Head string; Tail int64 }, deadline int64) Result[struct{ Head RespVal; Tail struct{ Head string; Tail int64 } }, string] {
	buf := cur.Head
	pos := cur.Tail
	_ = respDecodeAt(buf, pos)
	if false {
		return ok(alCons(alHead(p), alCons(buf, alTail(p))))
	}
	if false {
		if alTruthy(errIncompleteP(e)) {
			rest := func() any { if (pos == 0) { return buf }; return alSub(buf, pos, alLen(buf)) }()
			rlen := alLen(rest)
			sc0 := respScanChunk(makeRespscan(0, 1, 0, nil, 0, nil), rest, 0, rlen)
			return respFill(
				fd,
				func() any { if (rlen == 0) { return nil }; return []any{rest} }(),
				rlen,
				sc0,
				deadline,
				true,
			)
		} else {
			return err(e)
		}
	}
	panic("non-exhaustive")
}

// Read the reply to one command, skipping (at most RESP-MAX-PUSH-SKIP) out-of-band RESP3 Push frames
// so unsolicited pushes never shift command/reply correlation.
// local
// !caps: !io
func readReply(fd int64, cur struct{ Head string; Tail int64 }, deadline int64, skipped int64) Result[struct{ Head RespVal; Tail struct{ Head string; Tail int64 } }, string] {
	__xar_m := readOneResp(fd, cur, deadline)
	if false {
		return err(e)
	}
	if false {
		__xar_m_2 := alHead(p)
		if _, ok := __xar_m_2.(RespPush); ok {
			if (skipped >= 4096) {
				return err("limit: too many out-of-band RESP3 push frames")
			} else {
				return readReply(fd, alTail(p), deadline, alWrap((skipped + 1)))
			}
		}
		return ok(p)
	}
	panic("non-exhaustive")
}

// Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor.
// local
// !caps: !io
func readNResps(fd int64, cur struct{ Head string; Tail int64 }, deadline int64, rem int64, acc []RespVal) Result[struct{ Head []RespVal; Tail struct{ Head string; Tail int64 } }, string] {
	if (rem == 0) {
		return ok(alCons(reverse(acc), cur))
	} else {
		_ = readReply(fd, cur, deadline, 0)
		if false {
			return err(e)
		}
		if false {
			return readNResps(fd, alTail(p), deadline, alWrap((rem - 1)), alCons(alHead(p), acc))
		}
		panic("non-exhaustive")
	}
}

// Compact a cursor to its unread tail, copying at most once per request.
// local
func curRest(cur struct{ Head string; Tail int64 }) string {
	buf := cur.Head
	pos := cur.Tail
	if (pos == 0) {
		return buf
	} else if (pos >= alLen(buf)) {
		return ""
	} else {
		return alSub(buf, pos, alLen(buf))
	}
}

// Reject an empty Redis command locally (Redis does not reply to *0, which would otherwise stall
// until timeout), without capping argument count or argument size below what Redis accepts.
// local
func validateCmdArgs(args []string) *string {
	if (args == nil) {
		return "protocol: empty Redis command"
	} else {
		panic("non-exhaustive")
	}
}

// Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds.
// local
func validatePipelineCmds(cmds [][]string) *string {
	if (cmds == nil) {
		return nil
	} else if (alHead(cmds) == nil) {
		return "protocol: empty Redis command"
	} else {
		return validatePipelineCmds(alTail(cmds))
	}
}

// Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass.
// local
func encodePipeline(cmds [][]string, acc []string) string {
	if (cmds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		args := alHead(cmds)
		return encodePipeline(
			alTail(cmds),
			pushCmdArgs(args, alCons("\r\n", alCons(intStr(alLen(args)), alCons("*", acc)))),
		)
	}
}

// Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
// Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
// local
// !caps: (!io !actors)
func redisConnLoop(fd int64, buf string, timeoutMs int64, closed bool) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(RConnCmd); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		args := __xar_v.Args
		_ = args
		verr := validateCmdArgs(args)
		if alTruthy(closed) {
			send(reply, RConnValReply{Ref: ref_2, Res: err("io: connection closed")})
			return redisConnLoop(fd, buf, timeoutMs, true)
		} else if (!(verr == nil)) {
			send(reply, RConnValReply{Ref: ref_2, Res: err(verr)})
			return redisConnLoop(fd, buf, timeoutMs, nil)
		} else {
			wire := respEncodeCmd(args)
			deadline := deadlineAfter(timeoutMs)
			if (!(alTruthy(tcpWriteAll(fd, wire, deadline)))) {
				net.acrTcpClose(fd)
				send(reply, RConnValReply{Ref: ref_2, Res: err("io: TCP write failed")})
				return redisConnLoop(fd, "", timeoutMs, true)
			} else {
				_ = readReply(fd, alCons(buf, 0), deadline, 0)
				if false {
					send(reply, RConnValReply{Ref: ref_2, Res: ok(alHead(p))})
					return redisConnLoop(fd, curRest(alTail(p)), timeoutMs, nil)
				}
				if false {
					net.acrTcpClose(fd)
					send(reply, RConnValReply{Ref: ref_2, Res: err(e)})
					return redisConnLoop(fd, "", timeoutMs, true)
				}
				panic("non-exhaustive")
			}
		}
	}
	if __xar_v, ok := __xar_msg.(RConnPipeline); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		cmds := __xar_v.Cmds
		_ = cmds
		verr := func() any { if (cmds == nil) { return nil }; return validatePipelineCmds(cmds) }()
		if alTruthy(closed) {
			send(reply, RConnPipeReply{Ref: ref_2, Res: err("io: connection closed")})
			return redisConnLoop(fd, buf, timeoutMs, true)
		} else if (cmds == nil) {
			send(reply, RConnPipeReply{Ref: ref_2, Res: ok(nil)})
			return redisConnLoop(fd, buf, timeoutMs, nil)
		} else if (!(verr == nil)) {
			send(reply, RConnPipeReply{Ref: ref_2, Res: err(verr)})
			return redisConnLoop(fd, buf, timeoutMs, nil)
		} else {
			wire := encodePipeline(cmds, nil)
			deadline := deadlineAfter(timeoutMs)
			if (!(alTruthy(tcpWriteAll(fd, wire, deadline)))) {
				net.acrTcpClose(fd)
				send(reply, RConnPipeReply{Ref: ref_2, Res: err("io: TCP pipeline write failed")})
				return redisConnLoop(fd, "", timeoutMs, true)
			} else {
				_ = readNResps(fd, alCons(buf, 0), deadline, alLen(cmds), nil)
				if false {
					send(reply, RConnPipeReply{Ref: ref_2, Res: ok(alHead(p))})
					return redisConnLoop(fd, curRest(alTail(p)), timeoutMs, nil)
				}
				if false {
					net.acrTcpClose(fd)
					send(reply, RConnPipeReply{Ref: ref_2, Res: err(e)})
					return redisConnLoop(fd, "", timeoutMs, true)
				}
				panic("non-exhaustive")
			}
		}
	}
	if __xar_v, ok := __xar_msg.(RConnClose); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		if (!alTruthy(closed)) {
			net.acrTcpClose(fd)
		}
		send(reply, RConnCloseReply{Ref: ref_2, Ok: true})
		return alSym("closed")
	}
	if _, ok := __xar_msg.(RConnShutdown); ok {
		if (!alTruthy(closed)) {
			net.acrTcpClose(fd)
		}
		return alSym("closed")
	}
	panic("non-exhaustive")
}

// Open a non-blocking ACR TCP connection to a Redis server at host:port and spawn its actor.
// timeout-ms (1..REDIS-MAX-TIMEOUT-MS) bounds the connect and every later request end to end.
// !caps: (!io !actors)
func redisConnect(host string, port int64, timeoutMs int64) Result[RedisConn, string] {
	if ((timeoutMs < 1) || (timeoutMs > 3600000)) {
		return err("io: Redis timeout-ms must be in 1..3600000")
	} else {
		fd := net.acrTcpConnectOpt(host, port, timeoutMs)
		if (fd == nil) {
			return err("io: failed to connect to Redis server")
		} else {
			actor := spawn(
				func() any {
					return redisConnLoop(fd, "", timeoutMs, nil)
				},
				nil,
			)
			return ok(makeRedisconn(actor, timeoutMs))
		}
	}
}

// Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
// local
func replyWaitMs(conn RedisConn) int64 {
	return alWrap((alWrap((2 * redisconnTimeoutMs(conn))) + 1000))
}

// Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
// local
// !caps: !actors
func drainConnReplies() bool {
	got := func() any {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(RConnValReply); ok {
				return true
			}
			if _, ok := __xar_m.(RConnPipeReply); ok {
				return true
			}
			if _, ok := __xar_m.(RConnCloseReply); ok {
				return true
			}
			return nil
		}
	}()
	if alTruthy(got) {
		return drainConnReplies()
	} else {
		return true
	}
}

// Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
// local
// !caps: !actors
func awaitRconnVal(actor AlPid[RedisConnMsg], ref int64, slice int64, rem int64, deadVal Result[RespVal, string], timeoutVal Result[RespVal, string]) Result[RespVal, string] {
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
			return alCons(nil, timeoutVal)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RConnValReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Res
				_ = val
				if (r == ref) {
					return alCons(true, val)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return timeoutVal
	} else if alTruthy(__acr_rt_pid_alive(actor)) {
		return awaitRconnVal(
			actor,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
			deadVal,
			timeoutVal,
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return deadVal
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RConnValReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Res
				_ = val
				if (r == ref) {
					return val
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Await RConnPipeReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
// local
// !caps: !actors
func awaitRconnPipe(actor AlPid[RedisConnMsg], ref int64, slice int64, rem int64, deadVal Result[[]RespVal, string], timeoutVal Result[[]RespVal, string]) Result[[]RespVal, string] {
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
			return alCons(nil, timeoutVal)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RConnPipeReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Res
				_ = val
				if (r == ref) {
					return alCons(true, val)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return timeoutVal
	} else if alTruthy(__acr_rt_pid_alive(actor)) {
		return awaitRconnPipe(
			actor,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
			deadVal,
			timeoutVal,
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return deadVal
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RConnPipeReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Res
				_ = val
				if (r == ref) {
					return val
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Emit a synchronous Redis connection-actor RPC: fast-fail if dead, drain stale replies, send req,
// and await matching ref via sliced liveness probing (zero leaked monitors).
// macro
func connRpc(conn any, reqCtor any, reqArgs any, awaitFn any, deadVal any, timeoutVal any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("actor"), []any{alSym("redisconn-actor"), conn}}},
		[]any{
			alSym("if"),
			[]any{alSym("not"), []any{alSym("__acr_rt_pid_alive"), alSym("actor")}},
			deadVal,
			[]any{
				alSym("progn"),
				[]any{alSym("drain-conn-replies")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ref"), []any{alSym("fresh-ref")}},
						[]any{alSym("wait"), []any{alSym("reply-wait-ms"), conn}},
					},
					[]any{
						alSym("send"),
						alSym("actor"),
						alCons(reqCtor, alCons([]any{alSym("self")}, alCons(alSym("ref"), reqArgs))),
					},
					[]any{awaitFn, alSym("actor"), alSym("ref"), 25, alSym("wait"), deadVal, timeoutVal},
				},
			},
		},
	}
}

// Run a Redis command and match its RespVal against clauses, mapping RespError/RespBlobError/unexpected to Err.
// macro
func redisCmdMatch(conn any, cmdExpr any, cmdName any, clauses ...any) any {
	return []any{
		alSym("let-ok"),
		[]any{[]any{alSym("__v"), []any{alSym("redis-cmd"), conn, cmdExpr}}},
		alCons(alSym("match"), alCons(alSym("__v"), append(
			clauses,
			[]any{
				[]any{[]any{alSym("resperror"), alSym("__msg")}, []any{alSym("err"), alSym("__msg")}},
				[]any{[]any{alSym("respbloberror"), alSym("__msg")}, []any{alSym("err"), alSym("__msg")}},
				[]any{alSym("_"), []any{alSym("err"), alCat("protocol: unexpected RESP type for ", cmdName)}},
			},
		))),
	}
}

// Execute a raw Redis command (list of argument strings) and return the decoded RespVal.
// !caps: (!io !actors)
func redisCmd(conn RedisConn, args []string) Result[RespVal, string] {
	return connRpc(
		conn,
		rconncmd,
		args(),
		awaitRconnVal,
		err("io: connection closed"),
		err("io: redis-cmd actor reply timeout"),
	)
}

// Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg).
// !caps: (!io !actors)
func redisGet(conn RedisConn, key string) Result[*string, string] {
	return redisCmdMatch(
		conn,
		[]any{"GET", key},
		"GET",
		RespNull{}(ok(nil)),
		(RespBulk{Val: s})(ok(s)),
		(RespSimple{Val: s})(ok(s)),
	)
}

// Execute SET key val, returning (Ok t) on success or (Err msg) on error.
// !caps: (!io !actors)
func redisSet(conn RedisConn, key string, val string) Result[bool, string] {
	return redisCmdMatch(
		conn,
		[]any{"SET", key, val},
		"SET",
		(RespSimple{Val: s})(func() any { if alEqual(s, "OK") { return ok(true) }; return err(s) }()),
		(RespBulk{Val: s})(func() any { if alEqual(s, "OK") { return ok(true) }; return err(s) }()),
	)
}

// Execute DEL key, returning the integer count of removed keys.
// !caps: (!io !actors)
func redisDel(conn RedisConn, key string) Result[int64, string] {
	return redisCmdMatch(conn, []any{"DEL", key}, "DEL", (RespInt{Val: n})(ok(n)))
}

// Execute INCR key, returning the incremented integer value.
// !caps: (!io !actors)
func redisIncr(conn RedisConn, key string) Result[int64, string] {
	return redisCmdMatch(conn, []any{"INCR", key}, "INCR", (RespInt{Val: n})(ok(n)))
}

// Send a batch of Redis commands in a single TCP write and return all RespVal replies in order.
// !caps: (!io !actors)
func redisPipeline(conn RedisConn, cmds [][]string) Result[[]RespVal, string] {
	return connRpc(
		conn,
		rconnpipeline,
		cmds(),
		awaitRconnPipe,
		err("io: connection closed"),
		err("io: redis-pipeline actor reply timeout"),
	)
}

// Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
// subsequent operations observe the closed actor immediately with zero stale mail.
// !caps: (!io !actors)
func redisClose(conn RedisConn) bool {
	actor := redisconnActor(conn)
	if (!alTruthy(__acr_rt_pid_alive(actor))) {
		return nil
	} else {
		drainConnReplies()
		ref_2 := freshRef()
		wait := replyWaitMs(conn)
		monitor(actor)
		send(actor, RConnClose{Reply: self(), Ref: ref_2})
		__xar_msg := alRecvTimeout(wait) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RConnCloseReply); ok {
				r := __xar_v.Ref
				_ = r
				ok := __xar_v.Ok
				_ = ok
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
								func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, actor) }()) {
								p := alHead(alTail(__xar_m_2))
								_ = p
								_ = true
							}
						}
					}
					return ok
				}
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, actor) {
					return nil
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Static pool configuration used by background connector actors.
type PoolCfg struct {
	Host string
	Port int64
	TimeoutMs int64
	Size int64
}

func makePoolcfg(host string, port int64, timeoutMs int64, size int64) PoolCfg {
	return PoolCfg{Host: host, Port: port, TimeoutMs: timeoutMs, Size: size}
}

// Queued pool checkout request: the caller pid and its per-request correlation ref.
type PoolWaiter struct {
	Reply AlPid[RedisPoolReply]
	Ref int64
}

func makePoolwaiter(reply AlPid[RedisPoolReply], ref int64) PoolWaiter {
	return PoolWaiter{Reply: reply, Ref: ref}
}

// Active lease: the monitored caller holding conn under checkout ref.
type PoolLease struct {
	Holder AlPid[RedisPoolReply]
	Ref int64
	Conn RedisConn
}

func makePoollease(holder AlPid[RedisPoolReply], ref int64, conn RedisConn) PoolLease {
	return PoolLease{Holder: holder, Ref: ref, Conn: conn}
}

// Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
// waiters are newest-first; mons lists callers already monitored for crash cleanup.
type PoolSt struct {
	Idle []RedisConn
	Waiters []PoolWaiter
	Leases []PoolLease
	Open int64
	Pending int64
	Mons []AlPid[RedisPoolReply]
	Stopping bool
}

func makePoolst(idle []RedisConn, waiters []PoolWaiter, leases []PoolLease, open int64, pending int64, mons []AlPid[RedisPoolReply], stopping bool) PoolSt {
	return PoolSt{Idle: idle, Waiters: waiters, Leases: leases, Open: open, Pending: pending, Mons: mons, Stopping: stopping}
}

// Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop).
// local
// !caps: !actors
func shutdownConn(c RedisConn) bool {
	send(redisconnActor(c), RConnShutdown{})
	return true
}

// Shut down every RedisConn in a list without waiting.
// local
// !caps: !actors
func shutdownConnList(xs []RedisConn) bool {
	if (xs == nil) {
		return true
	} else {
		shutdownConn(alHead(xs))
		return shutdownConnList(alTail(xs))
	}
}

// Open count Redis connections upfront for a pool, shutting down partial connections on failure.
// local
// !caps: (!io !actors)
func openPoolConns(host string, port int64, timeoutMs int64, rem int64, acc []RedisConn) Result[[]RedisConn, string] {
	if (rem <= 0) {
		return ok(reverse(acc))
	} else {
		_ = redisConnect(host, port, timeoutMs)
		if false {
			return openPoolConns(host, port, timeoutMs, alWrap((rem - 1)), alCons(c, acc))
		}
		if false {
			shutdownConnList(acc)
			return err(e)
		}
		panic("non-exhaustive")
	}
}

// Return t iff connections a and b share the same connection actor.
// local
func sameConnP(a RedisConn, b RedisConn) bool {
	return alEqual(redisconnActor(a), redisconnActor(b))
}

// Return t iff pid p appears in xs.
// local
func pidMemberP(xs []AlPid[RedisPoolReply], p AlPid[RedisPoolReply]) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), p) {
		return true
	} else {
		return pidMemberP(alTail(xs), p)
	}
}

// Remove every occurrence of pid p from xs.
// local
func pidRemove(xs []AlPid[RedisPoolReply], p AlPid[RedisPoolReply], acc []AlPid[RedisPoolReply]) []AlPid[RedisPoolReply] {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), p) {
		return pidRemove(alTail(xs), p, acc)
	} else {
		return pidRemove(alTail(xs), p, alCons(alHead(xs), acc))
	}
}

// Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return).
// local
func findLeaseConn(ls []PoolLease, conn RedisConn) *PoolLease {
	if (ls == nil) {
		return nil
	} else if alTruthy(sameConnP(poolleaseConn(alHead(ls)), conn)) {
		return alSliceHeadOpt(ls)
	} else {
		return findLeaseConn(alTail(ls), conn)
	}
}

// Remove the lease holding conn.
// local
func removeLeaseConn(ls []PoolLease, conn RedisConn, acc []PoolLease) []PoolLease {
	if (ls == nil) {
		return reverse(acc)
	} else if alTruthy(sameConnP(poolleaseConn(alHead(ls)), conn)) {
		return removeLeaseConn(alTail(ls), conn, acc)
	} else {
		return removeLeaseConn(alTail(ls), conn, alCons(alHead(ls), acc))
	}
}

// Find the lease granted to holder under checkout ref, or nil.
// local
func findLeaseRef(ls []PoolLease, holder AlPid[RedisPoolReply], ref int64) *PoolLease {
	if (ls == nil) {
		return nil
	} else if ((poolleaseRef(alHead(ls)) == ref) && alEqual(poolleaseHolder(alHead(ls)), holder)) {
		return alSliceHeadOpt(ls)
	} else {
		return findLeaseRef(alTail(ls), holder, ref)
	}
}

// Return t iff a waiter (reply, ref) is queued.
// local
func waiterMemberP(ws []PoolWaiter, reply AlPid[RedisPoolReply], ref int64) bool {
	if (ws == nil) {
		return nil
	} else if ((poolwaiterRef(alHead(ws)) == ref) && alEqual(poolwaiterReply(alHead(ws)), reply)) {
		return true
	} else {
		return waiterMemberP(alTail(ws), reply, ref)
	}
}

// Remove the queued waiter (reply, ref), preserving queue order.
// local
func waiterRemove(ws []PoolWaiter, reply AlPid[RedisPoolReply], ref int64, acc []PoolWaiter) []PoolWaiter {
	if (ws == nil) {
		return reverse(acc)
	} else if ((poolwaiterRef(alHead(ws)) == ref) && alEqual(poolwaiterReply(alHead(ws)), reply)) {
		return waiterRemove(alTail(ws), reply, ref, acc)
	} else {
		return waiterRemove(alTail(ws), reply, ref, alCons(alHead(ws), acc))
	}
}

// Remove every queued waiter belonging to caller p (used when p exits).
// local
func waitersWithout(ws []PoolWaiter, p AlPid[RedisPoolReply], acc []PoolWaiter) []PoolWaiter {
	if (ws == nil) {
		return reverse(acc)
	} else if alEqual(poolwaiterReply(alHead(ws)), p) {
		return waitersWithout(alTail(ws), p, acc)
	} else {
		return waitersWithout(alTail(ws), p, alCons(alHead(ws), acc))
	}
}

// Split leases into those held by p (shut down, returning the count) and the rest.
// local
// !caps: !actors
func reapHolder(ls []PoolLease, p AlPid[RedisPoolReply], keep []PoolLease, n int64) struct{ Head []PoolLease; Tail int64 } {
	if (ls == nil) {
		return struct{ Head []PoolLease; Tail int64 }{Head: reverse(keep), Tail: n}
	} else if alEqual(poolleaseHolder(alHead(ls)), p) {
		shutdownConn(poolleaseConn(alHead(ls)))
		return reapHolder(alTail(ls), p, keep, alWrap((n + 1)))
	} else {
		return reapHolder(alTail(ls), p, alCons(alHead(ls), keep), n)
	}
}

// Notify all queued checkout waiters (oldest first) of failure why.
// local
// !caps: !actors
func failWaiters(ws []PoolWaiter, why string) bool {
	if (ws == nil) {
		return true
	} else {
		w := alHead(ws)
		send(poolwaiterReply(w), RPoolConnReply{Ref: poolwaiterRef(w), Res: err(why)})
		return failWaiters(alTail(ws), why)
	}
}

// Lease conn to waiter w and record the lease.
// local
// !caps: !actors
func poolGrant(st PoolSt, w PoolWaiter, conn RedisConn) PoolSt {
	send(poolwaiterReply(w), RPoolConnReply{Ref: poolwaiterRef(w), Res: ok(conn)})
	return poolstWithLeases(
		st,
		alCons(makePoollease(poolwaiterReply(w), poolwaiterRef(w), conn), poolstLeases(st)),
	)
}

// Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
// waiter, or park it idle.
// local
// !caps: !actors
func poolRelease(st PoolSt, conn RedisConn) PoolSt {
	if alTruthy(poolstStopping(st)) {
		shutdownConn(conn)
		return poolstWithOpen(st, alWrap((poolstOpen(st) - 1)))
	} else if (!(poolstWaiters(st) == nil)) {
		rev := reverse(poolstWaiters(st))
		return poolGrant(poolstWithWaiters(st, reverse(alTail(rev))), alHead(rev), conn)
	} else {
		return poolstWithIdle(st, alCons(conn, poolstIdle(st)))
	}
}

// Start background connects (off the pool loop) while waiters outnumber in-flight connects and
// open capacity remains, so a transient failure never permanently shrinks the pool.
// local
// !caps: (!io !actors)
func poolEnsureConnects(cfg PoolCfg, st PoolSt, pself AlPid[RedisPoolMsg]) PoolSt {
	if ((!alTruthy(poolstStopping(st))) &&
		(poolstPending(st) < alLen(poolstWaiters(st))) &&
		(poolstOpen(st) < poolcfgSize(cfg))) {
		host := poolcfgHost(cfg)
		port := poolcfgPort(cfg)
		tmo := poolcfgTimeoutMs(cfg)
		spawn(
			func() any {
				return send(pself, RPoolConnected{Res: redisConnect(host, port, tmo)})
			},
			nil,
		)
		return poolEnsureConnects(
			cfg,
			poolstWithOpen(
				poolstWithPending(st, alWrap((poolstPending(st) + 1))),
				alWrap((poolstOpen(st) + 1)),
			),
			pself,
		)
	} else {
		return st
	}
}

// Monitor caller p once so its leases and queued waiters are reclaimed if it exits.
// local
// !caps: !actors
func poolMonitor(st PoolSt, p AlPid[RedisPoolReply]) PoolSt {
	if alTruthy(pidMemberP(poolstMons(st), p)) {
		return st
	} else {
		monitor(p)
		return poolstWithMons(st, alCons(p, poolstMons(st)))
	}
}

// Snapshot pool accounting for redis-pool-stats.
// local
func poolStatsOf(st PoolSt) RedisPoolStats {
	return makeRedispoolstats(
		alLen(poolstIdle(st)),
		alLen(poolstLeases(st)),
		poolstOpen(st),
		alLen(poolstWaiters(st)),
		poolstPending(st),
		poolstStopping(st),
	)
}

// Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily.
// local
// !caps: (!io !actors)
func poolOnCheckout(cfg PoolCfg, st PoolSt, pself AlPid[RedisPoolMsg], reply AlPid[RedisPoolReply], ref int64) PoolSt {
	if alTruthy(poolstStopping(st)) {
		send(reply, RPoolConnReply{Ref: ref, Res: err("pool: stopped")})
		return st
	} else {
		st1 := poolMonitor(st, reply)
		w := makePoolwaiter(reply, ref)
		if (!(poolstIdle(st1) == nil)) {
			return poolGrant(poolstWithIdle(st1, alTail(poolstIdle(st1))), w, alHead(poolstIdle(st1)))
		} else {
			return poolEnsureConnects(cfg, poolstWithWaiters(st1, alCons(w, poolstWaiters(st1))), pself)
		}
	}
}

// Handle a background connect result; on failure with nothing left to serve waiters, fail them.
// local
// !caps: (!io !actors)
func poolOnConnected(cfg PoolCfg, st PoolSt, pself AlPid[RedisPoolMsg], res Result[RedisConn, string]) PoolSt {
	st1 := poolstWithPending(st, alWrap((poolstPending(st) - 1)))
	_ = res
	if false {
		return poolEnsureConnects(cfg, poolRelease(st1, c), pself)
	}
	if false {
		st2 := poolstWithOpen(st1, alWrap((poolstOpen(st1) - 1)))
		if ((poolstLeases(st2) == nil) && (poolstPending(st2) == 0)) {
			failWaiters(reverse(poolstWaiters(st2)), alCat("pool: reconnect failed: ", e))
			return poolstWithWaiters(st2, nil)
		} else {
			return st2
		}
	}
	panic("non-exhaustive")
}

// Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity.
// local
// !caps: (!io !actors)
func poolOnDown(cfg PoolCfg, st PoolSt, pself AlPid[RedisPoolMsg], p AlPid[RedisPoolReply]) PoolSt {
	reaped := reapHolder(poolstLeases(st), p, nil, 0)
	st1 := makePoolst(
		poolstIdle(st),
		waitersWithout(poolstWaiters(st), p, nil),
		alHead(reaped),
		alWrap((poolstOpen(st) - alTail(reaped))),
		poolstPending(st),
		pidRemove(poolstMons(st), p, nil),
		poolstStopping(st),
	)
	return poolEnsureConnects(cfg, st1, pself)
}

// Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel.
// local
// !caps: !actors
func poolOnCancel(st PoolSt, reply AlPid[RedisPoolReply], ref int64) PoolSt {
	st1 := func() any {
		if alTruthy(waiterMemberP(poolstWaiters(st), reply, ref)) {
			return poolstWithWaiters(st, waiterRemove(poolstWaiters(st), reply, ref, nil))
		} else {
			l := findLeaseRef(poolstLeases(st), reply, ref)
			if (l == nil) {
				return st
			} else {
				return poolRelease(
					poolstWithLeases(st, removeLeaseConn(poolstLeases(st), poolleaseConn(l), nil)),
					poolleaseConn(l),
				)
			}
		}
	}()
	send(reply, RPoolCancelAck{Ref: ref})
	return st1
}

// Dispatch one pool manager message and return the next state.
// local
// !caps: (!io !actors)
func poolStep(cfg PoolCfg, st PoolSt, pself AlPid[RedisPoolMsg]) PoolSt {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(RPoolCheckout); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		return poolOnCheckout(cfg, st, pself, reply, ref_2)
	}
	if __xar_v, ok := __xar_msg.(RPoolCheckin); ok {
		conn := __xar_v.Conn
		_ = conn
		if (findLeaseConn(poolstLeases(st), conn) == nil) {
			return st
		} else {
			return poolRelease(poolstWithLeases(st, removeLeaseConn(poolstLeases(st), conn, nil)), conn)
		}
	}
	if __xar_v, ok := __xar_msg.(RPoolDrop); ok {
		conn := __xar_v.Conn
		_ = conn
		if (findLeaseConn(poolstLeases(st), conn) == nil) {
			return st
		} else {
			shutdownConn(conn)
			return poolEnsureConnects(
				cfg,
				poolstWithOpen(
					poolstWithLeases(st, removeLeaseConn(poolstLeases(st), conn, nil)),
					alWrap((poolstOpen(st) - 1)),
				),
				pself,
			)
		}
	}
	if __xar_v, ok := __xar_msg.(RPoolCancel); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		return poolOnCancel(st, reply, ref_2)
	}
	if __xar_v, ok := __xar_msg.(RPoolConnected); ok {
		res := __xar_v.Res
		_ = res
		return poolOnConnected(cfg, st, pself, res)
	}
	if __xar_v, ok := __xar_msg.(RPoolStats); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		send(reply, RPoolStatsReply{Ref: ref_2, Stats: poolStatsOf(st)})
		return st
	}
	if __xar_v, ok := __xar_msg.(RPoolStop); ok {
		reply := __xar_v.Reply
		_ = reply
		ref_2 := __xar_v.Ref
		_ = ref_2
		shutdownConnList(poolstIdle(st))
		failWaiters(reverse(poolstWaiters(st)), "pool: stopped")
		send(reply, RPoolStopReply{Ref: ref_2, Ok: true})
		return makePoolst(
			nil,
			nil,
			poolstLeases(st),
			alWrap((poolstOpen(st) - alLen(poolstIdle(st)))),
			poolstPending(st),
			poolstMons(st),
			true,
		)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		return poolOnDown(cfg, st, pself, p)
	}
	return st
}

// Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
// background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
// leased conn is returned (and shut down) or its holder exits, then stops.
// local
// !caps: (!io !actors)
func redisPoolLoop(cfg PoolCfg, st PoolSt) AlSym {
	st2 := poolStep(cfg, st, self())
	if (alTruthy(poolstStopping(st2)) && (poolstOpen(st2) <= 0)) {
		return alSym("stopped")
	} else {
		return redisPoolLoop(cfg, st2)
	}
}

// Start an ACR Redis connection pool with pool-size pre-connected sockets.
// !caps: (!io !actors)
func redisPoolStart(host string, port int64, poolSize int64, timeoutMs int64) Result[RedisPool, string] {
	if ((poolSize < 1) || (poolSize > 256)) {
		return err("pool: pool-size must be in 1..256")
	} else {
		_ = openPoolConns(host, port, timeoutMs, poolSize, nil)
		if false {
			return err(e)
		}
		if false {
			cfg := makePoolcfg(host, port, timeoutMs, poolSize)
			st := makePoolst(conns, nil, nil, poolSize, 0, nil, nil)
			actor := spawn(
				func() any {
					return redisPoolLoop(cfg, st)
				},
				nil,
			)
			return ok(makeRedispool(actor))
		}
		panic("non-exhaustive")
	}
}

// Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
// already reclaimed by the pool when it processed the matching RPoolCancel.
// local
// !caps: !actors
func drainPoolReplies() bool {
	got := func() any {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(RPoolConnReply); ok {
				return true
			}
			if _, ok := __xar_m.(RPoolCancelAck); ok {
				return true
			}
			if _, ok := __xar_m.(RPoolStatsReply); ok {
				return true
			}
			if _, ok := __xar_m.(RPoolStopReply); ok {
				return true
			}
			return nil
		}
	}()
	if alTruthy(got) {
		return drainPoolReplies()
	} else {
		return true
	}
}

// Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool.
// local
// !caps: !actors
func awaitRpoolConn(pactor AlPid[RedisPoolMsg], ref int64, slice int64, rem int64) P {
	result_2 := func() P {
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
				if __xar_v, ok := __xar_m.(RPoolConnReply); ok {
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
		} else if alTruthy(__acr_rt_pid_alive(pactor)) {
			return awaitRpoolConn(
				pactor,
				ref,
				func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
				alWrap((rem - w)),
			)
		} else {
			__xar_msg := alRecvTimeout(0) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(RPoolConnReply); ok {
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
	}()
	alAssert(alTruthy(result_2(redisconn, str)), "ensures")
	return result_2
}

// Await RPoolCancelAck matching ref from pactor up to rem ms, fast-failing if pactor exits.
// local
// !caps: !actors
func awaitRpoolCancel(pactor AlPid[RedisPoolMsg], ref int64, slice int64, rem int64) bool {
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
			if __xar_v, ok := __xar_m.(RPoolCancelAck); ok {
				r := __xar_v.Ref
				_ = r
				if (r == ref) {
					return true
				}
			}
			return nil
		}
	}()
	if alTruthy(got) {
		return true
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(pactor)) {
		return awaitRpoolCancel(
			pactor,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RPoolCancelAck); ok {
				r := __xar_v.Ref
				_ = r
				if (r == ref) {
					return true
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Check out a pooled connection within timeout-ms. Fails immediately if the pool has exited; on
// timeout the request is cancelled with the pool (which dequeues it or reclaims a just-granted lease).
// !caps: (!io !actors)
func redisPoolCheckout(pool RedisPool, timeoutMs int64) Result[RedisConn, string] {
	pactor := redispoolActor(pool)
	if (timeoutMs < 0) {
		return err("pool: checkout timeout-ms must be >= 0")
	} else if (!alTruthy(__acr_rt_pid_alive(pactor))) {
		return err("pool: stopped")
	} else {
		drainPoolReplies()
		ref_2 := freshRef()
		me := self()
		send(pactor, RPoolCheckout{Reply: me, Ref: ref_2})
		__xar_t18_tmp475 := awaitRpoolConn(pactor, ref_2, 25, timeoutMs)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp475) {
			if alTruthy(__acr_rt_pid_alive(pactor)) {
				send(pactor, RPoolCancel{Reply: me, Ref: ref_2})
				awaitRpoolCancel(pactor, ref_2, 25, 5000)
			}
			drainPoolReplies()
			if alTruthy(__acr_rt_pid_alive(pactor)) {
				return err("pool: checkout timeout")
			} else {
				return err("pool: stopped")
			}
		} else {
			res := __xar_t18_tmp475
			return res
		}
	}
}

// Return a healthy checked-out connection to the pool.
// !caps: !actors
func redisPoolCheckin(pool RedisPool, conn RedisConn) bool {
	send(redispoolActor(pool), RPoolCheckin{Conn: conn})
	return true
}

// Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand.
// !caps: !actors
func redisPoolDrop(pool RedisPool, conn RedisConn) bool {
	send(redispoolActor(pool), RPoolDrop{Conn: conn})
	return true
}

// Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
// (or dropping it on an I/O or protocol error).
// !caps: (!io !actors)
func redisPoolCmdOpts(pool RedisPool, args []string, checkoutMs int64) Result[RespVal, string] {
	_ = redisPoolCheckout(pool, checkoutMs)
	if false {
		return err(e)
	}
	if false {
		res := redisCmd(conn, args)
		_ = res
		if false {
			redisPoolCheckin(pool, conn)
			return ok(v)
		}
		if false {
			redisPoolDrop(pool, conn)
			return err(e)
		}
		panic("non-exhaustive")
	}
	panic("non-exhaustive")
}

// Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait.
// !caps: (!io !actors)
func redisPoolCmd(pool RedisPool, args []string) Result[RespVal, string] {
	return redisPoolCmdOpts(pool, args, 30000)
}

// Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
// local
// !caps: !actors
func awaitRpoolStats(pactor AlPid[RedisPoolMsg], ref int64, slice int64, rem int64) *RedisPoolStats {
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
			if __xar_v, ok := __xar_m.(RPoolStatsReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Stats
				_ = val
				if (r == ref) {
					return val
				}
			}
			return nil
		}
	}()
	if (!(got == nil)) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(pactor)) {
		return awaitRpoolStats(
			pactor,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RPoolStatsReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Stats
				_ = val
				if (r == ref) {
					return val
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Await RPoolStopReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
// local
// !caps: !actors
func awaitRpoolStop(pactor AlPid[RedisPoolMsg], ref int64, slice int64, rem int64) bool {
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
			return alCons(nil, nil)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RPoolStopReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Ok
				_ = val
				if (r == ref) {
					return alCons(true, val)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(pactor)) {
		return awaitRpoolStop(
			pactor,
			ref,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(RPoolStopReply); ok {
				r := __xar_v.Ref
				_ = r
				val := __xar_v.Ok
				_ = val
				if (r == ref) {
					return val
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Emit a synchronous Redis pool-actor RPC: fast-fail if dead, drain stale replies, send req,
// and await matching ref via sliced liveness probing (zero leaked monitors).
// macro
func poolRpc(pool any, reqCtor any, awaitFn any, timeoutMs any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("pactor"), []any{alSym("redispool-actor"), pool}}},
		[]any{
			alSym("if"),
			[]any{alSym("not"), []any{alSym("__acr_rt_pid_alive"), alSym("pactor")}},
			nil,
			[]any{
				alSym("progn"),
				[]any{alSym("drain-pool-replies")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ref"), []any{alSym("fresh-ref")}}},
					[]any{alSym("send"), alSym("pactor"), []any{reqCtor, []any{alSym("self")}, alSym("ref")}},
					[]any{awaitFn, alSym("pactor"), alSym("ref"), 25, timeoutMs},
				},
			},
		},
	}
}

// Query pool accounting, returning nil if the pool does not answer within 5 seconds.
// !caps: (!io !actors)
func redisPoolStats(pool RedisPool) *RedisPoolStats {
	return poolRpc(pool, rpoolstats, awaitRpoolStats, 5000)
}

// Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
// and shut down leased conns as they are returned or their holders exit.
// !caps: (!io !actors)
func redisPoolStop(pool RedisPool) bool {
	return poolRpc(pool, rpoolstop, awaitRpoolStop, 10000)
}

