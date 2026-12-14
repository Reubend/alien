// [Alien pure view (go) | 88 fns, 6 structs | 21 effectful]
// effects: spawn=3
package acr_raft_store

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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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

// module acr_raft_store

// export: walentry, make-walentry, walentry-term, walentry-index, walentry-tag, walentry-key, walentry-v1, walentry-v2, raftrecovered, make-raftrecovered, raftrecovered-term, raftrecovered-voted-for, raftrecovered-voters, raftrecovered-snap-index, raftrecovered-snap-term, raftrecovered-snap-voters, raftrecovered-snap-kv, raftrecovered-entries, raftrecovered-truncated-tail, raftstorereply, storeack, storerecres, raftstoremsg, storeinitnode, storesavemeta, storeappend, storetruncate, storesavesnap, storeclosenode, storeshutdown, voters-init, voters-has, voters-add, voters-rem, parse-node-id, map-copy-range, map-drop-range, raft-store-node-dir, raft-store-recover-dir, raft-store-actor-start

// import result

// One serializable Raft log entry stored in wal.bin.
type WalEntry struct {
	Term int64
	Index int64
	Tag AlSym
	Key string
	V1 string
	V2 string
}

func makeWalentry(term int64, index int64, tag AlSym, key string, v1 string, v2 string) WalEntry {
	return WalEntry{Term: term, Index: index, Tag: tag, Key: key, V1: v1, V2: v2}
}

// Full persistent state recovered from a replica's on-disk data directory.
type RaftRecovered struct {
	Term int64
	VotedFor *int64
	Voters []int64
	SnapIndex int64
	SnapTerm int64
	SnapVoters []int64
	SnapKv map[string]string
	Entries []WalEntry
	TruncatedTail bool
}

func makeRaftrecovered(term int64, votedFor *int64, voters []int64, snapIndex int64, snapTerm int64, snapVoters []int64, snapKv map[string]string, entries []WalEntry, truncatedTail bool) RaftRecovered {
	return RaftRecovered{Term: term, VotedFor: votedFor, Voters: voters, SnapIndex: snapIndex, SnapTerm: snapTerm, SnapVoters: snapVoters, SnapKv: snapKv, Entries: entries, TruncatedTail: truncatedTail}
}

// Synchronous replies sent by the cluster storage actor back to replicas and router.
type RaftStoreReply interface {
	isRaftStoreReply()
}

type StoreAck struct {
	Ok bool
	Err string
}

func (StoreAck) isRaftStoreReply() {}

type StoreRecRes struct {
	Res Result[RaftRecovered, string]
}

func (StoreRecRes) isRaftStoreReply() {}

// Commands accepted by the per-cluster durable storage actor.
type RaftStoreMsg interface {
	isRaftStoreMsg()
}

type StoreInitNode struct {
	NodeId int64
	DefaultVoters []int64
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreInitNode) isRaftStoreMsg() {}

type StoreSaveMeta struct {
	NodeId int64
	Term int64
	VotedFor *int64
	Voters []int64
	BaseVoters []int64
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreSaveMeta) isRaftStoreMsg() {}

type StoreAppend struct {
	NodeId int64
	Entries []WalEntry
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreAppend) isRaftStoreMsg() {}

type StoreTruncate struct {
	NodeId int64
	KeepIndex int64
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreTruncate) isRaftStoreMsg() {}

type StoreSaveSnap struct {
	NodeId int64
	Term int64
	VotedFor *int64
	Voters []int64
	SnapIndex int64
	SnapTerm int64
	SnapVoters []int64
	SnapKv map[string]string
	RemEntries []WalEntry
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreSaveSnap) isRaftStoreMsg() {}

type StoreCloseNode struct {
	NodeId int64
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreCloseNode) isRaftStoreMsg() {}

type StoreShutdown struct {
	ReplyTo AlPid[RaftStoreReply]
}

func (StoreShutdown) isRaftStoreMsg() {}

// Build initial sorted voter list (i ... n-1).
// local
func votersInitLoop(i int64, n int64, acc []int64) []int64 {
	if (i >= n) {
		return reverse(acc)
	} else {
		return votersInitLoop(alWrap((i + 1)), n, alCons(i, acc))
	}
}

// Build initial voter list (0 1 ... n-1) for n nodes.
func votersInit(n int64) []int64 {
	return votersInitLoop(0, n, nil)
}

// True when id is present in voter list vs.
func votersHas(vs []int64, id int64) bool {
	if (vs == nil) {
		return nil
	} else if (alHead(vs) == id) {
		return true
	} else {
		return votersHas(alTail(vs), id)
	}
}

// Reverse-prepend an i64 prefix onto tail in O(1) stack.
// local
func revI64Onto(pre []int64, tail []int64) []int64 {
	if (pre == nil) {
		return tail
	} else {
		return revI64Onto(alTail(pre), alCons(alHead(pre), tail))
	}
}

// Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack).
// local
func votersAddGo(vs []int64, id int64, pre []int64) []int64 {
	if (vs == nil) {
		return revI64Onto(pre, []any{id})
	} else if (alHead(vs) == id) {
		return revI64Onto(pre, vs)
	} else if (id < alHead(vs)) {
		return revI64Onto(pre, alCons(id, vs))
	} else {
		return votersAddGo(alTail(vs), id, alCons(alHead(vs), pre))
	}
}

// Insert id into sorted voter list vs without duplicates.
func votersAdd(vs []int64, id int64) []int64 {
	return votersAddGo(vs, id, nil)
}

// Tail-recursive removal of id from voter list vs (O(1) stack).
// local
func votersRemGo(vs []int64, id int64, pre []int64) []int64 {
	if (vs == nil) {
		return reverse(pre)
	} else if (alHead(vs) == id) {
		return revI64Onto(pre, alTail(vs))
	} else {
		return votersRemGo(alTail(vs), id, alCons(alHead(vs), pre))
	}
}

// Remove id from voter list vs.
func votersRem(vs []int64, id int64) []int64 {
	return votersRemGo(vs, id, nil)
}

// Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed.
// local
func parseNodeIdLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return -1
			} else {
				return parseNodeIdLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return -1
		}
	}
}

// Parse node ID from config entry key string, returning -1 if invalid.
func parseNodeId(s string) int64 {
	if (alLen(s) == 0) {
		return -1
	} else {
		return parseNodeIdLoop(s, 0, alLen(s), 0)
	}
}

// Encode an unsigned 16-bit integer as 2 big-endian bytes.
// local
func encU16(v int64) string {
	return alCat(bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255)))
}

// Encode an unsigned 32-bit integer as 4 big-endian bytes.
// local
func encU32(v int64) string {
	return alCat(bytesByte((alShr(v, 24) & 255)), bytesByte((alShr(v, 16) & 255)), bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255)))
}

// Encode a 64-bit integer as 8 big-endian bytes.
// local
func encI64(v int64) string {
	return alCat(encU32((alShr(v, 32) & 4294967295)), encU32((v & 4294967295)))
}

// Decode an unsigned 16-bit big-endian integer at off.
// local
func decU16(s string, off int64) int64 {
	return (alWrap(alShl(alAt(s, off), 8)) | alAt(s, alWrap((off + 1))))
}

// Decode an unsigned 32-bit big-endian integer at off.
// local
func decU32(s string, off int64) int64 {
	return (alWrap(alShl(alAt(s, off), 24)) | (alWrap(alShl(alAt(s, alWrap((off + 1))), 16)) | (alWrap(alShl(alAt(s, alWrap((off + 2))), 8)) | alAt(s, alWrap((off + 3))))))
}

// Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60.
// local
func decU60(s string, off int64) int64 {
	hi := decU32(s, off)
	lo := decU32(s, alWrap((off + 4)))
	if (hi >= 268435456) {
		return -1
	} else {
		return (alWrap(alShl(hi, 32)) | lo)
	}
}

// Encode a length-prefixed (u32) byte string.
// local
func encStr(s string) string {
	return alCat(encU32(alLen(s)), s)
}

// Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil.
// local
func decStr(s string, off int64, end int64) *struct{ Head string; Tail int64 } {
	if (alWrap((off + 4)) > end) {
		return nil
	} else {
		n := decU32(s, off)
		s0 := alWrap((off + 4))
		s1 := alWrap((s0 + n))
		if ((n < 0) || (s1 > end)) {
			return nil
		} else {
			return alCons(alSub(s, s0, s1), s1)
		}
	}
}

// Encode a list of i64 voter IDs with a leading u32 count.
// local
func encI64List(xs []int64, acc []string) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return encI64List(alTail(xs), alCons(encI64(alHead(xs)), acc))
	}
}

// Encode voter list with count prefix.
// local
func encVoters(vs []int64) string {
	return alCat(encU32(alLen(vs)), encI64List(vs, nil))
}

// Decode count non-negative 60-bit voter IDs starting at off.
// local
func decVotersLoop(s string, off int64, end int64, rem int64, acc []int64) *struct{ Head []int64; Tail int64 } {
	if (rem == 0) {
		return alCons(reverse(acc), off)
	} else if (alWrap((off + 8)) > end) {
		return nil
	} else {
		vid := decU60(s, off)
		if (vid < 0) {
			return nil
		} else {
			return decVotersLoop(s, alWrap((off + 8)), end, alWrap((rem - 1)), alCons(vid, acc))
		}
	}
}

// Decode a count-prefixed voter list at off.
// local
func decVoters(s string, off int64, end int64) *struct{ Head []int64; Tail int64 } {
	if (alWrap((off + 4)) > end) {
		return nil
	} else {
		cnt := decU32(s, off)
		if ((cnt < 0) || (cnt > 4096)) {
			return nil
		} else {
			return decVotersLoop(s, alWrap((off + 4)), end, cnt, nil)
		}
	}
}

// Encode a single WalEntry into binary bytes.
// local
func encWalEntry(e WalEntry) string {
	ts := alStr(walentryTag(e))
	return alCat(encI64(walentryTerm(e)), encI64(walentryIndex(e)), encU16(alLen(ts)), ts, encStr(walentryKey(e)), encStr(walentryV1(e)), encStr(walentryV2(e)))
}

// Map serialized tag string back to a canonical Raft command symbol, or nil on unknown tags.
// local
func tagFromStr(s string) *AlSym {
	if alEqual(s, "put") {
		return alSym("put")
	} else if alEqual(s, "del") {
		return alSym("del")
	} else if alEqual(s, "cas") {
		return alSym("cas")
	} else if alEqual(s, "noop") {
		return alSym("noop")
	} else if alEqual(s, "cfg-add") {
		return alSym("cfg-add")
	} else if alEqual(s, "cfg-rem") {
		return alSym("cfg-rem")
	} else {
		return nil
	}
}

// Decode one WalEntry at off within [off, end), enforcing non-negative term, index >= 1, and known command tag.
// local
func decWalEntry(s string, off int64, end int64) *struct{ Head WalEntry; Tail int64 } {
	if (alWrap((off + 18)) > end) {
		return nil
	} else {
		tm := decU60(s, off)
		idx := decU60(s, alWrap((off + 8)))
		tlen := decU16(s, alWrap((off + 16)))
		tEnd := alWrap((alWrap((off + 18)) + tlen))
		if ((tm < 0) || (idx < 1) || (tEnd > end)) {
			return nil
		} else {
			tag := tagFromStr(alSub(s, alWrap((off + 18)), tEnd))
			if (tag == nil) {
				return nil
			} else {
				kr := decStr(s, tEnd, end)
				if (kr == nil) {
					return nil
				} else {
					v1r := decStr(s, alTail(kr), end)
					if (v1r == nil) {
						return nil
					} else {
						v2r := decStr(s, alTail(v1r), end)
						if (v2r == nil) {
							return nil
						} else {
							return alCons(makeWalentry(tm, idx, tag, alHead(kr), alHead(v1r), alHead(v2r)), alTail(v2r))
						}
					}
				}
			}
		}
	}
}

// Encode a list of WalEntry records.
// local
func encEntriesLoop(es []WalEntry, acc []string) string {
	if (es == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return encEntriesLoop(alTail(es), alCons(encWalEntry(alHead(es)), acc))
	}
}

// Decode rem WalEntry records starting at off.
// local
func decEntriesLoop(s string, off int64, end int64, rem int64, acc []WalEntry) *struct{ Head []WalEntry; Tail int64 } {
	if (rem == 0) {
		return alCons(reverse(acc), off)
	} else {
		er := decWalEntry(s, off, end)
		if (er == nil) {
			return nil
		} else {
			return decEntriesLoop(s, alTail(er), end, alWrap((rem - 1)), alCons(alHead(er), acc))
		}
	}
}

// Append a 4-byte big-endian CRC32C checksum over payload.
// local
func sealCrc(payload string) string {
	return alCat(payload, encU32(bytesCrc32c(payload, 0, alLen(payload))))
}

// Verify trailing 4-byte big-endian CRC32C checksum of blob.
// local
func verifyCrc(blob string) bool {
	n := alLen(blob)
	return ((n >= 4) && (bytesCrc32c(blob, 0, alWrap((n - 4))) == decU32(blob, alWrap((n - 4)))))
}

// Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32).
// local
func walInitCrc() int64 {
	return 1381452850
}

// Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body.
// local
func walBodyCrc(prevCrc int64, lenBe string, body string) int64 {
	buf := alCat("RWLF", encU32(prevCrc), lenBe, body)
	return bytesCrc32c(buf, 0, alLen(buf))
}

// Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc).
// local
func frameWalRec(prevCrc int64, body string) struct{ Head string; Tail int64 } {
	lbe := encU32(alLen(body))
	crc := walBodyCrc(prevCrc, lbe, body)
	return struct{ Head string; Tail int64 }{Head: alCat(lbe, encU32(crc), body), Tail: crc}
}

// Encode hard-state body shared by meta.bin and WAL-META records.
// local
func encMetaBody(term int64, votedFor *int64, voters []int64) string {
	return alCat(encI64(term), bytesByte(func() any { if (votedFor == nil) { return 0 }; return 1 }()), encI64(func() any { if (votedFor == nil) { return 0 }; return votedFor }()), encVoters(voters))
}

// Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil.
// local
func decMetaBody(s string, off int64, end int64) *[]any {
	if (alWrap((off + 17)) > end) {
		return nil
	} else {
		tm := decU60(s, off)
		hv := alAt(s, alWrap((off + 8)))
		vf := decU60(s, alWrap((off + 9)))
		vr := decVoters(s, alWrap((off + 17)), end)
		if ((vr == nil) || (tm < 0) || (hv > 1) || ((hv == 1) && (vf < 0))) {
			return nil
		} else {
			return []any{tm, func() any { if (hv == 1) { return vf }; return nil }(), alHead(vr), alTail(vr)}
		}
	}
}

// Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer.
// local
func encodeMetaFile(term int64, votedFor *int64, voters []int64, baseVoters []int64) string {
	return sealCrc(alCat("RMT1", encU32(2), encMetaBody(term, votedFor, voters), encVoters(baseVoters)))
}

// Encode KV map entries into binary bytes.
// local
func encKvLoop(kv map[string]string, ks []string, acc []string) string {
	if (ks == nil) {
		return bytesConcat(reverse(acc))
	} else {
		k := alHead(ks)
		return encKvLoop(kv, alTail(ks), alCons(alCat(encStr(k), encStr(kv[k])), acc))
	}
}

// Decode rem KV pairs starting at off into acc.
// local
func decKvLoop(s string, off int64, end int64, rem int64, acc map[string]string) *struct{ Head map[string]string; Tail int64 } {
	if (rem == 0) {
		return alCons(acc, off)
	} else {
		kr := decStr(s, off, end)
		if (kr == nil) {
			return nil
		} else {
			vr := decStr(s, alTail(kr), end)
			if (vr == nil) {
				return nil
			} else {
				return decKvLoop(s, alTail(vr), end, alWrap((rem - 1)), alPut(acc, alHead(kr), alHead(vr)))
			}
		}
	}
}

// Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer.
// local
func encodeSnapFile(snapIdx int64, snapTerm int64, snapVoters []int64, kv map[string]string) string {
	ks := mapKeys(kv)
	return sealCrc(alCat("RSN1", encI64(snapIdx), encI64(snapTerm), encVoters(snapVoters), encU32(alLen(ks)), encKvLoop(kv, ks, nil)))
}

// Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing.
// local
func walHeader() string {
	return alCat("RWL2", encU32(2))
}

// Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc).
// local
func encodeWalMeta(prevCrc int64, term int64, votedFor *int64, voters []int64) struct{ Head string; Tail int64 } {
	return frameWalRec(prevCrc, alCat(bytesByte(1), encMetaBody(term, votedFor, voters)))
}

// Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc).
// local
func encodeWalAppend(prevCrc int64, entries []WalEntry) struct{ Head string; Tail int64 } {
	return frameWalRec(prevCrc, alCat(bytesByte(2), encU32(alLen(entries)), encEntriesLoop(entries, nil)))
}

// Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc).
// local
func encodeWalTruncate(prevCrc int64, keepIndex int64) struct{ Head string; Tail int64 } {
	return frameWalRec(prevCrc, alCat(bytesByte(3), encI64(keepIndex)))
}

// Per-node storage subdirectory path "<data-dir>/node-<id>".
func raftStoreNodeDir(dataDir string, nodeId int64) string {
	return alCat(dataDir, "/node-", alStr(nodeId))
}

// Best-effort create directory path, ignoring EEXIST.
// local
// !caps: (!fs !try)
func ensureDir(path string) bool {
	_ = xaTry(
		func() bool {
			return sysMkdir(path)
		},
	)
	return true
}

// Write all bytes of data to fd at offset off, looping on short writes.
// local
// !caps: !fs
func pwriteAll(fd int64, data string, off int64) bool {
	n := alLen(data)
	if (n == 0) {
		return true
	} else {
		w := fdPwrite(fd, data, off)
		if (w <= 0) {
			return nil
		} else if (w == n) {
			return true
		} else {
			return pwriteAll(fd, alSub(data, w, n), alWrap((off + w)))
		}
	}
}

// Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
// truncate back to the pre-write size so partial bytes never remain mid-WAL.
// local
// !caps: !fs
func appendSync(fd int64, data string) bool {
	n := alLen(data)
	if (n == 0) {
		return true
	} else {
		preSz := fdSize(fd)
		if (preSz < 0) {
			return nil
		} else {
			w := fdWriteAppend(fd, data)
			if ((w == n) && (fdFdatasync(fd) >= 0)) {
				return true
			} else {
				fdFtruncate(fd, preSz)
				fdFdatasync(fd)
				return nil
			}
		}
	}
}

// Atomically write data to path via temp file -> pwrite -> fdatasync -> rename -> fsync-dir.
// local
// !caps: (!fs !try)
func writeAtomic(dir string, path string, data string) Result[bool, string] {
	tmp := alCat(path, ".tmp")
	fd := fdOpen(tmp, 86, 420)
	if (fd < 0) {
		return err(alCat("open failed: ", tmp))
	} else {
		wok := pwriteAll(fd, data, 0)
		sok := func() any { if alTruthy(wok) { return (fdFdatasync(fd) >= 0) }; return nil }()
		_ = fdClose(fd)
		if (!alTruthy(sok)) {
			return err(alCat("write/fsync failed: ", tmp))
		} else {
			rn := xaTry(
				func() bool {
					return sysRename(tmp, path)
				},
			)
			if (vecp(rn) && alEq(alAt(rn, 0), alSym("ok")) && alTruthy(alAt(rn, 1))) {
				if (fdFsyncDir(dir) >= 0) {
					return ok(true)
				} else {
					return err(alCat("fsync-dir failed: ", dir))
				}
			} else {
				return err(alCat("rename failed: ", tmp, " -> ", path))
			}
		}
	}
}

// Read entire regular file if it exists: only ENOENT (-2) yields (Ok nil); EACCES/EIO/etc fail loudly.
// local
// !caps: (!fs !try)
func readOptionalFile(path string) Result[*string, string] {
	fd := fdOpen(path, 64, 0)
	if (fd == -2) {
		return ok(nil)
	} else if (fd < 0) {
		return err(alCat("open failed (errno=", alStr(alWrap((0 - fd))), "): ", path))
	} else {
		fdClose(fd)
		r := xaTry(
			func() string {
				return readFile(path)
			},
		)
		if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
			return ok(alAt(r, 1))
		} else {
			return err(alCat("read failed: ", path))
		}
	}
}

// Truncate wal.bin at valid-end bytes and fdatasync so torn trailing bytes are removed cleanly.
// local
// !caps: !fs
func truncateWalFile(walPath string, validEnd int64) Result[bool, string] {
	fd := fdOpen(walPath, 70, 420)
	if (fd < 0) {
		return err(alCat("open for truncate failed: ", walPath))
	} else {
		ok1 := func() any { if (validEnd == 0) { return alAnd((fdFtruncate(fd, 0) >= 0), func() any { return pwriteAll(fd, walHeader(), 0) }) }; return (fdFtruncate(fd, validEnd) >= 0) }()
		ok2 := alAnd(ok1, func() any { return (fdFdatasync(fd) >= 0) })
		_ = fdClose(fd)
		if alTruthy(ok2) {
			return ok(true)
		} else {
			return err(alCat("truncate/fsync failed: ", walPath))
		}
	}
}

// Internal mutable replay accumulator threaded through WAL frames.
type ReplayAcc struct {
	Term int64
	VotedFor *int64
	Voters []int64
	Log map[int64]WalEntry
	LastIdx int64
}

func makeReplayacc(term int64, votedFor *int64, voters []int64, log map[int64]WalEntry, lastIdx int64) ReplayAcc {
	return ReplayAcc{Term: term, VotedFor: votedFor, Voters: voters, Log: log, LastIdx: lastIdx}
}

// Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs.
// local
func dropAfterKeys(ks []int64, m map[int64]WalEntry, keep int64) map[int64]WalEntry {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		return dropAfterKeys(alTail(ks), func() any { if (k > keep) { return alDel(m, k) }; return m }(), keep)
	}
}

// Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
// Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
// local
func dropAfterDense(m map[int64]WalEntry, idx int64, hi int64) map[int64]WalEntry {
	if (idx > hi) {
		return m
	} else {
		m1 := func() any { if alHas(m, idx) { return alDel(m, idx) }; return m }()
		if (idx == hi) {
			return m1
		} else {
			return dropAfterDense(m1, alWrap((idx + 1)), hi)
		}
	}
}

// Drop entries with index > keep from m in O(min(hi - keep, |m|)) time.
// local
func dropAfter(m map[int64]WalEntry, keep int64, hi int64) map[int64]WalEntry {
	if (hi <= keep) {
		return m
	} else if ((keep >= 0) && (alWrap((hi - keep)) <= alLen(m))) {
		return dropAfterDense(m, alWrap((keep + 1)), hi)
	} else {
		return dropAfterKeys(mapKeys(m), m, keep)
	}
}

// Insert WalEntry list into log map, tracking max index.
// local
func putEntriesLoop(es []WalEntry, m map[int64]WalEntry, hi int64) struct{ Head map[int64]WalEntry; Tail int64 } {
	if (es == nil) {
		return struct{ Head map[int64]WalEntry; Tail int64 }{Head: m, Tail: hi}
	} else {
		e := alHead(es)
		idx := walentryIndex(e)
		return putEntriesLoop(
			alTail(es),
			alPut(m, idx, e),
			func() any { if (idx > hi) { return idx }; return hi }(),
		)
	}
}

// Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload.
// local
func applyWalBody(acc ReplayAcc, body string) *ReplayAcc {
	n := alLen(body)
	if (n < 1) {
		return nil
	} else {
		typ := alAt(body, 0)
		if (typ == 1) {
			mr := decMetaBody(body, 1, n)
			if ((mr == nil) || (!(alAt(mr, 3) == n))) {
				return nil
			} else {
				nt := alAt(mr, 0)
				nv := alAt(mr, 1)
				nvs := alAt(mr, 2)
				ct := replayaccTerm(acc)
				cv := replayaccVotedFor(acc)
				if (nt < ct) {
					return acc
				} else if (nt > ct) {
					return makeReplayacc(nt, nv, nvs, replayaccLog(acc), replayaccLastIdx(acc))
				} else {
					return makeReplayacc(
						ct,
						func() any { if (cv == nil) { return nv }; return cv }(),
						nvs,
						replayaccLog(acc),
						replayaccLastIdx(acc),
					)
				}
			}
		} else if (typ == 2) {
			if (n < 5) {
				return nil
			} else {
				cnt := decU32(body, 1)
				er := func() any { if (cnt > 1048576) { return nil }; return decEntriesLoop(body, 5, n, cnt, nil) }()
				if ((er == nil) || (!(alTail(er) == n))) {
					return nil
				} else {
					ins := putEntriesLoop(alHead(er), replayaccLog(acc), replayaccLastIdx(acc))
					return replayaccWithLastIdx(replayaccWithLog(acc, alHead(ins)), alTail(ins))
				}
			}
		} else if (typ == 3) {
			if (!(n == 9)) {
				return nil
			} else {
				keep := decU60(body, 1)
				if (keep < 0) {
					return nil
				} else {
					m1 := dropAfter(replayaccLog(acc), keep, replayaccLastIdx(acc))
					return replayaccWithLastIdx(
						replayaccWithLog(acc, m1),
						func() any { if (keep < replayaccLastIdx(acc)) { return keep }; return replayaccLastIdx(acc) }(),
					)
				}
			}
		} else {
			return nil
		}
	}
}

// O(1) structural pre-filter checking whether data at pos can begin a valid WAL frame within [pos, n).
// local
func frameHeaderPlausibleP(data string, pos int64, n int64) bool {
	if (alWrap((pos + 9)) > n) {
		return nil
	} else {
		b0 := alAt(data, pos)
		ty := alAt(data, alWrap((pos + 8)))
		if ((b0 > 2) || (ty < 1) || (ty > 3)) {
			return nil
		} else {
			rlen := decU32(data, pos)
			rend := alWrap((alWrap((pos + 8)) + rlen))
			if ((rlen < 1) || (rlen > 33554432) || (rend > n)) {
				return nil
			} else if (ty == 3) {
				return (rlen == 9)
			} else if (ty == 1) {
				return ((rlen >= 22) &&
					(alAt(data, alWrap((pos + 17))) <= 1) &&
					alTruthy(func() any {
						vcnt := decU32(data, alWrap((pos + 26)))
						return ((vcnt >= 0) && (vcnt <= 4096) && (rlen == alWrap((22 + alWrap((vcnt * 8))))))
					}()))
			} else {
				return ((rlen >= 5) &&
					alTruthy(func() any {
						cnt := decU32(data, alWrap((pos + 9)))
						return alAnd(
							(cnt >= 0),
							func() any {
								return alAnd(
									(cnt <= 1048576),
									func() any {
										return func() any { if (cnt == 0) { return (rlen == 5) }; return (rlen >= alWrap((5 + alWrap((cnt * 30))))) }()
									},
								)
							},
						)
					}()))
			}
		}
	}
}

// True when body is a structurally well-formed WAL record payload (type 1, 2, or 3).
// local
func validWalBodyP(body string) bool {
	n := alLen(body)
	if (n < 1) {
		return nil
	} else {
		typ := alAt(body, 0)
		if (typ == 1) {
			mr := decMetaBody(body, 1, n)
			return ((!(mr == nil)) && (alAt(mr, 3) == n))
		} else if (typ == 2) {
			if (n < 5) {
				return nil
			} else {
				cnt := decU32(body, 1)
				er := func() any { if (cnt > 1048576) { return nil }; return decEntriesLoop(body, 5, n, cnt, nil) }()
				return ((!(er == nil)) && (alTail(er) == n))
			}
		} else if (typ == 3) {
			return ((n == 9) && (decU60(body, 1) >= 0))
		} else {
			return nil
		}
	}
}

// Verify a contiguous chain of chained-CRC, structurally valid WAL frames from pos to exact EOF n.
// Returns (cons status remaining-crc-budget) where status is 'found, 'miss, or 'budget-exhausted.
// local
func validFrameChainP(data string, pos int64, n int64, prevCrc int64, frames int64, budget int64) struct{ Head AlSym; Tail int64 } {
	if (pos == n) {
		return struct{ Head AlSym; Tail int64 }{Head: func() any { if (frames > 0) { return alSym("found") }; return alSym("miss") }(), Tail: budget}
	} else if (!(alTruthy(frameHeaderPlausibleP(data, pos, n)))) {
		return struct{ Head AlSym; Tail int64 }{Head: alSym("miss"), Tail: budget}
	} else {
		rlen := decU32(data, pos)
		if (budget < rlen) {
			return struct{ Head AlSym; Tail int64 }{Head: alSym("budget-exhausted"), Tail: 0}
		} else {
			bstart := alWrap((pos + 8))
			rend := alWrap((bstart + rlen))
			rcrc := decU32(data, alWrap((pos + 4)))
			body := alSub(data, bstart, rend)
			budget1 := alWrap((budget - func() any { if (rlen > 0) { return rlen }; return 1 }()))
			if ((walBodyCrc(prevCrc, alSub(data, pos, alWrap((pos + 4))), body) == rcrc) &&
				alTruthy(validWalBodyP(body))) {
				return validFrameChainP(data, rend, n, rcrc, alWrap((frames + 1)), budget1)
			} else {
				return struct{ Head AlSym; Tail int64 }{Head: alSym("miss"), Tail: budget1}
			}
		}
	}
}

// Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n.
// local
func hasValidFrameAfterLoop(data string, pos int64, n int64, prevCrc int64, crcBudget int64, stepsLeft int64) AlSym {
	if (alWrap((pos + 9)) > n) {
		return alSym("none")
	} else if ((stepsLeft <= 0) || (crcBudget <= 0)) {
		return alSym("budget-exhausted")
	} else if (!(alTruthy(frameHeaderPlausibleP(data, pos, n)))) {
		return hasValidFrameAfterLoop(data, alWrap((pos + 1)), n, prevCrc, crcBudget, alWrap((stepsLeft - 1)))
	} else {
		res := validFrameChainP(data, pos, n, prevCrc, 0, crcBudget)
		if alEq(alHead(res), alSym("found")) {
			return alSym("found")
		} else if alEq(alHead(res), alSym("budget-exhausted")) {
			return alSym("budget-exhausted")
		} else {
			return hasValidFrameAfterLoop(
				data,
				alWrap((pos + 1)),
				n,
				prevCrc,
				alTail(res),
				alWrap((stepsLeft - 1)),
			)
		}
	}
}

// Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
// Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
// local
func hasValidFrameAfter(data string, pos int64, n int64, prevCrc int64) AlSym {
	return hasValidFrameAfterLoop(data, pos, n, prevCrc, alWrap((n + 33554432)), n)
}

// Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget.
// local
func classifyTailScan(data string, off int64, n int64, rcrc int64, prevCrc int64, acc ReplayAcc, errMsg string) Result[[]any, string] {
	scan := hasValidFrameAfter(data, alWrap((off + 1)), n, rcrc)
	if alEq(scan, alSym("found")) {
		return err(errMsg)
	} else if alEq(scan, alSym("budget-exhausted")) {
		return err("wal recovery scan budget exhausted")
	} else {
		return ok([]any{acc, off, true, prevCrc})
	}
}

// Replay WAL frames from off; returns (Ok #(acc valid-end truncated-p last-crc)) or (Err msg).
// local
func replayWalLoop(data string, off int64, n int64, prevCrc int64, acc ReplayAcc) Result[[]any, string] {
	if (off == n) {
		return ok([]any{acc, off, nil, prevCrc})
	} else if (alWrap((n - off)) < 8) {
		return ok([]any{acc, off, true, prevCrc})
	} else {
		rlen := decU32(data, off)
		rcrc := decU32(data, alWrap((off + 4)))
		bodyStart := alWrap((off + 8))
		if ((rlen <= 0) || (rlen > 33554432) || (alWrap((bodyStart + rlen)) > n)) {
			return classifyTailScan(
				data,
				off,
				n,
				rcrc,
				prevCrc,
				acc,
				alCat("corrupted mid-wal frame length at offset ", alStr(off)),
			)
		} else {
			recEnd := alWrap((bodyStart + rlen))
			body := alSub(data, bodyStart, recEnd)
			actual := walBodyCrc(prevCrc, alSub(data, off, alWrap((off + 4))), body)
			if (!(actual == rcrc)) {
				if (recEnd == n) {
					return classifyTailScan(
						data,
						off,
						n,
						rcrc,
						prevCrc,
						acc,
						alCat("corrupted wal frame crc at offset ", alStr(off)),
					)
				} else {
					return err(alCat("corrupted wal frame crc at offset ", alStr(off)))
				}
			} else {
				acc1 := applyWalBody(acc, body)
				if (acc1 == nil) {
					if (recEnd == n) {
						return classifyTailScan(
							data,
							off,
							n,
							rcrc,
							prevCrc,
							acc,
							alCat("corrupted wal record body at offset ", alStr(off)),
						)
					} else {
						return err(alCat("corrupted wal record body at offset ", alStr(off)))
					}
				} else {
					return replayWalLoop(data, recEnd, n, rcrc, acc1)
				}
			}
		}
	}
}

// Collect map keys strictly greater than snap-idx.
// local
func postSnapKeys(ks []int64, snapIdx int64, acc []int64) []int64 {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return postSnapKeys(
			alTail(ks),
			snapIdx,
			func() any { if (k > snapIdx) { return alCons(k, acc) }; return acc }(),
		)
	}
}

// Reverse-append xs onto tail.
// local
func revAppendI64s(xs []int64, tail []int64) []int64 {
	if (xs == nil) {
		return tail
	} else {
		return revAppendI64s(alTail(xs), alCons(alHead(xs), tail))
	}
}

// Split list xs into two halves (a . b) for O(n log n) merge sort.
// local
func splitI64s(xs []int64, a []int64, b []int64) struct{ Head []int64; Tail []int64 } {
	if (xs == nil) {
		return struct{ Head []int64; Tail []int64 }{Head: a, Tail: b}
	} else {
		return splitI64s(alTail(xs), b, alCons(alHead(xs), a))
	}
}

// Merge two ascending i64 lists tail-recursively.
// local
func mergeI64s(a []int64, b []int64, acc []int64) []int64 {
	if (a == nil) {
		return revAppendI64s(acc, b)
	} else if (b == nil) {
		return revAppendI64s(acc, a)
	} else if (alHead(a) <= alHead(b)) {
		return mergeI64s(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return mergeI64s(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Sort an i64 list in ascending order in O(n log n).
// local
func sortI64s(xs []int64) []int64 {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		sp := splitI64s(xs, nil, nil)
		return mergeI64s(sortI64s(alHead(sp)), sortI64s(alTail(sp)), nil)
	}
}

// Gather WalEntry records for sorted ascending indices ks.
// local
func collectByKeys(m map[int64]WalEntry, ks []int64, acc []WalEntry) []WalEntry {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return collectByKeys(m, alTail(ks), alCons(m[alHead(ks)], acc))
	}
}

// Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
// Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
// local
func collectPostSnapDense(m map[int64]WalEntry, idx int64, hi int64, acc []WalEntry) []WalEntry {
	if (idx > hi) {
		return reverse(acc)
	} else {
		acc1 := func() any { if alHas(m, idx) { return alCons(m[idx], acc) }; return acc }()
		if (idx == hi) {
			return reverse(acc1)
		} else {
			return collectPostSnapDense(m, alWrap((idx + 1)), hi, acc1)
		}
	}
}

// Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback.
// local
func collectPostSnap(m map[int64]WalEntry, snapIdx int64, hi int64) []WalEntry {
	if ((hi <= snapIdx) || (alLen(m) == 0)) {
		return nil
	} else if ((snapIdx >= 0) && (alWrap((hi - snapIdx)) <= alWrap((2 * alLen(m))))) {
		return collectPostSnapDense(m, alWrap((snapIdx + 1)), hi, nil)
	} else {
		return collectByKeys(m, sortI64s(postSnapKeys(mapKeys(m), snapIdx, nil)), nil)
	}
}

// Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err.
// local
func decodeSnapFile(blob string) Result[[]any, string] {
	n := alLen(blob)
	if ((n < 28) || (!(alEqual(alSub(blob, 0, 4), "RSN1"))) || (!alTruthy(verifyCrc(blob)))) {
		return err("corrupted snap.bin header or crc")
	} else {
		end := alWrap((n - 4))
		sidx := decU60(blob, 4)
		stm := decU60(blob, 12)
		vr := decVoters(blob, 20, end)
		if ((sidx < 0) || (stm < 0) || (vr == nil) || (alWrap((alTail(vr) + 4)) > end)) {
			return err("corrupted snap.bin voters")
		} else {
			kcnt := decU32(blob, alTail(vr))
			kvr := decKvLoop(blob, alWrap((alTail(vr) + 4)), end, kcnt, map[any]any{})
			if ((kvr == nil) || (!(alTail(kvr) == end))) {
				return err("corrupted snap.bin kv payload")
			} else {
				return ok([]any{sidx, stm, alHead(vr), alHead(kvr)})
			}
		}
	}
}

// Decode meta.bin bytes (v1 or v2 with immutable base-voters) into #(term voted-for voters base-voters) or Err.
// local
func decodeMetaFile(blob string) Result[[]any, string] {
	n := alLen(blob)
	if ((n < 29) || (!(alEqual(alSub(blob, 0, 4), "RMT1"))) || (!alTruthy(verifyCrc(blob)))) {
		return err("corrupted meta.bin header or crc")
	} else {
		ver := decU32(blob, 4)
		end := alWrap((n - 4))
		if (ver == 1) {
			mr := decMetaBody(blob, 8, end)
			if ((mr == nil) || (!(alAt(mr, 3) == end))) {
				return err("corrupted meta.bin body")
			} else {
				return ok([]any{alAt(mr, 0), alAt(mr, 1), alAt(mr, 2), nil})
			}
		} else if (ver == 2) {
			mr := decMetaBody(blob, 8, end)
			if (mr == nil) {
				return err("corrupted meta.bin body")
			} else {
				br := decVoters(blob, alAt(mr, 3), end)
				if ((br == nil) || (!(alTail(br) == end))) {
					return err("corrupted meta.bin base-voters")
				} else {
					return ok([]any{alAt(mr, 0), alAt(mr, 1), alAt(mr, 2), alHead(br)})
				}
			}
		} else {
			return err("unsupported meta.bin version")
		}
	}
}

// Internal recovery helper returning (Ok (cons RaftRecovered last-wal-crc)) or (Err msg).
// local
// !caps: (!fs !try)
func recoverDirWithCrc(dir string, defaultVoters []int64) Result[struct{ Head RaftRecovered; Tail int64 }, string] {
	sr := readOptionalFile(alCat(dir, "/snap.bin"))
	_ = sr
	if false {
		return err(e)
	}
	if false {
		snapRes := func() any { if (sblob == nil) { return ok([]any{0, 0, defaultVoters, map[any]any{}}) }; return decodeSnapFile(sblob) }()
		_ = snapRes
		if false {
			return err(e)
		}
		if false {
			mr := readOptionalFile(alCat(dir, "/meta.bin"))
			_ = mr
			if false {
				return err(e)
			}
			if false {
				metaRes := func() any { if (mblob == nil) { return ok([]any{0, nil, alAt(sp0, 2), alAt(sp0, 2)}) }; return decodeMetaFile(mblob) }()
				_ = metaRes
				if false {
					return err(e)
				}
				if false {
					baseVs := func() any { if ((sblob == nil) && (!(alAt(mp, 3) == nil))) { return alAt(mp, 3) }; return alAt(sp0, 2) }()
					sp := []any{alAt(sp0, 0), alAt(sp0, 1), baseVs, alAt(sp0, 3)}
					return recoverWalStage(dir, sp, []any{alAt(mp, 0), alAt(mp, 1), alAt(mp, 2)})
				}
				panic("non-exhaustive")
			}
			panic("non-exhaustive")
		}
		panic("non-exhaustive")
	}
	panic("non-exhaustive")
}

// Replay snapshot + metadata + WAL from dir, truncating any torn tail and rejecting mid-file corruption.
// !caps: (!fs !try)
func raftStoreRecoverDir(dir string, defaultVoters []int64) Result[RaftRecovered, string] {
	_ = recoverDirWithCrc(dir, defaultVoters)
	if false {
		return err(e)
	}
	if false {
		return ok(alHead(pr))
	}
	panic("non-exhaustive")
}

// Stage 2 of recovery: replay wal.bin on top of decoded snapshot sp and metadata mp, returning last CRC.
// local
// !caps: (!fs !try)
func recoverWalStage(dir string, sp []any, mp []any) Result[struct{ Head RaftRecovered; Tail int64 }, string] {
	walPath := alCat(dir, "/wal.bin")
	wr := readOptionalFile(walPath)
	acc0 := makeReplayacc(alAt(mp, 0), alAt(mp, 1), alAt(mp, 2), map[any]any{}, alAt(sp, 0))
	icrc := walInitCrc()
	_ = wr
	if false {
		return err(e)
	}
	if false {
		if ((wblob == nil) || (alLen(wblob) == 0)) {
			return ok(
				alCons(makeRaftrecovered(
					alAt(mp, 0),
					alAt(mp, 1),
					alAt(mp, 2),
					alAt(sp, 0),
					alAt(sp, 1),
					alAt(sp, 2),
					alAt(sp, 3),
					nil,
					nil,
				), icrc),
			)
		} else if (alLen(wblob) < 8) {
			_ = truncateWalFile(walPath, 0)
			if false {
				return err(e)
			}
			if false {
				return ok(
					alCons(makeRaftrecovered(
						alAt(mp, 0),
						alAt(mp, 1),
						alAt(mp, 2),
						alAt(sp, 0),
						alAt(sp, 1),
						alAt(sp, 2),
						alAt(sp, 3),
						nil,
						true,
					), icrc),
				)
			}
			panic("non-exhaustive")
		} else if ((!(alEqual(alSub(wblob, 0, 4), "RWL2"))) || (!(decU32(wblob, 4) == 2))) {
			return err("corrupted wal.bin magic header")
		} else {
			_ = replayWalLoop(wblob, 8, alLen(wblob), icrc, acc0)
			if false {
				return err(e)
			}
			if false {
				acc1 := alAt(res, 0)
				validEnd := alAt(res, 1)
				truncP := alAt(res, 2)
				lastCrc := alAt(res, 3)
				trOk := func() any { if alTruthy(truncP) { return truncateWalFile(walPath, validEnd) }; return ok(true) }()
				_ = trOk
				if false {
					return err(e)
				}
				if false {
					es := collectPostSnap(replayaccLog(acc1), alAt(sp, 0), replayaccLastIdx(acc1))
					return ok(
						alCons(makeRaftrecovered(
							replayaccTerm(acc1),
							replayaccVotedFor(acc1),
							replayaccVoters(acc1),
							alAt(sp, 0),
							alAt(sp, 1),
							alAt(sp, 2),
							alAt(sp, 3),
							es,
							truncP,
						), lastCrc),
					)
				}
				panic("non-exhaustive")
			}
			panic("non-exhaustive")
		}
	}
	panic("non-exhaustive")
}

// Per-cluster open WAL descriptors and latest chained-CRC per node.
type StoreHandles struct {
	Fds map[int64]int64
	Crcs map[int64]int64
}

func makeStorehandles(fds map[int64]int64, crcs map[int64]int64) StoreHandles {
	return StoreHandles{Fds: fds, Crcs: crcs}
}

// Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file.
// local
// !caps: !fs
func openWalAppend(dir string) int64 {
	wpath := alCat(dir, "/wal.bin")
	fd := fdOpen(wpath, 102, 420)
	if (fd < 0) {
		return -1
	} else {
		sz := fdSize(fd)
		if (sz == 0) {
			if (alTruthy(appendSync(fd, walHeader())) && (fdFsyncDir(dir) >= 0)) {
				return fd
			} else {
				fdClose(fd)
				return -1
			}
		} else {
			return fd
		}
	}
}

// Close an open WAL fd and drop its cached chain CRC for node-id if present.
// local
// !caps: !fs
func closeNodeHandle(h StoreHandles, nodeId int64) StoreHandles {
	fds := storehandlesFds(h)
	crcs := storehandlesCrcs(h)
	if alHas(fds, nodeId) {
		fd := alGet(fds, nodeId)
		if (fd >= 0) {
			fdClose(fd)
		} else {
			_ = 0
		}
		return makeStorehandles(
			alDel(fds, nodeId),
			func() any { if alHas(crcs, nodeId) { return alDel(crcs, nodeId) }; return crcs }(),
		)
	} else {
		return makeStorehandles(
			fds,
			func() any { if alHas(crcs, nodeId) { return alDel(crcs, nodeId) }; return crcs }(),
		)
	}
}

// Close all open WAL fds on shutdown.
// local
// !caps: !fs
func closeAllFds(fds map[int64]int64, ks []int64) bool {
	if (ks == nil) {
		return true
	} else {
		fd := fds[alHead(ks)]
		if (fd >= 0) {
			fdClose(fd)
		} else {
			_ = 0
		}
		return closeAllFds(fds, alTail(ks))
	}
}

// Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd.
// local
// !caps: (!fs !actors !try)
func handleInitNode(dataDir string, h StoreHandles, nodeId int64, defaultVoters []int64, replyTo AlPid[RaftStoreReply]) StoreHandles {
	ensureDir(dataDir)
	ndir := raftStoreNodeDir(dataDir, nodeId)
	_ = ensureDir(ndir)
	h0 := closeNodeHandle(h, nodeId)
	_ = recoverDirWithCrc(ndir, defaultVoters)
	if false {
		send(replyTo, StoreRecRes{Res: err(e)})
		return h0
	}
	if false {
		rec := alHead(pr)
		lastCrc := alTail(pr)
		mpath := alCat(ndir, "/meta.bin")
		mexist := readOptionalFile(mpath)
		initMetaRes := func() any {
			_ = mexist
			if false {
				return err(e)
			}
			if false {
				return writeAtomic(
					ndir,
					mpath,
					encodeMetaFile(
						raftrecoveredTerm(rec),
						raftrecoveredVotedFor(rec),
						raftrecoveredVoters(rec),
						raftrecoveredSnapVoters(rec),
					),
				)
			}
			if false {
				return ok(true)
			}
			return nil
		}()
		_ = initMetaRes
		if false {
			send(replyTo, StoreRecRes{Res: err(e)})
			return h0
		}
		if false {
			fd := openWalAppend(ndir)
			if (fd < 0) {
				send(replyTo, StoreRecRes{Res: err(alCat("failed to open wal.bin in ", ndir))})
				return h0
			} else {
				send(replyTo, StoreRecRes{Res: ok(rec)})
				return makeStorehandles(
					alPut(storehandlesFds(h0), nodeId, fd),
					alPut(storehandlesCrcs(h0), nodeId, lastCrc),
				)
			}
		}
		panic("non-exhaustive")
	}
	panic("non-exhaustive")
}

// Handle StoreSaveSnap: atomic snap.bin + atomic meta.bin + atomic compacted wal.bin rewrite.
// Keeps the old WAL fd and chain CRC intact until the replacement wal.bin is atomically renamed and reopened.
// local
// !caps: (!fs !actors !try)
func handleSaveSnap(dataDir string, h StoreHandles, nodeId int64, term int64, votedFor *int64, voters []int64, sidx int64, sterm int64, svoters []int64, skv map[string]string, rem []WalEntry, replyTo AlPid[RaftStoreReply]) StoreHandles {
	ndir := raftStoreNodeDir(dataDir, nodeId)
	sbytes := encodeSnapFile(sidx, sterm, svoters, skv)
	_ = writeAtomic(ndir, alCat(ndir, "/snap.bin"), sbytes)
	if false {
		send(replyTo, StoreAck{Ok: nil, Err: e})
		return h
	}
	if false {
		mbytes := encodeMetaFile(term, votedFor, voters, svoters)
		_ = writeAtomic(ndir, alCat(ndir, "/meta.bin"), mbytes)
		if false {
			send(replyTo, StoreAck{Ok: nil, Err: e})
			return h
		}
		if false {
			mfr := encodeWalMeta(walInitCrc(), term, votedFor, voters)
			afr := func() any { if (rem == nil) { return alCons("", alTail(mfr)) }; return encodeWalAppend(alTail(mfr), rem) }()
			wbytes := alCat(walHeader(), alHead(mfr), alHead(afr))
			finalCrc := alTail(afr)
			_ = writeAtomic(ndir, alCat(ndir, "/wal.bin"), wbytes)
			if false {
				send(replyTo, StoreAck{Ok: nil, Err: e})
				return h
			}
			if false {
				newFd := openWalAppend(ndir)
				if (newFd < 0) {
					h0 := closeNodeHandle(h, nodeId)
					send(replyTo, StoreAck{Ok: nil, Err: "reopen wal failed"})
					return h0
				} else {
					h0 := closeNodeHandle(h, nodeId)
					send(replyTo, StoreAck{Ok: true, Err: ""})
					return makeStorehandles(
						alPut(storehandlesFds(h0), nodeId, newFd),
						alPut(storehandlesCrcs(h0), nodeId, finalCrc),
					)
				}
			}
			panic("non-exhaustive")
		}
		panic("non-exhaustive")
	}
	panic("non-exhaustive")
}

// Append one pre-encoded chained WAL frame for nid, updating its chain CRC iff append-sync succeeds.
// local
// !caps: !fs
func appendChainedFrame(h StoreHandles, nid int64, fr struct{ Head string; Tail int64 }) struct{ Head bool; Tail StoreHandles } {
	fds := storehandlesFds(h)
	fd := alMapGetOr(fds, nid, -1)
	ok := func() any { if (fd >= 0) { return appendSync(fd, fr.Head) }; return nil }()
	if alTruthy(ok) {
		return struct{ Head bool; Tail StoreHandles }{Head: true, Tail: makeStorehandles(fds, alPut(storehandlesCrcs(h), nid, fr.Tail))}
	} else {
		return struct{ Head bool; Tail StoreHandles }{Head: nil, Tail: h}
	}
}

// Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster.
// local
// !caps: (!fs !actors !try)
func storeActorLoop(dataDir string, h StoreHandles) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(StoreInitNode); ok {
		nid := __xar_v.NodeId
		_ = nid
		dflt := __xar_v.DefaultVoters
		_ = dflt
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeActorLoop(dataDir, handleInitNode(dataDir, h, nid, dflt, replyTo))
	}
	if __xar_v, ok := __xar_msg.(StoreSaveMeta); ok {
		nid := __xar_v.NodeId
		_ = nid
		term := __xar_v.Term
		_ = term
		vf := __xar_v.VotedFor
		_ = vf
		voters := __xar_v.Voters
		_ = voters
		baseVoters := __xar_v.BaseVoters
		_ = baseVoters
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		ndir := raftStoreNodeDir(dataDir, nid)
		prev := alMapGetOr(storehandlesCrcs(h), nid, walInitCrc())
		res1 := appendChainedFrame(h, nid, encodeWalMeta(prev, term, vf, voters))
		ok1 := alHead(res1)
		h1 := alTail(res1)
		ok2 := func() any {
			if alTruthy(ok1) {
				_ = writeAtomic(ndir, alCat(ndir, "/meta.bin"), encodeMetaFile(term, vf, voters, baseVoters))
				if false {
					return true
				}
				if false {
					return nil
				}
				return nil
			} else {
				return nil
			}
		}()
		send(
			replyTo,
			StoreAck{Ok: ok2, Err: func() any { if alTruthy(ok2) { return "" }; return "save-meta failed" }()},
		)
		return storeActorLoop(dataDir, h1)
	}
	if __xar_v, ok := __xar_msg.(StoreAppend); ok {
		nid := __xar_v.NodeId
		_ = nid
		entries := __xar_v.Entries
		_ = entries
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		if (entries == nil) {
			send(replyTo, StoreAck{Ok: true, Err: ""})
			return storeActorLoop(dataDir, h)
		} else {
			prev := alMapGetOr(storehandlesCrcs(h), nid, walInitCrc())
			res := appendChainedFrame(h, nid, encodeWalAppend(prev, entries))
			ok := alHead(res)
			send(
				replyTo,
				StoreAck{Ok: ok, Err: func() any { if alTruthy(ok) { return "" }; return "wal-append failed" }()},
			)
			return storeActorLoop(dataDir, alTail(res))
		}
	}
	if __xar_v, ok := __xar_msg.(StoreTruncate); ok {
		nid := __xar_v.NodeId
		_ = nid
		keepIdx := __xar_v.KeepIndex
		_ = keepIdx
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		prev := alMapGetOr(storehandlesCrcs(h), nid, walInitCrc())
		res := appendChainedFrame(h, nid, encodeWalTruncate(prev, keepIdx))
		ok := alHead(res)
		send(
			replyTo,
			StoreAck{Ok: ok, Err: func() any { if alTruthy(ok) { return "" }; return "wal-truncate failed" }()},
		)
		return storeActorLoop(dataDir, alTail(res))
	}
	if __xar_v, ok := __xar_msg.(StoreSaveSnap); ok {
		nid := __xar_v.NodeId
		_ = nid
		term := __xar_v.Term
		_ = term
		vf := __xar_v.VotedFor
		_ = vf
		voters := __xar_v.Voters
		_ = voters
		sidx := __xar_v.SnapIndex
		_ = sidx
		sterm := __xar_v.SnapTerm
		_ = sterm
		svoters := __xar_v.SnapVoters
		_ = svoters
		skv := __xar_v.SnapKv
		_ = skv
		rem := __xar_v.RemEntries
		_ = rem
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeActorLoop(
			dataDir,
			handleSaveSnap(dataDir, h, nid, term, vf, voters, sidx, sterm, svoters, skv, rem, replyTo),
		)
	}
	if __xar_v, ok := __xar_msg.(StoreCloseNode); ok {
		nid := __xar_v.NodeId
		_ = nid
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		h1 := closeNodeHandle(h, nid)
		send(replyTo, StoreAck{Ok: true, Err: ""})
		return storeActorLoop(dataDir, h1)
	}
	if __xar_v, ok := __xar_msg.(StoreShutdown); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		closeAllFds(storehandlesFds(h), mapKeys(storehandlesFds(h)))
		send(replyTo, StoreAck{Ok: true, Err: ""})
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use.
// local
// !caps: (!fs !actors !try)
func dispatchToNode(dataDir string, workers map[int64]AlPid[RaftStoreMsg], nid int64, msg RaftStoreMsg) map[int64]AlPid[RaftStoreMsg] {
	if alHas(workers, nid) {
		send(workers[nid], msg)
		return workers
	} else {
		w := spawn(storeActorLoop, []any{dataDir, makeStorehandles(map[any]any{}, map[any]any{})})
		send(w, msg)
		return alNarrow[map[int64]AlPid[RaftStoreMsg]](alPut(workers, nid, w))
	}
}

// Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs.
// local
// !caps: !actors
func sendShutdownAll(workers map[int64]AlPid[RaftStoreMsg], keys []int64, pend map[AlPid[RaftStoreMsg]]bool) map[AlPid[RaftStoreMsg]]bool {
	if (keys == nil) {
		return pend
	} else {
		w := workers[alHead(keys)]
		monitor(w)
		send(w, StoreShutdown{ReplyTo: self()})
		return sendShutdownAll(workers, alTail(keys), alPut(pend, w, true))
	}
}

// Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
// workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
// per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
// local
// !caps: !actors
func awaitShutdownAll(pend map[AlPid[RaftStoreMsg]]bool, total int64, acks int64, ok bool) bool {
	if (alLen(pend) == 0) {
		return (alTruthy(ok) && (acks == total))
	} else {
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(StoreAck); ok {
				b := __xar_v.Ok
				_ = b
				return awaitShutdownAll(pend, total, alWrap((acks + 1)), alAnd(ok, func() any { return b }))
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alHas(pend, p) {
					return awaitShutdownAll(alDel(pend, p), total, acks, ok)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Dispatcher actor routing each replica's disk operations to its own per-node storage worker so
// independent replicas execute WAL/meta/snapshot fsyncs concurrently without cross-node serialization.
// local
// !caps: (!fs !actors !try)
func storeDispatchLoop(dataDir string, workers map[int64]AlPid[RaftStoreMsg]) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(StoreInitNode); ok {
		nid := __xar_v.NodeId
		_ = nid
		dflt := __xar_v.DefaultVoters
		_ = dflt
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeDispatchLoop(
			dataDir,
			dispatchToNode(
				dataDir,
				workers,
				nid,
				StoreInitNode{NodeId: nid, DefaultVoters: dflt, ReplyTo: replyTo},
			),
		)
	}
	if __xar_v, ok := __xar_msg.(StoreSaveMeta); ok {
		nid := __xar_v.NodeId
		_ = nid
		term := __xar_v.Term
		_ = term
		vf := __xar_v.VotedFor
		_ = vf
		voters := __xar_v.Voters
		_ = voters
		baseVoters := __xar_v.BaseVoters
		_ = baseVoters
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeDispatchLoop(
			dataDir,
			dispatchToNode(
				dataDir,
				workers,
				nid,
				StoreSaveMeta{NodeId: nid, Term: term, VotedFor: vf, Voters: voters, BaseVoters: baseVoters, ReplyTo: replyTo},
			),
		)
	}
	if __xar_v, ok := __xar_msg.(StoreAppend); ok {
		nid := __xar_v.NodeId
		_ = nid
		entries := __xar_v.Entries
		_ = entries
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeDispatchLoop(
			dataDir,
			dispatchToNode(
				dataDir,
				workers,
				nid,
				StoreAppend{NodeId: nid, Entries: entries, ReplyTo: replyTo},
			),
		)
	}
	if __xar_v, ok := __xar_msg.(StoreTruncate); ok {
		nid := __xar_v.NodeId
		_ = nid
		keepIdx := __xar_v.KeepIndex
		_ = keepIdx
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeDispatchLoop(
			dataDir,
			dispatchToNode(
				dataDir,
				workers,
				nid,
				StoreTruncate{NodeId: nid, KeepIndex: keepIdx, ReplyTo: replyTo},
			),
		)
	}
	if __xar_v, ok := __xar_msg.(StoreSaveSnap); ok {
		nid := __xar_v.NodeId
		_ = nid
		term := __xar_v.Term
		_ = term
		vf := __xar_v.VotedFor
		_ = vf
		voters := __xar_v.Voters
		_ = voters
		sidx := __xar_v.SnapIndex
		_ = sidx
		sterm := __xar_v.SnapTerm
		_ = sterm
		svoters := __xar_v.SnapVoters
		_ = svoters
		skv := __xar_v.SnapKv
		_ = skv
		rem := __xar_v.RemEntries
		_ = rem
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		return storeDispatchLoop(
			dataDir,
			dispatchToNode(
				dataDir,
				workers,
				nid,
				StoreSaveSnap{NodeId: nid, Term: term, VotedFor: vf, Voters: voters, SnapIndex: sidx, SnapTerm: sterm, SnapVoters: svoters, SnapKv: skv, RemEntries: rem, ReplyTo: replyTo},
			),
		)
	}
	if __xar_v, ok := __xar_msg.(StoreCloseNode); ok {
		nid := __xar_v.NodeId
		_ = nid
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		if alHas(workers, nid) {
			send(workers[nid], StoreCloseNode{NodeId: nid, ReplyTo: replyTo})
			return storeDispatchLoop(dataDir, workers)
		} else {
			send(replyTo, StoreAck{Ok: true, Err: ""})
			return storeDispatchLoop(dataDir, workers)
		}
	}
	if __xar_v, ok := __xar_msg.(StoreShutdown); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		spawn(
			func() any {
				pend := sendShutdownAll(workers, mapKeys(workers), map[any]any{})
				ok := awaitShutdownAll(pend, alLen(pend), 0, true)
				send(
					replyTo,
					StoreAck{Ok: ok, Err: func() any { if alTruthy(ok) { return "" }; return "store worker shutdown failed" }()},
				)
				return alSym("stopped")
			},
			nil,
		)
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size.
func mapCopyRange[V any](src map[int64]V, from int64, to_2 int64, acc map[int64]V) map[int64]V {
	if (from > to_2) {
		return acc
	} else if ((from < 0) || (to_2 < 0) || (alWrap((to_2 - from)) > alLen(src))) {
		return alMapFold(func(a map[int64]V, k int64, val V) map[int64]V {
			if ((k >= from) && (k <= to_2)) {
				return alNarrow[map[int64]V](alPut(a, k, val))
			} else {
				return a
			}
		}, acc, src)
	} else {
		acc1 := func() any { if alHas(src, from) { return alPut(acc, from, src[from]) }; return acc }()
		if (from == to_2) {
			return acc1
		} else {
			return mapCopyRange(src, alWrap((from + 1)), to_2, acc1)
		}
	}
}

// Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size.
func mapDropRange[V any](m map[int64]V, from int64, to_2 int64) map[int64]V {
	if (from > to_2) {
		return m
	} else if ((from < 0) || (to_2 < 0) || (alWrap((to_2 - from)) > alLen(m))) {
		return alMapFold(func(a map[int64]V, k int64, val V) map[int64]V {
			if ((k >= from) && (k <= to_2)) {
				return a
			} else {
				return alNarrow[map[int64]V](alPut(a, k, val))
			}
		}, map[any]any{}, m)
	} else {
		m1 := func() any { if alHas(m, from) { return alDel(m, from) }; return m }()
		if (from == to_2) {
			return m1
		} else {
			return mapDropRange(m1, alWrap((from + 1)), to_2)
		}
	}
}

// Spawn the per-cluster durable storage actor rooted at data-dir.
// !caps: (!fs !actors !try)
func raftStoreActorStart(dataDir string) AlPid[RaftStoreMsg] {
	ensureDir(dataDir)
	return spawn(storeDispatchLoop, []any{dataDir, map[any]any{}})
}

