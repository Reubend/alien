// [Alien pure view (go) | 128 fns, 0 structs | 41 effectful]
// effects: sys-exec=5, spawn=3
package alien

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
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alIsVec(x any) bool { _, ok := x.([]any); return ok }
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
func alApply(fn any, args any) any { _ = args; return fn }
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alRecv() any { return nil }
func alValues(xs ...any) []any { return xs }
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

// Send one initial job to each spawned actor worker and return remaining queued jobs plus active count.
// !caps: !actors
func xalDispatchInit[A any](pids []AlPid[any], jobs []A, pending int64) (any, any) {
	if ((pids == nil) || (jobs == nil)) {
		return jobs, pending
	} else {
		send(alHead(pids), alHead(jobs))
		return xalDispatchInit(alTail(pids), alTail(jobs), alWrap((pending + 1)))
	}
}

// 8a. Parallel Source Content Hashing (keeps 3.5MB+ source strings OFF main thread GC heap!)
// Read a regular source file under xa-try, returning nil on missing, non-regular (dir/FIFO/device), or I/O error.
// !caps: (!fs-ro !try)
func xalReadInput(path string) any {
	if (!alTruthy(xalRegStatP(xalStatQuiet(path)))) {
		return nil
	} else {
		result := xaTry(
			func() any {
				return readFile(path)
			},
		)
		if alEq(alAt(result, 0), alSym("ok")) {
			return alAt(result, 1)
		} else {
			return nil
		}
	}
}

// Stat and read a regular file without !try for worker actor contexts (rejecting directories, FIFOs, and devices).
// !caps: !fs-ro
func xalReadInputNotry(path string) any {
	st := sysStat(path)
	if (!alTruthy(xalRegStatP(st))) {
		return nil
	} else {
		return readFile(path)
	}
}

// Stat, read, and SHA-256 hash a worker's assigned batch of source files off the main heap.
// !caps: (!fs-ro !try)
func xalHashBatchLoop(items []XalIntstrpair, acc XalVeclist) []any {
	if (items == nil) {
		return []any{alSym("ok"), reverse(acc)}
	} else {
		it := alHead(items)
		idx := alHead(it)
		p := alTail(it)
		st := xalStatQuiet(p)
		if (!alTruthy(xalRegStatP(st))) {
			return []any{alSym("err"), idx, alCat("Source file not found or not a regular file: ", p)}
		} else {
			sz := alHead(st)
			mt := alHead(alTail(st))
			src := xalReadInput(p)
			if (src == nil) {
				return []any{alSym("err"), idx, alCat("Cannot read source file: ", p)}
			} else {
				return xalHashBatchLoop(alTail(items), alCons([]any{idx, p, sz, mt, xalHash16(src)}, acc))
			}
		}
	}
}

// Actor worker entrypoint that hashes a batch of source files and replies to the coordinator.
// !caps: (!fs-ro !actors !try)
func xalHashWorkerFn(parent AlPid[any], batch []XalIntstrpair) any {
	return send(parent, xalHashBatchLoop(batch, nil))
}

// Prepend an item into bucket bi of a round-robin worker batch vector.
func xalBucketAdd[A any](bvec [][]A, bi int64, item A) [][]A {
	return alNarrow[[][]A](alPut(bvec, bi, alCons(item, alAt(bvec, bi))))
}

// Partition manifest paths round-robin across nw worker buckets for parallel content hashing.
func xalSplitBatchesLoop(paths XalStrlist, idx int64, nw int64, bvec [][]XalIntstrpair) []any {
	result := func() []any {
		if (paths == nil) {
			return bvec
		} else {
			bi := alMod(idx, nw)
			return xalSplitBatchesLoop(
				alTail(paths),
				alWrap((idx + 1)),
				nw,
				xalBucketAdd(bvec, bi, alCons(idx, alHead(paths))),
			)
		}
	}()
	alAssert(alTruthy([]any{xalIntstrpair}), "ensures")
	return result
}

// Allocate a vector of n nil slots to hold worker job buckets.
func xalMakeNilVecLoop(n int64, acc [][]XalIntstrpair) []any {
	result := func() []any {
		if (n <= 0) {
			return alApply(vec, acc)
		} else {
			return xalMakeNilVecLoop(alWrap((n - 1)), alCons(nil, acc))
		}
	}()
	alAssert(alTruthy([]any{xalIntstrpair}), "ensures")
	return result
}

// Spawn one content-hashing actor per populated bucket.
// !caps: (!fs-ro !actors !try)
func xalSpawnHashBatches(bvec [][]XalIntstrpair, i int64, nw int64, parent AlPid[any]) any {
	if (i >= nw) {
		return nil
	} else {
		spawn(xalHashWorkerFn, []any{parent, reverse(alAt(bvec, i))})
		return xalSpawnHashBatches(bvec, alWrap((i + 1)), nw, parent)
	}
}

// Merge a worker's returned (idx, path, size, mtime, hash16) records into the index map.
func xalInsertHashBatch(ents XalVeclist, hmap XalIdxvecmap) XalIdxvecmap {
	if (ents == nil) {
		return hmap
	} else {
		e := alHead(ents)
		return xalInsertHashBatch(alTail(ents), alPut(hmap, alAt(e, 0), e))
	}
}

// Collect results from all spawned hashing workers, preserving the lowest-index I/O error if any.
// !caps: !actors
func xalRecvHashBatches(rem int64, hmap XalIdxvecmap, bestIdx int64, firstErr any) (any, any) {
	if (rem <= 0) {
		return hmap, firstErr
	} else {
		res := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 3) && (alAt(__xar_msg, 0) == alSym("err")) && true && true) {
				idx := alAt(__xar_msg, 1)
				_ = idx
				msg := alAt(__xar_msg, 2)
				_ = msg
				return []any{nil, idx, msg}
			}
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 2) && (alAt(__xar_msg, 0) == alSym("ok")) && true) {
				items := alAt(__xar_msg, 1)
				_ = items
				return []any{true, -1, items}
			}
			return nil
		}()
		if alTruthy(alAt(res, 0)) {
			return xalRecvHashBatches(alWrap((rem - 1)), xalInsertHashBatch(alAt(res, 2), hmap), bestIdx, firstErr)
		} else {
			eidx := alAt(res, 1)
			if ((bestIdx < 0) || (eidx < bestIdx)) {
				return xalRecvHashBatches(alWrap((rem - 1)), hmap, eidx, alAt(res, 2))
			} else {
				return xalRecvHashBatches(alWrap((rem - 1)), hmap, bestIdx, firstErr)
			}
		}
	}
}

// Reconstruct the manifest-ordered fstats list from the index-keyed hash result map.
func xalCollectOrderedFstats(hmap XalIdxvecmap, i int64, n int64, acc XalVeclist) XalVeclist {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xalCollectOrderedFstats(hmap, alWrap((i + 1)), n, alCons(alGet(hmap, i), acc))
	}
}

// Stat, read, and SHA-256 hash manifest source files sequentially, retaining in-memory sources up to 4 MiB total.
// !caps: (!fs-ro !try)
func xalHashSeqFstatsSrcs(paths XalStrlist, idx int64, acc XalVeclist, srcMap any, totSz int64) (any, any, any) {
	if (paths == nil) {
		return reverse(acc), srcMap, nil
	} else {
		p := alHead(paths)
		st := xalStatQuiet(p)
		if (!alTruthy(xalRegStatP(st))) {
			return nil, nil, alCat("Source file not found or not a regular file: ", p)
		} else {
			sz := alHead(st)
			mt := alHead(alTail(st))
			src := xalReadInput(p)
			if (src == nil) {
				return nil, nil, alCat("Cannot read source file: ", p)
			} else {
				ntot := alWrap((totSz + alLen(src)))
				nsmap := func() any { if ((!(srcMap == nil)) && (ntot <= 4194304)) { return alPut(srcMap, idx, src) }; return nil }()
				return xalHashSeqFstatsSrcs(
					alTail(paths),
					alWrap((idx + 1)),
					alCons([]any{idx, p, sz, mt, xalHash16(src)}, acc),
					nsmap,
					ntot,
				)
			}
		}
	}
}

// Hash manifest sources sequentially reusing already-probed `(path . stat)` tuples (re-statting on any size change).
// local
// !caps: (!fs-ro !try)
func xalHashSeqFstatsPre(psts []any, idx int64, acc XalVeclist, srcMap any, totSz int64) (any, any, any) {
	if (psts == nil) {
		return reverse(acc), srcMap, nil
	} else {
		ps := alHead(psts)
		p := alHead(ps)
		st0 := alTail(ps)
		src := xalReadInput(p)
		if (src == nil) {
			return nil, nil, alCat("Cannot read source file: ", p)
		} else {
			st := func() any { if (alLen(src) == alHead(st0)) { return st0 }; return xalStatQuiet(p) }()
			if (!alTruthy(xalRegStatP(st))) {
				return nil, nil, alCat("Cannot stat source file: ", p)
			} else {
				sz := alHead(st)
				mt := alHead(alTail(st))
				ntot := alWrap((totSz + alLen(src)))
				nsmap := func() any { if ((!(srcMap == nil)) && (ntot <= 4194304)) { return alPut(srcMap, idx, src) }; return nil }()
				return xalHashSeqFstatsPre(
					alTail(psts),
					alWrap((idx + 1)),
					alCons([]any{idx, p, sz, mt, xalHash16(src)}, acc),
					nsmap,
					ntot,
				)
			}
		}
	}
}

// Collect `(path . stat)` tuples while total size stays below `remaining`; returns reversed list or nil when exceeded/missing.
// local
// !caps: (!fs-ro !try)
func xalSourceWorkCollect(paths XalStrlist, remaining int64, acc any) any {
	if (paths == nil) {
		return reverse(acc)
	} else {
		p := alHead(paths)
		st := xalStatQuiet(p)
		if ((!alTruthy(xalRegStatP(st))) || (alHead(st) >= remaining)) {
			return nil
		} else {
			return xalSourceWorkCollect(
				alTail(paths),
				alWrap((remaining - alHead(st))),
				alCons(alCons(p, st), acc),
			)
		}
	}
}

// Keep low-volume sources in RAM to avoid reading and hashing them again after a plan miss.
// !caps: (!fs-ro !actors !try)
func xalHashAllSourcesWithSrcs(paths XalStrlist, workers int64) any {
	n := xalListLen(paths)
	if ((workers <= 1) || (n < 16)) {
		return xalHashSeqFstatsSrcs(paths, 0, nil, map[any]any{}, 0)
	} else if (n <= 64) {
		psts := xalSourceWorkCollect(paths, 1048576, nil)
		if (!(psts == nil)) {
			return xalHashSeqFstatsPre(psts, 0, nil, map[any]any{}, 0)
		} else {
			nw := xalMin2(workers, n)
			bvec := xalSplitBatchesLoop(paths, 0, nw, xalMakeNilVecLoop(nw, nil))
			xalSpawnHashBatches(bvec, 0, nw, self())
			hmap, err := xalRecvHashBatches(nw, map[any]any{}, -1, nil)
			if alTruthy(err) {
				return alValues(nil, nil, err)
			} else {
				return alValues(xalCollectOrderedFstats(hmap, 0, n, nil), nil, nil)
			}
		}
	} else {
		nw := xalMin2(workers, n)
		bvec := xalSplitBatchesLoop(paths, 0, nw, xalMakeNilVecLoop(nw, nil))
		xalSpawnHashBatches(bvec, 0, nw, self())
		hmap, err := xalRecvHashBatches(nw, map[any]any{}, -1, nil)
		if alTruthy(err) {
			return alValues(nil, nil, err)
		} else {
			return alValues(xalCollectOrderedFstats(hmap, 0, n, nil), nil, nil)
		}
	}
}

// 8a2. Parallel Signature Scanning (workers read their own file path, zero main-heap src garbage!)
// Re-read a source file under xa-try and verify its SHA-256 still matches the pre-hashed expected digest (TOCTOU guard).
// !caps: (!fs-ro !try)
func xalReadMatchingSource(path string, expected string) any {
	source := xalReadInput(path)
	if (alTruthy(source) && alEqual(xalHash16(source), expected)) {
		return source
	} else {
		return nil
	}
}

// Re-read a source file without !try and verify its SHA-256 matches the expected digest (TOCTOU guard).
// !caps: !fs-ro
func xalReadMatchingSourceNotry(path string, expected string) any {
	source := xalReadInputNotry(path)
	if (alTruthy(source) && alEqual(xalHash16(source), expected)) {
		return source
	} else {
		return nil
	}
}

// Verify a job's source file has not changed (or reuse pre-verified src-map entry) and run the signature scanner.
// !caps: (!fs-ro !try)
func xalScanMatchingSourceWith(job any, srcMap any) any {
	cached := func() any { if alTruthy(srcMap) { return alGet(srcMap, alAt(job, 0)) }; return nil }()
	source := alOr(cached, func() any { return xalReadMatchingSource(alAt(job, 1), alAt(job, 4)) })
	if (source == nil) {
		return nil
	} else {
		return xalScanSummary(source, alAt(job, 2), alAt(job, 3), alAt(job, 4))
	}
}

// Verify a job's source file has not changed and run the signature scanner to build its XSG8 summary.
// !caps: (!fs-ro !try)
func xalScanMatchingSource(job []any) any {
	return xalScanMatchingSourceWith(job, nil)
}

// Actor worker loop receiving signature-scan jobs and replying with scanned summaries until nil shutdown.
// !caps: (!fs-ro !actors !try)
func xalScanWorkerLoop(parent AlPid[any]) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		job := __xar_msg
		_ = job
		send(parent, []any{alSym("ok"), self(), alAt(job, 0), xalScanMatchingSource(job)})
		return true
	}()
	if alTruthy(cont) {
		return xalScanWorkerLoop(parent)
	} else {
		return nil
	}
}

// Coordinator loop feeding signature-scan misses to workers and collecting indexed scan results.
// !caps: !actors
func xalScanPoolLoop(remJobs XalVeclist, pending int64, resMap map[int64]any) map[int64]any {
	if (pending <= 0) {
		return resMap
	} else {
		msg := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 4) && (alAt(__xar_msg, 0) == alSym("ok")) && true && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				sum := alAt(__xar_msg, 3)
				_ = sum
				return []any{wpid, idx, sum}
			}
			return nil
		}()
		wpid := alAt(msg, 0)
		idx := alAt(msg, 1)
		sum := alAt(msg, 2)
		nmap := alPut(resMap, idx, sum)
		if (remJobs == nil) {
			send(wpid, nil)
			return xalScanPoolLoop(nil, alWrap((pending - 1)), nmap)
		} else {
			send(wpid, alHead(remJobs))
			return xalScanPoolLoop(alTail(remJobs), pending, nmap)
		}
	}
}

// Scan signature-cache misses sequentially, reusing in-memory src-map entries when available.
// !caps: (!fs-ro !try)
func xalRunScanSeqWith(misses XalVeclist, srcMap any, acc map[int64]any) map[int64]any {
	if (misses == nil) {
		return acc
	} else {
		job := alHead(misses)
		sum := xalScanMatchingSourceWith(job, srcMap)
		return xalRunScanSeqWith(alTail(misses), srcMap, alPut(acc, alAt(job, 0), sum))
	}
}

// Spawn n actor workers for parallel Lisp signature scanning.
// !caps: (!fs-ro !actors !try)
func xalSpawnScanWorkers(parent AlPid[any], n int64, acc []AlPid[any]) []AlPid[any] {
	if (n <= 0) {
		return acc
	} else {
		return xalSpawnScanWorkers(
			parent,
			alWrap((n - 1)),
			alCons(spawn(xalScanWorkerLoop, []any{parent}), acc),
		)
	}
}

// Scan all signature-cache misses sequentially (when src-map is available or small) or via an LPT-sorted actor pool.
// !caps: (!fs-ro !actors !try)
func xalRunScanMissesWith(misses XalVeclist, workers int64, srcMap any) map[int64]any {
	if (misses == nil) {
		return map[int64]any{}
	} else if ((!(srcMap == nil)) || (workers <= 1) || (alTail(misses) == nil)) {
		return xalRunScanSeqWith(misses, srcMap, map[any]any{})
	} else {
		sorted := xalSortVdesc(misses, 2)
		nw := xalMin2(workers, xalListLen(sorted))
		pids := xalSpawnScanWorkers(self(), nw, nil)
		rem, pend := xalDispatchInit(pids, sorted, 0)
		return xalScanPoolLoop(rem, pend, map[any]any{})
	}
}

// 8b. Parallel XAO Compilation (sys-exec -> parse XAO1 -> encode XAO7 -> atomic write)
// Return the last maxn bytes of compiler stdout/stderr for concise error diagnostics.
func xalTailStr(s string, maxn int64) string {
	n := alLen(s)
	if (n <= maxn) {
		return s
	} else {
		return alSub(s, alWrap((n - maxn)), n)
	}
}

// Map an XAO1 text compiler entrypoint name to its direct binary XAO7 counterpart.
func xalXao6EntryName(fn string) any {
	if alEqual(fn, "xa-compile-xao-a64") {
		return "xa-compile-xao7-a64"
	} else if alEqual(fn, "xa-compile-xao-air-x64") {
		return "xa-compile-xao7-air-x64"
	} else if alEqual(fn, "xa-compile-xao-a64-xme") {
		return "xa-compile-xao7-a64-xme"
	} else if alEqual(fn, "xa-compile-xao-air-x64-xme") {
		return "xa-compile-xao7-air-x64-xme"
	} else if alEqual(fn, "xa-compile-stdlib-xao-a64") {
		return "xa-compile-stdlib-xao7-a64"
	} else if alEqual(fn, "xa-compile-stdlib-xao-air-x64") {
		return "xa-compile-stdlib-xao7-air-x64"
	} else if alEqual(fn, "xa-compile-rt-xao-a64") {
		return "xa-compile-rt-xao7-a64"
	} else if alEqual(fn, "xa-compile-rt-xao-air-x64") {
		return "xa-compile-rt-xao7-air-x64"
	} else if alEqual(fn, "xa-compile-rt-acr-xao-air-x64") {
		return "xa-compile-rt-acr-xao7-air-x64"
	} else {
		return nil
	}
}

// Return whether a compiler argv token consumes the following argument as its value.
// local
func xalXao6ValFlagP(a string) bool {
	return (alEqual(a, "--arg") ||
		alEqual(a, "--args") ||
		alEqual(a, "--int-arg") ||
		alEqual(a, "--file-arg") ||
		alEqual(a, "--file-arg2") ||
		alEqual(a, "--aln-file-arg") ||
		alEqual(a, "--aln-manifest") ||
		alEqual(a, "--out") ||
		alEqual(a, "--out-elf") ||
		alEqual(a, "--out-elf-hex") ||
		alEqual(a, "--out-elf-raw") ||
		alEqual(a, "--jit-aln") ||
		alEqual(a, "--gc-size") ||
		alEqual(a, "--gc-thresh") ||
		alEqual(a, "-s") ||
		alEqual(a, "--bench"))
}

// Scan compiler argv tokens after argv[0] for `--call <fn>` and rewrite `<fn>` to its direct XAO7 entrypoint.
// local
func xalXao6CmdLoop(args XalStrlist, revPfx XalStrlist) XalStrlist {
	if (args == nil) {
		return nil
	} else {
		a := alHead(args)
		rest := alTail(args)
		if alEqual(a, "--") {
			return nil
		} else if (alEqual(a, "--call") && pairp(rest)) {
			x6 := xalXao6EntryName(alHead(rest))
			if alTruthy(x6) {
				return append(reverse(revPfx), alCons("--call", alCons(x6, alTail(rest))))
			} else {
				panic("non-exhaustive")
			}
		} else if (alTruthy(xalXao6ValFlagP(a)) && pairp(rest)) {
			return xalXao6CmdLoop(alTail(rest), alCons(alHead(rest), alCons(a, revPfx)))
		} else {
			return xalXao6CmdLoop(rest, alCons(a, revPfx))
		}
	}
}

// Rewrite a compiler argv list to try the direct binary XAO7 entrypoint when available.
func xalXao6Cmd(cmd XalStrlist) XalStrlist {
	if (pairp(cmd) == nil) {
		return nil
	} else {
		tail := xalXao6CmdLoop(alTail(cmd), nil)
		if alTruthy(tail) {
			return alCons(alHead(cmd), tail)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Detect an 'Unknown exported/--call function' error indicating an older compiler lacking direct XAO7 entrypoints.
func xalXao6MissingErrP(outS string, errS string) bool {
	return ((stringFind(errS, "Unknown exported function", 0) >= 0) ||
		(stringFind(outS, "Unknown exported function", 0) >= 0) ||
		(stringFind(errS, "Unknown --call function", 0) >= 0) ||
		(stringFind(outS, "Unknown --call function", 0) >= 0))
}

// Execute the compiler to emit an object file, preferring direct XAO7 with automatic fallback to XAO1.
// `dd` lists the compiler flags passed after `--` (`--verify-ir`, `--fp-contract=fast`).
// !caps: (!io !fs !exec)
func xalCompileOneXaoExec(cmd XalStrlist, tmpXao1 string, dd XalStrlist) any {
	tail := append(
		[]any{"--raw", "--out", tmpXao1},
		func() any { if (dd == nil) { return nil }; return alCons("--", dd) }(),
	)
	x6Cmd := xalXao6Cmd(cmd)
	if (x6Cmd == nil) {
		return sysExec(append(cmd, tail), "")
	} else {
		r6 := sysExec(append(x6Cmd, tail), "")
		rc6 := alHead(r6)
		if (rc6 == 0) {
			return r6
		} else if alTruthy(xalXao6MissingErrP(alHead(alTail(r6)), nth(2, r6))) {
			sysUnlink(tmpXao1)
			return sysExec(append(cmd, tail), "")
		} else {
			return r6
		}
	}
}

// Invoke the compiler into a temp file, convert XAO1 to XAO7 if needed, and atomically write an HMAC-signed .xao2.
// !caps: (!io !fs !exec)
func xalCompileOneXaoNt(cmd XalStrlist, outXao2 string, label string, cacheDir string, tag string, key string, ts string) any {
	return xalCompileOneXaoMode(cmd, outXao2, label, cacheDir, tag, key, ts, nil)
}

// Compile and authenticate a cache object under the job's explicit compiler flags `dd` (passed after `--`).
// local
// !caps: (!io !fs !exec)
func xalCompileOneXaoMode(cmd XalStrlist, outXao2 string, label string, cacheDir string, tag string, key string, ts string, dd XalStrlist) any {
	tmpXao1 := xalPathJoin(cacheDir, alCat(".tmp_x1_", tag, "_", ts, ".xao"))
	res := xalCompileOneXaoExec(cmd, tmpXao1, dd)
	rc := alHead(res)
	outS := alHead(alTail(res))
	errS := nth(2, res)
	if (!(rc == 0)) {
		sysUnlink(tmpXao1)
		return bytesConcat(
			[]any{
				"Compiler failed for ",
				label,
				" (rc=",
				alStr(rc),
				"):\nstdout: ",
				xalTailStr(outS, 800),
				"\nstderr: ",
				xalTailStr(errS, 800),
			},
		)
	} else {
		st := sysStat(tmpXao1)
		if ((st == nil) || (alHead(st) <= 0)) {
			sysUnlink(tmpXao1)
			return alCat("Compiler produced empty .xao for ", label)
		} else {
			raw := readFile(tmpXao1)
			if (((alLen(raw) >= 92) && alTruthy(stringEqAt(raw, 0, "XAO7"))) || alTruthy(xalT18cXao8P(raw))) {
				xalDecodeXao2(raw)
				if (alTruthy(sysRename(tmpXao1, outXao2)) &&
					alTruthy(xalAtomicWriteTs(
						hmacSha256(key, xalMacMsg(outXao2, raw)),
						xalMacPath(outXao2),
						384,
						alCat(tag, "m"),
						ts,
					))) {
					return nil
				} else {
					sysUnlink(tmpXao1)
					return alCat("Failed writing XAO2 for ", label)
				}
			} else {
				sysUnlink(tmpXao1)
				obj, perr := xalParseXao1(raw)
				if alTruthy(perr) {
					return alCat("Failed parsing XAO1 for ", label, ": ", perr)
				} else {
					x2 := xalEncodeXao2(obj)
					if alTruthy(xalAtomicWriteAuthTs(key, x2, outXao2, 420, tag, ts)) {
						return nil
					} else {
						return alCat("Failed writing XAO2 for ", label)
					}
				}
			}
		}
	}
}

// Compile job vec (7 slots): #(kind arg1 arg2 arg3 arg4 out-xao2 sort-size)
// Execute an 'iface' job: TOCTOU-verify source, run xa-xao-iface (or, when slot 3 carries phase-2 sibling
// `(xif-meta ...)` items, xa-xao-iface-with), and atomically write an HMAC-signed .xif file.
// !caps: (!io !fs !exec)
func xalExecIfaceJobNt(job []any, ts string) any {
	comp := alAt(job, 1)
	srcPath := alAt(job, 2)
	items := alAt(job, 3)
	meta := alAt(job, 4)
	out := alAt(job, 5)
	cdir := alAt(meta, 0)
	idx := alAt(meta, 1)
	origPath := alVecGetOr(meta, 3, srcPath)
	source := xalReadMatchingSourceNotry(srcPath, alAt(meta, 2))
	suffix := alCat("i", alStr(idx), "_", ts, ".aln")
	srcTmp := xalPathJoin(cdir, alCat(".tmp_isrc_", suffix))
	itmTmp := xalPathJoin(cdir, alCat(".tmp_iitm_", suffix))
	outTmp := xalPathJoin(cdir, alCat(".tmp_xif_", suffix))
	if (source == nil) {
		return alCat("Source changed during XAO build: ", origPath)
	} else {
		bytesWriteFile(source, srcTmp, 420)
		if alTruthy(items) {
			bytesWriteFile(items, itmTmp, 420)
		}
		argv := func() any {
			if alTruthy(items) {
				return []any{
					comp,
					"--call",
					xalXmeCallFn("xa-xao-iface-with", srcPath),
					"--aln-file-arg",
					srcTmp,
					"--aln-file-arg",
					itmTmp,
					"--raw",
					"--out",
					outTmp,
				}
			} else {
				return []any{
					comp,
					"--call",
					xalXmeCallFn("xa-xao-iface", srcPath),
					"--aln-file-arg",
					srcTmp,
					"--raw",
					"--out",
					outTmp,
				}
			}
		}()
		res := sysExec(argv, "")
		rc := alHead(res)
		sysUnlink(srcTmp)
		if alTruthy(items) {
			sysUnlink(itmTmp)
		}
		if (!(rc == 0)) {
			sysUnlink(outTmp)
			return bytesConcat(
				[]any{
					"Compiler failed for ",
					origPath,
					" (interface, rc=",
					alStr(rc),
					"):\nstdout: ",
					xalTailStr(alHead(alTail(res)), 800),
					"\nstderr: ",
					xalTailStr(nth(2, res), 800),
				},
			)
		} else {
			st := sysStat(outTmp)
			if ((st == nil) || (alHead(st) <= 0)) {
				sysUnlink(outTmp)
				return alCat("Compiler produced empty interface for ", origPath)
			} else {
				txt := readFile(outTmp)
				sysUnlink(outTmp)
				_, perr := xalXifParse(txt)
				if alTruthy(perr) {
					return alCat("Compiler produced malformed interface for ", origPath, ": ", perr)
				} else if alTruthy(xalAtomicWriteAuthTs(alAt(job, 7), txt, out, 420, alCat("xif", alStr(idx)), ts)) {
					return nil
				} else {
					return alCat("Failed writing interface for ", origPath)
				}
			}
		}
	}
}

// Execute an 'mexp' job: verify source and HMAC-authenticated macro prelude, run xa-xao-expand-unit, and cache .xme.
// !caps: (!io !fs !exec)
func xalExecMexpJobNt(job []any, ts string) any {
	comp := alAt(job, 1)
	srcPath := alAt(job, 2)
	prePath := alAt(job, 3)
	meta := alAt(job, 4)
	out := alAt(job, 5)
	secret := alAt(job, 7)
	cdir := alAt(meta, 0)
	idx := alAt(meta, 1)
	srcH16 := alAt(meta, 2)
	srcSha := alAt(meta, 3)
	preSha := alAt(meta, 4)
	compKey := alAt(meta, 5)
	source := xalReadMatchingSourceNotry(srcPath, srcH16)
	preSrc := xalReadAuthenticNotry(secret, prePath)
	suffix := alCat("m", alStr(idx), "_", ts, ".aln")
	srcTmp := xalPathJoin(cdir, alCat(".tmp_msrc_", suffix))
	preTmp := xalPathJoin(cdir, alCat(".tmp_mpre_", suffix))
	outTmp := xalPathJoin(cdir, alCat(".tmp_xme_", suffix))
	if ((source == nil) || (!(alEqual(xalSha256Hex(source), srcSha)))) {
		return alCat("Source changed during XAO build: ", srcPath)
	} else if ((preSrc == nil) || (!(alEqual(xalSha256MultiHex([]any{compKey, "xmac2", preSrc}), preSha)))) {
		return alCat("Macro prelude authentication failed: ", prePath)
	} else {
		bytesWriteFile(source, srcTmp, 420)
		bytesWriteFile(preSrc, preTmp, 420)
		res := sysExec(
			[]any{
				comp,
				"--call",
				"xa-xao-expand-unit-xme",
				"--aln-file-arg",
				srcTmp,
				"--aln-file-arg",
				preTmp,
				"--arg",
				alStr(idx),
				"--raw",
				"--out",
				outTmp,
			},
			"",
		)
		rc := alHead(res)
		sysUnlink(srcTmp)
		sysUnlink(preTmp)
		if (!(rc == 0)) {
			sysUnlink(outTmp)
			return bytesConcat(
				[]any{
					"Compiler failed for ",
					srcPath,
					" (macro expansion, rc=",
					alStr(rc),
					"):\nstdout: ",
					xalTailStr(alHead(alTail(res)), 800),
					"\nstderr: ",
					xalTailStr(nth(2, res), 800),
				},
			)
		} else {
			st := sysStat(outTmp)
			if ((st == nil) || (alHead(st) < 0)) {
				sysUnlink(outTmp)
				return alCat("Compiler produced no macro expansion output for ", srcPath)
			} else {
				txt := func() any { if (alHead(st) == 0) { return "" }; return readFile(outTmp) }()
				sysUnlink(outTmp)
				if ((xalParseXmeMeta(txt) == nil) || (!(alEq(alAt(tryParseLisp(txt), 0), alSym("ok"))))) {
					return alCat("Compiler produced malformed macro expansion for ", srcPath)
				} else if alTruthy(xalAtomicWriteAuthTs(secret, txt, out, 420, alCat("xme", alStr(idx)), ts)) {
					return nil
				} else {
					return alCat("Failed writing macro expansion for ", srcPath)
				}
			}
		}
	}
}

// Encode verification and float contraction in the compiler build mode used by both cache keys and worker jobs; the
// `+fp-contract=fast` suffix mirrors the compiler's xa-xao-fp-contract-key and is absent for the default (off).
func xalCompilerBuildMode(tcMode string, verifyIr bool, fpc string) string {
	m := func() any { if alTruthy(verifyIr) { return alCat(tcMode, "+verify-ir") }; return tcMode }()
	if alEqual(fpc, "fast") {
		return alCat(m, "+fp-contract=fast")
	} else {
		return m
	}
}

// Append `+a64-lse` or `+no-a64-lse` onto a compiler build mode when an AArch64 LSE override is active.
func xalCompilerBuildModeLse(mode string, lse string) string {
	if alEqual(lse, "on") {
		return alCat(mode, "+a64-lse")
	} else if alEqual(lse, "off") {
		return alCat(mode, "+no-a64-lse")
	} else {
		return mode
	}
}

// Append `+a64-dotprod` or `+no-a64-dotprod` onto a compiler build mode when an AArch64 dotprod override is active.
func xalCompilerBuildModeDp(mode string, dp string) string {
	if alEqual(dp, "on") {
		return alCat(mode, "+a64-dotprod")
	} else if alEqual(dp, "off") {
		return alCat(mode, "+no-a64-dotprod")
	} else {
		return mode
	}
}

// Detect the verification suffix in an internally constructed compiler build mode.
func xalVerifyIrModeP(mode string) bool {
	return (stringFind(mode, "+verify-ir", 0) >= 0)
}

// Recover the typecheck mode (the text before the first `+` suffix) from an internally constructed build mode.
// local
func xalBuildTcMode(mode string) string {
	i := stringFind(mode, "+", 0)
	if (i < 0) {
		return mode
	} else {
		return alSub(mode, 0, i)
	}
}

// Compiler flags after `--` that a user-unit or stdlib job of build mode `mode` forwards (`--verify-ir`, `--fp-contract=fast`, `-O2`, `--acr`/`--acr-coop`).
// local
func xalBuildDdFlags(mode string) XalStrlist {
	return xalBuildDdFlagsExt(mode)
}

// Execute a base (_runtime/_stdlib) or user-unit XAO compilation job with TOCTOU-checked temp inputs.
// !caps: (!io !fs !exec)
func xalExecCompileJobXaoNt(job []any, ts string) any {
	kind := alAt(job, 0)
	comp := alAt(job, 1)
	outXao2 := alAt(job, 5)
	if alEq(kind, alSym("base")) {
		callFn := alAt(job, 2)
		label := alAt(job, 3)
		cdir := alAt(job, 4)
		bmode := alVecGetOr(job, 8, nil)
		dd := func() any {
			if stringp(bmode) {
				return xalBuildDdFlagsExt(bmode)
			} else if alTruthy(bmode) {
				return []any{"--verify-ir"}
			} else {
				return nil
			}
		}()
		return xalCompileOneXaoMode(
			[]any{comp, "--call", callFn},
			outXao2,
			label,
			cdir,
			label,
			alAt(job, 7),
			ts,
			dd,
		)
	} else {
		srcPath := alAt(job, 2)
		objId := alAt(job, 3)
		meta := alAt(job, 4)
		stem := alAt(meta, 0)
		extB := alAt(meta, 1)
		cdir := alAt(meta, 2)
		idx := alAt(meta, 3)
		origPath := alVecGetOr(meta, 5, srcPath)
		modeTag := alVecGetOr(meta, 6, nil)
		mode := alVecGetOr(meta, 7, "")
		tcMode := xalBuildTcMode(mode)
		callFn := xalXmeCallFn(
			func() any {
				if (alEq(modeTag, true) || alEqual(modeTag, "aarch64-linux")) {
					return "xa-compile-xao-a64"
				} else {
					return "xa-compile-xao-air-x64"
				}
			}(),
			srcPath,
		)
		source := xalReadMatchingSourceNotry(srcPath, alAt(meta, 4))
		tag := alCat("u", alStr(idx))
		suffix := alCat(tag, "_", ts, "_", objId, stem, ".aln")
		extTmp := xalPathJoin(cdir, alCat(".tmp_ext_", suffix))
		srcTmp := xalPathJoin(cdir, alCat(".tmp_source_", suffix))
		tcArgv := func() any {
			if alEqual(tcMode, "strict") {
				return []any{
					comp,
					"--call",
					callFn,
					"--strict-types",
					"--aln-file-arg",
					srcTmp,
					"--arg",
					objId,
					"--aln-file-arg",
					extTmp,
				}
			} else if alEqual(tcMode, "notc") {
				return []any{
					comp,
					"--call",
					callFn,
					"--no-typecheck",
					"--aln-file-arg",
					srcTmp,
					"--arg",
					objId,
					"--aln-file-arg",
					extTmp,
				}
			} else {
				return []any{
					comp,
					"--call",
					callFn,
					"--aln-file-arg",
					srcTmp,
					"--arg",
					objId,
					"--aln-file-arg",
					extTmp,
				}
			}
		}()
		if (source == nil) {
			return alCat("Source changed during XAO build: ", origPath)
		} else {
			bytesWriteFile(extB, extTmp, 420)
			bytesWriteFile(source, srcTmp, 420)
			err := xalCompileOneXaoMode(
				tcArgv,
				outXao2,
				alCat(stem, " (", origPath, ")"),
				cdir,
				tag,
				alAt(job, 7),
				ts,
				xalBuildDdFlags(mode),
			)
			sysUnlink(extTmp)
			sysUnlink(srcTmp)
			return err
		}
	}
}

// Unlink any leftover temporary data or .mac sidecar files from an aborted atomic cache write.
// !caps: !fs
func xalCleanupAtomicTmps(outPath string, tag string, ts string) any {
	dir := xalPathDirname(outPath)
	base := xalPathBasename(outPath)
	mpath := xalMacPath(outPath)
	mdir := xalPathDirname(mpath)
	mbase := xalPathBasename(mpath)
	sysUnlink(xalPathJoin(dir, alCat(".tmp_", tag, "_", ts, "_", base)))
	sysUnlink(xalPathJoin(mdir, alCat(".tmp_", tag, "m_", ts, "_", mbase)))
	return nil
}

// Clean up all temporary input/output/atomic files created by a failed or aborted compile/iface/mexp job.
// !caps: !fs
func xalCleanupJobTmps(job []any, ts string) any {
	kind := alAt(job, 0)
	out := alAt(job, 5)
	if alEq(kind, alSym("iface")) {
		meta := alAt(job, 4)
		cdir := alAt(meta, 0)
		idx := alAt(meta, 1)
		suffix := alCat("i", alStr(idx), "_", ts, ".aln")
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_isrc_", suffix)))
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_iitm_", suffix)))
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_xif_", suffix)))
		return xalCleanupAtomicTmps(out, alCat("xif", alStr(idx)), ts)
	} else if alEq(kind, alSym("mexp")) {
		meta := alAt(job, 4)
		cdir := alAt(meta, 0)
		idx := alAt(meta, 1)
		suffix := alCat("m", alStr(idx), "_", ts, ".aln")
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_msrc_", suffix)))
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_mpre_", suffix)))
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_xme_", suffix)))
		return xalCleanupAtomicTmps(out, alCat("xme", alStr(idx)), ts)
	} else if alEq(kind, alSym("upre")) {
		return xalCleanupUpreTmps(job, ts)
	} else if alEq(kind, alSym("base")) {
		label := alAt(job, 3)
		cdir := alAt(job, 4)
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_x1_", label, "_", ts, ".xao")))
		return xalCleanupAtomicTmps(out, label, ts)
	} else {
		objId := alAt(job, 3)
		meta := alAt(job, 4)
		stem := alAt(meta, 0)
		cdir := alAt(meta, 2)
		idx := alAt(meta, 3)
		tag := alCat("u", alStr(idx))
		suffix := alCat(tag, "_", ts, "_", objId, stem, ".aln")
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_ext_", suffix)))
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_source_", suffix)))
		sysUnlink(xalPathJoin(cdir, alCat(".tmp_x1_", tag, "_", ts, ".xao")))
		return xalCleanupAtomicTmps(out, tag, ts)
	}
}

// Dispatch a tagged compile job ('iface, 'mexp, 'upre, 'base, or 'user) without !try.
// !caps: (!io !fs !exec)
func xalExecCompileJobNt(job []any, ts string) any {
	if alEq(alAt(job, 0), alSym("iface")) {
		return xalExecIfaceJobNt(job, ts)
	} else if alEq(alAt(job, 0), alSym("mexp")) {
		return xalExecMexpJobNt(job, ts)
	} else if alEq(alAt(job, 0), alSym("upre")) {
		return xalExecUpreJobNt(job, ts)
	} else {
		return xalExecCompileJobXaoNt(job, ts)
	}
}

// Run a compile job under xa-try, cleaning up all temporary files if an exception occurs.
// !caps: (!io !fs !exec !try)
func xalExecCompileJob(job []any) any {
	ts := alStr(sysTimeNs())
	tr := xaTry(
		func() any {
			return xalExecCompileJobNt(job, ts)
		},
	)
	if alEq(alAt(tr, 0), alSym("ok")) {
		return alAt(tr, 1)
	} else {
		xalCleanupJobTmps(job, ts)
		return alAt(tr, 1)
	}
}

// Tag each compile job with its manifest-order index and size for LPT scheduling with deterministic error reporting.
func xalTagCompJobs(jobs XalVeclist, idx int64, acc XalVeclist) XalVeclist {
	if (jobs == nil) {
		return reverse(acc)
	} else {
		j := alHead(jobs)
		return xalTagCompJobs(alTail(jobs), alWrap((idx + 1)), alCons([]any{idx, j, alAt(j, 6)}, acc))
	}
}

// Extract the lowest-index queued job strictly before `limit`, dropping all queued jobs at or after `limit`.
func xalCompTakeEarliest(xs XalVeclist, limit int64, best any, restRev XalVeclist) struct{ Head *[]any; Tail XalVeclist } {
	if (xs == nil) {
		return struct{ Head *[]any; Tail XalVeclist }{Head: best, Tail: reverse(restRev)}
	} else {
		it := alHead(xs)
		idx := alAt(it, 0)
		if (idx >= limit) {
			return xalCompTakeEarliest(alTail(xs), limit, best, restRev)
		} else if ((best == nil) || (idx < alAt(best, 0))) {
			return xalCompTakeEarliest(
				alTail(xs),
				limit,
				it,
				func() any { if (best == nil) { return restRev }; return alCons(best, restRev) }(),
			)
		} else {
			return xalCompTakeEarliest(alTail(xs), limit, best, alCons(it, restRev))
		}
	}
}

// Actor worker loop executing indexed compile/iface/mexp jobs under xa-try and reporting ok/err with job index until nil shutdown.
// !caps: (!io !fs !exec !actors !try)
func xalCompWorkerLoop(parent AlPid[any]) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		item := __xar_msg
		_ = item
		idx := alAt(item, 0)
		job := alAt(item, 1)
		ts := alStr(sysTimeNs())
		tr := xaTry(
			func() any {
				return xalExecCompileJobNt(job, ts)
			},
		)
		err := func() any {
			if alEq(alAt(tr, 0), alSym("ok")) {
				return alAt(tr, 1)
			} else {
				xalCleanupJobTmps(job, ts)
				return alAt(tr, 1)
			}
		}()
		if alTruthy(err) {
			send(parent, []any{alSym("err"), self(), idx, err})
		} else {
			send(parent, []any{alSym("ok"), self(), idx})
		}
		return true
	}()
	if alTruthy(cont) {
		return xalCompWorkerLoop(parent)
	} else {
		return nil
	}
}

// Coordinator loop feeding indexed compile jobs to workers and reporting the lowest-index failing job deterministically.
// !caps: !actors
func xalCompPoolLoop(remJobs XalVeclist, pending int64, bestIdx int64, bestErr any) any {
	if (pending <= 0) {
		return bestErr
	} else {
		msg := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 4) && (alAt(__xar_msg, 0) == alSym("err")) && true && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				err := alAt(__xar_msg, 3)
				_ = err
				return []any{wpid, idx, err}
			}
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 3) && (alAt(__xar_msg, 0) == alSym("ok")) && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				return []any{wpid, idx, nil}
			}
			return nil
		}()
		wpid := alAt(msg, 0)
		idx := alAt(msg, 1)
		err := alAt(msg, 2)
		better := ((!(err == nil)) && ((bestIdx < 0) || (idx < bestIdx)))
		nbestIdx := func() any { if alTruthy(better) { return idx }; return bestIdx }()
		nbestErr := func() any { if alTruthy(better) { return err }; return bestErr }()
		if ((remJobs == nil) || (nbestIdx == 0)) {
			send(wpid, nil)
			return xalCompPoolLoop(nil, alWrap((pending - 1)), nbestIdx, nbestErr)
		} else if (nbestIdx < 0) {
			send(wpid, alHead(remJobs))
			return xalCompPoolLoop(alTail(remJobs), pending, nbestIdx, nbestErr)
		} else {
			pick := xalCompTakeEarliest(remJobs, nbestIdx, nil, nil)
			nxt := alHead(pick)
			nrem := alTail(pick)
			if (nxt == nil) {
				send(wpid, nil)
				return xalCompPoolLoop(nil, alWrap((pending - 1)), nbestIdx, nbestErr)
			} else {
				send(wpid, nxt)
				return xalCompPoolLoop(nrem, pending, nbestIdx, nbestErr)
			}
		}
	}
}

// Execute compile jobs sequentially, stopping on the first error.
// !caps: (!io !fs !exec !try)
func xalRunCompileSeq(jobs XalVeclist) any {
	if (jobs == nil) {
		return nil
	} else {
		err := xalExecCompileJob(alHead(jobs))
		if alTruthy(err) {
			return err
		} else {
			return xalRunCompileSeq(alTail(jobs))
		}
	}
}

// Spawn n actor workers for parallel XAO/interface/macro-expansion compilation.
// !caps: (!io !fs !exec !actors !try)
func xalSpawnCompWorkers(parent AlPid[any], n int64, acc []AlPid[any]) []AlPid[any] {
	if (n <= 0) {
		return acc
	} else {
		return xalSpawnCompWorkers(
			parent,
			alWrap((n - 1)),
			alCons(spawn(xalCompWorkerLoop, []any{parent}), acc),
		)
	}
}

// Run compile jobs sequentially or across an LPT-sorted multicore actor pool, reporting the lowest-index error deterministically.
// !caps: (!io !fs !exec !actors !try)
func xalRunCompileJobs(jobs XalVeclist, workers int64) any {
	if (jobs == nil) {
		return nil
	} else if ((workers <= 1) || (alTail(jobs) == nil)) {
		return xalRunCompileSeq(jobs)
	} else {
		sorted := xalSortVdesc(xalTagCompJobs(jobs, 0, nil), 2)
		nw := xalMin2(workers, xalListLen(sorted))
		pids := xalSpawnCompWorkers(self(), nw, nil)
		rem, pend := xalDispatchInit(pids, sorted, 0)
		return xalCompPoolLoop(rem, pend, -1, nil)
	}
}

// 8c. Fast Zero-Copy Direct XAO2 Loading (O(1) per file, zero actor msg copy overhead!)
// Decode cached objects in manifest order, reusing authenticated bytes from a plan-hit list or an incremental path->bytes map.
// !caps: (!fs-ro !try)
func xalLoadXao2SeqMap(key string, paths XalStrlist, verifiedRaws XalStrlist, rawsMap any, acc XalVeclist) (any, any) {
	if (paths == nil) {
		return reverse(acc), nil
	} else {
		p := alHead(paths)
		raw := func() any {
			if alTruthy(verifiedRaws) {
				return alHead(verifiedRaws)
			} else if alTruthy(rawsMap) {
				return alGet(rawsMap, p)
			} else {
				return nil
			}
		}()
		obj, err := func() any { if alTruthy(raw) { return xalDecodeXao2Safe(raw) }; return xalLoadXao2File(key, p) }()
		if alTruthy(err) {
			return nil, err
		} else {
			return xalLoadXao2SeqMap(
				key,
				alTail(paths),
				func() any { if alTruthy(verifiedRaws) { return alTail(verifiedRaws) }; return nil }(),
				rawsMap,
				alCons(obj, acc),
			)
		}
	}
}

// Manifest-level content-verified plan key: hashes comp-key + every (path, src-hash16)
// Return the default x86-64 binary plan cache filename (_plan_v2.bin).
func xalPlanFileName() string {
	return "_plan_v2.bin"
}

// Return the default x86-64 binary signature cache filename (_sigs_v8.bin).
func xalSigFileName() string {
	return "_sigs_v8.bin"
}

// Return the target-qualified binary plan cache filename so x86-64 and AArch64 caches stay isolated.
func xalPlanFileNameFor(target any) string {
	if ((target == nil) || alEqual(target, "x86_64-linux")) {
		return "_plan_v2.bin"
	} else {
		return alCat("_plan_v2_", target, ".bin")
	}
}

// Return the target-qualified binary signature cache filename for the active target architecture.
func xalSigFileNameFor(target any) string {
	if ((target == nil) || alEqual(target, "x86_64-linux")) {
		return "_sigs_v8.bin"
	} else {
		return alCat("_sigs_v8_", target, ".bin")
	}
}

// Single source of truth for the .xao2 cache format version; bump whenever cached object metadata changes
// meaning (CAP_CHECKED bit 9 !ffi and bit 16 did), so every pre-existing cached object and plan misses instead of being reused.
func xalCacheFormatVer() string {
	return "private-xao-v9"
}

// Derive the compiler coherence key by SHA-256 hashing the format tag, target, and SHA-256 of compiler binary bytes (zero 16 MiB copy).
func xalCompilerCacheKey(target string, compBytes string) string {
	return xalHash16Multi([]any{xalCacheFormatVer(), target, sha256(compBytes)})
}

// Derive the compiler coherence key with optional typecheck mode isolation (`""`, `"strict"`, `"notc"`).
func xalCompilerCacheKeyTc(target string, tcMode string, compBytes string) string {
	if ((tcMode == nil) || alEqual(tcMode, "")) {
		return xalCompilerCacheKey(target, compBytes)
	} else {
		return xalHash16Multi([]any{xalCacheFormatVer(), target, alCat("tc:", tcMode), sha256(compBytes)})
	}
}

// Accumulate (path, src-hash16) pairs from fstats into a multi-part manifest content hash.
func xalManifestKeyLoop(fstats XalVeclist, acc XalStrlist) string {
	if (fstats == nil) {
		return xalHash16Multi(reverse(acc))
	} else {
		fs := alHead(fstats)
		return xalManifestKeyLoop(alTail(fstats), alCons(alAt(fs, 4), alCons(alAt(fs, 1), acc)))
	}
}

// Compute the XPL2 manifest-level cache key over the scanner version, compiler key, and every source path and content hash.
func xalManifestKey(compKey string, fstats XalVeclist) string {
	return xalManifestKeyLoop(fstats, []any{"xpl2", xalSigScannerVer(), compKey})
}

// Binary Plan Cache (_plan_v2.bin, magic "XPL2")
// Atomically write and HMAC-sign the XPL2 manifest plan cache (_plan_v2*.bin).
// !caps: (!io !fs)
func xalSavePlan(key string, planPath string, mkey string, includeStdlib bool, allX2Paths XalStrlist) bool {
	hdr := []any{
		bytesU32(xalListLen(allX2Paths)),
		bytesU32(func() any { if alTruthy(includeStdlib) { return 1 }; return 0 }()),
		mkey,
		"XPL2",
	}
	blob := xalPackSymsLoop(allX2Paths, hdr)
	return xalAtomicWriteAuth(key, blob, planPath, 420, "plan")
}

// Check whether a decoded cache path string contains an embedded NUL byte.
func xalHasNulP(s string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if (alAt(s, i) == 0) {
		return true
	} else {
		return xalHasNulP(s, alWrap((i + 1)), n)
	}
}

// Compare a segment by length and bytes so validation never copies the path.
// local
func xalBadPlanSegmentP(s string, start int64, end int64) bool {
	width := alWrap((end - start))
	return ((width == 0) ||
		((width <= 2) &&
			(alAt(s, start) == 46) &&
			((width == 1) || (alAt(s, alWrap((start + 1))) == 46))))
}

// Reject empty, '.', or '..' path segments by jumping from separator to separator.
// local
func xalBadRelSegsP(s string, n int64, start int64) bool {
	slash := bytesFindByte(s, start, 47)
	if (slash < 0) {
		return xalBadPlanSegmentP(s, start, n)
	} else {
		return (alTruthy(xalBadPlanSegmentP(s, start, slash)) ||
			alTruthy(xalBadRelSegsP(s, n, alWrap((slash + 1)))))
	}
}

// Validate plan paths without building a prefix or copying the basename out of the packed path.
// local
func xalValidPlanPathP(p string, cacheDir string) bool {
	pn := alLen(p)
	cn := alLen(cacheDir)
	if ((pn == 0) || (bytesFindByte(p, 0, 0) >= 0)) {
		return nil
	} else if ((cn == 0) || alEqual(cacheDir, ".")) {
		return (!(alTruthy(xalBadRelSegsP(p, pn, 0))))
	} else {
		start := func() any { if (alAt(cacheDir, alWrap((cn - 1))) == 47) { return cn }; return alWrap((cn + 1)) }()
		return ((start < pn) &&
			alTruthy(stringEqAt(p, 0, cacheDir)) &&
			(alAt(p, alWrap((start - 1))) == 47) &&
			(bytesFindByte(p, start, 47) < 0) &&
			(!(alTruthy(xalBadPlanSegmentP(p, start, pn)))))
	}
}

// Decode and validate each object path, rejecting plans copied outside their original cache directory.
// Stat only while estimating parallel work; the authenticated reader handles absence on either path.
// local
// !caps: (!fs-ro !try)
func xalDecPlanPaths(buf string, pos int64, n int64, rem int64, cacheDir string, acc XalStrlist, bytesLeft int64) any {
	if (rem <= 0) {
		if (pos == n) {
			return alValues(reverse(acc), true, (bytesLeft == 0))
		} else {
			return alValues(nil, nil, nil)
		}
	} else if (pos >= n) {
		return alValues(nil, nil, nil)
	} else {
		p, np := xalReadStrAt(buf, pos)
		if (!(alTruthy(xalValidPlanPathP(p, cacheDir)))) {
			return alValues(nil, nil, nil)
		} else if (bytesLeft == 0) {
			return xalDecPlanPaths(buf, np, n, alWrap((rem - 1)), cacheDir, alCons(p, acc), 0)
		} else {
			st := xalStatQuiet(p)
			if (st == nil) {
				return alValues(nil, nil, nil)
			} else {
				size := alHead(st)
				left := func() any { if (size >= bytesLeft) { return 0 }; return alWrap((bytesLeft - size)) }()
				return xalDecPlanPaths(buf, np, n, alWrap((rem - 1)), cacheDir, alCons(p, acc), left)
			}
		}
	}
}

// Validate an authenticated _plan_v2.bin header and decode its object paths: (values ok inc-std paths parallel-work).
// A manifest-key mismatch or rejected path is a quiet miss (ok nil); a malformed header or count raises an error.
// local
// !caps: (!fs-ro !try)
func xalPlanPaths(buf string, mkey string, cacheDir string, workers int64) any {
	if (alLen(buf) < 76) {
		panic("Truncated _plan_v2.bin header")
	} else if (!(alTruthy(stringEqAt(buf, 0, "XPL2")))) {
		panic("Invalid _plan_v2.bin header")
	} else if (!(alTruthy(stringEqAt(buf, 4, mkey)))) {
		return alValues(nil, nil, nil, nil)
	} else {
		incStd := (!(xalReadU32At(buf, 68) == 0))
		cnt := xalReadU32At(buf, 72)
		if ((cnt < 0) || (cnt > 1000000)) {
			panic("Invalid _plan_v2.bin entry count")
		} else {
			paths, ok, parallelWork := xalDecPlanPaths(
	buf,
	76,
	alLen(buf),
	cnt,
	cacheDir,
	nil,
	func() any { if ((workers > 1) && (cnt >= 16)) { return 4194304 }; return 0 }(),
)
			return alValues(ok, incStd, paths, parallelWork)
		}
	}
}

// Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification in parallel.
// !caps: (!fs-ro !actors !try)
func xalTryLoadPlanPar(key any, planPath any, mkey any, cacheDir any, workers any) (any, any, any, any) {
	buf := xalReadAuthentic(key, planPath)
	if (buf == nil) {
		return nil, nil, nil, nil
	} else {
		ok, incStd, paths, parallelWork := xalPlanPaths(buf, mkey, cacheDir, workers)
		if (!alTruthy(ok)) {
			return nil, nil, nil, nil
		} else {
			raws, authentic := xalReadPlanObjectsPar(key, paths, workers, parallelWork)
			if alTruthy(authentic) {
				return true, incStd, paths, raws
			} else {
				return nil, nil, nil, nil
			}
		}
	}
}

// Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification.
// !caps: (!fs-ro !try)
func xalTryLoadPlan(key string, planPath string, mkey string, cacheDir string) (any, any, any, any) {
	buf := xalReadAuthentic(key, planPath)
	if (buf == nil) {
		return nil, nil, nil, nil
	} else {
		ok, incStd, paths, _ := xalPlanPaths(buf, mkey, cacheDir, 1)
		if (!alTruthy(ok)) {
			return nil, nil, nil, nil
		} else {
			raws, authentic := xalReadPlanObjects(key, paths, nil)
			if alTruthy(authentic) {
				return true, incStd, paths, raws
			} else {
				return nil, nil, nil, nil
			}
		}
	}
}

// Stage 1 helper: check precomputed (idx, read-path, sz, mt, h16) against sig cache keyed by orig-path
func xalPrepSources(origPaths XalStrlist, fstats XalVeclist, sigCache XalVecmap, hashesRev XalStrlist, sizesRev XalIntlist, hitsMap XalIdxvecmap, missesRev XalVeclist) []any {
	if (fstats == nil) {
		return []any{reverse(hashesRev), reverse(sizesRev), hitsMap, reverse(missesRev)}
	} else {
		origP := alHead(origPaths)
		fs := alHead(fstats)
		idx := alAt(fs, 0)
		readP := alAt(fs, 1)
		sz := alAt(fs, 2)
		mt := alAt(fs, 3)
		h16 := alAt(fs, 4)
		sigH16 := xalSigEntryHash(h16)
		ent := alGet(sigCache, origP)
		if (alTruthy(ent) &&
			alEqual(alAt(ent, 0), sz) &&
			alEqual(alAt(ent, 1), mt) &&
			alEqual(alAt(ent, 2), sigH16)) {
			return xalPrepSources(
				alTail(origPaths),
				alTail(fstats),
				sigCache,
				alCons(h16, hashesRev),
				alCons(sz, sizesRev),
				alPut(hitsMap, idx, ent),
				missesRev,
			)
		} else {
			return xalPrepSources(
				alTail(origPaths),
				alTail(fstats),
				sigCache,
				alCons(h16, hashesRev),
				alCons(sz, sizesRev),
				hitsMap,
				alCons([]any{idx, readP, sz, mt, h16, origP}, missesRev),
			)
		}
	}
}

// Split manifest sources into signature-cache hits and scan misses using size, mtime, and SHA-256 hash16.
func xalPrepAllSources(origPaths XalStrlist, fstats XalVeclist, sigCache XalVecmap) (any, any, any, any) {
	r := xalPrepSources(origPaths, fstats, sigCache, nil, nil, map[any]any{}, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Combine signature-cache hits and newly scanned summaries in manifest order, updating the sig cache and stdlib flag.
func xalMergeSummaries(paths XalStrlist, idx int64, hitMap XalIdxvecmap, missMap map[int64]any, sigCache XalVecmap, sumsRev XalVeclist, hasStd bool) []any {
	if (paths == nil) {
		return []any{reverse(sumsRev), sigCache, hasStd}
	} else {
		p := alHead(paths)
		h := alGet(hitMap, idx)
		sum := alOr(h, func() any { return missMap[idx] })
		ncache := func() any { if alTruthy(h) { return sigCache }; return alPut(sigCache, p, sum) }()
		nhstd := alOr(hasStd, func() any { return alAt(sum, 3) })
		return xalMergeSummaries(
			alTail(paths),
			alWrap((idx + 1)),
			hitMap,
			missMap,
			ncache,
			alCons(sum, sumsRev),
			nhstd,
		)
	}
}

// Merge all unit signature summaries and detect whether any user file defines xa-std-parse-lisp.
func xalMergeAllSummaries(paths XalStrlist, hitMap XalIdxvecmap, missMap map[int64]any, sigCache XalVecmap) (any, any, any) {
	r := xalMergeSummaries(paths, 0, hitMap, missMap, sigCache, nil, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2)
}

// Return the first source path whose parallel signature scan failed (e.g., source modified mid-build), or nil.
func xalFirstMissingScan(jobs XalVeclist, scans map[int64]any) any {
	if (jobs == nil) {
		return nil
	} else {
		job := alHead(jobs)
		if alTruthy(scans[alAt(job, 0)]) {
			return xalFirstMissingScan(alTail(jobs), scans)
		} else {
			return alVecGetOr(job, 5, alAt(job, 1))
		}
	}
}

// Advance past one packed EXPORT closure or cstring field (either local u32 offset or length-prefixed symbol).
func xalSkipExpField(ebin string, pos int64) int64 {
	off := xalReadU32At(ebin, pos)
	if (off == 4294967295) {
		slen := xalReadU32At(ebin, alWrap((pos + 4)))
		xalCheckRange(ebin, alWrap((pos + 8)), slen, "export field")
		return alWrap((pos + alWrap((8 + slen))))
	} else {
		return alWrap((pos + 4))
	}
}

// Seed the global function-arity map from the compiled _stdlib .xao2 object's packed EXPORT table.
func xalSeedStdlibSigs(ebin string, pos int64, n int64, gmap XalUniqintmap) XalUniqintmap {
	if (pos >= n) {
		return gmap
	} else {
		fn, p1 := xalReadStrAt(ebin, pos)
		p2 := xalSkipExpField(ebin, p1)
		p3 := xalSkipExpField(ebin, p2)
		ar := xalU32ToI32(xalReadU32At(ebin, p3))
		return xalSeedStdlibSigs(ebin, alWrap((p3 + 4)), n, alPut(gmap, stringDowncase(fn), ar))
	}
}

// Merge one unit's ordered public definitions into global arity, uniqueness, and capability maps (last-def-wins).
func xalMergeTopOrdBin(tbin string, pos int64, n int64, gmap XalIntmap, umap XalIntmap, cmap XalIntmap) (any, any, any) {
	if (pos >= n) {
		return gmap, umap, cmap
	} else {
		nm, p1 := xalReadStrAt(tbin, pos)
		ar := xalU32ToI32(xalReadU32At(tbin, p1))
		return xalMergeTopOrdBin(
			tbin,
			alWrap((p1 + 4)),
			n,
			alPut(gmap, nm, ar),
			func() any { if alHas(umap, nm) { return alDel(umap, nm) }; return umap }(),
			xalT18cDelBor(func() any { if alHas(cmap, nm) { return alDel(cmap, nm) }; return cmap }(), nm),
		)
	}
}

// Fold every unit's packed public definitions, !unique masks, and capability masks into the global signature maps. A
// unit's Wave-T18 borrow masks ride in the capability map under the reserved `" ?b <name>"` keys (no symbol starts
// with a space), so the extern channel needs no fourth map.
func xalMergeAllSigsLoop(sums XalVeclist, gmap XalIntmap, umap XalIntmap, cmap XalIntmap) (any, any, any) {
	if (sums == nil) {
		return gmap, umap, cmap
	} else {
		sum := alHead(sums)
		tbin := alAt(sum, 4)
		ubin := alAt(sum, 8)
		cpbin := alAt(sum, 9)
		gm1, um1, cm1 := xalMergeTopOrdBin(tbin, 0, alLen(tbin), gmap, umap, cmap)
		um2 := func() any { if (alLen(ubin) == 0) { return um1 }; return xalUnpackU64MapLoop(ubin, 0, alLen(ubin), um1) }()
		__th_1 := func() any { if (alLen(cpbin) == 0) { return cm1 }; return xalUnpackU64MapLoop(cpbin, 0, alLen(cpbin), cm1) }()
		__th_2 := xalT18cMergeBor(xalT18cSumBor(sum), __th_1)
		return xalMergeAllSigsLoop(alTail(sums), gm1, um2, __th_2)
	}
}

// Build the merged cross-unit global arity, uniqueness, and capability maps from all unit summaries.
func xalMergeAllSigs(sums XalVeclist, gmap XalIntmap, umap XalIntmap, cmap XalIntmap) any {
	return xalMergeAllSigsLoop(sums, gmap, umap, cmap)
}

// Encode an extern signature entry as arity, (arity . umask), (arity umask . cmask) or, with a Wave-T18 borrow mask,
// (arity umask cmask . bmask) depending on nonzero masks.
func xalExtSigVal(sym string, ar int64, umap XalIntmap, cmap XalIntmap) any {
	um := func() any {
		u := alMapGetOr(umap, sym, 0)
		if (u > 0) {
			return u
		} else {
			return 0
		}
	}()
	cm := func() any {
		c := alMapGetOr(cmap, sym, 0)
		if (c > 0) {
			return c
		} else {
			return 0
		}
	}()
	bm := xalT18cBorOf(cmap, sym)
	if (bm > 0) {
		return alCons(ar, alCons(um, alCons(cm, bm)))
	} else if (cm > 0) {
		return alCons(ar, alCons(um, cm))
	} else if (um > 0) {
		return alCons(ar, um)
	} else {
		return ar
	}
}

// Resolve a unit's external candidate symbols against global signature maps into an externs alist.
func xalCollectExternsBin(cbin string, pos int64, n int64, gmap XalIntmap, umap XalIntmap, cmap XalIntmap, acc []XalStranypair) []XalStranypair {
	if (pos >= n) {
		return acc
	} else {
		sym, npos := xalReadStrAt(cbin, pos)
		v := alGet(gmap, sym)
		if alTruthy(v) {
			return xalCollectExternsBin(
				cbin,
				npos,
				n,
				gmap,
				umap,
				cmap,
				alCons(alCons(sym, xalExtSigVal(sym, v, umap, cmap)), acc),
			)
		} else {
			return xalCollectExternsBin(cbin, npos, n, gmap, umap, cmap, acc)
		}
	}
}

// Check whether any manifest unit declares external (import ...) dependencies.
func xalAnyImportsP(sums XalVeclist) bool {
	if (sums == nil) {
		return nil
	} else if (alLen(alAt(alHead(sums), 6)) > 0) {
		return true
	} else {
		return xalAnyImportsP(alTail(sums))
	}
}

// Index '<module>/<fn>' global definitions by module prefix (supporting hierarchical modules a/b/fn) for fast import extern expansion.
func xalBuildModSigMapLoop(keys XalStrlist, gmap XalIntmap, umap XalIntmap, cmap XalIntmap, msm map[string][]XalStranypair) map[string][]XalStranypair {
	if (keys == nil) {
		return msm
	} else {
		k := alHead(keys)
		sl := xalXifLastSlash(k, 0, alLen(k), -1)
		if (sl <= 0) {
			return xalBuildModSigMapLoop(alTail(keys), gmap, umap, cmap, msm)
		} else {
			mname := alSub(k, 0, sl)
			ent := alCons(k, xalExtSigVal(k, alMapGetOr(gmap, k, 0), umap, cmap))
			cur := alMapGetOr(msm, mname, nil)
			return xalBuildModSigMapLoop(alTail(keys), gmap, umap, cmap, alPut(msm, mname, alCons(ent, cur)))
		}
	}
}

// Build the module->signatures index when at least one unit uses (import ...).
func xalBuildModSigMap(sums XalVeclist, gmap XalIntmap, umap XalIntmap, cmap XalIntmap) map[string][]XalStranypair {
	if alTruthy(xalAnyImportsP(sums)) {
		return xalBuildModSigMapLoop(mapKeys(gmap), gmap, umap, cmap, map[any]any{})
	} else {
		return map[string][]XalStranypair{}
	}
}

// Build a set of a unit's own public definition names so imported module signatures never shadow self definitions.
func xalCollectTbinSet(tbin string, pos int64, n int64, acc XalUniqstrset) XalUniqstrset {
	if (pos >= n) {
		return acc
	} else {
		nm, p1 := xalReadStrAt(tbin, pos)
		return xalCollectTbinSet(tbin, alWrap((p1 + 4)), n, alPut(acc, nm, true))
	}
}

// Resolve a unit's candidate symbol references into a deduplicated externs HAMT map.
func xalCollectExternsMap(cbin string, pos int64, n int64, gmap XalIntmap, umap XalIntmap, cmap XalIntmap, acc XalUniqanymap) XalUniqanymap {
	if (pos >= n) {
		return acc
	} else {
		sym, npos := xalReadStrAt(cbin, pos)
		v := alGet(gmap, sym)
		if alTruthy(v) {
			return xalCollectExternsMap(
				cbin,
				npos,
				n,
				gmap,
				umap,
				cmap,
				alPut(acc, sym, xalExtSigVal(sym, v, umap, cmap)),
			)
		} else {
			return xalCollectExternsMap(cbin, npos, n, gmap, umap, cmap, acc)
		}
	}
}

// Add an imported module's exported signatures to a unit's externs map, skipping names defined by the unit itself.
func xalAddModSigs(ents []XalStranypair, selfSigs XalStrset, acc XalUniqanymap) XalUniqanymap {
	if (ents == nil) {
		return acc
	} else {
		e := alHead(ents)
		k := alHead(e)
		if alHas(selfSigs, k) {
			return xalAddModSigs(alTail(ents), selfSigs, acc)
		} else {
			return xalAddModSigs(alTail(ents), selfSigs, alPut(acc, k, alTail(e)))
		}
	}
}

// Expand all (import <mod>) declarations in a unit into its externs map.
func xalCollectImportExterns(ibin string, pos int64, n int64, modSigMap map[string][]XalStranypair, selfSigs XalStrset, acc XalUniqanymap) XalUniqanymap {
	if (pos >= n) {
		return acc
	} else {
		impMod, npos := xalReadStrAt(ibin, pos)
		ents := alMapGetOr(modSigMap, impMod, nil)
		return xalCollectImportExterns(ibin, npos, n, modSigMap, selfSigs, xalAddModSigs(ents, selfSigs, acc))
	}
}

// Convert a HAMT map into an association list over the given key list.
func xalMapToAlist[K any, V any](keys []K, mp map[K]V, acc []struct{ Head K; Tail V }) []struct{ Head K; Tail V } {
	if (keys == nil) {
		return acc
	} else {
		key := alHead(keys)
		return xalMapToAlist(alTail(keys), mp, alCons(alCons(key, mp[key]), acc))
	}
}

// The compiler itself derives each module's interface (`xa-xao-iface`, run once
// per distinct source+compiler and cached as an authenticated xif_<key>.xif
// file). Line protocol: "XIF1" / "T trig..." / "M <meta>" / "S <name> <ar> <stub>".
// A dependent module receives (xif-meta ..)/(xif-sig ..) items for exactly the
// sibling names it references; they are part of its object cache key, so a
// changed interface recompiles precisely the dependents that use it.
// Find the offset of the next LF byte or end-of-text in an XIF1 interface buffer.
func xalXifLineEnd(text string, pos int64, n int64) int64 {
	nl := stringFind(text, "\n", pos)
	if (nl < 0) {
		return n
	} else {
		return nl
	}
}

// Split an XIF1 'T' trigger line on ASCII spaces and unescape each token, failing closed on malformed escapes.
func xalXifSplitSp(s string, i int64, n int64, start int64, acc XalStrlist) any {
	if (i >= n) {
		if (start < n) {
			u := xalUnescSlice(s, start, n)
			if (u == nil) {
				return alValues(nil, "Malformed interface trigger line")
			} else {
				return alValues(reverse(alCons(u, acc)), nil)
			}
		} else {
			return alValues(reverse(acc), nil)
		}
	} else if (alAt(s, i) == 32) {
		if (start < i) {
			u := xalUnescSlice(s, start, i)
			if (u == nil) {
				return alValues(nil, "Malformed interface trigger line")
			} else {
				return xalXifSplitSp(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(u, acc))
			}
		} else {
			return xalXifSplitSp(s, alWrap((i + 1)), n, alWrap((i + 1)), acc)
		}
	} else {
		return xalXifSplitSp(s, alWrap((i + 1)), n, start, acc)
	}
}

// Reverse single-line XIF1 payload escapes (\\, \n, \r) on s[a,b), returning nil on malformed escapes or raw CR/LF.
func xalXifUnescLineLoop(s string, i int64, b int64, start int64, acc XalStrlist) any {
	if (i >= b) {
		return bytesConcat(reverse(alCons(alSub(s, start, b), acc)))
	} else if ((alAt(s, i) == 10) || (alAt(s, i) == 13)) {
		return nil
	} else if (!(alAt(s, i) == 92)) {
		return xalXifUnescLineLoop(s, alWrap((i + 1)), b, start, acc)
	} else if (alWrap((i + 1)) >= b) {
		return nil
	} else {
		c := alAt(s, alWrap((i + 1)))
		rep := func() any {
			if (c == 92) {
				return "\\"
			} else if (c == 110) {
				return "\n"
			} else if (c == 114) {
				return "\r"
			} else {
				return nil
			}
		}()
		if (rep == nil) {
			return nil
		} else {
			return xalXifUnescLineLoop(
				s,
				alWrap((i + 2)),
				b,
				alWrap((i + 2)),
				alCons(rep, alCons(alSub(s, start, i), acc)),
			)
		}
	}
}

// Decode an escaped XIF1 'M' or 'S' payload slice, returning nil if framing escapes are malformed.
func xalXifUnescLine(s string, a int64, b int64) any {
	if (a >= b) {
		return nil
	} else {
		return xalXifUnescLineLoop(s, a, b, a, nil)
	}
}

// Check that xs is a proper list of non-empty strings (for validating __xa_mod_meta export/nullary/macro lists).
func xalXifStrListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && stringp(alHead(xs)) && (alLen(alHead(xs)) > 0)) {
		return xalXifStrListP(alTail(xs))
	} else {
		return nil
	}
}

// Check that xs is a proper list of (non-empty-string . non-neg-int) pairs (for validating __xa_mod_meta type lists).
func xalXifTypListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		e := alHead(xs)
		if (pairp(e) &&
			stringp(alHead(e)) &&
			(alLen(alHead(e)) > 0) &&
			numberp(alTail(e)) &&
			(alTail(e) >= 0)) {
			return xalXifTypListP(alTail(xs))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Check the parameter list of one Wave-T9C trait method: `(("<param>" <type>) ...)`, never dotted pairs, so a
// record stays readable by the one reader every tool shares.
func xalXifTraitParamsP(ps any) bool {
	if (ps == nil) {
		return true
	} else if pairp(ps) {
		p := alHead(ps)
		if (pairp(p) &&
			alTruthy(xalXifProperListP(p)) &&
			(xalListLen(p) == 2) &&
			stringp(alHead(p)) &&
			(alLen(alHead(p)) > 0)) {
			return xalXifTraitParamsP(alTail(ps))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Check the optional contract slot of a trait method: a non-empty proper list of `(requires e ...)` /
// `(ensures e ...)` / `(decreases e ...)` clauses, mirroring the compiler's `xa-tr-valid-ctrs-p`.
func xalXifTraitCtrsP(cs any) bool {
	if (cs == nil) {
		return true
	} else if pairp(cs) {
		c := alHead(cs)
		if (pairp(c) &&
			alTruthy(xalXifProperListP(c)) &&
			symbolp(alHead(c)) &&
			(!(alHead(c) == nil)) &&
			pairp(alTail(c)) &&
			alTruthy(func() any {
				h := stringDowncase(alStr(alHead(c)))
				return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
			}())) {
			return xalXifTraitCtrsP(alTail(cs))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Check the method list of a __xa_trait_meta record: each entry is
// `("<Method>" (("<param>" <type>) ...) <ret> ("<eff>" ...) [((requires ...) (ensures ...) ...)] [<default-p>])`
// with a declared return type; the fifth slot carries the method's contracts to impls in sibling units and the
// optional Wave-T11 sixth slot marks a method the trait declares a default body for.
func xalXifTraitMethodsP(ms any) bool {
	if (ms == nil) {
		return true
	} else if pairp(ms) {
		m := alHead(ms)
		if (pairp(m) &&
			alTruthy(xalXifProperListP(m)) &&
			alTruthy(xalXifTraitMethodShapeP(m)) &&
			stringp(nth(0, m)) &&
			(alLen(nth(0, m)) > 0) &&
			alTruthy(xalXifTraitParamsP(nth(1, m))) &&
			(!(nth(2, m) == nil)) &&
			alTruthy(xalXifStrListP(nth(3, m)))) {
			return xalXifTraitMethodsP(alTail(ms))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Check the slot count and optional tail slots of one trait method entry: 4 bare slots, a 5th carrying the
// method's contract clauses, or a Wave-T11 6th marking a method the trait declares a default body for (whose
// contract slot may be empty).
func xalXifTraitMethodShapeP(m any) bool {
	n := xalListLen(m)
	if (n == 4) {
		return true
	} else if (n == 5) {
		return (pairp(nth(4, m)) && alTruthy(xalXifTraitCtrsP(nth(4, m))))
	} else if (n == 6) {
		return (((nth(4, m) == nil) || (pairp(nth(4, m)) && alTruthy(xalXifTraitCtrsP(nth(4, m))))) &&
			((nth(5, m) == nil) || alEqual(nth(5, m), true)))
	} else {
		return nil
	}
}

// Check the optional Wave-T11 supertrait slot of a __xa_trait_meta record: a proper list of non-empty lowercased
// trait names, so `(trait (Ord a) :super (Eq a) ...)` publishes the supertraits an impl of `Ord` also owes.
func xalXifTraitSupersP(ss any) bool {
	if (ss == nil) {
		return true
	} else if pairp(ss) {
		if (stringp(alHead(ss)) && (alLen(alHead(ss)) > 0)) {
			return xalXifTraitSupersP(alTail(ss))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Check the optional Wave-T11 constraint slot of a __xa_impl_meta record: a proper list of
// `("<tparam>" "<trait>" ...)` entries, the obligations a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`
// places on its type arguments.
func xalXifImplConstraintsP(cs any) bool {
	if (cs == nil) {
		return true
	} else if pairp(cs) {
		c := alHead(cs)
		if (pairp(c) &&
			alTruthy(xalXifProperListP(c)) &&
			(xalListLen(c) >= 2) &&
			alTruthy(xalXifStrListP(c))) {
			return xalXifImplConstraintsP(alTail(cs))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Check the method list of a __xa_impl_meta record: each entry is `("<method>" "<mangled>")`, pairing a trait
// method with the impl helper name the shared mangling contract gives it.
func xalXifImplMethodsP(ms any) bool {
	if (ms == nil) {
		return true
	} else if pairp(ms) {
		m := alHead(ms)
		if (pairp(m) &&
			alTruthy(xalXifProperListP(m)) &&
			(xalListLen(m) == 2) &&
			stringp(nth(0, m)) &&
			(alLen(nth(0, m)) > 0) &&
			stringp(nth(1, m)) &&
			(alLen(nth(1, m)) > 0)) {
			return xalXifImplMethodsP(alTail(ms))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Validate that an unescaped XIF1 'M' payload parses as one well-formed __xa_struct_meta, __xa_data_meta, __xa_data_base, __xa_type_meta, __xa_mod_meta,
// Wave-T9C trait/impl, or Wave-T14 __xa_tgen_meta (`xal-tgen-valid-p`) / __xa_tgen_none / __xa_tgen_retry form.
// A __xa_type_meta record must carry its type-parameter list (effect parameters included, as "!e") in slot
// 3 with exactly `arity` entries, so a record with tparams and target swapped is rejected here rather than
// reaching the compiler's own interface validation.
func xalXifValidMetaP(m string) bool {
	r := tryParseLisp(m)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		fs := alAt(r, 1)
		return (pairp(fs) &&
			(alTail(fs) == nil) &&
			alTruthy(func() any {
				f := alHead(fs)
				return alAnd(
					pairp(f),
					func() any {
						return alAnd(
							xalXifProperListP(f),
							func() any {
								return alAnd(
									symbolp(alHead(f)),
									func() any {
										return func() any {
											h := stringDowncase(alStr(alHead(f)))
											if alEqual(h, "__xa_struct_meta") {
												return alAnd(
													(xalListLen(f) >= 4),
													func() any {
														return alAnd(
															stringp(nth(1, f)),
															func() any {
																return alAnd(
																	(alLen(nth(1, f)) > 0),
																	func() any {
																		return alAnd(
																			numberp(nth(2, f)),
																			func() any {
																				return alAnd(
																					(!(f64p(nth(2, f)))),
																					func() any {
																						return alAnd((nth(2, f) >= 0), func() any { return xalXifProperListP(nth(3, f)) })
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											} else if alEqual(h, "__xa_data_meta") {
												return alAnd(
													(xalListLen(f) >= 4),
													func() any {
														return alAnd(
															stringp(nth(1, f)),
															func() any {
																return alAnd(
																	(alLen(nth(1, f)) > 0),
																	func() any {
																		return alAnd(
																			numberp(nth(2, f)),
																			func() any {
																				return alAnd((!(f64p(nth(2, f)))), func() any { return xalXifProperListP(nth(3, f)) })
																			},
																		)
																	},
																)
															},
														)
													},
												)
											} else if alEqual(h, "__xa_data_base") {
												return ((xalListLen(f) == 3) &&
													stringp(nth(1, f)) &&
													(alLen(nth(1, f)) > 0) &&
													numberp(nth(2, f)) &&
													(!(f64p(nth(2, f)))) &&
													(nth(2, f) >= 1000) &&
													(nth(2, f) < 6401000) &&
													(alMod(alWrap((nth(2, f) - 1000)), 64) == 0))
											} else if alEqual(h, "__xa_type_meta") {
												return alAnd(
													alOr(
														(xalListLen(f) == 5),
														func() any {
															return alAnd(
																(xalListLen(f) == 6),
																func() any {
																	return alOr(alEq(nth(5, f), true), func() any { return xalXifRefMarkP(nth(5, f)) })
																},
															)
														},
													),
													func() any {
														return alAnd(
															stringp(nth(1, f)),
															func() any {
																return alAnd(
																	(alLen(nth(1, f)) > 0),
																	func() any {
																		return alAnd(
																			numberp(nth(2, f)),
																			func() any {
																				return alAnd(
																					(!(f64p(nth(2, f)))),
																					func() any {
																						return alAnd(
																							(nth(2, f) >= 0),
																							func() any {
																								return alAnd(xalXifStrListP(nth(3, f)), func() any { return (xalListLen(nth(3, f)) == nth(2, f)) })
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											} else if alEqual(h, "__xa_trait_meta") {
												return alAnd(
													(xalListLen(f) >= 5),
													func() any {
														return alAnd(
															(xalListLen(f) <= 6),
															func() any {
																return alAnd(
																	stringp(nth(1, f)),
																	func() any {
																		return alAnd(
																			(alLen(nth(1, f)) > 0),
																			func() any {
																				return alAnd(
																					stringp(nth(2, f)),
																					func() any {
																						return alAnd(
																							(alLen(nth(2, f)) > 0),
																							func() any {
																								return alAnd(
																									stringp(nth(3, f)),
																									func() any {
																										return alAnd(
																											(alLen(nth(3, f)) > 0),
																											func() any {
																												return alAnd(
																													xalXifProperListP(nth(4, f)),
																													func() any {
																														return alAnd(
																															pairp(nth(4, f)),
																															func() any {
																																return alAnd(
																																	xalXifTraitMethodsP(nth(4, f)),
																																	func() any {
																																		return alOr(
																																			(xalListLen(f) == 5),
																																			func() any {
																																				return alAnd(xalXifProperListP(nth(5, f)), func() any { return xalXifTraitSupersP(nth(5, f)) })
																																			},
																																		)
																																	},
																																)
																															},
																														)
																													},
																												)
																											},
																										)
																									},
																								)
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											} else if alEqual(h, "__xa_impl_meta") {
												return alAnd(
													(xalListLen(f) >= 4),
													func() any {
														return alAnd(
															(xalListLen(f) <= 5),
															func() any {
																return alAnd(
																	stringp(nth(1, f)),
																	func() any {
																		return alAnd(
																			(alLen(nth(1, f)) > 0),
																			func() any {
																				return alAnd(
																					stringp(nth(2, f)),
																					func() any {
																						return alAnd(
																							(alLen(nth(2, f)) > 0),
																							func() any {
																								return alAnd(
																									xalXifProperListP(nth(3, f)),
																									func() any {
																										return alAnd(
																											pairp(nth(3, f)),
																											func() any {
																												return alAnd(
																													xalXifImplMethodsP(nth(3, f)),
																													func() any {
																														return alOr(
																															(xalListLen(f) == 4),
																															func() any {
																																return alAnd(xalXifProperListP(nth(4, f)), func() any { return xalXifImplConstraintsP(nth(4, f)) })
																															},
																														)
																													},
																												)
																											},
																										)
																									},
																								)
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											} else if alEqual(h, "__xa_tgen_meta") {
												return alAnd(stringEqAt(m, 0, "(__xa_tgen_meta "), func() any { return xalTgenValidP(f) })
											} else if alEqual(h, "__xa_tgen_retry") {
												return (alEqual(m, "(__xa_tgen_retry)") && (xalListLen(f) == 1))
											} else if alEqual(h, "__xa_tgen_none") {
												return alAnd(
													stringEqAt(m, 0, "(__xa_tgen_none "),
													func() any {
														return alAnd(
															(xalListLen(f) == 3),
															func() any {
																return alAnd(
																	xalTgenNameP(nth(1, f)),
																	func() any {
																		return (stringp(nth(2, f)) && (alLen(nth(2, f)) > 0))
																	},
																)
															},
														)
													},
												)
											} else if alEqual(h, "__xa_xif_feat") {
												return alAnd(xalT18FeatMarkerP(m), func() any { return (xalListLen(f) == 2) })
											} else if alEqual(h, "__xa_mod_meta") {
												return alAnd(
													(xalListLen(f) == 6),
													func() any {
														return alAnd(
															stringp(nth(1, f)),
															func() any {
																return alAnd(
																	(alLen(nth(1, f)) > 0),
																	func() any {
																		return alAnd(
																			xalXifStrListP(nth(2, f)),
																			func() any {
																				return alAnd(
																					xalXifTypListP(nth(3, f)),
																					func() any {
																						return alAnd(xalXifStrListP(nth(4, f)), func() any { return xalXifStrListP(nth(5, f)) })
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											} else if alTruthy(xalT15MemberP(
												h,
												[]any{"__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat", "__xa_newtype_meta"},
											)) {
												return xalXifValidMeta2P(h, m, f)
											} else if alTruthy(xalXuHeadP(h)) {
												return xalXuValidP(h, m, f)
											} else if alEqual(h, "abi-entry") {
												return xaXaoAbiEntryFormOkP(f)
											} else {
												return nil
											}
										}()
									},
								)
							},
						)
					},
				)
			}()))
	}
}

// Check that xs is a proper list of non-nil symbols (generic/effect-polymorphic def header params).
func xalXifSymListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xalXifSymListP(alTail(xs))
	} else {
		return nil
	}
}

// Check one def header type-parameter entry: a bare `a`/`!e` symbol, a `(a Trait ...)` constraint, or a constraint with list effect args like `(Store a (!io !fs))`.
func xalXifHdrTparamP(x any) bool {
	return ((symbolp(x) && (!(x == nil))) ||
		(pairp(x) &&
			alTruthy(xalXifProperListP(x)) &&
			pairp(alTail(x)) &&
			symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alTruthy(xalT18HdrEntryArgsP(alTail(x)))))
}

// Check a def header's type-parameter list, accepting trait-constrained entries and Wave-T15/T18 `:where` tails beside plain tparams.
func xalXifHdrTparamListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) &&
		symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(xs))), ":where")) {
		return xalT15WhereP(alTail(xs))
	} else if (pairp(xs) && alTruthy(xalXifHdrTparamP(alHead(xs)))) {
		return xalXifHdrTparamListP(alTail(xs))
	} else {
		return nil
	}
}

// True for a refinement binder symbol, exactly as the compiler's `xa-ref-binder-sym-p`: not nil, `t`, `_`, a keyword,
// a `!` effect token or a module-qualified `a/b` name (the reserved `__xa_` space is rejected by the clean check).
// local
func xalXifBinderP(b any) bool {
	return (symbolp(b) &&
		(!(b == nil)) &&
		(!(alEq(b, true))) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(b))
			return ((alLen(s) > 0) &&
				(!(alAt(s, 0) == 58)) &&
				(!(alAt(s, 0) == 33)) &&
				(!(alEqual(s, "t"))) &&
				(!(alEqual(s, "nil"))) &&
				(!(alEqual(s, "_"))) &&
				(stringFind(s, "/", 0) < 0))
		}()))
}

// True when every element of `ps` is a call-shaped predicate `(head ...)` with a symbol head.
// local
func xalXifPredsP(ps any) bool {
	if (ps == nil) {
		return true
	} else if (pairp(ps) &&
		pairp(alHead(ps)) &&
		symbolp(alHead(alHead(ps))) &&
		(!(alHead(alHead(ps)) == nil))) {
		return xalXifPredsP(alTail(ps))
	} else {
		return nil
	}
}

// True when every chain level is `(binder pred ...)` with at least one predicate.
// local
func xalXifLevelsP(lvs any) bool {
	if (lvs == nil) {
		return true
	} else if (pairp(lvs) &&
		pairp(alHead(lvs)) &&
		alTruthy(xalXifBinderP(alHead(alHead(lvs)))) &&
		pairp(alTail(alHead(lvs))) &&
		alTruthy(xalXifPredsP(alTail(alHead(lvs))))) {
		return xalXifLevelsP(alTail(lvs))
	} else {
		return nil
	}
}

// Head of a container type node of a `(ctr T)` mark (`list`, `vec`, `vector`, `pvec`, `map`), or "".
// local
func xalXifCtrHead(x any) string {
	if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		h := stringDowncase(alStr(alHead(x)))
		n := xalListLen(x)
		if ((n == 2) &&
			(alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "vector") || alEqual(h, "pvec"))) {
			return h
		} else if ((n == 3) &&
			(alEqual(h, "vec") || alEqual(h, "vector")) &&
			(symbolp(nth(2, x)) || (numberp(nth(2, x)) && (!(f64p(nth(2, x))))))) {
			return h
		} else if ((n == 3) && alEqual(h, "map")) {
			return h
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// True for a record type node `(record item ...)`.
// local
func xalXifRecP(x any) bool {
	return (pairp(x) && symbolp(alHead(x)) && alEqual(stringDowncase(alStr(alHead(x))), "record"))
}

// True for a nullable type node `(? T)`.
// local
func xalXifOptP(x any) bool {
	return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), "?") && (xalListLen(x) == 2))
}

// True for the top of a `(ctr T)` mark: a container, a nullable container or alias name `(? Name)`, or a record.
// local
func xalXifCtrTopP(x any) bool {
	t0 := func() any { if alTruthy(xalXifOptP(x)) { return nth(1, x) }; return x }()
	return (alTruthy(xalXifRecP(t0)) ||
		(!(alEqual(xalXifCtrHead(t0), ""))) ||
		(alTruthy(xalXifOptP(x)) && symbolp(t0) && (!(t0 == nil)) && (!(alEq(t0, true)))))
}

// Field types of a record's items `(:k T)` / `(:k :opt T)` pushed onto `stk`; `&open` and its row stay out.
// local
func xalXifRecItems(items any, stk []any) []any {
	if (!pairp(items)) {
		return stk
	} else if (pairp(alHead(items)) && (xalListLen(alHead(items)) >= 2)) {
		return xalXifRecItems(alTail(items), alCons(alHead(reverse(alHead(items))), stk))
	} else {
		return xalXifRecItems(alTail(items), stk)
	}
}

// Validates every type node of a `(ctr T)` mark: names, length indices, containers, `(? T)`, record forms, and
// inline refinement specs `(Base binder pred ...)` with a valid binder and call-shaped predicates.
// local
func xalXifCtrTypesP(stk []any, n int64) bool {
	if (stk == nil) {
		return true
	} else if (n > 4096) {
		return nil
	} else if (symbolp(alHead(stk)) || (numberp(alHead(stk)) && (!f64p(alHead(stk))))) {
		return xalXifCtrTypesP(alTail(stk), alWrap((n + 1)))
	} else if (!(pairp(alHead(stk)) && alTruthy(xalXifProperListP(alHead(stk))))) {
		return nil
	} else if (!(alEqual(xalXifCtrHead(alHead(stk)), ""))) {
		return xalXifCtrTypesP(append(alTail(alHead(stk)), alTail(stk)), alWrap((n + 1)))
	} else if alTruthy(xalXifOptP(alHead(stk))) {
		return xalXifCtrTypesP(alCons(nth(1, alHead(stk)), alTail(stk)), alWrap((n + 1)))
	} else if alTruthy(xalXifRecP(alHead(stk))) {
		return xalXifCtrTypesP(xalXifRecItems(alTail(alHead(stk)), alTail(stk)), alWrap((n + 1)))
	} else if ((xalListLen(alHead(stk)) >= 3) &&
		symbolp(alHead(alHead(stk))) &&
		alTruthy(xalXifBinderP(nth(1, alHead(stk)))) &&
		alTruthy(xalXifPredsP(alTail(alTail(alHead(stk)))))) {
		return xalXifCtrTypesP(alTail(stk), alWrap((n + 1)))
	} else {
		return nil
	}
}

// Strict check of slot 5 of a `__xa_type_meta` record: `(refine (binder pred ...) ...)`, the base-first chain
// levels of a refined alias, or `(ctr T)`, the raw container, nullable container or record target of an alias that
// carries a refinement inside.
// local
func xalXifRefMarkP(m any) bool {
	return (pairp(m) &&
		alTruthy(xalXifProperListP(m)) &&
		symbolp(alHead(m)) &&
		pairp(alTail(m)) &&
		alTruthy(xalT21aCleanP([]any{m}, 0)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(m)))
			if alEqual(h, "refine") {
				return xalXifLevelsP(alTail(m))
			} else if alEqual(h, "ctr") {
				return alAnd(
					(alTail(alTail(m)) == nil),
					func() any {
						return alAnd(xalXifCtrTopP(nth(1, m)), func() any { return xalXifCtrTypesP([]any{nth(1, m)}, 0) })
					},
				)
			} else {
				return nil
			}
		}()))
}

// Check that xs is a proper nil-terminated list (rejecting dotted tails on XIF1 stubs).
func xalXifProperListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xalXifProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Count bound parameters in an XIF1 stub parameter list, excluding the `&rest` variadic marker.
func xalXifParamCount(ps any, acc int64) int64 {
	if (ps == nil) {
		return acc
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		return xalXifParamCount(alTail(ps), acc)
	} else {
		return xalXifParamCount(alTail(ps), alWrap((acc + 1)))
	}
}

// Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name, with optional expected arity (`< 0` skips arity match).
func xalXifValidStubArP(name string, ar int64, stub string) bool {
	r := tryParseLisp(stub)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		fs := alAt(r, 1)
		return (pairp(fs) &&
			(alTail(fs) == nil) &&
			alTruthy(func() any {
				f := alHead(fs)
				return alAnd(
					pairp(f),
					func() any {
						return alAnd(
							xalXifProperListP(f),
							func() any {
								return alAnd(
									symbolp(alHead(f)),
									func() any {
										return alAnd(
											func() any {
												h := stringDowncase(alStr(alHead(f)))
												return (alEqual(h, "def") || alEqual(h, "defun"))
											}(),
											func() any {
												return alAnd(
													pairp(alTail(f)),
													func() any {
														return alAnd(
															pairp(alTail(alTail(f))),
															func() any {
																return alAnd(
																	pairp(alTail(alTail(alTail(f)))),
																	func() any {
																		return alAnd(
																			xalXifProperListP(nth(2, f)),
																			func() any {
																				return alAnd(
																					xalXifRecordsOkP(xalXifStubParamTypes(nth(2, f), []any{alTail(alTail(alTail(f)))}), 0),
																					func() any {
																						return alAnd(
																							((ar < 0) || (xalXifParamCount(nth(2, f), 0) == ar)),
																							func() any {
																								return func() any {
																									hdr := nth(1, f)
																									if (symbolp(hdr) && (!(hdr == nil))) {
																										return alEqual(stringDowncase(alStr(hdr)), stringDowncase(name))
																									} else if (pairp(hdr) &&
																										symbolp(alHead(hdr)) &&
																										(!(alHead(hdr) == nil)) &&
																										pairp(alTail(hdr)) &&
																										alTruthy(xalXifHdrTparamListP(alTail(hdr)))) {
																										return alEqual(stringDowncase(alStr(alHead(hdr))), stringDowncase(name))
																									} else {
																										return nil
																									}
																								}()
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			}()))
	}
}

// Wave-T15: every `(record ...)` / `(!record ...)` form inside a stub's parameter list and return spec must follow
// the record grammar (keyword keys, `(:k T)` or `(:k :opt T)`, no duplicate key, `&open [r]` last), so a hand-edited
// `(record (:k))` is rejected rather than accepted as a well-formed list. Explicit stack; bounded node count.
func xalXifRecordsOkP(stk any, n int64) bool {
	if (stk == nil) {
		return true
	} else if (n > 100000) {
		return nil
	} else if (!pairp(alHead(stk))) {
		return xalXifRecordsOkP(alTail(stk), alWrap((n + 1)))
	} else if alTruthy(xalXifRecHeadP(alHead(alHead(stk)))) {
		return (alTruthy(xalXifRecItemsOkP(alTail(alHead(stk)), nil)) &&
			alTruthy(xalT21RecFieldsOkP(alTail(alHead(stk)))) &&
			alTruthy(xalXifRecordsOkP(xalXifRecPushTypes(alTail(alHead(stk)), alTail(stk)), alWrap((n + 1)))))
	} else if alTruthy(xalT18DynHeadP(alHead(alHead(stk)))) {
		return (alTruthy(xalT18DynTypeP(alHead(stk))) &&
			alTruthy(xalXifRecordsOkP(xalT18DynPushTypes(alHead(stk), alTail(stk)), alWrap((n + 1)))))
	} else if alTruthy(xalT21VecFormP(alHead(stk))) {
		return (alTruthy(xalT21VecTypeOkP(alHead(stk))) &&
			alTruthy(xalXifRecordsOkP(xalT21VecPushTypes(alHead(stk), alTail(stk)), alWrap((n + 1)))))
	} else {
		return xalXifRecordsOkP(xalXifPushElems(alHead(stk), alTail(stk)), alWrap((n + 1)))
	}
}

// Pushes every element of list `xs` (and an improper tail atom) onto the walk stack `rem`.
func xalXifPushElems(xs any, rem any) any {
	if (xs == nil) {
		return rem
	} else if (!pairp(xs)) {
		return alCons(xs, rem)
	} else {
		return xalXifPushElems(alTail(xs), alCons(alHead(xs), rem))
	}
}

// Type positions of a stub: each typed parameter's annotation (never a binder name, so a parameter called `record`
// is not read as a type), pushed in front of `acc` (the return spec and capability tail).
func xalXifStubParamTypes(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return xalXifStubParamTypes(alTail(ps), alCons(alTail(alHead(ps)), acc))
	} else {
		return xalXifStubParamTypes(alTail(ps), acc)
	}
}

// True for the `record` / `!record` type heads.
func xalXifRecHeadP(h any) bool {
	return (symbolp(h) &&
		(!(h == nil)) &&
		(alEqual(stringDowncase(alStr(h)), "record") || alEqual(stringDowncase(alStr(h)), "!record")))
}

// True for a keyword record key symbol (`:k`, at least one byte after the colon).
func xalXifRecKwP(k any) bool {
	return (symbolp(k) && (!(k == nil)) && (alLen(alStr(k)) >= 2) && (alAt(alStr(k), 0) == 58))
}

