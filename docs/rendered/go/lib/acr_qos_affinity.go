// [Alien pure view (go) | 37 fns, 0 structs | 13 effectful]
// effects: sys-exec=1
package acr_qos_affinity

// Alien semantics helpers used below
type AlSym string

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

// module acr_qos_affinity

// export: qos-parse-uint, qos-environ-get, qos-read-proc, qos-parse-cpu-list, qos-format-cpu-list, qos-affinity-syscall-nr, qos-get-affinity, qos-thread-affinity, qos-cpu-count, qos-threads, qos-thread-cpu, qos-set-thread-affinity, qos-pin-worker, qos-pin-workers, qos-pin-tool

// import result as res

// import common_util as _cu

// Parse a non-negative decimal integer at [i, n) of s, returning -1 on an empty, non-digit, or
// oversized (> 12 digits) field; the bound is checked before multiplying, so it never wraps.
// local
func qosParseUintLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57) && (acc < 100000000000)) {
		return qosParseUintLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((alWrap((func() any { if (acc < 0) { return 0 }; return acc }() * 10)) + alWrap((alAt(s, i) - 48)))),
		)
	} else {
		return -1
	}
}

// Parse a whole string as a non-negative decimal integer, or -1 when it is malformed or empty.
func qosParseUint(s *string) int64 {
	if ((s == nil) || (alLen(s) == 0)) {
		return -1
	} else {
		return qosParseUintLoop(s, 0, alLen(s), -1)
	}
}

// Index of the first NUL byte at or after i in s, or n when none remains.
// local
func qosNulAt(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else if (alAt(s, i) == 0) {
		return i
	} else {
		return qosNulAt(s, alWrap((i + 1)), n)
	}
}

// Scan NUL-separated KEY=VALUE records from i for the exact prefix pfx.
// local
func qosEnvironScan(env string, pfx string, i int64, n int64) *string {
	if (i >= n) {
		return nil
	} else {
		e := qosNulAt(env, i, n)
		if alTruthy(stringEqAt(env, i, pfx)) {
			return alSub(env, alWrap((i + alLen(pfx))), e)
		} else {
			return qosEnvironScan(env, pfx, alWrap((e + 1)), n)
		}
	}
}

// Look up one variable in a raw /proc/self/environ image (exact name match), or nil.
func qosEnvironGet(env string, name string) *string {
	return qosEnvironScan(env, alCat(name, "="), 0, alLen(env))
}

// Largest CPU id and largest CPU count a cpulist may name (Linux NR_CPUS tops out far below).
// local
func qosCpuIdMax() int64 {
	return 65535
}

// Push lo..hi (inclusive, ascending) onto a reversed accumulator.
// local
func qosAddRange(lo int64, hi int64, acc []int64) []int64 {
	if (lo > hi) {
		return acc
	} else {
		return qosAddRange(alWrap((lo + 1)), hi, alCons(lo, acc))
	}
}

// Parse one decimal CPU id at [i, n) as (pair value end); value -1 when there is no digit or the id
// exceeds qos-cpu-id-max (checked before each multiply, so accumulation never wraps).
// local
func qosCpuNum(s string, i int64, n int64, acc int64, any_2 bool) struct{ Head int64; Tail int64 } {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		v := alWrap((alWrap((acc * 10)) + alWrap((alAt(s, i) - 48))))
		if (v > qosCpuIdMax()) {
			return struct{ Head int64; Tail int64 }{Head: -1, Tail: i}
		} else {
			return qosCpuNum(s, alWrap((i + 1)), n, v, true)
		}
	} else {
		return struct{ Head int64; Tail int64 }{Head: func() any { if alTruthy(any_2) { return acc }; return -1 }(), Tail: i}
	}
}

// Parse comma-separated `a` / `a-b` tokens strictly from i; nil on any malformed token (signs,
// stray bytes, empty fields, reversed ranges) or once more than qos-cpu-id-max + 1 ids accumulate.
// local
func qosCpuTokens(s string, i int64, n int64, acc []int64, cnt int64) *[]int64 {
	a := qosCpuNum(s, i, n, 0, nil)
	lo := alHead(a)
	j := alTail(a)
	if (lo < 0) {
		return nil
	} else {
		rng := ((j < n) && (alAt(s, j) == 45))
		b := func() any { if alTruthy(rng) { return qosCpuNum(s, alWrap((j + 1)), n, 0, nil) }; return alCons(lo, j) }()
		hi := alHead(b)
		k := alTail(b)
		cnt1 := alWrap((cnt + alWrap((alWrap((hi - lo)) + 1))))
		if ((hi < 0) || (lo > hi) || (cnt1 > alWrap((qosCpuIdMax() + 1)))) {
			return nil
		} else if (k == n) {
			return qosAddRange(lo, hi, acc)
		} else if ((alAt(s, k) == 44) && (alWrap((k + 1)) < n)) {
			return qosCpuTokens(s, alWrap((k + 1)), n, qosAddRange(lo, hi, acc), cnt1)
		} else {
			return nil
		}
	}
}

// End of s with trailing newline, carriage return, space, and tab bytes trimmed.
// local
func qosTrimEnd(s string, n int64) int64 {
	if ((n > 0) &&
		((alAt(s, alWrap((n - 1))) == 10) ||
			(alAt(s, alWrap((n - 1))) == 13) ||
			(alAt(s, alWrap((n - 1))) == 32) ||
			(alAt(s, alWrap((n - 1))) == 9))) {
		return qosTrimEnd(s, alWrap((n - 1)))
	} else {
		return n
	}
}

// Deal a list alternately into two halves.
// local
func qosSplit(xs []int64, a []int64, b []int64) struct{ Head []int64; Tail []int64 } {
	if (xs == nil) {
		return struct{ Head []int64; Tail []int64 }{Head: a, Tail: b}
	} else {
		return qosSplit(alTail(xs), alCons(alHead(xs), b), a)
	}
}

// O(n log n) merge sort of an id list (recursion depth is log2 n).
// local
func qosMsort(xs []int64) []int64 {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		p := qosSplit(xs, nil, nil)
		return _cu.qosMerge(qosMsort(alHead(p)), qosMsort(alTail(p)), nil)
	}
}

// Drop adjacent duplicates of an ascending list.
// local
func qosDedup(xs []int64, acc []int64) []int64 {
	if (xs == nil) {
		return reverse(acc)
	} else if ((!(acc == nil)) && (alHead(xs) == alHead(acc))) {
		return qosDedup(alTail(xs), acc)
	} else {
		return qosDedup(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Canonical CPU set: ascending with duplicates removed, so procfs readback compares exactly.
// local
func qosCpuSet(xs []int64) []int64 {
	return qosDedup(qosMsort(xs), nil)
}

// Parse a Linux cpulist (`0-3,8,10-11`, trailing newline allowed) into an ascending, duplicate-free
// CPU id list; a malformed list (`-1`, `2x3`, `1--4`, empty fields, reversed ranges) yields nil.
func qosParseCpuList(s string) []int64 {
	n := qosTrimEnd(s, alLen(s))
	if (n == 0) {
		return nil
	} else {
		r := qosCpuTokens(s, 0, n, nil, 0)
		if (r == nil) {
			return nil
		} else {
			return qosCpuSet(r)
		}
	}
}

// Render a CPU id list as a comma-separated cpulist accepted by taskset -c.
func qosFormatCpuList(cpus []int64) string {
	return stringJoin(_cu.joinIntsLoop(cpus, nil), ",")
}

// Verified Linux syscall numbers for affinity work: x86-64 203/204/309, AArch64 122/123/168
// (asm-generic); -1 for unknown names or targets. Mirrors xa-acr-rt-qos-syscall-nr in the driver.
func qosAffinitySyscallNr(target AlSym, name AlSym) int64 {
	if alEq(target, alSym(":x86-64")) {
		if alEq(name, alSym(":sched_setaffinity")) {
			return 203
		} else if alEq(name, alSym(":sched_getaffinity")) {
			return 204
		} else if alEq(name, alSym(":getcpu")) {
			return 309
		} else {
			return -1
		}
	} else if alEq(target, alSym(":aarch64")) {
		if alEq(name, alSym(":sched_setaffinity")) {
			return 122
		} else if alEq(name, alSym(":sched_getaffinity")) {
			return 123
		} else if alEq(name, alSym(":getcpu")) {
			return 168
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Value of a `Key:\tvalue` line in a /proc status image, or nil when the key is absent.
// local
func qosStatusField(text string, key string) *string {
	pfx := alCat(key, ":")
	p0 := func() any { if alTruthy(stringEqAt(text, 0, pfx)) { return 0 }; return stringFind(text, alCat("\n", pfx), 0) }()
	start := func() any {
		if (p0 < 0) {
			return -1
		} else if (p0 == 0) {
			return alLen(pfx)
		} else {
			return alWrap((p0 + alWrap((1 + alLen(pfx)))))
		}
	}()
	if (start < 0) {
		return nil
	} else {
		n := alLen(text)
		v0 := _cu.mdLeft(text, start, n)
		nl := stringFind(text, "\n", v0)
		return alSub(text, v0, func() any { if (nl < 0) { return n }; return nl }())
	}
}

// Read a procfs file, or nil when it is missing or vanishes between lookup and read (a thread that
// exited, a missing mount): the read is trapped, so no I/O error escapes the Result API.
// !caps: (!fs-ro !try)
func qosReadProc(path string) *string {
	r := xaTry(
		func() string {
			return readFile(path)
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) {
		return alNarrow[*string](alAt(r, 1))
	} else {
		panic("non-exhaustive")
	}
}

// Parse Cpus_allowed_list from a status image into an Ok CPU list, or Err :affinity_unavailable.
// local
func qosAffinityOf(text *string) res.Result[[]int64, AlSym] {
	v := func() any { if (text == nil) { return nil }; return qosStatusField(text, "Cpus_allowed_list") }()
	if (v == nil) {
		return res.err(alSym(":affinity_unavailable"))
	} else {
		cpus := qosParseCpuList(v)
		if (cpus == nil) {
			return res.err(alSym(":affinity_unavailable"))
		} else {
			return res.ok(cpus)
		}
	}
}

// CPUs this process may run on (sched_getaffinity view honoring cgroup cpusets).
// !caps: (!fs-ro !try)
func qosGetAffinity() res.Result[[]int64, AlSym] {
	return qosAffinityOf(qosReadProc("/proc/self/status"))
}

// CPUs one OS thread of this process may run on, or Err :no_such_thread.
// !caps: (!fs-ro !try)
func qosThreadAffinity(tid int64) res.Result[[]int64, AlSym] {
	text := qosReadProc(alCat("/proc/self/task/", alStr(tid), "/status"))
	if (text == nil) {
		return res.err(alSym(":no_such_thread"))
	} else {
		return qosAffinityOf(text)
	}
}

// Number of CPUs usable by this process (affinity mask, then sysfs online list, then 1).
// !caps: (!fs-ro !try)
func qosCpuCount() int64 {
	_ = qosGetAffinity()
	if false {
		return alLen(cpus)
	}
	if false {
		on := qosReadProc("/sys/devices/system/cpu/online")
		n := func() any { if (on == nil) { return 0 }; return alLen(qosParseCpuList(on)) }()
		if (n > 0) {
			return n
		} else {
			return 1
		}
	}
	panic("non-exhaustive")
}

// Parse decimal directory names into thread ids, ignoring anything else.
// local
func qosTidsOf(names []string, acc []int64) []int64 {
	if (names == nil) {
		return acc
	} else {
		v := qosParseUint(alHead(names))
		return qosTidsOf(alTail(names), func() any { if (v > 0) { return alCons(v, acc) }; return acc }())
	}
}

// Ascending OS thread ids of this process (main thread, ACR workers, dirty I/O, reactor).
// !caps: (!fs-ro !try)
func qosThreads() []int64 {
	r := xaTry(
		func() []string {
			return sysReaddir("/proc/self/task")
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
		return qosCpuSet(qosTidsOf(alAt(r, 1), nil))
	} else {
		panic("non-exhaustive")
	}
}

// Index of the last ')' in s (end of the comm field of a stat line), or -1.
// local
func qosLastParen(s string, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 41) {
		return i
	} else {
		return qosLastParen(s, alWrap((i - 1)))
	}
}

// Return the k-th space-separated field of s starting at i, or nil.
// local
func qosNthField(s string, i int64, n int64, k int64) *string {
	b := _cu.mdLeft(s, i, n)
	e := stringFind(s, " ", b)
	e1 := func() any { if (e < 0) { return n }; return e }()
	if (b >= n) {
		return nil
	} else if (k == 0) {
		return alSub(s, b, e1)
	} else {
		return qosNthField(s, e1, n, alWrap((k - 1)))
	}
}

// CPU a thread last ran on (`/proc/self/task/<tid>/stat` field 39, the getcpu view), or -1.
// !caps: (!fs-ro !try)
func qosThreadCpu(tid int64) int64 {
	st := qosReadProc(alCat("/proc/self/task/", alStr(tid), "/stat"))
	if (st == nil) {
		return -1
	} else {
		rp := qosLastParen(st, alWrap((alLen(st) - 1)))
		if (rp < 0) {
			return -1
		} else {
			f := qosNthField(st, alWrap((rp + 1)), alLen(st), 36)
			return qosParseUint(f)
		}
	}
}

// True when path is a regular file with at least one execute bit (directories never qualify).
// local
// !caps: (!fs-ro !try)
func qosExecFileP(path string) bool {
	r := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
		mode := nth(2, alAt(r, 1))
		return (numberp(mode) && ((mode & 61440) == 32768) && (!((mode & 73) == 0)))
	} else {
		panic("non-exhaustive")
	}
}

// First executable regular taskset among the trusted system bin directories, or nil.
// !caps: (!fs-ro !try)
func qosPinTool() *string {
	if alTruthy(qosExecFileP("/usr/bin/taskset")) {
		return "/usr/bin/taskset"
	} else if alTruthy(qosExecFileP("/bin/taskset")) {
		return "/bin/taskset"
	} else if alTruthy(qosExecFileP("/usr/local/bin/taskset")) {
		return "/usr/local/bin/taskset"
	} else {
		return nil
	}
}

// True when every element of xs is a member of allowed.
// local
func qosAllMember(xs []int64, allowed []int64) bool {
	if (xs == nil) {
		return true
	} else if (member(alHead(xs), allowed) == nil) {
		return nil
	} else {
		return qosAllMember(alTail(xs), allowed)
	}
}

// Restrict one OS thread to cpus (sched_setaffinity via taskset), verifying the canonical (sorted,
// deduplicated) set through procfs. Errors: :empty_cpu_set, :affinity_unavailable,
// :cpu_not_allowed (outside the container cpuset), :no_such_thread, :pin_tool_missing,
// :pin_denied, :pin_unverified.
// !caps: (!fs-ro !exec !try)
func qosSetThreadAffinity(tid int64, cpus0 []int64) res.Result[[]int64, AlSym] {
	cpus := qosCpuSet(cpus0)
	if (cpus == nil) {
		return res.err(alSym(":empty_cpu_set"))
	} else {
		_ = qosGetAffinity()
		if false {
			return res.err(e)
		}
		if false {
			if (!(alTruthy(qosAllMember(cpus, allowed)))) {
				return res.err(alSym(":cpu_not_allowed"))
			} else if alTruthy(res.errP(qosThreadAffinity(tid))) {
				return res.err(alSym(":no_such_thread"))
			} else {
				tool := qosPinTool()
				if (tool == nil) {
					return res.err(alSym(":pin_tool_missing"))
				} else {
					ex := sysExec([]any{tool, "-p", "-c", qosFormatCpuList(cpus), alStr(tid)}, "")
					if (!(nth(0, ex) == 0)) {
						if alTruthy(res.errP(qosThreadAffinity(tid))) {
							return res.err(alSym(":no_such_thread"))
						} else {
							return res.err(alSym(":pin_denied"))
						}
					} else {
						_ = qosThreadAffinity(tid)
						if false {
							if alEqual(now, cpus) {
								return res.ok(now)
							} else {
								return res.err(alSym(":pin_unverified"))
							}
						}
						if false {
							return res.err(e)
						}
						panic("non-exhaustive")
					}
				}
			}
		}
		panic("non-exhaustive")
	}
}

// Pin one OS thread (an ACR worker) to a single CPU.
// !caps: (!fs-ro !exec !try)
func qosPinWorker(tid int64, cpu int64) res.Result[int64, AlSym] {
	_ = qosSetThreadAffinity(tid, []any{cpu})
	if false {
		return res.ok(cpu)
	}
	if false {
		return res.err(e)
	}
	panic("non-exhaustive")
}

// Best-effort restore of saved (tid . original-cpus) affinities after a partial pin failure.
// local
// !caps: (!fs-ro !exec !try)
func qosPinRollback(saved []struct{ Head int64; Tail []int64 }) bool {
	if (saved == nil) {
		return true
	} else {
		qosSetThreadAffinity(alHead(alHead(saved)), alTail(alHead(saved)))
		return qosPinRollback(alTail(saved))
	}
}

// Pin each thread in tids round-robin over allowed CPUs. A thread that exits meanwhile is skipped;
// any other error restores every thread already pinned to its original mask and is returned.
// local
// !caps: (!fs-ro !exec !try)
func qosPinLoop(tids []int64, cpus []int64, all []int64, acc []struct{ Head int64; Tail int64 }, saved []struct{ Head int64; Tail []int64 }) res.Result[[]struct{ Head int64; Tail int64 }, AlSym] {
	if (tids == nil) {
		return res.ok(reverse(acc))
	} else {
		tid := alHead(tids)
		cpu := func() any { if (cpus == nil) { return alHead(all) }; return alHead(cpus) }()
		rest := func() any { if (cpus == nil) { return alTail(all) }; return alTail(cpus) }()
		_ = qosThreadAffinity(tid)
		if false {
			return qosPinLoop(alTail(tids), cpus, all, acc, saved)
		}
		if false {
			_ = qosPinWorker(tid, cpu)
			if false {
				return qosPinLoop(
					alTail(tids),
					rest,
					all,
					alCons(alCons(tid, cpu), acc),
					alCons(alCons(tid, orig), saved),
				)
			}
			if false {
				if alEq(e, alSym(":no_such_thread")) {
					return qosPinLoop(alTail(tids), cpus, all, acc, saved)
				} else {
					qosPinRollback(alCons(alCons(tid, orig), saved))
					return res.err(e)
				}
			}
			panic("non-exhaustive")
		}
		panic("non-exhaustive")
	}
}

// Remove one id from an ascending id list.
// local
func qosDropId(xs []int64, id int64, acc []int64) []int64 {
	if (xs == nil) {
		return reverse(acc)
	} else if (alHead(xs) == id) {
		return qosDropId(alTail(xs), id, acc)
	} else {
		return qosDropId(alTail(xs), id, alCons(alHead(xs), acc))
	}
}

// Pin every non-main OS thread (ACR scheduler workers plus I/O helpers) to its own allowed CPU,
// returning (tid . cpu) pairs; a failure leaves no thread partially pinned (see qos-pin-loop).
// !caps: (!fs-ro !exec !try)
func qosPinWorkers() res.Result[[]struct{ Head int64; Tail int64 }, AlSym] {
	_ = qosGetAffinity()
	if false {
		return res.err(e)
	}
	if false {
		selfLink := sysReadlink("/proc/self")
		mainTid := func() any { if (selfLink == nil) { return -1 }; return qosParseUint(selfLink) }()
		all := qosThreads()
		tids := func() any {
			if (mainTid > 0) {
				return qosDropId(all, mainTid, nil)
			} else if (all == nil) {
				return nil
			} else {
				return alTail(all)
			}
		}()
		if (all == nil) {
			return res.err(alSym(":no_such_thread"))
		} else {
			return qosPinLoop(tids, allowed, allowed, nil, nil)
		}
	}
	panic("non-exhaustive")
}

