// [Alien pure view (go) | 65 fns, 3 structs | 47 effectful]
// effects: spawn=2
package acr_ets_i64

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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alVecSub[T any](v []T, lo, hi int64) []T {
	if lo < 0 || hi < lo || hi > int64(len(v)) {
		panic("Index out of bounds")
	}
	out := make([]T, hi-lo)
	copy(out, v[lo:hi])
	return out
}

// module acr_ets_i64

// export: etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, i64-self-check-stale

// import acr_ref as ref

// import acr_ets_core as core

// import acr_ets_wheel as wh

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

// Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime).
// local
// !caps: (!io !actors)
func i64FreshRef() int64 {
	r := ref.acrMakeRef()
	if (r == nil) {
		return sysTimeNs()
	} else {
		return r
	}
}

// Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
// local
// !unique: m: (!map i64 i64)
func i64SeedMap(i int64, m map[int64]int64) map[int64]int64 {
	if (i >= 32) {
		return m
	} else {
		return i64SeedMap(alWrap((i + 1)), alPut(m, i, i))
	}
}

// Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
// local
// !caps: (!io !actors)
func i64FreshSeed() int64 {
	perm := alMapFold(func(acc int64, k int64, _v int64) int64 {
		return (alWrap((alWrap((acc * 1105712113983612345)) + alWrap((k + 31)))) & 1152921504606846975)
	}, 17, i64SeedMap(0, map[any]any{}))
	d := sha256(alCat(bytesU64(perm), bytesU64(sysTimeNs()), bytesU64(i64FreshRef())))
	s := ((bytesU56At(d, 0) | alWrap(alShl((alAt(d, 7) & 15), 56))) & 1152921504606846975)
	if (s == 0) {
		return 712545724962285505
	} else {
		return s
	}
}

// Reply messages sent from a packed i64 ETS shard actor back to the calling actor.
type EtsI64Reply interface {
	isEtsI64Reply()
}

type EtsI64ReplyOk struct {
	Ref int64
}

func (EtsI64ReplyOk) isEtsI64Reply() {}

type EtsI64ReplyVal struct {
	Ref int64
	Val *int64
}

func (EtsI64ReplyVal) isEtsI64Reply() {}

type EtsI64ReplyBool struct {
	Ref int64
	Flag bool
}

func (EtsI64ReplyBool) isEtsI64Reply() {}

type EtsI64ReplyInt struct {
	Ref int64
	Num int64
}

func (EtsI64ReplyInt) isEtsI64Reply() {}

type EtsI64ReplyMany struct {
	Ref int64
	Ks []int64
	Vs []int64
}

func (EtsI64ReplyMany) isEtsI64Reply() {}

type EtsI64ReplyErr struct {
	Ref int64
	Reason AlSym
}

func (EtsI64ReplyErr) isEtsI64Reply() {}

// Command messages accepted by each packed i64 ETS shard actor.
type EtsI64Cmd interface {
	isEtsI64Cmd()
}

type EtsI64CmdPut struct {
	Key int64
	Val int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdPut) isEtsI64Cmd() {}

type EtsI64CmdPutTtl struct {
	Key int64
	Val int64
	TtlMs int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdPutTtl) isEtsI64Cmd() {}

type EtsI64CmdGet struct {
	Key int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdGet) isEtsI64Cmd() {}

type EtsI64CmdHas struct {
	Key int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdHas) isEtsI64Cmd() {}

type EtsI64CmdDel struct {
	Key int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdDel) isEtsI64Cmd() {}

type EtsI64CmdTtl struct {
	Key int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdTtl) isEtsI64Cmd() {}

type EtsI64CmdIncr struct {
	Key int64
	Delta int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdIncr) isEtsI64Cmd() {}

type EtsI64CmdSize struct {
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdSize) isEtsI64Cmd() {}

type EtsI64CmdExpireNow struct {
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdExpireNow) isEtsI64Cmd() {}

type EtsI64CmdPutMany struct {
	Ks []int64
	Vs []int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdPutMany) isEtsI64Cmd() {}

type EtsI64CmdGetMany struct {
	Ks []int64
	ReplyTo AlPid[EtsI64Reply]
	Ref int64
	Deadline int64
}

func (EtsI64CmdGetMany) isEtsI64Cmd() {}

type EtsI64CmdStop struct{}

func (EtsI64CmdStop) isEtsI64Cmd() {}

// Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed.
type EtsI64Table struct {
	Shards []AlPid[EtsI64Cmd]
	NShards int64
	Seed int64
}

func makeEtsi64table(shards []AlPid[EtsI64Cmd], nShards int64, seed int64) EtsI64Table {
	return EtsI64Table{Shards: shards, NShards: nShards, Seed: seed}
}

// Milliseconds a request may wait in a shard queue before it is dropped unapplied.
// local
func i64TimeoutMs() int64 {
	return 10000
}

// Absolute deadline for a new request in nanoseconds.
// local
// !caps: !io
func i64Deadline() int64 {
	return alWrap((sysTimeNs() + alWrap((i64TimeoutMs() * 1000000))))
}

// Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
// local
func i64WaitMs() int64 {
	return alWrap((i64TimeoutMs() + 2000))
}

// Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
// local
// !caps: !io
func i64BatchWait(deadline int64) int64 {
	left := alWrap((alWrap((deadline + 2000000000)) - sysTimeNs()))
	if (left <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alDiv(left, 1000000)) + 1))
	}
}

// True when a request deadline has passed (no cached clock).
// local
// !caps: !io
func i64ExpiredP(deadline int64) bool {
	return ((deadline > 0) && (sysTimeNs() > deadline))
}

// Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
// local
// !caps: !io
func i64ExpiredWithP(deadline int64, nowNs int64) bool {
	if (deadline <= 0) {
		return nil
	} else {
		tNs := func() any { if (nowNs > 0) { return nowNs }; return sysTimeNs() }()
		return (tNs > deadline)
	}
}

// Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
// local
func i64CalcExp(nowMs int64, ttlMs int64) int64 {
	mx := core.etsFxMax()
	if (ttlMs > alWrap((mx - nowMs))) {
		return mx
	} else {
		return alWrap((nowMs + ttlMs))
	}
}

// Count how many keys in ks are currently present in tab.
// local
// &borrow: tab: &i64-vec
func i64CountHits(tab []int64, ks []int64, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		return i64CountHits(
			tab,
			ks,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(core.i64tHas(tab, alVecRef(ks, i))) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Fill found-keys vector from present keys in ks.
// local
// !unique: dst: !i64-vec
// &borrow: tab: &i64-vec
func i64FillFkeys(tab []int64, ks []int64, i int64, n int64, dst []int64, j int64) []int64 {
	if (i >= n) {
		return dst
	} else {
		k := alVecRef(ks, i)
		if alTruthy(core.i64tHas(tab, k)) {
			return i64FillFkeys(tab, ks, alWrap((i + 1)), n, i64VecSet(dst, j, k), alWrap((j + 1)))
		} else {
			return i64FillFkeys(tab, ks, alWrap((i + 1)), n, dst, j)
		}
	}
}

// Fill found-vals vector matching found-keys.
// local
// !unique: dst: !i64-vec
// &borrow: tab: &i64-vec
func i64FillFvals(tab []int64, fks []int64, i int64, n int64, dst []int64) []int64 {
	if (i >= n) {
		return dst
	} else {
		v := core.i64tGet(tab, alVecRef(fks, i))
		return i64FillFvals(
			tab,
			fks,
			alWrap((i + 1)),
			n,
			i64VecSet(dst, i, func() any { if (v == nil) { return 0 }; return v }()),
		)
	}
}

// True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap.
// local
// &borrow: tab: &i64-vec
func i64CanInsertP(tab []int64, key int64) bool {
	return ((key == 0) ||
		(!alTruthy(core.i64tNeedsGrowP(tab))) ||
		(core.i64tFindSlot(tab, key) >= 0) ||
		alTruthy(core.i64tCanGrowP(tab)))
}

// Apply packed i64-vec batch in fast non-TTL mode with capacity check per entry.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec
func i64FastPutMany(tab []int64, ks []int64, vs []int64, i int64, n int64, from AlPid[EtsI64Reply], ref int64) AlSym {
	if (i >= n) {
		send(from, EtsI64ReplyOk{Ref: ref})
		return i64ShardLoopFast(tab)
	} else {
		k := alVecRef(ks, i)
		if (!(alTruthy(i64CanInsertP(tab, k)))) {
			send(from, EtsI64ReplyErr{Ref: ref, Reason: alSym("capacity")})
			return i64ShardLoopFast(tab)
		} else {
			return i64FastPutMany(core.i64tPut(tab, k, alVecRef(vs, i)), ks, vs, alWrap((i + 1)), n, from, ref)
		}
	}
}

// Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec
func i64ShardLoopFast(tab []int64) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(EtsI64CmdGet); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyVal{Ref: ref_2, Val: core.i64tGet(tab, key)})
		}
		return i64ShardLoopFast(tab)
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdPut); ok {
		key := __xar_v.Key
		_ = key
		val := __xar_v.Val
		_ = val
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			return i64ShardLoopFast(tab)
		} else if (!(alTruthy(i64CanInsertP(tab, key)))) {
			send(from, EtsI64ReplyErr{Ref: ref_2, Reason: alSym("capacity")})
			return i64ShardLoopFast(tab)
		} else {
			send(from, EtsI64ReplyOk{Ref: ref_2})
			return i64ShardLoopFast(core.i64tPut(tab, key, val))
		}
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdHas); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyBool{Ref: ref_2, Flag: core.i64tHas(tab, key)})
		}
		return i64ShardLoopFast(tab)
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdDel); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			return i64ShardLoopFast(tab)
		} else {
			send(from, EtsI64ReplyOk{Ref: ref_2})
			return i64ShardLoopFast(core.i64tDel(tab, key))
		}
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdIncr); ok {
		key := __xar_v.Key
		_ = key
		delta := __xar_v.Delta
		_ = delta
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			return i64ShardLoopFast(tab)
		} else {
			curOpt := core.i64tGet(tab, key)
			nxt := core.etsI64CheckedAdd(func() any { if (curOpt == nil) { return 0 }; return curOpt }(), delta)
			if (nxt == nil) {
				send(from, EtsI64ReplyErr{Ref: ref_2, Reason: alSym("overflow")})
				return i64ShardLoopFast(tab)
			} else if ((curOpt == nil) && (!(alTruthy(i64CanInsertP(tab, key))))) {
				send(from, EtsI64ReplyErr{Ref: ref_2, Reason: alSym("capacity")})
				return i64ShardLoopFast(tab)
			} else {
				send(from, EtsI64ReplyInt{Ref: ref_2, Num: nxt})
				return i64ShardLoopFast(core.i64tPut(tab, key, nxt))
			}
		}
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdPutMany); ok {
		ks := __xar_v.Ks
		_ = ks
		vs := __xar_v.Vs
		_ = vs
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			return i64ShardLoopFast(tab)
		} else {
			return i64FastPutMany(tab, ks, vs, 0, alLen(ks), from, ref_2)
		}
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdGetMany); ok {
		ks := __xar_v.Ks
		_ = ks
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			_ = nil
		} else {
			kn := alLen(ks)
			hits := i64CountHits(tab, ks, 0, kn, 0)
			fks := i64FillFkeys(tab, ks, 0, kn, i64VecMake(hits, 0), 0)
			fvs := i64FillFvals(tab, fks, 0, hits, i64VecMake(hits, 0))
			send(from, EtsI64ReplyMany{Ref: ref_2, Ks: fks, Vs: fvs})
		}
		return i64ShardLoopFast(tab)
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdSize); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyInt{Ref: ref_2, Num: core.i64tSize(tab)})
		}
		return i64ShardLoopFast(tab)
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdTtl); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			_ = nil
		} else {
			send(
				from,
				EtsI64ReplyInt{Ref: ref_2, Num: func() any { if alTruthy(core.i64tHas(tab, key)) { return -1 }; return -2 }()},
			)
		}
		return i64ShardLoopFast(tab)
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdExpireNow); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyInt{Ref: ref_2, Num: 0})
		}
		return i64ShardLoopFast(tab)
	}
	if __xar_v, ok := __xar_msg.(EtsI64CmdPutTtl); ok {
		key := __xar_v.Key
		_ = key
		val := __xar_v.Val
		_ = val
		ttlMs := __xar_v.TtlMs
		_ = ttlMs
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredP(dl)) {
			return i64ShardLoopFast(tab)
		} else if (ttlMs <= 0) {
			send(from, EtsI64ReplyOk{Ref: ref_2})
			return i64ShardLoopFast(core.i64tDel(tab, key))
		} else {
			nms := alWrap(alDiv(sysTimeNs(), 1000000))
			tcap := core.i64tCap(tab)
			return i64TtlPut(
				tab,
				i32VecMake(tcap, -1),
				wh.wheelNew(nms, 16),
				key,
				val,
				true,
				i64CalcExp(nms, ttlMs),
				from,
				ref_2,
			)
		}
	}
	if _, ok := __xar_msg.(EtsI64CmdStop); ok {
		return alSym("stopped")
	}
	return i64ShardLoopFast(tab)
}

// Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlMaybeShrink(tab []int64, tn []int32, w []int64) AlSym {
	if alTruthy(core.i64tShouldShrinkP(tab)) {
		ocap := core.i64tCap(tab)
		ncap := core.i64tShrinkTarget(tab)
		var ntab []int64 = core.i64tResizeCopy(tab, ncap) // !unique
		var ntn []int32 = core.i64tRemapTnodes(tab, ntab, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
		var nw []int64 = core.i64tRemapWheel(tab, ntab, tn, w, 0, ocap) // !unique
		return i64ShardLoopTtl(ntab, ntn, nw)
	} else {
		return i64ShardLoopTtl(tab, tn, w)
	}
}

// Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlDrain(tab []int64, tn []int32, w []int64, cmd EtsI64Cmd, nowNs int64, nowMs int64, evicted int64) AlSym {
	if (wh.wheelExpHead(w) < 0) {
		if alTruthy(core.i64tShouldShrinkP(tab)) {
			ocap := core.i64tCap(tab)
			ncap := core.i64tShrinkTarget(tab)
			var ntab []int64 = core.i64tResizeCopy(tab, ncap) // !unique
			var ntn []int32 = core.i64tRemapTnodes(tab, ntab, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
			var nw []int64 = core.i64tRemapWheel(tab, ntab, tn, w, 0, ocap) // !unique
			return i64TtlDispatch(ntab, ntn, nw, cmd, nowNs, nowMs, evicted)
		} else {
			return i64TtlDispatch(tab, tn, w, cmd, nowNs, nowMs, evicted)
		}
	} else {
		var w1 []int64 = wh.wheelPopExpired(w) // !unique
		hole := wh.wheelRet0(w1)
		if (hole == -2) {
			return i64TtlDrain(core.i64tDelZero(tab), tn, w1, cmd, nowNs, nowMs, alWrap((evicted + 1)))
		} else if ((hole < 0) || (hole >= core.i64tCap(tab))) {
			return i64TtlDrain(tab, tn, w1, cmd, nowNs, nowMs, evicted)
		} else {
			var tn0 []int32 = i32VecSet(tn, hole, -1) // !unique
			var w2 []int64 = core.i64tShiftWheel(tab, tn0, w1, hole) // !unique
			var tn1 []int32 = core.i64tShiftTnodes(tab, tn0, hole) // !unique
			var tab1 []int64 = core.i64tDelSlot(tab, hole) // !unique
			return i64TtlDrain(tab1, tn1, w2, cmd, nowNs, nowMs, alWrap((evicted + 1)))
		}
	}
}

// Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlPutFinish(tab []int64, tn []int32, w []int64, key int64, val int64, withTtl bool, expMs int64, from AlPid[EtsI64Reply], ref int64) AlSym {
	var tab1 []int64 = core.i64tPutNoGrow(tab, key, val) // !unique
	slot := core.i64tRet0(tab1)
	send(from, EtsI64ReplyOk{Ref: ref})
	if (slot == -2) {
		oldNid := core.i64tNid0(tab1)
		if alTruthy(withTtl) {
			var w1 []int64 = wh.wheelSchedule(w, oldNid, -2, expMs) // !unique
			var tab2 []int64 = core.i64tSetNid0(tab1, wh.wheelRet0(w1)) // !unique
			return i64ShardLoopTtl(tab2, tn, w1)
		} else if (oldNid >= 0) {
			var w1 []int64 = wh.wheelCancel(w, oldNid) // !unique
			var tab2 []int64 = core.i64tSetNid0(tab1, -1) // !unique
			return i64ShardLoopTtl(tab2, tn, w1)
		} else {
			return i64ShardLoopTtl(tab1, tn, w)
		}
	} else if alTruthy(withTtl) {
		oldNid := alVecRef(tn, slot)
		var w1 []int64 = wh.wheelSchedule(w, oldNid, slot, expMs) // !unique
		var tn1 []int32 = i32VecSet(tn, slot, wh.wheelRet0(w1)) // !unique
		return i64ShardLoopTtl(tab1, tn1, w1)
	} else if (alVecRef(tn, slot) >= 0) {
		oldNid := alVecRef(tn, slot)
		var w1 []int64 = wh.wheelCancel(w, oldNid) // !unique
		var tn1 []int32 = i32VecSet(tn, slot, -1) // !unique
		return i64ShardLoopTtl(tab1, tn1, w1)
	} else {
		return i64ShardLoopTtl(tab1, tn, w)
	}
}

// Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlPut(tab []int64, tn []int32, w []int64, key int64, val int64, withTtl bool, expMs int64, from AlPid[EtsI64Reply], ref int64) AlSym {
	hit := core.i64tFindSlot(tab, key)
	hasNid := func() any {
		if (hit == -2) {
			return (core.i64tNid0(tab) >= 0)
		} else if (hit >= 0) {
			return (alVecRef(tn, hit) >= 0)
		} else {
			return nil
		}
	}()
	needsGrow := alAnd(
		(!(key == 0)),
		func() any {
			return alAnd(core.i64tNeedsGrowP(tab), func() any { return (hit == -1) })
		},
	)
	if ((alTruthy(withTtl) && (!alTruthy(hasNid)) && (!alTruthy(wh.wheelCanAllocP(w)))) ||
		(alTruthy(needsGrow) && (!alTruthy(core.i64tCanGrowP(tab))))) {
		send(from, EtsI64ReplyErr{Ref: ref, Reason: alSym("capacity")})
		return i64ShardLoopTtl(tab, tn, w)
	} else if alTruthy(needsGrow) {
		ocap := core.i64tCap(tab)
		var ntab []int64 = core.i64tGrowCopy(tab) // !unique
		ncap := core.i64tCap(ntab)
		var ntn []int32 = core.i64tRemapTnodes(tab, ntab, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
		var nw []int64 = core.i64tRemapWheel(tab, ntab, tn, w, 0, ocap) // !unique
		return i64TtlPutFinish(ntab, ntn, nw, key, val, withTtl, expMs, from, ref)
	} else {
		return i64TtlPutFinish(tab, tn, w, key, val, withTtl, expMs, from, ref)
	}
}

// Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlDel(tab []int64, tn []int32, w []int64, key int64, from AlPid[EtsI64Reply], ref int64) AlSym {
	slot := core.i64tFindSlot(tab, key)
	send(from, EtsI64ReplyOk{Ref: ref})
	if (slot == -1) {
		return i64ShardLoopTtl(tab, tn, w)
	} else if (slot == -2) {
		oldNid := core.i64tNid0(tab)
		if (oldNid >= 0) {
			return i64TtlMaybeShrink(core.i64tDelZero(tab), tn, wh.wheelCancel(w, oldNid))
		} else {
			return i64TtlMaybeShrink(core.i64tDelZero(tab), tn, w)
		}
	} else {
		oldNid := alVecRef(tn, slot)
		var w1 []int64 = func() any { if (oldNid >= 0) { return wh.wheelCancel(w, oldNid) }; return w }() // !unique
		var tn0 []int32 = i32VecSet(tn, slot, -1) // !unique
		var w2 []int64 = core.i64tShiftWheel(tab, tn0, w1, slot) // !unique
		var tn1 []int32 = core.i64tShiftTnodes(tab, tn0, slot) // !unique
		var tab1 []int64 = core.i64tDelSlot(tab, slot) // !unique
		return i64TtlMaybeShrink(tab1, tn1, w2)
	}
}

// Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlIncr(tab []int64, tn []int32, w []int64, key int64, delta int64, from AlPid[EtsI64Reply], ref int64) AlSym {
	curOpt := core.i64tGet(tab, key)
	nxt := core.etsI64CheckedAdd(func() any { if (curOpt == nil) { return 0 }; return curOpt }(), delta)
	needsGrow := alAnd(
		(curOpt == nil),
		func() any {
			return alAnd((!(key == 0)), func() any { return core.i64tNeedsGrowP(tab) })
		},
	)
	if (nxt == nil) {
		send(from, EtsI64ReplyErr{Ref: ref, Reason: alSym("overflow")})
		return i64ShardLoopTtl(tab, tn, w)
	} else if (alTruthy(needsGrow) && (!alTruthy(core.i64tCanGrowP(tab)))) {
		send(from, EtsI64ReplyErr{Ref: ref, Reason: alSym("capacity")})
		return i64ShardLoopTtl(tab, tn, w)
	} else if alTruthy(needsGrow) {
		send(from, EtsI64ReplyInt{Ref: ref, Num: nxt})
		ocap := core.i64tCap(tab)
		var ntab []int64 = core.i64tGrowCopy(tab) // !unique
		ncap := core.i64tCap(ntab)
		var ntn []int32 = core.i64tRemapTnodes(tab, ntab, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
		var nw []int64 = core.i64tRemapWheel(tab, ntab, tn, w, 0, ocap) // !unique
		return i64ShardLoopTtl(core.i64tPutNoGrow(ntab, key, nxt), ntn, nw)
	} else {
		send(from, EtsI64ReplyInt{Ref: ref, Num: nxt})
		return i64ShardLoopTtl(core.i64tPutNoGrow(tab, key, nxt), tn, w)
	}
}

// Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlPutMany(tab []int64, tn []int32, w []int64, ks []int64, vs []int64, i int64, n int64, from AlPid[EtsI64Reply], ref int64) AlSym {
	if (i >= n) {
		send(from, EtsI64ReplyOk{Ref: ref})
		return i64ShardLoopTtl(tab, tn, w)
	} else {
		k := alVecRef(ks, i)
		v := alVecRef(vs, i)
		if ((!(k == 0)) && alTruthy(core.i64tNeedsGrowP(tab)) && (core.i64tFindSlot(tab, k) < 0)) {
			if (!alTruthy(core.i64tCanGrowP(tab))) {
				send(from, EtsI64ReplyErr{Ref: ref, Reason: alSym("capacity")})
				return i64ShardLoopTtl(tab, tn, w)
			} else {
				ocap := core.i64tCap(tab)
				var ntab []int64 = core.i64tGrowCopy(tab) // !unique
				ncap := core.i64tCap(ntab)
				var ntn []int32 = core.i64tRemapTnodes(tab, ntab, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
				var nw []int64 = core.i64tRemapWheel(tab, ntab, tn, w, 0, ocap) // !unique
				return i64TtlPutMany(ntab, ntn, nw, ks, vs, i, n, from, ref)
			}
		} else {
			var tab1 []int64 = core.i64tPutNoGrow(tab, k, v) // !unique
			slot := core.i64tRet0(tab1)
			if ((slot == -2) && (core.i64tNid0(tab1) >= 0)) {
				nid := core.i64tNid0(tab1)
				var w1 []int64 = wh.wheelCancel(w, nid) // !unique
				var tab2 []int64 = core.i64tSetNid0(tab1, -1) // !unique
				return i64TtlPutMany(tab2, tn, w1, ks, vs, alWrap((i + 1)), n, from, ref)
			} else if ((slot >= 0) && (alVecRef(tn, slot) >= 0)) {
				nid := alVecRef(tn, slot)
				var w1 []int64 = wh.wheelCancel(w, nid) // !unique
				var tn1 []int32 = i32VecSet(tn, slot, -1) // !unique
				return i64TtlPutMany(tab1, tn1, w1, ks, vs, alWrap((i + 1)), n, from, ref)
			} else {
				return i64TtlPutMany(tab1, tn, w, ks, vs, alWrap((i + 1)), n, from, ref)
			}
		}
	}
}

// Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent).
// local
// &borrow: tab: &i64-vec, tn: &i32-vec, w: &i64-vec
func i64TtlOf(tab []int64, tn []int32, w []int64, key int64, nowMs int64) int64 {
	slot := core.i64tFindSlot(tab, key)
	if (slot == -1) {
		return -2
	} else {
		nid := func() any { if (slot == -2) { return core.i64tNid0(tab) }; return alVecRef(tn, slot) }()
		if (nid < 0) {
			return -1
		} else {
			rem := alWrap((wh.wheelNodeExp(w, nid) - nowMs))
			if (rem > 0) {
				return rem
			} else {
				return 1
			}
		}
	}
}

// Dispatch one validated packed i64 shard command in TTL mode after due expirations have drained.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64TtlDispatch(tab []int64, tn []int32, w []int64, cmd EtsI64Cmd, nowNs int64, nowMs int64, evicted int64) AlSym {
	__xar_m := cmd
	if __xar_v, ok := __xar_m.(EtsI64CmdPut); ok {
		key := __xar_v.Key
		_ = key
		val := __xar_v.Val
		_ = val
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			return i64ShardLoopTtl(tab, tn, w)
		} else {
			return i64TtlPut(tab, tn, w, key, val, nil, 0, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdPutTtl); ok {
		key := __xar_v.Key
		_ = key
		val := __xar_v.Val
		_ = val
		ttlMs := __xar_v.TtlMs
		_ = ttlMs
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			return i64ShardLoopTtl(tab, tn, w)
		} else if (ttlMs <= 0) {
			return i64TtlDel(tab, tn, w, key, from, ref_2)
		} else {
			nms := func() any { if (nowNs > 0) { return nowMs }; return alWrap(alDiv(sysTimeNs(), 1000000)) }()
			var w1 []int64 = wh.wheelAdvance(w, nms) // !unique
			wcur := wh.wheelCur(w1)
			effMs := func() any { if (nms < wcur) { return wcur }; return nms }()
			return i64TtlPut(tab, tn, w1, key, val, true, i64CalcExp(effMs, ttlMs), from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdGet); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyVal{Ref: ref_2, Val: core.i64tGet(tab, key)})
		}
		return i64ShardLoopTtl(tab, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdHas); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyBool{Ref: ref_2, Flag: core.i64tHas(tab, key)})
		}
		return i64ShardLoopTtl(tab, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdDel); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			return i64ShardLoopTtl(tab, tn, w)
		} else {
			return i64TtlDel(tab, tn, w, key, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdTtl); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			nms := func() any { if (nowNs > 0) { return nowMs }; return alWrap(alDiv(sysTimeNs(), 1000000)) }()
			send(from, EtsI64ReplyInt{Ref: ref_2, Num: i64TtlOf(tab, tn, w, key, nms)})
		}
		return i64ShardLoopTtl(tab, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdIncr); ok {
		key := __xar_v.Key
		_ = key
		delta := __xar_v.Delta
		_ = delta
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			return i64ShardLoopTtl(tab, tn, w)
		} else {
			return i64TtlIncr(tab, tn, w, key, delta, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdSize); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyInt{Ref: ref_2, Num: core.i64tSize(tab)})
		}
		return i64ShardLoopTtl(tab, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdExpireNow); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsI64ReplyInt{Ref: ref_2, Num: evicted})
		}
		return i64ShardLoopTtl(tab, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdPutMany); ok {
		ks := __xar_v.Ks
		_ = ks
		vs := __xar_v.Vs
		_ = vs
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			return i64ShardLoopTtl(tab, tn, w)
		} else {
			return i64TtlPutMany(tab, tn, w, ks, vs, 0, alLen(ks), from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsI64CmdGetMany); ok {
		ks := __xar_v.Ks
		_ = ks
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(i64ExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			kn := alLen(ks)
			hits := i64CountHits(tab, ks, 0, kn, 0)
			fks := i64FillFkeys(tab, ks, 0, kn, i64VecMake(hits, 0), 0)
			fvs := i64FillFvals(tab, fks, 0, hits, i64VecMake(hits, 0))
			send(from, EtsI64ReplyMany{Ref: ref_2, Ks: fks, Vs: fvs})
		}
		return i64ShardLoopTtl(tab, tn, w)
	}
	return i64ShardLoopTtl(tab, tn, w)
}

// TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
// local
// !caps: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
func i64ShardLoopTtl(tab []int64, tn []int32, w []int64) AlSym {
	__xar_msg := alRecv() // recv-match
	if _, ok := __xar_msg.(EtsI64CmdStop); ok {
		return alSym("stopped")
	}
	cmd := __xar_msg
	_ = cmd
	if (wh.wheelLive(w) > 0) {
		nowNs := sysTimeNs()
		nowMs := alWrap(alDiv(nowNs, 1000000))
		var w1 []int64 = wh.wheelAdvance(w, nowMs) // !unique
		if (wh.wheelExpCnt(w1) > 0) {
			return i64TtlDrain(tab, tn, w1, cmd, nowNs, nowMs, 0)
		} else {
			return i64TtlDispatch(tab, tn, w1, cmd, nowNs, nowMs, 0)
		}
	} else {
		return i64TtlDispatch(tab, tn, w, cmd, 0, 0, 0)
	}
}

// Spawn keyed packed i64 shard actors into a flat vector.
// local
// !caps: (!io !actors)
// !unique: sv: (!vec (pid etsi64cmd))
func i64SpawnShards(i int64, n int64, cap_2 int64, sseed int64, sv []AlPid[EtsI64Cmd]) []AlPid[EtsI64Cmd] {
	if (i >= n) {
		return sv
	} else {
		var p AlPid[EtsI64Cmd] = spawn(
			func() any {
				return i64ShardLoopFast(core.i64tNewSeeded(cap_2, sseed))
			},
			nil,
		)
		return i64SpawnShards(alWrap((i + 1)), n, cap_2, sseed, vecSet(sv, i, p))
	}
}

// Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
// !caps: (!io !actors)
func etsI64NewCap(nShards int64, initShardCap int64) EtsI64Table {
	n := func() any { if (nShards < 1) { return 1 }; return nShards }()
	cap_2 := core.etsPow2Cap(initShardCap, 8388608)
	seed := i64FreshSeed()
	sseed := core.splitmix61Seeded(seed, 712545724962285505)
	var p0 AlPid[EtsI64Cmd] = spawn(
		func() any {
			return i64ShardLoopFast(core.i64tNewSeeded(cap_2, sseed))
		},
		nil,
	)
	sv := i64SpawnShards(1, n, cap_2, sseed, vecMake(n, p0))
	return makeEtsi64table(sv, n, seed)
}

// Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
// !caps: (!io !actors)
func etsI64New(nShards int64) EtsI64Table {
	return etsI64NewCap(nShards, 16)
}

// Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange.
// local
func i64ShardFor(tbl EtsI64Table, key int64) AlPid[EtsI64Cmd] {
	return alVecRef(etsi64tableShards(tbl), core.etsShardIdxI64Seeded(key, etsi64tableNShards(tbl), etsi64tableSeed(tbl)))
}

// Clamp one liveness-probe receive slice against remaining deadline ms.
// local
func i64SliceMs(rem int64, slice int64) int64 {
	if (rem <= 0) {
		return 0
	} else if (rem < slice) {
		return rem
	} else {
		return slice
	}
}

// Await EtsI64ReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// !caps: (!io !actors)
func i64AwaitOk(sh AlPid[EtsI64Cmd], ref int64, dl int64, slice int64, waitMs int64) bool {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := i64BatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return i64AwaitOk(sh, ref, dl, ns, i64SliceMs(rem, ns))
			} else {
				return i64AwaitOk(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return true
			} else {
				return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitOk(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// !caps: (!io !actors)
func i64AwaitVal(sh AlPid[EtsI64Cmd], ref int64, dl int64, slice int64, waitMs int64) *int64 {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := i64BatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return i64AwaitVal(sh, ref, dl, ns, i64SliceMs(rem, ns))
			} else {
				return i64AwaitVal(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			val := __xar_v.Val
			_ = val
			if (r2 == ref) {
				return val
			} else {
				return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitVal(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// !caps: (!io !actors)
func i64AwaitBool(sh AlPid[EtsI64Cmd], ref int64, dl int64, slice int64, waitMs int64) bool {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := i64BatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return i64AwaitBool(sh, ref, dl, ns, i64SliceMs(rem, ns))
			} else {
				return i64AwaitBool(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			flag := __xar_v.Flag
			_ = flag
			if (r2 == ref) {
				return flag
			} else {
				return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitBool(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
// local
// !caps: (!io !actors)
func i64AwaitInt(sh AlPid[EtsI64Cmd], ref int64, dl int64, slice int64, waitMs int64) *int64 {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := i64BatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return i64AwaitInt(sh, ref, dl, ns, i64SliceMs(rem, ns))
			} else {
				return i64AwaitInt(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			num := __xar_v.Num
			_ = num
			if (r2 == ref) {
				return num
			} else {
				return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return i64AwaitInt(sh, ref, dl, slice, i64SliceMs(i64BatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Insert or update a persistent i64 key-value pair (cancels any prior TTL).
// !caps: (!io !actors)
func etsI64Put(tbl EtsI64Table, key int64, val int64) bool {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return nil
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		send(sh, EtsI64CmdPut{Key: key, Val: val, ReplyTo: me, Ref: ref_2, Deadline: dl})
		return i64AwaitOk(sh, ref_2, dl, 25, 25)
	}
}

// Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
// !caps: (!io !actors)
func etsI64PutTtl(tbl EtsI64Table, key int64, val int64, ttlMs int64) bool {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return nil
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		send(
			sh,
			EtsI64CmdPutTtl{Key: key, Val: val, TtlMs: ttlMs, ReplyTo: me, Ref: ref_2, Deadline: dl},
		)
		return i64AwaitOk(sh, ref_2, dl, 25, 25)
	}
}

// Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
// !caps: (!io !actors)
func etsI64Get(tbl EtsI64Table, key int64) *int64 {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return nil
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		send(sh, EtsI64CmdGet{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
		return i64AwaitVal(sh, ref_2, dl, 25, 25)
	}
}

// Check whether a live i64 key exists in the packed table.
// !caps: (!io !actors)
func etsI64Has(tbl EtsI64Table, key int64) bool {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return nil
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		send(sh, EtsI64CmdHas{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
		return i64AwaitBool(sh, ref_2, dl, 25, 25)
	}
}

// Delete an i64 key via backward-shift deletion.
// !caps: (!io !actors)
func etsI64Del(tbl EtsI64Table, key int64) bool {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return nil
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		send(sh, EtsI64CmdDel{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
		return i64AwaitOk(sh, ref_2, dl, 25, 25)
	}
}

// Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
// !caps: (!io !actors)
func etsI64Ttl(tbl EtsI64Table, key int64) int64 {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return -2
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		_s := send(sh, EtsI64CmdTtl{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
		res := i64AwaitInt(sh, ref_2, dl, 25, 25)
		if (res == nil) {
			return -2
		} else {
			return res
		}
	}
}

// Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
// !caps: (!io !actors)
func etsI64Incr(tbl EtsI64Table, key int64, delta int64) *int64 {
	sh := i64ShardFor(tbl, key)
	if (!alTruthy(__acr_rt_pid_alive(sh))) {
		return nil
	} else {
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		send(sh, EtsI64CmdIncr{Key: key, Delta: delta, ReplyTo: me, Ref: ref_2, Deadline: dl})
		return i64AwaitInt(sh, ref_2, dl, 25, 25)
	}
}

// Compute keyed shard index for each key in O(N) into sids[i].
// local
// !unique: sids: !i32-vec
func i64AssignSids(ks []int64, i int64, n int64, ns int64, seed int64, sids []int32) []int32 {
	if (i >= n) {
		return sids
	} else {
		return i64AssignSids(
			ks,
			alWrap((i + 1)),
			n,
			ns,
			seed,
			i32VecSet(sids, i, core.etsShardIdxI64Seeded(alVecRef(ks, i), ns, seed)),
		)
	}
}

// Tally per-shard counts from precomputed sids in O(N).
// local
// !unique: cnts: !i32-vec
func i64TallySids(sids []int32, i int64, n int64, cnts []int32) []int32 {
	if (i >= n) {
		return cnts
	} else {
		s := alVecRef(sids, i)
		c := alVecRef(cnts, s)
		return i64TallySids(sids, alWrap((i + 1)), n, i32VecSet(cnts, s, alWrap((c + 1))))
	}
}

// Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns).
// local
// !unique: offs: !i32-vec
func i64PrefixSums(cnts []int32, i int64, ns int64, acc int64, offs []int32) []int32 {
	if (i >= ns) {
		return i32VecSet(offs, ns, acc)
	} else {
		return i64PrefixSums(
			cnts,
			alWrap((i + 1)),
			ns,
			alWrap((acc + alVecRef(cnts, i))),
			i32VecSet(offs, i, acc),
		)
	}
}

// Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order.
// local
// !unique: cur: !i32-vec, pos: !i32-vec
func i64PlanPos(sids []int32, i int64, n int64, cur []int32, pos []int32) []int32 {
	if (i >= n) {
		return pos
	} else {
		s := alVecRef(sids, i)
		p := alVecRef(cur, s)
		return i64PlanPos(sids, alWrap((i + 1)), n, i32VecSet(cur, s, alWrap((p + 1))), i32VecSet(pos, i, p))
	}
}

// Scatter src i64-vec into dst according to precomputed destination positions pos in O(N).
// local
// !unique: dst: !i64-vec
func i64ScatterVec(src []int64, pos []int32, i int64, n int64, dst []int64) []int64 {
	if (i >= n) {
		return dst
	} else {
		return i64ScatterVec(src, pos, alWrap((i + 1)), n, i64VecSet(dst, alVecRef(pos, i), alVecRef(src, i)))
	}
}

// Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps.
// local
// !caps: !actors
func i64SendPutRange(sh AlPid[EtsI64Cmd], pks []int64, pvs []int64, lo int64, hi int64, me AlPid[EtsI64Reply], ref int64, dl int64, sent int64) int64 {
	if (lo >= hi) {
		return sent
	} else {
		end := func() any { if (alWrap((hi - lo)) > 65536) { return alWrap((lo + 65536)) }; return hi }()
		send(
			sh,
			EtsI64CmdPutMany{Ks: alVecSub(pks, lo, end), Vs: alVecSub(pvs, lo, end), ReplyTo: me, Ref: ref, Deadline: dl},
		)
		return i64SendPutRange(sh, pks, pvs, end, hi, me, ref, dl, alWrap((sent + 1)))
	}
}

// Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead.
// local
// !caps: !actors
func i64SendPutSlices(svec []AlPid[EtsI64Cmd], pks []int64, pvs []int64, offs []int32, sid int64, ns int64, me AlPid[EtsI64Reply], ref int64, dl int64, sent int64) int64 {
	if (sid >= ns) {
		return sent
	} else {
		lo := alVecRef(offs, sid)
		hi := alVecRef(offs, alWrap((sid + 1)))
		if (lo >= hi) {
			return i64SendPutSlices(svec, pks, pvs, offs, alWrap((sid + 1)), ns, me, ref, dl, sent)
		} else {
			sh := alVecRef(svec, sid)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return -1
			} else {
				s1 := i64SendPutRange(sh, pks, pvs, lo, hi, me, ref, dl, sent)
				return i64SendPutSlices(svec, pks, pvs, offs, alWrap((sid + 1)), ns, me, ref, dl, s1)
			}
		}
	}
}

// Await n EtsI64ReplyOk acknowledgements from a batch put.
// local
// !caps: (!io !actors)
func i64AwaitWrites(n int64, ref int64, dl int64) bool {
	if (n <= 0) {
		return true
	} else {
		__xar_msg := alRecvTimeout(i64BatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return i64AwaitWrites(alWrap((n - 1)), ref, dl)
				} else {
					return i64AwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitWrites(n, ref, dl)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes.
// !caps: (!io !actors)
func etsI64PutMany(tbl EtsI64Table, keys []int64, vals []int64) bool {
	n := alLen(keys)
	if (!(n == alLen(vals))) {
		return nil
	} else if (n == 0) {
		return true
	} else {
		ns := etsi64tableNShards(tbl)
		svec := etsi64tableShards(tbl)
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		if (ns == 1) {
			sh := alVecRef(svec, 0)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return nil
			} else {
				sent := func() any {
					if (n <= 65536) {
						send(sh, EtsI64CmdPutMany{Ks: keys, Vs: vals, ReplyTo: me, Ref: ref_2, Deadline: dl})
						return 1
					} else {
						return i64SendPutRange(sh, keys, vals, 0, n, me, ref_2, dl, 0)
					}
				}()
				return i64AwaitWrites(sent, ref_2, dl)
			}
		} else {
			sids := i64AssignSids(keys, 0, n, ns, etsi64tableSeed(tbl), i32VecMake(n, 0))
			cnts := i64TallySids(sids, 0, n, i32VecMake(ns, 0))
			offs := i64PrefixSums(cnts, 0, ns, 0, i32VecMake(alWrap((ns + 1)), 0))
			pos := i64PlanPos(sids, 0, n, alVecSub(offs, 0, ns), i32VecMake(n, 0))
			pks := i64ScatterVec(keys, pos, 0, n, i64VecMake(n, 0))
			pvs := i64ScatterVec(vals, pos, 0, n, i64VecMake(n, 0))
			sent := i64SendPutSlices(svec, pks, pvs, offs, 0, ns, me, ref_2, dl, 0)
			if (sent < 0) {
				return nil
			} else {
				return i64AwaitWrites(sent, ref_2, dl)
			}
		}
	}
}

// Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps.
// local
// !caps: !actors
func i64SendGetRange(sh AlPid[EtsI64Cmd], pks []int64, lo int64, hi int64, me AlPid[EtsI64Reply], ref int64, dl int64, sent int64) int64 {
	if (lo >= hi) {
		return sent
	} else {
		end := func() any { if (alWrap((hi - lo)) > 65536) { return alWrap((lo + 65536)) }; return hi }()
		send(sh, EtsI64CmdGetMany{Ks: alVecSub(pks, lo, end), ReplyTo: me, Ref: ref, Deadline: dl})
		return i64SendGetRange(sh, pks, end, hi, me, ref, dl, alWrap((sent + 1)))
	}
}

// Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead.
// local
// !caps: !actors
func i64SendGetSlices(svec []AlPid[EtsI64Cmd], pks []int64, offs []int32, sid int64, ns int64, me AlPid[EtsI64Reply], ref int64, dl int64, sent int64) int64 {
	if (sid >= ns) {
		return sent
	} else {
		lo := alVecRef(offs, sid)
		hi := alVecRef(offs, alWrap((sid + 1)))
		if (lo >= hi) {
			return i64SendGetSlices(svec, pks, offs, alWrap((sid + 1)), ns, me, ref, dl, sent)
		} else {
			sh := alVecRef(svec, sid)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return -1
			} else {
				s1 := i64SendGetRange(sh, pks, lo, hi, me, ref, dl, sent)
				return i64SendGetSlices(svec, pks, offs, alWrap((sid + 1)), ns, me, ref, dl, s1)
			}
		}
	}
}

// Copy all lanes of src into dst starting at off.
// local
// !unique: dst: !i64-vec, -> !i64-vec
func i64Blit(src []int64, i int64, n int64, dst []int64, off int64) []int64 {
	if (i >= n) {
		return dst
	} else {
		return i64Blit(src, alWrap((i + 1)), n, i64VecSet(dst, alWrap((off + i)), alVecRef(src, i)), off)
	}
}

// Concatenate a list of packed i64-vec chunks into one flat i64-vec.
// local
// !unique: dst: !i64-vec
func i64ConcatChunks(chunks [][]int64, dst []int64, off int64) []int64 {
	if (chunks == nil) {
		return dst
	} else {
		c := alHead(chunks)
		cn := alLen(c)
		return i64ConcatChunks(alTail(chunks), i64Blit(c, 0, cn, dst, off), alWrap((off + cn)))
	}
}

// Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals).
// local
// !caps: (!io !actors)
func i64AwaitReads(n int64, ref int64, dl int64, kcs [][]int64, vcs [][]int64, tot int64) *struct{ Head []int64; Tail []int64 } {
	if (n <= 0) {
		return alCons(i64ConcatChunks(kcs, i64VecMake(tot, 0), 0), i64ConcatChunks(vcs, i64VecMake(tot, 0), 0))
	} else {
		__xar_msg := alRecvTimeout(i64BatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				fks := __xar_v.Ks
				_ = fks
				fvs := __xar_v.Vs
				_ = fvs
				if (r2 == ref) {
					return i64AwaitReads(
						alWrap((n - 1)),
						ref,
						dl,
						alCons(fks, kcs),
						alCons(fvs, vcs),
						alWrap((tot + alLen(fks))),
					)
				} else {
					return i64AwaitReads(n, ref, dl, kcs, vcs, tot)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitReads(n, ref, dl, kcs, vcs, tot)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitReads(n, ref, dl, kcs, vcs, tot)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitReads(n, ref, dl, kcs, vcs, tot)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitReads(n, ref, dl, kcs, vcs, tot)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return i64AwaitReads(n, ref, dl, kcs, vcs, tot)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals).
// !caps: (!io !actors)
func etsI64GetMany(tbl EtsI64Table, keys []int64) *struct{ Head []int64; Tail []int64 } {
	n := alLen(keys)
	if (n == 0) {
		return alCons(i64VecMake(0, 0), i64VecMake(0, 0))
	} else {
		ns := etsi64tableNShards(tbl)
		svec := etsi64tableShards(tbl)
		var me AlPid[EtsI64Reply] = self()
		ref_2 := i64FreshRef()
		dl := i64Deadline()
		if (ns == 1) {
			sh := alVecRef(svec, 0)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return nil
			} else {
				sent := func() any {
					if (n <= 65536) {
						send(sh, EtsI64CmdGetMany{Ks: keys, ReplyTo: me, Ref: ref_2, Deadline: dl})
						return 1
					} else {
						return i64SendGetRange(sh, keys, 0, n, me, ref_2, dl, 0)
					}
				}()
				return i64AwaitReads(sent, ref_2, dl, nil, nil, 0)
			}
		} else {
			sids := i64AssignSids(keys, 0, n, ns, etsi64tableSeed(tbl), i32VecMake(n, 0))
			cnts := i64TallySids(sids, 0, n, i32VecMake(ns, 0))
			offs := i64PrefixSums(cnts, 0, ns, 0, i32VecMake(alWrap((ns + 1)), 0))
			pos := i64PlanPos(sids, 0, n, alVecSub(offs, 0, ns), i32VecMake(n, 0))
			pks := i64ScatterVec(keys, pos, 0, n, i64VecMake(n, 0))
			sent := i64SendGetSlices(svec, pks, offs, 0, ns, me, ref_2, dl, 0)
			if (sent < 0) {
				return nil
			} else {
				return i64AwaitReads(sent, ref_2, dl, nil, nil, 0)
			}
		}
	}
}

// Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards.
// local
// !caps: !actors
func i64FanoutInt(svec []AlPid[EtsI64Cmd], i int64, n int64, kind int64, me AlPid[EtsI64Reply], ref int64, dl int64, sent int64) int64 {
	if (i >= n) {
		return sent
	} else {
		sh := alVecRef(svec, i)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return i64FanoutInt(svec, alWrap((i + 1)), n, kind, me, ref, dl, sent)
		} else {
			send(
				sh,
				func() any { if (kind == 0) { return EtsI64CmdSize{ReplyTo: me, Ref: ref, Deadline: dl} }; return EtsI64CmdExpireNow{ReplyTo: me, Ref: ref, Deadline: dl} }(),
			)
			return i64FanoutInt(svec, alWrap((i + 1)), n, kind, me, ref, dl, alWrap((sent + 1)))
		}
	}
}

// Collect and sum n EtsI64ReplyInt responses.
// local
// !caps: (!io !actors)
func i64AwaitSum(n int64, ref int64, dl int64, acc int64) int64 {
	if (n <= 0) {
		return acc
	} else {
		__xar_msg := alRecvTimeout(i64BatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return acc
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsI64ReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				val := __xar_v.Num
				_ = val
				if (r2 == ref) {
					return i64AwaitSum(alWrap((n - 1)), ref, dl, alWrap((acc + val)))
				} else {
					return i64AwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return i64AwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return i64AwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return i64AwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return i64AwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsI64ReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return i64AwaitSum(n, ref, dl, acc)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out.
// !caps: (!io !actors)
func etsI64Size(tbl EtsI64Table) int64 {
	var me AlPid[EtsI64Reply] = self()
	ref_2 := i64FreshRef()
	dl := i64Deadline()
	sent := i64FanoutInt(etsi64tableShards(tbl), 0, etsi64tableNShards(tbl), 0, me, ref_2, dl, 0)
	if (sent <= 0) {
		return 0
	} else {
		return i64AwaitSum(sent, ref_2, dl, 0)
	}
}

// Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
// !caps: (!io !actors)
func etsI64ExpireNow(tbl EtsI64Table) int64 {
	var me AlPid[EtsI64Reply] = self()
	ref_2 := i64FreshRef()
	dl := i64Deadline()
	sent := i64FanoutInt(etsi64tableShards(tbl), 0, etsi64tableNShards(tbl), 1, me, ref_2, dl, 0)
	if (sent <= 0) {
		return 0
	} else {
		return i64AwaitSum(sent, ref_2, dl, 0)
	}
}

// Send stop signal to each packed i64 shard actor.
// local
// !caps: !actors
func i64StopVec(svec []AlPid[EtsI64Cmd], i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		send(alVecRef(svec, i), EtsI64CmdStop{})
		return i64StopVec(svec, alWrap((i + 1)), n)
	}
}

// Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
// !caps: !actors
func etsI64DeleteTable(tbl EtsI64Table) bool {
	return i64StopVec(etsi64tableShards(tbl), 0, etsi64tableNShards(tbl))
}

// Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
// !caps: (!io !actors)
func i64SelfCheckStale() bool {
	var meI AlPid[EtsI64Reply] = self()
	var meT AlPid[AlSym] = self()
	it := etsI64New(2)
	etsI64Put(it, 7, 777)
	send(meT, alSym("keep-i64"))
	send(meI, EtsI64ReplyVal{Ref: 3, Val: 999})
	g := alEqual(etsI64Get(it, 7), 777)
	kept := func() any {
		__xar_msg := alRecvTimeout(500) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (__xar_m == alSym("keep-i64")) {
				return true
			}
			return nil
		}
	}()
	etsI64DeleteTable(it)
	return (alTruthy(g) && alTruthy(kept))
}

