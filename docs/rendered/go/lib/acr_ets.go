// [Alien pure view (go) | 93 fns, 3 structs | 79 effectful]
// effects: spawn=2
package acr_ets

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

// module acr_ets

// export: etstable, etsshardcmd, etsshardreply, ets-new, ets-new-cap, ets-put, ets-put-ttl, ets-get, ets-has, ets-del, ets-ttl, ets-expire-now, ets-update-counter, ets-get-many, ets-put-many, ets-size, ets-keys, ets-delete-table, etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, ets-self-check-stale

// import acr_ref as ref

// import acr_ets_core as core

// import acr_ets_wheel as wh

// import acr_ets_i64 as i64m

// Re-exported packed i64->i64 ETS table types.
type EtsI64Table = i64m.Etsi64table

type EtsI64Cmd = i64m.Etsi64cmd

type EtsI64Reply = i64m.Etsi64reply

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
func etsFreshRef() int64 {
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
func etsSeedMap(i int64, m map[int64]int64) map[int64]int64 {
	if (i >= 32) {
		return m
	} else {
		return etsSeedMap(alWrap((i + 1)), alPut(m, i, i))
	}
}

// Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
// local
// !caps: (!io !actors)
func etsFreshSeed() int64 {
	perm := alMapFold(func(acc int64, k int64, _v int64) int64 {
		return (alWrap((alWrap((acc * 1105712113983612345)) + alWrap((k + 31)))) & 1152921504606846975)
	}, 17, etsSeedMap(0, map[any]any{}))
	d := sha256(alCat(bytesU64(perm), bytesU64(sysTimeNs()), bytesU64(etsFreshRef())))
	s := ((bytesU56At(d, 0) | alWrap(alShl((alAt(d, 7) & 15), 56))) & 1152921504606846975)
	if (s == 0) {
		return 712545724962285505
	} else {
		return s
	}
}

// Reply messages sent from a string ETS shard actor back to the calling actor.
type EtsShardReply interface {
	isEtsShardReply()
}

type EtsReplyOk struct {
	Ref int64
}

func (EtsReplyOk) isEtsShardReply() {}

type EtsReplyVal struct {
	Ref int64
	Val *string
}

func (EtsReplyVal) isEtsShardReply() {}

type EtsReplyBool struct {
	Ref int64
	Flag bool
}

func (EtsReplyBool) isEtsShardReply() {}

type EtsReplyInt struct {
	Ref int64
	Num int64
}

func (EtsReplyInt) isEtsShardReply() {}

type EtsReplyKeys struct {
	Ref int64
	Ks []string
}

func (EtsReplyKeys) isEtsShardReply() {}

type EtsReplyMany struct {
	Ref int64
	Entries []struct{ Head string; Tail string }
}

func (EtsReplyMany) isEtsShardReply() {}

type EtsReplyErr struct {
	Ref int64
	Reason AlSym
}

func (EtsReplyErr) isEtsShardReply() {}

// Command messages accepted by each string ETS shard actor.
type EtsShardCmd interface {
	isEtsShardCmd()
}

type EtsCmdPut struct {
	Key string
	Val string
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdPut) isEtsShardCmd() {}

type EtsCmdPutTtl struct {
	Key string
	Val string
	TtlMs int64
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdPutTtl) isEtsShardCmd() {}

type EtsCmdGet struct {
	Key string
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdGet) isEtsShardCmd() {}

type EtsCmdHas struct {
	Key string
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdHas) isEtsShardCmd() {}

type EtsCmdDel struct {
	Key string
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdDel) isEtsShardCmd() {}

type EtsCmdTtl struct {
	Key string
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdTtl) isEtsShardCmd() {}

type EtsCmdExpireNow struct {
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdExpireNow) isEtsShardCmd() {}

type EtsCmdUpdateCounter struct {
	Key string
	Delta int64
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdUpdateCounter) isEtsShardCmd() {}

type EtsCmdGetMany struct {
	Keys []string
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdGetMany) isEtsShardCmd() {}

type EtsCmdPutMany struct {
	Entries []struct{ Head string; Tail string }
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdPutMany) isEtsShardCmd() {}

type EtsCmdSize struct {
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdSize) isEtsShardCmd() {}

type EtsCmdKeys struct {
	ReplyTo AlPid[EtsShardReply]
	Ref int64
	Deadline int64
}

func (EtsCmdKeys) isEtsShardCmd() {}

type EtsCmdStop struct{}

func (EtsCmdStop) isEtsShardCmd() {}

// Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed.
type EtsTable struct {
	Shards []AlPid[EtsShardCmd]
	NShards int64
	ShardVec []AlPid[EtsShardCmd]
	Seed int64
}

func makeEtstable(shards []AlPid[EtsShardCmd], nShards int64, shardVec []AlPid[EtsShardCmd], seed int64) EtsTable {
	return EtsTable{Shards: shards, NShards: nShards, ShardVec: shardVec, Seed: seed}
}

// Milliseconds a request may wait in a shard queue before it is dropped unapplied.
// local
func etsTimeoutMs() int64 {
	return 10000
}

// Absolute deadline for a new request in nanoseconds.
// local
// !caps: !io
func etsDeadline() int64 {
	return alWrap((sysTimeNs() + alWrap((etsTimeoutMs() * 1000000))))
}

// Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
// local
func etsWaitMs() int64 {
	return alWrap((etsTimeoutMs() + 2000))
}

// Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
// local
// !caps: !io
func etsBatchWait(deadline int64) int64 {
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
func etsExpiredP(deadline int64) bool {
	return ((deadline > 0) && (sysTimeNs() > deadline))
}

// Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
// local
// !caps: !io
func etsExpiredWithP(deadline int64, nowNs int64) bool {
	if (deadline <= 0) {
		return nil
	} else {
		tNs := func() any { if (nowNs > 0) { return nowNs }; return sysTimeNs() }()
		return (tNs > deadline)
	}
}

// Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
// local
func etsCalcExp(nowMs int64, ttlMs int64) int64 {
	mx := core.etsFxMax()
	if (ttlMs > alWrap((mx - nowMs))) {
		return mx
	} else {
		return alWrap((nowMs + ttlMs))
	}
}

// Compute the shard-seeded 31-bit non-zero hash tag for key.
// local
// &borrow: meta: &i64-vec
func strHash(meta []int64, key string) int64 {
	return core.hashStr31(core.hashStr60Seeded(key, core.strtSeed(meta)))
}

// Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input).
// local
func etsValidKeysP(xs []string) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!stringp(alHead(xs))) {
		return nil
	} else {
		tl := alTail(xs)
		if (tl == nil) {
			return true
		} else if pairp(tl) {
			return etsValidKeysP(tl)
		} else {
			return nil
		}
	}
}

// Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input).
// local
func etsValidEntriesP(xs []struct{ Head string; Tail string }) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		e := alHead(xs)
		if (!(pairp(e) && stringp(alHead(e)) && stringp(alTail(e)))) {
			return nil
		} else {
			tl := alTail(xs)
			if (tl == nil) {
				return true
			} else if pairp(tl) {
				return etsValidEntriesP(tl)
			} else {
				return nil
			}
		}
	}
}

// Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastShrinkCore(meta []int64, slab []uint8, bigs []string, bfree []int32) AlSym {
	var m1 []int64 = func() any { if alTruthy(core.strtShouldShrinkMetaP(meta)) { return core.strtMetaResizeCopy(meta, core.strtShrinkMetaTarget(meta)) }; return meta }() // !unique
	if alTruthy(core.strtShouldShrinkSlabP(m1, slab)) {
		var ns []uint8 = core.strtShrinkSlab(m1, slab) // !unique
		var m2 []int64 = core.strtCompactMeta(m1, slab) // !unique
		return etsShardLoopFast(m2, ns, bigs, bfree)
	} else {
		return etsShardLoopFast(m1, slab, bigs, bfree)
	}
}

// Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastMaybeShrink(meta []int64, slab []uint8, bigs []string, bfree []int32) AlSym {
	if alTruthy(core.strtShouldResetBigsP(meta, bigs)) {
		return strFastShrinkCore(core.strtMetaResetBigs(meta), slab, vecMake(0, ""), i32VecMake(0, 0))
	} else {
		return strFastShrinkCore(meta, slab, bigs, bfree)
	}
}

// Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastWriteInline(meta []int64, slab []uint8, bigs []string, bfree []int32, s int64, key string, val string, h31 int64, oldBytes int64, isNew bool) AlSym {
	kl := alLen(key)
	vl := alLen(val)
	need := core.strtEntryNeed(kl, vl)
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabEntry(slab, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew) // !unique
		return strFastMaybeShrink(m1, s1, bigs, bfree)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(m0, s, h31, kl, vl, u, need, oldBytes, isNew) // !unique
		return strFastMaybeShrink(m1, s1, bigs, bfree)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew) // !unique
		return strFastMaybeShrink(m1, s1, bigs, bfree)
	}
}

// Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastWriteSideSlab(meta []int64, slab []uint8, bigs []string, bfree []int32, s int64, key string, vid int64, h31 int64, oldBytes int64, isNew bool) AlSym {
	kl := alLen(key)
	need := core.strtEntryNeed(kl, core.strtSideThresh())
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabSideEntry(slab, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew) // !unique
		return etsShardLoopFast(m1, s1, bigs, bfree)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(m0, s, h31, kl, u, need, oldBytes, isNew) // !unique
		return etsShardLoopFast(m1, s1, bigs, bfree)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew) // !unique
		return etsShardLoopFast(m1, s1, bigs, bfree)
	}
}

// Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastWriteSide(meta []int64, slab []uint8, bigs []string, bfree []int32, s int64, key string, val string, h31 int64, oldBytes int64, isNew bool) AlSym {
	bfl := core.strtBfreeLen(meta)
	if (bfl > 0) {
		vid := alVecRef(bfree, alWrap((bfl - 1)))
		var b1 []string = vecSet(bigs, vid, val) // !unique
		var m0 []int64 = core.strtMetaAllocBig(meta, true) // !unique
		return strFastWriteSideSlab(m0, slab, b1, bfree, s, key, vid, h31, oldBytes, isNew)
	} else {
		vid := core.strtBigLen(meta)
		bcap := alLen(bigs)
		if (vid < bcap) {
			var b1 []string = vecSet(bigs, vid, val) // !unique
			var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
			return strFastWriteSideSlab(m0, slab, b1, bfree, s, key, vid, h31, oldBytes, isNew)
		} else {
			var nb []string = core.strtGrowBigs(bigs) // !unique
			ncap := alLen(nb)
			var nbf []int32 = core.strtGrowBfree(bfree, 0, ncap) // !unique
			var b1 []string = vecSet(nb, vid, val) // !unique
			var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
			return strFastWriteSideSlab(m0, slab, b1, nbf, s, key, vid, h31, oldBytes, isNew)
		}
	}
}

// Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastPut(meta []int64, slab []uint8, bigs []string, bfree []int32, key string, val string, from AlPid[EtsShardReply], ref int64) AlSym {
	h31 := strHash(meta, key)
	r := core.strtFindSlot(meta, slab, key, h31)
	kl := alLen(key)
	vl := alLen(val)
	isBig := (vl >= core.strtSideThresh())
	oldVid := func() any { if (r >= 0) { return core.strtSlotSideVid(meta, slab, r) }; return -1 }()
	if ((oldVid >= 0) && alTruthy(isBig)) {
		send(from, EtsReplyOk{Ref: ref})
		return etsShardLoopFast(meta, slab, vecSet(bigs, oldVid, val), bfree)
	} else if ((r >= 0) && alTruthy(core.strtSlotInplaceOkP(meta, r, vl))) {
		send(from, EtsReplyOk{Ref: ref})
		var s1 []uint8 = core.strtWriteSlabValInplace(meta, slab, r, val) // !unique
		var m1 []int64 = core.strtMetaUpdateInplace(meta, r, h31, vl) // !unique
		return etsShardLoopFast(m1, s1, bigs, bfree)
	} else if (((r < 0) && alTruthy(core.strtNeedsGrowP(meta)) && (!alTruthy(core.strtCanGrowMetaP(meta)))) ||
		(alTruthy(isBig) && (!alTruthy(core.strtCanAllocBigP(meta)))) ||
		(!(alTruthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl)))))) {
		send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
		return etsShardLoopFast(meta, slab, bigs, bfree)
	} else if (oldVid >= 0) {
		send(from, EtsReplyOk{Ref: ref})
		ob := core.strtSlotEntryBytes(meta, slab, r)
		bfl := core.strtBfreeLen(meta)
		var b1 []string = vecSet(bigs, oldVid, "") // !unique
		var bf1 []int32 = i32VecSet(bfree, bfl, oldVid) // !unique
		var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
		return strFastWriteInline(m0, slab, b1, bf1, r, key, val, h31, ob, nil)
	} else if (r >= 0) {
		send(from, EtsReplyOk{Ref: ref})
		ob := core.strtSlotEntryBytes(meta, slab, r)
		if alTruthy(isBig) {
			return strFastWriteSide(meta, slab, bigs, bfree, r, key, val, h31, ob, nil)
		} else {
			return strFastWriteInline(meta, slab, bigs, bfree, r, key, val, h31, ob, nil)
		}
	} else if alTruthy(core.strtNeedsGrowP(meta)) {
		send(from, EtsReplyOk{Ref: ref})
		var m1 []int64 = core.strtMetaGrowCopy(meta) // !unique
		s2 := alWrap((-1 - core.strtFindSlot(m1, slab, key, h31)))
		if alTruthy(isBig) {
			return strFastWriteSide(m1, slab, bigs, bfree, s2, key, val, h31, 0, true)
		} else {
			return strFastWriteInline(m1, slab, bigs, bfree, s2, key, val, h31, 0, true)
		}
	} else {
		send(from, EtsReplyOk{Ref: ref})
		s2 := alWrap((-1 - r))
		if alTruthy(isBig) {
			return strFastWriteSide(meta, slab, bigs, bfree, s2, key, val, h31, 0, true)
		} else {
			return strFastWriteInline(meta, slab, bigs, bfree, s2, key, val, h31, 0, true)
		}
	}
}

// Execute non-TTL string counter update atomically with capacity pre-check and loop.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastCounter(meta []int64, slab []uint8, bigs []string, bfree []int32, key string, delta int64, from AlPid[EtsShardReply], ref int64) AlSym {
	h31 := strHash(meta, key)
	r := core.strtFindSlot(meta, slab, key, h31)
	curText := func() any { if (r >= 0) { return core.strtSlotValAt(meta, slab, bigs, r) }; return nil }()
	res := core.etsCounterAdd(curText, delta)
	if symbolp(res) {
		send(from, EtsReplyErr{Ref: ref, Reason: res})
		return etsShardLoopFast(meta, slab, bigs, bfree)
	} else {
		var nv int64 = res
		ns := alStr(nv)
		kl := alLen(key)
		vl := alLen(ns)
		oldVid := func() any { if (r >= 0) { return core.strtSlotSideVid(meta, slab, r) }; return -1 }()
		if ((r >= 0) && alTruthy(core.strtSlotInplaceOkP(meta, r, vl))) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			var s1 []uint8 = core.strtWriteSlabValInplace(meta, slab, r, ns) // !unique
			var m1 []int64 = core.strtMetaUpdateInplace(meta, r, h31, vl) // !unique
			return etsShardLoopFast(m1, s1, bigs, bfree)
		} else if (((r < 0) && alTruthy(core.strtNeedsGrowP(meta)) && (!alTruthy(core.strtCanGrowMetaP(meta)))) ||
			(!(alTruthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl)))))) {
			send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (oldVid >= 0) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			ob := core.strtSlotEntryBytes(meta, slab, r)
			bfl := core.strtBfreeLen(meta)
			var b1 []string = vecSet(bigs, oldVid, "") // !unique
			var bf1 []int32 = i32VecSet(bfree, bfl, oldVid) // !unique
			var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
			return strFastWriteInline(m0, slab, b1, bf1, r, key, ns, h31, ob, nil)
		} else if (r >= 0) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			ob := core.strtSlotEntryBytes(meta, slab, r)
			return strFastWriteInline(meta, slab, bigs, bfree, r, key, ns, h31, ob, nil)
		} else if alTruthy(core.strtNeedsGrowP(meta)) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			var m1 []int64 = core.strtMetaGrowCopy(meta) // !unique
			s2 := alWrap((-1 - core.strtFindSlot(m1, slab, key, h31)))
			return strFastWriteInline(m1, slab, bigs, bfree, s2, key, ns, h31, 0, true)
		} else {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			return strFastWriteInline(meta, slab, bigs, bfree, alWrap((-1 - r)), key, ns, h31, 0, true)
		}
	}
}

// Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastDel(meta []int64, slab []uint8, bigs []string, bfree []int32, key string, from AlPid[EtsShardReply], ref int64) AlSym {
	hole := core.strtFindSlot(meta, slab, key, strHash(meta, key))
	send(from, EtsReplyOk{Ref: ref})
	if (hole < 0) {
		return etsShardLoopFast(meta, slab, bigs, bfree)
	} else {
		vid := core.strtSlotSideVid(meta, slab, hole)
		if (vid >= 0) {
			bfl := core.strtBfreeLen(meta)
			var b1 []string = vecSet(bigs, vid, "") // !unique
			var bf1 []int32 = i32VecSet(bfree, bfl, vid) // !unique
			var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
			var m1 []int64 = core.strtDelSlot(m0, slab, hole) // !unique
			return strFastMaybeShrink(m1, slab, b1, bf1)
		} else {
			return strFastMaybeShrink(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree)
		}
	}
}

// Write one side-val batch item in fast mode into slab and continue batch.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastPmSideSlab(meta []int64, slab []uint8, bigs []string, bfree []int32, slot int64, key string, vid int64, h31 int64, ob int64, isNew bool, rest []struct{ Head string; Tail string }, from AlPid[EtsShardReply], ref int64) AlSym {
	kl := alLen(key)
	need := core.strtEntryNeed(kl, core.strtSideThresh())
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabSideEntry(slab, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew) // !unique
		return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(m0, slot, h31, kl, u, need, ob, isNew) // !unique
		return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew) // !unique
		return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
	}
}

// Write one inline batch item in fast mode into slab and continue batch.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastPmInline(meta []int64, slab []uint8, bigs []string, bfree []int32, slot int64, key string, val string, h31 int64, ob int64, isNew bool, rest []struct{ Head string; Tail string }, from AlPid[EtsShardReply], ref int64) AlSym {
	kl := alLen(key)
	vl := alLen(val)
	need := core.strtEntryNeed(kl, vl)
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabEntry(slab, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew) // !unique
		return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(m0, slot, h31, kl, vl, u, need, ob, isNew) // !unique
		return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew) // !unique
		return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
	}
}

// Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func strFastPutMany(meta []int64, slab []uint8, bigs []string, bfree []int32, entries []struct{ Head string; Tail string }, from AlPid[EtsShardReply], ref int64) AlSym {
	if (entries == nil) {
		send(from, EtsReplyOk{Ref: ref})
		return strFastMaybeShrink(meta, slab, bigs, bfree)
	} else {
		entry := alHead(entries)
		rest := alTail(entries)
		key := alHead(entry)
		val := alTail(entry)
		kl := alLen(key)
		vl := alLen(val)
		isBig := (vl >= core.strtSideThresh())
		h31 := strHash(meta, key)
		r := core.strtFindSlot(meta, slab, key, h31)
		oldVid := func() any { if (r >= 0) { return core.strtSlotSideVid(meta, slab, r) }; return -1 }()
		if ((oldVid >= 0) && alTruthy(isBig)) {
			return strFastPutMany(meta, slab, vecSet(bigs, oldVid, val), bfree, rest, from, ref)
		} else if ((r >= 0) && alTruthy(core.strtSlotInplaceOkP(meta, r, vl))) {
			var s1 []uint8 = core.strtWriteSlabValInplace(meta, slab, r, val) // !unique
			var m1 []int64 = core.strtMetaUpdateInplace(meta, r, h31, vl) // !unique
			return strFastPutMany(m1, s1, bigs, bfree, rest, from, ref)
		} else if ((r < 0) && alTruthy(core.strtNeedsGrowP(meta))) {
			if (!alTruthy(core.strtCanGrowMetaP(meta))) {
				send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
				return etsShardLoopFast(meta, slab, bigs, bfree)
			} else {
				return strFastPutMany(core.strtMetaGrowCopy(meta), slab, bigs, bfree, entries, from, ref)
			}
		} else if ((alTruthy(isBig) && (!alTruthy(core.strtCanAllocBigP(meta)))) ||
			(!(alTruthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl)))))) {
			send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (oldVid >= 0) {
			ob := core.strtSlotEntryBytes(meta, slab, r)
			bfl := core.strtBfreeLen(meta)
			var b1 []string = vecSet(bigs, oldVid, "") // !unique
			var bf1 []int32 = i32VecSet(bfree, bfl, oldVid) // !unique
			var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
			return strFastPmInline(m0, slab, b1, bf1, r, key, val, h31, ob, nil, rest, from, ref)
		} else if alTruthy(isBig) {
			isNew := (r < 0)
			slot := func() any { if alTruthy(isNew) { return alWrap((-1 - r)) }; return r }()
			ob := func() any { if alTruthy(isNew) { return 0 }; return core.strtSlotEntryBytes(meta, slab, slot) }()
			bfl := core.strtBfreeLen(meta)
			if (bfl > 0) {
				vid := alVecRef(bfree, alWrap((bfl - 1)))
				var b1 []string = vecSet(bigs, vid, val) // !unique
				var m0 []int64 = core.strtMetaAllocBig(meta, true) // !unique
				return strFastPmSideSlab(m0, slab, b1, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref)
			} else {
				vid := core.strtBigLen(meta)
				bcap := alLen(bigs)
				if (vid < bcap) {
					var b1 []string = vecSet(bigs, vid, val) // !unique
					var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
					return strFastPmSideSlab(m0, slab, b1, bfree, slot, key, vid, h31, ob, isNew, rest, from, ref)
				} else {
					var nb []string = core.strtGrowBigs(bigs) // !unique
					ncap := alLen(nb)
					var nbf []int32 = core.strtGrowBfree(bfree, 0, ncap) // !unique
					var b1 []string = vecSet(nb, vid, val) // !unique
					var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
					return strFastPmSideSlab(m0, slab, b1, nbf, slot, key, vid, h31, ob, isNew, rest, from, ref)
				}
			}
		} else {
			isNew := (r < 0)
			slot := func() any { if alTruthy(isNew) { return alWrap((-1 - r)) }; return r }()
			ob := func() any { if alTruthy(isNew) { return 0 }; return core.strtSlotEntryBytes(meta, slab, slot) }()
			return strFastPmInline(meta, slab, bigs, bfree, slot, key, val, h31, ob, isNew, rest, from, ref)
		}
	}
}

// Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
func etsShardLoopFast(meta []int64, slab []uint8, bigs []string, bfree []int32) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(EtsCmdGet); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			send(
				from,
				EtsReplyVal{Ref: ref_2, Val: core.strtGet(meta, slab, bigs, key, strHash(meta, key))},
			)
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdPut); ok {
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
		if alTruthy(etsExpiredP(dl)) {
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (!(stringp(key) && stringp(val))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else {
			return strFastPut(meta, slab, bigs, bfree, key, val, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_msg.(EtsCmdHas); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			send(from, EtsReplyBool{Ref: ref_2, Flag: core.strtHas(meta, slab, key, strHash(meta, key))})
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdDel); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else {
			return strFastDel(meta, slab, bigs, bfree, key, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_msg.(EtsCmdPutMany); ok {
		entries := __xar_v.Entries
		_ = entries
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (!alTruthy(etsValidEntriesP(entries))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else {
			return strFastPutMany(meta, slab, bigs, bfree, entries, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_msg.(EtsCmdGetMany); ok {
		keys := __xar_v.Keys
		_ = keys
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else if (!alTruthy(etsValidKeysP(keys))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			send(from, EtsReplyMany{Ref: ref_2, Entries: core.strtReadMany(meta, slab, bigs, keys, nil)})
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdUpdateCounter); ok {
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
		if alTruthy(etsExpiredP(dl)) {
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else {
			return strFastCounter(meta, slab, bigs, bfree, key, delta, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_msg.(EtsCmdSize); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsReplyInt{Ref: ref_2, Num: core.strtSize(meta)})
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdKeys); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsReplyKeys{Ref: ref_2, Ks: core.strtKeys(meta, slab)})
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdTtl); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			hit := core.strtHas(meta, slab, key, strHash(meta, key))
			send(
				from,
				EtsReplyInt{Ref: ref_2, Num: func() any { if alTruthy(hit) { return -1 }; return -2 }()},
			)
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdExpireNow); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredP(dl)) {
			_ = nil
		} else {
			send(from, EtsReplyInt{Ref: ref_2, Num: 0})
		}
		return etsShardLoopFast(meta, slab, bigs, bfree)
	}
	if __xar_v, ok := __xar_msg.(EtsCmdPutTtl); ok {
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
		if alTruthy(etsExpiredP(dl)) {
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (!(stringp(key) && stringp(val))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopFast(meta, slab, bigs, bfree)
		} else if (ttlMs <= 0) {
			return strFastDel(meta, slab, bigs, bfree, key, from, ref_2)
		} else {
			nms := alWrap(alDiv(sysTimeNs(), 1000000))
			cap_2 := core.strtCap(meta)
			return strTtlPut(
				meta,
				slab,
				bigs,
				bfree,
				i32VecMake(cap_2, -1),
				wh.wheelNew(nms, 16),
				key,
				val,
				true,
				etsCalcExp(nms, ttlMs),
				from,
				ref_2,
			)
		}
	}
	if _, ok := __xar_msg.(EtsCmdStop); ok {
		return alSym("stopped")
	}
	return etsShardLoopFast(meta, slab, bigs, bfree)
}

// Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlShrinkCore(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64) AlSym {
	if alTruthy(core.strtShouldShrinkMetaP(meta)) {
		ocap := core.strtCap(meta)
		ncap := core.strtShrinkMetaTarget(meta)
		var nm []int64 = core.strtMetaResizeCopy(meta, ncap) // !unique
		var ntn []int32 = core.strtRemapTnodes(meta, nm, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
		var nw []int64 = core.strtRemapWheel(meta, nm, tn, w, 0, ocap) // !unique
		if alTruthy(core.strtShouldShrinkSlabP(nm, slab)) {
			var ns []uint8 = core.strtShrinkSlab(nm, slab) // !unique
			var nm2 []int64 = core.strtCompactMeta(nm, slab) // !unique
			return etsShardLoopTtl(nm2, ns, bigs, bfree, ntn, nw)
		} else {
			return etsShardLoopTtl(nm, slab, bigs, bfree, ntn, nw)
		}
	} else if alTruthy(core.strtShouldShrinkSlabP(meta, slab)) {
		var ns []uint8 = core.strtShrinkSlab(meta, slab) // !unique
		var m2 []int64 = core.strtCompactMeta(meta, slab) // !unique
		return etsShardLoopTtl(m2, ns, bigs, bfree, tn, w)
	} else {
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
}

// Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlMaybeShrink(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64) AlSym {
	if alTruthy(core.strtShouldResetBigsP(meta, bigs)) {
		return strTtlShrinkCore(core.strtMetaResetBigs(meta), slab, vecMake(0, ""), i32VecMake(0, 0), tn, w)
	} else {
		return strTtlShrinkCore(meta, slab, bigs, bfree, tn, w)
	}
}

// After draining expired TTL entries, shrink sparse arenas before dispatching cmd.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlDrainDone(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, cmd EtsShardCmd, nowNs int64, nowMs int64, evicted int64) AlSym {
	rst := core.strtShouldResetBigsP(meta, bigs)
	var m0 []int64 = func() any { if alTruthy(rst) { return core.strtMetaResetBigs(meta) }; return meta }() // !unique
	var b0 []string = func() any { if alTruthy(rst) { return vecMake(0, "") }; return bigs }() // !unique
	var bf0 []int32 = func() any { if alTruthy(rst) { return i32VecMake(0, 0) }; return bfree }() // !unique
	if alTruthy(core.strtShouldShrinkMetaP(m0)) {
		ocap := core.strtCap(m0)
		ncap := core.strtShrinkMetaTarget(m0)
		var nm []int64 = core.strtMetaResizeCopy(m0, ncap) // !unique
		var ntn []int32 = core.strtRemapTnodes(m0, nm, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
		var nw []int64 = core.strtRemapWheel(m0, nm, tn, w, 0, ocap) // !unique
		if alTruthy(core.strtShouldShrinkSlabP(nm, slab)) {
			var ns []uint8 = core.strtShrinkSlab(nm, slab) // !unique
			var nm2 []int64 = core.strtCompactMeta(nm, slab) // !unique
			return strTtlDispatch(nm2, ns, b0, bf0, ntn, nw, cmd, nowNs, nowMs, evicted)
		} else {
			return strTtlDispatch(nm, slab, b0, bf0, ntn, nw, cmd, nowNs, nowMs, evicted)
		}
	} else if alTruthy(core.strtShouldShrinkSlabP(m0, slab)) {
		var ns []uint8 = core.strtShrinkSlab(m0, slab) // !unique
		var m2 []int64 = core.strtCompactMeta(m0, slab) // !unique
		return strTtlDispatch(m2, ns, b0, bf0, tn, w, cmd, nowNs, nowMs, evicted)
	} else {
		return strTtlDispatch(m0, slab, b0, bf0, tn, w, cmd, nowNs, nowMs, evicted)
	}
}

// Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlDrain(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, cmd EtsShardCmd, nowNs int64, nowMs int64, evicted int64) AlSym {
	if (wh.wheelExpHead(w) < 0) {
		return strTtlDrainDone(meta, slab, bigs, bfree, tn, w, cmd, nowNs, nowMs, evicted)
	} else {
		var w1 []int64 = wh.wheelPopExpired(w) // !unique
		hole := wh.wheelRet0(w1)
		if ((hole < 0) || (hole >= core.strtCap(meta))) {
			return strTtlDrain(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, evicted)
		} else {
			vid := core.strtSlotSideVid(meta, slab, hole)
			var tn0 []int32 = i32VecSet(tn, hole, -1) // !unique
			var w2 []int64 = core.strtShiftWheel(meta, tn0, w1, hole) // !unique
			var tn1 []int32 = core.strtShiftTnodes(meta, tn0, hole) // !unique
			if (vid >= 0) {
				bfl := core.strtBfreeLen(meta)
				var b1 []string = vecSet(bigs, vid, "") // !unique
				var bf1 []int32 = i32VecSet(bfree, bfl, vid) // !unique
				var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
				var m1 []int64 = core.strtDelSlot(m0, slab, hole) // !unique
				return strTtlDrain(m1, slab, b1, bf1, tn1, w2, cmd, nowNs, nowMs, alWrap((evicted + 1)))
			} else {
				return strTtlDrain(
					core.strtDelSlot(meta, slab, hole),
					slab,
					bigs,
					bfree,
					tn1,
					w2,
					cmd,
					nowNs,
					nowMs,
					alWrap((evicted + 1)),
				)
			}
		}
	}
}

// Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlFinishLink(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, s int64, withTtl bool, expMs int64) AlSym {
	oldNid := alVecRef(tn, s)
	if alTruthy(withTtl) {
		var w1 []int64 = wh.wheelSchedule(w, oldNid, s, expMs) // !unique
		var tn1 []int32 = i32VecSet(tn, s, wh.wheelRet0(w1)) // !unique
		return strTtlMaybeShrink(meta, slab, bigs, bfree, tn1, w1)
	} else if (oldNid >= 0) {
		var w1 []int64 = wh.wheelCancel(w, oldNid) // !unique
		var tn1 []int32 = i32VecSet(tn, s, -1) // !unique
		return strTtlMaybeShrink(meta, slab, bigs, bfree, tn1, w1)
	} else {
		return strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w)
	}
}

// Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters).
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlWriteInline(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, s int64, key string, val string, h31 int64, oldBytes int64, isNew bool, withTtl bool, expMs int64, preserveTtl bool) AlSym {
	kl := alLen(key)
	vl := alLen(val)
	need := core.strtEntryNeed(kl, vl)
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabEntry(slab, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew) // !unique
		if alTruthy(preserveTtl) {
			return strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w)
		} else {
			return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs)
		}
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(m0, s, h31, kl, vl, u, need, oldBytes, isNew) // !unique
		if alTruthy(preserveTtl) {
			return strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w)
		} else {
			return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs)
		}
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, s, h31, kl, vl, u, need, oldBytes, isNew) // !unique
		if alTruthy(preserveTtl) {
			return strTtlMaybeShrink(m1, s1, bigs, bfree, tn, w)
		} else {
			return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs)
		}
	}
}

// Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlWriteSideSlab(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, s int64, key string, vid int64, h31 int64, oldBytes int64, isNew bool, withTtl bool, expMs int64) AlSym {
	kl := alLen(key)
	need := core.strtEntryNeed(kl, core.strtSideThresh())
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabSideEntry(slab, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew) // !unique
		return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(m0, s, h31, kl, u, need, oldBytes, isNew) // !unique
		return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, s, h31, kl, u, need, oldBytes, isNew) // !unique
		return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, s, withTtl, expMs)
	}
}

// Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlWriteSide(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, s int64, key string, val string, h31 int64, oldBytes int64, isNew bool, withTtl bool, expMs int64) AlSym {
	bfl := core.strtBfreeLen(meta)
	if (bfl > 0) {
		vid := alVecRef(bfree, alWrap((bfl - 1)))
		var b1 []string = vecSet(bigs, vid, val) // !unique
		var m0 []int64 = core.strtMetaAllocBig(meta, true) // !unique
		return strTtlWriteSideSlab(
			m0,
			slab,
			b1,
			bfree,
			tn,
			w,
			s,
			key,
			vid,
			h31,
			oldBytes,
			isNew,
			withTtl,
			expMs,
		)
	} else {
		vid := core.strtBigLen(meta)
		bcap := alLen(bigs)
		if (vid < bcap) {
			var b1 []string = vecSet(bigs, vid, val) // !unique
			var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
			return strTtlWriteSideSlab(
				m0,
				slab,
				b1,
				bfree,
				tn,
				w,
				s,
				key,
				vid,
				h31,
				oldBytes,
				isNew,
				withTtl,
				expMs,
			)
		} else {
			var nb []string = core.strtGrowBigs(bigs) // !unique
			ncap := alLen(nb)
			var nbf []int32 = core.strtGrowBfree(bfree, 0, ncap) // !unique
			var b1 []string = vecSet(nb, vid, val) // !unique
			var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
			return strTtlWriteSideSlab(m0, slab, b1, nbf, tn, w, s, key, vid, h31, oldBytes, isNew, withTtl, expMs)
		}
	}
}

// Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlPut(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, key string, val string, withTtl bool, expMs int64, from AlPid[EtsShardReply], ref int64) AlSym {
	h31 := strHash(meta, key)
	r := core.strtFindSlot(meta, slab, key, h31)
	kl := alLen(key)
	vl := alLen(val)
	isBig := (vl >= core.strtSideThresh())
	oldVid := func() any { if (r >= 0) { return core.strtSlotSideVid(meta, slab, r) }; return -1 }()
	needsWn := alAnd(withTtl, func() any { return ((r < 0) || (alVecRef(tn, r) < 0)) })
	inpl := alAnd((r >= 0), func() any { return core.strtSlotInplaceOkP(meta, r, vl) })
	if (alTruthy(needsWn) && (!alTruthy(wh.wheelCanAllocP(w)))) {
		send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	} else if ((oldVid >= 0) && alTruthy(isBig)) {
		send(from, EtsReplyOk{Ref: ref})
		return strTtlFinishLink(meta, slab, vecSet(bigs, oldVid, val), bfree, tn, w, r, withTtl, expMs)
	} else if alTruthy(inpl) {
		send(from, EtsReplyOk{Ref: ref})
		var s1 []uint8 = core.strtWriteSlabValInplace(meta, slab, r, val) // !unique
		var m1 []int64 = core.strtMetaUpdateInplace(meta, r, h31, vl) // !unique
		return strTtlFinishLink(m1, s1, bigs, bfree, tn, w, r, withTtl, expMs)
	} else if (((r < 0) && alTruthy(core.strtNeedsGrowP(meta)) && (!alTruthy(core.strtCanGrowMetaP(meta)))) ||
		(alTruthy(isBig) && (!alTruthy(core.strtCanAllocBigP(meta)))) ||
		(!(alTruthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl)))))) {
		send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	} else if (oldVid >= 0) {
		send(from, EtsReplyOk{Ref: ref})
		ob := core.strtSlotEntryBytes(meta, slab, r)
		bfl := core.strtBfreeLen(meta)
		var b1 []string = vecSet(bigs, oldVid, "") // !unique
		var bf1 []int32 = i32VecSet(bfree, bfl, oldVid) // !unique
		var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
		return strTtlWriteInline(m0, slab, b1, bf1, tn, w, r, key, val, h31, ob, nil, withTtl, expMs, nil)
	} else if (r >= 0) {
		send(from, EtsReplyOk{Ref: ref})
		ob := core.strtSlotEntryBytes(meta, slab, r)
		if alTruthy(isBig) {
			return strTtlWriteSide(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, nil, withTtl, expMs)
		} else {
			return strTtlWriteInline(
				meta,
				slab,
				bigs,
				bfree,
				tn,
				w,
				r,
				key,
				val,
				h31,
				ob,
				nil,
				withTtl,
				expMs,
				nil,
			)
		}
	} else if alTruthy(core.strtNeedsGrowP(meta)) {
		send(from, EtsReplyOk{Ref: ref})
		ocap := core.strtCap(meta)
		var nm []int64 = core.strtMetaGrowCopy(meta) // !unique
		ncap := core.strtCap(nm)
		var ntn []int32 = core.strtRemapTnodes(meta, nm, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
		var nw []int64 = core.strtRemapWheel(meta, nm, tn, w, 0, ocap) // !unique
		s2 := alWrap((-1 - core.strtFindSlot(nm, slab, key, h31)))
		if alTruthy(isBig) {
			return strTtlWriteSide(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0, true, withTtl, expMs)
		} else {
			return strTtlWriteInline(
				nm,
				slab,
				bigs,
				bfree,
				ntn,
				nw,
				s2,
				key,
				val,
				h31,
				0,
				true,
				withTtl,
				expMs,
				nil,
			)
		}
	} else {
		send(from, EtsReplyOk{Ref: ref})
		s2 := alWrap((-1 - r))
		if alTruthy(isBig) {
			return strTtlWriteSide(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0, true, withTtl, expMs)
		} else {
			return strTtlWriteInline(
				meta,
				slab,
				bigs,
				bfree,
				tn,
				w,
				s2,
				key,
				val,
				h31,
				0,
				true,
				withTtl,
				expMs,
				nil,
			)
		}
	}
}

// Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlDel(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, key string, from AlPid[EtsShardReply], ref int64) AlSym {
	hole := core.strtFindSlot(meta, slab, key, strHash(meta, key))
	send(from, EtsReplyOk{Ref: ref})
	if (hole < 0) {
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	} else {
		oldNid := alVecRef(tn, hole)
		vid := core.strtSlotSideVid(meta, slab, hole)
		var w1 []int64 = func() any { if (oldNid >= 0) { return wh.wheelCancel(w, oldNid) }; return w }() // !unique
		var tn0 []int32 = i32VecSet(tn, hole, -1) // !unique
		var w2 []int64 = core.strtShiftWheel(meta, tn0, w1, hole) // !unique
		var tn1 []int32 = core.strtShiftTnodes(meta, tn0, hole) // !unique
		if (vid >= 0) {
			bfl := core.strtBfreeLen(meta)
			var b1 []string = vecSet(bigs, vid, "") // !unique
			var bf1 []int32 = i32VecSet(bfree, bfl, vid) // !unique
			var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
			var m1 []int64 = core.strtDelSlot(m0, slab, hole) // !unique
			return strTtlMaybeShrink(m1, slab, b1, bf1, tn1, w2)
		} else {
			return strTtlMaybeShrink(core.strtDelSlot(meta, slab, hole), slab, bigs, bfree, tn1, w2)
		}
	}
}

// Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlCounter(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, key string, delta int64, from AlPid[EtsShardReply], ref int64) AlSym {
	h31 := strHash(meta, key)
	r := core.strtFindSlot(meta, slab, key, h31)
	curText := func() any { if (r >= 0) { return core.strtSlotValAt(meta, slab, bigs, r) }; return nil }()
	res := core.etsCounterAdd(curText, delta)
	if symbolp(res) {
		send(from, EtsReplyErr{Ref: ref, Reason: res})
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	} else {
		var nv int64 = res
		ns := alStr(nv)
		kl := alLen(key)
		vl := alLen(ns)
		oldVid := func() any { if (r >= 0) { return core.strtSlotSideVid(meta, slab, r) }; return -1 }()
		if ((r >= 0) && alTruthy(core.strtSlotInplaceOkP(meta, r, vl))) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			var s1 []uint8 = core.strtWriteSlabValInplace(meta, slab, r, ns) // !unique
			var m1 []int64 = core.strtMetaUpdateInplace(meta, r, h31, vl) // !unique
			return etsShardLoopTtl(m1, s1, bigs, bfree, tn, w)
		} else if (((r < 0) && alTruthy(core.strtNeedsGrowP(meta)) && (!alTruthy(core.strtCanGrowMetaP(meta)))) ||
			(!(alTruthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl)))))) {
			send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (oldVid >= 0) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			ob := core.strtSlotEntryBytes(meta, slab, r)
			bfl := core.strtBfreeLen(meta)
			var b1 []string = vecSet(bigs, oldVid, "") // !unique
			var bf1 []int32 = i32VecSet(bfree, bfl, oldVid) // !unique
			var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
			return strTtlWriteInline(m0, slab, b1, bf1, tn, w, r, key, ns, h31, ob, nil, nil, 0, true)
		} else if (r >= 0) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			ob := core.strtSlotEntryBytes(meta, slab, r)
			return strTtlWriteInline(meta, slab, bigs, bfree, tn, w, r, key, ns, h31, ob, nil, nil, 0, true)
		} else if alTruthy(core.strtNeedsGrowP(meta)) {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			ocap := core.strtCap(meta)
			var nm []int64 = core.strtMetaGrowCopy(meta) // !unique
			ncap := core.strtCap(nm)
			var ntn []int32 = core.strtRemapTnodes(meta, nm, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
			var nw []int64 = core.strtRemapWheel(meta, nm, tn, w, 0, ocap) // !unique
			s2 := alWrap((-1 - core.strtFindSlot(nm, slab, key, h31)))
			return strTtlWriteInline(nm, slab, bigs, bfree, ntn, nw, s2, key, ns, h31, 0, true, nil, 0, true)
		} else {
			send(from, EtsReplyInt{Ref: ref, Num: nv})
			return strTtlWriteInline(
				meta,
				slab,
				bigs,
				bfree,
				tn,
				w,
				alWrap((-1 - r)),
				key,
				ns,
				h31,
				0,
				true,
				nil,
				0,
				true,
			)
		}
	}
}

// Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlPmSideSlab(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, slot int64, key string, vid int64, h31 int64, ob int64, isNew bool, rest []struct{ Head string; Tail string }, from AlPid[EtsShardReply], ref int64) AlSym {
	kl := alLen(key)
	need := core.strtEntryNeed(kl, core.strtSideThresh())
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabSideEntry(slab, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew) // !unique
		return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(m0, slot, h31, kl, u, need, ob, isNew) // !unique
		return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabSideEntry(ns0, u, key, vid) // !unique
		var m1 []int64 = core.strtMetaWriteSideSlot(meta, slot, h31, kl, u, need, ob, isNew) // !unique
		return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
	}
}

// Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlPmInline(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, slot int64, key string, val string, h31 int64, ob int64, isNew bool, rest []struct{ Head string; Tail string }, from AlPid[EtsShardReply], ref int64) AlSym {
	kl := alLen(key)
	vl := alLen(val)
	need := core.strtEntryNeed(kl, vl)
	if alTruthy(core.strtSlabFitsP(meta, slab, need)) {
		u := core.strtUsed(meta)
		var s1 []uint8 = core.strtWriteSlabEntry(slab, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew) // !unique
		return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
	} else if alTruthy(core.strtSlabShouldCompactP(meta, slab, need)) {
		var ns0 []uint8 = core.strtCompactSlab(meta, slab, need) // !unique
		var m0 []int64 = core.strtCompactMeta(meta, slab) // !unique
		u := core.strtUsed(m0)
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(m0, slot, h31, kl, vl, u, need, ob, isNew) // !unique
		return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
	} else {
		u := core.strtUsed(meta)
		var ns0 []uint8 = core.strtGrowSlab(slab, u, need) // !unique
		var s1 []uint8 = core.strtWriteSlabEntry(ns0, u, key, val) // !unique
		var m1 []int64 = core.strtMetaWriteSlot(meta, slot, h31, kl, vl, u, need, ob, isNew) // !unique
		return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
	}
}

// Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlPutMany(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, entries []struct{ Head string; Tail string }, from AlPid[EtsShardReply], ref int64) AlSym {
	if (entries == nil) {
		send(from, EtsReplyOk{Ref: ref})
		return strTtlMaybeShrink(meta, slab, bigs, bfree, tn, w)
	} else {
		entry := alHead(entries)
		rest := alTail(entries)
		key := alHead(entry)
		val := alTail(entry)
		kl := alLen(key)
		vl := alLen(val)
		isBig := (vl >= core.strtSideThresh())
		h31 := strHash(meta, key)
		r := core.strtFindSlot(meta, slab, key, h31)
		oldVid := func() any { if (r >= 0) { return core.strtSlotSideVid(meta, slab, r) }; return -1 }()
		if ((r < 0) && alTruthy(core.strtNeedsGrowP(meta))) {
			if (!alTruthy(core.strtCanGrowMetaP(meta))) {
				send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
				return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
			} else {
				ocap := core.strtCap(meta)
				var nm []int64 = core.strtMetaGrowCopy(meta) // !unique
				ncap := core.strtCap(nm)
				var ntn []int32 = core.strtRemapTnodes(meta, nm, tn, i32VecMake(ncap, -1), 0, ocap) // !unique
				var nw []int64 = core.strtRemapWheel(meta, nm, tn, w, 0, ocap) // !unique
				return strTtlPutMany(nm, slab, bigs, bfree, ntn, nw, entries, from, ref)
			}
		} else if ((oldVid >= 0) && alTruthy(isBig)) {
			var b1 []string = vecSet(bigs, oldVid, val) // !unique
			oldNid := alVecRef(tn, r)
			if (oldNid >= 0) {
				return strTtlPutMany(
					meta,
					slab,
					b1,
					bfree,
					i32VecSet(tn, r, -1),
					wh.wheelCancel(w, oldNid),
					rest,
					from,
					ref,
				)
			} else {
				return strTtlPutMany(meta, slab, b1, bfree, tn, w, rest, from, ref)
			}
		} else if ((r >= 0) && alTruthy(core.strtSlotInplaceOkP(meta, r, vl))) {
			var s1 []uint8 = core.strtWriteSlabValInplace(meta, slab, r, val) // !unique
			var m1 []int64 = core.strtMetaUpdateInplace(meta, r, h31, vl) // !unique
			oldNid := alVecRef(tn, r)
			if (oldNid >= 0) {
				return strTtlPutMany(
					m1,
					s1,
					bigs,
					bfree,
					i32VecSet(tn, r, -1),
					wh.wheelCancel(w, oldNid),
					rest,
					from,
					ref,
				)
			} else {
				return strTtlPutMany(m1, s1, bigs, bfree, tn, w, rest, from, ref)
			}
		} else if ((alTruthy(isBig) && (!alTruthy(core.strtCanAllocBigP(meta)))) ||
			(!(alTruthy(core.strtCanFitSlabP(meta, slab, core.strtEntryNeed(kl, vl)))))) {
			send(from, EtsReplyErr{Ref: ref, Reason: alSym("capacity")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else {
			isNew := (r < 0)
			slot := func() any { if alTruthy(isNew) { return alWrap((-1 - r)) }; return r }()
			ob := func() any { if alTruthy(isNew) { return 0 }; return core.strtSlotEntryBytes(meta, slab, slot) }()
			oldNid := func() any { if alTruthy(isNew) { return -1 }; return alVecRef(tn, slot) }()
			var w1 []int64 = func() any { if (oldNid >= 0) { return wh.wheelCancel(w, oldNid) }; return w }() // !unique
			var tn1 []int32 = func() any { if (oldNid >= 0) { return i32VecSet(tn, slot, -1) }; return tn }() // !unique
			if (oldVid >= 0) {
				bfl := core.strtBfreeLen(meta)
				var b1 []string = vecSet(bigs, oldVid, "") // !unique
				var bf1 []int32 = i32VecSet(bfree, bfl, oldVid) // !unique
				var m0 []int64 = core.strtMetaFreeBig(meta) // !unique
				return strTtlPmInline(m0, slab, b1, bf1, tn1, w1, slot, key, val, h31, ob, nil, rest, from, ref)
			} else if alTruthy(isBig) {
				bfl := core.strtBfreeLen(meta)
				if (bfl > 0) {
					vid := alVecRef(bfree, alWrap((bfl - 1)))
					var b1 []string = vecSet(bigs, vid, val) // !unique
					var m0 []int64 = core.strtMetaAllocBig(meta, true) // !unique
					return strTtlPmSideSlab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref)
				} else {
					vid := core.strtBigLen(meta)
					bcap := alLen(bigs)
					if (vid < bcap) {
						var b1 []string = vecSet(bigs, vid, val) // !unique
						var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
						return strTtlPmSideSlab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref)
					} else {
						var nb []string = core.strtGrowBigs(bigs) // !unique
						ncap := alLen(nb)
						var nbf []int32 = core.strtGrowBfree(bfree, 0, ncap) // !unique
						var b1 []string = vecSet(nb, vid, val) // !unique
						var m0 []int64 = core.strtMetaAllocBig(meta, nil) // !unique
						return strTtlPmSideSlab(m0, slab, b1, nbf, tn1, w1, slot, key, vid, h31, ob, isNew, rest, from, ref)
					}
				}
			} else {
				return strTtlPmInline(
					meta,
					slab,
					bigs,
					bfree,
					tn1,
					w1,
					slot,
					key,
					val,
					h31,
					ob,
					isNew,
					rest,
					from,
					ref,
				)
			}
		}
	}
}

// Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent).
// local
// &borrow: meta: &i64-vec, slab: &u8-vec, tn: &i32-vec, w: &i64-vec
func strTtlOf(meta []int64, slab []uint8, tn []int32, w []int64, key string, nowMs int64) int64 {
	r := core.strtFindSlot(meta, slab, key, strHash(meta, key))
	if (r < 0) {
		return -2
	} else {
		nid := alVecRef(tn, r)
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

// Dispatch one string shard command in TTL mode after due expirations have been drained.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func strTtlDispatch(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64, cmd EtsShardCmd, nowNs int64, nowMs int64, evicted int64) AlSym {
	__xar_m := cmd
	if __xar_v, ok := __xar_m.(EtsCmdPut); ok {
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
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (!(stringp(key) && stringp(val))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else {
			return strTtlPut(meta, slab, bigs, bfree, tn, w, key, val, nil, 0, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsCmdPutTtl); ok {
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
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (!(stringp(key) && stringp(val))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (ttlMs <= 0) {
			return strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref_2)
		} else {
			nms := func() any { if (nowNs > 0) { return nowMs }; return alWrap(alDiv(sysTimeNs(), 1000000)) }()
			var w1 []int64 = wh.wheelAdvance(w, nms) // !unique
			wcur := wh.wheelCur(w1)
			effMs := func() any { if (nms < wcur) { return wcur }; return nms }()
			return strTtlPut(
				meta,
				slab,
				bigs,
				bfree,
				tn,
				w1,
				key,
				val,
				true,
				etsCalcExp(effMs, ttlMs),
				from,
				ref_2,
			)
		}
	}
	if __xar_v, ok := __xar_m.(EtsCmdGet); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			send(
				from,
				EtsReplyVal{Ref: ref_2, Val: core.strtGet(meta, slab, bigs, key, strHash(meta, key))},
			)
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsCmdHas); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			send(from, EtsReplyBool{Ref: ref_2, Flag: core.strtHas(meta, slab, key, strHash(meta, key))})
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsCmdDel); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else {
			return strTtlDel(meta, slab, bigs, bfree, tn, w, key, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsCmdUpdateCounter); ok {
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
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else {
			return strTtlCounter(meta, slab, bigs, bfree, tn, w, key, delta, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsCmdSize); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsReplyInt{Ref: ref_2, Num: core.strtSize(meta)})
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsCmdKeys); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsReplyKeys{Ref: ref_2, Ks: core.strtKeys(meta, slab)})
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsCmdGetMany); ok {
		keys := __xar_v.Keys
		_ = keys
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else if (!alTruthy(etsValidKeysP(keys))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			send(from, EtsReplyMany{Ref: ref_2, Entries: core.strtReadMany(meta, slab, bigs, keys, nil)})
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsCmdPutMany); ok {
		entries := __xar_v.Entries
		_ = entries
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else if (!alTruthy(etsValidEntriesP(entries))) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
			return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
		} else {
			return strTtlPutMany(meta, slab, bigs, bfree, tn, w, entries, from, ref_2)
		}
	}
	if __xar_v, ok := __xar_m.(EtsCmdTtl); ok {
		key := __xar_v.Key
		_ = key
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else if (!stringp(key)) {
			send(from, EtsReplyErr{Ref: ref_2, Reason: alSym("badarg")})
		} else {
			nms := func() any { if (nowNs > 0) { return nowMs }; return alWrap(alDiv(sysTimeNs(), 1000000)) }()
			send(from, EtsReplyInt{Ref: ref_2, Num: strTtlOf(meta, slab, tn, w, key, nms)})
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	if __xar_v, ok := __xar_m.(EtsCmdExpireNow); ok {
		from := __xar_v.ReplyTo
		_ = from
		ref_2 := __xar_v.Ref
		_ = ref_2
		dl := __xar_v.Deadline
		_ = dl
		if alTruthy(etsExpiredWithP(dl, nowNs)) {
			_ = nil
		} else {
			send(from, EtsReplyInt{Ref: ref_2, Num: evicted})
		}
		return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
	}
	return etsShardLoopTtl(meta, slab, bigs, bfree, tn, w)
}

// TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
// local
// !caps: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
func etsShardLoopTtl(meta []int64, slab []uint8, bigs []string, bfree []int32, tn []int32, w []int64) AlSym {
	__xar_msg := alRecv() // recv-match
	if _, ok := __xar_msg.(EtsCmdStop); ok {
		return alSym("stopped")
	}
	cmd := __xar_msg
	_ = cmd
	if (wh.wheelLive(w) > 0) {
		nowNs := sysTimeNs()
		nowMs := alWrap(alDiv(nowNs, 1000000))
		var w1 []int64 = wh.wheelAdvance(w, nowMs) // !unique
		if (wh.wheelExpCnt(w1) > 0) {
			return strTtlDrain(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, 0)
		} else {
			return strTtlDispatch(meta, slab, bigs, bfree, tn, w1, cmd, nowNs, nowMs, 0)
		}
	} else {
		return strTtlDispatch(meta, slab, bigs, bfree, tn, w, cmd, 0, 0, 0)
	}
}

// Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed.
// local
// !caps: (!io !actors)
// !unique: sv: (!vec (pid etsshardcmd))
func etsSpawnShards(n int64, i int64, initCap int64, initSlab int64, seed int64, sseed int64, sv []AlPid[EtsShardCmd], acc []AlPid[EtsShardCmd]) EtsTable {
	if (i < 0) {
		return makeEtstable(acc, n, sv, seed)
	} else {
		var p AlPid[EtsShardCmd] = spawn(
			func() any {
				return etsShardLoopFast(
					core.strtNewMetaSeeded(initCap, initSlab, sseed),
					core.strtNewSlab(initSlab),
					vecMake(0, ""),
					i32VecMake(0, 0),
				)
			},
			nil,
		)
		var sv1 []AlPid[EtsShardCmd] = vecSet(sv, i, p) // !unique
		return etsSpawnShards(n, alWrap((i - 1)), initCap, initSlab, seed, sseed, sv1, alCons(p, acc))
	}
}

// Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB).
// !caps: (!io !actors)
func etsNewCap(nShards int64, initShardCap int64) EtsTable {
	n := func() any { if (nShards < 1) { return 1 }; return nShards }()
	cap_2 := core.etsPow2Cap(initShardCap, 8388608)
	rawSlab := alWrap(alShl(cap_2, 4))
	initSlab := func() any { if (rawSlab > 4194304) { return 4194304 }; return rawSlab }()
	seed := etsFreshSeed()
	sseed := core.splitmix61Seeded(seed, 712545724962285505)
	var p0 AlPid[EtsShardCmd] = spawn(
		func() any {
			return etsShardLoopFast(
				core.strtNewMetaSeeded(cap_2, initSlab, sseed),
				core.strtNewSlab(initSlab),
				vecMake(0, ""),
				i32VecMake(0, 0),
			)
		},
		nil,
	)
	var sv0 []AlPid[EtsShardCmd] = vecMake(n, p0) // !unique
	return etsSpawnShards(n, alWrap((n - 2)), cap_2, initSlab, seed, sseed, sv0, []any{p0})
}

// Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard).
// !caps: (!io !actors)
func etsNew(nShards int64) EtsTable {
	return etsNewCap(nShards, 16)
}

// Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup.
// local
func etsShardFor(tbl EtsTable, key string) AlPid[EtsShardCmd] {
	return alVecRef(etstableShardVec(tbl), core.etsShardIdxStrSeeded(key, etstableNShards(tbl), etstableSeed(tbl)))
}

// Clamp one liveness-probe receive slice against remaining deadline ms.
// local
func etsSliceMs(rem int64, slice int64) int64 {
	if (rem <= 0) {
		return 0
	} else if (rem < slice) {
		return rem
	} else {
		return slice
	}
}

// Await EtsReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// !caps: (!io !actors)
func etsAwaitOk(sh AlPid[EtsShardCmd], ref int64, dl int64, slice int64, waitMs int64) bool {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := etsBatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return etsAwaitOk(sh, ref, dl, ns, etsSliceMs(rem, ns))
			} else {
				return etsAwaitOk(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return true
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitOk(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// !caps: (!io !actors)
func etsAwaitVal(sh AlPid[EtsShardCmd], ref int64, dl int64, slice int64, waitMs int64) *string {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := etsBatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return etsAwaitVal(sh, ref, dl, ns, etsSliceMs(rem, ns))
			} else {
				return etsAwaitVal(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			val := __xar_v.Val
			_ = val
			if (r2 == ref) {
				return val
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitVal(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// !caps: (!io !actors)
func etsAwaitBool(sh AlPid[EtsShardCmd], ref int64, dl int64, slice int64, waitMs int64) bool {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := etsBatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return etsAwaitBool(sh, ref, dl, ns, etsSliceMs(rem, ns))
			} else {
				return etsAwaitBool(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			flag := __xar_v.Flag
			_ = flag
			if (r2 == ref) {
				return flag
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitBool(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
// local
// !caps: (!io !actors)
func etsAwaitInt(sh AlPid[EtsShardCmd], ref int64, dl int64, slice int64, waitMs int64) *int64 {
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		if (slice <= 0) {
			return nil
		} else {
			rem := etsBatchWait(dl)
			if (rem <= 0) {
				return nil
			} else if alTruthy(__acr_rt_pid_alive(sh)) {
				ns := func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }()
				return etsAwaitInt(sh, ref, dl, ns, etsSliceMs(rem, ns))
			} else {
				return etsAwaitInt(sh, ref, dl, 0, 0)
			}
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
			r2 := __xar_v.Ref
			_ = r2
			num := __xar_v.Num
			_ = num
			if (r2 == ref) {
				return num
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
			r2 := __xar_v.Ref
			_ = r2
			if (r2 == ref) {
				return nil
			} else {
				return etsAwaitInt(sh, ref, dl, slice, etsSliceMs(etsBatchWait(dl), slice))
			}
		}
		panic("non-exhaustive")
	}
}

// Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg.
// !caps: (!io !actors)
func etsPut(tbl EtsTable, key string, val string) bool {
	if (!(stringp(key) && stringp(val))) {
		return nil
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return nil
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			send(sh, EtsCmdPut{Key: key, Val: val, ReplyTo: me, Ref: ref_2, Deadline: dl})
			return etsAwaitOk(sh, ref_2, dl, 25, 25)
		}
	}
}

// Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
// !caps: (!io !actors)
func etsPutTtl(tbl EtsTable, key string, val string, ttlMs int64) bool {
	if (!(stringp(key) && stringp(val))) {
		return nil
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return nil
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			send(sh, EtsCmdPutTtl{Key: key, Val: val, TtlMs: ttlMs, ReplyTo: me, Ref: ref_2, Deadline: dl})
			return etsAwaitOk(sh, ref_2, dl, 25, 25)
		}
	}
}

// Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB).
// !caps: (!io !actors)
func etsGet(tbl EtsTable, key string) *string {
	if (!stringp(key)) {
		return nil
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return nil
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			send(sh, EtsCmdGet{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
			return etsAwaitVal(sh, ref_2, dl, 25, 25)
		}
	}
}

// Check whether a live string key exists in the table.
// !caps: (!io !actors)
func etsHas(tbl EtsTable, key string) bool {
	if (!stringp(key)) {
		return nil
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return nil
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			send(sh, EtsCmdHas{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
			return etsAwaitBool(sh, ref_2, dl, 25, 25)
		}
	}
}

// Delete a string key from the table via backward-shift deletion.
// !caps: (!io !actors)
func etsDel(tbl EtsTable, key string) bool {
	if (!stringp(key)) {
		return nil
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return nil
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			send(sh, EtsCmdDel{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
			return etsAwaitOk(sh, ref_2, dl, 25, 25)
		}
	}
}

// Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg).
// !caps: (!io !actors)
func etsTtl(tbl EtsTable, key string) int64 {
	if (!stringp(key)) {
		return -2
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return -2
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			_s := send(sh, EtsCmdTtl{Key: key, ReplyTo: me, Ref: ref_2, Deadline: dl})
			res := etsAwaitInt(sh, ref_2, dl, 25, 25)
			if (res == nil) {
				return -2
			} else {
				return res
			}
		}
	}
}

// Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout.
// !caps: (!io !actors)
func etsUpdateCounter(tbl EtsTable, key string, delta int64) *int64 {
	if (!stringp(key)) {
		return nil
	} else {
		sh := etsShardFor(tbl, key)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return nil
		} else {
			var me AlPid[EtsShardReply] = self()
			ref_2 := etsFreshRef()
			dl := etsDeadline()
			send(sh, EtsCmdUpdateCounter{Key: key, Delta: delta, ReplyTo: me, Ref: ref_2, Deadline: dl})
			return etsAwaitInt(sh, ref_2, dl, 25, 25)
		}
	}
}

// Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed.
// local
// !unique: groups: (!vec (list str))
func etsGroupKeys(keys []string, n int64, seed int64, groups [][]string) [][]string {
	if (keys == nil) {
		return groups
	} else {
		key := alHead(keys)
		idx := core.etsShardIdxStrSeeded(key, n, seed)
		cur := alVecRef(groups, idx)
		return etsGroupKeys(alTail(keys), n, seed, vecSet(groups, idx, alCons(key, cur)))
	}
}

// Group validated write entries into a flat affine vector of per-shard reversed lists.
// local
// !unique: groups: (!vec (list (pair str str)))
func etsGroupEntries(entries []struct{ Head string; Tail string }, n int64, seed int64, groups [][]struct{ Head string; Tail string }) [][]struct{ Head string; Tail string } {
	if (entries == nil) {
		return groups
	} else {
		entry := alHead(entries)
		idx := core.etsShardIdxStrSeeded(alHead(entry), n, seed)
		cur := alVecRef(groups, idx)
		return etsGroupEntries(alTail(entries), n, seed, vecSet(groups, idx, alCons(entry, cur)))
	}
}

// Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead.
// local
// !caps: !actors
func etsSendReads(svec []AlPid[EtsShardCmd], groups [][]string, i int64, n int64, me AlPid[EtsShardReply], ref int64, dl int64, sent int64) int64 {
	if (i >= n) {
		return sent
	} else {
		ks := alVecRef(groups, i)
		if (ks == nil) {
			return etsSendReads(svec, groups, alWrap((i + 1)), n, me, ref, dl, sent)
		} else {
			sh := alVecRef(svec, i)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return -1
			} else {
				send(sh, EtsCmdGetMany{Keys: ks, ReplyTo: me, Ref: ref, Deadline: dl})
				return etsSendReads(svec, groups, alWrap((i + 1)), n, me, ref, dl, alWrap((sent + 1)))
			}
		}
	}
}

// Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead.
// local
// !caps: !actors
func etsSendWrites(svec []AlPid[EtsShardCmd], groups [][]struct{ Head string; Tail string }, i int64, n int64, me AlPid[EtsShardReply], ref int64, dl int64, sent int64) int64 {
	if (i >= n) {
		return sent
	} else {
		es := alVecRef(groups, i)
		if (es == nil) {
			return etsSendWrites(svec, groups, alWrap((i + 1)), n, me, ref, dl, sent)
		} else {
			sh := alVecRef(svec, i)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return -1
			} else {
				send(sh, EtsCmdPutMany{Entries: reverse(es), ReplyTo: me, Ref: ref, Deadline: dl})
				return etsSendWrites(svec, groups, alWrap((i + 1)), n, me, ref, dl, alWrap((sent + 1)))
			}
		}
	}
}

// Merge (key . val) pairs into an affine !map in place via FBIP.
// local
// !unique: acc: (!map str str), -> (!map str str)
func etsMergePairs(acc map[string]string, entries []struct{ Head string; Tail string }) map[string]string {
	if (entries == nil) {
		return acc
	} else {
		e := alHead(entries)
		return etsMergePairs(alPut(acc, alHead(e), alTail(e)), alTail(entries))
	}
}

// Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline.
// local
// !caps: (!io !actors)
// !unique: acc: (!map str str)
func etsAwaitReads(n int64, ref int64, dl int64, acc map[string]string) *map[string]string {
	if (n <= 0) {
		return acc
	} else {
		__xar_msg := alRecvTimeout(etsBatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				entries := __xar_v.Entries
				_ = entries
				if (r2 == ref) {
					return etsAwaitReads(alWrap((n - 1)), ref, dl, etsMergePairs(acc, entries))
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitReads(n, ref, dl, acc)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline.
// local
// !caps: (!io !actors)
func etsAwaitWrites(n int64, ref int64, dl int64) bool {
	if (n <= 0) {
		return true
	} else {
		__xar_msg := alRecvTimeout(etsBatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return etsAwaitWrites(alWrap((n - 1)), ref, dl)
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return nil
				} else {
					return etsAwaitWrites(n, ref, dl)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout.
// !caps: (!io !actors)
func etsGetMany(tbl EtsTable, keys []string) *map[string]string {
	if (keys == nil) {
		return map[any]any{}
	} else if (!alTruthy(etsValidKeysP(keys))) {
		return nil
	} else {
		n := etstableNShards(tbl)
		svec := etstableShardVec(tbl)
		var me AlPid[EtsShardReply] = self()
		ref_2 := etsFreshRef()
		dl := etsDeadline()
		if (n == 1) {
			sh := alVecRef(svec, 0)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return nil
			} else {
				send(sh, EtsCmdGetMany{Keys: keys, ReplyTo: me, Ref: ref_2, Deadline: dl})
				return etsAwaitReads(1, ref_2, dl, map[any]any{})
			}
		} else {
			groups := etsGroupKeys(keys, n, etstableSeed(tbl), vecMake(n, nil))
			sent := etsSendReads(svec, groups, 0, n, me, ref_2, dl, 0)
			if (sent < 0) {
				return nil
			} else {
				return etsAwaitReads(sent, ref_2, dl, map[any]any{})
			}
		}
	}
}

// Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes.
// !caps: (!io !actors)
func etsPutMany(tbl EtsTable, entries []struct{ Head string; Tail string }) bool {
	if (entries == nil) {
		return true
	} else if (!alTruthy(etsValidEntriesP(entries))) {
		return nil
	} else {
		n := etstableNShards(tbl)
		svec := etstableShardVec(tbl)
		var me AlPid[EtsShardReply] = self()
		ref_2 := etsFreshRef()
		dl := etsDeadline()
		if (n == 1) {
			sh := alVecRef(svec, 0)
			if (!alTruthy(__acr_rt_pid_alive(sh))) {
				return nil
			} else {
				send(sh, EtsCmdPutMany{Entries: entries, ReplyTo: me, Ref: ref_2, Deadline: dl})
				return etsAwaitWrites(1, ref_2, dl)
			}
		} else {
			groups := etsGroupEntries(entries, n, etstableSeed(tbl), vecMake(n, nil))
			sent := etsSendWrites(svec, groups, 0, n, me, ref_2, dl, 0)
			if (sent < 0) {
				return nil
			} else {
				return etsAwaitWrites(sent, ref_2, dl)
			}
		}
	}
}

// Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel.
// local
// !caps: !actors
func etsFanoutInt(svec []AlPid[EtsShardCmd], i int64, n int64, kind int64, me AlPid[EtsShardReply], ref int64, dl int64, sent int64) int64 {
	if (i >= n) {
		return sent
	} else {
		sh := alVecRef(svec, i)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return etsFanoutInt(svec, alWrap((i + 1)), n, kind, me, ref, dl, sent)
		} else {
			send(
				sh,
				func() any { if (kind == 0) { return EtsCmdSize{ReplyTo: me, Ref: ref, Deadline: dl} }; return EtsCmdExpireNow{ReplyTo: me, Ref: ref, Deadline: dl} }(),
			)
			return etsFanoutInt(svec, alWrap((i + 1)), n, kind, me, ref, dl, alWrap((sent + 1)))
		}
	}
}

// Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline.
// local
// !caps: (!io !actors)
func etsAwaitSum(n int64, ref int64, dl int64, acc int64) int64 {
	if (n <= 0) {
		return acc
	} else {
		__xar_msg := alRecvTimeout(etsBatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return acc
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				val := __xar_v.Num
				_ = val
				if (r2 == ref) {
					return etsAwaitSum(alWrap((n - 1)), ref, dl, alWrap((acc + val)))
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitSum(n, ref, dl, acc)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Return the total number of live entries across all string shards via 1-RTT parallel fan-out.
// !caps: (!io !actors)
func etsSize(tbl EtsTable) int64 {
	var me AlPid[EtsShardReply] = self()
	ref_2 := etsFreshRef()
	dl := etsDeadline()
	sent := etsFanoutInt(etstableShardVec(tbl), 0, etstableNShards(tbl), 0, me, ref_2, dl, 0)
	if (sent <= 0) {
		return 0
	} else {
		return etsAwaitSum(sent, ref_2, dl, 0)
	}
}

// Advance every live string shard's timing wheel to now and return total expired entries evicted.
// !caps: (!io !actors)
func etsExpireNow(tbl EtsTable) int64 {
	var me AlPid[EtsShardReply] = self()
	ref_2 := etsFreshRef()
	dl := etsDeadline()
	sent := etsFanoutInt(etstableShardVec(tbl), 0, etstableNShards(tbl), 1, me, ref_2, dl, 0)
	if (sent <= 0) {
		return 0
	} else {
		return etsAwaitSum(sent, ref_2, dl, 0)
	}
}

// Fan out EtsCmdKeys across all live string shards in parallel.
// local
// !caps: !actors
func etsFanoutKeys(svec []AlPid[EtsShardCmd], i int64, n int64, me AlPid[EtsShardReply], ref int64, dl int64, sent int64) int64 {
	if (i >= n) {
		return sent
	} else {
		sh := alVecRef(svec, i)
		if (!alTruthy(__acr_rt_pid_alive(sh))) {
			return etsFanoutKeys(svec, alWrap((i + 1)), n, me, ref, dl, sent)
		} else {
			send(sh, EtsCmdKeys{ReplyTo: me, Ref: ref, Deadline: dl})
			return etsFanoutKeys(svec, alWrap((i + 1)), n, me, ref, dl, alWrap((sent + 1)))
		}
	}
}

// Prepend every element of ks onto acc in O(len ks) without intermediate list copies.
// local
func etsPrependKeys(ks []string, acc []string) []string {
	if (ks == nil) {
		return acc
	} else {
		return etsPrependKeys(alTail(ks), alCons(alHead(ks), acc))
	}
}

// Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline.
// local
// !caps: (!io !actors)
func etsAwaitKeys(n int64, ref int64, dl int64, acc []string) []string {
	if (n <= 0) {
		return acc
	} else {
		__xar_msg := alRecvTimeout(etsBatchWait(dl)) // recv-match
		if __xar_msg == nil {
			return acc
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(EtsReplyKeys); ok {
				r2 := __xar_v.Ref
				_ = r2
				ks := __xar_v.Ks
				_ = ks
				if (r2 == ref) {
					return etsAwaitKeys(alWrap((n - 1)), ref, dl, etsPrependKeys(ks, acc))
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyOk); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyVal); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyBool); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyInt); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyMany); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			if __xar_v, ok := __xar_m.(EtsReplyErr); ok {
				r2 := __xar_v.Ref
				_ = r2
				if (r2 == ref) {
					return acc
				} else {
					return etsAwaitKeys(n, ref, dl, acc)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Collect all live string keys across all shards via 1-RTT parallel fan-out.
// !caps: (!io !actors)
func etsKeys(tbl EtsTable) []string {
	var me AlPid[EtsShardReply] = self()
	ref_2 := etsFreshRef()
	dl := etsDeadline()
	sent := etsFanoutKeys(etstableShardVec(tbl), 0, etstableNShards(tbl), me, ref_2, dl, 0)
	if (sent <= 0) {
		return nil
	} else {
		return etsAwaitKeys(sent, ref_2, dl, nil)
	}
}

// Send stop signal to each string shard actor.
// local
// !caps: !actors
func etsStopVec(svec []AlPid[EtsShardCmd], i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		send(alVecRef(svec, i), EtsCmdStop{})
		return etsStopVec(svec, alWrap((i + 1)), n)
	}
}

// Delete the entire string ETS table by stopping every shard actor asynchronously.
// !caps: !actors
func etsDeleteTable(tbl EtsTable) bool {
	return etsStopVec(etstableShardVec(tbl), 0, etstableNShards(tbl))
}

// Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
// !caps: (!io !actors)
func etsI64NewCap(nShards int64, initShardCap int64) EtsI64Table {
	return i64m.etsI64NewCap(nShards, initShardCap)
}

// Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
// !caps: (!io !actors)
func etsI64New(nShards int64) EtsI64Table {
	return i64m.etsI64New(nShards)
}

// Insert or update a persistent i64 key-value pair (cancels any prior TTL).
// !caps: (!io !actors)
func etsI64Put(tbl EtsI64Table, key int64, val int64) bool {
	return i64m.etsI64Put(tbl, key, val)
}

// Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
// !caps: (!io !actors)
func etsI64PutTtl(tbl EtsI64Table, key int64, val int64, ttlMs int64) bool {
	return i64m.etsI64PutTtl(tbl, key, val, ttlMs)
}

// Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
// !caps: (!io !actors)
func etsI64Get(tbl EtsI64Table, key int64) *int64 {
	return i64m.etsI64Get(tbl, key)
}

// Check whether a live i64 key exists in the packed table.
// !caps: (!io !actors)
func etsI64Has(tbl EtsI64Table, key int64) bool {
	return i64m.etsI64Has(tbl, key)
}

// Delete an i64 key via backward-shift deletion with hysteresis auto-shrink.
// !caps: (!io !actors)
func etsI64Del(tbl EtsI64Table, key int64) bool {
	return i64m.etsI64Del(tbl, key)
}

// Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
// !caps: (!io !actors)
func etsI64Ttl(tbl EtsI64Table, key int64) int64 {
	return i64m.etsI64Ttl(tbl, key)
}

// Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
// !caps: (!io !actors)
func etsI64Incr(tbl EtsI64Table, key int64, delta int64) *int64 {
	return i64m.etsI64Incr(tbl, key, delta)
}

// Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter.
// !caps: (!io !actors)
func etsI64PutMany(tbl EtsI64Table, keys []int64, vals []int64) bool {
	return i64m.etsI64PutMany(tbl, keys, vals)
}

// Read packed i64-vec keys across shards in parallel via O(N) chunked scatter.
// !caps: (!io !actors)
func etsI64GetMany(tbl EtsI64Table, keys []int64) *struct{ Head []int64; Tail []int64 } {
	return i64m.etsI64GetMany(tbl, keys)
}

// Return the total number of live entries across all packed i64 shards via 1-RTT fan-out.
// !caps: (!io !actors)
func etsI64Size(tbl EtsI64Table) int64 {
	return i64m.etsI64Size(tbl)
}

// Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
// !caps: (!io !actors)
func etsI64ExpireNow(tbl EtsI64Table) int64 {
	return i64m.etsI64ExpireNow(tbl)
}

// Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
// !caps: !actors
func etsI64DeleteTable(tbl EtsI64Table) bool {
	return i64m.etsI64DeleteTable(tbl)
}

// Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
// !caps: (!io !actors)
func etsSelfCheckStale() bool {
	var meS AlPid[EtsShardReply] = self()
	var meT AlPid[AlSym] = self()
	st := etsNew(2)
	etsPut(st, "k", "real")
	send(meT, alSym("keep-str"))
	send(meS, EtsReplyVal{Ref: 1, Val: "stale-1"})
	send(meS, EtsReplyOk{Ref: 2})
	g1 := alEqual(etsGet(st, "k"), "real")
	kept := func() any {
		__xar_msg := alRecvTimeout(500) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (__xar_m == alSym("keep-str")) {
				return true
			}
			return nil
		}
	}()
	etsDeleteTable(st)
	return (alTruthy(g1) && alTruthy(kept) && alTruthy(i64m.i64SelfCheckStale()))
}

